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
        Pointer<FVector> position(frame + 0x60);
        Pointer<FVector> scale(frame + 0x70);
        Pointer<FVector> out(frame + 0x80);
        if (!world().objAnimeStopped)
        {
            int type = seq->type;
            if (type >= 0)
            {
                switch (type)
                {
                case 0:
                {
                    // Type 0: the rotation, degrees * pi / 180.
                    Pointer<CFrame> frame2 = seq->frames[0];
                    if (frame2)
                    {
                        Float x = 3.1415927f * seq->value[0] / 180.0f;
                        Float y = 3.1415927f * seq->value[1] / 180.0f;
                        Float z = 3.1415927f * seq->value[2] / 180.0f;
                        CFrame_SetRotType(frame2, 2);
                        CFrame_SetRotation(seq->frames[0], x, y, z);
                    }
                    break;
                }
                case 1:
                {
                    Pointer<CFrame> frame2 = seq->frames[0];
                    if (frame2)
                        CFrame_SetPosition(frame2, AddressOf(seq, value[0]));
                    break;
                }
                case 2:
                {
                    Pointer<CFrame> frame2 = seq->frames[0];
                    if (frame2)
                        CFrame_SetScale(frame2, AddressOf(seq, value[0]));
                    break;
                }
                case 3:
                {
                    Pointer<CFrame> frame2 = seq->frames[0];
                    if (frame2)
                    {
                        sceVu0CopyVector(AddressOf(frame2, attr.ambientR), AddressOf(seq, value[0]));
                        frame2->attr.ownLight = 1;
                    }
                    break;
                }
                }
                Pointer<CFrame> frame2 = seq->frames[0];
                if (frame2)
                {
                    sceVu0CopyVector(position, AddressOf(frame2, posX));
                    Pointer<CFrame> frame3 = seq->frames[0];
                    scale->x = frame3->scaleX;
                    scale->y = frame3->scaleY;
                    scale->z = frame3->scaleZ;
                    CFrame_GetRotation(seq->frames[0], out);
                    for (int frame4 = 1; turn(frame4 < 10); frame4++)
                    {
                        Pointer<CFrame> frames = seq->frames[frame4];
                        if (frames)
                        {
                            CFrame_SetRotType(frames, 2);
                            CFrame_SetRotation(seq->frames[frame4], out->x, out->y, out->z);
                            CFrame_SetPosition(seq->frames[frame4], position);
                            CFrame_SetScale(seq->frames[frame4], scale);
                            if (seq->type == 3)
                            {
                                Pointer<CFrame> frames2 = seq->frames[frame4];
                                sceVu0CopyVector(AddressOf(frames2, attr.ambientR), AddressOf(seq, value[0]));
                                frames2->attr.ownLight = 1;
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
                        int n = int(AddressOf(seq, value[0]).address);
                        sceVu0AddVector(n, n, AddressOf(seq, speed[0]));
                        break;
                    }
                    case 1:
                    {
                        int n = int(AddressOf(seq, value[0]).address);
                        sceVu0AddVector(n, n, AddressOf(seq, speed[0]));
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
                        sceVu0AddVector(n, n, AddressOf(seq, speed[0]));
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
                        sceVu0AddVector(n, n, AddressOf(seq, speed[0]));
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
                            Float f = (seq->end[i] - seq->start[i]) * (Float(rand()) / 2.1474836e+09f);
                            seq->value[i] = seq->start[i] + f;
                        }
                        break;
                    case 5:
                        for (int i = 0; turn(i < 3); i++)
                        {
                            Float f = Float(rand()) / 2.1474836e+09f - 0.5f;
                            seq->value[i] += seq->speed[i] * f;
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
                        Float f = (seq->end[0] - seq->start[0]) * (Float(rand()) / 2.1474836e+09f);
                        Float start = seq->start[0] + f;
                        seq->value[0] = start;
                        seq->value[1] = start;
                        seq->value[2] = seq->value[0];
                        break;
                    }
                    default:
                    {
                        Float f = Float(rand()) / 2.1474836e+09f - 0.5f;
                        Float speed2 = seq->value[0] + seq->speed[0] * f;
                        seq->value[0] = speed2;
                        Float start = seq->start[0];
                        if (speed2 < start)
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
    DC_FUNCTION(0x165d00, "InitObjAnime__FP6CFrameP13OBJ_ANIME_SEQ", int, InitObjAnime, (Pointer<CFrame> frames, Pointer<ObjAnimeSeq> objAnimeSeq))
    {
        int frame2;
        for (frame2 = 0; turn(frame2 < 10); frame2++)
            objAnimeSeq->frames[frame2] = nullptr;
        if (objAnimeSeq->type < 0)
            return 0;
        if (objAnimeSeq->frameName)
            objAnimeSeq->frames[0] = CFrame_SearchFrame(frames, objAnimeSeq);
        else
            objAnimeSeq->frames[frame2] = frames;
        if (!objAnimeSeq->frames[0])
            return 0;
        sceVu0CopyVector(AddressOf(objAnimeSeq, value[0]), AddressOf(objAnimeSeq, start[0]));
        return 1;
    }

    // InitObjAnime(CFrame **, OBJ_ANIME_SEQ *): it calls CFrame::SearchFrame, sceVu0CopyVector.
    DC_FUNCTION(0x165dd0, "InitObjAnime__FPP6CFrameP13OBJ_ANIME_SEQ", void, InitObjAnime2, (Pointer<int> a0, Pointer<ObjAnimeSeq> objAnimeSeq))
    {
        if (objAnimeSeq->type < 0)
            return;
        for (int frame2 = 0; turn(frame2 < 10); frame2++)
            objAnimeSeq->frames[frame2] = nullptr;
        int frame2 = 0;
        for (;;)
        {
            if (frame2 >= 4)
            {
                sceVu0CopyVector(AddressOf(objAnimeSeq, value[0]), AddressOf(objAnimeSeq, start[0]));
                return;
            }
            loopTurned();
            objAnimeSeq->frames[frame2] = nullptr;
            Pointer<CFrame> frames(a0[frame2]);
            if (frames)
            {
                if (objAnimeSeq->frameName)
                    objAnimeSeq->frames[frame2] = CFrame_SearchFrame(frames, objAnimeSeq);
                else
                    objAnimeSeq->frames[frame2] = frames;
            }
            frame2++;
        }
    }

    // InitObjAnime(CFrame **, int, OBJ_ANIME_SEQ *): it calls CFrame::SearchFrame, sceVu0CopyVector.
    DC_FUNCTION(0x165ed0, "InitObjAnime__FPP6CFrameiP13OBJ_ANIME_SEQ", void, InitObjAnime3, (Pointer<int> a0, int a1, Pointer<ObjAnimeSeq> objAnimeSeq))
    {
        int n = a1;
        int frame2 = 0;
        if (objAnimeSeq->type < 0)
            return;
        if (n >= 11)
            n = 10;
        for (int frame3 = 0; turn(frame3 < 10); frame3++)
            objAnimeSeq->frames[frame3] = nullptr;
        int i = 0;
        for (;;)
        {
            if (i >= n)
            {
                sceVu0CopyVector(AddressOf(objAnimeSeq, value[0]), AddressOf(objAnimeSeq, start[0]));
                return;
            }
            loopTurned();
            Pointer<CFrame> frames(a0[i]);
            if (frames)
            {
                if (objAnimeSeq->frameName)
                    objAnimeSeq->frames[frame2] = CFrame_SearchFrame(frames, objAnimeSeq);
                else
                    objAnimeSeq->frames[frame2] = frames;
                if (objAnimeSeq->frames[frame2])
                    frame2++;
            }
            i++;
        }
    }

    // InitObjAnime(CFrame **, int, EPARTS_FUNC_DATA *, OBJ_ANIME_SEQ *): it calls fptosi, strcpy, sceVu0CopyVector,
    // sceVu0SubVector, sceVu0ScaleVector, InitObjAnime.
    DC_FUNCTION(0x166010, "InitObjAnime__FPP6CFrameiP16EPARTS_FUNC_DATAP13OBJ_ANIME_SEQ", int, InitObjAnime4, (int a0, int a1, Pointer<EditPartFunction> editPartFunction, Pointer<ObjAnimeSeq> objAnimeSeq))
    {
        Frame<0x70> frame;
        Pointer<FVector> delta(frame + 0x60);
        if (editPartFunction->kind != 6)
            return 0;
        objAnimeSeq->type = fptosi(editPartFunction->point.x);
        objAnimeSeq->mode = fptosi(editPartFunction->point.y);
        strcpy(objAnimeSeq, AddressOf(editPartFunction, frameName));
        sceVu0CopyVector(AddressOf(objAnimeSeq, start[0]), AddressOf(editPartFunction, dir));
        int z = fptosi(editPartFunction->point.z);
        if (z > 0)
        {
            sceVu0SubVector(delta, AddressOf(editPartFunction, params), AddressOf(editPartFunction, dir));
            sceVu0ScaleVector(AddressOf(objAnimeSeq, speed[0]), delta, 1.0f / Float(z));
        }
        else
            sceVu0CopyVector(AddressOf(objAnimeSeq, speed[0]), AddressOf(editPartFunction, low));
        sceVu0CopyVector(AddressOf(objAnimeSeq, end[0]), AddressOf(editPartFunction, params));
        InitObjAnime3(a0, a1, objAnimeSeq);
        if (z > 0)
            sceVu0CopyVector(AddressOf(objAnimeSeq, value[0]), AddressOf(editPartFunction, low));
        objAnimeSeq->word88 = editPartFunction->mapFlag;
        return 1;
    }

    // end_check(float, float, float): a leaf (no calls).
    DC_FUNCTION(0x166170, "end_check__Ffff", int, end_check, (Float a0, Float end, Float speed2))
    {
        if (speed2 <= 0.0f)
        {
            if (a0 < end)
                return 1;
            return 0;
        }
        if (a0 <= end)
            return 0;
        return 1;
    }

    // OBJ_ANIME_SEQ::OBJ_ANIME_SEQ(): it calls OBJ_ANIME_SEQ::Initialize.
    DC_FUNCTION(0x165cb0, "__ct__13OBJ_ANIME_SEQFv", Pointer<ObjAnimeSeq>, OBJ_ANIME_SEQ_construct, (Pointer<ObjAnimeSeq> self))
    {
        OBJ_ANIME_SEQ_Initialize(self);
        return self;
    }
}
