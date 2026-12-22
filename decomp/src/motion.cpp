// Motion: the quaternion blend the animation code runs for every bone, every frame.
#include "dc/decomp/ps2float.h"
#include "dc/decomp/functions.h"
#include "dc/decomp/globals.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"

#include "bozo/recomp.h"

#include <cstdint>
#include <initializer_list>
#include <utility>

namespace dc::game
{
    using namespace decomp;

    // void QuatSlerp(float *a, float *b, float t, float *out): out = a * (1 - t) + b * t along the arc (sin weights),
    // or linearly when a and b are within the threshold. The quaternions are (w, x, y, z), and the original negates
    // a.w and b.w in place first (the callers' data keep that); b is taken negated whole when the dot is below 0.
    // Its registers: s1 a, s0 out; f25 t, then b's weight; f21-f24 b (x, y, z, w); f26 the angle, f27 1/sin(angle),
    // f20 a's weight. Calls acosf, then sinf three times (each a label).
    DC_FUNCTION(0x147b70, "QuatSlerp__FPfPffPf", void, QuatSlerp, (Pointer<float> from, Pointer<float> to, Float t, Pointer<float> out))
    {
        // Quaternions are w, x, y, z; both come out of this with w negated.
        from[0] = -from[0];
        to[0] = -to[0];
        Float x = to[1], y = to[2], z = to[3], w = to[0];
        Float cosine = Float(from[3]) * z + (Float(from[1]) * x + Float(from[2]) * y) + Float(from[0]) * w;
        if (cosine < 0.0f) // the short way round
            cosine = -cosine, x = -x, y = -y, z = -z, w = -w;
        Float fromWeight = 1.0f - t, toWeight = t;
        if (!(1.0f - cosine <= 0.001f))
        {
            const Float angle = acosf(cosine);
            const Float scale = 1.0f / sinf(angle);
            fromWeight = scale * sinf((1.0f - t) * angle);
            toWeight = scale * sinf(t * angle);
        }
        out[1] = float(fromWeight * from[1] + toWeight * x);
        out[2] = float(fromWeight * from[2] + toWeight * y);
        out[3] = float(fromWeight * from[3] + toWeight * z);
        out[0] = float(fromWeight * from[0] + toWeight * w);
    }

    // CSound::LoadHdBd_E(int, int, int, int): it calls ezMidi, sceSifInitIopHeap, sceSifFreeIopHeap, TransHdBd.
    DC_FUNCTION(0x146d70, "LoadHdBd_E__6CSoundFiiii", void, CSound_LoadHdBd_E, (int self, int packFile, int size, int packFile2, int headSize))
    {
        if (midiState().bankEData)
        {
            if (ezMidi(32913, 0))
                ezMidi(33, 0);
            sceSifInitIopHeap();
            sceSifFreeIopHeap(midiState().bankEData);
            midiState().bankEData = 0;
            for (int bankECount = 0; turn(bankECount < midiState().bankECount); bankECount++)
            {
                if (midi_state->bankEIop[bankECount])
                {
                    sceSifInitIopHeap();
                    sceSifFreeIopHeap(midi_state->bankEIop[bankECount]);
                }
            }
            midiState().bankECount = 0;
        }
        gBank().fileOffset = midiState().bankEOffset;
        TransHdBd(packFile, size, packFile2, headSize);
        midiState().bankEData = gBank().bodyAddr;
        ezMidi(36945, g_gBank.address);
        ezMidi(161, 12384);
        ezMidi(177, 0);
    }

    // CSound::LoadHdBd_G(int, int, int, int): it calls ezMidi, sceSifInitIopHeap, sceSifFreeIopHeap, TransHdBd.
    DC_FUNCTION(0x146ef0, "LoadHdBd_G__6CSoundFiiii", void, CSound_LoadHdBd_G, (int self, int packFile, int size, int packFile2, int headSize))
    {
        if (midiState().bankGData)
        {
            ezMidi(42, 0);
            sceSifInitIopHeap();
            sceSifFreeIopHeap(midiState().bankGData);
            midiState().bankGData = 0;
            for (int bankGCount = 0; turn(bankGCount < midiState().bankGCount); bankGCount++)
            {
                if (midi_state->bankGIop[bankGCount])
                {
                    sceSifInitIopHeap();
                    sceSifFreeIopHeap(midi_state->bankGIop[bankGCount]);
                }
            }
            midiState().bankGCount = 0;
        }
        gBank().fileOffset = midiState().bankIOffset - (headSize + 16);
        midiState().bankGOffset = gBank().fileOffset;
        TransHdBd(packFile, size, packFile2, headSize);
        midiState().bankGData = gBank().bodyAddr;
        ezMidi(36954, g_gBank.address);
        ezMidi(170, 12352);
        ezMidi(186, 0);
    }

