// The title menu's scene A (DrawProcA, a mode of DrawProcess): the point light's two matrices from their defaults
// (0x1DDB250, 0x251BC0), a storm's lightning (now and then at random, with one of six thunder sounds, and once when
// the player's character passes 20 on the first mode: the flash's frames and a brightness that lifts both lights'
// colours and falls by 2 a light each frame), on mode 2 the two characters doubled in size, the nine characters'
// steps, cloth and draws under the lit matrix, the map's first object (its camera step and its lightning frame or
// its random animation speed), the map's draw with the ambient and alpha, the fires (each with a point light ten
// times its colour) and the depth of field. Its five statics (the flash, the brightness, their first-call bytes, the
// once-only thunder) left guest RAM for the native world (world.h: titleFlash...).
// GS use, reported plainly: the texture groups go through ReloadTexture (with no packet, and once with
// GetVif1Packet's) and the alpha through setAlphaFlag's sceGsAlpha, GS-era calls the port runs natively.
#include "dc/decomp/ps2float.h"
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
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint64_t sbyte(uint8_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(v))); }

        constexpr uint32_t kTextures = 0x1c75870, kReloadTexture = 0x133070, kRand = 0x1046f8, kSePlay = 0x15a6b0,
                           kLight = 0x251bc0, kSetPLight = 0x12dc20, kSetAmbient = 0x12dd00,
                           kSetAlpha = 0x15bc20, kFire = 0x1e2e980;
    }

    // void DrawProcA(): sp + 0x30 the light's matrix, + 0x70 the lit copy of 0x251BC0, + 0xB0 the lit copy of
    // 0x1DDB250, + 0xF0 the camera's position, + 0x100 the ambient, + 0x110 the camera's, + 0x128 the alpha.
    DC_OVERLAY_ROUTINE(title, 0x1dcbd90, "DrawProcA__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        // ReloadTexture(&textures, no packet, group).
        const auto reload = [&](uint32_t group, uint32_t ret) {
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = sx(kTextures);
            r[5] = {};
            r[6].ud[0] = group;
            return call.callGuest(8, kReloadTexture, ret);
        };
        const auto thunder = [&](uint32_t se, uint32_t ret) {
            r[4].ud[0] = se;
            r[5].ud[0] = sx(0xffffffff);
            r[6] = {};
            return call.callGuest(8, kSePlay, ret); // SndSePlay
        };
        // A light colour (at a) lifted to the brightness s0 when below it, into sp + to.
        const auto lift = [&](uint32_t a, uint32_t to) {
            f[1] = word(call, a);
            f[0] = bozo::ps2f::fromInt(r[4].uw[0]);
            const bool lt = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(lt);
            if (lt)
            {
                r[2].ud[0] = sx(r[5].uw[0] + call.sp());
                word(call, r[2].uw[0] + to) = f[0];
            }
        };
        const auto virtualCall = [&](uint32_t slot, uint32_t ret) {
            r[25].ud[0] = sx(word(call, word(call, r[16].uw[0] + 0xa0) + slot));
            return call.callGuest(8, r[25].uw[0], ret);
        };
        switch (call.from)
        {
        case 0x1dcbdb0: goto copy;
        case 0x1dcbde0: goto copied1;
        case 0x1dcbdf0: goto copied2;
        case 0x1dcbe28: goto random1;
        case 0x1dcbe5c: goto random2;
        case 0x1dcbe90: goto storm;
        case 0x1dcbf10: goto lights;
        case 0x1dcbf1c: goto light;
        case 0x1dcc098: goto scaled1;
        case 0x1dcc0bc: goto characters;
        case 0x1dcc0c8: goto character;
        case 0x1dcc118: goto reloaded;
        case 0x1dcc138: goto stepped;
        case 0x1dcc148: goto clothed;
        case 0x1dcc15c: goto lit;
        case 0x1dcc168: goto characterNext;
        case 0x1dcc18c: goto unlit;
        case 0x1dcc1a4: goto mapTextures;
        case 0x1dcc1b8: goto object;
        case 0x1dcc1d0: goto cameraPos;
        case 0x1dcc1e8: goto objectStepped;
        case 0x1dcc214: goto flashed;
        case 0x1dcc23c: goto noFlash;
        case 0x1dcc244: goto random3;
        case 0x1dcc2b8: goto flashed;
        case 0x1dcc2e8: goto ambient;
        case 0x1dcc360: goto alphaSet;
        case 0x1dcc374: goto objectDrawn;
        case 0x1dcc384: goto ambientBack;
        case 0x1dcc394: goto alphaBack;
        case 0x1dcc3ac: goto mapGroup;
        case 0x1dcc3bc: goto mapDrawn;
        case 0x1dcc3c4: goto packet;
        case 0x1dcc3dc: goto packetReloaded;
        case 0x1dcc410: goto camera;
        case 0x1dcc420: goto fireStepped;
        case 0x1dcc430: goto fires;
        case 0x1dcc43c: goto fire;
        case 0x1dcc4f0: goto fireNext;
        case 0x1dcc51c: goto fireGroup;
        case 0x1dcc54c: goto out;
        default: break;
        }
        call.open(0x140, saves);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = sx(0x1ddb250);
        r[4].ud[0] = sx(call.sp() + 0x30);
        r[3].ud[0] = 4;
        for (;;)
        {
        copy:
            lq(call.ram, r[5].uw[0], &r[2]);
            r[5].ud[0] = sx(r[5].uw[0] + 0x10);
            r[3].ud[0] = sx(r[3].uw[0] - 1);
            sq(call.ram, r[4].uw[0], &r[2]);
            r[4].ud[0] = sx(r[4].uw[0] + 0x10);
            if (sd(r[3].ud[0]) <= 0)
                break;
            if (call.checkpoint(32, 0x1dcbdb0))
                return;
        }
        r[4].ud[0] = sx(call.sp() + 0x70);
        r[2].ud[0] = 0x250000;
        r[5].ud[0] = sx(kLight);
        if (call.callGuest(8, 0x121840, 0x1dcbde0)) // sceVu0CopyMatrix
            return;
    copied1:
        r[4].ud[0] = sx(call.sp() + 0xb0);
        r[5].ud[0] = sx(call.sp() + 0x30);
        if (call.callGuest(8, 0x121840, 0x1dcbdf0))
            return;
    copied2:
        r[2].ud[0] = sbyte(w.titleFlashStarted);
        if (r[2].ud[0] == 0)
        {
            w.titleFlash = 0;
            r[2].ud[0] = 1;
            w.titleFlashStarted = 1;
        }
        r[2].ud[0] = sbyte(w.titleBrightStarted);
        if (r[2].ud[0] == 0)
        {
            w.titleBright = 0;
            r[2].ud[0] = 1;
            w.titleBrightStarted = 1;
        }
        if (call.callGuest(8, kRand, 0x1dcbe28)) // rand
            return;
    random1:
        r[3].ud[0] = 0x7f;
        bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
        r[2].ud[0] = call.ctx->hi;
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = 0xfe;
            w.titleBright = 0xfe;
            r[2].ud[0] = 4;
            w.titleFlash = 4;
            if (call.callGuest(8, kRand, 0x1dcbe5c))
                return;
        random2:
            r[3].ud[0] = 6;
            bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
            r[2].ud[0] = call.ctx->hi;
            r[1].ud[0] = sd(r[2].ud[0]) < 6 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                if (thunder(sx(r[2].uw[0] + 0x43), 0x1dcbe90))
                    return;
            }
        }
    storm:
        r[1].ud[0] = 0x1e30000;
        r[2].ud[0] = sx(titleScript(call.ram).step);
        if (r[2].ud[0] == 0)
        {
            r[3].ud[0] = sx(world().titleSceneSlot);
            r[2].ud[0] = 0x11b0;
            r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
            r[2].ud[0] = 0x1e50000;
            f[1] = DC_MEMBER(CCharacter, motionFrame, call.ram, 0x1e4c6e0 + r[3].uw[0]);
            r[2].ud[0] = 0x41a00000;
            f[0] = 0x41a00000; // 20.0f
            {
                const bool le = bozo::ps2f::le(f[1], f[0]);
                call.leaveCondition(le);
                if (le)
                    goto lights;
            }
            r[2].ud[0] = sx(w.titleThunderOnce);
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = 1;
                w.titleThunderOnce = 1;
                r[2].ud[0] = 0xfe;
                w.titleBright = 0xfe;
                r[2].ud[0] = 4;
                w.titleFlash = 4;
                if (thunder(0x4a, 0x1dcbf10))
                    return;
            }
        }
    lights:
        r[3] = {};
        goto lightsTest;
        for (;;)
        {
        light:
            r[5].ud[0] = sx(r[3].uw[0] << 4);
            r[4].ud[0] = sx(static_cast<uint32_t>(w.titleBright));
            for (const uint32_t i : {0u, 4u, 8u})
            {
                r[2].ud[0] = 0x250000;
                r[2].ud[0] = sx(kLight + i + r[5].uw[0]);
                lift(r[2].uw[0], 0x70 + i);
            }
            for (const uint32_t i : {0u, 4u, 8u})
            {
                r[2].ud[0] = sx(r[5].uw[0] + call.sp());
                lift(r[2].uw[0] + 0x30 + i, 0xb0 + i);
            }
            r[1].ud[0] = sd(r[4].ud[0]) < 3 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[2].ud[0] = sx(static_cast<uint32_t>(w.titleBright) - 2);
                w.titleBright = static_cast<int32_t>(r[2].uw[0]);
            }
            r[3].ud[0] = sx(r[3].uw[0] + 1);
        lightsTest:
            r[2].ud[0] = sd(r[3].ud[0]) < 4 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1dcbf1c))
                return;
        }
        r[1].ud[0] = 0x1e30000;
        r[3].ud[0] = sx(titleScript(call.ram).step);
        r[2].ud[0] = 2;
        if (r[3].ud[0] == r[2].ud[0])
        {
            r[2].ud[0] = 0x40000000;
            f[13] = 0x40000000; // 2.0f
            f[14] = f[13];
            f[12] = f[13];
            r[2].ud[0] = 0x1df0000;
            r[4].ud[0] = sx(0x1df6900);
            if (call.callGuest(8, 0x139250, 0x1dcc098)) // CCharacter::SetScale
                return;
        scaled1:
            r[2].ud[0] = 0x40000000;
            f[12] = 0x40000000;
            f[13] = f[12];
            f[14] = f[12];
            r[2].ud[0] = 0x1e00000;
            r[4].ud[0] = sx(0x1df8c60);
            if (call.callGuest(8, 0x139250, 0x1dcc0bc))
                return;
        }
    characters:
        r[16] = {};
        goto charactersTest;
        for (;;)
        {
        character:
            r[3].ud[0] = sx(r[16].uw[0] * 52);
            r[2].ud[0] = 0x1e30000;
            r[2].ud[0] = DC_MEMBER(CScriptActor, on, call.ram, 0x1e2e9f0 + r[3].uw[0]);
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = 0x1e40000;
                r[2].ud[0] = sx(0x1e3d010 + r[16].uw[0]);
                if (reload(static_cast<uint32_t>(sbyte(DC_ELEMENT(CharaTexLoad, texSlot, call.ram, r[2].uw[0]))), 0x1dcc118))
                    return;
            reloaded:
                r[2].ud[0] = 0x11b0;
                r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
                r[2].ud[0] = 0x1df0000;
                r[2].ud[0] = sx(0x1defee0);
                r[17].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[4] = r[17];
                if (call.callGuest(8, 0x138530, 0x1dcc138)) // CCharacter::Step
                    return;
            stepped:
                r[4] = r[17];
                r[5] = {};
                if (call.callGuest(8, 0x138e50, 0x1dcc148)) // CCharacter::ClothStep
                    return;
            clothed:
                r[2].ud[0] = 0x250000;
                r[4].ud[0] = sx(0x251b80);
                r[5].ud[0] = sx(call.sp() + 0xb0);
                if (call.callGuest(8, kSetPLight, 0x1dcc15c)) // MGSetPLight
                    return;
            lit:
                r[4] = r[17];
                if (call.callGuest(8, 0x139310, 0x1dcc168)) // CCharacter::Draw
                    return;
            }
        characterNext:
            r[16].ud[0] = sx(r[16].uw[0] + 1);
        charactersTest:
            r[2].ud[0] = sd(r[16].ud[0]) < 9 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1dcc0c8))
                return;
        }
        r[2].ud[0] = 0x250000;
        r[4].ud[0] = sx(0x251b80);
        r[5].ud[0] = sx(call.sp() + 0x70);
        if (call.callGuest(8, kSetPLight, 0x1dcc18c))
            return;
    unlit:
        if (reload(0xa, 0x1dcc1a4))
            return;
    mapTextures:
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = sx(0x1e1ba30);
        r[5] = {};
        if (call.callGuest(8, 0x143980, 0x1dcc1b8)) // CMap::GetObject
            return;
    object:
        r[16] = r[2];
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = sx(0x1e2e680);
        r[5].ud[0] = sx(call.sp() + 0xf0);
        if (call.callGuest(8, 0x124670, 0x1dcc1d0)) // CCamera::GetPos
            return;
    cameraPos:
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0xf0);
        if (virtualCall(0x14, 0x1dcc1e8))
            return;
    objectStepped:
        r[2].ud[0] = sx(static_cast<uint32_t>(w.titleFlash));
        r[4] = r[16];
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = sx(0x1de02c8);
        if (w.titleFlash != 0)
        {
            r[6].ud[0] = 1;
            if (virtualCall(0x90, 0x1dcc214))
                return;
        }
        else
        {
            r[6] = {};
            if (virtualCall(0x90, 0x1dcc23c))
                return;
        noFlash:
            if (call.callGuest(8, kRand, 0x1dcc244))
                return;
        random3:
            r[3].ud[0] = 0xa;
            bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
            r[2].ud[0] = call.ctx->hi;
            f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
            r[2].ud[0] = 0x41200000;
            f[0] = 0x41200000; // 10.0f
            f[0] = bozo::fdiv(call.ctx, f[1], f[0]);
            r[4].ud[0] = sx(world().opObjAnimeCount);
            r[2].ud[0] = 0x1e20000;
            opObjAnimes(call.ram, r[4].uw[0] - 1).speed[0] = f[0]; // the last one's x speed
            r[3].ud[0] = sx((r[4].uw[0] - 1) * 0x90);
            r[2].ud[0] = sx(0x1e1c520);
            r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            if (call.callGuest(8, 0x1661e0, 0x1dcc2b8)) // ObjAnimePlay
                return;
        }
    flashed:
        r[2].ud[0] = sx(static_cast<uint32_t>(w.titleFlash));
        if (sd(r[2].ud[0]) > 0)
        {
            r[2].ud[0] = sx(r[2].uw[0] - 1);
            w.titleFlash = static_cast<int32_t>(r[2].uw[0]);
        }
        r[2].ud[0] = 0x1de0000;
        r[2].ud[0] = sx(0x1ddb290);
        r[4].ud[0] = sx(call.sp() + 0x100);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[4].uw[0], &r[2]);
        if (call.callGuest(8, kSetAmbient, 0x1dcc2e8)) // MGSetAmbient
            return;
    ambient:
        r[5].ud[0] = sx(call.sp() + 0x128);
        r[2].ud[0] = *Ptr<uint64_t>{call.ram, call.gpRelative(-0x7408)};
        DC_FIELD(GsAlphaReg, value, call.ram, r[5].uw[0]) = r[2].ud[0];
        r[6] = {};
        // The sceGsAlpha's first byte: A 0, B 2, C 0, D 1.
        for (const auto [mask, bits] : {std::pair<uint64_t, uint64_t>{0xfffffffffffffffcull, 0},
                                        {0xfffffffffffffff3ull, 8}, {0xffffffffffffffcfull, 0},
                                        {0xffffffffffffff3full, 0x40}})
        {
            r[4].ud[0] = DC_MEMBER(GsAlphaFields, blend, call.ram, call.sp() + 0x128);
            r[3].ud[0] = bits;
            r[2].ud[0] = (r[4].ud[0] & mask) | bits;
            DC_MEMBER(GsAlphaFields, blend, call.ram, call.sp() + 0x128) = static_cast<uint8_t>(r[2].uw[0]);
        }
        r[4] = {};
        if (call.callGuest(8, kSetAlpha, 0x1dcc360)) // setAlphaFlag
            return;
    alphaSet:
        r[4] = r[16];
        if (virtualCall(0x94, 0x1dcc374)) // the object's draw
            return;
    objectDrawn:
        r[2].ud[0] = 0x250000;
        r[4].ud[0] = sx(0x251c00);
        if (call.callGuest(8, kSetAmbient, 0x1dcc384))
            return;
    ambientBack:
        r[4] = {};
        r[5].ud[0] = sx(call.gpRelative(-0x7408));
        if (call.callGuest(8, kSetAlpha, 0x1dcc394))
            return;
    alphaBack:
        if (reload(0xa, 0x1dcc3ac))
            return;
    mapGroup:
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = sx(0x1e1a450);
        if (call.callGuest(8, 0x1439c0, 0x1dcc3bc)) // CMap::Draw
            return;
    mapDrawn:
        if (call.callGuest(8, 0x12e280, 0x1dcc3c4)) // GetVif1Packet
            return;
    packet:
        r[3].ud[0] = 0x1c70000;
        r[4].ud[0] = sx(kTextures);
        r[5] = r[2];
        r[6] = {};
        if (call.callGuest(8, kReloadTexture, 0x1dcc3dc))
            return;
    packetReloaded:
        r[3].ud[0] = sx(world().titleSceneSlot);
        r[2].ud[0] = 0x11b0;
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
        r[2].ud[0] = 0x1e50000;
        world().titleCamera = DC_MEMBER(CCharacter, rootFrame, call.ram, 0x1e4c4ac + r[3].uw[0]);
        r[2].ud[0] = sx(world().titleCamera);
        r[4].ud[0] = sx(call.sp() + 0x110);
        r[5].ud[0] = sx(r[2].uw[0] + 0x220);
        if (call.callGuest(8, 0x121830, 0x1dcc410)) // sceVu0CopyVector
            return;
    camera:
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = sx(kFire);
        if (call.callGuest(8, 0x1616f0, 0x1dcc420)) // CFireOmni::FireStep
            return;
    fireStepped:
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = sx(kFire);
        if (call.callGuest(8, 0x1617c0, 0x1dcc430)) // CFireOmni::FireCreate
            return;
    fires:
        r[16] = {};
        goto firesTest;
        for (;;)
        {
        fire:
            r[3].ud[0] = sx(r[16].uw[0] << 4);
            r[2].ud[0] = 0x1e20000;
            f[3] = DC_MEMBER(FVector, z, call.ram, 0x1e1d728 + r[3].uw[0]);
            r[2].ud[0] = 0x1e20000;
            f[2] = DC_MEMBER(FVector, y, call.ram, 0x1e1d724 + r[3].uw[0]);
            r[2].ud[0] = 0x1e20000;
            r[2].ud[0] = 0x41200000;
            f[1] = 0x41200000; // 10.0f
            r[1].ud[0] = 0x1e30000;
            titleFire(call.ram).posX = bozo::fmul(call.ctx, f[1], DC_MEMBER(FVector, x, call.ram, 0x1e1d720 + r[3].uw[0]));
            titleFire(call.ram).posY = bozo::fmul(call.ctx, f[1], f[2]);
            f[0] = bozo::fmul(call.ctx, f[1], f[3]);
            titleFire(call.ram).posZ = f[0];
            r[2].ud[0] = 0x3f800000;
            titleFire(call.ram).posW = 0x3f800000; // 1.0f
            r[2].ud[0] = 0x1e20000;
            r[3].ud[0] = sx(0x1e1dd20u + (r[16].uw[0] << 2));
            r[2].ud[0] = 0x41700000;
            f[13] = 0x41700000; // 15.0f
            r[2].ud[0] = 0x1e30000;
            r[4].ud[0] = sx(kFire);
            r[5].ud[0] = 1;
            r[6] = r[5];
            r[7].ud[0] = sx(0x1e2e680);
            r[8].ud[0] = sx(call.sp() + 0x110);
            f[12] = DC_ELEMENT(OpFires, size, call.ram, r[3].uw[0]);
            r[9].ud[0] = 0xf;
            if (call.callGuest(8, 0x161ac0, 0x1dcc4f0)) // CFireOmni::DrawFire
                return;
        fireNext:
            r[16].ud[0] = sx(r[16].uw[0] + 1);
        firesTest:
            r[2].ud[0] = sd(r[16].ud[0]) < sd(sx(world().opObjCount)) ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1dcc43c))
                return;
        }
        if (reload(0x16, 0x1dcc51c))
            return;
    fireGroup:
        r[2].ud[0] = 0x1de0000;
        r[3].ud[0] = sx(0x1ddb2a0);
        r[4].ud[0] = sx(call.sp() + 0x130);
        r[2].ud[0] = *Ptr<uint64_t>{call.ram, r[3].uw[0]};
        f[0] = word(call, r[3].uw[0] + 8);
        *Ptr<uint64_t>{call.ram, r[4].uw[0]} = r[2].ud[0];
        word(call, r[4].uw[0] + 8) = f[0];
        r[5].ud[0] = 3;
        r[6].ud[0] = 0x20;
        r[7] = {};
        if (call.callGuest(8, 0x1652c0, 0x1dcc54c)) // DepthOfField
            return;
    out:
        call.close(0x140, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dcbd90, 0x1dcbdb0, 0x1dcbde0, 0x1dcbdf0, 0x1dcbe28, 0x1dcbe5c, 0x1dcbe90, 0x1dcbf10,
                       0x1dcbf1c, 0x1dcc098, 0x1dcc0bc, 0x1dcc0c8, 0x1dcc118, 0x1dcc138, 0x1dcc148, 0x1dcc15c,
                       0x1dcc168, 0x1dcc18c, 0x1dcc1a4, 0x1dcc1b8, 0x1dcc1d0, 0x1dcc1e8, 0x1dcc214, 0x1dcc23c,
                       0x1dcc244, 0x1dcc2b8, 0x1dcc2e8, 0x1dcc360, 0x1dcc374, 0x1dcc384, 0x1dcc394, 0x1dcc3ac,
                       0x1dcc3bc, 0x1dcc3c4, 0x1dcc3dc, 0x1dcc410, 0x1dcc420, 0x1dcc430, 0x1dcc43c, 0x1dcc4f0,
                       0x1dcc51c, 0x1dcc54c);

    // void InitProcA(): the title's scene A set up: its camera (titleCamera), models and lights.
    DC_OVERLAY_ROUTINE(title, 0x1dcb560, "InitProcA__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1dcb584: goto L1dcb584;
        case 0x1dcb594: goto L1dcb594;
        case 0x1dcb5c8: goto L1dcb5c8;
        case 0x1dcb5e4: goto L1dcb5e4;
        case 0x1dcb600: goto L1dcb600;
        case 0x1dcb61c: goto L1dcb61c;
        case 0x1dcb638: goto L1dcb638;
        case 0x1dcb654: goto L1dcb654;
        case 0x1dcb670: goto L1dcb670;
        case 0x1dcb68c: goto L1dcb68c;
        case 0x1dcb6a8: goto L1dcb6a8;
        case 0x1dcb6c0: goto L1dcb6c0;
        case 0x1dcb6d8: goto L1dcb6d8;
        case 0x1dcb73c: goto L1dcb73c;
        case 0x1dcb7a4: goto L1dcb7a4;
        case 0x1dcb7b0: goto L1dcb7b0;
        case 0x1dcb7d8: goto L1dcb7d8;
        case 0x1dcb76c: goto L1dcb76c;
        case 0x1dcb868: goto L1dcb868;
        case 0x1dcb8a8: goto L1dcb8a8;
        case 0x1dcb8b4: goto L1dcb8b4;
        case 0x1dcb8dc: goto L1dcb8dc;
        case 0x1dcb930: goto L1dcb930;
        case 0x1dcb874: goto L1dcb874;
        case 0x1dcb990: goto L1dcb990;
        case 0x1dcb9b0: goto L1dcb9b0;
        case 0x1dcb9c0: goto L1dcb9c0;
        case 0x1dcb9d0: goto L1dcb9d0;
        case 0x1dcb9dc: goto L1dcb9dc;
        case 0x1dcb9f4: goto L1dcb9f4;
        case 0x1dcba14: goto L1dcba14;
        case 0x1dcba34: goto L1dcba34;
        case 0x1dcba44: goto L1dcba44;
        case 0x1dcba60: goto L1dcba60;
        case 0x1dcba88: goto L1dcba88;
        case 0x1dcbaac: goto L1dcbaac;
        case 0x1dcbaf4: goto L1dcbaf4;
        case 0x1dcbb2c: goto L1dcbb2c;
        case 0x1dcbb64: goto L1dcbb64;
        case 0x1dcbba0: goto L1dcbba0;
        case 0x1dcbbb8: goto L1dcbbb8;
        case 0x1dcbbd8: goto L1dcbbd8;
        case 0x1dcbbf4: goto L1dcbbf4;
        case 0x1dcbc04: goto L1dcbc04;
        case 0x1dcbc20: goto L1dcbc20;
        case 0x1dcbc48: goto L1dcbc48;
        case 0x1dcbc6c: goto L1dcbc6c;
        case 0x1dcbc74: goto L1dcbc74;
        case 0x1dcbcdc: goto L1dcbcdc;
        case 0x1dcbca4: goto L1dcbca4;
        case 0x1dcbd50: goto L1dcbd50;
        case 0x1dcbd60: goto L1dcbd60;
        case 0x1dcbd68: goto L1dcbd68;
        default: break;
        }
        call.open(0x2a0, saves);
        if (call.callGuest(8, 0x153f70, 0x1dcb584)) // wait_now_loading_vsync
            return;
    L1dcb584:
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddb190;
        r[4].ud[0] = sx(call.sp() + 0x60);
        r[3].ud[0] = 9;
        for (;;)
        {
        L1dcb594:
            lq(call.ram, r[5].uw[0], &r[2]);
            r[5].ud[0] = sx(r[5].uw[0] + 0x10);
            r[3].ud[0] = sx(r[3].uw[0] - 0x1);
            sq(call.ram, r[4].uw[0], &r[2]);
            r[4].ud[0] = sx(r[4].uw[0] + 0x10);
            if (sd(r[3].ud[0]) <= 0)
                break;
            if (call.checkpoint(32, 0x1dcb594))
                return;
        }
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0210;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dcb5c8)) // GetPackFile
            return;
    L1dcb5c8:
        DC_MEMBER(TitleInitProcAFrame, textures[2].name, call.ram, call.sp() + 0x78) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0220;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dcb5e4)) // GetPackFile
            return;
    L1dcb5e4:
        DC_MEMBER(TitleInitProcAFrame, textures[3].name, call.ram, call.sp() + 0x84) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0230;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dcb600)) // GetPackFile
            return;
    L1dcb600:
        DC_MEMBER(TitleInitProcAFrame, textures[4].name, call.ram, call.sp() + 0x90) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0240;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dcb61c)) // GetPackFile
            return;
    L1dcb61c:
        DC_MEMBER(TitleInitProcAFrame, textures[5].name, call.ram, call.sp() + 0x9c) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0250;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dcb638)) // GetPackFile
            return;
    L1dcb638:
        DC_MEMBER(TitleInitProcAFrame, textures[6].name, call.ram, call.sp() + 0xa8) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0260;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dcb654)) // GetPackFile
            return;
    L1dcb654:
        DC_MEMBER(TitleInitProcAFrame, textures[7].name, call.ram, call.sp() + 0xb4) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0270;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dcb670)) // GetPackFile
            return;
    L1dcb670:
        DC_MEMBER(TitleInitProcAFrame, textures[8].name, call.ram, call.sp() + 0xc0) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0280;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dcb68c)) // GetPackFile
            return;
    L1dcb68c:
        DC_MEMBER(TitleInitProcAFrame, textures[9].name, call.ram, call.sp() + 0xcc) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0290;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dcb6a8)) // GetPackFile
            return;
    L1dcb6a8:
        DC_MEMBER(TitleInitProcAFrame, textures[10].name, call.ram, call.sp() + 0xd8) = r[2].uw[0];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = 0x3fe0;
        if (call.callGuest(8, 0x130fc0, 0x1dcb6c0)) // CTextureManager::Initialize
            return;
    L1dcb6c0:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = sx(0xffffffff);
        r[6].ud[0] = sx(call.sp() + 0x60);
        if (call.callGuest(8, 0x133f20, 0x1dcb6d8)) // CTextureManager::LoadTextureBlock
            return;
    L1dcb6d8:
        r[1].ud[0] = 0x1e40000;
        titleCharaTex(call.ram).texSlot[0] = static_cast<uint8_t>(1);
        r[1].ud[0] = 0x1e40000;
        titleCharaTex(call.ram).texSlot[1] = static_cast<uint8_t>(2);
        r[1].ud[0] = 0x1e40000;
        titleCharaTex(call.ram).texSlot[2] = static_cast<uint8_t>(3);
        r[1].ud[0] = 0x1e40000;
        titleCharaTex(call.ram).texSlot[3] = static_cast<uint8_t>(4);
        r[2].ud[0] = 5;
        r[1].ud[0] = 0x1e40000;
        titleCharaTex(call.ram).texSlot[4] = static_cast<uint8_t>(r[2].uw[0]);
        r[1].ud[0] = 0x1e40000;
        titleCharaTex(call.ram).texSlot[5] = static_cast<uint8_t>(r[2].uw[0]);
        r[1].ud[0] = 0x1e40000;
        titleCharaTex(call.ram).texSlot[6] = static_cast<uint8_t>(r[2].uw[0]);
        r[1].ud[0] = 0x1e40000;
        titleCharaTex(call.ram).texSlot[7] = static_cast<uint8_t>(r[2].uw[0]);
        r[1].ud[0] = 0x1e40000;
        titleCharaTex(call.ram).texSlot[8] = static_cast<uint8_t>(r[2].uw[0]);
        if (call.callGuest(8, 0x153f70, 0x1dcb73c)) // wait_now_loading_vsync
            return;
    L1dcb73c:
        r[2].ud[0] = 0x1de0000;
        r[2].ud[0] = 0x1ddb220;
        r[4].ud[0] = sx(call.sp() + 0xf0);
        lq(call.ram, r[2].uw[0], &r[3]);
        f[2] = sceneAPackNames(call.ram).name4;
        sq(call.ram, r[4].uw[0], &r[3]);
        DC_MEMBER(TitleInitProcAFrame, packNames[4], call.ram, r[4].uw[0] + 0x10) = f[2];
        r[1].ud[0] = 0x1e40000;
        charaDataBuffer(call.ram).used = 0;
        r[16] = {};
        goto L1dcb824;
        for (;;)
        {
        L1dcb76c:
            r[2].ud[0] = 0x11b0;
            r[17].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
            r[2].ud[0] = 0x1df0000;
            r[4].ud[0] = sx(0x1defee0u + r[17].uw[0]);
            r[5].ud[0] = sx(world().readBuffer);
            r[6].ud[0] = sx(DC_ELEMENT(TitleInitProcAFrame, packNames, call.ram, ((r[16].uw[0] << 2) + call.sp()) + 0xf0));
            r[2].ud[0] = 0x1e40000;
            r[7].ud[0] = 0x1e3d020;
            r[8] = {};
            if (call.callGuest(8, 0x1397f0, 0x1dcb7a4)) // CCharacter::LoadPackData
                return;
        L1dcb7a4:
            r[4].ud[0] = sx(call.sp() + 0x110);
            if (call.callGuest(8, 0x127d40, 0x1dcb7b0)) // CFrameAttr::CFrameAttr
                return;
        L1dcb7b0:
            DC_MEMBER(FrameAttributes, scissor, call.ram, call.sp() + 0x118) = static_cast<uint8_t>(0);
            r[2].ud[0] = 0x1df0000;
            r[2].ud[0] = sx(0x1deff9cu + r[17].uw[0]);
            r[4].ud[0] = sx(DC_MEMBER(CCharacter, rootFrame, call.ram, r[2].uw[0]));
            r[5].ud[0] = sx(call.sp() + 0x110);
            r[6].ud[0] = 1;
            r[7].ud[0] = 4;
            if (call.callGuest(8, 0x128b50, 0x1dcb7d8)) // CFrame::SetAttr
                return;
        L1dcb7d8:
            r[3].ud[0] = 0x3f800000;
            r[2].ud[0] = 0x1df0000;
            r[2].ud[0] = sx(0x1df01d0u + r[17].uw[0]);
            DC_MEMBER(CCharacter, motionFrame, call.ram, r[2].uw[0]) = r[3].uw[0];
            f[0] = gpWord(call, -0x7f00);
            r[2].ud[0] = 0x1df0000;
            r[2].ud[0] = sx(0x1df01d8u + r[17].uw[0]);
            DC_MEMBER(CCharacter, motionSpeed, call.ram, r[2].uw[0]) = f[0];
            r[2].ud[0] = 0x1df0000;
            r[2].ud[0] = sx(0x1df01e4u + r[17].uw[0]);
            DC_MEMBER(CCharacter, stepMotion, call.ram, r[2].uw[0]) = 0;
            r[2].ud[0] = 0x1df0000;
            r[2].ud[0] = sx(0x1df01e8u + r[17].uw[0]);
            DC_MEMBER(CCharacter, lastMotion, call.ram, r[2].uw[0]) = 0;
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1dcb824:
            r[2].ud[0] = sd(r[16].ud[0]) < 4 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1dcb76c))
                return;
        }
        r[2].ud[0] = 0x41200000;
        r[1].ud[0] = 0x1df0000;
        opChara(call.ram, 2).motionFrame = r[2].uw[0];
        r[1].ud[0] = 0x1df0000;
        opChara(call.ram, 3).motionFrame = r[2].uw[0];
        r[2].ud[0] = 0x1e40000;
        r[1].ud[0] = 0x1df0000;
        opChara(call.ram, 0).clothWind = 0x1e3ccc0;
        r[2].ud[0] = 0x1df0000;
        r[4].ud[0] = 0x1df1090;
        r[5] = {};
        if (call.callGuest(8, 0x138220, 0x1dcb868)) // CCharacter::FootSoundEnable
            return;
    L1dcb868:
        r[16].ud[0] = 4;
        goto L1dcb934;
        for (;;)
        {
        L1dcb874:
            r[2].ud[0] = 0x11b0;
            r[17].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
            r[2].ud[0] = 0x1df0000;
            r[18].ud[0] = sx(0x1defee0u + r[17].uw[0]);
            r[4] = r[18];
            r[5].ud[0] = sx(world().readBuffer);
            r[6].ud[0] = sx(DC_MEMBER(TitleInitProcAFrame, packNames[4], call.ram, call.sp() + 0x100));
            r[2].ud[0] = 0x1e40000;
            r[7].ud[0] = 0x1e3d020;
            r[8] = {};
            if (call.callGuest(8, 0x1397f0, 0x1dcb8a8)) // CCharacter::LoadPackData
                return;
        L1dcb8a8:
            r[4].ud[0] = sx(call.sp() + 0x170);
            if (call.callGuest(8, 0x127d40, 0x1dcb8b4)) // CFrameAttr::CFrameAttr
                return;
        L1dcb8b4:
            DC_MEMBER(FrameAttributes, scissor, call.ram, call.sp() + 0x178) = static_cast<uint8_t>(0);
            r[2].ud[0] = 0x1df0000;
            r[2].ud[0] = sx(0x1deff9cu + r[17].uw[0]);
            r[4].ud[0] = sx(DC_MEMBER(CCharacter, rootFrame, call.ram, r[2].uw[0]));
            r[5].ud[0] = sx(call.sp() + 0x170);
            r[6].ud[0] = 1;
            r[7].ud[0] = 4;
            if (call.callGuest(8, 0x128b50, 0x1dcb8dc)) // CFrame::SetAttr
                return;
        L1dcb8dc:
            f[0] = gpWord(call, -0x7f00);
            r[2].ud[0] = 0x1df0000;
            r[2].ud[0] = sx(0x1df01d8u + r[17].uw[0]);
            DC_MEMBER(CCharacter, motionSpeed, call.ram, r[2].uw[0]) = f[0];
            r[2].ud[0] = 0x1df0000;
            r[2].ud[0] = sx(0x1df01e4u + r[17].uw[0]);
            DC_MEMBER(CCharacter, stepMotion, call.ram, r[2].uw[0]) = 0;
            r[2].ud[0] = 0x1df0000;
            r[2].ud[0] = sx(0x1df01e8u + r[17].uw[0]);
            DC_MEMBER(CCharacter, lastMotion, call.ram, r[2].uw[0]) = 0;
            r[2].ud[0] = 0x40a00000;
            f[12] = r[2].uw[0];
            f[13] = f[12];
            f[14] = f[12];
            r[4] = r[18];
            if (call.callGuest(8, 0x139250, 0x1dcb930)) // CCharacter::SetScale
                return;
        L1dcb930:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1dcb934:
            r[2].ud[0] = sd(r[16].ud[0]) < 9 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1dcb874))
                return;
        }
        r[1].ud[0] = 0x1df0000;
        opChara(call.ram, 4).motionFrame = 0x3f800000;
        r[1].ud[0] = 0x1df0000;
        opChara(call.ram, 5).motionFrame = 0x40800000;
        r[1].ud[0] = 0x1df0000;
        opChara(call.ram, 6).motionFrame = 0x41000000;
        r[1].ud[0] = 0x1df0000;
        opChara(call.ram, 7).motionFrame = 0x41400000;
        r[1].ud[0] = 0x1e00000;
        opChara(call.ram, 8).motionFrame = 0x41800000;
        r[1].ud[0] = 0x1df0000;
        r[2].ud[0] = sx(opChara(call.ram, 0).rootFrame);
        w.titleCamera = r[2].uw[0];
        if (call.callGuest(8, 0x153f70, 0x1dcb990)) // wait_now_loading_vsync
            return;
    L1dcb990:
        world().opObjCount = 0;
        world().opObjAnimeCount = 0;
        r[1].ud[0] = 0x1df0000;
        mapDataBuffer(call.ram).used = 0;
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = 0x1e1ba30;
        if (call.callGuest(8, 0x143aa0, 0x1dcb9b0)) // CMap::Initialize
            return;
    L1dcb9b0:
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = 0x1e1a450;
        if (call.callGuest(8, 0x143aa0, 0x1dcb9c0)) // CMap::Initialize
            return;
    L1dcb9c0:
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = 0x1e1af40;
        if (call.callGuest(8, 0x143aa0, 0x1dcb9d0)) // CMap::Initialize
            return;
    L1dcb9d0:
        r[4].ud[0] = sx(call.sp() + 0x1d0);
        if (call.callGuest(8, 0x127d40, 0x1dcb9dc)) // CFrameAttr::CFrameAttr
            return;
    L1dcb9dc:
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de02a0;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dcb9f4)) // GetPackFile
            return;
    L1dcb9f4:
        r[4] = r[2];
        r[2].ud[0] = 0x1df0000;
        r[5].ud[0] = 0x1defeb0;
        r[6].ud[0] = 2;
        r[7] = {};
        r[8] = {};
        if (call.callGuest(8, 0x1262b0, 0x1dcba14)) // LoadMDSFile
            return;
    L1dcba14:
        r[16] = r[2];
        r[6].ud[0] = 1;
        DC_MEMBER(FrameAttributes, renderByte, call.ram, call.sp() + 0x1dc) = static_cast<uint8_t>(r[6].uw[0]);
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x1d0);
        r[7].ud[0] = 0x40;
        if (call.callGuest(8, 0x128b50, 0x1dcba34)) // CFrame::SetAttr
            return;
    L1dcba34:
        r[4] = r[16];
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x125ef0, 0x1dcba44)) // SetFrameAttr
            return;
    L1dcba44:
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = 0x1e1ba30;
        r[5] = r[16];
        r[6] = {};
        r[7] = {};
        if (call.callGuest(8, 0x1438f0, 0x1dcba60)) // CMap::SetObject
            return;
    L1dcba60:
        r[17] = r[2];
        DC_MEMBER(FVector3, x, call.ram, call.sp() + 0x260) = 0;
        DC_MEMBER(FVector3, y, call.ram, call.sp() + 0x264) = 0;
        DC_MEMBER(FVector3, z, call.ram, call.sp() + 0x268) = 0;
        r[4] = r[17];
        r[5].ud[0] = sx(call.sp() + 0x260);
        r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, setPositionVec, call.ram, DC_FIELD(CMapObject, vtable, call.ram, r[2].uw[0]) + 0x10));
        if (call.callGuest(8, r[25].uw[0], 0x1dcba88))
            return;
    L1dcba88:
        DC_MEMBER(FVector3, x, call.ram, call.sp() + 0x270) = 0;
        DC_MEMBER(FVector3, y, call.ram, call.sp() + 0x274) = 0;
        DC_MEMBER(FVector3, z, call.ram, call.sp() + 0x278) = 0;
        r[4] = r[17];
        r[5].ud[0] = sx(call.sp() + 0x270);
        r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, setRotationVec, call.ram, DC_FIELD(CMapObject, vtable, call.ram, r[17].uw[0]) + 0x2c));
        if (call.callGuest(8, r[25].uw[0], 0x1dcbaac))
            return;
    L1dcbaac:
        DC_MEMBER(TitleInitProcAFrame, animeStart.x, call.ram, call.sp() + 0x230) = 0;
        r[17].ud[0] = sx(call.sp() + 0x234);
        DC_MEMBER(TitleInitProcAFrame, animeStart.y, call.ram, r[17].uw[0]) = 0;
        r[18].ud[0] = sx(call.sp() + 0x238);
        DC_MEMBER(TitleInitProcAFrame, animeStart.z, call.ram, r[18].uw[0]) = 0;
        DC_MEMBER(TitleInitProcAFrame, animeSpeed.x, call.ram, call.sp() + 0x240) = 0;
        f[0] = gpWord(call, -0x7f08);
        r[19].ud[0] = sx(call.sp() + 0x244);
        DC_MEMBER(TitleInitProcAFrame, animeSpeed.y, call.ram, r[19].uw[0]) = f[0];
        r[20].ud[0] = sx(call.sp() + 0x248);
        DC_MEMBER(TitleInitProcAFrame, animeSpeed.z, call.ram, r[20].uw[0]) = 0;
        r[2].ud[0] = 0x1de0000;
        r[4].ud[0] = 0x1de02b0;
        r[5] = r[16];
        r[6].ud[0] = sx(call.sp() + 0x230);
        r[7].ud[0] = sx(call.sp() + 0x240);
        if (call.callGuest(8, 0x1dcaec0, 0x1dcbaf4)) // SetObjAnime
            return;
    L1dcbaf4:
        DC_MEMBER(TitleInitProcAFrame, animeStart.x, call.ram, call.sp() + 0x230) = 0;
        DC_MEMBER(TitleInitProcAFrame, animeStart.y, call.ram, r[17].uw[0]) = 0;
        DC_MEMBER(TitleInitProcAFrame, animeStart.z, call.ram, r[18].uw[0]) = 0;
        f[0] = gpWord(call, -0x7f08);
        DC_MEMBER(TitleInitProcAFrame, animeSpeed.x, call.ram, call.sp() + 0x240) = f[0];
        DC_MEMBER(TitleInitProcAFrame, animeSpeed.y, call.ram, r[19].uw[0]) = 0;
        DC_MEMBER(TitleInitProcAFrame, animeSpeed.z, call.ram, r[20].uw[0]) = 0;
        r[2].ud[0] = 0x1de0000;
        r[4].ud[0] = 0x1de02b8;
        r[5] = r[16];
        r[6].ud[0] = sx(call.sp() + 0x230);
        r[7].ud[0] = sx(call.sp() + 0x240);
        if (call.callGuest(8, 0x1dcaec0, 0x1dcbb2c)) // SetObjAnime
            return;
    L1dcbb2c:
        DC_MEMBER(TitleInitProcAFrame, animeStart.x, call.ram, call.sp() + 0x230) = 0;
        DC_MEMBER(TitleInitProcAFrame, animeStart.y, call.ram, r[17].uw[0]) = 0;
        DC_MEMBER(TitleInitProcAFrame, animeStart.z, call.ram, r[18].uw[0]) = 0;
        f[0] = gpWord(call, -0x7f00);
        DC_MEMBER(TitleInitProcAFrame, animeSpeed.x, call.ram, call.sp() + 0x240) = f[0];
        DC_MEMBER(TitleInitProcAFrame, animeSpeed.y, call.ram, r[19].uw[0]) = 0;
        DC_MEMBER(TitleInitProcAFrame, animeSpeed.z, call.ram, r[20].uw[0]) = 0;
        r[2].ud[0] = 0x1de0000;
        r[4].ud[0] = 0x1de02c0;
        r[5] = r[16];
        r[6].ud[0] = sx(call.sp() + 0x230);
        r[7].ud[0] = sx(call.sp() + 0x240);
        if (call.callGuest(8, 0x1dcaec0, 0x1dcbb64)) // SetObjAnime
            return;
    L1dcbb64:
        DC_MEMBER(TitleInitProcAFrame, animeStart.x, call.ram, call.sp() + 0x230) = 0;
        DC_MEMBER(TitleInitProcAFrame, animeStart.y, call.ram, r[17].uw[0]) = 0;
        DC_MEMBER(TitleInitProcAFrame, animeStart.z, call.ram, r[18].uw[0]) = 0;
        DC_MEMBER(TitleInitProcAFrame, animeSpeed.x, call.ram, call.sp() + 0x240) = 0x3f800000;
        f[0] = gpWord(call, -0x7f08);
        DC_MEMBER(TitleInitProcAFrame, animeSpeed.y, call.ram, r[19].uw[0]) = f[0];
        DC_MEMBER(TitleInitProcAFrame, animeSpeed.z, call.ram, r[20].uw[0]) = 0;
        r[2].ud[0] = 0x1de0000;
        r[4].ud[0] = 0x1de02c8;
        r[5] = r[16];
        r[6].ud[0] = sx(call.sp() + 0x230);
        r[7].ud[0] = sx(call.sp() + 0x240);
        if (call.callGuest(8, 0x1dcaec0, 0x1dcbba0)) // SetObjAnime
            return;
    L1dcbba0:
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de02d0;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dcbbb8)) // GetPackFile
            return;
    L1dcbbb8:
        r[4] = r[2];
        r[2].ud[0] = 0x1df0000;
        r[5].ud[0] = 0x1defeb0;
        r[6].ud[0] = 2;
        r[7] = {};
        r[8] = {};
        if (call.callGuest(8, 0x1262b0, 0x1dcbbd8)) // LoadMDSFile
            return;
    L1dcbbd8:
        r[16] = r[2];
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x1d0);
        r[6].ud[0] = 1;
        r[7].ud[0] = 0x40;
        if (call.callGuest(8, 0x128b50, 0x1dcbbf4)) // CFrame::SetAttr
            return;
    L1dcbbf4:
        r[4] = r[16];
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x125ef0, 0x1dcbc04)) // SetFrameAttr
            return;
    L1dcbc04:
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = 0x1e1a450;
        r[5] = r[16];
        r[6] = {};
        r[7] = {};
        if (call.callGuest(8, 0x1438f0, 0x1dcbc20)) // CMap::SetObject
            return;
    L1dcbc20:
        r[17] = r[2];
        DC_MEMBER(FVector3, x, call.ram, call.sp() + 0x280) = 0;
        DC_MEMBER(FVector3, y, call.ram, call.sp() + 0x284) = 0;
        DC_MEMBER(FVector3, z, call.ram, call.sp() + 0x288) = 0;
        r[4] = r[17];
        r[5].ud[0] = sx(call.sp() + 0x280);
        r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, setPositionVec, call.ram, DC_FIELD(CMapObject, vtable, call.ram, r[2].uw[0]) + 0x10));
        if (call.callGuest(8, r[25].uw[0], 0x1dcbc48))
            return;
    L1dcbc48:
        DC_MEMBER(FVector3, x, call.ram, call.sp() + 0x290) = 0;
        DC_MEMBER(FVector3, y, call.ram, call.sp() + 0x294) = 0;
        DC_MEMBER(FVector3, z, call.ram, call.sp() + 0x298) = 0;
        r[4] = r[17];
        r[5].ud[0] = sx(call.sp() + 0x290);
        r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, setRotationVec, call.ram, DC_FIELD(CMapObject, vtable, call.ram, r[17].uw[0]) + 0x2c));
        if (call.callGuest(8, r[25].uw[0], 0x1dcbc6c))
            return;
    L1dcbc6c:
        if (call.callGuest(8, 0x153f70, 0x1dcbc74)) // wait_now_loading_vsync
            return;
    L1dcbc74:
        r[1].ud[0] = 0x1e50000;
        pathDataBuffer(call.ram).used = 0;
        world().titleSceneSlot = 0xffffffff;
        r[2].ud[0] = 0x1de0000;
        r[2].ud[0] = 0x1ddb240;
        r[3].ud[0] = sx(call.sp() + 0x250);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        r[16] = {};
        goto L1dcbd3c;
        for (;;)
        {
        L1dcbca4:
            r[2].ud[0] = 0x11b0;
            r[17].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
            r[2].ud[0] = 0x1e50000;
            r[4].ud[0] = sx(0x1e4c3f0u + r[17].uw[0]);
            r[5].ud[0] = sx(world().readBuffer);
            r[6].ud[0] = sx(DC_ELEMENT(TitleInitProcAFrame, packNames2, call.ram, ((r[16].uw[0] << 2) + call.sp()) + 0x250));
            r[2].ud[0] = 0x1e50000;
            r[7].ud[0] = 0x1e50ac0;
            r[8] = {};
            if (call.callGuest(8, 0x1397f0, 0x1dcbcdc)) // CCharacter::LoadPackData
                return;
        L1dcbcdc:
            r[3].ud[0] = 0x3f800000;
            r[2].ud[0] = 0x1e50000;
            r[2].ud[0] = sx(0x1e4c6e0u + r[17].uw[0]);
            DC_MEMBER(CCharacter, motionFrame, call.ram, r[2].uw[0]) = r[3].uw[0];
            r[2].ud[0] = 0x1e50000;
            r[2].ud[0] = sx(0x1e4c6e8u + r[17].uw[0]);
            DC_MEMBER(CCharacter, motionSpeed, call.ram, r[2].uw[0]) = r[3].uw[0];
            r[2].ud[0] = 0x1e50000;
            r[2].ud[0] = sx(0x1e4c6f4u + r[17].uw[0]);
            DC_MEMBER(CCharacter, stepMotion, call.ram, r[2].uw[0]) = 0;
            r[2].ud[0] = 0x1e50000;
            r[2].ud[0] = sx(0x1e4c6f8u + r[17].uw[0]);
            DC_MEMBER(CCharacter, lastMotion, call.ram, r[2].uw[0]) = 0;
            r[2].ud[0] = 0x1e30000;
            r[3].ud[0] = 0x1e2e680;
            r[2].ud[0] = 0x1e50000;
            r[2].ud[0] = sx(0x1e4c700u + r[17].uw[0]);
            DC_MEMBER(CCharacter, motionCamera, call.ram, r[2].uw[0]) = r[3].uw[0];
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1dcbd3c:
            r[2].ud[0] = sd(r[16].ud[0]) < 4 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1dcbca4))
                return;
        }
        if (call.callGuest(8, 0x153f70, 0x1dcbd50)) // wait_now_loading_vsync
            return;
    L1dcbd50:
        r[2].ud[0] = 0x1de0000;
        r[4].ud[0] = 0x1de02e0;
        if (call.callGuest(8, 0x1db1400, 0x1dcbd60)) // OPAnalyz
            return;
    L1dcbd60:
        if (call.callGuest(8, 0x1db2930, 0x1dcbd68)) // OPMdsLoad
            return;
    L1dcbd68:
        call.close(0x2a0, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dcb560, 0x1dcb584, 0x1dcb594, 0x1dcb5c8, 0x1dcb5e4, 0x1dcb600, 0x1dcb61c, 0x1dcb638,
                              0x1dcb654, 0x1dcb670, 0x1dcb68c, 0x1dcb6a8, 0x1dcb6c0, 0x1dcb6d8, 0x1dcb73c, 0x1dcb7a4,
                              0x1dcb7b0, 0x1dcb7d8, 0x1dcb76c, 0x1dcb868, 0x1dcb8a8, 0x1dcb8b4, 0x1dcb8dc, 0x1dcb930,
                              0x1dcb874, 0x1dcb990, 0x1dcb9b0, 0x1dcb9c0, 0x1dcb9d0, 0x1dcb9dc, 0x1dcb9f4, 0x1dcba14,
                              0x1dcba34, 0x1dcba44, 0x1dcba60, 0x1dcba88, 0x1dcbaac, 0x1dcbaf4, 0x1dcbb2c, 0x1dcbb64,
                              0x1dcbba0, 0x1dcbbb8, 0x1dcbbd8, 0x1dcbbf4, 0x1dcbc04, 0x1dcbc20, 0x1dcbc48, 0x1dcbc6c,
                              0x1dcbc74, 0x1dcbcdc, 0x1dcbca4, 0x1dcbd50, 0x1dcbd60, 0x1dcbd68);
    DC_OVERLAY_WAITS(title, 0x1dcb560);

    // void DrawProcB(): the title's scene B drawn.
    DC_OVERLAY_FUNCTION(title, 0x1dccd20, "DrawProcB__Fv", void, DrawProcB, ())
    {
        Frame<0x100> frame;
        World &w = world();
        CTextureManager_ReloadTexture(0x1c75870, 0, 10);
        CMap_Draw(0x1e1ba30);
        CMap_Draw(0x1e1a450);
        WaterProcess_title();
        CTextureManager_ReloadTexture(0x1c75870, 0, 23);
        Pointer<CTexture> texture2(CTextureManager_GetTexture2(0x1c75870, 0x1de0488, -1));
        MGBeginDrawShadow(int(texture2->tex0));
        for (int i = 0; turn(i < 9); i++)
        {
            if (Pointer<CScriptActor>((((((i << 1) + i) << 2) + i) << 2) + 0x1e2e9f0)->on)
            {
                int n = i * 4528 + 0x1defee0;
                CCharacter_ShadowStep(n);
                CCharacter_DrawShadow(n);
            }
        }
        MGEndDrawShadow(52);
        for (int i2 = 0; turn(i2 < 9); i2++)
        {
            if (Pointer<CScriptActor>((((((i2 << 1) + i2) << 2) + i2) << 2) + 0x1e2e9f0)->on)
            {
                sceVu0CopyMatrix(frame + 0x50, 0x251b80);
                sceVu0CopyMatrix(frame + 0x90, 0x251bc0);
                if (!i2 && titleScript().step == 6)
                    AtraLight();
                Pointer<CharaTexLoad> charaTexLoad(i2 + 0x1e3d010);
                CTextureManager_ReloadTexture(0x1c75870, 0, int8_t(charaTexLoad->texSlot[0]));
                int n2 = i2 * 4528 + 0x1defee0;
                CCharacter_TextureAnime(n2, int8_t(*Pointer<uint8_t>(charaTexLoad.address)));
                CCharacter_Step(n2);
                CCharacter_ClothStep(n2, 0);
                CCharacter_Draw(n2);
                sceVu0CopyMatrix(0x251b80, frame + 0x50);
                sceVu0CopyMatrix(0x251bc0, frame + 0x90);
                MGSetPLight(0x251b80, 0x251bc0);
            }
        }
        CTextureManager_ReloadTexture(0x1c75870, GetVif1Packet(), 0);
        if (titleScript().step == 4)
        {
            sceVu0CopyVector(frame + 0xd0, opChara(g_machine.ram, 0).rootFrame + 544);
            CRunEffect_Lighting(0x1e51540, 1);
            int fptosi2 = fptosi(asFloat(opChara(g_machine.ram, 0).motionFrame));
            if ((fptosi2 >= 73 && fptosi2 < 74) || (fptosi2 >= 83 && fptosi2 < 84))
                CRunEffect_Set(0x1e51540, frame + 0xd0);
            CRunEffect_Step(0x1e51540);
            CRunEffect_Draw(0x1e51540);
        }
        w.titleCamera = Member(CCharacter, rootFrame, uint32_t(w.titleSceneSlot * 4528 + 0x1e4c4ac));
        sceVu0CopyVector(frame + 0xe0, w.titleCamera + 544);
        CFireOmni_FireStep(0x1e2e980);
        CFireOmni_FireCreate(0x1e2e980);
        for (int i3 = 0; turn(i3 < int(w.opObjCount)); i3++)
        {
            int n3 = i3 << 4;
            Float f = asFloat(Member(FVector, z, uint32_t(n3 + 0x1e1d728))) / 10.0f;
            Float f2 = asFloat(Member(FVector, y, uint32_t(n3 + 0x1e1d724))) / 10.0f;
            titleFire().posX = (10.0f * (asFloat(Pointer<FVector>(n3 + 0x1e1d720)->x) / 10.0f)).bits;
            titleFire().posY = (10.0f * f2).bits;
            titleFire().posZ = (10.0f * f).bits;
            titleFire().posW = 0x3f800000;
            CFireOmni_DrawFire(0x1e2e980, 1, 1, 0x1e2e680, frame + 0xe0, asFloat(Element(OpFires, size, uint32_t((i3 << 2) + 0x1e1dd20))), 3, 15.0f);
        }
        CTextureManager_ReloadTexture(0x1c75870, 0, 22);
        int n4 = frame + 0xf8;
        *Pointer<uint64_t>(n4) = *Pointer<uint64_t>(0x2a2280);
        DepthOfField(n4, 2, 32, 0);
    }

    // void DrawProcC(): the title's scene C drawn.
    DC_OVERLAY_FUNCTION(title, 0x1dcdae0, "DrawProcC__Fv", void, DrawProcC, ())
    {
        Frame<0x60> frame;
        World &w = world();
        CTextureManager_ReloadTexture(0x1c75870, 0, 10);
        for (int i = 0; turn(i < 26); i++)
        {
            Pointer<CMapObject> mapObject((((i << 4) - i) << 4) + 0x1e1f6b0);
            callAt<void>(Pointer<CObjectFrameVtbl>(mapObject->vtable)->draw, int(mapObject.address));
        }
        WaterProcess_title();
        CTextureManager_ReloadTexture(0x1c75870, 0, 23);
        Pointer<CTexture> texture2(CTextureManager_GetTexture2(0x1c75870, 0x1de0488, -1));
        MGBeginDrawShadow(int(texture2->tex0));
        for (int i2 = 0; turn(i2 < 9); i2++)
        {
            if (Pointer<CScriptActor>((((((i2 << 1) + i2) << 2) + i2) << 2) + 0x1e2e9f0)->on)
            {
                int n = i2 * 4528 + 0x1defee0;
                CCharacter_ShadowStep(n);
                CCharacter_DrawShadow(n);
            }
        }
        MGEndDrawShadow(52);
        for (int i3 = 0; turn(i3 < 9); i3++)
        {
            if (Pointer<CScriptActor>((((((i3 << 1) + i3) << 2) + i3) << 2) + 0x1e2e9f0)->on)
            {
                CTextureManager_ReloadTexture(0x1c75870, 0, int8_t(Element(CharaTexLoad, texSlot, uint32_t(i3 + 0x1e3d010))));
                int n2 = i3 * 4528 + 0x1defee0;
                CCharacter_Step(n2);
                CCharacter_ClothStep(n2, 0);
                CCharacter_Draw(n2);
            }
        }
        CTextureManager_ReloadTexture(0x1c75870, GetVif1Packet(), 0);
        w.titleCamera = Member(CCharacter, rootFrame, uint32_t(w.titleSceneSlot * 4528 + 0x1e4c4ac));
        sceVu0CopyVector(frame + 0x40, w.titleCamera + 544);
        CFireOmni_FireStep(0x1e2e980);
        CFireOmni_FireCreate(0x1e2e980);
        for (int i4 = 0; turn(i4 < int(w.opObjCount)); i4++)
        {
            int n3 = i4 << 4;
            Float f = asFloat(Member(FVector, z, uint32_t(n3 + 0x1e1d728))) / 10.0f;
            Float f2 = asFloat(Member(FVector, y, uint32_t(n3 + 0x1e1d724))) / 10.0f;
            titleFire().posX = (10.0f * (asFloat(Pointer<FVector>(n3 + 0x1e1d720)->x) / 10.0f)).bits;
            titleFire().posY = (10.0f * f2).bits;
            titleFire().posZ = (10.0f * f).bits;
            titleFire().posW = 0x3f800000;
            CFireOmni_DrawFire(0x1e2e980, 1, 1, 0x1e2e680, frame + 0x40, asFloat(Element(OpFires, size, uint32_t((i4 << 2) + 0x1e1dd20))), 2, 15.0f);
        }
        CTextureManager_ReloadTexture(0x1c75870, 0, 22);
        int n4 = frame + 0x58;
        *Pointer<uint64_t>(n4) = *Pointer<uint64_t>(0x2a2288);
        DepthOfField(n4, 2, 32, 0);
    }

    // void DrawProcH(): the title's scene H drawn.
    DC_OVERLAY_FUNCTION(title, 0x1dd08e0, "DrawProcH__Fv", void, DrawProcH, ())
    {
        Frame<0x60> frame;
        World &w = world();
        CTextureManager_ReloadTexture(0x1c75870, 0, 10);
        CMap_Draw(0x1e1ba30);
        CMap_Draw(0x1e1a450);
        if (titleScript().actors[3].on)
        {
            CTextureManager_ReloadTexture(0x1c75870, 0, int8_t(titleCharaTex().texSlot[3]));
            CCharacter_Step(0x1df33f0);
            CCharacter_ClothStep(0x1df33f0, 0);
            CCharacter_Draw(0x1df33f0);
        }
        CTextureManager_ReloadTexture(0x1c75870, 0, 23);
        Pointer<CTexture> texture2(CTextureManager_GetTexture2(0x1c75870, 0x1de0488, -1));
        MGBeginDrawShadow(int(texture2->tex0));
        for (int i = 0; turn(i < 9); i++)
        {
            if (Pointer<CScriptActor>((((((i << 1) + i) << 2) + i) << 2) + 0x1e2e9f0)->on)
            {
                int n = i * 4528 + 0x1defee0;
                CCharacter_ShadowStep(n);
                CCharacter_DrawShadow(n);
            }
        }
        MGEndDrawShadow(52);
        for (int i2 = 0; turn(i2 < 9); i2++)
        {
            if (i2 != 3 && Pointer<CScriptActor>((((((i2 << 1) + i2) << 2) + i2) << 2) + 0x1e2e9f0)->on)
            {
                CTextureManager_ReloadTexture(0x1c75870, 0, int8_t(Element(CharaTexLoad, texSlot, uint32_t(i2 + 0x1e3d010))));
                int n2 = i2 * 4528 + 0x1defee0;
                CCharacter_Step(n2);
                CCharacter_ClothStep(n2, 0);
                CCharacter_Draw(n2);
            }
        }
        CTextureManager_ReloadTexture(0x1c75870, GetVif1Packet(), 0);
        w.titleCamera = Member(CCharacter, rootFrame, uint32_t(w.titleSceneSlot * 4528 + 0x1e4c4ac));
        sceVu0CopyVector(frame + 0x40, w.titleCamera + 544);
        CFireOmni_FireStep(0x1e2e980);
        CFireOmni_FireCreate(0x1e2e980);
        for (int i3 = 0; turn(i3 < int(w.opObjCount)); i3++)
        {
            int n3 = i3 << 4;
            Float f = asFloat(Member(FVector, z, uint32_t(n3 + 0x1e1d728))) / 10.0f;
            Float f2 = asFloat(Member(FVector, y, uint32_t(n3 + 0x1e1d724))) / 10.0f;
            titleFire().posX = (10.0f * (asFloat(Pointer<FVector>(n3 + 0x1e1d720)->x) / 10.0f)).bits;
            titleFire().posY = (10.0f * f2).bits;
            titleFire().posZ = (10.0f * f).bits;
            titleFire().posW = 0x3f800000;
            CFireOmni_DrawFire(0x1e2e980, 1, 1, 0x1e2e680, frame + 0x40, asFloat(Element(OpFires, size, uint32_t((i3 << 2) + 0x1e1dd20))), 3, 15.0f);
        }
        CTextureManager_ReloadTexture(0x1c75870, 0, 22);
        int n4 = frame + 0x58;
        *Pointer<uint64_t>(n4) = *Pointer<uint64_t>(0x2a22c0);
        DepthOfField(n4, 2, 32, 0);
    }

    // void SetObjAnime(char *, CFrameVu1 *, float *, float *): an object's animation set (opObjAnimeCount).
    DC_OVERLAY_FUNCTION(title, 0x1dcaec0, "SetObjAnime__FPcP9CFrameVu1PfPf", void, SetObjAnime, (int a0, int a1, Pointer<FVector> a2, Pointer<FVector> a3))
    {
        World &w = world();
        int opObjAnimeCount = w.opObjAnimeCount;
        OBJ_ANIME_SEQ_Initialize((((opObjAnimeCount << 3) + opObjAnimeCount) << 4) + 0x1e1c520);
        int opObjAnimeCount2 = w.opObjAnimeCount;
        int n = ((opObjAnimeCount2 << 3) + opObjAnimeCount2) << 4;
        Member(ObjAnimeSeq, type, uint32_t(n + 0x1e1c530)) = 0;
        Member(ObjAnimeSeq, mode, uint32_t(n + 0x1e1c534)) = 0;
        Member(ObjAnimeSeq, start[0], uint32_t(n + 0x1e1c540)) = a2->x;
        Member(ObjAnimeSeq, start[1], uint32_t(n + 0x1e1c544)) = a2->y;
        Member(ObjAnimeSeq, start[2], uint32_t(n + 0x1e1c548)) = a2->z;
        Member(ObjAnimeSeq, speed[0], uint32_t(n + 0x1e1c560)) = a3->x;
        Member(ObjAnimeSeq, speed[1], uint32_t(n + 0x1e1c564)) = a3->y;
        Member(ObjAnimeSeq, speed[2], uint32_t(n + 0x1e1c568)) = a3->z;
        at_105568(n + 0x1e1c520);
        int opObjAnimeCount3 = w.opObjAnimeCount;
        InitObjAnime(a1, (((opObjAnimeCount3 << 3) + opObjAnimeCount3) << 4) + 0x1e1c520);
        w.opObjAnimeCount++;
    }

    // void InitProcB(): the title's scene B set up: its objects (opObjCount, opObjAnimeCount), its slot
    // (titleSceneSlot), models and camera.
    DC_OVERLAY_FUNCTION(title, 0x1dcc570, "InitProcB__Fv", void, InitProcB, ())
    {
        Frame<0x240> frame;
        World &w = world();
        int i = 0x1ddb2b0;
        int i2 = frame + 0x30;
        int i3 = 5;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            Quad quad2 = *Pointer<Quad>(i + 16);
            i += 32;
            i3--;
            *Pointer<Quad>(i2) = quad;
            *Pointer<Quad>(i2 + 16) = quad2;
            i2 += 32;
        } while (turn(i3 > 0));
        *Pointer<uint64_t>(i2) = *Pointer<uint64_t>(i);
        Member(TitleInitProcBFrame, textures[4].name, frame + 0x60) = GetPackFile2(w.readBuffer, 0x1de0210, 0);
        Member(TitleInitProcBFrame, textures[5].name, frame + 0x6c) = GetPackFile2(w.readBuffer, 0x1de0220, 0);
        Member(TitleInitProcBFrame, textures[6].name, frame + 0x78) = GetPackFile2(w.readBuffer, 0x1de03a8, 0);
        Member(TitleInitProcBFrame, textures[7].name, frame + 0x84) = GetPackFile2(w.readBuffer, 0x1de0230, 0);
        Member(TitleInitProcBFrame, textures[8].name, frame + 0x90) = GetPackFile2(w.readBuffer, 0x1de03b8, 0);
        Member(TitleInitProcBFrame, textures[9].name, frame + 0x9c) = GetPackFile2(w.readBuffer, 0x1de03c8, 0);
        Member(TitleInitProcBFrame, textures[10].name, frame + 0xa8) = GetPackFile2(w.readBuffer, 0x1de03d8, 0);
        Member(TitleInitProcBFrame, textures[11].name, frame + 0xb4) = GetPackFile2(w.readBuffer, 0x1de03e8, 0);
        Member(TitleInitProcBFrame, textures[12].name, frame + 0xc0) = GetPackFile2(w.readBuffer, 0x1de03f8, 0);
        CTextureManager_Initialize(0x1c75870, 16352);
        CTextureManager_LoadTextureBlock2(0x1c75870, -1, frame + 0x30);
        titleCharaTex().texSlot[0] = 1;
        titleCharaTex().texSlot[1] = 2;
        titleCharaTex().texSlot[2] = 3;
        titleCharaTex().texSlot[3] = 4;
        titleCharaTex().texSlot[7] = 8;
        titleCharaTex().texSlot[8] = 9;
        *Pointer<Quad>(frame + 0xe0) = *Pointer<Quad>(0x1ddb360);
        charaDataBuffer().used = 0;
        for (int i4 = 0; turn(i4 < 30); i4++)
            CTexAnimeData_Initialize((((((i4 << 2) + i4) << 1) + i4) << 3) + 0x1e50af0);
        CCharacter_InitializeTexAnime(0x1df33f0, 0x1e50af0, 30);
        CCharacter_TexAnimeOn(0x1df33f0, 0);
        CCharacter_LoadPackData(0x1defee0, w.readBuffer, 0x1de0408, 0x1e3d020, 0);
        CCharacter_LoadPackData(0x1defee0, w.readBuffer, 0x1de0418, 0x1e3d020, 0);
        for (int i5 = 0; turn(i5 < 4); i5++)
        {
            int n = i5 * 4528;
            CCharacter_LoadPackData(n + 0x1defee0, w.readBuffer, Pointer<TitleInitProcBFrame>(frame + 0)->packNames[i5], 0x1e3d020, 0);
            CFrameAttr_construct(frame + 0xf0);
            Member(FrameAttributes, scissor, frame + 0xf8) = 0;
            CFrame_SetAttr(Member(CCharacter, rootFrame, uint32_t(n + 0x1deff9c)), frame + 0xf0, 1, 4);
            Member(CCharacter, motionFrame, uint32_t(n + 0x1df01d0)) = Float(1.0f).bits;
            Member(CCharacter, motionSpeed, uint32_t(n + 0x1df01d8)) = *Pointer<uint32_t>(0x2a18f0);
            Member(CCharacter, stepMotion, uint32_t(n + 0x1df01e4)) = 0;
            Member(CCharacter, lastMotion, uint32_t(n + 0x1df01e8)) = 0;
        }
        opChara(g_machine.ram, 1).motionFrame = Float(10.0f).bits;
        opChara(g_machine.ram, 2).motionFrame = Float(30.0f).bits;
        opChara(g_machine.ram, 0).clothWind = 0x1e3ccc0;
        CCharacter_LoadPackData(0x1df7ab0, w.readBuffer, 0x1de0428, 0x1e3d020, 0);
        CCharacter_LoadPackData(0x1df8c60, w.readBuffer, 0x1de0438, 0x1e3d020, 0);
        w.opObjCount = 0;
        w.opObjAnimeCount = 0;
        mapDataBuffer().used = 0;
        CMap_Initialize(0x1e1ba30);
        CMap_Initialize(0x1e1a450);
        CFrameAttr_construct(frame + 0x150);
        int loadMDSFile2 = LoadMDSFile2(GetPackFile2(w.readBuffer, 0x1de0448, 0), 0x1defeb0, 2, 0, 0);
        Member(FrameAttributes, renderByte, frame + 0x15c) = 1;
        CFrame_SetAttr(loadMDSFile2, frame + 0x150, 1, 64);
        SetFrameAttr(loadMDSFile2, 1);
        Pointer<CMapObject> setObject(CMap_SetObject(0x1e1ba30, loadMDSFile2, 0, 0));
        Pointer<FVector3>(frame + 0x200)->x = 0;
        Member(FVector3, y, frame + 0x204) = 0;
        Member(FVector3, z, frame + 0x208) = 0;
        callAt<void>(Pointer<CObjectFrameVtbl>(setObject->vtable)->setPositionVec, int(setObject.address), int(frame + 0x200));
        Pointer<FVector3>(frame + 0x210)->x = 0;
        Member(FVector3, y, frame + 0x214) = 0;
        Member(FVector3, z, frame + 0x218) = 0;
        callAt<void>(Pointer<CObjectFrameVtbl>(setObject->vtable)->setRotationVec, int(setObject.address), int(frame + 0x210));
        int loadMDSFile22 = LoadMDSFile2(GetPackFile2(w.readBuffer, 0x1de0458, 0), 0x1defeb0, 2, 0, 0);
        CFrame_SetAttr(loadMDSFile22, frame + 0x150, 1, 64);
        SetFrameAttr(loadMDSFile22, 1);
        Pointer<CMapObject> setObject2(CMap_SetObject(0x1e1a450, loadMDSFile22, 0, 0));
        Pointer<FVector3>(frame + 0x220)->x = 0;
        Member(FVector3, y, frame + 0x224) = 0;
        Member(FVector3, z, frame + 0x228) = 0;
        callAt<void>(Pointer<CObjectFrameVtbl>(setObject2->vtable)->setPositionVec, int(setObject2.address), int(frame + 0x220));
        Pointer<FVector3>(frame + 0x230)->x = 0;
        Member(FVector3, y, frame + 0x234) = 0;
        Member(FVector3, z, frame + 0x238) = 0;
        callAt<void>(Pointer<CObjectFrameVtbl>(setObject2->vtable)->setRotationVec, int(setObject2.address), int(frame + 0x230));
        pathDataBuffer().used = 0;
        w.titleSceneSlot = -1;
        *Pointer<Quad>(frame + 0x1b0) = *Pointer<Quad>(0x1ddb370);
        for (int i6 = 0; turn(i6 < 3); i6++)
        {
            int n2 = i6 * 4528;
            CCharacter_LoadPackData(n2 + 0x1e4c3f0, w.readBuffer, Pointer<TitleInitProcBFrame>(frame + 0)->packNames2[i6], 0x1e50ac0, 0);
            Member(CCharacter, motionFrame, uint32_t(n2 + 0x1e4c6e0)) = Float(1.0f).bits;
            Member(CCharacter, motionSpeed, uint32_t(n2 + 0x1e4c6e8)) = Float(1.0f).bits;
            Member(CCharacter, stepMotion, uint32_t(n2 + 0x1e4c6f4)) = 0;
            Member(CCharacter, lastMotion, uint32_t(n2 + 0x1e4c6f8)) = 0;
            Member(CCharacter, motionCamera, uint32_t(n2 + 0x1e4c700)) = 0x1e2e680;
        }
        w.opObjCount = 0;
        w.opObjAnimeCount = 0;
        OPAnalyz(0x1de0470);
        OPMdsLoad();
        int n3 = frame + 0x1c0;
        *Pointer<Quad>(n3) = *Pointer<Quad>(0x1ddb380);
        int n4 = frame + 0x1d0;
        *Pointer<Quad>(n4) = *Pointer<Quad>(0x1ddb390);
        int n5 = frame + 0x1e0;
        *Pointer<Quad>(n5) = *Pointer<Quad>(0x1ddb3a0);
        int n6 = frame + 0x1f0;
        *Pointer<Quad>(n6) = *Pointer<Quad>(0x1ddb3b0);
        CWater_SetVertex(0x1e3ccf0, n3, n4, n5, n6);
        CFrame_SetPosition2(0x1e3cda0, 0.0f, -4.0f, 0.0f);
        CWater_SetSize(0x1e3ccf0, 24, 24, 0x1e50ad0);
        CWater_SetParam(0x1e3ccf0, asFloat(*Pointer<uint32_t>(0x2a1870)), asFloat(*Pointer<uint32_t>(0x2a18e8)), 0.0f, 2.0f);
        CWater_SetColor(0x1e3ccf0, 100, 110, 120, 128);
    }

    // void InitProcC(): the title's scene C set up: its objects (opObjCount, opObjAnimeCount), its slot
    // (titleSceneSlot), models and camera.
    DC_OVERLAY_FUNCTION(title, 0x1dcd460, "InitProcC__Fv", void, InitProcC, ())
    {
        Frame<0x430> frame;
        World &w = world();
        int i = 0x1ddb3c0;
        int i2 = frame + 0x60;
        int i3 = 9;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            i += 16;
            i3--;
            *Pointer<Quad>(i2) = quad;
            i2 += 16;
        } while (turn(i3 > 0));
        Member(TitleInitProcCFrame, textures[4].name, frame + 0x90) = GetPackFile2(w.readBuffer, 0x1de0210, 0);
        Member(TitleInitProcCFrame, textures[5].name, frame + 0x9c) = GetPackFile2(w.readBuffer, 0x1de0220, 0);
        Member(TitleInitProcCFrame, textures[6].name, frame + 0xa8) = GetPackFile2(w.readBuffer, 0x1de05e0, 0);
        Member(TitleInitProcCFrame, textures[7].name, frame + 0xb4) = GetPackFile2(w.readBuffer, 0x1de05f0, 0);
        Member(TitleInitProcCFrame, textures[8].name, frame + 0xc0) = GetPackFile2(w.readBuffer, 0x1de0600, 0);
        Member(TitleInitProcCFrame, textures[9].name, frame + 0xcc) = GetPackFile2(w.readBuffer, 0x1de0230, 0);
        Member(TitleInitProcCFrame, textures[10].name, frame + 0xd8) = GetPackFile2(w.readBuffer, 0x1de0610, 0);
        CTextureManager_DeleteTextureBlock(0x1c75870, 0);
        CTextureManager_CleanUpBuffer(0x1c75870);
        CTextureManager_Initialize(0x1c75870, 16352);
        CTextureManager_LoadTextureBlock2(0x1c75870, -1, frame + 0x60);
        titleCharaTex().texSlot[0] = 1;
        titleCharaTex().texSlot[8] = 9;
        charaDataBuffer().used = 0;
        CCharacter_LoadPackData(0x1defee0, w.readBuffer, 0x1de0408, 0x1e3d020, 0);
        CFrameAttr_construct(frame + 0xf0);
        int n = frame + 0xf8;
        Member(FrameAttributes, scissor, uint32_t(n)) = 0;
        CFrame_SetAttr(opChara(g_machine.ram, 0).rootFrame, frame + 0xf0, 1, 4);
        opChara(g_machine.ram, 0).motionFrame = Float(10.0f).bits;
        opChara(g_machine.ram, 0).motionSpeed = *Pointer<uint32_t>(0x2a18f0);
        opChara(g_machine.ram, 0).stepMotion = 0;
        opChara(g_machine.ram, 0).lastMotion = 0;
        CCharacter_FootSoundEnable(0x1defee0, 0);
        opChara(g_machine.ram, 0).clothWind = 0x1e3ccc0;
        CCharacter_LoadPackData(0x1df8c60, w.readBuffer, 0x1de0618, 0x1e3d020, 0);
        Member(FrameAttributes, scissor, uint32_t(n)) = 0;
        CFrame_SetAttr(opChara(g_machine.ram, 8).rootFrame, frame + 0xf0, 1, 4);
        opChara(g_machine.ram, 8).motionFrame = Float(1.0f).bits;
        opChara(g_machine.ram, 8).motionSpeed = *Pointer<uint32_t>(0x2a18f0);
        opChara(g_machine.ram, 8).stepMotion = 0;
        opChara(g_machine.ram, 8).lastMotion = 0;
        int i4 = 0x1ddb450;
        int i5 = frame + 0x150;
        int i6 = 16;
        do
        {
            Quad quad2 = *Pointer<Quad>(i4);
            Quad quad3 = *Pointer<Quad>(i4 + 16);
            i4 += 32;
            i6--;
            *Pointer<Quad>(i5) = quad2;
            *Pointer<Quad>(i5 + 16) = quad3;
            i5 += 32;
        } while (turn(i6 > 0));
        *Pointer<uint64_t>(i5) = *Pointer<uint64_t>(i4);
        w.opObjCount = 0;
        w.opObjAnimeCount = 0;
        mapDataBuffer().used = 0;
        CFrameAttr_construct(frame + 0x360);
        for (int i7 = 0; turn(i7 < 26); i7++)
        {
            int n2 = ((i7 << 2) + i7) << 2;
            int loadMDSFile2 = LoadMDSFile2(GetPackFile2(w.readBuffer, Pointer<TitleInitProcCFrame>(n2 + (frame + 0))->objects[0].name, 0), 0x1defeb0, 2, 0, 0);
            Member(FrameAttributes, renderByte, frame + 0x36c) = 1;
            CFrame_SetAttr(loadMDSFile2, frame + 0x360, 1, 64);
            SetFrameAttr(loadMDSFile2, 1);
            int n3 = ((i7 << 4) - i7) << 4;
            Pointer<CMapObject> mapObject(n3 + 0x1e1f6b0);
            CMapObject_Initialize(mapObject);
            CObjectFrame_SetFrame(mapObject, loadMDSFile2, 0);
            Member(CMapObject, index, uint32_t(n3 + 0x1e1f798)) = 0;
            Member(CMapObject, category, uint32_t(n3 + 0x1e1f794)) = 0;
            Pointer<TitleInitProcCFrame> titleInitProcCFrame(n2 + (frame + 0));
            Float z = asFloat(titleInitProcCFrame->objects[0].z);
            Float y = asFloat(titleInitProcCFrame->objects[0].y);
            Pointer<FVector3>(frame + 0x410)->x = titleInitProcCFrame->objects[0].x;
            Member(FVector3, y, frame + 0x414) = y.bits;
            Member(FVector3, z, frame + 0x418) = z.bits;
            callAt<void>(Pointer<CObjectFrameVtbl>(mapObject->vtable)->setPositionVec, int(mapObject.address), int(frame + 0x410), 0);
            Float rotY = asFloat(Pointer<TitleInitProcCFrame>(n2 + (frame + 0))->objects[0].rotY);
            uint64_t fptodp2 = fptodp(rotY);
            uint64_t dpmul2 = dpmul(*Pointer<uint64_t>(0x2a1808), fptodp2);
            uint64_t dpdiv2 = dpdiv(dpmul2, litodp(180));
            dptofp(dpdiv2);
            Pointer<FVector3>(frame + 0x420)->x = 0;
            Member(FVector3, y, frame + 0x424) = dptofp(dpdiv2).bits;
            Member(FVector3, z, frame + 0x428) = 0;
            callAt<void>(Pointer<CObjectFrameVtbl>(mapObject->vtable)->setRotationVec, int(mapObject.address), int(frame + 0x420), Float(rotY));
        }
        pathDataBuffer().used = 0;
        w.titleSceneSlot = -1;
        *Pointer<Quad>(frame + 0x3c0) = *Pointer<Quad>(0x1ddb660);
        for (int i8 = 0; turn(i8 <= 0); i8++)
        {
            int n4 = i8 * 4528;
            CCharacter_LoadPackData(n4 + 0x1e4c3f0, w.readBuffer, Pointer<TitleInitProcCFrame>(frame + 0)->packNames[i8], 0x1e50ac0, 0);
            Member(CCharacter, motionFrame, uint32_t(n4 + 0x1e4c6e0)) = Float(1.0f).bits;
            Member(CCharacter, motionSpeed, uint32_t(n4 + 0x1e4c6e8)) = Float(1.0f).bits;
            Member(CCharacter, stepMotion, uint32_t(n4 + 0x1e4c6f4)) = 0;
            Member(CCharacter, lastMotion, uint32_t(n4 + 0x1e4c6f8)) = 0;
            Member(CCharacter, motionCamera, uint32_t(n4 + 0x1e4c700)) = 0x1e2e680;
        }
        w.opObjCount = 0;
        w.opObjAnimeCount = 0;
        OPAnalyz(0x1de0620);
        OPMdsLoad();
        int n5 = frame + 0x3d0;
        *Pointer<Quad>(n5) = *Pointer<Quad>(0x1ddb670);
        int n6 = frame + 0x3e0;
        *Pointer<Quad>(n6) = *Pointer<Quad>(0x1ddb680);
        int n7 = frame + 0x3f0;
        *Pointer<Quad>(n7) = *Pointer<Quad>(0x1ddb690);
        int n8 = frame + 0x400;
        *Pointer<Quad>(n8) = *Pointer<Quad>(0x1ddb6a0);
        CWater_SetVertex(0x1e3ccf0, n5, n6, n7, n8);
        CFrame_SetPosition2(0x1e3cda0, 0.0f, 0.0f, 0.0f);
        CWater_SetSize(0x1e3ccf0, 32, 32, 0x1e50ad0);
        CWater_SetParam(0x1e3ccf0, asFloat(*Pointer<uint32_t>(0x2a1870)), asFloat(*Pointer<uint32_t>(0x2a18e8)), 0.0f, 2.0f);
        CWater_SetColor(0x1e3ccf0, 128, 128, 128, 128);
    }

    // void InitProcD(): the title's scene D set up: its objects (opObjCount, opObjAnimeCount), its slot
    // (titleSceneSlot), models and camera.
    DC_OVERLAY_FUNCTION(title, 0x1dcde60, "InitProcD__Fv", void, InitProcD, ())
    {
        Frame<0x1c0> frame;
        World &w = world();
        int i = 0x1ddb6b0;
        int i2 = frame + 0x30;
        int i3 = 7;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            i += 16;
            i3--;
            *Pointer<Quad>(i2) = quad;
            i2 += 16;
        } while (turn(i3 > 0));
        *Pointer<uint64_t>(i2) = *Pointer<uint64_t>(i);
        Member(TitleInitProcDFrame, textures[3].name, frame + 0x54) = GetPackFile2(w.readBuffer, 0x1de0210, 0);
        Member(TitleInitProcDFrame, textures[4].name, frame + 0x60) = GetPackFile2(w.readBuffer, 0x1de0678, 0);
        Member(TitleInitProcDFrame, textures[5].name, frame + 0x6c) = GetPackFile2(w.readBuffer, 0x1de0230, 0);
        Member(TitleInitProcDFrame, textures[6].name, frame + 0x78) = GetPackFile2(w.readBuffer, 0x1de0688, 0);
        Member(TitleInitProcDFrame, textures[7].name, frame + 0x84) = GetPackFile2(w.readBuffer, 0x1de0698, 0);
        Member(TitleInitProcDFrame, textures[8].name, frame + 0x90) = GetPackFile2(w.readBuffer, 0x1de06a8, 0);
        CTextureManager_Initialize(0x1c75870, 16352);
        CTextureManager_LoadTextureBlock2(0x1c75870, -1, frame + 0x30);
        titleCharaTex().texSlot[0] = 1;
        titleCharaTex().texSlot[1] = 2;
        titleCharaTex().texSlot[2] = 2;
        titleCharaTex().texSlot[8] = 9;
        int n = frame + 0x1b0;
        Float name2 = asFloat(sceneDPackNames().name2);
        *Pointer<uint64_t>(n) = *Pointer<uint64_t>(0x1ddb728);
        Member(TitleInitProcDFrame, packNames[2], uint32_t(n + 8)) = name2.bits;
        charaDataBuffer().used = 0;
        for (int i4 = 0; turn(i4 < 30); i4++)
            CTexAnimeData_Initialize((((((i4 << 2) + i4) << 1) + i4) << 3) + 0x1e50af0);
        CCharacter_InitializeTexAnime(0x1defee0, 0x1e50af0, 30);
        CCharacter_LoadPackData(0x1defee0, w.readBuffer, 0x1de0408, 0x1e3d020, 0);
        for (int i5 = 0; turn(i5 < 3); i5++)
        {
            int n2 = i5 * 4528;
            CCharacter_LoadPackData(n2 + 0x1defee0, w.readBuffer, Pointer<TitleInitProcDFrame>(frame + 0)->packNames[i5], 0x1e3d020, 0);
            CFrameAttr_construct(frame + 0xb0);
            Member(FrameAttributes, scissor, frame + 0xb8) = 0;
            CFrame_SetAttr(Member(CCharacter, rootFrame, uint32_t(n2 + 0x1deff9c)), frame + 0xb0, 1, 4);
            Member(CCharacter, motionFrame, uint32_t(n2 + 0x1df01d0)) = Float(1.0f).bits;
            Member(CCharacter, motionSpeed, uint32_t(n2 + 0x1df01d8)) = *Pointer<uint32_t>(0x2a18f0);
            Member(CCharacter, stepMotion, uint32_t(n2 + 0x1df01e4)) = 0;
            Member(CCharacter, lastMotion, uint32_t(n2 + 0x1df01e8)) = 0;
        }
        opChara(g_machine.ram, 0).motionFrame = Float(10.0f).bits;
        opChara(g_machine.ram, 1).motionFrame = Float(10.0f).bits;
        opChara(g_machine.ram, 2).motionFrame = Float(10.0f).bits;
        CCharacter_LoadPackData(0x1df8c60, w.readBuffer, 0x1de06b8, 0x1e3d020, 0);
        CCharacter_TexAnimeOn(0x1defee0, 2);
        opChara(g_machine.ram, 0).clothWind = 0x1e3ccc0;
        w.opObjCount = 0;
        w.opObjAnimeCount = 0;
        mapDataBuffer().used = 0;
        CMap_Initialize(0x1e1ba30);
        CMap_Initialize(0x1e1a450);
        CMap_Initialize(0x1e1af40);
        CFrameAttr_construct(frame + 0x110);
        int loadMDSFile2 = LoadMDSFile2(GetPackFile2(w.readBuffer, 0x1de06c8, 0), 0x1defeb0, 2, 0, 0);
        Member(FrameAttributes, renderByte, frame + 0x11c) = 1;
        CFrame_SetAttr(loadMDSFile2, frame + 0x110, 1, 64);
        SetFrameAttr(loadMDSFile2, 1);
        Pointer<CMapObject> setObject(CMap_SetObject(0x1e1ba30, loadMDSFile2, 0, 0));
        Pointer<FVector3>(frame + 0x170)->x = 0;
        Member(FVector3, y, frame + 0x174) = 0;
        Member(FVector3, z, frame + 0x178) = 0;
        callAt<void>(Pointer<CObjectFrameVtbl>(setObject->vtable)->setPositionVec, int(setObject.address), int(frame + 0x170));
        Pointer<FVector3>(frame + 0x180)->x = 0;
        Member(FVector3, y, frame + 0x184) = 0;
        Member(FVector3, z, frame + 0x188) = 0;
        callAt<void>(Pointer<CObjectFrameVtbl>(setObject->vtable)->setRotationVec, int(setObject.address), int(frame + 0x180));
        int loadMDSFile22 = LoadMDSFile2(GetPackFile2(w.readBuffer, 0x1de06d8, 0), 0x1defeb0, 2, 0, 0);
        CFrame_SetAttr(loadMDSFile22, frame + 0x110, 1, 64);
        SetFrameAttr(loadMDSFile22, 1);
        Pointer<CMapObject> setObject2(CMap_SetObject(0x1e1a450, loadMDSFile22, 0, 0));
        Pointer<FVector3>(frame + 0x190)->x = 0;
        Member(FVector3, y, frame + 0x194) = 0;
        Member(FVector3, z, frame + 0x198) = 0;
        callAt<void>(Pointer<CObjectFrameVtbl>(setObject2->vtable)->setPositionVec, int(setObject2.address), int(frame + 0x190));
        Pointer<FVector3>(frame + 0x1a0)->x = 0;
        Member(FVector3, y, frame + 0x1a4) = 0;
        Member(FVector3, z, frame + 0x1a8) = 0;
        callAt<void>(Pointer<CObjectFrameVtbl>(setObject2->vtable)->setRotationVec, int(setObject2.address), int(frame + 0x1a0));
        pathDataBuffer().used = 0;
        w.titleSceneSlot = -1;
        Member(TitleInitProcDFrame, packNames2, frame + 0x1bc) = *Pointer<uint32_t>(0x2a2290);
        for (int i6 = 0; turn(i6 <= 0); i6++)
        {
            int n3 = i6 * 4528;
            CCharacter_LoadPackData(n3 + 0x1e4c3f0, w.readBuffer, Pointer<TitleInitProcDFrame>((i6 << 2) + (frame + 0))->packNames2, 0x1e50ac0, 0);
            Member(CCharacter, motionFrame, uint32_t(n3 + 0x1e4c6e0)) = Float(10.0f).bits;
            Member(CCharacter, motionSpeed, uint32_t(n3 + 0x1e4c6e8)) = Float(1.0f).bits;
            Member(CCharacter, stepMotion, uint32_t(n3 + 0x1e4c6f4)) = 0;
            Member(CCharacter, lastMotion, uint32_t(n3 + 0x1e4c6f8)) = 0;
            Member(CCharacter, motionCamera, uint32_t(n3 + 0x1e4c700)) = 0x1e2e680;
        }
        w.opObjCount = 0;
        w.opObjAnimeCount = 0;
        OPAnalyz(0x1de06f0);
        OPMdsLoad();
    }

    // void InitProcE(): the title's scene E set up: its objects (opObjCount, opObjAnimeCount), its slot
    // (titleSceneSlot), models and camera.
    DC_OVERLAY_FUNCTION(title, 0x1dce6a0, "InitProcE__Fv", void, InitProcE, ())
    {
        Frame<0x1b0> frame;
        World &w = world();
        int i = 0x1ddb740;
        int i2 = frame + 0x30;
        int i3 = 7;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            i += 16;
            i3--;
            *Pointer<Quad>(i2) = quad;
            i2 += 16;
        } while (turn(i3 > 0));
        *Pointer<uint64_t>(i2) = *Pointer<uint64_t>(i);
        Member(TitleInitProcEFrame, textures[3].name, frame + 0x54) = GetPackFile2(w.readBuffer, 0x1de0210, 0);
        Member(TitleInitProcEFrame, textures[4].name, frame + 0x60) = GetPackFile2(w.readBuffer, 0x1de0748, 0);
        Member(TitleInitProcEFrame, textures[5].name, frame + 0x6c) = GetPackFile2(w.readBuffer, 0x1de0230, 0);
        Member(TitleInitProcEFrame, textures[6].name, frame + 0x78) = GetPackFile2(w.readBuffer, 0x1de0688, 0);
        Member(TitleInitProcEFrame, textures[7].name, frame + 0x84) = GetPackFile2(w.readBuffer, 0x1de0758, 0);
        Member(TitleInitProcEFrame, textures[8].name, frame + 0x90) = GetPackFile2(w.readBuffer, 0x1de0768, 0);
        CTextureManager_Initialize(0x1c75870, 16352);
        CTextureManager_LoadTextureBlock2(0x1c75870, -1, frame + 0x30);
        titleCharaTex().texSlot[0] = 1;
        titleCharaTex().texSlot[1] = 2;
        *Pointer<uint64_t>(frame + 0x1a8) = *Pointer<uint64_t>(0x2a22a0);
        charaDataBuffer().used = 0;
        for (int i4 = 0; turn(i4 < 30); i4++)
            CTexAnimeData_Initialize((((((i4 << 2) + i4) << 1) + i4) << 3) + 0x1e50af0);
        CCharacter_InitializeTexAnime(0x1defee0, 0x1e50af0, 30);
        CCharacter_InitializeTexAnime(0x1df1090, 0x1e50af0, 30);
        CCharacter_LoadPackData(0x1defee0, w.readBuffer, 0x1de0408, 0x1e3d020, 0);
        for (int i5 = 0; turn(i5 < 2); i5++)
        {
            int n = i5 * 4528;
            CCharacter_LoadPackData(n + 0x1defee0, w.readBuffer, Pointer<TitleInitProcEFrame>(frame + 0)->packNames[i5], 0x1e3d020, 0);
            CFrameAttr_construct(frame + 0xb0);
            Member(FrameAttributes, scissor, frame + 0xb8) = 0;
            CFrame_SetAttr(Member(CCharacter, rootFrame, uint32_t(n + 0x1deff9c)), frame + 0xb0, 1, 4);
            Member(CCharacter, motionFrame, uint32_t(n + 0x1df01d0)) = Float(1.0f).bits;
            Member(CCharacter, motionSpeed, uint32_t(n + 0x1df01d8)) = *Pointer<uint32_t>(0x2a18f0);
            Member(CCharacter, stepMotion, uint32_t(n + 0x1df01e4)) = 0;
            Member(CCharacter, lastMotion, uint32_t(n + 0x1df01e8)) = 0;
        }
        CCharacter_TexAnimeOn(0x1defee0, 2);
        CCharacter_TexAnimeOn(0x1df1090, 1);
        opChara(g_machine.ram, 0).clothWind = 0x1e3ccc0;
        w.opObjCount = 0;
        w.opObjAnimeCount = 0;
        mapDataBuffer().used = 0;
        CMap_Initialize(0x1e1ba30);
        CMap_Initialize(0x1e1a450);
        CMap_Initialize(0x1e1af40);
        CFrameAttr_construct(frame + 0x110);
        int loadMDSFile2 = LoadMDSFile2(GetPackFile2(w.readBuffer, 0x1de0778, 0), 0x1defeb0, 2, 0, 0);
        Member(FrameAttributes, renderByte, frame + 0x11c) = 1;
        CFrame_SetAttr(loadMDSFile2, frame + 0x110, 1, 64);
        SetFrameAttr(loadMDSFile2, 1);
        Pointer<CMapObject> setObject(CMap_SetObject(0x1e1ba30, loadMDSFile2, 0, 0));
        Pointer<FVector3>(frame + 0x180)->x = 0;
        Member(FVector3, y, frame + 0x184) = 0;
        Member(FVector3, z, frame + 0x188) = 0;
        callAt<void>(Pointer<CObjectFrameVtbl>(setObject->vtable)->setPositionVec, int(setObject.address), int(frame + 0x180));
        Pointer<FVector3>(frame + 0x190)->x = 0;
        Member(FVector3, y, frame + 0x194) = 0;
        Member(FVector3, z, frame + 0x198) = 0;
        callAt<void>(Pointer<CObjectFrameVtbl>(setObject->vtable)->setRotationVec, int(setObject.address), int(frame + 0x190));
        callAt<void>(Pointer<CObjectFrameVtbl>(setObject->vtable)->frameObjectOnOff, int(setObject.address), int(0x1de0788), 0);
        pathDataBuffer().used = 0;
        w.titleSceneSlot = -1;
        *Pointer<Quad>(frame + 0x170) = *Pointer<Quad>(0x1ddb7c0);
        for (int i6 = 0; turn(i6 < 2); i6++)
        {
            int n2 = i6 * 4528;
            CCharacter_LoadPackData(n2 + 0x1e4c3f0, w.readBuffer, Pointer<TitleInitProcEFrame>(frame + 0)->packNames2[i6], 0x1e50ac0, 0);
            Member(CCharacter, motionFrame, uint32_t(n2 + 0x1e4c6e0)) = Float(1.0f).bits;
            Member(CCharacter, motionSpeed, uint32_t(n2 + 0x1e4c6e8)) = Float(1.0f).bits;
            Member(CCharacter, stepMotion, uint32_t(n2 + 0x1e4c6f4)) = 0;
            Member(CCharacter, lastMotion, uint32_t(n2 + 0x1e4c6f8)) = 0;
            Member(CCharacter, motionCamera, uint32_t(n2 + 0x1e4c700)) = 0x1e2e680;
        }
        w.opObjCount = 0;
        w.opObjAnimeCount = 0;
        OPAnalyz(0x1de0790);
        OPMdsLoad();
    }

    // void InitProcF(): the title's scene F set up: its objects (opObjCount, opObjAnimeCount), its slot
    // (titleSceneSlot), models and camera.
    DC_OVERLAY_FUNCTION(title, 0x1dcee10, "InitProcF__Fv", void, InitProcF, ())
    {
        Frame<0x1f0> frame;
        World &w = world();
        int i = 0x1ddb7d0;
        int i2 = frame + 0x30;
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
        } while (turn(i3 > 0));
        *Pointer<uint32_t>(i2) = *Pointer<uint32_t>(i);
        Member(TitleInitProcFFrame, textures[3].name, frame + 0x54) = GetPackFile2(w.readBuffer, 0x1de0210, 0);
        Member(TitleInitProcFFrame, textures[4].name, frame + 0x60) = GetPackFile2(w.readBuffer, 0x1de0828, 0);
        Member(TitleInitProcFFrame, textures[5].name, frame + 0x6c) = GetPackFile2(w.readBuffer, 0x1de0230, 0);
        Member(TitleInitProcFFrame, textures[6].name, frame + 0x78) = GetPackFile2(w.readBuffer, 0x1de0688, 0);
        Member(TitleInitProcFFrame, textures[7].name, frame + 0x84) = GetPackFile2(w.readBuffer, 0x1de0838, 0);
        Member(TitleInitProcFFrame, textures[8].name, frame + 0x90) = GetPackFile2(w.readBuffer, 0x1de0848, 0);
        Member(TitleInitProcFFrame, textures[9].name, frame + 0x9c) = GetPackFile2(w.readBuffer, 0x1de0858, 0);
        CTextureManager_Initialize(0x1c75870, 16352);
        CTextureManager_LoadTextureBlock2(0x1c75870, -1, frame + 0x30);
        titleCharaTex().texSlot[0] = 1;
        titleCharaTex().texSlot[1] = 2;
        titleCharaTex().texSlot[2] = 2;
        titleCharaTex().texSlot[3] = 2;
        titleCharaTex().texSlot[4] = 2;
        titleCharaTex().texSlot[5] = 3;
        titleCharaTex().texSlot[8] = 9;
        int n = frame + 0xc0;
        uint64_t names45 = sceneFPackNames().names45;
        *Pointer<Quad>(n) = *Pointer<Quad>(0x1ddb860);
        *Pointer<uint64_t>(n + 16) = names45;
        charaDataBuffer().used = 0;
        for (int i4 = 0; turn(i4 < 30); i4++)
            CTexAnimeData_Initialize((((((i4 << 2) + i4) << 1) + i4) << 3) + 0x1e50af0);
        CCharacter_InitializeTexAnime(0x1defee0, 0x1e50af0, 30);
        CCharacter_LoadPackData(0x1defee0, w.readBuffer, 0x1de0408, 0x1e3d020, 0);
        for (int i5 = 0; turn(i5 < 6); i5++)
        {
            int n2 = i5 * 4528;
            CCharacter_LoadPackData(n2 + 0x1defee0, w.readBuffer, Pointer<TitleInitProcFFrame>(frame + 0)->packNames[i5], 0x1e3d020, 0);
            CFrameAttr_construct(frame + 0xe0);
            Member(FrameAttributes, scissor, frame + 0xe8) = 0;
            CFrame_SetAttr(Member(CCharacter, rootFrame, uint32_t(n2 + 0x1deff9c)), frame + 0xe0, 1, 4);
            Member(CCharacter, motionFrame, uint32_t(n2 + 0x1df01d0)) = Float(1.0f).bits;
            Member(CCharacter, motionSpeed, uint32_t(n2 + 0x1df01d8)) = *Pointer<uint32_t>(0x2a18f0);
            Member(CCharacter, stepMotion, uint32_t(n2 + 0x1df01e4)) = 0;
            Member(CCharacter, lastMotion, uint32_t(n2 + 0x1df01e8)) = 0;
        }
        CCharacter_TexAnimeOn(0x1defee0, 4);
        opChara(g_machine.ram, 0).clothWind = 0x1e3ccc0;
        CCharacter_LoadPackData(0x1df8c60, w.readBuffer, 0x1de0868, 0x1e3d020, 0);
        opChara(g_machine.ram, 0).motionFrame = Float(150.0f).bits;
        opChara(g_machine.ram, 1).motionFrame = Float(135.0f).bits;
        opChara(g_machine.ram, 2).motionFrame = Float(135.0f).bits;
        opChara(g_machine.ram, 3).motionFrame = Float(135.0f).bits;
        opChara(g_machine.ram, 4).motionFrame = Float(135.0f).bits;
        w.opObjCount = 0;
        w.opObjAnimeCount = 0;
        mapDataBuffer().used = 0;
        CMap_Initialize(0x1e1ba30);
        CMap_Initialize(0x1e1a450);
        CMap_Initialize(0x1e1af40);
        CFrameAttr_construct(frame + 0x140);
        int loadMDSFile2 = LoadMDSFile2(GetPackFile2(w.readBuffer, 0x1de0878, 0), 0x1defeb0, 2, 0, 0);
        Member(FrameAttributes, renderByte, frame + 0x14c) = 1;
        CFrame_SetAttr(loadMDSFile2, frame + 0x140, 1, 64);
        SetFrameAttr(loadMDSFile2, 1);
        Pointer<CMapObject> setObject(CMap_SetObject(0x1e1ba30, loadMDSFile2, 0, 0));
        Pointer<FVector3>(frame + 0x1b0)->x = 0;
        Member(FVector3, y, frame + 0x1b4) = 0;
        Member(FVector3, z, frame + 0x1b8) = 0;
        callAt<void>(Pointer<CObjectFrameVtbl>(setObject->vtable)->setPositionVec, int(setObject.address), int(frame + 0x1b0));
        Pointer<FVector3>(frame + 0x1c0)->x = 0;
        Member(FVector3, y, frame + 0x1c4) = 0;
        Member(FVector3, z, frame + 0x1c8) = 0;
        callAt<void>(Pointer<CObjectFrameVtbl>(setObject->vtable)->setRotationVec, int(setObject.address), int(frame + 0x1c0));
        int loadMDSFile22 = LoadMDSFile2(GetPackFile2(w.readBuffer, 0x1de0888, 0), 0x1defeb0, 2, 0, 0);
        CFrame_SetAttr(loadMDSFile22, frame + 0x140, 1, 64);
        SetFrameAttr(loadMDSFile22, 1);
        Pointer<CMapObject> setObject2(CMap_SetObject(0x1e1a450, loadMDSFile22, 0, 0));
        Pointer<FVector3>(frame + 0x1d0)->x = 0;
        Member(FVector3, y, frame + 0x1d4) = 0;
        Member(FVector3, z, frame + 0x1d8) = 0;
        callAt<void>(Pointer<CObjectFrameVtbl>(setObject2->vtable)->setPositionVec, int(setObject2.address), int(frame + 0x1d0));
        Pointer<FVector3>(frame + 0x1e0)->x = 0;
        Member(FVector3, y, frame + 0x1e4) = 0;
        Member(FVector3, z, frame + 0x1e8) = 0;
        callAt<void>(Pointer<CObjectFrameVtbl>(setObject2->vtable)->setRotationVec, int(setObject2.address), int(frame + 0x1e0));
        callAt<void>(Pointer<CObjectFrameVtbl>(setObject2->vtable)->frameObjectOnOff, int(setObject2.address), int(0x1de0898), 0);
        pathDataBuffer().used = 0;
        w.titleSceneSlot = -1;
        *Pointer<Quad>(frame + 0x1a0) = *Pointer<Quad>(0x1ddb880);
        for (int i6 = 0; turn(i6 < 2); i6++)
        {
            int n3 = i6 * 4528;
            CCharacter_LoadPackData(n3 + 0x1e4c3f0, w.readBuffer, Pointer<TitleInitProcFFrame>(frame + 0)->packNames2[i6], 0x1e50ac0, 0);
            Member(CCharacter, motionFrame, uint32_t(n3 + 0x1e4c6e0)) = Float(1.0f).bits;
            Member(CCharacter, motionSpeed, uint32_t(n3 + 0x1e4c6e8)) = Float(1.0f).bits;
            Member(CCharacter, stepMotion, uint32_t(n3 + 0x1e4c6f4)) = 0;
            Member(CCharacter, lastMotion, uint32_t(n3 + 0x1e4c6f8)) = 0;
            Member(CCharacter, motionCamera, uint32_t(n3 + 0x1e4c700)) = 0x1e2e680;
        }
        w.opObjCount = 0;
        w.opObjAnimeCount = 0;
        OPAnalyz(0x1de08a0);
        OPMdsLoad();
    }

    // void InitProcG(): the title's scene G set up: its objects (opObjCount, opObjAnimeCount), its slot
    // (titleSceneSlot), models and camera.
    DC_OVERLAY_FUNCTION(title, 0x1dcf720, "InitProcG__Fv", void, InitProcG, ())
    {
        Frame<0x1e0> frame;
        World &w = world();
        int i = 0x1ddb890;
        int i2 = frame + 0x30;
        int i3 = 9;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            i += 16;
            i3--;
            *Pointer<Quad>(i2) = quad;
            i2 += 16;
        } while (turn(i3 > 0));
        Member(TitleInitProcGFrame, textures[3].name, frame + 0x54) = GetPackFile2(w.readBuffer, 0x1de0210, 0);
        Member(TitleInitProcGFrame, textures[4].name, frame + 0x60) = GetPackFile2(w.readBuffer, 0x1de0918, 0);
        Member(TitleInitProcGFrame, textures[5].name, frame + 0x6c) = GetPackFile2(w.readBuffer, 0x1de0928, 0);
        Member(TitleInitProcGFrame, textures[6].name, frame + 0x78) = GetPackFile2(w.readBuffer, 0x1de0938, 0);
        Member(TitleInitProcGFrame, textures[7].name, frame + 0x84) = GetPackFile2(w.readBuffer, 0x1de0230, 0);
        Member(TitleInitProcGFrame, textures[8].name, frame + 0x90) = GetPackFile2(w.readBuffer, 0x1de0948, 0);
        Member(TitleInitProcGFrame, textures[9].name, frame + 0x9c) = GetPackFile2(w.readBuffer, 0x1de0958, 0);
        Member(TitleInitProcGFrame, textures[10].name, frame + 0xa8) = GetPackFile2(w.readBuffer, 0x1de0968, 0);
        CTextureManager_Initialize(0x1c75870, 16352);
        CTextureManager_LoadTextureBlock2(0x1c75870, -1, frame + 0x30);
        titleCharaTex().texSlot[0] = 1;
        titleCharaTex().texSlot[1] = 2;
        titleCharaTex().texSlot[2] = 2;
        int n = frame + 0x1c0;
        Float name2 = asFloat(sceneGPackNames().name2);
        *Pointer<uint64_t>(n) = *Pointer<uint64_t>(0x1ddb920);
        Member(TitleInitProcGFrame, packNames[2], uint32_t(n + 8)) = name2.bits;
        charaDataBuffer().used = 0;
        CCharacter_LoadPackData(0x1defee0, w.readBuffer, 0x1de0408, 0x1e3d020, 0);
        for (int i4 = 0; turn(i4 < 3); i4++)
        {
            int n2 = i4 * 4528;
            CCharacter_LoadPackData(n2 + 0x1defee0, w.readBuffer, Pointer<TitleInitProcGFrame>(frame + 0)->packNames[i4], 0x1e3d020, 0);
            CFrameAttr_construct(frame + 0xc0);
            Member(FrameAttributes, scissor, frame + 0xc8) = 0;
            CFrame_SetAttr(Member(CCharacter, rootFrame, uint32_t(n2 + 0x1deff9c)), frame + 0xc0, 1, 4);
            Member(CCharacter, motionFrame, uint32_t(n2 + 0x1df01d0)) = Float(1.0f).bits;
            Member(CCharacter, motionSpeed, uint32_t(n2 + 0x1df01d8)) = *Pointer<uint32_t>(0x2a18f0);
            Member(CCharacter, stepMotion, uint32_t(n2 + 0x1df01e4)) = 0;
            Member(CCharacter, lastMotion, uint32_t(n2 + 0x1df01e8)) = 0;
        }
        opChara(g_machine.ram, 0).motionFrame = Float(10.0f).bits;
        opChara(g_machine.ram, 1).motionFrame = Float(10.0f).bits;
        opChara(g_machine.ram, 2).motionFrame = Float(82.0f).bits;
        opChara(g_machine.ram, 0).clothWind = 0x1e3ccc0;
        opChara(g_machine.ram, 1).clothWind = 0x1e3ccc0;
        opChara(g_machine.ram, 2).clothWind = 0x1e3ccc0;
        w.opObjCount = 0;
        w.opObjAnimeCount = 0;
        mapDataBuffer().used = 0;
        CMap_Initialize(0x1e1ba30);
        CMap_Initialize(0x1e1a450);
        CMap_Initialize(0x1e1af40);
        CFrameAttr_construct(frame + 0x120);
        int loadMDSFile2 = LoadMDSFile2(GetPackFile2(w.readBuffer, 0x1de0978, 0), 0x1defeb0, 2, 0, 0);
        Member(FrameAttributes, renderByte, frame + 0x12c) = 1;
        CFrame_SetAttr(loadMDSFile2, frame + 0x120, 1, 64);
        SetFrameAttr(loadMDSFile2, 1);
        Pointer<CMapObject> setObject(CMap_SetObject(0x1e1ba30, loadMDSFile2, 0, 0));
        Pointer<FVector3>(frame + 0x180)->x = 0;
        Member(FVector3, y, frame + 0x184) = 0;
        Member(FVector3, z, frame + 0x188) = 0;
        callAt<void>(Pointer<CObjectFrameVtbl>(setObject->vtable)->setPositionVec, int(setObject.address), int(frame + 0x180));
        Pointer<FVector3>(frame + 0x190)->x = 0;
        Member(FVector3, y, frame + 0x194) = 0;
        Member(FVector3, z, frame + 0x198) = 0;
        callAt<void>(Pointer<CObjectFrameVtbl>(setObject->vtable)->setRotationVec, int(setObject.address), int(frame + 0x190));
        int loadMDSFile22 = LoadMDSFile2(GetPackFile2(w.readBuffer, 0x1de0988, 0), 0x1defeb0, 2, 0, 0);
        CFrame_SetAttr(loadMDSFile22, frame + 0x120, 1, 64);
        SetFrameAttr(loadMDSFile22, 1);
        Pointer<CMapObject> setObject2(CMap_SetObject(0x1e1a450, loadMDSFile22, 0, 0));
        Pointer<FVector3>(frame + 0x1a0)->x = 0;
        Member(FVector3, y, frame + 0x1a4) = 0;
        Member(FVector3, z, frame + 0x1a8) = 0;
        callAt<void>(Pointer<CObjectFrameVtbl>(setObject2->vtable)->setPositionVec, int(setObject2.address), int(frame + 0x1a0));
        Pointer<FVector3>(frame + 0x1b0)->x = 0;
        Member(FVector3, y, frame + 0x1b4) = 0;
        Member(FVector3, z, frame + 0x1b8) = 0;
        callAt<void>(Pointer<CObjectFrameVtbl>(setObject2->vtable)->setRotationVec, int(setObject2.address), int(frame + 0x1b0));
        pathDataBuffer().used = 0;
        w.titleSceneSlot = -1;
        int n3 = frame + 0x1d0;
        Float name22 = asFloat(sceneGPackNames2().name2);
        *Pointer<uint64_t>(n3) = *Pointer<uint64_t>(0x1ddb930);
        Member(TitleInitProcGFrame, packNames2[2], uint32_t(n3 + 8)) = name22.bits;
        for (int i5 = 0; turn(i5 < 3); i5++)
        {
            int n4 = i5 * 4528;
            CCharacter_LoadPackData(n4 + 0x1e4c3f0, w.readBuffer, Pointer<TitleInitProcGFrame>(frame + 0)->packNames2[i5], 0x1e50ac0, 0);
            Member(CCharacter, motionFrame, uint32_t(n4 + 0x1e4c6e0)) = Float(1.0f).bits;
            Member(CCharacter, motionSpeed, uint32_t(n4 + 0x1e4c6e8)) = Float(1.0f).bits;
            Member(CCharacter, stepMotion, uint32_t(n4 + 0x1e4c6f4)) = 0;
            Member(CCharacter, lastMotion, uint32_t(n4 + 0x1e4c6f8)) = 0;
            Member(CCharacter, motionCamera, uint32_t(n4 + 0x1e4c700)) = 0x1e2e680;
        }
        w.opObjCount = 0;
        w.opObjAnimeCount = 0;
        OPAnalyz(0x1de09a0);
        OPMdsLoad();
    }

    // void InitProcH(): the title's scene H set up: its objects (opObjCount, opObjAnimeCount), its slot
    // (titleSceneSlot), models and camera.
    DC_OVERLAY_FUNCTION(title, 0x1dcfef0, "InitProcH__Fv", void, InitProcH, ())
    {
        Frame<0x250> frame;
        World &w = world();
        int i = 0x1ddb940;
        int i2 = frame + 0x30;
        int i3 = 9;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            i += 16;
            i3--;
            *Pointer<Quad>(i2) = quad;
            i2 += 16;
        } while (turn(i3 > 0));
        Member(TitleInitProcHFrame, textures[3].name, frame + 0x54) = GetPackFile2(w.readBuffer, 0x1de0210, 0);
        Member(TitleInitProcHFrame, textures[4].name, frame + 0x60) = GetPackFile2(w.readBuffer, 0x1de09d8, 0);
        Member(TitleInitProcHFrame, textures[5].name, frame + 0x6c) = GetPackFile2(w.readBuffer, 0x1de09e8, 0);
        Member(TitleInitProcHFrame, textures[6].name, frame + 0x78) = GetPackFile2(w.readBuffer, 0x1de0240, 0);
        Member(TitleInitProcHFrame, textures[7].name, frame + 0x84) = GetPackFile2(w.readBuffer, 0x1de0230, 0);
        Member(TitleInitProcHFrame, textures[8].name, frame + 0x90) = GetPackFile2(w.readBuffer, 0x1de09f8, 0);
        Member(TitleInitProcHFrame, textures[9].name, frame + 0x9c) = GetPackFile2(w.readBuffer, 0x1de0a08, 0);
        Member(TitleInitProcHFrame, textures[10].name, frame + 0xa8) = GetPackFile2(w.readBuffer, 0x1de0858, 0);
        CTextureManager_Initialize(0x1c75870, 16352);
        CTextureManager_LoadTextureBlock2(0x1c75870, -1, frame + 0x30);
        titleCharaTex().texSlot[0] = 1;
        titleCharaTex().texSlot[1] = 2;
        titleCharaTex().texSlot[2] = 3;
        titleCharaTex().texSlot[3] = 4;
        titleCharaTex().texSlot[8] = 9;
        CCharacter_LoadPackData(0x1defee0, w.readBuffer, 0x1de0a18, 0x1e3d020, 0);
        CFrameAttr_construct(frame + 0xc0);
        int n = frame + 0xc8;
        Member(FrameAttributes, scissor, uint32_t(n)) = 0;
        CFrame_SetAttr(opChara(g_machine.ram, 0).rootFrame, frame + 0xc0, 1, 4);
        opChara(g_machine.ram, 0).motionFrame = Float(10.0f).bits;
        opChara(g_machine.ram, 0).motionSpeed = *Pointer<uint32_t>(0x2a18f0);
        opChara(g_machine.ram, 0).stepMotion = 0;
        opChara(g_machine.ram, 0).lastMotion = 0;
        CCharacter_FootSoundEnable(0x1defee0, 0);
        CCharacter_LoadPackData(0x1df1090, w.readBuffer, 0x1de0408, 0x1e3d020, 0);
        Member(FrameAttributes, scissor, uint32_t(n)) = 0;
        CFrame_SetAttr(opChara(g_machine.ram, 1).rootFrame, frame + 0xc0, 1, 4);
        opChara(g_machine.ram, 1).motionFrame = Float(70.0f).bits;
        opChara(g_machine.ram, 1).motionSpeed = *Pointer<uint32_t>(0x2a18f0);
        opChara(g_machine.ram, 1).stepMotion = 0;
        opChara(g_machine.ram, 1).lastMotion = 0;
        CCharacter_LoadPackData(0x1df2240, w.readBuffer, 0x1de0a28, 0x1e3d020, 0);
        Member(FrameAttributes, scissor, uint32_t(n)) = 0;
        CFrame_SetAttr(opChara(g_machine.ram, 2).rootFrame, frame + 0xc0, 1, 4);
        opChara(g_machine.ram, 2).motionFrame = Float(20.0f).bits;
        opChara(g_machine.ram, 2).motionSpeed = *Pointer<uint32_t>(0x2a18f0);
        opChara(g_machine.ram, 2).stepMotion = 0;
        opChara(g_machine.ram, 2).lastMotion = 0;
        CCharacter_LoadPackData(0x1df33f0, w.readBuffer, 0x1de0a38, 0x1e3d020, 0);
        Member(FrameAttributes, scissor, uint32_t(n)) = 0;
        CFrame_SetAttr(opChara(g_machine.ram, 3).rootFrame, frame + 0xc0, 1, 4);
        opChara(g_machine.ram, 3).motionFrame = Float(2.0f).bits;
        opChara(g_machine.ram, 3).motionSpeed = *Pointer<uint32_t>(0x2a18f0);
        opChara(g_machine.ram, 3).stepMotion = 0;
        opChara(g_machine.ram, 3).lastMotion = 0;
        CCharacter_LoadPackData(0x1df8c60, w.readBuffer, 0x1de0868, 0x1e3d020, 0);
        opChara(g_machine.ram, 1).clothWind = 0x1e3ccc0;
        w.opObjCount = 0;
        w.opObjAnimeCount = 0;
        mapDataBuffer().used = 0;
        CMap_Initialize(0x1e1ba30);
        CMap_Initialize(0x1e1a450);
        CMap_Initialize(0x1e1af40);
        CFrameAttr_construct(frame + 0x120);
        int loadMDSFile2 = LoadMDSFile2(GetPackFile2(w.readBuffer, 0x1de0a48, 0), 0x1defeb0, 2, 0, 0);
        int n2 = frame + 0x12c;
        Member(FrameAttributes, renderByte, uint32_t(n2)) = 1;
        CFrame_SetAttr(loadMDSFile2, frame + 0x120, 1, 64);
        SetFrameAttr(loadMDSFile2, 1);
        Pointer<CMapObject> setObject(CMap_SetObject(0x1e1ba30, loadMDSFile2, 0, 0));
        Pointer<FVector3>(frame + 0x180)->x = 0;
        Member(FVector3, y, frame + 0x184) = 0;
        Member(FVector3, z, frame + 0x188) = 0;
        callAt<void>(Pointer<CObjectFrameVtbl>(setObject->vtable)->setPositionVec, int(setObject.address), int(frame + 0x180));
        Pointer<FVector3>(frame + 0x190)->x = 0;
        Member(FVector3, y, frame + 0x194) = 0;
        Member(FVector3, z, frame + 0x198) = 0;
        callAt<void>(Pointer<CObjectFrameVtbl>(setObject->vtable)->setRotationVec, int(setObject.address), int(frame + 0x190));
        int loadMDSFile22 = LoadMDSFile2(GetPackFile2(w.readBuffer, 0x1de0a58, 0), 0x1defeb0, 2, 0, 0);
        Member(FrameAttributes, renderByte, uint32_t(n2)) = 1;
        CFrame_SetAttr(loadMDSFile22, frame + 0x120, 1, 64);
        SetFrameAttr(loadMDSFile22, 1);
        Pointer<CObjectFrame> setObject2(CMap_SetObject2(0x1e1a450, 0, loadMDSFile22, 0, 0));
        Pointer<FVector3>(frame + 0x1a0)->x = 0;
        Member(FVector3, y, frame + 0x1a4) = 0;
        Member(FVector3, z, frame + 0x1a8) = 0;
        callAt<void>(Pointer<CObjectFrameVtbl>(setObject2->vtable)->setPositionVec, int(setObject2.address), int(frame + 0x1a0));
        Pointer<FVector3>(frame + 0x1b0)->x = 0;
        Member(FVector3, y, frame + 0x1b4) = 0;
        Member(FVector3, z, frame + 0x1b8) = 0;
        callAt<void>(Pointer<CObjectFrameVtbl>(setObject2->vtable)->setRotationVec, int(setObject2.address), int(frame + 0x1b0));
        int loadMDSFile23 = LoadMDSFile2(GetPackFile2(w.readBuffer, 0x1de0a68, 0), 0x1defeb0, 2, 0, 0);
        Member(FrameAttributes, renderByte, uint32_t(n2)) = 1;
        CFrame_SetAttr(loadMDSFile23, frame + 0x120, 1, 64);
        SetFrameAttr(loadMDSFile23, 1);
        Pointer<CObjectFrame> setObject22(CMap_SetObject2(0x1e1a450, 1, loadMDSFile23, 0, 0));
        Pointer<FVector3>(frame + 0x1c0)->x = 0;
        Member(FVector3, y, frame + 0x1c4) = 0;
        Member(FVector3, z, frame + 0x1c8) = 0;
        callAt<void>(Pointer<CObjectFrameVtbl>(setObject22->vtable)->setPositionVec, int(setObject22.address), int(frame + 0x1c0));
        Pointer<FVector3>(frame + 0x1d0)->x = 0;
        Member(FVector3, y, frame + 0x1d4) = 0;
        Member(FVector3, z, frame + 0x1d8) = 0;
        callAt<void>(Pointer<CObjectFrameVtbl>(setObject22->vtable)->setRotationVec, int(setObject22.address), int(frame + 0x1d0));
        int loadMDSFile24 = LoadMDSFile2(GetPackFile2(w.readBuffer, 0x1de0a78, 0), 0x1defeb0, 2, 0, 0);
        Member(FrameAttributes, renderByte, uint32_t(n2)) = 1;
        CFrame_SetAttr(loadMDSFile24, frame + 0x120, 1, 64);
        SetFrameAttr(loadMDSFile24, 1);
        Pointer<CObjectFrame> setObject23(CMap_SetObject2(0x1e1a450, 2, loadMDSFile24, 0, 0));
        Pointer<FVector3>(frame + 0x1e0)->x = 0;
        Member(FVector3, y, frame + 0x1e4) = 0;
        Member(FVector3, z, frame + 0x1e8) = 0;
        callAt<void>(Pointer<CObjectFrameVtbl>(setObject23->vtable)->setPositionVec, int(setObject23.address), int(frame + 0x1e0));
        Pointer<FVector3>(frame + 0x1f0)->x = 0;
        Member(FVector3, y, frame + 0x1f4) = 0;
        Member(FVector3, z, frame + 0x1f8) = 0;
        callAt<void>(Pointer<CObjectFrameVtbl>(setObject23->vtable)->setRotationVec, int(setObject23.address), int(frame + 0x1f0));
        int loadMDSFile25 = LoadMDSFile2(GetPackFile2(w.readBuffer, 0x1de0a88, 0), 0x1defeb0, 2, 0, 0);
        Member(FrameAttributes, renderByte, uint32_t(n2)) = 1;
        CFrame_SetAttr(loadMDSFile25, frame + 0x120, 1, 64);
        SetFrameAttr(loadMDSFile25, 1);
        Pointer<CObjectFrame> setObject24(CMap_SetObject2(0x1e1a450, 3, loadMDSFile25, 0, 0));
        Pointer<FVector3>(frame + 0x200)->x = 0;
        Member(FVector3, y, frame + 0x204) = 0;
        Member(FVector3, z, frame + 0x208) = 0;
        callAt<void>(Pointer<CObjectFrameVtbl>(setObject24->vtable)->setPositionVec, int(setObject24.address), int(frame + 0x200));
        Pointer<FVector3>(frame + 0x210)->x = 0;
        Member(FVector3, y, frame + 0x214) = 0;
        Member(FVector3, z, frame + 0x218) = 0;
        callAt<void>(Pointer<CObjectFrameVtbl>(setObject24->vtable)->setRotationVec, int(setObject24.address), int(frame + 0x210));
        int loadMDSFile26 = LoadMDSFile2(GetPackFile2(w.readBuffer, 0x1de0a98, 0), 0x1defeb0, 2, 0, 0);
        Member(FrameAttributes, renderByte, uint32_t(n2)) = 1;
        CFrame_SetAttr(loadMDSFile26, frame + 0x120, 1, 64);
        SetFrameAttr(loadMDSFile26, 1);
        Pointer<CObjectFrame> setObject25(CMap_SetObject2(0x1e1a450, 4, loadMDSFile26, 0, 0));
        Pointer<FVector3>(frame + 0x220)->x = 0;
        Member(FVector3, y, frame + 0x224) = 0;
        Member(FVector3, z, frame + 0x228) = 0;
        callAt<void>(Pointer<CObjectFrameVtbl>(setObject25->vtable)->setPositionVec, int(setObject25.address), int(frame + 0x220));
        Pointer<FVector3>(frame + 0x230)->x = 0;
        Member(FVector3, y, frame + 0x234) = 0;
        Member(FVector3, z, frame + 0x238) = 0;
        callAt<void>(Pointer<CObjectFrameVtbl>(setObject25->vtable)->setRotationVec, int(setObject25.address), int(frame + 0x230));
        pathDataBuffer().used = 0;
        w.titleSceneSlot = -1;
        *Pointer<uint64_t>(frame + 0x248) = *Pointer<uint64_t>(0x2a22b8);
        for (int i4 = 0; turn(i4 < 2); i4++)
        {
            int n3 = i4 * 4528;
            CCharacter_LoadPackData(n3 + 0x1e4c3f0, w.readBuffer, Pointer<TitleInitProcHFrame>(frame + 0)->packNames2[i4], 0x1e50ac0, 0);
            Member(CCharacter, motionFrame, uint32_t(n3 + 0x1e4c6e0)) = Float(1.0f).bits;
            Member(CCharacter, motionSpeed, uint32_t(n3 + 0x1e4c6e8)) = Float(1.0f).bits;
            Member(CCharacter, stepMotion, uint32_t(n3 + 0x1e4c6f4)) = 0;
            Member(CCharacter, lastMotion, uint32_t(n3 + 0x1e4c6f8)) = 0;
            Member(CCharacter, motionCamera, uint32_t(n3 + 0x1e4c700)) = 0x1e2e680;
        }
        w.opObjCount = 0;
        w.opObjAnimeCount = 0;
        OPAnalyz(0x1de0ab0);
        OPMdsLoad();
    }

    // void InitProcI(): the title's scene I set up: its objects (opObjCount, opObjAnimeCount), its slot
    // (titleSceneSlot), models and camera.
    DC_OVERLAY_FUNCTION(title, 0x1dd0ca0, "InitProcI__Fv", void, InitProcI, ())
    {
        Frame<0x230> frame;
        World &w = world();
        int i = 0x1ddb9d0;
        int i2 = frame + 0x30;
        int i3 = 7;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            i += 16;
            i3--;
            *Pointer<Quad>(i2) = quad;
            i2 += 16;
        } while (turn(i3 > 0));
        *Pointer<uint64_t>(i2) = *Pointer<uint64_t>(i);
        Member(TitleInitProcIFrame, textures[3].name, frame + 0x54) = GetPackFile2(w.readBuffer, 0x1de0210, 0);
        Member(TitleInitProcIFrame, textures[4].name, frame + 0x60) = GetPackFile2(w.readBuffer, 0x1de0b18, 0);
        Member(TitleInitProcIFrame, textures[5].name, frame + 0x6c) = GetPackFile2(w.readBuffer, 0x1de0b28, 0);
        Member(TitleInitProcIFrame, textures[6].name, frame + 0x78) = GetPackFile2(w.readBuffer, 0x1de0b38, 0);
        Member(TitleInitProcIFrame, textures[7].name, frame + 0x84) = GetPackFile2(w.readBuffer, 0x1de0230, 0);
        Member(TitleInitProcIFrame, textures[8].name, frame + 0x90) = GetPackFile2(w.readBuffer, 0x1de0b48, 0);
        CTextureManager_Initialize(0x1c75870, 16352);
        CTextureManager_LoadTextureBlock2(0x1c75870, -1, frame + 0x30);
        titleCharaTex().texSlot[0] = 1;
        titleCharaTex().texSlot[1] = 2;
        titleCharaTex().texSlot[2] = 3;
        int n = frame + 0x220;
        Float name2 = asFloat(sceneIPackNames().name2);
        *Pointer<uint64_t>(n) = *Pointer<uint64_t>(0x1ddba48);
        Member(TitleInitProcIFrame, packNames[2], uint32_t(n + 8)) = name2.bits;
        charaDataBuffer().used = 0;
        CCharacter_LoadPackData(0x1defee0, w.readBuffer, 0x1de0408, 0x1e3d020, 0);
        for (int i4 = 0; turn(i4 < 3); i4++)
        {
            int n2 = i4 * 4528;
            CCharacter_LoadPackData(n2 + 0x1defee0, w.readBuffer, Pointer<TitleInitProcIFrame>(frame + 0)->packNames[i4], 0x1e3d020, 0);
            CFrameAttr_construct(frame + 0xb0);
            Member(FrameAttributes, scissor, frame + 0xb8) = 0;
            CFrame_SetAttr(Member(CCharacter, rootFrame, uint32_t(n2 + 0x1deff9c)), frame + 0xb0, 1, 4);
            Member(CCharacter, motionFrame, uint32_t(n2 + 0x1df01d0)) = Float(1.0f).bits;
            Member(CCharacter, motionSpeed, uint32_t(n2 + 0x1df01d8)) = *Pointer<uint32_t>(0x2a18f0);
            Member(CCharacter, stepMotion, uint32_t(n2 + 0x1df01e4)) = 0;
            Member(CCharacter, lastMotion, uint32_t(n2 + 0x1df01e8)) = 0;
        }
        opChara(g_machine.ram, 1).motionFrame = Float(23.0f).bits;
        opChara(g_machine.ram, 0).clothWind = 0x1e3ccc0;
        CCharacter_SetScale2(0x1df2240, 20.0f, 20.0f, 20.0f);
        w.opObjCount = 0;
        w.opObjAnimeCount = 0;
        mapDataBuffer().used = 0;
        CMap_Initialize(0x1e1ba30);
        CMap_Initialize(0x1e1a450);
        CMap_Initialize(0x1e1af40);
        CFrameAttr_construct(frame + 0x110);
        int loadMDSFile2 = LoadMDSFile2(GetPackFile2(w.readBuffer, 0x1de0b58, 0), 0x1defeb0, 2, 0, 0);
        int n3 = frame + 0x11c;
        Member(FrameAttributes, renderByte, uint32_t(n3)) = 1;
        CFrame_SetAttr(loadMDSFile2, frame + 0x110, 1, 64);
        SetFrameAttr(loadMDSFile2, 1);
        Pointer<CMapObject> setObject(CMap_SetObject(0x1e1ba30, loadMDSFile2, 0, 0));
        Pointer<FVector3>(frame + 0x180)->x = 0;
        Member(FVector3, y, frame + 0x184) = 0;
        Member(FVector3, z, frame + 0x188) = 0;
        callAt<void>(Pointer<CObjectFrameVtbl>(setObject->vtable)->setPositionVec, int(setObject.address), int(frame + 0x180));
        Pointer<FVector3>(frame + 0x190)->x = 0;
        Member(FVector3, y, frame + 0x194) = 0;
        Member(FVector3, z, frame + 0x198) = 0;
        callAt<void>(Pointer<CObjectFrameVtbl>(setObject->vtable)->setRotationVec, int(setObject.address), int(frame + 0x190));
        int loadMDSFile22 = LoadMDSFile2(GetPackFile2(w.readBuffer, 0x1de0b68, 0), 0x1defeb0, 2, 0, 0);
        Member(FrameAttributes, renderByte, uint32_t(n3)) = 1;
        CFrame_SetAttr(loadMDSFile22, frame + 0x110, 1, 64);
        SetFrameAttr(loadMDSFile22, 1);
        Pointer<CObjectFrame> setObject2(CMap_SetObject2(0x1e1a450, 0, loadMDSFile22, 0, 0));
        Pointer<FVector3>(frame + 0x1a0)->x = 0;
        Member(FVector3, y, frame + 0x1a4) = 0;
        Member(FVector3, z, frame + 0x1a8) = 0;
        callAt<void>(Pointer<CObjectFrameVtbl>(setObject2->vtable)->setPositionVec, int(setObject2.address), int(frame + 0x1a0));
        Pointer<FVector3>(frame + 0x1b0)->x = 0;
        Member(FVector3, y, frame + 0x1b4) = 0;
        Member(FVector3, z, frame + 0x1b8) = 0;
        callAt<void>(Pointer<CObjectFrameVtbl>(setObject2->vtable)->setRotationVec, int(setObject2.address), int(frame + 0x1b0));
        int loadMDSFile23 = LoadMDSFile2(GetPackFile2(w.readBuffer, 0x1de0b78, 0), 0x1defeb0, 2, 0, 0);
        Member(FrameAttributes, renderByte, uint32_t(n3)) = 1;
        CFrame_SetAttr(loadMDSFile23, frame + 0x110, 1, 64);
        SetFrameAttr(loadMDSFile23, 1);
        Pointer<CObjectFrame> setObject22(CMap_SetObject2(0x1e1a450, 1, loadMDSFile23, 0, 0));
        Pointer<FVector3>(frame + 0x1c0)->x = 0;
        Member(FVector3, y, frame + 0x1c4) = 0;
        Member(FVector3, z, frame + 0x1c8) = 0;
        callAt<void>(Pointer<CObjectFrameVtbl>(setObject22->vtable)->setPositionVec, int(setObject22.address), int(frame + 0x1c0));
        Pointer<FVector3>(frame + 0x1d0)->x = 0;
        Member(FVector3, y, frame + 0x1d4) = 0;
        Member(FVector3, z, frame + 0x1d8) = 0;
        callAt<void>(Pointer<CObjectFrameVtbl>(setObject22->vtable)->setRotationVec, int(setObject22.address), int(frame + 0x1d0));
        int loadMDSFile24 = LoadMDSFile2(GetPackFile2(w.readBuffer, 0x1de0b88, 0), 0x1defeb0, 2, 0, 0);
        Member(FrameAttributes, renderByte, uint32_t(n3)) = 1;
        CFrame_SetAttr(loadMDSFile24, frame + 0x110, 1, 64);
        SetFrameAttr(loadMDSFile24, 1);
        Pointer<CObjectFrame> setObject23(CMap_SetObject2(0x1e1a450, 2, loadMDSFile24, 0, 0));
        Pointer<FVector3>(frame + 0x1e0)->x = 0;
        Member(FVector3, y, frame + 0x1e4) = 0;
        Member(FVector3, z, frame + 0x1e8) = 0;
        callAt<void>(Pointer<CObjectFrameVtbl>(setObject23->vtable)->setPositionVec, int(setObject23.address), int(frame + 0x1e0));
        Pointer<FVector3>(frame + 0x1f0)->x = 0;
        Member(FVector3, y, frame + 0x1f4) = 0;
        Member(FVector3, z, frame + 0x1f8) = 0;
        callAt<void>(Pointer<CObjectFrameVtbl>(setObject23->vtable)->setRotationVec, int(setObject23.address), int(frame + 0x1f0));
        int loadMDSFile25 = LoadMDSFile2(GetPackFile2(w.readBuffer, 0x1de0b98, 0), 0x1defeb0, 2, 0, 0);
        Member(FrameAttributes, renderByte, uint32_t(n3)) = 1;
        CFrame_SetAttr(loadMDSFile25, frame + 0x110, 1, 64);
        SetFrameAttr(loadMDSFile25, 1);
        Pointer<CObjectFrame> setObject24(CMap_SetObject2(0x1e1af40, 0, loadMDSFile25, 0, 0));
        Pointer<FVector3>(frame + 0x200)->x = 0;
        Member(FVector3, y, frame + 0x204) = 0;
        Member(FVector3, z, frame + 0x208) = 0;
        callAt<void>(Pointer<CObjectFrameVtbl>(setObject24->vtable)->setPositionVec, int(setObject24.address), int(frame + 0x200));
        Pointer<FVector3>(frame + 0x210)->x = 0;
        Member(FVector3, y, frame + 0x214) = 0;
        Member(FVector3, z, frame + 0x218) = 0;
        callAt<void>(Pointer<CObjectFrameVtbl>(setObject24->vtable)->setRotationVec, int(setObject24.address), int(frame + 0x210));
        pathDataBuffer().used = 0;
        w.titleSceneSlot = -1;
        *Pointer<Quad>(frame + 0x170) = *Pointer<Quad>(0x1ddba60);
        for (int i5 = 0; turn(i5 < 2); i5++)
        {
            int n4 = i5 * 4528;
            CCharacter_LoadPackData(n4 + 0x1e4c3f0, w.readBuffer, Pointer<TitleInitProcIFrame>(frame + 0)->packNames2[i5], 0x1e50ac0, 0);
            Member(CCharacter, motionFrame, uint32_t(n4 + 0x1e4c6e0)) = Float(1.0f).bits;
            Member(CCharacter, motionSpeed, uint32_t(n4 + 0x1e4c6e8)) = Float(1.0f).bits;
            Member(CCharacter, stepMotion, uint32_t(n4 + 0x1e4c6f4)) = 0;
            Member(CCharacter, lastMotion, uint32_t(n4 + 0x1e4c6f8)) = 0;
            Member(CCharacter, motionCamera, uint32_t(n4 + 0x1e4c700)) = 0x1e2e680;
        }
        w.opObjCount = 0;
        w.opObjAnimeCount = 0;
        OPAnalyz(0x1de0bb0);
        OPMdsLoad();
    }

    // void DrawProcE(): the title's scene E drawn.
    DC_OVERLAY_FUNCTION(title, 0x1dcebe0, "DrawProcE__Fv", void, DrawProcE, ())
    {
        CTextureManager_ReloadTexture(0x1c75870, 0, 10);
        CMap_Draw(0x1e1ba30);
        if (titleScript().step == 10 && asFloat(Member(CCharacter, motionFrame, uint32_t(world().titleSceneSlot * 4528 + 0x1e4c6e0))) >= 70.0f)
            CCharacter_TexAnimeOn(0x1defee0, 3);
        CTextureManager_ReloadTexture(0x1c75870, 0, 23);
        Pointer<CTexture> texture2(CTextureManager_GetTexture2(0x1c75870, 0x1de0488, -1));
        MGBeginDrawShadow(int(texture2->tex0));
        for (int i = 0; turn(i < 9); i++)
        {
            if (Pointer<CScriptActor>((((((i << 1) + i) << 2) + i) << 2) + 0x1e2e9f0)->on)
            {
                int n = i * 4528 + 0x1defee0;
                CCharacter_ShadowStep(n);
                CCharacter_DrawShadow(n);
            }
        }
        MGEndDrawShadow(52);
        int i2 = 0;
        for (;;)
        {
            if (i2 >= 9)
                return;
            loopTurned();
            if (Pointer<CScriptActor>((((((i2 << 1) + i2) << 2) + i2) << 2) + 0x1e2e9f0)->on)
            {
                Pointer<CharaTexLoad> charaTexLoad(i2 + 0x1e3d010);
                CTextureManager_ReloadTexture(0x1c75870, 0, int8_t(charaTexLoad->texSlot[0]));
                int n2 = i2 * 4528 + 0x1defee0;
                CCharacter_TextureAnime(n2, int8_t(*Pointer<uint8_t>(charaTexLoad.address)));
                CCharacter_Step(n2);
                CCharacter_ClothStep(n2, 0);
                CCharacter_Draw(n2);
            }
            i2++;
        }
    }

    // WaterProcess(): it calls MGGetFBuffTex, CTextureManager::GetTexture, MGMoveImage, MGSetGsZBUF,
    // CFrame::SetPosition, rand, fptodp, dpmul and others.
    DC_OVERLAY_FUNCTION(title, 0x1dcb020, "WaterProcess__Fv", int, WaterProcess_title, ())
    {
        Frame<0x70> frame;
        MGGetFBuffTex(frame + 0x58);
        Pointer<IntRect>(frame + 0x20)->x = 0;
        Member(IntRect, y, frame + 0x24) = 0;
        Member(IntRect, w, frame + 0x28) = 640;
        Member(IntRect, h, frame + 0x2c) = 224;
        Pointer<CTexture> texture2(CTextureManager_GetTexture2(0x1c75870, 0x1ddffa0, -1));
        Pointer<GsTex0Reg> gsTex0Reg(frame + 0x60);
        gsTex0Reg->value = texture2->tex0;
        MGMoveImage(frame + 0x58, frame + 0x20, gsTex0Reg, 0, 0, 0);
        Pointer<GsZbufReg> gsZbufReg(frame + 0x68);
        gsZbufReg->value = *Pointer<uint64_t>(0x2a23e0);
        Member(GsZbufFields, mask, frame + 0x6c) = (Member(GsZbufFields, mask, frame + 0x6c) & -2) | 1;
        MGSetGsZBUF(gsZbufReg);
        if (titleScript().act == 1)
        {
            int n = frame + 0x30;
            *Pointer<Quad>(n) = *Pointer<Quad>(0x1ddb180);
            CFrame_SetPosition(0x1e3cda0, n);
            uint64_t dpmul2 = dpmul(0x4012000000000000, fptodp(Float(at_1046f8())));
            CWater_Shake(0x1e3ccf0, 12, 4, dptofp(dpadd(0x3fe0000000000000, dpdiv(dpmul2, litodp(0x7fffffff)))));
        }
        else
        {
            CCamera_GetRef(0x1e2e680, frame + 0x40);
            *Pointer<uint32_t>(frame + 0x44) = 0;
            CFrame_SetPosition(0x1e3cda0, frame + 0x40);
            int fptosi2 = fptosi(32.0f * Float(at_1046f8()) / 2.1474836e+09f);
            CWater_Shake(0x1e3ccf0, fptosi2, fptosi(32.0f * Float(at_1046f8()) / 2.1474836e+09f), -0.5f);
        }
        CWater_Hamon(0x1e3ccf0);
        CWater_DrawVu1(0x1e3ccf0, 0x1c75520, GetVif1Packet(), 0);
        return MGSetGsZBUF(0x2a23e0);
    }

    // DrawProcD(): it calls CTextureManager::ReloadTexture, CMap::Draw, CTextureManager::GetTexture, MGBeginDrawShadow,
    // CCharacter::ShadowStep, CCharacter::DrawShadow, MGEndDrawShadow, CCharacter::TextureAnime and others.
    DC_OVERLAY_FUNCTION(title, 0x1dce480, "DrawProcD__Fv", int, DrawProcD, ())
    {
        Frame<0x60> frame;
        CTextureManager_ReloadTexture(0x1c75870, 0, 10);
        CMap_Draw(0x1e1ba30);
        CMap_Draw(0x1e1a450);
        CTextureManager_ReloadTexture(0x1c75870, 0, 23);
        Pointer<CTexture> texture2(CTextureManager_GetTexture2(0x1c75870, 0x1de0488, -1));
        MGBeginDrawShadow(int(texture2->tex0));
        for (int i = 0; turn(i < 9); i++)
        {
            if (Pointer<CScriptActor>((((((i << 1) + i) << 2) + i) << 2) + 0x1e2e9f0)->on)
            {
                int n = i * 4528 + 0x1defee0;
                CCharacter_ShadowStep(n);
                CCharacter_DrawShadow(n);
            }
        }
        MGEndDrawShadow(52);
        int i2 = 0;
        for (;;)
        {
            if (i2 >= 9)
            {
                CTextureManager_ReloadTexture(0x1c75870, 0, 22);
                int n2 = frame + 0x58;
                *Pointer<uint64_t>(n2) = *Pointer<uint64_t>(0x2a2298);
                return DepthOfField(n2, 2, 32, 0);
            }
            loopTurned();
            if (Pointer<CScriptActor>((((((i2 << 1) + i2) << 2) + i2) << 2) + 0x1e2e9f0)->on)
            {
                Pointer<CharaTexLoad> charaTexLoad(i2 + 0x1e3d010);
                CTextureManager_ReloadTexture(0x1c75870, 0, int8_t(charaTexLoad->texSlot[0]));
                int n3 = i2 * 4528 + 0x1defee0;
                CCharacter_TextureAnime(n3, int8_t(*Pointer<uint8_t>(charaTexLoad.address)));
                CCharacter_Step(n3);
                CCharacter_ClothStep(n3, 0);
                CCharacter_Draw(n3);
            }
            i2++;
        }
    }

    // DrawProcF(): it calls CTextureManager::ReloadTexture, CMap::Draw, CCharacter::Step, CCharacter::Draw,
    // CTextureManager::GetTexture, MGBeginDrawShadow, CCharacter::ShadowStep, CCharacter::DrawShadow and others.
    DC_OVERLAY_FUNCTION(title, 0x1dcf4a0, "DrawProcF__Fv", int, DrawProcF, ())
    {
        Frame<0x60> frame;
        CTextureManager_ReloadTexture(0x1c75870, 0, 10);
        CMap_Draw(0x1e1ba30);
        CMap_Draw(0x1e1a450);
        if (titleScript().actors[5].on)
        {
            CTextureManager_ReloadTexture(0x1c75870, 0, int8_t(titleCharaTex().texSlot[5]));
            CCharacter_Step(0x1df5750);
            CCharacter_Draw(0x1df5750);
        }
        CTextureManager_ReloadTexture(0x1c75870, 0, 23);
        Pointer<CTexture> texture2(CTextureManager_GetTexture2(0x1c75870, 0x1de0488, -1));
        MGBeginDrawShadow(int(texture2->tex0));
        for (int i = 0; turn(i < 9); i++)
        {
            if (i != 5 && Pointer<CScriptActor>((((((i << 1) + i) << 2) + i) << 2) + 0x1e2e9f0)->on)
            {
                int n = i * 4528 + 0x1defee0;
                CCharacter_ShadowStep(n);
                CCharacter_DrawShadow(n);
            }
        }
        MGEndDrawShadow(52);
        int i2 = 0;
        for (;;)
        {
            if (i2 >= 9)
            {
                CTextureManager_ReloadTexture(0x1c75870, 0, 22);
                int n2 = frame + 0x58;
                *Pointer<uint64_t>(n2) = *Pointer<uint64_t>(0x2a22a8);
                return DepthOfField(n2, 2, 32, 0);
            }
            loopTurned();
            if (Pointer<CScriptActor>((((((i2 << 1) + i2) << 2) + i2) << 2) + 0x1e2e9f0)->on && i2 != 5)
            {
                Pointer<CharaTexLoad> charaTexLoad(i2 + 0x1e3d010);
                CTextureManager_ReloadTexture(0x1c75870, 0, int8_t(charaTexLoad->texSlot[0]));
                int n3 = i2 * 4528 + 0x1defee0;
                CCharacter_TextureAnime(n3, int8_t(*Pointer<uint8_t>(charaTexLoad.address)));
                CCharacter_Step(n3);
                CCharacter_ClothStep(n3, 0);
                CCharacter_Draw(n3);
            }
            i2++;
        }
    }

    // DrawProcG(): it calls CTextureManager::ReloadTexture, CMap::Draw, CTextureManager::GetTexture, MGBeginDrawShadow,
    // CCharacter::ShadowStep, CCharacter::DrawShadow, MGEndDrawShadow, CCharacter::Step and others.
    DC_OVERLAY_FUNCTION(title, 0x1dcfcf0, "DrawProcG__Fv", int, DrawProcG, ())
    {
        Frame<0x50> frame;
        CTextureManager_ReloadTexture(0x1c75870, 0, 10);
        CMap_Draw(0x1e1ba30);
        CMap_Draw(0x1e1a450);
        CTextureManager_ReloadTexture(0x1c75870, 0, 23);
        Pointer<CTexture> texture2(CTextureManager_GetTexture2(0x1c75870, 0x1de0488, -1));
        MGBeginDrawShadow(int(texture2->tex0));
        for (int i = 0; turn(i < 9); i++)
        {
            if (Pointer<CScriptActor>((((((i << 1) + i) << 2) + i) << 2) + 0x1e2e9f0)->on)
            {
                int n = i * 4528 + 0x1defee0;
                CCharacter_ShadowStep(n);
                CCharacter_DrawShadow(n);
            }
        }
        MGEndDrawShadow(52);
        int i2 = 0;
        for (;;)
        {
            if (i2 >= 9)
            {
                CTextureManager_ReloadTexture(0x1c75870, 0, 22);
                int n2 = frame + 0x48;
                *Pointer<uint64_t>(n2) = *Pointer<uint64_t>(0x2a22b0);
                return DepthOfField(n2, 2, 32, 0);
            }
            loopTurned();
            if (Pointer<CScriptActor>((((((i2 << 1) + i2) << 2) + i2) << 2) + 0x1e2e9f0)->on)
            {
                CTextureManager_ReloadTexture(0x1c75870, 0, int8_t(Element(CharaTexLoad, texSlot, uint32_t(i2 + 0x1e3d010))));
                int n3 = i2 * 4528 + 0x1defee0;
                CCharacter_Step(n3);
                CCharacter_ClothStep(n3, 0);
                CCharacter_Draw(n3);
            }
            i2++;
        }
    }
}
