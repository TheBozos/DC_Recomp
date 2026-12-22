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
    DC_FUNCTION(0x228680, "StartQuickChange__FP1iPii", void, StartQuickChange, (int a0, int a1, int a2, int a3))
    {
        Frame<0x80> frame;
        Pointer<TextureFileEntry> textureFileEntry(frame + 0x60);
        World &w = world();
        uint64_t dword10 = quickChangeTexInit().dword10;
        *Pointer<Quad>(textureFileEntry.address) = *Pointer<Quad>(0x294230);
        *Pointer<uint64_t>(textureFileEntry.address + 16) = dword10;
        textureFileEntry->slot = a1;
        CTextureManager_DeleteTextureBlock(TexManager, a1);
        CTextureManager_CleanUpTextureList(TexManager);
        CTextureManager_LoadTextureBlockEX(TexManager, -1, textureFileEntry);
        w.ccBuffer = a0;
        w.ccBuffer = MenuCalcBufAlignment(a0);
        StartReadBG();
        LoadFileBGMenuData(0x29ef88 /* "quickchr.pac" */, w.ccBuffer);
        w.ccStep = 0;
        ReadBG();
        w.ccPlaceX = *Pointer<uint32_t>(a2);
        w.ccPlaceY = *Pointer<uint32_t>(a2 + 4);
        w.ccStatus = w.dunStatus;
        Pointer<CDngStatusData> ccStatus = w.ccStatus;
        if (!ccStatus)
            return;
        changeMenu().cursor = uint8_t(ccStatus->chara);
        CMenuItemStep_CheckItemVolume(ItemVolumeStep);
        changeMenu().stepFrames = 0;
        w.stayTexture = CTextureManager_GetTexture2(TexManager, 0x29ef98 /* "stayframe" */, -1);
        commonMenuMes3().x = 200;
        commonMenuMes3().y = 190;
        w.ccRate = 60.0f;
        changeMenu().itemFlag = a3;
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
                printf(int(0x29efb0 /* " not change area \n" */));
                changeMenu().cursorRow = 1;
                changeMenu().markX = Float(commonMenuMes3().x - 28);
                int cursorRow = changeMenu().cursorRow;
                changeMenu().markY = Float(commonMenuMes3().y - 4 + cursorRow * 24);
            }
        }
        changeMenu().charCount = uint8_t(w.ccStatus->partySize);
        changeMenu().half48 = 0;
        Float f2 = 6.2831855f / Float(changeMenu().charCount);
        int i = 0;
        for (;;)
        {
            if (i >= changeMenu().charCount)
            {
                CGamePad_SetAutoRepeat(GamePad, 61440, 30, 5);
                CGamePad_MenuModeOn(GamePad, 120);
                w.ccCursor = a1;
                return;
            }
            loopTurned();
            g_ChangeMenu->ringSlot[i] = i - changeMenu().cursor;
            int ringSlot = g_ChangeMenu->ringSlot[i];
            if (ringSlot < 0)
                g_ChangeMenu->ringSlot[i] = ringSlot + changeMenu().charCount;
            Float f3 = 3.1415927f + f2 * Float(g_ChangeMenu->ringSlot[i]);
            uint64_t cos2 = cos(fptodp(f3));
            g_ChangeMenu->ringPos[i].x = dptofp(dpmul(fptodp(w.ccRate), cos2));
            uint64_t sin2 = sin(fptodp(f3));
            g_ChangeMenu->ringPos[i].y = dptofp(dpmul(fptodp(w.ccRate), sin2));
            i++;
        }
    }

    // int CharaChangeLoop(): the quick change's frame: its keys and draw; the character chosen or 0.
    DC_FUNCTION(0x228bb0, "CharaChangeLoop__Fv", int, CharaChangeLoop, ())
    {
        Frame<0x70> frame;
        Pointer<TextureFileEntry> textureFileEntry(frame + 0x20);
        Pointer<TextureFileEntry> textureFileEntry2(frame + 0x2c);
        Pointer<TextureFileEntry> textureFileEntry3(frame + 0x50);
        World &w = world();
        if (!ReadBGSync() && !w.ccStep)
        {
            int i = 0x294250;
            int i2 = textureFileEntry.address;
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
            int ccCursor = w.ccCursor;
            textureFileEntry->slot = ccCursor;
            textureFileEntry2->slot = ccCursor;
            Pointer<ReadBGRequest> readBGFile(GetReadBGFile(0));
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
            *Pointer<Quad>(textureFileEntry3.address) = *Pointer<Quad>(2704000);
            *Pointer<uint64_t>(textureFileEntry3.address + 16) = dword10;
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
        int step2 = changeMenu().step;
        if (uint32_t(step2) < 8)
        {
            jumpTable();
            switch (step2)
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
                Float f2 = changeMenu().stepTimer + 1.0f;
                changeMenu().stepTimer = f2;
                if (f2 >= 21.0f)
                {
                    if (changeMenu().turnDir <= 0.0f)
                    {
                        for (int i = 0; turn(i < changeMenu().charCount); i++)
                        {
                            g_ChangeMenu->ringSlot[i]--;
                            if (g_ChangeMenu->ringSlot[i] == -1)
                                g_ChangeMenu->ringSlot[i] = changeMenu().charCount - 1;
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
                int n2 = 1;
                int variant = changeMenu().variant;
                if (variant == 1 || variant == 2)
                    n2 = 2;
                if (commonMenuMes3().mesId != n2)
                    ClsMes_MakeMesWin(CommonMenuMes3, n2);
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
                int n2 = 1;
                int variant = changeMenu().variant;
                if (variant == 1)
                    n2 = 4;
                if (variant == 2)
                    n2 = 5;
                if (commonMenuMes3().mesId != n2)
                    ClsMes_MakeMesWin(CommonMenuMes3, n2);
                if (CGamePad_Down(GamePad, 96))
                {
                    if (changeMenu().itemFlag)
                    {
                        changeMenu().step = 2;
                        int n3 = 1;
                        if (changeMenu().variant)
                            n3 = 2;
                        ClsMes_MakeMesWin(CommonMenuMes3, n3);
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
        Pointer<ScreenRect> screenRect(frame + 0x90);
        Pointer<IntRect> intRect(frame + 0xa0);
        Pointer<IntRect> intRect2(frame + 0xb0);
        Pointer<IntRect> intRect3(frame + 0xc0);
        Pointer<IntRect> intRect4(frame + 0xd0);
        Pointer<IntRect> intRect5(frame + 0xe0);
        Pointer<IntRect> intRect6(frame + 0xf0);
        Pointer<IntRect> intRect7(frame + 0x100);
        Pointer<IntRect> intRect8(frame + 0x110);
        Pointer<IntRect> intRect9(frame + 0x120);
        Pointer<IntRect> intRect10(frame + 0x130);
        Pointer<IntRect> intRect11(frame + 0x140);
        Pointer<IntRect> intRect12(frame + 0x150);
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
            int n = 128;
            int step2 = changeMenu().step;
            if (step2 == 5 || step2 == 6)
            {
                n = 128 - (changeMenu().stepFrames << 2);
                if (n < 0)
                    n = 0;
            }
            Float f2 = 6.2831855f / Float(changeMenu().charCount);
            if (step2 != 1)
            {
                if (step2 == 5 || step2 == 6)
                {
                    w.ccRate += Float(changeMenu().stepFrames);
                    Float f3 = f2 / 20.0f;
                    if (changeMenu().turnDir < 0.0f)
                        f3 = -f3;
                    for (int i = 0; turn(i < changeMenu().charCount); i++)
                    {
                        Float f4 = 3.1415927f + (f2 * Float(g_ChangeMenu->ringSlot[i]) + f3 * Float(changeMenu().stepFrames));
                        uint64_t cos2 = cos(fptodp(f4));
                        g_ChangeMenu->ringPos[i].x = dptofp(dpmul(fptodp(w.ccRate), cos2));
                        uint64_t sin2 = sin(fptodp(f4));
                        g_ChangeMenu->ringPos[i].y = dptofp(dpmul(fptodp(w.ccRate), sin2));
                    }
                }
            }
            else
            {
                Float f3 = f2 / 20.0f;
                if (changeMenu().turnDir < 0.0f)
                    f3 = -f3;
                for (int i = 0; turn(i < changeMenu().charCount); i++)
                {
                    Float f4 = 3.1415927f + (f2 * Float(g_ChangeMenu->ringSlot[i]) + f3 * changeMenu().stepTimer);
                    uint64_t cos2 = cos(fptodp(f4));
                    g_ChangeMenu->ringPos[i].x = dptofp(dpmul(fptodp(w.ccRate), cos2));
                    uint64_t sin2 = sin(fptodp(f4));
                    g_ChangeMenu->ringPos[i].y = dptofp(dpmul(fptodp(w.ccRate), sin2));
                }
            }
            int ccTexture = w.ccTexture;
            for (int i = 0; turn(i < changeMenu().charCount); i++)
            {
                Float f3 = Float(w.ccPlaceX) + g_ChangeMenu->ringPos[i].x;
                Float f4 = Float(w.ccPlaceY) + g_ChangeMenu->ringPos[i].y;
                int n2 = 128;
                int n3 = i * 48;
                int n4 = 0;
                if (i >= 3)
                {
                    int n5 = i - 3;
                    n3 = n5 * 48;
                    n4 = 48;
                }
                Pointer<CDngStatusData> ccStatus = w.ccStatus;
                if (ccStatus && ccStatus->hp[i] <= 0)
                    n2 = 64;
                intRect2->x = n3;
                intRect2->y = n4;
                intRect2->w = 48;
                intRect2->h = 48;
                intRect->x = fptosi(f3);
                intRect->y = fptosi(f4);
                intRect->w = 48;
                intRect->h = 48;
                int n5 = n2 & 255;
                DrawMenu2DSprite2(ccTexture, intRect, intRect2, n5, n5, n5, n);
            }
            int step3 = changeMenu().step;
            if (step3 != 6 && step3 != 5 && step3 != 3 && step3 != 4)
                DrawMenuWaku(Float(w.ccPlaceX) - w.ccRate - 11.0f, Float(w.ccPlaceY - 12), 52, 52, 0, w.stayTexture, 128);
            int step4 = changeMenu().step;
            int fptosi2;
            int fptosi3;
            if (step4 != 2 && step4 != 3 && step4 != 4)
            {
                commonMenuMes3().anchorMode = -1;
                fptosi2 = fptosi(Float(w.ccPlaceX) - w.ccRate - 32.0f);
                fptosi3 = w.ccPlaceY + 6;
                if (fptosi2 < -40 || fptosi2 >= 641 || fptosi3 < -40 || fptosi3 >= 451)
                {
                    fptosi2 = 650;
                    fptosi3 = 450;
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
                fptosi2 = fptosi(changeMenu().markX);
                fptosi3 = fptosi(changeMenu().markY);
            }
            w.cursorVibeCnt++;
            if (w.cursorVibeCnt >= 0x107ac1)
                w.cursorVibeCnt = 0;
            if (changeMenu().itemFlag)
            {
                MenuTextureReload(w.ccCursor);
                intRect4->x = 166;
                intRect4->y = 0;
                intRect4->w = 26;
                intRect4->h = 28;
                intRect3->x = 92;
                intRect3->y = 292;
                intRect3->w = 26;
                intRect3->h = 27;
                DrawMenu2DSprite(w.ccTexture, intRect3, intRect4, n);
                intRect6->x = 192;
                intRect6->y = 0;
                intRect6->w = 32;
                intRect6->h = 28;
                intRect5->x = 118;
                intRect5->y = 292;
                intRect5->w = 48;
                intRect5->h = 27;
                DrawMenu2DSprite(w.ccTexture, intRect5, intRect6, n);
                intRect8->x = 224;
                intRect8->y = 0;
                intRect8->w = 26;
                intRect8->h = 28;
                intRect7->x = 166;
                intRect7->y = 292;
                intRect7->w = 26;
                intRect7->h = 27;
                DrawMenu2DSprite(w.ccTexture, intRect7, intRect8, n);
                int money = w.ccStatus->money;
                *Pointer<Quad>(frame + 0x80) = *Pointer<Quad>(0x2942a0 /* "p" */);
                DrawMenuNumber(money, 183, 300, w.ccTexture, frame + 0x80, 0, n);
                MenuHelpWinDraw(100, 320, 10.6f, 0.9f, n);
                intRect10->x = 0;
                intRect10->y = 96;
                intRect10->w = 32;
                intRect10->h = 32;
                intRect9->x = 118;
                intRect9->y = 336;
                intRect9->w = 32;
                intRect9->h = 32;
                DrawMenu2DSprite(w.ccTexture, intRect9, intRect10, n);
                intRect12->x = 32;
                intRect12->y = 96;
                intRect12->w = 16;
                intRect12->h = 16;
                intRect11->x = 260;
                intRect11->y = 344;
                intRect11->w = 16;
                intRect11->h = 16;
                DrawMenu2DSprite(w.ccTexture, intRect11, intRect12, n);
                MenuTextureReload(commonMenuMes1().fontTexture);
                commonMenuMes1().lines[0].x = 160;
                commonMenuMes1().lines[0].y = 330;
                commonMenuMes1().lines[1].x = 170;
                commonMenuMes1().lines[1].y = 350;
                ClsMes_Step(CommonMenuMes1);
                ClsMes_DrawMesWin(CommonMenuMes1);
                *Pointer<Quad>(screenRect.address) = *Pointer<Quad>(0x2942b0);
                int nowItemNum = GetNowItemNum(174, AddressOf(w.ccStatus, packSize));
                int numberKeta = GetNumberKeta(nowItemNum);
                DrawMenuNumber2(nowItemNum, (int(screenRect->width) >> 1) * numberKeta + 290, 344, screenRect, w.stayTexture, 0, 0, 448, n);
            }
            int step5 = changeMenu().step;
            if (step5 != 6 && step5 != 5 && step5 != 3 && step5 != 4)
                DrawMenuObjectVibe(fptosi2, fptosi3, 1, 64);
            setbilinear(1);
        }
    }
}