    // CSound::LoadHdBd_I(int, int, int, int): it calls ezMidi, sceSifInitIopHeap, sceSifFreeIopHeap, TransHdBd.
    DC_FUNCTION(0x147070, "LoadHdBd_I__6CSoundFiiii", void, CSound_LoadHdBd_I, (int self, int packFile, int size, int packFile2, int headSize))
    {
        if (midiState().bankIData)
        {
            if (ezMidi(32914, 0))
                ezMidi(34, 0);
            ezMidi(46, 0);
            sceSifInitIopHeap();
            sceSifFreeIopHeap(midiState().bankIData);
            midiState().bankIData = 0;
            sceSifInitIopHeap();
            sceSifFreeIopHeap(midiState().bankGData);
            midiState().bankGData = 0;
            midiState().bankIOffset = 0x16e900;
            midiState().bankGOffset = 0x16e900;
            for (int bankICount = 0; turn(bankICount < midiState().bankICount); bankICount++)
            {
                if (midi_state->bankIIop[bankICount])
                {
                    sceSifInitIopHeap();
                    sceSifFreeIopHeap(midi_state->bankIIop[bankICount]);
                }
            }
            midiState().bankICount = 0;
            for (int bankGCount = 0; turn(bankGCount < midiState().bankGCount); bankGCount++)
            {
                if (midi_state->bankGIop[bankGCount])
                {
                    sceSifInitIopHeap();
                    sceSifFreeIopHeap(midi_state->bankGIop[bankGCount]);
                }
            }
            midiState().bankGCount = 0;
        }
        gBank().fileOffset = midiState().bankIOffset - (headSize + 16);
        TransHdBd(packFile, size, packFile2, headSize);
        midiState().bankIOffset = gBank().fileOffset;
        midiState().bankIData = gBank().bodyAddr;
        ezMidi(36946, g_gBank.address);
        ezMidi(162, 12368);
        ezMidi(178, 0);
        ezMidi(36958, g_gBank.address);
        ezMidi(174, 12352);
        ezMidi(190, 0);
    }

    // CSound::LoadHdBd_M(int, int, int, int): it calls ezMidi, sceSifInitIopHeap, sceSifFreeIopHeap, TransHdBd.
    DC_FUNCTION(0x1472e0, "LoadHdBd_M__6CSoundFiiii", void, CSound_LoadHdBd_M, (int self, int packFile, int size, int packFile2, int headSize))
    {
        if (midiState().bankMData)
        {
            ezMidi(45, 0);
            sceSifInitIopHeap();
            sceSifFreeIopHeap(midiState().bankMData);
            midiState().bankMData = 0;
            for (int bankMCount = 0; turn(bankMCount < midiState().bankMCount); bankMCount++)
            {
                if (midi_state->bankMIop[bankMCount])
                {
                    sceSifInitIopHeap();
                    sceSifFreeIopHeap(midi_state->bankMIop[bankMCount]);
                }
            }
            midiState().bankMCount = 0;
        }
        gBank().fileOffset = midiState().bankMOffset;
        TransHdBd(packFile, size, packFile2, headSize);
        midiState().bankMData = gBank().bodyAddr;
        ezMidi(36957, g_gBank.address);
        ezMidi(173, 12416);
        ezMidi(189, 0);
    }

    // CSound::LoadHdBd_Q(int, int, int, int): it calls ezMidi, sceSifInitIopHeap, sceSifFreeIopHeap, TransHdBd.
    DC_FUNCTION(0x147450, "LoadHdBd_Q__6CSoundFiiii", void, CSound_LoadHdBd_Q, (int self, int packFile, int size, int packFile2, int headSize))
    {
        if (midiState().bankQData)
        {
            ezMidi(44, 0);
            sceSifInitIopHeap();
            sceSifFreeIopHeap(midiState().bankQData);
            midiState().bankQData = 0;
            for (int bankQCount = 0; turn(bankQCount < midiState().bankQCount); bankQCount++)
            {
                if (midi_state->bankQIop[bankQCount])
                {
                    sceSifInitIopHeap();
                    sceSifFreeIopHeap(midi_state->bankQIop[bankQCount]);
                }
            }
            midiState().bankQCount = 0;
        }
        gBank().fileOffset = midiState().bankQOffset;
        TransHdBd(packFile, size, packFile2, headSize);
        midiState().bankQData = gBank().bodyAddr;
        ezMidi(36956, g_gBank.address);
        ezMidi(172, 12432);
        ezMidi(188, 0);
    }

