// The disc's files (the original's file.cpp): DATA.HD2, the archive's index, read at boot (InitCDFile) into a tree of
// names (create_word_tree: each path's directories and file a node, found by search_tree); a file is then found by
// path (SearchFile) and read from DATA.DAT by sector (CDRead), now or in the background (LoadFileBG's slots, served by
// ReadBG); a pack's files are found inside the pack last loaded (LoadPackFile, GetPackFile). What they share (the
// tree, its file count, DATA.DAT's first sector, the loaded pack) left guest RAM for the native world (world.h:
// file...), so every routine that reads or writes it is here, written register by register and resumable at each of
// its calls. The tree and the slots stay in guest memory, the original's.
#include "dc/decomp/ps2float.h"
#include "dc/decomp/functions.h"
#include "dc/decomp/globals.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"
#include "dc/decomp/world.h"

#include "bozo/recomp.h"

#include <cstdint>
#include <initializer_list>

namespace dc::game
{
    using namespace decomp;

    // DATA_HEADER *SearchFile(char *path): the path's node, directory by directory from the tree's root (each name
    // up to a '/' copied to sp + 0x20 and looked up below the last: search_tree); its file's header (+ 4), 0 when a
    // name is not there. s0 the path.
    DC_FUNCTION(0x13e980, "SearchFile__FPc", int, SearchFile, (Pointer<char> path))
    {
        Frame<0x120> frame;
        Pointer<char> text(frame + 0x20);
        Pointer<char> text2 = path;
        Pointer<uint8_t> bytes = text.as<uint8_t>();
        Pointer<NameTree> fileTree = world().fileTree;
        for (;;)
        {
            int letter = *text2;
            if (!letter)
                break;
            loopTurned();
            if (int8_t(uint8_t(letter)) != 47)
            {
                *bytes = letter;
                text2++;
                bytes++;
            }
            else
            {
                *bytes = 0;
                fileTree = search_tree(fileTree, text);
                if (!fileTree)
                    return 0;
                text2++;
                bytes = text.as<uint8_t>();
            }
        }
        *bytes = 0;
        Pointer<NameTree> node = search_tree(fileTree, text);
        if (node)
            return node->dataHead;
        return 0;
    }

