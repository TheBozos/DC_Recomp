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
    DC_FUNCTION(0x159810, "SetBGMFile__FiPUiPc", void, SetBGMFile, (int no2, int data, int name2))
    {
        Frame<0xa0> frame;
        Pointer<SetBGMFileFrame> setBGMFileFrame(frame + 0x0);
        World &w = world();
        int i = name2;
        SndBgmStop();
        CSound_LoadSoundFileFromPack(CSnd, i, data);
        w.bgmNo = no2;
        w.bgmState = 0;
        int i2 = frame + 0x40;
        for (;;)
        {
            int n = int8_t(*Pointer<uint8_t>(i));
            if (!n)
                break;
            loopTurned();
            if (int8_t(n) == 46)
                break;
            *Pointer<uint8_t>(i2) = n;
            i++;
            i2++;
        }
        *Pointer<uint8_t>(i2) = 0;
        strcat(frame + 0x40, 0x299f80 /* ".cfg" */);
        int packFile2 = GetPackFile2(data, frame + 0x40, frame + 0x9c);
        if (!packFile2)
            return;
        LoadSoundInfo(frame + 0x80, packFile2, setBGMFileFrame->infoSize);
        CSound_SetReverb(CSnd, 0, setBGMFileFrame->info.reverbMode, setBGMFileFrame->info.reverbDepth);
        printf(int(0x299f90 /* "core 0 rev = %d %d\n" */), int(setBGMFileFrame->info.reverbMode), int(setBGMFileFrame->info.reverbDepth));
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
    DC_FUNCTION(0x159960, "SndBgmLoad__Fi", void, SndBgmLoad, (int no2))
    {
        Frame<0xb0> frame;
        World &w = world();
        if (w.bgmNo == no2)
            return;
        GetBGMFile(no2, frame + 0x20, frame + 0xa0);
        if (!LoadFile2(frame + 0x20, w.sndReadBuffer, 0, 0))
            return;
        SetBGMFile(no2, w.sndReadBuffer, frame + 0xa0);
    }

    // int SndBgmLoadBG(int no, unsigned *to, int *done): the tune's file read in the background (LoadFileBG) unless
    // it is the loaded one (*done cleared first); the read noted (bgmBgNo, bgmBgTo) for SndBgmSyncBG.
    // 1 when started. s2 no, s1 to, s0 done.
    DC_FUNCTION(0x1599f0, "SndBgmLoadBG__FiPUiPi", int, SndBgmLoadBG, (int no2, int to, int done))
    {
        Frame<0xc0> frame;
        World &w = world();
        if (done)
            *Pointer<uint32_t>(done) = 0;
        if (w.bgmNo == no2)
            return 0;
        GetBGMFile(no2, frame + 0x40, bgm_cfg_file);
        printf(int(0x299fa8 /* "%d\n" */), no2);
        if (!LoadFileBG(frame + 0x40, to, done))
            return 0;
        w.bgmBgNo = no2;
        w.bgmBgTo = to;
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
    DC_FUNCTION(0x159d20, "SndSetBgmVol__Fi", void, SndSetBgmVol, (int vol2))
    {
        World &w = world();
        if (w.bgmNo < 0)
            return;
        if (w.bgmVol == vol2)
            return;
        if (vol2 < 0)
            return;
        if (vol2 >= 128)
            return;
        if (!w.bgmState)
            return;
        w.bgmVol = vol2;
        CSound_SetVol(CSnd, 0, vol2);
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
        int midiState2 = CSound_GetMidiState(CSnd);
        return *Pointer<uint32_t>(*Pointer<uint32_t>(midiState2 + 48) + 12);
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
        Float f2 = Float(w.bgmFadeTo);
        bool c;
        if (w.bgmFade > 0)
            c = bgmFadeVol >= f2;
        else
            c = bgmFadeVol <= f2;
        if (c)
        {
            w.bgmFadeVol = f2;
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
    DC_FUNCTION(0x1b7690, "BtBattleMusic_Excg__FfPfPf", void, BtBattleMusic_Excg, (Float nearest, int music, int ambience))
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
                    Float f2 = w.battleMusicLevel - 0.033333335f;
                    w.battleMusicLevel = f2;
                    if (f2 < 0.1f)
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
        *Pointer<uint32_t>(music) = (1.0f - w.battleMusicLevel).bits;
        *Pointer<uint32_t>(ambience) = w.battleMusicLevel.bits;
    }

    // SndSetCamera(float *, float *): it calls sceVu0CopyVector.
    DC_FUNCTION(0x159740, "SndSetCamera__FPfPf", void, SndSetCamera2, (int a0, int a1))
    {
        sceVu0CopyVector(camera_pos.address, a0);
        sceVu0CopyVector(camera_dir.address, a1);
    }

    // GetBGMFile(int, char *, char *): it calls sprintf.
    DC_FUNCTION(0x159790, "GetBGMFile__FiPcPc", int, GetBGMFile, (int a0, int a1, int a2))
    {
        Frame<0x40> frame;
        sprintf(int(frame + 0x30), int(0x299f50 /* "bgm%d" */), a0);
        sprintf(a1, int(0x299f60 /* "sound/bgm/%s.snd" */), int(frame + 0x30));
        return sprintf(a2, int(0x299f78 /* "%s.txt" */), int(frame + 0x30));
    }

    // SndBgmFadeOutStop(): it calls SndGetBgmVol, sceGsSyncV, fptosi, SndSetBgmVol, SndStep, SndBgmStop.
    DC_FUNCTION(0x159c50, "SndBgmFadeOutStop__Fv", void, SndBgmFadeOutStop, ())
    {
        Float f2 = Float(SndGetBgmVol());
        Float f3 = f2 / 10.0f;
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
            f2 -= f3;
            SndSetBgmVol(fptosi(f2));
            SndStep();
            i++;
        }
    }
    // It waits for vblanks (sceGsSyncV) as the music fades: frames end inside it, so the check runs it as on does.
    DC_WAITS(0x159c50);

    // SndSetBgmVolf(float): it calls SndGetDefaultBgmVol, fptosi, SndSetBgmVol.
    DC_FUNCTION(0x159d90, "SndSetBgmVolf__Ff", void, SndSetBgmVolf, (Float a0))
    {
        SndSetBgmVol(fptosi(a0 * Float(SndGetDefaultBgmVol())));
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
        int i = 0;
        for (;;)
        {
            if (i >= 32)
            {
                self->active = 0;
                return;
            }
            loopTurned();
            self->sizes[i] = 1.0f;
            self->alphas[i] = 1.0f;
            i++;
        }
    }

    // CWeaponElement::Set(float (*)[4], float *, float, int, float): it calls CWeaponElement::Init_Cold,
    // CWeaponElement::Init_Wind, CWeaponElement::Init_Fire, CWeaponElement::Init_Thunder, CWeaponElement::Init_Holy.
    DC_FUNCTION(0x1b7840, "Set__14CWeaponElementFPA4_fPffif", void, CWeaponElement_Set, (Pointer<CWeaponElement> self, int a1, int a2, Float a3, int a4, Float a5))
    {
        self->power = 0.01f * (1.0f + a3);
        self->kind = a4;
        self->spread = a5;
        self->anchor = a1;
        if (a4 != 4)
        {
            if (a4 != 2)
            {
                if (a4)
                {
                    if (a4 != 3)
                        CWeaponElement_Init_Cold(self, a2);
                    else
                        CWeaponElement_Init_Wind(self, a2);
                }
                else
                    CWeaponElement_Init_Fire(self, a2);
            }
            else
                CWeaponElement_Init_Thunder(self, a2);
        }
        else
            CWeaponElement_Init_Holy(self, a2);
        self->active = 1;
    }

    // CWeaponElement::Step(): it calls CWeaponElement::Step_Cold, CWeaponElement::Step_Wind, CWeaponElement::Step_Fire,
    // CWeaponElement::Step_Thunder, CWeaponElement::Step_Holy.
    DC_FUNCTION(0x1b7940, "Step__14CWeaponElementFv", void, CWeaponElement_Step, (Pointer<CWeaponElement> self))
    {
        if (!self->active)
            return;
        int kind = self->kind;
        if (kind == 4)
        {
            CWeaponElement_Step_Holy(self);
            return;
        }
        if (kind == 2)
        {
            CWeaponElement_Step_Thunder(self);
            return;
        }
        if (!kind)
        {
            CWeaponElement_Step_Fire(self);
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
        if (kind == 4)
        {
            CWeaponElement_Draw_Holy(self);
            return;
        }
        if (kind == 2)
        {
            CWeaponElement_Draw_Thunder(self);
            return;
        }
        if (!kind)
        {
            CWeaponElement_Draw_Fire(self);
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
    DC_FUNCTION(0x1b7aa0, "Init_Holy__14CWeaponElementFPf", void, CWeaponElement_Init_Holy, (Pointer<CWeaponElement> self, int a1))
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
        for (int i = 0; turn(i < 32); i++)
        {
            self->scales[i] = 0.0f;
            self->alphas[i] = 0.0f;
        }
        for (int i = 0; turn(i < self->count); i++)
        {
            self->sizes[i] = 2.0f + 6.0f * Float(rand()) / 2.1474836e+09f;
            self->scales[i] = 1.0f;
            self->alphas[i] = 1.0f + 48.0f * Float(rand()) / 2.1474836e+09f;
            self->fading[i] = 0;
            Float spread = self->spread;
            self->offsets[i].x = 2.0f * (spread * Float(rand())) / 2.1474836e+09f - spread;
            Float spread2 = self->spread;
            self->offsets[i].y = spread2 * Float(rand()) / 2.1474836e+09f - spread2 / 2.0f;
            Float spread3 = self->spread;
            self->offsets[i].z = 2.0f * (spread3 * Float(rand())) / 2.1474836e+09f - spread3;
            self->offsets[i].w = 1.0f;
            int fptosi2 = fptosi(5.0f * Float(rand()) / 2.1474836e+09f);
            self->cells[i] = fptosi2 * 48;
        }
    }

    // CWeaponElement::Step_Holy(): it calls rand, fptosi.
    DC_FUNCTION(0x1b7de0, "Step_Holy__14CWeaponElementFv", void, CWeaponElement_Step_Holy, (Pointer<CWeaponElement> self))
    {
        int i = 0;
        for (int i2 = 0; turn(i2 < 32); i2++)
        {
            if (self->alphas[i2] <= 0.0f)
                i++;
            else
            {
                self->offsets[i2].y += 0.5f;
                Float f2 = self->scales[i2] - 0.01f;
                self->scales[i2] = f2;
                if (f2 <= 0.0f)
                {
                    self->scales[i2] = 0.0f;
                    self->alphas[i2] = 0.0f;
                }
                if (self->cellTimer == 4)
                {
                    int fptosi2 = fptosi(5.0f * Float(rand()) / 2.1474836e+09f);
                    self->cells[i2] = fptosi2 * 48;
                }
                if (self->fading[i2])
                {
                    Float f3 = self->alphas[i2] - 8.0f;
                    self->alphas[i2] = f3;
                    if (f3 <= 0.0f)
                        self->alphas[i2] = 0.0f;
                }
                else
                {
                    Float f3 = self->alphas[i2] + 16.0f;
                    self->alphas[i2] = f3;
                    if (f3 >= 128.0f)
                        self->fading[i2] = 1;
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
                for (int i2 = 0; turn(i2 < 32); i2++)
                {
                    if (0.0f == self->alphas[i2])
                    {
                        self->sizes[i2] = 2.0f + 6.0f * Float(rand()) / 2.1474836e+09f;
                        self->scales[i2] = 1.0f;
                        self->alphas[i2] = 1.0f + 48.0f * Float(rand()) / 2.1474836e+09f;
                        self->fading[i2] = 0;
                        Float spread = self->spread;
                        self->offsets[i2].x = 2.0f * (spread * Float(rand())) / 2.1474836e+09f - spread;
                        Float spread2 = self->spread;
                        self->offsets[i2].y = spread2 * Float(rand()) / 2.1474836e+09f - spread2 / 2.0f;
                        Float spread3 = self->spread;
                        self->offsets[i2].z = 2.0f * (spread3 * Float(rand())) / 2.1474836e+09f - spread3;
                        self->offsets[i2].w = 1.0f;
                        int fptosi2 = fptosi(5.0f * Float(rand()) / 2.1474836e+09f);
                        self->cells[i2] = fptosi2 * 48;
                        Float f2 = Float(rand());
                        self->emitWait = fptosi(Float(self->emitInterval) * f2 / 2.1474836e+09f) + 1;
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
        Pointer<FVector> vector(frame + 0xd0);
        Pointer<FVector> vector2(frame + 0xe0);
        Pointer<IntRect> intRect(frame + 0xf0);
        int texture2 = CTextureManager_GetTexture2(TexManager, 0x29bc88 /* "element" */, -1);
        sceVu0CopyVector(vector.address, self->anchor);
        vector2->w = 1.0f;
        for (int i = 0; turn(i < 32); i++)
        {
            int cells = self->cells[i];
            if (self->alphas[i] > 0.0f)
            {
                Float f2 = self->sizeScale * (self->sizes[i] * self->scales[i]);
                vector2->x = vector->x + self->offsets[i].x;
                vector2->y = vector->y + self->offsets[i].y;
                vector2->z = vector->z + self->offsets[i].z;
                if (MGRotTransPers3DSprite(intVector, frame + 0xc0, vector2, f2, f2 / 2.0f, 0) == 1)
                {
                    *Pointer<uint32_t>(frame + 0xa0) = *Pointer<uint32_t>(frame + 0xc0);
                    *Pointer<uint32_t>(frame + 0xa4) = intVector->y;
                    *Pointer<uint32_t>(frame + 0xa8) = intVector->z;
                    *Pointer<uint32_t>(frame + 0xb0) = intVector->x;
                    *Pointer<uint32_t>(frame + 0xb4) = *Pointer<uint32_t>(frame + 0xc4);
                    *Pointer<uint32_t>(frame + 0xb8) = *Pointer<uint32_t>(frame + 0xc8);
                    intRect->x = 208;
                    intRect->y = cells;
                    intRect->w = 48;
                    intRect->h = 48;
                    set3DSprite2(0, texture2, intRect, intVector, frame + 0xa0, frame + 0xb0, frame + 0xc0, fptoui(self->alphas[i]));
                }
            }
        }
    }

    // CWeaponElement::Init_Cold(float *): it calls fptosi, fptodp, dpadd, dptofp, rand.
    DC_FUNCTION(0x1b8480, "Init_Cold__14CWeaponElementFPf", void, CWeaponElement_Init_Cold, (Pointer<CWeaponElement> self, int a1))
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
        for (int i = 0; turn(i < 32); i++)
        {
            self->scales[i] = 0.0f;
            self->alphas[i] = 0.0f;
        }
        for (int i = 0; turn(i < self->count); i++)
        {
            self->sizes[i] = 3.0f + 6.0f * Float(rand()) / 2.1474836e+09f;
            self->scales[i] = 1.0f;
            self->alphas[i] = 1.0f + 48.0f * Float(rand()) / 2.1474836e+09f;
            self->fading[i] = 0;
            Float spread = self->spread;
            self->offsets[i].x = 2.0f * (spread * Float(rand())) / 2.1474836e+09f - spread;
            Float spread2 = self->spread;
            self->offsets[i].y = spread2 / 2.0f + spread2 * Float(rand()) / 2.1474836e+09f;
            Float spread3 = self->spread;
            self->offsets[i].z = 2.0f * (spread3 * Float(rand())) / 2.1474836e+09f - spread3;
            self->offsets[i].w = 1.0f;
            int fptosi2 = fptosi(5.0f * Float(rand()) / 2.1474836e+09f);
            self->cells[i] = fptosi2 * 48;
        }
    }

    // CWeaponElement::Step_Cold(): it calls rand, fptosi.
    DC_FUNCTION(0x1b87c0, "Step_Cold__14CWeaponElementFv", void, CWeaponElement_Step_Cold, (Pointer<CWeaponElement> self))
    {
        int i = 0;
        for (int i2 = 0; turn(i2 < 32); i2++)
        {
            if (self->alphas[i2] <= 0.0f)
                i++;
            else
            {
                int rand2 = rand();
                self->offsets[i2].y -= 0.1f + 0.3f * Float(rand2) / 2.1474836e+09f;
                Float f2 = self->scales[i2] - 0.01f;
                self->scales[i2] = f2;
                if (f2 <= 0.0f)
                {
                    self->scales[i2] = 0.0f;
                    self->alphas[i2] = 0.0f;
                }
                if (self->cellTimer == 4)
                {
                    int fptosi2 = fptosi(5.0f * Float(rand()) / 2.1474836e+09f);
                    self->cells[i2] = fptosi2 * 48;
                }
                if (self->fading[i2])
                {
                    Float f3 = self->alphas[i2] - 6.0f;
                    self->alphas[i2] = f3;
                    if (f3 <= 0.0f)
                        self->alphas[i2] = 0.0f;
                }
                else
                {
                    Float f3 = self->alphas[i2] + 12.0f;
                    self->alphas[i2] = f3;
                    if (f3 >= 128.0f)
                        self->fading[i2] = 1;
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
                for (int i2 = 0; turn(i2 < 32); i2++)
                {
                    if (0.0f == self->alphas[i2])
                    {
                        self->sizes[i2] = 3.0f + 6.0f * Float(rand()) / 2.1474836e+09f;
                        self->scales[i2] = 1.0f;
                        self->alphas[i2] = 1.0f + 48.0f * Float(rand()) / 2.1474836e+09f;
                        self->fading[i2] = 0;
                        Float spread = self->spread;
                        self->offsets[i2].x = 2.0f * (spread * Float(rand())) / 2.1474836e+09f - spread;
                        Float spread2 = self->spread;
                        self->offsets[i2].y = spread2 / 2.0f + spread2 * Float(rand()) / 2.1474836e+09f;
                        Float spread3 = self->spread;
                        self->offsets[i2].z = 2.0f * (spread3 * Float(rand())) / 2.1474836e+09f - spread3;
                        self->offsets[i2].w = 1.0f;
                        int fptosi2 = fptosi(5.0f * Float(rand()) / 2.1474836e+09f);
                        self->cells[i2] = fptosi2 * 48;
                        Float f2 = Float(rand());
                        self->emitWait = fptosi(Float(self->emitInterval) * f2 / 2.1474836e+09f) + 1;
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
        Pointer<FVector> vector(frame + 0xd0);
        Pointer<FVector> vector2(frame + 0xe0);
        Pointer<IntRect> intRect(frame + 0xf0);
        int texture2 = CTextureManager_GetTexture2(TexManager, 0x29bc88 /* "element" */, -1);
        sceVu0CopyVector(vector.address, self->anchor);
        vector2->w = 1.0f;
        for (int i = 0; turn(i < 32); i++)
        {
            int cells = self->cells[i];
            if (self->alphas[i] > 0.0f)
            {
                Float f2 = self->sizeScale * (self->sizes[i] * self->scales[i]);
                vector2->x = vector->x + self->offsets[i].x;
                vector2->y = vector->y + self->offsets[i].y;
                vector2->z = vector->z + self->offsets[i].z;
                if (MGRotTransPers3DSprite(intVector, frame + 0xc0, vector2, f2, f2 / 2.0f, 0) == 1)
                {
                    *Pointer<uint32_t>(frame + 0xa0) = *Pointer<uint32_t>(frame + 0xc0);
                    *Pointer<uint32_t>(frame + 0xa4) = intVector->y;
                    *Pointer<uint32_t>(frame + 0xa8) = intVector->z;
                    *Pointer<uint32_t>(frame + 0xb0) = intVector->x;
                    *Pointer<uint32_t>(frame + 0xb4) = *Pointer<uint32_t>(frame + 0xc4);
                    *Pointer<uint32_t>(frame + 0xb8) = *Pointer<uint32_t>(frame + 0xc8);
                    intRect->x = 160;
                    intRect->y = cells;
                    intRect->w = 48;
                    intRect->h = 48;
                    set3DSprite2(0, texture2, intRect, intVector, frame + 0xa0, frame + 0xb0, frame + 0xc0, fptoui(self->alphas[i]));
                }
            }
        }
    }

    // CWeaponElement::Init_Wind(float *): it calls fptosi, fptodp, dpadd, dptofp, rand, sceVu0CopyVector,
    // sceVu0Normalize, sceVu0ScaleVector.
    DC_FUNCTION(0x1b8e90, "Init_Wind__14CWeaponElementFPf", void, CWeaponElement_Init_Wind, (Pointer<CWeaponElement> self, int a1))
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
        for (int i = 0; turn(i < 32); i++)
        {
            self->scales[i] = 0.0f;
            self->alphas[i] = 0.0f;
        }
        for (int i = 0; turn(i < self->count); i++)
        {
            self->sizes[i] = 2.0f + 4.0f * Float(rand()) / 2.1474836e+09f;
            self->scales[i] = 1.0f;
            self->alphas[i] = 1.0f + 48.0f * Float(rand()) / 2.1474836e+09f;
            self->fading[i] = 0;
            Float spread = self->spread;
            self->offsets[i].x = 2.0f * (spread * Float(rand())) / 2.1474836e+09f - spread;
            Float spread2 = self->spread;
            self->offsets[i].y = 2.0f * (spread2 * Float(rand())) / 2.1474836e+09f - spread2;
            Float spread3 = self->spread;
            self->offsets[i].z = 2.0f * (spread3 * Float(rand())) / 2.1474836e+09f - spread3;
            self->offsets[i].w = 1.0f;
            int n = int(AddressOf(self, velocities[i]).address);
            sceVu0CopyVector(n, int(AddressOf(self, offsets[i]).address));
            sceVu0Normalize(n, n);
            sceVu0ScaleVector(n, n, 0.3f * Float(rand()) / 2.1474836e+09f);
            self->angles[i] = 2.0f * (3.141592f * Float(rand())) / 2.1474836e+09f - 3.141592f;
            self->spins[i] = 0.09817475f + 0.1963495f * Float(rand()) / 2.1474836e+09f;
            int fptosi2 = fptosi(5.0f * Float(rand()) / 2.1474836e+09f);
            self->cells[i] = fptosi2 * 48;
        }
    }

    // CWeaponElement::Step_Wind(): it calls rand, fptosi, sceVu0CopyVector, sceVu0Normalize, sceVu0ScaleVector.
    DC_FUNCTION(0x1b92d0, "Step_Wind__14CWeaponElementFv", void, CWeaponElement_Step_Wind, (Pointer<CWeaponElement> self))
    {
        int i = 0;
        for (int i2 = 0; turn(i2 < 32); i2++)
        {
            if (self->alphas[i2] <= 0.0f)
                i++;
            else
            {
                if (self->fading[i2])
                {
                    Float f2 = self->alphas[i2] - 4.0f;
                    self->alphas[i2] = f2;
                    if (f2 <= 0.0f)
                        self->alphas[i2] = 0.0f;
                }
                else
                {
                    Float f2 = self->alphas[i2] + 32.0f;
                    self->alphas[i2] = f2;
                    if (f2 >= 128.0f)
                        self->fading[i2] = 1;
                }
                if (self->cellTimer == 4)
                {
                    int fptosi2 = fptosi(5.0f * Float(rand()) / 2.1474836e+09f);
                    self->cells[i2] = fptosi2 * 48;
                }
                Float f2 = self->angles[i2] + self->spins[i2];
                self->angles[i2] = f2;
                if (f2 > 3.141592f)
                    self->angles[i2] -= 6.283184f;
                self->offsets[i2].x += self->velocities[i2].x;
                self->offsets[i2].y += 0.2f;
                self->offsets[i2].z += self->velocities[i2].z;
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
                int i2 = 0;
                for (;;)
                {
                    if (i2 >= 32)
                        goto L1;
                    loopTurned();
                    if (0.0f == self->alphas[i2])
                        break;
                    i2++;
                }
                self->sizes[i2] = 2.0f + 4.0f * Float(rand()) / 2.1474836e+09f;
                self->scales[i2] = 1.0f;
                self->alphas[i2] = 1.0f + 48.0f * Float(rand()) / 2.1474836e+09f;
                self->fading[i2] = 0;
                Float spread = self->spread;
                self->offsets[i2].x = 2.0f * (spread * Float(rand())) / 2.1474836e+09f - spread;
                Float spread2 = self->spread;
                self->offsets[i2].y = 2.0f * (spread2 * Float(rand())) / 2.1474836e+09f - spread2;
                Float spread3 = self->spread;
                self->offsets[i2].z = 2.0f * (spread3 * Float(rand())) / 2.1474836e+09f - spread3;
                self->offsets[i2].w = 1.0f;
                int n = int(AddressOf(self, velocities[i2]).address);
                sceVu0CopyVector(n, int(AddressOf(self, offsets[i2]).address));
                sceVu0Normalize(n, n);
                sceVu0ScaleVector(n, n, 0.3f * Float(rand()) / 2.1474836e+09f);
                self->angles[i2] = 2.0f * (3.141592f * Float(rand())) / 2.1474836e+09f - 3.141592f;
                self->spins[i2] = 0.09817475f + 0.1963495f * Float(rand()) / 2.1474836e+09f;
                int fptosi2 = fptosi(5.0f * Float(rand()) / 2.1474836e+09f);
                self->cells[i2] = fptosi2 * 48;
                Float f2 = Float(rand());
                self->emitWait = fptosi(Float(self->emitInterval) * f2 / 2.1474836e+09f) + 1;
            }
        }
    L1:
        if (i < 32)
            return;
        self->active = 0;
    }
}
