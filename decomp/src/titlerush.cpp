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
        uint32_t n = 0;
        wait_now_loading_vsync();
        InitializeDataBuffer();
        while (n < 6)
        {
            SetDataBuffer(kBuffers0[int(n)], kBuffers1[int(n)]);
            n++;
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
        CScript_Load(g_CScript_2, 0x1ddfe60 /* "rmdat/rmdat.scr" */);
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
        if (w.rushEnding)
        {
            int rushFrames = w.rushFrames;
            if (rushFrames >= 128)
                goto L1;
            w.rushFrames = rushFrames + 8;
        }
        if (!titleScript().halted)
        {
            SndStep();
            return 0;
        }
    L1:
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
        Pointer<FMatrix> matrix(frame + 0x20);
        Pointer<FVector> vector(frame + 0x60);
        Pointer<FMatrix> matrix2(frame + 0x70);
        Pointer<FVector> vector2(frame + 0xb0);
        Pointer<FMatrix> matrix3(frame + 0xc0);
        Pointer<FVector> vector3(frame + 0x100);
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
            int n = w.titleSceneSlot * 4528;
            if (Member(CCharacter, motionFrame, uint32_t(n + 0x1e4c6e0)) > 10.0f)
            {
                if (!w.rushStepTimer)
                {
                    int frame2 = CFrame_SearchFrame(Member(CCharacter, rootFrame, uint32_t(n + 0x1e4c4ac)), 0x1ddfea0 /* "e04a5" */);
                    if (frame2)
                    {
                        CFrame_GetLWMatrix(frame2, matrix);
                        vector->x = matrix->m30;
                        vector->y = matrix->m31;
                        vector->z = matrix->m32;
                        SndSePlay3(346, vector, 100.0f, 1000.0f);
                    }
                }
                w.rushStepTimer++;
                if (w.rushStepTimer < 33)
                    goto L1;
                w.rushStepTimer = 0;
                goto L1;
            }
        }
        w.rushStepTimer = 0;
    L1:
        int act = titleScript().act;
        if ((!act && Cam_2[w.titleSceneSlot].motionFrame > 10.0f) || (act == 7 && Cam_2[w.titleSceneSlot].motionFrame > 10.0f))
        {
            if (!w.rushFootWaitSet)
            {
                w.rushFootWait = 0;
                w.rushFootWaitSet = 1;
            }
            if (!act)
            {
                int frame2 = CFrame_SearchFrame(Cam_2[w.titleSceneSlot].rootFrame, 0x1ddfe70 /* "c12a" */);
                int fptosi2 = fptosi(opChara(g_machine.ram, 1).motionFrame);
                int rushFootWait = w.rushFootWait;
                if (!rushFootWait)
                {
                    if (fptosi2 == 10)
                    {
                        if (frame2)
                        {
                            CFrame_GetLWMatrix(frame2, matrix2);
                            vector2->x = matrix2->m30;
                            vector2->y = matrix2->m31;
                            vector2->z = matrix2->m32;
                            SndSePlay3(374, vector2, 500.0f, Float(3000));
                        }
                        w.rushFootWait = 5;
                    }
                }
                else if (rushFootWait > 0)
                    w.rushFootWait = rushFootWait - 1;
            }
            else
            {
                int frame2 = CFrame_SearchFrame(Cam_2[w.titleSceneSlot].rootFrame, 0x1ddfea8 /* "chr_a" */);
                int fptosi2 = fptosi(opChara(g_machine.ram, 0).motionFrame);
                int rushFootWait = w.rushFootWait;
                if (!rushFootWait)
                {
                    if (fptosi2 == 20)
                    {
                        if (frame2)
                        {
                            CFrame_GetLWMatrix(frame2, matrix3);
                            vector3->x = matrix3->m30;
                            vector3->y = matrix3->m31;
                            vector3->z = matrix3->m32;
                            SndSePlay3(374, vector3, 500.0f, Float(3000));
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
        int rushCueWait = w.rushCueWait;
        if (rushCueWait)
        {
            w.rushCueWait = rushCueWait - 1;
            return;
        }
        int fptosi2 = fptosi(Cam_2[w.titleSceneSlot].motionFrame);
        int n = titleScript().step - 4;
        if (uint32_t(n) >= 16)
            return;
        jumpTable();
        switch (n)
        {
        case 0:
            if (fptosi2 != 30)
                return;
            SndSePlay(54, -1, 0);
            SndSetSeVolf(54, 0.75f, 0);
            w.rushCueWait = 5;
            return;
        case 1:
            if (fptosi2 == 10)
            {
                SndSetSeVolf(54, 0.65f, 0);
                SndSePlay(616, -1, 0);
                w.rushCueWait = 5;
            }
            if (fptosi2 == 17)
            {
                SndSePlay(617, -1, 0);
                w.rushCueWait = 5;
            }
            if (fptosi2 == 23)
            {
                SndSePlay(606, -1, 0);
                w.rushCueWait = 5;
            }
            if (fptosi2 == 31)
            {
                SndSePlay(607, -1, 0);
                w.rushCueWait = 5;
            }
            if (fptosi2 == 46)
            {
                SndSePlay(155, -1, 0);
                w.rushCueWait = 5;
            }
            if (fptosi2 == 50)
            {
                SndSePlay(422, -1, 0);
                SndSePlay(403, -1, 0);
                w.rushCueWait = 5;
            }
            if (fptosi2 == 53)
            {
                SndSePlay(610, -1, 0);
                w.rushCueWait = 5;
            }
            if (fptosi2 == 62)
            {
                SndSePlay(607, -1, 0);
                w.rushCueWait = 5;
            }
            if (fptosi2 == 65)
            {
                SndSePlay(153, -1, 0);
                w.rushCueWait = 5;
            }
            if (fptosi2 == 97)
            {
                SndSePlay(606, -1, 0);
                w.rushCueWait = 5;
            }
            if (fptosi2 == 113)
            {
                SndSePlay(400, -1, 0);
                SndSePlay(617, -1, 0);
                w.rushCueWait = 5;
            }
            if (fptosi2 == 119)
            {
                SndSePlay(401, -1, 0);
                SndSePlay(420, -1, 0);
                SndSePlay(160, -1, 0);
                w.rushCueWait = 5;
            }
            if (fptosi2 == 124)
            {
                SndSePlay(612, -1, 0);
                w.rushCueWait = 5;
            }
            if (fptosi2 != 130)
                return;
            SndSePlay(618, -1, 0);
            w.rushCueWait = 5;
            return;
        case 2:
            if (fptosi2 == 47)
            {
                SndSePlay(345, -1, 0);
                w.rushCueWait = 10;
            }
            if (fptosi2 != 124)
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
            if (fptosi2 == 20)
            {
                SndSePlay(395, -1, 0);
                w.rushCueWait = 5;
            }
            if (fptosi2 == 37)
            {
                SndSePlay(155, -1, 0);
                w.rushCueWait = 5;
            }
            if (fptosi2 == 57)
            {
                SndSePlay(400, -1, 0);
                w.rushCueWait = 4;
            }
            if (fptosi2 == 60)
            {
                SndSePlay(160, -1, 0);
                w.rushCueWait = 5;
            }
            if (fptosi2 == 71)
            {
                SndSePlay(155, -1, 0);
                w.rushCueWait = 5;
            }
            if (fptosi2 != 86)
                return;
            SndSePlay(396, -1, 0);
            w.rushCueWait = 5;
            return;
        case 7:
            if (fptosi2 == 140)
            {
                SndSePlay(1746, -1, 0);
                w.rushCueWait = 10;
            }
            if (fptosi2 == 145)
            {
                SndSePlay(1746, -1, 0);
                w.rushCueWait = 10;
            }
            if (fptosi2 != 158)
                return;
            SndSePlay(1755, -1, 0);
            w.rushCueWait = 10;
            return;
        case 8:
            if (fptosi2 == 117)
            {
                SndSePlay(1747, -1, 0);
                w.rushCueWait = 10;
            }
            if (fptosi2 != 160)
                return;
            SndSePlay(1749, -1, 0);
            w.rushCueWait = 10;
            return;
        case 10:
            if (fptosi2 != 87)
                return;
            SndSePlay(360, -1, 0);
            w.rushCueWait = 3;
            return;
        case 11:
            if (fptosi2 == 10)
            {
                SndSePlay(362, -1, 0);
                SndSePlay(366, -1, 0);
                w.rushCueWait = 5;
            }
            if (fptosi2 == 18)
            {
                SndSePlay(364, -1, 0);
                w.rushCueWait = 5;
            }
            if (fptosi2 == 40)
            {
                SndSePlay(363, -1, 0);
                w.rushCueWait = 5;
            }
            if (fptosi2 == 52)
            {
                SndSePlay(364, -1, 0);
                w.rushCueWait = 5;
            }
            if (fptosi2 == 72)
            {
                SndSePlay(369, -1, 0);
                w.rushCueWait = 5;
            }
            if (fptosi2 == 88)
            {
                SndSePlay(365, -1, 0);
                SndSePlay(370, -1, 0);
                w.rushCueWait = 5;
            }
            if (fptosi2 != 94)
                return;
            SndSePlay(368, -1, 0);
            w.rushCueWait = 5;
            return;
        case 13:
            if (fptosi2 == 2)
            {
                SndSePlay(1737, -1, 0);
                w.rushCueWait = 3;
            }
            if (fptosi2 == 40)
            {
                SndSePlay(1727, -1, 0);
                w.rushCueWait = 3;
            }
            if (fptosi2 != 70)
                return;
            SndSePlay(1737, -1, 0);
            SndSePlay(1729, -1, 0);
            w.rushCueWait = 3;
            return;
        case 14:
            if (fptosi2 != 2)
                return;
            SndSePlay(300, -1, 0);
            SndSePlay(302, -1, 0);
            w.rushCueWait = 5;
            return;
        default:
            if (fptosi2 == 26)
            {
                SndSePlay(305, -1, 0);
                w.rushCueWait = 5;
            }
            if (fptosi2 == 56)
            {
                SndSePlay(305, -1, 0);
                w.rushCueWait = 5;
            }
            if (fptosi2 == 86)
            {
                SndSePlay(305, -1, 0);
                w.rushCueWait = 5;
            }
            if (fptosi2 != 120)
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
        Pointer<FVector> vector(frame + 0x50);
        Pointer<FMatrix> matrix(frame + 0xc0);
        Pointer<FVector> vector2(frame + 0xe0);
        World &w = world();
        int fadeRequest = titleScript().fadeRequest;
        if (fadeRequest != 4)
        {
            if (fadeRequest != 3)
            {
                if (fadeRequest != 2)
                {
                    if (fadeRequest == 1)
                    {
                        CDispFade_FadeInStart(DispFade_3, titleScript().fadeTime, 0);
                        titleScript().fadeRequest = 0;
                    }
                }
                else
                {
                    CDispFade_FadeOutStart(DispFade_3, titleScript().fadeTime, 0);
                    titleScript().fadeRequest = 0;
                }
            }
            else
            {
                CDispFade_FadeInStart(DispFade_3, titleScript().fadeTime, 1);
                titleScript().fadeRequest = 0;
            }
        }
        else
        {
            CDispFade_FadeOutStart(DispFade_3, titleScript().fadeTime, 1);
            titleScript().fadeRequest = 0;
        }
        if (game_dpfeq(0x4060000000000000, fptodp(CDispFade_GetRate(DispFade_3))))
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
            int n = w.titleSceneSlot * 4528;
            Member(CCharacter, motionFrame, uint32_t(n + 0x1e4c6e0)) = Float(motionStart);
            Member(CCharacter, motionCamera, uint32_t(n + 0x1e4c700)) = MainCamera_4.as<decomp::CCamera>();
            titleScript().motionReading = 0;
        }
        int n = AddressOf(Cam_2 + w.titleSceneSlot, motionFrame).address;
        Float f2 = Float(titleScript().motionEnd - 1);
        if (Member(CCharacter, motionFrame, uint32_t(n)) > f2)
            Member(CCharacter, motionFrame, uint32_t(n)) = f2;
        for (int i = 0; turn(i < w.opObjAnimeCount - 1); i++)
            ObjAnimePlay(OP_AnimeSeq + i);
        for (int i = 0; turn(i < 9); i++)
        {
            if (g_CScript_2->actors[i].on)
            {
                int nextMotion = g_CScript_2->actors[i].nextMotion;
                if (nextMotion != -1)
                {
                    int n2 = 1;
                    if (Chara_3[i].motionFrame <= Float(Chara_3[i].keyData->motions[int(g_CScript_2->actors[i].motion)].endFrame - 1))
                        n2 = 0;
                    if (n2)
                    {
                        g_CScript_2->actors[i].motion = nextMotion;
                        g_CScript_2->actors[i].nextMotion = -1;
                    }
                }
                Float motionSpeed = g_CScript_2->actors[i].motionSpeed;
                Chara_3[i].motionSpeed = motionSpeed;
                if (1.0f == motionSpeed)
                {
                    int motion2 = g_CScript_2->actors[i].motion;
                    if (motion2 != Chara_3[i].motionNo)
                    {
                        Chara_3[i].motionFrame = Float(Chara_3[i].keyData->motions[motion2].startFrame);
                        Chara_3[i].motionNo = motion2;
                        Chara_3[i].motionFlags = 4;
                        Chara_3[i].motionOverride = -1.0f;
                    }
                    else
                    {
                        Chara_3[i].motionNo = motion2;
                        Chara_3[i].motionFlags = 0;
                        Chara_3[i].motionOverride = -1.0f;
                    }
                }
                else
                {
                    Chara_3[i].motionNo = g_CScript_2->actors[i].motion;
                    Chara_3[i].motionFlags = 0;
                    Chara_3[i].motionOverride = -1.0f;
                }
            }
        }
        int n2 = w.titleSceneSlot * 4528;
        int n3 = n2 + Cam_2.address;
        SetMotionEX(Member(CCharacter, rootFrame, uint32_t(n2 + 0x1e4c4ac)), n3 + 736, g_MotionInfo, n3 + 752, frame_info_cam_2);
        if (!titleScript().act)
        {
            vector->x = 0.2f;
            vector->z = -0.2f;
            vector->y = 0.0f;
            vector->w = 0.0f;
        }
        else
        {
            vector->x = -0.2f;
            vector->z = 0.2f;
            vector->y = 0.0f;
            vector->w = 0.0f;
        }
        CWind_SetDir(Wind_4, vector);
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
            opChara(g_machine.ram, 1).clothWind = Wind_4.address;
        else
            opChara(g_machine.ram, 0).clothWind = Wind_4.address;
        CWind_Step(Wind_4);
        int i = 0x1ddb120;
        int i2 = frame + 0x60;
        int i3 = 2;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            i += 16;
            i3--;
            *Pointer<Quad>(i2) = quad;
            i2 += 16;
        } while (turn(i3 > 0));
        *Pointer<uint32_t>(i2) = *Pointer<uint32_t>(i);
        int i4 = 0x1ddb150;
        int i5 = frame + 0x90;
        int i6 = 2;
        do
        {
            Quad quad = *Pointer<Quad>(i4);
            i4 += 16;
            i6--;
            *Pointer<Quad>(i5) = quad;
            i5 += 16;
        } while (turn(i6 > 0));
        *Pointer<uint32_t>(i5) = *Pointer<uint32_t>(i4);
        int frame2;
        for (int i7 = 0; turn(i7 < 9); i7++)
        {
            if (g_CScript_2->actors[i7].on)
            {
                if (!titleScript().act)
                    frame2 = CFrame_SearchFrame(Cam_2[w.titleSceneSlot].rootFrame, rushMotionProcessFrame->frameNames[i7]);
                else
                    frame2 = CFrame_SearchFrame(Cam_2[w.titleSceneSlot].rootFrame, rushMotionProcessFrame->frameNamesActing[i7]);
                if (frame2)
                {
                    if (titleScript().act)
                    {
                        int step2 = titleScript().step;
                        if (step2 != 16 && (step2 != 17 || i7))
                        {
                            CFrame_GetLWMatrix(frame2, matrix);
                            Float atan2f2 = atan2f(vector2->x, vector2->z);
                            int n4 = (Chara_3 + i7).address;
                            CCharacter_SetRotation3(n4, 0.0f, atan2f2, 0.0f);
                            CCharacter_SetPosition3(n4, matrix->m30, matrix->m31, matrix->m32);
                            goto L1;
                        }
                    }
                    int n4 = (Chara_3 + i7).address;
                    CCharacter_SetPosition3(n4, 0.0f, 0.0f, 0.0f);
                    CCharacter_SetRotation3(n4, 0.0f, 0.0f, 0.0f);
                    CFrame_SetReference(Chara_3[i7].rootFrame, frame2);
                }
            }
        L1:
            ;
        }
        int act2 = titleScript().act;
        if (act2 == 1 || act2 == 3 || act2 == 5 || act2 == 7)
        {
            int frame3;
            if (act2 != 7)
                frame3 = CFrame_SearchFrame(opChara(g_machine.ram, 0).rootFrame, 0x1ddfef0 /* "weapon" */);
            else
                frame3 = CFrame_SearchFrame(opChara(g_machine.ram, 1).rootFrame, 0x1ddfef0 /* "weapon" */);
            if (frame3)
            {
                CFrame_GetLWMatrix(frame3, matrix);
                sceVu0Normalize(matrix.address, matrix.address);
                sceVu0Normalize(frame + 0xd0, frame + 0xd0);
                sceVu0Normalize(vector2.address, vector2.address);
                CCharacter_SetPosition3(AddressOf(MainMonstorUnit, baseModels[0].charas[0].motionKeyStart[4]), 0.0f, 0.0f, 0.0f);
                CCharacter_SetRotation3(AddressOf(MainMonstorUnit, baseModels[0].charas[0].motionKeyStart[4]), 0.0f, 0.0f, 0.0f);
                CFrame_SetTransMatrix(opChara(g_machine.ram, 8).rootFrame, matrix);
            }
        }
        if (act2 == 1)
        {
            if (titleScript().step == 5)
                titleScript().actors[7].on = 1;
            if (titleScript().actors[7].on)
            {
                int frame3 = CFrame_SearchFrame(opChara(g_machine.ram, 0).rootFrame, 0x1ddfef8 /* "dcol" */);
                if (frame3)
                {
                    CFrame_GetLWMatrix(frame3, matrix);
                    sceVu0Normalize(matrix.address, matrix.address);
                    sceVu0Normalize(frame + 0xd0, frame + 0xd0);
                    sceVu0Normalize(vector2.address, vector2.address);
                    CCharacter_SetPosition3(AddressOf(UraEventMan, slots[48]), 0.0f, 0.0f, 0.0f);
                    CCharacter_SetRotation3(AddressOf(UraEventMan, slots[48]), 0.0f, 0.0f, 0.0f);
                    CFrame_SetTransMatrix(opChara(g_machine.ram, 7).rootFrame, matrix);
                }
                if (!w.rushMotionCueSet)
                {
                    w.rushMotionCue = 0;
                    w.rushMotionCueSet = 1;
                }
                int fptosi2 = fptosi(Cam_2[w.titleSceneSlot].motionFrame);
                int rushMotionCue = w.rushMotionCue;
                if (rushMotionCue != fptosi2 && (fptosi2 == 12 || fptosi2 == 17 || fptosi2 == 52 || fptosi2 == 111))
                {
                    titleScript().actors[7].motion = 0;
                    opChara(g_machine.ram, 7).motionNo = 0;
                    opChara(g_machine.ram, 7).motionFlags = 4;
                    opChara(g_machine.ram, 7).motionOverride = -1.0f;
                    w.rushMotionCue = fptosi2;
                }
                else if (rushMotionCue != fptosi2 && fptosi2 == 119)
                {
                    titleScript().actors[7].motion = 1;
                    opChara(g_machine.ram, 7).motionNo = 1;
                    opChara(g_machine.ram, 7).motionFlags = 4;
                    opChara(g_machine.ram, 7).motionOverride = -1.0f;
                    w.rushMotionCue = fptosi2;
                }
                else
                {
                    opChara(g_machine.ram, 7).motionNo = titleScript().actors[7].motion;
                    opChara(g_machine.ram, 7).motionFlags = 2;
                    opChara(g_machine.ram, 7).motionOverride = -1.0f;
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
            CCharacter_SetPosition3(Chara_3 + 2, 260.26f, 507.76f, 520.5f);
            CCharacter_SetRotation3(Chara_3 + 2, 0.0f, 1.92f, 0.0f);
            opChara(g_machine.ram, 2).motionNo = 0;
            opChara(g_machine.ram, 2).motionFlags = 0;
            opChara(g_machine.ram, 2).motionOverride = -1.0f;
            opChara(g_machine.ram, 2).motionFrame = 2.0f;
        }
        if (w.rushScriptFrames == 330)
        {
            CCharacter_SetPosition3(Chara_3 + 2, 260.26f, 507.76f, 520.5f);
            CCharacter_SetRotation3(Chara_3 + 2, 0.0f, 1.92f, 0.0f);
            opChara(g_machine.ram, 2).motionNo = 1;
            opChara(g_machine.ram, 2).motionFlags = 4;
            opChara(g_machine.ram, 2).motionOverride = -1.0f;
            opChara(g_machine.ram, 2).motionFrame = 2.0f;
        }
        if (w.rushScriptFrames == 331)
        {
            opChara(g_machine.ram, 2).motionNo = 1;
            opChara(g_machine.ram, 2).motionFlags = 0;
            opChara(g_machine.ram, 2).motionOverride = -1.0f;
        }
        w.rushScriptFrames++;
    }

    // void HamonProcess(): the water rings stepped (unless paused, opPause).
    DC_OVERLAY_FUNCTION(title, 0x1dc8600, "HamonProcess__Fv", void, HamonProcess, ())
    {
        Frame<0x70> frame;
        Pointer<FVector> vector(frame + 0x50);
        Pointer<GsAlphaFields> gsAlphaFields(frame + 0x68);
        sceVu0CopyVector(vector.address, ambientlight.address);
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
                Float f2 = asFloat(HScale[i]);
                if (f2 < 3.2f)
                    HScale[i] = (f2 + 0.005f).bits;
            }
            if (asFloat(HScale[i]) > 0.0f)
            {
                if (!se_5[i])
                {
                    if (i != 4)
                    {
                        if (i != 3)
                        {
                            if (i != 2)
                            {
                                if (i != 1)
                                {
                                    if (!i)
                                        OpPlayVolSE(14, 40, 46, 1.0f);
                                }
                                else
                                    OpPlayVolSE(14, 40, 46, 0.85f);
                            }
                            else
                                OpPlayVolSE(14, 40, 46, 0.6f);
                        }
                        else
                            OpPlayVolSE(14, 40, 46, 0.45f);
                    }
                    else
                        OpPlayVolSE(14, 40, 46, 0.3f);
                    se_5[i] = 1;
                }
                if (i < 4)
                {
                    Float f2 = asFloat(HScale[i]);
                    CFrame_SetScale2(Hamon[i], f2, f2, f2);
                    CFrame_SetPosition2(Hamon[i], 0.0f, 0.01f + Float(i) / 100.0f, 0.0f);
                    Float f3 = 128.0f - 40.0f * asFloat(HScale[i]);
                    vector->w = f3;
                    if (f3 < 0.0f)
                        vector->w = 0.0f;
                    MGSetAmbient(vector);
                    Pointer<GsAlphaReg>(gsAlphaFields.address)->value = *mgAlpha;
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
    DC_OVERLAY_FUNCTION(title, 0x1dc8930, "FaceChange__Fi", void, FaceChange4, (int a0))
    {
        Frame<0xa0> frame;
        Pointer<IntRect> intRect(frame + 0x80);
        Pointer<IntRect> intRect2(frame + 0x90);
        int texIdA = titleFace().texIdA;
        if (!texIdA)
            return;
        Pointer<CTexture> texture2(CTextureManager_GetTexture2(TexManager, texIdA, -1));
        Pointer<CTexture> texture22(CTextureManager_GetTexture2(TexManager, titleFace().texIdB, -1));
        if (!texture2)
            return;
        if (!texture22)
            return;
        int n = uint32_t(texture22->tex0) & 16383;
        int n2 = uint32_t(texture2->tex0) & 16383;
        int n3 = int(texture22->tex0 >> 14) & 63;
        int n4 = int(texture2->tex0 >> 14) & 63;
        titleFace().faceIndexA = g_CScript->actors[a0].eyeCell;
        int faceIndexA = titleFace().faceIndexA;
        int n5;
        if (faceIndexA < 10)
            n5 = 0;
        else if (faceIndexA < 18)
        {
            n5 = 128;
            faceIndexA -= 10;
        }
        else
        {
            n5 = 256;
            faceIndexA -= 18;
        }
        int cellHeightA = titleFace().cellHeightA;
        int n6 = titleFace().baseY - cellHeightA * (faceIndexA + 1);
        intRect->x = n5;
        intRect->y = n6;
        intRect->w = 128;
        intRect->h = cellHeightA;
        MoveImageTest(0, n, n3, 19, intRect, n2, n4, 19, 0, 128 - cellHeightA - titleFace().offsetA, 0);
        titleFace().faceIndexB = g_CScript->actors[a0].mouthCell;
        int cellHeightB = titleFace().cellHeightB;
        int n7 = titleFace().baseY - cellHeightB * (titleFace().faceIndexB + 1);
        intRect2->x = 384;
        intRect2->y = n7;
        intRect2->w = 128;
        intRect2->h = cellHeightB;
        MoveImageTest(0, n, n3, 19, intRect2, n2, n4, 19, 0, 128 - cellHeightB - titleFace().offsetB, 0);
    }
}
