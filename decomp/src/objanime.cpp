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
        Pointer<FVector> rotation(frame + 0x80);
        if (!world().objAnimeStopped)
        {
            if (seq->type >= 0)
            {
                switch (seq->type)
                {
                case 0:
                {
                    // Type 0: the rotation, degrees * pi / 180.
                    if (seq->frames[0])
                    {
                        Float x = 3.1415927f * seq->value[0] / 180.0f;
                        Float y = 3.1415927f * seq->value[1] / 180.0f;
                        Float z = 3.1415927f * seq->value[2] / 180.0f;
                        CFrame_SetRotType(seq->frames[0], 2);
                        CFrame_SetRotation(seq->frames[0], x, y, z);
                    }
                    break;
                }
                case 1:
                {
                    if (seq->frames[0])
                        CFrame_SetPosition(seq->frames[0], AddressOf(seq, value[0]));
                    break;
                }
                case 2:
                {
                    if (seq->frames[0])
                        CFrame_SetScale(seq->frames[0], AddressOf(seq, value[0]));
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
                if (seq->frames[0])
                {
                    sceVu0CopyVector(position, AddressOf(seq->frames[0], position));
                    Pointer<CFrame> frame2 = seq->frames[0];
                    scale->x = frame2->scale.x;
                    scale->y = frame2->scale.y;
                    scale->z = frame2->scale.z;
                    CFrame_GetRotation(seq->frames[0], rotation);
                    for (int frame3 = 1; turn(frame3 < 10); frame3++)
                    {
                        if (seq->frames[frame3])
                        {
                            CFrame_SetRotType(seq->frames[frame3], 2);
                            CFrame_SetRotation(seq->frames[frame3], rotation->x, rotation->y, rotation->z);
                            CFrame_SetPosition(seq->frames[frame3], position);
                            CFrame_SetScale(seq->frames[frame3], scale);
                            if (seq->type == 3)
                            {
                                Pointer<CFrame> frames = seq->frames[frame3];
                                sceVu0CopyVector(AddressOf(frames, attr.ambientR), AddressOf(seq, value[0]));
                                frames->attr.ownLight = 1;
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
                        sceVu0AddVector(int(AddressOf(seq, value[0]).address), int(AddressOf(seq, value[0]).address), AddressOf(seq, speed[0]));
                        break;
                    }
                    case 1:
                    {
                        sceVu0AddVector(int(AddressOf(seq, value[0]).address), int(AddressOf(seq, value[0]).address), AddressOf(seq, speed[0]));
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
                        sceVu0AddVector(int(AddressOf(seq, value[0]).address), int(AddressOf(seq, value[0]).address), AddressOf(seq, speed[0]));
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
                        sceVu0AddVector(int(AddressOf(seq, value[0]).address), int(AddressOf(seq, value[0]).address), AddressOf(seq, speed[0]));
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
                            Float offset = (seq->end[i] - seq->start[i]) * (Float(rand()) / 2.1474836e+09f);
                            seq->value[i] = seq->start[i] + offset;
                        }
                        break;
                    case 5:
                        for (int i = 0; turn(i < 3); i++)
                        {
                            Float roll = Float(rand()) / 2.1474836e+09f - 0.5f;
                            seq->value[i] += seq->speed[i] * roll;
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
                        Float offset = (seq->end[0] - seq->start[0]) * (Float(rand()) / 2.1474836e+09f);
                        Float start = seq->start[0] + offset;
                        seq->value[0] = start;
                        seq->value[1] = start;
                        seq->value[2] = seq->value[0];
                        break;
                    }
                    default:
                    {
                        Float roll = Float(rand()) / 2.1474836e+09f - 0.5f;
                        Float speed = seq->value[0] + seq->speed[0] * roll;
                        seq->value[0] = speed;
                        if (speed < seq->start[0])
                            seq->value[0] = seq->start[0];
                        Float end = seq->end[0];
                        if (seq->value[0] > end)
                            seq->value[0] = end;
                        seq->value[1] = seq->value[0];
                        seq->value[2] = seq->value[0];
                        break;
                    }
                    }
                }
                // A rotation (seq->type 0) kept in -180..180.
                if (!seq->type)
                {
                    if (seq->value[0] > 180.0f)
                        seq->value[0] -= 360.0f;
                    if (seq->value[1] > 180.0f)
                        seq->value[1] -= 360.0f;
                    if (seq->value[2] > 180.0f)
                        seq->value[2] -= 360.0f;
                    if (seq->value[0] < -180.0f)
                        seq->value[0] += 360.0f;
                    if (seq->value[1] < -180.0f)
                        seq->value[1] += 360.0f;
                    if (seq->value[2] < -180.0f)
                        seq->value[2] += 360.0f;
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
        int frame;
        for (frame = 0; turn(frame < 10); frame++)
            objAnimeSeq->frames[frame] = nullptr;
        if (objAnimeSeq->type < 0)
            return 0;
        if (objAnimeSeq->frameName[0])
            objAnimeSeq->frames[0] = CFrame_SearchFrame(frames, objAnimeSeq);
        else
            objAnimeSeq->frames[frame] = frames;
        if (!objAnimeSeq->frames[0])
            return 0;
        sceVu0CopyVector(AddressOf(objAnimeSeq, value[0]), AddressOf(objAnimeSeq, start[0]));
        return 1;
    }

    // InitObjAnime(CFrame **, OBJ_ANIME_SEQ *): it calls CFrame::SearchFrame, sceVu0CopyVector.
    DC_FUNCTION(0x165dd0, "InitObjAnime__FPP6CFrameP13OBJ_ANIME_SEQ", void, InitObjAnime2, (Pointer<int> frame2, Pointer<ObjAnimeSeq> objAnimeSeq))
    {
        if (objAnimeSeq->type < 0)
            return;
        for (int frame = 0; turn(frame < 10); frame++)
            objAnimeSeq->frames[frame] = nullptr;
        for (int frame = 0; turn(frame < 4); frame++)
        {
            objAnimeSeq->frames[frame] = nullptr;
            Pointer<CFrame> frames(frame2[frame]);
            if (frames)
            {
                if (objAnimeSeq->frameName[0])
                    objAnimeSeq->frames[frame] = CFrame_SearchFrame(frames, objAnimeSeq);
                else
                    objAnimeSeq->frames[frame] = frames;
            }
        }
        sceVu0CopyVector(AddressOf(objAnimeSeq, value[0]), AddressOf(objAnimeSeq, start[0]));
    }

    // InitObjAnime(CFrame **, int, OBJ_ANIME_SEQ *): it calls CFrame::SearchFrame, sceVu0CopyVector.
    DC_FUNCTION(0x165ed0, "InitObjAnime__FPP6CFrameiP13OBJ_ANIME_SEQ", void, InitObjAnime3, (Pointer<int> frame3, int frameCount, Pointer<ObjAnimeSeq> objAnimeSeq))
    {
        int loops = frameCount;
        int frame = 0;
        if (objAnimeSeq->type < 0)
            return;
        if (loops >= 11)
            loops = 10;
        for (int frame2 = 0; turn(frame2 < 10); frame2++)
            objAnimeSeq->frames[frame2] = nullptr;
        for (int i = 0; turn(i < loops); i++)
        {
            Pointer<CFrame> frames(frame3[i]);
            if (frames)
            {
                if (objAnimeSeq->frameName[0])
                    objAnimeSeq->frames[frame] = CFrame_SearchFrame(frames, objAnimeSeq);
                else
                    objAnimeSeq->frames[frame] = frames;
                if (objAnimeSeq->frames[frame])
                    frame++;
            }
        }
        sceVu0CopyVector(AddressOf(objAnimeSeq, value[0]), AddressOf(objAnimeSeq, start[0]));
    }

    // InitObjAnime(CFrame **, int, EPARTS_FUNC_DATA *, OBJ_ANIME_SEQ *): it calls fptosi, strcpy, sceVu0CopyVector,
    // sceVu0SubVector, sceVu0ScaleVector, InitObjAnime.
    DC_FUNCTION(0x166010, "InitObjAnime__FPP6CFrameiP16EPARTS_FUNC_DATAP13OBJ_ANIME_SEQ", int, InitObjAnime4, (int frames, int frameCount, Pointer<EditPartFunction> editPartFunction, Pointer<ObjAnimeSeq> objAnimeSeq))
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
        InitObjAnime3(frames, frameCount, objAnimeSeq);
        if (z > 0)
            sceVu0CopyVector(AddressOf(objAnimeSeq, value[0]), AddressOf(editPartFunction, low));
        objAnimeSeq->word88 = editPartFunction->mapFlag;
        return 1;
    }

    // end_check(float, float, float): a leaf (no calls).
    DC_FUNCTION(0x166170, "end_check__Ffff", int, end_check, (Float now, Float end, Float speed2))
    {
        if (speed2 <= 0.0f)
        {
            if (now < end)
                return 1;
            return 0;
        }
        if (now <= end)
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
