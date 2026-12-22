// The town editor's thunder (rain and storm weathers): now and then a flash, the point light's colour pushed to
// white and faded back, and a thunderclap. Its counters left guest RAM for the native world (world.h: thunder...);
// these two routines are their only readers and writers. The light itself stays in guest RAM (0x1D19980: the
// colour before the first flash, 0x1D199C0: the colour now).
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
        constexpr uint32_t kRand = 0x1046f8, kSePlay = 0x15a6b0, kGetPLight = 0x12dcb0, kSetPLight = 0x12dc20;
        constexpr uint32_t kBefore = 0x1d19980, kLight = 0x1d199c0; // two rows of three colour words each

        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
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
        World &w = world();
        if (weather != 40 && weather != 50 && weather != 24)
            return;
        int frames = ground->moreParts[1].frames[0];
        if (frames)
            frames = CFrame_SearchFrame(frames, 0x29a298);
        if (!frames)
            return;
        if (!w.thunderSeen)
            MGGetPLight(kBefore, kLight);
        MGGetPLight(frame + 0x60, frame + 0x20);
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
                        *Pointer<uint32_t>((i2 << 2) + ((i << 4) + kLight)) = 0x437f0000;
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
        int i3 = 0;
        int n;
        int n2;
        int n3;
        Float f;
        for (;;)
        {
            if (i3 >= 2)
            {
                MGSetPLight(frame + 0x60, kLight);
                return;
            }
            loopTurned();
            for (int i4 = 0; turn(i4 < 3); i4++)
            {
                n = i3 << 4;
                n2 = i4 << 2;
                n3 = n2 + (n + kLight);
                *Pointer<uint32_t>(n3) = (asFloat(*Pointer<uint32_t>(n3)) - 6.0f).bits;
                f = asFloat(*Pointer<uint32_t>(n2 + (n + (frame + 0)) + 32));
                if (asFloat(*Pointer<uint32_t>(n3)) < f)
                    *Pointer<uint32_t>(n3) = f.bits;
            }
            i3++;
        }
    }

    // init_sound_src(): a leaf (no calls).
    DC_FUNCTION(0x171630, "init_sound_src__Fv", void, init_sound_src, ())
    {
        int i = 0;
        for (;;)
        {
            if (i >= 4)
                return;
            loopTurned();
            int n = i * 136;
            Pointer<SoundSrc>(n + 0x1d19720)->sound = -1;
            Member(SoundSrc, count, uint32_t(n + 0x1d19724)) = 0;
            i++;
        }
    }

    // get_sound_src(int): a leaf (no calls).
    DC_FUNCTION(0x171690, "get_sound_src__Fi", int, get_sound_src, (int a0))
    {
        for (int i = 0; turn(i < 4); i++)
        {
            Pointer<SoundSrc> soundSrc(i * 136 + 0x1d19720);
            if (a0 == soundSrc->sound)
                return soundSrc.address;
        }
        int i2 = 0;
        for (;;)
        {
            if (i2 >= 4)
                return 0;
            loopTurned();
            Pointer<SoundSrc> soundSrc2(i2 * 136 + 0x1d19720);
            if (int(soundSrc2->sound) < 0)
                return soundSrc2.address;
            i2++;
        }
    }

    // check_se_play(int): a leaf (no calls).
    DC_FUNCTION(0x171730, "check_se_play__Fi", int, check_se_play, (int a0))
    {
        if (a0 < 0)
            return 0;
        for (int i = 0; turn(i < 4); i++)
        {
            int n = i << 2;
            if (a0 == Element(EdSePlay, seNo, uint32_t(n + 0x1d19940)))
            {
                Element(EdSePlay, seen, uint32_t(n + 0x1d19950)) = 1;
                return 1;
            }
        }
        int i2 = 0;
        for (;;)
        {
            if (i2 >= 4)
                return -1;
            loopTurned();
            int n2 = i2 << 2;
            Pointer<EdSePlay> edSePlay2(n2 + 0x1d19940);
            if (int(edSePlay2->seNo[0]) < 0)
            {
                edSePlay2->seNo[0] = a0;
                Element(EdSePlay, seen, uint32_t(n2 + 0x1d19950)) = 1;
                return 0;
            }
            i2++;
        }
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
            int n = i << 2;
            Element(EdSePlay, seNo, uint32_t(n + 0x1d19940)) = -1;
            Element(EdSePlay, seen, uint32_t(n + 0x1d19950)) = 0;
            i++;
        }
    }

    // EdPlaySoundSrc(): it calls check_se_play, SndSePlay, SndSetSeVolf, SndSetSePanf, SndSeStop.
    DC_FUNCTION(0x171870, "EdPlaySoundSrc__Fv", void, EdPlaySoundSrc, ())
    {
        for (int i = 0; turn(i < 4); i++)
            Element(EdSePlay, seen, uint32_t((i << 2) + 0x1d19950)) = 0;
        int count;
        int n2;
        for (int i2 = 0; turn(i2 < 4); i2++)
        {
            int n = i2 * 136;
            int sound = Pointer<SoundSrc>(n + 0x1d19720)->sound;
            if (sound >= 0)
            {
                int check_se_play2 = check_se_play(sound);
                if (check_se_play2 >= 0)
                {
                    if (!check_se_play2)
                        SndSePlay(sound, 0, 0);
                    Float f = 0.0f;
                    int i3 = 0;
                    for (;;)
                    {
                        count = Member(SoundSrc, count, uint32_t(n + 0x1d19724));
                        if (i3 >= count)
                            break;
                        loopTurned();
                        f += asFloat(Element(SoundSrc, volumes, uint32_t((i3 << 2) + (n + 0x1d19728))));
                        i3++;
                    }
                    Float f2 = 0.0f;
                    for (int i4 = 0; turn(i4 < count); i4++)
                    {
                        n2 = i4 << 2;
                        f2 += asFloat(Element(SoundSrc, pans, uint32_t(n2 + (n + 0x1d19768)))) * asFloat(Element(SoundSrc, volumes, uint32_t(n2 + (n + 0x1d19728)))) / f;
                    }
                    if (f > 1.0f)
                        f = 1.0f;
                    SndSetSeVolf(sound, f, 0);
                    if (f2 > 1.0f)
                        f2 = 1.0f;
                    if (f2 < -1.0f)
                        f2 = -1.0f;
                    SndSetSePanf(sound, f2, 0);
                }
            }
        }
        int i5 = 0;
        for (;;)
        {
            if (i5 >= 4)
                return;
            loopTurned();
            int n3 = i5 << 2;
            if (!Element(EdSePlay, seen, uint32_t(n3 + 0x1d19950)))
            {
                Pointer<EdSePlay> edSePlay2(n3 + 0x1d19940);
                int seNo = edSePlay2->seNo[0];
                if (seNo >= 0)
                {
                    SndSeStop(seNo, 0);
                    edSePlay2->seNo[0] = -1;
                }
            }
            i5++;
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
            Pointer<EdSePlay> edSePlay2((i << 2) + 0x1d19940);
            int seNo = edSePlay2->seNo[0];
            if (seNo >= 0)
            {
                SndSeStop(seNo, 0);
                edSePlay2->seNo[0] = -1;
            }
            i++;
        }
    }

    // GetDistLine(float *, float *, float *, float *): it calls sceVu0SubVector, DistVector, sceVu0InnerProduct,
    // sceVu0CopyVector, sceVu0ScaleVector, sceVu0AddVector.
    DC_FUNCTION(0x171b70, "GetDistLine__FPfPfPfPf", Float, GetDistLine, (int a0, int a1, int a2, int a3))
    {
        Frame<0xa0> frame;
        sceVu0SubVector(frame + 0x60, a1, a0);
        sceVu0SubVector(frame + 0x70, a2, a0);
        sceVu0SubVector(frame + 0x90, frame + 0x70, frame + 0x60);
        Float distVector = DistVector(frame + 0x90);
        Float f = -sceVu0InnerProduct(frame + 0x60, frame + 0x90) / (distVector * distVector);
        if (f >= 0.0f && f <= 1.0f)
        {
            sceVu0ScaleVector(frame + 0x80, frame + 0x90, f);
            int n = frame + 0x80;
            sceVu0AddVector(n, frame + 0x60, n);
            sceVu0AddVector(a3, frame + 0x80, a0);
            return DistVector(frame + 0x80);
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
        Float f = a0;
        SndSetCamera2(a3, a4);
        init_sound_src();
        int i = 0;
        Pointer<CMapParts> mapParts3;
        Pointer<EditEffectInfo> effects;
        int kind;
        Float distLine;
        Float soundFar;
        Float soundNear;
        int fptosi2;
        int kind2;
        Pointer<SoundSrc> _sound_src;
        int count;
        for (;;)
        {
            if (i >= a2)
            {
                EdPlaySoundSrc();
                return;
            }
            loopTurned();
            int n = a1 + (i << 2);
            Pointer<CMapParts> mapParts(*Pointer<uint32_t>(n));
            if (mapParts)
            {
                int frames = mapParts->frames[0];
                if (frames)
                {
                    CMapParts_GetPosition(mapParts, frame + 0xa0);
                    CFrame_SetPosition(frames, frame + 0xa0);
                    Pointer<CMapParts> mapParts2(*Pointer<uint32_t>(n));
                    callAt<void>(Pointer<CObjectFrameVtbl>(mapParts2->vtable)->getRotationPtr, int(mapParts2.address), int(frame + 0xb0), Float(a0));
                    a0 = asFloat(Pointer<FVector>(frame + 0xb0)->x);
                    CFrame_SetRotation(frames, a0, asFloat(Member(FVector, y, frame + 0xb4)), asFloat(Member(FVector, z, frame + 0xb8)));
                    for (int i2 = 0; turn(i2 < 24); i2++)
                    {
                        mapParts3 = Pointer<CMapParts>((i2 << 2) + *Pointer<uint32_t>(n));
                        effects = Pointer<EditEffectInfo>(mapParts3->effects[0]);
                        if (mapParts3->effectUsed[0] && effects)
                        {
                            kind = effects->kind;
                            if ((kind == 7 || kind == 1 || kind == 2) && effects->frame)
                            {
                                a0 = f;
                                if (CheckEditEffect(effects, a0))
                                {
                                    CFrame_GetWorldPosition(effects->frame, frame + 0xc0, effects.address + 48);
                                    if (1.0f == asFloat(effects->scaleW))
                                    {
                                        CFrame_GetWorldPosition(effects->frame, frame + 0xd0, effects.address + 80);
                                        sceVu0CopyVector(frame + 0xe0, frame + 0xc0);
                                        distLine = GetDistLine(a3, frame + 0xe0, frame + 0xd0, frame + 0xc0);
                                    }
                                    else
                                        distLine = DistVector2(a3, frame + 0xc0);
                                    soundFar = asFloat(effects->soundFar);
                                    soundNear = asFloat(effects->soundNear);
                                    a0 = asFloat(effects->word60);
                                    fptosi2 = fptosi(a0);
                                    kind2 = effects->kind;
                                    if (kind2 == 1 || kind2 == 2)
                                    {
                                        fptosi2 = 54;
                                        soundNear = 20.0f;
                                        soundFar = 150.0f;
                                    }
                                    if (distLine <= soundFar)
                                    {
                                        _sound_src = Pointer<SoundSrc>(get_sound_src(fptosi2));
                                        if (_sound_src)
                                        {
                                            a0 = soundNear;
                                            SndGetVolPan(frame + 0xf0, frame + 0xf4, frame + 0xc0, a0, soundFar);
                                            _sound_src->sound = fptosi2;
                                            count = _sound_src->count;
                                            if (count < 16)
                                            {
                                                _sound_src->volumes[count] = Member(EdSetSoundSrcVolFrame, volume, frame + 0xf0);
                                                _sound_src->pans[int(_sound_src->count)] = Member(EdSetSoundSrcVolFrame, pan, frame + 0xf4);
                                                _sound_src->count++;
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                    if (*Pointer<uint32_t>(*Pointer<uint32_t>(n) + 280) == 2 && DistVector2(a3, frame + 0xa0) < 300.0f)
                    {
                        Pointer<SoundSrc> _sound_src2(get_sound_src(52));
                        if (_sound_src2)
                        {
                            a0 = 100.0f;
                            SndGetVolPan(frame + 0xf8, frame + 0xfc, frame + 0xa0, 100.0f, 300.0f);
                            _sound_src2->sound = 52;
                            int count2 = _sound_src2->count;
                            if (count2 < 16)
                            {
                                _sound_src2->volumes[count2] = Member(EdSetSoundSrcVolFrame, volume2, frame + 0xf8);
                                _sound_src2->pans[int(_sound_src2->count)] = Member(EdSetSoundSrcVolFrame, pan2, frame + 0xfc);
                                _sound_src2->count++;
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
        SndSePlay(*Pointer<uint32_t>((a0 << 2) + 0x266ef0), -1, 0);
    }

    // EdDoorCloseSe(int, float *): it calls SndSePlay.
    DC_FUNCTION(0x172160, "EdDoorCloseSe__FiPf", void, EdDoorCloseSe, (int a0, int a1))
    {
        if (a0 < 0)
            return;
        if (a0 >= 8)
            return;
        SndSePlay(*Pointer<uint32_t>((a0 << 2) + 0x266f10), -1, 0);
    }

    // EdGetDoorMotion(int, int): a leaf (no calls).
    DC_FUNCTION(0x1721c0, "EdGetDoorMotion__Fii", int, EdGetDoorMotion, (int a0, int a1))
    {
        if (a0 >= 0 && a0 < 8)
            return *Pointer<uint32_t>(((a1 != 0) << 2) + ((a0 << 3) + 0x266f30));
        return 0;
    }

    // EdSetDOFLevel(int): it calls ConvertTime.
    DC_FUNCTION(0x172210, "EdSetDOFLevel__Fi", void, EdSetDOFLevel, (int a0))
    {
        dof().level = a0;
        if (a0)
            return;
        dof().word00 = ConvertTime(0.0f).bits;
        dof().word04 = ConvertTime(24.0f).bits;
        dof().rangeNear = 0x43c80000;
        dof().rangeFar = 0x447a0000;
        dof().level = 2;
        dof().alpha = 64;
        dof().word18 = 0;
    }

    // EdSetDOF(DEPTH_OF_FIELD_INFO *): it calls EdSetDOFLevel.
    DC_FUNCTION(0x1722a0, "EdSetDOF__FP19DEPTH_OF_FIELD_INFO", void, EdSetDOF, (int a0))
    {
        int i = 0x1d19960;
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
        DepthOfField(0x1d19968, level, dof().alpha, dof().word18);
    }
}
