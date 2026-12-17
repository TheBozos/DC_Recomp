// A model's motion, applied to its frames: MotionProc2 makes the motion's bone matrices (0x1CECF00, one per bone)
// for the frames of a Mot_List entry, against the bind pose kept in 0x1CF8A80 (the parent's world matrix, its
// inverse, the model's own) and the motion's base address. That base left guest RAM for the native world (world.h:
// motionBase); this routine is its only reader and writer.
#include "dc/decomp/routine.h"
#include "dc/decomp/world.h"

#include "bozo/recomp.h"

#include <cstdint>
#include <initializer_list>

namespace dc::game
{
    using namespace decomp;

    namespace
    {
        constexpr uint32_t kCopyVector = 0x121830, kCopyMatrix = 0x121840, kUnitMatrix = 0x1218a8;
        constexpr uint32_t kInversMatrix = 0x1216c8, kMulMatrix = 0x1235d0;
        constexpr uint32_t kBones = 0x1cecf00; // the bone matrices made (64 bytes each, 16 per motion step)
        constexpr uint32_t kParent = 0x1cf8a80, kParentInverse = 0x1cf8ac0, kModel = 0x1cf8b00, kModelPos = 0x1cf8b30;
        constexpr uint32_t kFrameBytes = 0x270, kInfBytes = 0xd0; // CFrame, tagFRAME_INF

        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        uint32_t word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        // s2 + n * 0xD0: frame n's tagFRAME_INF.
        uint32_t inf(const Call &call, uint32_t n) { return call.ctx->r[18].uw[0] + n * kInfBytes; }

        // One key on VU0, as the original's macro code does it (every register and the accumulator left as it leaves
        // them): a3 the model's matrix, t0 the motion's position for the bone, a2 the parent's matrix, a0 the
        // weight, a1 the bone's matrix (its translation row made), v1 the parent's inverse, t1 where the bone's world
        // position goes. vf15 = the position taken back through the model's and the parent's matrices, relative to
        // t0's; the bone's row = its own w-scaled row plus that, weighted; t1 = the inverse applied to it.
        void vu0Key(const Call &call)
        {
            R5900Context *ctx = call.ctx;
            auto &vf = ctx->vu0_vf;
            auto &acc = ctx->vu0_acc;
            const auto &r = ctx->r;
            const uint32_t a3 = r[7].uw[0], t0 = r[8].uw[0], a2 = r[6].uw[0], a0 = r[4].uw[0], a1 = r[5].uw[0];
            const uint32_t v1 = r[3].uw[0], t1 = r[9].uw[0];
            auto load = [&](uint32_t a, int n) { bozo::load128(call.ram, ctx, call.rt, a, &vf[n]); };
            using bozo::vu0::bc;
            load(a3 + 0x30, 4);
            load(t0, 10);
            load(a3, 1);
            load(a3 + 0x10, 2);
            load(a3 + 0x20, 3);
            bozo::vu0::sub(ctx, vf[15], vf[10], vf[4], 14);
            bozo::vu0::add(ctx, vf[15], vf[0], bc(vf[0], 0), 1);
            load(a2, 5);
            load(a2 + 0x10, 6);
            load(a2 + 0x20, 7);
            load(a2 + 0x30, 8);
            bozo::vu0::mul(ctx, acc, vf[1], bc(vf[15], 0), 15);
            bozo::vu0::madd(ctx, acc, acc, vf[2], bc(vf[15], 1), 15);
            bozo::vu0::madd(ctx, acc, acc, vf[3], bc(vf[15], 2), 15);
            bozo::vu0::madd(ctx, acc, acc, vf[4], bc(vf[15], 3), 15);
            bozo::vu0::msub(ctx, vf[15], acc, vf[4], bc(vf[0], 3), 14);
            bozo::vu0::add(ctx, vf[15], vf[0], bc(vf[0], 0), 1);
            load(a0, 9);
            load(a1, 11);
            bozo::vu0::mul(ctx, acc, vf[5], bc(vf[15], 0), 15);
            bozo::vu0::madd(ctx, acc, acc, vf[6], bc(vf[15], 1), 15);
            bozo::vu0::madd(ctx, acc, acc, vf[7], bc(vf[15], 2), 15);
            bozo::vu0::madd(ctx, acc, acc, vf[8], bc(vf[15], 3), 15);
            bozo::vu0::msub(ctx, vf[15], acc, vf[10], bc(vf[0], 3), 14);
            bozo::vu0::mul(ctx, acc, vf[11], bc(vf[0], 3), 15);
            load(v1, 20);
            load(v1 + 0x10, 21);
            load(v1 + 0x20, 22);
            load(v1 + 0x30, 23);
            bozo::vu0::madd(ctx, vf[11], acc, vf[15], bc(vf[9], 0), 14);
            bozo::store128(call.ram, ctx, call.rt, a1, &vf[11]);
            bozo::vu0::mul(ctx, acc, vf[20], bc(vf[11], 0), 15);
            bozo::vu0::madd(ctx, acc, acc, vf[21], bc(vf[11], 1), 15);
            bozo::vu0::madd(ctx, acc, acc, vf[22], bc(vf[11], 2), 15);
            bozo::vu0::madd(ctx, vf[16], acc, vf[23], bc(vf[11], 3), 15);
            bozo::store128(call.ram, ctx, call.rt, t1, &vf[16]);
        }
    }

