// The background music: which tune is loaded (and from which pack file), whether it plays, its volume and its fade.
// That state left guest RAM for the native world (world.h: bgm...), so every routine that reads or writes it is here,
// written register by register (the sound code's callers read what they leave) and resumable at each of its calls.
// The sound itself (CSound at gp - 0x72C4: SQ_Play, Stop, SetVol...) stays the original's.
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

    // void SetBGMFile(int no, unsigned *data, char *name): the playing tune stopped, the pack's sequence handed to
    // the sound (LoadSoundFileFromPack), the tune noted (not playing); then its info file (the name up to its '.',
    // + 0x299F80's extension) looked up in the pack and, when there, its reverb set. s2 no, s0 data, s1 name; a0 the
    // name's copy at sp + 0x40.
    DC_FUNCTION(0x159810, "SetBGMFile__FiPUiPc", void, SetBGMFile, (int no, Pointer<int> data, Pointer<char> name))
    {
        Frame<0xa0> frame;
        Pointer<SetBGMFileFrame> setBGMFileFrame(frame + 0x0);
        World &w = world();
        Pointer<char> text = name;
        SndBgmStop();
        CSound_LoadSoundFileFromPack(CSnd, text, data);
        w.bgmNo = no;
        w.bgmState = 0;
        Pointer<uint8_t> bytes = AddressOf(setBGMFileFrame, infoName[0]);
        for (;;)
        {
            int n = *text;
            if (!n)
                break;
            loopTurned();
            if (int8_t(n) == 46)
                break;
            *bytes = n;
            text++;
            bytes++;
        }
        *bytes = 0;
        strcat(AddressOf(setBGMFileFrame, infoName[0]), 0x299f80 /* ".cfg" */);
        int packFile = GetPackFile2(data, AddressOf(setBGMFileFrame, infoName[0]), AddressOf(setBGMFileFrame, infoSize));
        if (!packFile)
            return;
        LoadSoundInfo(AddressOf(setBGMFileFrame, info), packFile, setBGMFileFrame->infoSize);
        CSound_SetReverb(CSnd, 0, setBGMFileFrame->info.reverbMode, setBGMFileFrame->info.reverbDepth);
        printf(0x299f90 /* "core 0 rev = %d %d\n" */, setBGMFileFrame->info.reverbMode, setBGMFileFrame->info.reverbDepth);
    }

    // int SndBgmInit(): no tune, nothing playing, volume and fade cleared. 1.
    DC_FUNCTION(0x159930, "SndBgmInit__Fv", void, SndBgmInit, ())
    {
        World &w = world();
        w.bgmNo = -1;
        w.bgmState = 0;
        w.bgmVol = 0;
        w.bgmFade = 0;
        w.bgmFadeTo = 0;
        w.bgmFadeStep = 0.0f;
        w.bgmFadeVol = 0.0f;
    }

    // int SndBgmLoad(int no): the tune loaded (unless it is already): its file (GetBGMFile) read to the buffer, then
    // SetBGMFile. 1 when loaded. s0 no.
    DC_FUNCTION(0x159960, "SndBgmLoad__Fi", void, SndBgmLoad, (int no))
    {
        Frame<0xb0> frame;
        Pointer<char> bGMFile(frame + 0x20);
        Pointer<char> bGMFile2(frame + 0xa0);
        World &w = world();
        if (w.bgmNo == no)
            return;
        GetBGMFile(no, bGMFile, bGMFile2);
        if (!LoadFile2(bGMFile, w.sndReadBuffer, 0, 0))
            return;
        SetBGMFile(no, w.sndReadBuffer, bGMFile2);
    }

    // int SndBgmLoadBG(int no, unsigned *to, int *done): the tune's file read in the background (LoadFileBG) unless
    // it is the loaded one (*done cleared first); the read noted (bgmBgNo, bgmBgTo) for SndBgmSyncBG.
    // 1 when started. s2 no, s1 to, s0 done.
    DC_FUNCTION(0x1599f0, "SndBgmLoadBG__FiPUiPi", int, SndBgmLoadBG, (int no, Pointer<int> to, Pointer<int> done))
    {
        Frame<0xc0> frame;
        Pointer<char> bGMFile(frame + 0x40);
        World &w = world();
        if (done)
            *done = 0;
        if (w.bgmNo == no)
            return 0;
        GetBGMFile(no, bGMFile, bgm_cfg_file);
        printf(0x299fa8 /* "%d\n" */, no);
        if (!LoadFileBG(bGMFile, to, done))
            return 0;
        w.bgmBgNo = no;
        w.bgmBgTo = to.address;
        return 1;
    }

    // void SndBgmPlay(int): the loaded tune played (SQ_Play) at its default volume, unless locked, none or playing.
    // a2 the argument (unused).
    DC_FUNCTION(0x159b30, "SndBgmPlay__Fi", void, SndBgmPlay, (int a0))
    {
        World &w = world();
        if (w.sndBgmLocked)
            return;
        if (w.bgmNo < 0)
            return;
        if (w.bgmState == 1)
            return;
        CSound_SQ_Play(CSnd, 0, a0);
        w.bgmVol = SndGetDefaultBgmVol();
        w.bgmState = 1;
    }

    // void SndBgmStop(): a playing (or paused) tune stopped (Stop, StopVoice), its volume 0.
    DC_FUNCTION(0x159ba0, "SndBgmStop__Fv", void, SndBgmStop, ())
    {
        World &w = world();
        if (w.bgmNo < 0)
            return;
        if (!w.bgmState)
            return;
        CSound_Stop(CSnd, 0);
        CSound_StopVoice(CSnd, 0);
        w.bgmVol = 0;
        w.bgmState = 0;
    }

    // void SndBgmRePlay(): a paused tune (state 2) played on (SQ_RePlay).
    DC_FUNCTION(0x159c00, "SndBgmRePlay__Fv", void, SndBgmRePlay, ())
    {
        World &w = world();
        if (w.bgmNo < 0)
            return;
        if (w.bgmState != 2)
            return;
        CSound_SQ_RePlay(CSnd, 0);
        w.bgmState = 1;
    }

    // int SndBgmCheck(): the tune's state (0 stopped, 1 playing, 2 paused).
    DC_FUNCTION(0x159d00, "SndBgmCheck__Fv", int, SndBgmCheck, ())
    {
        return world().bgmState;
    }

    // int SndGetBgmNo(): the loaded tune, -1 none.
    DC_FUNCTION(0x159d10, "SndGetBgmNo__Fv", int, SndGetBgmNo, ())
    {
        return world().bgmNo;
    }

    // void SndSetBgmVol(int vol): a playing tune's volume (0..127) changed (SetVol), when it changes.
    DC_FUNCTION(0x159d20, "SndSetBgmVol__Fi", void, SndSetBgmVol, (int vol))
    {
        World &w = world();
        if (w.bgmNo < 0)
            return;
        if (w.bgmVol == vol)
            return;
        if (vol < 0)
            return;
        if (vol >= 128)
            return;
        if (!w.bgmState)
            return;
        w.bgmVol = vol;
        CSound_SetVol(CSnd, 0, vol);
    }

    // int SndGetBgmVol(): the tune's volume.
    DC_FUNCTION(0x159de0, "SndGetBgmVol__Fv", int, SndGetBgmVol, ())
    {
        return world().bgmVol;
    }

    // int SndGetDefaultBgmVol(): the loaded tune's own volume (its sequence's header: + 0x30, then + 0x0C, of
    // GetMidiState's), 0 with none.
    DC_FUNCTION(0x159df0, "SndGetDefaultBgmVol__Fv", int, SndGetDefaultBgmVol, ())
    {
        if (world().bgmNo < 0)
            return 0;
        Pointer<Pointer<int>> midiState2(CSound_GetMidiState(CSnd));
        return midiState2[12][3];
    }

    // void SndBgmFadeIn(int frames, int to, int from): a fade up to `to` (< 0: the default volume) from `from`
    // (< 0: the volume now), when they differ from the default: the fade's volume starts at from / default (as the
    // original divides), its step (to - that) / frames. s1 frames, s0 from; a1 to.
    DC_FUNCTION(0x159e40, "SndBgmFadeIn__Fiii", void, SndBgmFadeIn, (int frames, int to, int from))
    {
        World &w = world();
        int sndGetBgmVol = from;
        if (frames <= 0)
            return;
        if (to < 0)
            to = SndGetDefaultBgmVol();
        w.bgmFadeTo = to;
        if (sndGetBgmVol < 0)
            sndGetBgmVol = SndGetBgmVol();
        if (sndGetBgmVol == SndGetDefaultBgmVol())
            return;
        w.bgmFadeVol = Float(sndGetBgmVol) / Float(SndGetDefaultBgmVol());
        w.bgmFade = 1;
        w.bgmFadeStep = (Float(w.bgmFadeTo) - w.bgmFadeVol) / Float(frames);
    }

    // void SndBgmFadeOut(int frames, int to): a fade down to `to` from the volume now. s0 frames.
    DC_FUNCTION(0x159f10, "SndBgmFadeOut__Fii", void, SndBgmFadeOut, (int frames, int to))
    {
        World &w = world();
        if (frames <= 0)
            return;
        w.bgmFadeTo = to;
        w.bgmFadeVol = Float(SndGetBgmVol());
        w.bgmFade = -1;
        w.bgmFadeStep = (Float(w.bgmFadeTo) - w.bgmFadeVol) / Float(frames);
    }

    // void SndBgmFadeInOut(): a frame of the fade: the volume steps; a step below 1e-4 (either way) ends it, as does
    // reaching the target (then the volume is the target); the volume set (fptosi, SndSetBgmVol).
    DC_FUNCTION(0x159f90, "SndBgmFadeInOut__Fv", void, SndBgmFadeInOut, ())
    {
        World &w = world();
        if (!w.bgmFade)
            return;
        Float bgmFadeStep = w.bgmFadeStep;
        w.bgmFadeVol += bgmFadeStep;
        if (bgmFadeStep < 0.0f)
            bgmFadeStep = -bgmFadeStep;
        if (bgmFadeStep < 0.0001f)
            w.bgmFade = 0;
        Float bgmFadeVol = w.bgmFadeVol;
        Float bgmFadeVol2 = Float(w.bgmFadeTo);
        bool c;
        if (w.bgmFade > 0)
            c = bgmFadeVol >= bgmFadeVol2;
        else
            c = bgmFadeVol <= bgmFadeVol2;
        if (c)
        {
            w.bgmFadeVol = bgmFadeVol2;
            w.bgmFade = 0;
        }
        SndSetBgmVol(fptosi(w.bgmFadeVol));
    }

    // int SndCheckFade(): 1 when no fade runs.
    DC_FUNCTION(0x15a090, "SndCheckFade__Fv", int, SndCheckFade, ())
    {
        return !world().bgmFade;
    }

    // The battle music's mix: as enemies come near (closer than 100) the battle tune's level rises, and falls again
    // once none is within 110 (after a wait that nothing sets); the level (0..the cap at gp - 0x7F7C) splits the
    // volumes, music 1 - level and ambience level.

    // void BtBattleMusic_Init(): off, level 0.
    DC_FUNCTION(0x1b7620, "BtBattleMusic_Init__Fv", void, BtBattleMusic_Init, ())
    {
        World &w = world();
        w.battleMusicOn = 0;
        w.battleMusicWait = 0;
        w.battleMusicLevel = 0.0f;
    }

    // void BtBattleMusic_Stop(): when on, the music back to full (SndSetBgmVolf(1)), the ambience silent, off.
    DC_FUNCTION(0x1b7640, "BtBattleMusic_Stop__Fv", void, BtBattleMusic_Stop, ())
    {
        if (!world().battleMusicOn)
            return;
        SndSetBgmVolf(1.0f);
        SndAmbientSetVolf(0.0f);
        BtBattleMusic_Init();
    }

    // void BtBattleMusic_Excg(float nearest, float *music, float *ambience): a frame of the mix (step gp - 0x7BA4,
    // off below gp - 0x7F80).
    DC_FUNCTION(0x1b7690, "BtBattleMusic_Excg__FfPfPf", void, BtBattleMusic_Excg, (Float nearest, Pointer<Float> music, Pointer<Float> ambience))
    {
        World &w = world();
        if (w.battleMusicOn)
        {
            if (nearest < 110.0f)
            {
                Float battleMusicLevel = w.battleMusicLevel;
                if (battleMusicLevel < 0.9f)
                    w.battleMusicLevel = battleMusicLevel + 0.033333335f;
            }
            else
            {
                int battleMusicWait = w.battleMusicWait;
                if (battleMusicWait)
                    w.battleMusicWait = battleMusicWait - 1;
                else
                {
                    Float battleMusicLevel = w.battleMusicLevel - 0.033333335f;
                    w.battleMusicLevel = battleMusicLevel;
                    if (battleMusicLevel < 0.1f)
                    {
                        w.battleMusicOn = 0;
                        w.battleMusicLevel = 0.0f;
                    }
                }
            }
        }
        if (!w.battleMusicOn && nearest <= 100.0f)
            w.battleMusicOn = 1;
        if (w.battleMusicLevel >= 0.9f)
            w.battleMusicLevel = 0.9f;
        if (w.battleMusicLevel <= 0.0f)
            w.battleMusicLevel = 0.0f;
        *music = 1.0f - w.battleMusicLevel;
        *ambience = w.battleMusicLevel;
    }

    // SndSetCamera(float *, float *): it calls sceVu0CopyVector.
    DC_FUNCTION(0x159740, "SndSetCamera__FPfPf", void, SndSetCamera2, (Pointer<Float> a0, Pointer<Float> a1))
    {
        sceVu0CopyVector(camera_pos, a0);
        sceVu0CopyVector(camera_dir, a1);
    }

    // GetBGMFile(int, char *, char *): it calls sprintf.
    DC_FUNCTION(0x159790, "GetBGMFile__FiPcPc", int, GetBGMFile, (int no, Pointer<char> a1, Pointer<char> a2))
    {
        Frame<0x40> frame;
        Pointer<uint8_t> bytes(frame + 0x30);
        sprintf(bytes, 0x299f50 /* "bgm%d" */, no);
        sprintf(a1, 0x299f60 /* "sound/bgm/%s.snd" */, bytes);
        return sprintf(a2, 0x299f78 /* "%s.txt" */, bytes);
    }

    // SndBgmFadeOutStop(): it calls SndGetBgmVol, sceGsSyncV, fptosi, SndSetBgmVol, SndStep, SndBgmStop.
    DC_FUNCTION(0x159c50, "SndBgmFadeOutStop__Fv", void, SndBgmFadeOutStop, ())
    {
        Float vol = Float(SndGetBgmVol());
        Float f = vol / 10.0f;
        int i = 0;
        for (;;)
        {
            if (i >= 10)
            {
                SndBgmStop();
                return;
            }
            loopTurned();
            sceGsSyncV();
            vol -= f;
            SndSetBgmVol(fptosi(vol));
            SndStep();
            i++;
        }
    }
    // It waits for vblanks (sceGsSyncV) as the music fades: frames end inside it, so the check runs it as on does.
    DC_WAITS(0x159c50);

    // SndSetBgmVolf(float): it calls SndGetDefaultBgmVol, fptosi, SndSetBgmVol.
    DC_FUNCTION(0x159d90, "SndSetBgmVolf__Ff", void, SndSetBgmVolf, (Float music))
    {
        SndSetBgmVol(fptosi(music * Float(SndGetDefaultBgmVol())));
    }

    // BtGetFloorLevel(int): a leaf (no calls).
    DC_FUNCTION(0x1b77c0, "BtGetFloorLevel__Fi", int, BtGetFloorLevel, (int a0))
    {
        if (a0 >= 0 && a0 < 25)
            return yearFloorTbl[a0];
        return 0;
    }

    // CWeaponElement::Initialize(): a leaf (no calls).
    DC_FUNCTION(0x1b7800, "Initialize__14CWeaponElementFv", void, CWeaponElement_Initialize, (Pointer<CWeaponElement> self))
    {
        int alpha = 0;
        for (;;)
        {
            if (alpha >= 32)
            {
                self->active = 0;
                return;
            }
            loopTurned();
            self->sizes[alpha] = 1.0f;
            self->alphas[alpha] = 1.0f;
            alpha++;
        }
    }

    // CWeaponElement::Set(float (*)[4], float *, float, int, float): it calls CWeaponElement::Init_Cold,
    // CWeaponElement::Init_Wind, CWeaponElement::Init_Fire, CWeaponElement::Init_Thunder, CWeaponElement::Init_Holy.
    DC_FUNCTION(0x1b7840, "Set__14CWeaponElementFPA4_fPffif", void, CWeaponElement_Set, (Pointer<CWeaponElement> self, Pointer<FMatrix> anchor, Pointer<Float> anchor2, Float a3, int kind, Float spread))
    {
        self->power = 0.01f * (1.0f + a3);
        self->kind = kind;
        self->spread = spread;
        self->anchor = anchor;
        switch (kind)
        {
        case 0:
            CWeaponElement_Init_Fire(self, anchor2);
            break;
        case 2:
            CWeaponElement_Init_Thunder(self, anchor2);
            break;
        case 3:
            CWeaponElement_Init_Wind(self, anchor2);
            break;
        case 4:
            CWeaponElement_Init_Holy(self, anchor2);
            break;
        default:
            CWeaponElement_Init_Cold(self, anchor2);
            break;
        }
        self->active = 1;
    }

    // CWeaponElement::Step(): it calls CWeaponElement::Step_Cold, CWeaponElement::Step_Wind, CWeaponElement::Step_Fire,
    // CWeaponElement::Step_Thunder, CWeaponElement::Step_Holy.
    DC_FUNCTION(0x1b7940, "Step__14CWeaponElementFv", void, CWeaponElement_Step, (Pointer<CWeaponElement> self))
    {
        if (!self->active)
            return;
        int kind = self->kind;
        switch (kind)
        {
        case 0:
            CWeaponElement_Step_Fire(self);
            return;
        case 2:
            CWeaponElement_Step_Thunder(self);
            return;
        case 4:
            CWeaponElement_Step_Holy(self);
            return;
        }
        if (kind != 3)
        {
            CWeaponElement_Step_Cold(self);
            return;
        }
        CWeaponElement_Step_Wind(self);
    }

    // CWeaponElement::Draw(): it calls CWeaponElement::Draw_Cold, CWeaponElement::Draw_Wind, CWeaponElement::Draw_Fire,
    // CWeaponElement::Draw_Thunder, CWeaponElement::Draw_Holy.
    DC_FUNCTION(0x1b79f0, "Draw__14CWeaponElementFv", void, CWeaponElement_Draw, (Pointer<CWeaponElement> self))
    {
        if (!self->active)
            return;
        int kind = self->kind;
        switch (kind)
        {
        case 0:
            CWeaponElement_Draw_Fire(self);
            return;
        case 2:
            CWeaponElement_Draw_Thunder(self);
            return;
        case 4:
            CWeaponElement_Draw_Holy(self);
            return;
        }
        if (kind != 3)
        {
            CWeaponElement_Draw_Cold(self);
            return;
        }
        CWeaponElement_Draw_Wind(self);
    }

    // CWeaponElement::Init_Holy(float *): it calls fptosi, fptodp, dpadd, dptofp, rand.
    DC_FUNCTION(0x1b7aa0, "Init_Holy__14CWeaponElementFPf", void, CWeaponElement_Init_Holy, (Pointer<CWeaponElement> self, Pointer<Float> a1))
    {
        self->count = fptosi(12.0f * self->power) + 2;
        self->emitTime = fptosi(20.0f * self->power) + 10;
        self->emitInterval = 6 - fptosi(3.0f * self->power);
        self->emitWait = 0;
        self->cellTimer = 4;
        uint64_t fptodp2 = fptodp(0.4f * self->power);
        Float dptofp2 = dptofp(dpadd(0x3fe999999999999a, fptodp2));
        self->spread *= dptofp2;
        self->sizeScale = 0.5f + 0.7f * self->power;
        for (int alpha = 0; turn(alpha < 32); alpha++)
        {
            self->scales[alpha] = 0.0f;
            self->alphas[alpha] = 0.0f;
        }
        for (int offset2 = 0; turn(offset2 < self->count); offset2++)
        {
            self->sizes[offset2] = 2.0f + 6.0f * Float(rand()) / 2.1474836e+09f;
            self->scales[offset2] = 1.0f;
            self->alphas[offset2] = 1.0f + 48.0f * Float(rand()) / 2.1474836e+09f;
            self->fading[offset2] = 0;
            Float spread = self->spread;
            self->offsets[offset2].x = 2.0f * (spread * Float(rand())) / 2.1474836e+09f - spread;
            Float spread2 = self->spread;
            self->offsets[offset2].y = spread2 * Float(rand()) / 2.1474836e+09f - spread2 / 2.0f;
            Float spread3 = self->spread;
            self->offsets[offset2].z = 2.0f * (spread3 * Float(rand())) / 2.1474836e+09f - spread3;
            self->offsets[offset2].w = 1.0f;
            int n = fptosi(5.0f * Float(rand()) / 2.1474836e+09f);
            self->cells[offset2] = n * 48;
        }
    }

    // CWeaponElement::Step_Holy(): it calls rand, fptosi.
    DC_FUNCTION(0x1b7de0, "Step_Holy__14CWeaponElementFv", void, CWeaponElement_Step_Holy, (Pointer<CWeaponElement> self))
    {
        int i = 0;
        for (int alpha = 0; turn(alpha < 32); alpha++)
        {
            if (self->alphas[alpha] <= 0.0f)
                i++;
            else
            {
                self->offsets[alpha].y += 0.5f;
                Float scales = self->scales[alpha] - 0.01f;
                self->scales[alpha] = scales;
                if (scales <= 0.0f)
                {
                    self->scales[alpha] = 0.0f;
                    self->alphas[alpha] = 0.0f;
                }
                if (self->cellTimer == 4)
                {
                    int n = fptosi(5.0f * Float(rand()) / 2.1474836e+09f);
                    self->cells[alpha] = n * 48;
                }
                if (self->fading[alpha])
                {
                    Float alphas = self->alphas[alpha] - 8.0f;
                    self->alphas[alpha] = alphas;
                    if (alphas <= 0.0f)
                        self->alphas[alpha] = 0.0f;
                }
                else
                {
                    Float alphas = self->alphas[alpha] + 16.0f;
                    self->alphas[alpha] = alphas;
                    if (alphas >= 128.0f)
                        self->fading[alpha] = 1;
                }
            }
        }
        self->cellTimer--;
        if (!self->cellTimer)
            self->cellTimer = 4;
        int emitTime = self->emitTime;
        if (emitTime > 0)
        {
            self->emitTime = emitTime - 1;
            self->emitWait--;
            if (self->emitWait <= 0)
            {
                for (int offset2 = 0; turn(offset2 < 32); offset2++)
                {
                    if (0.0f == self->alphas[offset2])
                    {
                        self->sizes[offset2] = 2.0f + 6.0f * Float(rand()) / 2.1474836e+09f;
                        self->scales[offset2] = 1.0f;
                        self->alphas[offset2] = 1.0f + 48.0f * Float(rand()) / 2.1474836e+09f;
                        self->fading[offset2] = 0;
                        Float spread = self->spread;
                        self->offsets[offset2].x = 2.0f * (spread * Float(rand())) / 2.1474836e+09f - spread;
                        Float spread2 = self->spread;
                        self->offsets[offset2].y = spread2 * Float(rand()) / 2.1474836e+09f - spread2 / 2.0f;
                        Float spread3 = self->spread;
                        self->offsets[offset2].z = 2.0f * (spread3 * Float(rand())) / 2.1474836e+09f - spread3;
                        self->offsets[offset2].w = 1.0f;
                        int n = fptosi(5.0f * Float(rand()) / 2.1474836e+09f);
                        self->cells[offset2] = n * 48;
                        Float f = Float(rand());
                        self->emitWait = fptosi(Float(self->emitInterval) * f / 2.1474836e+09f) + 1;
                        break;
                    }
                }
            }
        }
        if (i < 32)
            return;
        self->active = 0;
    }

    // CWeaponElement::Draw_Holy(): it calls CTextureManager::GetTexture, sceVu0CopyVector, MGRotTransPers3DSprite,
    // fptoui, set3DSprite.
    DC_FUNCTION(0x1b8290, "Draw_Holy__14CWeaponElementFv", void, CWeaponElement_Draw_Holy, (Pointer<CWeaponElement> self))
    {
        Frame<0x100> frame;
        Pointer<IntVector> intVector(frame + 0x90);
        Pointer<int> intVector2(frame + 0xa0);
        Pointer<int> intVector3(frame + 0xb0);
        Pointer<int> intVector4(frame + 0xc0);
        Pointer<FVector> vector(frame + 0xd0);
        Pointer<FVector> pos(frame + 0xe0);
        Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, 0x29bc88 /* "element" */, -1);
        sceVu0CopyVector(vector, self->anchor);
        pos->w = 1.0f;
        for (int offset2 = 0; turn(offset2 < 32); offset2++)
        {
            int cells = self->cells[offset2];
            if (self->alphas[offset2] > 0.0f)
            {
                Float f = self->sizeScale * (self->sizes[offset2] * self->scales[offset2]);
                pos->x = vector->x + self->offsets[offset2].x;
                pos->y = vector->y + self->offsets[offset2].y;
                pos->z = vector->z + self->offsets[offset2].z;
                if (MGRotTransPers3DSprite(intVector, intVector4, pos, f, f / 2.0f, 0) == 1)
                {
                    intVector2[0] = intVector4[0];
                    intVector2[1] = intVector->y;
                    intVector2[2] = intVector->z;
                    intVector3[0] = intVector->x;
                    intVector3[1] = intVector4[1];
                    intVector3[2] = intVector4[2];
                    set3DSprite2(0, texture, Rect(208, cells, 48, 48), intVector, intVector2, intVector3, intVector4, fptoui(self->alphas[offset2]));
                }
            }
        }
    }

    // CWeaponElement::Init_Cold(float *): it calls fptosi, fptodp, dpadd, dptofp, rand.
    DC_FUNCTION(0x1b8480, "Init_Cold__14CWeaponElementFPf", void, CWeaponElement_Init_Cold, (Pointer<CWeaponElement> self, Pointer<Float> a1))
    {
        self->count = fptosi(12.0f * self->power) + 2;
        self->emitTime = fptosi(20.0f * self->power) + 10;
        self->emitInterval = 6 - fptosi(3.0f * self->power);
        self->emitWait = 0;
        self->cellTimer = 4;
        uint64_t fptodp2 = fptodp(0.4f * self->power);
        Float dptofp2 = dptofp(dpadd(0x3fe999999999999a, fptodp2));
        self->spread *= dptofp2;
        self->sizeScale = 0.5f + 0.7f * self->power;
        for (int alpha = 0; turn(alpha < 32); alpha++)
        {
            self->scales[alpha] = 0.0f;
            self->alphas[alpha] = 0.0f;
        }
        for (int offset2 = 0; turn(offset2 < self->count); offset2++)
        {
            self->sizes[offset2] = 3.0f + 6.0f * Float(rand()) / 2.1474836e+09f;
            self->scales[offset2] = 1.0f;
            self->alphas[offset2] = 1.0f + 48.0f * Float(rand()) / 2.1474836e+09f;
            self->fading[offset2] = 0;
            Float spread = self->spread;
            self->offsets[offset2].x = 2.0f * (spread * Float(rand())) / 2.1474836e+09f - spread;
            Float spread2 = self->spread;
            self->offsets[offset2].y = spread2 / 2.0f + spread2 * Float(rand()) / 2.1474836e+09f;
            Float spread3 = self->spread;
            self->offsets[offset2].z = 2.0f * (spread3 * Float(rand())) / 2.1474836e+09f - spread3;
            self->offsets[offset2].w = 1.0f;
            int n = fptosi(5.0f * Float(rand()) / 2.1474836e+09f);
            self->cells[offset2] = n * 48;
        }
    }

    // CWeaponElement::Step_Cold(): it calls rand, fptosi.
    DC_FUNCTION(0x1b87c0, "Step_Cold__14CWeaponElementFv", void, CWeaponElement_Step_Cold, (Pointer<CWeaponElement> self))
    {
        int i = 0;
        for (int alpha = 0; turn(alpha < 32); alpha++)
        {
            if (self->alphas[alpha] <= 0.0f)
                i++;
            else
            {
                int n = rand();
                self->offsets[alpha].y -= 0.1f + 0.3f * Float(n) / 2.1474836e+09f;
                Float scales = self->scales[alpha] - 0.01f;
                self->scales[alpha] = scales;
                if (scales <= 0.0f)
                {
                    self->scales[alpha] = 0.0f;
                    self->alphas[alpha] = 0.0f;
                }
                if (self->cellTimer == 4)
                {
                    int n2 = fptosi(5.0f * Float(rand()) / 2.1474836e+09f);
                    self->cells[alpha] = n2 * 48;
                }
                if (self->fading[alpha])
                {
                    Float alphas = self->alphas[alpha] - 6.0f;
                    self->alphas[alpha] = alphas;
                    if (alphas <= 0.0f)
                        self->alphas[alpha] = 0.0f;
                }
                else
                {
                    Float alphas = self->alphas[alpha] + 12.0f;
                    self->alphas[alpha] = alphas;
                    if (alphas >= 128.0f)
                        self->fading[alpha] = 1;
                }
            }
        }
        self->cellTimer--;
        if (!self->cellTimer)
            self->cellTimer = 4;
        int emitTime = self->emitTime;
        if (emitTime > 0)
        {
            self->emitTime = emitTime - 1;
            self->emitWait--;
            if (self->emitWait <= 0)
            {
                for (int offset2 = 0; turn(offset2 < 32); offset2++)
                {
                    if (0.0f == self->alphas[offset2])
                    {
                        self->sizes[offset2] = 3.0f + 6.0f * Float(rand()) / 2.1474836e+09f;
                        self->scales[offset2] = 1.0f;
                        self->alphas[offset2] = 1.0f + 48.0f * Float(rand()) / 2.1474836e+09f;
                        self->fading[offset2] = 0;
                        Float spread = self->spread;
                        self->offsets[offset2].x = 2.0f * (spread * Float(rand())) / 2.1474836e+09f - spread;
                        Float spread2 = self->spread;
                        self->offsets[offset2].y = spread2 / 2.0f + spread2 * Float(rand()) / 2.1474836e+09f;
                        Float spread3 = self->spread;
                        self->offsets[offset2].z = 2.0f * (spread3 * Float(rand())) / 2.1474836e+09f - spread3;
                        self->offsets[offset2].w = 1.0f;
                        int n = fptosi(5.0f * Float(rand()) / 2.1474836e+09f);
                        self->cells[offset2] = n * 48;
                        Float f = Float(rand());
                        self->emitWait = fptosi(Float(self->emitInterval) * f / 2.1474836e+09f) + 1;
                        break;
                    }
                }
            }
        }
        if (i < 32)
            return;
        self->active = 0;
    }

    // CWeaponElement::Draw_Cold(): it calls CTextureManager::GetTexture, sceVu0CopyVector, MGRotTransPers3DSprite,
    // fptoui, set3DSprite.
    DC_FUNCTION(0x1b8ca0, "Draw_Cold__14CWeaponElementFv", void, CWeaponElement_Draw_Cold, (Pointer<CWeaponElement> self))
    {
        Frame<0x100> frame;
        Pointer<IntVector> intVector(frame + 0x90);
        Pointer<int> intVector2(frame + 0xa0);
        Pointer<int> intVector3(frame + 0xb0);
        Pointer<int> intVector4(frame + 0xc0);
        Pointer<FVector> vector(frame + 0xd0);
        Pointer<FVector> pos(frame + 0xe0);
        Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, 0x29bc88 /* "element" */, -1);
        sceVu0CopyVector(vector, self->anchor);
        pos->w = 1.0f;
        for (int offset2 = 0; turn(offset2 < 32); offset2++)
        {
            int cells = self->cells[offset2];
            if (self->alphas[offset2] > 0.0f)
            {
                Float f = self->sizeScale * (self->sizes[offset2] * self->scales[offset2]);
                pos->x = vector->x + self->offsets[offset2].x;
                pos->y = vector->y + self->offsets[offset2].y;
                pos->z = vector->z + self->offsets[offset2].z;
                if (MGRotTransPers3DSprite(intVector, intVector4, pos, f, f / 2.0f, 0) == 1)
                {
                    intVector2[0] = intVector4[0];
                    intVector2[1] = intVector->y;
                    intVector2[2] = intVector->z;
                    intVector3[0] = intVector->x;
                    intVector3[1] = intVector4[1];
                    intVector3[2] = intVector4[2];
                    set3DSprite2(0, texture, Rect(160, cells, 48, 48), intVector, intVector2, intVector3, intVector4, fptoui(self->alphas[offset2]));
                }
            }
        }
    }

    // CWeaponElement::Init_Wind(float *): it calls fptosi, fptodp, dpadd, dptofp, rand, sceVu0CopyVector,
    // sceVu0Normalize, sceVu0ScaleVector.
    DC_FUNCTION(0x1b8e90, "Init_Wind__14CWeaponElementFPf", void, CWeaponElement_Init_Wind, (Pointer<CWeaponElement> self, Pointer<Float> a1))
    {
        self->count = fptosi(10.0f * self->power) + 1;
        self->emitTime = fptosi(20.0f * self->power) + 10;
        self->emitInterval = 8 - fptosi(4.0f * self->power);
        self->emitWait = 0;
        self->cellTimer = 4;
        uint64_t fptodp2 = fptodp(0.4f * self->power);
        Float dptofp2 = dptofp(dpadd(0x3fe999999999999a, fptodp2));
        self->spread *= dptofp2;
        self->sizeScale = 0.5f + 1.3f * (0.7f * self->power);
        for (int alpha = 0; turn(alpha < 32); alpha++)
        {
            self->scales[alpha] = 0.0f;
            self->alphas[alpha] = 0.0f;
        }
        for (int offset2 = 0; turn(offset2 < self->count); offset2++)
        {
            self->sizes[offset2] = 2.0f + 4.0f * Float(rand()) / 2.1474836e+09f;
            self->scales[offset2] = 1.0f;
            self->alphas[offset2] = 1.0f + 48.0f * Float(rand()) / 2.1474836e+09f;
            self->fading[offset2] = 0;
            Float spread = self->spread;
            self->offsets[offset2].x = 2.0f * (spread * Float(rand())) / 2.1474836e+09f - spread;
            Float spread2 = self->spread;
            self->offsets[offset2].y = 2.0f * (spread2 * Float(rand())) / 2.1474836e+09f - spread2;
            Float spread3 = self->spread;
            self->offsets[offset2].z = 2.0f * (spread3 * Float(rand())) / 2.1474836e+09f - spread3;
            self->offsets[offset2].w = 1.0f;
            Pointer<FVector> direction = AddressOf(self, velocities[offset2]);
            sceVu0CopyVector(direction, AddressOf(self, offsets[offset2]));
            sceVu0Normalize(direction, direction);
            sceVu0ScaleVector(direction, direction, 0.3f * Float(rand()) / 2.1474836e+09f);
            self->angles[offset2] = 2.0f * (3.141592f * Float(rand())) / 2.1474836e+09f - 3.141592f;
            self->spins[offset2] = 0.09817475f + 0.1963495f * Float(rand()) / 2.1474836e+09f;
            int n = fptosi(5.0f * Float(rand()) / 2.1474836e+09f);
            self->cells[offset2] = n * 48;
        }
    }

    // CWeaponElement::Step_Wind(): it calls rand, fptosi, sceVu0CopyVector, sceVu0Normalize, sceVu0ScaleVector.
    DC_FUNCTION(0x1b92d0, "Step_Wind__14CWeaponElementFv", void, CWeaponElement_Step_Wind, (Pointer<CWeaponElement> self))
    {
        int i = 0;
        for (int alpha = 0; turn(alpha < 32); alpha++)
        {
            if (self->alphas[alpha] <= 0.0f)
                i++;
            else
            {
                if (self->fading[alpha])
                {
                    Float alphas = self->alphas[alpha] - 4.0f;
                    self->alphas[alpha] = alphas;
                    if (alphas <= 0.0f)
                        self->alphas[alpha] = 0.0f;
                }
                else
                {
                    Float alphas = self->alphas[alpha] + 32.0f;
                    self->alphas[alpha] = alphas;
                    if (alphas >= 128.0f)
                        self->fading[alpha] = 1;
                }
                if (self->cellTimer == 4)
                {
                    int n = fptosi(5.0f * Float(rand()) / 2.1474836e+09f);
                    self->cells[alpha] = n * 48;
                }
                Float angles = self->angles[alpha] + self->spins[alpha];
                self->angles[alpha] = angles;
                if (angles > 3.141592f)
                    self->angles[alpha] -= 6.283184f;
                self->offsets[alpha].x += self->velocities[alpha].x;
                self->offsets[alpha].y += 0.2f;
                self->offsets[alpha].z += self->velocities[alpha].z;
            }
        }
        self->cellTimer--;
        if (!self->cellTimer)
            self->cellTimer = 4;
        int emitTime = self->emitTime;
        if (emitTime > 0)
        {
            self->emitTime = emitTime - 1;
            self->emitWait--;
            if (self->emitWait <= 0)
            {
                int offset2;
                for (offset2 = 0; turn(offset2 < 32); offset2++)
                {
                    if (0.0f == self->alphas[offset2])
                        break;
                }
                if (offset2 < 32)
                {
                    self->sizes[offset2] = 2.0f + 4.0f * Float(rand()) / 2.1474836e+09f;
                    self->scales[offset2] = 1.0f;
                    self->alphas[offset2] = 1.0f + 48.0f * Float(rand()) / 2.1474836e+09f;
                    self->fading[offset2] = 0;
                    Float spread = self->spread;
                    self->offsets[offset2].x = 2.0f * (spread * Float(rand())) / 2.1474836e+09f - spread;
                    Float spread2 = self->spread;
                    self->offsets[offset2].y = 2.0f * (spread2 * Float(rand())) / 2.1474836e+09f - spread2;
                    Float spread3 = self->spread;
                    self->offsets[offset2].z = 2.0f * (spread3 * Float(rand())) / 2.1474836e+09f - spread3;
                    self->offsets[offset2].w = 1.0f;
                    Pointer<FVector> direction = AddressOf(self, velocities[offset2]);
                    sceVu0CopyVector(direction, AddressOf(self, offsets[offset2]));
                    sceVu0Normalize(direction, direction);
                    sceVu0ScaleVector(direction, direction, 0.3f * Float(rand()) / 2.1474836e+09f);
                    self->angles[offset2] = 2.0f * (3.141592f * Float(rand())) / 2.1474836e+09f - 3.141592f;
                    self->spins[offset2] = 0.09817475f + 0.1963495f * Float(rand()) / 2.1474836e+09f;
                    int n = fptosi(5.0f * Float(rand()) / 2.1474836e+09f);
                    self->cells[offset2] = n * 48;
                    Float f = Float(rand());
                    self->emitWait = fptosi(Float(self->emitInterval) * f / 2.1474836e+09f) + 1;
                }
            }
        }
        if (i < 32)
            return;
        self->active = 0;
    }
}