    // CSound::LoadHdBd_S(int, int, int, int): it calls ezMidi, sceSifInitIopHeap, sceSifFreeIopHeap, TransHdBd.
    DC_FUNCTION(0x1475c0, "LoadHdBd_S__6CSoundFiiii", void, CSound_LoadHdBd_S, (int self, int packFile, int size, int packFile2, int headSize))
    {
        if (midiState().bankSData)
        {
            ezMidi(43, 0);
            sceSifInitIopHeap();
            sceSifFreeIopHeap(midiState().bankSData);
            midiState().bankSData = 0;
            for (int bankSCount = 0; turn(bankSCount < midiState().bankSCount); bankSCount++)
            {
                if (midi_state->bankSIop[bankSCount])
                {
                    sceSifInitIopHeap();
                    sceSifFreeIopHeap(midi_state->bankSIop[bankSCount]);
                }
            }
            midiState().bankSCount = 0;
        }
        gBank().fileOffset = midiState().bankSOffset;
        TransHdBd(packFile, size, packFile2, headSize);
        midiState().bankSData = gBank().bodyAddr;
        ezMidi(36955, g_gBank.address);
        ezMidi(171, 12432);
        ezMidi(187, 0);
    }

    // CSound::LoadSeq_A(int, int): it calls sceSifInitIopHeap, sceSifAllocIopHeap, printf, ezTransToIOP.
    DC_FUNCTION(0x147730, "LoadSeq_A__6CSoundFii", void, CSound_LoadSeq_A, (int self, int packFile, int size))
    {
        sceSifInitIopHeap();
        int sceSifAllocIopHeap2 = sceSifAllocIopHeap(64000);
        if (!sceSifAllocIopHeap2)
        {
            printf(0x299750 /* "AllocIopHeap Err\n" */);
            return;
        }
        printf(0x299790 /* "AllocIopHeap %d \n" */, sceSifAllocIopHeap2);
        ezTransToIOP(sceSifAllocIopHeap2, packFile, size);
        midi_state->bankAIop[midiState().bankACount] = sceSifAllocIopHeap2;
    }

    // CSound::LoadSeq_E(int, int): it calls sceSifInitIopHeap, sceSifAllocIopHeap, printf, ezTransToIOP.
    DC_FUNCTION(0x1477f0, "LoadSeq_E__6CSoundFii", void, CSound_LoadSeq_E, (int self, int packFile, int size))
    {
        sceSifInitIopHeap();
        int sceSifAllocIopHeap2 = sceSifAllocIopHeap(64000);
        if (!sceSifAllocIopHeap2)
        {
            printf(0x299750 /* "AllocIopHeap Err\n" */);
            return;
        }
        printf(0x299790 /* "AllocIopHeap %d \n" */, sceSifAllocIopHeap2);
        ezTransToIOP(sceSifAllocIopHeap2, packFile, size);
        midi_state->bankEIop[midiState().bankECount] = sceSifAllocIopHeap2;
    }

    // CSound::LoadSeq_I(int, int): it calls sceSifInitIopHeap, sceSifAllocIopHeap, printf, ezTransToIOP.
    DC_FUNCTION(0x1478b0, "LoadSeq_I__6CSoundFii", void, CSound_LoadSeq_I, (int self, int packFile, int size))
    {
        sceSifInitIopHeap();
        int sceSifAllocIopHeap2 = sceSifAllocIopHeap(64000);
        if (!sceSifAllocIopHeap2)
        {
            printf(0x299750 /* "AllocIopHeap Err\n" */);
            return;
        }
        printf(0x299790 /* "AllocIopHeap %d \n" */, sceSifAllocIopHeap2);
        ezTransToIOP(sceSifAllocIopHeap2, packFile, size);
        midi_state->bankIIop[midiState().bankICount] = sceSifAllocIopHeap2;
    }