    // int MotionProc2(CFrame *frames, tagMOTION_TYPE *type, tagFRAME_INF *inf, Mot_List *list): a list entry of
    // kind 200 is skipped. For the model's root (the entry's frame is its inf's own parent): the frame's motion
    // object asked for its data (0x12A220, then its vtable's +0x10), the base kept, the bones' matrices copied in
    // (at most 3,000 bytes' worth, or a message), the bind pose set up, the frame marked. Otherwise the parent's
    // pose is multiplied in. Then each of the entry's keys (list + 0x10, 32 bytes each) makes its bone's matrix and
    // position (VU0, below). The entry's result word (+0x14).
    DC_ROUTINE(0x148860, "MotionProc2__FP6CFrameP14tagMOTION_TYPEP12tagFRAME_INFP8Mot_List", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &fu = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        auto s1 = [&] { return r[17].uw[0]; };
        switch (call.from)
        {
        case 0x148904: goto data;
        case 0x148918: goto based;
        case 0x148964: goto told;
        case 0x14899c: goto copied;
        case 0x1489ac: goto unit;
        case 0x1489bc: goto unit2;
        case 0x1489ec: goto inverse;
        case 0x148a1c: goto localUnit;
        case 0x148a44: goto keys;
        case 0x148a5c: goto parentCopied;
        case 0x148aac: goto parentMul;
        case 0x148b04: goto modelMul;
        case 0x148b34: goto localSet;
        case 0x148b64: goto worldSet;
        case 0x148b78: goto posKept;
        case 0x148b90: goto modelInverse;
        case 0x148ba4: goto keys;
        case 0x148bb0: goto key;
        default: break;
        }
        call.open(0xa0, saves);
        r[16] = r[5], r[18] = r[6], r[17] = r[7];
        r[3].ud[0] = sx(word(call, r[7].uw[0] + 8));
        r[2].ud[0] = 0xc8;
        if (r[3].ud[0] == r[2].ud[0])
        {
            r[2].ud[0] = sx(word(call, s1() + 0x14));
            goto done;
        }
        r[5].ud[0] = sx(word(call, s1() + 4));
        r[6].ud[0] = sx(r[4].uw[0] + r[5].uw[0] * kFrameBytes);
        r[3].ud[0] = sx(word(call, s1()));
        r[2].ud[0] = sx(word(call, inf(call, r[3].uw[0])));
        if (r[5].ud[0] != r[2].ud[0])
            goto child;
        r[2].ud[0] = sx(r[3].uw[0] * kFrameBytes);
        r[16].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
        r[4] = r[16];
        if (call.callGuest(8, 0x12a220, 0x148904))
            return;
    data:
        r[4] = r[2];
        r[25].ud[0] = sx(word(call, r[2].uw[0] + 8));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x10));
        if (call.callGuest(8, r[25].uw[0], 0x148918)) // the motion data's virtual +0x10
            return;
    based:
        r[3].ud[0] = sx(word(call, r[2].uw[0] + 0x10));
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        w.motionBase = static_cast<int32_t>(r[2].uw[0]);
        r[3].ud[0] = sx(word(call, s1()));
        r[2].ud[0] = sx(inf(call, r[3].uw[0]));
        r[5].ud[0] = sx(word(call, r[2].uw[0] + 4));
        r[1].ud[0] = r[5].ud[0] < 0xbb9 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = sx(0x299a40);
            r[6].ud[0] = 0xbb8;
            if (call.callGuest(8, 0x104698, 0x148964)) // printf: too many bones
                return;
        }
    told:
        r[3].ud[0] = sx(word(call, s1()));
        r[3].ud[0] = sx(inf(call, r[3].uw[0]));
        r[2].ud[0] = sx(word(call, r[3].uw[0] + 4));
        r[6].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = 0x1cf0000;
        r[4].ud[0] = sx(kBones);
        r[5].ud[0] = sx(word(call, r[3].uw[0] + 8));
        if (call.callGuest(8, 0x1033b0, 0x14899c)) // memcpy
            return;
    copied:
        r[2].ud[0] = 0x1d00000;
        r[4].ud[0] = sx(kParent);
        if (call.callGuest(8, kUnitMatrix, 0x1489ac))
            return;
    unit:
        r[2].ud[0] = 0x1d00000;
        r[4].ud[0] = sx(kModel);
        if (call.callGuest(8, kUnitMatrix, 0x1489bc))
            return;
    unit2:
        r[3].ud[0] = sx(word(call, s1()));
        r[3].ud[0] = sx(inf(call, r[3].uw[0]));
        r[2].ud[0] = 0x1d00000;
        r[4].ud[0] = sx(kParentInverse);
        r[5].ud[0] = sx(r[3].uw[0] + 0x10);
        if (call.callGuest(8, kInversMatrix, 0x1489ec))
            return;
    inverse:
        r[2].ud[0] = 1;
        *Ptr<uint8_t>{call.ram, r[16].uw[0] + 0xba} = 1;
        r[3].ud[0] = sx(word(call, s1() + 4));
        r[2].ud[0] = sx(inf(call, r[3].uw[0]));
        r[4].ud[0] = sx(r[2].uw[0] + 0x50);
        if (call.callGuest(8, kUnitMatrix, 0x148a1c))
            return;
    localUnit:
        r[3].ud[0] = sx(word(call, s1() + 4));
        r[2].ud[0] = sx(inf(call, r[3].uw[0]));
        r[4].ud[0] = sx(r[2].uw[0] + 0x90);
        if (call.callGuest(8, kUnitMatrix, 0x148a44))
            return;
        goto keys;

    child:
        r[4].ud[0] = sx(call.sp() + 0x40);
        r[5].ud[0] = sx(r[6].uw[0] + 0x1d0);
        if (call.callGuest(8, kCopyMatrix, 0x148a5c))
            return;
    parentCopied:
        r[3].ud[0] = sx(word(call, s1() + 4));
        r[2].ud[0] = sx(inf(call, r[3].uw[0]));
        r[3].ud[0] = sx(word(call, r[2].uw[0]));
        r[2].ud[0] = sx(r[3].uw[0] * kInfBytes);
        r[3].ud[0] = sx(r[18].uw[0] + r[2].uw[0]);
        r[2].ud[0] = 0x1d00000;
        r[4].ud[0] = sx(kParent);
        r[5].ud[0] = sx(r[3].uw[0] + 0x90);
        r[6].ud[0] = sx(call.sp() + 0x40);
        if (call.callGuest(8, kMulMatrix, 0x148aac))
            return;
    parentMul:
    {
        r[4].ud[0] = sx(word(call, s1() + 4));
        r[2].ud[0] = sx(inf(call, r[4].uw[0]));
        r[3].ud[0] = sx(word(call, r[2].uw[0]));
        r[2].ud[0] = sx(r[3].uw[0] * kInfBytes);
        const uint32_t parent = r[18].uw[0] + r[2].uw[0];
        r[3].ud[0] = sx(r[4].uw[0] << 6);
        r[2].ud[0] = sx(word(call, r[16].uw[0]));
        r[6].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = 0x1d00000;
        r[4].ud[0] = sx(kModel);
        r[5].ud[0] = sx(parent + 0x50);
        if (call.callGuest(8, kMulMatrix, 0x148b04))
            return;
    }
    modelMul:
        r[3].ud[0] = sx(word(call, s1() + 4));
        r[2].ud[0] = sx(inf(call, r[3].uw[0]));
        r[4].ud[0] = sx(r[2].uw[0] + 0x50);
        r[2].ud[0] = 0x1d00000;
        r[5].ud[0] = sx(kModel);
        if (call.callGuest(8, kCopyMatrix, 0x148b34))
            return;
    localSet:
        r[3].ud[0] = sx(word(call, s1() + 4));
        r[2].ud[0] = sx(inf(call, r[3].uw[0]));
        r[4].ud[0] = sx(r[2].uw[0] + 0x90);
        r[2].ud[0] = 0x1d00000;
        r[5].ud[0] = sx(kParent);
        if (call.callGuest(8, kCopyMatrix, 0x148b64))
            return;
    worldSet:
        r[4].ud[0] = sx(call.sp() + 0x80);
        r[2].ud[0] = 0x1d00000;
        r[5].ud[0] = sx(kModelPos);
        if (call.callGuest(8, kCopyVector, 0x148b78))
            return;
    posKept:
        r[2].ud[0] = 0x1d00000;
        r[4].ud[0] = sx(kModel);
        r[2].ud[0] = 0x1d00000;
        r[5].ud[0] = sx(kModel);
        if (call.callGuest(8, kInversMatrix, 0x148b90))
            return;
    modelInverse:
        r[2].ud[0] = 0x1d00000;
        r[4].ud[0] = sx(kModelPos);
        r[5].ud[0] = sx(call.sp() + 0x80);
        if (call.callGuest(8, kCopyVector, 0x148ba4))
            return;

    keys:
        r[2] = r[0];
        for (;;)
        {
            r[3].ud[0] = sx(word(call, s1() + 0xc));
            r[3].ud[0] = r[2].ud[0] < r[3].ud[0] ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x148bb0))
                return;
        key:
        {
            // The key (32 bytes): its bone, then at +0x10 its weight; the bone's matrix and the motion's position
            // for it.
            const uint32_t keyAt = r[2].uw[0] << 5;
            r[4].ud[0] = sx(keyAt);
            r[3].ud[0] = sx(keyAt + word(call, s1() + 0x10));
            fu[1] = word(call, call.gpRelative(-0x7f34));
            fu[0] = word(call, r[3].uw[0] + 0x10);
            fu[0] = bozo::fmul(call.ctx, fu[1], fu[0]);
            *Ptr<uint32_t>{call.ram, call.sp() + 0x90} = fu[0];
            r[3].ud[0] = sx(word(call, word(call, s1() + 0x10) + keyAt));
            r[5].ud[0] = sx(r[3].uw[0] << 4);
            r[9].ud[0] = sx(static_cast<uint32_t>(w.motionBase) + r[5].uw[0]);
            r[4].ud[0] = sx(word(call, s1()));
            r[3].ud[0] = sx(word(call, inf(call, r[4].uw[0]) + 8));
            r[8].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
            r[7].ud[0] = sx(kModel);
            r[6].ud[0] = sx(kParent);
            r[5].ud[0] = sx(kBones + r[5].uw[0]);
            r[4].ud[0] = sx(call.sp() + 0x90);
            r[3].ud[0] = sx(kParentInverse);
            vu0Key(call);
            r[2].ud[0] = sx(r[2].uw[0] + 1);
        }
        }
        r[2].ud[0] = sx(word(call, s1() + 0x14));
    done:
        call.close(0xa0, saves);
    }
    DC_RESUMES(0x148860, 0x148904, 0x148918, 0x148964, 0x14899c, 0x1489ac, 0x1489bc, 0x1489ec, 0x148a1c, 0x148a44,
               0x148a5c, 0x148aac, 0x148b04, 0x148b34, 0x148b64, 0x148b78, 0x148b90, 0x148ba4, 0x148bb0);
}
