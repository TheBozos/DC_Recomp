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
            changeMenu().markY = Float(int(commonMenuMes3().y - 4 + (((cursorRow << 1) + cursorRow) << 3))).bits;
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
                changeMenu().markY = Float(int(commonMenuMes3().y - 4 + (((cursorRow2 << 1) + cursorRow2) << 3))).bits;
            }
            else if (variant == 2)
            {
                at_104698(0x29efb0);
                changeMenu().cursorRow = 1;
                changeMenu().markX = Float(int(commonMenuMes3().x - 28)).bits;
                int cursorRow3 = int8_t(changeMenu().cursorRow);
                changeMenu().markY = Float(int(commonMenuMes3().y - 4 + (((cursorRow3 << 1) + cursorRow3) << 3))).bits;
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
                        changeMenu().markY = Float(int(commonMenuMes3().y + 16 + (((cursorRow << 1) + cursorRow) << 3))).bits;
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
    DC_ROUTINE(0x229740, "CharaChangeDraw__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x70}, {20, 0x60}, {19, 0x50}, {18, 0x40},
                                                                    {17, 0x30}, {16, 0x20}};
        switch (call.from)
        {
        case 0x229774: goto L229774;
        case 0x229784: goto L229784;
        case 0x22979c: goto L22979c;
        case 0x2297b8: goto L2297b8;
        case 0x2297dc: goto L2297dc;
        case 0x2297f8: goto L2297f8;
        case 0x22992c: goto L22992c;
        case 0x229938: goto L229938;
        case 0x229948: goto L229948;
        case 0x229958: goto L229958;
        case 0x229964: goto L229964;
        case 0x229984: goto L229984;
        case 0x229990: goto L229990;
        case 0x2299a0: goto L2299a0;
        case 0x2299b0: goto L2299b0;
        case 0x2299bc: goto L2299bc;
        case 0x2298e4: goto L2298e4;
        case 0x229a70: goto L229a70;
        case 0x229a7c: goto L229a7c;
        case 0x229a8c: goto L229a8c;
        case 0x229a9c: goto L229a9c;
        case 0x229aa8: goto L229aa8;
        case 0x229ac8: goto L229ac8;
        case 0x229ad4: goto L229ad4;
        case 0x229ae4: goto L229ae4;
        case 0x229af4: goto L229af4;
        case 0x229b00: goto L229b00;
        case 0x229a2c: goto L229a2c;
        case 0x229be8: goto L229be8;
        case 0x229bf8: goto L229bf8;
        case 0x229c2c: goto L229c2c;
        case 0x229b38: goto L229b38;
        case 0x229ccc: goto L229ccc;
        case 0x229d04: goto L229d04;
        case 0x229d2c: goto L229d2c;
        case 0x229d3c: goto L229d3c;
        case 0x229d4c: goto L229d4c;
        case 0x229de8: goto L229de8;
        case 0x229dfc: goto L229dfc;
        case 0x229e3c: goto L229e3c;
        case 0x229ec4: goto L229ec4;
        case 0x229f14: goto L229f14;
        case 0x229f68: goto L229f68;
        case 0x229fb8: goto L229fb8;
        case 0x229ff0: goto L229ff0;
        case 0x22a00c: goto L22a00c;
        case 0x22a054: goto L22a054;
        case 0x22a0a0: goto L22a0a0;
        case 0x22a0b0: goto L22a0b0;
        case 0x22a0f0: goto L22a0f0;
        case 0x22a100: goto L22a100;
        case 0x22a128: goto L22a128;
        case 0x22a13c: goto L22a13c;
        case 0x22a178: goto L22a178;
        case 0x22a1c8: goto L22a1c8;
        case 0x22a1d4: goto L22a1d4;
        default: break;
        }
        call.open(0x160, saves);
        DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x18) = f[22];
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x14) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp() + 0x10) = f[20];
        r[4] = {};
        if (call.callGuest(8, 0x15bc10, 0x229774)) // setbilinear
            return;
    L229774:
        r[4].ud[0] = 0x64;
        r[5].ud[0] = 0x80;
        if (call.callGuest(8, 0x22d2b0, 0x229784)) // FrameImageDraw
            return;
    L229784:
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(w.ccStep));
        if (r[3].ud[0] != 0)
        {
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(w.ccCursor));
            if (call.callGuest(8, 0x22d0e0, 0x22979c)) // MenuTextureReload
                return;
        L22979c:
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = 0x29ef98;
            r[6].ud[0] = sx(0xffffffff);
            if (call.callGuest(8, 0x1312d0, 0x2297b8)) // CTextureManager::GetTexture
                return;
        L2297b8:
            f[0] = w.ccPlaceX;
            f[1] = bozo::ps2f::fromInt(f[0]);
            r[2].ud[0] = 0x40000000;
            f[20] = w.ccRate;
            f[0] = bozo::fmul(call.ctx, r[2].uw[0], f[20]);
            f[12] = bozo::fsub(call.ctx, f[1], f[0]);
            if (call.callGuest(8, 0x1110b0, 0x2297dc)) // fptosi
                return;
        L2297dc:
            f[0] = w.ccPlaceY;
            f[1] = bozo::ps2f::fromInt(f[0]);
            f[0] = bozo::fmul(call.ctx, gpWord(call, -0x7cfc), f[20]);
            f[12] = bozo::fsub(call.ctx, f[1], f[0]);
            if (call.callGuest(8, 0x1110b0, 0x2297f8)) // fptosi
                return;
        L2297f8:
            r[16].ud[0] = 0x80;
            r[1].ud[0] = 0x1db0000;
            r[6].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(changeMenu(call.ram).step));
            r[2].ud[0] = 5;
            if (r[6].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = 6;
                if (r[6].ud[0] != r[2].ud[0])
                {
                    goto L229844;
                }
            }
            r[3].ud[0] = 0x80;
            r[1].ud[0] = 0x1db0000;
            r[2].ud[0] = sx(changeMenu(call.ram).stepFrames << 2);
            r[16].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
            if (sd(r[16].ud[0]) < 0)
            {
                r[16] = {};
            }
        L229844:
            r[1].ud[0] = 0x1db0000;
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(changeMenu(call.ram).charCount));
            f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
            f[0] = gpWord(call, -0x79d8);
            f[20] = bozo::fdiv(call.ctx, f[0], f[1]);
            r[2].ud[0] = 1;
            if (r[6].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = 5;
                if (r[6].ud[0] != r[2].ud[0])
                {
                    r[2].ud[0] = 6;
                    if (r[6].ud[0] != r[2].ud[0])
                    {
                        goto L229b28;
                    }
                }
                r[1].ud[0] = 0x1db0000;
                w.ccRate = bozo::fadd(call.ctx, w.ccRate, bozo::ps2f::fromInt(changeMenu(call.ram).stepFrames));
                r[2].ud[0] = 0x41a00000;
                f[21] = bozo::fdiv(call.ctx, f[20], r[2].uw[0]);
                r[1].ud[0] = 0x1db0000;
                f[1] = changeMenu(call.ram).turnDir;
                f[0] = 0;
                {
                    const bool c = bozo::ps2f::lt(f[1], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L2298d8;
                }
                f[21] = f[21] ^ 0x80000000;
            L2298d8:
                r[17] = {};
                goto L2299d0;
                for (;;)
                {
                L2298e4:
                    r[3].ud[0] = sx(r[17].uw[0] << 1);
                    r[2].ud[0] = 0x1db0000;
                    r[2].ud[0] = sx(0x1da8d68u + r[3].uw[0]);
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(ChangeMenu, ringSlot, call.ram, r[2].uw[0])));
                    f[0] = bozo::ps2f::fromInt(r[2].uw[0]);
                    call.ctx->facc = bozo::fmul(call.ctx, f[20], f[0]);
                    r[1].ud[0] = 0x1db0000;
                    f[0] = bozo::ps2f::fromInt(changeMenu(call.ram).stepFrames);
                    f[1] = bozo::fmadd(call.ctx, call.ctx->facc, f[21], f[0]);
                    f[0] = gpWord(call, -0x7f50);
                    f[22] = bozo::fadd(call.ctx, f[0], f[1]);
                    f[12] = f[22];
                    if (call.callGuest(8, 0x111240, 0x22992c)) // fptodp
                        return;
                L22992c:
                    r[4] = r[2];
                    if (call.callGuest(8, 0x11cfd0, 0x229938)) // cos
                        return;
                L229938:
                    r[18] = r[2];
                    f[12] = w.ccRate;
                    if (call.callGuest(8, 0x111240, 0x229948)) // fptodp
                        return;
                L229948:
                    r[4] = r[2];
                    r[5] = r[18];
                    if (call.callGuest(8, 0x10fe78, 0x229958)) // dpmul
                        return;
                L229958:
                    r[4] = r[2];
                    if (call.callGuest(8, 0x110648, 0x229964)) // dptofp
                        return;
                L229964:
                    r[18].ud[0] = sx(r[17].uw[0] << 3);
                    r[2].ud[0] = 0x1db0000;
                    r[2].ud[0] = sx(0x1da8d38u + r[18].uw[0]);
                    DC_MEMBER(IconPlace, x, call.ram, r[2].uw[0]) = f[0];
                    f[12] = f[22];
                    if (call.callGuest(8, 0x111240, 0x229984)) // fptodp
                        return;
                L229984:
                    r[4] = r[2];
                    if (call.callGuest(8, 0x11d310, 0x229990)) // sin
                        return;
                L229990:
                    r[19] = r[2];
                    f[12] = w.ccRate;
                    if (call.callGuest(8, 0x111240, 0x2299a0)) // fptodp
                        return;
                L2299a0:
                    r[4] = r[2];
                    r[5] = r[19];
                    if (call.callGuest(8, 0x10fe78, 0x2299b0)) // dpmul
                        return;
                L2299b0:
                    r[4] = r[2];
                    if (call.callGuest(8, 0x110648, 0x2299bc)) // dptofp
                        return;
                L2299bc:
                    r[2].ud[0] = 0x1db0000;
                    r[2].ud[0] = sx(0x1da8d3cu + r[18].uw[0]);
                    DC_MEMBER(IconPlace, y, call.ram, r[2].uw[0]) = f[0];
                    r[17].ud[0] = sx(r[17].uw[0] + 0x1);
                L2299d0:
                    r[1].ud[0] = 0x1db0000;
                    r[2].ud[0] = sd(r[17].ud[0]) < sd(static_cast<uint64_t>(static_cast<int8_t>(changeMenu(call.ram).charCount))) ? 1 : 0;
                    if (r[2].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x2298e4))
                        return;
                }
            }
            else
            {
                r[2].ud[0] = 0x41a00000;
                f[21] = bozo::fdiv(call.ctx, f[20], r[2].uw[0]);
                r[1].ud[0] = 0x1db0000;
                f[1] = changeMenu(call.ram).turnDir;
                f[0] = 0;
                {
                    const bool c = bozo::ps2f::lt(f[1], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L229a20;
                }
                f[21] = f[21] ^ 0x80000000;
            L229a20:
                r[17] = {};
                goto L229b14;
                for (;;)
                {
                L229a2c:
                    r[3].ud[0] = sx(r[17].uw[0] << 1);
                    r[2].ud[0] = 0x1db0000;
                    r[2].ud[0] = sx(0x1da8d68u + r[3].uw[0]);
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(ChangeMenu, ringSlot, call.ram, r[2].uw[0])));
                    f[0] = bozo::ps2f::fromInt(r[2].uw[0]);
                    call.ctx->facc = bozo::fmul(call.ctx, f[20], f[0]);
                    r[1].ud[0] = 0x1db0000;
                    f[0] = changeMenu(call.ram).stepTimer;
                    f[1] = bozo::fmadd(call.ctx, call.ctx->facc, f[21], f[0]);
                    f[0] = gpWord(call, -0x7f50);
                    f[22] = bozo::fadd(call.ctx, f[0], f[1]);
                    f[12] = f[22];
                    if (call.callGuest(8, 0x111240, 0x229a70)) // fptodp
                        return;
                L229a70:
                    r[4] = r[2];
                    if (call.callGuest(8, 0x11cfd0, 0x229a7c)) // cos
                        return;
                L229a7c:
                    r[18] = r[2];
                    f[12] = w.ccRate;
                    if (call.callGuest(8, 0x111240, 0x229a8c)) // fptodp
                        return;
                L229a8c:
                    r[4] = r[2];
                    r[5] = r[18];
                    if (call.callGuest(8, 0x10fe78, 0x229a9c)) // dpmul
                        return;
                L229a9c:
                    r[4] = r[2];
                    if (call.callGuest(8, 0x110648, 0x229aa8)) // dptofp
                        return;
                L229aa8:
                    r[18].ud[0] = sx(r[17].uw[0] << 3);
                    r[2].ud[0] = 0x1db0000;
                    r[2].ud[0] = sx(0x1da8d38u + r[18].uw[0]);
                    DC_MEMBER(IconPlace, x, call.ram, r[2].uw[0]) = f[0];
                    f[12] = f[22];
                    if (call.callGuest(8, 0x111240, 0x229ac8)) // fptodp
                        return;
                L229ac8:
                    r[4] = r[2];
                    if (call.callGuest(8, 0x11d310, 0x229ad4)) // sin
                        return;
                L229ad4:
                    r[19] = r[2];
                    f[12] = w.ccRate;
                    if (call.callGuest(8, 0x111240, 0x229ae4)) // fptodp
                        return;
                L229ae4:
                    r[4] = r[2];
                    r[5] = r[19];
                    if (call.callGuest(8, 0x10fe78, 0x229af4)) // dpmul
                        return;
                L229af4:
                    r[4] = r[2];
                    if (call.callGuest(8, 0x110648, 0x229b00)) // dptofp
                        return;
                L229b00:
                    r[2].ud[0] = 0x1db0000;
                    r[2].ud[0] = sx(0x1da8d3cu + r[18].uw[0]);
                    DC_MEMBER(IconPlace, y, call.ram, r[2].uw[0]) = f[0];
                    r[17].ud[0] = sx(r[17].uw[0] + 0x1);
                L229b14:
                    r[1].ud[0] = 0x1db0000;
                    r[2].ud[0] = sd(r[17].ud[0]) < sd(static_cast<uint64_t>(static_cast<int8_t>(changeMenu(call.ram).charCount))) ? 1 : 0;
                    if (r[2].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x229a2c))
                        return;
                }
            }
        L229b28:
            r[17].ud[0] = sx(w.ccTexture);
            r[18] = {};
            goto L229c30;
            for (;;)
            {
            L229b38:
                r[3].ud[0] = sx(r[18].uw[0] << 3);
                r[2].ud[0] = 0x1db0000;
                r[2].ud[0] = sx(0x1da8d38u + r[3].uw[0]);
                f[0] = w.ccPlaceX;
                f[12] = bozo::fadd(call.ctx, bozo::ps2f::fromInt(f[0]), DC_MEMBER(IconPlace, x, call.ram, r[2].uw[0]));
                f[0] = w.ccPlaceY;
                f[1] = bozo::ps2f::fromInt(f[0]);
                r[2].ud[0] = 0x1db0000;
                r[2].ud[0] = sx(0x1da8d3cu + r[3].uw[0]);
                f[0] = DC_MEMBER(IconPlace, y, call.ram, r[2].uw[0]);
                f[20] = bozo::fadd(call.ctx, f[1], f[0]);
                r[19].ud[0] = 0x80;
                r[2].ud[0] = sx((r[18].uw[0] << 1) + r[18].uw[0]);
                r[3].ud[0] = sx(r[2].uw[0] << 4);
                r[6] = {};
                r[1].ud[0] = sd(r[18].ud[0]) < 3 ? 1 : 0;
                if (r[1].ud[0] == 0)
                {
                    r[3].ud[0] = sx(r[18].uw[0] - 0x3);
                    r[2].ud[0] = sx((r[3].uw[0] << 1) + r[3].uw[0]);
                    r[3].ud[0] = sx(r[2].uw[0] << 4);
                    r[6].ud[0] = 0x30;
                }
                r[7].ud[0] = sx(w.ccStatus);
                if (r[7].ud[0] != 0)
                {
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, hp, call.ram, ((r[18].uw[0] << 1) + r[7].uw[0]) + 0x12)));
                    if (sd(r[2].ud[0]) <= 0)
                    {
                        r[19].ud[0] = 0x40;
                    }
                }
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xb0) = r[3].uw[0];
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xb4) = r[6].uw[0];
                r[2].ud[0] = 0x30;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xb8) = r[2].uw[0];
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xbc) = r[2].uw[0];
                if (call.callGuest(8, 0x1110b0, 0x229be8)) // fptosi
                    return;
            L229be8:
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xa0) = r[2].uw[0];
                f[12] = f[20];
                if (call.callGuest(8, 0x1110b0, 0x229bf8)) // fptosi
                    return;
            L229bf8:
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xa4) = r[2].uw[0];
                r[2].ud[0] = 0x30;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xa8) = r[2].uw[0];
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xac) = r[2].uw[0];
                r[7].ud[0] = r[19].ud[0] & 0xff;
                r[8] = r[7];
                r[9] = r[7];
                r[4] = r[17];
                r[5].ud[0] = sx(call.sp() + 0xa0);
                r[6].ud[0] = sx(call.sp() + 0xb0);
                r[10] = r[16];
                if (call.callGuest(8, 0x22cf90, 0x229c2c)) // DrawMenu2DSprite
                    return;
            L229c2c:
                r[18].ud[0] = sx(r[18].uw[0] + 0x1);
            L229c30:
                r[1].ud[0] = 0x1db0000;
                r[2].ud[0] = sd(r[18].ud[0]) < sd(static_cast<uint64_t>(static_cast<int8_t>(changeMenu(call.ram).charCount))) ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x229b38))
                    return;
            }
            r[1].ud[0] = 0x1db0000;
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(changeMenu(call.ram).step));
            r[2].ud[0] = 6;
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = 5;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    r[2].ud[0] = 3;
                    if (r[3].ud[0] != r[2].ud[0])
                    {
                        r[2].ud[0] = 4;
                        if (r[3].ud[0] != r[2].ud[0])
                        {
                            f[0] = w.ccPlaceX;
                            f[1] = bozo::ps2f::fromInt(f[0]);
                            f[1] = bozo::fsub(call.ctx, f[1], w.ccRate);
                            f[12] = bozo::fsub(call.ctx, f[1], 0x41300000u);
                            r[2].ud[0] = sx(w.ccPlaceY);
                            r[2].ud[0] = sx(r[2].uw[0] - 0xc);
                            f[0] = r[2].uw[0];
                            f[13] = bozo::ps2f::fromInt(f[0]);
                            r[4].ud[0] = 0x34;
                            r[5] = r[4];
                            r[6] = {};
                            r[7].ud[0] = sx(world().stayTexture);
                            r[8].ud[0] = 0x80;
                            if (call.callGuest(8, 0x217b00, 0x229ccc)) // DrawMenuWaku
                                return;
                        }
                    }
                }
            }
        L229ccc:
            r[1].ud[0] = 0x1db0000;
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(changeMenu(call.ram).step));
            r[2].ud[0] = 2;
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = 3;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    r[2].ud[0] = 4;
                    if (r[3].ud[0] != r[2].ud[0])
                        goto L229e08;
                }
            }
            r[4].ud[0] = 0x40;
            if (call.callGuest(8, 0x22d280, 0x229d04)) // AllFadeForMenu
                return;
        L229d04:
            r[1].ud[0] = 0x1da0000;
            commonMenuMes3(call.ram).fitToText = 1;
            r[2].ud[0] = 5;
            r[1].ud[0] = 0x1da0000;
            commonMenuMes3(call.ram).anchorMode = r[2].uw[0];
            r[1].ud[0] = 0x1da0000;
            r[4].ud[0] = sx(commonMenuMes3(call.ram).fontTexture);
            if (call.callGuest(8, 0x22d0e0, 0x229d2c)) // MenuTextureReload
                return;
        L229d2c:
            r[2].ud[0] = 0x1da0000;
            r[4].ud[0] = 0x1da3b10;
            if (call.callGuest(8, 0x14dd90, 0x229d3c)) // ClsMes::Step
                return;
        L229d3c:
            r[2].ud[0] = 0x1da0000;
            r[4].ud[0] = 0x1da3b10;
            if (call.callGuest(8, 0x153310, 0x229d4c)) // ClsMes::DrawMesWin
                return;
        L229d4c:
            r[1].ud[0] = 0x1da0000;
            r[17].ud[0] = sx(commonMenuMes3(call.ram).x - 0x1e);
            r[1].ud[0] = 0x1da0000;
            r[6].ud[0] = sx(commonMenuMes3(call.ram).y + 0x10);
            r[1].ud[0] = 0x1db0000;
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(changeMenu(call.ram).cursorRow));
            r[18].ud[0] = sx(r[6].uw[0] + (((r[3].uw[0] << 1) + r[3].uw[0]) << 3));
            r[1].ud[0] = 0x1db0000;
            f[1] = changeMenu(call.ram).markX;
            r[2].ud[0] = 0x40800000;
            f[2] = r[2].uw[0];
            f[0] = bozo::fadd(call.ctx, f[1], bozo::fdiv(call.ctx, bozo::fsub(call.ctx, bozo::ps2f::fromInt(r[17].uw[0]), f[1]), f[2]));
            r[1].ud[0] = 0x1db0000;
            changeMenu(call.ram).markX = f[0];
            r[1].ud[0] = 0x1db0000;
            f[1] = changeMenu(call.ram).markY;
            f[0] = bozo::fadd(call.ctx, f[1], bozo::fdiv(call.ctx, bozo::fsub(call.ctx, bozo::ps2f::fromInt(r[18].uw[0]), f[1]), f[2]));
            r[1].ud[0] = 0x1db0000;
            changeMenu(call.ram).markY = f[0];
            r[1].ud[0] = 0x1db0000;
            f[12] = changeMenu(call.ram).markX;
            if (call.callGuest(8, 0x1110b0, 0x229de8)) // fptosi
                return;
        L229de8:
            r[17] = r[2];
            r[1].ud[0] = 0x1db0000;
            f[12] = changeMenu(call.ram).markY;
            if (call.callGuest(8, 0x1110b0, 0x229dfc)) // fptosi
                return;
        L229dfc:
            r[18] = r[2];
            goto L229e80;
        L229e08:
            r[1].ud[0] = 0x1da0000;
            commonMenuMes3(call.ram).anchorMode = 0xffffffff;
            f[0] = w.ccPlaceX;
            f[1] = bozo::ps2f::fromInt(f[0]);
            f[1] = bozo::fsub(call.ctx, f[1], w.ccRate);
            r[2].ud[0] = 0x42000000;
            f[0] = r[2].uw[0];
            f[12] = bozo::fsub(call.ctx, f[1], f[0]);
            if (call.callGuest(8, 0x1110b0, 0x229e3c)) // fptosi
                return;
        L229e3c:
            r[17] = r[2];
            r[2].ud[0] = sx(w.ccPlaceY);
            r[18].ud[0] = sx(r[2].uw[0] + 0x6);
            r[2].ud[0] = sd(r[17].ud[0]) < -40 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[1].ud[0] = sd(r[17].ud[0]) < 641 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[2].ud[0] = sd(r[18].ud[0]) < -40 ? 1 : 0;
                    if (r[2].ud[0] == 0)
                    {
                        r[1].ud[0] = sd(r[18].ud[0]) < 451 ? 1 : 0;
                        if (r[1].ud[0] != 0)
                            goto L229e80;
                    }
                }
            }
            r[17].ud[0] = 0x28a;
            r[18].ud[0] = 0x1c2;
        L229e80:
            world().cursorVibeCnt = world().cursorVibeCnt + 0x1;
            r[2].ud[0] = sx(world().cursorVibeCnt);
            r[1].ud[0] = 0x100000;
            r[1].ud[0] = sd(r[2].ud[0]) < sd(r[1].ud[0] | 0x7ac1) ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                world().cursorVibeCnt = 0;
            }
            r[1].ud[0] = 0x1db0000;
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(changeMenu(call.ram).itemFlag));
            if (r[2].ud[0] != 0)
            {
                r[4].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(w.ccCursor));
                if (call.callGuest(8, 0x22d0e0, 0x229ec4)) // MenuTextureReload
                    return;
            L229ec4:
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xd0) = 0xa6;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xd4) = 0;
                r[3].ud[0] = 0x1a;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xd8) = r[3].uw[0];
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xdc) = 0x1c;
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xc0) = 0x5c;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xc4) = 0x124;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xc8) = r[3].uw[0];
                r[2].ud[0] = 0x1b;
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xcc) = r[2].uw[0];
                r[4].ud[0] = sx(w.ccTexture);
                r[5].ud[0] = sx(call.sp() + 0xc0);
                r[6].ud[0] = sx(call.sp() + 0xd0);
                r[7] = r[16];
                if (call.callGuest(8, 0x22cf20, 0x229f14)) // DrawMenu2DSprite
                    return;
            L229f14:
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xf0) = 0xc0;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xf4) = 0;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xf8) = 0x20;
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xfc) = 0x1c;
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xe0) = 0x76;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xe4) = 0x124;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xe8) = 0x30;
                r[2].ud[0] = 0x1b;
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xec) = r[2].uw[0];
                r[4].ud[0] = sx(w.ccTexture);
                r[5].ud[0] = sx(call.sp() + 0xe0);
                r[6].ud[0] = sx(call.sp() + 0xf0);
                r[7] = r[16];
                if (call.callGuest(8, 0x22cf20, 0x229f68)) // DrawMenu2DSprite
                    return;
            L229f68:
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x110) = 0xe0;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x114) = 0;
                r[3].ud[0] = 0x1a;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x118) = r[3].uw[0];
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x11c) = 0x1c;
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x100) = 0xa6;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x104) = 0x124;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x108) = r[3].uw[0];
                r[2].ud[0] = 0x1b;
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x10c) = r[2].uw[0];
                r[4].ud[0] = sx(w.ccTexture);
                r[5].ud[0] = sx(call.sp() + 0x100);
                r[6].ud[0] = sx(call.sp() + 0x110);
                r[7] = r[16];
                if (call.callGuest(8, 0x22cf20, 0x229fb8)) // DrawMenu2DSprite
                    return;
            L229fb8:
                r[4].ud[0] = DC_FIELD(CDngStatusData, money, call.ram, w.ccStatus);
                r[2].ud[0] = 0x290000;
                r[2].ud[0] = 0x2942a0;
                r[8].ud[0] = sx(call.sp() + 0x80);
                lq(call.ram, r[2].uw[0], &r[2]);
                sq(call.ram, r[8].uw[0], &r[2]);
                r[5].ud[0] = 0xb7;
                r[6].ud[0] = 0x12c;
                r[7].ud[0] = sx(w.ccTexture);
                r[9] = {};
                r[10] = r[16];
                if (call.callGuest(8, 0x217dc0, 0x229ff0)) // DrawMenuNumber
                    return;
            L229ff0:
                r[4].ud[0] = 0x64;
                r[5].ud[0] = 0x140;
                f[12] = gpWord(call, -0x79d4);
                f[13] = gpWord(call, -0x79d0);
                r[6] = r[16];
                if (call.callGuest(8, 0x217a60, 0x22a00c)) // MenuHelpWinDraw
                    return;
            L22a00c:
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x130) = 0;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x134) = 0x60;
                r[3].ud[0] = 0x20;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x138) = r[3].uw[0];
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x13c) = r[3].uw[0];
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x120) = 0x76;
                r[2].ud[0] = 0x150;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x124) = r[2].uw[0];
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x128) = r[3].uw[0];
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x12c) = r[3].uw[0];
                r[4].ud[0] = sx(w.ccTexture);
                r[5].ud[0] = sx(call.sp() + 0x120);
                r[6].ud[0] = sx(call.sp() + 0x130);
                r[7] = r[16];
                if (call.callGuest(8, 0x22cf20, 0x22a054)) // DrawMenu2DSprite
                    return;
            L22a054:
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x150) = 0x20;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x154) = 0x60;
                r[3].ud[0] = 0x10;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x158) = r[3].uw[0];
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x15c) = r[3].uw[0];
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x140) = 0x104;
                r[2].ud[0] = 0x158;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x144) = r[2].uw[0];
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x148) = r[3].uw[0];
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x14c) = r[3].uw[0];
                r[4].ud[0] = sx(w.ccTexture);
                r[5].ud[0] = sx(call.sp() + 0x140);
                r[6].ud[0] = sx(call.sp() + 0x150);
                r[7] = r[16];
                if (call.callGuest(8, 0x22cf20, 0x22a0a0)) // DrawMenu2DSprite
                    return;
            L22a0a0:
                r[1].ud[0] = 0x1da0000;
                r[4].ud[0] = sx(commonMenuMes1(call.ram).fontTexture);
                if (call.callGuest(8, 0x22d0e0, 0x22a0b0)) // MenuTextureReload
                    return;
            L22a0b0:
                r[1].ud[0] = 0x1da0000;
                commonMenuMes1(call.ram).lines[0].x = 0xa0;
                r[1].ud[0] = 0x1da0000;
                commonMenuMes1(call.ram).lines[0].y = 0x14a;
                r[1].ud[0] = 0x1da0000;
                commonMenuMes1(call.ram).lines[1].x = 0xaa;
                r[1].ud[0] = 0x1da0000;
                commonMenuMes1(call.ram).lines[1].y = 0x15e;
                r[2].ud[0] = 0x1da0000;
                r[4].ud[0] = 0x1da0b90;
                if (call.callGuest(8, 0x14dd90, 0x22a0f0)) // ClsMes::Step
                    return;
            L22a0f0:
                r[2].ud[0] = 0x1da0000;
                r[4].ud[0] = 0x1da0b90;
                if (call.callGuest(8, 0x153310, 0x22a100)) // ClsMes::DrawMesWin
                    return;
            L22a100:
                r[2].ud[0] = 0x290000;
                r[2].ud[0] = 0x2942b0;
                r[3].ud[0] = sx(call.sp() + 0x90);
                lq(call.ram, r[2].uw[0], &r[2]);
                sq(call.ram, r[3].uw[0], &r[2]);
                r[2].ud[0] = sx(w.ccStatus);
                r[5].ud[0] = sx(r[2].uw[0] + 0x4360);
                r[4].ud[0] = 0xae;
                if (call.callGuest(8, 0x232130, 0x22a128)) // GetNowItemNum
                    return;
            L22a128:
                r[19] = r[2];
                r[20].ud[0] = 0x122;
                r[4] = r[19];
                if (call.callGuest(8, 0x22df00, 0x22a13c)) // GetNumberKeta
                    return;
            L22a13c:
                r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(DC_MEMBER(ScreenRect, width, call.ram, call.sp() + 0x98)) >> 1));
                r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                r[20].ud[0] = sx(r[20].uw[0] + r[2].uw[0]);
                DC_MEMBER(StackArgs, arg9, call.ram, call.sp()) = r[16].ud[0];
                r[4] = r[19];
                r[5] = r[20];
                r[6].ud[0] = 0x158;
                r[7].ud[0] = sx(call.sp() + 0x90);
                r[8].ud[0] = sx(world().stayTexture);
                r[9] = {};
                r[10] = {};
                r[11].ud[0] = 0x1c0;
                if (call.callGuest(8, 0x217fd0, 0x22a178)) // DrawMenuNumber
                    return;
            }
        L22a178:
            r[1].ud[0] = 0x1db0000;
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(changeMenu(call.ram).step));
            r[2].ud[0] = 6;
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = 5;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    r[2].ud[0] = 3;
                    if (r[3].ud[0] != r[2].ud[0])
                    {
                        r[2].ud[0] = 4;
                        if (r[3].ud[0] != r[2].ud[0])
                        {
                            r[4] = r[17];
                            r[5] = r[18];
                            r[6].ud[0] = 1;
                            r[7].ud[0] = 0x40;
                            if (call.callGuest(8, 0x216f40, 0x22a1c8)) // DrawMenuObjectVibe
                                return;
                        }
                    }
                }
            }
        L22a1c8:
            r[4].ud[0] = 1;
            if (call.callGuest(8, 0x15bc10, 0x22a1d4)) // setbilinear
                return;
        }
    L22a1d4:
        f[22] = DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x18);
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x14);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp() + 0x10);
        call.close(0x160, saves);
    }
    DC_RESUMES(0x229740, 0x229774, 0x229784, 0x22979c, 0x2297b8, 0x2297dc, 0x2297f8, 0x22992c, 0x229938, 0x229948,
               0x229958, 0x229964, 0x229984, 0x229990, 0x2299a0, 0x2299b0, 0x2299bc, 0x2298e4, 0x229a70, 0x229a7c,
               0x229a8c, 0x229a9c, 0x229aa8, 0x229ac8, 0x229ad4, 0x229ae4, 0x229af4, 0x229b00, 0x229a2c, 0x229be8,
               0x229bf8, 0x229c2c, 0x229b38, 0x229ccc, 0x229d04, 0x229d2c, 0x229d3c, 0x229d4c, 0x229de8, 0x229dfc,
               0x229e3c, 0x229ec4, 0x229f14, 0x229f68, 0x229fb8, 0x229ff0, 0x22a00c, 0x22a054, 0x22a0a0, 0x22a0b0,
               0x22a0f0, 0x22a100, 0x22a128, 0x22a13c, 0x22a178, 0x22a1c8, 0x22a1d4);
}
