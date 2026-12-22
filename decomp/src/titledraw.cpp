// Five of the title overlay's draws (RollLight's and EffectAtraPrizum's below): the title menu's frame (DrawProcess:
// the camera, the mode's draw, the blink, the last frame over the screen), the title screen itself (DrawProcTitle: the
// spinning ring, the logo's two halves and "press start" fading in) and the light on Atla (AtraLight: a point light at
// the Atla frame, its strength by the camera's distance, its colour pulsing). The menu's shown flag, the blink and its
// first-call byte, the spin, the fade, its wait and the pulse left guest RAM for the native world (world.h:
// titleMenuShown, titleBlink..., titleSpin, titleStartAlpha, titleStartWait, atraLightPhase); RushInit sets most of
// them.
#include "dc/decomp/functions.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"
#include "dc/decomp/world.h"

#include "bozo/recomp.h"

#include <cstdint>
#include <initializer_list>
#include <utility>

namespace dc::game
{
    using namespace decomp;

    namespace
    {
        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
        constexpr uint32_t kTextures = 0x1c75870, kGetVif1Packet = 0x12e280, kGetTexture = 0x1312d0,
                           kSprite = 0x15c310, kReloadTexture = 0x133070;
        void rect(const Call &call, uint32_t at, uint32_t x, uint32_t y, uint32_t w, uint32_t h)
        {
            word(call, call.sp() + at) = x;
            word(call, call.sp() + at + 4) = y;
            word(call, call.sp() + at + 8) = w;
            word(call, call.sp() + at + 12) = h;
        }
    }