    // MotionProc(CFrame *, MOTION_STATE *, Mot_List *): it calls sceVu0CopyVector, QuatSlerp, CFrame::SetTransMatrix,
    // sceVu0InterVectorXYZ, sceVu0CopyVectorXYZ, CFrame::SetScale, CFrameVu1::GetVisual, CFrame::GetWorldPosition and
    // others.
    DC_FUNCTION(0x147d20, "MotionProc__FP6CFrameP12MOTION_STATEP8Mot_List", int, MotionProc, (Pointer<CFrame> frame2, Pointer<MotionState> motionState, Pointer<MotionKeyList> motionKeyList))
    {
        Frame<0xc0> frame;
        Pointer<FVector> worldPosition(frame + 0x80);
        Pointer<FVector> out(frame + 0x90);
        Pointer<FVector> a(frame + 0xa0);
        Pointer<FVector> b(frame + 0xb0);
        Pointer<MotionKeyList> next = motionKeyList;
        int key = motionState->key;
        Pointer<MotionKey> keys(nullptr);
        int keyCount = motionKeyList->keyCount;
        int frame3 = keyCount;
        while (turn(int(keys.address) < frame3))
        {
            int n = (int(keys.address + frame3)) >> 1;
            if (uint32_t(key) >= Pointer<MotionKey>(next->keys + n * 32)->frame)
                keys = Pointer<MotionKey>(n + 1);
            else
                frame3 = n;
        }
        int n = keys.address - 1;
        int nextKey = motionState->nextKey;
        int n2;
        Float t;
        if (nextKey == key + 1)
        {
            n2 = n + 1;
            Pointer<MotionKey> keys2(next->keys);
            frame3 = keys2[n2].frame;
            int frame4 = keys2[n].frame;
            if (frame3 ^ (frame4 + 1))
            {
                Float time = motionState->time;
                Float f;
                if (frame4 >= 0)
                    f = Float(frame4);
                else
                {
                    Float f2 = Float(int((uint32_t(frame4) >> 1) | (frame4 & 1)));
                    f = f2 + f2;
                }
                Float f2 = time - f;
                Float f3;
                if (frame3 >= 0)
                    f3 = Float(frame3);
                else
                {
                    Float f4 = Float(int((uint32_t(frame3) >> 1) | (frame3 & 1)));
                    f3 = f4 + f4;
                }
                Float f4;
                if (frame4 >= 0)
                    f4 = Float(frame4);
                else
                {
                    Float f5 = Float(int((uint32_t(frame4) >> 1) | (frame4 & 1)));
                    f4 = f5 + f5;
                }
                t = f2 / (f3 - f4);
            }
            else
                t = motionState->blend;
        }
        else
        {
            keys = Pointer<MotionKey>(next->keys);
            if (nextKey == keys[nextKey - 1].frame)
                n2 = nextKey - 1;
            else
            {
                int n3 = 0;
                while (turn(n3 < keyCount))
                {
                    frame3 = (n3 + keyCount) >> 1;
                    if (uint32_t(nextKey) >= keys[frame3].frame)
                        n3 = frame3 + 1;
                    else
                        keyCount = frame3;
                }
                n2 = n3 - 1;
            }
            t = motionState->blend;
        }
        if (t >= 0.0f && t <= 1.0f)
        {
            int keyCount2 = next->keyCount;
            if (uint32_t(n) < uint32_t(keyCount2) && uint32_t(n2) < uint32_t(keyCount2))
            {
                int frame4 = next->frame;
                switch (int(next->kind))
                {
                case 0:
                    sceVu0CopyVector(a, next->keys + (n << 5) + 16);
                    sceVu0CopyVector(b, next->keys + (n2 << 5) + 16);
                    if (t > 0.0001f && t < 0.9999f)
                    {
                        QuatSlerp(a, b, t, out);
                        CFrame_SetTransMatrix2(frame2.address + frame4 * 624, out);
                    }
                    else
                    {
                        a->x = -a->x;
                        b->x = -b->x;
                        if (t <= 0.0001f)
                            CFrame_SetTransMatrix2(frame2.address + frame4 * 624, a);
                        if (t >= 0.9999f)
                            CFrame_SetTransMatrix2(frame2.address + frame4 * 624, b);
                    }
                    break;
                case 1:
                    if (t > 0.0001f && t < 0.9999f)
                    {
                        int keys2 = next->keys;
                        sceVu0InterVectorXYZ(worldPosition, keys2 + (n2 << 5) + 16, keys2 + (n << 5) + 16, t);
                    }
                    else
                    {
                        if (t <= 0.0001f)
                            sceVu0CopyVectorXYZ(worldPosition, next->keys + (n << 5) + 16);
                        if (t >= 0.9999f)
                            sceVu0CopyVectorXYZ(worldPosition, next->keys + (n2 << 5) + 16);
                    }
                    CFrame_SetScale2(frame2.address + frame4 * 624, worldPosition->x, worldPosition->y, worldPosition->z);
                    break;
                case 2:
                    if (t > 0.0001f && t < 0.9999f)
                    {
                        int keys2 = next->keys;
                        sceVu0InterVectorXYZ(worldPosition, keys2 + (n2 << 5) + 16, keys2 + (n << 5) + 16, t);
                    }
                    else
                    {
                        if (t <= 0.0001f)
                            sceVu0CopyVectorXYZ(worldPosition, next->keys + (n << 5) + 16);
                        if (t >= 0.9999f)
                            sceVu0CopyVectorXYZ(worldPosition, next->keys + (n2 << 5) + 16);
                    }
                    Pointer<CFrameVu1>(frame2.address + frame4 * 624)->frame.motionPosX = worldPosition->x;
                    Pointer<CFrameVu1>(frame2.address + frame4 * 624)->frame.motionPosY = worldPosition->y;
                    Pointer<CFrameVu1>(frame2.address + frame4 * 624)->frame.motionPosZ = worldPosition->z;
                    Pointer<CFrameVu1>(frame2.address + frame4 * 624)->frame.matrixValid = 0;
                    break;
                case 12:
                {
                    Pointer<CVisualVu1> visual = CFrameVu1_GetVisual(frame2.address + frame4 * 624);
                    Pointer<int> mDTDataAddress(visual->vtable->getMDTDataAddress(visual));
                    int n3 = mDTDataAddress.address + mDTDataAddress[4];
                    Pointer<CFrameVu1>(frame2.address + frame4 * 624)->frame.attr.visualDirty = 1;
                    int frame5 = next->frame;
                    if (t > 0.0001f && t < 0.9999f)
                    {
                        while (turn(frame5 == next->frame))
                        {
                            int parentFrame = next->parentFrame - 1;
                            int keys2 = next->keys;
                            sceVu0InterVectorXYZ(worldPosition, keys2 + (n2 << 5) + 16, keys2 + (n << 5) + 16, t);
                            sceVu0CopyVectorXYZ(n3 + (parentFrame << 4), worldPosition);
                            next = next->next;
                            if (!next)
                                return 0;
                        }
                    }
                    else
                    {
                        if (t <= 0.0001f)
                        {
                            while (turn(frame5 == next->frame))
                            {
                                sceVu0CopyVectorXYZ(n3 + ((next->parentFrame - 1) << 4), next->keys + (n << 5) + 16);
                                next = next->next;
                                if (!next)
                                    return 0;
                            }
                        }
                        if (t >= 0.9999f)
                        {
                            while (turn(frame5 == next->frame))
                            {
                                sceVu0CopyVectorXYZ(n3 + ((next->parentFrame - 1) << 4), next->keys + (n2 << 5) + 16);
                                next = next->next;
                                if (!next)
                                    return 0;
                            }
                        }
                    }
                    return next.address;
                }
                case 30:
                    if (motionState->camera)
                    {
                        int keys2 = next->keys;
                        sceVu0InterVectorXYZ(worldPosition, keys2 + (n2 << 5) + 16, keys2 + (n << 5) + 16, t);
                        CFrame_GetWorldPosition(frame2, worldPosition, worldPosition);
                        CCamera_SetPos2(motionState->camera, 0, worldPosition->x, worldPosition->y, worldPosition->z);
                    }
                    break;
                case 31:
                    if (motionState->camera)
                    {
                        int keys2 = next->keys;
                        sceVu0InterVectorXYZ(worldPosition, keys2 + (n2 << 5) + 16, keys2 + (n << 5) + 16, t);
                        CFrame_GetWorldPosition(frame2, worldPosition, worldPosition);
                        CCamera_SetRef3(motionState->camera, 0, worldPosition->x, worldPosition->y, worldPosition->z);
                    }
                    break;
                case 32:
                {
                    Pointer<CCamera> camera2 = motionState->camera;
                    if (camera2)
                    {
                        Pointer<Float> keys2(next->keys);
                        CCamera_SetRoll(camera2, -(3.1415927f * (((1.0f - t) * keys2[n * 8 + 4] + t * keys2[n2 * 8 + 4]) / 180.0f)));
                    }
                    break;
                }
                case 33:
                    if (motionState->camera)
                    {
                        Pointer<Float> keys2(next->keys);
                        MGSetProjection(0.5f * (480.0f * (1.0f / tanf(3.1415927f * (0.5f * ((1.0f - t) * keys2[n * 8 + 4] + t * keys2[n2 * 8 + 4]) / 180.0f)))));
                    }
                    break;
                case 40:
                {
                    Pointer<CVisualVu1> visual = CFrameVu1_GetVisual(frame2.address + frame4 * 624);
                    Pointer<int> mDTDataAddress(visual->vtable->getMDTDataAddress(visual));
                    Pointer<MotionKey> keys2(next->keys);
                    *Pointer<uint32_t>(next->parentFrame * 96 + (mDTDataAddress.address + mDTDataAddress[14]) + 12) = (1.0f - ((1.0f - t) * keys2->value[n * 8] + t * keys2->value[n2 * 8])).bits;
                    Pointer<CFrameVu1>(frame2.address + frame4 * 624)->frame.attr.visualDirty = 2;
                    break;
                }
                case 41:
                {
                    Pointer<CVisualVu1> visual = CFrameVu1_GetVisual(frame2.address + frame4 * 624);
                    Pointer<int> mDTDataAddress(visual->vtable->getMDTDataAddress(visual));
                    int keys2 = next->keys;
                    int parentFrame = next->parentFrame;
                    sceVu0InterVectorXYZ(mDTDataAddress.address + mDTDataAddress[14] + parentFrame * 96, keys2 + (n2 << 5) + 16, keys2 + (n << 5) + 16, t);
                    Pointer<CFrameVu1>(frame2.address + frame4 * 624)->frame.attr.visualDirty = 2;
                    break;
                }
                case 50:
                    if (Pointer<MotionKey>(n * 32 + next->keys)->value[0] < 1.0f)
                        Pointer<CFrameVu1>(frame2.address + frame4 * 624)->frame.attr.drawFlags = 0;
                    else
                        Pointer<CFrameVu1>(frame2.address + frame4 * 624)->frame.attr.drawFlags = 3;
                    break;
                case 51:
                    if (Pointer<MotionKey>(n * 32 + next->keys)->value[0] < 1.0f)
                        Pointer<CFrameVu1>(frame2.address + frame4 * 624)->frame.attr.drawFlags = 2;
                    else
                        Pointer<CFrameVu1>(frame2.address + frame4 * 624)->frame.attr.drawFlags = 1;
                    break;
                }
            }
        }
        return next->next.address;
    }

