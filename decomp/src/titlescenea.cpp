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
#include "dc/decomp/routine.h"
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
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint64_t sbyte(uint8_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(v))); }

        constexpr uint32_t kTextures = 0x1c75870, kReloadTexture = 0x133070, kRand = 0x1046f8, kSePlay = 0x15a6b0,
                           kMode = 0x1e2e9c0, kLight = 0x251bc0, kSetPLight = 0x12dc20, kSetAmbient = 0x12dd00,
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
            r[25].ud[0] = sx(word(call, r[16].uw[0] + 0xa0));
            r[25].ud[0] = sx(word(call, r[25].uw[0] + slot));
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
    copy:
        bozo::load128(call.ram, call.ctx, call.rt, r[5].uw[0], &r[2]);
        r[5].ud[0] = sx(r[5].uw[0] + 0x10);
        r[3].ud[0] = sx(r[3].uw[0] - 1);
        bozo::store128(call.ram, call.ctx, call.rt, r[4].uw[0], &r[2]);
        r[4].ud[0] = sx(r[4].uw[0] + 0x10);
        if (sd(r[3].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x1dcbdb0))
                return;
            goto copy;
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
        if (r[2].ud[0] != 0)
            goto storm;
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
        if (r[1].ud[0] == 0)
            goto storm;
        if (thunder(sx(r[2].uw[0] + 0x43), 0x1dcbe90))
            return;
    storm:
        r[1].ud[0] = 0x1e30000;
        r[2].ud[0] = sx(word(call, kMode));
        if (r[2].ud[0] != 0)
            goto lights;
        r[3].ud[0] = sx(gpWord(call, -0x6440));
        r[2].ud[0] = 0x11b0;
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
        r[2].ud[0] = 0x1e50000;
        r[2].ud[0] = sx(0x1e4c6e0 + r[3].uw[0]);
        f[1] = word(call, r[2].uw[0]);
        r[2].ud[0] = 0x41a00000;
        f[0] = 0x41a00000; // 20.0f
        {
            const bool le = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(le);
            if (le)
                goto lights;
        }
        r[2].ud[0] = sx(w.titleThunderOnce);
        if (r[2].ud[0] != 0)
            goto lights;
        r[2].ud[0] = 1;
        w.titleThunderOnce = 1;
        r[2].ud[0] = 0xfe;
        w.titleBright = 0xfe;
        r[2].ud[0] = 4;
        w.titleFlash = 4;
        if (thunder(0x4a, 0x1dcbf10))
            return;
    lights:
        r[3] = {};
        goto lightsTest;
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
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dcbf1c))
                return;
            goto light;
        }
        r[1].ud[0] = 0x1e30000;
        r[3].ud[0] = sx(word(call, kMode));
        r[2].ud[0] = 2;
        if (r[3].ud[0] != r[2].ud[0])
            goto characters;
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
    characters:
        r[16] = {};
        goto charactersTest;
    character:
        r[3].ud[0] = sx(r[16].uw[0] * 52);
        r[2].ud[0] = 0x1e30000;
        r[2].ud[0] = sx(0x1e2e9f0 + r[3].uw[0]);
        r[2].ud[0] = byte(call, r[2].uw[0]);
        if (r[2].ud[0] == 0)
            goto characterNext;
        r[2].ud[0] = 0x1e40000;
        r[2].ud[0] = sx(0x1e3d010 + r[16].uw[0]);
        if (reload(static_cast<uint32_t>(sbyte(byte(call, r[2].uw[0]))), 0x1dcc118))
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
    characterNext:
        r[16].ud[0] = sx(r[16].uw[0] + 1);
    charactersTest:
        r[2].ud[0] = sd(r[16].ud[0]) < 9 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dcc0c8))
                return;
            goto character;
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
            goto flashed;
        }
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
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = 0x41200000;
        f[0] = 0x41200000; // 10.0f
        f[0] = bozo::fdiv(call.ctx, f[1], f[0]);
        r[4].ud[0] = sx(gpWord(call, -0x674c));
        r[3].ud[0] = sx(r[4].uw[0] * 0x90);
        r[2].ud[0] = 0x1e20000;
        r[2].ud[0] = sx(0x1e1c4d0 + r[3].uw[0]);
        word(call, r[2].uw[0]) = f[0];
        r[3].ud[0] = sx(r[4].uw[0] - 1);
        r[3].ud[0] = sx(r[3].uw[0] * 0x90);
        r[2].ud[0] = sx(0x1e1c520);
        r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        if (call.callGuest(8, 0x1661e0, 0x1dcc2b8)) // ObjAnimePlay
            return;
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
        bozo::load128(call.ram, call.ctx, call.rt, r[2].uw[0], &r[2]);
        bozo::store128(call.ram, call.ctx, call.rt, r[4].uw[0], &r[2]);
        if (call.callGuest(8, kSetAmbient, 0x1dcc2e8)) // MGSetAmbient
            return;
    ambient:
        r[5].ud[0] = sx(call.sp() + 0x128);
        r[2].ud[0] = *Ptr<uint64_t>{call.ram, call.gpRelative(-0x7408)};
        *Ptr<uint64_t>{call.ram, r[5].uw[0]} = r[2].ud[0];
        r[6] = {};
        // The sceGsAlpha's first byte: A 0, B 2, C 0, D 1.
        for (const auto [mask, bits] : {std::pair<uint64_t, uint64_t>{0xfffffffffffffffcull, 0},
                                        {0xfffffffffffffff3ull, 8}, {0xffffffffffffffcfull, 0},
                                        {0xffffffffffffff3full, 0x40}})
        {
            r[4].ud[0] = byte(call, call.sp() + 0x128);
            r[3].ud[0] = bits;
            r[2].ud[0] = (r[4].ud[0] & mask) | bits;
            byte(call, call.sp() + 0x128) = static_cast<uint8_t>(r[2].uw[0]);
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
        r[3].ud[0] = sx(gpWord(call, -0x6440));
        r[2].ud[0] = 0x11b0;
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
        r[2].ud[0] = 0x1e50000;
        r[2].ud[0] = sx(0x1e4c4ac + r[3].uw[0]);
        r[2].ud[0] = sx(word(call, r[2].uw[0]));
        gpWord(call, -0x6450) = r[2].uw[0];
        r[2].ud[0] = sx(gpWord(call, -0x6450));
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
    fire:
        r[3].ud[0] = sx(r[16].uw[0] << 4);
        r[2].ud[0] = 0x1e20000;
        r[2].ud[0] = sx(0x1e1d728 + r[3].uw[0]);
        f[3] = word(call, r[2].uw[0]);
        r[2].ud[0] = 0x1e20000;
        r[2].ud[0] = sx(0x1e1d724 + r[3].uw[0]);
        f[2] = word(call, r[2].uw[0]);
        r[2].ud[0] = 0x1e20000;
        r[2].ud[0] = sx(0x1e1d720 + r[3].uw[0]);
        f[0] = word(call, r[2].uw[0]);
        r[2].ud[0] = 0x41200000;
        f[1] = 0x41200000; // 10.0f
        r[1].ud[0] = 0x1e30000;
        word(call, kFire + 0x20) = bozo::fmul(call.ctx, f[1], f[0]);
        word(call, kFire + 0x24) = bozo::fmul(call.ctx, f[1], f[2]);
        f[0] = bozo::fmul(call.ctx, f[1], f[3]);
        word(call, kFire + 0x28) = f[0];
        r[2].ud[0] = 0x3f800000;
        word(call, kFire + 0x2c) = 0x3f800000; // 1.0f
        r[3].ud[0] = sx(r[16].uw[0] << 2);
        r[2].ud[0] = 0x1e20000;
        r[2].ud[0] = sx(0x1e1dd20);
        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = 0x41700000;
        f[13] = 0x41700000; // 15.0f
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = sx(kFire);
        r[5].ud[0] = 1;
        r[6] = r[5];
        r[7].ud[0] = sx(0x1e2e680);
        r[8].ud[0] = sx(call.sp() + 0x110);
        f[12] = word(call, r[3].uw[0]);
        r[9].ud[0] = 0xf;
        if (call.callGuest(8, 0x161ac0, 0x1dcc4f0)) // CFireOmni::DrawFire
            return;
    fireNext:
        r[16].ud[0] = sx(r[16].uw[0] + 1);
    firesTest:
        r[2].ud[0] = sx(gpWord(call, -0x6748));
        r[2].ud[0] = sd(r[16].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dcc43c))
                return;
            goto fire;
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
}
