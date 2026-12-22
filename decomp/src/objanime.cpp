// The map's animated objects (OBJ_ANIME_SEQ: a part turning, swaying or shaking, a map's script sets them going), and
// the switch that stops them all. The switch left guest RAM for the native world (world.h: objAnimeStopped); these
// three are its only readers and writers. The sequences themselves stay in guest memory.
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
    { // gp (.sdata): pi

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
        Pointer<FVector> vector(frame + 0x70);
        Pointer<FVector> vector2(frame + 0x80);
        if (!world().objAnimeStopped)
        {
            int type = seq->type;
            if (type >= 0)
            {
                if (type == 3)
                {
                    int frames = seq->frames[0].address;
                    if (frames)
                    {
                        sceVu0CopyVector(frames + 208, int(AddressOf(seq, value[0]).address));
                        *Pointer<uint8_t>(frames + 196) = 1;
                    }
                }
                else if (type == 2)
                {
                    int frames = seq->frames[0].address;
                    if (frames)
                        CFrame_SetScale(frames, AddressOf(seq, value[0]));
                }
                else if (type != 1)
                {
                    if (!type)
                    {
                        // Type 0: the rotation, degrees * pi / 180.
                        int frames = seq->frames[0].address;
                        if (frames)
                        {
                            Float f2 = 3.1415927f * seq->value[0] / 180.0f;
                            Float f3 = 3.1415927f * seq->value[1] / 180.0f;
                            Float f4 = 3.1415927f * seq->value[2] / 180.0f;
                            CFrame_SetRotType(frames, 2);
                            CFrame_SetRotation(seq->frames[0], f2, f3, f4);
                        }
                    }
                }
                else
                {
                    int frames = seq->frames[0].address;
                    if (frames)
                        CFrame_SetPosition(frames, AddressOf(seq, value[0]));
                }
                int frames = seq->frames[0].address;
                if (frames)
                {
                    sceVu0CopyVector(frame + 0x60, frames + 544);
                    Pointer<CFrame> frames2 = seq->frames[0];
                    vector->x = frames2->scaleX;
                    vector->y = frames2->scaleY;
                    vector->z = frames2->scaleZ;
                    CFrame_GetRotation(seq->frames[0], vector2);
                    for (int i = 1; turn(i < 10); i++)
                    {
                        int frames3 = seq->frames[i].address;
                        if (frames3)
                        {
                            CFrame_SetRotType(frames3, 2);
                            CFrame_SetRotation(seq->frames[i], vector2->x, vector2->y, vector2->z);
                            CFrame_SetPosition(seq->frames[i], frame + 0x60);
                            CFrame_SetScale(seq->frames[i], vector);
                            if (seq->type == 3)
                            {
                                int n = int(AddressOf(seq->frames[i], attr).address);
                                sceVu0CopyVector(n + 32, int(AddressOf(seq, value[0]).address));
                                *Pointer<uint8_t>(n + 20) = 1;
                            }
                        }
                    }
                }
                int mode2 = seq->mode;
                if (uint32_t(mode2) < 8)
                {
                    jumpTable();
                    switch (mode2)
                    {
                    case 0:
                    {
                        int n = int(AddressOf(seq, value[0]).address);
                        sceVu0AddVector(n, n, int(AddressOf(seq, speed[0]).address));
                        break;
                    }
                    case 1:
                    {
                        int n = int(AddressOf(seq, value[0]).address);
                        sceVu0AddVector(n, n, int(AddressOf(seq, speed[0]).address));
                        if (end_check(seq->value[0], seq->end[0], seq->speed[0]))
                            seq->value[0] = seq->start[0];
                        if (end_check(seq->value[1], seq->end[1], seq->speed[1]))
                            seq->value[1] = seq->start[1];
                        if (end_check(seq->value[2], seq->end[2], seq->speed[2]))
                            seq->value[2] = seq->start[2];
                        break;
                    }
                    case 2:
                    {
                        int n = int(AddressOf(seq, value[0]).address);
                        sceVu0AddVector(n, n, int(AddressOf(seq, speed[0]).address));
                        for (int i = 0; turn(i < 3); i++)
                        {
                            if (end_check(seq->value[i], seq->end[i], seq->speed[i]))
                            {
                                seq->speed[i] *= -1.0f;
                                seq->value[i] = seq->end[i];
                                Float start = seq->start[i];
                                seq->start[i] = seq->end[i];
                                seq->end[i] = start;
                            }
                        }
                        break;
                    }
                    case 3:
                    {
                        int n = int(AddressOf(seq, value[0]).address);
                        sceVu0AddVector(n, n, int(AddressOf(seq, speed[0]).address));
                        for (int i = 0; turn(i < 3); i++)
                        {
                            if (end_check(seq->value[i], seq->end[i], seq->speed[i]))
                            {
                                seq->value[i] = seq->end[i];
                                seq->speed[i] = 0.0f;
                            }
                        }
                        break;
                    }
                    case 4:
                        for (int i = 0; turn(i < 3); i++)
                        {
                            Float f2 = (seq->end[i] - seq->start[i]) * (Float(rand()) / 2.1474836e+09f);
                            seq->value[i] = seq->start[i] + f2;
                        }
                        break;
                    case 5:
                        for (int i = 0; turn(i < 3); i++)
                        {
                            Float f2 = Float(rand()) / 2.1474836e+09f - 0.5f;
                            seq->value[i] += seq->speed[i] * f2;
                            Float start = seq->start[i];
                            if (seq->value[i] < start)
                                seq->value[i] = start;
                            Float end = seq->end[i];
                            if (seq->value[i] > end)
                                seq->value[i] = end;
                        }
                        break;
                    case 6:
                    {
                        Float f2 = (seq->end[0] - seq->start[0]) * (Float(rand()) / 2.1474836e+09f);
                        Float f3 = seq->start[0] + f2;
                        seq->value[0] = f3;
                        seq->value[1] = f3;
                        seq->value[2] = seq->value[0];
                        break;
                    }
                    default:
                    {
                        Float f2 = Float(rand()) / 2.1474836e+09f - 0.5f;
                        Float f3 = seq->value[0] + seq->speed[0] * f2;
                        seq->value[0] = f3;
                        Float start = seq->start[0];
                        if (f3 < start)
                            seq->value[0] = start;
                        Float end = seq->end[0];
                        if (seq->value[0] > end)
                            seq->value[0] = end;
                        seq->value[1] = seq->value[0];
                        seq->value[2] = seq->value[0];
                        break;
                    }
                    }
                }
                // A rotation (type 0) kept in -180..180.
                if (!seq->type)
                {
                    Float value = seq->value[0];
                    if (value > 180.0f)
                        seq->value[0] = value - 360.0f;
                    Float value2 = seq->value[1];
                    if (value2 > 180.0f)
                        seq->value[1] = value2 - 360.0f;
                    Float value3 = seq->value[2];
                    if (value3 > 180.0f)
                        seq->value[2] = value3 - 360.0f;
                    Float value4 = seq->value[0];
                    if (value4 < -180.0f)
                        seq->value[0] = value4 + 360.0f;
                    Float value5 = seq->value[1];
                    if (value5 < -180.0f)
                        seq->value[1] = value5 + 360.0f;
                    Float value6 = seq->value[2];
                    if (value6 < -180.0f)
                        seq->value[2] = value6 + 360.0f;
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
            a1->frames[i] = nullptr;
        if (a1->type < 0)
            return 0;
        if (a1->frameName)
            a1->frames[0] = Pointer<CFrame>(CFrame_SearchFrame(a0, a1));
        else
            a1->frames[i] = Pointer<CFrame>(a0);
        if (!a1->frames[0])
            return 0;
        sceVu0CopyVector(int(AddressOf(a1, value[0]).address), int(AddressOf(a1, start[0]).address));
        return 1;
    }

    // InitObjAnime(CFrame **, OBJ_ANIME_SEQ *): it calls CFrame::SearchFrame, sceVu0CopyVector.
    DC_FUNCTION(0x165dd0, "InitObjAnime__FPP6CFrameP13OBJ_ANIME_SEQ", void, InitObjAnime2, (int a0, Pointer<ObjAnimeSeq> a1))
    {
        if (a1->type < 0)
            return;
        for (int i = 0; turn(i < 10); i++)
            a1->frames[i] = nullptr;
        int i = 0;
        for (;;)
        {
            if (i >= 4)
            {
                sceVu0CopyVector(int(AddressOf(a1, value[0]).address), int(AddressOf(a1, start[0]).address));
                return;
            }
            loopTurned();
            a1->frames[i] = nullptr;
            int n = *Pointer<uint32_t>(a0 + i * 4);
            if (n)
            {
                if (a1->frameName)
                    a1->frames[i] = Pointer<CFrame>(CFrame_SearchFrame(n, a1));
                else
                    a1->frames[i] = Pointer<CFrame>(n);
            }
            i++;
        }
    }

    // InitObjAnime(CFrame **, int, OBJ_ANIME_SEQ *): it calls CFrame::SearchFrame, sceVu0CopyVector.
    DC_FUNCTION(0x165ed0, "InitObjAnime__FPP6CFrameiP13OBJ_ANIME_SEQ", void, InitObjAnime3, (int a0, int a1, Pointer<ObjAnimeSeq> a2))
    {
        int n = a1;
        int i = 0;
        if (a2->type < 0)
            return;
        if (n >= 11)
            n = 10;
        for (int i2 = 0; turn(i2 < 10); i2++)
            a2->frames[i2] = nullptr;
        int i2 = 0;
        for (;;)
        {
            if (i2 >= n)
            {
                sceVu0CopyVector(int(AddressOf(a2, value[0]).address), int(AddressOf(a2, start[0]).address));
                return;
            }
            loopTurned();
            int n2 = *Pointer<uint32_t>(a0 + i2 * 4);
            if (n2)
            {
                if (a2->frameName)
                    a2->frames[i] = Pointer<CFrame>(CFrame_SearchFrame(n2, a2));
                else
                    a2->frames[i] = Pointer<CFrame>(n2);
                if (a2->frames[i])
                    i++;
            }
            i2++;
        }
    }

    // InitObjAnime(CFrame **, int, EPARTS_FUNC_DATA *, OBJ_ANIME_SEQ *): it calls fptosi, strcpy, sceVu0CopyVector,
    // sceVu0SubVector, sceVu0ScaleVector, InitObjAnime.
    DC_FUNCTION(0x166010, "InitObjAnime__FPP6CFrameiP16EPARTS_FUNC_DATAP13OBJ_ANIME_SEQ", int, InitObjAnime4, (int a0, int a1, Pointer<EditPartFunction> a2, Pointer<ObjAnimeSeq> a3))
    {
        Frame<0x70> frame;
        if (a2->kind != 6)
            return 0;
        a3->type = fptosi(a2->point.x);
        a3->mode = fptosi(a2->point.y);
        strcpy(a3.address, int(AddressOf(a2, frameName).address));
        sceVu0CopyVector(int(AddressOf(a3, start[0]).address), int(AddressOf(a2, dir).address));
        int fptosi2 = fptosi(a2->point.z);
        if (fptosi2 > 0)
        {
            sceVu0SubVector(frame + 0x60, int(AddressOf(a2, params).address), int(AddressOf(a2, dir).address));
            sceVu0ScaleVector(int(AddressOf(a3, speed[0]).address), frame + 0x60, 1.0f / Float(fptosi2));
        }
        else
            sceVu0CopyVector(int(AddressOf(a3, speed[0]).address), int(AddressOf(a2, low).address));
        sceVu0CopyVector(int(AddressOf(a3, end[0]).address), int(AddressOf(a2, params).address));
        InitObjAnime3(a0, a1, a3);
        if (fptosi2 > 0)
            sceVu0CopyVector(int(AddressOf(a3, value[0]).address), int(AddressOf(a2, low).address));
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
