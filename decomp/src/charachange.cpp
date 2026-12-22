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
    DC_FUNCTION(0x228680, "StartQuickChange__FP1iPii", void, StartQuickChange, (int ccBuffer, int ccCursor, Pointer<int> a2, int itemFlag))
    {
        Frame<0x80> frame;
        Pointer<TextureFileEntry> textureFileEntry(frame + 0x60);
        Pointer<uint64_t> value(frame + 0x70);
        World &w = world();
        uint64_t dword10 = quickChangeTexInit().dword10;
        copyBytes(textureFileEntry, 0x294230, 16);
        *value = dword10;
        textureFileEntry->slot = ccCursor;
        CTextureManager_DeleteTextureBlock(TexManager, ccCursor);
        CTextureManager_CleanUpTextureList(TexManager);
        CTextureManager_LoadTextureBlockEX(TexManager, -1, textureFileEntry);
        w.ccBuffer = ccBuffer;
        w.ccBuffer = MenuCalcBufAlignment(ccBuffer);
        StartReadBG();
        LoadFileBGMenuData(0x29ef88 /* "quickchr.pac" */, w.ccBuffer);
        w.ccStep = 0;
        ReadBG();
        w.ccPlaceX = *a2;
        w.ccPlaceY = a2[1];
        w.ccStatus = w.dunStatus;
        Pointer<CDngStatusData> ccStatus = w.ccStatus;
        if (!ccStatus)
            return;
        changeMenu().cursor = uint8_t(ccStatus->chara);
        CMenuItemStep_CheckItemVolume(ItemVolumeStep);
        changeMenu().stepFrames = 0;
        w.stayTexture = CTextureManager_GetTexture2(TexManager, 0x29ef98 /* "stayframe" */, -1).address;
        commonMenuMes3().x = 200;
        commonMenuMes3().y = 190;
        w.ccRate = 60.0f;
        changeMenu().itemFlag = itemFlag;
        changeMenu().cursorRow = 0;
        changeMenu().variant = 0;
        Pointer<CDngStatusData> ccStatus2 = w.ccStatus;
        int limitZone = ccStatus2->limitZone;
        if (limitZone < 6 && limitZone >= 0)
            changeMenu().variant = 1;
        else if (ccStatus2->chara == 5 && btActStatus().floorAttrA == 10)
            changeMenu().variant = 2;
        if (changeMenu().itemFlag)
        {
            changeMenu().step = 2;
            changeMenu().markX = Float(commonMenuMes3().x - 28);
            int cursorRow = changeMenu().cursorRow;
            changeMenu().markY = Float(commonMenuMes3().y - 4 + cursorRow * 24);
        }
        else
        {
            changeMenu().step = 0;
            int variant = changeMenu().variant;
            if (variant == 1)
            {
                changeMenu().cursorRow = 1;
                changeMenu().markX = Float(commonMenuMes3().x - 28);
                int cursorRow = changeMenu().cursorRow;
                changeMenu().markY = Float(commonMenuMes3().y - 4 + cursorRow * 24);
            }
            else if (variant == 2)
            {
                printf(0x29efb0 /* " not change area \n" */);
                changeMenu().cursorRow = 1;
                changeMenu().markX = Float(commonMenuMes3().x - 28);
                int cursorRow = changeMenu().cursorRow;
                changeMenu().markY = Float(commonMenuMes3().y - 4 + cursorRow * 24);
            }
        }
        changeMenu().charCount = uint8_t(w.ccStatus->partySize);
        changeMenu().half48 = 0;
        Float charCount = 6.2831855f / Float(changeMenu().charCount);
        int charCount2 = 0;
        for (;;)
        {
            if (charCount2 >= changeMenu().charCount)
            {
                CGamePad_SetAutoRepeat(GamePad, 61440, 30, 5);
                CGamePad_MenuModeOn(GamePad, 120);
                w.ccCursor = ccCursor;
                return;
            }
            loopTurned();
            g_ChangeMenu->ringSlot[charCount2] = charCount2 - changeMenu().cursor;
            int ringSlot = g_ChangeMenu->ringSlot[charCount2];
            if (ringSlot < 0)
                g_ChangeMenu->ringSlot[charCount2] = ringSlot + changeMenu().charCount;
            Float ringSlot2 = 3.1415927f + charCount * Float(g_ChangeMenu->ringSlot[charCount2]);
            uint64_t cos2 = cos(fptodp(ringSlot2));
            g_ChangeMenu->ringPos[charCount2].x = dptofp(dpmul(fptodp(w.ccRate), cos2));
            uint64_t sin2 = sin(fptodp(ringSlot2));
            g_ChangeMenu->ringPos[charCount2].y = dptofp(dpmul(fptodp(w.ccRate), sin2));
            charCount2++;
        }
    }

    // int CharaChangeLoop(): the quick change's frame: its keys and draw; the character chosen or 0.
    DC_FUNCTION(0x228bb0, "CharaChangeLoop__Fv", int, CharaChangeLoop, ())
    {
        Frame<0x70> frame;
        Pointer<TextureFileEntry> textureFileEntry(frame + 0x20);
        Pointer<TextureFileEntry> textureFileEntry2(frame + 0x2c);
        Pointer<TextureFileEntry> textureFileEntry3(frame + 0x50);
        Pointer<uint64_t> value(frame + 0x60);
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
            textureFileEntry2->name = GetPackFile2(readBGFile->data, 0x29efc8 /* "quickchr.img" */, 0);
            CTextureManager_DeleteTextureBlock(TexManager, w.ccCursor);
            CTextureManager_CleanUpTextureList(TexManager);
            CTextureManager_LoadTextureBlockEX(TexManager, -1, textureFileEntry);
            w.ccTexture = CTextureManager_GetTexture2(TexManager, 0x29efd8 /* "quickchara" */, -1);
            w.ccBuffer = readBGFile->data + ((readBGFile->size >> 4) << 4) + 64;
            w.ccBuffer = MenuCalcBufAlignment(w.ccBuffer);
            w.ccStep = 1;
            InitMenuMesSet(0, GetPackFile2(readBGFile->data, 0x29efe8 /* "qchr.mes" */, 0));
            commonMenuMes3().anchorMode = -1;
            ClsMes_Preset(CommonMenuMes3, 1);
            int n = 1;
            int variant = changeMenu().variant;
            if (variant == 1)
                n = 4;
            if (variant == 2)
                n = 5;
            ClsMes_MakeMesWin(CommonMenuMes3, n);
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
            uint64_t dword10 = charaChangeTexInit().dword10;
            copyBytes(textureFileEntry3, 2704000, 16);
            *value = dword10;
            textureFileEntry3->slot = w.ccCursor;
            CTextureManager_LoadTextureBlockEX(TexManager, -1, textureFileEntry3);
        }
        return charaChangeKey;
    }

    // int CharaChangeKey(): the quick change's keys: the cursor (ccCursor) moved, the character chosen.
    DC_FUNCTION(0x228e90, "CharaChangeKey__Fv", int, CharaChangeKey, ())
    {
        World &w = world();
        int n = 0;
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
                    int cursor = changeMenu().cursor;
                    if (changeMenu().charCount - 1 < cursor)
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
                    if (ccStatus->hp[cursor] <= 0 || ccStatus->statusErrors[cursor] & 2)
                    {
                        ComMenuSePlay(2);
                        return 0;
                    }
                    if (cursor != ccStatus->chara)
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
                    Pointer<CDngStatusData> ccStatus = w.ccStatus;
                    if (ccStatus->hp[ccStatus->chara] >= 0 && !changeMenu().itemFlag)
                        n = 1;
                    else
                    {
                        changeMenu().step = 2;
                        changeMenu().cursorRow = 0;
                        changeMenu().markX = Float(commonMenuMes3().x - 30);
                        int cursorRow = changeMenu().cursorRow;
                        changeMenu().markY = Float(commonMenuMes3().y + 16 + cursorRow * 24);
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
                        n = 2;
                        ComMenuSePlay(1);
                    }
                    else
                    {
                        int variant2 = changeMenu().variant;
                        if (variant2 == 1)
                        {
                            ComMenuSePlay(2);
                            changeMenu().step = 3;
                            return 0;
                        }
                        if (variant2 == 2)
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
                        int n2 = 1;
                        if (changeMenu().variant)
                            n2 = 2;
                        ClsMes_MakeMesWin(CommonMenuMes3, n2);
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
                    n = 2;
                break;
            }
        }
        return n;
    }

    // void CharaChangeDraw(): the quick change's window, the characters' faces and status, the cursor.
    DC_FUNCTION(0x229740, "CharaChangeDraw__Fv", void, CharaChangeDraw, ())
    {
        Frame<0x160> frame;
        Pointer<ScreenRect> screenRect(frame + 0x80);
        Pointer<ScreenRect> screenRect2(frame + 0x90);
        Pointer<IntRect> intRect(frame + 0xa0);
        Pointer<IntRect> intRect2(frame + 0xb0);
        World &w = world();
        setbilinear(0);
        FrameImageDraw(100, 128);
        if (w.ccStep)
        {
            MenuTextureReload(w.ccCursor);
            CTextureManager_GetTexture2(TexManager, 0x29ef98 /* "stayframe" */, -1);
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
                    Float f = charCount / 20.0f;
                    if (changeMenu().turnDir < 0.0f)
                        f = -f;
                    for (int charCount2 = 0; turn(charCount2 < changeMenu().charCount); charCount2++)
                    {
                        Float f2 = 3.1415927f + (charCount * Float(g_ChangeMenu->ringSlot[charCount2]) + f * Float(changeMenu().stepFrames));
                        uint64_t cos2 = cos(fptodp(f2));
                        g_ChangeMenu->ringPos[charCount2].x = dptofp(dpmul(fptodp(w.ccRate), cos2));
                        uint64_t sin2 = sin(fptodp(f2));
                        g_ChangeMenu->ringPos[charCount2].y = dptofp(dpmul(fptodp(w.ccRate), sin2));
                    }
                }
            }
            else
            {
                Float f = charCount / 20.0f;
                if (changeMenu().turnDir < 0.0f)
                    f = -f;
                for (int charCount2 = 0; turn(charCount2 < changeMenu().charCount); charCount2++)
                {
                    Float f2 = 3.1415927f + (charCount * Float(g_ChangeMenu->ringSlot[charCount2]) + f * changeMenu().stepTimer);
                    uint64_t cos2 = cos(fptodp(f2));
                    g_ChangeMenu->ringPos[charCount2].x = dptofp(dpmul(fptodp(w.ccRate), cos2));
                    uint64_t sin2 = sin(fptodp(f2));
                    g_ChangeMenu->ringPos[charCount2].y = dptofp(dpmul(fptodp(w.ccRate), sin2));
                }
            }
            Pointer<CTexture> ccTexture = w.ccTexture;
            for (int charCount2 = 0; turn(charCount2 < changeMenu().charCount); charCount2++)
            {
                Float x = Float(w.ccPlaceX) + g_ChangeMenu->ringPos[charCount2].x;
                Float y = Float(w.ccPlaceY) + g_ChangeMenu->ringPos[charCount2].y;
                int n = 128;
                int x2 = charCount2 * 48;
                int y2 = 0;
                if (charCount2 >= 3)
                {
                    int n2 = charCount2 - 3;
                    x2 = n2 * 48;
                    y2 = 48;
                }
                Pointer<CDngStatusData> ccStatus = w.ccStatus;
                if (ccStatus && ccStatus->hp[charCount2] <= 0)
                    n = 64;
                *intRect2 = {x2, y2, 48, 48};
                *intRect = {fptosi(x), fptosi(y), 48, 48};
                int n2 = n & 255;
                DrawMenu2DSprite2(ccTexture, intRect, intRect2, n2, n2, n2, alpha);
            }
            int step2 = changeMenu().step;
            if (step2 != 6 && step2 != 5 && step2 != 3 && step2 != 4)
                DrawMenuWaku(Float(w.ccPlaceX) - w.ccRate - 11.0f, Float(w.ccPlaceY - 12), 52, 52, 0, w.stayTexture, 128);
            int step3 = changeMenu().step;
            int x;
            int n;
            if (step3 != 2 && step3 != 3 && step3 != 4)
            {
                commonMenuMes3().anchorMode = -1;
                x = fptosi(Float(w.ccPlaceX) - w.ccRate - 32.0f);
                n = w.ccPlaceY + 6;
                if (x < -40 || x >= 641 || n < -40 || n >= 451)
                {
                    x = 650;
                    n = 450;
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
                n = fptosi(changeMenu().markY);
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
                copyBytes(screenRect, 0x2942a0 /* "p" */, 16);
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
                copyBytes(screenRect2, 0x2942b0, 16);
                int nowItemNum = GetNowItemNum(174, AddressOf(w.ccStatus, packSize));
                int numberKeta = GetNumberKeta(nowItemNum);
                DrawMenuNumber2(nowItemNum, (int(screenRect2->width) >> 1) * numberKeta + 290, 344, screenRect2, w.stayTexture, 0, 0, 448, alpha);
            }
            int step4 = changeMenu().step;
            if (step4 != 6 && step4 != 5 && step4 != 3 && step4 != 4)
                DrawMenuObjectVibe(x, n, 1, 64);
            setbilinear(1);
        }
    }
}
