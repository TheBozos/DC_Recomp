// Motion: the quaternion blend the animation code runs for every bone, every frame.
#include "dc/decomp/ps2float.h"
#include "dc/decomp/functions.h"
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
    DC_FUNCTION(0x146d70, "LoadHdBd_E__6CSoundFiiii", void, CSound_LoadHdBd_E, (int self, int a1, int a2, int a3, int a4))
    {
        if (midiState().bankEData)
        {
            if (ezMidi(32913, 0))
                ezMidi(33, 0);
            sceSifInitIopHeap();
            sceSifFreeIopHeap(midiState().bankEData);
            midiState().bankEData = 0;
            for (int i = 0; turn(i < int(midiState().bankECount)); i++)
            {
                int n = (i << 2) + 0x1ce8348;
                if (Element(MidiState, bankEIop, uint32_t(n)))
                {
                    sceSifInitIopHeap();
                    sceSifFreeIopHeap(Element(MidiState, bankEIop, uint32_t(n)));
                }
            }
            midiState().bankECount = 0;
        }
        gBank().fileOffset = midiState().bankEOffset;
        TransHdBd(a1, a2, a3, a4);
        midiState().bankEData = gBank().bodyAddr;
        ezMidi(36945, 0x1ce8200);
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
            for (int i = 0; turn(i < int(midiState().bankGCount)); i++)
            {
                int n = (i << 2) + 0x1ce83c8;
                if (Element(MidiState, bankGIop, uint32_t(n)))
                {
                    sceSifInitIopHeap();
                    sceSifFreeIopHeap(Element(MidiState, bankGIop, uint32_t(n)));
                }
            }
            midiState().bankGCount = 0;
        }
        gBank().fileOffset = midiState().bankIOffset - (a4 + 16);
        midiState().bankGOffset = gBank().fileOffset;
        TransHdBd(a1, a2, a3, a4);
        midiState().bankGData = gBank().bodyAddr;
        ezMidi(36954, 0x1ce8200);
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
            for (int i = 0; turn(i < int(midiState().bankICount)); i++)
            {
                int n = (i << 2) + 0x1ce8448;
                if (Element(MidiState, bankIIop, uint32_t(n)))
                {
                    sceSifInitIopHeap();
                    sceSifFreeIopHeap(Element(MidiState, bankIIop, uint32_t(n)));
                }
            }
            midiState().bankICount = 0;
            for (int i2 = 0; turn(i2 < int(midiState().bankGCount)); i2++)
            {
                int n2 = (i2 << 2) + 0x1ce83c8;
                if (Element(MidiState, bankGIop, uint32_t(n2)))
                {
                    sceSifInitIopHeap();
                    sceSifFreeIopHeap(Element(MidiState, bankGIop, uint32_t(n2)));
                }
            }
            midiState().bankGCount = 0;
        }
        gBank().fileOffset = midiState().bankIOffset - (a4 + 16);
        TransHdBd(a1, a2, a3, a4);
        midiState().bankIOffset = gBank().fileOffset;
        midiState().bankIData = gBank().bodyAddr;
        ezMidi(36946, 0x1ce8200);
        ezMidi(162, 12368);
        ezMidi(178, 0);
        ezMidi(36958, 0x1ce8200);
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
            for (int i = 0; turn(i < int(midiState().bankMCount)); i++)
            {
                int n = (i << 2) + 0x1ce84c8;
                if (Element(MidiState, bankMIop, uint32_t(n)))
                {
                    sceSifInitIopHeap();
                    sceSifFreeIopHeap(Element(MidiState, bankMIop, uint32_t(n)));
                }
            }
            midiState().bankMCount = 0;
        }
        gBank().fileOffset = midiState().bankMOffset;
        TransHdBd(a1, a2, a3, a4);
        midiState().bankMData = gBank().bodyAddr;
        ezMidi(36957, 0x1ce8200);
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
            for (int i = 0; turn(i < int(midiState().bankQCount)); i++)
            {
                int n = (i << 2) + 0x1ce8548;
                if (Element(MidiState, bankQIop, uint32_t(n)))
                {
                    sceSifInitIopHeap();
                    sceSifFreeIopHeap(Element(MidiState, bankQIop, uint32_t(n)));
                }
            }
            midiState().bankQCount = 0;
        }
        gBank().fileOffset = midiState().bankQOffset;
        TransHdBd(a1, a2, a3, a4);
        midiState().bankQData = gBank().bodyAddr;
        ezMidi(36956, 0x1ce8200);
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
            for (int i = 0; turn(i < int(midiState().bankSCount)); i++)
            {
                int n = (i << 2) + 0x1ce85c8;
                if (Element(MidiState, bankSIop, uint32_t(n)))
                {
                    sceSifInitIopHeap();
                    sceSifFreeIopHeap(Element(MidiState, bankSIop, uint32_t(n)));
                }
            }
            midiState().bankSCount = 0;
        }
        gBank().fileOffset = midiState().bankSOffset;
        TransHdBd(a1, a2, a3, a4);
        midiState().bankSData = gBank().bodyAddr;
        ezMidi(36955, 0x1ce8200);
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
            printf(int(0x299750));
            return;
        }
        printf(int(0x299790), sceSifAllocIopHeap2);
        ezTransToIOP(sceSifAllocIopHeap2, a1, a2);
        Element(MidiState, bankAIop, uint32_t((midiState().bankACount << 2) + 0x1ce8248)) = sceSifAllocIopHeap2;
    }

    // CSound::LoadSeq_E(int, int): it calls sceSifInitIopHeap, sceSifAllocIopHeap, printf, ezTransToIOP.
    DC_FUNCTION(0x1477f0, "LoadSeq_E__6CSoundFii", void, CSound_LoadSeq_E, (int self, int a1, int a2))
    {
        sceSifInitIopHeap();
        int sceSifAllocIopHeap2 = sceSifAllocIopHeap(64000);
        if (!sceSifAllocIopHeap2)
        {
            printf(int(0x299750));
            return;
        }
        printf(int(0x299790), sceSifAllocIopHeap2);
        ezTransToIOP(sceSifAllocIopHeap2, a1, a2);
        Element(MidiState, bankEIop, uint32_t((midiState().bankECount << 2) + 0x1ce8348)) = sceSifAllocIopHeap2;
    }

    // CSound::LoadSeq_I(int, int): it calls sceSifInitIopHeap, sceSifAllocIopHeap, printf, ezTransToIOP.
    DC_FUNCTION(0x1478b0, "LoadSeq_I__6CSoundFii", void, CSound_LoadSeq_I, (int self, int a1, int a2))
    {
        sceSifInitIopHeap();
        int sceSifAllocIopHeap2 = sceSifAllocIopHeap(64000);
        if (!sceSifAllocIopHeap2)
        {
            printf(int(0x299750));
            return;
        }
        printf(int(0x299790), sceSifAllocIopHeap2);
        ezTransToIOP(sceSifAllocIopHeap2, a1, a2);
        Element(MidiState, bankIIop, uint32_t((midiState().bankICount << 2) + 0x1ce8448)) = sceSifAllocIopHeap2;
    }

    // MotionProc(CFrame *, MOTION_STATE *, Mot_List *): it calls sceVu0CopyVector, QuatSlerp, CFrame::SetTransMatrix,
    // sceVu0InterVectorXYZ, sceVu0CopyVectorXYZ, CFrame::SetScale, CFrameVu1::GetVisual, CFrame::GetWorldPosition and
    // others.
    DC_FUNCTION(0x147d20, "MotionProc__FP6CFrameP12MOTION_STATEP8Mot_List", int, MotionProc, (int a0, Pointer<MotionState> a1, Pointer<MotionKeyList> a2))
    {
        Frame<0xc0> frame;
        Pointer<MotionKeyList> next = a2;
        int key = a1->key;
        Pointer<MotionKey> keys(nullptr);
        int keyCount = a2->keyCount;
        int frame2 = keyCount;
        while (turn(int(keys.address) < frame2))
        {
            int n = (int(keys.address + frame2)) >> 1;
            if (uint32_t(key) >= Pointer<MotionKey>(next->keys + (n << 5))->frame)
                keys = Pointer<MotionKey>(n + 1);
            else
                frame2 = n;
        }
        int n2 = keys.address - 1;
        int nextKey = a1->nextKey;
        int n3;
        Float blend;
        if (nextKey == key + 1)
        {
            n3 = n2 + 1;
            Pointer<MotionKey> keys2(next->keys);
            frame2 = keys2[n3].frame;
            int frame3 = keys2[n2].frame;
            if (frame2 ^ (frame3 + 1))
            {
                Float time = asFloat(a1->time);
                Float f;
                if (frame3 >= 0)
                    f = Float(frame3);
                else
                {
                    Float f2 = Float(int((uint32_t(frame3) >> 1) | (frame3 & 1)));
                    f = f2 + f2;
                }
                Float f3 = time - f;
                Float f4;
                if (frame2 >= 0)
                    f4 = Float(frame2);
                else
                {
                    Float f5 = Float(int((uint32_t(frame2) >> 1) | (frame2 & 1)));
                    f4 = f5 + f5;
                }
                Float f6;
                if (frame3 >= 0)
                    f6 = Float(frame3);
                else
                {
                    Float f7 = Float(int((uint32_t(frame3) >> 1) | (frame3 & 1)));
                    f6 = f7 + f7;
                }
                blend = f3 / (f4 - f6);
            }
            else
                blend = asFloat(a1->blend);
        }
        else
        {
            keys = Pointer<MotionKey>(next->keys);
            if (nextKey == *Pointer<uint32_t>((nextKey << 5) + keys.address - 32))
                n3 = nextKey - 1;
            else
            {
                int n4 = 0;
                while (turn(n4 < keyCount))
                {
                    frame2 = (n4 + keyCount) >> 1;
                    if (uint32_t(nextKey) >= keys[frame2].frame)
                        n4 = frame2 + 1;
                    else
                        keyCount = frame2;
                }
                n3 = n4 - 1;
            }
            blend = asFloat(a1->blend);
        }
        if (blend >= 0.0f && blend <= 1.0f)
        {
            int keyCount2 = next->keyCount;
            if (uint32_t(n2) < uint32_t(keyCount2) && uint32_t(n3) < uint32_t(keyCount2))
            {
                int frame4 = next->frame;
                Pointer<CFrameVu1> frameVu1(a0 + frame4 * 624);
                int kind = next->kind;
                if (kind == 51)
                {
                    if (asFloat(Pointer<MotionKey>((n2 << 5) + next->keys)->value[0]) < 1.0f)
                        frameVu1->frame.attr.drawFlags = 2;
                    else
                        frameVu1->frame.attr.drawFlags = 1;
                }
                else if (kind == 50)
                {
                    if (asFloat(Pointer<MotionKey>((n2 << 5) + next->keys)->value[0]) < 1.0f)
                        frameVu1->frame.attr.drawFlags = 0;
                    else
                        frameVu1->frame.attr.drawFlags = 3;
                }
                else if (kind == 33)
                {
                    if (a1->camera)
                    {
                        int n5 = next->keys + 16;
                        MGSetProjection(0.5f * (480.0f * (1.0f / tanf(asFloat(*Pointer<uint32_t>(0x2a18a0)) * (0.5f * ((1.0f - blend) * asFloat(*Pointer<uint32_t>(n5 + (n2 << 5))) + blend * asFloat(*Pointer<uint32_t>(n5 + (n3 << 5)))) / 180.0f)))));
                    }
                }
                else if (kind == 32)
                {
                    int camera = a1->camera;
                    if (camera)
                    {
                        int n6 = next->keys + 16;
                        CCamera_SetRoll(camera, -(asFloat(*Pointer<uint32_t>(0x2a18a0)) * (((1.0f - blend) * asFloat(*Pointer<uint32_t>(n6 + (n2 << 5))) + blend * asFloat(*Pointer<uint32_t>(n6 + (n3 << 5)))) / 180.0f)));
                    }
                }
                else if (kind == 41)
                {
                    Pointer<CVisualVu1> visual(CFrameVu1_GetVisual(frameVu1));
                    int n7 = callAt<int>(Pointer<CVisualVu1Vtbl>(visual->vtable)->getMDTDataAddress, int(visual.address), frame2, nextKey, int(keys.address), key);
                    int keys3 = next->keys;
                    int parentFrame = next->parentFrame;
                    sceVu0InterVectorXYZ(n7 + *Pointer<uint32_t>(n7 + 56) + parentFrame * 96, keys3 + (n3 << 5) + 16, keys3 + (n2 << 5) + 16, blend);
                    frameVu1->frame.attr.visualDirty = 2;
                }
                else if (kind == 40)
                {
                    Pointer<CVisualVu1> visual2(CFrameVu1_GetVisual(frameVu1));
                    int n8 = callAt<int>(Pointer<CVisualVu1Vtbl>(visual2->vtable)->getMDTDataAddress, int(visual2.address), frame2, nextKey, int(keys.address), key);
                    Pointer<MotionKey> motionKey(next->keys + 16);
                    int parentFrame2 = next->parentFrame;
                    *Pointer<uint32_t>(parentFrame2 * 96 + (n8 + *Pointer<uint32_t>(n8 + 56)) + 12) = (1.0f - ((1.0f - blend) * asFloat(motionKey->value[n2 * 8 - 4]) + blend * asFloat(motionKey->value[n3 * 8 - 4]))).bits;
                    frameVu1->frame.attr.visualDirty = 2;
                }
                else if (kind == 31)
                {
                    if (a1->camera)
                    {
                        int keys4 = next->keys;
                        sceVu0InterVectorXYZ(frame + 0x80, keys4 + (n3 << 5) + 16, keys4 + (n2 << 5) + 16, blend);
                        int n9 = frame + 0x80;
                        CFrame_GetWorldPosition(a0, n9, n9);
                        CCamera_SetRef3(a1->camera, 0, asFloat(Pointer<FVector>(frame + 0x80)->x), asFloat(Member(FVector, y, frame + 0x84)), asFloat(Member(FVector, z, frame + 0x88)));
                    }
                }
                else if (kind != 30)
                {
                    if (kind == 12)
                    {
                        Pointer<CVisualVu1> visual3(CFrameVu1_GetVisual(frameVu1));
                        int n10 = callAt<int>(Pointer<CVisualVu1Vtbl>(visual3->vtable)->getMDTDataAddress, int(visual3.address), frame2, nextKey, int(keys.address), key);
                        int n11 = n10 + *Pointer<uint32_t>(n10 + 16);
                        frameVu1->frame.attr.visualDirty = 1;
                        int frame5 = next->frame;
                        if (blend > asFloat(*Pointer<uint32_t>(0x2a1898)) && blend < asFloat(*Pointer<uint32_t>(0x2a189c)))
                        {
                            while (turn(frame5 == next->frame))
                            {
                                int n12 = next->parentFrame - 1;
                                int keys5 = next->keys;
                                sceVu0InterVectorXYZ(frame + 0x80, keys5 + (n3 << 5) + 16, keys5 + (n2 << 5) + 16, blend);
                                sceVu0CopyVectorXYZ(n11 + (n12 << 4), frame + 0x80);
                                next = Pointer<MotionKeyList>(next->next);
                                if (!next)
                                    return 0;
                            }
                        }
                        else
                        {
                            if (blend <= asFloat(*Pointer<uint32_t>(0x2a1898)))
                            {
                                while (turn(frame5 == next->frame))
                                {
                                    sceVu0CopyVectorXYZ(n11 + ((next->parentFrame - 1) << 4), next->keys + (n2 << 5) + 16);
                                    next = Pointer<MotionKeyList>(next->next);
                                    if (!next)
                                        return 0;
                                }
                            }
                            if (blend >= asFloat(*Pointer<uint32_t>(0x2a189c)))
                            {
                                while (turn(frame5 == next->frame))
                                {
                                    sceVu0CopyVectorXYZ(n11 + ((next->parentFrame - 1) << 4), next->keys + (n3 << 5) + 16);
                                    next = Pointer<MotionKeyList>(next->next);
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
                                sceVu0CopyVector(frame + 0xa0, next->keys + (n2 << 5) + 16);
                                sceVu0CopyVector(frame + 0xb0, next->keys + (n3 << 5) + 16);
                                if (blend > asFloat(*Pointer<uint32_t>(0x2a1898)) && blend < asFloat(*Pointer<uint32_t>(0x2a189c)))
                                {
                                    QuatSlerp(frame + 0xa0, frame + 0xb0, blend, frame + 0x90);
                                    CFrame_SetTransMatrix2(frameVu1, frame + 0x90);
                                }
                                else
                                {
                                    Pointer<FVector>(frame + 0xa0)->x = Pointer<FVector>(frame + 0xa0)->x ^ 0x80000000;
                                    Pointer<FVector>(frame + 0xb0)->x = Pointer<FVector>(frame + 0xb0)->x ^ 0x80000000;
                                    if (blend <= asFloat(*Pointer<uint32_t>(0x2a1898)))
                                        CFrame_SetTransMatrix2(frameVu1, frame + 0xa0);
                                    if (blend >= asFloat(*Pointer<uint32_t>(0x2a189c)))
                                        CFrame_SetTransMatrix2(frameVu1, frame + 0xb0);
                                }
                            }
                        }
                        else
                        {
                            if (blend > asFloat(*Pointer<uint32_t>(0x2a1898)) && blend < asFloat(*Pointer<uint32_t>(0x2a189c)))
                            {
                                int keys6 = next->keys;
                                sceVu0InterVectorXYZ(frame + 0x80, keys6 + (n3 << 5) + 16, keys6 + (n2 << 5) + 16, blend);
                            }
                            else
                            {
                                if (blend <= asFloat(*Pointer<uint32_t>(0x2a1898)))
                                    sceVu0CopyVectorXYZ(frame + 0x80, next->keys + (n2 << 5) + 16);
                                if (blend >= asFloat(*Pointer<uint32_t>(0x2a189c)))
                                    sceVu0CopyVectorXYZ(frame + 0x80, next->keys + (n3 << 5) + 16);
                            }
                            CFrame_SetScale2(frameVu1, asFloat(Pointer<FVector>(frame + 0x80)->x), asFloat(Member(FVector, y, frame + 0x84)), asFloat(Member(FVector, z, frame + 0x88)));
                        }
                    }
                    else
                    {
                        if (blend > asFloat(*Pointer<uint32_t>(0x2a1898)) && blend < asFloat(*Pointer<uint32_t>(0x2a189c)))
                        {
                            int keys7 = next->keys;
                            sceVu0InterVectorXYZ(frame + 0x80, keys7 + (n3 << 5) + 16, keys7 + (n2 << 5) + 16, blend);
                        }
                        else
                        {
                            if (blend <= asFloat(*Pointer<uint32_t>(0x2a1898)))
                                sceVu0CopyVectorXYZ(frame + 0x80, next->keys + (n2 << 5) + 16);
                            if (blend >= asFloat(*Pointer<uint32_t>(0x2a189c)))
                                sceVu0CopyVectorXYZ(frame + 0x80, next->keys + (n3 << 5) + 16);
                        }
                        frameVu1->frame.motionPosX = Pointer<FVector>(frame + 0x80)->x;
                        frameVu1->frame.motionPosY = Member(FVector, y, frame + 0x84);
                        frameVu1->frame.motionPosZ = Member(FVector, z, frame + 0x88);
                        frameVu1->frame.matrixValid = 0;
                    }
                }
                else if (a1->camera)
                {
                    int keys8 = next->keys;
                    sceVu0InterVectorXYZ(frame + 0x80, keys8 + (n3 << 5) + 16, keys8 + (n2 << 5) + 16, blend);
                    int n13 = frame + 0x80;
                    CFrame_GetWorldPosition(a0, n13, n13);
                    CCamera_SetPos2(a1->camera, 0, asFloat(Pointer<FVector>(frame + 0x80)->x), asFloat(Member(FVector, y, frame + 0x84)), asFloat(Member(FVector, z, frame + 0x88)));
                }
            }
        }
        return next->next;
    }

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
        for (;;)
        {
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
            for (;;)
            {
            L1479c4:
                r[2] = r[3];
                r[3].ud[0] = sx(r[3].uw[0] - 0x1);
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1479c4))
                    return;
            }
            r[1].ud[0] = 0x1cf0000;
            r[2].ud[0] = sx(ezMidiClient(call.ram).server);
            if (r[2].ud[0] != 0)
                break;
            if (call.checkpoint(32, 0x147984))
                return;
        }
        r[2].ud[0] = 1;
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
        for (;;)
        {
        L147a20:
            r[3].ud[0] = sx(r[3].uw[0] + 0x1);
        L147a24:
            r[2].ud[0] = sd(r[3].ud[0]) < 2000 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x147a20))
                return;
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
            for (;;)
            {
            L147b44:
                r[4] = r[16];
                bozo_native_instruction(call.ram, call.ctx, call.rt, 0x147b48); // the port's native site (nothing in its place)
                if (sd(r[2].ud[0]) < 0)
                    break;
                if (call.checkpoint(32, 0x147b44))
                    return;
            }
            r[2] = {};
        }
        call.close(0x20, saves);
    }
    DC_RESUMES(0x147ae0, 0x147b44);
}