    // void AtraLight(): from 40 on the title's clock (0x1DF2530), the frame named 0x1DE0498 in the model at
    // 0x1DF22FC: its world position (from its matrix's translation) less the camera's (titleCamera, from 0x1DEFF9C,
    // its position at + 0x220), 12 higher; the light's direction is that, normalized and scaled by 500 / d^2 (d at
    // least 10), set into the point light (0x251B80) with a colour of (0.836, 0.977, 0.660, 0.5) x the pulse, which
    // rises by 2 a frame; then MGSetPLight.
    DC_OVERLAY_ROUTINE(title, 0x1dcd1d0, "AtraLight__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1dcd220: goto found;
        case 0x1dcd23c: goto copied;
        case 0x1dcd268: goto positioned;
        case 0x1dcd288: goto camera;
        case 0x1dcd2f4: goto toDouble;
        case 0x1dcd300: goto root;
        case 0x1dcd30c: goto distance;
        case 0x1dcd360: goto normalized;
        case 0x1dcd440: goto out;
        default: break;
        }
        call.open(0xc0, saves);
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[1].ud[0] = 0x1df0000;
        f[1] = opChara(call.ram, 2).motionFrame;
        r[3].ud[0] = 0x42200000;
        f[0] = 0x42200000; // 40
        call.leaveCondition(bozo::ps2f::lt(f[1], f[0]));
        if (bozo::ps2f::lt(f[1], f[0]))
            goto out;
        r[1].ud[0] = 0x1df0000;
        r[4].ud[0] = sx(opChara(call.ram, 2).rootFrame);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = sx(0x1de0498);
        if (call.callGuest(8, 0x128700, 0x1dcd220)) // CFrame::SearchFrame
            return;
    found:
        r[16] = r[2];
        if (r[16].ud[0] == 0)
            goto out;
        r[4].ud[0] = sx(call.sp() + 0x80);
        r[5].ud[0] = sx(r[16].uw[0] + 0x1d0);
        if (call.callGuest(8, 0x121840, 0x1dcd23c)) // sceVu0CopyMatrix
            return;
    copied:
        for (uint32_t i = 0; i < 12; i += 4)
        {
            f[0] = word(call, call.sp() + 0xb0 + i);
            word(call, call.sp() + 0x40 + i) = f[0];
        }
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x70);
        r[6].ud[0] = sx(call.sp() + 0x40);
        if (call.callGuest(8, 0x128d60, 0x1dcd268)) // CFrame::GetWorldPosition
            return;
    positioned:
        r[1].ud[0] = 0x1df0000;
        world().titleCamera = opChara(call.ram, 0).rootFrame;
        r[2].ud[0] = sx(world().titleCamera);
        r[4].ud[0] = sx(call.sp() + 0x50);
        r[5].ud[0] = sx(r[2].uw[0] + 0x220);
        if (call.callGuest(8, 0x121830, 0x1dcd288)) // sceVu0CopyVector
            return;
    camera:
        DC_MEMBER(FVector, x, call.ram, call.sp() + 0x60) = bozo::fsub(call.ctx, DC_MEMBER(FVector, x, call.ram, call.sp() + 0x70), DC_MEMBER(FVector, x, call.ram, call.sp() + 0x50));
        r[2].ud[0] = 0x41400000;
        f[0] = 0x41400000; // 12
        f[0] = bozo::fsub(call.ctx, bozo::fsub(call.ctx, DC_MEMBER(FVector, y, call.ram, call.sp() + 0x74), DC_MEMBER(FVector, y, call.ram, call.sp() + 0x54)), f[0]);
        r[16].ud[0] = sx(call.sp() + 0x64);
        DC_MEMBER(FVector, y, call.ram, r[16].uw[0]) = f[0];
        r[17].ud[0] = sx(call.sp() + 0x68);
        DC_MEMBER(FVector, z, call.ram, r[17].uw[0]) = bozo::fsub(call.ctx, DC_MEMBER(FVector, z, call.ram, call.sp() + 0x78), DC_MEMBER(FVector, z, call.ram, call.sp() + 0x58));
        f[0] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x60);
        f[1] = bozo::fmul(call.ctx, f[0], f[0]);
        f[0] = DC_MEMBER(FVector, y, call.ram, r[16].uw[0]);
        f[0] = bozo::fmul(call.ctx, f[0], f[0]);
        call.ctx->facc = bozo::fadd(call.ctx, f[1], f[0]);
        f[0] = DC_MEMBER(FVector, z, call.ram, r[17].uw[0]);
        f[12] = bozo::fmadd(call.ctx, call.ctx->facc, f[0], f[0]);
        if (call.callGuest(8, 0x111240, 0x1dcd2f4)) // fptodp
            return;
    toDouble:
        r[4] = r[2];
        if (call.callGuest(8, 0x11db30, 0x1dcd300)) // sqrt
            return;
    root:
        r[4] = r[2];
        if (call.callGuest(8, 0x110648, 0x1dcd30c)) // dptofp
            return;
    distance:
        r[2].ud[0] = 0x41200000;
        f[1] = 0x41200000; // 10
        call.leaveCondition(bozo::ps2f::le(f[0], f[1]));
        if (bozo::ps2f::le(f[0], f[1]))
            f[0] = f[1];
        f[1] = bozo::fmul(call.ctx, f[0], f[0]);
        r[2].ud[0] = 0x42c80000;
        f[0] = 0x42c80000; // 100
        f[1] = bozo::fdiv(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x40a00000;
        f[0] = 0x40a00000; // 5
        f[20] = bozo::fmul(call.ctx, f[0], f[1]);
        r[4].ud[0] = sx(call.sp() + 0x60);
        r[5] = r[4];
        if (call.callGuest(8, 0x121648, 0x1dcd360)) // sceVu0Normalize
            return;
    normalized:
        for (const uint32_t a : {call.sp() + 0x60, r[16].uw[0], r[17].uw[0]})
        {
            f[0] = bozo::fmul(call.ctx, word(call, a), f[20]);
            word(call, a) = f[0];
        }
        DC_MEMBER(FVector, w, call.ram, call.sp() + 0x6c) = 0;
        r[1].ud[0] = 0x250000;
        titleLightMatrix(call.ram).m03 = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x60);
        titleLightMatrix(call.ram).m13 = DC_MEMBER(FVector, y, call.ram, r[16].uw[0]);
        f[0] = DC_MEMBER(FVector, z, call.ram, r[17].uw[0]);
        titleLightMatrix(call.ram).m23 = f[0];
        titleLightMatrix(call.ram).m33 = 0;
        f[1] = w.atraLightPhase;
        for (const auto [scale, at] : {std::pair{0x3f560000u, 0x251bf0u}, {0x3f7a0000u, 0x251bf4u},
                                       {0x3f290000u, 0x251bf8u}, {0x3f000000u, 0x251bfcu}})
        {
            r[2].ud[0] = scale;
            f[0] = scale;
            f[0] = bozo::fmul(call.ctx, f[0], f[1]);
            word(call, at) = f[0];
        }
        r[2].ud[0] = 0x40000000;
        f[0] = 0x40000000; // 2
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        w.atraLightPhase = f[0];
        r[2].ud[0] = 0x250000;
        r[4].ud[0] = sx(0x251b80);
        r[5].ud[0] = sx(0x251bc0);
        if (call.callGuest(8, 0x12dc20, 0x1dcd440)) // MGSetPLight
            return;
    out:
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0xc0, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dcd1d0, 0x1dcd220, 0x1dcd23c, 0x1dcd268, 0x1dcd288, 0x1dcd2f4, 0x1dcd300, 0x1dcd30c,
                       0x1dcd360, 0x1dcd440);

    // void DrawProcTitle(): the textures reloaded (ReloadTexture(packet 0, 1)); the ring (0x1DE0BD8), its 768 x 768
    // centred at (320, 224), at 384 x 384, turned by the spin, which steps back by gp - 0x7E0C (0.0005) a frame; the
    // logo (0x1DE0BE0) in two halves, (0, 0) 288 x 160 at (0, 80) and (288, 49) 64 x 160 at (288, 129), alpha 128;
    // "press start", (0, 208) 640 x 48 at (0, 366), at the fade's alpha, which rises by 1 every 60 frames to 128; the
    // textures reloaded again (22); DepthOfField(0x1DDBAB0's 3 floats, 3, 32, 0).
    DC_OVERLAY_FUNCTION(title, 0x1dd1800, "DrawProcTitle__Fv", void, DrawProcTitle, ())
    {
        Frame<0xb0> frame;
        World &w = world();
        CTextureManager_ReloadTexture(kTextures, 0, 1);
        *Pointer<uint32_t>(frame + 0x30) = 0;
        *Pointer<uint32_t>(frame + 0x34) = 0;
        *Pointer<uint32_t>(frame + 0x38) = 768;
        *Pointer<uint32_t>(frame + 0x3c) = 768;
        *Pointer<uint32_t>(frame + 0x20) = 320;
        *Pointer<uint32_t>(frame + 0x24) = 224;
        *Pointer<uint32_t>(frame + 0x28) = 768;
        *Pointer<uint32_t>(frame + 0x2c) = 768;
        int vif1Packet = GetVif1Packet();
        int texture2 = CTextureManager_GetTexture2(kTextures, 0x1de0bd8, -1);
        set2DSprite5(vif1Packet, texture2, frame + 0x20, frame + 0x30, 384, 384, asFloat(w.titleSpin));
        w.titleSpin = (asFloat(w.titleSpin) - asFloat(*Pointer<uint32_t>(0x2a19e4))).bits;
        *Pointer<uint32_t>(frame + 0x50) = 0;
        *Pointer<uint32_t>(frame + 0x54) = 0;
        *Pointer<uint32_t>(frame + 0x58) = 288;
        *Pointer<uint32_t>(frame + 0x5c) = 160;
        *Pointer<uint32_t>(frame + 0x40) = 0;
        *Pointer<uint32_t>(frame + 0x44) = 80;
        *Pointer<uint32_t>(frame + 0x48) = 288;
        *Pointer<uint32_t>(frame + 0x4c) = 160;
        int vif1Packet2 = GetVif1Packet();
        set2DSprite3(vif1Packet2, CTextureManager_GetTexture2(kTextures, 0x1de0be0, -1), frame + 0x40, frame + 0x50, 128);
        *Pointer<uint32_t>(frame + 0x70) = 288;
        *Pointer<uint32_t>(frame + 0x74) = 49;
        *Pointer<uint32_t>(frame + 0x78) = 352;
        *Pointer<uint32_t>(frame + 0x7c) = 160;
        *Pointer<uint32_t>(frame + 0x60) = 288;
        *Pointer<uint32_t>(frame + 0x64) = 129;
        *Pointer<uint32_t>(frame + 0x68) = 352;
        *Pointer<uint32_t>(frame + 0x6c) = 160;
        int vif1Packet3 = GetVif1Packet();
        set2DSprite3(vif1Packet3, CTextureManager_GetTexture2(kTextures, 0x1de0be0, -1), frame + 0x60, frame + 0x70, 128);
        *Pointer<uint32_t>(frame + 0x90) = 0;
        *Pointer<uint32_t>(frame + 0x94) = 208;
        *Pointer<uint32_t>(frame + 0x98) = 640;
        *Pointer<uint32_t>(frame + 0x9c) = 48;
        *Pointer<uint32_t>(frame + 0x80) = 0;
        *Pointer<uint32_t>(frame + 0x84) = 366;
        *Pointer<uint32_t>(frame + 0x88) = 640;
        *Pointer<uint32_t>(frame + 0x8c) = 48;
        int vif1Packet4 = GetVif1Packet();
        int texture22 = CTextureManager_GetTexture2(kTextures, 0x1de0be0, -1);
        set2DSprite3(vif1Packet4, texture22, frame + 0x80, frame + 0x90, uint8_t(w.titleStartAlpha));
        w.titleStartWait++;
        if (int(w.titleStartWait) >= 60)
        {
            w.titleStartAlpha++;
            if (int(w.titleStartAlpha) >= 128)
                w.titleStartAlpha = 128;
        }
        CTextureManager_ReloadTexture(kTextures, 0, 22);
        int n = frame + 0xa0;
        Float f = asFloat(*Pointer<uint32_t>(0x1ddbab8));
        *Pointer<uint64_t>(n) = *Pointer<uint64_t>(0x1ddbab0);
        *Pointer<uint32_t>(n + 8) = f.bits;
        DepthOfField(n, 3, 32, 0);
    }
    // void DrawProcess() (0x1DC9E70, the title menu's): nothing once the fade (0x1E2E970) is at 128 (_dpfeq on its
    // rate as a double). The camera (0x1E2E680): its position and matrix, the sound's listener, a step, the view
    // matrix set. Then the mode's draw (0x1E2E9D8 below 10, the jump table at 0x1DDFF30): DrawProcA..I or
    // DrawProcTitle. Unless the mode is 9: with the menu shown, "press start"'s blink (0x1DDFF28, (0, 0) 256 x 32 at
    // (192, 360)) at its alpha, which steps by 2 (mod 128); the pad's 0xF0 buttons show or hide it, the blink back
    // to 0 when hidden. Last the frame before (MGGetFBuffBackTex: a GS TEX0 word the port gives as the same identity,
    // runtime/dc_native.cpp, no GS), as a CTexture, drawn over the screen, (0, 0) 640 x 448 from 640 x 224, alpha
    // 0x23. A VIF1 packet's end (sceVif1Pk*) after the view matrix is never run (its jump skips it), kept only for
    // the resumes: the port retires those builders, so reaching one throws.
    DC_OVERLAY_ROUTINE(title, 0x1dc9e70, "DrawProcess__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        constexpr uint32_t kCamera = 0x1e2e680;
        // The modes' draws and their return sites.
        static constexpr uint32_t kDraws[10][2] = {
            {0x1dcbd90, 0x1dc9f8c}, {0x1dccd20, 0x1dc9f9c}, {0x1dcdae0, 0x1dc9fac}, {0x1dce480, 0x1dc9fbc},
            {0x1dcebe0, 0x1dc9fcc}, {0x1dcf4a0, 0x1dc9fdc}, {0x1dcfcf0, 0x1dc9fec}, {0x1dd08e0, 0x1dc9ffc},
            {0x1dd14c0, 0x1dca00c}, {0x1dd1800, 0x1dca01c}};
        uint32_t n = 0; // the mode's draw: the table's target 0x1DC9F84 + 16 n
        switch (call.from)
        {
        case 0x1dc9f84: case 0x1dc9f94: case 0x1dc9fa4: case 0x1dc9fb4: case 0x1dc9fc4: case 0x1dc9fd4:
        case 0x1dc9fe4: case 0x1dc9ff4: case 0x1dca004: case 0x1dca014:
            n = (call.from - 0x1dc9f84) / 16;
            goto draw;
        case 0x1dc9e8c: goto rate;
        case 0x1dc9e98: goto rateDouble;
        case 0x1dc9eac: goto compared;
        case 0x1dc9ec8: goto position;
        case 0x1dc9ed8: goto listener;
        case 0x1dc9eec: goto matrix;
        case 0x1dc9f00: goto stepped;
        case 0x1dc9f0c: goto unit;
        case 0x1dc9f20: goto multiplied;
        case 0x1dc9f30: goto viewed;
        case 0x1dc9f48: goto dead2;
        case 0x1dc9f54: goto mode;
        case 0x1dc9f8c: case 0x1dc9f9c: case 0x1dc9fac: case 0x1dc9fbc: case 0x1dc9fcc: case 0x1dc9fdc:
        case 0x1dc9fec: case 0x1dc9ffc: case 0x1dca00c: case 0x1dca01c: goto drawn;
        case 0x1dca06c: goto reloaded;
        case 0x1dca0a4: goto blinkPacket;
        case 0x1dca0c4: goto blinkTexture;
        case 0x1dca0e0: goto blinked;
        case 0x1dca104: goto keyed;
        case 0x1dca134: goto backTex;
        case 0x1dca140: goto constructed;
        case 0x1dca1a0: goto out;
        default: break;
        }
        call.open(0x190, saves);
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = sx(0x1e2e970);
        if (call.callGuest(8, 0x1dad240, 0x1dc9e8c)) // CDispFade::GetRate
            return;
    rate:
        call.ctx->fu[12] = call.ctx->fu[0];
        if (call.callGuest(8, 0x111240, 0x1dc9e98)) // fptodp
            return;
    rateDouble:
        r[3].ud[0] = 0x40600000;
        r[4].ud[0] = r[3].ud[0] << 32; // 128.0
        r[5] = r[2];
        if (call.callGuest(8, 0x1000c0, 0x1dc9eac)) // _dpfeq
            return;
    compared:
        if (r[2].ud[0] != 0)
            goto out;
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = sx(kCamera);
        r[5].ud[0] = sx(call.sp() + 0x20);
        if (call.callGuest(8, 0x124670, 0x1dc9ec8)) // CCamera::GetPos
            return;
    position:
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = sx(kCamera);
        if (call.callGuest(8, 0x1596f0, 0x1dc9ed8)) // SndSetCamera
            return;
    listener:
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = sx(kCamera);
        r[5].ud[0] = sx(call.sp() + 0x30);
        if (call.callGuest(8, 0x1243e0, 0x1dc9eec)) // CCamera::GetCameraMatrix
            return;
    matrix:
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = sx(kCamera);
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x1247d0, 0x1dc9f00)) // CCameraFollow::Step
            return;
    stepped:
        r[4].ud[0] = sx(call.sp() + 0xb0);
        if (call.callGuest(8, 0x1218a8, 0x1dc9f0c)) // sceVu0UnitMatrix
            return;
    unit:
        r[4].ud[0] = sx(call.sp() + 0x70);
        r[5].ud[0] = sx(call.sp() + 0xb0);
        r[6].ud[0] = sx(call.sp() + 0x30);
        if (call.callGuest(8, 0x1215b8, 0x1dc9f20)) // sceVu0MulMatrix
            return;
    multiplied:
        r[4].ud[0] = sx(call.sp() + 0x70);
        r[5].ud[0] = sx(call.sp() + 0x20);
        if (call.callGuest(8, 0x12dfa0, 0x1dc9f30)) // MGSetViewMatrix
            return;
    viewed:
        goto mode;
        // Never run (the jump above skips it): a VIF1 packet's end (sceVif1Pk*, which the port retires: reaching one
        // throws), kept only for the resumes.
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        r[6] = {};
        if (call.callGuest(8, 0x120d70, 0x1dc9f48))
            return;
    dead2:
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        if (call.callGuest(8, 0x120c28, 0x1dc9f54)) // sceVif1PkTerminate
            return;
    mode:
        r[1].ud[0] = 0x1e30000;
        r[4].ud[0] = sx(titleScript(call.ram).act);
        r[1].ud[0] = r[4].ud[0] < 10 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto drawn;
        {
            r[2].ud[0] = 0x1de0000;
            r[3].ud[0] = sx(0x1ddff30);
            r[2].ud[0] = sx(word(call, (r[4].uw[0] << 2) + r[3].uw[0]));
            const uint32_t target = r[2].uw[0];
            if (call.checkpoint(8, target))
                return;
            if (call.jump(target))
                return;
            // The table is the overlay's own: its targets are 0x1DC9F84 + 16 n, each calling the n-th draw.
            n = (target - 0x1dc9f84) / 16;
            if (target < 0x1dc9f84 || n >= 10 || (target - 0x1dc9f84) % 16 != 0)
                goto drawn;
        }
    draw:
        if (call.callGuest(8, kDraws[n][0], kDraws[n][1]))
            return;
    drawn:
        r[1].ud[0] = 0x1e30000;
        r[3].ud[0] = sx(titleScript(call.ram).act);
        r[2].ud[0] = 9;
        if (r[3].ud[0] != r[2].ud[0])
        {
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(w.titleBlinkStarted)));
            if (r[2].ud[0] == 0)
            {
                w.titleBlink = 0;
                r[2].ud[0] = 1;
                w.titleBlinkStarted = 1;
            }
            r[2].ud[0] = sx(w.titleMenuShown);
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = sx(kTextures);
                r[5].ud[0] = 0;
                r[6].ud[0] = 0x14;
                if (call.callGuest(8, kReloadTexture, 0x1dca06c))
                    return;
            reloaded:
                rect(call, 0x150, 0, 0, 0x100, 0x20);
                r[4].ud[0] = 0x100;
                r[3].ud[0] = 0x20;
                rect(call, 0x140, 0xc0, 0x168, 0x100, 0x20);
                r[2].ud[0] = 0x168;
                if (call.callGuest(8, kGetVif1Packet, 0x1dca0a4))
                    return;
            blinkPacket:
                r[16] = r[2];
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = sx(kTextures);
                r[2].ud[0] = 0x1de0000;
                r[5].ud[0] = sx(0x1ddff28);
                r[6].ud[0] = sx(0xffffffffu);
                if (call.callGuest(8, kGetTexture, 0x1dca0c4))
                    return;
            blinkTexture:
                r[8].ud[0] = static_cast<uint8_t>(w.titleBlink);
                r[4] = r[16];
                r[5] = r[2];
                r[6].ud[0] = sx(call.sp() + 0x140);
                r[7].ud[0] = sx(call.sp() + 0x150);
                if (call.callGuest(8, kSprite, 0x1dca0e0))
                    return;
            blinked:
                r[2].ud[0] = sx(w.titleBlink + 2) & 0x7f;
                w.titleBlink = r[2].uw[0];
            }
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = sx(0x1cbc540);
            r[5].ud[0] = 0xf0;
            if (call.callGuest(8, 0x12b870, 0x1dca104)) // CGamePad::Down
                return;
        keyed:
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = sx(w.titleMenuShown) ^ 1;
                w.titleMenuShown = r[2].uw[0];
            }
            r[2].ud[0] = sx(w.titleMenuShown);
            if (r[2].ud[0] == 0)
                w.titleBlink = 0;
        }
        r[4].ud[0] = sx(call.sp() + 0x188);
        if (call.callGuest(8, 0x12f1a0, 0x1dca134)) // MGGetFBuffBackTex
            return;
    backTex:
        r[4].ud[0] = sx(call.sp() + 0xf0);
        if (call.callGuest(8, 0x130ef0, 0x1dca140)) // CTexture::CTexture
            return;
    constructed:
        r[2].ud[0] = sx(call.sp() + 0x188);
        r[2].ud[0] = *Ptr<uint64_t>{call.ram, r[2].uw[0]};
        *Ptr<uint64_t>{call.ram, call.sp() + 0x118} = r[2].ud[0];
        rect(call, 0x170, 0, 0, 0x280, 0xe0);
        r[3].ud[0] = 0x280;
        rect(call, 0x160, 0, 0, 0x280, 0x1c0);
        r[2].ud[0] = 0x1c0;
        r[4].ud[0] = 0;
        r[5].ud[0] = sx(call.sp() + 0xf0);
        r[6].ud[0] = sx(call.sp() + 0x160);
        r[7].ud[0] = sx(call.sp() + 0x170);
        r[8].ud[0] = 0x80;
        r[9] = r[8];
        r[10] = r[8];
        r[11].ud[0] = 0x23;
        if (call.callGuest(8, 0x15c630, 0x1dca1a0)) // set2DSprite(..., Uc, Uc, Uc, Uc)
            return;
    out:
        call.close(0x190, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dc9e70, 0x1dc9e8c, 0x1dc9e98, 0x1dc9eac, 0x1dc9ec8, 0x1dc9ed8, 0x1dc9eec, 0x1dc9f00,
                       0x1dc9f0c, 0x1dc9f20, 0x1dc9f30, 0x1dc9f48, 0x1dc9f54, 0x1dc9f84, 0x1dc9f94, 0x1dc9fa4,
                       0x1dc9fb4, 0x1dc9fc4, 0x1dc9fd4, 0x1dc9fe4, 0x1dc9ff4, 0x1dca004, 0x1dca014, 0x1dc9f8c,
                       0x1dc9f9c, 0x1dc9fac, 0x1dc9fbc, 0x1dc9fcc, 0x1dc9fdc, 0x1dc9fec, 0x1dc9ffc, 0x1dca00c,
                       0x1dca01c, 0x1dca06c,
                       0x1dca0a4, 0x1dca0c4, 0x1dca0e0, 0x1dca104, 0x1dca134, 0x1dca140, 0x1dca1a0);

    // void RollLight(float *at): on the title's steps 111..113 (0x1DE1B00), a light from a frame's world matrix (step
    // 111: the frame named at 0x1DDFE18 in the character model gp - 0x67FC picks; else the one named at 0x1DDFE10 in
    // the model at 0x1DFC22C). Steps 111 and 112: its direction is the frame's position, x and z less `at`'s,
    // normalized, colour 255. Step 113: a light rolling round the frame, its angle (from 0 on the first call) up 0.03
    // a frame and wrapped past pi; its direction (x + 25 sin a less `at`'s, y + 5, z + 25 cos a less `at`'s, in
    // doubles as the original's soft double library), colour 128. Copied into the light matrices (0x251B80,
    // 0x251BC0), the direction put in and MGSetPLight. The angle and its first-call byte left guest RAM for the native
    // world (world.h: rollLight...).
    DC_OVERLAY_FUNCTION(title, 0x1dc68f0, "RollLight__FPf", void, RollLight, (int at2))
    {
        Frame<0x110> frame;
        World &w = world();
        int step = opScript().step;
        if (step < 111)
            return;
        if (step >= 114)
            return;
        int frame2;
        if (step == 111)
            frame2 = CFrame_SearchFrame(Member(CCharacter, rootFrame, uint32_t(w.opDancerScene * 4528 + 0x1e0998c)), 0x1ddfe18);
        else
            frame2 = CFrame_SearchFrame(opChara(g_machine.ram, 11).rootFrame, 0x1ddfe10);
        CFrame_GetLWMatrix(frame2, frame + 0x40);
        int step2 = opScript().step;
        if (step2 != 113)
        {
            if (step2 == 112 || step2 == 111)
            {
                *Pointer<uint32_t>(frame + 0x100) = (asFloat(*Pointer<uint32_t>(frame + 0x70)) - asFloat(*Pointer<uint32_t>(at2))).bits;
                int n = frame + 0x104;
                *Pointer<uint32_t>(n) = *Pointer<uint32_t>(frame + 0x74);
                int n2 = frame + 0x108;
                *Pointer<uint32_t>(n2) = (asFloat(*Pointer<uint32_t>(frame + 0x78)) - asFloat(*Pointer<uint32_t>(at2 + 8))).bits;
                int n3 = frame + 0x100;
                sceVu0Normalize(n3, n3);
                sceVu0CopyMatrix(frame + 0x80, 0x251b80);
                sceVu0CopyMatrix(frame + 0xc0, 0x251bc0);
                *Pointer<uint32_t>(frame + 0x84) = *Pointer<uint32_t>(frame + 0x100);
                *Pointer<uint32_t>(frame + 0x94) = *Pointer<uint32_t>(n);
                *Pointer<uint32_t>(frame + 0xa4) = *Pointer<uint32_t>(n2);
                *Pointer<uint32_t>(frame + 0xd0) = 0x437f0000;
                *Pointer<uint32_t>(frame + 0xd4) = 0x437f0000;
                *Pointer<uint32_t>(frame + 0xd8) = 0x437f0000;
            }
        }
        else
        {
            if (!w.rollLightStarted)
            {
                w.rollLightAngle = 0;
                w.rollLightStarted = 1;
            }
            Float f = asFloat(w.rollLightAngle) + asFloat(*Pointer<uint32_t>(0x2a19e0));
            w.rollLightAngle = f.bits;
            if (f > asFloat(*Pointer<uint32_t>(0x2a1bf8)))
                w.rollLightAngle = (asFloat(w.rollLightAngle) - asFloat(*Pointer<uint32_t>(0x2a1bb4))).bits;
            uint64_t dpmul2 = dpmul(0x4039000000000000, sin(fptodp(asFloat(w.rollLightAngle))));
            uint64_t dpadd2 = dpadd(fptodp(asFloat(*Pointer<uint32_t>(frame + 0x70))), dpmul2);
            *Pointer<uint32_t>(frame + 0x100) = dptofp(dpsub(dpadd2, fptodp(asFloat(*Pointer<uint32_t>(at2))))).bits;
            Float dptofp2 = dptofp(dpadd(0x4014000000000000, fptodp(asFloat(*Pointer<uint32_t>(frame + 0x74)))));
            int n4 = frame + 0x104;
            *Pointer<uint32_t>(n4) = dptofp2.bits;
            uint64_t dpmul3 = dpmul(0x4039000000000000, cos(fptodp(asFloat(w.rollLightAngle))));
            uint64_t dpadd3 = dpadd(fptodp(asFloat(*Pointer<uint32_t>(frame + 0x78))), dpmul3);
            Float dptofp3 = dptofp(dpsub(dpadd3, fptodp(asFloat(*Pointer<uint32_t>(at2 + 8)))));
            int n5 = frame + 0x108;
            *Pointer<uint32_t>(n5) = dptofp3.bits;
            int n6 = frame + 0x100;
            sceVu0Normalize(n6, n6);
            sceVu0CopyMatrix(frame + 0x80, 0x251b80);
            sceVu0CopyMatrix(frame + 0xc0, 0x251bc0);
            *Pointer<uint32_t>(frame + 0x84) = *Pointer<uint32_t>(frame + 0x100);
            *Pointer<uint32_t>(frame + 0x94) = *Pointer<uint32_t>(n4);
            *Pointer<uint32_t>(frame + 0xa4) = *Pointer<uint32_t>(n5);
            *Pointer<uint32_t>(frame + 0xd0) = 0x43000000;
            *Pointer<uint32_t>(frame + 0xd4) = 0x43000000;
            *Pointer<uint32_t>(frame + 0xd8) = 0x43000000;
        }
        MGSetPLight(frame + 0x80, frame + 0xc0);
    }

    // void EffectAtraPrizum(): while the title shows Atla's prism (0x1DE1D6C), two angles (each from 0 on its first
    // call) turn 0.01 a frame, one up and one down, wrapped past pi, unless paused (opPause); the ambient light
    // at alpha 32, the alpha blend (gp - 0x7408's, its fields set: 3, 2, 3, 1) through setAlphaFlag, the textures sent
    // again. In the step 112 (0x70) the prism's frame (named at 0x1DDFE10 in the model at 0x1DFC22C) is drawn twice
    // as the character at 0x1E2D2E0 (stepped unless paused), turned by each angle about y; then the Seirei King
    // (0x1E2E490: stepped unless paused, drawn at alpha gp - 0x7D64's, and its second draw at the camera's position),
    // the blend and the ambient light back. The angles and their first-call bytes left guest RAM for the native world
    // (world.h: prizum...). GS: the blend goes through setAlphaFlag's GS alpha register value and ReloadTexture's
    // packet, as the original's; the port takes both natively.
    DC_OVERLAY_FUNCTION(title, 0x1dc6540, "EffectAtraPrizum__Fv", void, EffectAtraPrizum, ())
    {
        Frame<0xf0> frame;
        World &w = world();
        if (!opScript().actors[11].on)
            return;
        if (!w.prizumStarted1)
        {
            w.prizumAngle1 = 0;
            w.prizumStarted1 = 1;
        }
        if (!w.prizumStarted2)
        {
            w.prizumAngle2 = 0;
            w.prizumStarted2 = 1;
        }
        if (!w.opPause)
        {
            Float f = asFloat(w.prizumAngle1) + asFloat(*Pointer<uint32_t>(0x2a1bfc));
            w.prizumAngle1 = f.bits;
            if (f > asFloat(*Pointer<uint32_t>(0x2a1c00)))
                w.prizumAngle1 = (asFloat(w.prizumAngle1) - asFloat(*Pointer<uint32_t>(0x2a1bb4))).bits;
            Float f2 = asFloat(w.prizumAngle2) - asFloat(*Pointer<uint32_t>(0x2a1c04));
            w.prizumAngle2 = f2.bits;
            if (f2 < asFloat(*Pointer<uint32_t>(0x2a1c08)))
                w.prizumAngle2 = (asFloat(w.prizumAngle2) + asFloat(*Pointer<uint32_t>(0x2a1c0c))).bits;
        }
        sceVu0CopyVector(frame + 0x70, 2432000);
        Member(FVector, w, frame + 0x7c) = Float(32.0f).bits;
        MGSetAmbient(frame + 0x70);
        Pointer<GsAlphaReg> gsAlphaReg(frame + 0xe8);
        gsAlphaReg->value = *Pointer<uint64_t>(0x2a23e8);
        *Pointer<uint8_t>(frame + 0xe8) = (*Pointer<uint8_t>(frame + 0xe8) & -4) | 3;
        *Pointer<uint8_t>(frame + 0xe8) = (*Pointer<uint8_t>(frame + 0xe8) & -13) | 8;
        *Pointer<uint8_t>(frame + 0xe8) = (*Pointer<uint8_t>(frame + 0xe8) & -49) | 48;
        *Pointer<uint8_t>(frame + 0xe8) = (*Pointer<uint8_t>(frame + 0xe8) & -193) | 64;
        setAlphaFlag(0, gsAlphaReg);
        CTextureManager_ReloadTexture(0x1c75870, 0, 4);
        int frame2 = CFrame_SearchFrame(opChara(g_machine.ram, 11).rootFrame, 0x1ddfe10);
        if (frame2)
        {
            CFrame_GetLWMatrix(frame2, frame + 0x30);
            if (opScript().step == 112)
            {
                int n = frame + 0x60;
                sceVu0CopyVector(frame + 0x80, n);
                sceVu0UnitMatrix(frame + 0x90);
                int n2 = frame + 0x90;
                sceVu0RotMatrixY(n2, n2, asFloat(w.prizumAngle1));
                int n3 = frame + 0x30;
                sceVu0MulMatrix(n3, n3, frame + 0x90);
                sceVu0CopyVector(n, frame + 0x80);
                CFrame_SetTransMatrix(titleEffect().rootFrame, frame + 0x30);
                titleEffect().motionNo = 0;
                titleEffect().motionFlags = 0;
                titleEffect().motionOverride = Float(-1.0f).bits;
                if (!w.opPause)
                    CCharacter_Step(0x1e2d2e0);
                CCharacter_Draw(0x1e2d2e0);
                CFrame_GetLWMatrix(frame2, frame + 0x30);
                sceVu0CopyVector(frame + 0x80, n);
                sceVu0UnitMatrix(frame + 0x90);
                int n4 = frame + 0x90;
                sceVu0RotMatrixY(n4, n4, asFloat(w.prizumAngle2));
                int n5 = frame + 0x30;
                sceVu0MulMatrix(n5, n5, frame + 0x90);
                sceVu0CopyVector(n, frame + 0x80);
                CFrame_SetTransMatrix(titleEffect().rootFrame, frame + 0x30);
                MGDraw(titleEffect().rootFrame);
            }
        }
        if (!w.opPause)
            CSeireiKing_Step(0x1e2e490);
        int n6 = frame + 0x60;
        CSeireiKing_Draw(0x1e2e490, n6, asFloat(*Pointer<uint32_t>(0x2a1a8c)), 1);
        sceVu0CopyVector(frame + 0xd0, w.opBScene + 544);
        CSeireiKing_Draw2(0x1e2e490, 0x1e095e0, n6, frame + 0xd0);
        setAlphaFlag(0, 0x2a23e8);
        MGSetAmbient(2432000);
    }
}
