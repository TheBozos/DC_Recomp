// The dungeon's quick character change (StartQuickChange, CharaChangeLoop, CharaChangeKey, CharaChangeDraw): its
// window, cursor and state left guest RAM for the native world (world.h: cc...).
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
        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
    }

    // void StartQuickChange(int *place, int, int): the quick character change opened: its textures and menu data
    // loaded, its place, the dungeon status, its window's rate (60.0f).
    DC_FUNCTION(0x228680, "StartQuickChange__FP1iPii", void, StartQuickChange, (int a0, int a1, int a2, int a3))
    {
        Frame<0x80> frame;
        World &w = world();
        int n = frame + 0x60;
        uint64_t dword10 = quickChangeTexInit().dword10;
        *Pointer<Quad>(n) = *Pointer<Quad>(0x294230);
        *Pointer<uint64_t>(n + 16) = dword10;
        Member(TextureFileEntry, slot, frame + 0x64) = a1;
        CTextureManager_DeleteTextureBlock(0x1c75870, a1);
        CTextureManager_CleanUpTextureList(0x1c75870);
        CTextureManager_LoadTextureBlockEX(0x1c75870, -1, frame + 0x60);
        w.ccBuffer = a0;
        w.ccBuffer = MenuCalcBufAlignment(a0);
        StartReadBG();
        LoadFileBGMenuData(0x29ef88, w.ccBuffer);
        w.ccStep = 0;
        ReadBG();
        w.ccPlaceX = *Pointer<uint32_t>(a2);
        w.ccPlaceY = *Pointer<uint32_t>(a2 + 4);
        w.ccStatus = w.dunStatus;
        Pointer<CDngStatusData> ccStatus(w.ccStatus);
        if (!ccStatus)
            return;
        changeMenu().cursor = ccStatus->chara;
        CMenuItemStep_CheckItemVolume(0x1dabc10);
        changeMenu().stepFrames = 0;
        w.stayTexture = CTextureManager_GetTexture2(0x1c75870, 0x29ef98, -1);
        commonMenuMes3().x = 200;
        commonMenuMes3().y = 190;
        w.ccRate = Float(60.0f).bits;
        changeMenu().itemFlag = a3;
        changeMenu().cursorRow = 0;
        changeMenu().variant = 0;
        Pointer<CDngStatusData> ccStatus2(w.ccStatus);
        int limitZone = ccStatus2->limitZone;
        if (limitZone < 6 && limitZone >= 0)
            changeMenu().variant = 1;
        else if (int8_t(ccStatus2->chara) == 5 && int16_t(btActStatus().floorAttrA) == 10)
            changeMenu().variant = 2;
        if (changeMenu().itemFlag)
        {
            changeMenu().step = 2;
            changeMenu().markX = Float(int(commonMenuMes3().x - 28)).bits;
            int cursorRow = int8_t(changeMenu().cursorRow);
            changeMenu().markY = Float(int(commonMenuMes3().y - 4 + cursorRow * 24)).bits;
        }
        else
        {
            changeMenu().step = 0;
            int variant = int8_t(changeMenu().variant);
            if (variant == 1)
            {
                changeMenu().cursorRow = 1;
                changeMenu().markX = Float(int(commonMenuMes3().x - 28)).bits;
                int cursorRow2 = int8_t(changeMenu().cursorRow);
                changeMenu().markY = Float(int(commonMenuMes3().y - 4 + cursorRow2 * 24)).bits;
            }
            else if (variant == 2)
            {
                printf(int(0x29efb0));
                changeMenu().cursorRow = 1;
                changeMenu().markX = Float(int(commonMenuMes3().x - 28)).bits;
                int cursorRow3 = int8_t(changeMenu().cursorRow);
                changeMenu().markY = Float(int(commonMenuMes3().y - 4 + cursorRow3 * 24)).bits;
            }
        }
        changeMenu().charCount = Pointer<CDngStatusData>(w.ccStatus)->partySize;
        changeMenu().half48 = 0;
        Float f = asFloat(*Pointer<uint32_t>(0x2a1d50)) / Float(int8_t(changeMenu().charCount));
        int i = 0;
        for (;;)
        {
            if (i >= int8_t(changeMenu().charCount))
            {
                CGamePad_SetAutoRepeat(0x1cbc540, 61440, 30, 5);
                CGamePad_MenuModeOn(0x1cbc540, 120);
                w.ccCursor = a1;
                return;
            }
            loopTurned();
            int n2 = (i << 1) + 0x1da8d68;
            Element(ChangeMenu, ringSlot, uint32_t(n2)) = i - int8_t(changeMenu().cursor);
            int ringSlot = int16_t(Element(ChangeMenu, ringSlot, uint32_t(n2)));
            if (ringSlot < 0)
                Element(ChangeMenu, ringSlot, uint32_t(n2)) = ringSlot + int8_t(changeMenu().charCount);
            Float f2 = asFloat(*Pointer<uint32_t>(0x2a18a0)) + f * Float(int16_t(Element(ChangeMenu, ringSlot, uint32_t(n2))));
            uint64_t cos2 = cos(fptodp(f2));
            Float dptofp2 = dptofp(dpmul(fptodp(asFloat(w.ccRate)), cos2));
            int n3 = i << 3;
            Pointer<IconPlace>(n3 + 0x1da8d38)->x = dptofp2.bits;
            uint64_t sin2 = sin(fptodp(f2));
            Member(IconPlace, y, uint32_t(n3 + 0x1da8d3c)) = dptofp(dpmul(fptodp(asFloat(w.ccRate)), sin2)).bits;
            i++;
        }
    }

    // int CharaChangeLoop(): the quick change's frame: its keys and draw; the character chosen or 0.
    DC_FUNCTION(0x228bb0, "CharaChangeLoop__Fv", int, CharaChangeLoop, ())
    {
        Frame<0x70> frame;
        World &w = world();
        if (!ReadBGSync() && !w.ccStep)
        {
            int i = 0x294250;
            int i2 = frame + 0x20;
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
            Member(TextureFileEntry, slot, frame + 0x24) = ccCursor;
            Member(TextureFileEntry, slot, frame + 0x30) = ccCursor;
            Pointer<ReadBGRequest> readBGFile(GetReadBGFile(0));
            if (!readBGFile)
                return 1;
            Pointer<TextureFileEntry>(frame + 0x2c)->name = GetPackFile2(readBGFile->data, 0x29efc8, 0);
            CTextureManager_DeleteTextureBlock(0x1c75870, w.ccCursor);
            CTextureManager_CleanUpTextureList(0x1c75870);
            CTextureManager_LoadTextureBlockEX(0x1c75870, -1, frame + 0x20);
            w.ccTexture = CTextureManager_GetTexture2(0x1c75870, 0x29efd8, -1);
            w.ccBuffer = readBGFile->data + ((int(readBGFile->size) >> 4) << 4) + 64;
            w.ccBuffer = MenuCalcBufAlignment(w.ccBuffer);
            w.ccStep = 1;
            InitMenuMesSet(0, GetPackFile2(readBGFile->data, 0x29efe8, 0));
            commonMenuMes3().anchorMode = -1;
            ClsMes_Preset(0x1da3b10, 1);
            int n = 1;
            int variant = int8_t(changeMenu().variant);
            if (variant == 1)
                n = 4;
            if (variant == 2)
                n = 5;
            ClsMes_MakeMesWin(0x1da3b10, n);
            ClsMes_Preset(0x1da0b90, 1);
            ClsMes_MakeMesWin(0x1da0b90, 3);
        }
        int charaChangeKey = 0;
        if (w.ccStep)
            charaChangeKey = CharaChangeKey();
        CharaChangeDraw();
        CMenuItemStep_LoopStep(0x1dabc10, 60);
        if (charaChangeKey)
        {
            MenuTextureReload(w.ccCursor);
            DngActiveWeaponTextureCopy();
            w.ccStep = 0;
            CMenuItemStep_CheckItemVolume(0x1dabc10);
            CGamePad_MenuModeOff(0x1cbc540);
            CGamePad_AutoRepeatOff(0x1cbc540);
            CTextureManager_DeleteTextureBlock(0x1c75870, w.ccCursor);
            CTextureManager_CleanUpTextureList(0x1c75870);
            int n2 = frame + 0x50;
            uint64_t dword10 = charaChangeTexInit().dword10;
            *Pointer<Quad>(n2) = *Pointer<Quad>(2704000);
            *Pointer<uint64_t>(n2 + 16) = dword10;
            Member(TextureFileEntry, slot, frame + 0x54) = w.ccCursor;
            CTextureManager_LoadTextureBlockEX(0x1c75870, -1, n2);
        }
        return charaChangeKey;
    }

    // int CharaChangeKey(): the quick change's keys: the cursor (ccCursor) moved, the character chosen.
    DC_FUNCTION(0x228e90, "CharaChangeKey__Fv", int, CharaChangeKey, ())
    {
        World &w = world();
        int n = 0;
        ReadBG();
        int step = int8_t(changeMenu().step);
        if (uint32_t(step) < 8)
        {
            jumpTable();
            switch (step)
            {
            case 0:
            {
                if (CGamePad_Down(0x1cbc540, 64))
                {
                    int cursor = int8_t(changeMenu().cursor);
                    if (int8_t(changeMenu().charCount) - 1 < cursor)
                    {
                        ComMenuSePlay(2);
                        changeMenu().step = 3;
                        return 0;
                    }
                    int variant = int8_t(changeMenu().variant);
                    if (variant == 1)
                    {
                        ComMenuSePlay(2);
                        ClsMes_MakeMesWin(0x1da3b10, 4);
                        changeMenu().step = 3;
                        return 0;
                    }
                    if (variant == 2)
                    {
                        ClsMes_MakeMesWin(0x1da3b10, 5);
                        changeMenu().step = 3;
                        ComMenuSePlay(2);
                        return 0;
                    }
                    Pointer<CDngStatusData> ccStatus(w.ccStatus);
                    if (int16_t(ccStatus->hp[cursor]) <= 0 || ccStatus->statusErrors[cursor] & 2)
                    {
                        ComMenuSePlay(2);
                        return 0;
                    }
                    if (cursor != int8_t(ccStatus->chara))
                    {
                        ComMenuSePlay(1);
                        Pointer<CDngStatusData>(w.ccStatus)->chara = changeMenu().cursor;
                        if (int16_t(changeMenu().itemFlag) == 1)
                            CDngStatusData_LostItem(w.ccStatus, 174);
                        changeMenu().stepFrames = 0;
                        changeMenu().step = 5;
                        changeMenu().itemFlag = 0;
                        return 0;
                    }
                    ComMenuSePlay(1);
                }
                else if (CGamePad_Down(0x1cbc540, 32))
                {
                    Pointer<CDngStatusData> ccStatus2(w.ccStatus);
                    if (int16_t(ccStatus2->hp[int8_t(ccStatus2->chara)]) >= 0 && !changeMenu().itemFlag)
                        n = 1;
                    else
                    {
                        changeMenu().step = 2;
                        changeMenu().cursorRow = 0;
                        changeMenu().markX = Float(int(commonMenuMes3().x - 30)).bits;
                        int cursorRow = int8_t(changeMenu().cursorRow);
                        changeMenu().markY = Float(int(commonMenuMes3().y + 16 + cursorRow * 24)).bits;
                    }
                    ComMenuSePlay(2);
                }
                int cursor2 = int8_t(changeMenu().cursor);
                if (CGamePad_Down(0x1cbc540, 12288))
                {
                    changeMenu().turnDir = Float(1.0f).bits;
                    changeMenu().cursor--;
                    if (int8_t(changeMenu().cursor) < 0)
                        changeMenu().cursor = int8_t(changeMenu().charCount) - 1;
                }
                if (CGamePad_Down(0x1cbc540, 49152))
                {
                    changeMenu().turnDir = Float(-1.0f).bits;
                    changeMenu().cursor++;
                    if (int8_t(changeMenu().charCount) - 1 < int8_t(changeMenu().cursor))
                        changeMenu().cursor = 0;
                }
                if (cursor2 != int8_t(changeMenu().cursor))
                {
                    changeMenu().step = 1;
                    BreakReadBG();
                    CharaChangeInitToGL(w.ccBuffer, int8_t(changeMenu().cursor));
                    ComMenuSePlay(0);
                }
                break;
            }
            case 1:
            {
                Float f = asFloat(changeMenu().stepTimer) + 1.0f;
                changeMenu().stepTimer = f.bits;
                if (f >= 21.0f)
                {
                    if (asFloat(changeMenu().turnDir) <= 0.0f)
                    {
                        for (int i = 0; turn(i < int8_t(changeMenu().charCount)); i++)
                        {
                            int n2 = (i << 1) + 0x1da8d68;
                            Element(ChangeMenu, ringSlot, uint32_t(n2))--;
                            if (int16_t(Element(ChangeMenu, ringSlot, uint32_t(n2))) == -1)
                                Element(ChangeMenu, ringSlot, uint32_t(n2)) = int8_t(changeMenu().charCount) - 1;
                        }
                    }
                    else
                    {
                        for (int i2 = 0; turn(i2 < 6); i2++)
                        {
                            int n3 = (i2 << 1) + 0x1da8d68;
                            Element(ChangeMenu, ringSlot, uint32_t(n3))++;
                            if (int16_t(Element(ChangeMenu, ringSlot, uint32_t(n3))) == int8_t(changeMenu().charCount))
                                Element(ChangeMenu, ringSlot, uint32_t(n3)) = 0;
                        }
                    }
                    changeMenu().step = 0;
                    changeMenu().stepTimer = 0;
                    changeMenu().turnDir = 0;
                }
                break;
            }
            case 2:
            {
                int n4 = 1;
                int variant2 = int8_t(changeMenu().variant);
                if (variant2 == 1 || variant2 == 2)
                    n4 = 2;
                if (commonMenuMes3().mesId != n4)
                    ClsMes_MakeMesWin(0x1da3b10, n4);
                if (CGamePad_Down(0x1cbc540, 20480))
                {
                    if (int8_t(changeMenu().cursorRow) > 0)
                        changeMenu().cursorRow = 0;
                    else
                        changeMenu().cursorRow = 1;
                    ComMenuSePlay(0);
                }
                if (CGamePad_Down(0x1cbc540, 64))
                {
                    int nowItemNum = GetNowItemNum(174, w.ccStatus + 17248);
                    if (changeMenu().cursorRow)
                    {
                        n = 2;
                        ComMenuSePlay(1);
                    }
                    else
                    {
                        int variant3 = int8_t(changeMenu().variant);
                        if (variant3 == 1)
                        {
                            ComMenuSePlay(2);
                            changeMenu().step = 3;
                            return 0;
                        }
                        if (variant3 == 2)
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
                else if (CGamePad_Down(0x1cbc540, 32))
                    ComMenuSePlay(2);
                break;
            }
            case 3:
            case 4:
            {
                int n5 = 1;
                int variant4 = int8_t(changeMenu().variant);
                if (variant4 == 1)
                    n5 = 4;
                if (variant4 == 2)
                    n5 = 5;
                if (commonMenuMes3().mesId != n5)
                    ClsMes_MakeMesWin(0x1da3b10, n5);
                if (CGamePad_Down(0x1cbc540, 96))
                {
                    if (changeMenu().itemFlag)
                    {
                        changeMenu().step = 2;
                        int n6 = 1;
                        if (changeMenu().variant)
                            n6 = 2;
                        ClsMes_MakeMesWin(0x1da3b10, n6);
                    }
                    else
                        changeMenu().step = 0;
                    ComMenuSePlay(2);
                }
                break;
            }
            case 5:
                changeMenu().stepFrames++;
                if (!ReadBGSync() && int(changeMenu().stepFrames) >= 17)
                {
                    BtMenuLoadChara();
                    StartReadBG();
                    CharaChangeInitToGL2(0);
                    changeMenu().step = 6;
                }
                break;
            case 6:
                changeMenu().stepFrames++;
                if (!ReadBGSync() && int(changeMenu().stepFrames) >= 17)
                {
                    BtMenuLoad2(0);
                    LockOffTargte();
                    InitReadBG();
                    return 1;
                }
                break;
            default:
                changeMenu().stepFrames += 7;
                if (int(changeMenu().stepFrames) >= 251)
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
        World &w = world();
        setbilinear(0);
        FrameImageDraw(100, 128);
        if (w.ccStep)
        {
            MenuTextureReload(w.ccCursor);
            CTextureManager_GetTexture2(0x1c75870, 0x29ef98, -1);
            Float ccRate = asFloat(w.ccRate);
            fptosi(Float(w.ccPlaceX) - 2.0f * ccRate);
            fptosi(Float(w.ccPlaceY) - asFloat(*Pointer<uint32_t>(0x2a1af4)) * ccRate);
            int n = 128;
            int step = int8_t(changeMenu().step);
            if (step == 5 || step == 6)
            {
                n = 128 - (changeMenu().stepFrames << 2);
                if (n < 0)
                    n = 0;
            }
            Float f = asFloat(*Pointer<uint32_t>(0x2a1e18)) / Float(int8_t(changeMenu().charCount));
            if (step != 1)
            {
                if (step == 5 || step == 6)
                {
                    w.ccRate = (asFloat(w.ccRate) + Float(int(changeMenu().stepFrames))).bits;
                    Float f2 = f / 20.0f;
                    if (asFloat(changeMenu().turnDir) < 0.0f)
                        f2 = -f2;
                    for (int i = 0; turn(i < int8_t(changeMenu().charCount)); i++)
                    {
                        Float f3 = asFloat(*Pointer<uint32_t>(0x2a18a0)) + (f * Float(int16_t(Element(ChangeMenu, ringSlot, uint32_t((i << 1) + 0x1da8d68)))) + f2 * Float(int(changeMenu().stepFrames)));
                        uint64_t cos2 = cos(fptodp(f3));
                        Float dptofp2 = dptofp(dpmul(fptodp(asFloat(w.ccRate)), cos2));
                        int n2 = i << 3;
                        Pointer<IconPlace>(n2 + 0x1da8d38)->x = dptofp2.bits;
                        uint64_t sin2 = sin(fptodp(f3));
                        Member(IconPlace, y, uint32_t(n2 + 0x1da8d3c)) = dptofp(dpmul(fptodp(asFloat(w.ccRate)), sin2)).bits;
                    }
                }
            }
            else
            {
                Float f4 = f / 20.0f;
                if (asFloat(changeMenu().turnDir) < 0.0f)
                    f4 = -f4;
                for (int i2 = 0; turn(i2 < int8_t(changeMenu().charCount)); i2++)
                {
                    Float f5 = asFloat(*Pointer<uint32_t>(0x2a18a0)) + (f * Float(int16_t(Element(ChangeMenu, ringSlot, uint32_t((i2 << 1) + 0x1da8d68)))) + f4 * asFloat(changeMenu().stepTimer));
                    uint64_t cos3 = cos(fptodp(f5));
                    Float dptofp3 = dptofp(dpmul(fptodp(asFloat(w.ccRate)), cos3));
                    int n3 = i2 << 3;
                    Pointer<IconPlace>(n3 + 0x1da8d38)->x = dptofp3.bits;
                    uint64_t sin3 = sin(fptodp(f5));
                    Member(IconPlace, y, uint32_t(n3 + 0x1da8d3c)) = dptofp(dpmul(fptodp(asFloat(w.ccRate)), sin3)).bits;
                }
            }
            int ccTexture = w.ccTexture;
            for (int i3 = 0; turn(i3 < int8_t(changeMenu().charCount)); i3++)
            {
                int n4 = i3 << 3;
                Float f6 = Float(w.ccPlaceX) + asFloat(Pointer<IconPlace>(n4 + 0x1da8d38)->x);
                Float f7 = Float(w.ccPlaceY) + asFloat(Member(IconPlace, y, uint32_t(n4 + 0x1da8d3c)));
                int n5 = 128;
                int n6 = i3 * 48;
                int n7 = 0;
                if (i3 >= 3)
                {
                    int n8 = i3 - 3;
                    n6 = n8 * 48;
                    n7 = 48;
                }
                Pointer<CDngStatusData> ccStatus(w.ccStatus);
                if (ccStatus && int16_t(ccStatus->hp[i3]) <= 0)
                    n5 = 64;
                Pointer<IntRect>(frame + 0xb0)->x = n6;
                Member(IntRect, y, frame + 0xb4) = n7;
                Member(IntRect, w, frame + 0xb8) = Float(Float::raw(0x30)).bits;
                Member(IntRect, h, frame + 0xbc) = Float(Float::raw(0x30)).bits;
                Pointer<IntRect>(frame + 0xa0)->x = fptosi(f6);
                Member(IntRect, y, frame + 0xa4) = fptosi(f7);
                Member(IntRect, w, frame + 0xa8) = Float(Float::raw(0x30)).bits;
                Member(IntRect, h, frame + 0xac) = Float(Float::raw(0x30)).bits;
                int n9 = n5 & 255;
                DrawMenu2DSprite2(ccTexture, frame + 0xa0, frame + 0xb0, n9, n9, n9, n);
            }
            int step2 = int8_t(changeMenu().step);
            if (step2 != 6 && step2 != 5 && step2 != 3 && step2 != 4)
                DrawMenuWaku(Float(w.ccPlaceX) - asFloat(w.ccRate) - 11.0f, Float(w.ccPlaceY - 12), 52, 52, 0, w.stayTexture, 128);
            int step3 = int8_t(changeMenu().step);
            int fptosi2;
            int fptosi3;
            if (step3 != 2 && step3 != 3 && step3 != 4)
            {
                commonMenuMes3().anchorMode = -1;
                fptosi2 = fptosi(Float(w.ccPlaceX) - asFloat(w.ccRate) - 32.0f);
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
                ClsMes_Step(0x1da3b10);
                ClsMes_DrawMesWin(0x1da3b10);
                int cursorRow = int8_t(changeMenu().cursorRow);
                Float markX = asFloat(changeMenu().markX);
                changeMenu().markX = (markX + (Float(int(commonMenuMes3().x - 30)) - markX) / 4.0f).bits;
                Float markY = asFloat(changeMenu().markY);
                changeMenu().markY = (markY + (Float(int(commonMenuMes3().y + 16 + cursorRow * 24)) - markY) / 4.0f).bits;
                fptosi2 = fptosi(asFloat(changeMenu().markX));
                fptosi3 = fptosi(asFloat(changeMenu().markY));
            }
            w.cursorVibeCnt++;
            if (int(w.cursorVibeCnt) >= 0x107ac1)
                w.cursorVibeCnt = 0;
            if (changeMenu().itemFlag)
            {
                MenuTextureReload(w.ccCursor);
                Pointer<IntRect>(frame + 0xd0)->x = Float(Float::raw(0xa6)).bits;
                Member(IntRect, y, frame + 0xd4) = 0;
                Member(IntRect, w, frame + 0xd8) = Float(Float::raw(0x1a)).bits;
                Member(IntRect, h, frame + 0xdc) = Float(Float::raw(0x1c)).bits;
                Pointer<IntRect>(frame + 0xc0)->x = Float(Float::raw(0x5c)).bits;
                Member(IntRect, y, frame + 0xc4) = Float(Float::raw(0x124)).bits;
                Member(IntRect, w, frame + 0xc8) = Float(Float::raw(0x1a)).bits;
                Member(IntRect, h, frame + 0xcc) = Float(Float::raw(0x1b)).bits;
                DrawMenu2DSprite(w.ccTexture, frame + 0xc0, frame + 0xd0, n);
                Pointer<IntRect>(frame + 0xf0)->x = Float(Float::raw(0xc0)).bits;
                Member(IntRect, y, frame + 0xf4) = 0;
                Member(IntRect, w, frame + 0xf8) = Float(Float::raw(0x20)).bits;
                Member(IntRect, h, frame + 0xfc) = Float(Float::raw(0x1c)).bits;
                Pointer<IntRect>(frame + 0xe0)->x = Float(Float::raw(0x76)).bits;
                Member(IntRect, y, frame + 0xe4) = Float(Float::raw(0x124)).bits;
                Member(IntRect, w, frame + 0xe8) = Float(Float::raw(0x30)).bits;
                Member(IntRect, h, frame + 0xec) = Float(Float::raw(0x1b)).bits;
                DrawMenu2DSprite(w.ccTexture, frame + 0xe0, frame + 0xf0, n);
                Pointer<IntRect>(frame + 0x110)->x = Float(Float::raw(0xe0)).bits;
                Member(IntRect, y, frame + 0x114) = 0;
                Member(IntRect, w, frame + 0x118) = Float(Float::raw(0x1a)).bits;
                Member(IntRect, h, frame + 0x11c) = Float(Float::raw(0x1c)).bits;
                Pointer<IntRect>(frame + 0x100)->x = Float(Float::raw(0xa6)).bits;
                Member(IntRect, y, frame + 0x104) = Float(Float::raw(0x124)).bits;
                Member(IntRect, w, frame + 0x108) = Float(Float::raw(0x1a)).bits;
                Member(IntRect, h, frame + 0x10c) = Float(Float::raw(0x1b)).bits;
                DrawMenu2DSprite(w.ccTexture, frame + 0x100, frame + 0x110, n);
                int money = Pointer<CDngStatusData>(w.ccStatus)->money;
                int n10 = frame + 0x80;
                *Pointer<Quad>(n10) = *Pointer<Quad>(0x2942a0);
                DrawMenuNumber(money, 183, 300, w.ccTexture, n10, 0, n);
                MenuHelpWinDraw(100, 320, asFloat(*Pointer<uint32_t>(0x2a1e1c)), asFloat(*Pointer<uint32_t>(0x2a1e20)), n);
                Pointer<IntRect>(frame + 0x130)->x = 0;
                Member(IntRect, y, frame + 0x134) = Float(Float::raw(0x60)).bits;
                Member(IntRect, w, frame + 0x138) = Float(Float::raw(0x20)).bits;
                Member(IntRect, h, frame + 0x13c) = Float(Float::raw(0x20)).bits;
                Pointer<IntRect>(frame + 0x120)->x = Float(Float::raw(0x76)).bits;
                Member(IntRect, y, frame + 0x124) = Float(Float::raw(0x150)).bits;
                Member(IntRect, w, frame + 0x128) = Float(Float::raw(0x20)).bits;
                Member(IntRect, h, frame + 0x12c) = Float(Float::raw(0x20)).bits;
                DrawMenu2DSprite(w.ccTexture, frame + 0x120, frame + 0x130, n);
                Pointer<IntRect>(frame + 0x150)->x = Float(Float::raw(0x20)).bits;
                Member(IntRect, y, frame + 0x154) = Float(Float::raw(0x60)).bits;
                Member(IntRect, w, frame + 0x158) = Float(Float::raw(0x10)).bits;
                Member(IntRect, h, frame + 0x15c) = Float(Float::raw(0x10)).bits;
                Pointer<IntRect>(frame + 0x140)->x = Float(Float::raw(0x104)).bits;
                Member(IntRect, y, frame + 0x144) = Float(Float::raw(0x158)).bits;
                Member(IntRect, w, frame + 0x148) = Float(Float::raw(0x10)).bits;
                Member(IntRect, h, frame + 0x14c) = Float(Float::raw(0x10)).bits;
                DrawMenu2DSprite(w.ccTexture, frame + 0x140, frame + 0x150, n);
                MenuTextureReload(commonMenuMes1().fontTexture);
                commonMenuMes1().lines[0].x = 160;
                commonMenuMes1().lines[0].y = 330;
                commonMenuMes1().lines[1].x = 170;
                commonMenuMes1().lines[1].y = 350;
                ClsMes_Step(0x1da0b90);
                ClsMes_DrawMesWin(0x1da0b90);
                *Pointer<Quad>(frame + 0x90) = *Pointer<Quad>(0x2942b0);
                int nowItemNum = GetNowItemNum(174, w.ccStatus + 17248);
                int numberKeta = GetNumberKeta(nowItemNum);
                int n11 = (int(Member(ScreenRect, width, frame + 0x98)) >> 1) * numberKeta + 290;
                Pointer<StackArgs>(frame + 0)->arg9 = uint64_t(n);
                DrawMenuNumber2(nowItemNum, n11, 344, frame + 0x90, w.stayTexture, 0, 0, 448, *Pointer<uint32_t>(frame + 0));
            }
            int step4 = int8_t(changeMenu().step);
            if (step4 != 6 && step4 != 5 && step4 != 3 && step4 != 4)
                DrawMenuObjectVibe(fptosi2, fptosi3, 1, 64);
            setbilinear(1);
        }
    }
}
