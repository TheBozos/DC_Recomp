// The map's small effects (smoke, water spray, ripples: CEffectGroup particles a map's script or parts emit), and the
// frame counter that paces them. The counter and the three effects' textures left guest RAM for the native world
// (world.h: effect...), so the routines that read or write them are here, written register by register and resumable
// at each of their calls. The particles (CEffectParam, CEffectGroup) stay the original's.
#include "dc/decomp/ps2float.h"
#include "dc/decomp/functions.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"
#include "dc/decomp/world.h"

#include "bozo/recomp.h"
#include "bozo/runtime_api.h"

#include <cstdint>
#include <cstring>
#include <initializer_list>

namespace dc::game
{
    using namespace decomp;

    namespace
    {
        constexpr uint32_t kCopyVector = 0x121830, kRand = 0x1046f8, kInitialize = 0x164770, kEnter = 0x164980;
        constexpr uint32_t kGetTexture = 0x1312d0, kTextures = 0x1c75870;
        constexpr uint32_t kTwo31 = 0x4f000000, kHalf = 0x3f000000, kOne = 0x3f800000, kTen = 0x41200000;
        constexpr uint32_t kThirty = 0x41f00000;

        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint64_t get(int32_t v) { return sx(static_cast<uint32_t>(v)); }
        int32_t as(uint32_t v) { return static_cast<int32_t>(v); }
        uint32_t constant(const Call &call, int16_t gp) { return word(call, call.gpRelative(gp)); }

        // `n % every` as div leaves it (hi, lo), a zero divisor breaking (break 7) at `pc`; the remainder.
        uint64_t remainder(const Call &call, uint32_t n, int divisor, uint32_t pc)
        {
            bozo::div(call.ctx->hi, call.ctx->lo, n, call.ctx->r[divisor].uw[0]);
            if (call.ctx->r[divisor].ud[0] == 0)
            {
                call.ctx->pc = pc;
                bozo_break(call.ram, call.ctx, call.rt, 7);
            }
            return call.ctx->hi;
        }

        // The particle's texture window (CEffectParam + 0xC0: u, v, w, h) from four words built at sp + at, the quad
        // moved through v0 as the original moves it (s0 the window).
        void window(const Call &call, uint32_t offset, uint32_t u, uint32_t v, uint32_t w, uint32_t h)
        {
            auto &r = call.ctx->r;
            const uint32_t q = call.sp() + offset;
            word(call, q) = u, word(call, q + 4) = v, word(call, q + 8) = w, word(call, q + 0xc) = h;
            std::memcpy(&r[2], at(call.ram, q, 16), 16);
            std::memcpy(at(call.ram, r[16].uw[0], 16), &r[2], 16);
        }
    }

    // void EffectMacroStep(float *pos): the effects' origin copied (0x266920), the frame counted, and the three
    // textures found (GetTexture(name, -1)).
    DC_ROUTINE(0x164b30, "EffectMacroStep__FPf", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        static constexpr uint32_t kName[3] = {0x29a108, 0x29a110, 0x29a118}, kSite[3] = {0x164b74, 0x164b94, 0x164bb4};
        int32_t World::*const kTexture[3] = {&World::effectSmokeTex, &World::effectSprayTex, &World::effectHamonTex};
        int i = 0;
        switch (call.from)
        {
        case 0x164b4c: goto copied;
        case 0x164b74: i = 0; goto found;
        case 0x164b94: i = 1; goto found;
        case 0x164bb4: i = 2; goto found;
        default: break;
        }
        call.open(0x10, saves);
        r[5] = r[4];
        r[2].ud[0] = 0x260000;
        r[4].ud[0] = sx(0x266920);
        if (call.callGuest(8, kCopyVector, 0x164b4c))
            return;
    copied:
        r[2].ud[0] = sx(static_cast<uint32_t>(w.effectFrame) + 1);
        w.effectFrame = as(r[2].uw[0]);
        for (; i < 3; ++i)
        {
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = sx(kTextures);
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = sx(kName[i]);
            r[6].ud[0] = sx(0xffffffffu);
            if (call.callGuest(8, kGetTexture, kSite[i])) // CTextureManager::GetTexture
                return;
        found:
            w.*kTexture[i] = as(r[2].uw[0]);
        }
        call.close(0x10, saves);
    }
    DC_RESUMES(0x164b30, 0x164b4c, 0x164b74, 0x164b94, 0x164bb4);

    namespace
    {
        // A rand() as the effects scale it: f1 = fromInt(rand) (into f0 then f1), as at each call's return.
        uint32_t randFloat(const Call &call) { return bozo::ps2f::fromInt(call.ctx->r[2].uw[0]); }
        // rand() % m (m a power of two) as the compiler computes it: r3 = v0 & (m - 1), minus m when v0 < 0 and it is
        // not 0.
        void modulo(const Call &call, uint32_t m)
        {
            auto &r = call.ctx->r;
            r[3].ud[0] = r[2].ud[0] & (m - 1);
            if (sd(r[2].ud[0]) < 0 && r[3].ud[0] != 0)
                r[3].ud[0] = sx(r[3].uw[0] - m);
        }
        // f0 = f1 * k / 2^31 (k a gp constant), as the smoke's spread: f0 bits, f1 = k * rand, f0 = 2^31, f0 = f1 / f0.
        uint32_t spread(const Call &call, int16_t k)
        {
            auto &fu = call.ctx->fu;
            auto &r = call.ctx->r;
            fu[0] = r[2].uw[0];
            fu[1] = bozo::ps2f::fromInt(fu[0]);
            fu[0] = constant(call, k);
            fu[1] = bozo::fmul(call.ctx, fu[0], fu[1]);
            r[2].ud[0] = kTwo31;
            fu[0] = kTwo31;
            fu[0] = bozo::fdiv(call.ctx, fu[1], fu[0]);
            return fu[0];
        }
        // f0 = k / (30 + rand * 20 / 2^31), as the smoke's life: rand * 5 * 4 as ints, then floats.
        uint32_t life(const Call &call, int16_t k)
        {
            auto &fu = call.ctx->fu;
            auto &r = call.ctx->r;
            r[3].ud[0] = sx(r[2].uw[0] << 2);
            fu[0] = (r[3].uw[0] + r[2].uw[0]) << 2;
            fu[1] = bozo::ps2f::fromInt(fu[0]);
            r[2].ud[0] = kTwo31;
            fu[0] = kTwo31;
            fu[1] = bozo::fdiv(call.ctx, fu[1], fu[0]);
            r[2].ud[0] = kThirty;
            fu[0] = kThirty;
            fu[1] = bozo::fadd(call.ctx, fu[0], fu[1]);
            fu[0] = constant(call, k);
            fu[0] = bozo::fdiv(call.ctx, fu[0], fu[1]);
            return fu[0];
        }
    }

