// The memory check's start (MemCheckInit, the debug mode the boot can enter): the data and packet-read buffers
// set, the texture manager made with the font's texture file entered and loaded, a black background; the memory
// card's check started (its failure printed), then the check's state cleared. MemCheckLoop runs a frame of it: the
// save check, then its two screens (a button goes back or on). Its four words left guest RAM for the native world
// (world.h: memCheck...).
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

    // void MemCheckInit(): InitializeDataBuffer; SetDataBuffer(0x2AB030, 100000); SetPacketReadBuffer(10000, 100000);
    // CTextureManager::Initialize(0x3FE0 entries) at 0x1C75870, EnterTextureFile(0x251FD0), LoadTextureBlock(-1,
    // readBuffer's); MGSetBGColor(0, 0, 0, 0); then 0x11DF80, its failure printed (0x299590); the state 0, 2, 0, 0.
    DC_FUNCTION(0x1427a0, "MemCheckInit__Fv", void, MemCheckInit, ())
    {
        World &w = world();
        InitializeDataBuffer();
        SetDataBuffer(TextureData, 100000);
        SetPacketReadBuffer(10000, 100000);
        CTextureManager_Initialize(TexManager, 16352);
        CTextureManager_EnterTextureFile(TexManager, texdata_2);
        CTextureManager_LoadTextureBlock(TexManager, -1, w.readBuffer);
        MGSetBGColor2(0.0f, 0.0f, 0.0f, 0.0f);
        if (sceMcInit())
            printf(int(0x299590 /* "libmc initialize faild\n" */));
        w.memCheckState = 0;
        w.memCheckWait = 2;
        w.memCheckA = 0;
        w.memCheckB = 0;
    }
    // bool MemCheckLoop(): the frame's draw count cleared (0x1CE7358), the textures' group set from 0x12E280's. By
    // the state: 0, once the wait is out, SaveEnableCheck: -1 to state 3, 0 to state 2, 1 gives 1 (done); 2 and 3
    // draw their screen (0x2995A8's or 0x2995B8's texture, 640 x 448, by 0x15BD00), the pad's 0x20 back to 0 with a
    // wait of 3, its 0x40 on to 4; 4 gives 1. Else the wait counts down to 0, and 0.
    DC_FUNCTION(0x142880, "MemCheckLoop__Fv", int, MemCheckLoop, ())
    {
        Frame<0x40> frame;
        World &w = world();
        int vif1Packet;
        uint32_t n = 32;
        uint32_t n2 = 0x2995a8 /* "memory01" */;
        // A screen's return sites: from 0x12E280, GetTexture, 0x15BD00, the two pad checks.
        menuDebugFont().textLen = 0;
        CTextureManager_ReloadTexture(TexManager, GetVif1Packet(), 0);
        switch (uint64_t(w.memCheckState))
        {
        case 4:
            return 1;
        case 3:
            n = 48;
            n2 = 0x2995b8 /* "memory02" */;
            break;
        case 2:
            break;
        case 0:
        {
            if (w.memCheckWait > 0)
                goto L1;
            int saveEnableCheck = SaveEnableCheck();
            if (saveEnableCheck == -1)
            {
                w.memCheckState = 3;
                goto L1;
            }
            if (!saveEnableCheck)
            {
                w.memCheckState = 2;
                goto L1;
            }
            if (saveEnableCheck == 1)
                return 1;
            goto L1;
        }
        default:
            goto L1;
        }
        *Pointer<uint32_t>(frame + 0 + n) = 0;
        *Pointer<uint32_t>(frame + 0 + n + 4) = 0;
        *Pointer<uint32_t>(frame + 0 + n + 8) = 640;
        *Pointer<uint32_t>(frame + 0 + n + 12) = 448;
        vif1Packet = GetVif1Packet();
        set2DSprite2(vif1Packet, CTextureManager_GetTexture2(TexManager, n2, -1), frame + 0 + n, 0, 0);
        if (CGamePad_Down(GamePad, 32))
        {
            w.memCheckState = 0;
            w.memCheckWait = 3;
        }
        if (CGamePad_Down(GamePad, 64))
            w.memCheckState = 4;
    L1:
        w.memCheckWait--;
        if (w.memCheckWait < 0)
            w.memCheckWait = 0;
        return 0;
    }

    // void InitSave(): the save screen's set-up from the title: the data buffers (InitializeDataBuffer;
    // SetDataBuffer(0x2AB030, 100000); SetPacketReadBuffer(10000, 100000)); the textures (CTextureManager::Initialize
    // with 0x3FE0 entries, EnterTextureFile(0x2522D0), LoadTextureBlock(-1, readBuffer's)); the menu's data
    // (0x299688) and its fixed textures; "stayframe"'s texture kept (world.h: stayFrameTexture); the system window's
    // messages (0x1DA2350, systemMesEntry's); 0x1D243C0 = 0x1CF8B40; InitMenuSave(saveMenuMode, 1, the buffer).
    DC_FUNCTION(0x142b00, "InitSave__Fv", void, InitSave, ())
    {
        World &w = world();
        InitializeDataBuffer();
        SetDataBuffer(TextureData, 100000);
        SetPacketReadBuffer(10000, 100000);
        CTextureManager_Initialize(TexManager, 16352);
        CTextureManager_EnterTextureFile(TexManager, texdata_3);
        CTextureManager_LoadTextureBlock(TexManager, -1, w.readBuffer);
        LoadFileMenuData(0x299688 /* "stayframe.img" */, w.readBuffer);
        CTextureManager_EnterFixTextureZ(TexManager, w.readBuffer);
        w.stayFrameTexture = CTextureManager_GetTexture2(TexManager, 0x299698 /* "stayframe" */, -1);
        ClsMes_SetBuff_system(CommonMenuMes2, w.systemMesEntry);
        editSystemMes().glyphBuf = MesWinTexBuff_01.address;
        InitMenuSave(w.saveMenuMode, 1, w.readBuffer);
    }

    // LoopSave(): it calls MenuSaveKey, DrawMenuSave.
    DC_FUNCTION(0x142c10, "LoopSave__Fv", int, LoopSave, ())
    {
        int menuSaveKey = MenuSaveKey();
        DrawMenuSave(0);
        return menuSaveKey;
    }

    // TrialEndInit(): a leaf (no calls).
    DC_FUNCTION(0x142c50, "TrialEndInit__Fv", void, TrialEndInit, ())
    {
    }

    // TrialEndLoop(): a leaf (no calls).
    DC_FUNCTION(0x142c60, "TrialEndLoop__Fv", int, TrialEndLoop, ())
    {
        return 1;
    }

    // TrialStart(): a leaf (no calls).
    DC_FUNCTION(0x142c70, "TrialStart__Fv", void, TrialStart, ())
    {
    }

    // CheckTrialEnd(): a leaf (no calls).
    DC_FUNCTION(0x142c80, "CheckTrialEnd__Fv", int, CheckTrialEnd, ())
    {
        return 0;
    }

    // MAP_NPC_MODEL::__as(const MAP_NPC_MODEL &): it calls CCharacter::__as.
    DC_FUNCTION(0x142c90, "__as__13MAP_NPC_MODELFRC13MAP_NPC_MODEL", void, MAP_NPC_MODEL_assign, (Pointer<MAP_NPC_MODEL> self, Pointer<MAP_NPC_MODEL> a1))
    {
        CCharacter_assign(self, a1);
        self->word11B0 = a1->word11B0;
        self->word11B4 = a1->word11B4;
        self->word11B8 = a1->word11B8;
        self->word11BC = a1->word11BC;
        self->word11C0 = a1->word11C0;
        self->word11C4 = a1->word11C4;
        self->word11C8 = a1->word11C8;
        self->word11CC = a1->word11CC;
        self->word11D0 = a1->word11D0;
        self->word11D4 = a1->word11D4;
        self->word11D8 = a1->word11D8;
        self->word11DC = a1->word11DC;
        int i = int(AddressOf(a1, gap11E0[0]).address);
        int i2 = int(AddressOf(self, gap11E0[0]).address);
        int i3 = 32;
        do
        {
            int n = *Pointer<uint32_t>(i);
            int n2 = *Pointer<uint32_t>(i + 4);
            i += 8;
            i3--;
            *Pointer<uint32_t>(i2) = n;
            *Pointer<uint32_t>(i2 + 4) = n2;
            i2 += 8;
        } while (turn(i3 > 0));
        int i4 = int(AddressOf(a1, gap11E0[256]).address);
        int i5 = int(AddressOf(self, gap11E0[256]).address);
        int i6 = 8;
        do
        {
            int n = *Pointer<uint32_t>(i4);
            int n2 = *Pointer<uint32_t>(i4 + 4);
            i4 += 8;
            i6--;
            *Pointer<uint32_t>(i5) = n;
            *Pointer<uint32_t>(i5 + 4) = n2;
            i5 += 8;
            if (i6 <= 0)
            {
                self->word1320 = a1->word1320;
                return;
            }
        } while (turn(true));
    }

    // CCharacter::__as(const CCharacter &): it calls CObject::__as.
    DC_FUNCTION(0x142da0, "__as__10CCharacterFRC10CCharacter", void, CCharacter_assign, (Pointer<CCharacter> self, Pointer<CCharacter> a1))
    {
        CObject_assign(self, a1);
        self->bodyRadius = a1->bodyRadius;
        self->shopTalkScale = a1->shopTalkScale;
        self->bodySizeC = a1->bodySizeC;
        self->rootFrame = a1->rootFrame;
        self->partFrame = a1->partFrame;
        self->texName0 = a1->texName0;
        self->texName1 = a1->texName1;
        self->texName2 = a1->texName2;
        self->texName3 = a1->texName3;
        self->infoCopy = a1->infoCopy;
        self->infoSize = a1->infoSize;
        int i = int(AddressOf(a1, texAnime).address);
        int i2 = int(AddressOf(self, texAnime).address);
        int i3 = 62;
        do
        {
            int n = *Pointer<uint32_t>(i);
            int n2 = *Pointer<uint32_t>(i + 4);
            i += 8;
            i3--;
            *Pointer<uint32_t>(i2) = n;
            *Pointer<uint32_t>(i2 + 4) = n2;
            i2 += 8;
        } while (turn(i3 > 0));
        self->frameData = a1->frameData;
        self->shadowFrameData = a1->shadowFrameData;
        int i4 = int(AddressOf(a1, gap2D4[12]).address);
        int i5 = int(AddressOf(self, gap2D4[12]).address);
        int i6 = 4;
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
        int i7 = int(AddressOf(a1, gap35C[4]).address);
        int i8 = int(AddressOf(self, gap35C[4]).address);
        int i9 = 4;
        do
        {
            Quad quad = *Pointer<Quad>(i7);
            Quad quad2 = *Pointer<Quad>(i7 + 16);
            i7 += 32;
            i9--;
            *Pointer<Quad>(i8) = quad;
            *Pointer<Quad>(i8 + 16) = quad2;
            i8 += 32;
        } while (turn(i9 > 0));
        int i10 = int(AddressOf(a1, motionKeyStart[0]).address);
        int i11 = int(AddressOf(self, motionKeyStart[0]).address);
        int i12 = 4;
        do
        {
            int n = *Pointer<uint32_t>(i10);
            int n2 = *Pointer<uint32_t>(i10 + 4);
            i10 += 8;
            i12--;
            *Pointer<uint32_t>(i11) = n;
            *Pointer<uint32_t>(i11 + 4) = n2;
            i11 += 8;
        } while (turn(i12 > 0));
        int i13 = int(AddressOf(a1, motionKeyEnd[0]).address);
        int i14 = int(AddressOf(self, motionKeyEnd[0]).address);
        int i15 = 4;
        do
        {
            int n = *Pointer<uint32_t>(i13);
            int n2 = *Pointer<uint32_t>(i13 + 4);
            i13 += 8;
            i15--;
            *Pointer<uint32_t>(i14) = n;
            *Pointer<uint32_t>(i14 + 4) = n2;
            i14 += 8;
        } while (turn(i15 > 0));
        int i16 = int(AddressOf(a1, gap420[0]).address);
        int i17 = int(AddressOf(self, gap420[0]).address);
        int i18 = 128;
        do
        {
            int n = *Pointer<uint32_t>(i16);
            int n2 = *Pointer<uint32_t>(i16 + 4);
            i16 += 8;
            i18--;
            *Pointer<uint32_t>(i17) = n;
            *Pointer<uint32_t>(i17 + 4) = n2;
            i17 += 8;
        } while (turn(i18 > 0));
        int i19 = int(AddressOf(a1, gap420[1024]).address);
        int i20 = int(AddressOf(self, gap420[1024]).address);
        int i21 = 128;
        do
        {
            int n = *Pointer<uint32_t>(i19);
            int n2 = *Pointer<uint32_t>(i19 + 4);
            i19 += 8;
            i21--;
            *Pointer<uint32_t>(i20) = n;
            *Pointer<uint32_t>(i20 + 4) = n2;
            i20 += 8;
        } while (turn(i21 > 0));
        int i22 = int(AddressOf(a1, motionTypes[0]).address);
        int i23 = int(AddressOf(self, motionTypes[0]).address);
        int i24 = 4;
        do
        {
            int n = *Pointer<uint32_t>(i22);
            int n2 = *Pointer<uint32_t>(i22 + 4);
            i22 += 8;
            i24--;
            *Pointer<uint32_t>(i23) = n;
            *Pointer<uint32_t>(i23 + 4) = n2;
            i23 += 8;
        } while (turn(i24 > 0));
        int i25 = int(AddressOf(a1, shadowMotionTypes[0]).address);
        int i26 = int(AddressOf(self, shadowMotionTypes[0]).address);
        int i27 = 4;
        do
        {
            int n = *Pointer<uint32_t>(i25);
            int n2 = *Pointer<uint32_t>(i25 + 4);
            i25 += 8;
            i27--;
            *Pointer<uint32_t>(i26) = n;
            *Pointer<uint32_t>(i26 + 4) = n2;
            i26 += 8;
        } while (turn(i27 > 0));
        self->motionOverride = a1->motionOverride;
        self->motionFlags = a1->motionFlags;
        self->motionNo = a1->motionNo;
        self->wordC6C = a1->wordC6C;
        self->motionState = a1->motionState;
        self->cloths = a1->cloths;
        int i28 = int(AddressOf(a1, clothSlots[0]).address);
        int i29 = int(AddressOf(self, clothSlots[0]).address);
        int i30 = 4;
        do
        {
            int n = *Pointer<uint32_t>(i28);
            int n2 = *Pointer<uint32_t>(i28 + 4);
            i28 += 8;
            i30--;
            *Pointer<uint32_t>(i29) = n;
            *Pointer<uint32_t>(i29 + 4) = n2;
            i29 += 8;
        } while (turn(i30 > 0));
        self->clothWind = a1->clothWind;
        self->lightDim = a1->lightDim;
        self->tintTarget = a1->tintTarget;
        int i31 = int(AddressOf(a1, tintColors[0]).address);
        int i32 = int(AddressOf(self, tintColors[0]).address);
        int i33 = 4;
        do
        {
            int n = *Pointer<uint32_t>(i31);
            int n2 = *Pointer<uint32_t>(i31 + 4);
            i31 += 8;
            i33--;
            *Pointer<uint32_t>(i32) = n;
            *Pointer<uint32_t>(i32 + 4) = n2;
            i32 += 8;
        } while (turn(i33 > 0));
        Float tint = a1->tint[1];
        Float tint2 = a1->tint[2];
        Float tint3 = a1->tint[3];
        self->tint[0] = a1->tint[0];
        self->tint[1] = tint;
        self->tint[2] = tint2;
        self->tint[3] = tint3;
        self->ambientAddR = a1->ambientAddR;
        self->ambientAddG = a1->ambientAddG;
        self->ambientAddB = a1->ambientAddB;
        self->ambientAlpha = a1->ambientAlpha;
        self->lightScale = a1->lightScale;
        self->wordCF4 = a1->wordCF4;
        self->wordCF8 = a1->wordCF8;
        self->lightScaleMin = a1->lightScaleMin;
        int i34 = int(AddressOf(a1, pointLights[0]).address);
        int i35 = int(AddressOf(self, pointLights[0]).address);
        int i36 = 12;
        do
        {
            int n = *Pointer<uint32_t>(i34);
            int n2 = *Pointer<uint32_t>(i34 + 4);
            i34 += 8;
            i36--;
            *Pointer<uint32_t>(i35) = n;
            *Pointer<uint32_t>(i35 + 4) = n2;
            i35 += 8;
        } while (turn(i36 > 0));
        int i37 = int(AddressOf(a1, footSounds[0]).address);
        int i38 = int(AddressOf(self, footSounds[0]).address);
        int i39 = 15;
        do
        {
            int n = *Pointer<uint32_t>(i37);
            int n2 = *Pointer<uint32_t>(i37 + 4);
            i37 += 8;
            i39--;
            *Pointer<uint32_t>(i38) = n;
            *Pointer<uint32_t>(i38 + 4) = n2;
            i38 += 8;
        } while (turn(i39 > 0));
        self->footSoundId = a1->footSoundId;
        self->footSoundOn = a1->footSoundOn;
        self->footSoundWait = a1->footSoundWait;
        self->eventsOn = a1->eventsOn;
        int i40 = int(AddressOf(a1, events[0]).address);
        int i41 = int(AddressOf(self, events[0]).address);
        int i42 = 80;
        do
        {
            int n = *Pointer<uint32_t>(i40);
            int n2 = *Pointer<uint32_t>(i40 + 4);
            i40 += 8;
            i42--;
            *Pointer<uint32_t>(i41) = n;
            *Pointer<uint32_t>(i41 + 4) = n2;
            i41 += 8;
        } while (turn(i42 > 0));
        int i43 = int(AddressOf(a1, slots1068[0]).address);
        int i44 = int(AddressOf(self, slots1068[0]).address);
        int i45 = 40;
        do
        {
            int n = *Pointer<uint32_t>(i43);
            int n2 = *Pointer<uint32_t>(i43 + 4);
            i43 += 8;
            i45--;
            *Pointer<uint32_t>(i44) = n;
            *Pointer<uint32_t>(i44 + 4) = n2;
            i44 += 8;
            if (i45 <= 0)
                return;
        } while (turn(true));
    }
}
