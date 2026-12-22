// Small game globals (the small-data area, gp-relative) whose every reader and writer is decompiled here: the generated
// code has no other access to them, gp-relative or absolute, and the port's runtime none either. So they left guest RAM
// for the native world (dc/decomp/world.h, decomp/README.md "Native state").
#include "dc/decomp/ps2float.h"
#include "dc/decomp/functions.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"

#include "bozo/recomp.h"
#include "dc/decomp/world.h"

#include <cstdint>

namespace dc::game
{
    using namespace decomp;

    namespace
    {
        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
    }

    DC_FUNCTION(0x1f3fa0, "SetEscapeDngFlag__Fi", void, SetEscapeDngFlag, (int a0))
    {
        world().escapeDungeon = a0;
    }
    DC_FUNCTION(0x1f3fb0, "GetEscapeDngFlag__Fv", int, GetEscapeDngFlag, ())
    {
        return world().escapeDungeon;
    }
    DC_FUNCTION(0x1f3fc0, "SetInteriorOutFlag__Fi", void, SetInteriorOutFlag, (int a0))
    {
        world().interiorOut = a0;
    }
    DC_FUNCTION(0x1f3fd0, "GetInteriorOutFlag__Fv", int, GetInteriorOutFlag, ())
    {
        return world().interiorOut;
    }

    // void EdSetKeyMode(int mask). Returns the mask in v0, all 128 bits of a0 (the original's move).
    DC_FUNCTION(0x1697f0, "EdSetKeyMode__Fi", void, EdSetKeyMode, (int mask))
    {
        world().keyMode = mask;
    }

    // int check_key_mode(int buttons): 1 for 0xFFFF (any), else whether one of them is enabled.
    DC_FUNCTION(0x1697c0, "check_key_mode__Fi", int, check_key_mode, (int buttons))
    {
        uint64_t n = uint64_t(buttons);
        return n == 65535 ? 1 : uint64_t(int(world().keyMode)) & n;
    }

    // void CSaveData::AddPlayTime(int frames): + 0x1D4, the play time in frames.
    DC_FUNCTION(0x157b90, "AddPlayTime__9CSaveDataFi", void, CSaveData_AddPlayTime, (int self, int frames))
    {
        uint32_t n = self;
        Pointer<CSaveData>(n)->playTime += frames;
    }

    // void PlayTimeCountFlag(int on); void PlayTimeCount(int): a frame more of play time while counting.
    DC_FUNCTION(0x140f20, "PlayTimeCountFlag__Fi", void, PlayTimeCountFlag, (int on))
    {
        world().playTimeCounting = on;
    }
    DC_ROUTINE(0x140f30, "PlayTimeCount__Fi", calls, none)
    {
        if (call.from == 0x140f54) // run on after AddPlayTime
            return call.close(0x10, {{31, 0}});
        const uint32_t counting = world().playTimeCounting;
        call.open(0x10, {{31, 0}});
        call.leave(3, counting);
        if (counting)
        {
            const uint32_t saveData = world().saveDataPtr;
            call.leave(4, saveData), call.leave(5, 1);
            if (call.callSite(8, 0x157b90, 0x140f54))
                return;
            uint32_t &playTime = *Ptr<uint32_t>{call.ram, saveData + 0x1d4};
            playTime += 1;
            call.leave(3, playTime);
        }
        call.close(0x10, {{31, 0}});
    }
    DC_RESUMES(0x140f30, 0x140f54);

    // The menu's character effect: whether it is loaded (Set/Get), and the last kind asked for (written only).
    DC_FUNCTION(0x20d050, "SetMenuCharaEffectReadFlag__Fi", void, SetMenuCharaEffectReadFlag, (int a0))
    {
        world().menuCharaEffectRead = a0;
    }
    DC_FUNCTION(0x20d060, "GetMenuCharaEffectReadFlag__Fv", int, GetMenuCharaEffectReadFlag, ())
    {
        return world().menuCharaEffectRead;
    }
    DC_FUNCTION(0x20d090, "SetOldEffectKind__Fi", void, SetOldEffectKind, (int a0))
    {
        world().oldEffectKind = a0;
    }
    // int GetNowTestNo(): a debug test number, 1 in the shipped game (nothing writes it).
    DC_FUNCTION(0x20d1c0, "GetNowTestNo__Fv", int, GetNowTestNo, ())
    {
        return world().nowTestNo;
    }

