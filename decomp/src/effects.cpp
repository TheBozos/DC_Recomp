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
    DC_ROUTINE(0x164bd0, "EffectSmoke__FP12CEffectGroupPffi", calls, none)
    {
        auto &r = call.ctx->r;
        auto &fu = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {18, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x164c34: goto initialized;
        case 0x164c44: goto copied;
        case 0x164c4c: goto drift;
        case 0x164c7c: goto speedX;
        case 0x164cac: goto lifeX;
        case 0x164cf8: goto speedZ;
        case 0x164d28: goto lifeZ;
        case 0x164d98: goto scaled;
        case 0x164da0: goto raised;
        case 0x164e00: goto quarter;
        case 0x164f00: goto done;
        default: break;
        }
        call.open(0x170, saves);
        word(call, call.sp()) = fu[20];
        r[17] = r[4], r[18] = r[5];
        fu[20] = fu[12];
        r[3].ud[0] = get(world().effectFrame);
        r[3].ud[0] = remainder(call, r[3].uw[0], 6, 0x164c04);
        if (r[3].ud[0] != 0)
            goto done;
        DC_MEMBER(CEffectParam, texH, call.ram, call.sp() + 0x11c) = 0, DC_MEMBER(CEffectParam, texW, call.ram, call.sp() + 0x118) = 0, DC_MEMBER(CEffectParam, texV, call.ram, call.sp() + 0x114) = 0;
        r[16].ud[0] = sx(call.sp() + 0x110);
        DC_MEMBER(CEffectParam, texU, call.ram, r[16].uw[0]) = 0;
        r[4].ud[0] = sx(call.sp() + 0x50);
        if (call.callGuest(8, kInitialize, 0x164c34)) // CEffectParam::Initialize
            return;
    initialized:
        r[4].ud[0] = sx(call.sp() + 0x70);
        r[5] = r[18];
        if (call.callGuest(8, kCopyVector, 0x164c44))
            return;
    copied:
        if (call.callGuest(8, kRand, 0x164c4c))
            return;
    drift:
        modulo(call, 2);
        if (r[3].ud[0] != 0)
        {
            r[2].ud[0] = 1;
            DC_MEMBER(CEffectParam, swayFlags, call.ram, call.sp() + 0x54) = 1;
            if (call.callGuest(8, kRand, 0x164c7c))
                return;
        speedX:
            DC_MEMBER(CEffectParam, waveAmpX, call.ram, call.sp() + 0xa0) = spread(call, -0x7d70);
            if (call.callGuest(8, kRand, 0x164cac))
                return;
        lifeX:
            DC_MEMBER(CEffectParam, waveFreqX, call.ram, call.sp() + 0xb0) = life(call, -0x7f50);
            if (call.callGuest(8, kRand, 0x164cf8))
                return;
        speedZ:
            DC_MEMBER(CEffectParam, waveAmpZ, call.ram, call.sp() + 0xa8) = spread(call, -0x7d70);
            if (call.callGuest(8, kRand, 0x164d28))
                return;
        lifeZ:
            DC_MEMBER(CEffectParam, waveFreqZ, call.ram, call.sp() + 0xb8) = life(call, -0x7f50);
        }
        r[2].ud[0] = 2;
        DC_MEMBER(CEffectParam, fadeMode, call.ram, call.sp() + 0x100) = 2;
        r[2].ud[0] = 1;
        DC_MEMBER(CEffectParam, blend, call.ram, call.sp() + 0x104) = 1;
        fu[0] = constant(call, -0x7f80);
        DC_MEMBER(CEffectParam, alpha, call.ram, call.sp() + 0x108) = fu[0];
        r[4].ud[0] = sx(call.sp() + 0x80);
        r[5] = r[4];
        fu[12] = constant(call, -0x7e2c);
        if (call.callGuest(8, 0x1217e8, 0x164d98)) // the speed scaled
            return;
    scaled:
        if (call.callGuest(8, kRand, 0x164da0))
            return;
    raised:
        fu[0] = r[2].uw[0];
        fu[0] = bozo::ps2f::fromInt(fu[0]);
        fu[2] = constant(call, -0x7d64);
        fu[1] = bozo::fmul(call.ctx, fu[2], fu[0]);
        r[2].ud[0] = kTwo31;
        fu[0] = kTwo31;
        fu[0] = bozo::fdiv(call.ctx, fu[1], fu[0]);
        fu[1] = bozo::fadd(call.ctx, fu[2], fu[0]);
        fu[0] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0x84);
        fu[0] = bozo::fadd(call.ctx, fu[0], fu[1]);
        DC_MEMBER(FVector, y, call.ram, call.sp() + 0x84) = fu[0];
        fu[0] = constant(call, -0x7cd0);
        DC_MEMBER(CEffectParam, scaleVelX, call.ram, call.sp() + 0xd0) = fu[0], DC_MEMBER(CEffectParam, scaleVelY, call.ram, call.sp() + 0xd4) = fu[0];
        DC_MEMBER(CEffectParam, sizeX, call.ram, call.sp() + 0xc0) = fu[20], DC_MEMBER(CEffectParam, sizeY, call.ram, call.sp() + 0xc4) = fu[20];
        r[2].ud[0] = 0x78;
        DC_MEMBER(CEffectParam, life, call.ram, call.sp() + 0x50) = 0x78;
        r[2].ud[0] = get(world().effectSmokeTex);
        DC_MEMBER(CEffectParam, texture, call.ram, call.sp() + 0x10c) = r[2].uw[0];
        if (call.callGuest(8, kRand, 0x164e00))
            return;
    quarter:
        modulo(call, 4);
        r[2].ud[0] = 3;
        if (r[3].ud[0] == 3)
            window(call, 0x160, 0x40, 0x40, 0x40, 0x40);
        else
        {
            r[2].ud[0] = 2;
            if (r[3].ud[0] == 2)
                window(call, 0x150, 0, 0x40, 0x40, 0x40);
            else
            {
                r[2].ud[0] = 1;
                if (r[3].ud[0] == 1)
                    window(call, 0x140, 0x40, 0, 0x40, 0x40);
                else if (r[3].ud[0] == 0)
                    window(call, 0x130, 0, 0, 0x40, 0x40);
            }
        }
        r[2].ud[0] = kTen;
        DC_MEMBER(CEffectParam, width, call.ram, call.sp() + 0x58) = kTen, DC_MEMBER(CEffectParam, height, call.ram, call.sp() + 0x5c) = kTen;
        r[4] = r[17];
        r[5].ud[0] = sx(call.sp() + 0x50);
        if (call.callGuest(8, kEnter, 0x164f00)) // CEffectGroup::EnterEffect
            return;
    done:
        fu[20] = word(call, call.sp());
        call.close(0x170, saves);
    }
    DC_RESUMES(0x164bd0, 0x164c34, 0x164c44, 0x164c4c, 0x164c7c, 0x164cac, 0x164cf8, 0x164d28, 0x164d98, 0x164da0,
               0x164e00, 0x164f00);

    // void EffectWaterSpray(CEffectGroup *group, float *pos, float *dir, int every, int phase): every `every` frames
    // (counted from phase), a drop (kind 0x28) at pos, thrown along dir with a random spread and lift, with the spray
    // texture's top-left 64 x 64. s3 group, s2 pos, s1 dir, s0 the window (sp + 0x120); f20/f21 the spread on x/z,
    // f22/f23 the speed's x/y.
    DC_ROUTINE(0x164f20, "EffectWaterSpray__FP12CEffectGroupPfPfii", calls, none)
    {
        auto &r = call.ctx->r;
        auto &fu = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {19, 0x40}, {18, 0x30}, {17, 0x20},
                                                                    {16, 0x10}};
        auto randomOver = [&] { // f1 = rand / 2^31 (f0 the bits first)
            fu[0] = r[2].uw[0];
            fu[1] = bozo::ps2f::fromInt(fu[0]);
            r[2].ud[0] = kTwo31;
            fu[0] = kTwo31;
            fu[1] = bozo::fdiv(call.ctx, fu[1], fu[0]);
        };
        switch (call.from)
        {
        case 0x164f98: goto initialized;
        case 0x164fa8: goto copied;
        case 0x164fdc: goto lift;
        case 0x165044: goto spreadX;
        case 0x165084: goto spreadZ;
        case 0x1650c8: goto speedY;
        case 0x16518c: goto done;
        default: break;
        }
        call.open(0x150, saves);
        word(call, call.sp() + 0xc) = fu[23], word(call, call.sp() + 8) = fu[22];
        word(call, call.sp() + 4) = fu[21], word(call, call.sp()) = fu[20];
        r[19] = r[4], r[18] = r[5], r[17] = r[6];
        r[3].ud[0] = get(world().effectFrame);
        r[3].ud[0] = remainder(call, r[3].uw[0] + r[8].uw[0], 7, 0x164f68);
        if (r[3].ud[0] != 0)
            goto done;
        DC_MEMBER(CEffectParam, texH, call.ram, call.sp() + 0x12c) = 0, DC_MEMBER(CEffectParam, texW, call.ram, call.sp() + 0x128) = 0, DC_MEMBER(CEffectParam, texV, call.ram, call.sp() + 0x124) = 0;
        r[16].ud[0] = sx(call.sp() + 0x120);
        DC_MEMBER(CEffectParam, texU, call.ram, r[16].uw[0]) = 0;
        r[4].ud[0] = sx(call.sp() + 0x60);
        if (call.callGuest(8, kInitialize, 0x164f98)) // CEffectParam::Initialize
            return;
    initialized:
        r[4].ud[0] = sx(call.sp() + 0x80);
        r[5] = r[18];
        if (call.callGuest(8, kCopyVector, 0x164fa8))
            return;
    copied:
    {
        const uint32_t dir = r[17].uw[0];
        r[2].ud[0] = 2;
        DC_MEMBER(CEffectParam, fadeMode, call.ram, call.sp() + 0x110) = 2;
        r[2].ud[0] = 1;
        DC_MEMBER(CEffectParam, blend, call.ram, call.sp() + 0x114) = 1;
        r[2].ud[0] = kHalf;
        DC_MEMBER(CEffectParam, alpha, call.ram, call.sp() + 0x118) = kHalf;
        fu[1] = constant(call, -0x7d64);
        fu[0] = word(call, dir);
        fu[20] = bozo::fmul(call.ctx, fu[1], fu[0]);
        fu[0] = word(call, dir + 8);
        fu[21] = bozo::fmul(call.ctx, fu[1], fu[0]);
        if (call.callGuest(8, kRand, 0x164fdc))
            return;
    }
    lift:
    {
        const uint32_t dir = r[17].uw[0];
        randomOver();
        r[2].ud[0] = kOne;
        fu[0] = kOne;
        fu[1] = bozo::fadd(call.ctx, fu[0], fu[1]);
        fu[3] = word(call, dir + 4);
        fu[0] = constant(call, -0x7f80);
        fu[0] = bozo::fmul(call.ctx, fu[0], fu[3]);
        fu[2] = bozo::fmul(call.ctx, fu[0], fu[1]);
        fu[1] = word(call, dir);
        fu[0] = word(call, dir + 8);
        fu[1] = bozo::fadd(call.ctx, fu[1], fu[0]);
        r[2].ud[0] = kHalf;
        fu[0] = kHalf;
        fu[0] = bozo::fmul(call.ctx, fu[0], fu[1]);
        fu[22] = bozo::fadd(call.ctx, fu[2], fu[0]);
        fu[23] = bozo::fadd(call.ctx, fu[3], fu[2]);
        if (call.callGuest(8, kRand, 0x165044))
            return;
    }
    spreadX:
        fu[0] = r[2].uw[0];
        fu[0] = bozo::ps2f::fromInt(fu[0]);
        fu[1] = bozo::fmul(call.ctx, fu[20], fu[0]);
        r[2].ud[0] = kTwo31;
        fu[0] = kTwo31;
        fu[1] = bozo::fdiv(call.ctx, fu[1], fu[0]);
        r[2].ud[0] = kHalf;
        fu[0] = kHalf;
        fu[0] = bozo::fmul(call.ctx, fu[0], fu[20]);
        fu[0] = bozo::fsub(call.ctx, fu[1], fu[0]);
        DC_MEMBER(CEffectParam, velX, call.ram, call.sp() + 0x90) = fu[0];
        if (call.callGuest(8, kRand, 0x165084))
            return;
    spreadZ:
        fu[0] = r[2].uw[0];
        fu[0] = bozo::ps2f::fromInt(fu[0]);
        fu[1] = bozo::fmul(call.ctx, fu[20], fu[0]);
        r[2].ud[0] = kTwo31;
        fu[0] = kTwo31;
        fu[2] = bozo::fdiv(call.ctx, fu[1], fu[0]);
        r[2].ud[0] = kHalf;
        fu[1] = kHalf;
        fu[0] = bozo::fmul(call.ctx, fu[1], fu[21]);
        fu[0] = bozo::fsub(call.ctx, fu[2], fu[0]);
        fu[0] = bozo::fsub(call.ctx, fu[0], fu[1]);
        DC_MEMBER(CEffectParam, velZ, call.ram, call.sp() + 0x98) = fu[0];
        if (call.callGuest(8, kRand, 0x1650c8))
            return;
    speedY:
        fu[0] = r[2].uw[0];
        fu[1] = bozo::ps2f::fromInt(fu[0]);
        r[2].ud[0] = kHalf;
        fu[0] = kHalf;
        fu[1] = bozo::fmul(call.ctx, fu[0], fu[1]);
        r[2].ud[0] = kTwo31;
        fu[0] = kTwo31;
        fu[1] = bozo::fdiv(call.ctx, fu[1], fu[0]);
        r[2].ud[0] = kOne;
        fu[0] = kOne;
        fu[0] = bozo::fadd(call.ctx, fu[0], fu[1]);
        DC_MEMBER(CEffectParam, velY, call.ram, call.sp() + 0x94) = fu[0];
        fu[0] = constant(call, -0x7c88);
        DC_MEMBER(CEffectParam, accelY, call.ram, call.sp() + 0xa4) = fu[0];
        r[2].ud[0] = kThirty;
        fu[1] = kThirty;
        fu[0] = bozo::fdiv(call.ctx, fu[22], fu[1]);
        DC_MEMBER(CEffectParam, scaleVelX, call.ram, call.sp() + 0xe0) = fu[0];
        fu[0] = bozo::fdiv(call.ctx, fu[23], fu[1]);
        DC_MEMBER(CEffectParam, scaleVelY, call.ram, call.sp() + 0xe4) = fu[0];
        fu[1] = constant(call, -0x7d64);
        fu[0] = bozo::fmul(call.ctx, fu[1], fu[22]);
        DC_MEMBER(CEffectParam, sizeX, call.ram, call.sp() + 0xd0) = fu[0];
        fu[0] = bozo::fmul(call.ctx, fu[1], fu[23]);
        DC_MEMBER(CEffectParam, sizeY, call.ram, call.sp() + 0xd4) = fu[0];
        r[2].ud[0] = 0x28;
        DC_MEMBER(CEffectParam, life, call.ram, call.sp() + 0x60) = 0x28;
        r[2].ud[0] = get(world().effectSprayTex);
        DC_MEMBER(CEffectParam, texture, call.ram, call.sp() + 0x11c) = r[2].uw[0];
        r[2].ud[0] = 0x40;
        window(call, 0x140, 0, 0, 0x40, 0x40);
        r[2].ud[0] = kTen;
        DC_MEMBER(CEffectParam, width, call.ram, call.sp() + 0x68) = kTen, DC_MEMBER(CEffectParam, height, call.ram, call.sp() + 0x6c) = kTen;
        r[4] = r[19];
        r[5].ud[0] = sx(call.sp() + 0x60);
        if (call.callGuest(8, kEnter, 0x16518c)) // CEffectGroup::EnterEffect
            return;
    done:
        fu[23] = word(call, call.sp() + 0xc), fu[22] = word(call, call.sp() + 8);
        fu[21] = word(call, call.sp() + 4), fu[20] = word(call, call.sp());
        call.close(0x150, saves);
    }
    DC_RESUMES(0x164f20, 0x164f98, 0x164fa8, 0x164fdc, 0x165044, 0x165084, 0x1650c8, 0x16518c);

    // void EffectHamon(CEffectGroup *group, float *pos, float size): a ripple (kind 0x28, flat) at pos, grown from
    // size, with the ripple texture's 32 x 32. s2 pos, s1 group, s0 the window (sp + 0x110); f20 size.
    DC_ROUTINE(0x1651c0, "EffectHamon__FP12CEffectGroupPff", calls, none)
    {
        auto &r = call.ctx->r;
        auto &fu = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {18, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x165204: goto initialized;
        case 0x165214: goto copied;
        case 0x165294: goto done;
        default: break;
        }
        call.open(0x140, saves);
        word(call, call.sp()) = fu[20];
        r[17] = r[4], r[18] = r[5];
        fu[20] = fu[12];
        DC_MEMBER(CEffectParam, texH, call.ram, call.sp() + 0x11c) = 0, DC_MEMBER(CEffectParam, texW, call.ram, call.sp() + 0x118) = 0, DC_MEMBER(CEffectParam, texV, call.ram, call.sp() + 0x114) = 0;
        r[16].ud[0] = sx(call.sp() + 0x110);
        DC_MEMBER(CEffectParam, texU, call.ram, r[16].uw[0]) = 0;
        r[4].ud[0] = sx(call.sp() + 0x50);
        if (call.callGuest(8, kInitialize, 0x165204)) // CEffectParam::Initialize
            return;
    initialized:
        r[4].ud[0] = sx(call.sp() + 0x70);
        r[5] = r[18];
        if (call.callGuest(8, kCopyVector, 0x165214))
            return;
    copied:
        r[2].ud[0] = 2;
        DC_MEMBER(CEffectParam, fadeMode, call.ram, call.sp() + 0x100) = 2;
        r[3].ud[0] = 1;
        DC_MEMBER(CEffectParam, blend, call.ram, call.sp() + 0x104) = 1;
        r[2].ud[0] = kOne;
        DC_MEMBER(CEffectParam, alpha, call.ram, call.sp() + 0x108) = kOne;
        DC_MEMBER(CEffectParam, flat, call.ram, call.sp() + 0x60) = 1;
        r[2].ud[0] = 0x28;
        DC_MEMBER(CEffectParam, life, call.ram, call.sp() + 0x50) = 0x28;
        fu[0] = constant(call, -0x7d98);
        DC_MEMBER(CEffectParam, scaleVelX, call.ram, call.sp() + 0xd0) = fu[0], DC_MEMBER(CEffectParam, scaleVelY, call.ram, call.sp() + 0xd4) = fu[0], word(call, call.sp() + 0xd8) = fu[0];
        DC_MEMBER(CEffectParam, sizeX, call.ram, call.sp() + 0xc0) = 0, DC_MEMBER(CEffectParam, sizeY, call.ram, call.sp() + 0xc4) = 0, word(call, call.sp() + 0xc8) = 0;
        r[2].ud[0] = get(world().effectHamonTex);
        DC_MEMBER(CEffectParam, texture, call.ram, call.sp() + 0x10c) = r[2].uw[0];
        r[2].ud[0] = 0x20;
        window(call, 0x130, 0, 0, 0x20, 0x20);
        DC_MEMBER(CEffectParam, width, call.ram, call.sp() + 0x58) = fu[20], DC_MEMBER(CEffectParam, height, call.ram, call.sp() + 0x5c) = fu[20];
        r[4] = r[17];
        r[5].ud[0] = sx(call.sp() + 0x50);
        if (call.callGuest(8, kEnter, 0x165294)) // CEffectGroup::EnterEffect
            return;
    done:
        fu[20] = word(call, call.sp());
        call.close(0x140, saves);
    }
    DC_RESUMES(0x1651c0, 0x165204, 0x165214, 0x165294);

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
        self->sizeY = 0x3f800000;
        self->sizeX = 0x3f800000;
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
    DC_FUNCTION(0x164870, "Initialize__7CEffectFv", int, CEffect_Initialize, (Pointer<CEffect> self))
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
        return 0x3f800000;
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
    DC_ROUTINE(0x164340, "Draw__7CEffectFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1643cc: goto L1643cc;
        case 0x1643b4: goto L1643b4;
        case 0x164478: goto L164478;
        case 0x16445c: goto L16445c;
        case 0x1644b8: goto L1644b8;
        case 0x164504: goto L164504;
        case 0x1645f4: goto L1645f4;
        case 0x164650: goto L164650;
        case 0x1646b0: goto L1646b0;
        case 0x1646c8: goto L1646c8;
        case 0x1646f0: goto L1646f0;
        case 0x164700: goto L164700;
        case 0x164720: goto L164720;
        case 0x164738: goto L164738;
        case 0x164744: goto L164744;
        default: break;
        }
        call.open(0x110, saves);
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[17] = r[4];
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CEffect, active, call.ram, r[4].uw[0])));
        if (r[3].ud[0] == 0)
            goto L164374;
        r[3].ud[0] = sx(DC_FIELD(CEffect, texture, call.ram, r[17].uw[0]));
        if (r[3].ud[0] == 0)
        {
        L164374:
        }
        else
        {
            DC_FIELD(CEffect, posW, call.ram, r[17].uw[0]) = 0x3f800000;
            f[20] = bozo::fmul(call.ctx, DC_FIELD(CEffect, scaleX, call.ram, r[17].uw[0]), DC_FIELD(CEffect, width, call.ram, r[17].uw[0]));
            f[1] = DC_FIELD(CEffect, scaleY, call.ram, r[17].uw[0]);
            f[0] = DC_FIELD(CEffect, height, call.ram, r[17].uw[0]);
            f[21] = bozo::fmul(call.ctx, f[1], f[0]);
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CEffect, flat, call.ram, r[17].uw[0])));
            if (r[2].ud[0] != 0)
            {
                r[16] = {};
                goto L1643d0;
                for (;;)
                {
                L1643b4:
                    r[2].ud[0] = sx((r[16].uw[0] << 4) + call.sp());
                    r[4].ud[0] = sx(r[2].uw[0] + 0xa0);
                    r[5].ud[0] = sx(r[17].uw[0] + 0x20);
                    if (call.callGuest(8, 0x121830, 0x1643cc)) // sceVu0CopyVector
                        return;
                L1643cc:
                    r[16].ud[0] = sx(r[16].uw[0] + 0x1);
                L1643d0:
                    r[2].ud[0] = sd(r[16].ud[0]) < 4 ? 1 : 0;
                    if (r[2].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x1643b4))
                        return;
                }
                r[2].ud[0] = 0x40000000;
                f[1] = r[2].uw[0];
                f[2] = bozo::fdiv(call.ctx, f[20], f[1]);
                DC_MEMBER(EffectDrawFrame, worldCorners[0].x, call.ram, call.sp() + 0xa0) = bozo::fsub(call.ctx, DC_MEMBER(EffectDrawFrame, worldCorners[0].x, call.ram, call.sp() + 0xa0), f[2]);
                f[1] = bozo::fdiv(call.ctx, f[21], f[1]);
                DC_MEMBER(EffectDrawFrame, worldCorners[0].z, call.ram, call.sp() + 0xa8) = bozo::fsub(call.ctx, DC_MEMBER(EffectDrawFrame, worldCorners[0].z, call.ram, call.sp() + 0xa8), f[1]);
                DC_MEMBER(EffectDrawFrame, worldCorners[1].x, call.ram, call.sp() + 0xb0) = bozo::fadd(call.ctx, DC_MEMBER(EffectDrawFrame, worldCorners[1].x, call.ram, call.sp() + 0xb0), f[2]);
                DC_MEMBER(EffectDrawFrame, worldCorners[1].z, call.ram, call.sp() + 0xb8) = bozo::fsub(call.ctx, DC_MEMBER(EffectDrawFrame, worldCorners[1].z, call.ram, call.sp() + 0xb8), f[1]);
                DC_MEMBER(EffectDrawFrame, worldCorners[2].x, call.ram, call.sp() + 0xc0) = bozo::fsub(call.ctx, DC_MEMBER(EffectDrawFrame, worldCorners[2].x, call.ram, call.sp() + 0xc0), f[2]);
                DC_MEMBER(EffectDrawFrame, worldCorners[2].z, call.ram, call.sp() + 0xc8) = bozo::fadd(call.ctx, DC_MEMBER(EffectDrawFrame, worldCorners[2].z, call.ram, call.sp() + 0xc8), f[1]);
                DC_MEMBER(EffectDrawFrame, worldCorners[3].x, call.ram, call.sp() + 0xd0) = bozo::fadd(call.ctx, DC_MEMBER(EffectDrawFrame, worldCorners[3].x, call.ram, call.sp() + 0xd0), f[2]);
                f[0] = bozo::fadd(call.ctx, DC_MEMBER(EffectDrawFrame, worldCorners[3].z, call.ram, call.sp() + 0xd8), f[1]);
                DC_MEMBER(EffectDrawFrame, worldCorners[3].z, call.ram, call.sp() + 0xd8) = f[0];
                r[16] = {};
                goto L164484;
                for (;;)
                {
                L16445c:
                    r[2].ud[0] = sx((r[16].uw[0] << 4) + call.sp());
                    r[4].ud[0] = sx(r[2].uw[0] + 0x60);
                    r[5].ud[0] = sx(r[2].uw[0] + 0xa0);
                    r[6] = {};
                    if (call.callGuest(8, 0x12e290, 0x164478)) // MGRotTransPers
                        return;
                L164478:
                    if (r[2].ud[0] == 0)
                        goto L164744;
                    r[16].ud[0] = sx(r[16].uw[0] + 0x1);
                L164484:
                    r[2].ud[0] = sd(r[16].ud[0]) < 4 ? 1 : 0;
                    if (r[2].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x16445c))
                        return;
                }
                goto L1644c0;
            }
            r[4].ud[0] = sx(call.sp() + 0x40);
            r[5].ud[0] = sx(call.sp() + 0x50);
            r[6].ud[0] = sx(r[17].uw[0] + 0x20);
            f[12] = f[20];
            f[13] = f[21];
            r[7] = {};
            if (call.callGuest(8, 0x12e740, 0x1644b8)) // MGRotTransPers3DSprite
                return;
        L1644b8:
            if (r[2].ud[0] != 0)
            {
            L1644c0:
                r[2].ud[0] = sx(DC_FIELD(CEffect, blendFlags, call.ram, r[17].uw[0]));
                if (r[2].ud[0] != 0)
                {
                    r[4].ud[0] = sx(call.sp() + 0xf8);
                    DC_FIELD(GsZbufReg, value, call.ram, r[4].uw[0]) = dword(call, call.gpRelative(-0x7410));
                    dword(call, call.sp() + 0x100) = dword(call, call.gpRelative(-0x7408));
                    r[5].ud[0] = DC_MEMBER(GsZbufFields, mask, call.ram, call.sp() + 0xfc);
                    r[3].ud[0] = 0 + 0x1;
                    r[2].ud[0] = (r[5].ud[0] & sx(0xfffffffe)) | r[3].ud[0];
                    DC_MEMBER(GsZbufFields, mask, call.ram, call.sp() + 0xfc) = static_cast<uint8_t>(r[2].uw[0]);
                    if (call.callGuest(8, 0x12eec0, 0x164504)) // MGSetGsZBUF
                        return;
                L164504:
                    r[2].ud[0] = sx(DC_FIELD(CEffect, blendFlags, call.ram, r[17].uw[0])) & 0x1;
                    if (r[2].ud[0] != 0)
                    {
                        r[3].ud[0] = DC_MEMBER(GsAlphaFields, blend, call.ram, call.sp() + 0x100);
                        r[5].ud[0] = 0 & 0x3;
                        r[2].ud[0] = (r[3].ud[0] & sx(0xfffffffc)) | r[5].ud[0];
                        DC_MEMBER(GsAlphaFields, blend, call.ram, call.sp() + 0x100) = static_cast<uint8_t>(r[2].uw[0]);
                        r[4].ud[0] = DC_MEMBER(GsAlphaFields, blend, call.ram, call.sp() + 0x100);
                        r[3].ud[0] = 0 + 0x8;
                        r[2].ud[0] = (r[4].ud[0] & sx(0xfffffff3)) | r[3].ud[0];
                        DC_MEMBER(GsAlphaFields, blend, call.ram, call.sp() + 0x100) = static_cast<uint8_t>(r[2].uw[0]);
                        r[4].ud[0] = DC_MEMBER(GsAlphaFields, blend, call.ram, call.sp() + 0x100);
                        r[2].ud[0] = (r[4].ud[0] & sx(0xffffffcf)) | sx(r[5].uw[0] << 4);
                        DC_MEMBER(GsAlphaFields, blend, call.ram, call.sp() + 0x100) = static_cast<uint8_t>(r[2].uw[0]);
                        r[4].ud[0] = DC_MEMBER(GsAlphaFields, blend, call.ram, call.sp() + 0x100);
                        r[3].ud[0] = 0 + 0x40;
                        r[2].ud[0] = (r[4].ud[0] & sx(0xffffff3f)) | r[3].ud[0];
                        DC_MEMBER(GsAlphaFields, blend, call.ram, call.sp() + 0x100) = static_cast<uint8_t>(r[2].uw[0]);
                    }
                    r[2].ud[0] = sx(DC_FIELD(CEffect, blendFlags, call.ram, r[17].uw[0])) & 0x2;
                    if (r[2].ud[0] != 0)
                    {
                        r[4].ud[0] = DC_MEMBER(GsAlphaFields, blend, call.ram, call.sp() + 0x100);
                        r[3].ud[0] = 0 + 0x2;
                        r[2].ud[0] = (r[4].ud[0] & sx(0xfffffffc)) | r[3].ud[0];
                        DC_MEMBER(GsAlphaFields, blend, call.ram, call.sp() + 0x100) = static_cast<uint8_t>(r[2].uw[0]);
                        r[4].ud[0] = DC_MEMBER(GsAlphaFields, blend, call.ram, call.sp() + 0x100);
                        r[5].ud[0] = 0 & 0x3;
                        r[2].ud[0] = (r[4].ud[0] & sx(0xfffffff3)) | sx(r[5].uw[0] << 2);
                        DC_MEMBER(GsAlphaFields, blend, call.ram, call.sp() + 0x100) = static_cast<uint8_t>(r[2].uw[0]);
                        r[4].ud[0] = DC_MEMBER(GsAlphaFields, blend, call.ram, call.sp() + 0x100);
                        r[2].ud[0] = (r[4].ud[0] & sx(0xffffffcf)) | sx(r[5].uw[0] << 4);
                        DC_MEMBER(GsAlphaFields, blend, call.ram, call.sp() + 0x100) = static_cast<uint8_t>(r[2].uw[0]);
                        r[4].ud[0] = DC_MEMBER(GsAlphaFields, blend, call.ram, call.sp() + 0x100);
                        r[3].ud[0] = 0 + 0x40;
                        r[2].ud[0] = (r[4].ud[0] & sx(0xffffff3f)) | r[3].ud[0];
                        DC_MEMBER(GsAlphaFields, blend, call.ram, call.sp() + 0x100) = static_cast<uint8_t>(r[2].uw[0]);
                    }
                    r[4].ud[0] = sx(call.sp() + 0x100);
                    if (call.callGuest(8, 0x12ef90, 0x1645f4)) // MGSetGsALPHA
                        return;
                }
            L1645f4:
                r[16].ud[0] = sx(DC_FIELD(CEffect, texture, call.ram, r[17].uw[0]));
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xe0) = DC_FIELD(CEffect, texRectX, call.ram, r[17].uw[0]);
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xe4) = DC_FIELD(CEffect, texRectY, call.ram, r[17].uw[0]);
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xe8) = DC_FIELD(CEffect, texRectW, call.ram, r[17].uw[0]);
                r[2].ud[0] = sx(DC_FIELD(CEffect, texRectH, call.ram, r[17].uw[0]));
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xec) = r[2].uw[0];
                r[6].ud[0] = sx(DC_FIELD(CEffect, animList, call.ram, r[17].uw[0]));
                if (r[6].ud[0] != 0)
                {
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CEffect, frame, call.ram, r[17].uw[0])));
                    r[2].ud[0] = sx(DC_FIELD(CEffect, animPeriod, call.ram, r[17].uw[0]));
                    if (sd(r[2].ud[0]) > 0)
                    {
                        bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                        if (r[2].ud[0] == 0)
                        {
                            call.ctx->pc = 0x164640; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                        }
                        r[3].ud[0] = call.ctx->hi;
                    }
                    goto L164684;
                    for (;;)
                    {
                    L164650:
                        r[2].ud[0] = sx(word(call, r[6].uw[0]));
                        r[1].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                        if (r[1].ud[0] != 0)
                        {
                            r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x4));
                            DC_FIELD(CEffect, texture, call.ram, r[17].uw[0]) = r[2].uw[0];
                            r[3].ud[0] = sx(call.sp() + 0xe0);
                            lq(call.ram, (r[6].uw[0] + 0x10), &r[2]);
                            sq(call.ram, r[3].uw[0], &r[2]);
                            goto L16468c;
                        }
                        r[6].ud[0] = sx(word(call, r[6].uw[0] + 0x20));
                    L164684:
                        if (r[6].ud[0] == 0)
                            break;
                        if (call.checkpoint(32, 0x164650))
                            return;
                    }
                }
            L16468c:
                word(call, call.sp() + 0x10c) = gpWord(call, -0x78f0);
                r[2].ud[0] = 0x43000000;
                f[1] = r[2].uw[0];
                f[0] = DC_FIELD(CEffect, alpha, call.ram, r[17].uw[0]);
                f[12] = bozo::fmul(call.ctx, f[1], f[0]);
                if (call.callGuest(8, 0x1110b0, 0x1646b0)) // fptosi
                    return;
            L1646b0:
                DC_MEMBER(EffectDrawFrame, color.alpha, call.ram, call.sp() + 0x10f) = static_cast<uint8_t>(r[2].uw[0]);
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CEffect, flat, call.ram, r[17].uw[0])));
                if (r[2].ud[0] != 0)
                {
                    if (call.callGuest(8, 0x12e280, 0x1646c8)) // GetVif1Packet
                        return;
                L1646c8:
                    r[4] = r[2];
                    r[5] = r[16];
                    r[6].ud[0] = sx(call.sp() + 0xe0);
                    r[7].ud[0] = sx(call.sp() + 0x60);
                    r[8].ud[0] = sx(call.sp() + 0x70);
                    r[9].ud[0] = sx(call.sp() + 0x80);
                    r[10].ud[0] = sx(call.sp() + 0x90);
                    r[11].ud[0] = sx(call.sp() + 0x10c);
                    if (call.callGuest(8, 0x15d4b0, 0x1646f0)) // set3DSprite
                        return;
                L1646f0:
                }
                else
                {
                    if (call.callGuest(8, 0x12e280, 0x164700)) // GetVif1Packet
                        return;
                L164700:
                    r[4] = r[2];
                    r[5] = r[16];
                    r[6].ud[0] = sx(call.sp() + 0xe0);
                    r[7].ud[0] = sx(call.sp() + 0x40);
                    r[8].ud[0] = sx(call.sp() + 0x50);
                    r[9].ud[0] = sx(call.sp() + 0x10c);
                    if (call.callGuest(8, 0x15d790, 0x164720)) // set3DSprite
                        return;
                }
            L164720:
                r[3].ud[0] = sx(DC_FIELD(CEffect, blendFlags, call.ram, r[17].uw[0]));
                if (r[3].ud[0] != 0)
                {
                    r[4] = {};
                    if (call.callGuest(8, 0x12eec0, 0x164738)) // MGSetGsZBUF
                        return;
                L164738:
                    r[4] = {};
                    if (call.callGuest(8, 0x12ef90, 0x164744)) // MGSetGsALPHA
                        return;
                }
            }
        }
    L164744:
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0x110, saves);
    }
    DC_RESUMES(0x164340, 0x1643cc, 0x1643b4, 0x164478, 0x16445c, 0x1644b8, 0x164504, 0x1645f4, 0x164650, 0x1646b0,
               0x1646c8, 0x1646f0, 0x164700, 0x164720, 0x164738, 0x164744);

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
        Member(IntRect, w, frame + 0x178) = 5120;
        Member(IntRect, h, frame + 0x17c) = 3584;
        Pointer<IntRect>(frame + 0x160)->x = 0;
        Member(IntRect, y, frame + 0x164) = 0;
        Member(IntRect, w, frame + 0x168) = 10240;
        Member(IntRect, h, frame + 0x16c) = 3584;
        MGStretchMoveImage(frame + 0x1a0, frame + 0x160, gsTex0Reg, frame + 0x170);
        Pointer<IntRect>(frame + 0x190)->x = 5120;
        Member(IntRect, y, frame + 0x194) = 0;
        Member(IntRect, w, frame + 0x198) = 2560;
        Member(IntRect, h, frame + 0x19c) = 3584;
        Pointer<IntRect>(frame + 0x180)->x = 0;
        Member(IntRect, y, frame + 0x184) = 0;
        Member(IntRect, w, frame + 0x188) = 5120;
        Member(IntRect, h, frame + 0x18c) = 3584;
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
                            f2 = Float(a3) * (Float(at_1046f8()) / 2.1474836e+09f - 0.5f);
                            n14 = (i10 << 2) + ((((i9 << 4) - i9) << 2) + 0x1d18a00);
                            f3 = asFloat(*Pointer<uint32_t>(n14)) + asFloat(*Pointer<uint32_t>(0x2a188c)) * f2;
                            *Pointer<uint32_t>(n14) = f3.bits;
                            if (f3 < 0.0f)
                                *Pointer<uint32_t>(n14) = 0;
                            f4 = Float(a3);
                            if (asFloat(*Pointer<uint32_t>(n14)) > f4)
                                *Pointer<uint32_t>(n14) = f4.bits;
                        }
                        else
                            *Pointer<uint32_t>((i10 << 2) + ((((i9 << 4) - i9) << 2) + 0x1d18a00)) = 0;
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
                        n20 = ((i12 << 4) - i12) << 2;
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
