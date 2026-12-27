// The title overlay's wait for a key (WaitKeyProcess: while the title waits (0x1DE1B24), the first frame keeps the
// scene's start alpha; then START or the cross opens the menu (CMenu at 0x1E0CDF0: 5 brightens it and starts it,
// 3 ends the wait, anything else dims it)) and the spirit king's effect (EffectSeireiKing: the scene's spirit king
// placed at its model's position, stepped every other frame, drawn), and the demo's pause (PauseProcess). Their frame
// counters, the pause's state and the first-call bytes (function statics) left guest RAM for the native world
// (world.h: titleWait..., seireiKing..., titlePause...).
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

    // void WaitKeyProcess(): see above. The scene (gp - 0x67FC, 0x11B0 bytes each from 0x1E09BC0) gives the alpha
    // (gp - 0x67E0); nothing while opPause is set; the pad at 0x1CBC540 (0x12B870: 0x20 START, 0x40 the cross);
    // the subtitle window's state (0x14E080), its start (0x14E170), its two text speeds (opMes1's textSpeed, textSpeedNormal).
    DC_OVERLAY_FUNCTION(title, 0x1daff10, "WaitKeyProcess__Fv", void, WaitKeyProcess, ())
    {
        World &w = world();
        if (!w.titleWaitStarted)
        {
            w.titleWait = 0;
            w.titleWaitStarted = 1;
        }
        if (!w.titleWait2Started)
        {
            w.titleWait2 = 0;
            w.titleWait2Started = 1;
        }
        if (!opScript().waiting)
        {
            w.titleWait = 0;
            w.titleWait2 = 0;
            opMes1().textSpeed = 1.0f;
            opMes1().textSpeedNormal = 1.0f;
            return;
        }
        if (!w.titleWait)
        {
            w.opMotionEnd = Cam[w.opDancerScene].motion.state.time;
            w.titleWait = 1;
        }
        if (w.opPause)
            return;
        if (!CGamePad_Down(GamePad, 32) && !CGamePad_Down(GamePad, 64))
            return;
        if (ClsMes_State(Mes1) == 5)
        {
            opMes1().textSpeed = 1.0f;
            opMes1().textSpeedNormal = 1.0f;
            ClsMes_GoNextPage(Mes1);
            return;
        }
        if (ClsMes_State(Mes1) == 3)
        {
            opScript().waiting = 0;
            w.titleWait = 0;
            return;
        }
        opMes1().textSpeed = 0.0f;
        opMes1().textSpeedNormal = 0.0f;
    }

    // void EffectSeireiKing(float alpha): the scene's model (its name at 0x1E0998C + 0x11B0 * scene) looked up
    // (0x128700 with 0x1DDFE18), its position into sp + 0x20 (0x1281B0) and copied to sp + 0x60; the texture block
    // 0..4 set (0x133070); unless paused (opPause), CSeireiKing::Step at 0x1E2E490 every other frame; then its
    // Draw(sp + 0x60, alpha, 2). f20 the alpha (at sp + 0).
    DC_OVERLAY_FUNCTION(title, 0x1dc6c70, "EffectSeireiKing__Ff", void, EffectSeireiKing, (Float alpha))
    {
        Frame<0x70> frame;
        Pointer<FMatrix> lWMatrix(frame + 0x20);
        Pointer<FVector> vector(frame + 0x60);
        World &w = world();
        Pointer<CFrame> frame2 = CFrame_SearchFrame(Cam[w.opDancerScene].rootFrame, "hikari");
        if (!frame2)
            return;
        CFrame_GetLWMatrix(frame2, lWMatrix);
        CTextureManager_ReloadTexture(TexManager, 0, 4);
        for (uint32_t count = 0; count < 3; count++)
            *Pointer<uint32_t>(vector.address + 4 * count) = *Pointer<uint32_t>(frame + 0x50 + 4 * count);
        if (!w.opPause)
        {
            if (!w.seireiKingStarted)
            {
                w.seireiKingFrames = 0;
                w.seireiKingStarted = 1;
            }
            w.seireiKingFrames++;
            if (w.seireiKingFrames >= 2)
                w.seireiKingFrames = 0;
            if (!w.seireiKingFrames)
                CSeireiKing_Step(g_SeireiKing);
        }
        CSeireiKing_Draw(g_SeireiKing, vector, alpha, 2);
    }
    // void PauseProcess(): the title demo's pause, while no fade runs (CDispFade at 0x1E0E5B0 at rate 0) and the
    // demo is not ending (world.h: opEnding). A frame after a resume (the state set) the pause ends (it and opPause
    // cleared). Else not paused: START pauses (the four channels 12 to 15 of the sound (0x146960 on gp - 0x72C4) to
    // volume 0 with 0x146910 (0, and 1 when 0x1DE1B18 is set) first), opPause set, the scene's alpha (gp -
    // 0x67FC, 0x11B0 bytes each from 0x1E09BC0) kept in opMotionEnd. Paused: START resumes (the channels back to
    // 0x100, 0x1455A0 with 1 when 0x1DE1B18 is set and 0 unless opBgmStop is -1); the cross ends the demo (the
    // background reads waited out, opEnding set, a fade out over one second).
    DC_OVERLAY_FUNCTION(title, 0x1dafc50, "PauseProcess__Fv", void, PauseProcess, ())
    {
        World &w = world();
        if (!w.titlePauseStarted)
        {
            w.titlePause = 0;
            w.titlePauseStarted = 1;
        }
        if (0.0 != Double(CDispFade_GetRate(DispFade_2)))
            return;
        if (w.titlePause)
        {
            w.titlePause = 0;
            w.opPause = 0;
            return;
        }
        if (w.opEnding)
            return;
        if (!w.opPause)
        {
            if (!CGamePad_Down(GamePad, 2048))
                return;
            CSound_Stop(CSnd, 0);
            if (opScript().act)
                CSound_Stop(CSnd, 1);
            uint32_t count = 0;
            for (;;)
            {
                if (count >= 4)
                {
                    w.opPause = 1;
                    w.titlePause = 0;
                    w.opMotionEnd = Cam[w.opDancerScene].motion.state.time;
                    return;
                }
                CSound_SetVol(CSnd, 15 - count, 0);
                count++;
            }
        }
        if (w.opPause != 1)
            return;
        if (!CGamePad_Down(GamePad, 32))
        {
            if (!CGamePad_Down(GamePad, 64))
                return;
            for (;; loopTurned())
            {
                if (!ReadBGSync())
                {
                    w.opEnding = 1;
                    CDispFade_FadeOutStart(DispFade_2, 1.0f, 0);
                    return;
                }
            }
        }
        w.titlePause = 1;
        for (uint32_t count = 0; count < 4; count++)
            CSound_SetVol(CSnd, 15 - count, 256);
        if (opScript().act)
            CSound_SQ_RePlay(CSnd, 1);
        if (w.opBgmStop == -1)
            return;
        CSound_SQ_RePlay(CSnd, 0);
    }

    // SoundStop(): it calls SndStopAllSe, CSound::Stop, CSound::StopVoice.
    DC_OVERLAY_FUNCTION(title, 0x1dafed0, "SoundStop__Fv", void, SoundStop, ())
    {
        SndStopAllSe();
        CSound_Stop(CSnd, 0);
        CSound_StopVoice(CSnd, 0);
    }
}
