// The background music: which tune is loaded (and from which pack file), whether it plays, its volume and its fade.
// That state left guest RAM for the native world (world.h: bgm...), so every routine that reads or writes it is here,
// written register by register (the sound code's callers read what they leave) and resumable at each of its calls.
// The sound itself (CSound at gp - 0x72C4: SQ_Play, Stop, SetVol...) stays the original's.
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
        constexpr int16_t kSound = -0x72c4;     // gp: the CSound
        constexpr int16_t kFadeEnd = -0x7f58;   // gp (.sdata 1e-4): a fade step below this is none
        constexpr uint32_t kSetBGMFile = 0x159810, kGetBGMFile = 0x159790, kBgmStop = 0x159ba0;
        constexpr uint32_t kGetBgmVol = 0x159de0, kGetDefaultBgmVol = 0x159df0, kSetBgmVol = 0x159d20;
        constexpr uint32_t kPrintf = 0x104698;

        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint64_t get(int32_t v) { return sx(static_cast<uint32_t>(v)); }
        uint64_t sound(const Call &call) { return sx(call.gpRelative(kSound)); }

        // The FPU's: an int word to a float (cvt.s.w), a division that notes a zero divisor (as bozo::fdiv).
        uint32_t fromInt(uint32_t i) { return bozo::ps2f::fromInt(i); }
        uint32_t fdiv(const Call &call, uint32_t a, uint32_t b)
        {
            if (bozo::ps2f::isZero(b))
                call.ctx->fcr31 |= bozo::ps2f::kFlagDivZeroSeen;
            return ps2::bits(ps2::div(ps2::value(a), ps2::value(b)));
        }
        uint32_t fsub(uint32_t a, uint32_t b) { return ps2::bits(ps2::sub(ps2::value(a), ps2::value(b))); }
        uint32_t fadd(uint32_t a, uint32_t b) { return ps2::bits(ps2::add(ps2::value(a), ps2::value(b))); }
    }

    // void SetBGMFile(int no, unsigned *data, char *name): the playing tune stopped, the pack's sequence handed to
    // the sound (LoadSoundFileFromPack), the tune noted (not playing); then its info file (the name up to its '.',
    // + 0x299F80's extension) looked up in the pack and, when there, its reverb set. s2 no, s0 data, s1 name; a0 the
    // name's copy at sp + 0x40.
    DC_FUNCTION(0x159810, "SetBGMFile__FiPUiPc", void, SetBGMFile, (int no, int data, int name))
    {
        Frame<0xa0> frame;
        World &w = world();
        int i = name;
        SndBgmStop();
        CSound_LoadSoundFileFromPack(0x2a252c, i, data);
        w.bgmNo = no;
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
        strcat(frame + 0x40, 0x299f80);
        int packFile2 = GetPackFile2(data, frame + 0x40, frame + 0x9c);
        if (!packFile2)
            return;
        LoadSoundInfo(frame + 0x80, packFile2, Member(SetBGMFileFrame, infoSize, frame + 0x9c));
        int n2 = frame + 0x84;
        CSound_SetReverb(0x2a252c, 0, Member(SetBGMFileFrame, info.reverbMode, frame + 0x80), Member(SetBGMFileFrame, info.reverbDepth, uint32_t(n2)));
        printf(int(0x299f90), int(Member(SetBGMFileFrame, info.reverbMode, frame + 0x80)), int(Member(SetBGMFileFrame, info.reverbDepth, uint32_t(n2))));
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
        w.bgmFadeStep = 0;
        w.bgmFadeVol = 0;
    }

    // int SndBgmLoad(int no): the tune loaded (unless it is already): its file (GetBGMFile) read to the buffer, then
    // SetBGMFile. 1 when loaded. s0 no.
    DC_FUNCTION(0x159960, "SndBgmLoad__Fi", void, SndBgmLoad, (int no))
    {
        Frame<0xb0> frame;
        World &w = world();
        if (w.bgmNo == no)
            return;
        GetBGMFile(no, frame + 0x20, frame + 0xa0);
        if (!LoadFile2(frame + 0x20, w.sndReadBuffer, 0, 0))
            return;
        SetBGMFile(no, w.sndReadBuffer, frame + 0xa0);
    }

    // int SndBgmLoadBG(int no, unsigned *to, int *done): the tune's file read in the background (LoadFileBG) unless
    // it is the loaded one (*done cleared first); the read noted (bgmBgNo, bgmBgTo) for SndBgmSyncBG.
    // 1 when started. s2 no, s1 to, s0 done.
    DC_FUNCTION(0x1599f0, "SndBgmLoadBG__FiPUiPi", int, SndBgmLoadBG, (int no, int to, int done))
    {
        Frame<0xc0> frame;
        World &w = world();
        if (done)
            *Pointer<uint32_t>(done) = 0;
        if (w.bgmNo == no)
            return 0;
        GetBGMFile(no, frame + 0x40, 0x1cfb490);
        printf(int(0x299fa8), no);
        if (!LoadFileBG(frame + 0x40, to, done))
            return 0;
        w.bgmBgNo = no;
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
        CSound_SQ_Play(0x2a252c, 0, a0);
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
        CSound_Stop(0x2a252c, 0);
        CSound_StopVoice(0x2a252c, 0);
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
        CSound_SQ_RePlay(0x2a252c, 0);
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
        CSound_SetVol(0x2a252c, 0, vol);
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
        int midiState2 = CSound_GetMidiState(0x2a252c);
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
        w.bgmFadeVol = (Float(sndGetBgmVol) / Float(SndGetDefaultBgmVol())).bits;
        w.bgmFade = 1;
        w.bgmFadeStep = ((Float(w.bgmFadeTo) - asFloat(w.bgmFadeVol)) / Float(frames)).bits;
    }

    // void SndBgmFadeOut(int frames, int to): a fade down to `to` from the volume now. s0 frames.
    DC_FUNCTION(0x159f10, "SndBgmFadeOut__Fii", void, SndBgmFadeOut, (int frames, int to))
    {
        World &w = world();
        if (frames <= 0)
            return;
        w.bgmFadeTo = to;
        w.bgmFadeVol = Float(SndGetBgmVol()).bits;
        w.bgmFade = -1;
        w.bgmFadeStep = ((Float(w.bgmFadeTo) - asFloat(w.bgmFadeVol)) / Float(frames)).bits;
    }

    // void SndBgmFadeInOut(): a frame of the fade: the volume steps; a step below 1e-4 (either way) ends it, as does
    // reaching the target (then the volume is the target); the volume set (fptosi, SndSetBgmVol).
    DC_FUNCTION(0x159f90, "SndBgmFadeInOut__Fv", void, SndBgmFadeInOut, ())
    {
        World &w = world();
        if (!w.bgmFade)
            return;
        Float bgmFadeStep = asFloat(w.bgmFadeStep);
        w.bgmFadeVol = (asFloat(w.bgmFadeVol) + bgmFadeStep).bits;
        if (bgmFadeStep < 0.0f)
            bgmFadeStep = -bgmFadeStep;
        if (bgmFadeStep < asFloat(*Pointer<uint32_t>(0x2a1898)))
            w.bgmFade = 0;
        Float bgmFadeVol = asFloat(w.bgmFadeVol);
        Float f = Float(w.bgmFadeTo);
        bool c;
        if (w.bgmFade > 0)
            c = bgmFadeVol >= f;
        else
            c = bgmFadeVol <= f;
        if (c)
        {
            w.bgmFadeVol = f.bits;
            w.bgmFade = 0;
        }
        SndSetBgmVol(fptosi(asFloat(w.bgmFadeVol)));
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
        w.battleMusicLevel = 0;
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
                Float battleMusicLevel = asFloat(w.battleMusicLevel);
                if (battleMusicLevel < asFloat(*Pointer<uint32_t>(0x2a1874)))
                    w.battleMusicLevel = (battleMusicLevel + asFloat(*Pointer<uint32_t>(0x2a1c4c))).bits;
            }
            else
            {
                int battleMusicWait = w.battleMusicWait;
                if (battleMusicWait)
                    w.battleMusicWait = battleMusicWait - 1;
                else
                {
                    Float f = asFloat(w.battleMusicLevel) - asFloat(*Pointer<uint32_t>(0x2a1c4c));
                    w.battleMusicLevel = f.bits;
                    if (f < asFloat(*Pointer<uint32_t>(0x2a1870)))
                    {
                        w.battleMusicOn = 0;
                        w.battleMusicLevel = 0;
                    }
                }
            }
        }
        if (!w.battleMusicOn && nearest <= 100.0f)
            w.battleMusicOn = 1;
        Float f2 = asFloat(*Pointer<uint32_t>(0x2a1874));
        if (asFloat(w.battleMusicLevel) >= f2)
            w.battleMusicLevel = f2.bits;
        if (asFloat(w.battleMusicLevel) <= 0.0f)
            w.battleMusicLevel = 0;
        *Pointer<uint32_t>(music) = (1.0f - asFloat(w.battleMusicLevel)).bits;
        *Pointer<uint32_t>(ambience) = w.battleMusicLevel;
    }

    // SndSetCamera(float *, float *): it calls sceVu0CopyVector.
    DC_FUNCTION(0x159740, "SndSetCamera__FPfPf", void, SndSetCamera2, (int a0, int a1))
    {
        sceVu0CopyVector(0x1cfb510, a0);
        sceVu0CopyVector(0x1cfb520, a1);
    }

    // GetBGMFile(int, char *, char *): it calls sprintf.
    DC_FUNCTION(0x159790, "GetBGMFile__FiPcPc", int, GetBGMFile, (int a0, int a1, int a2))
    {
        Frame<0x40> frame;
        sprintf(int(frame + 0x30), int(0x299f50), a0);
        sprintf(a1, int(0x299f60), int(frame + 0x30));
        return sprintf(a2, int(0x299f78), int(frame + 0x30));
    }

    // SndBgmFadeOutStop(): it calls SndGetBgmVol, sceGsSyncV, fptosi, SndSetBgmVol, SndStep, SndBgmStop.
    DC_ROUTINE(0x159c50, "SndBgmFadeOutStop__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x159c6c: goto L159c6c;
        case 0x159ca0: goto L159ca0;
        case 0x159cb0: goto L159cb0;
        case 0x159cbc: goto L159cbc;
        case 0x159cc4: goto L159cc4;
        case 0x159c94: goto L159c94;
        case 0x159cdc: goto L159cdc;
        default: break;
        }
        call.open(0x30, saves);
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        if (call.callGuest(8, 0x159de0, 0x159c6c)) // SndGetBgmVol
            return;
    L159c6c:
        f[20] = bozo::ps2f::fromInt(r[2].uw[0]);
        r[2].ud[0] = 0x41200000;
        f[0] = r[2].uw[0];
        f[21] = bozo::fdiv(call.ctx, f[20], f[0]);
        r[16] = {};
        goto L159cc8;
        for (;;)
        {
        L159c94:
            r[4] = {};
            if (call.callGuest(8, 0x112f00, 0x159ca0)) // sceGsSyncV
                return;
        L159ca0:
            f[20] = bozo::fsub(call.ctx, f[20], f[21]);
            f[12] = f[20];
            if (call.callGuest(8, 0x1110b0, 0x159cb0)) // fptosi
                return;
        L159cb0:
            r[4] = r[2];
            if (call.callGuest(8, 0x159d20, 0x159cbc)) // SndSetBgmVol
                return;
        L159cbc:
            if (call.callGuest(8, 0x159350, 0x159cc4)) // SndStep
                return;
        L159cc4:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L159cc8:
            r[2].ud[0] = sd(r[16].ud[0]) < 10 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x159c94))
                return;
        }
        if (call.callGuest(8, 0x159ba0, 0x159cdc)) // SndBgmStop
            return;
    L159cdc:
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0x30, saves);
    }
    DC_RESUMES(0x159c50, 0x159c6c, 0x159ca0, 0x159cb0, 0x159cbc, 0x159cc4, 0x159c94, 0x159cdc);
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
            return *Pointer<uint32_t>((a0 << 2) + 0x26b250);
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
            Pointer<CWeaponElement> weaponElement((i << 2) + self.address);
            weaponElement->sizes[0] = Float(1.0f).bits;
            weaponElement->alphas[0] = Float(1.0f).bits;
            i++;
        }
    }

    // CWeaponElement::Set(float (*)[4], float *, float, int, float): it calls CWeaponElement::Init_Cold,
    // CWeaponElement::Init_Wind, CWeaponElement::Init_Fire, CWeaponElement::Init_Thunder, CWeaponElement::Init_Holy.
    DC_FUNCTION(0x1b7840, "Set__14CWeaponElementFPA4_fPffif", void, CWeaponElement_Set, (Pointer<CWeaponElement> self, int a1, int a2, Float a3, int a4, Float a5))
    {
        self->power = (asFloat(*Pointer<uint32_t>(0x2a1c04)) * (1.0f + a3)).bits;
        self->kind = a4;
        self->spread = a5.bits;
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
        int kind = int16_t(self->kind);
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
        int kind = int16_t(self->kind);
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
        self->count = fptosi(12.0f * asFloat(self->power)) + 2;
        self->emitTime = fptosi(20.0f * asFloat(self->power)) + 10;
        self->emitInterval = 6 - fptosi(3.0f * asFloat(self->power));
        self->emitWait = 0;
        self->cellTimer = 4;
        uint64_t fptodp2 = fptodp(asFloat(*Pointer<uint32_t>(0x2a1b5c)) * asFloat(self->power));
        Float dptofp2 = dptofp(dpadd(*Pointer<uint64_t>(0x2a1858), fptodp2));
        self->spread = (asFloat(self->spread) * dptofp2).bits;
        self->sizeScale = (0.5f + asFloat(*Pointer<uint32_t>(0x2a18c4)) * asFloat(self->power)).bits;
        for (int i = 0; turn(i < 32); i++)
        {
            Pointer<CWeaponElement> weaponElement((i << 2) + self.address);
            weaponElement->scales[0] = 0;
            weaponElement->alphas[0] = 0;
        }
        int i2 = 0;
        for (;;)
        {
            if (i2 >= int16_t(self->count))
                return;
            loopTurned();
            Float f = 2.0f + 6.0f * Float(rand()) / 2.1474836e+09f;
            int n = i2 << 2;
            Pointer<CWeaponElement> weaponElement2(n + self.address);
            weaponElement2->sizes[0] = f.bits;
            weaponElement2->scales[0] = Float(1.0f).bits;
            Pointer<CWeaponElement>(n + self.address)->alphas[0] = (1.0f + 48.0f * Float(rand()) / 2.1474836e+09f).bits;
            int n2 = i2 << 1;
            Pointer<CWeaponElement>(n2 + self.address)->fading[0] = 0;
            Float spread = asFloat(self->spread);
            Float f2 = 2.0f * (spread * Float(rand())) / 2.1474836e+09f - spread;
            int n3 = i2 << 4;
            Pointer<FVector>(n3 + self.address + 32)->x = f2.bits;
            Float spread2 = asFloat(self->spread);
            Member(FVector, y, uint32_t(n3 + self.address + 36)) = (spread2 * Float(rand()) / 2.1474836e+09f - spread2 / 2.0f).bits;
            Float spread3 = asFloat(self->spread);
            Float f3 = 2.0f * (spread3 * Float(rand())) / 2.1474836e+09f - spread3;
            int n4 = n3 + self.address;
            Member(FVector, z, uint32_t(n4 + 40)) = f3.bits;
            Member(FVector, w, uint32_t(n4 + 44)) = Float(1.0f).bits;
            int fptosi2 = fptosi(5.0f * Float(rand()) / 2.1474836e+09f);
            Pointer<CWeaponElement>(n2 + self.address)->cells[0] = fptosi2 * 48;
            i2++;
        }
    }

    // CWeaponElement::Step_Holy(): it calls rand, fptosi.
    DC_FUNCTION(0x1b7de0, "Step_Holy__14CWeaponElementFv", void, CWeaponElement_Step_Holy, (Pointer<CWeaponElement> self))
    {
        int i, i2, n, n2, n3, fptosi2, n4, emitTime, i3, n5;
        int n6, n7, n8, n9, fptosi3;
        Pointer<CWeaponElement> weaponElement, weaponElement2, weaponElement3, weaponElement4;
        Float f, f2, f3, f4, spread, f5, spread2, spread3, f6, f7;
        i = 0;
        for (i2 = 0; turn(i2 < 32); i2++)
        {
            weaponElement = Pointer<CWeaponElement>((i2 << 2) + self.address);
            n = weaponElement.address + 1312;
            if (asFloat(weaponElement->alphas[0]) <= 0.0f)
                i++;
            else
            {
                n2 = (i2 << 4) + self.address;
                Member(FVector, y, uint32_t(n2 + 36)) = (asFloat(Member(FVector, y, uint32_t(n2 + 36))) + 0.5f).bits;
                n3 = weaponElement.address + 1184;
                f = asFloat(weaponElement->scales[0]) - asFloat(*Pointer<uint32_t>(0x2a1c04));
                weaponElement->scales[0] = f.bits;
                if (f <= 0.0f)
                {
                    Element(CWeaponElement, scales, uint32_t(n3)) = 0;
                    Element(CWeaponElement, alphas, uint32_t(n)) = 0;
                }
                if (int16_t(self->cellTimer) == 4)
                {
                    fptosi2 = fptosi(5.0f * Float(rand()) / 2.1474836e+09f);
                    self->cells[i2] = fptosi2 * 48;
                }
                weaponElement2 = Pointer<CWeaponElement>((i2 << 1) + self.address);
                n4 = weaponElement2.address + 1722;
                if (weaponElement2->fading[0])
                {
                    f2 = asFloat(Element(CWeaponElement, alphas, uint32_t(n))) - 8.0f;
                    Element(CWeaponElement, alphas, uint32_t(n)) = f2.bits;
                    if (f2 <= 0.0f)
                        Element(CWeaponElement, alphas, uint32_t(n)) = 0;
                }
                else
                {
                    f3 = asFloat(Element(CWeaponElement, alphas, uint32_t(n))) + 16.0f;
                    Element(CWeaponElement, alphas, uint32_t(n)) = f3.bits;
                    if (f3 >= 128.0f)
                        Element(CWeaponElement, fading, uint32_t(n4)) = 1;
                }
            }
        }
        self->cellTimer--;
        if (!self->cellTimer)
            self->cellTimer = 4;
        emitTime = int16_t(self->emitTime);
        if (emitTime > 0)
        {
            self->emitTime = emitTime - 1;
            self->emitWait--;
            if (int16_t(self->emitWait) <= 0)
            {
                i3 = 0;
                for (;;)
                {
                    if (i3 >= 32)
                        goto L1;
                    loopTurned();
                    n5 = i3 << 2;
                    weaponElement3 = Pointer<CWeaponElement>(n5 + self.address);
                    n6 = weaponElement3.address + 1312;
                    if (0.0f == asFloat(weaponElement3->alphas[0]))
                        break;
                    i3++;
                }
                f4 = 2.0f + 6.0f * Float(rand()) / 2.1474836e+09f;
                weaponElement4 = Pointer<CWeaponElement>(n5 + self.address);
                weaponElement4->sizes[0] = f4.bits;
                weaponElement4->scales[0] = Float(1.0f).bits;
                Element(CWeaponElement, alphas, uint32_t(n6)) = (1.0f + 48.0f * Float(rand()) / 2.1474836e+09f).bits;
                n7 = i3 << 1;
                Pointer<CWeaponElement>(n7 + self.address)->fading[0] = 0;
                spread = asFloat(self->spread);
                f5 = 2.0f * (spread * Float(rand())) / 2.1474836e+09f - spread;
                n8 = i3 << 4;
                Pointer<FVector>(n8 + self.address + 32)->x = f5.bits;
                spread2 = asFloat(self->spread);
                Member(FVector, y, uint32_t(n8 + self.address + 36)) = (spread2 * Float(rand()) / 2.1474836e+09f - spread2 / 2.0f).bits;
                spread3 = asFloat(self->spread);
                f6 = 2.0f * (spread3 * Float(rand())) / 2.1474836e+09f - spread3;
                n9 = n8 + self.address;
                Member(FVector, z, uint32_t(n9 + 40)) = f6.bits;
                Member(FVector, w, uint32_t(n9 + 44)) = Float(1.0f).bits;
                fptosi3 = fptosi(5.0f * Float(rand()) / 2.1474836e+09f);
                Pointer<CWeaponElement>(n7 + self.address)->cells[0] = fptosi3 * 48;
                f7 = Float(rand());
                self->emitWait = fptosi(Float(int16_t(self->emitInterval)) * f7 / 2.1474836e+09f) + 1;
            }
        }
    L1:
        if (i < 32)
            return;
        self->active = 0;
    }

    // CWeaponElement::Draw_Holy(): it calls CTextureManager::GetTexture, sceVu0CopyVector, MGRotTransPers3DSprite,
    // fptoui, set3DSprite.
    DC_FUNCTION(0x1b8290, "Draw_Holy__14CWeaponElementFv", void, CWeaponElement_Draw_Holy, (Pointer<CWeaponElement> self))
    {
        Frame<0x100> frame;
        int texture2 = CTextureManager_GetTexture2(0x1c75870, 0x29bc88, -1);
        sceVu0CopyVector(frame + 0xd0, self->anchor);
        Member(FVector, w, frame + 0xec) = Float(1.0f).bits;
        int i = 0;
        for (;;)
        {
            if (i >= 32)
                return;
            loopTurned();
            int cells = int16_t(self->cells[i]);
            Pointer<CWeaponElement> weaponElement((i << 2) + self.address);
            int n = weaponElement.address + 1312;
            if (asFloat(weaponElement->alphas[0]) > 0.0f)
            {
                Float f = asFloat(self->sizeScale) * (asFloat(weaponElement->sizes[0]) * asFloat(weaponElement->scales[0]));
                int n2 = (i << 4) + self.address;
                Pointer<FVector>(frame + 0xe0)->x = (asFloat(Pointer<FVector>(frame + 0xd0)->x) + asFloat(Pointer<FVector>(n2 + 32)->x)).bits;
                Member(FVector, y, frame + 0xe4) = (asFloat(Member(FVector, y, frame + 0xd4)) + asFloat(Member(FVector, y, uint32_t(n2 + 36)))).bits;
                Member(FVector, z, frame + 0xe8) = (asFloat(Member(FVector, z, frame + 0xd8)) + asFloat(Member(FVector, z, uint32_t(n2 + 40)))).bits;
                int n3 = frame + 0xc0;
                if (MGRotTransPers3DSprite(frame + 0x90, n3, frame + 0xe0, f, f / 2.0f, 0) == 1)
                {
                    int n4 = frame + 0xa0;
                    *Pointer<uint32_t>(n4) = *Pointer<uint32_t>(n3);
                    *Pointer<uint32_t>(frame + 0xa4) = Member(IntVector, y, frame + 0x94);
                    *Pointer<uint32_t>(frame + 0xa8) = Member(IntVector, z, frame + 0x98);
                    int n5 = frame + 0xb0;
                    *Pointer<uint32_t>(n5) = Pointer<IntVector>(frame + 0x90)->x;
                    *Pointer<uint32_t>(frame + 0xb4) = *Pointer<uint32_t>(frame + 0xc4);
                    *Pointer<uint32_t>(frame + 0xb8) = *Pointer<uint32_t>(frame + 0xc8);
                    Pointer<IntRect>(frame + 0xf0)->x = Float(Float::raw(0xd0)).bits;
                    Member(IntRect, y, frame + 0xf4) = cells;
                    Member(IntRect, w, frame + 0xf8) = Float(Float::raw(0x30)).bits;
                    Member(IntRect, h, frame + 0xfc) = Float(Float::raw(0x30)).bits;
                    set3DSprite2(0, texture2, frame + 0xf0, frame + 0x90, n4, n5, n3, fptoui(asFloat(Element(CWeaponElement, alphas, uint32_t(n)))));
                }
            }
            i++;
        }
    }

    // CWeaponElement::Init_Cold(float *): it calls fptosi, fptodp, dpadd, dptofp, rand.
    DC_FUNCTION(0x1b8480, "Init_Cold__14CWeaponElementFPf", void, CWeaponElement_Init_Cold, (Pointer<CWeaponElement> self, int a1))
    {
        self->count = fptosi(12.0f * asFloat(self->power)) + 2;
        self->emitTime = fptosi(20.0f * asFloat(self->power)) + 10;
        self->emitInterval = 6 - fptosi(3.0f * asFloat(self->power));
        self->emitWait = 0;
        self->cellTimer = 4;
        uint64_t fptodp2 = fptodp(asFloat(*Pointer<uint32_t>(0x2a1b5c)) * asFloat(self->power));
        Float dptofp2 = dptofp(dpadd(*Pointer<uint64_t>(0x2a1858), fptodp2));
        self->spread = (asFloat(self->spread) * dptofp2).bits;
        self->sizeScale = (0.5f + asFloat(*Pointer<uint32_t>(0x2a18c4)) * asFloat(self->power)).bits;
        for (int i = 0; turn(i < 32); i++)
        {
            Pointer<CWeaponElement> weaponElement((i << 2) + self.address);
            weaponElement->scales[0] = 0;
            weaponElement->alphas[0] = 0;
        }
        int i2 = 0;
        for (;;)
        {
            if (i2 >= int16_t(self->count))
                return;
            loopTurned();
            Float f = 3.0f + 6.0f * Float(rand()) / 2.1474836e+09f;
            int n = i2 << 2;
            Pointer<CWeaponElement> weaponElement2(n + self.address);
            weaponElement2->sizes[0] = f.bits;
            weaponElement2->scales[0] = Float(1.0f).bits;
            Pointer<CWeaponElement>(n + self.address)->alphas[0] = (1.0f + 48.0f * Float(rand()) / 2.1474836e+09f).bits;
            int n2 = i2 << 1;
            Pointer<CWeaponElement>(n2 + self.address)->fading[0] = 0;
            Float spread = asFloat(self->spread);
            Float f2 = 2.0f * (spread * Float(rand())) / 2.1474836e+09f - spread;
            int n3 = i2 << 4;
            Pointer<FVector>(n3 + self.address + 32)->x = f2.bits;
            Float spread2 = asFloat(self->spread);
            Member(FVector, y, uint32_t(n3 + self.address + 36)) = (spread2 / 2.0f + spread2 * Float(rand()) / 2.1474836e+09f).bits;
            Float spread3 = asFloat(self->spread);
            Float f3 = 2.0f * (spread3 * Float(rand())) / 2.1474836e+09f - spread3;
            int n4 = n3 + self.address;
            Member(FVector, z, uint32_t(n4 + 40)) = f3.bits;
            Member(FVector, w, uint32_t(n4 + 44)) = Float(1.0f).bits;
            int fptosi2 = fptosi(5.0f * Float(rand()) / 2.1474836e+09f);
            Pointer<CWeaponElement>(n2 + self.address)->cells[0] = fptosi2 * 48;
            i2++;
        }
    }

    // CWeaponElement::Step_Cold(): it calls rand, fptosi.
    DC_FUNCTION(0x1b87c0, "Step_Cold__14CWeaponElementFv", void, CWeaponElement_Step_Cold, (Pointer<CWeaponElement> self))
    {
        int i, i2, n, n2, rand2, n3, n4, fptosi2, n5, emitTime;
        int i3, n6, n7, n8, n9, n10, fptosi3;
        Pointer<CWeaponElement> weaponElement, weaponElement2, weaponElement3, weaponElement4, weaponElement5;
        Float f, f2, f3, f4, spread, f5, spread2, spread3, f6, f7;
        i = 0;
        for (i2 = 0; turn(i2 < 32); i2++)
        {
            n = i2 << 2;
            weaponElement = Pointer<CWeaponElement>(n + self.address);
            n2 = weaponElement.address + 1312;
            if (asFloat(weaponElement->alphas[0]) <= 0.0f)
                i++;
            else
            {
                rand2 = rand();
                n3 = (i2 << 4) + self.address;
                Member(FVector, y, uint32_t(n3 + 36)) = (asFloat(Member(FVector, y, uint32_t(n3 + 36))) - (asFloat(*Pointer<uint32_t>(0x2a1870)) + asFloat(*Pointer<uint32_t>(0x2a1a80)) * Float(rand2) / 2.1474836e+09f)).bits;
                weaponElement2 = Pointer<CWeaponElement>(n + self.address);
                n4 = weaponElement2.address + 1184;
                f = asFloat(weaponElement2->scales[0]) - asFloat(*Pointer<uint32_t>(0x2a1c04));
                weaponElement2->scales[0] = f.bits;
                if (f <= 0.0f)
                {
                    Element(CWeaponElement, scales, uint32_t(n4)) = 0;
                    Element(CWeaponElement, alphas, uint32_t(n2)) = 0;
                }
                if (int16_t(self->cellTimer) == 4)
                {
                    fptosi2 = fptosi(5.0f * Float(rand()) / 2.1474836e+09f);
                    self->cells[i2] = fptosi2 * 48;
                }
                weaponElement3 = Pointer<CWeaponElement>((i2 << 1) + self.address);
                n5 = weaponElement3.address + 1722;
                if (weaponElement3->fading[0])
                {
                    f2 = asFloat(Element(CWeaponElement, alphas, uint32_t(n2))) - 6.0f;
                    Element(CWeaponElement, alphas, uint32_t(n2)) = f2.bits;
                    if (f2 <= 0.0f)
                        Element(CWeaponElement, alphas, uint32_t(n2)) = 0;
                }
                else
                {
                    f3 = asFloat(Element(CWeaponElement, alphas, uint32_t(n2))) + 12.0f;
                    Element(CWeaponElement, alphas, uint32_t(n2)) = f3.bits;
                    if (f3 >= 128.0f)
                        Element(CWeaponElement, fading, uint32_t(n5)) = 1;
                }
            }
        }
        self->cellTimer--;
        if (!self->cellTimer)
            self->cellTimer = 4;
        emitTime = int16_t(self->emitTime);
        if (emitTime > 0)
        {
            self->emitTime = emitTime - 1;
            self->emitWait--;
            if (int16_t(self->emitWait) <= 0)
            {
                i3 = 0;
                for (;;)
                {
                    if (i3 >= 32)
                        goto L1;
                    loopTurned();
                    n6 = i3 << 2;
                    weaponElement4 = Pointer<CWeaponElement>(n6 + self.address);
                    n7 = weaponElement4.address + 1312;
                    if (0.0f == asFloat(weaponElement4->alphas[0]))
                        break;
                    i3++;
                }
                f4 = 3.0f + 6.0f * Float(rand()) / 2.1474836e+09f;
                weaponElement5 = Pointer<CWeaponElement>(n6 + self.address);
                weaponElement5->sizes[0] = f4.bits;
                weaponElement5->scales[0] = Float(1.0f).bits;
                Element(CWeaponElement, alphas, uint32_t(n7)) = (1.0f + 48.0f * Float(rand()) / 2.1474836e+09f).bits;
                n8 = i3 << 1;
                Pointer<CWeaponElement>(n8 + self.address)->fading[0] = 0;
                spread = asFloat(self->spread);
                f5 = 2.0f * (spread * Float(rand())) / 2.1474836e+09f - spread;
                n9 = i3 << 4;
                Pointer<FVector>(n9 + self.address + 32)->x = f5.bits;
                spread2 = asFloat(self->spread);
                Member(FVector, y, uint32_t(n9 + self.address + 36)) = (spread2 / 2.0f + spread2 * Float(rand()) / 2.1474836e+09f).bits;
                spread3 = asFloat(self->spread);
                f6 = 2.0f * (spread3 * Float(rand())) / 2.1474836e+09f - spread3;
                n10 = n9 + self.address;
                Member(FVector, z, uint32_t(n10 + 40)) = f6.bits;
                Member(FVector, w, uint32_t(n10 + 44)) = Float(1.0f).bits;
                fptosi3 = fptosi(5.0f * Float(rand()) / 2.1474836e+09f);
                Pointer<CWeaponElement>(n8 + self.address)->cells[0] = fptosi3 * 48;
                f7 = Float(rand());
                self->emitWait = fptosi(Float(int16_t(self->emitInterval)) * f7 / 2.1474836e+09f) + 1;
            }
        }
    L1:
        if (i < 32)
            return;
        self->active = 0;
    }

    // CWeaponElement::Draw_Cold(): it calls CTextureManager::GetTexture, sceVu0CopyVector, MGRotTransPers3DSprite,
    // fptoui, set3DSprite.
    DC_FUNCTION(0x1b8ca0, "Draw_Cold__14CWeaponElementFv", void, CWeaponElement_Draw_Cold, (Pointer<CWeaponElement> self))
    {
        Frame<0x100> frame;
        int texture2 = CTextureManager_GetTexture2(0x1c75870, 0x29bc88, -1);
        sceVu0CopyVector(frame + 0xd0, self->anchor);
        Member(FVector, w, frame + 0xec) = Float(1.0f).bits;
        int i = 0;
        for (;;)
        {
            if (i >= 32)
                return;
            loopTurned();
            int cells = int16_t(self->cells[i]);
            Pointer<CWeaponElement> weaponElement((i << 2) + self.address);
            int n = weaponElement.address + 1312;
            if (asFloat(weaponElement->alphas[0]) > 0.0f)
            {
                Float f = asFloat(self->sizeScale) * (asFloat(weaponElement->sizes[0]) * asFloat(weaponElement->scales[0]));
                int n2 = (i << 4) + self.address;
                Pointer<FVector>(frame + 0xe0)->x = (asFloat(Pointer<FVector>(frame + 0xd0)->x) + asFloat(Pointer<FVector>(n2 + 32)->x)).bits;
                Member(FVector, y, frame + 0xe4) = (asFloat(Member(FVector, y, frame + 0xd4)) + asFloat(Member(FVector, y, uint32_t(n2 + 36)))).bits;
                Member(FVector, z, frame + 0xe8) = (asFloat(Member(FVector, z, frame + 0xd8)) + asFloat(Member(FVector, z, uint32_t(n2 + 40)))).bits;
                int n3 = frame + 0xc0;
                if (MGRotTransPers3DSprite(frame + 0x90, n3, frame + 0xe0, f, f / 2.0f, 0) == 1)
                {
                    int n4 = frame + 0xa0;
                    *Pointer<uint32_t>(n4) = *Pointer<uint32_t>(n3);
                    *Pointer<uint32_t>(frame + 0xa4) = Member(IntVector, y, frame + 0x94);
                    *Pointer<uint32_t>(frame + 0xa8) = Member(IntVector, z, frame + 0x98);
                    int n5 = frame + 0xb0;
                    *Pointer<uint32_t>(n5) = Pointer<IntVector>(frame + 0x90)->x;
                    *Pointer<uint32_t>(frame + 0xb4) = *Pointer<uint32_t>(frame + 0xc4);
                    *Pointer<uint32_t>(frame + 0xb8) = *Pointer<uint32_t>(frame + 0xc8);
                    Pointer<IntRect>(frame + 0xf0)->x = Float(Float::raw(0xa0)).bits;
                    Member(IntRect, y, frame + 0xf4) = cells;
                    Member(IntRect, w, frame + 0xf8) = Float(Float::raw(0x30)).bits;
                    Member(IntRect, h, frame + 0xfc) = Float(Float::raw(0x30)).bits;
                    set3DSprite2(0, texture2, frame + 0xf0, frame + 0x90, n4, n5, n3, fptoui(asFloat(Element(CWeaponElement, alphas, uint32_t(n)))));
                }
            }
            i++;
        }
    }

    // CWeaponElement::Init_Wind(float *): it calls fptosi, fptodp, dpadd, dptofp, rand, sceVu0CopyVector,
    // sceVu0Normalize, sceVu0ScaleVector.
    DC_FUNCTION(0x1b8e90, "Init_Wind__14CWeaponElementFPf", void, CWeaponElement_Init_Wind, (Pointer<CWeaponElement> self, int a1))
    {
        self->count = fptosi(10.0f * asFloat(self->power)) + 1;
        self->emitTime = fptosi(20.0f * asFloat(self->power)) + 10;
        self->emitInterval = 8 - fptosi(4.0f * asFloat(self->power));
        self->emitWait = 0;
        self->cellTimer = 4;
        uint64_t fptodp2 = fptodp(asFloat(*Pointer<uint32_t>(0x2a1b5c)) * asFloat(self->power));
        Float dptofp2 = dptofp(dpadd(*Pointer<uint64_t>(0x2a1858), fptodp2));
        self->spread = (asFloat(self->spread) * dptofp2).bits;
        self->sizeScale = (0.5f + asFloat(*Pointer<uint32_t>(0x2a1d78)) * (asFloat(*Pointer<uint32_t>(0x2a18c4)) * asFloat(self->power))).bits;
        for (int i = 0; turn(i < 32); i++)
        {
            Pointer<CWeaponElement> weaponElement((i << 2) + self.address);
            weaponElement->scales[0] = 0;
            weaponElement->alphas[0] = 0;
        }
        int i2 = 0;
        for (;;)
        {
            if (i2 >= int16_t(self->count))
                return;
            loopTurned();
            Float f = 2.0f + 4.0f * Float(rand()) / 2.1474836e+09f;
            int n = i2 << 2;
            Pointer<CWeaponElement> weaponElement2(n + self.address);
            weaponElement2->sizes[0] = f.bits;
            weaponElement2->scales[0] = Float(1.0f).bits;
            Pointer<CWeaponElement>(n + self.address)->alphas[0] = (1.0f + 48.0f * Float(rand()) / 2.1474836e+09f).bits;
            int n2 = i2 << 1;
            Pointer<CWeaponElement>(n2 + self.address)->fading[0] = 0;
            Float spread = asFloat(self->spread);
            Float f2 = 2.0f * (spread * Float(rand())) / 2.1474836e+09f - spread;
            int n3 = i2 << 4;
            Pointer<FVector>(n3 + self.address + 32)->x = f2.bits;
            Float spread2 = asFloat(self->spread);
            Member(FVector, y, uint32_t(n3 + self.address + 36)) = (2.0f * (spread2 * Float(rand())) / 2.1474836e+09f - spread2).bits;
            Float spread3 = asFloat(self->spread);
            Float f3 = 2.0f * (spread3 * Float(rand())) / 2.1474836e+09f - spread3;
            int n4 = n3 + self.address;
            Member(FVector, z, uint32_t(n4 + 40)) = f3.bits;
            Member(FVector, w, uint32_t(n4 + 44)) = Float(1.0f).bits;
            int n5 = n4 + 544;
            sceVu0CopyVector(n5, n4 + 32);
            sceVu0Normalize(n5, n5);
            int rand2 = rand();
            sceVu0ScaleVector(n5, n5, asFloat(*Pointer<uint32_t>(0x2a1a80)) * Float(rand2) / 2.1474836e+09f);
            int rand3 = rand();
            Float f4 = asFloat(*Pointer<uint32_t>(0x2a1c34));
            Pointer<CWeaponElement>(n + self.address)->angles[0] = (2.0f * (f4 * Float(rand3)) / 2.1474836e+09f - f4).bits;
            int rand4 = rand();
            Pointer<CWeaponElement>(n + self.address)->spins[0] = (asFloat(*Pointer<uint32_t>(0x2a1d80)) + asFloat(*Pointer<uint32_t>(0x2a1d7c)) * Float(rand4) / 2.1474836e+09f).bits;
            int fptosi2 = fptosi(5.0f * Float(rand()) / 2.1474836e+09f);
            Pointer<CWeaponElement>(n2 + self.address)->cells[0] = fptosi2 * 48;
            i2++;
        }
    }

    // CWeaponElement::Step_Wind(): it calls rand, fptosi, sceVu0CopyVector, sceVu0Normalize, sceVu0ScaleVector.
    DC_FUNCTION(0x1b92d0, "Step_Wind__14CWeaponElementFv", void, CWeaponElement_Step_Wind, (Pointer<CWeaponElement> self))
    {
        int i, i2, n, n2, n3, n4, fptosi2, n5, n6, emitTime;
        int i3, n7, n8, n9, n10, n11, n12, rand2, rand3, rand4;
        int fptosi3;
        Pointer<CWeaponElement> weaponElement, weaponElement2, weaponElement3, weaponElement4, weaponElement5;
        Float f, f2, f3, f4, spread, f5, spread2, spread3, f6, f7;
        Float f8;
        i = 0;
        for (i2 = 0; turn(i2 < 32); i2++)
        {
            n = i2 << 2;
            weaponElement = Pointer<CWeaponElement>(n + self.address);
            n2 = weaponElement.address + 1312;
            if (asFloat(weaponElement->alphas[0]) <= 0.0f)
                i++;
            else
            {
                n3 = i2 << 1;
                weaponElement2 = Pointer<CWeaponElement>(n3 + self.address);
                n4 = weaponElement2.address + 1722;
                if (weaponElement2->fading[0])
                {
                    f = asFloat(Element(CWeaponElement, alphas, uint32_t(n2))) - 4.0f;
                    Element(CWeaponElement, alphas, uint32_t(n2)) = f.bits;
                    if (f <= 0.0f)
                        Element(CWeaponElement, alphas, uint32_t(n2)) = 0;
                }
                else
                {
                    f2 = asFloat(Element(CWeaponElement, alphas, uint32_t(n2))) + 32.0f;
                    Element(CWeaponElement, alphas, uint32_t(n2)) = f2.bits;
                    if (f2 >= 128.0f)
                        Element(CWeaponElement, fading, uint32_t(n4)) = 1;
                }
                if (int16_t(self->cellTimer) == 4)
                {
                    fptosi2 = fptosi(5.0f * Float(rand()) / 2.1474836e+09f);
                    Pointer<CWeaponElement>(n3 + self.address)->cells[0] = fptosi2 * 48;
                }
                weaponElement3 = Pointer<CWeaponElement>(n + self.address);
                n5 = weaponElement3.address + 1460;
                f3 = asFloat(weaponElement3->angles[0]) + asFloat(weaponElement3->spins[0]);
                weaponElement3->angles[0] = f3.bits;
                if (f3 > asFloat(*Pointer<uint32_t>(0x2a1c34)))
                    Element(CWeaponElement, angles, uint32_t(n5)) = (asFloat(Element(CWeaponElement, angles, uint32_t(n5))) - asFloat(*Pointer<uint32_t>(0x2a1d94))).bits;
                n6 = (i2 << 4) + self.address;
                Pointer<FVector>(n6 + 32)->x = (asFloat(Pointer<FVector>(n6 + 32)->x) + asFloat(Pointer<FVector>(n6 + 544)->x)).bits;
                Member(FVector, y, uint32_t(n6 + 36)) = (asFloat(Member(FVector, y, uint32_t(n6 + 36))) + asFloat(*Pointer<uint32_t>(0x2a1d0c))).bits;
                Member(FVector, z, uint32_t(n6 + 40)) = (asFloat(Member(FVector, z, uint32_t(n6 + 40))) + asFloat(Member(FVector, z, uint32_t(n6 + 552)))).bits;
            }
        }
        self->cellTimer--;
        if (!self->cellTimer)
            self->cellTimer = 4;
        emitTime = int16_t(self->emitTime);
        if (emitTime > 0)
        {
            self->emitTime = emitTime - 1;
            self->emitWait--;
            if (int16_t(self->emitWait) <= 0)
            {
                i3 = 0;
                for (;;)
                {
                    if (i3 >= 32)
                        goto L1;
                    loopTurned();
                    n7 = i3 << 2;
                    weaponElement4 = Pointer<CWeaponElement>(n7 + self.address);
                    n8 = weaponElement4.address + 1312;
                    if (0.0f == asFloat(weaponElement4->alphas[0]))
                        break;
                    i3++;
                }
                f4 = 2.0f + 4.0f * Float(rand()) / 2.1474836e+09f;
                weaponElement5 = Pointer<CWeaponElement>(n7 + self.address);
                weaponElement5->sizes[0] = f4.bits;
                weaponElement5->scales[0] = Float(1.0f).bits;
                Element(CWeaponElement, alphas, uint32_t(n8)) = (1.0f + 48.0f * Float(rand()) / 2.1474836e+09f).bits;
                n9 = i3 << 1;
                Pointer<CWeaponElement>(n9 + self.address)->fading[0] = 0;
                spread = asFloat(self->spread);
                f5 = 2.0f * (spread * Float(rand())) / 2.1474836e+09f - spread;
                n10 = i3 << 4;
                Pointer<FVector>(n10 + self.address + 32)->x = f5.bits;
                spread2 = asFloat(self->spread);
                Member(FVector, y, uint32_t(n10 + self.address + 36)) = (2.0f * (spread2 * Float(rand())) / 2.1474836e+09f - spread2).bits;
                spread3 = asFloat(self->spread);
                f6 = 2.0f * (spread3 * Float(rand())) / 2.1474836e+09f - spread3;
                n11 = n10 + self.address;
                Member(FVector, z, uint32_t(n11 + 40)) = f6.bits;
                Member(FVector, w, uint32_t(n11 + 44)) = Float(1.0f).bits;
                n12 = n11 + 544;
                sceVu0CopyVector(n12, n11 + 32);
                sceVu0Normalize(n12, n12);
                rand2 = rand();
                sceVu0ScaleVector(n12, n12, asFloat(*Pointer<uint32_t>(0x2a1a80)) * Float(rand2) / 2.1474836e+09f);
                rand3 = rand();
                f7 = asFloat(*Pointer<uint32_t>(0x2a1c34));
                Pointer<CWeaponElement>(n7 + self.address)->angles[0] = (2.0f * (f7 * Float(rand3)) / 2.1474836e+09f - f7).bits;
                rand4 = rand();
                Pointer<CWeaponElement>(n7 + self.address)->spins[0] = (asFloat(*Pointer<uint32_t>(0x2a1d80)) + asFloat(*Pointer<uint32_t>(0x2a1d7c)) * Float(rand4) / 2.1474836e+09f).bits;
                fptosi3 = fptosi(5.0f * Float(rand()) / 2.1474836e+09f);
                Pointer<CWeaponElement>(n9 + self.address)->cells[0] = fptosi3 * 48;
                f8 = Float(rand());
                self->emitWait = fptosi(Float(int16_t(self->emitInterval)) * f8 / 2.1474836e+09f) + 1;
            }
        }
    L1:
        if (i < 32)
            return;
        self->active = 0;
    }
}