    // void EffectSmoke(CEffectGroup *group, float *pos, float size, int every): every `every` frames, a smoke puff
    // (CEffectParam at sp + 0x50, kind 0x78) at pos, raised and scaled, half of them drifting (a random speed and
    // life on x and z), with the smoke texture's random quarter (64 x 64 of 128 x 128) and size by size. s2 pos,
    // s1 group, s0 the window (sp + 0x110); f20 size.
    DC_FUNCTION(0x164bd0, "EffectSmoke__FP12CEffectGroupPffi", void, EffectSmoke, (int group, int pos, Float size, int every))
    {
        Frame<0x170> frame;
        World &w = world();
        if (w.effectFrame % every)
            return;
        Member(CEffectParam, texH, frame + 0x11c) = 0;
        Member(CEffectParam, texW, frame + 0x118) = 0;
        Member(CEffectParam, texV, frame + 0x114) = 0;
        int n = frame + 0x110;
        Member(CEffectParam, texU, uint32_t(n)) = 0;
        CEffectParam_Initialize(frame + 0x50);
        sceVu0CopyVector(frame + 0x70, pos);
        int rand2 = rand();
        int i = rand2 & 1;
        if (rand2 < 0 && i)
            i -= 2;
        if (i)
        {
            Member(CEffectParam, swayFlags, frame + 0x54) = 1;
            Float f = Float(rand());
            Member(CEffectParam, waveAmpX, frame + 0xa0) = (asFloat(*Pointer<uint32_t>(0x2a1a80)) * f / 2.1474836e+09f).bits;
            int rand3 = rand();
            Member(CEffectParam, waveFreqX, frame + 0xb0) = (asFloat(*Pointer<uint32_t>(0x2a18a0)) / (30.0f + Float(rand3 * 20) / 2.1474836e+09f)).bits;
            Float f2 = Float(rand());
            Member(CEffectParam, waveAmpZ, frame + 0xa8) = (asFloat(*Pointer<uint32_t>(0x2a1a80)) * f2 / 2.1474836e+09f).bits;
            int rand4 = rand();
            Member(CEffectParam, waveFreqZ, frame + 0xb8) = (asFloat(*Pointer<uint32_t>(0x2a18a0)) / (30.0f + Float(rand4 * 20) / 2.1474836e+09f)).bits;
        }
        Member(CEffectParam, fadeMode, frame + 0x100) = 2;
        Member(CEffectParam, blend, frame + 0x104) = 1;
        Member(CEffectParam, alpha, frame + 0x108) = *Pointer<uint32_t>(0x2a1870);
        int n2 = frame + 0x80;
        sceVu0ScaleVector(n2, n2, asFloat(*Pointer<uint32_t>(0x2a19c4)));
        Float f3 = Float(rand());
        Float f4 = asFloat(*Pointer<uint32_t>(0x2a1a8c));
        Member(FVector, y, frame + 0x84) = (asFloat(Member(FVector, y, frame + 0x84)) + (f4 + f4 * f3 / 2.1474836e+09f)).bits;
        Float f5 = asFloat(*Pointer<uint32_t>(0x2a1b20));
        Member(CEffectParam, scaleVelX, frame + 0xd0) = f5.bits;
        Member(CEffectParam, scaleVelY, frame + 0xd4) = f5.bits;
        Member(CEffectParam, sizeX, frame + 0xc0) = size.bits;
        Member(CEffectParam, sizeY, frame + 0xc4) = size.bits;
        Pointer<CEffectParam>(frame + 0x50)->life = 120;
        Member(CEffectParam, texture, frame + 0x10c) = w.effectSmokeTex;
        int rand5 = rand();
        int i2 = rand5 & 3;
        if (rand5 < 0 && i2)
            i2 -= 4;
        if (i2 == 3)
        {
            *Pointer<uint32_t>(frame + 0x160) = 64;
            *Pointer<uint32_t>(frame + 0x164) = 64;
            *Pointer<uint32_t>(frame + 0x168) = 64;
            *Pointer<uint32_t>(frame + 0x16c) = 64;
            *Pointer<Quad>(n) = *Pointer<Quad>(frame + 0x160);
        }
        else if (i2 == 2)
        {
            *Pointer<uint32_t>(frame + 0x150) = 0;
            *Pointer<uint32_t>(frame + 0x154) = 64;
            *Pointer<uint32_t>(frame + 0x158) = 64;
            *Pointer<uint32_t>(frame + 0x15c) = 64;
            *Pointer<Quad>(n) = *Pointer<Quad>(frame + 0x150);
        }
        else if (i2 == 1)
        {
            *Pointer<uint32_t>(frame + 0x140) = 64;
            *Pointer<uint32_t>(frame + 0x144) = 0;
            *Pointer<uint32_t>(frame + 0x148) = 64;
            *Pointer<uint32_t>(frame + 0x14c) = 64;
            *Pointer<Quad>(n) = *Pointer<Quad>(frame + 0x140);
        }
        else if (!i2)
        {
            *Pointer<uint32_t>(frame + 0x130) = 0;
            *Pointer<uint32_t>(frame + 0x134) = 0;
            *Pointer<uint32_t>(frame + 0x138) = 64;
            *Pointer<uint32_t>(frame + 0x13c) = 64;
            *Pointer<Quad>(n) = *Pointer<Quad>(frame + 0x130);
        }
        Member(CEffectParam, width, frame + 0x58) = Float(10.0f).bits;
        Member(CEffectParam, height, frame + 0x5c) = Float(10.0f).bits;
        CEffectGroup_EnterEffect(group, frame + 0x50);
    }

