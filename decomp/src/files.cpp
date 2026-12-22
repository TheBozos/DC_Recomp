// The disc's files (the original's file.cpp): DATA.HD2, the archive's index, read at boot (InitCDFile) into a tree of
// names (create_word_tree: each path's directories and file a node, found by search_tree); a file is then found by
// path (SearchFile) and read from DATA.DAT by sector (CDRead), now or in the background (LoadFileBG's slots, served by
// ReadBG); a pack's files are found inside the pack last loaded (LoadPackFile, GetPackFile). What they share (the
// tree, its file count, DATA.DAT's first sector, the loaded pack) left guest RAM for the native world (world.h:
// file...), so every routine that reads or writes it is here, written register by register and resumable at each of
// its calls. The tree and the slots stay in guest memory, the original's.
#include "dc/decomp/ps2float.h"
#include "dc/decomp/functions.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"
#include "dc/decomp/world.h"

#include "bozo/recomp.h"

#include <cstdint>
#include <initializer_list>

namespace dc::game
{
    using namespace decomp;

    namespace
    {
        constexpr uint32_t kSearchTree = 0x13eef0, kStrcpy = 0x105568, kPrintf = 0x104698;
        constexpr uint32_t kCdSync = 0x10ad98, kCdGetError = 0x10b6f8;

        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *at(call.ram, a, 1); }
        uint64_t sb(uint8_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(v))); }
        uint64_t get(int32_t v) { return sx(static_cast<uint32_t>(v)); }
        int32_t as(uint32_t v) { return static_cast<int32_t>(v); }
    }

    // DATA_HEADER *SearchFile(char *path): the path's node, directory by directory from the tree's root (each name
    // up to a '/' copied to sp + 0x20 and looked up below the last: search_tree); its file's header (+ 4), 0 when a
    // name is not there. s0 the path.
    DC_FUNCTION(0x13e980, "SearchFile__FPc", int, SearchFile, (int path))
    {
        Frame<0x120> frame;
        int i = path;
        int i2 = frame + 0x20;
        int fileTree = world().fileTree;
        for (;;)
        {
            int n = int8_t(*Pointer<uint8_t>(i));
            if (!n)
                break;
            loopTurned();
            if (int8_t(uint8_t(n)) != 47)
            {
                *Pointer<uint8_t>(i2) = n;
                i++;
                i2++;
            }
            else
            {
                *Pointer<uint8_t>(i2) = 0;
                fileTree = search_tree(fileTree, frame + 0x20);
                if (!fileTree)
                    return 0;
                i++;
                i2 = frame + 0x20;
            }
        }
        *Pointer<uint8_t>(i2) = 0;
        int search_tree2 = search_tree(fileTree, frame + 0x20);
        if (search_tree2)
            return *Pointer<uint32_t>(search_tree2 + 4);
        return 0;
    }

    // int LoadFileBG(char *path, void *dest, int *size): a background read in the first free slot of 32 (0x1CBB0C0,
    // 0x9C bytes each: busy, two words, the path (+ 0xC), dest (+ 0x8C), size (+ 0x90), first sector (+ 0x94),
    // sectors (+ 0x98)), the file's size given back. 0 when the path is empty, no slot is free or there is no such
    // file; a destination above RAM hangs, one not 64-byte aligned is printed. s4 path, s3 dest, s2 size, s1 the
    // file's header, s0 the slot.
    DC_FUNCTION(0x13eab0, "LoadFileBG__FPcP1Pi", int, LoadFileBG, (int path, int dest, int size))
    {
        if (size)
            *Pointer<uint32_t>(size) = 0;
        if (!path)
            return 0;
        if (!*Pointer<uint8_t>(path))
            return 0;
        Pointer<ReadBGRequest> readBGRequest(0x1cbb0c0);
        int i = 0;
        while (turn(i < 32))
        {
            if (!readBGRequest->busy)
                break;
            i++;
            readBGRequest = Pointer<ReadBGRequest>(readBGRequest.address + 156);
        }
        if (i == 32)
            return 0;
        if (dest >= 0x2000001)
        {
            printf(int(0x299078), dest, size);
            do
            {
            } while (turn(true));
        }
        int i2 = dest & 63;
        if (dest < 0 && i2)
            i2 -= 64;
        if (i2)
            printf(int(0x299090), dest, path);
        Pointer<DataFileHeader> file(SearchFile(path));
        if (!file)
            return 0;
        strcpy(readBGRequest.address + 12, path);
        readBGRequest->busy = 1;
        readBGRequest->readId = 0;
        readBGRequest->done = 0;
        readBGRequest->data = dest;
        readBGRequest->size = file->size;
        if (size)
            *Pointer<uint32_t>(size) = file->size;
        readBGRequest->firstSector = file->sector + world().fileDataSector;
        readBGRequest->sectorCount = file->sectorCount;
        return 1;
    }

    // NAME_TREE *create_word_tree(char *index, int size, char *tree): the tree built at `tree` from the index's
    // records (32 bytes each, the count its first word / 32): each record's path ('\' made '/') split at its '/'s,
    // each name below the last found (search_tree) or added (a 16-byte node: its name copied to the end of the area,
    // growing down from tree + size; add_tree); the last's file header (20 bytes after the nodes, copy_data_head).
    // The bytes left are printed. fp the record, s7 index, s6 the parent, s5 tree, s4 the node, s3 the path, s2 the
    // record's number, s1 the names' end, s0 the next node; the name at sp + 0xB0, size at sp + 0xAC.
    DC_FUNCTION(0x13efd0, "create_word_tree__FPciPc", int, create_word_tree, (int index, int size, int tree))
    {
        Frame<0x1b0> frame;
        World &w = world();
        uint32_t n, n2;
        int i, i2, i3, n3, n4, i4, n5, i5, i6, fileTree;
        int n6, search_tree2;
        n = size;
        i = tree + size - 1;
        w.fileTree = tree;
        n2 = tree;
        *Pointer<uint32_t>(n2 + 12) = 0;
        *Pointer<uint32_t>(n2 + 8) = 0;
        *Pointer<uint32_t>(n2 + 4) = 0;
        *Pointer<uint32_t>(n2) = n2 + 16;
        *Pointer<uint8_t>(tree + 16) = 0;
        i2 = tree + 32;
        w.fileCount = *Pointer<uint32_t>(index) >> 5;
        i3 = 0;
        for (;;)
        {
            if (i3 >= w.fileCount)
            {
                printf(int(0x2990d0), int(n - (i - i2)));
                return tree;
            }
            loopTurned();
            n3 = index + (i3 << 5);
            n4 = *Pointer<uint32_t>(n3) + index;
            i4 = n4;
            for (;;)
            {
                n5 = int8_t(*Pointer<uint8_t>(i4));
                if (!n5)
                    break;
                loopTurned();
                if (int8_t(uint8_t(n5)) == 92)
                    *Pointer<uint8_t>(i4) = 47;
                i4++;
            }
            i5 = n4;
            i6 = frame + 0xb0;
            fileTree = w.fileTree;
            for (;;)
            {
                n6 = int8_t(*Pointer<uint8_t>(i5));
                if (n6 != 47 && n6)
                {
                    *Pointer<uint8_t>(i6) = n6;
                    i5++;
                    i6++;
                    loopTurned();
                }
                else
                {
                    *Pointer<uint8_t>(i6) = 0;
                    if (!*Pointer<uint8_t>(frame + 0xb0))
                        goto L1;
                    search_tree2 = search_tree(fileTree, frame + 0xb0);
                    if (!search_tree2)
                    {
                        search_tree2 = i2;
                        memset(i2, 0, 16);
                        i2 += 16;
                        i -= strlen(frame + 0xb0) + 1;
                        strcpy(i, frame + 0xb0);
                        *Pointer<uint32_t>(search_tree2) = i;
                        add_tree(fileTree, search_tree2);
                    }
                    fileTree = search_tree2;
                    i6 = frame + 0xb0;
                    if (!*Pointer<uint8_t>(i5))
                        break;
                    i5++;
                    loopTurned();
                }
            }
            *Pointer<uint32_t>(search_tree2 + 4) = i2;
            copy_data_head(*Pointer<uint32_t>(search_tree2 + 4), n3);
            i2 += 20;
        L1:
            i3++;
        }
    }

    // void InitCDFile(): DATA.DAT found on the disc (sceCdSearchFile, again until found and the drive is idle with no
    // error), its first sector noted; DATA.HD2 read whole into the frame (sp + 0x30; sceOpen, its size from sceLseek,
    // sceRead) and its tree built at 0x1C7B0C0 (0x40000 bytes); no pack loaded. s1 the index's size, s0 the file; the
    // sceCdlFILE at sp + 0x4B030.
    DC_ROUTINE(0x13f210, "InitCDFile__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x13f22c: goto search;
        case 0x13f248: goto searched;
        case 0x13f25c: goto synced;
        case 0x13f264: goto idle;
        case 0x13f290: goto opened;
        case 0x13f2ac: goto printed;
        case 0x13f2c8: goto good;
        case 0x13f2dc: goto end;
        case 0x13f2f4: goto start;
        case 0x13f308: goto read;
        case 0x13f314: goto closed;
        case 0x13f32c: goto built;
        default: break;
        }
        call.open(0x4b050, saves);
        r[1].ud[0] = 0xfffffffffffb4fb0ull;
        world().filePack = 0;
        for (;;)
        {
        search:
            r[1].ud[0] = 0x4b030;
            r[4].ud[0] = sx(call.sp() + 0x4b030);
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = sx(0x2990e8); // "\DATA.DAT;1"
            if (call.callGuest(8, 0x109ca8, 0x13f248)) // sceCdSearchFile
                return;
        searched:
            if (r[2].ud[0] == 0)
            {
                if (call.checkpoint(32, 0x13f22c))
                    return;
                continue;
            }
            r[4] = r[0];
            if (call.callGuest(8, kCdSync, 0x13f25c))
                return;
        synced:
            if (call.callGuest(8, kCdGetError, 0x13f264))
                return;
        idle:
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x13f22c))
                return;
        }
        r[1].ud[0] = sx(call.sp() + 0x50000);
        world().fileDataSector = as(DC_MEMBER(InitCDFileFrame, dataFileLsn, call.ram, r[1].uw[0] - 0x4fd0));
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = sx(0x299100); // DATA.HD2's path
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x117e18, 0x13f290)) // sceOpen
            return;
    opened:
        r[16] = r[2];
        if (sd(r[16].ud[0]) < 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = sx(0x299120);
            if (call.callGuest(8, kPrintf, 0x13f2ac))
                return;
        printed:
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = sx(0x299138);
            r[5].ud[0] = 0x22c;
            r[6].ud[0] = sx(0x299140);
            if (call.callGuest(8, 0x1001e0, 0x13f2c8)) // __assert
                return;
        }
    good:
        r[4] = r[16], r[5] = r[0], r[6].ud[0] = 2;
        if (call.callGuest(8, 0x1180d0, 0x13f2dc)) // sceLseek(fd, 0, SEEK_END)
            return;
    end:
        r[17] = r[2];
        r[4] = r[16], r[5] = r[0], r[6] = r[0];
        if (call.callGuest(8, 0x1180d0, 0x13f2f4)) // sceLseek(fd, 0, SEEK_SET)
            return;
    start:
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x30);
        r[6] = r[17];
        if (call.callGuest(8, 0x1182b8, 0x13f308)) // sceRead
            return;
    read:
        r[4] = r[16];
        if (call.callGuest(8, 0x117fd8, 0x13f314)) // sceClose
            return;
    closed:
        r[2].ud[0] = 0x1c80000;
        r[6].ud[0] = sx(0x1c7b0c0);
        r[4].ud[0] = sx(call.sp() + 0x30);
        r[5].ud[0] = 0x40000;
        if (call.callGuest(8, 0x13efd0, 0x13f32c)) // create_word_tree
            return;
    built:
        call.close(0x4b050, saves);
        r[1].ud[0] = 0x4b050;
    }
    DC_RESUMES(0x13f210, 0x13f22c, 0x13f248, 0x13f25c, 0x13f264, 0x13f290, 0x13f2ac, 0x13f2c8, 0x13f2dc, 0x13f2f4,
               0x13f308, 0x13f314, 0x13f32c);

    // int CDRead(char *path, void *dest, int *size): the file read now (sceCdRead from its sector, again until the
    // drive takes it and ends with no error; the mode at sp + 0x4C: 0 tries, 1 speed, 0 pattern), its size given
    // back. 0 when there is no such file. s2 dest, s1 size, s0 the file's header.
    DC_FUNCTION(0x13f560, "CDRead__FPcPUiPi", int, CDRead, (int path, int dest, int size))
    {
        Frame<0x50> frame;
        int file = SearchFile(path);
        if (!file)
            return 0;
        Member(CDReadFrame, mode.tryCount, frame + 0x4c) = 0;
        Member(CDReadFrame, mode.spindle, frame + 0x4d) = 1;
        Member(CDReadFrame, mode.dataPattern, frame + 0x4e) = 0;
        for (;;)
        {
            if (!sceCdRead(*Pointer<uint32_t>(file + 12) + world().fileDataSector, *Pointer<uint32_t>(file + 16), dest, frame + 0x4c))
                loopTurned();
            else
            {
                at_10ad98(0);
                if (!sceCdGetError())
                    break;
                loopTurned();
            }
        }
        if (size)
            *Pointer<uint32_t>(size) = *Pointer<uint32_t>(file + 8);
        return 1;
    }

    // int LoadPackFile(char *path, void *dest, int *size): the pack read whole (LoadFile2(path, dest, size, 0)) and
    // noted as the loaded one; 0 (and none loaded) when it could not be.
    DC_FUNCTION(0x13f6a0, "LoadPackFile__FPcPUiPi", void, LoadPackFile, (int path, int dest, int size))
    {
        World &w = world();
        w.filePack = dest;
        if (LoadFile2(path, dest, size, 0))
            return;
        w.filePack = 0;
    }

    // void *GetPackFile(char *name, int *size): the file in the loaded pack (GetPackFile(pack, name, size)).
    DC_FUNCTION(0x13f6f0, "GetPackFile__FPcPi", int, GetPackFile, (int name, int size))
    {
        return GetPackFile2(world().filePack, name, size);
    }

    // int LoadFile2(char *, void *, int *, int): a file read into a buffer (its size returned).
    DC_FUNCTION(0x13f3d0, "LoadFile2__FPcPvPii", int, LoadFile2, (int a0, int a1, int a2, int a3))
    {
        Frame<0x260> frame;
        if (a2)
            *Pointer<uint32_t>(a2) = 0;
        *Pointer<Quad>(frame + 0x140) = *Pointer<Quad>(0x251680);
        *Pointer<Quad>(frame + 0x150) = *Pointer<Quad>(0x251690);
        int i = a0;
        int i2 = frame + 0x40;
        int n;
        for (;;)
        {
            n = int8_t(*Pointer<uint8_t>(i));
            if (!n)
                break;
            loopTurned();
            if (int8_t(n) == 58)
                break;
            *Pointer<uint8_t>(i2) = n;
            i2++;
            i++;
        }
        if (n)
            a0 = i + 1;
        int n2 = a0;
        if (memcmp(frame + 0x40, 0x299170, 4))
            memcmp(0x251580, 0x299178, 4);
        if (a1 >= 0x2000001)
        {
            printf(int(0x299078));
            do
            {
            } while (turn(true));
        }
        int i3 = 0x2516a0;
        int i4 = frame + 0x160;
        int i5 = 8;
        do
        {
            Quad quad = *Pointer<Quad>(i3);
            Quad quad2 = *Pointer<Quad>(i3 + 16);
            i3 += 32;
            i5--;
            *Pointer<Quad>(i4) = quad;
            *Pointer<Quad>(i4 + 16) = quad2;
            i4 += 32;
            if (i5 <= 0)
            {
                strcat(frame + 0x160, n2);
                return CDRead(frame + 0x160, a1, a2);
            }
        } while (turn(true));
    }

    // void add_tree(NAME_TREE *, NAME_TREE *): a name added to a name tree (the pack files' headers).
    DC_FUNCTION(0x13ef80, "add_tree__FP9NAME_TREEP9NAME_TREE", void, add_tree, (Pointer<NameTree> a0, int a1))
    {
        Pointer<NameTree> firstChild(a0->firstChild);
        if (!firstChild)
        {
            a0->firstChild = a1;
            return;
        }
        do
        {
            int next = firstChild->next;
            if (!next)
            {
                firstChild->next = a1;
                return;
            }
            firstChild = Pointer<NameTree>(next);
        } while (turn(true));
    }

    // void copy_data_head(DATA_HEADER *, DATA_HEADER_READ *): a pack file's header copied from its read form.
    DC_FUNCTION(0x13e950, "copy_data_head__FP11DATA_HEADERP16DATA_HEADER_READ", void, copy_data_head, (Pointer<DataFileHeader> a0, Pointer<DataFileRecord> a1))
    {
        a0->pathOffset = a1->pathOffset;
        a0->word04 = a1->word10;
        a0->size = a1->size;
        a0->sector = a1->sector;
        a0->sectorCount = a1->sectorCount;
    }

    // SearchPTS(unsigned int *, char *): it calls strcmp.
    DC_FUNCTION(0x13e4e0, "SearchPTS__FPUiPc", int, SearchPTS, (int a0, int a1))
    {
        if (!a0)
            return 0;
        int i = a0 + 16;
        int n = a1;
        for (;;)
        {
            int n2 = int8_t(*Pointer<uint8_t>(a1));
            if (!n2)
                break;
            loopTurned();
            if (int8_t(n2) == 47)
                n = a1 + 1;
            a1++;
        }
        int i2 = 0;
        for (;;)
        {
            if (i2 >= int(*Pointer<uint32_t>(a0 + 4)))
                return 0;
            loopTurned();
            if (!strcmp(n, i))
                return a0 + *Pointer<uint32_t>(i + 16);
            i2++;
            i += 48;
        }
    }

    // SearchPTS(unsigned int *, int): a leaf (no calls).
    DC_FUNCTION(0x13e5c0, "SearchPTS__FPUii", int, SearchPTS2, (int a0, int a1))
    {
        if (!a0)
            return 0;
        if (a1 >= int(*Pointer<uint32_t>(a0 + 4)))
            return 0;
        return a0 + *Pointer<uint32_t>(a0 + a1 * 48 + 32);
    }

    // CDispCtrl::FadeOutStart(float): a leaf (no calls).
    DC_FUNCTION(0x13e610, "FadeOutStart__9CDispCtrlFf", void, CDispCtrl_FadeOutStart, (Pointer<CDispCtrl> self, Float a1))
    {
        self->speed = a1.bits;
        self->rate = 0;
        self->mode = 1;
    }

    // CDispCtrl::FadeInStart(float): a leaf (no calls).
    DC_FUNCTION(0x13e630, "FadeInStart__9CDispCtrlFf", void, CDispCtrl_FadeInStart, (Pointer<CDispCtrl> self, Float a1))
    {
        self->speed = a1.bits;
        self->rate = Float(128.0f).bits;
        self->mode = 2;
    }

    // CDispCtrl::FadeInit(float): a leaf (no calls).
    DC_FUNCTION(0x13e650, "FadeInit__9CDispCtrlFf", void, CDispCtrl_FadeInit, (Pointer<CDispCtrl> self, Float a1))
    {
        self->rate = a1.bits;
        self->mode = -1;
    }

    // CDispCtrl::GetRate(): a leaf (no calls).
    DC_FUNCTION(0x13e670, "GetRate__9CDispCtrlFv", Float, CDispCtrl_GetRate, (Pointer<CDispCtrl> self))
    {
        return asFloat(self->rate);
    }

    // CDispCtrl::FadeOut(sceVif1Packet *): it calls fptoui, MGFillBox.
    DC_FUNCTION(0x13e680, "FadeOut__9CDispCtrlFP13sceVif1Packet", void, CDispCtrl_FadeOut, (Pointer<CDispCtrl> self, int a1))
    {
        Frame<0x50> frame;
        if (self->mode != 1)
            return;
        if (0.0f == asFloat(self->rate) && 0.0f == asFloat(self->speed))
            return;
        Float f = asFloat(self->rate) + asFloat(self->speed);
        self->rate = f.bits;
        if (f > 128.0f)
            self->rate = Float(128.0f).bits;
        for (int i = 0; turn(i < 640); i += 64)
        {
            for (int i2 = 0; turn(i2 < 224); i2 += 32)
            {
                Pointer<IntRect>(frame + 0x40)->x = i << 4;
                Member(IntRect, y, frame + 0x44) = i2 << 4;
                Member(IntRect, w, frame + 0x48) = Float(Float::raw(0x400)).bits;
                Member(IntRect, h, frame + 0x4c) = Float(Float::raw(0x200)).bits;
                MGFillBox(frame + 0x40, 0, 0, 0, fptoui(asFloat(self->rate)));
            }
        }
        if (asFloat(self->rate) >= 128.0f)
        {
            self->rate = Float(128.0f).bits;
            self->speed = 0;
        }
    }

    // CDispCtrl::FadeIn(sceVif1Packet *): it calls fptoui, MGFillBox.
    DC_FUNCTION(0x13e7f0, "FadeIn__9CDispCtrlFP13sceVif1Packet", void, CDispCtrl_FadeIn, (Pointer<CDispCtrl> self, int a1))
    {
        Frame<0x50> frame;
        if (self->mode != 2)
            return;
        if (0.0f == asFloat(self->rate) && 0.0f == asFloat(self->speed))
            return;
        Float f = asFloat(self->rate) - asFloat(self->speed);
        self->rate = f.bits;
        if (f < 0.0f)
            self->rate = 0;
        for (int i = 0; turn(i < 640); i += 64)
        {
            for (int i2 = 0; turn(i2 < 224); i2 += 32)
            {
                Pointer<IntRect>(frame + 0x40)->x = i << 4;
                Member(IntRect, y, frame + 0x44) = i2 << 4;
                Member(IntRect, w, frame + 0x48) = Float(Float::raw(0x400)).bits;
                Member(IntRect, h, frame + 0x4c) = Float(Float::raw(0x200)).bits;
                MGFillBox(frame + 0x40, 0, 0, 0, fptoui(asFloat(self->rate)));
            }
        }
        if (asFloat(self->rate) <= 0.0f)
        {
            self->rate = 0;
            self->speed = 0;
        }
    }

    // InitMemoryFile(): a leaf (no calls).
    DC_FUNCTION(0x13f350, "InitMemoryFile__Fv", void, InitMemoryFile, ())
    {

    }

    // LoadFile(char *, void *, int *): it calls LoadFile2, printf, __assert.
    DC_FUNCTION(0x13f360, "LoadFile__FPcPvPi", int, LoadFile, (int a0, int a1, int a2))
    {
        if (LoadFile2(a0, a1, a2, 0))
            return 1;
        printf(int(0x299150), a0);
        game_assert(0x299138, 740);
        return 1;
    }

    // WriteFile(char *, void *, int): it calls sceOpen, sceWrite, sceClose.
    DC_FUNCTION(0x13f620, "WriteFile__FPcPvi", void, WriteFile, (int a0, int a1, int a2))
    {
        int sceOpen2 = sceOpen(a0, 1538, a2);
        if (sceOpen2 < 0)
            return;
        sceWrite(sceOpen2, a1, a2);
        sceClose(sceOpen2);
    }

    // GetPackFile(unsigned int *, char *, int *): it calls strcasecmp.
    DC_FUNCTION(0x13f720, "GetPackFile__FPUiPcPi", int, GetPackFile2, (int a0, int a1, int a2))
    {
        if (!a0)
            return 0;
        int n = a1;
        for (;;)
        {
            int n2 = int8_t(*Pointer<uint8_t>(a1));
            if (!n2)
                break;
            loopTurned();
            if (int8_t(n2) == 47)
                n = a1 + 1;
            a1++;
        }
        int i = a0;
        for (;;)
        {
            if (!*Pointer<uint8_t>(i))
                return 0;
            loopTurned();
            if (!strcasecmp(i, n))
                break;
            i += int(*Pointer<uint32_t>(i + 72));
        }
        int n3 = i + *Pointer<uint32_t>(i + 64);
        if (!a2)
            return n3;
        *Pointer<uint32_t>(a2) = *Pointer<uint32_t>(i + 68);
        return n3;
    }

    // GetPackFile(unsigned int *, int, char **, int *): a leaf (no calls).
    DC_FUNCTION(0x13f800, "GetPackFile__FPUiiPPcPi", int, GetPackFile3, (int a0, int a1, int a2, int a3))
    {
        if (!a0)
            return 0;
        int i = 0;
        for (;;)
        {
            if (!*Pointer<uint8_t>(a0))
                return 0;
            loopTurned();
            if (a1 == i)
                break;
            a0 += int(*Pointer<uint32_t>(a0 + 72));
            i++;
        }
        int n = a0 + *Pointer<uint32_t>(a0 + 64);
        if (a3)
            *Pointer<uint32_t>(a3) = *Pointer<uint32_t>(a0 + 68);
        *Pointer<uint32_t>(a2) = a0;
        return n;
    }
}
