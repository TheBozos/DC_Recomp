// The disc's files (the original's file.cpp): DATA.HD2, the archive's index, read at boot (InitCDFile) into a tree of
// names (create_word_tree: each path's directories and file a node, found by search_tree); a file is then found by
// path (SearchFile) and read from DATA.DAT by sector (CDRead), now or in the background (LoadFileBG's slots, served by
// ReadBG); a pack's files are found inside the pack last loaded (LoadPackFile, GetPackFile). What they share (the
// tree, its file count, DATA.DAT's first sector, the loaded pack) left guest RAM for the native world (world.h:
// file...), so every routine that reads or writes it is here, written register by register and resumable at each of
// its calls. The tree and the slots stay in guest memory, the original's.
#include "dc/decomp/ps2float.h"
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
    DC_ROUTINE(0x13e980, "SearchFile__FPc", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x13e9a0: goto character;
        case 0x13e9c4: goto directory;
        case 0x13ea14: goto file;
        default: break;
        }
        call.open(0x120, saves);
        r[16] = r[4];
        r[5].ud[0] = sx(call.sp() + 0x20);
        r[4].ud[0] = get(world().fileTree);
        for (;;)
        {
            r[6].ud[0] = sb(byte(call, r[16].uw[0]));
            if (r[6].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x13e9a0))
                return;
        character:
            r[3].ud[0] = sb(static_cast<uint8_t>(r[6].ud[0]));
            r[2].ud[0] = 0x2f;
            if (r[3].ud[0] != 0x2f)
            {
                byte(call, r[5].uw[0]) = static_cast<uint8_t>(r[6].uw[0]);
                r[16].ud[0] = sx(r[16].uw[0] + 1);
                r[5].ud[0] = sx(r[5].uw[0] + 1);
                continue;
            }
            byte(call, r[5].uw[0]) = 0;
            r[5].ud[0] = sx(call.sp() + 0x20);
            if (call.callGuest(8, kSearchTree, 0x13e9c4)) // search_tree
                return;
        directory:
            r[4] = r[2];
            if (r[4].ud[0] == 0)
            {
                r[2] = r[0];
                goto done;
            }
            r[16].ud[0] = sx(r[16].uw[0] + 1);
            r[5].ud[0] = sx(call.sp() + 0x20);
        }
        byte(call, r[5].uw[0]) = 0;
        r[5].ud[0] = sx(call.sp() + 0x20);
        if (call.callGuest(8, kSearchTree, 0x13ea14)) // search_tree
            return;
    file:
        r[4] = r[2];
        if (r[4].ud[0] != 0)
            r[2].ud[0] = sx(word(call, r[4].uw[0] + 4));
        else
            r[2] = r[0];
    done:
        call.close(0x120, saves);
    }
    DC_RESUMES(0x13e980, 0x13e9a0, 0x13e9c4, 0x13ea14);

    // int LoadFileBG(char *path, void *dest, int *size): a background read in the first free slot of 32 (0x1CBB0C0,
    // 0x9C bytes each: busy, two words, the path (+ 0xC), dest (+ 0x8C), size (+ 0x90), first sector (+ 0x94),
    // sectors (+ 0x98)), the file's size given back. 0 when the path is empty, no slot is free or there is no such
    // file; a destination above RAM hangs, one not 64-byte aligned is printed. s4 path, s3 dest, s2 size, s1 the
    // file's header, s0 the slot.
    DC_ROUTINE(0x13eab0, "LoadFileBG__FPcP1Pi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x13eb24: goto slot;
        case 0x13eb80: goto hang;
        case 0x13ebc0: goto checked;
        case 0x13ebcc: goto found;
        case 0x13ebf4: goto named;
        default: break;
        }
        call.open(0x60, saves);
        r[20] = r[4], r[19] = r[5], r[18] = r[6];
        if (r[18].ud[0] != 0)
            word(call, r[18].uw[0]) = 0;
        if (r[20].ud[0] == 0)
        {
            r[2] = r[0];
            goto done;
        }
        r[2].ud[0] = sb(byte(call, r[20].uw[0]));
        if (r[2].ud[0] == 0)
        {
            r[2] = r[0];
            goto done;
        }
        r[2].ud[0] = 0x1cc0000;
        r[16].ud[0] = sx(0x1cbb0c0);
        r[3] = r[0];
        for (;;)
        {
            r[2].ud[0] = sd(r[3].ud[0]) < 32 ? 1u : 0u;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x13eb24))
                return;
        slot:
            r[2].ud[0] = sx(DC_FIELD(ReadBGRequest, busy, call.ram, r[16].uw[0]));
            if (r[2].ud[0] == 0)
                break;
            r[3].ud[0] = sx(r[3].uw[0] + 1);
            r[16].ud[0] = sx(r[16].uw[0] + 0x9c);
        }
        r[2].ud[0] = 0x20;
        if (r[3].ud[0] == 0x20)
        {
            r[2] = r[0];
            goto done;
        }
        r[1].ud[0] = sd(r[19].ud[0]) < 0x2000001 ? 1u : 0u;
        if (r[1].ud[0] == 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = sx(0x299078); // the destination's message
            if (call.callGuest(8, kPrintf, 0x13eb80))
                return;
            for (;;)
            {
            hang:
                if (call.checkpoint(32, 0x13eb80))
                    return;
            }
        }
        r[2].ud[0] = r[19].ud[0] & 0x3f;
        if (sd(r[19].ud[0]) < 0 && r[2].ud[0] != 0)
            r[2].ud[0] = sx(r[2].uw[0] - 0x40);
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = sx(0x299090); // the alignment's message
            r[5] = r[19], r[6] = r[20];
            if (call.callGuest(8, kPrintf, 0x13ebc0))
                return;
        }
    checked:
        r[4] = r[20];
        if (call.callGuest(8, 0x13e980, 0x13ebcc)) // SearchFile
            return;
    found:
        r[17] = r[2];
        if (r[17].ud[0] == 0)
        {
            r[2] = r[0];
            goto done;
        }
        r[4].ud[0] = sx(r[16].uw[0] + 0xc);
        r[5] = r[20];
        if (call.callGuest(8, kStrcpy, 0x13ebf4))
            return;
    named:
    {
        r[2].ud[0] = 1;
        DC_FIELD(ReadBGRequest, busy, call.ram, r[16].uw[0]) = 1;
        DC_FIELD(ReadBGRequest, readId, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(ReadBGRequest, done, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(ReadBGRequest, data, call.ram, r[16].uw[0]) = r[19].uw[0];
        r[2].ud[0] = sx(DC_FIELD(DataFileHeader, size, call.ram, r[17].uw[0]));
        DC_FIELD(ReadBGRequest, size, call.ram, r[16].uw[0]) = r[2].uw[0];
        if (r[18].ud[0] != 0)
        {
            r[2].ud[0] = sx(DC_FIELD(DataFileHeader, size, call.ram, r[17].uw[0]));
            word(call, r[18].uw[0]) = r[2].uw[0];
        }
        r[3].ud[0] = sx(DC_FIELD(DataFileHeader, sector, call.ram, r[17].uw[0]));
        r[2].ud[0] = get(world().fileDataSector);
        DC_FIELD(ReadBGRequest, firstSector, call.ram, r[16].uw[0]) = r[3].uw[0] + r[2].uw[0];
        DC_FIELD(ReadBGRequest, sectorCount, call.ram, r[16].uw[0]) = DC_FIELD(DataFileHeader, sectorCount, call.ram, r[17].uw[0]);
        r[2].ud[0] = 1;
    }
    done:
        call.close(0x60, saves);
    }
    DC_RESUMES(0x13eab0, 0x13eb24, 0x13eb80, 0x13ebc0, 0x13ebcc, 0x13ebf4);

    // NAME_TREE *create_word_tree(char *index, int size, char *tree): the tree built at `tree` from the index's
    // records (32 bytes each, the count its first word / 32): each record's path ('\' made '/') split at its '/'s,
    // each name below the last found (search_tree) or added (a 16-byte node: its name copied to the end of the area,
    // growing down from tree + size; add_tree); the last's file header (20 bytes after the nodes, copy_data_head).
    // The bytes left are printed. fp the record, s7 index, s6 the parent, s5 tree, s4 the node, s3 the path, s2 the
    // record's number, s1 the names' end, s0 the next node; the name at sp + 0xB0, size at sp + 0xAC.
    DC_ROUTINE(0x13efd0, "create_word_tree__FPciPc", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
                                                                    {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x13f05c: goto record;
        case 0x13f078: goto slash;
        case 0x13f0b4: goto name;
        case 0x13f0ec: goto searched;
        case 0x13f110: goto cleared;
        case 0x13f120: goto measured;
        case 0x13f138: goto copied;
        case 0x13f14c: goto added;
        case 0x13f174: goto headed;
        case 0x13f1d0: goto printed;
        default: break;
        }
        call.open(0x1b0, saves);
        {
            r[23] = r[4];
            DC_MEMBER(ArgSpills, r5, call.ram, call.sp() + 0xac) = r[5].uw[0];
            r[21] = r[6];
            r[16] = r[21];
            r[17].ud[0] = sx((r[6].uw[0] + r[5].uw[0]) - 1);
            w.fileTree = as(r[21].uw[0]);
            const uint32_t root = r[21].uw[0];
            r[2].ud[0] = sx(root);
            word(call, root + 0xc) = 0;
            word(call, root + 8) = 0;
            word(call, root + 4) = 0;
            r[3].ud[0] = sx(root + 0x10);
            word(call, root) = r[3].uw[0];
            byte(call, r[6].uw[0] + 0x10) = 0;
            r[16].ud[0] = sx(r[16].uw[0] + 0x20);
            r[2].ud[0] = sx(word(call, r[4].uw[0]) >> 5);
            w.fileCount = as(r[2].uw[0]);
            r[18] = r[0];
        }
        for (;;)
        {
            r[2].ud[0] = get(w.fileCount);
            r[2].ud[0] = sd(r[18].ud[0]) < sd(r[2].ud[0]) ? 1u : 0u;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x13f05c))
                return;
        record:
            r[30].ud[0] = sx(r[23].uw[0] + (r[18].uw[0] << 5));
            r[2].ud[0] = sx(word(call, r[30].uw[0]));
            r[4].ud[0] = sx(r[2].uw[0] + r[23].uw[0]);
            r[19] = r[4];
            for (;;)
            {
                r[2].ud[0] = sb(byte(call, r[19].uw[0]));
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x13f078))
                    return;
            slash:
                r[3].ud[0] = sb(static_cast<uint8_t>(r[2].ud[0]));
                r[2].ud[0] = 0x5c;
                if (r[3].ud[0] == 0x5c)
                {
                    r[2].ud[0] = 0x2f;
                    byte(call, r[19].uw[0]) = 0x2f;
                }
                r[19].ud[0] = sx(r[19].uw[0] + 1);
            }
            r[19] = r[4];
            r[4].ud[0] = sx(call.sp() + 0xb0);
            r[22].ud[0] = get(w.fileTree);
            for (;;)
            {
            name:
                r[3].ud[0] = sb(byte(call, r[19].uw[0]));
                r[2].ud[0] = 0x2f;
                if (r[3].ud[0] != 0x2f && r[3].ud[0] != 0)
                {
                    byte(call, r[4].uw[0]) = static_cast<uint8_t>(r[3].uw[0]);
                    r[19].ud[0] = sx(r[19].uw[0] + 1);
                    r[4].ud[0] = sx(r[4].uw[0] + 1);
                    if (call.checkpoint(32, 0x13f0b4))
                        return;
                    continue;
                }
                byte(call, r[4].uw[0]) = 0;
                r[2].ud[0] = sb(byte(call, call.sp() + 0xb0));
                if (r[2].ud[0] == 0)
                    break;
                r[4] = r[22];
                r[5].ud[0] = sx(call.sp() + 0xb0);
                if (call.callGuest(8, kSearchTree, 0x13f0ec)) // search_tree
                    return;
            searched:
                r[20] = r[2];
                if (r[20].ud[0] == 0)
                {
                    r[20] = r[16];
                    r[4] = r[16], r[5] = r[0], r[6].ud[0] = 0x10;
                    if (call.callGuest(8, 0x103568, 0x13f110)) // memset
                        return;
                cleared:
                    r[16].ud[0] = sx(r[16].uw[0] + 0x10);
                    r[4].ud[0] = sx(call.sp() + 0xb0);
                    if (call.callGuest(8, 0x105680, 0x13f120)) // strlen
                        return;
                measured:
                    r[2].ud[0] = sx(r[2].uw[0] + 1);
                    r[17].ud[0] = sx(r[17].uw[0] - r[2].uw[0]);
                    r[4] = r[17];
                    r[5].ud[0] = sx(call.sp() + 0xb0);
                    if (call.callGuest(8, kStrcpy, 0x13f138))
                        return;
                copied:
                    word(call, r[20].uw[0]) = r[17].uw[0];
                    r[4] = r[22], r[5] = r[20];
                    if (call.callGuest(8, 0x13ef80, 0x13f14c)) // add_tree
                        return;
                }
            added:
                r[22] = r[20];
                r[4].ud[0] = sx(call.sp() + 0xb0);
                r[2].ud[0] = sb(byte(call, r[19].uw[0]));
                if (r[2].ud[0] == 0)
                {
                    word(call, r[20].uw[0] + 4) = r[16].uw[0];
                    r[4].ud[0] = sx(word(call, r[20].uw[0] + 4));
                    r[5] = r[30];
                    if (call.callGuest(8, 0x13e950, 0x13f174)) // copy_data_head
                        return;
                headed:
                    r[16].ud[0] = sx(r[16].uw[0] + 0x14);
                    break;
                }
                r[19].ud[0] = sx(r[19].uw[0] + 1);
                if (call.checkpoint(32, 0x13f0b4))
                    return;
            }
            r[18].ud[0] = sx(r[18].uw[0] + 1);
        }
        r[3].ud[0] = sx(r[17].uw[0] - r[16].uw[0]);
        r[5].ud[0] = sx(DC_MEMBER(ArgSpills, r5, call.ram, call.sp() + 0xac) - r[3].uw[0]);
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = sx(0x2990d0); // the bytes used
        if (call.callGuest(8, kPrintf, 0x13f1d0))
            return;
    printed:
        r[2] = r[21];
        call.close(0x1b0, saves);
    }
    DC_RESUMES(0x13efd0, 0x13f05c, 0x13f078, 0x13f0b4, 0x13f0ec, 0x13f110, 0x13f120, 0x13f138, 0x13f14c, 0x13f174,
               0x13f1d0);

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
    DC_ROUTINE(0x13f560, "CDRead__FPcPUiPi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x13f584: goto found;
        case 0x13f5ac: goto read;
        case 0x13f5cc: goto taken;
        case 0x13f5e0: goto synced;
        case 0x13f5e8: goto ended;
        default: break;
        }
        call.open(0x50, saves);
        r[18] = r[5], r[17] = r[6];
        if (call.callGuest(8, 0x13e980, 0x13f584)) // SearchFile
            return;
    found:
        r[16] = r[2];
        if (r[16].ud[0] == 0)
        {
            r[2] = r[0];
            goto done;
        }
        DC_MEMBER(CDReadFrame, mode.tryCount, call.ram, call.sp() + 0x4c) = 0;
        r[2].ud[0] = 1;
        DC_MEMBER(CDReadFrame, mode.spindle, call.ram, call.sp() + 0x4d) = 1;
        DC_MEMBER(CDReadFrame, mode.dataPattern, call.ram, call.sp() + 0x4e) = 0;
        for (;;)
        {
        read:
            r[3].ud[0] = sx(word(call, r[16].uw[0] + 0xc));
            r[2].ud[0] = get(world().fileDataSector);
            r[4].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[5].ud[0] = sx(word(call, r[16].uw[0] + 0x10));
            r[6] = r[18];
            r[7].ud[0] = sx(call.sp() + 0x4c);
            if (call.callGuest(8, 0x10a4c0, 0x13f5cc)) // sceCdRead
                return;
        taken:
            if (r[2].ud[0] == 0)
            {
                if (call.checkpoint(32, 0x13f5ac))
                    return;
                continue;
            }
            r[4] = r[0];
            if (call.callGuest(8, kCdSync, 0x13f5e0))
                return;
        synced:
            if (call.callGuest(8, kCdGetError, 0x13f5e8))
                return;
        ended:
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x13f5ac))
                return;
        }
        if (r[17].ud[0] != 0)
        {
            r[2].ud[0] = sx(word(call, r[16].uw[0] + 8));
            word(call, r[17].uw[0]) = r[2].uw[0];
        }
        r[2].ud[0] = 1;
    done:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x13f560, 0x13f584, 0x13f5ac, 0x13f5cc, 0x13f5e0, 0x13f5e8);

    // int LoadPackFile(char *path, void *dest, int *size): the pack read whole (LoadFile2(path, dest, size, 0)) and
    // noted as the loaded one; 0 (and none loaded) when it could not be.
    DC_ROUTINE(0x13f6a0, "LoadPackFile__FPcPUiPi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        if (!call.from)
        {
            call.open(0x10, saves);
            world().filePack = as(r[5].uw[0]);
            r[7] = r[0];
            if (call.callGuest(8, 0x13f3d0, 0x13f6b8)) // LoadFile2
                return;
        }
        if (r[2].ud[0] == 0)
        {
            world().filePack = 0;
            r[2] = r[0];
        }
        else
            r[2].ud[0] = 1;
        call.close(0x10, saves);
    }
    DC_RESUMES(0x13f6a0, 0x13f6b8);

    // void *GetPackFile(char *name, int *size): the file in the loaded pack (GetPackFile(pack, name, size)).
    DC_ROUTINE(0x13f6f0, "GetPackFile__FPcPi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        if (call.from)
            goto found;
        call.open(0x10, saves);
        r[2] = r[4], r[6] = r[5];
        r[4].ud[0] = get(world().filePack);
        r[5] = r[2];
        if (call.callGuest(8, 0x13f720, 0x13f710)) // GetPackFile(pack, name, size)
            return;
    found:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x13f6f0, 0x13f710);

    // int LoadFile2(char *, void *, int *, int): a file read into a buffer (its size returned).
    DC_ROUTINE(0x13f3d0, "LoadFile2__FPcPvPii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x13f430: goto L13f430;
        case 0x13f48c: goto L13f48c;
        case 0x13f4b0: goto L13f4b0;
        case 0x13f4dc: goto L13f4dc;
        case 0x13f4f4: goto L13f4f4;
        case 0x13f528: goto L13f528;
        case 0x13f53c: goto L13f53c;
        default: break;
        }
        call.open(0x260, saves);
        r[18] = r[5];
        r[17] = r[6];
        if (r[17].ud[0] != 0)
        {
            word(call, r[17].uw[0]) = 0;
        }
        r[2].ud[0] = 0x250000;
        r[2].ud[0] = 0x251680;
        r[3].ud[0] = sx(call.sp() + 0x140);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        r[2].ud[0] = 0x250000;
        r[2].ud[0] = 0x251690;
        r[3].ud[0] = sx(call.sp() + 0x150);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        r[5] = r[4];
        r[6].ud[0] = sx(call.sp() + 0x40);
        goto L13f450;
    L13f430:
        r[3].ud[0] = static_cast<uint64_t>(sd(r[7].ud[0] << 56) >> 56);
        r[2].ud[0] = 0x3a;
        if (r[3].ud[0] != r[2].ud[0])
        {
            byte(call, r[6].uw[0]) = static_cast<uint8_t>(r[7].uw[0]);
            r[6].ud[0] = sx(r[6].uw[0] + 0x1);
            r[5].ud[0] = sx(r[5].uw[0] + 0x1);
        L13f450:
            r[7].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[5].uw[0])));
            if (r[7].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x13f430))
                    return;
                goto L13f430;
            }
        }
        if (r[7].ud[0] != 0)
        {
            r[4].ud[0] = sx(r[5].uw[0] + 0x1);
            goto L13f470;
        }
    L13f470:
        r[16] = r[4];
        r[4].ud[0] = sx(call.sp() + 0x40);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x299170;
        r[6].ud[0] = 4;
        if (call.callGuest(8, 0x103318, 0x13f48c)) // memcmp
            return;
    L13f48c:
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = 0x250000;
            r[4].ud[0] = 0x251580;
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = 0x299178;
            r[6].ud[0] = 4;
            if (call.callGuest(8, 0x103318, 0x13f4b0)) // memcmp
                return;
        L13f4b0:
            if (r[2].ud[0] != 0)
                goto L13f4b8;
        }
    L13f4b8:
        r[1].ud[0] = 0x2000000;
        r[1].ud[0] = sd(r[18].ud[0]) < sd(r[1].ud[0] | 0x1) ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x299078;
            if (call.callGuest(8, 0x104698, 0x13f4dc)) // printf
                return;
        L13f4dc:
            if (call.checkpoint(32, 0x13f4dc))
                return;
            goto L13f4dc;
        }
        r[2].ud[0] = 0x250000;
        r[6].ud[0] = 0x2516a0;
        r[5].ud[0] = sx(call.sp() + 0x160);
        r[4].ud[0] = 8;
        for (;;)
        {
        L13f4f4:
            lq(call.ram, r[6].uw[0], &r[3]);
            lq(call.ram, (r[6].uw[0] + 0x10), &r[2]);
            r[6].ud[0] = sx(r[6].uw[0] + 0x20);
            r[4].ud[0] = sx(r[4].uw[0] - 0x1);
            sq(call.ram, r[5].uw[0], &r[3]);
            sq(call.ram, (r[5].uw[0] + 0x10), &r[2]);
            r[5].ud[0] = sx(r[5].uw[0] + 0x20);
            if (sd(r[4].ud[0]) <= 0)
                break;
            if (call.checkpoint(32, 0x13f4f4))
                return;
        }
        r[4].ud[0] = sx(call.sp() + 0x160);
        r[5] = r[16];
        if (call.callGuest(8, 0x1052f0, 0x13f528)) // strcat
            return;
    L13f528:
        r[4].ud[0] = sx(call.sp() + 0x160);
        r[5] = r[18];
        r[6] = r[17];
        if (call.callGuest(8, 0x13f560, 0x13f53c)) // CDRead
            return;
    L13f53c:
        call.close(0x260, saves);
    }
    DC_RESUMES(0x13f3d0, 0x13f430, 0x13f48c, 0x13f4b0, 0x13f4dc, 0x13f4f4, 0x13f528, 0x13f53c);

    // void add_tree(NAME_TREE *, NAME_TREE *): a name added to a name tree (the pack files' headers).
    DC_ROUTINE(0x13ef80, "add_tree__FP9NAME_TREEP9NAME_TREE", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x13ef98: goto L13ef98;
        default: break;
        }
        r[3].ud[0] = sx(DC_FIELD(NameTree, firstChild, call.ram, r[4].uw[0]));
        if (r[3].ud[0] == 0)
        {
            DC_FIELD(NameTree, firstChild, call.ram, r[4].uw[0]) = r[5].uw[0];
        }
        else
        {
        L13ef98:
            r[4].ud[0] = sx(DC_FIELD(NameTree, next, call.ram, r[3].uw[0]));
            if (r[4].ud[0] == 0)
            {
                DC_FIELD(NameTree, next, call.ram, r[3].uw[0]) = r[5].uw[0];
                goto L13efbc;
            }
            r[3] = r[4];
            if (call.checkpoint(32, 0x13ef98))
                return;
            goto L13ef98;
        }
    L13efbc:
        return;
    }
    DC_RESUMES(0x13ef80, 0x13ef98);

    // void copy_data_head(DATA_HEADER *, DATA_HEADER_READ *): a pack file's header copied from its read form.
    DC_ROUTINE(0x13e950, "copy_data_head__FP11DATA_HEADERP16DATA_HEADER_READ", leaf, v0)
    {
        auto &r = call.ctx->r;
        DC_FIELD(DataFileHeader, pathOffset, call.ram, r[4].uw[0]) = DC_FIELD(DataFileRecord, pathOffset, call.ram, r[5].uw[0]);
        DC_FIELD(DataFileHeader, word04, call.ram, r[4].uw[0]) = DC_FIELD(DataFileRecord, word10, call.ram, r[5].uw[0]);
        DC_FIELD(DataFileHeader, size, call.ram, r[4].uw[0]) = DC_FIELD(DataFileRecord, size, call.ram, r[5].uw[0]);
        DC_FIELD(DataFileHeader, sector, call.ram, r[4].uw[0]) = DC_FIELD(DataFileRecord, sector, call.ram, r[5].uw[0]);
        r[3].ud[0] = sx(DC_FIELD(DataFileRecord, sectorCount, call.ram, r[5].uw[0]));
        DC_FIELD(DataFileHeader, sectorCount, call.ram, r[4].uw[0]) = r[3].uw[0];
        return;
    }

    // SearchPTS(unsigned int *, char *): it calls strcmp.
    DC_ROUTINE(0x13e4e0, "SearchPTS__FPUiPc", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x13e520: goto L13e520;
        case 0x13e564: goto L13e564;
        case 0x13e554: goto L13e554;
        default: break;
        }
        call.open(0x50, saves);
        r[17] = r[4];
        if (r[17].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[18].ud[0] = sx(r[17].uw[0] + 0x10);
            r[19] = r[5];
            goto L13e53c;
            for (;;)
            {
            L13e520:
                r[3].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0] << 56) >> 56);
                r[2].ud[0] = 0x2f;
                if (r[3].ud[0] == r[2].ud[0])
                {
                    r[19].ud[0] = sx(r[5].uw[0] + 0x1);
                }
                r[5].ud[0] = sx(r[5].uw[0] + 0x1);
            L13e53c:
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[5].uw[0])));
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x13e520))
                    return;
            }
            r[16] = {};
            goto L13e584;
            for (;;)
            {
            L13e554:
                r[4] = r[19];
                r[5] = r[18];
                if (call.callGuest(8, 0x105420, 0x13e564)) // strcmp
                    return;
            L13e564:
                if (r[2].ud[0] == 0)
                {
                    r[2].ud[0] = sx(r[17].uw[0] + word(call, r[18].uw[0] + 0x10));
                    goto L13e598;
                }
                r[16].ud[0] = sx(r[16].uw[0] + 0x1);
                r[18].ud[0] = sx(r[18].uw[0] + 0x30);
            L13e584:
                r[2].ud[0] = sd(r[16].ud[0]) < sd(sx(word(call, r[17].uw[0] + 0x4))) ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x13e554))
                    return;
            }
            r[2] = {};
        }
    L13e598:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x13e4e0, 0x13e520, 0x13e564, 0x13e554);

    // SearchPTS(unsigned int *, int): a leaf (no calls).
    DC_ROUTINE(0x13e5c0, "SearchPTS__FPUii", leaf, v0)
    {
        auto &r = call.ctx->r;
        if (r[4].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[2].ud[0] = sd(r[5].ud[0]) < sd(sx(word(call, r[4].uw[0] + 0x4))) ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[2] = {};
                goto L13e608;
            }
            r[2].ud[0] = sx(r[4].uw[0] + word(call, (r[4].uw[0] + (((r[5].uw[0] << 1) + r[5].uw[0]) << 4)) + 0x20));
        }
    L13e608:
        return;
    }

    // CDispCtrl::FadeOutStart(float): a leaf (no calls).
    DC_ROUTINE(0x13e610, "FadeOutStart__9CDispCtrlFf", leaf, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        DC_FIELD(CDispCtrl, speed, call.ram, r[4].uw[0]) = f[12];
        DC_FIELD(CDispCtrl, rate, call.ram, r[4].uw[0]) = 0;
        r[3].ud[0] = 1;
        DC_FIELD(CDispCtrl, mode, call.ram, r[4].uw[0]) = r[3].uw[0];
        return;
    }

    // CDispCtrl::FadeInStart(float): a leaf (no calls).
    DC_ROUTINE(0x13e630, "FadeInStart__9CDispCtrlFf", leaf, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        DC_FIELD(CDispCtrl, speed, call.ram, r[4].uw[0]) = f[12];
        DC_FIELD(CDispCtrl, rate, call.ram, r[4].uw[0]) = 0x43000000;
        r[3].ud[0] = 2;
        DC_FIELD(CDispCtrl, mode, call.ram, r[4].uw[0]) = r[3].uw[0];
        return;
    }

    // CDispCtrl::FadeInit(float): a leaf (no calls).
    DC_ROUTINE(0x13e650, "FadeInit__9CDispCtrlFf", leaf, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        DC_FIELD(CDispCtrl, rate, call.ram, r[4].uw[0]) = f[12];
        r[3].ud[0] = sx(0xffffffff);
        DC_FIELD(CDispCtrl, mode, call.ram, r[4].uw[0]) = r[3].uw[0];
        return;
    }

    // CDispCtrl::GetRate(): a leaf (no calls).
    DC_ROUTINE(0x13e670, "GetRate__9CDispCtrlFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        f[0] = DC_FIELD(CDispCtrl, rate, call.ram, r[4].uw[0]);
        return;
    }

    // CDispCtrl::FadeOut(sceVif1Packet *): it calls fptoui, MGFillBox.
    DC_ROUTINE(0x13e680, "FadeOut__9CDispCtrlFP13sceVif1Packet", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x13e760: goto L13e760;
        case 0x13e77c: goto L13e77c;
        case 0x13e734: goto L13e734;
        case 0x13e728: goto L13e728;
        default: break;
        }
        call.open(0x50, saves);
        r[18] = r[4];
        r[3].ud[0] = sx(DC_FIELD(CDispCtrl, mode, call.ram, r[4].uw[0]));
        r[2].ud[0] = 1;
        if (r[3].ud[0] != r[2].ud[0])
        {
            f[0] = DC_FIELD(CDispCtrl, rate, call.ram, r[18].uw[0]);
        }
        else
        {
            f[0] = DC_FIELD(CDispCtrl, rate, call.ram, r[18].uw[0]);
            f[2] = 0;
            {
                const bool c = bozo::ps2f::eq(f[2], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L13e6ec;
            }
            f[1] = DC_FIELD(CDispCtrl, speed, call.ram, r[18].uw[0]);
            {
                const bool c = bozo::ps2f::eq(f[2], f[1]);
                call.leaveCondition(c);
                if (!c)
                    goto L13e6ec;
            }
            goto L13e7cc;
        L13e6ec:
            f[0] = DC_FIELD(CDispCtrl, rate, call.ram, r[18].uw[0]);
            f[1] = bozo::fadd(call.ctx, f[0], DC_FIELD(CDispCtrl, speed, call.ram, r[18].uw[0]));
            DC_FIELD(CDispCtrl, rate, call.ram, r[18].uw[0]) = f[1];
            r[2].ud[0] = 0x43000000;
            f[0] = r[2].uw[0];
            {
                const bool c = bozo::ps2f::le(f[1], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L13e71c;
            }
            DC_FIELD(CDispCtrl, rate, call.ram, r[18].uw[0]) = r[2].uw[0];
        L13e71c:
            r[16] = {};
            goto L13e790;
            for (;;)
            {
            L13e728:
                r[17] = {};
                goto L13e780;
                for (;;)
                {
                L13e734:
                    DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x40) = r[16].uw[0] << 4;
                    DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x44) = r[17].uw[0] << 4;
                    DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x48) = 0x400;
                    r[2].ud[0] = 0x200;
                    DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x4c) = r[2].uw[0];
                    f[12] = DC_FIELD(CDispCtrl, rate, call.ram, r[18].uw[0]);
                    if (call.callGuest(8, 0x111140, 0x13e760)) // fptoui
                        return;
                L13e760:
                    r[4].ud[0] = sx(call.sp() + 0x40);
                    r[5] = {};
                    r[6] = {};
                    r[7] = {};
                    r[8] = r[2];
                    if (call.callGuest(8, 0x12fa70, 0x13e77c)) // MGFillBox
                        return;
                L13e77c:
                    r[17].ud[0] = sx(r[17].uw[0] + 0x20);
                L13e780:
                    r[2].ud[0] = sd(r[17].ud[0]) < 224 ? 1 : 0;
                    if (r[2].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x13e734))
                        return;
                }
                r[16].ud[0] = sx(r[16].uw[0] + 0x40);
            L13e790:
                r[2].ud[0] = sd(r[16].ud[0]) < 640 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x13e728))
                    return;
            }
            f[1] = DC_FIELD(CDispCtrl, rate, call.ram, r[18].uw[0]);
            r[2].ud[0] = 0x43000000;
            f[0] = r[2].uw[0];
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L13e7c4;
            }
            DC_FIELD(CDispCtrl, rate, call.ram, r[18].uw[0]) = r[2].uw[0];
            DC_FIELD(CDispCtrl, speed, call.ram, r[18].uw[0]) = 0;
        L13e7c4:
            f[0] = DC_FIELD(CDispCtrl, rate, call.ram, r[18].uw[0]);
        }
    L13e7cc:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x13e680, 0x13e760, 0x13e77c, 0x13e734, 0x13e728);

    // CDispCtrl::FadeIn(sceVif1Packet *): it calls fptoui, MGFillBox.
    DC_ROUTINE(0x13e7f0, "FadeIn__9CDispCtrlFP13sceVif1Packet", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x13e8cc: goto L13e8cc;
        case 0x13e8e8: goto L13e8e8;
        case 0x13e8a0: goto L13e8a0;
        case 0x13e894: goto L13e894;
        default: break;
        }
        call.open(0x50, saves);
        r[18] = r[4];
        r[3].ud[0] = sx(DC_FIELD(CDispCtrl, mode, call.ram, r[4].uw[0]));
        r[2].ud[0] = 2;
        if (r[3].ud[0] != r[2].ud[0])
        {
            f[0] = DC_FIELD(CDispCtrl, rate, call.ram, r[18].uw[0]);
        }
        else
        {
            f[0] = DC_FIELD(CDispCtrl, rate, call.ram, r[18].uw[0]);
            f[2] = 0;
            {
                const bool c = bozo::ps2f::eq(f[2], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L13e85c;
            }
            f[1] = DC_FIELD(CDispCtrl, speed, call.ram, r[18].uw[0]);
            {
                const bool c = bozo::ps2f::eq(f[2], f[1]);
                call.leaveCondition(c);
                if (!c)
                    goto L13e85c;
            }
            goto L13e934;
        L13e85c:
            f[0] = DC_FIELD(CDispCtrl, rate, call.ram, r[18].uw[0]);
            f[1] = bozo::fsub(call.ctx, f[0], DC_FIELD(CDispCtrl, speed, call.ram, r[18].uw[0]));
            DC_FIELD(CDispCtrl, rate, call.ram, r[18].uw[0]) = f[1];
            f[0] = 0;
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L13e888;
            }
            DC_FIELD(CDispCtrl, rate, call.ram, r[18].uw[0]) = 0;
        L13e888:
            r[16] = {};
            goto L13e8fc;
            for (;;)
            {
            L13e894:
                r[17] = {};
                goto L13e8ec;
                for (;;)
                {
                L13e8a0:
                    DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x40) = r[16].uw[0] << 4;
                    DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x44) = r[17].uw[0] << 4;
                    DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x48) = 0x400;
                    r[2].ud[0] = 0x200;
                    DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x4c) = r[2].uw[0];
                    f[12] = DC_FIELD(CDispCtrl, rate, call.ram, r[18].uw[0]);
                    if (call.callGuest(8, 0x111140, 0x13e8cc)) // fptoui
                        return;
                L13e8cc:
                    r[4].ud[0] = sx(call.sp() + 0x40);
                    r[5] = {};
                    r[6] = {};
                    r[7] = {};
                    r[8] = r[2];
                    if (call.callGuest(8, 0x12fa70, 0x13e8e8)) // MGFillBox
                        return;
                L13e8e8:
                    r[17].ud[0] = sx(r[17].uw[0] + 0x20);
                L13e8ec:
                    r[2].ud[0] = sd(r[17].ud[0]) < 224 ? 1 : 0;
                    if (r[2].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x13e8a0))
                        return;
                }
                r[16].ud[0] = sx(r[16].uw[0] + 0x40);
            L13e8fc:
                r[2].ud[0] = sd(r[16].ud[0]) < 640 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x13e894))
                    return;
            }
            f[1] = DC_FIELD(CDispCtrl, rate, call.ram, r[18].uw[0]);
            f[0] = 0;
            {
                const bool c = bozo::ps2f::le(f[1], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L13e92c;
            }
            DC_FIELD(CDispCtrl, rate, call.ram, r[18].uw[0]) = 0;
            DC_FIELD(CDispCtrl, speed, call.ram, r[18].uw[0]) = 0;
        L13e92c:
            f[0] = DC_FIELD(CDispCtrl, rate, call.ram, r[18].uw[0]);
        }
    L13e934:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x13e7f0, 0x13e8cc, 0x13e8e8, 0x13e8a0, 0x13e894);

    // InitMemoryFile(): a leaf (no calls).
    DC_ROUTINE(0x13f350, "InitMemoryFile__Fv", leaf, v0)
    {
        return;
    }

    // LoadFile(char *, void *, int *): it calls LoadFile2, printf, __assert.
    DC_ROUTINE(0x13f360, "LoadFile__FPcPvPi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x13f37c: goto L13f37c;
        case 0x13f398: goto L13f398;
        case 0x13f3b4: goto L13f3b4;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        r[7] = {};
        if (call.callGuest(8, 0x13f3d0, 0x13f37c)) // LoadFile2
            return;
    L13f37c:
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x299150;
            r[5] = r[16];
            if (call.callGuest(8, 0x104698, 0x13f398)) // printf
                return;
        L13f398:
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x299138;
            r[5].ud[0] = 0x2e4;
            r[2].ud[0] = 0x2a0000;
            r[6].ud[0] = 0x299140;
            if (call.callGuest(8, 0x1001e0, 0x13f3b4)) // __assert
                return;
        }
    L13f3b4:
        r[2].ud[0] = 1;
        call.close(0x20, saves);
    }
    DC_RESUMES(0x13f360, 0x13f37c, 0x13f398, 0x13f3b4);

    // WriteFile(char *, void *, int): it calls sceOpen, sceWrite, sceClose.
    DC_ROUTINE(0x13f620, "WriteFile__FPcPvi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x13f648: goto L13f648;
        case 0x13f674: goto L13f674;
        case 0x13f680: goto L13f680;
        default: break;
        }
        call.open(0x40, saves);
        r[18] = r[5];
        r[17] = r[6];
        r[5].ud[0] = 0x602;
        if (call.callGuest(8, 0x117e18, 0x13f648)) // sceOpen
            return;
    L13f648:
        r[16] = r[2];
        if (sd(r[16].ud[0]) < 0)
        {
            r[2] = {};
        }
        else
        {
            r[4] = r[16];
            r[5] = r[18];
            r[6] = r[17];
            if (call.callGuest(8, 0x118460, 0x13f674)) // sceWrite
                return;
        L13f674:
            r[4] = r[16];
            if (call.callGuest(8, 0x117fd8, 0x13f680)) // sceClose
                return;
        L13f680:
            r[2].ud[0] = 1;
        }
        call.close(0x40, saves);
    }
    DC_RESUMES(0x13f620, 0x13f648, 0x13f674, 0x13f680);

    // GetPackFile(unsigned int *, char *, int *): it calls strcasecmp.
    DC_ROUTINE(0x13f720, "GetPackFile__FPUiPcPi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x13f758: goto L13f758;
        case 0x13f79c: goto L13f79c;
        case 0x13f78c: goto L13f78c;
        default: break;
        }
        call.open(0x40, saves);
        r[16] = r[6];
        if (r[4].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[17] = r[5];
            goto L13f774;
            for (;;)
            {
            L13f758:
                r[3].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0] << 56) >> 56);
                r[2].ud[0] = 0x2f;
                if (r[3].ud[0] == r[2].ud[0])
                {
                    r[17].ud[0] = sx(r[5].uw[0] + 0x1);
                }
                r[5].ud[0] = sx(r[5].uw[0] + 0x1);
            L13f774:
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[5].uw[0])));
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x13f758))
                    return;
            }
            r[18] = r[4];
            goto L13f7cc;
            for (;;)
            {
            L13f78c:
                r[4] = r[18];
                r[5] = r[17];
                if (call.callGuest(8, 0x105238, 0x13f79c)) // strcasecmp
                    return;
            L13f79c:
                if (r[2].ud[0] == 0)
                {
                    r[2].ud[0] = sx(r[18].uw[0] + word(call, r[18].uw[0] + 0x40));
                    if (r[16].ud[0] != 0)
                    {
                        r[3].ud[0] = sx(word(call, r[18].uw[0] + 0x44));
                        word(call, r[16].uw[0]) = r[3].uw[0];
                    }
                    goto L13f7dc;
                }
                r[2].ud[0] = sx(word(call, r[18].uw[0] + 0x48));
                r[18].ud[0] = sx(r[18].uw[0] + r[2].uw[0]);
            L13f7cc:
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[18].uw[0])));
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x13f78c))
                    return;
            }
            r[2] = {};
        }
    L13f7dc:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x13f720, 0x13f758, 0x13f79c, 0x13f78c);

    // GetPackFile(unsigned int *, int, char **, int *): a leaf (no calls).
    DC_ROUTINE(0x13f800, "GetPackFile__FPUiiPPcPi", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x13f820: goto L13f820;
        default: break;
        }
        if (r[4].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[3] = {};
            goto L13f858;
            for (;;)
            {
            L13f820:
                if (r[5].ud[0] == r[3].ud[0])
                {
                    r[2].ud[0] = sx(r[4].uw[0] + word(call, r[4].uw[0] + 0x40));
                    if (r[7].ud[0] != 0)
                    {
                        r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x44));
                        word(call, r[7].uw[0]) = r[3].uw[0];
                    }
                    word(call, r[6].uw[0]) = r[4].uw[0];
                    goto L13f868;
                }
                r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x48));
                r[4].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
                r[3].ud[0] = sx(r[3].uw[0] + 0x1);
            L13f858:
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[4].uw[0])));
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x13f820))
                    return;
            }
            r[2] = {};
        }
    L13f868:
        return;
    }
    DC_RESUMES(0x13f800, 0x13f820);
}
