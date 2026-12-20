// Motion: the quaternion blend the animation code runs for every bone, every frame.
#include "dc/decomp/ps2float.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"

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
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        constexpr uint32_t kAcosf = 0x11dc40, kSinf = 0x11d8a0; // libm, single precision (guest code)
        constexpr int16_t kSlerpLinear = -0x7f5c;               // gp: the 1 - cos below which the blend is linear
        constexpr uint32_t kOne = 0x3f800000;

        float f(const Call &call, int i) { return ps2::value(call.ctx->fu[i]); }
        void setF(const Call &call, int i, float v) { call.ctx->fu[i] = ps2::bits(v); }
        float fword(const Call &call, uint32_t address) { return ps2::value(*Ptr<uint32_t>{call.ram, address}); }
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
            const float xy = madd(ps2::mul(fword(call, a + 4), f(call, 21)), fword(call, a + 8), f(call, 22));
            setF(call, 1, xy);
            call.ctx->facc = ps2::bits(ps2::add(ps2::mul(fword(call, a + 12), f(call, 23)), xy));
            setF(call, 12, madd(ps2::value(call.ctx->facc), fword(call, a), f(call, 24)));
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
                const float acc = ps2::mul(f(call, 20), fword(call, a + o));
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

    // CSound::LoadHdBd_E(int, int, int, int): it calls ezMidi, sceSifInitIopHeap, sceSifFreeIopHeap, TransHdBd.
    DC_ROUTINE(0x146d70, "LoadHdBd_E__6CSoundFiiii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {21, 0x50}, {20, 0x40}, {19, 0x30},
                                                                    {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x146dc0: goto L146dc0;
        case 0x146dd8: goto L146dd8;
        case 0x146de0: goto L146de0;
        case 0x146df0: goto L146df0;
        case 0x146e28: goto L146e28;
        case 0x146e34: goto L146e34;
        case 0x146e04: goto L146e04;
        case 0x146e7c: goto L146e7c;
        case 0x146ea0: goto L146ea0;
        case 0x146eb0: goto L146eb0;
        case 0x146ec0: goto L146ec0;
        default: break;
        }
        call.open(0x70, saves);
        r[20] = r[5];
        r[19] = r[6];
        r[18] = r[7];
        r[17] = r[8];
        r[1].ud[0] = 0x1cf0000;
        r[2].ud[0] = sx(midiState(call.ram).bankEData);
        if (r[2].ud[0] != 0)
        {
            r[4].ud[0] = 0x8091;
            r[5] = {};
            if (call.callGuest(8, 0x147a00, 0x146dc0)) // ezMidi
                return;
        L146dc0:
            if (r[2].ud[0] != 0)
            {
                r[4].ud[0] = 0x21;
                r[5] = {};
                if (call.callGuest(8, 0x147a00, 0x146dd8)) // ezMidi
                    return;
            }
        L146dd8:
            if (call.callGuest(8, 0x118888, 0x146de0)) // sceSifInitIopHeap
                return;
        L146de0:
            r[1].ud[0] = 0x1cf0000;
            r[4].ud[0] = sx(midiState(call.ram).bankEData);
            if (call.callGuest(8, 0x118980, 0x146df0)) // sceSifFreeIopHeap
                return;
        L146df0:
            r[1].ud[0] = 0x1cf0000;
            midiState(call.ram).bankEData = 0;
            r[16] = {};
            goto L146e38;
        L146e04:
            r[3].ud[0] = sx(r[16].uw[0] << 2);
            r[2].ud[0] = 0x1cf0000;
            r[2].ud[0] = 0x1ce8348;
            r[21].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(word(call, r[21].uw[0]));
            if (r[2].ud[0] != 0)
            {
                if (call.callGuest(8, 0x118888, 0x146e28)) // sceSifInitIopHeap
                    return;
            L146e28:
                r[4].ud[0] = sx(word(call, r[21].uw[0]));
                if (call.callGuest(8, 0x118980, 0x146e34)) // sceSifFreeIopHeap
                    return;
            }
        L146e34:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L146e38:
            r[1].ud[0] = 0x1cf0000;
            r[2].ud[0] = sx(midiState(call.ram).bankECount);
            r[2].ud[0] = sd(r[16].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x146e04))
                    return;
                goto L146e04;
            }
            r[1].ud[0] = 0x1cf0000;
            midiState(call.ram).bankECount = 0;
        }
        r[1].ud[0] = 0x1cf0000;
        r[2].ud[0] = sx(midiState(call.ram).bankEOffset);
        r[1].ud[0] = 0x1cf0000;
        gBank(call.ram).fileOffset = r[2].uw[0];
        r[4] = r[20];
        r[5] = r[19];
        r[6] = r[18];
        r[7] = r[17];
        if (call.callGuest(8, 0x143ee0, 0x146e7c)) // TransHdBd
            return;
    L146e7c:
        r[1].ud[0] = 0x1cf0000;
        r[2].ud[0] = sx(gBank(call.ram).bodyAddr);
        r[1].ud[0] = 0x1cf0000;
        midiState(call.ram).bankEData = r[2].uw[0];
        r[2].ud[0] = 0x1cf0000;
        r[5].ud[0] = 0x1ce8200;
        r[4].ud[0] = 0x9051;
        if (call.callGuest(8, 0x147a00, 0x146ea0)) // ezMidi
            return;
    L146ea0:
        r[4].ud[0] = 0xa1;
        r[5].ud[0] = 0x3060;
        if (call.callGuest(8, 0x147a00, 0x146eb0)) // ezMidi
            return;
    L146eb0:
        r[4].ud[0] = 0xb1;
        r[5] = {};
        if (call.callGuest(8, 0x147a00, 0x146ec0)) // ezMidi
            return;
    L146ec0:
        r[2] = {};
        goto out;
    out:
        call.close(0x70, saves);
    }
    DC_RESUMES(0x146d70, 0x146dc0, 0x146dd8, 0x146de0, 0x146df0, 0x146e28, 0x146e34, 0x146e04, 0x146e7c, 0x146ea0,
               0x146eb0, 0x146ec0);

    // CSound::LoadHdBd_G(int, int, int, int): it calls ezMidi, sceSifInitIopHeap, sceSifFreeIopHeap, TransHdBd.
    DC_ROUTINE(0x146ef0, "LoadHdBd_G__6CSoundFiiii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {21, 0x50}, {20, 0x40}, {19, 0x30},
                                                                    {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x146f40: goto L146f40;
        case 0x146f48: goto L146f48;
        case 0x146f58: goto L146f58;
        case 0x146f90: goto L146f90;
        case 0x146f9c: goto L146f9c;
        case 0x146f6c: goto L146f6c;
        case 0x146ffc: goto L146ffc;
        case 0x147020: goto L147020;
        case 0x147030: goto L147030;
        case 0x147040: goto L147040;
        default: break;
        }
        call.open(0x70, saves);
        r[20] = r[5];
        r[19] = r[6];
        r[18] = r[7];
        r[17] = r[8];
        r[1].ud[0] = 0x1cf0000;
        r[2].ud[0] = sx(midiState(call.ram).bankGData);
        if (r[2].ud[0] != 0)
        {
            r[4].ud[0] = 0x2a;
            r[5] = {};
            if (call.callGuest(8, 0x147a00, 0x146f40)) // ezMidi
                return;
        L146f40:
            if (call.callGuest(8, 0x118888, 0x146f48)) // sceSifInitIopHeap
                return;
        L146f48:
            r[1].ud[0] = 0x1cf0000;
            r[4].ud[0] = sx(midiState(call.ram).bankGData);
            if (call.callGuest(8, 0x118980, 0x146f58)) // sceSifFreeIopHeap
                return;
        L146f58:
            r[1].ud[0] = 0x1cf0000;
            midiState(call.ram).bankGData = 0;
            r[16] = {};
            goto L146fa0;
        L146f6c:
            r[3].ud[0] = sx(r[16].uw[0] << 2);
            r[2].ud[0] = 0x1cf0000;
            r[2].ud[0] = 0x1ce83c8;
            r[21].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(word(call, r[21].uw[0]));
            if (r[2].ud[0] != 0)
            {
                if (call.callGuest(8, 0x118888, 0x146f90)) // sceSifInitIopHeap
                    return;
            L146f90:
                r[4].ud[0] = sx(word(call, r[21].uw[0]));
                if (call.callGuest(8, 0x118980, 0x146f9c)) // sceSifFreeIopHeap
                    return;
            }
        L146f9c:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L146fa0:
            r[1].ud[0] = 0x1cf0000;
            r[2].ud[0] = sx(midiState(call.ram).bankGCount);
            r[2].ud[0] = sd(r[16].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x146f6c))
                    return;
                goto L146f6c;
            }
            r[1].ud[0] = 0x1cf0000;
            midiState(call.ram).bankGCount = 0;
        }
        r[1].ud[0] = 0x1cf0000;
        r[3].ud[0] = sx(midiState(call.ram).bankIOffset);
        r[2].ud[0] = sx(r[17].uw[0] + 0x10);
        r[2].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
        r[1].ud[0] = 0x1cf0000;
        gBank(call.ram).fileOffset = r[2].uw[0];
        r[1].ud[0] = 0x1cf0000;
        r[2].ud[0] = sx(gBank(call.ram).fileOffset);
        r[1].ud[0] = 0x1cf0000;
        midiState(call.ram).bankGOffset = r[2].uw[0];
        r[4] = r[20];
        r[5] = r[19];
        r[6] = r[18];
        r[7] = r[17];
        if (call.callGuest(8, 0x143ee0, 0x146ffc)) // TransHdBd
            return;
    L146ffc:
        r[1].ud[0] = 0x1cf0000;
        r[2].ud[0] = sx(gBank(call.ram).bodyAddr);
        r[1].ud[0] = 0x1cf0000;
        midiState(call.ram).bankGData = r[2].uw[0];
        r[2].ud[0] = 0x1cf0000;
        r[5].ud[0] = 0x1ce8200;
        r[4].ud[0] = 0x905a;
        if (call.callGuest(8, 0x147a00, 0x147020)) // ezMidi
            return;
    L147020:
        r[4].ud[0] = 0xaa;
        r[5].ud[0] = 0x3040;
        if (call.callGuest(8, 0x147a00, 0x147030)) // ezMidi
            return;
    L147030:
        r[4].ud[0] = 0xba;
        r[5] = {};
        if (call.callGuest(8, 0x147a00, 0x147040)) // ezMidi
            return;
    L147040:
        r[2] = {};
        goto out;
    out:
        call.close(0x70, saves);
    }
    DC_RESUMES(0x146ef0, 0x146f40, 0x146f48, 0x146f58, 0x146f90, 0x146f9c, 0x146f6c, 0x146ffc, 0x147020, 0x147030,
               0x147040);

    // CSound::LoadHdBd_I(int, int, int, int): it calls ezMidi, sceSifInitIopHeap, sceSifFreeIopHeap, TransHdBd.
    DC_ROUTINE(0x147070, "LoadHdBd_I__6CSoundFiiii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {21, 0x50}, {20, 0x40}, {19, 0x30},
                                                                    {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1470c0: goto L1470c0;
        case 0x1470d8: goto L1470d8;
        case 0x1470e8: goto L1470e8;
        case 0x1470f0: goto L1470f0;
        case 0x147100: goto L147100;
        case 0x147110: goto L147110;
        case 0x147120: goto L147120;
        case 0x147170: goto L147170;
        case 0x14717c: goto L14717c;
        case 0x14714c: goto L14714c;
        case 0x1471cc: goto L1471cc;
        case 0x1471d8: goto L1471d8;
        case 0x1471a8: goto L1471a8;
        case 0x147228: goto L147228;
        case 0x14725c: goto L14725c;
        case 0x14726c: goto L14726c;
        case 0x14727c: goto L14727c;
        case 0x147290: goto L147290;
        case 0x1472a0: goto L1472a0;
        case 0x1472b0: goto L1472b0;
        default: break;
        }
        call.open(0x70, saves);
        r[20] = r[5];
        r[19] = r[6];
        r[18] = r[7];
        r[17] = r[8];
        r[1].ud[0] = 0x1cf0000;
        r[2].ud[0] = sx(midiState(call.ram).bankIData);
        if (r[2].ud[0] != 0)
        {
            r[4].ud[0] = 0x8092;
            r[5] = {};
            if (call.callGuest(8, 0x147a00, 0x1470c0)) // ezMidi
                return;
        L1470c0:
            if (r[2].ud[0] != 0)
            {
                r[4].ud[0] = 0x22;
                r[5] = {};
                if (call.callGuest(8, 0x147a00, 0x1470d8)) // ezMidi
                    return;
            }
        L1470d8:
            r[4].ud[0] = 0x2e;
            r[5] = {};
            if (call.callGuest(8, 0x147a00, 0x1470e8)) // ezMidi
                return;
        L1470e8:
            if (call.callGuest(8, 0x118888, 0x1470f0)) // sceSifInitIopHeap
                return;
        L1470f0:
            r[1].ud[0] = 0x1cf0000;
            r[4].ud[0] = sx(midiState(call.ram).bankIData);
            if (call.callGuest(8, 0x118980, 0x147100)) // sceSifFreeIopHeap
                return;
        L147100:
            r[1].ud[0] = 0x1cf0000;
            midiState(call.ram).bankIData = 0;
            if (call.callGuest(8, 0x118888, 0x147110)) // sceSifInitIopHeap
                return;
        L147110:
            r[1].ud[0] = 0x1cf0000;
            r[4].ud[0] = sx(midiState(call.ram).bankGData);
            if (call.callGuest(8, 0x118980, 0x147120)) // sceSifFreeIopHeap
                return;
        L147120:
            r[1].ud[0] = 0x1cf0000;
            midiState(call.ram).bankGData = 0;
            r[2].ud[0] = 0x160000;
            r[2].ud[0] = r[2].ud[0] | 0xe900;
            r[1].ud[0] = 0x1cf0000;
            midiState(call.ram).bankIOffset = r[2].uw[0];
            r[1].ud[0] = 0x1cf0000;
            midiState(call.ram).bankGOffset = r[2].uw[0];
            r[16] = {};
            goto L147180;
        L14714c:
            r[3].ud[0] = sx(r[16].uw[0] << 2);
            r[2].ud[0] = 0x1cf0000;
            r[2].ud[0] = 0x1ce8448;
            r[21].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(word(call, r[21].uw[0]));
            if (r[2].ud[0] != 0)
            {
                if (call.callGuest(8, 0x118888, 0x147170)) // sceSifInitIopHeap
                    return;
            L147170:
                r[4].ud[0] = sx(word(call, r[21].uw[0]));
                if (call.callGuest(8, 0x118980, 0x14717c)) // sceSifFreeIopHeap
                    return;
            }
        L14717c:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L147180:
            r[1].ud[0] = 0x1cf0000;
            r[2].ud[0] = sx(midiState(call.ram).bankICount);
            r[2].ud[0] = sd(r[16].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x14714c))
                    return;
                goto L14714c;
            }
            r[1].ud[0] = 0x1cf0000;
            midiState(call.ram).bankICount = 0;
            r[16] = {};
            goto L1471dc;
        L1471a8:
            r[3].ud[0] = sx(r[16].uw[0] << 2);
            r[2].ud[0] = 0x1cf0000;
            r[2].ud[0] = 0x1ce83c8;
            r[21].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(word(call, r[21].uw[0]));
            if (r[2].ud[0] != 0)
            {
                if (call.callGuest(8, 0x118888, 0x1471cc)) // sceSifInitIopHeap
                    return;
            L1471cc:
                r[4].ud[0] = sx(word(call, r[21].uw[0]));
                if (call.callGuest(8, 0x118980, 0x1471d8)) // sceSifFreeIopHeap
                    return;
            }
        L1471d8:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1471dc:
            r[1].ud[0] = 0x1cf0000;
            r[2].ud[0] = sx(midiState(call.ram).bankGCount);
            r[2].ud[0] = sd(r[16].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1471a8))
                    return;
                goto L1471a8;
            }
            r[1].ud[0] = 0x1cf0000;
            midiState(call.ram).bankGCount = 0;
        }
        r[1].ud[0] = 0x1cf0000;
        r[3].ud[0] = sx(midiState(call.ram).bankIOffset);
        r[2].ud[0] = sx(r[17].uw[0] + 0x10);
        r[2].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
        r[1].ud[0] = 0x1cf0000;
        gBank(call.ram).fileOffset = r[2].uw[0];
        r[4] = r[20];
        r[5] = r[19];
        r[6] = r[18];
        r[7] = r[17];
        if (call.callGuest(8, 0x143ee0, 0x147228)) // TransHdBd
            return;
    L147228:
        r[1].ud[0] = 0x1cf0000;
        r[2].ud[0] = sx(gBank(call.ram).fileOffset);
        r[1].ud[0] = 0x1cf0000;
        midiState(call.ram).bankIOffset = r[2].uw[0];
        r[1].ud[0] = 0x1cf0000;
        r[2].ud[0] = sx(gBank(call.ram).bodyAddr);
        r[1].ud[0] = 0x1cf0000;
        midiState(call.ram).bankIData = r[2].uw[0];
        r[2].ud[0] = 0x1cf0000;
        r[5].ud[0] = 0x1ce8200;
        r[4].ud[0] = 0x9052;
        if (call.callGuest(8, 0x147a00, 0x14725c)) // ezMidi
            return;
    L14725c:
        r[4].ud[0] = 0xa2;
        r[5].ud[0] = 0x3050;
        if (call.callGuest(8, 0x147a00, 0x14726c)) // ezMidi
            return;
    L14726c:
        r[4].ud[0] = 0xb2;
        r[5] = {};
        if (call.callGuest(8, 0x147a00, 0x14727c)) // ezMidi
            return;
    L14727c:
        r[2].ud[0] = 0x1cf0000;
        r[5].ud[0] = 0x1ce8200;
        r[4].ud[0] = 0x905e;
        if (call.callGuest(8, 0x147a00, 0x147290)) // ezMidi
            return;
    L147290:
        r[4].ud[0] = 0xae;
        r[5].ud[0] = 0x3040;
        if (call.callGuest(8, 0x147a00, 0x1472a0)) // ezMidi
            return;
    L1472a0:
        r[4].ud[0] = 0xbe;
        r[5] = {};
        if (call.callGuest(8, 0x147a00, 0x1472b0)) // ezMidi
            return;
    L1472b0:
        r[2] = {};
        goto out;
    out:
        call.close(0x70, saves);
    }
    DC_RESUMES(0x147070, 0x1470c0, 0x1470d8, 0x1470e8, 0x1470f0, 0x147100, 0x147110, 0x147120, 0x147170, 0x14717c,
               0x14714c, 0x1471cc, 0x1471d8, 0x1471a8, 0x147228, 0x14725c, 0x14726c, 0x14727c, 0x147290, 0x1472a0,
               0x1472b0);

    // CSound::LoadHdBd_M(int, int, int, int): it calls ezMidi, sceSifInitIopHeap, sceSifFreeIopHeap, TransHdBd.
    DC_ROUTINE(0x1472e0, "LoadHdBd_M__6CSoundFiiii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {21, 0x50}, {20, 0x40}, {19, 0x30},
                                                                    {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x147330: goto L147330;
        case 0x147338: goto L147338;
        case 0x147348: goto L147348;
        case 0x147380: goto L147380;
        case 0x14738c: goto L14738c;
        case 0x14735c: goto L14735c;
        case 0x1473d4: goto L1473d4;
        case 0x1473f8: goto L1473f8;
        case 0x147408: goto L147408;
        case 0x147418: goto L147418;
        default: break;
        }
        call.open(0x70, saves);
        r[20] = r[5];
        r[19] = r[6];
        r[18] = r[7];
        r[17] = r[8];
        r[1].ud[0] = 0x1cf0000;
        r[2].ud[0] = sx(midiState(call.ram).bankMData);
        if (r[2].ud[0] != 0)
        {
            r[4].ud[0] = 0x2d;
            r[5] = {};
            if (call.callGuest(8, 0x147a00, 0x147330)) // ezMidi
                return;
        L147330:
            if (call.callGuest(8, 0x118888, 0x147338)) // sceSifInitIopHeap
                return;
        L147338:
            r[1].ud[0] = 0x1cf0000;
            r[4].ud[0] = sx(midiState(call.ram).bankMData);
            if (call.callGuest(8, 0x118980, 0x147348)) // sceSifFreeIopHeap
                return;
        L147348:
            r[1].ud[0] = 0x1cf0000;
            midiState(call.ram).bankMData = 0;
            r[16] = {};
            goto L147390;
        L14735c:
            r[3].ud[0] = sx(r[16].uw[0] << 2);
            r[2].ud[0] = 0x1cf0000;
            r[2].ud[0] = 0x1ce84c8;
            r[21].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(word(call, r[21].uw[0]));
            if (r[2].ud[0] != 0)
            {
                if (call.callGuest(8, 0x118888, 0x147380)) // sceSifInitIopHeap
                    return;
            L147380:
                r[4].ud[0] = sx(word(call, r[21].uw[0]));
                if (call.callGuest(8, 0x118980, 0x14738c)) // sceSifFreeIopHeap
                    return;
            }
        L14738c:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L147390:
            r[1].ud[0] = 0x1cf0000;
            r[2].ud[0] = sx(midiState(call.ram).bankMCount);
            r[2].ud[0] = sd(r[16].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x14735c))
                    return;
                goto L14735c;
            }
            r[1].ud[0] = 0x1cf0000;
            midiState(call.ram).bankMCount = 0;
        }
        r[1].ud[0] = 0x1cf0000;
        r[2].ud[0] = sx(midiState(call.ram).bankMOffset);
        r[1].ud[0] = 0x1cf0000;
        gBank(call.ram).fileOffset = r[2].uw[0];
        r[4] = r[20];
        r[5] = r[19];
        r[6] = r[18];
        r[7] = r[17];
        if (call.callGuest(8, 0x143ee0, 0x1473d4)) // TransHdBd
            return;
    L1473d4:
        r[1].ud[0] = 0x1cf0000;
        r[2].ud[0] = sx(gBank(call.ram).bodyAddr);
        r[1].ud[0] = 0x1cf0000;
        midiState(call.ram).bankMData = r[2].uw[0];
        r[2].ud[0] = 0x1cf0000;
        r[5].ud[0] = 0x1ce8200;
        r[4].ud[0] = 0x905d;
        if (call.callGuest(8, 0x147a00, 0x1473f8)) // ezMidi
            return;
    L1473f8:
        r[4].ud[0] = 0xad;
        r[5].ud[0] = 0x3080;
        if (call.callGuest(8, 0x147a00, 0x147408)) // ezMidi
            return;
    L147408:
        r[4].ud[0] = 0xbd;
        r[5] = {};
        if (call.callGuest(8, 0x147a00, 0x147418)) // ezMidi
            return;
    L147418:
        r[2] = {};
        goto out;
    out:
        call.close(0x70, saves);
    }
    DC_RESUMES(0x1472e0, 0x147330, 0x147338, 0x147348, 0x147380, 0x14738c, 0x14735c, 0x1473d4, 0x1473f8, 0x147408,
               0x147418);

    // CSound::LoadHdBd_Q(int, int, int, int): it calls ezMidi, sceSifInitIopHeap, sceSifFreeIopHeap, TransHdBd.
    DC_ROUTINE(0x147450, "LoadHdBd_Q__6CSoundFiiii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {21, 0x50}, {20, 0x40}, {19, 0x30},
                                                                    {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1474a0: goto L1474a0;
        case 0x1474a8: goto L1474a8;
        case 0x1474b8: goto L1474b8;
        case 0x1474f0: goto L1474f0;
        case 0x1474fc: goto L1474fc;
        case 0x1474cc: goto L1474cc;
        case 0x147544: goto L147544;
        case 0x147568: goto L147568;
        case 0x147578: goto L147578;
        case 0x147588: goto L147588;
        default: break;
        }
        call.open(0x70, saves);
        r[20] = r[5];
        r[19] = r[6];
        r[18] = r[7];
        r[17] = r[8];
        r[1].ud[0] = 0x1cf0000;
        r[2].ud[0] = sx(midiState(call.ram).bankQData);
        if (r[2].ud[0] != 0)
        {
            r[4].ud[0] = 0x2c;
            r[5] = {};
            if (call.callGuest(8, 0x147a00, 0x1474a0)) // ezMidi
                return;
        L1474a0:
            if (call.callGuest(8, 0x118888, 0x1474a8)) // sceSifInitIopHeap
                return;
        L1474a8:
            r[1].ud[0] = 0x1cf0000;
            r[4].ud[0] = sx(midiState(call.ram).bankQData);
            if (call.callGuest(8, 0x118980, 0x1474b8)) // sceSifFreeIopHeap
                return;
        L1474b8:
            r[1].ud[0] = 0x1cf0000;
            midiState(call.ram).bankQData = 0;
            r[16] = {};
            goto L147500;
        L1474cc:
            r[3].ud[0] = sx(r[16].uw[0] << 2);
            r[2].ud[0] = 0x1cf0000;
            r[2].ud[0] = 0x1ce8548;
            r[21].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(word(call, r[21].uw[0]));
            if (r[2].ud[0] != 0)
            {
                if (call.callGuest(8, 0x118888, 0x1474f0)) // sceSifInitIopHeap
                    return;
            L1474f0:
                r[4].ud[0] = sx(word(call, r[21].uw[0]));
                if (call.callGuest(8, 0x118980, 0x1474fc)) // sceSifFreeIopHeap
                    return;
            }
        L1474fc:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L147500:
            r[1].ud[0] = 0x1cf0000;
            r[2].ud[0] = sx(midiState(call.ram).bankQCount);
            r[2].ud[0] = sd(r[16].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1474cc))
                    return;
                goto L1474cc;
            }
            r[1].ud[0] = 0x1cf0000;
            midiState(call.ram).bankQCount = 0;
        }
        r[1].ud[0] = 0x1cf0000;
        r[2].ud[0] = sx(midiState(call.ram).bankQOffset);
        r[1].ud[0] = 0x1cf0000;
        gBank(call.ram).fileOffset = r[2].uw[0];
        r[4] = r[20];
        r[5] = r[19];
        r[6] = r[18];
        r[7] = r[17];
        if (call.callGuest(8, 0x143ee0, 0x147544)) // TransHdBd
            return;
    L147544:
        r[1].ud[0] = 0x1cf0000;
        r[2].ud[0] = sx(gBank(call.ram).bodyAddr);
        r[1].ud[0] = 0x1cf0000;
        midiState(call.ram).bankQData = r[2].uw[0];
        r[2].ud[0] = 0x1cf0000;
        r[5].ud[0] = 0x1ce8200;
        r[4].ud[0] = 0x905c;
        if (call.callGuest(8, 0x147a00, 0x147568)) // ezMidi
            return;
    L147568:
        r[4].ud[0] = 0xac;
        r[5].ud[0] = 0x3090;
        if (call.callGuest(8, 0x147a00, 0x147578)) // ezMidi
            return;
    L147578:
        r[4].ud[0] = 0xbc;
        r[5] = {};
        if (call.callGuest(8, 0x147a00, 0x147588)) // ezMidi
            return;
    L147588:
        r[2] = {};
        goto out;
    out:
        call.close(0x70, saves);
    }
    DC_RESUMES(0x147450, 0x1474a0, 0x1474a8, 0x1474b8, 0x1474f0, 0x1474fc, 0x1474cc, 0x147544, 0x147568, 0x147578,
               0x147588);

    // CSound::LoadHdBd_S(int, int, int, int): it calls ezMidi, sceSifInitIopHeap, sceSifFreeIopHeap, TransHdBd.
    DC_ROUTINE(0x1475c0, "LoadHdBd_S__6CSoundFiiii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {21, 0x50}, {20, 0x40}, {19, 0x30},
                                                                    {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x147610: goto L147610;
        case 0x147618: goto L147618;
        case 0x147628: goto L147628;
        case 0x147660: goto L147660;
        case 0x14766c: goto L14766c;
        case 0x14763c: goto L14763c;
        case 0x1476b4: goto L1476b4;
        case 0x1476d8: goto L1476d8;
        case 0x1476e8: goto L1476e8;
        case 0x1476f8: goto L1476f8;
        default: break;
        }
        call.open(0x70, saves);
        r[20] = r[5];
        r[19] = r[6];
        r[18] = r[7];
        r[17] = r[8];
        r[1].ud[0] = 0x1cf0000;
        r[2].ud[0] = sx(midiState(call.ram).bankSData);
        if (r[2].ud[0] != 0)
        {
            r[4].ud[0] = 0x2b;
            r[5] = {};
            if (call.callGuest(8, 0x147a00, 0x147610)) // ezMidi
                return;
        L147610:
            if (call.callGuest(8, 0x118888, 0x147618)) // sceSifInitIopHeap
                return;
        L147618:
            r[1].ud[0] = 0x1cf0000;
            r[4].ud[0] = sx(midiState(call.ram).bankSData);
            if (call.callGuest(8, 0x118980, 0x147628)) // sceSifFreeIopHeap
                return;
        L147628:
            r[1].ud[0] = 0x1cf0000;
            midiState(call.ram).bankSData = 0;
            r[16] = {};
            goto L147670;
        L14763c:
            r[3].ud[0] = sx(r[16].uw[0] << 2);
            r[2].ud[0] = 0x1cf0000;
            r[2].ud[0] = 0x1ce85c8;
            r[21].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(word(call, r[21].uw[0]));
            if (r[2].ud[0] != 0)
            {
                if (call.callGuest(8, 0x118888, 0x147660)) // sceSifInitIopHeap
                    return;
            L147660:
                r[4].ud[0] = sx(word(call, r[21].uw[0]));
                if (call.callGuest(8, 0x118980, 0x14766c)) // sceSifFreeIopHeap
                    return;
            }
        L14766c:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L147670:
            r[1].ud[0] = 0x1cf0000;
            r[2].ud[0] = sx(midiState(call.ram).bankSCount);
            r[2].ud[0] = sd(r[16].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x14763c))
                    return;
                goto L14763c;
            }
            r[1].ud[0] = 0x1cf0000;
            midiState(call.ram).bankSCount = 0;
        }
        r[1].ud[0] = 0x1cf0000;
        r[2].ud[0] = sx(midiState(call.ram).bankSOffset);
        r[1].ud[0] = 0x1cf0000;
        gBank(call.ram).fileOffset = r[2].uw[0];
        r[4] = r[20];
        r[5] = r[19];
        r[6] = r[18];
        r[7] = r[17];
        if (call.callGuest(8, 0x143ee0, 0x1476b4)) // TransHdBd
            return;
    L1476b4:
        r[1].ud[0] = 0x1cf0000;
        r[2].ud[0] = sx(gBank(call.ram).bodyAddr);
        r[1].ud[0] = 0x1cf0000;
        midiState(call.ram).bankSData = r[2].uw[0];
        r[2].ud[0] = 0x1cf0000;
        r[5].ud[0] = 0x1ce8200;
        r[4].ud[0] = 0x905b;
        if (call.callGuest(8, 0x147a00, 0x1476d8)) // ezMidi
            return;
    L1476d8:
        r[4].ud[0] = 0xab;
        r[5].ud[0] = 0x3090;
        if (call.callGuest(8, 0x147a00, 0x1476e8)) // ezMidi
            return;
    L1476e8:
        r[4].ud[0] = 0xbb;
        r[5] = {};
        if (call.callGuest(8, 0x147a00, 0x1476f8)) // ezMidi
            return;
    L1476f8:
        r[2] = {};
        goto out;
    out:
        call.close(0x70, saves);
    }
    DC_RESUMES(0x1475c0, 0x147610, 0x147618, 0x147628, 0x147660, 0x14766c, 0x14763c, 0x1476b4, 0x1476d8, 0x1476e8,
               0x1476f8);

    // CSound::LoadSeq_A(int, int): it calls sceSifInitIopHeap, sceSifAllocIopHeap, printf, ezTransToIOP.
    DC_ROUTINE(0x147730, "LoadSeq_A__6CSoundFii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x147754: goto L147754;
        case 0x147760: goto L147760;
        case 0x14777c: goto L14777c;
        case 0x14779c: goto L14779c;
        case 0x1477b0: goto L1477b0;
        default: break;
        }
        call.open(0x40, saves);
        r[18] = r[5];
        r[17] = r[6];
        if (call.callGuest(8, 0x118888, 0x147754)) // sceSifInitIopHeap
            return;
    L147754:
        r[4].ud[0] = 0xfa00;
        if (call.callGuest(8, 0x118910, 0x147760)) // sceSifAllocIopHeap
            return;
    L147760:
        r[16] = r[2];
        if (r[16].ud[0] == 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x299750;
            if (call.callGuest(8, 0x104698, 0x14777c)) // printf
                return;
        L14777c:
            r[2].ud[0] = sx(0xffffffff);
        }
        else
        {
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x299790;
            r[5] = r[16];
            if (call.callGuest(8, 0x104698, 0x14779c)) // printf
                return;
        L14779c:
            r[4] = r[16];
            r[5] = r[18];
            r[6] = r[17];
            if (call.callGuest(8, 0x147ae0, 0x1477b0)) // ezTransToIOP
                return;
        L1477b0:
            r[1].ud[0] = 0x1cf0000;
            r[2].ud[0] = sx(midiState(call.ram).bankACount);
            r[3].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = 0x1cf0000;
            r[2].ud[0] = 0x1ce8248;
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            word(call, r[2].uw[0]) = r[16].uw[0];
            r[2] = {};
        }
        goto out;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x147730, 0x147754, 0x147760, 0x14777c, 0x14779c, 0x1477b0);

    // CSound::LoadSeq_E(int, int): it calls sceSifInitIopHeap, sceSifAllocIopHeap, printf, ezTransToIOP.
    DC_ROUTINE(0x1477f0, "LoadSeq_E__6CSoundFii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x147814: goto L147814;
        case 0x147820: goto L147820;
        case 0x14783c: goto L14783c;
        case 0x14785c: goto L14785c;
        case 0x147870: goto L147870;
        default: break;
        }
        call.open(0x40, saves);
        r[18] = r[5];
        r[17] = r[6];
        if (call.callGuest(8, 0x118888, 0x147814)) // sceSifInitIopHeap
            return;
    L147814:
        r[4].ud[0] = 0xfa00;
        if (call.callGuest(8, 0x118910, 0x147820)) // sceSifAllocIopHeap
            return;
    L147820:
        r[16] = r[2];
        if (r[16].ud[0] == 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x299750;
            if (call.callGuest(8, 0x104698, 0x14783c)) // printf
                return;
        L14783c:
            r[2].ud[0] = sx(0xffffffff);
        }
        else
        {
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x299790;
            r[5] = r[16];
            if (call.callGuest(8, 0x104698, 0x14785c)) // printf
                return;
        L14785c:
            r[4] = r[16];
            r[5] = r[18];
            r[6] = r[17];
            if (call.callGuest(8, 0x147ae0, 0x147870)) // ezTransToIOP
                return;
        L147870:
            r[1].ud[0] = 0x1cf0000;
            r[2].ud[0] = sx(midiState(call.ram).bankECount);
            r[3].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = 0x1cf0000;
            r[2].ud[0] = 0x1ce8348;
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            word(call, r[2].uw[0]) = r[16].uw[0];
            r[2] = {};
        }
        goto out;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x1477f0, 0x147814, 0x147820, 0x14783c, 0x14785c, 0x147870);

    // CSound::LoadSeq_I(int, int): it calls sceSifInitIopHeap, sceSifAllocIopHeap, printf, ezTransToIOP.
    DC_ROUTINE(0x1478b0, "LoadSeq_I__6CSoundFii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1478d4: goto L1478d4;
        case 0x1478e0: goto L1478e0;
        case 0x1478fc: goto L1478fc;
        case 0x14791c: goto L14791c;
        case 0x147930: goto L147930;
        default: break;
        }
        call.open(0x40, saves);
        r[18] = r[5];
        r[17] = r[6];
        if (call.callGuest(8, 0x118888, 0x1478d4)) // sceSifInitIopHeap
            return;
    L1478d4:
        r[4].ud[0] = 0xfa00;
        if (call.callGuest(8, 0x118910, 0x1478e0)) // sceSifAllocIopHeap
            return;
    L1478e0:
        r[16] = r[2];
        if (r[16].ud[0] == 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x299750;
            if (call.callGuest(8, 0x104698, 0x1478fc)) // printf
                return;
        L1478fc:
            r[2].ud[0] = sx(0xffffffff);
        }
        else
        {
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x299790;
            r[5] = r[16];
            if (call.callGuest(8, 0x104698, 0x14791c)) // printf
                return;
        L14791c:
            r[4] = r[16];
            r[5] = r[18];
            r[6] = r[17];
            if (call.callGuest(8, 0x147ae0, 0x147930)) // ezTransToIOP
                return;
        L147930:
            r[1].ud[0] = 0x1cf0000;
            r[2].ud[0] = sx(midiState(call.ram).bankICount);
            r[3].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = 0x1cf0000;
            r[2].ud[0] = 0x1ce8448;
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            word(call, r[2].uw[0]) = r[16].uw[0];
            r[2] = {};
        }
        goto out;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x1478b0, 0x1478d4, 0x1478e0, 0x1478fc, 0x14791c, 0x147930);

    // MotionProc(CFrame *, MOTION_STATE *, Mot_List *): it calls sceVu0CopyVector, QuatSlerp, CFrame::SetTransMatrix,
    // sceVu0InterVectorXYZ, sceVu0CopyVectorXYZ, CFrame::SetScale, CFrameVu1::GetVisual, CFrame::GetWorldPosition and
    // others.
    DC_ROUTINE(0x147d20, "MotionProc__FP6CFrameP12MOTION_STATEP8Mot_List", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x70}, {21, 0x60}, {20, 0x50}, {19, 0x40},
                                                                    {18, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x147d6c: goto L147d6c;
        case 0x147ef0: goto L147ef0;
        case 0x148058: goto L148058;
        case 0x148074: goto L148074;
        case 0x1480b4: goto L1480b4;
        case 0x1480c4: goto L1480c4;
        case 0x148108: goto L148108;
        case 0x14812c: goto L14812c;
        case 0x148188: goto L148188;
        case 0x1481c0: goto L1481c0;
        case 0x1481f0: goto L1481f0;
        case 0x148208: goto L148208;
        case 0x148264: goto L148264;
        case 0x14829c: goto L14829c;
        case 0x1482cc: goto L1482cc;
        case 0x1482fc: goto L1482fc;
        case 0x148310: goto L148310;
        case 0x148388: goto L148388;
        case 0x14839c: goto L14839c;
        case 0x148354: goto L148354;
        case 0x148414: goto L148414;
        case 0x1483ec: goto L1483ec;
        case 0x148484: goto L148484;
        case 0x14845c: goto L14845c;
        case 0x1484f4: goto L1484f4;
        case 0x148508: goto L148508;
        case 0x148524: goto L148524;
        case 0x148564: goto L148564;
        case 0x148578: goto L148578;
        case 0x148594: goto L148594;
        case 0x1485ac: goto L1485ac;
        case 0x1485c0: goto L1485c0;
        case 0x148634: goto L148634;
        case 0x148648: goto L148648;
        case 0x14868c: goto L14868c;
        case 0x1486f8: goto L1486f8;
        case 0x148768: goto L148768;
        case 0x1487a0: goto L1487a0;
        default: break;
        }
        call.open(0xc0, saves);
        word(call, call.sp() + 0x4) = f[21];
        word(call, call.sp()) = f[20];
        r[20] = r[4];
        r[19] = r[5];
        r[18] = r[6];
        r[8].ud[0] = sx(DC_FIELD(MotionState, key, call.ram, r[5].uw[0]));
        r[7] = {};
        r[2].ud[0] = sx(DC_FIELD(MotionKeyList, keyCount, call.ram, r[6].uw[0]));
        r[5] = r[2];
        goto L147da0;
    L147d6c:
        r[3].ud[0] = sx(r[7].uw[0] + r[5].uw[0]);
        r[6].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[3].uw[0]) >> 1));
        r[4].ud[0] = sx(r[6].uw[0] << 5);
        r[3].ud[0] = sx(word(call, r[18].uw[0] + 0x10));
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[3].ud[0] = sx(word(call, r[3].uw[0]));
        r[1].ud[0] = r[8].ud[0] < r[3].ud[0] ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[7].ud[0] = sx(r[6].uw[0] + 0x1);
        }
        else
        {
            r[5] = r[6];
        }
    L147da0:
        r[3].ud[0] = sd(r[7].ud[0]) < sd(r[5].ud[0]) ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x147d6c))
                return;
            goto L147d6c;
        }
        r[16].ud[0] = sx(r[7].uw[0] - 0x1);
        r[6].ud[0] = sx(word(call, r[19].uw[0] + 0x10));
        r[3].ud[0] = sx(r[8].uw[0] + 0x1);
        if (r[6].ud[0] == r[3].ud[0])
        {
            r[17].ud[0] = sx(r[16].uw[0] + 0x1);
            r[3].ud[0] = sx(word(call, r[18].uw[0] + 0x10));
            r[2].ud[0] = sx(r[17].uw[0] << 5);
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[5].ud[0] = sx(word(call, r[2].uw[0]));
            r[2].ud[0] = sx(r[16].uw[0] << 5);
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[4].ud[0] = sx(word(call, r[2].uw[0]));
            r[2].ud[0] = sx(r[4].uw[0] + 0x1);
            r[2].ud[0] = r[5].ud[0] ^ r[2].ud[0];
            r[2].ud[0] = 0 < r[2].ud[0] ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                f[1] = word(call, r[19].uw[0]);
                if (sd(r[4].ud[0]) >= 0)
                {
                    f[0] = r[4].uw[0];
                    f[0] = bozo::ps2f::fromInt(f[0]);
                }
                else
                {
                    r[3].ud[0] = sx(r[4].uw[0] >> 1);
                    r[2].ud[0] = r[4].ud[0] & 0x1;
                    r[3].ud[0] = r[3].ud[0] | r[2].ud[0];
                    f[0] = r[3].uw[0];
                    f[0] = bozo::ps2f::fromInt(f[0]);
                    f[0] = bozo::fadd(call.ctx, f[0], f[0]);
                }
                f[2] = bozo::fsub(call.ctx, f[1], f[0]);
                if (sd(r[5].ud[0]) >= 0)
                {
                    f[0] = r[5].uw[0];
                    f[1] = bozo::ps2f::fromInt(f[0]);
                }
                else
                {
                    r[3].ud[0] = sx(r[5].uw[0] >> 1);
                    r[2].ud[0] = r[5].ud[0] & 0x1;
                    r[3].ud[0] = r[3].ud[0] | r[2].ud[0];
                    f[0] = r[3].uw[0];
                    f[1] = bozo::ps2f::fromInt(f[0]);
                    f[1] = bozo::fadd(call.ctx, f[1], f[1]);
                }
                if (sd(r[4].ud[0]) >= 0)
                {
                    f[0] = r[4].uw[0];
                    f[0] = bozo::ps2f::fromInt(f[0]);
                }
                else
                {
                    r[3].ud[0] = sx(r[4].uw[0] >> 1);
                    r[2].ud[0] = r[4].ud[0] & 0x1;
                    r[3].ud[0] = r[3].ud[0] | r[2].ud[0];
                    f[0] = r[3].uw[0];
                    f[0] = bozo::ps2f::fromInt(f[0]);
                    f[0] = bozo::fadd(call.ctx, f[0], f[0]);
                }
                f[0] = bozo::fsub(call.ctx, f[1], f[0]);
                f[20] = bozo::fdiv(call.ctx, f[2], f[0]);
                goto L147f38;
            }
            f[20] = word(call, r[19].uw[0] + 0x4);
        }
        else
        {
            r[7].ud[0] = sx(word(call, r[18].uw[0] + 0x10));
            r[3].ud[0] = sx(r[6].uw[0] << 5);
            r[3].ud[0] = sx(r[3].uw[0] + r[7].uw[0]);
            r[3].ud[0] = sx(word(call, r[3].uw[0] - 0x20));
            if (r[6].ud[0] == r[3].ud[0])
            {
                r[17].ud[0] = sx(r[6].uw[0] - 0x1);
            }
            else
            {
                r[4] = {};
                goto L147f20;
            L147ef0:
                r[3].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
                r[5].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[3].uw[0]) >> 1));
                r[3].ud[0] = sx(r[5].uw[0] << 5);
                r[3].ud[0] = sx(r[7].uw[0] + r[3].uw[0]);
                r[3].ud[0] = sx(word(call, r[3].uw[0]));
                r[1].ud[0] = r[6].ud[0] < r[3].ud[0] ? 1 : 0;
                if (r[1].ud[0] == 0)
                {
                    r[4].ud[0] = sx(r[5].uw[0] + 0x1);
                }
                else
                {
                    r[2] = r[5];
                }
            L147f20:
                r[3].ud[0] = sd(r[4].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                if (r[3].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x147ef0))
                        return;
                    goto L147ef0;
                }
                r[17].ud[0] = sx(r[4].uw[0] - 0x1);
            }
            f[20] = word(call, r[19].uw[0] + 0x4);
        }
    L147f38:
        f[0] = 0;
        {
            const bool c = bozo::ps2f::lt(f[20], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L14881c;
        }
        r[2].ud[0] = 0x3f800000;
        f[1] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::le(f[20], f[1]);
            call.leaveCondition(c);
            if (!c)
                goto L14881c;
        }
        r[2].ud[0] = sx(word(call, r[18].uw[0] + 0xc));
        r[1].ud[0] = r[16].ud[0] < r[2].ud[0] ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[1].ud[0] = r[17].ud[0] < r[2].ud[0] ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[3].ud[0] = sx(word(call, r[18].uw[0]));
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 3);
                r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[21].ud[0] = sx(r[20].uw[0] + r[2].uw[0]);
                r[3].ud[0] = sx(word(call, r[18].uw[0] + 0x8));
                r[2].ud[0] = 0x33;
                if (r[3].ud[0] == r[2].ud[0])
                    goto L1487e4;
                r[2].ud[0] = 0x32;
                if (r[3].ud[0] == r[2].ud[0])
                    goto L1487a8;
                r[2].ud[0] = 0x21;
                if (r[3].ud[0] == r[2].ud[0])
                    goto L148700;
                r[2].ud[0] = 0x20;
                if (r[3].ud[0] == r[2].ud[0])
                    goto L14869c;
                r[2].ud[0] = 0x29;
                if (r[3].ud[0] == r[2].ud[0])
                    goto L148628;
                r[2].ud[0] = 0x28;
                if (r[3].ud[0] == r[2].ud[0])
                    goto L14859c;
                r[2].ud[0] = 0x1f;
                if (r[3].ud[0] == r[2].ud[0])
                    goto L14852c;
                r[2].ud[0] = 0x1e;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    r[2].ud[0] = 0xc;
                    if (r[3].ud[0] != r[2].ud[0])
                    {
                        r[2].ud[0] = 2;
                        if (r[3].ud[0] != r[2].ud[0])
                        {
                            r[2].ud[0] = 1;
                            if (r[3].ud[0] != r[2].ud[0])
                            {
                                if (r[3].ud[0] != 0)
                                {
                                    goto L14881c;
                                }
                                r[3].ud[0] = sx(r[16].uw[0] << 5);
                                r[2].ud[0] = sx(word(call, r[18].uw[0] + 0x10));
                                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                r[4].ud[0] = sx(call.sp() + 0xa0);
                                r[5].ud[0] = sx(r[2].uw[0] + 0x10);
                                if (call.callGuest(8, 0x121830, 0x148058)) // sceVu0CopyVector
                                    return;
                            L148058:
                                r[3].ud[0] = sx(r[17].uw[0] << 5);
                                r[2].ud[0] = sx(word(call, r[18].uw[0] + 0x10));
                                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                r[4].ud[0] = sx(call.sp() + 0xb0);
                                r[5].ud[0] = sx(r[2].uw[0] + 0x10);
                                if (call.callGuest(8, 0x121830, 0x148074)) // sceVu0CopyVector
                                    return;
                            L148074:
                                f[0] = gpWord(call, -0x7f58);
                                {
                                    const bool c = bozo::ps2f::le(f[20], f[0]);
                                    call.leaveCondition(c);
                                    if (c)
                                        goto L1480cc;
                                }
                                f[0] = gpWord(call, -0x7f54);
                                {
                                    const bool c = bozo::ps2f::lt(f[20], f[0]);
                                    call.leaveCondition(c);
                                    if (!c)
                                        goto L1480cc;
                                }
                                r[4].ud[0] = sx(call.sp() + 0xa0);
                                r[5].ud[0] = sx(call.sp() + 0xb0);
                                f[12] = f[20];
                                r[6].ud[0] = sx(call.sp() + 0x90);
                                if (call.callGuest(8, 0x147b70, 0x1480b4)) // QuatSlerp
                                    return;
                            L1480b4:
                                r[4] = r[21];
                                r[5].ud[0] = sx(call.sp() + 0x90);
                                if (call.callGuest(8, 0x1285a0, 0x1480c4)) // CFrame::SetTransMatrix
                                    return;
                            L1480c4:
                                goto L14881c;
                            L1480cc:
                                f[0] = word(call, call.sp() + 0xa0);
                                f[0] = f[0] ^ 0x80000000;
                                word(call, call.sp() + 0xa0) = f[0];
                                f[0] = word(call, call.sp() + 0xb0);
                                f[0] = f[0] ^ 0x80000000;
                                word(call, call.sp() + 0xb0) = f[0];
                                f[0] = gpWord(call, -0x7f58);
                                {
                                    const bool c = bozo::ps2f::le(f[20], f[0]);
                                    call.leaveCondition(c);
                                    if (!c)
                                        goto L148108;
                                }
                                r[4] = r[21];
                                r[5].ud[0] = sx(call.sp() + 0xa0);
                                if (call.callGuest(8, 0x1285a0, 0x148108)) // CFrame::SetTransMatrix
                                    return;
                            L148108:
                                f[0] = gpWord(call, -0x7f54);
                                {
                                    const bool c = bozo::ps2f::lt(f[20], f[0]);
                                    call.leaveCondition(c);
                                    if (c)
                                        goto L14881c;
                                }
                                r[4] = r[21];
                                r[5].ud[0] = sx(call.sp() + 0xb0);
                                if (call.callGuest(8, 0x1285a0, 0x14812c)) // CFrame::SetTransMatrix
                                    return;
                            L14812c:
                                goto L14881c;
                            }
                            f[0] = gpWord(call, -0x7f58);
                            {
                                const bool c = bozo::ps2f::le(f[20], f[0]);
                                call.leaveCondition(c);
                                if (c)
                                    goto L148190;
                            }
                            f[0] = gpWord(call, -0x7f54);
                            {
                                const bool c = bozo::ps2f::lt(f[20], f[0]);
                                call.leaveCondition(c);
                                if (!c)
                                    goto L148190;
                            }
                            r[4].ud[0] = sx(word(call, r[18].uw[0] + 0x10));
                            r[2].ud[0] = sx(r[17].uw[0] << 5);
                            r[3].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
                            r[2].ud[0] = sx(r[16].uw[0] << 5);
                            r[2].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
                            r[4].ud[0] = sx(call.sp() + 0x80);
                            r[5].ud[0] = sx(r[3].uw[0] + 0x10);
                            r[6].ud[0] = sx(r[2].uw[0] + 0x10);
                            f[12] = f[20];
                            if (call.callGuest(8, 0x1220e8, 0x148188)) // sceVu0InterVectorXYZ
                                return;
                        L148188:
                            goto L1481f0;
                        L148190:
                            f[0] = gpWord(call, -0x7f58);
                            {
                                const bool c = bozo::ps2f::le(f[20], f[0]);
                                call.leaveCondition(c);
                                if (!c)
                                    goto L1481c0;
                            }
                            r[3].ud[0] = sx(r[16].uw[0] << 5);
                            r[2].ud[0] = sx(word(call, r[18].uw[0] + 0x10));
                            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                            r[4].ud[0] = sx(call.sp() + 0x80);
                            r[5].ud[0] = sx(r[2].uw[0] + 0x10);
                            if (call.callGuest(8, 0x1220c8, 0x1481c0)) // sceVu0CopyVectorXYZ
                                return;
                        L1481c0:
                            f[0] = gpWord(call, -0x7f54);
                            {
                                const bool c = bozo::ps2f::lt(f[20], f[0]);
                                call.leaveCondition(c);
                                if (c)
                                    goto L1481f0;
                            }
                            r[3].ud[0] = sx(r[17].uw[0] << 5);
                            r[2].ud[0] = sx(word(call, r[18].uw[0] + 0x10));
                            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                            r[4].ud[0] = sx(call.sp() + 0x80);
                            r[5].ud[0] = sx(r[2].uw[0] + 0x10);
                            if (call.callGuest(8, 0x1220c8, 0x1481f0)) // sceVu0CopyVectorXYZ
                                return;
                        L1481f0:
                            r[4] = r[21];
                            f[12] = word(call, call.sp() + 0x80);
                            f[13] = word(call, call.sp() + 0x84);
                            f[14] = word(call, call.sp() + 0x88);
                            if (call.callGuest(8, 0x127f50, 0x148208)) // CFrame::SetScale
                                return;
                        L148208:
                            goto L14881c;
                        }
                        f[0] = gpWord(call, -0x7f58);
                        {
                            const bool c = bozo::ps2f::le(f[20], f[0]);
                            call.leaveCondition(c);
                            if (c)
                                goto L14826c;
                        }
                        f[0] = gpWord(call, -0x7f54);
                        {
                            const bool c = bozo::ps2f::lt(f[20], f[0]);
                            call.leaveCondition(c);
                            if (!c)
                                goto L14826c;
                        }
                        r[4].ud[0] = sx(word(call, r[18].uw[0] + 0x10));
                        r[2].ud[0] = sx(r[17].uw[0] << 5);
                        r[3].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
                        r[2].ud[0] = sx(r[16].uw[0] << 5);
                        r[2].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
                        r[4].ud[0] = sx(call.sp() + 0x80);
                        r[5].ud[0] = sx(r[3].uw[0] + 0x10);
                        r[6].ud[0] = sx(r[2].uw[0] + 0x10);
                        f[12] = f[20];
                        if (call.callGuest(8, 0x1220e8, 0x148264)) // sceVu0InterVectorXYZ
                            return;
                    L148264:
                        goto L1482cc;
                    L14826c:
                        f[0] = gpWord(call, -0x7f58);
                        {
                            const bool c = bozo::ps2f::le(f[20], f[0]);
                            call.leaveCondition(c);
                            if (!c)
                                goto L14829c;
                        }
                        r[3].ud[0] = sx(r[16].uw[0] << 5);
                        r[2].ud[0] = sx(word(call, r[18].uw[0] + 0x10));
                        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                        r[4].ud[0] = sx(call.sp() + 0x80);
                        r[5].ud[0] = sx(r[2].uw[0] + 0x10);
                        if (call.callGuest(8, 0x1220c8, 0x14829c)) // sceVu0CopyVectorXYZ
                            return;
                    L14829c:
                        f[0] = gpWord(call, -0x7f54);
                        {
                            const bool c = bozo::ps2f::lt(f[20], f[0]);
                            call.leaveCondition(c);
                            if (c)
                                goto L1482cc;
                        }
                        r[3].ud[0] = sx(r[17].uw[0] << 5);
                        r[2].ud[0] = sx(word(call, r[18].uw[0] + 0x10));
                        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                        r[4].ud[0] = sx(call.sp() + 0x80);
                        r[5].ud[0] = sx(r[2].uw[0] + 0x10);
                        if (call.callGuest(8, 0x1220c8, 0x1482cc)) // sceVu0CopyVectorXYZ
                            return;
                    L1482cc:
                        f[0] = word(call, call.sp() + 0x80);
                        word(call, r[21].uw[0] + 0x200) = f[0];
                        f[0] = word(call, call.sp() + 0x84);
                        word(call, r[21].uw[0] + 0x204) = f[0];
                        f[0] = word(call, call.sp() + 0x88);
                        word(call, r[21].uw[0] + 0x208) = f[0];
                        word(call, r[21].uw[0] + 0x240) = 0;
                        goto L14881c;
                    }
                    r[4] = r[21];
                    if (call.callGuest(8, 0x12a220, 0x1482fc)) // CFrameVu1::GetVisual
                        return;
                L1482fc:
                    r[4] = r[2];
                    r[25].ud[0] = sx(word(call, r[2].uw[0] + 0x8));
                    r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x10));
                    if (call.callGuest(8, r[25].uw[0], 0x148310))
                        return;
                L148310:
                    r[3].ud[0] = sx(word(call, r[2].uw[0] + 0x10));
                    r[20].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[2].ud[0] = 1;
                    byte(call, r[21].uw[0] + 0xba) = static_cast<uint8_t>(r[2].uw[0]);
                    r[21].ud[0] = sx(word(call, r[18].uw[0]));
                    f[0] = gpWord(call, -0x7f58);
                    {
                        const bool c = bozo::ps2f::le(f[20], f[0]);
                        call.leaveCondition(c);
                        if (c)
                            goto L1483d0;
                    }
                    f[0] = gpWord(call, -0x7f54);
                    {
                        const bool c = bozo::ps2f::lt(f[20], f[0]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L1483d0;
                    }
                    goto L1483bc;
                L148354:
                    r[2].ud[0] = sx(word(call, r[18].uw[0] + 0x4));
                    r[19].ud[0] = sx(r[2].uw[0] - 0x1);
                    r[4].ud[0] = sx(word(call, r[18].uw[0] + 0x10));
                    r[2].ud[0] = sx(r[17].uw[0] << 5);
                    r[3].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
                    r[2].ud[0] = sx(r[16].uw[0] << 5);
                    r[2].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
                    r[4].ud[0] = sx(call.sp() + 0x80);
                    r[5].ud[0] = sx(r[3].uw[0] + 0x10);
                    r[6].ud[0] = sx(r[2].uw[0] + 0x10);
                    f[12] = f[20];
                    if (call.callGuest(8, 0x1220e8, 0x148388)) // sceVu0InterVectorXYZ
                        return;
                L148388:
                    r[2].ud[0] = sx(r[19].uw[0] << 4);
                    r[4].ud[0] = sx(r[20].uw[0] + r[2].uw[0]);
                    r[5].ud[0] = sx(call.sp() + 0x80);
                    if (call.callGuest(8, 0x1220c8, 0x14839c)) // sceVu0CopyVectorXYZ
                        return;
                L14839c:
                    r[18].ud[0] = sx(word(call, r[18].uw[0] + 0x14));
                    if (r[18].ud[0] != 0)
                    {
                    }
                    else
                    {
                        r[2] = {};
                        goto L148824;
                    }
                L1483bc:
                    r[2].ud[0] = sx(word(call, r[18].uw[0]));
                    if (r[21].ud[0] == r[2].ud[0])
                    {
                        if (call.checkpoint(32, 0x148354))
                            return;
                        goto L148354;
                    }
                    goto L1484b0;
                L1483d0:
                    f[0] = gpWord(call, -0x7f58);
                    {
                        const bool c = bozo::ps2f::le(f[20], f[0]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L148440;
                    }
                    goto L148434;
                L1483ec:
                    r[2].ud[0] = sx(word(call, r[18].uw[0] + 0x4));
                    r[19].ud[0] = sx(r[2].uw[0] - 0x1);
                    r[2].ud[0] = sx(r[19].uw[0] << 4);
                    r[4].ud[0] = sx(r[20].uw[0] + r[2].uw[0]);
                    r[3].ud[0] = sx(r[16].uw[0] << 5);
                    r[2].ud[0] = sx(word(call, r[18].uw[0] + 0x10));
                    r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[5].ud[0] = sx(r[2].uw[0] + 0x10);
                    if (call.callGuest(8, 0x1220c8, 0x148414)) // sceVu0CopyVectorXYZ
                        return;
                L148414:
                    r[18].ud[0] = sx(word(call, r[18].uw[0] + 0x14));
                    if (r[18].ud[0] != 0)
                    {
                    }
                    else
                    {
                        r[2] = {};
                        goto L148824;
                    }
                L148434:
                    r[2].ud[0] = sx(word(call, r[18].uw[0]));
                    if (r[21].ud[0] == r[2].ud[0])
                    {
                        if (call.checkpoint(32, 0x1483ec))
                            return;
                        goto L1483ec;
                    }
                L148440:
                    f[0] = gpWord(call, -0x7f54);
                    {
                        const bool c = bozo::ps2f::lt(f[20], f[0]);
                        call.leaveCondition(c);
                        if (c)
                            goto L1484b0;
                    }
                    goto L1484a4;
                L14845c:
                    r[2].ud[0] = sx(word(call, r[18].uw[0] + 0x4));
                    r[19].ud[0] = sx(r[2].uw[0] - 0x1);
                    r[2].ud[0] = sx(r[19].uw[0] << 4);
                    r[4].ud[0] = sx(r[20].uw[0] + r[2].uw[0]);
                    r[3].ud[0] = sx(r[17].uw[0] << 5);
                    r[2].ud[0] = sx(word(call, r[18].uw[0] + 0x10));
                    r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[5].ud[0] = sx(r[2].uw[0] + 0x10);
                    if (call.callGuest(8, 0x1220c8, 0x148484)) // sceVu0CopyVectorXYZ
                        return;
                L148484:
                    r[18].ud[0] = sx(word(call, r[18].uw[0] + 0x14));
                    if (r[18].ud[0] != 0)
                    {
                    }
                    else
                    {
                        r[2] = {};
                        goto L148824;
                    }
                L1484a4:
                    r[2].ud[0] = sx(word(call, r[18].uw[0]));
                    if (r[21].ud[0] == r[2].ud[0])
                    {
                        if (call.checkpoint(32, 0x14845c))
                            return;
                        goto L14845c;
                    }
                L1484b0:
                    r[2] = r[18];
                    goto L148824;
                }
                r[2].ud[0] = sx(word(call, r[19].uw[0] + 0x20));
                if (r[2].ud[0] != 0)
                {
                    r[4].ud[0] = sx(word(call, r[18].uw[0] + 0x10));
                    r[2].ud[0] = sx(r[17].uw[0] << 5);
                    r[3].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
                    r[2].ud[0] = sx(r[16].uw[0] << 5);
                    r[2].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
                    r[4].ud[0] = sx(call.sp() + 0x80);
                    r[5].ud[0] = sx(r[3].uw[0] + 0x10);
                    r[6].ud[0] = sx(r[2].uw[0] + 0x10);
                    f[12] = f[20];
                    if (call.callGuest(8, 0x1220e8, 0x1484f4)) // sceVu0InterVectorXYZ
                        return;
                L1484f4:
                    r[4] = r[20];
                    r[5].ud[0] = sx(call.sp() + 0x80);
                    r[6] = r[5];
                    if (call.callGuest(8, 0x128d60, 0x148508)) // CFrame::GetWorldPosition
                        return;
                L148508:
                    r[4].ud[0] = sx(word(call, r[19].uw[0] + 0x20));
                    r[5] = {};
                    f[12] = word(call, call.sp() + 0x80);
                    f[13] = word(call, call.sp() + 0x84);
                    f[14] = word(call, call.sp() + 0x88);
                    if (call.callGuest(8, 0x124260, 0x148524)) // CCamera::SetPos
                        return;
                L148524:
                    goto L14881c;
                L14852c:
                    r[2].ud[0] = sx(word(call, r[19].uw[0] + 0x20));
                    if (r[2].ud[0] != 0)
                    {
                        r[4].ud[0] = sx(word(call, r[18].uw[0] + 0x10));
                        r[2].ud[0] = sx(r[17].uw[0] << 5);
                        r[3].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
                        r[2].ud[0] = sx(r[16].uw[0] << 5);
                        r[2].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
                        r[4].ud[0] = sx(call.sp() + 0x80);
                        r[5].ud[0] = sx(r[3].uw[0] + 0x10);
                        r[6].ud[0] = sx(r[2].uw[0] + 0x10);
                        f[12] = f[20];
                        if (call.callGuest(8, 0x1220e8, 0x148564)) // sceVu0InterVectorXYZ
                            return;
                    L148564:
                        r[4] = r[20];
                        r[5].ud[0] = sx(call.sp() + 0x80);
                        r[6] = r[5];
                        if (call.callGuest(8, 0x128d60, 0x148578)) // CFrame::GetWorldPosition
                            return;
                    L148578:
                        r[4].ud[0] = sx(word(call, r[19].uw[0] + 0x20));
                        r[5] = {};
                        f[12] = word(call, call.sp() + 0x80);
                        f[13] = word(call, call.sp() + 0x84);
                        f[14] = word(call, call.sp() + 0x88);
                        if (call.callGuest(8, 0x1242f0, 0x148594)) // CCamera::SetRef
                            return;
                    L148594:
                        goto L14881c;
                    L14859c:
                        f[21] = bozo::fsub(call.ctx, f[1], f[20]);
                        r[4] = r[21];
                        if (call.callGuest(8, 0x12a220, 0x1485ac)) // CFrameVu1::GetVisual
                            return;
                    L1485ac:
                        r[4] = r[2];
                        r[25].ud[0] = sx(word(call, r[2].uw[0] + 0x8));
                        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x10));
                        if (call.callGuest(8, r[25].uw[0], 0x1485c0))
                            return;
                    L1485c0:
                        r[3].ud[0] = sx(word(call, r[2].uw[0] + 0x38));
                        r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                        r[2].ud[0] = sx(word(call, r[18].uw[0] + 0x10));
                        r[3].ud[0] = sx(r[2].uw[0] + 0x10);
                        r[2].ud[0] = sx(r[16].uw[0] << 5);
                        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                        f[0] = word(call, r[2].uw[0]);
                        call.ctx->facc = bozo::fmul(call.ctx, f[21], f[0]);
                        r[2].ud[0] = sx(r[17].uw[0] << 5);
                        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                        f[0] = word(call, r[2].uw[0]);
                        f[1] = bozo::fmadd(call.ctx, call.ctx->facc, f[20], f[0]);
                        r[2].ud[0] = 0x3f800000;
                        f[0] = r[2].uw[0];
                        f[0] = bozo::fsub(call.ctx, f[0], f[1]);
                        r[3].ud[0] = sx(word(call, r[18].uw[0] + 0x4));
                        r[2].ud[0] = sx(r[3].uw[0] << 1);
                        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                        r[2].ud[0] = sx(r[2].uw[0] << 5);
                        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
                        word(call, r[2].uw[0] + 0xc) = f[0];
                        r[2].ud[0] = 2;
                        byte(call, r[21].uw[0] + 0xba) = static_cast<uint8_t>(r[2].uw[0]);
                        goto L14881c;
                    L148628:
                        r[4] = r[21];
                        if (call.callGuest(8, 0x12a220, 0x148634)) // CFrameVu1::GetVisual
                            return;
                    L148634:
                        r[4] = r[2];
                        r[25].ud[0] = sx(word(call, r[2].uw[0] + 0x8));
                        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x10));
                        if (call.callGuest(8, r[25].uw[0], 0x148648))
                            return;
                    L148648:
                        r[3].ud[0] = sx(word(call, r[2].uw[0] + 0x38));
                        r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                        r[5].ud[0] = sx(word(call, r[18].uw[0] + 0x10));
                        r[3].ud[0] = sx(word(call, r[18].uw[0] + 0x4));
                        r[2].ud[0] = sx(r[3].uw[0] << 1);
                        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                        r[2].ud[0] = sx(r[2].uw[0] << 5);
                        r[4].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
                        r[2].ud[0] = sx(r[17].uw[0] << 5);
                        r[3].ud[0] = sx(r[5].uw[0] + r[2].uw[0]);
                        r[2].ud[0] = sx(r[16].uw[0] << 5);
                        r[2].ud[0] = sx(r[5].uw[0] + r[2].uw[0]);
                        r[5].ud[0] = sx(r[3].uw[0] + 0x10);
                        r[6].ud[0] = sx(r[2].uw[0] + 0x10);
                        f[12] = f[20];
                        if (call.callGuest(8, 0x1220e8, 0x14868c)) // sceVu0InterVectorXYZ
                            return;
                    L14868c:
                        r[2].ud[0] = 2;
                        byte(call, r[21].uw[0] + 0xba) = static_cast<uint8_t>(r[2].uw[0]);
                        goto L14881c;
                    L14869c:
                        r[4].ud[0] = sx(word(call, r[19].uw[0] + 0x20));
                        if (r[4].ud[0] != 0)
                        {
                            f[21] = bozo::fsub(call.ctx, f[1], f[20]);
                            r[2].ud[0] = sx(word(call, r[18].uw[0] + 0x10));
                            r[3].ud[0] = sx(r[2].uw[0] + 0x10);
                            r[2].ud[0] = sx(r[16].uw[0] << 5);
                            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                            f[0] = word(call, r[2].uw[0]);
                            call.ctx->facc = bozo::fmul(call.ctx, f[21], f[0]);
                            r[2].ud[0] = sx(r[17].uw[0] << 5);
                            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                            f[0] = word(call, r[2].uw[0]);
                            f[1] = bozo::fmadd(call.ctx, call.ctx->facc, f[20], f[0]);
                            r[2].ud[0] = 0x43340000;
                            f[0] = r[2].uw[0];
                            f[1] = bozo::fdiv(call.ctx, f[1], f[0]);
                            f[0] = gpWord(call, -0x7f50);
                            f[0] = bozo::fmul(call.ctx, f[0], f[1]);
                            f[12] = f[0] ^ 0x80000000;
                            if (call.callGuest(8, 0x124660, 0x1486f8)) // CCamera::SetRoll
                                return;
                        L1486f8:
                            goto L14881c;
                        L148700:
                            r[2].ud[0] = sx(word(call, r[19].uw[0] + 0x20));
                            if (r[2].ud[0] != 0)
                            {
                                f[21] = bozo::fsub(call.ctx, f[1], f[20]);
                                r[2].ud[0] = sx(word(call, r[18].uw[0] + 0x10));
                                r[3].ud[0] = sx(r[2].uw[0] + 0x10);
                                r[2].ud[0] = sx(r[16].uw[0] << 5);
                                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                                f[0] = word(call, r[2].uw[0]);
                                call.ctx->facc = bozo::fmul(call.ctx, f[21], f[0]);
                                r[2].ud[0] = sx(r[17].uw[0] << 5);
                                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                                f[0] = word(call, r[2].uw[0]);
                                f[1] = bozo::fmadd(call.ctx, call.ctx->facc, f[20], f[0]);
                                r[2].ud[0] = 0x3f000000;
                                f[0] = r[2].uw[0];
                                f[1] = bozo::fmul(call.ctx, f[0], f[1]);
                                r[2].ud[0] = 0x43340000;
                                f[0] = r[2].uw[0];
                                f[1] = bozo::fdiv(call.ctx, f[1], f[0]);
                                f[0] = gpWord(call, -0x7f50);
                                f[12] = bozo::fmul(call.ctx, f[0], f[1]);
                                if (call.callGuest(8, 0x11d990, 0x148768)) // tanf
                                    return;
                            L148768:
                                r[2].ud[0] = 0x3f800000;
                                f[1] = r[2].uw[0];
                                f[1] = bozo::fdiv(call.ctx, f[1], f[0]);
                                r[2].ud[0] = 0x43f00000;
                                f[0] = r[2].uw[0];
                                f[1] = bozo::fmul(call.ctx, f[0], f[1]);
                                r[2].ud[0] = 0x3f000000;
                                f[0] = r[2].uw[0];
                                f[12] = bozo::fmul(call.ctx, f[0], f[1]);
                                if (call.callGuest(8, 0x12d960, 0x1487a0)) // MGSetProjection
                                    return;
                            L1487a0:
                                goto L14881c;
                            L1487a8:
                                r[3].ud[0] = sx(word(call, r[18].uw[0] + 0x10));
                                r[2].ud[0] = sx(r[16].uw[0] << 5);
                                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                f[0] = word(call, r[2].uw[0] + 0x10);
                                {
                                    const bool c = bozo::ps2f::lt(f[0], f[1]);
                                    call.leaveCondition(c);
                                    if (!c)
                                        goto L1487d4;
                                }
                                half(call, r[21].uw[0] + 0xb0) = static_cast<uint16_t>(0);
                                goto L14881c;
                            L1487d4:
                                r[2].ud[0] = 3;
                                half(call, r[21].uw[0] + 0xb0) = static_cast<uint16_t>(r[2].uw[0]);
                                goto L14881c;
                            L1487e4:
                                r[3].ud[0] = sx(word(call, r[18].uw[0] + 0x10));
                                r[2].ud[0] = sx(r[16].uw[0] << 5);
                                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                f[0] = word(call, r[2].uw[0] + 0x10);
                                {
                                    const bool c = bozo::ps2f::lt(f[0], f[1]);
                                    call.leaveCondition(c);
                                    if (!c)
                                        goto L148814;
                                }
                                r[2].ud[0] = 2;
                                half(call, r[21].uw[0] + 0xb0) = static_cast<uint16_t>(r[2].uw[0]);
                                goto L14881c;
                            L148814:
                                r[2].ud[0] = 1;
                                half(call, r[21].uw[0] + 0xb0) = static_cast<uint16_t>(r[2].uw[0]);
                            }
                        }
                    }
                }
            }
        }
    L14881c:
        r[2].ud[0] = sx(word(call, r[18].uw[0] + 0x14));
    L148824:
        f[21] = word(call, call.sp() + 0x4);
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0xc0, saves);
    }
    DC_RESUMES(0x147d20, 0x147d6c, 0x147ef0, 0x148058, 0x148074, 0x1480b4, 0x1480c4, 0x148108, 0x14812c, 0x148188,
               0x1481c0, 0x1481f0, 0x148208, 0x148264, 0x14829c, 0x1482cc, 0x1482fc, 0x148310, 0x148388, 0x14839c,
               0x148354, 0x148414, 0x1483ec, 0x148484, 0x14845c, 0x1484f4, 0x148508, 0x148524, 0x148564, 0x148578,
               0x148594, 0x1485ac, 0x1485c0, 0x148634, 0x148648, 0x14868c, 0x1486f8, 0x148768, 0x1487a0);

    // ezMidiInit(): it calls printf.
    DC_ROUTINE(0x147970, "ezMidiInit__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1479b8: goto L1479b8;
        case 0x1479c4: goto L1479c4;
        case 0x147984: goto L147984;
        default: break;
        }
        call.open(0x10, saves);
        r[4] = {};
        bozo_native_instruction(call.ram, call.ctx, call.rt, 0x14797c); // the port's native site (nothing in its place)
    L147984:
        r[2].ud[0] = 0x1cf0000;
        r[4].ud[0] = 0x1cecec0;
        r[2].ud[0] = 0x10000;
        r[5].ud[0] = r[2].ud[0] | 0x2346;
        r[6] = {};
        bozo_native_instruction(call.ram, call.ctx, call.rt, 0x147998); // the port's native site (nothing in its place)
        if (sd(r[2].ud[0]) < 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x299a20;
            if (call.callGuest(8, 0x104698, 0x1479b8)) // printf
                return;
        L1479b8:
            if (call.checkpoint(32, 0x1479b8))
                return;
            goto L1479b8;
        }
        r[3].ud[0] = 0x2710;
    L1479c4:
        r[2] = r[3];
        r[3].ud[0] = sx(r[3].uw[0] - 0x1);
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1479c4))
                return;
            goto L1479c4;
        }
        r[1].ud[0] = 0x1cf0000;
        r[2].ud[0] = sx(ezMidiClient(call.ram).server);
        if (r[2].ud[0] == 0)
        {
            if (call.checkpoint(32, 0x147984))
                return;
            goto L147984;
        }
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x147970, 0x1479b8, 0x1479c4, 0x147984);

    // ezMidi(int, int): a leaf (no calls).
    DC_ROUTINE(0x147a00, "ezMidi__Fii", leaf, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}};
        switch (call.from)
        {
        case 0x147a20: goto L147a20;
        default: break;
        }
        call.open(0x20, saves);
        r[6] = r[4];
        r[7] = r[5];
        r[10] = {};
        r[3] = {};
        goto L147a24;
    L147a20:
        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
    L147a24:
        r[2].ud[0] = sd(r[3].ud[0]) < 2000 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x147a20))
                return;
            goto L147a20;
        }
        r[2].ud[0] = r[6].ud[0] & 0x8000;
        if (r[2].ud[0] != 0)
        {
            r[10].ud[0] = 0x40;
        }
        r[2].ud[0] = r[6].ud[0] & 0x1000;
        if (r[2].ud[0] != 0)
        {
            dword(call, call.sp()) = 0;
            r[2].ud[0] = 0x1cf0000;
            r[9].ud[0] = 0x1cece80;
            r[2].ud[0] = 0x1cf0000;
            r[4].ud[0] = 0x1cecec0;
            r[5] = r[6];
            r[6] = {};
            r[8].ud[0] = 0x40;
            r[11] = {};
            bozo_native_instruction(call.ram, call.ctx, call.rt, 0x147a70); // the port's native site (nothing in its place)
        }
        else
        {
            r[1].ud[0] = 0x1cf0000;
            ezMidiBuffer(call.ram).value = r[7].uw[0];
            dword(call, call.sp()) = 0;
            r[2].ud[0] = 0x1cf0000;
            r[7].ud[0] = 0x1cece80;
            r[2].ud[0] = 0x1cf0000;
            r[9].ud[0] = 0x1cece80;
            r[2].ud[0] = 0x1cf0000;
            r[4].ud[0] = 0x1cecec0;
            r[5] = r[6];
            r[6] = {};
            r[8].ud[0] = 0x10;
            r[11] = {};
            bozo_native_instruction(call.ram, call.ctx, call.rt, 0x147ab4); // the port's native site (nothing in its place)
        }
        r[1].ud[0] = 0x1cf0000;
        r[2].ud[0] = sx(ezMidiBuffer(call.ram).value);
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x147a00, 0x147a20);

    // ezTransToIOP(void *, void *, int): a leaf (no calls).
    DC_ROUTINE(0x147ae0, "ezTransToIOP__FPvPvi", leaf, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x147b44: goto L147b44;
        default: break;
        }
        call.open(0x20, saves);
        r[1].ud[0] = 0x1cf0000;
        ezTransData(call.ram).data = r[5].uw[0];
        r[1].ud[0] = 0x1cf0000;
        ezTransData(call.ram).addr = r[4].uw[0];
        r[1].ud[0] = 0x1cf0000;
        ezTransData(call.ram).size = r[6].uw[0];
        r[1].ud[0] = 0x1cf0000;
        ezTransData(call.ram).mode = 0;
        r[4] = {};
        bozo_native_instruction(call.ram, call.ctx, call.rt, 0x147b10); // the port's native site (nothing in its place)
        r[2].ud[0] = 0x1cf0000;
        r[4].ud[0] = 0x1cecef0;
        r[5].ud[0] = 1;
        bozo_native_instruction(call.ram, call.ctx, call.rt, 0x147b24); // the port's native site (nothing in its place)
        r[16] = r[2];
        if (r[16].ud[0] == 0)
        {
            r[2].ud[0] = sx(0xffffffff);
        }
        else
        {
        L147b44:
            r[4] = r[16];
            bozo_native_instruction(call.ram, call.ctx, call.rt, 0x147b48); // the port's native site (nothing in its place)
            if (sd(r[2].ud[0]) >= 0)
            {
                if (call.checkpoint(32, 0x147b44))
                    return;
                goto L147b44;
            }
            r[2] = {};
        }
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x147ae0, 0x147b44);
}