    // void EffectWaterSpray(CEffectGroup *group, float *pos, float *dir, int every, int phase): every `every` frames
    // (counted from phase), a drop (kind 0x28) at pos, thrown along dir with a random spread and lift, with the spray
    // texture's top-left 64 x 64. s3 group, s2 pos, s1 dir, s0 the window (sp + 0x120); f20/f21 the spread on x/z,
    // f22/f23 the speed's x/y.
    DC_FUNCTION(0x164f20, "EffectWaterSpray__FP12CEffectGroupPfPfii", void, EffectWaterSpray, (int group, int pos, int dir, int every, int phase))
    {
        Frame<0x150> frame;
        World &w = world();
        if (!((w.effectFrame + phase) % every))
        {
            Member(CEffectParam, texH, frame + 0x12c) = 0;
            Member(CEffectParam, texW, frame + 0x128) = 0;
            Member(CEffectParam, texV, frame + 0x124) = 0;
            int n = frame + 0x120;
            Member(CEffectParam, texU, uint32_t(n)) = 0;
            CEffectParam_Initialize(frame + 0x60);
            sceVu0CopyVector(frame + 0x80, pos);
            uint32_t n2 = dir;
            Member(CEffectParam, fadeMode, frame + 0x110) = 2;
            Member(CEffectParam, blend, frame + 0x114) = 1;
            Member(CEffectParam, alpha, frame + 0x118) = Float(0.5f).bits;
            Float f = asFloat(*Pointer<uint32_t>(0x2a1a8c));
            Float f2 = f * asFloat(*Pointer<uint32_t>(n2));
            Float f3 = f * asFloat(*Pointer<uint32_t>(n2 + 8));
            int rand2 = rand();
            uint32_t n3 = dir;
            Float f4 = asFloat(*Pointer<uint32_t>(n3 + 4));
            Float f5 = asFloat(*Pointer<uint32_t>(0x2a1870)) * f4 * (1.0f + Float(rand2) / 2.1474836e+09f);
            Float f6 = f5 + 0.5f * (asFloat(*Pointer<uint32_t>(n3)) + asFloat(*Pointer<uint32_t>(n3 + 8)));
            Float f7 = f4 + f5;
            Member(CEffectParam, velX, frame + 0x90) = (f2 * Float(rand()) / 2.1474836e+09f - 0.5f * f2).bits;
            Member(CEffectParam, velZ, frame + 0x98) = (f2 * Float(rand()) / 2.1474836e+09f - 0.5f * f3 - 0.5f).bits;
            Member(CEffectParam, velY, frame + 0x94) = (1.0f + 0.5f * Float(rand()) / 2.1474836e+09f).bits;
            Member(CEffectParam, accelY, frame + 0xa4) = *Pointer<uint32_t>(0x2a1b68);
            Member(CEffectParam, scaleVelX, frame + 0xe0) = (f6 / 30.0f).bits;
            Member(CEffectParam, scaleVelY, frame + 0xe4) = (f7 / 30.0f).bits;
            Float f8 = asFloat(*Pointer<uint32_t>(0x2a1a8c));
            Member(CEffectParam, sizeX, frame + 0xd0) = (f8 * f6).bits;
            Member(CEffectParam, sizeY, frame + 0xd4) = (f8 * f7).bits;
            Pointer<CEffectParam>(frame + 0x60)->life = 40;
            Member(CEffectParam, texture, frame + 0x11c) = w.effectSprayTex;
            *Pointer<uint32_t>(frame + 0x140) = 0;
            *Pointer<uint32_t>(frame + 0x144) = 0;
            *Pointer<uint32_t>(frame + 0x148) = 64;
            *Pointer<uint32_t>(frame + 0x14c) = 64;
            *Pointer<Quad>(n) = *Pointer<Quad>(frame + 0x140);
            Member(CEffectParam, width, frame + 0x68) = Float(10.0f).bits;
            Member(CEffectParam, height, frame + 0x6c) = Float(10.0f).bits;
            CEffectGroup_EnterEffect(group, frame + 0x60);
        }
    }

    // void EffectHamon(CEffectGroup *group, float *pos, float size): a ripple (kind 0x28, flat) at pos, grown from
    // size, with the ripple texture's 32 x 32. s2 pos, s1 group, s0 the window (sp + 0x110); f20 size.
    DC_FUNCTION(0x1651c0, "EffectHamon__FP12CEffectGroupPff", void, EffectHamon, (int group, int pos, Float size))
    {
        Frame<0x140> frame;
        Member(CEffectParam, texH, frame + 0x11c) = 0;
        Member(CEffectParam, texW, frame + 0x118) = 0;
        Member(CEffectParam, texV, frame + 0x114) = 0;
        int n = frame + 0x110;
        Member(CEffectParam, texU, uint32_t(n)) = 0;
        CEffectParam_Initialize(frame + 0x50);
        sceVu0CopyVector(frame + 0x70, pos);
        Member(CEffectParam, fadeMode, frame + 0x100) = 2;
        Member(CEffectParam, blend, frame + 0x104) = 1;
        Member(CEffectParam, alpha, frame + 0x108) = Float(1.0f).bits;
        Member(CEffectParam, flat, frame + 0x60) = 1;
        Pointer<CEffectParam>(frame + 0x50)->life = 40;
        Float f = asFloat(*Pointer<uint32_t>(0x2a1a58));
        Member(CEffectParam, scaleVelX, frame + 0xd0) = f.bits;
        Member(CEffectParam, scaleVelY, frame + 0xd4) = f.bits;
        *Pointer<uint32_t>(frame + 0xd8) = f.bits;
        Member(CEffectParam, sizeX, frame + 0xc0) = 0;
        Member(CEffectParam, sizeY, frame + 0xc4) = 0;
        *Pointer<uint32_t>(frame + 0xc8) = 0;
        Member(CEffectParam, texture, frame + 0x10c) = world().effectHamonTex;
        *Pointer<uint32_t>(frame + 0x130) = 0;
        *Pointer<uint32_t>(frame + 0x134) = 0;
        *Pointer<uint32_t>(frame + 0x138) = 32;
        *Pointer<uint32_t>(frame + 0x13c) = 32;
        *Pointer<Quad>(n) = *Pointer<Quad>(frame + 0x130);
        Member(CEffectParam, width, frame + 0x58) = size.bits;
        Member(CEffectParam, height, frame + 0x5c) = size.bits;
        CEffectGroup_EnterEffect(group, frame + 0x50);
    }

