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

    DC_FUNCTION(0x1f3fa0, "SetEscapeDngFlag__Fi", void, SetEscapeDngFlag, (int escapeDungeon))
    {
        world().escapeDungeon = escapeDungeon;
    }
    DC_FUNCTION(0x1f3fb0, "GetEscapeDngFlag__Fv", int, GetEscapeDngFlag, ())
    {
        return world().escapeDungeon;
    }
    DC_FUNCTION(0x1f3fc0, "SetInteriorOutFlag__Fi", void, SetInteriorOutFlag, (int interiorOut))
    {
        world().interiorOut = interiorOut;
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
    DC_FUNCTION(0x20d050, "SetMenuCharaEffectReadFlag__Fi", void, SetMenuCharaEffectReadFlag, (int menuCharaEffectRead))
    {
        world().menuCharaEffectRead = menuCharaEffectRead;
    }
    DC_FUNCTION(0x20d060, "GetMenuCharaEffectReadFlag__Fv", int, GetMenuCharaEffectReadFlag, ())
    {
        return world().menuCharaEffectRead;
    }
    DC_FUNCTION(0x20d090, "SetOldEffectKind__Fi", void, SetOldEffectKind, (int oldEffectKind))
    {
        world().oldEffectKind = oldEffectKind;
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
    DC_FUNCTION(0x140510, "CheckChar__Fc", int, CheckChar2, (int token))
    {
        int flag = 0;
        int n = int8_t(token);
        if (n == 32)
            flag = 1;
        if (n == 9)
            flag = 1;
        if (n == 10)
            flag = 1;
        if (n == 13)
            return 0;
        return !flag;
    }

    // keyCtrl(float, float, MOTION_INFO *): a leaf (no calls).
    DC_FUNCTION(0x140570, "keyCtrl__FffP11MOTION_INFO", int, keyCtrl, (Float a0, Float lYf, Pointer<MotionInfo> motionInfo))
    {
        if (0.0f == lYf && 0.0f == a0)
            return 0;
        if (a0 < 0.0f)
            a0 *= -1.0f;
        if (lYf < 0.0f)
            lYf *= -1.0f;
        Float f;
        if (a0 < lYf)
            f = lYf;
        else
            f = a0;
        Float f2 = 0.8f * (0.1f + f);
        *Pointer<uint32_t>(motionInfo.address + 40) = f2.bits;
        if (f2 >= 0.7f)
            *Pointer<uint32_t>(motionInfo.address + 40) = 0x3f333333;
        if (a0 + lYf < 0.85f)
            return 2;
        return 1;
    }

    // unitRotation(CFrameVu1 *, float): it calls CFrame::GetRotation, fptodp, _dpfle, dpsub, dptofp, _dpfge.
    DC_FUNCTION(0x140810, "unitRotation__FP9CFrameVu1f", Float, unitRotation, (Pointer<CFrameVu1> frameVu1, Float y))
    {
        Frame<0x50> frame;
        Pointer<UnitRotationFrame> unitRotationFrame(frame + 0x0);
        Pointer<FVector> out(frame + 0x40);
        CFrame_GetRotation(frameVu1, out);
        Float y2 = y - unitRotationFrame->rotation.y;
        Float f;
        if (y2 <= 0.0f)
            f = -1.0f * y2;
        else
            f = y2;
        uint64_t fptodp2 = fptodp(f);
        if (game_dpfle(fptodp2, 0x400921fb54442d18))
        {
            uint64_t fptodp3 = fptodp(f);
            if (game_dpfle(fptodp3, 0x3fd0c152382d7365))
                y2 = 0.0f;
        }
        else
        {
            uint64_t fptodp3 = fptodp(dptofp(dpsub(0x401921fb54442d18, fptodp(f))));
            if (game_dpfle(fptodp3, 0x3fd0c152382d7365))
                y2 = 0.0f;
        }
        if (y2 > 0.0f)
        {
            uint64_t fptodp3 = fptodp(y2);
            if (game_dpfle(fptodp3, 0x400921fb54442d18))
                unitRotationFrame->rotation.y += 0.2617994f;
            else
                unitRotationFrame->rotation.y -= 0.2617994f;
        }
        if (y2 < 0.0f)
        {
            uint64_t fptodp3 = fptodp(y2);
            if (game_dpfge(fptodp3, 0xc00921fb54442d18ull))
                unitRotationFrame->rotation.y -= 0.2617994f;
            else
                unitRotationFrame->rotation.y += 0.2617994f;
        }
        if (0.0f == y2)
            unitRotationFrame->rotation.y = y;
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
        Pointer<uint8_t> bytes2(frame + 0x30);
        Pointer<uint8_t> bytes(binfile[a0]);
        if (!*bytes)
            return;
        if (!strcmp(bytes, now_binfile))
            return;
        strcpy(now_binfile, binfile[a0]);
        int address = overlayLoadAddress().address;
        int i = 0x251b00 /* "cdrom0:\\" */;
        int i2 = bytes2.address;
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
                strcat(bytes2, binfile[a0]);
                strcat(bytes2, 0x299218 /* ";1" */);
                mwLoadOverlay(bytes2.address, address);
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
    DC_FUNCTION(0x169800, "EdGetRXf__Fi", Float, EdGetRXf, (int buttons))
    {
        if (check_key_mode(buttons))
            return CGamePad_GetRXf(GamePad);
        return Float(0.0f);
    }

    // EdGetRYf(int): it calls check_key_mode, CGamePad::GetRYf.
    DC_FUNCTION(0x169850, "EdGetRYf__Fi", Float, EdGetRYf, (int buttons))
    {
        if (check_key_mode(buttons))
            return CGamePad_GetRYf(GamePad);
        return Float(0.0f);
    }

    // EdGetLXf(int): it calls check_key_mode, CGamePad::GetLXf.
    DC_FUNCTION(0x1698a0, "EdGetLXf__Fi", Float, EdGetLXf, (int buttons))
    {
        if (check_key_mode(buttons))
            return CGamePad_GetLXf(GamePad);
        return Float(0.0f);
    }

    // MoveImageTest(sceVif1Packet *, int, int, int, const CRect<i> &, int, int, int, int, int, int): it calls
    // sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag, sceVif1PkAddGsAD, sceVif1PkCloseGifTag,
    // sceVif1PkCloseDirectCode.
    DC_FUNCTION(0x140660, "MoveImageTest__FP13sceVif1PacketiiiRC8CRect<i>iiiiii", int, MoveImageTest, (int vif1Packet, int tex, int tex2, int a3, Pointer<IntRect> intRect, int tex3, int tex4, int a7, int slotPos, int slotPos2, int a10))
    {
        sceVif1PkCnt(vif1Packet, 0);
        sceVif1PkOpenDirectCode(vif1Packet, 0);
        sceVif1PkOpenGifTag(vif1Packet, *g_GiftagAD.as<Quad>());
        sceVif1PkAddGsAD(vif1Packet, 80, (uint64_t(a7) << 56) | ((uint64_t(tex4) << 48) | ((uint64_t(tex3) << 32) | ((uint64_t(a3) << 24) | (uint64_t(tex) | (uint64_t(tex2) << 16))))));
        sceVif1PkAddGsAD(vif1Packet, 81, (uint64_t(a10) << 59) | ((uint64_t(slotPos2) << 48) | ((uint64_t(slotPos) << 32) | (uint64_t(intRect->x) | (uint64_t(intRect->y) << 16)))));
        sceVif1PkAddGsAD(vif1Packet, 82, uint64_t(intRect->w) | (uint64_t(intRect->h) << 32));
        sceVif1PkAddGsAD(vif1Packet, 83, 2);
        sceVif1PkCloseGifTag(vif1Packet);
        return sceVif1PkCloseDirectCode(vif1Packet);
    }
    DC_REPLACED(0x140660);

    // SetEnv(sceVif1Packet *): it calls sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag, sceVif1PkAddGsAD,
    // sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode.
    DC_FUNCTION(0x140da0, "SetEnv__FP13sceVif1Packet", void, SetEnv, (int vif1Packet))
    {
        sceVif1PkCnt(vif1Packet, 0);
        sceVif1PkOpenDirectCode(vif1Packet, 0);
        sceVif1PkOpenGifTag(vif1Packet, *g_GiftagAD.as<Quad>());
        sceVif1PkAddGsAD(vif1Packet, 20, *mgTEX1Env.as<uint64_t>());
        sceVif1PkAddGsAD(vif1Packet, 71, *mgPixelTest);
        sceVif1PkAddGsAD(vif1Packet, 78, *mgZBuffer);
        sceVif1PkAddGsAD(vif1Packet, 66, *mgAlpha);
        sceVif1PkAddGsAD(vif1Packet, 8, 5);
        sceVif1PkCloseGifTag(vif1Packet);
        sceVif1PkCloseDirectCode(vif1Packet);
    }
    DC_REPLACED(0x140da0);
}
