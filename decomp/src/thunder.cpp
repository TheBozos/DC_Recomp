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
    DC_ROUTINE(0x172370, "EdThunderEffect__FiP11CEditGround", calls, none)
    {
        auto &r = call.ctx->r;
        auto &fu = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1723c8: goto searched;
        case 0x1723f8: goto kept;
        case 0x172408: goto read;
        case 0x172448: goto whiteRow;
        case 0x172454: goto white;
        case 0x17249c: goto clap;
        case 0x1724c4: goto clapped;
        case 0x1724e4: goto first;
        case 0x1724f4: goto waited;
        case 0x17253c: goto fadeRow;
        case 0x172548: goto fade;
        case 0x1725d0: goto done;
        default: break;
        }
        call.open(0xa0, saves);
        r[3].ud[0] = 0x28;
        if (r[4].ud[0] != r[3].ud[0])
        {
            r[3].ud[0] = 0x32;
            if (r[4].ud[0] != r[3].ud[0])
            {
                r[3].ud[0] = 0x18;
                if (r[4].ud[0] != r[3].ud[0])
                    goto done;
            }
        }
        r[1].ud[0] = sx(r[5].uw[0] + 0x10000u);
        r[16].ud[0] = sx(DC_MEMBER(CEditGround, moreParts[1].frames[0], call.ram, r[1].uw[0] + 0x6290)); // the ground's frame
        if (r[16].ud[0] != 0)
        {
            r[4] = r[16];
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = sx(0x29a298);
            if (call.callGuest(8, 0x128700, 0x1723c8)) // CFrame::SearchFrame
                return;
        searched:
            r[16] = r[2];
        }
        if (r[16].ud[0] != 0)
        {
            r[2].ud[0] = sx(static_cast<uint32_t>(w.thunderSeen));
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = 0x1d20000;
                r[4].ud[0] = sx(kBefore);
                r[2].ud[0] = 0x1d20000;
                r[5].ud[0] = sx(kLight);
                if (call.callGuest(8, kGetPLight, 0x1723f8))
                    return;
            }
        kept:
            r[4].ud[0] = sx(call.sp() + 0x60);
            r[5].ud[0] = sx(call.sp() + 0x20);
            if (call.callGuest(8, kGetPLight, 0x172408))
                return;
        read:
            r[2].ud[0] = sx(static_cast<uint32_t>(w.thunderFlash));
            if (sd(r[2].ud[0]) > 0)
            {
                r[2].ud[0] = 1;
                *Ptr<uint16_t>{call.ram, r[16].uw[0] + 0xb0} = 1;
            }
            else
            {
                w.thunderFlash = 0;
                r[2].ud[0] = sx(static_cast<uint32_t>(w.thunderWait));
                if (r[2].ud[0] == 0)
                {
                    r[2].ud[0] = 4;
                    w.thunderFlash = 4;
                    r[5] = r[0];
                    // The light made white: 255 in each of its two rows' three words.
                    goto whiteRows;
                    for (;;)
                    {
                    white:
                        r[4].ud[0] = 0x437f0000;
                        r[2].ud[0] = 0x1d20000;
                        r[2].ud[0] = sx(kLight);
                        r[3].ud[0] = sx(r[2].uw[0] + (r[5].uw[0] << 4));
                        r[2].ud[0] = sx((r[6].uw[0] << 2) + r[3].uw[0]);
                        word(call, r[2].uw[0]) = r[4].uw[0];
                        r[6].ud[0] = sx(r[6].uw[0] + 1);
                    whiteCells:
                        r[2].ud[0] = sd(r[6].ud[0]) < 3 ? 1 : 0;
                        if (r[2].ud[0] == 0)
                            break;
                        if (call.checkpoint(32, 0x172454))
                            return;
                    }
                    r[5].ud[0] = sx(r[5].uw[0] + 1);
                whiteRows:
                    r[2].ud[0] = sd(r[5].ud[0]) < 2 ? 1 : 0;
                    if (r[2].ud[0] != 0)
                    {
                        if (call.checkpoint(32, 0x172448))
                            return;
                    whiteRow:
                        r[6] = r[0];
                        goto whiteCells;
                    }
                    if (call.callGuest(8, kRand, 0x17249c))
                        return;
                clap:
                    r[3].ud[0] = 6;
                    bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
                    r[2].ud[0] = call.ctx->hi;
                    r[4].ud[0] = sx(r[2].uw[0] + 0x43);
                    r[5].ud[0] = sx(0xffffffffu);
                    r[6] = r[0];
                    if (call.callGuest(8, kSePlay, 0x1724c4))
                        return;
                clapped:
                    r[2].ud[0] = sx(static_cast<uint32_t>(w.thunderSeen));
                    if (r[2].ud[0] == 0)
                    {
                        r[4].ud[0] = 0x4a;
                        r[5].ud[0] = sx(0xffffffffu);
                        r[6] = r[0];
                        if (call.callGuest(8, kSePlay, 0x1724e4))
                            return;
                    first:
                        r[2].ud[0] = 1;
                        w.thunderSeen = 1;
                    }
                    if (call.callGuest(8, kRand, 0x1724f4))
                        return;
                waited:
                    r[3].ud[0] = 0xc8;
                    bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
                    r[2].ud[0] = call.ctx->hi;
                    r[2].ud[0] = sx(r[2].uw[0] + 0xa);
                    w.thunderWait = static_cast<int32_t>(r[2].uw[0]);
                }
                r[2].ud[0] = 2;
                *Ptr<uint16_t>{call.ram, r[16].uw[0] + 0xb0} = 2;
            }
            w.thunderFlash = static_cast<int32_t>(static_cast<uint32_t>(w.thunderFlash) - 1);
            r[2].ud[0] = sx(static_cast<uint32_t>(w.thunderWait) - 1);
            w.thunderWait = static_cast<int32_t>(r[2].uw[0]);
            r[3] = r[0];
            // The fade: each colour word down by 6, but not below the light read this frame (sp + 0x20).
            goto fadeRows;
            for (;;)
            {
            fade:
                r[6].ud[0] = sx(r[3].uw[0] << 4);
                r[2].ud[0] = 0x1d20000;
                r[2].ud[0] = sx(kLight);
                r[5].ud[0] = sx(r[4].uw[0] << 2);
                r[7].ud[0] = sx(r[5].uw[0] + (r[2].uw[0] + r[6].uw[0]));
                fu[1] = word(call, r[7].uw[0]);
                r[2].ud[0] = 0x40c00000;
                fu[0] = 0x40c00000;
                fu[0] = bozo::fsub(call.ctx, fu[1], fu[0]);
                word(call, r[7].uw[0]) = fu[0];
                r[2].ud[0] = sx(r[5].uw[0] + (r[6].uw[0] + call.sp()));
                fu[1] = word(call, r[2].uw[0] + 0x20);
                fu[0] = word(call, r[7].uw[0]);
                bozo::fcompare(call.ctx, bozo::ps2f::lt(fu[0], fu[1]));
                if (bozo::fcond(call.ctx))
                    word(call, r[7].uw[0]) = fu[1];
                r[4].ud[0] = sx(r[4].uw[0] + 1);
            fadeCells:
                r[2].ud[0] = sd(r[4].ud[0]) < 3 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x172548))
                    return;
            }
            r[3].ud[0] = sx(r[3].uw[0] + 1);
        fadeRows:
            r[2].ud[0] = sd(r[3].ud[0]) < 2 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x17253c))
                    return;
            fadeRow:
                r[4] = r[0];
                goto fadeCells;
            }
            r[4].ud[0] = sx(call.sp() + 0x60);
            r[2].ud[0] = 0x1d20000;
            r[5].ud[0] = sx(kLight);
            if (call.callGuest(8, kSetPLight, 0x1725d0))
                return;
        }
    done:
        call.close(0xa0, saves);
    }
    DC_RESUMES(0x172370, 0x1723c8, 0x1723f8, 0x172408, 0x172448, 0x172454, 0x17249c, 0x1724c4, 0x1724e4, 0x1724f4,
               0x17253c, 0x172548, 0x1725d0);

    // init_sound_src(): a leaf (no calls).
    DC_FUNCTION(0x171630, "init_sound_src__Fv", void, init_sound_src, ())
    {
        int i = 0;
        for (;;)
        {
            if (i >= 4)
                return;
            loopTurned();
            int n = ((i << 4) + i) << 3;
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
            Pointer<SoundSrc> soundSrc((((i << 4) + i) << 3) + 0x1d19720);
            if (a0 == soundSrc->sound)
                return soundSrc.address;
        }
        int i2 = 0;
        for (;;)
        {
            if (i2 >= 4)
                return 0;
            loopTurned();
            Pointer<SoundSrc> soundSrc2((((i2 << 4) + i2) << 3) + 0x1d19720);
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
            int n = ((i2 << 4) + i2) << 3;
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
    DC_FUNCTION(0x171ad0, "EdStopSoundSrc__Fv", int, EdStopSoundSrc, ())
    {
        int i = 0;
        for (;;)
        {
            if (i >= 4)
            {
                SndSeStop(54, 0);
                return SndSeStop(52, 0);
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
            return *Pointer<uint32_t>((a1 << 2) + ((a0 << 3) + 0x266f30));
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
        while (turn(true))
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
        }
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