    // CEffect::Step(int): it calls sceVu0AddVector, Sinf.
    DC_FUNCTION(0x1640c0, "Step__7CEffectFi", void, CEffect_Step, (Pointer<CEffect> self, int a1))
    {
        if (!self->active)
            return;
        self->frame++;
        if (int16_t(self->life) < int16_t(self->frame))
        {
            self->frame = 0;
            self->active = 0;
        }
        int n = self.address + 32;
        sceVu0AddVector(n, n, self.address + 48);
        int n2 = self.address + 48;
        sceVu0AddVector(n2, n2, self.address + 64);
        if (self->posWaveFlags & 1)
        {
            Float f = Float(int16_t(self->frame));
            if (asFloat(self->waveAmpX) > 0.0f)
            {
                Float sinf2 = Sinf(f * asFloat(self->waveFreqX));
                self->posX = (asFloat(self->posX) + asFloat(self->waveAmpX) * sinf2).bits;
            }
            if (asFloat(self->waveAmpY) > 0.0f)
            {
                Float sinf3 = Sinf(f * asFloat(self->waveFreqY));
                self->posY = (asFloat(self->posY) + asFloat(self->waveAmpY) * sinf3).bits;
            }
            if (asFloat(self->waveAmpZ) > 0.0f)
            {
                Float sinf4 = Sinf(f * asFloat(self->waveFreqZ));
                self->posZ = (asFloat(self->posZ) + asFloat(self->waveAmpZ) * sinf4).bits;
            }
        }
        self->scaleX = (asFloat(self->scaleX) + asFloat(self->scaleVelX)).bits;
        self->scaleY = (asFloat(self->scaleY) + asFloat(self->scaleVelY)).bits;
        if (self->scaleWaveFlags & 1)
        {
            Float f2 = Float(int16_t(self->frame));
            if (asFloat(self->scaleWaveAmpX) > 0.0f)
            {
                Float sinf5 = Sinf(f2 * asFloat(self->scaleWaveFreqX));
                self->scaleX = (asFloat(self->scaleX) + asFloat(self->scaleWaveAmpX) * sinf5).bits;
            }
            if (asFloat(self->scaleWaveAmpY) > 0.0f)
            {
                Float sinf6 = Sinf(f2 * asFloat(self->scaleWaveFreqY));
                self->scaleY = (asFloat(self->scaleY) + asFloat(self->scaleWaveAmpY) * sinf6).bits;
            }
        }
        Float f3 = asFloat(self->alpha) + asFloat(self->alphaStep);
        self->alpha = f3.bits;
        if (f3 < 0.0f)
            self->alpha = 0;
        if (asFloat(self->alpha) <= 1.0f)
            return;
        self->alpha = Float(1.0f).bits;
    }

    // CEffectParam::Initialize(): it calls sceVu0CopyVector.
    DC_FUNCTION(0x164770, "Initialize__12CEffectParamFv", int, CEffectParam_Initialize, (Pointer<CEffectParam> self))
    {
        Frame<0x30> frame;
        self->life = 0;
        self->flat = 0;
        self->swayFlags = 0;
        self->sizeSwayFlags = 0;
        self->fadeMode = 0;
        self->alpha = Float(1.0f).bits;
        self->blend = 0;
        self->height = 0;
        self->width = 0;
        self->posW = 0;
        self->posZ = 0;
        self->posY = 0;
        self->posX = 0;
        sceVu0CopyVector(self.address + 48, self.address + 32);
        sceVu0CopyVector(self.address + 64, self.address + 32);
        sceVu0CopyVector(self.address + 80, self.address + 32);
        sceVu0CopyVector(self.address + 96, self.address + 32);
        self->sizeY = Float(1.0f).bits;
        self->sizeX = Float(1.0f).bits;
        sceVu0CopyVector(self.address + 128, self.address + 32);
        sceVu0CopyVector(self.address + 144, self.address + 32);
        sceVu0CopyVector(self.address + 160, self.address + 32);
        self->texture = 0;
        Pointer<FVector>(frame + 0x20)->x = 0;
        Member(FVector, y, frame + 0x24) = 0;
        Member(FVector, z, frame + 0x28) = 0;
        Member(FVector, w, frame + 0x2c) = 0;
        *Pointer<Quad>(self.address + 192) = *Pointer<Quad>(frame + 0x20);
        self->texAnimeLoop = 0;
        self->texAnime = 0;
        return 0x3f800000;
    }

    // CEffect::Initialize(): it calls sceVu0CopyVector.
    DC_FUNCTION(0x164870, "Initialize__7CEffectFv", void, CEffect_Initialize, (Pointer<CEffect> self))
    {
        Frame<0x30> frame;
        self->active = 0;
        self->frame = 0;
        self->life = 0;
        self->flat = 0;
        self->posWaveFlags = 0;
        self->scaleWaveFlags = 0;
        self->fadeMode = 0;
        self->alpha = Float(1.0f).bits;
        self->blendFlags = 0;
        self->alphaStep = 0;
        self->height = 0;
        self->width = 0;
        self->posW = 0;
        self->posZ = 0;
        self->posY = 0;
        self->posX = 0;
        sceVu0CopyVector(self.address + 48, self.address + 32);
        sceVu0CopyVector(self.address + 64, self.address + 32);
        sceVu0CopyVector(self.address + 80, self.address + 32);
        sceVu0CopyVector(self.address + 96, self.address + 32);
        self->scaleY = Float(1.0f).bits;
        self->scaleX = Float(1.0f).bits;
        sceVu0CopyVector(self.address + 144, self.address + 32);
        sceVu0CopyVector(self.address + 160, self.address + 32);
        sceVu0CopyVector(self.address + 176, self.address + 32);
        self->texture = 0;
        Pointer<FVector>(frame + 0x20)->x = 0;
        Member(FVector, y, frame + 0x24) = 0;
        Member(FVector, z, frame + 0x28) = 0;
        Member(FVector, w, frame + 0x2c) = 0;
        *Pointer<Quad>(self.address + 224) = *Pointer<Quad>(frame + 0x20);
        self->animList = 0;
        self->animPeriod = 0;
    }

