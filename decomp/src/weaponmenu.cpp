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
                Float f2 = asFloat(*Pointer<uint32_t>(0x293310));
                *Pointer<uint64_t>(frame + 0x30) = *Pointer<uint64_t>(0x293308);
                *Pointer<uint32_t>(frame + 0x30 + 8) = f2.bits;
                if (int(*Pointer<uint32_t>(column2 * 4 + (frame + 0) + 48)) < wepMenu().row)
                    wepMenu().row = *Pointer<uint8_t>(column2 * 4 + (frame + 0) + 48);
                ComMenuSePlay(0);
            }
        }
        int row = wepMenu().row;
        int screen2 = wepMenu().screen;
        world().weaponMenuAttachClear = 0;
        if (screen2 == 10)
            WeaponMenuAttachKey();
        else if (screen2 == 9)
            WeaponMenuAttachWepKey();
        else if (screen2 == 11)
            WeaponMenuTagKey();
        else if (screen2 == 8)
            WeaponMenuActWepKey();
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
    DC_FUNCTION(0x20d4c0, "EnterWeaponModel__Fiii", int, EnterWeaponModel, (int chara2, int part, int a2))
    {
        Frame<0x1a0> frame;
        World &w = world();
        static constexpr int kStepsBuf[] = {0x150, 0x150, 0x110, 0x110, 0x130, 0x130, 0x150, 0x150, 0x110, 0x110,
            0x130, 0x130, 0x150, 0x110, 0x130, 0x150, 0x110, 0x130};
        static constexpr int kStepsNext[] = {1, 2, 3, 4, 5, 15, 7, 8, 9, 10, 11, 15, 13, 14, 15, 16, 17, -1};
        static constexpr int kStepsText[] = {0x29def8, 0, 0x29def8, 0, 0x29def8, 0, 0x29df00, 0, 0x29df00, 0,
            0x29df00, 0, 0x29df08, 0x29df08, 0x29df10, 0x29df18, 0x29df20, 0x29df28};
        // is the step after (-1: the names are made).
        Pointer<ReadBGRequest> readBGFile(GetReadBGFile(0));
        Pointer<ReadBGRequest> readBGFile2(GetReadBGFile(1));
        Pointer<ReadBGRequest> readBGFile3(GetReadBGFile(2));
        uint64_t n = *Pointer<uint64_t>(0x293a20);
        *Pointer<Quad>(frame + 0xa0) = *Pointer<Quad>(0x293a10);
        *Pointer<uint64_t>(frame + 0xa0 + 16) = n;
        int n2 = *(MenuCharaWeaponMax + chara2).as<int16_t>();
        uint64_t n3 = *Pointer<uint64_t>(0x293a40);
        *Pointer<Quad>(frame + 0xc0) = *Pointer<Quad>(0x293a30);
        *Pointer<uint64_t>(frame + 0xc0 + 16) = n3;
        if (GetNowTestNo() != 1)
            return 1;
        int i = 0x293a50;
        int i2 = frame + 0x170;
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
        int menuTexBlock = w.menuTexBlock;
        *Pointer<uint32_t>(frame + 0x174) = menuTexBlock;
        *Pointer<uint32_t>(frame + 0x180) = menuTexBlock;
        *Pointer<uint32_t>(frame + 0x17c) = readBGFile2->data;
        CTextureManager_DeleteTextureBlock(TexManager, menuTexBlock);
        CTextureManager_CleanUpTextureList(TexManager);
        CTextureManager_LoadTextureBlockEX(TexManager, -1, frame + 0x170);
        w.weaponIconTexture = Pointer<CTexture>(CTextureManager_GetTexture2(TexManager, 0x29def0 /* "wepicon" */, w.menuTexBlock));
        int i4 = 0;
        int n4;
        for (;;)
        {
            n4 = int16_t(n2);
            if (i4 >= n4)
                break;
            loopTurned();
            *Pointer<uint8_t>(i4 + (frame + 0) + 224) = i4;
            i4++;
        }
        InitMenuWeaponModelData();
        int n5;
        for (int i5 = 0; turn(i5 < n4); i5++)
        {
            int n6 = *Pointer<uint32_t>(chara2 * 4 + (frame + 0) + 192);
            strcpy(frame + 0x110, n6);
            strcpy(frame + 0x130, n6);
            strcpy(frame + 0x150, n6);
            int n7 = *Pointer<int8_t>(i5 + (frame + 0) + 224);
            if (n7 >= 0)
            {
                n5 = 0;
                if (n7 < 10)
                    goto L1;
            }
            n5 = n7 < 10 ? 12 : 6;
        L1:
            do
            {
                int n8 = frame + 0 + kStepsBuf[n5];
                if (kStepsText[n5])
                    strcat(n8, kStepsText[n5]);
                else
                    sprintf(n8, n8, n7);
                n5 = kStepsNext[n5];
            } while (n5 >= 0);
            int packFile2 = GetPackFile2(readBGFile->data, frame + 0x150, 0);
            if (packFile2)
                Pointer<MenuWeaponModelSlot>(GetMenuWeaponModelData(i5))->model = packFile2;
        }
        int n6;
        if (!readBGFile3)
            n6 = readBGFile2->data + ((readBGFile2->size >> 4) << 4) + 16;
        else
        {
            SetWepEffectMenuReadBuf(readBGFile3->data);
            n6 = readBGFile3->data + 0x2d010;
        }
        w.weaponModelBuildBuffer = n6;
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
        World &w = world();
        printf(int(0x29df50 /* "weapon model build func start\n" */), block);
        InitMenuWeaponModelReference();
        uint64_t n = *Pointer<uint64_t>(0x293a90);
        *Pointer<Quad>(textureFileEntry.address) = *Pointer<Quad>(0x293a80);
        *Pointer<uint64_t>(textureFileEntry.address + 16) = n;
        textureFileEntry->slot = block;
        CTextureManager_DeleteTextureBlock(TexManager, block);
        CTextureManager_CleanUpTextureList(TexManager);
        CTextureManager_LoadTextureBlockEX(TexManager, -1, textureFileEntry);
        printf(int(0x29df70 /* "modelbuildbuffer = %p\n" */), int(w.weaponModelBuildBuffer));
        menuExCashBuffer().base = w.weaponModelBuildBuffer;
        menuExCashBuffer().size = 60416;
        menuExCashBuffer().used = 0;
        Pointer<WeaponHave> weaponHave = AddressOf(w.menuUserStatus, charaWeapons[chara2].weapons[0]);
        int defaultWeaponNo = GetDefaultWeaponNo(chara2);
        int i = 2;
        int menuWeaponModelData = GetMenuWeaponModelData(0);
        BtGetWeaponNamePath2(frame + 0xb0, frame + 0xd0, chara2, 0);
        CCharacter_LoadPackData3(DngWeaponFrm, *Pointer<uint32_t>(menuWeaponModelData), frame + 0xd0, MenuExCashBuffer, block, MenuExCashBuffer, 1, 0);
        int menuWeaponModelData2 = GetMenuWeaponModelData(1);
        BtGetWeaponNamePath2(frame + 0xb0, frame + 0xd0, chara2, 1);
        CCharacter_LoadPackData3(DngWeaponFrm + 1, *Pointer<uint32_t>(menuWeaponModelData2), frame + 0xd0, MenuExCashBuffer, block, MenuExCashBuffer, 1, 0);
        for (int i2 = 0; turn(i2 < 10); i2++)
        {
            if (!(weaponHave.address + i2 * 248))
                SetMenuWeaponModelReference(i2, -2, -1);
            else
            {
                int weaponId = weaponHave[i2].weaponId;
                if (weaponId < 257)
                    SetMenuWeaponModelReference(i2, -2, -1);
                else
                {
                    int n2 = weaponId - defaultWeaponNo;
                    if (uint32_t(n2) < 2)
                        SetMenuWeaponModelReference(i2, n2, n2);
                    else
                    {
                        int n3 = 0;
                        for (int i3 = 0; turn(i3 < 10); i3++)
                        {
                            Pointer<MenuWeaponModelRef> menuWeaponModelInfo(GetMenuWeaponModelInfo(i3));
                            int kind = menuWeaponModelInfo->kind;
                            if (kind == n2)
                            {
                                n3 = 1;
                                SetMenuWeaponModelReference(i2, menuWeaponModelInfo->model, kind);
                                break;
                            }
                        }
                        if (!n3)
                        {
                            int menuWeaponModelData3 = GetMenuWeaponModelData(n2);
                            if (!*Pointer<uint32_t>(menuWeaponModelData3))
                                printf(int(0x29df90 /* "%d pack data is NULL\n" */), n2);
                            else
                            {
                                BtGetWeaponNamePath2(frame + 0xb0, frame + 0xd0, chara2, n2);
                                CCharacter_LoadPackData3(DngWeaponFrm + i, *Pointer<uint32_t>(menuWeaponModelData3), frame + 0xd0, MenuExCashBuffer, block, MenuExCashBuffer, 1, 0);
                                SetMenuWeaponModelReference(i2, i, n2);
                                i++;
                            }
                        }
                    }
                }
            }
        }
        w.weaponEffectReadBuf = w.weaponModelBuildBuffer + 0xec010;
        w.weaponEffectReadBuf = MenuCalcBufAlignment(w.weaponEffectReadBuf);
        printf(int(0x29dfb0 /* "read buffer           = %p\n" */), int(w.readBuffer));
        printf(int(0x29dfd0 /* "model build buffer    = %p\n" */), int(w.weaponModelBuildBuffer));
        printf(int(0x29dff0 /* "WeaponBuffer Size     = %d\n" */), int(menuExCashBuffer().size));
        printf(int(0x29e010 /* "WeaponBuffer address  = %p\n" */), int(menuExCashBuffer().base + (menuExCashBuffer().used << 4)));
        printf(int(0x29e030 /* "WepMenuEffectReadBuf = %p\n" */), int(w.weaponEffectReadBuf));
    }

    // int WeaponSelectKey(): the weapon menu's keys: the weapon chosen, equipped, repaired, levelled up, its effects
    // read (weaponEffectReadBuf).
    DC_FUNCTION(0x1fdf20, "WeaponSelectKey__Fv", void, WeaponSelectKey, ())
    {
        Frame<0x180> frame;
        World &w = world();
        int character2 = wepMenu().character;
        int screen = wepMenu().screen;
        if (uint32_t(screen) < 8)
        {
            jumpTable();
            switch (screen)
            {
            case 0:
            {
                int n = 0;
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
                    n = 1;
                }
                else if (CGamePad_Down(GamePad, 64))
                {
                    if (!wepMenu().openMode)
                    {
                        int defaultWeaponNo = GetDefaultWeaponNo(wepMenu().character);
                        if (w.menuWeapon.as<CharaWeapons>()->weapons[wepMenu().weaponSlot].weaponId < defaultWeaponNo)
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
            }
            case 1:
            {
                Pointer<WeaponHave> nowSelectWeapon(GetNowSelectWeapon());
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
                            Pointer<CMenuCursor> menuCursor(CSaveData_GetMenuCursor(w.saveDataPtr));
                            int personalRetMax = PersonalRetMax(2);
                            if (!menuCursor->reset)
                            {
                                wepMenu().screen = uint16_t(menuCursor->screen[2]);
                                int screen2 = wepMenu().screen;
                                if (screen2 < 8 || screen2 >= 12)
                                    wepMenu().screen = 10;
                                wepMenu().boardCursor = menuCursor->cursor[2];
                                int screen3 = wepMenu().screen;
                                if (screen3 != 11)
                                {
                                    if (screen3 != 8)
                                    {
                                        if (screen3 != 10)
                                        {
                                            if (screen3 == 9)
                                            {
                                                int n = weaponHoleNum - 1;
                                                if (n < wepMenu().boardCursor)
                                                    wepMenu().boardCursor = n;
                                            }
                                        }
                                        else
                                        {
                                            wepMenu().boardScroll = wepMenu().boardCursor / 5;
                                            int n = personalRetMax / 5 - 4;
                                            if (n < wepMenu().boardScroll)
                                            {
                                                wepMenu().boardScroll = n;
                                                while (turn(personalRetMax < wepMenu().boardCursor))
                                                    wepMenu().boardCursor -= 5;
                                                while (turn(wepMenu().boardCursor < 0))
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
                                wepMenu().boardScroll = wepMenu().boardCursor / 5;
                                int n = personalRetMax / 5 - 4;
                                if (n < wepMenu().boardScroll)
                                {
                                    wepMenu().boardScroll = n;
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
                            Pointer<AttachList> attachList = AddressOf(w.menuUserStatus, attachStock[0]);
                            int i = 0;
                            for (int i2 = 0; turn(i2 < 40); i2++)
                            {
                                if (attachList[i2].itemId >= 81)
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
                    int nowSelectWeapon = GetNowSelectWeapon();
                    WeaponAllValueSet(nowSelectWeapon, frame + 0x60, 0);
                    if (WeaponMenuCheckEnableSetElem(nowSelectWeapon, frame + 0x60, wepMenu().elemChoice))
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
                    int weaponMaxExp = GetWeaponMaxExp(w.menuWeapon.address + weaponSlot * 248);
                    if (Pointer<WeaponHave>(weaponSlot * 248 + w.menuWeapon.address)->abs < weaponMaxExp)
                        DeleteItemAfterUseItem(178, w.menuItems);
                    CWeaponLevelUp_SetLevelUpValue(g_MenuWepLevelUp, w.menuWeapon.address + weaponSlot * 248, DngWeaponFrm + weaponSlot, w.weaponEffectReadBuf, w.itemMenuTexBlock);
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
                        CWeaponLevelUp_SetStatusBreak(g_MenuWepLevelUp, w.menuWeapon.address + weaponSlot * 248, DngWeaponFrm + weaponSlot, menuExCashBuffer().base + (menuExCashBuffer().used << 4), w.itemMenuTexBlock);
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
                Pointer<WeaponHave> nowSelectWeapon(GetNowSelectWeapon());
                EnableBuildUpModel(frame + 0x160, nowSelectWeapon);
                int weaponStatusBuildUp = WeaponStatusBuildUp(nowSelectWeapon, frame + 0x17c);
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
                    int n = (wepMenu().boardCursor << 2) + (frame + 0);
                    int n2 = int16_t(*Pointer<uint16_t>(n + 352));
                    int n3 = int16_t(*Pointer<uint16_t>(n + 354));
                    if (n3 == 1 && !i)
                    {
                        menuWepLevelUp().boardEntry = n2;
                        wepMenu().screen = 6;
                        wepMenu().boardCursor = 1;
                    }
                    else if (!n3)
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
                        CWeaponLevelUp_SetBuildUp(g_MenuWepLevelUp, w.menuWeapon.address + weaponSlot * 248, DngWeaponFrm + weaponSlot, w.weaponEffectReadBuf, w.itemMenuTexBlock);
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
        int menuUserStatus = w.menuUserStatus.address;
        w.menuWeapon = Pointer<WeaponHave>(menuUserStatus + character4 * 2728 + 17676);
        wepMenu().weaponSlot = uint8_t(Pointer<CDngStatusData>(character4 + menuUserStatus)->weaponSlots[0]);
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
        Pointer<IntRect> intRect(frame + 0x90);
        Pointer<IntRect> intRect2(frame + 0x1b0);
        Pointer<IntRect> intRect3(frame + 0x1c0);
        Pointer<IntRect> intRect4(frame + 0x1d0);
        Pointer<IntRect> intRect5(frame + 0x1e0);
        Float f2 = 0;
        Pointer<FloatSaves>(weaponMenuDrawFrame.address)->f20 = f2;
        BtlMenuTexBlockEnter();
        int n = 128;
        int step2 = wepMenu().step;
        if (step2 == 2)
        {
            int stepFrames = wepMenu().stepFrames;
            n = 128 - stepFrames * 9;
            if (n < 0)
                n = 0;
        }
        else if (step2 == 1)
        {
            int stepFrames = wepMenu().stepFrames;
            n = stepFrames * 9;
            if (n >= 129)
                n = 128;
        }
        int n2 = 0;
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
                n2 = 1;
                break;
            }
            for (int i = 0; turn(i < 6); i++)
            {
                int character2 = wepMenu().character;
                int n3 = SysChara[i].chara - character2;
                Float x4 = SysChara[i].x;
                SysChara[i].x = x4 + (Float(n3 * 110 + 270) - x4) / 4.0f;
                if (!n2 || i == character2)
                {
                    int charaFaceTexture = world().charaFaceTexture;
                    int n4 = 0;
                    int chara2 = SysChara[i].chara;
                    int n5 = chara2 * 106;
                    if (chara2 >= 3)
                    {
                        n4 = 106;
                        n5 = (chara2 - 3) * 106;
                    }
                    if (i >= world().menuUserStatus->partySize)
                    {
                        charaFaceTexture = world().btStatus2Texture;
                        n4 = 140;
                        n5 = 140;
                    }
                    intRect3->x = n4;
                    intRect3->y = n5;
                    intRect3->w = 106;
                    intRect3->h = 106;
                    Float x5 = SysChara[i].x;
                    fptosi(x5);
                    intRect2->x = fptosi(x5);
                    intRect2->y = 14;
                    intRect2->w = 100;
                    intRect2->h = 100;
                    int n6 = n & 255;
                    DrawMenu2DSprite2(charaFaceTexture, intRect2, intRect3, n6, n6, n6, n);
                }
            }
            FadeTexX(220, 50, 370, 50, 0x29d4e8 /* "frame_image" */, 0);
            if (!n2)
            {
                if (!world().weaponMenuBlinkSet)
                {
                    world().weaponMenuBlink = 0;
                    world().weaponMenuBlinkSet = 1;
                }
                int n3 = n;
                if (wepMenu().screen)
                    n3 = 0;
                else
                {
                    world().weaponMenuBlink++;
                    if (world().weaponMenuBlink >= 0xf4241)
                        world().weaponMenuBlink = 0;
                }
                int weaponMenuBlink = world().weaponMenuBlink;
                if (weaponMenuBlink % 50 < 30)
                {
                    int n4 = (weaponMenuBlink % 30 / 10) << 1;
                    intRect->x = 96;
                    intRect->y = 104;
                    intRect->w = 10;
                    intRect->h = 24;
                    intRect4->x = 258 - n4;
                    intRect4->y = 72;
                    intRect4->w = intRect->w;
                    intRect4->h = intRect->h;
                    DrawMenu2DSprite(world().btStatus2Texture, intRect4, intRect, n3);
                    intRect->x += intRect->w;
                    intRect5->x = n4 + 372;
                    intRect5->y = 72;
                    intRect5->w = intRect->w;
                    intRect5->h = intRect->h;
                    DrawMenu2DSprite(world().btStatus2Texture, intRect5, intRect, n3);
                }
            }
        }
        int screen2 = wepMenu().screen;
        int fptosi2 = 0;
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
                fptosi2 = 232 - weaponSlot * 214;
                f2 = 2.0f + 16.0f * Float(0 - weaponSlot);
                break;
            }
            default:
            {
                int weaponSlot = wepMenu().weaponSlot;
                fptosi2 = fptosi(80.0f - Float(weaponSlot * 214));
                f2 = 2.0f + (-11.0f + 16.0f * Float(0 - weaponSlot));
                break;
            }
            }
        }
        Float weaponSelectScroll = world().weaponSelectScroll;
        world().weaponSelectScroll = weaponSelectScroll + (Float(fptosi2) - weaponSelectScroll) / 4.0f;
        Float weaponSelectSpeed = world().weaponSelectSpeed;
        world().weaponSelectSpeed = weaponSelectSpeed + (f2 - weaponSelectSpeed) / 4.0f;
        int n3 = n;
        int step3 = wepMenu().step;
        if (step3 != 2 && step3 != 1)
        {
            if (step3 != 4)
            {
                if (step3 == 3)
                    n3 = n - 9;
            }
            else
            {
                int stepFrames = wepMenu().stepFrames;
                n3 = stepFrames * 5;
            }
        }
        else
            n3 = n;
        if (n3 < 0)
            n3 = 0;
        if (n3 >= 129)
            n3 = 128;
        int fptosi3 = fptosi(world().weaponSelectScroll);
        BtlWeaponDraw(fptosi3, world().weaponSelectSpeed, wepMenu().character, n3);
        if (!n2)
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
                MenuHelpWinDraw(70, 140, 10.0f, 1.4f, 100);
                commonMenuMes1().fitToText = 0;
                commonMenuMes1().alpha = 128;
                MenuTextureReload(commonMenuMes1().fontTexture);
                DrawMenuClsMes(CommonMenuMes1, 88, 146);
                goto L1;
            case 4:
                DrawDngYesNoDialog(136, 243, 128);
                commonMenuMes1().anchorMode = -1;
                commonMenuMes1().fitToText = 1;
                commonMenuMes1().alpha = 128;
                DrawMenuClsMes(CommonMenuMes1, 80, 152);
                goto L1;
            case 5:
                break;
            case 7:
            {
                AllFadeForMenu(64);
                DrawBtlMenuLRCursor(344, 110, 212, n);
                EnableBuildUpModel(frame + 0xa0, GetNowSelectWeapon());
                int nowSelectWeapon = GetNowSelectWeapon();
                DrawWeaponTagBoard(364, 120, nowSelectWeapon, 1, weaponMenuDrawFrame->buildUps[wepMenu().boardCursor * 2], 128);
                break;
            }
            default:
            {
                MenuTextureReload(world().battleMenuReadBlock);
                DrawPersonalBoard(340, 120, wepMenu().boardKind, n, 0);
                CommonTrushDraw(562, 268, n);
                if (world().menuHaveData->itemId < 81)
                    goto L1;
                MenuTextureReload(world().menuTexBlock);
                int fptosi4 = fptosi(world().sysCur.x);
                DrawMenuVibeItem(fptosi4, fptosi(world().sysCur.y), 2, -12, 128);
                goto L1;
            }
            }
            DrawBuildUpWeaponSelect(88, 156, wepMenu().boardCursor);
            goto L1;
        L2:
            if (GetNowSelectWeapon())
                DrawWeaponSelectDialog(112, 112, n3);
        }
    L1:
        int weaponSlot = wepMenu().weaponSlot;
        if (weaponSlot < 0)
            wepMenu().weaponSlot = 0;
        if (weaponSlot >= 10)
            wepMenu().weaponSlot = 9;
        int weaponHoleNum = GetWeaponHoleNum(Pointer<WeaponHave>(world().menuWeapon.address + weaponSlot * 248)->weaponId);
        int i = 0x293370;
        int i2 = frame + 0xc0;
        int i3 = 3;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            i += 16;
            i3--;
            *Pointer<Quad>(i2) = quad;
            i2 += 16;
        } while (turn(i3 > 0));
        int boardCursor = int16_t(uint16_t(wepMenu().boardCursor));
        int n4 = int16_t(boardCursor * 26);
        weaponMenuDrawFrame->screenXY[3] = n4 + 112;
        int elemChoice = wepMenu().elemChoice;
        weaponMenuDrawFrame->screenXY[5] = elemChoice * 24 + 134;
        int n5 = n4 + 220;
        weaponMenuDrawFrame->screenXY[7] = n5;
        weaponMenuDrawFrame->screenXY[9] = n4 + 242;
        int n6 = boardCursor << 3;
        int n7 = int16_t(uint16_t(commonMenuMes1().cellH)) + (((((n6 + boardCursor) << 1) + boardCursor) << 1) + 186);
        weaponMenuDrawFrame->screenXY[11] = n7;
        weaponMenuDrawFrame->screenXY[13] = n5;
        weaponMenuDrawFrame->screenXY[15] = n7;
        int n8 = n6 - boardCursor;
        weaponMenuDrawFrame->screenXY[18] = 144 - weaponHoleNum * 18 + n8 * 6;
        int screen4 = wepMenu().screen;
        int screenXY = weaponMenuDrawFrame->screenXY[screen4 * 2];
        int screenXY2 = weaponMenuDrawFrame->screenXY[screen4 * 2 + 1];
        int step4 = wepMenu().step;
        if (step4 == 12)
        {
            screenXY = 180;
            screenXY2 = 158;
        }
        if (step4 == 13)
        {
            screenXY = 369;
            int yesNoChoice = wepMenu().yesNoChoice;
            screenXY2 = yesNoChoice * 26 + 190;
        }
        int i4 = 0x2933a0;
        int i5 = frame + 0xf0;
        int i6 = 6;
        do
        {
            Quad quad = *Pointer<Quad>(i4);
            Quad quad2 = *Pointer<Quad>(i4 + 16);
            i4 += 32;
            i6--;
            *Pointer<Quad>(i5) = quad;
            *Pointer<Quad>(i5 + 16) = quad2;
            i5 += 32;
        } while (turn(i6 > 0));
        weaponMenuDrawFrame->cursorRects[1].x = screenXY + 25;
        int n9 = screenXY2 - 6;
        weaponMenuDrawFrame->cursorRects[1].y = n9;
        weaponMenuDrawFrame->cursorRects[2].x = screenXY + 26;
        weaponMenuDrawFrame->cursorRects[2].y = n9;
        int n10 = screenXY + 24;
        weaponMenuDrawFrame->cursorRects[3].x = n10;
        weaponMenuDrawFrame->cursorRects[3].y = n9;
        weaponMenuDrawFrame->cursorRects[4].x = n10;
        weaponMenuDrawFrame->cursorRects[4].y = n9;
        weaponMenuDrawFrame->cursorRects[5].x = n10;
        int n11 = screenXY2 - 8;
        weaponMenuDrawFrame->cursorRects[5].y = n11;
        weaponMenuDrawFrame->cursorRects[6].x = n10;
        weaponMenuDrawFrame->cursorRects[6].y = n9;
        weaponMenuDrawFrame->cursorRects[7].x = n10;
        weaponMenuDrawFrame->cursorRects[7].y = n11;
        weaponMenuDrawFrame->cursorRects[8].x = screenXY + 18;
        weaponMenuDrawFrame->cursorRects[8].y = screenXY2 - 24;
        int n12 = screenXY + 12;
        weaponMenuDrawFrame->cursorRects[9].x = n12;
        weaponMenuDrawFrame->cursorRects[9].y = n11;
        weaponMenuDrawFrame->cursorRects[10].x = n12;
        weaponMenuDrawFrame->cursorRects[10].y = n11;
        Float y4 = asFloat(Pointer<IntRect>(screen4 * 16 + weaponMenuDrawFrame.address + 240)->y);
        Float w = asFloat(Pointer<IntRect>(screen4 * 16 + weaponMenuDrawFrame.address + 240)->w);
        Float h = asFloat(Pointer<IntRect>(screen4 * 16 + weaponMenuDrawFrame.address + 240)->h);
        weaponMenuDrawFrame->cursor.x = Pointer<IntRect>(screen4 * 16 + weaponMenuDrawFrame.address + 240)->x;
        weaponMenuDrawFrame->cursor.y = y4.bits;
        weaponMenuDrawFrame->cursor.w = w.bits;
        weaponMenuDrawFrame->cursor.h = h.bits;
        Pointer<WeaponHave> nowSelectWeapon(GetNowSelectWeapon());
        if (nowSelectWeapon && nowSelectWeapon->weaponId < 257)
        {
            weaponMenuDrawFrame->cursor.x = weaponMenuDrawFrame->cursorRects[11].x;
            weaponMenuDrawFrame->cursor.y = weaponMenuDrawFrame->cursorRects[11].y;
            weaponMenuDrawFrame->cursor.w = weaponMenuDrawFrame->cursorRects[11].w;
            weaponMenuDrawFrame->cursor.h = weaponMenuDrawFrame->cursorRects[11].h;
        }
        if (wepMenu().step == 12)
        {
            weaponMenuDrawFrame->cursor.x = screenXY + 25;
            weaponMenuDrawFrame->cursor.y = screenXY2 - 4;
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
                    int i7 = 0;
                    int weaponSlot2 = wepMenu().weaponSlot;
                    int nowWeaponStatusValue = NowWeaponStatusValue(world().menuWeapon.address + weaponSlot2 * 248);
                    for (int i8 = 4; turn(wepMenu().boardCursor >= i8); i8++)
                    {
                        if (nowWeaponStatusValue & (1 << ((i8 - 3) & 31)))
                            i7 += 26;
                    }
                    screenXY2 = i7 + 190;
                    weaponMenuDrawFrame->cursor.y = screenXY2 - 6;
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
                        int n13 = boardCursor2 % 5;
                        screenXY = n13 * 40 + 340;
                        int boardScroll = wepMenu().boardScroll;
                        int n14 = (boardCursor2 - boardScroll * 5) / 5;
                        screenXY2 = n14 * 40 + 126;
                    }
                }
                else
                {
                    screenXY = 544;
                    screenXY2 = 272;
                }
                weaponMenuDrawFrame->cursor.x = screenXY + 12;
                weaponMenuDrawFrame->cursor.y = screenXY2 - 8;
                weaponMenuDrawFrame->cursor.h = 38;
                weaponMenuDrawFrame->cursor.w = 38;
            }
        }
        else
        {
            int row = wepMenu().row;
            int column = wepMenu().column;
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
                            weaponMenuDrawFrame->cursor.w = 202;
                        }
                        else
                        {
                            screenXY = 42;
                            screenXY2 = ((row - 2) << 4) + 328;
                            weaponMenuDrawFrame->cursor.w = 196;
                        }
                    }
                }
                else
                {
                    screenXY = 42;
                    screenXY2 = row * 24 + 274;
                    weaponMenuDrawFrame->cursor.w = 196;
                }
            }
            else
            {
                int n13 = row / 5;
                screenXY = n13 * 104 + 40;
                int n14 = row % 5;
                screenXY2 = n14 * 24 + 274;
                weaponMenuDrawFrame->cursor.w = 102;
            }
            weaponMenuDrawFrame->cursor.x = screenXY + 28;
            weaponMenuDrawFrame->cursor.y = screenXY2 - 6;
            weaponMenuDrawFrame->cursor.h = 24;
        }
        Pointer<AttachList> attachList = AddressOf(world().menuUserStatus, attachStock[0]);
        int screen6 = wepMenu().screen;
        int n13;
        if (screen6 <= 0)
            n13 = 64;
        else if (world().menuHaveData->itemId >= 81)
        {
            screenXY += 18;
            screenXY2 += 14;
            n13 = 128;
        }
        else if ((screen6 != 9 || int16_t(*Pointer<uint16_t>((wepMenu().boardCursor << 5) + (weaponSlot * 248 + world().menuWeapon.address) + 40)) < 81) && (screen6 != 10 || attachList[wepMenu().boardCursor].itemId < 81))
            n13 = 64;
        else
        {
            screenXY += 10;
            screenXY2 += 24;
            n13 = 96;
        }
        Float x4 = world().sysCur.x;
        world().sysCur.x = x4 + (Float(screenXY) - x4) / 4.0f;
        Float y5 = world().sysCur.y;
        world().sysCur.y = y5 + (Float(screenXY2) - y5) / 4.0f;
        int step5 = wepMenu().step;
        if (step5 == 14 || step5 == 11)
        {
            commonMenuMes1().anchorMode = 5;
            MenuTextureReload(commonMenuMes1().fontTexture);
            ClsMes_Step(CommonMenuMes1);
            ClsMes_DrawMesWin(CommonMenuMes1);
            return;
        }
        if (step5 == 10 || step5 == 9 || step5 == 8 || step5 == 7 || step5 == 4 || step5 == 2 || step5 == 1)
        {
            commonMenuMes1().anchorMode = -1;
            return;
        }
        int n14 = 0;
        if (!screen6)
            n14 = 1;
        if (step5 == 13)
        {
            DrawDngYesNoDialog(400, 190, 128);
            Float lang4And5 = asFloat(weaponMenuMesOffsets().lang4And5);
            int lang6 = weaponMenuMesOffsets().lang6;
            *Pointer<uint64_t>(frame + 0x1f0) = *Pointer<uint64_t>(0x293460);
            *Pointer<uint32_t>(frame + 0x1f0 + 8) = lang4And5.bits;
            *Pointer<uint16_t>(frame + 0x1f0 + 12) = lang6;
            commonMenuMes1().anchorMode = -1;
            Pointer<WeaponMenuDrawFrame> weaponMenuDrawFrame2((world().menuLanguage << 1) + weaponMenuDrawFrame.address);
            commonMenuMes1().x = weaponMenuDrawFrame2->mesOffsets[0] + 400;
            commonMenuMes1().y = weaponMenuDrawFrame2->mesOffsets[1] + 190;
            MenuTextureReload(commonMenuMes1().fontTexture);
            ClsMes_Step(CommonMenuMes1);
            ClsMes_DrawMesWin(CommonMenuMes1);
        }
        DrawMenuWaku(Float(weaponMenuDrawFrame->cursor.x), Float(weaponMenuDrawFrame->cursor.y), weaponMenuDrawFrame->cursor.w, weaponMenuDrawFrame->cursor.h, n14, world().stayTexture, 128);
        int n15 = 1;
        if (n13 >= 128)
            n15 = 0;
        int fptosi4 = fptosi(world().sysCur.x);
        DrawMenuObjectVibe(fptosi4, fptosi(world().sysCur.y), n15, n13);
    }

    // void DrawWepVolumeDisplay(int, int, WEAPON_HAVE *, int): a weapon's values' bars drawn.
    DC_FUNCTION(0x1f92d0, "DrawWepVolumeDisplay__FiiP11WEAPON_HAVEi", void, DrawWepVolumeDisplay, (int a0, int a1, Pointer<WeaponHave> a2, int a3))
    {
        Frame<0x220> frame;
        Pointer<DrawWepVolumeDisplayFrame> drawWepVolumeDisplayFrame(frame + 0x0);
        Pointer<WeaponHave> weaponHave(frame + 0xb0);
        Pointer<IntRect> intRect(frame + 0x1b0);
        Pointer<IntRect> intRect2(frame + 0x1c0);
        Pointer<ScreenRect> screenRect(frame + 0x1d0);
        Pointer<IntRect> intRect3(frame + 0x200);
        Pointer<IntRect> intRect4(frame + 0x210);
        World &w = world();
        Pointer<WeaponData> weaponData(GetWeaponData(a2->weaponId));
        if (!weaponData)
            return;
        WeaponAllValueSet(a2, weaponHave, 0);
        intRect->x = 272;
        intRect->y = 204;
        intRect->w = 16;
        intRect->h = 16;
        intRect2->x = a0;
        intRect2->y = a1;
        intRect2->w = intRect->w;
        intRect2->h = intRect->h;
        *Pointer<Quad>(screenRect.address) = *Pointer<Quad>(0x293040);
        int element = a2->element;
        if (element < 5)
        {
            intRect4->x = 224;
            intRect4->y = element << 4;
            intRect4->w = 32;
            intRect4->h = 16;
            intRect3->x = a0;
            intRect3->y = a1 - 16;
            intRect3->w = 32;
            intRect3->h = 16;
            DrawMenu2DSprite(w.charaFaceTexture, intRect3, intRect4, a3);
        }
        *Pointer<Quad>(frame + 0x1e0) = *Pointer<Quad>(0x293050);
        drawWepVolumeDisplayFrame->values[0] = weaponHave->attack;
        drawWepVolumeDisplayFrame->values[1] = weaponHave->endurance;
        drawWepVolumeDisplayFrame->values[2] = weaponHave->speed;
        drawWepVolumeDisplayFrame->values[3] = weaponHave->magic;
        Float nowWeaponRate = GetNowWeaponRate(weaponHave);
        *Pointer<Quad>(frame + 0x1f0) = *Pointer<Quad>(0x293060);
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
            DrawMenu2DSprite(w.wepStatusTexture, intRect2, intRect, a3);
            int width = screenRect->width;
            DrawMenuNumber(drawWepVolumeDisplayFrame->values[i], intRect2->x + intRect->w + width * 3 - 2, intRect2->y + 2, w.wepStatusTexture, screenRect, 1, a3);
            i++;
            int h = intRect->h;
            intRect2->y += h;
            intRect->y += h;
        }
    }

    // void RepairAndLevelUpDraw(int, int, int): the repair and level-up board drawn.
    DC_FUNCTION(0x2007b0, "RepairAndLevelUpDraw__Fiii", void, RepairAndLevelUpDraw, (int a0, int a1, int a2))
    {
        Frame<0xd0> frame;
        Pointer<IntRect> intRect(frame + 0x80);
        Pointer<IntRect> intRect2(frame + 0x90);
        Pointer<IntRect> intRect3(frame + 0xa0);
        Pointer<IntRect> intRect4(frame + 0xb0);
        World &w = world();
        MenuHelpWinDraw(a0 - 10, a1, 10.7f, 2.2f, a2);
        int i = a1 + 14;
        MenuTextureReload(w.battleMenuReadBlock);
        *Pointer<uint64_t>(frame + 0xc0) = *Pointer<uint64_t>(0x2a2080);
        for (int i2 = 0; turn(i2 < 2); i2++)
        {
            int n = *Pointer<uint32_t>(i2 * 4 + (frame + 0) + 192);
            int nowItemNum = GetNowItemNum(int16_t(n), w.menuItems);
            int retCTex = RetCTex(int16_t(n), frame + 0xc8, frame + 0xcc);
            int n2 = *Pointer<uint32_t>(frame + 0xcc);
            intRect2->x = *Pointer<uint32_t>(frame + 0xc8);
            intRect2->y = n2;
            intRect2->w = 32;
            intRect2->h = 32;
            intRect->x = a0 + 16;
            intRect->y = i;
            intRect->w = 32;
            intRect->h = 32;
            DrawMenu2DSprite(retCTex, intRect, intRect2, a2);
            intRect4->x = 96;
            intRect4->y = 88;
            intRect4->w = 16;
            intRect4->h = 16;
            intRect3->x = a0 + 154;
            intRect3->y = i + 8;
            intRect3->w = 16;
            intRect3->h = 16;
            DrawMenu2DSprite(w.btStatus2Texture, intRect3, intRect4, a2);
            int i3 = a0 + 192;
            if (nowItemNum / 10 > 0)
                i3 += numberSprite().digitW >> 1;
            DrawMenuNumber(nowItemNum, i3, i + 8, w.stayTexture, AddressOf(g_NumberSprite, gap000[16]), 2, a2);
            i += 34;
        }
        MenuTextureReload(commonMenuMes3().fontTexture);
        int n = a0 + 54;
        commonMenuMes3().lines[0].x = n;
        commonMenuMes3().lines[0].y = a1 + 12;
        int n2 = a0 + 74;
        commonMenuMes3().lines[1].x = n2;
        commonMenuMes3().lines[1].y = a1 + 28;
        commonMenuMes3().lines[2].x = n;
        commonMenuMes3().lines[2].y = a1 + 46;
        commonMenuMes3().lines[3].x = n2;
        commonMenuMes3().lines[3].y = a1 + 62;
        commonMenuMes3().fitToText = 0;
        if (commonMenuMes3().mesId != 423)
            ClsMes_MakeMesWin(CommonMenuMes3, 423);
        commonMenuMes3().alpha = a2;
        ClsMes_Step(CommonMenuMes3);
        ClsMes_DrawMesWin(CommonMenuMes3);
    }

    // void DrawDngYesNoDialog(int, int, int): the yes / no dialog drawn.
    DC_FUNCTION(0x1f3fe0, "DrawDngYesNoDialog__Fiii", void, DrawDngYesNoDialog, (int a0, int a1, int a2))
    {
        Frame<0x70> frame;
        Pointer<IntRect> intRect(frame + 0x50);
        Pointer<IntRect> intRect2(frame + 0x60);
        intRect->x = a0;
        intRect->y = a1;
        intRect->w = 96;
        intRect->h = 32;
        intRect2->x = 0;
        intRect2->y = 0;
        intRect2->w = 96;
        intRect2->h = 32;
        for (int i = 0; turn(i < 2); i++)
        {
            DrawMenu2DSprite(world().btStatus2Texture, intRect, intRect2, a2);
            intRect->y += 28;
            intRect2->y += 32;
        }
    }

    // void InitWeaponSelect(int, int): the weapon select set up: the character's weapons, the scroll
    // (weaponSelectScroll, weaponSelectSpeed), the models.
    DC_FUNCTION(0x1fc750, "InitWeaponSelect__Fii", void, InitWeaponSelect, (int a0, int a1))
    {
        World &w = world();
        InitPersonalBoardMode(w.menuUserStatus, AddressOf(g_WepMenu, gap014[0]), 1, 2);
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
                    w.menuHaveData = AddressOf(g_WepMenu, gap030[20]).as<HaveItem>();
                }
            }
            else
                wepMenu().step = 0;
        }
        wepMenu().stepFrames = 0;
        StartReadWepMDS(w.menuModelBuffer, a1);
        w.menuWeaponModelRead = 0;
        w.menuWeapon = AddressOf(w.menuUserStatus, charaWeapons[a1].weapons[0]);
        for (int i = 0; turn(i < 10); i++)
        {
            Pointer<WeaponHave> weaponHave(w.menuWeapon.address + i * 248);
            if (weaponHave->weaponId < 257)
            {
                memset(weaponHave.address, 0, 248);
                Pointer<WeaponHave>(w.menuWeapon.address + i * 248)->weaponId = -1;
            }
        }
        wepMenu().weaponSlot = uint8_t(Pointer<CDngStatusData>(a1 + w.menuUserStatus.address)->weaponSlots[0]);
        int weaponSlot = wepMenu().weaponSlot;
        if (weaponSlot < 0 || weaponSlot >= 10)
            wepMenu().weaponSlot = 0;
        w.sysCur.x = 235.0f;
        w.sysCur.y = 165.0f;
        wepMenu().character = a1;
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
        for (int i = 0; turn(i < 10); i++)
        {
            AtoraNameMes->textVars[i] = -1;
            AtoraNameMes->numbers[i] = 0;
        }
        atoraNameMes().maxCols = 16;
        ClsMes_Preset(AtoraNameMes, 4);
        atoraNameMes().mesId = -1;
        MenuClsMes_InitData(g_MenuMes);
        *Pointer<uint32_t>(menuMes().windowPtr + 44) = 16;
        *Pointer<uint32_t>(menuMes().windowPtr + 48) = 16;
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
        for (int i = 0; turn(i < 8); i++)
            CommonMenuMes3->numbers[i] = 0;
        commonMenuMes3().number = 0;
        commonMenuMes3().numberSigned = 0;
        commonMenuMes3().numberZero = 1;
        commonMenuMes3().numberNarrow = 0;
        commonMenuMes3().extraW = -1;
        commonMenuMes3().extraH = -1;
        commonMenuMes3().cursorLine = -1;
        commonMenuMes3().cursorY = 0;
        commonMenuMes3().cursorOnly = 0;
        for (int i = 0; turn(i < 10); i++)
        {
            CommonMenuMes3->lines[i].x = -1;
            CommonMenuMes3->lines[i].y = -1;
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
        int n = -1;
        int step2 = wepMenu().step;
        if (step2 != 2)
        {
            if (step2 == 1)
                n = 0;
        }
        else
            n = 1;
        int toFromSelect = ToFromSelect(n);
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
        int step3 = wepMenu().step;
        if (uint32_t(step3) < 15)
        {
            jumpTable();
            switch (step3)
            {
            case 0:
                goto L2;
            case 1:
                if (Float(wepMenu().stepFrames) <= 18.0f || !toFromSelect || !w.menuWeaponModelRead)
                    goto L3;
                w.battleMenuFlag = 2;
                wepMenu().step = 0;
                wepMenu().stepFrames = 0;
                goto L3;
            case 2:
                if (wepMenu().stepFrames < 21 || !toFromSelect)
                    goto L3;
                ExitWeaponMenuSelect();
                goto L3;
            case 3:
            case 6:
                goto L3;
            case 4:
                break;
            case 5:
                if (w.weaponSelectWave >= 3.1415927f)
                    wepMenu().step = 0;
                break;
            case 7:
            case 8:
            case 9:
            case 10:
            {
                if (menuWepLevelUp().lockFlag || !CGamePad_Down(GamePad, 96))
                    goto L3;
                int menuKind = menuWepLevelUp().menuKind;
                if (menuKind != 6 && menuKind != 3 && menuKind != 9 && menuKind != 11)
                    goto L3;
                Pointer<WeaponHave> weapon = menuWepLevelUp().weaponPtr;
                int step4 = wepMenu().step;
                if (step4 != 10 && step4 != 9)
                {
                    if (step4 != 8)
                    {
                        if (step4 == 7)
                        {
                            CWeaponLevelUp_SetLevelUpWeaponData(g_MenuWepLevelUp);
                            weapon->level++;
                            weapon->starTotal += menuWepLevelUp().expGain;
                            for (int i = 0; turn(i < 6); i++)
                                memset(int(AddressOf(weapon, attach[i]).address), 0, 32);
                        }
                    }
                    else
                    {
                        int character2 = wepMenu().character;
                        int weaponSlots = Pointer<CDngStatusData>(character2 + w.menuUserStatus.address)->weaponSlots[0];
                        if (wepMenu().weaponSlot == weaponSlots || w.menuWeapon.as<CharaWeapons>()->weapons[weaponSlots].weaponId < 257)
                            EquipDefaultWeapon(character2);
                        menuWepLevelUp().hideMessage = 0;
                    }
                }
                if (wepMenu().step != 10)
                    CWeaponLevelUp_SetSnd(g_MenuWepLevelUp, menuWepLevelUp().soundA, menuWepLevelUp().soundB, 7);
                CWeaponLevelUp_Initialize(g_MenuWepLevelUp);
                wepMenu().step = 0;
                goto L3;
            }
            case 11:
                if (!CGamePad_Down(GamePad, 96))
                    goto L3;
                wepMenu().step = 0;
                wepMenu().stepMessage = -1;
                goto L3;
            case 12:
                if (CGamePad_Down(GamePad, 64))
                {
                    Pointer<WeaponHave> nowSelectWeapon(GetNowSelectWeapon());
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
                    goto L3;
                wepMenu().boardCursor = 0;
                goto L3;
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
                        Pointer<WeaponHave> nowSelectWeapon(GetNowSelectWeapon());
                        if (IsDefaultWeapon(nowSelectWeapon->weaponId) >= 0)
                            ComMenuSePlay(2);
                        else
                        {
                            InitHaveWep(nowSelectWeapon);
                            ComMenuSePlay(1);
                            wepMenu().step = 0;
                            int character2 = wepMenu().character;
                            if (wepMenu().weaponSlot == Pointer<CDngStatusData>(character2 + w.menuUserStatus.address)->weaponSlots[0])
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
                    goto L3;
                wepMenu().boardCursor = 0;
                wepMenu().screen = 0;
                goto L3;
            default:
                if (!CGamePad_Down(GamePad, 96))
                    goto L3;
                wepMenu().step = 0;
                goto L3;
            }
            if (wepMenu().stepFrames >= 26)
                wepMenu().step = 0;
        L2:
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
        }
    L3:
        int buildMes = 0;
        int buildUps = -1;
        int weaponMsgNo2 = -499;
        int level = 0;
        int n2 = AddressOf(w.menuUserStatus, attachStock[0]).address;
        int weaponSlot = wepMenu().weaponSlot;
        Pointer<WeaponHave> weaponHave(w.menuWeapon.address + weaponSlot * 248);
        if (weaponHave)
            weaponMsgNo2 = GetWeaponMsgNo2(weaponHave->weaponId);
        uint64_t screens8To11 = weaponMenuScreenMes().screens8To11;
        *Pointer<Quad>(frame + 0xa0) = *Pointer<Quad>(0x2932c0);
        *Pointer<uint64_t>(frame + 0xa0 + 16) = screens8To11;
        weaponMenuSelectFrame->screenMes[1] = int16_t(uint16_t(wepMenu().boardCursor)) + 104;
        int elemChoice = wepMenu().elemChoice;
        weaponMenuSelectFrame->screenMes[2] = elemChoice + 130;
        int n3 = weaponMsgNo2 + 500;
        weaponMenuSelectFrame->screenMes[3] = n3;
        weaponMenuSelectFrame->screenMes[4] = n3;
        weaponMenuSelectFrame->screenMes[5] = n3;
        weaponMenuSelectFrame->screenMes[6] = n3;
        int column = wepMenu().column;
        int n4 = column + 2;
        int row = wepMenu().row;
        weaponMenuSelectFrame->screenMes[11] = row + (n4 * 10 + 100);
        int screen = wepMenu().screen;
        int screenMes = weaponMenuSelectFrame->screenMes[screen];
        if (screen >= 3 && screen < 8)
        {
            int half08 = weaponMenuSelectTable().half08;
            *Pointer<uint64_t>(frame + 0xd8) = *Pointer<uint64_t>(0x2932d8 /* "t" */);
            weaponMenuSelectFrame->buildMes[4] = half08;
            buildMes = Element(WeaponMenuSelectFrame, buildMes, screen * 2 + weaponMenuSelectFrame.address + 210);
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
                int weaponId = weaponHave->weaponId;
                if (weaponId >= 257)
                {
                    screenMes = GetWeaponMsgNo2(weaponId) + 500;
                    level = weaponHave->level;
                }
                break;
            }
            case 1:
            {
                int step4 = wepMenu().step;
                if (step4 == 14 || step4 == 13 || step4 == 12)
                    screenMes = 164;
                break;
            }
            case 2:
                if (weaponHave->element == int8_t(elemChoice))
                    screenMes += 21;
                break;
            case 3:
            case 4:
            case 6:
            case 8:
                break;
            case 5:
            case 7:
            {
                EnableBuildUpModel(frame + 0x90, weaponHave);
                int i = 0;
                do
                {
                    int buildUps2 = weaponMenuSelectFrame->buildUps[i * 2];
                    if (buildUps2 == -1)
                        break;
                    loopTurned();
                    Pointer<ItemInfo> commonItemInfo(GetCommonItemInfo(buildUps2));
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
                    Pointer<WeaponMenuSelectFrame> weaponMenuSelectFrame2((wepMenu().boardCursor << 2) + weaponMenuSelectFrame.address);
                    int buildUps2 = weaponMenuSelectFrame2->buildUps[1];
                    if (buildUps2)
                    {
                        screenMes = 174;
                        buildUps = weaponMenuSelectFrame2->buildUps[0];
                    }
                    if (!int16_t(buildUps2))
                        screenMes = 173;
                }
                break;
            }
            case 9:
            {
                Pointer<WeaponHave> weaponHave2((wepMenu().boardCursor << 5) + weaponHave.address);
                int itemId = weaponHave2->attach[0].itemId;
                if (itemId >= 81)
                {
                    screenMes = itemId + 500;
                    level = GetAttachVolumeForMsg(AddressOf(weaponHave2, attach[0]));
                    if (itemId == 90)
                        buildUps = GetWeaponMsgNo2(weaponHave->attach[wepMenu().boardCursor].weaponId);
                }
                else
                {
                    int weaponData = GetWeaponData(weaponHave->weaponId);
                    if (int8_t(*Pointer<uint8_t>(wepMenu().boardCursor + weaponData + 11)) == 2)
                        screenMes = 112;
                    else
                        screenMes = 113;
                }
                break;
            }
            case 10:
            {
                int boardPage = wepMenu().boardPage;
                if (boardPage == 2)
                    screenMes = 190;
                else if (boardPage == 1)
                {
                    int itemId = w.menuHaveData->itemId;
                    if (itemId >= 81)
                    {
                        screenMes = itemId + 500;
                        level = GetAttachVolumeForMsg(AddressOf(g_WepMenu, gap030[288]));
                        if (w.menuHaveData->itemId == 90)
                            buildUps = GetWeaponMsgNo2(wepMenu().attachMsgItem);
                    }
                    else
                    {
                        Pointer<AttachList> attachList(n2 + (wepMenu().boardCursor << 5));
                        int itemId2 = attachList->itemId;
                        if (itemId2 >= 81)
                        {
                            screenMes = itemId2 + 500;
                            level = GetAttachVolumeForMsg(attachList);
                            int n5 = n2 + (wepMenu().boardCursor << 5);
                            if (int16_t(*Pointer<uint16_t>(n5)) == 90)
                                buildUps = GetWeaponMsgNo2(int16_t(*Pointer<uint16_t>(n5 + 2)));
                        }
                    }
                }
                break;
            }
            default:
                if (int8_t(column) == 1 && weaponHave->element == int8_t(row))
                    screenMes += 21;
                break;
            }
        }
        int step4 = wepMenu().step;
        if (step4 == 11)
        {
            Float steps8And9 = asFloat(weaponMenuStepMes().steps8And9);
            *Pointer<Quad>(frame + 0xc0) = *Pointer<Quad>(0x2932f0);
            *Pointer<uint32_t>(frame + 0xc0 + 16) = steps8And9.bits;
            buildMes = weaponMenuSelectFrame->stepMes[wepMenu().stepMessage];
        }
        if (step4 == 13)
            buildMes = 165;
        if (step4 == 14)
        {
            buildMes = 166;
            if (weaponHave->weaponId == 268 && !GetMenuHebikiriFlag())
                buildMes = 167;
        }
        int mesId = commonMenuMes2().mesId;
        if (mesId == screenMes)
        {
            int number = commonMenuMes2().number;
            if (number == level && (mesId != 590 || (commonMenuMes2().textVars[0] == buildUps + 100 && number == level)))
                goto L4;
        }
        commonMenuMes2().numberSigned = 1;
        commonMenuMes2().numberZero = 0;
        if (buildUps > 0)
            commonMenuMes2().textVars[0] = buildUps + 100;
        commonMenuMes2().number = level;
        commonMenuMes2().mesId = -1;
        ClsMes_MakeMesWin(CommonMenuMes2, screenMes);
    L4:
        int n5 = 0;
        int screen2 = wepMenu().screen;
        if (screen2 != 5 && screen2 != 7)
        {
            if (menuWepLevelUp().mode == -1)
            {
                for (int i = 0; turn(i < 4); i++)
                {
                    CommonMenuMes1->textVars[i] = -1;
                    if (i >= 0 && i < 10)
                    {
                        CommonMenuMes1->lines[i].x = -1;
                        CommonMenuMes1->lines[i].y = -1;
                    }
                }
            }
        }
        else
        {
            for (int i = 0; turn(i < 3); i++)
            {
                weaponMenuSelectFrame->shownWeapons[i] = CommonMenuMes1->textVars[i];
                int shownWeapons = weaponMenuSelectFrame->shownWeapons[i];
                int buildUps2 = weaponMenuSelectFrame->buildUps[i * 2];
                int n6 = buildUps2 + 100;
                if (shownWeapons != n6 && shownWeapons >= 101)
                    n5 = 1;
                int buildUps3 = weaponMenuSelectFrame->buildUps[i * 2 + 1];
                if (buildUps3 == 1)
                    CommonMenuMes1->textVars[i] = n6;
                else if (!buildUps3)
                    CommonMenuMes1->textVars[i] = 2;
                if (buildUps2 <= 0)
                    CommonMenuMes1->textVars[i] = -1;
            }
        }
        int mesId2 = commonMenuMes1().mesId;
        if ((mesId2 == buildMes || menuWepLevelUp().mode != -1) && ((screen2 != 5 && screen2 != 7) || !n5) && (mesId2 == buildMes || wepMenu().step != 11) && (mesId2 == buildMes || wepMenu().step != 13))
        {
            if (mesId2 == buildMes)
                return;
            if (wepMenu().step != 14)
                return;
        }
        int step5 = wepMenu().step;
        if (step5 == 14 || step5 == 13 || step5 == 11)
            commonMenuMes1().fitToText = 1;
        commonMenuMes1().mesId = -1;
        ClsMes_MakeMesWin(CommonMenuMes1, buildMes);
    }

    // int NowWeaponStatusValue(WEAPON_HAVE *): a weapon's status value now.
    DC_FUNCTION(0x1fbeb0, "NowWeaponStatusValue__FP11WEAPON_HAVE", int, NowWeaponStatusValue, (Pointer<WeaponHave> a0))
    {
        Frame<0x50> frame;
        Pointer<NowWeaponStatusValueFrame> nowWeaponStatusValueFrame(frame + 0x0);
        if (!a0)
            return 0;
        int n = 0;
        if (a0->abs >= GetWeaponMaxExp(a0) || GetNowItemNum(178, world().menuItems) > 0)
            n = 2;
        if (WeaponStatusBreakEnable(a0))
            n = n | 4;
        int n2 = n | 8;
        nowWeaponStatusValueFrame->buildUpCount = 0;
        if (WeaponStatusBuildUp(a0, frame + 0x4c) > 0 && !GetNowWeaponAttachNum(a0) && nowWeaponStatusValueFrame->buildUpCount > 0)
            n2 = n2 | 16;
        if (IsNotBuildUpWeapon(a0->weaponId))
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
            Pointer<CMenuCursor> menuCursor(CSaveData_GetMenuCursor(w.saveDataPtr));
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
        int n = 0;
        if (kind != 9)
        {
            if (kind == 10)
                n = int(AddressOf(w.menuUserStatus, attachStock[int(menuHaveData->fromSlot)]).address);
        }
        else
        {
            int weaponSlot = wepMenu().weaponSlot;
            n = w.menuWeapon.address + weaponSlot * 248 + (menuHaveData->fromSlot << 5) + 40;
        }
        if (n)
        {
            int n2 = int16_t(*Pointer<uint16_t>(n));
            MenuDataSwap5(n, AddressOf(g_WepMenu, gap030[288]));
            w.menuHaveData->itemId = n2;
            *Pointer<uint16_t>(n) = itemId;
        }
        Pointer<HaveItem> menuHaveData2 = w.menuHaveData;
        if (menuHaveData2->itemId >= 81)
            return;
        InitHaveData(menuHaveData2);
    }

    // void WeaponNameDraw(int, int, int): the weapon's name drawn.
    DC_FUNCTION(0x1f96d0, "WeaponNameDraw__Fiii", void, WeaponNameDraw, (int a0, int a1, int a2))
    {
        Frame<0xe0> frame;
        Pointer<WeaponNameDrawFrame> weaponNameDrawFrame(frame + 0x0);
        Pointer<IntRect> intRect(frame + 0xc0);
        Pointer<GsTexaReg> gsTexaReg(frame + 0xd8);
        World &w = world();
        MenuTextureReload(atoraNameMes().fontTexture);
        int i = wepMenu().weaponSlot - 1;
        for (int i2 = 0; turn(i2 < 4); i2++)
        {
            weaponNameDrawFrame->textVars[i2] = AtoraNameMes->textVars[i2];
            weaponNameDrawFrame->numbers[i2] = AtoraNameMes->numbers[i2];
        }
        int fptosi2 = fptosi(22.0f + w.weaponSelectScroll + Float(i * 214));
        atoraNameMes().numberSigned = 1;
        int weaponMsgNo;
        for (int i2 = 0; turn(i2 < 3); i2++)
        {
            int level = 0;
            if (fptosi2 >= -140 && fptosi2 < 631 && (a1 != 1 || i == wepMenu().weaponSlot) && i >= 0 && i < 10)
            {
                int step2 = wepMenu().step;
                if (((step2 != 8 && step2 != 9) || i != wepMenu().weaponSlot) && (wepMenu().screen <= 0 || i == wepMenu().weaponSlot) && (step2 == 10 || step2 < 8 || step2 >= 11) && (step2 != 7 || i == wepMenu().weaponSlot))
                {
                    weaponMsgNo = GetWeaponMsgNo(w.menuWeapon.address + i * 248);
                    if (weaponMsgNo < 0 || i < 0)
                        weaponMsgNo = 999;
                    if (weaponMsgNo < 101)
                        goto L1;
                    ClsMes_GetMesWidth_system(AtoraNameMes, weaponMsgNo);
                    level = Pointer<WeaponHave>(i * 248 + w.menuWeapon.address)->level;
                    goto L1;
                }
            }
            weaponMsgNo = 999;
        L1:
            int mesWidth_system = ClsMes_GetMesWidth_system(AtoraNameMes, weaponMsgNo);
            AtoraNameMes->textVars[i2] = weaponMsgNo;
            AtoraNameMes->numbers[i2] = level;
            int weaponNamePutX = GetWeaponNamePutX(fptosi2 + 66, mesWidth_system);
            if (level > 0)
            {
                weaponNamePutX -= 8;
                if (level / 10 > 0)
                    weaponNamePutX -= 8;
            }
            if (i2 >= 0 && i2 < 10)
            {
                AtoraNameMes->lines[i2].x = weaponNamePutX;
                AtoraNameMes->lines[i2].y = a0;
            }
            fptosi2 += 214;
            i++;
        }
        for (int i2 = 0; turn(i2 < 4); i2++)
        {
            if (AtoraNameMes->lines[i2].y >= 181)
            {
                AtoraNameMes->lines[i2].y = a0;
                AtoraNameMes->textVars[i2] = 999;
            }
        }
        for (int i2 = 0; turn(i2 < 4); i2++)
        {
            if (AtoraNameMes->textVars[i2] ^ weaponNameDrawFrame->textVars[i2] || AtoraNameMes->numbers[i2] != weaponNameDrawFrame->numbers[i2])
            {
                atoraNameMes().mesId = -1;
                ClsMes_MakeMesWin(AtoraNameMes, 150);
                break;
            }
        }
        atoraNameMes().alpha = a2;
        ClsMes_Step(AtoraNameMes);
        ClsMes_DrawMesWin(AtoraNameMes);
        if (wepMenu().screen)
            return;
        if (wepMenu().step)
            return;
        Pointer<CTexture> texture2(CTextureManager_GetTexture2(TexManager, 0x29d4e8 /* "frame_image" */, -1));
        if (!texture2)
            return;
        int vif1Packet = GetVif1Packet();
        CTextureManager_ReloadTexture(TexManager, vif1Packet, texture2->group);
        *Pointer<uint8_t>(texture2.address + 44) &= -5;
        gsTexaReg->value = *mgTexa;
        *Pointer<uint8_t>(frame + 0xd9) = (*Pointer<uint8_t>(frame + 0xd9) & -129) | 128;
        *Pointer<uint8_t>(gsTexaReg.address) = 128;
        MGSetGsTEXA(gsTexaReg);
        intRect->x = 0;
        intRect->y = 330;
        intRect->w = 260;
        intRect->h = 118;
        set2DSprite6(GetVif1Packet(), texture2, intRect, intRect, 64, 64, 64, a2 & 255);
        MGSetGsTEXA(0);
    }

    // void DrawAallWeapon(int, int, float, CCharacter *, WEAPON_HAVE *, int, int, int): the character's weapons drawn
    // in a ring (weaponSelectWave).
    DC_FUNCTION(0x1fb200, "DrawAallWeapon__FiifP10CCharacterP11WEAPON_HAVEiii", void, DrawAallWeapon, (int a0, int a1, Float a2, Pointer<CCharacter> a3, Pointer<WeaponHave> a4, int a5, int a6, int a7))
    {
        Frame<0xe0> frame;
        Pointer<DrawAallWeaponFrame> drawAallWeaponFrame(frame + 0x0);
        Pointer<FVector> vector(frame + 0xa0);
        Pointer<IntRect> intRect(frame + 0xb0);
        Pointer<IntRect> intRect2(frame + 0xc0);
        World &w = world();
        if (a4)
        {
            MenuTextureReload(w.menuWeaponModel);
            Float dptofp2 = 0.0f;
            *Pointer<Quad>(vector.address) = *Pointer<Quad>(0x2931e0);
            vector->x = a2;
            if (a3)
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
                int character2 = wepMenu().character;
                vector->x += asFloat(MenuWepPolyOffset[character2 * 10]);
                vector->y += asFloat(MenuWepPolyOffset[character2 * 10 + 1]);
                callAt<void>(a3->vtable->setPositionPtr, int(a3.address), int(vector.address));
                Float f2 = asFloat(MenuWepPolyOffset[character2 * 10 + 3]);
                callAt<void>(a3->vtable->setScaleXyz, int(a3.address), Float(f2), Float(f2), Float(f2));
                if (a6)
                {
                    uint64_t dpmul2 = dpmul(0x400921fb54442d18, litodp(w.cursorVibeCnt % 219 - 110));
                    dptofp2 = dptofp(dpdiv(dpmul2, litodp(110)));
                }
                int mode2 = menuWepLevelUp().mode;
                if (mode2 == -1 || mode2 == 3 || mode2 == 2)
                {
                    Float f3 = -1.5707964f;
                    uint64_t fptodp2 = fptodp(f3);
                    if (game_dpfgt(fptodp2, 0x400921fb54442d18))
                        f3 -= 3.1415927f;
                    Float f4 = 0.0f + dptofp2;
                    uint64_t fptodp3 = fptodp(f4);
                    if (game_dpfgt(fptodp3, 0x400921fb54442d18))
                        f4 -= 3.1415927f;
                    Float f5 = 0.62831855f;
                    uint64_t fptodp4 = fptodp(f5);
                    if (game_dpfgt(fptodp4, 0x400921fb54442d18))
                        f5 -= 3.1415927f;
                    callAt<void>(a3->vtable->setRotationXyz, int(a3.address), Float(f3), Float(f4), Float(f5));
                }
                callAt<void>(a3->vtable->draw, int(a3.address));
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
                    DrawWepStatus(a0 + 2, a1 + 102, a4, a5, a7);
                    DrawWepVolumeDisplay(a0, a1 + 20, a4, a7);
                    break;
                }
            }
            DrawWeaponNameBoard(a0 - 17, a1 - 50, a5, a7, 128);
            if (a5)
            {
                intRect2->x = 212;
                intRect2->y = 321;
                intRect2->w = 64;
                intRect2->h = 23;
                intRect->x = a0 + 10;
                intRect->y = a1 - 21;
                intRect->w = 64;
                intRect->h = 23;
                DrawMenu2DSprite(w.wepStatusTexture, intRect, intRect2, a7);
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
            int weaponHoleNum = GetWeaponHoleNum(a4->weaponId);
            int fptosi2 = fptosi(Float(a0 + 82) - Float(weaponHoleNum * 18 + 10) * drawAallWeaponFrame->holeScales[a6]);
            if (wepMenu().screen >= 8)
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
        Pointer<FVector> vector(frame + 0xf0);
        Pointer<FVector> vector2(frame + 0x190);
        Pointer<FMatrix> matrix(frame + 0x1a0);
        Pointer<IntRect> intRect(frame + 0x240);
        Pointer<IntRect> intRect2(frame + 0x250);
        World &w = world();
        int i = a0;
        Float f2 = a1;
        *Pointer<uint32_t>(frame + 0xb0) = Pointer<CDngStatusData>(a2 + w.menuUserStatus.address)->weaponSlots[0];
        int weaponSlot = wepMenu().weaponSlot;
        *Pointer<Quad>(frame + 0xc0) = *Pointer<Quad>(0x2931f0);
        *Pointer<Quad>(frame + 0xd0) = *Pointer<Quad>(0x293200);
        CCamera_SetRef(MenuCamera, frame + 0xc0);
        CCamera_SetPos(MenuCamera, frame + 0xd0);
        MGGetPLight(frame + 0x100, frame + 0x140);
        MGGetAmbient(frame + 0xe0);
        vector->z = 80.0f;
        vector->y = 80.0f;
        vector->x = 80.0f;
        *Pointer<Quad>(frame + 0x180) = *Pointer<Quad>(0x293210);
        sceVu0Normalize(vector2.address, frame + 0x180);
        int i2 = 0x293220;
        int i3 = matrix.address;
        int i4 = 4;
        do
        {
            Quad quad = *Pointer<Quad>(i2);
            i2 += 16;
            i4--;
            *Pointer<Quad>(i3) = quad;
            i3 += 16;
        } while (turn(i4 > 0));
        int i5 = 0x293260;
        int i6 = frame + 0x1e0;
        int i7 = 4;
        do
        {
            Quad quad = *Pointer<Quad>(i5);
            i5 += 16;
            i7--;
            *Pointer<Quad>(i6) = quad;
            i6 += 16;
        } while (turn(i7 > 0));
        matrix->m00 = vector2->x;
        matrix->m10 = vector2->y;
        matrix->m20 = vector2->z;
        MGSetPLight(matrix, frame + 0x1e0);
        int i8 = 0;
        while (turn(i8 < 10))
        {
            int fptosi2 = a3;
            if (i >= -96)
            {
                int screen = wepMenu().screen;
                if (screen < 8 || i8 == weaponSlot)
                {
                    if (i >= 631)
                        break;
                    Pointer<WeaponHave> weaponHave(w.menuWeapon.address + i8 * 248);
                    int n = 0;
                    if (i8 == *Pointer<uint32_t>(frame + 0xb0))
                        n = 1;
                    int n2 = 0;
                    if (i8 == weaponSlot)
                        n2 = 1;
                    if (n2)
                    {
                        if (wepMenu().step == 8)
                        {
                            int menuKind = menuWepLevelUp().menuKind;
                            if (menuKind != 6)
                            {
                                if (menuKind == 5)
                                {
                                    fptosi2 = fptosi(128.0f - 4.0f * menuWepLevelUp().fade);
                                    if (fptosi2 < 0)
                                        fptosi2 = 0;
                                }
                            }
                            else
                            {
                                if (menuWepLevelUp().hideMessage)
                                    fptosi2 = 0;
                                else
                                    fptosi2 = fptosi(menuWepLevelUp().fade);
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
                        int step2 = wepMenu().step;
                        int n3 = step2 < 7;
                        if (!n3)
                            goto L1;
                        if (!n3 && step2 < 15)
                            fptosi2 = 0;
                    }
                    vector->w = Float(fptosi2);
                    MGSetAmbient(vector);
                    if (w.menuWeaponModelRead == 2)
                    {
                        if (weaponHave->weaponId < 257)
                        {
                            MenuTextureReload(w.battleMenuReadBlock);
                            if (!n2 || wepMenu().step != 8)
                                DrawMenuNothing(i - 4, 130, 180, 150, 0x29d538 /* "wepstatus" */, 0, fptosi2);
                        }
                        else
                        {
                            int n3 = 0;
                            if (GetNowTestNo() == 1)
                            {
                                if (n)
                                {
                                    MenuTextureReload(w.menuTexBlock);
                                    uint64_t chara4And5 = btlWeaponCharaTex().chara4And5;
                                    *Pointer<Quad>(frame + 0x220) = *Pointer<Quad>(0x2932a0);
                                    *Pointer<uint64_t>(frame + 0x220 + 16) = chara4And5;
                                    intRect2->x = 0;
                                    intRect2->y = 0;
                                    intRect2->w = 100;
                                    intRect2->h = 100;
                                    intRect->x = i + 36;
                                    intRect->y = 150;
                                    intRect->w = 100;
                                    intRect->h = 99;
                                    DrawMenu2DSprite(CTextureManager_GetTexture2(TexManager, *Pointer<uint32_t>((wepMenu().character << 2) + (frame + 0) + 544), -1), intRect, intRect2, fptosi2 * 9 / 40);
                                    MenuTextureReload(w.menuWeaponModel);
                                }
                                int menuWeaponModelFrameNo = GetMenuWeaponModelFrameNo(i8);
                                if (menuWeaponModelFrameNo >= 0)
                                {
                                    n3 = (DngWeaponFrm + menuWeaponModelFrameNo).address;
                                    MenuWeaponSpSet(n3, weaponHave);
                                }
                            }
                            if (n3)
                                DrawAallWeapon(i, 160, f2, n3, weaponHave, n, n2, fptosi2);
                        }
                        menuMes().drawFlag = 0;
                        int screen2 = wepMenu().screen;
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
            f2 += 16.0f;
        }
        MGSetPLight(frame + 0x100, frame + 0x140);
        MGSetAmbient(frame + 0xe0);
        if (w.menuWeaponModelRead == 2)
        {
            int n = 0;
            int screen = wepMenu().screen;
            if (screen == 10 || screen == 9 || screen == 8 || screen == 11)
                n = 1;
            WeaponNameDraw(114, n, a3);
        }
        int screen = wepMenu().screen;
        if (screen != 8 && screen != 10 && screen != 9 && screen != 11)
        {
            int n = 0;
            if (screen)
                n = 1;
            FadeTexX(0, 204, 430, 210, 0x29d4e8 /* "frame_image" */, n);
        }
        if (wepMenu().step == 8)
            return;
        MenuClsMes_Step(g_MenuMes);
        MenuClsMes_Draw1(g_MenuMes, menuMes().x, menuMes().y, menuMes().alpha);
    }

    // void DrawBuildUpWeaponSelect(int, int, int): the build-up's weapon select drawn.
    DC_FUNCTION(0x200a40, "DrawBuildUpWeaponSelect__Fiii", void, DrawBuildUpWeaponSelect, (int a0, int a1, int a2))
    {
        Frame<0xb0> frame;
        Pointer<DrawBuildUpWeaponSelectFrame> drawBuildUpWeaponSelectFrame(frame + 0x0);
        World &w = world();
        MenuTextureReload(w.battleMenuReadBlock);
        int i = 0x293320 /* "33cA" */;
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
        Float lang4And5 = asFloat(buildUpSelectMesOffsets().lang4And5);
        int lang6 = buildUpSelectMesOffsets().lang6;
        *Pointer<uint64_t>(frame + 0x98) = *Pointer<uint64_t>(0x293358);
        *Pointer<uint32_t>(frame + 0x98 + 8) = lang4And5.bits;
        *Pointer<uint16_t>(frame + 0x98 + 12) = lang6;
        int menuLanguage = w.menuLanguage;
        MenuHelpWinDraw(a0 - 14 + Pointer<DrawBuildUpWeaponSelectFrame>(menuLanguage * 2 + drawBuildUpWeaponSelectFrame.address)->offsets[0], a1 - 12 + Pointer<DrawBuildUpWeaponSelectFrame>(menuLanguage * 2 + drawBuildUpWeaponSelectFrame.address)->offsets[1], drawBuildUpWeaponSelectFrame->scales[menuLanguage].x, drawBuildUpWeaponSelectFrame->scales[menuLanguage].y, 128);
        commonMenuMes1().fitToText = 0;
        commonMenuMes1().lines[0].x = a0;
        commonMenuMes1().lines[0].y = a1 - 6;
        int n = a1 + commonMenuMes1().cellH;
        commonMenuMes1().lines[1].x = a0;
        commonMenuMes1().lines[1].y = n - 6;
        int i4 = n + 30;
        int weaponStatusBuildUp = WeaponStatusBuildUp(GetNowSelectWeapon(), frame + 0xac);
        int i5 = 0;
        for (;;)
        {
            if (i5 >= weaponStatusBuildUp)
            {
                MenuTextureReload(commonMenuMes1().fontTexture);
                ClsMes_Step(CommonMenuMes1);
                ClsMes_DrawMesWin(CommonMenuMes1);
                return;
            }
            loopTurned();
            int n2 = 0;
            if (i5 == a2)
                n2 = 1;
            DrawWeaponNameBoard(a0 + 16, i4, n2, 128, 110);
            int weaponNamePutX = GetWeaponNamePutX(a0 + 118, ClsMes_GetMesWidth_system(CommonMenuMes1, CommonMenuMes1->textVars[i5]));
            int n3 = i5 + 2;
            if (n3 >= 0 && n3 < 10)
            {
                CommonMenuMes1->lines[i5 + 2].x = weaponNamePutX;
                CommonMenuMes1->lines[i5 + 2].y = i4 + 5;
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
        if (CGamePad_Down(GamePad, 32768))
        {
            n = 1;
            int boardCursor = wepMenu().boardCursor;
            if (boardCursor > 0)
                wepMenu().boardCursor = boardCursor - 1;
        }
        int weaponHoleNum = GetWeaponHoleNum(nowSelectWeapon->weaponId);
        int n2 = weaponHoleNum - 1;
        if (n2 < wepMenu().boardCursor)
        {
            wepMenu().boardCursor = n2;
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
        if (n)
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
            int boardCursor = wepMenu().boardCursor;
            if (boardCursor >= weaponHoleNum - 1)
            {
                wepMenu().screen = 10;
                int boardScroll = wepMenu().boardScroll;
                wepMenu().boardCursor = boardScroll * 5;
                return;
            }
            wepMenu().boardCursor = boardCursor + 1;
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
        int boardCursor = wepMenu().boardCursor;
        if (w.menuHaveData->itemId < 81)
        {
            if (nowSelectWeapon->attach[boardCursor].itemId <= 0)
            {
                ComMenuSePlay(2);
                return;
            }
            ComMenuSePlay(6);
            int itemId = w.menuHaveData->itemId;
            int itemId2 = nowSelectWeapon->attach[boardCursor].itemId;
            MenuDataSwap5(AddressOf(g_WepMenu, gap030[288]), AddressOf(nowSelectWeapon, attach[boardCursor]));
            w.menuHaveData->itemId = itemId2;
            nowSelectWeapon->attach[boardCursor].itemId = itemId;
            w.menuHaveData->fromSlot = wepMenu().boardCursor;
            w.menuHaveData->kind = 9;
            WeaponAllValueSet(nowSelectWeapon, frame + 0x60, 0);
            WeaponMenuCheckElemValue(nowSelectWeapon, frame + 0x60);
            return;
        }
        int weaponData = GetWeaponData(nowSelectWeapon->weaponId);
        if (w.menuHaveData->itemId == 90 && int8_t(*Pointer<uint8_t>(boardCursor + weaponData + 11)) != 2)
        {
            ComMenuSePlay(2);
            return;
        }
        ComMenuSePlay(5);
        int itemId = nowSelectWeapon->attach[boardCursor].itemId;
        int itemId2 = w.menuHaveData->itemId;
        MenuDataSwap5(AddressOf(nowSelectWeapon, attach[boardCursor]), AddressOf(g_WepMenu, gap030[288]));
        nowSelectWeapon->attach[boardCursor].itemId = itemId2;
        w.menuHaveData->itemId = itemId;
        w.menuHaveData->fromSlot = wepMenu().boardCursor;
        w.menuHaveData->kind = wepMenu().screen;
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
        int n = int(AddressOf(w.menuUserStatus, attachStock[wepMenu().boardCursor]).address);
        if (int16_t(*Pointer<uint16_t>(n)) < 81 && w.menuHaveData->itemId < 81)
        {
            ComMenuSePlay(2);
            return;
        }
        ComMenuSePlay(1);
        int itemId = w.menuHaveData->itemId;
        int n2 = int16_t(*Pointer<uint16_t>(n));
        MenuDataSwap5(n, AddressOf(g_WepMenu, gap030[288]));
        w.menuHaveData->itemId = n2;
        *Pointer<uint16_t>(n) = itemId;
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
    DC_FUNCTION(0x1f91f0, "DrawWepStatus__FiiP11WEAPON_HAVEii", void, DrawWepStatus, (int a0, int a1, int a2, int a3, int a4))
    {
        Frame<0x80> frame;
        Pointer<ScreenRect> screenRect(frame + 0x50);
        Pointer<IntRect> intRect(frame + 0x60);
        Pointer<IntRect> intRect2(frame + 0x70);
        int n = 0;
        if (a3)
            n = 52;
        intRect2->x = 212;
        intRect2->y = n;
        intRect2->w = 172;
        intRect2->h = 52;
        intRect->x = a0;
        intRect->y = a1 + 1;
        intRect->w = 172;
        intRect->h = 51;
        DrawMenu2DSprite(world().wepStatusTexture, intRect, intRect2, a4);
        *Pointer<Quad>(screenRect.address) = *Pointer<Quad>(0x293030);
        screenRect->x = a0 + 62;
        screenRect->y = a1 + 15;
        DrawWepDamageDraw(screenRect, a2, a4);
    }

    // void DrawWeaponNameBoard(int, int, int, int, int): the weapon's name board drawn.
    DC_FUNCTION(0x1f9580, "DrawWeaponNameBoard__Fiiiii", void, DrawWeaponNameBoard, (int a0, int a1, int a2, int a3, int a4))
    {
        Frame<0x90> frame;
        Pointer<IntRect> intRect(frame + 0x30);
        Pointer<IntRect> intRect2(frame + 0x40);
        Pointer<IntRect> intRect3(frame + 0x50);
        Pointer<IntRect> intRect4(frame + 0x60);
        Pointer<IntRect> intRect5(frame + 0x70);
        Pointer<IntRect> intRect6(frame + 0x80);
        World &w = world();
        intRect->x = a0;
        int n = a1 + 1;
        intRect->y = n;
        intRect->w = 40;
        intRect->h = 31;
        intRect2->x = a0 + 40;
        intRect2->y = n;
        intRect2->w = 153;
        intRect2->h = 31;
        intRect3->x = a0 + 172;
        intRect3->y = n;
        intRect3->w = 32;
        intRect3->h = 31;
        intRect4->x = 224;
        intRect4->y = 424;
        intRect4->w = 40;
        intRect4->h = 32;
        int n2 = a4 & 255;
        DrawMenu2DSprite2(w.wepStatusTexture, intRect, intRect4, n2, a4 & 255, n2, a3);
        intRect5->x = 264;
        intRect5->y = 424;
        intRect5->w = 120;
        intRect5->h = 32;
        int n3 = a4 & 255;
        DrawMenu2DSprite2(w.wepStatusTexture, intRect2, intRect5, n3, n3, n3, a3);
        intRect6->x = 212;
        intRect6->y = 468;
        intRect6->w = 32;
        intRect6->h = 32;
        int n4 = a4 & 255;
        DrawMenu2DSprite2(w.wepStatusTexture, intRect3, intRect6, n4, n4, n4, a3);
    }

    // void WepStatusVolumeDraw(RECT, int, int *, int, int, int, int): a status value's bar drawn.
    DC_FUNCTION(0x1f9c20, "WepStatusVolumeDraw__F4RECTiPiiiii", void, WepStatusVolumeDraw, (Pointer<ScreenRect> a0, int a1, int a2, int a3, int a4, int a5, int a6))
    {
        Frame<0xd0> frame;
        Pointer<WepStatusVolumeDrawFrame> wepStatusVolumeDrawFrame(frame + 0x0);
        Pointer<SpriteRgba> spriteRgba(frame + 0xb0);
        Pointer<SpriteRgba> spriteRgba2(frame + 0xb4);
        Pointer<SpriteRgba> spriteRgba3(frame + 0xb8);
        Pointer<SpriteRgba> spriteRgba4(frame + 0xbc);
        Pointer<IntRect> intRect(frame + 0xc0);
        World &w = world();
        Float y4 = asFloat(a0->y);
        Float width = asFloat(a0->width);
        Float height = asFloat(a0->height);
        wepStatusVolumeDrawFrame->rect.x = a0->x;
        wepStatusVolumeDrawFrame->rect.y = y4.bits;
        wepStatusVolumeDrawFrame->rect.width = width.bits;
        wepStatusVolumeDrawFrame->rect.height = height.bits;
        int y5 = wepStatusVolumeDrawFrame->rect.y;
        int fptosi2 = fptosi(Float(int(*Pointer<uint32_t>(a2 + 4) * a1)) / Float(int(*Pointer<uint32_t>(a2))));
        if (a1 < fptosi2)
            fptosi2 = a1;
        memcpy(spriteRgba.address, GetGradationColorInfo2(a3), 16);
        spriteRgba4->alpha = a4;
        spriteRgba3->alpha = a4;
        spriteRgba2->alpha = a4;
        spriteRgba->alpha = a4;
        intRect->x = wepStatusVolumeDrawFrame->rect.x;
        intRect->y = y5;
        intRect->w = fptosi2;
        intRect->h = 8;
        DrawMenuColorGradation(intRect, spriteRgba, spriteRgba2, spriteRgba3, spriteRgba4);
        fptosi(Float(int(*Pointer<uint32_t>(a2 + 8) * a1)) / Float(int(*Pointer<uint32_t>(a2))));
        fptosi(1.5f * Float(a4));
        if (a5 == 1 && a6 > 0)
        {
            DrawMenuNumber3(*Pointer<uint32_t>(a2 + 4), wepStatusVolumeDrawFrame->rect.x + wepStatusVolumeDrawFrame->rect.width, y5 + wepStatusVolumeDrawFrame->rect.height, g_WeaponVolumeNumberRect, w.wepStatusTexture, 2, 220, 0, 0, a4);
            return;
        }
        DrawMenuNumber(*Pointer<uint32_t>(a2 + 4), wepStatusVolumeDrawFrame->rect.x + wepStatusVolumeDrawFrame->rect.width, y5 + wepStatusVolumeDrawFrame->rect.height, w.wepStatusTexture, g_WeaponVolumeNumberRect, 2, a4);
    }

    // void DrawLimmitMax(int, int, int): a value's limit mark drawn.
    DC_FUNCTION(0x1f9eb0, "DrawLimmitMax__Fiii", void, DrawLimmitMax, (int a0, int a1, int a2))
    {
        Frame<0x30> frame;
        Pointer<IntRect> intRect(frame + 0x10);
        Pointer<IntRect> intRect2(frame + 0x20);
        intRect2->x = 248;
        intRect2->y = 344;
        intRect2->w = 30;
        intRect2->h = 10;
        intRect->x = a0;
        intRect->y = a1;
        intRect->w = 30;
        intRect->h = 10;
        DrawMenu2DSprite(world().wepStatusTexture, intRect, intRect2, a2);
    }

    // void DrawWeaponStatusTag(int, int, WEAPON_HAVE *, int, int, int): the weapon's status tag drawn.
    DC_FUNCTION(0x1fa0b0, "DrawWeaponStatusTag__FiiP11WEAPON_HAVEiii", void, DrawWeaponStatusTag, (int a0, int a1, Pointer<WeaponHave> a2, int a3, int a4, int a5))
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
        Pointer<IntRect> intRect(frame + 0x130);
        Pointer<IntRect> intRect2(frame + 0x140);
        Pointer<IntRect> intRect3(frame + 0x150);
        Pointer<IntRect> intRect4(frame + 0x160);
        Pointer<IntRect> intRect5(frame + 0x170);
        Pointer<IntRect> intRect6(frame + 0x180);
        Pointer<IntRect> intRect7(frame + 0x190);
        Pointer<IntRect> intRect8(frame + 0x1a0);
        World &w = world();
        argSpills2->r4 = a0;
        argSpills->r5 = a1;
        int weaponData = 0;
        if (a3 == 1)
            weaponData = GetWeaponData(a4);
        *Pointer<Quad>(frame + 0xc0) = *Pointer<Quad>(0x293090);
        drawWeaponStatusTagFrame->penX = argSpills2->r4 + 75;
        drawWeaponStatusTagFrame->penY = argSpills->r5 + 48;
        *Pointer<uint32_t>(frame + 0x1bc) = *Pointer<uint32_t>(0x2a2068);
        Float whp = a2->whp;
        drawWeaponStatusTagFrame->whpNow = fptosi(whp);
        int maxWhp = a2->maxWhp;
        drawWeaponStatusTagFrame->whpMax = maxWhp;
        int penX = drawWeaponStatusTagFrame->penX;
        int penY = drawWeaponStatusTagFrame->penY;
        int fptosi2 = fptosi(whp);
        drawWeaponStatusTagFrame->whp = fptosi2;
        if (Float(fptosi2) < whp)
            drawWeaponStatusTagFrame->whp = fptosi(1.0f + whp);
        int n = maxWhp * 126 / 99;
        int n2 = drawWeaponStatusTagFrame->whp * n / maxWhp;
        if (n2 >= 126)
            n2 = 126;
        intRect->x = drawWeaponStatusTagFrame->penX << 4;
        intRect->y = (penY >> 1) << 4;
        intRect->w = n << 4;
        intRect->h = 64;
        MGFillBox(intRect, 79, 79, 79, a5 & 255);
        memcpy(spriteRgba.address, GetGradationColorInfo2(25), 16);
        spriteRgba4->alpha = a5;
        spriteRgba3->alpha = a5;
        spriteRgba2->alpha = a5;
        spriteRgba->alpha = a5;
        intRect2->x = drawWeaponStatusTagFrame->penX;
        intRect2->y = penY;
        intRect2->w = n2;
        intRect2->h = 8;
        DrawMenuColorGradation(intRect2, spriteRgba, spriteRgba2, spriteRgba3, spriteRgba4);
        int n3 = penY + drawWeaponStatusTagFrame->digitStepY;
        for (int i = GetNumberKeta(maxWhp) - 1; turn(i > 0); i--)
            penX += drawWeaponStatusTagFrame->digitStepX;
        DrawMenuNumber(a2->maxWhp, penX, n3, w.wepStatusTexture, g_WeaponVolumeNumberRect, 1, a5);
        int texV = weaponVolumeNumberRect().texV;
        intRect4->x = weaponVolumeNumberRect().texU + 120;
        intRect4->y = texV;
        intRect4->w = 12;
        intRect4->h = 12;
        intRect3->x = penX - 32;
        intRect3->y = n3;
        intRect3->w = 12;
        intRect3->h = 11;
        DrawMenu2DSprite(w.wepStatusTexture, intRect3, intRect4, a5);
        DrawMenuNumber(drawWeaponStatusTagFrame->whp, penX - 32, n3, w.wepStatusTexture, g_WeaponVolumeNumberRect, 1, a5);
        drawWeaponStatusTagFrame->penY += 24;
        int penX2 = drawWeaponStatusTagFrame->penX;
        int penY2 = drawWeaponStatusTagFrame->penY;
        int weaponMaxExp = GetWeaponMaxExp(a2);
        int n4 = (a2->abs << 7) / weaponMaxExp;
        if (n4 >= 127)
            n4 = 126;
        intRect6->x = 256;
        intRect6->y = 120;
        intRect6->w = 8;
        intRect6->h = 8;
        intRect5->x = drawWeaponStatusTagFrame->penX;
        intRect5->y = penY2;
        intRect5->w = n4;
        intRect5->h = 8;
        DrawMenu2DSprite(w.wepStatusTexture, intRect5, intRect6, a5);
        int n5 = penY2 + drawWeaponStatusTagFrame->digitStepY;
        int numberKeta = GetNumberKeta(weaponMaxExp);
        while (turn(numberKeta >= 2))
        {
            penX2 += weaponVolumeNumberRect().digitW << 1;
            numberKeta--;
        }
        int drawMenuNumber = DrawMenuNumber(weaponMaxExp, penX2, n5, w.wepStatusTexture, g_WeaponVolumeNumberRect, 1, a5);
        int texV2 = weaponVolumeNumberRect().texV;
        intRect8->x = weaponVolumeNumberRect().texU + 120;
        intRect8->y = texV2;
        intRect8->w = 12;
        intRect8->h = 12;
        intRect7->x = drawMenuNumber - 11;
        intRect7->y = n5;
        intRect7->w = 12;
        intRect7->h = 11;
        DrawMenu2DSprite(w.wepStatusTexture, intRect7, intRect8, a5);
        DrawMenuNumber(a2->abs, drawMenuNumber - 11, n5, w.wepStatusTexture, g_WeaponVolumeNumberRect, 2, a5);
        *Pointer<Quad>(frame + 0xe0) = *Pointer<Quad>(0x2930a0);
        drawWeaponStatusTagFrame->values[0] = a2->attack;
        drawWeaponStatusTagFrame->values[1] = a2->endurance;
        drawWeaponStatusTagFrame->values[2] = a2->speed;
        drawWeaponStatusTagFrame->values[3] = a2->magic;
        *Pointer<Quad>(frame + 0xf0) = *Pointer<Quad>(0x2930b0);
        *Pointer<Quad>(frame + 0x100) = *Pointer<Quad>(0x2930c0);
        if (a3 == 1 && weaponData)
        {
            drawWeaponStatusTagFrame->others[0] = int16_t(*Pointer<uint16_t>(weaponData + 2));
            drawWeaponStatusTagFrame->others[1] = int16_t(*Pointer<uint16_t>(weaponData + 4));
            drawWeaponStatusTagFrame->others[2] = int16_t(*Pointer<uint16_t>(weaponData + 6));
            drawWeaponStatusTagFrame->others[3] = int16_t(*Pointer<uint16_t>(weaponData + 8));
        }
        Pointer<WeaponData> weaponData2(GetWeaponData(a2->weaponId));
        *Pointer<Quad>(frame + 0x110) = *Pointer<Quad>(0x2930d0);
        drawWeaponStatusTagFrame->maxima[0] = weaponData2->attackMax;
        drawWeaponStatusTagFrame->maxima[3] = weaponData2->magicMax;
        if (!a3)
        {
            for (int i = 0; turn(i < 4); i++)
            {
                *Pointer<uint32_t>(i * 4 + drawWeaponStatusTagFrame.address + 240) = GetWeaponAttachStatusUp(a2, i + 1);
                if (int(*Pointer<uint32_t>(i * 4 + drawWeaponStatusTagFrame.address + 240)) < 0)
                    *Pointer<uint32_t>(i * 4 + drawWeaponStatusTagFrame.address + 240) = 0;
            }
        }
        Float nowWeaponRate = GetNowWeaponRate(a2);
        if (a3 == 1)
            nowWeaponRate = 1.0f;
        if (nowWeaponRate > 1.0f)
        {
            drawWeaponStatusTagFrame->maxima[0] = fptosi(Float(drawWeaponStatusTagFrame->maxima[0]) * nowWeaponRate);
            drawWeaponStatusTagFrame->maxima[3] = fptosi(Float(drawWeaponStatusTagFrame->maxima[3]) * nowWeaponRate);
        }
        *Pointer<Quad>(screenRect.address) = *Pointer<Quad>(0x2930e0);
        screenRect->x = argSpills2->r4 + 74;
        screenRect->y = argSpills->r5 + 96;
        Float base = asFloat(wepStatusBarValues().base);
        *Pointer<uint64_t>(frame + 0x1b0) = *Pointer<uint64_t>(0x2930f0);
        drawWeaponStatusTagFrame->barBase[2] = base.bits;
        drawWeaponStatusTagFrame->barBase[0] = 100;
        for (int i = 0; turn(i < 4); i++)
        {
            int n6 = 0;
            int values = drawWeaponStatusTagFrame->values[i];
            drawWeaponStatusTagFrame->barBase[1] = values + drawWeaponStatusTagFrame->gains[i];
            drawWeaponStatusTagFrame->barBase[1] = fptosi(Float(drawWeaponStatusTagFrame->barBase[1]) * nowWeaponRate);
            int maxima = drawWeaponStatusTagFrame->maxima[i];
            if (drawWeaponStatusTagFrame->barBase[1] >= maxima)
            {
                drawWeaponStatusTagFrame->barBase[1] = maxima;
                n6 = 1;
            }
            drawWeaponStatusTagFrame->barBase[2] = values;
            if (drawWeaponStatusTagFrame->barBase[2] >= maxima)
                drawWeaponStatusTagFrame->barBase[2] = maxima;
            int fptosi3 = fptosi(Float(drawWeaponStatusTagFrame->barBase[1] << 7) / Float(drawWeaponStatusTagFrame->barBase[0]));
            if (fptosi3 >= 129)
                fptosi3 = 128;
            int n7 = drawWeaponStatusTagFrame->others[i] - values;
            DrawWeaponStatusWaku(screenRect->x, screenRect->y, fptosi3, n6);
            WepStatusVolumeDraw(screenRect, 128, frame + 0x1b0, i + 3, a5, a3, n7);
            if (n6)
                DrawLimmitMax(screenRect->x + 4, screenRect->y + 3, 128);
            screenRect->y += 16;
        }
    }

    // void DrawWeaponElemTag(int, int, WEAPON_HAVE *, int, int, int): the weapon's elements' tag drawn.
    DC_FUNCTION(0x1fa870, "DrawWeaponElemTag__FiiP11WEAPON_HAVEiii", void, DrawWeaponElemTag, (int a0, int a1, Pointer<WeaponHave> a2, int a3, int a4, int a5))
    {
        Frame<0x170> frame;
        Pointer<DrawWeaponElemTagFrame> drawWeaponElemTagFrame(frame + 0x0);
        Pointer<ScreenRect> screenRect(frame + 0xd0);
        Pointer<IntRect> intRect(frame + 0x120);
        Pointer<IntRect> intRect2(frame + 0x130);
        Pointer<IntRect> intRect3(frame + 0x140);
        Pointer<IntRect> intRect4(frame + 0x150);
        World &w = world();
        int weaponData = 0;
        if (a3 == 1)
            weaponData = GetWeaponData(a4);
        int element = a2->element;
        if (element < 5)
        {
            int n = element * 24;
            intRect2->x = 212;
            intRect2->y = n + 104;
            intRect2->w = 44;
            intRect2->h = 24;
            intRect->x = a0 + 6;
            intRect->y = a1 + 36 + n + 1;
            intRect->w = 44;
            intRect->h = 24;
            DrawMenu2DSprite(w.wepStatusTexture, intRect, intRect2, a5);
        }
        *Pointer<Quad>(screenRect.address) = *Pointer<Quad>(0x293100);
        screenRect->x = a0 + 74;
        screenRect->y = a1 + 48;
        Float nowWeaponRate = GetNowWeaponRate(a2);
        Float elem4 = asFloat(wepElemAttachUp().elem4);
        *Pointer<Quad>(frame + 0xe0) = *Pointer<Quad>(0x293110);
        drawWeaponElemTagFrame->attachUps[4] = elem4.bits;
        Float elem42 = asFloat(wepElemCompare().elem4);
        *Pointer<Quad>(frame + 0x100) = *Pointer<Quad>(0x293130);
        drawWeaponElemTagFrame->compare[4] = elem42.bits;
        if (!a3)
        {
            for (int i = 0; turn(i < 5); i++)
                drawWeaponElemTagFrame->attachUps[i] = GetWeaponAttachStatusUp(a2, i + 8);
        }
        if (a3 == 1 && weaponData)
        {
            for (int i = 0; turn(i < 5); i++)
                drawWeaponElemTagFrame->compare[i] = int16_t(*Pointer<uint16_t>(i * 2 + weaponData + 18));
        }
        Float base = asFloat(wepElemBarValues().base);
        *Pointer<uint64_t>(frame + 0x160) = *Pointer<uint64_t>(0x293148);
        drawWeaponElemTagFrame->barValues[2] = base.bits;
        drawWeaponElemTagFrame->barValues[0] = 100;
        for (int i = 0; turn(i < 5); i++)
        {
            int n = 0;
            drawWeaponElemTagFrame->elementValue = i + a2.address + 23;
            int elementValues = Pointer<WeaponHave>(i + a2.address)->elementValues[0];
            drawWeaponElemTagFrame->elementOffset = i << 2;
            drawWeaponElemTagFrame->barValues[1] = elementValues + Pointer<DrawWeaponElemTagFrame>(drawWeaponElemTagFrame->elementOffset + drawWeaponElemTagFrame.address)->attachUps[0];
            drawWeaponElemTagFrame->barValues[1] = fptosi(Float(drawWeaponElemTagFrame->barValues[1]) * nowWeaponRate);
            if (drawWeaponElemTagFrame->barValues[1] >= 99)
            {
                drawWeaponElemTagFrame->barValues[1] = 99;
                n = 1;
            }
            drawWeaponElemTagFrame->barValues[2] = Element(WeaponHave, elementValues, drawWeaponElemTagFrame->elementValue);
            if (drawWeaponElemTagFrame->barValues[2] >= 99)
                drawWeaponElemTagFrame->barValues[2] = 99;
            Float f2 = Float(drawWeaponElemTagFrame->barValues[1] << 7) / Float(drawWeaponElemTagFrame->barValues[0]);
            fptosi(f2);
            int fptosi2 = fptosi(f2);
            DrawWeaponStatusWaku(screenRect->x, screenRect->y, fptosi2, n);
            WepStatusVolumeDraw(screenRect, 128, frame + 0x160, i + 7, a5, a3, Pointer<DrawWeaponElemTagFrame>(drawWeaponElemTagFrame->elementOffset + drawWeaponElemTagFrame.address)->compare[0] - Element(WeaponHave, elementValues, drawWeaponElemTagFrame->elementValue));
            if (n)
                DrawLimmitMax(screenRect->x + 2, screenRect->y + 4, 128);
            screenRect->y += 24;
        }
        if (element >= 5)
            return;
        intRect4->x = 212;
        intRect4->y = 400;
        intRect4->w = 66;
        intRect4->h = 22;
        intRect3->x = a0 + 138;
        intRect3->y = a1 + 48 + element * 24;
        intRect3->w = 66;
        intRect3->h = 21;
        DrawMenu2DSprite(w.wepStatusTexture, intRect3, intRect4, (a5 * 110) >> 7);
    }

    // void DrawWeaponTagBoard(int, int, WEAPON_HAVE *, int, int, int): the weapon's tag board drawn.
    DC_FUNCTION(0x1faff0, "DrawWeaponTagBoard__FiiP11WEAPON_HAVEiii", void, DrawWeaponTagBoard, (int a0, int a1, int a2, int a3, int a4, int a5))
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
            intRect2->x = 0;
            intRect2->y = n4 * 10;
            intRect2->w = 212;
            intRect2->h = 170;
            intRect->x = a0;
            intRect->y = a1;
            intRect->w = 212;
            intRect->h = 170;
            int n5 = n3 & 255;
            DrawMenu2DSprite2(world().wepStatusTexture, intRect, intRect2, n5, n5, n5, a5);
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
        Pointer<IntRect> intRect(frame + 0x90);
        Pointer<IntRect> intRect2(frame + 0xa0);
        Pointer<IntRect> intRect3(frame + 0xb0);
        Pointer<IntRect> intRect4(frame + 0xc0);
        Pointer<IntRect> intRect5(frame + 0xd0);
        World &w = world();
        if (a0 < 10)
            return;
        if (a0 >= 621)
            return;
        if (!a2)
            return;
        int weaponData = GetWeaponData(a2->weaponId);
        int color2B = wepHoleColors().color2B;
        *Pointer<uint64_t>(frame + 0xe0) = *Pointer<uint64_t>(0x293948);
        *Pointer<uint8_t>(frame + 0xe0 + 8) = color2B;
        int fptosi2 = fptosi(Float(a0) + 10.0f);
        int n;
        for (int i = 0; turn(i < 6); i++)
        {
            if (Pointer<WeaponData>(i + weaponData)->slots[0] - 1 < 0)
                return;
            if (a2->attachBytes[i] == 3)
            {
                intRect3->x = 212;
                intRect3->y = 308;
                intRect3->w = 26;
                intRect3->h = 13;
                intRect2->x = fptosi2 + 8;
                intRect2->y = a1 + 16;
                intRect2->w = fptosi(26.0f);
                intRect2->h = fptosi(12.0f);
                DrawMenu2DSprite(w.wepStatusTexture, intRect2, intRect3, a4);
            }
            int n2 = 224;
            int n3 = 0;
            if (a2->attach[i].itemId > 0)
            {
                n2 = 266;
                n3 = 1;
            }
            intRect->x = 212;
            intRect->y = n2;
            intRect->w = 42;
            intRect->h = 42;
            intRect4->x = fptosi2 + 1;
            intRect4->y = a1 + 2;
            intRect4->w = 42;
            intRect4->h = 41;
            DrawMenu2DSprite2(w.wepStatusTexture, intRect4, intRect, 0, 0, 0, (a4 * 80) >> 7);
            if (Pointer<WeaponData>(i + weaponData)->slots[0] != 2)
                n = frame + 0xe0;
            else
            {
                n = frame + 0xe3;
                if (n3)
                    n = frame + 0xe6;
            }
            intRect5->x = fptosi2;
            intRect5->y = a1 + 1;
            intRect5->w = 42;
            intRect5->h = 41;
            DrawMenu2DSprite2(w.wepStatusTexture, intRect5, intRect, *Pointer<uint8_t>(n), *Pointer<uint8_t>(n + 1), *Pointer<uint8_t>(n + 2), a4);
            fptosi2 += 42;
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
            if (a0->weaponId == defWeapon_5[i])
                n = 1;
        }
        if (uint32_t(a1) >= 6)
            printf(int(0x29e2c8 /* "now %d  ??? \n" */), a1, i);
        else
        {
            jumpTable();
            switch (a1)
            {
            case 0:
                printf(int(0x29e200 /* "abs full\n" */), a1, i);
                if (n == 1)
                    printf(int(0x29e210 /* "this weapon default\n" */));
                else
                    a0->abs = GetWeaponMaxExp(a0);
                break;
            case 1:
                if (IsDefaultWeapon(a0->weaponId) >= 0)
                    printf(int(0x29e230 /* "default Weapon\n" */), a1, i);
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
                        if (a0->magic < 0)
                            a0->magic = 0;
                    }
                    else if (i2 == 2)
                    {
                        a0->speed -= n2;
                        if (a0->speed < 0)
                            a0->speed = 0;
                    }
                    else if (i2 != 1)
                    {
                        if (!i2)
                        {
                            a0->attack -= n2;
                            if (a0->attack <= 0)
                                a0->attack = 1;
                        }
                    }
                    else
                    {
                        a0->endurance -= n2;
                        if (a0->endurance < 0)
                            a0->endurance = 0;
                    }
                    LocalWeaponDataChange(AddressOf(a0, elementValues[0]), 5, 2, 3);
                    LocalWeaponDataChange(AddressOf(a0, vsValues[0]), 3, 2, 2);
                    LocalWeaponDataChange(AddressOf(a0, vsValues[3]), 3, 2, 2);
                    LocalWeaponDataChange(AddressOf(a0, vsValues[6]), 4, 2, 2);
                }
                break;
            case 2:
                if (IsDefaultWeapon(a0->weaponId) >= 0)
                    printf(int(0x29e240 /* "this weapon No.%d is default\n" */), int(a0->weaponId), i);
                else
                {
                    int n2 = rand() % 3 + 3;
                    a0->maxWhp += n2;
                    if (a0->maxWhp >= 100)
                        a0->maxWhp = 99;
                    printf(int(0x29e260 /* "WHp up is %d\n" */), n2);
                    printf(int(0x29e270 /* "now MaxWHp is %d\n" */), int(a0->maxWhp));
                }
                break;
            case 3:
                if (IsDefaultWeapon(a0->weaponId) < 0)
                {
                    int n2 = rand() % 3 + 3;
                    a0->maxWhp -= n2;
                    Float f2 = Float(a0->maxWhp);
                    if (f2 < a0->whp)
                        a0->whp = f2;
                    if (a0->maxWhp <= 0)
                        a0->maxWhp = 1;
                    printf(int(0x29e290 /* "WHp down is %d\n" */), n2);
                    printf(int(0x29e270 /* "now MaxWHp is %d\n" */), int(a0->maxWhp));
                }
                break;
            case 4:
                printf(int(0x29e2a0 /* "whp cure\n" */), a1, i);
                if (n == 1)
                {
                    Pointer<CDngStatusData> dunStatus = w.dunStatus;
                    if (dunStatus)
                    {
                        int chara2 = dunStatus->chara;
                        EquipWeaponFrame(DefaultWeapon, chara2, w.dunWeaponFlag);
                        if (chara2 == 5)
                        {
                            w.dunShotEffect = CharaMainEffectCrash.address;
                            btActStatus().weaponEffectKind = 0;
                        }
                        int dunStatus2 = w.dunStatus.address;
                        int weaponSlots = Pointer<CDngStatusData>(chara2 + dunStatus2)->weaponSlots[0];
                        MenuWeaponSpSet(MainWeapon, dunStatus2 + chara2 * 2728 + 17676 + weaponSlots * 248);
                        printf(int(0x29e2b0 /* "equip default Weapon\n" */));
                    }
                }
                else
                    a0->whp = Float(a0->maxWhp);
                break;
            default:
            {
                Float f2 = a0->whp / 4.0f;
                a0->whp = f2;
                if (f2 < 1.0f)
                    a0->whp = 1.0f;
                break;
            }
            }
        }
    }

    // WEAPON_HAVE *GetNowSelectWeapon(): the weapon selected now (in menuUserStatus).
    DC_FUNCTION(0x1f3f00, "GetNowSelectWeapon__Fv", int, GetNowSelectWeapon, ())
    {
        int weaponSlot = wepMenu().weaponSlot;
        return int(AddressOf(world().menuUserStatus, charaWeapons[wepMenu().character].weapons[weaponSlot]).address);
    }

    // void DrawNowEquipWeaponMark(int, int, int, int, int): the equipped weapon's mark drawn.
    DC_FUNCTION(0x22f9d0, "DrawNowEquipWeaponMark__Fiiiii", void, DrawNowEquipWeaponMark, (int a0, int a1, int a2, int a3, int a4))
    {
        Frame<0x80> frame;
        Pointer<IntRect> intRect(frame + 0x50);
        Pointer<IntRect> intRect2(frame + 0x60);
        Pointer<ArgSpills> argSpills(frame + 0x70);
        Pointer<MenuClipV> menuClipV(frame + 0x78);
        Pointer<MenuClipHeight> menuClipHeight(frame + 0x7c);
        World &w = world();
        argSpills->r5 = a1;
        menuClipV->v = 192;
        menuClipHeight->height = 40;
        MenuTextureClip(frame + 0x74, menuClipV, menuClipHeight, a2, a3);
        int r5 = argSpills->r5;
        if (r5 + menuClipHeight->height < a2)
            return;
        if (r5 >= a3)
            return;
        MenuTextureReload(w.perBrdTexture->group);
        int height = menuClipHeight->height;
        int v = menuClipV->v;
        intRect2->x = 276;
        intRect2->y = v;
        intRect2->w = 40;
        intRect2->h = height;
        int r52 = argSpills->r5;
        intRect->x = a0;
        intRect->y = r52;
        intRect->w = 40;
        intRect->h = height;
        DrawMenu2DSprite(w.perBrdTexture, intRect, intRect2, a4);
    }

    // void WeaponAllValueSet(WEAPON_HAVE *, WEAPON_HAVE *, int): a weapon's values (its attack, endurance and
    // attributes) set from another's and its attachments.
    DC_FUNCTION(0x225b60, "WeaponAllValueSet__FP11WEAPON_HAVEP11WEAPON_HAVEi", void, WeaponAllValueSet, (Pointer<WeaponHave> a0, Pointer<WeaponHave> a1, int a2))
    {
        Frame<0xd0> frame;
        Pointer<WeaponAllValueSetFrame> weaponAllValueSetFrame(frame + 0x0);
        Pointer<WeaponData> weaponData(GetWeaponData(a0->weaponId));
        if (!weaponData)
            return;
        memset(frame + 0xa0, 0, 32);
        Float nowWeaponRate = GetNowWeaponRate(a0);
        if (a2)
            nowWeaponRate = 1.0f;
        int statusFlags = a0->statusFlags;
        memcpy(a1.address, a0.address, 248);
        for (int i = 0; turn(i < GetWeaponHoleNum(a0->weaponId)); i++)
        {
            if (Pointer<WeaponData>(i + weaponData.address)->slots[0] <= 0)
                break;
            Float f2 = 1.0f;
            if (Pointer<WeaponHave>(i + a0.address)->attachBytes[0] == 3)
                f2 = 2.0f;
            PlusAttachmentVolume(frame + 0xa0, AddressOf(a0, attach[i]), f2);
            if (a0->attach[i].itemId == 90)
            {
                int statusFlags2 = a0->attach[i].statusFlags;
                if (statusFlags2 && statusFlags2 != 1)
                    statusFlags = statusFlags | statusFlags2;
            }
        }
        a1->statusFlags = CheckWeaponOptionStatus(statusFlags);
        *Pointer<Quad>(frame + 0xc0) = *Pointer<Quad>(0x294170);
        weaponAllValueSetFrame->maxima[0] = weaponData->attackMax;
        weaponAllValueSetFrame->maxima[3] = weaponData->magicMax;
        weaponAllValueSetFrame->maxima[0] = fptosi(Float(weaponAllValueSetFrame->maxima[0]) * nowWeaponRate);
        weaponAllValueSetFrame->maxima[3] = fptosi(Float(weaponAllValueSetFrame->maxima[3]) * nowWeaponRate);
        int fptosi2 = fptosi(Float(a1->attack + weaponAllValueSetFrame->sum.values[0]) * nowWeaponRate);
        if (weaponAllValueSetFrame->maxima[0] < fptosi2)
            a1->attack = weaponAllValueSetFrame->maxima[0];
        else
            a1->attack = fptosi2;
        int fptosi3 = fptosi(Float(a1->endurance + weaponAllValueSetFrame->sum.values[1]) * nowWeaponRate);
        if (weaponAllValueSetFrame->maxima[1] < fptosi3)
            a1->endurance = *Pointer<uint16_t>(frame + 0xc4);
        else
            a1->endurance = fptosi3;
        int fptosi4 = fptosi(Float(a1->speed + weaponAllValueSetFrame->sum.values[2]) * nowWeaponRate);
        if (fptosi4 >= weaponAllValueSetFrame->maxima[2])
            a1->speed = *Pointer<uint16_t>(frame + 0xc8);
        else
            a1->speed = fptosi4;
        int fptosi5 = fptosi(Float(a1->magic + weaponAllValueSetFrame->sum.values[3]) * nowWeaponRate);
        if (weaponAllValueSetFrame->maxima[3] < fptosi5)
            a1->magic = *Pointer<uint16_t>(frame + 0xcc);
        else
            a1->magic = fptosi5;
        for (int i = 0; turn(i < 5); i++)
        {
            int fptosi6 = fptosi(Float(Pointer<WeaponHave>(i + a1.address)->elementValues[0] + Pointer<WeaponAllValueSetFrame>(i + weaponAllValueSetFrame.address)->sum.elements[0]) * nowWeaponRate);
            if (fptosi6 >= 99)
                Pointer<WeaponHave>(i + a1.address)->elementValues[0] = 99;
            else
                Pointer<WeaponHave>(i + a1.address)->elementValues[0] = fptosi6;
        }
        for (int i = 0; turn(i < 10); i++)
        {
            int fptosi6 = fptosi(Float(Pointer<WeaponHave>(i + a1.address)->vsValues[0] + Pointer<WeaponAllValueSetFrame>(i + weaponAllValueSetFrame.address)->sum.vsValues[0]) * nowWeaponRate);
            if (fptosi6 >= 99)
                Pointer<WeaponHave>(i + a1.address)->vsValues[0] = 99;
            else
                Pointer<WeaponHave>(i + a1.address)->vsValues[0] = fptosi6;
        }
    }

    // void WeaponOptionStatusDraw(WEAPON_HAVE *, int, int, int): a weapon's status page drawn (its values and bars).
    DC_FUNCTION(0x20f7f0, "WeaponOptionStatusDraw__FP11WEAPON_HAVEiii", void, WeaponOptionStatusDraw, (Pointer<WeaponHave> a0, int a1, int a2, int a3))
    {
        Frame<0xc0> frame;
        Pointer<IntRect> intRect(frame + 0xa0);
        Pointer<IntRect> intRect2(frame + 0xb0);
        int i = a1;
        int i2 = a2;
        int statusFlags = a0->statusFlags;
        for (int i3 = 0; turn(i3 < 6); i3++)
        {
            int statusFlags2 = a0->attach[i3].statusFlags;
            if (statusFlags2 && statusFlags2 != 1)
                statusFlags = statusFlags | statusFlags2;
        }
        int weaponOptionStatus = CheckWeaponOptionStatus(statusFlags);
        int texture2 = CTextureManager_GetTexture2(TexManager, 0x29e1c8 /* "charaface" */, -1);
        if (!texture2)
            return;
        int i3 = 0;
        intRect->x = 236;
        intRect->y = 80;
        intRect->w = 20;
        intRect->h = 20;
        for (int i4 = 1; turn(i4 < 14); i4++)
        {
            if (i4 == 8)
                intRect->x -= intRect->w;
            if (weaponOptionStatus & (1 << (i4 & 31)))
            {
                int i5 = i4;
                if (i4 >= 8)
                    i5 = i4 - 7;
                if (i4 == 8 && i5 == 1)
                    i5++;
                if (i4 == 9 && i5 == 2)
                    i5--;
                intRect->y = intRect->h * (i5 - 1) + 80;
                intRect2->x = i;
                intRect2->y = i2;
                intRect2->w = 20;
                intRect2->h = 21;
                DrawMenu2DSprite(texture2, intRect2, intRect, a3);
                i += intRect->w;
                i3++;
                if (i3 == 5)
                {
                    i = a1;
                    i2 += intRect->h;
                }
            }
        }
    }

    // void WeaponStarDraw(int, int, WEAPON_HAVE *, int): a weapon's stars drawn.
    DC_FUNCTION(0x20fa20, "WeaponStarDraw__FiiP11WEAPON_HAVEi", void, WeaponStarDraw, (int a0, int a1, Pointer<WeaponHave> a2, int a3))
    {
        Frame<0xe0> frame;
        Pointer<IntRect> intRect(frame + 0xa0);
        Pointer<IntRect> intRect2(frame + 0xb0);
        Pointer<IntRect> intRect3(frame + 0xc0);
        Pointer<IntRect> intRect4(frame + 0xd0);
        if (!a2)
            return;
        int texture2 = CTextureManager_GetTexture2(TexManager, 0x29e1d8 /* "wepstatus" */, -1);
        int starTotal = a2->starTotal;
        if (starTotal >= 50)
            starTotal = 49;
        int i = a0 + 76;
        intRect->x = 264;
        intRect->y = 374;
        intRect->w = 24;
        intRect->h = 24;
        int i2 = 0;
        while (turn(i2 < starTotal / 10))
        {
            intRect2->x = i;
            intRect2->y = a1;
            intRect2->w = intRect->w;
            intRect2->h = intRect->h;
            DrawMenu2DSprite(texture2, intRect2, intRect, a3);
            i2++;
            i += intRect->w;
        }
        int i3 = a0 - 6;
        int i4 = 0;
        while (turn(i4 < starTotal % 10))
        {
            intRect4->x = 266;
            intRect4->y = 354;
            intRect4->w = 20;
            intRect4->h = 20;
            intRect3->x = i3;
            intRect3->y = a1 + 22;
            intRect3->w = 20;
            intRect3->h = 20;
            DrawMenu2DSprite(texture2, intRect3, intRect4, a3);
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
        if (a1->weaponId != 272)
            return;
        Pointer<CFrame> frame2(CFrame_SearchFrame(a0->rootFrame, 0x29dd98 /* "w15a" */));
        Pointer<CFrame> frame3(CFrame_SearchFrame(a0->rootFrame, 0x29dda0 /* "w15b" */));
        if (!frame2)
            return;
        if (!frame3)
            return;
        uint64_t fptodp2 = fptodp(a1->whp);
        uint64_t litodp2 = litodp(a1->maxWhp);
        int n;
        int n2;
        if (game_dpfle(fptodp2, dpmul(0x3fc999999999999a, litodp2)))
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
        if (a0->weaponId != 272)
            return Float(1.0f);
        if (a0->whp <= 0.2f * Float(a0->maxWhp))
            return Float(1.5f);
        return Float(1.0f);
    }

    // int GetWeaponMsgNo(WEAPON_HAVE *): a weapon's message number.
    DC_FUNCTION(0x22a7e0, "GetWeaponMsgNo__FP11WEAPON_HAVE", int, GetWeaponMsgNo, (Pointer<WeaponHave> a0))
    {
        if (!a0)
            return 0;
        int weaponId = a0->weaponId;
        if (weaponId < 257)
            return 999;
        Pointer<ItemInfo> commonItemInfo(GetCommonItemInfo(weaponId));
        return commonItemInfo->message + 100;
    }

    // int GetWeaponMaxExp(WEAPON_HAVE *): the ABS a weapon needs to level up (the cheats' weapon level-up calls it).
    DC_FUNCTION(0x232080, "GetWeaponMaxExp__FP11WEAPON_HAVE", int, GetWeaponMaxExp, (Pointer<WeaponHave> a0))
    {
        if (!a0)
            return 0;
        Pointer<WeaponData> weaponData(GetWeaponData(a0->weaponId));
        if (!weaponData)
            return 1;
        int expBase = int8_t(uint8_t(weaponData->expBase));
        for (int i = 0; turn(i < a0->level); i++)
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
    DC_FUNCTION(0x1f3da0, "GetDefaultWeaponNo__Fi", int, GetDefaultWeaponNo, (int a0))
    {
        return int16_t(MenuDefaultWeaponNo[a0]);
    }

    // IsDefaultWeapon(int): it calls GetDefaultWeaponNo.
    DC_FUNCTION(0x1f3dc0, "IsDefaultWeapon__Fi", int, IsDefaultWeapon, (int a0))
    {
        for (int i = 0; turn(i < 6); i++)
        {
            int defaultWeaponNo = GetDefaultWeaponNo(i);
            if (defaultWeaponNo == a0 || defaultWeaponNo + 1 == a0)
                return i;
        }
        return -1;
    }

    // SetNowEquipWeaponDataForMsg(int, int): a leaf (no calls).
    DC_FUNCTION(0x1f3e50, "SetNowEquipWeaponDataForMsg__Fii", void, SetNowEquipWeaponDataForMsg, (int a0, int a1))
    {
        itemMenuMode().nowEquipKind = a0;
        itemMenuMode().nowEquipNumber = a1;
    }

    // GetNowEquipWeaponDataForMsg(int &, int &): it calls GetCommonItemInfo.
    DC_FUNCTION(0x1f3e70, "GetNowEquipWeaponDataForMsg__FRiRi", void, GetNowEquipWeaponDataForMsg, (int a0, int a1))
    {
        Pointer<ItemInfo> commonItemInfo(GetCommonItemInfo(itemMenuMode().nowEquipKind));
        if (commonItemInfo)
            *Pointer<uint32_t>(a0) = commonItemInfo->message;
        else
            *Pointer<uint32_t>(a0) = 0;
        *Pointer<uint32_t>(a1) = itemMenuMode().nowEquipNumber;
    }

    // GetGradationColorInfo2(int): a leaf (no calls).
    DC_FUNCTION(0x1f3ee0, "GetGradationColorInfo2__Fi", int, GetGradationColorInfo2, (int a0))
    {
        return (MenuColorInfo2 + a0 * 16).address;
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
        Pointer<IntRect> intRect(frame + 0x20);
        *Pointer<Quad>(frame + 0x10) = *Pointer<Quad>(0x293080);
        intRect->x = a0 - 1;
        intRect->y = a1 - 1;
        intRect->w = a2 + 2;
        intRect->h = 10;
        int n = (a3 << 3) + (frame + 0) + 16;
        DrawMenuSideGradation(intRect, n, n + 4);
    }

    // DrawWeaponVsMonster(int, int, WEAPON_HAVE *, int, int, int): it calls GetWeaponData, GetWeaponAttachStatusUp,
    // GetNowWeaponRate, fptosi, DrawWeaponStatusWaku, WepStatusVolumeDraw, DrawLimmitMax.
    DC_FUNCTION(0x1faca0, "DrawWeaponVsMonster__FiiP11WEAPON_HAVEiii", void, DrawWeaponVsMonster, (int a0, int a1, int a2, int a3, int a4, int a5))
    {
        Frame<0x150> frame;
        Pointer<DrawWeaponVsMonsterFrame> drawWeaponVsMonsterFrame(frame + 0x0);
        Pointer<ArgSpills> argSpills(frame + 0xb8);
        Pointer<ScreenRect> screenRect(frame + 0xd0);
        argSpills->r9 = a5;
        Pointer<WeaponData> weaponData(nullptr);
        if (a3 == 1)
            weaponData = Pointer<WeaponData>(GetWeaponData(a4));
        drawWeaponVsMonsterFrame->firstRowY = a1 + 48;
        *Pointer<Quad>(screenRect.address) = *Pointer<Quad>(0x293160);
        screenRect->x = a0 + 34;
        screenRect->y = drawWeaponVsMonsterFrame->firstRowY;
        Float base = asFloat(wepVsMonsterBarValues().base);
        *Pointer<uint64_t>(frame + 0x140) = *Pointer<uint64_t>(0x293170 /* "d" */);
        drawWeaponVsMonsterFrame->barBase = base.bits;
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
            Quad quad = *Pointer<Quad>(i4);
            i4 += 16;
            i6--;
            *Pointer<Quad>(i5) = quad;
            i5 += 16;
        } while (turn(i6 > 0));
        *Pointer<uint64_t>(i5) = *Pointer<uint64_t>(i4);
        if (!a3)
        {
            for (int i7 = 0; turn(i7 < 10); i7++)
                drawWeaponVsMonsterFrame->attachUps[i7] = GetWeaponAttachStatusUp(a2, i7 + 14);
        }
        if (a3 == 1)
        {
            for (int i7 = 0; turn(i7 < 10); i7++)
                drawWeaponVsMonsterFrame->dataValues[i7] = weaponData->vsValues[i7];
        }
        Float nowWeaponRate = GetNowWeaponRate(a2);
        for (int i7 = 0; turn(i7 < 10); i7++)
        {
            int n = 0;
            drawWeaponVsMonsterFrame->barValue = Pointer<WeaponHave>(i7 + a2)->vsValues[0] + drawWeaponVsMonsterFrame->attachUps[i7];
            drawWeaponVsMonsterFrame->barValue = fptosi(Float(drawWeaponVsMonsterFrame->barValue) * nowWeaponRate);
            if (drawWeaponVsMonsterFrame->barValue >= 99)
            {
                n = 1;
                drawWeaponVsMonsterFrame->barValue = 99;
            }
            drawWeaponVsMonsterFrame->barBase = Pointer<WeaponHave>(i7 + a2)->vsValues[0];
            if (drawWeaponVsMonsterFrame->barBase >= 99)
                drawWeaponVsMonsterFrame->barBase = 99;
            Float f2 = Float(drawWeaponVsMonsterFrame->barValue << 6) / Float(drawWeaponVsMonsterFrame->barMax);
            fptosi(f2);
            int fptosi2 = fptosi(f2);
            DrawWeaponStatusWaku(screenRect->x, screenRect->y, fptosi2, n);
            WepStatusVolumeDraw(screenRect, 64, frame + 0x140, i7 + 12, argSpills->r9, a3, drawWeaponVsMonsterFrame->dataValues[i7] - Pointer<WeaponHave>(i7 + a2)->vsValues[0]);
            if (n)
                DrawLimmitMax(screenRect->x + 30, screenRect->y + 4, 128);
            screenRect->y += 24;
            if (i7 == 4)
            {
                screenRect->x = a0 + 138;
                screenRect->y = drawWeaponVsMonsterFrame->firstRowY;
            }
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
        int element = a0->element;
        if (element >= 0 && element < 5 && int8_t(*Pointer<uint8_t>(element + a1 + 23)) <= 0)
            a0->element = 5;
        if (a0->element == 5 && EnableWeaponElemNone(a0->weaponId))
            SetWeaponElementStatus(a0);
        printf(int(0x29d890 /* "now active elem = %d\n" */), int(a0->element));
        printf(int(0x29d8b0 /* "now active vol  = %d\n" */), int(int8_t(*Pointer<uint8_t>(a0->element + a0.address + 23))));
    }

    // WeaponMenuKastumSelectUp(int, int): a leaf (no calls).
    DC_FUNCTION(0x1fde70, "WeaponMenuKastumSelectUp__Fii", int, WeaponMenuKastumSelectUp, (int a0, int a1))
    {
        if (!a0)
            a0 = 7;
        while (turn(a0 >= 4))
        {
            if (a1 & (1 << ((a0 - 4) & 31)))
                return a0 - 1;
            a0--;
        }
        return 3;
    }

    // WeaponMenuKastumSelectDown(int, int): a leaf (no calls).
    DC_FUNCTION(0x1fded0, "WeaponMenuKastumSelectDown__Fii", int, WeaponMenuKastumSelectDown, (int a0, int a1))
    {
        while (turn(a0 < 7))
        {
            if (a1 & (1 << ((a0 - 3) & 31)))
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
        int n = 0;
        int n2 = int16_t(*Pointer<uint16_t>(0x2a207c /* "\n" */));
        *Pointer<uint32_t>(frame + 0x128) = *Pointer<uint32_t>(0x2a2078);
        weaponMenuTagKeyFrame->columnRows[2] = n2;
        if (wepMenu().row < 0)
            wepMenu().row = 0;
        int n3 = (wepMenu().column << 1) + weaponMenuTagKeyFrame.address + 296;
        if (int16_t(*Pointer<uint16_t>(n3)) < wepMenu().row)
            wepMenu().row = *Pointer<uint8_t>(n3);
        Pointer<WeaponHave> nowSelectWeapon(GetNowSelectWeapon());
        GetWeaponHoleNum(nowSelectWeapon->weaponId);
        int column = wepMenu().column;
        if (column == 2)
        {
            if (CGamePad_Down(GamePad, 4096))
            {
                n = 1;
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
                n = 1;
                int row = wepMenu().row;
                if (row % 5 != 4)
                    wepMenu().row = row + 1;
            }
            else if (CGamePad_Down(GamePad, 32768))
            {
                n = 1;
                int row = wepMenu().row;
                if (row >= 5)
                    wepMenu().row = row - 5;
            }
            else if (CGamePad_Down(GamePad, 64))
            {
                n = 1;
                ComMenuSePlay(2);
            }
        }
        else if (column != 1)
        {
            if (!column)
            {
                if (CGamePad_Down(GamePad, 4096))
                {
                    n = 1;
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
                    n = 1;
                    int row = wepMenu().row;
                    if (row < weaponMenuTagKeyFrame->columnRows[wepMenu().column])
                        wepMenu().row = row + 1;
                }
                else if (CGamePad_Down(GamePad, 64))
                {
                    n = 1;
                    ComMenuSePlay(2);
                }
            }
        }
        else if (CGamePad_Down(GamePad, 4096))
        {
            n = 1;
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
            n = 1;
            int row = wepMenu().row;
            if (row < weaponMenuTagKeyFrame->columnRows[wepMenu().column])
                wepMenu().row = row + 1;
        }
        else if (CGamePad_Down(GamePad, 64))
        {
            n = 1;
            int nowSelectWeapon2 = GetNowSelectWeapon();
            WeaponAllValueSet(nowSelectWeapon2, frame + 0x30, 0);
            if (WeaponMenuCheckEnableSetElem(nowSelectWeapon2, frame + 0x30, wepMenu().row))
                ComMenuSePlay(2);
            else
                ComMenuSePlay(1);
        }
        if (n)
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
            int n4 = wepMenu().boardScroll + 2;
            wepMenu().boardCursor = n4 * 5;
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
        int n4 = wepMenu().boardScroll + 2;
        wepMenu().boardCursor = n4 * 5;
    }

    // WeaponStatusBreakEnable(WEAPON_HAVE *): a leaf (no calls).
    DC_FUNCTION(0x20ce30, "WeaponStatusBreakEnable__FP11WEAPON_HAVE", int, WeaponStatusBreakEnable, (Pointer<WeaponHave> a0))
    {
        if (!a0)
            return 0;
        if (a0->level >= 5)
            return 1;
        return 0;
    }

    // WeaponStatusBuildUp(WEAPON_HAVE *, int &): it calls EnableBuildUpModel.
    DC_FUNCTION(0x20ce70, "WeaponStatusBuildUp__FP11WEAPON_HAVERi", int, WeaponStatusBuildUp, (int a0, int a1))
    {
        Frame<0x40> frame;
        Pointer<WeaponStatusBuildUpFrame> weaponStatusBuildUpFrame(frame + 0x0);
        if (!a0)
            return 0;
        EnableBuildUpModel(frame + 0x20, a0);
        int i;
        for (i = 0; turn(weaponStatusBuildUpFrame->buildUps[i * 2] != -1 && i < 5); i++)
        {
        }
        for (int i2 = 0; turn(i2 < i); i2++)
        {
            if (weaponStatusBuildUpFrame->buildUps[i2 * 2 + 1] == 1)
                ++*Pointer<uint32_t>(a1);
        }
        return i;
    }

    // GetMenuWeaponModelData(int): a leaf (no calls).
    DC_FUNCTION(0x20d3b0, "GetMenuWeaponModelData__Fi", int, GetMenuWeaponModelData, (int a0))
    {
        return (MenuWeaponModelData + a0).address;
    }

    // InitMenuWeaponModelData(): it calls memset.
    DC_FUNCTION(0x20d3d0, "InitMenuWeaponModelData__Fv", void, InitMenuWeaponModelData, ())
    {
        memset(MenuWeaponModelData.address, 0, 168);
    }

    // GetMenuWeaponModelInfo(int): a leaf (no calls).
    DC_FUNCTION(0x20d400, "GetMenuWeaponModelInfo__Fi", int, GetMenuWeaponModelInfo, (int a0))
    {
        return (MenuWeaponModelInfo + a0).address;
    }

    // InitMenuWeaponModelReference(): it calls GetMenuWeaponModelInfo.
    DC_FUNCTION(0x20d420, "InitMenuWeaponModelReference__Fv", void, InitMenuWeaponModelReference, ())
    {
        for (int i = 0; turn(i < 12); i++)
        {
            Pointer<MenuWeaponModelRef> menuWeaponModelInfo(GetMenuWeaponModelInfo(i));
            menuWeaponModelInfo->model = -1;
            menuWeaponModelInfo->kind = -1;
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
        return MenuWeaponModelInfo[a0].model;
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
            if (a0->elementValues[n] < a0->elementValues[i])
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
        uint64_t options8To11 = weaponOptionGoodBad().options8To11;
        Float options12To13 = asFloat(weaponOptionGoodBad().options12To13);
        *Pointer<Quad>(frame + 0) = *Pointer<Quad>(0x293c60);
        *Pointer<uint64_t>(frame + 0 + 16) = options8To11;
        *Pointer<uint32_t>(frame + 0 + 24) = options12To13.bits;
        return int16_t(*Pointer<uint16_t>(a0 * 2 + (frame + 0)));
    }

    // DefaultWeaponOptionSet(int): it calls GetWeaponData.
    DC_FUNCTION(0x20f7b0, "DefaultWeaponOptionSet__Fi", int, DefaultWeaponOptionSet, (int a0))
    {
        Pointer<WeaponData> weaponData(GetWeaponData(a0));
        if (!weaponData)
            return 1;
        return weaponData->statusFlags;
    }

    // LocalWeaponDataChange(char *, int, int, int): it calls printf, rand.
    DC_FUNCTION(0x20fbe0, "LocalWeaponDataChange__FPciii", void, LocalWeaponDataChange, (int a0, int a1, int a2, int a3))
    {
        int i = a0;
        if (!i)
        {
            printf(int(0x29e1f0 /* "target is NULL\n" */), a1, a2, a3);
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
            return commonItemInfo->message;
        return 0;
    }

    // DrawWepAttach(int, int, WEAPON_HAVE *, int, int): it calls GetWeaponHoleNum, RetCTex, fptosi, DrawMenu2DSprite,
    // GetAttachVolumeForMsg, DrawAttachNumberOrWeapon.
    DC_FUNCTION(0x22a880, "DrawWepAttach__FiiP11WEAPON_HAVEii", void, DrawWepAttach, (int a0, int a1, Pointer<WeaponHave> a2, int a3, int a4))
    {
        Frame<0xd0> frame;
        Pointer<IntRect> intRect(frame + 0xa0);
        Pointer<IntRect> intRect2(frame + 0xb0);
        int fptosi2 = a0;
        int weaponHoleNum = GetWeaponHoleNum(a2->weaponId);
        if (weaponHoleNum <= 0)
            return;
        for (int i = 0; turn(i < weaponHoleNum); i++)
        {
            int itemId = a2->attach[i].itemId;
            if (itemId >= 81)
            {
                int retCTex = RetCTex(int16_t(itemId), frame + 0xc8, frame + 0xcc);
                int n = *Pointer<uint32_t>(frame + 0xcc);
                intRect->x = *Pointer<uint32_t>(frame + 0xc8);
                intRect->y = n;
                intRect->w = 32;
                intRect->h = 32;
                intRect2->x = fptosi2;
                intRect2->y = a1;
                intRect2->w = fptosi(32.0f);
                intRect2->h = fptosi(32.0f);
                DrawMenu2DSprite(retCTex, intRect2, intRect, a4);
                int attachVolumeForMsg = GetAttachVolumeForMsg(AddressOf(a2, attach[i]));
                if (itemId == 90)
                    attachVolumeForMsg = a2->attach[i].weaponId;
                DrawAttachNumberOrWeapon(fptosi2, a1, 0, 640, itemId, attachVolumeForMsg, a4, 0);
            }
            fptosi2 = fptosi(Float(fptosi2) + 42.0f);
        }
    }

    // GetWeaponHoleNum(int): it calls GetCommonItemInfo, GetWeaponData.
    DC_FUNCTION(0x231f10, "GetWeaponHoleNum__Fi", int, GetWeaponHoleNum, (int a0))
    {
        Pointer<ItemInfo> commonItemInfo(GetCommonItemInfo(a0));
        if (!commonItemInfo)
            return 0;
        if (commonItemInfo->kind != 2)
            return 0;
        int weaponData = GetWeaponData(a0);
        if (!weaponData)
            return 0;
        int i = 0;
        for (int i2 = 0; turn(i2 < 6); i2++)
        {
            if (int8_t(*Pointer<uint8_t>(i2 + weaponData + 11)) > 0)
                i++;
        }
        return i;
    }

    // GetNowWeaponAttachNum(WEAPON_HAVE *): it calls GetWeaponData.
    DC_FUNCTION(0x231fd0, "GetNowWeaponAttachNum__FP11WEAPON_HAVE", int, GetNowWeaponAttachNum, (Pointer<WeaponHave> a0))
    {
        int i = 0;
        if (!a0)
            return 0;
        int weaponData = GetWeaponData(a0->weaponId);
        if (weaponData)
        {
            for (int i2 = 0; turn(i2 < 6); i2++)
            {
                if (int8_t(*Pointer<uint8_t>(i2 + weaponData + 11)) > 0 && a0->attach[i2].itemId >= 81)
                    i++;
            }
        }
        return i;
    }
}
