// The dungeon's quick character change (StartQuickChange, CharaChangeLoop, CharaChangeKey, CharaChangeDraw): its
// window, cursor and state left guest RAM for the native world (world.h: cc...).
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

    // void StartQuickChange(int *place, int, int): the quick character change opened: its textures and menu data
    // loaded, its place, the dungeon status, its window's rate (60.0f).
    DC_FUNCTION(0x228680, "StartQuickChange__FP1iPii", void, StartQuickChange, (int ccBuffer, int ccCursor, Pointer<int> place, int itemFlag))
    {
        Frame<0x80> frame;
        Pointer<TextureFileEntry> textureFileEntry(frame + 0x60);
        Pointer<uint64_t> lodBias(frame + 0x70);
        World &w = world();
        uint64_t dword = quickChangeTexInit().dword10;
        copyBytes(textureFileEntry, 0x294230, 16);
        *lodBias = dword;
        textureFileEntry->slot = ccCursor;
        CTextureManager_DeleteTextureBlock(TexManager, ccCursor);
        CTextureManager_CleanUpTextureList(TexManager);
        CTextureManager_LoadTextureBlockEX(TexManager, -1, textureFileEntry);
        w.ccBuffer = ccBuffer;
        w.ccBuffer = MenuCalcBufAlignment(ccBuffer);
        StartReadBG();
        LoadFileBGMenuData("quickchr.pac", w.ccBuffer);
        w.ccStep = 0;
        ReadBG();
        w.ccPlaceX = *place;
        w.ccPlaceY = place[1];
        w.ccStatus = w.dunStatus;
        if (!w.ccStatus)
            return;
        changeMenu().cursor = uint8_t(w.ccStatus->chara);
        CMenuItemStep_CheckItemVolume(ItemVolumeStep);
        changeMenu().stepFrames = 0;
        w.stayTexture = CTextureManager_GetTexture2(TexManager, "stayframe", -1).address;
        commonMenuMes3().x = 200;
        commonMenuMes3().y = 190;
        w.ccRate = 60.0f;
        changeMenu().itemFlag = itemFlag;
        changeMenu().cursorRow = 0;
        changeMenu().variant = 0;
        int limitZone = w.ccStatus->limitZone;
        if (limitZone < 6 && limitZone >= 0)
            changeMenu().variant = 1;
        else if (w.ccStatus->chara == 5 && btActStatus().floorAttrA == 10)
            changeMenu().variant = 2;
        if (changeMenu().itemFlag)
        {
            changeMenu().step = 2;
            changeMenu().markX = Float(commonMenuMes3().x - 28);
            changeMenu().markY = Float(commonMenuMes3().y - 4 + changeMenu().cursorRow * 24);
        }
        else
        {
            changeMenu().step = 0;
            int variant = changeMenu().variant;
            if (variant == 1)
            {
                changeMenu().cursorRow = 1;
                changeMenu().markX = Float(commonMenuMes3().x - 28);
                changeMenu().markY = Float(commonMenuMes3().y - 4 + changeMenu().cursorRow * 24);
            }
            else if (variant == 2)
            {
                printf(" not change area \n");
                changeMenu().cursorRow = 1;
                changeMenu().markX = Float(commonMenuMes3().x - 28);
                changeMenu().markY = Float(commonMenuMes3().y - 4 + changeMenu().cursorRow * 24);
            }
        }
        changeMenu().charCount = uint8_t(w.ccStatus->partySize);
        changeMenu().half48 = 0;
        Float charCount = 6.2831855f / Float(changeMenu().charCount);
        for (int charCount2 = 0; turn(charCount2 < changeMenu().charCount); charCount2++)
        {
            g_ChangeMenu->ringSlot[charCount2] = charCount2 - changeMenu().cursor;
            if (g_ChangeMenu->ringSlot[charCount2] < 0)
                g_ChangeMenu->ringSlot[charCount2] = g_ChangeMenu->ringSlot[charCount2] + changeMenu().charCount;
            Float ringSlot = 3.1415927f + charCount * Float(g_ChangeMenu->ringSlot[charCount2]);
            g_ChangeMenu->ringPos[charCount2].x = Float(w.ccRate * cos(ringSlot));
            g_ChangeMenu->ringPos[charCount2].y = Float(w.ccRate * sin(ringSlot));
        }
        CGamePad_SetAutoRepeat(GamePad, 61440, 30, 5);
        CGamePad_MenuModeOn(GamePad, 120);
        w.ccCursor = ccCursor;
    }

    // int CharaChangeLoop(): the quick change's frame: its keys and draw; the character chosen or 0.
    DC_FUNCTION(0x228bb0, "CharaChangeLoop__Fv", int, CharaChangeLoop, ())
    {
        Frame<0x70> frame;
        Pointer<TextureFileEntry> textureFileEntry(frame + 0x20);
        Pointer<TextureFileEntry> textureFileEntry2(frame + 0x2c);
        Pointer<TextureFileEntry> textureFileEntry3(frame + 0x50);
        Pointer<uint64_t> lodBias(frame + 0x60);
        World &w = world();
        if (!ReadBGSync() && !w.ccStep)
        {
            copyBlock(textureFileEntry, 0x294250, 36, 16);
            int ccCursor = w.ccCursor;
            textureFileEntry->slot = ccCursor;
            textureFileEntry2->slot = ccCursor;
            Pointer<ReadBGRequest> readBGFile = GetReadBGFile(0);
            if (!readBGFile)
                return 1;
            textureFileEntry2->name = GetPackFile2(readBGFile->data, "quickchr.img", 0);
            CTextureManager_DeleteTextureBlock(TexManager, w.ccCursor);
            CTextureManager_CleanUpTextureList(TexManager);
            CTextureManager_LoadTextureBlockEX(TexManager, -1, textureFileEntry);
            w.ccTexture = CTextureManager_GetTexture2(TexManager, "quickchara", -1);
            w.ccBuffer = readBGFile->data + ((readBGFile->size >> 4) << 4) + 64;
            w.ccBuffer = MenuCalcBufAlignment(w.ccBuffer);
            w.ccStep = 1;
            InitMenuMesSet(0, GetPackFile2(readBGFile->data, "qchr.mes", 0));
            commonMenuMes3().anchorMode = -1;
            ClsMes_Preset(CommonMenuMes3, 1);
            int mesId = 1;
            int variant = changeMenu().variant;
            if (variant == 1)
                mesId = 4;
            if (variant == 2)
                mesId = 5;
            ClsMes_MakeMesWin(CommonMenuMes3, mesId);
            ClsMes_Preset(CommonMenuMes1, 1);
            ClsMes_MakeMesWin(CommonMenuMes1, 3);
        }
        int charaChangeKey = 0;
        if (w.ccStep)
            charaChangeKey = CharaChangeKey();
        CharaChangeDraw();
        CMenuItemStep_LoopStep(ItemVolumeStep, 60);
        if (charaChangeKey)
        {
            MenuTextureReload(w.ccCursor);
            DngActiveWeaponTextureCopy();
            w.ccStep = 0;
            CMenuItemStep_CheckItemVolume(ItemVolumeStep);
            CGamePad_MenuModeOff(GamePad);
            CGamePad_AutoRepeatOff(GamePad);
            CTextureManager_DeleteTextureBlock(TexManager, w.ccCursor);
            CTextureManager_CleanUpTextureList(TexManager);
            uint64_t dword = charaChangeTexInit().dword10;
            copyBytes(textureFileEntry3, 2704000, 16);
            *lodBias = dword;
            textureFileEntry3->slot = w.ccCursor;
            CTextureManager_LoadTextureBlockEX(TexManager, -1, textureFileEntry3);
        }
        return charaChangeKey;
    }

    // int CharaChangeKey(): the quick change's keys: the cursor (ccCursor) moved, the character chosen.
    DC_FUNCTION(0x228e90, "CharaChangeKey__Fv", int, CharaChangeKey, ())
    {
        World &w = world();
        int result = 0;
        ReadBG();
        int step = changeMenu().step;
        if (uint32_t(step) < 8)
        {
            jumpTable();
            switch (step)
            {
            case 0:
            {
                if (CGamePad_Down(GamePad, 64))
                {
                    if (changeMenu().charCount - 1 < changeMenu().cursor)
                    {
                        ComMenuSePlay(2);
                        changeMenu().step = 3;
                        return 0;
                    }
                    int variant = changeMenu().variant;
                    if (variant == 1)
                    {
                        ComMenuSePlay(2);
                        ClsMes_MakeMesWin(CommonMenuMes3, 4);
                        changeMenu().step = 3;
                        return 0;
                    }
                    if (variant == 2)
                    {
                        ClsMes_MakeMesWin(CommonMenuMes3, 5);
                        changeMenu().step = 3;
                        ComMenuSePlay(2);
                        return 0;
                    }
                    Pointer<CDngStatusData> ccStatus = w.ccStatus;
                    if (ccStatus->hp[changeMenu().cursor] <= 0 || ccStatus->statusErrors[changeMenu().cursor] & 2)
                    {
                        ComMenuSePlay(2);
                        return 0;
                    }
                    if (changeMenu().cursor != ccStatus->chara)
                    {
                        ComMenuSePlay(1);
                        w.ccStatus->chara = uint8_t(changeMenu().cursor);
                        if (changeMenu().itemFlag == 1)
                            CDngStatusData_LostItem(w.ccStatus, 174);
                        changeMenu().stepFrames = 0;
                        changeMenu().step = 5;
                        changeMenu().itemFlag = 0;
                        return 0;
                    }
                    ComMenuSePlay(1);
                }
                else if (CGamePad_Down(GamePad, 32))
                {
                    if (w.ccStatus->hp[w.ccStatus->chara] >= 0 && !changeMenu().itemFlag)
                        result = 1;
                    else
                    {
                        changeMenu().step = 2;
                        changeMenu().cursorRow = 0;
                        changeMenu().markX = Float(commonMenuMes3().x - 30);
                        changeMenu().markY = Float(commonMenuMes3().y + 16 + changeMenu().cursorRow * 24);
                    }
                    ComMenuSePlay(2);
                }
                int cursor = changeMenu().cursor;
                if (CGamePad_Down(GamePad, 12288))
                {
                    changeMenu().turnDir = 1.0f;
                    changeMenu().cursor--;
                    if (changeMenu().cursor < 0)
                        changeMenu().cursor = changeMenu().charCount - 1;
                }
                if (CGamePad_Down(GamePad, 49152))
                {
                    changeMenu().turnDir = -1.0f;
                    changeMenu().cursor++;
                    if (changeMenu().charCount - 1 < changeMenu().cursor)
                        changeMenu().cursor = 0;
                }
                if (cursor != changeMenu().cursor)
                {
                    changeMenu().step = 1;
                    BreakReadBG();
                    CharaChangeInitToGL(w.ccBuffer, changeMenu().cursor);
                    ComMenuSePlay(0);
                }
                break;
            }
            case 1:
            {
                Float stepTimer = changeMenu().stepTimer + 1.0f;
                changeMenu().stepTimer = stepTimer;
                if (stepTimer >= 21.0f)
                {
                    if (changeMenu().turnDir <= 0.0f)
                    {
                        for (int charCount = 0; turn(charCount < changeMenu().charCount); charCount++)
                        {
                            g_ChangeMenu->ringSlot[charCount]--;
                            if (g_ChangeMenu->ringSlot[charCount] == -1)
                                g_ChangeMenu->ringSlot[charCount] = changeMenu().charCount - 1;
                        }
                    }
                    else
                    {
                        for (int i = 0; turn(i < 6); i++)
                        {
                            g_ChangeMenu->ringSlot[i]++;
                            if (g_ChangeMenu->ringSlot[i] == changeMenu().charCount)
                                g_ChangeMenu->ringSlot[i] = 0;
                        }
                    }
                    changeMenu().step = 0;
                    changeMenu().stepTimer = 0.0f;
                    changeMenu().turnDir = 0.0f;
                }
                break;
            }
            case 2:
            {
                int mesId = 1;
                int variant = changeMenu().variant;
                if (variant == 1 || variant == 2)
                    mesId = 2;
                if (commonMenuMes3().mesId != mesId)
                    ClsMes_MakeMesWin(CommonMenuMes3, mesId);
                if (CGamePad_Down(GamePad, 20480))
                {
                    if (changeMenu().cursorRow > 0)
                        changeMenu().cursorRow = 0;
                    else
                        changeMenu().cursorRow = 1;
                    ComMenuSePlay(0);
                }
                if (CGamePad_Down(GamePad, 64))
                {
                    int nowItemNum = GetNowItemNum(174, AddressOf(w.ccStatus, packSize));
                    if (changeMenu().cursorRow)
                    {
                        result = 2;
                        ComMenuSePlay(1);
                    }
                    else
                    {
                        variant = changeMenu().variant;
                        if (variant == 1)
                        {
                            ComMenuSePlay(2);
                            changeMenu().step = 3;
                            return 0;
                        }
                        if (variant == 2)
                        {
                            ComMenuSePlay(2);
                            changeMenu().step = 3;
                            return 0;
                        }
                        if (nowItemNum > 0)
                        {
                            changeMenu().step = 0;
                            ComMenuSePlay(1);
                        }
                        else
                            ComMenuSePlay(2);
                    }
                }
                else if (CGamePad_Down(GamePad, 32))
                    ComMenuSePlay(2);
                break;
            }
            case 3:
            case 4:
            {
                int mesId = 1;
                int variant = changeMenu().variant;
                if (variant == 1)
                    mesId = 4;
                if (variant == 2)
                    mesId = 5;
                if (commonMenuMes3().mesId != mesId)
                    ClsMes_MakeMesWin(CommonMenuMes3, mesId);
                if (CGamePad_Down(GamePad, 96))
                {
                    if (changeMenu().itemFlag)
                    {
                        changeMenu().step = 2;
                        int mesId2 = 1;
                        if (changeMenu().variant)
                            mesId2 = 2;
                        ClsMes_MakeMesWin(CommonMenuMes3, mesId2);
                    }
                    else
                        changeMenu().step = 0;
                    ComMenuSePlay(2);
                }
                break;
            }
            case 5:
                changeMenu().stepFrames++;
                if (!ReadBGSync() && changeMenu().stepFrames >= 17)
                {
                    BtMenuLoadChara();
                    StartReadBG();
                    CharaChangeInitToGL2(0);
                    changeMenu().step = 6;
                }
                break;
            case 6:
                changeMenu().stepFrames++;
                if (!ReadBGSync() && changeMenu().stepFrames >= 17)
                {
                    BtMenuLoad2(0);
                    LockOffTargte();
                    InitReadBG();
                    return 1;
                }
                break;
            default:
                changeMenu().stepFrames += 7;
                if (changeMenu().stepFrames >= 251)
                    result = 2;
                break;
            }
        }
        return result;
    }

    // void CharaChangeDraw(): the quick change's window, the characters' faces and status, the cursor.
    DC_FUNCTION(0x229740, "CharaChangeDraw__Fv", void, CharaChangeDraw, ())
    {
        Frame<0x160> frame;
        Pointer<ScreenRect> screenRect(frame + 0x80);
        Pointer<ScreenRect> screenRect2(frame + 0x90);
        Pointer<IntRect> dest(frame + 0xa0);
        Pointer<IntRect> source(frame + 0xb0);
        World &w = world();
        setbilinear(0);
        FrameImageDraw(100, 128);
        if (w.ccStep)
        {
            MenuTextureReload(w.ccCursor);
            CTextureManager_GetTexture2(TexManager, "stayframe", -1);
            Float ccRate = w.ccRate;
            fptosi(Float(w.ccPlaceX) - 2.0f * ccRate);
            fptosi(Float(w.ccPlaceY) - 1.4f * ccRate);
            int alpha = 128;
            int step = changeMenu().step;
            if (step == 5 || step == 6)
            {
                alpha = 128 - (changeMenu().stepFrames << 2);
                if (alpha < 0)
                    alpha = 0;
            }
            Float charCount = 6.2831855f / Float(changeMenu().charCount);
            if (step != 1)
            {
                if (step == 5 || step == 6)
                {
                    w.ccRate += Float(changeMenu().stepFrames);
                    Float turnSpeed = charCount / 20.0f;
                    if (changeMenu().turnDir < 0.0f)
                        turnSpeed = -turnSpeed;
                    for (int charCount2 = 0; turn(charCount2 < changeMenu().charCount); charCount2++)
                    {
                        Float ringAngle = 3.1415927f + (charCount * Float(g_ChangeMenu->ringSlot[charCount2]) + turnSpeed * Float(changeMenu().stepFrames));
                        g_ChangeMenu->ringPos[charCount2].x = Float(w.ccRate * cos(ringAngle));
                        g_ChangeMenu->ringPos[charCount2].y = Float(w.ccRate * sin(ringAngle));
                    }
                }
            }
            else
            {
                Float turnSpeed = charCount / 20.0f;
                if (changeMenu().turnDir < 0.0f)
                    turnSpeed = -turnSpeed;
                for (int charCount2 = 0; turn(charCount2 < changeMenu().charCount); charCount2++)
                {
                    Float ringAngle = 3.1415927f + (charCount * Float(g_ChangeMenu->ringSlot[charCount2]) + turnSpeed * changeMenu().stepTimer);
                    g_ChangeMenu->ringPos[charCount2].x = Float(w.ccRate * cos(ringAngle));
                    g_ChangeMenu->ringPos[charCount2].y = Float(w.ccRate * sin(ringAngle));
                }
            }
            Pointer<CTexture> ccTexture = w.ccTexture;
            for (int charCount2 = 0; turn(charCount2 < changeMenu().charCount); charCount2++)
            {
                Float x = Float(w.ccPlaceX) + g_ChangeMenu->ringPos[charCount2].x;
                Float y = Float(w.ccPlaceY) + g_ChangeMenu->ringPos[charCount2].y;
                int shade = 128;
                int x2 = charCount2 * 48;
                int y2 = 0;
                if (charCount2 >= 3)
                {
                    x2 = (charCount2 - 3) * 48;
                    y2 = 48;
                }
                if (w.ccStatus && w.ccStatus->hp[charCount2] <= 0)
                    shade = 64;
                *source = {x2, y2, 48, 48};
                *dest = {fptosi(x), fptosi(y), 48, 48};
                shade &= 255;
                DrawMenu2DSprite2(ccTexture, dest, source, shade, shade, shade, alpha);
            }
            step = changeMenu().step;
            if (step != 6 && step != 5 && step != 3 && step != 4)
                DrawMenuWaku(Float(w.ccPlaceX) - w.ccRate - 11.0f, Float(w.ccPlaceY - 12), 52, 52, 0, w.stayTexture, 128);
            step = changeMenu().step;
            int x;
            int y;
            if (step != 2 && step != 3 && step != 4)
            {
                commonMenuMes3().anchorMode = -1;
                x = fptosi(Float(w.ccPlaceX) - w.ccRate - 32.0f);
                y = w.ccPlaceY + 6;
                if (x < -40 || x >= 641 || y < -40 || y >= 451)
                {
                    x = 650;
                    y = 450;
                }
            }
            else
            {
                AllFadeForMenu(64);
                commonMenuMes3().fitToText = 1;
                commonMenuMes3().anchorMode = 5;
                MenuTextureReload(commonMenuMes3().fontTexture);
                ClsMes_Step(CommonMenuMes3);
                ClsMes_DrawMesWin(CommonMenuMes3);
                int cursorRow = changeMenu().cursorRow;
                Float markX = changeMenu().markX;
                changeMenu().markX = markX + (Float(commonMenuMes3().x - 30) - markX) / 4.0f;
                Float markY = changeMenu().markY;
                changeMenu().markY = markY + (Float(commonMenuMes3().y + 16 + cursorRow * 24) - markY) / 4.0f;
                x = fptosi(changeMenu().markX);
                y = fptosi(changeMenu().markY);
            }
            w.cursorVibeCnt++;
            if (w.cursorVibeCnt >= 0x107ac1)
                w.cursorVibeCnt = 0;
            if (changeMenu().itemFlag)
            {
                MenuTextureReload(w.ccCursor);
                DrawMenu2DSprite(w.ccTexture, Rect(92, 292, 26, 27), Rect(166, 0, 26, 28), alpha);
                DrawMenu2DSprite(w.ccTexture, Rect(118, 292, 48, 27), Rect(192, 0, 32, 28), alpha);
                DrawMenu2DSprite(w.ccTexture, Rect(166, 292, 26, 27), Rect(224, 0, 26, 28), alpha);
                int money = w.ccStatus->money;
                copyBytes(screenRect, "p", 16);
                DrawMenuNumber(money, 183, 300, w.ccTexture, screenRect, 0, alpha);
                MenuHelpWinDraw(100, 320, 10.6f, 0.9f, alpha);
                DrawMenu2DSprite(w.ccTexture, Rect(118, 336, 32, 32), Rect(0, 96, 32, 32), alpha);
                DrawMenu2DSprite(w.ccTexture, Rect(260, 344, 16, 16), Rect(32, 96, 16, 16), alpha);
                MenuTextureReload(commonMenuMes1().fontTexture);
                commonMenuMes1().lines[0].x = 160;
                commonMenuMes1().lines[0].y = 330;
                commonMenuMes1().lines[1].x = 170;
                commonMenuMes1().lines[1].y = 350;
                ClsMes_Step(CommonMenuMes1);
                ClsMes_DrawMesWin(CommonMenuMes1);
                *screenRect2 = {0, 158, 12, 18};
                int nowItemNum = GetNowItemNum(174, AddressOf(w.ccStatus, packSize));
                int numberKeta = GetNumberKeta(nowItemNum);
                DrawMenuNumber2(nowItemNum, (int(screenRect2->width) >> 1) * numberKeta + 290, 344, screenRect2, w.stayTexture, 0, 0, 448, alpha);
            }
            step = changeMenu().step;
            if (step != 6 && step != 5 && step != 3 && step != 4)
                DrawMenuObjectVibe(x, y, 1, 64);
            setbilinear(1);
        }
    }
}
