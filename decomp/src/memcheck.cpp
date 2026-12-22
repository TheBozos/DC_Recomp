// The memory check's start (MemCheckInit, the debug mode the boot can enter): the data and packet-read buffers
// set, the texture manager made with the font's texture file entered and loaded, a black background; the memory
// card's check started (its failure printed), then the check's state cleared. MemCheckLoop runs a frame of it: the
// save check, then its two screens (a button goes back or on). Its four words left guest RAM for the native world
// (world.h: memCheck...).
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
        constexpr uint32_t kTextures = 0x1c75870;

        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
    }

    // void MemCheckInit(): InitializeDataBuffer; SetDataBuffer(0x2AB030, 100000); SetPacketReadBuffer(10000, 100000);
    // CTextureManager::Initialize(0x3FE0 entries) at 0x1C75870, EnterTextureFile(0x251FD0), LoadTextureBlock(-1,
    // readBuffer's); MGSetBGColor(0, 0, 0, 0); then 0x11DF80, its failure printed (0x299590); the state 0, 2, 0, 0.
    DC_FUNCTION(0x1427a0, "MemCheckInit__Fv", void, MemCheckInit, ())
    {
        World &w = world();
        InitializeDataBuffer();
        SetDataBuffer(0x2ab030, 100000);
        SetPacketReadBuffer(10000, 100000);
        CTextureManager_Initialize(kTextures, 16352);
        CTextureManager_EnterTextureFile(kTextures, 0x251fd0);
        CTextureManager_LoadTextureBlock(kTextures, -1, w.readBuffer);
        MGSetBGColor2(0.0f, 0.0f, 0.0f, 0.0f);
        if (at_11df80())
            at_104698(0x299590);
        w.memCheckState = 0;
        w.memCheckWait = 2;
        w.memCheckA = 0;
        w.memCheckB = 0;
    }
    // bool MemCheckLoop(): the frame's draw count cleared (0x1CE7358), the textures' group set from 0x12E280's. By
    // the state: 0, once the wait is out, SaveEnableCheck: -1 to state 3, 0 to state 2, 1 gives 1 (done); 2 and 3
    // draw their screen (0x2995A8's or 0x2995B8's texture, 640 x 448, by 0x15BD00), the pad's 0x20 back to 0 with a
    // wait of 3, its 0x40 on to 4; 4 gives 1. Else the wait counts down to 0, and 0.
    DC_ROUTINE(0x142880, "MemCheckLoop__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        uint32_t rect = 0x20, name = 0x2995a8; // state 2's screen; state 3's at sp + 0x30, 0x2995B8
        // A screen's return sites: from 0x12E280, GetTexture, 0x15BD00, the two pad checks.
        static constexpr uint32_t kScreen2[5] = {0x142980, 0x1429a0, 0x1429bc, 0x1429d0, 0x1429f8};
        static constexpr uint32_t kScreen3[5] = {0x142a30, 0x142a50, 0x142a6c, 0x142a80, 0x142aa8};
        const uint32_t *sites = kScreen2;
        switch (call.from)
        {
        case 0x14289c: goto started;
        case 0x1428b4: goto grouped;
        case 0x14290c: goto checked;
        case 0x142980: goto screen1;
        case 0x1429a0: goto screen2;
        case 0x1429bc: goto screen3;
        case 0x1429d0: goto screen4;
        case 0x1429f8: goto screen5;
        case 0x142a30: sites = kScreen3, rect = 0x30, name = 0x2995b8; goto screen1;
        case 0x142a50: sites = kScreen3, rect = 0x30, name = 0x2995b8; goto screen2;
        case 0x142a6c: sites = kScreen3, rect = 0x30, name = 0x2995b8; goto screen3;
        case 0x142a80: sites = kScreen3, rect = 0x30, name = 0x2995b8; goto screen4;
        case 0x142aa8: sites = kScreen3, rect = 0x30, name = 0x2995b8; goto screen5;
        default: break;
        }
        call.open(0x40, saves);
        r[1].ud[0] = 0x1ce0000;
        menuDebugFont(call.ram).textLen = 0;
        if (call.callGuest(8, 0x12e280, 0x14289c))
            return;
    started:
        r[3].ud[0] = 0x1c70000;
        r[4].ud[0] = sx(kTextures);
        r[5] = r[2];
        r[6] = {};
        if (call.callGuest(8, 0x133070, 0x1428b4))
            return;
    grouped:
        r[3].ud[0] = sx(w.memCheckState);
        switch (r[3].ud[0])
        {
        case 4:
            r[2].ud[0] = 4;
            r[2].ud[0] = 1;
            goto out;
        case 3:
            r[2].ud[0] = 3;
            sites = kScreen3, rect = 0x30, name = 0x2995b8;
            goto screen;
        case 2:
            r[2].ud[0] = 2;
            goto screen;
        case 1:
            r[2].ud[0] = 1;
            goto wait;
        case 0:
            r[2].ud[0] = 1;
            break;
        default:
            r[2].ud[0] = 1;
            goto wait;
        }
        r[2].ud[0] = sx(w.memCheckWait);
        if (!(static_cast<int64_t>(r[2].ud[0]) > 0))
        {
            if (call.callGuest(8, 0x223ac0, 0x14290c)) // SaveEnableCheck
                return;
        checked:
            r[3].ud[0] = sx(0xffffffff);
            if (r[2].ud[0] == r[3].ud[0])
            {
                r[2].ud[0] = 3;
                w.memCheckState = 3;
                goto wait;
            }
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = 2;
                w.memCheckState = 2;
                goto wait;
            }
            r[3].ud[0] = 1;
            if (r[2].ud[0] == r[3].ud[0])
            {
                r[2] = r[3];
                goto out;
            }
            goto wait;
        screen:
            word(call, call.sp() + rect) = 0;
            word(call, call.sp() + rect + 4) = 0;
            r[2].ud[0] = 0x280;
            word(call, call.sp() + rect + 8) = 0x280;
            r[2].ud[0] = 0x1c0;
            word(call, call.sp() + rect + 0xc) = 0x1c0;
            if (call.callGuest(8, 0x12e280, sites[0]))
                return;
        screen1:
            r[16] = r[2];
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = sx(kTextures);
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = sx(name);
            r[6].ud[0] = sx(0xffffffff);
            if (call.callGuest(8, 0x1312d0, sites[1])) // CTextureManager::GetTexture
                return;
        screen2:
            r[4] = r[16];
            r[5] = r[2];
            r[6].ud[0] = sx(call.sp() + rect);
            r[7] = {};
            r[8] = {};
            if (call.callGuest(8, 0x15bd00, sites[2]))
                return;
        screen3:
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = sx(0x1cbc540);
            r[5].ud[0] = 0x20;
            if (call.callGuest(8, 0x12b870, sites[3])) // CGamePad::Down
                return;
        screen4:
            if (r[2].ud[0] != 0)
            {
                w.memCheckState = 0;
                r[2].ud[0] = 3;
                w.memCheckWait = 3;
            }
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = sx(0x1cbc540);
            r[5].ud[0] = 0x40;
            if (call.callGuest(8, 0x12b870, sites[4])) // CGamePad::Down
                return;
        screen5:
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = 4;
                w.memCheckState = 4;
            }
        }
    wait:
        w.memCheckWait = w.memCheckWait - 1;
        r[2].ud[0] = sx(w.memCheckWait);
        if (static_cast<int64_t>(r[2].ud[0]) < 0)
            w.memCheckWait = 0;
        r[2] = {};
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x142880, 0x14289c, 0x1428b4, 0x14290c, 0x142980, 0x1429a0, 0x1429bc, 0x1429d0, 0x1429f8, 0x142a30,
               0x142a50, 0x142a6c, 0x142a80, 0x142aa8);

    // void InitSave(): the save screen's set-up from the title: the data buffers (InitializeDataBuffer;
    // SetDataBuffer(0x2AB030, 100000); SetPacketReadBuffer(10000, 100000)); the textures (CTextureManager::Initialize
    // with 0x3FE0 entries, EnterTextureFile(0x2522D0), LoadTextureBlock(-1, readBuffer's)); the menu's data
    // (0x299688) and its fixed textures; "stayframe"'s texture kept (world.h: stayFrameTexture); the system window's
    // messages (0x1DA2350, systemMesEntry's); 0x1D243C0 = 0x1CF8B40; InitMenuSave(saveMenuMode, 1, the buffer).
    DC_FUNCTION(0x142b00, "InitSave__Fv", void, InitSave, ())
    {
        World &w = world();
        InitializeDataBuffer();
        SetDataBuffer(0x2ab030, 100000);
        SetPacketReadBuffer(10000, 100000);
        CTextureManager_Initialize(0x1c75870, 16352);
        CTextureManager_EnterTextureFile(0x1c75870, 0x2522d0);
        CTextureManager_LoadTextureBlock(0x1c75870, -1, w.readBuffer);
        LoadFileMenuData(0x299688, w.readBuffer);
        CTextureManager_EnterFixTextureZ(0x1c75870, w.readBuffer);
        w.stayFrameTexture = CTextureManager_GetTexture2(0x1c75870, 0x299698, -1);
        ClsMes_SetBuff_system(0x1da2350, w.systemMesEntry);
        editSystemMes().glyphBuf = 0x1cf8b40;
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
    DC_FUNCTION(0x142c90, "__as__13MAP_NPC_MODELFRC13MAP_NPC_MODEL", int, MAP_NPC_MODEL_assign, (Pointer<MAP_NPC_MODEL> self, Pointer<MAP_NPC_MODEL> a1))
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
        int i = a1.address + 4576;
        int i2 = self.address + 4576;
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
        int i4 = a1.address + 4832;
        int i5 = self.address + 4832;
        int i6 = 8;
        while (turn(true))
        {
            int n3 = *Pointer<uint32_t>(i4);
            int n4 = *Pointer<uint32_t>(i4 + 4);
            i4 += 8;
            i6--;
            *Pointer<uint32_t>(i5) = n3;
            *Pointer<uint32_t>(i5 + 4) = n4;
            i5 += 8;
            if (i6 <= 0)
            {
                self->word1320 = a1->word1320;
                return self.address;
            }
        }
    }

    // CCharacter::__as(const CCharacter &): it calls CObject::__as.
    DC_FUNCTION(0x142da0, "__as__10CCharacterFRC10CCharacter", int, CCharacter_assign, (Pointer<CCharacter> self, Pointer<CCharacter> a1))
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
        int i = a1.address + 220;
        int i2 = self.address + 220;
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
        int i4 = a1.address + 736;
        int i5 = self.address + 736;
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
        int i7 = a1.address + 864;
        int i8 = self.address + 864;
        int i9 = 4;
        do
        {
            Quad quad3 = *Pointer<Quad>(i7);
            Quad quad4 = *Pointer<Quad>(i7 + 16);
            i7 += 32;
            i9--;
            *Pointer<Quad>(i8) = quad3;
            *Pointer<Quad>(i8 + 16) = quad4;
            i8 += 32;
        } while (turn(i9 > 0));
        int i10 = a1.address + 992;
        int i11 = self.address + 992;
        int i12 = 4;
        do
        {
            int n3 = *Pointer<uint32_t>(i10);
            int n4 = *Pointer<uint32_t>(i10 + 4);
            i10 += 8;
            i12--;
            *Pointer<uint32_t>(i11) = n3;
            *Pointer<uint32_t>(i11 + 4) = n4;
            i11 += 8;
        } while (turn(i12 > 0));
        int i13 = a1.address + 1024;
        int i14 = self.address + 1024;
        int i15 = 4;
        do
        {
            int n5 = *Pointer<uint32_t>(i13);
            int n6 = *Pointer<uint32_t>(i13 + 4);
            i13 += 8;
            i15--;
            *Pointer<uint32_t>(i14) = n5;
            *Pointer<uint32_t>(i14 + 4) = n6;
            i14 += 8;
        } while (turn(i15 > 0));
        int i16 = a1.address + 1056;
        int i17 = self.address + 1056;
        int i18 = 128;
        do
        {
            int n7 = *Pointer<uint32_t>(i16);
            int n8 = *Pointer<uint32_t>(i16 + 4);
            i16 += 8;
            i18--;
            *Pointer<uint32_t>(i17) = n7;
            *Pointer<uint32_t>(i17 + 4) = n8;
            i17 += 8;
        } while (turn(i18 > 0));
        int i19 = a1.address + 2080;
        int i20 = self.address + 2080;
        int i21 = 128;
        do
        {
            int n9 = *Pointer<uint32_t>(i19);
            int n10 = *Pointer<uint32_t>(i19 + 4);
            i19 += 8;
            i21--;
            *Pointer<uint32_t>(i20) = n9;
            *Pointer<uint32_t>(i20 + 4) = n10;
            i20 += 8;
        } while (turn(i21 > 0));
        int i22 = a1.address + 3104;
        int i23 = self.address + 3104;
        int i24 = 4;
        do
        {
            int n11 = *Pointer<uint32_t>(i22);
            int n12 = *Pointer<uint32_t>(i22 + 4);
            i22 += 8;
            i24--;
            *Pointer<uint32_t>(i23) = n11;
            *Pointer<uint32_t>(i23 + 4) = n12;
            i23 += 8;
        } while (turn(i24 > 0));
        int i25 = a1.address + 3136;
        int i26 = self.address + 3136;
        int i27 = 4;
        do
        {
            int n13 = *Pointer<uint32_t>(i25);
            int n14 = *Pointer<uint32_t>(i25 + 4);
            i25 += 8;
            i27--;
            *Pointer<uint32_t>(i26) = n13;
            *Pointer<uint32_t>(i26 + 4) = n14;
            i26 += 8;
        } while (turn(i27 > 0));
        self->motionOverride = a1->motionOverride;
        self->motionFlags = a1->motionFlags;
        self->motionNo = a1->motionNo;
        self->wordC6C = a1->wordC6C;
        self->motionState = a1->motionState;
        self->cloths = a1->cloths;
        int i28 = a1.address + 3192;
        int i29 = self.address + 3192;
        int i30 = 4;
        do
        {
            int n15 = *Pointer<uint32_t>(i28);
            int n16 = *Pointer<uint32_t>(i28 + 4);
            i28 += 8;
            i30--;
            *Pointer<uint32_t>(i29) = n15;
            *Pointer<uint32_t>(i29 + 4) = n16;
            i29 += 8;
        } while (turn(i30 > 0));
        self->clothWind = a1->clothWind;
        self->lightDim = a1->lightDim;
        self->tintTarget = a1->tintTarget;
        int i31 = a1.address + 3248;
        int i32 = self.address + 3248;
        int i33 = 4;
        do
        {
            int n17 = *Pointer<uint32_t>(i31);
            int n18 = *Pointer<uint32_t>(i31 + 4);
            i31 += 8;
            i33--;
            *Pointer<uint32_t>(i32) = n17;
            *Pointer<uint32_t>(i32 + 4) = n18;
            i32 += 8;
        } while (turn(i33 > 0));
        Float tint = asFloat(a1->tint[1]);
        Float tint2 = asFloat(a1->tint[2]);
        Float tint3 = asFloat(a1->tint[3]);
        self->tint[0] = a1->tint[0];
        self->tint[1] = tint.bits;
        self->tint[2] = tint2.bits;
        self->tint[3] = tint3.bits;
        self->ambientAddR = a1->ambientAddR;
        self->ambientAddG = a1->ambientAddG;
        self->ambientAddB = a1->ambientAddB;
        self->ambientAlpha = a1->ambientAlpha;
        self->lightScale = a1->lightScale;
        self->wordCF4 = a1->wordCF4;
        self->wordCF8 = a1->wordCF8;
        self->lightScaleMin = a1->lightScaleMin;
        int i34 = a1.address + 3328;
        int i35 = self.address + 3328;
        int i36 = 12;
        do
        {
            int n19 = *Pointer<uint32_t>(i34);
            int n20 = *Pointer<uint32_t>(i34 + 4);
            i34 += 8;
            i36--;
            *Pointer<uint32_t>(i35) = n19;
            *Pointer<uint32_t>(i35 + 4) = n20;
            i35 += 8;
        } while (turn(i36 > 0));
        int i37 = a1.address + 3424;
        int i38 = self.address + 3424;
        int i39 = 15;
        do
        {
            int n21 = *Pointer<uint32_t>(i37);
            int n22 = *Pointer<uint32_t>(i37 + 4);
            i37 += 8;
            i39--;
            *Pointer<uint32_t>(i38) = n21;
            *Pointer<uint32_t>(i38 + 4) = n22;
            i38 += 8;
        } while (turn(i39 > 0));
        self->footSoundId = a1->footSoundId;
        self->footSoundOn = a1->footSoundOn;
        self->footSoundWait = a1->footSoundWait;
        self->eventsOn = a1->eventsOn;
        int i40 = a1.address + 3560;
        int i41 = self.address + 3560;
        int i42 = 80;
        do
        {
            int n23 = *Pointer<uint32_t>(i40);
            int n24 = *Pointer<uint32_t>(i40 + 4);
            i40 += 8;
            i42--;
            *Pointer<uint32_t>(i41) = n23;
            *Pointer<uint32_t>(i41 + 4) = n24;
            i41 += 8;
        } while (turn(i42 > 0));
        int i43 = a1.address + 4200;
        int i44 = self.address + 4200;
        int i45 = 40;
        while (turn(true))
        {
            int n25 = *Pointer<uint32_t>(i43);
            int n26 = *Pointer<uint32_t>(i43 + 4);
            i43 += 8;
            i45--;
            *Pointer<uint32_t>(i44) = n25;
            *Pointer<uint32_t>(i44 + 4) = n26;
            i44 += 8;
            if (i45 <= 0)
                return self.address;
        }
    }
}
