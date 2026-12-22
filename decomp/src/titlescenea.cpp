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
    DC_OVERLAY_ROUTINE(title, 0x1dccd20, "DrawProcB__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {18, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1dccd4c: goto L1dccd4c;
        case 0x1dccd5c: goto L1dccd5c;
        case 0x1dccd6c: goto L1dccd6c;
        case 0x1dccd74: goto L1dccd74;
        case 0x1dccd8c: goto L1dccd8c;
        case 0x1dccda8: goto L1dccda8;
        case 0x1dccdb4: goto L1dccdb4;
        case 0x1dcce0c: goto L1dcce0c;
        case 0x1dcce18: goto L1dcce18;
        case 0x1dccdc0: goto L1dccdc0;
        case 0x1dcce34: goto L1dcce34;
        case 0x1dcce80: goto L1dcce80;
        case 0x1dcce94: goto L1dcce94;
        case 0x1dcceb8: goto L1dcceb8;
        case 0x1dccedc: goto L1dccedc;
        case 0x1dccf00: goto L1dccf00;
        case 0x1dccf0c: goto L1dccf0c;
        case 0x1dccf1c: goto L1dccf1c;
        case 0x1dccf28: goto L1dccf28;
        case 0x1dccf3c: goto L1dccf3c;
        case 0x1dccf50: goto L1dccf50;
        case 0x1dccf68: goto L1dccf68;
        case 0x1dcce40: goto L1dcce40;
        case 0x1dccf80: goto L1dccf80;
        case 0x1dccf98: goto L1dccf98;
        case 0x1dccfc4: goto L1dccfc4;
        case 0x1dccfd8: goto L1dccfd8;
        case 0x1dccfe8: goto L1dccfe8;
        case 0x1dcd02c: goto L1dcd02c;
        case 0x1dcd03c: goto L1dcd03c;
        case 0x1dcd04c: goto L1dcd04c;
        case 0x1dcd080: goto L1dcd080;
        case 0x1dcd090: goto L1dcd090;
        case 0x1dcd0a0: goto L1dcd0a0;
        case 0x1dcd168: goto L1dcd168;
        case 0x1dcd0ac: goto L1dcd0ac;
        case 0x1dcd194: goto L1dcd194;
        case 0x1dcd1b4: goto L1dcd1b4;
        default: break;
        }
        call.open(0x100, saves);
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = 0;
        r[6].ud[0] = 0xa;
        if (call.callGuest(8, 0x133070, 0x1dccd4c)) // CTextureManager::ReloadTexture
            return;
    L1dccd4c:
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = 0x1e1ba30;
        if (call.callGuest(8, 0x1439c0, 0x1dccd5c)) // CMap::Draw
            return;
    L1dccd5c:
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = 0x1e1a450;
        if (call.callGuest(8, 0x1439c0, 0x1dccd6c)) // CMap::Draw
            return;
    L1dccd6c:
        if (call.callGuest(8, 0x1dcb020, 0x1dccd74)) // WaterProcess
            return;
    L1dccd74:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = 0;
        r[6].ud[0] = 0x17;
        if (call.callGuest(8, 0x133070, 0x1dccd8c)) // CTextureManager::ReloadTexture
            return;
    L1dccd8c:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0488;
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x1dccda8)) // CTextureManager::GetTexture
            return;
    L1dccda8:
        r[4].ud[0] = DC_FIELD(CTexture, tex0, call.ram, r[2].uw[0]);
        if (call.callGuest(8, 0x1308a0, 0x1dccdb4)) // MGBeginDrawShadow
            return;
    L1dccdb4:
        r[16] = {};
        goto L1dcce1c;
        for (;;)
        {
        L1dccdc0:
            r[3].ud[0] = sx(((((r[16].uw[0] << 1) + r[16].uw[0]) << 2) + r[16].uw[0]) << 2);
            r[2].ud[0] = 0x1e30000;
            r[2].ud[0] = sx(0x1e2e9f0u + r[3].uw[0]);
            r[2].ud[0] = DC_MEMBER(CScriptActor, on, call.ram, r[2].uw[0]);
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = 0x11b0;
                r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
                r[2].ud[0] = 0x1df0000;
                r[2].ud[0] = 0x1defee0;
                r[17].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[4] = r[17];
                if (call.callGuest(8, 0x138c90, 0x1dcce0c)) // CCharacter::ShadowStep
                    return;
            L1dcce0c:
                r[4] = r[17];
                if (call.callGuest(8, 0x139700, 0x1dcce18)) // CCharacter::DrawShadow
                    return;
            }
        L1dcce18:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1dcce1c:
            r[2].ud[0] = sd(r[16].ud[0]) < 9 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1dccdc0))
                return;
        }
        r[4].ud[0] = 0x34;
        if (call.callGuest(8, 0x130b30, 0x1dcce34)) // MGEndDrawShadow
            return;
    L1dcce34:
        r[16] = {};
        goto L1dccf6c;
        for (;;)
        {
        L1dcce40:
            r[3].ud[0] = sx(((((r[16].uw[0] << 1) + r[16].uw[0]) << 2) + r[16].uw[0]) << 2);
            r[2].ud[0] = 0x1e30000;
            r[2].ud[0] = sx(0x1e2e9f0u + r[3].uw[0]);
            r[2].ud[0] = DC_MEMBER(CScriptActor, on, call.ram, r[2].uw[0]);
            if (r[2].ud[0] != 0)
            {
                r[4].ud[0] = sx(call.sp() + 0x50);
                r[2].ud[0] = 0x250000;
                r[5].ud[0] = 0x251b80;
                if (call.callGuest(8, 0x121840, 0x1dcce80)) // sceVu0CopyMatrix
                    return;
            L1dcce80:
                r[4].ud[0] = sx(call.sp() + 0x90);
                r[2].ud[0] = 0x250000;
                r[5].ud[0] = 0x251bc0;
                if (call.callGuest(8, 0x121840, 0x1dcce94)) // sceVu0CopyMatrix
                    return;
            L1dcce94:
                if (r[16].ud[0] == 0)
                {
                    r[1].ud[0] = 0x1e30000;
                    r[3].ud[0] = sx(titleScript(call.ram).step);
                    r[2].ud[0] = 6;
                    if (r[3].ud[0] == r[2].ud[0])
                    {
                        if (call.callGuest(8, 0x1dcd1d0, 0x1dcceb8)) // AtraLight
                            return;
                    }
                }
            L1dcceb8:
                r[2].ud[0] = 0x1e40000;
                r[17].ud[0] = sx(0x1e3d010u + r[16].uw[0]);
                r[6].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_ELEMENT(CharaTexLoad, texSlot, call.ram, r[17].uw[0])));
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                r[5].ud[0] = 0;
                if (call.callGuest(8, 0x133070, 0x1dccedc)) // CTextureManager::ReloadTexture
                    return;
            L1dccedc:
                r[2].ud[0] = 0x11b0;
                r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
                r[2].ud[0] = 0x1df0000;
                r[2].ud[0] = 0x1defee0;
                r[18].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[5].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[17].uw[0])));
                r[4] = r[18];
                if (call.callGuest(8, 0x138050, 0x1dccf00)) // CCharacter::TextureAnime
                    return;
            L1dccf00:
                r[4] = r[18];
                if (call.callGuest(8, 0x138530, 0x1dccf0c)) // CCharacter::Step
                    return;
            L1dccf0c:
                r[4] = r[18];
                r[5] = {};
                if (call.callGuest(8, 0x138e50, 0x1dccf1c)) // CCharacter::ClothStep
                    return;
            L1dccf1c:
                r[4] = r[18];
                if (call.callGuest(8, 0x139310, 0x1dccf28)) // CCharacter::Draw
                    return;
            L1dccf28:
                r[2].ud[0] = 0x250000;
                r[4].ud[0] = 0x251b80;
                r[5].ud[0] = sx(call.sp() + 0x50);
                if (call.callGuest(8, 0x121840, 0x1dccf3c)) // sceVu0CopyMatrix
                    return;
            L1dccf3c:
                r[2].ud[0] = 0x250000;
                r[4].ud[0] = 0x251bc0;
                r[5].ud[0] = sx(call.sp() + 0x90);
                if (call.callGuest(8, 0x121840, 0x1dccf50)) // sceVu0CopyMatrix
                    return;
            L1dccf50:
                r[2].ud[0] = 0x250000;
                r[4].ud[0] = 0x251b80;
                r[2].ud[0] = 0x250000;
                r[5].ud[0] = 0x251bc0;
                if (call.callGuest(8, 0x12dc20, 0x1dccf68)) // MGSetPLight
                    return;
            }
        L1dccf68:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1dccf6c:
            r[2].ud[0] = sd(r[16].ud[0]) < 9 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1dcce40))
                return;
        }
        if (call.callGuest(8, 0x12e280, 0x1dccf80)) // GetVif1Packet
            return;
    L1dccf80:
        r[3].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5] = r[2];
        r[6] = {};
        if (call.callGuest(8, 0x133070, 0x1dccf98)) // CTextureManager::ReloadTexture
            return;
    L1dccf98:
        r[1].ud[0] = 0x1e30000;
        r[3].ud[0] = sx(titleScript(call.ram).step);
        r[2].ud[0] = 4;
        if (r[3].ud[0] == r[2].ud[0])
        {
            r[1].ud[0] = 0x1df0000;
            r[2].ud[0] = sx(opChara(call.ram, 0).rootFrame);
            r[4].ud[0] = sx(call.sp() + 0xd0);
            r[5].ud[0] = sx(r[2].uw[0] + 0x220);
            if (call.callGuest(8, 0x121830, 0x1dccfc4)) // sceVu0CopyVector
                return;
        L1dccfc4:
            r[2].ud[0] = 0x1e50000;
            r[4].ud[0] = 0x1e51540;
            r[5].ud[0] = 1;
            if (call.callGuest(8, 0x163470, 0x1dccfd8)) // CRunEffect::Lighting
                return;
        L1dccfd8:
            r[1].ud[0] = 0x1df0000;
            f[12] = opChara(call.ram, 0).motionFrame;
            if (call.callGuest(8, 0x1110b0, 0x1dccfe8)) // fptosi
                return;
        L1dccfe8:
            r[3].ud[0] = sd(r[2].ud[0]) < 73 ? 1 : 0;
            if (r[3].ud[0] == 0)
            {
                r[3].ud[0] = sd(r[2].ud[0]) < 74 ? 1 : 0;
                if (r[3].ud[0] != 0)
                    goto L1dcd018;
            }
            r[3].ud[0] = sd(r[2].ud[0]) < 83 ? 1 : 0;
            if (r[3].ud[0] == 0)
            {
                r[1].ud[0] = sd(r[2].ud[0]) < 84 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                L1dcd018:
                    r[2].ud[0] = 0x1e50000;
                    r[4].ud[0] = 0x1e51540;
                    r[5].ud[0] = sx(call.sp() + 0xd0);
                    if (call.callGuest(8, 0x1638f0, 0x1dcd02c)) // CRunEffect::Set
                        return;
                }
            }
        L1dcd02c:
            r[2].ud[0] = 0x1e50000;
            r[4].ud[0] = 0x1e51540;
            if (call.callGuest(8, 0x163980, 0x1dcd03c)) // CRunEffect::Step
                return;
        L1dcd03c:
            r[2].ud[0] = 0x1e50000;
            r[4].ud[0] = 0x1e51540;
            if (call.callGuest(8, 0x163480, 0x1dcd04c)) // CRunEffect::Draw
                return;
        }
    L1dcd04c:
        r[3].ud[0] = sx(world().titleSceneSlot);
        r[2].ud[0] = 0x11b0;
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
        r[2].ud[0] = 0x1e50000;
        r[2].ud[0] = sx(0x1e4c4acu + r[3].uw[0]);
        w.titleCamera = DC_MEMBER(CCharacter, rootFrame, call.ram, r[2].uw[0]);
        r[2].ud[0] = sx(w.titleCamera);
        r[4].ud[0] = sx(call.sp() + 0xe0);
        r[5].ud[0] = sx(r[2].uw[0] + 0x220);
        if (call.callGuest(8, 0x121830, 0x1dcd080)) // sceVu0CopyVector
            return;
    L1dcd080:
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = 0x1e2e980;
        if (call.callGuest(8, 0x1616f0, 0x1dcd090)) // CFireOmni::FireStep
            return;
    L1dcd090:
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = 0x1e2e980;
        if (call.callGuest(8, 0x1617c0, 0x1dcd0a0)) // CFireOmni::FireCreate
            return;
    L1dcd0a0:
        r[16] = {};
        goto L1dcd16c;
        for (;;)
        {
        L1dcd0ac:
            r[4].ud[0] = sx(r[16].uw[0] << 4);
            r[2].ud[0] = 0x1e20000;
            r[3].ud[0] = sx(0x1e1d728u + r[4].uw[0]);
            f[1] = 0x41200000;
            f[3] = bozo::fdiv(call.ctx, DC_MEMBER(FVector, z, call.ram, r[3].uw[0]), f[1]);
            r[2].ud[0] = 0x1e20000;
            r[2].ud[0] = sx(0x1e1d724u + r[4].uw[0]);
            f[2] = bozo::fdiv(call.ctx, DC_MEMBER(FVector, y, call.ram, r[2].uw[0]), f[1]);
            r[2].ud[0] = 0x1e20000;
            r[2].ud[0] = sx(0x1e1d720u + r[4].uw[0]);
            r[1].ud[0] = 0x1e30000;
            titleFire(call.ram).posX = bozo::fmul(call.ctx, f[1], bozo::fdiv(call.ctx, DC_MEMBER(FVector, x, call.ram, r[2].uw[0]), f[1]));
            r[1].ud[0] = 0x1e30000;
            titleFire(call.ram).posY = bozo::fmul(call.ctx, f[1], f[2]);
            f[0] = bozo::fmul(call.ctx, f[1], f[3]);
            r[1].ud[0] = 0x1e30000;
            titleFire(call.ram).posZ = f[0];
            r[1].ud[0] = 0x1e30000;
            titleFire(call.ram).posW = 0x3f800000;
            r[2].ud[0] = 0x1e20000;
            r[3].ud[0] = sx(0x1e1dd20u + (r[16].uw[0] << 2));
            f[13] = 0x41700000;
            r[2].ud[0] = 0x1e30000;
            r[4].ud[0] = 0x1e2e980;
            r[5].ud[0] = 1;
            r[6] = r[5];
            r[2].ud[0] = 0x1e30000;
            r[7].ud[0] = 0x1e2e680;
            r[8].ud[0] = sx(call.sp() + 0xe0);
            f[12] = DC_ELEMENT(OpFires, size, call.ram, r[3].uw[0]);
            r[9].ud[0] = 3;
            if (call.callGuest(8, 0x161ac0, 0x1dcd168)) // CFireOmni::DrawFire
                return;
        L1dcd168:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1dcd16c:
            r[2].ud[0] = sd(r[16].ud[0]) < sd(sx(world().opObjCount)) ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1dcd0ac))
                return;
        }
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = 0;
        r[6].ud[0] = 0x16;
        if (call.callGuest(8, 0x133070, 0x1dcd194)) // CTextureManager::ReloadTexture
            return;
    L1dcd194:
        r[4].ud[0] = sx(call.sp() + 0xf8);
        r[2].ud[0] = dword(call, call.gpRelative(-0x7570));
        dword(call, r[4].uw[0]) = r[2].ud[0];
        r[5].ud[0] = 2;
        r[6].ud[0] = 0x20;
        r[7] = {};
        if (call.callGuest(8, 0x1652c0, 0x1dcd1b4)) // DepthOfField
            return;
    L1dcd1b4:
        call.close(0x100, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dccd20, 0x1dccd4c, 0x1dccd5c, 0x1dccd6c, 0x1dccd74, 0x1dccd8c, 0x1dccda8, 0x1dccdb4,
                              0x1dcce0c, 0x1dcce18, 0x1dccdc0, 0x1dcce34, 0x1dcce80, 0x1dcce94, 0x1dcceb8, 0x1dccedc,
                              0x1dccf00, 0x1dccf0c, 0x1dccf1c, 0x1dccf28, 0x1dccf3c, 0x1dccf50, 0x1dccf68, 0x1dcce40,
                              0x1dccf80, 0x1dccf98, 0x1dccfc4, 0x1dccfd8, 0x1dccfe8, 0x1dcd02c, 0x1dcd03c, 0x1dcd04c,
                              0x1dcd080, 0x1dcd090, 0x1dcd0a0, 0x1dcd168, 0x1dcd0ac, 0x1dcd194, 0x1dcd1b4);

    // void DrawProcC(): the title's scene C drawn.
    DC_OVERLAY_ROUTINE(title, 0x1dcdae0, "DrawProcC__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1dcdb08: goto L1dcdb08;
        case 0x1dcdb3c: goto L1dcdb3c;
        case 0x1dcdb14: goto L1dcdb14;
        case 0x1dcdb54: goto L1dcdb54;
        case 0x1dcdb6c: goto L1dcdb6c;
        case 0x1dcdb88: goto L1dcdb88;
        case 0x1dcdb94: goto L1dcdb94;
        case 0x1dcdbec: goto L1dcdbec;
        case 0x1dcdbf8: goto L1dcdbf8;
        case 0x1dcdba0: goto L1dcdba0;
        case 0x1dcdc14: goto L1dcdc14;
        case 0x1dcdc70: goto L1dcdc70;
        case 0x1dcdc90: goto L1dcdc90;
        case 0x1dcdca0: goto L1dcdca0;
        case 0x1dcdcac: goto L1dcdcac;
        case 0x1dcdc20: goto L1dcdc20;
        case 0x1dcdcc4: goto L1dcdcc4;
        case 0x1dcdcdc: goto L1dcdcdc;
        case 0x1dcdd10: goto L1dcdd10;
        case 0x1dcdd20: goto L1dcdd20;
        case 0x1dcdd30: goto L1dcdd30;
        case 0x1dcddf8: goto L1dcddf8;
        case 0x1dcdd3c: goto L1dcdd3c;
        case 0x1dcde24: goto L1dcde24;
        case 0x1dcde44: goto L1dcde44;
        default: break;
        }
        call.open(0x60, saves);
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = 0;
        r[6].ud[0] = 0xa;
        if (call.callGuest(8, 0x133070, 0x1dcdb08)) // CTextureManager::ReloadTexture
            return;
    L1dcdb08:
        r[16] = {};
        goto L1dcdb40;
        for (;;)
        {
        L1dcdb14:
            r[3].ud[0] = sx(((r[16].uw[0] << 4) - r[16].uw[0]) << 4);
            r[2].ud[0] = 0x1e20000;
            r[2].ud[0] = 0x1e1f6b0;
            r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, draw, call.ram, DC_MEMBER(CMapObject, vtable, call.ram, r[4].uw[0] + 0xa0) + 0x94));
            if (call.callGuest(8, r[25].uw[0], 0x1dcdb3c))
                return;
        L1dcdb3c:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1dcdb40:
            r[2].ud[0] = sd(r[16].ud[0]) < 26 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1dcdb14))
                return;
        }
        if (call.callGuest(8, 0x1dcb020, 0x1dcdb54)) // WaterProcess
            return;
    L1dcdb54:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = 0;
        r[6].ud[0] = 0x17;
        if (call.callGuest(8, 0x133070, 0x1dcdb6c)) // CTextureManager::ReloadTexture
            return;
    L1dcdb6c:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0488;
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x1dcdb88)) // CTextureManager::GetTexture
            return;
    L1dcdb88:
        r[4].ud[0] = DC_FIELD(CTexture, tex0, call.ram, r[2].uw[0]);
        if (call.callGuest(8, 0x1308a0, 0x1dcdb94)) // MGBeginDrawShadow
            return;
    L1dcdb94:
        r[16] = {};
        goto L1dcdbfc;
        for (;;)
        {
        L1dcdba0:
            r[3].ud[0] = sx(((((r[16].uw[0] << 1) + r[16].uw[0]) << 2) + r[16].uw[0]) << 2);
            r[2].ud[0] = 0x1e30000;
            r[2].ud[0] = sx(0x1e2e9f0u + r[3].uw[0]);
            r[2].ud[0] = DC_MEMBER(CScriptActor, on, call.ram, r[2].uw[0]);
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = 0x11b0;
                r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
                r[2].ud[0] = 0x1df0000;
                r[2].ud[0] = 0x1defee0;
                r[17].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[4] = r[17];
                if (call.callGuest(8, 0x138c90, 0x1dcdbec)) // CCharacter::ShadowStep
                    return;
            L1dcdbec:
                r[4] = r[17];
                if (call.callGuest(8, 0x139700, 0x1dcdbf8)) // CCharacter::DrawShadow
                    return;
            }
        L1dcdbf8:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1dcdbfc:
            r[2].ud[0] = sd(r[16].ud[0]) < 9 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1dcdba0))
                return;
        }
        r[4].ud[0] = 0x34;
        if (call.callGuest(8, 0x130b30, 0x1dcdc14)) // MGEndDrawShadow
            return;
    L1dcdc14:
        r[16] = {};
        goto L1dcdcb0;
        for (;;)
        {
        L1dcdc20:
            r[3].ud[0] = sx(((((r[16].uw[0] << 1) + r[16].uw[0]) << 2) + r[16].uw[0]) << 2);
            r[2].ud[0] = 0x1e30000;
            r[2].ud[0] = sx(0x1e2e9f0u + r[3].uw[0]);
            r[2].ud[0] = DC_MEMBER(CScriptActor, on, call.ram, r[2].uw[0]);
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = 0x1e40000;
                r[2].ud[0] = sx(0x1e3d010u + r[16].uw[0]);
                r[6].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_ELEMENT(CharaTexLoad, texSlot, call.ram, r[2].uw[0])));
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                r[5].ud[0] = 0;
                if (call.callGuest(8, 0x133070, 0x1dcdc70)) // CTextureManager::ReloadTexture
                    return;
            L1dcdc70:
                r[2].ud[0] = 0x11b0;
                r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
                r[2].ud[0] = 0x1df0000;
                r[2].ud[0] = 0x1defee0;
                r[17].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[4] = r[17];
                if (call.callGuest(8, 0x138530, 0x1dcdc90)) // CCharacter::Step
                    return;
            L1dcdc90:
                r[4] = r[17];
                r[5] = {};
                if (call.callGuest(8, 0x138e50, 0x1dcdca0)) // CCharacter::ClothStep
                    return;
            L1dcdca0:
                r[4] = r[17];
                if (call.callGuest(8, 0x139310, 0x1dcdcac)) // CCharacter::Draw
                    return;
            }
        L1dcdcac:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1dcdcb0:
            r[2].ud[0] = sd(r[16].ud[0]) < 9 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1dcdc20))
                return;
        }
        if (call.callGuest(8, 0x12e280, 0x1dcdcc4)) // GetVif1Packet
            return;
    L1dcdcc4:
        r[3].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5] = r[2];
        r[6] = {};
        if (call.callGuest(8, 0x133070, 0x1dcdcdc)) // CTextureManager::ReloadTexture
            return;
    L1dcdcdc:
        r[3].ud[0] = sx(world().titleSceneSlot);
        r[2].ud[0] = 0x11b0;
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
        r[2].ud[0] = 0x1e50000;
        r[2].ud[0] = sx(0x1e4c4acu + r[3].uw[0]);
        w.titleCamera = DC_MEMBER(CCharacter, rootFrame, call.ram, r[2].uw[0]);
        r[2].ud[0] = sx(w.titleCamera);
        r[4].ud[0] = sx(call.sp() + 0x40);
        r[5].ud[0] = sx(r[2].uw[0] + 0x220);
        if (call.callGuest(8, 0x121830, 0x1dcdd10)) // sceVu0CopyVector
            return;
    L1dcdd10:
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = 0x1e2e980;
        if (call.callGuest(8, 0x1616f0, 0x1dcdd20)) // CFireOmni::FireStep
            return;
    L1dcdd20:
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = 0x1e2e980;
        if (call.callGuest(8, 0x1617c0, 0x1dcdd30)) // CFireOmni::FireCreate
            return;
    L1dcdd30:
        r[16] = {};
        goto L1dcddfc;
        for (;;)
        {
        L1dcdd3c:
            r[4].ud[0] = sx(r[16].uw[0] << 4);
            r[2].ud[0] = 0x1e20000;
            r[3].ud[0] = sx(0x1e1d728u + r[4].uw[0]);
            f[1] = 0x41200000;
            f[3] = bozo::fdiv(call.ctx, DC_MEMBER(FVector, z, call.ram, r[3].uw[0]), f[1]);
            r[2].ud[0] = 0x1e20000;
            r[2].ud[0] = sx(0x1e1d724u + r[4].uw[0]);
            f[2] = bozo::fdiv(call.ctx, DC_MEMBER(FVector, y, call.ram, r[2].uw[0]), f[1]);
            r[2].ud[0] = 0x1e20000;
            r[2].ud[0] = sx(0x1e1d720u + r[4].uw[0]);
            r[1].ud[0] = 0x1e30000;
            titleFire(call.ram).posX = bozo::fmul(call.ctx, f[1], bozo::fdiv(call.ctx, DC_MEMBER(FVector, x, call.ram, r[2].uw[0]), f[1]));
            r[1].ud[0] = 0x1e30000;
            titleFire(call.ram).posY = bozo::fmul(call.ctx, f[1], f[2]);
            f[0] = bozo::fmul(call.ctx, f[1], f[3]);
            r[1].ud[0] = 0x1e30000;
            titleFire(call.ram).posZ = f[0];
            r[1].ud[0] = 0x1e30000;
            titleFire(call.ram).posW = 0x3f800000;
            r[2].ud[0] = 0x1e20000;
            r[3].ud[0] = sx(0x1e1dd20u + (r[16].uw[0] << 2));
            f[13] = 0x41700000;
            r[2].ud[0] = 0x1e30000;
            r[4].ud[0] = 0x1e2e980;
            r[5].ud[0] = 1;
            r[6] = r[5];
            r[2].ud[0] = 0x1e30000;
            r[7].ud[0] = 0x1e2e680;
            r[8].ud[0] = sx(call.sp() + 0x40);
            f[12] = DC_ELEMENT(OpFires, size, call.ram, r[3].uw[0]);
            r[9].ud[0] = 2;
            if (call.callGuest(8, 0x161ac0, 0x1dcddf8)) // CFireOmni::DrawFire
                return;
        L1dcddf8:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1dcddfc:
            r[2].ud[0] = sd(r[16].ud[0]) < sd(sx(world().opObjCount)) ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1dcdd3c))
                return;
        }
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = 0;
        r[6].ud[0] = 0x16;
        if (call.callGuest(8, 0x133070, 0x1dcde24)) // CTextureManager::ReloadTexture
            return;
    L1dcde24:
        r[4].ud[0] = sx(call.sp() + 0x58);
        r[2].ud[0] = dword(call, call.gpRelative(-0x7568));
        dword(call, r[4].uw[0]) = r[2].ud[0];
        r[5].ud[0] = 2;
        r[6].ud[0] = 0x20;
        r[7] = {};
        if (call.callGuest(8, 0x1652c0, 0x1dcde44)) // DepthOfField
            return;
    L1dcde44:
        call.close(0x60, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dcdae0, 0x1dcdb08, 0x1dcdb3c, 0x1dcdb14, 0x1dcdb54, 0x1dcdb6c, 0x1dcdb88, 0x1dcdb94,
                              0x1dcdbec, 0x1dcdbf8, 0x1dcdba0, 0x1dcdc14, 0x1dcdc70, 0x1dcdc90, 0x1dcdca0, 0x1dcdcac,
                              0x1dcdc20, 0x1dcdcc4, 0x1dcdcdc, 0x1dcdd10, 0x1dcdd20, 0x1dcdd30, 0x1dcddf8, 0x1dcdd3c,
                              0x1dcde24, 0x1dcde44);

    // void DrawProcH(): the title's scene H drawn.
    DC_OVERLAY_ROUTINE(title, 0x1dd08e0, "DrawProcH__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1dd0908: goto L1dd0908;
        case 0x1dd0918: goto L1dd0918;
        case 0x1dd0928: goto L1dd0928;
        case 0x1dd0954: goto L1dd0954;
        case 0x1dd0964: goto L1dd0964;
        case 0x1dd0978: goto L1dd0978;
        case 0x1dd0988: goto L1dd0988;
        case 0x1dd09a0: goto L1dd09a0;
        case 0x1dd09bc: goto L1dd09bc;
        case 0x1dd09c8: goto L1dd09c8;
        case 0x1dd0a20: goto L1dd0a20;
        case 0x1dd0a2c: goto L1dd0a2c;
        case 0x1dd09d4: goto L1dd09d4;
        case 0x1dd0a48: goto L1dd0a48;
        case 0x1dd0ab0: goto L1dd0ab0;
        case 0x1dd0ad0: goto L1dd0ad0;
        case 0x1dd0ae0: goto L1dd0ae0;
        case 0x1dd0aec: goto L1dd0aec;
        case 0x1dd0a54: goto L1dd0a54;
        case 0x1dd0b04: goto L1dd0b04;
        case 0x1dd0b1c: goto L1dd0b1c;
        case 0x1dd0b50: goto L1dd0b50;
        case 0x1dd0b60: goto L1dd0b60;
        case 0x1dd0b70: goto L1dd0b70;
        case 0x1dd0c38: goto L1dd0c38;
        case 0x1dd0b7c: goto L1dd0b7c;
        case 0x1dd0c64: goto L1dd0c64;
        case 0x1dd0c84: goto L1dd0c84;
        default: break;
        }
        call.open(0x60, saves);
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = 0;
        r[6].ud[0] = 0xa;
        if (call.callGuest(8, 0x133070, 0x1dd0908)) // CTextureManager::ReloadTexture
            return;
    L1dd0908:
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = 0x1e1ba30;
        if (call.callGuest(8, 0x1439c0, 0x1dd0918)) // CMap::Draw
            return;
    L1dd0918:
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = 0x1e1a450;
        if (call.callGuest(8, 0x1439c0, 0x1dd0928)) // CMap::Draw
            return;
    L1dd0928:
        r[1].ud[0] = 0x1e30000;
        r[2].ud[0] = titleScript(call.ram).actors[3].on;
        if (r[2].ud[0] != 0)
        {
            r[1].ud[0] = 0x1e40000;
            r[6].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(titleCharaTex(call.ram).texSlot[3]));
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[5].ud[0] = 0;
            if (call.callGuest(8, 0x133070, 0x1dd0954)) // CTextureManager::ReloadTexture
                return;
        L1dd0954:
            r[2].ud[0] = 0x1df0000;
            r[4].ud[0] = 0x1df33f0;
            if (call.callGuest(8, 0x138530, 0x1dd0964)) // CCharacter::Step
                return;
        L1dd0964:
            r[2].ud[0] = 0x1df0000;
            r[4].ud[0] = 0x1df33f0;
            r[5] = {};
            if (call.callGuest(8, 0x138e50, 0x1dd0978)) // CCharacter::ClothStep
                return;
        L1dd0978:
            r[2].ud[0] = 0x1df0000;
            r[4].ud[0] = 0x1df33f0;
            if (call.callGuest(8, 0x139310, 0x1dd0988)) // CCharacter::Draw
                return;
        }
    L1dd0988:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = 0;
        r[6].ud[0] = 0x17;
        if (call.callGuest(8, 0x133070, 0x1dd09a0)) // CTextureManager::ReloadTexture
            return;
    L1dd09a0:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0488;
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x1dd09bc)) // CTextureManager::GetTexture
            return;
    L1dd09bc:
        r[4].ud[0] = DC_FIELD(CTexture, tex0, call.ram, r[2].uw[0]);
        if (call.callGuest(8, 0x1308a0, 0x1dd09c8)) // MGBeginDrawShadow
            return;
    L1dd09c8:
        r[16] = {};
        goto L1dd0a30;
        for (;;)
        {
        L1dd09d4:
            r[3].ud[0] = sx(((((r[16].uw[0] << 1) + r[16].uw[0]) << 2) + r[16].uw[0]) << 2);
            r[2].ud[0] = 0x1e30000;
            r[2].ud[0] = sx(0x1e2e9f0u + r[3].uw[0]);
            r[2].ud[0] = DC_MEMBER(CScriptActor, on, call.ram, r[2].uw[0]);
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = 0x11b0;
                r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
                r[2].ud[0] = 0x1df0000;
                r[2].ud[0] = 0x1defee0;
                r[17].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[4] = r[17];
                if (call.callGuest(8, 0x138c90, 0x1dd0a20)) // CCharacter::ShadowStep
                    return;
            L1dd0a20:
                r[4] = r[17];
                if (call.callGuest(8, 0x139700, 0x1dd0a2c)) // CCharacter::DrawShadow
                    return;
            }
        L1dd0a2c:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1dd0a30:
            r[2].ud[0] = sd(r[16].ud[0]) < 9 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1dd09d4))
                return;
        }
        r[4].ud[0] = 0x34;
        if (call.callGuest(8, 0x130b30, 0x1dd0a48)) // MGEndDrawShadow
            return;
    L1dd0a48:
        r[16] = {};
        goto L1dd0af0;
        for (;;)
        {
        L1dd0a54:
            r[2].ud[0] = 3;
            if (r[16].ud[0] != r[2].ud[0])
            {
                r[3].ud[0] = sx(((((r[16].uw[0] << 1) + r[16].uw[0]) << 2) + r[16].uw[0]) << 2);
                r[2].ud[0] = 0x1e30000;
                r[2].ud[0] = sx(0x1e2e9f0u + r[3].uw[0]);
                r[2].ud[0] = DC_MEMBER(CScriptActor, on, call.ram, r[2].uw[0]);
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = 0x1e40000;
                    r[2].ud[0] = sx(0x1e3d010u + r[16].uw[0]);
                    r[6].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_ELEMENT(CharaTexLoad, texSlot, call.ram, r[2].uw[0])));
                    r[2].ud[0] = 0x1c70000;
                    r[4].ud[0] = 0x1c75870;
                    r[5].ud[0] = 0;
                    if (call.callGuest(8, 0x133070, 0x1dd0ab0)) // CTextureManager::ReloadTexture
                        return;
                L1dd0ab0:
                    r[2].ud[0] = 0x11b0;
                    r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
                    r[2].ud[0] = 0x1df0000;
                    r[2].ud[0] = 0x1defee0;
                    r[17].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[4] = r[17];
                    if (call.callGuest(8, 0x138530, 0x1dd0ad0)) // CCharacter::Step
                        return;
                L1dd0ad0:
                    r[4] = r[17];
                    r[5] = {};
                    if (call.callGuest(8, 0x138e50, 0x1dd0ae0)) // CCharacter::ClothStep
                        return;
                L1dd0ae0:
                    r[4] = r[17];
                    if (call.callGuest(8, 0x139310, 0x1dd0aec)) // CCharacter::Draw
                        return;
                }
            }
        L1dd0aec:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1dd0af0:
            r[2].ud[0] = sd(r[16].ud[0]) < 9 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1dd0a54))
                return;
        }
        if (call.callGuest(8, 0x12e280, 0x1dd0b04)) // GetVif1Packet
            return;
    L1dd0b04:
        r[3].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5] = r[2];
        r[6] = {};
        if (call.callGuest(8, 0x133070, 0x1dd0b1c)) // CTextureManager::ReloadTexture
            return;
    L1dd0b1c:
        r[3].ud[0] = sx(world().titleSceneSlot);
        r[2].ud[0] = 0x11b0;
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
        r[2].ud[0] = 0x1e50000;
        r[2].ud[0] = sx(0x1e4c4acu + r[3].uw[0]);
        w.titleCamera = DC_MEMBER(CCharacter, rootFrame, call.ram, r[2].uw[0]);
        r[2].ud[0] = sx(w.titleCamera);
        r[4].ud[0] = sx(call.sp() + 0x40);
        r[5].ud[0] = sx(r[2].uw[0] + 0x220);
        if (call.callGuest(8, 0x121830, 0x1dd0b50)) // sceVu0CopyVector
            return;
    L1dd0b50:
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = 0x1e2e980;
        if (call.callGuest(8, 0x1616f0, 0x1dd0b60)) // CFireOmni::FireStep
            return;
    L1dd0b60:
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = 0x1e2e980;
        if (call.callGuest(8, 0x1617c0, 0x1dd0b70)) // CFireOmni::FireCreate
            return;
    L1dd0b70:
        r[16] = {};
        goto L1dd0c3c;
        for (;;)
        {
        L1dd0b7c:
            r[4].ud[0] = sx(r[16].uw[0] << 4);
            r[2].ud[0] = 0x1e20000;
            r[3].ud[0] = sx(0x1e1d728u + r[4].uw[0]);
            f[1] = 0x41200000;
            f[3] = bozo::fdiv(call.ctx, DC_MEMBER(FVector, z, call.ram, r[3].uw[0]), f[1]);
            r[2].ud[0] = 0x1e20000;
            r[2].ud[0] = sx(0x1e1d724u + r[4].uw[0]);
            f[2] = bozo::fdiv(call.ctx, DC_MEMBER(FVector, y, call.ram, r[2].uw[0]), f[1]);
            r[2].ud[0] = 0x1e20000;
            r[2].ud[0] = sx(0x1e1d720u + r[4].uw[0]);
            r[1].ud[0] = 0x1e30000;
            titleFire(call.ram).posX = bozo::fmul(call.ctx, f[1], bozo::fdiv(call.ctx, DC_MEMBER(FVector, x, call.ram, r[2].uw[0]), f[1]));
            r[1].ud[0] = 0x1e30000;
            titleFire(call.ram).posY = bozo::fmul(call.ctx, f[1], f[2]);
            f[0] = bozo::fmul(call.ctx, f[1], f[3]);
            r[1].ud[0] = 0x1e30000;
            titleFire(call.ram).posZ = f[0];
            r[1].ud[0] = 0x1e30000;
            titleFire(call.ram).posW = 0x3f800000;
            f[13] = 0x41700000;
            r[2].ud[0] = 0x1e20000;
            r[3].ud[0] = sx(0x1e1dd20u + (r[16].uw[0] << 2));
            r[2].ud[0] = 0x1e30000;
            r[4].ud[0] = 0x1e2e980;
            r[5].ud[0] = 1;
            r[6] = r[5];
            r[2].ud[0] = 0x1e30000;
            r[7].ud[0] = 0x1e2e680;
            r[8].ud[0] = sx(call.sp() + 0x40);
            f[12] = DC_ELEMENT(OpFires, size, call.ram, r[3].uw[0]);
            r[9].ud[0] = 3;
            if (call.callGuest(8, 0x161ac0, 0x1dd0c38)) // CFireOmni::DrawFire
                return;
        L1dd0c38:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1dd0c3c:
            r[2].ud[0] = sd(r[16].ud[0]) < sd(sx(world().opObjCount)) ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1dd0b7c))
                return;
        }
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = 0;
        r[6].ud[0] = 0x16;
        if (call.callGuest(8, 0x133070, 0x1dd0c64)) // CTextureManager::ReloadTexture
            return;
    L1dd0c64:
        r[4].ud[0] = sx(call.sp() + 0x58);
        r[2].ud[0] = dword(call, call.gpRelative(-0x7530));
        dword(call, r[4].uw[0]) = r[2].ud[0];
        r[5].ud[0] = 2;
        r[6].ud[0] = 0x20;
        r[7] = {};
        if (call.callGuest(8, 0x1652c0, 0x1dd0c84)) // DepthOfField
            return;
    L1dd0c84:
        call.close(0x60, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dd08e0, 0x1dd0908, 0x1dd0918, 0x1dd0928, 0x1dd0954, 0x1dd0964, 0x1dd0978, 0x1dd0988,
                              0x1dd09a0, 0x1dd09bc, 0x1dd09c8, 0x1dd0a20, 0x1dd0a2c, 0x1dd09d4, 0x1dd0a48, 0x1dd0ab0,
                              0x1dd0ad0, 0x1dd0ae0, 0x1dd0aec, 0x1dd0a54, 0x1dd0b04, 0x1dd0b1c, 0x1dd0b50, 0x1dd0b60,
                              0x1dd0b70, 0x1dd0c38, 0x1dd0b7c, 0x1dd0c64, 0x1dd0c84);

    // void SetObjAnime(char *, CFrameVu1 *, float *, float *): an object's animation set (opObjAnimeCount).
    DC_OVERLAY_ROUTINE(title, 0x1dcaec0, "SetObjAnime__FPcP9CFrameVu1PfPf", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x1dcaf0c: goto L1dcaf0c;
        case 0x1dcafcc: goto L1dcafcc;
        case 0x1dcaff4: goto L1dcaff4;
        default: break;
        }
        call.open(0x50, saves);
        r[19] = r[4];
        r[18] = r[5];
        r[17] = r[6];
        r[16] = r[7];
        r[3].ud[0] = sx(w.opObjAnimeCount);
        r[3].ud[0] = sx(((r[3].uw[0] << 3) + r[3].uw[0]) << 4);
        r[2].ud[0] = 0x1e20000;
        r[2].ud[0] = 0x1e1c520;
        r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        if (call.callGuest(8, 0x165c90, 0x1dcaf0c)) // OBJ_ANIME_SEQ::Initialize
            return;
    L1dcaf0c:
        r[3].ud[0] = sx(w.opObjAnimeCount);
        r[2].ud[0] = sx(((r[3].uw[0] << 3) + r[3].uw[0]) << 4);
        r[3].ud[0] = 0x1e20000;
        r[3].ud[0] = sx(0x1e1c530u + r[2].uw[0]);
        DC_MEMBER(ObjAnimeSeq, type, call.ram, r[3].uw[0]) = 0;
        r[3].ud[0] = 0x1e20000;
        r[3].ud[0] = sx(0x1e1c534u + r[2].uw[0]);
        DC_MEMBER(ObjAnimeSeq, mode, call.ram, r[3].uw[0]) = 0;
        r[3].ud[0] = 0x1e20000;
        r[3].ud[0] = sx(0x1e1c540u + r[2].uw[0]);
        DC_MEMBER(ObjAnimeSeq, start[0], call.ram, r[3].uw[0]) = DC_FIELD(FVector, x, call.ram, r[17].uw[0]);
        r[3].ud[0] = 0x1e20000;
        r[3].ud[0] = sx(0x1e1c544u + r[2].uw[0]);
        DC_MEMBER(ObjAnimeSeq, start[1], call.ram, r[3].uw[0]) = DC_FIELD(FVector, y, call.ram, r[17].uw[0]);
        r[3].ud[0] = 0x1e20000;
        r[3].ud[0] = sx(0x1e1c548u + r[2].uw[0]);
        DC_MEMBER(ObjAnimeSeq, start[2], call.ram, r[3].uw[0]) = DC_FIELD(FVector, z, call.ram, r[17].uw[0]);
        r[3].ud[0] = 0x1e20000;
        r[3].ud[0] = sx(0x1e1c560u + r[2].uw[0]);
        DC_MEMBER(ObjAnimeSeq, speed[0], call.ram, r[3].uw[0]) = DC_FIELD(FVector, x, call.ram, r[16].uw[0]);
        r[3].ud[0] = 0x1e20000;
        r[3].ud[0] = sx(0x1e1c564u + r[2].uw[0]);
        DC_MEMBER(ObjAnimeSeq, speed[1], call.ram, r[3].uw[0]) = DC_FIELD(FVector, y, call.ram, r[16].uw[0]);
        f[0] = DC_FIELD(FVector, z, call.ram, r[16].uw[0]);
        r[3].ud[0] = 0x1e20000;
        r[3].ud[0] = sx(0x1e1c568u + r[2].uw[0]);
        DC_MEMBER(ObjAnimeSeq, speed[2], call.ram, r[3].uw[0]) = f[0];
        r[3].ud[0] = 0x1e20000;
        r[3].ud[0] = 0x1e1c520;
        r[4].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[5] = r[19];
        if (call.callGuest(8, 0x105568, 0x1dcafcc)) // strcpy
            return;
    L1dcafcc:
        r[3].ud[0] = sx(w.opObjAnimeCount);
        r[3].ud[0] = sx(((r[3].uw[0] << 3) + r[3].uw[0]) << 4);
        r[2].ud[0] = 0x1e20000;
        r[2].ud[0] = 0x1e1c520;
        r[5].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[4] = r[18];
        if (call.callGuest(8, 0x165d00, 0x1dcaff4)) // InitObjAnime
            return;
    L1dcaff4:
        r[3].ud[0] = sx(w.opObjAnimeCount + 0x1);
        w.opObjAnimeCount = r[3].uw[0];
        call.close(0x50, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dcaec0, 0x1dcaf0c, 0x1dcafcc, 0x1dcaff4);

    // void InitProcB(): the title's scene B set up: its objects (opObjCount, opObjAnimeCount), its slot
    // (titleSceneSlot), models and camera.
    DC_OVERLAY_ROUTINE(title, 0x1dcc570, "InitProcB__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1dcc590: goto L1dcc590;
        case 0x1dcc5d4: goto L1dcc5d4;
        case 0x1dcc5f0: goto L1dcc5f0;
        case 0x1dcc60c: goto L1dcc60c;
        case 0x1dcc628: goto L1dcc628;
        case 0x1dcc644: goto L1dcc644;
        case 0x1dcc660: goto L1dcc660;
        case 0x1dcc67c: goto L1dcc67c;
        case 0x1dcc698: goto L1dcc698;
        case 0x1dcc6b4: goto L1dcc6b4;
        case 0x1dcc6cc: goto L1dcc6cc;
        case 0x1dcc6e4: goto L1dcc6e4;
        case 0x1dcc77c: goto L1dcc77c;
        case 0x1dcc754: goto L1dcc754;
        case 0x1dcc7a8: goto L1dcc7a8;
        case 0x1dcc7bc: goto L1dcc7bc;
        case 0x1dcc7e4: goto L1dcc7e4;
        case 0x1dcc80c: goto L1dcc80c;
        case 0x1dcc850: goto L1dcc850;
        case 0x1dcc85c: goto L1dcc85c;
        case 0x1dcc884: goto L1dcc884;
        case 0x1dcc818: goto L1dcc818;
        case 0x1dcc92c: goto L1dcc92c;
        case 0x1dcc954: goto L1dcc954;
        case 0x1dcc974: goto L1dcc974;
        case 0x1dcc984: goto L1dcc984;
        case 0x1dcc990: goto L1dcc990;
        case 0x1dcc9a8: goto L1dcc9a8;
        case 0x1dcc9c8: goto L1dcc9c8;
        case 0x1dcc9e8: goto L1dcc9e8;
        case 0x1dcc9f8: goto L1dcc9f8;
        case 0x1dcca14: goto L1dcca14;
        case 0x1dcca3c: goto L1dcca3c;
        case 0x1dcca60: goto L1dcca60;
        case 0x1dcca78: goto L1dcca78;
        case 0x1dcca98: goto L1dcca98;
        case 0x1dccab4: goto L1dccab4;
        case 0x1dccac4: goto L1dccac4;
        case 0x1dccae0: goto L1dccae0;
        case 0x1dccb08: goto L1dccb08;
        case 0x1dccb2c: goto L1dccb2c;
        case 0x1dccb94: goto L1dccb94;
        case 0x1dccb5c: goto L1dccb5c;
        case 0x1dccc18: goto L1dccc18;
        case 0x1dccc20: goto L1dccc20;
        case 0x1dccc80: goto L1dccc80;
        case 0x1dccca4: goto L1dccca4;
        case 0x1dcccc4: goto L1dcccc4;
        case 0x1dccce8: goto L1dccce8;
        case 0x1dccd08: goto L1dccd08;
        default: break;
        }
        call.open(0x240, saves);
        r[2].ud[0] = 0x1de0000;
        r[6].ud[0] = 0x1ddb2b0;
        r[5].ud[0] = sx(call.sp() + 0x30);
        r[4].ud[0] = 5;
        for (;;)
        {
        L1dcc590:
            lq(call.ram, r[6].uw[0], &r[3]);
            lq(call.ram, (r[6].uw[0] + 0x10), &r[2]);
            r[6].ud[0] = sx(r[6].uw[0] + 0x20);
            r[4].ud[0] = sx(r[4].uw[0] - 0x1);
            sq(call.ram, r[5].uw[0], &r[3]);
            sq(call.ram, (r[5].uw[0] + 0x10), &r[2]);
            r[5].ud[0] = sx(r[5].uw[0] + 0x20);
            if (sd(r[4].ud[0]) <= 0)
                break;
            if (call.checkpoint(32, 0x1dcc590))
                return;
        }
        dword(call, r[5].uw[0]) = dword(call, r[6].uw[0]);
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0210;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dcc5d4)) // GetPackFile
            return;
    L1dcc5d4:
        DC_MEMBER(TitleInitProcBFrame, textures[4].name, call.ram, call.sp() + 0x60) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0220;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dcc5f0)) // GetPackFile
            return;
    L1dcc5f0:
        DC_MEMBER(TitleInitProcBFrame, textures[5].name, call.ram, call.sp() + 0x6c) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de03a8;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dcc60c)) // GetPackFile
            return;
    L1dcc60c:
        DC_MEMBER(TitleInitProcBFrame, textures[6].name, call.ram, call.sp() + 0x78) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0230;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dcc628)) // GetPackFile
            return;
    L1dcc628:
        DC_MEMBER(TitleInitProcBFrame, textures[7].name, call.ram, call.sp() + 0x84) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de03b8;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dcc644)) // GetPackFile
            return;
    L1dcc644:
        DC_MEMBER(TitleInitProcBFrame, textures[8].name, call.ram, call.sp() + 0x90) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de03c8;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dcc660)) // GetPackFile
            return;
    L1dcc660:
        DC_MEMBER(TitleInitProcBFrame, textures[9].name, call.ram, call.sp() + 0x9c) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de03d8;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dcc67c)) // GetPackFile
            return;
    L1dcc67c:
        DC_MEMBER(TitleInitProcBFrame, textures[10].name, call.ram, call.sp() + 0xa8) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de03e8;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dcc698)) // GetPackFile
            return;
    L1dcc698:
        DC_MEMBER(TitleInitProcBFrame, textures[11].name, call.ram, call.sp() + 0xb4) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de03f8;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dcc6b4)) // GetPackFile
            return;
    L1dcc6b4:
        DC_MEMBER(TitleInitProcBFrame, textures[12].name, call.ram, call.sp() + 0xc0) = r[2].uw[0];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = 0x3fe0;
        if (call.callGuest(8, 0x130fc0, 0x1dcc6cc)) // CTextureManager::Initialize
            return;
    L1dcc6cc:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = sx(0xffffffff);
        r[6].ud[0] = sx(call.sp() + 0x30);
        if (call.callGuest(8, 0x133f20, 0x1dcc6e4)) // CTextureManager::LoadTextureBlock
            return;
    L1dcc6e4:
        r[1].ud[0] = 0x1e40000;
        titleCharaTex(call.ram).texSlot[0] = static_cast<uint8_t>(1);
        r[1].ud[0] = 0x1e40000;
        titleCharaTex(call.ram).texSlot[1] = static_cast<uint8_t>(2);
        r[1].ud[0] = 0x1e40000;
        titleCharaTex(call.ram).texSlot[2] = static_cast<uint8_t>(3);
        r[1].ud[0] = 0x1e40000;
        titleCharaTex(call.ram).texSlot[3] = static_cast<uint8_t>(4);
        r[1].ud[0] = 0x1e40000;
        titleCharaTex(call.ram).texSlot[7] = static_cast<uint8_t>(8);
        r[1].ud[0] = 0x1e40000;
        titleCharaTex(call.ram).texSlot[8] = static_cast<uint8_t>(9);
        r[2].ud[0] = 0x1de0000;
        r[2].ud[0] = 0x1ddb360;
        r[3].ud[0] = sx(call.sp() + 0xe0);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        r[1].ud[0] = 0x1e40000;
        charaDataBuffer(call.ram).used = 0;
        r[16] = {};
        goto L1dcc780;
        for (;;)
        {
        L1dcc754:
            r[3].ud[0] = sx(((((r[16].uw[0] << 2) + r[16].uw[0]) << 1) + r[16].uw[0]) << 3);
            r[2].ud[0] = 0x1e50000;
            r[2].ud[0] = 0x1e50af0;
            r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            if (call.callGuest(8, 0x1670d0, 0x1dcc77c)) // CTexAnimeData::Initialize
                return;
        L1dcc77c:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1dcc780:
            r[2].ud[0] = sd(r[16].ud[0]) < 30 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1dcc754))
                return;
        }
        r[2].ud[0] = 0x1df0000;
        r[4].ud[0] = 0x1df33f0;
        r[2].ud[0] = 0x1e50000;
        r[5].ud[0] = 0x1e50af0;
        r[6].ud[0] = 0x1e;
        if (call.callGuest(8, 0x137ff0, 0x1dcc7a8)) // CCharacter::InitializeTexAnime
            return;
    L1dcc7a8:
        r[2].ud[0] = 0x1df0000;
        r[4].ud[0] = 0x1df33f0;
        r[5] = {};
        if (call.callGuest(8, 0x138080, 0x1dcc7bc)) // CCharacter::TexAnimeOn
            return;
    L1dcc7bc:
        r[2].ud[0] = 0x1df0000;
        r[4].ud[0] = 0x1defee0;
        r[5].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[6].ud[0] = 0x1de0408;
        r[2].ud[0] = 0x1e40000;
        r[7].ud[0] = 0x1e3d020;
        r[8] = {};
        if (call.callGuest(8, 0x1397f0, 0x1dcc7e4)) // CCharacter::LoadPackData
            return;
    L1dcc7e4:
        r[2].ud[0] = 0x1df0000;
        r[4].ud[0] = 0x1defee0;
        r[5].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[6].ud[0] = 0x1de0418;
        r[2].ud[0] = 0x1e40000;
        r[7].ud[0] = 0x1e3d020;
        r[8] = {};
        if (call.callGuest(8, 0x1397f0, 0x1dcc80c)) // CCharacter::LoadPackData
            return;
    L1dcc80c:
        r[16] = {};
        goto L1dcc8d0;
        for (;;)
        {
        L1dcc818:
            r[2].ud[0] = 0x11b0;
            r[17].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
            r[2].ud[0] = 0x1df0000;
            r[4].ud[0] = sx(0x1defee0u + r[17].uw[0]);
            r[5].ud[0] = sx(world().readBuffer);
            r[6].ud[0] = sx(DC_ELEMENT(TitleInitProcBFrame, packNames, call.ram, ((r[16].uw[0] << 2) + call.sp()) + 0xe0));
            r[2].ud[0] = 0x1e40000;
            r[7].ud[0] = 0x1e3d020;
            r[8] = {};
            if (call.callGuest(8, 0x1397f0, 0x1dcc850)) // CCharacter::LoadPackData
                return;
        L1dcc850:
            r[4].ud[0] = sx(call.sp() + 0xf0);
            if (call.callGuest(8, 0x127d40, 0x1dcc85c)) // CFrameAttr::CFrameAttr
                return;
        L1dcc85c:
            DC_MEMBER(FrameAttributes, scissor, call.ram, call.sp() + 0xf8) = static_cast<uint8_t>(0);
            r[2].ud[0] = 0x1df0000;
            r[2].ud[0] = sx(0x1deff9cu + r[17].uw[0]);
            r[4].ud[0] = sx(DC_MEMBER(CCharacter, rootFrame, call.ram, r[2].uw[0]));
            r[5].ud[0] = sx(call.sp() + 0xf0);
            r[6].ud[0] = 1;
            r[7].ud[0] = 4;
            if (call.callGuest(8, 0x128b50, 0x1dcc884)) // CFrame::SetAttr
                return;
        L1dcc884:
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
        L1dcc8d0:
            r[2].ud[0] = sd(r[16].ud[0]) < 4 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1dcc818))
                return;
        }
        r[1].ud[0] = 0x1df0000;
        opChara(call.ram, 1).motionFrame = 0x41200000;
        r[1].ud[0] = 0x1df0000;
        opChara(call.ram, 2).motionFrame = 0x41f00000;
        r[2].ud[0] = 0x1e40000;
        r[1].ud[0] = 0x1df0000;
        opChara(call.ram, 0).clothWind = 0x1e3ccc0;
        r[2].ud[0] = 0x1df0000;
        r[4].ud[0] = 0x1df7ab0;
        r[5].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[6].ud[0] = 0x1de0428;
        r[2].ud[0] = 0x1e40000;
        r[7].ud[0] = 0x1e3d020;
        r[8] = {};
        if (call.callGuest(8, 0x1397f0, 0x1dcc92c)) // CCharacter::LoadPackData
            return;
    L1dcc92c:
        r[2].ud[0] = 0x1e00000;
        r[4].ud[0] = 0x1df8c60;
        r[5].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[6].ud[0] = 0x1de0438;
        r[2].ud[0] = 0x1e40000;
        r[7].ud[0] = 0x1e3d020;
        r[8] = {};
        if (call.callGuest(8, 0x1397f0, 0x1dcc954)) // CCharacter::LoadPackData
            return;
    L1dcc954:
        w.opObjCount = 0;
        w.opObjAnimeCount = 0;
        r[1].ud[0] = 0x1df0000;
        mapDataBuffer(call.ram).used = 0;
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = 0x1e1ba30;
        if (call.callGuest(8, 0x143aa0, 0x1dcc974)) // CMap::Initialize
            return;
    L1dcc974:
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = 0x1e1a450;
        if (call.callGuest(8, 0x143aa0, 0x1dcc984)) // CMap::Initialize
            return;
    L1dcc984:
        r[4].ud[0] = sx(call.sp() + 0x150);
        if (call.callGuest(8, 0x127d40, 0x1dcc990)) // CFrameAttr::CFrameAttr
            return;
    L1dcc990:
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0448;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dcc9a8)) // GetPackFile
            return;
    L1dcc9a8:
        r[4] = r[2];
        r[2].ud[0] = 0x1df0000;
        r[5].ud[0] = 0x1defeb0;
        r[6].ud[0] = 2;
        r[7] = {};
        r[8] = {};
        if (call.callGuest(8, 0x1262b0, 0x1dcc9c8)) // LoadMDSFile
            return;
    L1dcc9c8:
        r[16] = r[2];
        r[6].ud[0] = 1;
        DC_MEMBER(FrameAttributes, renderByte, call.ram, call.sp() + 0x15c) = static_cast<uint8_t>(r[6].uw[0]);
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x150);
        r[7].ud[0] = 0x40;
        if (call.callGuest(8, 0x128b50, 0x1dcc9e8)) // CFrame::SetAttr
            return;
    L1dcc9e8:
        r[4] = r[16];
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x125ef0, 0x1dcc9f8)) // SetFrameAttr
            return;
    L1dcc9f8:
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = 0x1e1ba30;
        r[5] = r[16];
        r[6] = {};
        r[7] = {};
        if (call.callGuest(8, 0x1438f0, 0x1dcca14)) // CMap::SetObject
            return;
    L1dcca14:
        r[16] = r[2];
        DC_MEMBER(FVector3, x, call.ram, call.sp() + 0x200) = 0;
        DC_MEMBER(FVector3, y, call.ram, call.sp() + 0x204) = 0;
        DC_MEMBER(FVector3, z, call.ram, call.sp() + 0x208) = 0;
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x200);
        r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, setPositionVec, call.ram, DC_FIELD(CMapObject, vtable, call.ram, r[2].uw[0]) + 0x10));
        if (call.callGuest(8, r[25].uw[0], 0x1dcca3c))
            return;
    L1dcca3c:
        DC_MEMBER(FVector3, x, call.ram, call.sp() + 0x210) = 0;
        DC_MEMBER(FVector3, y, call.ram, call.sp() + 0x214) = 0;
        DC_MEMBER(FVector3, z, call.ram, call.sp() + 0x218) = 0;
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x210);
        r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, setRotationVec, call.ram, DC_FIELD(CMapObject, vtable, call.ram, r[16].uw[0]) + 0x2c));
        if (call.callGuest(8, r[25].uw[0], 0x1dcca60))
            return;
    L1dcca60:
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0458;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dcca78)) // GetPackFile
            return;
    L1dcca78:
        r[4] = r[2];
        r[2].ud[0] = 0x1df0000;
        r[5].ud[0] = 0x1defeb0;
        r[6].ud[0] = 2;
        r[7] = {};
        r[8] = {};
        if (call.callGuest(8, 0x1262b0, 0x1dcca98)) // LoadMDSFile
            return;
    L1dcca98:
        r[16] = r[2];
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x150);
        r[6].ud[0] = 1;
        r[7].ud[0] = 0x40;
        if (call.callGuest(8, 0x128b50, 0x1dccab4)) // CFrame::SetAttr
            return;
    L1dccab4:
        r[4] = r[16];
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x125ef0, 0x1dccac4)) // SetFrameAttr
            return;
    L1dccac4:
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = 0x1e1a450;
        r[5] = r[16];
        r[6] = {};
        r[7] = {};
        if (call.callGuest(8, 0x1438f0, 0x1dccae0)) // CMap::SetObject
            return;
    L1dccae0:
        r[16] = r[2];
        DC_MEMBER(FVector3, x, call.ram, call.sp() + 0x220) = 0;
        DC_MEMBER(FVector3, y, call.ram, call.sp() + 0x224) = 0;
        DC_MEMBER(FVector3, z, call.ram, call.sp() + 0x228) = 0;
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x220);
        r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, setPositionVec, call.ram, DC_FIELD(CMapObject, vtable, call.ram, r[2].uw[0]) + 0x10));
        if (call.callGuest(8, r[25].uw[0], 0x1dccb08))
            return;
    L1dccb08:
        DC_MEMBER(FVector3, x, call.ram, call.sp() + 0x230) = 0;
        DC_MEMBER(FVector3, y, call.ram, call.sp() + 0x234) = 0;
        DC_MEMBER(FVector3, z, call.ram, call.sp() + 0x238) = 0;
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x230);
        r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, setRotationVec, call.ram, DC_FIELD(CMapObject, vtable, call.ram, r[16].uw[0]) + 0x2c));
        if (call.callGuest(8, r[25].uw[0], 0x1dccb2c))
            return;
    L1dccb2c:
        r[1].ud[0] = 0x1e50000;
        pathDataBuffer(call.ram).used = 0;
        w.titleSceneSlot = 0xffffffff;
        r[2].ud[0] = 0x1de0000;
        r[2].ud[0] = 0x1ddb370;
        r[3].ud[0] = sx(call.sp() + 0x1b0);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        r[16] = {};
        goto L1dccbf4;
        for (;;)
        {
        L1dccb5c:
            r[2].ud[0] = 0x11b0;
            r[17].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
            r[2].ud[0] = 0x1e50000;
            r[4].ud[0] = sx(0x1e4c3f0u + r[17].uw[0]);
            r[5].ud[0] = sx(world().readBuffer);
            r[6].ud[0] = sx(DC_ELEMENT(TitleInitProcBFrame, packNames2, call.ram, ((r[16].uw[0] << 2) + call.sp()) + 0x1b0));
            r[2].ud[0] = 0x1e50000;
            r[7].ud[0] = 0x1e50ac0;
            r[8] = {};
            if (call.callGuest(8, 0x1397f0, 0x1dccb94)) // CCharacter::LoadPackData
                return;
        L1dccb94:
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
        L1dccbf4:
            r[2].ud[0] = sd(r[16].ud[0]) < 3 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1dccb5c))
                return;
        }
        w.opObjCount = 0;
        w.opObjAnimeCount = 0;
        r[2].ud[0] = 0x1de0000;
        r[4].ud[0] = 0x1de0470;
        if (call.callGuest(8, 0x1db1400, 0x1dccc18)) // OPAnalyz
            return;
    L1dccc18:
        if (call.callGuest(8, 0x1db2930, 0x1dccc20)) // OPMdsLoad
            return;
    L1dccc20:
        r[2].ud[0] = 0x1de0000;
        r[2].ud[0] = 0x1ddb380;
        r[5].ud[0] = sx(call.sp() + 0x1c0);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[5].uw[0], &r[2]);
        r[2].ud[0] = 0x1de0000;
        r[2].ud[0] = 0x1ddb390;
        r[6].ud[0] = sx(call.sp() + 0x1d0);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[6].uw[0], &r[2]);
        r[2].ud[0] = 0x1de0000;
        r[2].ud[0] = 0x1ddb3a0;
        r[7].ud[0] = sx(call.sp() + 0x1e0);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[7].uw[0], &r[2]);
        r[2].ud[0] = 0x1de0000;
        r[2].ud[0] = 0x1ddb3b0;
        r[8].ud[0] = sx(call.sp() + 0x1f0);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[8].uw[0], &r[2]);
        r[2].ud[0] = 0x1e40000;
        r[4].ud[0] = 0x1e3ccf0;
        if (call.callGuest(8, 0x1612e0, 0x1dccc80)) // CWater::SetVertex
            return;
    L1dccc80:
        r[2].ud[0] = 0xffffffffc0800000ull;
        f[13] = r[2].uw[0];
        f[14] = 0;
        f[12] = f[14];
        r[2].ud[0] = 0x1e40000;
        r[4].ud[0] = 0x1e3cda0;
        if (call.callGuest(8, 0x127e80, 0x1dccca4)) // CFrame::SetPosition
            return;
    L1dccca4:
        r[2].ud[0] = 0x1e40000;
        r[4].ud[0] = 0x1e3ccf0;
        r[5].ud[0] = 0x18;
        r[6] = r[5];
        r[2].ud[0] = 0x1e50000;
        r[7].ud[0] = 0x1e50ad0;
        if (call.callGuest(8, 0x161410, 0x1dcccc4)) // CWater::SetSize
            return;
    L1dcccc4:
        f[14] = 0;
        f[15] = 0x40000000;
        r[2].ud[0] = 0x1e40000;
        r[4].ud[0] = 0x1e3ccf0;
        f[12] = gpWord(call, -0x7f80);
        f[13] = gpWord(call, -0x7f08);
        if (call.callGuest(8, 0x1607a0, 0x1dccce8)) // CWater::SetParam
            return;
    L1dccce8:
        r[2].ud[0] = 0x1e40000;
        r[4].ud[0] = 0x1e3ccf0;
        r[5].ud[0] = 0x64;
        r[6].ud[0] = 0x6e;
        r[7].ud[0] = 0x78;
        r[8].ud[0] = 0x80;
        if (call.callGuest(8, 0x1607c0, 0x1dccd08)) // CWater::SetColor
            return;
    L1dccd08:
        call.close(0x240, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dcc570, 0x1dcc590, 0x1dcc5d4, 0x1dcc5f0, 0x1dcc60c, 0x1dcc628, 0x1dcc644, 0x1dcc660,
                              0x1dcc67c, 0x1dcc698, 0x1dcc6b4, 0x1dcc6cc, 0x1dcc6e4, 0x1dcc77c, 0x1dcc754, 0x1dcc7a8,
                              0x1dcc7bc, 0x1dcc7e4, 0x1dcc80c, 0x1dcc850, 0x1dcc85c, 0x1dcc884, 0x1dcc818, 0x1dcc92c,
                              0x1dcc954, 0x1dcc974, 0x1dcc984, 0x1dcc990, 0x1dcc9a8, 0x1dcc9c8, 0x1dcc9e8, 0x1dcc9f8,
                              0x1dcca14, 0x1dcca3c, 0x1dcca60, 0x1dcca78, 0x1dcca98, 0x1dccab4, 0x1dccac4, 0x1dccae0,
                              0x1dccb08, 0x1dccb2c, 0x1dccb94, 0x1dccb5c, 0x1dccc18, 0x1dccc20, 0x1dccc80, 0x1dccca4,
                              0x1dcccc4, 0x1dccce8, 0x1dccd08);

    // void InitProcC(): the title's scene C set up: its objects (opObjCount, opObjAnimeCount), its slot
    // (titleSceneSlot), models and camera.
    DC_OVERLAY_ROUTINE(title, 0x1dcd460, "InitProcC__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1dcd48c: goto L1dcd48c;
        case 0x1dcd4c0: goto L1dcd4c0;
        case 0x1dcd4dc: goto L1dcd4dc;
        case 0x1dcd4f8: goto L1dcd4f8;
        case 0x1dcd514: goto L1dcd514;
        case 0x1dcd530: goto L1dcd530;
        case 0x1dcd54c: goto L1dcd54c;
        case 0x1dcd568: goto L1dcd568;
        case 0x1dcd580: goto L1dcd580;
        case 0x1dcd590: goto L1dcd590;
        case 0x1dcd5a4: goto L1dcd5a4;
        case 0x1dcd5bc: goto L1dcd5bc;
        case 0x1dcd604: goto L1dcd604;
        case 0x1dcd610: goto L1dcd610;
        case 0x1dcd634: goto L1dcd634;
        case 0x1dcd670: goto L1dcd670;
        case 0x1dcd6a8: goto L1dcd6a8;
        case 0x1dcd6c8: goto L1dcd6c8;
        case 0x1dcd700: goto L1dcd700;
        case 0x1dcd748: goto L1dcd748;
        case 0x1dcd778: goto L1dcd778;
        case 0x1dcd798: goto L1dcd798;
        case 0x1dcd7b8: goto L1dcd7b8;
        case 0x1dcd7c8: goto L1dcd7c8;
        case 0x1dcd7ec: goto L1dcd7ec;
        case 0x1dcd800: goto L1dcd800;
        case 0x1dcd854: goto L1dcd854;
        case 0x1dcd864: goto L1dcd864;
        case 0x1dcd874: goto L1dcd874;
        case 0x1dcd884: goto L1dcd884;
        case 0x1dcd894: goto L1dcd894;
        case 0x1dcd8a4: goto L1dcd8a4;
        case 0x1dcd8b4: goto L1dcd8b4;
        case 0x1dcd8d4: goto L1dcd8d4;
        case 0x1dcd754: goto L1dcd754;
        case 0x1dcd94c: goto L1dcd94c;
        case 0x1dcd914: goto L1dcd914;
        case 0x1dcd9cc: goto L1dcd9cc;
        case 0x1dcd9d4: goto L1dcd9d4;
        case 0x1dcda34: goto L1dcda34;
        case 0x1dcda54: goto L1dcda54;
        case 0x1dcda74: goto L1dcda74;
        case 0x1dcda98: goto L1dcda98;
        case 0x1dcdab8: goto L1dcdab8;
        default: break;
        }
        call.open(0x430, saves);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddb3c0;
        r[4].ud[0] = sx(call.sp() + 0x60);
        r[3].ud[0] = 9;
        for (;;)
        {
        L1dcd48c:
            lq(call.ram, r[5].uw[0], &r[2]);
            r[5].ud[0] = sx(r[5].uw[0] + 0x10);
            r[3].ud[0] = sx(r[3].uw[0] - 0x1);
            sq(call.ram, r[4].uw[0], &r[2]);
            r[4].ud[0] = sx(r[4].uw[0] + 0x10);
            if (sd(r[3].ud[0]) <= 0)
                break;
            if (call.checkpoint(32, 0x1dcd48c))
                return;
        }
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0210;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dcd4c0)) // GetPackFile
            return;
    L1dcd4c0:
        DC_MEMBER(TitleInitProcCFrame, textures[4].name, call.ram, call.sp() + 0x90) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0220;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dcd4dc)) // GetPackFile
            return;
    L1dcd4dc:
        DC_MEMBER(TitleInitProcCFrame, textures[5].name, call.ram, call.sp() + 0x9c) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de05e0;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dcd4f8)) // GetPackFile
            return;
    L1dcd4f8:
        DC_MEMBER(TitleInitProcCFrame, textures[6].name, call.ram, call.sp() + 0xa8) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de05f0;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dcd514)) // GetPackFile
            return;
    L1dcd514:
        DC_MEMBER(TitleInitProcCFrame, textures[7].name, call.ram, call.sp() + 0xb4) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0600;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dcd530)) // GetPackFile
            return;
    L1dcd530:
        DC_MEMBER(TitleInitProcCFrame, textures[8].name, call.ram, call.sp() + 0xc0) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0230;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dcd54c)) // GetPackFile
            return;
    L1dcd54c:
        DC_MEMBER(TitleInitProcCFrame, textures[9].name, call.ram, call.sp() + 0xcc) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0610;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dcd568)) // GetPackFile
            return;
    L1dcd568:
        DC_MEMBER(TitleInitProcCFrame, textures[10].name, call.ram, call.sp() + 0xd8) = r[2].uw[0];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5] = {};
        if (call.callGuest(8, 0x133700, 0x1dcd580)) // CTextureManager::DeleteTextureBlock
            return;
    L1dcd580:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        if (call.callGuest(8, 0x1337f0, 0x1dcd590)) // CTextureManager::CleanUpBuffer
            return;
    L1dcd590:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = 0x3fe0;
        if (call.callGuest(8, 0x130fc0, 0x1dcd5a4)) // CTextureManager::Initialize
            return;
    L1dcd5a4:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = sx(0xffffffff);
        r[6].ud[0] = sx(call.sp() + 0x60);
        if (call.callGuest(8, 0x133f20, 0x1dcd5bc)) // CTextureManager::LoadTextureBlock
            return;
    L1dcd5bc:
        r[1].ud[0] = 0x1e40000;
        titleCharaTex(call.ram).texSlot[0] = static_cast<uint8_t>(1);
        r[1].ud[0] = 0x1e40000;
        titleCharaTex(call.ram).texSlot[8] = static_cast<uint8_t>(9);
        r[1].ud[0] = 0x1e40000;
        charaDataBuffer(call.ram).used = 0;
        r[2].ud[0] = 0x1df0000;
        r[4].ud[0] = 0x1defee0;
        r[5].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[6].ud[0] = 0x1de0408;
        r[2].ud[0] = 0x1e40000;
        r[7].ud[0] = 0x1e3d020;
        r[8] = {};
        if (call.callGuest(8, 0x1397f0, 0x1dcd604)) // CCharacter::LoadPackData
            return;
    L1dcd604:
        r[4].ud[0] = sx(call.sp() + 0xf0);
        if (call.callGuest(8, 0x127d40, 0x1dcd610)) // CFrameAttr::CFrameAttr
            return;
    L1dcd610:
        r[16].ud[0] = sx(call.sp() + 0xf8);
        DC_MEMBER(FrameAttributes, scissor, call.ram, r[16].uw[0]) = static_cast<uint8_t>(0);
        r[1].ud[0] = 0x1df0000;
        r[4].ud[0] = sx(opChara(call.ram, 0).rootFrame);
        r[5].ud[0] = sx(call.sp() + 0xf0);
        r[6].ud[0] = 1;
        r[7].ud[0] = 4;
        if (call.callGuest(8, 0x128b50, 0x1dcd634)) // CFrame::SetAttr
            return;
    L1dcd634:
        r[1].ud[0] = 0x1df0000;
        opChara(call.ram, 0).motionFrame = 0x41200000;
        f[0] = gpWord(call, -0x7f00);
        r[1].ud[0] = 0x1df0000;
        opChara(call.ram, 0).motionSpeed = f[0];
        r[1].ud[0] = 0x1df0000;
        opChara(call.ram, 0).stepMotion = 0;
        r[1].ud[0] = 0x1df0000;
        opChara(call.ram, 0).lastMotion = 0;
        r[2].ud[0] = 0x1df0000;
        r[4].ud[0] = 0x1defee0;
        r[5] = {};
        if (call.callGuest(8, 0x138220, 0x1dcd670)) // CCharacter::FootSoundEnable
            return;
    L1dcd670:
        r[2].ud[0] = 0x1e40000;
        r[1].ud[0] = 0x1df0000;
        opChara(call.ram, 0).clothWind = 0x1e3ccc0;
        r[2].ud[0] = 0x1e00000;
        r[4].ud[0] = 0x1df8c60;
        r[5].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[6].ud[0] = 0x1de0618;
        r[2].ud[0] = 0x1e40000;
        r[7].ud[0] = 0x1e3d020;
        r[8] = {};
        if (call.callGuest(8, 0x1397f0, 0x1dcd6a8)) // CCharacter::LoadPackData
            return;
    L1dcd6a8:
        DC_MEMBER(FrameAttributes, scissor, call.ram, r[16].uw[0]) = static_cast<uint8_t>(0);
        r[1].ud[0] = 0x1e00000;
        r[4].ud[0] = sx(opChara(call.ram, 8).rootFrame);
        r[5].ud[0] = sx(call.sp() + 0xf0);
        r[6].ud[0] = 1;
        r[7].ud[0] = 4;
        if (call.callGuest(8, 0x128b50, 0x1dcd6c8)) // CFrame::SetAttr
            return;
    L1dcd6c8:
        r[1].ud[0] = 0x1e00000;
        opChara(call.ram, 8).motionFrame = 0x3f800000;
        f[0] = gpWord(call, -0x7f00);
        r[1].ud[0] = 0x1e00000;
        opChara(call.ram, 8).motionSpeed = f[0];
        r[1].ud[0] = 0x1e00000;
        opChara(call.ram, 8).stepMotion = 0;
        r[1].ud[0] = 0x1e00000;
        opChara(call.ram, 8).lastMotion = 0;
        r[2].ud[0] = 0x1de0000;
        r[6].ud[0] = 0x1ddb450;
        r[5].ud[0] = sx(call.sp() + 0x150);
        r[4].ud[0] = 0x10;
        for (;;)
        {
        L1dcd700:
            lq(call.ram, r[6].uw[0], &r[3]);
            lq(call.ram, (r[6].uw[0] + 0x10), &r[2]);
            r[6].ud[0] = sx(r[6].uw[0] + 0x20);
            r[4].ud[0] = sx(r[4].uw[0] - 0x1);
            sq(call.ram, r[5].uw[0], &r[3]);
            sq(call.ram, (r[5].uw[0] + 0x10), &r[2]);
            r[5].ud[0] = sx(r[5].uw[0] + 0x20);
            if (sd(r[4].ud[0]) <= 0)
                break;
            if (call.checkpoint(32, 0x1dcd700))
                return;
        }
        r[2].ud[0] = dword(call, r[6].uw[0]);
        dword(call, r[5].uw[0]) = r[2].ud[0];
        w.opObjCount = 0;
        w.opObjAnimeCount = 0;
        r[1].ud[0] = 0x1df0000;
        mapDataBuffer(call.ram).used = 0;
        r[4].ud[0] = sx(call.sp() + 0x360);
        if (call.callGuest(8, 0x127d40, 0x1dcd748)) // CFrameAttr::CFrameAttr
            return;
    L1dcd748:
        r[17] = {};
        goto L1dcd8d8;
        for (;;)
        {
        L1dcd754:
            r[20].ud[0] = sx(((r[17].uw[0] << 2) + r[17].uw[0]) << 2);
            r[2].ud[0] = sx(r[20].uw[0] + call.sp());
            r[4].ud[0] = sx(world().readBuffer);
            r[5].ud[0] = sx(DC_MEMBER(TitleInitProcCFrame, objects[0].name, call.ram, r[2].uw[0] + 0x150));
            r[6] = {};
            if (call.callGuest(8, 0x13f720, 0x1dcd778)) // GetPackFile
                return;
        L1dcd778:
            r[4] = r[2];
            r[2].ud[0] = 0x1df0000;
            r[5].ud[0] = 0x1defeb0;
            r[6].ud[0] = 2;
            r[7] = {};
            r[8] = {};
            if (call.callGuest(8, 0x1262b0, 0x1dcd798)) // LoadMDSFile
                return;
        L1dcd798:
            r[16] = r[2];
            r[6].ud[0] = 1;
            DC_MEMBER(FrameAttributes, renderByte, call.ram, call.sp() + 0x36c) = static_cast<uint8_t>(r[6].uw[0]);
            r[4] = r[16];
            r[5].ud[0] = sx(call.sp() + 0x360);
            r[7].ud[0] = 0x40;
            if (call.callGuest(8, 0x128b50, 0x1dcd7b8)) // CFrame::SetAttr
                return;
        L1dcd7b8:
            r[4] = r[16];
            r[5].ud[0] = 1;
            if (call.callGuest(8, 0x125ef0, 0x1dcd7c8)) // SetFrameAttr
                return;
        L1dcd7c8:
            r[19].ud[0] = sx(((r[17].uw[0] << 4) - r[17].uw[0]) << 4);
            r[2].ud[0] = 0x1e20000;
            r[2].ud[0] = 0x1e1f6b0;
            r[18].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
            r[4] = r[18];
            if (call.callGuest(8, 0x157910, 0x1dcd7ec)) // CMapObject::Initialize
                return;
        L1dcd7ec:
            r[4] = r[18];
            r[5] = r[16];
            r[6] = {};
            if (call.callGuest(8, 0x1570c0, 0x1dcd800)) // CObjectFrame::SetFrame
                return;
        L1dcd800:
            r[2].ud[0] = 0x1e20000;
            r[2].ud[0] = sx(0x1e1f798u + r[19].uw[0]);
            DC_MEMBER(CMapObject, index, call.ram, r[2].uw[0]) = 0;
            r[2].ud[0] = 0x1e20000;
            r[2].ud[0] = sx(0x1e1f794u + r[19].uw[0]);
            DC_MEMBER(CMapObject, category, call.ram, r[2].uw[0]) = 0;
            r[2].ud[0] = sx(r[20].uw[0] + call.sp());
            f[2] = DC_MEMBER(TitleInitProcCFrame, objects[0].z, call.ram, r[2].uw[0] + 0x15c);
            f[1] = DC_MEMBER(TitleInitProcCFrame, objects[0].y, call.ram, r[2].uw[0] + 0x158);
            f[0] = DC_MEMBER(TitleInitProcCFrame, objects[0].x, call.ram, r[2].uw[0] + 0x154);
            DC_MEMBER(FVector3, x, call.ram, call.sp() + 0x410) = f[0];
            DC_MEMBER(FVector3, y, call.ram, call.sp() + 0x414) = f[1];
            DC_MEMBER(FVector3, z, call.ram, call.sp() + 0x418) = f[2];
            r[4] = r[18];
            r[5].ud[0] = sx(call.sp() + 0x410);
            r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, setPositionVec, call.ram, DC_MEMBER(CMapObject, vtable, call.ram, r[18].uw[0] + 0xa0) + 0x10));
            if (call.callGuest(8, r[25].uw[0], 0x1dcd854))
                return;
        L1dcd854:
            r[2].ud[0] = sx(r[20].uw[0] + call.sp());
            f[12] = DC_MEMBER(TitleInitProcCFrame, objects[0].rotY, call.ram, r[2].uw[0] + 0x160);
            if (call.callGuest(8, 0x111240, 0x1dcd864)) // fptodp
                return;
        L1dcd864:
            r[4].ud[0] = dword(call, call.gpRelative(-0x7fe8));
            r[5] = r[2];
            if (call.callGuest(8, 0x10fe78, 0x1dcd874)) // dpmul
                return;
        L1dcd874:
            r[16] = r[2];
            r[4].ud[0] = 0xb4;
            if (call.callGuest(8, 0x1103f0, 0x1dcd884)) // litodp
                return;
        L1dcd884:
            r[4] = r[16];
            r[5] = r[2];
            if (call.callGuest(8, 0x110120, 0x1dcd894)) // dpdiv
                return;
        L1dcd894:
            r[16] = r[2];
            r[4] = r[2];
            if (call.callGuest(8, 0x110648, 0x1dcd8a4)) // dptofp
                return;
        L1dcd8a4:
            DC_MEMBER(FVector3, x, call.ram, call.sp() + 0x420) = 0;
            r[4] = r[16];
            if (call.callGuest(8, 0x110648, 0x1dcd8b4)) // dptofp
                return;
        L1dcd8b4:
            DC_MEMBER(FVector3, y, call.ram, call.sp() + 0x424) = f[0];
            DC_MEMBER(FVector3, z, call.ram, call.sp() + 0x428) = 0;
            r[4] = r[18];
            r[5].ud[0] = sx(call.sp() + 0x420);
            r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, setRotationVec, call.ram, DC_MEMBER(CMapObject, vtable, call.ram, r[18].uw[0] + 0xa0) + 0x2c));
            if (call.callGuest(8, r[25].uw[0], 0x1dcd8d4))
                return;
        L1dcd8d4:
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        L1dcd8d8:
            r[2].ud[0] = sd(r[17].ud[0]) < 26 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1dcd754))
                return;
        }
        r[1].ud[0] = 0x1e50000;
        pathDataBuffer(call.ram).used = 0;
        w.titleSceneSlot = 0xffffffff;
        r[2].ud[0] = 0x1de0000;
        r[2].ud[0] = 0x1ddb660;
        r[3].ud[0] = sx(call.sp() + 0x3c0);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        r[16] = {};
        goto L1dcd9ac;
        for (;;)
        {
        L1dcd914:
            r[2].ud[0] = 0x11b0;
            r[17].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
            r[2].ud[0] = 0x1e50000;
            r[4].ud[0] = sx(0x1e4c3f0u + r[17].uw[0]);
            r[5].ud[0] = sx(world().readBuffer);
            r[6].ud[0] = sx(DC_ELEMENT(TitleInitProcCFrame, packNames, call.ram, ((r[16].uw[0] << 2) + call.sp()) + 0x3c0));
            r[2].ud[0] = 0x1e50000;
            r[7].ud[0] = 0x1e50ac0;
            r[8] = {};
            if (call.callGuest(8, 0x1397f0, 0x1dcd94c)) // CCharacter::LoadPackData
                return;
        L1dcd94c:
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
        L1dcd9ac:
            if (sd(r[16].ud[0]) > 0)
                break;
            if (call.checkpoint(32, 0x1dcd914))
                return;
        }
        w.opObjCount = 0;
        w.opObjAnimeCount = 0;
        r[2].ud[0] = 0x1de0000;
        r[4].ud[0] = 0x1de0620;
        if (call.callGuest(8, 0x1db1400, 0x1dcd9cc)) // OPAnalyz
            return;
    L1dcd9cc:
        if (call.callGuest(8, 0x1db2930, 0x1dcd9d4)) // OPMdsLoad
            return;
    L1dcd9d4:
        r[2].ud[0] = 0x1de0000;
        r[2].ud[0] = 0x1ddb670;
        r[5].ud[0] = sx(call.sp() + 0x3d0);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[5].uw[0], &r[2]);
        r[2].ud[0] = 0x1de0000;
        r[2].ud[0] = 0x1ddb680;
        r[6].ud[0] = sx(call.sp() + 0x3e0);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[6].uw[0], &r[2]);
        r[2].ud[0] = 0x1de0000;
        r[2].ud[0] = 0x1ddb690;
        r[7].ud[0] = sx(call.sp() + 0x3f0);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[7].uw[0], &r[2]);
        r[2].ud[0] = 0x1de0000;
        r[2].ud[0] = 0x1ddb6a0;
        r[8].ud[0] = sx(call.sp() + 0x400);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[8].uw[0], &r[2]);
        r[2].ud[0] = 0x1e40000;
        r[4].ud[0] = 0x1e3ccf0;
        if (call.callGuest(8, 0x1612e0, 0x1dcda34)) // CWater::SetVertex
            return;
    L1dcda34:
        f[12] = 0;
        f[13] = f[12];
        f[14] = f[12];
        r[2].ud[0] = 0x1e40000;
        r[4].ud[0] = 0x1e3cda0;
        if (call.callGuest(8, 0x127e80, 0x1dcda54)) // CFrame::SetPosition
            return;
    L1dcda54:
        r[2].ud[0] = 0x1e40000;
        r[4].ud[0] = 0x1e3ccf0;
        r[5].ud[0] = 0x20;
        r[6] = r[5];
        r[2].ud[0] = 0x1e50000;
        r[7].ud[0] = 0x1e50ad0;
        if (call.callGuest(8, 0x161410, 0x1dcda74)) // CWater::SetSize
            return;
    L1dcda74:
        f[14] = 0;
        f[15] = 0x40000000;
        r[2].ud[0] = 0x1e40000;
        r[4].ud[0] = 0x1e3ccf0;
        f[12] = gpWord(call, -0x7f80);
        f[13] = gpWord(call, -0x7f08);
        if (call.callGuest(8, 0x1607a0, 0x1dcda98)) // CWater::SetParam
            return;
    L1dcda98:
        r[2].ud[0] = 0x1e40000;
        r[4].ud[0] = 0x1e3ccf0;
        r[5].ud[0] = 0x80;
        r[6] = r[5];
        r[7] = r[5];
        r[8] = r[5];
        if (call.callGuest(8, 0x1607c0, 0x1dcdab8)) // CWater::SetColor
            return;
    L1dcdab8:
        call.close(0x430, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dcd460, 0x1dcd48c, 0x1dcd4c0, 0x1dcd4dc, 0x1dcd4f8, 0x1dcd514, 0x1dcd530, 0x1dcd54c,
                              0x1dcd568, 0x1dcd580, 0x1dcd590, 0x1dcd5a4, 0x1dcd5bc, 0x1dcd604, 0x1dcd610, 0x1dcd634,
                              0x1dcd670, 0x1dcd6a8, 0x1dcd6c8, 0x1dcd700, 0x1dcd748, 0x1dcd778, 0x1dcd798, 0x1dcd7b8,
                              0x1dcd7c8, 0x1dcd7ec, 0x1dcd800, 0x1dcd854, 0x1dcd864, 0x1dcd874, 0x1dcd884, 0x1dcd894,
                              0x1dcd8a4, 0x1dcd8b4, 0x1dcd8d4, 0x1dcd754, 0x1dcd94c, 0x1dcd914, 0x1dcd9cc, 0x1dcd9d4,
                              0x1dcda34, 0x1dcda54, 0x1dcda74, 0x1dcda98, 0x1dcdab8);

    // void InitProcD(): the title's scene D set up: its objects (opObjCount, opObjAnimeCount), its slot
    // (titleSceneSlot), models and camera.
    DC_OVERLAY_ROUTINE(title, 0x1dcde60, "InitProcD__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1dcde80: goto L1dcde80;
        case 0x1dcdebc: goto L1dcdebc;
        case 0x1dcded8: goto L1dcded8;
        case 0x1dcdef4: goto L1dcdef4;
        case 0x1dcdf10: goto L1dcdf10;
        case 0x1dcdf2c: goto L1dcdf2c;
        case 0x1dcdf48: goto L1dcdf48;
        case 0x1dcdf60: goto L1dcdf60;
        case 0x1dcdf78: goto L1dcdf78;
        case 0x1dcdffc: goto L1dcdffc;
        case 0x1dcdfd4: goto L1dcdfd4;
        case 0x1dce028: goto L1dce028;
        case 0x1dce050: goto L1dce050;
        case 0x1dce094: goto L1dce094;
        case 0x1dce0a0: goto L1dce0a0;
        case 0x1dce0c8: goto L1dce0c8;
        case 0x1dce05c: goto L1dce05c;
        case 0x1dce164: goto L1dce164;
        case 0x1dce178: goto L1dce178;
        case 0x1dce1a8: goto L1dce1a8;
        case 0x1dce1b8: goto L1dce1b8;
        case 0x1dce1c8: goto L1dce1c8;
        case 0x1dce1d4: goto L1dce1d4;
        case 0x1dce1ec: goto L1dce1ec;
        case 0x1dce20c: goto L1dce20c;
        case 0x1dce22c: goto L1dce22c;
        case 0x1dce23c: goto L1dce23c;
        case 0x1dce258: goto L1dce258;
        case 0x1dce280: goto L1dce280;
        case 0x1dce2a4: goto L1dce2a4;
        case 0x1dce2bc: goto L1dce2bc;
        case 0x1dce2dc: goto L1dce2dc;
        case 0x1dce2f8: goto L1dce2f8;
        case 0x1dce308: goto L1dce308;
        case 0x1dce324: goto L1dce324;
        case 0x1dce34c: goto L1dce34c;
        case 0x1dce370: goto L1dce370;
        case 0x1dce3d0: goto L1dce3d0;
        case 0x1dce398: goto L1dce398;
        case 0x1dce454: goto L1dce454;
        case 0x1dce45c: goto L1dce45c;
        default: break;
        }
        call.open(0x1c0, saves);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddb6b0;
        r[4].ud[0] = sx(call.sp() + 0x30);
        r[3].ud[0] = 7;
        for (;;)
        {
        L1dcde80:
            lq(call.ram, r[5].uw[0], &r[2]);
            r[5].ud[0] = sx(r[5].uw[0] + 0x10);
            r[3].ud[0] = sx(r[3].uw[0] - 0x1);
            sq(call.ram, r[4].uw[0], &r[2]);
            r[4].ud[0] = sx(r[4].uw[0] + 0x10);
            if (sd(r[3].ud[0]) <= 0)
                break;
            if (call.checkpoint(32, 0x1dcde80))
                return;
        }
        dword(call, r[4].uw[0]) = dword(call, r[5].uw[0]);
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0210;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dcdebc)) // GetPackFile
            return;
    L1dcdebc:
        DC_MEMBER(TitleInitProcDFrame, textures[3].name, call.ram, call.sp() + 0x54) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0678;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dcded8)) // GetPackFile
            return;
    L1dcded8:
        DC_MEMBER(TitleInitProcDFrame, textures[4].name, call.ram, call.sp() + 0x60) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0230;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dcdef4)) // GetPackFile
            return;
    L1dcdef4:
        DC_MEMBER(TitleInitProcDFrame, textures[5].name, call.ram, call.sp() + 0x6c) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0688;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dcdf10)) // GetPackFile
            return;
    L1dcdf10:
        DC_MEMBER(TitleInitProcDFrame, textures[6].name, call.ram, call.sp() + 0x78) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0698;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dcdf2c)) // GetPackFile
            return;
    L1dcdf2c:
        DC_MEMBER(TitleInitProcDFrame, textures[7].name, call.ram, call.sp() + 0x84) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de06a8;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dcdf48)) // GetPackFile
            return;
    L1dcdf48:
        DC_MEMBER(TitleInitProcDFrame, textures[8].name, call.ram, call.sp() + 0x90) = r[2].uw[0];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = 0x3fe0;
        if (call.callGuest(8, 0x130fc0, 0x1dcdf60)) // CTextureManager::Initialize
            return;
    L1dcdf60:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = sx(0xffffffff);
        r[6].ud[0] = sx(call.sp() + 0x30);
        if (call.callGuest(8, 0x133f20, 0x1dcdf78)) // CTextureManager::LoadTextureBlock
            return;
    L1dcdf78:
        r[1].ud[0] = 0x1e40000;
        titleCharaTex(call.ram).texSlot[0] = static_cast<uint8_t>(1);
        r[2].ud[0] = 2;
        r[1].ud[0] = 0x1e40000;
        titleCharaTex(call.ram).texSlot[1] = static_cast<uint8_t>(r[2].uw[0]);
        r[1].ud[0] = 0x1e40000;
        titleCharaTex(call.ram).texSlot[2] = static_cast<uint8_t>(r[2].uw[0]);
        r[1].ud[0] = 0x1e40000;
        titleCharaTex(call.ram).texSlot[8] = static_cast<uint8_t>(9);
        r[2].ud[0] = 0x1de0000;
        r[4].ud[0] = 0x1ddb728;
        r[3].ud[0] = sx(call.sp() + 0x1b0);
        r[2].ud[0] = dword(call, r[4].uw[0]);
        f[0] = sceneDPackNames(call.ram).name2;
        dword(call, r[3].uw[0]) = r[2].ud[0];
        DC_MEMBER(TitleInitProcDFrame, packNames[2], call.ram, r[3].uw[0] + 0x8) = f[0];
        r[1].ud[0] = 0x1e40000;
        charaDataBuffer(call.ram).used = 0;
        r[16] = {};
        goto L1dce000;
        for (;;)
        {
        L1dcdfd4:
            r[3].ud[0] = sx(((((r[16].uw[0] << 2) + r[16].uw[0]) << 1) + r[16].uw[0]) << 3);
            r[2].ud[0] = 0x1e50000;
            r[2].ud[0] = 0x1e50af0;
            r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            if (call.callGuest(8, 0x1670d0, 0x1dcdffc)) // CTexAnimeData::Initialize
                return;
        L1dcdffc:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1dce000:
            r[2].ud[0] = sd(r[16].ud[0]) < 30 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1dcdfd4))
                return;
        }
        r[2].ud[0] = 0x1df0000;
        r[4].ud[0] = 0x1defee0;
        r[2].ud[0] = 0x1e50000;
        r[5].ud[0] = 0x1e50af0;
        r[6].ud[0] = 0x1e;
        if (call.callGuest(8, 0x137ff0, 0x1dce028)) // CCharacter::InitializeTexAnime
            return;
    L1dce028:
        r[2].ud[0] = 0x1df0000;
        r[4].ud[0] = 0x1defee0;
        r[5].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[6].ud[0] = 0x1de0408;
        r[2].ud[0] = 0x1e40000;
        r[7].ud[0] = 0x1e3d020;
        r[8] = {};
        if (call.callGuest(8, 0x1397f0, 0x1dce050)) // CCharacter::LoadPackData
            return;
    L1dce050:
        r[16] = {};
        goto L1dce114;
        for (;;)
        {
        L1dce05c:
            r[2].ud[0] = 0x11b0;
            r[17].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
            r[2].ud[0] = 0x1df0000;
            r[4].ud[0] = sx(0x1defee0u + r[17].uw[0]);
            r[5].ud[0] = sx(world().readBuffer);
            r[6].ud[0] = sx(DC_ELEMENT(TitleInitProcDFrame, packNames, call.ram, ((r[16].uw[0] << 2) + call.sp()) + 0x1b0));
            r[2].ud[0] = 0x1e40000;
            r[7].ud[0] = 0x1e3d020;
            r[8] = {};
            if (call.callGuest(8, 0x1397f0, 0x1dce094)) // CCharacter::LoadPackData
                return;
        L1dce094:
            r[4].ud[0] = sx(call.sp() + 0xb0);
            if (call.callGuest(8, 0x127d40, 0x1dce0a0)) // CFrameAttr::CFrameAttr
                return;
        L1dce0a0:
            DC_MEMBER(FrameAttributes, scissor, call.ram, call.sp() + 0xb8) = static_cast<uint8_t>(0);
            r[2].ud[0] = 0x1df0000;
            r[2].ud[0] = sx(0x1deff9cu + r[17].uw[0]);
            r[4].ud[0] = sx(DC_MEMBER(CCharacter, rootFrame, call.ram, r[2].uw[0]));
            r[5].ud[0] = sx(call.sp() + 0xb0);
            r[6].ud[0] = 1;
            r[7].ud[0] = 4;
            if (call.callGuest(8, 0x128b50, 0x1dce0c8)) // CFrame::SetAttr
                return;
        L1dce0c8:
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
        L1dce114:
            r[2].ud[0] = sd(r[16].ud[0]) < 3 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1dce05c))
                return;
        }
        r[2].ud[0] = 0x41200000;
        r[1].ud[0] = 0x1df0000;
        opChara(call.ram, 0).motionFrame = r[2].uw[0];
        r[1].ud[0] = 0x1df0000;
        opChara(call.ram, 1).motionFrame = r[2].uw[0];
        r[1].ud[0] = 0x1df0000;
        opChara(call.ram, 2).motionFrame = r[2].uw[0];
        r[2].ud[0] = 0x1e00000;
        r[4].ud[0] = 0x1df8c60;
        r[5].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[6].ud[0] = 0x1de06b8;
        r[2].ud[0] = 0x1e40000;
        r[7].ud[0] = 0x1e3d020;
        r[8] = {};
        if (call.callGuest(8, 0x1397f0, 0x1dce164)) // CCharacter::LoadPackData
            return;
    L1dce164:
        r[2].ud[0] = 0x1df0000;
        r[4].ud[0] = 0x1defee0;
        r[5].ud[0] = 2;
        if (call.callGuest(8, 0x138080, 0x1dce178)) // CCharacter::TexAnimeOn
            return;
    L1dce178:
        r[2].ud[0] = 0x1e40000;
        r[1].ud[0] = 0x1df0000;
        opChara(call.ram, 0).clothWind = 0x1e3ccc0;
        w.opObjCount = 0;
        w.opObjAnimeCount = 0;
        r[1].ud[0] = 0x1df0000;
        mapDataBuffer(call.ram).used = 0;
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = 0x1e1ba30;
        if (call.callGuest(8, 0x143aa0, 0x1dce1a8)) // CMap::Initialize
            return;
    L1dce1a8:
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = 0x1e1a450;
        if (call.callGuest(8, 0x143aa0, 0x1dce1b8)) // CMap::Initialize
            return;
    L1dce1b8:
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = 0x1e1af40;
        if (call.callGuest(8, 0x143aa0, 0x1dce1c8)) // CMap::Initialize
            return;
    L1dce1c8:
        r[4].ud[0] = sx(call.sp() + 0x110);
        if (call.callGuest(8, 0x127d40, 0x1dce1d4)) // CFrameAttr::CFrameAttr
            return;
    L1dce1d4:
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de06c8;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dce1ec)) // GetPackFile
            return;
    L1dce1ec:
        r[4] = r[2];
        r[2].ud[0] = 0x1df0000;
        r[5].ud[0] = 0x1defeb0;
        r[6].ud[0] = 2;
        r[7] = {};
        r[8] = {};
        if (call.callGuest(8, 0x1262b0, 0x1dce20c)) // LoadMDSFile
            return;
    L1dce20c:
        r[16] = r[2];
        r[6].ud[0] = 1;
        DC_MEMBER(FrameAttributes, renderByte, call.ram, call.sp() + 0x11c) = static_cast<uint8_t>(r[6].uw[0]);
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x110);
        r[7].ud[0] = 0x40;
        if (call.callGuest(8, 0x128b50, 0x1dce22c)) // CFrame::SetAttr
            return;
    L1dce22c:
        r[4] = r[16];
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x125ef0, 0x1dce23c)) // SetFrameAttr
            return;
    L1dce23c:
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = 0x1e1ba30;
        r[5] = r[16];
        r[6] = {};
        r[7] = {};
        if (call.callGuest(8, 0x1438f0, 0x1dce258)) // CMap::SetObject
            return;
    L1dce258:
        r[16] = r[2];
        DC_MEMBER(FVector3, x, call.ram, call.sp() + 0x170) = 0;
        DC_MEMBER(FVector3, y, call.ram, call.sp() + 0x174) = 0;
        DC_MEMBER(FVector3, z, call.ram, call.sp() + 0x178) = 0;
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x170);
        r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, setPositionVec, call.ram, DC_FIELD(CMapObject, vtable, call.ram, r[2].uw[0]) + 0x10));
        if (call.callGuest(8, r[25].uw[0], 0x1dce280))
            return;
    L1dce280:
        DC_MEMBER(FVector3, x, call.ram, call.sp() + 0x180) = 0;
        DC_MEMBER(FVector3, y, call.ram, call.sp() + 0x184) = 0;
        DC_MEMBER(FVector3, z, call.ram, call.sp() + 0x188) = 0;
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x180);
        r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, setRotationVec, call.ram, DC_FIELD(CMapObject, vtable, call.ram, r[16].uw[0]) + 0x2c));
        if (call.callGuest(8, r[25].uw[0], 0x1dce2a4))
            return;
    L1dce2a4:
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de06d8;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dce2bc)) // GetPackFile
            return;
    L1dce2bc:
        r[4] = r[2];
        r[2].ud[0] = 0x1df0000;
        r[5].ud[0] = 0x1defeb0;
        r[6].ud[0] = 2;
        r[7] = {};
        r[8] = {};
        if (call.callGuest(8, 0x1262b0, 0x1dce2dc)) // LoadMDSFile
            return;
    L1dce2dc:
        r[16] = r[2];
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x110);
        r[6].ud[0] = 1;
        r[7].ud[0] = 0x40;
        if (call.callGuest(8, 0x128b50, 0x1dce2f8)) // CFrame::SetAttr
            return;
    L1dce2f8:
        r[4] = r[16];
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x125ef0, 0x1dce308)) // SetFrameAttr
            return;
    L1dce308:
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = 0x1e1a450;
        r[5] = r[16];
        r[6] = {};
        r[7] = {};
        if (call.callGuest(8, 0x1438f0, 0x1dce324)) // CMap::SetObject
            return;
    L1dce324:
        r[16] = r[2];
        DC_MEMBER(FVector3, x, call.ram, call.sp() + 0x190) = 0;
        DC_MEMBER(FVector3, y, call.ram, call.sp() + 0x194) = 0;
        DC_MEMBER(FVector3, z, call.ram, call.sp() + 0x198) = 0;
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x190);
        r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, setPositionVec, call.ram, DC_FIELD(CMapObject, vtable, call.ram, r[2].uw[0]) + 0x10));
        if (call.callGuest(8, r[25].uw[0], 0x1dce34c))
            return;
    L1dce34c:
        DC_MEMBER(FVector3, x, call.ram, call.sp() + 0x1a0) = 0;
        DC_MEMBER(FVector3, y, call.ram, call.sp() + 0x1a4) = 0;
        DC_MEMBER(FVector3, z, call.ram, call.sp() + 0x1a8) = 0;
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x1a0);
        r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, setRotationVec, call.ram, DC_FIELD(CMapObject, vtable, call.ram, r[16].uw[0]) + 0x2c));
        if (call.callGuest(8, r[25].uw[0], 0x1dce370))
            return;
    L1dce370:
        r[1].ud[0] = 0x1e50000;
        pathDataBuffer(call.ram).used = 0;
        w.titleSceneSlot = 0xffffffff;
        r[2].ud[0] = sx(call.sp() + 0x1bc);
        f[0] = gpWord(call, -0x7560);
        DC_MEMBER(TitleInitProcDFrame, packNames2, call.ram, r[2].uw[0]) = f[0];
        r[16] = {};
        goto L1dce434;
        for (;;)
        {
        L1dce398:
            r[2].ud[0] = 0x11b0;
            r[17].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
            r[2].ud[0] = 0x1e50000;
            r[4].ud[0] = sx(0x1e4c3f0u + r[17].uw[0]);
            r[5].ud[0] = sx(world().readBuffer);
            r[6].ud[0] = sx(DC_MEMBER(TitleInitProcDFrame, packNames2, call.ram, ((r[16].uw[0] << 2) + call.sp()) + 0x1bc));
            r[2].ud[0] = 0x1e50000;
            r[7].ud[0] = 0x1e50ac0;
            r[8] = {};
            if (call.callGuest(8, 0x1397f0, 0x1dce3d0)) // CCharacter::LoadPackData
                return;
        L1dce3d0:
            r[2].ud[0] = 0x1e50000;
            r[2].ud[0] = sx(0x1e4c6e0u + r[17].uw[0]);
            DC_MEMBER(CCharacter, motionFrame, call.ram, r[2].uw[0]) = 0x41200000;
            r[2].ud[0] = 0x1e50000;
            r[2].ud[0] = sx(0x1e4c6e8u + r[17].uw[0]);
            DC_MEMBER(CCharacter, motionSpeed, call.ram, r[2].uw[0]) = 0x3f800000;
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
        L1dce434:
            if (sd(r[16].ud[0]) > 0)
                break;
            if (call.checkpoint(32, 0x1dce398))
                return;
        }
        w.opObjCount = 0;
        w.opObjAnimeCount = 0;
        r[2].ud[0] = 0x1de0000;
        r[4].ud[0] = 0x1de06f0;
        if (call.callGuest(8, 0x1db1400, 0x1dce454)) // OPAnalyz
            return;
    L1dce454:
        if (call.callGuest(8, 0x1db2930, 0x1dce45c)) // OPMdsLoad
            return;
    L1dce45c:
        call.close(0x1c0, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dcde60, 0x1dcde80, 0x1dcdebc, 0x1dcded8, 0x1dcdef4, 0x1dcdf10, 0x1dcdf2c, 0x1dcdf48,
                              0x1dcdf60, 0x1dcdf78, 0x1dcdffc, 0x1dcdfd4, 0x1dce028, 0x1dce050, 0x1dce094, 0x1dce0a0,
                              0x1dce0c8, 0x1dce05c, 0x1dce164, 0x1dce178, 0x1dce1a8, 0x1dce1b8, 0x1dce1c8, 0x1dce1d4,
                              0x1dce1ec, 0x1dce20c, 0x1dce22c, 0x1dce23c, 0x1dce258, 0x1dce280, 0x1dce2a4, 0x1dce2bc,
                              0x1dce2dc, 0x1dce2f8, 0x1dce308, 0x1dce324, 0x1dce34c, 0x1dce370, 0x1dce3d0, 0x1dce398,
                              0x1dce454, 0x1dce45c);

    // void InitProcE(): the title's scene E set up: its objects (opObjCount, opObjAnimeCount), its slot
    // (titleSceneSlot), models and camera.
    DC_OVERLAY_ROUTINE(title, 0x1dce6a0, "InitProcE__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1dce6c0: goto L1dce6c0;
        case 0x1dce6fc: goto L1dce6fc;
        case 0x1dce718: goto L1dce718;
        case 0x1dce734: goto L1dce734;
        case 0x1dce750: goto L1dce750;
        case 0x1dce76c: goto L1dce76c;
        case 0x1dce788: goto L1dce788;
        case 0x1dce7a0: goto L1dce7a0;
        case 0x1dce7b8: goto L1dce7b8;
        case 0x1dce818: goto L1dce818;
        case 0x1dce7f0: goto L1dce7f0;
        case 0x1dce844: goto L1dce844;
        case 0x1dce860: goto L1dce860;
        case 0x1dce888: goto L1dce888;
        case 0x1dce8cc: goto L1dce8cc;
        case 0x1dce8d8: goto L1dce8d8;
        case 0x1dce900: goto L1dce900;
        case 0x1dce894: goto L1dce894;
        case 0x1dce96c: goto L1dce96c;
        case 0x1dce980: goto L1dce980;
        case 0x1dce9b0: goto L1dce9b0;
        case 0x1dce9c0: goto L1dce9c0;
        case 0x1dce9d0: goto L1dce9d0;
        case 0x1dce9dc: goto L1dce9dc;
        case 0x1dce9f4: goto L1dce9f4;
        case 0x1dcea14: goto L1dcea14;
        case 0x1dcea34: goto L1dcea34;
        case 0x1dcea44: goto L1dcea44;
        case 0x1dcea60: goto L1dcea60;
        case 0x1dcea88: goto L1dcea88;
        case 0x1dceaac: goto L1dceaac;
        case 0x1dceacc: goto L1dceacc;
        case 0x1dceb34: goto L1dceb34;
        case 0x1dceafc: goto L1dceafc;
        case 0x1dcebb8: goto L1dcebb8;
        case 0x1dcebc0: goto L1dcebc0;
        default: break;
        }
        call.open(0x1b0, saves);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddb740;
        r[4].ud[0] = sx(call.sp() + 0x30);
        r[3].ud[0] = 7;
        for (;;)
        {
        L1dce6c0:
            lq(call.ram, r[5].uw[0], &r[2]);
            r[5].ud[0] = sx(r[5].uw[0] + 0x10);
            r[3].ud[0] = sx(r[3].uw[0] - 0x1);
            sq(call.ram, r[4].uw[0], &r[2]);
            r[4].ud[0] = sx(r[4].uw[0] + 0x10);
            if (sd(r[3].ud[0]) <= 0)
                break;
            if (call.checkpoint(32, 0x1dce6c0))
                return;
        }
        dword(call, r[4].uw[0]) = dword(call, r[5].uw[0]);
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0210;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dce6fc)) // GetPackFile
            return;
    L1dce6fc:
        DC_MEMBER(TitleInitProcEFrame, textures[3].name, call.ram, call.sp() + 0x54) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0748;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dce718)) // GetPackFile
            return;
    L1dce718:
        DC_MEMBER(TitleInitProcEFrame, textures[4].name, call.ram, call.sp() + 0x60) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0230;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dce734)) // GetPackFile
            return;
    L1dce734:
        DC_MEMBER(TitleInitProcEFrame, textures[5].name, call.ram, call.sp() + 0x6c) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0688;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dce750)) // GetPackFile
            return;
    L1dce750:
        DC_MEMBER(TitleInitProcEFrame, textures[6].name, call.ram, call.sp() + 0x78) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0758;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dce76c)) // GetPackFile
            return;
    L1dce76c:
        DC_MEMBER(TitleInitProcEFrame, textures[7].name, call.ram, call.sp() + 0x84) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0768;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dce788)) // GetPackFile
            return;
    L1dce788:
        DC_MEMBER(TitleInitProcEFrame, textures[8].name, call.ram, call.sp() + 0x90) = r[2].uw[0];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = 0x3fe0;
        if (call.callGuest(8, 0x130fc0, 0x1dce7a0)) // CTextureManager::Initialize
            return;
    L1dce7a0:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = sx(0xffffffff);
        r[6].ud[0] = sx(call.sp() + 0x30);
        if (call.callGuest(8, 0x133f20, 0x1dce7b8)) // CTextureManager::LoadTextureBlock
            return;
    L1dce7b8:
        r[1].ud[0] = 0x1e40000;
        titleCharaTex(call.ram).texSlot[0] = static_cast<uint8_t>(1);
        r[1].ud[0] = 0x1e40000;
        titleCharaTex(call.ram).texSlot[1] = static_cast<uint8_t>(2);
        r[3].ud[0] = sx(call.sp() + 0x1a8);
        r[2].ud[0] = dword(call, call.gpRelative(-0x7550));
        dword(call, r[3].uw[0]) = r[2].ud[0];
        r[1].ud[0] = 0x1e40000;
        charaDataBuffer(call.ram).used = 0;
        r[16] = {};
        goto L1dce81c;
        for (;;)
        {
        L1dce7f0:
            r[3].ud[0] = sx(((((r[16].uw[0] << 2) + r[16].uw[0]) << 1) + r[16].uw[0]) << 3);
            r[2].ud[0] = 0x1e50000;
            r[2].ud[0] = 0x1e50af0;
            r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            if (call.callGuest(8, 0x1670d0, 0x1dce818)) // CTexAnimeData::Initialize
                return;
        L1dce818:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1dce81c:
            r[2].ud[0] = sd(r[16].ud[0]) < 30 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1dce7f0))
                return;
        }
        r[2].ud[0] = 0x1df0000;
        r[4].ud[0] = 0x1defee0;
        r[2].ud[0] = 0x1e50000;
        r[5].ud[0] = 0x1e50af0;
        r[6].ud[0] = 0x1e;
        if (call.callGuest(8, 0x137ff0, 0x1dce844)) // CCharacter::InitializeTexAnime
            return;
    L1dce844:
        r[2].ud[0] = 0x1df0000;
        r[4].ud[0] = 0x1df1090;
        r[2].ud[0] = 0x1e50000;
        r[5].ud[0] = 0x1e50af0;
        r[6].ud[0] = 0x1e;
        if (call.callGuest(8, 0x137ff0, 0x1dce860)) // CCharacter::InitializeTexAnime
            return;
    L1dce860:
        r[2].ud[0] = 0x1df0000;
        r[4].ud[0] = 0x1defee0;
        r[5].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[6].ud[0] = 0x1de0408;
        r[2].ud[0] = 0x1e40000;
        r[7].ud[0] = 0x1e3d020;
        r[8] = {};
        if (call.callGuest(8, 0x1397f0, 0x1dce888)) // CCharacter::LoadPackData
            return;
    L1dce888:
        r[16] = {};
        goto L1dce94c;
        for (;;)
        {
        L1dce894:
            r[2].ud[0] = 0x11b0;
            r[17].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
            r[2].ud[0] = 0x1df0000;
            r[4].ud[0] = sx(0x1defee0u + r[17].uw[0]);
            r[5].ud[0] = sx(world().readBuffer);
            r[6].ud[0] = sx(DC_ELEMENT(TitleInitProcEFrame, packNames, call.ram, ((r[16].uw[0] << 2) + call.sp()) + 0x1a8));
            r[2].ud[0] = 0x1e40000;
            r[7].ud[0] = 0x1e3d020;
            r[8] = {};
            if (call.callGuest(8, 0x1397f0, 0x1dce8cc)) // CCharacter::LoadPackData
                return;
        L1dce8cc:
            r[4].ud[0] = sx(call.sp() + 0xb0);
            if (call.callGuest(8, 0x127d40, 0x1dce8d8)) // CFrameAttr::CFrameAttr
                return;
        L1dce8d8:
            DC_MEMBER(FrameAttributes, scissor, call.ram, call.sp() + 0xb8) = static_cast<uint8_t>(0);
            r[2].ud[0] = 0x1df0000;
            r[2].ud[0] = sx(0x1deff9cu + r[17].uw[0]);
            r[4].ud[0] = sx(DC_MEMBER(CCharacter, rootFrame, call.ram, r[2].uw[0]));
            r[5].ud[0] = sx(call.sp() + 0xb0);
            r[6].ud[0] = 1;
            r[7].ud[0] = 4;
            if (call.callGuest(8, 0x128b50, 0x1dce900)) // CFrame::SetAttr
                return;
        L1dce900:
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
        L1dce94c:
            r[2].ud[0] = sd(r[16].ud[0]) < 2 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1dce894))
                return;
        }
        r[2].ud[0] = 0x1df0000;
        r[4].ud[0] = 0x1defee0;
        r[5].ud[0] = 2;
        if (call.callGuest(8, 0x138080, 0x1dce96c)) // CCharacter::TexAnimeOn
            return;
    L1dce96c:
        r[2].ud[0] = 0x1df0000;
        r[4].ud[0] = 0x1df1090;
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x138080, 0x1dce980)) // CCharacter::TexAnimeOn
            return;
    L1dce980:
        r[2].ud[0] = 0x1e40000;
        r[1].ud[0] = 0x1df0000;
        opChara(call.ram, 0).clothWind = 0x1e3ccc0;
        w.opObjCount = 0;
        w.opObjAnimeCount = 0;
        r[1].ud[0] = 0x1df0000;
        mapDataBuffer(call.ram).used = 0;
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = 0x1e1ba30;
        if (call.callGuest(8, 0x143aa0, 0x1dce9b0)) // CMap::Initialize
            return;
    L1dce9b0:
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = 0x1e1a450;
        if (call.callGuest(8, 0x143aa0, 0x1dce9c0)) // CMap::Initialize
            return;
    L1dce9c0:
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = 0x1e1af40;
        if (call.callGuest(8, 0x143aa0, 0x1dce9d0)) // CMap::Initialize
            return;
    L1dce9d0:
        r[4].ud[0] = sx(call.sp() + 0x110);
        if (call.callGuest(8, 0x127d40, 0x1dce9dc)) // CFrameAttr::CFrameAttr
            return;
    L1dce9dc:
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0778;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dce9f4)) // GetPackFile
            return;
    L1dce9f4:
        r[4] = r[2];
        r[2].ud[0] = 0x1df0000;
        r[5].ud[0] = 0x1defeb0;
        r[6].ud[0] = 2;
        r[7] = {};
        r[8] = {};
        if (call.callGuest(8, 0x1262b0, 0x1dcea14)) // LoadMDSFile
            return;
    L1dcea14:
        r[16] = r[2];
        r[6].ud[0] = 1;
        DC_MEMBER(FrameAttributes, renderByte, call.ram, call.sp() + 0x11c) = static_cast<uint8_t>(r[6].uw[0]);
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x110);
        r[7].ud[0] = 0x40;
        if (call.callGuest(8, 0x128b50, 0x1dcea34)) // CFrame::SetAttr
            return;
    L1dcea34:
        r[4] = r[16];
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x125ef0, 0x1dcea44)) // SetFrameAttr
            return;
    L1dcea44:
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = 0x1e1ba30;
        r[5] = r[16];
        r[6] = {};
        r[7] = {};
        if (call.callGuest(8, 0x1438f0, 0x1dcea60)) // CMap::SetObject
            return;
    L1dcea60:
        r[16] = r[2];
        DC_MEMBER(FVector3, x, call.ram, call.sp() + 0x180) = 0;
        DC_MEMBER(FVector3, y, call.ram, call.sp() + 0x184) = 0;
        DC_MEMBER(FVector3, z, call.ram, call.sp() + 0x188) = 0;
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x180);
        r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, setPositionVec, call.ram, DC_FIELD(CMapObject, vtable, call.ram, r[2].uw[0]) + 0x10));
        if (call.callGuest(8, r[25].uw[0], 0x1dcea88))
            return;
    L1dcea88:
        DC_MEMBER(FVector3, x, call.ram, call.sp() + 0x190) = 0;
        DC_MEMBER(FVector3, y, call.ram, call.sp() + 0x194) = 0;
        DC_MEMBER(FVector3, z, call.ram, call.sp() + 0x198) = 0;
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x190);
        r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, setRotationVec, call.ram, DC_FIELD(CMapObject, vtable, call.ram, r[16].uw[0]) + 0x2c));
        if (call.callGuest(8, r[25].uw[0], 0x1dceaac))
            return;
    L1dceaac:
        r[4] = r[16];
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0788;
        r[6] = {};
        r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, frameObjectOnOff, call.ram, DC_FIELD(CMapObject, vtable, call.ram, r[16].uw[0]) + 0x90));
        if (call.callGuest(8, r[25].uw[0], 0x1dceacc))
            return;
    L1dceacc:
        r[1].ud[0] = 0x1e50000;
        pathDataBuffer(call.ram).used = 0;
        w.titleSceneSlot = 0xffffffff;
        r[2].ud[0] = 0x1de0000;
        r[2].ud[0] = 0x1ddb7c0;
        r[3].ud[0] = sx(call.sp() + 0x170);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        r[16] = {};
        goto L1dceb94;
        for (;;)
        {
        L1dceafc:
            r[2].ud[0] = 0x11b0;
            r[17].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
            r[2].ud[0] = 0x1e50000;
            r[4].ud[0] = sx(0x1e4c3f0u + r[17].uw[0]);
            r[5].ud[0] = sx(world().readBuffer);
            r[6].ud[0] = sx(DC_ELEMENT(TitleInitProcEFrame, packNames2, call.ram, ((r[16].uw[0] << 2) + call.sp()) + 0x170));
            r[2].ud[0] = 0x1e50000;
            r[7].ud[0] = 0x1e50ac0;
            r[8] = {};
            if (call.callGuest(8, 0x1397f0, 0x1dceb34)) // CCharacter::LoadPackData
                return;
        L1dceb34:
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
        L1dceb94:
            r[2].ud[0] = sd(r[16].ud[0]) < 2 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1dceafc))
                return;
        }
        w.opObjCount = 0;
        w.opObjAnimeCount = 0;
        r[2].ud[0] = 0x1de0000;
        r[4].ud[0] = 0x1de0790;
        if (call.callGuest(8, 0x1db1400, 0x1dcebb8)) // OPAnalyz
            return;
    L1dcebb8:
        if (call.callGuest(8, 0x1db2930, 0x1dcebc0)) // OPMdsLoad
            return;
    L1dcebc0:
        call.close(0x1b0, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dce6a0, 0x1dce6c0, 0x1dce6fc, 0x1dce718, 0x1dce734, 0x1dce750, 0x1dce76c, 0x1dce788,
                              0x1dce7a0, 0x1dce7b8, 0x1dce818, 0x1dce7f0, 0x1dce844, 0x1dce860, 0x1dce888, 0x1dce8cc,
                              0x1dce8d8, 0x1dce900, 0x1dce894, 0x1dce96c, 0x1dce980, 0x1dce9b0, 0x1dce9c0, 0x1dce9d0,
                              0x1dce9dc, 0x1dce9f4, 0x1dcea14, 0x1dcea34, 0x1dcea44, 0x1dcea60, 0x1dcea88, 0x1dceaac,
                              0x1dceacc, 0x1dceb34, 0x1dceafc, 0x1dcebb8, 0x1dcebc0);

    // void InitProcF(): the title's scene F set up: its objects (opObjCount, opObjAnimeCount), its slot
    // (titleSceneSlot), models and camera.
    DC_OVERLAY_ROUTINE(title, 0x1dcee10, "InitProcF__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1dcee30: goto L1dcee30;
        case 0x1dcee74: goto L1dcee74;
        case 0x1dcee90: goto L1dcee90;
        case 0x1dceeac: goto L1dceeac;
        case 0x1dceec8: goto L1dceec8;
        case 0x1dceee4: goto L1dceee4;
        case 0x1dcef00: goto L1dcef00;
        case 0x1dcef1c: goto L1dcef1c;
        case 0x1dcef34: goto L1dcef34;
        case 0x1dcef4c: goto L1dcef4c;
        case 0x1dcefec: goto L1dcefec;
        case 0x1dcefc4: goto L1dcefc4;
        case 0x1dcf018: goto L1dcf018;
        case 0x1dcf040: goto L1dcf040;
        case 0x1dcf084: goto L1dcf084;
        case 0x1dcf090: goto L1dcf090;
        case 0x1dcf0b8: goto L1dcf0b8;
        case 0x1dcf04c: goto L1dcf04c;
        case 0x1dcf124: goto L1dcf124;
        case 0x1dcf15c: goto L1dcf15c;
        case 0x1dcf1ac: goto L1dcf1ac;
        case 0x1dcf1bc: goto L1dcf1bc;
        case 0x1dcf1cc: goto L1dcf1cc;
        case 0x1dcf1d8: goto L1dcf1d8;
        case 0x1dcf1f0: goto L1dcf1f0;
        case 0x1dcf210: goto L1dcf210;
        case 0x1dcf230: goto L1dcf230;
        case 0x1dcf240: goto L1dcf240;
        case 0x1dcf25c: goto L1dcf25c;
        case 0x1dcf284: goto L1dcf284;
        case 0x1dcf2a8: goto L1dcf2a8;
        case 0x1dcf2c0: goto L1dcf2c0;
        case 0x1dcf2e0: goto L1dcf2e0;
        case 0x1dcf2fc: goto L1dcf2fc;
        case 0x1dcf30c: goto L1dcf30c;
        case 0x1dcf328: goto L1dcf328;
        case 0x1dcf350: goto L1dcf350;
        case 0x1dcf374: goto L1dcf374;
        case 0x1dcf394: goto L1dcf394;
        case 0x1dcf3fc: goto L1dcf3fc;
        case 0x1dcf3c4: goto L1dcf3c4;
        case 0x1dcf480: goto L1dcf480;
        case 0x1dcf488: goto L1dcf488;
        default: break;
        }
        call.open(0x1f0, saves);
        r[2].ud[0] = 0x1de0000;
        r[6].ud[0] = 0x1ddb7d0;
        r[5].ud[0] = sx(call.sp() + 0x30);
        r[4].ud[0] = 4;
        for (;;)
        {
        L1dcee30:
            lq(call.ram, r[6].uw[0], &r[3]);
            lq(call.ram, (r[6].uw[0] + 0x10), &r[2]);
            r[6].ud[0] = sx(r[6].uw[0] + 0x20);
            r[4].ud[0] = sx(r[4].uw[0] - 0x1);
            sq(call.ram, r[5].uw[0], &r[3]);
            sq(call.ram, (r[5].uw[0] + 0x10), &r[2]);
            r[5].ud[0] = sx(r[5].uw[0] + 0x20);
            if (sd(r[4].ud[0]) <= 0)
                break;
            if (call.checkpoint(32, 0x1dcee30))
                return;
        }
        f[2] = word(call, r[6].uw[0]);
        word(call, r[5].uw[0]) = f[2];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0210;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dcee74)) // GetPackFile
            return;
    L1dcee74:
        DC_MEMBER(TitleInitProcFFrame, textures[3].name, call.ram, call.sp() + 0x54) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0828;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dcee90)) // GetPackFile
            return;
    L1dcee90:
        DC_MEMBER(TitleInitProcFFrame, textures[4].name, call.ram, call.sp() + 0x60) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0230;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dceeac)) // GetPackFile
            return;
    L1dceeac:
        DC_MEMBER(TitleInitProcFFrame, textures[5].name, call.ram, call.sp() + 0x6c) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0688;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dceec8)) // GetPackFile
            return;
    L1dceec8:
        DC_MEMBER(TitleInitProcFFrame, textures[6].name, call.ram, call.sp() + 0x78) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0838;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dceee4)) // GetPackFile
            return;
    L1dceee4:
        DC_MEMBER(TitleInitProcFFrame, textures[7].name, call.ram, call.sp() + 0x84) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0848;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dcef00)) // GetPackFile
            return;
    L1dcef00:
        DC_MEMBER(TitleInitProcFFrame, textures[8].name, call.ram, call.sp() + 0x90) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0858;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dcef1c)) // GetPackFile
            return;
    L1dcef1c:
        DC_MEMBER(TitleInitProcFFrame, textures[9].name, call.ram, call.sp() + 0x9c) = r[2].uw[0];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = 0x3fe0;
        if (call.callGuest(8, 0x130fc0, 0x1dcef34)) // CTextureManager::Initialize
            return;
    L1dcef34:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = sx(0xffffffff);
        r[6].ud[0] = sx(call.sp() + 0x30);
        if (call.callGuest(8, 0x133f20, 0x1dcef4c)) // CTextureManager::LoadTextureBlock
            return;
    L1dcef4c:
        r[1].ud[0] = 0x1e40000;
        titleCharaTex(call.ram).texSlot[0] = static_cast<uint8_t>(1);
        r[2].ud[0] = 2;
        r[1].ud[0] = 0x1e40000;
        titleCharaTex(call.ram).texSlot[1] = static_cast<uint8_t>(r[2].uw[0]);
        r[1].ud[0] = 0x1e40000;
        titleCharaTex(call.ram).texSlot[2] = static_cast<uint8_t>(r[2].uw[0]);
        r[1].ud[0] = 0x1e40000;
        titleCharaTex(call.ram).texSlot[3] = static_cast<uint8_t>(r[2].uw[0]);
        r[1].ud[0] = 0x1e40000;
        titleCharaTex(call.ram).texSlot[4] = static_cast<uint8_t>(r[2].uw[0]);
        r[1].ud[0] = 0x1e40000;
        titleCharaTex(call.ram).texSlot[5] = static_cast<uint8_t>(3);
        r[1].ud[0] = 0x1e40000;
        titleCharaTex(call.ram).texSlot[8] = static_cast<uint8_t>(9);
        r[2].ud[0] = 0x1de0000;
        r[2].ud[0] = 0x1ddb860;
        r[4].ud[0] = sx(call.sp() + 0xc0);
        lq(call.ram, r[2].uw[0], &r[3]);
        r[2].ud[0] = sceneFPackNames(call.ram).names45;
        sq(call.ram, r[4].uw[0], &r[3]);
        dword(call, r[4].uw[0] + 0x10) = r[2].ud[0];
        r[1].ud[0] = 0x1e40000;
        charaDataBuffer(call.ram).used = 0;
        r[16] = {};
        goto L1dceff0;
        for (;;)
        {
        L1dcefc4:
            r[3].ud[0] = sx(((((r[16].uw[0] << 2) + r[16].uw[0]) << 1) + r[16].uw[0]) << 3);
            r[2].ud[0] = 0x1e50000;
            r[2].ud[0] = 0x1e50af0;
            r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            if (call.callGuest(8, 0x1670d0, 0x1dcefec)) // CTexAnimeData::Initialize
                return;
        L1dcefec:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1dceff0:
            r[2].ud[0] = sd(r[16].ud[0]) < 30 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1dcefc4))
                return;
        }
        r[2].ud[0] = 0x1df0000;
        r[4].ud[0] = 0x1defee0;
        r[2].ud[0] = 0x1e50000;
        r[5].ud[0] = 0x1e50af0;
        r[6].ud[0] = 0x1e;
        if (call.callGuest(8, 0x137ff0, 0x1dcf018)) // CCharacter::InitializeTexAnime
            return;
    L1dcf018:
        r[2].ud[0] = 0x1df0000;
        r[4].ud[0] = 0x1defee0;
        r[5].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[6].ud[0] = 0x1de0408;
        r[2].ud[0] = 0x1e40000;
        r[7].ud[0] = 0x1e3d020;
        r[8] = {};
        if (call.callGuest(8, 0x1397f0, 0x1dcf040)) // CCharacter::LoadPackData
            return;
    L1dcf040:
        r[16] = {};
        goto L1dcf104;
        for (;;)
        {
        L1dcf04c:
            r[2].ud[0] = 0x11b0;
            r[17].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
            r[2].ud[0] = 0x1df0000;
            r[4].ud[0] = sx(0x1defee0u + r[17].uw[0]);
            r[5].ud[0] = sx(world().readBuffer);
            r[6].ud[0] = sx(DC_ELEMENT(TitleInitProcFFrame, packNames, call.ram, ((r[16].uw[0] << 2) + call.sp()) + 0xc0));
            r[2].ud[0] = 0x1e40000;
            r[7].ud[0] = 0x1e3d020;
            r[8] = {};
            if (call.callGuest(8, 0x1397f0, 0x1dcf084)) // CCharacter::LoadPackData
                return;
        L1dcf084:
            r[4].ud[0] = sx(call.sp() + 0xe0);
            if (call.callGuest(8, 0x127d40, 0x1dcf090)) // CFrameAttr::CFrameAttr
                return;
        L1dcf090:
            DC_MEMBER(FrameAttributes, scissor, call.ram, call.sp() + 0xe8) = static_cast<uint8_t>(0);
            r[2].ud[0] = 0x1df0000;
            r[2].ud[0] = sx(0x1deff9cu + r[17].uw[0]);
            r[4].ud[0] = sx(DC_MEMBER(CCharacter, rootFrame, call.ram, r[2].uw[0]));
            r[5].ud[0] = sx(call.sp() + 0xe0);
            r[6].ud[0] = 1;
            r[7].ud[0] = 4;
            if (call.callGuest(8, 0x128b50, 0x1dcf0b8)) // CFrame::SetAttr
                return;
        L1dcf0b8:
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
        L1dcf104:
            r[2].ud[0] = sd(r[16].ud[0]) < 6 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1dcf04c))
                return;
        }
        r[2].ud[0] = 0x1df0000;
        r[4].ud[0] = 0x1defee0;
        r[5].ud[0] = 4;
        if (call.callGuest(8, 0x138080, 0x1dcf124)) // CCharacter::TexAnimeOn
            return;
    L1dcf124:
        r[2].ud[0] = 0x1e40000;
        r[1].ud[0] = 0x1df0000;
        opChara(call.ram, 0).clothWind = 0x1e3ccc0;
        r[2].ud[0] = 0x1e00000;
        r[4].ud[0] = 0x1df8c60;
        r[5].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[6].ud[0] = 0x1de0868;
        r[2].ud[0] = 0x1e40000;
        r[7].ud[0] = 0x1e3d020;
        r[8] = {};
        if (call.callGuest(8, 0x1397f0, 0x1dcf15c)) // CCharacter::LoadPackData
            return;
    L1dcf15c:
        r[1].ud[0] = 0x1df0000;
        opChara(call.ram, 0).motionFrame = 0x43160000;
        r[2].ud[0] = 0x43070000;
        r[1].ud[0] = 0x1df0000;
        opChara(call.ram, 1).motionFrame = r[2].uw[0];
        r[1].ud[0] = 0x1df0000;
        opChara(call.ram, 2).motionFrame = r[2].uw[0];
        r[1].ud[0] = 0x1df0000;
        opChara(call.ram, 3).motionFrame = r[2].uw[0];
        r[1].ud[0] = 0x1df0000;
        opChara(call.ram, 4).motionFrame = r[2].uw[0];
        w.opObjCount = 0;
        w.opObjAnimeCount = 0;
        r[1].ud[0] = 0x1df0000;
        mapDataBuffer(call.ram).used = 0;
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = 0x1e1ba30;
        if (call.callGuest(8, 0x143aa0, 0x1dcf1ac)) // CMap::Initialize
            return;
    L1dcf1ac:
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = 0x1e1a450;
        if (call.callGuest(8, 0x143aa0, 0x1dcf1bc)) // CMap::Initialize
            return;
    L1dcf1bc:
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = 0x1e1af40;
        if (call.callGuest(8, 0x143aa0, 0x1dcf1cc)) // CMap::Initialize
            return;
    L1dcf1cc:
        r[4].ud[0] = sx(call.sp() + 0x140);
        if (call.callGuest(8, 0x127d40, 0x1dcf1d8)) // CFrameAttr::CFrameAttr
            return;
    L1dcf1d8:
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0878;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dcf1f0)) // GetPackFile
            return;
    L1dcf1f0:
        r[4] = r[2];
        r[2].ud[0] = 0x1df0000;
        r[5].ud[0] = 0x1defeb0;
        r[6].ud[0] = 2;
        r[7] = {};
        r[8] = {};
        if (call.callGuest(8, 0x1262b0, 0x1dcf210)) // LoadMDSFile
            return;
    L1dcf210:
        r[16] = r[2];
        r[6].ud[0] = 1;
        DC_MEMBER(FrameAttributes, renderByte, call.ram, call.sp() + 0x14c) = static_cast<uint8_t>(r[6].uw[0]);
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x140);
        r[7].ud[0] = 0x40;
        if (call.callGuest(8, 0x128b50, 0x1dcf230)) // CFrame::SetAttr
            return;
    L1dcf230:
        r[4] = r[16];
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x125ef0, 0x1dcf240)) // SetFrameAttr
            return;
    L1dcf240:
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = 0x1e1ba30;
        r[5] = r[16];
        r[6] = {};
        r[7] = {};
        if (call.callGuest(8, 0x1438f0, 0x1dcf25c)) // CMap::SetObject
            return;
    L1dcf25c:
        r[16] = r[2];
        DC_MEMBER(FVector3, x, call.ram, call.sp() + 0x1b0) = 0;
        DC_MEMBER(FVector3, y, call.ram, call.sp() + 0x1b4) = 0;
        DC_MEMBER(FVector3, z, call.ram, call.sp() + 0x1b8) = 0;
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x1b0);
        r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, setPositionVec, call.ram, DC_FIELD(CMapObject, vtable, call.ram, r[2].uw[0]) + 0x10));
        if (call.callGuest(8, r[25].uw[0], 0x1dcf284))
            return;
    L1dcf284:
        DC_MEMBER(FVector3, x, call.ram, call.sp() + 0x1c0) = 0;
        DC_MEMBER(FVector3, y, call.ram, call.sp() + 0x1c4) = 0;
        DC_MEMBER(FVector3, z, call.ram, call.sp() + 0x1c8) = 0;
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x1c0);
        r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, setRotationVec, call.ram, DC_FIELD(CMapObject, vtable, call.ram, r[16].uw[0]) + 0x2c));
        if (call.callGuest(8, r[25].uw[0], 0x1dcf2a8))
            return;
    L1dcf2a8:
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0888;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dcf2c0)) // GetPackFile
            return;
    L1dcf2c0:
        r[4] = r[2];
        r[2].ud[0] = 0x1df0000;
        r[5].ud[0] = 0x1defeb0;
        r[6].ud[0] = 2;
        r[7] = {};
        r[8] = {};
        if (call.callGuest(8, 0x1262b0, 0x1dcf2e0)) // LoadMDSFile
            return;
    L1dcf2e0:
        r[16] = r[2];
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x140);
        r[6].ud[0] = 1;
        r[7].ud[0] = 0x40;
        if (call.callGuest(8, 0x128b50, 0x1dcf2fc)) // CFrame::SetAttr
            return;
    L1dcf2fc:
        r[4] = r[16];
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x125ef0, 0x1dcf30c)) // SetFrameAttr
            return;
    L1dcf30c:
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = 0x1e1a450;
        r[5] = r[16];
        r[6] = {};
        r[7] = {};
        if (call.callGuest(8, 0x1438f0, 0x1dcf328)) // CMap::SetObject
            return;
    L1dcf328:
        r[16] = r[2];
        DC_MEMBER(FVector3, x, call.ram, call.sp() + 0x1d0) = 0;
        DC_MEMBER(FVector3, y, call.ram, call.sp() + 0x1d4) = 0;
        DC_MEMBER(FVector3, z, call.ram, call.sp() + 0x1d8) = 0;
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x1d0);
        r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, setPositionVec, call.ram, DC_FIELD(CMapObject, vtable, call.ram, r[2].uw[0]) + 0x10));
        if (call.callGuest(8, r[25].uw[0], 0x1dcf350))
            return;
    L1dcf350:
        DC_MEMBER(FVector3, x, call.ram, call.sp() + 0x1e0) = 0;
        DC_MEMBER(FVector3, y, call.ram, call.sp() + 0x1e4) = 0;
        DC_MEMBER(FVector3, z, call.ram, call.sp() + 0x1e8) = 0;
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x1e0);
        r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, setRotationVec, call.ram, DC_FIELD(CMapObject, vtable, call.ram, r[16].uw[0]) + 0x2c));
        if (call.callGuest(8, r[25].uw[0], 0x1dcf374))
            return;
    L1dcf374:
        r[4] = r[16];
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0898;
        r[6] = {};
        r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, frameObjectOnOff, call.ram, DC_FIELD(CMapObject, vtable, call.ram, r[16].uw[0]) + 0x90));
        if (call.callGuest(8, r[25].uw[0], 0x1dcf394))
            return;
    L1dcf394:
        r[1].ud[0] = 0x1e50000;
        pathDataBuffer(call.ram).used = 0;
        w.titleSceneSlot = 0xffffffff;
        r[2].ud[0] = 0x1de0000;
        r[2].ud[0] = 0x1ddb880;
        r[3].ud[0] = sx(call.sp() + 0x1a0);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        r[16] = {};
        goto L1dcf45c;
        for (;;)
        {
        L1dcf3c4:
            r[2].ud[0] = 0x11b0;
            r[17].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
            r[2].ud[0] = 0x1e50000;
            r[4].ud[0] = sx(0x1e4c3f0u + r[17].uw[0]);
            r[5].ud[0] = sx(world().readBuffer);
            r[6].ud[0] = sx(DC_ELEMENT(TitleInitProcFFrame, packNames2, call.ram, ((r[16].uw[0] << 2) + call.sp()) + 0x1a0));
            r[2].ud[0] = 0x1e50000;
            r[7].ud[0] = 0x1e50ac0;
            r[8] = {};
            if (call.callGuest(8, 0x1397f0, 0x1dcf3fc)) // CCharacter::LoadPackData
                return;
        L1dcf3fc:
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
        L1dcf45c:
            r[2].ud[0] = sd(r[16].ud[0]) < 2 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1dcf3c4))
                return;
        }
        w.opObjCount = 0;
        w.opObjAnimeCount = 0;
        r[2].ud[0] = 0x1de0000;
        r[4].ud[0] = 0x1de08a0;
        if (call.callGuest(8, 0x1db1400, 0x1dcf480)) // OPAnalyz
            return;
    L1dcf480:
        if (call.callGuest(8, 0x1db2930, 0x1dcf488)) // OPMdsLoad
            return;
    L1dcf488:
        call.close(0x1f0, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dcee10, 0x1dcee30, 0x1dcee74, 0x1dcee90, 0x1dceeac, 0x1dceec8, 0x1dceee4, 0x1dcef00,
                              0x1dcef1c, 0x1dcef34, 0x1dcef4c, 0x1dcefec, 0x1dcefc4, 0x1dcf018, 0x1dcf040, 0x1dcf084,
                              0x1dcf090, 0x1dcf0b8, 0x1dcf04c, 0x1dcf124, 0x1dcf15c, 0x1dcf1ac, 0x1dcf1bc, 0x1dcf1cc,
                              0x1dcf1d8, 0x1dcf1f0, 0x1dcf210, 0x1dcf230, 0x1dcf240, 0x1dcf25c, 0x1dcf284, 0x1dcf2a8,
                              0x1dcf2c0, 0x1dcf2e0, 0x1dcf2fc, 0x1dcf30c, 0x1dcf328, 0x1dcf350, 0x1dcf374, 0x1dcf394,
                              0x1dcf3fc, 0x1dcf3c4, 0x1dcf480, 0x1dcf488);

    // void InitProcG(): the title's scene G set up: its objects (opObjCount, opObjAnimeCount), its slot
    // (titleSceneSlot), models and camera.
    DC_OVERLAY_ROUTINE(title, 0x1dcf720, "InitProcG__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1dcf740: goto L1dcf740;
        case 0x1dcf774: goto L1dcf774;
        case 0x1dcf790: goto L1dcf790;
        case 0x1dcf7ac: goto L1dcf7ac;
        case 0x1dcf7c8: goto L1dcf7c8;
        case 0x1dcf7e4: goto L1dcf7e4;
        case 0x1dcf800: goto L1dcf800;
        case 0x1dcf81c: goto L1dcf81c;
        case 0x1dcf838: goto L1dcf838;
        case 0x1dcf850: goto L1dcf850;
        case 0x1dcf868: goto L1dcf868;
        case 0x1dcf8d4: goto L1dcf8d4;
        case 0x1dcf918: goto L1dcf918;
        case 0x1dcf924: goto L1dcf924;
        case 0x1dcf94c: goto L1dcf94c;
        case 0x1dcf8e0: goto L1dcf8e0;
        case 0x1dcfa14: goto L1dcfa14;
        case 0x1dcfa24: goto L1dcfa24;
        case 0x1dcfa34: goto L1dcfa34;
        case 0x1dcfa40: goto L1dcfa40;
        case 0x1dcfa58: goto L1dcfa58;
        case 0x1dcfa78: goto L1dcfa78;
        case 0x1dcfa98: goto L1dcfa98;
        case 0x1dcfaa8: goto L1dcfaa8;
        case 0x1dcfac4: goto L1dcfac4;
        case 0x1dcfaec: goto L1dcfaec;
        case 0x1dcfb10: goto L1dcfb10;
        case 0x1dcfb28: goto L1dcfb28;
        case 0x1dcfb48: goto L1dcfb48;
        case 0x1dcfb64: goto L1dcfb64;
        case 0x1dcfb74: goto L1dcfb74;
        case 0x1dcfb90: goto L1dcfb90;
        case 0x1dcfbb8: goto L1dcfbb8;
        case 0x1dcfbdc: goto L1dcfbdc;
        case 0x1dcfc4c: goto L1dcfc4c;
        case 0x1dcfc14: goto L1dcfc14;
        case 0x1dcfcd0: goto L1dcfcd0;
        case 0x1dcfcd8: goto L1dcfcd8;
        default: break;
        }
        call.open(0x1e0, saves);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddb890;
        r[4].ud[0] = sx(call.sp() + 0x30);
        r[3].ud[0] = 9;
        for (;;)
        {
        L1dcf740:
            lq(call.ram, r[5].uw[0], &r[2]);
            r[5].ud[0] = sx(r[5].uw[0] + 0x10);
            r[3].ud[0] = sx(r[3].uw[0] - 0x1);
            sq(call.ram, r[4].uw[0], &r[2]);
            r[4].ud[0] = sx(r[4].uw[0] + 0x10);
            if (sd(r[3].ud[0]) <= 0)
                break;
            if (call.checkpoint(32, 0x1dcf740))
                return;
        }
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0210;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dcf774)) // GetPackFile
            return;
    L1dcf774:
        DC_MEMBER(TitleInitProcGFrame, textures[3].name, call.ram, call.sp() + 0x54) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0918;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dcf790)) // GetPackFile
            return;
    L1dcf790:
        DC_MEMBER(TitleInitProcGFrame, textures[4].name, call.ram, call.sp() + 0x60) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0928;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dcf7ac)) // GetPackFile
            return;
    L1dcf7ac:
        DC_MEMBER(TitleInitProcGFrame, textures[5].name, call.ram, call.sp() + 0x6c) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0938;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dcf7c8)) // GetPackFile
            return;
    L1dcf7c8:
        DC_MEMBER(TitleInitProcGFrame, textures[6].name, call.ram, call.sp() + 0x78) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0230;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dcf7e4)) // GetPackFile
            return;
    L1dcf7e4:
        DC_MEMBER(TitleInitProcGFrame, textures[7].name, call.ram, call.sp() + 0x84) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0948;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dcf800)) // GetPackFile
            return;
    L1dcf800:
        DC_MEMBER(TitleInitProcGFrame, textures[8].name, call.ram, call.sp() + 0x90) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0958;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dcf81c)) // GetPackFile
            return;
    L1dcf81c:
        DC_MEMBER(TitleInitProcGFrame, textures[9].name, call.ram, call.sp() + 0x9c) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0968;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dcf838)) // GetPackFile
            return;
    L1dcf838:
        DC_MEMBER(TitleInitProcGFrame, textures[10].name, call.ram, call.sp() + 0xa8) = r[2].uw[0];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = 0x3fe0;
        if (call.callGuest(8, 0x130fc0, 0x1dcf850)) // CTextureManager::Initialize
            return;
    L1dcf850:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = sx(0xffffffff);
        r[6].ud[0] = sx(call.sp() + 0x30);
        if (call.callGuest(8, 0x133f20, 0x1dcf868)) // CTextureManager::LoadTextureBlock
            return;
    L1dcf868:
        r[1].ud[0] = 0x1e40000;
        titleCharaTex(call.ram).texSlot[0] = static_cast<uint8_t>(1);
        r[2].ud[0] = 2;
        r[1].ud[0] = 0x1e40000;
        titleCharaTex(call.ram).texSlot[1] = static_cast<uint8_t>(r[2].uw[0]);
        r[1].ud[0] = 0x1e40000;
        titleCharaTex(call.ram).texSlot[2] = static_cast<uint8_t>(r[2].uw[0]);
        r[2].ud[0] = 0x1de0000;
        r[3].ud[0] = sx(call.sp() + 0x1c0);
        f[0] = sceneGPackNames(call.ram).name2;
        dword(call, r[3].uw[0]) = dword(call, 0x1ddb920u);
        DC_MEMBER(TitleInitProcGFrame, packNames[2], call.ram, r[3].uw[0] + 0x8) = f[0];
        r[1].ud[0] = 0x1e40000;
        charaDataBuffer(call.ram).used = 0;
        r[2].ud[0] = 0x1df0000;
        r[4].ud[0] = 0x1defee0;
        r[5].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[6].ud[0] = 0x1de0408;
        r[2].ud[0] = 0x1e40000;
        r[7].ud[0] = 0x1e3d020;
        r[8] = {};
        if (call.callGuest(8, 0x1397f0, 0x1dcf8d4)) // CCharacter::LoadPackData
            return;
    L1dcf8d4:
        r[16] = {};
        goto L1dcf998;
        for (;;)
        {
        L1dcf8e0:
            r[2].ud[0] = 0x11b0;
            r[17].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
            r[2].ud[0] = 0x1df0000;
            r[4].ud[0] = sx(0x1defee0u + r[17].uw[0]);
            r[5].ud[0] = sx(world().readBuffer);
            r[6].ud[0] = sx(DC_ELEMENT(TitleInitProcGFrame, packNames, call.ram, ((r[16].uw[0] << 2) + call.sp()) + 0x1c0));
            r[2].ud[0] = 0x1e40000;
            r[7].ud[0] = 0x1e3d020;
            r[8] = {};
            if (call.callGuest(8, 0x1397f0, 0x1dcf918)) // CCharacter::LoadPackData
                return;
        L1dcf918:
            r[4].ud[0] = sx(call.sp() + 0xc0);
            if (call.callGuest(8, 0x127d40, 0x1dcf924)) // CFrameAttr::CFrameAttr
                return;
        L1dcf924:
            DC_MEMBER(FrameAttributes, scissor, call.ram, call.sp() + 0xc8) = static_cast<uint8_t>(0);
            r[2].ud[0] = 0x1df0000;
            r[2].ud[0] = sx(0x1deff9cu + r[17].uw[0]);
            r[4].ud[0] = sx(DC_MEMBER(CCharacter, rootFrame, call.ram, r[2].uw[0]));
            r[5].ud[0] = sx(call.sp() + 0xc0);
            r[6].ud[0] = 1;
            r[7].ud[0] = 4;
            if (call.callGuest(8, 0x128b50, 0x1dcf94c)) // CFrame::SetAttr
                return;
        L1dcf94c:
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
        L1dcf998:
            r[2].ud[0] = sd(r[16].ud[0]) < 3 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1dcf8e0))
                return;
        }
        r[2].ud[0] = 0x41200000;
        r[1].ud[0] = 0x1df0000;
        opChara(call.ram, 0).motionFrame = r[2].uw[0];
        r[1].ud[0] = 0x1df0000;
        opChara(call.ram, 1).motionFrame = r[2].uw[0];
        r[1].ud[0] = 0x1df0000;
        opChara(call.ram, 2).motionFrame = 0x42a40000;
        r[2].ud[0] = 0x1e40000;
        r[1].ud[0] = 0x1df0000;
        opChara(call.ram, 0).clothWind = 0x1e3ccc0;
        r[2].ud[0] = 0x1e40000;
        r[1].ud[0] = 0x1df0000;
        opChara(call.ram, 1).clothWind = 0x1e3ccc0;
        r[2].ud[0] = 0x1e40000;
        r[1].ud[0] = 0x1df0000;
        opChara(call.ram, 2).clothWind = 0x1e3ccc0;
        w.opObjCount = 0;
        w.opObjAnimeCount = 0;
        r[1].ud[0] = 0x1df0000;
        mapDataBuffer(call.ram).used = 0;
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = 0x1e1ba30;
        if (call.callGuest(8, 0x143aa0, 0x1dcfa14)) // CMap::Initialize
            return;
    L1dcfa14:
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = 0x1e1a450;
        if (call.callGuest(8, 0x143aa0, 0x1dcfa24)) // CMap::Initialize
            return;
    L1dcfa24:
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = 0x1e1af40;
        if (call.callGuest(8, 0x143aa0, 0x1dcfa34)) // CMap::Initialize
            return;
    L1dcfa34:
        r[4].ud[0] = sx(call.sp() + 0x120);
        if (call.callGuest(8, 0x127d40, 0x1dcfa40)) // CFrameAttr::CFrameAttr
            return;
    L1dcfa40:
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0978;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dcfa58)) // GetPackFile
            return;
    L1dcfa58:
        r[4] = r[2];
        r[2].ud[0] = 0x1df0000;
        r[5].ud[0] = 0x1defeb0;
        r[6].ud[0] = 2;
        r[7] = {};
        r[8] = {};
        if (call.callGuest(8, 0x1262b0, 0x1dcfa78)) // LoadMDSFile
            return;
    L1dcfa78:
        r[16] = r[2];
        r[6].ud[0] = 1;
        DC_MEMBER(FrameAttributes, renderByte, call.ram, call.sp() + 0x12c) = static_cast<uint8_t>(r[6].uw[0]);
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x120);
        r[7].ud[0] = 0x40;
        if (call.callGuest(8, 0x128b50, 0x1dcfa98)) // CFrame::SetAttr
            return;
    L1dcfa98:
        r[4] = r[16];
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x125ef0, 0x1dcfaa8)) // SetFrameAttr
            return;
    L1dcfaa8:
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = 0x1e1ba30;
        r[5] = r[16];
        r[6] = {};
        r[7] = {};
        if (call.callGuest(8, 0x1438f0, 0x1dcfac4)) // CMap::SetObject
            return;
    L1dcfac4:
        r[16] = r[2];
        DC_MEMBER(FVector3, x, call.ram, call.sp() + 0x180) = 0;
        DC_MEMBER(FVector3, y, call.ram, call.sp() + 0x184) = 0;
        DC_MEMBER(FVector3, z, call.ram, call.sp() + 0x188) = 0;
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x180);
        r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, setPositionVec, call.ram, DC_FIELD(CMapObject, vtable, call.ram, r[2].uw[0]) + 0x10));
        if (call.callGuest(8, r[25].uw[0], 0x1dcfaec))
            return;
    L1dcfaec:
        DC_MEMBER(FVector3, x, call.ram, call.sp() + 0x190) = 0;
        DC_MEMBER(FVector3, y, call.ram, call.sp() + 0x194) = 0;
        DC_MEMBER(FVector3, z, call.ram, call.sp() + 0x198) = 0;
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x190);
        r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, setRotationVec, call.ram, DC_FIELD(CMapObject, vtable, call.ram, r[16].uw[0]) + 0x2c));
        if (call.callGuest(8, r[25].uw[0], 0x1dcfb10))
            return;
    L1dcfb10:
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0988;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dcfb28)) // GetPackFile
            return;
    L1dcfb28:
        r[4] = r[2];
        r[2].ud[0] = 0x1df0000;
        r[5].ud[0] = 0x1defeb0;
        r[6].ud[0] = 2;
        r[7] = {};
        r[8] = {};
        if (call.callGuest(8, 0x1262b0, 0x1dcfb48)) // LoadMDSFile
            return;
    L1dcfb48:
        r[16] = r[2];
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x120);
        r[6].ud[0] = 1;
        r[7].ud[0] = 0x40;
        if (call.callGuest(8, 0x128b50, 0x1dcfb64)) // CFrame::SetAttr
            return;
    L1dcfb64:
        r[4] = r[16];
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x125ef0, 0x1dcfb74)) // SetFrameAttr
            return;
    L1dcfb74:
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = 0x1e1a450;
        r[5] = r[16];
        r[6] = {};
        r[7] = {};
        if (call.callGuest(8, 0x1438f0, 0x1dcfb90)) // CMap::SetObject
            return;
    L1dcfb90:
        r[16] = r[2];
        DC_MEMBER(FVector3, x, call.ram, call.sp() + 0x1a0) = 0;
        DC_MEMBER(FVector3, y, call.ram, call.sp() + 0x1a4) = 0;
        DC_MEMBER(FVector3, z, call.ram, call.sp() + 0x1a8) = 0;
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x1a0);
        r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, setPositionVec, call.ram, DC_FIELD(CMapObject, vtable, call.ram, r[2].uw[0]) + 0x10));
        if (call.callGuest(8, r[25].uw[0], 0x1dcfbb8))
            return;
    L1dcfbb8:
        DC_MEMBER(FVector3, x, call.ram, call.sp() + 0x1b0) = 0;
        DC_MEMBER(FVector3, y, call.ram, call.sp() + 0x1b4) = 0;
        DC_MEMBER(FVector3, z, call.ram, call.sp() + 0x1b8) = 0;
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x1b0);
        r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, setRotationVec, call.ram, DC_FIELD(CMapObject, vtable, call.ram, r[16].uw[0]) + 0x2c));
        if (call.callGuest(8, r[25].uw[0], 0x1dcfbdc))
            return;
    L1dcfbdc:
        r[1].ud[0] = 0x1e50000;
        pathDataBuffer(call.ram).used = 0;
        w.titleSceneSlot = 0xffffffff;
        r[2].ud[0] = 0x1de0000;
        r[4].ud[0] = 0x1ddb930;
        r[3].ud[0] = sx(call.sp() + 0x1d0);
        r[2].ud[0] = dword(call, r[4].uw[0]);
        f[0] = sceneGPackNames2(call.ram).name2;
        dword(call, r[3].uw[0]) = r[2].ud[0];
        DC_MEMBER(TitleInitProcGFrame, packNames2[2], call.ram, r[3].uw[0] + 0x8) = f[0];
        r[16] = {};
        goto L1dcfcac;
        for (;;)
        {
        L1dcfc14:
            r[2].ud[0] = 0x11b0;
            r[17].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
            r[2].ud[0] = 0x1e50000;
            r[4].ud[0] = sx(0x1e4c3f0u + r[17].uw[0]);
            r[5].ud[0] = sx(world().readBuffer);
            r[6].ud[0] = sx(DC_ELEMENT(TitleInitProcGFrame, packNames2, call.ram, ((r[16].uw[0] << 2) + call.sp()) + 0x1d0));
            r[2].ud[0] = 0x1e50000;
            r[7].ud[0] = 0x1e50ac0;
            r[8] = {};
            if (call.callGuest(8, 0x1397f0, 0x1dcfc4c)) // CCharacter::LoadPackData
                return;
        L1dcfc4c:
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
        L1dcfcac:
            r[2].ud[0] = sd(r[16].ud[0]) < 3 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1dcfc14))
                return;
        }
        w.opObjCount = 0;
        w.opObjAnimeCount = 0;
        r[2].ud[0] = 0x1de0000;
        r[4].ud[0] = 0x1de09a0;
        if (call.callGuest(8, 0x1db1400, 0x1dcfcd0)) // OPAnalyz
            return;
    L1dcfcd0:
        if (call.callGuest(8, 0x1db2930, 0x1dcfcd8)) // OPMdsLoad
            return;
    L1dcfcd8:
        call.close(0x1e0, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dcf720, 0x1dcf740, 0x1dcf774, 0x1dcf790, 0x1dcf7ac, 0x1dcf7c8, 0x1dcf7e4, 0x1dcf800,
                              0x1dcf81c, 0x1dcf838, 0x1dcf850, 0x1dcf868, 0x1dcf8d4, 0x1dcf918, 0x1dcf924, 0x1dcf94c,
                              0x1dcf8e0, 0x1dcfa14, 0x1dcfa24, 0x1dcfa34, 0x1dcfa40, 0x1dcfa58, 0x1dcfa78, 0x1dcfa98,
                              0x1dcfaa8, 0x1dcfac4, 0x1dcfaec, 0x1dcfb10, 0x1dcfb28, 0x1dcfb48, 0x1dcfb64, 0x1dcfb74,
                              0x1dcfb90, 0x1dcfbb8, 0x1dcfbdc, 0x1dcfc4c, 0x1dcfc14, 0x1dcfcd0, 0x1dcfcd8);

    // void InitProcH(): the title's scene H set up: its objects (opObjCount, opObjAnimeCount), its slot
    // (titleSceneSlot), models and camera.
    DC_OVERLAY_ROUTINE(title, 0x1dcfef0, "InitProcH__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1dcff10: goto L1dcff10;
        case 0x1dcff44: goto L1dcff44;
        case 0x1dcff60: goto L1dcff60;
        case 0x1dcff7c: goto L1dcff7c;
        case 0x1dcff98: goto L1dcff98;
        case 0x1dcffb4: goto L1dcffb4;
        case 0x1dcffd0: goto L1dcffd0;
        case 0x1dcffec: goto L1dcffec;
        case 0x1dd0008: goto L1dd0008;
        case 0x1dd0020: goto L1dd0020;
        case 0x1dd0038: goto L1dd0038;
        case 0x1dd009c: goto L1dd009c;
        case 0x1dd00a8: goto L1dd00a8;
        case 0x1dd00cc: goto L1dd00cc;
        case 0x1dd0108: goto L1dd0108;
        case 0x1dd0130: goto L1dd0130;
        case 0x1dd0150: goto L1dd0150;
        case 0x1dd01a0: goto L1dd01a0;
        case 0x1dd01c0: goto L1dd01c0;
        case 0x1dd0210: goto L1dd0210;
        case 0x1dd0230: goto L1dd0230;
        case 0x1dd0280: goto L1dd0280;
        case 0x1dd02b0: goto L1dd02b0;
        case 0x1dd02c0: goto L1dd02c0;
        case 0x1dd02d0: goto L1dd02d0;
        case 0x1dd02dc: goto L1dd02dc;
        case 0x1dd02f4: goto L1dd02f4;
        case 0x1dd0314: goto L1dd0314;
        case 0x1dd0338: goto L1dd0338;
        case 0x1dd0348: goto L1dd0348;
        case 0x1dd0364: goto L1dd0364;
        case 0x1dd038c: goto L1dd038c;
        case 0x1dd03b0: goto L1dd03b0;
        case 0x1dd03c8: goto L1dd03c8;
        case 0x1dd03e8: goto L1dd03e8;
        case 0x1dd0408: goto L1dd0408;
        case 0x1dd0418: goto L1dd0418;
        case 0x1dd0438: goto L1dd0438;
        case 0x1dd0460: goto L1dd0460;
        case 0x1dd0484: goto L1dd0484;
        case 0x1dd049c: goto L1dd049c;
        case 0x1dd04bc: goto L1dd04bc;
        case 0x1dd04dc: goto L1dd04dc;
        case 0x1dd04ec: goto L1dd04ec;
        case 0x1dd050c: goto L1dd050c;
        case 0x1dd0534: goto L1dd0534;
        case 0x1dd0558: goto L1dd0558;
        case 0x1dd0570: goto L1dd0570;
        case 0x1dd0590: goto L1dd0590;
        case 0x1dd05b0: goto L1dd05b0;
        case 0x1dd05c0: goto L1dd05c0;
        case 0x1dd05e0: goto L1dd05e0;
        case 0x1dd0608: goto L1dd0608;
        case 0x1dd062c: goto L1dd062c;
        case 0x1dd0644: goto L1dd0644;
        case 0x1dd0664: goto L1dd0664;
        case 0x1dd0684: goto L1dd0684;
        case 0x1dd0694: goto L1dd0694;
        case 0x1dd06b4: goto L1dd06b4;
        case 0x1dd06dc: goto L1dd06dc;
        case 0x1dd0700: goto L1dd0700;
        case 0x1dd0718: goto L1dd0718;
        case 0x1dd0738: goto L1dd0738;
        case 0x1dd0758: goto L1dd0758;
        case 0x1dd0768: goto L1dd0768;
        case 0x1dd0788: goto L1dd0788;
        case 0x1dd07b0: goto L1dd07b0;
        case 0x1dd07d4: goto L1dd07d4;
        case 0x1dd0834: goto L1dd0834;
        case 0x1dd07fc: goto L1dd07fc;
        case 0x1dd08b8: goto L1dd08b8;
        case 0x1dd08c0: goto L1dd08c0;
        default: break;
        }
        call.open(0x250, saves);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddb940;
        r[4].ud[0] = sx(call.sp() + 0x30);
        r[3].ud[0] = 9;
        for (;;)
        {
        L1dcff10:
            lq(call.ram, r[5].uw[0], &r[2]);
            r[5].ud[0] = sx(r[5].uw[0] + 0x10);
            r[3].ud[0] = sx(r[3].uw[0] - 0x1);
            sq(call.ram, r[4].uw[0], &r[2]);
            r[4].ud[0] = sx(r[4].uw[0] + 0x10);
            if (sd(r[3].ud[0]) <= 0)
                break;
            if (call.checkpoint(32, 0x1dcff10))
                return;
        }
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0210;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dcff44)) // GetPackFile
            return;
    L1dcff44:
        DC_MEMBER(TitleInitProcHFrame, textures[3].name, call.ram, call.sp() + 0x54) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de09d8;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dcff60)) // GetPackFile
            return;
    L1dcff60:
        DC_MEMBER(TitleInitProcHFrame, textures[4].name, call.ram, call.sp() + 0x60) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de09e8;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dcff7c)) // GetPackFile
            return;
    L1dcff7c:
        DC_MEMBER(TitleInitProcHFrame, textures[5].name, call.ram, call.sp() + 0x6c) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0240;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dcff98)) // GetPackFile
            return;
    L1dcff98:
        DC_MEMBER(TitleInitProcHFrame, textures[6].name, call.ram, call.sp() + 0x78) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0230;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dcffb4)) // GetPackFile
            return;
    L1dcffb4:
        DC_MEMBER(TitleInitProcHFrame, textures[7].name, call.ram, call.sp() + 0x84) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de09f8;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dcffd0)) // GetPackFile
            return;
    L1dcffd0:
        DC_MEMBER(TitleInitProcHFrame, textures[8].name, call.ram, call.sp() + 0x90) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0a08;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dcffec)) // GetPackFile
            return;
    L1dcffec:
        DC_MEMBER(TitleInitProcHFrame, textures[9].name, call.ram, call.sp() + 0x9c) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0858;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dd0008)) // GetPackFile
            return;
    L1dd0008:
        DC_MEMBER(TitleInitProcHFrame, textures[10].name, call.ram, call.sp() + 0xa8) = r[2].uw[0];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = 0x3fe0;
        if (call.callGuest(8, 0x130fc0, 0x1dd0020)) // CTextureManager::Initialize
            return;
    L1dd0020:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = sx(0xffffffff);
        r[6].ud[0] = sx(call.sp() + 0x30);
        if (call.callGuest(8, 0x133f20, 0x1dd0038)) // CTextureManager::LoadTextureBlock
            return;
    L1dd0038:
        r[1].ud[0] = 0x1e40000;
        titleCharaTex(call.ram).texSlot[0] = static_cast<uint8_t>(1);
        r[1].ud[0] = 0x1e40000;
        titleCharaTex(call.ram).texSlot[1] = static_cast<uint8_t>(2);
        r[1].ud[0] = 0x1e40000;
        titleCharaTex(call.ram).texSlot[2] = static_cast<uint8_t>(3);
        r[1].ud[0] = 0x1e40000;
        titleCharaTex(call.ram).texSlot[3] = static_cast<uint8_t>(4);
        r[1].ud[0] = 0x1e40000;
        titleCharaTex(call.ram).texSlot[8] = static_cast<uint8_t>(9);
        r[2].ud[0] = 0x1df0000;
        r[4].ud[0] = 0x1defee0;
        r[5].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[6].ud[0] = 0x1de0a18;
        r[2].ud[0] = 0x1e40000;
        r[7].ud[0] = 0x1e3d020;
        r[8] = {};
        if (call.callGuest(8, 0x1397f0, 0x1dd009c)) // CCharacter::LoadPackData
            return;
    L1dd009c:
        r[4].ud[0] = sx(call.sp() + 0xc0);
        if (call.callGuest(8, 0x127d40, 0x1dd00a8)) // CFrameAttr::CFrameAttr
            return;
    L1dd00a8:
        r[16].ud[0] = sx(call.sp() + 0xc8);
        DC_MEMBER(FrameAttributes, scissor, call.ram, r[16].uw[0]) = static_cast<uint8_t>(0);
        r[1].ud[0] = 0x1df0000;
        r[4].ud[0] = sx(opChara(call.ram, 0).rootFrame);
        r[5].ud[0] = sx(call.sp() + 0xc0);
        r[6].ud[0] = 1;
        r[7].ud[0] = 4;
        if (call.callGuest(8, 0x128b50, 0x1dd00cc)) // CFrame::SetAttr
            return;
    L1dd00cc:
        r[1].ud[0] = 0x1df0000;
        opChara(call.ram, 0).motionFrame = 0x41200000;
        f[0] = gpWord(call, -0x7f00);
        r[1].ud[0] = 0x1df0000;
        opChara(call.ram, 0).motionSpeed = f[0];
        r[1].ud[0] = 0x1df0000;
        opChara(call.ram, 0).stepMotion = 0;
        r[1].ud[0] = 0x1df0000;
        opChara(call.ram, 0).lastMotion = 0;
        r[2].ud[0] = 0x1df0000;
        r[4].ud[0] = 0x1defee0;
        r[5] = {};
        if (call.callGuest(8, 0x138220, 0x1dd0108)) // CCharacter::FootSoundEnable
            return;
    L1dd0108:
        r[2].ud[0] = 0x1df0000;
        r[4].ud[0] = 0x1df1090;
        r[5].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[6].ud[0] = 0x1de0408;
        r[2].ud[0] = 0x1e40000;
        r[7].ud[0] = 0x1e3d020;
        r[8] = {};
        if (call.callGuest(8, 0x1397f0, 0x1dd0130)) // CCharacter::LoadPackData
            return;
    L1dd0130:
        DC_MEMBER(FrameAttributes, scissor, call.ram, r[16].uw[0]) = static_cast<uint8_t>(0);
        r[1].ud[0] = 0x1df0000;
        r[4].ud[0] = sx(opChara(call.ram, 1).rootFrame);
        r[5].ud[0] = sx(call.sp() + 0xc0);
        r[6].ud[0] = 1;
        r[7].ud[0] = 4;
        if (call.callGuest(8, 0x128b50, 0x1dd0150)) // CFrame::SetAttr
            return;
    L1dd0150:
        r[1].ud[0] = 0x1df0000;
        opChara(call.ram, 1).motionFrame = 0x428c0000;
        f[0] = gpWord(call, -0x7f00);
        r[1].ud[0] = 0x1df0000;
        opChara(call.ram, 1).motionSpeed = f[0];
        r[1].ud[0] = 0x1df0000;
        opChara(call.ram, 1).stepMotion = 0;
        r[1].ud[0] = 0x1df0000;
        opChara(call.ram, 1).lastMotion = 0;
        r[2].ud[0] = 0x1df0000;
        r[4].ud[0] = 0x1df2240;
        r[5].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[6].ud[0] = 0x1de0a28;
        r[2].ud[0] = 0x1e40000;
        r[7].ud[0] = 0x1e3d020;
        r[8] = {};
        if (call.callGuest(8, 0x1397f0, 0x1dd01a0)) // CCharacter::LoadPackData
            return;
    L1dd01a0:
        DC_MEMBER(FrameAttributes, scissor, call.ram, r[16].uw[0]) = static_cast<uint8_t>(0);
        r[1].ud[0] = 0x1df0000;
        r[4].ud[0] = sx(opChara(call.ram, 2).rootFrame);
        r[5].ud[0] = sx(call.sp() + 0xc0);
        r[6].ud[0] = 1;
        r[7].ud[0] = 4;
        if (call.callGuest(8, 0x128b50, 0x1dd01c0)) // CFrame::SetAttr
            return;
    L1dd01c0:
        r[1].ud[0] = 0x1df0000;
        opChara(call.ram, 2).motionFrame = 0x41a00000;
        f[0] = gpWord(call, -0x7f00);
        r[1].ud[0] = 0x1df0000;
        opChara(call.ram, 2).motionSpeed = f[0];
        r[1].ud[0] = 0x1df0000;
        opChara(call.ram, 2).stepMotion = 0;
        r[1].ud[0] = 0x1df0000;
        opChara(call.ram, 2).lastMotion = 0;
        r[2].ud[0] = 0x1df0000;
        r[4].ud[0] = 0x1df33f0;
        r[5].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[6].ud[0] = 0x1de0a38;
        r[2].ud[0] = 0x1e40000;
        r[7].ud[0] = 0x1e3d020;
        r[8] = {};
        if (call.callGuest(8, 0x1397f0, 0x1dd0210)) // CCharacter::LoadPackData
            return;
    L1dd0210:
        DC_MEMBER(FrameAttributes, scissor, call.ram, r[16].uw[0]) = static_cast<uint8_t>(0);
        r[1].ud[0] = 0x1df0000;
        r[4].ud[0] = sx(opChara(call.ram, 3).rootFrame);
        r[5].ud[0] = sx(call.sp() + 0xc0);
        r[6].ud[0] = 1;
        r[7].ud[0] = 4;
        if (call.callGuest(8, 0x128b50, 0x1dd0230)) // CFrame::SetAttr
            return;
    L1dd0230:
        r[1].ud[0] = 0x1df0000;
        opChara(call.ram, 3).motionFrame = 0x40000000;
        f[0] = gpWord(call, -0x7f00);
        r[1].ud[0] = 0x1df0000;
        opChara(call.ram, 3).motionSpeed = f[0];
        r[1].ud[0] = 0x1df0000;
        opChara(call.ram, 3).stepMotion = 0;
        r[1].ud[0] = 0x1df0000;
        opChara(call.ram, 3).lastMotion = 0;
        r[2].ud[0] = 0x1e00000;
        r[4].ud[0] = 0x1df8c60;
        r[5].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[6].ud[0] = 0x1de0868;
        r[2].ud[0] = 0x1e40000;
        r[7].ud[0] = 0x1e3d020;
        r[8] = {};
        if (call.callGuest(8, 0x1397f0, 0x1dd0280)) // CCharacter::LoadPackData
            return;
    L1dd0280:
        r[2].ud[0] = 0x1e40000;
        r[1].ud[0] = 0x1df0000;
        opChara(call.ram, 1).clothWind = 0x1e3ccc0;
        w.opObjCount = 0;
        w.opObjAnimeCount = 0;
        r[1].ud[0] = 0x1df0000;
        mapDataBuffer(call.ram).used = 0;
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = 0x1e1ba30;
        if (call.callGuest(8, 0x143aa0, 0x1dd02b0)) // CMap::Initialize
            return;
    L1dd02b0:
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = 0x1e1a450;
        if (call.callGuest(8, 0x143aa0, 0x1dd02c0)) // CMap::Initialize
            return;
    L1dd02c0:
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = 0x1e1af40;
        if (call.callGuest(8, 0x143aa0, 0x1dd02d0)) // CMap::Initialize
            return;
    L1dd02d0:
        r[4].ud[0] = sx(call.sp() + 0x120);
        if (call.callGuest(8, 0x127d40, 0x1dd02dc)) // CFrameAttr::CFrameAttr
            return;
    L1dd02dc:
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0a48;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dd02f4)) // GetPackFile
            return;
    L1dd02f4:
        r[4] = r[2];
        r[2].ud[0] = 0x1df0000;
        r[5].ud[0] = 0x1defeb0;
        r[6].ud[0] = 2;
        r[7] = {};
        r[8] = {};
        if (call.callGuest(8, 0x1262b0, 0x1dd0314)) // LoadMDSFile
            return;
    L1dd0314:
        r[16] = r[2];
        r[6].ud[0] = 1;
        r[17].ud[0] = sx(call.sp() + 0x12c);
        DC_MEMBER(FrameAttributes, renderByte, call.ram, r[17].uw[0]) = static_cast<uint8_t>(r[6].uw[0]);
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x120);
        r[7].ud[0] = 0x40;
        if (call.callGuest(8, 0x128b50, 0x1dd0338)) // CFrame::SetAttr
            return;
    L1dd0338:
        r[4] = r[16];
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x125ef0, 0x1dd0348)) // SetFrameAttr
            return;
    L1dd0348:
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = 0x1e1ba30;
        r[5] = r[16];
        r[6] = {};
        r[7] = {};
        if (call.callGuest(8, 0x1438f0, 0x1dd0364)) // CMap::SetObject
            return;
    L1dd0364:
        r[16] = r[2];
        DC_MEMBER(FVector3, x, call.ram, call.sp() + 0x180) = 0;
        DC_MEMBER(FVector3, y, call.ram, call.sp() + 0x184) = 0;
        DC_MEMBER(FVector3, z, call.ram, call.sp() + 0x188) = 0;
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x180);
        r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, setPositionVec, call.ram, DC_FIELD(CMapObject, vtable, call.ram, r[2].uw[0]) + 0x10));
        if (call.callGuest(8, r[25].uw[0], 0x1dd038c))
            return;
    L1dd038c:
        DC_MEMBER(FVector3, x, call.ram, call.sp() + 0x190) = 0;
        DC_MEMBER(FVector3, y, call.ram, call.sp() + 0x194) = 0;
        DC_MEMBER(FVector3, z, call.ram, call.sp() + 0x198) = 0;
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x190);
        r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, setRotationVec, call.ram, DC_FIELD(CMapObject, vtable, call.ram, r[16].uw[0]) + 0x2c));
        if (call.callGuest(8, r[25].uw[0], 0x1dd03b0))
            return;
    L1dd03b0:
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0a58;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dd03c8)) // GetPackFile
            return;
    L1dd03c8:
        r[4] = r[2];
        r[2].ud[0] = 0x1df0000;
        r[5].ud[0] = 0x1defeb0;
        r[6].ud[0] = 2;
        r[7] = {};
        r[8] = {};
        if (call.callGuest(8, 0x1262b0, 0x1dd03e8)) // LoadMDSFile
            return;
    L1dd03e8:
        r[16] = r[2];
        r[6].ud[0] = 1;
        DC_MEMBER(FrameAttributes, renderByte, call.ram, r[17].uw[0]) = static_cast<uint8_t>(r[6].uw[0]);
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x120);
        r[7].ud[0] = 0x40;
        if (call.callGuest(8, 0x128b50, 0x1dd0408)) // CFrame::SetAttr
            return;
    L1dd0408:
        r[4] = r[16];
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x125ef0, 0x1dd0418)) // SetFrameAttr
            return;
    L1dd0418:
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = 0x1e1a450;
        r[5] = {};
        r[6] = r[16];
        r[7] = {};
        r[8] = {};
        if (call.callGuest(8, 0x143870, 0x1dd0438)) // CMap::SetObject
            return;
    L1dd0438:
        r[16] = r[2];
        DC_MEMBER(FVector3, x, call.ram, call.sp() + 0x1a0) = 0;
        DC_MEMBER(FVector3, y, call.ram, call.sp() + 0x1a4) = 0;
        DC_MEMBER(FVector3, z, call.ram, call.sp() + 0x1a8) = 0;
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x1a0);
        r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, setPositionVec, call.ram, DC_FIELD(CObjectFrame, vtable, call.ram, r[2].uw[0]) + 0x10));
        if (call.callGuest(8, r[25].uw[0], 0x1dd0460))
            return;
    L1dd0460:
        DC_MEMBER(FVector3, x, call.ram, call.sp() + 0x1b0) = 0;
        DC_MEMBER(FVector3, y, call.ram, call.sp() + 0x1b4) = 0;
        DC_MEMBER(FVector3, z, call.ram, call.sp() + 0x1b8) = 0;
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x1b0);
        r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, setRotationVec, call.ram, DC_FIELD(CObjectFrame, vtable, call.ram, r[16].uw[0]) + 0x2c));
        if (call.callGuest(8, r[25].uw[0], 0x1dd0484))
            return;
    L1dd0484:
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0a68;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dd049c)) // GetPackFile
            return;
    L1dd049c:
        r[4] = r[2];
        r[2].ud[0] = 0x1df0000;
        r[5].ud[0] = 0x1defeb0;
        r[6].ud[0] = 2;
        r[7] = {};
        r[8] = {};
        if (call.callGuest(8, 0x1262b0, 0x1dd04bc)) // LoadMDSFile
            return;
    L1dd04bc:
        r[16] = r[2];
        r[6].ud[0] = 1;
        DC_MEMBER(FrameAttributes, renderByte, call.ram, r[17].uw[0]) = static_cast<uint8_t>(r[6].uw[0]);
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x120);
        r[7].ud[0] = 0x40;
        if (call.callGuest(8, 0x128b50, 0x1dd04dc)) // CFrame::SetAttr
            return;
    L1dd04dc:
        r[4] = r[16];
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x125ef0, 0x1dd04ec)) // SetFrameAttr
            return;
    L1dd04ec:
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = 0x1e1a450;
        r[5].ud[0] = 1;
        r[6] = r[16];
        r[7] = {};
        r[8] = {};
        if (call.callGuest(8, 0x143870, 0x1dd050c)) // CMap::SetObject
            return;
    L1dd050c:
        r[16] = r[2];
        DC_MEMBER(FVector3, x, call.ram, call.sp() + 0x1c0) = 0;
        DC_MEMBER(FVector3, y, call.ram, call.sp() + 0x1c4) = 0;
        DC_MEMBER(FVector3, z, call.ram, call.sp() + 0x1c8) = 0;
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x1c0);
        r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, setPositionVec, call.ram, DC_FIELD(CObjectFrame, vtable, call.ram, r[2].uw[0]) + 0x10));
        if (call.callGuest(8, r[25].uw[0], 0x1dd0534))
            return;
    L1dd0534:
        DC_MEMBER(FVector3, x, call.ram, call.sp() + 0x1d0) = 0;
        DC_MEMBER(FVector3, y, call.ram, call.sp() + 0x1d4) = 0;
        DC_MEMBER(FVector3, z, call.ram, call.sp() + 0x1d8) = 0;
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x1d0);
        r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, setRotationVec, call.ram, DC_FIELD(CObjectFrame, vtable, call.ram, r[16].uw[0]) + 0x2c));
        if (call.callGuest(8, r[25].uw[0], 0x1dd0558))
            return;
    L1dd0558:
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0a78;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dd0570)) // GetPackFile
            return;
    L1dd0570:
        r[4] = r[2];
        r[2].ud[0] = 0x1df0000;
        r[5].ud[0] = 0x1defeb0;
        r[6].ud[0] = 2;
        r[7] = {};
        r[8] = {};
        if (call.callGuest(8, 0x1262b0, 0x1dd0590)) // LoadMDSFile
            return;
    L1dd0590:
        r[16] = r[2];
        r[6].ud[0] = 1;
        DC_MEMBER(FrameAttributes, renderByte, call.ram, r[17].uw[0]) = static_cast<uint8_t>(r[6].uw[0]);
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x120);
        r[7].ud[0] = 0x40;
        if (call.callGuest(8, 0x128b50, 0x1dd05b0)) // CFrame::SetAttr
            return;
    L1dd05b0:
        r[4] = r[16];
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x125ef0, 0x1dd05c0)) // SetFrameAttr
            return;
    L1dd05c0:
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = 0x1e1a450;
        r[5].ud[0] = 2;
        r[6] = r[16];
        r[7] = {};
        r[8] = {};
        if (call.callGuest(8, 0x143870, 0x1dd05e0)) // CMap::SetObject
            return;
    L1dd05e0:
        r[16] = r[2];
        DC_MEMBER(FVector3, x, call.ram, call.sp() + 0x1e0) = 0;
        DC_MEMBER(FVector3, y, call.ram, call.sp() + 0x1e4) = 0;
        DC_MEMBER(FVector3, z, call.ram, call.sp() + 0x1e8) = 0;
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x1e0);
        r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, setPositionVec, call.ram, DC_FIELD(CObjectFrame, vtable, call.ram, r[2].uw[0]) + 0x10));
        if (call.callGuest(8, r[25].uw[0], 0x1dd0608))
            return;
    L1dd0608:
        DC_MEMBER(FVector3, x, call.ram, call.sp() + 0x1f0) = 0;
        DC_MEMBER(FVector3, y, call.ram, call.sp() + 0x1f4) = 0;
        DC_MEMBER(FVector3, z, call.ram, call.sp() + 0x1f8) = 0;
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x1f0);
        r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, setRotationVec, call.ram, DC_FIELD(CObjectFrame, vtable, call.ram, r[16].uw[0]) + 0x2c));
        if (call.callGuest(8, r[25].uw[0], 0x1dd062c))
            return;
    L1dd062c:
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0a88;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dd0644)) // GetPackFile
            return;
    L1dd0644:
        r[4] = r[2];
        r[2].ud[0] = 0x1df0000;
        r[5].ud[0] = 0x1defeb0;
        r[6].ud[0] = 2;
        r[7] = {};
        r[8] = {};
        if (call.callGuest(8, 0x1262b0, 0x1dd0664)) // LoadMDSFile
            return;
    L1dd0664:
        r[16] = r[2];
        r[6].ud[0] = 1;
        DC_MEMBER(FrameAttributes, renderByte, call.ram, r[17].uw[0]) = static_cast<uint8_t>(r[6].uw[0]);
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x120);
        r[7].ud[0] = 0x40;
        if (call.callGuest(8, 0x128b50, 0x1dd0684)) // CFrame::SetAttr
            return;
    L1dd0684:
        r[4] = r[16];
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x125ef0, 0x1dd0694)) // SetFrameAttr
            return;
    L1dd0694:
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = 0x1e1a450;
        r[5].ud[0] = 3;
        r[6] = r[16];
        r[7] = {};
        r[8] = {};
        if (call.callGuest(8, 0x143870, 0x1dd06b4)) // CMap::SetObject
            return;
    L1dd06b4:
        r[16] = r[2];
        DC_MEMBER(FVector3, x, call.ram, call.sp() + 0x200) = 0;
        DC_MEMBER(FVector3, y, call.ram, call.sp() + 0x204) = 0;
        DC_MEMBER(FVector3, z, call.ram, call.sp() + 0x208) = 0;
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x200);
        r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, setPositionVec, call.ram, DC_FIELD(CObjectFrame, vtable, call.ram, r[2].uw[0]) + 0x10));
        if (call.callGuest(8, r[25].uw[0], 0x1dd06dc))
            return;
    L1dd06dc:
        DC_MEMBER(FVector3, x, call.ram, call.sp() + 0x210) = 0;
        DC_MEMBER(FVector3, y, call.ram, call.sp() + 0x214) = 0;
        DC_MEMBER(FVector3, z, call.ram, call.sp() + 0x218) = 0;
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x210);
        r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, setRotationVec, call.ram, DC_FIELD(CObjectFrame, vtable, call.ram, r[16].uw[0]) + 0x2c));
        if (call.callGuest(8, r[25].uw[0], 0x1dd0700))
            return;
    L1dd0700:
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0a98;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dd0718)) // GetPackFile
            return;
    L1dd0718:
        r[4] = r[2];
        r[2].ud[0] = 0x1df0000;
        r[5].ud[0] = 0x1defeb0;
        r[6].ud[0] = 2;
        r[7] = {};
        r[8] = {};
        if (call.callGuest(8, 0x1262b0, 0x1dd0738)) // LoadMDSFile
            return;
    L1dd0738:
        r[16] = r[2];
        r[6].ud[0] = 1;
        DC_MEMBER(FrameAttributes, renderByte, call.ram, r[17].uw[0]) = static_cast<uint8_t>(r[6].uw[0]);
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x120);
        r[7].ud[0] = 0x40;
        if (call.callGuest(8, 0x128b50, 0x1dd0758)) // CFrame::SetAttr
            return;
    L1dd0758:
        r[4] = r[16];
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x125ef0, 0x1dd0768)) // SetFrameAttr
            return;
    L1dd0768:
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = 0x1e1a450;
        r[5].ud[0] = 4;
        r[6] = r[16];
        r[7] = {};
        r[8] = {};
        if (call.callGuest(8, 0x143870, 0x1dd0788)) // CMap::SetObject
            return;
    L1dd0788:
        r[16] = r[2];
        DC_MEMBER(FVector3, x, call.ram, call.sp() + 0x220) = 0;
        DC_MEMBER(FVector3, y, call.ram, call.sp() + 0x224) = 0;
        DC_MEMBER(FVector3, z, call.ram, call.sp() + 0x228) = 0;
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x220);
        r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, setPositionVec, call.ram, DC_FIELD(CObjectFrame, vtable, call.ram, r[2].uw[0]) + 0x10));
        if (call.callGuest(8, r[25].uw[0], 0x1dd07b0))
            return;
    L1dd07b0:
        DC_MEMBER(FVector3, x, call.ram, call.sp() + 0x230) = 0;
        DC_MEMBER(FVector3, y, call.ram, call.sp() + 0x234) = 0;
        DC_MEMBER(FVector3, z, call.ram, call.sp() + 0x238) = 0;
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x230);
        r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, setRotationVec, call.ram, DC_FIELD(CObjectFrame, vtable, call.ram, r[16].uw[0]) + 0x2c));
        if (call.callGuest(8, r[25].uw[0], 0x1dd07d4))
            return;
    L1dd07d4:
        r[1].ud[0] = 0x1e50000;
        pathDataBuffer(call.ram).used = 0;
        w.titleSceneSlot = 0xffffffff;
        r[3].ud[0] = sx(call.sp() + 0x248);
        r[2].ud[0] = dword(call, call.gpRelative(-0x7538));
        dword(call, r[3].uw[0]) = r[2].ud[0];
        r[16] = {};
        goto L1dd0894;
        for (;;)
        {
        L1dd07fc:
            r[2].ud[0] = 0x11b0;
            r[17].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
            r[2].ud[0] = 0x1e50000;
            r[4].ud[0] = sx(0x1e4c3f0u + r[17].uw[0]);
            r[5].ud[0] = sx(world().readBuffer);
            r[6].ud[0] = sx(DC_ELEMENT(TitleInitProcHFrame, packNames2, call.ram, ((r[16].uw[0] << 2) + call.sp()) + 0x248));
            r[2].ud[0] = 0x1e50000;
            r[7].ud[0] = 0x1e50ac0;
            r[8] = {};
            if (call.callGuest(8, 0x1397f0, 0x1dd0834)) // CCharacter::LoadPackData
                return;
        L1dd0834:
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
        L1dd0894:
            r[2].ud[0] = sd(r[16].ud[0]) < 2 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1dd07fc))
                return;
        }
        w.opObjCount = 0;
        w.opObjAnimeCount = 0;
        r[2].ud[0] = 0x1de0000;
        r[4].ud[0] = 0x1de0ab0;
        if (call.callGuest(8, 0x1db1400, 0x1dd08b8)) // OPAnalyz
            return;
    L1dd08b8:
        if (call.callGuest(8, 0x1db2930, 0x1dd08c0)) // OPMdsLoad
            return;
    L1dd08c0:
        call.close(0x250, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dcfef0, 0x1dcff10, 0x1dcff44, 0x1dcff60, 0x1dcff7c, 0x1dcff98, 0x1dcffb4, 0x1dcffd0,
                              0x1dcffec, 0x1dd0008, 0x1dd0020, 0x1dd0038, 0x1dd009c, 0x1dd00a8, 0x1dd00cc, 0x1dd0108,
                              0x1dd0130, 0x1dd0150, 0x1dd01a0, 0x1dd01c0, 0x1dd0210, 0x1dd0230, 0x1dd0280, 0x1dd02b0,
                              0x1dd02c0, 0x1dd02d0, 0x1dd02dc, 0x1dd02f4, 0x1dd0314, 0x1dd0338, 0x1dd0348, 0x1dd0364,
                              0x1dd038c, 0x1dd03b0, 0x1dd03c8, 0x1dd03e8, 0x1dd0408, 0x1dd0418, 0x1dd0438, 0x1dd0460,
                              0x1dd0484, 0x1dd049c, 0x1dd04bc, 0x1dd04dc, 0x1dd04ec, 0x1dd050c, 0x1dd0534, 0x1dd0558,
                              0x1dd0570, 0x1dd0590, 0x1dd05b0, 0x1dd05c0, 0x1dd05e0, 0x1dd0608, 0x1dd062c, 0x1dd0644,
                              0x1dd0664, 0x1dd0684, 0x1dd0694, 0x1dd06b4, 0x1dd06dc, 0x1dd0700, 0x1dd0718, 0x1dd0738,
                              0x1dd0758, 0x1dd0768, 0x1dd0788, 0x1dd07b0, 0x1dd07d4, 0x1dd0834, 0x1dd07fc, 0x1dd08b8,
                              0x1dd08c0);

    // void InitProcI(): the title's scene I set up: its objects (opObjCount, opObjAnimeCount), its slot
    // (titleSceneSlot), models and camera.
    DC_OVERLAY_ROUTINE(title, 0x1dd0ca0, "InitProcI__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1dd0cc0: goto L1dd0cc0;
        case 0x1dd0cfc: goto L1dd0cfc;
        case 0x1dd0d18: goto L1dd0d18;
        case 0x1dd0d34: goto L1dd0d34;
        case 0x1dd0d50: goto L1dd0d50;
        case 0x1dd0d6c: goto L1dd0d6c;
        case 0x1dd0d88: goto L1dd0d88;
        case 0x1dd0da0: goto L1dd0da0;
        case 0x1dd0db8: goto L1dd0db8;
        case 0x1dd0e28: goto L1dd0e28;
        case 0x1dd0e6c: goto L1dd0e6c;
        case 0x1dd0e78: goto L1dd0e78;
        case 0x1dd0ea0: goto L1dd0ea0;
        case 0x1dd0e34: goto L1dd0e34;
        case 0x1dd0f38: goto L1dd0f38;
        case 0x1dd0f58: goto L1dd0f58;
        case 0x1dd0f68: goto L1dd0f68;
        case 0x1dd0f78: goto L1dd0f78;
        case 0x1dd0f84: goto L1dd0f84;
        case 0x1dd0f9c: goto L1dd0f9c;
        case 0x1dd0fbc: goto L1dd0fbc;
        case 0x1dd0fe0: goto L1dd0fe0;
        case 0x1dd0ff0: goto L1dd0ff0;
        case 0x1dd100c: goto L1dd100c;
        case 0x1dd1034: goto L1dd1034;
        case 0x1dd1058: goto L1dd1058;
        case 0x1dd1070: goto L1dd1070;
        case 0x1dd1090: goto L1dd1090;
        case 0x1dd10b0: goto L1dd10b0;
        case 0x1dd10c0: goto L1dd10c0;
        case 0x1dd10e0: goto L1dd10e0;
        case 0x1dd1108: goto L1dd1108;
        case 0x1dd112c: goto L1dd112c;
        case 0x1dd1144: goto L1dd1144;
        case 0x1dd1164: goto L1dd1164;
        case 0x1dd1184: goto L1dd1184;
        case 0x1dd1194: goto L1dd1194;
        case 0x1dd11b4: goto L1dd11b4;
        case 0x1dd11dc: goto L1dd11dc;
        case 0x1dd1200: goto L1dd1200;
        case 0x1dd1218: goto L1dd1218;
        case 0x1dd1238: goto L1dd1238;
        case 0x1dd1258: goto L1dd1258;
        case 0x1dd1268: goto L1dd1268;
        case 0x1dd1288: goto L1dd1288;
        case 0x1dd12b0: goto L1dd12b0;
        case 0x1dd12d4: goto L1dd12d4;
        case 0x1dd12ec: goto L1dd12ec;
        case 0x1dd130c: goto L1dd130c;
        case 0x1dd132c: goto L1dd132c;
        case 0x1dd133c: goto L1dd133c;
        case 0x1dd135c: goto L1dd135c;
        case 0x1dd1384: goto L1dd1384;
        case 0x1dd13a8: goto L1dd13a8;
        case 0x1dd1410: goto L1dd1410;
        case 0x1dd13d8: goto L1dd13d8;
        case 0x1dd1494: goto L1dd1494;
        case 0x1dd149c: goto L1dd149c;
        default: break;
        }
        call.open(0x230, saves);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddb9d0;
        r[4].ud[0] = sx(call.sp() + 0x30);
        r[3].ud[0] = 7;
        for (;;)
        {
        L1dd0cc0:
            lq(call.ram, r[5].uw[0], &r[2]);
            r[5].ud[0] = sx(r[5].uw[0] + 0x10);
            r[3].ud[0] = sx(r[3].uw[0] - 0x1);
            sq(call.ram, r[4].uw[0], &r[2]);
            r[4].ud[0] = sx(r[4].uw[0] + 0x10);
            if (sd(r[3].ud[0]) <= 0)
                break;
            if (call.checkpoint(32, 0x1dd0cc0))
                return;
        }
        dword(call, r[4].uw[0]) = dword(call, r[5].uw[0]);
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0210;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dd0cfc)) // GetPackFile
            return;
    L1dd0cfc:
        DC_MEMBER(TitleInitProcIFrame, textures[3].name, call.ram, call.sp() + 0x54) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0b18;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dd0d18)) // GetPackFile
            return;
    L1dd0d18:
        DC_MEMBER(TitleInitProcIFrame, textures[4].name, call.ram, call.sp() + 0x60) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0b28;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dd0d34)) // GetPackFile
            return;
    L1dd0d34:
        DC_MEMBER(TitleInitProcIFrame, textures[5].name, call.ram, call.sp() + 0x6c) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0b38;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dd0d50)) // GetPackFile
            return;
    L1dd0d50:
        DC_MEMBER(TitleInitProcIFrame, textures[6].name, call.ram, call.sp() + 0x78) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0230;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dd0d6c)) // GetPackFile
            return;
    L1dd0d6c:
        DC_MEMBER(TitleInitProcIFrame, textures[7].name, call.ram, call.sp() + 0x84) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0b48;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dd0d88)) // GetPackFile
            return;
    L1dd0d88:
        DC_MEMBER(TitleInitProcIFrame, textures[8].name, call.ram, call.sp() + 0x90) = r[2].uw[0];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = 0x3fe0;
        if (call.callGuest(8, 0x130fc0, 0x1dd0da0)) // CTextureManager::Initialize
            return;
    L1dd0da0:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = sx(0xffffffff);
        r[6].ud[0] = sx(call.sp() + 0x30);
        if (call.callGuest(8, 0x133f20, 0x1dd0db8)) // CTextureManager::LoadTextureBlock
            return;
    L1dd0db8:
        r[1].ud[0] = 0x1e40000;
        titleCharaTex(call.ram).texSlot[0] = static_cast<uint8_t>(1);
        r[1].ud[0] = 0x1e40000;
        titleCharaTex(call.ram).texSlot[1] = static_cast<uint8_t>(2);
        r[1].ud[0] = 0x1e40000;
        titleCharaTex(call.ram).texSlot[2] = static_cast<uint8_t>(3);
        r[2].ud[0] = 0x1de0000;
        r[3].ud[0] = sx(call.sp() + 0x220);
        f[0] = sceneIPackNames(call.ram).name2;
        dword(call, r[3].uw[0]) = dword(call, 0x1ddba48u);
        DC_MEMBER(TitleInitProcIFrame, packNames[2], call.ram, r[3].uw[0] + 0x8) = f[0];
        r[1].ud[0] = 0x1e40000;
        charaDataBuffer(call.ram).used = 0;
        r[2].ud[0] = 0x1df0000;
        r[4].ud[0] = 0x1defee0;
        r[5].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[6].ud[0] = 0x1de0408;
        r[2].ud[0] = 0x1e40000;
        r[7].ud[0] = 0x1e3d020;
        r[8] = {};
        if (call.callGuest(8, 0x1397f0, 0x1dd0e28)) // CCharacter::LoadPackData
            return;
    L1dd0e28:
        r[16] = {};
        goto L1dd0eec;
        for (;;)
        {
        L1dd0e34:
            r[2].ud[0] = 0x11b0;
            r[17].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
            r[2].ud[0] = 0x1df0000;
            r[4].ud[0] = sx(0x1defee0u + r[17].uw[0]);
            r[5].ud[0] = sx(world().readBuffer);
            r[6].ud[0] = sx(DC_ELEMENT(TitleInitProcIFrame, packNames, call.ram, ((r[16].uw[0] << 2) + call.sp()) + 0x220));
            r[2].ud[0] = 0x1e40000;
            r[7].ud[0] = 0x1e3d020;
            r[8] = {};
            if (call.callGuest(8, 0x1397f0, 0x1dd0e6c)) // CCharacter::LoadPackData
                return;
        L1dd0e6c:
            r[4].ud[0] = sx(call.sp() + 0xb0);
            if (call.callGuest(8, 0x127d40, 0x1dd0e78)) // CFrameAttr::CFrameAttr
                return;
        L1dd0e78:
            DC_MEMBER(FrameAttributes, scissor, call.ram, call.sp() + 0xb8) = static_cast<uint8_t>(0);
            r[2].ud[0] = 0x1df0000;
            r[2].ud[0] = sx(0x1deff9cu + r[17].uw[0]);
            r[4].ud[0] = sx(DC_MEMBER(CCharacter, rootFrame, call.ram, r[2].uw[0]));
            r[5].ud[0] = sx(call.sp() + 0xb0);
            r[6].ud[0] = 1;
            r[7].ud[0] = 4;
            if (call.callGuest(8, 0x128b50, 0x1dd0ea0)) // CFrame::SetAttr
                return;
        L1dd0ea0:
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
        L1dd0eec:
            r[2].ud[0] = sd(r[16].ud[0]) < 3 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1dd0e34))
                return;
        }
        r[1].ud[0] = 0x1df0000;
        opChara(call.ram, 1).motionFrame = 0x41b80000;
        r[2].ud[0] = 0x1e40000;
        r[1].ud[0] = 0x1df0000;
        opChara(call.ram, 0).clothWind = 0x1e3ccc0;
        f[12] = 0x41a00000;
        f[13] = f[12];
        f[14] = f[12];
        r[2].ud[0] = 0x1df0000;
        r[4].ud[0] = 0x1df2240;
        if (call.callGuest(8, 0x139250, 0x1dd0f38)) // CCharacter::SetScale
            return;
    L1dd0f38:
        w.opObjCount = 0;
        w.opObjAnimeCount = 0;
        r[1].ud[0] = 0x1df0000;
        mapDataBuffer(call.ram).used = 0;
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = 0x1e1ba30;
        if (call.callGuest(8, 0x143aa0, 0x1dd0f58)) // CMap::Initialize
            return;
    L1dd0f58:
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = 0x1e1a450;
        if (call.callGuest(8, 0x143aa0, 0x1dd0f68)) // CMap::Initialize
            return;
    L1dd0f68:
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = 0x1e1af40;
        if (call.callGuest(8, 0x143aa0, 0x1dd0f78)) // CMap::Initialize
            return;
    L1dd0f78:
        r[4].ud[0] = sx(call.sp() + 0x110);
        if (call.callGuest(8, 0x127d40, 0x1dd0f84)) // CFrameAttr::CFrameAttr
            return;
    L1dd0f84:
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0b58;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dd0f9c)) // GetPackFile
            return;
    L1dd0f9c:
        r[4] = r[2];
        r[2].ud[0] = 0x1df0000;
        r[5].ud[0] = 0x1defeb0;
        r[6].ud[0] = 2;
        r[7] = {};
        r[8] = {};
        if (call.callGuest(8, 0x1262b0, 0x1dd0fbc)) // LoadMDSFile
            return;
    L1dd0fbc:
        r[16] = r[2];
        r[6].ud[0] = 1;
        r[17].ud[0] = sx(call.sp() + 0x11c);
        DC_MEMBER(FrameAttributes, renderByte, call.ram, r[17].uw[0]) = static_cast<uint8_t>(r[6].uw[0]);
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x110);
        r[7].ud[0] = 0x40;
        if (call.callGuest(8, 0x128b50, 0x1dd0fe0)) // CFrame::SetAttr
            return;
    L1dd0fe0:
        r[4] = r[16];
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x125ef0, 0x1dd0ff0)) // SetFrameAttr
            return;
    L1dd0ff0:
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = 0x1e1ba30;
        r[5] = r[16];
        r[6] = {};
        r[7] = {};
        if (call.callGuest(8, 0x1438f0, 0x1dd100c)) // CMap::SetObject
            return;
    L1dd100c:
        r[16] = r[2];
        DC_MEMBER(FVector3, x, call.ram, call.sp() + 0x180) = 0;
        DC_MEMBER(FVector3, y, call.ram, call.sp() + 0x184) = 0;
        DC_MEMBER(FVector3, z, call.ram, call.sp() + 0x188) = 0;
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x180);
        r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, setPositionVec, call.ram, DC_FIELD(CMapObject, vtable, call.ram, r[2].uw[0]) + 0x10));
        if (call.callGuest(8, r[25].uw[0], 0x1dd1034))
            return;
    L1dd1034:
        DC_MEMBER(FVector3, x, call.ram, call.sp() + 0x190) = 0;
        DC_MEMBER(FVector3, y, call.ram, call.sp() + 0x194) = 0;
        DC_MEMBER(FVector3, z, call.ram, call.sp() + 0x198) = 0;
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x190);
        r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, setRotationVec, call.ram, DC_FIELD(CMapObject, vtable, call.ram, r[16].uw[0]) + 0x2c));
        if (call.callGuest(8, r[25].uw[0], 0x1dd1058))
            return;
    L1dd1058:
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0b68;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dd1070)) // GetPackFile
            return;
    L1dd1070:
        r[4] = r[2];
        r[2].ud[0] = 0x1df0000;
        r[5].ud[0] = 0x1defeb0;
        r[6].ud[0] = 2;
        r[7] = {};
        r[8] = {};
        if (call.callGuest(8, 0x1262b0, 0x1dd1090)) // LoadMDSFile
            return;
    L1dd1090:
        r[16] = r[2];
        r[6].ud[0] = 1;
        DC_MEMBER(FrameAttributes, renderByte, call.ram, r[17].uw[0]) = static_cast<uint8_t>(r[6].uw[0]);
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x110);
        r[7].ud[0] = 0x40;
        if (call.callGuest(8, 0x128b50, 0x1dd10b0)) // CFrame::SetAttr
            return;
    L1dd10b0:
        r[4] = r[16];
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x125ef0, 0x1dd10c0)) // SetFrameAttr
            return;
    L1dd10c0:
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = 0x1e1a450;
        r[5] = {};
        r[6] = r[16];
        r[7] = {};
        r[8] = {};
        if (call.callGuest(8, 0x143870, 0x1dd10e0)) // CMap::SetObject
            return;
    L1dd10e0:
        r[16] = r[2];
        DC_MEMBER(FVector3, x, call.ram, call.sp() + 0x1a0) = 0;
        DC_MEMBER(FVector3, y, call.ram, call.sp() + 0x1a4) = 0;
        DC_MEMBER(FVector3, z, call.ram, call.sp() + 0x1a8) = 0;
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x1a0);
        r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, setPositionVec, call.ram, DC_FIELD(CObjectFrame, vtable, call.ram, r[2].uw[0]) + 0x10));
        if (call.callGuest(8, r[25].uw[0], 0x1dd1108))
            return;
    L1dd1108:
        DC_MEMBER(FVector3, x, call.ram, call.sp() + 0x1b0) = 0;
        DC_MEMBER(FVector3, y, call.ram, call.sp() + 0x1b4) = 0;
        DC_MEMBER(FVector3, z, call.ram, call.sp() + 0x1b8) = 0;
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x1b0);
        r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, setRotationVec, call.ram, DC_FIELD(CObjectFrame, vtable, call.ram, r[16].uw[0]) + 0x2c));
        if (call.callGuest(8, r[25].uw[0], 0x1dd112c))
            return;
    L1dd112c:
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0b78;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dd1144)) // GetPackFile
            return;
    L1dd1144:
        r[4] = r[2];
        r[2].ud[0] = 0x1df0000;
        r[5].ud[0] = 0x1defeb0;
        r[6].ud[0] = 2;
        r[7] = {};
        r[8] = {};
        if (call.callGuest(8, 0x1262b0, 0x1dd1164)) // LoadMDSFile
            return;
    L1dd1164:
        r[16] = r[2];
        r[6].ud[0] = 1;
        DC_MEMBER(FrameAttributes, renderByte, call.ram, r[17].uw[0]) = static_cast<uint8_t>(r[6].uw[0]);
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x110);
        r[7].ud[0] = 0x40;
        if (call.callGuest(8, 0x128b50, 0x1dd1184)) // CFrame::SetAttr
            return;
    L1dd1184:
        r[4] = r[16];
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x125ef0, 0x1dd1194)) // SetFrameAttr
            return;
    L1dd1194:
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = 0x1e1a450;
        r[5].ud[0] = 1;
        r[6] = r[16];
        r[7] = {};
        r[8] = {};
        if (call.callGuest(8, 0x143870, 0x1dd11b4)) // CMap::SetObject
            return;
    L1dd11b4:
        r[16] = r[2];
        DC_MEMBER(FVector3, x, call.ram, call.sp() + 0x1c0) = 0;
        DC_MEMBER(FVector3, y, call.ram, call.sp() + 0x1c4) = 0;
        DC_MEMBER(FVector3, z, call.ram, call.sp() + 0x1c8) = 0;
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x1c0);
        r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, setPositionVec, call.ram, DC_FIELD(CObjectFrame, vtable, call.ram, r[2].uw[0]) + 0x10));
        if (call.callGuest(8, r[25].uw[0], 0x1dd11dc))
            return;
    L1dd11dc:
        DC_MEMBER(FVector3, x, call.ram, call.sp() + 0x1d0) = 0;
        DC_MEMBER(FVector3, y, call.ram, call.sp() + 0x1d4) = 0;
        DC_MEMBER(FVector3, z, call.ram, call.sp() + 0x1d8) = 0;
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x1d0);
        r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, setRotationVec, call.ram, DC_FIELD(CObjectFrame, vtable, call.ram, r[16].uw[0]) + 0x2c));
        if (call.callGuest(8, r[25].uw[0], 0x1dd1200))
            return;
    L1dd1200:
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0b88;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dd1218)) // GetPackFile
            return;
    L1dd1218:
        r[4] = r[2];
        r[2].ud[0] = 0x1df0000;
        r[5].ud[0] = 0x1defeb0;
        r[6].ud[0] = 2;
        r[7] = {};
        r[8] = {};
        if (call.callGuest(8, 0x1262b0, 0x1dd1238)) // LoadMDSFile
            return;
    L1dd1238:
        r[16] = r[2];
        r[6].ud[0] = 1;
        DC_MEMBER(FrameAttributes, renderByte, call.ram, r[17].uw[0]) = static_cast<uint8_t>(r[6].uw[0]);
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x110);
        r[7].ud[0] = 0x40;
        if (call.callGuest(8, 0x128b50, 0x1dd1258)) // CFrame::SetAttr
            return;
    L1dd1258:
        r[4] = r[16];
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x125ef0, 0x1dd1268)) // SetFrameAttr
            return;
    L1dd1268:
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = 0x1e1a450;
        r[5].ud[0] = 2;
        r[6] = r[16];
        r[7] = {};
        r[8] = {};
        if (call.callGuest(8, 0x143870, 0x1dd1288)) // CMap::SetObject
            return;
    L1dd1288:
        r[16] = r[2];
        DC_MEMBER(FVector3, x, call.ram, call.sp() + 0x1e0) = 0;
        DC_MEMBER(FVector3, y, call.ram, call.sp() + 0x1e4) = 0;
        DC_MEMBER(FVector3, z, call.ram, call.sp() + 0x1e8) = 0;
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x1e0);
        r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, setPositionVec, call.ram, DC_FIELD(CObjectFrame, vtable, call.ram, r[2].uw[0]) + 0x10));
        if (call.callGuest(8, r[25].uw[0], 0x1dd12b0))
            return;
    L1dd12b0:
        DC_MEMBER(FVector3, x, call.ram, call.sp() + 0x1f0) = 0;
        DC_MEMBER(FVector3, y, call.ram, call.sp() + 0x1f4) = 0;
        DC_MEMBER(FVector3, z, call.ram, call.sp() + 0x1f8) = 0;
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x1f0);
        r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, setRotationVec, call.ram, DC_FIELD(CObjectFrame, vtable, call.ram, r[16].uw[0]) + 0x2c));
        if (call.callGuest(8, r[25].uw[0], 0x1dd12d4))
            return;
    L1dd12d4:
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0b98;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dd12ec)) // GetPackFile
            return;
    L1dd12ec:
        r[4] = r[2];
        r[2].ud[0] = 0x1df0000;
        r[5].ud[0] = 0x1defeb0;
        r[6].ud[0] = 2;
        r[7] = {};
        r[8] = {};
        if (call.callGuest(8, 0x1262b0, 0x1dd130c)) // LoadMDSFile
            return;
    L1dd130c:
        r[16] = r[2];
        r[6].ud[0] = 1;
        DC_MEMBER(FrameAttributes, renderByte, call.ram, r[17].uw[0]) = static_cast<uint8_t>(r[6].uw[0]);
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x110);
        r[7].ud[0] = 0x40;
        if (call.callGuest(8, 0x128b50, 0x1dd132c)) // CFrame::SetAttr
            return;
    L1dd132c:
        r[4] = r[16];
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x125ef0, 0x1dd133c)) // SetFrameAttr
            return;
    L1dd133c:
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = 0x1e1af40;
        r[5] = {};
        r[6] = r[16];
        r[7] = {};
        r[8] = {};
        if (call.callGuest(8, 0x143870, 0x1dd135c)) // CMap::SetObject
            return;
    L1dd135c:
        r[16] = r[2];
        DC_MEMBER(FVector3, x, call.ram, call.sp() + 0x200) = 0;
        DC_MEMBER(FVector3, y, call.ram, call.sp() + 0x204) = 0;
        DC_MEMBER(FVector3, z, call.ram, call.sp() + 0x208) = 0;
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x200);
        r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, setPositionVec, call.ram, DC_FIELD(CObjectFrame, vtable, call.ram, r[2].uw[0]) + 0x10));
        if (call.callGuest(8, r[25].uw[0], 0x1dd1384))
            return;
    L1dd1384:
        DC_MEMBER(FVector3, x, call.ram, call.sp() + 0x210) = 0;
        DC_MEMBER(FVector3, y, call.ram, call.sp() + 0x214) = 0;
        DC_MEMBER(FVector3, z, call.ram, call.sp() + 0x218) = 0;
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x210);
        r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, setRotationVec, call.ram, DC_FIELD(CObjectFrame, vtable, call.ram, r[16].uw[0]) + 0x2c));
        if (call.callGuest(8, r[25].uw[0], 0x1dd13a8))
            return;
    L1dd13a8:
        r[1].ud[0] = 0x1e50000;
        pathDataBuffer(call.ram).used = 0;
        w.titleSceneSlot = 0xffffffff;
        r[2].ud[0] = 0x1de0000;
        r[2].ud[0] = 0x1ddba60;
        r[3].ud[0] = sx(call.sp() + 0x170);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        r[16] = {};
        goto L1dd1470;
        for (;;)
        {
        L1dd13d8:
            r[2].ud[0] = 0x11b0;
            r[17].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
            r[2].ud[0] = 0x1e50000;
            r[4].ud[0] = sx(0x1e4c3f0u + r[17].uw[0]);
            r[5].ud[0] = sx(world().readBuffer);
            r[6].ud[0] = sx(DC_ELEMENT(TitleInitProcIFrame, packNames2, call.ram, ((r[16].uw[0] << 2) + call.sp()) + 0x170));
            r[2].ud[0] = 0x1e50000;
            r[7].ud[0] = 0x1e50ac0;
            r[8] = {};
            if (call.callGuest(8, 0x1397f0, 0x1dd1410)) // CCharacter::LoadPackData
                return;
        L1dd1410:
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
        L1dd1470:
            r[2].ud[0] = sd(r[16].ud[0]) < 2 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1dd13d8))
                return;
        }
        w.opObjCount = 0;
        w.opObjAnimeCount = 0;
        r[2].ud[0] = 0x1de0000;
        r[4].ud[0] = 0x1de0bb0;
        if (call.callGuest(8, 0x1db1400, 0x1dd1494)) // OPAnalyz
            return;
    L1dd1494:
        if (call.callGuest(8, 0x1db2930, 0x1dd149c)) // OPMdsLoad
            return;
    L1dd149c:
        call.close(0x230, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dd0ca0, 0x1dd0cc0, 0x1dd0cfc, 0x1dd0d18, 0x1dd0d34, 0x1dd0d50, 0x1dd0d6c, 0x1dd0d88,
                              0x1dd0da0, 0x1dd0db8, 0x1dd0e28, 0x1dd0e6c, 0x1dd0e78, 0x1dd0ea0, 0x1dd0e34, 0x1dd0f38,
                              0x1dd0f58, 0x1dd0f68, 0x1dd0f78, 0x1dd0f84, 0x1dd0f9c, 0x1dd0fbc, 0x1dd0fe0, 0x1dd0ff0,
                              0x1dd100c, 0x1dd1034, 0x1dd1058, 0x1dd1070, 0x1dd1090, 0x1dd10b0, 0x1dd10c0, 0x1dd10e0,
                              0x1dd1108, 0x1dd112c, 0x1dd1144, 0x1dd1164, 0x1dd1184, 0x1dd1194, 0x1dd11b4, 0x1dd11dc,
                              0x1dd1200, 0x1dd1218, 0x1dd1238, 0x1dd1258, 0x1dd1268, 0x1dd1288, 0x1dd12b0, 0x1dd12d4,
                              0x1dd12ec, 0x1dd130c, 0x1dd132c, 0x1dd133c, 0x1dd135c, 0x1dd1384, 0x1dd13a8, 0x1dd1410,
                              0x1dd13d8, 0x1dd1494, 0x1dd149c);

    // void DrawProcE(): the title's scene E drawn.
    DC_OVERLAY_ROUTINE(title, 0x1dcebe0, "DrawProcE__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {18, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1dcec0c: goto L1dcec0c;
        case 0x1dcec1c: goto L1dcec1c;
        case 0x1dcec7c: goto L1dcec7c;
        case 0x1dcec94: goto L1dcec94;
        case 0x1dcecb0: goto L1dcecb0;
        case 0x1dcecbc: goto L1dcecbc;
        case 0x1dced14: goto L1dced14;
        case 0x1dced20: goto L1dced20;
        case 0x1dcecc8: goto L1dcecc8;
        case 0x1dced3c: goto L1dced3c;
        case 0x1dced98: goto L1dced98;
        case 0x1dcedbc: goto L1dcedbc;
        case 0x1dcedc8: goto L1dcedc8;
        case 0x1dcedd8: goto L1dcedd8;
        case 0x1dcede4: goto L1dcede4;
        case 0x1dced48: goto L1dced48;
        default: break;
        }
        call.open(0x50, saves);
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = 0;
        r[6].ud[0] = 0xa;
        if (call.callGuest(8, 0x133070, 0x1dcec0c)) // CTextureManager::ReloadTexture
            return;
    L1dcec0c:
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = 0x1e1ba30;
        if (call.callGuest(8, 0x1439c0, 0x1dcec1c)) // CMap::Draw
            return;
    L1dcec1c:
        r[1].ud[0] = 0x1e30000;
        r[3].ud[0] = sx(titleScript(call.ram).step);
        r[2].ud[0] = 0xa;
        if (r[3].ud[0] == r[2].ud[0])
        {
            r[3].ud[0] = sx(w.titleSceneSlot);
            r[2].ud[0] = 0x11b0;
            r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
            r[2].ud[0] = 0x1e50000;
            r[2].ud[0] = sx(0x1e4c6e0u + r[3].uw[0]);
            f[1] = DC_MEMBER(CCharacter, motionFrame, call.ram, r[2].uw[0]);
            r[2].ud[0] = 0x428c0000;
            f[0] = r[2].uw[0];
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L1dcec7c;
            }
            r[2].ud[0] = 0x1df0000;
            r[4].ud[0] = 0x1defee0;
            r[5].ud[0] = 3;
            if (call.callGuest(8, 0x138080, 0x1dcec7c)) // CCharacter::TexAnimeOn
                return;
        }
    L1dcec7c:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = 0;
        r[6].ud[0] = 0x17;
        if (call.callGuest(8, 0x133070, 0x1dcec94)) // CTextureManager::ReloadTexture
            return;
    L1dcec94:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0488;
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x1dcecb0)) // CTextureManager::GetTexture
            return;
    L1dcecb0:
        r[4].ud[0] = DC_FIELD(CTexture, tex0, call.ram, r[2].uw[0]);
        if (call.callGuest(8, 0x1308a0, 0x1dcecbc)) // MGBeginDrawShadow
            return;
    L1dcecbc:
        r[16] = {};
        goto L1dced24;
        for (;;)
        {
        L1dcecc8:
            r[3].ud[0] = sx(((((r[16].uw[0] << 1) + r[16].uw[0]) << 2) + r[16].uw[0]) << 2);
            r[2].ud[0] = 0x1e30000;
            r[2].ud[0] = sx(0x1e2e9f0u + r[3].uw[0]);
            r[2].ud[0] = DC_MEMBER(CScriptActor, on, call.ram, r[2].uw[0]);
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = 0x11b0;
                r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
                r[2].ud[0] = 0x1df0000;
                r[2].ud[0] = 0x1defee0;
                r[17].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[4] = r[17];
                if (call.callGuest(8, 0x138c90, 0x1dced14)) // CCharacter::ShadowStep
                    return;
            L1dced14:
                r[4] = r[17];
                if (call.callGuest(8, 0x139700, 0x1dced20)) // CCharacter::DrawShadow
                    return;
            }
        L1dced20:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1dced24:
            r[2].ud[0] = sd(r[16].ud[0]) < 9 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1dcecc8))
                return;
        }
        r[4].ud[0] = 0x34;
        if (call.callGuest(8, 0x130b30, 0x1dced3c)) // MGEndDrawShadow
            return;
    L1dced3c:
        r[16] = {};
        goto L1dcede8;
        for (;;)
        {
        L1dced48:
            r[4].ud[0] = sx(((((r[16].uw[0] << 1) + r[16].uw[0]) << 2) + r[16].uw[0]) << 2);
            r[3].ud[0] = 0x1e30000;
            r[3].ud[0] = sx(0x1e2e9f0u + r[4].uw[0]);
            r[3].ud[0] = DC_MEMBER(CScriptActor, on, call.ram, r[3].uw[0]);
            if (r[3].ud[0] != 0)
            {
                r[2].ud[0] = 0x1e40000;
                r[17].ud[0] = sx(0x1e3d010u + r[16].uw[0]);
                r[6].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_ELEMENT(CharaTexLoad, texSlot, call.ram, r[17].uw[0])));
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                r[5].ud[0] = 0;
                if (call.callGuest(8, 0x133070, 0x1dced98)) // CTextureManager::ReloadTexture
                    return;
            L1dced98:
                r[2].ud[0] = 0x11b0;
                r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
                r[2].ud[0] = 0x1df0000;
                r[2].ud[0] = 0x1defee0;
                r[18].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[5].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[17].uw[0])));
                r[4] = r[18];
                if (call.callGuest(8, 0x138050, 0x1dcedbc)) // CCharacter::TextureAnime
                    return;
            L1dcedbc:
                r[4] = r[18];
                if (call.callGuest(8, 0x138530, 0x1dcedc8)) // CCharacter::Step
                    return;
            L1dcedc8:
                r[4] = r[18];
                r[5] = {};
                if (call.callGuest(8, 0x138e50, 0x1dcedd8)) // CCharacter::ClothStep
                    return;
            L1dcedd8:
                r[4] = r[18];
                if (call.callGuest(8, 0x139310, 0x1dcede4)) // CCharacter::Draw
                    return;
            }
        L1dcede4:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1dcede8:
            r[3].ud[0] = sd(r[16].ud[0]) < 9 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1dced48))
                return;
        }
        call.close(0x50, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dcebe0, 0x1dcec0c, 0x1dcec1c, 0x1dcec7c, 0x1dcec94, 0x1dcecb0, 0x1dcecbc, 0x1dced14,
                              0x1dced20, 0x1dcecc8, 0x1dced3c, 0x1dced98, 0x1dcedbc, 0x1dcedc8, 0x1dcedd8, 0x1dcede4,
                              0x1dced48);

    // WaterProcess(): it calls MGGetFBuffTex, CTextureManager::GetTexture, MGMoveImage, MGSetGsZBUF,
    // CFrame::SetPosition, rand, fptodp, dpmul and others.
    DC_OVERLAY_ROUTINE(title, 0x1dcb020, "WaterProcess__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1dcb038: goto L1dcb038;
        case 0x1dcb06c: goto L1dcb06c;
        case 0x1dcb094: goto L1dcb094;
        case 0x1dcb0c0: goto L1dcb0c0;
        case 0x1dcb0f8: goto L1dcb0f8;
        case 0x1dcb100: goto L1dcb100;
        case 0x1dcb114: goto L1dcb114;
        case 0x1dcb128: goto L1dcb128;
        case 0x1dcb13c: goto L1dcb13c;
        case 0x1dcb14c: goto L1dcb14c;
        case 0x1dcb160: goto L1dcb160;
        case 0x1dcb16c: goto L1dcb16c;
        case 0x1dcb188: goto L1dcb188;
        case 0x1dcb1a4: goto L1dcb1a4;
        case 0x1dcb1bc: goto L1dcb1bc;
        case 0x1dcb1c4: goto L1dcb1c4;
        case 0x1dcb1f8: goto L1dcb1f8;
        case 0x1dcb204: goto L1dcb204;
        case 0x1dcb238: goto L1dcb238;
        case 0x1dcb258: goto L1dcb258;
        case 0x1dcb268: goto L1dcb268;
        case 0x1dcb270: goto L1dcb270;
        case 0x1dcb290: goto L1dcb290;
        case 0x1dcb29c: goto L1dcb29c;
        default: break;
        }
        call.open(0x70, saves);
        r[4].ud[0] = sx(call.sp() + 0x58);
        if (call.callGuest(8, 0x12f130, 0x1dcb038)) // MGGetFBuffTex
            return;
    L1dcb038:
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x20) = 0;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x24) = 0;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x28) = 0x280;
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x2c) = 0xe0;
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddffa0;
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x1dcb06c)) // CTextureManager::GetTexture
            return;
    L1dcb06c:
        r[6].ud[0] = sx(call.sp() + 0x60);
        r[2].ud[0] = DC_FIELD(CTexture, tex0, call.ram, r[2].uw[0]);
        DC_FIELD(GsTex0Reg, value, call.ram, r[6].uw[0]) = r[2].ud[0];
        r[4].ud[0] = sx(call.sp() + 0x58);
        r[5].ud[0] = sx(call.sp() + 0x20);
        r[7] = {};
        r[8] = {};
        r[9] = {};
        if (call.callGuest(8, 0x12f210, 0x1dcb094)) // MGMoveImage
            return;
    L1dcb094:
        r[4].ud[0] = sx(call.sp() + 0x68);
        DC_FIELD(GsZbufReg, value, call.ram, r[4].uw[0]) = dword(call, call.gpRelative(-0x7410));
        r[5].ud[0] = DC_MEMBER(GsZbufFields, mask, call.ram, call.sp() + 0x6c);
        r[3].ud[0] = 0 + 0x1;
        r[2].ud[0] = (r[5].ud[0] & sx(0xfffffffe)) | r[3].ud[0];
        DC_MEMBER(GsZbufFields, mask, call.ram, call.sp() + 0x6c) = static_cast<uint8_t>(r[2].uw[0]);
        if (call.callGuest(8, 0x12eec0, 0x1dcb0c0)) // MGSetGsZBUF
            return;
    L1dcb0c0:
        r[1].ud[0] = 0x1e30000;
        r[3].ud[0] = sx(titleScript(call.ram).act);
        r[2].ud[0] = 1;
        if (r[3].ud[0] == r[2].ud[0])
        {
            r[2].ud[0] = 0x1de0000;
            r[2].ud[0] = 0x1ddb180;
            r[5].ud[0] = sx(call.sp() + 0x30);
            lq(call.ram, r[2].uw[0], &r[2]);
            sq(call.ram, r[5].uw[0], &r[2]);
            r[2].ud[0] = 0x1e40000;
            r[4].ud[0] = 0x1e3cda0;
            if (call.callGuest(8, 0x127ee0, 0x1dcb0f8)) // CFrame::SetPosition
                return;
        L1dcb0f8:
            if (call.callGuest(8, 0x1046f8, 0x1dcb100)) // rand
                return;
        L1dcb100:
            f[0] = r[2].uw[0];
            f[12] = bozo::ps2f::fromInt(f[0]);
            if (call.callGuest(8, 0x111240, 0x1dcb114)) // fptodp
                return;
        L1dcb114:
            r[3].ud[0] = 0x40120000;
            r[4].ud[0] = r[3].ud[0] << 32;
            r[5] = r[2];
            if (call.callGuest(8, 0x10fe78, 0x1dcb128)) // dpmul
                return;
        L1dcb128:
            r[16] = r[2];
            r[2].ud[0] = 0x7fff0000;
            r[4].ud[0] = r[2].ud[0] | 0xffff;
            if (call.callGuest(8, 0x1103f0, 0x1dcb13c)) // litodp
                return;
        L1dcb13c:
            r[4] = r[16];
            r[5] = r[2];
            if (call.callGuest(8, 0x110120, 0x1dcb14c)) // dpdiv
                return;
        L1dcb14c:
            r[3].ud[0] = 0x3fe00000;
            r[4].ud[0] = r[3].ud[0] << 32;
            r[5] = r[2];
            if (call.callGuest(8, 0x10fdb8, 0x1dcb160)) // dpadd
                return;
        L1dcb160:
            r[4] = r[2];
            if (call.callGuest(8, 0x110648, 0x1dcb16c)) // dptofp
                return;
        L1dcb16c:
            r[2].ud[0] = 0x1e40000;
            r[4].ud[0] = 0x1e3ccf0;
            r[5].ud[0] = 0xc;
            r[6].ud[0] = 4;
            f[12] = f[0];
            if (call.callGuest(8, 0x161370, 0x1dcb188)) // CWater::Shake
                return;
        L1dcb188:
        }
        else
        {
            r[2].ud[0] = 0x1e30000;
            r[4].ud[0] = 0x1e2e680;
            r[5].ud[0] = sx(call.sp() + 0x40);
            if (call.callGuest(8, 0x1246a0, 0x1dcb1a4)) // CCamera::GetRef
                return;
        L1dcb1a4:
            word(call, call.sp() + 0x44) = 0;
            r[2].ud[0] = 0x1e40000;
            r[4].ud[0] = 0x1e3cda0;
            r[5].ud[0] = sx(call.sp() + 0x40);
            if (call.callGuest(8, 0x127ee0, 0x1dcb1bc)) // CFrame::SetPosition
                return;
        L1dcb1bc:
            if (call.callGuest(8, 0x1046f8, 0x1dcb1c4)) // rand
                return;
        L1dcb1c4:
            f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
            f[1] = bozo::fmul(call.ctx, 0x42000000u, f[1]);
            r[2].ud[0] = 0x4f000000;
            f[0] = r[2].uw[0];
            f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
            if (call.callGuest(8, 0x1110b0, 0x1dcb1f8)) // fptosi
                return;
        L1dcb1f8:
            r[16] = r[2];
            if (call.callGuest(8, 0x1046f8, 0x1dcb204)) // rand
                return;
        L1dcb204:
            f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
            f[1] = bozo::fmul(call.ctx, 0x42000000u, f[1]);
            r[2].ud[0] = 0x4f000000;
            f[0] = r[2].uw[0];
            f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
            if (call.callGuest(8, 0x1110b0, 0x1dcb238)) // fptosi
                return;
        L1dcb238:
            r[3].ud[0] = 0xffffffffbf000000ull;
            f[12] = r[3].uw[0];
            r[3].ud[0] = 0x1e40000;
            r[4].ud[0] = 0x1e3ccf0;
            r[5] = r[16];
            r[6] = r[2];
            if (call.callGuest(8, 0x161370, 0x1dcb258)) // CWater::Shake
                return;
        }
    L1dcb258:
        r[2].ud[0] = 0x1e40000;
        r[4].ud[0] = 0x1e3ccf0;
        if (call.callGuest(8, 0x1611d0, 0x1dcb268)) // CWater::Hamon
            return;
    L1dcb268:
        if (call.callGuest(8, 0x12e280, 0x1dcb270)) // GetVif1Packet
            return;
    L1dcb270:
        r[3].ud[0] = 0x1e40000;
        r[4].ud[0] = 0x1e3ccf0;
        r[3].ud[0] = 0x1c70000;
        r[5].ud[0] = 0x1c75520;
        r[6] = r[2];
        r[7] = {};
        if (call.callGuest(8, 0x160f20, 0x1dcb290)) // CWater::DrawVu1
            return;
    L1dcb290:
        r[4].ud[0] = sx(call.gpRelative(-0x7410));
        if (call.callGuest(8, 0x12eec0, 0x1dcb29c)) // MGSetGsZBUF
            return;
    L1dcb29c:
    out:
        call.close(0x70, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dcb020, 0x1dcb038, 0x1dcb06c, 0x1dcb094, 0x1dcb0c0, 0x1dcb0f8, 0x1dcb100, 0x1dcb114,
                              0x1dcb128, 0x1dcb13c, 0x1dcb14c, 0x1dcb160, 0x1dcb16c, 0x1dcb188, 0x1dcb1a4, 0x1dcb1bc,
                              0x1dcb1c4, 0x1dcb1f8, 0x1dcb204, 0x1dcb238, 0x1dcb258, 0x1dcb268, 0x1dcb270, 0x1dcb290,
                              0x1dcb29c);

    // DrawProcD(): it calls CTextureManager::ReloadTexture, CMap::Draw, CTextureManager::GetTexture, MGBeginDrawShadow,
    // CCharacter::ShadowStep, CCharacter::DrawShadow, MGEndDrawShadow, CCharacter::TextureAnime and others.
    DC_OVERLAY_ROUTINE(title, 0x1dce480, "DrawProcD__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {18, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1dce4ac: goto L1dce4ac;
        case 0x1dce4bc: goto L1dce4bc;
        case 0x1dce4cc: goto L1dce4cc;
        case 0x1dce4e4: goto L1dce4e4;
        case 0x1dce500: goto L1dce500;
        case 0x1dce50c: goto L1dce50c;
        case 0x1dce564: goto L1dce564;
        case 0x1dce570: goto L1dce570;
        case 0x1dce518: goto L1dce518;
        case 0x1dce58c: goto L1dce58c;
        case 0x1dce5e8: goto L1dce5e8;
        case 0x1dce60c: goto L1dce60c;
        case 0x1dce618: goto L1dce618;
        case 0x1dce628: goto L1dce628;
        case 0x1dce634: goto L1dce634;
        case 0x1dce598: goto L1dce598;
        case 0x1dce65c: goto L1dce65c;
        case 0x1dce67c: goto L1dce67c;
        default: break;
        }
        call.open(0x60, saves);
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = 0;
        r[6].ud[0] = 0xa;
        if (call.callGuest(8, 0x133070, 0x1dce4ac)) // CTextureManager::ReloadTexture
            return;
    L1dce4ac:
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = 0x1e1ba30;
        if (call.callGuest(8, 0x1439c0, 0x1dce4bc)) // CMap::Draw
            return;
    L1dce4bc:
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = 0x1e1a450;
        if (call.callGuest(8, 0x1439c0, 0x1dce4cc)) // CMap::Draw
            return;
    L1dce4cc:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = 0;
        r[6].ud[0] = 0x17;
        if (call.callGuest(8, 0x133070, 0x1dce4e4)) // CTextureManager::ReloadTexture
            return;
    L1dce4e4:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0488;
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x1dce500)) // CTextureManager::GetTexture
            return;
    L1dce500:
        r[4].ud[0] = DC_FIELD(CTexture, tex0, call.ram, r[2].uw[0]);
        if (call.callGuest(8, 0x1308a0, 0x1dce50c)) // MGBeginDrawShadow
            return;
    L1dce50c:
        r[16] = {};
        goto L1dce574;
        for (;;)
        {
        L1dce518:
            r[3].ud[0] = sx(((((r[16].uw[0] << 1) + r[16].uw[0]) << 2) + r[16].uw[0]) << 2);
            r[2].ud[0] = 0x1e30000;
            r[2].ud[0] = sx(0x1e2e9f0u + r[3].uw[0]);
            r[2].ud[0] = DC_MEMBER(CScriptActor, on, call.ram, r[2].uw[0]);
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = 0x11b0;
                r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
                r[2].ud[0] = 0x1df0000;
                r[2].ud[0] = 0x1defee0;
                r[17].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[4] = r[17];
                if (call.callGuest(8, 0x138c90, 0x1dce564)) // CCharacter::ShadowStep
                    return;
            L1dce564:
                r[4] = r[17];
                if (call.callGuest(8, 0x139700, 0x1dce570)) // CCharacter::DrawShadow
                    return;
            }
        L1dce570:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1dce574:
            r[2].ud[0] = sd(r[16].ud[0]) < 9 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1dce518))
                return;
        }
        r[4].ud[0] = 0x34;
        if (call.callGuest(8, 0x130b30, 0x1dce58c)) // MGEndDrawShadow
            return;
    L1dce58c:
        r[16] = {};
        goto L1dce638;
        for (;;)
        {
        L1dce598:
            r[3].ud[0] = sx(((((r[16].uw[0] << 1) + r[16].uw[0]) << 2) + r[16].uw[0]) << 2);
            r[2].ud[0] = 0x1e30000;
            r[2].ud[0] = sx(0x1e2e9f0u + r[3].uw[0]);
            r[2].ud[0] = DC_MEMBER(CScriptActor, on, call.ram, r[2].uw[0]);
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = 0x1e40000;
                r[17].ud[0] = sx(0x1e3d010u + r[16].uw[0]);
                r[6].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_ELEMENT(CharaTexLoad, texSlot, call.ram, r[17].uw[0])));
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                r[5].ud[0] = 0;
                if (call.callGuest(8, 0x133070, 0x1dce5e8)) // CTextureManager::ReloadTexture
                    return;
            L1dce5e8:
                r[2].ud[0] = 0x11b0;
                r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
                r[2].ud[0] = 0x1df0000;
                r[2].ud[0] = 0x1defee0;
                r[18].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[5].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[17].uw[0])));
                r[4] = r[18];
                if (call.callGuest(8, 0x138050, 0x1dce60c)) // CCharacter::TextureAnime
                    return;
            L1dce60c:
                r[4] = r[18];
                if (call.callGuest(8, 0x138530, 0x1dce618)) // CCharacter::Step
                    return;
            L1dce618:
                r[4] = r[18];
                r[5] = {};
                if (call.callGuest(8, 0x138e50, 0x1dce628)) // CCharacter::ClothStep
                    return;
            L1dce628:
                r[4] = r[18];
                if (call.callGuest(8, 0x139310, 0x1dce634)) // CCharacter::Draw
                    return;
            }
        L1dce634:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1dce638:
            r[2].ud[0] = sd(r[16].ud[0]) < 9 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1dce598))
                return;
        }
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = 0;
        r[6].ud[0] = 0x16;
        if (call.callGuest(8, 0x133070, 0x1dce65c)) // CTextureManager::ReloadTexture
            return;
    L1dce65c:
        r[4].ud[0] = sx(call.sp() + 0x58);
        r[2].ud[0] = dword(call, call.gpRelative(-0x7558));
        dword(call, r[4].uw[0]) = r[2].ud[0];
        r[5].ud[0] = 2;
        r[6].ud[0] = 0x20;
        r[7] = {};
        if (call.callGuest(8, 0x1652c0, 0x1dce67c)) // DepthOfField
            return;
    L1dce67c:
    out:
        call.close(0x60, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dce480, 0x1dce4ac, 0x1dce4bc, 0x1dce4cc, 0x1dce4e4, 0x1dce500, 0x1dce50c, 0x1dce564,
                              0x1dce570, 0x1dce518, 0x1dce58c, 0x1dce5e8, 0x1dce60c, 0x1dce618, 0x1dce628, 0x1dce634,
                              0x1dce598, 0x1dce65c, 0x1dce67c);

    // DrawProcF(): it calls CTextureManager::ReloadTexture, CMap::Draw, CCharacter::Step, CCharacter::Draw,
    // CTextureManager::GetTexture, MGBeginDrawShadow, CCharacter::ShadowStep, CCharacter::DrawShadow and others.
    DC_OVERLAY_ROUTINE(title, 0x1dcf4a0, "DrawProcF__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {18, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1dcf4cc: goto L1dcf4cc;
        case 0x1dcf4dc: goto L1dcf4dc;
        case 0x1dcf4ec: goto L1dcf4ec;
        case 0x1dcf518: goto L1dcf518;
        case 0x1dcf528: goto L1dcf528;
        case 0x1dcf538: goto L1dcf538;
        case 0x1dcf550: goto L1dcf550;
        case 0x1dcf56c: goto L1dcf56c;
        case 0x1dcf578: goto L1dcf578;
        case 0x1dcf5dc: goto L1dcf5dc;
        case 0x1dcf5e8: goto L1dcf5e8;
        case 0x1dcf584: goto L1dcf584;
        case 0x1dcf604: goto L1dcf604;
        case 0x1dcf66c: goto L1dcf66c;
        case 0x1dcf690: goto L1dcf690;
        case 0x1dcf69c: goto L1dcf69c;
        case 0x1dcf6ac: goto L1dcf6ac;
        case 0x1dcf6b8: goto L1dcf6b8;
        case 0x1dcf610: goto L1dcf610;
        case 0x1dcf6e0: goto L1dcf6e0;
        case 0x1dcf700: goto L1dcf700;
        default: break;
        }
        call.open(0x60, saves);
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = 0;
        r[6].ud[0] = 0xa;
        if (call.callGuest(8, 0x133070, 0x1dcf4cc)) // CTextureManager::ReloadTexture
            return;
    L1dcf4cc:
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = 0x1e1ba30;
        if (call.callGuest(8, 0x1439c0, 0x1dcf4dc)) // CMap::Draw
            return;
    L1dcf4dc:
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = 0x1e1a450;
        if (call.callGuest(8, 0x1439c0, 0x1dcf4ec)) // CMap::Draw
            return;
    L1dcf4ec:
        r[1].ud[0] = 0x1e30000;
        r[2].ud[0] = titleScript(call.ram).actors[5].on;
        if (r[2].ud[0] != 0)
        {
            r[1].ud[0] = 0x1e40000;
            r[6].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(titleCharaTex(call.ram).texSlot[5]));
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[5].ud[0] = 0;
            if (call.callGuest(8, 0x133070, 0x1dcf518)) // CTextureManager::ReloadTexture
                return;
        L1dcf518:
            r[2].ud[0] = 0x1df0000;
            r[4].ud[0] = 0x1df5750;
            if (call.callGuest(8, 0x138530, 0x1dcf528)) // CCharacter::Step
                return;
        L1dcf528:
            r[2].ud[0] = 0x1df0000;
            r[4].ud[0] = 0x1df5750;
            if (call.callGuest(8, 0x139310, 0x1dcf538)) // CCharacter::Draw
                return;
        }
    L1dcf538:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = 0;
        r[6].ud[0] = 0x17;
        if (call.callGuest(8, 0x133070, 0x1dcf550)) // CTextureManager::ReloadTexture
            return;
    L1dcf550:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0488;
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x1dcf56c)) // CTextureManager::GetTexture
            return;
    L1dcf56c:
        r[4].ud[0] = DC_FIELD(CTexture, tex0, call.ram, r[2].uw[0]);
        if (call.callGuest(8, 0x1308a0, 0x1dcf578)) // MGBeginDrawShadow
            return;
    L1dcf578:
        r[16] = {};
        goto L1dcf5ec;
        for (;;)
        {
        L1dcf584:
            r[2].ud[0] = 5;
            if (r[16].ud[0] != r[2].ud[0])
            {
                r[3].ud[0] = sx(((((r[16].uw[0] << 1) + r[16].uw[0]) << 2) + r[16].uw[0]) << 2);
                r[2].ud[0] = 0x1e30000;
                r[2].ud[0] = sx(0x1e2e9f0u + r[3].uw[0]);
                r[2].ud[0] = DC_MEMBER(CScriptActor, on, call.ram, r[2].uw[0]);
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = 0x11b0;
                    r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
                    r[2].ud[0] = 0x1df0000;
                    r[2].ud[0] = 0x1defee0;
                    r[17].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[4] = r[17];
                    if (call.callGuest(8, 0x138c90, 0x1dcf5dc)) // CCharacter::ShadowStep
                        return;
                L1dcf5dc:
                    r[4] = r[17];
                    if (call.callGuest(8, 0x139700, 0x1dcf5e8)) // CCharacter::DrawShadow
                        return;
                }
            }
        L1dcf5e8:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1dcf5ec:
            r[2].ud[0] = sd(r[16].ud[0]) < 9 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1dcf584))
                return;
        }
        r[4].ud[0] = 0x34;
        if (call.callGuest(8, 0x130b30, 0x1dcf604)) // MGEndDrawShadow
            return;
    L1dcf604:
        r[16] = {};
        goto L1dcf6bc;
        for (;;)
        {
        L1dcf610:
            r[3].ud[0] = sx(((((r[16].uw[0] << 1) + r[16].uw[0]) << 2) + r[16].uw[0]) << 2);
            r[2].ud[0] = 0x1e30000;
            r[2].ud[0] = sx(0x1e2e9f0u + r[3].uw[0]);
            r[2].ud[0] = DC_MEMBER(CScriptActor, on, call.ram, r[2].uw[0]);
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = 5;
                if (r[16].ud[0] != r[2].ud[0])
                {
                    r[2].ud[0] = 0x1e40000;
                    r[17].ud[0] = sx(0x1e3d010u + r[16].uw[0]);
                    r[6].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_ELEMENT(CharaTexLoad, texSlot, call.ram, r[17].uw[0])));
                    r[2].ud[0] = 0x1c70000;
                    r[4].ud[0] = 0x1c75870;
                    r[5].ud[0] = 0;
                    if (call.callGuest(8, 0x133070, 0x1dcf66c)) // CTextureManager::ReloadTexture
                        return;
                L1dcf66c:
                    r[2].ud[0] = 0x11b0;
                    r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
                    r[2].ud[0] = 0x1df0000;
                    r[2].ud[0] = 0x1defee0;
                    r[18].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[5].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[17].uw[0])));
                    r[4] = r[18];
                    if (call.callGuest(8, 0x138050, 0x1dcf690)) // CCharacter::TextureAnime
                        return;
                L1dcf690:
                    r[4] = r[18];
                    if (call.callGuest(8, 0x138530, 0x1dcf69c)) // CCharacter::Step
                        return;
                L1dcf69c:
                    r[4] = r[18];
                    r[5] = {};
                    if (call.callGuest(8, 0x138e50, 0x1dcf6ac)) // CCharacter::ClothStep
                        return;
                L1dcf6ac:
                    r[4] = r[18];
                    if (call.callGuest(8, 0x139310, 0x1dcf6b8)) // CCharacter::Draw
                        return;
                }
            }
        L1dcf6b8:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1dcf6bc:
            r[2].ud[0] = sd(r[16].ud[0]) < 9 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1dcf610))
                return;
        }
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = 0;
        r[6].ud[0] = 0x16;
        if (call.callGuest(8, 0x133070, 0x1dcf6e0)) // CTextureManager::ReloadTexture
            return;
    L1dcf6e0:
        r[4].ud[0] = sx(call.sp() + 0x58);
        r[2].ud[0] = dword(call, call.gpRelative(-0x7548));
        dword(call, r[4].uw[0]) = r[2].ud[0];
        r[5].ud[0] = 2;
        r[6].ud[0] = 0x20;
        r[7] = {};
        if (call.callGuest(8, 0x1652c0, 0x1dcf700)) // DepthOfField
            return;
    L1dcf700:
    out:
        call.close(0x60, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dcf4a0, 0x1dcf4cc, 0x1dcf4dc, 0x1dcf4ec, 0x1dcf518, 0x1dcf528, 0x1dcf538, 0x1dcf550,
                              0x1dcf56c, 0x1dcf578, 0x1dcf5dc, 0x1dcf5e8, 0x1dcf584, 0x1dcf604, 0x1dcf66c, 0x1dcf690,
                              0x1dcf69c, 0x1dcf6ac, 0x1dcf6b8, 0x1dcf610, 0x1dcf6e0, 0x1dcf700);

    // DrawProcG(): it calls CTextureManager::ReloadTexture, CMap::Draw, CTextureManager::GetTexture, MGBeginDrawShadow,
    // CCharacter::ShadowStep, CCharacter::DrawShadow, MGEndDrawShadow, CCharacter::Step and others.
    DC_OVERLAY_ROUTINE(title, 0x1dcfcf0, "DrawProcG__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1dcfd18: goto L1dcfd18;
        case 0x1dcfd28: goto L1dcfd28;
        case 0x1dcfd38: goto L1dcfd38;
        case 0x1dcfd50: goto L1dcfd50;
        case 0x1dcfd6c: goto L1dcfd6c;
        case 0x1dcfd78: goto L1dcfd78;
        case 0x1dcfdd0: goto L1dcfdd0;
        case 0x1dcfddc: goto L1dcfddc;
        case 0x1dcfd84: goto L1dcfd84;
        case 0x1dcfdf8: goto L1dcfdf8;
        case 0x1dcfe54: goto L1dcfe54;
        case 0x1dcfe74: goto L1dcfe74;
        case 0x1dcfe84: goto L1dcfe84;
        case 0x1dcfe90: goto L1dcfe90;
        case 0x1dcfe04: goto L1dcfe04;
        case 0x1dcfeb8: goto L1dcfeb8;
        case 0x1dcfed8: goto L1dcfed8;
        default: break;
        }
        call.open(0x50, saves);
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = 0;
        r[6].ud[0] = 0xa;
        if (call.callGuest(8, 0x133070, 0x1dcfd18)) // CTextureManager::ReloadTexture
            return;
    L1dcfd18:
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = 0x1e1ba30;
        if (call.callGuest(8, 0x1439c0, 0x1dcfd28)) // CMap::Draw
            return;
    L1dcfd28:
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = 0x1e1a450;
        if (call.callGuest(8, 0x1439c0, 0x1dcfd38)) // CMap::Draw
            return;
    L1dcfd38:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = 0;
        r[6].ud[0] = 0x17;
        if (call.callGuest(8, 0x133070, 0x1dcfd50)) // CTextureManager::ReloadTexture
            return;
    L1dcfd50:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0488;
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x1dcfd6c)) // CTextureManager::GetTexture
            return;
    L1dcfd6c:
        r[4].ud[0] = DC_FIELD(CTexture, tex0, call.ram, r[2].uw[0]);
        if (call.callGuest(8, 0x1308a0, 0x1dcfd78)) // MGBeginDrawShadow
            return;
    L1dcfd78:
        r[16] = {};
        goto L1dcfde0;
        for (;;)
        {
        L1dcfd84:
            r[3].ud[0] = sx(((((r[16].uw[0] << 1) + r[16].uw[0]) << 2) + r[16].uw[0]) << 2);
            r[2].ud[0] = 0x1e30000;
            r[2].ud[0] = sx(0x1e2e9f0u + r[3].uw[0]);
            r[2].ud[0] = DC_MEMBER(CScriptActor, on, call.ram, r[2].uw[0]);
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = 0x11b0;
                r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
                r[2].ud[0] = 0x1df0000;
                r[2].ud[0] = 0x1defee0;
                r[17].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[4] = r[17];
                if (call.callGuest(8, 0x138c90, 0x1dcfdd0)) // CCharacter::ShadowStep
                    return;
            L1dcfdd0:
                r[4] = r[17];
                if (call.callGuest(8, 0x139700, 0x1dcfddc)) // CCharacter::DrawShadow
                    return;
            }
        L1dcfddc:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1dcfde0:
            r[2].ud[0] = sd(r[16].ud[0]) < 9 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1dcfd84))
                return;
        }
        r[4].ud[0] = 0x34;
        if (call.callGuest(8, 0x130b30, 0x1dcfdf8)) // MGEndDrawShadow
            return;
    L1dcfdf8:
        r[16] = {};
        goto L1dcfe94;
        for (;;)
        {
        L1dcfe04:
            r[3].ud[0] = sx(((((r[16].uw[0] << 1) + r[16].uw[0]) << 2) + r[16].uw[0]) << 2);
            r[2].ud[0] = 0x1e30000;
            r[2].ud[0] = sx(0x1e2e9f0u + r[3].uw[0]);
            r[2].ud[0] = DC_MEMBER(CScriptActor, on, call.ram, r[2].uw[0]);
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = 0x1e40000;
                r[2].ud[0] = sx(0x1e3d010u + r[16].uw[0]);
                r[6].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_ELEMENT(CharaTexLoad, texSlot, call.ram, r[2].uw[0])));
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                r[5].ud[0] = 0;
                if (call.callGuest(8, 0x133070, 0x1dcfe54)) // CTextureManager::ReloadTexture
                    return;
            L1dcfe54:
                r[2].ud[0] = 0x11b0;
                r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
                r[2].ud[0] = 0x1df0000;
                r[2].ud[0] = 0x1defee0;
                r[17].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[4] = r[17];
                if (call.callGuest(8, 0x138530, 0x1dcfe74)) // CCharacter::Step
                    return;
            L1dcfe74:
                r[4] = r[17];
                r[5] = {};
                if (call.callGuest(8, 0x138e50, 0x1dcfe84)) // CCharacter::ClothStep
                    return;
            L1dcfe84:
                r[4] = r[17];
                if (call.callGuest(8, 0x139310, 0x1dcfe90)) // CCharacter::Draw
                    return;
            }
        L1dcfe90:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1dcfe94:
            r[2].ud[0] = sd(r[16].ud[0]) < 9 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1dcfe04))
                return;
        }
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = 0;
        r[6].ud[0] = 0x16;
        if (call.callGuest(8, 0x133070, 0x1dcfeb8)) // CTextureManager::ReloadTexture
            return;
    L1dcfeb8:
        r[4].ud[0] = sx(call.sp() + 0x48);
        r[2].ud[0] = dword(call, call.gpRelative(-0x7540));
        dword(call, r[4].uw[0]) = r[2].ud[0];
        r[5].ud[0] = 2;
        r[6].ud[0] = 0x20;
        r[7] = {};
        if (call.callGuest(8, 0x1652c0, 0x1dcfed8)) // DepthOfField
            return;
    L1dcfed8:
    out:
        call.close(0x50, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dcfcf0, 0x1dcfd18, 0x1dcfd28, 0x1dcfd38, 0x1dcfd50, 0x1dcfd6c, 0x1dcfd78, 0x1dcfdd0,
                              0x1dcfddc, 0x1dcfd84, 0x1dcfdf8, 0x1dcfe54, 0x1dcfe74, 0x1dcfe84, 0x1dcfe90, 0x1dcfe04,
                              0x1dcfeb8, 0x1dcfed8);
}