    // CEffectGroup::EnterEffect(CEffectParam *): it calls CEffect::SetEffect.
    DC_FUNCTION(0x164980, "EnterEffect__12CEffectGroupFP12CEffectParam", int, CEffectGroup_EnterEffect, (int self, int a1))
    {
        int i = 0;
        for (;;)
        {
            if (i >= int(*Pointer<uint32_t>(self + 4)))
                return 0;
            loopTurned();
            Pointer<CEffect> effect(*Pointer<uint32_t>(self) + (i << 8));
            if (!effect->active)
            {
                CEffect_SetEffect(effect, a1);
                return 1;
            }
            i++;
        }
    }

    // CEffectGroup::Step(int): it calls CEffect::Step.
    DC_FUNCTION(0x1649f0, "Step__12CEffectGroupFi", void, CEffectGroup_Step, (Pointer<CEffectGroup> self, int a1))
    {
        int i = 0;
        for (;;)
        {
            if (i >= int(self->count))
                return;
            loopTurned();
            CEffect_Step(self->effects + (i << 8), 1);
            i++;
        }
    }

    // CEffectGroup::Draw(): it calls CEffect::Draw.
    DC_FUNCTION(0x164a60, "Draw__12CEffectGroupFv", void, CEffectGroup_Draw, (Pointer<CEffectGroup> self))
    {
        int i = 0;
        for (;;)
        {
            if (i >= int(self->count))
                return;
            loopTurned();
            CEffect_Draw(self->effects + (i << 8));
            i++;
        }
    }

    // CEffectGroup::Clear(): it calls CEffect::Initialize.
    DC_FUNCTION(0x164ac0, "Clear__12CEffectGroupFv", void, CEffectGroup_Clear, (Pointer<CEffectGroup> self))
    {
        int i = 0;
        for (;;)
        {
            if (i >= int(self->count))
                return;
            loopTurned();
            CEffect_Initialize(self->effects + (i << 8));
            i++;
        }
    }

    // CEffectGroup::Initialize(CEffect *, int): a leaf (no calls).
    DC_FUNCTION(0x164b20, "Initialize__12CEffectGroupFP7CEffecti", void, CEffectGroup_Initialize, (Pointer<CEffectGroup> self, int a1, int a2))
    {
        self->effects = a1;
        self->count = a2;
    }

