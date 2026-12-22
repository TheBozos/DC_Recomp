// A model's motion, applied to its frames: MotionProc2 makes the motion's bone matrices (0x1CECF00, one per bone)
// for the frames of a Mot_List entry, against the bind pose kept in 0x1CF8A80 (the parent's world matrix, its
// inverse, the model's own) and the motion's base address. That base left guest RAM for the native world (world.h:
// motionBase); this routine is its only reader and writer.
#include "dc/decomp/ps2float.h"
#include "dc/decomp/functions.h"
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
        r[3].ud[0] = sx(DC_FIELD(MotionKeyList, kind, call.ram, r[7].uw[0]));
        r[2].ud[0] = 0xc8;
        if (r[3].ud[0] == r[2].ud[0])
        {
            r[2].ud[0] = sx(DC_FIELD(MotionKeyList, next, call.ram, s1()));
            goto done;
        }
        r[5].ud[0] = sx(DC_FIELD(MotionKeyList, parentFrame, call.ram, s1()));
        r[6].ud[0] = sx(r[4].uw[0] + r[5].uw[0] * kFrameBytes);
        r[3].ud[0] = sx(DC_FIELD(MotionKeyList, frame, call.ram, s1()));
        r[2].ud[0] = sx(DC_FIELD(FrameInf, parent, call.ram, inf(call, r[3].uw[0])));
        if (r[5].ud[0] == r[2].ud[0])
        {
            r[2].ud[0] = sx(r[3].uw[0] * kFrameBytes);
            r[16].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
            r[4] = r[16];
            if (call.callGuest(8, 0x12a220, 0x148904))
                return;
        data:
            r[4] = r[2];
            r[25].ud[0] = sx(DC_MEMBER(CVisualVu1Vtbl, getMDTDataAddress, call.ram, DC_FIELD(CVisualVu1, vtable, call.ram, r[2].uw[0]) + 0x10));
            if (call.callGuest(8, r[25].uw[0], 0x148918)) // the motion data's virtual +0x10
                return;
        based:
            w.motionBase = static_cast<int32_t>(r[2].uw[0] + word(call, r[2].uw[0] + 0x10));
            r[3].ud[0] = sx(DC_FIELD(MotionKeyList, frame, call.ram, s1()));
            r[2].ud[0] = sx(inf(call, r[3].uw[0]));
            r[5].ud[0] = sx(DC_FIELD(FrameInf, boneQuads, call.ram, r[2].uw[0]));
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
            r[3].ud[0] = sx(inf(call, DC_FIELD(MotionKeyList, frame, call.ram, s1())));
            r[6].ud[0] = sx(DC_FIELD(FrameInf, boneQuads, call.ram, r[3].uw[0]) << 4);
            r[2].ud[0] = 0x1cf0000;
            r[4].ud[0] = sx(kBones);
            r[5].ud[0] = sx(DC_FIELD(FrameInf, bones, call.ram, r[3].uw[0]));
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
            r[3].ud[0] = sx(inf(call, DC_FIELD(MotionKeyList, frame, call.ram, s1())));
            r[2].ud[0] = 0x1d00000;
            r[4].ud[0] = sx(kParentInverse);
            r[5].ud[0] = sx(r[3].uw[0] + 0x10);
            if (call.callGuest(8, kInversMatrix, 0x1489ec))
                return;
        inverse:
            r[2].ud[0] = 1;
            DC_FIELD(CFrameVu1, frame.attr.visualDirty, call.ram, r[16].uw[0]) = 1;
            r[3].ud[0] = sx(DC_FIELD(MotionKeyList, parentFrame, call.ram, s1()));
            r[2].ud[0] = sx(inf(call, r[3].uw[0]));
            r[4].ud[0] = sx(r[2].uw[0] + 0x50);
            if (call.callGuest(8, kUnitMatrix, 0x148a1c))
                return;
        localUnit:
            r[3].ud[0] = sx(DC_FIELD(MotionKeyList, parentFrame, call.ram, s1()));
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
        r[2].ud[0] = sx(inf(call, DC_FIELD(MotionKeyList, parentFrame, call.ram, s1())));
        r[2].ud[0] = sx(DC_FIELD(FrameInf, parent, call.ram, r[2].uw[0]) * kInfBytes);
        r[3].ud[0] = sx(r[18].uw[0] + r[2].uw[0]);
        r[2].ud[0] = 0x1d00000;
        r[4].ud[0] = sx(kParent);
        r[5].ud[0] = sx(r[3].uw[0] + 0x90);
        r[6].ud[0] = sx(call.sp() + 0x40);
        if (call.callGuest(8, kMulMatrix, 0x148aac))
            return;
    parentMul:
    {
        r[4].ud[0] = sx(DC_FIELD(MotionKeyList, parentFrame, call.ram, s1()));
        r[2].ud[0] = sx(inf(call, r[4].uw[0]));
        r[2].ud[0] = sx(DC_FIELD(FrameInf, parent, call.ram, r[2].uw[0]) * kInfBytes);
        const uint32_t parent = r[18].uw[0] + r[2].uw[0];
        r[3].ud[0] = sx(r[4].uw[0] << 6);
        r[6].ud[0] = sx(word(call, r[16].uw[0]) + r[3].uw[0]);
        r[2].ud[0] = 0x1d00000;
        r[4].ud[0] = sx(kModel);
        r[5].ud[0] = sx(parent + 0x50);
        if (call.callGuest(8, kMulMatrix, 0x148b04))
            return;
    }
    modelMul:
        r[3].ud[0] = sx(DC_FIELD(MotionKeyList, parentFrame, call.ram, s1()));
        r[2].ud[0] = sx(inf(call, r[3].uw[0]));
        r[4].ud[0] = sx(r[2].uw[0] + 0x50);
        r[2].ud[0] = 0x1d00000;
        r[5].ud[0] = sx(kModel);
        if (call.callGuest(8, kCopyMatrix, 0x148b34))
            return;
    localSet:
        r[3].ud[0] = sx(DC_FIELD(MotionKeyList, parentFrame, call.ram, s1()));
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
            r[3].ud[0] = r[2].ud[0] < sx(DC_FIELD(MotionKeyList, keyCount, call.ram, s1())) ? 1 : 0;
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
            r[3].ud[0] = sx(keyAt + DC_FIELD(MotionKeyList, keys, call.ram, s1()));
            fu[1] = word(call, call.gpRelative(-0x7f34));
            fu[0] = DC_FIELD(MotionKey, value[0], call.ram, r[3].uw[0]);
            fu[0] = bozo::fmul(call.ctx, fu[1], fu[0]);
            *Ptr<uint32_t>{call.ram, call.sp() + 0x90} = fu[0];
            r[5].ud[0] = sx(DC_MEMBER(MotionKey, frame, call.ram, DC_FIELD(MotionKeyList, keys, call.ram, s1()) + keyAt) << 4);
            r[9].ud[0] = sx(static_cast<uint32_t>(w.motionBase) + r[5].uw[0]);
            r[8].ud[0] = sx(DC_FIELD(FrameInf, bones, call.ram, inf(call, DC_FIELD(MotionKeyList, frame, call.ram, s1()))) + r[5].uw[0]);
            r[7].ud[0] = sx(kModel);
            r[6].ud[0] = sx(kParent);
            r[5].ud[0] = sx(kBones + r[5].uw[0]);
            r[4].ud[0] = sx(call.sp() + 0x90);
            r[3].ud[0] = sx(kParentInverse);
            vu0Key(call);
            r[2].ud[0] = sx(r[2].uw[0] + 1);
        }
        }
        r[2].ud[0] = sx(DC_FIELD(MotionKeyList, next, call.ram, s1()));
    done:
        call.close(0xa0, saves);
    }
    DC_RESUMES(0x148860, 0x148904, 0x148918, 0x148964, 0x14899c, 0x1489ac, 0x1489bc, 0x1489ec, 0x148a1c, 0x148a44,
               0x148a5c, 0x148aac, 0x148b04, 0x148b34, 0x148b64, 0x148b78, 0x148b90, 0x148ba4, 0x148bb0);

    // int CreateAnimeDataEX(tagMOTION_TYPE *, CDataAlloc2<1> *, MOTION_FILE_INFO *): a motion's animation data built
    // from its file.
    DC_FUNCTION(0x149090, "CreateAnimeDataEX__FP14tagMOTION_TYPEP14CDataAlloc2<1>P16MOTION_FILE_INFO", int, CreateAnimeDataEX, (Pointer<MotionType> a0, int a1, Pointer<MotionFileInfo> a2))
    {
        if (a2->bbpName)
        {
            a0->bbpData = CDataAlloc2_1_Alloc(a1, (int(a2->bbpSize) >> 4) + 1);
            at_1033b0(a0->bbpData, a2->bbpData, a2->bbpSize);
        }
        if (a2->motName)
        {
            Pointer<MotFileList> motData(a2->motData);
            a0->motKeys = 0;
            Pointer<MotFileList> motFileList;
            do
            {
                motFileList = motData;
                Pointer<MotionKeyList> n1_Alloc(CDataAlloc2_1_Alloc(a1, 3));
                n1_Alloc->frame = motData->frame;
                n1_Alloc->parentFrame = motData->parentFrame;
                n1_Alloc->keyCount = motData->keyCount;
                n1_Alloc->kind = motData->kind;
                n1_Alloc->keys = CDataAlloc2_1_Alloc(a1, (n1_Alloc->keyCount << 5 >> 4) + 1);
                int n = motData.address + 32;
                int n2 = n1_Alloc->keyCount << 5;
                motData = Pointer<MotFileList>(n + n2);
                at_1033b0(n1_Alloc->keys, n, n2);
                int motKeys = a0->motKeys;
                if (!motKeys)
                    n1_Alloc->next = 0;
                else
                    n1_Alloc->next = motKeys;
                a0->motKeys = n1_Alloc.address;
            } while (turn(uint64_t(motFileList->more)));
            int n3 = 0;
            for (;;)
            {
                Pointer<MotionKeyList> motKeys2(a0->motKeys);
                if (!motKeys2)
                    break;
                loopTurned();
                int n4 = n3;
                n3 = motKeys2.address;
                a0->motKeys = motKeys2->next;
                motKeys2->next = n4;
            }
            a0->motKeys = n3;
        }
        if (!a2->wgtName)
            return 1;
        Pointer<MotFileList> wgtData(a2->wgtData);
        a0->wgtKeys = 0;
        Pointer<MotFileList> motFileList2;
        do
        {
            motFileList2 = wgtData;
            Pointer<MotionKeyList> n1_Alloc2(CDataAlloc2_1_Alloc(a1, 3));
            n1_Alloc2->frame = wgtData->frame;
            n1_Alloc2->parentFrame = wgtData->parentFrame;
            n1_Alloc2->keyCount = wgtData->keyCount;
            n1_Alloc2->kind = wgtData->kind;
            n1_Alloc2->keys = CDataAlloc2_1_Alloc(a1, (n1_Alloc2->keyCount << 5 >> 4) + 1);
            int n5 = wgtData.address + 32;
            int n6 = n1_Alloc2->keyCount << 5;
            wgtData = Pointer<MotFileList>(n5 + n6);
            at_1033b0(n1_Alloc2->keys, n5, n6);
            int wgtKeys = a0->wgtKeys;
            if (!wgtKeys)
                n1_Alloc2->next = 0;
            else
                n1_Alloc2->next = wgtKeys;
            a0->wgtKeys = n1_Alloc2.address;
        } while (turn(uint64_t(motFileList2->more)));
        int n7 = 0;
        for (;;)
        {
            Pointer<MotionKeyList> wgtKeys2(a0->wgtKeys);
            if (!wgtKeys2)
            {
                a0->wgtKeys = n7;
                return 1;
            }
            loopTurned();
            int n8 = n7;
            n7 = wgtKeys2.address;
            a0->wgtKeys = wgtKeys2->next;
            wgtKeys2->next = n8;
        }
    }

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
        for (;;)
        {
        L1493f8:
            r[16].ud[0] = sx(r[22].uw[0] + (((((r[19].uw[0] << 2) + r[19].uw[0]) << 3) - r[19].uw[0]) << 4));
            r[2].ud[0] = sx(((((r[19].uw[0] << 1) + r[19].uw[0]) << 2) + r[19].uw[0]) << 4);
            r[20].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
            r[4].ud[0] = sx(r[20].uw[0] + 0x10);
            r[5].ud[0] = sx(r[16].uw[0] + 0x1d0);
            if (call.callGuest(8, 0x121840, 0x149438)) // sceVu0CopyMatrix
                return;
        L149438:
            r[3].ud[0] = sx(word(call, r[16].uw[0] + 0x110) - r[22].uw[0]);
            r[2].ud[0] = 0x270;
            bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
            if (r[2].ud[0] == 0)
            {
                call.ctx->pc = 0x149450; bozo_break(call.ram, call.ctx, call.rt, 0x7);
            }
            r[2].ud[0] = call.ctx->lo;
            DC_FIELD(FrameInf, parent, call.ram, r[20].uw[0]) = r[2].uw[0];
            r[19].ud[0] = sx(r[19].uw[0] + 0x1);
        L149460:
            r[2].ud[0] = sd(r[19].ud[0]) < sd(r[30].ud[0]) ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1493f8))
                return;
        }
        goto L149678;
        for (;;)
        {
        L149474:
            r[3].ud[0] = sx(DC_FIELD(MotionKeyList, kind, call.ram, r[17].uw[0]));
            r[2].ud[0] = 0xc8;
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[4].ud[0] = sx(DC_FIELD(MotionKeyList, parentFrame, call.ram, r[17].uw[0]));
                r[2].ud[0] = sx(word(call, (r[22].uw[0] + (((((r[4].uw[0] << 2) + r[4].uw[0]) << 3) - r[4].uw[0]) << 4)) + 0x110));
                r[19] = {};
                goto L1494d4;
            L1494b0:
                r[3].ud[0] = sx(r[22].uw[0] + (((((r[19].uw[0] << 2) + r[19].uw[0]) << 3) - r[19].uw[0]) << 4));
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
                r[4].ud[0] = sx(DC_FIELD(MotionKeyList, frame, call.ram, r[17].uw[0]));
                if (r[18].ud[0] != r[4].ud[0])
                {
                    r[16].ud[0] = sx(r[22].uw[0] + (((((r[4].uw[0] << 2) + r[4].uw[0]) << 3) - r[4].uw[0]) << 4));
                    r[2].ud[0] = sx(word(call, r[16].uw[0] + 0x110));
                    r[19] = {};
                    goto L149538;
                L149514:
                    r[3].ud[0] = sx(r[22].uw[0] + (((((r[19].uw[0] << 2) + r[19].uw[0]) << 3) - r[19].uw[0]) << 4));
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
                        r[25].ud[0] = sx(DC_MEMBER(CVisualVu1Vtbl, getMDTDataAddress, call.ram, DC_FIELD(CVisualVu1, vtable, call.ram, r[2].uw[0]) + 0x10));
                        if (call.callGuest(8, r[25].uw[0], 0x14956c))
                            return;
                    L14956c:
                        r[18] = r[2];
                        r[3].ud[0] = sx(word(call, r[2].uw[0] + 0x10));
                        r[16].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                        r[2].ud[0] = sx((word(call, r[2].uw[0] + 0xc) << 4) >> 4);
                        r[5].ud[0] = sx(r[2].uw[0] + 0x1);
                        r[4] = r[23];
                        if (call.callGuest(8, 0x1278a0, 0x149594)) // CDataAlloc2_1_::Alloc
                            return;
                    L149594:
                        r[4].ud[0] = sx(DC_FIELD(MotionKeyList, frame, call.ram, r[17].uw[0]));
                        DC_MEMBER(FrameInf, bones, call.ram, ((((((r[4].uw[0] << 1) + r[4].uw[0]) << 2) + r[4].uw[0]) << 4) + r[21].uw[0]) + 0x8) = r[2].uw[0];
                        r[3].ud[0] = sx(DC_FIELD(MotionKeyList, frame, call.ram, r[17].uw[0]));
                        r[2].ud[0] = sx((((((r[3].uw[0] << 1) + r[3].uw[0]) << 2) + r[3].uw[0]) << 4) + r[21].uw[0]);
                        DC_FIELD(FrameInf, boneQuads, call.ram, r[2].uw[0]) = word(call, r[18].uw[0] + 0xc);
                        r[4].ud[0] = sx(call.sp() + 0xa0);
                        if (call.callGuest(8, 0x1218a8, 0x1495e4)) // sceVu0UnitMatrix
                            return;
                    L1495e4:
                        r[3].ud[0] = sx(DC_FIELD(MotionKeyList, frame, call.ram, r[17].uw[0]));
                        r[2].ud[0] = sx(r[21].uw[0] + (((((r[3].uw[0] << 1) + r[3].uw[0]) << 2) + r[3].uw[0]) << 4));
                        r[4].ud[0] = sx(call.sp() + 0xa0);
                        r[5].ud[0] = sx(r[2].uw[0] + 0x10);
                        if (call.callGuest(8, 0x121840, 0x149610)) // sceVu0CopyMatrix
                            return;
                    L149610:
                        r[19] = {};
                        goto L149658;
                        for (;;)
                        {
                        L14961c:
                            r[5].ud[0] = sx(r[19].uw[0] << 4);
                            r[3].ud[0] = sx(DC_FIELD(MotionKeyList, frame, call.ram, r[17].uw[0]));
                            r[2].ud[0] = sx(DC_MEMBER(FrameInf, bones, call.ram, ((((((r[3].uw[0] << 1) + r[3].uw[0]) << 2) + r[3].uw[0]) << 4) + r[21].uw[0]) + 0x8));
                            r[4].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
                            r[6].ud[0] = sx(r[16].uw[0] + r[5].uw[0]);
                            r[5].ud[0] = sx(call.sp() + 0xa0);
                            if (call.callGuest(8, 0x121588, 0x149654)) // sceVu0ApplyMatrix
                                return;
                        L149654:
                            r[19].ud[0] = sx(r[19].uw[0] + 0x1);
                        L149658:
                            r[2].ud[0] = r[19].ud[0] < sx(word(call, r[18].uw[0] + 0xc)) ? 1 : 0;
                            if (r[2].ud[0] == 0)
                                break;
                            if (call.checkpoint(32, 0x14961c))
                                return;
                        }
                    }
                    r[18].ud[0] = sx(DC_FIELD(MotionKeyList, frame, call.ram, r[17].uw[0]));
                }
            }
            r[17].ud[0] = sx(DC_FIELD(MotionKeyList, next, call.ram, r[17].uw[0]));
        L149678:
            if (r[17].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x149474))
                return;
        }
        r[2].ud[0] = 1;
        call.close(0xe0, saves);
    }
    DC_RESUMES(0x1493a0, 0x1493e8, 0x149438, 0x1493f8, 0x1494b0, 0x149514, 0x149550, 0x14956c, 0x149594, 0x1495e4,
               0x149610, 0x149654, 0x14961c, 0x149474);

    // int AnimeDataInit(CFrame *, tagMOTION_TYPE *, CDataAlloc2<1> *, tagFRAME_INF **): the same, for a list of frame
    // infos.
    DC_FUNCTION(0x149300, "AnimeDataInit__FP6CFrameP14tagMOTION_TYPEP14CDataAlloc2<1>PP12tagFRAME_INF", int, AnimeDataInit, (int a0, int a1, int a2, int a3))
    {
        int n = CFrame_GetFrameNum(a0) + 10;
        *Pointer<uint32_t>(a3) = CDataAlloc2_1_Alloc64(a2, (uint32_t(((((n << 1) + n) << 2) + n) << 4) >> 4) + 1);
        return AnimeDataInit2(a0, a1, a2, *Pointer<uint32_t>(a3));
    }

    // SetMotionEX(CFrame *, tagMOTION_TYPE *, MOTION_INFO *, MOTION_STATE *, tagFRAME_INF *): it calls fptoui,
    // MotionProc, LookAt, MotionProc2.
    DC_FUNCTION(0x148d00, "SetMotionEX__FP6CFrameP14tagMOTION_TYPEP11MOTION_INFOP12MOTION_STATEP12tagFRAME_INF", int, SetMotionEX, (int a0, Pointer<MotionType> a1, Pointer<MotionInfo> a2, Pointer<MotionState> a3, int a4))
    {
        int motion = a3->motion;
        if (a3->motionPlaying != motion || a3->blending)
        {
            if (!a3->blending)
                a3->blend = 0;
            a3->blending = 1;
            int fptoui2 = fptoui(asFloat(a3->time));
            a3->key = fptoui2;
            a3->blend = (asFloat(a3->blend) + asFloat(a3->blendStep)).bits;
            a3->motionPlaying = a3->motion;
            if (asFloat(a3->blend) >= 1.0f)
            {
                int nextKey = a3->nextKey;
                Float f;
                if (nextKey >= 0)
                    f = Float(nextKey);
                else
                {
                    Float f2 = Float(int((uint32_t(nextKey) >> 1) | (nextKey & 1)));
                    f = f2 + f2;
                }
                a3->time = f.bits;
                a3->key = a3->nextKey;
                a3->blend = 0;
                a3->blending = 0;
            }
            int motKeys = a1->motKeys;
            while (turn(motKeys))
            {
                fptoui2 = MotionProc(a0, a3, motKeys);
                motKeys = fptoui2;
            }
            if (a3->lookAtOn)
            {
                int lookTarget = a3->lookTarget;
                if (lookTarget)
                    fptoui2 = LookAt2(a3->lookFrame, lookTarget, a3->lookConstraint);
                else
                    fptoui2 = LookAt(a3->lookFrame, a3.address + 48, a3->lookConstraint);
            }
            int wgtKeys = a1->wgtKeys;
            for (;;)
            {
                if (!wgtKeys)
                    return fptoui2;
                loopTurned();
                fptoui2 = MotionProc2(a0, a1, a4, wgtKeys);
                wgtKeys = fptoui2;
            }
        }
        a3->motionPlaying = motion;
        a3->key = fptoui(asFloat(a3->time));
        a3->nextKey = a3->key + 1;
        int key = a3->key;
        Float f3;
        if (key >= 0)
            f3 = Float(key);
        else
        {
            Float f4 = Float(int((uint32_t(key) >> 1) | (key & 1)));
            f3 = f4 + f4;
        }
        a3->blend = (asFloat(a3->time) - f3).bits;
        int motKeys2 = a1->motKeys;
        while (turn(motKeys2))
            motKeys2 = MotionProc(a0, a3, motKeys2);
        if (a3->lookAtOn)
        {
            int lookTarget2 = a3->lookTarget;
            if (lookTarget2)
                LookAt2(a3->lookFrame, lookTarget2, a3->lookConstraint);
            else
                LookAt(a3->lookFrame, a3.address + 48, a3->lookConstraint);
        }
        int wgtKeys2 = a1->wgtKeys;
        while (turn(wgtKeys2))
            wgtKeys2 = MotionProc2(a0, a1, a4, wgtKeys2);
        Float f5 = asFloat(a3->time) + asFloat(*Pointer<uint32_t>((a3->motion << 4) + a2.address + 8));
        a3->time = f5.bits;
        int fptoui3 = fptoui(f5);
        int n = (a3->motion << 4) + a2.address;
        int n2 = *Pointer<uint32_t>(n + 4);
        if (uint32_t(fptoui3) < uint32_t(n2))
            return fptoui3;
        a3->time = (asFloat(a3->time) - (Float(n2) - Float(int(*Pointer<uint32_t>(n))))).bits;
        a3->key = a2[int(a3->motion)].startFrame;
        a3->nextKey = a3->key + 1;
        int key2 = a3->key;
        Float f6;
        if (key2 >= 0)
            f6 = Float(key2);
        else
        {
            Float f7 = Float(int((uint32_t(key2) >> 1) | (key2 & 1)));
            f6 = f7 + f7;
        }
        a3->blend = (asFloat(a3->time) - f6).bits;
        return fptoui3;
    }

    // NextMotionTime_GET_EX(MOTION_INFO *, MOTION_STATE *): it calls fptosi.
    DC_FUNCTION(0x1496c0, "NextMotionTime_GET_EX__FP11MOTION_INFOP12MOTION_STATE", int, NextMotionTime_GET_EX, (int a0, Pointer<MotionState> a1))
    {
        int n = a0 + (a1->motionPlaying << 4);
        int n2 = *Pointer<uint32_t>(n);
        int n3 = a0 + (a1->motion << 4);
        int n4 = *Pointer<uint32_t>(n3);
        int n5 = *Pointer<uint32_t>(n3 + 4);
        int fptosi2 = fptosi(Float(n4) + (asFloat(a1->time) - Float(n2)) / Float(int(*Pointer<uint32_t>(n + 4) - n2)) * Float(n5 - n4));
        if (n5 < fptosi2)
            fptosi2 = n5;
        if (fptosi2 < n4)
            return n4;
        return fptosi2;
    }

    // SetRotationMatrixFromDir(float (*)[4], float *, float): it calls cosf, sinf, sceVu0UnitMatrix, sceVu0Normalize.
    DC_FUNCTION(0x149790, "SetRotationMatrixFromDir__FPA4_fPff", int, SetRotationMatrixFromDir, (Pointer<FMatrix> a0, int a1, Float a2))
    {
        Frame<0x50> frame;
        Float cosf2 = cosf(a2);
        Float sinf2 = sinf(a2);
        Float f = 1.0f - cosf2;
        sceVu0UnitMatrix(a0.address);
        sceVu0Normalize(frame + 0x40, a1);
        Float x = asFloat(Pointer<FVector>(frame + 0x40)->x);
        a0->m00 = (cosf2 + f * (x * x)).bits;
        int n = frame + 0x44;
        int n2 = frame + 0x48;
        a0->m01 = (f * (asFloat(Pointer<FVector>(frame + 0x40)->x) * asFloat(Member(FVector, y, uint32_t(n)))) - asFloat(Member(FVector, z, uint32_t(n2))) * sinf2).bits;
        a0->m02 = (f * (asFloat(Pointer<FVector>(frame + 0x40)->x) * asFloat(Member(FVector, z, uint32_t(n2)))) + asFloat(Member(FVector, y, uint32_t(n))) * sinf2).bits;
        a0->m10 = (f * (asFloat(Member(FVector, y, uint32_t(n))) * asFloat(Pointer<FVector>(frame + 0x40)->x)) + asFloat(Member(FVector, z, uint32_t(n2))) * sinf2).bits;
        Float y = asFloat(Member(FVector, y, uint32_t(n)));
        a0->m11 = (cosf2 + f * (y * y)).bits;
        a0->m12 = (f * (asFloat(Member(FVector, y, uint32_t(n))) * asFloat(Member(FVector, z, uint32_t(n2)))) - asFloat(Pointer<FVector>(frame + 0x40)->x) * sinf2).bits;
        a0->m20 = (f * (asFloat(Member(FVector, z, uint32_t(n2))) * asFloat(Pointer<FVector>(frame + 0x40)->x)) - asFloat(Member(FVector, y, uint32_t(n))) * sinf2).bits;
        a0->m21 = (f * (asFloat(Member(FVector, z, uint32_t(n2))) * asFloat(Member(FVector, y, uint32_t(n)))) + asFloat(Pointer<FVector>(frame + 0x40)->x) * sinf2).bits;
        Float z = asFloat(Member(FVector, z, uint32_t(n2)));
        a0->m22 = (cosf2 + f * (z * z)).bits;
        return 0x3f800000;
    }

    // LookAt(CFrameVu1 *, float *, _FRAMECONSTRAINT): it calls sceVu0UnitMatrix, CFrame::GetLWMatrix, sceVu0CopyMatrix,
    // sceVu0Normalize, sceVu0SubVector, sceVu0InnerProduct, DistVector, sceVu0OuterProduct and others.
    DC_FUNCTION(0x149910, "LookAt__FP9CFrameVu1Pf16_FRAMECONSTRAINT", int, LookAt, (Pointer<CFrameVu1> a0, int a1, int a2))
    {
        Frame<0x190> frame;
        sceVu0UnitMatrix(frame + 0xd0);
        CFrame_GetLWMatrix(a0->frame.parent, frame + 0xd0);
        sceVu0UnitMatrix(frame + 0x110);
        sceVu0CopyMatrix(frame + 0x110, a0.address + 464);
        if (a2 == 2)
            sceVu0Normalize(frame + 0x50, frame + 0x110);
        if (a2 == 1)
            sceVu0Normalize(frame + 0x50, frame + 0x120);
        if (!a2)
            sceVu0Normalize(frame + 0x50, frame + 0x130);
        Member(FVector, w, frame + 0x5c) = Float(1.0f).bits;
        Member(FVector, w, frame + 0xcc) = Float(1.0f).bits;
        sceVu0SubVector(frame + 0xc0, a1, frame + 0x100);
        Pointer<FVector>(frame + 0x60)->x = sceVu0InnerProduct(frame + 0xc0, frame + 0xd0).bits;
        Member(FVector, y, frame + 0x64) = sceVu0InnerProduct(frame + 0xc0, frame + 0xe0).bits;
        Member(FVector, z, frame + 0x68) = sceVu0InnerProduct(frame + 0xc0, frame + 0xf0).bits;
        Member(FVector, w, frame + 0x6c) = Float(1.0f).bits;
        Float distVector = DistVector(frame + 0x60);
        if (distVector <= asFloat(*Pointer<uint32_t>(0x2a18ac)))
            return 0;
        sceVu0Normalize(frame + 0x80, frame + 0x60);
        Member(FVector, w, frame + 0x8c) = Float(1.0f).bits;
        sceVu0Normalize(frame + 0x70, frame + 0x50);
        Member(FVector, w, frame + 0x7c) = Float(1.0f).bits;
        sceVu0OuterProduct(frame + 0x90, frame + 0x70, frame + 0x80);
        sceVu0Normalize(frame + 0xa0, frame + 0x90);
        Member(FVector, w, frame + 0xac) = Float(1.0f).bits;
        sceVu0OuterProduct(frame + 0x90, frame + 0xa0, frame + 0x70);
        sceVu0Normalize(frame + 0xb0, frame + 0x90);
        Member(FVector, w, frame + 0xbc) = Float(1.0f).bits;
        int n = frame + 0xb0;
        Float sceVu0InnerProduct2 = sceVu0InnerProduct(frame + 0x80, n);
        if (sceVu0InnerProduct2 >= asFloat(*Pointer<uint32_t>(0x2a18b0)))
            return 0;
        int n2 = frame + 0x150;
        sceVu0UnitMatrix(n2);
        Float acosf2 = acosf(n2, n, sceVu0InnerProduct2);
        Float f = asFloat(*Pointer<uint32_t>(0x2a18b4));
        if (acosf2 > f)
            acosf2 = f;
        int n3 = frame + 0x70;
        int n4 = frame + 0x80;
        Float acosf3 = acosf(n3, n4, sceVu0InnerProduct(n3, n4));
        if (acosf3 <= asFloat(*Pointer<uint32_t>(0x2a18b8)))
            SetRotationMatrixFromDir(frame + 0x150, frame + 0xa0, acosf2);
        else
            SetRotationMatrixFromDir(frame + 0x150, frame + 0xa0, -acosf2);
        int n5 = frame + 0x110;
        MulMatrix(n5, frame + 0x150, n5);
        CFrame_SetTransMatrix(a0, frame + 0x110);
        return 0;
    }

    // LookAt(CFrameVu1 *, CFrameVu1 *, _FRAMECONSTRAINT): it calls CFrame::GetLWMatrix, LookAt.
    DC_FUNCTION(0x149bd0, "LookAt__FP9CFrameVu1P9CFrameVu116_FRAMECONSTRAINT", int, LookAt2, (int a0, int a1, int a2))
    {
        Frame<0x70> frame;
        CFrame_GetLWMatrix(a1, frame + 0x30);
        return LookAt(a0, frame + 0x60, a2);
    }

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
        for (;;)
        {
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
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x149c88))
                return;
        }
        r[2] = r[17];
        call.close(0xa0, saves);
    }
    DC_RESUMES(0x149c30, 0x149ca4, 0x149d04, 0x149c88);
}