    // void initialize_data(): the system messages and the sound text loaded, the dungeon floor none (-1) between.
    DC_FUNCTION(0x141080, "initialize_data__Fv", void, initialize_data, ())
    {
        LoadSystemMessage();
        world().dungeonFloor = -1;
        LoadSndTxt();
    }

    // void init_all(): the boot's set-up. The IOP rebooted with the disc's IOPRP211 image (retried until
    // sceSifRebootIop takes it, then waited for), the CD and file system started twice around it, the nine IOP modules
    // loaded (each retried until it loads), then the CD files, the DMA channels' register blocks (VIF1 at 0x10009000,
    // which stays in its guest word: others read it; GIF at 0x1000A000 and fromSPR at 0x1000D000, which nothing reads:
    // DMA remnants the port's native graphics never use), the graphics (MGInit), the memory files, the data buffers and
    // the background reads.
    DC_FUNCTION(0x140b90, "init_all__Fv", void, init_all, ())
    {
        World &w = world();
        at_116c48(0);
        at_10b010(0);
        at_10b950(2);
        do
        {
        } while (turn(!at_119558(0x299220 /* "cdrom0:\MODULES\IOPRP211.IMG;1" */)));
        do
        {
        } while (turn(!at_119510()));
        at_116c48(0);
        at_10b010(0);
        at_10b950(2);
        at_117de0();
        // The modules, each retried until it loads: the call at 0x140c10 + 0x20 * i returns to 0x140c28 + 0x20 * i,
        for (uint32_t n = 0; n < 9; n++)
        {
            do
            {
            } while (turn(at_119078(32 * n + 0x299240, 0, 0) < 0));
        }
        InitCDFile();
        w.vif1Channel = 0x10009000;
        w.gifChannel = 0x1000a000;
        w.fromSprChannel = 0x1000d000;
        MGInit();
        InitMemoryFile();
        BufferAllClear();
        InitReadBG();
    }

    // CheckChar(char): a leaf (no calls).
    DC_FUNCTION(0x140510, "CheckChar__Fc", int, CheckChar2, (int a0))
    {
        int n = 0;
        int n2 = int8_t(a0);
        if (n2 == 32)
            n = 1;
        if (n2 == 9)
            n = 1;
        if (n2 == 10)
            n = 1;
        if (n2 == 13)
            return 0;
        return (n ^ 1) & 255;
    }

    // keyCtrl(float, float, MOTION_INFO *): a leaf (no calls).
    DC_FUNCTION(0x140570, "keyCtrl__FffP11MOTION_INFO", int, keyCtrl, (Float a0, Float a1, int a2))
    {
        if (0.0f == a1 && 0.0f == a0)
            return 0;
        if (a0 < 0.0f)
            a0 *= -1.0f;
        if (a1 < 0.0f)
            a1 *= -1.0f;
        Float f;
        if (a0 < a1)
            f = a1;
        else
            f = a0;
        Float f2 = asFloat(*Pointer<uint32_t>(0x2a1bcc)) * (asFloat(*Pointer<uint32_t>(0x2a1870)) + f);
        *Pointer<uint32_t>(a2 + 40) = f2.bits;
        Float f3 = asFloat(*Pointer<uint32_t>(0x2a18c4));
        if (f2 >= f3)
            *Pointer<uint32_t>(a2 + 40) = f3.bits;
        if (a0 + a1 < asFloat(*Pointer<uint32_t>(0x2a1960)))
            return 2;
        return 1;
    }

