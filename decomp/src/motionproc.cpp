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
    DC_FUNCTION(0x149090, "CreateAnimeDataEX__FP14tagMOTION_TYPEP14CDataAlloc2<1>P16MOTION_FILE_INFO", int, CreateAnimeDataEX, (Pointer<MotionType> motionType, Pointer<CDataAlloc2> dataAlloc2, Pointer<MotionFileInfo> motionFileInfo))
    {
        if (motionFileInfo->bbpName)
        {
            motionType->bbpData = CDataAlloc2_1_Alloc(dataAlloc2, (motionFileInfo->bbpSize >> 4) + 1);
            memcpy(motionType->bbpData, motionFileInfo->bbpData, motionFileInfo->bbpSize);
        }
        if (motionFileInfo->motName)
        {
            Pointer<MotFileList> motData = motionFileInfo->motData;
            motionType->motKeys = nullptr;
            Pointer<MotFileList> motFileList;
            do
            {
                motFileList = motData;
                Pointer<MotionKeyList> n1_Alloc(CDataAlloc2_1_Alloc(dataAlloc2, 3));
                n1_Alloc->frame = motData->frame;
                n1_Alloc->parentFrame = motData->parentFrame;
                n1_Alloc->keyCount = motData->keyCount;
                n1_Alloc->kind = motData->kind;
                n1_Alloc->keys = CDataAlloc2_1_Alloc(dataAlloc2, (n1_Alloc->keyCount << 5 >> 4) + 1);
                Pointer<MotFileList> motFileList2 = motData + 1;
                int keyCount = n1_Alloc->keyCount << 5;
                motData = Pointer<MotFileList>(motFileList2.address + keyCount);
                memcpy(n1_Alloc->keys, motFileList2, keyCount);
                Pointer<MotionKeyList> motKeys = motionType->motKeys;
                if (!motKeys)
                    n1_Alloc->next = nullptr;
                else
                    n1_Alloc->next = motKeys;
                motionType->motKeys = n1_Alloc;
            } while (turn(uint64_t(motFileList->more)));
            Pointer<MotionKeyList> motKeys(nullptr);
            for (;;)
            {
                Pointer<MotionKeyList> motKeys2 = motionType->motKeys;
                if (!motKeys2)
                    break;
                loopTurned();
                int next = motKeys.address;
                motKeys = motKeys2;
                motionType->motKeys = motKeys2->next;
                motKeys2->next = Pointer<MotionKeyList>(next);
            }
            motionType->motKeys = motKeys;
        }
        if (!motionFileInfo->wgtName)
            return 1;
        Pointer<MotFileList> wgtData = motionFileInfo->wgtData;
        motionType->wgtKeys = nullptr;
        Pointer<MotFileList> motFileList;
        do
        {
            motFileList = wgtData;
            Pointer<MotionKeyList> n1_Alloc(CDataAlloc2_1_Alloc(dataAlloc2, 3));
            n1_Alloc->frame = wgtData->frame;
            n1_Alloc->parentFrame = wgtData->parentFrame;
            n1_Alloc->keyCount = wgtData->keyCount;
            n1_Alloc->kind = wgtData->kind;
            n1_Alloc->keys = CDataAlloc2_1_Alloc(dataAlloc2, (n1_Alloc->keyCount << 5 >> 4) + 1);
            Pointer<MotFileList> motFileList2 = wgtData + 1;
            int keyCount = n1_Alloc->keyCount << 5;
            wgtData = Pointer<MotFileList>(motFileList2.address + keyCount);
            memcpy(n1_Alloc->keys, motFileList2, keyCount);
            Pointer<MotionKeyList> wgtKeys = motionType->wgtKeys;
            if (!wgtKeys)
                n1_Alloc->next = nullptr;
            else
                n1_Alloc->next = wgtKeys;
            motionType->wgtKeys = n1_Alloc;
        } while (turn(uint64_t(motFileList->more)));
        Pointer<MotionKeyList> wgtKeys(nullptr);
        for (;;)
        {
            Pointer<MotionKeyList> wgtKeys2 = motionType->wgtKeys;
            if (!wgtKeys2)
            {
                motionType->wgtKeys = wgtKeys;
                return 1;
            }
            loopTurned();
            int next = wgtKeys.address;
            wgtKeys = wgtKeys2;
            motionType->wgtKeys = wgtKeys2->next;
            wgtKeys2->next = Pointer<MotionKeyList>(next);
        }
    }

    // int AnimeDataInit(CFrame *, tagMOTION_TYPE *, CDataAlloc2<1> *, tagFRAME_INF *): a frame tree's animation data
    // set up.
    DC_FUNCTION(0x1493a0, "AnimeDataInit__FP6CFrameP14tagMOTION_TYPEP14CDataAlloc2<1>P12tagFRAME_INF", int, AnimeDataInit2, (Pointer<CFrame> frame2, Pointer<MotionType> motionType, Pointer<CDataAlloc2> dataAlloc2, Pointer<FrameInf> frameInf))
    {
        Frame<0xe0> frame;
        Pointer<FMatrix> matrix(frame + 0xa0);
        Pointer<MotionKeyList> wgtKeys = motionType->wgtKeys;
        int frame3 = -1;
        int frameNum = CFrame_GetFrameNum(frame2);
        for (int i = 0; turn(i < frameNum); i++)
        {
            motionType = AddressOf(frame2, gap144[i * 624 + 140]).as<MotionType>();
            sceVu0CopyMatrix(AddressOf(frameInf + i, matrix), motionType);
            frameInf[i].parent = int(*Pointer<uint32_t>(frame2.address + i * 624 + 272) - frame2.address) / 624;
        }
        while (turn(wgtKeys))
        {
            if (wgtKeys->kind != 200)
            {
                int parentFrame = wgtKeys->parentFrame;
                int n = *Pointer<uint32_t>(frame2.address + parentFrame * 624 + 272);
                for (int i = 0; turn(uint32_t(i) < uint32_t(parentFrame)); i++)
                {
                    if (n == frame2.address + i * 624)
                        break;
                }
                int frame4 = wgtKeys->frame;
                if (frame3 != frame4)
                {
                    int n2 = *Pointer<uint32_t>(frame2.address + frame4 * 624 + 272);
                    for (int i = 0; turn(uint32_t(i) < uint32_t(frame4)); i++)
                    {
                        if (n2 == frame2.address + i * 624)
                            break;
                    }
                    Pointer<CVisualVu1> visual = CFrameVu1_GetVisual(frame2.address + frame4 * 624);
                    if (visual)
                    {
                        Pointer<int> mDTDataAddress(visual->vtable->getMDTDataAddress(visual));
                        int n3 = mDTDataAddress.address + mDTDataAddress[4];
                        int n1_Alloc = CDataAlloc2_1_Alloc(dataAlloc2, (uint32_t(mDTDataAddress[3] << 4) >> 4) + 1);
                        frameInf[wgtKeys->frame].bones = n1_Alloc;
                        frameInf[wgtKeys->frame].boneQuads = mDTDataAddress[3];
                        sceVu0UnitMatrix(matrix);
                        int frame5 = wgtKeys->frame;
                        motionType = AddressOf(frameInf + frame5, matrix).as<MotionType>();
                        sceVu0CopyMatrix(matrix, motionType);
                        for (int i = 0; turn(uint32_t(i) < uint32_t(mDTDataAddress[3])); i++)
                        {
                            int n4 = i << 4;
                            motionType = AddressOf(matrix, m00).as<MotionType>();
                            sceVu0ApplyMatrix(frameInf[wgtKeys->frame].bones + n4, motionType, n3 + n4);
                        }
                    }
                    frame3 = wgtKeys->frame;
                }
            }
            wgtKeys = wgtKeys->next;
        }
        return 1;
    }

    // int AnimeDataInit(CFrame *, tagMOTION_TYPE *, CDataAlloc2<1> *, tagFRAME_INF **): the same, for a list of frame
    // infos.
    DC_FUNCTION(0x149300, "AnimeDataInit__FP6CFrameP14tagMOTION_TYPEP14CDataAlloc2<1>PP12tagFRAME_INF", int, AnimeDataInit, (Pointer<CFrame> frame2, int motionTypes, Pointer<CDataAlloc2> dataAlloc2, Pointer<int> a3))
    {
        int frameNum = CFrame_GetFrameNum(frame2) + 10;
        *a3 = CDataAlloc2_1_Alloc64(dataAlloc2, (uint32_t(frameNum * 208) >> 4) + 1).address;
        return AnimeDataInit2(frame2, motionTypes, dataAlloc2, *a3);
    }

    // SetMotionEX(CFrame *, tagMOTION_TYPE *, MOTION_INFO *, MOTION_STATE *, tagFRAME_INF *): it calls fptoui,
    // MotionProc, LookAt, MotionProc2.
    DC_FUNCTION(0x148d00, "SetMotionEX__FP6CFrameP14tagMOTION_TYPEP11MOTION_INFOP12MOTION_STATEP12tagFRAME_INF", void, SetMotionEX, (Pointer<CFrame> frame2, Pointer<MotionType> type, Pointer<MotionInfo> motionInfo, Pointer<MotionState> motionState, int inf))
    {
        int motion2 = motionState->motion;
        if (motionState->motionPlaying != motion2 || motionState->blending)
        {
            if (!motionState->blending)
                motionState->blend = 0.0f;
            motionState->blending = 1;
            motionState->key = fptoui(motionState->time);
            motionState->blend += motionState->blendStep;
            motionState->motionPlaying = motionState->motion;
            if (motionState->blend >= 1.0f)
            {
                int nextKey = motionState->nextKey;
                Float time;
                if (nextKey >= 0)
                    time = Float(nextKey);
                else
                {
                    Float f = Float(int((uint32_t(nextKey) >> 1) | (nextKey & 1)));
                    time = f + f;
                }
                motionState->time = time;
                motionState->key = motionState->nextKey;
                motionState->blend = 0.0f;
                motionState->blending = 0;
            }
            for (Pointer<MotionKeyList> motKeys = type->motKeys; turn(motKeys); motKeys = Pointer<MotionKeyList>(MotionProc(frame2, motionState, motKeys)))
            {
            }
            if (motionState->lookAtOn)
            {
                Pointer<CFrameVu1> lookTarget = motionState->lookTarget;
                if (lookTarget)
                    LookAt2(motionState->lookFrame, lookTarget, motionState->lookConstraint);
                else
                    LookAt(motionState->lookFrame, AddressOf(motionState, gap030[0]), motionState->lookConstraint);
            }
            for (Pointer<MotionKeyList> wgtKeys = type->wgtKeys; turn(wgtKeys); wgtKeys = Pointer<MotionKeyList>(MotionProc2(frame2, type, inf, wgtKeys)))
            {
            }
            return;
        }
        motionState->motionPlaying = motion2;
        motionState->key = fptoui(motionState->time);
        motionState->nextKey = motionState->key + 1;
        int key = motionState->key;
        Float f;
        if (key >= 0)
            f = Float(key);
        else
        {
            Float f2 = Float(int((uint32_t(key) >> 1) | (key & 1)));
            f = f2 + f2;
        }
        motionState->blend = motionState->time - f;
        Pointer<MotionKeyList> motKeys = type->motKeys;
        while (turn(motKeys))
            motKeys = Pointer<MotionKeyList>(MotionProc(frame2, motionState, motKeys));
        if (motionState->lookAtOn)
        {
            Pointer<CFrameVu1> lookTarget = motionState->lookTarget;
            if (lookTarget)
                LookAt2(motionState->lookFrame, lookTarget, motionState->lookConstraint);
            else
                LookAt(motionState->lookFrame, AddressOf(motionState, gap030[0]), motionState->lookConstraint);
        }
        Pointer<MotionKeyList> wgtKeys = type->wgtKeys;
        while (turn(wgtKeys))
            wgtKeys = Pointer<MotionKeyList>(MotionProc2(frame2, type, inf, wgtKeys));
        Float time = motionState->time + motionInfo[int(motionState->motion)].step;
        motionState->time = time;
        int fptoui2 = fptoui(time);
        int motion3 = motionState->motion;
        int endFrame = motionInfo[motion3].endFrame;
        if (uint32_t(fptoui2) < uint32_t(endFrame))
            return;
        motionState->time -= Float(endFrame) - Float(motionInfo[motion3].startFrame);
        motionState->key = motionInfo[int(motionState->motion)].startFrame;
        motionState->nextKey = motionState->key + 1;
        int key2 = motionState->key;
        Float f2;
        if (key2 >= 0)
            f2 = Float(key2);
        else
        {
            Float f3 = Float(int((uint32_t(key2) >> 1) | (key2 & 1)));
            f2 = f3 + f3;
        }
        motionState->blend = motionState->time - f2;
    }

    // NextMotionTime_GET_EX(MOTION_INFO *, MOTION_STATE *): it calls fptosi.
    DC_FUNCTION(0x1496c0, "NextMotionTime_GET_EX__FP11MOTION_INFOP12MOTION_STATE", int, NextMotionTime_GET_EX, (Pointer<MotionInfo> motionInfo, Pointer<MotionState> motionState))
    {
        int motionPlaying = motionState->motionPlaying;
        int startFrame = motionInfo[motionPlaying].startFrame;
        int motion2 = motionState->motion;
        int startFrame2 = motionInfo[motion2].startFrame;
        int endFrame = motionInfo[motion2].endFrame;
        int n = fptosi(Float(startFrame2) + (motionState->time - Float(startFrame)) / Float(motionInfo[motionPlaying].endFrame - startFrame) * Float(endFrame - startFrame2));
        if (endFrame < n)
            n = endFrame;
        if (n < startFrame2)
            return startFrame2;
        return n;
    }

    // SetRotationMatrixFromDir(float (*)[4], float *, float): it calls cosf, sinf, sceVu0UnitMatrix, sceVu0Normalize.
    DC_FUNCTION(0x149790, "SetRotationMatrixFromDir__FPA4_fPff", void, SetRotationMatrixFromDir, (Pointer<FMatrix> matrix, Pointer<Float> a1, Float acosf2))
    {
        Frame<0x50> frame;
        Pointer<FVector> direction(frame + 0x40);
        Float cosf2 = cosf(acosf2);
        Float sinf2 = sinf(acosf2);
        Float f = 1.0f - cosf2;
        sceVu0UnitMatrix(matrix);
        sceVu0Normalize(direction, a1);
        Float x = direction->x;
        matrix->m00 = cosf2 + f * (x * x);
        matrix->m01 = f * (direction->x * direction->y) - direction->z * sinf2;
        matrix->m02 = f * (direction->x * direction->z) + direction->y * sinf2;
        matrix->m10 = f * (direction->y * direction->x) + direction->z * sinf2;
        Float y = direction->y;
        matrix->m11 = cosf2 + f * (y * y);
        matrix->m12 = f * (direction->y * direction->z) - direction->x * sinf2;
        matrix->m20 = f * (direction->z * direction->x) - direction->y * sinf2;
        matrix->m21 = f * (direction->z * direction->y) + direction->x * sinf2;
        Float z = direction->z;
        matrix->m22 = cosf2 + f * (z * z);
    }

    // LookAt(CFrameVu1 *, float *, _FRAMECONSTRAINT): it calls sceVu0UnitMatrix, CFrame::GetLWMatrix, sceVu0CopyMatrix,
    // sceVu0Normalize, sceVu0SubVector, sceVu0InnerProduct, DistVector, sceVu0OuterProduct and others.
    DC_FUNCTION(0x149910, "LookAt__FP9CFrameVu1Pf16_FRAMECONSTRAINT", void, LookAt, (Pointer<CFrameVu1> frameVu1, Pointer<Float> a1, int lookConstraint))
    {
        Frame<0x190> frame;
        Pointer<FVector> direction(frame + 0x50);
        Pointer<FVector> vector(frame + 0x60);
        Pointer<FVector> direction2(frame + 0x70);
        Pointer<FVector> direction3(frame + 0x80);
        Pointer<FVector> normal(frame + 0x90);
        Pointer<FVector> rotationMatrixFromDir(frame + 0xa0);
        Pointer<FVector> direction4(frame + 0xb0);
        Pointer<FVector> delta(frame + 0xc0);
        Pointer<FMatrix> lWMatrix(frame + 0xd0);
        Pointer<FVector> vector2(frame + 0xe0);
        Pointer<FVector> vector3(frame + 0xf0);
        Pointer<FVector> vector4(frame + 0x100);
        Pointer<FMatrix> matrix(frame + 0x110);
        Pointer<FVector> vector5(frame + 0x120);
        Pointer<FVector> vector6(frame + 0x130);
        Pointer<FMatrix> matrix2(frame + 0x150);
        sceVu0UnitMatrix(lWMatrix);
        CFrame_GetLWMatrix(frameVu1->frame.parent, lWMatrix);
        sceVu0UnitMatrix(matrix);
        sceVu0CopyMatrix(matrix, AddressOf(frameVu1, frame.gap144[140]));
        if (lookConstraint == 2)
            sceVu0Normalize(direction, matrix);
        if (lookConstraint == 1)
            sceVu0Normalize(direction, vector5);
        if (!lookConstraint)
            sceVu0Normalize(direction, vector6);
        direction->w = 1.0f;
        delta->w = 1.0f;
        sceVu0SubVector(delta, a1, vector4);
        vector->x = sceVu0InnerProduct(delta, lWMatrix);
        vector->y = sceVu0InnerProduct(delta, vector2);
        vector->z = sceVu0InnerProduct(delta, vector3);
        vector->w = 1.0f;
        if (DistVector(vector) <= 1e-07f)
            return;
        sceVu0Normalize(direction3, vector);
        direction3->w = 1.0f;
        sceVu0Normalize(direction2, direction);
        direction2->w = 1.0f;
        sceVu0OuterProduct(normal, direction2, direction3);
        sceVu0Normalize(rotationMatrixFromDir, normal);
        rotationMatrixFromDir->w = 1.0f;
        sceVu0OuterProduct(normal, rotationMatrixFromDir, direction2);
        sceVu0Normalize(direction4, normal);
        direction4->w = 1.0f;
        Float sceVu0InnerProduct2 = sceVu0InnerProduct(direction3, direction4);
        if (sceVu0InnerProduct2 >= 0.99999f)
            return;
        sceVu0UnitMatrix(matrix2);
        Float acosf2 = acosf(sceVu0InnerProduct2);
        if (acosf2 > 0.7853982f)
            acosf2 = 0.7853982f;
        if (acosf(sceVu0InnerProduct(direction2, direction3)) <= 1.5707964f)
            SetRotationMatrixFromDir(matrix2, rotationMatrixFromDir, acosf2);
        else
            SetRotationMatrixFromDir(matrix2, rotationMatrixFromDir, -acosf2);
        MulMatrix(matrix, matrix2, matrix);
        CFrame_SetTransMatrix(frameVu1, matrix);
    }

    // LookAt(CFrameVu1 *, CFrameVu1 *, _FRAMECONSTRAINT): it calls CFrame::GetLWMatrix, LookAt.
    DC_FUNCTION(0x149bd0, "LookAt__FP9CFrameVu1P9CFrameVu116_FRAMECONSTRAINT", void, LookAt2, (Pointer<CFrameVu1> frameVu, Pointer<CFrameVu1> frameVu1, int lookConstraint))
    {
        Frame<0x70> frame;
        Pointer<FMatrix> lWMatrix(frame + 0x30);
        Pointer<FVector> vector(frame + 0x60);
        CFrame_GetLWMatrix(frameVu1, lWMatrix);
        LookAt(frameVu, vector, lookConstraint);
    }

    // PickUpNearPoly(CCPoly *, CBoxVu0, CCPoly *, int): it calls VectorMaxMin, memcpy.
    DC_FUNCTION(0x149c30, "PickUpNearPoly__FP6CCPoly7CBoxVu0P6CCPolyi", int, PickUpNearPoly, (int a0, int a1, int cpoly2, int cpolyCount))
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
        int i2 = cpoly2;
        int i3 = a0;
        int i4 = 0;
        while (turn(i4 < cpolyCount))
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