    // ezMidiInit(): it calls printf.
    DC_FUNCTION(0x147970, "ezMidiInit__Fv", int, ezMidiInit, ())
    {
        portSite(0x14797c, {}, 2);
        while (portSite(0x147998, {{4, gCd_2}, {5, 0x12346}}, 2) >= 0)
        {
            int i = 10000;
            int n;
            do
            {
                n = i;
                i--;
            } while (turn(n));
            if (ezMidiClient().server)
                return 1;
            loopTurned();
        }
        printf(0x299a20 /* "error: sceSifBindRpc \n" */, 0x12346, 0);
        do
        {
        } while (turn(true));
    }

    // ezMidi(int, int): a leaf (no calls).
    DC_FUNCTION(0x147a00, "ezMidi__Fii", int, ezMidi, (int a0, int bankAIop))
    {
        int n = 0;
        for (int i = 0; turn(i < 2000); i++)
        {
        }
        if (a0 & 32768)
            n = 64;
        if (a0 & 4096)
        {
            portSite(0x147a70, {{4, gCd_2}, {5, a0}, {6, 0}, {7, bankAIop}, {8, 64}, {9, sbuff_2}, {10, n}}, 2);
            return ezMidiBuffer().value;
        }
        ezMidiBuffer().value = bankAIop;
        portSite(0x147ab4, {{4, gCd_2}, {5, a0}, {6, 0}, {7, sbuff_2}, {8, 16}, {9, sbuff_2}, {10, n}}, 2);
        return ezMidiBuffer().value;
    }

    // ezTransToIOP(void *, void *, int): a leaf (no calls).
    DC_FUNCTION(0x147ae0, "ezTransToIOP__FPvPvi", int, ezTransToIOP, (int addr, int packFile, int size))
    {
        ezTransData().data = packFile;
        ezTransData().addr = addr;
        ezTransData().size = size;
        ezTransData().mode = 0;
        portSite(0x147b10);
        if (!portSite(0x147b24, {{4, transData}, {5, 1}}, 2))
            return -1;
        do
        {
        } while (turn(portSite(0x147b48, {}, 2) >= 0));
        return 0;
    }
}
