// The dungeon overlay's (DUN.BIN, module "dun") main unit draw (Draw_MainUnit): the lights kept (MGGetPLight,
// MGGetAmbient), a point light near the player while the dungeon's lamp is on (its frame 0x1DC2E90 found on the main
// character, the light's direction from the camera to it, 12 lower, its strength 5 x 100 / distance^2 at 10 at the
// nearest, its colour the lamp's level x (0.836, 0.977, 0.660, 0.5)), the ambient (outside events and the menu:
// 96, 96 and a pulse 96 + 96 sin(angle) while 0x2A35C0 is set, the status error's colour or the damage flash's when
// they apply, then unitAmbientAnime), the main character's texture animation and draw (and the companion's, when it
// has one and 0x1DC44D8 is set), the lights put back. The pulse's angle and its first-call byte left guest RAM for the
// native world (world.h: mainUnitPulse...): this routine is their only reader and writer. GameInit sets the dungeon
// up (its words: world.h: dun...). Bound as an overlay
// routine: while the title overlay is resident there, its own code runs.
#include "dc/decomp/ps2float.h"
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
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint64_t sb(uint8_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(v))); }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }

        constexpr uint32_t kGetPLight = 0x12dcb0, kSetPLight = 0x12dc20, kGetAmbient = 0x12dd30,
                           kSetAmbient = 0x12dd00, kCopyMatrix = 0x121840, kCopyVector = 0x121830,
                           kSearchFrame = 0x128700, kWorldPosition = 0x128d60, kFptodp = 0x111240, kSqrt = 0x11db30,
                           kDptofp = 0x110648, kNormalize = 0x121648, kSinf = 0x11d8a0, kErrColour = 0x1b1960,
                           kDamageColour = 0x1dc0f20, kAmbientAnime = 0x1dc1050, kReloadTexture = 0x133070,
                           kTextureAnime = 0x138050, kDraw = 0x139310;
        constexpr uint32_t kTextures = 0x1c75870, kMainChara = 0x1ea1d20, kLampFrame = 0x1dc2e90;
        // gp words (0x2A97F0 + off; the lamp and its level are native: dunLampState, dunLampLevel): the camera, the
        // event mode, the pulse's switch, pi and pi / 32 (.sdata constants), the companion.
        constexpr int16_t kPi = -0x7f50, kPiBy32 = -0x7a30;
    }

    // void Draw_MainUnit(). Its frame: the point lights at sp + 0x40 and 0x80 (each a 4x4 matrix), their copies at
    // 0xC0 and 0x100, the light's direction at 0x160, the camera's position at 0x150, the frame's world position at
    // 0x170, its matrix at 0x180, the ambient at 0x1C0, the kept ambient at 0x1D0. s0 the frame, then sp + 0x164;
    // s1 sp + 0x168; f20 the strength (saved at sp + 0).
    DC_OVERLAY_ROUTINE(dun, 0x1dade10, "Draw_MainUnit__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {17, 0x20}, {16, 0x10}};
        if (call.from == 0)
            call.open(0x1e0, saves);
        const uint32_t sp = call.sp();
        switch (call.from)
        {
        case 0x1dade64: goto gotLight;
        case 0x1dade74: goto kept;
        case 0x1dade84: goto keptBoth;
        case 0x1dadea8: goto frame;
        case 0x1dadebc: goto matrix;
        case 0x1dadee8: goto position;
        case 0x1dadefc: goto camera;
        case 0x1dadf68: goto toDouble;
        case 0x1dadf74: goto root;
        case 0x1dadf80: goto distance;
        case 0x1dadfd4: goto normalised;
        case 0x1dae078: goto lightSet;
        case 0x1dae084: goto ambientKept;
        case 0x1dae090: goto ambientRead;
        case 0x1dae11c: goto sine;
        case 0x1dae13c: goto errColour;
        case 0x1dae174: goto damage;
        case 0x1dae1ac: goto animated;
        case 0x1dae1b8: goto ambientSet;
        case 0x1dae1d0: goto reloaded;
        case 0x1dae1e4: goto textureAnimated;
        case 0x1dae1f4: goto drawn;
        case 0x1dae234: goto companionReloaded;
        case 0x1dae248: goto companionDrawn;
        case 0x1dae254: goto ambientBack;
        case 0x1dae264: goto lightBack;
        case 0x1dae274: goto lightBack2;
        case 0x1dae284: goto out;
        default: break;
        }
        word(call, sp) = f[20];
        r[1].ud[0] = 0x1dc0000;
        r[3].ud[0] = sx(btActStatus(call.ram).charaOn);
        if (r[3].ud[0] == 0)
        {
            r[1].ud[0] = 0x1d40000;
            r[3].ud[0] = sx(edEventInfo(call.ram).npcDraw);
            if (r[3].ud[0] != 0)
            {
                r[1].ud[0] = 0x1d40000;
                r[3].ud[0] = sx(edEventInfo(call.ram).npcDrawShadow);
                if (r[3].ud[0] != 0)
                    goto out;
            }
        }
        r[4].ud[0] = sx(sp + 0x40);
        r[5].ud[0] = sx(sp + 0x80);
        if (call.callGuest(8, kGetPLight, 0x1dade64))
            return;
    gotLight:
        r[4].ud[0] = sx(sp + 0xc0);
        r[5].ud[0] = sx(sp + 0x40);
        if (call.callGuest(8, kCopyMatrix, 0x1dade74))
            return;
    kept:
        r[4].ud[0] = sx(sp + 0x100);
        r[5].ud[0] = sx(sp + 0x80);
        if (call.callGuest(8, kCopyMatrix, 0x1dade84))
            return;
    keptBoth:
        r[2].ud[0] = sx(w.dunLampState);
        if (r[2].ud[0] != 0)
        {
            r[1].ud[0] = 0x1eb0000;
            r[4].ud[0] = sx(shortAtraEffect(call.ram).rootFrame); // the main character's frame
            r[2].ud[0] = 0x1dc0000;
            r[5].ud[0] = kLampFrame;
            if (call.callGuest(8, kSearchFrame, 0x1dadea8))
                return;
        frame:
            r[16] = r[2];
            r[4].ud[0] = sx(sp + 0x180);
            r[5].ud[0] = sx(r[16].uw[0] + 0x1d0);
            if (call.callGuest(8, kCopyMatrix, 0x1dadebc))
                return;
        matrix:
            f[0] = word(call, sp + 0x1b0);
            word(call, sp + 0x140) = f[0];
            f[0] = word(call, sp + 0x1b4);
            word(call, sp + 0x144) = f[0];
            f[0] = word(call, sp + 0x1b8);
            word(call, sp + 0x148) = f[0];
            r[4] = r[16];
            r[5].ud[0] = sx(sp + 0x170);
            r[6].ud[0] = sx(sp + 0x140);
            if (call.callGuest(8, kWorldPosition, 0x1dadee8))
                return;
        position:
            r[2].ud[0] = sx(world().dunMainChara);
            r[4].ud[0] = sx(sp + 0x150);
            r[5].ud[0] = sx(r[2].uw[0] + 0x220);
            if (call.callGuest(8, kCopyVector, 0x1dadefc))
                return;
        camera: // the direction (frame - camera, 12 lower) and its length
            f[1] = word(call, sp + 0x170);
            f[0] = word(call, sp + 0x150);
            f[0] = bozo::fsub(call.ctx, f[1], f[0]);
            word(call, sp + 0x160) = f[0];
            f[1] = word(call, sp + 0x174);
            f[0] = word(call, sp + 0x154);
            f[1] = bozo::fsub(call.ctx, f[1], f[0]);
            r[2].ud[0] = 0x41400000;
            f[0] = 0x41400000;
            f[0] = bozo::fsub(call.ctx, f[1], f[0]);
            r[16].ud[0] = sx(sp + 0x164);
            word(call, r[16].uw[0]) = f[0];
            f[1] = word(call, sp + 0x178);
            f[0] = word(call, sp + 0x158);
            f[0] = bozo::fsub(call.ctx, f[1], f[0]);
            r[17].ud[0] = sx(sp + 0x168);
            word(call, r[17].uw[0]) = f[0];
            f[0] = word(call, sp + 0x160);
            f[1] = bozo::fmul(call.ctx, f[0], f[0]);
            f[0] = word(call, r[16].uw[0]);
            f[0] = bozo::fmul(call.ctx, f[0], f[0]);
            call.ctx->facc = bozo::fadd(call.ctx, f[1], f[0]);
            f[0] = word(call, r[17].uw[0]);
            f[12] = bozo::fmadd(call.ctx, call.ctx->facc, f[0], f[0]);
            if (call.callGuest(8, kFptodp, 0x1dadf68))
                return;
        toDouble:
            r[4] = r[2];
            if (call.callGuest(8, kSqrt, 0x1dadf74))
                return;
        root:
            r[4] = r[2];
            if (call.callGuest(8, kDptofp, 0x1dadf80))
                return;
        distance:
            r[2].ud[0] = 0x41200000;
            f[1] = 0x41200000;
            call.leaveCondition(bozo::ps2f::le(f[0], f[1]));
            if (bozo::ps2f::le(f[0], f[1]))
                f[0] = f[1];
            f[1] = bozo::fmul(call.ctx, f[0], f[0]);
            r[2].ud[0] = 0x42c80000;
            f[0] = 0x42c80000;
            f[1] = bozo::fdiv(call.ctx, f[0], f[1]);
            r[2].ud[0] = 0x40a00000;
            f[0] = 0x40a00000;
            f[20] = bozo::fmul(call.ctx, f[0], f[1]);
            r[4].ud[0] = sx(sp + 0x160);
            r[5] = r[4];
            if (call.callGuest(8, kNormalize, 0x1dadfd4))
                return;
        normalised:
            f[0] = word(call, sp + 0x160);
            f[0] = bozo::fmul(call.ctx, f[0], f[20]);
            word(call, sp + 0x160) = f[0];
            f[0] = word(call, r[16].uw[0]);
            f[0] = bozo::fmul(call.ctx, f[0], f[20]);
            word(call, r[16].uw[0]) = f[0];
            f[0] = word(call, r[17].uw[0]);
            f[0] = bozo::fmul(call.ctx, f[0], f[20]);
            word(call, r[17].uw[0]) = f[0];
            word(call, sp + 0x16c) = 0;
            f[0] = word(call, sp + 0x160);
            word(call, sp + 0x4c) = f[0];
            f[0] = word(call, r[16].uw[0]);
            word(call, sp + 0x5c) = f[0];
            f[0] = word(call, r[17].uw[0]);
            word(call, sp + 0x6c) = f[0];
            word(call, sp + 0x7c) = 0;
            f[1] = world().dunLampLevel;
            {
                static constexpr uint32_t kColour[4] = {0x3f560000, 0x3f7a0000, 0x3f290000, 0x3f000000};
                for (uint32_t k = 0; k < 4; ++k)
                {
                    r[2].ud[0] = kColour[k];
                    f[0] = kColour[k];
                    f[0] = bozo::fmul(call.ctx, f[0], f[1]);
                    word(call, sp + 0xb0 + 4 * k) = f[0];
                }
            }
        }
        r[4].ud[0] = sx(sp + 0x40);
        r[5].ud[0] = sx(sp + 0x80);
        if (call.callGuest(8, kSetPLight, 0x1dae078))
            return;
    lightSet:
        r[4].ud[0] = sx(sp + 0x1d0);
        if (call.callGuest(8, kGetAmbient, 0x1dae084))
            return;
    ambientKept:
        r[4].ud[0] = sx(sp + 0x1c0);
        if (call.callGuest(8, kGetAmbient, 0x1dae090))
            return;
    ambientRead:
        r[2].ud[0] = sx(world().dunEventMode);
        if (r[2].ud[0] == 0)
        {
            r[1].ud[0] = 0x1dc0000;
            r[2].ud[0] = sx(btActStatus(call.ram).keepAnimated);
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = sx(world().dunPulseOn);
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(w.mainUnitPulseStarted))));
                    if (r[2].ud[0] == 0)
                    {
                        w.mainUnitPulse = 0;
                        r[2].ud[0] = 1;
                        w.mainUnitPulseStarted = 1;
                    }
                    f[1] = w.mainUnitPulse;
                    f[0] = gpWord(call, kPi);
                    call.leaveCondition(bozo::ps2f::lt(f[1], f[0]));
                    if (bozo::ps2f::lt(f[1], f[0]))
                    {
                        f[0] = gpWord(call, kPiBy32);
                        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                        w.mainUnitPulse = f[0];
                    }
                    else
                    {
                        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
                        w.mainUnitPulse = f[0];
                    }
                    r[2].ud[0] = 0x42c00000;
                    word(call, sp + 0x1c0) = 0x42c00000;
                    word(call, sp + 0x1c4) = 0x42c00000;
                    f[12] = w.mainUnitPulse;
                    if (call.callGuest(8, kSinf, 0x1dae11c))
                        return;
                sine:
                    r[2].ud[0] = 0x42c00000;
                    f[1] = 0x42c00000;
                    f[0] = bozo::fmul(call.ctx, f[1], f[0]);
                    f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                    word(call, sp + 0x1c8) = f[0];
                }
                // The status error's colour, when one shows.
                if (call.callGuest(8, kErrColour, 0x1dae13c)) // BtStatusErrColorSet
                    return;
            errColour:
                if (r[2].ud[0] != 0)
                {
                    r[1].ud[0] = 0x1d50000;
                    f[0] = world().statusColor.r;
                    word(call, sp + 0x1c0) = f[0];
                    f[0] = world().statusColor.g;
                    word(call, sp + 0x1c4) = f[0];
                    f[0] = world().statusColor.b;
                    word(call, sp + 0x1c8) = f[0];
                }
                r[4] = {};
                if (call.callGuest(8, kDamageColour, 0x1dae174)) // setUnitDamageColor(0)
                    return;
            damage:
                r[2].ud[0] = 0x43000000;
                f[1] = 0x43000000;
                call.leaveCondition(bozo::ps2f::eq(f[1], f[0]));
                if (!bozo::ps2f::eq(f[1], f[0]))
                {
                    word(call, sp + 0x1c0) = f[0];
                    word(call, sp + 0x1c4) = f[0];
                    word(call, sp + 0x1c8) = f[0];
                    word(call, sp + 0x1cc) = r[2].uw[0];
                }
                r[4].ud[0] = sx(sp + 0x1c0);
                if (call.callGuest(8, kAmbientAnime, 0x1dae1ac)) // unitAmbientAnime
                    return;
            }
        }
    animated:
        r[4].ud[0] = sx(sp + 0x1c0);
        if (call.callGuest(8, kSetAmbient, 0x1dae1b8))
            return;
    ambientSet:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = kTextures;
        r[5] = {};
        r[6].ud[0] = 0x11;
        if (call.callGuest(8, kReloadTexture, 0x1dae1d0)) // group 0x11, no packet
            return;
    reloaded:
        r[2].ud[0] = 0x1ea0000;
        r[4].ud[0] = kMainChara;
        r[5].ud[0] = 0x11;
        if (call.callGuest(8, kTextureAnime, 0x1dae1e4))
            return;
    textureAnimated:
        r[2].ud[0] = 0x1ea0000;
        r[4].ud[0] = kMainChara;
        if (call.callGuest(8, kDraw, 0x1dae1f4))
            return;
    drawn:
        r[2].ud[0] = sx(world().dunPlayerChara);
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = sx(DC_FIELD(CCharacter, rootFrame, call.ram, r[2].uw[0]));
            if (r[2].ud[0] != 0)
            {
                r[1].ud[0] = 0x1dc0000;
                r[2].ud[0] = sx(btActStatus(call.ram).weaponDrawn);
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = 0x1c70000;
                    r[4].ud[0] = kTextures;
                    r[5] = {};
                    r[6].ud[0] = 0x1d;
                    if (call.callGuest(8, kReloadTexture, 0x1dae234)) // group 0x1D, no packet
                        return;
                companionReloaded:
                    r[4].ud[0] = sx(world().dunPlayerChara);
                    r[25].ud[0] = sx(DC_FIELD(CCharacter, vtable, call.ram, r[4].uw[0]));
                    r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xac));
                    if (call.callGuest(8, r[25].uw[0], 0x1dae248)) // its draw (virtual)
                        return;
                }
            }
        }
    companionDrawn:
        r[4].ud[0] = sx(sp + 0x1d0);
        if (call.callGuest(8, kSetAmbient, 0x1dae254))
            return;
    ambientBack:
        r[4].ud[0] = sx(sp + 0x40);
        r[5].ud[0] = sx(sp + 0xc0);
        if (call.callGuest(8, kCopyMatrix, 0x1dae264))
            return;
    lightBack:
        r[4].ud[0] = sx(sp + 0x80);
        r[5].ud[0] = sx(sp + 0x100);
        if (call.callGuest(8, kCopyMatrix, 0x1dae274))
            return;
    lightBack2:
        r[4].ud[0] = sx(sp + 0x40);
        r[5].ud[0] = sx(sp + 0x80);
        if (call.callGuest(8, kSetPLight, 0x1dae284))
            return;
    out:
        f[20] = word(call, call.sp());
        call.close(0x1e0, saves);
    }
    DC_OVERLAY_RESUMES(dun, 0x1dade10, 0x1dade64, 0x1dade74, 0x1dade84, 0x1dadea8, 0x1dadebc, 0x1dadee8, 0x1dadefc,
                       0x1dadf68, 0x1dadf74, 0x1dadf80, 0x1dadfd4, 0x1dae078, 0x1dae084, 0x1dae090, 0x1dae11c,
                       0x1dae13c, 0x1dae174, 0x1dae1ac, 0x1dae1b8, 0x1dae1d0, 0x1dae1e4, 0x1dae1f4, 0x1dae234,
                       0x1dae248, 0x1dae254, 0x1dae264, 0x1dae274, 0x1dae284);

    // void GameInit(): the dungeon's set-up: the dungeon's words cleared, its data loaded (LoadData, waiting a frame
    // between the steps: wait_now_loading_vsync), the base textures and the start logo (LoadBaseTexture,
    // LoadStartLogo), the memory map dumped (a debug print), the floor, the camera, the party and its status, the
    // lamp (its level cleared: dunLampLevel), the units and their lists, the effects; the textures named
    // ("wepready", "stayframe", "shadow_buf": dunStayFrameTexture, dunShadowBufTexture). Its words left guest RAM for
    // the native world (world.h: dun...). It waits for frames: DC_OVERLAY_WAITS (the check runs it as "on").
    DC_OVERLAY_ROUTINE(dun, 0x1dac1c0, "GameInit__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1dac1ec: goto L1dac1ec;
        case 0x1dac1fc: goto L1dac1fc;
        case 0x1dac220: goto L1dac220;
        case 0x1dac284: goto L1dac284;
        case 0x1dac29c: goto L1dac29c;
        case 0x1dac2b4: goto L1dac2b4;
        case 0x1dac2cc: goto L1dac2cc;
        case 0x1dac2e4: goto L1dac2e4;
        case 0x1dac2fc: goto L1dac2fc;
        case 0x1dac304: goto L1dac304;
        case 0x1dac318: goto L1dac318;
        case 0x1dac32c: goto L1dac32c;
        case 0x1dac344: goto L1dac344;
        case 0x1dac358: goto L1dac358;
        case 0x1dac36c: goto L1dac36c;
        case 0x1dac380: goto L1dac380;
        case 0x1dac394: goto L1dac394;
        case 0x1dac3a8: goto L1dac3a8;
        case 0x1dac3bc: goto L1dac3bc;
        case 0x1dac3d4: goto L1dac3d4;
        case 0x1dac3fc: goto L1dac3fc;
        case 0x1dac3e0: goto L1dac3e0;
        case 0x1dac434: goto L1dac434;
        case 0x1dac418: goto L1dac418;
        case 0x1dac45c: goto L1dac45c;
        case 0x1dac470: goto L1dac470;
        case 0x1dac490: goto L1dac490;
        case 0x1dac4a4: goto L1dac4a4;
        case 0x1dac4c4: goto L1dac4c4;
        case 0x1dac4d8: goto L1dac4d8;
        case 0x1dac4f0: goto L1dac4f0;
        case 0x1dac500: goto L1dac500;
        case 0x1dac518: goto L1dac518;
        case 0x1dac52c: goto L1dac52c;
        case 0x1dac54c: goto L1dac54c;
        case 0x1dac560: goto L1dac560;
        case 0x1dac578: goto L1dac578;
        case 0x1dac588: goto L1dac588;
        case 0x1dac5ac: goto L1dac5ac;
        case 0x1dac5c8: goto L1dac5c8;
        case 0x1dac5d4: goto L1dac5d4;
        case 0x1dac618: goto L1dac618;
        case 0x1dac690: goto L1dac690;
        case 0x1dac66c: goto L1dac66c;
        case 0x1dac6fc: goto L1dac6fc;
        case 0x1dac73c: goto L1dac73c;
        case 0x1dac764: goto L1dac764;
        case 0x1dac748: goto L1dac748;
        case 0x1dac7a8: goto L1dac7a8;
        case 0x1dac78c: goto L1dac78c;
        case 0x1dac7c4: goto L1dac7c4;
        case 0x1dac808: goto L1dac808;
        case 0x1dac860: goto L1dac860;
        case 0x1dac894: goto L1dac894;
        case 0x1dac86c: goto L1dac86c;
        case 0x1dac8b0: goto L1dac8b0;
        case 0x1dac8e8: goto L1dac8e8;
        case 0x1dac94c: goto L1dac94c;
        case 0x1dac9a0: goto L1dac9a0;
        case 0x1dac9a8: goto L1dac9a8;
        case 0x1dac9cc: goto L1dac9cc;
        case 0x1dac9ec: goto L1dac9ec;
        case 0x1dac9f4: goto L1dac9f4;
        case 0x1daca08: goto L1daca08;
        case 0x1daca10: goto L1daca10;
        case 0x1daca24: goto L1daca24;
        case 0x1daca2c: goto L1daca2c;
        case 0x1daca4c: goto L1daca4c;
        case 0x1daca60: goto L1daca60;
        case 0x1daca68: goto L1daca68;
        case 0x1daca7c: goto L1daca7c;
        case 0x1daca8c: goto L1daca8c;
        case 0x1daca98: goto L1daca98;
        case 0x1dacb04: goto L1dacb04;
        case 0x1dacc98: goto L1dacc98;
        case 0x1daccb0: goto L1daccb0;
        case 0x1dacd0c: goto L1dacd0c;
        case 0x1dacda4: goto L1dacda4;
        case 0x1daceac: goto L1daceac;
        case 0x1dacef8: goto L1dacef8;
        case 0x1dacf2c: goto L1dacf2c;
        case 0x1dacfac: goto L1dacfac;
        case 0x1dacff8: goto L1dacff8;
        case 0x1dad058: goto L1dad058;
        case 0x1dad1cc: goto L1dad1cc;
        case 0x1dad1e0: goto L1dad1e0;
        case 0x1dad1e8: goto L1dad1e8;
        case 0x1dad1fc: goto L1dad1fc;
        case 0x1dad210: goto L1dad210;
        case 0x1dad22c: goto L1dad22c;
        case 0x1dad240: goto L1dad240;
        case 0x1dad264: goto L1dad264;
        case 0x1dad274: goto L1dad274;
        case 0x1dad2a4: goto L1dad2a4;
        case 0x1dad2b8: goto L1dad2b8;
        case 0x1dad2c0: goto L1dad2c0;
        case 0x1dad2d4: goto L1dad2d4;
        case 0x1dad2f8: goto L1dad2f8;
        case 0x1dad308: goto L1dad308;
        case 0x1dad338: goto L1dad338;
        case 0x1dad340: goto L1dad340;
        case 0x1dad35c: goto L1dad35c;
        case 0x1dad370: goto L1dad370;
        case 0x1dad384: goto L1dad384;
        case 0x1dad398: goto L1dad398;
        case 0x1dad3a0: goto L1dad3a0;
        case 0x1dad3d8: goto L1dad3d8;
        case 0x1dad3e8: goto L1dad3e8;
        case 0x1dad3f8: goto L1dad3f8;
        case 0x1dad404: goto L1dad404;
        case 0x1dad4cc: goto L1dad4cc;
        case 0x1dad4ac: goto L1dad4ac;
        case 0x1dad4e8: goto L1dad4e8;
        case 0x1dad508: goto L1dad508;
        case 0x1dad514: goto L1dad514;
        case 0x1dad524: goto L1dad524;
        case 0x1dad548: goto L1dad548;
        case 0x1dad568: goto L1dad568;
        case 0x1dad57c: goto L1dad57c;
        case 0x1dad5a0: goto L1dad5a0;
        case 0x1dad5c4: goto L1dad5c4;
        case 0x1dad5d0: goto L1dad5d0;
        case 0x1dad5dc: goto L1dad5dc;
        case 0x1dad5e4: goto L1dad5e4;
        case 0x1dad5ec: goto L1dad5ec;
        case 0x1dad5f8: goto L1dad5f8;
        case 0x1dad60c: goto L1dad60c;
        case 0x1dad660: goto L1dad660;
        case 0x1dad69c: goto L1dad69c;
        case 0x1dad6c8: goto L1dad6c8;
        case 0x1dad6a8: goto L1dad6a8;
        case 0x1dad76c: goto L1dad76c;
        case 0x1dad77c: goto L1dad77c;
        case 0x1dad78c: goto L1dad78c;
        case 0x1dad7d0: goto L1dad7d0;
        case 0x1dad7f0: goto L1dad7f0;
        case 0x1dad810: goto L1dad810;
        case 0x1dad830: goto L1dad830;
        case 0x1dad848: goto L1dad848;
        case 0x1dad868: goto L1dad868;
        case 0x1dad870: goto L1dad870;
        case 0x1dad88c: goto L1dad88c;
        case 0x1dad8ec: goto L1dad8ec;
        case 0x1dad8fc: goto L1dad8fc;
        case 0x1dad910: goto L1dad910;
        case 0x1dad924: goto L1dad924;
        case 0x1dad92c: goto L1dad92c;
        case 0x1dad938: goto L1dad938;
        case 0x1dad940: goto L1dad940;
        default: break;
        }
        call.open(0x90, saves);
        w.dunClearedWord[1] = 0;
        w.dunPlayStarted = 0;
        w.dunAllDraw = 0;
        r[2].ud[0] = sx(world().mainDungeon);
        world().dunNumber = r[2].uw[0];
        r[4].ud[0] = sx(world().saveDataPtr);
        if (call.callGuest(8, 0x1581e0, 0x1dac1ec))
            return;
    L1dac1ec:
        world().dunStatus = r[2].uw[0];
        r[4].ud[0] = sx(world().dunStatus);
        if (call.callGuest(8, 0x1bede0, 0x1dac1fc))
            return;
    L1dac1fc:
        r[1].ud[0] = 0x1d50000;
        r[3].ud[0] = sx(btEventInfo(call.ram).noStatusRecover);
        r[2].ud[0] = 1;
        if (r[3].ud[0] != r[2].ud[0])
        {
            r[5].ud[0] = sx(world().dunStatus);
            r[4] = {};
            goto L1dac244;
        L1dac220:
            r[2].ud[0] = sx(r[4].uw[0] << 1);
            r[3].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] + 0x6)));
            half(call, r[3].uw[0] + 0x12) = static_cast<uint16_t>(r[2].uw[0]);
            r[2].ud[0] = sx(r[4].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
            word(call, r[2].uw[0] + 0x42c8) = 0;
            half(call, r[3].uw[0] + 0x42e0) = static_cast<uint16_t>(0);
            r[4].ud[0] = sx(r[4].uw[0] + 0x1);
        L1dac244:
            r[2].ud[0] = sd(r[4].ud[0]) < 6 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1dac220))
                    return;
                goto L1dac220;
            }
            r[2].ud[0] = sx(0xffffffff);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = sx(r[5].uw[0] + r[1].uw[0]);
            word(call, r[1].uw[0] - 0x74f0) = r[2].uw[0];
        }
        r[2].ud[0] = sx(world().dunNumber);
        r[3].ud[0] = sx(world().dunStatus);
        DC_FIELD(CDngStatusData, dungeon, call.ram, r[3].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
        r[2].ud[0] = 0x1e00000;
        r[4].ud[0] = 0x1df86b0;
        r[2].ud[0] = 0x1dc0000;
        r[5].ud[0] = 0x1dc2460;
        if (call.callGuest(8, 0x121840, 0x1dac284))
            return;
    L1dac284:
        r[2].ud[0] = 0x1e00000;
        r[4].ud[0] = 0x1df86f0;
        r[2].ud[0] = 0x1dc0000;
        r[5].ud[0] = 0x1dc24d0;
        if (call.callGuest(8, 0x121840, 0x1dac29c))
            return;
    L1dac29c:
        r[2].ud[0] = 0x1e00000;
        r[4].ud[0] = 0x1df8730;
        r[2].ud[0] = 0x1dc0000;
        r[5].ud[0] = 0x1dc24c0;
        if (call.callGuest(8, 0x121830, 0x1dac2b4))
            return;
    L1dac2b4:
        r[2].ud[0] = 0x1e00000;
        r[4].ud[0] = 0x1df8740;
        r[2].ud[0] = 0x1dc0000;
        r[5].ud[0] = 0x1dc2460;
        if (call.callGuest(8, 0x121840, 0x1dac2cc))
            return;
    L1dac2cc:
        r[2].ud[0] = 0x1e00000;
        r[4].ud[0] = 0x1df8780;
        r[2].ud[0] = 0x1dc0000;
        r[5].ud[0] = 0x1dc24d0;
        if (call.callGuest(8, 0x121840, 0x1dac2e4))
            return;
    L1dac2e4:
        r[2].ud[0] = 0x1e00000;
        r[4].ud[0] = 0x1df87c0;
        r[2].ud[0] = 0x1dc0000;
        r[5].ud[0] = 0x1dc24c0;
        if (call.callGuest(8, 0x121830, 0x1dac2fc))
            return;
    L1dac2fc:
        if (call.callGuest(8, 0x125990, 0x1dac304))
            return;
    L1dac304:
        r[2].ud[0] = 0x1f00000;
        r[4].ud[0] = 0x1f06640;
        r[5].ud[0] = 0x9470;
        if (call.callGuest(8, 0x125a90, 0x1dac318))
            return;
    L1dac318:
        r[2].ud[0] = 0x2b0000;
        r[4].ud[0] = 0x2ab020;
        r[5].ud[0] = 0x2710;
        if (call.callGuest(8, 0x125a90, 0x1dac32c))
            return;
    L1dac32c:
        r[2].ud[0] = 0x1f00000;
        r[4].ud[0] = 0x1f06660;
        r[2].ud[0] = 0x30000;
        r[5].ud[0] = r[2].ud[0] | 0x3450;
        if (call.callGuest(8, 0x125a90, 0x1dac344))
            return;
    L1dac344:
        r[2].ud[0] = 0x1f00000;
        r[4].ud[0] = 0x1f06690;
        r[5].ud[0] = 0xfde8;
        if (call.callGuest(8, 0x125a90, 0x1dac358))
            return;
    L1dac358:
        r[2].ud[0] = 0x2b0000;
        r[4].ud[0] = 0x2ab030;
        r[5].ud[0] = 0xb3b0;
        if (call.callGuest(8, 0x125a90, 0x1dac36c))
            return;
    L1dac36c:
        r[2].ud[0] = 0x1f00000;
        r[4].ud[0] = 0x1f06870;
        r[5].ud[0] = 0x88b8;
        if (call.callGuest(8, 0x125a90, 0x1dac380))
            return;
    L1dac380:
        r[2].ud[0] = 0x1f00000;
        r[4].ud[0] = 0x1f066a0;
        r[5].ud[0] = 0x2904;
        if (call.callGuest(8, 0x125a90, 0x1dac394))
            return;
    L1dac394:
        r[2].ud[0] = 0x1f00000;
        r[4].ud[0] = 0x1f066b0;
        r[5].ud[0] = 0xdac;
        if (call.callGuest(8, 0x125a90, 0x1dac3a8))
            return;
    L1dac3a8:
        r[2].ud[0] = 0x1f00000;
        r[4].ud[0] = 0x1f066c0;
        r[5].ud[0] = 0x1388;
        if (call.callGuest(8, 0x125a90, 0x1dac3bc))
            return;
    L1dac3bc:
        r[2].ud[0] = 0x1f00000;
        r[4].ud[0] = 0x1f06840;
        r[2].ud[0] = 0x10000;
        r[5].ud[0] = r[2].ud[0] | 0x86a0;
        if (call.callGuest(8, 0x125a90, 0x1dac3d4))
            return;
    L1dac3d4:
        r[16] = {};
        goto L1dac400;
    L1dac3e0:
        r[3].ud[0] = sx(r[16].uw[0] << 4);
        r[2].ud[0] = 0x1f00000;
        r[2].ud[0] = 0x1f067e0;
        r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[5].ud[0] = 0x9c5;
        if (call.callGuest(8, 0x125a90, 0x1dac3fc))
            return;
    L1dac3fc:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1dac400:
        r[2].ud[0] = sd(r[16].ud[0]) < 6 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dac3e0))
                return;
            goto L1dac3e0;
        }
        r[16] = {};
        goto L1dac438;
    L1dac418:
        r[3].ud[0] = sx(r[16].uw[0] << 4);
        r[2].ud[0] = 0x1f00000;
        r[2].ud[0] = 0x1f066e0;
        r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[5].ud[0] = 0x753;
        if (call.callGuest(8, 0x125a90, 0x1dac434))
            return;
    L1dac434:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1dac438:
        r[2].ud[0] = sd(r[16].ud[0]) < 16 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dac418))
                return;
            goto L1dac418;
        }
        r[2].ud[0] = 0x1f00000;
        r[4].ud[0] = 0x1f06650;
        r[2].ud[0] = 0xa0000;
        r[5].ud[0] = r[2].ud[0] | 0x7f80;
        if (call.callGuest(8, 0x125a90, 0x1dac45c))
            return;
    L1dac45c:
        r[4].ud[0] = 0x9344;
        r[2].ud[0] = 0x40000;
        r[5].ud[0] = r[2].ud[0] | 0x45c0;
        if (call.callGuest(8, 0x125ae0, 0x1dac470))
            return;
    L1dac470:
        r[2].ud[0] = sx(world().readBuffer);
        w.dunDataBuffer = r[2].uw[0];
        r[2].ud[0] = 0x42700000;
        f[12] = r[2].uw[0];
        r[2].ud[0] = 0x1dc0000;
        r[4].ud[0] = 0x1dc45e0;
        if (call.callGuest(8, 0x124b70, 0x1dac490))
            return;
    L1dac490:
        f[12] = 0;
        r[2].ud[0] = 0x1dc0000;
        r[4].ud[0] = 0x1dc45e0;
        if (call.callGuest(8, 0x124bb0, 0x1dac4a4))
            return;
    L1dac4a4:
        f[12] = 0;
        f[13] = f[12];
        f[14] = f[12];
        r[2].ud[0] = 0x1dc0000;
        r[4].ud[0] = 0x1dc45e0;
        if (call.callGuest(8, 0x124ae0, 0x1dac4c4))
            return;
    L1dac4c4:
        r[2].ud[0] = 0x1dc0000;
        r[4].ud[0] = 0x1dc45e0;
        r[5].ud[0] = 0xa;
        if (call.callGuest(8, 0x1247d0, 0x1dac4d8))
            return;
    L1dac4d8:
        r[2].ud[0] = 0x41000000;
        f[12] = r[2].uw[0];
        r[2].ud[0] = 0x1dc0000;
        r[4].ud[0] = 0x1dc45e0;
        if (call.callGuest(8, 0x124650, 0x1dac4f0))
            return;
    L1dac4f0:
        r[2].ud[0] = 0x1dc0000;
        r[4].ud[0] = 0x1dc45e0;
        if (call.callGuest(8, 0x124b00, 0x1dac500))
            return;
    L1dac500:
        r[2].ud[0] = 0x42700000;
        f[12] = r[2].uw[0];
        r[2].ud[0] = 0x1dc0000;
        r[4].ud[0] = 0x1dc48e0;
        if (call.callGuest(8, 0x124b70, 0x1dac518))
            return;
    L1dac518:
        f[12] = 0;
        r[2].ud[0] = 0x1dc0000;
        r[4].ud[0] = 0x1dc48e0;
        if (call.callGuest(8, 0x124bb0, 0x1dac52c))
            return;
    L1dac52c:
        f[12] = 0;
        f[13] = f[12];
        f[14] = f[12];
        r[2].ud[0] = 0x1dc0000;
        r[4].ud[0] = 0x1dc48e0;
        if (call.callGuest(8, 0x124ae0, 0x1dac54c))
            return;
    L1dac54c:
        r[2].ud[0] = 0x1dc0000;
        r[4].ud[0] = 0x1dc48e0;
        r[5].ud[0] = 0xa;
        if (call.callGuest(8, 0x1247d0, 0x1dac560))
            return;
    L1dac560:
        r[2].ud[0] = 0x41000000;
        f[12] = r[2].uw[0];
        r[2].ud[0] = 0x1dc0000;
        r[4].ud[0] = 0x1dc48e0;
        if (call.callGuest(8, 0x124650, 0x1dac578))
            return;
    L1dac578:
        r[2].ud[0] = 0x1dc0000;
        r[4].ud[0] = 0x1dc48e0;
        if (call.callGuest(8, 0x124b00, 0x1dac588))
            return;
    L1dac588:
        r[2].ud[0] = 0x1dc0000;
        r[2].ud[0] = 0x1dc45e0;
        world().dunCamera = r[2].uw[0];
        r[2].ud[0] = 0x1dc0000;
        r[2].ud[0] = 0x1dc4be0;
        world().nowDngMap = r[2].uw[0];
        r[4].ud[0] = sx(world().nowDngMap);
        if (call.callGuest(8, 0x1cc490, 0x1dac5ac))
            return;
    L1dac5ac:
        r[2].ud[0] = 0x1f00000;
        r[4].ud[0] = 0x1f00150;
        r[2].ud[0] = 0x1f00000;
        r[5].ud[0] = 0x1f00340;
        r[6].ud[0] = 0x60;
        if (call.callGuest(8, 0x167820, 0x1dac5c8))
            return;
    L1dac5c8:
        r[4] = {};
        goto L1dac600;
    L1dac5d4:
        r[3].ud[0] = sx(r[4].uw[0] << 6);
        r[2].ud[0] = 0x1df0000;
        r[2].ud[0] = 0x1df36b0;
        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        byte(call, r[3].uw[0]) = static_cast<uint8_t>(0);
        r[2].ud[0] = sx(0xffffffff);
        word(call, r[3].uw[0] + 0x20) = r[2].uw[0];
        word(call, r[3].uw[0] + 0x1c) = r[2].uw[0];
        word(call, r[3].uw[0] + 0x34) = 0;
        word(call, r[3].uw[0] + 0x3c) = 0;
        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
    L1dac600:
        r[2].ud[0] = sd(r[4].ud[0]) < 64 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dac5d4))
                return;
            goto L1dac5d4;
        }
        r[4] = {};
        goto L1dac644;
    L1dac618:
        r[3].ud[0] = sx(r[4].uw[0] << 6);
        r[2].ud[0] = 0x1df0000;
        r[2].ud[0] = 0x1df36b0;
        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        word(call, r[3].uw[0] + 0x1000) = 0;
        word(call, r[3].uw[0] + 0x1034) = 0;
        word(call, r[3].uw[0] + 0x1038) = 0;
        word(call, r[3].uw[0] + 0x1030) = 0;
        r[2].ud[0] = sx(0xffffffff);
        word(call, r[3].uw[0] + 0x103c) = r[2].uw[0];
        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
    L1dac644:
        r[2].ud[0] = sd(r[4].ud[0]) < 96 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dac618))
                return;
            goto L1dac618;
        }
        r[2].ud[0] = 0x1df0000;
        r[2].ud[0] = 0x1df36b0;
        world().dunEventMan = r[2].uw[0];
        w.dunMapCalc = 0;
        r[16] = {};
        goto L1dac6bc;
    L1dac66c:
        r[2].ud[0] = 0x11b0;
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
        r[2].ud[0] = 0x1de0000;
        r[2].ud[0] = 0x1de6200;
        r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xc4));
        if (call.callGuest(8, r[25].uw[0], 0x1dac690))
            return;
    L1dac690:
        r[4].ud[0] = sx(r[16].uw[0] << 2);
        r[2].ud[0] = 0x1df0000;
        r[2].ud[0] = 0x1df3640;
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        word(call, r[2].uw[0]) = 0;
        r[3].ud[0] = 3;
        r[2].ud[0] = 0x1df0000;
        r[2].ud[0] = 0x1df3670;
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        word(call, r[2].uw[0]) = r[3].uw[0];
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1dac6bc:
        r[2].ud[0] = sd(r[16].ud[0]) < 12 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dac66c))
                return;
            goto L1dac66c;
        }
        r[1].ud[0] = 0x1df0000;
        dranMapField(call.ram).wordD4A0 = 0;
        r[1].ud[0] = 0x1df0000;
        dranMapField(call.ram).wordD4A4 = 0;
        r[2].ud[0] = 0x1de0000;
        r[2].ud[0] = 0x1de6200;
        world().nowDranMapField = r[2].uw[0];
        r[2].ud[0] = 0x1f00000;
        r[2].ud[0] = 0x1efc140;
        world().dunCollision = r[2].uw[0];
        r[4] = {};
        goto L1dac714;
    L1dac6fc:
        r[3].ud[0] = sx(r[4].uw[0] << 2);
        r[2].ud[0] = 0x1ed0000;
        r[2].ud[0] = 0x1ec8910;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        word(call, r[2].uw[0]) = 0;
        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
    L1dac714:
        r[2].ud[0] = sd(r[4].ud[0]) < 12 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dac6fc))
                return;
            goto L1dac6fc;
        }
        r[2].ud[0] = 0x1ed0000;
        r[2].ud[0] = 0x1ec8540;
        w.dunShots = r[2].uw[0];
        r[1].ud[0] = 0x1ec0000;
        healEffect(call.ram).busy = 0;
        if (call.callGuest(8, 0x1af360, 0x1dac73c))
            return;
    L1dac73c:
        r[16] = {};
        goto L1dac768;
    L1dac748:
        r[2].ud[0] = 0xa160;
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
        r[2].ud[0] = 0x1ed0000;
        r[2].ud[0] = 0x1ec8940;
        r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        if (call.callGuest(8, 0x1ae440, 0x1dac764))
            return;
    L1dac764:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1dac768:
        r[2].ud[0] = sd(r[16].ud[0]) < 5 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dac748))
                return;
            goto L1dac748;
        }
        r[2].ud[0] = 0x1ed0000;
        r[2].ud[0] = 0x1ec8940;
        world().dunMonsterData = r[2].uw[0];
        r[16] = {};
        goto L1dac7ac;
    L1dac78c:
        r[2].ud[0] = 0xa160;
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
        r[2].ud[0] = 0x1e60000;
        r[2].ud[0] = 0x1e5b380;
        r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        if (call.callGuest(8, 0x1ae440, 0x1dac7a8))
            return;
    L1dac7a8:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1dac7ac:
        r[2].ud[0] = sd(r[16].ud[0]) < 5 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dac78c))
                return;
            goto L1dac78c;
        }
        r[4] = {};
        goto L1dac7f0;
    L1dac7c4:
        r[3].ud[0] = 1;
        r[5].ud[0] = sx(r[4].uw[0] << 2);
        r[2].ud[0] = 0x1f00000;
        r[2].ud[0] = 0x1efb230;
        r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
        word(call, r[2].uw[0]) = r[3].uw[0];
        r[2].ud[0] = 0x1f00000;
        r[2].ud[0] = 0x1efb2b0;
        r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
        word(call, r[2].uw[0]) = 0;
        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
    L1dac7f0:
        r[2].ud[0] = sd(r[4].ud[0]) < 16 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dac7c4))
                return;
            goto L1dac7c4;
        }
        r[4] = {};
        goto L1dac838;
    L1dac808:
        r[3].ud[0] = 1;
        r[5].ud[0] = sx(r[4].uw[0] << 2);
        r[2].ud[0] = 0x1f00000;
        r[2].ud[0] = 0x1efbcf0;
        r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
        word(call, r[2].uw[0]) = r[3].uw[0];
        r[3].ud[0] = sx(0xffffffff);
        r[2].ud[0] = 0x1f00000;
        r[2].ud[0] = 0x1efbef0;
        r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
        word(call, r[2].uw[0]) = r[3].uw[0];
        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
    L1dac838:
        r[2].ud[0] = sd(r[4].ud[0]) < 64 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dac808))
                return;
            goto L1dac808;
        }
        r[1].ud[0] = 0x1f00000;
        ozumondFire(call.ram).firstFlame = 0;
        w.btEscapeShown = 0;
        r[2].ud[0] = 0x1ec0000;
        r[4].ud[0] = 0x1ebdae0;
        if (call.callGuest(8, 0x1b35d0, 0x1dac860))
            return;
    L1dac860:
        r[16] = {};
        goto L1dac898;
    L1dac86c:
        r[2].ud[0] = sx(r[16].uw[0] << 4);
        r[3].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] << 5);
        r[2].ud[0] = 0x1ec0000;
        r[2].ud[0] = 0x1ebe140;
        r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        if (call.callGuest(8, 0x1b35d0, 0x1dac894))
            return;
    L1dac894:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1dac898:
        r[2].ud[0] = sd(r[16].ud[0]) < 16 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dac86c))
                return;
            goto L1dac86c;
        }
        r[5] = {};
        goto L1dac8cc;
    L1dac8b0:
        r[4].ud[0] = sx(0xffffffff);
        r[3].ud[0] = sx(r[5].uw[0] << 2);
        r[2].ud[0] = 0x1f00000;
        r[2].ud[0] = 0x1efc100;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        word(call, r[2].uw[0]) = r[4].uw[0];
        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
    L1dac8cc:
        r[2].ud[0] = sd(r[5].ud[0]) < 16 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dac8b0))
                return;
            goto L1dac8b0;
        }
        w.dunSeStopped = 0;
        r[3] = {};
        goto L1dac918;
    L1dac8e8:
        r[2].ud[0] = sx(r[3].uw[0] << 1);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[4].ud[0] = sx(r[2].uw[0] << 5);
        r[2].ud[0] = 0x1ec0000;
        r[2].ud[0] = 0x1ec799c;
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        word(call, r[2].uw[0]) = 0;
        r[2].ud[0] = 0x1ec0000;
        r[2].ud[0] = 0x1ec7950;
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        word(call, r[2].uw[0]) = 0;
        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
    L1dac918:
        r[2].ud[0] = sd(r[3].ud[0]) < 32 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dac8e8))
                return;
            goto L1dac8e8;
        }
        r[2].ud[0] = 0x1ec0000;
        r[2].ud[0] = 0x1ec7940;
        world().dunHitValues = r[2].uw[0];
        r[1].ud[0] = 0x1e00000;
        mainMonstorUnit(call.ram).word48 = 0;
        r[1].ud[0] = 0x1e00000;
        mainMonstorUnit(call.ram).currentUnit = 0;
        r[5] = {};
        goto L1dac974;
    L1dac94c:
        r[3].ud[0] = sx(r[5].uw[0] << 4);
        r[2].ud[0] = 0x1f00000;
        r[2].ud[0] = 0x1f066e0;
        r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[3].ud[0] = sx(r[5].uw[0] << 2);
        r[2].ud[0] = 0x1e00000;
        r[2].ud[0] = 0x1df87d0;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        word(call, r[2].uw[0]) = r[4].uw[0];
        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
    L1dac974:
        r[2].ud[0] = sd(r[5].ud[0]) < 16 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dac94c))
                return;
            goto L1dac94c;
        }
        r[2].ud[0] = sx(0xffffffff);
        r[1].ud[0] = 0x1e00000;
        mainMonstorUnit(call.ram).pendingEvent = r[2].uw[0];
        r[2].ud[0] = 0x1e00000;
        r[4].ud[0] = 0x1df87d0;
        r[5] = {};
        if (call.callGuest(8, 0x1df9f0, 0x1dac9a0))
            return;
    L1dac9a0:
        if (call.callGuest(8, 0x1e67a0, 0x1dac9a8))
            return;
    L1dac9a8:
        r[2].ud[0] = 0x1e00000;
        r[2].ud[0] = 0x1df87d0;
        world().nowMonstorUnit = r[2].uw[0];
        r[2].ud[0] = 0x1ea0000;
        r[2].ud[0] = 0x1ea7590;
        world().nowWeaponHave = r[2].uw[0];
        r[4].ud[0] = sx(world().nowWeaponHave);
        if (call.callGuest(8, 0x225aa0, 0x1dac9cc))
            return;
    L1dac9cc:
        world().dunEventMode = 0;
        r[2].ud[0] = 0xffffffffbf800000ull;
        r[1].ud[0] = 0x1d40000;
        edEventInfo(call.ram).projection = r[2].uw[0];
        r[1].ud[0] = 0x1d40000;
        edEventInfo(call.ram).screenFilter = 0;
        if (call.callGuest(8, 0x1896d0, 0x1dac9ec))
            return;
    L1dac9ec:
        if (call.callGuest(8, 0x1b5640, 0x1dac9f4))
            return;
    L1dac9f4:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = 0x3fe0;
        if (call.callGuest(8, 0x130fc0, 0x1daca08))
            return;
    L1daca08:
        if (call.callGuest(8, 0x1dabd80, 0x1daca10)) // LoadBaseTexture
            return;
    L1daca10:
        r[5].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1dc0000;
        r[4].ud[0] = 0x1dc2d78;
        if (call.callGuest(8, 0x22bb40, 0x1daca24))
            return;
    L1daca24:
        if (call.callGuest(8, 0x153f70, 0x1daca2c))
            return;
    L1daca2c:
        r[5].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[6].ud[0] = sx(0xffffffff);
        r[7] = {};
        r[8] = {};
        if (call.callGuest(8, 0x132ba0, 0x1daca4c))
            return;
    L1daca4c:
        r[5].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1dc0000;
        r[4].ud[0] = 0x1dc2d88;
        if (call.callGuest(8, 0x22bb40, 0x1daca60))
            return;
    L1daca60:
        if (call.callGuest(8, 0x153f70, 0x1daca68))
            return;
    L1daca68:
        r[5].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        if (call.callGuest(8, 0x132930, 0x1daca7c))
            return;
    L1daca7c:
        r[2].ud[0] = 0x1ec0000;
        r[4].ud[0] = 0x1ec5060;
        if (call.callGuest(8, 0x1d5340, 0x1daca8c))
            return;
    L1daca8c:
        r[4] = {};
        goto L1dacac4;
    L1daca98:
        r[3].ud[0] = sx(0xffffffff);
        r[5].ud[0] = sx(r[4].uw[0] << 2);
        r[2].ud[0] = 0x1ec0000;
        r[2].ud[0] = 0x1ec7874;
        r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
        word(call, r[2].uw[0]) = r[3].uw[0];
        r[2].ud[0] = 0x1ec0000;
        r[2].ud[0] = 0x1ec7884;
        r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
        word(call, r[2].uw[0]) = r[3].uw[0];
        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
    L1dacac4:
        r[2].ud[0] = sd(r[4].ud[0]) < 4 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1daca98))
                return;
            goto L1daca98;
        }
        r[2].ud[0] = sx(0xffffffff);
        r[1].ud[0] = 0x1ec0000;
        activeItem(call.ram).modelHandle = r[2].uw[0];
        r[2].ud[0] = 1;
        r[1].ud[0] = 0x1ec0000;
        activeItem(call.ram).selectedSlot = r[2].uw[0];
        r[2].ud[0] = 0x1ec0000;
        r[2].ud[0] = 0x1ec5060;
        r[1].ud[0] = 0x1ec0000;
        activeItem(call.ram).modelMan = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        if (call.callGuest(8, 0x1d3ed0, 0x1dacb04))
            return;
    L1dacb04:
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).attackRunning = 0;
        r[2].ud[0] = sx(0xffffffff);
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).lastMotion = r[2].uw[0];
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).lastMotion2 = r[2].uw[0];
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).motion = 0;
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).jumping = 0;
        r[2].ud[0] = 0x42c80000;
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).gauge = r[2].uw[0];
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).ozumondPending = 0;
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).gaugeFullBlink = 0;
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).hitRecover = 0;
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).attackGuard = 0;
        r[3].ud[0] = 1;
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).shadowOn = r[3].uw[0];
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).weaponDrawn = r[3].uw[0];
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).effectStarted = 0;
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).word60 = 0;
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).padOn = static_cast<uint16_t>(r[3].uw[0]);
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).half66 = static_cast<uint16_t>(r[3].uw[0]);
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).pushed = 0;
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).word6C = 0;
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).attackProtect = 0;
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).frozen = 0;
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).keepAnimated = 0;
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).inHealZone = static_cast<uint16_t>(0);
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).attackKind = 0;
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).ozumondPending = 0;
        r[2].ud[0] = 0xa;
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).comboTimer = r[2].uw[0];
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).charaChanged = 0;
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).comboWindow = 0;
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).comboQueued = 0;
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).lungeX = 0;
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).lungeY = 0;
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).lungeZ = 0;
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).lungeW = 0;
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).lungeSpeed = 0;
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).lungeDecay = 0;
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).hurtFrames = static_cast<uint16_t>(0);
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).hurtShake = static_cast<uint16_t>(0);
        r[2].ud[0] = 0xe10;
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).sinceAttack = r[2].uw[0];
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).shakeFrames = 0;
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).camFastFrames = 0;
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).bombWait = static_cast<uint16_t>(0);
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).gaugeGainBlock = static_cast<uint16_t>(0);
        r[1].ud[0] = 0x1d40000;
        edEventInfo(call.ram).npcDraw = r[3].uw[0];
        r[1].ud[0] = 0x1d40000;
        edEventInfo(call.ram).npcDrawShadow = r[3].uw[0];
        r[2].ud[0] = 2;
        w.dunInitState = r[2].uw[0];
        w.dunFloorKeep = 0;
        w.dunClearedWord[2] = 0;
        r[2].ud[0] = 0x43000000;
        f[12] = r[2].uw[0];
        r[2].ud[0] = 0x1dc0000;
        r[4].ud[0] = 0x1dc4bd0;
        if (call.callGuest(8, 0x13e650, 0x1dacc98))
            return;
    L1dacc98:
        r[2].ud[0] = 0x3f800000;
        f[12] = r[2].uw[0];
        r[2].ud[0] = 0x1dc0000;
        r[4].ud[0] = 0x1dc4bd0;
        if (call.callGuest(8, 0x13e630, 0x1daccb0))
            return;
    L1daccb0:
        r[3].ud[0] = sx(world().languageCode);
        r[2].ud[0] = 1;
        if (r[3].ud[0] != r[2].ud[0])
        {
            if (r[3].ud[0] != 0)
            {
                goto L1dacce8;
            }
            r[2].ud[0] = 0x20;
            world().dunActionButton = r[2].uw[0];
            r[2].ud[0] = 0x40;
            w.dunMenuButton = r[2].uw[0];
        }
        else
        {
        L1dacce8:
            r[2].ud[0] = 0x40;
            world().dunActionButton = r[2].uw[0];
            r[2].ud[0] = 0x20;
            w.dunMenuButton = r[2].uw[0];
        }
        r[2].ud[0] = 0x1eb0000;
        r[4].ud[0] = 0x1eb6420;
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x14da60, 0x1dacd0c))
            return;
    L1dacd0c:
        r[1].ud[0] = 0x1eb0000;
        dngMes1(call.ram).endCursor = 0;
        r[5].ud[0] = 1;
        r[1].ud[0] = 0x1eb0000;
        dngMes1(call.ram).centerText = r[5].uw[0];
        r[2].ud[0] = 0x1a;
        r[1].ud[0] = 0x1eb0000;
        dngMes1(call.ram).fontTexture = r[2].uw[0];
        r[1].ud[0] = 0x1eb0000;
        dngMes1(call.ram).fitToText = r[5].uw[0];
        r[2].ud[0] = 0xf;
        r[1].ud[0] = 0x1eb0000;
        dngMes1(call.ram).maxCols = r[2].uw[0];
        r[2].ud[0] = 3;
        r[1].ud[0] = 0x1eb0000;
        dngMes1(call.ram).maxRows = r[2].uw[0];
        r[2].ud[0] = 0x30;
        r[1].ud[0] = 0x1eb0000;
        dngMes1(call.ram).x = r[2].uw[0];
        r[2].ud[0] = 0x170;
        r[1].ud[0] = 0x1eb0000;
        dngMes1(call.ram).y = r[2].uw[0];
        r[2].ud[0] = 0xb;
        r[1].ud[0] = 0x1eb0000;
        dngMes1(call.ram).cellW = r[2].uw[0];
        r[2].ud[0] = 0x16;
        r[1].ud[0] = 0x1eb0000;
        dngMes1(call.ram).cellH = r[2].uw[0];
        r[1].ud[0] = 0x1eb0000;
        dngMes1(call.ram).frameStyle = 0;
        r[2].ud[0] = 0x1d00000;
        r[2].ud[0] = 0x1cf8b40;
        r[1].ud[0] = 0x1eb0000;
        dngMes1(call.ram).glyphBuf = r[2].uw[0];
        r[2].ud[0] = 0x1eb0000;
        r[4].ud[0] = 0x1eb7be0;
        if (call.callGuest(8, 0x14da60, 0x1dacda4))
            return;
    L1dacda4:
        r[1].ud[0] = 0x1ec0000;
        dngMes2(call.ram).endCursor = 0;
        r[3].ud[0] = 1;
        r[1].ud[0] = 0x1ec0000;
        dngMes2(call.ram).centerText = r[3].uw[0];
        r[2].ud[0] = 0x1a;
        r[1].ud[0] = 0x1ec0000;
        dngMes2(call.ram).fontTexture = r[2].uw[0];
        r[1].ud[0] = 0x1eb0000;
        dngMes2(call.ram).fitToText = 0;
        r[2].ud[0] = 0xf;
        r[1].ud[0] = 0x1eb0000;
        dngMes2(call.ram).maxCols = r[2].uw[0];
        r[2].ud[0] = 3;
        r[1].ud[0] = 0x1eb0000;
        dngMes2(call.ram).maxRows = r[2].uw[0];
        r[2].ud[0] = 0x140;
        r[1].ud[0] = 0x1eb0000;
        dngMes2(call.ram).x = r[2].uw[0];
        r[2].ud[0] = 0x15a;
        r[1].ud[0] = 0x1eb0000;
        dngMes2(call.ram).y = r[2].uw[0];
        r[2].ud[0] = 0xb;
        r[1].ud[0] = 0x1eb0000;
        dngMes2(call.ram).cellW = r[2].uw[0];
        r[2].ud[0] = 0x16;
        r[1].ud[0] = 0x1eb0000;
        dngMes2(call.ram).cellH = r[2].uw[0];
        r[2].ud[0] = 0x1d00000;
        r[2].ud[0] = 0x1cf8c40;
        r[1].ud[0] = 0x1ec0000;
        dngMes2(call.ram).glyphBuf = r[2].uw[0];
        r[2].ud[0] = 0x46;
        r[1].ud[0] = 0x1ec0000;
        dngMesStb(call.ram).cols = r[2].uw[0];
        r[2].ud[0] = 0xa;
        r[1].ud[0] = 0x1ec0000;
        dngMesStb(call.ram).rows = r[2].uw[0];
        r[1].ud[0] = 0x1ec0000;
        dngMesStb(call.ram).lineCount = 0;
        r[1].ud[0] = 0x1ec0000;
        dngMesStb(call.ram).textWidthPx = 0;
        r[1].ud[0] = 0x1ec0000;
        dngMesStb(call.ram).textHeightPx = 0;
        r[1].ud[0] = 0x1ec0000;
        dngMesStb(call.ram).fade = 0;
        r[1].ud[0] = 0x1ec0000;
        dngMesStb(call.ram).fadeIn = r[3].uw[0];
        r[1].ud[0] = 0x1ec0000;
        f[0] = dngMesStb(call.ram).textSpeedNormal;
        r[1].ud[0] = 0x1ec0000;
        dngMesStb(call.ram).textSpeed = f[0];
        r[1].ud[0] = 0x1ec0000;
        dngMesStb(call.ram).pageEnd = 0;
        r[1].ud[0] = 0x1ec0000;
        dngMesStb(call.ram).shownChars = 0;
        r[1].ud[0] = 0x1ec0000;
        dngMesStb(call.ram).entriesDone = 0;
        r[1].ud[0] = 0x1ec0000;
        dngMesStb(call.ram).pageStart = 0;
        r[1].ud[0] = 0x1ec0000;
        dngMesStb(call.ram).pageLast = 0;
        r[2].ud[0] = 0x1ec0000;
        r[4].ud[0] = 0x1eb93a0;
        if (call.callGuest(8, 0x14f590, 0x1daceac))
            return;
    L1daceac:
        r[1].ud[0] = 0x1ec0000;
        r[2].ud[0] = sx(dngMesStb(call.ram).clutNow);
        r[1].ud[0] = 0x1ec0000;
        dngMesStb(call.ram).clutDefault = r[2].uw[0];
        r[1].ud[0] = 0x1ec0000;
        dngMesStb(call.ram).waitFrames = 0;
        r[1].ud[0] = 0x1ec0000;
        dngMesStb(call.ram).pageFrames = 0;
        r[1].ud[0] = 0x1ec0000;
        dngMesStb(call.ram).pageAutoFrames = 0;
        r[2].ud[0] = sx(0xffffffff);
        r[1].ud[0] = 0x1ec0000;
        dngMesStb(call.ram).mesId = r[2].uw[0];
        r[2].ud[0] = 0x80;
        r[1].ud[0] = 0x1ec0000;
        dngMesStb(call.ram).alpha = r[2].uw[0];
        r[5] = {};
        goto L1dacf14;
    L1dacef8:
        r[4].ud[0] = sx(0xffffffff);
        r[3].ud[0] = sx(r[5].uw[0] << 2);
        r[2].ud[0] = 0x1ec0000;
        r[2].ud[0] = 0x1ebaa80;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        word(call, r[2].uw[0]) = r[4].uw[0];
        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
    L1dacf14:
        r[2].ud[0] = sd(r[5].ud[0]) < 10 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dacef8))
                return;
            goto L1dacef8;
        }
        r[4] = {};
        goto L1dacf44;
    L1dacf2c:
        r[3].ud[0] = sx(r[4].uw[0] << 2);
        r[2].ud[0] = 0x1ec0000;
        r[2].ud[0] = 0x1ebaaa8;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        word(call, r[2].uw[0]) = 0;
        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
    L1dacf44:
        r[2].ud[0] = sd(r[4].ud[0]) < 8 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dacf2c))
                return;
            goto L1dacf2c;
        }
        r[1].ud[0] = 0x1ec0000;
        dngMesStb(call.ram).number = 0;
        r[1].ud[0] = 0x1ec0000;
        dngMesStb(call.ram).numberSigned = 0;
        r[2].ud[0] = 1;
        r[1].ud[0] = 0x1ec0000;
        dngMesStb(call.ram).numberZero = r[2].uw[0];
        r[1].ud[0] = 0x1ec0000;
        dngMesStb(call.ram).numberNarrow = 0;
        r[2].ud[0] = sx(0xffffffff);
        r[1].ud[0] = 0x1ec0000;
        dngMesStb(call.ram).extraW = r[2].uw[0];
        r[1].ud[0] = 0x1ec0000;
        dngMesStb(call.ram).extraH = r[2].uw[0];
        r[1].ud[0] = 0x1ec0000;
        dngMesStb(call.ram).cursorLine = r[2].uw[0];
        r[1].ud[0] = 0x1ec0000;
        dngMesStb(call.ram).cursorY = 0;
        r[1].ud[0] = 0x1ec0000;
        dngMesStb(call.ram).cursorOnly = 0;
        r[4] = {};
        goto L1dacfd8;
    L1dacfac:
        r[3].ud[0] = sx(0xffffffff);
        r[5].ud[0] = sx(r[4].uw[0] << 3);
        r[2].ud[0] = 0x1ec0000;
        r[2].ud[0] = 0x1ebaaf0;
        r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
        word(call, r[2].uw[0]) = r[3].uw[0];
        r[2].ud[0] = 0x1ec0000;
        r[2].ud[0] = 0x1ebaaf4;
        r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
        word(call, r[2].uw[0]) = r[3].uw[0];
        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
    L1dacfd8:
        r[2].ud[0] = sd(r[4].ud[0]) < 10 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dacfac))
                return;
            goto L1dacfac;
        }
        r[2].ud[0] = 0x1ec0000;
        r[4].ud[0] = 0x1eb93a0;
        r[5].ud[0] = 4;
        if (call.callGuest(8, 0x14da60, 0x1dacff8))
            return;
    L1dacff8:
        r[2].ud[0] = 0x15;
        r[1].ud[0] = 0x1ec0000;
        dngMesStb(call.ram).maxCols = r[2].uw[0];
        r[2].ud[0] = 4;
        r[1].ud[0] = 0x1ec0000;
        dngMesStb(call.ram).maxRows = r[2].uw[0];
        r[2].ud[0] = 0x3f800000;
        r[1].ud[0] = 0x1ec0000;
        dngMesStb(call.ram).textSpeed = r[2].uw[0];
        r[1].ud[0] = 0x1ec0000;
        dngMesStb(call.ram).textSpeedNormal = r[2].uw[0];
        r[1].ud[0] = 0x1ec0000;
        dngMesStb(call.ram).fadeStep = r[2].uw[0];
        r[1].ud[0] = 0x1ec0000;
        dngMesStb(call.ram).endCursor = 0;
        r[2].ud[0] = 0x1a;
        r[1].ud[0] = 0x1ec0000;
        dngMesStb(call.ram).fontTexture = r[2].uw[0];
        r[1].ud[0] = 0x1ec0000;
        dngMesStb(call.ram).tailOn = 0;
        r[2].ud[0] = 0xffffffff80bf0000ull;
        r[4].ud[0] = r[2].ud[0] | 0xbfbf;
        if (call.callGuest(8, 0x14ca10, 0x1dad058))
            return;
    L1dad058:
        r[2].ud[0] = r[2].ud[0] & 0xff;
        r[1].ud[0] = 0x1ec0000;
        dngMesStb(call.ram).clutDefault = r[2].uw[0];
        r[2].ud[0] = 0xf;
        r[1].ud[0] = 0x1ec0000;
        dngMesStb(call.ram).maxCols = r[2].uw[0];
        r[6].ud[0] = 0xc;
        r[1].ud[0] = 0x1ec0000;
        dngMesStb(call.ram).cellW = r[6].uw[0];
        r[5].ud[0] = 0x18;
        r[1].ud[0] = 0x1ec0000;
        dngMesStb(call.ram).cellH = r[5].uw[0];
        r[2].ud[0] = 0x1d00000;
        r[2].ud[0] = 0x1cf8d40;
        r[1].ud[0] = 0x1ec0000;
        dngMesStb(call.ram).glyphBuf = r[2].uw[0];
        r[1].ud[0] = 0x1ec0000;
        btEventMes0(call.ram).cellW = r[6].uw[0];
        r[2].ud[0] = 0x14;
        r[1].ud[0] = 0x1ec0000;
        btEventMes0(call.ram).cellH = r[2].uw[0];
        r[2].ud[0] = 0x15;
        r[1].ud[0] = 0x1ec0000;
        btEventMes0(call.ram).maxCols = r[2].uw[0];
        r[2].ud[0] = 4;
        r[1].ud[0] = 0x1ec0000;
        btEventMes0(call.ram).maxRows = r[2].uw[0];
        f[1] = gpWord(call, -0x7f84);
        r[1].ud[0] = 0x1ec0000;
        btEventMes0(call.ram).textSpeed = f[1];
        r[1].ud[0] = 0x1ec0000;
        btEventMes0(call.ram).textSpeedNormal = f[1];
        r[4].ud[0] = 0x1a;
        r[1].ud[0] = 0x1ec0000;
        btEventMes0(call.ram).fontTexture = r[4].uw[0];
        r[1].ud[0] = 0x1ec0000;
        btEventMes0(call.ram).frameStyle = 0;
        r[1].ud[0] = 0x1ec0000;
        btEventMes0(call.ram).endCursor = 0;
        r[3].ud[0] = 1;
        r[1].ud[0] = 0x1ec0000;
        btEventMes0(call.ram).centerText = r[3].uw[0];
        f[0] = gpWord(call, -0x7f80);
        r[1].ud[0] = 0x1ec0000;
        btEventMes0(call.ram).fadeStep = f[0];
        r[1].ud[0] = 0x1ec0000;
        btEventMes0(call.ram).endCursor = r[3].uw[0];
        r[2].ud[0] = 0x1d00000;
        r[2].ud[0] = 0x1cf8b40;
        r[1].ud[0] = 0x1ec0000;
        btEventMes0(call.ram).glyphBuf = r[2].uw[0];
        r[2].ud[0] = 0x16;
        r[1].ud[0] = 0x1ec0000;
        btEventMes1(call.ram).maxCols = r[2].uw[0];
        r[2].ud[0] = 5;
        r[1].ud[0] = 0x1ec0000;
        btEventMes1(call.ram).maxRows = r[2].uw[0];
        r[1].ud[0] = 0x1ec0000;
        btEventMes1(call.ram).cellW = r[6].uw[0];
        r[1].ud[0] = 0x1ec0000;
        btEventMes1(call.ram).cellH = r[5].uw[0];
        r[1].ud[0] = 0x1ec0000;
        btEventMes1(call.ram).textSpeed = f[1];
        r[1].ud[0] = 0x1ec0000;
        btEventMes1(call.ram).textSpeedNormal = f[1];
        r[1].ud[0] = 0x1ec0000;
        btEventMes1(call.ram).fontTexture = r[4].uw[0];
        r[1].ud[0] = 0x1ec0000;
        btEventMes1(call.ram).frameStyle = 0;
        r[1].ud[0] = 0x1ec0000;
        btEventMes1(call.ram).endCursor = 0;
        r[1].ud[0] = 0x1ec0000;
        btEventMes1(call.ram).centerText = r[3].uw[0];
        r[1].ud[0] = 0x1ec0000;
        btEventMes1(call.ram).fadeStep = f[0];
        r[1].ud[0] = 0x1ec0000;
        btEventMes1(call.ram).endCursor = r[3].uw[0];
        r[2].ud[0] = 0x1d00000;
        r[2].ud[0] = 0x1cf8c40;
        r[1].ud[0] = 0x1ec0000;
        btEventMes1(call.ram).glyphBuf = r[2].uw[0];
        r[1].ud[0] = 0x1f00000;
        r[2].ud[0] = sx(btMesBuffer(call.ram).used);
        r[3].ud[0] = sx(r[2].uw[0] << 4);
        r[1].ud[0] = 0x1f00000;
        r[2].ud[0] = sx(btMesBuffer(call.ram).base);
        r[16].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[4].ud[0] = sx(call.sp() + 0x20);
        r[2].ud[0] = 0x1dc0000;
        r[5].ud[0] = 0x1dc2da0;
        r[6].ud[0] = sx(world().languageCode);
        if (call.callGuest(8, 0x105058, 0x1dad1cc))
            return;
    L1dad1cc:
        r[4].ud[0] = sx(call.sp() + 0x20);
        r[5] = r[16];
        r[6].ud[0] = sx(call.sp() + 0x8c);
        if (call.callGuest(8, 0x13f360, 0x1dad1e0))
            return;
    L1dad1e0:
        if (call.callGuest(8, 0x153f70, 0x1dad1e8))
            return;
    L1dad1e8:
        r[2].ud[0] = 0x1eb0000;
        r[4].ud[0] = 0x1eb6420;
        r[5] = r[16];
        if (call.callGuest(8, 0x14da00, 0x1dad1fc))
            return;
    L1dad1fc:
        r[2].ud[0] = 0x1eb0000;
        r[4].ud[0] = 0x1eb7be0;
        r[5] = r[16];
        if (call.callGuest(8, 0x14da00, 0x1dad210))
            return;
    L1dad210:
        r[2].ud[0] = 0x1eb0000;
        r[4].ud[0] = 0x1eb7be0;
        r[5] = r[16];
        r[2].ud[0] = 0x1d00000;
        r[6].ud[0] = 0x1cf8c40;
        if (call.callGuest(8, 0x20eb80, 0x1dad22c))
            return;
    L1dad22c:
        r[2].ud[0] = 0x1ec0000;
        r[4].ud[0] = 0x1ebab60;
        r[5] = r[16];
        if (call.callGuest(8, 0x14da00, 0x1dad240))
            return;
    L1dad240:
        r[2].ud[0] = sx(word(call, call.sp() + 0x8c));
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 6));
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        r[2].ud[0] = sx(r[2].uw[0] << 6);
        r[5].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 4));
        r[2].ud[0] = 0x1f00000;
        r[4].ud[0] = 0x1f066a0;
        if (call.callGuest(8, 0x1278a0, 0x1dad264))
            return;
    L1dad264:
        r[2].ud[0] = 0x1f00000;
        r[4].ud[0] = 0x1f066a0;
        if (call.callGuest(8, 0x127980, 0x1dad274))
            return;
    L1dad274:
        r[1].ud[0] = 0x1f00000;
        r[2].ud[0] = sx(btMesBuffer(call.ram).used);
        r[3].ud[0] = sx(r[2].uw[0] << 4);
        r[1].ud[0] = 0x1f00000;
        r[2].ud[0] = sx(btMesBuffer(call.ram).base);
        r[16].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[4].ud[0] = sx(call.sp() + 0x20);
        r[2].ud[0] = 0x1dc0000;
        r[5].ud[0] = 0x1dc2dd0;
        r[6].ud[0] = sx(world().languageCode);
        if (call.callGuest(8, 0x105058, 0x1dad2a4))
            return;
    L1dad2a4:
        r[4].ud[0] = sx(call.sp() + 0x20);
        r[5] = r[16];
        r[6].ud[0] = sx(call.sp() + 0x8c);
        if (call.callGuest(8, 0x13f360, 0x1dad2b8))
            return;
    L1dad2b8:
        if (call.callGuest(8, 0x153f70, 0x1dad2c0))
            return;
    L1dad2c0:
        r[2].ud[0] = 0x1ec0000;
        r[4].ud[0] = 0x1ebc320;
        r[5] = r[16];
        if (call.callGuest(8, 0x14da00, 0x1dad2d4))
            return;
    L1dad2d4:
        r[2].ud[0] = sx(word(call, call.sp() + 0x8c));
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 6));
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        r[2].ud[0] = sx(r[2].uw[0] << 6);
        r[5].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 4));
        r[2].ud[0] = 0x1f00000;
        r[4].ud[0] = 0x1f066a0;
        if (call.callGuest(8, 0x1278a0, 0x1dad2f8))
            return;
    L1dad2f8:
        r[2].ud[0] = 0x1f00000;
        r[4].ud[0] = 0x1f066a0;
        if (call.callGuest(8, 0x127980, 0x1dad308))
            return;
    L1dad308:
        r[1].ud[0] = 0x1f00000;
        r[2].ud[0] = sx(btMesBuffer(call.ram).used);
        r[3].ud[0] = sx(r[2].uw[0] << 4);
        r[1].ud[0] = 0x1f00000;
        r[2].ud[0] = sx(btMesBuffer(call.ram).base);
        r[16].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = 0x1dc0000;
        r[4].ud[0] = 0x1dc2e00;
        r[5] = r[16];
        r[6].ud[0] = sx(call.sp() + 0x8c);
        if (call.callGuest(8, 0x13f360, 0x1dad338))
            return;
    L1dad338:
        if (call.callGuest(8, 0x153f70, 0x1dad340))
            return;
    L1dad340:
        r[2].ud[0] = sx(word(call, call.sp() + 0x8c));
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 4));
        r[5].ud[0] = sx(r[2].uw[0] + 0x1);
        r[2].ud[0] = 0x1f00000;
        r[4].ud[0] = 0x1f066a0;
        if (call.callGuest(8, 0x1278a0, 0x1dad35c))
            return;
    L1dad35c:
        r[2].ud[0] = 0x1eb0000;
        r[4].ud[0] = 0x1eb6420;
        r[5].ud[0] = sx(world().systemMesEntry);
        if (call.callGuest(8, 0x14da30, 0x1dad370))
            return;
    L1dad370:
        r[2].ud[0] = 0x1eb0000;
        r[4].ud[0] = 0x1eb7be0;
        r[5].ud[0] = sx(world().systemMesEntry);
        if (call.callGuest(8, 0x14da30, 0x1dad384))
            return;
    L1dad384:
        r[2].ud[0] = 0x1ec0000;
        r[4].ud[0] = 0x1ebab60;
        r[5] = r[16];
        if (call.callGuest(8, 0x14da30, 0x1dad398))
            return;
    L1dad398:
        if (call.callGuest(8, 0x1600d0, 0x1dad3a0))
            return;
    L1dad3a0:
        r[3].ud[0] = sx(0xffffffff);
        r[1].ud[0] = 0x1ea0000;
        dngMessMan(call.ram).messageId = r[3].uw[0];
        r[1].ud[0] = 0x1ea0000;
        dngMessMan(call.ram).framesLeft = 0;
        r[2].ud[0] = 1;
        r[1].ud[0] = 0x1ea0000;
        dngMessMan(call.ram).pending = r[2].uw[0];
        w.dunLockTarget = r[3].uw[0];
        w.dunLockTarget2 = r[3].uw[0];
        r[2].ud[0] = 0x1ea0000;
        r[4].ud[0] = 0x1ea4080;
        if (call.callGuest(8, 0x1399d0, 0x1dad3d8))
            return;
    L1dad3d8:
        r[2].ud[0] = 0x1ea0000;
        r[4].ud[0] = 0x1ea5230;
        if (call.callGuest(8, 0x1399d0, 0x1dad3e8))
            return;
    L1dad3e8:
        r[2].ud[0] = 0x1ea0000;
        r[4].ud[0] = 0x1ea63e0;
        if (call.callGuest(8, 0x1399d0, 0x1dad3f8))
            return;
    L1dad3f8:
        r[4] = {};
        goto L1dad41c;
    L1dad404:
        r[3].ud[0] = sx(r[4].uw[0] << 2);
        r[2].ud[0] = 0x1e60000;
        r[2].ud[0] = 0x1e593d0;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        word(call, r[2].uw[0]) = 0;
        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
    L1dad41c:
        r[2].ud[0] = sd(r[4].ud[0]) < 32 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dad404))
                return;
            goto L1dad404;
        }
        r[2].ud[0] = 0x40;
        r[1].ud[0] = 0x1e60000;
        weaponFx(call.ram).colorR2 = static_cast<uint8_t>(r[2].uw[0]);
        r[1].ud[0] = 0x1e60000;
        weaponFx(call.ram).colorR = static_cast<uint8_t>(r[2].uw[0]);
        r[1].ud[0] = 0x1e60000;
        weaponFx(call.ram).colorG2 = static_cast<uint8_t>(r[2].uw[0]);
        r[1].ud[0] = 0x1e60000;
        weaponFx(call.ram).colorG = static_cast<uint8_t>(r[2].uw[0]);
        r[1].ud[0] = 0x1e60000;
        weaponFx(call.ram).colorB2 = static_cast<uint8_t>(r[2].uw[0]);
        r[1].ud[0] = 0x1e60000;
        weaponFx(call.ram).colorB = static_cast<uint8_t>(r[2].uw[0]);
        r[2].ud[0] = 6;
        r[1].ud[0] = 0x1e60000;
        weaponFx(call.ram).glowR2 = static_cast<uint8_t>(r[2].uw[0]);
        r[1].ud[0] = 0x1e60000;
        weaponFx(call.ram).glowR = static_cast<uint8_t>(r[2].uw[0]);
        r[1].ud[0] = 0x1e60000;
        weaponFx(call.ram).glowG2 = static_cast<uint8_t>(r[2].uw[0]);
        r[1].ud[0] = 0x1e60000;
        weaponFx(call.ram).glowG = static_cast<uint8_t>(r[2].uw[0]);
        r[1].ud[0] = 0x1e60000;
        weaponFx(call.ram).glowB2 = static_cast<uint8_t>(r[2].uw[0]);
        r[1].ud[0] = 0x1e60000;
        weaponFx(call.ram).glowB = static_cast<uint8_t>(r[2].uw[0]);
        r[1].ud[0] = 0x1e60000;
        weaponFx(call.ram).word520 = 0;
        r[1].ud[0] = 0x1e60000;
        weaponFx(call.ram).word524 = 0;
        r[16] = {};
        goto L1dad4d0;
    L1dad4ac:
        r[2].ud[0] = sx(r[16].uw[0] << 5);
        r[2].ud[0] = sx(r[2].uw[0] - r[16].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] << 6);
        r[2].ud[0] = 0x1e60000;
        r[2].ud[0] = 0x1e59480;
        r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        if (call.callGuest(8, 0x1b7800, 0x1dad4cc))
            return;
    L1dad4cc:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1dad4d0:
        r[2].ud[0] = sd(r[16].ud[0]) < 4 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dad4ac))
                return;
            goto L1dad4ac;
        }
        r[4].ud[0] = sx(world().readBuffer);
        if (call.callGuest(8, 0x159630, 0x1dad4e8))
            return;
    L1dad4e8:
        r[1].ud[0] = 0x1d40000;
        r[2].ud[0] = sx(edEventInfo(call.ram).mapJumpBgmPlay);
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = sx(world().dunNumber);
            r[4].ud[0] = sx(r[2].uw[0] + 0x64);
            if (call.callGuest(8, 0x159960, 0x1dad508))
                return;
        L1dad508:
            r[4] = {};
            if (call.callGuest(8, 0x159b30, 0x1dad514))
                return;
        }
    L1dad514:
        r[2].ud[0] = sx(world().dunNumber);
        r[4].ud[0] = sx(r[2].uw[0] + 0x64);
        if (call.callGuest(8, 0x15a4f0, 0x1dad524))
            return;
    L1dad524:
        r[3].ud[0] = sx(world().dunNumber);
        r[2].ud[0] = 6;
        if (r[3].ud[0] == r[2].ud[0])
        {
            r[4].ud[0] = 0x3d;
            r[5] = {};
            r[6] = {};
            if (call.callGuest(8, 0x15a6b0, 0x1dad548))
                return;
        }
    L1dad548:
        r[2].ud[0] = sx(world().dunNumber);
        if (r[2].ud[0] == 0)
        {
            r[4].ud[0] = 0x3d;
            r[5] = {};
            r[6] = {};
            if (call.callGuest(8, 0x15a6b0, 0x1dad568))
                return;
        L1dad568:
            r[4].ud[0] = 0x35;
            r[5] = {};
            r[6] = {};
            if (call.callGuest(8, 0x15a6b0, 0x1dad57c))
                return;
        }
    L1dad57c:
        r[3].ud[0] = sx(world().dunNumber);
        r[2].ud[0] = 2;
        if (r[3].ud[0] == r[2].ud[0])
        {
            r[4].ud[0] = 0x41;
            r[5] = {};
            r[6] = {};
            if (call.callGuest(8, 0x15a6b0, 0x1dad5a0))
                return;
        }
    L1dad5a0:
        r[2].ud[0] = sx(world().dunNumber);
        r[2].ud[0] = sd(r[2].ud[0]) < 3 ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[4].ud[0] = 0x42;
            r[5] = {};
            r[6] = {};
            if (call.callGuest(8, 0x15a6b0, 0x1dad5c4))
                return;
        }
    L1dad5c4:
        r[4] = {};
        if (call.callGuest(8, 0x15b110, 0x1dad5d0))
            return;
    L1dad5d0:
        r[4] = {};
        if (call.callGuest(8, 0x15b1e0, 0x1dad5dc))
            return;
    L1dad5dc:
        if (call.callGuest(8, 0x1b7620, 0x1dad5e4))
            return;
    L1dad5e4:
        if (call.callGuest(8, 0x1dba930, 0x1dad5ec)) // LoadData
            return;
    L1dad5ec:
        r[4].ud[0] = sx(world().dunNumber);
        if (call.callGuest(8, 0x1dc1180, 0x1dad5f8)) // LoadStartLogo
            return;
    L1dad5f8:
        r[2].ud[0] = 0x3f800000;
        f[12] = r[2].uw[0];
        r[4].ud[0] = 8;
        if (call.callGuest(8, 0x162cc0, 0x1dad60c))
            return;
    L1dad60c:
        w.dunLampState = 0;
        w.dunLampLevel = 0;
        w.dunMiniFlag = 0;
        world().dunHudFlag3 = 0;
        w.dunHudFlag2 = 0;
        world().dunHudFlag4 = 0;
        w.dunHudFlag = 0;
        w.btSmallBoxShown = 0;
        w.btBigBoxShown = 0;
        w.btGateKeyShown = 0;
        w.dunPaused = 0;
        world().dunBattleTold = 0;
        r[4].ud[0] = sx(world().dunNumber);
        r[2].ud[0] = sx(world().dunStatus);
        r[2].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0] + 0x42bf)));
        r[2].ud[0] = sx(0xffffffff);
        if (r[3].ud[0] == r[2].ud[0])
        {
            if (call.callGuest(8, 0x1c09c0, 0x1dad660))
                return;
        }
    L1dad660:
        r[2].ud[0] = sx(world().dunStatus);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x74f8) = 0;
        r[2].ud[0] = sx(world().dunStatus);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x74f4) = 0;
        r[2].ud[0] = sx(world().dunStatus);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[2].uw[0])));
        w.dunSelectChara = r[2].uw[0];
        r[2].ud[0] = 0x20;
        w.dunFloorTitleStep = r[2].uw[0];
        if (call.callGuest(8, 0x1b0260, 0x1dad69c))
            return;
    L1dad69c:
        r[16] = {};
        goto L1dad6cc;
    L1dad6a8:
        r[2].ud[0] = sx(r[16].uw[0] << 1);
        r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] << 6);
        r[2].ud[0] = 0x1f00000;
        r[2].ud[0] = 0x1effed0;
        r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        if (call.callGuest(8, 0x1d61b0, 0x1dad6c8))
            return;
    L1dad6c8:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1dad6cc:
        r[2].ud[0] = sd(r[16].ud[0]) < 3 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dad6a8))
                return;
            goto L1dad6a8;
        }
        r[2].ud[0] = 0x1f00000;
        r[2].ud[0] = 0x1effed0;
        w.dunBombEffects = r[2].uw[0];
        r[1].ud[0] = 0x1f00000;
        shockWave(call.ram).active = 0;
        r[2].ud[0] = 0x1f00000;
        r[2].ud[0] = 0x1f00110;
        w.dunBombLight = r[2].uw[0];
        r[1].ud[0] = 0x1eb0000;
        bombInfo(call.ram).aiming = 0;
        w.dunMenuOpen = 0;
        r[3].ud[0] = 1;
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).charaOn = r[3].uw[0];
        w.dunEyeCameraOn = 0;
        world().dunItemSlot = r[3].uw[0];
        r[2].ud[0] = sx(0xffffffff);
        w.dunLockOn = r[2].uw[0];
        w.dunLockOn2 = 0;
        r[2].ud[0] = sx(world().dunStatus);
        r[4].ud[0] = sx(DC_FIELD(CDngStatusData, minimapMode, call.ram, r[2].uw[0]));
        r[2].ud[0] = 3;
        if (r[4].ud[0] != r[2].ud[0])
        {
            w.dunMiniMapStatus = r[3].uw[0];
            w.dunMiniMapSaved = r[3].uw[0];
        }
        else
        {
            w.dunMiniMapStatus = 0;
            w.dunMiniMapSaved = 0;
        }
        r[2].ud[0] = 1;
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).charaOn = r[2].uw[0];
        world().dunWeaponFlag = 0;
        w.dunSetWord = r[2].uw[0];
        if (call.callGuest(8, 0x1dc0ff0, 0x1dad76c))
            return;
    L1dad76c:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        if (call.callGuest(8, 0x12b8f0, 0x1dad77c))
            return;
    L1dad77c:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        if (call.callGuest(8, 0x12b930, 0x1dad78c))
            return;
    L1dad78c:
        world().dunTarget = 0;
        r[6].ud[0] = sx(0xffffffff);
        world().dunLockOnIndex = r[6].uw[0];
        r[1].ud[0] = 0x1e60000;
        enemyLifeGage(call.ram).targetSet = 0;
        r[2].ud[0] = 1;
        r[1].ud[0] = 0x1e60000;
        enemyLifeGage(call.ram).barEnabled = r[2].uw[0];
        w.dunExitFloor = 0;
        w.dunExitDungeon = 0;
        w.dunClearedWord[0] = 0;
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[2].ud[0] = 0x1dc0000;
        r[5].ud[0] = 0x1dc2e18;
        if (call.callGuest(8, 0x1312d0, 0x1dad7d0))
            return;
    L1dad7d0:
        w.dunWepReadyTexture = r[2].uw[0];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[2].ud[0] = 0x1dc0000;
        r[5].ud[0] = 0x1dc2e28;
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x1dad7f0))
            return;
    L1dad7f0:
        w.dunStayFrameTexture = r[2].uw[0];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[2].ud[0] = 0x1dc0000;
        r[5].ud[0] = 0x1dc2e38;
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x1dad810))
            return;
    L1dad810:
        w.dunShadowBufTexture = r[2].uw[0];
        r[2].ud[0] = sx(world().dunNumber);
        r[6].ud[0] = sx(r[2].uw[0] + 0x1);
        r[4].ud[0] = sx(call.sp() + 0x60);
        r[2].ud[0] = 0x1dc0000;
        r[5].ud[0] = 0x1dc2e48;
        if (call.callGuest(8, 0x105058, 0x1dad830))
            return;
    L1dad830:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = sx(call.sp() + 0x60);
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x1dad848))
            return;
    L1dad848:
        world().dunFreeMapTexture = r[2].uw[0];
        r[2].ud[0] = sx(world().dunFreeMapTexture);
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = 0x1dc0000;
            r[4].ud[0] = 0x1dc2e58;
            if (call.callGuest(8, 0x104698, 0x1dad868))
                return;
        }
    L1dad868:
        if (call.callGuest(8, 0x1b20c0, 0x1dad870))
            return;
    L1dad870:
        r[3].ud[0] = sx(world().nowDngMap);
        r[2].ud[0] = 0x40800000;
        DC_FIELD(DngMap, viewLevel, call.ram, r[3].uw[0]) = r[2].uw[0];
        r[4].ud[0] = sx(world().dunStatus);
        r[5] = {};
        if (call.callGuest(8, 0x1bd900, 0x1dad88c))
            return;
    L1dad88c:
        r[3].ud[0] = sx(world().dunStatus);
        r[2].ud[0] = sx(0xffffffff);
        DC_FIELD(CDngStatusData, lastFloor, call.ram, r[3].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
        r[2].ud[0] = 0x1dc0000;
        r[2].ud[0] = 0x1dc2e68;
        r[1].ud[0] = 0x1eb0000;
        dbgMsg(call.ram).texName = r[2].uw[0];
        r[2].ud[0] = 0x20;
        r[1].ud[0] = 0x1eb0000;
        dbgMsg(call.ram).x = r[2].uw[0];
        r[2].ud[0] = 0x50;
        r[1].ud[0] = 0x1eb0000;
        dbgMsg(call.ram).y = r[2].uw[0];
        r[2].ud[0] = 0x100;
        r[1].ud[0] = 0x1eb0000;
        dbgMsg(call.ram).boxW = r[2].uw[0];
        r[2].ud[0] = 0xe0;
        r[1].ud[0] = 0x1eb0000;
        dbgMsg(call.ram).boxH = r[2].uw[0];
        r[2].ud[0] = 0x60;
        r[1].ud[0] = 0x1eb0000;
        dbgMsg(call.ram).texAlpha = r[2].uw[0];
        if (call.callGuest(8, 0x1b46f0, 0x1dad8ec))
            return;
    L1dad8ec:
        r[2].ud[0] = 0x1eb0000;
        r[4].ud[0] = 0x1eb60d0;
        if (call.callGuest(8, 0x170260, 0x1dad8fc))
            return;
    L1dad8fc:
        r[2].ud[0] = 0x1eb0000;
        r[4].ud[0] = 0x1ea8300;
        r[5].ud[0] = sx(w.dunKaraModel);
        if (call.callGuest(8, 0x1d74e0, 0x1dad910))
            return;
    L1dad910:
        w.btItemIconLoaded = 0;
        w.dunCamSpeedSet = 0;
        w.dunMoveReset = 0;
        if (call.callGuest(8, 0x1bb060, 0x1dad924))
            return;
    L1dad924:
        if (call.callGuest(8, 0x1bb310, 0x1dad92c))
            return;
    L1dad92c:
        r[4].ud[0] = sx(world().dunNumber);
        if (call.callGuest(8, 0x1bb260, 0x1dad938))
            return;
    L1dad938:
        if (call.callGuest(8, 0x1dac070, 0x1dad940)) // MemoryMapDump
            return;
    L1dad940:
        r[3].ud[0] = 1;
        w.dunMenuMode = r[3].uw[0];
        r[3].ud[0] = 0x64;
        r[1].ud[0] = 0x1d50000;
        btEventInfo(call.ram).nextEvent = r[3].uw[0];
        r[1].ud[0] = 0x1d50000;
        btEventInfo(call.ram).scriptReload = 0;
        r[3].ud[0] = 0x190;
        w.dunMode = r[3].uw[0];
        call.close(0x90, saves);
    }
    DC_OVERLAY_RESUMES(dun, 0x1dac1c0, 0x1dac1ec, 0x1dac1fc, 0x1dac220, 0x1dac284, 0x1dac29c, 0x1dac2b4, 0x1dac2cc,
                            0x1dac2e4, 0x1dac2fc, 0x1dac304, 0x1dac318, 0x1dac32c, 0x1dac344, 0x1dac358, 0x1dac36c,
                            0x1dac380, 0x1dac394, 0x1dac3a8, 0x1dac3bc, 0x1dac3d4, 0x1dac3fc, 0x1dac3e0, 0x1dac434,
                            0x1dac418, 0x1dac45c, 0x1dac470, 0x1dac490, 0x1dac4a4, 0x1dac4c4, 0x1dac4d8, 0x1dac4f0,
                            0x1dac500, 0x1dac518, 0x1dac52c, 0x1dac54c, 0x1dac560, 0x1dac578, 0x1dac588, 0x1dac5ac,
                            0x1dac5c8, 0x1dac5d4, 0x1dac618, 0x1dac690, 0x1dac66c, 0x1dac6fc, 0x1dac73c, 0x1dac764,
                            0x1dac748, 0x1dac7a8, 0x1dac78c, 0x1dac7c4, 0x1dac808, 0x1dac860, 0x1dac894, 0x1dac86c,
                            0x1dac8b0, 0x1dac8e8, 0x1dac94c, 0x1dac9a0, 0x1dac9a8, 0x1dac9cc, 0x1dac9ec, 0x1dac9f4,
                            0x1daca08, 0x1daca10, 0x1daca24, 0x1daca2c, 0x1daca4c, 0x1daca60, 0x1daca68, 0x1daca7c,
                            0x1daca8c, 0x1daca98, 0x1dacb04, 0x1dacc98, 0x1daccb0, 0x1dacd0c, 0x1dacda4, 0x1daceac,
                            0x1dacef8, 0x1dacf2c, 0x1dacfac, 0x1dacff8, 0x1dad058, 0x1dad1cc, 0x1dad1e0, 0x1dad1e8,
                            0x1dad1fc, 0x1dad210, 0x1dad22c, 0x1dad240, 0x1dad264, 0x1dad274, 0x1dad2a4, 0x1dad2b8,
                            0x1dad2c0, 0x1dad2d4, 0x1dad2f8, 0x1dad308, 0x1dad338, 0x1dad340, 0x1dad35c, 0x1dad370,
                            0x1dad384, 0x1dad398, 0x1dad3a0, 0x1dad3d8, 0x1dad3e8, 0x1dad3f8, 0x1dad404, 0x1dad4cc,
                            0x1dad4ac, 0x1dad4e8, 0x1dad508, 0x1dad514, 0x1dad524, 0x1dad548, 0x1dad568, 0x1dad57c,
                            0x1dad5a0, 0x1dad5c4, 0x1dad5d0, 0x1dad5dc, 0x1dad5e4, 0x1dad5ec, 0x1dad5f8, 0x1dad60c,
                            0x1dad660, 0x1dad69c, 0x1dad6c8, 0x1dad6a8, 0x1dad76c, 0x1dad77c, 0x1dad78c, 0x1dad7d0,
                            0x1dad7f0, 0x1dad810, 0x1dad830, 0x1dad848, 0x1dad868, 0x1dad870, 0x1dad88c, 0x1dad8ec,
                            0x1dad8fc, 0x1dad910, 0x1dad924, 0x1dad92c, 0x1dad938, 0x1dad940);
    DC_OVERLAY_WAITS(dun, 0x1dac1c0);

    // void MainDraw(): one frame of the dungeon's drawing: the fog, the background colour and the ambient
    // (MGSetFogParm, MGSetBGColor, MGSetAmbient), the floor's map and its parts, the party and the units
    // (CCharacter::Draw, CMotionModel::Draw), the shots and the hit marks; the minigames' models while shown (the gate
    // key, the escape, the Atla short get, the small and big treasure boxes: btGateKeyShown, btEscapeShown,
    // btAtraShortStarted, btSmallBoxShown, btBigBoxShown, the item btItemModel), four parts spinning (dunDrawSpin,
    // function statics within pi or 2 pi), the lamp (dunLampState), the 2D sprites (set2DSprite after
    // CTextureManager::ReloadTexture: the active weapon and items, the "wepready" texture: dunWepReadyTexture), the
    // message windows, the fade. Like the original it calls the MG library's GS register setters (MGSetGsZBUF,
    // MGSetGsALPHA) through the guest code; nothing here adds a GS use. Its words left guest RAM for the native world
    // (world.h: dun..., bt...).
    DC_OVERLAY_ROUTINE(dun, 0x1dae2a0, "MainDraw__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {18, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1dae2d0: goto L1dae2d0;
        case 0x1dae2e0: goto L1dae2e0;
        case 0x1dae2ec: goto L1dae2ec;
        case 0x1dae300: goto L1dae300;
        case 0x1dae310: goto L1dae310;
        case 0x1dae31c: goto L1dae31c;
        case 0x1dae334: goto L1dae334;
        case 0x1dae364: goto L1dae364;
        case 0x1dae36c: goto L1dae36c;
        case 0x1dae374: goto L1dae374;
        case 0x1dae380: goto L1dae380;
        case 0x1dae3ac: goto L1dae3ac;
        case 0x1dae3bc: goto L1dae3bc;
        case 0x1dae480: goto L1dae480;
        case 0x1dae4b4: goto L1dae4b4;
        case 0x1dae4d4: goto L1dae4d4;
        case 0x1dae4e4: goto L1dae4e4;
        case 0x1dae5a8: goto L1dae5a8;
        case 0x1dae5dc: goto L1dae5dc;
        case 0x1dae600: goto L1dae600;
        case 0x1dae608: goto L1dae608;
        case 0x1dae610: goto L1dae610;
        case 0x1dae62c: goto L1dae62c;
        case 0x1dae640: goto L1dae640;
        case 0x1dae650: goto L1dae650;
        case 0x1dae660: goto L1dae660;
        case 0x1dae68c: goto L1dae68c;
        case 0x1dae69c: goto L1dae69c;
        case 0x1dae6a8: goto L1dae6a8;
        case 0x1dae6d4: goto L1dae6d4;
        case 0x1dae6e4: goto L1dae6e4;
        case 0x1dae704: goto L1dae704;
        case 0x1dae720: goto L1dae720;
        case 0x1dae754: goto L1dae754;
        case 0x1dae778: goto L1dae778;
        case 0x1dae78c: goto L1dae78c;
        case 0x1dae79c: goto L1dae79c;
        case 0x1dae7a4: goto L1dae7a4;
        case 0x1dae7cc: goto L1dae7cc;
        case 0x1dae7f0: goto L1dae7f0;
        case 0x1dae814: goto L1dae814;
        case 0x1dae838: goto L1dae838;
        case 0x1dae88c: goto L1dae88c;
        case 0x1dae8a0: goto L1dae8a0;
        case 0x1dae8ec: goto L1dae8ec;
        case 0x1dae928: goto L1dae928;
        case 0x1dae934: goto L1dae934;
        case 0x1dae974: goto L1dae974;
        case 0x1dae8b8: goto L1dae8b8;
        case 0x1dae990: goto L1dae990;
        case 0x1dae9a0: goto L1dae9a0;
        case 0x1dae9b8: goto L1dae9b8;
        case 0x1dae9c0: goto L1dae9c0;
        case 0x1dae9dc: goto L1dae9dc;
        case 0x1daea10: goto L1daea10;
        case 0x1daea1c: goto L1daea1c;
        case 0x1daea50: goto L1daea50;
        case 0x1daea78: goto L1daea78;
        case 0x1daea8c: goto L1daea8c;
        case 0x1daeaa0: goto L1daeaa0;
        case 0x1daead0: goto L1daead0;
        case 0x1daeae0: goto L1daeae0;
        case 0x1daeb10: goto L1daeb10;
        case 0x1daeaec: goto L1daeaec;
        case 0x1daeb48: goto L1daeb48;
        case 0x1daeb2c: goto L1daeb2c;
        case 0x1daeb7c: goto L1daeb7c;
        case 0x1daeb68: goto L1daeb68;
        case 0x1daeb98: goto L1daeb98;
        case 0x1daebac: goto L1daebac;
        case 0x1daebc4: goto L1daebc4;
        case 0x1daebd4: goto L1daebd4;
        case 0x1daec00: goto L1daec00;
        case 0x1daec18: goto L1daec18;
        case 0x1daec48: goto L1daec48;
        case 0x1daec58: goto L1daec58;
        case 0x1daec7c: goto L1daec7c;
        case 0x1daec88: goto L1daec88;
        case 0x1daeca0: goto L1daeca0;
        case 0x1daecb8: goto L1daecb8;
        case 0x1daecc8: goto L1daecc8;
        case 0x1daece0: goto L1daece0;
        case 0x1daecf4: goto L1daecf4;
        case 0x1daed04: goto L1daed04;
        case 0x1daed60: goto L1daed60;
        case 0x1daed8c: goto L1daed8c;
        case 0x1daed98: goto L1daed98;
        case 0x1daeda4: goto L1daeda4;
        case 0x1daedb4: goto L1daedb4;
        case 0x1daedd8: goto L1daedd8;
        case 0x1daede8: goto L1daede8;
        case 0x1daedfc: goto L1daedfc;
        case 0x1daee0c: goto L1daee0c;
        case 0x1daee68: goto L1daee68;
        case 0x1daee8c: goto L1daee8c;
        case 0x1daeea4: goto L1daeea4;
        case 0x1daeeb0: goto L1daeeb0;
        case 0x1daeed4: goto L1daeed4;
        case 0x1daeee8: goto L1daeee8;
        case 0x1daeefc: goto L1daeefc;
        case 0x1daef10: goto L1daef10;
        case 0x1daef24: goto L1daef24;
        case 0x1daef34: goto L1daef34;
        case 0x1daef58: goto L1daef58;
        case 0x1daef68: goto L1daef68;
        case 0x1daef74: goto L1daef74;
        case 0x1daef8c: goto L1daef8c;
        case 0x1daefb0: goto L1daefb0;
        case 0x1daefd4: goto L1daefd4;
        case 0x1daf04c: goto L1daf04c;
        case 0x1daf0c4: goto L1daf0c4;
        case 0x1daf0d0: goto L1daf0d0;
        case 0x1daf100: goto L1daf100;
        case 0x1daf124: goto L1daf124;
        case 0x1daf13c: goto L1daf13c;
        case 0x1daf14c: goto L1daf14c;
        case 0x1daf180: goto L1daf180;
        case 0x1daf1fc: goto L1daf1fc;
        case 0x1daf288: goto L1daf288;
        case 0x1daf2ac: goto L1daf2ac;
        case 0x1daf2b8: goto L1daf2b8;
        case 0x1daf2dc: goto L1daf2dc;
        case 0x1daf2e8: goto L1daf2e8;
        case 0x1daf2f8: goto L1daf2f8;
        case 0x1daf31c: goto L1daf31c;
        case 0x1daf390: goto L1daf390;
        case 0x1daf3bc: goto L1daf3bc;
        case 0x1daf3e8: goto L1daf3e8;
        case 0x1daf3c8: goto L1daf3c8;
        case 0x1daf408: goto L1daf408;
        case 0x1daf43c: goto L1daf43c;
        case 0x1daf454: goto L1daf454;
        case 0x1daf468: goto L1daf468;
        case 0x1daf414: goto L1daf414;
        case 0x1daf488: goto L1daf488;
        case 0x1daf4ac: goto L1daf4ac;
        case 0x1daf4bc: goto L1daf4bc;
        case 0x1daf4cc: goto L1daf4cc;
        case 0x1daf4dc: goto L1daf4dc;
        case 0x1daf4ec: goto L1daf4ec;
        case 0x1daf4fc: goto L1daf4fc;
        case 0x1daf508: goto L1daf508;
        case 0x1daf514: goto L1daf514;
        case 0x1daf550: goto L1daf550;
        case 0x1daf58c: goto L1daf58c;
        case 0x1daf5c4: goto L1daf5c4;
        case 0x1daf670: goto L1daf670;
        case 0x1daf6c8: goto L1daf6c8;
        case 0x1daf774: goto L1daf774;
        case 0x1daf7d0: goto L1daf7d0;
        case 0x1daf880: goto L1daf880;
        case 0x1daf614: goto L1daf614;
        case 0x1daf668: goto L1daf668;
        case 0x1daf6bc: goto L1daf6bc;
        case 0x1daf718: goto L1daf718;
        case 0x1daf768: goto L1daf768;
        case 0x1daf7c4: goto L1daf7c4;
        case 0x1daf820: goto L1daf820;
        case 0x1daf874: goto L1daf874;
        case 0x1daf8d0: goto L1daf8d0;
        case 0x1daf938: goto L1daf938;
        case 0x1daf9ac: goto L1daf9ac;
        case 0x1daf9e4: goto L1daf9e4;
        case 0x1dafa40: goto L1dafa40;
        case 0x1dafab4: goto L1dafab4;
        case 0x1dafb24: goto L1dafb24;
        case 0x1dafb80: goto L1dafb80;
        case 0x1dafc30: goto L1dafc30;
        case 0x1dafc8c: goto L1dafc8c;
        case 0x1dafa34: goto L1dafa34;
        case 0x1dafa90: goto L1dafa90;
        case 0x1dafb04: goto L1dafb04;
        case 0x1dafb74: goto L1dafb74;
        case 0x1dafbd0: goto L1dafbd0;
        case 0x1dafc24: goto L1dafc24;
        case 0x1dafc80: goto L1dafc80;
        case 0x1dafcdc: goto L1dafcdc;
        case 0x1dafd40: goto L1dafd40;
        case 0x1dafdb4: goto L1dafdb4;
        case 0x1dafddc: goto L1dafddc;
        case 0x1dafe64: goto L1dafe64;
        case 0x1dafef8: goto L1dafef8;
        case 0x1daff70: goto L1daff70;
        case 0x1db0010: goto L1db0010;
        case 0x1db008c: goto L1db008c;
        case 0x1db0104: goto L1db0104;
        case 0x1db011c: goto L1db011c;
        case 0x1db0134: goto L1db0134;
        case 0x1db019c: goto L1db019c;
        case 0x1db01f0: goto L1db01f0;
        case 0x1db0204: goto L1db0204;
        case 0x1db021c: goto L1db021c;
        case 0x1db0270: goto L1db0270;
        case 0x1db02c0: goto L1db02c0;
        case 0x1db0300: goto L1db0300;
        case 0x1db0314: goto L1db0314;
        case 0x1db0324: goto L1db0324;
        case 0x1db0338: goto L1db0338;
        case 0x1db0348: goto L1db0348;
        case 0x1db0354: goto L1db0354;
        case 0x1db036c: goto L1db036c;
        case 0x1db0378: goto L1db0378;
        case 0x1db03a4: goto L1db03a4;
        case 0x1db0384: goto L1db0384;
        case 0x1db03d8: goto L1db03d8;
        case 0x1db0414: goto L1db0414;
        case 0x1db0430: goto L1db0430;
        case 0x1db043c: goto L1db043c;
        case 0x1db0450: goto L1db0450;
        case 0x1db045c: goto L1db045c;
        case 0x1db0480: goto L1db0480;
        case 0x1db04a4: goto L1db04a4;
        case 0x1db04b4: goto L1db04b4;
        case 0x1db04c4: goto L1db04c4;
        case 0x1db04d4: goto L1db04d4;
        case 0x1db04f0: goto L1db04f0;
        case 0x1db0504: goto L1db0504;
        case 0x1db050c: goto L1db050c;
        case 0x1db0524: goto L1db0524;
        case 0x1db0534: goto L1db0534;
        case 0x1db0544: goto L1db0544;
        case 0x1db0584: goto L1db0584;
        case 0x1db0590: goto L1db0590;
        case 0x1db0550: goto L1db0550;
        case 0x1db05a8: goto L1db05a8;
        case 0x1db05c0: goto L1db05c0;
        case 0x1db05c8: goto L1db05c8;
        case 0x1db05d0: goto L1db05d0;
        case 0x1db06a0: goto L1db06a0;
        case 0x1db06e4: goto L1db06e4;
        case 0x1db073c: goto L1db073c;
        case 0x1db076c: goto L1db076c;
        case 0x1db077c: goto L1db077c;
        case 0x1db07b0: goto L1db07b0;
        case 0x1db07b8: goto L1db07b8;
        case 0x1db07d8: goto L1db07d8;
        case 0x1db07e0: goto L1db07e0;
        case 0x1db07f4: goto L1db07f4;
        case 0x1db0808: goto L1db0808;
        case 0x1db0810: goto L1db0810;
        case 0x1db0844: goto L1db0844;
        case 0x1db0860: goto L1db0860;
        case 0x1db0878: goto L1db0878;
        default: break;
        }
        call.open(0x6a0, saves);
        word(call, call.sp()) = f[20];
        r[1].ud[0] = 0x1d40000;
        edEventInfo(call.ram).playerTexAnime = 0;
        r[4].ud[0] = sx(world().dunCamera);
        r[5].ud[0] = sx(call.sp() + 0x90);
        if (call.callGuest(8, 0x124670, 0x1dae2d0))
            return;
    L1dae2d0:
        r[4].ud[0] = sx(world().dunCamera);
        r[5].ud[0] = sx(call.sp() + 0x50);
        if (call.callGuest(8, 0x1243e0, 0x1dae2e0))
            return;
    L1dae2e0:
        r[4].ud[0] = sx(call.sp() + 0xe0);
        if (call.callGuest(8, 0x1218a8, 0x1dae2ec))
            return;
    L1dae2ec:
        r[4].ud[0] = sx(call.sp() + 0xa0);
        r[5].ud[0] = sx(call.sp() + 0xe0);
        r[6].ud[0] = sx(call.sp() + 0x50);
        if (call.callGuest(8, 0x1215b8, 0x1dae300))
            return;
    L1dae300:
        r[4].ud[0] = sx(call.sp() + 0xa0);
        r[5].ud[0] = sx(call.sp() + 0x90);
        if (call.callGuest(8, 0x12dfa0, 0x1dae310))
            return;
    L1dae310:
        r[4].ud[0] = sx(world().dunCamera);
        if (call.callGuest(8, 0x1596f0, 0x1dae31c))
            return;
    L1dae31c:
        goto L1dae334;
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        r[6] = {};
        if (call.callGuest(8, 0x120d70, 0x1dae334))
            return;
    L1dae334:
        r[2].ud[0] = sx(w.dunAllDraw);
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = sx(w.btItemIconLoaded);
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                r[5].ud[0] = 0;
                r[6].ud[0] = 0x28;
                if (call.callGuest(8, 0x133070, 0x1dae364))
                    return;
            L1dae364:
                if (call.callGuest(8, 0x22a5a0, 0x1dae36c))
                    return;
            L1dae36c:
                if (call.callGuest(8, 0x22a6b0, 0x1dae374))
                    return;
            L1dae374:
                w.btItemIconLoaded = 0;
            }
            if (call.callGuest(8, 0x189860, 0x1dae380))
                return;
        L1dae380:
        }
        else
        {
            r[2].ud[0] = sx(w.dunMapCalc);
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = 0x1e00000;
                r[4].ud[0] = 0x1df86b0;
                r[2].ud[0] = 0x1e00000;
                r[5].ud[0] = 0x1df86f0;
                if (call.callGuest(8, 0x12dc20, 0x1dae3ac))
                    return;
            L1dae3ac:
                r[2].ud[0] = 0x1e00000;
                r[4].ud[0] = 0x1df8730;
                if (call.callGuest(8, 0x12dd00, 0x1dae3bc))
                    return;
            L1dae3bc:
                r[2].ud[0] = w.dunBgColour[0];
                if (sd(r[2].ud[0]) >= 0)
                {
                    f[0] = r[2].uw[0];
                    f[12] = bozo::ps2f::fromInt(f[0]);
                }
                else
                {
                    r[3].ud[0] = sx(r[2].uw[0] >> 1);
                    r[2].ud[0] = r[2].ud[0] & 0x1;
                    r[3].ud[0] = r[3].ud[0] | r[2].ud[0];
                    f[0] = r[3].uw[0];
                    f[12] = bozo::ps2f::fromInt(f[0]);
                    f[12] = bozo::fadd(call.ctx, f[12], f[12]);
                }
                r[2].ud[0] = w.dunBgColour[1];
                if (sd(r[2].ud[0]) >= 0)
                {
                    f[0] = r[2].uw[0];
                    f[13] = bozo::ps2f::fromInt(f[0]);
                }
                else
                {
                    r[3].ud[0] = sx(r[2].uw[0] >> 1);
                    r[2].ud[0] = r[2].ud[0] & 0x1;
                    r[3].ud[0] = r[3].ud[0] | r[2].ud[0];
                    f[0] = r[3].uw[0];
                    f[13] = bozo::ps2f::fromInt(f[0]);
                    f[13] = bozo::fadd(call.ctx, f[13], f[13]);
                }
                r[2].ud[0] = w.dunBgColour[2];
                if (sd(r[2].ud[0]) >= 0)
                {
                    f[0] = r[2].uw[0];
                    f[14] = bozo::ps2f::fromInt(f[0]);
                }
                else
                {
                    r[3].ud[0] = sx(r[2].uw[0] >> 1);
                    r[2].ud[0] = r[2].ud[0] & 0x1;
                    r[3].ud[0] = r[3].ud[0] | r[2].ud[0];
                    f[0] = r[3].uw[0];
                    f[14] = bozo::ps2f::fromInt(f[0]);
                    f[14] = bozo::fadd(call.ctx, f[14], f[14]);
                }
                r[2].ud[0] = 0x43000000;
                f[15] = r[2].uw[0];
                if (call.callGuest(8, 0x12e090, 0x1dae480))
                    return;
            L1dae480:
                r[1].ud[0] = 0x1dc0000;
                f[12] = mainFogRate(call.ram).fogNear;
                r[1].ud[0] = 0x1dc0000;
                f[13] = mainFogRate(call.ram).fogFar;
                r[4].ud[0] = w.dunFogColour[0];
                r[5].ud[0] = w.dunFogColour[1];
                r[6].ud[0] = w.dunFogColour[2];
                r[1].ud[0] = 0x1dc0000;
                f[14] = mainFogRate(call.ram).fogParam2;
                r[1].ud[0] = 0x1dc0000;
                f[15] = mainFogRate(call.ram).fogParam3;
                if (call.callGuest(8, 0x12e010, 0x1dae4b4))
                    return;
            L1dae4b4:
            }
            else
            {
                r[2].ud[0] = 0x1e00000;
                r[4].ud[0] = 0x1df8740;
                r[2].ud[0] = 0x1e00000;
                r[5].ud[0] = 0x1df8780;
                if (call.callGuest(8, 0x12dc20, 0x1dae4d4))
                    return;
            L1dae4d4:
                r[2].ud[0] = 0x1e00000;
                r[4].ud[0] = 0x1df87c0;
                if (call.callGuest(8, 0x12dd00, 0x1dae4e4))
                    return;
            L1dae4e4:
                r[2].ud[0] = w.dunBgColour2[0];
                if (sd(r[2].ud[0]) >= 0)
                {
                    f[0] = r[2].uw[0];
                    f[12] = bozo::ps2f::fromInt(f[0]);
                }
                else
                {
                    r[3].ud[0] = sx(r[2].uw[0] >> 1);
                    r[2].ud[0] = r[2].ud[0] & 0x1;
                    r[3].ud[0] = r[3].ud[0] | r[2].ud[0];
                    f[0] = r[3].uw[0];
                    f[12] = bozo::ps2f::fromInt(f[0]);
                    f[12] = bozo::fadd(call.ctx, f[12], f[12]);
                }
                r[2].ud[0] = w.dunBgColour2[1];
                if (sd(r[2].ud[0]) >= 0)
                {
                    f[0] = r[2].uw[0];
                    f[13] = bozo::ps2f::fromInt(f[0]);
                }
                else
                {
                    r[3].ud[0] = sx(r[2].uw[0] >> 1);
                    r[2].ud[0] = r[2].ud[0] & 0x1;
                    r[3].ud[0] = r[3].ud[0] | r[2].ud[0];
                    f[0] = r[3].uw[0];
                    f[13] = bozo::ps2f::fromInt(f[0]);
                    f[13] = bozo::fadd(call.ctx, f[13], f[13]);
                }
                r[2].ud[0] = w.dunBgColour2[2];
                if (sd(r[2].ud[0]) >= 0)
                {
                    f[0] = r[2].uw[0];
                    f[14] = bozo::ps2f::fromInt(f[0]);
                }
                else
                {
                    r[3].ud[0] = sx(r[2].uw[0] >> 1);
                    r[2].ud[0] = r[2].ud[0] & 0x1;
                    r[3].ud[0] = r[3].ud[0] | r[2].ud[0];
                    f[0] = r[3].uw[0];
                    f[14] = bozo::ps2f::fromInt(f[0]);
                    f[14] = bozo::fadd(call.ctx, f[14], f[14]);
                }
                r[2].ud[0] = 0x43000000;
                f[15] = r[2].uw[0];
                if (call.callGuest(8, 0x12e090, 0x1dae5a8))
                    return;
            L1dae5a8:
                r[1].ud[0] = 0x1dc0000;
                f[12] = subFogRate(call.ram).fogNear;
                r[1].ud[0] = 0x1dc0000;
                f[13] = subFogRate(call.ram).fogFar;
                r[4].ud[0] = w.dunFogColour2[0];
                r[5].ud[0] = w.dunFogColour2[1];
                r[6].ud[0] = w.dunFogColour2[2];
                r[1].ud[0] = 0x1dc0000;
                f[14] = subFogRate(call.ram).fogParam2;
                r[1].ud[0] = 0x1dc0000;
                f[15] = subFogRate(call.ram).fogParam3;
                if (call.callGuest(8, 0x12e010, 0x1dae5dc))
                    return;
            }
        L1dae5dc:
            r[2].ud[0] = sx(w.btItemIconLoaded);
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                r[5].ud[0] = 0;
                r[6].ud[0] = 0x28;
                if (call.callGuest(8, 0x133070, 0x1dae600))
                    return;
            L1dae600:
                if (call.callGuest(8, 0x22a5a0, 0x1dae608))
                    return;
            L1dae608:
                if (call.callGuest(8, 0x22a6b0, 0x1dae610))
                    return;
            L1dae610:
                w.btItemIconLoaded = 0;
            }
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[5].ud[0] = 0;
            r[6].ud[0] = 3;
            if (call.callGuest(8, 0x133070, 0x1dae62c))
                return;
        L1dae62c:
            r[2].ud[0] = 0x1f00000;
            r[4].ud[0] = 0x1f00150;
            r[5].ud[0] = 3;
            if (call.callGuest(8, 0x167170, 0x1dae640))
                return;
        L1dae640:
            r[4].ud[0] = sx(world().nowDngMap);
            r[5].ud[0] = sx(world().dunCamera);
            if (call.callGuest(8, 0x1c2fc0, 0x1dae650))
                return;
        L1dae650:
            r[4].ud[0] = sx(world().nowDngMap);
            r[5].ud[0] = sx(world().dunCamera);
            if (call.callGuest(8, 0x1c3060, 0x1dae660))
                return;
        L1dae660:
            r[4].ud[0] = sx(world().nowDngMap);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
            r[3].ud[0] = sx(word(call, r[1].uw[0] - 0x4214));
            r[2].ud[0] = 1;
            if (r[3].ud[0] == r[2].ud[0])
            {
                r[5].ud[0] = sx(world().dunCamera);
                r[6].ud[0] = sx(world().dunMainChara);
                if (call.callGuest(8, 0x1c2690, 0x1dae68c))
                    return;
            L1dae68c:
            }
            else
            {
                if (call.callGuest(8, 0x1c23c0, 0x1dae69c))
                    return;
            }
        L1dae69c:
            r[4].ud[0] = sx(world().nowDranMapField);
            if (call.callGuest(8, 0x1cd720, 0x1dae6a8))
                return;
        L1dae6a8:
            r[3].ud[0] = sx(w.btSmallBoxShown);
            if (r[3].ud[0] == 0)
            {
                r[2].ud[0] = sx(w.btBigBoxShown);
                if (r[2].ud[0] == 0)
                {
                    r[2].ud[0] = sx(world().dunMainChara);
                    r[4].ud[0] = sx(call.sp() + 0x120);
                    r[5].ud[0] = sx(r[2].uw[0] + 0x220);
                    if (call.callGuest(8, 0x121830, 0x1dae6d4))
                        return;
                L1dae6d4:
                    r[4].ud[0] = sx(world().nowDngMap);
                    r[5].ud[0] = sx(call.sp() + 0x120);
                    if (call.callGuest(8, 0x1c4de0, 0x1dae6e4))
                        return;
                L1dae6e4:
                    goto L1dae720;
                }
            }
            if (r[3].ud[0] != 0)
            {
                r[2].ud[0] = 0x1eb0000;
                r[4].ud[0] = 0x1eb5e50;
                if (call.callGuest(8, 0x1b6d40, 0x1dae704))
                    return;
            }
        L1dae704:
            r[2].ud[0] = sx(w.btBigBoxShown);
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = 0x1eb0000;
                r[4].ud[0] = 0x1eb5f90;
                if (call.callGuest(8, 0x1b6d40, 0x1dae720))
                    return;
            }
        L1dae720:
            r[2].ud[0] = sx(world().dunEventMode);
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = 0x1dc0000;
                r[2].ud[0] = 0x1dc2750;
                r[4].ud[0] = sx(call.sp() + 0x130);
                lq(call.ram, r[2].uw[0], &r[2]);
                sq(call.ram, r[4].uw[0], &r[2]);
                r[5].ud[0] = 3;
                r[6].ud[0] = 0x40;
                r[7] = {};
                if (call.callGuest(8, 0x1652c0, 0x1dae754))
                    return;
            }
        L1dae754:
            r[2].ud[0] = sx(w.dunLampState);
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                r[5].ud[0] = 0;
                r[6].ud[0] = 0x16;
                if (call.callGuest(8, 0x133070, 0x1dae778))
                    return;
            L1dae778:
                r[2].ud[0] = sx(world().dunMainChara);
                r[4].ud[0] = sx(call.sp() + 0x140);
                r[5].ud[0] = sx(r[2].uw[0] + 0x220);
                if (call.callGuest(8, 0x121830, 0x1dae78c))
                    return;
            L1dae78c:
                r[4].ud[0] = sx(world().nowDngMap);
                r[5].ud[0] = sx(call.sp() + 0x140);
                if (call.callGuest(8, 0x1c5100, 0x1dae79c))
                    return;
            }
        L1dae79c:
            if (call.callGuest(8, 0x1dadc40, 0x1dae7a4)) // Draw_MainUnitShadow
                return;
        L1dae7a4:
            r[1].ud[0] = 0x1dc0000;
            r[2].ud[0] = sx(btActStatus(call.ram).charaOn);
            if (r[2].ud[0] != 0)
            {
                r[1].ud[0] = 0x1d40000;
                r[2].ud[0] = sx(edEventInfo(call.ram).npcDraw);
                if (r[2].ud[0] != 0)
                {
                    if (call.callGuest(8, 0x1dade10, 0x1dae7cc))
                        return;
                }
            }
        L1dae7cc:
            r[2].ud[0] = sx(w.dunHudFlag2);
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = sx(world().dunEventMode);
                if (r[2].ud[0] == 0)
                {
                    r[4].ud[0] = sx(world().nowMonstorUnit);
                    if (call.callGuest(8, 0x1d8cd0, 0x1dae7f0))
                        return;
                }
            }
        L1dae7f0:
            r[2].ud[0] = sx(world().dunWeaponFlag);
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                r[5].ud[0] = 0;
                r[6].ud[0] = 0x11;
                if (call.callGuest(8, 0x133070, 0x1dae814))
                    return;
            L1dae814:
                r[2].ud[0] = sx(world().dunStatus);
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[2].uw[0])));
                r[2].ud[0] = 1;
                if (r[3].ud[0] == r[2].ud[0])
                {
                    r[2].ud[0] = 0x1ea0000;
                    r[4].ud[0] = 0x1ea2ed0;
                    if (call.callGuest(8, 0x139310, 0x1dae838))
                        return;
                }
            L1dae838:
                r[4].ud[0] = sx(world().dunPlayerChara);
                if (r[4].ud[0] != 0)
                {
                    r[2].ud[0] = sx(world().dunStatus);
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[2].uw[0])));
                    r[2].ud[0] = 1;
                    if (r[3].ud[0] == r[2].ud[0])
                    {
                        r[2].ud[0] = sx(DC_FIELD(CCharacter, rootFrame, call.ram, r[4].uw[0]));
                        if (r[2].ud[0] != 0)
                        {
                            r[1].ud[0] = 0x1dc0000;
                            r[2].ud[0] = sx(btActStatus(call.ram).weaponDrawn);
                            if (r[2].ud[0] != 0)
                            {
                                r[2].ud[0] = 0x1c70000;
                                r[4].ud[0] = 0x1c75870;
                                r[5].ud[0] = 0;
                                r[6].ud[0] = 0x1d;
                                if (call.callGuest(8, 0x133070, 0x1dae88c))
                                    return;
                            L1dae88c:
                                r[4].ud[0] = sx(world().dunPlayerChara);
                                r[25].ud[0] = sx(DC_FIELD(CCharacter, vtable, call.ram, r[4].uw[0]));
                                r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xac));
                                if (call.callGuest(8, r[25].uw[0], 0x1dae8a0))
                                    return;
                            }
                        }
                    }
                }
            }
        L1dae8a0:
            r[2].ud[0] = sx(world().dunEventMode);
            if (r[2].ud[0] != 0)
            {
                r[16] = {};
                goto L1dae978;
            L1dae8b8:
                r[3].ud[0] = sx(r[16].uw[0] << 2);
                r[2].ud[0] = 0x1d40000;
                r[2].ud[0] = 0x1d3d284;
                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[2].ud[0] = sx(word(call, r[2].uw[0]));
                if (r[2].ud[0] != 0)
                {
                    r[6].ud[0] = sx(r[16].uw[0] + 0x20);
                    r[2].ud[0] = 0x1c70000;
                    r[4].ud[0] = 0x1c75870;
                    r[5].ud[0] = 0;
                    if (call.callGuest(8, 0x133070, 0x1dae8ec))
                        return;
                L1dae8ec:
                    r[2].ud[0] = sx(r[16].uw[0] << 5);
                    r[3].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
                    r[2].ud[0] = sx(r[3].uw[0] << 2);
                    r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                    r[3].ud[0] = sx(r[2].uw[0] << 5);
                    r[2].ud[0] = 0x1eb0000;
                    r[2].ud[0] = 0x1ea8460;
                    r[17].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[2].ud[0] = 0x1eb0000;
                    r[2].ud[0] = 0x1ea98ec;
                    r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[4] = r[17];
                    r[5].ud[0] = sx(word(call, r[2].uw[0]));
                    if (call.callGuest(8, 0x138050, 0x1dae928))
                        return;
                L1dae928:
                    r[4] = r[17];
                    if (call.callGuest(8, 0x156540, 0x1dae934))
                        return;
                L1dae934:
                    r[1].ud[0] = 0x1d50000;
                    r[3].ud[0] = sx(btEventInfo(call.ram).beeNo);
                    if (r[16].ud[0] == r[3].ud[0])
                    {
                        r[2].ud[0] = sx(r[3].uw[0] << 5);
                        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                        r[2].ud[0] = sx(r[3].uw[0] << 2);
                        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                        r[3].ud[0] = sx(r[2].uw[0] << 5);
                        r[2].ud[0] = 0x1eb0000;
                        r[2].ud[0] = 0x1ea851c;
                        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                        r[4].ud[0] = sx(word(call, r[2].uw[0]));
                        r[5].ud[0] = 0xf;
                        if (call.callGuest(8, 0x1d9590, 0x1dae974))
                            return;
                    }
                }
            L1dae974:
                r[16].ud[0] = sx(r[16].uw[0] + 0x1);
            L1dae978:
                r[2].ud[0] = sd(r[16].ud[0]) < 6 ? 1 : 0;
                if (r[2].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x1dae8b8))
                        return;
                    goto L1dae8b8;
                }
            }
            r[4].ud[0] = sx(world().nowDngMap);
            if (call.callGuest(8, 0x1c1f80, 0x1dae990))
                return;
        L1dae990:
            r[2].ud[0] = 0x1ec0000;
            r[4].ud[0] = 0x1ec5060;
            if (call.callGuest(8, 0x1d4ad0, 0x1dae9a0))
                return;
        L1dae9a0:
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[5].ud[0] = 0;
            r[6].ud[0] = 6;
            if (call.callGuest(8, 0x133070, 0x1dae9b8))
                return;
        L1dae9b8:
            if (call.callGuest(8, 0x1afae0, 0x1dae9c0))
                return;
        L1dae9c0:
            r[2].ud[0] = sx(w.btWaterSplashed);
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = 0x1eb0000;
                r[4].ud[0] = 0x1eb0020;
                if (call.callGuest(8, 0x139310, 0x1dae9dc))
                    return;
            }
        L1dae9dc:
            r[2].ud[0] = sx(world().nowDngMap);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            r[3].ud[0] = sx(word(call, r[1].uw[0] - 0x4214));
            r[2].ud[0] = 1;
            if (r[3].ud[0] == r[2].ud[0])
            {
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                r[5].ud[0] = 0;
                r[6].ud[0] = 0xd;
                if (call.callGuest(8, 0x133070, 0x1daea10))
                    return;
            L1daea10:
                r[4].ud[0] = sx(call.sp() + 0x680);
                if (call.callGuest(8, 0x12f130, 0x1daea1c))
                    return;
            L1daea1c:
                word(call, call.sp() + 0x150) = 0;
                word(call, call.sp() + 0x154) = 0;
                r[2].ud[0] = 0x280;
                word(call, call.sp() + 0x158) = r[2].uw[0];
                r[2].ud[0] = 0xe0;
                word(call, call.sp() + 0x15c) = r[2].uw[0];
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                r[2].ud[0] = 0x1dc0000;
                r[5].ud[0] = 0x1dc2e98;
                r[6].ud[0] = sx(0xffffffff);
                if (call.callGuest(8, 0x1312d0, 0x1daea50))
                    return;
            L1daea50:
                r[6].ud[0] = sx(call.sp() + 0x688);
                r[2].ud[0] = dword(call, r[2].uw[0] + 0x28);
                DC_FIELD(GsTex0Reg, value, call.ram, r[6].uw[0]) = r[2].ud[0];
                r[4].ud[0] = sx(call.sp() + 0x680);
                r[5].ud[0] = sx(call.sp() + 0x150);
                r[7] = {};
                r[8] = {};
                r[9] = {};
                if (call.callGuest(8, 0x12f210, 0x1daea78))
                    return;
            L1daea78:
                r[2].ud[0] = sx(world().dunMainChara);
                r[4].ud[0] = sx(call.sp() + 0x160);
                r[5].ud[0] = sx(r[2].uw[0] + 0x220);
                if (call.callGuest(8, 0x121830, 0x1daea8c))
                    return;
            L1daea8c:
                r[4].ud[0] = sx(world().nowDngMap);
                r[5].ud[0] = sx(call.sp() + 0x160);
                r[6].ud[0] = sx(w.dunPaused);
                if (call.callGuest(8, 0x1c4940, 0x1daeaa0))
                    return;
            }
        L1daeaa0:
            r[2].ud[0] = sx(w.dunHudFlag);
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = sx(world().dunEventMode);
                if (r[2].ud[0] == 0)
                {
                    r[2].ud[0] = 0x1c70000;
                    r[4].ud[0] = 0x1c75870;
                    r[5].ud[0] = 0;
                    r[6].ud[0] = 0x13;
                    if (call.callGuest(8, 0x133070, 0x1daead0))
                        return;
                L1daead0:
                    r[4].ud[0] = sx(w.dunBombLight);
                    r[5].ud[0] = sx(world().dunCamera);
                    if (call.callGuest(8, 0x1d61e0, 0x1daeae0))
                        return;
                L1daeae0:
                    r[16] = {};
                    goto L1daeb14;
                L1daeaec:
                    r[2].ud[0] = sx(r[16].uw[0] << 1);
                    r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
                    r[3].ud[0] = sx(r[2].uw[0] << 6);
                    r[2].ud[0] = 0x1f00000;
                    r[2].ud[0] = 0x1effed0;
                    r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[5].ud[0] = sx(world().dunCamera);
                    if (call.callGuest(8, 0x1d5b30, 0x1daeb10))
                        return;
                L1daeb10:
                    r[16].ud[0] = sx(r[16].uw[0] + 0x1);
                L1daeb14:
                    r[2].ud[0] = sd(r[16].ud[0]) < 3 ? 1 : 0;
                    if (r[2].ud[0] != 0)
                    {
                        if (call.checkpoint(32, 0x1daeaec))
                            return;
                        goto L1daeaec;
                    }
                    r[16] = {};
                    goto L1daeb4c;
                L1daeb2c:
                    r[2].ud[0] = 0xa160;
                    r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
                    r[2].ud[0] = 0x1e60000;
                    r[2].ud[0] = 0x1e5b380;
                    r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    if (call.callGuest(8, 0x1abf20, 0x1daeb48))
                        return;
                L1daeb48:
                    r[16].ud[0] = sx(r[16].uw[0] + 0x1);
                L1daeb4c:
                    r[2].ud[0] = sd(r[16].ud[0]) < 5 ? 1 : 0;
                    if (r[2].ud[0] != 0)
                    {
                        if (call.checkpoint(32, 0x1daeb2c))
                            return;
                        goto L1daeb2c;
                    }
                    r[17].ud[0] = sx(world().dunMonsterData);
                    r[16] = {};
                    goto L1daeb80;
                L1daeb68:
                    r[2].ud[0] = 0xa160;
                    r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
                    r[4].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
                    if (call.callGuest(8, 0x1abf20, 0x1daeb7c))
                        return;
                L1daeb7c:
                    r[16].ud[0] = sx(r[16].uw[0] + 0x1);
                L1daeb80:
                    r[2].ud[0] = sd(r[16].ud[0]) < 5 ? 1 : 0;
                    if (r[2].ud[0] != 0)
                    {
                        if (call.checkpoint(32, 0x1daeb68))
                            return;
                        goto L1daeb68;
                    }
                    r[4].ud[0] = sx(world().dunShotEffect);
                    if (call.callGuest(8, 0x1abf20, 0x1daeb98))
                        return;
                }
            }
        L1daeb98:
            r[2].ud[0] = sx(world().dunMainChara);
            r[4].ud[0] = sx(call.sp() + 0x170);
            r[5].ud[0] = sx(r[2].uw[0] + 0x220);
            if (call.callGuest(8, 0x121830, 0x1daebac))
                return;
        L1daebac:
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[5].ud[0] = 0;
            r[6].ud[0] = 0xe;
            if (call.callGuest(8, 0x133070, 0x1daebc4))
                return;
        L1daebc4:
            r[4].ud[0] = sx(world().nowDngMap);
            r[5].ud[0] = sx(world().dunMainChara);
            if (call.callGuest(8, 0x1c4610, 0x1daebd4))
                return;
        L1daebd4:
            r[4].ud[0] = sx(world().nowDngMap);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
            r[3].ud[0] = sx(word(call, r[1].uw[0] - 0x4214));
            r[2].ud[0] = 1;
            if (r[3].ud[0] == r[2].ud[0])
            {
                r[5].ud[0] = sx(world().dunMainChara);
                r[6].ud[0] = sx(world().dunCamera);
                if (call.callGuest(8, 0x1c40c0, 0x1daec00))
                    return;
            L1daec00:
            }
            else
            {
                r[5].ud[0] = sx(world().dunMainChara);
                r[6].ud[0] = sx(world().dunCamera);
                if (call.callGuest(8, 0x1c3cc0, 0x1daec18))
                    return;
            }
        L1daec18:
            r[2].ud[0] = sx(w.dunLampState);
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = sx(w.btAtraShortStarted);
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = 0x1c70000;
                    r[4].ud[0] = 0x1c75870;
                    r[5].ud[0] = 0;
                    r[6].ud[0] = 0x1c;
                    if (call.callGuest(8, 0x133070, 0x1daec48))
                        return;
                L1daec48:
                    r[2].ud[0] = 0x1eb0000;
                    r[4].ud[0] = 0x1eb4ca0;
                    if (call.callGuest(8, 0x139310, 0x1daec58))
                        return;
                }
            }
        L1daec58:
            r[2].ud[0] = sx(w.btGateKeyShown);
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                r[5].ud[0] = 0;
                r[6].ud[0] = 0x1c;
                if (call.callGuest(8, 0x133070, 0x1daec7c))
                    return;
            L1daec7c:
                r[4].ud[0] = sx(w.btItemModel);
                if (call.callGuest(8, 0x12ed80, 0x1daec88))
                    return;
            }
        L1daec88:
            r[2].ud[0] = sx(w.btSmallBoxShown);
            if (r[2].ud[0] != 0)
            {
                r[4].ud[0] = sx(call.sp() + 0x180);
                if (call.callGuest(8, 0x12dd30, 0x1daeca0))
                    return;
            L1daeca0:
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                r[5].ud[0] = 0;
                r[6].ud[0] = 0x16;
                if (call.callGuest(8, 0x133070, 0x1daecb8))
                    return;
            L1daecb8:
                r[2].ud[0] = 0x1eb0000;
                r[4].ud[0] = 0x1eb5ef0;
                if (call.callGuest(8, 0x1b6d40, 0x1daecc8))
                    return;
            L1daecc8:
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                r[5].ud[0] = 0;
                r[6].ud[0] = 0x1c;
                if (call.callGuest(8, 0x133070, 0x1daece0))
                    return;
            L1daece0:
                r[2].ud[0] = sx(w.btItemModel);
                r[4].ud[0] = sx(call.sp() + 0x190);
                r[5].ud[0] = sx(r[2].uw[0] + 0x220);
                if (call.callGuest(8, 0x121830, 0x1daecf4))
                    return;
            L1daecf4:
                r[4].ud[0] = sx(call.sp() + 0x1a0);
                r[5].ud[0] = sx(call.sp() + 0x190);
                if (call.callGuest(8, 0x121830, 0x1daed04))
                    return;
            L1daed04:
                r[2].ud[0] = sb(w.dunDrawSpinSet[0]);
                if (r[2].ud[0] == 0)
                {
                    f[0] = gpWord(call, -0x7a14);
                    w.dunDrawSpin[0] = f[0];
                    r[2].ud[0] = 1;
                    w.dunDrawSpinSet[0] = static_cast<uint8_t>(r[2].uw[0]);
                }
                f[1] = w.dunDrawSpin[0];
                f[0] = gpWord(call, -0x7a58);
                f[1] = bozo::fadd(call.ctx, f[1], f[0]);
                w.dunDrawSpin[0] = f[1];
                f[0] = gpWord(call, -0x7f50);
                {
                    const bool c = bozo::ps2f::lt(f[1], f[0]);
                    call.leaveCondition(c);
                    if (c)
                        goto L1daed54;
                }
                f[1] = w.dunDrawSpin[0];
                f[0] = gpWord(call, -0x7a10);
                f[0] = bozo::fsub(call.ctx, f[1], f[0]);
                w.dunDrawSpin[0] = f[0];
            L1daed54:
                f[12] = w.dunDrawSpin[0];
                if (call.callGuest(8, 0x11d8a0, 0x1daed60))
                    return;
            L1daed60:
                r[2].ud[0] = 0x3f000000;
                f[1] = r[2].uw[0];
                f[1] = bozo::fmul(call.ctx, f[1], f[0]);
                f[0] = word(call, call.sp() + 0x194);
                f[0] = bozo::fadd(call.ctx, f[0], f[1]);
                word(call, call.sp() + 0x194) = f[0];
                r[4].ud[0] = sx(w.btItemModel);
                r[5].ud[0] = sx(call.sp() + 0x190);
                if (call.callGuest(8, 0x127ee0, 0x1daed8c))
                    return;
            L1daed8c:
                r[4].ud[0] = sx(w.btItemModel);
                if (call.callGuest(8, 0x12ed80, 0x1daed98))
                    return;
            L1daed98:
                r[4].ud[0] = sx(call.sp() + 0x180);
                if (call.callGuest(8, 0x12dd00, 0x1daeda4))
                    return;
            L1daeda4:
                r[4].ud[0] = sx(w.btItemModel);
                r[5].ud[0] = sx(call.sp() + 0x1a0);
                if (call.callGuest(8, 0x127ee0, 0x1daedb4))
                    return;
            }
        L1daedb4:
            r[2].ud[0] = sx(w.btBigBoxShown);
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                r[5].ud[0] = 0;
                r[6].ud[0] = 0x16;
                if (call.callGuest(8, 0x133070, 0x1daedd8))
                    return;
            L1daedd8:
                r[1].ud[0] = 0x1eb0000;
                r[4].ud[0] = sx(itemOpenBigFx(call.ram).mds);
                if (call.callGuest(8, 0x12ed80, 0x1daede8))
                    return;
            L1daede8:
                r[2].ud[0] = sx(w.btItemModel);
                r[4].ud[0] = sx(call.sp() + 0x1b0);
                r[5].ud[0] = sx(r[2].uw[0] + 0x220);
                if (call.callGuest(8, 0x121830, 0x1daedfc))
                    return;
            L1daedfc:
                r[4].ud[0] = sx(call.sp() + 0x1c0);
                r[5].ud[0] = sx(call.sp() + 0x1b0);
                if (call.callGuest(8, 0x121830, 0x1daee0c))
                    return;
            L1daee0c:
                r[2].ud[0] = sb(w.dunDrawSpinSet[1]);
                if (r[2].ud[0] == 0)
                {
                    f[0] = gpWord(call, -0x7a0c);
                    w.dunDrawSpin[1] = f[0];
                    r[2].ud[0] = 1;
                    w.dunDrawSpinSet[1] = static_cast<uint8_t>(r[2].uw[0]);
                }
                f[1] = w.dunDrawSpin[1];
                f[0] = gpWord(call, -0x7a58);
                f[1] = bozo::fadd(call.ctx, f[1], f[0]);
                w.dunDrawSpin[1] = f[1];
                f[0] = gpWord(call, -0x7f50);
                {
                    const bool c = bozo::ps2f::lt(f[1], f[0]);
                    call.leaveCondition(c);
                    if (c)
                        goto L1daee5c;
                }
                f[1] = w.dunDrawSpin[1];
                f[0] = gpWord(call, -0x7a08);
                f[0] = bozo::fsub(call.ctx, f[1], f[0]);
                w.dunDrawSpin[1] = f[0];
            L1daee5c:
                f[12] = w.dunDrawSpin[1];
                if (call.callGuest(8, 0x11d8a0, 0x1daee68))
                    return;
            L1daee68:
                f[1] = gpWord(call, -0x7e10);
                f[1] = bozo::fmul(call.ctx, f[1], f[0]);
                f[0] = word(call, call.sp() + 0x1b4);
                f[0] = bozo::fadd(call.ctx, f[0], f[1]);
                word(call, call.sp() + 0x1b4) = f[0];
                r[4].ud[0] = sx(w.btItemModel);
                r[5].ud[0] = sx(call.sp() + 0x1b0);
                if (call.callGuest(8, 0x127ee0, 0x1daee8c))
                    return;
            L1daee8c:
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                r[5].ud[0] = 0;
                r[6].ud[0] = 0x1c;
                if (call.callGuest(8, 0x133070, 0x1daeea4))
                    return;
            L1daeea4:
                r[4].ud[0] = sx(w.btItemModel);
                if (call.callGuest(8, 0x12ed80, 0x1daeeb0))
                    return;
            }
        L1daeeb0:
            r[2].ud[0] = sx(w.dunSeStopped);
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                r[5].ud[0] = 0;
                r[6].ud[0] = 0xb;
                if (call.callGuest(8, 0x133070, 0x1daeed4))
                    return;
            L1daeed4:
                r[4].ud[0] = sx(call.sp() + 0x1d0);
                r[2].ud[0] = 0x1ea0000;
                r[5].ud[0] = 0x1ea1d30;
                if (call.callGuest(8, 0x121830, 0x1daeee8))
                    return;
            L1daeee8:
                r[2].ud[0] = 0x1ea0000;
                r[4].ud[0] = 0x1ea1d20;
                r[5].ud[0] = sx(call.sp() + 0x1e0);
                if (call.callGuest(8, 0x156ef0, 0x1daeefc))
                    return;
            L1daeefc:
                r[2].ud[0] = 0x1eb0000;
                r[4].ud[0] = 0x1eb3ad0;
                r[5].ud[0] = sx(call.sp() + 0x1d0);
                if (call.callGuest(8, 0x1390e0, 0x1daef10))
                    return;
            L1daef10:
                r[2].ud[0] = 0x1eb0000;
                r[4].ud[0] = 0x1eb3ad0;
                r[5].ud[0] = sx(call.sp() + 0x1e0);
                if (call.callGuest(8, 0x1391e0, 0x1daef24))
                    return;
            L1daef24:
                r[2].ud[0] = 0x1eb0000;
                r[4].ud[0] = 0x1eb3ad0;
                if (call.callGuest(8, 0x139310, 0x1daef34))
                    return;
            }
        L1daef34:
            r[2].ud[0] = sx(w.btEscapeShown);
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                r[5].ud[0] = 0;
                r[6].ud[0] = 0x1c;
                if (call.callGuest(8, 0x133070, 0x1daef58))
                    return;
            L1daef58:
                r[2].ud[0] = 0x1eb0000;
                r[4].ud[0] = 0x1eb2900;
                if (call.callGuest(8, 0x139310, 0x1daef68))
                    return;
            }
        L1daef68:
            r[4].ud[0] = sx(world().nowDngMap);
            if (call.callGuest(8, 0x1c7bd0, 0x1daef74))
                return;
        L1daef74:
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[5].ud[0] = 0;
            r[6].ud[0] = 1;
            if (call.callGuest(8, 0x133070, 0x1daef8c))
                return;
        L1daef8c:
            r[2].ud[0] = sx(w.dunHudFlag2);
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = sx(world().dunEventMode);
                if (r[2].ud[0] == 0)
                {
                    r[4].ud[0] = sx(world().nowMonstorUnit);
                    if (call.callGuest(8, 0x1d9210, 0x1daefb0))
                        return;
                }
            }
        L1daefb0:
            r[1].ud[0] = 0x1d50000;
            r[2].ud[0] = sx(btEventInfo(call.ram).eventStarted);
            if (r[2].ud[0] != 0)
            {
                r[4].ud[0] = sx(call.sp() + 0x1f0);
                r[2].ud[0] = 0x1ea0000;
                r[5].ud[0] = 0x1ea1d30;
                if (call.callGuest(8, 0x121830, 0x1daefd4))
                    return;
            L1daefd4:
                r[16].ud[0] = sx(call.sp() + 0x1f4);
                f[1] = word(call, r[16].uw[0]);
                r[2].ud[0] = 0x41b00000;
                f[0] = r[2].uw[0];
                f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                word(call, r[16].uw[0]) = f[0];
                r[2].ud[0] = sb(w.dunDrawSpinSet[2]);
                if (r[2].ud[0] == 0)
                {
                    f[0] = gpWord(call, -0x7a04);
                    w.dunDrawSpin[2] = f[0];
                    r[2].ud[0] = 1;
                    w.dunDrawSpinSet[2] = static_cast<uint8_t>(r[2].uw[0]);
                }
                f[1] = w.dunDrawSpin[2];
                f[0] = gpWord(call, -0x7a00);
                f[1] = bozo::fadd(call.ctx, f[1], f[0]);
                w.dunDrawSpin[2] = f[1];
                f[0] = gpWord(call, -0x7bbc);
                {
                    const bool c = bozo::ps2f::lt(f[1], f[0]);
                    call.leaveCondition(c);
                    if (c)
                        goto L1daf040;
                }
                f[1] = w.dunDrawSpin[2];
                f[0] = gpWord(call, -0x79fc);
                f[0] = bozo::fsub(call.ctx, f[1], f[0]);
                w.dunDrawSpin[2] = f[0];
            L1daf040:
                f[12] = w.dunDrawSpin[2];
                if (call.callGuest(8, 0x11d8a0, 0x1daf04c))
                    return;
            L1daf04c:
                r[2].ud[0] = 0x3f000000;
                f[1] = r[2].uw[0];
                f[1] = bozo::fmul(call.ctx, f[1], f[0]);
                f[0] = word(call, r[16].uw[0]);
                f[0] = bozo::fadd(call.ctx, f[0], f[1]);
                word(call, r[16].uw[0]) = f[0];
                r[5].ud[0] = sx(world().dunStatus);
                r[2].ud[0] = 0x1dc0000;
                r[2].ud[0] = 0x1dc1b40;
                r[4].ud[0] = sx(call.sp() + 0x640);
                lq(call.ram, r[2].uw[0], &r[3]);
                r[2].ud[0] = dunCharaHitHeights(call.ram).heights45;
                sq(call.ram, r[4].uw[0], &r[3]);
                dword(call, r[4].uw[0] + 0x10) = r[2].ud[0];
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[5].uw[0])));
                r[2].ud[0] = sx(r[2].uw[0] << 2);
                r[2].ud[0] = sx(r[2].uw[0] + call.sp());
                f[2] = word(call, r[2].uw[0] + 0x640);
                f[1] = word(call, r[16].uw[0]);
                r[2].ud[0] = 0x41700000;
                f[0] = r[2].uw[0];
                f[0] = bozo::fsub(call.ctx, f[2], f[0]);
                f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                word(call, r[16].uw[0]) = f[0];
                r[4].ud[0] = sx(w.dunBicModel);
                r[5].ud[0] = sx(call.sp() + 0x1f0);
                if (call.callGuest(8, 0x127ee0, 0x1daf0c4))
                    return;
            L1daf0c4:
                r[4].ud[0] = sx(w.dunBicModel);
                if (call.callGuest(8, 0x12ed80, 0x1daf0d0))
                    return;
            L1daf0d0:
                r[1].ud[0] = 0x1d50000;
                btEventInfo(call.ram).eventStarted = 0;
            }
            r[2].ud[0] = sx(w.btScriptActive);
            if (r[2].ud[0] == 0)
            {
                r[1].ud[0] = 0x1d50000;
                r[2].ud[0] = sx(world().debugStatus.setting28);
                if (r[2].ud[0] == 0)
                {
                    r[4] = {};
                    if (call.callGuest(8, 0x15bc10, 0x1daf100))
                        return;
                L1daf100:
                    r[2].ud[0] = sx(gpWord(call, -0x6378));
                    if (r[2].ud[0] == 0)
                    {
                        r[2].ud[0] = sx(w.dunHudFlag2);
                        if (r[2].ud[0] == 0)
                        {
                            r[4].ud[0] = sx(world().dunTarget);
                            if (call.callGuest(8, 0x1dc07a0, 0x1daf124)) // setTargetCursor
                                return;
                        L1daf124:
                            r[2].ud[0] = sx(world().dunLockOnSet);
                            if (r[2].ud[0] != 0)
                            {
                                r[4].ud[0] = sx(world().dunLockOnFrame);
                                if (call.callGuest(8, 0x12ed80, 0x1daf13c))
                                    return;
                            L1daf13c:
                                world().dunLockOnSet = 0;
                            }
                            r[4] = {};
                            if (call.callGuest(8, 0x15bc10, 0x1daf14c))
                                return;
                        }
                    }
                L1daf14c:
                    r[3].ud[0] = sx(w.dunLockOn);
                    r[2].ud[0] = sx(0xffffffff);
                    if (r[3].ud[0] != r[2].ud[0])
                    {
                        r[2].ud[0] = sx(w.dunLockOn2);
                        if (r[2].ud[0] != 0)
                        {
                            r[2].ud[0] = 0x1eb0000;
                            r[4].ud[0] = 0x1eb6410;
                            r[2].ud[0] = 0x1ea0000;
                            r[5].ud[0] = 0x1ea1d30;
                            if (call.callGuest(8, 0x121830, 0x1daf180))
                                return;
                        L1daf180:
                            r[1].ud[0] = 0x1eb0000;
                            f[1] = iventPos(call.ram).y;
                            r[2].ud[0] = 0x41b00000;
                            f[0] = r[2].uw[0];
                            f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                            r[1].ud[0] = 0x1eb0000;
                            iventPos(call.ram).y = f[0];
                            r[2].ud[0] = sb(w.dunDrawSpinSet[3]);
                            if (r[2].ud[0] == 0)
                            {
                                f[0] = gpWord(call, -0x79f8);
                                w.dunDrawSpin[3] = f[0];
                                r[2].ud[0] = 1;
                                w.dunDrawSpinSet[3] = static_cast<uint8_t>(r[2].uw[0]);
                            }
                            f[1] = w.dunDrawSpin[3];
                            f[0] = gpWord(call, -0x7a00);
                            f[1] = bozo::fadd(call.ctx, f[1], f[0]);
                            w.dunDrawSpin[3] = f[1];
                            f[0] = gpWord(call, -0x7bbc);
                            {
                                const bool c = bozo::ps2f::lt(f[1], f[0]);
                                call.leaveCondition(c);
                                if (c)
                                    goto L1daf1f0;
                            }
                            f[1] = w.dunDrawSpin[3];
                            f[0] = gpWord(call, -0x79f4);
                            f[0] = bozo::fsub(call.ctx, f[1], f[0]);
                            w.dunDrawSpin[3] = f[0];
                        L1daf1f0:
                            f[12] = w.dunDrawSpin[3];
                            if (call.callGuest(8, 0x11d8a0, 0x1daf1fc))
                                return;
                        L1daf1fc:
                            r[2].ud[0] = 0x3f000000;
                            f[1] = r[2].uw[0];
                            f[1] = bozo::fmul(call.ctx, f[1], f[0]);
                            r[1].ud[0] = 0x1eb0000;
                            f[0] = iventPos(call.ram).y;
                            f[0] = bozo::fadd(call.ctx, f[0], f[1]);
                            r[1].ud[0] = 0x1eb0000;
                            iventPos(call.ram).y = f[0];
                            r[5].ud[0] = sx(world().dunStatus);
                            r[2].ud[0] = 0x1dc0000;
                            r[2].ud[0] = 0x1dc1b40;
                            r[4].ud[0] = sx(call.sp() + 0x660);
                            lq(call.ram, r[2].uw[0], &r[3]);
                            r[2].ud[0] = dunCharaHitHeights(call.ram).heights45;
                            sq(call.ram, r[4].uw[0], &r[3]);
                            dword(call, r[4].uw[0] + 0x10) = r[2].ud[0];
                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[5].uw[0])));
                            r[2].ud[0] = sx(r[2].uw[0] << 2);
                            r[2].ud[0] = sx(r[2].uw[0] + call.sp());
                            f[2] = word(call, r[2].uw[0] + 0x660);
                            r[1].ud[0] = 0x1eb0000;
                            f[1] = iventPos(call.ram).y;
                            r[2].ud[0] = 0x41700000;
                            f[0] = r[2].uw[0];
                            f[0] = bozo::fsub(call.ctx, f[2], f[0]);
                            f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                            r[1].ud[0] = 0x1eb0000;
                            iventPos(call.ram).y = f[0];
                            r[4].ud[0] = sx(w.dunBicModel);
                            r[2].ud[0] = 0x1eb0000;
                            r[5].ud[0] = 0x1eb6410;
                            if (call.callGuest(8, 0x127ee0, 0x1daf288))
                                return;
                        }
                    }
                L1daf288:
                    r[1].ud[0] = 0x1eb0000;
                    r[2].ud[0] = sx(bombInfo(call.ram).aiming);
                    if (r[2].ud[0] != 0)
                    {
                        r[4].ud[0] = sx(w.dunBombLockModel);
                        r[2].ud[0] = 0x1eb0000;
                        r[5].ud[0] = 0x1eb62f0;
                        if (call.callGuest(8, 0x127ee0, 0x1daf2ac))
                            return;
                    L1daf2ac:
                        r[4].ud[0] = sx(w.dunBombLockModel);
                        if (call.callGuest(8, 0x12ed80, 0x1daf2b8))
                            return;
                    }
                L1daf2b8:
                    r[2].ud[0] = sx(w.dunHudFlag);
                    if (r[2].ud[0] == 0)
                    {
                        r[2].ud[0] = sx(world().dunEventMode);
                        if (r[2].ud[0] == 0)
                        {
                            r[4] = {};
                            if (call.callGuest(8, 0x12eec0, 0x1daf2dc))
                                return;
                        L1daf2dc:
                            r[4].ud[0] = sx(world().dunRandomItem);
                            if (call.callGuest(8, 0x1d6be0, 0x1daf2e8))
                                return;
                        L1daf2e8:
                            r[2].ud[0] = 0x1eb0000;
                            r[4].ud[0] = 0x1ea8300;
                            if (call.callGuest(8, 0x1d7940, 0x1daf2f8))
                                return;
                        }
                    }
                L1daf2f8:
                    r[2].ud[0] = sx(gpWord(call, -0x6378));
                    if (r[2].ud[0] == 0)
                    {
                        r[2].ud[0] = 0x1c70000;
                        r[4].ud[0] = 0x1c75870;
                        r[5].ud[0] = 0;
                        r[6].ud[0] = 0x12;
                        if (call.callGuest(8, 0x133070, 0x1daf31c))
                            return;
                    L1daf31c:
                        r[4].ud[0] = sx(call.sp() + 0x690);
                        r[2].ud[0] = dword(call, call.gpRelative(-0x7408));
                        DC_FIELD(GsAlphaReg, value, call.ram, r[4].uw[0]) = r[2].ud[0];
                        r[3].ud[0] = byte(call, call.sp() + 0x690);
                        r[6].ud[0] = 0 & 0x3;
                        r[2].ud[0] = sx(0xfffffffc);
                        r[2].ud[0] = r[3].ud[0] & r[2].ud[0];
                        r[2].ud[0] = r[2].ud[0] | r[6].ud[0];
                        byte(call, call.sp() + 0x690) = static_cast<uint8_t>(r[2].uw[0]);
                        r[5].ud[0] = byte(call, call.sp() + 0x690);
                        r[3].ud[0] = 0 + 0x8;
                        r[2].ud[0] = sx(0xfffffff3);
                        r[2].ud[0] = r[5].ud[0] & r[2].ud[0];
                        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
                        byte(call, call.sp() + 0x690) = static_cast<uint8_t>(r[2].uw[0]);
                        r[5].ud[0] = byte(call, call.sp() + 0x690);
                        r[3].ud[0] = sx(r[6].uw[0] << 4);
                        r[2].ud[0] = sx(0xffffffcf);
                        r[2].ud[0] = r[5].ud[0] & r[2].ud[0];
                        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
                        byte(call, call.sp() + 0x690) = static_cast<uint8_t>(r[2].uw[0]);
                        r[5].ud[0] = byte(call, call.sp() + 0x690);
                        r[3].ud[0] = 0 + 0x40;
                        r[2].ud[0] = sx(0xffffff3f);
                        r[2].ud[0] = r[5].ud[0] & r[2].ud[0];
                        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
                        byte(call, call.sp() + 0x690) = static_cast<uint8_t>(r[2].uw[0]);
                        if (call.callGuest(8, 0x12ef90, 0x1daf390))
                            return;
                    L1daf390:
                        r[4].ud[0] = sx(call.sp() + 0x698);
                        r[2].ud[0] = dword(call, call.gpRelative(-0x7410));
                        DC_FIELD(GsZbufReg, value, call.ram, r[4].uw[0]) = r[2].ud[0];
                        r[5].ud[0] = byte(call, call.sp() + 0x69c);
                        r[3].ud[0] = 0 + 0x1;
                        r[2].ud[0] = sx(0xfffffffe);
                        r[2].ud[0] = r[5].ud[0] & r[2].ud[0];
                        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
                        byte(call, call.sp() + 0x69c) = static_cast<uint8_t>(r[2].uw[0]);
                        if (call.callGuest(8, 0x12eec0, 0x1daf3bc))
                            return;
                    L1daf3bc:
                        r[16] = {};
                        goto L1daf3ec;
                    L1daf3c8:
                        r[2].ud[0] = sx(r[16].uw[0] << 5);
                        r[2].ud[0] = sx(r[2].uw[0] - r[16].uw[0]);
                        r[3].ud[0] = sx(r[2].uw[0] << 6);
                        r[2].ud[0] = 0x1e60000;
                        r[2].ud[0] = 0x1e59480;
                        r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                        if (call.callGuest(8, 0x1b79f0, 0x1daf3e8))
                            return;
                    L1daf3e8:
                        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
                    L1daf3ec:
                        r[2].ud[0] = sd(r[16].ud[0]) < 4 ? 1 : 0;
                        if (r[2].ud[0] != 0)
                        {
                            if (call.checkpoint(32, 0x1daf3c8))
                                return;
                            goto L1daf3c8;
                        }
                        r[2].ud[0] = 0x1ec0000;
                        r[4].ud[0] = 0x1ebdae0;
                        if (call.callGuest(8, 0x1b31a0, 0x1daf408))
                            return;
                    L1daf408:
                        r[16] = {};
                        goto L1daf46c;
                    L1daf414:
                        r[2].ud[0] = sx(r[16].uw[0] << 4);
                        r[3].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
                        r[2].ud[0] = sx(r[3].uw[0] << 2);
                        r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
                        r[3].ud[0] = sx(r[2].uw[0] << 5);
                        r[2].ud[0] = 0x1ec0000;
                        r[2].ud[0] = 0x1ebe140;
                        r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                        if (call.callGuest(8, 0x1b31a0, 0x1daf43c))
                            return;
                    L1daf43c:
                        r[17].ud[0] = sx(r[16].uw[0] << 5);
                        r[2].ud[0] = 0x1ec0000;
                        r[2].ud[0] = 0x1ec4740;
                        r[4].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
                        if (call.callGuest(8, 0x1b3610, 0x1daf454))
                            return;
                    L1daf454:
                        r[2].ud[0] = 0x1ec0000;
                        r[2].ud[0] = 0x1ec4940;
                        r[4].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
                        if (call.callGuest(8, 0x1b3610, 0x1daf468))
                            return;
                    L1daf468:
                        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
                    L1daf46c:
                        r[2].ud[0] = sd(r[16].ud[0]) < 16 ? 1 : 0;
                        if (r[2].ud[0] != 0)
                        {
                            if (call.checkpoint(32, 0x1daf414))
                                return;
                            goto L1daf414;
                        }
                        r[2].ud[0] = 0x1ec0000;
                        r[4].ud[0] = 0x1ec4b40;
                        if (call.callGuest(8, 0x1b2d50, 0x1daf488))
                            return;
                    L1daf488:
                        r[2].ud[0] = sx(w.dunHudFlag);
                        if (r[2].ud[0] == 0)
                        {
                            r[2].ud[0] = sx(world().dunEventMode);
                            if (r[2].ud[0] == 0)
                            {
                                r[4].ud[0] = sx(w.dunShots);
                                if (call.callGuest(8, 0x1abc40, 0x1daf4ac))
                                    return;
                            L1daf4ac:
                                r[2].ud[0] = 0x1f00000;
                                r[4].ud[0] = 0x1efc000;
                                if (call.callGuest(8, 0x1aea20, 0x1daf4bc))
                                    return;
                            L1daf4bc:
                                r[2].ud[0] = 0x1f00000;
                                r[4].ud[0] = 0x1efb2f0;
                                if (call.callGuest(8, 0x1af1e0, 0x1daf4cc))
                                    return;
                            }
                        }
                    L1daf4cc:
                        r[2].ud[0] = 0x1e60000;
                        r[4].ud[0] = 0x1e58f40;
                        if (call.callGuest(8, 0x1d6940, 0x1daf4dc))
                            return;
                    L1daf4dc:
                        r[2].ud[0] = 0x1eb0000;
                        r[4].ud[0] = 0x1eb6310;
                        if (call.callGuest(8, 0x163980, 0x1daf4ec))
                            return;
                    L1daf4ec:
                        r[2].ud[0] = 0x1eb0000;
                        r[4].ud[0] = 0x1eb6310;
                        if (call.callGuest(8, 0x163480, 0x1daf4fc))
                            return;
                    L1daf4fc:
                        r[4] = {};
                        if (call.callGuest(8, 0x12ef90, 0x1daf508))
                            return;
                    L1daf508:
                        r[4] = {};
                        if (call.callGuest(8, 0x12eec0, 0x1daf514))
                            return;
                    }
                L1daf514:
                    r[3].ud[0] = sx(w.dunFloorTitle);
                    r[2].ud[0] = 1;
                    if (r[3].ud[0] == r[2].ud[0])
                    {
                        r[1].ud[0] = 0x1d50000;
                        r[2].ud[0] = sx(btEventInfo(call.ram).floorTitleOff);
                        if (r[2].ud[0] == 0)
                        {
                            r[2].ud[0] = 0x1c70000;
                            r[4].ud[0] = 0x1c75870;
                            r[2].ud[0] = 0x1f00000;
                            r[5].ud[0] = 0x1f06880;
                            r[6].ud[0] = sx(0xffffffff);
                            if (call.callGuest(8, 0x1312d0, 0x1daf550))
                                return;
                        L1daf550:
                            w.dunStartLogoTexture = r[2].uw[0];
                            r[16] = {};
                            r[17] = {};
                            r[2].ud[0] = sx(world().dunStatus);
                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, floor, call.ram, r[2].uw[0])));
                            r[2].ud[0] = sd(r[2].ud[0]) < 9 ? 1 : 0;
                            if (r[2].ud[0] == 0)
                            {
                                r[17].ud[0] = sx(0xffffffdc);
                            }
                            r[2].ud[0] = 0x1c70000;
                            r[4].ud[0] = 0x1c75870;
                            r[5].ud[0] = 0;
                            r[6].ud[0] = 8;
                            if (call.callGuest(8, 0x133070, 0x1daf58c))
                                return;
                        L1daf58c:
                            r[2].ud[0] = sx(world().languageCode);
                            if (r[2].ud[0] == 0)
                            {
                                r[4].ud[0] = sx(world().dunNumber);
                                r[1].ud[0] = r[4].ud[0] < 0x6 ? 1 : 0;
                                if (r[1].ud[0] != 0)
                                {
                                    r[2].ud[0] = 0x1dc0000;
                                    r[3].ud[0] = 0x1dc2ee0;
                                    r[2].ud[0] = sx(r[4].uw[0] << 2);
                                    r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                    r[2].ud[0] = sx(word(call, r[2].uw[0]));
                                    {
                                        const uint32_t target = r[2].uw[0];
                                        if (call.checkpoint(8, target))
                                            return;
                                        if (call.jump(target))
                                            return;
                                        switch (target)
                                        {
                                        case 0x1daf5c4: goto L1daf5c4;
                                        case 0x1daf670: goto L1daf670;
                                        case 0x1daf6c8: goto L1daf6c8;
                                        case 0x1daf774: goto L1daf774;
                                        case 0x1daf7d0: goto L1daf7d0;
                                        case 0x1daf880: goto L1daf880;
                                        default: break;
                                        }
                                        call.tailCall(target); // none of the cases: dispatched (bozo_call_indirect)
                                        return;
                                    }
                                L1daf5c4:
                                    word(call, call.sp() + 0x250) = 0;
                                    word(call, call.sp() + 0x254) = 0;
                                    r[4].ud[0] = 0x72;
                                    word(call, call.sp() + 0x258) = r[4].uw[0];
                                    r[3].ud[0] = 0x32;
                                    word(call, call.sp() + 0x25c) = r[3].uw[0];
                                    r[2].ud[0] = sx(r[17].uw[0] + 0xe2);
                                    word(call, call.sp() + 0x240) = r[2].uw[0];
                                    r[2].ud[0] = 0xaa;
                                    word(call, call.sp() + 0x244) = r[2].uw[0];
                                    word(call, call.sp() + 0x248) = r[4].uw[0];
                                    word(call, call.sp() + 0x24c) = r[3].uw[0];
                                    r[1].ud[0] = 0x1eb0000;
                                    r[8].ud[0] = static_cast<uint8_t>(rogoAlphaA(call.ram).alpha);
                                    r[4].ud[0] = 0;
                                    r[5].ud[0] = sx(w.dunStartLogoTexture);
                                    r[6].ud[0] = sx(call.sp() + 0x240);
                                    r[7].ud[0] = sx(call.sp() + 0x250);
                                    if (call.callGuest(8, 0x15c310, 0x1daf614))
                                        return;
                                L1daf614:
                                    r[2].ud[0] = 0x72;
                                    word(call, call.sp() + 0x270) = r[2].uw[0];
                                    word(call, call.sp() + 0x274) = 0;
                                    r[4].ud[0] = 0x4c;
                                    word(call, call.sp() + 0x278) = r[4].uw[0];
                                    r[3].ud[0] = 0x32;
                                    word(call, call.sp() + 0x27c) = r[3].uw[0];
                                    r[2].ud[0] = 0x17d;
                                    word(call, call.sp() + 0x260) = r[2].uw[0];
                                    r[2].ud[0] = 0xaa;
                                    word(call, call.sp() + 0x264) = r[2].uw[0];
                                    word(call, call.sp() + 0x268) = r[4].uw[0];
                                    word(call, call.sp() + 0x26c) = r[3].uw[0];
                                    r[1].ud[0] = 0x1eb0000;
                                    r[8].ud[0] = static_cast<uint8_t>(rogoAlphaA(call.ram).alpha);
                                    r[4].ud[0] = 0;
                                    r[5].ud[0] = sx(w.dunStartLogoTexture);
                                    r[6].ud[0] = sx(call.sp() + 0x260);
                                    r[7].ud[0] = sx(call.sp() + 0x270);
                                    if (call.callGuest(8, 0x15c310, 0x1daf668))
                                        return;
                                L1daf668:
                                    goto L1daf8d4;
                                L1daf670:
                                    word(call, call.sp() + 0x290) = 0;
                                    word(call, call.sp() + 0x294) = 0;
                                    r[4].ud[0] = 0xbe;
                                    word(call, call.sp() + 0x298) = r[4].uw[0];
                                    r[3].ud[0] = 0x32;
                                    word(call, call.sp() + 0x29c) = r[3].uw[0];
                                    word(call, call.sp() + 0x280) = r[4].uw[0];
                                    r[2].ud[0] = 0xaa;
                                    word(call, call.sp() + 0x284) = r[2].uw[0];
                                    word(call, call.sp() + 0x288) = r[4].uw[0];
                                    word(call, call.sp() + 0x28c) = r[3].uw[0];
                                    r[1].ud[0] = 0x1eb0000;
                                    r[8].ud[0] = static_cast<uint8_t>(rogoAlphaA(call.ram).alpha);
                                    r[4].ud[0] = 0;
                                    r[5].ud[0] = sx(w.dunStartLogoTexture);
                                    r[6].ud[0] = sx(call.sp() + 0x280);
                                    r[7].ud[0] = sx(call.sp() + 0x290);
                                    if (call.callGuest(8, 0x15c310, 0x1daf6bc))
                                        return;
                                L1daf6bc:
                                    r[16].ud[0] = 0x40;
                                    goto L1daf8d4;
                                L1daf6c8:
                                    word(call, call.sp() + 0x2b0) = 0;
                                    word(call, call.sp() + 0x2b4) = 0;
                                    r[4].ud[0] = 0x4c;
                                    word(call, call.sp() + 0x2b8) = r[4].uw[0];
                                    r[3].ud[0] = 0x32;
                                    word(call, call.sp() + 0x2bc) = r[3].uw[0];
                                    r[2].ud[0] = sx(r[17].uw[0] + 0xf5);
                                    word(call, call.sp() + 0x2a0) = r[2].uw[0];
                                    r[2].ud[0] = 0xaa;
                                    word(call, call.sp() + 0x2a4) = r[2].uw[0];
                                    word(call, call.sp() + 0x2a8) = r[4].uw[0];
                                    word(call, call.sp() + 0x2ac) = r[3].uw[0];
                                    r[1].ud[0] = 0x1eb0000;
                                    r[8].ud[0] = static_cast<uint8_t>(rogoAlphaA(call.ram).alpha);
                                    r[4].ud[0] = 0;
                                    r[5].ud[0] = sx(w.dunStartLogoTexture);
                                    r[6].ud[0] = sx(call.sp() + 0x2a0);
                                    r[7].ud[0] = sx(call.sp() + 0x2b0);
                                    if (call.callGuest(8, 0x15c310, 0x1daf718))
                                        return;
                                L1daf718:
                                    r[4].ud[0] = 0x4c;
                                    word(call, call.sp() + 0x2d0) = r[4].uw[0];
                                    word(call, call.sp() + 0x2d4) = 0;
                                    word(call, call.sp() + 0x2d8) = r[4].uw[0];
                                    r[3].ud[0] = 0x32;
                                    word(call, call.sp() + 0x2dc) = r[3].uw[0];
                                    r[2].ud[0] = 0x159;
                                    word(call, call.sp() + 0x2c0) = r[2].uw[0];
                                    r[2].ud[0] = 0xaa;
                                    word(call, call.sp() + 0x2c4) = r[2].uw[0];
                                    word(call, call.sp() + 0x2c8) = r[4].uw[0];
                                    word(call, call.sp() + 0x2cc) = r[3].uw[0];
                                    r[1].ud[0] = 0x1eb0000;
                                    r[8].ud[0] = static_cast<uint8_t>(rogoAlphaA(call.ram).alpha);
                                    r[4].ud[0] = 0;
                                    r[5].ud[0] = sx(w.dunStartLogoTexture);
                                    r[6].ud[0] = sx(call.sp() + 0x2c0);
                                    r[7].ud[0] = sx(call.sp() + 0x2d0);
                                    if (call.callGuest(8, 0x15c310, 0x1daf768))
                                        return;
                                L1daf768:
                                    r[16].ud[0] = sx(0xffffffdc);
                                    goto L1daf8d4;
                                L1daf774:
                                    word(call, call.sp() + 0x2f0) = 0;
                                    word(call, call.sp() + 0x2f4) = 0;
                                    r[4].ud[0] = 0x98;
                                    word(call, call.sp() + 0x2f8) = r[4].uw[0];
                                    r[3].ud[0] = 0x32;
                                    word(call, call.sp() + 0x2fc) = r[3].uw[0];
                                    r[2].ud[0] = 0xe8;
                                    word(call, call.sp() + 0x2e0) = r[2].uw[0];
                                    r[2].ud[0] = 0xaa;
                                    word(call, call.sp() + 0x2e4) = r[2].uw[0];
                                    word(call, call.sp() + 0x2e8) = r[4].uw[0];
                                    word(call, call.sp() + 0x2ec) = r[3].uw[0];
                                    r[1].ud[0] = 0x1eb0000;
                                    r[8].ud[0] = static_cast<uint8_t>(rogoAlphaA(call.ram).alpha);
                                    r[4].ud[0] = 0;
                                    r[5].ud[0] = sx(w.dunStartLogoTexture);
                                    r[6].ud[0] = sx(call.sp() + 0x2e0);
                                    r[7].ud[0] = sx(call.sp() + 0x2f0);
                                    if (call.callGuest(8, 0x15c310, 0x1daf7c4))
                                        return;
                                L1daf7c4:
                                    r[16].ud[0] = 0x40;
                                    goto L1daf8d4;
                                L1daf7d0:
                                    word(call, call.sp() + 0x310) = 0;
                                    word(call, call.sp() + 0x314) = 0;
                                    r[4].ud[0] = 0x4c;
                                    word(call, call.sp() + 0x318) = r[4].uw[0];
                                    r[3].ud[0] = 0x32;
                                    word(call, call.sp() + 0x31c) = r[3].uw[0];
                                    r[2].ud[0] = sx(r[17].uw[0] + 0xd7);
                                    word(call, call.sp() + 0x300) = r[2].uw[0];
                                    r[2].ud[0] = 0xaa;
                                    word(call, call.sp() + 0x304) = r[2].uw[0];
                                    word(call, call.sp() + 0x308) = r[4].uw[0];
                                    word(call, call.sp() + 0x30c) = r[3].uw[0];
                                    r[1].ud[0] = 0x1eb0000;
                                    r[8].ud[0] = static_cast<uint8_t>(rogoAlphaA(call.ram).alpha);
                                    r[4].ud[0] = 0;
                                    r[5].ud[0] = sx(w.dunStartLogoTexture);
                                    r[6].ud[0] = sx(call.sp() + 0x300);
                                    r[7].ud[0] = sx(call.sp() + 0x310);
                                    if (call.callGuest(8, 0x15c310, 0x1daf820))
                                        return;
                                L1daf820:
                                    r[2].ud[0] = 0x4c;
                                    word(call, call.sp() + 0x330) = r[2].uw[0];
                                    word(call, call.sp() + 0x334) = 0;
                                    r[4].ud[0] = 0xbe;
                                    word(call, call.sp() + 0x338) = r[4].uw[0];
                                    r[3].ud[0] = 0x32;
                                    word(call, call.sp() + 0x33c) = r[3].uw[0];
                                    r[2].ud[0] = 0x13b;
                                    word(call, call.sp() + 0x320) = r[2].uw[0];
                                    r[2].ud[0] = 0xaa;
                                    word(call, call.sp() + 0x324) = r[2].uw[0];
                                    word(call, call.sp() + 0x328) = r[4].uw[0];
                                    word(call, call.sp() + 0x32c) = r[3].uw[0];
                                    r[1].ud[0] = 0x1eb0000;
                                    r[8].ud[0] = static_cast<uint8_t>(rogoAlphaA(call.ram).alpha);
                                    r[4].ud[0] = 0;
                                    r[5].ud[0] = sx(w.dunStartLogoTexture);
                                    r[6].ud[0] = sx(call.sp() + 0x320);
                                    r[7].ud[0] = sx(call.sp() + 0x330);
                                    if (call.callGuest(8, 0x15c310, 0x1daf874))
                                        return;
                                L1daf874:
                                    r[16].ud[0] = sx(0xffffffc0);
                                    goto L1daf8d4;
                                L1daf880:
                                    word(call, call.sp() + 0x350) = 0;
                                    word(call, call.sp() + 0x354) = 0;
                                    r[4].ud[0] = 0x98;
                                    word(call, call.sp() + 0x358) = r[4].uw[0];
                                    r[3].ud[0] = 0x32;
                                    word(call, call.sp() + 0x35c) = r[3].uw[0];
                                    r[2].ud[0] = 0x135;
                                    word(call, call.sp() + 0x340) = r[2].uw[0];
                                    r[2].ud[0] = 0xaa;
                                    word(call, call.sp() + 0x344) = r[2].uw[0];
                                    word(call, call.sp() + 0x348) = r[4].uw[0];
                                    word(call, call.sp() + 0x34c) = r[3].uw[0];
                                    r[1].ud[0] = 0x1eb0000;
                                    r[8].ud[0] = static_cast<uint8_t>(rogoAlphaA(call.ram).alpha);
                                    r[4].ud[0] = 0;
                                    r[5].ud[0] = sx(w.dunStartLogoTexture);
                                    r[6].ud[0] = sx(call.sp() + 0x340);
                                    r[7].ud[0] = sx(call.sp() + 0x350);
                                    if (call.callGuest(8, 0x15c310, 0x1daf8d0))
                                        return;
                                L1daf8d0:
                                    r[16].ud[0] = sx(0xffffffc0);
                                }
                            L1daf8d4:
                                r[2].ud[0] = sx(world().btUraDungeon);
                                if (r[2].ud[0] != 0)
                                {
                                    r[2].ud[0] = 0x13a;
                                    word(call, call.sp() + 0x370) = r[2].uw[0];
                                    r[2].ud[0] = 0x78;
                                    word(call, call.sp() + 0x374) = r[2].uw[0];
                                    r[4].ud[0] = 0x40;
                                    word(call, call.sp() + 0x378) = r[4].uw[0];
                                    r[3].ud[0] = 0x38;
                                    word(call, call.sp() + 0x37c) = r[3].uw[0];
                                    r[2].ud[0] = 0x120;
                                    word(call, call.sp() + 0x360) = r[2].uw[0];
                                    r[2].ud[0] = 0xe6;
                                    word(call, call.sp() + 0x364) = r[2].uw[0];
                                    word(call, call.sp() + 0x368) = r[4].uw[0];
                                    word(call, call.sp() + 0x36c) = r[3].uw[0];
                                    r[1].ud[0] = 0x1eb0000;
                                    r[8].ud[0] = static_cast<uint8_t>(rogoAlphaA(call.ram).alpha);
                                    r[4].ud[0] = 0;
                                    r[5].ud[0] = sx(w.dunStartLogoTexture);
                                    r[6].ud[0] = sx(call.sp() + 0x360);
                                    r[7].ud[0] = sx(call.sp() + 0x370);
                                    if (call.callGuest(8, 0x15c310, 0x1daf938))
                                        return;
                                L1daf938:
                                    goto L1daf9ac;
                                }
                                r[2].ud[0] = sx(world().dunStatus);
                                r[1].ud[0] = 0x10000;
                                r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                                r[2].ud[0] = sx(word(call, r[1].uw[0] - 0x74f0));
                                if (sd(r[2].ud[0]) >= 0)
                                {
                                    word(call, call.sp() + 0x390) = 0;
                                    r[2].ud[0] = 0x78;
                                    word(call, call.sp() + 0x394) = r[2].uw[0];
                                    r[4].ud[0] = 0xd8;
                                    word(call, call.sp() + 0x398) = r[4].uw[0];
                                    r[3].ud[0] = 0x30;
                                    word(call, call.sp() + 0x39c) = r[3].uw[0];
                                    r[2].ud[0] = 0xd4;
                                    word(call, call.sp() + 0x380) = r[2].uw[0];
                                    r[2].ud[0] = 0xe6;
                                    word(call, call.sp() + 0x384) = r[2].uw[0];
                                    word(call, call.sp() + 0x388) = r[4].uw[0];
                                    word(call, call.sp() + 0x38c) = r[3].uw[0];
                                    r[1].ud[0] = 0x1eb0000;
                                    r[8].ud[0] = static_cast<uint8_t>(rogoAlphaA(call.ram).alpha);
                                    r[4].ud[0] = 0;
                                    r[5].ud[0] = sx(w.dunStartLogoTexture);
                                    r[6].ud[0] = sx(call.sp() + 0x380);
                                    r[7].ud[0] = sx(call.sp() + 0x390);
                                    if (call.callGuest(8, 0x15c310, 0x1daf9ac))
                                        return;
                                }
                            }
                        L1daf9ac:
                            r[2].ud[0] = sx(world().languageCode);
                            if (sd(r[2].ud[0]) > 0)
                            {
                                r[4].ud[0] = sx(world().dunNumber);
                                r[1].ud[0] = r[4].ud[0] < 0x7 ? 1 : 0;
                                if (r[1].ud[0] != 0)
                                {
                                    r[2].ud[0] = 0x1dc0000;
                                    r[3].ud[0] = 0x1dc2ec0;
                                    r[2].ud[0] = sx(r[4].uw[0] << 2);
                                    r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                    r[2].ud[0] = sx(word(call, r[2].uw[0]));
                                    {
                                        const uint32_t target = r[2].uw[0];
                                        if (call.checkpoint(8, target))
                                            return;
                                        if (call.jump(target))
                                            return;
                                        switch (target)
                                        {
                                        case 0x1daf9e4: goto L1daf9e4;
                                        case 0x1dafa40: goto L1dafa40;
                                        case 0x1dafab4: goto L1dafab4;
                                        case 0x1dafb24: goto L1dafb24;
                                        case 0x1dafb80: goto L1dafb80;
                                        case 0x1dafc30: goto L1dafc30;
                                        case 0x1dafc8c: goto L1dafc8c;
                                        default: break;
                                        }
                                        call.tailCall(target); // none of the cases: dispatched (bozo_call_indirect)
                                        return;
                                    }
                                L1daf9e4:
                                    word(call, call.sp() + 0x3b0) = 0;
                                    word(call, call.sp() + 0x3b4) = 0;
                                    r[4].ud[0] = 0x2d;
                                    word(call, call.sp() + 0x3b8) = r[4].uw[0];
                                    r[3].ud[0] = 0x32;
                                    word(call, call.sp() + 0x3bc) = r[3].uw[0];
                                    r[2].ud[0] = sx(r[17].uw[0] + 0x122);
                                    word(call, call.sp() + 0x3a0) = r[2].uw[0];
                                    r[2].ud[0] = 0xaa;
                                    word(call, call.sp() + 0x3a4) = r[2].uw[0];
                                    word(call, call.sp() + 0x3a8) = r[4].uw[0];
                                    word(call, call.sp() + 0x3ac) = r[3].uw[0];
                                    r[1].ud[0] = 0x1eb0000;
                                    r[8].ud[0] = static_cast<uint8_t>(rogoAlphaA(call.ram).alpha);
                                    r[4].ud[0] = 0;
                                    r[5].ud[0] = sx(w.dunStartLogoTexture);
                                    r[6].ud[0] = sx(call.sp() + 0x3a0);
                                    r[7].ud[0] = sx(call.sp() + 0x3b0);
                                    if (call.callGuest(8, 0x15c310, 0x1dafa34))
                                        return;
                                L1dafa34:
                                    r[16].ud[0] = sx(0xffffffec);
                                    goto L1dafce0;
                                L1dafa40:
                                    word(call, call.sp() + 0x3d0) = 0;
                                    word(call, call.sp() + 0x3d4) = 0;
                                    r[4].ud[0] = 0xda;
                                    word(call, call.sp() + 0x3d8) = r[4].uw[0];
                                    r[3].ud[0] = 0x32;
                                    word(call, call.sp() + 0x3dc) = r[3].uw[0];
                                    r[2].ud[0] = 0xa0;
                                    word(call, call.sp() + 0x3c0) = r[2].uw[0];
                                    r[2].ud[0] = 0xaa;
                                    word(call, call.sp() + 0x3c4) = r[2].uw[0];
                                    word(call, call.sp() + 0x3c8) = r[4].uw[0];
                                    word(call, call.sp() + 0x3cc) = r[3].uw[0];
                                    r[1].ud[0] = 0x1eb0000;
                                    r[8].ud[0] = static_cast<uint8_t>(rogoAlphaA(call.ram).alpha);
                                    r[4].ud[0] = 0;
                                    r[5].ud[0] = sx(w.dunStartLogoTexture);
                                    r[6].ud[0] = sx(call.sp() + 0x3c0);
                                    r[7].ud[0] = sx(call.sp() + 0x3d0);
                                    if (call.callGuest(8, 0x15c310, 0x1dafa90))
                                        return;
                                L1dafa90:
                                    r[16].ud[0] = 0x40;
                                    r[2].ud[0] = sx(world().dunStatus);
                                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, floor, call.ram, r[2].uw[0])));
                                    r[1].ud[0] = sd(r[2].ud[0]) < 9 ? 1 : 0;
                                    if (r[1].ud[0] != 0)
                                    {
                                        r[16].ud[0] = 0x20;
                                        goto L1dafce0;
                                    L1dafab4:
                                        word(call, call.sp() + 0x3f0) = 0;
                                        word(call, call.sp() + 0x3f4) = 0;
                                        r[4].ud[0] = 0x91;
                                        word(call, call.sp() + 0x3f8) = r[4].uw[0];
                                        r[3].ud[0] = 0x32;
                                        word(call, call.sp() + 0x3fc) = r[3].uw[0];
                                        r[2].ud[0] = 0xc8;
                                        word(call, call.sp() + 0x3e0) = r[2].uw[0];
                                        r[2].ud[0] = 0xaa;
                                        word(call, call.sp() + 0x3e4) = r[2].uw[0];
                                        word(call, call.sp() + 0x3e8) = r[4].uw[0];
                                        word(call, call.sp() + 0x3ec) = r[3].uw[0];
                                        r[1].ud[0] = 0x1eb0000;
                                        r[8].ud[0] = static_cast<uint8_t>(rogoAlphaA(call.ram).alpha);
                                        r[4].ud[0] = 0;
                                        r[5].ud[0] = sx(w.dunStartLogoTexture);
                                        r[6].ud[0] = sx(call.sp() + 0x3e0);
                                        r[7].ud[0] = sx(call.sp() + 0x3f0);
                                        if (call.callGuest(8, 0x15c310, 0x1dafb04))
                                            return;
                                    L1dafb04:
                                        r[2].ud[0] = sx(world().dunStatus);
                                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, floor, call.ram, r[2].uw[0])));
                                        r[2].ud[0] = sd(r[2].ud[0]) < 9 ? 1 : 0;
                                        if (r[2].ud[0] == 0)
                                        {
                                            r[16].ud[0] = 0x20;
                                            goto L1dafce0;
                                        L1dafb24:
                                            word(call, call.sp() + 0x410) = 0;
                                            word(call, call.sp() + 0x414) = 0;
                                            r[4].ud[0] = 0x8e;
                                            word(call, call.sp() + 0x418) = r[4].uw[0];
                                            r[3].ud[0] = 0x32;
                                            word(call, call.sp() + 0x41c) = r[3].uw[0];
                                            r[2].ud[0] = sx(r[17].uw[0] + 0xdc);
                                            word(call, call.sp() + 0x400) = r[2].uw[0];
                                            r[2].ud[0] = 0xaa;
                                            word(call, call.sp() + 0x404) = r[2].uw[0];
                                            word(call, call.sp() + 0x408) = r[4].uw[0];
                                            word(call, call.sp() + 0x40c) = r[3].uw[0];
                                            r[1].ud[0] = 0x1eb0000;
                                            r[8].ud[0] = static_cast<uint8_t>(rogoAlphaA(call.ram).alpha);
                                            r[4].ud[0] = 0;
                                            r[5].ud[0] = sx(w.dunStartLogoTexture);
                                            r[6].ud[0] = sx(call.sp() + 0x400);
                                            r[7].ud[0] = sx(call.sp() + 0x410);
                                            if (call.callGuest(8, 0x15c310, 0x1dafb74))
                                                return;
                                        L1dafb74:
                                            r[16].ud[0] = 0x10;
                                            goto L1dafce0;
                                        L1dafb80:
                                            word(call, call.sp() + 0x430) = 0;
                                            word(call, call.sp() + 0x434) = 0;
                                            r[4].ud[0] = 0x4b;
                                            word(call, call.sp() + 0x438) = r[4].uw[0];
                                            r[3].ud[0] = 0x32;
                                            word(call, call.sp() + 0x43c) = r[3].uw[0];
                                            r[2].ud[0] = sx(r[17].uw[0] + 0xc3);
                                            word(call, call.sp() + 0x420) = r[2].uw[0];
                                            r[2].ud[0] = 0xaa;
                                            word(call, call.sp() + 0x424) = r[2].uw[0];
                                            word(call, call.sp() + 0x428) = r[4].uw[0];
                                            word(call, call.sp() + 0x42c) = r[3].uw[0];
                                            r[1].ud[0] = 0x1eb0000;
                                            r[8].ud[0] = static_cast<uint8_t>(rogoAlphaA(call.ram).alpha);
                                            r[4].ud[0] = 0;
                                            r[5].ud[0] = sx(w.dunStartLogoTexture);
                                            r[6].ud[0] = sx(call.sp() + 0x420);
                                            r[7].ud[0] = sx(call.sp() + 0x430);
                                            if (call.callGuest(8, 0x15c310, 0x1dafbd0))
                                                return;
                                        L1dafbd0:
                                            r[2].ud[0] = 0x60;
                                            word(call, call.sp() + 0x450) = r[2].uw[0];
                                            word(call, call.sp() + 0x454) = 0;
                                            r[4].ud[0] = 0xc0;
                                            word(call, call.sp() + 0x458) = r[4].uw[0];
                                            r[3].ud[0] = 0x32;
                                            word(call, call.sp() + 0x45c) = r[3].uw[0];
                                            r[2].ud[0] = 0x13b;
                                            word(call, call.sp() + 0x440) = r[2].uw[0];
                                            r[2].ud[0] = 0xaa;
                                            word(call, call.sp() + 0x444) = r[2].uw[0];
                                            word(call, call.sp() + 0x448) = r[4].uw[0];
                                            word(call, call.sp() + 0x44c) = r[3].uw[0];
                                            r[1].ud[0] = 0x1eb0000;
                                            r[8].ud[0] = static_cast<uint8_t>(rogoAlphaA(call.ram).alpha);
                                            r[4].ud[0] = 0;
                                            r[5].ud[0] = sx(w.dunStartLogoTexture);
                                            r[6].ud[0] = sx(call.sp() + 0x440);
                                            r[7].ud[0] = sx(call.sp() + 0x450);
                                            if (call.callGuest(8, 0x15c310, 0x1dafc24))
                                                return;
                                        L1dafc24:
                                            r[16].ud[0] = sx(0xffffffc0);
                                            goto L1dafce0;
                                        L1dafc30:
                                            word(call, call.sp() + 0x470) = 0;
                                            word(call, call.sp() + 0x474) = 0;
                                            r[4].ud[0] = 0xe1;
                                            word(call, call.sp() + 0x478) = r[4].uw[0];
                                            r[3].ud[0] = 0x32;
                                            word(call, call.sp() + 0x47c) = r[3].uw[0];
                                            r[2].ud[0] = 0x108;
                                            word(call, call.sp() + 0x460) = r[2].uw[0];
                                            r[2].ud[0] = 0xaa;
                                            word(call, call.sp() + 0x464) = r[2].uw[0];
                                            word(call, call.sp() + 0x468) = r[4].uw[0];
                                            word(call, call.sp() + 0x46c) = r[3].uw[0];
                                            r[1].ud[0] = 0x1eb0000;
                                            r[8].ud[0] = static_cast<uint8_t>(rogoAlphaA(call.ram).alpha);
                                            r[4].ud[0] = 0;
                                            r[5].ud[0] = sx(w.dunStartLogoTexture);
                                            r[6].ud[0] = sx(call.sp() + 0x460);
                                            r[7].ud[0] = sx(call.sp() + 0x470);
                                            if (call.callGuest(8, 0x15c310, 0x1dafc80))
                                                return;
                                        L1dafc80:
                                            r[16].ud[0] = sx(0xffffff80);
                                            goto L1dafce0;
                                        L1dafc8c:
                                            word(call, call.sp() + 0x490) = 0;
                                            word(call, call.sp() + 0x494) = 0;
                                            r[4].ud[0] = 0x8e;
                                            word(call, call.sp() + 0x498) = r[4].uw[0];
                                            r[3].ud[0] = 0x32;
                                            word(call, call.sp() + 0x49c) = r[3].uw[0];
                                            r[2].ud[0] = sx(r[17].uw[0] + 0xdc);
                                            word(call, call.sp() + 0x480) = r[2].uw[0];
                                            r[2].ud[0] = 0xaa;
                                            word(call, call.sp() + 0x484) = r[2].uw[0];
                                            word(call, call.sp() + 0x488) = r[4].uw[0];
                                            word(call, call.sp() + 0x48c) = r[3].uw[0];
                                            r[1].ud[0] = 0x1eb0000;
                                            r[8].ud[0] = static_cast<uint8_t>(rogoAlphaA(call.ram).alpha);
                                            r[4].ud[0] = 0;
                                            r[5].ud[0] = sx(w.dunStartLogoTexture);
                                            r[6].ud[0] = sx(call.sp() + 0x480);
                                            r[7].ud[0] = sx(call.sp() + 0x490);
                                            if (call.callGuest(8, 0x15c310, 0x1dafcdc))
                                                return;
                                        L1dafcdc:
                                            r[16].ud[0] = 0x10;
                                        }
                                    }
                                }
                            L1dafce0:
                                r[2].ud[0] = sx(world().btUraDungeon);
                                if (r[2].ud[0] != 0)
                                {
                                    r[5].ud[0] = 0x110;
                                    word(call, call.sp() + 0x4b0) = r[5].uw[0];
                                    r[2].ud[0] = 0x78;
                                    word(call, call.sp() + 0x4b4) = r[2].uw[0];
                                    r[4].ud[0] = 0x60;
                                    word(call, call.sp() + 0x4b8) = r[4].uw[0];
                                    r[3].ud[0] = 0x38;
                                    word(call, call.sp() + 0x4bc) = r[3].uw[0];
                                    word(call, call.sp() + 0x4a0) = r[5].uw[0];
                                    r[2].ud[0] = 0xe6;
                                    word(call, call.sp() + 0x4a4) = r[2].uw[0];
                                    word(call, call.sp() + 0x4a8) = r[4].uw[0];
                                    word(call, call.sp() + 0x4ac) = r[3].uw[0];
                                    r[1].ud[0] = 0x1eb0000;
                                    r[8].ud[0] = static_cast<uint8_t>(rogoAlphaA(call.ram).alpha);
                                    r[4].ud[0] = 0;
                                    r[5].ud[0] = sx(w.dunStartLogoTexture);
                                    r[6].ud[0] = sx(call.sp() + 0x4a0);
                                    r[7].ud[0] = sx(call.sp() + 0x4b0);
                                    if (call.callGuest(8, 0x15c310, 0x1dafd40))
                                        return;
                                L1dafd40:
                                    goto L1dafdb4;
                                }
                                r[2].ud[0] = sx(world().dunStatus);
                                r[1].ud[0] = 0x10000;
                                r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                                r[2].ud[0] = sx(word(call, r[1].uw[0] - 0x74f0));
                                if (sd(r[2].ud[0]) >= 0)
                                {
                                    word(call, call.sp() + 0x4d0) = 0;
                                    r[2].ud[0] = 0x78;
                                    word(call, call.sp() + 0x4d4) = r[2].uw[0];
                                    r[4].ud[0] = 0xf0;
                                    word(call, call.sp() + 0x4d8) = r[4].uw[0];
                                    r[3].ud[0] = 0x30;
                                    word(call, call.sp() + 0x4dc) = r[3].uw[0];
                                    r[2].ud[0] = 0xd4;
                                    word(call, call.sp() + 0x4c0) = r[2].uw[0];
                                    r[2].ud[0] = 0xe6;
                                    word(call, call.sp() + 0x4c4) = r[2].uw[0];
                                    word(call, call.sp() + 0x4c8) = r[4].uw[0];
                                    word(call, call.sp() + 0x4cc) = r[3].uw[0];
                                    r[1].ud[0] = 0x1eb0000;
                                    r[8].ud[0] = static_cast<uint8_t>(rogoAlphaA(call.ram).alpha);
                                    r[4].ud[0] = 0;
                                    r[5].ud[0] = sx(w.dunStartLogoTexture);
                                    r[6].ud[0] = sx(call.sp() + 0x4c0);
                                    r[7].ud[0] = sx(call.sp() + 0x4d0);
                                    if (call.callGuest(8, 0x15c310, 0x1dafdb4))
                                        return;
                                }
                            }
                        L1dafdb4:
                            r[2].ud[0] = sx(world().dunStatus);
                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, floor, call.ram, r[2].uw[0])));
                            r[17].ud[0] = sx(r[2].uw[0] + 0x1);
                            r[3].ud[0] = sx(world().dunNumber);
                            r[2].ud[0] = 5;
                            if (r[3].ud[0] == r[2].ud[0])
                            {
                                r[4].ud[0] = sx(r[17].uw[0] - 0x1);
                                if (call.callGuest(8, 0x1b77c0, 0x1dafddc))
                                    return;
                            L1dafddc:
                                r[17] = r[2];
                            }
                            r[1].ud[0] = sd(r[17].ud[0]) < 10 ? 1 : 0;
                            if (r[1].ud[0] != 0)
                            {
                                r[2].ud[0] = 0xa;
                                bozo::div(call.ctx->hi, call.ctx->lo, r[17].uw[0], r[2].uw[0]);
                                r[3].ud[0] = call.ctx->hi;
                                r[2].ud[0] = sx(r[3].uw[0] << 3);
                                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                r[2].ud[0] = sx(r[2].uw[0] << 1);
                                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                r[4].ud[0] = sx(r[2].uw[0] << 1);
                                word(call, call.sp() + 0x4f0) = r[4].uw[0];
                                r[4].ud[0] = 0x32;
                                word(call, call.sp() + 0x4f4) = r[4].uw[0];
                                r[3].ud[0] = 0x26;
                                word(call, call.sp() + 0x4f8) = r[3].uw[0];
                                word(call, call.sp() + 0x4fc) = r[4].uw[0];
                                r[2].ud[0] = sx(r[16].uw[0] + 0x15a);
                                word(call, call.sp() + 0x4e0) = r[2].uw[0];
                                r[2].ud[0] = 0xaa;
                                word(call, call.sp() + 0x4e4) = r[2].uw[0];
                                word(call, call.sp() + 0x4e8) = r[3].uw[0];
                                word(call, call.sp() + 0x4ec) = r[4].uw[0];
                                r[1].ud[0] = 0x1eb0000;
                                r[8].ud[0] = static_cast<uint8_t>(rogoAlphaA(call.ram).alpha);
                                r[4].ud[0] = 0;
                                r[5].ud[0] = sx(w.dunStartLogoTexture);
                                r[6].ud[0] = sx(call.sp() + 0x4e0);
                                r[7].ud[0] = sx(call.sp() + 0x4f0);
                                if (call.callGuest(8, 0x15c310, 0x1dafe64))
                                    return;
                            }
                        L1dafe64:
                            r[2].ud[0] = sd(r[17].ud[0]) < 10 ? 1 : 0;
                            if (r[2].ud[0] == 0)
                            {
                                r[1].ud[0] = sd(r[17].ud[0]) < 100 ? 1 : 0;
                                if (r[1].ud[0] != 0)
                                {
                                    r[2].ud[0] = 0xa;
                                    bozo::div(call.ctx->hi, call.ctx->lo, r[17].uw[0], r[2].uw[0]);
                                    if (r[2].ud[0] == 0)
                                    {
                                        call.ctx->pc = 0x1dafe8c; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                                    }
                                    r[3].ud[0] = call.ctx->lo;
                                    r[2].ud[0] = sx(r[3].uw[0] << 3);
                                    r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                    r[2].ud[0] = sx(r[2].uw[0] << 1);
                                    r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                    r[4].ud[0] = sx(r[2].uw[0] << 1);
                                    word(call, call.sp() + 0x510) = r[4].uw[0];
                                    r[4].ud[0] = 0x32;
                                    word(call, call.sp() + 0x514) = r[4].uw[0];
                                    r[3].ud[0] = 0x26;
                                    word(call, call.sp() + 0x518) = r[3].uw[0];
                                    word(call, call.sp() + 0x51c) = r[4].uw[0];
                                    r[2].ud[0] = sx(r[16].uw[0] + 0x136);
                                    word(call, call.sp() + 0x500) = r[2].uw[0];
                                    r[2].ud[0] = 0xaa;
                                    word(call, call.sp() + 0x504) = r[2].uw[0];
                                    word(call, call.sp() + 0x508) = r[3].uw[0];
                                    word(call, call.sp() + 0x50c) = r[4].uw[0];
                                    r[1].ud[0] = 0x1eb0000;
                                    r[8].ud[0] = static_cast<uint8_t>(rogoAlphaA(call.ram).alpha);
                                    r[4].ud[0] = 0;
                                    r[5].ud[0] = sx(w.dunStartLogoTexture);
                                    r[6].ud[0] = sx(call.sp() + 0x500);
                                    r[7].ud[0] = sx(call.sp() + 0x510);
                                    if (call.callGuest(8, 0x15c310, 0x1dafef8))
                                        return;
                                L1dafef8:
                                    r[2].ud[0] = 0xa;
                                    bozo::div(call.ctx->hi, call.ctx->lo, r[17].uw[0], r[2].uw[0]);
                                    r[3].ud[0] = call.ctx->hi;
                                    r[2].ud[0] = sx(r[3].uw[0] << 3);
                                    r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                    r[2].ud[0] = sx(r[2].uw[0] << 1);
                                    r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                    r[4].ud[0] = sx(r[2].uw[0] << 1);
                                    word(call, call.sp() + 0x530) = r[4].uw[0];
                                    r[4].ud[0] = 0x32;
                                    word(call, call.sp() + 0x534) = r[4].uw[0];
                                    r[3].ud[0] = 0x26;
                                    word(call, call.sp() + 0x538) = r[3].uw[0];
                                    word(call, call.sp() + 0x53c) = r[4].uw[0];
                                    r[2].ud[0] = sx(r[16].uw[0] + 0x15a);
                                    word(call, call.sp() + 0x520) = r[2].uw[0];
                                    r[2].ud[0] = 0xaa;
                                    word(call, call.sp() + 0x524) = r[2].uw[0];
                                    word(call, call.sp() + 0x528) = r[3].uw[0];
                                    word(call, call.sp() + 0x52c) = r[4].uw[0];
                                    r[1].ud[0] = 0x1eb0000;
                                    r[8].ud[0] = static_cast<uint8_t>(rogoAlphaA(call.ram).alpha);
                                    r[4].ud[0] = 0;
                                    r[5].ud[0] = sx(w.dunStartLogoTexture);
                                    r[6].ud[0] = sx(call.sp() + 0x520);
                                    r[7].ud[0] = sx(call.sp() + 0x530);
                                    if (call.callGuest(8, 0x15c310, 0x1daff70))
                                        return;
                                }
                            }
                        L1daff70:
                            r[2].ud[0] = sd(r[17].ud[0]) < 100 ? 1 : 0;
                            if (r[2].ud[0] == 0)
                            {
                                r[2].ud[0] = 0x64;
                                bozo::div(call.ctx->hi, call.ctx->lo, r[17].uw[0], r[2].uw[0]);
                                if (r[2].ud[0] == 0)
                                {
                                    call.ctx->pc = 0x1daff8c; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                                }
                                r[3].ud[0] = call.ctx->lo;
                                r[2].ud[0] = sx(r[3].uw[0] << 3);
                                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                r[2].ud[0] = sx(r[2].uw[0] << 1);
                                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                r[4].ud[0] = sx(r[2].uw[0] << 1);
                                r[2].ud[0] = sx(r[3].uw[0] << 2);
                                r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                r[2].ud[0] = sx(r[3].uw[0] << 2);
                                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                                r[2].ud[0] = sx(r[2].uw[0] << 2);
                                r[17].ud[0] = sx(r[17].uw[0] - r[2].uw[0]);
                                word(call, call.sp() + 0x550) = r[4].uw[0];
                                r[4].ud[0] = 0x32;
                                word(call, call.sp() + 0x554) = r[4].uw[0];
                                r[3].ud[0] = 0x26;
                                word(call, call.sp() + 0x558) = r[3].uw[0];
                                word(call, call.sp() + 0x55c) = r[4].uw[0];
                                r[2].ud[0] = sx(r[16].uw[0] + 0x112);
                                word(call, call.sp() + 0x540) = r[2].uw[0];
                                r[2].ud[0] = 0xaa;
                                word(call, call.sp() + 0x544) = r[2].uw[0];
                                word(call, call.sp() + 0x548) = r[3].uw[0];
                                word(call, call.sp() + 0x54c) = r[4].uw[0];
                                r[1].ud[0] = 0x1eb0000;
                                r[8].ud[0] = static_cast<uint8_t>(rogoAlphaA(call.ram).alpha);
                                r[4].ud[0] = 0;
                                r[5].ud[0] = sx(w.dunStartLogoTexture);
                                r[6].ud[0] = sx(call.sp() + 0x540);
                                r[7].ud[0] = sx(call.sp() + 0x550);
                                if (call.callGuest(8, 0x15c310, 0x1db0010))
                                    return;
                            L1db0010:
                                r[2].ud[0] = 0xa;
                                bozo::div(call.ctx->hi, call.ctx->lo, r[17].uw[0], r[2].uw[0]);
                                if (r[2].ud[0] == 0)
                                {
                                    call.ctx->pc = 0x1db0020; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                                }
                                r[3].ud[0] = call.ctx->lo;
                                r[2].ud[0] = sx(r[3].uw[0] << 3);
                                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                r[2].ud[0] = sx(r[2].uw[0] << 1);
                                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                r[4].ud[0] = sx(r[2].uw[0] << 1);
                                word(call, call.sp() + 0x570) = r[4].uw[0];
                                r[4].ud[0] = 0x32;
                                word(call, call.sp() + 0x574) = r[4].uw[0];
                                r[3].ud[0] = 0x26;
                                word(call, call.sp() + 0x578) = r[3].uw[0];
                                word(call, call.sp() + 0x57c) = r[4].uw[0];
                                r[2].ud[0] = sx(r[16].uw[0] + 0x136);
                                word(call, call.sp() + 0x560) = r[2].uw[0];
                                r[2].ud[0] = 0xaa;
                                word(call, call.sp() + 0x564) = r[2].uw[0];
                                word(call, call.sp() + 0x568) = r[3].uw[0];
                                word(call, call.sp() + 0x56c) = r[4].uw[0];
                                r[1].ud[0] = 0x1eb0000;
                                r[8].ud[0] = static_cast<uint8_t>(rogoAlphaA(call.ram).alpha);
                                r[4].ud[0] = 0;
                                r[5].ud[0] = sx(w.dunStartLogoTexture);
                                r[6].ud[0] = sx(call.sp() + 0x560);
                                r[7].ud[0] = sx(call.sp() + 0x570);
                                if (call.callGuest(8, 0x15c310, 0x1db008c))
                                    return;
                            L1db008c:
                                r[2].ud[0] = 0xa;
                                bozo::div(call.ctx->hi, call.ctx->lo, r[17].uw[0], r[2].uw[0]);
                                r[3].ud[0] = call.ctx->hi;
                                r[2].ud[0] = sx(r[3].uw[0] << 3);
                                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                r[2].ud[0] = sx(r[2].uw[0] << 1);
                                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                r[4].ud[0] = sx(r[2].uw[0] << 1);
                                word(call, call.sp() + 0x590) = r[4].uw[0];
                                r[4].ud[0] = 0x32;
                                word(call, call.sp() + 0x594) = r[4].uw[0];
                                r[3].ud[0] = 0x26;
                                word(call, call.sp() + 0x598) = r[3].uw[0];
                                word(call, call.sp() + 0x59c) = r[4].uw[0];
                                r[2].ud[0] = sx(r[16].uw[0] + 0x15a);
                                word(call, call.sp() + 0x580) = r[2].uw[0];
                                r[2].ud[0] = 0xaa;
                                word(call, call.sp() + 0x584) = r[2].uw[0];
                                word(call, call.sp() + 0x588) = r[3].uw[0];
                                word(call, call.sp() + 0x58c) = r[4].uw[0];
                                r[1].ud[0] = 0x1eb0000;
                                r[8].ud[0] = static_cast<uint8_t>(rogoAlphaA(call.ram).alpha);
                                r[4].ud[0] = 0;
                                r[5].ud[0] = sx(w.dunStartLogoTexture);
                                r[6].ud[0] = sx(call.sp() + 0x580);
                                r[7].ud[0] = sx(call.sp() + 0x590);
                                if (call.callGuest(8, 0x15c310, 0x1db0104))
                                    return;
                            }
                        }
                    }
                L1db0104:
                    r[2].ud[0] = 0x1c70000;
                    r[4].ud[0] = 0x1c75870;
                    r[5].ud[0] = 0;
                    r[6].ud[0] = 2;
                    if (call.callGuest(8, 0x133070, 0x1db011c))
                        return;
                L1db011c:
                    r[2].ud[0] = sx(w.dunFloorTitleStep);
                    r[16].ud[0] = sx(r[2].uw[0] + 0x60);
                    r[1].ud[0] = 0x1dc0000;
                    f[12] = btActStatus(call.ram).gauge;
                    if (call.callGuest(8, 0x1110b0, 0x1db0134))
                        return;
                L1db0134:
                    r[2].ud[0] = sd(r[2].ud[0]) < 100 ? 1 : 0;
                    if (r[2].ud[0] == 0)
                    {
                        r[1].ud[0] = 0x1dc0000;
                        r[2].ud[0] = sx(btActStatus(call.ram).gaugeFullBlink);
                        if (r[2].ud[0] == 0)
                        {
                            word(call, call.sp() + 0x5b0) = 0;
                            word(call, call.sp() + 0x5b4) = 0;
                            r[4].ud[0] = 0x80;
                            word(call, call.sp() + 0x5b8) = r[4].uw[0];
                            r[3].ud[0] = 0x1c;
                            word(call, call.sp() + 0x5bc) = r[3].uw[0];
                            r[2].ud[0] = 0x28;
                            word(call, call.sp() + 0x5a0) = r[2].uw[0];
                            r[2].ud[0] = 0x18c;
                            word(call, call.sp() + 0x5a4) = r[2].uw[0];
                            word(call, call.sp() + 0x5a8) = r[4].uw[0];
                            word(call, call.sp() + 0x5ac) = r[3].uw[0];
                            r[8].ud[0] = r[16].ud[0] & 0xff;
                            r[4].ud[0] = 0;
                            r[5].ud[0] = sx(w.dunWepReadyTexture);
                            r[6].ud[0] = sx(call.sp() + 0x5a0);
                            r[7].ud[0] = sx(call.sp() + 0x5b0);
                            if (call.callGuest(8, 0x15c310, 0x1db019c))
                                return;
                        L1db019c:
                            goto L1db01f0;
                        }
                        word(call, call.sp() + 0x5d0) = 0;
                        r[4].ud[0] = 0x1c;
                        word(call, call.sp() + 0x5d4) = r[4].uw[0];
                        r[3].ud[0] = 0x80;
                        word(call, call.sp() + 0x5d8) = r[3].uw[0];
                        word(call, call.sp() + 0x5dc) = r[4].uw[0];
                        r[2].ud[0] = 0x28;
                        word(call, call.sp() + 0x5c0) = r[2].uw[0];
                        r[2].ud[0] = 0x18c;
                        word(call, call.sp() + 0x5c4) = r[2].uw[0];
                        word(call, call.sp() + 0x5c8) = r[3].uw[0];
                        word(call, call.sp() + 0x5cc) = r[4].uw[0];
                        r[8].ud[0] = r[16].ud[0] & 0xff;
                        r[4].ud[0] = 0;
                        r[5].ud[0] = sx(w.dunWepReadyTexture);
                        r[6].ud[0] = sx(call.sp() + 0x5c0);
                        r[7].ud[0] = sx(call.sp() + 0x5d0);
                        if (call.callGuest(8, 0x15c310, 0x1db01f0))
                            return;
                    }
                L1db01f0:
                    r[1].ud[0] = 0x1dc0000;
                    f[20] = btActStatus(call.ram).gauge;
                    f[12] = f[20];
                    if (call.callGuest(8, 0x1110b0, 0x1db0204))
                        return;
                L1db0204:
                    r[1].ud[0] = sd(r[2].ud[0]) < 100 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        f[12] = f[20];
                        if (call.callGuest(8, 0x1110b0, 0x1db021c))
                            return;
                    L1db021c:
                        r[17] = r[2];
                        word(call, call.sp() + 0x5f0) = 0;
                        r[2].ud[0] = 0x54;
                        word(call, call.sp() + 0x5f4) = r[2].uw[0];
                        r[4].ud[0] = 0x80;
                        word(call, call.sp() + 0x5f8) = r[4].uw[0];
                        r[3].ud[0] = 0x1c;
                        word(call, call.sp() + 0x5fc) = r[3].uw[0];
                        r[2].ud[0] = 0x28;
                        word(call, call.sp() + 0x5e0) = r[2].uw[0];
                        r[2].ud[0] = 0x18c;
                        word(call, call.sp() + 0x5e4) = r[2].uw[0];
                        word(call, call.sp() + 0x5e8) = r[4].uw[0];
                        word(call, call.sp() + 0x5ec) = r[3].uw[0];
                        r[8].ud[0] = r[16].ud[0] & 0xff;
                        r[4].ud[0] = 0;
                        r[5].ud[0] = sx(w.dunWepReadyTexture);
                        r[6].ud[0] = sx(call.sp() + 0x5e0);
                        r[7].ud[0] = sx(call.sp() + 0x5f0);
                        if (call.callGuest(8, 0x15c310, 0x1db0270))
                            return;
                    L1db0270:
                        r[2].ud[0] = 0x1a;
                        word(call, call.sp() + 0x610) = r[2].uw[0];
                        r[2].ud[0] = 0x38;
                        word(call, call.sp() + 0x614) = r[2].uw[0];
                        word(call, call.sp() + 0x618) = r[17].uw[0];
                        r[3].ud[0] = 0x1c;
                        word(call, call.sp() + 0x61c) = r[3].uw[0];
                        r[2].ud[0] = 0x42;
                        word(call, call.sp() + 0x600) = r[2].uw[0];
                        r[2].ud[0] = 0x18c;
                        word(call, call.sp() + 0x604) = r[2].uw[0];
                        word(call, call.sp() + 0x608) = r[17].uw[0];
                        word(call, call.sp() + 0x60c) = r[3].uw[0];
                        r[8].ud[0] = r[16].ud[0] & 0xff;
                        r[4].ud[0] = 0;
                        r[5].ud[0] = sx(w.dunWepReadyTexture);
                        r[6].ud[0] = sx(call.sp() + 0x600);
                        r[7].ud[0] = sx(call.sp() + 0x610);
                        if (call.callGuest(8, 0x15c310, 0x1db02c0))
                            return;
                    }
                L1db02c0:
                    r[2].ud[0] = sx(w.dunMiniMapStatus);
                    if (r[2].ud[0] != 0)
                    {
                        r[2].ud[0] = sx(world().nowDngMap);
                        r[1].ud[0] = 0x10000;
                        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                        r[3].ud[0] = sx(word(call, r[1].uw[0] - 0x4214));
                        r[2].ud[0] = 1;
                        if (r[3].ud[0] == r[2].ud[0])
                        {
                            r[2].ud[0] = 0x1c70000;
                            r[4].ud[0] = 0x1c75870;
                            r[5].ud[0] = 0;
                            r[6].ud[0] = 0x1f;
                            if (call.callGuest(8, 0x133070, 0x1db0300))
                                return;
                        L1db0300:
                            r[2].ud[0] = sx(world().dunMainChara);
                            r[4].ud[0] = sx(call.sp() + 0x200);
                            r[5].ud[0] = sx(r[2].uw[0] + 0x220);
                            if (call.callGuest(8, 0x121830, 0x1db0314))
                                return;
                        L1db0314:
                            r[4].ud[0] = sx(world().dunMainChara);
                            r[5].ud[0] = sx(call.sp() + 0x210);
                            if (call.callGuest(8, 0x128e30, 0x1db0324))
                                return;
                        L1db0324:
                            r[4].ud[0] = sx(world().nowDngMap);
                            r[5].ud[0] = sx(call.sp() + 0x200);
                            f[12] = word(call, call.sp() + 0x214);
                            if (call.callGuest(8, 0x1c3180, 0x1db0338))
                                return;
                        L1db0338:
                            r[4].ud[0] = sx(world().nowMonstorUnit);
                            r[5].ud[0] = sx(call.sp() + 0x200);
                            if (call.callGuest(8, 0x1d7aa0, 0x1db0348))
                                return;
                        L1db0348:
                            r[4].ud[0] = sx(world().dunRandomItem);
                            if (call.callGuest(8, 0x1d6da0, 0x1db0354))
                                return;
                        }
                    }
                L1db0354:
                    r[2].ud[0] = sx(world().dunStatus);
                    r[6].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, floor, call.ram, r[2].uw[0])));
                    r[4].ud[0] = sx(w.dunFloorTitleStep);
                    r[5].ud[0] = sx(world().dunItemSlot);
                    if (call.callGuest(8, 0x1b04f0, 0x1db036c))
                        return;
                L1db036c:
                    r[4].ud[0] = sx(w.dunFloorTitleStep);
                    if (call.callGuest(8, 0x1b1d80, 0x1db0378))
                        return;
                L1db0378:
                    r[16] = {};
                    goto L1db03a8;
                L1db0384:
                    r[2].ud[0] = sx(r[16].uw[0] << 1);
                    r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
                    r[3].ud[0] = sx(r[2].uw[0] << 5);
                    r[2].ud[0] = 0x1ec0000;
                    r[2].ud[0] = 0x1ec7940;
                    r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    if (call.callGuest(8, 0x1b6560, 0x1db03a4))
                        return;
                L1db03a4:
                    r[16].ud[0] = sx(r[16].uw[0] + 0x1);
                L1db03a8:
                    r[2].ud[0] = sd(r[16].ud[0]) < 32 ? 1 : 0;
                    if (r[2].ud[0] != 0)
                    {
                        if (call.checkpoint(32, 0x1db0384))
                            return;
                        goto L1db0384;
                    }
                    r[2].ud[0] = sx(w.dunPlayStarted);
                    if (r[2].ud[0] != 0)
                    {
                        r[2].ud[0] = 0x1c70000;
                        r[4].ud[0] = 0x1c75870;
                        r[5].ud[0] = 0;
                        r[6].ud[0] = 7;
                        if (call.callGuest(8, 0x133070, 0x1db03d8))
                            return;
                    L1db03d8:
                        r[2].ud[0] = 0x100;
                        word(call, call.sp() + 0x620) = r[2].uw[0];
                        r[2].ud[0] = 0xcc;
                        word(call, call.sp() + 0x624) = r[2].uw[0];
                        r[2].ud[0] = 0x80;
                        word(call, call.sp() + 0x628) = r[2].uw[0];
                        r[2].ud[0] = 0x28;
                        word(call, call.sp() + 0x62c) = r[2].uw[0];
                        r[2].ud[0] = 0x1c70000;
                        r[4].ud[0] = 0x1c75870;
                        r[2].ud[0] = 0x1dc0000;
                        r[5].ud[0] = 0x1dc2ea0;
                        r[6].ud[0] = sx(0xffffffff);
                        if (call.callGuest(8, 0x1312d0, 0x1db0414))
                            return;
                    L1db0414:
                        r[4].ud[0] = 0;
                        r[5] = r[2];
                        r[6].ud[0] = sx(call.sp() + 0x620);
                        r[7] = {};
                        r[8] = {};
                        if (call.callGuest(8, 0x15bd00, 0x1db0430))
                            return;
                    }
                L1db0430:
                    r[4].ud[0] = 1;
                    if (call.callGuest(8, 0x15bc10, 0x1db043c))
                        return;
                }
            }
        L1db043c:
            r[2].ud[0] = sx(w.dunMoveReset);
            if (r[2].ud[0] == 0)
            {
                if (call.callGuest(8, 0x20ee70, 0x1db0450))
                    return;
            }
        L1db0450:
            r[4] = {};
            if (call.callGuest(8, 0x20eb60, 0x1db045c))
                return;
        L1db045c:
            r[1].ud[0] = 0x1d40000;
            r[2].ud[0] = sx(edEventInfo(call.ram).screenFilter);
            if (r[2].ud[0] != 0)
            {
                r[4].ud[0] = sx(call.sp() + 0x220);
                r[2].ud[0] = 0x1d40000;
                r[5].ud[0] = 0x1d3d4e0;
                if (call.callGuest(8, 0x121830, 0x1db0480))
                    return;
            L1db0480:
                word(call, call.sp() + 0x630) = 0;
                word(call, call.sp() + 0x634) = 0;
                r[2].ud[0] = 0x2800;
                word(call, call.sp() + 0x638) = r[2].uw[0];
                r[2].ud[0] = 0xe00;
                word(call, call.sp() + 0x63c) = r[2].uw[0];
                f[12] = word(call, call.sp() + 0x220);
                if (call.callGuest(8, 0x1110b0, 0x1db04a4))
                    return;
            L1db04a4:
                r[18].ud[0] = r[2].ud[0] & 0xff;
                f[12] = word(call, call.sp() + 0x224);
                if (call.callGuest(8, 0x1110b0, 0x1db04b4))
                    return;
            L1db04b4:
                r[17].ud[0] = r[2].ud[0] & 0xff;
                f[12] = word(call, call.sp() + 0x228);
                if (call.callGuest(8, 0x1110b0, 0x1db04c4))
                    return;
            L1db04c4:
                r[16].ud[0] = r[2].ud[0] & 0xff;
                f[12] = word(call, call.sp() + 0x22c);
                if (call.callGuest(8, 0x1110b0, 0x1db04d4))
                    return;
            L1db04d4:
                r[8].ud[0] = r[2].ud[0] & 0xff;
                r[4].ud[0] = sx(call.sp() + 0x630);
                r[5] = r[18];
                r[6] = r[17];
                r[7] = r[16];
                if (call.callGuest(8, 0x12fa70, 0x1db04f0))
                    return;
            }
        L1db04f0:
            r[2].ud[0] = sx(world().dunEventMode);
            if (r[2].ud[0] != 0)
            {
                if (call.callGuest(8, 0x1989d0, 0x1db0504))
                    return;
            L1db0504:
                if (call.callGuest(8, 0x168b80, 0x1db050c))
                    return;
            L1db050c:
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                r[5].ud[0] = 0;
                r[6].ud[0] = 0x1a;
                if (call.callGuest(8, 0x133070, 0x1db0524))
                    return;
            L1db0524:
                r[2].ud[0] = 0x1ec0000;
                r[4].ud[0] = 0x1ebab60;
                if (call.callGuest(8, 0x153310, 0x1db0534))
                    return;
            L1db0534:
                r[2].ud[0] = 0x1ec0000;
                r[4].ud[0] = 0x1ebc320;
                if (call.callGuest(8, 0x153310, 0x1db0544))
                    return;
            }
        L1db0544:
            r[16] = {};
            goto L1db0594;
        L1db0550:
            r[3].ud[0] = sx(r[16].uw[0] << 2);
            r[2].ud[0] = 0x1d40000;
            r[2].ud[0] = 0x1d3d42c;
            r[17].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(word(call, r[17].uw[0]));
            if (r[2].ud[0] != 0)
            {
                r[6].ud[0] = sx(r[16].uw[0] + 0x28);
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                r[5].ud[0] = 0;
                if (call.callGuest(8, 0x133070, 0x1db0584))
                    return;
            L1db0584:
                r[4].ud[0] = sx(word(call, r[17].uw[0]));
                if (call.callGuest(8, 0x12ed80, 0x1db0590))
                    return;
            }
        L1db0590:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1db0594:
            if (sd(r[16].ud[0]) <= 0)
            {
                if (call.checkpoint(32, 0x1db0550))
                    return;
                goto L1db0550;
            }
            r[4] = {};
            if (call.callGuest(8, 0x15bc10, 0x1db05a8))
                return;
        L1db05a8:
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[5].ud[0] = 0;
            r[6].ud[0] = 0x1a;
            if (call.callGuest(8, 0x133070, 0x1db05c0))
                return;
        L1db05c0:
            if (call.callGuest(8, 0x160120, 0x1db05c8))
                return;
        L1db05c8:
            if (call.callGuest(8, 0x1601e0, 0x1db05d0))
                return;
        L1db05d0:
            r[1].ud[0] = 0x1ea0000;
            r[2].ud[0] = sx(dngMessMan(call.ram).holdFrames);
            if (sd(r[2].ud[0]) > 0)
            {
                r[2] = {};
            }
            else
            {
                r[1].ud[0] = 0x1ea0000;
                r[2].ud[0] = sx(dngMessMan(call.ram).pending);
            }
            if (r[2].ud[0] != 0)
            {
                r[1].ud[0] = 0x1ea0000;
                r[2].ud[0] = sx(dngMessMan(call.ram).altWindow);
                if (r[2].ud[0] != 0)
                    goto L1db06ec;
                r[1].ud[0] = 0x1ea0000;
                r[16].ud[0] = sx(dngMessMan(call.ram).messageId);
                r[1].ud[0] = 0x1ea0000;
                r[2].ud[0] = sx(dngMessMan(call.ram).itemName1);
                r[1].ud[0] = 0x1eb0000;
                dngMes1(call.ram).textVar0 = r[2].uw[0];
                r[1].ud[0] = 0x1ea0000;
                r[2].ud[0] = sx(dngMessMan(call.ram).itemName2);
                r[1].ud[0] = 0x1eb0000;
                dngMes1(call.ram).textVar1 = r[2].uw[0];
                r[1].ud[0] = 0x1ea0000;
                r[2].ud[0] = sx(dngMessMan(call.ram).itemValue1);
                r[1].ud[0] = 0x1eb0000;
                dngMes1(call.ram).number0 = r[2].uw[0];
                r[1].ud[0] = 0x1ea0000;
                r[2].ud[0] = sx(dngMessMan(call.ram).itemValue2);
                r[1].ud[0] = 0x1eb0000;
                dngMes1(call.ram).number1 = r[2].uw[0];
                r[3].ud[0] = 1;
                r[1].ud[0] = 0x1eb0000;
                dngMes1(call.ram).numberSigned = r[3].uw[0];
                r[1].ud[0] = 0x1eb0000;
                dngMes1(call.ram).numberZero = 0;
                r[2].ud[0] = sx(w.dunLockTarget);
                if (r[16].ud[0] != r[2].ud[0])
                {
                    w.dunLockTarget = r[16].uw[0];
                    w.mesWinRemake = r[3].uw[0];
                }
                r[2].ud[0] = sx(w.mesWinRemake);
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = 0x1eb0000;
                    r[4].ud[0] = 0x1eb6420;
                    r[5] = r[16];
                    if (call.callGuest(8, 0x150550, 0x1db06a0))
                        return;
                L1db06a0:
                    w.mesWinRemake = r[2].uw[0];
                }
                r[2].ud[0] = sx(0xffffffff);
                if (r[16].ud[0] != r[2].ud[0])
                {
                    r[2].ud[0] = 0x136;
                    r[1].ud[0] = 0x1eb0000;
                    dngMes1(call.ram).x = r[2].uw[0];
                    r[2].ud[0] = 0x154;
                    r[1].ud[0] = 0x1eb0000;
                    dngMes1(call.ram).y = r[2].uw[0];
                    r[2].ud[0] = 9;
                    r[1].ud[0] = 0x1eb0000;
                    dngMes1(call.ram).anchorMode = r[2].uw[0];
                    r[2].ud[0] = 0x1eb0000;
                    r[4].ud[0] = 0x1eb6420;
                    if (call.callGuest(8, 0x153310, 0x1db06e4))
                        return;
                L1db06e4:
                    goto L1db077c;
                L1db06ec:
                    r[1].ud[0] = 0x1ea0000;
                    r[16].ud[0] = sx(dngMessMan(call.ram).messageId);
                    r[3].ud[0] = 1;
                    r[1].ud[0] = 0x1ec0000;
                    dngMesStb(call.ram).numberSigned = r[3].uw[0];
                    r[1].ud[0] = 0x1ec0000;
                    dngMesStb(call.ram).numberZero = 0;
                    r[2].ud[0] = sx(w.dunLockTarget);
                    if (r[16].ud[0] != r[2].ud[0])
                    {
                        w.dunLockTarget = r[16].uw[0];
                        w.mesWinRemake = r[3].uw[0];
                    }
                    r[2].ud[0] = sx(w.mesWinRemake);
                    if (r[2].ud[0] != 0)
                    {
                        r[2].ud[0] = 0x1ec0000;
                        r[4].ud[0] = 0x1eb93a0;
                        r[5] = r[16];
                        if (call.callGuest(8, 0x150550, 0x1db073c))
                            return;
                    L1db073c:
                        w.mesWinRemake = r[2].uw[0];
                    }
                    r[2].ud[0] = sx(0xffffffff);
                    if (r[16].ud[0] != r[2].ud[0])
                    {
                        r[2].ud[0] = 8;
                        r[1].ud[0] = 0x1ec0000;
                        dngMesStb(call.ram).anchorMode = r[2].uw[0];
                        r[2].ud[0] = 0x1ec0000;
                        r[4].ud[0] = 0x1eb93a0;
                        r[5].ud[0] = sx(call.sp() + 0x230);
                        if (call.callGuest(8, 0x14d030, 0x1db076c))
                            return;
                    L1db076c:
                        r[2].ud[0] = 0x1ec0000;
                        r[4].ud[0] = 0x1eb93a0;
                        if (call.callGuest(8, 0x153310, 0x1db077c))
                            return;
                    }
                }
            }
        L1db077c:
            r[2].ud[0] = sx(world().dunEventMode);
            if (r[2].ud[0] != 0)
            {
                r[1].ud[0] = 0x1d50000;
                r[2].ud[0] = sx(world().debugStatus.setting10);
                if (r[2].ud[0] == 0)
                    goto L1db07e0;
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                r[5].ud[0] = 0;
                r[6].ud[0] = 0xc;
                if (call.callGuest(8, 0x133070, 0x1db07b0))
                    return;
            L1db07b0:
                if (call.callGuest(8, 0x170270, 0x1db07b8))
                    return;
            L1db07b8:
            }
            else
            {
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                r[5].ud[0] = 0;
                r[6].ud[0] = 0xc;
                if (call.callGuest(8, 0x133070, 0x1db07d8))
                    return;
            L1db07d8:
                if (call.callGuest(8, 0x1b3780, 0x1db07e0))
                    return;
            }
        L1db07e0:
            r[2].ud[0] = 0x1dc0000;
            r[4].ud[0] = 0x1dc4bd0;
            r[5].ud[0] = 0;
            if (call.callGuest(8, 0x13e7f0, 0x1db07f4))
                return;
        L1db07f4:
            r[2].ud[0] = 0x1dc0000;
            r[4].ud[0] = 0x1dc4bd0;
            r[5].ud[0] = 0;
            if (call.callGuest(8, 0x13e680, 0x1db0808))
                return;
        L1db0808:
            if (call.callGuest(8, 0x189860, 0x1db0810))
                return;
        L1db0810:
            r[3].ud[0] = sx(w.dunMenuOpen);
            if (r[3].ud[0] != 0)
            {
                r[4] = {};
                r[5] = {};
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                r[5].ud[0] = 0;
                r[6].ud[0] = 0x17;
                if (call.callGuest(8, 0x133070, 0x1db0844))
                    return;
            L1db0844:
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                r[2].ud[0] = 0x1dc0000;
                r[5].ud[0] = 0x1dc2ea8;
                r[6].ud[0] = sx(0xffffffff);
                if (call.callGuest(8, 0x1312d0, 0x1db0860))
                    return;
            L1db0860:
                r[4].ud[0] = sx(r[2].uw[0] + 0x28);
                r[5] = {};
                r[6] = {};
                r[7] = {};
                if (call.callGuest(8, 0x12f970, 0x1db0878))
                    return;
            }
        }
    L1db0878:
        f[20] = word(call, call.sp());
        call.close(0x6a0, saves);
    }
    DC_OVERLAY_RESUMES(dun, 0x1dae2a0, 0x1dae2d0, 0x1dae2e0, 0x1dae2ec, 0x1dae300, 0x1dae310, 0x1dae31c, 0x1dae334,
                            0x1dae364, 0x1dae36c, 0x1dae374, 0x1dae380, 0x1dae3ac, 0x1dae3bc, 0x1dae480, 0x1dae4b4,
                            0x1dae4d4, 0x1dae4e4, 0x1dae5a8, 0x1dae5dc, 0x1dae600, 0x1dae608, 0x1dae610, 0x1dae62c,
                            0x1dae640, 0x1dae650, 0x1dae660, 0x1dae68c, 0x1dae69c, 0x1dae6a8, 0x1dae6d4, 0x1dae6e4,
                            0x1dae704, 0x1dae720, 0x1dae754, 0x1dae778, 0x1dae78c, 0x1dae79c, 0x1dae7a4, 0x1dae7cc,
                            0x1dae7f0, 0x1dae814, 0x1dae838, 0x1dae88c, 0x1dae8a0, 0x1dae8ec, 0x1dae928, 0x1dae934,
                            0x1dae974, 0x1dae8b8, 0x1dae990, 0x1dae9a0, 0x1dae9b8, 0x1dae9c0, 0x1dae9dc, 0x1daea10,
                            0x1daea1c, 0x1daea50, 0x1daea78, 0x1daea8c, 0x1daeaa0, 0x1daead0, 0x1daeae0, 0x1daeb10,
                            0x1daeaec, 0x1daeb48, 0x1daeb2c, 0x1daeb7c, 0x1daeb68, 0x1daeb98, 0x1daebac, 0x1daebc4,
                            0x1daebd4, 0x1daec00, 0x1daec18, 0x1daec48, 0x1daec58, 0x1daec7c, 0x1daec88, 0x1daeca0,
                            0x1daecb8, 0x1daecc8, 0x1daece0, 0x1daecf4, 0x1daed04, 0x1daed60, 0x1daed8c, 0x1daed98,
                            0x1daeda4, 0x1daedb4, 0x1daedd8, 0x1daede8, 0x1daedfc, 0x1daee0c, 0x1daee68, 0x1daee8c,
                            0x1daeea4, 0x1daeeb0, 0x1daeed4, 0x1daeee8, 0x1daeefc, 0x1daef10, 0x1daef24, 0x1daef34,
                            0x1daef58, 0x1daef68, 0x1daef74, 0x1daef8c, 0x1daefb0, 0x1daefd4, 0x1daf04c, 0x1daf0c4,
                            0x1daf0d0, 0x1daf100, 0x1daf124, 0x1daf13c, 0x1daf14c, 0x1daf180, 0x1daf1fc, 0x1daf288,
                            0x1daf2ac, 0x1daf2b8, 0x1daf2dc, 0x1daf2e8, 0x1daf2f8, 0x1daf31c, 0x1daf390, 0x1daf3bc,
                            0x1daf3e8, 0x1daf3c8, 0x1daf408, 0x1daf43c, 0x1daf454, 0x1daf468, 0x1daf414, 0x1daf488,
                            0x1daf4ac, 0x1daf4bc, 0x1daf4cc, 0x1daf4dc, 0x1daf4ec, 0x1daf4fc, 0x1daf508, 0x1daf514,
                            0x1daf550, 0x1daf58c, 0x1daf5c4, 0x1daf670, 0x1daf6c8, 0x1daf774, 0x1daf7d0, 0x1daf880,
                            0x1daf614, 0x1daf668, 0x1daf6bc, 0x1daf718, 0x1daf768, 0x1daf7c4, 0x1daf820, 0x1daf874,
                            0x1daf8d0, 0x1daf938, 0x1daf9ac, 0x1daf9e4, 0x1dafa40, 0x1dafab4, 0x1dafb24, 0x1dafb80,
                            0x1dafc30, 0x1dafc8c, 0x1dafa34, 0x1dafa90, 0x1dafb04, 0x1dafb74, 0x1dafbd0, 0x1dafc24,
                            0x1dafc80, 0x1dafcdc, 0x1dafd40, 0x1dafdb4, 0x1dafddc, 0x1dafe64, 0x1dafef8, 0x1daff70,
                            0x1db0010, 0x1db008c, 0x1db0104, 0x1db011c, 0x1db0134, 0x1db019c, 0x1db01f0, 0x1db0204,
                            0x1db021c, 0x1db0270, 0x1db02c0, 0x1db0300, 0x1db0314, 0x1db0324, 0x1db0338, 0x1db0348,
                            0x1db0354, 0x1db036c, 0x1db0378, 0x1db03a4, 0x1db0384, 0x1db03d8, 0x1db0414, 0x1db0430,
                            0x1db043c, 0x1db0450, 0x1db045c, 0x1db0480, 0x1db04a4, 0x1db04b4, 0x1db04c4, 0x1db04d4,
                            0x1db04f0, 0x1db0504, 0x1db050c, 0x1db0524, 0x1db0534, 0x1db0544, 0x1db0584, 0x1db0590,
                            0x1db0550, 0x1db05a8, 0x1db05c0, 0x1db05c8, 0x1db05d0, 0x1db06a0, 0x1db06e4, 0x1db073c,
                            0x1db076c, 0x1db077c, 0x1db07b0, 0x1db07b8, 0x1db07d8, 0x1db07e0, 0x1db07f4, 0x1db0808,
                            0x1db0810, 0x1db0844, 0x1db0860, 0x1db0878);

    // int LoadStartLogo(int n): the floor's start logo n (of 7): its file's name from the first table (0x1DC2900)
    // through NameExchg, read into the temporary texture buffer (LoadTempTexture into 0x1F066C0, 8), the buffer's
    // size in qwords taken from the allocator at 0x1F066C0, the texture by its name from the second table (0x1DC2920:
    // dunStartLogoTexture, MainDraw draws it) and the name kept at 0x1F06880. The size in qwords.
    DC_OVERLAY_ROUTINE(dun, 0x1dc1180, "LoadStartLogo__Fi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1dc11f0: goto L1dc11f0;
        case 0x1dc1218: goto L1dc1218;
        case 0x1dc123c: goto L1dc123c;
        case 0x1dc125c: goto L1dc125c;
        case 0x1dc1274: goto L1dc1274;
        default: break;
        }
        call.open(0x90, saves);
        r[2].ud[0] = 0x1dc0000;
        r[2].ud[0] = 0x1dc2900;
        r[6].ud[0] = sx(call.sp() + 0x30);
        lq(call.ram, r[2].uw[0], &r[5]);
        r[3].ud[0] = startLogoFiles(call.ram).files45;
        f[2] = startLogoFiles(call.ram).file6;
        sq(call.ram, r[6].uw[0], &r[5]);
        dword(call, r[6].uw[0] + 0x10) = r[3].ud[0];
        word(call, r[6].uw[0] + 0x18) = f[2];
        r[2].ud[0] = 0x1dc0000;
        r[2].ud[0] = 0x1dc2920;
        r[6].ud[0] = sx(call.sp() + 0x50);
        lq(call.ram, r[2].uw[0], &r[5]);
        r[3].ud[0] = startLogoTextures(call.ram).textures45;
        f[2] = startLogoTextures(call.ram).texture6;
        sq(call.ram, r[6].uw[0], &r[5]);
        dword(call, r[6].uw[0] + 0x10) = r[3].ud[0];
        word(call, r[6].uw[0] + 0x18) = f[2];
        r[16].ud[0] = sx(r[4].uw[0] << 2);
        r[2].ud[0] = sx(r[16].uw[0] + call.sp());
        r[4].ud[0] = sx(word(call, r[2].uw[0] + 0x30));
        r[5] = {};
        if (call.callGuest(8, 0x1b5740, 0x1dc11f0)) // NameExchg
            return;
    L1dc11f0:
        word(call, call.sp() + 0x70) = r[2].uw[0];
        word(call, call.sp() + 0x74) = 0;
        r[1].ud[0] = 0x1f00000;
        btStartLogoBuffer(call.ram).used = 0;
        r[1].ud[0] = 0x1f00000;
        r[6].ud[0] = sx(btStartLogoBuffer(call.ram).base);
        r[4].ud[0] = sx(call.sp() + 0x70);
        r[5].ud[0] = 8;
        if (call.callGuest(8, 0x1dabed0, 0x1dc1218)) // LoadTempTexture
            return;
    L1dc1218:
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 6));
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        r[2].ud[0] = sx(r[2].uw[0] << 6);
        r[17].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 4));
        r[2].ud[0] = 0x1f00000;
        r[4].ud[0] = 0x1f066c0;
        r[5] = r[17];
        if (call.callGuest(8, 0x1278a0, 0x1dc123c)) // CDataAlloc2::Alloc
            return;
    L1dc123c:
        r[2].ud[0] = sx(r[16].uw[0] + call.sp());
        r[16].ud[0] = sx(word(call, r[2].uw[0] + 0x50));
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5] = r[16];
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x1dc125c)) // CTextureManager::GetTexture
            return;
    L1dc125c:
        w.dunStartLogoTexture = r[2].uw[0];
        r[2].ud[0] = 0x1f00000;
        r[4].ud[0] = 0x1f06880;
        r[5] = r[16];
        if (call.callGuest(8, 0x105568, 0x1dc1274)) // strcpy
            return;
    L1dc1274:
        r[2] = r[17];
        call.close(0x90, saves);
    }
    DC_OVERLAY_RESUMES(dun, 0x1dc1180, 0x1dc11f0, 0x1dc1218, 0x1dc123c, 0x1dc125c, 0x1dc1274);
    DC_OVERLAY_WAITS(dun, 0x1dc1180);

    // void LoadData(): the dungeon's loads for a floor: the weapon's model by its name path (BtGetWeaponNamePath3), the
    // floor's files (LoadFile, waiting on the loading screen between them: wait_now_loading_vsync), the main character
    // (LoadChara2) and its effects (MainChara_Effect), the voices (SndVoiceLoad), from "maindat.pac" the lock-on cursor
    // (dunLockOnFrame), the bomb lock (dunBombLockModel), the item mark ("bic.mds": dunBicModel, scaled by the .sdata
    // gp - 0x7F2C), Atla's model and collision; the characters' and motion models' packs, the texture animations, the
    // floor's empty-box model ("kara0%d.mds" by dunNumber + 1: dunKaraModel), "maseki_ex.chr" and the shot effects
    // (CSHOT_EFFECT::Entry2, ReEntry). It waits for frames: DC_OVERLAY_WAITS.
    DC_OVERLAY_ROUTINE(dun, 0x1dba930, "LoadData__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1dba950: goto L1dba950;
        case 0x1dba99c: goto L1dba99c;
        case 0x1dba9cc: goto L1dba9cc;
        case 0x1dba9e0: goto L1dba9e0;
        case 0x1dba9f0: goto L1dba9f0;
        case 0x1dbaa08: goto L1dbaa08;
        case 0x1dbaa40: goto L1dbaa40;
        case 0x1dbaa74: goto L1dbaa74;
        case 0x1dbaaa4: goto L1dbaaa4;
        case 0x1dbaaac: goto L1dbaaac;
        case 0x1dbaad0: goto L1dbaad0;
        case 0x1dbaaf0: goto L1dbaaf0;
        case 0x1dbab04: goto L1dbab04;
        case 0x1dbab20: goto L1dbab20;
        case 0x1dbab28: goto L1dbab28;
        case 0x1dbab3c: goto L1dbab3c;
        case 0x1dbab48: goto L1dbab48;
        case 0x1dbab60: goto L1dbab60;
        case 0x1dbab78: goto L1dbab78;
        case 0x1dbab90: goto L1dbab90;
        case 0x1dbab98: goto L1dbab98;
        case 0x1dbabb4: goto L1dbabb4;
        case 0x1dbabd4: goto L1dbabd4;
        case 0x1dbabf4: goto L1dbabf4;
        case 0x1dbac10: goto L1dbac10;
        case 0x1dbac2c: goto L1dbac2c;
        case 0x1dbac58: goto L1dbac58;
        case 0x1dbac8c: goto L1dbac8c;
        case 0x1dbaca4: goto L1dbaca4;
        case 0x1dbacd8: goto L1dbacd8;
        case 0x1dbad10: goto L1dbad10;
        case 0x1dbad48: goto L1dbad48;
        case 0x1dbad60: goto L1dbad60;
        case 0x1dbad94: goto L1dbad94;
        case 0x1dbadac: goto L1dbadac;
        case 0x1dbadcc: goto L1dbadcc;
        case 0x1dbae00: goto L1dbae00;
        case 0x1dbae1c: goto L1dbae1c;
        case 0x1dbae38: goto L1dbae38;
        case 0x1dbae4c: goto L1dbae4c;
        case 0x1dbae6c: goto L1dbae6c;
        case 0x1dbae90: goto L1dbae90;
        case 0x1dbae98: goto L1dbae98;
        case 0x1dbaec4: goto L1dbaec4;
        case 0x1dbaee0: goto L1dbaee0;
        case 0x1dbaf00: goto L1dbaf00;
        case 0x1dbaf1c: goto L1dbaf1c;
        case 0x1dbaf3c: goto L1dbaf3c;
        case 0x1dbaf58: goto L1dbaf58;
        case 0x1dbaf78: goto L1dbaf78;
        case 0x1dbaf94: goto L1dbaf94;
        case 0x1dbafb4: goto L1dbafb4;
        default: break;
        }
        call.open(0x1b0, saves);
        r[4].ud[0] = sx(call.sp() + 0x40);
        if (call.callGuest(8, 0x127d40, 0x1dba950))
            return;
    L1dba950:
        r[2].ud[0] = 1;
        byte(call, call.sp() + 0x4c) = static_cast<uint8_t>(r[2].uw[0]);
        r[2].ud[0] = 0x42c80000;
        word(call, call.sp() + 0x44) = r[2].uw[0];
        byte(call, call.sp() + 0x48) = static_cast<uint8_t>(0);
        byte(call, call.sp() + 0x4b) = static_cast<uint8_t>(0);
        r[2].ud[0] = sx(world().dunStatus);
        DC_FIELD(CDngStatusData, chara, call.ram, r[2].uw[0]) = static_cast<uint8_t>(0);
        r[4].ud[0] = sx(world().dunStatus);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, weaponSlot0, call.ram, r[4].uw[0])));
        r[2].ud[0] = sx(r[3].uw[0] << 5);
        r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 3);
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[6].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x450c)));
        r[4].ud[0] = sx(call.sp() + 0xe0);
        r[5].ud[0] = sx(call.sp() + 0x120);
        if (call.callGuest(8, 0x1b73b0, 0x1dba99c))
            return;
    L1dba99c:
        r[4].ud[0] = sx(world().dunStatus);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, weaponSlot0, call.ram, r[4].uw[0])));
        r[2].ud[0] = sx(r[3].uw[0] << 5);
        r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 3);
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x450c)));
        r[2].ud[0] = 0x1dc0000;
        r[4].ud[0] = 0x1dc31b8;
        r[6].ud[0] = sx(call.sp() + 0xe0);
        if (call.callGuest(8, 0x104698, 0x1dba9cc))
            return;
    L1dba9cc:
        r[4].ud[0] = sx(call.sp() + 0xa0);
        r[2].ud[0] = 0x1dc0000;
        r[5].ud[0] = 0x1dc31d0;
        if (call.callGuest(8, 0x105568, 0x1dba9e0))
            return;
    L1dba9e0:
        r[4].ud[0] = sx(call.sp() + 0xa0);
        r[5].ud[0] = sx(call.sp() + 0xe0);
        if (call.callGuest(8, 0x1052f0, 0x1dba9f0))
            return;
    L1dba9f0:
        r[2].ud[0] = 0x1dc0000;
        r[4].ud[0] = 0x1dc31e0;
        r[5].ud[0] = sx(world().readBuffer);
        r[6].ud[0] = sx(call.sp() + 0x1a0);
        if (call.callGuest(8, 0x13f360, 0x1dbaa08))
            return;
    L1dbaa08:
        r[2].ud[0] = sx(word(call, call.sp() + 0x1a0));
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 6));
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        r[2].ud[0] = sx(r[2].uw[0] << 6);
        r[2].ud[0] = sx(r[2].uw[0] >> 2);
        r[3].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(world().readBuffer);
        r[16].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = 0x1dc0000;
        r[4].ud[0] = 0x1dc3200;
        r[5] = r[16];
        r[6].ud[0] = sx(call.sp() + 0x1a4);
        if (call.callGuest(8, 0x13f360, 0x1dbaa40))
            return;
    L1dbaa40:
        r[2].ud[0] = sx(word(call, call.sp() + 0x1a4));
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 6));
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        r[2].ud[0] = sx(r[2].uw[0] << 6);
        r[2].ud[0] = sx(r[2].uw[0] >> 2);
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[17].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
        r[2].ud[0] = 0x1dc0000;
        r[4].ud[0] = 0x1dc3220;
        r[5] = r[17];
        r[6].ud[0] = sx(call.sp() + 0x1a8);
        if (call.callGuest(8, 0x13f360, 0x1dbaa74))
            return;
    L1dbaa74:
        r[2].ud[0] = sx(word(call, call.sp() + 0x1a8));
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 6));
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        r[2].ud[0] = sx(r[2].uw[0] << 6);
        r[2].ud[0] = sx(r[2].uw[0] >> 2);
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[18].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
        r[4].ud[0] = sx(call.sp() + 0xa0);
        r[5] = r[18];
        r[6].ud[0] = sx(call.sp() + 0x1ac);
        if (call.callGuest(8, 0x13f360, 0x1dbaaa4))
            return;
    L1dbaaa4:
        if (call.callGuest(8, 0x153f70, 0x1dbaaac))
            return;
    L1dbaaac:
        r[2].ud[0] = sx(world().dunStatus);
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[2].uw[0])));
        r[5].ud[0] = 1;
        r[6].ud[0] = sx(world().readBuffer);
        r[7] = r[16];
        r[8] = r[17];
        r[9] = r[18];
        if (call.callGuest(8, 0x1dba3c0, 0x1dbaad0))
            return;
    L1dbaad0:
        r[2].ud[0] = 0x43480000;
        f[12] = r[2].uw[0];
        f[13] = 0;
        r[2].ud[0] = 0x43160000;
        f[14] = r[2].uw[0];
        r[4].ud[0] = sx(world().dunMainChara);
        if (call.callGuest(8, 0x127e80, 0x1dbaaf0))
            return;
    L1dbaaf0:
        r[2].ud[0] = sx(world().dunStatus);
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[2].uw[0])));
        r[5] = {};
        if (call.callGuest(8, 0x1dba060, 0x1dbab04)) // Get_Main_EffectPtr
            return;
    L1dbab04:
        r[16] = r[2];
        r[2].ud[0] = 0x1dc0000;
        r[4].ud[0] = 0x1dc3240;
        r[5].ud[0] = sx(world().readBuffer);
        r[6] = {};
        if (call.callGuest(8, 0x13f360, 0x1dbab20))
            return;
    L1dbab20:
        if (call.callGuest(8, 0x153f70, 0x1dbab28))
            return;
    L1dbab28:
        r[4] = r[16];
        r[5].ud[0] = sx(world().readBuffer);
        r[6] = {};
        if (call.callGuest(8, 0x1dba230, 0x1dbab3c))
            return;
    L1dbab3c:
        r[4] = {};
        if (call.callGuest(8, 0x15b3f0, 0x1dbab48))
            return;
    L1dbab48:
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = 0x1dc0000;
            r[4].ud[0] = 0x1dc3268;
            if (call.callGuest(8, 0x104698, 0x1dbab60))
                return;
        L1dbab60:
        }
        else
        {
            r[2].ud[0] = 0x1dc0000;
            r[4].ud[0] = 0x1dc3278;
            if (call.callGuest(8, 0x104698, 0x1dbab78))
                return;
        }
    L1dbab78:
        r[5].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1dc0000;
        r[4].ud[0] = 0x1dc3290;
        r[6] = {};
        if (call.callGuest(8, 0x13f360, 0x1dbab90))
            return;
    L1dbab90:
        if (call.callGuest(8, 0x153f70, 0x1dbab98))
            return;
    L1dbab98:
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1dc0000;
        r[5].ud[0] = 0x1dc32b0;
        r[2].ud[0] = 0x1f00000;
        r[6].ud[0] = 0x1f06640;
        if (call.callGuest(8, 0x1b6d70, 0x1dbabb4))
            return;
    L1dbabb4:
        world().dunLockOnFrame = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1dc0000;
        r[5].ud[0] = 0x1dc32d0;
        r[2].ud[0] = 0x1f00000;
        r[6].ud[0] = 0x1f06640;
        if (call.callGuest(8, 0x1b6d70, 0x1dbabd4))
            return;
    L1dbabd4:
        w.dunBombLockModel = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1dc0000;
        r[5].ud[0] = 0x1dc32f0;
        r[2].ud[0] = 0x1f00000;
        r[6].ud[0] = 0x1f06640;
        if (call.callGuest(8, 0x1b6d70, 0x1dbabf4))
            return;
    L1dbabf4:
        w.dunBicModel = r[2].uw[0];
        r[4].ud[0] = sx(w.dunBicModel);
        f[12] = gpWord(call, -0x7f2c);
        f[13] = f[12];
        f[14] = f[12];
        if (call.callGuest(8, 0x127f50, 0x1dbac10))
            return;
    L1dbac10:
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1dc0000;
        r[5].ud[0] = 0x1dc3300;
        r[2].ud[0] = 0x1f00000;
        r[6].ud[0] = 0x1f06640;
        if (call.callGuest(8, 0x1b6d70, 0x1dbac2c))
            return;
    L1dbac2c:
        r[3].ud[0] = sx(world().nowDngMap);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x427c) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1dc0000;
        r[5].ud[0] = 0x1dc30c0;
        r[2].ud[0] = 0x1f00000;
        r[6].ud[0] = 0x1f06640;
        if (call.callGuest(8, 0x1b6e00, 0x1dbac58))
            return;
    L1dbac58:
        r[3].ud[0] = sx(world().nowDngMap);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x4278) = r[2].uw[0];
        r[2].ud[0] = sx(world().nowDngMap);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[4].ud[0] = sx(word(call, r[1].uw[0] - 0x427c));
        r[5].ud[0] = sx(call.sp() + 0x40);
        r[6].ud[0] = 1;
        r[7] = {};
        if (call.callGuest(8, 0x128b50, 0x1dbac8c))
            return;
    L1dbac8c:
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1dc0000;
        r[5].ud[0] = 0x1dc3310;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dbaca4))
            return;
    L1dbaca4:
        r[3].ud[0] = 0x1eb0000;
        r[4].ud[0] = 0x1eb3ad0;
        r[5] = r[2];
        r[2].ud[0] = 0x1dc0000;
        r[6].ud[0] = 0x1dc3320;
        r[2].ud[0] = 0x1f00000;
        r[7].ud[0] = 0x1f06640;
        r[8].ud[0] = 0xb;
        r[2].ud[0] = 0x1f00000;
        r[9].ud[0] = 0x1f06640;
        r[10] = {};
        if (call.callGuest(8, 0x139850, 0x1dbacd8))
            return;
    L1dbacd8:
        r[2].ud[0] = 0x1eb0000;
        r[4].ud[0] = 0x1eb5ef0;
        r[5].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1dc0000;
        r[6].ud[0] = 0x1dc3330;
        r[2].ud[0] = 0x1f00000;
        r[7].ud[0] = 0x1f06640;
        r[2].ud[0] = 0x2b0000;
        r[8].ud[0] = 0x2ab020;
        r[2].ud[0] = 0x1dc0000;
        r[9].ud[0] = 0x1dc2520;
        r[10] = {};
        if (call.callGuest(8, 0x1b6a30, 0x1dbad10))
            return;
    L1dbad10:
        r[2].ud[0] = 0x1eb0000;
        r[4].ud[0] = 0x1eb6030;
        r[5].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1dc0000;
        r[6].ud[0] = 0x1dc3338;
        r[2].ud[0] = 0x1f00000;
        r[7].ud[0] = 0x1f06640;
        r[2].ud[0] = 0x2b0000;
        r[8].ud[0] = 0x2ab020;
        r[2].ud[0] = 0x1dc0000;
        r[9].ud[0] = 0x1dc2540;
        r[10] = {};
        if (call.callGuest(8, 0x1b6a30, 0x1dbad48))
            return;
    L1dbad48:
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1dc0000;
        r[5].ud[0] = 0x1dc3340;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dbad60))
            return;
    L1dbad60:
        r[3].ud[0] = 0x1eb0000;
        r[4].ud[0] = 0x1eb0020;
        r[5] = r[2];
        r[2].ud[0] = 0x1dc0000;
        r[6].ud[0] = 0x1dc3320;
        r[2].ud[0] = 0x1f00000;
        r[7].ud[0] = 0x1f06640;
        r[8].ud[0] = 6;
        r[2].ud[0] = 0x1f00000;
        r[9].ud[0] = 0x1f06640;
        r[10] = {};
        if (call.callGuest(8, 0x139850, 0x1dbad94))
            return;
    L1dbad94:
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1dc0000;
        r[5].ud[0] = 0x1dc3350;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dbadac))
            return;
    L1dbadac:
        r[16] = r[2];
        r[2].ud[0] = 0x1eb0000;
        r[4].ud[0] = 0x1eb11d0;
        r[2].ud[0] = 0x1eb0000;
        r[5].ud[0] = 0x1eb2380;
        r[6].ud[0] = 0x10;
        if (call.callGuest(8, 0x137ff0, 0x1dbadcc))
            return;
    L1dbadcc:
        r[2].ud[0] = 0x1eb0000;
        r[4].ud[0] = 0x1eb11d0;
        r[5] = r[16];
        r[2].ud[0] = 0x1dc0000;
        r[6].ud[0] = 0x1dc3320;
        r[2].ud[0] = 0x1f00000;
        r[7].ud[0] = 0x1f06640;
        r[8].ud[0] = 0x47;
        r[2].ud[0] = 0x1f00000;
        r[9].ud[0] = 0x1f06640;
        r[10] = {};
        if (call.callGuest(8, 0x139850, 0x1dbae00))
            return;
    L1dbae00:
        r[1].ud[0] = 0x1eb0000;
        r[4].ud[0] = sx(trapCircle(call.ram).rootFrame);
        r[5].ud[0] = sx(call.sp() + 0x40);
        r[6].ud[0] = 1;
        r[7].ud[0] = 0x40;
        if (call.callGuest(8, 0x128b50, 0x1dbae1c))
            return;
    L1dbae1c:
        r[2].ud[0] = sx(world().dunNumber);
        r[6].ud[0] = sx(r[2].uw[0] + 0x1);
        r[4].ud[0] = sx(call.sp() + 0x160);
        r[2].ud[0] = 0x1dc0000;
        r[5].ud[0] = 0x1dc3360;
        if (call.callGuest(8, 0x105058, 0x1dbae38))
            return;
    L1dbae38:
        r[4].ud[0] = sx(world().readBuffer);
        r[5].ud[0] = sx(call.sp() + 0x160);
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dbae4c))
            return;
    L1dbae4c:
        r[4] = r[2];
        r[2].ud[0] = 0x1f00000;
        r[5].ud[0] = 0x1f06640;
        r[6] = {};
        r[7] = {};
        r[8] = {};
        if (call.callGuest(8, 0x1262b0, 0x1dbae6c))
            return;
    L1dbae6c:
        w.dunKaraModel = r[2].uw[0];
        r[1].ud[0] = 0x1f00000;
        masekiModelBuffer(call.ram).used = 0;
        r[2].ud[0] = 0x1dc0000;
        r[4].ud[0] = 0x1dc3370;
        r[5].ud[0] = sx(world().readBuffer);
        r[6] = {};
        if (call.callGuest(8, 0x13f360, 0x1dbae90))
            return;
    L1dbae90:
        if (call.callGuest(8, 0x153f70, 0x1dbae98))
            return;
    L1dbae98:
        r[2].ud[0] = 0x1e60000;
        r[4].ud[0] = 0x1e5b380;
        r[2].ud[0] = 0x1dc0000;
        r[5].ud[0] = 0x1dc2230;
        r[6].ud[0] = sx(world().readBuffer);
        r[7].ud[0] = 6;
        r[2].ud[0] = 0x1f00000;
        r[8].ud[0] = 0x1f06690;
        r[9].ud[0] = 3;
        if (call.callGuest(8, 0x1ad260, 0x1dbaec4))
            return;
    L1dbaec4:
        r[2].ud[0] = 0x1e60000;
        r[4].ud[0] = 0x1e654e0;
        r[2].ud[0] = 0x1e60000;
        r[5].ud[0] = 0x1e5b380;
        r[6].ud[0] = 0xa160;
        if (call.callGuest(8, 0x1033b0, 0x1dbaee0))
            return;
    L1dbaee0:
        r[2].ud[0] = 0x1e60000;
        r[4].ud[0] = 0x1e654e0;
        r[2].ud[0] = 0x1dc0000;
        r[5].ud[0] = 0x1dc22a0;
        r[2].ud[0] = 0x1f00000;
        r[6].ud[0] = 0x1f06690;
        if (call.callGuest(8, 0x1ad810, 0x1dbaf00))
            return;
    L1dbaf00:
        r[2].ud[0] = 0x1e70000;
        r[4].ud[0] = 0x1e6f640;
        r[2].ud[0] = 0x1e60000;
        r[5].ud[0] = 0x1e5b380;
        r[6].ud[0] = 0xa160;
        if (call.callGuest(8, 0x1033b0, 0x1dbaf1c))
            return;
    L1dbaf1c:
        r[2].ud[0] = 0x1e70000;
        r[4].ud[0] = 0x1e6f640;
        r[2].ud[0] = 0x1dc0000;
        r[5].ud[0] = 0x1dc2310;
        r[2].ud[0] = 0x1f00000;
        r[6].ud[0] = 0x1f06690;
        if (call.callGuest(8, 0x1ad810, 0x1dbaf3c))
            return;
    L1dbaf3c:
        r[2].ud[0] = 0x1e80000;
        r[4].ud[0] = 0x1e797a0;
        r[2].ud[0] = 0x1e60000;
        r[5].ud[0] = 0x1e5b380;
        r[6].ud[0] = 0xa160;
        if (call.callGuest(8, 0x1033b0, 0x1dbaf58))
            return;
    L1dbaf58:
        r[2].ud[0] = 0x1e80000;
        r[4].ud[0] = 0x1e797a0;
        r[2].ud[0] = 0x1dc0000;
        r[5].ud[0] = 0x1dc2380;
        r[2].ud[0] = 0x1f00000;
        r[6].ud[0] = 0x1f06690;
        if (call.callGuest(8, 0x1ad810, 0x1dbaf78))
            return;
    L1dbaf78:
        r[2].ud[0] = 0x1e80000;
        r[4].ud[0] = 0x1e83900;
        r[2].ud[0] = 0x1e60000;
        r[5].ud[0] = 0x1e5b380;
        r[6].ud[0] = 0xa160;
        if (call.callGuest(8, 0x1033b0, 0x1dbaf94))
            return;
    L1dbaf94:
        r[2].ud[0] = 0x1e80000;
        r[4].ud[0] = 0x1e83900;
        r[2].ud[0] = 0x1dc0000;
        r[5].ud[0] = 0x1dc23f0;
        r[2].ud[0] = 0x1f00000;
        r[6].ud[0] = 0x1f06690;
        if (call.callGuest(8, 0x1ad810, 0x1dbafb4))
            return;
    L1dbafb4:
        call.close(0x1b0, saves);
    }
    DC_OVERLAY_RESUMES(dun, 0x1dba930, 0x1dba950, 0x1dba99c, 0x1dba9cc, 0x1dba9e0, 0x1dba9f0, 0x1dbaa08, 0x1dbaa40,
                            0x1dbaa74, 0x1dbaaa4, 0x1dbaaac, 0x1dbaad0, 0x1dbaaf0, 0x1dbab04, 0x1dbab20, 0x1dbab28,
                            0x1dbab3c, 0x1dbab48, 0x1dbab60, 0x1dbab78, 0x1dbab90, 0x1dbab98, 0x1dbabb4, 0x1dbabd4,
                            0x1dbabf4, 0x1dbac10, 0x1dbac2c, 0x1dbac58, 0x1dbac8c, 0x1dbaca4, 0x1dbacd8, 0x1dbad10,
                            0x1dbad48, 0x1dbad60, 0x1dbad94, 0x1dbadac, 0x1dbadcc, 0x1dbae00, 0x1dbae1c, 0x1dbae38,
                            0x1dbae4c, 0x1dbae6c, 0x1dbae90, 0x1dbae98, 0x1dbaec4, 0x1dbaee0, 0x1dbaf00, 0x1dbaf1c,
                            0x1dbaf3c, 0x1dbaf58, 0x1dbaf78, 0x1dbaf94, 0x1dbafb4);
    DC_OVERLAY_WAITS(dun, 0x1dba930);

    // void FloorTitleOn(): the floor's title shown: dunFloorTitle 1, its step -96, its frame 0, 0x1EB3AB8 0.
    DC_OVERLAY_ROUTINE(dun, 0x1dc1290, "FloorTitleOn__Fv", leaf, none)
    {
        World &w = world();
        call.ctx->r[1].ud[0] = 0x1eb0000;
        call.ctx->r[3].ud[0] = sx(0xffffffa0);
        rogoAlphaA(call.ram).alpha = 0;
        w.dunFloorTitle = 1;
        w.dunFloorTitleStep = -0x60;
        w.dunFloorTitleFrame = 0;
    }

    // void SetMIniMapStatus(int on): 0 keeps the mini map's status and turns it off, 1 puts the kept one back.
    DC_OVERLAY_ROUTINE(dun, 0x1dc12c0, "SetMIniMapStatus__Fi", leaf, none)
    {
        World &w = world();
        const uint64_t on = call.ctx->r[4].ud[0];
        call.ctx->r[3].ud[0] = 1;
        if (on == 1)
        {
            call.ctx->r[3].ud[0] = sx(static_cast<uint32_t>(w.dunMiniMapSaved));
            w.dunMiniMapStatus = w.dunMiniMapSaved;
        }
        else if (on == 0)
        {
            call.ctx->r[3].ud[0] = sx(static_cast<uint32_t>(w.dunMiniMapStatus));
            w.dunMiniMapSaved = w.dunMiniMapStatus;
            w.dunMiniMapStatus = 0;
        }
    }

    // void Draw_MainUnitShadow(): the main character's shadow under it, unless the HUD flag (dunHudFlag2) hides it.
    DC_OVERLAY_ROUTINE(dun, 0x1dadc40, "Draw_MainUnitShadow__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1dadc5c: goto L1dadc5c;
        case 0x1dadc6c: goto L1dadc6c;
        case 0x1dadc98: goto L1dadc98;
        case 0x1dadcb0: goto L1dadcb0;
        case 0x1dadccc: goto L1dadccc;
        case 0x1dadcd8: goto L1dadcd8;
        case 0x1dadd28: goto L1dadd28;
        case 0x1dadd4c: goto L1dadd4c;
        case 0x1daddc0: goto L1daddc0;
        case 0x1dadd64: goto L1dadd64;
        case 0x1dadddc: goto L1dadddc;
        case 0x1daddec: goto L1daddec;
        case 0x1daddfc: goto L1daddfc;
        default: break;
        }
        call.open(0xf0, saves);
        r[4].ud[0] = sx(call.sp() + 0x30);
        r[5].ud[0] = sx(call.sp() + 0x70);
        if (call.callGuest(8, 0x12dcb0, 0x1dadc5c)) // MGGetPLight
            return;
    L1dadc5c:
        r[4].ud[0] = sx(call.sp() + 0xb0);
        r[5].ud[0] = sx(call.sp() + 0x30);
        if (call.callGuest(8, 0x121840, 0x1dadc6c)) // sceVu0CopyMatrix
            return;
    L1dadc6c:
        f[0] = word(call, call.sp() + 0x30);
        f[1] = gpWord(call, -0x7ae4);
        f[0] = bozo::fmul(call.ctx, f[0], f[1]);
        word(call, call.sp() + 0x30) = f[0];
        f[0] = word(call, call.sp() + 0x50);
        f[0] = bozo::fmul(call.ctx, f[0], f[1]);
        word(call, call.sp() + 0x50) = f[0];
        r[4].ud[0] = sx(call.sp() + 0x30);
        r[5].ud[0] = sx(call.sp() + 0x70);
        if (call.callGuest(8, 0x12dc20, 0x1dadc98)) // MGSetPLight
            return;
    L1dadc98:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = 0;
        r[6].ud[0] = 0xf;
        if (call.callGuest(8, 0x133070, 0x1dadcb0)) // CTextureManager::ReloadTexture
            return;
    L1dadcb0:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[2].ud[0] = 0x1dc0000;
        r[5].ud[0] = 0x1dc2e38;
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x1dadccc)) // CTextureManager::GetTexture
            return;
    L1dadccc:
        r[4].ud[0] = dword(call, r[2].uw[0] + 0x28);
        if (call.callGuest(8, 0x1308a0, 0x1dadcd8)) // MGBeginDrawShadow
            return;
    L1dadcd8:
        r[1].ud[0] = 0x1dc0000;
        r[2].ud[0] = sx(btActStatus(call.ram).shadowOn);
        if (r[2].ud[0] != 0)
        {
            r[1].ud[0] = 0x1d40000;
            r[2].ud[0] = sx(edEventInfo(call.ram).npcDrawShadow);
            if (r[2].ud[0] != 0)
            {
                r[1].ud[0] = 0x1d40000;
                r[2].ud[0] = sx(edEventInfo(call.ram).npcDraw);
                if (r[2].ud[0] != 0)
                {
                    r[1].ud[0] = 0x1dc0000;
                    r[2].ud[0] = sx(btActStatus(call.ram).charaOn);
                    if (r[2].ud[0] != 0)
                    {
                        r[2].ud[0] = 0x1ea0000;
                        r[4].ud[0] = 0x1ea1d20;
                        if (call.callGuest(8, 0x139700, 0x1dadd28)) // CCharacter::DrawShadow
                            return;
                    }
                }
            }
        }
    L1dadd28:
        r[2].ud[0] = sx(w.dunHudFlag2);
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = sx(world().dunEventMode);
            if (r[2].ud[0] == 0)
            {
                r[4].ud[0] = sx(world().nowMonstorUnit);
                if (call.callGuest(8, 0x1d9800, 0x1dadd4c)) // CMonstorUnit::DrawShadowMonstor
                    return;
            }
        }
    L1dadd4c:
        r[2].ud[0] = sx(world().dunEventMode);
        if (r[2].ud[0] != 0)
        {
            r[16] = {};
            goto L1daddc4;
        L1dadd64:
            r[3].ud[0] = sx(r[16].uw[0] << 2);
            r[2].ud[0] = 0x1d40000;
            r[2].ud[0] = 0x1d3d2c4;
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(word(call, r[2].uw[0]));
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = 0x1d40000;
                r[2].ud[0] = 0x1d3d284;
                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[2].ud[0] = sx(word(call, r[2].uw[0]));
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = sx(r[16].uw[0] << 5);
                    r[3].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
                    r[2].ud[0] = sx(r[3].uw[0] << 2);
                    r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                    r[3].ud[0] = sx(r[2].uw[0] << 5);
                    r[2].ud[0] = 0x1eb0000;
                    r[2].ud[0] = 0x1ea8460;
                    r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    if (call.callGuest(8, 0x156620, 0x1daddc0)) // CNPCharacter::DrawShadow
                        return;
                }
            }
        L1daddc0:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1daddc4:
            r[2].ud[0] = sd(r[16].ud[0]) < 6 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1dadd64))
                    return;
                goto L1dadd64;
            }
        }
        r[4].ud[0] = 0x40;
        if (call.callGuest(8, 0x130b30, 0x1dadddc)) // MGEndDrawShadow
            return;
    L1dadddc:
        r[4].ud[0] = sx(call.sp() + 0x30);
        r[5].ud[0] = sx(call.sp() + 0xb0);
        if (call.callGuest(8, 0x121840, 0x1daddec)) // sceVu0CopyMatrix
            return;
    L1daddec:
        r[4].ud[0] = sx(call.sp() + 0x30);
        r[5].ud[0] = sx(call.sp() + 0x70);
        if (call.callGuest(8, 0x12dc20, 0x1daddfc)) // MGSetPLight
            return;
    L1daddfc:
        call.close(0xf0, saves);
    }
    DC_OVERLAY_RESUMES(dun, 0x1dadc40, 0x1dadc5c, 0x1dadc6c, 0x1dadc98, 0x1dadcb0, 0x1dadccc, 0x1dadcd8, 0x1dadd28,
                            0x1dadd4c, 0x1daddc0, 0x1dadd64, 0x1dadddc, 0x1daddec, 0x1daddfc);

    // int GameLoop(): one frame of the dungeon by its mode (dunMenuMode, the table at 0x1DC2E70): the play
    // (MoveChara), the battle menu, the event items, the entry menu, the escape message, the character change (back
    // to the play when they end); then the floor left (dunExitFloor) or the dungeon (dunExitDungeon): the loading
    // waited (ReadBGSync), the sound ended, returned 1 or 0. MoveChara waits: DC_OVERLAY_WAITS.
    DC_OVERLAY_ROUTINE(dun, 0x1dad980, "GameLoop__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1dad9b4: goto L1dad9b4;
        case 0x1dad9c4: goto L1dad9c4;
        case 0x1dadaec: goto L1dadaec;
        case 0x1dada00: goto L1dada00;
        case 0x1dada10: goto L1dada10;
        case 0x1dada20: goto L1dada20;
        case 0x1dada44: goto L1dada44;
        case 0x1dadad0: goto L1dadad0;
        case 0x1dada94: goto L1dada94;
        case 0x1dada08: goto L1dada08;
        case 0x1dada18: goto L1dada18;
        case 0x1dada2c: goto L1dada2c;
        case 0x1dada4c: goto L1dada4c;
        case 0x1dada84: goto L1dada84;
        case 0x1dada9c: goto L1dada9c;
        case 0x1dadad8: goto L1dadad8;
        case 0x1dadb00: goto L1dadb00;
        case 0x1dadaf8: goto L1dadaf8;
        case 0x1dadb24: goto L1dadb24;
        case 0x1dadb2c: goto L1dadb2c;
        case 0x1dadb3c: goto L1dadb3c;
        case 0x1dadb48: goto L1dadb48;
        case 0x1dadb54: goto L1dadb54;
        case 0x1dadb60: goto L1dadb60;
        case 0x1dadb80: goto L1dadb80;
        case 0x1dadbf4: goto L1dadbf4;
        case 0x1dadbec: goto L1dadbec;
        case 0x1dadc08: goto L1dadc08;
        case 0x1dadc28: goto L1dadc28;
        default: break;
        }
        call.open(0x20, saves);
        r[3].ud[0] = sx(w.dunMenuMode);
        r[2].ud[0] = 2;
        if (r[3].ud[0] != r[2].ud[0])
        {
            r[2].ud[0] = 1;
            if (r[3].ud[0] != r[2].ud[0])
            {
                goto L1dad9d4;
            }
            if (call.callGuest(8, 0x1db08a0, 0x1dad9b4)) // MoveChara
                return;
        L1dad9b4:
        }
        else
        {
            if (call.callGuest(8, 0x1f6720, 0x1dad9c4)) // BattleMenuCursor
                return;
        L1dad9c4:
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = 1;
                w.dunMenuMode = r[2].uw[0];
            }
        }
    L1dad9d4:
        r[4].ud[0] = sx(w.dunMenuMode);
        r[1].ud[0] = r[4].ud[0] < 0x8 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2].ud[0] = 0x1dc0000;
            r[3].ud[0] = 0x1dc2e70;
            r[2].ud[0] = sx(r[4].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(word(call, r[2].uw[0]));
            {
                const uint32_t target = r[2].uw[0];
                if (call.checkpoint(8, target))
                    return;
                if (call.jump(target))
                    return;
                switch (target)
                {
                case 0x1dadaec: goto L1dadaec;
                case 0x1dada00: goto L1dada00;
                case 0x1dada10: goto L1dada10;
                case 0x1dada20: goto L1dada20;
                case 0x1dada44: goto L1dada44;
                case 0x1dadad0: goto L1dadad0;
                case 0x1dada94: goto L1dada94;
                default: break;
                }
                call.tailCall(target); // none of the cases: dispatched (bozo_call_indirect)
                return;
            }
        L1dada00:
            if (call.callGuest(8, 0x1dae2a0, 0x1dada08)) // MainDraw
                return;
        L1dada08:
            goto L1dadaec;
        L1dada10:
            if (call.callGuest(8, 0x1f61e0, 0x1dada18)) // BattleMenuDraw
                return;
        L1dada18:
            goto L1dadaec;
        L1dada20:
            r[4].ud[0] = sx(call.gpRelative(-0x6298));
            if (call.callGuest(8, 0x224140, 0x1dada2c)) // EventItemSelectLoop
                return;
        L1dada2c:
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = 1;
                w.dunMenuMode = r[2].uw[0];
                goto L1dadaec;
            L1dada44:
                if (call.callGuest(8, 0x226590, 0x1dada4c)) // DunEnterMenuLoop
                    return;
            L1dada4c:
                r[3].ud[0] = sx(0xffffffff);
                if (r[2].ud[0] != r[3].ud[0])
                {
                    r[1].ud[0] = 0x1d50000;
                    r[3].ud[0] = sx(btEventInfo(call.ram).entranceResultPtr);
                    if (r[3].ud[0] != 0)
                    {
                        word(call, r[3].uw[0] + 0x4) = r[2].uw[0];
                    }
                    r[1].ud[0] = 0x1d50000;
                    btEventInfo(call.ram).entranceResultPtr = 0;
                    r[4].ud[0] = sx(world().dunStatus);
                    r[5] = r[2];
                    if (call.callGuest(8, 0x1bd900, 0x1dada84)) // CDngStatusData::SetNowFloor
                        return;
                L1dada84:
                    r[2].ud[0] = 1;
                    w.dunMenuMode = r[2].uw[0];
                    goto L1dadaec;
                L1dada94:
                    if (call.callGuest(8, 0x20f360, 0x1dada9c)) // DngEscapeMsgLoop
                        return;
                L1dada9c:
                    if (sd(r[2].ud[0]) > 0)
                    {
                        r[1].ud[0] = 0x1d50000;
                        r[3].ud[0] = sx(btEventInfo(call.ram).escapeResultPtr);
                        if (r[3].ud[0] != 0)
                        {
                            word(call, r[3].uw[0] + 0x4) = r[2].uw[0];
                        }
                        r[1].ud[0] = 0x1d50000;
                        btEventInfo(call.ram).escapeResultPtr = 0;
                        r[2].ud[0] = 1;
                        w.dunMenuMode = r[2].uw[0];
                        goto L1dadaec;
                    L1dadad0:
                        if (call.callGuest(8, 0x228bb0, 0x1dadad8)) // CharaChangeLoop
                            return;
                    L1dadad8:
                        w.dunCharaChanged = r[2].uw[0];
                        if (r[2].ud[0] != 0)
                        {
                            r[2].ud[0] = 1;
                            w.dunMenuMode = r[2].uw[0];
                        }
                    }
                }
            }
        }
    L1dadaec:
        r[2].ud[0] = sx(w.dunExitFloor);
        if (r[2].ud[0] != 0)
        {
        L1dadaf8:
            if (call.callGuest(8, 0x13ee30, 0x1dadb00)) // ReadBGSync
                return;
        L1dadb00:
            r[3].ud[0] = 1;
            if (r[2].ud[0] == r[3].ud[0])
            {
                if (call.checkpoint(32, 0x1dadaf8))
                    return;
                goto L1dadaf8;
            }
            r[1].ud[0] = 0x1d40000;
            r[2].ud[0] = sx(edEventInfo(call.ram).mapJumpBgmStop);
            if (r[2].ud[0] != 0)
            {
                if (call.callGuest(8, 0x159290, 0x1dadb24)) // SndExit
                    return;
            L1dadb24:
                if (call.callGuest(8, 0x159930, 0x1dadb2c)) // SndBgmInit
                    return;
            L1dadb2c:
            }
            else
            {
                if (call.callGuest(8, 0x15a450, 0x1dadb3c)) // SndStopAllSe
                    return;
            }
        L1dadb3c:
            r[4].ud[0] = sx(call.sp() + 0x10);
            if (call.callGuest(8, 0x189820, 0x1dadb48)) // EdGetFadeColor
                return;
        L1dadb48:
            r[4].ud[0] = sx(call.sp() + 0x10);
            if (call.callGuest(8, 0x12e210, 0x1dadb54)) // MGSetBGColor
                return;
        L1dadb54:
            r[4].ud[0] = sx(world().dunStatus);
            if (call.callGuest(8, 0x1bdbc0, 0x1dadb60)) // CDngStatusData::LostGateKey
                return;
        L1dadb60:
            r[1].ud[0] = 0x1d50000;
            r[2].ud[0] = sx(btEventInfo(call.ram).noStatusRecover);
            if (r[2].ud[0] == 0)
            {
                r[5].ud[0] = sx(world().dunStatus);
                r[4] = {};
                goto L1dadba4;
            L1dadb80:
                r[2].ud[0] = sx(r[4].uw[0] << 1);
                r[3].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] + 0x6)));
                half(call, r[3].uw[0] + 0x12) = static_cast<uint16_t>(r[2].uw[0]);
                r[2].ud[0] = sx(r[4].uw[0] << 2);
                r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
                word(call, r[2].uw[0] + 0x42c8) = 0;
                half(call, r[3].uw[0] + 0x42e0) = static_cast<uint16_t>(0);
                r[4].ud[0] = sx(r[4].uw[0] + 0x1);
            L1dadba4:
                r[2].ud[0] = sd(r[4].ud[0]) < 6 ? 1 : 0;
                if (r[2].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x1dadb80))
                        return;
                    goto L1dadb80;
                }
                r[2].ud[0] = sx(0xffffffff);
                r[1].ud[0] = 0x10000;
                r[1].ud[0] = sx(r[5].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x74f0) = r[2].uw[0];
            }
            r[2].ud[0] = sx(world().dunStatus);
            DC_FIELD(CDngStatusData, chara, call.ram, r[2].uw[0]) = static_cast<uint8_t>(0);
            r[3].ud[0] = sx(world().dunStatus);
            r[2].ud[0] = sx(0xffffffff);
            DC_FIELD(CDngStatusData, lastFloor, call.ram, r[3].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
            r[2].ud[0] = sx(w.dunExitFloor);
        }
        else
        {
            r[2].ud[0] = sx(w.dunExitDungeon);
            if (r[2].ud[0] != 0)
            {
            L1dadbec:
                if (call.callGuest(8, 0x13ee30, 0x1dadbf4)) // ReadBGSync
                    return;
            L1dadbf4:
                r[3].ud[0] = 1;
                if (r[2].ud[0] == r[3].ud[0])
                {
                    if (call.checkpoint(32, 0x1dadbec))
                        return;
                    goto L1dadbec;
                }
                if (call.callGuest(8, 0x159290, 0x1dadc08)) // SndExit
                    return;
            L1dadc08:
                r[3].ud[0] = sx(world().dunStatus);
                r[2].ud[0] = sx(0xffffffff);
                DC_FIELD(CDngStatusData, lastFloor, call.ram, r[3].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
                r[2].ud[0] = 1;
                goto L1dadc2c;
            }
            if (call.callGuest(8, 0x159350, 0x1dadc28)) // SndStep
                return;
        L1dadc28:
            r[2] = {};
        }
    L1dadc2c:
        call.close(0x20, saves);
    }
    DC_OVERLAY_RESUMES(dun, 0x1dad980, 0x1dad9b4, 0x1dad9c4, 0x1dadaec, 0x1dada00, 0x1dada10, 0x1dada20, 0x1dada44,
                            0x1dadad0, 0x1dada94, 0x1dada08, 0x1dada18, 0x1dada2c, 0x1dada4c, 0x1dada84, 0x1dada9c,
                            0x1dadad8, 0x1dadb00, 0x1dadaf8, 0x1dadb24, 0x1dadb2c, 0x1dadb3c, 0x1dadb48, 0x1dadb54,
                            0x1dadb60, 0x1dadb80, 0x1dadbf4, 0x1dadbec, 0x1dadc08, 0x1dadc28);
    DC_OVERLAY_WAITS(dun, 0x1dad980);

    // void ResetStatusInfo(): the battle action's state reset (0x1DC4484.. 0x1DC45C8; 0x1DC4560 3600, 0x1DC4578 10)
    // and two HUD flags (dunHudFlag3, dunHudFlag4).
    DC_OVERLAY_ROUTINE(dun, 0x1dc1300, "ResetStatusInfo__Fv", leaf, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).attackRunning = 0;
        r[3].ud[0] = sx(0xffffffff);
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).lastMotion = r[3].uw[0];
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).lastMotion2 = r[3].uw[0];
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).motion = 0;
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).jumping = 0;
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).gaugeFullBlink = 0;
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).hitRecover = 0;
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).attackGuard = 0;
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).effectStarted = 0;
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).word60 = 0;
        r[3].ud[0] = 1;
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).padOn = static_cast<uint16_t>(r[3].uw[0]);
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).half66 = static_cast<uint16_t>(r[3].uw[0]);
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).pushed = 0;
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).word6C = 0;
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).attackProtect = 0;
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).frozen = 0;
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).attackKind = 0;
        r[3].ud[0] = 0xe10;
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).sinceAttack = r[3].uw[0];
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).comboWindow = 0;
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).comboQueued = 0;
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).lungeSpeed = 0;
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).lungeDecay = 0;
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).shakeFrames = 0;
        r[3].ud[0] = 0xa;
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).comboTimer = r[3].uw[0];
        w.dunHudFlag3 = 0;
        w.dunHudFlag4 = 0;
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).hurtFrames = static_cast<uint16_t>(0);
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).hurtShake = static_cast<uint16_t>(0);
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).bombWait = static_cast<uint16_t>(0);
        return;
    }

    // void BtCleatRandomMap(): a random floor built: its map, rooms, monsters, items and the free map's texture.
    DC_OVERLAY_ROUTINE(dun, 0x1db8790, "BtCleatRandomMap__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1db87bc: goto L1db87bc;
        case 0x1db87cc: goto L1db87cc;
        case 0x1db880c: goto L1db880c;
        case 0x1db8854: goto L1db8854;
        case 0x1db88a8: goto L1db88a8;
        case 0x1db88e4: goto L1db88e4;
        case 0x1db8920: goto L1db8920;
        case 0x1db897c: goto L1db897c;
        case 0x1db89ec: goto L1db89ec;
        case 0x1db8a10: goto L1db8a10;
        case 0x1db8a1c: goto L1db8a1c;
        case 0x1db8a34: goto L1db8a34;
        case 0x1db8a50: goto L1db8a50;
        case 0x1db8a9c: goto L1db8a9c;
        case 0x1db8ad4: goto L1db8ad4;
        case 0x1db8b08: goto L1db8b08;
        case 0x1db8b4c: goto L1db8b4c;
        case 0x1db8b84: goto L1db8b84;
        case 0x1db8c14: goto L1db8c14;
        case 0x1db8c4c: goto L1db8c4c;
        case 0x1db8c84: goto L1db8c84;
        case 0x1db8cbc: goto L1db8cbc;
        case 0x1db8cf4: goto L1db8cf4;
        case 0x1db8d2c: goto L1db8d2c;
        case 0x1db8d74: goto L1db8d74;
        case 0x1db8e2c: goto L1db8e2c;
        case 0x1db8e94: goto L1db8e94;
        case 0x1db8ee0: goto L1db8ee0;
        case 0x1db8ef8: goto L1db8ef8;
        case 0x1db8f10: goto L1db8f10;
        case 0x1db8f28: goto L1db8f28;
        case 0x1db8f3c: goto L1db8f3c;
        case 0x1db8f74: goto L1db8f74;
        case 0x1db8fa4: goto L1db8fa4;
        case 0x1db8fe8: goto L1db8fe8;
        case 0x1db9034: goto L1db9034;
        case 0x1db908c: goto L1db908c;
        case 0x1db90c4: goto L1db90c4;
        case 0x1db9108: goto L1db9108;
        case 0x1db912c: goto L1db912c;
        case 0x1db913c: goto L1db913c;
        case 0x1db9154: goto L1db9154;
        case 0x1db9174: goto L1db9174;
        case 0x1db9198: goto L1db9198;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = 0x1dc0000;
        r[2].ud[0] = 0x1dc4be0;
        world().nowDngMap = r[2].uw[0];
        r[2].ud[0] = 0x1df0000;
        r[2].ud[0] = 0x1df36b0;
        world().dunEventMan = r[2].uw[0];
        r[4].ud[0] = sx(world().dunStatus);
        if (call.callGuest(8, 0x1bdbc0, 0x1db87bc)) // CDngStatusData::LostGateKey
            return;
    L1db87bc:
        r[5].ud[0] = sx(world().dunEventMan);
        r[4] = {};
        goto L1db87f0;
    L1db87cc:
        r[2].ud[0] = sx(r[4].uw[0] << 6);
        r[3].ud[0] = sx(r[5].uw[0] + r[2].uw[0]);
        word(call, r[3].uw[0] + 0x1000) = 0;
        word(call, r[3].uw[0] + 0x1034) = 0;
        word(call, r[3].uw[0] + 0x1038) = 0;
        word(call, r[3].uw[0] + 0x1030) = 0;
        r[2].ud[0] = sx(0xffffffff);
        word(call, r[3].uw[0] + 0x103c) = r[2].uw[0];
        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
    L1db87f0:
        r[2].ud[0] = sd(r[4].ud[0]) < 96 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1db87cc))
                return;
            goto L1db87cc;
        }
        r[5].ud[0] = sx(world().nowDngMap);
        r[4] = {};
        goto L1db883c;
    L1db880c:
        r[3].ud[0] = sx(0xffffffff);
        r[2].ud[0] = sx(r[4].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x72a8) = r[3].uw[0];
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x7284) = 0;
        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
    L1db883c:
        r[2].ud[0] = sd(r[4].ud[0]) < 48 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1db880c))
                return;
            goto L1db880c;
        }
        r[4] = {};
        goto L1db8884;
    L1db8854:
        r[2].ud[0] = sx(r[4].uw[0] << 6);
        r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x49a0) = 0;
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x4974) = 0;
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x4970) = 0;
        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
    L1db8884:
        r[2].ud[0] = sd(r[4].ud[0]) < 24 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1db8854))
                return;
            goto L1db8854;
        }
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[5].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x43a0) = 0;
        r[4] = {};
        goto L1db88c0;
    L1db88a8:
        r[2].ud[0] = sx(r[4].uw[0] << 5);
        r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x436c) = 0;
        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
    L1db88c0:
        r[2].ud[0] = sd(r[4].ud[0]) < 8 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1db88a8))
                return;
            goto L1db88a8;
        }
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[5].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x4280) = 0;
        r[4] = {};
        goto L1db8904;
    L1db88e4:
        r[2].ud[0] = sx(r[4].uw[0] << 1);
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 3);
        r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x4264) = 0;
        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
    L1db8904:
        r[2].ud[0] = sd(r[4].ud[0]) < 4 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1db88e4))
                return;
            goto L1db88e4;
        }
        r[2].ud[0] = sx(w.dunFreeMapTexture);
        r[5] = {};
        goto L1db895c;
    L1db8920:
        r[4].ud[0] = sx(0xffffffff);
        r[6].ud[0] = sx(r[5].uw[0] << 2);
        r[3].ud[0] = 0x1ea0000;
        r[3].ud[0] = 0x1ea7950;
        r[3].ud[0] = sx(r[3].uw[0] + r[6].uw[0]);
        word(call, r[3].uw[0]) = r[4].uw[0];
        r[3].ud[0] = 0x1ea0000;
        r[3].ud[0] = 0x1ea7b54;
        r[3].ud[0] = sx(r[3].uw[0] + r[6].uw[0]);
        word(call, r[3].uw[0]) = r[4].uw[0];
        r[3].ud[0] = 0x1ea0000;
        r[3].ud[0] = 0x1ea7bd4;
        r[3].ud[0] = sx(r[3].uw[0] + r[6].uw[0]);
        word(call, r[3].uw[0]) = 0;
        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
    L1db895c:
        r[3].ud[0] = sd(r[5].ud[0]) < 32 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1db8920))
                return;
            goto L1db8920;
        }
        r[1].ud[0] = 0x1ea0000;
        mainRandomItem(call.ram).freeMapTexture = r[2].uw[0];
        r[5] = {};
        goto L1db89b8;
    L1db897c:
        r[4].ud[0] = sx(0xffffffff);
        r[6].ud[0] = sx(r[5].uw[0] << 2);
        r[3].ud[0] = 0x1ea0000;
        r[3].ud[0] = 0x1ea7f70;
        r[3].ud[0] = sx(r[3].uw[0] + r[6].uw[0]);
        word(call, r[3].uw[0]) = r[4].uw[0];
        r[3].ud[0] = 0x1eb0000;
        r[3].ud[0] = 0x1ea8174;
        r[3].ud[0] = sx(r[3].uw[0] + r[6].uw[0]);
        word(call, r[3].uw[0]) = r[4].uw[0];
        r[3].ud[0] = 0x1eb0000;
        r[3].ud[0] = 0x1ea81f4;
        r[3].ud[0] = sx(r[3].uw[0] + r[6].uw[0]);
        word(call, r[3].uw[0]) = 0;
        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
    L1db89b8:
        r[3].ud[0] = sd(r[5].ud[0]) < 32 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1db897c))
                return;
            goto L1db897c;
        }
        r[1].ud[0] = 0x1ea0000;
        subRandomItem(call.ram).freeMapTexture = r[2].uw[0];
        r[2].ud[0] = 0x1ea0000;
        r[2].ud[0] = 0x1ea76c0;
        world().dunRandomItem = r[2].uw[0];
        r[4].ud[0] = sx(world().nowDngMap);
        r[5].ud[0] = 6;
        r[6].ud[0] = 1;
        if (call.callGuest(8, 0x1cb670, 0x1db89ec)) // CDungeonMap::buildRandomMap
            return;
    L1db89ec:
        r[4].ud[0] = sx(world().nowDngMap);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
        r[6].ud[0] = sx(word(call, r[1].uw[0] - 0x4214));
        r[2].ud[0] = sx(world().dunStatus);
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, floor, call.ram, r[2].uw[0])));
        r[7].ud[0] = 1;
        if (call.callGuest(8, 0x1c8540, 0x1db8a10)) // CDungeonMap::buildEventData
            return;
    L1db8a10:
        r[4].ud[0] = sx(world().nowDngMap);
        if (call.callGuest(8, 0x1c3c00, 0x1db8a1c)) // CDungeonMap::FlushCheckMask
            return;
    L1db8a1c:
        r[4].ud[0] = sx(world().nowDngMap);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
        r[5].ud[0] = sx(word(call, r[1].uw[0] - 0x4214));
        if (call.callGuest(8, 0x1c24c0, 0x1db8a34)) // CDungeonMap::DrawMapCalc
            return;
    L1db8a34:
        r[5].ud[0] = sx(world().nowDngMap);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[5].uw[0] + r[1].uw[0]);
        r[6].ud[0] = sx(word(call, r[1].uw[0] - 0x4214));
        r[4].ud[0] = sx(world().dunEventMan);
        if (call.callGuest(8, 0x1ccf40, 0x1db8a50)) // CDungeonEventMan::SetupEvent
            return;
    L1db8a50:
        r[2].ud[0] = 0x1dd0000;
        r[2].ud[0] = 0x1dd56f0;
        world().nowDngMap = r[2].uw[0];
        r[2].ud[0] = 0x1df0000;
        r[2].ud[0] = 0x1df5eb0;
        world().dunEventMan = r[2].uw[0];
        r[1].ud[0] = 0x1dc0000;
        r[2].ud[0] = sx(mainDungeonMap(call.ram).word00);
        r[1].ud[0] = 0x1dd0000;
        uraDungeonMap(call.ram).word00 = r[2].uw[0];
        r[1].ud[0] = 0x1dc0000;
        r[2].ud[0] = sx(mainDungeonMap(call.ram).word04);
        r[1].ud[0] = 0x1dd0000;
        uraDungeonMap(call.ram).word04 = r[2].uw[0];
        r[2].ud[0] = 0x1dc0000;
        r[6].ud[0] = 0x1dc4be8;
        r[2].ud[0] = 0x1dd0000;
        r[5].ud[0] = 0x1dd56f8;
        r[4].ud[0] = 8;
    L1db8a9c:
        r[3].ud[0] = sx(word(call, r[6].uw[0]));
        r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x4));
        r[6].ud[0] = sx(r[6].uw[0] + 0x8);
        r[4].ud[0] = sx(r[4].uw[0] - 0x1);
        word(call, r[5].uw[0]) = r[3].uw[0];
        word(call, r[5].uw[0] + 0x4) = r[2].uw[0];
        r[5].ud[0] = sx(r[5].uw[0] + 0x8);
        if (sd(r[4].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x1db8a9c))
                return;
            goto L1db8a9c;
        }
        r[2].ud[0] = 0x1dc0000;
        r[5].ud[0] = 0x1dc4c30;
        r[2].ud[0] = 0x1dd0000;
        r[4].ud[0] = 0x1dd5740;
        r[3].ud[0] = 4;
    L1db8ad4:
        lq(call.ram, r[5].uw[0], &r[2]);
        r[5].ud[0] = sx(r[5].uw[0] + 0x10);
        r[3].ud[0] = sx(r[3].uw[0] - 0x1);
        sq(call.ram, r[4].uw[0], &r[2]);
        r[4].ud[0] = sx(r[4].uw[0] + 0x10);
        if (sd(r[3].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x1db8ad4))
                return;
            goto L1db8ad4;
        }
        r[2].ud[0] = 0x1dd0000;
        r[4].ud[0] = 0x1dd5780;
        r[2].ud[0] = 0x1dc0000;
        r[5].ud[0] = 0x1dc4c70;
        if (call.callGuest(8, 0x143260, 0x1db8b08)) // CWater::__as
            return;
    L1db8b08:
        r[1].ud[0] = 0x1dc0000;
        f[0] = mainDungeonMap(call.ram).viewLevel;
        r[1].ud[0] = 0x1dd0000;
        uraDungeonMap(call.ram).viewLevel = f[0];
        r[1].ud[0] = 0x1dc0000;
        r[2].ud[0] = sx(mainDungeonMap(call.ram).bgModelCount);
        r[1].ud[0] = 0x1dd0000;
        uraDungeonMap(call.ram).bgModelCount = r[2].uw[0];
        r[1].ud[0] = 0x1dc0000;
        r[2].ud[0] = sx(mainDungeonMap(call.ram).dummyModelCount);
        r[1].ud[0] = 0x1dd0000;
        uraDungeonMap(call.ram).dummyModelCount = r[2].uw[0];
        r[2].ud[0] = 0x1dc0000;
        r[6].ud[0] = 0x1dc4fa0;
        r[2].ud[0] = 0x1dd0000;
        r[5].ud[0] = 0x1dd5ab0;
        r[4].ud[0] = 0x10;
    L1db8b4c:
        r[3].ud[0] = sx(word(call, r[6].uw[0]));
        r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x4));
        r[6].ud[0] = sx(r[6].uw[0] + 0x8);
        r[4].ud[0] = sx(r[4].uw[0] - 0x1);
        word(call, r[5].uw[0]) = r[3].uw[0];
        word(call, r[5].uw[0] + 0x4) = r[2].uw[0];
        r[5].ud[0] = sx(r[5].uw[0] + 0x8);
        if (sd(r[4].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x1db8b4c))
                return;
            goto L1db8b4c;
        }
        r[2].ud[0] = 0x1dc0000;
        r[6].ud[0] = 0x1dc5020;
        r[2].ud[0] = 0x1dd0000;
        r[5].ud[0] = 0x1dd5b30;
        r[4].ud[0] = 4;
    L1db8b84:
        r[3].ud[0] = sx(word(call, r[6].uw[0]));
        r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x4));
        r[6].ud[0] = sx(r[6].uw[0] + 0x8);
        r[4].ud[0] = sx(r[4].uw[0] - 0x1);
        word(call, r[5].uw[0]) = r[3].uw[0];
        word(call, r[5].uw[0] + 0x4) = r[2].uw[0];
        r[5].ud[0] = sx(r[5].uw[0] + 0x8);
        if (sd(r[4].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x1db8b84))
                return;
            goto L1db8b84;
        }
        r[1].ud[0] = 0x1dc0000;
        r[2].ud[0] = sx(mainDungeonMap(call.ram).dummyDraw);
        r[1].ud[0] = 0x1dd0000;
        uraDungeonMap(call.ram).dummyDraw = r[2].uw[0];
        r[1].ud[0] = 0x1dc0000;
        r[2].ud[0] = sx(mainDungeonMap(call.ram).gateKeyNo);
        r[1].ud[0] = 0x1dd0000;
        uraDungeonMap(call.ram).gateKeyNo = r[2].uw[0];
        r[1].ud[0] = 0x1dc0000;
        r[2].ud[0] = sx(mainDungeonMap(call.ram).randomSeed);
        r[1].ud[0] = 0x1dd0000;
        uraDungeonMap(call.ram).randomSeed = r[2].uw[0];
        r[2].ud[0] = 0x1dc0000;
        r[3].ud[0] = 0x1dc504c;
        r[2].ud[0] = 0x1dd0000;
        r[2].ud[0] = 0x1dd5b5c;
        f[2] = word(call, r[3].uw[0]);
        f[1] = mainDungeonMap(call.ram).dummyModel1;
        f[0] = mainDungeonMap(call.ram).dummyModel2;
        word(call, r[2].uw[0]) = f[2];
        uraDungeonMap(call.ram).dummyModel1 = f[1];
        uraDungeonMap(call.ram).dummyModel2 = f[0];
        r[2].ud[0] = 0x1dc0000;
        r[6].ud[0] = 0x1dc5058;
        r[2].ud[0] = 0x1dd0000;
        r[5].ud[0] = 0x1dd5b68;
        r[4].ud[0] = 3;
    L1db8c14:
        r[3].ud[0] = sx(word(call, r[6].uw[0]));
        r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x4));
        r[6].ud[0] = sx(r[6].uw[0] + 0x8);
        r[4].ud[0] = sx(r[4].uw[0] - 0x1);
        word(call, r[5].uw[0]) = r[3].uw[0];
        word(call, r[5].uw[0] + 0x4) = r[2].uw[0];
        r[5].ud[0] = sx(r[5].uw[0] + 0x8);
        if (sd(r[4].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x1db8c14))
                return;
            goto L1db8c14;
        }
        r[2].ud[0] = 0x1dc0000;
        r[6].ud[0] = 0x1dc5070;
        r[2].ud[0] = 0x1dd0000;
        r[5].ud[0] = 0x1dd5b80;
        r[4].ud[0] = 0x1050;
    L1db8c4c:
        r[3].ud[0] = sx(word(call, r[6].uw[0]));
        r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x4));
        r[6].ud[0] = sx(r[6].uw[0] + 0x8);
        r[4].ud[0] = sx(r[4].uw[0] - 0x1);
        word(call, r[5].uw[0]) = r[3].uw[0];
        word(call, r[5].uw[0] + 0x4) = r[2].uw[0];
        r[5].ud[0] = sx(r[5].uw[0] + 0x8);
        if (sd(r[4].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x1db8c4c))
                return;
            goto L1db8c4c;
        }
        r[2].ud[0] = 0x1dd0000;
        r[6].ud[0] = 0x1dcd2f0;
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddde00;
        r[4].ud[0] = 0xc8;
    L1db8c84:
        r[3].ud[0] = sx(word(call, r[6].uw[0]));
        r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x4));
        r[6].ud[0] = sx(r[6].uw[0] + 0x8);
        r[4].ud[0] = sx(r[4].uw[0] - 0x1);
        word(call, r[5].uw[0]) = r[3].uw[0];
        word(call, r[5].uw[0] + 0x4) = r[2].uw[0];
        r[5].ud[0] = sx(r[5].uw[0] + 0x8);
        if (sd(r[4].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x1db8c84))
                return;
            goto L1db8c84;
        }
        r[2].ud[0] = 0x1dd0000;
        r[6].ud[0] = 0x1dcd930;
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dde440;
        r[4].ud[0] = 0x1e0;
    L1db8cbc:
        r[3].ud[0] = sx(word(call, r[6].uw[0]));
        r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x4));
        r[6].ud[0] = sx(r[6].uw[0] + 0x8);
        r[4].ud[0] = sx(r[4].uw[0] - 0x1);
        word(call, r[5].uw[0]) = r[3].uw[0];
        word(call, r[5].uw[0] + 0x4) = r[2].uw[0];
        r[5].ud[0] = sx(r[5].uw[0] + 0x8);
        if (sd(r[4].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x1db8cbc))
                return;
            goto L1db8cbc;
        }
        r[2].ud[0] = 0x1dd0000;
        r[6].ud[0] = 0x1dce830;
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddf340;
        r[4].ud[0] = 0x320;
    L1db8cf4:
        r[3].ud[0] = sx(word(call, r[6].uw[0]));
        r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x4));
        r[6].ud[0] = sx(r[6].uw[0] + 0x8);
        r[4].ud[0] = sx(r[4].uw[0] - 0x1);
        word(call, r[5].uw[0]) = r[3].uw[0];
        word(call, r[5].uw[0] + 0x4) = r[2].uw[0];
        r[5].ud[0] = sx(r[5].uw[0] + 0x8);
        if (sd(r[4].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x1db8cf4))
                return;
            goto L1db8cf4;
        }
        r[2].ud[0] = 0x1dd0000;
        r[6].ud[0] = 0x1dd0130;
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0c40;
        r[4].ud[0] = 0x20;
    L1db8d2c:
        r[3].ud[0] = sx(word(call, r[6].uw[0]));
        r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x4));
        r[6].ud[0] = sx(r[6].uw[0] + 0x8);
        r[4].ud[0] = sx(r[4].uw[0] - 0x1);
        word(call, r[5].uw[0]) = r[3].uw[0];
        word(call, r[5].uw[0] + 0x4) = r[2].uw[0];
        r[5].ud[0] = sx(r[5].uw[0] + 0x8);
        if (sd(r[4].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x1db8d2c))
                return;
            goto L1db8d2c;
        }
        r[1].ud[0] = 0x1dd0000;
        r[2].ud[0] = sx(mainDungeonMap(call.ram).roomCount);
        r[1].ud[0] = 0x1de0000;
        uraDungeonMap(call.ram).roomCount = r[2].uw[0];
        r[2].ud[0] = 0x1dd0000;
        r[6].ud[0] = 0x1dd0240;
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0d50;
        r[4].ud[0] = 0xc0;
    L1db8d74:
        r[3].ud[0] = sx(word(call, r[6].uw[0]));
        r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x4));
        r[6].ud[0] = sx(r[6].uw[0] + 0x8);
        r[4].ud[0] = sx(r[4].uw[0] - 0x1);
        word(call, r[5].uw[0]) = r[3].uw[0];
        word(call, r[5].uw[0] + 0x4) = r[2].uw[0];
        r[5].ud[0] = sx(r[5].uw[0] + 0x8);
        if (sd(r[4].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x1db8d74))
                return;
            goto L1db8d74;
        }
        r[1].ud[0] = 0x1dd0000;
        r[2].ud[0] = sx(mainDungeonMap(call.ram).treasureBoxCount);
        r[1].ud[0] = 0x1de0000;
        uraDungeonMap(call.ram).treasureBoxCount = r[2].uw[0];
        r[1].ud[0] = 0x1dd0000;
        r[2].ud[0] = sx(mainDungeonMap(call.ram).treasureBoxTop0);
        r[1].ud[0] = 0x1de0000;
        uraDungeonMap(call.ram).treasureBoxTop0 = r[2].uw[0];
        r[1].ud[0] = 0x1dd0000;
        r[2].ud[0] = sx(mainDungeonMap(call.ram).treasureBoxModel0);
        r[1].ud[0] = 0x1de0000;
        uraDungeonMap(call.ram).treasureBoxModel0 = r[2].uw[0];
        r[1].ud[0] = 0x1dd0000;
        r[2].ud[0] = sx(mainDungeonMap(call.ram).treasureBoxCollision);
        r[1].ud[0] = 0x1de0000;
        uraDungeonMap(call.ram).treasureBoxCollision = r[2].uw[0];
        r[1].ud[0] = 0x1dd0000;
        r[2].ud[0] = sx(mainDungeonMap(call.ram).treasureBoxTop1);
        r[1].ud[0] = 0x1de0000;
        uraDungeonMap(call.ram).treasureBoxTop1 = r[2].uw[0];
        r[1].ud[0] = 0x1dd0000;
        r[2].ud[0] = sx(mainDungeonMap(call.ram).treasureBoxModel1);
        r[1].ud[0] = 0x1de0000;
        uraDungeonMap(call.ram).treasureBoxModel1 = r[2].uw[0];
        r[1].ud[0] = 0x1dd0000;
        r[2].ud[0] = sx(mainDungeonMap(call.ram).treasureBoxCollision1);
        r[1].ud[0] = 0x1de0000;
        uraDungeonMap(call.ram).treasureBoxCollision1 = r[2].uw[0];
        r[1].ud[0] = 0x1dd0000;
        r[2].ud[0] = sx(mainDungeonMap(call.ram).nearWaterModel);
        r[1].ud[0] = 0x1de0000;
        uraDungeonMap(call.ram).nearWaterModel = r[2].uw[0];
        r[2].ud[0] = 0x1dd0000;
        r[6].ud[0] = 0x1dd0860;
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de1370;
        r[4].ud[0] = 0x20;
    L1db8e2c:
        r[3].ud[0] = sx(word(call, r[6].uw[0]));
        r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x4));
        r[6].ud[0] = sx(r[6].uw[0] + 0x8);
        r[4].ud[0] = sx(r[4].uw[0] - 0x1);
        word(call, r[5].uw[0]) = r[3].uw[0];
        word(call, r[5].uw[0] + 0x4) = r[2].uw[0];
        r[5].ud[0] = sx(r[5].uw[0] + 0x8);
        if (sd(r[4].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x1db8e2c))
                return;
            goto L1db8e2c;
        }
        r[1].ud[0] = 0x1dd0000;
        r[2].ud[0] = sx(mainDungeonMap(call.ram).atlaBallCount);
        r[1].ud[0] = 0x1de0000;
        uraDungeonMap(call.ram).atlaBallCount = r[2].uw[0];
        r[1].ud[0] = 0x1dd0000;
        r[2].ud[0] = sx(mainDungeonMap(call.ram).atlaBallModel);
        r[1].ud[0] = 0x1de0000;
        uraDungeonMap(call.ram).atlaBallModel = r[2].uw[0];
        r[1].ud[0] = 0x1dd0000;
        r[2].ud[0] = sx(mainDungeonMap(call.ram).atlaBallCollision);
        r[1].ud[0] = 0x1de0000;
        uraDungeonMap(call.ram).atlaBallCollision = r[2].uw[0];
        r[2].ud[0] = 0x1dd0000;
        r[6].ud[0] = 0x1dd096c;
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de147c;
        r[4].ud[0] = 0xc;
    L1db8e94:
        r[3].ud[0] = sx(word(call, r[6].uw[0]));
        r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x4));
        r[6].ud[0] = sx(r[6].uw[0] + 0x8);
        r[4].ud[0] = sx(r[4].uw[0] - 0x1);
        word(call, r[5].uw[0]) = r[3].uw[0];
        word(call, r[5].uw[0] + 0x4) = r[2].uw[0];
        r[5].ud[0] = sx(r[5].uw[0] + 0x8);
        if (sd(r[4].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x1db8e94))
                return;
            goto L1db8e94;
        }
        r[1].ud[0] = 0x1dd0000;
        r[2].ud[0] = sx(mainDungeonMap(call.ram).mapNumber);
        r[1].ud[0] = 0x1de0000;
        uraDungeonMap(call.ram).mapNumber = r[2].uw[0];
        r[2].ud[0] = 0x1de0000;
        r[4].ud[0] = 0x1de14e0;
        r[2].ud[0] = 0x1dd0000;
        r[5].ud[0] = 0x1dd09d0;
        if (call.callGuest(8, 0x142c90, 0x1db8ee0)) // MAP_NPC_MODEL::__as
            return;
    L1db8ee0:
        r[2].ud[0] = 0x1de0000;
        r[4].ud[0] = 0x1de2810;
        r[2].ud[0] = 0x1dd0000;
        r[5].ud[0] = 0x1dd1d00;
        if (call.callGuest(8, 0x142c90, 0x1db8ef8)) // MAP_NPC_MODEL::__as
            return;
    L1db8ef8:
        r[2].ud[0] = 0x1de0000;
        r[4].ud[0] = 0x1de3b40;
        r[2].ud[0] = 0x1dd0000;
        r[5].ud[0] = 0x1dd3030;
        if (call.callGuest(8, 0x142c90, 0x1db8f10)) // MAP_NPC_MODEL::__as
            return;
    L1db8f10:
        r[2].ud[0] = 0x1de0000;
        r[4].ud[0] = 0x1de4e70;
        r[2].ud[0] = 0x1dd0000;
        r[5].ud[0] = 0x1dd4360;
        if (call.callGuest(8, 0x142c90, 0x1db8f28)) // MAP_NPC_MODEL::__as
            return;
    L1db8f28:
        r[2].ud[0] = 0x1dd0000;
        r[6].ud[0] = 0x1dd5690;
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de61a0;
        r[4].ud[0] = 0xc;
    L1db8f3c:
        r[3].ud[0] = sx(word(call, r[6].uw[0]));
        r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x4));
        r[6].ud[0] = sx(r[6].uw[0] + 0x8);
        r[4].ud[0] = sx(r[4].uw[0] - 0x1);
        word(call, r[5].uw[0]) = r[3].uw[0];
        word(call, r[5].uw[0] + 0x4) = r[2].uw[0];
        r[5].ud[0] = sx(r[5].uw[0] + 0x8);
        if (sd(r[4].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x1db8f3c))
                return;
            goto L1db8f3c;
        }
        r[2].ud[0] = 0x1df0000;
        r[6].ud[0] = 0x1df36b0;
        r[2].ud[0] = 0x1df0000;
        r[5].ud[0] = 0x1df5eb0;
        r[4].ud[0] = 0x140;
    L1db8f74:
        lq(call.ram, r[6].uw[0], &r[3]);
        lq(call.ram, (r[6].uw[0] + 0x10), &r[2]);
        r[6].ud[0] = sx(r[6].uw[0] + 0x20);
        r[4].ud[0] = sx(r[4].uw[0] - 0x1);
        sq(call.ram, r[5].uw[0], &r[3]);
        sq(call.ram, (r[5].uw[0] + 0x10), &r[2]);
        r[5].ud[0] = sx(r[5].uw[0] + 0x20);
        if (sd(r[4].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x1db8f74))
                return;
            goto L1db8f74;
        }
        r[4] = {};
        goto L1db8fd0;
    L1db8fa4:
        r[3].ud[0] = sx(r[4].uw[0] << 6);
        r[2].ud[0] = 0x1df0000;
        r[2].ud[0] = 0x1df5eb0;
        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        word(call, r[3].uw[0] + 0x1000) = 0;
        word(call, r[3].uw[0] + 0x1034) = 0;
        word(call, r[3].uw[0] + 0x1038) = 0;
        word(call, r[3].uw[0] + 0x1030) = 0;
        r[2].ud[0] = sx(0xffffffff);
        word(call, r[3].uw[0] + 0x103c) = r[2].uw[0];
        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
    L1db8fd0:
        r[2].ud[0] = sd(r[4].ud[0]) < 96 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1db8fa4))
                return;
            goto L1db8fa4;
        }
        r[2] = {};
        goto L1db901c;
    L1db8fe8:
        r[4].ud[0] = sx(0xffffffff);
        r[3].ud[0] = sx(r[2].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[5].ud[0] = sx(r[3].uw[0] << 4);
        r[3].ud[0] = 0x1de0000;
        r[3].ud[0] = 0x1dde448;
        r[3].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
        word(call, r[3].uw[0]) = r[4].uw[0];
        r[3].ud[0] = 0x1de0000;
        r[3].ud[0] = 0x1dde46c;
        r[3].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
        word(call, r[3].uw[0]) = 0;
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
    L1db901c:
        r[3].ud[0] = sd(r[2].ud[0]) < 48 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1db8fe8))
                return;
            goto L1db8fe8;
        }
        r[2] = {};
        goto L1db906c;
    L1db9034:
        r[4].ud[0] = sx(r[2].uw[0] << 6);
        r[3].ud[0] = 0x1de0000;
        r[3].ud[0] = 0x1de0d50;
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        word(call, r[3].uw[0]) = 0;
        r[3].ud[0] = 0x1de0000;
        r[3].ud[0] = 0x1de0d7c;
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        word(call, r[3].uw[0]) = 0;
        r[3].ud[0] = 0x1de0000;
        r[3].ud[0] = 0x1de0d80;
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        word(call, r[3].uw[0]) = 0;
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
    L1db906c:
        r[3].ud[0] = sd(r[2].ud[0]) < 24 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1db9034))
                return;
            goto L1db9034;
        }
        r[1].ud[0] = 0x1de0000;
        uraDungeonMap(call.ram).treasureBoxCount = 0;
        r[2] = {};
        goto L1db90a4;
    L1db908c:
        r[4].ud[0] = sx(r[2].uw[0] << 5);
        r[3].ud[0] = 0x1de0000;
        r[3].ud[0] = 0x1de1384;
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        word(call, r[3].uw[0]) = 0;
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
    L1db90a4:
        r[3].ud[0] = sd(r[2].ud[0]) < 8 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1db908c))
                return;
            goto L1db908c;
        }
        r[1].ud[0] = 0x1de0000;
        uraDungeonMap(call.ram).atlaBallCount = 0;
        r[2] = {};
        goto L1db90e4;
    L1db90c4:
        r[3].ud[0] = sx(r[2].uw[0] << 1);
        r[3].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[4].ud[0] = sx(r[3].uw[0] << 3);
        r[3].ud[0] = 0x1de0000;
        r[3].ud[0] = 0x1de148c;
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        word(call, r[3].uw[0]) = 0;
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
    L1db90e4:
        r[3].ud[0] = sd(r[2].ud[0]) < 4 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1db90c4))
                return;
            goto L1db90c4;
        }
        r[2].ud[0] = 0x1dd0000;
        r[4].ud[0] = 0x1dd56f0;
        r[5].ud[0] = 6;
        r[6] = {};
        if (call.callGuest(8, 0x1cb670, 0x1db9108)) // CDungeonMap::buildRandomMap
            return;
    L1db9108:
        r[1].ud[0] = 0x1de0000;
        r[6].ud[0] = sx(uraDungeonMap(call.ram).mapNumber);
        r[2].ud[0] = sx(world().dunStatus);
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, floor, call.ram, r[2].uw[0])));
        r[2].ud[0] = 0x1dd0000;
        r[4].ud[0] = 0x1dd56f0;
        r[7] = {};
        if (call.callGuest(8, 0x1c8540, 0x1db912c)) // CDungeonMap::buildEventData
            return;
    L1db912c:
        r[2].ud[0] = 0x1dd0000;
        r[4].ud[0] = 0x1dd56f0;
        if (call.callGuest(8, 0x1c3c00, 0x1db913c)) // CDungeonMap::FlushCheckMask
            return;
    L1db913c:
        r[1].ud[0] = 0x1de0000;
        r[5].ud[0] = sx(uraDungeonMap(call.ram).mapNumber);
        r[2].ud[0] = 0x1dd0000;
        r[4].ud[0] = 0x1dd56f0;
        if (call.callGuest(8, 0x1c24c0, 0x1db9154)) // CDungeonMap::DrawMapCalc
            return;
    L1db9154:
        r[1].ud[0] = 0x1de0000;
        r[6].ud[0] = sx(uraDungeonMap(call.ram).mapNumber);
        r[2].ud[0] = 0x1df0000;
        r[4].ud[0] = 0x1df5eb0;
        r[2].ud[0] = 0x1dd0000;
        r[5].ud[0] = 0x1dd56f0;
        if (call.callGuest(8, 0x1ccf40, 0x1db9174)) // CDungeonEventMan::SetupEvent
            return;
    L1db9174:
        r[2].ud[0] = 0x1dc0000;
        r[2].ud[0] = 0x1dc4be0;
        world().nowDngMap = r[2].uw[0];
        r[2].ud[0] = 0x1df0000;
        r[2].ud[0] = 0x1df36b0;
        world().dunEventMan = r[2].uw[0];
        r[4].ud[0] = sx(world().dunStatus);
        if (call.callGuest(8, 0x1bdb20, 0x1db9198)) // CUserStatus::ClearEventFlag
            return;
    L1db9198:
        world().btUraDungeon = 0;
        world().dunMapReady = 0;
        world().equipMasuisyou = 0;
        call.close(0x10, saves);
    }
    DC_OVERLAY_RESUMES(dun, 0x1db8790, 0x1db87bc, 0x1db87cc, 0x1db880c, 0x1db8854, 0x1db88a8, 0x1db88e4, 0x1db8920,
                            0x1db897c, 0x1db89ec, 0x1db8a10, 0x1db8a1c, 0x1db8a34, 0x1db8a50, 0x1db8a9c, 0x1db8ad4,
                            0x1db8b08, 0x1db8b4c, 0x1db8b84, 0x1db8c14, 0x1db8c4c, 0x1db8c84, 0x1db8cbc, 0x1db8cf4,
                            0x1db8d2c, 0x1db8d74, 0x1db8e2c, 0x1db8e94, 0x1db8ee0, 0x1db8ef8, 0x1db8f10, 0x1db8f28,
                            0x1db8f3c, 0x1db8f74, 0x1db8fa4, 0x1db8fe8, 0x1db9034, 0x1db908c, 0x1db90c4, 0x1db9108,
                            0x1db912c, 0x1db913c, 0x1db9154, 0x1db9174, 0x1db9198);

    // void BtCleatFreeMap(): a fixed (free) floor built.
    DC_OVERLAY_ROUTINE(dun, 0x1db91c0, "BtCleatFreeMap__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1db91ec: goto L1db91ec;
        case 0x1db91fc: goto L1db91fc;
        case 0x1db9214: goto L1db9214;
        case 0x1db9234: goto L1db9234;
        case 0x1db9244: goto L1db9244;
        case 0x1db92ac: goto L1db92ac;
        default: break;
        }
        call.open(0x10, saves);
        r[1].ud[0] = 0x1dd0000;
        r[6].ud[0] = sx(mainDungeonMap(call.ram).mapNumber);
        r[2].ud[0] = sx(world().dunStatus);
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, floor, call.ram, r[2].uw[0])));
        r[2].ud[0] = 0x1dc0000;
        r[4].ud[0] = 0x1dc4be0;
        r[7].ud[0] = 1;
        if (call.callGuest(8, 0x1c8540, 0x1db91ec)) // CDungeonMap::buildEventData
            return;
    L1db91ec:
        r[2].ud[0] = 0x1dc0000;
        r[4].ud[0] = 0x1dc4be0;
        if (call.callGuest(8, 0x1c3c00, 0x1db91fc)) // CDungeonMap::FlushCheckMask
            return;
    L1db91fc:
        r[1].ud[0] = 0x1dd0000;
        r[5].ud[0] = sx(mainDungeonMap(call.ram).mapNumber);
        r[2].ud[0] = 0x1dc0000;
        r[4].ud[0] = 0x1dc4be0;
        if (call.callGuest(8, 0x1c24c0, 0x1db9214)) // CDungeonMap::DrawMapCalc
            return;
    L1db9214:
        r[1].ud[0] = 0x1dd0000;
        r[6].ud[0] = sx(mainDungeonMap(call.ram).mapNumber);
        r[2].ud[0] = 0x1df0000;
        r[4].ud[0] = 0x1df36b0;
        r[2].ud[0] = 0x1dc0000;
        r[5].ud[0] = 0x1dc4be0;
        if (call.callGuest(8, 0x1ccf40, 0x1db9234)) // CDungeonEventMan::SetupEvent
            return;
    L1db9234:
        r[5].ud[0] = sx(w.dunFreeMapTexture);
        r[4] = {};
        goto L1db9280;
    L1db9244:
        r[3].ud[0] = sx(0xffffffff);
        r[6].ud[0] = sx(r[4].uw[0] << 2);
        r[2].ud[0] = 0x1ea0000;
        r[2].ud[0] = 0x1ea7950;
        r[2].ud[0] = sx(r[2].uw[0] + r[6].uw[0]);
        word(call, r[2].uw[0]) = r[3].uw[0];
        r[2].ud[0] = 0x1ea0000;
        r[2].ud[0] = 0x1ea7b54;
        r[2].ud[0] = sx(r[2].uw[0] + r[6].uw[0]);
        word(call, r[2].uw[0]) = r[3].uw[0];
        r[2].ud[0] = 0x1ea0000;
        r[2].ud[0] = 0x1ea7bd4;
        r[2].ud[0] = sx(r[2].uw[0] + r[6].uw[0]);
        word(call, r[2].uw[0]) = 0;
        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
    L1db9280:
        r[2].ud[0] = sd(r[4].ud[0]) < 32 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1db9244))
                return;
            goto L1db9244;
        }
        r[1].ud[0] = 0x1ea0000;
        mainRandomItem(call.ram).freeMapTexture = r[5].uw[0];
        r[2].ud[0] = 0x1ea0000;
        r[2].ud[0] = 0x1ea76c0;
        world().dunRandomItem = r[2].uw[0];
        r[4].ud[0] = sx(world().dunStatus);
        if (call.callGuest(8, 0x1bdb20, 0x1db92ac)) // CUserStatus::ClearEventFlag
            return;
    L1db92ac:
        world().btUraDungeon = 0;
        r[3].ud[0] = 0x1dc0000;
        r[3].ud[0] = 0x1dc4be0;
        world().nowDngMap = r[3].uw[0];
        r[3].ud[0] = 0x1df0000;
        r[3].ud[0] = 0x1df36b0;
        world().dunEventMan = r[3].uw[0];
        world().dunMapReady = 0;
        world().equipMasuisyou = 0;
        call.close(0x10, saves);
    }
    DC_OVERLAY_RESUMES(dun, 0x1db91c0, 0x1db91ec, 0x1db91fc, 0x1db9214, 0x1db9234, 0x1db9244, 0x1db92ac);

    // void LoadBaseTexture(): the dungeon's base textures loaded (by dunNumber).
    DC_OVERLAY_ROUTINE(dun, 0x1dabd80, "LoadBaseTexture__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1dabdb4: goto L1dabdb4;
        case 0x1dabdcc: goto L1dabdcc;
        case 0x1dabdd4: goto L1dabdd4;
        case 0x1dabe14: goto L1dabe14;
        case 0x1dabe44: goto L1dabe44;
        case 0x1dabe50: goto L1dabe50;
        case 0x1dabde0: goto L1dabde0;
        case 0x1dabeb0: goto L1dabeb0;
        default: break;
        }
        call.open(0x4d0, saves);
        r[2].ud[0] = sx(w.dunNumber);
        r[6].ud[0] = sx(r[2].uw[0] + 0x1);
        r[1].ud[0] = 0x1dc0000;
        r[4].ud[0] = sx(baseTexData(call.ram).name2);
        r[2].ud[0] = 0x1dc0000;
        r[5].ud[0] = 0x1dc2be0;
        if (call.callGuest(8, 0x105058, 0x1dabdb4)) // sprintf
            return;
    L1dabdb4:
        r[5].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1dc0000;
        r[4].ud[0] = 0x1dc2bf0;
        r[6] = {};
        if (call.callGuest(8, 0x13f360, 0x1dabdcc)) // LoadFile
            return;
    L1dabdcc:
        if (call.callGuest(8, 0x153f70, 0x1dabdd4)) // wait_now_loading_vsync
            return;
    L1dabdd4:
        r[16] = {};
        goto L1dabe6c;
    L1dabde0:
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[17].uw[0])));
        r[2].ud[0] = 0x23;
        if (r[3].ud[0] == r[2].ud[0])
        {
            r[2].ud[0] = sx(r[18].uw[0] + call.sp());
            word(call, r[2].uw[0] + 0x40) = r[17].uw[0];
        }
        else
        {
            r[4].ud[0] = sx(world().readBuffer);
            r[5] = r[17];
            r[6].ud[0] = sx(call.sp() + 0x4cc);
            if (call.callGuest(8, 0x13f720, 0x1dabe14)) // GetPackFile
                return;
        L1dabe14:
            if (r[2].ud[0] != 0)
            {
                r[3].ud[0] = sx(r[18].uw[0] + call.sp());
                word(call, r[3].uw[0] + 0x40) = r[2].uw[0];
                goto L1dabe50;
            }
            r[2].ud[0] = 0x1dc0000;
            r[4].ud[0] = 0x1dc2c10;
            r[5] = r[16];
            r[6] = r[17];
            if (call.callGuest(8, 0x104698, 0x1dabe44)) // printf
                return;
        L1dabe44:
            r[4].ud[0] = sx(0xffffffff);
            if (call.callGuest(8, 0x101770, 0x1dabe50)) // exit
                return;
        }
    L1dabe50:
        r[2].ud[0] = 0x1dc0000;
        r[2].ud[0] = 0x1dc2584;
        r[2].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
        r[3].ud[0] = sx(word(call, r[2].uw[0]));
        r[2].ud[0] = sx(r[18].uw[0] + call.sp());
        word(call, r[2].uw[0] + 0x44) = r[3].uw[0];
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1dabe6c:
        r[2].ud[0] = sx(r[16].uw[0] << 1);
        r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        r[18].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = 0x1dc0000;
        r[2].ud[0] = 0x1dc2580;
        r[2].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
        r[17].ud[0] = sx(word(call, r[2].uw[0]));
        if (r[17].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dabde0))
                return;
            goto L1dabde0;
        }
        r[2].ud[0] = sx(r[18].uw[0] + call.sp());
        word(call, r[2].uw[0] + 0x40) = 0;
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = sx(0xffffffff);
        r[6].ud[0] = sx(call.sp() + 0x40);
        if (call.callGuest(8, 0x133f20, 0x1dabeb0)) // CTextureManager::LoadTextureBlock
            return;
    L1dabeb0:
        call.close(0x4d0, saves);
    }
    DC_OVERLAY_RESUMES(dun, 0x1dabd80, 0x1dabdb4, 0x1dabdcc, 0x1dabdd4, 0x1dabe14, 0x1dabe44, 0x1dabe50, 0x1dabde0,
                            0x1dabeb0);
    DC_OVERLAY_WAITS(dun, 0x1dabd80);

    // void BtArrengeMonstor(): the floor's monsters arranged (the back dungeon's).
    DC_OVERLAY_ROUTINE(dun, 0x1db92e0, "BtArrengeMonstor__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1db92f8: goto L1db92f8;
        case 0x1db9318: goto L1db9318;
        default: break;
        }
        call.open(0x10, saves);
        r[4].ud[0] = sx(world().nowMonstorUnit);
        r[5].ud[0] = sx(w.btUraDungeon);
        if (call.callGuest(8, 0x1df9f0, 0x1db92f8)) // CMonstorUnit::CleanViewMonstor
            return;
    L1db92f8:
        r[4].ud[0] = sx(world().nowMonstorUnit);
        r[2].ud[0] = 0x1dc0000;
        r[5].ud[0] = 0x1dc4be0;
        r[6].ud[0] = 0xf;
        r[7].ud[0] = sx(0xffffffff);
        r[8] = {};
        if (call.callGuest(8, 0x1d7fc0, 0x1db9318)) // CMonstorUnit::ArrangementPos
            return;
    L1db9318:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_OVERLAY_RESUMES(dun, 0x1db92e0, 0x1db92f8, 0x1db9318);

    // void LoaderInit(): the dungeon's loader set up (its read buffer).
    DC_OVERLAY_ROUTINE(dun, 0x1dc1420, "LoaderInit__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1dc1430: goto L1dc1430;
        case 0x1dc1458: goto L1dc1458;
        case 0x1dc146c: goto L1dc146c;
        case 0x1dc1484: goto L1dc1484;
        case 0x1dc149c: goto L1dc149c;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x125bc0, 0x1dc1430)) // BufferAllClear
            return;
    L1dc1430:
        r[2].ud[0] = 0x42c00000;
        f[13] = r[2].uw[0];
        r[2].ud[0] = 0x41400000;
        f[14] = r[2].uw[0];
        r[2].ud[0] = 0x43000000;
        f[15] = r[2].uw[0];
        r[2].ud[0] = 0x42000000;
        f[12] = r[2].uw[0];
        if (call.callGuest(8, 0x12e090, 0x1dc1458)) // MGSetBGColor
            return;
    L1dc1458:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = 0x3fe0;
        if (call.callGuest(8, 0x130fc0, 0x1dc146c)) // CTextureManager::Initialize
            return;
    L1dc146c:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[2].ud[0] = 0x1dc0000;
        r[5].ud[0] = 0x1dc26a0;
        if (call.callGuest(8, 0x134260, 0x1dc1484)) // CTextureManager::EnterTextureFile
            return;
    L1dc1484:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = sx(0xffffffff);
        r[6].ud[0] = sx(w.readBuffer);
        if (call.callGuest(8, 0x133d30, 0x1dc149c)) // CTextureManager::LoadTextureBlock
            return;
    L1dc149c:
        r[3].ud[0] = 0x1dc0000;
        r[3].ud[0] = 0x1dc2e68;
        r[1].ud[0] = 0x1f00000;
        dunLoaderFont(call.ram).texName = r[3].uw[0];
        r[3].ud[0] = 0x20;
        r[1].ud[0] = 0x1f00000;
        dunLoaderFont(call.ram).x = r[3].uw[0];
        r[3].ud[0] = 0x10;
        r[1].ud[0] = 0x1f00000;
        dunLoaderFont(call.ram).y = r[3].uw[0];
        r[3].ud[0] = 0x100;
        r[1].ud[0] = 0x1f00000;
        dunLoaderFont(call.ram).boxW = r[3].uw[0];
        r[3].ud[0] = 0xe0;
        r[1].ud[0] = 0x1f00000;
        dunLoaderFont(call.ram).boxH = r[3].uw[0];
        r[3].ud[0] = 0x60;
        r[1].ud[0] = 0x1f00000;
        dunLoaderFont(call.ram).texAlpha = r[3].uw[0];
        r[3].ud[0] = 1;
        r[1].ud[0] = 0x1d40000;
        edEventInfo(call.ram).mapJumpBgmPlay = r[3].uw[0];
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_OVERLAY_RESUMES(dun, 0x1dc1420, 0x1dc1430, 0x1dc1458, 0x1dc146c, 0x1dc1484, 0x1dc149c);

    // LoadTempTexture(char **, int, char *): it calls LoadFile, wait_now_loading_vsync,
    // CTextureManager::DeleteTextureBlock, CTextureManager::LoadTextureBlockEX.
    DC_OVERLAY_ROUTINE(dun, 0x1dabed0, "LoadTempTexture__FPPciPc", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1dabf08: goto L1dabf08;
        case 0x1dabf4c: goto L1dabf4c;
        case 0x1dabf54: goto L1dabf54;
        case 0x1dabf3c: goto L1dabf3c;
        case 0x1dabfb0: goto L1dabfb0;
        case 0x1dabfc8: goto L1dabfc8;
        default: break;
        }
        call.open(0xc0, saves);
        r[20] = r[4];
        r[19] = r[5];
        r[18] = r[6];
        r[2].ud[0] = 0x1dc0000;
        r[5].ud[0] = 0x1dc26d0;
        r[4].ud[0] = sx(call.sp() + 0x60);
        r[3].ud[0] = 5;
    L1dabf08:
        lq(call.ram, r[5].uw[0], &r[2]);
        r[5].ud[0] = sx(r[5].uw[0] + 0x10);
        r[3].ud[0] = sx(r[3].uw[0] - 0x1);
        sq(call.ram, r[4].uw[0], &r[2]);
        r[4].ud[0] = sx(r[4].uw[0] + 0x10);
        if (sd(r[3].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x1dabf08))
                return;
            goto L1dabf08;
        }
        f[2] = word(call, r[5].uw[0]);
        word(call, r[4].uw[0]) = f[2];
        r[16] = {};
        r[17] = {};
        goto L1dabf88;
    L1dabf3c:
        r[5] = r[18];
        r[6].ud[0] = sx(call.sp() + 0xbc);
        if (call.callGuest(8, 0x13f360, 0x1dabf4c)) // LoadFile
            return;
    L1dabf4c:
        if (call.callGuest(8, 0x153f70, 0x1dabf54)) // wait_now_loading_vsync
            return;
    L1dabf54:
        r[3].ud[0] = sx(word(call, call.sp() + 0xbc));
        r[17].ud[0] = sx(r[17].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[16].uw[0] << 1);
        r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
        word(call, r[2].uw[0] + 0x64) = r[19].uw[0];
        word(call, r[2].uw[0] + 0x60) = r[18].uw[0];
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[3].uw[0]) >> 6));
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        r[2].ud[0] = sx(r[2].uw[0] << 6);
        r[18].ud[0] = sx(r[18].uw[0] + r[2].uw[0]);
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1dabf88:
        r[2].ud[0] = sx(r[16].uw[0] << 2);
        r[2].ud[0] = sx(r[20].uw[0] + r[2].uw[0]);
        r[4].ud[0] = sx(word(call, r[2].uw[0]));
        if (r[4].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dabf3c))
                return;
            goto L1dabf3c;
        }
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5] = r[19];
        if (call.callGuest(8, 0x133700, 0x1dabfb0)) // CTextureManager::DeleteTextureBlock
            return;
    L1dabfb0:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5] = r[19];
        r[6].ud[0] = sx(call.sp() + 0x60);
        if (call.callGuest(8, 0x1340c0, 0x1dabfc8)) // CTextureManager::LoadTextureBlockEX
            return;
    L1dabfc8:
        r[2] = r[17];
        goto out;
    out:
        call.close(0xc0, saves);
    }
    DC_OVERLAY_RESUMES(dun, 0x1dabed0, 0x1dabf08, 0x1dabf4c, 0x1dabf54, 0x1dabf3c, 0x1dabfb0, 0x1dabfc8);
    DC_OVERLAY_WAITS(dun, 0x1dabed0);

    // SetTempTexture(int, char *): it calls CTextureManager::DeleteTextureBlock, CTextureManager::LoadTextureBlockEX.
    DC_OVERLAY_ROUTINE(dun, 0x1dabff0, "SetTempTexture__FiPc", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1dac038: goto L1dac038;
        case 0x1dac050: goto L1dac050;
        default: break;
        }
        call.open(0x40, saves);
        r[16] = r[4];
        r[2].ud[0] = 0x1dc0000;
        r[2].ud[0] = 0x1dc2730;
        r[4].ud[0] = sx(call.sp() + 0x20);
        lq(call.ram, r[2].uw[0], &r[3]);
        r[2].ud[0] = tempTextureList(call.ram).dword10;
        sq(call.ram, r[4].uw[0], &r[3]);
        dword(call, r[4].uw[0] + 0x10) = r[2].ud[0];
        word(call, call.sp() + 0x24) = r[16].uw[0];
        word(call, call.sp() + 0x20) = r[5].uw[0];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5] = r[16];
        if (call.callGuest(8, 0x133700, 0x1dac038)) // CTextureManager::DeleteTextureBlock
            return;
    L1dac038:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5] = r[16];
        r[6].ud[0] = sx(call.sp() + 0x20);
        if (call.callGuest(8, 0x1340c0, 0x1dac050)) // CTextureManager::LoadTextureBlockEX
            return;
    L1dac050:
        goto out;
    out:
        call.close(0x40, saves);
    }
    DC_OVERLAY_RESUMES(dun, 0x1dabff0, 0x1dac038, 0x1dac050);

    // MemoryMapDump(): it calls printf, CTextureManager::print_buff_info.
    DC_OVERLAY_ROUTINE(dun, 0x1dac070, "MemoryMapDump__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1dac094: goto L1dac094;
        case 0x1dac0b0: goto L1dac0b0;
        case 0x1dac0d0: goto L1dac0d0;
        case 0x1dac0ec: goto L1dac0ec;
        case 0x1dac10c: goto L1dac10c;
        case 0x1dac12c: goto L1dac12c;
        case 0x1dac148: goto L1dac148;
        case 0x1dac164: goto L1dac164;
        case 0x1dac180: goto L1dac180;
        case 0x1dac19c: goto L1dac19c;
        case 0x1dac1ac: goto L1dac1ac;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = 0x1dc0000;
        r[4].ud[0] = 0x1dc2c40;
        r[1].ud[0] = 0x1f00000;
        r[5].ud[0] = sx(mainModelBuffer(call.ram).used);
        r[6].ud[0] = 0x9470;
        if (call.callGuest(8, 0x104698, 0x1dac094)) // printf
            return;
    L1dac094:
        r[2].ud[0] = 0x1dc0000;
        r[4].ud[0] = 0x1dc2c60;
        r[1].ud[0] = 0x2b0000;
        r[5].ud[0] = sx(motionData(call.ram).used);
        r[6].ud[0] = 0x2710;
        if (call.callGuest(8, 0x104698, 0x1dac0b0)) // printf
            return;
    L1dac0b0:
        r[2].ud[0] = 0x1dc0000;
        r[4].ud[0] = 0x1dc2c80;
        r[1].ud[0] = 0x1f00000;
        r[5].ud[0] = sx(charaModelBuffer(call.ram).used);
        r[2].ud[0] = 0x30000;
        r[6].ud[0] = r[2].ud[0] | 0x3450;
        if (call.callGuest(8, 0x104698, 0x1dac0d0)) // printf
            return;
    L1dac0d0:
        r[2].ud[0] = 0x1dc0000;
        r[4].ud[0] = 0x1dc2ca0;
        r[1].ud[0] = 0x1f00000;
        r[5].ud[0] = sx(masekiModelBuffer(call.ram).used);
        r[6].ud[0] = 0xfde8;
        if (call.callGuest(8, 0x104698, 0x1dac0ec)) // printf
            return;
    L1dac0ec:
        r[2].ud[0] = 0x1dc0000;
        r[4].ud[0] = 0x1dc2cc0;
        r[1].ud[0] = 0x1f00000;
        r[5].ud[0] = sx(mapModelBuffer(call.ram).used);
        r[2].ud[0] = 0xa0000;
        r[6].ud[0] = r[2].ud[0] | 0x7f80;
        if (call.callGuest(8, 0x104698, 0x1dac10c)) // printf
            return;
    L1dac10c:
        r[1].ud[0] = 0x1f00000;
        r[6].ud[0] = sx(monstorModelBuffer(call.ram).size);
        r[2].ud[0] = 0x1dc0000;
        r[4].ud[0] = 0x1dc2ce0;
        r[1].ud[0] = 0x1f00000;
        r[5].ud[0] = sx(monstorModelBuffer(call.ram).used);
        if (call.callGuest(8, 0x104698, 0x1dac12c)) // printf
            return;
    L1dac12c:
        r[2].ud[0] = 0x1dc0000;
        r[4].ud[0] = 0x1dc2d00;
        r[1].ud[0] = 0x1f00000;
        r[5].ud[0] = sx(btSystemScriptFileBuffer(call.ram).used);
        r[6].ud[0] = 0x88b8;
        if (call.callGuest(8, 0x104698, 0x1dac148)) // printf
            return;
    L1dac148:
        r[2].ud[0] = 0x1dc0000;
        r[4].ud[0] = 0x1dc2d20;
        r[1].ud[0] = 0x1f00000;
        r[5].ud[0] = sx(btStartLogoBuffer(call.ram).used);
        r[6].ud[0] = 0x1388;
        if (call.callGuest(8, 0x104698, 0x1dac164)) // printf
            return;
    L1dac164:
        r[2].ud[0] = 0x1dc0000;
        r[4].ud[0] = 0x1dc2d40;
        r[1].ud[0] = 0x1f00000;
        r[5].ud[0] = sx(btMesBuffer(call.ram).used);
        r[6].ud[0] = 0x2904;
        if (call.callGuest(8, 0x104698, 0x1dac180)) // printf
            return;
    L1dac180:
        r[2].ud[0] = 0x1dc0000;
        r[4].ud[0] = 0x1dc2d60;
        r[1].ud[0] = 0x1f00000;
        r[5].ud[0] = sx(btSteebMesBuffer(call.ram).used);
        r[6].ud[0] = 0xdac;
        if (call.callGuest(8, 0x104698, 0x1dac19c)) // printf
            return;
    L1dac19c:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        if (call.callGuest(8, 0x134750, 0x1dac1ac)) // CTextureManager::print_buff_info
            return;
    L1dac1ac:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_OVERLAY_RESUMES(dun, 0x1dac070, 0x1dac094, 0x1dac0b0, 0x1dac0d0, 0x1dac0ec, 0x1dac10c, 0x1dac12c, 0x1dac148,
                            0x1dac164, 0x1dac180, 0x1dac19c, 0x1dac1ac);

    // ResetMovePower(): a leaf (no calls).
    DC_OVERLAY_ROUTINE(dun, 0x1dc1400, "ResetMovePower__Fv", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).lungeSpeed = 0;
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).lungeDecay = 0;
        return;
    }
}
