// The save menu: its textures and memory card icon loaded once (SaveMenuTextureEnter), its screen (DrawMenuSave) and
// each of the twelve slots, a saved game's board (DrawSaveBoard) or an empty one (DrawNewFileTemplete). What they keep
// in globals (the menu's texture and the cursor's breathing counter with its first-call byte) left guest RAM for the
// native world (world.h: save...); these are its only readers and writers. The menu's own state is a typed record of
// the native world (world.h: SaveMenu, was 0x1DA8AD0); the slots (the memory card access object, 0x1DA8280) stay in
// guest memory.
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

    // int SaveMenuTextureEnter(): once the menu's background file is read (0, while it is not), its texture block
    // loaded, the menu's texture and the boards' four looked up, the menu's messages set (fade 0 or 2), the menu's
    // window state set, and the memory card's icon (the file's three parts) made. 1.
    DC_FUNCTION(0x222640, "SaveMenuTextureEnter__Fv", int, SaveMenuTextureEnter, ())
    {
        Frame<0xc0> frame;
        Pointer<SaveMenuTextureEnterFrame> saveMenuTextureEnterFrame(frame + 0x0);
        World &w = world();
        ReadBG();
        if (ReadBGSync())
            return 0;
        int i = 0x293fe0;
        int i2 = frame + 0x50;
        int i3 = 2;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            i += 16;
            i3--;
            *Pointer<Quad>(i2) = quad;
            i2 += 16;
        } while (turn(i3 > 0));
        *Pointer<uint32_t>(i2) = *Pointer<uint32_t>(i);
        int textureId = w.saveMenu.textureId;
        *Pointer<uint32_t>(frame + 0x54) = textureId;
        *Pointer<uint32_t>(frame + 0x60) = textureId;
        Pointer<ReadBGRequest> readBGFile(GetReadBGFile(0));
        int packFile2 = GetPackFile2(readBGFile->data, 0x29ece0 /* "saveimg.img" */, 0);
        *Pointer<uint32_t>(frame + 0x5c) = packFile2;
        CTextureManager_DeleteTextureBlock(TexManager, w.saveMenu.textureId);
        CTextureManager_CleanUpTextureList(TexManager);
        CTextureManager_LoadTextureBlockEX(TexManager, -1, frame + 0x50);
        w.saveTexture = CTextureManager_GetTexture2(TexManager, 0x29ecf0 /* "save" */, -1);
        *Pointer<Quad>(frame + 0x80) = *Pointer<Quad>(0x294010);
        for (int i4 = 0; turn(i4 < 4); i4++)
            SaveMenuMojiTextbl[i4] = CTextureManager_GetTexture2(TexManager, saveMenuTextureEnterFrame->slotTexNames[i4], -1);
        int mode2 = w.saveMenu.mode;
        if (!mode2 || mode2 == 2)
            InitMenuMesSet(0, GetPackFile2(readBGFile->data, 0x29eb18 /* "allmenu.mes" */, 0));
        CommonMenuMes2->fitToText = 1;
        CommonMenuMes2->numberZero = 1;
        CommonMenuMes2->numberSigned = 0;
        CommonMenuMes2->cursorOnly = 1;
        int n = packFile2 + readBGFile->size;
        int i4 = 0x294020;
        int i5 = frame + 0x90;
        int i6 = 2;
        do
        {
            Quad quad = *Pointer<Quad>(i4);
            i4 += 16;
            i6--;
            *Pointer<Quad>(i5) = quad;
            i5 += 16;
        } while (turn(i6 > 0));
        *Pointer<uint32_t>(i5) = *Pointer<uint32_t>(i4);
        int i7 = 0;
        for (;;)
        {
            if (i7 >= 3)
            {
                CMemoryCardAccess_SetBuff(g_McAccess, n);
                CMemoryCardAccess_SetIconData(g_McAccess, frame + 0x90);
                CMemoryCardAccess_MakeMcIconSysInfo(g_McAccess);
                return 1;
            }
            loopTurned();
            saveMenuTextureEnterFrame->parts[i7].file = GetPackFile2(readBGFile->data, Pointer<PackFileRequest>(i7 * 12 + saveMenuTextureEnterFrame.address + 144)->name, i7 * 12 + saveMenuTextureEnterFrame.address + 152);
            i7++;
        }
    }

    // void DrawNewFileTemplete(int x, int y, int alpha): an empty slot's board at (x, y rounded up to even): its three
    // strips of frame (each a left end, a middle and a right end), fading in by row, and the "new file" text in the
    // language's sprite.
    DC_FUNCTION(0x223460, "DrawNewFileTemplete__Fiii", void, DrawNewFileTemplete, (int x4, int y4, int alpha))
    {
        Frame<0x190> frame;
        World &w = world();
        int i = y4;
        int i2 = y4 & 1;
        if (i < 0 && i2)
            i2 -= 2;
        if (i2)
            i++;
        *Pointer<uint32_t>(frame + 0x188) = *Pointer<uint32_t>(0x2a2168);
        *Pointer<uint8_t>(frame + 0x18b) = alpha;
        *Pointer<uint32_t>(frame + 0x18c) = *Pointer<uint32_t>(0x2a216c);
        *Pointer<uint8_t>(frame + 0x18f) = alpha;
        GetSaveBoardAlphaInfo(i, 16, frame + 0x180, frame + 0x184, 128);
        *Pointer<uint8_t>(frame + 0x18b) = *Pointer<uint8_t>(frame + 0x180);
        *Pointer<uint8_t>(frame + 0x18f) = *Pointer<uint8_t>(frame + 0x184);
        *Pointer<uint32_t>(frame + 0x70) = 288;
        *Pointer<uint32_t>(frame + 0x74) = 136;
        *Pointer<uint32_t>(frame + 0x78) = 16;
        *Pointer<uint32_t>(frame + 0x7c) = 16;
        *Pointer<uint32_t>(frame + 0x60) = x4;
        *Pointer<uint32_t>(frame + 0x64) = i;
        *Pointer<uint32_t>(frame + 0x68) = 16;
        *Pointer<uint32_t>(frame + 0x6c) = 15;
        set2DSprite7(0, w.saveTexture, frame + 0x60, frame + 0x70, frame + 0x188, frame + 0x188, frame + 0x18c, frame + 0x18c, 1);
        *Pointer<uint32_t>(frame + 0x90) = 320;
        *Pointer<uint32_t>(frame + 0x94) = 136;
        *Pointer<uint32_t>(frame + 0x98) = 16;
        *Pointer<uint32_t>(frame + 0x9c) = 16;
        *Pointer<uint32_t>(frame + 0x80) = x4 + 368;
        *Pointer<uint32_t>(frame + 0x84) = i;
        *Pointer<uint32_t>(frame + 0x88) = 16;
        *Pointer<uint32_t>(frame + 0x8c) = 15;
        set2DSprite7(0, w.saveTexture, frame + 0x80, frame + 0x90, frame + 0x188, frame + 0x188, frame + 0x18c, frame + 0x18c, 1);
        *Pointer<uint32_t>(frame + 0xb0) = 304;
        *Pointer<uint32_t>(frame + 0xb4) = 136;
        *Pointer<uint32_t>(frame + 0xb8) = 16;
        *Pointer<uint32_t>(frame + 0xbc) = 16;
        *Pointer<uint32_t>(frame + 0xa0) = x4 + 16;
        *Pointer<uint32_t>(frame + 0xa4) = i;
        *Pointer<uint32_t>(frame + 0xa8) = 352;
        *Pointer<uint32_t>(frame + 0xac) = 15;
        set2DSprite7(0, w.saveTexture, frame + 0xa0, frame + 0xb0, frame + 0x188, frame + 0x188, frame + 0x18c, frame + 0x18c, 1);
        GetSaveBoardAlphaInfo(i + 120, 16, frame + 0x180, frame + 0x184, 128);
        *Pointer<uint8_t>(frame + 0x18b) = *Pointer<uint8_t>(frame + 0x180);
        *Pointer<uint8_t>(frame + 0x18f) = *Pointer<uint8_t>(frame + 0x184);
        *Pointer<uint32_t>(frame + 0xd0) = 288;
        *Pointer<uint32_t>(frame + 0xd4) = 168;
        *Pointer<uint32_t>(frame + 0xd8) = 16;
        *Pointer<uint32_t>(frame + 0xdc) = 16;
        *Pointer<uint32_t>(frame + 0xc0) = x4;
        *Pointer<uint32_t>(frame + 0xc4) = i + 120;
        *Pointer<uint32_t>(frame + 0xc8) = 16;
        *Pointer<uint32_t>(frame + 0xcc) = 15;
        set2DSprite7(0, w.saveTexture, frame + 0xc0, frame + 0xd0, frame + 0x188, frame + 0x188, frame + 0x18c, frame + 0x18c, 1);
        *Pointer<uint32_t>(frame + 0xf0) = 320;
        *Pointer<uint32_t>(frame + 0xf4) = 168;
        *Pointer<uint32_t>(frame + 0xf8) = 16;
        *Pointer<uint32_t>(frame + 0xfc) = 16;
        *Pointer<uint32_t>(frame + 0xe0) = x4 + 368;
        *Pointer<uint32_t>(frame + 0xe4) = i + 120;
        *Pointer<uint32_t>(frame + 0xe8) = 16;
        *Pointer<uint32_t>(frame + 0xec) = 15;
        set2DSprite7(0, w.saveTexture, frame + 0xe0, frame + 0xf0, frame + 0x188, frame + 0x188, frame + 0x18c, frame + 0x18c, 1);
        *Pointer<uint32_t>(frame + 0x110) = 304;
        *Pointer<uint32_t>(frame + 0x114) = 168;
        *Pointer<uint32_t>(frame + 0x118) = 16;
        *Pointer<uint32_t>(frame + 0x11c) = 16;
        *Pointer<uint32_t>(frame + 0x100) = x4 + 16;
        *Pointer<uint32_t>(frame + 0x104) = i + 120;
        *Pointer<uint32_t>(frame + 0x108) = 352;
        *Pointer<uint32_t>(frame + 0x10c) = 15;
        set2DSprite7(0, w.saveTexture, frame + 0x100, frame + 0x110, frame + 0x188, frame + 0x188, frame + 0x18c, frame + 0x18c, 1);
        GetSaveBoardAlphaInfo(i + 16, 104, frame + 0x180, frame + 0x184, 128);
        *Pointer<uint8_t>(frame + 0x18b) = *Pointer<uint8_t>(frame + 0x180);
        *Pointer<uint8_t>(frame + 0x18f) = *Pointer<uint8_t>(frame + 0x184);
        *Pointer<uint32_t>(frame + 0x130) = 288;
        *Pointer<uint32_t>(frame + 0x134) = 152;
        *Pointer<uint32_t>(frame + 0x138) = 16;
        *Pointer<uint32_t>(frame + 0x13c) = 16;
        *Pointer<uint32_t>(frame + 0x120) = x4;
        *Pointer<uint32_t>(frame + 0x124) = i + 15;
        *Pointer<uint32_t>(frame + 0x128) = 16;
        *Pointer<uint32_t>(frame + 0x12c) = 105;
        set2DSprite7(0, w.saveTexture, frame + 0x120, frame + 0x130, frame + 0x188, frame + 0x188, frame + 0x18c, frame + 0x18c, 1);
        *Pointer<uint32_t>(frame + 0x150) = 320;
        *Pointer<uint32_t>(frame + 0x154) = 152;
        *Pointer<uint32_t>(frame + 0x158) = 16;
        *Pointer<uint32_t>(frame + 0x15c) = 16;
        *Pointer<uint32_t>(frame + 0x140) = x4 + 368;
        *Pointer<uint32_t>(frame + 0x144) = i + 15;
        *Pointer<uint32_t>(frame + 0x148) = 16;
        *Pointer<uint32_t>(frame + 0x14c) = 105;
        set2DSprite7(0, w.saveTexture, frame + 0x140, frame + 0x150, frame + 0x188, frame + 0x188, frame + 0x18c, frame + 0x18c, 1);
        GetSaveBoardAlphaInfo(i + 53, 30, frame + 0x180, frame + 0x184, 128);
        *Pointer<uint8_t>(frame + 0x18b) = *Pointer<uint8_t>(frame + 0x180);
        *Pointer<uint8_t>(frame + 0x18f) = *Pointer<uint8_t>(frame + 0x184);
        *Pointer<uint32_t>(frame + 0x170) = 268;
        *Pointer<uint32_t>(frame + 0x174) = 184;
        *Pointer<uint32_t>(frame + 0x178) = 116;
        *Pointer<uint32_t>(frame + 0x17c) = 30;
        *Pointer<uint32_t>(frame + 0x160) = x4 + 134;
        *Pointer<uint32_t>(frame + 0x164) = i + 53;
        *Pointer<uint32_t>(frame + 0x168) = 116;
        *Pointer<uint32_t>(frame + 0x16c) = 30;
        int vif1Packet = GetVif1Packet();
        set2DSprite7(vif1Packet, w.saveTexture, frame + 0x160, frame + 0x170, frame + 0x188, frame + 0x188, frame + 0x18c, frame + 0x18c, 1);
    }

    // void DrawSaveBoard(SAVEDATA_INFO *info, CTexture **textures, int x, int y, int unused, int alpha): a saved game's
    // board at (x, y): its frame, the saved floor's digits, the characters' names, the play time (h:mm:ss, at most
    // 99:59:59 + ...), the saved hours' digits, the dungeon's map icon (14 a row, its second texture past 14) and its
    // item boxes, each colour's alpha by its row (GetSaveBoardAlphaInfo).
    DC_FUNCTION(0x222aa0, "DrawSaveBoard__FP13SAVEDATA_INFOPP8CTextureiiii", void, DrawSaveBoard, (Pointer<McFileInfo> info, int textures, int x4, int y4, int unused, int alpha))
    {
        Frame<0x360> frame;
        World &w = world();
        *Pointer<uint32_t>(frame + 0x16c) = textures;
        if (!info)
            return;
        *Pointer<uint32_t>(frame + 0x338) = *Pointer<uint32_t>(0x2a2160);
        *Pointer<uint8_t>(frame + 0x33b) = alpha;
        *Pointer<uint32_t>(frame + 0x33c) = *Pointer<uint32_t>(0x2a2164);
        *Pointer<uint8_t>(frame + 0x33f) = alpha;
        GetSaveBoardAlphaInfo(y4, 136, frame + 0x340, frame + 0x344, alpha);
        *Pointer<uint8_t>(frame + 0x33b) = *Pointer<uint8_t>(frame + 0x340);
        *Pointer<uint8_t>(frame + 0x33f) = *Pointer<uint8_t>(frame + 0x344);
        *Pointer<uint32_t>(frame + 0x230) = 0;
        *Pointer<uint32_t>(frame + 0x234) = 0;
        *Pointer<uint32_t>(frame + 0x238) = 384;
        *Pointer<uint32_t>(frame + 0x23c) = 136;
        *Pointer<uint32_t>(frame + 0x220) = x4;
        *Pointer<uint32_t>(frame + 0x224) = y4;
        *Pointer<uint32_t>(frame + 0x228) = 384;
        *Pointer<uint32_t>(frame + 0x22c) = 135;
        DrawMenu2DSprite3(w.saveTexture, frame + 0x220, frame + 0x230, frame + 0x338, frame + 0x338, frame + 0x33c, frame + 0x33c);
        int i = x4 + 84;
        int n = y4 + 8;
        *Pointer<Quad>(frame + 0x170) = *Pointer<Quad>(0x294050);
        GetSaveBoardAlphaInfo(y4, 16, frame + 0x340, frame + 0x344, alpha);
        *Pointer<uint8_t>(frame + 0x33b) = *Pointer<uint8_t>(frame + 0x340);
        *Pointer<uint8_t>(frame + 0x33f) = *Pointer<uint8_t>(frame + 0x344);
        if (info)
        {
            *Pointer<uint32_t>(frame + 0xc0) = info->number;
            *Pointer<uint32_t>(frame + 0xb0) = GetNumberKeta(*Pointer<uint32_t>(frame + 0xc0));
            while (turn(int(*Pointer<uint32_t>(frame + 0xb0)) > 0))
            {
                *Pointer<uint32_t>(frame + 0x348) = n;
                int n2 = *Pointer<uint32_t>(frame + 0x178);
                i -= n2 - 1;
                *Pointer<uint32_t>(frame + 0x120) = *Pointer<uint32_t>(frame + 0x170) + n2 * (int(*Pointer<uint32_t>(frame + 0xc0)) % 10);
                *Pointer<uint32_t>(frame + 0x34c) = *Pointer<uint32_t>(frame + 0x174);
                *Pointer<uint32_t>(frame + 0x350) = *Pointer<uint32_t>(frame + 0x17c);
                MenuTextureClip(frame + 0x348, frame + 0x34c, frame + 0x350, 0, 448);
                int n3 = *Pointer<uint32_t>(frame + 0x350);
                *Pointer<uint32_t>(frame + 0x250) = *Pointer<uint32_t>(frame + 0x120);
                *Pointer<uint32_t>(frame + 0x254) = *Pointer<uint32_t>(frame + 0x34c);
                *Pointer<uint32_t>(frame + 0x258) = n2;
                *Pointer<uint32_t>(frame + 0x25c) = n3;
                *Pointer<uint32_t>(frame + 0x240) = i;
                *Pointer<uint32_t>(frame + 0x244) = *Pointer<uint32_t>(frame + 0x348);
                *Pointer<uint32_t>(frame + 0x248) = n2;
                *Pointer<uint32_t>(frame + 0x24c) = n3 - 1;
                DrawMenu2DSprite3(w.saveTexture, frame + 0x240, frame + 0x250, frame + 0x338, frame + 0x338, frame + 0x33c, frame + 0x33c);
                *Pointer<uint32_t>(frame + 0xc0) = int(*Pointer<uint32_t>(frame + 0xc0)) / 10;
                --*Pointer<uint32_t>(frame + 0xb0);
            }
        }
        int n2 = y4 + 28;
        GetSaveBoardAlphaInfo(y4, 22, frame + 0x340, frame + 0x344, alpha);
        *Pointer<uint8_t>(frame + 0x33b) = *Pointer<uint8_t>(frame + 0x340);
        *Pointer<uint8_t>(frame + 0x33f) = *Pointer<uint8_t>(frame + 0x344);
        int n3 = x4 + 34;
        int n4 = int(AddressOf(info, charaName[0]).address);
        if (n4)
            DrawSaveBoardCharaName2(n3, n2, n4, *Pointer<uint32_t>(frame + 0x16c), *Pointer<uint32_t>(frame + 0x338), *Pointer<uint32_t>(frame + 0x33c));
        *Pointer<Quad>(frame + 0x180) = *Pointer<Quad>(0x294060);
        *Pointer<uint32_t>(frame + 0xd0) = x4 + 146;
        int i2 = *Pointer<uint32_t>(frame + 0xd0) + 10;
        int n5 = y4 + 54;
        GetSaveBoardAlphaInfo(n5, 18, frame + 0x340, frame + 0x344, alpha);
        *Pointer<uint8_t>(frame + 0x33b) = *Pointer<uint8_t>(frame + 0x340);
        *Pointer<uint8_t>(frame + 0x33f) = *Pointer<uint8_t>(frame + 0x344);
        int fptosi2 = fptosi(info->playTime);
        // Seconds (the frames / 60, at most 0x14996C4 frames: 99:59:59 + ...), then hours, minutes, seconds.
        if (fptosi2 >= 0x1499700)
            fptosi2 = 0x14996c4;
        int n6 = fptosi2 / 60;
        int n7 = n6 / 3600;
        *Pointer<uint32_t>(frame + 0x328) = n7;
        *Pointer<uint32_t>(frame + 0x32c) = (n6 / 60 - n7 * 60) % 60;
        *Pointer<uint32_t>(frame + 0x330) = n6 % 60;
        *Pointer<uint32_t>(frame + 0xe0) = 2;
        while (turn(int(*Pointer<uint32_t>(frame + 0xe0)) >= 0))
        {
            *Pointer<uint32_t>(frame + 0xf0) = *Pointer<uint32_t>((*Pointer<uint32_t>(frame + 0xe0) << 2) + (frame + 0) + 808);
            *Pointer<uint32_t>(frame + 0x140) = *Pointer<uint32_t>(frame + 0x18c);
            int n8 = *Pointer<uint32_t>(frame + 0x188);
            *Pointer<uint32_t>(frame + 0x130) = *Pointer<uint32_t>(frame + 0x184);
            *Pointer<uint32_t>(frame + 0x270) = *Pointer<uint32_t>(frame + 0x180) + n8 * (int(*Pointer<uint32_t>(frame + 0xf0)) / 10);
            *Pointer<uint32_t>(frame + 0x274) = *Pointer<uint32_t>(frame + 0x130);
            *Pointer<uint32_t>(frame + 0x278) = n8;
            *Pointer<uint32_t>(frame + 0x27c) = *Pointer<uint32_t>(frame + 0x140);
            *Pointer<uint32_t>(frame + 0x260) = i2;
            *Pointer<uint32_t>(frame + 0x264) = n5;
            *Pointer<uint32_t>(frame + 0x268) = n8;
            *Pointer<uint32_t>(frame + 0x26c) = *Pointer<uint32_t>(frame + 0x140);
            DrawMenu2DSprite3(w.saveTexture, frame + 0x260, frame + 0x270, frame + 0x338, frame + 0x338, frame + 0x33c, frame + 0x33c);
            *Pointer<uint32_t>(frame + 0x290) = *Pointer<uint32_t>(frame + 0x180) + n8 * (int(*Pointer<uint32_t>(frame + 0xf0)) % 10);
            *Pointer<uint32_t>(frame + 0x294) = *Pointer<uint32_t>(frame + 0x130);
            *Pointer<uint32_t>(frame + 0x298) = n8;
            *Pointer<uint32_t>(frame + 0x29c) = *Pointer<uint32_t>(frame + 0x140);
            *Pointer<uint32_t>(frame + 0x280) = i2 + n8;
            *Pointer<uint32_t>(frame + 0x284) = n5;
            *Pointer<uint32_t>(frame + 0x288) = n8;
            *Pointer<uint32_t>(frame + 0x28c) = *Pointer<uint32_t>(frame + 0x140);
            DrawMenu2DSprite3(w.saveTexture, frame + 0x280, frame + 0x290, frame + 0x338, frame + 0x338, frame + 0x33c, frame + 0x33c);
            i2 -= 30;
            --*Pointer<uint32_t>(frame + 0xe0);
        }
        *Pointer<uint32_t>(frame + 0x190) = 256;
        *Pointer<uint32_t>(frame + 0x194) = 184;
        *Pointer<uint32_t>(frame + 0x198) = 12;
        *Pointer<uint32_t>(frame + 0x19c) = 18;
        GetSaveBoardAlphaInfo(n5, 18, frame + 0x340, frame + 0x344, alpha);
        *Pointer<uint8_t>(frame + 0x33b) = *Pointer<uint8_t>(frame + 0x340);
        *Pointer<uint8_t>(frame + 0x33f) = *Pointer<uint8_t>(frame + 0x344);
        int n8 = *Pointer<uint32_t>(frame + 0xd0) + 2;
        *Pointer<uint32_t>(frame + 0x2a0) = n8;
        *Pointer<uint32_t>(frame + 0x2a4) = n5;
        *Pointer<uint32_t>(frame + 0x2a8) = 12;
        *Pointer<uint32_t>(frame + 0x2ac) = 18;
        DrawMenu2DSprite3(w.saveTexture, frame + 0x2a0, frame + 0x190, frame + 0x338, frame + 0x338, frame + 0x33c, frame + 0x33c);
        *Pointer<uint32_t>(frame + 0x2b0) = n8 - 30;
        *Pointer<uint32_t>(frame + 0x2b4) = n5;
        *Pointer<uint32_t>(frame + 0x2b8) = 12;
        *Pointer<uint32_t>(frame + 0x2bc) = 18;
        DrawMenu2DSprite3(w.saveTexture, frame + 0x2b0, frame + 0x190, frame + 0x338, frame + 0x338, frame + 0x33c, frame + 0x33c);
        int i3 = x4 + 136;
        int n9 = y4 + 82;
        GetSaveBoardAlphaInfo(n9, 18, frame + 0x340, frame + 0x344, alpha);
        *Pointer<uint8_t>(frame + 0x33b) = *Pointer<uint8_t>(frame + 0x340);
        *Pointer<uint8_t>(frame + 0x33f) = *Pointer<uint8_t>(frame + 0x344);
        *Pointer<uint32_t>(frame + 0x110) = info->questSum;
        *Pointer<uint32_t>(frame + 0x100) = GetNumberKeta(*Pointer<uint32_t>(frame + 0x110));
        while (turn(int(*Pointer<uint32_t>(frame + 0x100)) > 0))
        {
            *Pointer<uint32_t>(frame + 0x354) = n9;
            int n10 = *Pointer<uint32_t>(frame + 0x178);
            i3 -= n10 - 1;
            *Pointer<uint32_t>(frame + 0x150) = *Pointer<uint32_t>(frame + 0x170) + n10 * (int(*Pointer<uint32_t>(frame + 0x110)) % 10);
            *Pointer<uint32_t>(frame + 0x358) = *Pointer<uint32_t>(frame + 0x174);
            *Pointer<uint32_t>(frame + 0x35c) = *Pointer<uint32_t>(frame + 0x17c);
            MenuTextureClip(frame + 0x354, frame + 0x358, frame + 0x35c, 0, 448);
            int n11 = *Pointer<uint32_t>(frame + 0x35c);
            *Pointer<uint32_t>(frame + 0x2d0) = *Pointer<uint32_t>(frame + 0x150);
            *Pointer<uint32_t>(frame + 0x2d4) = *Pointer<uint32_t>(frame + 0x358);
            *Pointer<uint32_t>(frame + 0x2d8) = n10;
            *Pointer<uint32_t>(frame + 0x2dc) = n11;
            *Pointer<uint32_t>(frame + 0x2c0) = i3;
            *Pointer<uint32_t>(frame + 0x2c4) = *Pointer<uint32_t>(frame + 0x354);
            *Pointer<uint32_t>(frame + 0x2c8) = n10;
            *Pointer<uint32_t>(frame + 0x2cc) = n11 - 1;
            DrawMenu2DSprite3(w.saveTexture, frame + 0x2c0, frame + 0x2d0, frame + 0x338, frame + 0x338, frame + 0x33c, frame + 0x33c);
            *Pointer<uint32_t>(frame + 0x110) = int(*Pointer<uint32_t>(frame + 0x110)) / 10;
            --*Pointer<uint32_t>(frame + 0x100);
        }
        // The dungeon's map icon: its cell from the 0x294070 table (one of 15 halves by the saved dungeon).
        int mapNo = info->mapNo;
        int i4 = 0x294070;
        int i5 = frame + 0x1a0;
        int i6 = 7;
        do
        {
            Quad quad = *Pointer<Quad>(i4);
            i4 += 16;
            i6--;
            *Pointer<Quad>(i5) = quad;
            i5 += 16;
        } while (turn(i6 > 0));
        Float f2 = asFloat(*Pointer<uint32_t>(i4 + 8));
        *Pointer<uint64_t>(i5) = *Pointer<uint64_t>(i4);
        *Pointer<uint32_t>(i5 + 8) = f2.bits;
        int n10 = *Pointer<int16_t>(mapNo * 2 + (frame + 0) + 416);
        int n11;
        int n12;
        if (n10 < 14)
        {
            int n13 = n10 / 7;
            n11 = n13 * 136;
            int n14 = n10 % 7;
            n12 = n14 * 20 + 184;
        }
        else
        {
            *Pointer<uint16_t>(mapNo * 2 + (frame + 0) + 416) = n10 - 14;
            int n13 = *Pointer<int16_t>(mapNo * 2 + (frame + 0) + 416);
            int n14 = n13 / 7;
            n11 = n14 * 136;
            int n15 = n13 % 7;
            n12 = n15 * 20 + 324;
        }
        int n13 = y4 + 99;
        GetSaveBoardAlphaInfo(n13, 20, frame + 0x340, frame + 0x344, alpha);
        *Pointer<uint8_t>(frame + 0x33b) = *Pointer<uint8_t>(frame + 0x340);
        *Pointer<uint8_t>(frame + 0x33f) = *Pointer<uint8_t>(frame + 0x344);
        *Pointer<uint32_t>(frame + 0x2f0) = n11;
        *Pointer<uint32_t>(frame + 0x2f4) = n12;
        *Pointer<uint32_t>(frame + 0x2f8) = 136;
        *Pointer<uint32_t>(frame + 0x2fc) = 20;
        *Pointer<uint32_t>(frame + 0x2e0) = x4 + 35;
        *Pointer<uint32_t>(frame + 0x2e4) = n13;
        *Pointer<uint32_t>(frame + 0x2e8) = 136;
        *Pointer<uint32_t>(frame + 0x2ec) = 21;
        DrawMenu2DSprite3(w.saveTexture, frame + 0x2e0, frame + 0x2f0, frame + 0x338, frame + 0x338, frame + 0x33c, frame + 0x33c);
        int n14 = x4 + 207;
        int i7 = n14;
        int i8 = y4 + 26;
        GetSaveBoardAlphaInfo(i8, 48, frame + 0x340, frame + 0x344, alpha);
        *Pointer<uint8_t>(frame + 0x33b) = *Pointer<uint8_t>(frame + 0x340);
        *Pointer<uint8_t>(frame + 0x33f) = *Pointer<uint8_t>(frame + 0x344);
        // The item boxes: info's count (a byte), three a row.
        for (int i9 = 0; turn(i9 < info->partySize); i9++)
        {
            *Pointer<uint32_t>(frame + 0x310) = i9 * 48;
            *Pointer<uint32_t>(frame + 0x314) = 136;
            *Pointer<uint32_t>(frame + 0x318) = 48;
            *Pointer<uint32_t>(frame + 0x31c) = 48;
            *Pointer<uint32_t>(frame + 0x300) = i7;
            *Pointer<uint32_t>(frame + 0x304) = i8;
            *Pointer<uint32_t>(frame + 0x308) = 48;
            *Pointer<uint32_t>(frame + 0x30c) = 49;
            DrawMenu2DSprite3(w.saveTexture, frame + 0x300, frame + 0x310, frame + 0x338, frame + 0x338, frame + 0x33c, frame + 0x33c);
            i7 += 56;
            if (i9 == 2)
            {
                i7 = n14;
                i8 += 52;
                GetSaveBoardAlphaInfo(i8, 48, frame + 0x340, frame + 0x344, alpha);
                *Pointer<uint8_t>(frame + 0x33b) = *Pointer<uint8_t>(frame + 0x340);
                *Pointer<uint8_t>(frame + 0x33f) = *Pointer<uint8_t>(frame + 0x344);
            }
        }
    }

    // void DrawMenuSave(char *): with the menu on, its fade, its window (fading by step), the twelve slots scrolled
    // into place (a board each, or an empty one; not while the card is being formatted or checked), the message
    // window placed by the step (and the card's function), the cursor breathing over the chosen slot, and the
    // step's buttons or the main menu's icon.
    DC_FUNCTION(0x2203d0, "DrawMenuSave__FPc", void, DrawMenuSave, (int a0))
    {
        Frame<0x100> frame;
        World &w = world();
        if (!w.saveMenu.on)
            return;
        setbilinear(0);
        if (w.saveMenu.mode == 2)
            AllFillBoxForMenu(0, 0, 0, 128);
        int n = 128;
        int step2 = w.saveMenu.step;
        if (step2 == 1)
        {
            n = 128 - (w.saveMenu.timer << 2);
            if (n < 0)
                n = 0;
        }
        else if (!step2)
        {
            int timer = w.saveMenu.timer;
            n = timer * 6;
            if (n >= 129)
                n = 128;
        }
        MenuTextureReload(w.saveMenu.textureId);
        // The slots' scroll: 150 - 150 * the chosen slot, eased by a quarter (an int).
        Float f2 = Float(w.saveMenu.scrolled);
        w.saveMenu.scrolled = fptosi(f2 + (150.0f - 150.0f * Float(w.saveMenu.slot) - f2) / 4.0f);
        Float f3 = Float(w.saveMenu.scrolled);
        int n2 = 128;
        int step3 = w.saveMenu.step;
        if (step3 == 19)
            n2 = 64;
        else if (step3 == 17)
            n2 = 64;
        else if (step3 == 14)
            n2 = 64;
        else if (step3 == 13)
            n2 = 64;
        else if (step3 == 12)
            n2 = 64;
        else if (step3 == 9)
            n2 = 64;
        int n3 = 0;
        if (step3 == 13)
            n3 = 1;
        else if (step3 == 12)
            n3 = 1;
        else if (step3 == 9)
            n3 = 1;
        else if (step3 == 8)
            n3 = 1;
        else if (step3 == 7)
            n3 = 1;
        if (step3 == 1 && !w.saveMenu.mode && w.saveMenu.newFile)
            n3 = 1;
        if (n3 && uint32_t(CMemoryCardAccess_GetFuncNo(g_McAccess) - 4) >= 2)
        {
            for (int i = 0; turn(i < 12); i++)
            {
                if (AddressOf(g_McAccess, files[i]).address)
                {
                    if (!g_McAccess->files[i].used)
                    {
                        int fptosi2 = fptosi(140.0f);
                        DrawNewFileTemplete(fptosi2, fptosi(f3), n);
                    }
                    else
                    {
                        int fptosi2 = fptosi(140.0f);
                        DrawSaveBoard(AddressOf(g_McAccess, files[i]), SaveMenuMojiTextbl, fptosi2, fptosi(f3), n2, n);
                    }
                    f3 += 150.0f;
                }
            }
        }
        *Pointer<uint64_t>(frame + 0xf8) = *Pointer<uint64_t>(0x2a2158);
        CommonMenuMes2->anchorMode = -1;
        int funcNo = CMemoryCardAccess_GetFuncNo(g_McAccess);
        // The message window's place: by the card's function (7: formatting), else, while saving (1), by the step.
        if (funcNo == 7)
        {
            *Pointer<uint32_t>(frame + 0xf8) = 0x43580000;
            *Pointer<uint32_t>(frame + 0xfc) = 0x43340000;
            CommonMenuMes2->anchorMode = 5;
        }
        else if (funcNo == 1)
        {
            switch (uint64_t(w.saveMenu.step))
            {
            case 14:
                *Pointer<uint32_t>(frame + 0xf8) = 0x43660000;
                *Pointer<uint32_t>(frame + 0xfc) = 0x430c0000;
                CommonMenuMes2->anchorMode = 5;
                break;
            case 22:
                break;
            case 11:
            case 25:
            case 19:
                goto L1;
            case 12:
            case 9:
                *Pointer<uint32_t>(frame + 0xf8) = 0x43760000;
                *Pointer<uint32_t>(frame + 0xfc) = 0x431c0000;
                CommonMenuMes2->anchorMode = 5;
                goto L2;
            case 17:
            case 3:
            case 16:
            case 15:
                *Pointer<uint32_t>(frame + 0xf8) = 0x43380000;
                *Pointer<uint32_t>(frame + 0xfc) = 0x43180000;
                CommonMenuMes2->anchorMode = 5;
                goto L2;
            case 2:
                *Pointer<uint32_t>(frame + 0xf8) = 0x43700000;
                *Pointer<uint32_t>(frame + 0xfc) = 0x431a0000;
                CommonMenuMes2->anchorMode = 5;
                goto L2;
            default:
                goto L2;
            }
            *Pointer<uint32_t>(frame + 0xf8) = 0x43440000;
            *Pointer<uint32_t>(frame + 0xfc) = 0x430c0000;
            CommonMenuMes2->anchorMode = 5;
        L1:
            *Pointer<uint32_t>(frame + 0xf8) = 0x43440000;
            *Pointer<uint32_t>(frame + 0xfc) = 0x430c0000;
            CommonMenuMes2->anchorMode = 5;
        }
        else
        {
            *Pointer<uint32_t>(frame + 0xf8) = 0x43380000;
            *Pointer<uint32_t>(frame + 0xfc) = 0x43180000;
            CommonMenuMes2->anchorMode = 5;
        }
    L2:
        MenuTextureReload(CommonMenuMes2->fontTexture);
        CommonMenuMes2->alpha = n;
        if (CommonMenuMes2->alpha >= 129)
            CommonMenuMes2->alpha = 128;
        if (CommonMenuMes2->alpha < 0)
            CommonMenuMes2->alpha = 0;
        int fptosi2 = fptosi(asFloat(*Pointer<uint32_t>(frame + 0xf8)));
        DrawMenuClsMes(CommonMenuMes2, fptosi2, fptosi(asFloat(*Pointer<uint32_t>(frame + 0xfc))));
        // the chosen slot + 2 as the message's cursor at steps 2 and 3.
        int n4 = -1;
        int n5 = -1;
        CommonMenuMes2->cursorLine = -1;
        int step4 = w.saveMenu.step;
        if (step4 == 7)
        {
            if (CMemoryCardAccess_GetFuncNo(g_McAccess) != 4 && CMemoryCardAccess_GetFuncNo(g_McAccess) != 5)
            {
                n4 = 120;
                n5 = 188;
            }
        }
        else if (step4 == 3 || step4 == 2)
            CommonMenuMes2->cursorLine = w.saveMenu.slot + 2;
        if (n4 > 0 && n5 > 0)
        {
            if (!w.saveBlinkStarted)
            {
                w.saveBlink = 0;
                w.saveBlinkStarted = 1;
            }
            *Pointer<Quad>(frame + 0x70) = *Pointer<Quad>(0x293fd0);
            Float f4 = Float(n4) + 7.0f * cosf(0.08055366f * Float(w.saveBlink));
            Float f5 = Float(n5) + 5.0f * sinf(0.116355285f * Float(w.saveBlink));
            *Pointer<uint32_t>(frame + 0x80) = 352;
            *Pointer<uint32_t>(frame + 0x84) = 214;
            *Pointer<uint32_t>(frame + 0x88) = 32;
            *Pointer<uint32_t>(frame + 0x8c) = 32;
            int n6 = *Pointer<uint32_t>(frame + 0x7c);
            int n7 = *Pointer<uint32_t>(frame + 0x78);
            *Pointer<uint32_t>(frame + 0x90) = fptosi(5.0f + f4);
            *Pointer<uint32_t>(frame + 0x94) = fptosi(3.0f + f5);
            *Pointer<uint32_t>(frame + 0x98) = n7;
            *Pointer<uint32_t>(frame + 0x9c) = n6;
            DrawMenu2DSprite2(w.saveTexture, frame + 0x90, frame + 0x80, 0, 0, 0, n);
            *Pointer<uint32_t>(frame + 0xa0) = fptosi(f4);
            *Pointer<uint32_t>(frame + 0xa4) = fptosi(f5);
            *Pointer<uint32_t>(frame + 0xa8) = n7;
            *Pointer<uint32_t>(frame + 0xac) = n6;
            DrawMenu2DSprite(w.saveTexture, frame + 0xa0, frame + 0x80, n);
            w.saveBlink++;
            if (Float(w.saveBlink) >= Float(105299))
                w.saveBlink = 0;
        }
        int step5 = w.saveMenu.step;
        if (step5 && step5 != 3 && step5 != 1)
            w.saveMenu.timer = 0;
        else
            w.saveMenu.timer++;
        int mode2 = w.saveMenu.mode;
        if (mode2 == 2)
        {
            DrawMainMenuIcon(70, 50, 5, 1, 128, n);
            return;
        }
        if (mode2)
            return;
        *Pointer<uint32_t>(frame + 0xc0) = 272;
        *Pointer<uint32_t>(frame + 0xc4) = 216;
        *Pointer<uint32_t>(frame + 0xc8) = 58;
        *Pointer<uint32_t>(frame + 0xcc) = 40;
        *Pointer<uint32_t>(frame + 0xb0) = 70;
        *Pointer<uint32_t>(frame + 0xb4) = 50;
        *Pointer<uint32_t>(frame + 0xb8) = 58;
        *Pointer<uint32_t>(frame + 0xbc) = 39;
        DrawMenu2DSprite(w.saveTexture, frame + 0xb0, frame + 0xc0, n);
        *Pointer<uint32_t>(frame + 0xe0) = 272;
        *Pointer<uint32_t>(frame + 0xe4) = 256;
        *Pointer<uint32_t>(frame + 0xe8) = 74;
        *Pointer<uint32_t>(frame + 0xec) = 30;
        *Pointer<uint32_t>(frame + 0xd0) = 134;
        *Pointer<uint32_t>(frame + 0xd4) = 55;
        *Pointer<uint32_t>(frame + 0xd8) = 74;
        *Pointer<uint32_t>(frame + 0xdc) = 30;
        DrawMenu2DSprite(w.saveTexture, frame + 0xd0, frame + 0xe0, n);
    }

    // void InitMenuSave(int, int, void *): the save screen's set-up: its buffer aligned (MenuCalcBufAlignment), its
    // data read in the background (StartReadBG, LoadFileBGMenuData), the card access (CMemoryCardAccess::InitForMC),
    // the pad's repeat and menu mode; from the editor (EditSave) the config's (CSaveData::GetConfigData) read flag
    // (saveMenuConfigRead: the screen's mode 0x1DA8AD0 was 2), the mode 2, the card's function.
    DC_FUNCTION(0x21fb10, "InitMenuSave__FiiP1", void, InitMenuSave, (int a0, int a1, int a2))
    {
        World &w = world();
        int readBuffer = a2;
        if (!a2)
            readBuffer = w.readBuffer;
        int menuCalcBufAlignment = MenuCalcBufAlignment(readBuffer);
        w.saveMenu.mode = a0;
        w.saveMenu.textureId = a1;
        w.saveMenu.result = 0;
        w.saveMenu.timer = 0;
        w.saveMenu.on = 0;
        w.saveMenu.slot = 0;
        w.saveMenu.newFile = 0;
        StartReadBG();
        LoadFileBGMenuData(0x29eb28 /* "savetex.pak" */, menuCalcBufAlignment);
        if (CMemoryCardAccess_InitForMC(g_McAccess))
            return;
        int mode2 = w.saveMenu.mode;
        if (mode2 != 3 && mode2 != 2)
        {
            if (mode2 != 1)
            {
                if (!mode2)
                {
                    CGamePad_SetAutoRepeat(GamePad, 40960, 30, 5);
                    CGamePad_MenuModeOn(GamePad, 120);
                    w.saveMenu.step = 3;
                    w.saveMenu.word1C = 1;
                }
            }
            else
            {
                w.saveMenu.step = 3;
                w.saveMenu.word1C = 2;
                EditSave();
            }
        }
        else
        {
            Pointer<CSaveData>(CSaveData_GetConfigData(w.saveDataPtr))->config14 = uint32_t(mode2 ^ 2) < 1;
            Pointer<CSaveData> configData(CSaveData_GetConfigData(w.saveDataPtr));
            printf(int(0x29eb40 /* "SaveData clear flag = %d\n" */), int(configData->config14));
            w.saveMenuConfigRead = uint32_t(w.saveMenu.mode ^ 2) < 1;
            w.saveMenu.mode = 2;
            CGamePad_SetAutoRepeat(GamePad, 40960, 30, 5);
            CGamePad_MenuModeOn(GamePad, 120);
            w.saveMenu.step = 22;
            w.saveMenu.word1C = 2;
        }
        w.saveMenu.savedStep = -1;
        commonMenuMes2().fitToText = 1;
        commonMenuMes2().numberZero = 1;
        commonMenuMes2().anchorMode = 5;
        CMemoryCardAccess_SetFuncNo(g_McAccess, 1);
        commonMenuMes2().cursorOnly = 1;
    }

    // int SaveMenuKeyLoadConfig(): the card's function 4 (load the config), the screen's step 7; saveMenuConfigRead set
    // when the save's config (saveDataPtr's, + 0x38) says so, its + 0x44 kept at 0x1DA8ADC; 1.
    DC_FUNCTION(0x2214b0, "SaveMenuKeyLoadConfig__Fv", int, SaveMenuKeyLoadConfig, ())
    {
        World &w = world();
        CMemoryCardAccess_SetFuncNo(g_McAccess, 4);
        w.saveMenu.step = 7;
        Pointer<CSaveData> configData(CSaveData_GetConfigData(w.saveDataPtr));
        if (configData->config14)
            w.saveMenuConfigRead = 1;
        Pointer<CSaveData> configData2(CSaveData_GetConfigData(w.saveDataPtr));
        w.saveMenu.slot = configData2->cardSlot;
        return 1;
    }

    // OptionMenuFadeOutStart(): a leaf (no calls).
    DC_FUNCTION(0x21fae0, "OptionMenuFadeOutStart__Fv", int, OptionMenuFadeOutStart, ())
    {
        if (optionMenu().mode == 2)
            return 1;
        return 0;
    }

    // SaveMenuKeyFileSelect(): it calls CGamePad::Down, ComMenuSePlay, CMemoryCardAccess::SetFuncNo.
    DC_FUNCTION(0x221530, "SaveMenuKeyFileSelect__Fv", int, SaveMenuKeyFileSelect, ())
    {
        World &w = world();
        int slot = w.saveMenu.slot;
        if (CGamePad_Down(GamePad, 16384))
        {
            w.saveMenu.slot++;
            int slot2 = w.saveMenu.slot;
            if (slot2 >= 12)
                w.saveMenu.slot = slot2 - 1;
        }
        if (CGamePad_Down(GamePad, 4096))
        {
            int slot2 = w.saveMenu.slot;
            if (slot2 > 0)
                w.saveMenu.slot = slot2 - 1;
        }
        if (slot != w.saveMenu.slot)
            ComMenuSePlay(0);
        if (CGamePad_Down(GamePad, 32))
        {
            w.saveMenu.step = 3;
            w.saveMenu.slot = mcAccess().slot;
            w.saveMenu.timer = 0;
            ComMenuSePlay(2);
            return 1;
        }
        if (!CGamePad_Down(GamePad, 64))
            return 1;
        int word1C = w.saveMenu.word1C;
        if (word1C != 1)
        {
            if (word1C == 2)
            {
                w.saveMenu.step = 8;
                CMemoryCardAccess_SetFuncNo(g_McAccess, 0);
            }
        }
        else if (g_McAccess->files[w.saveMenu.slot].used)
            w.saveMenu.step = 12;
        else
            ComMenuSePlay(2);
        ComMenuSePlay(1);
        return 1;
    }

    // SaveMenuKeyFormat(): it calls McCheckMCPs2, CGamePad::Down, CMemoryCardAccess::SetFuncNo, ComMenuSePlay.
    DC_FUNCTION(0x222020, "SaveMenuKeyFormat__Fv", int, SaveMenuKeyFormat, ())
    {
        World &w = world();
        int slot = mcAccess().slot;
        if (!McCheckMCPs2(AddressOf(g_McAccess, cards[slot])))
        {
            w.saveMenu.step = 14;
            w.saveMenu.message = 1;
            return 1;
        }
        if (Pointer<MemoryCardInfo>(AddressOf(g_McAccess, cards[slot]).address)->result < 0)
        {
            w.saveMenu.step = 14;
            w.saveMenu.message = 6;
            return 1;
        }
        if (CGamePad_Down(GamePad, 64))
        {
            CMemoryCardAccess_SetFuncNo(g_McAccess, 9);
            w.saveMenu.step = 15;
            ComMenuSePlay(1);
            return 1;
        }
        if (!CGamePad_Down(GamePad, 32))
            return 1;
        w.saveMenu.step = 3;
        w.saveMenu.slot = mcAccess().slot;
        ComMenuSePlay(2);
        return 1;
    }

    // SaveMenuKeyUnFormat(): it calls CMemoryCardAccess::SetFuncNo.
    DC_FUNCTION(0x222170, "SaveMenuKeyUnFormat__Fv", int, SaveMenuKeyUnFormat, ())
    {
        World &w = world();
        int slot = mcAccess().slot;
        if (g_McAccess->cards[slot].formatted)
        {
            CMemoryCardAccess_SetFuncNo(g_McAccess, 10);
            return 1;
        }
        w.saveMenu.step = 3;
        w.saveMenu.slot = slot;
        return 1;
    }

    // SaveMenuKeyDifVersion(): it calls CGamePad::Down, CMemoryCardAccess::SetFuncNo.
    DC_FUNCTION(0x2221f0, "SaveMenuKeyDifVersion__Fv", int, SaveMenuKeyDifVersion, ())
    {
        if (!CGamePad_Down(GamePad, 240))
            return 1;
        CMemoryCardAccess_SetFuncNo(g_McAccess, 7);
        mcAccess().savedSlot = mcAccess().savedSlot;
        return 1;
    }

    // SaveMenuKeyDelete(): a leaf (no calls).
    DC_FUNCTION(0x222250, "SaveMenuKeyDelete__Fv", int, SaveMenuKeyDelete, ())
    {
        return 1;
    }

    // SaveMenuKeyCopy(): a leaf (no calls).
    DC_FUNCTION(0x222260, "SaveMenuKeyCopy__Fv", int, SaveMenuKeyCopy, ())
    {
        return 1;
    }

    // SaveMenuKeyAfterEnding(): it calls CGamePad::Down, ExitSaveSelect.
    DC_FUNCTION(0x222270, "SaveMenuKeyAfterEnding__Fv", int, SaveMenuKeyAfterEnding, ())
    {
        World &w = world();
        if (CGamePad_Down(GamePad, 64))
        {
            w.saveMenu.step = 3;
            return 1;
        }
        if (!CGamePad_Down(GamePad, 32))
            return 1;
        w.saveMenu.step = 1;
        ExitSaveSelect();
        return 1;
    }

    // SaveMenuKeySaveDecideEnding(): it calls CGamePad::Down, ExitSaveSelect.
    DC_FUNCTION(0x2222f0, "SaveMenuKeySaveDecideEnding__Fv", int, SaveMenuKeySaveDecideEnding, ())
    {
        World &w = world();
        if (CGamePad_Down(GamePad, 64))
        {
            w.saveMenu.step = 23;
            return 1;
        }
        if (!CGamePad_Down(GamePad, 32))
            return 1;
        w.saveMenu.step = 1;
        ExitSaveSelect();
        return 1;
    }

    // SaveMenuKeySaveEnding(): it calls CMemoryCardAccess::SetFuncNo.
    DC_FUNCTION(0x222370, "SaveMenuKeySaveEnding__Fv", int, SaveMenuKeySaveEnding, ())
    {
        world().saveMenu.step = 25;
        CMemoryCardAccess_SetFuncNo(g_McAccess, 14);
        return 1;
    }

    // SaveMenuKeyEndSaveEnding(): it calls CGamePad::Down, CMemoryCardAccess::SetFuncNo.
    DC_FUNCTION(0x2223b0, "SaveMenuKeyEndSaveEnding__Fv", int, SaveMenuKeyEndSaveEnding, ())
    {
        if (!CGamePad_Down(GamePad, 64))
            return 1;
        world().saveMenu.step = 3;
        CMemoryCardAccess_SetFuncNo(g_McAccess, 1);
        return 1;
    }

    // GetSaveMenuMsgNo(): it calls CMemoryCardAccess::GetFuncNo, CMemoryCardAccess::GetMsgNo.
    DC_FUNCTION(0x222410, "GetSaveMenuMsgNo__Fv", int, GetSaveMenuMsgNo, ())
    {
        World &w = world();
        int n = 0;
        int funcNo = CMemoryCardAccess_GetFuncNo(g_McAccess);
        if (funcNo != 1)
        {
            if (funcNo)
                return CMemoryCardAccess_GetMsgNo(g_McAccess, 250);
            int step2 = w.saveMenu.step;
            if (step2 == 15 || step2 == 13 || step2 == 10 || step2 == 7 || step2 == 8 || step2 == 4)
                n = 255;
        }
        int step2 = w.saveMenu.step;
        if (uint32_t(step2) >= 26)
            return n;
        jumpTable();
        switch (step2)
        {
        case 0:
        case 1:
        case 4:
        case 6:
        case 7:
        case 8:
        case 10:
        case 13:
        case 15:
        case 18:
            return n;
        case 2:
            return 250;
        case 3:
            return 251;
        case 5:
            return 255;
        case 9:
            return 264;
        case 12:
            return 270;
        case 14:
        {
            int message = w.saveMenu.message;
            if (uint32_t(message) >= 13)
                return n;
            jumpTable();
            switch (message)
            {
            case 0:
            case 3:
            case 4:
            case 5:
                return n;
            case 1:
                return 253;
            case 2:
                return 283;
            case 6:
                return 257;
            case 7:
                return 282;
            case 8:
                return 266;
            case 9:
                return 274;
            case 10:
                return 279;
            case 11:
                return 256;
            default:
                return 273;
            }
        }
        case 16:
            return 280;
        case 17:
            return 267;
        case 19:
            return 299;
        case 20:
            return 290;
        case 21:
            return 292;
        case 22:
            return 298;
        case 23:
        case 24:
            return 0;
        default:
            return 262;
        }
    }

    // SaveMenuEffectFadeOut(): a leaf (no calls).
    DC_FUNCTION(0x222910, "SaveMenuEffectFadeOut__Fv", int, SaveMenuEffectFadeOut, ())
    {
        if (world().saveMenu.step == 1)
            return 1;
        return 0;
    }

    // GetSaveBoardAlphaInfo(int, int, int &, int &, int): a leaf (no calls).
    DC_FUNCTION(0x222940, "GetSaveBoardAlphaInfo__FiiRiRii", void, GetSaveBoardAlphaInfo, (int a0, int a1, int a2, int a3, int a4))
    {
        if (a0 < 0)
            *Pointer<uint32_t>(a2) = 0;
        else if (a0 >= 0 && a0 < 129)
            *Pointer<uint32_t>(a2) = (a0 * a4) >> 7;
        else if (a0 >= 129 && a0 < 321)
            *Pointer<uint32_t>(a2) = int64_t(uint64_t(a4) << 39) >> 39;
        else if (a0 >= 321 && a0 < 449)
            *Pointer<uint32_t>(a2) = ((448 - a0) * a4) >> 7;
        else
            *Pointer<uint32_t>(a2) = 0;
        int n = a0 + a1;
        if (n < 0)
        {
            *Pointer<uint32_t>(a3) = 0;
            return;
        }
        if (n >= 0 && n < 129)
        {
            *Pointer<uint32_t>(a3) = (n * a4) >> 7;
            return;
        }
        if (n >= 129 && n < 321)
        {
            *Pointer<uint32_t>(a3) = int64_t(uint64_t(a4) << 39) >> 39;
            return;
        }
        if (n >= 321 && n < 449)
        {
            *Pointer<uint32_t>(a3) = ((448 - n) * a4) >> 7;
            return;
        }
        *Pointer<uint32_t>(a3) = 0;
    }
}