    // unitRotation(CFrameVu1 *, float): it calls CFrame::GetRotation, fptodp, _dpfle, dpsub, dptofp, _dpfge.
    DC_FUNCTION(0x140810, "unitRotation__FP9CFrameVu1f", Float, unitRotation, (int a0, Float a1))
    {
        Frame<0x50> frame;
        CFrame_GetRotation(a0, frame + 0x40);
        int n = frame + 0x44;
        Float f = a1 - asFloat(Member(UnitRotationFrame, rotation.y, uint32_t(n)));
        Float f2;
        if (f <= 0.0f)
            f2 = -1.0f * f;
        else
            f2 = f;
        uint64_t fptodp2 = fptodp(f2);
        if (game_dpfle(fptodp2, *Pointer<uint64_t>(0x2a1808)))
        {
            uint64_t fptodp3 = fptodp(f2);
            if (game_dpfle(fptodp3, *Pointer<uint64_t>(0x2a1840)))
                f = 0.0f;
        }
        else
        {
            uint64_t fptodp4 = fptodp(dptofp(dpsub(*Pointer<uint64_t>(0x2a1848), fptodp(f2))));
            if (game_dpfle(fptodp4, *Pointer<uint64_t>(0x2a1840)))
                f = 0.0f;
        }
        if (f > 0.0f)
        {
            uint64_t fptodp5 = fptodp(f);
            if (game_dpfle(fptodp5, *Pointer<uint64_t>(0x2a1808)))
                Member(UnitRotationFrame, rotation.y, uint32_t(n)) = (asFloat(Member(UnitRotationFrame, rotation.y, uint32_t(n))) + asFloat(*Pointer<uint32_t>(0x2a1c1c))).bits;
            else
                Member(UnitRotationFrame, rotation.y, uint32_t(n)) = (asFloat(Member(UnitRotationFrame, rotation.y, uint32_t(n))) - asFloat(*Pointer<uint32_t>(0x2a1c1c))).bits;
        }
        if (f < 0.0f)
        {
            uint64_t fptodp6 = fptodp(f);
            if (game_dpfge(fptodp6, *Pointer<uint64_t>(0x2a1850)))
                Member(UnitRotationFrame, rotation.y, uint32_t(n)) = (asFloat(Member(UnitRotationFrame, rotation.y, uint32_t(n))) - asFloat(*Pointer<uint32_t>(0x2a1c1c))).bits;
            else
                Member(UnitRotationFrame, rotation.y, uint32_t(n)) = (asFloat(Member(UnitRotationFrame, rotation.y, uint32_t(n))) + asFloat(*Pointer<uint32_t>(0x2a1c1c))).bits;
        }
        if (0.0f == f)
            Member(UnitRotationFrame, rotation.y, uint32_t(n)) = a1.bits;
        uint64_t fptodp7 = fptodp(asFloat(Member(UnitRotationFrame, rotation.y, uint32_t(n))));
        if (game_dpfle(fptodp7, *Pointer<uint64_t>(0x2a1850)))
            Member(UnitRotationFrame, rotation.y, uint32_t(n)) = (asFloat(Member(UnitRotationFrame, rotation.y, uint32_t(n))) + asFloat(*Pointer<uint32_t>(0x2a1c20))).bits;
        uint64_t fptodp8 = fptodp(asFloat(Member(UnitRotationFrame, rotation.y, uint32_t(n))));
        if (game_dpfge(fptodp8, *Pointer<uint64_t>(0x2a1808)))
            Member(UnitRotationFrame, rotation.y, uint32_t(n)) = (asFloat(Member(UnitRotationFrame, rotation.y, uint32_t(n))) - asFloat(*Pointer<uint32_t>(0x2a1c20))).bits;
        return asFloat(Member(UnitRotationFrame, rotation.y, uint32_t(n)));
    }

    // LoadOverlay(int): it calls strcmp, strcpy, strcat, mwLoadOverlay.
    DC_FUNCTION(0x140aa0, "LoadOverlay__Fi", void, LoadOverlay, (int a0))
    {
        Frame<0xb0> frame;
        int n = (a0 << 2) + 0x251a40;
        int n2 = *Pointer<uint32_t>(n);
        if (!*Pointer<uint8_t>(n2))
            return;
        if (!at_105420(n2, 0x251a80))
            return;
        at_105568(0x251a80);
        int address = overlayLoadAddress().address;
        int i = 0x251b00;
        int i2 = frame + 0x30;
        int i3 = 4;
        while (turn(true))
        {
            Quad quad = *Pointer<Quad>(i);
            Quad quad2 = *Pointer<Quad>(i + 16);
            i += 32;
            i3--;
            *Pointer<Quad>(i2) = quad;
            *Pointer<Quad>(i2 + 16) = quad2;
            i2 += 32;
            if (i3 <= 0)
            {
                strcat(frame + 0x30, *Pointer<uint32_t>(n));
                strcat(frame + 0x30, 0x299218);
                mwLoadOverlay(frame + 0x30, address);
                return;
            }
        }
    }

