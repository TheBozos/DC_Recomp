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
        Pointer<uint32_t> values(frame + 0x50);
        World &w = world();
        ReadBG();
        if (ReadBGSync())
            return 0;
        copyBlock(values, 0x293fe0, 36, 16);
        int textureId = w.saveMenu.textureId;
        values[1] = textureId;
        values[4] = textureId;
        Pointer<ReadBGRequest> readBGFile(GetReadBGFile(0));
        int packFile2 = GetPackFile2(readBGFile->data, 0x29ece0 /* "saveimg.img" */, 0);
        values[3] = packFile2;
        CTextureManager_DeleteTextureBlock(TexManager, w.saveMenu.textureId);
        CTextureManager_CleanUpTextureList(TexManager);
        CTextureManager_LoadTextureBlockEX(TexManager, -1, values);
        w.saveTexture = CTextureManager_GetTexture2(TexManager, 0x29ecf0 /* "save" */, -1);
        copyBytes(AddressOf(saveMenuTextureEnterFrame, slotTexNames[0]), 0x294010, 16);
        for (int i = 0; turn(i < 4); i++)
            SaveMenuMojiTextbl[i] = CTextureManager_GetTexture2(TexManager, saveMenuTextureEnterFrame->slotTexNames[i], -1);
        int mode2 = w.saveMenu.mode;
        if (!mode2 || mode2 == 2)
            InitMenuMesSet(0, GetPackFile2(readBGFile->data, 0x29eb18 /* "allmenu.mes" */, 0));
        CommonMenuMes2->fitToText = 1;
        CommonMenuMes2->numberZero = 1;
        CommonMenuMes2->numberSigned = 0;
        CommonMenuMes2->cursorOnly = 1;
        int n = packFile2 + readBGFile->size;
        copyBlock(AddressOf(saveMenuTextureEnterFrame, parts[0]), 0x294020, 36, 16);
        int i = 0;
        for (;;)
        {
            if (i >= 3)
            {
                CMemoryCardAccess_SetBuff(g_McAccess, n);
                CMemoryCardAccess_SetIconData(g_McAccess, AddressOf(saveMenuTextureEnterFrame, parts[0]));
                CMemoryCardAccess_MakeMcIconSysInfo(g_McAccess);
                return 1;
            }
            loopTurned();
            saveMenuTextureEnterFrame->parts[i].file = GetPackFile2(readBGFile->data, Pointer<PackFileRequest>(int(AddressOf(saveMenuTextureEnterFrame, parts[i]).address))->name, AddressOf(saveMenuTextureEnterFrame, parts[i].size));
            i++;
        }
    }

    // void DrawNewFileTemplete(int x, int y, int alpha): an empty slot's board at (x, y rounded up to even): its three
    // strips of frame (each a left end, a middle and a right end), fading in by row, and the "new file" text in the
    // language's sprite.
    DC_FUNCTION(0x223460, "DrawNewFileTemplete__Fiii", void, DrawNewFileTemplete, (int x4, int y4, int alpha))
    {
        Frame<0x190> frame;
        Pointer<IntRect> intRect(frame + 0x160);
        Pointer<IntRect> intRect2(frame + 0x170);
        Pointer<int> value(frame + 0x180);
        Pointer<int> value2(frame + 0x184);
        Pointer<SpriteRgba> spriteRgba(frame + 0x188);
        Pointer<SpriteRgba> spriteRgba2(frame + 0x18c);
        World &w = world();
        int i = y4;
        int i2 = y4 & 1;
        if (i < 0 && i2)
            i2 -= 2;
        if (i2)
            i++;
        *spriteRgba = *Pointer<SpriteRgba>(0x2a2168);
        spriteRgba->alpha = alpha;
        *spriteRgba2 = *Pointer<SpriteRgba>(0x2a216c);
        spriteRgba2->alpha = alpha;
        GetSaveBoardAlphaInfo(i, 16, value, value2, 128);
        spriteRgba->alpha = uint8_t(*value);
        spriteRgba2->alpha = uint8_t(*value2);
        set2DSprite7(0, w.saveTexture, Rect(x4, i, 16, 15), Rect(288, 136, 16, 16), spriteRgba, spriteRgba, spriteRgba2, spriteRgba2, 1);
        set2DSprite7(0, w.saveTexture, Rect(x4 + 368, i, 16, 15), Rect(320, 136, 16, 16), spriteRgba, spriteRgba, spriteRgba2, spriteRgba2, 1);
        set2DSprite7(0, w.saveTexture, Rect(x4 + 16, i, 352, 15), Rect(304, 136, 16, 16), spriteRgba, spriteRgba, spriteRgba2, spriteRgba2, 1);
        GetSaveBoardAlphaInfo(i + 120, 16, value, value2, 128);
        spriteRgba->alpha = uint8_t(*value);
        spriteRgba2->alpha = uint8_t(*value2);
        set2DSprite7(0, w.saveTexture, Rect(x4, i + 120, 16, 15), Rect(288, 168, 16, 16), spriteRgba, spriteRgba, spriteRgba2, spriteRgba2, 1);
        set2DSprite7(0, w.saveTexture, Rect(x4 + 368, i + 120, 16, 15), Rect(320, 168, 16, 16), spriteRgba, spriteRgba, spriteRgba2, spriteRgba2, 1);
        set2DSprite7(0, w.saveTexture, Rect(x4 + 16, i + 120, 352, 15), Rect(304, 168, 16, 16), spriteRgba, spriteRgba, spriteRgba2, spriteRgba2, 1);
        GetSaveBoardAlphaInfo(i + 16, 104, value, value2, 128);
        spriteRgba->alpha = uint8_t(*value);
        spriteRgba2->alpha = uint8_t(*value2);
        set2DSprite7(0, w.saveTexture, Rect(x4, i + 15, 16, 105), Rect(288, 152, 16, 16), spriteRgba, spriteRgba, spriteRgba2, spriteRgba2, 1);
        set2DSprite7(0, w.saveTexture, Rect(x4 + 368, i + 15, 16, 105), Rect(320, 152, 16, 16), spriteRgba, spriteRgba, spriteRgba2, spriteRgba2, 1);
        GetSaveBoardAlphaInfo(i + 53, 30, value, value2, 128);
        spriteRgba->alpha = uint8_t(*value);
        spriteRgba2->alpha = uint8_t(*value2);
        *intRect2 = {268, 184, 116, 30};
        *intRect = {x4 + 134, i + 53, 116, 30};
        int vif1Packet = GetVif1Packet();
        set2DSprite7(vif1Packet, w.saveTexture, intRect, intRect2, spriteRgba, spriteRgba, spriteRgba2, spriteRgba2, 1);
    }

    // void DrawSaveBoard(SAVEDATA_INFO *info, CTexture **textures, int x, int y, int unused, int alpha): a saved game's
    // board at (x, y): its frame, the saved floor's digits, the characters' names, the play time (h:mm:ss, at most
    // 99:59:59 + ...), the saved hours' digits, the dungeon's map icon (14 a row, its second texture past 14) and its
    // item boxes, each colour's alpha by its row (GetSaveBoardAlphaInfo).
    DC_FUNCTION(0x222aa0, "DrawSaveBoard__FP13SAVEDATA_INFOPP8CTextureiiii", void, DrawSaveBoard, (Pointer<McFileInfo> info, int textures, int x4, int y4, int unused, int alpha))
    {
        Frame<0x360> frame;
        Pointer<uint32_t> values(frame + 0xb0);
        Pointer<uint32_t> values2(frame + 0x170);
        Pointer<uint32_t> values3(frame + 0x180);
        Pointer<IntRect> intRect(frame + 0x190);
        Pointer<int16_t> values4(frame + 0x1a0);
        Pointer<uint32_t> values5(frame + 0x328);
        Pointer<SpriteRgba> spriteRgba(frame + 0x338);
        Pointer<SpriteRgba> spriteRgba2(frame + 0x33c);
        Pointer<int> value(frame + 0x340);
        Pointer<int> value2(frame + 0x344);
        Pointer<int> value3(frame + 0x348);
        Pointer<int> value4(frame + 0x34c);
        Pointer<int> value5(frame + 0x350);
        Pointer<int> value6(frame + 0x354);
        Pointer<int> value7(frame + 0x358);
        Pointer<int> value8(frame + 0x35c);
        World &w = world();
        values[47] = textures;
        if (!info)
            return;
        *spriteRgba = *Pointer<SpriteRgba>(0x2a2160);
        spriteRgba->alpha = alpha;
        *spriteRgba2 = *Pointer<SpriteRgba>(0x2a2164);
        spriteRgba2->alpha = alpha;
        GetSaveBoardAlphaInfo(y4, 136, value, value2, alpha);
        spriteRgba->alpha = uint8_t(*value);
        spriteRgba2->alpha = uint8_t(*value2);
        DrawMenu2DSprite3(w.saveTexture, Rect(x4, y4, 384, 135), Rect(0, 0, 384, 136), spriteRgba, spriteRgba, spriteRgba2, spriteRgba2);
        int i = x4 + 84;
        int n = y4 + 8;
        copyBytes(values2, 0x294050, 16);
        GetSaveBoardAlphaInfo(y4, 16, value, value2, alpha);
        spriteRgba->alpha = uint8_t(*value);
        spriteRgba2->alpha = uint8_t(*value2);
        if (info)
        {
            values[4] = info->number;
            values[0] = GetNumberKeta(values[4]);
            while (turn(int(values[0]) > 0))
            {
                *value3 = n;
                int n2 = values2[2];
                i -= n2 - 1;
                values[28] = values2[0] + n2 * (int(values[4]) % 10);
                *value4 = values2[1];
                *value5 = values2[3];
                MenuTextureClip(value3, value4, value5, 0, 448);
                int n3 = *value5;
                DrawMenu2DSprite3(w.saveTexture, Rect(i, *value3, n2, n3 - 1), Rect(values[28], *value4, n2, n3), spriteRgba, spriteRgba, spriteRgba2, spriteRgba2);
                values[4] = int(values[4]) / 10;
                values[0]--;
            }
        }
        int n2 = y4 + 28;
        GetSaveBoardAlphaInfo(y4, 22, value, value2, alpha);
        spriteRgba->alpha = uint8_t(*value);
        spriteRgba2->alpha = uint8_t(*value2);
        int n3 = x4 + 34;
        int n4 = int(AddressOf(info, charaName[0]).address);
        if (n4)
            DrawSaveBoardCharaName2(n3, n2, n4, values[47], *spriteRgba.as<uint32_t>(), *spriteRgba2.as<uint32_t>());
        copyBytes(values3, 0x294060, 16);
        values[8] = x4 + 146;
        int i2 = values[8] + 10;
        int n5 = y4 + 54;
        GetSaveBoardAlphaInfo(n5, 18, value, value2, alpha);
        spriteRgba->alpha = uint8_t(*value);
        spriteRgba2->alpha = uint8_t(*value2);
        int fptosi2 = fptosi(info->playTime);
        // Seconds (the frames / 60, at most 0x14996C4 frames: 99:59:59 + ...), then hours, minutes, seconds.
        if (fptosi2 >= (GlobalDataBuffer + (GlobalDataBuffer + (GlobalDataBuffer + (GlobalDataBuffer + (GlobalDataBuffer + (GlobalDataBuffer + (GlobalDataBuffer + 0x1ec380).address).address).address).address).address).address).address)
            fptosi2 = (GlobalDataBuffer + (GlobalDataBuffer + (GlobalDataBuffer + (GlobalDataBuffer + (GlobalDataBuffer + (GlobalDataBuffer + (GlobalDataBuffer + 0x1ec344).address).address).address).address).address).address).address;
        int n6 = fptosi2 / 60;
        int n7 = n6 / 3600;
        values5[0] = n7;
        values5[1] = (n6 / 60 - n7 * 60) % 60;
        values5[2] = n6 % 60;
        values[12] = 2;
        while (turn(int(values[12]) >= 0))
        {
            values[16] = values5[values[12]];
            values[36] = values3[3];
            int n8 = values3[2];
            values[32] = values3[1];
            DrawMenu2DSprite3(w.saveTexture, Rect(i2, n5, n8, values[36]), Rect(values3[0] + n8 * (int(values[16]) / 10), values[32], n8, values[36]), spriteRgba, spriteRgba, spriteRgba2, spriteRgba2);
            DrawMenu2DSprite3(w.saveTexture, Rect(i2 + n8, n5, n8, values[36]), Rect(values3[0] + n8 * (int(values[16]) % 10), values[32], n8, values[36]), spriteRgba, spriteRgba, spriteRgba2, spriteRgba2);
            i2 -= 30;
            values[12]--;
        }
        *intRect = {256, 184, 12, 18};
        GetSaveBoardAlphaInfo(n5, 18, value, value2, alpha);
        spriteRgba->alpha = uint8_t(*value);
        spriteRgba2->alpha = uint8_t(*value2);
        int n8 = values[8] + 2;
        DrawMenu2DSprite3(w.saveTexture, Rect(n8, n5, 12, 18), intRect, spriteRgba, spriteRgba, spriteRgba2, spriteRgba2);
        DrawMenu2DSprite3(w.saveTexture, Rect(n8 - 30, n5, 12, 18), intRect, spriteRgba, spriteRgba, spriteRgba2, spriteRgba2);
        int i3 = x4 + 136;
        int n9 = y4 + 82;
        GetSaveBoardAlphaInfo(n9, 18, value, value2, alpha);
        spriteRgba->alpha = uint8_t(*value);
        spriteRgba2->alpha = uint8_t(*value2);
        values[24] = info->questSum;
        values[20] = GetNumberKeta(values[24]);
        while (turn(int(values[20]) > 0))
        {
            *value6 = n9;
            int n10 = values2[2];
            i3 -= n10 - 1;
            values[40] = values2[0] + n10 * (int(values[24]) % 10);
            *value7 = values2[1];
            *value8 = values2[3];
            MenuTextureClip(value6, value7, value8, 0, 448);
            int n11 = *value8;
            DrawMenu2DSprite3(w.saveTexture, Rect(i3, *value6, n10, n11 - 1), Rect(values[40], *value7, n10, n11), spriteRgba, spriteRgba, spriteRgba2, spriteRgba2);
            values[24] = int(values[24]) / 10;
            values[20]--;
        }
        // The dungeon's map icon: its cell from the 0x294070 table (one of 15 halves by the saved dungeon).
        int mapNo = info->mapNo;
        copyBlock(values4, 0x294070, 124, 16);
        int n10 = int16_t(values4[mapNo]);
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
            values4[mapNo] = n10 - 14;
            int n13 = int16_t(values4[mapNo]);
            int n14 = n13 / 7;
            n11 = n14 * 136;
            int n15 = n13 % 7;
            n12 = n15 * 20 + 324;
        }
        int n13 = y4 + 99;
        GetSaveBoardAlphaInfo(n13, 20, value, value2, alpha);
        spriteRgba->alpha = uint8_t(*value);
        spriteRgba2->alpha = uint8_t(*value2);
        DrawMenu2DSprite3(w.saveTexture, Rect(x4 + 35, n13, 136, 21), Rect(n11, n12, 136, 20), spriteRgba, spriteRgba, spriteRgba2, spriteRgba2);
        int n14 = x4 + 207;
        int i4 = n14;
        int i5 = y4 + 26;
        GetSaveBoardAlphaInfo(i5, 48, value, value2, alpha);
        spriteRgba->alpha = uint8_t(*value);
        spriteRgba2->alpha = uint8_t(*value2);
        // The item boxes: info's count (a byte), three a row.
        for (int i6 = 0; turn(i6 < info->partySize); i6++)
        {
            DrawMenu2DSprite3(w.saveTexture, Rect(i4, i5, 48, 49), Rect(i6 * 48, 136, 48, 48), spriteRgba, spriteRgba, spriteRgba2, spriteRgba2);
            i4 += 56;
            if (i6 == 2)
            {
                i4 = n14;
                i5 += 52;
                GetSaveBoardAlphaInfo(i5, 48, value, value2, alpha);
                spriteRgba->alpha = uint8_t(*value);
                spriteRgba2->alpha = uint8_t(*value2);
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
        Pointer<uint32_t> values(frame + 0x70);
        Pointer<IntRect> intRect(frame + 0x80);
        Pointer<Float> values2(frame + 0xf8);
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
        copyBytes(values2, 0x2a2158, 8);
        CommonMenuMes2->anchorMode = -1;
        int funcNo = CMemoryCardAccess_GetFuncNo(g_McAccess);
        // The message window's place: by the card's function (7: formatting), else, while saving (1), by the step.
        if (funcNo == 7)
        {
            values2[0] = 216.0f;
            values2[1] = 180.0f;
            CommonMenuMes2->anchorMode = 5;
        }
        else if (funcNo == 1)
        {
            switch (uint64_t(w.saveMenu.step))
            {
            case 14:
                values2[0] = 230.0f;
                values2[1] = 140.0f;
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
                values2[0] = 246.0f;
                values2[1] = 156.0f;
                CommonMenuMes2->anchorMode = 5;
                goto L2;
            case 17:
            case 3:
            case 16:
            case 15:
                values2[0] = 184.0f;
                values2[1] = 152.0f;
                CommonMenuMes2->anchorMode = 5;
                goto L2;
            case 2:
                values2[0] = 240.0f;
                values2[1] = 154.0f;
                CommonMenuMes2->anchorMode = 5;
                goto L2;
            default:
                goto L2;
            }
            values2[0] = 196.0f;
            values2[1] = 140.0f;
            CommonMenuMes2->anchorMode = 5;
        L1:
            values2[0] = 196.0f;
            values2[1] = 140.0f;
            CommonMenuMes2->anchorMode = 5;
        }
        else
        {
            values2[0] = 184.0f;
            values2[1] = 152.0f;
            CommonMenuMes2->anchorMode = 5;
        }
    L2:
        MenuTextureReload(CommonMenuMes2->fontTexture);
        CommonMenuMes2->alpha = n;
        if (CommonMenuMes2->alpha >= 129)
            CommonMenuMes2->alpha = 128;
        if (CommonMenuMes2->alpha < 0)
            CommonMenuMes2->alpha = 0;
        int fptosi2 = fptosi(values2[0]);
        DrawMenuClsMes(CommonMenuMes2, fptosi2, fptosi(values2[1]));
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
            copyBytes(values, 0x293fd0, 16);
            Float f4 = Float(n4) + 7.0f * cosf(0.08055366f * Float(w.saveBlink));
            Float f5 = Float(n5) + 5.0f * sinf(0.116355285f * Float(w.saveBlink));
            *intRect = {352, 214, 32, 32};
            int n6 = values[3];
            int n7 = values[2];
            DrawMenu2DSprite2(w.saveTexture, Rect(fptosi(5.0f + f4), fptosi(3.0f + f5), n7, n6), intRect, 0, 0, 0, n);
            DrawMenu2DSprite(w.saveTexture, Rect(fptosi(f4), fptosi(f5), n7, n6), intRect, n);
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
        DrawMenu2DSprite(w.saveTexture, Rect(70, 50, 58, 39), Rect(272, 216, 58, 40), n);
        DrawMenu2DSprite(w.saveTexture, Rect(134, 55, 74, 30), Rect(272, 256, 74, 30), n);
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
            Pointer<CSaveData>(CSaveData_GetConfigData(w.saveDataPtr))->config14 = mode2 == 2;
            Pointer<CSaveData> configData(CSaveData_GetConfigData(w.saveDataPtr));
            printf(0x29eb40 /* "SaveData clear flag = %d\n" */, configData->config14);
            w.saveMenuConfigRead = w.saveMenu.mode == 2;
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
