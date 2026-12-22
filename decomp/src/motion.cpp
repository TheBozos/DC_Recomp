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
    DC_FUNCTION(0x146d70, "LoadHdBd_E__6CSoundFiiii", void, CSound_LoadHdBd_E, (int self, int a1, int a2, int a3, int a4))
    {
        if (midiState().bankEData)
        {
            if (ezMidi(32913, 0))
                ezMidi(33, 0);
            sceSifInitIopHeap();
            sceSifFreeIopHeap(midiState().bankEData);
            midiState().bankEData = 0;
            for (int i = 0; turn(i < midiState().bankECount); i++)
            {
                if (midi_state->bankEIop[i])
                {
                    sceSifInitIopHeap();
                    sceSifFreeIopHeap(midi_state->bankEIop[i]);
                }
            }
            midiState().bankECount = 0;
        }
        gBank().fileOffset = midiState().bankEOffset;
        TransHdBd(a1, a2, a3, a4);
        midiState().bankEData = gBank().bodyAddr;
        ezMidi(36945, g_gBank.address);
        ezMidi(161, 12384);
        ezMidi(177, 0);
    }

    // CSound::LoadHdBd_G(int, int, int, int): it calls ezMidi, sceSifInitIopHeap, sceSifFreeIopHeap, TransHdBd.
    DC_FUNCTION(0x146ef0, "LoadHdBd_G__6CSoundFiiii", void, CSound_LoadHdBd_G, (int self, int a1, int a2, int a3, int a4))
    {
        if (midiState().bankGData)
        {
            ezMidi(42, 0);
            sceSifInitIopHeap();
            sceSifFreeIopHeap(midiState().bankGData);
            midiState().bankGData = 0;
            for (int i = 0; turn(i < midiState().bankGCount); i++)
            {
                if (midi_state->bankGIop[i])
                {
                    sceSifInitIopHeap();
                    sceSifFreeIopHeap(midi_state->bankGIop[i]);
                }
            }
            midiState().bankGCount = 0;
        }
        gBank().fileOffset = midiState().bankIOffset - (a4 + 16);
        midiState().bankGOffset = gBank().fileOffset;
        TransHdBd(a1, a2, a3, a4);
        midiState().bankGData = gBank().bodyAddr;
        ezMidi(36954, g_gBank.address);
        ezMidi(170, 12352);
        ezMidi(186, 0);
    }

    // CSound::LoadHdBd_I(int, int, int, int): it calls ezMidi, sceSifInitIopHeap, sceSifFreeIopHeap, TransHdBd.
    DC_FUNCTION(0x147070, "LoadHdBd_I__6CSoundFiiii", void, CSound_LoadHdBd_I, (int self, int a1, int a2, int a3, int a4))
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
            for (int i = 0; turn(i < midiState().bankICount); i++)
            {
                if (midi_state->bankIIop[i])
                {
                    sceSifInitIopHeap();
                    sceSifFreeIopHeap(midi_state->bankIIop[i]);
                }
            }
            midiState().bankICount = 0;
            for (int i = 0; turn(i < midiState().bankGCount); i++)
            {
                if (midi_state->bankGIop[i])
                {
                    sceSifInitIopHeap();
                    sceSifFreeIopHeap(midi_state->bankGIop[i]);
                }
            }
            midiState().bankGCount = 0;
        }
        gBank().fileOffset = midiState().bankIOffset - (a4 + 16);
        TransHdBd(a1, a2, a3, a4);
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
    DC_FUNCTION(0x1472e0, "LoadHdBd_M__6CSoundFiiii", void, CSound_LoadHdBd_M, (int self, int a1, int a2, int a3, int a4))
    {
        if (midiState().bankMData)
        {
            ezMidi(45, 0);
            sceSifInitIopHeap();
            sceSifFreeIopHeap(midiState().bankMData);
            midiState().bankMData = 0;
            for (int i = 0; turn(i < midiState().bankMCount); i++)
            {
                if (midi_state->bankMIop[i])
                {
                    sceSifInitIopHeap();
                    sceSifFreeIopHeap(midi_state->bankMIop[i]);
                }
            }
            midiState().bankMCount = 0;
        }
        gBank().fileOffset = midiState().bankMOffset;
        TransHdBd(a1, a2, a3, a4);
        midiState().bankMData = gBank().bodyAddr;
        ezMidi(36957, g_gBank.address);
        ezMidi(173, 12416);
        ezMidi(189, 0);
    }

    // CSound::LoadHdBd_Q(int, int, int, int): it calls ezMidi, sceSifInitIopHeap, sceSifFreeIopHeap, TransHdBd.
    DC_FUNCTION(0x147450, "LoadHdBd_Q__6CSoundFiiii", void, CSound_LoadHdBd_Q, (int self, int a1, int a2, int a3, int a4))
    {
        if (midiState().bankQData)
        {
            ezMidi(44, 0);
            sceSifInitIopHeap();
            sceSifFreeIopHeap(midiState().bankQData);
            midiState().bankQData = 0;
            for (int i = 0; turn(i < midiState().bankQCount); i++)
            {
                if (midi_state->bankQIop[i])
                {
                    sceSifInitIopHeap();
                    sceSifFreeIopHeap(midi_state->bankQIop[i]);
                }
            }
            midiState().bankQCount = 0;
        }
        gBank().fileOffset = midiState().bankQOffset;
        TransHdBd(a1, a2, a3, a4);
        midiState().bankQData = gBank().bodyAddr;
        ezMidi(36956, g_gBank.address);
        ezMidi(172, 12432);
        ezMidi(188, 0);
    }

    // CSound::LoadHdBd_S(int, int, int, int): it calls ezMidi, sceSifInitIopHeap, sceSifFreeIopHeap, TransHdBd.
    DC_FUNCTION(0x1475c0, "LoadHdBd_S__6CSoundFiiii", void, CSound_LoadHdBd_S, (int self, int a1, int a2, int a3, int a4))
    {
        if (midiState().bankSData)
        {
            ezMidi(43, 0);
            sceSifInitIopHeap();
            sceSifFreeIopHeap(midiState().bankSData);
            midiState().bankSData = 0;
            for (int i = 0; turn(i < midiState().bankSCount); i++)
            {
                if (midi_state->bankSIop[i])
                {
                    sceSifInitIopHeap();
                    sceSifFreeIopHeap(midi_state->bankSIop[i]);
                }
            }
            midiState().bankSCount = 0;
        }
        gBank().fileOffset = midiState().bankSOffset;
        TransHdBd(a1, a2, a3, a4);
        midiState().bankSData = gBank().bodyAddr;
        ezMidi(36955, g_gBank.address);
        ezMidi(171, 12432);
        ezMidi(187, 0);
    }

    // CSound::LoadSeq_A(int, int): it calls sceSifInitIopHeap, sceSifAllocIopHeap, printf, ezTransToIOP.
    DC_FUNCTION(0x147730, "LoadSeq_A__6CSoundFii", void, CSound_LoadSeq_A, (int self, int a1, int a2))
    {
        sceSifInitIopHeap();
        int sceSifAllocIopHeap2 = sceSifAllocIopHeap(64000);
        if (!sceSifAllocIopHeap2)
        {
            printf(int(0x299750 /* "AllocIopHeap Err\n" */));
            return;
        }
        printf(int(0x299790 /* "AllocIopHeap %d \n" */), sceSifAllocIopHeap2);
        ezTransToIOP(sceSifAllocIopHeap2, a1, a2);
        midi_state->bankAIop[midiState().bankACount] = sceSifAllocIopHeap2;
    }

    // CSound::LoadSeq_E(int, int): it calls sceSifInitIopHeap, sceSifAllocIopHeap, printf, ezTransToIOP.
    DC_FUNCTION(0x1477f0, "LoadSeq_E__6CSoundFii", void, CSound_LoadSeq_E, (int self, int a1, int a2))
    {
        sceSifInitIopHeap();
        int sceSifAllocIopHeap2 = sceSifAllocIopHeap(64000);
        if (!sceSifAllocIopHeap2)
        {
            printf(int(0x299750 /* "AllocIopHeap Err\n" */));
            return;
        }
        printf(int(0x299790 /* "AllocIopHeap %d \n" */), sceSifAllocIopHeap2);
        ezTransToIOP(sceSifAllocIopHeap2, a1, a2);
        midi_state->bankEIop[midiState().bankECount] = sceSifAllocIopHeap2;
    }

    // CSound::LoadSeq_I(int, int): it calls sceSifInitIopHeap, sceSifAllocIopHeap, printf, ezTransToIOP.
    DC_FUNCTION(0x1478b0, "LoadSeq_I__6CSoundFii", void, CSound_LoadSeq_I, (int self, int a1, int a2))
    {
        sceSifInitIopHeap();
        int sceSifAllocIopHeap2 = sceSifAllocIopHeap(64000);
        if (!sceSifAllocIopHeap2)
        {
            printf(int(0x299750 /* "AllocIopHeap Err\n" */));
            return;
        }
        printf(int(0x299790 /* "AllocIopHeap %d \n" */), sceSifAllocIopHeap2);
        ezTransToIOP(sceSifAllocIopHeap2, a1, a2);
        midi_state->bankIIop[midiState().bankICount] = sceSifAllocIopHeap2;
    }

    // MotionProc(CFrame *, MOTION_STATE *, Mot_List *): it calls sceVu0CopyVector, QuatSlerp, CFrame::SetTransMatrix,
    // sceVu0InterVectorXYZ, sceVu0CopyVectorXYZ, CFrame::SetScale, CFrameVu1::GetVisual, CFrame::GetWorldPosition and
    // others.
    DC_FUNCTION(0x147d20, "MotionProc__FP6CFrameP12MOTION_STATEP8Mot_List", int, MotionProc, (Pointer<CFrameVu1> a0, Pointer<MotionState> a1, Pointer<MotionKeyList> a2))
    {
        Frame<0xc0> frame;
        Pointer<FVector> vector(frame + 0x80);
        Pointer<FVector> vector2(frame + 0xa0);
        Pointer<FVector> vector3(frame + 0xb0);
        Pointer<MotionKeyList> next = a2;
        int key = a1->key;
        Pointer<MotionKey> keys(nullptr);
        int keyCount = a2->keyCount;
        int frame2 = keyCount;
        while (turn(int(keys.address) < frame2))
        {
            int n = (int(keys.address + frame2)) >> 1;
            if (uint32_t(key) >= Pointer<MotionKey>(next->keys + n * 32)->frame)
                keys = Pointer<MotionKey>(n + 1);
            else
                frame2 = n;
        }
        int n = keys.address - 1;
        int nextKey = a1->nextKey;
        int n2;
        Float blend;
        if (nextKey == key + 1)
        {
            n2 = n + 1;
            Pointer<MotionKey> keys2(next->keys);
            frame2 = keys2[n2].frame;
            int frame3 = keys2[n].frame;
            if (frame2 ^ (frame3 + 1))
            {
                Float time = a1->time;
                Float f2;
                if (frame3 >= 0)
                    f2 = Float(frame3);
                else
                {
                    Float f3 = Float(int((uint32_t(frame3) >> 1) | (frame3 & 1)));
                    f2 = f3 + f3;
                }
                Float f3 = time - f2;
                Float f4;
                if (frame2 >= 0)
                    f4 = Float(frame2);
                else
                {
                    Float f5 = Float(int((uint32_t(frame2) >> 1) | (frame2 & 1)));
                    f4 = f5 + f5;
                }
                Float f5;
                if (frame3 >= 0)
                    f5 = Float(frame3);
                else
                {
                    Float f6 = Float(int((uint32_t(frame3) >> 1) | (frame3 & 1)));
                    f5 = f6 + f6;
                }
                blend = f3 / (f4 - f5);
            }
            else
                blend = a1->blend;
        }
        else
        {
            keys = Pointer<MotionKey>(next->keys);
            if (nextKey == *Pointer<uint32_t>(nextKey * 32 + keys.address - 32))
                n2 = nextKey - 1;
            else
            {
                int n3 = 0;
                while (turn(n3 < keyCount))
                {
                    frame2 = (n3 + keyCount) >> 1;
                    if (uint32_t(nextKey) >= keys[frame2].frame)
                        n3 = frame2 + 1;
                    else
                        keyCount = frame2;
                }
                n2 = n3 - 1;
            }
            blend = a1->blend;
        }
        if (blend >= 0.0f && blend <= 1.0f)
        {
            int keyCount2 = next->keyCount;
            if (uint32_t(n) < uint32_t(keyCount2) && uint32_t(n2) < uint32_t(keyCount2))
            {
                int frame3 = next->frame;
                int kind = next->kind;
                if (kind == 51)
                {
                    if (Pointer<MotionKey>(n * 32 + next->keys)->value[0] < 1.0f)
                        a0[frame3].frame.attr.drawFlags = 2;
                    else
                        a0[frame3].frame.attr.drawFlags = 1;
                }
                else if (kind == 50)
                {
                    if (Pointer<MotionKey>(n * 32 + next->keys)->value[0] < 1.0f)
                        a0[frame3].frame.attr.drawFlags = 0;
                    else
                        a0[frame3].frame.attr.drawFlags = 3;
                }
                else if (kind == 33)
                {
                    if (a1->camera)
                    {
                        int n3 = next->keys + 16;
                        MGSetProjection(0.5f * (480.0f * (1.0f / tanf(3.1415927f * (0.5f * ((1.0f - blend) * asFloat(*Pointer<uint32_t>(n3 + n * 32)) + blend * asFloat(*Pointer<uint32_t>(n3 + n2 * 32))) / 180.0f)))));
                    }
                }
                else if (kind == 32)
                {
                    int camera2 = a1->camera.address;
                    if (camera2)
                    {
                        int n3 = next->keys + 16;
                        CCamera_SetRoll(camera2, -(3.1415927f * (((1.0f - blend) * asFloat(*Pointer<uint32_t>(n3 + n * 32)) + blend * asFloat(*Pointer<uint32_t>(n3 + n2 * 32))) / 180.0f)));
                    }
                }
                else if (kind == 41)
                {
                    Pointer<CVisualVu1> visual(CFrameVu1_GetVisual(a0.address + frame3 * 624));
                    int n3 = callAt<int>(visual->vtable->getMDTDataAddress, int(visual.address), frame2, nextKey, int(keys.address), key);
                    int keys2 = next->keys;
                    int parentFrame = next->parentFrame;
                    sceVu0InterVectorXYZ(n3 + *Pointer<uint32_t>(n3 + 56) + parentFrame * 96, keys2 + (n2 << 5) + 16, keys2 + (n << 5) + 16, blend);
                    a0[frame3].frame.attr.visualDirty = 2;
                }
                else if (kind == 40)
                {
                    Pointer<CVisualVu1> visual(CFrameVu1_GetVisual(a0.address + frame3 * 624));
                    int n3 = callAt<int>(visual->vtable->getMDTDataAddress, int(visual.address), frame2, nextKey, int(keys.address), key);
                    int n4 = next->keys + 16;
                    *Pointer<uint32_t>(next->parentFrame * 96 + (n3 + *Pointer<uint32_t>(n3 + 56)) + 12) = (1.0f - ((1.0f - blend) * Member(MotionKey, value[0], uint32_t(n4 + n * 32)) + blend * Member(MotionKey, value[0], uint32_t(n4 + n2 * 32)))).bits;
                    a0[frame3].frame.attr.visualDirty = 2;
                }
                else if (kind == 31)
                {
                    if (a1->camera)
                    {
                        int keys2 = next->keys;
                        sceVu0InterVectorXYZ(vector.address, keys2 + (n2 << 5) + 16, keys2 + (n << 5) + 16, blend);
                        CFrame_GetWorldPosition(a0, vector, vector);
                        CCamera_SetRef3(a1->camera, 0, vector->x, vector->y, vector->z);
                    }
                }
                else if (kind != 30)
                {
                    if (kind == 12)
                    {
                        Pointer<CVisualVu1> visual(CFrameVu1_GetVisual(a0.address + frame3 * 624));
                        int n3 = callAt<int>(visual->vtable->getMDTDataAddress, int(visual.address), frame2, nextKey, int(keys.address), key);
                        int n4 = n3 + *Pointer<uint32_t>(n3 + 16);
                        a0[frame3].frame.attr.visualDirty = 1;
                        int frame4 = next->frame;
                        if (blend > 0.0001f && blend < 0.9999f)
                        {
                            while (turn(frame4 == next->frame))
                            {
                                int n5 = next->parentFrame - 1;
                                int keys2 = next->keys;
                                sceVu0InterVectorXYZ(vector.address, keys2 + (n2 << 5) + 16, keys2 + (n << 5) + 16, blend);
                                sceVu0CopyVectorXYZ(n4 + (n5 << 4), vector.address);
                                next = next->next;
                                if (!next)
                                    return 0;
                            }
                        }
                        else
                        {
                            if (blend <= 0.0001f)
                            {
                                while (turn(frame4 == next->frame))
                                {
                                    sceVu0CopyVectorXYZ(n4 + ((next->parentFrame - 1) << 4), next->keys + (n << 5) + 16);
                                    next = next->next;
                                    if (!next)
                                        return 0;
                                }
                            }
                            if (blend >= 0.9999f)
                            {
                                while (turn(frame4 == next->frame))
                                {
                                    sceVu0CopyVectorXYZ(n4 + ((next->parentFrame - 1) << 4), next->keys + (n2 << 5) + 16);
                                    next = next->next;
                                    if (!next)
                                        return 0;
                                }
                            }
                        }
                        return next.address;
                    }
                    if (kind != 2)
                    {
                        if (kind != 1)
                        {
                            if (!kind)
                            {
                                sceVu0CopyVector(vector2.address, next->keys + (n << 5) + 16);
                                sceVu0CopyVector(vector3.address, next->keys + (n2 << 5) + 16);
                                if (blend > 0.0001f && blend < 0.9999f)
                                {
                                    QuatSlerp(vector2, vector3, blend, frame + 0x90);
                                    CFrame_SetTransMatrix2(a0.address + frame3 * 624, frame + 0x90);
                                }
                                else
                                {
                                    vector2->x = -vector2->x;
                                    vector3->x = -vector3->x;
                                    if (blend <= 0.0001f)
                                        CFrame_SetTransMatrix2(a0.address + frame3 * 624, vector2);
                                    if (blend >= 0.9999f)
                                        CFrame_SetTransMatrix2(a0.address + frame3 * 624, vector3);
                                }
                            }
                        }
                        else
                        {
                            if (blend > 0.0001f && blend < 0.9999f)
                            {
                                int keys2 = next->keys;
                                sceVu0InterVectorXYZ(vector.address, keys2 + (n2 << 5) + 16, keys2 + (n << 5) + 16, blend);
                            }
                            else
                            {
                                if (blend <= 0.0001f)
                                    sceVu0CopyVectorXYZ(vector.address, next->keys + (n << 5) + 16);
                                if (blend >= 0.9999f)
                                    sceVu0CopyVectorXYZ(vector.address, next->keys + (n2 << 5) + 16);
                            }
                            CFrame_SetScale2(a0.address + frame3 * 624, vector->x, vector->y, vector->z);
                        }
                    }
                    else
                    {
                        if (blend > 0.0001f && blend < 0.9999f)
                        {
                            int keys2 = next->keys;
                            sceVu0InterVectorXYZ(vector.address, keys2 + (n2 << 5) + 16, keys2 + (n << 5) + 16, blend);
                        }
                        else
                        {
                            if (blend <= 0.0001f)
                                sceVu0CopyVectorXYZ(vector.address, next->keys + (n << 5) + 16);
                            if (blend >= 0.9999f)
                                sceVu0CopyVectorXYZ(vector.address, next->keys + (n2 << 5) + 16);
                        }
                        a0[frame3].frame.motionPosX = vector->x;
                        a0[frame3].frame.motionPosY = vector->y;
                        a0[frame3].frame.motionPosZ = vector->z;
                        a0[frame3].frame.matrixValid = 0;
                    }
                }
                else if (a1->camera)
                {
                    int keys2 = next->keys;
                    sceVu0InterVectorXYZ(vector.address, keys2 + (n2 << 5) + 16, keys2 + (n << 5) + 16, blend);
                    CFrame_GetWorldPosition(a0, vector, vector);
                    CCamera_SetPos2(a1->camera, 0, vector->x, vector->y, vector->z);
                }
            }
        }
        return next->next.address;
    }

    // ezMidiInit(): it calls printf.
    DC_FUNCTION(0x147970, "ezMidiInit__Fv", int, ezMidiInit, ())
    {
        portSite(0x14797c, {}, 2);
        while (portSite(0x147998, {{4, uint32_t(gCd_2.address)}, {5, uint32_t(0x12346)}}, 2) >= 0)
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
        printf(int(0x299a20 /* "error: sceSifBindRpc \n" */), int(0x12346), 0);
        do
        {
        } while (turn(true));
    }

    // ezMidi(int, int): a leaf (no calls).
    DC_FUNCTION(0x147a00, "ezMidi__Fii", int, ezMidi, (int a0, int a1))
    {
        int n = 0;
        for (int i = 0; turn(i < 2000); i++)
        {
        }
        if (a0 & 32768)
            n = 64;
        if (a0 & 4096)
        {
            portSite(0x147a70, {{4, uint32_t(gCd_2.address)}, {5, uint32_t(a0)}, {6, 0}, {7, uint32_t(a1)}, {8, 64}, {9, uint32_t(sbuff_2.address)}, {10, uint32_t(n)}}, 2);
            return ezMidiBuffer().value;
        }
        ezMidiBuffer().value = a1;
        portSite(0x147ab4, {{4, uint32_t(gCd_2.address)}, {5, uint32_t(a0)}, {6, 0}, {7, uint32_t(sbuff_2.address)}, {8, 16}, {9, uint32_t(sbuff_2.address)}, {10, uint32_t(n)}}, 2);
        return ezMidiBuffer().value;
    }

    // ezTransToIOP(void *, void *, int): a leaf (no calls).
    DC_FUNCTION(0x147ae0, "ezTransToIOP__FPvPvi", int, ezTransToIOP, (int a0, int a1, int a2))
    {
        ezTransData().data = a1;
        ezTransData().addr = a0;
        ezTransData().size = a2;
        ezTransData().mode = 0;
        portSite(0x147b10);
        if (!portSite(0x147b24, {{4, uint32_t(transData.address)}, {5, 1}}, 2))
            return -1;
        do
        {
        } while (turn(portSite(0x147b48, {}, 2) >= 0));
        return 0;
    }
}
