// The weapon menu's attach mode: the keys that move between its three columns and hand the rest to the screen in front.
// A word it clears each frame left guest RAM for the native world (world.h: weaponMenuAttachClear); this routine is its
// only reader and writer. The menu's own state stays in guest RAM (0x1D9EA72: the screen, 0x1D9EBE8: the column,
// 0x1D9EBE9: the row). The menu's weapon models (EnterWeaponModel, WeaponModelBuildFunc): their build buffer is native
// (world.h: weaponModelBuildBuffer); the effect read buffer after them is too (weaponEffectReadBuf); the menu's texture
// block is native too (menuTexBlock); the icons' texture is native (world.h: weaponIconTexture).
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

    // void WeaponMenuAttachModeKey(): on the attach screens (8 to 11), the column moved right (button 10) or left
    // (5), wrapping over three; on a move, the row kept within the new column's rows (the table at 0x293308) and the
    // menu's cursor sound. Then the screen's own keys (8: the active weapon, 9: the weapon to attach, 10: the
    // attachment, 11: the tags), and when neither the row nor the screen changed, the cursor sound unless button
    // 0x20 is down.
    DC_FUNCTION(0x1ff850, "WeaponMenuAttachModeKey__Fv", void, WeaponMenuAttachModeKey, ())
    {
        Frame<0x40> frame;
        Pointer<uint32_t> values(frame + 0x30);
        int screen = wepMenu().screen;
        if (screen == 8 || screen == 10 || screen == 9 || screen == 11)
        {
            int column = wepMenu().column;
            if (CGamePad_Down(GamePad, 10))
            {
                wepMenu().column++;
                if (wepMenu().column >= 3)
                    wepMenu().column = 0;
            }
            if (CGamePad_Down(GamePad, 5))
            {
                wepMenu().column--;
                if (wepMenu().column < 0)
                    wepMenu().column = 2;
            }
            int column2 = wepMenu().column;
            if (column != column2)
            {
                copyBytes(values, 0x293308, 12);
                if (int(values[column2]) < wepMenu().row)
                    wepMenu().row = uint8_t(values[column2]);
                ComMenuSePlay(0);
            }
        }
        int row = wepMenu().row;
        int screen2 = wepMenu().screen;
        world().weaponMenuAttachClear = 0;
        switch (screen2)
        {
        case 8:
            WeaponMenuActWepKey();
            break;
        case 9:
            WeaponMenuAttachWepKey();
            break;
        case 10:
            WeaponMenuAttachKey();
            break;
        case 11:
            WeaponMenuTagKey();
            break;
        }
        if (row == wepMenu().row && screen2 == wepMenu().screen)
            return;
        if (CGamePad_Down(GamePad, 32))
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
    DC_FUNCTION(0x20d4c0, "EnterWeaponModel__Fiii", int, EnterWeaponModel, (int chara2, int part, int weaponSlot))
    {
        Frame<0x1a0> frame;
        Pointer<uint8_t> bytes(frame + 0x0);
        Pointer<uint32_t> values(frame + 0xa0);
        Pointer<uint32_t> values2(frame + 0xc0);
        Pointer<uint8_t> bytes2(frame + 0xe0);
        Pointer<uint8_t> bytes3(frame + 0x110);
        Pointer<uint8_t> bytes4(frame + 0x130);
        Pointer<char> packFile2(frame + 0x150);
        Pointer<uint32_t> values3(frame + 0x170);
        World &w = world();
        static constexpr int kStepsBuf[] = {0x150, 0x150, 0x110, 0x110, 0x130, 0x130, 0x150, 0x150, 0x110, 0x110,
            0x130, 0x130, 0x150, 0x110, 0x130, 0x150, 0x110, 0x130};
        static constexpr int kStepsNext[] = {1, 2, 3, 4, 5, 15, 7, 8, 9, 10, 11, 15, 13, 14, 15, 16, 17, -1};
        static constexpr int kStepsText[] = {0x29def8, 0, 0x29def8, 0, 0x29def8, 0, 0x29df00, 0, 0x29df00, 0,
            0x29df00, 0, 0x29df08, 0x29df08, 0x29df10, 0x29df18, 0x29df20, 0x29df28};
        // is the step after (-1: the names are made).
        Pointer<ReadBGRequest> readBGFile = GetReadBGFile(0);
        Pointer<ReadBGRequest> readBGFile2 = GetReadBGFile(1);
        Pointer<ReadBGRequest> readBGFile3 = GetReadBGFile(2);
        copyBytes(values, 0x293a10, 24);
        int n = *(MenuCharaWeaponMax + chara2).as<int16_t>();
        copyBytes(values2, 0x293a30, 24);
        if (GetNowTestNo() != 1)
            return 1;
        copyBlock(values3, 0x293a50, 36, 16);
        int menuTexBlock = w.menuTexBlock;
        values3[1] = menuTexBlock;
        values3[4] = menuTexBlock;
        values3[3] = readBGFile2->data;
        CTextureManager_DeleteTextureBlock(TexManager, menuTexBlock);
        CTextureManager_CleanUpTextureList(TexManager);
        CTextureManager_LoadTextureBlockEX(TexManager, -1, values3);
        w.weaponIconTexture = CTextureManager_GetTexture2(TexManager, 0x29def0 /* "wepicon" */, w.menuTexBlock);
        int i = 0;
        int n2;
        for (;;)
        {
            n2 = int16_t(n);
            if (i >= n2)
                break;
            loopTurned();
            bytes2[i] = i;
            i++;
        }
        InitMenuWeaponModelData();
        int n3;
        for (int i2 = 0; turn(i2 < n2); i2++)
        {
            int n4 = values2[chara2];
            strcpy(bytes3, n4);
            strcpy(bytes4, n4);
            strcpy(packFile2, n4);
            int n5 = bytes2[i2];
            if (n5 >= 0)
            {
                n3 = 0;
                if (n5 >= 10)
                    n3 = n5 < 10 ? 12 : 6;
            }
            else
                n3 = n5 < 10 ? 12 : 6;
            do
            {
                int n6 = bytes.address + kStepsBuf[n3];
                if (kStepsText[n3])
                    strcat(n6, kStepsText[n3]);
                else
                    sprintf(n6, n6, n5);
                n3 = kStepsNext[n3];
            } while (n3 >= 0);
            int packFile = GetPackFile2(readBGFile->data, packFile2, 0);
            if (packFile)
                Pointer<MenuWeaponModelSlot>(GetMenuWeaponModelData(i2))->model = packFile;
        }
        int weaponModelBuildBuffer;
        if (!readBGFile3)
            weaponModelBuildBuffer = readBGFile2->data + ((readBGFile2->size >> 4) << 4) + 16;
        else
        {
            SetWepEffectMenuReadBuf(readBGFile3->data);
            weaponModelBuildBuffer = readBGFile3->data + 0x2d010;
        }
        w.weaponModelBuildBuffer = weaponModelBuildBuffer;
        WeaponModelBuildFunc(chara2, part);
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
    DC_FUNCTION(0x20d930, "WeaponModelBuildFunc__Fii", void, WeaponModelBuildFunc, (int chara2, int block))
    {
        Frame<0xf0> frame;
        Pointer<TextureFileEntry> textureFileEntry(frame + 0x90);
        Pointer<char> text(frame + 0xb0);
        Pointer<char> name(frame + 0xd0);
        World &w = world();
        printf(0x29df50 /* "weapon model build func start\n" */, block);
        InitMenuWeaponModelReference();
        copyBytes(textureFileEntry, 0x293a80, 24);
        textureFileEntry->slot = block;
        CTextureManager_DeleteTextureBlock(TexManager, block);
        CTextureManager_CleanUpTextureList(TexManager);
        CTextureManager_LoadTextureBlockEX(TexManager, -1, textureFileEntry);
        printf(0x29df70 /* "modelbuildbuffer = %p\n" */, w.weaponModelBuildBuffer);
        menuExCashBuffer().base = w.weaponModelBuildBuffer;
        menuExCashBuffer().size = 60416;
        menuExCashBuffer().used = 0;
        Pointer<WeaponHave> weaponHave = AddressOf(w.menuUserStatus, charaWeapons[chara2].weapons[0]);
        int defaultWeaponNo = GetDefaultWeaponNo(chara2);
        int model = 2;
        Pointer<int> menuWeaponModelData(GetMenuWeaponModelData(0));
        BtGetWeaponNamePath2(text, name, chara2, 0);
        CCharacter_LoadPackData3(DngWeaponFrm, *menuWeaponModelData, name, MenuExCashBuffer, block, MenuExCashBuffer, 1, 0);
        Pointer<int> menuWeaponModelData2(GetMenuWeaponModelData(1));
        BtGetWeaponNamePath2(text, name, chara2, 1);
        CCharacter_LoadPackData3(DngWeaponFrm + 1, *menuWeaponModelData2, name, MenuExCashBuffer, block, MenuExCashBuffer, 1, 0);
        for (int weaponSlot = 0; turn(weaponSlot < 10); weaponSlot++)
        {
            if (!int((weaponHave + weaponSlot).address))
                SetMenuWeaponModelReference(weaponSlot, -2, -1);
            else
            {
                int weaponId = weaponHave[weaponSlot].weaponId;
                if (weaponId < 257)
                    SetMenuWeaponModelReference(weaponSlot, -2, -1);
                else
                {
                    int kind = weaponId - defaultWeaponNo;
                    if (uint32_t(kind) < 2)
                        SetMenuWeaponModelReference(weaponSlot, kind, kind);
                    else
                    {
                        int flag = 0;
                        for (int i = 0; turn(i < 10); i++)
                        {
                            Pointer<MenuWeaponModelRef> menuWeaponModelInfo = GetMenuWeaponModelInfo(i);
                            int kind2 = menuWeaponModelInfo->kind;
                            if (kind2 == kind)
                            {
                                flag = 1;
                                SetMenuWeaponModelReference(weaponSlot, menuWeaponModelInfo->model, kind2);
                                break;
                            }
                        }
                        if (!flag)
                        {
                            Pointer<int> menuWeaponModelData3(GetMenuWeaponModelData(kind));
                            if (!*menuWeaponModelData3)
                                printf(0x29df90 /* "%d pack data is NULL\n" */, kind);
                            else
                            {
                                BtGetWeaponNamePath2(text, name, chara2, kind);
                                CCharacter_LoadPackData3(DngWeaponFrm + model, *menuWeaponModelData3, name, MenuExCashBuffer, block, MenuExCashBuffer, 1, 0);
                                SetMenuWeaponModelReference(weaponSlot, model, kind);
                                model++;
                            }
                        }
                    }
                }
            }
        }
        w.weaponEffectReadBuf = w.weaponModelBuildBuffer + 0xec010;
        w.weaponEffectReadBuf = MenuCalcBufAlignment(w.weaponEffectReadBuf);
        printf(0x29dfb0 /* "read buffer           = %p\n" */, w.readBuffer);
        printf(0x29dfd0 /* "model build buffer    = %p\n" */, w.weaponModelBuildBuffer);
        printf(0x29dff0 /* "WeaponBuffer Size     = %d\n" */, menuExCashBuffer().size);
        printf(0x29e010 /* "WeaponBuffer address  = %p\n" */, menuExCashBuffer().base + (menuExCashBuffer().used << 4));
        printf(0x29e030 /* "WepMenuEffectReadBuf = %p\n" */, w.weaponEffectReadBuf);
    }

    // int WeaponSelectKey(): the weapon menu's keys: the weapon chosen, equipped, repaired, levelled up, its effects
    // read (weaponEffectReadBuf).
    DC_FUNCTION(0x1fdf20, "WeaponSelectKey__Fv", void, WeaponSelectKey, ())
    {
        Frame<0x180> frame;
        Pointer<WeaponHave> weaponHave(frame + 0x60);
        Pointer<uint16_t> weaponBuildUpList(frame + 0x160);
        Pointer<int> value(frame + 0x17c);
        World &w = world();
        int character2 = wepMenu().character;
        int screen = wepMenu().screen;
        if (uint32_t(screen) < 8)
        {
            jumpTable();
            switch (screen)
            {
            case 0:
                if (CGamePad_Down(GamePad, 32768))
                {
                    int weaponSlot = wepMenu().weaponSlot;
                    if (weaponSlot > 0)
                        wepMenu().weaponSlot = weaponSlot - 1;
                }
                if (CGamePad_Down(GamePad, 8192))
                {
                    int weaponSlot = wepMenu().weaponSlot;
                    if (weaponSlot < 9)
                        wepMenu().weaponSlot = weaponSlot + 1;
                }
                if (CGamePad_Down(GamePad, 32))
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
                }
                else if (CGamePad_Down(GamePad, 64))
                {
                    if (!wepMenu().openMode)
                    {
                        int defaultWeaponNo = GetDefaultWeaponNo(wepMenu().character);
                        if (w.menuWeapon[wepMenu().weaponSlot].weaponId < defaultWeaponNo)
                            ComMenuSePlay(2);
                        else
                        {
                            wepMenu().screen = 1;
                            wepMenu().boardCursor = 0;
                            ComMenuSePlay(1);
                        }
                    }
                }
                else
                {
                    if (CGamePad_Down(GamePad, 10))
                    {
                        wepMenu().character++;
                        if (wepMenu().character >= 6)
                            wepMenu().character = 0;
                    }
                    if (CGamePad_Down(GamePad, 5))
                    {
                        wepMenu().character--;
                        if (wepMenu().character < 0)
                            wepMenu().character = 5;
                    }
                }
                break;
            case 1:
            {
                Pointer<WeaponHave> nowSelectWeapon = GetNowSelectWeapon();
                int nowWeaponStatusValue = NowWeaponStatusValue(nowSelectWeapon);
                if (CGamePad_Down(GamePad, 4096))
                {
                    int boardCursor = wepMenu().boardCursor;
                    if (boardCursor > 0 && boardCursor < 5)
                        wepMenu().boardCursor = boardCursor - 1;
                    else
                        wepMenu().boardCursor = WeaponMenuKastumSelectUp(boardCursor, nowWeaponStatusValue);
                }
                if (CGamePad_Down(GamePad, 16384))
                {
                    int boardCursor = wepMenu().boardCursor;
                    if (boardCursor >= 3)
                        wepMenu().boardCursor = WeaponMenuKastumSelectDown(boardCursor + 1, nowWeaponStatusValue);
                    else
                        wepMenu().boardCursor = boardCursor + 1;
                }
                if (CGamePad_Down(GamePad, 8192) && !wepMenu().boardCursor)
                {
                    wepMenu().step = 12;
                    wepMenu().yesNoChoice = 1;
                    ComMenuSePlay(0);
                }
                else if (CGamePad_Down(GamePad, 64))
                {
                    int weaponSlot = wepMenu().weaponSlot;
                    NowWeaponStatusValue(nowSelectWeapon);
                    int boardCursor = wepMenu().boardCursor;
                    if (uint32_t(boardCursor) < 7)
                    {
                        jumpTable();
                        switch (boardCursor)
                        {
                        case 0:
                        {
                            Pointer<CDngStatusData> menuUserStatus = w.menuUserStatus;
                            int character3 = wepMenu().character;
                            if (menuUserStatus->statusErrors[character3] & 32)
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
                            else if (character3 >= menuUserStatus->partySize)
                            {
                                wepMenu().step = 11;
                                wepMenu().stepMessage = 2;
                                ComMenuSePlay(2);
                            }
                            else
                            {
                                menuUserStatus->weaponSlots[character3] = weaponSlot;
                                w.weaponSelectWave = 0.0f;
                                wepMenu().step = 5;
                                int chara2 = w.menuUserStatus->chara;
                                if (!w.menuMode && ((chara2 == 5 && wepMenu().character == 5) || (chara2 == 3 && wepMenu().character == 3)))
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
                            SetOldEffectKind(nowSelectWeapon->element);
                            int weaponHoleNum = GetWeaponHoleNum(nowSelectWeapon->weaponId);
                            Pointer<CMenuCursor> menuCursor = CSaveData_GetMenuCursor(w.saveDataPtr);
                            int personalRetMax = PersonalRetMax(2);
                            if (!menuCursor->reset)
                            {
                                wepMenu().screen = uint16_t(menuCursor->screen[2]);
                                int screen2 = wepMenu().screen;
                                if (screen2 < 8 || screen2 >= 12)
                                    wepMenu().screen = 10;
                                wepMenu().boardCursor = menuCursor->cursor[2];
                                switch (wepMenu().screen)
                                {
                                case 8:
                                    wepMenu().boardCursor = 0;
                                    break;
                                case 9:
                                {
                                    int boardCursor2 = weaponHoleNum - 1;
                                    if (boardCursor2 < wepMenu().boardCursor)
                                        wepMenu().boardCursor = boardCursor2;
                                    break;
                                }
                                case 10:
                                {
                                    wepMenu().boardScroll = wepMenu().boardCursor / 5;
                                    int boardScroll = personalRetMax / 5 - 4;
                                    if (boardScroll < wepMenu().boardScroll)
                                    {
                                        wepMenu().boardScroll = boardScroll;
                                        while (turn(personalRetMax < wepMenu().boardCursor))
                                            wepMenu().boardCursor -= 5;
                                        while (turn(wepMenu().boardCursor < 0))
                                            wepMenu().boardCursor += 5;
                                    }
                                    break;
                                }
                                }
                            }
                            else
                            {
                                wepMenu().boardScroll = wepMenu().boardCursor / 5;
                                int boardScroll = personalRetMax / 5 - 4;
                                if (boardScroll < wepMenu().boardScroll)
                                {
                                    wepMenu().boardScroll = boardScroll;
                                    while (turn(personalRetMax < wepMenu().boardCursor))
                                        wepMenu().boardCursor -= 5;
                                    while (turn(wepMenu().boardCursor < 0))
                                        wepMenu().boardCursor += 5;
                                }
                            }
                            if (weaponHoleNum <= 0)
                                wepMenu().attachPicked = 0;
                            else
                                wepMenu().attachPicked = 1;
                            if (wepMenu().boardCursor < 0)
                                wepMenu().boardCursor = 0;
                            int boardScroll = wepMenu().boardScroll;
                            wepMenu().boardListY = Float(127 - boardScroll * 40);
                            wepMenu().boardThumbY = 140.0f + 114.0f * Float(wepMenu().boardScroll) / Float(personalRetMax / 5);
                            ComMenuSePlay(1);
                            break;
                        }
                        case 2:
                        {
                            wepMenu().screen = 2;
                            wepMenu().column = 1;
                            wepMenu().elemChoice = uint8_t(nowSelectWeapon->element);
                            int elemChoice = wepMenu().elemChoice;
                            if (elemChoice < 0 || elemChoice >= 5)
                                wepMenu().elemChoice = 0;
                            ComMenuSePlay(1);
                            break;
                        }
                        case 3:
                            if (GetNowItemNum(177, w.menuItems) <= 0)
                                ComMenuSePlay(2);
                            else if (ItemUseFunc(w.menuUserStatus, 177, wepMenu().character, 4, nowSelectWeapon) == 2)
                            {
                                DeleteItemAfterUseItem(177, w.menuItems);
                                ComMenuSePlay(24);
                                if (IsDefaultWeapon(nowSelectWeapon->weaponId) >= 0)
                                    SetMenuWeaponModelReference(int8_t(weaponSlot), 1, 1);
                                CWeaponLevelUp_WepRecover(g_MenuWepLevelUp, nowSelectWeapon, DngWeaponFrm + int8_t(weaponSlot), w.weaponEffectReadBuf, w.itemMenuTexBlock);
                                wepMenu().step = 10;
                            }
                            else
                                ComMenuSePlay(2);
                            break;
                        case 4:
                        {
                            int weaponId = nowSelectWeapon->weaponId;
                            if (weaponId == GetDefaultWeaponNo(wepMenu().character))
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
                            else if (nowSelectWeapon->level >= 99)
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
                            Pointer<AttachList> menuUserStatus = AddressOf(w.menuUserStatus, attachStock[0]);
                            int i = 0;
                            for (int i2 = 0; turn(i2 < 40); i2++)
                            {
                                if (menuUserStatus[i2].itemId >= 81)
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
                else if (CGamePad_Down(GamePad, 32))
                {
                    wepMenu().screen = 0;
                    ComMenuSePlay(2);
                }
                break;
            }
            case 2:
                wepMenu().column = 1;
                if (CGamePad_Down(GamePad, 15))
                    ComMenuSePlay(2);
                if (CGamePad_Down(GamePad, 4096))
                {
                    int elemChoice = wepMenu().elemChoice;
                    if (elemChoice > 0)
                        wepMenu().elemChoice = elemChoice - 1;
                }
                if (CGamePad_Down(GamePad, 16384))
                {
                    int elemChoice = wepMenu().elemChoice;
                    if (elemChoice < 4)
                        wepMenu().elemChoice = elemChoice + 1;
                }
                if (CGamePad_Down(GamePad, 64))
                {
                    Pointer<WeaponHave> nowSelectWeapon = GetNowSelectWeapon();
                    WeaponAllValueSet(nowSelectWeapon, weaponHave, 0);
                    if (WeaponMenuCheckEnableSetElem(nowSelectWeapon, weaponHave, wepMenu().elemChoice))
                        ComMenuSePlay(2);
                    else
                        ComMenuSePlay(1);
                }
                else if (CGamePad_Down(GamePad, 32))
                {
                    wepMenu().screen = 1;
                    if (!w.menuMode && w.menuUserStatus->chara == 3 && wepMenu().character == 3)
                    {
                        StartReadBG();
                        DngWepEffectReadStart();
                    }
                    ComMenuSePlay(2);
                }
                break;
            case 3:
                if (CGamePad_Down(GamePad, 20480))
                {
                    if (wepMenu().boardCursor)
                        wepMenu().boardCursor = 0;
                    else
                        wepMenu().boardCursor = 1;
                }
                if (!wepMenu().boardCursor && CGamePad_Down(GamePad, 64))
                {
                    int weaponSlot = wepMenu().weaponSlot;
                    int weaponMaxExp = GetWeaponMaxExp(w.menuWeapon + weaponSlot);
                    if (w.menuWeapon[weaponSlot].abs < weaponMaxExp)
                        DeleteItemAfterUseItem(178, w.menuItems);
                    CWeaponLevelUp_SetLevelUpValue(g_MenuWepLevelUp, w.menuWeapon + weaponSlot, DngWeaponFrm + weaponSlot, w.weaponEffectReadBuf, w.itemMenuTexBlock);
                    wepMenu().step = 7;
                    wepMenu().screen = 0;
                    wepMenu().boardCursor = 0;
                    ComMenuSePlay(1);
                }
                else if ((wepMenu().boardCursor == 1 && CGamePad_Down(GamePad, 64)) || CGamePad_Down(GamePad, 32))
                {
                    wepMenu().screen = 1;
                    wepMenu().boardCursor = 4;
                    ComMenuSePlay(2);
                }
                break;
            case 4:
                if (CGamePad_Down(GamePad, 20480))
                {
                    if (wepMenu().boardCursor)
                        wepMenu().boardCursor = 0;
                    else
                        wepMenu().boardCursor = 1;
                }
                if ((wepMenu().boardCursor != 1 || !CGamePad_Down(GamePad, 64)) && !CGamePad_Down(GamePad, 32))
                {
                    if (!wepMenu().boardCursor && CGamePad_Down(GamePad, 64))
                    {
                        int weaponSlot = wepMenu().weaponSlot;
                        CWeaponLevelUp_SetStatusBreak(g_MenuWepLevelUp, w.menuWeapon + weaponSlot, DngWeaponFrm + weaponSlot, menuExCashBuffer().base + (menuExCashBuffer().used << 4), w.itemMenuTexBlock);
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
                Pointer<WeaponHave> nowSelectWeapon = GetNowSelectWeapon();
                EnableBuildUpModel(weaponBuildUpList, nowSelectWeapon);
                int weaponStatusBuildUp = WeaponStatusBuildUp(nowSelectWeapon, value);
                if (CGamePad_Down(GamePad, 4096))
                    wepMenu().boardCursor--;
                if (CGamePad_Down(GamePad, 16384))
                    wepMenu().boardCursor++;
                if (wepMenu().boardCursor < 0)
                    wepMenu().boardCursor = weaponStatusBuildUp - 1;
                if (weaponStatusBuildUp - 1 < wepMenu().boardCursor)
                    wepMenu().boardCursor = 0;
                if (CGamePad_Down(GamePad, 32))
                {
                    wepMenu().boardCursor = 6;
                    wepMenu().screen = 1;
                }
                else if (CGamePad_Down(GamePad, 64))
                {
                    int i = 0;
                    for (int i2 = 0; turn(i2 < GetWeaponHoleNum(nowSelectWeapon->weaponId)); i2++)
                    {
                        if (nowSelectWeapon->attach[i2].itemId >= 81)
                            i++;
                    }
                    int boardCursor = wepMenu().boardCursor;
                    int boardEntry = int16_t(*Pointer<uint16_t>(boardCursor * 4 + (frame + 0) + 352));
                    int n = int16_t(*Pointer<uint16_t>(boardCursor * 4 + (frame + 0) + 354));
                    if (n == 1 && !i)
                    {
                        menuWepLevelUp().boardEntry = boardEntry;
                        wepMenu().screen = 6;
                        wepMenu().boardCursor = 1;
                    }
                    else if (!n)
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
                if (CGamePad_Down(GamePad, 20480))
                {
                    if (wepMenu().boardCursor)
                        wepMenu().boardCursor = 0;
                    else
                        wepMenu().boardCursor = 1;
                }
                if ((wepMenu().boardCursor != 1 || !CGamePad_Down(GamePad, 64)) && !CGamePad_Down(GamePad, 32))
                {
                    if (!wepMenu().boardCursor && CGamePad_Down(GamePad, 64))
                    {
                        int weaponSlot = wepMenu().weaponSlot;
                        CWeaponLevelUp_SetBuildUp(g_MenuWepLevelUp, w.menuWeapon + weaponSlot, DngWeaponFrm + weaponSlot, w.weaponEffectReadBuf, w.itemMenuTexBlock);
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
                if (CGamePad_Down(GamePad, 5))
                {
                    wepMenu().column--;
                    if (wepMenu().column < 0)
                        wepMenu().column = 2;
                    ComMenuSePlay(0);
                }
                if (CGamePad_Down(GamePad, 10))
                {
                    wepMenu().column++;
                    if (wepMenu().column >= 3)
                        wepMenu().column = 0;
                    ComMenuSePlay(0);
                }
                if (CGamePad_Down(GamePad, 32))
                {
                    wepMenu().screen = 5;
                    ComMenuSePlay(2);
                }
                break;
            }
        }
        if (character2 == wepMenu().character)
            return;
        int chara2 = w.menuUserStatus->chara;
        if (!w.menuMode && chara2 == character2)
            DngWeaponEquipModelBuild(chara2, w.menuWeaponModel, w.menuModelBuffer);
        int character3 = wepMenu().character;
        w.menuWeapon = AddressOf(w.menuUserStatus, charaWeapons[character3].weapons[0]);
        if (!StartReadWepMDS(w.menuModelBuffer, character3))
        {
            ComMenuSePlay(2);
            return;
        }
        w.menuWeaponModelRead = 0;
        wepMenu().step = 4;
        wepMenu().stepFrames = 0;
        if (abs(character2 - wepMenu().character) >= 2)
        {
            for (int i = 0; turn(i < 6); i++)
            {
                int n = SysChara[i].chara - wepMenu().character;
                SysChara[i].x = Float(n * 110 + 270);
            }
        }
        int character4 = wepMenu().character;
        Pointer<CDngStatusData> menuUserStatus = w.menuUserStatus;
        w.menuWeapon = AddressOf(menuUserStatus, charaWeapons[character4].weapons[0]);
        wepMenu().weaponSlot = uint8_t(menuUserStatus->weaponSlots[character4]);
        int weaponSlot = wepMenu().weaponSlot;
        if (weaponSlot < 0 || weaponSlot >= 10)
            wepMenu().weaponSlot = 0;
        int weaponSlot2 = wepMenu().weaponSlot;
        w.weaponSelectScroll = Float(232 - weaponSlot2 * 214);
        w.weaponSelectSpeed = 2.0f + 16.0f * Float(0 - weaponSlot2);
        wepMenu().step = 0;
        wepMenu().stepFrames = 0;
    }

    // void WeaponMenuDraw(): the weapon menu drawn: the list, the weapon's model and status, the blinking marks
    // (weaponMenuBlink).
    DC_FUNCTION(0x200c80, "WeaponMenuDraw__Fv", void, WeaponMenuDraw, ())
    {
        Frame<0x200> frame;
        Pointer<WeaponMenuDrawFrame> weaponMenuDrawFrame(frame + 0x0);
        Pointer<uint8_t> bytes(frame + 0x0);
        Pointer<IntRect> intRect(frame + 0x90);
        Pointer<IntRect> intRect2(frame + 0xf0);
        Pointer<IntRect> intRect3(frame + 0x1b0);
        Pointer<IntRect> intRect4(frame + 0x1c0);
        Pointer<uint16_t> value(frame + 0x1fc);
        Float f = 0;
        weaponMenuDrawFrame.as<FloatSaves>()->f20 = f;
        BtlMenuTexBlockEnter();
        int n = 128;
        int step = wepMenu().step;
        if (step == 2)
        {
            int stepFrames = wepMenu().stepFrames;
            n = 128 - stepFrames * 9;
            if (n < 0)
                n = 0;
        }
        else if (step == 1)
        {
            int stepFrames = wepMenu().stepFrames;
            n = stepFrames * 9;
            if (n >= 129)
                n = 128;
        }
        int flag = 0;
        int screen = wepMenu().screen;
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
                flag = 1;
                break;
            }
            for (int partySize = 0; turn(partySize < 6); partySize++)
            {
                int character2 = wepMenu().character;
                int chara2 = SysChara[partySize].chara - character2;
                Float x = SysChara[partySize].x;
                SysChara[partySize].x = x + (Float(chara2 * 110 + 270) - x) / 4.0f;
                if (!flag || partySize == character2)
                {
                    Pointer<CTexture> charaFaceTexture = world().charaFaceTexture;
                    int x2 = 0;
                    int chara3 = SysChara[partySize].chara;
                    int y = chara3 * 106;
                    if (chara3 >= 3)
                    {
                        x2 = 106;
                        y = (chara3 - 3) * 106;
                    }
                    if (partySize >= world().menuUserStatus->partySize)
                    {
                        charaFaceTexture = world().btStatus2Texture;
                        x2 = 140;
                        y = 140;
                    }
                    *intRect4 = {x2, y, 106, 106};
                    Float x3 = SysChara[partySize].x;
                    fptosi(x3);
                    *intRect3 = {fptosi(x3), 14, 100, 100};
                    int n2 = n & 255;
                    DrawMenu2DSprite2(charaFaceTexture, intRect3, intRect4, n2, n2, n2, n);
                }
            }
            FadeTexX(220, 50, 370, 50, 0x29d4e8 /* "frame_image" */, 0);
            if (!flag)
            {
                if (!world().weaponMenuBlinkSet)
                {
                    world().weaponMenuBlink = 0;
                    world().weaponMenuBlinkSet = 1;
                }
                int n2 = n;
                if (wepMenu().screen)
                    n2 = 0;
                else
                {
                    world().weaponMenuBlink++;
                    if (world().weaponMenuBlink >= 0xf4241)
                        world().weaponMenuBlink = 0;
                }
                int weaponMenuBlink = world().weaponMenuBlink;
                if (weaponMenuBlink % 50 < 30)
                {
                    int n3 = (weaponMenuBlink % 30 / 10) << 1;
                    *intRect = {96, 104, 10, 24};
                    DrawMenu2DSprite(world().btStatus2Texture, Rect(258 - n3, 72, intRect->w, intRect->h), intRect, n2);
                    intRect->x += intRect->w;
                    DrawMenu2DSprite(world().btStatus2Texture, Rect(n3 + 372, 72, intRect->w, intRect->h), intRect, n2);
                }
            }
        }
        int screen2 = wepMenu().screen;
        int n2 = 0;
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
            {
                int weaponSlot = wepMenu().weaponSlot;
                n2 = 232 - weaponSlot * 214;
                f = 2.0f + 16.0f * Float(0 - weaponSlot);
                break;
            }
            default:
            {
                int weaponSlot = wepMenu().weaponSlot;
                n2 = fptosi(80.0f - Float(weaponSlot * 214));
                f = 2.0f + (-11.0f + 16.0f * Float(0 - weaponSlot));
                break;
            }
            }
        }
        Float weaponSelectScroll = world().weaponSelectScroll;
        world().weaponSelectScroll = weaponSelectScroll + (Float(n2) - weaponSelectScroll) / 4.0f;
        Float weaponSelectSpeed = world().weaponSelectSpeed;
        world().weaponSelectSpeed = weaponSelectSpeed + (f - weaponSelectSpeed) / 4.0f;
        int alpha = n;
        switch (wepMenu().step)
        {
        case 1:
        case 2:
            alpha = n;
            break;
        case 3:
            alpha = n - 9;
            break;
        case 4:
        {
            int stepFrames = wepMenu().stepFrames;
            alpha = stepFrames * 5;
            break;
        }
        }
        if (alpha < 0)
            alpha = 0;
        if (alpha >= 129)
            alpha = 128;
        int weaponSelectScroll2 = fptosi(world().weaponSelectScroll);
        BtlWeaponDraw(weaponSelectScroll2, world().weaponSelectSpeed, wepMenu().character, alpha);
        if (!flag)
            RepairAndLevelUpDraw(78, 324, n);
        MenuTextureReload(world().battleMenuReadBlock);
        int screen3 = wepMenu().screen;
        if (uint32_t(screen3) < 12)
        {
            jumpTable();
            switch (screen3)
            {
            case 0:
                if (world().menuUserStatus->partySize < 2)
                    break;
                DrawBtlMenuLRCursor(230, 18, 150, n);
                break;
            case 3:
            case 6:
                DrawDngYesNoDialog(136, 221, 128);
                MenuHelpWinDraw(70, 140, 10.0f, 1.4f, 100);
                commonMenuMes1().fitToText = 0;
                commonMenuMes1().alpha = 128;
                MenuTextureReload(commonMenuMes1().fontTexture);
                DrawMenuClsMes(CommonMenuMes1, 88, 146);
                break;
            case 4:
                DrawDngYesNoDialog(136, 243, 128);
                commonMenuMes1().anchorMode = -1;
                commonMenuMes1().fitToText = 1;
                commonMenuMes1().alpha = 128;
                DrawMenuClsMes(CommonMenuMes1, 80, 152);
                break;
            default:
            {
                MenuTextureReload(world().battleMenuReadBlock);
                DrawPersonalBoard(340, 120, wepMenu().boardKind, n, 0);
                CommonTrushDraw(562, 268, n);
                if (world().menuHaveData->itemId < 81)
                    break;
                MenuTextureReload(world().menuTexBlock);
                int x = fptosi(world().sysCur.x);
                DrawMenuVibeItem(x, fptosi(world().sysCur.y), 2, -12, 128);
                break;
            }
            case 7:
            {
                AllFadeForMenu(64);
                DrawBtlMenuLRCursor(344, 110, 212, n);
                EnableBuildUpModel(AddressOf(weaponMenuDrawFrame, buildUps[0]), GetNowSelectWeapon());
                Pointer<WeaponHave> nowSelectWeapon = GetNowSelectWeapon();
                DrawWeaponTagBoard(364, 120, nowSelectWeapon, 1, weaponMenuDrawFrame->buildUps[wepMenu().boardCursor * 2], 128);
                [[fallthrough]];
            }
            case 5:
                DrawBuildUpWeaponSelect(88, 156, wepMenu().boardCursor);
                break;
            case 2:
                DrawWeaponTagBoard(394, 100, GetNowSelectWeapon(), 0, 0, 128);
                [[fallthrough]];
            case 1:
                if (GetNowSelectWeapon().address)
                    DrawWeaponSelectDialog(112, 112, alpha);
                break;
            }
        }
        int weaponSlot = wepMenu().weaponSlot;
        if (weaponSlot < 0)
            wepMenu().weaponSlot = 0;
        if (weaponSlot >= 10)
            wepMenu().weaponSlot = 9;
        int weaponHoleNum = GetWeaponHoleNum(world().menuWeapon[weaponSlot].weaponId);
        copyBlock(AddressOf(weaponMenuDrawFrame, screenXY[0]), 0x293370, 48, 16);
        int boardCursor = int16_t(uint16_t(wepMenu().boardCursor));
        int n3 = int16_t(boardCursor * 26);
        weaponMenuDrawFrame->screenXY[3] = n3 + 112;
        int elemChoice = wepMenu().elemChoice;
        weaponMenuDrawFrame->screenXY[5] = elemChoice * 24 + 134;
        int screenXY = n3 + 220;
        weaponMenuDrawFrame->screenXY[7] = screenXY;
        weaponMenuDrawFrame->screenXY[9] = n3 + 242;
        int n4 = boardCursor << 3;
        int screenXY2 = int16_t(uint16_t(commonMenuMes1().cellH)) + (((((n4 + boardCursor) << 1) + boardCursor) << 1) + 186);
        weaponMenuDrawFrame->screenXY[11] = screenXY2;
        weaponMenuDrawFrame->screenXY[13] = screenXY;
        weaponMenuDrawFrame->screenXY[15] = screenXY2;
        int n5 = n4 - boardCursor;
        weaponMenuDrawFrame->screenXY[18] = 144 - weaponHoleNum * 18 + n5 * 6;
        int screen4 = wepMenu().screen;
        int screenXY3 = weaponMenuDrawFrame->screenXY[screen4 * 2];
        int screenXY4 = weaponMenuDrawFrame->screenXY[screen4 * 2 + 1];
        int step2 = wepMenu().step;
        if (step2 == 12)
        {
            screenXY3 = 180;
            screenXY4 = 158;
        }
        if (step2 == 13)
        {
            screenXY3 = 369;
            int yesNoChoice = wepMenu().yesNoChoice;
            screenXY4 = yesNoChoice * 26 + 190;
        }
        copyBlock(intRect2, 0x2933a0, 192, 32);
        weaponMenuDrawFrame->cursorRects[1].x = screenXY3 + 25;
        int y = screenXY4 - 6;
        weaponMenuDrawFrame->cursorRects[1].y = y;
        weaponMenuDrawFrame->cursorRects[2].x = screenXY3 + 26;
        weaponMenuDrawFrame->cursorRects[2].y = y;
        int x = screenXY3 + 24;
        weaponMenuDrawFrame->cursorRects[3].x = x;
        weaponMenuDrawFrame->cursorRects[3].y = y;
        weaponMenuDrawFrame->cursorRects[4].x = x;
        weaponMenuDrawFrame->cursorRects[4].y = y;
        weaponMenuDrawFrame->cursorRects[5].x = x;
        int y2 = screenXY4 - 8;
        weaponMenuDrawFrame->cursorRects[5].y = y2;
        weaponMenuDrawFrame->cursorRects[6].x = x;
        weaponMenuDrawFrame->cursorRects[6].y = y;
        weaponMenuDrawFrame->cursorRects[7].x = x;
        weaponMenuDrawFrame->cursorRects[7].y = y2;
        weaponMenuDrawFrame->cursorRects[8].x = screenXY3 + 18;
        weaponMenuDrawFrame->cursorRects[8].y = screenXY4 - 24;
        int x2 = screenXY3 + 12;
        weaponMenuDrawFrame->cursorRects[9].x = x2;
        weaponMenuDrawFrame->cursorRects[9].y = y2;
        weaponMenuDrawFrame->cursorRects[10].x = x2;
        weaponMenuDrawFrame->cursorRects[10].y = y2;
        Float y3 = asFloat(intRect2[screen4].y);
        Float w = asFloat(intRect2[screen4].w);
        Float h = asFloat(intRect2[screen4].h);
        weaponMenuDrawFrame->cursor.x = intRect2[screen4].x;
        weaponMenuDrawFrame->cursor.y = y3.bits;
        weaponMenuDrawFrame->cursor.w = w.bits;
        weaponMenuDrawFrame->cursor.h = h.bits;
        Pointer<WeaponHave> nowSelectWeapon = GetNowSelectWeapon();
        if (nowSelectWeapon && nowSelectWeapon->weaponId < 257)
        {
            weaponMenuDrawFrame->cursor.x = weaponMenuDrawFrame->cursorRects[11].x;
            weaponMenuDrawFrame->cursor.y = weaponMenuDrawFrame->cursorRects[11].y;
            weaponMenuDrawFrame->cursor.w = weaponMenuDrawFrame->cursorRects[11].w;
            weaponMenuDrawFrame->cursor.h = weaponMenuDrawFrame->cursorRects[11].h;
        }
        if (wepMenu().step == 12)
        {
            weaponMenuDrawFrame->cursor.x = screenXY3 + 25;
            weaponMenuDrawFrame->cursor.y = screenXY4 - 4;
            weaponMenuDrawFrame->cursor.w = 96;
            weaponMenuDrawFrame->cursor.h = 24;
        }
        int screen5 = wepMenu().screen;
        if (screen5 != 11)
        {
            if (screen5 != 10)
            {
                if (screen5 != 9 && screen5 != 5 && screen5 == 1 && wepMenu().boardCursor >= 4)
                {
                    int i = 0;
                    int weaponSlot2 = wepMenu().weaponSlot;
                    int nowWeaponStatusValue = NowWeaponStatusValue(world().menuWeapon + weaponSlot2);
                    for (int boardCursor2 = 4; turn(wepMenu().boardCursor >= boardCursor2); boardCursor2++)
                    {
                        if (nowWeaponStatusValue & (1 << ((boardCursor2 - 3) & 31)))
                            i += 26;
                    }
                    screenXY4 = i + 190;
                    weaponMenuDrawFrame->cursor.y = screenXY4 - 6;
                }
            }
            else
            {
                int boardPage = wepMenu().boardPage;
                if (boardPage != 2)
                {
                    if (boardPage == 1)
                    {
                        int boardCursor2 = wepMenu().boardCursor;
                        int n6 = boardCursor2 % 5;
                        screenXY3 = n6 * 40 + 340;
                        int boardScroll = wepMenu().boardScroll;
                        int n7 = (boardCursor2 - boardScroll * 5) / 5;
                        screenXY4 = n7 * 40 + 126;
                    }
                }
                else
                {
                    screenXY3 = 544;
                    screenXY4 = 272;
                }
                weaponMenuDrawFrame->cursor.x = screenXY3 + 12;
                weaponMenuDrawFrame->cursor.y = screenXY4 - 8;
                weaponMenuDrawFrame->cursor.h = 38;
                weaponMenuDrawFrame->cursor.w = 38;
            }
        }
        else
        {
            int row = wepMenu().row;
            switch (wepMenu().column)
            {
            case 0:
                if (row < 2)
                {
                    screenXY3 = 36;
                    screenXY4 = row * 20 + 276;
                    weaponMenuDrawFrame->cursor.w = 202;
                }
                else
                {
                    screenXY3 = 42;
                    screenXY4 = ((row - 2) << 4) + 328;
                    weaponMenuDrawFrame->cursor.w = 196;
                }
                break;
            case 1:
                screenXY3 = 42;
                screenXY4 = row * 24 + 274;
                weaponMenuDrawFrame->cursor.w = 196;
                break;
            case 2:
            {
                int n6 = row / 5;
                screenXY3 = n6 * 104 + 40;
                int n7 = row % 5;
                screenXY4 = n7 * 24 + 274;
                weaponMenuDrawFrame->cursor.w = 102;
                break;
            }
            }
            weaponMenuDrawFrame->cursor.x = screenXY3 + 28;
            weaponMenuDrawFrame->cursor.y = screenXY4 - 6;
            weaponMenuDrawFrame->cursor.h = 24;
        }
        Pointer<AttachList> menuUserStatus = AddressOf(world().menuUserStatus, attachStock[0]);
        int screen6 = wepMenu().screen;
        int x3;
        if (screen6 <= 0)
            x3 = 64;
        else if (world().menuHaveData->itemId >= 81)
        {
            screenXY3 += 18;
            screenXY4 += 14;
            x3 = 128;
        }
        else if ((screen6 != 9 || world().menuWeapon[weaponSlot].attach[wepMenu().boardCursor].itemId < 81) && (screen6 != 10 || menuUserStatus[wepMenu().boardCursor].itemId < 81))
            x3 = 64;
        else
        {
            screenXY3 += 10;
            screenXY4 += 24;
            x3 = 96;
        }
        Float x4 = world().sysCur.x;
        world().sysCur.x = x4 + (Float(screenXY3) - x4) / 4.0f;
        Float y4 = world().sysCur.y;
        world().sysCur.y = y4 + (Float(screenXY4) - y4) / 4.0f;
        int step3 = wepMenu().step;
        if (step3 == 14 || step3 == 11)
        {
            commonMenuMes1().anchorMode = 5;
            MenuTextureReload(commonMenuMes1().fontTexture);
            ClsMes_Step(CommonMenuMes1);
            ClsMes_DrawMesWin(CommonMenuMes1);
            return;
        }
        if (step3 == 10 || step3 == 9 || step3 == 8 || step3 == 7 || step3 == 4 || step3 == 2 || step3 == 1)
        {
            commonMenuMes1().anchorMode = -1;
            return;
        }
        int kind = 0;
        if (!screen6)
            kind = 1;
        if (step3 == 13)
        {
            DrawDngYesNoDialog(400, 190, 128);
            Float lang4And5 = asFloat(weaponMenuMesOffsets().lang4And5);
            int lang6 = weaponMenuMesOffsets().lang6;
            copyBytes(AddressOf(weaponMenuDrawFrame, mesOffsets[0]), 0x293460, 8);
            *AddressOf(weaponMenuDrawFrame, mesOffsets[8]).as<uint32_t>() = lang4And5.bits;
            *value = lang6;
            commonMenuMes1().anchorMode = -1;
            int menuLanguage = world().menuLanguage;
            commonMenuMes1().x = Pointer<WeaponMenuDrawFrame>(menuLanguage * 2 + bytes.address)->mesOffsets[0] + 400;
            commonMenuMes1().y = Pointer<WeaponMenuDrawFrame>(menuLanguage * 2 + bytes.address)->mesOffsets[1] + 190;
            MenuTextureReload(commonMenuMes1().fontTexture);
            ClsMes_Step(CommonMenuMes1);
            ClsMes_DrawMesWin(CommonMenuMes1);
        }
        DrawMenuWaku(Float(weaponMenuDrawFrame->cursor.x), Float(weaponMenuDrawFrame->cursor.y), weaponMenuDrawFrame->cursor.w, weaponMenuDrawFrame->cursor.h, kind, world().stayTexture, 128);
        int flag2 = 1;
        if (x3 >= 128)
            flag2 = 0;
        int x5 = fptosi(world().sysCur.x);
        DrawMenuObjectVibe(x5, fptosi(world().sysCur.y), flag2, x3);
    }

    // void DrawWepVolumeDisplay(int, int, WEAPON_HAVE *, int): a weapon's values' bars drawn.
    DC_FUNCTION(0x1f92d0, "DrawWepVolumeDisplay__FiiP11WEAPON_HAVEi", void, DrawWepVolumeDisplay, (int x, int y, Pointer<WeaponHave> weaponHave, int alpha))
    {
        Frame<0x220> frame;
        Pointer<DrawWepVolumeDisplayFrame> drawWepVolumeDisplayFrame(frame + 0x0);
        Pointer<WeaponHave> weaponHave2(frame + 0xb0);
        Pointer<IntRect> intRect(frame + 0x1b0);
        Pointer<IntRect> intRect2(frame + 0x1c0);
        Pointer<ScreenRect> screenRect(frame + 0x1d0);
        World &w = world();
        Pointer<WeaponData> weaponData = GetWeaponData(weaponHave->weaponId);
        if (!weaponData)
            return;
        WeaponAllValueSet(weaponHave, weaponHave2, 0);
        *intRect = {272, 204, 16, 16};
        *intRect2 = {x, y, intRect->w, intRect->h};
        copyBytes(screenRect, 0x293040, 16);
        int element = weaponHave->element;
        if (element < 5)
        {
            DrawMenu2DSprite(w.charaFaceTexture, Rect(x, y - 16, 32, 16), Rect(224, element << 4, 32, 16), alpha);
        }
        copyBytes(AddressOf(drawWepVolumeDisplayFrame, values[0]), 0x293050, 16);
        drawWepVolumeDisplayFrame->values[0] = weaponHave2->attack;
        drawWepVolumeDisplayFrame->values[1] = weaponHave2->endurance;
        drawWepVolumeDisplayFrame->values[2] = weaponHave2->speed;
        drawWepVolumeDisplayFrame->values[3] = weaponHave2->magic;
        Float nowWeaponRate = GetNowWeaponRate(weaponHave2);
        copyBytes(AddressOf(drawWepVolumeDisplayFrame, maxima[0]), 0x293060, 16);
        drawWepVolumeDisplayFrame->maxima[0] = weaponData->attackMax;
        drawWepVolumeDisplayFrame->maxima[3] = weaponData->magicMax;
        drawWepVolumeDisplayFrame->maxima[0] = fptosi(Float(drawWepVolumeDisplayFrame->maxima[0]) * nowWeaponRate);
        drawWepVolumeDisplayFrame->maxima[3] = fptosi(Float(drawWepVolumeDisplayFrame->maxima[3]) * nowWeaponRate);
        int i = 0;
        while (turn(i < 4))
        {
            int maxima = drawWepVolumeDisplayFrame->maxima[i];
            if (maxima < drawWepVolumeDisplayFrame->values[i])
                drawWepVolumeDisplayFrame->values[i] = maxima;
            DrawMenu2DSprite(w.wepStatusTexture, intRect2, intRect, alpha);
            int width = screenRect->width;
            DrawMenuNumber(drawWepVolumeDisplayFrame->values[i], intRect2->x + intRect->w + width * 3 - 2, intRect2->y + 2, w.wepStatusTexture, screenRect, 1, alpha);
            i++;
            int h = intRect->h;
            intRect2->y += h;
            intRect->y += h;
        }
    }

    // void RepairAndLevelUpDraw(int, int, int): the repair and level-up board drawn.
    DC_FUNCTION(0x2007b0, "RepairAndLevelUpDraw__Fiii", void, RepairAndLevelUpDraw, (int a0, int y, int alpha))
    {
        Frame<0xd0> frame;
        Pointer<uint32_t> values(frame + 0xc0);
        Pointer<int> u(frame + 0xc8);
        Pointer<int> value(frame + 0xcc);
        World &w = world();
        MenuHelpWinDraw(a0 - 10, y, 10.7f, 2.2f, alpha);
        int y2 = y + 14;
        MenuTextureReload(w.battleMenuReadBlock);
        copyBytes(values, 0x2a2080, 8);
        for (int i = 0; turn(i < 2); i++)
        {
            int item = values[i];
            int nowItemNum = GetNowItemNum(int16_t(item), w.menuItems);
            Pointer<CTexture> retCTex = RetCTex(int16_t(item), u, value);
            int y3 = *value;
            DrawMenu2DSprite(retCTex, Rect(a0 + 16, y2, 32, 32), Rect(*u, y3, 32, 32), alpha);
            DrawMenu2DSprite(w.btStatus2Texture, Rect(a0 + 154, y2 + 8, 16, 16), Rect(96, 88, 16, 16), alpha);
            int penX = a0 + 192;
            if (nowItemNum / 10 > 0)
                penX += numberSprite().digitW >> 1;
            DrawMenuNumber(nowItemNum, penX, y2 + 8, w.stayTexture, AddressOf(g_NumberSprite, gap000[16]), 2, alpha);
            y2 += 34;
        }
        MenuTextureReload(commonMenuMes3().fontTexture);
        int x = a0 + 54;
        commonMenuMes3().lines[0].x = x;
        commonMenuMes3().lines[0].y = y + 12;
        int x2 = a0 + 74;
        commonMenuMes3().lines[1].x = x2;
        commonMenuMes3().lines[1].y = y + 28;
        commonMenuMes3().lines[2].x = x;
        commonMenuMes3().lines[2].y = y + 46;
        commonMenuMes3().lines[3].x = x2;
        commonMenuMes3().lines[3].y = y + 62;
        commonMenuMes3().fitToText = 0;
        if (commonMenuMes3().mesId != 423)
            ClsMes_MakeMesWin(CommonMenuMes3, 423);
        commonMenuMes3().alpha = alpha;
        ClsMes_Step(CommonMenuMes3);
        ClsMes_DrawMesWin(CommonMenuMes3);
    }

    // void DrawDngYesNoDialog(int, int, int): the yes / no dialog drawn.
    DC_FUNCTION(0x1f3fe0, "DrawDngYesNoDialog__Fiii", void, DrawDngYesNoDialog, (int x, int y, int alpha))
    {
        Frame<0x70> frame;
        Pointer<IntRect> intRect(frame + 0x50);
        Pointer<IntRect> intRect2(frame + 0x60);
        *intRect = {x, y, 96, 32};
        *intRect2 = {0, 0, 96, 32};
        for (int i = 0; turn(i < 2); i++)
        {
            DrawMenu2DSprite(world().btStatus2Texture, intRect, intRect2, alpha);
            intRect->y += 28;
            intRect2->y += 32;
        }
    }

    // void InitWeaponSelect(int, int): the weapon select set up: the character's weapons, the scroll
    // (weaponSelectScroll, weaponSelectSpeed), the models.
    DC_FUNCTION(0x1fc750, "InitWeaponSelect__Fii", void, InitWeaponSelect, (int openMode, int character2))
    {
        World &w = world();
        InitPersonalBoardMode(w.menuUserStatus, AddressOf(g_WepMenu, gap014[0]), 1, 2);
        wepMenu().openMode = openMode;
        wepMenu().screen = 0;
        wepMenu().character = character2;
        if (openMode != 2)
        {
            if (openMode != 1)
            {
                if (!openMode)
                {
                    wepMenu().step = 1;
                    w.menuHaveData = AddressOf(g_WepMenu, gap030[20]).as<HaveItem>();
                }
            }
            else
                wepMenu().step = 0;
        }
        wepMenu().stepFrames = 0;
        StartReadWepMDS(w.menuModelBuffer, character2);
        w.menuWeaponModelRead = 0;
        w.menuWeapon = AddressOf(w.menuUserStatus, charaWeapons[character2].weapons[0]);
        for (int i = 0; turn(i < 10); i++)
        {
            Pointer<WeaponHave> menuWeapon = w.menuWeapon;
            if (menuWeapon[i].weaponId < 257)
            {
                memset(menuWeapon + i, 0, 248);
                w.menuWeapon[i].weaponId = -1;
            }
        }
        wepMenu().weaponSlot = uint8_t(w.menuUserStatus->weaponSlots[character2]);
        int weaponSlot = wepMenu().weaponSlot;
        if (weaponSlot < 0 || weaponSlot >= 10)
            wepMenu().weaponSlot = 0;
        w.sysCur.x = 235.0f;
        w.sysCur.y = 165.0f;
        wepMenu().character = character2;
        for (int i = 0; turn(i < 6); i++)
        {
            int n = SysChara[i].chara - wepMenu().character;
            SysChara[i].x = Float(n * 110 + 270);
            SysChara[i].y = 14.0f;
        }
        int weaponSlot2 = wepMenu().weaponSlot;
        w.weaponSelectScroll = Float(232 - weaponSlot2 * 214);
        w.weaponSelectSpeed = 2.0f + 16.0f * Float(0 - weaponSlot2);
        w.weaponSelectWave = 3.1415927f;
        wepMenu().stepMessage = -1;
        menuWepLevelUp().buildModelFlag = 0;
        ClsMes_Preset(CommonMenuMes3, 1);
        commonMenuMes3().cellW = GetMenuCommonFontW(w.menuLanguage, -1);
        commonMenuMes3().frameStyle = 0;
        atoraNameMes().numberZero = 0;
        atoraNameMes().numberNarrow = 0;
        atoraNameMes().cellW = GetMenuCommonFontW(w.menuLanguage, -1);
        atoraNameMes().frameStyle = 0;
        atoraNameMes().shiftPunct = 1;
        memset(atoraNameMes().glyphBuf, 0, 256);
        for (int number = 0; turn(number < 10); number++)
        {
            AtoraNameMes->textVars[number] = -1;
            AtoraNameMes->numbers[number] = 0;
        }
        atoraNameMes().maxCols = 16;
        ClsMes_Preset(AtoraNameMes, 4);
        atoraNameMes().mesId = -1;
        MenuClsMes_InitData(g_MenuMes);
        menuMes().windowPtr[11] = 16;
        menuMes().windowPtr[12] = 16;
    }

    // void ExitWeaponMenuSelect(): the weapon select left: its models freed, the menu's weapon kept.
    DC_FUNCTION(0x1fcb20, "ExitWeaponMenuSelect__Fv", void, ExitWeaponMenuSelect, ())
    {
        World &w = world();
        int chara2 = w.menuUserStatus->chara;
        if (!w.menuMode && chara2 == wepMenu().character)
            DngWeaponEquipModelBuild(chara2, w.menuWeaponModel, w.menuModelBuffer);
        CTextureManager_DeleteTextureBlock(TexManager, w.menuWeaponModel);
        CTextureManager_CleanUpTextureList(TexManager);
        BtlMenuTexBlockEnter();
        w.battleMenuFlag = 18;
        commonMenuMes3().cols = 70;
        commonMenuMes3().rows = 10;
        commonMenuMes3().lineCount = 0;
        commonMenuMes3().textWidthPx = 0;
        commonMenuMes3().textHeightPx = 0;
        commonMenuMes3().fade = 0.0f;
        commonMenuMes3().fadeIn = 1;
        commonMenuMes3().textSpeed = commonMenuMes3().textSpeedNormal;
        commonMenuMes3().pageEnd = 0;
        commonMenuMes3().shownChars = 0.0f;
        commonMenuMes3().entriesDone = 0;
        commonMenuMes3().pageStart = 0;
        commonMenuMes3().pageLast = 0;
        ClsMes_InitMesWinTbl(CommonMenuMes3);
        commonMenuMes3().clutDefault = commonMenuMes3().clutNow;
        commonMenuMes3().waitFrames = 0;
        commonMenuMes3().pageFrames = 0;
        commonMenuMes3().pageAutoFrames = 0;
        commonMenuMes3().mesId = -1;
        commonMenuMes3().alpha = 128;
        for (int i = 0; turn(i < 10); i++)
            CommonMenuMes3->textVars[i] = -1;
        for (int number = 0; turn(number < 8); number++)
            CommonMenuMes3->numbers[number] = 0;
        commonMenuMes3().number = 0;
        commonMenuMes3().numberSigned = 0;
        commonMenuMes3().numberZero = 1;
        commonMenuMes3().numberNarrow = 0;
        commonMenuMes3().extraW = -1;
        commonMenuMes3().extraH = -1;
        commonMenuMes3().cursorLine = -1;
        commonMenuMes3().cursorY = 0;
        commonMenuMes3().cursorOnly = 0;
        for (int line = 0; turn(line < 10); line++)
        {
            CommonMenuMes3->lines[line].x = -1;
            CommonMenuMes3->lines[line].y = -1;
        }
        ClsMes_Preset(CommonMenuMes3, 1);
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
        Pointer<WeaponMenuSelectFrame> weaponMenuSelectFrame(frame + 0x0);
        World &w = world();
        int way = -1;
        int step = wepMenu().step;
        if (step != 2)
        {
            if (step == 1)
                way = 0;
        }
        else
            way = 1;
        int toFromSelect = ToFromSelect(way);
        int menuWeaponModelRead = w.menuWeaponModelRead;
        if (menuWeaponModelRead == 1)
        {
            w.menuChara++;
            if (w.menuChara >= 4)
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
                w.menuWeaponModelRead = EnterWeaponModel(wepMenu().character, w.menuWeaponModel, wepMenu().weaponSlot);
                BtlMenuTexBlockEnter();
                w.menuChara = 0;
                wepMenu().stepFrames = 0;
            }
            if (menuWepLevelUp().buildModelFlag == 1)
            {
                WeaponModelBuildFunc(wepMenu().character, w.menuWeaponModel);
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
        int step2 = wepMenu().step;
        if (uint32_t(step2) < 15)
        {
            jumpTable();
            switch (step2)
            {
            case 1:
                if (Float(wepMenu().stepFrames) <= 18.0f || !toFromSelect || !w.menuWeaponModelRead)
                    break;
                w.battleMenuFlag = 2;
                wepMenu().step = 0;
                wepMenu().stepFrames = 0;
                break;
            case 2:
                if (wepMenu().stepFrames < 21 || !toFromSelect)
                    break;
                ExitWeaponMenuSelect();
                break;
            case 3:
            case 6:
                break;
            case 7:
            case 8:
            case 9:
            case 10:
            {
                if (menuWepLevelUp().lockFlag || !CGamePad_Down(GamePad, 96))
                    break;
                int menuKind = menuWepLevelUp().menuKind;
                if (menuKind != 6 && menuKind != 3 && menuKind != 9 && menuKind != 11)
                    break;
                Pointer<WeaponHave> weapon = menuWepLevelUp().weaponPtr;
                int step3 = wepMenu().step;
                if (step3 != 10 && step3 != 9)
                {
                    if (step3 != 8)
                    {
                        if (step3 == 7)
                        {
                            CWeaponLevelUp_SetLevelUpWeaponData(g_MenuWepLevelUp);
                            weapon->level++;
                            weapon->starTotal += menuWepLevelUp().expGain;
                            for (int i = 0; turn(i < 6); i++)
                                memset(AddressOf(weapon, attach[i]), 0, 32);
                        }
                    }
                    else
                    {
                        int character2 = wepMenu().character;
                        int weaponSlots = w.menuUserStatus->weaponSlots[character2];
                        if (wepMenu().weaponSlot == weaponSlots || w.menuWeapon[weaponSlots].weaponId < 257)
                            EquipDefaultWeapon(character2);
                        menuWepLevelUp().hideMessage = 0;
                    }
                }
                if (wepMenu().step != 10)
                    CWeaponLevelUp_SetSnd(g_MenuWepLevelUp, menuWepLevelUp().soundA, menuWepLevelUp().soundB, 7);
                CWeaponLevelUp_Initialize(g_MenuWepLevelUp);
                wepMenu().step = 0;
                break;
            }
            case 11:
                if (!CGamePad_Down(GamePad, 96))
                    break;
                wepMenu().step = 0;
                wepMenu().stepMessage = -1;
                break;
            case 12:
                if (CGamePad_Down(GamePad, 64))
                {
                    Pointer<WeaponHave> nowSelectWeapon = GetNowSelectWeapon();
                    if (IsDefaultWeapon(nowSelectWeapon->weaponId) >= 0)
                    {
                        ComMenuSePlay(2);
                        wepMenu().step = 14;
                    }
                    else if (nowSelectWeapon->weaponId == 268 && !GetMenuHebikiriFlag())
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
                else if (CGamePad_Down(GamePad, 32800))
                {
                    wepMenu().step = 0;
                    ComMenuSePlay(0);
                }
                if (wepMenu().step)
                    break;
                wepMenu().boardCursor = 0;
                break;
            case 13:
                if (CGamePad_Down(GamePad, 20480))
                {
                    if (wepMenu().yesNoChoice)
                        wepMenu().yesNoChoice = 0;
                    else
                        wepMenu().yesNoChoice = 1;
                    ComMenuSePlay(0);
                }
                if (CGamePad_Down(GamePad, 64))
                {
                    if (!wepMenu().yesNoChoice)
                    {
                        Pointer<WeaponHave> nowSelectWeapon = GetNowSelectWeapon();
                        if (IsDefaultWeapon(nowSelectWeapon->weaponId) >= 0)
                            ComMenuSePlay(2);
                        else
                        {
                            InitHaveWep(nowSelectWeapon);
                            ComMenuSePlay(1);
                            wepMenu().step = 0;
                            int character2 = wepMenu().character;
                            if (wepMenu().weaponSlot == w.menuUserStatus->weaponSlots[character2])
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
                else if (CGamePad_Down(GamePad, 32800))
                {
                    wepMenu().step = 0;
                    ComMenuSePlay(0);
                }
                if (wepMenu().step)
                    break;
                wepMenu().boardCursor = 0;
                wepMenu().screen = 0;
                break;
            default:
                if (!CGamePad_Down(GamePad, 96))
                    break;
                wepMenu().step = 0;
                break;
            case 5:
                if (w.weaponSelectWave >= 3.1415927f)
                    wepMenu().step = 0;
                [[fallthrough]];
            case 4:
                if (wepMenu().stepFrames >= 26)
                    wepMenu().step = 0;
                [[fallthrough]];
            case 0:
            {
                int weaponSlot = wepMenu().weaponSlot;
                int boardCursor = wepMenu().boardCursor;
                int screen = wepMenu().screen;
                int character2 = wepMenu().character;
                int elemChoice = wepMenu().elemChoice;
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
                if (weaponSlot != wepMenu().weaponSlot || (screen == wepMenu().screen && boardCursor != wepMenu().boardCursor) || character2 != wepMenu().character || elemChoice != wepMenu().elemChoice)
                    ComMenuSePlay(0);
                break;
            }
            }
        }
        int buildMes = 0;
        int buildUps = -1;
        int weaponMsgNo = -499;
        int level = 0;
        Pointer<CDngStatusData> menuUserStatus = w.menuUserStatus;
        int weaponSlot = wepMenu().weaponSlot;
        Pointer<WeaponHave> menuWeapon = w.menuWeapon;
        if (int((menuWeapon + weaponSlot).address))
            weaponMsgNo = GetWeaponMsgNo2(menuWeapon[weaponSlot].weaponId);
        uint64_t screens8To11 = weaponMenuScreenMes().screens8To11;
        copyBytes(AddressOf(weaponMenuSelectFrame, screenMes[0]), 0x2932c0, 16);
        *AddressOf(weaponMenuSelectFrame, screenMes[8]).as<uint64_t>() = screens8To11;
        weaponMenuSelectFrame->screenMes[1] = int16_t(uint16_t(wepMenu().boardCursor)) + 104;
        int elemChoice = wepMenu().elemChoice;
        weaponMenuSelectFrame->screenMes[2] = elemChoice + 130;
        int screenMes = weaponMsgNo + 500;
        weaponMenuSelectFrame->screenMes[3] = screenMes;
        weaponMenuSelectFrame->screenMes[4] = screenMes;
        weaponMenuSelectFrame->screenMes[5] = screenMes;
        weaponMenuSelectFrame->screenMes[6] = screenMes;
        int column = wepMenu().column;
        int n = column + 2;
        int row = wepMenu().row;
        weaponMenuSelectFrame->screenMes[11] = row + (n * 10 + 100);
        int screen = wepMenu().screen;
        int screenMes2 = weaponMenuSelectFrame->screenMes[screen];
        if (screen >= 3 && screen < 8)
        {
            int half08 = weaponMenuSelectTable().half08;
            copyBytes(AddressOf(weaponMenuSelectFrame, buildMes[0]), 0x2932d8 /* "t" */, 8);
            weaponMenuSelectFrame->buildMes[4] = half08;
            buildMes = Element(WeaponMenuSelectFrame, buildMes, int(AddressOf(weaponMenuSelectFrame, stepMes[screen + 9]).address));
            if (menuWepLevelUp().mode != -1)
                buildMes = commonMenuMes1().mesId;
        }
        if (uint32_t(screen) < 12)
        {
            jumpTable();
            switch (screen)
            {
            case 0:
            {
                int weaponId = menuWeapon[weaponSlot].weaponId;
                if (weaponId >= 257)
                {
                    screenMes2 = GetWeaponMsgNo2(weaponId) + 500;
                    level = menuWeapon[weaponSlot].level;
                }
                break;
            }
            case 1:
            {
                int step3 = wepMenu().step;
                if (step3 == 14 || step3 == 13 || step3 == 12)
                    screenMes2 = 164;
                break;
            }
            case 2:
                if (menuWeapon[weaponSlot].element == int8_t(elemChoice))
                    screenMes2 += 21;
                break;
            case 3:
            case 4:
            case 6:
            case 8:
                break;
            case 5:
            case 7:
            {
                EnableBuildUpModel(AddressOf(weaponMenuSelectFrame, buildUps[0]), menuWeapon + weaponSlot);
                int i = 0;
                do
                {
                    int buildUps2 = weaponMenuSelectFrame->buildUps[i * 2];
                    if (buildUps2 == -1)
                        break;
                    loopTurned();
                    Pointer<ItemInfo> commonItemInfo = GetCommonItemInfo(buildUps2);
                    if (commonItemInfo)
                    {
                        weaponMenuSelectFrame->buildUps[i * 2] = uint16_t(commonItemInfo->message);
                        if (!weaponMenuSelectFrame->buildUps[i * 2 + 1])
                            weaponMenuSelectFrame->buildUps[i * 2] = 2;
                    }
                    i++;
                } while (i < 5);
                if (wepMenu().screen == 5)
                {
                    int boardCursor = wepMenu().boardCursor;
                    int buildUps2 = weaponMenuSelectFrame->buildUps[boardCursor * 2 + 1];
                    if (buildUps2)
                    {
                        screenMes2 = 174;
                        buildUps = weaponMenuSelectFrame->buildUps[boardCursor * 2];
                    }
                    if (!int16_t(buildUps2))
                        screenMes2 = 173;
                }
                break;
            }
            case 9:
            {
                int boardCursor = wepMenu().boardCursor;
                int itemId = menuWeapon[weaponSlot].attach[boardCursor].itemId;
                if (itemId >= 81)
                {
                    screenMes2 = itemId + 500;
                    level = GetAttachVolumeForMsg(AddressOf(menuWeapon + weaponSlot, attach[boardCursor]));
                    if (itemId == 90)
                        buildUps = GetWeaponMsgNo2(menuWeapon[weaponSlot].attach[wepMenu().boardCursor].weaponId);
                }
                else
                {
                    Pointer<WeaponData> weaponData = GetWeaponData(menuWeapon[weaponSlot].weaponId);
                    if (int8_t(*Pointer<uint8_t>(wepMenu().boardCursor + weaponData.address + 11)) == 2)
                        screenMes2 = 112;
                    else
                        screenMes2 = 113;
                }
                break;
            }
            case 10:
            {
                int boardPage = wepMenu().boardPage;
                if (boardPage == 2)
                    screenMes2 = 190;
                else if (boardPage == 1)
                {
                    int itemId = w.menuHaveData->itemId;
                    if (itemId >= 81)
                    {
                        screenMes2 = itemId + 500;
                        level = GetAttachVolumeForMsg(AddressOf(g_WepMenu, gap030[288]));
                        if (w.menuHaveData->itemId == 90)
                            buildUps = GetWeaponMsgNo2(wepMenu().attachMsgItem);
                    }
                    else
                    {
                        int boardCursor = wepMenu().boardCursor;
                        int itemId2 = menuUserStatus->attachStock[boardCursor].itemId;
                        if (itemId2 >= 81)
                        {
                            screenMes2 = itemId2 + 500;
                            level = GetAttachVolumeForMsg(AddressOf(menuUserStatus, attachStock[boardCursor]));
                            int boardCursor2 = wepMenu().boardCursor;
                            if (menuUserStatus->attachStock[boardCursor2].itemId == 90)
                                buildUps = GetWeaponMsgNo2(menuUserStatus->attachStock[boardCursor2].weaponId);
                        }
                    }
                }
                break;
            }
            default:
                if (int8_t(column) == 1 && menuWeapon[weaponSlot].element == int8_t(row))
                    screenMes2 += 21;
                break;
            }
        }
        int step3 = wepMenu().step;
        if (step3 == 11)
        {
            Float steps8And9 = asFloat(weaponMenuStepMes().steps8And9);
            copyBytes(AddressOf(weaponMenuSelectFrame, stepMes[0]), 0x2932f0, 16);
            *AddressOf(weaponMenuSelectFrame, stepMes[8]).as<uint32_t>() = steps8And9.bits;
            buildMes = weaponMenuSelectFrame->stepMes[wepMenu().stepMessage];
        }
        if (step3 == 13)
            buildMes = 165;
        if (step3 == 14)
        {
            buildMes = 166;
            if (menuWeapon[weaponSlot].weaponId == 268 && !GetMenuHebikiriFlag())
                buildMes = 167;
        }
        int mesId = commonMenuMes2().mesId;
        if (mesId == screenMes2)
        {
            int number = commonMenuMes2().number;
            if (number == level && (mesId != 590 || (commonMenuMes2().textVars[0] == buildUps + 100 && number == level)))
                goto L2;
        }
        commonMenuMes2().numberSigned = 1;
        commonMenuMes2().numberZero = 0;
        if (buildUps > 0)
            commonMenuMes2().textVars[0] = buildUps + 100;
        commonMenuMes2().number = level;
        commonMenuMes2().mesId = -1;
        ClsMes_MakeMesWin(CommonMenuMes2, screenMes2);
    L2:
        int flag = 0;
        int screen2 = wepMenu().screen;
        if (screen2 != 5 && screen2 != 7)
        {
            if (menuWepLevelUp().mode == -1)
            {
                for (int line = 0; turn(line < 4); line++)
                {
                    CommonMenuMes1->textVars[line] = -1;
                    if (line >= 0 && line < 10)
                    {
                        CommonMenuMes1->lines[line].x = -1;
                        CommonMenuMes1->lines[line].y = -1;
                    }
                }
            }
        }
        else
        {
            for (int shownWeapon = 0; turn(shownWeapon < 3); shownWeapon++)
            {
                weaponMenuSelectFrame->shownWeapons[shownWeapon] = CommonMenuMes1->textVars[shownWeapon];
                int shownWeapons = weaponMenuSelectFrame->shownWeapons[shownWeapon];
                int buildUps2 = weaponMenuSelectFrame->buildUps[shownWeapon * 2];
                int textVars = buildUps2 + 100;
                if (shownWeapons != textVars && shownWeapons >= 101)
                    flag = 1;
                int buildUps3 = weaponMenuSelectFrame->buildUps[shownWeapon * 2 + 1];
                if (buildUps3 == 1)
                    CommonMenuMes1->textVars[shownWeapon] = textVars;
                else if (!buildUps3)
                    CommonMenuMes1->textVars[shownWeapon] = 2;
                if (buildUps2 <= 0)
                    CommonMenuMes1->textVars[shownWeapon] = -1;
            }
        }
        int mesId2 = commonMenuMes1().mesId;
        if ((mesId2 == buildMes || menuWepLevelUp().mode != -1) && ((screen2 != 5 && screen2 != 7) || !flag) && (mesId2 == buildMes || wepMenu().step != 11) && (mesId2 == buildMes || wepMenu().step != 13))
        {
            if (mesId2 == buildMes)
                return;
            if (wepMenu().step != 14)
                return;
        }
        int step4 = wepMenu().step;
        if (step4 == 14 || step4 == 13 || step4 == 11)
            commonMenuMes1().fitToText = 1;
        commonMenuMes1().mesId = -1;
        ClsMes_MakeMesWin(CommonMenuMes1, buildMes);
    }

    // int NowWeaponStatusValue(WEAPON_HAVE *): a weapon's status value now.
    DC_FUNCTION(0x1fbeb0, "NowWeaponStatusValue__FP11WEAPON_HAVE", int, NowWeaponStatusValue, (Pointer<WeaponHave> weaponHave))
    {
        Frame<0x50> frame;
        Pointer<NowWeaponStatusValueFrame> nowWeaponStatusValueFrame(frame + 0x0);
        if (!weaponHave)
            return 0;
        int n = 0;
        if (weaponHave->abs >= GetWeaponMaxExp(weaponHave) || GetNowItemNum(178, world().menuItems) > 0)
            n = 2;
        if (WeaponStatusBreakEnable(weaponHave))
            n = n | 4;
        int n2 = n | 8;
        nowWeaponStatusValueFrame->buildUpCount = 0;
        if (WeaponStatusBuildUp(weaponHave, AddressOf(nowWeaponStatusValueFrame, buildUpCount)) > 0 && !GetNowWeaponAttachNum(weaponHave) && nowWeaponStatusValueFrame->buildUpCount > 0)
            n2 = n2 | 16;
        if (IsNotBuildUpWeapon(weaponHave->weaponId))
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
        Pointer<HaveItem> menuHaveData = w.menuHaveData;
        int itemId = menuHaveData->itemId;
        if (itemId < 81)
        {
            Pointer<CMenuCursor> menuCursor = CSaveData_GetMenuCursor(w.saveDataPtr);
            if (!menuCursor->reset)
            {
                menuCursor->screen[2] = uint16_t(wepMenu().screen);
                menuCursor->cursor[2] = wepMenu().boardCursor;
            }
            wepMenu().screen = 1;
            wepMenu().boardCursor = 1;
            wepMenu().attachPicked = 0;
            GetNowSelectWeapon();
            if (w.menuMode)
                return;
            if (w.menuUserStatus->chara != 3)
                return;
            if (wepMenu().character != 3)
                return;
            StartReadBG();
            DngWepEffectReadStart();
            return;
        }
        int kind = menuHaveData->kind;
        Pointer<AttachList> attachList;
        if (kind != 9)
        {
            if (kind == 10)
                attachList = AddressOf(w.menuUserStatus, attachStock[menuHaveData->fromSlot]);
        }
        else
        {
            int weaponSlot = wepMenu().weaponSlot;
            attachList = AddressOf(w.menuWeapon + weaponSlot, attach[menuHaveData->fromSlot]);
        }
        if (attachList)
        {
            int itemId2 = attachList->itemId;
            MenuDataSwap5(attachList, AddressOf(g_WepMenu, gap030[288]));
            w.menuHaveData->itemId = itemId2;
            attachList->itemId = itemId;
        }
        Pointer<HaveItem> menuHaveData2 = w.menuHaveData;
        if (menuHaveData2->itemId >= 81)
            return;
        InitHaveData(menuHaveData2);
    }

    // void WeaponNameDraw(int, int, int): the weapon's name drawn.
    DC_FUNCTION(0x1f96d0, "WeaponNameDraw__Fiii", void, WeaponNameDraw, (int y, int a1, int alpha))
    {
        Frame<0xe0> frame;
        Pointer<WeaponNameDrawFrame> weaponNameDrawFrame(frame + 0x0);
        Pointer<IntRect> intRect(frame + 0xc0);
        Pointer<GsTexaReg> gsTexaReg(frame + 0xd8);
        World &w = world();
        MenuTextureReload(atoraNameMes().fontTexture);
        int weaponSlot = wepMenu().weaponSlot - 1;
        for (int number = 0; turn(number < 4); number++)
        {
            weaponNameDrawFrame->textVars[number] = AtoraNameMes->textVars[number];
            weaponNameDrawFrame->numbers[number] = AtoraNameMes->numbers[number];
        }
        int i = fptosi(22.0f + w.weaponSelectScroll + Float(weaponSlot * 214));
        atoraNameMes().numberSigned = 1;
        int weaponMsgNo;
        for (int line = 0; turn(line < 3); line++)
        {
            int level = 0;
            if (i >= -140 && i < 631 && (a1 != 1 || weaponSlot == wepMenu().weaponSlot) && weaponSlot >= 0 && weaponSlot < 10)
            {
                int step = wepMenu().step;
                if (((step != 8 && step != 9) || weaponSlot != wepMenu().weaponSlot) && (wepMenu().screen <= 0 || weaponSlot == wepMenu().weaponSlot) && (step == 10 || step < 8 || step >= 11) && (step != 7 || weaponSlot == wepMenu().weaponSlot))
                {
                    weaponMsgNo = GetWeaponMsgNo(w.menuWeapon + weaponSlot);
                    if (weaponMsgNo < 0 || weaponSlot < 0)
                        weaponMsgNo = 999;
                    if (weaponMsgNo >= 101)
                    {
                        ClsMes_GetMesWidth_system(AtoraNameMes, weaponMsgNo);
                        level = w.menuWeapon[weaponSlot].level;
                    }
                }
                else
                    weaponMsgNo = 999;
            }
            else
                weaponMsgNo = 999;
            int mesWidth_system = ClsMes_GetMesWidth_system(AtoraNameMes, weaponMsgNo);
            AtoraNameMes->textVars[line] = weaponMsgNo;
            AtoraNameMes->numbers[line] = level;
            int x = GetWeaponNamePutX(i + 66, mesWidth_system);
            if (level > 0)
            {
                x -= 8;
                if (level / 10 > 0)
                    x -= 8;
            }
            if (line >= 0 && line < 10)
            {
                AtoraNameMes->lines[line].x = x;
                AtoraNameMes->lines[line].y = y;
            }
            i += 214;
            weaponSlot++;
        }
        for (int line = 0; turn(line < 4); line++)
        {
            if (AtoraNameMes->lines[line].y >= 181)
            {
                AtoraNameMes->lines[line].y = y;
                AtoraNameMes->textVars[line] = 999;
            }
        }
        for (int number = 0; turn(number < 4); number++)
        {
            if (AtoraNameMes->textVars[number] ^ weaponNameDrawFrame->textVars[number] || AtoraNameMes->numbers[number] != weaponNameDrawFrame->numbers[number])
            {
                atoraNameMes().mesId = -1;
                ClsMes_MakeMesWin(AtoraNameMes, 150);
                break;
            }
        }
        atoraNameMes().alpha = alpha;
        ClsMes_Step(AtoraNameMes);
        ClsMes_DrawMesWin(AtoraNameMes);
        if (wepMenu().screen)
            return;
        if (wepMenu().step)
            return;
        Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, 0x29d4e8 /* "frame_image" */, -1);
        if (!texture)
            return;
        int vif1Packet = GetVif1Packet();
        CTextureManager_ReloadTexture(TexManager, vif1Packet, texture->group);
        *Pointer<uint8_t>(texture.address + 44) &= -5;
        gsTexaReg->value = *mgTexa;
        *Pointer<uint8_t>(frame + 0xd9) = (*Pointer<uint8_t>(frame + 0xd9) & -129) | 128;
        *gsTexaReg.as<uint8_t>() = 128;
        MGSetGsTEXA(gsTexaReg);
        *intRect = {0, 330, 260, 118};
        set2DSprite6(GetVif1Packet(), texture, intRect, intRect, 64, 64, 64, alpha & 255);
        MGSetGsTEXA(0);
    }

    // void DrawAallWeapon(int, int, float, CCharacter *, WEAPON_HAVE *, int, int, int): the character's weapons drawn
    // in a ring (weaponSelectWave).
    DC_FUNCTION(0x1fb200, "DrawAallWeapon__FiifP10CCharacterP11WEAPON_HAVEiii", void, DrawAallWeapon, (int a0, int a1, Float x, Pointer<CCharacter> character2, Pointer<WeaponHave> weaponHave, int a5, int holeScale, int alpha))
    {
        Frame<0xe0> frame;
        Pointer<DrawAallWeaponFrame> drawAallWeaponFrame(frame + 0x0);
        Pointer<FVector> vector(frame + 0xa0);
        World &w = world();
        if (weaponHave)
        {
            MenuTextureReload(w.menuWeaponModel);
            Float dptofp2 = 0.0f;
            copyBytes(vector, 0x2931e0, 16);
            vector->x = x;
            if (character2)
            {
                if (a5)
                {
                    vector->y = -1.3f + sinf(w.weaponSelectWave);
                    w.weaponSelectWave += 0.34906587f;
                    if (3.1415927f <= w.weaponSelectWave)
                        w.weaponSelectWave = 3.1415927f;
                    if (3.1415927f != w.weaponSelectWave)
                        dptofp2 = 0.0f;
                }
                int character3 = wepMenu().character;
                vector->x += asFloat(MenuWepPolyOffset[character3 * 10]);
                vector->y += asFloat(MenuWepPolyOffset[character3 * 10 + 1]);
                character2->vtable->setPositionPtr(character2, vector);
                Float f = asFloat(MenuWepPolyOffset[character3 * 10 + 3]);
                character2->vtable->setScaleXyz(character2, f, f, f);
                if (holeScale)
                {
                    uint64_t dpmul2 = dpmul(0x400921fb54442d18, litodp(w.cursorVibeCnt % 219 - 110));
                    dptofp2 = dptofp(dpdiv(dpmul2, litodp(110)));
                }
                int mode = menuWepLevelUp().mode;
                if (mode == -1 || mode == 3 || mode == 2)
                {
                    Float f2 = -1.5707964f;
                    uint64_t fptodp2 = fptodp(f2);
                    if (game_dpfgt(fptodp2, 0x400921fb54442d18))
                        f2 -= 3.1415927f;
                    Float f3 = 0.0f + dptofp2;
                    uint64_t fptodp3 = fptodp(f3);
                    if (game_dpfgt(fptodp3, 0x400921fb54442d18))
                        f3 -= 3.1415927f;
                    Float f4 = 0.62831855f;
                    uint64_t fptodp4 = fptodp(f4);
                    if (game_dpfgt(fptodp4, 0x400921fb54442d18))
                        f4 -= 3.1415927f;
                    character2->vtable->setRotationXyz(character2, f2, f3, f4);
                }
                character2->vtable->draw(character2);
            }
            MenuTextureReload(w.battleMenuReadBlock);
            int screen = wepMenu().screen;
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
                    DrawWepStatus(a0 + 2, a1 + 102, weaponHave, a5, alpha);
                    DrawWepVolumeDisplay(a0, a1 + 20, weaponHave, alpha);
                    break;
                }
            }
            DrawWeaponNameBoard(a0 - 17, a1 - 50, a5, alpha, 128);
            if (a5)
            {
                DrawMenu2DSprite(w.wepStatusTexture, Rect(a0 + 10, a1 - 21, 64, 23), Rect(212, 321, 64, 23), alpha);
            }
            WeaponStarDraw(a0 + 4, a1 + 60, weaponHave, alpha);
            if (holeScale)
            {
                menuMes().x = a0 + 190;
                menuMes().y = a1 + 14;
            }
            else
            {
                menuMes().x = 640;
                menuMes().y = 0;
                WeaponOptionStatusDraw(weaponHave, a0 + 80, a1 - 18, alpha);
            }
            if (holeScale)
            {
                menuMes().x = a0 + 160;
                menuMes().y = a1 + 14;
            }
            else
                WeaponOptionStatusDraw(weaponHave, a0 + 80, a1 - 18, alpha);
            copyBytes(AddressOf(drawAallWeaponFrame, holeScales[0]), 0x2a2070, 8);
            int weaponHoleNum = GetWeaponHoleNum(weaponHave->weaponId);
            int holeScales = fptosi(Float(a0 + 82) - Float(weaponHoleNum * 18 + 10) * drawAallWeaponFrame->holeScales[holeScale]);
            if (wepMenu().screen >= 8)
            {
                DrawWepHole(holeScales, 184, weaponHave, holeScale, alpha);
                MenuTextureReload(w.menuTexBlock);
                DrawWepAttach(holeScales + 14, 190, weaponHave, holeScale, alpha);
            }
        }
    }

    // void BtlWeaponDraw(int, float, int, int): the weapon select drawn.
    DC_FUNCTION(0x1fb760, "BtlWeaponDraw__Fifii", void, BtlWeaponDraw, (int weaponSelectScroll, Float weaponSelectSpeed, int weaponSlot, int alpha))
    {
        Frame<0x260> frame;
        Pointer<uint32_t> value(frame + 0xb0);
        Pointer<FVector> ref(frame + 0xc0);
        Pointer<FVector> pos(frame + 0xd0);
        Pointer<FVector> color2(frame + 0xe0);
        Pointer<FVector> color3(frame + 0xf0);
        Pointer<FMatrix> light2(frame + 0x100);
        Pointer<FMatrix> color4(frame + 0x140);
        Pointer<FVector> vector(frame + 0x180);
        Pointer<FVector> direction(frame + 0x190);
        Pointer<FMatrix> light3(frame + 0x1a0);
        Pointer<FMatrix> color5(frame + 0x1e0);
        Pointer<uint32_t> values(frame + 0x220);
        World &w = world();
        int i = weaponSelectScroll;
        Float f = weaponSelectSpeed;
        *value = w.menuUserStatus->weaponSlots[weaponSlot];
        int weaponSlot2 = wepMenu().weaponSlot;
        copyBytes(ref, 0x2931f0, 32);
        CCamera_SetRef(MenuCamera, ref);
        CCamera_SetPos(MenuCamera, pos);
        MGGetPLight(light2, color4);
        MGGetAmbient(color2);
        color3->z = 80.0f;
        color3->y = 80.0f;
        color3->x = 80.0f;
        copyBytes(vector, 0x293210, 16);
        sceVu0Normalize(direction, vector);
        copyBlock(light3, 0x293220, 64, 16);
        copyBlock(color5, 0x293260, 64, 16);
        light3->m00 = direction->x;
        light3->m10 = direction->y;
        light3->m20 = direction->z;
        MGSetPLight(light3, color5);
        int i2 = 0;
        while (turn(i2 < 10))
        {
            int alpha2 = alpha;
            if (i >= -96)
            {
                int screen = wepMenu().screen;
                if (screen < 8 || i2 == weaponSlot2)
                {
                    if (i >= 631)
                        break;
                    Pointer<WeaponHave> menuWeapon = w.menuWeapon;
                    int flag = 0;
                    if (i2 == *value)
                        flag = 1;
                    int flag2 = 0;
                    if (i2 == weaponSlot2)
                        flag2 = 1;
                    if (flag2)
                    {
                        if (wepMenu().step == 8)
                        {
                            int menuKind = menuWepLevelUp().menuKind;
                            if (menuKind != 6)
                            {
                                if (menuKind == 5)
                                {
                                    alpha2 = fptosi(128.0f - 4.0f * menuWepLevelUp().fade);
                                    if (alpha2 < 0)
                                        alpha2 = 0;
                                }
                            }
                            else
                            {
                                if (menuWepLevelUp().hideMessage)
                                    alpha2 = 0;
                                else
                                    alpha2 = fptosi(menuWepLevelUp().fade);
                                if (alpha2 >= 129)
                                    alpha2 = 128;
                            }
                        }
                        menuMes().alpha = alpha2;
                    }
                    else
                    {
                        if (screen > 0)
                            goto L1;
                        int step = wepMenu().step;
                        int n = step < 7;
                        if (!n)
                            goto L1;
                        if (!n && step < 15)
                            alpha2 = 0;
                    }
                    color3->w = Float(alpha2);
                    MGSetAmbient(color3);
                    if (w.menuWeaponModelRead == 2)
                    {
                        if (menuWeapon[i2].weaponId < 257)
                        {
                            MenuTextureReload(w.battleMenuReadBlock);
                            if (!flag2 || wepMenu().step != 8)
                                DrawMenuNothing(i - 4, 130, 180, 150, 0x29d538 /* "wepstatus" */, 0, alpha2);
                        }
                        else
                        {
                            Pointer<CCharacter> character2(nullptr);
                            if (GetNowTestNo() == 1)
                            {
                                if (flag)
                                {
                                    MenuTextureReload(w.menuTexBlock);
                                    uint64_t chara4And5 = btlWeaponCharaTex().chara4And5;
                                    copyBytes(values, 0x2932a0, 16);
                                    *Pointer<uint64_t>(values.address + 16) = chara4And5;
                                    DrawMenu2DSprite(CTextureManager_GetTexture2(TexManager, values[wepMenu().character], -1), Rect(i + 36, 150, 100, 99), Rect(0, 0, 100, 100), alpha2 * 9 / 40);
                                    MenuTextureReload(w.menuWeaponModel);
                                }
                                int menuWeaponModelFrameNo = GetMenuWeaponModelFrameNo(i2);
                                if (menuWeaponModelFrameNo >= 0)
                                {
                                    character2 = DngWeaponFrm + menuWeaponModelFrameNo;
                                    MenuWeaponSpSet(character2, menuWeapon + i2);
                                }
                            }
                            if (character2)
                                DrawAallWeapon(i, 160, f, character2, menuWeapon + i2, flag, flag2, alpha2);
                        }
                        menuMes().drawFlag = 0;
                        int screen2 = wepMenu().screen;
                        if (screen2)
                        {
                            if (screen2 != 8 && screen2 != 10 && screen2 != 9 && screen2 != 11)
                                menuMes().drawFlag = 1;
                            else
                            {
                                MenuTextureReload(w.battleMenuReadBlock);
                                DrawBtlMenuLRCursor(i - 28, 230, 212, alpha2);
                                DrawWeaponTagBoard(i - 12, 240, menuWeapon + i2, 0, 0, alpha2);
                                WeaponOptionStatusDraw(menuWeapon + i2, i + 80, 142, alpha2);
                            }
                        }
                        else
                            WeaponOptionStatusDraw(menuWeapon + i2, i + 80, 142, alpha2);
                    }
                }
            }
        L1:
            i2++;
            i += 214;
            f += 16.0f;
        }
        MGSetPLight(light2, color4);
        MGSetAmbient(color2);
        if (w.menuWeaponModelRead == 2)
        {
            int flag = 0;
            int screen = wepMenu().screen;
            if (screen == 10 || screen == 9 || screen == 8 || screen == 11)
                flag = 1;
            WeaponNameDraw(114, flag, alpha);
        }
        int screen = wepMenu().screen;
        if (screen != 8 && screen != 10 && screen != 9 && screen != 11)
        {
            int flag = 0;
            if (screen)
                flag = 1;
            FadeTexX(0, 204, 430, 210, 0x29d4e8 /* "frame_image" */, flag);
        }
        if (wepMenu().step == 8)
            return;
        MenuClsMes_Step(g_MenuMes);
        MenuClsMes_Draw1(g_MenuMes, menuMes().x, menuMes().y, menuMes().alpha);
    }

    // void DrawBuildUpWeaponSelect(int, int, int): the build-up's weapon select drawn.
    DC_FUNCTION(0x200a40, "DrawBuildUpWeaponSelect__Fiii", void, DrawBuildUpWeaponSelect, (int x, int a1, int boardCursor))
    {
        Frame<0xb0> frame;
        Pointer<DrawBuildUpWeaponSelectFrame> drawBuildUpWeaponSelectFrame(frame + 0x0);
        Pointer<uint8_t> bytes(frame + 0x0);
        Pointer<int> value(frame + 0xac);
        World &w = world();
        MenuTextureReload(w.battleMenuReadBlock);
        copyBlock(AddressOf(drawBuildUpWeaponSelectFrame, scales[0]), 0x293320 /* "33cA" */, 56, 16);
        Float lang4And5 = asFloat(buildUpSelectMesOffsets().lang4And5);
        int lang6 = buildUpSelectMesOffsets().lang6;
        copyBytes(AddressOf(drawBuildUpWeaponSelectFrame, offsets[0]), 0x293358, 8);
        *AddressOf(drawBuildUpWeaponSelectFrame, offsets[8]).as<uint32_t>() = lang4And5.bits;
        *AddressOf(drawBuildUpWeaponSelectFrame, offsets[12]).as<uint16_t>() = lang6;
        int menuLanguage = w.menuLanguage;
        MenuHelpWinDraw(x - 14 + Pointer<DrawBuildUpWeaponSelectFrame>(menuLanguage * 2 + bytes.address)->offsets[0], a1 - 12 + Pointer<DrawBuildUpWeaponSelectFrame>(menuLanguage * 2 + bytes.address)->offsets[1], drawBuildUpWeaponSelectFrame->scales[menuLanguage].x, drawBuildUpWeaponSelectFrame->scales[menuLanguage].y, 128);
        commonMenuMes1().fitToText = 0;
        commonMenuMes1().lines[0].x = x;
        commonMenuMes1().lines[0].y = a1 - 6;
        int cellH = a1 + commonMenuMes1().cellH;
        commonMenuMes1().lines[1].x = x;
        commonMenuMes1().lines[1].y = cellH - 6;
        int i = cellH + 30;
        int weaponStatusBuildUp = WeaponStatusBuildUp(GetNowSelectWeapon(), value);
        int i2 = 0;
        for (;;)
        {
            if (i2 >= weaponStatusBuildUp)
            {
                MenuTextureReload(commonMenuMes1().fontTexture);
                ClsMes_Step(CommonMenuMes1);
                ClsMes_DrawMesWin(CommonMenuMes1);
                return;
            }
            loopTurned();
            int flag = 0;
            if (i2 == boardCursor)
                flag = 1;
            DrawWeaponNameBoard(x + 16, i, flag, 128, 110);
            int weaponNamePutX = GetWeaponNamePutX(x + 118, ClsMes_GetMesWidth_system(CommonMenuMes1, CommonMenuMes1->textVars[i2]));
            int n = i2 + 2;
            if (n >= 0 && n < 10)
            {
                CommonMenuMes1->lines[i2 + 2].x = weaponNamePutX;
                CommonMenuMes1->lines[i2 + 2].y = i + 5;
            }
            i += 38;
            i2++;
        }
    }

    // void WeaponMenuAttachWepKey(): the attach mode's weapon keys.
    DC_FUNCTION(0x200120, "WeaponMenuAttachWepKey__Fv", void, WeaponMenuAttachWepKey, ())
    {
        Frame<0x260> frame;
        Pointer<WeaponHave> weaponHave(frame + 0x60);
        Pointer<WeaponHave> weaponHave2(frame + 0x160);
        World &w = world();
        int flag = 0;
        Pointer<WeaponHave> nowSelectWeapon = GetNowSelectWeapon();
        if (CGamePad_Down(GamePad, 32768))
        {
            flag = 1;
            int boardCursor = wepMenu().boardCursor;
            if (boardCursor > 0)
                wepMenu().boardCursor = boardCursor - 1;
        }
        int weaponHoleNum = GetWeaponHoleNum(nowSelectWeapon->weaponId);
        int boardCursor = weaponHoleNum - 1;
        if (boardCursor < wepMenu().boardCursor)
        {
            wepMenu().boardCursor = boardCursor;
            if (wepMenu().boardCursor < 0)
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
        if (flag)
            return;
        if (!CGamePad_Down(GamePad, 64))
        {
            if (CGamePad_Down(GamePad, 32))
            {
                ComMenuSePlay(2);
                WepAttachHaveCancel();
                return;
            }
            if (!CGamePad_Down(GamePad, 8192))
            {
                if (CGamePad_Down(GamePad, 128))
                {
                    ComMenuSePlay(2);
                    return;
                }
                if (!CGamePad_Down(GamePad, 16384))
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
            if (wepMenu().boardCursor > 0)
                return;
            wepMenu().boardCursor = 0;
            return;
        }
        if (weaponHoleNum <= 0)
        {
            ComMenuSePlay(2);
            return;
        }
        int boardCursor2 = wepMenu().boardCursor;
        if (w.menuHaveData->itemId < 81)
        {
            if (nowSelectWeapon->attach[boardCursor2].itemId <= 0)
            {
                ComMenuSePlay(2);
                return;
            }
            ComMenuSePlay(6);
            int itemId = w.menuHaveData->itemId;
            int itemId2 = nowSelectWeapon->attach[boardCursor2].itemId;
            MenuDataSwap5(AddressOf(g_WepMenu, gap030[288]), AddressOf(nowSelectWeapon, attach[boardCursor2]));
            w.menuHaveData->itemId = itemId2;
            nowSelectWeapon->attach[boardCursor2].itemId = itemId;
            w.menuHaveData->fromSlot = wepMenu().boardCursor;
            w.menuHaveData->kind = 9;
            WeaponAllValueSet(nowSelectWeapon, weaponHave, 0);
            WeaponMenuCheckElemValue(nowSelectWeapon, weaponHave);
            return;
        }
        Pointer<WeaponData> weaponData = GetWeaponData(nowSelectWeapon->weaponId);
        if (w.menuHaveData->itemId == 90 && weaponData->slots[boardCursor2] != 2)
        {
            ComMenuSePlay(2);
            return;
        }
        ComMenuSePlay(5);
        int itemId = nowSelectWeapon->attach[boardCursor2].itemId;
        int itemId2 = w.menuHaveData->itemId;
        MenuDataSwap5(AddressOf(nowSelectWeapon, attach[boardCursor2]), AddressOf(g_WepMenu, gap030[288]));
        nowSelectWeapon->attach[boardCursor2].itemId = itemId2;
        w.menuHaveData->itemId = itemId;
        w.menuHaveData->fromSlot = wepMenu().boardCursor;
        w.menuHaveData->kind = wepMenu().screen;
        WeaponAllValueSet(nowSelectWeapon, weaponHave2, 0);
        WeaponMenuCheckElemValue(nowSelectWeapon, weaponHave2);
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
            Pointer<WeaponHave> nowSelectWeapon = GetNowSelectWeapon();
            wepMenu().boardCursor = GetWeaponHoleNum(nowSelectWeapon->weaponId) - 1;
            return;
        }
        if (!CGamePad_Down(GamePad, 64))
        {
            if (CGamePad_Down(GamePad, 32))
            {
                ComMenuSePlay(2);
                WepAttachHaveCancel();
                return;
            }
            if (!CGamePad_Down(GamePad, 128))
                return;
            SeitonAttachBoard(AddressOf(w.menuUserStatus, attachStock[0]));
            ComMenuSePlay(1);
            return;
        }
        int boardPage = wepMenu().boardPage;
        if (boardPage != 1)
        {
            if (boardPage != 2)
                return;
            InitHaveData(w.menuHaveData);
            InitHaveAttach(AddressOf(g_WepMenu, gap030[288]));
            ComMenuSePlay(2);
            return;
        }
        Pointer<CDngStatusData> menuUserStatus = w.menuUserStatus;
        int boardCursor = wepMenu().boardCursor;
        if (menuUserStatus->attachStock[boardCursor].itemId < 81 && w.menuHaveData->itemId < 81)
        {
            ComMenuSePlay(2);
            return;
        }
        ComMenuSePlay(1);
        int itemId = w.menuHaveData->itemId;
        int itemId2 = menuUserStatus->attachStock[boardCursor].itemId;
        MenuDataSwap5(AddressOf(menuUserStatus, attachStock[boardCursor]), AddressOf(g_WepMenu, gap030[288]));
        w.menuHaveData->itemId = itemId2;
        menuUserStatus->attachStock[boardCursor].itemId = itemId;
        w.menuHaveData->fromSlot = wepMenu().boardCursor;
        w.menuHaveData->kind = 10;
        Pointer<HaveItem> menuHaveData = w.menuHaveData;
        if (menuHaveData->itemId >= 81)
        {
            wepMenu().attachPicked = 1;
            return;
        }
        InitHaveData(menuHaveData);
        InitHaveAttach(AddressOf(g_WepMenu, gap030[288]));
    }

    // void DrawWepStatus(int, int, WEAPON_HAVE *, int, int): a weapon's status drawn.
    DC_FUNCTION(0x1f91f0, "DrawWepStatus__FiiP11WEAPON_HAVEii", void, DrawWepStatus, (int x, int a1, Pointer<WeaponHave> weapon, int a3, int alpha))
    {
        Frame<0x80> frame;
        Pointer<ScreenRect> screenRect(frame + 0x50);
        int y = 0;
        if (a3)
            y = 52;
        DrawMenu2DSprite(world().wepStatusTexture, Rect(x, a1 + 1, 172, 51), Rect(212, y, 172, 52), alpha);
        copyBytes(screenRect, 0x293030, 16);
        screenRect->x = x + 62;
        screenRect->y = a1 + 15;
        DrawWepDamageDraw(screenRect, weapon, alpha);
    }

    // void DrawWeaponNameBoard(int, int, int, int, int): the weapon's name board drawn.
    DC_FUNCTION(0x1f9580, "DrawWeaponNameBoard__Fiiiii", void, DrawWeaponNameBoard, (int x, int a1, int a2, int alpha, int a4))
    {
        Frame<0x90> frame;
        Pointer<IntRect> intRect(frame + 0x30);
        Pointer<IntRect> intRect2(frame + 0x40);
        Pointer<IntRect> intRect3(frame + 0x50);
        Pointer<IntRect> intRect4(frame + 0x60);
        Pointer<IntRect> intRect5(frame + 0x70);
        Pointer<IntRect> intRect6(frame + 0x80);
        World &w = world();
        intRect->x = x;
        int y = a1 + 1;
        intRect->y = y;
        intRect->w = 40;
        intRect->h = 31;
        *intRect2 = {x + 40, y, 153, 31};
        *intRect3 = {x + 172, y, 32, 31};
        *intRect4 = {224, 424, 40, 32};
        int n = a4 & 255;
        DrawMenu2DSprite2(w.wepStatusTexture, intRect, intRect4, n, a4 & 255, n, alpha);
        *intRect5 = {264, 424, 120, 32};
        int n2 = a4 & 255;
        DrawMenu2DSprite2(w.wepStatusTexture, intRect2, intRect5, n2, n2, n2, alpha);
        *intRect6 = {212, 468, 32, 32};
        int n3 = a4 & 255;
        DrawMenu2DSprite2(w.wepStatusTexture, intRect3, intRect6, n3, n3, n3, alpha);
    }

    // void WepStatusVolumeDraw(RECT, int, int *, int, int, int, int): a status value's bar drawn.
    DC_FUNCTION(0x1f9c20, "WepStatusVolumeDraw__F4RECTiPiiiii", void, WepStatusVolumeDraw, (Pointer<ScreenRect> screenRect, int a1, Pointer<int> a2, int colourSteps, int alpha, int a5, int others))
    {
        Frame<0xd0> frame;
        Pointer<WepStatusVolumeDrawFrame> wepStatusVolumeDrawFrame(frame + 0x0);
        Pointer<SpriteRgba> spriteRgba(frame + 0xb0);
        Pointer<SpriteRgba> spriteRgba2(frame + 0xb4);
        Pointer<SpriteRgba> spriteRgba3(frame + 0xb8);
        Pointer<SpriteRgba> spriteRgba4(frame + 0xbc);
        Float y = asFloat(screenRect->y);
        Float width = asFloat(screenRect->width);
        Float height = asFloat(screenRect->height);
        wepStatusVolumeDrawFrame->rect.x = screenRect->x;
        wepStatusVolumeDrawFrame->rect.y = y.bits;
        wepStatusVolumeDrawFrame->rect.width = width.bits;
        wepStatusVolumeDrawFrame->rect.height = height.bits;
        int y2 = wepStatusVolumeDrawFrame->rect.y;
        int w = fptosi(Float(a2[1] * a1) / Float(*a2));
        if (a1 < w)
            w = a1;
        memcpy(spriteRgba, GetGradationColorInfo2(colourSteps), 16);
        spriteRgba4->alpha = alpha;
        spriteRgba3->alpha = alpha;
        spriteRgba2->alpha = alpha;
        spriteRgba->alpha = alpha;
        DrawMenuColorGradation(Rect(wepStatusVolumeDrawFrame->rect.x, y2, w, 8), spriteRgba, spriteRgba2, spriteRgba3, spriteRgba4);
        fptosi(Float(a2[2] * a1) / Float(*a2));
        fptosi(1.5f * Float(alpha));
        if (a5 == 1 && others > 0)
        {
            DrawMenuNumber3(a2[1], wepStatusVolumeDrawFrame->rect.x + wepStatusVolumeDrawFrame->rect.width, y2 + wepStatusVolumeDrawFrame->rect.height, g_WeaponVolumeNumberRect, world().wepStatusTexture, 2, 220, 0, 0, alpha);
            return;
        }
        DrawMenuNumber(a2[1], wepStatusVolumeDrawFrame->rect.x + wepStatusVolumeDrawFrame->rect.width, y2 + wepStatusVolumeDrawFrame->rect.height, world().wepStatusTexture, g_WeaponVolumeNumberRect, 2, alpha);
    }

    // void DrawLimmitMax(int, int, int): a value's limit mark drawn.
    DC_FUNCTION(0x1f9eb0, "DrawLimmitMax__Fiii", void, DrawLimmitMax, (int x, int y, int a2))
    {
        DrawMenu2DSprite(world().wepStatusTexture, Rect(x, y, 30, 10), Rect(248, 344, 30, 10), a2);
    }

    // void DrawWeaponStatusTag(int, int, WEAPON_HAVE *, int, int, int): the weapon's status tag drawn.
    DC_FUNCTION(0x1fa0b0, "DrawWeaponStatusTag__FiiP11WEAPON_HAVEiii", void, DrawWeaponStatusTag, (int r4, int r5, Pointer<WeaponHave> weaponHave, int a3, int item, int alpha))
    {
        Frame<0x1c0> frame;
        Pointer<DrawWeaponStatusTagFrame> drawWeaponStatusTagFrame(frame + 0x0);
        Pointer<ArgSpills> argSpills(frame + 0xb4);
        Pointer<ArgSpills> argSpills2(frame + 0xbc);
        Pointer<SpriteRgba> spriteRgba(frame + 0xd0);
        Pointer<SpriteRgba> spriteRgba2(frame + 0xd4);
        Pointer<SpriteRgba> spriteRgba3(frame + 0xd8);
        Pointer<SpriteRgba> spriteRgba4(frame + 0xdc);
        Pointer<ScreenRect> screenRect(frame + 0x120);
        Pointer<IntRect> intRect(frame + 0x160);
        Pointer<IntRect> intRect2(frame + 0x1a0);
        argSpills2->r4 = r4;
        argSpills->r5 = Pointer<VillagerInfo>(r5);
        Pointer<WeaponData> weaponData(nullptr);
        if (a3 == 1)
            weaponData = GetWeaponData(item);
        copyBytes(AddressOf(argSpills2, r5), 0x293090, 16);
        drawWeaponStatusTagFrame->penX = argSpills2->r4 + 75;
        drawWeaponStatusTagFrame->penY = AddressOf(argSpills->r5, name[48]).address;
        *Pointer<uint32_t>(frame + 0x1bc) = *Pointer<uint32_t>(0x2a2068);
        Float whp = weaponHave->whp;
        drawWeaponStatusTagFrame->whpNow = fptosi(whp);
        int maxWhp = weaponHave->maxWhp;
        drawWeaponStatusTagFrame->whpMax = maxWhp;
        int penX = drawWeaponStatusTagFrame->penX;
        int penY = drawWeaponStatusTagFrame->penY;
        int whp2 = fptosi(whp);
        drawWeaponStatusTagFrame->whp = whp2;
        if (Float(whp2) < whp)
            drawWeaponStatusTagFrame->whp = fptosi(1.0f + whp);
        int n = maxWhp * 126 / 99;
        int w = drawWeaponStatusTagFrame->whp * n / maxWhp;
        if (w >= 126)
            w = 126;
        MGFillBox(Rect(drawWeaponStatusTagFrame->penX << 4, (penY >> 1) << 4, n << 4, 64), 79, 79, 79, alpha & 255);
        memcpy(spriteRgba, GetGradationColorInfo2(25), 16);
        spriteRgba4->alpha = alpha;
        spriteRgba3->alpha = alpha;
        spriteRgba2->alpha = alpha;
        spriteRgba->alpha = alpha;
        DrawMenuColorGradation(Rect(drawWeaponStatusTagFrame->penX, penY, w, 8), spriteRgba, spriteRgba2, spriteRgba3, spriteRgba4);
        int y = penY + drawWeaponStatusTagFrame->digitStepY;
        for (int i = GetNumberKeta(maxWhp) - 1; turn(i > 0); i--)
            penX += drawWeaponStatusTagFrame->digitStepX;
        DrawMenuNumber(weaponHave->maxWhp, penX, y, world().wepStatusTexture, g_WeaponVolumeNumberRect, 1, alpha);
        int texV = weaponVolumeNumberRect().texV;
        intRect->x = weaponVolumeNumberRect().texU + 120;
        intRect->y = texV;
        intRect->w = 12;
        intRect->h = 12;
        DrawMenu2DSprite(world().wepStatusTexture, Rect(penX - 32, y, 12, 11), intRect, alpha);
        DrawMenuNumber(drawWeaponStatusTagFrame->whp, penX - 32, y, world().wepStatusTexture, g_WeaponVolumeNumberRect, 1, alpha);
        drawWeaponStatusTagFrame->penY += 24;
        int penX2 = drawWeaponStatusTagFrame->penX;
        int penY2 = drawWeaponStatusTagFrame->penY;
        int weaponMaxExp = GetWeaponMaxExp(weaponHave);
        int w2 = (weaponHave->abs << 7) / weaponMaxExp;
        if (w2 >= 127)
            w2 = 126;
        DrawMenu2DSprite(world().wepStatusTexture, Rect(drawWeaponStatusTagFrame->penX, penY2, w2, 8), Rect(256, 120, 8, 8), alpha);
        int y2 = penY2 + drawWeaponStatusTagFrame->digitStepY;
        int numberKeta = GetNumberKeta(weaponMaxExp);
        while (turn(numberKeta >= 2))
        {
            penX2 += weaponVolumeNumberRect().digitW << 1;
            numberKeta--;
        }
        int drawMenuNumber = DrawMenuNumber(weaponMaxExp, penX2, y2, world().wepStatusTexture, g_WeaponVolumeNumberRect, 1, alpha);
        int texV2 = weaponVolumeNumberRect().texV;
        intRect2->x = weaponVolumeNumberRect().texU + 120;
        intRect2->y = texV2;
        intRect2->w = 12;
        intRect2->h = 12;
        DrawMenu2DSprite(world().wepStatusTexture, Rect(drawMenuNumber - 11, y2, 12, 11), intRect2, alpha);
        DrawMenuNumber(weaponHave->abs, drawMenuNumber - 11, y2, world().wepStatusTexture, g_WeaponVolumeNumberRect, 2, alpha);
        copyBytes(AddressOf(drawWeaponStatusTagFrame, values[0]), 0x2930a0, 16);
        drawWeaponStatusTagFrame->values[0] = weaponHave->attack;
        drawWeaponStatusTagFrame->values[1] = weaponHave->endurance;
        drawWeaponStatusTagFrame->values[2] = weaponHave->speed;
        drawWeaponStatusTagFrame->values[3] = weaponHave->magic;
        copyBytes(AddressOf(drawWeaponStatusTagFrame, gains[0]), 0x2930b0, 32);
        if (a3 == 1 && weaponData)
        {
            drawWeaponStatusTagFrame->others[0] = weaponData->attack;
            drawWeaponStatusTagFrame->others[1] = weaponData->endurance;
            drawWeaponStatusTagFrame->others[2] = weaponData->speed;
            drawWeaponStatusTagFrame->others[3] = weaponData->magic;
        }
        Pointer<WeaponData> weaponData2 = GetWeaponData(weaponHave->weaponId);
        copyBytes(AddressOf(drawWeaponStatusTagFrame, maxima[0]), 0x2930d0, 16);
        drawWeaponStatusTagFrame->maxima[0] = weaponData2->attackMax;
        drawWeaponStatusTagFrame->maxima[3] = weaponData2->magicMax;
        if (!a3)
        {
            for (int gain = 0; turn(gain < 4); gain++)
            {
                drawWeaponStatusTagFrame->gains[gain] = GetWeaponAttachStatusUp(weaponHave, gain + 1);
                if (drawWeaponStatusTagFrame->gains[gain] < 0)
                    drawWeaponStatusTagFrame->gains[gain] = 0;
            }
        }
        Float nowWeaponRate = GetNowWeaponRate(weaponHave);
        if (a3 == 1)
            nowWeaponRate = 1.0f;
        if (nowWeaponRate > 1.0f)
        {
            drawWeaponStatusTagFrame->maxima[0] = fptosi(Float(drawWeaponStatusTagFrame->maxima[0]) * nowWeaponRate);
            drawWeaponStatusTagFrame->maxima[3] = fptosi(Float(drawWeaponStatusTagFrame->maxima[3]) * nowWeaponRate);
        }
        copyBytes(screenRect, 0x2930e0, 16);
        screenRect->x = argSpills2->r4 + 74;
        screenRect->y = AddressOf(argSpills->r5, talkEvent).address;
        Float base = asFloat(wepStatusBarValues().base);
        copyBytes(AddressOf(drawWeaponStatusTagFrame, barBase[0]), 0x2930f0, 8);
        drawWeaponStatusTagFrame->barBase[2] = base.bits;
        drawWeaponStatusTagFrame->barBase[0] = 100;
        for (int gain = 0; turn(gain < 4); gain++)
        {
            int flag = 0;
            int values = drawWeaponStatusTagFrame->values[gain];
            drawWeaponStatusTagFrame->barBase[1] = values + drawWeaponStatusTagFrame->gains[gain];
            drawWeaponStatusTagFrame->barBase[1] = fptosi(Float(drawWeaponStatusTagFrame->barBase[1]) * nowWeaponRate);
            int maxima = drawWeaponStatusTagFrame->maxima[gain];
            if (drawWeaponStatusTagFrame->barBase[1] >= maxima)
            {
                drawWeaponStatusTagFrame->barBase[1] = maxima;
                flag = 1;
            }
            drawWeaponStatusTagFrame->barBase[2] = values;
            if (drawWeaponStatusTagFrame->barBase[2] >= maxima)
                drawWeaponStatusTagFrame->barBase[2] = maxima;
            int barBase = fptosi(Float(drawWeaponStatusTagFrame->barBase[1] << 7) / Float(drawWeaponStatusTagFrame->barBase[0]));
            if (barBase >= 129)
                barBase = 128;
            int others = drawWeaponStatusTagFrame->others[gain] - values;
            DrawWeaponStatusWaku(screenRect->x, screenRect->y, barBase, flag);
            WepStatusVolumeDraw(screenRect, 128, AddressOf(drawWeaponStatusTagFrame, barBase[0]), gain + 3, alpha, a3, others);
            if (flag)
                DrawLimmitMax(screenRect->x + 4, screenRect->y + 3, 128);
            screenRect->y += 16;
        }
    }

    // void DrawWeaponElemTag(int, int, WEAPON_HAVE *, int, int, int): the weapon's elements' tag drawn.
    DC_FUNCTION(0x1fa870, "DrawWeaponElemTag__FiiP11WEAPON_HAVEiii", void, DrawWeaponElemTag, (int x, int y, Pointer<WeaponHave> weaponHave, int a3, int item, int r))
    {
        Frame<0x170> frame;
        Pointer<DrawWeaponElemTagFrame> drawWeaponElemTagFrame(frame + 0x0);
        Pointer<uint8_t> bytes(frame + 0x0);
        Pointer<ScreenRect> screenRect(frame + 0xd0);
        World &w = world();
        Pointer<WeaponData> weaponData(nullptr);
        if (a3 == 1)
            weaponData = GetWeaponData(item);
        int element = weaponHave->element;
        if (element < 5)
        {
            int n = element * 24;
            DrawMenu2DSprite(w.wepStatusTexture, Rect(x + 6, y + 36 + n + 1, 44, 24), Rect(212, n + 104, 44, 24), r);
        }
        copyBytes(screenRect, 0x293100, 16);
        screenRect->x = x + 74;
        screenRect->y = y + 48;
        Float nowWeaponRate = GetNowWeaponRate(weaponHave);
        Float elem4 = asFloat(wepElemAttachUp().elem4);
        copyBytes(AddressOf(drawWeaponElemTagFrame, attachUps[0]), 0x293110, 16);
        drawWeaponElemTagFrame->attachUps[4] = elem4.bits;
        Float elem42 = asFloat(wepElemCompare().elem4);
        copyBytes(AddressOf(drawWeaponElemTagFrame, compare[0]), 0x293130, 16);
        drawWeaponElemTagFrame->compare[4] = elem42.bits;
        if (!a3)
        {
            for (int i = 0; turn(i < 5); i++)
                drawWeaponElemTagFrame->attachUps[i] = GetWeaponAttachStatusUp(weaponHave, i + 8);
        }
        if (a3 == 1 && weaponData)
        {
            for (int elementValue = 0; turn(elementValue < 5); elementValue++)
                drawWeaponElemTagFrame->compare[elementValue] = weaponData->elementValues[elementValue];
        }
        Float base = asFloat(wepElemBarValues().base);
        copyBytes(AddressOf(drawWeaponElemTagFrame, barValues[0]), 0x293148, 8);
        drawWeaponElemTagFrame->barValues[2] = base.bits;
        drawWeaponElemTagFrame->barValues[0] = 100;
        for (int elementValue = 0; turn(elementValue < 5); elementValue++)
        {
            int flag = 0;
            drawWeaponElemTagFrame->elementValue = elementValue + weaponHave.address + 23;
            int elementValues = weaponHave->elementValues[elementValue];
            drawWeaponElemTagFrame->elementOffset = elementValue << 2;
            drawWeaponElemTagFrame->barValues[1] = elementValues + Pointer<DrawWeaponElemTagFrame>(drawWeaponElemTagFrame->elementOffset + bytes.address)->attachUps[0];
            drawWeaponElemTagFrame->barValues[1] = fptosi(Float(drawWeaponElemTagFrame->barValues[1]) * nowWeaponRate);
            if (drawWeaponElemTagFrame->barValues[1] >= 99)
            {
                drawWeaponElemTagFrame->barValues[1] = 99;
                flag = 1;
            }
            drawWeaponElemTagFrame->barValues[2] = Element(WeaponHave, elementValues, drawWeaponElemTagFrame->elementValue);
            if (drawWeaponElemTagFrame->barValues[2] >= 99)
                drawWeaponElemTagFrame->barValues[2] = 99;
            Float barValues = Float(drawWeaponElemTagFrame->barValues[1] << 7) / Float(drawWeaponElemTagFrame->barValues[0]);
            fptosi(barValues);
            int barBase = fptosi(barValues);
            DrawWeaponStatusWaku(screenRect->x, screenRect->y, barBase, flag);
            WepStatusVolumeDraw(screenRect, 128, AddressOf(drawWeaponElemTagFrame, barValues[0]), elementValue + 7, r, a3, Pointer<DrawWeaponElemTagFrame>(drawWeaponElemTagFrame->elementOffset + bytes.address)->compare[0] - Element(WeaponHave, elementValues, drawWeaponElemTagFrame->elementValue));
            if (flag)
                DrawLimmitMax(screenRect->x + 2, screenRect->y + 4, 128);
            screenRect->y += 24;
        }
        if (element >= 5)
            return;
        DrawMenu2DSprite(w.wepStatusTexture, Rect(x + 138, y + 48 + element * 24, 66, 21), Rect(212, 400, 66, 22), (r * 110) >> 7);
    }

    // void DrawWeaponTagBoard(int, int, WEAPON_HAVE *, int, int, int): the weapon's tag board drawn.
    DC_FUNCTION(0x1faff0, "DrawWeaponTagBoard__FiiP11WEAPON_HAVEiii", void, DrawWeaponTagBoard, (int x, int y, Pointer<WeaponHave> weaponHave, int a3, int buildUps, int r))
    {
        Frame<0xe0> frame;
        Pointer<IntRect> intRect(frame + 0xc0);
        Pointer<IntRect> intRect2(frame + 0xd0);
        int column = wepMenu().column;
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
            if (wepMenu().screen == 2 && i != 1)
                n3 = 64;
            int n4 = i * 17;
            *intRect2 = {0, n4 * 10, 212, 170};
            *intRect = {x, y, 212, 170};
            int n5 = n3 & 255;
            DrawMenu2DSprite2(world().wepStatusTexture, intRect, intRect2, n5, n5, n5, r);
            i += int(n);
            i2++;
        }
        if (!weaponHave)
            return;
        if (column == 2)
        {
            DrawWeaponVsMonster(x, y, weaponHave, a3, buildUps, r);
            return;
        }
        if (column == 1)
        {
            DrawWeaponElemTag(x, y, weaponHave, a3, buildUps, r);
            return;
        }
        if (column)
            return;
        DrawWeaponStatusTag(x, y, weaponHave, a3, buildUps, r);
    }

    // void DrawWepHole(int, int, WEAPON_HAVE *, int, int): the weapon's attachment slots drawn.
    DC_FUNCTION(0x20b2e0, "DrawWepHole__FiiP11WEAPON_HAVEii", void, DrawWepHole, (int holeScales, int a1, Pointer<WeaponHave> weaponHave, int holeScale, int alpha))
    {
        Frame<0xf0> frame;
        Pointer<IntRect> intRect(frame + 0x90);
        Pointer<uint32_t> values(frame + 0xe0);
        Pointer<uint8_t> bytes2(frame + 0xe3);
        Pointer<uint8_t> bytes3(frame + 0xe6);
        World &w = world();
        if (holeScales < 10)
            return;
        if (holeScales >= 621)
            return;
        if (!weaponHave)
            return;
        Pointer<WeaponData> weaponData = GetWeaponData(weaponHave->weaponId);
        int color2B = wepHoleColors().color2B;
        copyBytes(values, 0x293948, 8);
        bytes3[2] = color2B;
        int x = fptosi(Float(holeScales) + 10.0f);
        Pointer<uint8_t> bytes;
        for (int slot = 0; turn(slot < 6); slot++)
        {
            if (weaponData->slots[slot] - 1 < 0)
                return;
            if (weaponHave->attachBytes[slot] == 3)
            {
                DrawMenu2DSprite(w.wepStatusTexture, Rect(x + 8, a1 + 16, fptosi(26.0f), fptosi(12.0f)), Rect(212, 308, 26, 13), alpha);
            }
            int y = 224;
            int flag = 0;
            if (weaponHave->attach[slot].itemId > 0)
            {
                y = 266;
                flag = 1;
            }
            *intRect = {212, y, 42, 42};
            DrawMenu2DSprite2(w.wepStatusTexture, Rect(x + 1, a1 + 2, 42, 41), intRect, 0, 0, 0, (alpha * 80) >> 7);
            if (weaponData->slots[slot] != 2)
                bytes = values.as<uint8_t>();
            else
            {
                bytes = bytes2.as<uint8_t>();
                if (flag)
                    bytes = bytes3.as<uint8_t>();
            }
            DrawMenu2DSprite2(w.wepStatusTexture, Rect(x, a1 + 1, 42, 41), intRect, *bytes, bytes[1], bytes[2], alpha);
            x += 42;
        }
    }

    // int WeaponDataChangeByRGate(WEAPON_HAVE *, int): a weapon's data changed by the gate; 1 when it changed.
    DC_FUNCTION(0x20fce0, "WeaponDataChangeByRGate__FP11WEAPON_HAVEi", void, WeaponDataChangeByRGate, (Pointer<WeaponHave> weaponHave, int a1))
    {
        World &w = world();
        if (!weaponHave)
            return;
        int flag = 0;
        int i;
        for (i = 0; turn(i < 6); i++)
        {
            if (weaponHave->weaponId == defWeapon_5[i])
                flag = 1;
        }
        if (uint32_t(a1) >= 6)
            printf(0x29e2c8 /* "now %d  ??? \n" */, a1, i);
        else
        {
            jumpTable();
            switch (a1)
            {
            case 0:
                printf(0x29e200 /* "abs full\n" */, a1, i);
                if (flag == 1)
                    printf(0x29e210 /* "this weapon default\n" */);
                else
                    weaponHave->abs = GetWeaponMaxExp(weaponHave);
                break;
            case 1:
                if (IsDefaultWeapon(weaponHave->weaponId) >= 0)
                    printf(0x29e230 /* "default Weapon\n" */, a1, i);
                else
                {
                    int n = rand();
                    int i2 = n & 3;
                    if (n < 0 && i2)
                        i2 -= 4;
                    int n2 = rand() % 3 + 2;
                    switch (i2)
                    {
                    case 0:
                        weaponHave->attack -= n2;
                        if (weaponHave->attack <= 0)
                            weaponHave->attack = 1;
                        break;
                    case 1:
                        weaponHave->endurance -= n2;
                        if (weaponHave->endurance < 0)
                            weaponHave->endurance = 0;
                        break;
                    case 2:
                        weaponHave->speed -= n2;
                        if (weaponHave->speed < 0)
                            weaponHave->speed = 0;
                        break;
                    case 3:
                        weaponHave->magic -= n2;
                        if (weaponHave->magic < 0)
                            weaponHave->magic = 0;
                        break;
                    }
                    LocalWeaponDataChange(AddressOf(weaponHave, elementValues[0]), 5, 2, 3);
                    LocalWeaponDataChange(AddressOf(weaponHave, vsValues[0]), 3, 2, 2);
                    LocalWeaponDataChange(AddressOf(weaponHave, vsValues[3]), 3, 2, 2);
                    LocalWeaponDataChange(AddressOf(weaponHave, vsValues[6]), 4, 2, 2);
                }
                break;
            case 2:
                if (IsDefaultWeapon(weaponHave->weaponId) >= 0)
                    printf(0x29e240 /* "this weapon No.%d is default\n" */, weaponHave->weaponId, i);
                else
                {
                    int n = rand() % 3 + 3;
                    weaponHave->maxWhp += n;
                    if (weaponHave->maxWhp >= 100)
                        weaponHave->maxWhp = 99;
                    printf(0x29e260 /* "WHp up is %d\n" */, n);
                    printf(0x29e270 /* "now MaxWHp is %d\n" */, weaponHave->maxWhp);
                }
                break;
            case 3:
                if (IsDefaultWeapon(weaponHave->weaponId) < 0)
                {
                    int n = rand() % 3 + 3;
                    weaponHave->maxWhp -= n;
                    Float whp = Float(weaponHave->maxWhp);
                    if (whp < weaponHave->whp)
                        weaponHave->whp = whp;
                    if (weaponHave->maxWhp <= 0)
                        weaponHave->maxWhp = 1;
                    printf(0x29e290 /* "WHp down is %d\n" */, n);
                    printf(0x29e270 /* "now MaxWHp is %d\n" */, weaponHave->maxWhp);
                }
                break;
            case 4:
                printf(0x29e2a0 /* "whp cure\n" */, a1, i);
                if (flag == 1)
                {
                    Pointer<CDngStatusData> dunStatus = w.dunStatus;
                    if (dunStatus)
                    {
                        int chara2 = dunStatus->chara;
                        EquipWeaponFrame(DefaultWeapon, chara2, w.dunWeaponFlag);
                        if (chara2 == 5)
                        {
                            w.dunShotEffect = CharaMainEffectCrash;
                            btActStatus().weaponEffectKind = 0;
                        }
                        Pointer<CDngStatusData> dunStatus2 = w.dunStatus;
                        int weaponSlots = dunStatus2->weaponSlots[chara2];
                        MenuWeaponSpSet(MainWeapon, AddressOf(dunStatus2, charaWeapons[chara2].weapons[weaponSlots]));
                        printf(0x29e2b0 /* "equip default Weapon\n" */);
                    }
                }
                else
                    weaponHave->whp = Float(weaponHave->maxWhp);
                break;
            default:
            {
                Float whp = weaponHave->whp / 4.0f;
                weaponHave->whp = whp;
                if (whp < 1.0f)
                    weaponHave->whp = 1.0f;
                break;
            }
            }
        }
    }

    // WEAPON_HAVE *GetNowSelectWeapon(): the weapon selected now (in menuUserStatus).
    DC_FUNCTION(0x1f3f00, "GetNowSelectWeapon__Fv", Pointer<WeaponHave>, GetNowSelectWeapon, ())
    {
        int weaponSlot = wepMenu().weaponSlot;
        return AddressOf(world().menuUserStatus, charaWeapons[wepMenu().character].weapons[weaponSlot]);
    }

    // void DrawNowEquipWeaponMark(int, int, int, int, int): the equipped weapon's mark drawn.
    DC_FUNCTION(0x22f9d0, "DrawNowEquipWeaponMark__Fiiiii", void, DrawNowEquipWeaponMark, (int x, int r5, int top, int bottom, int scale))
    {
        Frame<0x80> frame;
        Pointer<IntRect> intRect(frame + 0x60);
        Pointer<ArgSpills> argSpills(frame + 0x70);
        Pointer<MenuClipV> menuClipV(frame + 0x78);
        Pointer<MenuClipHeight> menuClipHeight(frame + 0x7c);
        World &w = world();
        argSpills->r5 = Pointer<VillagerInfo>(r5);
        menuClipV->v = 192;
        menuClipHeight->height = 40;
        MenuTextureClip(AddressOf(argSpills, r5), menuClipV, menuClipHeight, top, bottom);
        Pointer<VillagerInfo> r52 = argSpills->r5;
        if (int(r52.address + menuClipHeight->height) < top)
            return;
        if (int(r52.address) >= bottom)
            return;
        MenuTextureReload(w.perBrdTexture->group);
        int height = menuClipHeight->height;
        int v = menuClipV->v;
        *intRect = {276, v, 40, height};
        Pointer<VillagerInfo> r53 = argSpills->r5;
        DrawMenu2DSprite(w.perBrdTexture, Rect(x, r53.address, 40, height), intRect, scale);
    }

    // void WeaponAllValueSet(WEAPON_HAVE *, WEAPON_HAVE *, int): a weapon's values (its attack, endurance and
    // attributes) set from another's and its attachments.
    DC_FUNCTION(0x225b60, "WeaponAllValueSet__FP11WEAPON_HAVEP11WEAPON_HAVEi", void, WeaponAllValueSet, (Pointer<WeaponHave> weaponHave, Pointer<WeaponHave> weaponHave2, int a2))
    {
        Frame<0xd0> frame;
        Pointer<WeaponAllValueSetFrame> weaponAllValueSetFrame(frame + 0x0);
        Pointer<uint8_t> bytes(frame + 0x0);
        Pointer<WeaponData> weaponData = GetWeaponData(weaponHave->weaponId);
        if (!weaponData)
            return;
        memset(AddressOf(weaponAllValueSetFrame, sum), 0, 32);
        Float nowWeaponRate = GetNowWeaponRate(weaponHave);
        if (a2)
            nowWeaponRate = 1.0f;
        int statusFlags = weaponHave->statusFlags;
        memcpy(weaponHave2, weaponHave, 248);
        for (int attachByte = 0; turn(attachByte < GetWeaponHoleNum(weaponHave->weaponId)); attachByte++)
        {
            if (weaponData->slots[attachByte] <= 0)
                break;
            Float f = 1.0f;
            if (weaponHave->attachBytes[attachByte] == 3)
                f = 2.0f;
            PlusAttachmentVolume(AddressOf(weaponAllValueSetFrame, sum), AddressOf(weaponHave, attach[attachByte]), f);
            if (weaponHave->attach[attachByte].itemId == 90)
            {
                int statusFlags2 = weaponHave->attach[attachByte].statusFlags;
                if (statusFlags2 && statusFlags2 != 1)
                    statusFlags = statusFlags | statusFlags2;
            }
        }
        weaponHave2->statusFlags = CheckWeaponOptionStatus(statusFlags);
        copyBytes(AddressOf(weaponAllValueSetFrame, maxima[0]), 0x294170, 16);
        weaponAllValueSetFrame->maxima[0] = weaponData->attackMax;
        weaponAllValueSetFrame->maxima[3] = weaponData->magicMax;
        weaponAllValueSetFrame->maxima[0] = fptosi(Float(weaponAllValueSetFrame->maxima[0]) * nowWeaponRate);
        weaponAllValueSetFrame->maxima[3] = fptosi(Float(weaponAllValueSetFrame->maxima[3]) * nowWeaponRate);
        int attack = fptosi(Float(weaponHave2->attack + weaponAllValueSetFrame->sum.values[0]) * nowWeaponRate);
        if (weaponAllValueSetFrame->maxima[0] < attack)
            weaponHave2->attack = weaponAllValueSetFrame->maxima[0];
        else
            weaponHave2->attack = attack;
        int endurance = fptosi(Float(weaponHave2->endurance + weaponAllValueSetFrame->sum.values[1]) * nowWeaponRate);
        if (weaponAllValueSetFrame->maxima[1] < endurance)
            weaponHave2->endurance = *Pointer<uint16_t>(frame + 0xc4);
        else
            weaponHave2->endurance = endurance;
        int speed2 = fptosi(Float(weaponHave2->speed + weaponAllValueSetFrame->sum.values[2]) * nowWeaponRate);
        if (speed2 >= weaponAllValueSetFrame->maxima[2])
            weaponHave2->speed = *Pointer<uint16_t>(frame + 0xc8);
        else
            weaponHave2->speed = speed2;
        int magic = fptosi(Float(weaponHave2->magic + weaponAllValueSetFrame->sum.values[3]) * nowWeaponRate);
        if (weaponAllValueSetFrame->maxima[3] < magic)
            weaponHave2->magic = *Pointer<uint16_t>(frame + 0xcc);
        else
            weaponHave2->magic = magic;
        for (int elementValue = 0; turn(elementValue < 5); elementValue++)
        {
            int elementValues = fptosi(Float(weaponHave2->elementValues[elementValue] + Pointer<WeaponAllValueSetFrame>(elementValue + bytes.address)->sum.elements[0]) * nowWeaponRate);
            if (elementValues >= 99)
                weaponHave2->elementValues[elementValue] = 99;
            else
                weaponHave2->elementValues[elementValue] = elementValues;
        }
        for (int vsValue = 0; turn(vsValue < 10); vsValue++)
        {
            int vsValues = fptosi(Float(weaponHave2->vsValues[vsValue] + Pointer<WeaponAllValueSetFrame>(vsValue + bytes.address)->sum.vsValues[0]) * nowWeaponRate);
            if (vsValues >= 99)
                weaponHave2->vsValues[vsValue] = 99;
            else
                weaponHave2->vsValues[vsValue] = vsValues;
        }
    }

    // void WeaponOptionStatusDraw(WEAPON_HAVE *, int, int, int): a weapon's status page drawn (its values and bars).
    DC_FUNCTION(0x20f7f0, "WeaponOptionStatusDraw__FP11WEAPON_HAVEiii", void, WeaponOptionStatusDraw, (Pointer<WeaponHave> weaponHave, int a1, int a2, int alpha))
    {
        Frame<0xc0> frame;
        Pointer<IntRect> intRect(frame + 0xa0);
        int x = a1;
        int y = a2;
        int statusFlags = weaponHave->statusFlags;
        for (int i = 0; turn(i < 6); i++)
        {
            int statusFlags2 = weaponHave->attach[i].statusFlags;
            if (statusFlags2 && statusFlags2 != 1)
                statusFlags = statusFlags | statusFlags2;
        }
        int weaponOptionStatus = CheckWeaponOptionStatus(statusFlags);
        Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, 0x29e1c8 /* "charaface" */, -1);
        if (!texture)
            return;
        int i = 0;
        *intRect = {236, 80, 20, 20};
        for (int i2 = 1; turn(i2 < 14); i2++)
        {
            if (i2 == 8)
                intRect->x -= intRect->w;
            if (weaponOptionStatus & (1 << (i2 & 31)))
            {
                int i3 = i2;
                if (i2 >= 8)
                    i3 = i2 - 7;
                if (i2 == 8 && i3 == 1)
                    i3++;
                if (i2 == 9 && i3 == 2)
                    i3--;
                intRect->y = intRect->h * (i3 - 1) + 80;
                DrawMenu2DSprite(texture, Rect(x, y, 20, 21), intRect, alpha);
                x += intRect->w;
                i++;
                if (i == 5)
                {
                    x = a1;
                    y += intRect->h;
                }
            }
        }
    }

    // void WeaponStarDraw(int, int, WEAPON_HAVE *, int): a weapon's stars drawn.
    DC_FUNCTION(0x20fa20, "WeaponStarDraw__FiiP11WEAPON_HAVEi", void, WeaponStarDraw, (int a0, int y, Pointer<WeaponHave> weaponHave, int alpha))
    {
        Frame<0xe0> frame;
        Pointer<IntRect> intRect(frame + 0xa0);
        if (!weaponHave)
            return;
        Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, 0x29e1d8 /* "wepstatus" */, -1);
        int starTotal = weaponHave->starTotal;
        if (starTotal >= 50)
            starTotal = 49;
        int x = a0 + 76;
        *intRect = {264, 374, 24, 24};
        int i = 0;
        while (turn(i < starTotal / 10))
        {
            DrawMenu2DSprite(texture, Rect(x, y, intRect->w, intRect->h), intRect, alpha);
            i++;
            x += intRect->w;
        }
        int x2 = a0 - 6;
        int i2 = 0;
        while (turn(i2 < starTotal % 10))
        {
            DrawMenu2DSprite(texture, Rect(x2, y + 22, 20, 20), Rect(266, 354, 20, 20), alpha);
            i2++;
            x2 += 20;
        }
    }

    // void MenuWeaponSpSet(CCharacter *, WEAPON_HAVE *): a weapon's special effect set on the menu's character.
    DC_FUNCTION(0x20cf30, "MenuWeaponSpSet__FP10CCharacterP11WEAPON_HAVE", void, MenuWeaponSpSet, (Pointer<CCharacter> character2, Pointer<WeaponHave> weaponHave))
    {
        if (!character2)
            return;
        if (!weaponHave)
            return;
        if (weaponHave->weaponId != 272)
            return;
        Pointer<CFrame> frame2 = CFrame_SearchFrame(character2->rootFrame, 0x29dd98 /* "w15a" */);
        Pointer<CFrame> frame3 = CFrame_SearchFrame(character2->rootFrame, 0x29dda0 /* "w15b" */);
        if (!frame2)
            return;
        if (!frame3)
            return;
        uint64_t fptodp2 = fptodp(weaponHave->whp);
        uint64_t litodp2 = litodp(weaponHave->maxWhp);
        int drawFlags;
        int drawFlags2;
        if (game_dpfle(fptodp2, dpmul(0x3fc999999999999a, litodp2)))
        {
            drawFlags = 1;
            drawFlags2 = 2;
        }
        else
        {
            drawFlags = 2;
            drawFlags2 = 1;
        }
        frame2->attr.drawFlags = drawFlags2;
        frame3->attr.drawFlags = drawFlags;
    }

    // float GetNowWeaponRate(WEAPON_HAVE *): a weapon's level-up rate (its ABS against its threshold).
    DC_FUNCTION(0x20cdd0, "GetNowWeaponRate__FP11WEAPON_HAVE", Float, GetNowWeaponRate, (Pointer<WeaponHave> weaponHave))
    {
        if (!weaponHave)
            return Float(1.0f);
        if (weaponHave->weaponId != 272)
            return Float(1.0f);
        if (weaponHave->whp <= 0.2f * Float(weaponHave->maxWhp))
            return Float(1.5f);
        return Float(1.0f);
    }

    // int GetWeaponMsgNo(WEAPON_HAVE *): a weapon's message number.
    DC_FUNCTION(0x22a7e0, "GetWeaponMsgNo__FP11WEAPON_HAVE", int, GetWeaponMsgNo, (Pointer<WeaponHave> weaponHave))
    {
        if (!weaponHave)
            return 0;
        int weaponId = weaponHave->weaponId;
        if (weaponId < 257)
            return 999;
        Pointer<ItemInfo> commonItemInfo = GetCommonItemInfo(weaponId);
        return commonItemInfo->message + 100;
    }

    // int GetWeaponMaxExp(WEAPON_HAVE *): the ABS a weapon needs to level up (the cheats' weapon level-up calls it).
    DC_FUNCTION(0x232080, "GetWeaponMaxExp__FP11WEAPON_HAVE", int, GetWeaponMaxExp, (Pointer<WeaponHave> weaponHave))
    {
        if (!weaponHave)
            return 0;
        Pointer<WeaponData> weaponData = GetWeaponData(weaponHave->weaponId);
        if (!weaponData)
            return 1;
        int expBase = int8_t(uint8_t(weaponData->expBase));
        for (int level = 0; turn(level < weaponHave->level); level++)
            expBase += weaponData->expPerLevel;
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
            int frames = w.fishRecord.frames;
            n = (frames << 1) + 64;
            n2 = 128 - (frames << 2);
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
    DC_FUNCTION(0x1f3da0, "GetDefaultWeaponNo__Fi", int, GetDefaultWeaponNo, (int chara2))
    {
        return int16_t(MenuDefaultWeaponNo[chara2]);
    }

    // IsDefaultWeapon(int): it calls GetDefaultWeaponNo.
    DC_FUNCTION(0x1f3dc0, "IsDefaultWeapon__Fi", int, IsDefaultWeapon, (int weaponId))
    {
        for (int i = 0; turn(i < 6); i++)
        {
            int defaultWeaponNo = GetDefaultWeaponNo(i);
            if (defaultWeaponNo == weaponId || defaultWeaponNo + 1 == weaponId)
                return i;
        }
        return -1;
    }

    // SetNowEquipWeaponDataForMsg(int, int): a leaf (no calls).
    DC_FUNCTION(0x1f3e50, "SetNowEquipWeaponDataForMsg__Fii", void, SetNowEquipWeaponDataForMsg, (int nowEquipKind, int nowEquipNumber))
    {
        itemMenuMode().nowEquipKind = nowEquipKind;
        itemMenuMode().nowEquipNumber = nowEquipNumber;
    }

    // GetNowEquipWeaponDataForMsg(int &, int &): it calls GetCommonItemInfo.
    DC_FUNCTION(0x1f3e70, "GetNowEquipWeaponDataForMsg__FRiRi", void, GetNowEquipWeaponDataForMsg, (Pointer<int> out, Pointer<int> out2))
    {
        Pointer<ItemInfo> commonItemInfo = GetCommonItemInfo(itemMenuMode().nowEquipKind);
        if (commonItemInfo)
            *out = commonItemInfo->message;
        else
            *out = 0;
        *out2 = itemMenuMode().nowEquipNumber;
    }

    // GetGradationColorInfo2(int): a leaf (no calls).
    DC_FUNCTION(0x1f3ee0, "GetGradationColorInfo2__Fi", Pointer<SpriteRgba>, GetGradationColorInfo2, (int colourSteps))
    {
        return (MenuColorInfo2 + colourSteps * 16).as<SpriteRgba>();
    }

    // GetWeaponNamePutX(int, int): a leaf (no calls).
    DC_FUNCTION(0x1f96c0, "GetWeaponNamePutX__Fii", int, GetWeaponNamePutX, (int a0, int mesWidth_system))
    {
        return a0 - (mesWidth_system >> 1);
    }

    // DrawWeaponStatusWaku(int, int, int, int): it calls DrawMenuSideGradation.
    DC_FUNCTION(0x1f9e40, "DrawWeaponStatusWaku__Fiiii", void, DrawWeaponStatusWaku, (int x, int y, int barBase, int a3))
    {
        Frame<0x30> frame;
        Pointer<uint8_t> bytes(frame + 0x0);
        Pointer<uint32_t> values(frame + 0x10);
        Pointer<IntRect> intRect(frame + 0x20);
        copyBytes(values, 0x293080, 16);
        *intRect = {x - 1, y - 1, barBase + 2, 10};
        Pointer<SpriteRgba> spriteRgba((a3 << 3) + bytes.address + 16);
        DrawMenuSideGradation(intRect, spriteRgba, spriteRgba + 1);
    }

    // DrawWeaponVsMonster(int, int, WEAPON_HAVE *, int, int, int): it calls GetWeaponData, GetWeaponAttachStatusUp,
    // GetNowWeaponRate, fptosi, DrawWeaponStatusWaku, WepStatusVolumeDraw, DrawLimmitMax.
    DC_FUNCTION(0x1faca0, "DrawWeaponVsMonster__FiiP11WEAPON_HAVEiii", void, DrawWeaponVsMonster, (int x, int y, Pointer<WeaponHave> weaponHave, int a3, int item, int r9))
    {
        Frame<0x150> frame;
        Pointer<DrawWeaponVsMonsterFrame> drawWeaponVsMonsterFrame(frame + 0x0);
        Pointer<ArgSpills> argSpills(frame + 0xb8);
        Pointer<ScreenRect> screenRect(frame + 0xd0);
        argSpills->r9 = Pointer<EditObjectTimer>(r9);
        Pointer<WeaponData> weaponData(nullptr);
        if (a3 == 1)
            weaponData = GetWeaponData(item);
        drawWeaponVsMonsterFrame->firstRowY = y + 48;
        copyBytes(screenRect, 0x293160, 16);
        screenRect->x = x + 34;
        screenRect->y = drawWeaponVsMonsterFrame->firstRowY;
        Float base = asFloat(wepVsMonsterBarValues().base);
        copyBytes(AddressOf(drawWeaponVsMonsterFrame, barMax), 0x293170 /* "d" */, 8);
        drawWeaponVsMonsterFrame->barBase = base.bits;
        copyBlock(AddressOf(drawWeaponVsMonsterFrame, attachUps[0]), 0x293180, 40, 16);
        copyBlock(AddressOf(drawWeaponVsMonsterFrame, dataValues[0]), 0x2931b0, 40, 16);
        if (!a3)
        {
            for (int i = 0; turn(i < 10); i++)
                drawWeaponVsMonsterFrame->attachUps[i] = GetWeaponAttachStatusUp(weaponHave, i + 14);
        }
        if (a3 == 1)
        {
            for (int dataValue = 0; turn(dataValue < 10); dataValue++)
                drawWeaponVsMonsterFrame->dataValues[dataValue] = weaponData->vsValues[dataValue];
        }
        Float nowWeaponRate = GetNowWeaponRate(weaponHave);
        for (int vsValue = 0; turn(vsValue < 10); vsValue++)
        {
            int flag = 0;
            drawWeaponVsMonsterFrame->barValue = weaponHave->vsValues[vsValue] + drawWeaponVsMonsterFrame->attachUps[vsValue];
            drawWeaponVsMonsterFrame->barValue = fptosi(Float(drawWeaponVsMonsterFrame->barValue) * nowWeaponRate);
            if (drawWeaponVsMonsterFrame->barValue >= 99)
            {
                flag = 1;
                drawWeaponVsMonsterFrame->barValue = 99;
            }
            drawWeaponVsMonsterFrame->barBase = weaponHave->vsValues[vsValue];
            if (drawWeaponVsMonsterFrame->barBase >= 99)
                drawWeaponVsMonsterFrame->barBase = 99;
            Float f = Float(drawWeaponVsMonsterFrame->barValue << 6) / Float(drawWeaponVsMonsterFrame->barMax);
            fptosi(f);
            int barBase = fptosi(f);
            DrawWeaponStatusWaku(screenRect->x, screenRect->y, barBase, flag);
            WepStatusVolumeDraw(screenRect, 64, AddressOf(drawWeaponVsMonsterFrame, barMax), vsValue + 12, argSpills->r9.address, a3, drawWeaponVsMonsterFrame->dataValues[vsValue] - weaponHave->vsValues[vsValue]);
            if (flag)
                DrawLimmitMax(screenRect->x + 30, screenRect->y + 4, 128);
            screenRect->y += 24;
            if (vsValue == 4)
            {
                screenRect->x = x + 138;
                screenRect->y = drawWeaponVsMonsterFrame->firstRowY;
            }
        }
    }

    // EnableWeaponElemNone(int): it calls WhoIsWeaponEquip.
    DC_FUNCTION(0x1fbfd0, "EnableWeaponElemNone__Fi", int, EnableWeaponElemNone, (int item))
    {
        if (WhoIsWeaponEquip(item) == 3)
            return 1;
        if (uint32_t(item - 368) >= 2 && item != 371 && item != 373)
            return 0;
        return 2;
    }

    // WeaponMenuCheckElemValue(WEAPON_HAVE *, WEAPON_HAVE *): it calls EnableWeaponElemNone, SetWeaponElementStatus,
    // printf.
    DC_FUNCTION(0x1fc050, "WeaponMenuCheckElemValue__FP11WEAPON_HAVEP11WEAPON_HAVE", void, WeaponMenuCheckElemValue, (Pointer<WeaponHave> weaponHave, Pointer<WeaponHave> weaponHave2))
    {
        int element = weaponHave->element;
        if (element >= 0 && element < 5 && weaponHave2->elementValues[element] <= 0)
            weaponHave->element = 5;
        if (weaponHave->element == 5 && EnableWeaponElemNone(weaponHave->weaponId))
            SetWeaponElementStatus(weaponHave);
        printf(0x29d890 /* "now active elem = %d\n" */, weaponHave->element);
        printf(0x29d8b0 /* "now active vol  = %d\n" */, int8_t(*Pointer<uint8_t>(weaponHave->element + weaponHave.address + 23)));
    }

    // WeaponMenuKastumSelectUp(int, int): a leaf (no calls).
    DC_FUNCTION(0x1fde70, "WeaponMenuKastumSelectUp__Fii", int, WeaponMenuKastumSelectUp, (int boardCursor, int nowWeaponStatusValue))
    {
        if (!boardCursor)
            boardCursor = 7;
        while (turn(boardCursor >= 4))
        {
            if (nowWeaponStatusValue & (1 << ((boardCursor - 4) & 31)))
                return boardCursor - 1;
            boardCursor--;
        }
        return 3;
    }

    // WeaponMenuKastumSelectDown(int, int): a leaf (no calls).
    DC_FUNCTION(0x1fded0, "WeaponMenuKastumSelectDown__Fii", int, WeaponMenuKastumSelectDown, (int a0, int nowWeaponStatusValue))
    {
        while (turn(a0 < 7))
        {
            if (nowWeaponStatusValue & (1 << ((a0 - 3) & 31)))
                return a0;
            a0++;
        }
        return 0;
    }

    // WeaponMenuActWepKey(): it calls CGamePad::Down, ComMenuSePlay, WepAttachHaveCancel.
    DC_FUNCTION(0x1ffa90, "WeaponMenuActWepKey__Fv", void, WeaponMenuActWepKey, ())
    {
        if (CGamePad_Down(GamePad, 8192))
        {
            wepMenu().screen = 10;
            int boardScroll = wepMenu().boardScroll;
            wepMenu().boardCursor = boardScroll * 5 + 10;
            return;
        }
        if (CGamePad_Down(GamePad, 16384))
        {
            wepMenu().screen = 11;
            wepMenu().row = 0;
            return;
        }
        if (!CGamePad_Down(GamePad, 32))
            return;
        ComMenuSePlay(2);
        WepAttachHaveCancel();
    }

    // WeaponMenuTagKey(): it calls GetNowSelectWeapon, GetWeaponHoleNum, CGamePad::Down, ComMenuSePlay,
    // WeaponAllValueSet, WeaponMenuCheckEnableSetElem, WepAttachHaveCancel.
    DC_FUNCTION(0x1ffb60, "WeaponMenuTagKey__Fv", void, WeaponMenuTagKey, ())
    {
        Frame<0x130> frame;
        Pointer<WeaponMenuTagKeyFrame> weaponMenuTagKeyFrame(frame + 0x0);
        Pointer<WeaponHave> weaponHave(frame + 0x30);
        int flag = 0;
        int columnRows = int16_t(*Pointer<uint16_t>(0x2a207c /* "\n" */));
        *Pointer<uint32_t>(frame + 0x128) = *Pointer<uint32_t>(0x2a2078);
        weaponMenuTagKeyFrame->columnRows[2] = columnRows;
        if (wepMenu().row < 0)
            wepMenu().row = 0;
        int column = wepMenu().column;
        if (weaponMenuTagKeyFrame->columnRows[column] < wepMenu().row)
            wepMenu().row = *AddressOf(weaponMenuTagKeyFrame, columnRows[column]).as<uint8_t>();
        Pointer<WeaponHave> nowSelectWeapon = GetNowSelectWeapon();
        GetWeaponHoleNum(nowSelectWeapon->weaponId);
        switch (wepMenu().column)
        {
        case 0:
            if (CGamePad_Down(GamePad, 4096))
            {
                flag = 1;
                int row = wepMenu().row;
                if (row > 0)
                    wepMenu().row = row - 1;
                else if (wepMenu().attachPicked)
                    wepMenu().screen = 9;
                else
                    wepMenu().screen = 8;
            }
            else if (CGamePad_Down(GamePad, 16384))
            {
                flag = 1;
                int row = wepMenu().row;
                if (row < weaponMenuTagKeyFrame->columnRows[wepMenu().column])
                    wepMenu().row = row + 1;
            }
            else if (CGamePad_Down(GamePad, 64))
            {
                flag = 1;
                ComMenuSePlay(2);
            }
            break;
        case 1:
            if (CGamePad_Down(GamePad, 4096))
            {
                flag = 1;
                int row = wepMenu().row;
                if (row > 0)
                    wepMenu().row = row - 1;
                else if (wepMenu().attachPicked)
                    wepMenu().screen = 9;
                else
                    wepMenu().screen = 8;
            }
            else if (CGamePad_Down(GamePad, 16384))
            {
                flag = 1;
                int row = wepMenu().row;
                if (row < weaponMenuTagKeyFrame->columnRows[wepMenu().column])
                    wepMenu().row = row + 1;
            }
            else if (CGamePad_Down(GamePad, 64))
            {
                flag = 1;
                Pointer<WeaponHave> nowSelectWeapon2 = GetNowSelectWeapon();
                WeaponAllValueSet(nowSelectWeapon2, weaponHave, 0);
                if (WeaponMenuCheckEnableSetElem(nowSelectWeapon2, weaponHave, wepMenu().row))
                    ComMenuSePlay(2);
                else
                    ComMenuSePlay(1);
            }
            break;
        case 2:
            if (CGamePad_Down(GamePad, 4096))
            {
                flag = 1;
                int row = wepMenu().row;
                if (row % 5)
                    wepMenu().row = row - 1;
                else if (wepMenu().attachPicked)
                    wepMenu().screen = 9;
                else
                    wepMenu().screen = 8;
            }
            else if (CGamePad_Down(GamePad, 16384))
            {
                flag = 1;
                int row = wepMenu().row;
                if (row % 5 != 4)
                    wepMenu().row = row + 1;
            }
            else if (CGamePad_Down(GamePad, 32768))
            {
                flag = 1;
                int row = wepMenu().row;
                if (row >= 5)
                    wepMenu().row = row - 5;
            }
            else if (CGamePad_Down(GamePad, 64))
            {
                flag = 1;
                ComMenuSePlay(2);
            }
            break;
        }
        if (flag)
            return;
        if (CGamePad_Down(GamePad, 32))
        {
            ComMenuSePlay(2);
            WepAttachHaveCancel();
            return;
        }
        if (!CGamePad_Down(GamePad, 8192))
            return;
        int column2 = wepMenu().column;
        if (column2 == 1 || !column2)
        {
            wepMenu().screen = 10;
            int boardScroll = wepMenu().boardScroll + 2;
            wepMenu().boardCursor = boardScroll * 5;
            return;
        }
        if (column2 != 2)
            return;
        int row = wepMenu().row;
        if (row < 5)
        {
            wepMenu().row = row + 5;
            return;
        }
        wepMenu().screen = 10;
        int boardScroll = wepMenu().boardScroll + 2;
        wepMenu().boardCursor = boardScroll * 5;
    }

    // WeaponStatusBreakEnable(WEAPON_HAVE *): a leaf (no calls).
    DC_FUNCTION(0x20ce30, "WeaponStatusBreakEnable__FP11WEAPON_HAVE", int, WeaponStatusBreakEnable, (Pointer<WeaponHave> weaponHave))
    {
        if (!weaponHave)
            return 0;
        if (weaponHave->level >= 5)
            return 1;
        return 0;
    }

    // WeaponStatusBuildUp(WEAPON_HAVE *, int &): it calls EnableBuildUpModel.
    DC_FUNCTION(0x20ce70, "WeaponStatusBuildUp__FP11WEAPON_HAVERi", int, WeaponStatusBuildUp, (Pointer<WeaponHave> weaponHave, Pointer<int> a1))
    {
        Frame<0x40> frame;
        Pointer<WeaponStatusBuildUpFrame> weaponStatusBuildUpFrame(frame + 0x0);
        if (!weaponHave)
            return 0;
        EnableBuildUpModel(AddressOf(weaponStatusBuildUpFrame, buildUps[0]), weaponHave);
        int i;
        for (i = 0; turn(weaponStatusBuildUpFrame->buildUps[i * 2] != -1 && i < 5); i++)
        {
        }
        for (int i2 = 0; turn(i2 < i); i2++)
        {
            if (weaponStatusBuildUpFrame->buildUps[i2 * 2 + 1] == 1)
                ++*a1;
        }
        return i;
    }

    // GetMenuWeaponModelData(int): a leaf (no calls).
    DC_FUNCTION(0x20d3b0, "GetMenuWeaponModelData__Fi", int, GetMenuWeaponModelData, (int kind))
    {
        return (MenuWeaponModelData + kind).address;
    }

    // InitMenuWeaponModelData(): it calls memset.
    DC_FUNCTION(0x20d3d0, "InitMenuWeaponModelData__Fv", void, InitMenuWeaponModelData, ())
    {
        memset(MenuWeaponModelData, 0, 168);
    }

    // GetMenuWeaponModelInfo(int): a leaf (no calls).
    DC_FUNCTION(0x20d400, "GetMenuWeaponModelInfo__Fi", Pointer<MenuWeaponModelRef>, GetMenuWeaponModelInfo, (int weaponSlot))
    {
        return MenuWeaponModelInfo + weaponSlot;
    }

    // InitMenuWeaponModelReference(): it calls GetMenuWeaponModelInfo.
    DC_FUNCTION(0x20d420, "InitMenuWeaponModelReference__Fv", void, InitMenuWeaponModelReference, ())
    {
        for (int i = 0; turn(i < 12); i++)
        {
            Pointer<MenuWeaponModelRef> menuWeaponModelInfo = GetMenuWeaponModelInfo(i);
            menuWeaponModelInfo->model = -1;
            menuWeaponModelInfo->kind = -1;
        }
    }

    // SetMenuWeaponModelReference(int, int, int): it calls GetMenuWeaponModelInfo.
    DC_FUNCTION(0x20d470, "SetMenuWeaponModelReference__Fiii", Pointer<MenuWeaponModelRef>, SetMenuWeaponModelReference, (int weaponSlot, int model, int kind))
    {
        Pointer<MenuWeaponModelRef> menuWeaponModelInfo = GetMenuWeaponModelInfo(weaponSlot);
        menuWeaponModelInfo->model = model;
        menuWeaponModelInfo->kind = kind;
        return menuWeaponModelInfo;
    }

    // GetMenuWeaponModelFrameNo(int): a leaf (no calls).
    DC_FUNCTION(0x20d4a0, "GetMenuWeaponModelFrameNo__Fi", int, GetMenuWeaponModelFrameNo, (int a0))
    {
        return MenuWeaponModelInfo[a0].model;
    }

    // SetWeaponElementStatus(WEAPON_HAVE *): a leaf (no calls).
    DC_FUNCTION(0x20f680, "SetWeaponElementStatus__FP11WEAPON_HAVE", void, SetWeaponElementStatus, (Pointer<WeaponHave> weaponHave))
    {
        int element = 0;
        int elementValue = 1;
        for (;;)
        {
            if (elementValue >= 5)
            {
                weaponHave->element = element;
                return;
            }
            loopTurned();
            if (weaponHave->elementValues[element] < weaponHave->elementValues[elementValue])
                element = elementValue;
            elementValue++;
        }
    }

    // CheckWeaponOptionStatus(int): a leaf (no calls).
    DC_FUNCTION(0x20f6e0, "CheckWeaponOptionStatus__Fi", int, CheckWeaponOptionStatus, (int statusFlags))
    {
        if (statusFlags & 2 && statusFlags & 4)
            statusFlags = statusFlags & -7;
        if (statusFlags & 8 && statusFlags & 16)
            statusFlags = statusFlags & -25;
        if (statusFlags & 256 && statusFlags & 512)
            statusFlags = statusFlags & -769;
        if (!(statusFlags & 1024))
            return statusFlags;
        if (statusFlags & 2048)
            return statusFlags & -3073;
        return statusFlags;
    }

    // IsWeaponOptionGoodOrBad(int): a leaf (no calls).
    DC_FUNCTION(0x20f770, "IsWeaponOptionGoodOrBad__Fi", int, IsWeaponOptionGoodOrBad, (int a0))
    {
        Frame<0x20> frame;
        Pointer<uint32_t> values(frame + 0x0);
        uint64_t options8To11 = weaponOptionGoodBad().options8To11;
        Float options12To13 = asFloat(weaponOptionGoodBad().options12To13);
        copyBytes(values, 0x293c60, 16);
        *Pointer<uint64_t>(values.address + 16) = options8To11;
        values[6] = options12To13.bits;
        return int16_t(*Pointer<uint16_t>(a0 * 2 + values.address));
    }

    // DefaultWeaponOptionSet(int): it calls GetWeaponData.
    DC_FUNCTION(0x20f7b0, "DefaultWeaponOptionSet__Fi", int, DefaultWeaponOptionSet, (int item))
    {
        Pointer<WeaponData> weaponData = GetWeaponData(item);
        if (!weaponData)
            return 1;
        return weaponData->statusFlags;
    }

    // LocalWeaponDataChange(char *, int, int, int): it calls printf, rand.
    DC_FUNCTION(0x20fbe0, "LocalWeaponDataChange__FPciii", void, LocalWeaponDataChange, (Pointer<char> a0, int a1, int a2, int a3))
    {
        Pointer<char> text = a0;
        if (!text)
        {
            printf(0x29e1f0 /* "target is NULL\n" */, a1, a2, a3);
            return;
        }
        int n = rand() % a1;
        int n2 = a2 + rand() % a3;
        int i = 0;
        for (;;)
        {
            if (i >= a1)
                return;
            loopTurned();
            if (i == n)
                break;
            i++;
            text++;
        }
        *text -= n2;
        if (*text >= 0)
            return;
        *text = 0;
    }

    // GetWeaponMsgNo2(int): it calls GetCommonItemInfo.
    DC_FUNCTION(0x22a840, "GetWeaponMsgNo2__Fi", int, GetWeaponMsgNo2, (int item))
    {
        Pointer<ItemInfo> commonItemInfo = GetCommonItemInfo(item);
        if (commonItemInfo)
            return commonItemInfo->message;
        return 0;
    }

    // DrawWepAttach(int, int, WEAPON_HAVE *, int, int): it calls GetWeaponHoleNum, RetCTex, fptosi, DrawMenu2DSprite,
    // GetAttachVolumeForMsg, DrawAttachNumberOrWeapon.
    DC_FUNCTION(0x22a880, "DrawWepAttach__FiiP11WEAPON_HAVEii", void, DrawWepAttach, (int a0, int y, Pointer<WeaponHave> weaponHave, int holeScale, int alpha))
    {
        Frame<0xd0> frame;
        Pointer<int> u(frame + 0xc8);
        Pointer<int> value(frame + 0xcc);
        int x = a0;
        int weaponHoleNum = GetWeaponHoleNum(weaponHave->weaponId);
        if (weaponHoleNum <= 0)
            return;
        for (int i = 0; turn(i < weaponHoleNum); i++)
        {
            int itemId = weaponHave->attach[i].itemId;
            if (itemId >= 81)
            {
                Pointer<CTexture> retCTex = RetCTex(int16_t(itemId), u, value);
                int y2 = *value;
                DrawMenu2DSprite(retCTex, Rect(x, y, fptosi(32.0f), fptosi(32.0f)), Rect(*u, y2, 32, 32), alpha);
                int attachVolumeForMsg = GetAttachVolumeForMsg(AddressOf(weaponHave, attach[i]));
                if (itemId == 90)
                    attachVolumeForMsg = weaponHave->attach[i].weaponId;
                DrawAttachNumberOrWeapon(x, y, 0, 640, itemId, attachVolumeForMsg, alpha, 0);
            }
            x = fptosi(Float(x) + 42.0f);
        }
    }

    // GetWeaponHoleNum(int): it calls GetCommonItemInfo, GetWeaponData.
    DC_FUNCTION(0x231f10, "GetWeaponHoleNum__Fi", int, GetWeaponHoleNum, (int item))
    {
        Pointer<ItemInfo> commonItemInfo = GetCommonItemInfo(item);
        if (!commonItemInfo)
            return 0;
        if (commonItemInfo->kind != 2)
            return 0;
        Pointer<WeaponData> weaponData = GetWeaponData(item);
        if (!weaponData)
            return 0;
        int i = 0;
        for (int slot = 0; turn(slot < 6); slot++)
        {
            if (weaponData->slots[slot] > 0)
                i++;
        }
        return i;
    }

    // GetNowWeaponAttachNum(WEAPON_HAVE *): it calls GetWeaponData.
    DC_FUNCTION(0x231fd0, "GetNowWeaponAttachNum__FP11WEAPON_HAVE", int, GetNowWeaponAttachNum, (Pointer<WeaponHave> weaponHave))
    {
        int i = 0;
        if (!weaponHave)
            return 0;
        Pointer<WeaponData> weaponData = GetWeaponData(weaponHave->weaponId);
        if (weaponData)
        {
            for (int slot = 0; turn(slot < 6); slot++)
            {
                if (weaponData->slots[slot] > 0 && weaponHave->attach[slot].itemId >= 81)
                    i++;
            }
        }
        return i;
    }
}
