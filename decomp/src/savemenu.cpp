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
        Pointer<uint8_t> bytes(frame + 0x0);
        Pointer<uint32_t> values(frame + 0x50);
        Pointer<PackFileRequest> packFileRequest(frame + 0x90);
        World &w = world();
        ReadBG();
        if (ReadBGSync())
            return 0;
        copyBlock(values, 0x293fe0, 36, 16);
        int textureId = w.saveMenu.textureId;
        values[1] = textureId;
        values[4] = textureId;
        Pointer<ReadBGRequest> readBGFile = GetReadBGFile(0);
        int packFile = GetPackFile2(readBGFile->data, 0x29ece0 /* "saveimg.img" */, 0);
        values[3] = packFile;
        CTextureManager_DeleteTextureBlock(TexManager, w.saveMenu.textureId);
        CTextureManager_CleanUpTextureList(TexManager);
        CTextureManager_LoadTextureBlockEX(TexManager, -1, values);
        w.saveTexture = CTextureManager_GetTexture2(TexManager, 0x29ecf0 /* "save" */, -1).address;
        copyBytes(AddressOf(saveMenuTextureEnterFrame, slotTexNames[0]), 0x294010, 16);
        for (int slotTexName = 0; turn(slotTexName < 4); slotTexName++)
            SaveMenuMojiTextbl[slotTexName] = CTextureManager_GetTexture2(TexManager, saveMenuTextureEnterFrame->slotTexNames[slotTexName], -1).address;
        int mode = w.saveMenu.mode;
        if (!mode || mode == 2)
            InitMenuMesSet(0, GetPackFile2(readBGFile->data, 0x29eb18 /* "allmenu.mes" */, 0));
        CommonMenuMes2->fitToText = 1;
        CommonMenuMes2->numberZero = 1;
        CommonMenuMes2->numberSigned = 0;
        CommonMenuMes2->cursorOnly = 1;
        int size = packFile + readBGFile->size;
        copyBlock(packFileRequest, 0x294020, 36, 16);
        int part = 0;
        for (;;)
        {
            if (part >= 3)
            {
                CMemoryCardAccess_SetBuff(g_McAccess, size);
                CMemoryCardAccess_SetIconData(g_McAccess, packFileRequest);
                CMemoryCardAccess_MakeMcIconSysInfo(g_McAccess);
                return 1;
            }
            loopTurned();
            saveMenuTextureEnterFrame->parts[part].file = GetPackFile2(readBGFile->data, packFileRequest[part].name, part * 12 + bytes.address + 152);
            part++;
        }
    }

    // void DrawNewFileTemplete(int x, int y, int alpha): an empty slot's board at (x, y rounded up to even): its three
    // strips of frame (each a left end, a middle and a right end), fading in by row, and the "new file" text in the
    // language's sprite.
    DC_FUNCTION(0x223460, "DrawNewFileTemplete__Fiii", void, DrawNewFileTemplete, (int x, int y, int alpha))
    {
        Frame<0x190> frame;
        Pointer<IntRect> intRect(frame + 0x160);
        Pointer<IntRect> intRect2(frame + 0x170);
        Pointer<int> out(frame + 0x180);
        Pointer<int> out2(frame + 0x184);
        Pointer<SpriteRgba> spriteRgba(frame + 0x188);
        Pointer<SpriteRgba> spriteRgba2(frame + 0x18c);
        World &w = world();
        int y2 = y;
        int i = y & 1;
        if (y2 < 0 && i)
            i -= 2;
        if (i)
            y2++;
        *spriteRgba = *Pointer<SpriteRgba>(0x2a2168);
        spriteRgba->alpha = alpha;
        *spriteRgba2 = *Pointer<SpriteRgba>(0x2a216c);
        spriteRgba2->alpha = alpha;
        GetSaveBoardAlphaInfo(y2, 16, out, out2, 128);
        spriteRgba->alpha = uint8_t(*out);
        spriteRgba2->alpha = uint8_t(*out2);
        set2DSprite7(0, w.saveTexture, Rect(x, y2, 16, 15), Rect(288, 136, 16, 16), spriteRgba, spriteRgba, spriteRgba2, spriteRgba2, 1);
        set2DSprite7(0, w.saveTexture, Rect(x + 368, y2, 16, 15), Rect(320, 136, 16, 16), spriteRgba, spriteRgba, spriteRgba2, spriteRgba2, 1);
        set2DSprite7(0, w.saveTexture, Rect(x + 16, y2, 352, 15), Rect(304, 136, 16, 16), spriteRgba, spriteRgba, spriteRgba2, spriteRgba2, 1);
        GetSaveBoardAlphaInfo(y2 + 120, 16, out, out2, 128);
        spriteRgba->alpha = uint8_t(*out);
        spriteRgba2->alpha = uint8_t(*out2);
        set2DSprite7(0, w.saveTexture, Rect(x, y2 + 120, 16, 15), Rect(288, 168, 16, 16), spriteRgba, spriteRgba, spriteRgba2, spriteRgba2, 1);
        set2DSprite7(0, w.saveTexture, Rect(x + 368, y2 + 120, 16, 15), Rect(320, 168, 16, 16), spriteRgba, spriteRgba, spriteRgba2, spriteRgba2, 1);
        set2DSprite7(0, w.saveTexture, Rect(x + 16, y2 + 120, 352, 15), Rect(304, 168, 16, 16), spriteRgba, spriteRgba, spriteRgba2, spriteRgba2, 1);
        GetSaveBoardAlphaInfo(y2 + 16, 104, out, out2, 128);
        spriteRgba->alpha = uint8_t(*out);
        spriteRgba2->alpha = uint8_t(*out2);
        set2DSprite7(0, w.saveTexture, Rect(x, y2 + 15, 16, 105), Rect(288, 152, 16, 16), spriteRgba, spriteRgba, spriteRgba2, spriteRgba2, 1);
        set2DSprite7(0, w.saveTexture, Rect(x + 368, y2 + 15, 16, 105), Rect(320, 152, 16, 16), spriteRgba, spriteRgba, spriteRgba2, spriteRgba2, 1);
        GetSaveBoardAlphaInfo(y2 + 53, 30, out, out2, 128);
        spriteRgba->alpha = uint8_t(*out);
        spriteRgba2->alpha = uint8_t(*out2);
        *intRect2 = {268, 184, 116, 30};
        *intRect = {x + 134, y2 + 53, 116, 30};
        int vif1Packet = GetVif1Packet();
        set2DSprite7(vif1Packet, w.saveTexture, intRect, intRect2, spriteRgba, spriteRgba, spriteRgba2, spriteRgba2, 1);
    }

    // void DrawSaveBoard(SAVEDATA_INFO *info, CTexture **textures, int x, int y, int unused, int alpha): a saved game's
    // board at (x, y): its frame, the saved floor's digits, the characters' names, the play time (h:mm:ss, at most
    // 99:59:59 + ...), the saved hours' digits, the dungeon's map icon (14 a row, its second texture past 14) and its
    // item boxes, each colour's alpha by its row (GetSaveBoardAlphaInfo).
    DC_FUNCTION(0x222aa0, "DrawSaveBoard__FP13SAVEDATA_INFOPP8CTextureiiii", void, DrawSaveBoard, (Pointer<McFileInfo> info, int textures, int x, int y, int unused, int alpha))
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
        Pointer<int> out(frame + 0x340);
        Pointer<int> out2(frame + 0x344);
        Pointer<int> value(frame + 0x348);
        Pointer<int> value2(frame + 0x34c);
        Pointer<int> value3(frame + 0x350);
        Pointer<int> value4(frame + 0x354);
        Pointer<int> value5(frame + 0x358);
        Pointer<int> value6(frame + 0x35c);
        values[47] = textures;
        if (!info)
            return;
        *spriteRgba = *Pointer<SpriteRgba>(0x2a2160);
        spriteRgba->alpha = alpha;
        *spriteRgba2 = *Pointer<SpriteRgba>(0x2a2164);
        spriteRgba2->alpha = alpha;
        GetSaveBoardAlphaInfo(y, 136, out, out2, alpha);
        spriteRgba->alpha = uint8_t(*out);
        spriteRgba2->alpha = uint8_t(*out2);
        DrawMenu2DSprite3(world().saveTexture, Rect(x, y, 384, 135), Rect(0, 0, 384, 136), spriteRgba, spriteRgba, spriteRgba2, spriteRgba2);
        int x2 = x + 84;
        int n = y + 8;
        copyBytes(values2, 0x294050, 16);
        GetSaveBoardAlphaInfo(y, 16, out, out2, alpha);
        spriteRgba->alpha = uint8_t(*out);
        spriteRgba2->alpha = uint8_t(*out2);
        if (info)
        {
            values[4] = info->number;
            values[0] = GetNumberKeta(values[4]);
            while (turn(int(values[0]) > 0))
            {
                *value = n;
                int w = values2[2];
                x2 -= w - 1;
                values[28] = values2[0] + w * (int(values[4]) % 10);
                *value2 = values2[1];
                *value3 = values2[3];
                MenuTextureClip(value, value2, value3, 0, 448);
                int h = *value3;
                DrawMenu2DSprite3(world().saveTexture, Rect(x2, *value, w, h - 1), Rect(values[28], *value2, w, h), spriteRgba, spriteRgba, spriteRgba2, spriteRgba2);
                values[4] = int(values[4]) / 10;
                values[0]--;
            }
        }
        int y2 = y + 28;
        GetSaveBoardAlphaInfo(y, 22, out, out2, alpha);
        spriteRgba->alpha = uint8_t(*out);
        spriteRgba2->alpha = uint8_t(*out2);
        int n2 = x + 34;
        int n3 = int(AddressOf(info, charaName[0]).address);
        if (n3)
            DrawSaveBoardCharaName2(n2, y2, n3, values[47], *spriteRgba.as<uint32_t>(), *spriteRgba2.as<uint32_t>());
        copyBytes(values3, 0x294060, 16);
        values[8] = x + 146;
        int x3 = values[8] + 10;
        int y3 = y + 54;
        GetSaveBoardAlphaInfo(y3, 18, out, out2, alpha);
        spriteRgba->alpha = uint8_t(*out);
        spriteRgba2->alpha = uint8_t(*out2);
        int playTime = fptosi(info->playTime);
        // Seconds (the frames / 60, at most 0x14996C4 frames: 99:59:59 + ...), then hours, minutes, seconds.
        if (playTime >= (GlobalDataBuffer + (GlobalDataBuffer + (GlobalDataBuffer + (GlobalDataBuffer + (GlobalDataBuffer + (GlobalDataBuffer + (GlobalDataBuffer + 0x1ec380).address).address).address).address).address).address).address)
            playTime = (GlobalDataBuffer + (GlobalDataBuffer + (GlobalDataBuffer + (GlobalDataBuffer + (GlobalDataBuffer + (GlobalDataBuffer + (GlobalDataBuffer + 0x1ec344).address).address).address).address).address).address).address;
        int n4 = playTime / 60;
        int n5 = n4 / 3600;
        values5[0] = n5;
        values5[1] = (n4 / 60 - n5 * 60) % 60;
        values5[2] = n4 % 60;
        values[12] = 2;
        while (turn(int(values[12]) >= 0))
        {
            values[16] = values5[values[12]];
            values[36] = values3[3];
            int w = values3[2];
            values[32] = values3[1];
            DrawMenu2DSprite3(world().saveTexture, Rect(x3, y3, w, values[36]), Rect(values3[0] + w * (int(values[16]) / 10), values[32], w, values[36]), spriteRgba, spriteRgba, spriteRgba2, spriteRgba2);
            DrawMenu2DSprite3(world().saveTexture, Rect(x3 + w, y3, w, values[36]), Rect(values3[0] + w * (int(values[16]) % 10), values[32], w, values[36]), spriteRgba, spriteRgba, spriteRgba2, spriteRgba2);
            x3 -= 30;
            values[12]--;
        }
        *intRect = {256, 184, 12, 18};
        GetSaveBoardAlphaInfo(y3, 18, out, out2, alpha);
        spriteRgba->alpha = uint8_t(*out);
        spriteRgba2->alpha = uint8_t(*out2);
        int x4 = values[8] + 2;
        DrawMenu2DSprite3(world().saveTexture, Rect(x4, y3, 12, 18), intRect, spriteRgba, spriteRgba, spriteRgba2, spriteRgba2);
        DrawMenu2DSprite3(world().saveTexture, Rect(x4 - 30, y3, 12, 18), intRect, spriteRgba, spriteRgba, spriteRgba2, spriteRgba2);
        int x5 = x + 136;
        int y4 = y + 82;
        GetSaveBoardAlphaInfo(y4, 18, out, out2, alpha);
        spriteRgba->alpha = uint8_t(*out);
        spriteRgba2->alpha = uint8_t(*out2);
        values[24] = info->questSum;
        values[20] = GetNumberKeta(values[24]);
        while (turn(int(values[20]) > 0))
        {
            *value4 = y4;
            int w = values2[2];
            x5 -= w - 1;
            values[40] = values2[0] + w * (int(values[24]) % 10);
            *value5 = values2[1];
            *value6 = values2[3];
            MenuTextureClip(value4, value5, value6, 0, 448);
            int h = *value6;
            DrawMenu2DSprite3(world().saveTexture, Rect(x5, *value4, w, h - 1), Rect(values[40], *value5, w, h), spriteRgba, spriteRgba, spriteRgba2, spriteRgba2);
            values[24] = int(values[24]) / 10;
            values[20]--;
        }
        // The dungeon's map icon: its cell from the 0x294070 table (one of 15 halves by the saved dungeon).
        int mapNo = info->mapNo;
        copyBlock(values4, 0x294070, 124, 16);
        int n6 = int16_t(values4[mapNo]);
        int x6;
        int y5;
        if (n6 < 14)
        {
            int n7 = n6 / 7;
            x6 = n7 * 136;
            int n8 = n6 % 7;
            y5 = n8 * 20 + 184;
        }
        else
        {
            values4[mapNo] = n6 - 14;
            int n7 = int16_t(values4[mapNo]);
            int n8 = n7 / 7;
            x6 = n8 * 136;
            int n9 = n7 % 7;
            y5 = n9 * 20 + 324;
        }
        int y6 = y + 99;
        GetSaveBoardAlphaInfo(y6, 20, out, out2, alpha);
        spriteRgba->alpha = uint8_t(*out);
        spriteRgba2->alpha = uint8_t(*out2);
        DrawMenu2DSprite3(world().saveTexture, Rect(x + 35, y6, 136, 21), Rect(x6, y5, 136, 20), spriteRgba, spriteRgba, spriteRgba2, spriteRgba2);
        int n7 = x + 207;
        int x7 = n7;
        int y7 = y + 26;
        GetSaveBoardAlphaInfo(y7, 48, out, out2, alpha);
        spriteRgba->alpha = uint8_t(*out);
        spriteRgba2->alpha = uint8_t(*out2);
        // The item boxes: info's count (a byte), three a row.
        for (int partySize = 0; turn(partySize < info->partySize); partySize++)
        {
            DrawMenu2DSprite3(world().saveTexture, Rect(x7, y7, 48, 49), Rect(partySize * 48, 136, 48, 48), spriteRgba, spriteRgba, spriteRgba2, spriteRgba2);
            x7 += 56;
            if (partySize == 2)
            {
                x7 = n7;
                y7 += 52;
                GetSaveBoardAlphaInfo(y7, 48, out, out2, alpha);
                spriteRgba->alpha = uint8_t(*out);
                spriteRgba2->alpha = uint8_t(*out2);
            }
        }
    }

    // void DrawMenuSave(char *): with the menu on, its fade, its window (fading by step), the twelve slots scrolled
    // into place (a board each, or an empty one; not while the card is being formatted or checked), the message
    // window placed by the step (and the card's function), the cursor breathing over the chosen slot, and the
    // step's buttons or the main menu's icon.
    DC_FUNCTION(0x2203d0, "DrawMenuSave__FPc", void, DrawMenuSave, (Pointer<char> a0))
    {
        Frame<0x100> frame;
        Pointer<uint32_t> values(frame + 0x70);
        Pointer<IntRect> intRect(frame + 0x80);
        Pointer<Float> values2(frame + 0xf8);
        if (!world().saveMenu.on)
            return;
        setbilinear(0);
        if (world().saveMenu.mode == 2)
            AllFillBoxForMenu(0, 0, 0, 128);
        int alpha = 128;
        int step = world().saveMenu.step;
        if (step == 1)
        {
            alpha = 128 - (world().saveMenu.timer << 2);
            if (alpha < 0)
                alpha = 0;
        }
        else if (!step)
        {
            int timer = world().saveMenu.timer;
            alpha = timer * 6;
            if (alpha >= 129)
                alpha = 128;
        }
        MenuTextureReload(world().saveMenu.textureId);
        // The slots' scroll: 150 - 150 * the chosen slot, eased by a quarter (an int).
        Float scrolled = Float(world().saveMenu.scrolled);
        world().saveMenu.scrolled = fptosi(scrolled + (150.0f - 150.0f * Float(world().saveMenu.slot) - scrolled) / 4.0f);
        Float y = Float(world().saveMenu.scrolled);
        int unused = 128;
        int step2 = world().saveMenu.step;
        if (step2 == 19)
            unused = 64;
        else if (step2 == 17)
            unused = 64;
        else if (step2 == 14)
            unused = 64;
        else if (step2 == 13)
            unused = 64;
        else if (step2 == 12)
            unused = 64;
        else if (step2 == 9)
            unused = 64;
        int flag = 0;
        if (step2 == 13)
            flag = 1;
        else if (step2 == 12)
            flag = 1;
        else if (step2 == 9)
            flag = 1;
        else if (step2 == 8)
            flag = 1;
        else if (step2 == 7)
            flag = 1;
        if (step2 == 1 && !world().saveMenu.mode && world().saveMenu.newFile)
            flag = 1;
        if (flag && uint32_t(CMemoryCardAccess_GetFuncNo(g_McAccess) - 4) >= 2)
        {
            for (int file = 0; turn(file < 12); file++)
            {
                if (AddressOf(g_McAccess, files[file]).address)
                {
                    if (!g_McAccess->files[file].used)
                    {
                        int x = fptosi(140.0f);
                        DrawNewFileTemplete(x, fptosi(y), alpha);
                    }
                    else
                    {
                        int x = fptosi(140.0f);
                        DrawSaveBoard(AddressOf(g_McAccess, files[file]), SaveMenuMojiTextbl, x, fptosi(y), unused, alpha);
                    }
                    y += 150.0f;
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
            switch (uint64_t(world().saveMenu.step))
            {
            case 12:
            case 9:
                values2[0] = 246.0f;
                values2[1] = 156.0f;
                CommonMenuMes2->anchorMode = 5;
                break;
            case 17:
            case 3:
            case 16:
            case 15:
                values2[0] = 184.0f;
                values2[1] = 152.0f;
                CommonMenuMes2->anchorMode = 5;
                break;
            case 2:
                values2[0] = 240.0f;
                values2[1] = 154.0f;
                CommonMenuMes2->anchorMode = 5;
                break;
            case 14:
                values2[0] = 230.0f;
                values2[1] = 140.0f;
                CommonMenuMes2->anchorMode = 5;
                [[fallthrough]];
            case 22:
                values2[0] = 196.0f;
                values2[1] = 140.0f;
                CommonMenuMes2->anchorMode = 5;
                [[fallthrough]];
            case 11:
            case 25:
            case 19:
                values2[0] = 196.0f;
                values2[1] = 140.0f;
                CommonMenuMes2->anchorMode = 5;
                break;
            }
        }
        else
        {
            values2[0] = 184.0f;
            values2[1] = 152.0f;
            CommonMenuMes2->anchorMode = 5;
        }
        MenuTextureReload(CommonMenuMes2->fontTexture);
        CommonMenuMes2->alpha = alpha;
        if (CommonMenuMes2->alpha >= 129)
            CommonMenuMes2->alpha = 128;
        if (CommonMenuMes2->alpha < 0)
            CommonMenuMes2->alpha = 0;
        int x = fptosi(values2[0]);
        DrawMenuClsMes(CommonMenuMes2, x, fptosi(values2[1]));
        // the chosen slot + 2 as the message's cursor at steps 2 and 3.
        int n = -1;
        int n2 = -1;
        CommonMenuMes2->cursorLine = -1;
        int step3 = world().saveMenu.step;
        if (step3 == 7)
        {
            if (CMemoryCardAccess_GetFuncNo(g_McAccess) != 4 && CMemoryCardAccess_GetFuncNo(g_McAccess) != 5)
            {
                n = 120;
                n2 = 188;
            }
        }
        else if (step3 == 3 || step3 == 2)
            CommonMenuMes2->cursorLine = world().saveMenu.slot + 2;
        if (n > 0 && n2 > 0)
        {
            if (!world().saveBlinkStarted)
            {
                world().saveBlink = 0;
                world().saveBlinkStarted = 1;
            }
            copyBytes(values, 0x293fd0, 16);
            Float x2 = Float(n) + 7.0f * cosf(0.08055366f * Float(world().saveBlink));
            Float y2 = Float(n2) + 5.0f * sinf(0.116355285f * Float(world().saveBlink));
            *intRect = {352, 214, 32, 32};
            int h = values[3];
            int w = values[2];
            DrawMenu2DSprite2(world().saveTexture, Rect(fptosi(5.0f + x2), fptosi(3.0f + y2), w, h), intRect, 0, 0, 0, alpha);
            DrawMenu2DSprite(world().saveTexture, Rect(fptosi(x2), fptosi(y2), w, h), intRect, alpha);
            world().saveBlink++;
            if (Float(world().saveBlink) >= Float(105299))
                world().saveBlink = 0;
        }
        int step4 = world().saveMenu.step;
        if (step4 && step4 != 3 && step4 != 1)
            world().saveMenu.timer = 0;
        else
            world().saveMenu.timer++;
        int mode = world().saveMenu.mode;
        if (mode == 2)
        {
            DrawMainMenuIcon(70, 50, 5, 1, 128, alpha);
            return;
        }
        if (mode)
            return;
        DrawMenu2DSprite(world().saveTexture, Rect(70, 50, 58, 39), Rect(272, 216, 58, 40), alpha);
        DrawMenu2DSprite(world().saveTexture, Rect(134, 55, 74, 30), Rect(272, 256, 74, 30), alpha);
    }

    // void InitMenuSave(int, int, void *): the save screen's set-up: its buffer aligned (MenuCalcBufAlignment), its
    // data read in the background (StartReadBG, LoadFileBGMenuData), the card access (CMemoryCardAccess::InitForMC),
    // the pad's repeat and menu mode; from the editor (EditSave) the config's (CSaveData::GetConfigData) read flag
    // (saveMenuConfigRead: the screen's mode 0x1DA8AD0 was 2), the mode 2, the card's function.
    DC_FUNCTION(0x21fb10, "InitMenuSave__FiiP1", void, InitMenuSave, (int mode, int textureId, int a2))
    {
        World &w = world();
        int readBuffer = a2;
        if (!a2)
            readBuffer = w.readBuffer;
        int menuCalcBufAlignment = MenuCalcBufAlignment(readBuffer);
        w.saveMenu.mode = mode;
        w.saveMenu.textureId = textureId;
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
        switch (mode2)
        {
        case 0:
            CGamePad_SetAutoRepeat(GamePad, 40960, 30, 5);
            CGamePad_MenuModeOn(GamePad, 120);
            w.saveMenu.step = 3;
            w.saveMenu.word1C = 1;
            break;
        case 1:
            w.saveMenu.step = 3;
            w.saveMenu.word1C = 2;
            EditSave();
            break;
        case 2:
        case 3:
        {
            CSaveData_GetConfigData(w.saveDataPtr)->config14 = mode2 == 2;
            Pointer<CSaveData> configData = CSaveData_GetConfigData(w.saveDataPtr);
            printf(0x29eb40 /* "SaveData clear flag = %d\n" */, configData->config14);
            w.saveMenuConfigRead = w.saveMenu.mode == 2;
            w.saveMenu.mode = 2;
            CGamePad_SetAutoRepeat(GamePad, 40960, 30, 5);
            CGamePad_MenuModeOn(GamePad, 120);
            w.saveMenu.step = 22;
            w.saveMenu.word1C = 2;
            break;
        }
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
        Pointer<CSaveData> configData = CSaveData_GetConfigData(w.saveDataPtr);
        if (configData->config14)
            w.saveMenuConfigRead = 1;
        Pointer<CSaveData> configData2 = CSaveData_GetConfigData(w.saveDataPtr);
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
        if (AddressOf(g_McAccess, cards[slot]).as<MemoryCardInfo>()->result < 0)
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
        switch (funcNo)
        {
        case 0:
        {
            int step = w.saveMenu.step;
            if (step == 15 || step == 13 || step == 10 || step == 7 || step == 8 || step == 4)
                n = 255;
            [[fallthrough]];
        }
        case 1:
        {
            int step = w.saveMenu.step;
            if (uint32_t(step) >= 26)
                return n;
            jumpTable();
            switch (step)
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
        default:
            return CMemoryCardAccess_GetMsgNo(g_McAccess, 250);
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
    DC_FUNCTION(0x222940, "GetSaveBoardAlphaInfo__FiiRiRii", void, GetSaveBoardAlphaInfo, (int y, int a1, Pointer<int> out, Pointer<int> out2, int alpha))
    {
        if (y < 0)
            *out = 0;
        else if (y >= 0 && y < 129)
            *out = (y * alpha) >> 7;
        else if (y >= 129 && y < 321)
            *out = int64_t(uint64_t(alpha) << 39) >> 39;
        else if (y >= 321 && y < 449)
            *out = ((448 - y) * alpha) >> 7;
        else
            *out = 0;
        int n = y + a1;
        if (n < 0)
        {
            *out2 = 0;
            return;
        }
        if (n >= 0 && n < 129)
        {
            *out2 = (n * alpha) >> 7;
            return;
        }
        if (n >= 129 && n < 321)
        {
            *out2 = int64_t(uint64_t(alpha) << 39) >> 39;
            return;
        }
        if (n >= 321 && n < 449)
        {
            *out2 = ((448 - n) * alpha) >> 7;
            return;
        }
        *out2 = 0;
    }
}
