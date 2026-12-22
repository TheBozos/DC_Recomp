// The map's animated objects (OBJ_ANIME_SEQ: a part turning, swaying or shaking, a map's script sets them going), and
// the switch that stops them all. The switch left guest RAM for the native world (world.h: objAnimeStopped); these
// three are its only readers and writers. The sequences themselves stay in guest memory.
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
        constexpr uint32_t kSetRotation = 0x128e80, kRotate = 0x128dc0, kSetPosition = 0x127ee0, kSetScale = 0x127fb0,
                           kCopyVector = 0x121830, kGetRotation = 0x128e30, kAddVector = 0x1217a0, kEndCheck = 0x166170,
                           kRand = 0x1046f8;
        constexpr uint32_t k180 = 0x43340000, kMinus180 = 0xc3340000, k360 = 0x43b40000, kTwo31 = 0x4f000000,
                           kHalf = 0x3f000000, kMinusOne = 0xbf800000;
        constexpr int16_t kPi = -0x7f50; // gp (.sdata): pi

        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
    }

    // void ObjAnimeAllStop(), ObjAnimeAllStart(): every sequence held, or let go.
    DC_FUNCTION(0x165ce0, "ObjAnimeAllStop__Fv", void, ObjAnimeAllStop, ())
    {
        world().objAnimeStopped = 1;
    }

    DC_FUNCTION(0x165cf0, "ObjAnimeAllStart__Fv", void, ObjAnimeAllStart, ())
    {
        world().objAnimeStopped = 0;
    }

    // void ObjAnimePlay(OBJ_ANIME_SEQ *seq): unless all are held or the sequence is off (type < 0), its value (+ 0x50)
    // applied to its frame (+ 0x60) by type: 0 a rotation (degrees to radians), 1 the position, 2 the scale, 3 the
    // frame's matrix vector (+ 0xB0 + 0x20) and its dirty byte; then the frame's position, scale and rotation handed
    // to its nine children (+ 0x64..), a type 3 child's matrix vector too. Then the value moved by mode (+ 0x14, a jump
    // table at 0x29A130): 0 by its speed (+ 0x40); 1 by its speed, each axis past its end (+ 0x30) back to its start
    // (+ 0x20); 2 the same, each axis bouncing (speed negated, start and end swapped); 3 stopping at its end, speed 0;
    // 4 a random point between start and end, per axis; 6 the same, one for all three; 5 a random step (speed times
    // -0.5..0.5) per axis, clamped to start..end; 7 the same, one for all three. A rotation's kept in -180..180.
    // s1 seq; f20..f22 the rotation in radians, then the random's scale.
    DC_FUNCTION(0x1661e0, "ObjAnimePlay__FP13OBJ_ANIME_SEQ", void, ObjAnimePlay, (Pointer<ObjAnimeSeq> seq))
    {
        Frame<0x90> frame;
        if (!world().objAnimeStopped)
        {
            int type = seq->type;
            if (type >= 0)
            {
                if (type == 3)
                {
                    int frames = seq->frames[0];
                    if (frames)
                    {
                        int n = frames + 176;
                        sceVu0CopyVector(n + 32, seq.address + 80);
                        *Pointer<uint8_t>(n + 20) = 1;
                    }
                }
                else if (type == 2)
                {
                    int frames2 = seq->frames[0];
                    if (frames2)
                        CFrame_SetScale(frames2, seq.address + 80);
                }
                else if (type != 1)
                {
                    if (!type)
                    {
                        // Type 0: the rotation, degrees * pi / 180.
                        int frames3 = seq->frames[0];
                        if (frames3)
                        {
                            Float f = asFloat(*Pointer<uint32_t>(0x2a18a0));
                            Float f2 = f * asFloat(seq->value[0]) / 180.0f;
                            Float f3 = f * asFloat(seq->value[1]) / 180.0f;
                            Float f4 = f * asFloat(seq->value[2]) / 180.0f;
                            CFrame_SetRotType(frames3, 2);
                            CFrame_SetRotation(seq->frames[0], f2, f3, f4);
                        }
                    }
                }
                else
                {
                    int frames4 = seq->frames[0];
                    if (frames4)
                        CFrame_SetPosition(frames4, seq.address + 80);
                }
                int frames5 = seq->frames[0];
                if (frames5)
                {
                    sceVu0CopyVector(frame + 0x60, frames5 + 544);
                    Pointer<CFrame> frames6(seq->frames[0]);
                    Pointer<FVector>(frame + 0x70)->x = frames6->scaleX;
                    Member(FVector, y, frame + 0x74) = frames6->scaleY;
                    Member(FVector, z, frame + 0x78) = frames6->scaleZ;
                    CFrame_GetRotation(seq->frames[0], frame + 0x80);
                    for (int i = 1; turn(i < 10); i++)
                    {
                        Pointer<ObjAnimeSeq> objAnimeSeq((i << 2) + seq.address);
                        int n2 = objAnimeSeq.address + 96;
                        int frames7 = objAnimeSeq->frames[0];
                        if (frames7)
                        {
                            CFrame_SetRotType(frames7, 2);
                            CFrame_SetRotation(Element(ObjAnimeSeq, frames, uint32_t(n2)), asFloat(Pointer<FVector>(frame + 0x80)->x), asFloat(Member(FVector, y, frame + 0x84)), asFloat(Member(FVector, z, frame + 0x88)));
                            CFrame_SetPosition(Element(ObjAnimeSeq, frames, uint32_t(n2)), frame + 0x60);
                            CFrame_SetScale(Element(ObjAnimeSeq, frames, uint32_t(n2)), frame + 0x70);
                            if (seq->type == 3)
                            {
                                int n3 = Element(ObjAnimeSeq, frames, uint32_t(n2)) + 176;
                                sceVu0CopyVector(n3 + 32, seq.address + 80);
                                *Pointer<uint8_t>(n3 + 20) = 1;
                            }
                        }
                    }
                }
                int mode = seq->mode;
                if (uint32_t(mode) < 8)
                {
                    jumpTable();
                    switch (mode)
                    {
                    case 0:
                    {
                        int n4 = seq.address + 80;
                        sceVu0AddVector(n4, n4, seq.address + 64);
                        break;
                    }
                    case 1:
                    {
                        int n5 = seq.address + 80;
                        sceVu0AddVector(n5, n5, seq.address + 64);
                        if (end_check(asFloat(seq->value[0]), asFloat(seq->end[0]), asFloat(seq->speed[0])))
                            seq->value[0] = seq->start[0];
                        if (end_check(asFloat(seq->value[1]), asFloat(seq->end[1]), asFloat(seq->speed[1])))
                            seq->value[1] = seq->start[1];
                        if (end_check(asFloat(seq->value[2]), asFloat(seq->end[2]), asFloat(seq->speed[2])))
                            seq->value[2] = seq->start[2];
                        break;
                    }
                    case 2:
                    {
                        int n6 = seq.address + 80;
                        sceVu0AddVector(n6, n6, seq.address + 64);
                        for (int i2 = 0; turn(i2 < 3); i2++)
                        {
                            int n7 = i2 << 2;
                            Pointer<ObjAnimeSeq> objAnimeSeq2(n7 + seq.address);
                            int n8 = objAnimeSeq2.address + 80;
                            int n9 = objAnimeSeq2.address + 48;
                            int n10 = objAnimeSeq2.address + 64;
                            if (end_check(asFloat(objAnimeSeq2->value[0]), asFloat(objAnimeSeq2->end[0]), asFloat(objAnimeSeq2->speed[0])))
                            {
                                Element(ObjAnimeSeq, speed, uint32_t(n10)) = (asFloat(Element(ObjAnimeSeq, speed, uint32_t(n10))) * -1.0f).bits;
                                Element(ObjAnimeSeq, value, uint32_t(n8)) = Element(ObjAnimeSeq, end, uint32_t(n9));
                                Pointer<ObjAnimeSeq> objAnimeSeq3(n7 + seq.address);
                                Float start = asFloat(objAnimeSeq3->start[0]);
                                objAnimeSeq3->start[0] = Element(ObjAnimeSeq, end, uint32_t(n9));
                                Element(ObjAnimeSeq, end, uint32_t(n9)) = start.bits;
                            }
                        }
                        break;
                    }
                    case 3:
                    {
                        int n11 = seq.address + 80;
                        sceVu0AddVector(n11, n11, seq.address + 64);
                        for (int i3 = 0; turn(i3 < 3); i3++)
                        {
                            Pointer<ObjAnimeSeq> objAnimeSeq4((i3 << 2) + seq.address);
                            int n12 = objAnimeSeq4.address + 80;
                            int n13 = objAnimeSeq4.address + 48;
                            int n14 = objAnimeSeq4.address + 64;
                            if (end_check(asFloat(objAnimeSeq4->value[0]), asFloat(objAnimeSeq4->end[0]), asFloat(objAnimeSeq4->speed[0])))
                            {
                                Element(ObjAnimeSeq, value, uint32_t(n12)) = Element(ObjAnimeSeq, end, uint32_t(n13));
                                Element(ObjAnimeSeq, speed, uint32_t(n14)) = 0;
                            }
                        }
                        break;
                    }
                    case 4:
                        for (int i4 = 0; turn(i4 < 3); i4++)
                        {
                            int n15 = i4 << 2;
                            Pointer<ObjAnimeSeq> objAnimeSeq5(n15 + seq.address);
                            Float f5 = (asFloat(objAnimeSeq5->end[0]) - asFloat(objAnimeSeq5->start[0])) * (Float(rand()) / 2.1474836e+09f);
                            Pointer<ObjAnimeSeq>(n15 + seq.address)->value[0] = (asFloat(objAnimeSeq5->start[0]) + f5).bits;
                        }
                        break;
                    case 5:
                        for (int i5 = 0; turn(i5 < 3); i5++)
                        {
                            Float f6 = Float(rand()) / 2.1474836e+09f - 0.5f;
                            int n16 = i5 << 2;
                            Pointer<ObjAnimeSeq> objAnimeSeq6(n16 + seq.address);
                            int n17 = objAnimeSeq6.address + 80;
                            objAnimeSeq6->value[0] = (asFloat(objAnimeSeq6->value[0]) + asFloat(objAnimeSeq6->speed[0]) * f6).bits;
                            Float start2 = asFloat(objAnimeSeq6->start[0]);
                            if (asFloat(objAnimeSeq6->value[0]) < start2)
                                Element(ObjAnimeSeq, value, uint32_t(n17)) = start2.bits;
                            Float end = asFloat(Pointer<ObjAnimeSeq>(n16 + seq.address)->end[0]);
                            if (asFloat(Element(ObjAnimeSeq, value, uint32_t(n17))) > end)
                                Element(ObjAnimeSeq, value, uint32_t(n17)) = end.bits;
                        }
                        break;
                    case 6:
                    {
                        Float f7 = (asFloat(seq->end[0]) - asFloat(seq->start[0])) * (Float(rand()) / 2.1474836e+09f);
                        Float f8 = asFloat(seq->start[0]) + f7;
                        seq->value[0] = f8.bits;
                        seq->value[1] = f8.bits;
                        seq->value[2] = seq->value[0];
                        break;
                    }
                    default:
                    {
                        Float f9 = Float(rand()) / 2.1474836e+09f - 0.5f;
                        Float f10 = asFloat(seq->value[0]) + asFloat(seq->speed[0]) * f9;
                        seq->value[0] = f10.bits;
                        Float start3 = asFloat(seq->start[0]);
                        if (f10 < start3)
                            seq->value[0] = start3.bits;
                        Float end2 = asFloat(seq->end[0]);
                        if (asFloat(seq->value[0]) > end2)
                            seq->value[0] = end2.bits;
                        seq->value[1] = seq->value[0];
                        seq->value[2] = seq->value[0];
                        break;
                    }
                    }
                }
                // A rotation (type 0) kept in -180..180.
                if (!seq->type)
                {
                    Float value = asFloat(seq->value[0]);
                    if (value > 180.0f)
                        seq->value[0] = (value - 360.0f).bits;
                    Float value2 = asFloat(seq->value[1]);
                    if (value2 > 180.0f)
                        seq->value[1] = (value2 - 360.0f).bits;
                    Float value3 = asFloat(seq->value[2]);
                    if (value3 > 180.0f)
                        seq->value[2] = (value3 - 360.0f).bits;
                    Float value4 = asFloat(seq->value[0]);
                    if (value4 < -180.0f)
                        seq->value[0] = (value4 + 360.0f).bits;
                    Float value5 = asFloat(seq->value[1]);
                    if (value5 < -180.0f)
                        seq->value[1] = (value5 + 360.0f).bits;
                    Float value6 = asFloat(seq->value[2]);
                    if (value6 < -180.0f)
                        seq->value[2] = (value6 + 360.0f).bits;
                }
            }
        }
    }

    // void OBJ_ANIME_SEQ::Initialize(): an animated object's sequence cleared.
    DC_FUNCTION(0x165c90, "Initialize__13OBJ_ANIME_SEQFv", void, OBJ_ANIME_SEQ_Initialize, (Pointer<ObjAnimeSeq> self))
    {
        self->type = -1;
        self->word88 = 0;
    }

    // InitObjAnime(CFrame *, OBJ_ANIME_SEQ *): it calls CFrame::SearchFrame, sceVu0CopyVector.
    DC_FUNCTION(0x165d00, "InitObjAnime__FP6CFrameP13OBJ_ANIME_SEQ", int, InitObjAnime, (int a0, Pointer<ObjAnimeSeq> a1))
    {
        int i;
        for (i = 0; turn(i < 10); i++)
            a1->frames[i] = 0;
        if (int(a1->type) < 0)
            return 0;
        if (a1->frameName)
            a1->frames[0] = CFrame_SearchFrame(a0, a1);
        else
            a1->frames[i] = a0;
        if (!a1->frames[0])
            return 0;
        sceVu0CopyVector(a1.address + 80, a1.address + 32);
        return 1;
    }

    // InitObjAnime(CFrame **, OBJ_ANIME_SEQ *): it calls CFrame::SearchFrame, sceVu0CopyVector.
    DC_FUNCTION(0x165dd0, "InitObjAnime__FPP6CFrameP13OBJ_ANIME_SEQ", void, InitObjAnime2, (int a0, Pointer<ObjAnimeSeq> a1))
    {
        if (int(a1->type) < 0)
            return;
        for (int i = 0; turn(i < 10); i++)
            a1->frames[i] = 0;
        int i2 = 0;
        for (;;)
        {
            if (i2 >= 4)
            {
                sceVu0CopyVector(a1.address + 80, a1.address + 32);
                return;
            }
            loopTurned();
            int n = i2 << 2;
            Pointer<ObjAnimeSeq> objAnimeSeq(n + a1.address);
            int n2 = objAnimeSeq.address + 96;
            objAnimeSeq->frames[0] = 0;
            int n3 = *Pointer<uint32_t>(a0 + n);
            if (n3)
            {
                if (a1->frameName)
                    Element(ObjAnimeSeq, frames, uint32_t(n2)) = CFrame_SearchFrame(n3, a1);
                else
                    Element(ObjAnimeSeq, frames, uint32_t(n2)) = n3;
            }
            i2++;
        }
    }

    // InitObjAnime(CFrame **, int, OBJ_ANIME_SEQ *): it calls CFrame::SearchFrame, sceVu0CopyVector.
    DC_FUNCTION(0x165ed0, "InitObjAnime__FPP6CFrameiP13OBJ_ANIME_SEQ", void, InitObjAnime3, (int a0, int a1, Pointer<ObjAnimeSeq> a2))
    {
        int n = a1;
        int i = 0;
        if (int(a2->type) < 0)
            return;
        if (n >= 11)
            n = 10;
        for (int i2 = 0; turn(i2 < 10); i2++)
            a2->frames[i2] = 0;
        int i3 = 0;
        for (;;)
        {
            if (i3 >= n)
            {
                sceVu0CopyVector(a2.address + 80, a2.address + 32);
                return;
            }
            loopTurned();
            int n2 = *Pointer<uint32_t>(a0 + (i3 << 2));
            if (n2)
            {
                if (a2->frameName)
                    a2->frames[i] = CFrame_SearchFrame(n2, a2);
                else
                    a2->frames[i] = n2;
                if (a2->frames[i])
                    i++;
            }
            i3++;
        }
    }

    // InitObjAnime(CFrame **, int, EPARTS_FUNC_DATA *, OBJ_ANIME_SEQ *): it calls fptosi, strcpy, sceVu0CopyVector,
    // sceVu0SubVector, sceVu0ScaleVector, InitObjAnime.
    DC_FUNCTION(0x166010, "InitObjAnime__FPP6CFrameiP16EPARTS_FUNC_DATAP13OBJ_ANIME_SEQ", int, InitObjAnime4, (int a0, int a1, Pointer<EditPartFunction> a2, Pointer<ObjAnimeSeq> a3))
    {
        Frame<0x70> frame;
        if (a2->kind != 6)
            return 0;
        a3->type = fptosi(asFloat(a2->point.x));
        a3->mode = fptosi(asFloat(a2->point.y));
        strcpy(a3.address, a2.address + 48);
        sceVu0CopyVector(a3.address + 32, a2.address + 80);
        int fptosi2 = fptosi(asFloat(a2->point.z));
        if (fptosi2 > 0)
        {
            sceVu0SubVector(frame + 0x60, a2.address + 112, a2.address + 80);
            sceVu0ScaleVector(a3.address + 64, frame + 0x60, 1.0f / Float(fptosi2));
        }
        else
            sceVu0CopyVector(a3.address + 64, a2.address + 96);
        sceVu0CopyVector(a3.address + 48, a2.address + 112);
        InitObjAnime3(a0, a1, a3);
        if (fptosi2 > 0)
            sceVu0CopyVector(a3.address + 80, a2.address + 96);
        a3->word88 = a2->mapFlag;
        return 1;
    }

    // end_check(float, float, float): a leaf (no calls).
    DC_FUNCTION(0x166170, "end_check__Ffff", int, end_check, (Float a0, Float a1, Float a2))
    {
        if (a2 <= 0.0f)
        {
            if (a0 < a1)
                return 1;
            return 0;
        }
        if (a0 <= a1)
            return 0;
        return 1;
    }

    // OBJ_ANIME_SEQ::OBJ_ANIME_SEQ(): it calls OBJ_ANIME_SEQ::Initialize.
    DC_FUNCTION(0x165cb0, "__ct__13OBJ_ANIME_SEQFv", int, OBJ_ANIME_SEQ_construct, (int self))
    {
        OBJ_ANIME_SEQ_Initialize(self);
        return self;
    }
}
