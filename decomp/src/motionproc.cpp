// A model's motion, applied to its frames: MotionProc2 makes the motion's bone matrices (0x1CECF00, one per bone)
// for the frames of a Mot_List entry, against the bind pose kept in 0x1CF8A80 (the parent's world matrix, its
// inverse, the model's own) and the motion's base address. That base left guest RAM for the native world (world.h:
// motionBase); this routine is its only reader and writer.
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
        constexpr uint32_t kCopyVector = 0x121830, kCopyMatrix = 0x121840, kUnitMatrix = 0x1218a8;
        constexpr uint32_t kInversMatrix = 0x1216c8, kMulMatrix = 0x1235d0;
        constexpr uint32_t kBones = 0x1cecf00; // the bone matrices made (64 bytes each, 16 per motion step)
        constexpr uint32_t kParent = 0x1cf8a80, kParentInverse = 0x1cf8ac0, kModel = 0x1cf8b00, kModelPos = 0x1cf8b30;
        constexpr uint32_t kFrameBytes = 0x270, kInfBytes = 0xd0; // CFrame, tagFRAME_INF

        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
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
            auto load = [&](uint32_t a, int n) { lq(call.ram, a, &vf[n]); };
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
            sq(call.ram, a1, &vf[11]);
            bozo::vu0::mul(ctx, acc, vf[20], bc(vf[11], 0), 15);
            bozo::vu0::madd(ctx, acc, acc, vf[21], bc(vf[11], 1), 15);
            bozo::vu0::madd(ctx, acc, acc, vf[22], bc(vf[11], 2), 15);
            bozo::vu0::madd(ctx, vf[16], acc, vf[23], bc(vf[11], 3), 15);
            sq(call.ram, t1, &vf[16]);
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
        if (r[5].ud[0] == r[2].ud[0])
        {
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
            DC_FIELD(CFrameVu1, visualDirty, call.ram, r[16].uw[0]) = 1;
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

        }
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

    // int CreateAnimeDataEX(tagMOTION_TYPE *, CDataAlloc2<1> *, MOTION_FILE_INFO *): a motion's animation data built
    // from its file.
    DC_ROUTINE(0x149090, "CreateAnimeDataEX__FP14tagMOTION_TYPEP14CDataAlloc2<1>P16MOTION_FILE_INFO", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {21, 0x50}, {20, 0x40}, {19, 0x30},
                                                                    {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1490e0: goto L1490e0;
        case 0x1490f8: goto L1490f8;
        case 0x149120: goto L149120;
        case 0x149160: goto L149160;
        case 0x149184: goto L149184;
        case 0x14910c: goto L14910c;
        case 0x1491bc: goto L1491bc;
        case 0x149208: goto L149208;
        case 0x149248: goto L149248;
        case 0x14926c: goto L14926c;
        case 0x1491f4: goto L1491f4;
        case 0x1492a4: goto L1492a4;
        default: break;
        }
        call.open(0x70, saves);
        r[17] = r[4];
        r[16] = r[5];
        r[21] = r[6];
        r[2].ud[0] = sx(DC_FIELD(MotionFileInfo, bbpName, call.ram, r[6].uw[0]));
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = sx(DC_FIELD(MotionFileInfo, bbpSize, call.ram, r[21].uw[0]));
            r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 4));
            r[5].ud[0] = sx(r[2].uw[0] + 0x1);
            r[4] = r[16];
            if (call.callGuest(8, 0x1278a0, 0x1490e0)) // CDataAlloc2_1_::Alloc
                return;
        L1490e0:
            DC_FIELD(MotionType, bbpData, call.ram, r[17].uw[0]) = r[2].uw[0];
            r[6].ud[0] = sx(DC_FIELD(MotionFileInfo, bbpSize, call.ram, r[21].uw[0]));
            r[4].ud[0] = sx(DC_FIELD(MotionType, bbpData, call.ram, r[17].uw[0]));
            r[5].ud[0] = sx(DC_FIELD(MotionFileInfo, bbpData, call.ram, r[21].uw[0]));
            if (call.callGuest(8, 0x1033b0, 0x1490f8)) // memcpy
                return;
        }
    L1490f8:
        r[2].ud[0] = sx(DC_FIELD(MotionFileInfo, motName, call.ram, r[21].uw[0]));
        if (r[2].ud[0] != 0)
        {
            r[20].ud[0] = sx(DC_FIELD(MotionFileInfo, motData, call.ram, r[21].uw[0]));
            DC_FIELD(MotionType, motKeys, call.ram, r[17].uw[0]) = 0;
        L14910c:
            r[19] = r[20];
            r[4] = r[16];
            r[5].ud[0] = 3;
            if (call.callGuest(8, 0x1278a0, 0x149120)) // CDataAlloc2_1_::Alloc
                return;
        L149120:
            r[18] = r[2];
            r[3].ud[0] = sx(word(call, r[20].uw[0]));
            word(call, r[2].uw[0]) = r[3].uw[0];
            r[3].ud[0] = sx(word(call, r[20].uw[0] + 0x4));
            word(call, r[2].uw[0] + 0x4) = r[3].uw[0];
            r[3].ud[0] = sx(word(call, r[20].uw[0] + 0x10));
            word(call, r[2].uw[0] + 0xc) = r[3].uw[0];
            r[3].ud[0] = sx(word(call, r[20].uw[0] + 0x8));
            word(call, r[2].uw[0] + 0x8) = r[3].uw[0];
            r[2].ud[0] = sx(word(call, r[2].uw[0] + 0xc));
            r[2].ud[0] = sx(r[2].uw[0] << 5);
            r[2].ud[0] = sx(r[2].uw[0] >> 4);
            r[5].ud[0] = sx(r[2].uw[0] + 0x1);
            r[4] = r[16];
            if (call.callGuest(8, 0x1278a0, 0x149160)) // CDataAlloc2_1_::Alloc
                return;
        L149160:
            word(call, r[18].uw[0] + 0x10) = r[2].uw[0];
            r[20].ud[0] = sx(r[20].uw[0] + 0x20);
            r[5] = r[20];
            r[2].ud[0] = sx(word(call, r[18].uw[0] + 0xc));
            r[6].ud[0] = sx(r[2].uw[0] << 5);
            r[20].ud[0] = sx(r[20].uw[0] + r[6].uw[0]);
            r[4].ud[0] = sx(word(call, r[18].uw[0] + 0x10));
            if (call.callGuest(8, 0x1033b0, 0x149184)) // memcpy
                return;
        L149184:
            r[2].ud[0] = sx(DC_FIELD(MotionType, motKeys, call.ram, r[17].uw[0]));
            if (r[2].ud[0] == 0)
            {
                word(call, r[18].uw[0] + 0x14) = 0;
            }
            else
            {
                word(call, r[18].uw[0] + 0x14) = r[2].uw[0];
            }
            DC_FIELD(MotionType, motKeys, call.ram, r[17].uw[0]) = r[18].uw[0];
            r[2].ud[0] = word(call, r[19].uw[0] + 0x14);
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x14910c))
                    return;
                goto L14910c;
            }
            r[3] = {};
            goto L1491d0;
        L1491bc:
            r[4] = r[3];
            r[3] = r[5];
            r[2].ud[0] = sx(word(call, r[5].uw[0] + 0x14));
            DC_FIELD(MotionType, motKeys, call.ram, r[17].uw[0]) = r[2].uw[0];
            word(call, r[5].uw[0] + 0x14) = r[4].uw[0];
        L1491d0:
            r[5].ud[0] = sx(DC_FIELD(MotionType, motKeys, call.ram, r[17].uw[0]));
            if (r[5].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1491bc))
                    return;
                goto L1491bc;
            }
            DC_FIELD(MotionType, motKeys, call.ram, r[17].uw[0]) = r[3].uw[0];
        }
        r[2].ud[0] = sx(DC_FIELD(MotionFileInfo, wgtName, call.ram, r[21].uw[0]));
        if (r[2].ud[0] != 0)
        {
            r[20].ud[0] = sx(DC_FIELD(MotionFileInfo, wgtData, call.ram, r[21].uw[0]));
            DC_FIELD(MotionType, wgtKeys, call.ram, r[17].uw[0]) = 0;
        L1491f4:
            r[19] = r[20];
            r[4] = r[16];
            r[5].ud[0] = 3;
            if (call.callGuest(8, 0x1278a0, 0x149208)) // CDataAlloc2_1_::Alloc
                return;
        L149208:
            r[18] = r[2];
            r[3].ud[0] = sx(word(call, r[20].uw[0]));
            word(call, r[2].uw[0]) = r[3].uw[0];
            r[3].ud[0] = sx(word(call, r[20].uw[0] + 0x4));
            word(call, r[2].uw[0] + 0x4) = r[3].uw[0];
            r[3].ud[0] = sx(word(call, r[20].uw[0] + 0x10));
            word(call, r[2].uw[0] + 0xc) = r[3].uw[0];
            r[3].ud[0] = sx(word(call, r[20].uw[0] + 0x8));
            word(call, r[2].uw[0] + 0x8) = r[3].uw[0];
            r[2].ud[0] = sx(word(call, r[2].uw[0] + 0xc));
            r[2].ud[0] = sx(r[2].uw[0] << 5);
            r[2].ud[0] = sx(r[2].uw[0] >> 4);
            r[5].ud[0] = sx(r[2].uw[0] + 0x1);
            r[4] = r[16];
            if (call.callGuest(8, 0x1278a0, 0x149248)) // CDataAlloc2_1_::Alloc
                return;
        L149248:
            word(call, r[18].uw[0] + 0x10) = r[2].uw[0];
            r[20].ud[0] = sx(r[20].uw[0] + 0x20);
            r[5] = r[20];
            r[2].ud[0] = sx(word(call, r[18].uw[0] + 0xc));
            r[6].ud[0] = sx(r[2].uw[0] << 5);
            r[20].ud[0] = sx(r[20].uw[0] + r[6].uw[0]);
            r[4].ud[0] = sx(word(call, r[18].uw[0] + 0x10));
            if (call.callGuest(8, 0x1033b0, 0x14926c)) // memcpy
                return;
        L14926c:
            r[2].ud[0] = sx(DC_FIELD(MotionType, wgtKeys, call.ram, r[17].uw[0]));
            if (r[2].ud[0] == 0)
            {
                word(call, r[18].uw[0] + 0x14) = 0;
            }
            else
            {
                word(call, r[18].uw[0] + 0x14) = r[2].uw[0];
            }
            DC_FIELD(MotionType, wgtKeys, call.ram, r[17].uw[0]) = r[18].uw[0];
            r[2].ud[0] = word(call, r[19].uw[0] + 0x14);
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1491f4))
                    return;
                goto L1491f4;
            }
            r[3] = {};
            goto L1492b8;
        L1492a4:
            r[4] = r[3];
            r[3] = r[5];
            r[2].ud[0] = sx(word(call, r[5].uw[0] + 0x14));
            DC_FIELD(MotionType, wgtKeys, call.ram, r[17].uw[0]) = r[2].uw[0];
            word(call, r[5].uw[0] + 0x14) = r[4].uw[0];
        L1492b8:
            r[5].ud[0] = sx(DC_FIELD(MotionType, wgtKeys, call.ram, r[17].uw[0]));
            if (r[5].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1492a4))
                    return;
                goto L1492a4;
            }
            DC_FIELD(MotionType, wgtKeys, call.ram, r[17].uw[0]) = r[3].uw[0];
        }
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x70, saves);
    }
    DC_RESUMES(0x149090, 0x1490e0, 0x1490f8, 0x149120, 0x149160, 0x149184, 0x14910c, 0x1491bc, 0x149208, 0x149248,
               0x14926c, 0x1491f4, 0x1492a4);

    // int AnimeDataInit(CFrame *, tagMOTION_TYPE *, CDataAlloc2<1> *, tagFRAME_INF *): a frame tree's animation data
    // set up.
    DC_ROUTINE(0x1493a0, "AnimeDataInit__FP6CFrameP14tagMOTION_TYPEP14CDataAlloc2<1>P12tagFRAME_INF", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
                                                                    {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1493e8: goto L1493e8;
        case 0x149438: goto L149438;
        case 0x1493f8: goto L1493f8;
        case 0x1494b0: goto L1494b0;
        case 0x149514: goto L149514;
        case 0x149550: goto L149550;
        case 0x14956c: goto L14956c;
        case 0x149594: goto L149594;
        case 0x1495e4: goto L1495e4;
        case 0x149610: goto L149610;
        case 0x149654: goto L149654;
        case 0x14961c: goto L14961c;
        case 0x149474: goto L149474;
        default: break;
        }
        call.open(0xe0, saves);
        r[22] = r[4];
        r[23] = r[6];
        r[21] = r[7];
        r[17].ud[0] = sx(DC_FIELD(MotionType, wgtKeys, call.ram, r[5].uw[0]));
        r[18].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x128020, 0x1493e8)) // C::GetFrameNum
            return;
    L1493e8:
        r[30] = r[2];
        r[19] = {};
        goto L149460;
    L1493f8:
        r[2].ud[0] = sx(r[19].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 3);
        r[2].ud[0] = sx(r[2].uw[0] - r[19].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[16].ud[0] = sx(r[22].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[19].uw[0] << 1);
        r[2].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[20].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
        r[4].ud[0] = sx(r[20].uw[0] + 0x10);
        r[5].ud[0] = sx(r[16].uw[0] + 0x1d0);
        if (call.callGuest(8, 0x121840, 0x149438)) // sceVu0CopyMatrix
            return;
    L149438:
        r[2].ud[0] = sx(word(call, r[16].uw[0] + 0x110));
        r[3].ud[0] = sx(r[2].uw[0] - r[22].uw[0]);
        r[2].ud[0] = 0x270;
        bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
        if (r[2].ud[0] == 0)
        {
            call.ctx->pc = 0x149450; bozo_break(call.ram, call.ctx, call.rt, 0x7);
        }
        r[2].ud[0] = call.ctx->lo;
        word(call, r[20].uw[0]) = r[2].uw[0];
        r[19].ud[0] = sx(r[19].uw[0] + 0x1);
    L149460:
        r[2].ud[0] = sd(r[19].ud[0]) < sd(r[30].ud[0]) ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1493f8))
                return;
            goto L1493f8;
        }
        goto L149678;
    L149474:
        r[3].ud[0] = sx(word(call, r[17].uw[0] + 0x8));
        r[2].ud[0] = 0xc8;
        if (r[3].ud[0] != r[2].ud[0])
        {
            r[4].ud[0] = sx(word(call, r[17].uw[0] + 0x4));
            r[2].ud[0] = sx(r[4].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 3);
            r[2].ud[0] = sx(r[2].uw[0] - r[4].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[2].ud[0] = sx(r[22].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x110));
            r[19] = {};
            goto L1494d4;
        L1494b0:
            r[3].ud[0] = sx(r[19].uw[0] << 2);
            r[3].ud[0] = sx(r[3].uw[0] + r[19].uw[0]);
            r[3].ud[0] = sx(r[3].uw[0] << 3);
            r[3].ud[0] = sx(r[3].uw[0] - r[19].uw[0]);
            r[3].ud[0] = sx(r[3].uw[0] << 4);
            r[3].ud[0] = sx(r[22].uw[0] + r[3].uw[0]);
            if (r[2].ud[0] != r[3].ud[0])
            {
                r[19].ud[0] = sx(r[19].uw[0] + 0x1);
            L1494d4:
                r[3].ud[0] = r[19].ud[0] < r[4].ud[0] ? 1 : 0;
                if (r[3].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x1494b0))
                        return;
                    goto L1494b0;
                }
            }
            r[4].ud[0] = sx(word(call, r[17].uw[0]));
            if (r[18].ud[0] != r[4].ud[0])
            {
                r[2].ud[0] = sx(r[4].uw[0] << 2);
                r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 3);
                r[2].ud[0] = sx(r[2].uw[0] - r[4].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[16].ud[0] = sx(r[22].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sx(word(call, r[16].uw[0] + 0x110));
                r[19] = {};
                goto L149538;
            L149514:
                r[3].ud[0] = sx(r[19].uw[0] << 2);
                r[3].ud[0] = sx(r[3].uw[0] + r[19].uw[0]);
                r[3].ud[0] = sx(r[3].uw[0] << 3);
                r[3].ud[0] = sx(r[3].uw[0] - r[19].uw[0]);
                r[3].ud[0] = sx(r[3].uw[0] << 4);
                r[3].ud[0] = sx(r[22].uw[0] + r[3].uw[0]);
                if (r[2].ud[0] != r[3].ud[0])
                {
                    r[19].ud[0] = sx(r[19].uw[0] + 0x1);
                L149538:
                    r[3].ud[0] = r[19].ud[0] < r[4].ud[0] ? 1 : 0;
                    if (r[3].ud[0] != 0)
                    {
                        if (call.checkpoint(32, 0x149514))
                            return;
                        goto L149514;
                    }
                }
                r[4] = r[16];
                if (call.callGuest(8, 0x12a220, 0x149550)) // CFrameVu1::GetVisual
                    return;
            L149550:
                if (r[2].ud[0] != 0)
                {
                    r[4] = r[2];
                    r[25].ud[0] = sx(word(call, r[2].uw[0] + 0x8));
                    r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x10));
                    if (call.callGuest(8, r[25].uw[0], 0x14956c))
                        return;
                L14956c:
                    r[18] = r[2];
                    r[3].ud[0] = sx(word(call, r[2].uw[0] + 0x10));
                    r[16].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[2].ud[0] = sx(word(call, r[2].uw[0] + 0xc));
                    r[2].ud[0] = sx(r[2].uw[0] << 4);
                    r[2].ud[0] = sx(r[2].uw[0] >> 4);
                    r[5].ud[0] = sx(r[2].uw[0] + 0x1);
                    r[4] = r[23];
                    if (call.callGuest(8, 0x1278a0, 0x149594)) // CDataAlloc2_1_::Alloc
                        return;
                L149594:
                    r[4].ud[0] = sx(word(call, r[17].uw[0]));
                    r[3].ud[0] = sx(r[4].uw[0] << 1);
                    r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                    r[3].ud[0] = sx(r[3].uw[0] << 2);
                    r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                    r[3].ud[0] = sx(r[3].uw[0] << 4);
                    r[3].ud[0] = sx(r[3].uw[0] + r[21].uw[0]);
                    word(call, r[3].uw[0] + 0x8) = r[2].uw[0];
                    r[4].ud[0] = sx(word(call, r[18].uw[0] + 0xc));
                    r[3].ud[0] = sx(word(call, r[17].uw[0]));
                    r[2].ud[0] = sx(r[3].uw[0] << 1);
                    r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[2].ud[0] = sx(r[2].uw[0] << 2);
                    r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[2].ud[0] = sx(r[2].uw[0] << 4);
                    r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                    word(call, r[2].uw[0] + 0x4) = r[4].uw[0];
                    r[4].ud[0] = sx(call.sp() + 0xa0);
                    if (call.callGuest(8, 0x1218a8, 0x1495e4)) // sceVu0UnitMatrix
                        return;
                L1495e4:
                    r[3].ud[0] = sx(word(call, r[17].uw[0]));
                    r[2].ud[0] = sx(r[3].uw[0] << 1);
                    r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[2].ud[0] = sx(r[2].uw[0] << 2);
                    r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[2].ud[0] = sx(r[2].uw[0] << 4);
                    r[2].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
                    r[4].ud[0] = sx(call.sp() + 0xa0);
                    r[5].ud[0] = sx(r[2].uw[0] + 0x10);
                    if (call.callGuest(8, 0x121840, 0x149610)) // sceVu0CopyMatrix
                        return;
                L149610:
                    r[19] = {};
                    goto L149658;
                L14961c:
                    r[5].ud[0] = sx(r[19].uw[0] << 4);
                    r[3].ud[0] = sx(word(call, r[17].uw[0]));
                    r[2].ud[0] = sx(r[3].uw[0] << 1);
                    r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[2].ud[0] = sx(r[2].uw[0] << 2);
                    r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[2].ud[0] = sx(r[2].uw[0] << 4);
                    r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                    r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x8));
                    r[4].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
                    r[6].ud[0] = sx(r[16].uw[0] + r[5].uw[0]);
                    r[5].ud[0] = sx(call.sp() + 0xa0);
                    if (call.callGuest(8, 0x121588, 0x149654)) // sceVu0ApplyMatrix
                        return;
                L149654:
                    r[19].ud[0] = sx(r[19].uw[0] + 0x1);
                L149658:
                    r[2].ud[0] = sx(word(call, r[18].uw[0] + 0xc));
                    r[2].ud[0] = r[19].ud[0] < r[2].ud[0] ? 1 : 0;
                    if (r[2].ud[0] != 0)
                    {
                        if (call.checkpoint(32, 0x14961c))
                            return;
                        goto L14961c;
                    }
                }
                r[18].ud[0] = sx(word(call, r[17].uw[0]));
            }
        }
        r[17].ud[0] = sx(word(call, r[17].uw[0] + 0x14));
    L149678:
        if (r[17].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x149474))
                return;
            goto L149474;
        }
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0xe0, saves);
    }
    DC_RESUMES(0x1493a0, 0x1493e8, 0x149438, 0x1493f8, 0x1494b0, 0x149514, 0x149550, 0x14956c, 0x149594, 0x1495e4,
               0x149610, 0x149654, 0x14961c, 0x149474);

    // int AnimeDataInit(CFrame *, tagMOTION_TYPE *, CDataAlloc2<1> *, tagFRAME_INF **): the same, for a list of frame
    // infos.
    DC_ROUTINE(0x149300, "AnimeDataInit__FP6CFrameP14tagMOTION_TYPEP14CDataAlloc2<1>PP12tagFRAME_INF", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x149330: goto L149330;
        case 0x14935c: goto L14935c;
        case 0x149378: goto L149378;
        default: break;
        }
        call.open(0x50, saves);
        r[19] = r[4];
        r[18] = r[5];
        r[17] = r[6];
        r[16] = r[7];
        if (call.callGuest(8, 0x128020, 0x149330)) // C::GetFrameNum
            return;
    L149330:
        r[3].ud[0] = sx(r[2].uw[0] + 0xa);
        r[2].ud[0] = sx(r[3].uw[0] << 1);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] >> 4);
        r[5].ud[0] = sx(r[2].uw[0] + 0x1);
        r[4] = r[17];
        if (call.callGuest(8, 0x127900, 0x14935c)) // CDataAlloc2_1_::Alloc64
            return;
    L14935c:
        word(call, r[16].uw[0]) = r[2].uw[0];
        r[4] = r[19];
        r[5] = r[18];
        r[6] = r[17];
        r[7].ud[0] = sx(word(call, r[16].uw[0]));
        if (call.callGuest(8, 0x1493a0, 0x149378)) // AnimeDataInit
            return;
    L149378:
        goto out;
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x149300, 0x149330, 0x14935c, 0x149378);

    // SetMotionEX(CFrame *, tagMOTION_TYPE *, MOTION_INFO *, MOTION_STATE *, tagFRAME_INF *): it calls fptoui,
    // MotionProc, LookAt, MotionProc2.
    DC_ROUTINE(0x148d00,
               "SetMotionEX__FP6CFrameP14tagMOTION_TYPEP11MOTION_INFOP12MOTION_STATEP12tagFRAME_INF", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x148d70: goto L148d70;
        case 0x148e1c: goto L148e1c;
        case 0x148e08: goto L148e08;
        case 0x148e50: goto L148e50;
        case 0x148e6c: goto L148e6c;
        case 0x148e8c: goto L148e8c;
        case 0x148e78: goto L148e78;
        case 0x148eb0: goto L148eb0;
        case 0x148f28: goto L148f28;
        case 0x148f14: goto L148f14;
        case 0x148f58: goto L148f58;
        case 0x148f74: goto L148f74;
        case 0x148f98: goto L148f98;
        case 0x148f80: goto L148f80;
        case 0x148fc4: goto L148fc4;
        default: break;
        }
        call.open(0x60, saves);
        r[20] = r[4];
        r[19] = r[5];
        r[18] = r[6];
        r[17] = r[7];
        r[16] = r[8];
        r[2].ud[0] = sx(DC_FIELD(MotionState, motionPlaying, call.ram, r[7].uw[0]));
        r[3].ud[0] = sx(DC_FIELD(MotionState, motion, call.ram, r[7].uw[0]));
        if (r[2].ud[0] == r[3].ud[0])
        {
            r[2].ud[0] = sx(DC_FIELD(MotionState, blending, call.ram, r[17].uw[0]));
            if (r[2].ud[0] == 0)
                goto L148ea0;
        }
        r[2].ud[0] = sx(DC_FIELD(MotionState, blending, call.ram, r[17].uw[0]));
        if (r[2].ud[0] == 0)
        {
            DC_FIELD(MotionState, blend, call.ram, r[17].uw[0]) = 0;
        }
        r[2].ud[0] = 1;
        DC_FIELD(MotionState, blending, call.ram, r[17].uw[0]) = r[2].uw[0];
        f[12] = DC_FIELD(MotionState, time, call.ram, r[17].uw[0]);
        if (call.callGuest(8, 0x111140, 0x148d70)) // fptoui
            return;
    L148d70:
        DC_FIELD(MotionState, key, call.ram, r[17].uw[0]) = r[2].uw[0];
        f[1] = DC_FIELD(MotionState, blendStep, call.ram, r[17].uw[0]);
        f[0] = DC_FIELD(MotionState, blend, call.ram, r[17].uw[0]);
        f[0] = bozo::fadd(call.ctx, f[0], f[1]);
        DC_FIELD(MotionState, blend, call.ram, r[17].uw[0]) = f[0];
        r[3].ud[0] = sx(DC_FIELD(MotionState, motion, call.ram, r[17].uw[0]));
        DC_FIELD(MotionState, motionPlaying, call.ram, r[17].uw[0]) = r[3].uw[0];
        f[1] = DC_FIELD(MotionState, blend, call.ram, r[17].uw[0]);
        r[3].ud[0] = 0x3f800000;
        f[0] = r[3].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L148dfc;
        }
        r[3].ud[0] = sx(DC_FIELD(MotionState, nextKey, call.ram, r[17].uw[0]));
        if (sd(r[3].ud[0]) >= 0)
        {
            f[0] = r[3].uw[0];
            f[0] = bozo::ps2f::fromInt(f[0]);
        }
        else
        {
            r[4].ud[0] = sx(r[3].uw[0] >> 1);
            r[3].ud[0] = r[3].ud[0] & 0x1;
            r[4].ud[0] = r[4].ud[0] | r[3].ud[0];
            f[0] = r[4].uw[0];
            f[0] = bozo::ps2f::fromInt(f[0]);
            f[0] = bozo::fadd(call.ctx, f[0], f[0]);
        }
        DC_FIELD(MotionState, time, call.ram, r[17].uw[0]) = f[0];
        r[3].ud[0] = sx(DC_FIELD(MotionState, nextKey, call.ram, r[17].uw[0]));
        DC_FIELD(MotionState, key, call.ram, r[17].uw[0]) = r[3].uw[0];
        DC_FIELD(MotionState, blend, call.ram, r[17].uw[0]) = 0;
        DC_FIELD(MotionState, blending, call.ram, r[17].uw[0]) = 0;
    L148dfc:
        r[7].ud[0] = sx(DC_FIELD(MotionType, motKeys, call.ram, r[19].uw[0]));
        goto L148e20;
    L148e08:
        r[4] = r[20];
        r[5] = r[17];
        r[6] = r[7];
        if (call.callGuest(8, 0x147d20, 0x148e1c)) // MotionProc
            return;
    L148e1c:
        r[7] = r[2];
    L148e20:
        if (r[7].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x148e08))
                return;
            goto L148e08;
        }
        r[3].ud[0] = sx(DC_FIELD(MotionState, lookAtOn, call.ram, r[17].uw[0]));
        if (r[3].ud[0] != 0)
        {
            r[5].ud[0] = sx(DC_FIELD(MotionState, lookTarget, call.ram, r[17].uw[0]));
            if (r[5].ud[0] != 0)
            {
                r[4].ud[0] = sx(DC_FIELD(MotionState, lookFrame, call.ram, r[17].uw[0]));
                r[6].ud[0] = sx(DC_FIELD(MotionState, lookConstraint, call.ram, r[17].uw[0]));
                if (call.callGuest(8, 0x149bd0, 0x148e50)) // LookAt
                    return;
            L148e50:
                goto L148e6c;
            }
            r[4].ud[0] = sx(DC_FIELD(MotionState, lookFrame, call.ram, r[17].uw[0]));
            r[5].ud[0] = sx(r[17].uw[0] + 0x30);
            r[6].ud[0] = sx(DC_FIELD(MotionState, lookConstraint, call.ram, r[17].uw[0]));
            if (call.callGuest(8, 0x149910, 0x148e6c)) // LookAt
                return;
        }
    L148e6c:
        r[7].ud[0] = sx(DC_FIELD(MotionType, wgtKeys, call.ram, r[19].uw[0]));
        goto L148e90;
    L148e78:
        r[4] = r[20];
        r[5] = r[19];
        r[6] = r[16];
        if (call.callGuest(8, 0x148860, 0x148e8c)) // MotionProc2
            return;
    L148e8c:
        r[7] = r[2];
    L148e90:
        if (r[7].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x148e78))
                return;
            goto L148e78;
        }
        goto L14906c;
    L148ea0:
        DC_FIELD(MotionState, motionPlaying, call.ram, r[17].uw[0]) = r[3].uw[0];
        f[12] = DC_FIELD(MotionState, time, call.ram, r[17].uw[0]);
        if (call.callGuest(8, 0x111140, 0x148eb0)) // fptoui
            return;
    L148eb0:
        DC_FIELD(MotionState, key, call.ram, r[17].uw[0]) = r[2].uw[0];
        r[2].ud[0] = sx(DC_FIELD(MotionState, key, call.ram, r[17].uw[0]));
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        DC_FIELD(MotionState, nextKey, call.ram, r[17].uw[0]) = r[2].uw[0];
        r[2].ud[0] = sx(DC_FIELD(MotionState, key, call.ram, r[17].uw[0]));
        if (sd(r[2].ud[0]) >= 0)
        {
            f[0] = r[2].uw[0];
            f[1] = bozo::ps2f::fromInt(f[0]);
        }
        else
        {
            r[3].ud[0] = sx(r[2].uw[0] >> 1);
            r[2].ud[0] = r[2].ud[0] & 0x1;
            r[3].ud[0] = r[3].ud[0] | r[2].ud[0];
            f[0] = r[3].uw[0];
            f[1] = bozo::ps2f::fromInt(f[0]);
            f[1] = bozo::fadd(call.ctx, f[1], f[1]);
        }
        f[0] = DC_FIELD(MotionState, time, call.ram, r[17].uw[0]);
        f[0] = bozo::fsub(call.ctx, f[0], f[1]);
        DC_FIELD(MotionState, blend, call.ram, r[17].uw[0]) = f[0];
        r[2].ud[0] = sx(DC_FIELD(MotionType, motKeys, call.ram, r[19].uw[0]));
        goto L148f28;
    L148f14:
        r[4] = r[20];
        r[5] = r[17];
        r[6] = r[2];
        if (call.callGuest(8, 0x147d20, 0x148f28)) // MotionProc
            return;
    L148f28:
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x148f14))
                return;
            goto L148f14;
        }
        r[2].ud[0] = sx(DC_FIELD(MotionState, lookAtOn, call.ram, r[17].uw[0]));
        if (r[2].ud[0] != 0)
        {
            r[5].ud[0] = sx(DC_FIELD(MotionState, lookTarget, call.ram, r[17].uw[0]));
            if (r[5].ud[0] != 0)
            {
                r[4].ud[0] = sx(DC_FIELD(MotionState, lookFrame, call.ram, r[17].uw[0]));
                r[6].ud[0] = sx(DC_FIELD(MotionState, lookConstraint, call.ram, r[17].uw[0]));
                if (call.callGuest(8, 0x149bd0, 0x148f58)) // LookAt
                    return;
            L148f58:
                goto L148f74;
            }
            r[4].ud[0] = sx(DC_FIELD(MotionState, lookFrame, call.ram, r[17].uw[0]));
            r[5].ud[0] = sx(r[17].uw[0] + 0x30);
            r[6].ud[0] = sx(DC_FIELD(MotionState, lookConstraint, call.ram, r[17].uw[0]));
            if (call.callGuest(8, 0x149910, 0x148f74)) // LookAt
                return;
        }
    L148f74:
        r[2].ud[0] = sx(DC_FIELD(MotionType, wgtKeys, call.ram, r[19].uw[0]));
        goto L148f98;
    L148f80:
        r[4] = r[20];
        r[5] = r[19];
        r[6] = r[16];
        r[7] = r[2];
        if (call.callGuest(8, 0x148860, 0x148f98)) // MotionProc2
            return;
    L148f98:
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x148f80))
                return;
            goto L148f80;
        }
        r[2].ud[0] = sx(DC_FIELD(MotionState, motion, call.ram, r[17].uw[0]));
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
        f[1] = word(call, r[2].uw[0] + 0x8);
        f[0] = DC_FIELD(MotionState, time, call.ram, r[17].uw[0]);
        f[12] = bozo::fadd(call.ctx, f[0], f[1]);
        DC_FIELD(MotionState, time, call.ram, r[17].uw[0]) = f[12];
        if (call.callGuest(8, 0x111140, 0x148fc4)) // fptoui
            return;
    L148fc4:
        r[3].ud[0] = sx(DC_FIELD(MotionState, motion, call.ram, r[17].uw[0]));
        r[3].ud[0] = sx(r[3].uw[0] << 4);
        r[4].ud[0] = sx(r[3].uw[0] + r[18].uw[0]);
        r[5].ud[0] = sx(word(call, r[4].uw[0] + 0x4));
        r[3].ud[0] = r[2].ud[0] < r[5].ud[0] ? 1 : 0;
        if (r[3].ud[0] == 0)
        {
            f[0] = word(call, r[4].uw[0]);
            f[1] = bozo::ps2f::fromInt(f[0]);
            f[0] = r[5].uw[0];
            f[0] = bozo::ps2f::fromInt(f[0]);
            f[1] = bozo::fsub(call.ctx, f[0], f[1]);
            f[0] = DC_FIELD(MotionState, time, call.ram, r[17].uw[0]);
            f[0] = bozo::fsub(call.ctx, f[0], f[1]);
            DC_FIELD(MotionState, time, call.ram, r[17].uw[0]) = f[0];
            r[3].ud[0] = sx(DC_FIELD(MotionState, motion, call.ram, r[17].uw[0]));
            r[3].ud[0] = sx(r[3].uw[0] << 4);
            r[3].ud[0] = sx(r[18].uw[0] + r[3].uw[0]);
            r[3].ud[0] = sx(word(call, r[3].uw[0]));
            DC_FIELD(MotionState, key, call.ram, r[17].uw[0]) = r[3].uw[0];
            r[3].ud[0] = sx(DC_FIELD(MotionState, key, call.ram, r[17].uw[0]));
            r[3].ud[0] = sx(r[3].uw[0] + 0x1);
            DC_FIELD(MotionState, nextKey, call.ram, r[17].uw[0]) = r[3].uw[0];
            r[3].ud[0] = sx(DC_FIELD(MotionState, key, call.ram, r[17].uw[0]));
            if (sd(r[3].ud[0]) >= 0)
            {
                f[0] = r[3].uw[0];
                f[1] = bozo::ps2f::fromInt(f[0]);
            }
            else
            {
                r[4].ud[0] = sx(r[3].uw[0] >> 1);
                r[3].ud[0] = r[3].ud[0] & 0x1;
                r[4].ud[0] = r[4].ud[0] | r[3].ud[0];
                f[0] = r[4].uw[0];
                f[1] = bozo::ps2f::fromInt(f[0]);
                f[1] = bozo::fadd(call.ctx, f[1], f[1]);
            }
            f[0] = DC_FIELD(MotionState, time, call.ram, r[17].uw[0]);
            f[0] = bozo::fsub(call.ctx, f[0], f[1]);
            DC_FIELD(MotionState, blend, call.ram, r[17].uw[0]) = f[0];
        }
    L14906c:
        goto out;
    out:
        call.close(0x60, saves);
    }
    DC_RESUMES(0x148d00, 0x148d70, 0x148e1c, 0x148e08, 0x148e50, 0x148e6c, 0x148e8c, 0x148e78, 0x148eb0, 0x148f28,
               0x148f14, 0x148f58, 0x148f74, 0x148f98, 0x148f80, 0x148fc4);

    // NextMotionTime_GET_EX(MOTION_INFO *, MOTION_STATE *): it calls fptosi.
    DC_ROUTINE(0x1496c0, "NextMotionTime_GET_EX__FP11MOTION_INFOP12MOTION_STATE", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x14974c: goto L14974c;
        default: break;
        }
        call.open(0x30, saves);
        r[2].ud[0] = sx(DC_FIELD(MotionState, motionPlaying, call.ram, r[5].uw[0]));
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
        r[3].ud[0] = sx(word(call, r[2].uw[0]));
        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x4));
        r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
        f[0] = r[2].uw[0];
        f[2] = bozo::ps2f::fromInt(f[0]);
        f[1] = DC_FIELD(MotionState, time, call.ram, r[5].uw[0]);
        f[0] = r[3].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
        f[1] = bozo::fdiv(call.ctx, f[0], f[2]);
        r[2].ud[0] = sx(DC_FIELD(MotionState, motion, call.ram, r[5].uw[0]));
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
        r[16].ud[0] = sx(word(call, r[2].uw[0]));
        r[17].ud[0] = sx(word(call, r[2].uw[0] + 0x4));
        r[2].ud[0] = sx(r[17].uw[0] - r[16].uw[0]);
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[1] = bozo::fmul(call.ctx, f[1], f[0]);
        f[0] = r[16].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[12] = bozo::fadd(call.ctx, f[0], f[1]);
        if (call.callGuest(8, 0x1110b0, 0x14974c)) // fptosi
            return;
    L14974c:
        r[1].ud[0] = sd(r[17].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2] = r[17];
        }
        r[1].ud[0] = sd(r[2].ud[0]) < sd(r[16].ud[0]) ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2] = r[16];
        }
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1496c0, 0x14974c);

    // SetRotationMatrixFromDir(float (*)[4], float *, float): it calls cosf, sinf, sceVu0UnitMatrix, sceVu0Normalize.
    DC_ROUTINE(0x149790, "SetRotationMatrixFromDir__FPA4_fPff", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1497c0: goto L1497c0;
        case 0x1497d0: goto L1497d0;
        case 0x1497f0: goto L1497f0;
        case 0x149800: goto L149800;
        default: break;
        }
        call.open(0x50, saves);
        word(call, call.sp() + 0x8) = f[22];
        word(call, call.sp() + 0x4) = f[21];
        word(call, call.sp()) = f[20];
        r[17] = r[4];
        r[16] = r[5];
        f[21] = f[12];
        if (call.callGuest(8, 0x11d6b0, 0x1497c0)) // cosf
            return;
    L1497c0:
        f[20] = f[0];
        f[12] = f[21];
        if (call.callGuest(8, 0x11d8a0, 0x1497d0)) // sinf
            return;
    L1497d0:
        f[21] = f[0];
        r[2].ud[0] = 0x3f800000;
        f[0] = r[2].uw[0];
        f[22] = bozo::fsub(call.ctx, f[0], f[20]);
        r[4] = r[17];
        if (call.callGuest(8, 0x1218a8, 0x1497f0)) // sceVu0UnitMatrix
            return;
    L1497f0:
        r[4].ud[0] = sx(call.sp() + 0x40);
        r[5] = r[16];
        if (call.callGuest(8, 0x121648, 0x149800)) // sceVu0Normalize
            return;
    L149800:
        f[0] = word(call, call.sp() + 0x40);
        f[0] = bozo::fmul(call.ctx, f[0], f[0]);
        f[0] = bozo::fmul(call.ctx, f[22], f[0]);
        f[0] = bozo::fadd(call.ctx, f[20], f[0]);
        word(call, r[17].uw[0]) = f[0];
        r[3].ud[0] = sx(call.sp() + 0x44);
        f[1] = word(call, call.sp() + 0x40);
        f[0] = word(call, r[3].uw[0]);
        f[0] = bozo::fmul(call.ctx, f[1], f[0]);
        call.ctx->facc = bozo::fmul(call.ctx, f[22], f[0]);
        r[4].ud[0] = sx(call.sp() + 0x48);
        f[0] = word(call, r[4].uw[0]);
        f[0] = bozo::fmsub(call.ctx, call.ctx->facc, f[0], f[21]);
        word(call, r[17].uw[0] + 0x4) = f[0];
        f[1] = word(call, call.sp() + 0x40);
        f[0] = word(call, r[4].uw[0]);
        f[0] = bozo::fmul(call.ctx, f[1], f[0]);
        call.ctx->facc = bozo::fmul(call.ctx, f[22], f[0]);
        f[0] = word(call, r[3].uw[0]);
        f[0] = bozo::fmadd(call.ctx, call.ctx->facc, f[0], f[21]);
        word(call, r[17].uw[0] + 0x8) = f[0];
        f[1] = word(call, r[3].uw[0]);
        f[0] = word(call, call.sp() + 0x40);
        f[0] = bozo::fmul(call.ctx, f[1], f[0]);
        call.ctx->facc = bozo::fmul(call.ctx, f[22], f[0]);
        f[0] = word(call, r[4].uw[0]);
        f[0] = bozo::fmadd(call.ctx, call.ctx->facc, f[0], f[21]);
        word(call, r[17].uw[0] + 0x10) = f[0];
        f[0] = word(call, r[3].uw[0]);
        f[0] = bozo::fmul(call.ctx, f[0], f[0]);
        f[0] = bozo::fmul(call.ctx, f[22], f[0]);
        f[0] = bozo::fadd(call.ctx, f[20], f[0]);
        word(call, r[17].uw[0] + 0x14) = f[0];
        f[1] = word(call, r[3].uw[0]);
        f[0] = word(call, r[4].uw[0]);
        f[0] = bozo::fmul(call.ctx, f[1], f[0]);
        call.ctx->facc = bozo::fmul(call.ctx, f[22], f[0]);
        f[0] = word(call, call.sp() + 0x40);
        f[0] = bozo::fmsub(call.ctx, call.ctx->facc, f[0], f[21]);
        word(call, r[17].uw[0] + 0x18) = f[0];
        f[1] = word(call, r[4].uw[0]);
        f[0] = word(call, call.sp() + 0x40);
        f[0] = bozo::fmul(call.ctx, f[1], f[0]);
        call.ctx->facc = bozo::fmul(call.ctx, f[22], f[0]);
        f[0] = word(call, r[3].uw[0]);
        f[0] = bozo::fmsub(call.ctx, call.ctx->facc, f[0], f[21]);
        word(call, r[17].uw[0] + 0x20) = f[0];
        f[1] = word(call, r[4].uw[0]);
        f[0] = word(call, r[3].uw[0]);
        f[0] = bozo::fmul(call.ctx, f[1], f[0]);
        call.ctx->facc = bozo::fmul(call.ctx, f[22], f[0]);
        f[0] = word(call, call.sp() + 0x40);
        f[0] = bozo::fmadd(call.ctx, call.ctx->facc, f[0], f[21]);
        word(call, r[17].uw[0] + 0x24) = f[0];
        f[0] = word(call, r[4].uw[0]);
        f[0] = bozo::fmul(call.ctx, f[0], f[0]);
        f[0] = bozo::fmul(call.ctx, f[22], f[0]);
        f[0] = bozo::fadd(call.ctx, f[20], f[0]);
        word(call, r[17].uw[0] + 0x28) = f[0];
        f[22] = word(call, call.sp() + 0x8);
        f[21] = word(call, call.sp() + 0x4);
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x149790, 0x1497c0, 0x1497d0, 0x1497f0, 0x149800);

    // LookAt(CFrameVu1 *, float *, _FRAMECONSTRAINT): it calls sceVu0UnitMatrix, CFrame::GetLWMatrix, sceVu0CopyMatrix,
    // sceVu0Normalize, sceVu0SubVector, sceVu0InnerProduct, DistVector, sceVu0OuterProduct and others.
    DC_ROUTINE(0x149910, "LookAt__FP9CFrameVu1Pf16_FRAMECONSTRAINT", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {18, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x149940: goto L149940;
        case 0x149950: goto L149950;
        case 0x14995c: goto L14995c;
        case 0x14996c: goto L14996c;
        case 0x149988: goto L149988;
        case 0x1499a4: goto L1499a4;
        case 0x1499bc: goto L1499bc;
        case 0x1499dc: goto L1499dc;
        case 0x1499ec: goto L1499ec;
        case 0x149a00: goto L149a00;
        case 0x149a14: goto L149a14;
        case 0x149a2c: goto L149a2c;
        case 0x149a50: goto L149a50;
        case 0x149a68: goto L149a68;
        case 0x149a84: goto L149a84;
        case 0x149a94: goto L149a94;
        case 0x149ab0: goto L149ab0;
        case 0x149ac0: goto L149ac0;
        case 0x149ad8: goto L149ad8;
        case 0x149afc: goto L149afc;
        case 0x149b08: goto L149b08;
        case 0x149b34: goto L149b34;
        case 0x149b40: goto L149b40;
        case 0x149b68: goto L149b68;
        case 0x149b84: goto L149b84;
        case 0x149b98: goto L149b98;
        case 0x149ba8: goto L149ba8;
        default: break;
        }
        call.open(0x190, saves);
        word(call, call.sp()) = f[20];
        r[16] = r[4];
        r[18] = r[5];
        r[17] = r[6];
        r[4].ud[0] = sx(call.sp() + 0xd0);
        if (call.callGuest(8, 0x1218a8, 0x149940)) // sceVu0UnitMatrix
            return;
    L149940:
        r[4].ud[0] = sx(word(call, r[16].uw[0] + 0x110));
        r[5].ud[0] = sx(call.sp() + 0xd0);
        if (call.callGuest(8, 0x1281b0, 0x149950)) // C::GetLWMatrix
            return;
    L149950:
        r[4].ud[0] = sx(call.sp() + 0x110);
        if (call.callGuest(8, 0x1218a8, 0x14995c)) // sceVu0UnitMatrix
            return;
    L14995c:
        r[4].ud[0] = sx(call.sp() + 0x110);
        r[5].ud[0] = sx(r[16].uw[0] + 0x1d0);
        if (call.callGuest(8, 0x121840, 0x14996c)) // sceVu0CopyMatrix
            return;
    L14996c:
        r[2].ud[0] = 2;
        if (r[17].ud[0] == r[2].ud[0])
        {
            r[4].ud[0] = sx(call.sp() + 0x50);
            r[5].ud[0] = sx(call.sp() + 0x110);
            if (call.callGuest(8, 0x121648, 0x149988)) // sceVu0Normalize
                return;
        }
    L149988:
        r[2].ud[0] = 1;
        if (r[17].ud[0] == r[2].ud[0])
        {
            r[4].ud[0] = sx(call.sp() + 0x50);
            r[5].ud[0] = sx(call.sp() + 0x120);
            if (call.callGuest(8, 0x121648, 0x1499a4)) // sceVu0Normalize
                return;
        }
    L1499a4:
        if (r[17].ud[0] == 0)
        {
            r[4].ud[0] = sx(call.sp() + 0x50);
            r[5].ud[0] = sx(call.sp() + 0x130);
            if (call.callGuest(8, 0x121648, 0x1499bc)) // sceVu0Normalize
                return;
        }
    L1499bc:
        r[2].ud[0] = 0x3f800000;
        word(call, call.sp() + 0x5c) = r[2].uw[0];
        word(call, call.sp() + 0xcc) = r[2].uw[0];
        r[4].ud[0] = sx(call.sp() + 0xc0);
        r[5] = r[18];
        r[6].ud[0] = sx(call.sp() + 0x100);
        if (call.callGuest(8, 0x1217b8, 0x1499dc)) // sceVu0SubVector
            return;
    L1499dc:
        r[4].ud[0] = sx(call.sp() + 0xc0);
        r[5].ud[0] = sx(call.sp() + 0xd0);
        if (call.callGuest(8, 0x121620, 0x1499ec)) // sceVu0InnerProduct
            return;
    L1499ec:
        word(call, call.sp() + 0x60) = f[0];
        r[4].ud[0] = sx(call.sp() + 0xc0);
        r[5].ud[0] = sx(call.sp() + 0xe0);
        if (call.callGuest(8, 0x121620, 0x149a00)) // sceVu0InnerProduct
            return;
    L149a00:
        word(call, call.sp() + 0x64) = f[0];
        r[4].ud[0] = sx(call.sp() + 0xc0);
        r[5].ud[0] = sx(call.sp() + 0xf0);
        if (call.callGuest(8, 0x121620, 0x149a14)) // sceVu0InnerProduct
            return;
    L149a14:
        word(call, call.sp() + 0x68) = f[0];
        r[2].ud[0] = 0x3f800000;
        word(call, call.sp() + 0x6c) = r[2].uw[0];
        r[4].ud[0] = sx(call.sp() + 0x60);
        if (call.callGuest(8, 0x123560, 0x149a2c)) // DistVector
            return;
    L149a2c:
        f[1] = gpWord(call, -0x7f44);
        {
            const bool c = bozo::ps2f::le(f[0], f[1]);
            call.leaveCondition(c);
            if (c)
                goto L149ba8;
        }
        r[4].ud[0] = sx(call.sp() + 0x80);
        r[5].ud[0] = sx(call.sp() + 0x60);
        if (call.callGuest(8, 0x121648, 0x149a50)) // sceVu0Normalize
            return;
    L149a50:
        r[2].ud[0] = 0x3f800000;
        word(call, call.sp() + 0x8c) = r[2].uw[0];
        r[4].ud[0] = sx(call.sp() + 0x70);
        r[5].ud[0] = sx(call.sp() + 0x50);
        if (call.callGuest(8, 0x121648, 0x149a68)) // sceVu0Normalize
            return;
    L149a68:
        r[2].ud[0] = 0x3f800000;
        word(call, call.sp() + 0x7c) = r[2].uw[0];
        r[4].ud[0] = sx(call.sp() + 0x90);
        r[5].ud[0] = sx(call.sp() + 0x70);
        r[6].ud[0] = sx(call.sp() + 0x80);
        if (call.callGuest(8, 0x121600, 0x149a84)) // sceVu0OuterProduct
            return;
    L149a84:
        r[4].ud[0] = sx(call.sp() + 0xa0);
        r[5].ud[0] = sx(call.sp() + 0x90);
        if (call.callGuest(8, 0x121648, 0x149a94)) // sceVu0Normalize
            return;
    L149a94:
        r[2].ud[0] = 0x3f800000;
        word(call, call.sp() + 0xac) = r[2].uw[0];
        r[4].ud[0] = sx(call.sp() + 0x90);
        r[5].ud[0] = sx(call.sp() + 0xa0);
        r[6].ud[0] = sx(call.sp() + 0x70);
        if (call.callGuest(8, 0x121600, 0x149ab0)) // sceVu0OuterProduct
            return;
    L149ab0:
        r[4].ud[0] = sx(call.sp() + 0xb0);
        r[5].ud[0] = sx(call.sp() + 0x90);
        if (call.callGuest(8, 0x121648, 0x149ac0)) // sceVu0Normalize
            return;
    L149ac0:
        r[2].ud[0] = 0x3f800000;
        word(call, call.sp() + 0xbc) = r[2].uw[0];
        r[4].ud[0] = sx(call.sp() + 0x80);
        r[5].ud[0] = sx(call.sp() + 0xb0);
        if (call.callGuest(8, 0x121620, 0x149ad8)) // sceVu0InnerProduct
            return;
    L149ad8:
        f[20] = f[0];
        f[0] = gpWord(call, -0x7f40);
        {
            const bool c = bozo::ps2f::lt(f[20], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L149ba8;
        }
        r[4].ud[0] = sx(call.sp() + 0x150);
        if (call.callGuest(8, 0x1218a8, 0x149afc)) // sceVu0UnitMatrix
            return;
    L149afc:
        f[12] = f[20];
        if (call.callGuest(8, 0x11dc40, 0x149b08)) // acosf
            return;
    L149b08:
        f[20] = f[0];
        f[0] = gpWord(call, -0x7f3c);
        {
            const bool c = bozo::ps2f::le(f[20], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L149b24;
        }
        f[20] = f[0];
    L149b24:
        r[4].ud[0] = sx(call.sp() + 0x70);
        r[5].ud[0] = sx(call.sp() + 0x80);
        if (call.callGuest(8, 0x121620, 0x149b34)) // sceVu0InnerProduct
            return;
    L149b34:
        f[12] = f[0];
        if (call.callGuest(8, 0x11dc40, 0x149b40)) // acosf
            return;
    L149b40:
        f[1] = gpWord(call, -0x7f38);
        {
            const bool c = bozo::ps2f::le(f[0], f[1]);
            call.leaveCondition(c);
            if (c)
                goto L149b70;
        }
        f[12] = f[20] ^ 0x80000000;
        r[4].ud[0] = sx(call.sp() + 0x150);
        r[5].ud[0] = sx(call.sp() + 0xa0);
        if (call.callGuest(8, 0x149790, 0x149b68)) // SetRotationMatrixFromDir
            return;
    L149b68:
        goto L149b84;
    L149b70:
        r[4].ud[0] = sx(call.sp() + 0x150);
        r[5].ud[0] = sx(call.sp() + 0xa0);
        f[12] = f[20];
        if (call.callGuest(8, 0x149790, 0x149b84)) // SetRotationMatrixFromDir
            return;
    L149b84:
        r[4].ud[0] = sx(call.sp() + 0x110);
        r[5].ud[0] = sx(call.sp() + 0x150);
        r[6] = r[4];
        if (call.callGuest(8, 0x1235d0, 0x149b98)) // MulMatrix
            return;
    L149b98:
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x110);
        if (call.callGuest(8, 0x128560, 0x149ba8)) // C::SetTransMatrix
            return;
    L149ba8:
        r[2] = {};
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0x190, saves);
    }
    DC_RESUMES(0x149910, 0x149940, 0x149950, 0x14995c, 0x14996c, 0x149988, 0x1499a4, 0x1499bc, 0x1499dc, 0x1499ec,
               0x149a00, 0x149a14, 0x149a2c, 0x149a50, 0x149a68, 0x149a84, 0x149a94, 0x149ab0, 0x149ac0, 0x149ad8,
               0x149afc, 0x149b08, 0x149b34, 0x149b40, 0x149b68, 0x149b84, 0x149b98, 0x149ba8);

    // LookAt(CFrameVu1 *, CFrameVu1 *, _FRAMECONSTRAINT): it calls CFrame::GetLWMatrix, LookAt.
    DC_ROUTINE(0x149bd0, "LookAt__FP9CFrameVu1P9CFrameVu116_FRAMECONSTRAINT", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x149bf8: goto L149bf8;
        case 0x149c0c: goto L149c0c;
        default: break;
        }
        call.open(0x70, saves);
        r[17] = r[4];
        r[16] = r[6];
        r[4] = r[5];
        r[5].ud[0] = sx(call.sp() + 0x30);
        if (call.callGuest(8, 0x1281b0, 0x149bf8)) // C::GetLWMatrix
            return;
    L149bf8:
        r[4] = r[17];
        r[5].ud[0] = sx(call.sp() + 0x60);
        r[6] = r[16];
        if (call.callGuest(8, 0x149910, 0x149c0c)) // LookAt
            return;
    L149c0c:
        goto out;
    out:
        call.close(0x70, saves);
    }
    DC_RESUMES(0x149bd0, 0x149bf8, 0x149c0c);

    // PickUpNearPoly(CCPoly *, CBoxVu0, CCPoly *, int): it calls VectorMaxMin, memcpy.
    DC_ROUTINE(0x149c30, "PickUpNearPoly__FP6CCPoly7CBoxVu0P6CCPolyi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x149ca4: goto L149ca4;
        case 0x149d04: goto L149d04;
        case 0x149c88: goto L149c88;
        default: break;
        }
        call.open(0xa0, saves);
        r[16] = r[7];
        r[7].ud[0] = sx(call.sp() + 0x60);
        lq(call.ram, r[5].uw[0], &r[3]);
        lq(call.ram, (r[5].uw[0] + 0x10), &r[2]);
        sq(call.ram, r[7].uw[0], &r[3]);
        sq(call.ram, (r[7].uw[0] + 0x10), &r[2]);
        r[17] = {};
        r[2].ud[0] = sx(call.sp() + 0x70);
        lq(call.ram, r[7].uw[0], &call.ctx->vu0_vf[10]);
        lq(call.ram, r[2].uw[0], &call.ctx->vu0_vf[11]);
        r[19] = r[6];
        r[20] = r[4];
        r[18] = {};
        goto L149d14;
    L149c88:
        r[4].ud[0] = sx(call.sp() + 0x80);
        r[5].ud[0] = sx(call.sp() + 0x90);
        r[6] = r[19];
        r[7].ud[0] = sx(r[19].uw[0] + 0x10);
        r[8].ud[0] = sx(r[19].uw[0] + 0x20);
        if (call.callGuest(8, 0x123090, 0x149ca4)) // VectorMaxMin
            return;
    L149ca4:
        r[3].ud[0] = sx(call.sp() + 0x80);
        r[2].ud[0] = sx(call.sp() + 0x90);
        lq(call.ram, r[3].uw[0], &call.ctx->vu0_vf[12]);
        lq(call.ram, r[2].uw[0], &call.ctx->vu0_vf[13]);
        /* vnop */
        /* vnop */
        /* vnop */
        bozo::vu0::writeControl(call.ctx, call.rt, 16, 0);
        bozo::vu0::sub(call.ctx, call.ctx->vu0_vf[25], call.ctx->vu0_vf[10], call.ctx->vu0_vf[13], 14);
        bozo::vu0::sub(call.ctx, call.ctx->vu0_vf[25], call.ctx->vu0_vf[12], call.ctx->vu0_vf[11], 14);
        /* vnop */
        /* vnop */
        /* vnop */
        /* vnop */
        /* vnop */
        r[2].ud[0] = sx(bozo::vu0::readControl(call.ctx, call.rt, 16));
        r[2].ud[0] = r[2].ud[0] & 0xc0;
        if (r[2].ud[0] == 0)
        {
            r[4] = r[20];
            r[5] = r[19];
            r[6].ud[0] = 0x50;
            if (call.callGuest(8, 0x1033b0, 0x149d04)) // memcpy
                return;
        L149d04:
            r[20].ud[0] = sx(r[20].uw[0] + 0x50);
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        }
        r[18].ud[0] = sx(r[18].uw[0] + 0x1);
        r[19].ud[0] = sx(r[19].uw[0] + 0x50);
    L149d14:
        r[2].ud[0] = sd(r[18].ud[0]) < sd(r[16].ud[0]) ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x149c88))
                return;
            goto L149c88;
        }
        r[2] = r[17];
        goto out;
    out:
        call.close(0xa0, saves);
    }
    DC_RESUMES(0x149c30, 0x149ca4, 0x149d04, 0x149c88);
}