    // LoadSndTxt(): it calls CSound::LoadSeInf, CSound::LoadSqInf, SndInitSeTable.
    DC_ROUTINE(0x140e90, "LoadSndTxt__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x140ee8: goto L140ee8;
        case 0x140f00: goto L140f00;
        case 0x140f08: goto L140f08;
        default: break;
        }
        call.open(0x3ba8, saves);
        r[29].ud[0] = sx(call.sp() + 0xffff8008);
        sq(call.ram, (call.sp() + 0x10), &r[31]);
        sq(call.ram, call.sp(), &r[16]);
        r[16].ud[0] = sx(call.sp() + 0x20);
        r[3].ud[0] = r[16].ud[0] & 0x3f;
        if (sd(r[16].ud[0]) < 0)
        {
            if (r[3].ud[0] != 0)
            {
                r[3].ud[0] = sx(r[3].uw[0] - 0x40);
            }
        }
        if (r[3].ud[0] != 0)
        {
            r[2].ud[0] = sx(0x40u - r[3].uw[0]);
            r[16].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
        }
        r[4].ud[0] = sx(call.gpRelative(-0x72c4));
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x299360;
        r[6] = r[16];
        if (call.callGuest(8, 0x144bc0, 0x140ee8)) // CSound::LoadSeInf
            return;
    L140ee8:
        r[4].ud[0] = sx(call.gpRelative(-0x72c4));
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x299380;
        r[6] = r[16];
        if (call.callGuest(8, 0x144a90, 0x140f00)) // CSound::LoadSqInf
            return;
    L140f00:
        if (call.callGuest(8, 0x159390, 0x140f08)) // SndInitSeTable
            return;
    L140f08:
        lq(call.ram, (call.sp() + 0x10), &r[31]);
        lq(call.ram, call.sp(), &r[16]);
        r[29].ud[0] = sx(call.sp() + 0x7ff8);
    out:
        call.close(0x3ba8, saves);
    }
    DC_RESUMES(0x140e90, 0x140ee8, 0x140f00, 0x140f08);

    // EdGetRXf(int): it calls check_key_mode, CGamePad::GetRXf.
    DC_FUNCTION(0x169800, "EdGetRXf__Fi", Float, EdGetRXf, (int a0))
    {
        if (check_key_mode(a0))
            return CGamePad_GetRXf(0x1cbc540);
        return Float(0.0f);
    }

    // EdGetRYf(int): it calls check_key_mode, CGamePad::GetRYf.
    DC_FUNCTION(0x169850, "EdGetRYf__Fi", Float, EdGetRYf, (int a0))
    {
        if (check_key_mode(a0))
            return CGamePad_GetRYf(0x1cbc540);
        return Float(0.0f);
    }

    // EdGetLXf(int): it calls check_key_mode, CGamePad::GetLXf.
    DC_FUNCTION(0x1698a0, "EdGetLXf__Fi", Float, EdGetLXf, (int a0))
    {
        if (check_key_mode(a0))
            return CGamePad_GetLXf(0x1cbc540);
        return Float(0.0f);
    }

    // MoveImageTest(sceVif1Packet *, int, int, int, const CRect<i> &, int, int, int, int, int, int): it calls
    // sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag, sceVif1PkAddGsAD, sceVif1PkCloseGifTag,
    // sceVif1PkCloseDirectCode.
    DC_ROUTINE(0x140660, "MoveImageTest__FP13sceVif1PacketiiiRC8CRect<i>iiiiii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x80}, {23, 0x70}, {22, 0x60}, {21, 0x50},
                                                                    {20, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x1406b4: goto L1406b4;
        case 0x1406c4: goto L1406c4;
        case 0x1406dc: goto L1406dc;
        case 0x140744: goto L140744;
        case 0x140788: goto L140788;
        case 0x1407a8: goto L1407a8;
        case 0x1407bc: goto L1407bc;
        case 0x1407c8: goto L1407c8;
        case 0x1407d4: goto L1407d4;
        default: break;
        }
        call.open(0x90, saves);
        r[22] = r[4];
        r[21] = r[5];
        r[20] = r[6];
        r[19] = r[7];
        r[18] = r[8];
        r[17] = r[9];
        r[16] = r[10];
        r[23] = r[11];
        r[5] = {};
        if (call.callGuest(8, 0x120c80, 0x1406b4)) // sceVif1PkCnt
            return;
    L1406b4:
        r[4] = r[22];
        r[5] = {};
        if (call.callGuest(8, 0x120e38, 0x1406c4)) // sceVif1PkOpenDirectCode
            return;
    L1406c4:
        r[2].ud[0] = 0x1c70000;
        r[2].ud[0] = 0x1c752c0;
        r[4] = r[22];
        lq(call.ram, r[2].uw[0], &r[5]);
        if (call.callGuest(8, 0x120ec0, 0x1406dc)) // sceVif1PkOpenGifTag
            return;
    L1406dc:
        r[3].ud[0] = static_cast<uint64_t>(sd(r[21].ud[0] << 32) >> 32) | (static_cast<uint64_t>(sd(r[20].ud[0] << 32) >> 32) << 16);
        r[2].ud[0] = static_cast<uint64_t>(sd(r[17].ud[0] << 32) >> 32) << 32;
        r[3].ud[0] = r[2].ud[0] | ((static_cast<uint64_t>(sd(r[19].ud[0] << 32) >> 32) << 24) | r[3].ud[0]);
        r[3].ud[0] = (static_cast<uint64_t>(sd(r[16].ud[0] << 32) >> 32) << 48) | r[3].ud[0];
        r[2].ud[0] = static_cast<uint64_t>(sd(r[23].ud[0] << 32) >> 32) << 56;
        r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[4] = r[22];
        r[5].ud[0] = 0x50;
        if (call.callGuest(8, 0x121028, 0x140744)) // sceVif1PkAddGsAD
            return;
    L140744:
        r[3].ud[0] = (sx(DC_MEMBER(StackArgWords, arg9, call.ram, call.sp() + 0x90)) << 32) | (sx(DC_FIELD(IntRect, x, call.ram, r[18].uw[0])) | (sx(DC_FIELD(IntRect, y, call.ram, r[18].uw[0])) << 16));
        r[3].ud[0] = (sx(DC_MEMBER(StackArgWords, arg10, call.ram, call.sp() + 0x98)) << 48) | r[3].ud[0];
        r[2].ud[0] = sx(DC_MEMBER(StackArgWords, arg11, call.ram, call.sp() + 0xa0)) << 59;
        r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[4] = r[22];
        r[5].ud[0] = 0x51;
        if (call.callGuest(8, 0x121028, 0x140788)) // sceVif1PkAddGsAD
            return;
    L140788:
        r[3].ud[0] = sx(DC_FIELD(IntRect, w, call.ram, r[18].uw[0]));
        r[2].ud[0] = sx(DC_FIELD(IntRect, h, call.ram, r[18].uw[0])) << 32;
        r[6].ud[0] = r[3].ud[0] | r[2].ud[0];
        r[4] = r[22];
        r[5].ud[0] = 0x52;
        if (call.callGuest(8, 0x121028, 0x1407a8)) // sceVif1PkAddGsAD
            return;
    L1407a8:
        r[4] = r[22];
        r[5].ud[0] = 0x53;
        r[6].ud[0] = 2;
        if (call.callGuest(8, 0x121028, 0x1407bc)) // sceVif1PkAddGsAD
            return;
    L1407bc:
        r[4] = r[22];
        if (call.callGuest(8, 0x120ed8, 0x1407c8)) // sceVif1PkCloseGifTag
            return;
    L1407c8:
        r[4] = r[22];
        if (call.callGuest(8, 0x120e90, 0x1407d4)) // sceVif1PkCloseDirectCode
            return;
    L1407d4:
    out:
        call.close(0x90, saves);
    }
    DC_RESUMES(0x140660, 0x1406b4, 0x1406c4, 0x1406dc, 0x140744, 0x140788, 0x1407a8, 0x1407bc, 0x1407c8, 0x1407d4);
    DC_REPLACED(0x140660);

    // SetEnv(sceVif1Packet *): it calls sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag, sceVif1PkAddGsAD,
    // sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode.
    DC_FUNCTION(0x140da0, "SetEnv__FP13sceVif1Packet", int, SetEnv, (int a0))
    {
        sceVif1PkCnt(a0, 0);
        sceVif1PkOpenDirectCode(a0, 0);
        sceVif1PkOpenGifTag(a0, *Pointer<Quad>(0x1c752c0));
        sceVif1PkAddGsAD(a0, 20, *Pointer<uint64_t>(0x2a23d0));
        sceVif1PkAddGsAD(a0, 71, *Pointer<uint64_t>(0x2a23d8));
        sceVif1PkAddGsAD(a0, 78, *Pointer<uint64_t>(0x2a23e0));
        sceVif1PkAddGsAD(a0, 66, *Pointer<uint64_t>(0x2a23e8));
        sceVif1PkAddGsAD(a0, 8, 5);
        sceVif1PkCloseGifTag(a0);
        return sceVif1PkCloseDirectCode(a0);
    }
    DC_REPLACED(0x140da0);
}
