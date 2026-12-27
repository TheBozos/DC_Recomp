// The title overlay's "rush" mode (the opening's attract run): RushInit sets the run up (the data buffers, the
// follow camera, the render info, the sound with its sets and music, the script, a fade in) and RushLoop runs a frame
// of it until START or the script ends it, then waits out the reads, fades to black and stops the sound. The ending
// flag, its frame count and a word RushInit sets left guest RAM for the native world (world.h: rush...); the other
// words it sets are read by the title's draw routines. SoundProcess plays the rush's sounds (its statics: world.h:
// rushBgmPlayed...), MotionProcess moves its characters (world.h: rushMotionCue, rushScriptFrames).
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

    // void RushInit(): wait_now_loading_vsync; InitializeDataBuffer; SetDataBuffer for 0x1E3D020 (0x77A10),
    // 0x1E50AC0 (30000), 0x1DEFEB0 (0x3F7A0), 0x1E50AD0 (30000), 0x1E50AE0 (10000), 0x2AB030 (250000);
    // SetPacketReadBuffer(50000, 0x57E40); the follow camera (distance 80, height 0, follow 0, 0, 0, a step);
    // MGSetRenderInfo(800, 6, 65535); a wait; SndInitialize(4, 30, 4, 5), the sound's read buffer (readBuffer),
    // sound set 0x135, no ambience, voice set 0, the music's start with tune 25; a wait; the reads started, 0x1E2E9DC
    // and 0x1E2E9E0 cleared, DataLoad; a wait; the script (0x1DDFE60) loaded; the fade at 128 going out. Then the
    // run's words: not ending, 0 frames, gp - 0x6444 set, the title's spin from gp - 0x7EEC (1.57), its menu shown,
    // the title's fade, its wait, Atla's light pulse and scene A's once-only thunder cleared.
    DC_OVERLAY_FUNCTION(title, 0x1dc8c50, "RushInit__Fv", void, RushInit, ())
    {
        World &w = world();
        static constexpr int kBuffers0[] = {0x1e3d020, 0x1e50ac0, 0x1defeb0, 0x1e50ad0, 0x1e50ae0, 0x2ab030};
        static constexpr int kBuffers1[] = {0x77a10, 0x7530, 0x3f7a0, 0x7530, 0x2710, 0x3d090};
        // size's lui, else the address's).
        uint32_t bufferNo = 0;
        wait_now_loading_vsync();
        InitializeDataBuffer();
        while (bufferNo < 6)
        {
            SetDataBuffer(kBuffers0[int(bufferNo)], kBuffers1[int(bufferNo)]);
            bufferNo++;
        }
        SetPacketReadBuffer(50000, 360000);
        CCameraFollow_SetDistance(MainCamera_4, 80.0f);
        CCameraFollow_SetHeight(MainCamera_4, 0.0f);
        CCameraFollow_SetFollow(MainCamera_4, 0.0f, 0.0f, 0.0f);
        CCameraFollow_Step(MainCamera_4, 0);
        MGSetRenderInfo(800.0f, 6.0f, Float(65535));
        wait_now_loading_vsync();
        SndInitialize(4, 30, 4, 5);
        SndSetReadBuffer(w.readBuffer);
        SndSoundLoad(309);
        SndAmbientPlay(0);
        SndVoiceLoad(0);
        SndBgmInit();
        SndBgmLoad(25);
        wait_now_loading_vsync();
        StartReadBG();
        titleScript().dataLoad = 0;
        titleScript().initAct = 0;
        DataLoad();
        wait_now_loading_vsync();
        CScript_Load(g_CScript_2, "rmdat/rmdat.scr");
        CDispFade_FadeInit(DispFade_3, 128.0f);
        CDispFade_FadeOutStart(DispFade_3, 128.0f, 0);
        w.rushEnding = 0;
        w.rushFrames = 0;
        w.rushWord = 1;
        w.titleSpin = 1.57f;
        w.titleMenuShown = 1;
        w.titleStartAlpha = 0;
        w.titleStartWait = 0;
        w.atraLightPhase = 0.0f;
        w.titleThunderOnce = 0;
    }
    DC_OVERLAY_WAITS(title, 0x1dc8c50);

    // bool RushLoop(): the reads served, the script stepped, DataLoad, the motion, the draw, the fade's in and out,
    // the sound. START (unless already ending), once the reads are in, starts a fade out over 8 frames and the
    // music's fade (SndBgmFadeOut(32, 0)): ending. Ending, the frames count up by 8 to 128, then the reads waited
    // out, the screen black (0x12E090(0, 0, 0, 128)), the SEs, music and ambience stopped, a sound step, and true.
    // The script's end (0x1E2E9D0) does the same without the count. Else a sound step, and false.
    DC_OVERLAY_FUNCTION(title, 0x1dc8eb0, "RushLoop__Fv", int, RushLoop, ())
    {
        World &w = world();
        ReadBG();
        CScript_Step(g_CScript_2);
        DataLoad();
        MotionProcess_title();
        DrawProcess_title();
        CDispFade_FadeIn(DispFade_3, 0);
        CDispFade_FadeOut(DispFade_3, 0);
        SoundProcess_title();
        if (!w.rushEnding && CGamePad_Down(GamePad, 2048))
        {
            do
            {
            } while (turn(ReadBGSync()));
            CDispFade_FadeOutStart(DispFade_3, 8.0f, 0);
            w.rushEnding = 1;
            SndBgmFadeOut(32, 0);
        }
        bool faded = w.rushEnding && w.rushFrames >= 128;
        if (w.rushEnding && !faded)
            w.rushFrames += 8;
        if (!faded && !titleScript().halted)
        {
            SndStep();
            return 0;
        }
        do
        {
        } while (turn(ReadBGSync()));
        MGSetBGColor2(0.0f, 0.0f, 0.0f, 128.0f);
        SndStopAllSe();
        SndBgmStop();
        SndAmbientStop();
        SndStep();
        return 1;
    }
    DC_OVERLAY_WAITS(title, 0x1dc8eb0);

    // void SoundProcess(): the rush's sounds each frame. A pending fade (0x1E2EFA4) fades the music out (SndBgmFadeOut
    // 0x40). In mode 0 (0x1E2E9D8) the music starts once the script (0x1E2E9C0) reaches step 1 (SndBgmPlay 0); mode 9
    // stops the ambience once. Running (the character's speed at 0x1E4C6E0 above 10, mode 0 or 7): a step sound (0x15A
    // at its frame, every 33 frames) in mode 0, a foot sound (0x176) at its bone's frame 10 (mode 0) or 20 (mode 7),
    // five frames apart. Then by the script's step (4..19, the jump table 0x1DDFF60) the cues at the motion's frames
    // (SndSePlay, volumes, stops), five frames apart. The five statics and their guards left guest RAM for the native
    // world (world.h: rushBgmPlayed, rushAmbientStopped, rushStepTimer, rushFootWait, rushCueWait).
    DC_OVERLAY_FUNCTION(title, 0x1dca1c0, "SoundProcess__Fv", void, SoundProcess_title, ())
    {
        Frame<0x110> frame;
        Pointer<FMatrix> lWMatrix(frame + 0x20);
        Pointer<FVector> soundPos(frame + 0x60);
        Pointer<FMatrix> lWMatrix2(frame + 0x70);
        Pointer<FVector> soundPos2(frame + 0xb0);
        Pointer<FMatrix> lWMatrix3(frame + 0xc0);
        Pointer<FVector> soundPos3(frame + 0x100);
        World &w = world();
        if (titleScript().musicFadeOut)
        {
            SndBgmFadeOut(64, 0);
            titleScript().musicFadeOut = 0;
        }
        if (!titleScript().act)
        {
            if (!w.rushBgmPlayedSet)
            {
                w.rushBgmPlayed = 0;
                w.rushBgmPlayedSet = 1;
            }
            if (titleScript().step != 1)
                w.rushBgmPlayed = 0;
            else if (!w.rushBgmPlayed)
            {
                SndBgmPlay(0);
                w.rushBgmPlayed = 1;
            }
        }
        if (!w.rushAmbientStoppedSet)
        {
            w.rushAmbientStopped = 0;
            w.rushAmbientStoppedSet = 1;
        }
        if (titleScript().act != 9)
            w.rushAmbientStopped = 0;
        else if (!w.rushAmbientStopped)
        {
            SndAmbientStop();
            w.rushAmbientStopped = 1;
        }
        if (!w.rushStepTimerSet)
        {
            w.rushStepTimer = 0;
            w.rushStepTimerSet = 1;
        }
        if (!titleScript().act)
        {
            if (Cam_2[w.titleSceneSlot].motion.state.time > 10.0f)
            {
                if (!w.rushStepTimer)
                {
                    Pointer<CFrame> frame2 = CFrame_SearchFrame(Cam_2[w.titleSceneSlot].rootFrame, "e04a5");
                    if (frame2)
                    {
                        CFrame_GetLWMatrix(frame2, lWMatrix);
                        soundPos->x = lWMatrix->m30;
                        soundPos->y = lWMatrix->m31;
                        soundPos->z = lWMatrix->m32;
                        SndSePlay3(346, soundPos, 100.0f, 1000.0f);
                    }
                }
                w.rushStepTimer++;
                if (w.rushStepTimer >= 33)
                    w.rushStepTimer = 0;
            }
            else
                w.rushStepTimer = 0;
        }
        else
            w.rushStepTimer = 0;
        int act = titleScript().act;
        if ((!act && Cam_2[w.titleSceneSlot].motion.state.time > 10.0f) || (act == 7 && Cam_2[w.titleSceneSlot].motion.state.time > 10.0f))
        {
            if (!w.rushFootWaitSet)
            {
                w.rushFootWait = 0;
                w.rushFootWaitSet = 1;
            }
            if (!act)
            {
                Pointer<CFrame> frame2 = CFrame_SearchFrame(Cam_2[w.titleSceneSlot].rootFrame, "c12a");
                int motionFrame = fptosi(OpChara[1].motion.state.time);
                int rushFootWait = w.rushFootWait;
                if (!rushFootWait)
                {
                    if (motionFrame == 10)
                    {
                        if (frame2)
                        {
                            CFrame_GetLWMatrix(frame2, lWMatrix2);
                            soundPos2->x = lWMatrix2->m30;
                            soundPos2->y = lWMatrix2->m31;
                            soundPos2->z = lWMatrix2->m32;
                            SndSePlay3(374, soundPos2, 500.0f, Float(3000));
                        }
                        w.rushFootWait = 5;
                    }
                }
                else if (rushFootWait > 0)
                    w.rushFootWait = rushFootWait - 1;
            }
            else
            {
                Pointer<CFrame> frame2 = CFrame_SearchFrame(Cam_2[w.titleSceneSlot].rootFrame, "chr_a");
                int motionFrame = fptosi(OpChara[0].motion.state.time);
                int rushFootWait = w.rushFootWait;
                if (!rushFootWait)
                {
                    if (motionFrame == 20)
                    {
                        if (frame2)
                        {
                            CFrame_GetLWMatrix(frame2, lWMatrix3);
                            soundPos3->x = lWMatrix3->m30;
                            soundPos3->y = lWMatrix3->m31;
                            soundPos3->z = lWMatrix3->m32;
                            SndSePlay3(374, soundPos3, 500.0f, Float(3000));
                        }
                        w.rushFootWait = 5;
                    }
                }
                else if (rushFootWait > 0)
                    w.rushFootWait = rushFootWait - 1;
            }
        }
        if (!w.rushCueWaitSet)
        {
            w.rushCueWait = 0;
            w.rushCueWaitSet = 1;
        }
        if (w.rushCueWait)
        {
            w.rushCueWait--;
            return;
        }
        int frameNo = fptosi(Cam_2[w.titleSceneSlot].motion.state.time);
        int step = titleScript().step - 4;
        if (uint32_t(step) >= 16)
            return;
        jumpTable();
        switch (step)
        {
        case 0:
            if (frameNo != 30)
                return;
            SndSePlay(54, -1, 0);
            SndSetSeVolf(54, 0.75f, 0);
            w.rushCueWait = 5;
            return;
        case 1:
            if (frameNo == 10)
            {
                SndSetSeVolf(54, 0.65f, 0);
                SndSePlay(616, -1, 0);
                w.rushCueWait = 5;
            }
            if (frameNo == 17)
            {
                SndSePlay(617, -1, 0);
                w.rushCueWait = 5;
            }
            if (frameNo == 23)
            {
                SndSePlay(606, -1, 0);
                w.rushCueWait = 5;
            }
            if (frameNo == 31)
            {
                SndSePlay(607, -1, 0);
                w.rushCueWait = 5;
            }
            if (frameNo == 46)
            {
                SndSePlay(155, -1, 0);
                w.rushCueWait = 5;
            }
            if (frameNo == 50)
            {
                SndSePlay(422, -1, 0);
                SndSePlay(403, -1, 0);
                w.rushCueWait = 5;
            }
            if (frameNo == 53)
            {
                SndSePlay(610, -1, 0);
                w.rushCueWait = 5;
            }
            if (frameNo == 62)
            {
                SndSePlay(607, -1, 0);
                w.rushCueWait = 5;
            }
            if (frameNo == 65)
            {
                SndSePlay(153, -1, 0);
                w.rushCueWait = 5;
            }
            if (frameNo == 97)
            {
                SndSePlay(606, -1, 0);
                w.rushCueWait = 5;
            }
            if (frameNo == 113)
            {
                SndSePlay(400, -1, 0);
                SndSePlay(617, -1, 0);
                w.rushCueWait = 5;
            }
            if (frameNo == 119)
            {
                SndSePlay(401, -1, 0);
                SndSePlay(420, -1, 0);
                SndSePlay(160, -1, 0);
                w.rushCueWait = 5;
            }
            if (frameNo == 124)
            {
                SndSePlay(612, -1, 0);
                w.rushCueWait = 5;
            }
            if (frameNo != 130)
                return;
            SndSePlay(618, -1, 0);
            w.rushCueWait = 5;
            return;
        case 2:
            if (frameNo == 47)
            {
                SndSePlay(345, -1, 0);
                w.rushCueWait = 10;
            }
            if (frameNo != 124)
                return;
            SndSeStop(54, 0);
            w.rushCueWait = 5;
            return;
        case 3:
        case 5:
        case 6:
        case 9:
        case 12:
            return;
        case 4:
            if (frameNo == 20)
            {
                SndSePlay(395, -1, 0);
                w.rushCueWait = 5;
            }
            if (frameNo == 37)
            {
                SndSePlay(155, -1, 0);
                w.rushCueWait = 5;
            }
            if (frameNo == 57)
            {
                SndSePlay(400, -1, 0);
                w.rushCueWait = 4;
            }
            if (frameNo == 60)
            {
                SndSePlay(160, -1, 0);
                w.rushCueWait = 5;
            }
            if (frameNo == 71)
            {
                SndSePlay(155, -1, 0);
                w.rushCueWait = 5;
            }
            if (frameNo != 86)
                return;
            SndSePlay(396, -1, 0);
            w.rushCueWait = 5;
            return;
        case 7:
            if (frameNo == 140)
            {
                SndSePlay(1746, -1, 0);
                w.rushCueWait = 10;
            }
            if (frameNo == 145)
            {
                SndSePlay(1746, -1, 0);
                w.rushCueWait = 10;
            }
            if (frameNo != 158)
                return;
            SndSePlay(1755, -1, 0);
            w.rushCueWait = 10;
            return;
        case 8:
            if (frameNo == 117)
            {
                SndSePlay(1747, -1, 0);
                w.rushCueWait = 10;
            }
            if (frameNo != 160)
                return;
            SndSePlay(1749, -1, 0);
            w.rushCueWait = 10;
            return;
        case 10:
            if (frameNo != 87)
                return;
            SndSePlay(360, -1, 0);
            w.rushCueWait = 3;
            return;
        case 11:
            if (frameNo == 10)
            {
                SndSePlay(362, -1, 0);
                SndSePlay(366, -1, 0);
                w.rushCueWait = 5;
            }
            if (frameNo == 18)
            {
                SndSePlay(364, -1, 0);
                w.rushCueWait = 5;
            }
            if (frameNo == 40)
            {
                SndSePlay(363, -1, 0);
                w.rushCueWait = 5;
            }
            if (frameNo == 52)
            {
                SndSePlay(364, -1, 0);
                w.rushCueWait = 5;
            }
            if (frameNo == 72)
            {
                SndSePlay(369, -1, 0);
                w.rushCueWait = 5;
            }
            if (frameNo == 88)
            {
                SndSePlay(365, -1, 0);
                SndSePlay(370, -1, 0);
                w.rushCueWait = 5;
            }
            if (frameNo != 94)
                return;
            SndSePlay(368, -1, 0);
            w.rushCueWait = 5;
            return;
        case 13:
            if (frameNo == 2)
            {
                SndSePlay(1737, -1, 0);
                w.rushCueWait = 3;
            }
            if (frameNo == 40)
            {
                SndSePlay(1727, -1, 0);
                w.rushCueWait = 3;
            }
            if (frameNo != 70)
                return;
            SndSePlay(1737, -1, 0);
            SndSePlay(1729, -1, 0);
            w.rushCueWait = 3;
            return;
        case 14:
            if (frameNo != 2)
                return;
            SndSePlay(300, -1, 0);
            SndSePlay(302, -1, 0);
            w.rushCueWait = 5;
            return;
        default:
            if (frameNo == 26)
            {
                SndSePlay(305, -1, 0);
                w.rushCueWait = 5;
            }
            if (frameNo == 56)
            {
                SndSePlay(305, -1, 0);
                w.rushCueWait = 5;
            }
            if (frameNo == 86)
            {
                SndSePlay(305, -1, 0);
                w.rushCueWait = 5;
            }
            if (frameNo != 120)
                return;
            SndSeStop(300, 0);
            SndSeStop(302, 0);
            w.rushCueWait = 5;
            return;
        }
    }

    // void MotionProcess(): one frame of the rush's motions. The fade by the script's request (CDispFade's fade in
    // or out), the characters' motions stepped by the script (0x1E2E9C0) and the scene's tables (0x1E4C6E0, 0x11B0
    // an entry, by titleSceneSlot), the models placed and framed; the motion's cue frame (rushMotionCue, a function
    // static): at frames 12, 17, 52 and 111 one set of the light's values, at 119 another, else the kept ones; while
    // the script is at step 19 its frames counted (rushScriptFrames, a static): at 0 and 330 the camera's light reset
    // (0x138FB0, 0x139150), at 330 and 331 the light's switch. Its statics left guest RAM for the native world
    // (world.h: rushMotionCue, rushScriptFrames and their guard bytes).
    DC_OVERLAY_FUNCTION(title, 0x1dc90a0, "MotionProcess__Fv", void, MotionProcess_title, ())
    {
        Frame<0x100> frame;
        Pointer<RushMotionProcessFrame> rushMotionProcessFrame(frame + 0x0);
        Pointer<FVector> dir(frame + 0x50);
        Pointer<FMatrix> worldMatrix(frame + 0xc0);
        Pointer<FVector> direction(frame + 0xd0);
        Pointer<FVector> direction2(frame + 0xe0);
        World &w = world();
        switch (int(titleScript().fadeRequest))
        {
        case 1:
            CDispFade_FadeInStart(DispFade_3, titleScript().fadeTime, 0);
            titleScript().fadeRequest = 0;
            break;
        case 2:
            CDispFade_FadeOutStart(DispFade_3, titleScript().fadeTime, 0);
            titleScript().fadeRequest = 0;
            break;
        case 3:
            CDispFade_FadeInStart(DispFade_3, titleScript().fadeTime, 1);
            titleScript().fadeRequest = 0;
            break;
        case 4:
            CDispFade_FadeOutStart(DispFade_3, titleScript().fadeTime, 1);
            titleScript().fadeRequest = 0;
            break;
        }
        if (128.0 == Double(CDispFade_GetRate(DispFade_3)))
            return;
        if (titleScript().act == 9)
            return;
        if (titleScript().motionReading)
        {
            int motionStart = titleScript().motionStart;
            titleMotionInfo().firstFrame = motionStart;
            titleMotionInfo().length = titleScript().motionEnd;
            titleMotionInfo().speed = titleScript().motionSpeed;
            if (titleScript().word04 != titleScript().step)
                w.titleSceneSlot++;
            int titleSceneSlot = w.titleSceneSlot;
            Cam_2[titleSceneSlot].motion.state.time = Float(motionStart);
            Cam_2[titleSceneSlot].motion.state.camera = MainCamera_4.as<CCamera>();
            titleScript().motionReading = 0;
        }
        int titleSceneSlot = w.titleSceneSlot;
        Float motionFrame = Float(titleScript().motionEnd - 1);
        if (Cam_2[titleSceneSlot].motion.state.time > motionFrame)
            Cam_2[titleSceneSlot].motion.state.time = motionFrame;
        for (int i = 0; turn(i < w.opObjAnimeCount - 1); i++)
            ObjAnimePlay(OP_AnimeSeq + i);
        for (int actor = 0; turn(actor < 9); actor++)
        {
            if (g_CScript_2->actors[actor].on)
            {
                int nextMotion = g_CScript_2->actors[actor].nextMotion;
                if (nextMotion != -1 && OpChara[actor].motion.state.time > Float(OpChara[actor].motion.motionInfo[int(g_CScript_2->actors[actor].motion)].endFrame - 1))
                {
                    g_CScript_2->actors[actor].motion = nextMotion;
                    g_CScript_2->actors[actor].nextMotion = -1;
                }
                Float motionSpeed = g_CScript_2->actors[actor].motionSpeed;
                OpChara[actor].motion.state.blendStep = motionSpeed;
                if (1.0f == motionSpeed)
                {
                    int motion = g_CScript_2->actors[actor].motion;
                    if (motion != OpChara[actor].motionNo)
                    {
                        OpChara[actor].motion.state.time = Float(OpChara[actor].motion.motionInfo[motion].startFrame);
                        OpChara[actor].motionNo = motion;
                        OpChara[actor].motionFlags = 4;
                        OpChara[actor].motionOverride = -1.0f;
                    }
                    else
                    {
                        OpChara[actor].motionNo = motion;
                        OpChara[actor].motionFlags = 0;
                        OpChara[actor].motionOverride = -1.0f;
                    }
                }
                else
                {
                    OpChara[actor].motionNo = g_CScript_2->actors[actor].motion;
                    OpChara[actor].motionFlags = 0;
                    OpChara[actor].motionOverride = -1.0f;
                }
            }
        }
        int address = (Cam_2 + w.titleSceneSlot).address;
        SetMotionEX(Cam_2[w.titleSceneSlot].rootFrame, address + 736, g_MotionInfo, address + 752, frame_info_cam_2);
        if (!titleScript().act)
        {
            dir->x = 0.2f;
            dir->z = -0.2f;
            dir->y = 0.0f;
            dir->w = 0.0f;
        }
        else
        {
            dir->x = -0.2f;
            dir->z = 0.2f;
            dir->y = 0.0f;
            dir->w = 0.0f;
        }
        CWind_SetDir(Wind_4, dir);
        int act = titleScript().act;
        if (uint32_t(act) < 10)
        {
            jumpTable();
            switch (act)
            {
            case 0:
                CWind_SetVelocity(Wind_4, 1.3f);
                break;
            case 1:
                CWind_SetVelocity(Wind_4, 0.4f);
                break;
            case 2:
                CWind_SetVelocity(Wind_4, 0.4f);
                break;
            case 3:
                CWind_SetVelocity(Wind_4, 0.4f);
                break;
            case 4:
                CWind_SetVelocity(Wind_4, 0.0f);
                break;
            case 5:
                CWind_SetVelocity(Wind_4, 0.4f);
                break;
            case 6:
                CWind_SetVelocity(Wind_4, 0.4f);
                break;
            case 7:
                CWind_SetVelocity(Wind_4, 0.4f);
                break;
            case 8:
                CWind_SetVelocity(Wind_4, 0.4f);
                break;
            default:
                CWind_SetVelocity(Wind_4, 0.3f);
                break;
            }
        }
        if (titleScript().act == 7)
            OpChara[1].clothWind = Wind_4.address;
        else
            OpChara[0].clothWind = Wind_4.address;
        CWind_Step(Wind_4);
        copyBlock(AddressOf(rushMotionProcessFrame, frameNames[0]), 0x1ddb120 /* "c12a", "c12a", "c08a", "c08a", "e04a1", "e04a2", "e04a3", "e04a4", "e04a5" */, 36, 16);
        copyBlock(AddressOf(rushMotionProcessFrame, frameNamesActing[0]), 0x1ddb150 /* "chr_a", "chr_b", "chr_c", "chr_d", "chr_e", "chr_f", "chr_g", "chr_h", "chr_i" */, 36, 16);
        Pointer<CFrame> frame2;
        for (int actor = 0; turn(actor < 9); actor++)
        {
            if (g_CScript_2->actors[actor].on)
            {
                if (!titleScript().act)
                    frame2 = CFrame_SearchFrame(Cam_2[w.titleSceneSlot].rootFrame, rushMotionProcessFrame->frameNames[actor]);
                else
                    frame2 = CFrame_SearchFrame(Cam_2[w.titleSceneSlot].rootFrame, rushMotionProcessFrame->frameNamesActing[actor]);
                if (frame2)
                {
                    if (titleScript().act)
                    {
                        int step = titleScript().step;
                        if (step != 16 && (step != 17 || actor))
                        {
                            CFrame_GetLWMatrix(frame2, worldMatrix);
                            Float angle = atan2f(direction2->x, direction2->z);
                            Pointer<CCharacter> character = OpChara + actor;
                            CCharacter_SetRotation3(character, 0.0f, angle, 0.0f);
                            CCharacter_SetPosition3(character, worldMatrix->m30, worldMatrix->m31, worldMatrix->m32);
                            continue;
                        }
                    }
                    Pointer<CCharacter> character = OpChara + actor;
                    CCharacter_SetPosition3(character, 0.0f, 0.0f, 0.0f);
                    CCharacter_SetRotation3(character, 0.0f, 0.0f, 0.0f);
                    CFrame_SetReference(OpChara[actor].rootFrame, frame2);
                }
            }
        }
        act = titleScript().act;
        if (act == 1 || act == 3 || act == 5 || act == 7)
        {
            if (act != 7)
                frame2 = CFrame_SearchFrame(OpChara[0].rootFrame, "weapon");
            else
                frame2 = CFrame_SearchFrame(OpChara[1].rootFrame, "weapon");
            if (frame2)
            {
                CFrame_GetLWMatrix(frame2, worldMatrix);
                sceVu0Normalize(worldMatrix, worldMatrix);
                sceVu0Normalize(direction, direction);
                sceVu0Normalize(direction2, direction2);
                CCharacter_SetPosition3(OpChara + 8, 0.0f, 0.0f, 0.0f);
                CCharacter_SetRotation3(OpChara + 8, 0.0f, 0.0f, 0.0f);
                CFrame_SetTransMatrix(OpChara[8].rootFrame, worldMatrix);
            }
        }
        if (act == 1)
        {
            if (titleScript().step == 5)
                titleScript().actors[7].on = 1;
            if (titleScript().actors[7].on)
            {
                frame2 = CFrame_SearchFrame(OpChara[0].rootFrame, "dcol");
                if (frame2)
                {
                    CFrame_GetLWMatrix(frame2, worldMatrix);
                    sceVu0Normalize(worldMatrix, worldMatrix);
                    sceVu0Normalize(direction, direction);
                    sceVu0Normalize(direction2, direction2);
                    CCharacter_SetPosition3(OpChara + 7, 0.0f, 0.0f, 0.0f);
                    CCharacter_SetRotation3(OpChara + 7, 0.0f, 0.0f, 0.0f);
                    CFrame_SetTransMatrix(OpChara[7].rootFrame, worldMatrix);
                }
                if (!w.rushMotionCueSet)
                {
                    w.rushMotionCue = 0;
                    w.rushMotionCueSet = 1;
                }
                int rushMotionCue = fptosi(Cam_2[w.titleSceneSlot].motion.state.time);
                if (w.rushMotionCue != rushMotionCue && (rushMotionCue == 12 || rushMotionCue == 17 || rushMotionCue == 52 || rushMotionCue == 111))
                {
                    titleScript().actors[7].motion = 0;
                    OpChara[7].motionNo = 0;
                    OpChara[7].motionFlags = 4;
                    OpChara[7].motionOverride = -1.0f;
                    w.rushMotionCue = rushMotionCue;
                }
                else if (w.rushMotionCue != rushMotionCue && rushMotionCue == 119)
                {
                    titleScript().actors[7].motion = 1;
                    OpChara[7].motionNo = 1;
                    OpChara[7].motionFlags = 4;
                    OpChara[7].motionOverride = -1.0f;
                    w.rushMotionCue = rushMotionCue;
                }
                else
                {
                    OpChara[7].motionNo = titleScript().actors[7].motion;
                    OpChara[7].motionFlags = 2;
                    OpChara[7].motionOverride = -1.0f;
                }
            }
        }
        if (!w.rushScriptFramesSet)
        {
            w.rushScriptFrames = 0;
            w.rushScriptFramesSet = 1;
        }
        if (titleScript().step != 19)
        {
            w.rushScriptFrames = 0;
            return;
        }
        if (!w.rushScriptFrames)
        {
            CCharacter_SetPosition3(OpChara + 2, 260.26f, 507.76f, 520.5f);
            CCharacter_SetRotation3(OpChara + 2, 0.0f, 1.92f, 0.0f);
            OpChara[2].motionNo = 0;
            OpChara[2].motionFlags = 0;
            OpChara[2].motionOverride = -1.0f;
            OpChara[2].motion.state.time = 2.0f;
        }
        if (w.rushScriptFrames == 330)
        {
            CCharacter_SetPosition3(OpChara + 2, 260.26f, 507.76f, 520.5f);
            CCharacter_SetRotation3(OpChara + 2, 0.0f, 1.92f, 0.0f);
            OpChara[2].motionNo = 1;
            OpChara[2].motionFlags = 4;
            OpChara[2].motionOverride = -1.0f;
            OpChara[2].motion.state.time = 2.0f;
        }
        if (w.rushScriptFrames == 331)
        {
            OpChara[2].motionNo = 1;
            OpChara[2].motionFlags = 0;
            OpChara[2].motionOverride = -1.0f;
        }
        w.rushScriptFrames++;
    }

    // void HamonProcess(): the water rings stepped (unless paused, opPause).
    DC_OVERLAY_FUNCTION(title, 0x1dc8600, "HamonProcess__Fv", void, HamonProcess, ())
    {
        Frame<0x70> frame;
        Pointer<FVector> color(frame + 0x50);
        Pointer<GsAlphaFields> gsAlphaFields(frame + 0x68);
        sceVu0CopyVector(color, ambientlight);
        int i = 0;
        for (;;)
        {
            if (i >= 5)
            {
                MGSetAmbient(ambientlight);
                return;
            }
            loopTurned();
            if (!world().opPause)
            {
                Float scale = asFloat(HScale[i]);
                if (scale < 3.2f)
                    HScale[i] = (scale + 0.005f).bits;
            }
            if (asFloat(HScale[i]) > 0.0f)
            {
                if (!se_5[i])
                {
                    switch (i)
                    {
                    case 0:
                        OpPlayVolSE(14, 40, 46, 1.0f);
                        break;
                    case 1:
                        OpPlayVolSE(14, 40, 46, 0.85f);
                        break;
                    case 2:
                        OpPlayVolSE(14, 40, 46, 0.6f);
                        break;
                    case 3:
                        OpPlayVolSE(14, 40, 46, 0.45f);
                        break;
                    case 4:
                        OpPlayVolSE(14, 40, 46, 0.3f);
                        break;
                    }
                    se_5[i] = 1;
                }
                if (i < 4)
                {
                    Float x = asFloat(HScale[i]);
                    CFrame_SetScale2(Hamon[i], x, x, x);
                    CFrame_SetPosition2(Hamon[i], 0.0f, 0.01f + Float(i) / 100.0f, 0.0f);
                    Float w = 128.0f - 40.0f * asFloat(HScale[i]);
                    color->w = w;
                    if (w < 0.0f)
                        color->w = 0.0f;
                    MGSetAmbient(color);
                    gsAlphaFields.as<GsAlphaReg>()->value = *mgAlpha;
                    gsAlphaFields->blend &= -4;
                    gsAlphaFields->blend = (gsAlphaFields->blend & -13) | 8;
                    gsAlphaFields->blend &= -49;
                    gsAlphaFields->blend = (gsAlphaFields->blend & -193) | 64;
                    setAlphaFlag(0, gsAlphaFields);
                    MGDraw(Hamon[i]);
                    setAlphaFlag(0, mgAlpha);
                }
            }
            i++;
        }
    }

    // FaceChange(int): it calls sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag, sceVif1PkAddGsAD,
    // sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode, CTextureManager::GetTexture, MoveImageTest.
    DC_OVERLAY_FUNCTION(title, 0x1dc8930, "FaceChange__Fi", void, FaceChange4, (int actor))
    {
        if (!titleFace().texIdA)
            return;
        Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, titleFace().texIdA, -1);
        Pointer<CTexture> texture2 = CTextureManager_GetTexture2(TexManager, titleFace().texIdB, -1);
        if (!texture)
            return;
        if (!texture2)
            return;
        int tex = uint32_t(texture2->tex0) & 16383;
        int tex2 = uint32_t(texture->tex0) & 16383;
        int tex3 = int(texture2->tex0 >> 14) & 63;
        int tex4 = int(texture->tex0 >> 14) & 63;
        titleFace().faceIndexA = g_CScript->actors[actor].eyeCell;
        int faceIndexA = titleFace().faceIndexA;
        int x;
        if (faceIndexA < 10)
            x = 0;
        else if (faceIndexA < 18)
        {
            x = 128;
            faceIndexA -= 10;
        }
        else
        {
            x = 256;
            faceIndexA -= 18;
        }
        int cellHeightA = titleFace().cellHeightA;
        int y = titleFace().baseY - cellHeightA * (faceIndexA + 1);
        MoveImageTest(0, tex, tex3, 19, Rect(x, y, 128, cellHeightA), tex2, tex4, 19, 0, 128 - cellHeightA - titleFace().offsetA, 0);
        titleFace().faceIndexB = g_CScript->actors[actor].mouthCell;
        int cellHeightB = titleFace().cellHeightB;
        y = titleFace().baseY - cellHeightB * (titleFace().faceIndexB + 1);
        MoveImageTest(0, tex, tex3, 19, Rect(384, y, 128, cellHeightB), tex2, tex4, 19, 0, 128 - cellHeightB - titleFace().offsetB, 0);
    }
}
