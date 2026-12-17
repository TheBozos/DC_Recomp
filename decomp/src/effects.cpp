// The map's small effects (smoke, water spray, ripples: CEffectGroup particles a map's script or parts emit), and the
// frame counter that paces them. The counter and the three effects' textures left guest RAM for the native world
// (world.h: effect...), so the routines that read or write them are here, written register by register and resumable
// at each of their calls. The particles (CEffectParam, CEffectGroup) stay the original's.
#include "dc/decomp/ps2float.h"
#include "dc/decomp/routine.h"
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
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 2);
            fu[0] = r[2].uw[0];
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
        word(call, call.sp() + 0x11c) = 0, word(call, call.sp() + 0x118) = 0, word(call, call.sp() + 0x114) = 0;
        r[16].ud[0] = sx(call.sp() + 0x110);
        word(call, r[16].uw[0]) = 0;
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
        if (r[3].ud[0] == 0)
            goto still;
        r[2].ud[0] = 1;
        word(call, call.sp() + 0x54) = 1;
        if (call.callGuest(8, kRand, 0x164c7c))
            return;
    speedX:
        word(call, call.sp() + 0xa0) = spread(call, -0x7d70);
        if (call.callGuest(8, kRand, 0x164cac))
            return;
    lifeX:
        word(call, call.sp() + 0xb0) = life(call, -0x7f50);
        if (call.callGuest(8, kRand, 0x164cf8))
            return;
    speedZ:
        word(call, call.sp() + 0xa8) = spread(call, -0x7d70);
        if (call.callGuest(8, kRand, 0x164d28))
            return;
    lifeZ:
        word(call, call.sp() + 0xb8) = life(call, -0x7f50);
    still:
        r[2].ud[0] = 2;
        word(call, call.sp() + 0x100) = 2;
        r[2].ud[0] = 1;
        word(call, call.sp() + 0x104) = 1;
        fu[0] = constant(call, -0x7f80);
        word(call, call.sp() + 0x108) = fu[0];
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
        fu[0] = word(call, call.sp() + 0x84);
        fu[0] = bozo::fadd(call.ctx, fu[0], fu[1]);
        word(call, call.sp() + 0x84) = fu[0];
        fu[0] = constant(call, -0x7cd0);
        word(call, call.sp() + 0xd0) = fu[0], word(call, call.sp() + 0xd4) = fu[0];
        word(call, call.sp() + 0xc0) = fu[20], word(call, call.sp() + 0xc4) = fu[20];
        r[2].ud[0] = 0x78;
        word(call, call.sp() + 0x50) = 0x78;
        r[2].ud[0] = get(world().effectSmokeTex);
        word(call, call.sp() + 0x10c) = r[2].uw[0];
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
        word(call, call.sp() + 0x58) = kTen, word(call, call.sp() + 0x5c) = kTen;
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
        r[3].ud[0] = sx(r[3].uw[0] + r[8].uw[0]);
        r[3].ud[0] = remainder(call, r[3].uw[0], 7, 0x164f68);
        if (r[3].ud[0] != 0)
            goto done;
        word(call, call.sp() + 0x12c) = 0, word(call, call.sp() + 0x128) = 0, word(call, call.sp() + 0x124) = 0;
        r[16].ud[0] = sx(call.sp() + 0x120);
        word(call, r[16].uw[0]) = 0;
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
        word(call, call.sp() + 0x110) = 2;
        r[2].ud[0] = 1;
        word(call, call.sp() + 0x114) = 1;
        r[2].ud[0] = kHalf;
        word(call, call.sp() + 0x118) = kHalf;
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
        word(call, call.sp() + 0x90) = fu[0];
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
        word(call, call.sp() + 0x98) = fu[0];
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
        word(call, call.sp() + 0x94) = fu[0];
        fu[0] = constant(call, -0x7c88);
        word(call, call.sp() + 0xa4) = fu[0];
        r[2].ud[0] = kThirty;
        fu[1] = kThirty;
        fu[0] = bozo::fdiv(call.ctx, fu[22], fu[1]);
        word(call, call.sp() + 0xe0) = fu[0];
        fu[0] = bozo::fdiv(call.ctx, fu[23], fu[1]);
        word(call, call.sp() + 0xe4) = fu[0];
        fu[1] = constant(call, -0x7d64);
        fu[0] = bozo::fmul(call.ctx, fu[1], fu[22]);
        word(call, call.sp() + 0xd0) = fu[0];
        fu[0] = bozo::fmul(call.ctx, fu[1], fu[23]);
        word(call, call.sp() + 0xd4) = fu[0];
        r[2].ud[0] = 0x28;
        word(call, call.sp() + 0x60) = 0x28;
        r[2].ud[0] = get(world().effectSprayTex);
        word(call, call.sp() + 0x11c) = r[2].uw[0];
        r[2].ud[0] = 0x40;
        window(call, 0x140, 0, 0, 0x40, 0x40);
        r[2].ud[0] = kTen;
        word(call, call.sp() + 0x68) = kTen, word(call, call.sp() + 0x6c) = kTen;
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
        word(call, call.sp() + 0x11c) = 0, word(call, call.sp() + 0x118) = 0, word(call, call.sp() + 0x114) = 0;
        r[16].ud[0] = sx(call.sp() + 0x110);
        word(call, r[16].uw[0]) = 0;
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
        word(call, call.sp() + 0x100) = 2;
        r[3].ud[0] = 1;
        word(call, call.sp() + 0x104) = 1;
        r[2].ud[0] = kOne;
        word(call, call.sp() + 0x108) = kOne;
        word(call, call.sp() + 0x60) = 1;
        r[2].ud[0] = 0x28;
        word(call, call.sp() + 0x50) = 0x28;
        fu[0] = constant(call, -0x7d98);
        word(call, call.sp() + 0xd0) = fu[0], word(call, call.sp() + 0xd4) = fu[0], word(call, call.sp() + 0xd8) = fu[0];
        word(call, call.sp() + 0xc0) = 0, word(call, call.sp() + 0xc4) = 0, word(call, call.sp() + 0xc8) = 0;
        r[2].ud[0] = get(world().effectHamonTex);
        word(call, call.sp() + 0x10c) = r[2].uw[0];
        r[2].ud[0] = 0x20;
        window(call, 0x130, 0, 0, 0x20, 0x20);
        word(call, call.sp() + 0x58) = fu[20], word(call, call.sp() + 0x5c) = fu[20];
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
    DC_ROUTINE(0x1640c0, "Step__7CEffectFi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x16411c: goto L16411c;
        case 0x164130: goto L164130;
        case 0x16417c: goto L16417c;
        case 0x1641bc: goto L1641bc;
        case 0x1641fc: goto L1641fc;
        case 0x16427c: goto L16427c;
        case 0x1642bc: goto L1642bc;
        default: break;
        }
        call.open(0x30, saves);
        word(call, call.sp()) = f[20];
        r[16] = r[4];
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[4].uw[0])));
        if (r[3].ud[0] == 0)
            goto L164320;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[16].uw[0] + 0x2)));
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        half(call, r[16].uw[0] + 0x2) = static_cast<uint16_t>(r[2].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[16].uw[0] + 0x2)));
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[16].uw[0] + 0x4)));
        r[1].ud[0] = sd(r[2].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L164108;
        half(call, r[16].uw[0] + 0x2) = static_cast<uint16_t>(0);
        half(call, r[16].uw[0]) = static_cast<uint16_t>(0);
    L164108:
        r[4].ud[0] = sx(r[16].uw[0] + 0x20);
        r[5] = r[4];
        r[6].ud[0] = sx(r[16].uw[0] + 0x30);
        if (call.callGuest(8, 0x1217a0, 0x16411c)) // sceVu0AddVector
            return;
    L16411c:
        r[4].ud[0] = sx(r[16].uw[0] + 0x30);
        r[5] = r[4];
        r[6].ud[0] = sx(r[16].uw[0] + 0x40);
        if (call.callGuest(8, 0x1217a0, 0x164130)) // sceVu0AddVector
            return;
    L164130:
        r[3].ud[0] = sx(word(call, r[16].uw[0] + 0x10));
        r[3].ud[0] = r[3].ud[0] & 0x1;
        if (r[3].ud[0] == 0)
            goto L164210;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[16].uw[0] + 0x2)));
        f[0] = r[3].uw[0];
        f[20] = bozo::ps2f::fromInt(f[0]);
        f[1] = word(call, r[16].uw[0] + 0x50);
        f[0] = 0;
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L164190;
        }
        f[0] = word(call, r[16].uw[0] + 0x60);
        f[12] = bozo::fmul(call.ctx, f[20], f[0]);
        if (call.callGuest(8, 0x123e40, 0x16417c)) // Sinf
            return;
    L16417c:
        f[1] = word(call, r[16].uw[0] + 0x50);
        f[1] = bozo::fmul(call.ctx, f[1], f[0]);
        f[0] = word(call, r[16].uw[0] + 0x20);
        f[0] = bozo::fadd(call.ctx, f[0], f[1]);
        word(call, r[16].uw[0] + 0x20) = f[0];
    L164190:
        f[1] = word(call, r[16].uw[0] + 0x54);
        f[0] = 0;
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L1641d0;
        }
        f[0] = word(call, r[16].uw[0] + 0x64);
        f[12] = bozo::fmul(call.ctx, f[20], f[0]);
        if (call.callGuest(8, 0x123e40, 0x1641bc)) // Sinf
            return;
    L1641bc:
        f[1] = word(call, r[16].uw[0] + 0x54);
        f[1] = bozo::fmul(call.ctx, f[1], f[0]);
        f[0] = word(call, r[16].uw[0] + 0x24);
        f[0] = bozo::fadd(call.ctx, f[0], f[1]);
        word(call, r[16].uw[0] + 0x24) = f[0];
    L1641d0:
        f[1] = word(call, r[16].uw[0] + 0x58);
        f[0] = 0;
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L164210;
        }
        f[0] = word(call, r[16].uw[0] + 0x68);
        f[12] = bozo::fmul(call.ctx, f[20], f[0]);
        if (call.callGuest(8, 0x123e40, 0x1641fc)) // Sinf
            return;
    L1641fc:
        f[1] = word(call, r[16].uw[0] + 0x58);
        f[1] = bozo::fmul(call.ctx, f[1], f[0]);
        f[0] = word(call, r[16].uw[0] + 0x28);
        f[0] = bozo::fadd(call.ctx, f[0], f[1]);
        word(call, r[16].uw[0] + 0x28) = f[0];
    L164210:
        f[1] = word(call, r[16].uw[0] + 0x90);
        f[0] = word(call, r[16].uw[0] + 0x80);
        f[0] = bozo::fadd(call.ctx, f[0], f[1]);
        word(call, r[16].uw[0] + 0x80) = f[0];
        f[1] = word(call, r[16].uw[0] + 0x94);
        f[0] = word(call, r[16].uw[0] + 0x84);
        f[0] = bozo::fadd(call.ctx, f[0], f[1]);
        word(call, r[16].uw[0] + 0x84) = f[0];
        r[3].ud[0] = sx(word(call, r[16].uw[0] + 0x70));
        r[3].ud[0] = r[3].ud[0] & 0x1;
        if (r[3].ud[0] == 0)
            goto L1642d0;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[16].uw[0] + 0x2)));
        f[0] = r[3].uw[0];
        f[20] = bozo::ps2f::fromInt(f[0]);
        f[1] = word(call, r[16].uw[0] + 0xa0);
        f[0] = 0;
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L164290;
        }
        f[0] = word(call, r[16].uw[0] + 0xb0);
        f[12] = bozo::fmul(call.ctx, f[20], f[0]);
        if (call.callGuest(8, 0x123e40, 0x16427c)) // Sinf
            return;
    L16427c:
        f[1] = word(call, r[16].uw[0] + 0xa0);
        f[1] = bozo::fmul(call.ctx, f[1], f[0]);
        f[0] = word(call, r[16].uw[0] + 0x80);
        f[0] = bozo::fadd(call.ctx, f[0], f[1]);
        word(call, r[16].uw[0] + 0x80) = f[0];
    L164290:
        f[1] = word(call, r[16].uw[0] + 0xa4);
        f[0] = 0;
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L1642d0;
        }
        f[0] = word(call, r[16].uw[0] + 0xb4);
        f[12] = bozo::fmul(call.ctx, f[20], f[0]);
        if (call.callGuest(8, 0x123e40, 0x1642bc)) // Sinf
            return;
    L1642bc:
        f[1] = word(call, r[16].uw[0] + 0xa4);
        f[1] = bozo::fmul(call.ctx, f[1], f[0]);
        f[0] = word(call, r[16].uw[0] + 0x84);
        f[0] = bozo::fadd(call.ctx, f[0], f[1]);
        word(call, r[16].uw[0] + 0x84) = f[0];
    L1642d0:
        f[1] = word(call, r[16].uw[0] + 0xc8);
        f[0] = word(call, r[16].uw[0] + 0xc4);
        f[1] = bozo::fadd(call.ctx, f[0], f[1]);
        word(call, r[16].uw[0] + 0xc4) = f[1];
        f[0] = 0;
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L1642fc;
        }
        word(call, r[16].uw[0] + 0xc4) = 0;
    L1642fc:
        f[1] = word(call, r[16].uw[0] + 0xc4);
        r[3].ud[0] = 0x3f800000;
        f[0] = r[3].uw[0];
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L164320;
        }
        word(call, r[16].uw[0] + 0xc4) = r[3].uw[0];
    L164320:
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1640c0, 0x16411c, 0x164130, 0x16417c, 0x1641bc, 0x1641fc, 0x16427c, 0x1642bc);

    // CEffectParam::Initialize(): it calls sceVu0CopyVector.
    DC_ROUTINE(0x164770, "Initialize__12CEffectParamFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1647c8: goto L1647c8;
        case 0x1647d8: goto L1647d8;
        case 0x1647e8: goto L1647e8;
        case 0x1647f8: goto L1647f8;
        case 0x164814: goto L164814;
        case 0x164824: goto L164824;
        case 0x164834: goto L164834;
        default: break;
        }
        call.open(0x30, saves);
        r[16] = r[4];
        word(call, r[4].uw[0]) = 0;
        word(call, r[4].uw[0] + 0x10) = 0;
        word(call, r[4].uw[0] + 0x4) = 0;
        word(call, r[4].uw[0] + 0x14) = 0;
        word(call, r[4].uw[0] + 0xb0) = 0;
        r[2].ud[0] = 0x3f800000;
        word(call, r[4].uw[0] + 0xb8) = r[2].uw[0];
        word(call, r[4].uw[0] + 0xb4) = 0;
        word(call, r[4].uw[0] + 0xc) = 0;
        word(call, r[4].uw[0] + 0x8) = 0;
        word(call, r[4].uw[0] + 0x2c) = 0;
        word(call, r[4].uw[0] + 0x28) = 0;
        word(call, r[4].uw[0] + 0x24) = 0;
        word(call, r[4].uw[0] + 0x20) = 0;
        r[4].ud[0] = sx(r[16].uw[0] + 0x30);
        r[5].ud[0] = sx(r[16].uw[0] + 0x20);
        if (call.callGuest(8, 0x121830, 0x1647c8)) // sceVu0CopyVector
            return;
    L1647c8:
        r[4].ud[0] = sx(r[16].uw[0] + 0x40);
        r[5].ud[0] = sx(r[16].uw[0] + 0x20);
        if (call.callGuest(8, 0x121830, 0x1647d8)) // sceVu0CopyVector
            return;
    L1647d8:
        r[4].ud[0] = sx(r[16].uw[0] + 0x50);
        r[5].ud[0] = sx(r[16].uw[0] + 0x20);
        if (call.callGuest(8, 0x121830, 0x1647e8)) // sceVu0CopyVector
            return;
    L1647e8:
        r[4].ud[0] = sx(r[16].uw[0] + 0x60);
        r[5].ud[0] = sx(r[16].uw[0] + 0x20);
        if (call.callGuest(8, 0x121830, 0x1647f8)) // sceVu0CopyVector
            return;
    L1647f8:
        r[2].ud[0] = 0x3f800000;
        word(call, r[16].uw[0] + 0x74) = r[2].uw[0];
        word(call, r[16].uw[0] + 0x70) = r[2].uw[0];
        r[4].ud[0] = sx(r[16].uw[0] + 0x80);
        r[5].ud[0] = sx(r[16].uw[0] + 0x20);
        if (call.callGuest(8, 0x121830, 0x164814)) // sceVu0CopyVector
            return;
    L164814:
        r[4].ud[0] = sx(r[16].uw[0] + 0x90);
        r[5].ud[0] = sx(r[16].uw[0] + 0x20);
        if (call.callGuest(8, 0x121830, 0x164824)) // sceVu0CopyVector
            return;
    L164824:
        r[4].ud[0] = sx(r[16].uw[0] + 0xa0);
        r[5].ud[0] = sx(r[16].uw[0] + 0x20);
        if (call.callGuest(8, 0x121830, 0x164834)) // sceVu0CopyVector
            return;
    L164834:
        word(call, r[16].uw[0] + 0xbc) = 0;
        word(call, call.sp() + 0x20) = 0;
        word(call, call.sp() + 0x24) = 0;
        word(call, call.sp() + 0x28) = 0;
        word(call, call.sp() + 0x2c) = 0;
        r[3].ud[0] = sx(call.sp() + 0x20);
        lq(call.ram, r[3].uw[0], &r[3]);
        sq(call.ram, (r[16].uw[0] + 0xc0), &r[3]);
        word(call, r[16].uw[0] + 0xd4) = 0;
        word(call, r[16].uw[0] + 0xd0) = 0;
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x164770, 0x1647c8, 0x1647d8, 0x1647e8, 0x1647f8, 0x164814, 0x164824, 0x164834);

    // CEffect::Initialize(): it calls sceVu0CopyVector.
    DC_ROUTINE(0x164870, "Initialize__7CEffectFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1648d4: goto L1648d4;
        case 0x1648e4: goto L1648e4;
        case 0x1648f4: goto L1648f4;
        case 0x164904: goto L164904;
        case 0x164920: goto L164920;
        case 0x164930: goto L164930;
        case 0x164940: goto L164940;
        default: break;
        }
        call.open(0x30, saves);
        r[16] = r[4];
        half(call, r[4].uw[0]) = static_cast<uint16_t>(0);
        half(call, r[4].uw[0] + 0x2) = static_cast<uint16_t>(0);
        half(call, r[4].uw[0] + 0x4) = static_cast<uint16_t>(0);
        half(call, r[4].uw[0] + 0x6) = static_cast<uint16_t>(0);
        word(call, r[4].uw[0] + 0x10) = 0;
        word(call, r[4].uw[0] + 0x70) = 0;
        word(call, r[4].uw[0] + 0xc0) = 0;
        r[2].ud[0] = 0x3f800000;
        word(call, r[4].uw[0] + 0xc4) = r[2].uw[0];
        word(call, r[4].uw[0] + 0xcc) = 0;
        word(call, r[4].uw[0] + 0xc8) = 0;
        word(call, r[4].uw[0] + 0xc) = 0;
        word(call, r[4].uw[0] + 0x8) = 0;
        word(call, r[4].uw[0] + 0x2c) = 0;
        word(call, r[4].uw[0] + 0x28) = 0;
        word(call, r[4].uw[0] + 0x24) = 0;
        word(call, r[4].uw[0] + 0x20) = 0;
        r[4].ud[0] = sx(r[16].uw[0] + 0x30);
        r[5].ud[0] = sx(r[16].uw[0] + 0x20);
        if (call.callGuest(8, 0x121830, 0x1648d4)) // sceVu0CopyVector
            return;
    L1648d4:
        r[4].ud[0] = sx(r[16].uw[0] + 0x40);
        r[5].ud[0] = sx(r[16].uw[0] + 0x20);
        if (call.callGuest(8, 0x121830, 0x1648e4)) // sceVu0CopyVector
            return;
    L1648e4:
        r[4].ud[0] = sx(r[16].uw[0] + 0x50);
        r[5].ud[0] = sx(r[16].uw[0] + 0x20);
        if (call.callGuest(8, 0x121830, 0x1648f4)) // sceVu0CopyVector
            return;
    L1648f4:
        r[4].ud[0] = sx(r[16].uw[0] + 0x60);
        r[5].ud[0] = sx(r[16].uw[0] + 0x20);
        if (call.callGuest(8, 0x121830, 0x164904)) // sceVu0CopyVector
            return;
    L164904:
        r[2].ud[0] = 0x3f800000;
        word(call, r[16].uw[0] + 0x84) = r[2].uw[0];
        word(call, r[16].uw[0] + 0x80) = r[2].uw[0];
        r[4].ud[0] = sx(r[16].uw[0] + 0x90);
        r[5].ud[0] = sx(r[16].uw[0] + 0x20);
        if (call.callGuest(8, 0x121830, 0x164920)) // sceVu0CopyVector
            return;
    L164920:
        r[4].ud[0] = sx(r[16].uw[0] + 0xa0);
        r[5].ud[0] = sx(r[16].uw[0] + 0x20);
        if (call.callGuest(8, 0x121830, 0x164930)) // sceVu0CopyVector
            return;
    L164930:
        r[4].ud[0] = sx(r[16].uw[0] + 0xb0);
        r[5].ud[0] = sx(r[16].uw[0] + 0x20);
        if (call.callGuest(8, 0x121830, 0x164940)) // sceVu0CopyVector
            return;
    L164940:
        word(call, r[16].uw[0] + 0xd0) = 0;
        word(call, call.sp() + 0x20) = 0;
        word(call, call.sp() + 0x24) = 0;
        word(call, call.sp() + 0x28) = 0;
        word(call, call.sp() + 0x2c) = 0;
        r[3].ud[0] = sx(call.sp() + 0x20);
        lq(call.ram, r[3].uw[0], &r[3]);
        sq(call.ram, (r[16].uw[0] + 0xe0), &r[3]);
        word(call, r[16].uw[0] + 0xf0) = 0;
        word(call, r[16].uw[0] + 0xf4) = 0;
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x164870, 0x1648d4, 0x1648e4, 0x1648f4, 0x164904, 0x164920, 0x164930, 0x164940);

    // CEffectGroup::EnterEffect(CEffectParam *): it calls CEffect::SetEffect.
    DC_ROUTINE(0x164980, "EnterEffect__12CEffectGroupFP12CEffectParam", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1649b8: goto L1649b8;
        case 0x164994: goto L164994;
        default: break;
        }
        call.open(0x10, saves);
        r[6] = {};
        goto L1649c8;
    L164994:
        r[3].ud[0] = sx(r[6].uw[0] << 8);
        r[2].ud[0] = sx(word(call, r[4].uw[0]));
        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0])));
        if (r[2].ud[0] != 0)
            goto L1649c4;
        r[4] = r[3];
        if (call.callGuest(8, 0x163ee0, 0x1649b8)) // CEffect::SetEffect
            return;
    L1649b8:
        r[2].ud[0] = 1;
        goto L1649dc;
    L1649c4:
        r[6].ud[0] = sx(r[6].uw[0] + 0x1);
    L1649c8:
        r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x4));
        r[2].ud[0] = sd(r[6].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x164994))
                return;
            goto L164994;
        }
        r[2] = {};
    L1649dc:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x164980, 0x1649b8, 0x164994);

    // CEffectGroup::Step(int): it calls CEffect::Step.
    DC_ROUTINE(0x1649f0, "Step__12CEffectGroupFi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x164a28: goto L164a28;
        case 0x164a10: goto L164a10;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = r[4];
        r[16] = {};
        goto L164a2c;
    L164a10:
        r[3].ud[0] = sx(r[16].uw[0] << 8);
        r[2].ud[0] = sx(word(call, r[17].uw[0]));
        r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x1640c0, 0x164a28)) // CEffect::Step
            return;
    L164a28:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L164a2c:
        r[3].ud[0] = sx(word(call, r[17].uw[0] + 0x4));
        r[3].ud[0] = sd(r[16].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x164a10))
                return;
            goto L164a10;
        }
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1649f0, 0x164a28, 0x164a10);

    // CEffectGroup::Draw(): it calls CEffect::Draw.
    DC_ROUTINE(0x164a60, "Draw__12CEffectGroupFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x164a94: goto L164a94;
        case 0x164a80: goto L164a80;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = r[4];
        r[16] = {};
        goto L164a98;
    L164a80:
        r[3].ud[0] = sx(r[16].uw[0] << 8);
        r[2].ud[0] = sx(word(call, r[17].uw[0]));
        r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        if (call.callGuest(8, 0x164340, 0x164a94)) // CEffect::Draw
            return;
    L164a94:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L164a98:
        r[3].ud[0] = sx(word(call, r[17].uw[0] + 0x4));
        r[3].ud[0] = sd(r[16].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x164a80))
                return;
            goto L164a80;
        }
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x164a60, 0x164a94, 0x164a80);

    // CEffectGroup::Clear(): it calls CEffect::Initialize.
    DC_ROUTINE(0x164ac0, "Clear__12CEffectGroupFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x164af4: goto L164af4;
        case 0x164ae0: goto L164ae0;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = r[4];
        r[16] = {};
        goto L164af8;
    L164ae0:
        r[3].ud[0] = sx(r[16].uw[0] << 8);
        r[2].ud[0] = sx(word(call, r[17].uw[0]));
        r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        if (call.callGuest(8, 0x164870, 0x164af4)) // CEffect::Initialize
            return;
    L164af4:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L164af8:
        r[3].ud[0] = sx(word(call, r[17].uw[0] + 0x4));
        r[3].ud[0] = sd(r[16].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x164ae0))
                return;
            goto L164ae0;
        }
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x164ac0, 0x164af4, 0x164ae0);

    // CEffectGroup::Initialize(CEffect *, int): a leaf (no calls).
    DC_ROUTINE(0x164b20, "Initialize__12CEffectGroupFP7CEffecti", leaf, v0)
    {
        auto &r = call.ctx->r;
        word(call, r[4].uw[0]) = r[5].uw[0];
        word(call, r[4].uw[0] + 0x4) = r[6].uw[0];
        return;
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
        word(call, call.sp() + 0x4) = f[21];
        word(call, call.sp()) = f[20];
        r[17] = r[4];
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[4].uw[0])));
        if (r[3].ud[0] == 0)
            goto L164374;
        r[3].ud[0] = sx(word(call, r[17].uw[0] + 0xd0));
        if (r[3].ud[0] != 0)
            goto L16437c;
    L164374:
        goto L164744;
    L16437c:
        r[2].ud[0] = 0x3f800000;
        word(call, r[17].uw[0] + 0x2c) = r[2].uw[0];
        f[1] = word(call, r[17].uw[0] + 0x80);
        f[0] = word(call, r[17].uw[0] + 0x8);
        f[20] = bozo::fmul(call.ctx, f[1], f[0]);
        f[1] = word(call, r[17].uw[0] + 0x84);
        f[0] = word(call, r[17].uw[0] + 0xc);
        f[21] = bozo::fmul(call.ctx, f[1], f[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[17].uw[0] + 0x6)));
        if (r[2].ud[0] == 0)
            goto L164498;
        r[16] = {};
        goto L1643d0;
    L1643b4:
        r[2].ud[0] = sx(r[16].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
        r[4].ud[0] = sx(r[2].uw[0] + 0xa0);
        r[5].ud[0] = sx(r[17].uw[0] + 0x20);
        if (call.callGuest(8, 0x121830, 0x1643cc)) // sceVu0CopyVector
            return;
    L1643cc:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1643d0:
        r[2].ud[0] = sd(r[16].ud[0]) < 4 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1643b4))
                return;
            goto L1643b4;
        }
        r[2].ud[0] = 0x40000000;
        f[1] = r[2].uw[0];
        f[2] = bozo::fdiv(call.ctx, f[20], f[1]);
        f[0] = word(call, call.sp() + 0xa0);
        f[0] = bozo::fsub(call.ctx, f[0], f[2]);
        word(call, call.sp() + 0xa0) = f[0];
        f[1] = bozo::fdiv(call.ctx, f[21], f[1]);
        f[0] = word(call, call.sp() + 0xa8);
        f[0] = bozo::fsub(call.ctx, f[0], f[1]);
        word(call, call.sp() + 0xa8) = f[0];
        f[0] = word(call, call.sp() + 0xb0);
        f[0] = bozo::fadd(call.ctx, f[0], f[2]);
        word(call, call.sp() + 0xb0) = f[0];
        f[0] = word(call, call.sp() + 0xb8);
        f[0] = bozo::fsub(call.ctx, f[0], f[1]);
        word(call, call.sp() + 0xb8) = f[0];
        f[0] = word(call, call.sp() + 0xc0);
        f[0] = bozo::fsub(call.ctx, f[0], f[2]);
        word(call, call.sp() + 0xc0) = f[0];
        f[0] = word(call, call.sp() + 0xc8);
        f[0] = bozo::fadd(call.ctx, f[0], f[1]);
        word(call, call.sp() + 0xc8) = f[0];
        f[0] = word(call, call.sp() + 0xd0);
        f[0] = bozo::fadd(call.ctx, f[0], f[2]);
        word(call, call.sp() + 0xd0) = f[0];
        f[0] = word(call, call.sp() + 0xd8);
        f[0] = bozo::fadd(call.ctx, f[0], f[1]);
        word(call, call.sp() + 0xd8) = f[0];
        r[16] = {};
        goto L164484;
    L16445c:
        r[2].ud[0] = sx(r[16].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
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
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x16445c))
                return;
            goto L16445c;
        }
        goto L1644c0;
    L164498:
        r[4].ud[0] = sx(call.sp() + 0x40);
        r[5].ud[0] = sx(call.sp() + 0x50);
        r[6].ud[0] = sx(r[17].uw[0] + 0x20);
        f[12] = f[20];
        f[13] = f[21];
        r[7] = {};
        if (call.callGuest(8, 0x12e740, 0x1644b8)) // MGRotTransPers3DSprite
            return;
    L1644b8:
        if (r[2].ud[0] == 0)
            goto L164744;
    L1644c0:
        r[2].ud[0] = sx(word(call, r[17].uw[0] + 0xcc));
        if (r[2].ud[0] == 0)
            goto L1645f4;
        r[4].ud[0] = sx(call.sp() + 0xf8);
        r[2].ud[0] = dword(call, call.gpRelative(-0x7410));
        dword(call, r[4].uw[0]) = r[2].ud[0];
        r[3].ud[0] = sx(call.sp() + 0x100);
        r[2].ud[0] = dword(call, call.gpRelative(-0x7408));
        dword(call, r[3].uw[0]) = r[2].ud[0];
        r[5].ud[0] = byte(call, call.sp() + 0xfc);
        r[3].ud[0] = 0 + 0x1;
        r[2].ud[0] = sx(0xfffffffe);
        r[2].ud[0] = r[5].ud[0] & r[2].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        byte(call, call.sp() + 0xfc) = static_cast<uint8_t>(r[2].uw[0]);
        if (call.callGuest(8, 0x12eec0, 0x164504)) // MGSetGsZBUF
            return;
    L164504:
        r[2].ud[0] = sx(word(call, r[17].uw[0] + 0xcc));
        r[2].ud[0] = r[2].ud[0] & 0x1;
        if (r[2].ud[0] == 0)
            goto L164574;
        r[3].ud[0] = byte(call, call.sp() + 0x100);
        r[5].ud[0] = 0 & 0x3;
        r[2].ud[0] = sx(0xfffffffc);
        r[2].ud[0] = r[3].ud[0] & r[2].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[5].ud[0];
        byte(call, call.sp() + 0x100) = static_cast<uint8_t>(r[2].uw[0]);
        r[4].ud[0] = byte(call, call.sp() + 0x100);
        r[3].ud[0] = 0 + 0x8;
        r[2].ud[0] = sx(0xfffffff3);
        r[2].ud[0] = r[4].ud[0] & r[2].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        byte(call, call.sp() + 0x100) = static_cast<uint8_t>(r[2].uw[0]);
        r[4].ud[0] = byte(call, call.sp() + 0x100);
        r[3].ud[0] = sx(r[5].uw[0] << 4);
        r[2].ud[0] = sx(0xffffffcf);
        r[2].ud[0] = r[4].ud[0] & r[2].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        byte(call, call.sp() + 0x100) = static_cast<uint8_t>(r[2].uw[0]);
        r[4].ud[0] = byte(call, call.sp() + 0x100);
        r[3].ud[0] = 0 + 0x40;
        r[2].ud[0] = sx(0xffffff3f);
        r[2].ud[0] = r[4].ud[0] & r[2].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        byte(call, call.sp() + 0x100) = static_cast<uint8_t>(r[2].uw[0]);
    L164574:
        r[2].ud[0] = sx(word(call, r[17].uw[0] + 0xcc));
        r[2].ud[0] = r[2].ud[0] & 0x2;
        if (r[2].ud[0] == 0)
            goto L1645e8;
        r[4].ud[0] = byte(call, call.sp() + 0x100);
        r[3].ud[0] = 0 + 0x2;
        r[2].ud[0] = sx(0xfffffffc);
        r[2].ud[0] = r[4].ud[0] & r[2].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        byte(call, call.sp() + 0x100) = static_cast<uint8_t>(r[2].uw[0]);
        r[4].ud[0] = byte(call, call.sp() + 0x100);
        r[5].ud[0] = 0 & 0x3;
        r[3].ud[0] = sx(r[5].uw[0] << 2);
        r[2].ud[0] = sx(0xfffffff3);
        r[2].ud[0] = r[4].ud[0] & r[2].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        byte(call, call.sp() + 0x100) = static_cast<uint8_t>(r[2].uw[0]);
        r[4].ud[0] = byte(call, call.sp() + 0x100);
        r[3].ud[0] = sx(r[5].uw[0] << 4);
        r[2].ud[0] = sx(0xffffffcf);
        r[2].ud[0] = r[4].ud[0] & r[2].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        byte(call, call.sp() + 0x100) = static_cast<uint8_t>(r[2].uw[0]);
        r[4].ud[0] = byte(call, call.sp() + 0x100);
        r[3].ud[0] = 0 + 0x40;
        r[2].ud[0] = sx(0xffffff3f);
        r[2].ud[0] = r[4].ud[0] & r[2].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        byte(call, call.sp() + 0x100) = static_cast<uint8_t>(r[2].uw[0]);
    L1645e8:
        r[4].ud[0] = sx(call.sp() + 0x100);
        if (call.callGuest(8, 0x12ef90, 0x1645f4)) // MGSetGsALPHA
            return;
    L1645f4:
        r[16].ud[0] = sx(word(call, r[17].uw[0] + 0xd0));
        r[2].ud[0] = sx(word(call, r[17].uw[0] + 0xe0));
        word(call, call.sp() + 0xe0) = r[2].uw[0];
        r[2].ud[0] = sx(word(call, r[17].uw[0] + 0xe4));
        word(call, call.sp() + 0xe4) = r[2].uw[0];
        r[2].ud[0] = sx(word(call, r[17].uw[0] + 0xe8));
        word(call, call.sp() + 0xe8) = r[2].uw[0];
        r[2].ud[0] = sx(word(call, r[17].uw[0] + 0xec));
        word(call, call.sp() + 0xec) = r[2].uw[0];
        r[6].ud[0] = sx(word(call, r[17].uw[0] + 0xf0));
        if (r[6].ud[0] == 0)
            goto L16468c;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[17].uw[0] + 0x2)));
        r[2].ud[0] = sx(word(call, r[17].uw[0] + 0xf4));
        if (sd(r[2].ud[0]) <= 0)
            goto L164648;
        bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
        if (r[2].ud[0] != 0)
            goto L164644;
        call.ctx->pc = 0x164640; bozo_break(call.ram, call.ctx, call.rt, 0x7);
    L164644:
        r[3].ud[0] = call.ctx->hi;
    L164648:
        goto L164684;
    L164650:
        r[2].ud[0] = sx(word(call, r[6].uw[0]));
        r[1].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L16467c;
        r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x4));
        word(call, r[17].uw[0] + 0xd0) = r[2].uw[0];
        r[3].ud[0] = sx(call.sp() + 0xe0);
        lq(call.ram, (r[6].uw[0] + 0x10), &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        goto L16468c;
    L16467c:
        r[6].ud[0] = sx(word(call, r[6].uw[0] + 0x20));
    L164684:
        if (r[6].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x164650))
                return;
            goto L164650;
        }
    L16468c:
        r[2].ud[0] = sx(call.sp() + 0x10c);
        f[0] = gpWord(call, -0x78f0);
        word(call, r[2].uw[0]) = f[0];
        r[2].ud[0] = 0x43000000;
        f[1] = r[2].uw[0];
        f[0] = word(call, r[17].uw[0] + 0xc4);
        f[12] = bozo::fmul(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x1646b0)) // fptosi
            return;
    L1646b0:
        byte(call, call.sp() + 0x10f) = static_cast<uint8_t>(r[2].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[17].uw[0] + 0x6)));
        if (r[2].ud[0] == 0)
            goto L1646f8;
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
        goto L164720;
    L1646f8:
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
    L164720:
        r[3].ud[0] = sx(word(call, r[17].uw[0] + 0xcc));
        if (r[3].ud[0] == 0)
            goto L164744;
        r[4] = {};
        if (call.callGuest(8, 0x12eec0, 0x164738)) // MGSetGsZBUF
            return;
    L164738:
        r[4] = {};
        if (call.callGuest(8, 0x12ef90, 0x164744)) // MGSetGsALPHA
            return;
    L164744:
        f[21] = word(call, call.sp() + 0x4);
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0x110, saves);
    }
    DC_RESUMES(0x164340, 0x1643cc, 0x1643b4, 0x164478, 0x16445c, 0x1644b8, 0x164504, 0x1645f4, 0x164650, 0x1646b0,
               0x1646c8, 0x1646f0, 0x164700, 0x164720, 0x164738, 0x164744);
}
