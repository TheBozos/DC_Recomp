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
        uint64_t pressed = uint64_t(buttons);
        return pressed == 65535 ? 1 : (uint64_t(world().keyMode) & pressed) != 0;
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
    DC_FUNCTION(0x140f30, "PlayTimeCount__Fi", void, PlayTimeCount, (int unused))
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
        } while (turn(!at_119558("cdrom0:\\MODULES\\IOPRP211.IMG;1")));
        do
        {
        } while (turn(!at_119510()));
        at_116c48();
        at_10b010(0);
        at_10b950(2);
        at_117de0();
        // The modules, each retried until it loads: the call at 0x140c10 + 0x20 * i returns to 0x140c28 + 0x20 * i,
        for (uint32_t count = 0; count < 9; count++)
        {
            do
            {
            } while (turn(at_119078(32 * count + Address("cdrom0:\\MODULES\\SIO2MAN.IRX;1").address, 0, 0) < 0));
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
        int letter = int8_t(token);
        if (letter == 32)
            flag = 1;
        if (letter == 9)
            flag = 1;
        if (letter == 10)
            flag = 1;
        if (letter == 13)
            return 0;
        return !flag;
    }

    // keyCtrl(float, float, MOTION_INFO *): a leaf (no calls).
    DC_FUNCTION(0x140570, "keyCtrl__FffP11MOTION_INFO", int, keyCtrl, (Float stick, Float lYf, Pointer<MotionInfo> motionInfo))
    {
        if (0.0f == lYf && 0.0f == stick)
            return 0;
        if (stick < 0.0f)
            stick *= -1.0f;
        if (lYf < 0.0f)
            lYf *= -1.0f;
        Float push;
        if (stick < lYf)
            push = lYf;
        else
            push = stick;
        push = 0.8f * (0.1f + push);
        *Pointer<uint32_t>(motionInfo.address + 40) = push.bits;
        if (push >= 0.7f)
            *Pointer<uint32_t>(motionInfo.address + 40) = 0x3f333333;
        if (stick + lYf < 0.85f)
            return 2;
        return 1;
    }

    // unitRotation(CFrameVu1 *, float): it calls CFrame::GetRotation, fptodp, _dpfle, dpsub, dptofp, _dpfge.
    DC_FUNCTION(0x140810, "unitRotation__FP9CFrameVu1f", Float, unitRotation, (Pointer<CFrameVu1> frameVu1, Float y))
    {
        Frame<0x50> frame;
        Pointer<UnitRotationFrame> unitRotationFrame(frame + 0x0);
        Pointer<FVector> rotation(frame + 0x40);
        CFrame_GetRotation(frameVu1, rotation);
        Float y2 = y - unitRotationFrame->rotation.y;
        Float turnAngle;
        if (y2 <= 0.0f)
            turnAngle = -1.0f * y2;
        else
            turnAngle = y2;
        if (Double(turnAngle) <= 3.141592653589793)
        {
            if (Double(turnAngle) <= 0.2617993877991494)
                y2 = 0.0f;
        }
        else
        {
            if (Double(Float(6.283185307179586 - Double(turnAngle))) <= 0.2617993877991494)
                y2 = 0.0f;
        }
        if (y2 > 0.0f)
        {
            if (Double(y2) <= 3.141592653589793)
                unitRotationFrame->rotation.y += 0.2617994f;
            else
                unitRotationFrame->rotation.y -= 0.2617994f;
        }
        if (y2 < 0.0f)
        {
            if (Double(y2) >= -3.141592653589793)
                unitRotationFrame->rotation.y -= 0.2617994f;
            else
                unitRotationFrame->rotation.y += 0.2617994f;
        }
        if (0.0f == y2)
            unitRotationFrame->rotation.y = y;
        if (Double(unitRotationFrame->rotation.y) <= -3.141592653589793)
            unitRotationFrame->rotation.y += 6.2831855f;
        if (Double(unitRotationFrame->rotation.y) >= 3.141592653589793)
            unitRotationFrame->rotation.y -= 6.2831855f;
        return unitRotationFrame->rotation.y;
    }

    // LoadOverlay(int): it calls strcmp, strcpy, strcat, mwLoadOverlay.
    DC_FUNCTION(0x140aa0, "LoadOverlay__Fi", void, LoadOverlay, (int mainMode))
    {
        Frame<0xb0> frame;
        Pointer<uint8_t> bytes(frame + 0x30);
        Pointer<uint8_t> bytes2(binfile[mainMode]);
        if (!*bytes2)
            return;
        if (!strcmp(bytes2, now_binfile))
            return;
        strcpy(now_binfile, binfile[mainMode]);
        int address = overlayLoadAddress().address;
        copyBlock(bytes, "cdrom0:\\", 128, 32);
        strcat(bytes, binfile[mainMode]);
        strcat(bytes, ";1");
        mwLoadOverlay(bytes.address, address);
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
    DC_FUNCTION(0x140660, "MoveImageTest__FP13sceVif1PacketiiiRC8CRect<i>iiiiii", int, MoveImageTest, (int vif1Packet, int tex, int tex2, int sourceFormat, Pointer<IntRect> intRect, int tex3, int tex4, int destFormat, int slotPos, int slotPos2, int pixelOrder))
    {
        sceVif1PkCnt(vif1Packet, 0);
        sceVif1PkOpenDirectCode(vif1Packet, 0);
        sceVif1PkOpenGifTag(vif1Packet, *g_GiftagAD.as<Quad>());
        sceVif1PkAddGsAD(vif1Packet, 80, (uint64_t(destFormat) << 56) | ((uint64_t(tex4) << 48) | ((uint64_t(tex3) << 32) | ((uint64_t(sourceFormat) << 24) | (uint64_t(tex) | (uint64_t(tex2) << 16))))));
        sceVif1PkAddGsAD(vif1Packet, 81, (uint64_t(pixelOrder) << 59) | ((uint64_t(slotPos2) << 48) | ((uint64_t(slotPos) << 32) | (uint64_t(intRect->x) | (uint64_t(intRect->y) << 16)))));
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
