// The weapon menu's attach mode: the keys that move between its three columns and hand the rest to the screen in front.
// A word it clears each frame left guest RAM for the native world (world.h: weaponMenuAttachClear); this routine is its
// only reader and writer. The menu's own state stays in guest RAM (0x1D9EA72: the screen, 0x1D9EBE8: the column,
// 0x1D9EBE9: the row). The menu's weapon models (EnterWeaponModel, WeaponModelBuildFunc): their build buffer is native
// (world.h: weaponModelBuildBuffer); the effect read buffer after them is too (weaponEffectReadBuf); the menu's texture
// block is native too (menuTexBlock); the icons' texture is native (world.h: weaponIconTexture).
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
        constexpr uint32_t kPad = 0x1cbc540, kDown = 0x12b870, kSe = 0x22cef0;

        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
        bool attachScreen(uint64_t s) { return s == 8 || s == 0xa || s == 9 || s == 0xb; }
    }

    // void WeaponMenuAttachModeKey(): on the attach screens (8 to 11), the column moved right (button 10) or left
    // (5), wrapping over three; on a move, the row kept within the new column's rows (the table at 0x293308) and the
    // menu's cursor sound. Then the screen's own keys (8: the active weapon, 9: the weapon to attach, 10: the
    // attachment, 11: the tags), and when neither the row nor the screen changed, the cursor sound unless button
    // 0x20 is down.
    DC_FUNCTION(0x1ff850, "WeaponMenuAttachModeKey__Fv", void, WeaponMenuAttachModeKey, ())
    {
        Frame<0x40> frame;
        int screen = int16_t(wepMenu().screen);
        if (screen == 8 || screen == 10 || screen == 9 || screen == 11)
        {
            int column = int8_t(wepMenu().column);
            if (CGamePad_Down(kPad, 10))
            {
                wepMenu().column++;
                if (int8_t(wepMenu().column) >= 3)
                    wepMenu().column = 0;
            }
            if (CGamePad_Down(kPad, 5))
            {
                wepMenu().column--;
                if (int8_t(wepMenu().column) < 0)
                    wepMenu().column = 2;
            }
            int column2 = int8_t(wepMenu().column);
            if (column != column2)
            {
                int n = frame + 0x30;
                Float f = asFloat(*Pointer<uint32_t>(0x293310));
                *Pointer<uint64_t>(n) = *Pointer<uint64_t>(0x293308);
                *Pointer<uint32_t>(n + 8) = f.bits;
                int n2 = (column2 << 2) + (frame + 0) + 48;
                if (int(*Pointer<uint32_t>(n2)) < int8_t(wepMenu().row))
                    wepMenu().row = *Pointer<uint8_t>(n2);
                ComMenuSePlay(0);
            }
        }
        int row = int8_t(wepMenu().row);
        int screen2 = int16_t(wepMenu().screen);
        world().weaponMenuAttachClear = 0;
        if (screen2 == 10)
            WeaponMenuAttachKey();
        else if (screen2 == 9)
            WeaponMenuAttachWepKey();
        else if (screen2 == 11)
            WeaponMenuTagKey();
        else if (screen2 == 8)
            WeaponMenuActWepKey();
        if (row == int8_t(wepMenu().row) && screen2 == int16_t(wepMenu().screen))
            return;
        if (CGamePad_Down(kPad, 32))
            return;
        ComMenuSePlay(0);
    }

    // int EnterWeaponModel(int chara, int part, int): the weapon menu's models for a character, only when the test
    // number (GetNowTestNo) is 1: the three background reads (GetReadBGFile 0, 1, 2); the menu's icons ("wepicon" from
    // the first read's 0x293A50 entries, kept native: world.h: weaponIconTexture); per model of the character (the
    // count at 0x292BA8 + 2 * chara, at most), its numbered file names ("w0%d" below 10, "w%d" from 10, "w01" / "w01d"
    // for none: prefixes from 0x293A30's table, .chr, .img, .mds) and its .chr in the menu's model data
    // (GetMenuWeaponModelData) when the first read holds it; the model build buffer (world.h: weaponModelBuildBuffer):
    // past the effect buffer (SetWepEffectMenuReadBuf, the third read) or past the second read; then
    // WeaponModelBuildFunc. 1.
    DC_FUNCTION(0x20d4c0, "EnterWeaponModel__Fiii", int, EnterWeaponModel, (int chara, int part, int a2))
    {
        Frame<0x1a0> frame;
        World &w = world();
        static constexpr int kStepsBuf[] = {0x150, 0x150, 0x110, 0x110, 0x130, 0x130, 0x150, 0x150, 0x110, 0x110,
            0x130, 0x130, 0x150, 0x110, 0x130, 0x150, 0x110, 0x130};
        static constexpr int kStepsNext[] = {1, 2, 3, 4, 5, 15, 7, 8, 9, 10, 11, 15, 13, 14, 15, 16, 17, -1};
        static constexpr int kStepsText[] = {0x29def8, 0, 0x29def8, 0, 0x29def8, 0, 0x29df00, 0, 0x29df00, 0,
            0x29df00, 0, 0x29df08, 0x29df08, 0x29df10, 0x29df18, 0x29df20, 0x29df28};
        Pointer<ReadBGRequest> readBGFile, readBGFile2, readBGFile3;
        int n, n3, n4, n5, i, i2, i3, menuTexBlock, i4, n7;
        int i5, n8, n9, n10, n11, packFile2, n12;
        uint64_t n2, n6;
        Quad quad;
        // is the step after (-1: the names are made).
        readBGFile = Pointer<ReadBGRequest>(GetReadBGFile(0));
        readBGFile2 = Pointer<ReadBGRequest>(GetReadBGFile(1));
        readBGFile3 = Pointer<ReadBGRequest>(GetReadBGFile(2));
        n = frame + 0xa0;
        n2 = *Pointer<uint64_t>(0x293a20);
        *Pointer<Quad>(n) = *Pointer<Quad>(0x293a10);
        *Pointer<uint64_t>(n + 16) = n2;
        n3 = chara << 2;
        n4 = *Pointer<int16_t>((chara << 1) + 0x292ba8);
        n5 = frame + 0xc0;
        n6 = *Pointer<uint64_t>(0x293a40);
        *Pointer<Quad>(n5) = *Pointer<Quad>(0x293a30);
        *Pointer<uint64_t>(n5 + 16) = n6;
        if (GetNowTestNo() != 1)
            return 1;
        i = 0x293a50;
        i2 = frame + 0x170;
        i3 = 2;
        do
        {
            quad = *Pointer<Quad>(i);
            i += 16;
            i3--;
            *Pointer<Quad>(i2) = quad;
            i2 += 16;
        } while (turn(i3 > 0));
        *Pointer<uint32_t>(i2) = *Pointer<uint32_t>(i);
        menuTexBlock = w.menuTexBlock;
        *Pointer<uint32_t>(frame + 0x174) = menuTexBlock;
        *Pointer<uint32_t>(frame + 0x180) = menuTexBlock;
        *Pointer<uint32_t>(frame + 0x17c) = readBGFile2->data;
        CTextureManager_DeleteTextureBlock(0x1c75870, menuTexBlock);
        CTextureManager_CleanUpTextureList(0x1c75870);
        CTextureManager_LoadTextureBlockEX(0x1c75870, -1, frame + 0x170);
        w.weaponIconTexture = CTextureManager_GetTexture2(0x1c75870, 0x29def0 /* "wepicon" */, w.menuTexBlock);
        i4 = 0;
        for (;;)
        {
            n7 = int16_t(n4);
            if (i4 >= n7)
                break;
            loopTurned();
            *Pointer<uint8_t>(i4 + (frame + 0) + 224) = i4;
            i4++;
        }
        InitMenuWeaponModelData();
        for (i5 = 0; turn(i5 < n7); i5++)
        {
            n8 = *Pointer<uint32_t>(n3 + (frame + 0) + 192);
            strcpy(frame + 0x110, n8);
            strcpy(frame + 0x130, n8);
            strcpy(frame + 0x150, n8);
            n9 = *Pointer<int8_t>(i5 + (frame + 0) + 224);
            if (n9 >= 0)
            {
                n10 = 0;
                if (n9 < 10)
                    goto L1;
            }
            n10 = n9 < 10 ? 12 : 6;
        L1:
            do
            {
                n11 = frame + 0 + kStepsBuf[n10];
                if (kStepsText[n10])
                    strcat(n11, kStepsText[n10]);
                else
                    sprintf(n11, n11, n9);
                n10 = kStepsNext[n10];
            } while (n10 >= 0);
            packFile2 = GetPackFile2(readBGFile->data, frame + 0x150, 0);
            if (packFile2)
                Pointer<MenuWeaponModelSlot>(GetMenuWeaponModelData(i5))->model = packFile2;
        }
        if (!readBGFile3)
            n12 = readBGFile2->data + ((int(readBGFile2->size) >> 4) << 4) + 16;
        else
        {
            SetWepEffectMenuReadBuf(readBGFile3->data);
            n12 = readBGFile3->data + 0x2d010;
        }
        w.weaponModelBuildBuffer = n12;
        WeaponModelBuildFunc(chara, part);
        return 1;
    }

    // void WeaponModelBuildFunc(int chara, int block): the weapon menu's models built (its log lines printed):
    // the model references reset; the icons' texture block (0x293A80's entry, this block) reloaded; the weapon
    // buffer (0x1D90410: from the model build buffer, world.h: weaponModelBuildBuffer, 0xEC00 bytes) holds the
    // character's two default models (GetMenuWeaponModelData 0 and 1, BtGetWeaponNamePath2, LoadPackData3 at
    // 0x1D91630 and 0x1D927E0) then, for each of the character's ten weapon slots (menuUserStatus's + 0xAA8 * chara +
    // 0x450C, 248 apart), its model: none (-2, -1) for an empty slot or a kind past 256; the default's kinds (the
    // kind less the default weapon, 0 or 1) shared; an already loaded kind's model (GetMenuWeaponModelInfo, ten)
    // shared; else the kind's pack loaded at the next 0x11B0 step (a missing pack logged and skipped). The effect
    // read buffer after it (weaponEffectReadBuf: the build buffer + 0xEC010, MenuCalcBufAlignment).
    DC_FUNCTION(0x20d930, "WeaponModelBuildFunc__Fii", void, WeaponModelBuildFunc, (int chara, int block))
    {
        Frame<0xf0> frame;
        World &w = world();
        int n, n3, defaultWeaponNo, i, menuWeaponModelData, menuWeaponModelData2, i2, weaponId, n4, n5;
        int i3, kind, menuWeaponModelData3;
        uint64_t n2;
        Pointer<WeaponHave> weaponHave;
        Pointer<MenuWeaponModelRef> menuWeaponModelInfo;
        printf(int(0x29df50), block);
        InitMenuWeaponModelReference();
        n = frame + 0x90;
        n2 = *Pointer<uint64_t>(0x293a90);
        *Pointer<Quad>(n) = *Pointer<Quad>(0x293a80);
        *Pointer<uint64_t>(n + 16) = n2;
        Member(TextureFileEntry, slot, frame + 0x94) = block;
        CTextureManager_DeleteTextureBlock(0x1c75870, block);
        CTextureManager_CleanUpTextureList(0x1c75870);
        CTextureManager_LoadTextureBlockEX(0x1c75870, -1, frame + 0x90);
        printf(int(0x29df70), int(w.weaponModelBuildBuffer));
        menuExCashBuffer().base = w.weaponModelBuildBuffer;
        menuExCashBuffer().size = 60416;
        menuExCashBuffer().used = 0;
        n3 = w.menuUserStatus + chara * 2728 + 17676;
        defaultWeaponNo = GetDefaultWeaponNo(chara);
        i = 2;
        menuWeaponModelData = GetMenuWeaponModelData(0);
        BtGetWeaponNamePath2(frame + 0xb0, frame + 0xd0, chara, 0);
        CCharacter_LoadPackData3(0x1d91630, *Pointer<uint32_t>(menuWeaponModelData), frame + 0xd0, 0x1d90410, block, 0x1d90410, 1, 0);
        menuWeaponModelData2 = GetMenuWeaponModelData(1);
        BtGetWeaponNamePath2(frame + 0xb0, frame + 0xd0, chara, 1);
        CCharacter_LoadPackData3(0x1d927e0, *Pointer<uint32_t>(menuWeaponModelData2), frame + 0xd0, 0x1d90410, block, 0x1d90410, 1, 0);
        for (i2 = 0; turn(i2 < 10); i2++)
        {
            weaponHave = Pointer<WeaponHave>(n3 + i2 * 248);
            if (!weaponHave)
                SetMenuWeaponModelReference(i2, -2, -1);
            else
            {
                weaponId = int16_t(weaponHave->weaponId);
                if (weaponId < 257)
                    SetMenuWeaponModelReference(i2, -2, -1);
                else
                {
                    n4 = weaponId - defaultWeaponNo;
                    if (uint32_t(n4) < 2)
                        SetMenuWeaponModelReference(i2, n4, n4);
                    else
                    {
                        n5 = 0;
                        i3 = 0;
                        for (;;)
                        {
                            if (i3 >= 10)
                                goto L1;
                            loopTurned();
                            menuWeaponModelInfo = Pointer<MenuWeaponModelRef>(GetMenuWeaponModelInfo(i3));
                            kind = menuWeaponModelInfo->kind;
                            if (kind == n4)
                                break;
                            i3++;
                        }
                        n5 = 1;
                        SetMenuWeaponModelReference(i2, menuWeaponModelInfo->model, kind);
                    L1:
                        if (!n5)
                        {
                            menuWeaponModelData3 = GetMenuWeaponModelData(n4);
                            if (!*Pointer<uint32_t>(menuWeaponModelData3))
                                printf(int(0x29df90), n4);
                            else
                            {
                                BtGetWeaponNamePath2(frame + 0xb0, frame + 0xd0, chara, n4);
                                CCharacter_LoadPackData3(i * 4528 + 0x1d91630, *Pointer<uint32_t>(menuWeaponModelData3), frame + 0xd0, 0x1d90410, block, 0x1d90410, 1, 0);
                                SetMenuWeaponModelReference(i2, i, n4);
                                i++;
                            }
                        }
                    }
                }
            }
        }
        w.weaponEffectReadBuf = w.weaponModelBuildBuffer + 0xec010;
        w.weaponEffectReadBuf = MenuCalcBufAlignment(w.weaponEffectReadBuf);
        printf(int(0x29dfb0), int(w.readBuffer));
        printf(int(0x29dfd0), int(w.weaponModelBuildBuffer));
        printf(int(0x29dff0), int(menuExCashBuffer().size));
        printf(int(0x29e010), int(menuExCashBuffer().base + (menuExCashBuffer().used << 4)));
        printf(int(0x29e030), int(w.weaponEffectReadBuf));
    }

    // int WeaponSelectKey(): the weapon menu's keys: the weapon chosen, equipped, repaired, levelled up, its effects
    // read (weaponEffectReadBuf).
    DC_FUNCTION(0x1fdf20, "WeaponSelectKey__Fv", void, WeaponSelectKey, ())
    {
        Frame<0x180> frame;
        World &w = world();
        int character = int8_t(wepMenu().character);
        int screen = int16_t(wepMenu().screen);
        if (uint32_t(screen) < 8)
        {
            jumpTable();
            switch (screen)
            {
            case 0:
            {
                int n = 0;
                if (CGamePad_Down(0x1cbc540, 32768))
                {
                    int weaponSlot = int8_t(wepMenu().weaponSlot);
                    if (weaponSlot > 0)
                        wepMenu().weaponSlot = weaponSlot - 1;
                }
                if (CGamePad_Down(0x1cbc540, 8192))
                {
                    int weaponSlot2 = int8_t(wepMenu().weaponSlot);
                    if (weaponSlot2 < 9)
                        wepMenu().weaponSlot = weaponSlot2 + 1;
                }
                if (CGamePad_Down(0x1cbc540, 32))
                {
                    ComMenuSePlay(2);
                    if (!wepMenu().openMode)
                    {
                        if (!w.menuMode)
                        {
                            MenuTextureReload(w.menuTexBlock);
                            DngActiveWeaponTextureCopy();
                        }
                        w.battleMenuFlag = 18;
                        wepMenu().step = 2;
                        wepMenu().stepFrames = 0;
                    }
                    n = 1;
                }
                else if (CGamePad_Down(0x1cbc540, 64))
                {
                    if (!wepMenu().openMode)
                    {
                        int defaultWeaponNo = GetDefaultWeaponNo(int8_t(wepMenu().character));
                        int weaponSlot3 = int8_t(wepMenu().weaponSlot);
                        if (int16_t(Pointer<CharaWeapons>(w.menuWeapon)->weapons[weaponSlot3].weaponId) < defaultWeaponNo)
                            ComMenuSePlay(2);
                        else
                        {
                            wepMenu().screen = 1;
                            wepMenu().boardCursor = 0;
                            ComMenuSePlay(1);
                        }
                    }
                    n = 1;
                }
                if (!n)
                {
                    if (CGamePad_Down(0x1cbc540, 10))
                    {
                        wepMenu().character++;
                        if (int8_t(wepMenu().character) >= 6)
                            wepMenu().character = 0;
                    }
                    if (CGamePad_Down(0x1cbc540, 5))
                    {
                        wepMenu().character--;
                        if (int8_t(wepMenu().character) < 0)
                            wepMenu().character = 5;
                    }
                }
                break;
            }
            case 1:
            {
                Pointer<WeaponHave> nowSelectWeapon(GetNowSelectWeapon());
                int nowWeaponStatusValue = NowWeaponStatusValue(nowSelectWeapon);
                if (CGamePad_Down(0x1cbc540, 4096))
                {
                    int boardCursor = wepMenu().boardCursor;
                    if (boardCursor > 0 && boardCursor < 5)
                        wepMenu().boardCursor = boardCursor - 1;
                    else
                        wepMenu().boardCursor = WeaponMenuKastumSelectUp(boardCursor, nowWeaponStatusValue);
                }
                if (CGamePad_Down(0x1cbc540, 16384))
                {
                    int boardCursor2 = wepMenu().boardCursor;
                    if (boardCursor2 >= 3)
                        wepMenu().boardCursor = WeaponMenuKastumSelectDown(boardCursor2 + 1, nowWeaponStatusValue);
                    else
                        wepMenu().boardCursor = boardCursor2 + 1;
                }
                if (CGamePad_Down(0x1cbc540, 8192) && !wepMenu().boardCursor)
                {
                    wepMenu().step = 12;
                    wepMenu().yesNoChoice = 1;
                    ComMenuSePlay(0);
                }
                else if (CGamePad_Down(0x1cbc540, 64))
                {
                    int weaponSlot4 = int8_t(wepMenu().weaponSlot);
                    NowWeaponStatusValue(nowSelectWeapon);
                    int boardCursor3 = wepMenu().boardCursor;
                    if (uint32_t(boardCursor3) < 7)
                    {
                        jumpTable();
                        switch (boardCursor3)
                        {
                        case 0:
                        {
                            Pointer<CDngStatusData> menuUserStatus(w.menuUserStatus);
                            int character2 = int8_t(wepMenu().character);
                            if (menuUserStatus->statusErrors[character2] & 32)
                            {
                                ComMenuSePlay(2);
                                wepMenu().step = 11;
                                wepMenu().stepMessage = 3;
                            }
                            else if (menuUserStatus->limitZone == 10)
                            {
                                wepMenu().step = 11;
                                wepMenu().stepMessage = 4;
                                ComMenuSePlay(2);
                            }
                            else if (character2 >= int8_t(menuUserStatus->partySize))
                            {
                                wepMenu().step = 11;
                                wepMenu().stepMessage = 2;
                                ComMenuSePlay(2);
                            }
                            else
                            {
                                *Pointer<uint8_t>(character2 + menuUserStatus.address + 17216) = weaponSlot4;
                                w.weaponSelectWave = 0;
                                wepMenu().step = 5;
                                int chara = int8_t(Pointer<CDngStatusData>(w.menuUserStatus)->chara);
                                if (!w.menuMode && ((chara == 5 && int8_t(wepMenu().character) == 5) || (chara == 3 && int8_t(wepMenu().character) == 3)))
                                {
                                    StartReadBG();
                                    DngWepEffectReadStart();
                                }
                                ComMenuSePlay(23);
                            }
                            break;
                        }
                        case 1:
                        {
                            wepMenu().screen = 10;
                            wepMenu().boardCursor = 0;
                            wepMenu().column = 0;
                            SetOldEffectKind(int8_t(nowSelectWeapon->element));
                            int weaponHoleNum = GetWeaponHoleNum(int16_t(nowSelectWeapon->weaponId));
                            Pointer<CMenuCursor> menuCursor(CSaveData_GetMenuCursor(w.saveDataPtr));
                            int personalRetMax = PersonalRetMax(2);
                            if (!menuCursor->reset)
                            {
                                wepMenu().screen = menuCursor->screen[2];
                                int screen2 = int16_t(wepMenu().screen);
                                if (screen2 < 8 || screen2 >= 12)
                                    wepMenu().screen = 10;
                                wepMenu().boardCursor = int16_t(menuCursor->cursor[2]);
                                int screen3 = int16_t(wepMenu().screen);
                                if (screen3 != 11)
                                {
                                    if (screen3 != 8)
                                    {
                                        if (screen3 != 10)
                                        {
                                            if (screen3 == 9)
                                            {
                                                int n2 = weaponHoleNum - 1;
                                                if (n2 < int(wepMenu().boardCursor))
                                                    wepMenu().boardCursor = n2;
                                            }
                                        }
                                        else
                                        {
                                            wepMenu().boardScroll = int(wepMenu().boardCursor) / 5;
                                            int n3 = personalRetMax / 5 - 4;
                                            if (n3 < int(wepMenu().boardScroll))
                                            {
                                                wepMenu().boardScroll = n3;
                                                while (turn(personalRetMax < int(wepMenu().boardCursor)))
                                                    wepMenu().boardCursor -= 5;
                                                while (turn(int(wepMenu().boardCursor) < 0))
                                                    wepMenu().boardCursor += 5;
                                            }
                                        }
                                    }
                                    else
                                        wepMenu().boardCursor = 0;
                                }
                            }
                            else
                            {
                                wepMenu().boardScroll = int(wepMenu().boardCursor) / 5;
                                int n4 = personalRetMax / 5 - 4;
                                if (n4 < int(wepMenu().boardScroll))
                                {
                                    wepMenu().boardScroll = n4;
                                    while (turn(personalRetMax < int(wepMenu().boardCursor)))
                                        wepMenu().boardCursor -= 5;
                                    while (turn(int(wepMenu().boardCursor) < 0))
                                        wepMenu().boardCursor += 5;
                                }
                            }
                            if (weaponHoleNum <= 0)
                                wepMenu().attachPicked = 0;
                            else
                                wepMenu().attachPicked = 1;
                            if (int(wepMenu().boardCursor) < 0)
                                wepMenu().boardCursor = 0;
                            int boardScroll = wepMenu().boardScroll;
                            wepMenu().boardListY = Float(127 - boardScroll * 40).bits;
                            wepMenu().boardThumbY = (140.0f + 114.0f * Float(int(wepMenu().boardScroll)) / Float(personalRetMax / 5)).bits;
                            ComMenuSePlay(1);
                            break;
                        }
                        case 2:
                        {
                            wepMenu().screen = 2;
                            wepMenu().column = 1;
                            wepMenu().elemChoice = nowSelectWeapon->element;
                            int elemChoice = int8_t(wepMenu().elemChoice);
                            if (elemChoice < 0 || elemChoice >= 5)
                                wepMenu().elemChoice = 0;
                            ComMenuSePlay(1);
                            break;
                        }
                        case 3:
                            if (GetNowItemNum(177, w.menuItems) <= 0)
                                ComMenuSePlay(2);
                            else if (ItemUseFunc(w.menuUserStatus, 177, int8_t(wepMenu().character), 4, nowSelectWeapon) == 2)
                            {
                                DeleteItemAfterUseItem(177, w.menuItems);
                                ComMenuSePlay(24);
                                if (IsDefaultWeapon(int16_t(nowSelectWeapon->weaponId)) >= 0)
                                    SetMenuWeaponModelReference(int8_t(weaponSlot4), 1, 1);
                                CWeaponLevelUp_WepRecover(0x1daa8e0, nowSelectWeapon, int8_t(weaponSlot4) * 4528 + 0x1d91630, w.weaponEffectReadBuf, w.itemMenuTexBlock);
                                wepMenu().step = 10;
                            }
                            else
                                ComMenuSePlay(2);
                            break;
                        case 4:
                        {
                            int weaponId = int16_t(nowSelectWeapon->weaponId);
                            if (weaponId == GetDefaultWeaponNo(int8_t(wepMenu().character)))
                            {
                                wepMenu().step = 11;
                                wepMenu().stepMessage = 7;
                                ComMenuSePlay(2);
                            }
                            else if (weaponId == 268 && !GetMenuHebikiriFlag())
                            {
                                wepMenu().step = 11;
                                wepMenu().stepMessage = 5;
                                ComMenuSePlay(2);
                            }
                            else if (int16_t(nowSelectWeapon->level) >= 99)
                            {
                                wepMenu().step = 11;
                                wepMenu().stepMessage = 8;
                                ComMenuSePlay(2);
                            }
                            else
                            {
                                wepMenu().screen = 3;
                                wepMenu().boardCursor = 1;
                                ComMenuSePlay(1);
                            }
                            break;
                        }
                        case 5:
                        {
                            Pointer<AttachList> attachList(w.menuUserStatus + 34044);
                            int i = 0;
                            for (int i2 = 0; turn(i2 < 40); i2++)
                            {
                                if (int16_t(attachList[i2].itemId) >= 81)
                                    i++;
                            }
                            if (i >= 40)
                            {
                                wepMenu().step = 11;
                                wepMenu().stepMessage = 1;
                                ComMenuSePlay(2);
                            }
                            else
                            {
                                wepMenu().screen = 4;
                                wepMenu().boardCursor = 1;
                                ComMenuSePlay(1);
                            }
                            break;
                        }
                        default:
                            wepMenu().screen = 5;
                            wepMenu().boardCursor = 0;
                            ComMenuSePlay(1);
                            break;
                        }
                    }
                }
                else if (CGamePad_Down(0x1cbc540, 32))
                {
                    wepMenu().screen = 0;
                    ComMenuSePlay(2);
                }
                break;
            }
            case 2:
                wepMenu().column = 1;
                if (CGamePad_Down(0x1cbc540, 15))
                    ComMenuSePlay(2);
                if (CGamePad_Down(0x1cbc540, 4096))
                {
                    int elemChoice2 = int8_t(wepMenu().elemChoice);
                    if (elemChoice2 > 0)
                        wepMenu().elemChoice = elemChoice2 - 1;
                }
                if (CGamePad_Down(0x1cbc540, 16384))
                {
                    int elemChoice3 = int8_t(wepMenu().elemChoice);
                    if (elemChoice3 < 4)
                        wepMenu().elemChoice = elemChoice3 + 1;
                }
                if (CGamePad_Down(0x1cbc540, 64))
                {
                    int nowSelectWeapon2 = GetNowSelectWeapon();
                    WeaponAllValueSet(nowSelectWeapon2, frame + 0x60, 0);
                    if (WeaponMenuCheckEnableSetElem(nowSelectWeapon2, frame + 0x60, int8_t(wepMenu().elemChoice)))
                        ComMenuSePlay(2);
                    else
                        ComMenuSePlay(1);
                }
                else if (CGamePad_Down(0x1cbc540, 32))
                {
                    wepMenu().screen = 1;
                    if (!w.menuMode && int8_t(Pointer<CDngStatusData>(w.menuUserStatus)->chara) == 3 && int8_t(wepMenu().character) == 3)
                    {
                        StartReadBG();
                        DngWepEffectReadStart();
                    }
                    ComMenuSePlay(2);
                }
                break;
            case 3:
                if (CGamePad_Down(0x1cbc540, 20480))
                {
                    if (wepMenu().boardCursor)
                        wepMenu().boardCursor = 0;
                    else
                        wepMenu().boardCursor = 1;
                }
                if (!wepMenu().boardCursor && CGamePad_Down(0x1cbc540, 64))
                {
                    int weaponSlot5 = int8_t(wepMenu().weaponSlot);
                    int n5 = weaponSlot5 * 248;
                    int weaponMaxExp = GetWeaponMaxExp(w.menuWeapon + n5);
                    if (int16_t(Pointer<WeaponHave>(n5 + w.menuWeapon)->abs) < weaponMaxExp)
                        DeleteItemAfterUseItem(178, w.menuItems);
                    CWeaponLevelUp_SetLevelUpValue(0x1daa8e0, w.menuWeapon + n5, weaponSlot5 * 4528 + 0x1d91630, w.weaponEffectReadBuf, w.itemMenuTexBlock);
                    wepMenu().step = 7;
                    wepMenu().screen = 0;
                    wepMenu().boardCursor = 0;
                    ComMenuSePlay(1);
                }
                else if ((wepMenu().boardCursor == 1 && CGamePad_Down(0x1cbc540, 64)) || CGamePad_Down(0x1cbc540, 32))
                {
                    wepMenu().screen = 1;
                    wepMenu().boardCursor = 4;
                    ComMenuSePlay(2);
                }
                break;
            case 4:
                if (CGamePad_Down(0x1cbc540, 20480))
                {
                    if (wepMenu().boardCursor)
                        wepMenu().boardCursor = 0;
                    else
                        wepMenu().boardCursor = 1;
                }
                if ((wepMenu().boardCursor != 1 || !CGamePad_Down(0x1cbc540, 64)) && !CGamePad_Down(0x1cbc540, 32))
                {
                    if (!wepMenu().boardCursor && CGamePad_Down(0x1cbc540, 64))
                    {
                        int weaponSlot6 = int8_t(wepMenu().weaponSlot);
                        CWeaponLevelUp_SetStatusBreak(0x1daa8e0, w.menuWeapon + weaponSlot6 * 248, weaponSlot6 * 4528 + 0x1d91630, menuExCashBuffer().base + (menuExCashBuffer().used << 4), w.itemMenuTexBlock);
                        wepMenu().step = 8;
                        wepMenu().screen = 0;
                        wepMenu().boardCursor = 0;
                        ComMenuSePlay(1);
                    }
                }
                else
                {
                    wepMenu().screen = 1;
                    wepMenu().boardCursor = 5;
                    ComMenuSePlay(2);
                }
                break;
            case 5:
            {
                Pointer<WeaponHave> nowSelectWeapon3(GetNowSelectWeapon());
                EnableBuildUpModel(frame + 0x160, nowSelectWeapon3);
                int weaponStatusBuildUp = WeaponStatusBuildUp(nowSelectWeapon3, frame + 0x17c);
                if (CGamePad_Down(0x1cbc540, 4096))
                    wepMenu().boardCursor--;
                if (CGamePad_Down(0x1cbc540, 16384))
                    wepMenu().boardCursor++;
                if (int(wepMenu().boardCursor) < 0)
                    wepMenu().boardCursor = weaponStatusBuildUp - 1;
                if (weaponStatusBuildUp - 1 < int(wepMenu().boardCursor))
                    wepMenu().boardCursor = 0;
                if (CGamePad_Down(0x1cbc540, 32))
                {
                    wepMenu().boardCursor = 6;
                    wepMenu().screen = 1;
                }
                else if (CGamePad_Down(0x1cbc540, 64))
                {
                    int i3 = 0;
                    for (int i4 = 0; turn(i4 < GetWeaponHoleNum(int16_t(nowSelectWeapon3->weaponId))); i4++)
                    {
                        if (int16_t(Pointer<AttachList>((i4 << 5) + nowSelectWeapon3.address + 40)->itemId) >= 81)
                            i3++;
                    }
                    int n6 = (wepMenu().boardCursor << 2) + (frame + 0);
                    int n7 = int16_t(*Pointer<uint16_t>(n6 + 352));
                    int n8 = int16_t(*Pointer<uint16_t>(n6 + 354));
                    if (n8 == 1 && !i3)
                    {
                        menuWepLevelUp().boardEntry = n7;
                        wepMenu().screen = 6;
                        wepMenu().boardCursor = 1;
                    }
                    else if (!n8)
                    {
                        wepMenu().screen = 7;
                        wepMenu().column = 0;
                    }
                    else
                    {
                        wepMenu().step = 11;
                        wepMenu().stepMessage = 6;
                    }
                }
                break;
            }
            case 6:
                if (CGamePad_Down(0x1cbc540, 20480))
                {
                    if (wepMenu().boardCursor)
                        wepMenu().boardCursor = 0;
                    else
                        wepMenu().boardCursor = 1;
                }
                if ((wepMenu().boardCursor != 1 || !CGamePad_Down(0x1cbc540, 64)) && !CGamePad_Down(0x1cbc540, 32))
                {
                    if (!wepMenu().boardCursor && CGamePad_Down(0x1cbc540, 64))
                    {
                        int weaponSlot7 = int8_t(wepMenu().weaponSlot);
                        CWeaponLevelUp_SetBuildUp(0x1daa8e0, w.menuWeapon + weaponSlot7 * 248, weaponSlot7 * 4528 + 0x1d91630, w.weaponEffectReadBuf, w.itemMenuTexBlock);
                        wepMenu().step = 9;
                        wepMenu().screen = 0;
                        wepMenu().boardCursor = 0;
                        ComMenuSePlay(1);
                    }
                }
                else
                {
                    wepMenu().screen = 1;
                    wepMenu().boardCursor = 6;
                    ComMenuSePlay(2);
                }
                break;
            default:
                if (CGamePad_Down(0x1cbc540, 5))
                {
                    wepMenu().column--;
                    if (int8_t(wepMenu().column) < 0)
                        wepMenu().column = 2;
                    ComMenuSePlay(0);
                }
                if (CGamePad_Down(0x1cbc540, 10))
                {
                    wepMenu().column++;
                    if (int8_t(wepMenu().column) >= 3)
                        wepMenu().column = 0;
                    ComMenuSePlay(0);
                }
                if (CGamePad_Down(0x1cbc540, 32))
                {
                    wepMenu().screen = 5;
                    ComMenuSePlay(2);
                }
                break;
            }
        }
        if (character == int8_t(wepMenu().character))
            return;
        int chara2 = int8_t(Pointer<CDngStatusData>(w.menuUserStatus)->chara);
        if (!w.menuMode && chara2 == character)
            DngWeaponEquipModelBuild(chara2, w.menuWeaponModel, w.menuModelBuffer);
        int character3 = int8_t(wepMenu().character);
        w.menuWeapon = w.menuUserStatus + character3 * 2728 + 17676;
        if (!StartReadWepMDS(w.menuModelBuffer, character3))
        {
            ComMenuSePlay(2);
            return;
        }
        w.menuWeaponModelRead = 0;
        wepMenu().step = 4;
        wepMenu().stepFrames = 0;
        if (abs(character - int8_t(wepMenu().character)) >= 2)
        {
            for (int i5 = 0; turn(i5 < 6); i5++)
            {
                int n9 = i5 * 12;
                int n10 = int8_t(Pointer<SysCharaSlot>(n9 + 0x292b50)->chara) - int8_t(wepMenu().character);
                Member(SysCharaSlot, x, uint32_t(n9 + 0x292b54)) = Float(n10 * 110 + 270).bits;
            }
        }
        int character4 = int8_t(wepMenu().character);
        int menuUserStatus2 = w.menuUserStatus;
        w.menuWeapon = menuUserStatus2 + character4 * 2728 + 17676;
        wepMenu().weaponSlot = Pointer<CDngStatusData>(character4 + menuUserStatus2)->weaponSlots[0];
        int weaponSlot8 = int8_t(wepMenu().weaponSlot);
        if (weaponSlot8 < 0 || weaponSlot8 >= 10)
            wepMenu().weaponSlot = 0;
        int weaponSlot9 = int8_t(wepMenu().weaponSlot);
        w.weaponSelectScroll = Float(232 - weaponSlot9 * 214).bits;
        w.weaponSelectSpeed = (2.0f + 16.0f * Float(0 - weaponSlot9)).bits;
        wepMenu().step = 0;
        wepMenu().stepFrames = 0;
    }

    // void WeaponMenuDraw(): the weapon menu drawn: the list, the weapon's model and status, the blinking marks
    // (weaponMenuBlink).
    DC_FUNCTION(0x200c80, "WeaponMenuDraw__Fv", void, WeaponMenuDraw, ())
    {
        Frame<0x200> frame;
        Float f = 0, x, x2, weaponSelectScroll, weaponSelectSpeed, y, w, h, x3, y2;
        Float lang4And5;
        int n, step, stepFrames, stepFrames2, n2, screen, i, n3, character, n4;
        int n5, charaFaceTexture, n6, chara, n7, n8, n9, weaponMenuBlink, n10, n11;
        int n12, screen2, weaponSlot, fptosi2 = 0, weaponSlot2, n13, step2, stepFrames3, fptosi3, screen3;
        int nowSelectWeapon, fptosi4, weaponSlot3, n14, weaponHoleNum, i2, i3, i4, boardCursor, n15;
        int elemChoice, n16, n17, n18, n19, screen4, screenXY, screenXY2, step3, yesNoChoice;
        int i5, i6, i7, n20, n21, n22, n23, n24, n25, n26;
        int screen5, i8, weaponSlot4, nowWeaponStatusValue, i9, boardPage, boardCursor2, n27, boardScroll, n28;
        int row, column, n29, n30, screen6, n31, step4, n32, n33, lang6;
        int n34, fptosi5;
        Pointer<SysCharaSlot> sysCharaSlot;
        Quad quad, quad2, quad3;
        Pointer<WeaponMenuDrawFrame> weaponMenuDrawFrame, weaponMenuDrawFrame2;
        Pointer<IntRect> intRect;
        Pointer<WeaponHave> nowSelectWeapon2;
        Pointer<AttachList> attachList;
        Pointer<FloatSaves>(frame + 0)->f20 = f.bits;
        BtlMenuTexBlockEnter();
        n = 128;
        step = int16_t(wepMenu().step);
        if (step == 2)
        {
            stepFrames = wepMenu().stepFrames;
            n = 128 - stepFrames * 9;
            if (n < 0)
                n = 0;
        }
        else if (step == 1)
        {
            stepFrames2 = wepMenu().stepFrames;
            n = stepFrames2 * 9;
            if (n >= 129)
                n = 128;
        }
        n2 = 0;
        screen = int16_t(wepMenu().screen);
        if (uint32_t(screen) < 12)
        {
            jumpTable();
            switch (screen)
            {
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
            case 7:
                break;
            default:
                n2 = 1;
                break;
            }
            for (i = 0; turn(i < 6); i++)
            {
                n3 = i * 12;
                sysCharaSlot = Pointer<SysCharaSlot>(n3 + 0x292b50);
                character = int8_t(wepMenu().character);
                n4 = int8_t(sysCharaSlot->chara) - character;
                n5 = n3 + 0x292b54;
                x = asFloat(Member(SysCharaSlot, x, uint32_t(n5)));
                Member(SysCharaSlot, x, uint32_t(n5)) = (x + (Float(n4 * 110 + 270) - x) / 4.0f).bits;
                if (!n2 || i == character)
                {
                    charaFaceTexture = world().charaFaceTexture;
                    n6 = 0;
                    chara = int8_t(sysCharaSlot->chara);
                    n7 = chara * 106;
                    if (chara >= 3)
                    {
                        n6 = 106;
                        n7 = (chara - 3) * 106;
                    }
                    if (i >= int8_t(Pointer<CDngStatusData>(world().menuUserStatus)->partySize))
                    {
                        charaFaceTexture = world().btStatus2Texture;
                        n6 = 140;
                        n7 = 140;
                    }
                    Pointer<IntRect>(frame + 0x1c0)->x = n6;
                    Member(IntRect, y, frame + 0x1c4) = n7;
                    Member(IntRect, w, frame + 0x1c8) = Float(Float::raw(0x6a)).bits;
                    Member(IntRect, h, frame + 0x1cc) = Float(Float::raw(0x6a)).bits;
                    x2 = asFloat(Member(SysCharaSlot, x, uint32_t(n5)));
                    fptosi(x2);
                    Pointer<IntRect>(frame + 0x1b0)->x = fptosi(x2);
                    Member(IntRect, y, frame + 0x1b4) = Float(Float::raw(0xe)).bits;
                    Member(IntRect, w, frame + 0x1b8) = Float(Float::raw(0x64)).bits;
                    Member(IntRect, h, frame + 0x1bc) = Float(Float::raw(0x64)).bits;
                    n8 = n & 255;
                    DrawMenu2DSprite2(charaFaceTexture, frame + 0x1b0, frame + 0x1c0, n8, n8, n8, n);
                }
            }
            FadeTexX(220, 50, 370, 50, 0x29d4e8, 0);
            if (!n2)
            {
                if (!world().weaponMenuBlinkSet)
                {
                    world().weaponMenuBlink = 0;
                    world().weaponMenuBlinkSet = 1;
                }
                n9 = n;
                if (wepMenu().screen)
                    n9 = 0;
                else
                {
                    world().weaponMenuBlink++;
                    if (world().weaponMenuBlink >= 0xf4241)
                        world().weaponMenuBlink = 0;
                }
                weaponMenuBlink = world().weaponMenuBlink;
                if (weaponMenuBlink % 50 < 30)
                {
                    n10 = (weaponMenuBlink % 30 / 10) << 1;
                    Pointer<IntRect>(frame + 0x90)->x = Float(Float::raw(0x60)).bits;
                    Member(IntRect, y, frame + 0x94) = Float(Float::raw(0x68)).bits;
                    n11 = frame + 0x98;
                    Member(IntRect, w, uint32_t(n11)) = Float(Float::raw(0xa)).bits;
                    n12 = frame + 0x9c;
                    Member(IntRect, h, uint32_t(n12)) = Float(Float::raw(0x18)).bits;
                    Pointer<IntRect>(frame + 0x1d0)->x = 258 - n10;
                    Member(IntRect, y, frame + 0x1d4) = Float(Float::raw(0x48)).bits;
                    Member(IntRect, w, frame + 0x1d8) = Member(IntRect, w, uint32_t(n11));
                    Member(IntRect, h, frame + 0x1dc) = Member(IntRect, h, uint32_t(n12));
                    DrawMenu2DSprite(world().btStatus2Texture, frame + 0x1d0, frame + 0x90, n9);
                    Pointer<IntRect>(frame + 0x90)->x += Member(IntRect, w, uint32_t(n11));
                    Pointer<IntRect>(frame + 0x1e0)->x = n10 + 372;
                    Member(IntRect, y, frame + 0x1e4) = Float(Float::raw(0x48)).bits;
                    Member(IntRect, w, frame + 0x1e8) = Member(IntRect, w, uint32_t(n11));
                    Member(IntRect, h, frame + 0x1ec) = Member(IntRect, h, uint32_t(n12));
                    DrawMenu2DSprite(world().btStatus2Texture, frame + 0x1e0, frame + 0x90, n9);
                }
            }
        }
        screen2 = int16_t(wepMenu().screen);
        if (uint32_t(screen2) < 12)
        {
            jumpTable();
            switch (screen2)
            {
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
            case 7:
                weaponSlot = int8_t(wepMenu().weaponSlot);
                fptosi2 = 232 - weaponSlot * 214;
                f = 2.0f + 16.0f * Float(0 - weaponSlot);
                break;
            default:
                weaponSlot2 = int8_t(wepMenu().weaponSlot);
                fptosi2 = fptosi(80.0f - Float(weaponSlot2 * 214));
                f = 2.0f + (-11.0f + 16.0f * Float(0 - weaponSlot2));
                break;
            }
        }
        weaponSelectScroll = asFloat(world().weaponSelectScroll);
        world().weaponSelectScroll = (weaponSelectScroll + (Float(fptosi2) - weaponSelectScroll) / 4.0f).bits;
        weaponSelectSpeed = asFloat(world().weaponSelectSpeed);
        world().weaponSelectSpeed = (weaponSelectSpeed + (f - weaponSelectSpeed) / 4.0f).bits;
        n13 = n;
        step2 = int16_t(wepMenu().step);
        if (step2 != 2 && step2 != 1)
        {
            if (step2 != 4)
            {
                if (step2 == 3)
                    n13 = n - 9;
            }
            else
            {
                stepFrames3 = wepMenu().stepFrames;
                n13 = stepFrames3 * 5;
            }
        }
        else
            n13 = n;
        if (n13 < 0)
            n13 = 0;
        if (n13 >= 129)
            n13 = 128;
        fptosi3 = fptosi(asFloat(world().weaponSelectScroll));
        BtlWeaponDraw(fptosi3, asFloat(world().weaponSelectSpeed), int8_t(wepMenu().character), n13);
        if (!n2)
            RepairAndLevelUpDraw(78, 324, n);
        MenuTextureReload(world().battleMenuReadBlock);
        screen3 = int16_t(wepMenu().screen);
        if (uint32_t(screen3) < 12)
        {
            jumpTable();
            switch (screen3)
            {
            case 0:
                if (int8_t(Pointer<CDngStatusData>(world().menuUserStatus)->partySize) < 2)
                    goto L1;
                DrawBtlMenuLRCursor(230, 18, 150, n);
                goto L1;
            case 1:
                goto L2;
            case 2:
                DrawWeaponTagBoard(394, 100, GetNowSelectWeapon(), 0, 0, 128);
                goto L2;
            case 3:
            case 6:
                DrawDngYesNoDialog(136, 221, 128);
                MenuHelpWinDraw(70, 140, 10.0f, asFloat(*Pointer<uint32_t>(0x2a1af4)), 100);
                commonMenuMes1().fitToText = 0;
                commonMenuMes1().alpha = 128;
                MenuTextureReload(commonMenuMes1().fontTexture);
                DrawMenuClsMes(0x1da0b90, 88, 146);
                goto L1;
            case 4:
                DrawDngYesNoDialog(136, 243, 128);
                commonMenuMes1().anchorMode = -1;
                commonMenuMes1().fitToText = 1;
                commonMenuMes1().alpha = 128;
                DrawMenuClsMes(0x1da0b90, 80, 152);
                goto L1;
            case 5:
                break;
            case 7:
                AllFadeForMenu(64);
                DrawBtlMenuLRCursor(344, 110, 212, n);
                EnableBuildUpModel(frame + 0xa0, GetNowSelectWeapon());
                nowSelectWeapon = GetNowSelectWeapon();
                DrawWeaponTagBoard(364, 120, nowSelectWeapon, 1, int16_t(Pointer<WeaponMenuDrawFrame>(frame + 0)->buildUps[wepMenu().boardCursor * 2]), 128);
                break;
            default:
                MenuTextureReload(world().battleMenuReadBlock);
                DrawPersonalBoard(340, 120, wepMenu().boardKind, n, 0);
                CommonTrushDraw(562, 268, n);
                if (int16_t(Pointer<HaveItem>(world().menuHaveData)->itemId) < 81)
                    goto L1;
                MenuTextureReload(world().menuTexBlock);
                fptosi4 = fptosi(asFloat(world().sysCur.x));
                DrawMenuVibeItem(fptosi4, fptosi(asFloat(world().sysCur.y)), 2, -12, 128);
                goto L1;
            }
            DrawBuildUpWeaponSelect(88, 156, wepMenu().boardCursor);
            goto L1;
        L2:
            if (GetNowSelectWeapon())
                DrawWeaponSelectDialog(112, 112, n13);
        }
    L1:
        weaponSlot3 = int8_t(wepMenu().weaponSlot);
        if (weaponSlot3 < 0)
            wepMenu().weaponSlot = 0;
        if (weaponSlot3 >= 10)
            wepMenu().weaponSlot = 9;
        n14 = weaponSlot3 * 248;
        weaponHoleNum = GetWeaponHoleNum(int16_t(Pointer<WeaponHave>(world().menuWeapon + n14)->weaponId));
        i2 = 0x293370;
        i3 = frame + 0xc0;
        i4 = 3;
        do
        {
            quad = *Pointer<Quad>(i2);
            i2 += 16;
            i4--;
            *Pointer<Quad>(i3) = quad;
            i3 += 16;
        } while (turn(i4 > 0));
        boardCursor = int16_t(uint16_t(wepMenu().boardCursor));
        n15 = int16_t(boardCursor * 26);
        Member(WeaponMenuDrawFrame, screenXY[3], frame + 0xc6) = n15 + 112;
        elemChoice = int8_t(wepMenu().elemChoice);
        Member(WeaponMenuDrawFrame, screenXY[5], frame + 0xca) = elemChoice * 24 + 134;
        n16 = n15 + 220;
        Member(WeaponMenuDrawFrame, screenXY[7], frame + 0xce) = n16;
        Member(WeaponMenuDrawFrame, screenXY[9], frame + 0xd2) = n15 + 242;
        n17 = boardCursor << 3;
        n18 = int16_t(uint16_t(commonMenuMes1().cellH)) + (((((n17 + boardCursor) << 1) + boardCursor) << 1) + 186);
        Member(WeaponMenuDrawFrame, screenXY[11], frame + 0xd6) = n18;
        Member(WeaponMenuDrawFrame, screenXY[13], frame + 0xda) = n16;
        Member(WeaponMenuDrawFrame, screenXY[15], frame + 0xde) = n18;
        n19 = n17 - boardCursor;
        Member(WeaponMenuDrawFrame, screenXY[18], frame + 0xe4) = 144 - weaponHoleNum * 18 + n19 * 6;
        screen4 = int16_t(wepMenu().screen);
        weaponMenuDrawFrame = Pointer<WeaponMenuDrawFrame>((screen4 << 2) + (frame + 0));
        screenXY = int16_t(weaponMenuDrawFrame->screenXY[0]);
        screenXY2 = int16_t(weaponMenuDrawFrame->screenXY[1]);
        step3 = int16_t(wepMenu().step);
        if (step3 == 12)
        {
            screenXY = 180;
            screenXY2 = 158;
        }
        if (step3 == 13)
        {
            screenXY = 369;
            yesNoChoice = int8_t(wepMenu().yesNoChoice);
            screenXY2 = yesNoChoice * 26 + 190;
        }
        i5 = 0x2933a0;
        i6 = frame + 0xf0;
        i7 = 6;
        do
        {
            quad2 = *Pointer<Quad>(i5);
            quad3 = *Pointer<Quad>(i5 + 16);
            i5 += 32;
            i7--;
            *Pointer<Quad>(i6) = quad2;
            *Pointer<Quad>(i6 + 16) = quad3;
            i6 += 32;
        } while (turn(i7 > 0));
        Member(WeaponMenuDrawFrame, cursorRects[1].x, frame + 0x100) = screenXY + 25;
        n20 = screenXY2 - 6;
        Member(WeaponMenuDrawFrame, cursorRects[1].y, frame + 0x104) = n20;
        Member(WeaponMenuDrawFrame, cursorRects[2].x, frame + 0x110) = screenXY + 26;
        Member(WeaponMenuDrawFrame, cursorRects[2].y, frame + 0x114) = n20;
        n21 = screenXY + 24;
        Member(WeaponMenuDrawFrame, cursorRects[3].x, frame + 0x120) = n21;
        Member(WeaponMenuDrawFrame, cursorRects[3].y, frame + 0x124) = n20;
        Member(WeaponMenuDrawFrame, cursorRects[4].x, frame + 0x130) = n21;
        Member(WeaponMenuDrawFrame, cursorRects[4].y, frame + 0x134) = n20;
        Member(WeaponMenuDrawFrame, cursorRects[5].x, frame + 0x140) = n21;
        n22 = screenXY2 - 8;
        Member(WeaponMenuDrawFrame, cursorRects[5].y, frame + 0x144) = n22;
        Member(WeaponMenuDrawFrame, cursorRects[6].x, frame + 0x150) = n21;
        Member(WeaponMenuDrawFrame, cursorRects[6].y, frame + 0x154) = n20;
        Member(WeaponMenuDrawFrame, cursorRects[7].x, frame + 0x160) = n21;
        Member(WeaponMenuDrawFrame, cursorRects[7].y, frame + 0x164) = n22;
        Member(WeaponMenuDrawFrame, cursorRects[8].x, frame + 0x170) = screenXY + 18;
        Member(WeaponMenuDrawFrame, cursorRects[8].y, frame + 0x174) = screenXY2 - 24;
        n23 = screenXY + 12;
        Member(WeaponMenuDrawFrame, cursorRects[9].x, frame + 0x180) = n23;
        Member(WeaponMenuDrawFrame, cursorRects[9].y, frame + 0x184) = n22;
        Member(WeaponMenuDrawFrame, cursorRects[10].x, frame + 0x190) = n23;
        Member(WeaponMenuDrawFrame, cursorRects[10].y, frame + 0x194) = n22;
        intRect = Pointer<IntRect>((screen4 << 4) + (frame + 0) + 240);
        n24 = frame + 0xb0;
        y = asFloat(intRect->y);
        w = asFloat(intRect->w);
        h = asFloat(intRect->h);
        Member(WeaponMenuDrawFrame, cursor.x, uint32_t(n24)) = intRect->x;
        Member(WeaponMenuDrawFrame, cursor.y, uint32_t(n24 + 4)) = y.bits;
        Member(WeaponMenuDrawFrame, cursor.w, uint32_t(n24 + 8)) = w.bits;
        Member(WeaponMenuDrawFrame, cursor.h, uint32_t(n24 + 12)) = h.bits;
        nowSelectWeapon2 = Pointer<WeaponHave>(GetNowSelectWeapon());
        if (nowSelectWeapon2 && int16_t(nowSelectWeapon2->weaponId) < 257)
        {
            n25 = frame + 0x1a0;
            n26 = frame + 0xb0;
            Member(WeaponMenuDrawFrame, cursor.x, uint32_t(n26)) = Member(WeaponMenuDrawFrame, cursorRects[11].x, uint32_t(n25));
            Member(WeaponMenuDrawFrame, cursor.y, uint32_t(n26 + 4)) = Member(WeaponMenuDrawFrame, cursorRects[11].y, uint32_t(n25 + 4));
            Member(WeaponMenuDrawFrame, cursor.w, uint32_t(n26 + 8)) = Member(WeaponMenuDrawFrame, cursorRects[11].w, uint32_t(n25 + 8));
            Member(WeaponMenuDrawFrame, cursor.h, uint32_t(n26 + 12)) = Member(WeaponMenuDrawFrame, cursorRects[11].h, uint32_t(n25 + 12));
        }
        if (int16_t(wepMenu().step) == 12)
        {
            Member(WeaponMenuDrawFrame, cursor.x, frame + 0xb0) = screenXY + 25;
            Member(WeaponMenuDrawFrame, cursor.y, frame + 0xb4) = screenXY2 - 4;
            Member(WeaponMenuDrawFrame, cursor.w, frame + 0xb8) = Float(Float::raw(0x60)).bits;
            Member(WeaponMenuDrawFrame, cursor.h, frame + 0xbc) = Float(Float::raw(0x18)).bits;
        }
        screen5 = int16_t(wepMenu().screen);
        if (screen5 != 11)
        {
            if (screen5 != 10)
            {
                if (screen5 != 9 && screen5 != 5 && screen5 == 1 && int(wepMenu().boardCursor) >= 4)
                {
                    i8 = 0;
                    weaponSlot4 = int8_t(wepMenu().weaponSlot);
                    nowWeaponStatusValue = NowWeaponStatusValue(world().menuWeapon + weaponSlot4 * 248);
                    for (i9 = 4; turn(int(wepMenu().boardCursor) >= i9); i9++)
                    {
                        if (nowWeaponStatusValue & (1 << ((i9 - 3) & 31)))
                            i8 += 26;
                    }
                    screenXY2 = i8 + 190;
                    Member(WeaponMenuDrawFrame, cursor.y, frame + 0xb4) = screenXY2 - 6;
                }
            }
            else
            {
                boardPage = wepMenu().boardPage;
                if (boardPage != 2)
                {
                    if (boardPage == 1)
                    {
                        boardCursor2 = wepMenu().boardCursor;
                        n27 = boardCursor2 % 5;
                        screenXY = n27 * 40 + 340;
                        boardScroll = wepMenu().boardScroll;
                        n28 = (boardCursor2 - boardScroll * 5) / 5;
                        screenXY2 = n28 * 40 + 126;
                    }
                }
                else
                {
                    screenXY = 544;
                    screenXY2 = 272;
                }
                Member(WeaponMenuDrawFrame, cursor.x, frame + 0xb0) = screenXY + 12;
                Member(WeaponMenuDrawFrame, cursor.y, frame + 0xb4) = screenXY2 - 8;
                Member(WeaponMenuDrawFrame, cursor.h, frame + 0xbc) = Float(Float::raw(0x26)).bits;
                Member(WeaponMenuDrawFrame, cursor.w, frame + 0xb8) = Float(Float::raw(0x26)).bits;
            }
        }
        else
        {
            row = int8_t(wepMenu().row);
            column = int8_t(wepMenu().column);
            if (column != 2)
            {
                if (column != 1)
                {
                    if (!column)
                    {
                        if (row < 2)
                        {
                            screenXY = 36;
                            screenXY2 = row * 20 + 276;
                            Member(WeaponMenuDrawFrame, cursor.w, frame + 0xb8) = Float(Float::raw(0xca)).bits;
                        }
                        else
                        {
                            screenXY = 42;
                            screenXY2 = ((row - 2) << 4) + 328;
                            Member(WeaponMenuDrawFrame, cursor.w, frame + 0xb8) = Float(Float::raw(0xc4)).bits;
                        }
                    }
                }
                else
                {
                    screenXY = 42;
                    screenXY2 = row * 24 + 274;
                    Member(WeaponMenuDrawFrame, cursor.w, frame + 0xb8) = Float(Float::raw(0xc4)).bits;
                }
            }
            else
            {
                n29 = row / 5;
                screenXY = n29 * 104 + 40;
                n30 = row % 5;
                screenXY2 = n30 * 24 + 274;
                Member(WeaponMenuDrawFrame, cursor.w, frame + 0xb8) = Float(Float::raw(0x66)).bits;
            }
            Member(WeaponMenuDrawFrame, cursor.x, frame + 0xb0) = screenXY + 28;
            Member(WeaponMenuDrawFrame, cursor.y, frame + 0xb4) = screenXY2 - 6;
            Member(WeaponMenuDrawFrame, cursor.h, frame + 0xbc) = Float(Float::raw(0x18)).bits;
        }
        attachList = Pointer<AttachList>(world().menuUserStatus + 34044);
        screen6 = int16_t(wepMenu().screen);
        if (screen6 <= 0)
            n31 = 64;
        else if (int16_t(Pointer<HaveItem>(world().menuHaveData)->itemId) >= 81)
        {
            screenXY += 18;
            screenXY2 += 14;
            n31 = 128;
        }
        else if ((screen6 != 9 || int16_t(*Pointer<uint16_t>((wepMenu().boardCursor << 5) + (n14 + world().menuWeapon) + 40)) < 81) && (screen6 != 10 || int16_t(attachList[int(wepMenu().boardCursor)].itemId) < 81))
            n31 = 64;
        else
        {
            screenXY += 10;
            screenXY2 += 24;
            n31 = 96;
        }
        x3 = asFloat(world().sysCur.x);
        world().sysCur.x = (x3 + (Float(screenXY) - x3) / 4.0f).bits;
        y2 = asFloat(world().sysCur.y);
        world().sysCur.y = (y2 + (Float(screenXY2) - y2) / 4.0f).bits;
        step4 = int16_t(wepMenu().step);
        if (step4 == 14 || step4 == 11)
        {
            commonMenuMes1().anchorMode = 5;
            MenuTextureReload(commonMenuMes1().fontTexture);
            ClsMes_Step(0x1da0b90);
            ClsMes_DrawMesWin(0x1da0b90);
            return;
        }
        if (step4 == 10 || step4 == 9 || step4 == 8 || step4 == 7 || step4 == 4 || step4 == 2 || step4 == 1)
        {
            commonMenuMes1().anchorMode = -1;
            return;
        }
        n32 = 0;
        if (!screen6)
            n32 = 1;
        if (step4 == 13)
        {
            DrawDngYesNoDialog(400, 190, 128);
            n33 = frame + 0x1f0;
            lang4And5 = asFloat(weaponMenuMesOffsets().lang4And5);
            lang6 = int16_t(weaponMenuMesOffsets().lang6);
            *Pointer<uint64_t>(n33) = *Pointer<uint64_t>(0x293460);
            *Pointer<uint32_t>(n33 + 8) = lang4And5.bits;
            *Pointer<uint16_t>(n33 + 12) = lang6;
            commonMenuMes1().anchorMode = -1;
            weaponMenuDrawFrame2 = Pointer<WeaponMenuDrawFrame>((world().menuLanguage << 1) + (frame + 0));
            commonMenuMes1().x = int8_t(weaponMenuDrawFrame2->mesOffsets[0]) + 400;
            commonMenuMes1().y = int8_t(weaponMenuDrawFrame2->mesOffsets[1]) + 190;
            MenuTextureReload(commonMenuMes1().fontTexture);
            ClsMes_Step(0x1da0b90);
            ClsMes_DrawMesWin(0x1da0b90);
        }
        DrawMenuWaku(Float(int(Member(WeaponMenuDrawFrame, cursor.x, frame + 0xb0))), Float(int(Member(WeaponMenuDrawFrame, cursor.y, frame + 0xb4))), Member(WeaponMenuDrawFrame, cursor.w, frame + 0xb8), Member(WeaponMenuDrawFrame, cursor.h, frame + 0xbc), n32, world().stayTexture, 128);
        n34 = 1;
        if (n31 >= 128)
            n34 = 0;
        fptosi5 = fptosi(asFloat(world().sysCur.x));
        DrawMenuObjectVibe(fptosi5, fptosi(asFloat(world().sysCur.y)), n34, n31);
    }

    // void DrawWepVolumeDisplay(int, int, WEAPON_HAVE *, int): a weapon's values' bars drawn.
    DC_FUNCTION(0x1f92d0, "DrawWepVolumeDisplay__FiiP11WEAPON_HAVEi", void, DrawWepVolumeDisplay, (int a0, int a1, Pointer<WeaponHave> a2, int a3))
    {
        Frame<0x220> frame;
        World &w = world();
        Pointer<WeaponData> weaponData(GetWeaponData(int16_t(a2->weaponId)));
        if (!weaponData)
            return;
        WeaponAllValueSet(a2, frame + 0xb0, 0);
        Pointer<IntRect>(frame + 0x1b0)->x = Float(Float::raw(0x110)).bits;
        int n = frame + 0x1b4;
        Member(IntRect, y, uint32_t(n)) = Float(Float::raw(0xcc)).bits;
        int n2 = frame + 0x1b8;
        Member(IntRect, w, uint32_t(n2)) = Float(Float::raw(0x10)).bits;
        int n3 = frame + 0x1bc;
        Member(IntRect, h, uint32_t(n3)) = Float(Float::raw(0x10)).bits;
        Pointer<IntRect>(frame + 0x1c0)->x = a0;
        int n4 = frame + 0x1c4;
        Member(IntRect, y, uint32_t(n4)) = a1;
        Member(IntRect, w, frame + 0x1c8) = Member(IntRect, w, uint32_t(n2));
        Member(IntRect, h, frame + 0x1cc) = Member(IntRect, h, uint32_t(n3));
        *Pointer<Quad>(frame + 0x1d0) = *Pointer<Quad>(0x293040);
        int element = int8_t(a2->element);
        if (element < 5)
        {
            Pointer<IntRect>(frame + 0x210)->x = Float(Float::raw(0xe0)).bits;
            Member(IntRect, y, frame + 0x214) = element << 4;
            Member(IntRect, w, frame + 0x218) = Float(Float::raw(0x20)).bits;
            Member(IntRect, h, frame + 0x21c) = Float(Float::raw(0x10)).bits;
            Pointer<IntRect>(frame + 0x200)->x = a0;
            Member(IntRect, y, frame + 0x204) = a1 - 16;
            Member(IntRect, w, frame + 0x208) = Float(Float::raw(0x20)).bits;
            Member(IntRect, h, frame + 0x20c) = Float(Float::raw(0x10)).bits;
            DrawMenu2DSprite(w.charaFaceTexture, frame + 0x200, frame + 0x210, a3);
        }
        *Pointer<Quad>(frame + 0x1e0) = *Pointer<Quad>(0x293050);
        Member(DrawWepVolumeDisplayFrame, values[0], frame + 0x1e0) = int16_t(Member(WeaponHave, attack, frame + 0xb4));
        Member(DrawWepVolumeDisplayFrame, values[1], frame + 0x1e4) = int16_t(Member(WeaponHave, endurance, frame + 0xb6));
        Member(DrawWepVolumeDisplayFrame, values[2], frame + 0x1e8) = int16_t(Member(WeaponHave, speed, frame + 0xb8));
        Member(DrawWepVolumeDisplayFrame, values[3], frame + 0x1ec) = int16_t(Member(WeaponHave, magic, frame + 0xba));
        Float nowWeaponRate = GetNowWeaponRate(frame + 0xb0);
        *Pointer<Quad>(frame + 0x1f0) = *Pointer<Quad>(0x293060);
        Member(DrawWepVolumeDisplayFrame, maxima[0], frame + 0x1f0) = int16_t(weaponData->attackMax);
        Member(DrawWepVolumeDisplayFrame, maxima[3], frame + 0x1fc) = int16_t(weaponData->magicMax);
        Member(DrawWepVolumeDisplayFrame, maxima[0], frame + 0x1f0) = fptosi(Float(int(Member(DrawWepVolumeDisplayFrame, maxima[0], frame + 0x1f0))) * nowWeaponRate);
        int n5 = frame + 0x1fc;
        Member(DrawWepVolumeDisplayFrame, maxima[3], uint32_t(n5)) = fptosi(Float(int(Member(DrawWepVolumeDisplayFrame, maxima[3], uint32_t(n5)))) * nowWeaponRate);
        int i = 0;
        for (;;)
        {
            if (i >= 4)
                return;
            loopTurned();
            Pointer<DrawWepVolumeDisplayFrame> drawWepVolumeDisplayFrame((i << 2) + (frame + 0));
            int maxima = drawWepVolumeDisplayFrame->maxima[0];
            int n6 = drawWepVolumeDisplayFrame.address + 480;
            if (maxima < int(Element(DrawWepVolumeDisplayFrame, values, uint32_t(n6))))
                Element(DrawWepVolumeDisplayFrame, values, uint32_t(n6)) = maxima;
            DrawMenu2DSprite(w.wepStatusTexture, frame + 0x1c0, frame + 0x1b0, a3);
            int width = Member(ScreenRect, width, frame + 0x1d8);
            DrawMenuNumber(Element(DrawWepVolumeDisplayFrame, values, uint32_t(n6)), Pointer<IntRect>(frame + 0x1c0)->x + Member(IntRect, w, uint32_t(n2)) + width * 3 - 2, Member(IntRect, y, uint32_t(n4)) + 2, w.wepStatusTexture, frame + 0x1d0, 1, a3);
            i++;
            int h = Member(IntRect, h, uint32_t(n3));
            Member(IntRect, y, uint32_t(n4)) += h;
            Member(IntRect, y, uint32_t(n)) += h;
        }
    }

    // void RepairAndLevelUpDraw(int, int, int): the repair and level-up board drawn.
    DC_FUNCTION(0x2007b0, "RepairAndLevelUpDraw__Fiii", void, RepairAndLevelUpDraw, (int a0, int a1, int a2))
    {
        Frame<0xd0> frame;
        World &w = world();
        MenuHelpWinDraw(a0 - 10, a1, asFloat(*Pointer<uint32_t>(0x2a1af0)), asFloat(*Pointer<uint32_t>(0x2a1acc)), a2);
        int i = a1 + 14;
        MenuTextureReload(w.battleMenuReadBlock);
        *Pointer<uint64_t>(frame + 0xc0) = *Pointer<uint64_t>(0x2a2080);
        for (int i2 = 0; turn(i2 < 2); i2++)
        {
            int n = *Pointer<uint32_t>((i2 << 2) + (frame + 0) + 192);
            int nowItemNum = GetNowItemNum(int16_t(n), w.menuItems);
            int retCTex = RetCTex(int16_t(n), frame + 0xc8, frame + 0xcc);
            int n2 = *Pointer<uint32_t>(frame + 0xcc);
            Pointer<IntRect>(frame + 0x90)->x = *Pointer<uint32_t>(frame + 0xc8);
            Member(IntRect, y, frame + 0x94) = n2;
            Member(IntRect, w, frame + 0x98) = Float(Float::raw(0x20)).bits;
            Member(IntRect, h, frame + 0x9c) = Float(Float::raw(0x20)).bits;
            Pointer<IntRect>(frame + 0x80)->x = a0 + 16;
            Member(IntRect, y, frame + 0x84) = i;
            Member(IntRect, w, frame + 0x88) = Float(Float::raw(0x20)).bits;
            Member(IntRect, h, frame + 0x8c) = Float(Float::raw(0x20)).bits;
            DrawMenu2DSprite(retCTex, frame + 0x80, frame + 0x90, a2);
            Pointer<IntRect>(frame + 0xb0)->x = Float(Float::raw(0x60)).bits;
            Member(IntRect, y, frame + 0xb4) = Float(Float::raw(0x58)).bits;
            Member(IntRect, w, frame + 0xb8) = Float(Float::raw(0x10)).bits;
            Member(IntRect, h, frame + 0xbc) = Float(Float::raw(0x10)).bits;
            Pointer<IntRect>(frame + 0xa0)->x = a0 + 154;
            Member(IntRect, y, frame + 0xa4) = i + 8;
            Member(IntRect, w, frame + 0xa8) = Float(Float::raw(0x10)).bits;
            Member(IntRect, h, frame + 0xac) = Float(Float::raw(0x10)).bits;
            DrawMenu2DSprite(w.btStatus2Texture, frame + 0xa0, frame + 0xb0, a2);
            int i3 = a0 + 192;
            if (nowItemNum / 10 > 0)
                i3 += int(numberSprite().digitW) >> 1;
            DrawMenuNumber(nowItemNum, i3, i + 8, w.stayTexture, 0x292b20, 2, a2);
            i += 34;
        }
        MenuTextureReload(commonMenuMes3().fontTexture);
        int n3 = a0 + 54;
        commonMenuMes3().lines[0].x = n3;
        commonMenuMes3().lines[0].y = a1 + 12;
        int n4 = a0 + 74;
        commonMenuMes3().lines[1].x = n4;
        commonMenuMes3().lines[1].y = a1 + 28;
        commonMenuMes3().lines[2].x = n3;
        commonMenuMes3().lines[2].y = a1 + 46;
        commonMenuMes3().lines[3].x = n4;
        commonMenuMes3().lines[3].y = a1 + 62;
        commonMenuMes3().fitToText = 0;
        if (commonMenuMes3().mesId != 423)
            ClsMes_MakeMesWin(0x1da3b10, 423);
        commonMenuMes3().alpha = a2;
        ClsMes_Step(0x1da3b10);
        ClsMes_DrawMesWin(0x1da3b10);
    }

    // void DrawDngYesNoDialog(int, int, int): the yes / no dialog drawn.
    DC_FUNCTION(0x1f3fe0, "DrawDngYesNoDialog__Fiii", void, DrawDngYesNoDialog, (int a0, int a1, int a2))
    {
        Frame<0x70> frame;
        Pointer<IntRect>(frame + 0x50)->x = a0;
        int n = frame + 0x54;
        Member(IntRect, y, uint32_t(n)) = a1;
        Member(IntRect, w, frame + 0x58) = Float(Float::raw(0x60)).bits;
        Member(IntRect, h, frame + 0x5c) = Float(Float::raw(0x20)).bits;
        Pointer<IntRect>(frame + 0x60)->x = 0;
        int n2 = frame + 0x64;
        Member(IntRect, y, uint32_t(n2)) = 0;
        Member(IntRect, w, frame + 0x68) = Float(Float::raw(0x60)).bits;
        Member(IntRect, h, frame + 0x6c) = Float(Float::raw(0x20)).bits;
        int i = 0;
        for (;;)
        {
            if (i >= 2)
                return;
            loopTurned();
            DrawMenu2DSprite(world().btStatus2Texture, frame + 0x50, frame + 0x60, a2);
            Member(IntRect, y, uint32_t(n)) += 28;
            Member(IntRect, y, uint32_t(n2)) += 32;
            i++;
        }
    }

    // void InitWeaponSelect(int, int): the weapon select set up: the character's weapons, the scroll
    // (weaponSelectScroll, weaponSelectSpeed), the models.
    DC_FUNCTION(0x1fc750, "InitWeaponSelect__Fii", void, InitWeaponSelect, (int a0, int a1))
    {
        World &w = world();
        InitPersonalBoardMode(w.menuUserStatus, 0x1d9ea84, 1, 2);
        wepMenu().openMode = a0;
        wepMenu().screen = 0;
        wepMenu().character = a1;
        if (a0 != 2)
        {
            if (a0 != 1)
            {
                if (!a0)
                {
                    wepMenu().step = 1;
                    w.menuHaveData = 0x1d9eab4;
                }
            }
            else
                wepMenu().step = 0;
        }
        wepMenu().stepFrames = 0;
        StartReadWepMDS(w.menuModelBuffer, a1);
        w.menuWeaponModelRead = 0;
        w.menuWeapon = w.menuUserStatus + a1 * 2728 + 17676;
        for (int i = 0; turn(i < 10); i++)
        {
            int n = i * 248;
            Pointer<WeaponHave> weaponHave(w.menuWeapon + n);
            if (int16_t(weaponHave->weaponId) < 257)
            {
                memset(weaponHave.address, 0, 248);
                Pointer<WeaponHave>(w.menuWeapon + n)->weaponId = 65535;
            }
        }
        wepMenu().weaponSlot = Pointer<CDngStatusData>(a1 + w.menuUserStatus)->weaponSlots[0];
        int weaponSlot = int8_t(wepMenu().weaponSlot);
        if (weaponSlot < 0 || weaponSlot >= 10)
            wepMenu().weaponSlot = 0;
        w.sysCur.x = Float(235.0f).bits;
        w.sysCur.y = Float(165.0f).bits;
        wepMenu().character = a1;
        for (int i2 = 0; turn(i2 < 6); i2++)
        {
            int n2 = i2 * 12;
            int n3 = int8_t(Pointer<SysCharaSlot>(n2 + 0x292b50)->chara) - int8_t(wepMenu().character);
            Member(SysCharaSlot, x, uint32_t(n2 + 0x292b54)) = Float(n3 * 110 + 270).bits;
            Member(SysCharaSlot, y, uint32_t(n2 + 0x292b58)) = Float(14.0f).bits;
        }
        int weaponSlot2 = int8_t(wepMenu().weaponSlot);
        w.weaponSelectScroll = Float(232 - weaponSlot2 * 214).bits;
        w.weaponSelectSpeed = (2.0f + 16.0f * Float(0 - weaponSlot2)).bits;
        w.weaponSelectWave = *Pointer<uint32_t>(0x2a18a0);
        wepMenu().stepMessage = 255;
        menuWepLevelUp().buildModelFlag = 0;
        ClsMes_Preset(0x1da3b10, 1);
        commonMenuMes3().cellW = GetMenuCommonFontW(w.menuLanguage, -1);
        commonMenuMes3().frameStyle = 0;
        atoraNameMes().numberZero = 0;
        atoraNameMes().numberNarrow = 0;
        atoraNameMes().cellW = GetMenuCommonFontW(w.menuLanguage, -1);
        atoraNameMes().frameStyle = 0;
        atoraNameMes().shiftPunct = 1;
        memset(atoraNameMes().glyphBuf, 0, 256);
        for (int i3 = 0; turn(i3 < 10); i3++)
        {
            int n4 = i3 << 2;
            Element(ClsMes, textVars, uint32_t(n4 + 0x1da69b0)) = -1;
            Element(ClsMes, numbers, uint32_t(n4 + 0x1da69d8)) = 0;
        }
        atoraNameMes().maxCols = 16;
        ClsMes_Preset(0x1da52d0, 4);
        atoraNameMes().mesId = -1;
        MenuClsMes_InitData(0x1d903f0);
        *Pointer<uint32_t>(menuMes().windowPtr + 44) = 16;
        *Pointer<uint32_t>(menuMes().windowPtr + 48) = 16;
    }

    // void ExitWeaponMenuSelect(): the weapon select left: its models freed, the menu's weapon kept.
    DC_FUNCTION(0x1fcb20, "ExitWeaponMenuSelect__Fv", void, ExitWeaponMenuSelect, ())
    {
        World &w = world();
        int chara = int8_t(Pointer<CDngStatusData>(w.menuUserStatus)->chara);
        if (!w.menuMode && chara == int8_t(wepMenu().character))
            DngWeaponEquipModelBuild(chara, w.menuWeaponModel, w.menuModelBuffer);
        CTextureManager_DeleteTextureBlock(0x1c75870, w.menuWeaponModel);
        CTextureManager_CleanUpTextureList(0x1c75870);
        BtlMenuTexBlockEnter();
        w.battleMenuFlag = 18;
        commonMenuMes3().cols = 70;
        commonMenuMes3().rows = 10;
        commonMenuMes3().lineCount = 0;
        commonMenuMes3().textWidthPx = 0;
        commonMenuMes3().textHeightPx = 0;
        commonMenuMes3().fade = 0;
        commonMenuMes3().fadeIn = 1;
        commonMenuMes3().textSpeed = commonMenuMes3().textSpeedNormal;
        commonMenuMes3().pageEnd = 0;
        commonMenuMes3().shownChars = 0;
        commonMenuMes3().entriesDone = 0;
        commonMenuMes3().pageStart = 0;
        commonMenuMes3().pageLast = 0;
        ClsMes_InitMesWinTbl(0x1da3b10);
        commonMenuMes3().clutDefault = commonMenuMes3().clutNow;
        commonMenuMes3().waitFrames = 0;
        commonMenuMes3().pageFrames = 0;
        commonMenuMes3().pageAutoFrames = 0;
        commonMenuMes3().mesId = -1;
        commonMenuMes3().alpha = 128;
        for (int i = 0; turn(i < 10); i++)
            Element(ClsMes, textVars, uint32_t((i << 2) + 0x1da51f0)) = -1;
        for (int i2 = 0; turn(i2 < 8); i2++)
            Element(ClsMes, numbers, uint32_t((i2 << 2) + 0x1da5218)) = 0;
        commonMenuMes3().number = 0;
        commonMenuMes3().numberSigned = 0;
        commonMenuMes3().numberZero = 1;
        commonMenuMes3().numberNarrow = 0;
        commonMenuMes3().extraW = -1;
        commonMenuMes3().extraH = -1;
        commonMenuMes3().cursorLine = -1;
        commonMenuMes3().cursorY = 0;
        commonMenuMes3().cursorOnly = 0;
        for (int i3 = 0; turn(i3 < 10); i3++)
        {
            int n = i3 << 3;
            Pointer<MesLinePos>(n + 0x1da5260)->x = -1;
            Member(MesLinePos, y, uint32_t(n + 0x1da5264)) = -1;
        }
        ClsMes_Preset(0x1da3b10, 1);
        commonMenuMes3().cellW = GetMenuCommonFontW(w.menuLanguage, -1);
        commonMenuMes3().cellH = 22;
        commonMenuMes3().numberNarrow = 0;
        atoraNameMes().numberZero = 1;
        atoraNameMes().numberNarrow = 0;
        atoraNameMes().shiftPunct = 0;
        atoraNameMes().cellW = GetMenuCommonFontW(w.menuLanguage, -1);
        commonMenuMes1().numberNarrow = 0;
        ForBackMenu();
        w.battleMenuFlag = 0;
    }

    // void WeaponMenuSelect(): the weapon select's frame: its keys, the scroll, the weapon equipped.
    DC_FUNCTION(0x1fcdf0, "WeaponMenuSelect__Fv", void, WeaponMenuSelect, ())
    {
        Frame<0xf0> frame;
        World &w = world();
        int n, step, toFromSelect, menuWeaponModelRead, step2, menuKind, step3, i, character, weaponSlots;
        int character2, weaponSlot, boardCursor, screen, character3, elemChoice, buildMes, buildUps, weaponMsgNo2, level;
        int n2, weaponSlot2, n3, elemChoice2, n4, column, n5, row, screen2, screenMes;
        int n6, half08, weaponId, step4, i2, n7, n8, buildUps2, buildUps3, itemId;
        int weaponData, boardPage, itemId2, itemId3, n9, step5, n10, mesId, number, n11;
        int screen3, i3, n12, i4, n13, n14, n15, shownWeapons, buildUps4, n16;
        int buildUps5, mesId2, step6;
        Pointer<WeaponHave> weapon, nowSelectWeapon, nowSelectWeapon2, weaponHave, weaponHave2;
        uint64_t screens8To11;
        Pointer<WeaponMenuSelectFrame> weaponMenuSelectFrame, weaponMenuSelectFrame2;
        Pointer<ItemInfo> commonItemInfo;
        Pointer<AttachList> attachList;
        Float steps8And9;
        n = -1;
        step = int16_t(wepMenu().step);
        if (step != 2)
        {
            if (step == 1)
                n = 0;
        }
        else
            n = 1;
        toFromSelect = ToFromSelect(n);
        menuWeaponModelRead = w.menuWeaponModelRead;
        if (menuWeaponModelRead == 1)
        {
            w.menuChara++;
            if (int(w.menuChara) >= 4)
                w.menuWeaponModelRead = 2;
        }
        else if (!menuWeaponModelRead)
        {
            if (!menuWepLevelUp().buildModelFlag)
            {
                if (ReadBGSync())
                    return;
                if (w.menuWeaponModelRead)
                    goto L1;
                w.menuWeaponModelRead = EnterWeaponModel(int8_t(wepMenu().character), w.menuWeaponModel, int8_t(wepMenu().weaponSlot));
                BtlMenuTexBlockEnter();
                w.menuChara = 0;
                wepMenu().stepFrames = 0;
            }
            if (int8_t(menuWepLevelUp().buildModelFlag) == 1)
            {
                WeaponModelBuildFunc(int8_t(wepMenu().character), w.menuWeaponModel);
                w.menuChara = 0;
                menuWepLevelUp().buildModelFlag = 0;
                w.menuWeaponModelRead++;
            }
        }
    L1:
        if (wepMenu().step)
            wepMenu().stepFrames++;
        else
            wepMenu().stepFrames = 0;
        step2 = int16_t(wepMenu().step);
        if (uint32_t(step2) < 15)
        {
            jumpTable();
            switch (step2)
            {
            case 0:
                goto L2;
            case 1:
                if (Float(int(wepMenu().stepFrames)) <= 18.0f || !toFromSelect || !w.menuWeaponModelRead)
                    goto L3;
                w.battleMenuFlag = 2;
                wepMenu().step = 0;
                wepMenu().stepFrames = 0;
                goto L3;
            case 2:
                if (int(wepMenu().stepFrames) < 21 || !toFromSelect)
                    goto L3;
                ExitWeaponMenuSelect();
                goto L3;
            case 3:
            case 6:
                goto L3;
            case 4:
                break;
            case 5:
                if (asFloat(w.weaponSelectWave) >= asFloat(*Pointer<uint32_t>(0x2a18a0)))
                    wepMenu().step = 0;
                break;
            case 7:
            case 8:
            case 9:
            case 10:
                if (menuWepLevelUp().lockFlag || !CGamePad_Down(0x1cbc540, 96))
                    goto L3;
                menuKind = int16_t(menuWepLevelUp().menuKind);
                if (menuKind != 6 && menuKind != 3 && menuKind != 9 && menuKind != 11)
                    goto L3;
                weapon = Pointer<WeaponHave>(menuWepLevelUp().weaponPtr);
                step3 = int16_t(wepMenu().step);
                if (step3 != 10 && step3 != 9)
                {
                    if (step3 != 8)
                    {
                        if (step3 == 7)
                        {
                            CWeaponLevelUp_SetLevelUpWeaponData(0x1daa8e0);
                            weapon->level++;
                            weapon->starTotal += int16_t(menuWepLevelUp().expGain);
                            for (i = 0; turn(i < 6); i++)
                                memset(weapon.address + (i << 5) + 40, 0, 32);
                        }
                    }
                    else
                    {
                        character = int8_t(wepMenu().character);
                        weaponSlots = int8_t(Pointer<CDngStatusData>(character + w.menuUserStatus)->weaponSlots[0]);
                        if (int8_t(wepMenu().weaponSlot) == weaponSlots || int16_t(Pointer<CharaWeapons>(w.menuWeapon)->weapons[weaponSlots].weaponId) < 257)
                            EquipDefaultWeapon(character);
                        menuWepLevelUp().hideMessage = 0;
                    }
                }
                if (int16_t(wepMenu().step) != 10)
                    CWeaponLevelUp_SetSnd(0x1daa8e0, int16_t(menuWepLevelUp().soundA), int16_t(menuWepLevelUp().soundB), 7);
                CWeaponLevelUp_Initialize(0x1daa8e0);
                wepMenu().step = 0;
                goto L3;
            case 11:
                if (!CGamePad_Down(0x1cbc540, 96))
                    goto L3;
                wepMenu().step = 0;
                wepMenu().stepMessage = 255;
                goto L3;
            case 12:
                if (CGamePad_Down(0x1cbc540, 64))
                {
                    nowSelectWeapon = Pointer<WeaponHave>(GetNowSelectWeapon());
                    if (IsDefaultWeapon(int16_t(nowSelectWeapon->weaponId)) >= 0)
                    {
                        ComMenuSePlay(2);
                        wepMenu().step = 14;
                    }
                    else if (int16_t(nowSelectWeapon->weaponId) == 268 && !GetMenuHebikiriFlag())
                    {
                        wepMenu().step = 14;
                        ComMenuSePlay(2);
                    }
                    else
                    {
                        wepMenu().step = 13;
                        ComMenuSePlay(1);
                    }
                }
                else if (CGamePad_Down(0x1cbc540, 32800))
                {
                    wepMenu().step = 0;
                    ComMenuSePlay(0);
                }
                if (wepMenu().step)
                    goto L3;
                wepMenu().boardCursor = 0;
                goto L3;
            case 13:
                if (CGamePad_Down(0x1cbc540, 20480))
                {
                    if (wepMenu().yesNoChoice)
                        wepMenu().yesNoChoice = 0;
                    else
                        wepMenu().yesNoChoice = 1;
                    ComMenuSePlay(0);
                }
                if (CGamePad_Down(0x1cbc540, 64))
                {
                    if (!wepMenu().yesNoChoice)
                    {
                        nowSelectWeapon2 = Pointer<WeaponHave>(GetNowSelectWeapon());
                        if (IsDefaultWeapon(int16_t(nowSelectWeapon2->weaponId)) >= 0)
                            ComMenuSePlay(2);
                        else
                        {
                            InitHaveWep(nowSelectWeapon2);
                            ComMenuSePlay(1);
                            wepMenu().step = 0;
                            character2 = int8_t(wepMenu().character);
                            if (int8_t(wepMenu().weaponSlot) == int8_t(Pointer<CDngStatusData>(character2 + w.menuUserStatus)->weaponSlots[0]))
                                EquipDefaultWeapon(character2);
                            ComMenuSePlay(1);
                        }
                    }
                    else
                    {
                        wepMenu().step = 0;
                        ComMenuSePlay(2);
                    }
                }
                else if (CGamePad_Down(0x1cbc540, 32800))
                {
                    wepMenu().step = 0;
                    ComMenuSePlay(0);
                }
                if (wepMenu().step)
                    goto L3;
                wepMenu().boardCursor = 0;
                wepMenu().screen = 0;
                goto L3;
            default:
                if (!CGamePad_Down(0x1cbc540, 96))
                    goto L3;
                wepMenu().step = 0;
                goto L3;
            }
            if (int(wepMenu().stepFrames) >= 26)
                wepMenu().step = 0;
        L2:
            weaponSlot = int8_t(wepMenu().weaponSlot);
            boardCursor = wepMenu().boardCursor;
            screen = int16_t(wepMenu().screen);
            character3 = int8_t(wepMenu().character);
            elemChoice = int8_t(wepMenu().elemChoice);
            if (uint32_t(screen) < 12)
            {
                jumpTable();
                switch (screen)
                {
                case 0:
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                case 6:
                case 7:
                    if (GetMenuCharaEffectReadFlag())
                    {
                        if (!ReadBGSync())
                            SetMenuCharaEffectReadFlag(0);
                    }
                    else
                        WeaponSelectKey();
                    break;
                default:
                    WeaponMenuAttachModeKey();
                    break;
                }
            }
            if (weaponSlot != int8_t(wepMenu().weaponSlot) || (screen == int16_t(wepMenu().screen) && boardCursor != wepMenu().boardCursor) || character3 != int8_t(wepMenu().character) || elemChoice != int8_t(wepMenu().elemChoice))
                ComMenuSePlay(0);
        }
    L3:
        buildMes = 0;
        buildUps = -1;
        weaponMsgNo2 = -499;
        level = 0;
        n2 = w.menuUserStatus + 34044;
        weaponSlot2 = int8_t(wepMenu().weaponSlot);
        weaponHave = Pointer<WeaponHave>(w.menuWeapon + weaponSlot2 * 248);
        if (weaponHave)
            weaponMsgNo2 = GetWeaponMsgNo2(int16_t(weaponHave->weaponId));
        n3 = frame + 0xa0;
        screens8To11 = weaponMenuScreenMes().screens8To11;
        *Pointer<Quad>(n3) = *Pointer<Quad>(0x2932c0);
        *Pointer<uint64_t>(n3 + 16) = screens8To11;
        Member(WeaponMenuSelectFrame, screenMes[1], frame + 0xa2) = int16_t(uint16_t(wepMenu().boardCursor)) + 104;
        elemChoice2 = int8_t(wepMenu().elemChoice);
        Member(WeaponMenuSelectFrame, screenMes[2], frame + 0xa4) = elemChoice2 + 130;
        n4 = weaponMsgNo2 + 500;
        Member(WeaponMenuSelectFrame, screenMes[3], frame + 0xa6) = n4;
        Member(WeaponMenuSelectFrame, screenMes[4], frame + 0xa8) = n4;
        Member(WeaponMenuSelectFrame, screenMes[5], frame + 0xaa) = n4;
        Member(WeaponMenuSelectFrame, screenMes[6], frame + 0xac) = n4;
        column = int8_t(wepMenu().column);
        n5 = column + 2;
        row = int8_t(wepMenu().row);
        Member(WeaponMenuSelectFrame, screenMes[11], frame + 0xb6) = row + (n5 * 10 + 100);
        screen2 = int16_t(wepMenu().screen);
        weaponMenuSelectFrame = Pointer<WeaponMenuSelectFrame>((screen2 << 1) + (frame + 0));
        screenMes = int16_t(weaponMenuSelectFrame->screenMes[0]);
        if (screen2 >= 3 && screen2 < 8)
        {
            n6 = frame + 0xd8;
            half08 = int16_t(weaponMenuSelectTable().half08);
            *Pointer<uint64_t>(n6) = *Pointer<uint64_t>(0x2932d8);
            Member(WeaponMenuSelectFrame, buildMes[4], uint32_t(n6 + 8)) = half08;
            buildMes = int16_t(Element(WeaponMenuSelectFrame, buildMes, uint32_t(weaponMenuSelectFrame.address + 210)));
            if (int16_t(menuWepLevelUp().mode) != -1)
                buildMes = commonMenuMes1().mesId;
        }
        if (uint32_t(screen2) < 12)
        {
            jumpTable();
            switch (screen2)
            {
            case 0:
                weaponId = int16_t(weaponHave->weaponId);
                if (weaponId >= 257)
                {
                    screenMes = GetWeaponMsgNo2(weaponId) + 500;
                    level = int16_t(weaponHave->level);
                }
                break;
            case 1:
                step4 = int16_t(wepMenu().step);
                if (step4 == 14 || step4 == 13 || step4 == 12)
                    screenMes = 164;
                break;
            case 2:
                if (int8_t(weaponHave->element) == int8_t(elemChoice2))
                    screenMes += 21;
                break;
            case 3:
            case 4:
            case 6:
            case 8:
                break;
            case 5:
            case 7:
                EnableBuildUpModel(frame + 0x90, weaponHave);
                i2 = 0;
                do
                {
                    n7 = i2 << 2;
                    n8 = n7 + (frame + 0) + 144;
                    buildUps2 = int16_t(Element(WeaponMenuSelectFrame, buildUps, uint32_t(n8)));
                    if (buildUps2 == -1)
                        break;
                    loopTurned();
                    commonItemInfo = Pointer<ItemInfo>(GetCommonItemInfo(buildUps2));
                    if (commonItemInfo)
                    {
                        Element(WeaponMenuSelectFrame, buildUps, uint32_t(n8)) = commonItemInfo->message;
                        if (!Pointer<WeaponMenuSelectFrame>(n7 + (frame + 0))->buildUps[1])
                            Element(WeaponMenuSelectFrame, buildUps, uint32_t(n8)) = 2;
                    }
                    i2++;
                } while (i2 < 5);
                if (int16_t(wepMenu().screen) == 5)
                {
                    weaponMenuSelectFrame2 = Pointer<WeaponMenuSelectFrame>((wepMenu().boardCursor << 2) + (frame + 0));
                    buildUps3 = int16_t(weaponMenuSelectFrame2->buildUps[1]);
                    if (buildUps3)
                    {
                        screenMes = 174;
                        buildUps = int16_t(weaponMenuSelectFrame2->buildUps[0]);
                    }
                    if (!int16_t(buildUps3))
                        screenMes = 173;
                }
                break;
            case 9:
                weaponHave2 = Pointer<WeaponHave>((wepMenu().boardCursor << 5) + weaponHave.address);
                itemId = int16_t(weaponHave2->attach[0].itemId);
                if (itemId >= 81)
                {
                    screenMes = itemId + 500;
                    level = GetAttachVolumeForMsg(weaponHave2.address + 40);
                    if (itemId == 90)
                        buildUps = GetWeaponMsgNo2(int16_t(weaponHave->attach[int(wepMenu().boardCursor)].weaponId));
                }
                else
                {
                    weaponData = GetWeaponData(int16_t(weaponHave->weaponId));
                    if (int8_t(*Pointer<uint8_t>(wepMenu().boardCursor + weaponData + 11)) == 2)
                        screenMes = 112;
                    else
                        screenMes = 113;
                }
                break;
            case 10:
                boardPage = wepMenu().boardPage;
                if (boardPage == 2)
                    screenMes = 190;
                else if (boardPage == 1)
                {
                    itemId2 = int16_t(Pointer<HaveItem>(w.menuHaveData)->itemId);
                    if (itemId2 >= 81)
                    {
                        screenMes = itemId2 + 500;
                        level = GetAttachVolumeForMsg(0x1d9ebc0);
                        if (int16_t(Pointer<HaveItem>(w.menuHaveData)->itemId) == 90)
                            buildUps = GetWeaponMsgNo2(int16_t(wepMenu().attachMsgItem));
                    }
                    else
                    {
                        attachList = Pointer<AttachList>(n2 + (wepMenu().boardCursor << 5));
                        itemId3 = int16_t(attachList->itemId);
                        if (itemId3 >= 81)
                        {
                            screenMes = itemId3 + 500;
                            level = GetAttachVolumeForMsg(attachList);
                            n9 = n2 + (wepMenu().boardCursor << 5);
                            if (int16_t(*Pointer<uint16_t>(n9)) == 90)
                                buildUps = GetWeaponMsgNo2(int16_t(*Pointer<uint16_t>(n9 + 2)));
                        }
                    }
                }
                break;
            default:
                if (int8_t(column) == 1 && int8_t(weaponHave->element) == int8_t(row))
                    screenMes += 21;
                break;
            }
        }
        step5 = int16_t(wepMenu().step);
        if (step5 == 11)
        {
            n10 = frame + 0xc0;
            steps8And9 = asFloat(weaponMenuStepMes().steps8And9);
            *Pointer<Quad>(n10) = *Pointer<Quad>(0x2932f0);
            *Pointer<uint32_t>(n10 + 16) = steps8And9.bits;
            buildMes = int16_t(Pointer<WeaponMenuSelectFrame>(frame + 0)->stepMes[int8_t(wepMenu().stepMessage)]);
        }
        if (step5 == 13)
            buildMes = 165;
        if (step5 == 14)
        {
            buildMes = 166;
            if (int16_t(weaponHave->weaponId) == 268 && !GetMenuHebikiriFlag())
                buildMes = 167;
        }
        mesId = commonMenuMes2().mesId;
        if (mesId == screenMes)
        {
            number = commonMenuMes2().number;
            if (number == level && (mesId != 590 || (commonMenuMes2().textVars[0] == buildUps + 100 && number == level)))
                goto L4;
        }
        commonMenuMes2().numberSigned = 1;
        commonMenuMes2().numberZero = 0;
        if (buildUps > 0)
            commonMenuMes2().textVars[0] = buildUps + 100;
        commonMenuMes2().number = level;
        commonMenuMes2().mesId = -1;
        ClsMes_MakeMesWin(0x1da2350, screenMes);
    L4:
        n11 = 0;
        screen3 = int16_t(wepMenu().screen);
        if (screen3 != 5 && screen3 != 7)
        {
            if (int16_t(menuWepLevelUp().mode) == -1)
            {
                for (i3 = 0; turn(i3 < 4); i3++)
                {
                    Element(ClsMes, textVars, uint32_t((i3 << 2) + 0x1da2270)) = -1;
                    if (i3 >= 0 && i3 < 10)
                    {
                        n12 = i3 << 3;
                        Pointer<MesLinePos>(n12 + 0x1da22e0)->x = -1;
                        Member(MesLinePos, y, uint32_t(n12 + 0x1da22e4)) = -1;
                    }
                }
            }
        }
        else
        {
            for (i4 = 0; turn(i4 < 3); i4++)
            {
                n13 = i4 << 2;
                n14 = n13 + 0x1da2270;
                n15 = (i4 << 1) + (frame + 0) + 232;
                Element(WeaponMenuSelectFrame, shownWeapons, uint32_t(n15)) = Element(ClsMes, textVars, uint32_t(n14));
                shownWeapons = int16_t(Element(WeaponMenuSelectFrame, shownWeapons, uint32_t(n15)));
                buildUps4 = int16_t(Pointer<WeaponMenuSelectFrame>(n13 + (frame + 0))->buildUps[0]);
                n16 = buildUps4 + 100;
                if (shownWeapons != n16 && shownWeapons >= 101)
                    n11 = 1;
                buildUps5 = int16_t(Pointer<WeaponMenuSelectFrame>(n13 + (frame + 0))->buildUps[1]);
                if (buildUps5 == 1)
                    Element(ClsMes, textVars, uint32_t(n14)) = n16;
                else if (!buildUps5)
                    Element(ClsMes, textVars, uint32_t(n14)) = 2;
                if (buildUps4 <= 0)
                    Element(ClsMes, textVars, uint32_t(n14)) = -1;
            }
        }
        mesId2 = commonMenuMes1().mesId;
        if ((mesId2 == buildMes || int16_t(menuWepLevelUp().mode) != -1) && ((screen3 != 5 && screen3 != 7) || !n11) && (mesId2 == buildMes || int16_t(wepMenu().step) != 11) && (mesId2 == buildMes || int16_t(wepMenu().step) != 13))
        {
            if (mesId2 == buildMes)
                return;
            if (int16_t(wepMenu().step) != 14)
                return;
        }
        step6 = int16_t(wepMenu().step);
        if (step6 == 14 || step6 == 13 || step6 == 11)
            commonMenuMes1().fitToText = 1;
        commonMenuMes1().mesId = -1;
        ClsMes_MakeMesWin(0x1da0b90, buildMes);
    }

    // int NowWeaponStatusValue(WEAPON_HAVE *): a weapon's status value now.
    DC_FUNCTION(0x1fbeb0, "NowWeaponStatusValue__FP11WEAPON_HAVE", int, NowWeaponStatusValue, (Pointer<WeaponHave> a0))
    {
        Frame<0x50> frame;
        if (!a0)
            return 0;
        int n = 0;
        if (int16_t(a0->abs) >= GetWeaponMaxExp(a0) || GetNowItemNum(178, world().menuItems) > 0)
            n = 2;
        if (WeaponStatusBreakEnable(a0))
            n = n | 4;
        int n2 = n | 8;
        Member(NowWeaponStatusValueFrame, buildUpCount, frame + 0x4c) = 0;
        if (WeaponStatusBuildUp(a0, frame + 0x4c) > 0 && !GetNowWeaponAttachNum(a0) && int(Member(NowWeaponStatusValueFrame, buildUpCount, frame + 0x4c)) > 0)
            n2 = n2 | 16;
        if (IsNotBuildUpWeapon(int16_t(a0->weaponId)))
        {
            if (n2 & 8)
                n2 = n2 & -9;
            if (n2 & 16)
                n2 = n2 & -17;
        }
        return n2;
    }

    // void WepAttachHaveCancel(): the attachment held given back.
    DC_FUNCTION(0x1ff6b0, "WepAttachHaveCancel__Fv", void, WepAttachHaveCancel, ())
    {
        World &w = world();
        Pointer<HaveItem> menuHaveData(w.menuHaveData);
        int itemId = int16_t(menuHaveData->itemId);
        if (itemId < 81)
        {
            Pointer<CMenuCursor> menuCursor(CSaveData_GetMenuCursor(w.saveDataPtr));
            if (!menuCursor->reset)
            {
                menuCursor->screen[2] = wepMenu().screen;
                menuCursor->cursor[2] = wepMenu().boardCursor;
            }
            wepMenu().screen = 1;
            wepMenu().boardCursor = 1;
            wepMenu().attachPicked = 0;
            GetNowSelectWeapon();
            if (w.menuMode)
                return;
            if (int8_t(Pointer<CDngStatusData>(w.menuUserStatus)->chara) != 3)
                return;
            if (int8_t(wepMenu().character) != 3)
                return;
            StartReadBG();
            DngWepEffectReadStart();
            return;
        }
        int kind = menuHaveData->kind;
        int n = 0;
        if (kind != 9)
        {
            if (kind == 10)
                n = w.menuUserStatus + 34044 + (menuHaveData->fromSlot << 5);
        }
        else
        {
            int weaponSlot = int8_t(wepMenu().weaponSlot);
            n = w.menuWeapon + weaponSlot * 248 + (menuHaveData->fromSlot << 5) + 40;
        }
        if (n)
        {
            int n2 = int16_t(*Pointer<uint16_t>(n));
            MenuDataSwap5(n, 0x1d9ebc0);
            Pointer<HaveItem>(w.menuHaveData)->itemId = n2;
            *Pointer<uint16_t>(n) = itemId;
        }
        Pointer<HaveItem> menuHaveData2(w.menuHaveData);
        if (int16_t(menuHaveData2->itemId) >= 81)
            return;
        InitHaveData(menuHaveData2);
    }

    // void WeaponNameDraw(int, int, int): the weapon's name drawn.
    DC_FUNCTION(0x1f96d0, "WeaponNameDraw__Fiii", void, WeaponNameDraw, (int a0, int a1, int a2))
    {
        Frame<0xe0> frame;
        World &w = world();
        int i, i2, n, fptosi2, i3, level, step, n2, weaponMsgNo, mesWidth_system;
        int n3, weaponNamePutX, n4, i4, n5, i5, n6, vif1Packet, vif1Packet2, n7;
        Pointer<WeaponNameDrawFrame> weaponNameDrawFrame, weaponNameDrawFrame2;
        Pointer<CTexture> texture2;
        Pointer<GsTexaReg> gsTexaReg;
        MenuTextureReload(atoraNameMes().fontTexture);
        i = int8_t(wepMenu().weaponSlot) - 1;
        for (i2 = 0; turn(i2 < 4); i2++)
        {
            n = i2 << 2;
            weaponNameDrawFrame = Pointer<WeaponNameDrawFrame>(n + (frame + 0));
            weaponNameDrawFrame->textVars[0] = Element(ClsMes, textVars, uint32_t(n + 0x1da69b0));
            weaponNameDrawFrame->numbers[0] = Element(ClsMes, numbers, uint32_t(n + 0x1da69d8));
        }
        fptosi2 = fptosi(22.0f + asFloat(w.weaponSelectScroll) + Float(i * 214));
        atoraNameMes().numberSigned = 1;
        for (i3 = 0; turn(i3 < 3); i3++)
        {
            level = 0;
            if (fptosi2 >= -140 && fptosi2 < 631 && (a1 != 1 || i == int8_t(wepMenu().weaponSlot)) && i >= 0 && i < 10)
            {
                step = int16_t(wepMenu().step);
                if (((step != 8 && step != 9) || i != int8_t(wepMenu().weaponSlot)) && (int16_t(wepMenu().screen) <= 0 || i == int8_t(wepMenu().weaponSlot)) && (step == 10 || step < 8 || step >= 11) && (step != 7 || i == int8_t(wepMenu().weaponSlot)))
                {
                    n2 = i * 248;
                    weaponMsgNo = GetWeaponMsgNo(w.menuWeapon + n2);
                    if (weaponMsgNo < 0 || i < 0)
                        weaponMsgNo = 999;
                    if (weaponMsgNo < 101)
                        goto L1;
                    ClsMes_GetMesWidth_system(0x1da52d0, weaponMsgNo);
                    level = int16_t(Pointer<WeaponHave>(n2 + w.menuWeapon)->level);
                    goto L1;
                }
            }
            weaponMsgNo = 999;
        L1:
            mesWidth_system = ClsMes_GetMesWidth_system(0x1da52d0, weaponMsgNo);
            n3 = i3 << 2;
            Element(ClsMes, textVars, uint32_t(n3 + 0x1da69b0)) = weaponMsgNo;
            Element(ClsMes, numbers, uint32_t(n3 + 0x1da69d8)) = level;
            weaponNamePutX = GetWeaponNamePutX(fptosi2 + 66, mesWidth_system);
            if (level > 0)
            {
                weaponNamePutX -= 8;
                if (level / 10 > 0)
                    weaponNamePutX -= 8;
            }
            if (i3 >= 0 && i3 < 10)
            {
                n4 = i3 << 3;
                Pointer<MesLinePos>(n4 + 0x1da6a20)->x = weaponNamePutX;
                Member(MesLinePos, y, uint32_t(n4 + 0x1da6a24)) = a0;
            }
            fptosi2 += 214;
            i++;
        }
        for (i4 = 0; turn(i4 < 4); i4++)
        {
            n5 = (i4 << 3) + 0x1da6a24;
            if (int(Member(MesLinePos, y, uint32_t(n5))) >= 181)
            {
                Member(MesLinePos, y, uint32_t(n5)) = a0;
                Element(ClsMes, textVars, uint32_t((i4 << 2) + 0x1da69b0)) = 999;
            }
        }
        i5 = 0;
        for (;;)
        {
            if (i5 >= 4)
                goto L2;
            loopTurned();
            n6 = i5 << 2;
            weaponNameDrawFrame2 = Pointer<WeaponNameDrawFrame>(n6 + (frame + 0));
            if (Element(ClsMes, textVars, uint32_t(n6 + 0x1da69b0)) ^ weaponNameDrawFrame2->textVars[0] || Element(ClsMes, numbers, uint32_t(n6 + 0x1da69d8)) != weaponNameDrawFrame2->numbers[0])
                break;
            i5++;
        }
        atoraNameMes().mesId = -1;
        ClsMes_MakeMesWin(0x1da52d0, 150);
    L2:
        atoraNameMes().alpha = a2;
        ClsMes_Step(0x1da52d0);
        ClsMes_DrawMesWin(0x1da52d0);
        if (wepMenu().screen)
            return;
        if (wepMenu().step)
            return;
        texture2 = Pointer<CTexture>(CTextureManager_GetTexture2(0x1c75870, 0x29d4e8, -1));
        if (!texture2)
            return;
        vif1Packet = GetVif1Packet();
        CTextureManager_ReloadTexture(0x1c75870, vif1Packet, int16_t(texture2->group));
        *Pointer<uint8_t>(texture2.address + 44) &= -5;
        gsTexaReg = Pointer<GsTexaReg>(frame + 0xd8);
        gsTexaReg->value = *Pointer<uint64_t>(0x2a23f0);
        *Pointer<uint8_t>(frame + 0xd9) = (*Pointer<uint8_t>(frame + 0xd9) & -129) | 128;
        *Pointer<uint8_t>(frame + 0xd8) = 128;
        MGSetGsTEXA(gsTexaReg);
        Pointer<IntRect>(frame + 0xc0)->x = 0;
        Member(IntRect, y, frame + 0xc4) = Float(Float::raw(0x14a)).bits;
        Member(IntRect, w, frame + 0xc8) = Float(Float::raw(0x104)).bits;
        Member(IntRect, h, frame + 0xcc) = Float(Float::raw(0x76)).bits;
        vif1Packet2 = GetVif1Packet();
        n7 = frame + 0xc0;
        set2DSprite6(vif1Packet2, texture2, n7, n7, 64, 64, 64, a2 & 255);
        MGSetGsTEXA(0);
    }

    // void DrawAallWeapon(int, int, float, CCharacter *, WEAPON_HAVE *, int, int, int): the character's weapons drawn
    // in a ring (weaponSelectWave).
    DC_FUNCTION(0x1fb200, "DrawAallWeapon__FiifP10CCharacterP11WEAPON_HAVEiii", void, DrawAallWeapon, (int a0, int a1, Float a2, Pointer<CCharacter> a3, Pointer<WeaponHave> a4, int a5, int a6, int a7))
    {
        Frame<0xe0> frame;
        World &w = world();
        if (a4)
        {
            MenuTextureReload(w.menuWeaponModel);
            Float dptofp2 = 0.0f;
            *Pointer<Quad>(frame + 0xa0) = *Pointer<Quad>(0x2931e0);
            Pointer<FVector>(frame + 0xa0)->x = a2.bits;
            if (a3)
            {
                if (a5)
                {
                    Float sinf2 = sinf(asFloat(w.weaponSelectWave));
                    Member(FVector, y, frame + 0xa4) = (asFloat(*Pointer<uint32_t>(0x2a1ae0)) + sinf2).bits;
                    w.weaponSelectWave = (asFloat(w.weaponSelectWave) + asFloat(*Pointer<uint32_t>(0x2a1ae4))).bits;
                    Float f = asFloat(*Pointer<uint32_t>(0x2a18a0));
                    if (f <= asFloat(w.weaponSelectWave))
                        w.weaponSelectWave = f.bits;
                    if (asFloat(*Pointer<uint32_t>(0x2a18a0)) != asFloat(w.weaponSelectWave))
                        dptofp2 = 0.0f;
                }
                int character = int8_t(wepMenu().character);
                int n = character * 40 + 0x292bc0;
                Pointer<FVector>(frame + 0xa0)->x = (asFloat(Pointer<FVector>(frame + 0xa0)->x) + asFloat(*Pointer<uint32_t>(n))).bits;
                Member(FVector, y, frame + 0xa4) = (asFloat(Member(FVector, y, frame + 0xa4)) + asFloat(*Pointer<uint32_t>(n + 4))).bits;
                callAt<void>(Pointer<CCharacterVtbl>(a3->vtable)->setPositionPtr, int(a3.address), int(frame + 0xa0));
                Float f2 = asFloat(*Pointer<uint32_t>(n + 12));
                callAt<void>(Pointer<CCharacterVtbl>(a3->vtable)->setScaleXyz, int(a3.address), Float(f2), Float(f2), Float(f2));
                if (a6)
                {
                    uint64_t litodp2 = litodp(int(w.cursorVibeCnt) % 219 - 110);
                    uint64_t dpmul2 = dpmul(*Pointer<uint64_t>(0x2a1808), litodp2);
                    dptofp2 = dptofp(dpdiv(dpmul2, litodp(110)));
                }
                int mode = int16_t(menuWepLevelUp().mode);
                if (mode == -1 || mode == 3 || mode == 2)
                {
                    Float f3 = asFloat(*Pointer<uint32_t>(0x2a1ae8));
                    uint64_t fptodp2 = fptodp(f3);
                    if (game_dpfgt(fptodp2, *Pointer<uint64_t>(0x2a1808)))
                        f3 -= asFloat(*Pointer<uint32_t>(0x2a18a0));
                    Float f4 = 0.0f + dptofp2;
                    uint64_t fptodp3 = fptodp(f4);
                    if (game_dpfgt(fptodp3, *Pointer<uint64_t>(0x2a1808)))
                        f4 -= asFloat(*Pointer<uint32_t>(0x2a18a0));
                    Float f5 = asFloat(*Pointer<uint32_t>(0x2a1aec));
                    uint64_t fptodp4 = fptodp(f5);
                    if (game_dpfgt(fptodp4, *Pointer<uint64_t>(0x2a1808)))
                        f5 -= asFloat(*Pointer<uint32_t>(0x2a18a0));
                    callAt<void>(Pointer<CCharacterVtbl>(a3->vtable)->setRotationXyz, int(a3.address), Float(f3), Float(f4), Float(f5));
                }
                callAt<void>(Pointer<CCharacterVtbl>(a3->vtable)->draw, int(a3.address));
            }
            MenuTextureReload(w.battleMenuReadBlock);
            int screen = int16_t(wepMenu().screen);
            if (uint32_t(screen) < 12)
            {
                jumpTable();
                switch (screen)
                {
                case 0:
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                case 6:
                case 7:
                    DrawWepStatus(a0 + 2, a1 + 102, a4, a5, a7);
                    DrawWepVolumeDisplay(a0, a1 + 20, a4, a7);
                    break;
                }
            }
            DrawWeaponNameBoard(a0 - 17, a1 - 50, a5, a7, 128);
            if (a5)
            {
                Pointer<IntRect>(frame + 0xc0)->x = Float(Float::raw(0xd4)).bits;
                Member(IntRect, y, frame + 0xc4) = Float(Float::raw(0x141)).bits;
                Member(IntRect, w, frame + 0xc8) = Float(Float::raw(0x40)).bits;
                Member(IntRect, h, frame + 0xcc) = Float(Float::raw(0x17)).bits;
                Pointer<IntRect>(frame + 0xb0)->x = a0 + 10;
                Member(IntRect, y, frame + 0xb4) = a1 - 21;
                Member(IntRect, w, frame + 0xb8) = Float(Float::raw(0x40)).bits;
                Member(IntRect, h, frame + 0xbc) = Float(Float::raw(0x17)).bits;
                DrawMenu2DSprite(w.wepStatusTexture, frame + 0xb0, frame + 0xc0, a7);
            }
            WeaponStarDraw(a0 + 4, a1 + 60, a4, a7);
            if (a6)
            {
                menuMes().x = a0 + 190;
                menuMes().y = a1 + 14;
            }
            else
            {
                menuMes().x = 640;
                menuMes().y = 0;
                WeaponOptionStatusDraw(a4, a0 + 80, a1 - 18, a7);
            }
            if (a6)
            {
                menuMes().x = a0 + 160;
                menuMes().y = a1 + 14;
            }
            else
                WeaponOptionStatusDraw(a4, a0 + 80, a1 - 18, a7);
            *Pointer<uint64_t>(frame + 0xd8) = *Pointer<uint64_t>(0x2a2070);
            int weaponHoleNum = GetWeaponHoleNum(int16_t(a4->weaponId));
            int fptosi2 = fptosi(Float(a0 + 82) - Float(weaponHoleNum * 18 + 10) * asFloat(Pointer<DrawAallWeaponFrame>(frame + 0)->holeScales[a6]));
            if (int16_t(wepMenu().screen) >= 8)
            {
                DrawWepHole(fptosi2, 184, a4, a6, a7);
                MenuTextureReload(w.menuTexBlock);
                DrawWepAttach(fptosi2 + 14, 190, a4, a6, a7);
            }
        }
    }

    // void BtlWeaponDraw(int, float, int, int): the weapon select drawn.
    DC_FUNCTION(0x1fb760, "BtlWeaponDraw__Fifii", void, BtlWeaponDraw, (int a0, Float a1, int a2, int a3))
    {
        Frame<0x260> frame;
        World &w = world();
        int i, weaponSlot, n, n2, i2, i3, i4, i5, i6, i7;
        int i8, fptosi2, screen, n3, n4, menuKind, step, n5, n6, n7;
        int menuWeaponModelFrameNo, screen2, n8, screen3, screen4, n9;
        Float f;
        Quad quad, quad2;
        Pointer<WeaponHave> weaponHave;
        uint64_t chara4And5;
        i = a0;
        f = a1;
        *Pointer<uint32_t>(frame + 0xb0) = int8_t(Pointer<CDngStatusData>(a2 + w.menuUserStatus)->weaponSlots[0]);
        weaponSlot = int8_t(wepMenu().weaponSlot);
        n = frame + 0xc0;
        *Pointer<Quad>(n) = *Pointer<Quad>(0x2931f0);
        *Pointer<Quad>(frame + 0xd0) = *Pointer<Quad>(0x293200);
        CCamera_SetRef(0x1da08d0, n);
        CCamera_SetPos(0x1da08d0, frame + 0xd0);
        MGGetPLight(frame + 0x100, frame + 0x140);
        MGGetAmbient(frame + 0xe0);
        Member(FVector, z, frame + 0xf8) = Float(80.0f).bits;
        Member(FVector, y, frame + 0xf4) = Float(80.0f).bits;
        Pointer<FVector>(frame + 0xf0)->x = Float(80.0f).bits;
        n2 = frame + 0x180;
        *Pointer<Quad>(n2) = *Pointer<Quad>(0x293210);
        sceVu0Normalize(frame + 0x190, n2);
        i2 = 0x293220;
        i3 = frame + 0x1a0;
        i4 = 4;
        do
        {
            quad = *Pointer<Quad>(i2);
            i2 += 16;
            i4--;
            *Pointer<Quad>(i3) = quad;
            i3 += 16;
        } while (turn(i4 > 0));
        i5 = 0x293260;
        i6 = frame + 0x1e0;
        i7 = 4;
        do
        {
            quad2 = *Pointer<Quad>(i5);
            i5 += 16;
            i7--;
            *Pointer<Quad>(i6) = quad2;
            i6 += 16;
        } while (turn(i7 > 0));
        Pointer<FMatrix>(frame + 0x1a0)->m00 = Pointer<FVector>(frame + 0x190)->x;
        Member(FMatrix, m10, frame + 0x1b0) = Member(FVector, y, frame + 0x194);
        Member(FMatrix, m20, frame + 0x1c0) = Member(FVector, z, frame + 0x198);
        MGSetPLight(frame + 0x1a0, frame + 0x1e0);
        i8 = 0;
        while (turn(i8 < 10))
        {
            fptosi2 = a3;
            if (i >= -96)
            {
                screen = int16_t(wepMenu().screen);
                if (screen < 8 || i8 == weaponSlot)
                {
                    if (i >= 631)
                        break;
                    weaponHave = Pointer<WeaponHave>(w.menuWeapon + i8 * 248);
                    n3 = 0;
                    if (i8 == *Pointer<uint32_t>(frame + 0xb0))
                        n3 = 1;
                    n4 = 0;
                    if (i8 == weaponSlot)
                        n4 = 1;
                    if (n4)
                    {
                        if (int16_t(wepMenu().step) == 8)
                        {
                            menuKind = int16_t(menuWepLevelUp().menuKind);
                            if (menuKind != 6)
                            {
                                if (menuKind == 5)
                                {
                                    fptosi2 = fptosi(128.0f - 4.0f * asFloat(menuWepLevelUp().fade));
                                    if (fptosi2 < 0)
                                        fptosi2 = 0;
                                }
                            }
                            else
                            {
                                if (menuWepLevelUp().hideMessage)
                                    fptosi2 = 0;
                                else
                                    fptosi2 = fptosi(asFloat(menuWepLevelUp().fade));
                                if (fptosi2 >= 129)
                                    fptosi2 = 128;
                            }
                        }
                        menuMes().alpha = fptosi2;
                    }
                    else
                    {
                        if (screen > 0)
                            goto L1;
                        step = int16_t(wepMenu().step);
                        n5 = step < 7;
                        if (!n5)
                            goto L1;
                        if (!n5 && step < 15)
                            fptosi2 = 0;
                    }
                    Member(FVector, w, frame + 0xfc) = Float(fptosi2).bits;
                    MGSetAmbient(frame + 0xf0);
                    if (w.menuWeaponModelRead == 2)
                    {
                        if (int16_t(weaponHave->weaponId) < 257)
                        {
                            MenuTextureReload(w.battleMenuReadBlock);
                            if (!n4 || int16_t(wepMenu().step) != 8)
                                DrawMenuNothing(i - 4, 130, 180, 150, 0x29d538, 0, fptosi2);
                        }
                        else
                        {
                            n6 = 0;
                            if (GetNowTestNo() == 1)
                            {
                                if (n3)
                                {
                                    MenuTextureReload(w.menuTexBlock);
                                    n7 = frame + 0x220;
                                    chara4And5 = btlWeaponCharaTex().chara4And5;
                                    *Pointer<Quad>(n7) = *Pointer<Quad>(0x2932a0);
                                    *Pointer<uint64_t>(n7 + 16) = chara4And5;
                                    Pointer<IntRect>(frame + 0x250)->x = 0;
                                    Member(IntRect, y, frame + 0x254) = 0;
                                    Member(IntRect, w, frame + 0x258) = Float(Float::raw(0x64)).bits;
                                    Member(IntRect, h, frame + 0x25c) = Float(Float::raw(0x64)).bits;
                                    Pointer<IntRect>(frame + 0x240)->x = i + 36;
                                    Member(IntRect, y, frame + 0x244) = Float(Float::raw(0x96)).bits;
                                    Member(IntRect, w, frame + 0x248) = Float(Float::raw(0x64)).bits;
                                    Member(IntRect, h, frame + 0x24c) = Float(Float::raw(0x63)).bits;
                                    DrawMenu2DSprite(CTextureManager_GetTexture2(0x1c75870, *Pointer<uint32_t>((int8_t(wepMenu().character) << 2) + (frame + 0) + 544), -1), frame + 0x240, frame + 0x250, fptosi2 * 9 / 40);
                                    MenuTextureReload(w.menuWeaponModel);
                                }
                                menuWeaponModelFrameNo = GetMenuWeaponModelFrameNo(i8);
                                if (menuWeaponModelFrameNo >= 0)
                                {
                                    n6 = menuWeaponModelFrameNo * 4528 + 0x1d91630;
                                    MenuWeaponSpSet(n6, weaponHave);
                                }
                            }
                            if (n6)
                                DrawAallWeapon(i, 160, f, n6, weaponHave, n3, n4, fptosi2);
                        }
                        menuMes().drawFlag = 0;
                        screen2 = int16_t(wepMenu().screen);
                        if (screen2)
                        {
                            if (screen2 != 8 && screen2 != 10 && screen2 != 9 && screen2 != 11)
                            {
                                menuMes().drawFlag = 1;
                                goto L1;
                            }
                            MenuTextureReload(w.battleMenuReadBlock);
                            DrawBtlMenuLRCursor(i - 28, 230, 212, fptosi2);
                            DrawWeaponTagBoard(i - 12, 240, weaponHave, 0, 0, fptosi2);
                        }
                        WeaponOptionStatusDraw(weaponHave, i + 80, 142, fptosi2);
                    }
                }
            }
        L1:
            i8++;
            i += 214;
            f += 16.0f;
        }
        MGSetPLight(frame + 0x100, frame + 0x140);
        MGSetAmbient(frame + 0xe0);
        if (w.menuWeaponModelRead == 2)
        {
            n8 = 0;
            screen3 = int16_t(wepMenu().screen);
            if (screen3 == 10 || screen3 == 9 || screen3 == 8 || screen3 == 11)
                n8 = 1;
            WeaponNameDraw(114, n8, a3);
        }
        screen4 = int16_t(wepMenu().screen);
        if (screen4 != 8 && screen4 != 10 && screen4 != 9 && screen4 != 11)
        {
            n9 = 0;
            if (screen4)
                n9 = 1;
            FadeTexX(0, 204, 430, 210, 0x29d4e8, n9);
        }
        if (int16_t(wepMenu().step) == 8)
            return;
        MenuClsMes_Step(0x1d903f0);
        MenuClsMes_Draw1(0x1d903f0, menuMes().x, menuMes().y, int16_t(menuMes().alpha));
    }

    // void DrawBuildUpWeaponSelect(int, int, int): the build-up's weapon select drawn.
    DC_FUNCTION(0x200a40, "DrawBuildUpWeaponSelect__Fiii", void, DrawBuildUpWeaponSelect, (int a0, int a1, int a2))
    {
        Frame<0xb0> frame;
        World &w = world();
        MenuTextureReload(w.battleMenuReadBlock);
        int i = 0x293320;
        int i2 = frame + 0x60;
        int i3 = 3;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            i += 16;
            i3--;
            *Pointer<Quad>(i2) = quad;
            i2 += 16;
        } while (turn(i3 > 0));
        *Pointer<uint64_t>(i2) = *Pointer<uint64_t>(i);
        int n = frame + 0x98;
        Float lang4And5 = asFloat(buildUpSelectMesOffsets().lang4And5);
        int lang6 = int16_t(buildUpSelectMesOffsets().lang6);
        *Pointer<uint64_t>(n) = *Pointer<uint64_t>(0x293358);
        *Pointer<uint32_t>(n + 8) = lang4And5.bits;
        *Pointer<uint16_t>(n + 12) = lang6;
        int menuLanguage = w.menuLanguage;
        Pointer<DrawBuildUpWeaponSelectFrame> drawBuildUpWeaponSelectFrame((menuLanguage << 1) + (frame + 0));
        Pointer<DrawBuildUpWeaponSelectFrame> drawBuildUpWeaponSelectFrame2((menuLanguage << 3) + (frame + 0));
        MenuHelpWinDraw(a0 - 14 + int8_t(drawBuildUpWeaponSelectFrame->offsets[0]), a1 - 12 + int8_t(drawBuildUpWeaponSelectFrame->offsets[1]), asFloat(drawBuildUpWeaponSelectFrame2->scales[0].x), asFloat(drawBuildUpWeaponSelectFrame2->scales[0].y), 128);
        commonMenuMes1().fitToText = 0;
        commonMenuMes1().lines[0].x = a0;
        commonMenuMes1().lines[0].y = a1 - 6;
        int n2 = a1 + commonMenuMes1().cellH;
        commonMenuMes1().lines[1].x = a0;
        commonMenuMes1().lines[1].y = n2 - 6;
        int i4 = n2 + 30;
        int weaponStatusBuildUp = WeaponStatusBuildUp(GetNowSelectWeapon(), frame + 0xac);
        int i5 = 0;
        for (;;)
        {
            if (i5 >= weaponStatusBuildUp)
            {
                MenuTextureReload(commonMenuMes1().fontTexture);
                ClsMes_Step(0x1da0b90);
                ClsMes_DrawMesWin(0x1da0b90);
                return;
            }
            loopTurned();
            int n3 = 0;
            if (i5 == a2)
                n3 = 1;
            DrawWeaponNameBoard(a0 + 16, i4, n3, 128, 110);
            int weaponNamePutX = GetWeaponNamePutX(a0 + 118, ClsMes_GetMesWidth_system(0x1da0b90, Element(ClsMes, textVars, uint32_t((i5 << 2) + 0x1da2270))));
            int n4 = i5 + 2;
            if (n4 >= 0 && n4 < 10)
            {
                int n5 = i5 << 3;
                Pointer<MesLinePos>(n5 + 0x1da22f0)->x = weaponNamePutX;
                Member(MesLinePos, y, uint32_t(n5 + 0x1da22f4)) = i4 + 5;
            }
            i4 += 38;
            i5++;
        }
    }

    // void WeaponMenuAttachWepKey(): the attach mode's weapon keys.
    DC_FUNCTION(0x200120, "WeaponMenuAttachWepKey__Fv", void, WeaponMenuAttachWepKey, ())
    {
        Frame<0x260> frame;
        World &w = world();
        int n = 0;
        Pointer<WeaponHave> nowSelectWeapon(GetNowSelectWeapon());
        if (CGamePad_Down(0x1cbc540, 32768))
        {
            n = 1;
            int boardCursor = wepMenu().boardCursor;
            if (boardCursor > 0)
                wepMenu().boardCursor = boardCursor - 1;
        }
        int weaponHoleNum = GetWeaponHoleNum(int16_t(nowSelectWeapon->weaponId));
        int n2 = weaponHoleNum - 1;
        if (n2 < int(wepMenu().boardCursor))
        {
            wepMenu().boardCursor = n2;
            if (int(wepMenu().boardCursor) < 0)
            {
                wepMenu().boardCursor = 0;
                wepMenu().screen = 8;
                return;
            }
        }
        if (weaponHoleNum <= 0)
        {
            wepMenu().boardCursor = 0;
            wepMenu().screen = 8;
            return;
        }
        if (n)
            return;
        if (!CGamePad_Down(0x1cbc540, 64))
        {
            if (CGamePad_Down(0x1cbc540, 32))
            {
                ComMenuSePlay(2);
                WepAttachHaveCancel();
                return;
            }
            if (!CGamePad_Down(0x1cbc540, 8192))
            {
                if (CGamePad_Down(0x1cbc540, 128))
                {
                    ComMenuSePlay(2);
                    return;
                }
                if (!CGamePad_Down(0x1cbc540, 16384))
                    return;
                wepMenu().screen = 11;
                wepMenu().row = 0;
                return;
            }
            int boardCursor2 = wepMenu().boardCursor;
            if (boardCursor2 >= weaponHoleNum - 1)
            {
                wepMenu().screen = 10;
                int boardScroll = wepMenu().boardScroll;
                wepMenu().boardCursor = boardScroll * 5;
                return;
            }
            wepMenu().boardCursor = boardCursor2 + 1;
            if (int(wepMenu().boardCursor) > 0)
                return;
            wepMenu().boardCursor = 0;
            return;
        }
        if (weaponHoleNum <= 0)
        {
            ComMenuSePlay(2);
            return;
        }
        int boardCursor3 = wepMenu().boardCursor;
        if (int16_t(Pointer<HaveItem>(w.menuHaveData)->itemId) < 81)
        {
            int n3 = boardCursor3 << 5;
            int n4 = n3 + nowSelectWeapon.address;
            Pointer<AttachList> attachList(n4 + 40);
            if (int16_t(Pointer<AttachList>(n4 + 40)->itemId) <= 0)
            {
                ComMenuSePlay(2);
                return;
            }
            ComMenuSePlay(6);
            int itemId = int16_t(Pointer<HaveItem>(w.menuHaveData)->itemId);
            int itemId2 = int16_t(attachList->itemId);
            MenuDataSwap5(0x1d9ebc0, nowSelectWeapon.address + n3 + 40);
            Pointer<HaveItem>(w.menuHaveData)->itemId = itemId2;
            attachList->itemId = itemId;
            Pointer<HaveItem>(w.menuHaveData)->fromSlot = wepMenu().boardCursor;
            Pointer<HaveItem>(w.menuHaveData)->kind = 9;
            WeaponAllValueSet(nowSelectWeapon, frame + 0x60, 0);
            WeaponMenuCheckElemValue(nowSelectWeapon, frame + 0x60);
            return;
        }
        int weaponData = GetWeaponData(int16_t(nowSelectWeapon->weaponId));
        if (int16_t(Pointer<HaveItem>(w.menuHaveData)->itemId) == 90 && int8_t(*Pointer<uint8_t>(boardCursor3 + weaponData + 11)) != 2)
        {
            ComMenuSePlay(2);
            return;
        }
        ComMenuSePlay(5);
        int n5 = (boardCursor3 << 5) + nowSelectWeapon.address;
        Pointer<AttachList> attachList2(n5 + 40);
        int itemId3 = int16_t(Pointer<AttachList>(n5 + 40)->itemId);
        int itemId4 = int16_t(Pointer<HaveItem>(w.menuHaveData)->itemId);
        MenuDataSwap5(attachList2, 0x1d9ebc0);
        attachList2->itemId = itemId4;
        Pointer<HaveItem>(w.menuHaveData)->itemId = itemId3;
        Pointer<HaveItem>(w.menuHaveData)->fromSlot = wepMenu().boardCursor;
        Pointer<HaveItem>(w.menuHaveData)->kind = int16_t(wepMenu().screen);
        WeaponAllValueSet(nowSelectWeapon, frame + 0x160, 0);
        WeaponMenuCheckElemValue(nowSelectWeapon, frame + 0x160);
    }

    // void WeaponMenuAttachKey(): the attach mode's keys.
    DC_FUNCTION(0x200540, "WeaponMenuAttachKey__Fv", void, WeaponMenuAttachKey, ())
    {
        World &w = world();
        if (PersonalBoardKey())
        {
            if (!wepMenu().attachPicked)
            {
                wepMenu().screen = 8;
                return;
            }
            wepMenu().screen = 9;
            Pointer<WeaponHave> nowSelectWeapon(GetNowSelectWeapon());
            wepMenu().boardCursor = GetWeaponHoleNum(int16_t(nowSelectWeapon->weaponId)) - 1;
            return;
        }
        if (!CGamePad_Down(0x1cbc540, 64))
        {
            if (CGamePad_Down(0x1cbc540, 32))
            {
                ComMenuSePlay(2);
                WepAttachHaveCancel();
                return;
            }
            if (!CGamePad_Down(0x1cbc540, 128))
                return;
            SeitonAttachBoard(w.menuUserStatus + 34044);
            ComMenuSePlay(1);
            return;
        }
        int boardPage = wepMenu().boardPage;
        if (boardPage != 1)
        {
            if (boardPage != 2)
                return;
            InitHaveData(w.menuHaveData);
            InitHaveAttach(0x1d9ebc0);
            ComMenuSePlay(2);
            return;
        }
        int n = w.menuUserStatus + 34044 + (wepMenu().boardCursor << 5);
        if (int16_t(*Pointer<uint16_t>(n)) < 81 && int16_t(Pointer<HaveItem>(w.menuHaveData)->itemId) < 81)
        {
            ComMenuSePlay(2);
            return;
        }
        ComMenuSePlay(1);
        int itemId = int16_t(Pointer<HaveItem>(w.menuHaveData)->itemId);
        int n2 = int16_t(*Pointer<uint16_t>(n));
        MenuDataSwap5(n, 0x1d9ebc0);
        Pointer<HaveItem>(w.menuHaveData)->itemId = n2;
        *Pointer<uint16_t>(n) = itemId;
        Pointer<HaveItem>(w.menuHaveData)->fromSlot = wepMenu().boardCursor;
        Pointer<HaveItem>(w.menuHaveData)->kind = 10;
        Pointer<HaveItem> menuHaveData(w.menuHaveData);
        if (int16_t(menuHaveData->itemId) >= 81)
        {
            wepMenu().attachPicked = 1;
            return;
        }
        InitHaveData(menuHaveData);
        InitHaveAttach(0x1d9ebc0);
    }

    // void DrawWepStatus(int, int, WEAPON_HAVE *, int, int): a weapon's status drawn.
    DC_FUNCTION(0x1f91f0, "DrawWepStatus__FiiP11WEAPON_HAVEii", void, DrawWepStatus, (int a0, int a1, int a2, int a3, int a4))
    {
        Frame<0x80> frame;
        int n = 0;
        if (a3)
            n = 52;
        Pointer<IntRect>(frame + 0x70)->x = Float(Float::raw(0xd4)).bits;
        Member(IntRect, y, frame + 0x74) = n;
        Member(IntRect, w, frame + 0x78) = Float(Float::raw(0xac)).bits;
        Member(IntRect, h, frame + 0x7c) = Float(Float::raw(0x34)).bits;
        Pointer<IntRect>(frame + 0x60)->x = a0;
        Member(IntRect, y, frame + 0x64) = a1 + 1;
        Member(IntRect, w, frame + 0x68) = Float(Float::raw(0xac)).bits;
        Member(IntRect, h, frame + 0x6c) = Float(Float::raw(0x33)).bits;
        DrawMenu2DSprite(world().wepStatusTexture, frame + 0x60, frame + 0x70, a4);
        int n2 = frame + 0x50;
        *Pointer<Quad>(n2) = *Pointer<Quad>(0x293030);
        Pointer<ScreenRect>(frame + 0x50)->x = a0 + 62;
        Member(ScreenRect, y, frame + 0x54) = a1 + 15;
        DrawWepDamageDraw(n2, a2, a4);
    }

    // void DrawWeaponNameBoard(int, int, int, int, int): the weapon's name board drawn.
    DC_FUNCTION(0x1f9580, "DrawWeaponNameBoard__Fiiiii", void, DrawWeaponNameBoard, (int a0, int a1, int a2, int a3, int a4))
    {
        Frame<0x90> frame;
        World &w = world();
        Pointer<IntRect>(frame + 0x30)->x = a0;
        int n = a1 + 1;
        Member(IntRect, y, frame + 0x34) = n;
        Member(IntRect, w, frame + 0x38) = Float(Float::raw(0x28)).bits;
        Member(IntRect, h, frame + 0x3c) = Float(Float::raw(0x1f)).bits;
        Pointer<IntRect>(frame + 0x40)->x = a0 + 40;
        Member(IntRect, y, frame + 0x44) = n;
        Member(IntRect, w, frame + 0x48) = Float(Float::raw(0x99)).bits;
        Member(IntRect, h, frame + 0x4c) = Float(Float::raw(0x1f)).bits;
        Pointer<IntRect>(frame + 0x50)->x = a0 + 172;
        Member(IntRect, y, frame + 0x54) = n;
        Member(IntRect, w, frame + 0x58) = Float(Float::raw(0x20)).bits;
        Member(IntRect, h, frame + 0x5c) = Float(Float::raw(0x1f)).bits;
        Pointer<IntRect>(frame + 0x60)->x = Float(Float::raw(0xe0)).bits;
        Member(IntRect, y, frame + 0x64) = Float(Float::raw(0x1a8)).bits;
        Member(IntRect, w, frame + 0x68) = Float(Float::raw(0x28)).bits;
        Member(IntRect, h, frame + 0x6c) = Float(Float::raw(0x20)).bits;
        int n2 = a4 & 255;
        DrawMenu2DSprite2(w.wepStatusTexture, frame + 0x30, frame + 0x60, n2, a4 & 255, n2, a3);
        Pointer<IntRect>(frame + 0x70)->x = Float(Float::raw(0x108)).bits;
        Member(IntRect, y, frame + 0x74) = Float(Float::raw(0x1a8)).bits;
        Member(IntRect, w, frame + 0x78) = Float(Float::raw(0x78)).bits;
        Member(IntRect, h, frame + 0x7c) = Float(Float::raw(0x20)).bits;
        int n3 = a4 & 255;
        DrawMenu2DSprite2(w.wepStatusTexture, frame + 0x40, frame + 0x70, n3, n3, n3, a3);
        Pointer<IntRect>(frame + 0x80)->x = Float(Float::raw(0xd4)).bits;
        Member(IntRect, y, frame + 0x84) = Float(Float::raw(0x1d4)).bits;
        Member(IntRect, w, frame + 0x88) = Float(Float::raw(0x20)).bits;
        Member(IntRect, h, frame + 0x8c) = Float(Float::raw(0x20)).bits;
        int n4 = a4 & 255;
        DrawMenu2DSprite2(w.wepStatusTexture, frame + 0x50, frame + 0x80, n4, n4, n4, a3);
    }

    // void WepStatusVolumeDraw(RECT, int, int *, int, int, int, int): a status value's bar drawn.
    DC_FUNCTION(0x1f9c20, "WepStatusVolumeDraw__F4RECTiPiiiii", void, WepStatusVolumeDraw, (Pointer<ScreenRect> a0, int a1, int a2, int a3, int a4, int a5, int a6))
    {
        Frame<0xd0> frame;
        World &w = world();
        int n = frame + 0xa0;
        Float y = asFloat(a0->y);
        Float width = asFloat(a0->width);
        Float height = asFloat(a0->height);
        Member(WepStatusVolumeDrawFrame, rect.x, uint32_t(n)) = a0->x;
        Member(WepStatusVolumeDrawFrame, rect.y, uint32_t(n + 4)) = y.bits;
        Member(WepStatusVolumeDrawFrame, rect.width, uint32_t(n + 8)) = width.bits;
        Member(WepStatusVolumeDrawFrame, rect.height, uint32_t(n + 12)) = height.bits;
        int y2 = Member(WepStatusVolumeDrawFrame, rect.y, frame + 0xa4);
        int fptosi2 = fptosi(Float(int(*Pointer<uint32_t>(a2 + 4) * a1)) / Float(int(*Pointer<uint32_t>(a2))));
        if (a1 < fptosi2)
            fptosi2 = a1;
        memcpy(frame + 0xb0, GetGradationColorInfo2(a3), 16);
        Member(SpriteRgba, alpha, frame + 0xbf) = a4;
        Member(SpriteRgba, alpha, frame + 0xbb) = a4;
        Member(SpriteRgba, alpha, frame + 0xb7) = a4;
        Member(SpriteRgba, alpha, frame + 0xb3) = a4;
        Pointer<IntRect>(frame + 0xc0)->x = Member(WepStatusVolumeDrawFrame, rect.x, frame + 0xa0);
        Member(IntRect, y, frame + 0xc4) = y2;
        Member(IntRect, w, frame + 0xc8) = fptosi2;
        Member(IntRect, h, frame + 0xcc) = Float(Float::raw(0x8)).bits;
        DrawMenuColorGradation(frame + 0xc0, frame + 0xb0, frame + 0xb4, frame + 0xb8, frame + 0xbc);
        fptosi(Float(int(*Pointer<uint32_t>(a2 + 8) * a1)) / Float(int(*Pointer<uint32_t>(a2))));
        fptosi(1.5f * Float(a4));
        if (a5 != 1 || a6 <= 0)
        {
            DrawMenuNumber(*Pointer<uint32_t>(a2 + 4), Member(WepStatusVolumeDrawFrame, rect.x, frame + 0xa0) + Member(WepStatusVolumeDrawFrame, rect.width, frame + 0xa8), y2 + Member(WepStatusVolumeDrawFrame, rect.height, frame + 0xac), w.wepStatusTexture, 0x293070, 2, a4);
            return;
        }
        Pointer<StackArgs>(frame + 0)->arg9 = 0;
        Member(StackArgs, arg10, frame + 0x8) = uint64_t(a4);
        DrawMenuNumber3(*Pointer<uint32_t>(a2 + 4), Member(WepStatusVolumeDrawFrame, rect.x, frame + 0xa0) + Member(WepStatusVolumeDrawFrame, rect.width, frame + 0xa8), y2 + Member(WepStatusVolumeDrawFrame, rect.height, frame + 0xac), 0x293070, w.wepStatusTexture, 2, 220, 0, *Pointer<uint32_t>(frame + 0), *Pointer<uint32_t>(frame + 0x8));
    }

    // void DrawLimmitMax(int, int, int): a value's limit mark drawn.
    DC_FUNCTION(0x1f9eb0, "DrawLimmitMax__Fiii", void, DrawLimmitMax, (int a0, int a1, int a2))
    {
        Frame<0x30> frame;
        Pointer<IntRect>(frame + 0x20)->x = Float(Float::raw(0xf8)).bits;
        Member(IntRect, y, frame + 0x24) = Float(Float::raw(0x158)).bits;
        Member(IntRect, w, frame + 0x28) = Float(Float::raw(0x1e)).bits;
        Member(IntRect, h, frame + 0x2c) = Float(Float::raw(0xa)).bits;
        Pointer<IntRect>(frame + 0x10)->x = a0;
        Member(IntRect, y, frame + 0x14) = a1;
        Member(IntRect, w, frame + 0x18) = Float(Float::raw(0x1e)).bits;
        Member(IntRect, h, frame + 0x1c) = Float(Float::raw(0xa)).bits;
        DrawMenu2DSprite(world().wepStatusTexture, frame + 0x10, frame + 0x20, a2);
    }

    // void DrawWeaponStatusTag(int, int, WEAPON_HAVE *, int, int, int): the weapon's status tag drawn.
    DC_FUNCTION(0x1fa0b0, "DrawWeaponStatusTag__FiiP11WEAPON_HAVEiii", void, DrawWeaponStatusTag, (int a0, int a1, Pointer<WeaponHave> a2, int a3, int a4, int a5))
    {
        Frame<0x1c0> frame;
        World &w = world();
        Pointer<ArgSpills>(frame + 0xbc)->r4 = a0;
        Member(ArgSpills, r5, frame + 0xb8) = a1;
        int weaponData = 0;
        if (a3 == 1)
            weaponData = GetWeaponData(a4);
        *Pointer<Quad>(frame + 0xc0) = *Pointer<Quad>(0x293090);
        Member(DrawWeaponStatusTagFrame, penX, frame + 0xc0) = Pointer<ArgSpills>(frame + 0xbc)->r4 + 75;
        int n = frame + 0xc4;
        Member(DrawWeaponStatusTagFrame, penY, uint32_t(n)) = Member(ArgSpills, r5, frame + 0xb8) + 48;
        *Pointer<uint32_t>(frame + 0x1bc) = *Pointer<uint32_t>(0x2a2068);
        Float whp = asFloat(a2->whp);
        Member(DrawWeaponStatusTagFrame, whpNow, frame + 0x1bc) = fptosi(whp);
        int maxWhp = int16_t(a2->maxWhp);
        Member(DrawWeaponStatusTagFrame, whpMax, frame + 0x1be) = maxWhp;
        int penX = Member(DrawWeaponStatusTagFrame, penX, frame + 0xc0);
        int penY = Member(DrawWeaponStatusTagFrame, penY, uint32_t(n));
        int fptosi2 = fptosi(whp);
        Member(DrawWeaponStatusTagFrame, whp, frame + 0xb4) = fptosi2;
        if (Float(fptosi2) < whp)
            Member(DrawWeaponStatusTagFrame, whp, frame + 0xb4) = fptosi(1.0f + whp);
        int n2 = maxWhp * 126 / 99;
        int n3 = int(Member(DrawWeaponStatusTagFrame, whp, frame + 0xb4) * n2) / maxWhp;
        if (n3 >= 126)
            n3 = 126;
        Pointer<IntRect>(frame + 0x130)->x = Member(DrawWeaponStatusTagFrame, penX, frame + 0xc0) << 4;
        Member(IntRect, y, frame + 0x134) = (penY >> 1) << 4;
        Member(IntRect, w, frame + 0x138) = n2 << 4;
        Member(IntRect, h, frame + 0x13c) = Float(Float::raw(0x40)).bits;
        MGFillBox(frame + 0x130, 79, 79, 79, a5 & 255);
        memcpy(frame + 0xd0, GetGradationColorInfo2(25), 16);
        Member(SpriteRgba, alpha, frame + 0xdf) = a5;
        Member(SpriteRgba, alpha, frame + 0xdb) = a5;
        Member(SpriteRgba, alpha, frame + 0xd7) = a5;
        Member(SpriteRgba, alpha, frame + 0xd3) = a5;
        Pointer<IntRect>(frame + 0x140)->x = Member(DrawWeaponStatusTagFrame, penX, frame + 0xc0);
        Member(IntRect, y, frame + 0x144) = penY;
        Member(IntRect, w, frame + 0x148) = n3;
        Member(IntRect, h, frame + 0x14c) = Float(Float::raw(0x8)).bits;
        DrawMenuColorGradation(frame + 0x140, frame + 0xd0, frame + 0xd4, frame + 0xd8, frame + 0xdc);
        int n4 = frame + 0xcc;
        int n5 = penY + Member(DrawWeaponStatusTagFrame, digitStepY, uint32_t(n4));
        for (int i = GetNumberKeta(maxWhp) - 1; turn(i > 0); i--)
            penX += int(Member(DrawWeaponStatusTagFrame, digitStepX, frame + 0xc8));
        DrawMenuNumber(int16_t(a2->maxWhp), penX, n5, w.wepStatusTexture, 0x293070, 1, a5);
        int texV = weaponVolumeNumberRect().texV;
        Pointer<IntRect>(frame + 0x160)->x = weaponVolumeNumberRect().texU + 120;
        Member(IntRect, y, frame + 0x164) = texV;
        Member(IntRect, w, frame + 0x168) = Float(Float::raw(0xc)).bits;
        Member(IntRect, h, frame + 0x16c) = Float(Float::raw(0xc)).bits;
        Pointer<IntRect>(frame + 0x150)->x = penX - 32;
        Member(IntRect, y, frame + 0x154) = n5;
        Member(IntRect, w, frame + 0x158) = Float(Float::raw(0xc)).bits;
        Member(IntRect, h, frame + 0x15c) = Float(Float::raw(0xb)).bits;
        DrawMenu2DSprite(w.wepStatusTexture, frame + 0x150, frame + 0x160, a5);
        DrawMenuNumber(Member(DrawWeaponStatusTagFrame, whp, frame + 0xb4), penX - 32, n5, w.wepStatusTexture, 0x293070, 1, a5);
        Member(DrawWeaponStatusTagFrame, penY, uint32_t(n)) += 24;
        int penX2 = Member(DrawWeaponStatusTagFrame, penX, frame + 0xc0);
        int penY2 = Member(DrawWeaponStatusTagFrame, penY, uint32_t(n));
        int weaponMaxExp = GetWeaponMaxExp(a2);
        int n6 = (int16_t(a2->abs) << 7) / weaponMaxExp;
        if (n6 >= 127)
            n6 = 126;
        Pointer<IntRect>(frame + 0x180)->x = Float(Float::raw(0x100)).bits;
        Member(IntRect, y, frame + 0x184) = Float(Float::raw(0x78)).bits;
        Member(IntRect, w, frame + 0x188) = Float(Float::raw(0x8)).bits;
        Member(IntRect, h, frame + 0x18c) = Float(Float::raw(0x8)).bits;
        Pointer<IntRect>(frame + 0x170)->x = Member(DrawWeaponStatusTagFrame, penX, frame + 0xc0);
        Member(IntRect, y, frame + 0x174) = penY2;
        Member(IntRect, w, frame + 0x178) = n6;
        Member(IntRect, h, frame + 0x17c) = Float(Float::raw(0x8)).bits;
        DrawMenu2DSprite(w.wepStatusTexture, frame + 0x170, frame + 0x180, a5);
        int n7 = penY2 + Member(DrawWeaponStatusTagFrame, digitStepY, uint32_t(n4));
        int numberKeta = GetNumberKeta(weaponMaxExp);
        while (turn(numberKeta >= 2))
        {
            penX2 += weaponVolumeNumberRect().digitW << 1;
            numberKeta--;
        }
        int drawMenuNumber = DrawMenuNumber(weaponMaxExp, penX2, n7, w.wepStatusTexture, 0x293070, 1, a5);
        int texV2 = weaponVolumeNumberRect().texV;
        Pointer<IntRect>(frame + 0x1a0)->x = weaponVolumeNumberRect().texU + 120;
        Member(IntRect, y, frame + 0x1a4) = texV2;
        Member(IntRect, w, frame + 0x1a8) = Float(Float::raw(0xc)).bits;
        Member(IntRect, h, frame + 0x1ac) = Float(Float::raw(0xc)).bits;
        Pointer<IntRect>(frame + 0x190)->x = drawMenuNumber - 11;
        Member(IntRect, y, frame + 0x194) = n7;
        Member(IntRect, w, frame + 0x198) = Float(Float::raw(0xc)).bits;
        Member(IntRect, h, frame + 0x19c) = Float(Float::raw(0xb)).bits;
        DrawMenu2DSprite(w.wepStatusTexture, frame + 0x190, frame + 0x1a0, a5);
        DrawMenuNumber(int16_t(a2->abs), drawMenuNumber - 11, n7, w.wepStatusTexture, 0x293070, 2, a5);
        *Pointer<Quad>(frame + 0xe0) = *Pointer<Quad>(0x2930a0);
        Member(DrawWeaponStatusTagFrame, values[0], frame + 0xe0) = int16_t(a2->attack);
        Member(DrawWeaponStatusTagFrame, values[1], frame + 0xe4) = int16_t(a2->endurance);
        Member(DrawWeaponStatusTagFrame, values[2], frame + 0xe8) = int16_t(a2->speed);
        Member(DrawWeaponStatusTagFrame, values[3], frame + 0xec) = int16_t(a2->magic);
        *Pointer<Quad>(frame + 0xf0) = *Pointer<Quad>(0x2930b0);
        *Pointer<Quad>(frame + 0x100) = *Pointer<Quad>(0x2930c0);
        if (a3 == 1 && weaponData)
        {
            Member(DrawWeaponStatusTagFrame, others[0], frame + 0x100) = int16_t(*Pointer<uint16_t>(weaponData + 2));
            Member(DrawWeaponStatusTagFrame, others[1], frame + 0x104) = int16_t(*Pointer<uint16_t>(weaponData + 4));
            Member(DrawWeaponStatusTagFrame, others[2], frame + 0x108) = int16_t(*Pointer<uint16_t>(weaponData + 6));
            Member(DrawWeaponStatusTagFrame, others[3], frame + 0x10c) = int16_t(*Pointer<uint16_t>(weaponData + 8));
        }
        Pointer<WeaponData> weaponData2(GetWeaponData(int16_t(a2->weaponId)));
        *Pointer<Quad>(frame + 0x110) = *Pointer<Quad>(0x2930d0);
        Member(DrawWeaponStatusTagFrame, maxima[0], frame + 0x110) = int16_t(weaponData2->attackMax);
        Member(DrawWeaponStatusTagFrame, maxima[3], frame + 0x11c) = int16_t(weaponData2->magicMax);
        if (!a3)
        {
            for (int i2 = 0; turn(i2 < 4); i2++)
            {
                int weaponAttachStatusUp = GetWeaponAttachStatusUp(a2, i2 + 1);
                int n8 = (i2 << 2) + (frame + 0) + 240;
                *Pointer<uint32_t>(n8) = weaponAttachStatusUp;
                if (int(*Pointer<uint32_t>(n8)) < 0)
                    *Pointer<uint32_t>(n8) = 0;
            }
        }
        Float nowWeaponRate = GetNowWeaponRate(a2);
        if (a3 == 1)
            nowWeaponRate = 1.0f;
        if (nowWeaponRate > 1.0f)
        {
            Member(DrawWeaponStatusTagFrame, maxima[0], frame + 0x110) = fptosi(Float(int(Member(DrawWeaponStatusTagFrame, maxima[0], frame + 0x110))) * nowWeaponRate);
            int n9 = frame + 0x11c;
            Member(DrawWeaponStatusTagFrame, maxima[3], uint32_t(n9)) = fptosi(Float(int(Member(DrawWeaponStatusTagFrame, maxima[3], uint32_t(n9)))) * nowWeaponRate);
        }
        *Pointer<Quad>(frame + 0x120) = *Pointer<Quad>(0x2930e0);
        Pointer<ScreenRect>(frame + 0x120)->x = Pointer<ArgSpills>(frame + 0xbc)->r4 + 74;
        int n10 = frame + 0x124;
        Member(ScreenRect, y, uint32_t(n10)) = Member(ArgSpills, r5, frame + 0xb8) + 96;
        int n11 = frame + 0x1b0;
        Float base = asFloat(wepStatusBarValues().base);
        *Pointer<uint64_t>(n11) = *Pointer<uint64_t>(0x2930f0);
        Member(DrawWeaponStatusTagFrame, barBase[2], uint32_t(n11 + 8)) = base.bits;
        Member(DrawWeaponStatusTagFrame, barBase[0], frame + 0x1b0) = Float(Float::raw(0x64)).bits;
        int i3 = 0;
        for (;;)
        {
            if (i3 >= 4)
                return;
            loopTurned();
            int n12 = 0;
            int n13 = i3 << 2;
            Pointer<DrawWeaponStatusTagFrame> drawWeaponStatusTagFrame(n13 + (frame + 0));
            int values = drawWeaponStatusTagFrame->values[0];
            int n14 = frame + 0x1b4;
            Member(DrawWeaponStatusTagFrame, barBase[1], uint32_t(n14)) = values + drawWeaponStatusTagFrame->gains[0];
            Member(DrawWeaponStatusTagFrame, barBase[1], uint32_t(n14)) = fptosi(Float(int(Member(DrawWeaponStatusTagFrame, barBase[1], uint32_t(n14)))) * nowWeaponRate);
            int maxima = Pointer<DrawWeaponStatusTagFrame>(n13 + (frame + 0))->maxima[0];
            if (int(Member(DrawWeaponStatusTagFrame, barBase[1], uint32_t(n14))) >= maxima)
            {
                Member(DrawWeaponStatusTagFrame, barBase[1], uint32_t(n14)) = maxima;
                n12 = 1;
            }
            int n15 = frame + 0x1b8;
            Member(DrawWeaponStatusTagFrame, barBase[2], uint32_t(n15)) = values;
            if (int(Member(DrawWeaponStatusTagFrame, barBase[2], uint32_t(n15))) >= maxima)
                Member(DrawWeaponStatusTagFrame, barBase[2], uint32_t(n15)) = maxima;
            int fptosi3 = fptosi(Float(int(Member(DrawWeaponStatusTagFrame, barBase[1], uint32_t(n14)) << 7)) / Float(int(Member(DrawWeaponStatusTagFrame, barBase[0], frame + 0x1b0))));
            if (fptosi3 >= 129)
                fptosi3 = 128;
            int n16 = Pointer<DrawWeaponStatusTagFrame>(n13 + (frame + 0))->others[0] - values;
            DrawWeaponStatusWaku(Pointer<ScreenRect>(frame + 0x120)->x, Member(ScreenRect, y, uint32_t(n10)), fptosi3, n12);
            WepStatusVolumeDraw(frame + 0x120, 128, frame + 0x1b0, i3 + 3, a5, a3, n16);
            if (n12)
                DrawLimmitMax(Pointer<ScreenRect>(frame + 0x120)->x + 4, Member(ScreenRect, y, uint32_t(n10)) + 3, 128);
            Member(ScreenRect, y, uint32_t(n10)) += 16;
            i3++;
        }
    }

    // void DrawWeaponElemTag(int, int, WEAPON_HAVE *, int, int, int): the weapon's elements' tag drawn.
    DC_FUNCTION(0x1fa870, "DrawWeaponElemTag__FiiP11WEAPON_HAVEiii", void, DrawWeaponElemTag, (int a0, int a1, Pointer<WeaponHave> a2, int a3, int a4, int a5))
    {
        Frame<0x170> frame;
        World &w = world();
        int weaponData = 0;
        if (a3 == 1)
            weaponData = GetWeaponData(a4);
        int element = int8_t(a2->element);
        if (element < 5)
        {
            int n = element * 24;
            Pointer<IntRect>(frame + 0x130)->x = Float(Float::raw(0xd4)).bits;
            Member(IntRect, y, frame + 0x134) = n + 104;
            Member(IntRect, w, frame + 0x138) = Float(Float::raw(0x2c)).bits;
            Member(IntRect, h, frame + 0x13c) = Float(Float::raw(0x18)).bits;
            Pointer<IntRect>(frame + 0x120)->x = a0 + 6;
            Member(IntRect, y, frame + 0x124) = a1 + 36 + n + 1;
            Member(IntRect, w, frame + 0x128) = Float(Float::raw(0x2c)).bits;
            Member(IntRect, h, frame + 0x12c) = Float(Float::raw(0x18)).bits;
            DrawMenu2DSprite(w.wepStatusTexture, frame + 0x120, frame + 0x130, a5);
        }
        *Pointer<Quad>(frame + 0xd0) = *Pointer<Quad>(0x293100);
        Pointer<ScreenRect>(frame + 0xd0)->x = a0 + 74;
        Member(ScreenRect, y, frame + 0xd4) = a1 + 48;
        Float nowWeaponRate = GetNowWeaponRate(a2);
        int n2 = frame + 0xe0;
        Float elem4 = asFloat(wepElemAttachUp().elem4);
        *Pointer<Quad>(n2) = *Pointer<Quad>(0x293110);
        Member(DrawWeaponElemTagFrame, attachUps[4], uint32_t(n2 + 16)) = elem4.bits;
        int n3 = frame + 0x100;
        Float elem42 = asFloat(wepElemCompare().elem4);
        *Pointer<Quad>(n3) = *Pointer<Quad>(0x293130);
        Member(DrawWeaponElemTagFrame, compare[4], uint32_t(n3 + 16)) = elem42.bits;
        if (!a3)
        {
            for (int i = 0; turn(i < 5); i++)
                Pointer<DrawWeaponElemTagFrame>(frame + 0)->attachUps[i] = GetWeaponAttachStatusUp(a2, i + 8);
        }
        if (a3 == 1 && weaponData)
        {
            for (int i2 = 0; turn(i2 < 5); i2++)
                Pointer<DrawWeaponElemTagFrame>(frame + 0)->compare[i2] = int16_t(*Pointer<uint16_t>((i2 << 1) + weaponData + 18));
        }
        int n4 = frame + 0x160;
        Float base = asFloat(wepElemBarValues().base);
        *Pointer<uint64_t>(n4) = *Pointer<uint64_t>(0x293148);
        Member(DrawWeaponElemTagFrame, barValues[2], uint32_t(n4 + 8)) = base.bits;
        Member(DrawWeaponElemTagFrame, barValues[0], frame + 0x160) = Float(Float::raw(0x64)).bits;
        for (int i3 = 0; turn(i3 < 5); i3++)
        {
            int n5 = 0;
            Pointer<WeaponHave> weaponHave(i3 + a2.address);
            Member(DrawWeaponElemTagFrame, elementValue, frame + 0xb0) = weaponHave.address + 23;
            int elementValues = int8_t(weaponHave->elementValues[0]);
            Member(DrawWeaponElemTagFrame, elementOffset, frame + 0xc0) = i3 << 2;
            int n6 = frame + 0x164;
            Member(DrawWeaponElemTagFrame, barValues[1], uint32_t(n6)) = elementValues + Pointer<DrawWeaponElemTagFrame>(Member(DrawWeaponElemTagFrame, elementOffset, frame + 0xc0) + (frame + 0))->attachUps[0];
            Member(DrawWeaponElemTagFrame, barValues[1], uint32_t(n6)) = fptosi(Float(int(Member(DrawWeaponElemTagFrame, barValues[1], uint32_t(n6)))) * nowWeaponRate);
            if (int(Member(DrawWeaponElemTagFrame, barValues[1], uint32_t(n6))) >= 99)
            {
                Member(DrawWeaponElemTagFrame, barValues[1], uint32_t(n6)) = Float(Float::raw(0x63)).bits;
                n5 = 1;
            }
            int n7 = frame + 0x168;
            Member(DrawWeaponElemTagFrame, barValues[2], uint32_t(n7)) = int8_t(Element(WeaponHave, elementValues, Member(DrawWeaponElemTagFrame, elementValue, frame + 0xb0)));
            if (int(Member(DrawWeaponElemTagFrame, barValues[2], uint32_t(n7))) >= 99)
                Member(DrawWeaponElemTagFrame, barValues[2], uint32_t(n7)) = Float(Float::raw(0x63)).bits;
            Float f = Float(int(Member(DrawWeaponElemTagFrame, barValues[1], uint32_t(n6)) << 7)) / Float(int(Member(DrawWeaponElemTagFrame, barValues[0], frame + 0x160)));
            fptosi(f);
            int fptosi2 = fptosi(f);
            DrawWeaponStatusWaku(Pointer<ScreenRect>(frame + 0xd0)->x, Member(ScreenRect, y, frame + 0xd4), fptosi2, n5);
            WepStatusVolumeDraw(frame + 0xd0, 128, frame + 0x160, i3 + 7, a5, a3, Pointer<DrawWeaponElemTagFrame>(Member(DrawWeaponElemTagFrame, elementOffset, frame + 0xc0) + (frame + 0))->compare[0] - int8_t(Element(WeaponHave, elementValues, Member(DrawWeaponElemTagFrame, elementValue, frame + 0xb0))));
            if (n5)
                DrawLimmitMax(Pointer<ScreenRect>(frame + 0xd0)->x + 2, Member(ScreenRect, y, frame + 0xd4) + 4, 128);
            Member(ScreenRect, y, frame + 0xd4) += 24;
        }
        if (element >= 5)
            return;
        Pointer<IntRect>(frame + 0x150)->x = Float(Float::raw(0xd4)).bits;
        Member(IntRect, y, frame + 0x154) = Float(Float::raw(0x190)).bits;
        Member(IntRect, w, frame + 0x158) = Float(Float::raw(0x42)).bits;
        Member(IntRect, h, frame + 0x15c) = Float(Float::raw(0x16)).bits;
        Pointer<IntRect>(frame + 0x140)->x = a0 + 138;
        Member(IntRect, y, frame + 0x144) = a1 + 48 + element * 24;
        Member(IntRect, w, frame + 0x148) = Float(Float::raw(0x42)).bits;
        Member(IntRect, h, frame + 0x14c) = Float(Float::raw(0x15)).bits;
        DrawMenu2DSprite(w.wepStatusTexture, frame + 0x140, frame + 0x150, (a5 * 110) >> 7);
    }

    // void DrawWeaponTagBoard(int, int, WEAPON_HAVE *, int, int, int): the weapon's tag board drawn.
    DC_FUNCTION(0x1faff0, "DrawWeaponTagBoard__FiiP11WEAPON_HAVEiii", void, DrawWeaponTagBoard, (int a0, int a1, int a2, int a3, int a4, int a5))
    {
        Frame<0xe0> frame;
        int column = int8_t(wepMenu().column);
        int i = 0;
        int i2 = 0;
        uint32_t n = 1;
        uint32_t n2 = 0;
        while (turn(i2 < 3))
        {
            int n3 = 128;
            if (column == i)
            {
                if (n2)
                    i = column;
                else
                {
                    i = 2;
                    n = -1;
                    n2 = 1;
                }
            }
            if (int16_t(wepMenu().screen) == 2 && i != 1)
                n3 = 64;
            int n4 = i * 17;
            Pointer<IntRect>(frame + 0xd0)->x = 0;
            Member(IntRect, y, frame + 0xd4) = n4 * 10;
            Member(IntRect, w, frame + 0xd8) = Float(Float::raw(0xd4)).bits;
            Member(IntRect, h, frame + 0xdc) = Float(Float::raw(0xaa)).bits;
            Pointer<IntRect>(frame + 0xc0)->x = a0;
            Member(IntRect, y, frame + 0xc4) = a1;
            Member(IntRect, w, frame + 0xc8) = Float(Float::raw(0xd4)).bits;
            Member(IntRect, h, frame + 0xcc) = Float(Float::raw(0xaa)).bits;
            int n5 = n3 & 255;
            DrawMenu2DSprite2(world().wepStatusTexture, frame + 0xc0, frame + 0xd0, n5, n5, n5, a5);
            i += int(n);
            i2++;
        }
        if (!a2)
            return;
        if (column == 2)
        {
            DrawWeaponVsMonster(a0, a1, a2, a3, a4, a5);
            return;
        }
        if (column == 1)
        {
            DrawWeaponElemTag(a0, a1, a2, a3, a4, a5);
            return;
        }
        if (column)
            return;
        DrawWeaponStatusTag(a0, a1, a2, a3, a4, a5);
    }

    // void DrawWepHole(int, int, WEAPON_HAVE *, int, int): the weapon's attachment slots drawn.
    DC_FUNCTION(0x20b2e0, "DrawWepHole__FiiP11WEAPON_HAVEii", void, DrawWepHole, (int a0, int a1, Pointer<WeaponHave> a2, int a3, int a4))
    {
        Frame<0xf0> frame;
        World &w = world();
        if (a0 < 10)
            return;
        if (a0 >= 621)
            return;
        if (!a2)
            return;
        int weaponData = GetWeaponData(int16_t(a2->weaponId));
        int n = frame + 0xe0;
        int color2B = wepHoleColors().color2B;
        *Pointer<uint64_t>(n) = *Pointer<uint64_t>(0x293948);
        *Pointer<uint8_t>(n + 8) = color2B;
        int fptosi2 = fptosi(Float(a0) + 10.0f);
        int i = 0;
        int n5;
        for (;;)
        {
            if (i >= 6)
                return;
            loopTurned();
            Pointer<WeaponData> weaponData2(i + weaponData);
            int n2 = weaponData2.address + 11;
            if (int8_t(weaponData2->slots[0]) - 1 < 0)
                return;
            if (int8_t(*Pointer<uint8_t>(i + a2.address + 232)) == 3)
            {
                Pointer<IntRect>(frame + 0xb0)->x = Float(Float::raw(0xd4)).bits;
                Member(IntRect, y, frame + 0xb4) = Float(Float::raw(0x134)).bits;
                Member(IntRect, w, frame + 0xb8) = Float(Float::raw(0x1a)).bits;
                Member(IntRect, h, frame + 0xbc) = Float(Float::raw(0xd)).bits;
                Pointer<IntRect>(frame + 0xa0)->x = fptosi2 + 8;
                Member(IntRect, y, frame + 0xa4) = a1 + 16;
                Member(IntRect, w, frame + 0xa8) = fptosi(26.0f);
                Member(IntRect, h, frame + 0xac) = fptosi(12.0f);
                DrawMenu2DSprite(w.wepStatusTexture, frame + 0xa0, frame + 0xb0, a4);
            }
            int n3 = 224;
            int n4 = 0;
            if (int16_t(Pointer<AttachList>((i << 5) + a2.address + 40)->itemId) > 0)
            {
                n3 = 266;
                n4 = 1;
            }
            Pointer<IntRect>(frame + 0x90)->x = Float(Float::raw(0xd4)).bits;
            Member(IntRect, y, frame + 0x94) = n3;
            Member(IntRect, w, frame + 0x98) = Float(Float::raw(0x2a)).bits;
            Member(IntRect, h, frame + 0x9c) = Float(Float::raw(0x2a)).bits;
            Pointer<IntRect>(frame + 0xc0)->x = fptosi2 + 1;
            Member(IntRect, y, frame + 0xc4) = a1 + 2;
            Member(IntRect, w, frame + 0xc8) = Float(Float::raw(0x2a)).bits;
            Member(IntRect, h, frame + 0xcc) = Float(Float::raw(0x29)).bits;
            DrawMenu2DSprite2(w.wepStatusTexture, frame + 0xc0, frame + 0x90, 0, 0, 0, (a4 * 80) >> 7);
            if (int8_t(Element(WeaponData, slots, uint32_t(n2))) != 2)
                n5 = frame + 0xe0;
            else
            {
                n5 = frame + 0xe3;
                if (n4)
                    n5 = frame + 0xe6;
            }
            Pointer<IntRect>(frame + 0xd0)->x = fptosi2;
            Member(IntRect, y, frame + 0xd4) = a1 + 1;
            Member(IntRect, w, frame + 0xd8) = Float(Float::raw(0x2a)).bits;
            Member(IntRect, h, frame + 0xdc) = Float(Float::raw(0x29)).bits;
            DrawMenu2DSprite2(w.wepStatusTexture, frame + 0xd0, frame + 0x90, *Pointer<uint8_t>(n5), *Pointer<uint8_t>(n5 + 1), *Pointer<uint8_t>(n5 + 2), a4);
            fptosi2 += 42;
            i++;
        }
    }

    // int WeaponDataChangeByRGate(WEAPON_HAVE *, int): a weapon's data changed by the gate; 1 when it changed.
    DC_FUNCTION(0x20fce0, "WeaponDataChangeByRGate__FP11WEAPON_HAVEi", void, WeaponDataChangeByRGate, (Pointer<WeaponHave> a0, int a1))
    {
        World &w = world();
        if (!a0)
            return;
        int n = 0;
        int i;
        for (i = 0; turn(i < 6); i++)
        {
            if (int16_t(a0->weaponId) == *Pointer<uint32_t>((i << 2) + 0x293960))
                n = 1;
        }
        if (uint32_t(a1) >= 6)
            printf(int(0x29e2c8), a1, i);
        else
        {
            jumpTable();
            switch (a1)
            {
            case 0:
                printf(int(0x29e200), a1, i);
                if (n == 1)
                    printf(int(0x29e210));
                else
                    a0->abs = GetWeaponMaxExp(a0);
                break;
            case 1:
                if (IsDefaultWeapon(int16_t(a0->weaponId)) >= 0)
                    printf(int(0x29e230), a1, i);
                else
                {
                    int rand2 = rand();
                    int i2 = rand2 & 3;
                    if (rand2 < 0 && i2)
                        i2 -= 4;
                    int n2 = rand() % 3 + 2;
                    if (i2 == 3)
                    {
                        a0->magic -= n2;
                        if (int16_t(a0->magic) < 0)
                            a0->magic = 0;
                    }
                    else if (i2 == 2)
                    {
                        a0->speed -= n2;
                        if (int16_t(a0->speed) < 0)
                            a0->speed = 0;
                    }
                    else if (i2 != 1)
                    {
                        if (!i2)
                        {
                            a0->attack -= n2;
                            if (int16_t(a0->attack) <= 0)
                                a0->attack = 1;
                        }
                    }
                    else
                    {
                        a0->endurance -= n2;
                        if (int16_t(a0->endurance) < 0)
                            a0->endurance = 0;
                    }
                    LocalWeaponDataChange(a0.address + 23, 5, 2, 3);
                    LocalWeaponDataChange(a0.address + 28, 3, 2, 2);
                    LocalWeaponDataChange(a0.address + 31, 3, 2, 2);
                    LocalWeaponDataChange(a0.address + 34, 4, 2, 2);
                }
                break;
            case 2:
                if (IsDefaultWeapon(int16_t(a0->weaponId)) >= 0)
                    printf(int(0x29e240), int(int16_t(a0->weaponId)), i);
                else
                {
                    int n3 = rand() % 3 + 3;
                    a0->maxWhp += n3;
                    if (int16_t(a0->maxWhp) >= 100)
                        a0->maxWhp = 99;
                    printf(int(0x29e260), n3);
                    printf(int(0x29e270), int(int16_t(a0->maxWhp)));
                }
                break;
            case 3:
                if (IsDefaultWeapon(int16_t(a0->weaponId)) < 0)
                {
                    int n4 = rand() % 3 + 3;
                    a0->maxWhp -= n4;
                    Float f = Float(int16_t(a0->maxWhp));
                    if (f < asFloat(a0->whp))
                        a0->whp = f.bits;
                    if (int16_t(a0->maxWhp) <= 0)
                        a0->maxWhp = 1;
                    printf(int(0x29e290), n4);
                    printf(int(0x29e270), int(int16_t(a0->maxWhp)));
                }
                break;
            case 4:
                printf(int(0x29e2a0), a1, i);
                if (n == 1)
                {
                    Pointer<CDngStatusData> dunStatus(w.dunStatus);
                    if (dunStatus)
                    {
                        int chara = int8_t(dunStatus->chara);
                        EquipWeaponFrame(0x1ea5230, chara, w.dunWeaponFlag);
                        if (chara == 5)
                        {
                            w.dunShotEffect = 0x1e97bc0;
                            btActStatus().weaponEffectKind = 0;
                        }
                        int dunStatus2 = w.dunStatus;
                        int weaponSlots = int8_t(Pointer<CDngStatusData>(chara + dunStatus2)->weaponSlots[0]);
                        MenuWeaponSpSet(0x1ea4080, dunStatus2 + chara * 2728 + 17676 + weaponSlots * 248);
                        printf(int(0x29e2b0));
                    }
                }
                else
                    a0->whp = Float(int16_t(a0->maxWhp)).bits;
                break;
            default:
            {
                Float f2 = asFloat(a0->whp) / 4.0f;
                a0->whp = f2.bits;
                if (f2 < 1.0f)
                    a0->whp = Float(1.0f).bits;
                break;
            }
            }
        }
    }

    // WEAPON_HAVE *GetNowSelectWeapon(): the weapon selected now (in menuUserStatus).
    DC_FUNCTION(0x1f3f00, "GetNowSelectWeapon__Fv", int, GetNowSelectWeapon, ())
    {
        int weaponSlot = int8_t(wepMenu().weaponSlot);
        return world().menuUserStatus + int8_t(wepMenu().character) * 2728 + 17676 + weaponSlot * 248;
    }

    // void DrawNowEquipWeaponMark(int, int, int, int, int): the equipped weapon's mark drawn.
    DC_FUNCTION(0x22f9d0, "DrawNowEquipWeaponMark__Fiiiii", void, DrawNowEquipWeaponMark, (int a0, int a1, int a2, int a3, int a4))
    {
        Frame<0x80> frame;
        World &w = world();
        Member(ArgSpills, r5, frame + 0x74) = a1;
        Pointer<MenuClipV>(frame + 0x78)->v = 192;
        Pointer<MenuClipHeight>(frame + 0x7c)->height = 40;
        MenuTextureClip(frame + 0x74, frame + 0x78, frame + 0x7c, a2, a3);
        int r5 = Member(ArgSpills, r5, frame + 0x74);
        if (int(r5 + Pointer<MenuClipHeight>(frame + 0x7c)->height) < a2)
            return;
        if (r5 >= a3)
            return;
        MenuTextureReload(int16_t(Pointer<CTexture>(w.perBrdTexture)->group));
        int height = Pointer<MenuClipHeight>(frame + 0x7c)->height;
        int v = Pointer<MenuClipV>(frame + 0x78)->v;
        Pointer<IntRect>(frame + 0x60)->x = Float(Float::raw(0x114)).bits;
        Member(IntRect, y, frame + 0x64) = v;
        Member(IntRect, w, frame + 0x68) = Float(Float::raw(0x28)).bits;
        Member(IntRect, h, frame + 0x6c) = height;
        int r52 = Member(ArgSpills, r5, frame + 0x74);
        Pointer<IntRect>(frame + 0x50)->x = a0;
        Member(IntRect, y, frame + 0x54) = r52;
        Member(IntRect, w, frame + 0x58) = Float(Float::raw(0x28)).bits;
        Member(IntRect, h, frame + 0x5c) = height;
        DrawMenu2DSprite(w.perBrdTexture, frame + 0x50, frame + 0x60, a4);
    }

    // void WeaponAllValueSet(WEAPON_HAVE *, WEAPON_HAVE *, int): a weapon's values (its attack, endurance and
    // attributes) set from another's and its attachments.
    DC_FUNCTION(0x225b60, "WeaponAllValueSet__FP11WEAPON_HAVEP11WEAPON_HAVEi", void, WeaponAllValueSet, (Pointer<WeaponHave> a0, Pointer<WeaponHave> a1, int a2))
    {
        Frame<0xd0> frame;
        Pointer<WeaponData> weaponData(GetWeaponData(int16_t(a0->weaponId)));
        if (!weaponData)
            return;
        int n = a0.address + 40;
        memset(frame + 0xa0, 0, 32);
        Float nowWeaponRate = GetNowWeaponRate(a0);
        if (a2)
            nowWeaponRate = 1.0f;
        int statusFlags = int16_t(a0->statusFlags);
        memcpy(a1.address, a0.address, 248);
        for (int i = 0; turn(i < GetWeaponHoleNum(int16_t(a0->weaponId))); i++)
        {
            if (int8_t(Pointer<WeaponData>(i + weaponData.address)->slots[0]) <= 0)
                break;
            Float f = 1.0f;
            if (int8_t(Pointer<WeaponHave>(i + a0.address)->attachBytes[0]) == 3)
                f = 2.0f;
            Pointer<AttachList> attachList(n + (i << 5));
            PlusAttachmentVolume(frame + 0xa0, attachList, f);
            if (int16_t(attachList->itemId) == 90)
            {
                int statusFlags2 = int16_t(attachList->statusFlags);
                if (statusFlags2 && statusFlags2 != 1)
                    statusFlags = statusFlags | statusFlags2;
            }
        }
        a1->statusFlags = CheckWeaponOptionStatus(statusFlags);
        *Pointer<Quad>(frame + 0xc0) = *Pointer<Quad>(0x294170);
        Member(WeaponAllValueSetFrame, maxima[0], frame + 0xc0) = int16_t(weaponData->attackMax);
        Member(WeaponAllValueSetFrame, maxima[3], frame + 0xcc) = int16_t(weaponData->magicMax);
        Member(WeaponAllValueSetFrame, maxima[0], frame + 0xc0) = fptosi(Float(int(Member(WeaponAllValueSetFrame, maxima[0], frame + 0xc0))) * nowWeaponRate);
        int n2 = frame + 0xcc;
        Member(WeaponAllValueSetFrame, maxima[3], uint32_t(n2)) = fptosi(Float(int(Member(WeaponAllValueSetFrame, maxima[3], uint32_t(n2)))) * nowWeaponRate);
        int fptosi2 = fptosi(Float(int16_t(a1->attack) + int16_t(Member(WeaponAllValueSetFrame, sum.values[0], frame + 0xa8))) * nowWeaponRate);
        if (int(Member(WeaponAllValueSetFrame, maxima[0], frame + 0xc0)) < fptosi2)
            a1->attack = Member(WeaponAllValueSetFrame, maxima[0], frame + 0xc0);
        else
            a1->attack = fptosi2;
        int fptosi3 = fptosi(Float(int16_t(a1->endurance) + int16_t(Member(WeaponAllValueSetFrame, sum.values[1], frame + 0xaa))) * nowWeaponRate);
        int n3 = frame + 0xc4;
        if (int(Member(WeaponAllValueSetFrame, maxima[1], uint32_t(n3))) < fptosi3)
            a1->endurance = *Pointer<uint16_t>(n3);
        else
            a1->endurance = fptosi3;
        int fptosi4 = fptosi(Float(int16_t(a1->speed) + int16_t(Member(WeaponAllValueSetFrame, sum.values[2], frame + 0xac))) * nowWeaponRate);
        int n4 = frame + 0xc8;
        if (fptosi4 >= int(Member(WeaponAllValueSetFrame, maxima[2], uint32_t(n4))))
            a1->speed = *Pointer<uint16_t>(n4);
        else
            a1->speed = fptosi4;
        int fptosi5 = fptosi(Float(int16_t(a1->magic) + int16_t(Member(WeaponAllValueSetFrame, sum.values[3], frame + 0xae))) * nowWeaponRate);
        if (int(Member(WeaponAllValueSetFrame, maxima[3], uint32_t(n2))) < fptosi5)
            a1->magic = *Pointer<uint16_t>(n2);
        else
            a1->magic = fptosi5;
        for (int i2 = 0; turn(i2 < 5); i2++)
        {
            Pointer<WeaponHave> weaponHave(i2 + a1.address);
            int n5 = weaponHave.address + 23;
            int fptosi6 = fptosi(Float(int8_t(weaponHave->elementValues[0]) + int8_t(Pointer<WeaponAllValueSetFrame>(i2 + (frame + 0))->sum.elements[0])) * nowWeaponRate);
            if (fptosi6 >= 99)
                Element(WeaponHave, elementValues, uint32_t(n5)) = 99;
            else
                Element(WeaponHave, elementValues, uint32_t(n5)) = fptosi6;
        }
        int i3 = 0;
        for (;;)
        {
            if (i3 >= 10)
                return;
            loopTurned();
            Pointer<WeaponHave> weaponHave2(i3 + a1.address);
            int n6 = weaponHave2.address + 28;
            int fptosi7 = fptosi(Float(int8_t(weaponHave2->vsValues[0]) + int8_t(Pointer<WeaponAllValueSetFrame>(i3 + (frame + 0))->sum.vsValues[0])) * nowWeaponRate);
            if (fptosi7 >= 99)
                Element(WeaponHave, vsValues, uint32_t(n6)) = 99;
            else
                Element(WeaponHave, vsValues, uint32_t(n6)) = fptosi7;
            i3++;
        }
    }

    // void WeaponOptionStatusDraw(WEAPON_HAVE *, int, int, int): a weapon's status page drawn (its values and bars).
    DC_FUNCTION(0x20f7f0, "WeaponOptionStatusDraw__FP11WEAPON_HAVEiii", void, WeaponOptionStatusDraw, (Pointer<WeaponHave> a0, int a1, int a2, int a3))
    {
        Frame<0xc0> frame;
        int i = a1;
        int i2 = a2;
        int statusFlags = int16_t(a0->statusFlags);
        for (int i3 = 0; turn(i3 < 6); i3++)
        {
            int statusFlags2 = int16_t(Member(AttachList, statusFlags, uint32_t(a0.address + (i3 << 5) + 44)));
            if (statusFlags2 && statusFlags2 != 1)
                statusFlags = statusFlags | statusFlags2;
        }
        int weaponOptionStatus = CheckWeaponOptionStatus(statusFlags);
        int texture2 = CTextureManager_GetTexture2(0x1c75870, 0x29e1c8, -1);
        if (!texture2)
            return;
        int i4 = 0;
        Pointer<IntRect>(frame + 0xa0)->x = Float(Float::raw(0xec)).bits;
        Member(IntRect, y, frame + 0xa4) = Float(Float::raw(0x50)).bits;
        Member(IntRect, w, frame + 0xa8) = Float(Float::raw(0x14)).bits;
        int n = frame + 0xac;
        Member(IntRect, h, uint32_t(n)) = Float(Float::raw(0x14)).bits;
        int i5 = 1;
        for (;;)
        {
            if (i5 >= 14)
                return;
            loopTurned();
            if (i5 == 8)
                Pointer<IntRect>(frame + 0xa0)->x -= Member(IntRect, w, frame + 0xa8);
            if (weaponOptionStatus & (1 << (i5 & 31)))
            {
                int i6 = i5;
                if (i5 >= 8)
                    i6 = i5 - 7;
                if (i5 == 8 && i6 == 1)
                    i6++;
                if (i5 == 9 && i6 == 2)
                    i6--;
                Member(IntRect, y, frame + 0xa4) = Member(IntRect, h, uint32_t(n)) * (i6 - 1) + 80;
                Pointer<IntRect>(frame + 0xb0)->x = i;
                Member(IntRect, y, frame + 0xb4) = i2;
                Member(IntRect, w, frame + 0xb8) = Float(Float::raw(0x14)).bits;
                Member(IntRect, h, frame + 0xbc) = Float(Float::raw(0x15)).bits;
                DrawMenu2DSprite(texture2, frame + 0xb0, frame + 0xa0, a3);
                i += int(Member(IntRect, w, frame + 0xa8));
                i4++;
                if (i4 == 5)
                {
                    i = a1;
                    i2 += int(Member(IntRect, h, uint32_t(n)));
                }
            }
            i5++;
        }
    }

    // void WeaponStarDraw(int, int, WEAPON_HAVE *, int): a weapon's stars drawn.
    DC_FUNCTION(0x20fa20, "WeaponStarDraw__FiiP11WEAPON_HAVEi", void, WeaponStarDraw, (int a0, int a1, Pointer<WeaponHave> a2, int a3))
    {
        Frame<0xe0> frame;
        if (!a2)
            return;
        int texture2 = CTextureManager_GetTexture2(0x1c75870, 0x29e1d8, -1);
        int starTotal = a2->starTotal;
        if (starTotal >= 50)
            starTotal = 49;
        int i = a0 + 76;
        Pointer<IntRect>(frame + 0xa0)->x = Float(Float::raw(0x108)).bits;
        Member(IntRect, y, frame + 0xa4) = Float(Float::raw(0x176)).bits;
        int n = frame + 0xa8;
        Member(IntRect, w, uint32_t(n)) = Float(Float::raw(0x18)).bits;
        int n2 = frame + 0xac;
        Member(IntRect, h, uint32_t(n2)) = Float(Float::raw(0x18)).bits;
        int i2 = 0;
        while (turn(i2 < starTotal / 10))
        {
            Pointer<IntRect>(frame + 0xb0)->x = i;
            Member(IntRect, y, frame + 0xb4) = a1;
            Member(IntRect, w, frame + 0xb8) = Member(IntRect, w, uint32_t(n));
            Member(IntRect, h, frame + 0xbc) = Member(IntRect, h, uint32_t(n2));
            DrawMenu2DSprite(texture2, frame + 0xb0, frame + 0xa0, a3);
            i2++;
            i += int(Member(IntRect, w, uint32_t(n)));
        }
        int i3 = a0 - 6;
        int i4 = 0;
        for (;;)
        {
            if (i4 >= starTotal % 10)
                return;
            loopTurned();
            Pointer<IntRect>(frame + 0xd0)->x = Float(Float::raw(0x10a)).bits;
            Member(IntRect, y, frame + 0xd4) = Float(Float::raw(0x162)).bits;
            Member(IntRect, w, frame + 0xd8) = Float(Float::raw(0x14)).bits;
            Member(IntRect, h, frame + 0xdc) = Float(Float::raw(0x14)).bits;
            Pointer<IntRect>(frame + 0xc0)->x = i3;
            Member(IntRect, y, frame + 0xc4) = a1 + 22;
            Member(IntRect, w, frame + 0xc8) = Float(Float::raw(0x14)).bits;
            Member(IntRect, h, frame + 0xcc) = Float(Float::raw(0x14)).bits;
            DrawMenu2DSprite(texture2, frame + 0xc0, frame + 0xd0, a3);
            i4++;
            i3 += 20;
        }
    }

    // void MenuWeaponSpSet(CCharacter *, WEAPON_HAVE *): a weapon's special effect set on the menu's character.
    DC_FUNCTION(0x20cf30, "MenuWeaponSpSet__FP10CCharacterP11WEAPON_HAVE", void, MenuWeaponSpSet, (Pointer<CCharacter> a0, Pointer<WeaponHave> a1))
    {
        if (!a0)
            return;
        if (!a1)
            return;
        if (int16_t(a1->weaponId) != 272)
            return;
        Pointer<CFrame> frame2(CFrame_SearchFrame(a0->rootFrame, 0x29dd98));
        Pointer<CFrame> frame3(CFrame_SearchFrame(a0->rootFrame, 0x29dda0));
        if (!frame2)
            return;
        if (!frame3)
            return;
        uint64_t fptodp2 = fptodp(asFloat(a1->whp));
        uint64_t litodp2 = litodp(int16_t(a1->maxWhp));
        int n;
        int n2;
        if (game_dpfle(fptodp2, dpmul(*Pointer<uint64_t>(0x2a1818), litodp2)))
        {
            n = 1;
            n2 = 2;
        }
        else
        {
            n = 2;
            n2 = 1;
        }
        frame2->attr.drawFlags = n2;
        frame3->attr.drawFlags = n;
    }

    // float GetNowWeaponRate(WEAPON_HAVE *): a weapon's level-up rate (its ABS against its threshold).
    DC_FUNCTION(0x20cdd0, "GetNowWeaponRate__FP11WEAPON_HAVE", Float, GetNowWeaponRate, (Pointer<WeaponHave> a0))
    {
        if (!a0)
            return Float(1.0f);
        if (int16_t(a0->weaponId) != 272)
            return Float(1.0f);
        if (asFloat(a0->whp) <= asFloat(*Pointer<uint32_t>(0x2a188c)) * Float(int16_t(a0->maxWhp)))
            return Float(1.5f);
        return Float(1.0f);
    }

    // int GetWeaponMsgNo(WEAPON_HAVE *): a weapon's message number.
    DC_FUNCTION(0x22a7e0, "GetWeaponMsgNo__FP11WEAPON_HAVE", int, GetWeaponMsgNo, (Pointer<WeaponHave> a0))
    {
        if (!a0)
            return 0;
        int weaponId = int16_t(a0->weaponId);
        if (weaponId < 257)
            return 999;
        Pointer<ItemInfo> commonItemInfo(GetCommonItemInfo(weaponId));
        return int16_t(commonItemInfo->message) + 100;
    }

    // int GetWeaponMaxExp(WEAPON_HAVE *): the ABS a weapon needs to level up (the cheats' weapon level-up calls it).
    DC_FUNCTION(0x232080, "GetWeaponMaxExp__FP11WEAPON_HAVE", int, GetWeaponMaxExp, (Pointer<WeaponHave> a0))
    {
        if (!a0)
            return 0;
        Pointer<WeaponData> weaponData(GetWeaponData(int16_t(a0->weaponId)));
        if (!weaponData)
            return 1;
        int expBase = int8_t(uint8_t(weaponData->expBase));
        for (int i = 0; turn(i < int16_t(a0->level)); i++)
            expBase += int16_t(weaponData->expPerLevel);
        if (expBase >= 1000)
            expBase = 999;
        if (expBase <= 0)
            expBase = 99;
        return expBase;
    }

    // FishRecordViewDraw(): it calls setbilinear, FrameImageDraw, FishImageIconDraw, FishRecordViewBoard.
    DC_FUNCTION(0x1f3c40, "FishRecordViewDraw__Fv", void, FishRecordViewDraw, ())
    {
        World &w = world();
        setbilinear(0);
        int n = 64;
        int n2 = 128;
        int state = w.fishRecord.state;
        if (state != 1)
        {
            if (!state)
            {
                int frames = w.fishRecord.frames;
                n = 128 - (frames << 1);
                n2 = frames << 2;
            }
        }
        else
        {
            int frames2 = w.fishRecord.frames;
            n = (frames2 << 1) + 64;
            n2 = 128 - (frames2 << 2);
        }
        if (n >= 129)
            n = 128;
        if (n < 64)
            n = 64;
        if (n2 >= 129)
            n2 = 128;
        if (n2 < 0)
            n2 = 0;
        FrameImageDraw(n, 128);
        if (!w.fishRecord.texturesEntered)
            return;
        FishImageIconDraw(80, 50, 268, n2);
        FishRecordViewBoard(156, 106, n2);
        setbilinear(1);
    }

    // FishRecordViewLoop(): it calls FishRecordViewKey, FishRecordViewDraw.
    DC_FUNCTION(0x1f3d60, "FishRecordViewLoop__Fv", int, FishRecordViewLoop, ())
    {
        int fishRecordViewKey = FishRecordViewKey();
        FishRecordViewDraw();
        return fishRecordViewKey;
    }

    // GetDefaultWeaponNo(int): a leaf (no calls).
    DC_FUNCTION(0x1f3da0, "GetDefaultWeaponNo__Fi", int, GetDefaultWeaponNo, (int a0))
    {
        return int16_t(*Pointer<uint16_t>((a0 << 1) + 0x292b98));
    }

    // IsDefaultWeapon(int): it calls GetDefaultWeaponNo.
    DC_FUNCTION(0x1f3dc0, "IsDefaultWeapon__Fi", int, IsDefaultWeapon, (int a0))
    {
        int i = 0;
        for (;;)
        {
            if (i >= 6)
                return -1;
            loopTurned();
            int defaultWeaponNo = GetDefaultWeaponNo(i);
            if (defaultWeaponNo == a0 || defaultWeaponNo + 1 == a0)
                return i;
            i++;
        }
    }

    // SetNowEquipWeaponDataForMsg(int, int): a leaf (no calls).
    DC_FUNCTION(0x1f3e50, "SetNowEquipWeaponDataForMsg__Fii", void, SetNowEquipWeaponDataForMsg, (int a0, int a1))
    {
        itemMenuMode().nowEquipKind = a0;
        itemMenuMode().nowEquipNumber = a1;
    }

    // GetNowEquipWeaponDataForMsg(int &, int &): it calls GetCommonItemInfo.
    DC_FUNCTION(0x1f3e70, "GetNowEquipWeaponDataForMsg__FRiRi", int, GetNowEquipWeaponDataForMsg, (int a0, int a1))
    {
        Pointer<ItemInfo> commonItemInfo(GetCommonItemInfo(int16_t(itemMenuMode().nowEquipKind)));
        if (commonItemInfo)
            *Pointer<uint32_t>(a0) = int16_t(commonItemInfo->message);
        else
            *Pointer<uint32_t>(a0) = 0;
        *Pointer<uint32_t>(a1) = int16_t(itemMenuMode().nowEquipNumber);
        return commonItemInfo.address;
    }

    // GetGradationColorInfo2(int): a leaf (no calls).
    DC_FUNCTION(0x1f3ee0, "GetGradationColorInfo2__Fi", int, GetGradationColorInfo2, (int a0))
    {
        return (a0 << 4) + 0x292cb0;
    }

    // GetWeaponNamePutX(int, int): a leaf (no calls).
    DC_FUNCTION(0x1f96c0, "GetWeaponNamePutX__Fii", int, GetWeaponNamePutX, (int a0, int a1))
    {
        return a0 - (a1 >> 1);
    }

    // DrawWeaponStatusWaku(int, int, int, int): it calls DrawMenuSideGradation.
    DC_FUNCTION(0x1f9e40, "DrawWeaponStatusWaku__Fiiii", void, DrawWeaponStatusWaku, (int a0, int a1, int a2, int a3))
    {
        Frame<0x30> frame;
        *Pointer<Quad>(frame + 0x10) = *Pointer<Quad>(0x293080);
        Pointer<IntRect>(frame + 0x20)->x = a0 - 1;
        Member(IntRect, y, frame + 0x24) = a1 - 1;
        Member(IntRect, w, frame + 0x28) = a2 + 2;
        Member(IntRect, h, frame + 0x2c) = Float(Float::raw(0xa)).bits;
        int n = (a3 << 3) + (frame + 0) + 16;
        DrawMenuSideGradation(frame + 0x20, n, n + 4);
    }

    // DrawWeaponVsMonster(int, int, WEAPON_HAVE *, int, int, int): it calls GetWeaponData, GetWeaponAttachStatusUp,
    // GetNowWeaponRate, fptosi, DrawWeaponStatusWaku, WepStatusVolumeDraw, DrawLimmitMax.
    DC_FUNCTION(0x1faca0, "DrawWeaponVsMonster__FiiP11WEAPON_HAVEiii", void, DrawWeaponVsMonster, (int a0, int a1, int a2, int a3, int a4, int a5))
    {
        Frame<0x150> frame;
        Member(ArgSpills, r9, frame + 0xcc) = a5;
        Pointer<WeaponData> weaponData(nullptr);
        if (a3 == 1)
            weaponData = Pointer<WeaponData>(GetWeaponData(a4));
        Member(DrawWeaponVsMonsterFrame, firstRowY, frame + 0xb0) = a1 + 48;
        *Pointer<Quad>(frame + 0xd0) = *Pointer<Quad>(0x293160);
        Pointer<ScreenRect>(frame + 0xd0)->x = a0 + 34;
        int n = frame + 0xd4;
        Member(ScreenRect, y, uint32_t(n)) = Member(DrawWeaponVsMonsterFrame, firstRowY, frame + 0xb0);
        int n2 = frame + 0x140;
        Float base = asFloat(wepVsMonsterBarValues().base);
        *Pointer<uint64_t>(n2) = *Pointer<uint64_t>(0x293170);
        Member(DrawWeaponVsMonsterFrame, barBase, uint32_t(n2 + 8)) = base.bits;
        int i = 0x293180;
        int i2 = frame + 0xe0;
        int i3 = 2;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            i += 16;
            i3--;
            *Pointer<Quad>(i2) = quad;
            i2 += 16;
        } while (turn(i3 > 0));
        *Pointer<uint64_t>(i2) = *Pointer<uint64_t>(i);
        int i4 = 0x2931b0;
        int i5 = frame + 0x110;
        int i6 = 2;
        do
        {
            Quad quad2 = *Pointer<Quad>(i4);
            i4 += 16;
            i6--;
            *Pointer<Quad>(i5) = quad2;
            i5 += 16;
        } while (turn(i6 > 0));
        *Pointer<uint64_t>(i5) = *Pointer<uint64_t>(i4);
        if (!a3)
        {
            for (int i7 = 0; turn(i7 < 10); i7++)
                Pointer<DrawWeaponVsMonsterFrame>(frame + 0)->attachUps[i7] = GetWeaponAttachStatusUp(a2, i7 + 14);
        }
        if (a3 == 1)
        {
            for (int i8 = 0; turn(i8 < 10); i8++)
                Pointer<DrawWeaponVsMonsterFrame>(frame + 0)->dataValues[i8] = int16_t(weaponData->vsValues[i8]);
        }
        Float nowWeaponRate = GetNowWeaponRate(a2);
        int i9 = 0;
        for (;;)
        {
            if (i9 >= 10)
                return;
            loopTurned();
            int n3 = 0;
            Pointer<WeaponHave> weaponHave(i9 + a2);
            int n4 = weaponHave.address + 28;
            int n5 = i9 << 2;
            int n6 = frame + 0x144;
            Member(DrawWeaponVsMonsterFrame, barValue, uint32_t(n6)) = int8_t(weaponHave->vsValues[0]) + Pointer<DrawWeaponVsMonsterFrame>(n5 + (frame + 0))->attachUps[0];
            Member(DrawWeaponVsMonsterFrame, barValue, uint32_t(n6)) = fptosi(Float(int(Member(DrawWeaponVsMonsterFrame, barValue, uint32_t(n6)))) * nowWeaponRate);
            if (int(Member(DrawWeaponVsMonsterFrame, barValue, uint32_t(n6))) >= 99)
            {
                n3 = 1;
                Member(DrawWeaponVsMonsterFrame, barValue, uint32_t(n6)) = 99;
            }
            int n7 = frame + 0x148;
            Member(DrawWeaponVsMonsterFrame, barBase, uint32_t(n7)) = int8_t(Element(WeaponHave, vsValues, uint32_t(n4)));
            if (int(Member(DrawWeaponVsMonsterFrame, barBase, uint32_t(n7))) >= 99)
                Member(DrawWeaponVsMonsterFrame, barBase, uint32_t(n7)) = Float(Float::raw(0x63)).bits;
            Float f = Float(int(Member(DrawWeaponVsMonsterFrame, barValue, uint32_t(n6)) << 6)) / Float(int(Member(DrawWeaponVsMonsterFrame, barMax, frame + 0x140)));
            fptosi(f);
            int fptosi2 = fptosi(f);
            DrawWeaponStatusWaku(Pointer<ScreenRect>(frame + 0xd0)->x, Member(ScreenRect, y, uint32_t(n)), fptosi2, n3);
            WepStatusVolumeDraw(frame + 0xd0, 64, frame + 0x140, i9 + 12, Member(ArgSpills, r9, frame + 0xcc), a3, Pointer<DrawWeaponVsMonsterFrame>(n5 + (frame + 0))->dataValues[0] - int8_t(Element(WeaponHave, vsValues, uint32_t(n4))));
            if (n3)
                DrawLimmitMax(Pointer<ScreenRect>(frame + 0xd0)->x + 30, Member(ScreenRect, y, uint32_t(n)) + 4, 128);
            Member(ScreenRect, y, uint32_t(n)) += 24;
            if (i9 == 4)
            {
                Pointer<ScreenRect>(frame + 0xd0)->x = a0 + 138;
                Member(ScreenRect, y, uint32_t(n)) = Member(DrawWeaponVsMonsterFrame, firstRowY, frame + 0xb0);
            }
            i9++;
        }
    }

    // EnableWeaponElemNone(int): it calls WhoIsWeaponEquip.
    DC_FUNCTION(0x1fbfd0, "EnableWeaponElemNone__Fi", int, EnableWeaponElemNone, (int a0))
    {
        if (WhoIsWeaponEquip(a0) == 3)
            return 1;
        if (uint32_t(a0 - 368) >= 2 && a0 != 371 && a0 != 373)
            return 0;
        return 2;
    }

    // WeaponMenuCheckElemValue(WEAPON_HAVE *, WEAPON_HAVE *): it calls EnableWeaponElemNone, SetWeaponElementStatus,
    // printf.
    DC_FUNCTION(0x1fc050, "WeaponMenuCheckElemValue__FP11WEAPON_HAVEP11WEAPON_HAVE", void, WeaponMenuCheckElemValue, (Pointer<WeaponHave> a0, int a1))
    {
        int element = int8_t(a0->element);
        if (element >= 0 && element < 5 && int8_t(*Pointer<uint8_t>(element + a1 + 23)) <= 0)
            a0->element = 5;
        if (int8_t(a0->element) == 5 && EnableWeaponElemNone(int16_t(a0->weaponId)))
            SetWeaponElementStatus(a0);
        printf(int(0x29d890), int(int8_t(a0->element)));
        printf(int(0x29d8b0), int(int8_t(*Pointer<uint8_t>(int8_t(a0->element) + a0.address + 23))));
    }

    // WeaponMenuKastumSelectUp(int, int): a leaf (no calls).
    DC_FUNCTION(0x1fde70, "WeaponMenuKastumSelectUp__Fii", int, WeaponMenuKastumSelectUp, (int a0, int a1))
    {
        if (!a0)
            a0 = 7;
        for (;;)
        {
            if (a0 < 4)
                return 3;
            loopTurned();
            if (a1 & (1 << ((a0 - 4) & 31)))
                return a0 - 1;
            a0--;
        }
    }

    // WeaponMenuKastumSelectDown(int, int): a leaf (no calls).
    DC_FUNCTION(0x1fded0, "WeaponMenuKastumSelectDown__Fii", int, WeaponMenuKastumSelectDown, (int a0, int a1))
    {
        for (;;)
        {
            if (a0 >= 7)
                return 0;
            loopTurned();
            if (a1 & (1 << ((a0 - 3) & 31)))
                return a0;
            a0++;
        }
    }

    // WeaponMenuActWepKey(): it calls CGamePad::Down, ComMenuSePlay, WepAttachHaveCancel.
    DC_FUNCTION(0x1ffa90, "WeaponMenuActWepKey__Fv", void, WeaponMenuActWepKey, ())
    {
        if (CGamePad_Down(0x1cbc540, 8192))
        {
            wepMenu().screen = 10;
            int boardScroll = wepMenu().boardScroll;
            wepMenu().boardCursor = boardScroll * 5 + 10;
            return;
        }
        if (CGamePad_Down(0x1cbc540, 16384))
        {
            wepMenu().screen = 11;
            wepMenu().row = 0;
            return;
        }
        if (!CGamePad_Down(0x1cbc540, 32))
            return;
        ComMenuSePlay(2);
        WepAttachHaveCancel();
    }

    // WeaponMenuTagKey(): it calls GetNowSelectWeapon, GetWeaponHoleNum, CGamePad::Down, ComMenuSePlay,
    // WeaponAllValueSet, WeaponMenuCheckEnableSetElem, WepAttachHaveCancel.
    DC_FUNCTION(0x1ffb60, "WeaponMenuTagKey__Fv", void, WeaponMenuTagKey, ())
    {
        Frame<0x130> frame;
        int n = 0;
        int n2 = frame + 0x128;
        int n3 = int16_t(*Pointer<uint16_t>(0x2a207c));
        *Pointer<uint32_t>(n2) = *Pointer<uint32_t>(0x2a2078);
        Member(WeaponMenuTagKeyFrame, columnRows[2], uint32_t(n2 + 4)) = n3;
        if (int8_t(wepMenu().row) < 0)
            wepMenu().row = 0;
        int n4 = (int8_t(wepMenu().column) << 1) + (frame + 0) + 296;
        if (int16_t(*Pointer<uint16_t>(n4)) < int8_t(wepMenu().row))
            wepMenu().row = *Pointer<uint8_t>(n4);
        Pointer<WeaponHave> nowSelectWeapon(GetNowSelectWeapon());
        GetWeaponHoleNum(int16_t(nowSelectWeapon->weaponId));
        int column = int8_t(wepMenu().column);
        if (column == 2)
        {
            if (CGamePad_Down(0x1cbc540, 4096))
            {
                n = 1;
                int row = int8_t(wepMenu().row);
                if (row % 5)
                    wepMenu().row = row - 1;
                else if (wepMenu().attachPicked)
                    wepMenu().screen = 9;
                else
                    wepMenu().screen = 8;
            }
            else if (CGamePad_Down(0x1cbc540, 16384))
            {
                n = 1;
                int row2 = int8_t(wepMenu().row);
                if (row2 % 5 != 4)
                    wepMenu().row = row2 + 1;
            }
            else if (CGamePad_Down(0x1cbc540, 32768))
            {
                n = 1;
                int row3 = int8_t(wepMenu().row);
                if (row3 >= 5)
                    wepMenu().row = row3 - 5;
            }
            else if (CGamePad_Down(0x1cbc540, 64))
            {
                n = 1;
                ComMenuSePlay(2);
            }
        }
        else if (column != 1)
        {
            if (!column)
            {
                if (CGamePad_Down(0x1cbc540, 4096))
                {
                    n = 1;
                    int row4 = int8_t(wepMenu().row);
                    if (row4 > 0)
                        wepMenu().row = row4 - 1;
                    else if (wepMenu().attachPicked)
                        wepMenu().screen = 9;
                    else
                        wepMenu().screen = 8;
                }
                else if (CGamePad_Down(0x1cbc540, 16384))
                {
                    n = 1;
                    int row5 = int8_t(wepMenu().row);
                    if (row5 < int16_t(Pointer<WeaponMenuTagKeyFrame>(frame + 0)->columnRows[int8_t(wepMenu().column)]))
                        wepMenu().row = row5 + 1;
                }
                else if (CGamePad_Down(0x1cbc540, 64))
                {
                    n = 1;
                    ComMenuSePlay(2);
                }
            }
        }
        else if (CGamePad_Down(0x1cbc540, 4096))
        {
            n = 1;
            int row6 = int8_t(wepMenu().row);
            if (row6 > 0)
                wepMenu().row = row6 - 1;
            else if (wepMenu().attachPicked)
                wepMenu().screen = 9;
            else
                wepMenu().screen = 8;
        }
        else if (CGamePad_Down(0x1cbc540, 16384))
        {
            n = 1;
            int row7 = int8_t(wepMenu().row);
            if (row7 < int16_t(Pointer<WeaponMenuTagKeyFrame>(frame + 0)->columnRows[int8_t(wepMenu().column)]))
                wepMenu().row = row7 + 1;
        }
        else if (CGamePad_Down(0x1cbc540, 64))
        {
            n = 1;
            int nowSelectWeapon2 = GetNowSelectWeapon();
            WeaponAllValueSet(nowSelectWeapon2, frame + 0x30, 0);
            if (WeaponMenuCheckEnableSetElem(nowSelectWeapon2, frame + 0x30, int8_t(wepMenu().row)))
                ComMenuSePlay(2);
            else
                ComMenuSePlay(1);
        }
        if (n)
            return;
        if (CGamePad_Down(0x1cbc540, 32))
        {
            ComMenuSePlay(2);
            WepAttachHaveCancel();
            return;
        }
        if (!CGamePad_Down(0x1cbc540, 8192))
            return;
        int column2 = int8_t(wepMenu().column);
        if (column2 == 1 || !column2)
        {
            wepMenu().screen = 10;
            int n5 = wepMenu().boardScroll + 2;
            wepMenu().boardCursor = n5 * 5;
            return;
        }
        if (column2 != 2)
            return;
        int row8 = int8_t(wepMenu().row);
        if (row8 < 5)
        {
            wepMenu().row = row8 + 5;
            return;
        }
        wepMenu().screen = 10;
        int n6 = wepMenu().boardScroll + 2;
        wepMenu().boardCursor = n6 * 5;
    }

    // WeaponStatusBreakEnable(WEAPON_HAVE *): a leaf (no calls).
    DC_FUNCTION(0x20ce30, "WeaponStatusBreakEnable__FP11WEAPON_HAVE", int, WeaponStatusBreakEnable, (Pointer<WeaponHave> a0))
    {
        if (!a0)
            return 0;
        if (int16_t(a0->level) >= 5)
            return 1;
        return 0;
    }

    // WeaponStatusBuildUp(WEAPON_HAVE *, int &): it calls EnableBuildUpModel.
    DC_FUNCTION(0x20ce70, "WeaponStatusBuildUp__FP11WEAPON_HAVERi", int, WeaponStatusBuildUp, (int a0, int a1))
    {
        Frame<0x40> frame;
        if (!a0)
            return 0;
        EnableBuildUpModel(frame + 0x20, a0);
        int i;
        for (i = 0; turn(int16_t(Pointer<WeaponStatusBuildUpFrame>(frame + 0)->buildUps[i * 2]) != -1 && i < 5); i++)
        {
        }
        int i2 = 0;
        for (;;)
        {
            if (i2 >= i)
                return i;
            loopTurned();
            if (int16_t(Pointer<WeaponStatusBuildUpFrame>(frame + 0)->buildUps[i2 * 2 + 1]) == 1)
                ++*Pointer<uint32_t>(a1);
            i2++;
        }
    }

    // GetMenuWeaponModelData(int): a leaf (no calls).
    DC_FUNCTION(0x20d3b0, "GetMenuWeaponModelData__Fi", int, GetMenuWeaponModelData, (int a0))
    {
        return (a0 << 2) + 0x1d9edd0;
    }

    // InitMenuWeaponModelData(): it calls memset.
    DC_FUNCTION(0x20d3d0, "InitMenuWeaponModelData__Fv", void, InitMenuWeaponModelData, ())
    {
        memset(0x1d9edd0, 0, 168);
    }

    // GetMenuWeaponModelInfo(int): a leaf (no calls).
    DC_FUNCTION(0x20d400, "GetMenuWeaponModelInfo__Fi", int, GetMenuWeaponModelInfo, (int a0))
    {
        return (a0 << 3) + 0x1d9ee80;
    }

    // InitMenuWeaponModelReference(): it calls GetMenuWeaponModelInfo.
    DC_FUNCTION(0x20d420, "InitMenuWeaponModelReference__Fv", void, InitMenuWeaponModelReference, ())
    {
        int i = 0;
        for (;;)
        {
            if (i >= 12)
                return;
            loopTurned();
            Pointer<MenuWeaponModelRef> menuWeaponModelInfo(GetMenuWeaponModelInfo(i));
            menuWeaponModelInfo->model = -1;
            menuWeaponModelInfo->kind = -1;
            i++;
        }
    }

    // SetMenuWeaponModelReference(int, int, int): it calls GetMenuWeaponModelInfo.
    DC_FUNCTION(0x20d470, "SetMenuWeaponModelReference__Fiii", int, SetMenuWeaponModelReference, (int a0, int a1, int a2))
    {
        Pointer<MenuWeaponModelRef> menuWeaponModelInfo(GetMenuWeaponModelInfo(a0));
        menuWeaponModelInfo->model = a1;
        menuWeaponModelInfo->kind = a2;
        return menuWeaponModelInfo.address;
    }

    // GetMenuWeaponModelFrameNo(int): a leaf (no calls).
    DC_FUNCTION(0x20d4a0, "GetMenuWeaponModelFrameNo__Fi", int, GetMenuWeaponModelFrameNo, (int a0))
    {
        return Pointer<MenuWeaponModelRef>((a0 << 3) + 0x1d9ee80)->model;
    }

    // SetWeaponElementStatus(WEAPON_HAVE *): a leaf (no calls).
    DC_FUNCTION(0x20f680, "SetWeaponElementStatus__FP11WEAPON_HAVE", void, SetWeaponElementStatus, (Pointer<WeaponHave> a0))
    {
        int n = 0;
        int i = 1;
        for (;;)
        {
            if (i >= 5)
            {
                a0->element = n;
                return;
            }
            loopTurned();
            if (int8_t(*Pointer<uint8_t>(n + a0.address + 23)) < int8_t(*Pointer<uint8_t>(i + a0.address + 23)))
                n = i;
            i++;
        }
    }

    // CheckWeaponOptionStatus(int): a leaf (no calls).
    DC_FUNCTION(0x20f6e0, "CheckWeaponOptionStatus__Fi", int, CheckWeaponOptionStatus, (int a0))
    {
        if (a0 & 2 && a0 & 4)
            a0 = a0 & -7;
        if (a0 & 8 && a0 & 16)
            a0 = a0 & -25;
        if (a0 & 256 && a0 & 512)
            a0 = a0 & -769;
        if (!(a0 & 1024))
            return a0;
        if (a0 & 2048)
            return a0 & -3073;
        return a0;
    }

    // IsWeaponOptionGoodOrBad(int): a leaf (no calls).
    DC_FUNCTION(0x20f770, "IsWeaponOptionGoodOrBad__Fi", int, IsWeaponOptionGoodOrBad, (int a0))
    {
        Frame<0x20> frame;
        int n = frame + 0;
        uint64_t options8To11 = weaponOptionGoodBad().options8To11;
        Float options12To13 = asFloat(weaponOptionGoodBad().options12To13);
        *Pointer<Quad>(n) = *Pointer<Quad>(0x293c60);
        *Pointer<uint64_t>(n + 16) = options8To11;
        *Pointer<uint32_t>(n + 24) = options12To13.bits;
        return int16_t(*Pointer<uint16_t>((a0 << 1) + (frame + 0)));
    }

    // DefaultWeaponOptionSet(int): it calls GetWeaponData.
    DC_FUNCTION(0x20f7b0, "DefaultWeaponOptionSet__Fi", int, DefaultWeaponOptionSet, (int a0))
    {
        Pointer<WeaponData> weaponData(GetWeaponData(a0));
        if (!weaponData)
            return 1;
        return int16_t(weaponData->statusFlags);
    }

    // LocalWeaponDataChange(char *, int, int, int): it calls printf, rand.
    DC_FUNCTION(0x20fbe0, "LocalWeaponDataChange__FPciii", void, LocalWeaponDataChange, (int a0, int a1, int a2, int a3))
    {
        int i = a0;
        if (!i)
        {
            printf(int(0x29e1f0), a1, a2, a3);
            return;
        }
        int n = rand() % a1;
        int n2 = a2 + rand() % a3;
        int i2 = 0;
        for (;;)
        {
            if (i2 >= a1)
                return;
            loopTurned();
            if (i2 == n)
                break;
            i2++;
            i++;
        }
        *Pointer<uint8_t>(i) -= n2;
        if (int8_t(*Pointer<uint8_t>(i)) >= 0)
            return;
        *Pointer<uint8_t>(i) = 0;
    }

    // GetWeaponMsgNo2(int): it calls GetCommonItemInfo.
    DC_FUNCTION(0x22a840, "GetWeaponMsgNo2__Fi", int, GetWeaponMsgNo2, (int a0))
    {
        Pointer<ItemInfo> commonItemInfo(GetCommonItemInfo(a0));
        if (commonItemInfo)
            return int16_t(commonItemInfo->message);
        return 0;
    }

    // DrawWepAttach(int, int, WEAPON_HAVE *, int, int): it calls GetWeaponHoleNum, RetCTex, fptosi, DrawMenu2DSprite,
    // GetAttachVolumeForMsg, DrawAttachNumberOrWeapon.
    DC_FUNCTION(0x22a880, "DrawWepAttach__FiiP11WEAPON_HAVEii", void, DrawWepAttach, (int a0, int a1, Pointer<WeaponHave> a2, int a3, int a4))
    {
        Frame<0xd0> frame;
        int fptosi2 = a0;
        int weaponHoleNum = GetWeaponHoleNum(int16_t(a2->weaponId));
        if (weaponHoleNum <= 0)
            return;
        int i = 0;
        for (;;)
        {
            if (i >= weaponHoleNum)
                return;
            loopTurned();
            int n = i << 5;
            int itemId = int16_t(Pointer<AttachList>(n + a2.address + 40)->itemId);
            if (itemId >= 81)
            {
                int retCTex = RetCTex(int16_t(itemId), frame + 0xc8, frame + 0xcc);
                int n2 = *Pointer<uint32_t>(frame + 0xcc);
                Pointer<IntRect>(frame + 0xa0)->x = *Pointer<uint32_t>(frame + 0xc8);
                Member(IntRect, y, frame + 0xa4) = n2;
                Member(IntRect, w, frame + 0xa8) = Float(Float::raw(0x20)).bits;
                Member(IntRect, h, frame + 0xac) = Float(Float::raw(0x20)).bits;
                Pointer<IntRect>(frame + 0xb0)->x = fptosi2;
                Member(IntRect, y, frame + 0xb4) = a1;
                Member(IntRect, w, frame + 0xb8) = fptosi(32.0f);
                Member(IntRect, h, frame + 0xbc) = fptosi(32.0f);
                DrawMenu2DSprite(retCTex, frame + 0xb0, frame + 0xa0, a4);
                int attachVolumeForMsg = GetAttachVolumeForMsg(a2.address + n + 40);
                if (itemId == 90)
                    attachVolumeForMsg = int16_t(Member(AttachList, weaponId, uint32_t(n + a2.address + 42)));
                DrawAttachNumberOrWeapon(fptosi2, a1, 0, 640, itemId, attachVolumeForMsg, a4, 0);
            }
            fptosi2 = fptosi(Float(fptosi2) + 42.0f);
            i++;
        }
    }

    // GetWeaponHoleNum(int): it calls GetCommonItemInfo, GetWeaponData.
    DC_FUNCTION(0x231f10, "GetWeaponHoleNum__Fi", int, GetWeaponHoleNum, (int a0))
    {
        Pointer<ItemInfo> commonItemInfo(GetCommonItemInfo(a0));
        if (!commonItemInfo)
            return 0;
        if (int8_t(commonItemInfo->kind) != 2)
            return 0;
        int weaponData = GetWeaponData(a0);
        if (!weaponData)
            return 0;
        int i = 0;
        int i2 = 0;
        for (;;)
        {
            if (i2 >= 6)
                return i;
            loopTurned();
            if (int8_t(*Pointer<uint8_t>(i2 + weaponData + 11)) > 0)
                i++;
            i2++;
        }
    }

    // GetNowWeaponAttachNum(WEAPON_HAVE *): it calls GetWeaponData.
    DC_FUNCTION(0x231fd0, "GetNowWeaponAttachNum__FP11WEAPON_HAVE", int, GetNowWeaponAttachNum, (Pointer<WeaponHave> a0))
    {
        int i = 0;
        if (!a0)
            return 0;
        int weaponData = GetWeaponData(int16_t(a0->weaponId));
        if (weaponData)
        {
            for (int i2 = 0; turn(i2 < 6); i2++)
            {
                if (int8_t(*Pointer<uint8_t>(i2 + weaponData + 11)) > 0 && int16_t(Pointer<AttachList>((i2 << 5) + a0.address + 40)->itemId) >= 81)
                    i++;
            }
        }
        return i;
    }
}
