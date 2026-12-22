// A model's motion, applied to its frames: MotionProc2 makes the motion's bone matrices (0x1CECF00, one per bone)
// for the frames of a Mot_List entry, against the bind pose kept in 0x1CF8A80 (the parent's world matrix, its
// inverse, the model's own) and the motion's base address. That base left guest RAM for the native world (world.h:
// motionBase); this routine is its only reader and writer.
#include "dc/decomp/ps2float.h"
#include "dc/decomp/functions.h"
#include "dc/decomp/globals.h"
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
        constexpr uint32_t kBones = 0x1cecf00; // the bone matrices made (64 bytes each, 16 per motion step)
        constexpr uint32_t kParent = 0x1cf8a80, kParentInverse = 0x1cf8ac0, kModel = 0x1cf8b00, kModelPos = 0x1cf8b30; // CFrame, tagFRAME_INF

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
            return list->next.address;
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
            *Pointer<uint32_t>(frame + 0x90) = (0.01f * key->value[0]).bits;
            move(bone(list->frame)->bones + at, frame + 0x90, kBones + at, w.motionBase + at);
        }
        return list->next.address;
    }

    // int CreateAnimeDataEX(tagMOTION_TYPE *, CDataAlloc2<1> *, MOTION_FILE_INFO *): a motion's animation data built
    // from its file.
    DC_FUNCTION(0x149090, "CreateAnimeDataEX__FP14tagMOTION_TYPEP14CDataAlloc2<1>P16MOTION_FILE_INFO", int, CreateAnimeDataEX, (Pointer<MotionType> a0, int a1, Pointer<MotionFileInfo> a2))
    {
        if (a2->bbpName)
        {
            a0->bbpData = CDataAlloc2_1_Alloc(a1, (a2->bbpSize >> 4) + 1);
            memcpy(a0->bbpData, a2->bbpData, a2->bbpSize);
        }
        if (a2->motName)
        {
            Pointer<MotFileList> motData = a2->motData;
            a0->motKeys = nullptr;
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
                int motKeys = a0->motKeys.address;
                if (!motKeys)
                    n1_Alloc->next = nullptr;
                else
                    n1_Alloc->next = Pointer<MotionKeyList>(motKeys);
                a0->motKeys = n1_Alloc;
            } while (turn(uint64_t(motFileList->more)));
            int n = 0;
            for (;;)
            {
                Pointer<MotionKeyList> motKeys = a0->motKeys;
                if (!motKeys)
                    break;
                loopTurned();
                int n2 = n;
                n = motKeys.address;
                a0->motKeys = motKeys->next;
                motKeys->next = Pointer<MotionKeyList>(n2);
            }
            a0->motKeys = Pointer<MotionKeyList>(n);
        }
        if (!a2->wgtName)
            return 1;
        Pointer<MotFileList> wgtData = a2->wgtData;
        a0->wgtKeys = nullptr;
        Pointer<MotFileList> motFileList;
        do
        {
            motFileList = wgtData;
            Pointer<MotionKeyList> n1_Alloc(CDataAlloc2_1_Alloc(a1, 3));
            n1_Alloc->frame = wgtData->frame;
            n1_Alloc->parentFrame = wgtData->parentFrame;
            n1_Alloc->keyCount = wgtData->keyCount;
            n1_Alloc->kind = wgtData->kind;
            n1_Alloc->keys = CDataAlloc2_1_Alloc(a1, (n1_Alloc->keyCount << 5 >> 4) + 1);
            int n = wgtData.address + 32;
            int n2 = n1_Alloc->keyCount << 5;
            wgtData = Pointer<MotFileList>(n + n2);
            memcpy(n1_Alloc->keys, n, n2);
            int wgtKeys = a0->wgtKeys.address;
            if (!wgtKeys)
                n1_Alloc->next = nullptr;
            else
                n1_Alloc->next = Pointer<MotionKeyList>(wgtKeys);
            a0->wgtKeys = n1_Alloc;
        } while (turn(uint64_t(motFileList->more)));
        int n = 0;
        for (;;)
        {
            Pointer<MotionKeyList> wgtKeys = a0->wgtKeys;
            if (!wgtKeys)
            {
                a0->wgtKeys = Pointer<MotionKeyList>(n);
                return 1;
            }
            loopTurned();
            int n2 = n;
            n = wgtKeys.address;
            a0->wgtKeys = wgtKeys->next;
            wgtKeys->next = Pointer<MotionKeyList>(n2);
        }
    }

    // int AnimeDataInit(CFrame *, tagMOTION_TYPE *, CDataAlloc2<1> *, tagFRAME_INF *): a frame tree's animation data
    // set up.
    DC_FUNCTION(0x1493a0, "AnimeDataInit__FP6CFrameP14tagMOTION_TYPEP14CDataAlloc2<1>P12tagFRAME_INF", int, AnimeDataInit2, (int a0, Pointer<MotionType> a1, int a2, Pointer<FrameInf> a3))
    {
        Frame<0xe0> frame;
        Pointer<FMatrix> matrix(frame + 0xa0);
        Pointer<MotionKeyList> wgtKeys = a1->wgtKeys;
        int frame2 = -1;
        int frameNum = CFrame_GetFrameNum(a0);
        for (int i = 0; turn(i < frameNum); i++)
        {
            a1 = Pointer<MotionType>(a0 + i * 624 + 464);
            sceVu0CopyMatrix(a3.address + i * 208 + 16, a1);
            a3[i].parent = int(*Pointer<uint32_t>(a0 + i * 624 + 272) - a0) / 624;
        }
        while (turn(wgtKeys))
        {
            if (wgtKeys->kind != 200)
            {
                int parentFrame = wgtKeys->parentFrame;
                int n = *Pointer<uint32_t>(a0 + parentFrame * 624 + 272);
                for (int i = 0; turn(uint32_t(i) < uint32_t(parentFrame)); i++)
                {
                    if (n == a0 + i * 624)
                        break;
                }
                int frame3 = wgtKeys->frame;
                if (frame2 != frame3)
                {
                    int n2 = *Pointer<uint32_t>(a0 + frame3 * 624 + 272);
                    for (int i = 0; turn(uint32_t(i) < uint32_t(frame3)); i++)
                    {
                        if (n2 == a0 + i * 624)
                            break;
                    }
                    Pointer<CVisualVu1> visual(CFrameVu1_GetVisual(a0 + frame3 * 624));
                    if (visual)
                    {
                        int n3 = callAt<int>(visual->vtable->getMDTDataAddress, visual, a1);
                        int n4 = n3 + *Pointer<uint32_t>(n3 + 16);
                        int n1_Alloc = CDataAlloc2_1_Alloc(a2, (*Pointer<uint32_t>(n3 + 12) << 4 >> 4) + 1);
                        a3[wgtKeys->frame].bones = n1_Alloc;
                        a3[wgtKeys->frame].boneQuads = *Pointer<uint32_t>(n3 + 12);
                        sceVu0UnitMatrix(matrix);
                        int frame4 = wgtKeys->frame;
                        a1 = Pointer<MotionType>(a3.address + frame4 * 208 + 16);
                        sceVu0CopyMatrix(matrix, a1);
                        for (int i = 0; turn(uint32_t(i) < *Pointer<uint32_t>(n3 + 12)); i++)
                        {
                            int n5 = i << 4;
                            a1 = AddressOf(matrix, m00).as<MotionType>();
                            sceVu0ApplyMatrix(a3[wgtKeys->frame].bones + n5, a1, n4 + n5);
                        }
                    }
                    frame2 = wgtKeys->frame;
                }
            }
            wgtKeys = wgtKeys->next;
        }
        return 1;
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
        int motion2 = a3->motion;
        if (a3->motionPlaying != motion2 || a3->blending)
        {
            if (!a3->blending)
                a3->blend = 0.0f;
            a3->blending = 1;
            a3->key = fptoui(a3->time);
            a3->blend += a3->blendStep;
            a3->motionPlaying = a3->motion;
            if (a3->blend >= 1.0f)
            {
                int nextKey = a3->nextKey;
                Float f2;
                if (nextKey >= 0)
                    f2 = Float(nextKey);
                else
                {
                    Float f3 = Float(int((uint32_t(nextKey) >> 1) | (nextKey & 1)));
                    f2 = f3 + f3;
                }
                a3->time = f2;
                a3->key = a3->nextKey;
                a3->blend = 0.0f;
                a3->blending = 0;
            }
            for (int motKeys = a1->motKeys.address; turn(motKeys); motKeys = MotionProc(a0, a3, motKeys))
            {
            }
            if (a3->lookAtOn)
            {
                int lookTarget = a3->lookTarget;
                if (lookTarget)
                    LookAt2(a3->lookFrame, lookTarget, a3->lookConstraint);
                else
                    LookAt(a3->lookFrame, AddressOf(a3, gap030[0]), a3->lookConstraint);
            }
            for (int wgtKeys = a1->wgtKeys.address; turn(wgtKeys); wgtKeys = MotionProc2(a0, a1, a4, wgtKeys))
            {
            }
            return;
        }
        a3->motionPlaying = motion2;
        a3->key = fptoui(a3->time);
        a3->nextKey = a3->key + 1;
        int key = a3->key;
        Float f2;
        if (key >= 0)
            f2 = Float(key);
        else
        {
            Float f3 = Float(int((uint32_t(key) >> 1) | (key & 1)));
            f2 = f3 + f3;
        }
        a3->blend = a3->time - f2;
        int motKeys = a1->motKeys.address;
        while (turn(motKeys))
            motKeys = MotionProc(a0, a3, motKeys);
        if (a3->lookAtOn)
        {
            int lookTarget = a3->lookTarget;
            if (lookTarget)
                LookAt2(a3->lookFrame, lookTarget, a3->lookConstraint);
            else
                LookAt(a3->lookFrame, AddressOf(a3, gap030[0]), a3->lookConstraint);
        }
        int wgtKeys = a1->wgtKeys.address;
        while (turn(wgtKeys))
            wgtKeys = MotionProc2(a0, a1, a4, wgtKeys);
        Float f3 = a3->time + asFloat(*Pointer<uint32_t>((a3->motion << 4) + a2.address + 8));
        a3->time = f3;
        int fptoui2 = fptoui(f3);
        int n = (a3->motion << 4) + a2.address;
        int n2 = *Pointer<uint32_t>(n + 4);
        if (uint32_t(fptoui2) < uint32_t(n2))
            return;
        a3->time -= Float(n2) - Float(int(*Pointer<uint32_t>(n)));
        a3->key = a2[int(a3->motion)].startFrame;
        a3->nextKey = a3->key + 1;
        int key2 = a3->key;
        Float f4;
        if (key2 >= 0)
            f4 = Float(key2);
        else
        {
            Float f5 = Float(int((uint32_t(key2) >> 1) | (key2 & 1)));
            f4 = f5 + f5;
        }
        a3->blend = a3->time - f4;
    }

    // NextMotionTime_GET_EX(MOTION_INFO *, MOTION_STATE *): it calls fptosi.
    DC_FUNCTION(0x1496c0, "NextMotionTime_GET_EX__FP11MOTION_INFOP12MOTION_STATE", int, NextMotionTime_GET_EX, (int a0, Pointer<MotionState> a1))
    {
        int n = a0 + (a1->motionPlaying << 4);
        int n2 = *Pointer<uint32_t>(n);
        int n3 = a0 + (a1->motion << 4);
        int n4 = *Pointer<uint32_t>(n3);
        int n5 = *Pointer<uint32_t>(n3 + 4);
        int fptosi2 = fptosi(Float(n4) + (a1->time - Float(n2)) / Float(int(*Pointer<uint32_t>(n + 4) - n2)) * Float(n5 - n4));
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
        Pointer<FVector> vector(frame + 0x40);
        Float cosf2 = cosf(a2);
        Float sinf2 = sinf(a2);
        Float f2 = 1.0f - cosf2;
        sceVu0UnitMatrix(a0);
        sceVu0Normalize(vector, a1);
        Float x4 = vector->x;
        a0->m00 = cosf2 + f2 * (x4 * x4);
        a0->m01 = f2 * (vector->x * vector->y) - vector->z * sinf2;
        a0->m02 = f2 * (vector->x * vector->z) + vector->y * sinf2;
        a0->m10 = f2 * (vector->y * vector->x) + vector->z * sinf2;
        Float y4 = vector->y;
        a0->m11 = cosf2 + f2 * (y4 * y4);
        a0->m12 = f2 * (vector->y * vector->z) - vector->x * sinf2;
        a0->m20 = f2 * (vector->z * vector->x) - vector->y * sinf2;
        a0->m21 = f2 * (vector->z * vector->y) + vector->x * sinf2;
        Float z = vector->z;
        a0->m22 = cosf2 + f2 * (z * z);
    }

    // LookAt(CFrameVu1 *, float *, _FRAMECONSTRAINT): it calls sceVu0UnitMatrix, CFrame::GetLWMatrix, sceVu0CopyMatrix,
    // sceVu0Normalize, sceVu0SubVector, sceVu0InnerProduct, DistVector, sceVu0OuterProduct and others.
    DC_FUNCTION(0x149910, "LookAt__FP9CFrameVu1Pf16_FRAMECONSTRAINT", void, LookAt, (Pointer<CFrameVu1> a0, int a1, int a2))
    {
        Frame<0x190> frame;
        Pointer<FVector> vector(frame + 0x50);
        Pointer<FVector> vector2(frame + 0x60);
        Pointer<FVector> vector3(frame + 0x70);
        Pointer<FVector> vector4(frame + 0x80);
        Pointer<FVector> vector5(frame + 0x90);
        Pointer<FVector> vector6(frame + 0xa0);
        Pointer<FVector> vector7(frame + 0xb0);
        Pointer<FVector> vector8(frame + 0xc0);
        Pointer<FMatrix> matrix(frame + 0xd0);
        Pointer<FVector> vector9(frame + 0xe0);
        Pointer<FVector> vector10(frame + 0xf0);
        Pointer<FVector> vector11(frame + 0x100);
        Pointer<FMatrix> matrix2(frame + 0x110);
        Pointer<FVector> vector12(frame + 0x120);
        Pointer<FVector> vector13(frame + 0x130);
        Pointer<FMatrix> matrix3(frame + 0x150);
        sceVu0UnitMatrix(matrix);
        CFrame_GetLWMatrix(a0->frame.parent, matrix);
        sceVu0UnitMatrix(matrix2);
        sceVu0CopyMatrix(matrix2, AddressOf(a0, frame.gap144[140]));
        if (a2 == 2)
            sceVu0Normalize(vector, matrix2);
        if (a2 == 1)
            sceVu0Normalize(vector, vector12);
        if (!a2)
            sceVu0Normalize(vector, vector13);
        vector->w = 1.0f;
        vector8->w = 1.0f;
        sceVu0SubVector(vector8, a1, vector11);
        vector2->x = sceVu0InnerProduct(vector8, matrix);
        vector2->y = sceVu0InnerProduct(vector8, vector9);
        vector2->z = sceVu0InnerProduct(vector8, vector10);
        vector2->w = 1.0f;
        if (DistVector(vector2) <= 1e-07f)
            return;
        sceVu0Normalize(vector4, vector2);
        vector4->w = 1.0f;
        sceVu0Normalize(vector3, vector);
        vector3->w = 1.0f;
        sceVu0OuterProduct(vector5, vector3, vector4);
        sceVu0Normalize(vector6, vector5);
        vector6->w = 1.0f;
        sceVu0OuterProduct(vector5, vector6, vector3);
        sceVu0Normalize(vector7, vector5);
        vector7->w = 1.0f;
        Float sceVu0InnerProduct2 = sceVu0InnerProduct(vector4, vector7);
        if (sceVu0InnerProduct2 >= 0.99999f)
            return;
        sceVu0UnitMatrix(matrix3);
        Float acosf2 = acosf(sceVu0InnerProduct2);
        if (acosf2 > 0.7853982f)
            acosf2 = 0.7853982f;
        if (acosf(sceVu0InnerProduct(vector3, vector4)) <= 1.5707964f)
            SetRotationMatrixFromDir(matrix3, vector6, acosf2);
        else
            SetRotationMatrixFromDir(matrix3, vector6, -acosf2);
        MulMatrix(matrix2, matrix3, matrix2);
        CFrame_SetTransMatrix(a0, matrix2);
    }

    // LookAt(CFrameVu1 *, CFrameVu1 *, _FRAMECONSTRAINT): it calls CFrame::GetLWMatrix, LookAt.
    DC_FUNCTION(0x149bd0, "LookAt__FP9CFrameVu1P9CFrameVu116_FRAMECONSTRAINT", void, LookAt2, (int a0, int a1, int a2))
    {
        Frame<0x70> frame;
        Pointer<FMatrix> matrix(frame + 0x30);
        Pointer<FVector> vector(frame + 0x60);
        CFrame_GetLWMatrix(a1, matrix);
        LookAt(a0, vector, a2);
    }

    // PickUpNearPoly(CCPoly *, CBoxVu0, CCPoly *, int): it calls VectorMaxMin, memcpy.
    DC_FUNCTION(0x149c30, "PickUpNearPoly__FP6CCPoly7CBoxVu0P6CCPolyi", int, PickUpNearPoly, (int a0, int a1, int a2, int a3))
    {
        Frame<0xa0> frame;
        Pointer<Quad> value(frame + 0x60);
        Pointer<Quad> value2(frame + 0x70);
        Pointer<FVector> vector(frame + 0x80);
        Pointer<FVector> vector2(frame + 0x90);
        R5900Context *ctx = g_machine.ctx;
        Quad quad = *Pointer<Quad>(a1 + 16);
        *value = *Pointer<Quad>(a1);
        *value2 = quad;
        int i = 0;
        loadVector(ctx->vu0_vf[10], value.address);
        loadVector(ctx->vu0_vf[11], value2.address);
        int i2 = a2;
        int i3 = a0;
        int i4 = 0;
        while (turn(i4 < a3))
        {
            VectorMaxMin2(vector, vector2, i2, i2 + 16, i2 + 32);
            loadVector(ctx->vu0_vf[12], vector.address);
            loadVector(ctx->vu0_vf[13], vector2.address);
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
        return i;
    }
}
