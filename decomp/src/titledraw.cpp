// Five of the title overlay's draws (RollLight's and EffectAtraPrizum's below): the title menu's frame (DrawProcess:
// the camera, the mode's draw, the blink, the last frame over the screen), the title screen itself (DrawProcTitle: the
// spinning ring, the logo's two halves and "press start" fading in) and the light on Atla (AtraLight: a point light at
// the Atla frame, its strength by the camera's distance, its colour pulsing). The menu's shown flag, the blink and its
// first-call byte, the spin, the fade, its wait and the pulse left guest RAM for the native world (world.h:
// titleMenuShown, titleBlink..., titleSpin, titleStartAlpha, titleStartWait, atraLightPhase); RushInit sets most of
// them.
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
        word(call, call.sp()) = f[20];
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
        r[2].ud[0] = sx(opChara(call.ram, 0).rootFrame);
        world().titleCamera = r[2].uw[0];
        r[2].ud[0] = sx(world().titleCamera);
        r[4].ud[0] = sx(call.sp() + 0x50);
        r[5].ud[0] = sx(r[2].uw[0] + 0x220);
        if (call.callGuest(8, 0x121830, 0x1dcd288)) // sceVu0CopyVector
            return;
    camera:
        f[1] = word(call, call.sp() + 0x70);
        f[0] = word(call, call.sp() + 0x50);
        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
        word(call, call.sp() + 0x60) = f[0];
        f[1] = word(call, call.sp() + 0x74);
        f[0] = word(call, call.sp() + 0x54);
        f[1] = bozo::fsub(call.ctx, f[1], f[0]);
        r[2].ud[0] = 0x41400000;
        f[0] = 0x41400000; // 12
        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
        r[16].ud[0] = sx(call.sp() + 0x64);
        word(call, r[16].uw[0]) = f[0];
        f[1] = word(call, call.sp() + 0x78);
        f[0] = word(call, call.sp() + 0x58);
        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
        r[17].ud[0] = sx(call.sp() + 0x68);
        word(call, r[17].uw[0]) = f[0];
        f[0] = word(call, call.sp() + 0x60);
        f[1] = bozo::fmul(call.ctx, f[0], f[0]);
        f[0] = word(call, r[16].uw[0]);
        f[0] = bozo::fmul(call.ctx, f[0], f[0]);
        call.ctx->facc = bozo::fadd(call.ctx, f[1], f[0]);
        f[0] = word(call, r[17].uw[0]);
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
            f[0] = word(call, a);
            f[0] = bozo::fmul(call.ctx, f[0], f[20]);
            word(call, a) = f[0];
        }
        word(call, call.sp() + 0x6c) = 0;
        r[1].ud[0] = 0x250000;
        titleLightMatrix(call.ram).m03 = word(call, call.sp() + 0x60);
        titleLightMatrix(call.ram).m13 = word(call, r[16].uw[0]);
        f[0] = word(call, r[17].uw[0]);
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
        f[20] = word(call, call.sp());
        call.close(0xc0, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dcd1d0, 0x1dcd220, 0x1dcd23c, 0x1dcd268, 0x1dcd288, 0x1dcd2f4, 0x1dcd300, 0x1dcd30c,
                       0x1dcd360, 0x1dcd440);

    // void DrawProcTitle(): the textures reloaded (ReloadTexture(packet 0, 1)); the ring (0x1DE0BD8), its 768 x 768
    // centred at (320, 224), at 384 x 384, turned by the spin, which steps back by gp - 0x7E0C (0.0005) a frame; the
    // logo (0x1DE0BE0) in two halves, (0, 0) 288 x 160 at (0, 80) and (288, 49) 64 x 160 at (288, 129), alpha 128;
    // "press start", (0, 208) 640 x 48 at (0, 366), at the fade's alpha, which rises by 1 every 60 frames to 128; the
    // textures reloaded again (22); DepthOfField(0x1DDBAB0's 3 floats, 3, 32, 0).
    DC_OVERLAY_ROUTINE(title, 0x1dd1800, "DrawProcTitle__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1dd1824: goto reloaded;
        case 0x1dd1858: goto ringPacket;
        case 0x1dd1878: goto ringTexture;
        case 0x1dd189c: goto ring;
        case 0x1dd18e0: goto logoPacket;
        case 0x1dd1900: goto logoTexture;
        case 0x1dd191c: goto logo;
        case 0x1dd1958: goto logo2Packet;
        case 0x1dd1978: goto logo2Texture;
        case 0x1dd1994: goto logo2;
        case 0x1dd19cc: goto startPacket;
        case 0x1dd19ec: goto startTexture;
        case 0x1dd1a08: goto start;
        case 0x1dd1a60: goto reloaded2;
        case 0x1dd1a90: goto out;
        default: break;
        }
        call.open(0xb0, saves);
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = sx(kTextures);
        r[5].ud[0] = 0;
        r[6].ud[0] = 1;
        if (call.callGuest(8, kReloadTexture, 0x1dd1824))
            return;
    reloaded:
        rect(call, 0x30, 0, 0, 0x300, 0x300);
        r[3].ud[0] = 0x300;
        rect(call, 0x20, 0x140, 0xe0, 0x300, 0x300);
        r[2].ud[0] = 0xe0;
        if (call.callGuest(8, kGetVif1Packet, 0x1dd1858))
            return;
    ringPacket:
        r[16] = r[2];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = sx(kTextures);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = sx(0x1de0bd8);
        r[6].ud[0] = sx(0xffffffffu);
        if (call.callGuest(8, kGetTexture, 0x1dd1878))
            return;
    ringTexture:
        r[4] = r[16];
        r[5] = r[2];
        r[6].ud[0] = sx(call.sp() + 0x20);
        r[7].ud[0] = sx(call.sp() + 0x30);
        r[8].ud[0] = 0x180;
        r[9] = r[8];
        f[12] = w.titleSpin;
        if (call.callGuest(8, 0x15e540, 0x1dd189c)) // set2DSprite(..., int, int, float)
            return;
    ring:
        f[1] = w.titleSpin;
        f[0] = gpWord(call, -0x7e0c);
        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
        w.titleSpin = f[0];
        rect(call, 0x50, 0, 0, 0x120, 0xa0);
        r[4].ud[0] = 0x120;
        r[3].ud[0] = 0xa0;
        rect(call, 0x40, 0, 0x50, 0x120, 0xa0);
        r[2].ud[0] = 0x50;
        if (call.callGuest(8, kGetVif1Packet, 0x1dd18e0))
            return;
    logoPacket:
        r[16] = r[2];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = sx(kTextures);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = sx(0x1de0be0);
        r[6].ud[0] = sx(0xffffffffu);
        if (call.callGuest(8, kGetTexture, 0x1dd1900))
            return;
    logoTexture:
        r[4] = r[16];
        r[5] = r[2];
        r[6].ud[0] = sx(call.sp() + 0x40);
        r[7].ud[0] = sx(call.sp() + 0x50);
        r[8].ud[0] = 0x80;
        if (call.callGuest(8, kSprite, 0x1dd191c))
            return;
    logo:
        r[5].ud[0] = 0x120;
        rect(call, 0x70, 0x120, 0x31, 0x160, 0xa0);
        r[4].ud[0] = 0x160;
        r[3].ud[0] = 0xa0;
        rect(call, 0x60, 0x120, 0x81, 0x160, 0xa0);
        r[2].ud[0] = 0x81;
        if (call.callGuest(8, kGetVif1Packet, 0x1dd1958))
            return;
    logo2Packet:
        r[16] = r[2];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = sx(kTextures);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = sx(0x1de0be0);
        r[6].ud[0] = sx(0xffffffffu);
        if (call.callGuest(8, kGetTexture, 0x1dd1978))
            return;
    logo2Texture:
        r[4] = r[16];
        r[5] = r[2];
        r[6].ud[0] = sx(call.sp() + 0x60);
        r[7].ud[0] = sx(call.sp() + 0x70);
        r[8].ud[0] = 0x80;
        if (call.callGuest(8, kSprite, 0x1dd1994))
            return;
    logo2:
        rect(call, 0x90, 0, 0xd0, 0x280, 0x30);
        r[4].ud[0] = 0x280;
        r[3].ud[0] = 0x30;
        rect(call, 0x80, 0, 0x16e, 0x280, 0x30);
        r[2].ud[0] = 0x16e;
        if (call.callGuest(8, kGetVif1Packet, 0x1dd19cc))
            return;
    startPacket:
        r[16] = r[2];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = sx(kTextures);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = sx(0x1de0be0);
        r[6].ud[0] = sx(0xffffffffu);
        if (call.callGuest(8, kGetTexture, 0x1dd19ec))
            return;
    startTexture:
        r[8].ud[0] = static_cast<uint8_t>(w.titleStartAlpha);
        r[4] = r[16];
        r[5] = r[2];
        r[6].ud[0] = sx(call.sp() + 0x80);
        r[7].ud[0] = sx(call.sp() + 0x90);
        if (call.callGuest(8, kSprite, 0x1dd1a08))
            return;
    start:
        r[2].ud[0] = sx(w.titleStartWait + 1);
        w.titleStartWait = r[2].uw[0];
        r[2].ud[0] = static_cast<int32_t>(w.titleStartWait) < 60 ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = sx(w.titleStartAlpha + 1);
            w.titleStartAlpha = r[2].uw[0];
            r[2].ud[0] = static_cast<int32_t>(w.titleStartAlpha) < 128 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = 0x80;
                w.titleStartAlpha = 0x80;
            }
        }
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = sx(kTextures);
        r[5].ud[0] = 0;
        r[6].ud[0] = 0x16;
        if (call.callGuest(8, kReloadTexture, 0x1dd1a60))
            return;
    reloaded2:
        r[2].ud[0] = 0x1de0000;
        r[3].ud[0] = sx(0x1ddbab0);
        r[4].ud[0] = sx(call.sp() + 0xa0);
        r[2].ud[0] = *Ptr<uint64_t>{call.ram, r[3].uw[0]};
        f[0] = word(call, r[3].uw[0] + 8);
        *Ptr<uint64_t>{call.ram, r[4].uw[0]} = r[2].ud[0];
        word(call, r[4].uw[0] + 8) = f[0];
        r[5].ud[0] = 3;
        r[6].ud[0] = 0x20;
        r[7] = {};
        if (call.callGuest(8, 0x1652c0, 0x1dd1a90)) // DepthOfField
            return;
    out:
        call.close(0xb0, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dd1800, 0x1dd1824, 0x1dd1858, 0x1dd1878, 0x1dd189c, 0x1dd18e0, 0x1dd1900, 0x1dd191c,
                       0x1dd1958, 0x1dd1978, 0x1dd1994, 0x1dd19cc, 0x1dd19ec, 0x1dd1a08, 0x1dd1a60, 0x1dd1a90);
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
        constexpr uint32_t kCamera = 0x1e2e680, kMode = 0x1e2e9d8;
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
        r[4].ud[0] = sx(word(call, kMode));
        r[1].ud[0] = r[4].ud[0] < 10 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto drawn;
        {
            r[2].ud[0] = 0x1de0000;
            r[3].ud[0] = sx(0x1ddff30);
            r[2].ud[0] = sx(r[4].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(word(call, r[2].uw[0]));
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
        r[3].ud[0] = sx(word(call, kMode));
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
                r[2].ud[0] = sx(w.titleBlink + 2);
                r[2].ud[0] = r[2].ud[0] & 0x7f;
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
                r[2].ud[0] = sx(w.titleMenuShown);
                r[2].ud[0] = r[2].ud[0] ^ 1;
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
    DC_OVERLAY_ROUTINE(title, 0x1dc68f0, "RollLight__FPf", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        constexpr uint32_t kStep = 0x1de1b00, kToDouble = 0x111240, kMul = 0x10fe78, kAdd = 0x10fdb8, kSub = 0x10fe10,
                           kToFloat = 0x110648, kNormalize = 0x121648, kCopyMatrix = 0x121840;
        constexpr uint64_t k25 = 0x4039000000000000ull, k5 = 0x4014000000000000ull;
        const auto sp = [&](uint32_t off) -> uint32_t & { return word(call, call.sp() + off); };
        switch (call.from)
        {
        case 0x1dc6960: goto found;
        case 0x1dc6980: goto found;
        case 0x1dc6990: goto matrix;
        case 0x1dc6a04: goto n1;
        case 0x1dc6a18: goto c1;
        case 0x1dc6a2c: goto c2;
        case 0x1dc6ab4: goto r1;
        case 0x1dc6ac0: goto r2;
        case 0x1dc6ad4: goto r3;
        case 0x1dc6ae4: goto r4;
        case 0x1dc6af4: goto r5;
        case 0x1dc6b04: goto r6;
        case 0x1dc6b14: goto r7;
        case 0x1dc6b20: goto r8;
        case 0x1dc6b38: goto r9;
        case 0x1dc6b48: goto r10;
        case 0x1dc6b54: goto r11;
        case 0x1dc6b68: goto r12;
        case 0x1dc6b74: goto r13;
        case 0x1dc6b88: goto r14;
        case 0x1dc6b98: goto r15;
        case 0x1dc6ba8: goto r16;
        case 0x1dc6bb8: goto r17;
        case 0x1dc6bc8: goto r18;
        case 0x1dc6bd4: goto r19;
        case 0x1dc6bec: goto n2;
        case 0x1dc6c00: goto c3;
        case 0x1dc6c14: goto c4;
        case 0x1dc6c4c: goto out;
        default: break;
        }
        call.open(0x110, saves);
        r[16] = r[4];
        r[1].ud[0] = 0x1de0000;
        r[4].ud[0] = sx(word(call, kStep));
        r[3].ud[0] = static_cast<int64_t>(r[4].ud[0]) < 111 ? 1 : 0;
        if (r[3].ud[0] != 0)
            goto out;
        r[1].ud[0] = static_cast<int64_t>(r[4].ud[0]) < 114 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto out;
        r[2].ud[0] = 0x6f;
        if (r[4].ud[0] == 0x6f)
        {
            r[3].ud[0] = sx(world().opDancerScene);
            r[2].ud[0] = 0x11b0;
            r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
            r[2].ud[0] = sx(0x1e0998c + r[3].uw[0]);
            r[4].ud[0] = sx(word(call, r[2].uw[0]));
            r[2].ud[0] = 0x1de0000;
            r[5].ud[0] = sx(0x1ddfe18);
            if (call.callGuest(8, 0x128700, 0x1dc6960)) // CFrame::SearchFrame
                return;
        }
        else
        {
            r[1].ud[0] = 0x1e00000;
            r[4].ud[0] = sx(opChara(call.ram, 11).rootFrame);
            r[2].ud[0] = 0x1de0000;
            r[5].ud[0] = sx(0x1ddfe10);
            if (call.callGuest(8, 0x128700, 0x1dc6980))
                return;
        }
    found:
        r[4] = r[2];
        r[5].ud[0] = sx(call.sp() + 0x40);
        if (call.callGuest(8, 0x1281b0, 0x1dc6990)) // CFrame::GetLWMatrix
            return;
    matrix:
        r[1].ud[0] = 0x1de0000;
        r[3].ud[0] = sx(word(call, kStep));
        r[2].ud[0] = 0x71;
        if (r[3].ud[0] != 0x71)
        {
            r[2].ud[0] = 0x70;
            if (r[3].ud[0] != 0x70)
            {
                r[2].ud[0] = 0x6f;
                if (r[3].ud[0] != 0x6f)
                    goto set;
            }
            f[1] = sp(0x70);
            f[0] = word(call, r[16].uw[0]);
            f[0] = bozo::fsub(call.ctx, f[1], f[0]);
            sp(0x100) = f[0];
            f[0] = sp(0x74);
            r[17].ud[0] = sx(call.sp() + 0x104);
            word(call, r[17].uw[0]) = f[0];
            f[1] = word(call, r[16].uw[0] + 8);
            f[0] = sp(0x78);
            f[0] = bozo::fsub(call.ctx, f[0], f[1]);
            r[16].ud[0] = sx(call.sp() + 0x108);
            word(call, r[16].uw[0]) = f[0];
            r[4].ud[0] = sx(call.sp() + 0x100);
            r[5] = r[4];
            if (call.callGuest(8, kNormalize, 0x1dc6a04))
                return;
        n1:
            r[4].ud[0] = sx(call.sp() + 0x80);
            r[2].ud[0] = 0x250000;
            r[5].ud[0] = sx(0x251b80);
            if (call.callGuest(8, kCopyMatrix, 0x1dc6a18))
                return;
        c1:
            r[4].ud[0] = sx(call.sp() + 0xc0);
            r[2].ud[0] = 0x250000;
            r[5].ud[0] = sx(0x251bc0);
            if (call.callGuest(8, kCopyMatrix, 0x1dc6a2c))
                return;
        c2:
            f[0] = sp(0x100);
            sp(0x84) = f[0];
            f[0] = word(call, r[17].uw[0]);
            sp(0x94) = f[0];
            f[0] = word(call, r[16].uw[0]);
            sp(0xa4) = f[0];
            r[2].ud[0] = 0x437f0000;
            sp(0xd0) = 0x437f0000;
            sp(0xd4) = 0x437f0000;
            sp(0xd8) = 0x437f0000;
        }
        else
        {
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(w.rollLightStarted)));
            if (r[2].ud[0] == 0)
            {
                w.rollLightAngle = 0;
                r[2].ud[0] = 1;
                w.rollLightStarted = 1;
            }
            f[1] = w.rollLightAngle;
            f[0] = gpWord(call, -0x7e10); // 0.03
            f[1] = bozo::fadd(call.ctx, f[1], f[0]);
            w.rollLightAngle = f[1];
            f[0] = gpWord(call, -0x7bf8); // 3.14
            {
                const bool le = bozo::ps2f::le(f[1], f[0]);
                call.leaveCondition(le);
                if (!le)
                {
                    f[1] = w.rollLightAngle;
                    f[0] = gpWord(call, -0x7c3c); // 6.28
                    f[0] = bozo::fsub(call.ctx, f[1], f[0]);
                    w.rollLightAngle = f[0];
                }
            }
            f[12] = w.rollLightAngle;
            if (call.callGuest(8, kToDouble, 0x1dc6ab4)) // fptodp
                return;
        r1:
            r[4] = r[2];
            if (call.callGuest(8, 0x11d310, 0x1dc6ac0)) // sin
                return;
        r2:
            r[3].ud[0] = 0x40390000;
            r[4].ud[0] = k25;
            r[5] = r[2];
            if (call.callGuest(8, kMul, 0x1dc6ad4)) // dpmul
                return;
        r3:
            r[17] = r[2];
            f[12] = sp(0x70);
            if (call.callGuest(8, kToDouble, 0x1dc6ae4))
                return;
        r4:
            r[4] = r[2];
            r[5] = r[17];
            if (call.callGuest(8, kAdd, 0x1dc6af4)) // dpadd
                return;
        r5:
            r[17] = r[2];
            f[12] = word(call, r[16].uw[0]);
            if (call.callGuest(8, kToDouble, 0x1dc6b04))
                return;
        r6:
            r[4] = r[17];
            r[5] = r[2];
            if (call.callGuest(8, kSub, 0x1dc6b14)) // dpsub
                return;
        r7:
            r[4] = r[2];
            if (call.callGuest(8, kToFloat, 0x1dc6b20)) // dptofp
                return;
        r8:
            sp(0x100) = f[0];
            r[2].ud[0] = 0x40140000;
            r[17].ud[0] = k5;
            f[12] = sp(0x74);
            if (call.callGuest(8, kToDouble, 0x1dc6b38))
                return;
        r9:
            r[4] = r[17];
            r[5] = r[2];
            if (call.callGuest(8, kAdd, 0x1dc6b48))
                return;
        r10:
            r[4] = r[2];
            if (call.callGuest(8, kToFloat, 0x1dc6b54))
                return;
        r11:
            r[18].ud[0] = sx(call.sp() + 0x104);
            word(call, r[18].uw[0]) = f[0];
            f[12] = w.rollLightAngle;
            if (call.callGuest(8, kToDouble, 0x1dc6b68))
                return;
        r12:
            r[4] = r[2];
            if (call.callGuest(8, 0x11cfd0, 0x1dc6b74)) // cos
                return;
        r13:
            r[3].ud[0] = 0x40390000;
            r[4].ud[0] = k25;
            r[5] = r[2];
            if (call.callGuest(8, kMul, 0x1dc6b88))
                return;
        r14:
            r[17] = r[2];
            f[12] = sp(0x78);
            if (call.callGuest(8, kToDouble, 0x1dc6b98))
                return;
        r15:
            r[4] = r[2];
            r[5] = r[17];
            if (call.callGuest(8, kAdd, 0x1dc6ba8))
                return;
        r16:
            r[17] = r[2];
            f[12] = word(call, r[16].uw[0] + 8);
            if (call.callGuest(8, kToDouble, 0x1dc6bb8))
                return;
        r17:
            r[4] = r[17];
            r[5] = r[2];
            if (call.callGuest(8, kSub, 0x1dc6bc8))
                return;
        r18:
            r[4] = r[2];
            if (call.callGuest(8, kToFloat, 0x1dc6bd4))
                return;
        r19:
            r[16].ud[0] = sx(call.sp() + 0x108);
            word(call, r[16].uw[0]) = f[0];
            r[4].ud[0] = sx(call.sp() + 0x100);
            r[5] = r[4];
            if (call.callGuest(8, kNormalize, 0x1dc6bec))
                return;
        n2:
            r[4].ud[0] = sx(call.sp() + 0x80);
            r[2].ud[0] = 0x250000;
            r[5].ud[0] = sx(0x251b80);
            if (call.callGuest(8, kCopyMatrix, 0x1dc6c00))
                return;
        c3:
            r[4].ud[0] = sx(call.sp() + 0xc0);
            r[2].ud[0] = 0x250000;
            r[5].ud[0] = sx(0x251bc0);
            if (call.callGuest(8, kCopyMatrix, 0x1dc6c14))
                return;
        c4:
            f[0] = sp(0x100);
            sp(0x84) = f[0];
            f[0] = word(call, r[18].uw[0]);
            sp(0x94) = f[0];
            f[0] = word(call, r[16].uw[0]);
            sp(0xa4) = f[0];
            r[2].ud[0] = 0x43000000;
            sp(0xd0) = 0x43000000;
            sp(0xd4) = 0x43000000;
            sp(0xd8) = 0x43000000;
        }
    set:
        r[4].ud[0] = sx(call.sp() + 0x80);
        r[5].ud[0] = sx(call.sp() + 0xc0);
        if (call.callGuest(8, 0x12dc20, 0x1dc6c4c)) // MGSetPLight
            return;
    out:
        call.close(0x110, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dc68f0, 0x1dc6960, 0x1dc6980, 0x1dc6990, 0x1dc6a04, 0x1dc6a18, 0x1dc6a2c, 0x1dc6ab4,
                       0x1dc6ac0, 0x1dc6ad4, 0x1dc6ae4, 0x1dc6af4, 0x1dc6b04, 0x1dc6b14, 0x1dc6b20, 0x1dc6b38, 0x1dc6b48,
                       0x1dc6b54, 0x1dc6b68, 0x1dc6b74, 0x1dc6b88, 0x1dc6b98, 0x1dc6ba8, 0x1dc6bb8, 0x1dc6bc8, 0x1dc6bd4,
                       0x1dc6bec, 0x1dc6c00, 0x1dc6c14, 0x1dc6c4c);

    // void EffectAtraPrizum(): while the title shows Atla's prism (0x1DE1D6C), two angles (each from 0 on its first
    // call) turn 0.01 a frame, one up and one down, wrapped past pi, unless paused (opPause); the ambient light
    // at alpha 32, the alpha blend (gp - 0x7408's, its fields set: 3, 2, 3, 1) through setAlphaFlag, the textures sent
    // again. In the step 112 (0x70) the prism's frame (named at 0x1DDFE10 in the model at 0x1DFC22C) is drawn twice
    // as the character at 0x1E2D2E0 (stepped unless paused), turned by each angle about y; then the Seirei King
    // (0x1E2E490: stepped unless paused, drawn at alpha gp - 0x7D64's, and its second draw at the camera's position),
    // the blend and the ambient light back. The angles and their first-call bytes left guest RAM for the native world
    // (world.h: prizum...). GS: the blend goes through setAlphaFlag's GS alpha register value and ReloadTexture's
    // packet, as the original's; the port takes both natively.
    DC_OVERLAY_ROUTINE(title, 0x1dc6540, "EffectAtraPrizum__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        constexpr uint32_t kCopyVector = 0x121830, kAmbient = 0x12dd00, kAlpha = 0x15bc20, kLW = 0x1281b0,
                           kUnit = 0x1218a8, kRotY = 0x121a98, kMul = 0x1215b8, kTrans = 0x128560, kPrism = 0x1e2d2e0,
                           kPrismFrame = 0x1e2d39c, kKing = 0x1e2e490;
        switch (call.from)
        {
        case 0x1dc6618: goto ambientCopied;
        case 0x1dc662c: goto ambientSet;
        case 0x1dc66a4: goto alphaSet;
        case 0x1dc66bc: goto reloaded;
        case 0x1dc66d4: goto found;
        case 0x1dc66f0: goto matrix1;
        case 0x1dc6718: goto a1;
        case 0x1dc6724: goto a2;
        case 0x1dc6738: goto a3;
        case 0x1dc674c: goto a4;
        case 0x1dc675c: goto a5;
        case 0x1dc6770: goto a6;
        case 0x1dc67a8: goto stepped;
        case 0x1dc67b8: goto drawn;
        case 0x1dc67c8: goto b1;
        case 0x1dc67d8: goto b2;
        case 0x1dc67e4: goto b3;
        case 0x1dc67f8: goto b4;
        case 0x1dc680c: goto b5;
        case 0x1dc681c: goto b6;
        case 0x1dc6830: goto b7;
        case 0x1dc6840: goto king;
        case 0x1dc685c: goto kingStepped;
        case 0x1dc687c: goto kingDrawn;
        case 0x1dc6890: goto cameraCopied;
        case 0x1dc68b0: goto kingDrawn2;
        case 0x1dc68c0: goto alphaBack;
        case 0x1dc68d0: goto out;
        default: break;
        }
        call.open(0xf0, saves);
        r[1].ud[0] = 0x1de0000;
        r[3].ud[0] = opScript(call.ram).entry11On;
        if (r[3].ud[0] == 0)
            goto out;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(w.prizumStarted1)));
        if (r[2].ud[0] == 0)
        {
            w.prizumAngle1 = 0;
            r[2].ud[0] = 1;
            w.prizumStarted1 = 1;
        }
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(w.prizumStarted2)));
        if (r[2].ud[0] == 0)
        {
            w.prizumAngle2 = 0;
            r[2].ud[0] = 1;
            w.prizumStarted2 = 1;
        }
        r[2].ud[0] = sx(world().opPause);
        if (r[2].ud[0] == 0)
        {
            f[1] = w.prizumAngle1;
            f[0] = gpWord(call, -0x7bf4); // 0.01
            f[1] = bozo::fadd(call.ctx, f[1], f[0]);
            w.prizumAngle1 = f[1];
            f[0] = gpWord(call, -0x7bf0); // 3.14
            const bool le = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(le);
            if (!le)
            {
                f[1] = w.prizumAngle1;
                f[0] = gpWord(call, -0x7c3c); // 6.28
                f[0] = bozo::fsub(call.ctx, f[1], f[0]);
                w.prizumAngle1 = f[0];
            }
            f[1] = w.prizumAngle2;
            f[0] = gpWord(call, -0x7bec); // 0.01
            f[1] = bozo::fsub(call.ctx, f[1], f[0]);
            w.prizumAngle2 = f[1];
            f[0] = gpWord(call, -0x7be8); // -3.14
            const bool lt = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(lt);
            if (lt)
            {
                f[1] = w.prizumAngle2;
                f[0] = gpWord(call, -0x7be4); // 6.28
                f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                w.prizumAngle2 = f[0];
            }
        }
        r[4].ud[0] = sx(call.sp() + 0x70);
        r[2].ud[0] = 0x250000;
        r[5].ud[0] = sx(0x251c00);
        if (call.callGuest(8, kCopyVector, 0x1dc6618)) // sceVu0CopyVector
            return;
    ambientCopied:
        r[2].ud[0] = 0x42000000;
        word(call, call.sp() + 0x7c) = 0x42000000;
        r[4].ud[0] = sx(call.sp() + 0x70);
        if (call.callGuest(8, kAmbient, 0x1dc662c)) // MGSetAmbient
            return;
    ambientSet:
    {
        r[5].ud[0] = sx(call.sp() + 0xe8);
        r[2].ud[0] = *Ptr<uint64_t>{call.ram, call.gpRelative(-0x7408)};
        DC_FIELD(GsAlphaReg, value, call.ram, r[5].uw[0]) = r[2].ud[0];
        uint8_t &b = *Ptr<uint8_t>{call.ram, call.sp() + 0xe8};
        r[3].ud[0] = b;
        r[6].ud[0] = 3;
        r[2].ud[0] = (r[3].ud[0] & sx(0xfffffffcu)) | r[6].ud[0];
        b = static_cast<uint8_t>(r[2].uw[0]);
        r[4].ud[0] = b;
        r[3].ud[0] = 8;
        r[2].ud[0] = (r[4].ud[0] & sx(0xfffffff3u)) | r[3].ud[0];
        b = static_cast<uint8_t>(r[2].uw[0]);
        r[4].ud[0] = b;
        r[3].ud[0] = sx(r[6].uw[0] << 4);
        r[2].ud[0] = (r[4].ud[0] & sx(0xffffffcfu)) | r[3].ud[0];
        b = static_cast<uint8_t>(r[2].uw[0]);
        r[4].ud[0] = b;
        r[3].ud[0] = 0x40;
        r[2].ud[0] = (r[4].ud[0] & sx(0xffffff3fu)) | r[3].ud[0];
        b = static_cast<uint8_t>(r[2].uw[0]);
        r[4] = {};
        if (call.callGuest(8, kAlpha, 0x1dc66a4)) // setAlphaFlag
            return;
    }
    alphaSet:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = sx(0x1c75870);
        r[5] = {};
        r[6].ud[0] = 4;
        if (call.callGuest(8, 0x133070, 0x1dc66bc)) // CTextureManager::ReloadTexture
            return;
    reloaded:
        r[1].ud[0] = 0x1e00000;
        r[4].ud[0] = sx(opChara(call.ram, 11).rootFrame);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = sx(0x1ddfe10);
        if (call.callGuest(8, 0x128700, 0x1dc66d4)) // CFrame::SearchFrame
            return;
    found:
        r[16] = r[2];
        if (r[16].ud[0] != 0)
        {
            r[4] = r[16];
            r[5].ud[0] = sx(call.sp() + 0x30);
            if (call.callGuest(8, kLW, 0x1dc66f0)) // CFrame::GetLWMatrix
                return;
        matrix1:
            r[1].ud[0] = 0x1de0000;
            r[3].ud[0] = sx(opScript(call.ram).step);
            r[2].ud[0] = 0x70;
            if (r[3].ud[0] == 0x70)
            {
                r[17].ud[0] = sx(call.sp() + 0x60);
                r[4].ud[0] = sx(call.sp() + 0x80);
                r[5] = r[17];
                if (call.callGuest(8, kCopyVector, 0x1dc6718))
                    return;
            a1:
                r[4].ud[0] = sx(call.sp() + 0x90);
                if (call.callGuest(8, kUnit, 0x1dc6724)) // sceVu0UnitMatrix
                    return;
            a2:
                r[4].ud[0] = sx(call.sp() + 0x90);
                r[5] = r[4];
                f[12] = w.prizumAngle1;
                if (call.callGuest(8, kRotY, 0x1dc6738)) // sceVu0RotMatrixY
                    return;
            a3:
                r[4].ud[0] = sx(call.sp() + 0x30);
                r[5] = r[4];
                r[6].ud[0] = sx(call.sp() + 0x90);
                if (call.callGuest(8, kMul, 0x1dc674c)) // sceVu0MulMatrix
                    return;
            a4:
                r[4] = r[17];
                r[5].ud[0] = sx(call.sp() + 0x80);
                if (call.callGuest(8, kCopyVector, 0x1dc675c))
                    return;
            a5:
                r[1].ud[0] = 0x1e30000;
                r[4].ud[0] = sx(word(call, kPrismFrame));
                r[5].ud[0] = sx(call.sp() + 0x30);
                if (call.callGuest(8, kTrans, 0x1dc6770)) // CFrame::SetTransMatrix
                    return;
            a6:
                r[1].ud[0] = 0x1e30000;
                titleEffect(call.ram).motionNo = 0;
                titleEffect(call.ram).motionFlags = 0;
                r[2].ud[0] = 0xffffffffbf800000ull;
                titleEffect(call.ram).motionOverride = r[2].uw[0];
                r[2].ud[0] = sx(world().opPause);
                if (r[2].ud[0] == 0)
                {
                    r[2].ud[0] = 0x1e30000;
                    r[4].ud[0] = sx(kPrism);
                    if (call.callGuest(8, 0x138530, 0x1dc67a8)) // CCharacter::Step
                        return;
                }
            stepped:
                r[2].ud[0] = 0x1e30000;
                r[4].ud[0] = sx(kPrism);
                if (call.callGuest(8, 0x139310, 0x1dc67b8)) // CCharacter::Draw
                    return;
            drawn:
                r[4] = r[16];
                r[5].ud[0] = sx(call.sp() + 0x30);
                if (call.callGuest(8, kLW, 0x1dc67c8))
                    return;
            b1:
                r[4].ud[0] = sx(call.sp() + 0x80);
                r[5] = r[17];
                if (call.callGuest(8, kCopyVector, 0x1dc67d8))
                    return;
            b2:
                r[4].ud[0] = sx(call.sp() + 0x90);
                if (call.callGuest(8, kUnit, 0x1dc67e4))
                    return;
            b3:
                r[4].ud[0] = sx(call.sp() + 0x90);
                r[5] = r[4];
                f[12] = w.prizumAngle2;
                if (call.callGuest(8, kRotY, 0x1dc67f8))
                    return;
            b4:
                r[4].ud[0] = sx(call.sp() + 0x30);
                r[5] = r[4];
                r[6].ud[0] = sx(call.sp() + 0x90);
                if (call.callGuest(8, kMul, 0x1dc680c))
                    return;
            b5:
                r[4] = r[17];
                r[5].ud[0] = sx(call.sp() + 0x80);
                if (call.callGuest(8, kCopyVector, 0x1dc681c))
                    return;
            b6:
                r[1].ud[0] = 0x1e30000;
                r[4].ud[0] = sx(word(call, kPrismFrame));
                r[5].ud[0] = sx(call.sp() + 0x30);
                if (call.callGuest(8, kTrans, 0x1dc6830))
                    return;
            b7:
                r[1].ud[0] = 0x1e30000;
                r[4].ud[0] = sx(word(call, kPrismFrame));
                if (call.callGuest(8, 0x12ed80, 0x1dc6840)) // MGDraw
                    return;
            }
        }
    king:
        r[2].ud[0] = sx(world().opPause);
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = 0x1e30000;
            r[4].ud[0] = sx(kKing);
            if (call.callGuest(8, 0x1daf130, 0x1dc685c)) // CSeireiKing::Step
                return;
        }
    kingStepped:
        r[16].ud[0] = sx(call.sp() + 0x60);
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = sx(kKing);
        r[5] = r[16];
        f[12] = gpWord(call, -0x7d64);
        r[6].ud[0] = 1;
        if (call.callGuest(8, 0x1dae590, 0x1dc687c)) // CSeireiKing::Draw
            return;
    kingDrawn:
        r[2].ud[0] = sx(world().opBScene);
        r[4].ud[0] = sx(call.sp() + 0xd0);
        r[5].ud[0] = sx(r[2].uw[0] + 0x220);
        if (call.callGuest(8, kCopyVector, 0x1dc6890))
            return;
    cameraCopied:
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = sx(kKing);
        r[2].ud[0] = 0x1e10000;
        r[5].ud[0] = sx(0x1e095e0);
        r[6] = r[16];
        r[7].ud[0] = sx(call.sp() + 0xd0);
        if (call.callGuest(8, 0x1daedb0, 0x1dc68b0)) // CSeireiKing::Draw2
            return;
    kingDrawn2:
        r[4] = {};
        r[5].ud[0] = sx(call.gpRelative(-0x7408));
        if (call.callGuest(8, kAlpha, 0x1dc68c0))
            return;
    alphaBack:
        r[2].ud[0] = 0x250000;
        r[4].ud[0] = sx(0x251c00);
        if (call.callGuest(8, kAmbient, 0x1dc68d0))
            return;
    out:
        call.close(0xf0, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dc6540, 0x1dc6618, 0x1dc662c, 0x1dc66a4, 0x1dc66bc, 0x1dc66d4, 0x1dc66f0, 0x1dc6718,
                       0x1dc6724, 0x1dc6738, 0x1dc674c, 0x1dc675c, 0x1dc6770, 0x1dc67a8, 0x1dc67b8, 0x1dc67c8,
                       0x1dc67d8, 0x1dc67e4, 0x1dc67f8, 0x1dc680c, 0x1dc681c, 0x1dc6830, 0x1dc6840, 0x1dc685c,
                       0x1dc687c, 0x1dc6890, 0x1dc68b0, 0x1dc68c0, 0x1dc68d0);
}
