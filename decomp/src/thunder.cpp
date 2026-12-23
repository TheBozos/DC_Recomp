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
        Pointer<FMatrix> color(frame + 0x20);
        Pointer<FMatrix> light(frame + 0x60);
        World &w = world();
        if (weather != 40 && weather != 50 && weather != 24)
            return;
        Pointer<CFrame> frames = ground->moreParts[1].frames[0];
        if (frames)
            frames = CFrame_SearchFrame(frames, "inazuma");
        if (!frames)
            return;
        if (!w.thunderSeen)
            MGGetPLight(thd_light, thd_color);
        MGGetPLight(light, color);
        if (w.thunderFlash > 0)
            frames->attr.drawFlags = 1;
        else
        {
            w.thunderFlash = 0;
            if (!w.thunderWait)
            {
                w.thunderFlash = 4;
                int i = 0;
                // The light made white: 255 in each of its two rows' three words.
                for (; turn(i < 2); i++)
                {
                    for (int i2 = 0; turn(i2 < 3); i2++)
                        thd_color[i2 + i * 4] = 0x437f0000;
                }
                SndSePlay(rand() % 6 + 67, -1, 0);
                if (!w.thunderSeen)
                {
                    SndSePlay(74, -1, 0);
                    w.thunderSeen = 1;
                }
                w.thunderWait = rand() % 200 + 10;
            }
            frames->attr.drawFlags = 2;
        }
        w.thunderFlash--;
        w.thunderWait--;
        for (int i = 0; turn(i < 2); i++)
        {
            for (int i2 = 0; turn(i2 < 3); i2++)
            {
                thd_color[i2 + i * 4] = (asFloat(thd_color[i2 + i * 4]) - 6.0f).bits;
                Float target = asFloat(*Pointer<uint32_t>(i2 * 4 + (i * 16 + (frame + 0)) + 32));
                if (asFloat(thd_color[i2 + i * 4]) < target)
                    thd_color[i2 + i * 4] = target.bits;
            }
        }
        MGSetPLight(light, thd_color);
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
    DC_FUNCTION(0x171690, "get_sound_src__Fi", Pointer<SoundSrc>, get_sound_src, (int sound2))
    {
        for (int i = 0; turn(i < 4); i++)
        {
            if (sound2 == sound_src[i].sound)
                return sound_src + i;
        }
        for (int i = 0; turn(i < 4); i++)
        {
            if (sound_src[i].sound < 0)
                return sound_src + i;
        }
        return nullptr;
    }

    // check_se_play(int): a leaf (no calls).
    DC_FUNCTION(0x171730, "check_se_play__Fi", int, check_se_play, (int seNo))
    {
        if (seNo < 0)
            return 0;
        for (int i = 0; turn(i < 4); i++)
        {
            if (seNo == now_play_se[i])
            {
                now_play_se_flag[i] = 1;
                return 1;
            }
        }
        for (int i = 0; turn(i < 4); i++)
        {
            if (now_play_se[i] < 0)
            {
                now_play_se[i] = seNo;
                now_play_se_flag[i] = 1;
                return 0;
            }
        }
        return -1;
    }

    // EdInitSoundSrc(): it calls init_sound_src.
    DC_FUNCTION(0x171800, "EdInitSoundSrc__Fv", void, EdInitSoundSrc, ())
    {
        for (int i = 0; turn(i < 4); i++)
        {
            now_play_se[i] = -1;
            now_play_se_flag[i] = 0;
        }
        init_sound_src();
    }

    // EdPlaySoundSrc(): it calls check_se_play, SndSePlay, SndSetSeVolf, SndSetSePanf, SndSeStop.
    DC_FUNCTION(0x171870, "EdPlaySoundSrc__Fv", void, EdPlaySoundSrc, ())
    {
        for (int i = 0; turn(i < 4); i++)
            now_play_se_flag[i] = 0;
        int count;
        for (int i = 0; turn(i < 4); i++)
        {
            int sound = sound_src[i].sound;
            if (sound >= 0)
            {
                int check_se_play2 = check_se_play(sound);
                if (check_se_play2 >= 0)
                {
                    if (!check_se_play2)
                        SndSePlay(sound, 0, 0);
                    Float volume = 0.0f;
                    int volume2 = 0;
                    for (;;)
                    {
                        count = sound_src[i].count;
                        if (volume2 >= count)
                            break;
                        loopTurned();
                        volume += sound_src[i].volumes[volume2];
                        volume2++;
                    }
                    Float pan = 0.0f;
                    for (int pan2 = 0; turn(pan2 < count); pan2++)
                        pan += sound_src[i].pans[pan2] * sound_src[i].volumes[pan2] / volume;
                    if (volume > 1.0f)
                        volume = 1.0f;
                    SndSetSeVolf(sound, volume, 0);
                    if (pan > 1.0f)
                        pan = 1.0f;
                    if (pan < -1.0f)
                        pan = -1.0f;
                    SndSetSePanf(sound, pan, 0);
                }
            }
        }
        for (int i = 0; turn(i < 4); i++)
        {
            if (!now_play_se_flag[i])
            {
                int seNo = now_play_se[i];
                if (seNo >= 0)
                {
                    SndSeStop(seNo, 0);
                    now_play_se[i] = -1;
                }
            }
        }
    }

    // EdStopSoundSrc(): it calls SndSeStop.
    DC_FUNCTION(0x171ad0, "EdStopSoundSrc__Fv", void, EdStopSoundSrc, ())
    {
        for (int i = 0; turn(i < 4); i++)
        {
            int seNo = now_play_se[i];
            if (seNo >= 0)
            {
                SndSeStop(seNo, 0);
                now_play_se[i] = -1;
            }
        }
        SndSeStop(54, 0);
        SndSeStop(52, 0);
    }

    // GetDistLine(float *, float *, float *, float *): it calls sceVu0SubVector, DistVector, sceVu0InnerProduct,
    // sceVu0CopyVector, sceVu0ScaleVector, sceVu0AddVector.
    DC_FUNCTION(0x171b70, "GetDistLine__FPfPfPfPf", Float, GetDistLine, (Pointer<Float> point, Pointer<Float> lineA, Pointer<Float> lineB, Pointer<Float> nearest))
    {
        Frame<0xa0> frame;
        Pointer<FVector> delta(frame + 0x60);
        Pointer<FVector> delta2(frame + 0x70);
        Pointer<FVector> vector(frame + 0x80);
        Pointer<FVector> delta3(frame + 0x90);
        sceVu0SubVector(delta, lineA, point);
        sceVu0SubVector(delta2, lineB, point);
        sceVu0SubVector(delta3, delta2, delta);
        Float distance = DistVector(delta3);
        Float sceVu0InnerProduct2 = -sceVu0InnerProduct(delta, delta3) / (distance * distance);
        if (sceVu0InnerProduct2 >= 0.0f && sceVu0InnerProduct2 <= 1.0f)
        {
            sceVu0ScaleVector(vector, delta3, sceVu0InnerProduct2);
            sceVu0AddVector(vector, delta, vector);
            sceVu0AddVector(nearest, vector, point);
            return DistVector(vector);
        }
        distance = DistVector2(point, lineA);
        Float distance2 = DistVector2(point, lineB);
        if (distance < distance2)
        {
            sceVu0CopyVector(nearest, lineA);
            return distance;
        }
        sceVu0CopyVector(nearest, lineB);
        return distance2;
    }

    // EdSetSoundSrcVol(float, CMapParts **, int, float *, float *): it calls SndSetCamera, init_sound_src,
    // CMapParts::GetPosition, CFrame::SetPosition, CFrame::SetRotation, CheckEditEffect, CFrame::GetWorldPosition,
    // sceVu0CopyVector and others.
    DC_FUNCTION(0x171d20, "EdSetSoundSrcVol__FfPP9CMapPartsiPfPf", void, EdSetSoundSrcVol, (Float x, Pointer<int> values, int interiorPartsNum, Pointer<Float> cameraPos, Pointer<Float> cameraDir))
    {
        Frame<0x100> frame;
        Pointer<EdSetSoundSrcVolFrame> edSetSoundSrcVolFrame(frame + 0x0);
        Pointer<FVector> position(frame + 0xa0);
        Pointer<FVector> xyz(frame + 0xb0);
        Pointer<FVector> worldPos(frame + 0xc0);
        Pointer<FVector> worldPos2(frame + 0xd0);
        Pointer<FVector> vector(frame + 0xe0);
        Float now = x;
        SndSetCamera2(cameraPos, cameraDir);
        init_sound_src();
        int i = 0;
        Float distLine;
        for (; turn(i < interiorPartsNum); i++)
        {
            Pointer<CMapParts> mapParts(values[i]);
            if (mapParts)
            {
                Pointer<CFrame> frame2 = mapParts->frames[0];
                if (frame2)
                {
                    CMapParts_GetPosition(mapParts, position);
                    CFrame_SetPosition(frame2, position);
                    mapParts = Pointer<CMapParts>(values[i]);
                    mapParts->vtable->getRotationPtr(mapParts, xyz);
                    x = xyz->x;
                    CFrame_SetRotation(frame2, x, xyz->y, xyz->z);
                    for (int effect = 0; turn(effect < 24); effect++)
                    {
                        mapParts = Pointer<CMapParts>(values[i]);
                        Pointer<EditEffectInfo> effects = mapParts->effects[effect];
                        if (mapParts->effectUsed[effect] && effects)
                        {
                            int kind = effects->kind;
                            if ((kind == 7 || kind == 1 || kind == 2) && effects->frame && CheckEditEffect(effects, now))
                            {
                                CFrame_GetWorldPosition(effects->frame, worldPos, AddressOf(effects, position));
                                if (1.0f == effects->scale.w)
                                {
                                    CFrame_GetWorldPosition(effects->frame, worldPos2, AddressOf(effects, scale));
                                    sceVu0CopyVector(vector, worldPos);
                                    distLine = GetDistLine(cameraPos, vector, worldPos2, worldPos);
                                }
                                else
                                    distLine = DistVector2(cameraPos, worldPos);
                                Float soundFar = effects->params.z;
                                Float soundNear = effects->params.y;
                                x = effects->params.x;
                                int sound = fptosi(x);
                                kind = effects->kind;
                                if (kind == 1 || kind == 2)
                                {
                                    sound = 54;
                                    soundNear = 20.0f;
                                    soundFar = 150.0f;
                                }
                                if (distLine <= soundFar)
                                {
                                    Pointer<SoundSrc> _sound_src = get_sound_src(sound);
                                    if (_sound_src)
                                    {
                                        x = soundNear;
                                        SndGetVolPan(AddressOf(edSetSoundSrcVolFrame, volume), AddressOf(edSetSoundSrcVolFrame, pan), worldPos, x, soundFar);
                                        _sound_src->sound = sound;
                                        int count = _sound_src->count;
                                        if (count < 16)
                                        {
                                            _sound_src->volumes[count] = edSetSoundSrcVolFrame->volume;
                                            _sound_src->pans[int(_sound_src->count)] = edSetSoundSrcVolFrame->pan;
                                            _sound_src->count++;
                                        }
                                    }
                                }
                            }
                        }
                    }
                    if (*Pointer<uint32_t>(values[i] + 280) == 2 && DistVector2(cameraPos, position) < 300.0f)
                    {
                        Pointer<SoundSrc> _sound_src = get_sound_src(52);
                        if (_sound_src)
                        {
                            x = 100.0f;
                            SndGetVolPan(AddressOf(edSetSoundSrcVolFrame, volume2), AddressOf(edSetSoundSrcVolFrame, pan2), position, 100.0f, 300.0f);
                            _sound_src->sound = 52;
                            int count = _sound_src->count;
                            if (count < 16)
                            {
                                _sound_src->volumes[count] = edSetSoundSrcVolFrame->volume2;
                                _sound_src->pans[int(_sound_src->count)] = edSetSoundSrcVolFrame->pan2;
                                _sound_src->count++;
                            }
                        }
                    }
                }
            }
        }
        EdPlaySoundSrc();
    }

    // EdDoorOpenSe(int, float *): it calls SndSePlay.
    DC_FUNCTION(0x172100, "EdDoorOpenSe__FiPf", void, EdDoorOpenSe, (int doorKind, Pointer<Float> position))
    {
        if (doorKind < 0)
            return;
        if (doorKind >= 8)
            return;
        SndSePlay(se_open[doorKind], -1, 0);
    }

    // EdDoorCloseSe(int, float *): it calls SndSePlay.
    DC_FUNCTION(0x172160, "EdDoorCloseSe__FiPf", void, EdDoorCloseSe, (int doorKind, Pointer<Float> unused))
    {
        if (doorKind < 0)
            return;
        if (doorKind >= 8)
            return;
        SndSePlay(se_close[doorKind], -1, 0);
    }

    // EdGetDoorMotion(int, int): a leaf (no calls).
    DC_FUNCTION(0x1721c0, "EdGetDoorMotion__Fii", int, EdGetDoorMotion, (int doorKind, int closing))
    {
        if (doorKind >= 0 && doorKind < 8)
            return motion[(closing != 0) + doorKind * 2];
        return 0;
    }

    // EdSetDOFLevel(int): it calls ConvertTime.
    DC_FUNCTION(0x172210, "EdSetDOFLevel__Fi", void, EdSetDOFLevel, (int level))
    {
        dof().level = level;
        if (level)
            return;
        dof().word00 = ConvertTime(0.0f);
        dof().word04 = ConvertTime(24.0f);
        dof().rangeNear = 400.0f;
        dof().rangeFar = 1000.0f;
        dof().level = 2;
        dof().alpha = 64;
        dof().lastArg = 0;
    }

    // EdSetDOF(DEPTH_OF_FIELD_INFO *): it calls EdSetDOFLevel.
    DC_FUNCTION(0x1722a0, "EdSetDOF__FP19DEPTH_OF_FIELD_INFO", void, EdSetDOF, (Pointer<int> dof))
    {
        Pointer<int> words = g_dof.as<int>();
        int i = 7;
        Pointer<int> words2 = dof;
        for (;; loopTurned())
        {
            int saved = *words2;
            words2++;
            i--;
            *words = saved;
            words++;
            if (i <= 0)
            {
                EdSetDOFLevel(dof[4]);
                return;
            }
        }
    }

    // EdDrawDOF(int): it calls DepthOfField.
    DC_FUNCTION(0x1722f0, "EdDrawDOF__Fi", void, EdDrawDOF, (int maxLevel))
    {
        int level = dof().level;
        if (level < 0)
            return;
        if (maxLevel < level)
            level = maxLevel;
        DepthOfField(AddressOf(g_dof, rangeNear), level, dof().alpha, dof().lastArg);
    }
}
