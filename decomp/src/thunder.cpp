// The town editor's thunder (rain and storm weathers): now and then a flash, the point light's colour pushed to
// white and faded back, and a thunderclap. Its counters left guest RAM for the native world (world.h: thunder...);
// these two routines are their only readers and writers. The light itself stays in guest RAM (0x1D19980: the
// colour before the first flash, 0x1D199C0: the colour now).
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
    { // two rows of three colour words each

    }

    // void EdInitThunderEffect(): no flash, none yet, the first in 60 frames.
    DC_FUNCTION(0x172350, "EdInitThunderEffect__Fv", void, EdInitThunderEffect, ())
    {
        World &w = world();
        w.thunderFlash = 0;
        w.thunderWait = 60;
        w.thunderSeen = 0;
    }

    // void EdThunderEffect(int weather, CEditGround *ground): for weathers 24, 40 and 50, with the ground's sky frame
    // ("0x29A298"): the light read (and kept the first time), then either a flash going on (the sky's state 1), or
    // when the wait is over a new one (the light made white, a clap of SE 67..72, SE 74 the first time, the next in
    // 10..209 frames; state 2). The counters run down and the light fades back by 6 a frame, to no less than it was.
    DC_FUNCTION(0x172370, "EdThunderEffect__FiP11CEditGround", void, EdThunderEffect, (int weather, Pointer<CEditGround> ground))
    {
        Frame<0xa0> frame;
        Pointer<FMatrix> matrix(frame + 0x20);
        Pointer<FMatrix> matrix2(frame + 0x60);
        World &w = world();
        if (weather != 40 && weather != 50 && weather != 24)
            return;
        int frames = ground->moreParts[1].frames[0].address;
        if (frames)
            frames = CFrame_SearchFrame(frames, 0x29a298 /* "inazuma" */);
        if (!frames)
            return;
        if (!w.thunderSeen)
            MGGetPLight(thd_light, thd_color);
        MGGetPLight(matrix2, matrix);
        if (w.thunderFlash > 0)
            *Pointer<uint16_t>(frames + 176) = 1;
        else
        {
            w.thunderFlash = 0;
            if (!w.thunderWait)
            {
                w.thunderFlash = 4;
                int i = 0;
                // The light made white: 255 in each of its two rows' three words.
                while (turn(i < 2))
                {
                    for (int i2 = 0; turn(i2 < 3); i2++)
                        thd_color[i2 + i * 4] = 0x437f0000;
                    i++;
                }
                SndSePlay(rand() % 6 + 67, -1, 0);
                if (!w.thunderSeen)
                {
                    SndSePlay(74, -1, 0);
                    w.thunderSeen = 1;
                }
                w.thunderWait = rand() % 200 + 10;
            }
            *Pointer<uint16_t>(frames + 176) = 2;
        }
        w.thunderFlash--;
        w.thunderWait--;
        int i = 0;
        for (;;)
        {
            if (i >= 2)
            {
                MGSetPLight(matrix2, thd_color);
                return;
            }
            loopTurned();
            for (int i2 = 0; turn(i2 < 3); i2++)
            {
                thd_color[i2 + i * 4] = (asFloat(thd_color[i2 + i * 4]) - 6.0f).bits;
                Float f2 = asFloat(*Pointer<uint32_t>(i2 * 4 + (i * 16 + (frame + 0)) + 32));
                if (asFloat(thd_color[i2 + i * 4]) < f2)
                    thd_color[i2 + i * 4] = f2.bits;
            }
            i++;
        }
    }

    // init_sound_src(): a leaf (no calls).
    DC_FUNCTION(0x171630, "init_sound_src__Fv", void, init_sound_src, ())
    {
        for (int i = 0; turn(i < 4); i++)
        {
            sound_src[i].sound = -1;
            sound_src[i].count = 0;
        }
    }

    // get_sound_src(int): a leaf (no calls).
    DC_FUNCTION(0x171690, "get_sound_src__Fi", int, get_sound_src, (int a0))
    {
        for (int i = 0; turn(i < 4); i++)
        {
            if (a0 == sound_src[i].sound)
                return (sound_src + i).address;
        }
        for (int i = 0; turn(i < 4); i++)
        {
            if (sound_src[i].sound < 0)
                return (sound_src + i).address;
        }
        return 0;
    }

    // check_se_play(int): a leaf (no calls).
    DC_FUNCTION(0x171730, "check_se_play__Fi", int, check_se_play, (int a0))
    {
        if (a0 < 0)
            return 0;
        for (int i = 0; turn(i < 4); i++)
        {
            if (a0 == Element(EdSePlay, seNo, i * 4 + now_play_se.address))
            {
                Element(EdSePlay, seen, i * 4 + now_play_se_flag.address) = 1;
                return 1;
            }
        }
        for (int i = 0; turn(i < 4); i++)
        {
            if (Element(EdSePlay, seNo, i * 4 + now_play_se.address) < 0)
            {
                Element(EdSePlay, seNo, i * 4 + now_play_se.address) = a0;
                Element(EdSePlay, seen, i * 4 + now_play_se_flag.address) = 1;
                return 0;
            }
        }
        return -1;
    }

    // EdInitSoundSrc(): it calls init_sound_src.
    DC_FUNCTION(0x171800, "EdInitSoundSrc__Fv", void, EdInitSoundSrc, ())
    {
        int i = 0;
        for (;;)
        {
            if (i >= 4)
            {
                init_sound_src();
                return;
            }
            loopTurned();
            Element(EdSePlay, seNo, i * 4 + now_play_se.address) = -1;
            Element(EdSePlay, seen, i * 4 + now_play_se_flag.address) = 0;
            i++;
        }
    }

    // EdPlaySoundSrc(): it calls check_se_play, SndSePlay, SndSetSeVolf, SndSetSePanf, SndSeStop.
    DC_FUNCTION(0x171870, "EdPlaySoundSrc__Fv", void, EdPlaySoundSrc, ())
    {
        for (int i = 0; turn(i < 4); i++)
            Element(EdSePlay, seen, i * 4 + now_play_se_flag.address) = 0;
        int count2;
        for (int i = 0; turn(i < 4); i++)
        {
            int sound2 = sound_src[i].sound;
            if (sound2 >= 0)
            {
                int check_se_play2 = check_se_play(sound2);
                if (check_se_play2 >= 0)
                {
                    if (!check_se_play2)
                        SndSePlay(sound2, 0, 0);
                    Float f2 = 0.0f;
                    int i2 = 0;
                    for (;;)
                    {
                        count2 = sound_src[i].count;
                        if (i2 >= count2)
                            break;
                        loopTurned();
                        f2 += sound_src[i].volumes[i2];
                        i2++;
                    }
                    Float f3 = 0.0f;
                    for (int i3 = 0; turn(i3 < count2); i3++)
                        f3 += sound_src[i].pans[i3] * sound_src[i].volumes[i3] / f2;
                    if (f2 > 1.0f)
                        f2 = 1.0f;
                    SndSetSeVolf(sound2, f2, 0);
                    if (f3 > 1.0f)
                        f3 = 1.0f;
                    if (f3 < -1.0f)
                        f3 = -1.0f;
                    SndSetSePanf(sound2, f3, 0);
                }
            }
        }
        for (int i = 0; turn(i < 4); i++)
        {
            if (!Element(EdSePlay, seen, i * 4 + now_play_se_flag.address))
            {
                int seNo = Element(EdSePlay, seNo, i * 4 + now_play_se.address);
                if (seNo >= 0)
                {
                    SndSeStop(seNo, 0);
                    Element(EdSePlay, seNo, i * 4 + now_play_se.address) = -1;
                }
            }
        }
    }

    // EdStopSoundSrc(): it calls SndSeStop.
    DC_FUNCTION(0x171ad0, "EdStopSoundSrc__Fv", void, EdStopSoundSrc, ())
    {
        int i = 0;
        for (;;)
        {
            if (i >= 4)
            {
                SndSeStop(54, 0);
                SndSeStop(52, 0);
                return;
            }
            loopTurned();
            int seNo = Element(EdSePlay, seNo, i * 4 + now_play_se.address);
            if (seNo >= 0)
            {
                SndSeStop(seNo, 0);
                Element(EdSePlay, seNo, i * 4 + now_play_se.address) = -1;
            }
            i++;
        }
    }

    // GetDistLine(float *, float *, float *, float *): it calls sceVu0SubVector, DistVector, sceVu0InnerProduct,
    // sceVu0CopyVector, sceVu0ScaleVector, sceVu0AddVector.
    DC_FUNCTION(0x171b70, "GetDistLine__FPfPfPfPf", Float, GetDistLine, (int a0, int a1, int a2, int a3))
    {
        Frame<0xa0> frame;
        Pointer<FVector> vector(frame + 0x60);
        Pointer<FVector> vector2(frame + 0x70);
        Pointer<FVector> vector3(frame + 0x80);
        Pointer<FVector> vector4(frame + 0x90);
        sceVu0SubVector(vector, a1, a0);
        sceVu0SubVector(vector2, a2, a0);
        sceVu0SubVector(vector4, vector2, vector);
        Float distVector = DistVector(vector4);
        Float f2 = -sceVu0InnerProduct(vector, vector4) / (distVector * distVector);
        if (f2 >= 0.0f && f2 <= 1.0f)
        {
            sceVu0ScaleVector(vector3, vector4, f2);
            sceVu0AddVector(vector3, vector, vector3);
            sceVu0AddVector(a3, vector3, a0);
            return DistVector(vector3);
        }
        Float distVector2 = DistVector2(a0, a1);
        Float distVector22 = DistVector2(a0, a2);
        if (distVector2 < distVector22)
        {
            sceVu0CopyVector(a3, a1);
            return distVector2;
        }
        sceVu0CopyVector(a3, a2);
        return distVector22;
    }

    // EdSetSoundSrcVol(float, CMapParts **, int, float *, float *): it calls SndSetCamera, init_sound_src,
    // CMapParts::GetPosition, CFrame::SetPosition, CFrame::SetRotation, CheckEditEffect, CFrame::GetWorldPosition,
    // sceVu0CopyVector and others.
    DC_FUNCTION(0x171d20, "EdSetSoundSrcVol__FfPP9CMapPartsiPfPf", void, EdSetSoundSrcVol, (Float a0, int a1, int a2, int a3, int a4))
    {
        Frame<0x100> frame;
        Pointer<EdSetSoundSrcVolFrame> edSetSoundSrcVolFrame(frame + 0x0);
        Pointer<FVector> vector(frame + 0xa0);
        Pointer<FVector> vector2(frame + 0xb0);
        Pointer<FVector> vector3(frame + 0xc0);
        Pointer<FVector> vector4(frame + 0xd0);
        Pointer<FVector> vector5(frame + 0xe0);
        Float f2 = a0;
        SndSetCamera2(a3, a4);
        init_sound_src();
        int i = 0;
        Float distLine;
        for (;;)
        {
            if (i >= a2)
            {
                EdPlaySoundSrc();
                return;
            }
            loopTurned();
            Pointer<CMapParts> mapParts(*Pointer<uint32_t>(a1 + i * 4));
            if (mapParts)
            {
                int frames = mapParts->frames[0].address;
                if (frames)
                {
                    CMapParts_GetPosition(mapParts, vector);
                    CFrame_SetPosition(frames, vector);
                    Pointer<CMapParts> mapParts2(*Pointer<uint32_t>(a1 + i * 4));
                    callAt<void>(mapParts2->vtable->getRotationPtr, mapParts2, vector2, Float(a0));
                    a0 = vector2->x;
                    CFrame_SetRotation(frames, a0, vector2->y, vector2->z);
                    for (int i2 = 0; turn(i2 < 24); i2++)
                    {
                        Pointer<CMapParts> mapParts3((i2 << 2) + *Pointer<uint32_t>(a1 + i * 4));
                        Pointer<EditEffectInfo> effects = mapParts3->effects[0];
                        if (mapParts3->effectUsed[0] && effects)
                        {
                            int kind = effects->kind;
                            if ((kind == 7 || kind == 1 || kind == 2) && effects->frame)
                            {
                                a0 = f2;
                                if (CheckEditEffect(effects, a0))
                                {
                                    CFrame_GetWorldPosition(effects->frame, vector3, AddressOf(effects, gap024[12]));
                                    if (1.0f == effects->scaleW)
                                    {
                                        CFrame_GetWorldPosition(effects->frame, vector4, AddressOf(effects, scaleX));
                                        sceVu0CopyVector(vector5, vector3);
                                        distLine = GetDistLine(a3, vector5, vector4, vector3);
                                    }
                                    else
                                        distLine = DistVector2(a3, vector3);
                                    Float soundFar = effects->soundFar;
                                    Float soundNear = effects->soundNear;
                                    a0 = effects->word60;
                                    int fptosi2 = fptosi(a0);
                                    int kind2 = effects->kind;
                                    if (kind2 == 1 || kind2 == 2)
                                    {
                                        fptosi2 = 54;
                                        soundNear = 20.0f;
                                        soundFar = 150.0f;
                                    }
                                    if (distLine <= soundFar)
                                    {
                                        Pointer<SoundSrc> _sound_src(get_sound_src(fptosi2));
                                        if (_sound_src)
                                        {
                                            a0 = soundNear;
                                            SndGetVolPan(AddressOf(edSetSoundSrcVolFrame, volume), AddressOf(edSetSoundSrcVolFrame, pan), vector3, a0, soundFar);
                                            _sound_src->sound = fptosi2;
                                            int count2 = _sound_src->count;
                                            if (count2 < 16)
                                            {
                                                _sound_src->volumes[count2] = edSetSoundSrcVolFrame->volume;
                                                _sound_src->pans[int(_sound_src->count)] = edSetSoundSrcVolFrame->pan;
                                                _sound_src->count++;
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                    if (*Pointer<uint32_t>(*Pointer<uint32_t>(a1 + i * 4) + 280) == 2 && DistVector2(a3, vector) < 300.0f)
                    {
                        Pointer<SoundSrc> _sound_src(get_sound_src(52));
                        if (_sound_src)
                        {
                            a0 = 100.0f;
                            SndGetVolPan(AddressOf(edSetSoundSrcVolFrame, volume2), AddressOf(edSetSoundSrcVolFrame, pan2), vector, 100.0f, 300.0f);
                            _sound_src->sound = 52;
                            int count2 = _sound_src->count;
                            if (count2 < 16)
                            {
                                _sound_src->volumes[count2] = edSetSoundSrcVolFrame->volume2;
                                _sound_src->pans[int(_sound_src->count)] = edSetSoundSrcVolFrame->pan2;
                                _sound_src->count++;
                            }
                        }
                    }
                }
            }
            i++;
        }
    }

    // EdDoorOpenSe(int, float *): it calls SndSePlay.
    DC_FUNCTION(0x172100, "EdDoorOpenSe__FiPf", void, EdDoorOpenSe, (int a0, int a1))
    {
        if (a0 < 0)
            return;
        if (a0 >= 8)
            return;
        SndSePlay(se_open[a0], -1, 0);
    }

    // EdDoorCloseSe(int, float *): it calls SndSePlay.
    DC_FUNCTION(0x172160, "EdDoorCloseSe__FiPf", void, EdDoorCloseSe, (int a0, int a1))
    {
        if (a0 < 0)
            return;
        if (a0 >= 8)
            return;
        SndSePlay(se_close[a0], -1, 0);
    }

    // EdGetDoorMotion(int, int): a leaf (no calls).
    DC_FUNCTION(0x1721c0, "EdGetDoorMotion__Fii", int, EdGetDoorMotion, (int a0, int a1))
    {
        if (a0 >= 0 && a0 < 8)
            return motion[(a1 != 0) + a0 * 2];
        return 0;
    }

    // EdSetDOFLevel(int): it calls ConvertTime.
    DC_FUNCTION(0x172210, "EdSetDOFLevel__Fi", void, EdSetDOFLevel, (int a0))
    {
        dof().level = a0;
        if (a0)
            return;
        dof().word00 = ConvertTime(0.0f);
        dof().word04 = ConvertTime(24.0f);
        dof().rangeNear = 400.0f;
        dof().rangeFar = 1000.0f;
        dof().level = 2;
        dof().alpha = 64;
        dof().word18 = 0;
    }

    // EdSetDOF(DEPTH_OF_FIELD_INFO *): it calls EdSetDOFLevel.
    DC_FUNCTION(0x1722a0, "EdSetDOF__FP19DEPTH_OF_FIELD_INFO", void, EdSetDOF, (int a0))
    {
        int i = g_dof.address;
        int i2 = 7;
        int i3 = a0;
        do
        {
            int n = *Pointer<uint32_t>(i3);
            i3 += 4;
            i2--;
            *Pointer<uint32_t>(i) = n;
            i += 4;
            if (i2 <= 0)
            {
                EdSetDOFLevel(*Pointer<uint32_t>(a0 + 16));
                return;
            }
        } while (turn(true));
    }

    // EdDrawDOF(int): it calls DepthOfField.
    DC_FUNCTION(0x1722f0, "EdDrawDOF__Fi", void, EdDrawDOF, (int a0))
    {
        int level = dof().level;
        if (level < 0)
            return;
        if (a0 < level)
            level = a0;
        DepthOfField(AddressOf(g_dof, rangeNear), level, dof().alpha, dof().word18);
    }
}