    // CEffect::Draw(): it calls sceVu0CopyVector, MGRotTransPers, MGRotTransPers3DSprite, MGSetGsZBUF, MGSetGsALPHA,
    // fptosi, GetVif1Packet, set3DSprite.
    DC_FUNCTION(0x164340, "Draw__7CEffectFv", void, CEffect_Draw, (Pointer<CEffect> self))
    {
        Frame<0x110> frame;
        Float f, f2, f3, f4;
        int i, i2, n, texture, animList, frame2, animPeriod;
        Pointer<GsZbufReg> gsZbufReg;
        if (!self->active)
            return;
        if (!self->texture)
            return;
        self->posW = 0x3f800000;
        f = asFloat(self->scaleX) * asFloat(self->width);
        f2 = asFloat(self->scaleY) * asFloat(self->height);
        if (self->flat)
        {
            for (i = 0; turn(i < 4); i++)
                sceVu0CopyVector((i << 4) + (frame + 0) + 160, self.address + 32);
            f3 = f / 2.0f;
            Member(EffectDrawFrame, worldCorners[0].x, frame + 0xa0) = (asFloat(Member(EffectDrawFrame, worldCorners[0].x, frame + 0xa0)) - f3).bits;
            f4 = f2 / 2.0f;
            Member(EffectDrawFrame, worldCorners[0].z, frame + 0xa8) = (asFloat(Member(EffectDrawFrame, worldCorners[0].z, frame + 0xa8)) - f4).bits;
            Member(EffectDrawFrame, worldCorners[1].x, frame + 0xb0) = (asFloat(Member(EffectDrawFrame, worldCorners[1].x, frame + 0xb0)) + f3).bits;
            Member(EffectDrawFrame, worldCorners[1].z, frame + 0xb8) = (asFloat(Member(EffectDrawFrame, worldCorners[1].z, frame + 0xb8)) - f4).bits;
            Member(EffectDrawFrame, worldCorners[2].x, frame + 0xc0) = (asFloat(Member(EffectDrawFrame, worldCorners[2].x, frame + 0xc0)) - f3).bits;
            Member(EffectDrawFrame, worldCorners[2].z, frame + 0xc8) = (asFloat(Member(EffectDrawFrame, worldCorners[2].z, frame + 0xc8)) + f4).bits;
            Member(EffectDrawFrame, worldCorners[3].x, frame + 0xd0) = (asFloat(Member(EffectDrawFrame, worldCorners[3].x, frame + 0xd0)) + f3).bits;
            Member(EffectDrawFrame, worldCorners[3].z, frame + 0xd8) = (asFloat(Member(EffectDrawFrame, worldCorners[3].z, frame + 0xd8)) + f4).bits;
            for (i2 = 0; turn(i2 < 4); i2++)
            {
                n = (i2 << 4) + (frame + 0);
                if (!MGRotTransPers(n + 96, n + 160, 0))
                    return;
            }
        }
        else if (!MGRotTransPers3DSprite(frame + 0x40, frame + 0x50, self.address + 32, f, f2, 0))
            return;
        if (self->blendFlags)
        {
            gsZbufReg = Pointer<GsZbufReg>(frame + 0xf8);
            gsZbufReg->value = *Pointer<uint64_t>(0x2a23e0);
            *Pointer<uint64_t>(frame + 0x100) = *Pointer<uint64_t>(0x2a23e8);
            Member(GsZbufFields, mask, frame + 0xfc) = (Member(GsZbufFields, mask, frame + 0xfc) & -2) | 1;
            MGSetGsZBUF(gsZbufReg);
            if (self->blendFlags & 1)
            {
                Pointer<GsAlphaFields>(frame + 0x100)->blend &= -4;
                Pointer<GsAlphaFields>(frame + 0x100)->blend = (Pointer<GsAlphaFields>(frame + 0x100)->blend & -13) | 8;
                Pointer<GsAlphaFields>(frame + 0x100)->blend &= -49;
                Pointer<GsAlphaFields>(frame + 0x100)->blend = (Pointer<GsAlphaFields>(frame + 0x100)->blend & -193) | 64;
            }
            if (self->blendFlags & 2)
            {
                Pointer<GsAlphaFields>(frame + 0x100)->blend = (Pointer<GsAlphaFields>(frame + 0x100)->blend & -4) | 2;
                Pointer<GsAlphaFields>(frame + 0x100)->blend &= -13;
                Pointer<GsAlphaFields>(frame + 0x100)->blend &= -49;
                Pointer<GsAlphaFields>(frame + 0x100)->blend = (Pointer<GsAlphaFields>(frame + 0x100)->blend & -193) | 64;
            }
            MGSetGsALPHA(frame + 0x100);
        }
        texture = self->texture;
        Pointer<IntRect>(frame + 0xe0)->x = self->texRectX;
        Member(IntRect, y, frame + 0xe4) = self->texRectY;
        Member(IntRect, w, frame + 0xe8) = self->texRectW;
        Member(IntRect, h, frame + 0xec) = self->texRectH;
        animList = self->animList;
        if (animList)
        {
            frame2 = int16_t(self->frame);
            animPeriod = self->animPeriod;
            if (animPeriod > 0)
                frame2 = frame2 % animPeriod;
            for (;;)
            {
                if (!animList)
                    goto L1;
                loopTurned();
                if (frame2 < int(*Pointer<uint32_t>(animList)))
                    break;
                animList = *Pointer<uint32_t>(animList + 32);
            }
            self->texture = *Pointer<uint32_t>(animList + 4);
            *Pointer<Quad>(frame + 0xe0) = *Pointer<Quad>(animList + 16);
        }
    L1:
        *Pointer<uint32_t>(frame + 0x10c) = *Pointer<uint32_t>(0x2a1f00);
        Member(EffectDrawFrame, color.alpha, frame + 0x10f) = fptosi(128.0f * asFloat(self->alpha));
        if (self->flat)
            set3DSprite3(GetVif1Packet(), texture, frame + 0xe0, frame + 0x60, frame + 0x70, frame + 0x80, frame + 0x90, frame + 0x10c);
        else
            set3DSprite(GetVif1Packet(), texture, frame + 0xe0, frame + 0x40, frame + 0x50, frame + 0x10c);
        if (!self->blendFlags)
            return;
        MGSetGsZBUF(0);
        MGSetGsALPHA(0);
    }

