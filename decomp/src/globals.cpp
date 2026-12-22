// Small game globals (the small-data area, gp-relative) whose every reader and writer is decompiled here: the generated
// code has no other access to them, gp-relative or absolute, and the port's runtime none either. So they left guest RAM
// for the native world (dc/decomp/world.h, decomp/README.md "Native state").
#include "dc/decomp/ps2float.h"
#include "dc/decomp/functions.h"
#include "dc/decomp/globals.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"

#include "bozo/recomp.h"
#include "dc/decomp/world.h"

#include <cstdint>

namespace dc::game
{
    using namespace decomp;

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
        return n == 65535 ? 1 : (uint64_t(world().keyMode) & n) != 0;
    }

    // void CSaveData::AddPlayTime(int frames): + 0x1D4, the play time in frames.
    DC_FUNCTION(0x157b90, "AddPlayTime__9CSaveDataFi", void, CSaveData_AddPlayTime, (Pointer<CSaveData> self, int frames))
    {
        self->playTime += frames;
    }

    // void PlayTimeCountFlag(int on); void PlayTimeCount(int): a frame more of play time while counting.
    DC_FUNCTION(0x140f20, "PlayTimeCountFlag__Fi", void, PlayTimeCountFlag, (int on))
    {
        world().playTimeCounting = on;
    }
    DC_FUNCTION(0x140f30, "PlayTimeCount__Fi", void, PlayTimeCount, (int))
    {
        if (world().playTimeCounting)
            CSaveData_AddPlayTime(world().saveDataPtr, 1);
    }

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
        at_116c48();
        at_10b010(0);
        at_10b950(2);
        do
        {
        } while (turn(!at_119558(0x299220 /* "cdrom0:\MODULES\IOPRP211.IMG;1" */)));
        do
        {
        } while (turn(!at_119510()));
        at_116c48();
        at_10b010(0);
        at_10b950(2);
        at_117de0();
        // The modules, each retried until it loads: the call at 0x140c10 + 0x20 * i returns to 0x140c28 + 0x20 * i,
        for (uint32_t n = 0; n < 9; n++)
        {
            do
            {
            } while (turn(at_119078(32 * n + 0x299240 /* "cdrom0:\\MODULES\\SIO2MAN.IRX;1" */, 0, 0) < 0));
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
        return !n;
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
        Float f2;
        if (a0 < a1)
            f2 = a1;
        else
            f2 = a0;
        Float f3 = 0.8f * (0.1f + f2);
        *Pointer<uint32_t>(a2 + 40) = f3.bits;
        if (f3 >= 0.7f)
            *Pointer<uint32_t>(a2 + 40) = 0x3f333333;
        if (a0 + a1 < 0.85f)
            return 2;
        return 1;
    }

    // unitRotation(CFrameVu1 *, float): it calls CFrame::GetRotation, fptodp, _dpfle, dpsub, dptofp, _dpfge.
    DC_FUNCTION(0x140810, "unitRotation__FP9CFrameVu1f", Float, unitRotation, (int a0, Float a1))
    {
        Frame<0x50> frame;
        Pointer<UnitRotationFrame> unitRotationFrame(frame + 0x0);
        Pointer<FVector> vector(frame + 0x40);
        CFrame_GetRotation(a0, vector);
        Float f2 = a1 - unitRotationFrame->rotation.y;
        Float f3;
        if (f2 <= 0.0f)
            f3 = -1.0f * f2;
        else
            f3 = f2;
        uint64_t fptodp2 = fptodp(f3);
        if (game_dpfle(fptodp2, 0x400921fb54442d18))
        {
            uint64_t fptodp3 = fptodp(f3);
            if (game_dpfle(fptodp3, 0x3fd0c152382d7365))
                f2 = 0.0f;
        }
        else
        {
            uint64_t fptodp3 = fptodp(dptofp(dpsub(0x401921fb54442d18, fptodp(f3))));
            if (game_dpfle(fptodp3, 0x3fd0c152382d7365))
                f2 = 0.0f;
        }
        if (f2 > 0.0f)
        {
            uint64_t fptodp3 = fptodp(f2);
            if (game_dpfle(fptodp3, 0x400921fb54442d18))
                unitRotationFrame->rotation.y += 0.2617994f;
            else
                unitRotationFrame->rotation.y -= 0.2617994f;
        }
        if (f2 < 0.0f)
        {
            uint64_t fptodp3 = fptodp(f2);
            if (game_dpfge(fptodp3, 0xc00921fb54442d18ull))
                unitRotationFrame->rotation.y -= 0.2617994f;
            else
                unitRotationFrame->rotation.y += 0.2617994f;
        }
        if (0.0f == f2)
            unitRotationFrame->rotation.y = a1;
        uint64_t fptodp3 = fptodp(unitRotationFrame->rotation.y);
        if (game_dpfle(fptodp3, 0xc00921fb54442d18ull))
            unitRotationFrame->rotation.y += 6.2831855f;
        uint64_t fptodp4 = fptodp(unitRotationFrame->rotation.y);
        if (game_dpfge(fptodp4, 0x400921fb54442d18))
            unitRotationFrame->rotation.y -= 6.2831855f;
        return unitRotationFrame->rotation.y;
    }

    // LoadOverlay(int): it calls strcmp, strcpy, strcat, mwLoadOverlay.
    DC_FUNCTION(0x140aa0, "LoadOverlay__Fi", void, LoadOverlay, (int a0))
    {
        Frame<0xb0> frame;
        Pointer<uint8_t> bytes(frame + 0x30);
        int n = binfile[a0];
        if (!*Pointer<uint8_t>(n))
            return;
        if (!strcmp(n, now_binfile))
            return;
        strcpy(now_binfile, binfile[a0]);
        int address = overlayLoadAddress().address;
        int i = 0x251b00 /* "cdrom0:\\" */;
        int i2 = bytes.address;
        int i3 = 4;
        do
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
                strcat(bytes, binfile[a0]);
                strcat(bytes, 0x299218 /* ";1" */);
                mwLoadOverlay(bytes.address, address);
                return;
            }
        } while (turn(true));
    }

    // LoadSndTxt(): it calls CSound::LoadSeInf, CSound::LoadSqInf, SndInitSeTable.
    DC_FUNCTION(0x140e90, "LoadSndTxt__Fv", void, LoadSndTxt, ())
    {
        const int sound = 0x2a252c;
        Frame<0xbba0> frame;
        const int buffer = (frame + 0x20 + 63) & ~63;
        CSound_LoadSeInf(sound, 0x299360, buffer);
        CSound_LoadSqInf(sound, 0x299380, buffer);
        SndInitSeTable();
    }

    // EdGetRXf(int): it calls check_key_mode, CGamePad::GetRXf.
    DC_FUNCTION(0x169800, "EdGetRXf__Fi", Float, EdGetRXf, (int a0))
    {
        if (check_key_mode(a0))
            return CGamePad_GetRXf(GamePad);
        return Float(0.0f);
    }

    // EdGetRYf(int): it calls check_key_mode, CGamePad::GetRYf.
    DC_FUNCTION(0x169850, "EdGetRYf__Fi", Float, EdGetRYf, (int a0))
    {
        if (check_key_mode(a0))
            return CGamePad_GetRYf(GamePad);
        return Float(0.0f);
    }

    // EdGetLXf(int): it calls check_key_mode, CGamePad::GetLXf.
    DC_FUNCTION(0x1698a0, "EdGetLXf__Fi", Float, EdGetLXf, (int a0))
    {
        if (check_key_mode(a0))
            return CGamePad_GetLXf(GamePad);
        return Float(0.0f);
    }

    // MoveImageTest(sceVif1Packet *, int, int, int, const CRect<i> &, int, int, int, int, int, int): it calls
    // sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag, sceVif1PkAddGsAD, sceVif1PkCloseGifTag,
    // sceVif1PkCloseDirectCode.
    DC_FUNCTION(0x140660, "MoveImageTest__FP13sceVif1PacketiiiRC8CRect<i>iiiiii", int, MoveImageTest, (int a0, int a1, int a2, int a3, Pointer<IntRect> a4, int a5, int a6, int a7, int a8, int a9, int a10))
    {
        sceVif1PkCnt(a0, 0);
        sceVif1PkOpenDirectCode(a0, 0);
        sceVif1PkOpenGifTag(a0, *g_GiftagAD.as<Quad>());
        sceVif1PkAddGsAD(a0, 80, (uint64_t(a7) << 56) | ((uint64_t(a6) << 48) | ((uint64_t(a5) << 32) | ((uint64_t(a3) << 24) | (uint64_t(a1) | (uint64_t(a2) << 16))))));
        sceVif1PkAddGsAD(a0, 81, (uint64_t(a10) << 59) | ((uint64_t(a9) << 48) | ((uint64_t(a8) << 32) | (uint64_t(a4->x) | (uint64_t(a4->y) << 16)))));
        sceVif1PkAddGsAD(a0, 82, uint64_t(a4->w) | (uint64_t(a4->h) << 32));
        sceVif1PkAddGsAD(a0, 83, 2);
        sceVif1PkCloseGifTag(a0);
        return sceVif1PkCloseDirectCode(a0);
    }
    DC_REPLACED(0x140660);

    // SetEnv(sceVif1Packet *): it calls sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag, sceVif1PkAddGsAD,
    // sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode.
    DC_FUNCTION(0x140da0, "SetEnv__FP13sceVif1Packet", void, SetEnv, (int a0))
    {
        sceVif1PkCnt(a0, 0);
        sceVif1PkOpenDirectCode(a0, 0);
        sceVif1PkOpenGifTag(a0, *g_GiftagAD.as<Quad>());
        sceVif1PkAddGsAD(a0, 20, *mgTEX1Env.as<uint64_t>());
        sceVif1PkAddGsAD(a0, 71, *mgPixelTest);
        sceVif1PkAddGsAD(a0, 78, *mgZBuffer);
        sceVif1PkAddGsAD(a0, 66, *mgAlpha);
        sceVif1PkAddGsAD(a0, 8, 5);
        sceVif1PkCloseGifTag(a0);
        sceVif1PkCloseDirectCode(a0);
    }
    DC_REPLACED(0x140da0);
}