    // int LoadFileBG(char *path, void *dest, int *size): a background read in the first free slot of 32 (0x1CBB0C0,
    // 0x9C bytes each: busy, two words, the path (+ 0xC), dest (+ 0x8C), size (+ 0x90), first sector (+ 0x94),
    // sectors (+ 0x98)), the file's size given back. 0 when the path is empty, no slot is free or there is no such
    // file; a destination above RAM hangs, one not 64-byte aligned is printed. s4 path, s3 dest, s2 size, s1 the
    // file's header, s0 the slot.
    DC_FUNCTION(0x13eab0, "LoadFileBG__FPcP1Pi", int, LoadFileBG, (Pointer<char> path, int dest, Pointer<int> size))
    {
        if (size)
            *size = 0;
        if (!path)
            return 0;
        if (!*path)
            return 0;
        Pointer<ReadBGRequest> readBGRequest = bg_read_info;
        int i = 0;
        for (; turn(i < 32); i++, readBGRequest++)
        {
            if (!readBGRequest->busy)
                break;
        }
        if (i == 32)
            return 0;
        if (dest >= 0x2000001)
        {
            printf("address error\n", dest, size);
            for (;;)
                loopTurned();
        }
        i = dest & 63;
        if (dest < 0 && i)
            i -= 64;
        if (i)
            printf(0x299090, dest, path);
        Pointer<DataFileHeader> file(SearchFile(path));
        if (!file)
            return 0;
        strcpy(AddressOf(readBGRequest, path[0]), path);
        readBGRequest->busy = 1;
        readBGRequest->readId = 0;
        readBGRequest->done = 0;
        readBGRequest->data = dest;
        readBGRequest->size = file->size;
        if (size)
            *size = file->size;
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
    DC_FUNCTION(0x13efd0, "create_word_tree__FPciPc", void, create_word_tree, (Pointer<int> index, int size, int tree))
    {
        Frame<0x1b0> frame;
        Pointer<char> text(frame + 0xb0);
        World &w = world();
        uint32_t dataEnd = size;
        int name2 = tree + size - 1;
        w.fileTree = Pointer<NameTree>(tree);
        *Pointer<uint32_t>(tree + 12) = 0;
        *Pointer<uint32_t>(tree + 8) = 0;
        *Pointer<uint32_t>(tree + 4) = 0;
        *Pointer<uint32_t>(tree) = tree + 16;
        *Pointer<uint8_t>(tree + 16) = 0;
        int dataHead = tree + 32;
        w.fileCount = uint32_t(*index) >> 5;
        int fileCount = 0;
        for (;;)
        {
            if (fileCount >= w.fileCount)
            {
                printf("file header size = %d\n", dataEnd - (name2 - dataHead));
                return;
            }
            loopTurned();
            int address = index[fileCount * 8] + index.address;
            Pointer<uint8_t> bytes(address);
            for (;;)
            {
                int letter = int8_t(*bytes);
                if (!letter)
                    break;
                loopTurned();
                if (int8_t(uint8_t(letter)) == 92)
                    *bytes = 47;
                bytes++;
            }
            bytes = Pointer<uint8_t>(address);
            Pointer<uint8_t> bytes2 = text.as<uint8_t>();
            Pointer<NameTree> fileTree = w.fileTree;
            for (;;)
            {
                address = int8_t(*bytes);
                if (address != 47 && address)
                {
                    *bytes2 = address;
                    bytes++;
                    bytes2++;
                    loopTurned();
                }
                else
                {
                    *bytes2 = 0;
                    if (!text[0])
                        break;
                    Pointer<NameTree> node = search_tree(fileTree, text);
                    if (!node)
                    {
                        node = Pointer<NameTree>(dataHead);
                        memset(dataHead, 0, 16);
                        dataHead += 16;
                        name2 -= strlen(text) + 1;
                        strcpy(name2, text);
                        node->name = name2;
                        add_tree(fileTree, node);
                    }
                    fileTree = node;
                    bytes2 = text.as<uint8_t>();
                    if (!*bytes)
                    {
                        node->dataHead = dataHead;
                        copy_data_head(node->dataHead, index + fileCount * 8);
                        dataHead += 20;
                        break;
                    }
                    bytes++;
                    loopTurned();
                }
            }
            fileCount++;
        }
    }

    // void InitCDFile(): DATA.DAT found on the disc (sceCdSearchFile, again until found and the drive is idle with no
    // error), its first sector noted; DATA.HD2 read whole into the frame (sp + 0x30; sceOpen, its size from sceLseek,
    // sceRead) and its tree built at 0x1C7B0C0 (0x40000 bytes); no pack loaded. s1 the index's size, s0 the file; the
    // sceCdlFILE at sp + 0x4B030.
    DC_FUNCTION(0x13f210, "InitCDFile__Fv", void, InitCDFile, ())
    {
        Frame<0x4b050> frame;
        Pointer<InitCDFileFrame> initCDFileFrame(frame + 0x0);
        Pointer<char> index(frame + 0x30);
        World &w = world();
        w.filePack = nullptr;
        for (;;)
        {
            if (!sceCdSearchFile(frame + 0x4b030, "\\DATA.DAT;1"))
                loopTurned();
            else
            {
                at_10ad98(0);
                if (!sceCdGetError())
                    break;
                loopTurned();
            }
        }
        w.fileDataSector = initCDFileFrame->dataFileLsn;
        int handle = sceOpen("cdrom0:\\DATA.HD2;1", 1);
        if (handle < 0)
        {
            printf("File open error \"\"\n \n \n");
            game_assert("etc.cpp", 556);
        }
        int at_1180d = at_1180d0(handle, 0, 2);
        at_1180d0(handle, 0, 0);
        sceRead(handle, index.address, at_1180d);
        sceClose(handle);
        create_word_tree(index, 0x40000, header_buff);
    }

    // int CDRead(char *path, void *dest, int *size): the file read now (sceCdRead from its sector, again until the
    // drive takes it and ends with no error; the mode at sp + 0x4C: 0 tries, 1 speed, 0 pattern), its size given
    // back. 0 when there is no such file. s2 dest, s1 size, s0 the file's header.
    DC_FUNCTION(0x13f560, "CDRead__FPcPUiPi", int, CDRead, (Pointer<char> path, Pointer<int> dest, Pointer<int> size))
    {
        Frame<0x50> frame;
        Pointer<CDReadFrame> dReadFrame(frame + 0x0);
        Pointer<int> file(SearchFile(path));
        if (!file)
            return 0;
        dReadFrame->mode.tryCount = 0;
        dReadFrame->mode.spindle = 1;
        dReadFrame->mode.dataPattern = 0;
        for (;;)
        {
            if (!sceCdRead(file[3] + world().fileDataSector, file[4], dest.address, frame + 0x4c))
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
            *size = file[2];
        return 1;
    }

    // int LoadPackFile(char *path, void *dest, int *size): the pack read whole (LoadFile2(path, dest, size, 0)) and
    // noted as the loaded one; 0 (and none loaded) when it could not be.
    DC_FUNCTION(0x13f6a0, "LoadPackFile__FPcPUiPi", void, LoadPackFile, (Pointer<char> path, Pointer<int> dest, Pointer<int> size))
    {
        World &w = world();
        w.filePack = dest;
        if (LoadFile2(path, dest, size, 0))
            return;
        w.filePack = nullptr;
    }

    // void *GetPackFile(char *name, int *size): the file in the loaded pack (GetPackFile(pack, name, size)).
    DC_FUNCTION(0x13f6f0, "GetPackFile__FPcPi", int, GetPackFile, (Pointer<char> name, Pointer<int> size))
    {
        return GetPackFile2(world().filePack, name, size);
    }

    // int LoadFile2(char *, void *, int *, int): a file read into a buffer (its size returned).
    DC_FUNCTION(0x13f3d0, "LoadFile2__FPcPvPii", int, LoadFile2, (Pointer<char> file, int dest, Pointer<int> size, int unused))
    {
        Frame<0x260> frame;
        Pointer<uint8_t> bytes(frame + 0x40);
        Pointer<uint32_t> values(frame + 0x140);
        Pointer<char> path(frame + 0x160);
        if (size)
            *size = 0;
        copyBytes(values, "sim:", 32);
        Pointer<char> text = file;
        Pointer<uint8_t> bytes2 = bytes.as<uint8_t>();
        int letter;
        for (;;)
        {
            letter = *text;
            if (!letter)
                break;
            loopTurned();
            if (int8_t(letter) == 58)
                break;
            *bytes2 = letter;
            bytes2++;
            text++;
        }
        if (letter)
            file = text + 1;
        if (memcmp(bytes, "host", 4))
            memcmp(g_CurrentDir, "host:", 4);
        if (dest >= 0x2000001)
        {
            printf("address error\n");
            for (;;)
                loopTurned();
        }
        copyBlock(path, 0x2516a0, 256, 32);
        strcat(path, file);
        return CDRead(path, dest, size);
    }

    // void add_tree(NAME_TREE *, NAME_TREE *): a name added to a name tree (the pack files' headers).
    DC_FUNCTION(0x13ef80, "add_tree__FP9NAME_TREEP9NAME_TREE", void, add_tree, (Pointer<NameTree> nameTree, Pointer<NameTree> firstChild))
    {
        Pointer<NameTree> firstChild2 = nameTree->firstChild;
        if (!firstChild2)
        {
            nameTree->firstChild = firstChild;
            return;
        }
        for (;; loopTurned())
        {
            if (!firstChild2->next)
            {
                firstChild2->next = firstChild;
                return;
            }
            firstChild2 = firstChild2->next;
        }
    }

    // void copy_data_head(DATA_HEADER *, DATA_HEADER_READ *): a pack file's header copied from its read form.
    DC_FUNCTION(0x13e950, "copy_data_head__FP11DATA_HEADERP16DATA_HEADER_READ", void, copy_data_head, (Pointer<DataFileHeader> dataFileHeader, Pointer<DataFileRecord> dataFileRecord))
    {
        dataFileHeader->pathOffset = dataFileRecord->pathOffset;
        dataFileHeader->word04 = dataFileRecord->word10;
        dataFileHeader->size = dataFileRecord->size;
        dataFileHeader->sector = dataFileRecord->sector;
        dataFileHeader->sectorCount = dataFileRecord->sectorCount;
    }

    // SearchPTS(unsigned int *, char *): it calls strcmp.
    DC_FUNCTION(0x13e4e0, "SearchPTS__FPUiPc", int, SearchPTS, (Pointer<int> edPtsBuffer, Pointer<char> mapPartsInfo))
    {
        if (!edPtsBuffer)
            return 0;
        Pointer<int> words = edPtsBuffer + 4;
        int address = mapPartsInfo.address;
        for (;;)
        {
            int letter = *mapPartsInfo;
            if (!letter)
                break;
            loopTurned();
            if (int8_t(letter) == 47)
                address = int((mapPartsInfo + 1).address);
            mapPartsInfo++;
        }
        for (int i = 0; turn(i < edPtsBuffer[1]); i++, words += 12)
        {
            if (!strcmp(address, words))
                return edPtsBuffer.address + words[4];
        }
        return 0;
    }

    // SearchPTS(unsigned int *, int): a leaf (no calls).
    DC_FUNCTION(0x13e5c0, "SearchPTS__FPUii", int, SearchPTS2, (Pointer<int> pts, int index))
    {
        if (!pts)
            return 0;
        if (index >= pts[1])
            return 0;
        return pts.address + pts[index * 12 + 8];
    }

    // CDispCtrl::FadeOutStart(float): a leaf (no calls).
    DC_FUNCTION(0x13e610, "FadeOutStart__9CDispCtrlFf", void, CDispCtrl_FadeOutStart, (Pointer<CDispCtrl> self, Float speed2))
    {
        self->speed = speed2;
        self->rate = 0.0f;
        self->mode = 1;
    }

    // CDispCtrl::FadeInStart(float): a leaf (no calls).
    DC_FUNCTION(0x13e630, "FadeInStart__9CDispCtrlFf", void, CDispCtrl_FadeInStart, (Pointer<CDispCtrl> self, Float speed2))
    {
        self->speed = speed2;
        self->rate = 128.0f;
        self->mode = 2;
    }

    // CDispCtrl::FadeInit(float): a leaf (no calls).
    DC_FUNCTION(0x13e650, "FadeInit__9CDispCtrlFf", void, CDispCtrl_FadeInit, (Pointer<CDispCtrl> self, Float rate))
    {
        self->rate = rate;
        self->mode = -1;
    }

    // CDispCtrl::GetRate(): a leaf (no calls).
    DC_FUNCTION(0x13e670, "GetRate__9CDispCtrlFv", Float, CDispCtrl_GetRate, (Pointer<CDispCtrl> self))
    {
        return self->rate;
    }

    // CDispCtrl::FadeOut(sceVif1Packet *): it calls fptoui, MGFillBox.
    DC_FUNCTION(0x13e680, "FadeOut__9CDispCtrlFP13sceVif1Packet", void, CDispCtrl_FadeOut, (Pointer<CDispCtrl> self, int packet))
    {
        if (self->mode != 1)
            return;
        if (0.0f == self->rate && 0.0f == self->speed)
            return;
        Float rate = self->rate + self->speed;
        self->rate = rate;
        if (rate > 128.0f)
            self->rate = 128.0f;
        for (int i = 0; turn(i < 640); i += 64)
        {
            for (int i2 = 0; turn(i2 < 224); i2 += 32)
            {
                MGFillBox(Rect(i << 4, i2 << 4, 1024, 512), 0, 0, 0, fptoui(self->rate));
            }
        }
        if (self->rate >= 128.0f)
        {
            self->rate = 128.0f;
            self->speed = 0.0f;
        }
    }

    // CDispCtrl::FadeIn(sceVif1Packet *): it calls fptoui, MGFillBox.
    DC_FUNCTION(0x13e7f0, "FadeIn__9CDispCtrlFP13sceVif1Packet", void, CDispCtrl_FadeIn, (Pointer<CDispCtrl> self, int packet))
    {
        if (self->mode != 2)
            return;
        if (0.0f == self->rate && 0.0f == self->speed)
            return;
        Float rate = self->rate - self->speed;
        self->rate = rate;
        if (rate < 0.0f)
            self->rate = 0.0f;
        for (int i = 0; turn(i < 640); i += 64)
        {
            for (int i2 = 0; turn(i2 < 224); i2 += 32)
            {
                MGFillBox(Rect(i << 4, i2 << 4, 1024, 512), 0, 0, 0, fptoui(self->rate));
            }
        }
        if (self->rate <= 0.0f)
        {
            self->rate = 0.0f;
            self->speed = 0.0f;
        }
    }

    // InitMemoryFile(): a leaf (no calls).
    DC_FUNCTION(0x13f350, "InitMemoryFile__Fv", void, InitMemoryFile, ())
    {
    }

    // LoadFile(char *, void *, int *): it calls LoadFile2, printf, __assert.
    DC_FUNCTION(0x13f360, "LoadFile__FPcPvPi", int, LoadFile, (Pointer<char> file, int readBuffer, Pointer<int> size))
    {
        if (LoadFile2(file, readBuffer, size, 0))
            return 1;
        printf("File open error \"%s\"\n \n \n", file);
        game_assert("etc.cpp", 740);
        return 1;
    }

    // WriteFile(char *, void *, int): it calls sceOpen, sceWrite, sceClose.
    DC_FUNCTION(0x13f620, "WriteFile__FPcPvi", void, WriteFile, (Pointer<char> fileName, int data, int size))
    {
        int handle = sceOpen(fileName, 1538, size);
        if (handle < 0)
            return;
        sceWrite(handle, data, size);
        sceClose(handle);
    }

    // GetPackFile(unsigned int *, char *, int *): it calls strcasecmp.
    DC_FUNCTION(0x13f720, "GetPackFile__FPUiPcPi", int, GetPackFile2, (Pointer<int> readBuffer, Pointer<char> fileName, Pointer<int> size))
    {
        if (!readBuffer)
            return 0;
        int address = fileName.address;
        for (;;)
        {
            int letter = *fileName;
            if (!letter)
                break;
            loopTurned();
            if (int8_t(letter) == 47)
                address = int((fileName + 1).address);
            fileName++;
        }
        int address2 = readBuffer.address;
        for (;;)
        {
            if (!*Pointer<uint8_t>(address2))
                return 0;
            loopTurned();
            if (!strcasecmp(address2, address))
                break;
            address2 += int(*Pointer<uint32_t>(address2 + 72));
        }
        int result = address2 + *Pointer<uint32_t>(address2 + 64);
        if (!size)
            return result;
        *size = *Pointer<uint32_t>(address2 + 68);
        return result;
    }

    // GetPackFile(unsigned int *, int, char **, int *): a leaf (no calls).
    DC_FUNCTION(0x13f800, "GetPackFile__FPUiiPPcPi", int, GetPackFile3, (int pack, int fileNo, Pointer<int> out, Pointer<int> out2))
    {
        if (!pack)
            return 0;
        int count = 0;
        for (;;)
        {
            if (!*Pointer<uint8_t>(pack))
                return 0;
            loopTurned();
            if (fileNo == count)
                break;
            pack += int(*Pointer<uint32_t>(pack + 72));
            count++;
        }
        int result = pack + *Pointer<uint32_t>(pack + 64);
        if (out2)
            *out2 = *Pointer<uint32_t>(pack + 68);
        *out = pack;
        return result;
    }
}
