// Motion: the quaternion blend the animation code runs for every bone, every frame.
#include "dc/decomp/ps2float.h"
#include "dc/decomp/routine.h"

#include <cstdint>
#include <initializer_list>
#include <utility>

namespace dc::game
{
    using namespace decomp;

    namespace
    {
        constexpr uint32_t kAcosf = 0x11dc40, kSinf = 0x11d8a0; // libm, single precision (guest code)
        constexpr int16_t kSlerpLinear = -0x7f5c;               // gp: the 1 - cos below which the blend is linear
        constexpr uint32_t kOne = 0x3f800000;

        float f(const Call &call, int i) { return ps2::value(call.ctx->fu[i]); }
        void setF(const Call &call, int i, float v) { call.ctx->fu[i] = ps2::bits(v); }
        float word(const Call &call, uint32_t address) { return ps2::value(*Ptr<uint32_t>{call.ram, address}); }
        // FPU MADD: the product rounded, then the FPU's (truncating) sum.
        float madd(float acc, float a, float b) { return ps2::add(acc, ps2::mul(a, b)); }
        // DIV.S: a zero divisor leaves FCR31's "division by zero seen" flag.
        float fdiv(const Call &call, float a, float b)
        {
            if (bozo::ps2f::isZero(ps2::bits(b)))
                call.ctx->fcr31 |= bozo::ps2f::kFlagDivZeroSeen;
            return ps2::div(a, b);
        }
        constexpr std::initializer_list<Call::Save> kSlerpSaves = {{31, 0x40}, {17, 0x30}, {16, 0x20}};
    }

    // void QuatSlerp(float *a, float *b, float t, float *out): out = a * (1 - t) + b * t along the arc (sin weights),
    // or linearly when a and b are within the threshold. The quaternions are (w, x, y, z), and the original negates
    // a.w and b.w in place first (the callers' data keep that); b is taken negated whole when the dot is below 0.
    // Its registers: s1 a, s0 out; f25 t, then b's weight; f21-f24 b (x, y, z, w); f26 the angle, f27 1/sin(angle),
    // f20 a's weight. Calls acosf, then sinf three times (each a label).
    DC_ROUTINE(0x147b70, "QuatSlerp__FPfPffPf", calls, none)
    {
        auto &r = call.ctx->r;
        auto &fu = call.ctx->fu;
        switch (call.from)
        {
        case 0x147c58: goto angle;
        case 0x147c68: goto sinAngle;
        case 0x147c88: goto aWeight;
        case 0x147c98: goto bWeight;
        default: break;
        }
        call.open(0x50, kSlerpSaves);
        for (int i = 0; i < 8; ++i)
            *Ptr<uint32_t>{call.ram, call.sp() + 4 * i} = fu[20 + i];
        r[17] = r[4], fu[25] = fu[12], r[16] = r[6];
        {
            const uint32_t a = r[4].uw[0], b = r[5].uw[0];
            *Ptr<uint32_t>{call.ram, a} ^= 0x80000000u;
            *Ptr<uint32_t>{call.ram, b} ^= 0x80000000u;
            fu[21] = *Ptr<uint32_t>{call.ram, b + 4};
            fu[22] = *Ptr<uint32_t>{call.ram, b + 8};
            fu[23] = *Ptr<uint32_t>{call.ram, b + 12};
            fu[24] = *Ptr<uint32_t>{call.ram, b};
            const float xy = madd(ps2::mul(word(call, a + 4), f(call, 21)), word(call, a + 8), f(call, 22));
            setF(call, 1, xy);
            call.ctx->facc = ps2::bits(ps2::add(ps2::mul(word(call, a + 12), f(call, 23)), xy));
            setF(call, 12, madd(ps2::value(call.ctx->facc), word(call, a), f(call, 24)));
            fu[0] = 0;
            const bool below = ps2::less(f(call, 12), 0.0f);
            call.leaveCondition(below);
            if (below)
                for (int i : {12, 21, 22, 23, 24})
                    fu[i] ^= 0x80000000u;
        }
        call.leave(3, kOne);
        fu[2] = kOne;
        setF(call, 1, ps2::sub(1.0f, f(call, 12)));
        fu[0] = *Ptr<uint32_t>{call.ram, call.gpRelative(kSlerpLinear)};
        {
            const bool linear = ps2::lessEqual(f(call, 1), f(call, 0));
            call.leaveCondition(linear);
            if (linear)
            {
                setF(call, 20, ps2::sub(1.0f, f(call, 25)));
                goto blend;
            }
        }
        if (call.callGuest(8, kAcosf, 0x147c58)) // acosf(dot)
            return;
    angle:
        fu[26] = fu[0], fu[12] = fu[26];
        if (call.callGuest(8, kSinf, 0x147c68)) // sinf(angle)
            return;
    sinAngle:
        call.leave(2, kOne);
        fu[1] = kOne;
        setF(call, 27, fdiv(call, 1.0f, f(call, 0)));
        setF(call, 0, ps2::sub(1.0f, f(call, 25)));
        setF(call, 12, ps2::mul(f(call, 0), f(call, 26)));
        if (call.callGuest(8, kSinf, 0x147c88)) // sinf((1 - t) * angle)
            return;
    aWeight:
        setF(call, 20, ps2::mul(f(call, 27), f(call, 0)));
        setF(call, 12, ps2::mul(f(call, 25), f(call, 26)));
        if (call.callGuest(8, kSinf, 0x147c98)) // sinf(t * angle)
            return;
    bWeight:
        setF(call, 25, ps2::mul(f(call, 27), f(call, 0)));
    blend:
        {
            const uint32_t a = r[17].uw[0], out = r[16].uw[0];
            for (const auto [o, fb] : {std::pair{4u, 21}, std::pair{8u, 22}, std::pair{12u, 23}, std::pair{0u, 24}})
            {
                const float acc = ps2::mul(f(call, 20), word(call, a + o));
                call.ctx->facc = ps2::bits(acc);
                setF(call, 0, madd(acc, f(call, 25), f(call, fb)));
                *Ptr<uint32_t>{call.ram, out + o} = fu[0];
            }
        }
        for (int i = 0; i < 8; ++i)
            fu[20 + i] = *Ptr<uint32_t>{call.ram, call.sp() + 4 * i};
        call.close(0x50, kSlerpSaves);
    }
    DC_RESUMES(0x147b70, 0x147c58, 0x147c68, 0x147c88, 0x147c98);
}
