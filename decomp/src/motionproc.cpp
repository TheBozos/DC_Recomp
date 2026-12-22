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
    DC_FUNCTION(0x148860, "MotionProc2__FP6CFrameP14tagMOTION_TYPEP12tagFRAME_INFP8Mot_List", int, MotionProc2, (Address frames, Address type, Pointer<FrameInf> inf, Pointer<MotionKeyList> list))
    {
        Frame<0xa0> frame;
        // The bones' matrices made, the parent's matrix and its inverse, the model's.
        constexpr uint32_t kBones = 0x1cecf00, kParent = 0x1cf8a80, kParentInverse = 0x1cf8ac0, kModel = 0x1cf8b00, kModelPos = 0x1cf8b30;
        World &w = world();
        const auto bone = [&](uint32_t n) { return Pointer<FrameInf>(inf.address + n * 0xd0); };
        // A frame's two matrices in its FrameInf: the model's and the parent's at the bind pose.
        const auto modelOf = [&](uint32_t n) { return int(bone(n).address + 0x50); };
        const auto parentOf = [&](uint32_t n) { return int(bone(n).address + 0x90); };
        if (list->kind == 200)
            return list->next;
        const uint32_t parentFrame = frames.address + list->parentFrame * 0x270;
        if (list->parentFrame == bone(list->frame)->parent)
        {
            // The skeleton's root: the model's vertices, the bones' matrices, both matrices from one.
            const Pointer<CFrameVu1> root(frames.address + list->frame * 0x270);
            const Pointer<CVisualVu1> visual(CFrameVu1_GetVisual(root));
            const uint32_t data = callAt<int>(Pointer<CVisualVu1Vtbl>(visual->vtable)->getMDTDataAddress, int(visual.address));
            w.motionBase = data + *Pointer<uint32_t>(data + 0x10);
            if (bone(list->frame)->boneQuads > 3000)
                printf(0x299a40, int(bone(list->frame)->boneQuads), 3000);
            memcpy(kBones, bone(list->frame)->bones, bone(list->frame)->boneQuads << 4);
            sceVu0UnitMatrix(kParent);
            sceVu0UnitMatrix(kModel);
            sceVu0InversMatrix(kParentInverse, bone(list->frame).address + 0x10);
            root->frame.attr.visualDirty = 1;
            sceVu0UnitMatrix(modelOf(list->parentFrame));
            sceVu0UnitMatrix(parentOf(list->parentFrame));
        }
        else
        {
            const uint32_t local = frame + 0x40, position = frame + 0x80;
            const auto parent = [&] { return bone(list->parentFrame)->parent; };
            sceVu0CopyMatrix(local, parentFrame + 0x1d0);
            MulMatrix(kParent, parentOf(parent()), local);
            MulMatrix(kModel, modelOf(parent()), *Pointer<uint32_t>(type.address) + (list->parentFrame << 6));
            sceVu0CopyMatrix(modelOf(list->parentFrame), kModel);
            sceVu0CopyMatrix(parentOf(list->parentFrame), kParent);
            sceVu0CopyVector(position, kModelPos);
            sceVu0InversMatrix(kModel, kModel);
            sceVu0CopyVector(kModelPos, position);
        }
        // A vertex moved, on VU0: `bind`, taken back through the model's matrix and the parent's, less itself, times its
        // weight; then through the parent's inverse to where the model's vertices are.
        const auto move = [&](uint32_t bind, uint32_t weight, uint32_t made, uint32_t to) {
            R5900Context *ctx = g_machine.ctx;
            auto &vf = ctx->vu0_vf;
            auto &acc = ctx->vu0_acc;
            loadVector(vf[4], kModel + 0x30);
            loadVector(vf[10], bind);
            loadVector(vf[1], kModel);
            loadVector(vf[2], kModel + 0x10);
            loadVector(vf[3], kModel + 0x20);
            vu0::sub(ctx, vf[15], vf[10], vf[4], 14);
            vu0::add(ctx, vf[15], vf[0], vu0::bc(vf[0], 0), 1);
            loadVector(vf[5], kParent);
            loadVector(vf[6], kParent + 0x10);
            loadVector(vf[7], kParent + 0x20);
            loadVector(vf[8], kParent + 0x30);
            vu0::mul(ctx, acc, vf[1], vu0::bc(vf[15], 0), 15);
            vu0::madd(ctx, acc, acc, vf[2], vu0::bc(vf[15], 1), 15);
            vu0::madd(ctx, acc, acc, vf[3], vu0::bc(vf[15], 2), 15);
            vu0::madd(ctx, acc, acc, vf[4], vu0::bc(vf[15], 3), 15);
            vu0::msub(ctx, vf[15], acc, vf[4], vu0::bc(vf[0], 3), 14);
            vu0::add(ctx, vf[15], vf[0], vu0::bc(vf[0], 0), 1);
            loadVector(vf[9], weight);
            loadVector(vf[11], made);
            vu0::mul(ctx, acc, vf[5], vu0::bc(vf[15], 0), 15);
            vu0::madd(ctx, acc, acc, vf[6], vu0::bc(vf[15], 1), 15);
            vu0::madd(ctx, acc, acc, vf[7], vu0::bc(vf[15], 2), 15);
            vu0::madd(ctx, acc, acc, vf[8], vu0::bc(vf[15], 3), 15);
            vu0::msub(ctx, vf[15], acc, vf[10], vu0::bc(vf[0], 3), 14);
            vu0::mul(ctx, acc, vf[11], vu0::bc(vf[0], 3), 15);
            loadVector(vf[20], kParentInverse);
            loadVector(vf[21], kParentInverse + 0x10);
            loadVector(vf[22], kParentInverse + 0x20);
            loadVector(vf[23], kParentInverse + 0x30);
            vu0::madd(ctx, vf[11], acc, vf[15], vu0::bc(vf[9], 0), 14);
            storeVector(vf[11], made);
            vu0::mul(ctx, acc, vf[20], vu0::bc(vf[11], 0), 15);
            vu0::madd(ctx, acc, acc, vf[21], vu0::bc(vf[11], 1), 15);
            vu0::madd(ctx, acc, acc, vf[22], vu0::bc(vf[11], 2), 15);
            vu0::madd(ctx, vf[16], acc, vf[23], vu0::bc(vf[11], 3), 15);
            storeVector(vf[16], to);
        };
        // Each key: a vertex and its weight, a percentage.
        for (uint32_t i = 0; turn(i < list->keyCount); i++)
        {
            const Pointer<MotionKey> key(list->keys + (i << 5));
            const uint32_t at = key->frame << 4;
            *Pointer<uint32_t>(frame + 0x90) = (asFloat(*Pointer<uint32_t>(0x2a18bc)) * asFloat(key->value[0])).bits;
            move(bone(list->frame)->bones + at, frame + 0x90, kBones + at, w.motionBase + at);
        }
        return list->next;
    }

    // int CreateAnimeDataEX(tagMOTION_TYPE *, CDataAlloc2<1> *, MOTION_FILE_INFO *): a motion's animation data built
    // from its file.
    DC_FUNCTION(0x149090, "CreateAnimeDataEX__FP14tagMOTION_TYPEP14CDataAlloc2<1>P16MOTION_FILE_INFO", int, CreateAnimeDataEX, (Pointer<MotionType> a0, int a1, Pointer<MotionFileInfo> a2))
    {
        if (a2->bbpName)
        {
            a0->bbpData = CDataAlloc2_1_Alloc(a1, (int(a2->bbpSize) >> 4) + 1);
            memcpy(a0->bbpData, a2->bbpData, a2->bbpSize);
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
                memcpy(n1_Alloc->keys, n, n2);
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
            memcpy(n1_Alloc2->keys, n5, n6);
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
    DC_FUNCTION(0x1493a0, "AnimeDataInit__FP6CFrameP14tagMOTION_TYPEP14CDataAlloc2<1>P12tagFRAME_INF", int, AnimeDataInit2, (int a0, Pointer<MotionType> a1, int a2, int a3))
    {
        Frame<0xe0> frame;
        Pointer<MotionKeyList> wgtKeys(a1->wgtKeys);
        int frame2 = -1;
        int frameNum = CFrame_GetFrameNum(a0);
        for (int i = 0; turn(i < frameNum); i++)
        {
            int n = a0 + i * 624;
            Pointer<FrameInf> frameInf(a3 + i * 208);
            a1 = Pointer<MotionType>(n + 464);
            sceVu0CopyMatrix(frameInf.address + 16, a1.address);
            frameInf->parent = int(*Pointer<uint32_t>(n + 272) - a0) / 624;
        }
        int n7;
        int frame7;
        for (;;)
        {
            if (!wgtKeys)
                return 1;
            loopTurned();
            if (wgtKeys->kind != 200)
            {
                int parentFrame = wgtKeys->parentFrame;
                int n2 = *Pointer<uint32_t>(a0 + parentFrame * 624 + 272);
                for (int i2 = 0; turn(uint32_t(i2) < uint32_t(parentFrame)); i2++)
                {
                    if (n2 == a0 + i2 * 624)
                        break;
                }
                int frame3 = wgtKeys->frame;
                if (frame2 != frame3)
                {
                    int n3 = a0 + frame3 * 624;
                    int n4 = *Pointer<uint32_t>(n3 + 272);
                    for (int i3 = 0; turn(uint32_t(i3) < uint32_t(frame3)); i3++)
                    {
                        if (n4 == a0 + i3 * 624)
                            break;
                    }
                    Pointer<CVisualVu1> visual(CFrameVu1_GetVisual(n3));
                    if (visual)
                    {
                        int n5 = callAt<int>(Pointer<CVisualVu1Vtbl>(visual->vtable)->getMDTDataAddress, int(visual.address), int(a1.address));
                        int n6 = n5 + *Pointer<uint32_t>(n5 + 16);
                        int n1_Alloc = CDataAlloc2_1_Alloc(a2, (*Pointer<uint32_t>(n5 + 12) << 4 >> 4) + 1);
                        int frame4 = wgtKeys->frame;
                        Pointer<FrameInf>(frame4 * 208 + a3)->bones = n1_Alloc;
                        int frame5 = wgtKeys->frame;
                        Pointer<FrameInf>(frame5 * 208 + a3)->boneQuads = *Pointer<uint32_t>(n5 + 12);
                        sceVu0UnitMatrix(frame + 0xa0);
                        int frame6 = wgtKeys->frame;
                        a1 = Pointer<MotionType>(a3 + frame6 * 208 + 16);
                        sceVu0CopyMatrix(frame + 0xa0, a1.address);
                        for (int i4 = 0; turn(uint32_t(i4) < *Pointer<uint32_t>(n5 + 12)); i4++)
                        {
                            n7 = i4 << 4;
                            frame7 = wgtKeys->frame;
                            a1 = Pointer<MotionType>(frame + 0xa0);
                            sceVu0ApplyMatrix(Pointer<FrameInf>(frame7 * 208 + a3)->bones + n7, a1.address, n6 + n7);
                        }
                    }
                    frame2 = wgtKeys->frame;
                }
            }
            wgtKeys = Pointer<MotionKeyList>(wgtKeys->next);
        }
    }

    // int AnimeDataInit(CFrame *, tagMOTION_TYPE *, CDataAlloc2<1> *, tagFRAME_INF **): the same, for a list of frame
    // infos.
    DC_FUNCTION(0x149300, "AnimeDataInit__FP6CFrameP14tagMOTION_TYPEP14CDataAlloc2<1>PP12tagFRAME_INF", int, AnimeDataInit, (int a0, int a1, int a2, int a3))
    {
        int n = CFrame_GetFrameNum(a0) + 10;
        *Pointer<uint32_t>(a3) = CDataAlloc2_1_Alloc64(a2, (uint32_t(n * 208) >> 4) + 1);
        return AnimeDataInit2(a0, a1, a2, *Pointer<uint32_t>(a3));
    }

    // SetMotionEX(CFrame *, tagMOTION_TYPE *, MOTION_INFO *, MOTION_STATE *, tagFRAME_INF *): it calls fptoui,
    // MotionProc, LookAt, MotionProc2.
    DC_FUNCTION(0x148d00, "SetMotionEX__FP6CFrameP14tagMOTION_TYPEP11MOTION_INFOP12MOTION_STATEP12tagFRAME_INF", void, SetMotionEX, (int a0, Pointer<MotionType> a1, Pointer<MotionInfo> a2, Pointer<MotionState> a3, int a4))
    {
        int motion = a3->motion;
        if (a3->motionPlaying != motion || a3->blending)
        {
            if (!a3->blending)
                a3->blend = 0;
            a3->blending = 1;
            a3->key = fptoui(asFloat(a3->time));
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
            for (int motKeys = a1->motKeys; turn(motKeys); motKeys = MotionProc(a0, a3, motKeys))
            {
            }
            if (a3->lookAtOn)
            {
                int lookTarget = a3->lookTarget;
                if (lookTarget)
                    LookAt2(a3->lookFrame, lookTarget, a3->lookConstraint);
                else
                    LookAt(a3->lookFrame, a3.address + 48, a3->lookConstraint);
            }
            int wgtKeys = a1->wgtKeys;
            for (;;)
            {
                if (!wgtKeys)
                    return;
                loopTurned();
                wgtKeys = MotionProc2(a0, a1, a4, wgtKeys);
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
        int fptoui2 = fptoui(f5);
        int n = (a3->motion << 4) + a2.address;
        int n2 = *Pointer<uint32_t>(n + 4);
        if (uint32_t(fptoui2) < uint32_t(n2))
            return;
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
    DC_FUNCTION(0x149790, "SetRotationMatrixFromDir__FPA4_fPff", void, SetRotationMatrixFromDir, (Pointer<FMatrix> a0, int a1, Float a2))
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
    }

    // LookAt(CFrameVu1 *, float *, _FRAMECONSTRAINT): it calls sceVu0UnitMatrix, CFrame::GetLWMatrix, sceVu0CopyMatrix,
    // sceVu0Normalize, sceVu0SubVector, sceVu0InnerProduct, DistVector, sceVu0OuterProduct and others.
    DC_FUNCTION(0x149910, "LookAt__FP9CFrameVu1Pf16_FRAMECONSTRAINT", void, LookAt, (Pointer<CFrameVu1> a0, int a1, int a2))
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
            return;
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
        Float sceVu0InnerProduct2 = sceVu0InnerProduct(frame + 0x80, frame + 0xb0);
        if (sceVu0InnerProduct2 >= asFloat(*Pointer<uint32_t>(0x2a18b0)))
            return;
        sceVu0UnitMatrix(frame + 0x150);
        Float acosf2 = acosf(sceVu0InnerProduct2);
        Float f = asFloat(*Pointer<uint32_t>(0x2a18b4));
        if (acosf2 > f)
            acosf2 = f;
        Float acosf3 = acosf(sceVu0InnerProduct(frame + 0x70, frame + 0x80));
        if (acosf3 <= asFloat(*Pointer<uint32_t>(0x2a18b8)))
            SetRotationMatrixFromDir(frame + 0x150, frame + 0xa0, acosf2);
        else
            SetRotationMatrixFromDir(frame + 0x150, frame + 0xa0, -acosf2);
        int n = frame + 0x110;
        MulMatrix(n, frame + 0x150, n);
        CFrame_SetTransMatrix(a0, frame + 0x110);
    }

    // LookAt(CFrameVu1 *, CFrameVu1 *, _FRAMECONSTRAINT): it calls CFrame::GetLWMatrix, LookAt.
    DC_FUNCTION(0x149bd0, "LookAt__FP9CFrameVu1P9CFrameVu116_FRAMECONSTRAINT", void, LookAt2, (int a0, int a1, int a2))
    {
        Frame<0x70> frame;
        CFrame_GetLWMatrix(a1, frame + 0x30);
        LookAt(a0, frame + 0x60, a2);
    }

    // PickUpNearPoly(CCPoly *, CBoxVu0, CCPoly *, int): it calls VectorMaxMin, memcpy.
    DC_FUNCTION(0x149c30, "PickUpNearPoly__FP6CCPoly7CBoxVu0P6CCPolyi", int, PickUpNearPoly, (int a0, int a1, int a2, int a3))
    {
        Frame<0xa0> frame;
        R5900Context *ctx = g_machine.ctx;
        int n = frame + 0x60;
        Quad quad = *Pointer<Quad>(a1 + 16);
        *Pointer<Quad>(n) = *Pointer<Quad>(a1);
        *Pointer<Quad>(n + 16) = quad;
        int i = 0;
        loadVector(ctx->vu0_vf[10], uint32_t(n));
        loadVector(ctx->vu0_vf[11], frame + 0x70);
        int i2 = a2;
        int i3 = a0;
        int i4 = 0;
        for (;;)
        {
            if (i4 >= a3)
                return i;
            loopTurned();
            VectorMaxMin2(frame + 0x80, frame + 0x90, i2, i2 + 16, i2 + 32);
            loadVector(ctx->vu0_vf[12], frame + 0x80);
            loadVector(ctx->vu0_vf[13], frame + 0x90);
            vu0::writeControl(ctx, g_machine.rt, 16, 0);
            vu0::sub(ctx, ctx->vu0_vf[25], ctx->vu0_vf[10], ctx->vu0_vf[13], 14);
            vu0::sub(ctx, ctx->vu0_vf[25], ctx->vu0_vf[12], ctx->vu0_vf[11], 14);
            if (!(vu0::readControl(ctx, g_machine.rt, 16) & 192))
            {
                memcpy(i3, i2, 80);
                i3 += 80;
                i++;
            }
            i4++;
            i2 += 80;
        }
    }
}