    // DepthOfField(float *, int, int, int): it calls MGGetFBuffTex, CTextureManager::GetTexture, MGStretchMoveImage,
    // sceVu0ApplyMatrix, fptosi, sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag and others.
    DC_FUNCTION(0x1652c0, "DepthOfField__FPfiii", int, DepthOfField, (int a0, int a1, int a2, int a3))
    {
        Frame<0x1c0> frame;
        Member(ArgSpills, r5, frame + 0xdc) = a1;
        Member(DepthOfFieldFrame, focusPoint, frame + 0xc0) = a2;
        MGGetFBuffTex(frame + 0x1a0);
        Pointer<CTexture> texture2(CTextureManager_GetTexture2(0x1c75870, 0x29a120, -1));
        Pointer<GsTex0Reg> gsTex0Reg(frame + 0x1a8);
        gsTex0Reg->value = texture2->tex0;
        *Pointer<uint16_t>(frame + 0x1a2) = (*Pointer<uint16_t>(frame + 0x1a2) & -1009) | 16;
        Pointer<IntRect>(frame + 0x170)->x = 0;
        Member(IntRect, y, frame + 0x174) = 0;
        Member(IntRect, w, frame + 0x178) = Float(Float::raw(0x1400)).bits;
        Member(IntRect, h, frame + 0x17c) = Float(Float::raw(0xe00)).bits;
        Pointer<IntRect>(frame + 0x160)->x = 0;
        Member(IntRect, y, frame + 0x164) = 0;
        Member(IntRect, w, frame + 0x168) = Float(Float::raw(0x2800)).bits;
        Member(IntRect, h, frame + 0x16c) = Float(Float::raw(0xe00)).bits;
        MGStretchMoveImage(frame + 0x1a0, frame + 0x160, gsTex0Reg, frame + 0x170);
        Pointer<IntRect>(frame + 0x190)->x = Float(Float::raw(0x1400)).bits;
        Member(IntRect, y, frame + 0x194) = 0;
        Member(IntRect, w, frame + 0x198) = Float(Float::raw(0xa00)).bits;
        Member(IntRect, h, frame + 0x19c) = Float(Float::raw(0xe00)).bits;
        Pointer<IntRect>(frame + 0x180)->x = 0;
        Member(IntRect, y, frame + 0x184) = 0;
        Member(IntRect, w, frame + 0x188) = Float(Float::raw(0x1400)).bits;
        Member(IntRect, h, frame + 0x18c) = Float(Float::raw(0xe00)).bits;
        int n = frame + 0x1a8;
        MGStretchMoveImage(n, frame + 0x180, n, frame + 0x190);
        int i = 0x266930;
        int i2 = frame + 0xe0;
        int i3 = 4;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            i += 16;
            i3--;
            *Pointer<Quad>(i2) = quad;
            i2 += 16;
        } while (turn(i3 > 0));
        Member(DepthOfFieldFrame, points[0].z, frame + 0xe8) = *Pointer<uint32_t>(a0);
        Member(DepthOfFieldFrame, points[1].z, frame + 0xf8) = (30.0f + asFloat(*Pointer<uint32_t>(a0))).bits;
        Member(DepthOfFieldFrame, points[2].z, frame + 0x108) = *Pointer<uint32_t>(a0 + 4);
        Member(DepthOfFieldFrame, points[3].z, frame + 0x118) = (20.0f + asFloat(*Pointer<uint32_t>(a0 + 4))).bits;
        for (int i4 = 0; turn(i4 < 4); i4++)
        {
            int n2 = i4 << 4;
            int n3 = n2 + (frame + 0) + 224;
            sceVu0ApplyMatrix(n3, 0x1c75570, n3);
            Pointer<DepthOfFieldFrame> depthOfFieldFrame(n2 + (frame + 0));
            int n4 = depthOfFieldFrame.address + 232;
            Float f = asFloat(*Pointer<uint32_t>(n4)) / asFloat(depthOfFieldFrame->points[0].w);
            *Pointer<uint32_t>(n4) = f.bits;
            *Pointer<uint32_t>(n2 + (frame + 0) + 296) = fptosi(f);
        }
        sceVif1PkCnt(*Pointer<uint32_t>(0x2a23c4), 0);
        sceVif1PkOpenDirectCode(*Pointer<uint32_t>(0x2a23c4), 0);
        sceVif1PkOpenGifTag(*Pointer<uint32_t>(0x2a23c4), *Pointer<Quad>(0x1c752c0));
        sceVif1PkAddGsAD(*Pointer<uint32_t>(0x2a23c4), 63, 0);
        sceVif1PkAddGsAD(*Pointer<uint32_t>(0x2a23c4), 20, 97);
        sceVif1PkAddGsAD(*Pointer<uint32_t>(0x2a23c4), 6, *Pointer<uint64_t>(frame + 0x1a8));
        int n5 = frame + 0x1b0;
        *Pointer<uint64_t>(n5) = *Pointer<uint64_t>(0x2a23d8);
        Pointer<GsTestFields>(frame + 0x1b0)->alphaTest &= -2;
        *Pointer<uint16_t>(frame + 0x1b0) &= -4081;
        Pointer<GsTestFields>(frame + 0x1b0)->alphaTest = (Pointer<GsTestFields>(frame + 0x1b0)->alphaTest & -15) | 2;
        int n6 = frame + 0x1b2;
        Member(GsTestFields, depthTest, uint32_t(n6)) = (Member(GsTestFields, depthTest, uint32_t(n6)) & -2) | 1;
        Member(GsTestFields, depthTest, uint32_t(n6)) = (Member(GsTestFields, depthTest, uint32_t(n6)) & -7) | 4;
        sceVif1PkAddGsAD(*Pointer<uint32_t>(0x2a23c4), 71, *Pointer<uint64_t>(n5));
        int n7 = frame + 0x1b8;
        *Pointer<uint64_t>(n7) = *Pointer<uint64_t>(0x2a23e0);
        Member(GsZbufFields, mask, frame + 0x1bc) = (Member(GsZbufFields, mask, frame + 0x1bc) & -2) | 1;
        sceVif1PkAddGsAD(*Pointer<uint32_t>(0x2a23c4), 78, *Pointer<uint64_t>(n7));
        sceVif1PkAddGsAD(*Pointer<uint32_t>(0x2a23c4), 1, 0x80808080);
        sceVif1PkCloseGifTag(*Pointer<uint32_t>(0x2a23c4));
        sceVif1PkCloseDirectCode(*Pointer<uint32_t>(0x2a23c4));
        int i7;
        int n8;
        int n9;
        int n10;
        int n11;
        int i8;
        int n12;
        int n13;
        for (int i5 = 0; turn(i5 <= 0); i5++)
        {
            sceVif1PkCnt(*Pointer<uint32_t>(0x2a23c4), 0);
            sceVif1PkOpenDirectCode(*Pointer<uint32_t>(0x2a23c4), 0);
            sceVif1PkOpenGifTag(*Pointer<uint32_t>(0x2a23c4), *Pointer<Quad>(0x1c752c0));
            for (int i6 = 0; turn(i6 < 8); i6++)
            {
                sceVif1PkAddGsAD(*Pointer<uint32_t>(0x2a23c4), 0, 348);
                for (i7 = 0; turn(i7 < 41); i7++)
                {
                    *Pointer<uint32_t>(frame + 0xa0) = (i7 << 8) + 27648;
                    n8 = i6 << 9;
                    n9 = n8 + 30976;
                    n10 = i7 << 7;
                    sceVif1PkAddGsAD(*Pointer<uint32_t>(0x2a23c4), 1, (uint64_t(int(Member(DepthOfFieldFrame, focusPoint, frame + 0xc0))) << 24) | 0x808080);
                    sceVif1PkAddGsAD(*Pointer<uint32_t>(0x2a23c4), 3, uint64_t(n10) | (uint64_t(n8) << 16));
                    n11 = i7 + i5;
                    i8 = n11 & 1;
                    if (n11 < 0 && i8)
                        i8 -= 2;
                    n12 = (i8 << 4) + (frame + 0) + 296;
                    n13 = *Pointer<uint32_t>(frame + 0xa0);
                    sceVif1PkAddGsAD(*Pointer<uint32_t>(0x2a23c4), 4, uint64_t(n13) | (uint64_t(n9) << 16) | (uint64_t(int(*Pointer<uint32_t>(n12))) << 32));
                    sceVif1PkAddGsAD(*Pointer<uint32_t>(0x2a23c4), 3, uint64_t(n10) | (uint64_t(n8 + 512) << 16));
                    sceVif1PkAddGsAD(*Pointer<uint32_t>(0x2a23c4), 4, uint64_t(n13) | (uint64_t(n9 + 512) << 16) | (uint64_t(int(*Pointer<uint32_t>(n12))) << 32));
                }
            }
            sceVif1PkCloseGifTag(*Pointer<uint32_t>(0x2a23c4));
            sceVif1PkCloseDirectCode(*Pointer<uint32_t>(0x2a23c4));
        }
        sceVif1PkCnt(*Pointer<uint32_t>(0x2a23c4), 0);
        sceVif1PkOpenDirectCode(*Pointer<uint32_t>(0x2a23c4), 0);
        sceVif1PkOpenGifTag(*Pointer<uint32_t>(0x2a23c4), *Pointer<Quad>(0x1c752c0));
        if (int(Member(ArgSpills, r5, frame + 0xdc)) >= 2)
        {
            if (a3 > 0)
            {
                Float f2;
                int n14;
                Float f3;
                Float f4;
                for (int i9 = 0; turn(i9 < 21); i9++)
                {
                    for (int i10 = 0; turn(i10 < 15); i10++)
                    {
                        if (a3 > 0)
                        {
                            f2 = Float(a3) * (Float(rand()) / 2.1474836e+09f - 0.5f);
                            n14 = (i10 << 2) + (i9 * 60 + 0x1d18a00);
                            f3 = asFloat(*Pointer<uint32_t>(n14)) + asFloat(*Pointer<uint32_t>(0x2a188c)) * f2;
                            *Pointer<uint32_t>(n14) = f3.bits;
                            if (f3 < 0.0f)
                                *Pointer<uint32_t>(n14) = 0;
                            f4 = Float(a3);
                            if (asFloat(*Pointer<uint32_t>(n14)) > f4)
                                *Pointer<uint32_t>(n14) = f4.bits;
                        }
                        else
                            *Pointer<uint32_t>((i10 << 2) + (i9 * 60 + 0x1d18a00)) = 0;
                    }
                }
            }
            if (a3 > 0)
                Member(DepthOfFieldFrame, focusPoint, frame + 0xc0) = 128;
            int n15;
            int n16;
            int n17;
            int n18;
            int n19;
            int n20;
            int n21;
            uint64_t n22;
            int i13;
            int n23;
            int n24;
            int i14;
            int n25;
            for (int i11 = 0; turn(i11 < 14); i11++)
            {
                sceVif1PkAddGsAD(*Pointer<uint32_t>(0x2a23c4), 0, 348);
                sceVif1PkAddGsAD(*Pointer<uint32_t>(0x2a23c4), 1, (uint64_t(int(Member(DepthOfFieldFrame, focusPoint, frame + 0xc0))) << 24) | 0x808080);
                for (int i12 = 0; turn(i12 < 21); i12++)
                {
                    n15 = (i12 << 9) + 27648;
                    n16 = i11 << 8;
                    n17 = n16 + 30976;
                    *Pointer<uint32_t>(frame + 0xb0) = n17 + 256;
                    n18 = (i12 << 7) + 5120;
                    n19 = n16 + 256;
                    if (a3 > 0)
                    {
                        sceVif1PkAddGsAD(*Pointer<uint32_t>(0x2a23c4), 3, uint64_t(n18) | (uint64_t(n16) << 16));
                        n20 = i12 * 60;
                        n21 = i11 << 2;
                        n22 = (uint64_t(n17) << 16) | uint64_t(n15 - fptosi(asFloat(*Pointer<uint32_t>(n21 + (n20 + 0x1d18a00)))));
                        i13 = i12 & 1;
                        if (i12 < 0 && i13)
                            i13 -= 2;
                        n23 = (i13 << 4) + (frame + 0) + 328;
                        sceVif1PkAddGsAD(*Pointer<uint32_t>(0x2a23c4), 4, (uint64_t(int(*Pointer<uint32_t>(n23))) << 32) | n22);
                        sceVif1PkAddGsAD(*Pointer<uint32_t>(0x2a23c4), 3, uint64_t(n18) | (uint64_t(n19) << 16));
                        n24 = n15 - fptosi(asFloat(*Pointer<uint32_t>(n21 + (n20 + 0x1d18a04))));
                        sceVif1PkAddGsAD(*Pointer<uint32_t>(0x2a23c4), 4, (uint64_t(int(*Pointer<uint32_t>(n23))) << 32) | ((uint64_t(int(*Pointer<uint32_t>(frame + 0xb0))) << 16) | uint64_t(n24)));
                    }
                    else
                    {
                        sceVif1PkAddGsAD(*Pointer<uint32_t>(0x2a23c4), 3, uint64_t(n18) | (uint64_t(n16) << 16));
                        i14 = i12 & 1;
                        if (i12 < 0 && i14)
                            i14 -= 2;
                        n25 = (i14 << 4) + (frame + 0) + 328;
                        sceVif1PkAddGsAD(*Pointer<uint32_t>(0x2a23c4), 4, uint64_t(n15) | (uint64_t(n17) << 16) | (uint64_t(int(*Pointer<uint32_t>(n25))) << 32));
                        sceVif1PkAddGsAD(*Pointer<uint32_t>(0x2a23c4), 3, uint64_t(n18) | (uint64_t(n19) << 16));
                        sceVif1PkAddGsAD(*Pointer<uint32_t>(0x2a23c4), 4, uint64_t(n15) | (uint64_t(int(*Pointer<uint32_t>(frame + 0xb0))) << 16) | (uint64_t(int(*Pointer<uint32_t>(n25))) << 32));
                    }
                }
            }
        }
        sceVif1PkAddGsAD(*Pointer<uint32_t>(0x2a23c4), 63, 0);
        sceVif1PkAddGsAD(*Pointer<uint32_t>(0x2a23c4), 71, *Pointer<uint64_t>(0x2a23d8));
        sceVif1PkAddGsAD(*Pointer<uint32_t>(0x2a23c4), 78, *Pointer<uint64_t>(0x2a23e0));
        sceVif1PkCloseGifTag(*Pointer<uint32_t>(0x2a23c4));
        return sceVif1PkCloseDirectCode(*Pointer<uint32_t>(0x2a23c4));
    }
    DC_REPLACED(0x1652c0);
}
