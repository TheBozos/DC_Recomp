// The title overlay's opening (the story's prologue before the title): OpeningInit sets it up, MotionProcess steps its
// scenes' motion (OpeningInit: the data buffers, the packet buffer, the camera, the render info, the script, messages
// and scene, the opening's process, its words and the fade out from black), DrawMess draws its subtitles, OpBgmPlay
// starts its music (the sound queue's first piece, or its second form) and takes the next cue from its table,
// OpB_SoundProcess plays scene B's sounds. The music's mode, the cue and its index left guest RAM for the native world
// (world.h: opBgm...), and so did the scenes' furthest end (opMotionEnd), the subtitles' last message and blink
// (opMess...) and scene B's two rests (opB...). OpeningLoop runs a frame of it, LoadMessage loads the subtitles and
// LoadSceneBG the scenes' backgrounds: the message and scene buffers, the scenes' load (its scene, slot and state), the
// end's byte and frames left too (world.h: opMessages, opScene..., opEnding, opEndFrames). OpB_MotionProcess moves
// scene B's characters, bones, cloths and object animations; its frame last seen left too (world.h: opBMotionFrame).
// OpA_InitProcess sets scene A up and LoadMotionData steps its dancers' motions; their index and end mark left too
// (world.h: opAMotion, opAMotionEnd); OpA_MotionProcess moves scene A's characters and shakes its camera (world.h:
// opAShake, opALift, and the title cloud's byte titleCloudUp). OpB_InitProcess2 finishes scene B's set-up; its map
// object's model left too (world.h: opBModel). OpD_InitProcess and OpD_InitProcess2 set scene D up (the sky's ambient
// native: opDAmbient), OpD_DrawProcess draws it (its sprite fades left: world.h: opDFade) and LensFreaProcess draws its
// lens flare (through the guest LensFlare); the flare's model left too (world.h: opDFlareModel). OpC_InitProcess3 and
// OpC_InitProcess5 load scene C's third and fifth parts (the sound frame and effect buffer left: world.h:
// opCSoundFrame, opCEffectBuffer), OpC_SoundProcess plays scene C's sounds and OpC_MotionProcess moves its characters,
// cloth, wind and camera; their statics left too (world.h: opCSound..., opCMotion...). The opening's other words stay.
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
    {
        constexpr uint32_t kWait = 0x153f70, kSetDataBuffer = 0x125a90, kAlloc = 0x1278a0, kCamera = 0x1e095e0,
                           kFade = 0x1e0e5b0;

    }

    // void OpeningInit(): the calls of kOpening in order, each given its registers (openingArgs) and its return used
    // (openingAfter): the buffers (two of them allocated: the messages' and the scenes', world.h: opMessages,
    // opSceneBuffer), the camera on nothing at 80, the render info, the script, the messages, the scene and
    // OpA_InitProcess, each after a frame (wait_now_loading_vsync); the opening's words cleared (the steps at 3 and 2,
    // the music's cue 127) and the fade from 128.
    DC_OVERLAY_FUNCTION(title, 0x1daf1c0, "OpeningInit__Fv", void, OpeningInit, ())
    {
        constexpr uint32_t kCamera = 0x1e095e0, kFade = 0x1e0e5b0;
        World &w = world();
        wait_now_loading_vsync();
        InitializeDataBuffer();
        SetDataBuffer(0x2ab010, 0x1d4c);
        w.opMessages = CDataAlloc2_1_Alloc(0x2ab010, 0x10d8);
        SetDataBuffer(0x1defe00, 0x3dc48);
        SetDataBuffer(0x1defe40, 0xfde8);
        SetDataBuffer(0x1defe60, 0x4fd58);
        SetDataBuffer(0x1defe80, 0x3a98);
        SetDataBuffer(0x1defe90, 0x3a98);
        SetDataBuffer(0x1defea0, 0x3a98);
        SetDataBuffer(0x1defed0, 0x3a98);
        w.opSceneBuffer = CDataAlloc2_1_Alloc(0x1defed0, 0x3a98);
        SetDataBuffer(0x1defeb0, 0x26f0c);
        SetDataBuffer(0x1defec0, 0x7530);
        SetDataBuffer(0x2ab030, 0x56ab8);
        SetPacketReadBuffer(0x9c40, 0x42a68);
        // The camera, on no frame: at the origin, its target 80 away.
        CCamera_SetRef3(kCamera, 0, 0.0f, 0.0f, 0.0f);
        CCamera_SetPos2(kCamera, 0, 0.0f, 0.0f, 0.0f);
        CCameraFollow_SetDistance(kCamera, 80.0f);
        CCameraFollow_SetHeight(kCamera, 0.0f);
        CCameraFollow_SetFollow(kCamera, 0.0f, 0.0f, 0.0f);
        CCameraFollow_Step(kCamera, 0);
        CCamera_SetSpeed(kCamera, 0.0f);
        MGSetRenderInfo(800.0f, 6.0f, 65535.0f);
        wait_now_loading_vsync();
        CScript_Load(0x1de1b00, 0x1ddbf90);
        wait_now_loading_vsync();
        LoadMessage();
        wait_now_loading_vsync();
        LoadScene();
        wait_now_loading_vsync();
        OpA_InitProcess();
        w.opMotionPaused = 0;
        w.opDancerScene = 0;
        w.opSceneSlot = 0;
        w.opSceneIndex = 3;
        w.opSceneState = 2;
        w.opSceneRead = 0;
        w.opPause = 0;
        w.opEnding = 0;
        w.opEndFrames = 0;
        w.opBgmMode = 0;
        w.opBgmIndex = 0;
        w.opBgmCue = 127;
        CDispFade_FadeInit(kFade, 128.0f);
        CDispFade_FadeOutStart(kFade, 128.0f, 0);
    }
    DC_OVERLAY_WAITS(title, 0x1daf1c0);

    // void OpBgmPlay(): the sound queue (gp - 0x72C4) plays its first piece (SQ_Play(0, 0); SQ_Play(0, 0, 0) when
    // the mode is set); the next cue from the table at 0x1DD5C10 (eight words, copied to the frame) by the index,
    // which moves on.
    DC_OVERLAY_FUNCTION(title, 0x1db0eb0, "OpBgmPlay__Fv", void, OpBgmPlay, ())
    {
        Frame<0x30> frame;
        Pointer<OpBgmPlayFrame> opBgmPlayFrame(frame + 0x0);
        World &w = world();
        Quad quad = *Pointer<Quad>(0x1dd5c20);
        *Pointer<Quad>(frame + 0x10) = *Pointer<Quad>(0x1dd5c10 /* "R" */);
        *Pointer<Quad>(frame + 0x10 + 16) = quad;
        if (!w.opBgmMode)
            CSound_SQ_Play(CSnd, 0, 0);
        else
            CSound_SQ_Play2(CSnd, 0, 0, 0);
        int opBgmIndex = w.opBgmIndex;
        w.opBgmCue = opBgmPlayFrame->cues[opBgmIndex];
        w.opBgmIndex = opBgmIndex + 1;
    }

    // void MotionProcess() (the opening's, 0x1DB0090): the fade the script asks for (0x1DE1B08: 1 in, 2 out, 3 and 4
    // the same at once; asked once) started. A scene's motion being read (0x1DE1FE8) once read in (ReadBGSync, waited
    // out when busy): its frames, end and speed kept (0x1E0CDE0), the scene (opDancerScene: 0..2) moved on after the
    // first (opSceneRead), its background's load let go on (opSceneState 0), its frame count set. The scene's frame
    // held at its last; unless paused (opMotionPaused, which only OpeningInit sets: 0): the camera given, the furthest
    // end held (the last frame, kept natively), the frame set back by the speed when stopped (opPause) or on the
    // script's word 0x1DE1B24, SetMotionEX and the scene's background loaded. Then, unless stopped, the act's motion
    // (0x1DE1B18: 0..9, through the table at 0x1DDD7A0: OpA, OpB, OpC, OpD). The furthest end left guest RAM for the
    // native world (world.h: opMotionEnd).
    DC_OVERLAY_FUNCTION(title, 0x1db0090, "MotionProcess__Fv", void, MotionProcess, ())
    {
        World &w = world();
        static constexpr uint32_t kCallee[] = {0, 0x1dad200, 0x1dad1e0, 0x1dad200, 0x1dad1e0};
        int fadeRequest = opScript().fadeRequest;
        int n = 0;
        for (int i = 4; i >= 1; i--)
        {
            if (fadeRequest == i)
            {
                n = i;
                break;
            }
        }
        if (n)
        {
            callAt<void>(kCallee[n], int(DispFade_2.address), int(n >= 3), Float(opScript().fadeTime));
            opScript().fadeRequest = 0;
        }
        if (opScript().motionReading)
        {
            if (!ReadBGSync())
            {
                opMotionInfo().firstFrame = opScript().motionStart;
                opMotionInfo().length = opScript().motionEnd;
                opMotionInfo().speed = opScript().motionSpeed;
                opScript().motionReading = 0;
                if (w.opSceneRead == 1)
                {
                    w.opDancerScene++;
                    if (w.opDancerScene >= 3)
                        w.opDancerScene = 0;
                    w.opSceneState = 0;
                }
                w.opSceneRead = 1;
                Cam[w.opDancerScene].motionFrame = Float(opScript().motionStart);
            }
            else
            {
                do
                {
                } while (turn(ReadBGSync()));
            }
        }
        int n2 = w.opDancerScene * 4528;
        int n3 = opScript().motionEnd - 1;
        Float f2 = Float(n3);
        if (asFloat(*Pointer<uint32_t>(n2 + 0x1e09bc0)) > f2)
            *Pointer<uint32_t>(n2 + 0x1e09bc0) = f2.bits;
        if (!w.opMotionPaused)
        {
            Member(CCharacter, motionCamera, uint32_t(n2 + 0x1e09be0)) = OP_MainCamera.as<decomp::CCamera>();
            Float f3 = Float(n3);
            if (w.opMotionEnd > f3)
                w.opMotionEnd = f3;
            if (w.opPause)
                *Pointer<uint32_t>(n2 + 0x1e09bc0) = (w.opMotionEnd - opScript().motionSpeed).bits;
            if (opScript().waiting == 1)
                *Pointer<uint32_t>(n2 + 0x1e09bc0) = (w.opMotionEnd - opScript().motionSpeed).bits;
            int n4 = n2 + Cam.address;
            SetMotionEX(Member(CCharacter, rootFrame, uint32_t(n2 + 0x1e0998c)), n4 + 736, Op_MotionInfo, n4 + 752, *frame_info_cam);
            LoadSceneBG();
        }
        if (w.opPause)
            return;
        int act = opScript().act;
        if (uint32_t(act) >= 10)
            return;
        uint32_t n4 = *Pointer<uint32_t>(act * 4 + 0x1ddd7a0);
        jumpTable();
        if (n4 == 0x1db03a8)
        {
            OpA_MotionProcess();
            return;
        }
        if (n4 == 0x1db03b8)
        {
            OpB_MotionProcess();
            return;
        }
        if (n4 == 0x1db03c8)
        {
            OpB_MotionProcess();
            return;
        }
        if (n4 == 0x1db03d8)
        {
            OpC_MotionProcess();
            return;
        }
        if (n4 == 0x1db03e8)
        {
            OpC_MotionProcess();
            return;
        }
        if (n4 == 0x1db03f8)
        {
            OpC_MotionProcess();
            return;
        }
        if (n4 == 0x1db0408)
        {
            OpC_MotionProcess();
            return;
        }
        if (n4 == 0x1db0418)
        {
            OpC_MotionProcess();
            return;
        }
        if (n4 == 0x1db0428)
        {
            OpD_MotionProcess();
            return;
        }
        if (n4 != 0x1db0438)
            return;
        OpD_MotionProcess();
    }

    // void DrawMess(): the opening's subtitles (the window at 0x1E0CDF0). Before act 7 its + 0xB0 cleared. With a
    // message (0x1DE1FEC) its textures sent again; a new message (the last kept natively, 0 at first) remakes the
    // window; otherwise, unless stopped, its time (0x1DE1FF0) runs down by the speed and ends it. On the script's
    // word 0x1DE1B24 the time is twice the speed and, the window waiting (state 3, or 5 when its + 0xB0 is clear),
    // the "next" mark blinks (16 frames on of 32, its counter kept natively). The window's place from the script
    // (centred, a pointer's tail when 0x1DE2000 is set, leaning by a third of its offset), its alpha 0.1, remade if
    // asked (mesWinRemake), stepped, popped in and drawn. The last message, the blink counter and their first-call
    // bytes left guest RAM for the native world (world.h: opMess...).
    DC_OVERLAY_FUNCTION(title, 0x1db0ae0, "DrawMess__Fv", void, DrawMess, ())
    {
        World &w = world();
        if (opScript().act >= 7)
            opMes1().autoPage = 0;
        if (!opScript().message)
            return;
        CTextureManager_ReloadTexture(TexManager, 0, opMes1().fontTexture);
        if (!w.opMessStarted)
        {
            w.opMessLast = 0;
            w.opMessStarted = 1;
        }
        int message = opScript().message;
        if (message != w.opMessLast)
        {
            w.opMessLast = message;
            w.mesWinRemake = 1;
        }
        else
        {
            if (!w.opPause)
            {
                Float messageTime = opScript().messageTime;
                Float motionSpeed = opScript().motionSpeed;
                if (messageTime <= motionSpeed)
                    opScript().message = 0;
                else
                    opScript().messageTime = messageTime - motionSpeed;
            }
            opMes1().bottomMark = 0;
            if (opScript().waiting)
            {
                opScript().messageTime = 2.0f * opScript().motionSpeed;
                if (ClsMes_State(Mes1) != 3 && (opMes1().autoPage || ClsMes_State(Mes1) != 5))
                    opMes1().bottomMark = 0;
                else
                {
                    if (!w.opMessBlinkStarted)
                    {
                        w.opMessBlink = 0;
                        w.opMessBlinkStarted = 1;
                    }
                    if (w.opMessBlink < 16)
                        opMes1().bottomMark = 1;
                    else
                        opMes1().bottomMark = 0;
                    w.opMessBlink++;
                    if (w.opMessBlink >= 32)
                        w.opMessBlink = 0;
                }
            }
        }
        opMes1().pageAutoFrames = opScript().messageAutoFrames;
        int messageX = opScript().messageX;
        opMes1().x = messageX;
        int messageY = opScript().messageY;
        opMes1().y = messageY;
        int pointerX = opScript().pointerX;
        if (!pointerX)
            opMes1().tailLength = 0;
        else
        {
            opMes1().tailLength = 64;
            opMes1().tailTargetX = pointerX;
            opMes1().tailTargetY = opScript().pointerY;
        }
        opMes1().centerX = messageX;
        opMes1().centerY = messageY;
        int n = opMes1().frameX + (opMes1().frameWidth >> 1);
        int n2 = (n - opMes1().tailTargetX) >> 2;
        opMes1().tailBaseX = n - n2;
        if (pointerX)
        {
            int n3 = n2 / 3;
            int tailLength = opMes1().tailLength;
            opMes1().tailLength = n2 > 0 ? uint32_t(tailLength + n3) : uint32_t(tailLength - n3);
        }
        if (opMes1().tailTargetY < opMes1().centerY)
            opMes1().tailBaseY = opMes1().frameY + 20;
        else
            opMes1().tailBaseY = opMes1().frameY + opMes1().frameHeight - 20;
        opMes1().fadeStep = 0.1f;
        if (w.mesWinRemake)
            w.mesWinRemake = ClsMes_MakeMesWin(Mes1, opScript().message);
        ClsMes_Step(Mes1);
        ClsMes_AbsFukidashiIn(Mes1);
        ClsMes_DrawMesWin(Mes1);
    }

    // void OpB_SoundProcess(): scene B's sounds. In its first part (0x1DE1B18 1), unless 0x1DE1D08: the sword's
    // swings (its point 0x1DF9E20, the frame count at 0x1DFA100 at 29 and at 39: SE 0x14 / 0x15 by the scene's frame
    // below 387, else 0x20 / 0x21 at 10, 400; then 4 frames' rest), and the wind's pan (0x1DD77A0's point, 100, 400,
    // SE 15 / 16 / 21); in its second (2): the music's two volumes eased (x0.95 (gp - 0x7FB8) when 0x1DE1B14 is 1;
    // x0.5 then x(gp - 0x7FC0) at kind 0x37), at kind 0x37 and step 6 the creature's cries (its point 0x1DF9E20, the
    // count at 0x1DFB2B0 at 135 / 145: SE 0x20 / 0x21 at 50, 300; 5 frames' rest), and the fire's pan (0x1DFAFD0, 100,
    // 200, SE 14 / 40 / 39). The two rests (function statics, each with its started byte) left guest RAM for the
    // native world (world.h: opBSwingRest, opBCryRest).
    DC_OVERLAY_FUNCTION(title, 0x1dbad20, "OpB_SoundProcess__Fv", void, OpB_SoundProcess, ())
    {
        Frame<0x60> frame;
        World &w = world();
        int act = opScript().act;
        if (act == 1)
        {
            Float motionFrame = Cam[w.opDancerScene].motionFrame;
            if (!opScript().actors[9].motion)
            {
                if (!w.opBSwingRestStarted)
                {
                    w.opBSwingRest = 0;
                    w.opBSwingRestStarted = 1;
                }
                sceVu0CopyVector(frame + 0x20, 0x1df9e20);
                int fptosi2 = fptosi(opChara(g_machine.ram, 9).motionFrame);
                int opBSwingRest = w.opBSwingRest;
                if (opBSwingRest)
                    w.opBSwingRest = opBSwingRest - 1;
                else
                {
                    int64_t n = int64_t(fptosi2);
                    if (n >= 29 && n < 30)
                    {
                        if (motionFrame < Float(387))
                            OpPlayVolPanSE(frame + 0x20, 10.0f, 400.0f, 14, 21, 20);
                        else
                            OpPlayVolPanSE(frame + 0x20, 10.0f, 400.0f, 14, 21, 32);
                    }
                    else
                    {
                        if (n < 39 || n >= 40)
                        {
                            *Pointer<Quad>(frame + 0x30) = *Pointer<Quad>(0x1dd77a0);
                            OpSetVolPanSE(frame + 0x30, 100.0f, 400.0f, 15, 16, 21);
                            return;
                        }
                        if (motionFrame < Float(387))
                            OpPlayVolPanSE(frame + 0x20, 10.0f, 400.0f, 14, 21, 21);
                        else
                            OpPlayVolPanSE(frame + 0x20, 10.0f, 400.0f, 14, 21, 33);
                    }
                    w.opBSwingRest = 4;
                }
            }
            *Pointer<Quad>(frame + 0x30) = *Pointer<Quad>(0x1dd77a0);
            OpSetVolPanSE(frame + 0x30, 100.0f, 400.0f, 15, 16, 21);
            return;
        }
        if (act != 2)
            return;
        if (opScript().cue == 1)
        {
            CSound_SetVol(CSnd, 0, fptosi(dptofp(litodp(OpGetVolSQ(0)))));
            uint64_t litodp2 = litodp(OpGetVolSQ(1));
            CSound_SetVol(CSnd, 1, fptosi(dptofp(dpmul(0x3fe6666666666666, litodp2))));
        }
        if (opScript().step == 55)
        {
            CSound_SetVol(CSnd, 0, fptosi(dptofp(dpmul(0x3fe0000000000000, litodp(OpGetVolSQ(0))))));
            uint64_t litodp2 = litodp(OpGetVolSQ(1));
            CSound_SetVol(CSnd, 1, fptosi(dptofp(dpmul(0x3fb999999999999a, litodp2))));
        }
        if (opScript().step == 55 && opScript().actors[10].motion == 6)
        {
            if (!w.opBCryRestStarted)
            {
                w.opBCryRest = 0;
                w.opBCryRestStarted = 1;
            }
            sceVu0CopyVector(frame + 0x40, 0x1df9e20);
            int fptosi2 = fptosi(opChara(g_machine.ram, 10).motionFrame);
            int opBCryRest = w.opBCryRest;
            if (opBCryRest)
                w.opBCryRest = opBCryRest - 1;
            else
            {
                int64_t n = int64_t(fptosi2);
                if (n >= 135 && n < 136)
                    OpPlayVolPanSE(frame + 0x40, 50.0f, 300.0f, 14, 21, 32);
                else
                {
                    if (n < 145 || n >= 146)
                    {
                        sceVu0CopyVector(frame + 0x50, 0x1dfafd0);
                        OpSetVolPanSE(frame + 0x50, 100.0f, 200.0f, 14, 40, 39);
                        return;
                    }
                    OpPlayVolPanSE(frame + 0x40, 50.0f, 300.0f, 14, 21, 33);
                }
                w.opBCryRest = 5;
            }
        }
        sceVu0CopyVector(frame + 0x50, 0x1dfafd0);
        OpSetVolPanSE(frame + 0x50, 100.0f, 200.0f, 14, 40, 39);
    }

    // void LoadMessage(): the subtitles' window (0x1E0CDF0) preset (ClsMes::Preset, 2) and placed (90, 350; scale
    // 1; 26 lines; font 0x1CF8B40; ...), its file for the language (gp - 0x7968, 0..6: a jump table at 0x1DDC040
    // naming one of five files) loaded into the message buffer (world.h: opMessages), which then is the window's
    // text, its first message at the offset its second half-word gives.
    DC_OVERLAY_FUNCTION(title, 0x1daf4c0, "LoadMessage__Fv", void, LoadMessage, ())
    {
        World &w = world();
        ClsMes_Preset(Mes1, 2);
        Mes1->x = 90;
        Mes1->y = 350;
        Mes1->textSpeed = 1.0f;
        Mes1->textSpeedNormal = 1.0f;
        Mes1->bottomMark = 0;
        Mes1->fontTexture = 26;
        Mes1->glyphBuf = MesWinTexBuff_01.address;
        Mes1->tailTargetX = 320;
        Mes1->tailTargetY = 234;
        Mes1->tailHalfWidth = 8;
        Mes1->tailLength = 64;
        Mes1->centerX = 310;
        Mes1->centerY = 210;
        int languageCode = w.languageCode;
        if (uint32_t(languageCode) < 7)
        {
            uint32_t n = *Pointer<uint32_t>(languageCode * 4 + 0x1ddc040);
            jumpTable();
            if (n == 0x1daf5a0)
                LoadFile(0x1ddbfb0 /* "opdat/fconv.bin" */, w.opMessages, 0);
            else if (n == 0x1daf5c0)
                LoadFile(0x1ddbfc0 /* "opdat/usa/fconv.bin" */, w.opMessages, 0);
            else if (n == 0x1daf5e0)
                LoadFile(0x1ddbfc0 /* "opdat/usa/fconv.bin" */, w.opMessages, 0);
            else if (n == 0x1daf600)
                LoadFile(0x1ddbfe0 /* "opdat/optext_3.mes" */, w.opMessages, 0);
            else if (n == 0x1daf620)
                LoadFile(0x1ddc000 /* "opdat/optext_4.mes" */, w.opMessages, 0);
            else if (n == 0x1daf640)
                LoadFile(0x1ddc020 /* "opdat/optext_5.mes" */, w.opMessages, 0);
            else if (n == 0x1daf660)
                LoadFile(0x1ddbfc0 /* "opdat/usa/fconv.bin" */, w.opMessages, 0);
        }
        int opMessages = w.opMessages;
        opMes1().textBuf = opMessages;
        opMes1().messageData = opMessages;
        opMes1().messageData += *Pointer<int16_t>(opMessages + 2);
    }

    // void LoadSceneBG(): the scenes' background files (0x1DD5820: 63 name and size pairs, copied to the frame) read
    // one after another, until the end name (0x1DDD738): state 0 (once the reads are idle; every fifth scene the
    // background read restarted) starts the scene's file into the scene buffer, state 1 (once read) loads it as the
    // slot's pack data (three slots of 0x11B0 at 0x1E098D0, each one's + 8 at 0x1DEFE80 cleared) and moves on to the
    // next scene and slot, state 2 waits (MotionProcess sets 0 again). Its state left guest RAM for the native world
    // (world.h: opScene...).
    DC_OVERLAY_FUNCTION(title, 0x1daf7e0, "LoadSceneBG__Fv", void, LoadSceneBG, ())
    {
        Frame<0x400> frame;
        World &w = world();
        int i = 0x1dd5820;
        int i2 = frame + 0x10;
        int i3 = 63;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            i += 16;
            i3--;
            *Pointer<Quad>(i2) = quad;
            i2 += 16;
        } while (turn(i3 > 0));
        if (*Pointer<uint32_t>((w.opSceneIndex << 3) + (frame + 0) + 16) == 0x1ddd738)
            return;
        int opSceneState = w.opSceneState;
        if (opSceneState == 2)
            return;
        if (opSceneState == 1)
        {
            if (ReadBGSync())
                return;
            int opSceneSlot = w.opSceneSlot;
            *(PassDataBuffer + (opSceneSlot * 16 + 8)).as<uint32_t>() = 0;
            CCharacter_LoadPackData(Cam + opSceneSlot, w.opSceneBuffer, *Pointer<uint32_t>((w.opSceneIndex << 3) + (frame + 0) + 20), PassDataBuffer + opSceneSlot * 16, 0);
            w.opSceneIndex++;
            w.opSceneSlot++;
            if (w.opSceneSlot >= 3)
                w.opSceneSlot = 0;
            w.opSceneState = 2;
            return;
        }
        if (opSceneState)
            return;
        do
        {
        } while (turn(ReadBGSync()));
        if (!(w.opSceneIndex % 5))
            StartReadBG();
        LoadFileBG(*Pointer<uint32_t>((w.opSceneIndex << 3) + (frame + 0) + 16), w.opSceneBuffer, 0);
        w.opSceneState = 1;
    }

    // int OpeningLoop(): one frame of the opening: the background read, the pause; unless paused (opPause) the
    // script's step, the key wait and the scene change; the motion, sound and draw. Once ending (opEnding), 128
    // frames counted, then the sound stopped, the background black (alpha 128), the fade cancelled and 1; or 1 the
    // same way when the script's skip byte (0x1DE1B10) is set; else the sound's step and 0.
    DC_OVERLAY_FUNCTION(title, 0x1daf970, "OpeningLoop__Fv", int, OpeningLoop, ())
    {
        World &w = world();
        ReadBG();
        PauseProcess();
        if (!w.opPause)
        {
            CScript_Step(g_CScript);
            WaitKeyProcess();
            SceneChange();
        }
        MotionProcess();
        SoundProcess();
        DrawProcess();
        if (w.opEnding)
        {
            int opEndFrames = w.opEndFrames;
            if (opEndFrames >= 128)
            {
                SoundStop();
                MGSetBGColor2(0.0f, 0.0f, 0.0f, 128.0f);
                FadeCansel();
                return 1;
            }
            w.opEndFrames = opEndFrames + 1;
        }
        if (!opScript().halted)
        {
            CSound_Step(CSnd);
            return 0;
        }
        MGSetBGColor2(0.0f, 0.0f, 0.0f, 128.0f);
        FadeCansel();
        return 1;
    }
    DC_OVERLAY_WAITS(title, 0x1daf970);

    // void OpB_MotionProcess(): scene B's motion. Characters 8..11 (0x11B0 bytes each from 0x1DEFEE0): one with a
    // queued motion (0x1DE1B38, 0x34 apart) takes it at its current one's end; each gets its speed (0x1DE1B60) and
    // its motion afresh. The four bones named at 0x1DD7790 face the camera's characters (atan2 of their matrix's z
    // and x) and stand at their place; the wind is still. The scene's frame (0x1DE1B00) at 0x33 and 0x39 settles
    // two cloths (11 cloth steps each); its first part (0x1DE1B18 1) plays fourteen object animations, its second
    // the fire's (its speed by 0x1DE1B14). The frame last seen (a function static with its started byte) left guest
    // RAM for the native world (world.h: opBMotionFrame).
    DC_OVERLAY_FUNCTION(title, 0x1dba8c0, "OpB_MotionProcess__Fv", void, OpB_MotionProcess, ())
    {
        Frame<0xa0> frame;
        World &w = world();
        int n;
        for (int i = 8; turn(i < 12); i++)
        {
            if (g_CScript->actors[i].on)
            {
                int nextMotion = g_CScript->actors[i].nextMotion;
                if (nextMotion != -1)
                {
                    if (Chara_3[i].motionFrame <= Float(Chara_3[i].keyData->motions[int(g_CScript->actors[i].motion)].endFrame - 1))
                        n = 0;
                    else
                        n = 1;
                    if (n)
                    {
                        g_CScript->actors[i].motion = nextMotion;
                        g_CScript->actors[i].nextMotion = -1;
                    }
                }
                Chara_3[i].motionSpeed = g_CScript->actors[i].motionSpeed;
                Chara_3[i].motionNo = g_CScript->actors[i].motion;
                Chara_3[i].motionFlags = 0;
                Chara_3[i].motionOverride = -1.0f;
            }
        }
        *Pointer<Quad>(frame + 0x40) = *Pointer<Quad>(0x1dd7790);
        for (int i = 0; turn(i < 4); i++)
        {
            int frame2 = CFrame_SearchFrame(Cam[w.opDancerScene].rootFrame, *Pointer<uint32_t>(i * 4 + (frame + 0) + 64));
            if (frame2)
            {
                CFrame_GetLWMatrix(frame2, frame + 0x50);
                Float atan2f2 = atan2f(asFloat(*Pointer<uint32_t>(frame + 0x70)), asFloat(*Pointer<uint32_t>(frame + 0x78)));
                int n2 = (Chara_3 + (i + 8)).address;
                CCharacter_SetRotation3(n2, 0.0f, atan2f2, 0.0f);
                CCharacter_SetPosition3(n2, asFloat(*Pointer<uint32_t>(frame + 0x80)), asFloat(*Pointer<uint32_t>(frame + 0x84)), asFloat(*Pointer<uint32_t>(frame + 0x88)));
            }
        }
        *Pointer<uint32_t>(frame + 0x90) = 0;
        *Pointer<uint32_t>(frame + 0x98) = 0;
        *Pointer<uint32_t>(frame + 0x94) = 0;
        *Pointer<uint32_t>(frame + 0x9c) = 0;
        CWind_SetDir(Wind, frame + 0x90);
        CWind_SetVelocity(Wind, 0.0f);
        if (!w.opBMotionStarted)
        {
            w.opBMotionFrame = 0;
            w.opBMotionStarted = 1;
        }
        int step2 = opScript().step;
        if (w.opBMotionFrame != step2)
        {
            w.opBMotionFrame = step2;
            if (step2 == 51)
            {
                CCharacter_ClothStep(AddressOf(MainMonstorUnit, baseModels[0].charas[0].motionKeyStart[4]), -1);
                for (int i = 0; turn(i < 10); i++)
                    CCharacter_ClothStep(AddressOf(MainMonstorUnit, baseModels[0].charas[0].motionKeyStart[4]), 0);
            }
            if (w.opBMotionFrame == 57)
            {
                CCharacter_ClothStep(AddressOf(MainMonstorUnit, baseModels[1].charas[0].motionKeyStart[4]), -1);
                for (int i = 0; turn(i < 10); i++)
                    CCharacter_ClothStep(AddressOf(MainMonstorUnit, baseModels[1].charas[0].motionKeyStart[4]), 0);
            }
        }
        if (opScript().act == 1 && !w.opPause)
        {
            ObjAnimePlay(Fuusya);
            ObjAnimePlay(Fuusya + 1);
            for (int i = 0; turn(i < 12); i++)
                ObjAnimePlay(Taimatsu + i);
        }
        if (opScript().act != 2)
            return;
        int cue = opScript().cue;
        if (cue == 1)
        {
            opDoor().end[1] = -85.0f;
            opDoor().speed[1] = -2.8f;
        }
        if (cue == 2)
        {
            opDoor().end[1] = 0.0f;
            opDoor().speed[1] = 1.2f;
        }
        if (w.opPause)
            return;
        ObjAnimePlay(Door);
    }

    // void OpA_InitProcess(): scene A's set-up: two maps cleared, its script read (OPAnalyz), its textures and
    // models loaded, its data file, its data (LoadData), the sound's two reverbs, its sound file, four volumes and
    // the wind's sound, its dance's motion, two more files (the packs at the load buffer + 0x10C900 and at it) and the
    // background's read started; then its words: the motion index 1 and its end flag 0 (world.h: opAMotion,
    // opAMotionEnd), the others guest.
    DC_OVERLAY_FUNCTION(title, 0x1db4ec0, "OpA_InitProcess__Fv", void, OpA_InitProcess, ())
    {
        World &w = world();
        w.opObjCount = 0;
        w.opObjAnimeCount = 0;
        CMap_Initialize(OP_GroundMap);
        CMap_Initialize(OP_BuildingMap);
        OPAnalyz(0x1ddda10 /* "opdat/opinfo.cfg" */);
        LoadTexture_title();
        OPMdsLoad();
        LoadFile(0x1ddda30 /* "opdat/dungeon/dungeon.pak" */, w.readBuffer, 0);
        wait_now_loading_vsync();
        LoadData_title();
        CSound_SetReverb(CSnd, 0, 4, 80);
        CSound_SetReverb(CSnd, 1, 4, 60);
        CSound_LoadSoundFileFromPack(CSnd, 0x1ddda50 /* "o01a.txt" */, w.readBuffer);
        CSound_SetVol(CSnd, 15, 256);
        CSound_SetVol(CSnd, 14, 256);
        CSound_SetVol(CSnd, 13, 256);
        CSound_SetVol(CSnd, 12, 256);
        CSound_SE_Play3(CSnd, 15, 16, 20, 0, 0);
        wait_now_loading_vsync();
        SetDanceMotion();
        LoadFile(0x1ddda60 /* "opdat/chara/01p19a1b.chr" */, w.readBuffer + 0x10c900, 0);
        LoadFile(0x1ddda80 /* "opdat/chara/01p17a1b.chr" */, w.readBuffer, 0);
        StartReadBG();
        w.opAExtraFrames = 0.0f;
        w.opAMotion = 1;
        w.opAMotionEnd = 0;
        w.titleCloudUp = 0;
    }
    DC_OVERLAY_WAITS(title, 0x1db4ec0);

    // void LoadMotionData(): scene A's next motion. While the index is under 10 and the dancer's motion (0x1DF6C44)
    // has reached its end: (but for motion 2) both dancers' packs loaded from the names at 0x1DD6980 + index * 8; the
    // two motions' first frames and lengths from 0x1DD6140 / 0x1DD61E0 (16 apart) set; the index on, and (but for 3)
    // the next packs' background reads started. Then the motion's wait cleared, and 0x1DF8718 set: 1, or 0 once the
    // dancer's frame has passed 225 (that mark kept: world.h: opAMotionEnd).
    DC_OVERLAY_FUNCTION(title, 0x1db90e0, "LoadMotionData__Fv", void, LoadMotionData, ())
    {
        Frame<0xb0> frame;
        Pointer<LoadMotionDataFrame> loadMotionDataFrame(frame + 0x0);
        World &w = world();
        int i = 0x1dd6980;
        int i2 = frame + 0x10;
        int i3 = 5;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            Quad quad2 = *Pointer<Quad>(i + 16);
            i += 32;
            i3--;
            *Pointer<Quad>(i2) = quad;
            *Pointer<Quad>(i2 + 16) = quad2;
            i2 += 32;
        } while (turn(i3 > 0));
        int opAMotion = w.opAMotion;
        if (opAMotion >= 10)
            return;
        if (opChara(g_machine.ram, 6).motionFrame > Float(opChara(g_machine.ram, 6).keyData->motions[0].endFrame - 1))
        {
            if (opAMotion != 2)
            {
                opCharaDataBuffer(g_machine.ram, 6).used = 0;
                CCharacter_LoadPackData2(AddressOf(UraEventMan, events[41].frame), w.readBuffer + 0x10c900, loadMotionDataFrame->dancerFiles[opAMotion * 2 + 1], CharaDataBuffer + 4, CharaDataBuffer + 6, 0);
                CCharacter_LoadPackData2(AddressOf(UraEventMan, slots[48]), w.readBuffer, loadMotionDataFrame->partnerFiles[w.opAMotion * 2 + 1], CharaDataBuffer + 4, CharaDataBuffer + 6, 0);
            }
            *Pointer<uint32_t>(UraEventMan->events[54].markerFrame) = noroi[w.opAMotion].firstFrame;
            *Pointer<uint32_t>(UraEventMan->events[54].markerFrame + 4) = noroi[w.opAMotion].length;
            *Pointer<uint32_t>(0x1df6bf0) = Float(int(*Pointer<uint32_t>(UraEventMan->events[54].markerFrame))).bits;
            *Pointer<uint32_t>(*Pointer<uint32_t>(0x1df7df4)) = dancer[w.opAMotion].firstFrame;
            *Pointer<uint32_t>(*Pointer<uint32_t>(0x1df7df4) + 4) = dancer[w.opAMotion].length;
            UraEventMan->slots[59].word30 = Float(int(*Pointer<uint32_t>(*Pointer<uint32_t>(0x1df7df4)))).bits;
            w.opAMotion++;
            int opAMotion2 = w.opAMotion;
            if (opAMotion2 != 3 && opAMotion2 < 10)
            {
                LoadFileBG(loadMotionDataFrame->dancerFiles[opAMotion2 * 2], w.readBuffer + 0x10c900, 0);
                LoadFileBG(loadMotionDataFrame->partnerFiles[w.opAMotion * 2], w.readBuffer, 0);
            }
        }
        opChara(g_machine.ram, 6).motionNo = 0;
        opChara(g_machine.ram, 6).motionFlags = 0;
        opChara(g_machine.ram, 6).motionOverride = -1.0f;
        if (opChara(g_machine.ram, 6).motionFrame > 225.0f)
            w.opAMotionEnd = 1;
        opChara(g_machine.ram, 7).motionNo = w.opAMotionEnd != 1;
        opChara(g_machine.ram, 7).motionFlags = 0;
        opChara(g_machine.ram, 7).motionOverride = -1.0f;
    }

    // void OpD_SoundProcess(): scene D's sounds, by the script's step (0x1DE1B00), each once while the step lasts
    // (world.h: opDSound..., a word and its static's guard each): at 111 seven sounds of the scene's bank (0xE, 0x28:
    // 42, 44, 49, 51, 45, 47, 48); at 101 (with the message, 0x1DE1FEC, at 101 too) and 115 the opening music played
    // and sequence 1 started; at 110 and 118 the sequence faded out; at 123 every sound stopped, the sequence and
    // voice 0 stopped, two reverbs, the sound file (readBuffer's buffer) loaded, four volumes, the background synced
    // and music 0 and sequence 1 played. With the dancer shown (0x1DE1F74): a step sound (0x15, pan 0x14 or 0x15)
    // as its frame (0x1E07540) passes 44 or 54, then 4 frames' rest.
    DC_OVERLAY_FUNCTION(title, 0x1dc5600, "OpD_SoundProcess__Fv", void, OpD_SoundProcess, ())
    {
        Frame<0x20> frame;
        World &w = world();
        if (!w.opDSoundSeStarted)
        {
            w.opDSoundSe = 0;
            w.opDSoundSeStarted = 1;
        }
        if (opScript().step != 111)
            w.opDSoundSe = 0;
        else if (!w.opDSoundSe)
        {
            OpPlayVolSE(14, 40, 42, 1.0f);
            OpPlayVolSE(14, 40, 44, 1.0f);
            OpPlayVolSE(14, 40, 49, 1.0f);
            OpPlayVolSE(14, 40, 51, 1.0f);
            OpPlayVolSE(14, 40, 45, 1.0f);
            OpPlayVolSE(14, 40, 47, 1.0f);
            OpPlayVolSE(14, 40, 48, 1.0f);
            w.opDSoundSe = 1;
        }
        if (!w.opDSoundBgmStarted)
        {
            w.opDSoundBgm = 0;
            w.opDSoundBgmStarted = 1;
        }
        if (opScript().step != 101)
            w.opDSoundBgm = 0;
        else if (opScript().message == 101 && !w.opDSoundBgm)
        {
            OpBgmPlay();
            CSound_SQ_Play(CSnd, 1, 0);
            w.opDSoundBgm = 1;
        }
        if (!w.opDSoundFadeStarted)
        {
            w.opDSoundFade = 0;
            w.opDSoundFadeStarted = 1;
        }
        if (opScript().step != 110)
            w.opDSoundFade = 0;
        else if (!w.opDSoundFade)
        {
            CSound_Fade(CSnd, 0, -1.0f, 0);
            w.opDSoundFade = 1;
        }
        if (!w.opDSoundBgm2Started)
        {
            w.opDSoundBgm2 = 0;
            w.opDSoundBgm2Started = 1;
        }
        if (opScript().step != 115)
            w.opDSoundBgm2 = 0;
        else if (!w.opDSoundBgm2)
        {
            OpBgmPlay();
            CSound_SQ_Play(CSnd, 1, 0);
            w.opDSoundBgm2 = 1;
        }
        if (!w.opDSoundFade2Started)
        {
            w.opDSoundFade2 = 0;
            w.opDSoundFade2Started = 1;
        }
        if (opScript().step != 118)
            w.opDSoundFade2 = 0;
        else if (!w.opDSoundFade2)
        {
            CSound_Fade(CSnd, 0, -1.0f, 0);
            w.opDSoundFade2 = 1;
        }
        if (!w.opDSoundStopStarted)
        {
            w.opDSoundStop = 0;
            w.opDSoundStopStarted = 1;
        }
        if (opScript().step != 123)
            w.opDSoundStop = 0;
        else if (!w.opDSoundStop)
        {
            SndStopAllSe();
            CSound_Stop(CSnd, 0);
            CSound_StopVoice(CSnd, 0);
            CSound_SetReverb(CSnd, 0, 4, 30);
            CSound_SetReverb(CSnd, 1, 2, 5);
            CSound_LoadSoundFileFromPack(CSnd, 0x1ddfdd8 /* "o04c.txt" */, w.readBuffer);
            CSound_SetVol(CSnd, 15, 256);
            CSound_SetVol(CSnd, 14, 256);
            CSound_SetVol(CSnd, 13, 256);
            CSound_SetVol(CSnd, 12, 256);
            do
            {
            } while (turn(SndSyncBG()));
            SndBgmPlay(0);
            CSound_SQ_Play(CSnd, 1, 0);
            w.opDSoundStop = 1;
        }
        if (!opScript().actors[21].on)
            return;
        if (!w.opDStepRestStarted)
        {
            w.opDStepRest = 0;
            w.opDStepRestStarted = 1;
        }
        sceVu0CopyVector(frame + 0x10, 0x1e07260);
        Float f2 = Float(fptosi(opChara(g_machine.ram, 21).motionFrame));
        int opDStepRest = w.opDStepRest;
        if (opDStepRest)
        {
            w.opDStepRest = opDStepRest - 1;
            return;
        }
        bool c;
        if (f2 <= 43.0f)
            c = false;
        else
            c = f2 < 45.0f;
        if (c)
            OpPlayVolPanSE(frame + 0x10, 50.0f, 300.0f, 14, 21, 20);
        else
        {
            bool c2;
            if (f2 <= 53.0f)
                c2 = false;
            else
                c2 = f2 < 55.0f;
            if (!c2)
                return;
            OpPlayVolPanSE(frame + 0x10, 50.0f, 300.0f, 14, 21, 21);
        }
        w.opDStepRest = 4;
    }

    // void OpD_MotionProcess(): scene D's motion. Its 23 characters (0x11B0 bytes each from 0x1DEFEE0): one with a
    // queued motion (0x1DE1B38, 0x34 apart) takes it at its current one's end; each shown one gets its speed
    // (0x1DE1B60) and its motion afresh, then faces and stands at its bone (the names at 0x1DDB060) of the camera's
    // character. The wind (0x1E2D280) still before the script's step 115, then from (-0.1, 0, 0.1) at 0.2; it blows
    // on character 8 (11 from step 112) and steps. A new step (the last seen a function static with its started byte,
    // world.h: opDMotionStep) of 125, 115, 112, 109 or 106 settles that character's cloth (10 cloth steps), of 123,
    // 104 or 101 more (20).
    DC_OVERLAY_FUNCTION(title, 0x1dc50d0, "OpD_MotionProcess__Fv", void, OpD_MotionProcess, ())
    {
        Frame<0xf0> frame;
        World &w = world();
        int n;
        for (int i = 0; turn(i < 23); i++)
        {
            if (g_CScript->actors[i].on)
            {
                int nextMotion = g_CScript->actors[i].nextMotion;
                if (nextMotion != -1)
                {
                    if (Chara_3[i].motionFrame <= Float(Chara_3[i].keyData->motions[int(g_CScript->actors[i].motion)].endFrame - 1))
                        n = 0;
                    else
                        n = 1;
                    if (n)
                    {
                        g_CScript->actors[i].motion = nextMotion;
                        g_CScript->actors[i].nextMotion = -1;
                    }
                }
                Float motionSpeed = g_CScript->actors[i].motionSpeed;
                Chara_3[i].motionSpeed = motionSpeed;
                if (1.0f == motionSpeed)
                {
                    int motion2 = g_CScript->actors[i].motion;
                    if (motion2 != Chara_3[i].motionNo)
                        Chara_3[i].motionFrame = Float(Chara_3[i].keyData->motions[motion2].startFrame);
                }
                Chara_3[i].motionNo = g_CScript->actors[i].motion;
                Chara_3[i].motionFlags = 0;
                Chara_3[i].motionOverride = -1.0f;
            }
        }
        int i = 0x1ddb060;
        int i2 = frame + 0x40;
        int i3 = 5;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            i += 16;
            i3--;
            *Pointer<Quad>(i2) = quad;
            i2 += 16;
        } while (turn(i3 > 0));
        Float f2 = asFloat(*Pointer<uint32_t>(i + 8));
        *Pointer<uint64_t>(i2) = *Pointer<uint64_t>(i);
        *Pointer<uint32_t>(i2 + 8) = f2.bits;
        for (int i4 = 0; turn(i4 < 23); i4++)
        {
            if (g_CScript->actors[i4].on)
            {
                int frame2 = CFrame_SearchFrame(Cam[w.opDancerScene].rootFrame, *Pointer<uint32_t>(i4 * 4 + (frame + 0) + 64));
                if (frame2)
                {
                    CFrame_GetLWMatrix(frame2, frame + 0xa0);
                    Float atan2f2 = atan2f(asFloat(*Pointer<uint32_t>(frame + 0xc0)), asFloat(*Pointer<uint32_t>(frame + 0xc8)));
                    int n2 = (Chara_3 + i4).address;
                    CCharacter_SetRotation3(n2, 0.0f, atan2f2, 0.0f);
                    CCharacter_SetPosition3(n2, asFloat(*Pointer<uint32_t>(frame + 0xd0)), asFloat(*Pointer<uint32_t>(frame + 0xd4)), asFloat(*Pointer<uint32_t>(frame + 0xd8)));
                }
            }
        }
        if (opScript().step < 115)
        {
            *Pointer<uint32_t>(frame + 0xe0) = 0;
            *Pointer<uint32_t>(frame + 0xe8) = 0;
            *Pointer<uint32_t>(frame + 0xe4) = 0;
            *Pointer<uint32_t>(frame + 0xec) = 0;
            CWind_SetDir(Wind_3, frame + 0xe0);
            CWind_SetVelocity(Wind_3, 0.0f);
        }
        else
        {
            *Pointer<uint32_t>(frame + 0xe0) = 0xbdcccccd;
            *Pointer<uint32_t>(frame + 0xe8) = 0x3dcccccd;
            *Pointer<uint32_t>(frame + 0xe4) = 0;
            *Pointer<uint32_t>(frame + 0xec) = 0;
            CWind_SetDir(Wind_3, frame + 0xe0);
            CWind_SetVelocity(Wind_3, 0.2f);
        }
        int n2 = (opScript().step < 112 ? 8 : 11) * 4528;
        Member(CCharacter, clothWind, uint32_t(n2 + 0x1df0b78)) = Wind_3.address;
        CWind_Step(Wind_3);
        if (!w.opDMotionStarted)
        {
            w.opDMotionStep = 0;
            w.opDMotionStarted = 1;
        }
        int step2 = opScript().step;
        if (w.opDMotionStep == step2)
            return;
        w.opDMotionStep = step2;
        uint32_t n3;
        if (step2 == 125)
            n3 = 10;
        else if (step2 == 115)
            n3 = 10;
        else if (step2 == 112)
            n3 = 10;
        else if (step2 == 109)
            n3 = 10;
        else if (step2 == 106)
            n3 = 10;
        else if (step2 == 123)
            n3 = 20;
        else if (step2 == 104)
            n3 = 20;
        else
        {
            if (step2 != 101)
                return;
            n3 = 20;
        }
        int n4 = n2 + Chara_3.address;
        CCharacter_ClothStep(n4, -1);
        for (int i4 = 0; turn(int64_t(i4) < int64_t(n3)); i4++)
            CCharacter_ClothStep(n4, 0);
    }

    // void OpA_SoundProcess(): scene A's sounds. Ten function statics (each a word and its started byte: world.h:
    // opASound, opASoundStarted): 0 the music played once the scene's frames (opAExtraFrames) is above 5; the camera's
    // point (0x1DF3400) and position; at the script's steps 1, 4 and 10 (0x1DE1BD0) a dancer's step sounds (SE 0x15,
    // pan 0x1C / 0x1D at 100, 500) as its frame (0x1DF36E0) reaches 39 / 49, 99 / 109 and 229 / 239, and at step 14 of
    // the other script (0x1DE1B9C) the frame at 0x1DF2530 at 296, 299 and 302, each then resting (1..3: 10 frames, 4:
    // 5); the wind's pan (0x1DD67A0: 200, 500, SE 15 / 16 / 20); with the cloud up (world.h: titleCloudUp) a sound (15
    // / 16 / 28) played once (5), else at kind 44 (0x1DE1B00) the fire's pan (0x1DD67B0: 100, 400); 6 and 7 (a 128.0f)
    // only reset; at kind 44, once the dancer's frame (by opDancerScene) passes 249, the next scene's file read once
    // (8: the file named at 0x1DDDF50 into readBuffer's buffer, the background synced first); at kind 14 once (9) the
    // sound stopped, a reverb, the next sound file (0x1DDDF70) loaded and the music played.
    DC_OVERLAY_FUNCTION(title, 0x1db7b90, "OpA_SoundProcess__Fv", void, OpA_SoundProcess, ())
    {
        Frame<0x60> frame;
        World &w = world();
        if (!w.opASoundStarted[0])
        {
            w.opASound[0] = 0;
            w.opASoundStarted[0] = 1;
        }
        if (w.opAExtraFrames <= 5.0f)
            w.opASound[0] = 0;
        else if (!w.opASound[0])
        {
            w.opBgmStop = 0;
            OpBgmPlay();
            w.opASound[0] = 1;
        }
        sceVu0CopyVector(frame + 0x30, 0x1df3400);
        CCamera_GetPos(OP_MainCamera, frame + 0x20);
        if (g_CScript->actors[3].motion == 1)
        {
            int fptosi2 = fptosi(asFloat(DngEventMan->events[0].element));
            if (!w.opASoundStarted[1])
            {
                w.opASound[1] = 0;
                w.opASoundStarted[1] = 1;
            }
            int opASound = w.opASound[1];
            bool c;
            if (!opASound)
                c = false;
            else
            {
                fptosi2 = opASound - 1;
                w.opASound[1] = fptosi2;
                c = true;
            }
            if (!c)
            {
                bool c2;
                if (fptosi2 < 39)
                    c2 = false;
                else
                    c2 = fptosi2 < 40;
                if (c2)
                    OpPlayVolPanSE(frame + 0x30, 100.0f, 500.0f, 14, 21, 28);
                else
                {
                    bool c3;
                    if (fptosi2 < 49)
                        c3 = false;
                    else
                        c3 = fptosi2 < 50;
                    if (!c3)
                        goto L1;
                    OpPlayVolPanSE(frame + 0x30, 100.0f, 500.0f, 14, 21, 29);
                }
                w.opASound[1] = 10;
            }
        }
    L1:
        if (g_CScript->actors[3].motion == 4)
        {
            int fptosi2 = fptosi(asFloat(DngEventMan->events[0].element));
            if (!w.opASoundStarted[2])
            {
                w.opASound[2] = 0;
                w.opASoundStarted[2] = 1;
            }
            int opASound = w.opASound[2];
            bool c;
            if (!opASound)
                c = false;
            else
            {
                fptosi2 = opASound - 1;
                w.opASound[2] = fptosi2;
                c = true;
            }
            if (!c)
            {
                bool c2;
                if (fptosi2 < 99)
                    c2 = false;
                else
                    c2 = fptosi2 < 100;
                if (c2)
                    OpPlayVolPanSE(frame + 0x30, 100.0f, 500.0f, 14, 21, 28);
                else
                {
                    bool c3;
                    if (fptosi2 < 109)
                        c3 = false;
                    else
                        c3 = fptosi2 < 110;
                    if (!c3)
                        goto L2;
                    OpPlayVolPanSE(frame + 0x30, 100.0f, 500.0f, 14, 21, 29);
                }
                w.opASound[2] = 10;
            }
        }
    L2:
        if (g_CScript->actors[3].motion == 10)
        {
            int fptosi2 = fptosi(asFloat(DngEventMan->events[0].element));
            if (!w.opASoundStarted[3])
            {
                w.opASound[3] = 0;
                w.opASoundStarted[3] = 1;
            }
            int opASound = w.opASound[3];
            bool c;
            if (!opASound)
                c = false;
            else
            {
                fptosi2 = opASound - 1;
                w.opASound[3] = fptosi2;
                c = true;
            }
            if (!c)
            {
                bool c2;
                if (fptosi2 < 229)
                    c2 = false;
                else
                    c2 = fptosi2 < 230;
                if (c2)
                    OpPlayVolPanSE(frame + 0x30, 100.0f, 500.0f, 14, 21, 28);
                else
                {
                    bool c3;
                    if (fptosi2 < 239)
                        c3 = false;
                    else
                        c3 = fptosi2 < 240;
                    if (!c3)
                        goto L3;
                    OpPlayVolPanSE(frame + 0x30, 100.0f, 500.0f, 14, 21, 29);
                }
                w.opASound[3] = 10;
            }
        }
    L3:
        if (g_CScript->actors[2].motion == 14)
        {
            int fptosi2 = fptosi(Chara_3[2].motionFrame);
            if (!w.opASoundStarted[4])
            {
                w.opASound[4] = 0;
                w.opASoundStarted[4] = 1;
            }
            int opASound = w.opASound[4];
            bool c;
            if (!opASound)
                c = false;
            else
            {
                fptosi2 = opASound - 1;
                w.opASound[4] = fptosi2;
                c = true;
            }
            if (!c)
            {
                bool c2;
                if (fptosi2 < 296)
                    c2 = false;
                else
                    c2 = fptosi2 < 297;
                if (c2)
                    OpPlayVolPanSE(frame + 0x30, 100.0f, 500.0f, 14, 21, 28);
                else
                {
                    bool c3;
                    if (fptosi2 < 299)
                        c3 = false;
                    else
                        c3 = fptosi2 < 300;
                    if (c3)
                        OpPlayVolPanSE(frame + 0x30, 100.0f, 500.0f, 14, 21, 29);
                    else
                    {
                        bool c4;
                        if (fptosi2 < 302)
                            c4 = false;
                        else
                            c4 = fptosi2 < 303;
                        if (!c4)
                            goto L4;
                        OpPlayVolPanSE(frame + 0x30, 100.0f, 500.0f, 14, 21, 28);
                    }
                }
                w.opASound[4] = 5;
            }
        }
    L4:
        *Pointer<Quad>(frame + 0x40) = *Pointer<Quad>(0x1dd67a0);
        OpSetVolPanSE(frame + 0x40, 200.0f, 500.0f, 15, 16, 20);
        if (!w.opASoundStarted[5])
        {
            w.opASound[5] = 0;
            w.opASoundStarted[5] = 1;
        }
        if (!w.opASoundStarted[6])
        {
            w.opASound[6] = 0;
            w.opASoundStarted[6] = 1;
        }
        if (!w.opASoundStarted[7])
        {
            w.opASound[7] = 0x43000000;
            w.opASoundStarted[7] = 1;
        }
        if (w.titleCloudUp != 1)
        {
            w.opASound[5] = 0;
            w.opASound[6] = 0;
            w.opASound[7] = 0x43000000;
        }
        else if (!w.opASound[5])
        {
            OpPlayVolSE(15, 16, 28, 0.8f);
            w.opASound[5] = 1;
        }
        else if (opScript().step != 44)
        {
            *Pointer<Quad>(frame + 0x50) = *Pointer<Quad>(0x1dd67b0);
            OpSetVolPanSE(frame + 0x50, 100.0f, 400.0f, 15, 16, 28);
        }
        if (!w.opASoundStarted[8])
        {
            w.opASound[8] = 0;
            w.opASoundStarted[8] = 1;
        }
        if (opScript().step == 44)
        {
            uint64_t fptodp2 = fptodp(Cam[w.opDancerScene].motionFrame);
            if (game_dpfgt(fptodp2, litodp(249)))
            {
                if (w.opASound[8])
                    goto L5;
                do
                {
                } while (turn(ReadBGSync()));
                LoadFileBG(0x1dddf50 /* "opdat/dungeon/o1bbgm.snd" */, w.readBuffer, 0);
                w.opASound[8] = 1;
                goto L5;
            }
        }
        w.opASound[8] = 0;
    L5:
        if (!w.opASoundStarted[9])
        {
            w.opASound[9] = 0;
            w.opASoundStarted[9] = 1;
        }
        if (opScript().step != 14)
        {
            w.opASound[9] = 0;
            return;
        }
        if (w.opASound[9])
            return;
        CSound_Stop(CSnd, 0);
        CSound_SetReverb(CSnd, 0, 4, 50);
        CSound_LoadSoundFileFromPack.from(0x1db829c)(CSnd, 0x1dddf70 /* "o01b.txt" */, w.readBuffer);
        w.opBgmStop = 0;
        OpBgmPlay();
        w.opASound[9] = 1;
    }

    // void OpB_InitProcess2(): scene B's set-up once its first part is read: the 15 texture entries (0x1DD76A0)
    // with 14 of their files from the pack (GetPackFile, readBuffer) and the textures loaded (block 0x3FE0); the
    // scene's script (OPAnalyz) and models; the map object's model (its file loaded, LoadMDSFile) set into the map
    // object (0x1E2AA40), two words cleared; three characters (0x1E28FC0, 0x1DFAFC0, 0x1DF8C60) loaded from their
    // packs with their frames' attributes (10 and 0.05 at + 0x2B0.., two cleared; the second's named frame hidden),
    // the wind (0x1E2A320, no direction, no speed) set into the third and its cloth stepped; a fourth (0x1DFC170) with
    // 160 and 0.1; the object animation (0x1E2A170) set up and started on the model; two sounds stopped and two
    // volumes set from OpGetVolSQ x 0.5 and x gp - 0x7FC0 (doubles, through the soft float); 0x1DE1B20 cleared.
    // The map object's model left guest RAM (world.h: opBModel).
    DC_OVERLAY_FUNCTION(title, 0x1dba1c0, "OpB_InitProcess2__Fv", void, OpB_InitProcess2, ())
    {
        Frame<0x240> frame;
        Pointer<FrameAttributes> frameAttributes(frame + 0x110);
        Pointer<FrameAttributes> frameAttributes2(frame + 0x170);
        World &w = world();
        static constexpr int kFiles0[] = {0x1dde8e8, 0x1dde8f8, 0x1dde908, 0x1dde9d8, 0x1dde848, 0x1dde9e8,
            0x1dde9f8, 0x1ddea08, 0x1ddea18, 0x1dde918, 0x1dde928, 0x1dde938, 0x1dde948, 0x1dde958};
        static constexpr int kFiles1[] = {92, 104, 116, 128, 140, 152, 164, 176, 188, 200, 212, 224, 236, 248};
        // LoadFile(name, the load buffer, 0).
        // CCharacter::LoadPackData(chara, the load buffer, name, allocator).
        int i = 0x1dd76a0;
        int i2 = frame + 0x20;
        int i3 = 15;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            i += 16;
            i3--;
            *Pointer<Quad>(i2) = quad;
            i2 += 16;
        } while (turn(i3 > 0));
        do
        {
        } while (turn(ReadBGSync()));
        for (uint32_t n = 0; n < 14; n++)
            *Pointer<uint32_t>(frame + 0 + kFiles1[int(n)]) = GetPackFile2(w.readBuffer, kFiles0[int(n)], 0);
        CTextureManager_Initialize(TexManager, 16352);
        CTextureManager_LoadTextureBlock2(TexManager, -1, frame + 0x20);
        w.opObjCount = 0;
        OPAnalyz(0x1ddea28 /* "opdat/toan.cfg" */);
        OPMdsLoad();
        LoadFile(0x1ddea40 /* "opdat/toan/t0101.mds" */, w.readBuffer, 0);
        mapDataBuffer().used = 0;
        w.opBModel = LoadMDSFile2(w.readBuffer, MapDataBuffer, 2, 0, 0);
        CMapObject_Initialize(OP_ToanMapObj);
        CObjectFrame_SetFrame(OP_ToanMapObj, w.opBModel, 0);
        opToanMapObj().index = 0;
        opToanMapObj().category = 0;
        LoadFile(0x1ddea60 /* "opdat/toan/03komono.chr" */, w.readBuffer, 0);
        CCharacter_LoadPackData(Komono, w.readBuffer, 0x1ddea78 /* "03komono.cfg" */, MapDataBuffer, 0);
        CFrameAttr_construct(frameAttributes);
        frameAttributes->scissor = 0;
        CFrame_SetAttr(Komono->rootFrame, frameAttributes, 1, 4);
        Komono->motionFrame = 10.0f;
        Komono->motionSpeed = 0.05f;
        Komono->stepMotion = 0;
        Komono->lastMotion = 0;
        LoadFile(0x1ddea90 /* "opdat/chara/03p10a.chr" */, w.readBuffer, 0);
        CCharacter_LoadPackData(AddressOf(MainMonstorUnit, baseModels[0].charas[2].motionKeyStart[4]), w.readBuffer, 0x1ddeaa8 /* "03p10a.cfg" */, CharaDataBuffer + 6, 0);
        CFrameAttr_construct(frameAttributes2);
        frameAttributes2->scissor = 0;
        CFrame_SetAttr(*Pointer<uint32_t>(0x1dfb07c), frameAttributes2, 1, 4);
        *Pointer<uint32_t>(0x1dfb2b0) = 0x41200000;
        *Pointer<uint32_t>(0x1dfb2b8) = 0x3d4ccccd;
        *Pointer<uint32_t>(0x1dfb2c4) = 0;
        *Pointer<uint32_t>(0x1dfb2c8) = 0;
        Pointer<CFrame> frame2(CFrame_SearchFrame(opChara(g_machine.ram, 10).rootFrame, 0x1ddeab8 /* "soup_nakami2" */));
        if (frame2)
            frame2->attr.drawFlags = 0;
        LoadFile(0x1ddead0 /* "opdat/chara/03c01d.chr" */, w.readBuffer, 0);
        CCharacter_LoadPackData(AddressOf(MainMonstorUnit, baseModels[0].charas[0].motionKeyStart[4]), w.readBuffer, 0x1ddeae8 /* "03c01d.cfg" */, CharaDataBuffer + 6, 0);
        CFrameAttr_construct(frame + 0x1d0);
        *Pointer<uint8_t>(frame + 0x1d8) = 0;
        CFrame_SetAttr(*Pointer<uint32_t>(0x1df8d1c), frame + 0x1d0, 1, 4);
        *Pointer<uint32_t>(0x1df8f50) = 0x41200000;
        *Pointer<uint32_t>(0x1df8f58) = 0x3d4ccccd;
        *Pointer<uint32_t>(0x1df8f64) = 0;
        *Pointer<uint32_t>(0x1df8f68) = 0;
        *Pointer<uint32_t>(frame + 0x23c) = 0;
        *Pointer<uint32_t>(frame + 0x234) = 0;
        *Pointer<uint32_t>(frame + 0x238) = 0;
        *Pointer<uint32_t>(frame + 0x230) = 0;
        CWind_SetDir(Wind, frame + 0x230);
        CWind_SetVelocity(Wind, 0.0f);
        opChara(g_machine.ram, 8).clothWind = Wind.address;
        CCharacter_ClothStep(AddressOf(MainMonstorUnit, baseModels[0].charas[0].motionKeyStart[4]), -1);
        LoadFile(0x1ddeb00 /* "opdat/chara/03c01d2.chr" */, w.readBuffer, 0);
        CCharacter_LoadPackData(AddressOf(MainMonstorUnit, baseModels[1].charas[0].motionKeyStart[4]), w.readBuffer, 0x1ddeb18 /* "03c01d2.cfg" */, CharaDataBuffer + 6, 0);
        *Pointer<uint8_t>(frame + 0x1d8) = 0;
        CFrame_SetAttr(*Pointer<uint32_t>(0x1dfc22c), frame + 0x1d0, 1, 4);
        *Pointer<uint32_t>(0x1dfc460) = 0x43200000;
        *Pointer<uint32_t>(0x1dfc468) = 0x3dcccccd;
        *Pointer<uint32_t>(0x1dfc474) = 0;
        *Pointer<uint32_t>(0x1dfc478) = 0;
        OBJ_ANIME_SEQ_Initialize(Door);
        opDoor().type = 0;
        opDoor().mode = 3;
        Door->start[0] = 0.0f;
        Door->start[1] = 0.0f;
        Door->start[2] = 0.0f;
        Door->end[0] = 0.0f;
        Door->end[1] = 0.0f;
        Door->end[2] = 0.0f;
        Door->speed[0] = 0.0f;
        Door->speed[1] = 0.0f;
        Door->speed[2] = 0.0f;
        strcpy(Door.address, 0x1ddeb28 /* "door_1" */);
        InitObjAnime(w.opBModel, Door);
        CSound_SE_Stop(CSnd, 15, 16, 22, 0);
        CSound_SE_Stop(CSnd, 15, 16, 21, 0);
        CSound_SetVol(CSnd, 0, fptosi(dptofp(dpmul(0x3fe0000000000000, litodp(OpGetVolSQ(0))))));
        uint64_t litodp2 = litodp(OpGetVolSQ(1));
        CSound_SetVol(CSnd, 1, fptosi(dptofp(dpmul(0x3fb999999999999a, litodp2))));
        opScript().initAct = 0;
    }

    // void OpD_InitProcess2(): scene D's set-up once its first part is read: 8 texture files from the pack (gp -
    // 0x746C) into the texture entries (0x1DDAE90) and loaded; then its 10 map objects (the table at 0x1DDAF00: a
    // file, a scale and a rotation in degrees): each model loaded (LoadMDSFile), the 7th hidden (attribute 0x200),
    // the first 7 with attribute 0x40 and their frames' attribute 1, the 8th's sky colour, the 10th kept for the
    // lens flare; set into its map object (0x1E1F6B0 + 240 each), two words cleared, the 7th's named part set, scaled
    // by 10 and rotated (degrees to radians as doubles, through the soft float). Two characters (0x1E08400, 0x1DF5750)
    // loaded with their frames' attribute 4 and their motion words (1.0, gp - 0x7D6C); the reverbs, the sound file
    // and four volumes set; 0x1DE1B20 cleared. The lens flare's model left guest RAM (world.h: opDFlareModel).
    DC_OVERLAY_FUNCTION(title, 0x1dc48e0, "OpD_InitProcess2__Fv", void, OpD_InitProcess2, ())
    {
        Frame<0x2f0> frame;
        Pointer<FrameAttributes> frameAttributes(frame + 0x210);
        World &w = world();
        static constexpr int kVolumes0[] = {15, 14, 13, 12};
        // The volumes' calls: the channel and its return.
        uint32_t n = 0;
        // CCharacter::LoadPackData(chara, the load buffer, its name, its allocator, 0).
        do
        {
        } while (turn(ReadBGSync()));
        int i = 0x1ddae90;
        int i2 = frame + 0x60;
        int i3 = 3;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            Quad quad2 = *Pointer<Quad>(i + 16);
            i += 32;
            i3--;
            *Pointer<Quad>(i2) = quad;
            *Pointer<Quad>(i2 + 16) = quad2;
            i2 += 32;
        } while (turn(i3 > 0));
        Float f2 = asFloat(*Pointer<uint32_t>(i + 8));
        *Pointer<uint64_t>(i2) = *Pointer<uint64_t>(i);
        *Pointer<uint32_t>(i2 + 8) = f2.bits;
        do
        {
            *Pointer<uint32_t>(frame + 0 + (n * 12 + 96)) = GetPackFile2(w.readBuffer, n * 16 + 0x1ddfd08 /* "b0403.img" */, 0);
            n++;
        } while (n < 8);
        CTextureManager_LoadTextureBlock2(TexManager, -1, frame + 0x60);
        int i4 = 0x1ddaf00;
        int i5 = frame + 0xd0;
        int i6 = 10;
        do
        {
            Quad quad = *Pointer<Quad>(i4);
            Quad quad2 = *Pointer<Quad>(i4 + 16);
            i4 += 32;
            i6--;
            *Pointer<Quad>(i5) = quad;
            *Pointer<Quad>(i5 + 16) = quad2;
            i5 += 32;
        } while (turn(i6 > 0));
        CFrameAttr_construct(frameAttributes);
        int i7 = 1;
        frameAttributes->renderByte = 1;
        while (turn(i7 < 11))
        {
            int loadMDSFile2 = LoadMDSFile2(GetPackFile2(w.readBuffer, *Pointer<uint32_t>(i7 * 32 + (frame + 0) + 176), 0), MapDataBuffer, 2, 0, 0);
            if (i7 == 7)
            {
                frameAttributes->ownLight = 1;
                CFrame_SetAttr(loadMDSFile2, frameAttributes, 512, 0);
            }
            if (i7 < 8)
            {
                CFrame_SetAttr(loadMDSFile2, frameAttributes, 1, 64);
                SetFrameAttr(loadMDSFile2, 1);
            }
            if (i7 == 8)
                SkyColor(loadMDSFile2);
            if (i7 == 10)
                w.opDFlareModel = loadMDSFile2;
            CMapObject_Initialize(OP_NornMapObj + i7);
            CObjectFrame_SetFrame(OP_NornMapObj + i7, loadMDSFile2, 0);
            OP_NornMapObj[i7].index = 0;
            OP_NornMapObj[i7].category = 0;
            if (i7 == 7)
                callAt<void>(OP_NornMapObj[i7].vtable->frameObjectOnOff, int((OP_NornMapObj + i7).address), int(0x1ddfd88 /* "flo_S" */), 0);
            Float f3 = 10.0f * asFloat(*Pointer<uint32_t>(i7 * 32 + (frame + 0) + 192));
            Float f4 = 10.0f * asFloat(*Pointer<uint32_t>(i7 * 32 + (frame + 0) + 188));
            *Pointer<uint32_t>(frame + 0x2d0) = (10.0f * asFloat(*Pointer<uint32_t>(i7 * 32 + (frame + 0) + 184))).bits;
            *Pointer<uint32_t>(frame + 0x2d4) = f4.bits;
            *Pointer<uint32_t>(frame + 0x2d8) = f3.bits;
            callAt<void>(OP_NornMapObj[i7].vtable->setPositionVec, int((OP_NornMapObj + i7).address), int(frame + 0x2d0));
            uint64_t dpmul2 = dpmul(0x400921fb54442d18, fptodp(asFloat(*Pointer<uint32_t>(i7 * 32 + (frame + 0) + 204))));
            uint64_t dpdiv2 = dpdiv(dpmul2, litodp(180));
            dptofp(dpdiv2);
            uint64_t dpmul3 = dpmul(0x400921fb54442d18, fptodp(asFloat(*Pointer<uint32_t>(i7 * 32 + (frame + 0) + 200))));
            uint64_t dpdiv3 = dpdiv(dpmul3, litodp(180));
            dptofp(dpdiv3);
            Float f5 = asFloat(*Pointer<uint32_t>(i7 * 32 + (frame + 0) + 196));
            uint64_t dpmul4 = dpmul(0x400921fb54442d18, fptodp(f5));
            *Pointer<uint32_t>(frame + 0x2e0) = dptofp(dpdiv(dpmul4, litodp(180))).bits;
            *Pointer<uint32_t>(frame + 0x2e4) = dptofp(dpdiv3).bits;
            *Pointer<uint32_t>(frame + 0x2e8) = dptofp(dpdiv2).bits;
            callAt<void>(OP_NornMapObj[i7].vtable->setRotationVec, int((OP_NornMapObj + i7).address), int(frame + 0x2e0), Float(f5));
            i7++;
        }
        CCharacter_LoadPackData(AddressOf(MainMonstorUnit, baseModels[4].charas[2].motionKeyStart[4]), w.readBuffer, 0x1ddfd90 /* "buterfly.cfg" */, CharaDataBuffer + 6, 0);
        CFrameAttr_construct(frame + 0x270);
        *Pointer<uint8_t>(frame + 0x278) = 0;
        CFrame_SetAttr(*Pointer<uint32_t>(0x1e084bc), frame + 0x270, 1, 4);
        *Pointer<uint32_t>(0x1e086f0) = 0x3f800000;
        *Pointer<uint32_t>(0x1e086f8) = 0x3d4ccccd;
        *Pointer<uint32_t>(0x1e08704) = 0;
        *Pointer<uint32_t>(0x1e08708) = 0;
        opCharaTex().texSlot[22] = 3;
        CCharacter_LoadPackData(AddressOf(DngEventMan, slots[66].rot), w.readBuffer, 0x1ddfd90 /* "buterfly.cfg" */, CharaDataBuffer + 6, 0);
        *Pointer<uint8_t>(frame + 0x278) = 0;
        CFrame_SetAttr(DngEventMan->slots[69].pos.w.bits, frame + 0x270, 1, 4);
        DngEventMan->slots[78].pos.x = 1.0f;
        DngEventMan->slots[78].pos.z = 0.05f;
        DngEventMan->slots[78].rot.y = 0.0f;
        DngEventMan->slots[78].rot.z = 0.0f;
        opCharaTex().texSlot[5] = 3;
        CSound_SetReverb(CSnd, 0, 4, 30);
        CSound_SetReverb(CSnd, 1, 2, 5);
        CSound_LoadSoundFileFromPack(CSnd, 0x1ddfda0 /* "o04b.txt" */, w.readBuffer);
        uint32_t n2 = 0;
        for (;;)
        {
            CSound_SetVol(CSnd, kVolumes0[int(n2)], 256);
            n2++;
            if (n2 >= 4)
            {
                opScript().initAct = 0;
                return;
            }
        }
    }

    // void LensFreaProcess(): the lens flare: the named part (0x1DDFE20) of scene D's 10th map object found, its
    // world place (from 0x1DDB0C0) put on the screen (MGRotTransPers2D); when it is on it, LensFlare (a guest
    // routine; it draws) with the flare texture (0x1DDFE28) at that place, 255 each colour.
    DC_OVERLAY_FUNCTION(title, 0x1dc6d90, "LensFreaProcess__Fv", void, LensFreaProcess, ())
    {
        Frame<0x40> frame;
        *Pointer<Quad>(frame + 0x30) = *Pointer<Quad>(0x1ddb0c0);
        int frame2 = CFrame_SearchFrame(world().opDFlareModel, 0x1ddfe20 /* "sun1" */);
        if (!frame2)
            return;
        CFrame_GetWorldPosition(frame2, frame + 0x10, frame + 0x30);
        if (!MGRotTransPers2D(frame + 0x20, frame + 0x10, 0))
            return;
        if (!CTextureManager_GetTexture2(TexManager, 0x1ddfe28 /* "lensfler" */, -1))
            return;
        LensFlare(CTextureManager_GetTexture2(TexManager, 0x1ddfe28 /* "lensfler" */, -1), frame + 0x10, 255, 255, 255);
    }

    // void OpC_SoundProcess(): scene C's sounds. Seven function statics (each a word and its started byte: world.h:
    // opCSound, opCSoundStarted): 0 a 40.0f only set (again unless opCMusicStarted); 1 only reset; until
    // opCMusicStarted the music's count (opCMusicCount) from kind 58 (0x1DE1B00), the music played at 63; at kind 70
    // the sound played once (2); below kind 69 three pans (0x1DDA510 / 20 / 30: 50, 500, SE 15 / 16 / 21, 22, 24); the
    // script's frame (world.h: opCSoundFrame, from kind 70 unless opPause) and its 43 cues (0x1DDA540) each played
    // at 1.0; the step sounds' kind 0x28 or 0x2C by the dancer's frame (opDancerScene's, 0x1E09BC0 + 0x11B0 each) at
    // kinds 58 and 67; then four step sounds (3..6: the point and frame of 0x1DFC180 at steps 2 / 7, of the same at
    // step 5, of 0x1DFE4E0 with 0x1DE1DD4, of 0x1DFD330 at part 6 with 0x1DE1DA0), each played (10, 400 or 300, 0xE,
    // 0x15, SE 0x14 then 0x15, or 0x20 / 0x21 for the first by kind) as the frame crosses two windows, then resting 4
    // frames.
    DC_OVERLAY_FUNCTION(title, 0x1dbfc20, "OpC_SoundProcess__Fv", void, OpC_SoundProcess, ())
    {
        Frame<0x90> frame;
        World &w = world();
        // A static's first use.
        const auto first = [&](int n, uint32_t value) {
            if (!w.opCSoundStarted[n])
            {
                w.opCSound[n] = value;
                w.opCSoundStarted[n] = 1;
            }
        };
        first(0, Float(40).bits);
        first(1, 0);
        // The dance's music, 63 frames into step 58.
        if (!w.opCMusicStarted)
        {
            w.opCSound[0] = Float(40).bits;
            if (int(opScript().step) >= 58)
                w.opCMusicCount++;
            if (w.opCMusicCount == 63)
            {
                w.opBgmStop = 0;
                OpBgmPlay();
            }
        }
        // Step 70's sequence, once.
        first(2, 0);
        if (opScript().step != 70)
            w.opCSound[2] = 0;
        else if (!w.opCSound[2])
        {
            CSound_SQ_Play(0x2a252c, 1, 0);
            w.opCSound[2] = 1;
        }
        // The fires, until step 69.
        const auto fire = [&](int n, Float near, Float far, int sound) {
            const uint32_t point = frame + 0x20 + 0x10 * n;
            *Pointer<Quad>(point) = *Pointer<Quad>(0x1dda510 + 0x10 * n);
            OpSetVolPanSE(point, near, far, 15, 16, sound);
        };
        if (int(opScript().step) < 69)
        {
            fire(0, 50.0f, 500.0f, 0x15);
            fire(1, 50.0f, 500.0f, 0x16);
            fire(2, 100.0f, 300.0f, 0x18);
        }
        // From step 70, the sounds of a table by the frame: a sound's three numbers, then its frame.
        if (!w.opPause && int(opScript().step) >= 70)
            w.opCSoundFrame++;
        for (int i = 0; turn(i < 43); i++)
        {
            const Pointer<uint32_t> cue(0x1dda540 + 24 * i);
            if (w.opCSoundFrame == cue[3])
                OpPlayVolSE(cue[0], cue[1], cue[2], 1.0f);
        }
        // The steps: a point and its character's motion frame; a foot down between either pair of frames.
        struct Steps
        {
            uint32_t point, motionFrame;
            float left[2], right[2], far;
        };
        static constexpr Steps kSteps[4] = {{0x1dfc180, 0x1dfc460, {73, 75}, {83, 85}, 400},
                                            {0x1dfc180, 0x1dfc460, {258, 260}, {268, 270}, 400},
                                            {0x1dfe4e0, 0x1dfe7c0, {123, 125}, {133, 135}, 300},
                                            {0x1dfd330, 0x1dfd610, {33, 35}, {43, 45}, 300}};
        const auto walk = [&](int n, bool grass) {
            const Steps &s = kSteps[n];
            const uint32_t point = frame + 0x50 + 0x10 * n;
            first(3 + n, 0);
            sceVu0CopyVector(point, s.point);
            const Float now(fptosi(asFloat(*Pointer<uint32_t>(s.motionFrame))));
            uint32_t &wait = w.opCSound[3 + n]; // (four frames between two steps)
            if (wait)
            {
                wait--;
                return;
            }
            if (now > s.left[0] && now < s.left[1])
                OpPlayVolPanSE(point, 10.0f, s.far, 14, 21, grass ? 0x20 : 0x14);
            else if (now > s.right[0] && now < s.right[1])
                OpPlayVolPanSE(point, 10.0f, s.far, 14, 21, grass ? 0x21 : 0x15);
            else
                return;
            wait = 4;
        };
        const auto dancer = [&] { return Member(CCharacter, motionFrame, uint32_t(0x1e09bc0 + 0x11b0 * w.opDancerScene)); };
        bool grass = false;
        if (opScript().step == 58 && dancer() < 80.0f)
            grass = true;
        if (opScript().step == 67 && dancer() > 45.0f)
            grass = true;
        if (opScript().step == 67 && dancer() > 70.0f)
            grass = false;
        if (opScript().actors[11].motion == 2 || opScript().actors[11].motion == 7)
            walk(0, grass);
        if (opScript().actors[11].motion == 5)
            walk(1, false);
        if (opScript().actors[13].on)
            walk(2, false);
        if (opScript().act == 6 && opScript().actors[12].on)
            walk(3, false);
    }

    // void OpC_MotionProcess(): scene C's motion. Its 23 characters (0x1DE1B30, 52 bytes each; on at + 0): a
    // pending motion (+ 8, -1 none) switched to once the frame (0x1DF01D0 + 0x11B0 each) passes the motion's last
    // (its count at the motion table's + 4, the table at 0x1DF0224), the speed (+ 0x30) set, the motion (+ 4) set,
    // its blend from -1.0; each on one faces and stands at its named part (0x1DDA4B0's names) of the dancer's model
    // (opDancerScene's, 0x1E0998C), facing by atan2 of the part's matrix. With 0x1DE1B64 the cloth character
    // (0x1DF33F0) moved to the named part (0x1DDF900) of 0x1DF114C's model (its matrix normalised); the wind
    // (0x1E2AC90) set and stepped. Three function statics (each a word and its started byte: world.h: opCMotion,
    // opCMotionStarted): 0 the last kind seen (0x1DE1B00), on a change the cloth stepped (kinds 0x5F, 0x3B: once
    // and ten times) or two speeds set (0x4B..0x4D); the object animations played (unless opPause); 1 and 2 the
    // camera's sway: at kinds 0x60, 0x61 and 0x64 the wind's speed (opCAnimes' second's z speed), at 0x64 by the dancer's frame the
    // reference point shaken (rand % 10 over 2's scale, which grows by 0.5 to 100) and the glow (1) set into three
    // places; then the majin loaded while 0x1DE1C28 is not -1.
    DC_OVERLAY_FUNCTION(title, 0x1dbf300, "OpC_MotionProcess__Fv", void, OpC_MotionProcess, ())
    {
        Frame<0x140> frame;
        World &w = world();
        for (int i = 0; turn(i < 23); i++)
        {
            if (g_CScript->actors[i].on)
            {
                int nextMotion = g_CScript->actors[i].nextMotion;
                if (nextMotion != -1)
                {
                    int n = 1;
                    if (Chara_3[i].motionFrame <= Float(Chara_3[i].keyData->motions[int(g_CScript->actors[i].motion)].endFrame - 1))
                        n = 0;
                    if (n)
                    {
                        g_CScript->actors[i].motion = nextMotion;
                        g_CScript->actors[i].nextMotion = -1;
                    }
                }
                Chara_3[i].motionSpeed = g_CScript->actors[i].motionSpeed;
                Chara_3[i].motionNo = g_CScript->actors[i].motion;
                Chara_3[i].motionFlags = 0;
                Chara_3[i].motionOverride = -1.0f;
            }
        }
        int i = 0x1dda4b0;
        int i2 = frame + 0x40;
        int i3 = 5;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            i += 16;
            i3--;
            *Pointer<Quad>(i2) = quad;
            i2 += 16;
        } while (turn(i3 > 0));
        *Pointer<uint32_t>(i2) = *Pointer<uint32_t>(i);
        for (int i4 = 0; turn(i4 < 23); i4++)
        {
            if (g_CScript->actors[i4].on)
            {
                int frame2 = CFrame_SearchFrame(Cam[w.opDancerScene].rootFrame, *Pointer<uint32_t>(i4 * 4 + (frame + 0) + 64));
                if (frame2)
                {
                    CFrame_GetLWMatrix(frame2, frame + 0xa0);
                    Float atan2f2 = atan2f(asFloat(*Pointer<uint32_t>(frame + 0xc0)), asFloat(*Pointer<uint32_t>(frame + 0xc8)));
                    int n = (Chara_3 + i4).address;
                    CCharacter_SetRotation3(n, 0.0f, atan2f2, 0.0f);
                    CCharacter_SetPosition3(n, asFloat(*Pointer<uint32_t>(frame + 0xd0)), asFloat(*Pointer<uint32_t>(frame + 0xd4)), asFloat(*Pointer<uint32_t>(frame + 0xd8)));
                }
            }
        }
        if (g_CScript->actors[1].on)
        {
            int frame2 = CFrame_SearchFrame(opChara(g_machine.ram, 1).rootFrame, 0x1ddf900 /* "f0" */);
            if (frame2)
            {
                CFrame_GetLWMatrix(frame2, frame + 0xe0);
                sceVu0Normalize(frame + 0xe0, frame + 0xe0);
                sceVu0Normalize(frame + 0xf0, frame + 0xf0);
                sceVu0Normalize(frame + 0x100, frame + 0x100);
                CCharacter_SetPosition3(Chara_3 + 3, 0.0f, 0.0f, 0.0f);
                CCharacter_SetRotation3(Chara_3 + 3, 0.0f, 0.0f, 0.0f);
                CFrame_SetTransMatrix(opChara(g_machine.ram, 3).rootFrame, frame + 0xe0);
            }
        }
        *Pointer<uint32_t>(frame + 0x120) = 0xbdcccccd;
        *Pointer<uint32_t>(frame + 0x128) = 0x3dcccccd;
        *Pointer<uint32_t>(frame + 0x124) = 0;
        *Pointer<uint32_t>(frame + 0x12c) = 0;
        CWind_SetDir(Wind_2, frame + 0x120);
        CWind_SetVelocity(Wind_2, 0.2f);
        opChara(g_machine.ram, 11).clothWind = Wind_2.address;
        CWind_Step(Wind_2);
        if (!w.opCMotionStarted[0])
        {
            w.opCMotion[0] = 0.0f;
            w.opCMotionStarted[0] = 1;
        }
        int step2 = opScript().step;
        if (w.opCMotion[0].bits != step2)
        {
            w.opCMotion[0].bits = step2;
            if (step2 == 77)
                opChara(g_machine.ram, 1).motionFrame = 35.0f;
            else if (step2 == 76)
            {
                opChara(g_machine.ram, 4).motionFrame = 5.0f;
                opChara(g_machine.ram, 1).motionFrame = 35.0f;
            }
            else if (step2 == 75)
                opChara(g_machine.ram, 4).motionFrame = 5.0f;
            else if (step2 == 95 || step2 == 59)
            {
                CCharacter_ClothStep(AddressOf(MainMonstorUnit, baseModels[1].charas[0].motionKeyStart[4]), -1);
                for (int i4 = 0; turn(i4 < 10); i4++)
                    CCharacter_ClothStep(AddressOf(MainMonstorUnit, baseModels[1].charas[0].motionKeyStart[4]), 0);
            }
        }
        if (!w.opPause)
        {
            ObjAnimePlay(Fuusya_2);
            if (opScript().act != 7)
                ObjAnimePlay(Fuusya_2 + 1);
            else if (opScript().step >= 35)
                ObjAnimePlay(Fuusya_2 + 1);
        }
        if (!w.opPause)
        {
            if (opScript().act != 7)
            {
                for (int i4 = 0; turn(i4 < 9); i4++)
                    ObjAnimePlay(Taimatsu_2 + i4);
            }
            else
            {
                for (int i4 = 0; turn(i4 < 5); i4++)
                    ObjAnimePlay(Taimatsu_2 + i4);
                ObjAnimePlay(Taimatsu_2 + 8);
            }
        }
        if (!w.opCMotionStarted[1])
        {
            w.opCMotion[1] = 0.5f;
            w.opCMotionStarted[1] = 1;
        }
        if (!w.opCMotionStarted[2])
        {
            w.opCMotion[2] = 2.0f;
            w.opCMotionStarted[2] = 1;
        }
        int step3 = opScript().step;
        if (step3 != 100)
        {
            if (step3 == 97)
            {
                w.opCMotion[2] = 2.0f;
                opCAnimes(g_machine.ram, 1).speed[2] = -0.04f;
            }
            else if (step3 == 96)
                opCAnimes(g_machine.ram, 1).speed[2] = -0.12f;
        }
        else
        {
            Float motionFrame = Cam[w.opDancerScene].motionFrame;
            if (motionFrame < 258.0f)
            {
                w.opCMotion[1] = 0.025f;
                opCAnimes(g_machine.ram, 1).speed[2] = -0.0048f;
                if (w.opCGlow >= 1.0f)
                    w.opCGlow = 0.0f;
                w.opCGlow += 0.1f;
            }
            else
            {
                if (motionFrame < 270.0f)
                {
                    CCamera_GetRef(OP_MainCamera, frame + 0x130);
                    Float opCMotion = w.opCMotion[2];
                    if (opCMotion < 100.0f)
                        w.opCMotion[2] = opCMotion + 0.5f;
                    int rand2 = rand();
                    *Pointer<uint32_t>(frame + 0x134) = (asFloat(*Pointer<uint32_t>(frame + 0x134)) + Float(rand2 % 10) / w.opCMotion[2]).bits;
                    CCamera_SetRef(OP_MainCamera, frame + 0x130);
                }
                w.opCMotion[1] = 0.5f;
                opCAnimes(g_machine.ram, 1).speed[2] = -10.0f;
                w.opCGlow = 1.0f;
            }
            Float opCMotion = w.opCMotion[1];
            opMotionInfo().speed = opCMotion;
            opScript().motionSpeed = opCMotion;
            opChara(g_machine.ram, 11).keyData->motions[5].step = opCMotion;
        }
        if (opScript().actors[4].loadPack == -1)
            return;
        LoadCharaMajin();
    }

    // void OpD_DrawProcess(): scene D's draw. The dancer's model (0x1E0998C + 0x11B0 x gp - 0x67FC) kept at gp -
    // 0x673C; the render info's depth by the kind (0x1DE1B00: 20.0 / 1.0 / 8.0). Before kind 115 the fog texture (11)
    // and the sky (0x1E1F6B0's draw, under an ambient grown to 127 while 0x1DE1B14 is 1: world.h, opDAmbient); after it
    // the background colour, texture 10 and the map objects 1..10 (but 7; 8 lit) and, before kind 120, the sky's part
    // (0x1DDFD88) drawn twice and lit by 70.0. Then the lens flare (kind 0x7C), the ripples (below kind 106), the depth
    // of field, the 23 characters' shadows (not 5 and 22) and the characters themselves (stepped unless opPause; 8
    // and 11 change faces; kinds 111..113 roll their light); the king's and the prism's effects by kind; three
    // fullscreen sprites (0x1DDFDF8, 0x1DDFE00, 0x1DDFE08) by their fades (world.h: opDFade, three function statics: 0
    // set to 128 in step 2 else down by 2, 1 up by 2 to 128 in step 3, 2 up by 2 in step 4, both else down by 2 / 1);
    // in steps 5 and 6 the explanation (Setsumei).
    DC_OVERLAY_FUNCTION(title, 0x1dc5b60, "OpD_DrawProcess__Fv", void, OpD_DrawProcess, ())
    {
        Frame<0xe0> frame;
        World &w = world();
        // A virtual call: entry off of obj's table (+ 0xA0).
        // r[4] = 52 x r[16]; r[3] = the character's on byte.
        // r[to] = the character r[16] (0x1DEFEE0 + 0x11B0 each).
        // A static's first use (word 0; its guard 1).
        // The fullscreen rects (at, at + 0x10: 0, 0, 640, 448) and the vif1 packet.
        w.opBScene = Cam[w.opDancerScene].rootFrame.address;
        int step2 = opScript().step;
        Float f2;
        Float f3;
        Float projScaleX;
        if (step2 == 126)
        {
            f2 = 20.0f;
            f3 = Float(65535);
            projScaleX = mgRenderInfo().projScaleX;
            MGSetRenderInfo(projScaleX, 20.0f, f3);
        }
        else if (step2 == 118)
        {
            f2 = 20.0f;
            f3 = Float(65535);
            projScaleX = mgRenderInfo().projScaleX;
            MGSetRenderInfo(projScaleX, 20.0f, f3);
        }
        else if (step2 == 115)
        {
            f2 = 20.0f;
            f3 = Float(65535);
            projScaleX = mgRenderInfo().projScaleX;
            MGSetRenderInfo(projScaleX, 20.0f, f3);
        }
        else if (step2 == 125)
        {
            f2 = 1.0f;
            f3 = Float(65535);
            projScaleX = mgRenderInfo().projScaleX;
            MGSetRenderInfo(projScaleX, 1.0f, f3);
        }
        else if (step2 == 123)
        {
            f2 = 1.0f;
            f3 = Float(65535);
            projScaleX = mgRenderInfo().projScaleX;
            MGSetRenderInfo(projScaleX, 1.0f, f3);
        }
        else if (step2 == 121)
        {
            f2 = 1.0f;
            f3 = Float(65535);
            projScaleX = mgRenderInfo().projScaleX;
            MGSetRenderInfo(projScaleX, 1.0f, f3);
        }
        else if (step2 == 113)
        {
            f2 = 1.0f;
            f3 = Float(65535);
            projScaleX = mgRenderInfo().projScaleX;
            MGSetRenderInfo(projScaleX, 1.0f, f3);
        }
        else if (step2 == 112)
        {
            f2 = 1.0f;
            f3 = Float(65535);
            projScaleX = mgRenderInfo().projScaleX;
            MGSetRenderInfo(projScaleX, 1.0f, f3);
        }
        else if (step2 == 108)
        {
            f2 = 1.0f;
            f3 = Float(65535);
            projScaleX = mgRenderInfo().projScaleX;
            MGSetRenderInfo(projScaleX, 1.0f, f3);
        }
        else if (step2 == 107)
        {
            f2 = 1.0f;
            f3 = Float(65535);
            projScaleX = mgRenderInfo().projScaleX;
            MGSetRenderInfo(projScaleX, 1.0f, f3);
        }
        else if (step2 == 106)
        {
            f2 = 1.0f;
            f3 = Float(65535);
            projScaleX = mgRenderInfo().projScaleX;
            MGSetRenderInfo(projScaleX, 1.0f, f3);
        }
        else
        {
            f2 = 8.0f;
            f3 = Float(65535);
            projScaleX = mgRenderInfo().projScaleX;
            MGSetRenderInfo(projScaleX, 8.0f, f3);
        }
        if (opScript().step < 115)
        {
            CTextureManager_ReloadTexture(TexManager, 0, 11);
            if (opScript().cue == 1)
            {
                int opDAmbient = w.opDAmbient;
                if (opDAmbient < 127)
                    w.opDAmbient = opDAmbient + 1;
            }
            sceVu0CopyVector(frame + 0x40, ambientlight.address);
            *Pointer<uint32_t>(frame + 0x4c) = Float(w.opDAmbient).bits;
            MGSetAmbient(frame + 0x40);
            callAt<void>(OP_NornMapObj->vtable->draw, int(OP_NornMapObj.address), Float(projScaleX), Float(f2), Float(f3));
            MGSetAmbient(ambientlight);
        }
        else
        {
            MGSetBGColor2(50.0f, 100.0f, 255.0f, 128.0f);
            CTextureManager_ReloadTexture(TexManager, 0, 10);
            for (int i = 1; turn(i < 11); i++)
            {
                if (i != 8)
                    mgRenderInfo().skyFlag = 0;
                else
                    mgRenderInfo().skyFlag = 1;
                if (i != 7)
                    callAt<void>(OP_NornMapObj[i].vtable->draw, int((OP_NornMapObj + i).address));
            }
            if (opScript().step >= 120)
            {
                callAt<void>(OP_NornMapObj[7].vtable->frameObjectOnOff, int(0x1e1fd40), int(0x1ddfd88 /* "flo_S" */), 0);
                callAt<void>(OP_NornMapObj[7].vtable->draw, int(0x1e1fd40));
                callAt<void>(OP_NornMapObj[7].vtable->frameObjectOnOff, int(0x1e1fd40), int(0x1ddfd88 /* "flo_S" */), 1);
                int frame2 = CFrame_SearchFrame(OP_NornMapObj[7].frames[0], 0x1ddfd88 /* "flo_S" */);
                sceVu0CopyVector(frame + 0x50, ambientlight.address);
                *Pointer<uint32_t>(frame + 0x5c) = 0x428c0000;
                MGSetAmbient(frame + 0x50);
                MGDraw(frame2);
                MGSetAmbient(ambientlight);
            }
            if (opScript().step == 124)
                LensFreaProcess();
        }
        if (opScript().step < 106)
            HamonProcess();
        CTextureManager_ReloadTexture(TexManager, 0, 22);
        *Pointer<uint64_t>(frame + 0xd8) = *Pointer<uint64_t>(0x2a2278);
        DepthOfField(frame + 0xd8, 2, 64, 0);
        for (int i = 0; turn(i < 23); i++)
        {
            if (i != 22 && i != 5 && g_CScript->actors[i].on)
            {
                CTextureManager_ReloadTexture(TexManager, 0, 23);
                int texture2 = CTextureManager_GetTexture2(TexManager, 0x1ddfde8 /* "shadow_buff" */, -1);
                MGBeginDrawShadow(int(*Pointer<uint64_t>(texture2 + 40)));
                if (!w.opPause)
                    CCharacter_ShadowStep(Chara_3 + i);
                CCharacter_DrawShadow(Chara_3 + i);
                MGEndDrawShadow(52);
            }
        }
        for (int i = 0; turn(i < 23); i++)
        {
            if (g_CScript->actors[i].on)
            {
                CTextureManager_ReloadTexture(TexManager, 0, CharaTex->texSlot[i]);
                if (!w.opPause)
                {
                    int n = (Chara_3 + i).address;
                    CCharacter_Step(n);
                    CCharacter_ClothStep(n, 0);
                }
                if (i == 8 || i == 11)
                    FaceChange4(i);
                int step3 = opScript().step;
                if (step3 >= 111 && step3 < 114)
                {
                    sceVu0CopyVector(frame + 0x60, int(AddressOf(Chara_3[i].rootFrame, posX).address));
                    RollLight(frame + 0x60);
                }
                CCharacter_Draw(Chara_3 + i);
                MGSetPLight(light, lightcolor);
            }
        }
        int step3 = opScript().step;
        if (step3 != 113 && step3 != 112)
        {
            Float f4;
            if (step3 != 119 && step3 != 118)
            {
                if (step3 != 111)
                    goto L1;
                f4 = 2.0f;
            }
            else
            {
                if (opScript().waiting)
                    goto L1;
                f4 = 4.0f;
            }
            EffectSeireiKing(f4);
        }
        else
            EffectAtraPrizum();
    L1:
        if (!w.opDFadeStarted[0])
        {
            w.opDFade[0] = 0;
            w.opDFadeStarted[0] = 1;
        }
        if (!w.opDFadeStarted[1])
        {
            w.opDFade[1] = 0;
            w.opDFadeStarted[1] = 1;
        }
        if (!w.opDFadeStarted[2])
        {
            w.opDFade[2] = 0;
            w.opDFadeStarted[2] = 1;
        }
        int cue = opScript().cue;
        if (cue == 2)
            w.opDFade[0] = 128;
        else
        {
            int opDFade = w.opDFade[0];
            if (opDFade > 0)
                w.opDFade[0] = opDFade - 2;
        }
        for (int i = 1; i < 3; i++)
        {
            if (uint64_t(cue) == uint64_t(uint32_t(i + 2)))
            {
                int opDFade = w.opDFade[i];
                if (opDFade < 128)
                    w.opDFade[i] = opDFade + 2;
            }
            else
            {
                int opDFade = w.opDFade[i];
                if (opDFade > 0)
                    w.opDFade[i] = opDFade - (i == 1 ? 2 : 1);
            }
        }
        if (w.opDFade[0])
        {
            CTextureManager_ReloadTexture(TexManager, 0, 5);
            *Pointer<uint32_t>(frame + 0x80) = 0;
            *Pointer<uint32_t>(frame + 0x84) = 0;
            *Pointer<uint32_t>(frame + 0x88) = 640;
            *Pointer<uint32_t>(frame + 0x8c) = 448;
            *Pointer<uint32_t>(frame + 0x70) = 0;
            *Pointer<uint32_t>(frame + 0x74) = 0;
            *Pointer<uint32_t>(frame + 0x78) = 640;
            *Pointer<uint32_t>(frame + 0x7c) = 448;
            int vif1Packet = GetVif1Packet();
            int texture2 = CTextureManager_GetTexture2(TexManager, 0x1ddfdf8 /* "i00002" */, -1);
            set2DSprite3(vif1Packet, texture2, frame + 0x70, frame + 0x80, uint8_t(w.opDFade[0]));
        }
        if (w.opDFade[1])
        {
            CTextureManager_ReloadTexture(TexManager, 0, 5);
            *Pointer<uint32_t>(frame + 0xa0) = 0;
            *Pointer<uint32_t>(frame + 0xa4) = 0;
            *Pointer<uint32_t>(frame + 0xa8) = 640;
            *Pointer<uint32_t>(frame + 0xac) = 448;
            *Pointer<uint32_t>(frame + 0x90) = 0;
            *Pointer<uint32_t>(frame + 0x94) = 0;
            *Pointer<uint32_t>(frame + 0x98) = 640;
            *Pointer<uint32_t>(frame + 0x9c) = 448;
            int vif1Packet = GetVif1Packet();
            int texture2 = CTextureManager_GetTexture2(TexManager, 0x1ddfe00 /* "i00006" */, -1);
            set2DSprite3(vif1Packet, texture2, frame + 0x90, frame + 0xa0, uint8_t(w.opDFade[1]));
        }
        if (w.opDFade[2])
        {
            CTextureManager_ReloadTexture(TexManager, 0, 6);
            *Pointer<uint32_t>(frame + 0xc0) = 0;
            *Pointer<uint32_t>(frame + 0xc4) = 0;
            *Pointer<uint32_t>(frame + 0xc8) = 640;
            *Pointer<uint32_t>(frame + 0xcc) = 448;
            *Pointer<uint32_t>(frame + 0xb0) = 0;
            *Pointer<uint32_t>(frame + 0xb4) = 0;
            *Pointer<uint32_t>(frame + 0xb8) = 640;
            *Pointer<uint32_t>(frame + 0xbc) = 448;
            int vif1Packet = GetVif1Packet();
            int texture2 = CTextureManager_GetTexture2(TexManager, 0x1ddfe08 /* "i00022" */, -1);
            set2DSprite3(vif1Packet, texture2, frame + 0xb0, frame + 0xc0, uint8_t(w.opDFade[2]));
        }
        int cue2 = opScript().cue;
        if (cue2 != 6 && cue2 != 5)
            return;
        CTextureManager_ReloadTexture(TexManager, 0, 7);
        Setsumei();
    }

    // void OpC_InitProcess3(): scene C's third set-up, once the background read is done: texture blocks 7, 5, 6,
    // 4, 9 and 10 dropped and the buffer cleaned; textures 10 (three files), 15, 16 and 17 loaded from the pack
    // (readBuffer); the cloth characters (0x1DF1090, 0x1DF33F0) loaded, their frames set and their cloth set
    // (10.0, 0.5); four map objects (0x1E2B6D0, 0x1E2B7C0, 0x1E2B8B0, 0x1E2B9A0) loaded from their models, framed,
    // placed and turned (the third by gp - 0x7C74..); the sound's reverb, scene C's sounds and four volumes set;
    // the bomb cue (world.h: opCCuePlayed), the sound frame (world.h: opCSoundFrame) and 0x1DE1B20 cleared.
    DC_OVERLAY_FUNCTION(title, 0x1dbd2e0, "OpC_InitProcess3__Fv", void, OpC_InitProcess3, ())
    {
        Frame<0x210> frame;
        Pointer<OpCInitProcess3Frame> opCInitProcess3Frame(frame + 0x0);
        World &w = world();
        do
        {
        } while (turn(ReadBGSync()));
        CTextureManager_DeleteTextureBlock(TexManager, 7);
        CTextureManager_DeleteTextureBlock(TexManager, 5);
        CTextureManager_DeleteTextureBlock(TexManager, 6);
        CTextureManager_DeleteTextureBlock(TexManager, 4);
        CTextureManager_DeleteTextureBlock(TexManager, 9);
        CTextureManager_DeleteTextureBlock(TexManager, 10);
        CTextureManager_CleanUpBuffer(TexManager);
        *Pointer<uint32_t>(frame + 0x40) = GetPackFile2(w.readBuffer, 0x1ddf018 /* "b0203.img" */, 0);
        opCInitProcess3Frame->textures[0].slot = 10;
        opCInitProcess3Frame->textures[0].value = 0;
        opCInitProcess3Frame->textures[1].name = GetPackFile2(w.readBuffer, 0x1ddf028 /* "b0204.img" */, 0);
        *Pointer<uint32_t>(frame + 0x50) = 10;
        *Pointer<uint32_t>(frame + 0x54) = 0;
        *Pointer<uint32_t>(frame + 0x58) = GetPackFile2(w.readBuffer, 0x1ddf038 /* "tukikage.img" */, 0);
        *Pointer<uint32_t>(frame + 0x5c) = 10;
        *Pointer<uint32_t>(frame + 0x60) = 0;
        *Pointer<uint32_t>(frame + 0x64) = 0;
        CTextureManager_LoadTextureBlock2(TexManager, 10, frame + 0x40);
        *Pointer<uint32_t>(frame + 0x40) = GetPackFile2(w.readBuffer, 0x1ddf048 /* "c08a01.img" */, 0);
        *Pointer<uint32_t>(frame + 0x44) = 15;
        *Pointer<uint32_t>(frame + 0x48) = 0;
        *Pointer<uint32_t>(frame + 0x4c) = 0;
        CTextureManager_LoadTextureBlock2(TexManager, 15, frame + 0x40);
        *Pointer<uint32_t>(frame + 0x40) = GetPackFile2(w.readBuffer, 0x1ddf058 /* "c09a01.img" */, 0);
        *Pointer<uint32_t>(frame + 0x44) = 16;
        *Pointer<uint32_t>(frame + 0x48) = 0;
        *Pointer<uint32_t>(frame + 0x4c) = 0;
        CTextureManager_LoadTextureBlock2(TexManager, 16, frame + 0x40);
        *Pointer<uint32_t>(frame + 0x40) = GetPackFile2(w.readBuffer, 0x1ddf068 /* "beem.img" */, 0);
        *Pointer<uint32_t>(frame + 0x44) = 17;
        *Pointer<uint32_t>(frame + 0x48) = 0;
        *Pointer<uint32_t>(frame + 0x4c) = 0;
        CTextureManager_LoadTextureBlock2(TexManager, 17, frame + 0x40);
        opCharaDataBuffer(g_machine.ram, 6).used = 0;
        CCharacter_LoadPackData(Chara_3 + 1, w.readBuffer, 0x1ddf078 /* "04c08a.cfg" */, CharaDataBuffer + 6, 0);
        CFrameAttr_construct(frame + 0x70);
        *Pointer<uint8_t>(frame + 0x78) = 0;
        CFrame_SetAttr(Chara_3[1].rootFrame, frame + 0x70, 1, 4);
        Chara_3[1].motionFrame = 10.0f;
        Chara_3[1].motionSpeed = 0.5f;
        Chara_3[1].stepMotion = 0;
        Chara_3[1].lastMotion = 0;
        CCharacter_LoadPackData(Chara_3 + 3, w.readBuffer, 0x1ddf088 /* "04c09a.cfg" */, CharaDataBuffer + 6, 0);
        CFrameAttr_construct(frame + 0xd0);
        *Pointer<uint8_t>(frame + 0xd8) = 0;
        CFrame_SetAttr(Chara_3[3].rootFrame, frame + 0xd0, 1, 4);
        DngEventMan->events[0].element = 0x41200000;
        DngEventMan->events[0].word38 = 0x3f000000;
        *Pointer<uint32_t>(0x1df36f4) = 0;
        *Pointer<uint32_t>(0x1df36f8) = 0;
        CFrameAttr_construct(frame + 0x130);
        *Pointer<uint8_t>(frame + 0x144) = 1;
        *Pointer<uint8_t>(frame + 0x184) = 0;
        int loadMDSFile2 = LoadMDSFile2(GetPackFile2(w.readBuffer, 0x1ddf098 /* "b0203.mds" */, 0), MapDataBuffer, 2, 0, 0);
        CFrame_SetAttr(loadMDSFile2, frame + 0x130, 1, 4608);
        CMapObject_Initialize(OP_NornMapObj3);
        CObjectFrame_SetFrame(OP_NornMapObj3, loadMDSFile2, 0);
        OP_NornMapObj3->index = 0;
        OP_NornMapObj3->category = 0;
        *Pointer<uint32_t>(frame + 0x190) = 0;
        *Pointer<uint32_t>(frame + 0x194) = 0;
        *Pointer<uint32_t>(frame + 0x198) = 0;
        callAt<void>(OP_NornMapObj3->vtable->setPositionVec, int(OP_NornMapObj3.address), int(frame + 0x190), 0);
        *Pointer<uint32_t>(frame + 0x1a0) = 0;
        *Pointer<uint32_t>(frame + 0x1a4) = 0;
        *Pointer<uint32_t>(frame + 0x1a8) = 0;
        callAt<void>(OP_NornMapObj3->vtable->setRotationVec, int(OP_NornMapObj3.address), int(frame + 0x1a0));
        int loadMDSFile22 = LoadMDSFile2(GetPackFile2(w.readBuffer, 0x1ddf0a8 /* "b0204.mds" */, 0), MapDataBuffer, 2, 0, 0);
        CFrame_SetAttr(loadMDSFile22, frame + 0x130, 1, 4608);
        CMapObject_Initialize(OP_NornMapObj3 + 1);
        CObjectFrame_SetFrame(OP_NornMapObj3 + 1, loadMDSFile22, 0);
        OP_NornMapObj3[1].index = 0;
        OP_NornMapObj3[1].category = 0;
        *Pointer<uint32_t>(frame + 0x1b0) = 0;
        *Pointer<uint32_t>(frame + 0x1b4) = 0;
        *Pointer<uint32_t>(frame + 0x1b8) = 0;
        callAt<void>(OP_NornMapObj3[1].vtable->setPositionVec, int(0x1e2b7c0), int(frame + 0x1b0), 0);
        *Pointer<uint32_t>(frame + 0x1c0) = 0;
        *Pointer<uint32_t>(frame + 0x1c4) = 0;
        *Pointer<uint32_t>(frame + 0x1c8) = 0;
        callAt<void>(OP_NornMapObj3[1].vtable->setRotationVec, int(0x1e2b7c0), int(frame + 0x1c0));
        int loadMDSFile23 = LoadMDSFile2(GetPackFile2(w.readBuffer, 0x1ddf0b8 /* "b0302.mds" */, 0), MapDataBuffer, 2, 0, 0);
        CMapObject_Initialize(OP_NornMapObj3 + 2);
        CObjectFrame_SetFrame(OP_NornMapObj3 + 2, loadMDSFile23, 0);
        OP_NornMapObj3[2].index = 0;
        OP_NornMapObj3[2].category = 0;
        for (int i = 0; i < 3; i++)
            *Pointer<uint32_t>(opCInitProcess3Frame.address + (4 * i + 464)) = *Pointer<uint32_t>(4 * i + 0x2a1b7c);
        callAt<void>(OP_NornMapObj3[2].vtable->setPositionVec, int(0x1e2b8b0), int(frame + 0x1d0), 0);
        for (int i = 0; i < 3; i++)
            *Pointer<uint32_t>(opCInitProcess3Frame.address + (4 * i + 480)) = *Pointer<uint32_t>(4 * i + 0x2a1b88);
        callAt<void>(OP_NornMapObj3[2].vtable->setRotationVec, int(0x1e2b8b0), int(frame + 0x1e0));
        int loadMDSFile24 = LoadMDSFile2(GetPackFile2(w.readBuffer, 0x1ddf0c8 /* "tukikage.mds" */, 0), MapDataBuffer, 2, 0, 0);
        CMapObject_Initialize(OP_NornMapObj3 + 3);
        CObjectFrame_SetFrame(OP_NornMapObj3 + 3, loadMDSFile24, 0);
        OP_NornMapObj3[3].index = 0;
        OP_NornMapObj3[3].category = 0;
        *Pointer<uint32_t>(frame + 0x1f0) = 0;
        *Pointer<uint32_t>(frame + 0x1f4) = 0;
        *Pointer<uint32_t>(frame + 0x1f8) = 0;
        callAt<void>(OP_NornMapObj3[3].vtable->setPositionVec, int(0x1e2b9a0), int(frame + 0x1f0), 0);
        *Pointer<uint32_t>(frame + 0x200) = 0;
        *Pointer<uint32_t>(frame + 0x204) = 0;
        *Pointer<uint32_t>(frame + 0x208) = 0;
        callAt<void>(OP_NornMapObj3[3].vtable->setRotationVec, int(0x1e2b9a0), int(frame + 0x200));
        CSound_SetReverb(CSnd, 0, 4, 50);
        CSound_SetReverb(CSnd, 1, 4, 5);
        CSound_LoadSoundFileFromPack(CSnd, 0x1ddf0d8 /* "o03b.txt" */, w.readBuffer);
        CSound_SetVol(CSnd, 15, 256);
        CSound_SetVol(CSnd, 14, 256);
        CSound_SetVol(CSnd, 13, 256);
        CSound_SetVol(CSnd, 12, 256);
        w.opCCuePlayed = 0;
        w.opCSoundFrame = 0;
        opScript().initAct = 0;
    }

    // void OpA_MotionProcess(): scene A's motion. The render info's depth by the kind (0x1DE1B00: 18.0, 16.0,
    // 10.0 or 6.0); at kinds 14..18 and 44 (the latter once the cloud is up: world.h: titleCloudUp, below kind 56
    // of the dancer's frame for 18) the camera's reference shaken by rand % n / 10 (world.h: opAShake: 3, 10, 15
    // or 5); the object animations played; six characters' pending motions switched in (as scene C's, the speed
    // of 1.0 restarting a changed motion from its start frame); the motions loaded (0x1DE1C68); eight
    // characters on (0x1DE1B30, 0x1DE1B40) stood at their named parts (0x1DD66A0) of the dancer's model and turned
    // by atan2 (6: + 0.0 through double; 5 limited to -pi..pi); the third at kind 36 lifted (world.h: opALift:
    // 1.5 between frames 345 and 350, then down by gp - 0x7F80 to 0); then the dancers moved and the 23
    // characters' pending loads (0x1DE1B58) made.
    DC_OVERLAY_FUNCTION(title, 0x1db6bf0, "OpA_MotionProcess__Fv", void, OpA_MotionProcess, ())
    {
        Frame<0xf0> frame;
        World &w = world();
        // MGSetRenderInfo(the far clip, depth, 65535): depthFirst as the original orders the loads.
        // The reference's coordinate at += rand (r[2]) % the shake / 10.0; a zero shake breaks (break 7) at pc.
        // r[4] = the character r[16] (0x1DEFEE0 + 0x11B0 each), r[3] its offset.
        // r[reg] = 52 x r[i] through r[tmp] (as the original's shifts and adds).
        int step2 = opScript().step;
        if (step2 == 48)
            MGSetRenderInfo(mgRenderInfo().projScaleX, 18.0f, Float(65535));
        else if (step2 == 42)
            MGSetRenderInfo(mgRenderInfo().projScaleX, 18.0f, Float(65535));
        else if (step2 == 41)
            MGSetRenderInfo(mgRenderInfo().projScaleX, 18.0f, Float(65535));
        else if (step2 == 40)
            MGSetRenderInfo(mgRenderInfo().projScaleX, 18.0f, Float(65535));
        else if (step2 != 39 && step2)
        {
            if (step2 == 37)
                MGSetRenderInfo(mgRenderInfo().projScaleX, 10.0f, Float(65535));
            else if (step2 == 15)
                MGSetRenderInfo(mgRenderInfo().projScaleX, 10.0f, Float(65535));
            else if (step2 == 3)
                MGSetRenderInfo(mgRenderInfo().projScaleX, 10.0f, Float(65535));
            else if (step2 == 2)
                MGSetRenderInfo(mgRenderInfo().projScaleX, 10.0f, Float(65535));
            else
                MGSetRenderInfo(mgRenderInfo().projScaleX, 6.0f, Float(65535));
        }
        else
            MGSetRenderInfo(mgRenderInfo().projScaleX, 16.0f, Float(65535));
        int n = 0;
        int step3 = opScript().step;
        if (step3 == 44)
        {
            if (w.titleCloudUp == 1)
            {
                n = 1;
                w.opAShake = 5;
            }
        }
        else if (step3 == 18)
        {
            if (Cam[w.opDancerScene].motionFrame < 56.0f)
            {
                n = 1;
                w.opAShake = 15;
            }
        }
        else if (step3 == 17)
        {
            n = 1;
            w.opAShake = 10;
        }
        else if (step3 == 16)
        {
            n = 1;
            w.opAShake = 10;
        }
        else if (step3 == 14)
        {
            n = 1;
            w.opAShake = 10;
        }
        else if (step3 == 15)
        {
            n = 1;
            w.opAShake = 3;
        }
        if (n)
        {
            CCamera_GetRef(OP_MainCamera, frame + 0x40);
            int rand2 = rand();
            *Pointer<uint32_t>(frame + 0x40) = (asFloat(*Pointer<uint32_t>(frame + 0x40)) + Float(rand2 % w.opAShake) / 10.0f).bits;
            int rand3 = rand();
            *Pointer<uint32_t>(frame + 0x44) = (asFloat(*Pointer<uint32_t>(frame + 0x44)) + Float(rand3 % w.opAShake) / 10.0f).bits;
            int rand4 = rand();
            *Pointer<uint32_t>(frame + 0x48) = (asFloat(*Pointer<uint32_t>(frame + 0x48)) + Float(rand4 % w.opAShake) / 10.0f).bits;
            CCamera_SetRef(OP_MainCamera, frame + 0x40);
        }
        for (int i = 0; turn(i < w.opObjAnimeCount); i++)
            ObjAnimePlay(OP_AnimeSeq + i);
        for (int i = 0; turn(i < 6); i++)
        {
            if (g_CScript->actors[i].on)
            {
                int nextMotion = g_CScript->actors[i].nextMotion;
                if (nextMotion != -1)
                {
                    int n2 = 1;
                    if (Chara_3[i].motionFrame <= Float(Chara_3[i].keyData->motions[int(g_CScript->actors[i].motion)].endFrame - 1))
                        n2 = 0;
                    if (n2)
                    {
                        g_CScript->actors[i].motion = nextMotion;
                        g_CScript->actors[i].nextMotion = -1;
                    }
                }
                Float motionSpeed = g_CScript->actors[i].motionSpeed;
                Chara_3[i].motionSpeed = motionSpeed;
                if (1.0f == motionSpeed)
                {
                    int n2 = g_CScript->actors[i].motion;
                    if (n2 == Chara_3[i].motionNo)
                    {
                        Chara_3[i].motionNo = n2;
                        Chara_3[i].motionFlags = 0;
                        Chara_3[i].motionOverride = -1.0f;
                    }
                    else
                    {
                        Chara_3[i].motionFrame = Float(Chara_3[i].keyData->motions[n2].startFrame);
                        Chara_3[i].motionNo = n2;
                        Chara_3[i].motionFlags = 4;
                        Chara_3[i].motionOverride = -1.0f;
                    }
                }
                else
                {
                    Chara_3[i].motionNo = g_CScript->actors[i].motion;
                    Chara_3[i].motionFlags = 0;
                    Chara_3[i].motionOverride = -1.0f;
                }
            }
        }
        if (opScript().actors[6].on)
            LoadMotionData();
        int i = 0x1dd66a0;
        int i2 = frame + 0x50;
        int i3 = 5;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            i += 16;
            i3--;
            *Pointer<Quad>(i2) = quad;
            i2 += 16;
        } while (turn(i3 > 0));
        Float f2 = asFloat(*Pointer<uint32_t>(i + 8));
        *Pointer<uint64_t>(i2) = *Pointer<uint64_t>(i);
        *Pointer<uint32_t>(i2 + 8) = f2.bits;
        int n2;
        Float f3;
        Float f4;
        for (int i4 = 0; turn(i4 < 8); i4++)
        {
            if (g_CScript->actors[i4].on && g_CScript->actors[i4].onDancer)
            {
                int frame2 = CFrame_SearchFrame(Cam[w.opDancerScene].rootFrame, *Pointer<uint32_t>(i4 * 4 + (frame + 0) + 80));
                if (frame2)
                {
                    CFrame_GetLWMatrix(frame2, frame + 0xb0);
                    if (i4 == 6)
                    {
                        uint64_t fptodp2 = fptodp(atan2f(asFloat(*Pointer<uint32_t>(frame + 0xd0)), asFloat(*Pointer<uint32_t>(frame + 0xd8))));
                        CCharacter_SetRotation3(Chara_3 + i4, 0.0f, dptofp(dpadd(0x400921fb54442d18, fptodp2)), 0.0f);
                    }
                    else
                    {
                        if (i4 == 5)
                        {
                            Float atan2f2 = atan2f(-asFloat(*Pointer<uint32_t>(frame + 0xd4)), asFloat(*Pointer<uint32_t>(frame + 0xd8)));
                            if (atan2f2 > 3.14f)
                                atan2f2 -= 6.28f;
                            if (atan2f2 < -3.14f)
                                atan2f2 += 6.28f;
                            Float atan2f3 = atan2f(asFloat(*Pointer<uint32_t>(frame + 0xd0)), asFloat(*Pointer<uint32_t>(frame + 0xd8)));
                            n2 = (Chara_3 + i4).address;
                            f3 = atan2f2;
                            f4 = atan2f3;
                        }
                        else
                        {
                            Float atan2f2 = atan2f(asFloat(*Pointer<uint32_t>(frame + 0xd0)), asFloat(*Pointer<uint32_t>(frame + 0xd8)));
                            n2 = (Chara_3 + i4).address;
                            f3 = 0.0f;
                            f4 = atan2f2;
                        }
                        CCharacter_SetRotation3(n2, f3, f4, 0.0f);
                    }
                    if (i4 == 2 && opScript().step == 36)
                    {
                        Float motionFrame = Chara_3[i4].motionFrame;
                        if (motionFrame > Float(345) && motionFrame < 350.0f)
                            w.opALift = 1.5f;
                        else if (motionFrame < 350.0f)
                            w.opALift = 0.0f;
                        else
                        {
                            Float opALift = w.opALift;
                            if (opALift > 0.0f)
                                w.opALift = opALift - 0.1f;
                        }
                        CCharacter_SetPosition3(Chara_3 + i4, asFloat(*Pointer<uint32_t>(frame + 0xe0)), asFloat(*Pointer<uint32_t>(frame + 0xe4)) - w.opALift, asFloat(*Pointer<uint32_t>(frame + 0xe8)));
                    }
                    else
                        CCharacter_SetPosition3(Chara_3 + i4, asFloat(*Pointer<uint32_t>(frame + 0xe0)), asFloat(*Pointer<uint32_t>(frame + 0xe4)), asFloat(*Pointer<uint32_t>(frame + 0xe8)));
                }
            }
        }
        if (opScript().actors[6].on)
            MoveDancers();
        for (int i4 = 0; turn(i4 < 23); i4++)
        {
            int loadPack = g_CScript->actors[i4].loadPack;
            if (loadPack != -1)
                LoadCharaData(loadPack, i4);
        }
    }

    // void OpC_InitProcess5(): scene C's fifth set-up, once the background read is done: texture blocks 13, 17
    // and 0 dropped and the buffer cleaned; the textures (0x1DD7E70's table, then four files of block 17, two of 3
    // and one of 14) loaded from the pack (readBuffer); the map (MapLoad2); six cloth characters (0x1DFC170,
    // 0x1DF9E10, 0x1DFE4D0, 0x1E03D40, 0x1DF1090, 0x1DF33F0) loaded, framed and clothed (10.0 / 5.0, 0.5 / 1.0),
    // the first's wind 0x1E2AC90; the object animations (0x1E2AB70, 0x1E2AC00, five at 0x1E2ACF0, 0x1E2B170) set
    // up with their names and frames; the effect buffer allocated (0x3200 bytes: world.h: opCEffectBuffer) for
    // the effect group (gp - 0x6618, 50) and cleared; 0x1DE1B20 cleared.
    DC_OVERLAY_FUNCTION(title, 0x1dbdcf0, "OpC_InitProcess5__Fv", void, OpC_InitProcess5, ())
    {
        Frame<0x370> frame;
        Pointer<OpCInitProcess5Frame> opCInitProcess5Frame(frame + 0x0);
        World &w = world();
        do
        {
        } while (turn(ReadBGSync()));
        CTextureManager_DeleteTextureBlock(TexManager, 13);
        CTextureManager_DeleteTextureBlock(TexManager, 17);
        CTextureManager_DeleteTextureBlock(TexManager, 0);
        CTextureManager_CleanUpBuffer(TexManager);
        int i = 0x1dd7e70;
        int i2 = frame + 0x70;
        int i3 = 11;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            i += 16;
            i3--;
            *Pointer<Quad>(i2) = quad;
            i2 += 16;
        } while (turn(i3 > 0));
        *Pointer<uint32_t>(i2) = *Pointer<uint32_t>(i);
        opCInitProcess5Frame->textures[1].name = GetPackFile2(w.readBuffer, 0x1dded08 /* "fire.img" */, 0);
        opCInitProcess5Frame->textures[1].slot = 0;
        opCInitProcess5Frame->textures[1].value = 0;
        opCInitProcess5Frame->textures[2].name = 0;
        CTextureManager_LoadTextureBlock2(TexManager, 0, frame + 0x70);
        *Pointer<uint32_t>(frame + 0x70) = GetPackFile2(w.readBuffer, 0x1ddf108 /* "smoke.img" */, 0);
        opCInitProcess5Frame->textures[0].slot = 17;
        opCInitProcess5Frame->textures[0].value = 0;
        opCInitProcess5Frame->textures[1].name = GetPackFile2(w.readBuffer, 0x1ddf068 /* "beem.img" */, 0);
        opCInitProcess5Frame->textures[1].slot = 17;
        opCInitProcess5Frame->textures[1].value = 0;
        opCInitProcess5Frame->textures[2].name = GetPackFile2(w.readBuffer, 0x1ddf0e8 /* "bakuhatu.img" */, 0);
        *Pointer<uint32_t>(frame + 0x8c) = 17;
        *Pointer<uint32_t>(frame + 0x90) = 0;
        *Pointer<uint32_t>(frame + 0x94) = GetPackFile2(w.readBuffer, 0x1ddf0f8 /* "sunakemuri.img" */, 0);
        *Pointer<uint32_t>(frame + 0x98) = 17;
        *Pointer<uint32_t>(frame + 0x9c) = 0;
        *Pointer<uint32_t>(frame + 0xa0) = 0;
        CTextureManager_LoadTextureBlock2(TexManager, 17, frame + 0x70);
        opCharaDataBuffer(g_machine.ram, 6).used = 0;
        MapLoad2();
        CCharacter_LoadPackData(AddressOf(MainMonstorUnit, baseModels[1].charas[0].motionKeyStart[4]), w.readBuffer, 0x1ddeee8 /* "04c01d.cfg" */, CharaDataBuffer, 0);
        CFrameAttr_construct(frame + 0x130);
        *Pointer<uint8_t>(frame + 0x138) = 0;
        CFrame_SetAttr(*Pointer<uint32_t>(0x1dfc22c), frame + 0x130, 1, 4);
        opChara(g_machine.ram, 11).motionFrame = 10.0f;
        opChara(g_machine.ram, 11).motionSpeed = 0.05f;
        opChara(g_machine.ram, 11).stepMotion = 0;
        opChara(g_machine.ram, 11).lastMotion = 0;
        opChara(g_machine.ram, 11).clothWind = Wind_2.address;
        *Pointer<uint32_t>(frame + 0x70) = GetPackFile2(w.readBuffer, 0x1ddf118 /* "p09a01.img" */, 0);
        opCInitProcess5Frame->textures[0].slot = 3;
        opCInitProcess5Frame->textures[0].value = 0;
        opCInitProcess5Frame->textures[1].name = GetPackFile2(w.readBuffer, 0x1ddf128 /* "p09a01an.img" */, 0);
        opCInitProcess5Frame->textures[1].slot = 3;
        opCInitProcess5Frame->textures[1].value = 0;
        opCInitProcess5Frame->textures[2].name = 0;
        CTextureManager_LoadTextureBlock2(TexManager, 3, frame + 0x70);
        CCharacter_LoadPackData(AddressOf(MainMonstorUnit, baseModels[0].charas[1].motionKeyStart[4]), w.readBuffer, 0x1ddf138 /* "04p09a.cfg" */, CharaDataBuffer + 6, 0);
        CFrameAttr_construct(frame + 0x190);
        *Pointer<uint8_t>(frame + 0x198) = 0;
        CFrame_SetAttr(*Pointer<uint32_t>(0x1df9ecc), frame + 0x190, 1, 4);
        *Pointer<uint32_t>(0x1dfa100) = 0x40a00000;
        *Pointer<uint32_t>(0x1dfa108) = 0x3f800000;
        *Pointer<uint32_t>(0x1dfa114) = 0;
        *Pointer<uint32_t>(0x1dfa118) = 0;
        *Pointer<uint32_t>(frame + 0x70) = GetPackFile2(w.readBuffer, 0x1ddee88 /* "p08a01.img" */, 0);
        opCInitProcess5Frame->textures[0].slot = 14;
        opCInitProcess5Frame->textures[0].value = 0;
        opCInitProcess5Frame->textures[1].name = 0;
        CTextureManager_LoadTextureBlock2(TexManager, 14, frame + 0x70);
        CCharacter_LoadPackData(AddressOf(MainMonstorUnit, baseModels[1].charas[2].motionKeyStart[4]), w.readBuffer, 0x1ddef28 /* "04p08a.cfg" */, CharaDataBuffer + 6, 0);
        CFrameAttr_construct(frame + 0x1f0);
        *Pointer<uint8_t>(frame + 0x1f8) = 0;
        CFrame_SetAttr(*Pointer<uint32_t>(0x1dfe58c), frame + 0x1f0, 1, 4);
        *Pointer<uint32_t>(0x1dfe7c0) = 0x40a00000;
        *Pointer<uint32_t>(0x1dfe7c8) = 0x3f800000;
        *Pointer<uint32_t>(0x1dfe7d4) = 0;
        *Pointer<uint32_t>(0x1dfe7d8) = 0;
        CCharacter_LoadPackData(AddressOf(MainMonstorUnit, baseModels[3].charas[1].motionKeyStart[4]), w.readBuffer, 0x1ddef08 /* "04p02a.cfg" */, CharaDataBuffer + 6, 0);
        CFrameAttr_construct(frame + 0x250);
        *Pointer<uint8_t>(frame + 0x258) = 0;
        CFrame_SetAttr(*Pointer<uint32_t>(0x1e03dfc), frame + 0x250, 1, 4);
        *Pointer<uint32_t>(0x1e04030) = 0x41200000;
        *Pointer<uint32_t>(0x1e04038) = 0x3f000000;
        *Pointer<uint32_t>(0x1e04044) = 0;
        *Pointer<uint32_t>(0x1e04048) = 0;
        CCharacter_LoadPackData(Chara_3 + 1, w.readBuffer, 0x1ddf078 /* "04c08a.cfg" */, CharaDataBuffer + 6, 0);
        CFrameAttr_construct(frame + 0x2b0);
        *Pointer<uint8_t>(frame + 0x2b8) = 0;
        CFrame_SetAttr(Chara_3[1].rootFrame, frame + 0x2b0, 1, 4);
        Chara_3[1].motionFrame = 10.0f;
        Chara_3[1].motionSpeed = 0.5f;
        Chara_3[1].stepMotion = 0;
        Chara_3[1].lastMotion = 0;
        CCharacter_LoadPackData(Chara_3 + 3, w.readBuffer, 0x1ddf088 /* "04c09a.cfg" */, CharaDataBuffer + 6, 0);
        CFrameAttr_construct(frame + 0x310);
        *Pointer<uint8_t>(frame + 0x318) = 0;
        CFrame_SetAttr(Chara_3[3].rootFrame, frame + 0x310, 1, 4);
        DngEventMan->events[0].element = 0x41200000;
        DngEventMan->events[0].word38 = 0x3f000000;
        *Pointer<uint32_t>(0x1df36f4) = 0;
        *Pointer<uint32_t>(0x1df36f8) = 0;
        OBJ_ANIME_SEQ_Initialize(Fuusya_2);
        Fuusya_2->type = 0;
        Fuusya_2->mode = 0;
        Fuusya_2->start[2] = 0.0f;
        Fuusya_2->start[1] = 0.0f;
        Fuusya_2->start[0] = 0.0f;
        Fuusya_2->end[2] = 0.0f;
        Fuusya_2->end[1] = 0.0f;
        Fuusya_2->end[0] = 0.0f;
        Fuusya_2->speed[1] = 0.0f;
        Fuusya_2->speed[0] = 0.0f;
        Fuusya_2->speed[2] = -0.5f;
        strcpy(Fuusya_2.address, 0x1ddef50 /* "hane" */);
        InitObjAnime(w.opMapModels[0], Fuusya_2);
        OBJ_ANIME_SEQ_Initialize(Fuusya_2 + 1);
        Fuusya_2[1].type = 0;
        Fuusya_2[1].mode = 3;
        Fuusya_2[1].start[2] = 0.0f;
        Fuusya_2[1].start[1] = 0.0f;
        Fuusya_2[1].start[0] = 0.0f;
        Fuusya_2[1].end[0] = 0.0f;
        Fuusya_2[1].end[1] = 0.0f;
        Fuusya_2[1].end[2] = -90.0f;
        Fuusya_2[1].speed[0] = 0.0f;
        Fuusya_2[1].speed[1] = 0.0f;
        Fuusya_2[1].speed[2] = -0.048f;
        strcpy(0x1e2ac00, 0x1ddf148 /* "obj1" */);
        InitObjAnime(w.opMapModels[1], Fuusya_2 + 1);
        for (int i4 = 0; turn(i4 < 5); i4++)
        {
            int n = (Taimatsu_2 + i4).address;
            OBJ_ANIME_SEQ_Initialize(n);
            Taimatsu_2[i4].type = 3;
            Taimatsu_2[i4].mode = 4;
            Taimatsu_2[i4].start[2] = 80.0f;
            Taimatsu_2[i4].start[1] = 80.0f;
            Taimatsu_2[i4].start[0] = 80.0f;
            Taimatsu_2[i4].end[2] = 128.0f;
            Taimatsu_2[i4].end[1] = 128.0f;
            Taimatsu_2[i4].end[0] = 128.0f;
            strcpy(n, 0x1ddef58 /* "effect" */);
            InitObjAnime(TaimatsuFrame_2->frames[i4], n);
        }
        OBJ_ANIME_SEQ_Initialize(Taimatsu_2 + 8);
        Taimatsu_2[8].type = 3;
        Taimatsu_2[8].mode = 4;
        Taimatsu_2[8].start[0] = 110.0f;
        Taimatsu_2[8].start[2] = 120.0f;
        Taimatsu_2[8].start[1] = 120.0f;
        Taimatsu_2[8].end[0] = 128.0f;
        Taimatsu_2[8].end[2] = 125.0f;
        Taimatsu_2[8].end[1] = 125.0f;
        strcpy(0x1e2b170, 0x1ddef60 /* "hikari" */);
        InitObjAnime(taimatsuFrames().frames[8], Taimatsu_2 + 8);
        w.opCEffectBuffer = CDataAlloc2_1_Alloc(CharaDataBuffer, 12800);
        CEffectGroup_Initialize(Smoke_2, w.opCEffectBuffer, 50);
        CEffectGroup_Clear(Smoke_2);
        opScript().initAct = 0;
    }
    DC_OVERLAY_WAITS(title, 0x1dbdcf0);

    // void OpD_InitProcess(): scene D's set-up. The background read waited out (ReadBGSync), the 17 texture blocks
    // deleted and the buffer cleaned; 9 texture entries (0x1DDAD60) with 7 of their files from the pack (readBuffer)
    // loaded together, then two more blocks (1 and 2) of one file each; the sky's model (LoadMDSFile, 0x1DEFEB0's
    // allocator) set into its map object (0x1E1F6B0: two words cleared, no position, no rotation); the ground's model
    // (0x1E2D2B0, its three copies and four words); the scene's script (OPAnalyz) and models; four characters
    // (0x1DF8C60, 0x1DFC170, 0x1E07250, 0x1E2D2E0) loaded from their packs with their frames' attribute 4 and their
    // motion words (60, 75 (two words 1), 1.0, 1.0); the reverbs, the sound file and four volumes set; 11 more
    // texture entries (0x1DDADD0) loaded; 20 ripple words (0x1E2E5D0: -i; 0x1E2E620: 128 - i x gp - 0x7C4C) and
    // 128.0 at 0x1E2E66C; the sky's ambient (world.h: opDAmbient) and 0x1DE1B20 cleared.
    DC_OVERLAY_FUNCTION(title, 0x1dc4180, "OpD_InitProcess__Fv", void, OpD_InitProcess, ())
    {
        Frame<0x2c0> frame;
        Pointer<OpDInitProcessFrame> opDInitProcessFrame(frame + 0x0);
        Pointer<FrameAttributes> frameAttributes(frame + 0xc0);
        Pointer<FrameAttributes> frameAttributes2(frame + 0x120);
        Pointer<FrameAttributes> frameAttributes3(frame + 0x180);
        World &w = world();
        static constexpr int kFiles0[] = {0x1ddfb38, 0x1ddfb48, 0x1ddfb58, 0x1ddfb68, 0x1ddfb78, 0x1ddfb88,
            0x1ddfb98};
        static constexpr int kFiles1[] = {92, 104, 116, 128, 140, 152, 164};
        uint32_t n = 0;
        // GetPackFile(the load buffer, name, 0).
        // CCharacter::LoadPackData(chara, the load buffer, name, the allocator).
        // CSound::SetVol(the sound, n, 0x100).
        do
        {
        } while (turn(ReadBGSync()));
        int i;
        for (i = 0; turn(i < 17); i++)
            CTextureManager_DeleteTextureBlock(TexManager, i);
        CTextureManager_CleanUpBuffer(TexManager);
        int i2 = 0x1ddad60;
        int i3 = frame + 0x50;
        int i4 = 3;
        do
        {
            Quad quad = *Pointer<Quad>(i2);
            Quad quad2 = *Pointer<Quad>(i2 + 16);
            i2 += 32;
            i4--;
            *Pointer<Quad>(i3) = quad;
            *Pointer<Quad>(i3 + 16) = quad2;
            i3 += 32;
        } while (turn(i4 > 0));
        Float f2 = asFloat(*Pointer<uint32_t>(i2 + 8));
        *Pointer<uint64_t>(i3) = *Pointer<uint64_t>(i2);
        *Pointer<uint32_t>(i3 + 8) = f2.bits;
        int n2 = 0;
        do
        {
            int packFile2 = GetPackFile2(w.readBuffer, kFiles0[int(n)], 0);
            if (!n)
                i = frame + 0x5c;
            else if (n == 1)
                n2 = frame + 0x68;
            *Pointer<uint32_t>(opDInitProcessFrame.address + kFiles1[int(n)]) = packFile2;
            n++;
        } while (n < 7);
        CTextureManager_LoadTextureBlock2(TexManager, -1, frame + 0x50);
        *Pointer<uint32_t>(frame + 0x50) = GetPackFile2(w.readBuffer, 0x1ddfba8 /* "c01d01.img" */, 0);
        opDInitProcessFrame->textures[0].slot = 1;
        opDInitProcessFrame->textures[0].value = 0;
        Member(OpDInitProcessFrame, textures[1].name, uint32_t(i)) = GetPackFile2(w.readBuffer, 0x1ddfbb8 /* "c01d01an.img" */, 0);
        *Pointer<uint32_t>(frame + 0x60) = 1;
        *Pointer<uint32_t>(frame + 0x64) = 0;
        Member(OpDInitProcessFrame, textures[2].name, uint32_t(n2)) = 0;
        CTextureManager_LoadTextureBlock2(TexManager, 1, frame + 0x50);
        *Pointer<uint32_t>(frame + 0x50) = GetPackFile2(w.readBuffer, 0x1ddfbc8 /* "c03c01.img" */, 0);
        opDInitProcessFrame->textures[0].slot = 2;
        opDInitProcessFrame->textures[0].value = 0;
        Member(OpDInitProcessFrame, textures[1].name, uint32_t(i)) = 0;
        CTextureManager_LoadTextureBlock2(TexManager, 2, frame + 0x50);
        MapDataBuffer->used = 0;
        int loadMDSFile2 = LoadMDSFile2(GetPackFile2(w.readBuffer, 0x1ddfbd8 /* "b0401.mds" */, 0), MapDataBuffer, 2, 0, 0);
        CMapObject_Initialize(OP_NornMapObj);
        CObjectFrame_SetFrame(OP_NornMapObj, loadMDSFile2, 0);
        opMapObjects(g_machine.ram, 0).index = 0;
        opMapObjects(g_machine.ram, 0).category = 0;
        *Pointer<uint32_t>(frame + 0x2a0) = 0;
        *Pointer<uint32_t>(frame + 0x2a4) = 0;
        *Pointer<uint32_t>(frame + 0x2a8) = 0;
        callAt<void>(OP_NornMapObj->vtable->setPositionVec, int(OP_NornMapObj.address), int(frame + 0x2a0), 0);
        *Pointer<uint32_t>(frame + 0x2b0) = 0;
        *Pointer<uint32_t>(frame + 0x2b4) = 0;
        *Pointer<uint32_t>(frame + 0x2b8) = 0;
        callAt<void>(OP_NornMapObj->vtable->setRotationVec, int(OP_NornMapObj.address), int(frame + 0x2b0));
        *Hamon = LoadMDSFile2(GetPackFile2(w.readBuffer, 0x1ddfbe8 /* "b0402.mds" */, 0), CharaDataBuffer + 6, 2, 0, 0);
        int n3 = *Hamon;
        Hamon[3] = n3;
        Hamon[2] = n3;
        Hamon[1] = n3;
        *HScale = 0;
        HScale[1] = 0xbf4ccccd;
        HScale[2] = 0xbfcccccd;
        HScale[3] = 0xc019999a;
        HScale[4] = 0xc04ccccd;
        w.opObjCount = 0;
        OPAnalyz(0x1ddfc00 /* "opdat/seirei.cfg" */);
        OPMdsLoad();
        CharaDataBuffer[6].used = 0;
        CCharacter_LoadPackData(AddressOf(MainMonstorUnit, baseModels[0].charas[0].motionKeyStart[4]), w.readBuffer, 0x1ddfc18 /* "05c01d.cfg" */, CharaDataBuffer + 6, 0);
        CFrameAttr_construct(frameAttributes);
        frameAttributes->scissor = 0;
        CFrame_SetAttr(*Pointer<uint32_t>(0x1df8d1c), frameAttributes, 1, 4);
        opChara(g_machine.ram, 8).motionFrame = 60.0f;
        opChara(g_machine.ram, 8).motionSpeed = 0.05f;
        opChara(g_machine.ram, 8).stepMotion = 0;
        opChara(g_machine.ram, 8).lastMotion = 0;
        opCharaTex().texSlot[8] = 1;
        CCharacter_LoadPackData(AddressOf(MainMonstorUnit, baseModels[1].charas[0].motionKeyStart[4]), w.readBuffer, 0x1ddfc28 /* "05c01e.cfg" */, CharaDataBuffer + 6, 0);
        frameAttributes->scissor = 0;
        CFrame_SetAttr(*Pointer<uint32_t>(0x1dfc22c), frameAttributes, 1, 4);
        opChara(g_machine.ram, 11).motionFrame = 75.0f;
        opChara(g_machine.ram, 11).motionSpeed = 0.05f;
        opChara(g_machine.ram, 11).stepMotion = 1;
        opChara(g_machine.ram, 11).lastMotion = 1;
        opCharaTex().texSlot[11] = 1;
        CCharacter_LoadPackData(AddressOf(MainMonstorUnit, baseModels[4].charas[1].motionKeyStart[4]), w.readBuffer, 0x1ddfc38 /* "05c03c.cfg" */, CharaDataBuffer + 6, 0);
        CFrameAttr_construct(frameAttributes2);
        frameAttributes2->scissor = 0;
        CFrame_SetAttr(*Pointer<uint32_t>(0x1e0730c), frameAttributes2, 1, 4);
        opChara(g_machine.ram, 21).motionFrame = 1.0f;
        opChara(g_machine.ram, 21).motionSpeed = 0.05f;
        opChara(g_machine.ram, 21).stepMotion = 0;
        opChara(g_machine.ram, 21).lastMotion = 0;
        opCharaTex().texSlot[21] = 2;
        CCharacter_LoadPackData(Effect, w.readBuffer, 0x1ddfc48 /* "atrpeff1.cfg" */, CharaDataBuffer + 6, 0);
        CFrameAttr_construct(frameAttributes3);
        frameAttributes3->scissor = 0;
        CFrame_SetAttr(Effect->rootFrame, frameAttributes3, 1, 4);
        Effect->motionFrame = 1.0f;
        Effect->motionSpeed = 1.0f;
        Effect->stepMotion = 0;
        Effect->lastMotion = 0;
        CSound_SetReverb(CSnd, 0, 4, 50);
        CSound_SetReverb(CSnd, 1, 2, 5);
        CSound_LoadSoundFileFromPack(CSnd, 0x1ddfc58 /* "o04a.txt" */, w.readBuffer);
        CSound_SetVol(CSnd, 15, 256);
        CSound_SetVol(CSnd, 14, 256);
        CSound_SetVol(CSnd, 13, 256);
        CSound_SetVol(CSnd, 12, 256);
        int i5 = 0x1ddadd0;
        int i6 = frame + 0x1e0;
        int i7 = 11;
        do
        {
            Quad quad = *Pointer<Quad>(i5);
            i5 += 16;
            i7--;
            *Pointer<Quad>(i6) = quad;
            i6 += 16;
        } while (turn(i7 > 0));
        *Pointer<uint32_t>(i6) = *Pointer<uint32_t>(i5);
        CTextureManager_LoadTextureBlock3(TexManager, -1, frame + 0x1e0, w.readBuffer);
        int i8 = 0;
        for (;;)
        {
            if (i8 >= 20)
            {
                g_SeireiKing->ripple128 = 128.0f;
                w.opDAmbient = 0;
                g_CScript->initAct = 0;
                return;
            }
            loopTurned();
            *Pointer<uint32_t>(AddressOf(g_SeireiKing, gap000[i8 * 4 + 320]).address) = 0 - i8;
            *Pointer<uint32_t>(AddressOf(g_SeireiKing, gap000[i8 * 4 + 400]).address) = (128.0f - 6.4f * Float(i8)).bits;
            i8++;
        }
    }

    // void OpA_DrawProcess(): scene A's frame drawn. The characters' lights and motions (FaceChange, the shadows of
    // Shisai and Shogun), the fog: at step 0x2C (0x1DE1B00) the fog waits 700 frames (opAFogWait) then thickens; at
    // step 0x11 the light (opALight) and fog (opAFog) rise by 0.5 to 128 once 180 frames passed (opALightWait), else
    // they reset; at step 0x2C the shade (opAShade, 127) falls once the character's height passes 249; the two extra
    // characters run while 0x1DE1C68 is set (opAExtraFrames to 10000); the title's sprite pulses in and out
    // (opATitleScale from 1024, opATitleGrowing). The statics and their guard bytes left guest RAM (world.h: opA...).
    DC_OVERLAY_FUNCTION(title, 0x1db59d0, "OpA_DrawProcess__Fv", void, OpA_DrawProcess, ())
    {
        Frame<0xd0> frame;
        Pointer<FVector> vector(frame + 0x80);
        Pointer<IntRect> intRect(frame + 0xa0);
        Pointer<IntRect> intRect2(frame + 0xb0);
        CTextureManager_ReloadTexture(TexManager, 0, 10);
        CMap_Draw(OP_GroundMap);
        CTextureManager_ReloadTexture(TexManager, 0, 11);
        if (!world().opPause)
            setTexScroll();
        int step2 = opScript().step;
        if (step2 != 44)
        {
            if (step2 < 15 || step2 >= 39)
                CMap_Draw(OP_BuildingMap);
            opAmbient().w = 0.0f;
            world().opAFogWait = 0;
        }
        else
        {
            MGGetAmbient(frame + 0x60);
            int opAFogWait = world().opAFogWait;
            if (opAFogWait >= 701)
            {
                Float w = opAmbient().w;
                if (w < 128.0f)
                    opAmbient().w = w + 0.1f;
            }
            else
                world().opAFogWait = opAFogWait + 1;
            MGSetAmbient(ambient);
            CMap_Draw(OP_BuildingMap);
            MGSetAmbient(frame + 0x60);
        }
        for (int i = 0; turn(i < 6); i++)
        {
            if (i != 1 && g_CScript->actors[i].on)
            {
                CTextureManager_ReloadTexture(TexManager, 0, CharaTex->texSlot[i]);
                FaceChange(i);
                if (!world().opPause)
                    CCharacter_Step(Chara_3 + i);
                CCharacter_Draw(Chara_3 + i);
                if (i == 2)
                    ShisaiShadow();
                if (i == 3)
                    ShogunShadow();
            }
        }
        if (opScript().actors[1].on)
        {
            CTextureManager_ReloadTexture(TexManager, 0, opCharaTex().texSlot[1]);
            if (!world().opPause)
                CCharacter_Step(Chara_3 + 1);
            if (!world().opALightSet)
            {
                world().opALight = 0.0f;
                world().opALightSet = 1;
            }
            if (!world().opAFogSet)
            {
                world().opAFog = 0.0f;
                world().opAFogSet = 1;
            }
            if (!world().opALightWaitSet)
            {
                world().opALightWait = 0;
                world().opALightWaitSet = 1;
            }
            if (opScript().step == 17)
            {
                for (int i = 0; turn(i < 3); i++)
                {
                    Float opALight = world().opALight;
                    if (Member(TitleLightSet, colours[0].x, (lightcolor + i * 4).address) > opALight)
                        lcolor[i].x = opALight;
                    if (Member(TitleLightSet, colours[0].y, uint32_t((lightcolor + (i * 4 + 1)).address)) > opALight)
                        lcolor[i].y = opALight;
                    if (Member(TitleLightSet, colours[0].z, uint32_t((lightcolor + (i * 4 + 2)).address)) > opALight)
                        lcolor[i].z = opALight;
                }
                int opALightWait = world().opALightWait;
                if (opALightWait >= 181)
                {
                    Float opALight = world().opALight;
                    if (opALight < 128.0f)
                        world().opALight = opALight + 0.5f;
                }
                else
                    world().opALightWait = opALightWait + 1;
                MGSetPLight(light, lcolor);
                *Pointer<Quad>(frame + 0x70) = *Pointer<Quad>(0x1dd6650);
                Float opAFog = world().opAFog;
                *Pointer<uint32_t>(frame + 0x7c) = opAFog.bits;
                if (opAFog < 128.0f)
                    world().opAFog = opAFog + 0.5f;
                MGSetAmbient(frame + 0x70);
            }
            else
            {
                world().opAFog = 0.0f;
                world().opALight = 0.0f;
                world().opALightWait = 0;
            }
            CCharacter_Draw(Chara_3 + 1);
        }
        MGSetAmbient(ambientlight);
        MGSetPLight(light, lightcolor);
        sceVu0CopyVector(vector.address, ambientlight.address);
        if (opScript().step == 44)
        {
            if (Cam[world().opDancerScene].motionFrame > 249.0f)
            {
                Float f2 = world().opAShade - 0.2f;
                world().opAShade = f2;
                if (f2 < 0.0f)
                    world().opAShade = 0.0f;
                vector->w = world().opAShade;
            }
        }
        else
            world().opAShade = 127.0f;
        if (opScript().actors[6].on && !world().opPause)
        {
            Float opAExtraFrames = world().opAExtraFrames;
            if (opAExtraFrames < 2.0f || opAExtraFrames > 480.0f)
            {
                CCharacter_Step(AddressOf(UraEventMan, events[41].frame));
                CCharacter_Step(AddressOf(UraEventMan, slots[48]));
            }
            Float f2 = world().opAExtraFrames + 1.0f;
            world().opAExtraFrames = f2;
            Float f3 = Float(10000);
            if (f2 > f3)
                world().opAExtraFrames = f3;
        }
        if (opScript().actors[6].on)
        {
            CTextureManager_ReloadTexture(TexManager, 0, opCharaTex().texSlot[6]);
            FaceChange(6);
            MGSetAmbient(vector);
            CCharacter_Draw(AddressOf(UraEventMan, events[41].frame));
            ReaderShadow();
        }
        if (opScript().actors[7].on)
        {
            CTextureManager_ReloadTexture(TexManager, 0, 6);
            CCharacter_SetPosition3(AddressOf(UraEventMan, slots[48]), opDancerPos(g_machine.ram, 0).x, opDancerPos(g_machine.ram, 0).y, opDancerPos(g_machine.ram, 0).z);
            CCharacter_SetRotation3(AddressOf(UraEventMan, slots[48]), opDancerRot(g_machine.ram, 0).x, opDancerRot(g_machine.ram, 0).y, opDancerRot(g_machine.ram, 0).z);
            MGSetAmbient(vector);
            CCharacter_Draw(AddressOf(UraEventMan, slots[48]));
            DancerShadow();
            int step3 = opScript().step;
            int n;
            if (step3 != 45)
            {
                if (step3 != 43)
                {
                    if (step3 != 39)
                    {
                        if (step3 != 10)
                        {
                            if (step3 != 9)
                            {
                                if (step3 != 8)
                                {
                                    if (step3 != 7)
                                    {
                                        if (step3 != 3)
                                        {
                                            if (step3)
                                                n = 35;
                                            else
                                                n = 28;
                                        }
                                        else
                                            n = 30;
                                    }
                                    else
                                        n = 30;
                                }
                                else
                                    n = 30;
                            }
                            else
                                n = 25;
                        }
                        else
                            n = 15;
                    }
                    else
                        n = 30;
                }
                else
                    n = 30;
            }
            else
                n = 14;
            for (int i = 1; turn(i < n); i++)
            {
                int rootFrame = opChara(g_machine.ram, 7).rootFrame.address;
                CFrame_SetPosition2(rootFrame, DancerPos[i].x, DancerPos[i].y, DancerPos[i].z);
                CFrame_SetRotation(rootFrame, DancerRot[i].x, DancerRot[i].y, DancerRot[i].z);
                MGSetAmbient(vector);
                MGDraw(rootFrame);
                DancerShadow();
            }
        }
        MGSetAmbient(ambientlight);
        CTextureManager_ReloadTexture(TexManager, GetVif1Packet(), 0);
        world().opBScene = Cam[world().opDancerScene].rootFrame.address;
        sceVu0CopyVector(frame + 0x90, world().opBScene + 544);
        if (!world().opPause)
            CFireOmni_FireStep(g_CFire);
        CFireOmni_FireCreate(g_CFire);
        for (int i = 0; turn(i < world().opObjCount); i++)
        {
            Float z = Member(FVector, z, uint32_t((OP_FirePosition + (i * 16 + 8)).address));
            Float y4 = Member(FVector, y, uint32_t((OP_FirePosition + (i * 16 + 4)).address));
            opFireC().posX = 10.0f * (OP_FirePosition + i * 16).as<FVector>()->x;
            opFireC().posY = 10.0f * y4;
            opFireC().posZ = 10.0f * z;
            opFireC().posW = 1.0f;
            CFireOmni_DrawFire(g_CFire, 1, 1, OP_MainCamera, frame + 0x90, Element(OpFires, size, (OP_FireScale + i * 4).address), 15, 15.0f);
        }
        DrawCloud();
        if (!world().opATitleScaleSet)
        {
            world().opATitleScale = Float(1024.0f).bits;
            world().opATitleScaleSet = 1;
        }
        if (!world().opATitleGrowingSet)
        {
            world().opATitleGrowing = 0;
            world().opATitleGrowingSet = 1;
        }
        if (opScript().cue == 1)
        {
            CTextureManager_ReloadTexture(TexManager, 0, 7);
            Float opATitleScale = asFloat(world().opATitleScale);
            int fptosi2 = fptosi(128.0f - opATitleScale / 4.0f);
            if (fptosi2 < 0)
                fptosi2 = 0;
            intRect2->x = 0;
            intRect2->y = 0;
            intRect2->w = 128;
            intRect2->h = 128;
            Float f2 = 128.0f + opATitleScale;
            fptosi(f2);
            fptosi(f2);
            Float f3 = opATitleScale / 2.0f;
            Float f4 = 10.0f - f3;
            fptosi(f4);
            intRect->x = fptosi(272.0f - f3);
            intRect->y = fptosi(f4);
            intRect->w = fptosi(f2);
            intRect->h = fptosi(f2);
            int vif1Packet = GetVif1Packet();
            set2DSprite3(vif1Packet, CTextureManager_GetTexture2(TexManager, 0x1ddddb0 /* "ex" */, -1), intRect, intRect2, fptosi2 & 255);
            if (!world().opATitleGrowing)
            {
                Float opATitleScale2 = asFloat(world().opATitleScale);
                Float f5 = opATitleScale2 - opATitleScale2 / 2.0f;
                world().opATitleScale = f5.bits;
                if (f5 < 2.0f)
                    world().opATitleGrowing = 1;
            }
            else
            {
                Float opATitleScale2 = asFloat(world().opATitleScale);
                Float f5 = opATitleScale2 + opATitleScale2 / 2.0f;
                world().opATitleScale = f5.bits;
                if (f5 > 16.0f)
                    world().opATitleGrowing = 0;
            }
        }
        else
        {
            world().opATitleScale = Float(1024.0f).bits;
            world().opATitleGrowing = 0;
        }
        CTextureManager_ReloadTexture(TexManager, 0, 22);
        int step3 = opScript().step;
        if (step3 != 25 && step3 != 24 && step3 != 10 && step3 != 3)
        {
            if (step3 != 47 && step3 != 45 && step3 != 43 && step3)
            {
                *Pointer<uint64_t>(frame + 0xc0) = *Pointer<uint64_t>(0x2a2250);
                DepthOfField(frame + 0xc0, 2, 40, 0);
            }
        }
        else
        {
            *Pointer<uint32_t>(frame + 0xcc) = *Pointer<uint32_t>(0x2a2248);
            DepthOfField(frame + 0xcc, 1, 56, 0);
        }
    }

    // void OPMdsLoad(): the opening's scene list (0x1E12440, 256 bytes an entry, its first float the tag) read: each
    // tag (the ids at 0x1DD5DD8.., gp - 0x75B8) sets its values: the camera, the screen, the fog and its colour, the
    // lights, the characters and objects loaded (0x125EF0 into the lists at 0x1E1A450 and 0x1E1AF40), their
    // motions, the frame tables (0x1E0E610, 0x1E0E710), the effects and the light table (0x1E1DEA0). The words it
    // alone writes left guest RAM for the native world (world.h: opMds...); most of them nothing ever reads.
    DC_OVERLAY_FUNCTION(title, 0x1db2930, "OPMdsLoad__Fv", void, OPMdsLoad, ())
    {
        Frame<0x430> frame;
        Pointer<FrameAttributes> frameAttributes(frame + 0x110);
        Pointer<FVector> vector(frame + 0x380);
        Pointer<FVector3> vector3(frame + 0x390);
        Pointer<FVector3> vector32(frame + 0x3a0);
        Pointer<FVector3> vector33(frame + 0x3b0);
        Pointer<FVector3> vector34(frame + 0x3c0);
        Pointer<FVector3> vector35(frame + 0x3d0);
        Pointer<FVector3> vector36(frame + 0x3e0);
        Pointer<FVector3> vector37(frame + 0x3f0);
        Pointer<FVector3> vector38(frame + 0x400);
        Pointer<FVector3> vector39(frame + 0x410);
        Pointer<FVector3> vector310(frame + 0x420);
        World &w = world();
        CFrameAttr_construct(frame + 0xb0);
        CFrameAttr_construct(frameAttributes);
        frameAttributes->attrFloat = 20.0f;
        frameAttributes->scissor = 1;
        frameAttributes->renderBit = 0;
        w.opMdsListA = 0;
        w.opMdsListB = 0;
        Float f2;
        Float f3;
        Float f4;
        Float f5;
        Float f6;
        Float f7;
        int loadMDSFile2 = 0;
        int n = 0;
        for (int i = 0; turn(i < int(w.opScriptArgs)); i++)
        {
            Float values = g_argValBuff_2[i].values[0];
            if (teigiAnimeSpeed().tagId == fptosi(values))
            {
                w.opMdsTagED0[0] = fptosi(g_argValBuff_2[i].values[1]);
                w.opMdsTagED0[1] = fptosi(g_argValBuff_2[i].values[2]);
            }
            if (teigiDebugFlag().tagId == fptosi(values))
                w.opMdsTagEB8 = fptosi(g_argValBuff_2[i].values[1]);
            if (teigiLevelFar().tagId == fptosi(values))
            {
                opLevelOfDetailZ().x = g_argValBuff_2[i].values[1];
                opLevelOfDetailZ().y = g_argValBuff_2[i].values[2];
                opLevelOfDetailZ().z = g_argValBuff_2[i].values[3];
                opLevelOfDetailZ().w = g_argValBuff_2[i].values[4];
            }
            if (teigiWaterParam().tagId == fptosi(values))
            {
                w.opMdsTagE70[0].bits = fptosi(g_argValBuff_2[i].values[1]);
                w.opMdsTagE70[1].bits = fptosi(g_argValBuff_2[i].values[2]);
                w.opMdsTagE70[2] = g_argValBuff_2[i].values[3];
                w.opMdsTagE70[3] = g_argValBuff_2[i].values[4];
                w.opMdsTagE70[4] = g_argValBuff_2[i].values[5];
                w.opMdsTagE70[5] = g_argValBuff_2[i].values[6];
                w.opMdsTagE70[6] = g_argValBuff_2[i].values[7];
            }
            if (teigiWaterSet().tagId == fptosi(values))
            {
                Float f8 = g_argValBuff_2[i].values[1] / 2.0f;
                Float f9 = g_argValBuff_2[i].values[2] / 2.0f;
                Float f10 = -f8;
                opWaterV1().x = f10;
                Float f11 = -f9;
                opWaterV1().z = f11;
                opWaterV2().x = f8;
                opWaterV2().z = f11;
                opWaterV3().x = f10;
                opWaterV3().z = f9;
                opWaterV4().x = f8;
                opWaterV4().z = f9;
                opWaterPos().x = g_argValBuff_2[i].values[3];
                opWaterPos().y = g_argValBuff_2[i].values[4];
                opWaterPos().z = g_argValBuff_2[i].values[5];
                w.opMdsTagE30Set = 1;
            }
            if (teigiWaterRgb().tagId == fptosi(values))
            {
                w.opMdsTagE50[0] = uint8_t(uint32_t(fptoui(g_argValBuff_2[i].values[1])));
                w.opMdsTagE50[1] = uint8_t(uint32_t(fptoui(g_argValBuff_2[i].values[2])));
                w.opMdsTagE50[2] = uint8_t(uint32_t(fptoui(g_argValBuff_2[i].values[3])));
            }
            if (teigiRunSpeed().tagId == fptosi(values))
                w.opMdsTagDE8 = g_argValBuff_2[i].values[1].bits;
            if (teigiNormalClipOff().tagId == fptosi(values))
            {
                if (0.0f == g_argValBuff_2[i].values[1])
                    frameAttributes->renderBit = 0;
                else
                    frameAttributes->renderBit = 1;
            }
            if (teigiBgCol2().tagId == fptosi(values))
            {
                int fptoui2 = fptoui(g_argValBuff_2[i].values[1]);
                if (fptoui2 >= 0)
                    f2 = Float(fptoui2);
                else
                {
                    Float f8 = Float(int((uint32_t(fptoui2) >> 1) | (fptoui2 & 1)));
                    f2 = f8 + f8;
                }
                int fptoui3 = fptoui(g_argValBuff_2[i].values[2]);
                if (fptoui3 >= 0)
                    f3 = Float(fptoui3);
                else
                {
                    Float f8 = Float(int((uint32_t(fptoui3) >> 1) | (fptoui3 & 1)));
                    f3 = f8 + f8;
                }
                int fptoui4 = fptoui(g_argValBuff_2[i].values[3]);
                if (fptoui4 >= 0)
                    f4 = Float(fptoui4);
                else
                {
                    Float f8 = Float(int((uint32_t(fptoui4) >> 1) | (fptoui4 & 1)));
                    f4 = f8 + f8;
                }
                MGSetBGColor2(f2, f3, f4, 128.0f);
            }
            if (teigiBgCol().tagId == fptosi(g_argValBuff_2[i].values[0]))
            {
                int fptoui2 = fptoui(g_argValBuff_2[i].values[1]);
                if (fptoui2 >= 0)
                    f5 = Float(fptoui2);
                else
                {
                    Float f8 = Float(int((uint32_t(fptoui2) >> 1) | (fptoui2 & 1)));
                    f5 = f8 + f8;
                }
                int fptoui3 = fptoui(g_argValBuff_2[i].values[2]);
                if (fptoui3 >= 0)
                    f6 = Float(fptoui3);
                else
                {
                    Float f8 = Float(int((uint32_t(fptoui3) >> 1) | (fptoui3 & 1)));
                    f6 = f8 + f8;
                }
                int fptoui4 = fptoui(g_argValBuff_2[i].values[3]);
                if (fptoui4 >= 0)
                    f7 = Float(fptoui4);
                else
                {
                    Float f8 = Float(int((uint32_t(fptoui4) >> 1) | (fptoui4 & 1)));
                    f7 = f8 + f8;
                }
                MGSetBGColor2(f5, f6, f7, 128.0f);
            }
            Float values2 = g_argValBuff_2[i].values[0];
            if (teigiFarClip().tagId == fptosi(values2))
            {
                frameAttributes->byte0D = 1;
                frameAttributes->word10 = g_argValBuff_2[i].values[1].bits;
            }
            if (teigiLightCol().tagId == fptosi(values2))
            {
                int fptosi2 = fptosi(g_argValBuff_2[i].values[7]);
                vector->x = g_argValBuff_2[i].values[1];
                vector->y = g_argValBuff_2[i].values[2];
                vector->z = g_argValBuff_2[i].values[3];
                sceVu0Normalize(vector.address, vector.address);
                Element(TitleLightSet, dirX, ((fptosi2 - 1) << 2) + light.address) = vector->x;
                Element(TitleLightSet, dirY, uint32_t(((fptosi2 - 1) << 2) + 0x251b90)) = vector->y;
                Element(TitleLightSet, dirZ, uint32_t(((fptosi2 - 1) << 2) + 0x251ba0)) = vector->z;
                Member(TitleLightSet, colours[0].x, (lightcolor + (fptosi2 - 1) * 4).address) = g_argValBuff_2[i].values[4];
                Member(TitleLightSet, colours[0].y, uint32_t((lightcolor + ((fptosi2 - 1) * 4 + 1)).address)) = g_argValBuff_2[i].values[5];
                Member(TitleLightSet, colours[0].z, uint32_t((lightcolor + ((fptosi2 - 1) * 4 + 2)).address)) = g_argValBuff_2[i].values[6];
                MGSetPLight(light, lightcolor);
            }
            if (teigiAmbient().tagId == fptosi(g_argValBuff_2[i].values[0]))
            {
                ambientLight().x = g_argValBuff_2[i].values[1];
                ambientLight().y = g_argValBuff_2[i].values[2];
                ambientLight().z = g_argValBuff_2[i].values[3];
                MGSetAmbient(ambientlight);
            }
            if (teigiCrd().tagId == fptosi(g_argValBuff_2[i].values[0]))
            {
                strcpy(frame + 0x170, 0x1ddd9e0 /* "sim:" */);
                strcat(frame + 0x170, (argStrBuff_2 + i).address);
                LoadFile(frame + 0x170, w.readBuffer, 0);
                w.opMdsBuffer = LoadCollisionFile(w.readBuffer);
            }
            if (teigiFog().tagId == fptosi(g_argValBuff_2[i].values[0]))
            {
                opFogRate().fogNear = g_argValBuff_2[i].values[1];
                opFogRate().fogFar = g_argValBuff_2[i].values[2];
                opFogRate().fogParam2 = g_argValBuff_2[i].values[6];
                opFogRate().fogParam3 = g_argValBuff_2[i].values[7];
                w.opFogColour[0] = fptoui(g_argValBuff_2[i].values[3]);
                w.opFogColour[1] = fptoui(g_argValBuff_2[i].values[4]);
                w.opFogColour[2] = fptoui(g_argValBuff_2[i].values[5]);
                MGSetFogParm(opFogRate().fogNear, opFogRate().fogFar, w.opFogColour[0], w.opFogColour[1], w.opFogColour[2], opFogRate().fogParam2, opFogRate().fogParam3);
                frameAttributes->renderByte = 1;
            }
            Float values3 = g_argValBuff_2[i].values[0];
            if (teigiEditFog().tagId == fptosi(values3))
            {
                opEditFogRate().x = g_argValBuff_2[i].values[1];
                opEditFogRate().y = g_argValBuff_2[i].values[2];
                opEditFogRate().z = g_argValBuff_2[i].values[6];
                opEditFogRate().w = g_argValBuff_2[i].values[7];
                w.opMdsTagE00[0] = fptoui(g_argValBuff_2[i].values[3]);
                w.opMdsTagE00[1] = fptoui(g_argValBuff_2[i].values[4]);
                w.opMdsTagE00[2] = fptoui(g_argValBuff_2[i].values[5]);
                frameAttributes->renderByte = 1;
            }
            if (teigiPLight().tagId == fptosi(values3))
            {
                int n2 = w.opScriptEntries << 5;
                Pointer<OpPLight>(n2 + pointLight.address)->used = 1;
                Member(OpPLight, x, uint32_t(n2 + 0x1e0e814)) = 10.0f * g_argValBuff_2[i].values[1];
                Member(OpPLight, y, uint32_t(n2 + 0x1e0e818)) = 10.0f * g_argValBuff_2[i].values[2];
                Member(OpPLight, z, uint32_t(n2 + 0x1e0e81c)) = 10.0f * g_argValBuff_2[i].values[3];
                Member(OpPLight, red, uint32_t(n2 + 0x1e0e820)) = fptoui(g_argValBuff_2[i].values[4]);
                Member(OpPLight, green, uint32_t(n2 + 0x1e0e821)) = fptoui(g_argValBuff_2[i].values[5]);
                Member(OpPLight, blue, uint32_t(n2 + 0x1e0e822)) = fptoui(g_argValBuff_2[i].values[6]);
                Member(OpPLight, value7, uint32_t(n2 + 0x1e0e824)) = fptoui(g_argValBuff_2[i].values[7]);
                Member(OpPLight, value8, uint32_t(n2 + 0x1e0e828)) = fptoui(g_argValBuff_2[i].values[8]);
                Member(OpPLight, value9, uint32_t(n2 + 0x1e0e82c)) = g_argValBuff_2[i].values[9];
                w.opScriptEntries++;
            }
            if (teigiGrd().tagId == fptosi(values3))
            {
                strcpy(frame + 0x170, 0x1ddd9e0 /* "sim:" */);
                strcat(frame + 0x170, (argStrBuff_2 + i).address);
                LoadFile(frame + 0x170, w.readBuffer, 0);
                loadMDSFile2 = LoadMDSFile2(w.readBuffer, MapDataBuffer, 2, 0, 0);
                n = loadMDSFile2;
                CFrame_SetAttr(loadMDSFile2, frameAttributes, 1, 64);
                SetFrameAttr(loadMDSFile2, 1);
                Pointer<CMapObject> setObject(CMap_SetObject(OP_GroundMap, loadMDSFile2, 0, 0));
                Float f8 = 10.0f * g_argValBuff_2[i].values[4];
                Float f9 = 10.0f * g_argValBuff_2[i].values[3];
                vector3->x = 10.0f * g_argValBuff_2[i].values[2];
                vector3->y = f9;
                vector3->z = f8;
                callAt<void>(setObject->vtable->setPositionVec, int(setObject.address), int(vector3.address));
                Float f10 = 3.1415927f * g_argValBuff_2[i].values[5] / 180.0f;
                Float f11 = 3.1415927f * g_argValBuff_2[i].values[6] / 180.0f;
                Float f12 = 3.1415927f * g_argValBuff_2[i].values[7] / 180.0f;
                vector32->x = f10;
                vector32->y = f11;
                vector32->z = f12;
                callAt<void>(setObject->vtable->setRotationVec, int(setObject.address), int(vector32.address), Float(f10), Float(f11), Float(f12));
            }
            if (teigiSky().tagId == fptosi(g_argValBuff_2[i].values[0]))
            {
                strcpy(frame + 0x170, 0x1ddd9e0 /* "sim:" */);
                strcat(frame + 0x170, (argStrBuff_2 + i).address);
                LoadFile(frame + 0x170, w.readBuffer, 0);
                w.opMdsModel = LoadMDSFile2(w.readBuffer, MapDataBuffer, 2, 0, 0);
                if (1.0f == g_argValBuff_2[i].values[2])
                    CFrame_SetAttr(w.opMdsModel, frameAttributes, 1, 64);
            }
            if (teigiBld().tagId == fptosi(g_argValBuff_2[i].values[0]))
            {
                int i2 = frameAttributes.address;
                int i3 = frame + 0xb0;
                int i4 = 3;
                do
                {
                    Quad quad = *Pointer<Quad>(i2);
                    Quad quad2 = *Pointer<Quad>(i2 + 16);
                    i2 += 32;
                    i4--;
                    *Pointer<Quad>(i3) = quad;
                    *Pointer<Quad>(i3 + 16) = quad2;
                    i3 += 32;
                } while (turn(i4 > 0));
                if (0.0f == g_argValBuff_2[i].values[8])
                {
                    strcpy(frame + 0x170, 0x1ddd9e0 /* "sim:" */);
                    strcat(frame + 0x170, (argStrBuff_2 + i).address);
                    LoadFile(frame + 0x170, w.readBuffer, 0);
                    loadMDSFile2 = LoadMDSFile2(w.readBuffer, MapDataBuffer, 2, 0, 0);
                    n = loadMDSFile2;
                    CFrame_SetAttr(loadMDSFile2, frameAttributes, 1, 64);
                    SetFrameAttr(loadMDSFile2, 1);
                    int opMdsListA = w.opMdsListA;
                    w.opMdsListA = opMdsListA + 1;
                    Pointer<CMapObject> setObject2(CMap_SetObject2(OP_BuildingMap, opMdsListA, loadMDSFile2, 0, 0));
                    setObject2->index = 1;
                    setObject2->category = 5;
                    Float f8 = 10.0f * g_argValBuff_2[i].values[4];
                    Float f9 = 10.0f * g_argValBuff_2[i].values[3];
                    vector33->x = 10.0f * g_argValBuff_2[i].values[2];
                    vector33->y = f9;
                    vector33->z = f8;
                    callAt<void>(Pointer<CObjectFrame>(setObject2.address)->vtable->setPositionVec, int(setObject2.address), int(vector33.address));
                    Float f10 = 3.1415927f * g_argValBuff_2[i].values[5] / 180.0f;
                    Float f11 = 3.1415927f * g_argValBuff_2[i].values[6] / 180.0f;
                    Float f12 = 3.1415927f * g_argValBuff_2[i].values[7] / 180.0f;
                    vector34->x = f10;
                    vector34->y = f11;
                    vector34->z = f12;
                    callAt<void>(Pointer<CObjectFrame>(setObject2.address)->vtable->setRotationVec, int(setObject2.address), int(vector34.address), Float(f10), Float(f11), Float(f12));
                }
                else
                {
                    for (int i5 = 0; turn(i5 < 4); i5++)
                    {
                        if (argStrBuff_2[i + i5].text[0])
                        {
                            int n2 = (i5 << 7) + (frame + 0) + 368;
                            strcpy(n2, 0x1ddd9e0 /* "sim:" */);
                            strcat(n2, (argStrBuff_2 + (i + i5)).address);
                            LODNameBuff->names[i5] = n2;
                        }
                        else
                            LODNameBuff->names[i5] = 0;
                    }
                    LoadLODData(frame + 0x370, LODNameBuff, w.readBuffer, 0);
                    int opMdsListA = w.opMdsListA;
                    w.opMdsListA = opMdsListA + 1;
                    Pointer<CMapObject> object(CMap_GetObject(OP_BuildingMap, opMdsListA));
                    object->index = 1;
                    object->category = 1;
                    for (int i5 = 0; turn(i5 < 4); i5++)
                        *Pointer<uint32_t>(i5 * 4 + 0x1e1a468) = *Pointer<uint32_t>(i5 * 4 + levelOfDitialZ.address);
                    OP_BuildingMap->categories[1].lodFirst = 0;
                    OP_BuildingMap->categories[1].lodLast = 3;
                    for (int i5 = 0; turn(i5 < 4); i5++)
                    {
                        CObjectFrame_SetFrame(object, *Pointer<uint32_t>(i5 * 4 + (frame + 0) + 880), i5);
                        int n2 = *Pointer<uint32_t>(i5 * 4 + (frame + 0) + 880);
                        if (n2)
                        {
                            CFrame_SetAttr(n2, frameAttributes, 1, 64);
                            SetFrameAttr(*Pointer<uint32_t>(i5 * 4 + (frame + 0) + 880), 1);
                            int frame2 = CFrame_SearchFrame(loadMDSFile2, 0x1ddd9e8 /* "shadow" */);
                            if (frame2)
                            {
                                frameAttributes->alphaRef = 1;
                                CFrame_SetAttr(frame2, frameAttributes, 1, 64);
                                SetFrameAttr(frame2, 1);
                            }
                        }
                    }
                    Float f8 = 10.0f * g_argValBuff_2[i].values[4];
                    Float f9 = 10.0f * g_argValBuff_2[i].values[3];
                    vector35->x = 10.0f * g_argValBuff_2[i].values[2];
                    vector35->y = f9;
                    vector35->z = f8;
                    callAt<void>(object->vtable->setPositionVec, int(object.address), int(vector35.address));
                    Float f10 = 3.1415927f * g_argValBuff_2[i].values[5] / 180.0f;
                    Float f11 = 3.1415927f * g_argValBuff_2[i].values[6] / 180.0f;
                    Float f12 = 3.1415927f * g_argValBuff_2[i].values[7] / 180.0f;
                    vector36->x = f10;
                    vector36->y = f11;
                    vector36->z = f12;
                    callAt<void>(object->vtable->setRotationVec, int(object.address), int(vector36.address), Float(f10), Float(f11), Float(f12));
                }
                int i5 = frame + 0xb0;
                int i6 = frameAttributes.address;
                int i7 = 3;
                do
                {
                    Quad quad = *Pointer<Quad>(i5);
                    Quad quad2 = *Pointer<Quad>(i5 + 16);
                    i5 += 32;
                    i7--;
                    *Pointer<Quad>(i6) = quad;
                    *Pointer<Quad>(i6 + 16) = quad2;
                    i6 += 32;
                } while (turn(i7 > 0));
            }
            if (teigiUper().tagId == fptosi(g_argValBuff_2[i].values[0]))
            {
                int i2 = frameAttributes.address;
                int i3 = frame + 0xb0;
                int i4 = 3;
                do
                {
                    Quad quad = *Pointer<Quad>(i2);
                    Quad quad2 = *Pointer<Quad>(i2 + 16);
                    i2 += 32;
                    i4--;
                    *Pointer<Quad>(i3) = quad;
                    *Pointer<Quad>(i3 + 16) = quad2;
                    i3 += 32;
                } while (turn(i4 > 0));
                if (0.0f == g_argValBuff_2[i].values[8])
                {
                    strcpy(frame + 0x170, 0x1ddd9e0 /* "sim:" */);
                    strcat(frame + 0x170, (argStrBuff_2 + i).address);
                    LoadFile(frame + 0x170, w.readBuffer, 0);
                    loadMDSFile2 = LoadMDSFile2(w.readBuffer, MapDataBuffer, 2, 0, 0);
                    CFrame_SetAttr(loadMDSFile2, frameAttributes, 1, 64);
                    SetFrameAttr(loadMDSFile2, 1);
                    int opMdsListB = w.opMdsListB;
                    w.opMdsListB = opMdsListB + 1;
                    Pointer<CMapObject> setObject2(CMap_SetObject2(OP_BuildingMap2, opMdsListB, loadMDSFile2, 0, 0));
                    setObject2->index = 1;
                    setObject2->category = 5;
                    Float f8 = 10.0f * g_argValBuff_2[i].values[4];
                    Float f9 = 10.0f * g_argValBuff_2[i].values[3];
                    vector37->x = 10.0f * g_argValBuff_2[i].values[2];
                    vector37->y = f9;
                    vector37->z = f8;
                    callAt<void>(Pointer<CObjectFrame>(setObject2.address)->vtable->setPositionVec, int(setObject2.address), int(vector37.address));
                    Float f10 = 3.1415927f * g_argValBuff_2[i].values[5] / 180.0f;
                    Float f11 = 3.1415927f * g_argValBuff_2[i].values[6] / 180.0f;
                    Float f12 = 3.1415927f * g_argValBuff_2[i].values[7] / 180.0f;
                    vector38->x = f10;
                    vector38->y = f11;
                    vector38->z = f12;
                    callAt<void>(Pointer<CObjectFrame>(setObject2.address)->vtable->setRotationVec, int(setObject2.address), int(vector38.address), Float(f10), Float(f11), Float(f12));
                }
                else
                {
                    for (int i5 = 0; turn(i5 < 4); i5++)
                    {
                        if (argStrBuff_2[i + i5].text[0])
                        {
                            int n2 = (i5 << 7) + (frame + 0) + 368;
                            strcpy(n2, 0x1ddd9e0 /* "sim:" */);
                            strcat(n2, (argStrBuff_2 + (i + i5)).address);
                            LODNameBuff->names[i5] = n2;
                        }
                        else
                            LODNameBuff->names[i5] = 0;
                    }
                    LoadLODData(frame + 0x370, LODNameBuff, w.readBuffer, 0);
                    int opMdsListA = w.opMdsListA;
                    w.opMdsListA = opMdsListA + 1;
                    Pointer<CMapObject> object(CMap_GetObject(OP_BuildingMap2, opMdsListA));
                    object->index = 1;
                    object->category = 1;
                    for (int i5 = 0; turn(i5 < 4); i5++)
                        *Pointer<uint32_t>(i5 * 4 + 0x1e1af58) = *Pointer<uint32_t>(i5 * 4 + levelOfDitialZ.address);
                    OP_BuildingMap2->categories[1].lodFirst = 0;
                    OP_BuildingMap2->categories[1].lodLast = 3;
                    for (int i5 = 0; turn(i5 < 4); i5++)
                    {
                        CObjectFrame_SetFrame(object, *Pointer<uint32_t>(i5 * 4 + (frame + 0) + 880), i5);
                        int n2 = *Pointer<uint32_t>(i5 * 4 + (frame + 0) + 880);
                        if (n2)
                        {
                            CFrame_SetAttr(n2, frameAttributes, 1, 64);
                            SetFrameAttr(*Pointer<uint32_t>(i5 * 4 + (frame + 0) + 880), 1);
                            int frame2 = CFrame_SearchFrame(loadMDSFile2, 0x1ddd9e8 /* "shadow" */);
                            if (frame2)
                            {
                                frameAttributes->alphaRef = 1;
                                CFrame_SetAttr(frame2, frameAttributes, 1, 64);
                                SetFrameAttr(frame2, 1);
                            }
                        }
                    }
                    Float f8 = 10.0f * g_argValBuff_2[i].values[4];
                    Float f9 = 10.0f * g_argValBuff_2[i].values[3];
                    vector39->x = 10.0f * g_argValBuff_2[i].values[2];
                    vector39->y = f9;
                    vector39->z = f8;
                    callAt<void>(object->vtable->setPositionVec, int(object.address), int(vector39.address));
                    Float f10 = 3.1415927f * g_argValBuff_2[i].values[5] / 180.0f;
                    Float f11 = 3.1415927f * g_argValBuff_2[i].values[6] / 180.0f;
                    Float f12 = 3.1415927f * g_argValBuff_2[i].values[7] / 180.0f;
                    vector310->x = f10;
                    vector310->y = f11;
                    vector310->z = f12;
                    callAt<void>(object->vtable->setRotationVec, int(object.address), int(vector310.address), Float(f10), Float(f11), Float(f12));
                }
                int i5 = frame + 0xb0;
                int i6 = frameAttributes.address;
                int i7 = 3;
                do
                {
                    Quad quad = *Pointer<Quad>(i5);
                    Quad quad2 = *Pointer<Quad>(i5 + 16);
                    i5 += 32;
                    i7--;
                    *Pointer<Quad>(i6) = quad;
                    *Pointer<Quad>(i6 + 16) = quad2;
                    i6 += 32;
                } while (turn(i7 > 0));
            }
            if (teigiSVolume().tagId == fptosi(g_argValBuff_2[i].values[0]))
            {
                strcpy(frame + 0x170, 0x1ddd9e0 /* "sim:" */);
                strcat(frame + 0x170, (argStrBuff_2 + i).address);
                LoadFile(frame + 0x170, w.readBuffer, 0);
                int loadMDSFile = LoadMDSFile(w.readBuffer, 14, 0);
                int n2 = (ShadowModel + w.opMdsCount710 * 4).address;
                Element(OpMdsFrames, frames2, uint32_t(n2)) = Pointer<CFrame>(loadMDSFile);
                CFrame_SetPosition2(Element(OpMdsFrames, frames2, uint32_t(n2)), 10.0f * g_argValBuff_2[i].values[2], 10.0f * g_argValBuff_2[i].values[3], 10.0f * g_argValBuff_2[i].values[4]);
                CFrame_SetRotation(Element(OpMdsFrames, frames2, (ShadowModel + w.opMdsCount710 * 4).address), 3.1415927f * g_argValBuff_2[i].values[5] / 180.0f, 3.1415927f * g_argValBuff_2[i].values[6] / 180.0f, 3.1415927f * g_argValBuff_2[i].values[7] / 180.0f);
                w.opMdsCount710++;
            }
            if (teigiAddCrd().tagId == fptosi(g_argValBuff_2[i].values[0]))
            {
                strcpy(frame + 0x170, 0x1ddd9e0 /* "sim:" */);
                strcat(frame + 0x170, (argStrBuff_2 + i).address);
                LoadFile(frame + 0x170, w.readBuffer, 0);
                int loadCollisionFile = LoadCollisionFile(w.readBuffer);
                Pointer<OpMdsFrames> opMdsFrames = (ColModel + w.opMdsCount610 * 4).as<OpMdsFrames>();
                opMdsFrames->frames[0] = Pointer<CFrame>(loadCollisionFile);
                CFrame_SetPosition2(opMdsFrames->frames[0], 10.0f * g_argValBuff_2[i].values[2], 10.0f * g_argValBuff_2[i].values[3], 10.0f * g_argValBuff_2[i].values[4]);
                CFrame_SetRotation(Element(OpMdsFrames, frames, (ColModel + w.opMdsCount610 * 4).address), 3.1415927f * g_argValBuff_2[i].values[5] / 180.0f, 3.1415927f * g_argValBuff_2[i].values[6] / 180.0f, 3.1415927f * g_argValBuff_2[i].values[7] / 180.0f);
                w.opMdsCount610++;
            }
            Float values4 = g_argValBuff_2[i].values[0];
            if (teigiProjection().tagId == fptosi(values4))
                w.opMdsTagFA8 = g_argValBuff_2[i].values[1].bits;
            if (teigiObjRot().tagId == fptosi(values4))
            {
                int opObjAnimeCount = w.opObjAnimeCount;
                OBJ_ANIME_SEQ_Initialize(OP_AnimeSeq + opObjAnimeCount);
                int opObjAnimeCount2 = w.opObjAnimeCount;
                OP_AnimeSeq[opObjAnimeCount2].type = 0;
                OP_AnimeSeq[opObjAnimeCount2].mode = 0;
                OP_AnimeSeq[opObjAnimeCount2].start[0] = g_argValBuff_2[i].values[2];
                OP_AnimeSeq[opObjAnimeCount2].start[1] = g_argValBuff_2[i].values[3];
                OP_AnimeSeq[opObjAnimeCount2].start[2] = g_argValBuff_2[i].values[4];
                OP_AnimeSeq[opObjAnimeCount2].speed[0] = g_argValBuff_2[i].values[5];
                OP_AnimeSeq[opObjAnimeCount2].speed[1] = g_argValBuff_2[i].values[6];
                OP_AnimeSeq[opObjAnimeCount2].speed[2] = g_argValBuff_2[i].values[7];
                strcpy((OP_AnimeSeq + opObjAnimeCount2).address, (argStrBuff_2 + i).address);
                int opObjAnimeCount3 = w.opObjAnimeCount;
                InitObjAnime(n, OP_AnimeSeq + opObjAnimeCount3);
                w.opObjAnimeCount++;
            }
            Float values5 = g_argValBuff_2[i].values[0];
            if (teigiFire().tagId == fptosi(values5))
            {
                int opObjCount = w.opObjCount;
                (OP_FirePosition + opObjCount * 16).as<FVector>()->x = g_argValBuff_2[i].values[1];
                Member(FVector, y, uint32_t((OP_FirePosition + (opObjCount * 16 + 4)).address)) = g_argValBuff_2[i].values[2];
                Member(FVector, z, uint32_t((OP_FirePosition + (opObjCount * 16 + 8)).address)) = g_argValBuff_2[i].values[3];
                Element(OpFires, size, (OP_FireScale + opObjCount * 4).address) = g_argValBuff_2[i].values[4];
                Element(OpFires, kind, (OP_FireFlg + opObjCount * 4).address) = fptosi(g_argValBuff_2[i].values[5]);
                w.opObjCount++;
            }
            if (*TEIGI_DEF_ENDS_2 == fptosi(values5))
                w.opMdsTagCount++;
        }
    }

    // void OpC_DrawProcess(): one frame of opening scene C's drawing. The render info and the fog (its colour:
    // opFogColour, which OPMdsLoad sets), the lights by the scene's frame (LightSet), the shadows (KageCheck), the
    // models and their motions, the faces (FaceChange), the dancer's shadow and the dancer (InchikiShadow,
    // DrawDancer), the water (WaterProcess), the effects; a white flash when 0x1DE1B14 is 1 (opCFlash, its level
    // opCFlashLevel from 255 down by 4 a frame, the fog's colour raised to it until it reaches it all: both function
    // statics with their guard bytes); past frame 37.5 of the camera's table once (opCCuePlayed) OpBgmPlay; the
    // fade, MajinBeemProcess, the bomb effect (CBombEffect::Step and Draw). Its words left guest RAM for the native
    // world (world.h: opFogColour, opC...).
    DC_OVERLAY_FUNCTION(title, 0x1dc0550, "OpC_DrawProcess__Fv", void, OpC_DrawProcess, ())
    {
        Frame<0x250> frame;
        Pointer<FVector> vector(frame + 0xb0);
        Pointer<FVector> vector2(frame + 0xc0);
        Pointer<FVector> vector3(frame + 0xd0);
        Pointer<FVector> vector4(frame + 0xe0);
        Pointer<FVector> vector5(frame + 0xf0);
        Pointer<FVector> vector6(frame + 0x100);
        Pointer<FVector> vector7(frame + 0x110);
        Pointer<FVector> vector8(frame + 0x120);
        Pointer<FMatrix> matrix(frame + 0x130);
        Pointer<CTexture> texture(frame + 0x170);
        Pointer<FVector> vector9(frame + 0x1c0);
        Pointer<FVector> vector10(frame + 0x1d0);
        Pointer<FVector> vector11(frame + 0x1e0);
        Pointer<FVector> vector12(frame + 0x1f0);
        Pointer<IntRect> intRect(frame + 0x210);
        Pointer<IntRect> intRect2(frame + 0x220);
        Pointer<GsTex0Reg> gsTex0Reg(frame + 0x248);
        World &w = world();
        sceVu0CopyMatrix(frame + 0x60, light.address);
        sceVu0CopyVector(frame + 0xa0, ambientlight.address);
        Float fogFar = opFogRate().fogFar;
        int step2 = opScript().step;
        if (step2 != 99 && step2 != 97 && step2 != 92 && step2 != 91 && step2 != 74)
        {
            if (step2 != 64)
            {
                if (step2 != 61 && step2 != 59)
                {
                    if (step2 != 90 && step2 != 62 && step2 != 58)
                        MGSetRenderInfo(mgRenderInfo().projScaleX, 8.0f, Float(65535));
                    else
                        fogFar = Float(10000);
                }
                else
                    fogFar = 600.0f;
            }
            else
                MGSetRenderInfo(mgRenderInfo().projScaleX, 6.0f, Float(65535));
        }
        else
            MGSetRenderInfo(mgRenderInfo().projScaleX, 4.0f, Float(65535));
        MGSetFogParm(opFogRate().fogNear, fogFar, w.opFogColour[0], w.opFogColour[1], w.opFogColour[2], opFogRate().fogParam2, opFogRate().fogParam3);
        int act = opScript().act;
        if (act != 7)
        {
            if (act != 5)
            {
                CTextureManager_ReloadTexture(TexManager, 0, 10);
                for (int i = 0; turn(i < 75); i++)
                {
                    sceVu0CopyVector(vector6.address, AddressOf(OP_NornMapObj + i, position).address);
                    LightSet(vector6->x, vector6->y, vector6->z, 0);
                    callAt<void>(OP_NornMapObj[i].vtable->draw, int((OP_NornMapObj + i).address));
                }
                CTextureManager_ReloadTexture(TexManager, 0, 11);
                for (int i = 0; turn(i < 41); i++)
                {
                    sceVu0CopyVector(vector7.address, AddressOf(OP_NornMapObj2 + i, position).address);
                    LightSet(vector7->x, vector7->y, vector7->z, 0);
                    callAt<void>(OP_NornMapObj2[i].vtable->draw, int((OP_NornMapObj2 + i).address));
                }
                CTextureManager_ReloadTexture(TexManager, 0, 12);
                for (int i = 41; turn(i < 87); i++)
                {
                    sceVu0CopyVector(vector8.address, AddressOf(OP_NornMapObj2 + i, position).address);
                    LightSet(vector8->x, vector8->y, vector8->z, 0);
                    callAt<void>(OP_NornMapObj2[i].vtable->draw, int((OP_NornMapObj2 + i).address));
                }
            }
            else
            {
                CTextureManager_ReloadTexture(TexManager, 0, 10);
                for (int i = 0; turn(i < 3); i++)
                    callAt<void>(OP_NornMapObj3[i].vtable->draw, int((OP_NornMapObj3 + i).address));
                if (opScript().step < 72)
                    callAt<void>(opNornMapObj(g_machine.ram, 3).vtable->draw, int(0x1e2b9a0));
            }
        }
        else
        {
            CTextureManager_ReloadTexture(TexManager, 0, 10);
            for (int i = 0; turn(i < 74); i++)
            {
                sceVu0CopyVector(vector.address, AddressOf(OP_NornMapObj + i, position).address);
                LightSet(vector->x, vector->y, vector->z, 0);
                callAt<void>(OP_NornMapObj[i].vtable->draw, int((OP_NornMapObj + i).address));
            }
            if (opScript().step == 100 && Cam[w.opDancerScene].motionFrame > 262.0f)
            {
                sceVu0CopyVector(vector2.address, 0x1e23d10);
                LightSet(vector2->x, vector2->y, vector2->z, 0);
                callAt<void>(OP_NornMapObj[75].vtable->draw, int(0x1e23d00));
            }
            else
            {
                sceVu0CopyVector(vector3.address, 0x1e23c20);
                LightSet(vector3->x, vector3->y, vector3->z, 0);
                callAt<void>(OP_NornMapObj[74].vtable->draw, int(0x1e23c10));
            }
            CTextureManager_ReloadTexture(TexManager, 0, 11);
            for (int i = 0; turn(i < 26); i++)
            {
                sceVu0CopyVector(vector4.address, AddressOf(OP_NornMapObj2 + i, position).address);
                LightSet(vector4->x, vector4->y, vector4->z, 0);
                callAt<void>(OP_NornMapObj2[i].vtable->draw, int((OP_NornMapObj2 + i).address));
            }
            CTextureManager_ReloadTexture(TexManager, 0, 12);
            for (int i = 26; turn(i < 62); i++)
            {
                sceVu0CopyVector(vector5.address, AddressOf(OP_NornMapObj2 + i, position).address);
                LightSet(vector5->x, vector5->y, vector5->z, 0);
                callAt<void>(OP_NornMapObj2[i].vtable->draw, int((OP_NornMapObj2 + i).address));
            }
        }
        if (!w.opCFlashSet)
        {
            w.opCFlash = 0;
            w.opCFlashSet = 1;
        }
        if (!w.opCFlashLevelSet)
        {
            w.opCFlashLevel = 255;
            w.opCFlashLevelSet = 1;
        }
        if (opScript().cue == 1)
        {
            opScript().cue = 0;
            w.opCFlash = 1;
            w.opCFlashLevel = 255;
        }
        if (w.opCFlash != 1)
            w.opCFlashLevel = 255;
        else
        {
            sceVu0CopyMatrix(matrix.address, lightcolor.address);
            int n = 0;
            int opCFlashLevel = w.opCFlashLevel;
            Float f2 = Float(opCFlashLevel);
            if (matrix->m00 < f2)
            {
                matrix->m00 = f2;
                n = 1;
            }
            Float f3 = Float(opCFlashLevel);
            if (matrix->m01 < f3)
            {
                matrix->m01 = f3;
                n = 1;
            }
            Float f4 = Float(opCFlashLevel);
            if (matrix->m02 < f4)
            {
                matrix->m02 = f4;
                n = 1;
            }
            w.opCFlashLevel -= 4;
            MGSetPLight(light, matrix);
            if (!n)
                w.opCFlash = 0;
        }
        CTextureManager_ReloadTexture(TexManager, 0, 22);
        int step3 = opScript().step;
        if (step3 != 66 && step3 != 65 && step3 != 64 && step3 != 63)
        {
            if (step3 != 62)
            {
                if (step3 != 71 && step3 != 70 && step3 != 60 && step3 != 58)
                {
                    *Pointer<uint64_t>(frame + 0x240) = *Pointer<uint64_t>(0x2a2270);
                    DepthOfField(frame + 0x240, 2, 48, 0);
                }
            }
            else
            {
                *Pointer<uint64_t>(frame + 0x230) = *Pointer<uint64_t>(0x2a2260);
                DepthOfField(frame + 0x230, 2, 32, 0);
            }
        }
        else
        {
            *Pointer<uint64_t>(frame + 0x238) = *Pointer<uint64_t>(0x2a2268);
            DepthOfField(frame + 0x238, 2, 64, 0);
        }
        if (opScript().act == 5)
        {
            int step4 = opScript().step;
            if (step4 >= 77 && step4 < 86)
            {
                MGGetFBuffBackTex(gsTex0Reg);
                CTexture_construct(texture);
                texture->tex0 = gsTex0Reg->value;
                intRect2->x = 0;
                intRect2->y = 0;
                intRect2->w = 640;
                intRect2->h = 224;
                intRect->x = 0;
                intRect->y = 0;
                intRect->w = 640;
                intRect->h = 448;
                set2DSprite6(0, texture, intRect, intRect2, 128, 128, 128, 105);
            }
        }
        for (int i = 0; turn(i < 23); i++)
        {
            if (KageCheck(i) && g_CScript->actors[i].on)
            {
                CTextureManager_ReloadTexture(TexManager, 0, 23);
                Pointer<CTexture> texture2(CTextureManager_GetTexture2(TexManager, 0x1ddf938 /* "shadow_buff" */, -1));
                MGBeginDrawShadow(int(texture2->tex0));
                if (!w.opPause)
                    CCharacter_ShadowStep(Chara_3 + i);
                if (opScript().act != 5)
                {
                    sceVu0CopyVector(vector9.address, AddressOf(Chara_3 + i, posX).address);
                    LightSet(vector9->x, vector9->y, vector9->z, 1);
                }
                CCharacter_DrawShadow(Chara_3 + i);
                MGEndDrawShadow(52);
            }
        }
        for (int i = 0; turn(i < 23); i++)
        {
            if (g_CScript->actors[i].on)
            {
                CTextureManager_ReloadTexture(TexManager, 0, CharaTex->texSlot[i]);
                if (!w.opPause)
                {
                    int n = (Chara_3 + i).address;
                    CCharacter_Step(n);
                    CCharacter_ClothStep(n, 0);
                }
                if (opScript().act != 5)
                {
                    sceVu0CopyVector(vector10.address, AddressOf(Chara_3 + i, posX).address);
                    LightSet(vector10->x, vector10->y, vector10->z, 0);
                }
                FaceChange3(i);
                CCharacter_Draw(Chara_3 + i);
            }
        }
        if (opScript().act == 4)
        {
            InchikiShadow();
            DrawDancer();
        }
        int step4 = opScript().step;
        if (step4 >= 67 && step4 < 69)
        {
            CTextureManager_ReloadTexture(TexManager, 0, 10);
            WaterProcess();
        }
        if (opScript().act != 5 && opScript().step < 60)
        {
            CTextureManager_ReloadTexture(TexManager, 0, 23);
            Pointer<CTexture> texture2(CTextureManager_GetTexture2(TexManager, 0x1ddf938 /* "shadow_buff" */, -1));
            MGBeginDrawShadow(int(texture2->tex0));
            if (opScript().act != 7)
            {
                for (int i = 0; turn(i < 75); i++)
                {
                    int n = (OP_NornMapObj + i).address;
                    sceVu0CopyVector(vector11.address, n + 16);
                    LightSet(vector11->x, vector11->y, vector11->z, 0);
                    CMapObject_DrawShadow(n, 0);
                }
            }
            else
            {
                for (int i = 0; turn(i < 76); i++)
                {
                    int n = (OP_NornMapObj + i).address;
                    sceVu0CopyVector(vector12.address, n + 16);
                    LightSet(vector12->x, vector12->y, vector12->z, 0);
                    CMapObject_DrawShadow(n, 0);
                }
            }
            MGEndDrawShadow(52);
        }
        if (opScript().act != 5 && w.opObjCount > 0)
        {
            CTextureManager_ReloadTexture(TexManager, GetVif1Packet(), 0);
            if (!w.opPause && w.opCGlow >= 1.0f)
                CFireOmni_FireStep(g_CFire_3);
            CFireOmni_FireCreate(g_CFire_3);
            w.opBScene = Cam[w.opDancerScene].rootFrame.address;
            sceVu0CopyVector(frame + 0x200, w.opBScene + 544);
            if (opScript().act != 7)
            {
                for (int i = 0; turn(i < 22); i++)
                {
                    Float z = Member(FVector, z, uint32_t((OP_FirePosition + (i * 16 + 8)).address));
                    Float y4 = Member(FVector, y, uint32_t((OP_FirePosition + (i * 16 + 4)).address));
                    opFireA().posX = 10.0f * (OP_FirePosition + i * 16).as<FVector>()->x;
                    opFireA().posY = 10.0f * y4;
                    opFireA().posZ = 10.0f * z;
                    opFireA().posW = 1.0f;
                    if (Element(OpFires, kind, (OP_FireFlg + i * 4).address) == 1)
                    {
                        Float size = Element(OpFires, size, (OP_FireScale + i * 4).address);
                        CFireOmni_DrawFire(g_CFire_3, 1, 1, OP_MainCamera, frame + 0x200, size, 3, dptofp(dpmul(0x402e000000000000, fptodp(size))));
                    }
                    else
                        CFireOmni_DrawFire(g_CFire_3, 1, 1, OP_MainCamera, frame + 0x200, Element(OpFires, size, (OP_FireScale + i * 4).address), 2, 15.0f);
                }
            }
            else
            {
                for (int i = 0; turn(i < w.opObjCount); i++)
                {
                    if (i < 22)
                        Member(FVector, y, uint32_t((OP_FirePosition + (i * 16 + 4)).address)) = -100.0f;
                    Float z = Member(FVector, z, uint32_t((OP_FirePosition + (i * 16 + 8)).address));
                    Float y4 = Member(FVector, y, uint32_t((OP_FirePosition + (i * 16 + 4)).address));
                    opFireA().posX = 10.0f * (OP_FirePosition + i * 16).as<FVector>()->x;
                    opFireA().posY = 10.0f * y4;
                    opFireA().posZ = 10.0f * z;
                    opFireA().posW = 1.0f;
                    if (Element(OpFires, kind, (OP_FireFlg + i * 4).address) == 1)
                        CFireOmni_DrawFire(g_CFire_3, 1, 1, OP_MainCamera, frame + 0x200, Element(OpFires, size, (OP_FireScale + i * 4).address), 3, 15.0f);
                    else
                        CFireOmni_DrawFire(g_CFire_3, 1, 1, OP_MainCamera, frame + 0x200, Element(OpFires, size, (OP_FireScale + i * 4).address), 2, 15.0f);
                }
            }
        }
        if (opScript().act >= 5)
        {
            if (opScript().step == 77 && Cam[w.opDancerScene].motionFrame > 37.5f && !w.opCCuePlayed)
            {
                w.opCCuePlayed = 1;
                w.opBgmStop = 0;
                OpBgmPlay();
                CSound_Fade(CSnd, 1, -1.0f, 0);
            }
            MajinBeemProcess();
        }
        if (opScript().act == 7)
        {
            CTextureManager_ReloadTexture(TexManager, 0, 17);
            SmokeProcess_title();
        }
        if (opScript().act >= 6)
        {
            if (opScript().clearPending)
            {
                int clearIndex = opScript().clearIndex;
                Float bombArg = g_CScript->bombArg[clearIndex];
                for (int i = 0; turn(i < 8); i++)
                {
                    sceVu0CopyVector(AddressOf(CBomb + clearIndex, pos[i]).address, AddressOf(g_CScript, bombPos[clearIndex]).address);
                    CBomb[clearIndex].phase[i] = 0;
                    CBomb[clearIndex].timer[i] = 0 - i * 3;
                    CBomb[clearIndex].alpha[i] = 128.0f;
                    CBomb[clearIndex].size[i] = bombArg;
                    CBomb[clearIndex].active[i] = 1;
                }
                CBomb[clearIndex].phase[0] = 2;
                CBomb[clearIndex].phase[1] = 1;
                CBomb[clearIndex].alpha[5] = 32.0f;
                CBomb[clearIndex].alpha[6] = 32.0f;
                CBomb[clearIndex].alpha[7] = 32.0f;
                opScript().clearPending = 0;
            }
            CTextureManager_ReloadTexture(TexManager, 0, 17);
            int n;
            if (opScript().step == 100)
                n = 1;
            else
                n = 0;
            for (int i = 0; turn(i < 3); i++)
            {
                if (!w.opPause)
                    CBombEffect_Step(CBomb + i);
                CBombEffect_Draw(CBomb + i, OP_MainCamera, n);
            }
        }
        sceVu0CopyMatrix(light.address, frame + 0x60);
        sceVu0CopyVector(ambientlight.address, frame + 0xa0);
        MGSetPLight(light, lightcolor);
        MGSetAmbient(ambientlight);
    }

    // void OpB_InitProcess(): opening scene B's set-up. The scene's table (0x1DD6A20, 9 x 32 bytes) copied to the
    // frame; the background reads waited out (ReadBGSync), the scene's pack read (0x1DDE848), the camera and the sound
    // (four channels to volume 0, the music's stop word cleared: opBgmStop; OpBgmPlay, the scene's sounds and
    // OpPlayVolSE), the scene's list read (OPAnalyz, OPMdsLoad); its models loaded (0x1262B0; the fifth and sixth:
    // opBEntryModel) and their objects made, the characters' motions, the map's models; the effects (0x165C90,
    // 0x165D00) for the scene's twelve entries; a word (opBClearedWord) and 0x1DE1B20 cleared. Its words left guest RAM
    // for the native world (world.h: opBgmStop, opBEntryModel, opBClearedWord).
    DC_OVERLAY_FUNCTION(title, 0x1db9470, "OpB_InitProcess__Fv", void, OpB_InitProcess, ())
    {
        Frame<0xe10> frame;
        Pointer<OpBInitProcessFrame> opBInitProcessFrame(frame + 0x0);
        Pointer<FrameAttributes> frameAttributes(frame + 0xa20);
        Pointer<FVector> vector(frame + 0xd60);
        Pointer<FrameAttributes> frameAttributes2(frame + 0xd70);
        Pointer<FVector3> vector3(frame + 0xdd0);
        Pointer<FVector3> vector32(frame + 0xde0);
        Pointer<FVector3> vector33(frame + 0xdf0);
        Pointer<FVector3> vector34(frame + 0xe00);
        World &w = world();
        int i = 0x1dd6a20;
        int i2 = frame + 0x80;
        int i3 = 9;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            Quad quad2 = *Pointer<Quad>(i + 16);
            i += 32;
            i3--;
            *Pointer<Quad>(i2) = quad;
            *Pointer<Quad>(i2 + 16) = quad2;
            i2 += 32;
        } while (turn(i3 > 0));
        do
        {
        } while (turn(ReadBGSync()));
        opBInitProcessFrame->textures[5].name = GetPackFile2(w.readBuffer, 0x1dde848 /* "p09a01.img" */, 0);
        opBInitProcessFrame->textures[6].name = GetPackFile2(w.readBuffer, 0x1dde858 /* "e01b01.img" */, 0);
        opBInitProcessFrame->textures[7].name = GetPackFile2(w.readBuffer, 0x1dde868 /* "e01b02.img" */, 0);
        opBInitProcessFrame->textures[8].name = GetPackFile2(w.readBuffer, 0x1dde878 /* "e01b03.img" */, 0);
        opBInitProcessFrame->textures[9].name = GetPackFile2(w.readBuffer, 0x1dde888 /* "e01t01.img" */, 0);
        opBInitProcessFrame->textures[10].name = GetPackFile2(w.readBuffer, 0x1dde898 /* "t0003.img" */, 0);
        opBInitProcessFrame->textures[11].name = GetPackFile2(w.readBuffer, 0x1dde8a8 /* "e01s03.img" */, 0);
        opBInitProcessFrame->textures[12].name = GetPackFile2(w.readBuffer, 0x1dde8b8 /* "e01s06.img" */, 0);
        opBInitProcessFrame->textures[13].name = GetPackFile2(w.readBuffer, 0x1dde8c8 /* "t0001.img" */, 0);
        opBInitProcessFrame->textures[14].name = GetPackFile2(w.readBuffer, 0x1dde8d8 /* "t0002.img" */, 0);
        opBInitProcessFrame->textures[15].name = GetPackFile2(w.readBuffer, 0x1dde8e8 /* "gaiji.img" */, 0);
        opBInitProcessFrame->textures[16].name = GetPackFile2(w.readBuffer, 0x1dde8f8 /* "fuki256.img" */, 0);
        opBInitProcessFrame->textures[17].name = GetPackFile2(w.readBuffer, 0x1dde908 /* "syst04.img" */, 0);
        opBInitProcessFrame->textures[18].name = GetPackFile2(w.readBuffer, 0x1dde918 /* "fire.img" */, 0);
        opBInitProcessFrame->textures[19].name = GetPackFile2(w.readBuffer, 0x1dde928 /* "pause.img" */, 0);
        opBInitProcessFrame->textures[20].name = GetPackFile2(w.readBuffer, 0x1dde938 /* "pause_e.img" */, 0);
        opBInitProcessFrame->textures[21].name = GetPackFile2(w.readBuffer, 0x1dde948 /* "start2.img" */, 0);
        opBInitProcessFrame->textures[22].name = GetPackFile2(w.readBuffer, 0x1dde958 /* "p09a01an.img" */, 0);
        CTextureManager_Initialize(TexManager, 16352);
        CTextureManager_LoadTextureBlock2(TexManager, -1, frame + 0x80);
        opCharaTex().texSlot[9] = 2;
        opCharaTex().texSlot[11] = 22;
        opCharaTex().texSlot[8] = 22;
        opCharaTex().texSlot[10] = 22;
        CSound_SetReverb(CSnd, 0, 4, 30);
        CSound_SetReverb(CSnd, 1, 4, 5);
        CSound_LoadSoundFileFromPack(CSnd, 0x1dde968 /* "o02a.txt" */, w.readBuffer);
        CSound_SetVol(CSnd, 15, 256);
        CSound_SetVol(CSnd, 14, 256);
        CSound_SetVol(CSnd, 13, 256);
        CSound_SetVol(CSnd, 12, 256);
        w.opBgmStop = 0;
        OpBgmPlay();
        CSound_SQ_Play(CSnd, 1, 0);
        OpPlayVolSE(15, 16, 22, 0.6f);
        CSound_Step(CSnd);
        CSound_SE_Play2(CSnd, 15, 16, 21, 0);
        w.opObjCount = 0;
        OPAnalyz(0x1dde978 /* "opdat/norn.cfg" */);
        OPMdsLoad();
        int i4 = 0x1dd6b40;
        int i5 = frame + 0x1a0;
        int i6 = 68;
        do
        {
            Quad quad = *Pointer<Quad>(i4);
            Quad quad2 = *Pointer<Quad>(i4 + 16);
            i4 += 32;
            i6--;
            *Pointer<Quad>(i5) = quad;
            *Pointer<Quad>(i5 + 16) = quad2;
            i5 += 32;
        } while (turn(i6 > 0));
        CFrameAttr_construct(frameAttributes);
        frameAttributes->renderByte = 1;
        mapDataBuffer().used = 0;
        int loadMDSFile2 = 0;
        for (int i7 = 0; turn(i7 < 68); i7++)
        {
            int model = opBInitProcessFrame->models[i7].model;
            if (model)
            {
                LoadFile(model, w.readBuffer, 0);
                loadMDSFile2 = LoadMDSFile2(w.readBuffer, MapDataBuffer, 2, 0, 0);
            }
            if (i7 == 4)
                w.opBEntryModel[0] = loadMDSFile2;
            if (i7 == 5)
                w.opBEntryModel[1] = loadMDSFile2;
            if (i7 >= 54 && i7 < 66)
                Fuusya->frames[i7 + 6] = Pointer<CFrame>(loadMDSFile2);
            CFrame_SetAttr(loadMDSFile2, frameAttributes, 1, 64);
            SetFrameAttr(loadMDSFile2, 1);
            CMapObject_Initialize(OP_NornMapObj + i7);
            CObjectFrame_SetFrame(OP_NornMapObj + i7, loadMDSFile2, 0);
            OP_NornMapObj[i7].index = 0;
            OP_NornMapObj[i7].category = 0;
            Float f2 = 10.0f * opBInitProcessFrame->models[i7].posZ;
            Float f3 = 10.0f * opBInitProcessFrame->models[i7].posY;
            vector3->x = 10.0f * opBInitProcessFrame->models[i7].posX;
            vector3->y = f3;
            vector3->z = f2;
            callAt<void>(OP_NornMapObj[i7].vtable->setPositionVec, int((OP_NornMapObj + i7).address), int(vector3.address), 0);
            uint64_t dpmul2 = dpmul(0x400921fb54442d18, fptodp(opBInitProcessFrame->models[i7].rotZ));
            uint64_t dpdiv2 = dpdiv(dpmul2, litodp(180));
            dptofp(dpdiv2);
            uint64_t dpmul3 = dpmul(0x400921fb54442d18, fptodp(opBInitProcessFrame->models[i7].rotY));
            uint64_t dpdiv3 = dpdiv(dpmul3, litodp(180));
            dptofp(dpdiv3);
            Float rotX = opBInitProcessFrame->models[i7].rotX;
            uint64_t dpmul4 = dpmul(0x400921fb54442d18, fptodp(rotX));
            vector32->x = dptofp(dpdiv(dpmul4, litodp(180)));
            vector32->y = dptofp(dpdiv3);
            vector32->z = dptofp(dpdiv2);
            callAt<void>(OP_NornMapObj[i7].vtable->setRotationVec, int((OP_NornMapObj + i7).address), int(vector32.address), Float(rotX));
            callAt<void>(OP_NornMapObj[i7].vtable->frameObjectOnOff, int((OP_NornMapObj + i7).address), int(0x1dde988 /* "win1" */), 0);
            callAt<void>(OP_NornMapObj[i7].vtable->frameObjectOnOff, int((OP_NornMapObj + i7).address), int(0x1dde990 /* "light1" */), 0);
            int shadowModel = opBInitProcessFrame->models[i7].shadowModel;
            if (shadowModel)
            {
                LoadFile(shadowModel, w.readBuffer, 0);
                OP_NornMapObj[i7].shadowFrame = LoadMDSFile2(w.readBuffer, MapDataBuffer, 14, 0, 0);
                OP_NornMapObj[i7].shadowY = -20.0f;
            }
        }
        int i7 = 0x1dd73c0;
        int i8 = frame + 0xa80;
        int i9 = 23;
        do
        {
            Quad quad = *Pointer<Quad>(i7);
            Quad quad2 = *Pointer<Quad>(i7 + 16);
            i7 += 32;
            i9--;
            *Pointer<Quad>(i8) = quad;
            *Pointer<Quad>(i8 + 16) = quad2;
            i8 += 32;
        } while (turn(i9 > 0));
        for (int i10 = 0; turn(i10 < 23); i10++)
        {
            int model = opBInitProcessFrame->models2[i10].model;
            if (model)
            {
                LoadFile(model, w.readBuffer, 0);
                loadMDSFile2 = LoadMDSFile2(w.readBuffer, MapDataBuffer, 2, 0, 0);
            }
            if (i10 > 0)
            {
                CFrame_SetAttr(loadMDSFile2, frameAttributes, 1, 64);
                SetFrameAttr(loadMDSFile2, 1);
            }
            if (!i10)
            {
                int frame2 = CFrame_SearchFrame(loadMDSFile2, 0x1dde998 /* "sun3" */);
                sceVu0CopyVector(vector.address, frame2 + 544);
                vector->y += 30.0f;
                vector->z -= 300.0f;
                CFrame_SetPosition(frame2, vector);
            }
            CMapObject_Initialize(OP_NornMapObj2 + i10);
            CObjectFrame_SetFrame(OP_NornMapObj2 + i10, loadMDSFile2, 0);
            OP_NornMapObj2[i10].index = 0;
            OP_NornMapObj2[i10].category = 0;
            Float f2 = 10.0f * opBInitProcessFrame->models2[i10].posZ;
            Float f3 = 10.0f * opBInitProcessFrame->models2[i10].posY;
            vector33->x = 10.0f * opBInitProcessFrame->models2[i10].posX;
            vector33->y = f3;
            vector33->z = f2;
            callAt<void>(OP_NornMapObj2[i10].vtable->setPositionVec, int((OP_NornMapObj2 + i10).address), int(vector33.address), 0);
            uint64_t dpmul2 = dpmul(0x400921fb54442d18, fptodp(opBInitProcessFrame->models2[i10].rotZ));
            uint64_t dpdiv2 = dpdiv(dpmul2, litodp(180));
            dptofp(dpdiv2);
            uint64_t dpmul3 = dpmul(0x400921fb54442d18, fptodp(opBInitProcessFrame->models2[i10].rotY));
            uint64_t dpdiv3 = dpdiv(dpmul3, litodp(180));
            dptofp(dpdiv3);
            Float rotX = opBInitProcessFrame->models2[i10].rotX;
            uint64_t dpmul4 = dpmul(0x400921fb54442d18, fptodp(rotX));
            vector34->x = dptofp(dpdiv(dpmul4, litodp(180)));
            vector34->y = dptofp(dpdiv3);
            vector34->z = dptofp(dpdiv2);
            callAt<void>(OP_NornMapObj2[i10].vtable->setRotationVec, int((OP_NornMapObj2 + i10).address), int(vector34.address), Float(rotX));
        }
        LoadFile(0x1dde9a0 /* "opdat/chara/03p09a.chr" */, w.readBuffer, 0);
        opCharaDataBuffer(g_machine.ram, 6).used = 0;
        CCharacter_LoadPackData(AddressOf(MainMonstorUnit, baseModels[0].charas[1].motionKeyStart[4]), w.readBuffer, 0x1dde9b8 /* "03p09a.cfg" */, CharaDataBuffer + 6, 0);
        CFrameAttr_construct(frameAttributes2);
        frameAttributes2->scissor = 0;
        CFrame_SetAttr(opChara(g_machine.ram, 9).rootFrame, frameAttributes2, 1, 4);
        opChara(g_machine.ram, 9).motionFrame = 10.0f;
        opChara(g_machine.ram, 9).motionSpeed = 0.05f;
        opChara(g_machine.ram, 9).stepMotion = 0;
        opChara(g_machine.ram, 9).lastMotion = 0;
        OBJ_ANIME_SEQ_Initialize(Fuusya);
        opFuusya(g_machine.ram, 0).type = 0;
        opFuusya(g_machine.ram, 0).mode = 0;
        opFuusya(g_machine.ram, 0).start[2] = 0.0f;
        opFuusya(g_machine.ram, 0).start[1] = 0.0f;
        opFuusya(g_machine.ram, 0).start[0] = 0.0f;
        opFuusya(g_machine.ram, 0).end[2] = 0.0f;
        opFuusya(g_machine.ram, 0).end[1] = 0.0f;
        opFuusya(g_machine.ram, 0).end[0] = 0.0f;
        opFuusya(g_machine.ram, 0).speed[1] = 0.0f;
        opFuusya(g_machine.ram, 0).speed[0] = 0.0f;
        opFuusya(g_machine.ram, 0).speed[2] = -0.5f;
        strcpy(Fuusya.address, 0x1dde9c8 /* "hane" */);
        InitObjAnime(w.opBEntryModel[0], Fuusya);
        OBJ_ANIME_SEQ_Initialize(Fuusya + 1);
        opFuusya(g_machine.ram, 1).type = 0;
        opFuusya(g_machine.ram, 1).mode = 0;
        opFuusya(g_machine.ram, 1).start[2] = 0.0f;
        opFuusya(g_machine.ram, 1).start[1] = 0.0f;
        opFuusya(g_machine.ram, 1).start[0] = 0.0f;
        opFuusya(g_machine.ram, 1).end[2] = 0.0f;
        opFuusya(g_machine.ram, 1).end[1] = 0.0f;
        opFuusya(g_machine.ram, 1).end[0] = 0.0f;
        opFuusya(g_machine.ram, 1).speed[1] = 0.0f;
        opFuusya(g_machine.ram, 1).speed[0] = 0.0f;
        opFuusya(g_machine.ram, 1).speed[2] = -0.5f;
        strcpy(0x1e2a290, 0x1dde9c8 /* "hane" */);
        InitObjAnime(w.opBEntryModel[1], Fuusya + 1);
        int i10 = 0;
        for (;;)
        {
            if (i10 >= 12)
            {
                w.opBClearedWord = 0;
                opScript().initAct = 0;
                return;
            }
            loopTurned();
            int n = (Taimatsu + i10).address;
            OBJ_ANIME_SEQ_Initialize(n);
            Taimatsu[i10].type = 3;
            Taimatsu[i10].mode = 4;
            Taimatsu[i10].start[2] = 80.0f;
            Taimatsu[i10].start[1] = 80.0f;
            Taimatsu[i10].start[0] = 80.0f;
            Taimatsu[i10].end[2] = 128.0f;
            Taimatsu[i10].end[1] = 128.0f;
            Taimatsu[i10].end[0] = 128.0f;
            strcpy(n, 0x1dde9d0 /* "effect" */);
            InitObjAnime(TaimatsuFrame[i10], n);
            i10++;
        }
    }

    // void OpC_InitProcess(): the opening's scene C set-up: its script analysed (OPAnalyz), the textures (Initialize,
    // LoadTextureBlock), the map (MapLoad) and the models (OPMdsLoad), the characters' packs, the water (CWater:
    // size, vertices, colour, parameters), the object animations, the sound file from the pack with its reverb and
    // volume, the music's count and started flag cleared (opCMusicCount, opCMusicStarted), the beam's point and the
    // glow (opCBeamPoint 0, opCGlow 1.0). It loads files (LoadFile), which waits: DC_OVERLAY_WAITS.
    DC_OVERLAY_FUNCTION(title, 0x1dbc030, "OpC_InitProcess__Fv", void, OpC_InitProcess, ())
    {
        Frame<0x3d0> frame;
        Pointer<TextureFileEntry> textureFileEntry(frame + 0x60);
        Pointer<TextureFileEntry> textureFileEntry2(frame + 0x6c);
        Pointer<TextureFileEntry> textureFileEntry3(frame + 0x78);
        Pointer<TextureFileEntry> textureFileEntry4(frame + 0x84);
        Pointer<TextureFileEntry> textureFileEntry5(frame + 0x90);
        Pointer<TextureFileEntry> textureFileEntry6(frame + 0x9c);
        Pointer<TextureFileEntry> textureFileEntry7(frame + 0xa8);
        Pointer<TextureFileEntry> textureFileEntry8(frame + 0xb4);
        Pointer<TextureFileEntry> textureFileEntry9(frame + 0xc0);
        Pointer<TextureFileEntry> textureFileEntry10(frame + 0xcc);
        Pointer<TextureFileEntry> textureFileEntry11(frame + 0xd8);
        Pointer<TextureFileEntry> textureFileEntry12(frame + 0xe4);
        Pointer<TextureFileEntry> textureFileEntry13(frame + 0xf0);
        Pointer<TextureFileEntry> textureFileEntry14(frame + 0xfc);
        Pointer<TextureFileEntry> textureFileEntry15(frame + 0x108);
        Pointer<TextureFileEntry> textureFileEntry16(frame + 0x114);
        Pointer<TextureFileEntry> textureFileEntry17(frame + 0x120);
        Pointer<TextureFileEntry> textureFileEntry18(frame + 0x12c);
        Pointer<TextureFileEntry> textureFileEntry19(frame + 0x138);
        Pointer<TextureFileEntry> textureFileEntry20(frame + 0x144);
        Pointer<TextureFileEntry> textureFileEntry21(frame + 0x150);
        Pointer<TextureFileEntry> textureFileEntry22(frame + 0x15c);
        Pointer<TextureFileEntry> textureFileEntry23(frame + 0x168);
        Pointer<FrameAttributes> frameAttributes(frame + 0x1b0);
        Pointer<FrameAttributes> frameAttributes2(frame + 0x210);
        Pointer<FrameAttributes> frameAttributes3(frame + 0x270);
        Pointer<FrameAttributes> frameAttributes4(frame + 0x2d0);
        Pointer<FrameAttributes> frameAttributes5(frame + 0x330);
        World &w = world();
        do
        {
        } while (turn(ReadBGSync()));
        int i = 0x1dd7b60;
        int i2 = textureFileEntry.address;
        int i3 = 9;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            Quad quad2 = *Pointer<Quad>(i + 16);
            i += 32;
            i3--;
            *Pointer<Quad>(i2) = quad;
            *Pointer<Quad>(i2 + 16) = quad2;
            i2 += 32;
        } while (turn(i3 > 0));
        textureFileEntry7->name = GetPackFile2(w.readBuffer, 0x1dded08 /* "fire.img" */, 0);
        textureFileEntry8->name = GetPackFile2(w.readBuffer, 0x1dded18 /* "t0203.img" */, 0);
        textureFileEntry9->name = GetPackFile2(w.readBuffer, 0x1dded28 /* "e01b01.img" */, 0);
        textureFileEntry10->name = GetPackFile2(w.readBuffer, 0x1dded38 /* "e01b02.img" */, 0);
        textureFileEntry11->name = GetPackFile2(w.readBuffer, 0x1dded48 /* "e01b03.img" */, 0);
        textureFileEntry12->name = GetPackFile2(w.readBuffer, 0x1dded58 /* "e01t01.img" */, 0);
        textureFileEntry13->name = GetPackFile2(w.readBuffer, 0x1dded68 /* "t0205.img" */, 0);
        textureFileEntry14->name = GetPackFile2(w.readBuffer, 0x1dded78 /* "t0003.img" */, 0);
        textureFileEntry15->name = GetPackFile2(w.readBuffer, 0x1dded88 /* "e01s03.img" */, 0);
        textureFileEntry16->name = GetPackFile2(w.readBuffer, 0x1dded98 /* "e01s06.img" */, 0);
        textureFileEntry17->name = GetPackFile2(w.readBuffer, 0x1ddeda8 /* "t0001.img" */, 0);
        textureFileEntry18->name = GetPackFile2(w.readBuffer, 0x1ddedb8 /* "gaiji.img" */, 0);
        textureFileEntry19->name = GetPackFile2(w.readBuffer, 0x1ddedc8 /* "fuki256.img" */, 0);
        textureFileEntry20->name = GetPackFile2(w.readBuffer, 0x1ddedd8 /* "syst04.img" */, 0);
        textureFileEntry21->name = GetPackFile2(w.readBuffer, 0x1ddede8 /* "pause.img" */, 0);
        textureFileEntry22->name = GetPackFile2(w.readBuffer, 0x1ddedf8 /* "pause_e.img" */, 0);
        textureFileEntry23->name = GetPackFile2(w.readBuffer, 0x1ddee08 /* "start2.img" */, 0);
        CTextureManager_Initialize(TexManager, 16352);
        CTextureManager_LoadTextureBlock2(TexManager, -1, textureFileEntry);
        LoadFile(0x1ddee20 /* "opdat/norn2/norn2b.pak" */, w.readBuffer, 0);
        textureFileEntry->name = GetPackFile2(w.readBuffer, 0x1ddee38 /* "t0201.img" */, 0);
        textureFileEntry->slot = 12;
        textureFileEntry->value = 0;
        textureFileEntry2->name = GetPackFile2(w.readBuffer, 0x1ddee48 /* "t0206.img" */, 0);
        textureFileEntry2->slot = 12;
        textureFileEntry2->value = 0;
        textureFileEntry3->name = GetPackFile2(w.readBuffer, 0x1ddee58 /* "c01d01.img" */, 0);
        textureFileEntry3->slot = 2;
        textureFileEntry3->value = 0;
        textureFileEntry4->name = GetPackFile2(w.readBuffer, 0x1ddee68 /* "c01d01an.img" */, 0);
        textureFileEntry4->slot = 2;
        textureFileEntry4->value = 0;
        textureFileEntry5->name = GetPackFile2(w.readBuffer, 0x1ddee78 /* "p03a01.img" */, 0);
        textureFileEntry5->slot = 13;
        textureFileEntry5->value = 0;
        textureFileEntry6->name = GetPackFile2(w.readBuffer, 0x1ddee88 /* "p08a01.img" */, 0);
        textureFileEntry6->slot = 14;
        textureFileEntry6->value = 0;
        textureFileEntry7->name = GetPackFile2(w.readBuffer, 0x1ddee98 /* "p07a01.img" */, 0);
        textureFileEntry7->slot = 7;
        textureFileEntry7->value = 0;
        textureFileEntry8->name = GetPackFile2(w.readBuffer, 0x1ddeea8 /* "yokobue.img" */, 0);
        textureFileEntry8->slot = 7;
        textureFileEntry8->value = 0;
        textureFileEntry9->name = GetPackFile2(w.readBuffer, 0x1ddeeb8 /* "p02a01.img" */, 0);
        textureFileEntry9->slot = 8;
        textureFileEntry9->value = 0;
        textureFileEntry10->name = GetPackFile2(w.readBuffer, 0x1ddeec8 /* "guiter.img" */, 0);
        textureFileEntry10->slot = 8;
        textureFileEntry10->value = 0;
        textureFileEntry11->name = 0;
        textureFileEntry11->slot = 0;
        textureFileEntry11->value = 0;
        CTextureManager_LoadTextureBlock2(TexManager, -1, textureFileEntry);
        opCharaTex().texSlot[11] = 2;
        opCharaTex().texSlot[12] = 13;
        opCharaTex().texSlot[13] = 14;
        opCharaTex().texSlot[9] = 3;
        opCharaTex().texSlot[11] = 2;
        opCharaTex().texSlot[12] = 13;
        opCharaTex().texSlot[13] = 14;
        opCharaTex().texSlot[14] = 4;
        opCharaTex().texSlot[15] = 5;
        opCharaTex().texSlot[16] = 6;
        opCharaTex().texSlot[17] = 7;
        opCharaTex().texSlot[18] = 8;
        opCharaTex().texSlot[19] = 9;
        opCharaTex().texSlot[20] = 9;
        opCharaTex().texSlot[1] = 15;
        opCharaTex().texSlot[4] = 15;
        opCharaTex().texSlot[3] = 16;
        opCharaTex().texSlot[5] = 17;
        CSound_SetReverb(CSnd, 0, 3, 20);
        CSound_SetReverb(CSnd, 1, 4, 5);
        CSound_LoadSoundFileFromPack(CSnd, 0x1ddeed8 /* "o03a.txt" */, w.readBuffer);
        CSound_SetVol(CSnd, 15, 256);
        CSound_SetVol(CSnd, 14, 256);
        CSound_SetVol(CSnd, 13, 256);
        CSound_SetVol(CSnd, 12, 256);
        CSound_SQ_Play(CSnd, 1, 0);
        *Pointer<Quad>(frame + 0x180) = *Pointer<Quad>(0x1dd7c80);
        OpPlayVolPanSE(frame + 0x180, 50.0f, 500.0f, 15, 16, 21);
        *Pointer<Quad>(frame + 0x190) = *Pointer<Quad>(0x1dd7c90);
        OpPlayVolPanSE(frame + 0x190, 50.0f, 500.0f, 15, 16, 22);
        *Pointer<Quad>(frame + 0x1a0) = *Pointer<Quad>(0x1dd7ca0);
        OpPlayVolPanSE(frame + 0x1a0, 100.0f, 300.0f, 15, 16, 24);
        CSound_Step(CSnd);
        w.opCMusicStarted = 0;
        w.opCMusicCount = 0;
        opCharaDataBuffer(g_machine.ram, 0).used = 0;
        CCharacter_LoadPackData(AddressOf(MainMonstorUnit, baseModels[1].charas[0].motionKeyStart[4]), w.readBuffer, 0x1ddeee8 /* "04c01d.cfg" */, CharaDataBuffer, 0);
        CFrameAttr_construct(frameAttributes);
        frameAttributes->scissor = 0;
        CFrame_SetAttr(opChara(g_machine.ram, 11).rootFrame, frameAttributes, 1, 4);
        opChara(g_machine.ram, 11).motionFrame = 10.0f;
        opChara(g_machine.ram, 11).motionSpeed = 0.05f;
        opChara(g_machine.ram, 11).stepMotion = 0;
        opChara(g_machine.ram, 11).lastMotion = 0;
        CCharacter_LoadPackData(AddressOf(MainMonstorUnit, baseModels[3].charas[0].motionKeyStart[4]), w.readBuffer, 0x1ddeef8 /* "04p07a.cfg" */, CharaDataBuffer, 0);
        CFrameAttr_construct(frameAttributes2);
        frameAttributes2->scissor = 0;
        CFrame_SetAttr(opChara(g_machine.ram, 17).rootFrame, frameAttributes2, 1, 4);
        opChara(g_machine.ram, 17).motionFrame = 10.0f;
        opChara(g_machine.ram, 17).motionSpeed = 0.05f;
        opChara(g_machine.ram, 17).stepMotion = 0;
        opChara(g_machine.ram, 17).lastMotion = 0;
        CCharacter_LoadPackData(AddressOf(MainMonstorUnit, baseModels[3].charas[1].motionKeyStart[4]), w.readBuffer, 0x1ddef08 /* "04p02a.cfg" */, CharaDataBuffer, 0);
        CFrameAttr_construct(frameAttributes3);
        frameAttributes3->scissor = 0;
        CFrame_SetAttr(opChara(g_machine.ram, 18).rootFrame, frameAttributes3, 1, 4);
        opChara(g_machine.ram, 18).motionFrame = 10.0f;
        opChara(g_machine.ram, 18).motionSpeed = 0.05f;
        opChara(g_machine.ram, 18).stepMotion = 0;
        opChara(g_machine.ram, 18).lastMotion = 0;
        CCharacter_LoadPackData(AddressOf(MainMonstorUnit, baseModels[1].charas[1].motionKeyStart[4]), w.readBuffer, 0x1ddef18 /* "04p03a.cfg" */, CharaDataBuffer, 0);
        CFrameAttr_construct(frameAttributes4);
        frameAttributes4->scissor = 0;
        CFrame_SetAttr(opChara(g_machine.ram, 12).rootFrame, frameAttributes4, 1, 4);
        opChara(g_machine.ram, 12).motionFrame = 10.0f;
        opChara(g_machine.ram, 12).motionSpeed = 0.05f;
        opChara(g_machine.ram, 12).stepMotion = 0;
        opChara(g_machine.ram, 12).lastMotion = 0;
        opCharaDataBuffer(g_machine.ram, 6).used = 0;
        CCharacter_LoadPackData(AddressOf(MainMonstorUnit, baseModels[1].charas[2].motionKeyStart[4]), w.readBuffer, 0x1ddef28 /* "04p08a.cfg" */, CharaDataBuffer + 6, 0);
        CFrameAttr_construct(frameAttributes5);
        frameAttributes5->scissor = 0;
        CFrame_SetAttr(opChara(g_machine.ram, 13).rootFrame, frameAttributes5, 1, 4);
        opChara(g_machine.ram, 13).motionFrame = 10.0f;
        opChara(g_machine.ram, 13).motionSpeed = 0.05f;
        opChara(g_machine.ram, 13).stepMotion = 0;
        opChara(g_machine.ram, 13).lastMotion = 0;
        w.opObjCount = 0;
        OPAnalyz(0x1ddef40 /* "opdat/norn2.cfg" */);
        OPMdsLoad();
        MapLoad();
        for (int i4 = 0; turn(i4 < 2); i4++)
        {
            int n = (Fuusya_2 + i4).address;
            OBJ_ANIME_SEQ_Initialize(n);
            Fuusya_2[i4].type = 0;
            Fuusya_2[i4].mode = 0;
            Fuusya_2[i4].start[2] = 0.0f;
            Fuusya_2[i4].start[1] = 0.0f;
            Fuusya_2[i4].start[0] = 0.0f;
            Fuusya_2[i4].end[2] = 0.0f;
            Fuusya_2[i4].end[1] = 0.0f;
            Fuusya_2[i4].end[0] = 0.0f;
            Fuusya_2[i4].speed[1] = 0.0f;
            Fuusya_2[i4].speed[0] = 0.0f;
            Fuusya_2[i4].speed[2] = -0.5f;
            strcpy(n, 0x1ddef50 /* "hane" */);
            InitObjAnime(w.opMapModels[uint32_t(i4)], n);
        }
        for (int i4 = 0; turn(i4 < 8); i4++)
        {
            int n = (Taimatsu_2 + i4).address;
            OBJ_ANIME_SEQ_Initialize(n);
            Taimatsu_2[i4].type = 3;
            Taimatsu_2[i4].mode = 4;
            Taimatsu_2[i4].start[2] = 80.0f;
            Taimatsu_2[i4].start[1] = 80.0f;
            Taimatsu_2[i4].start[0] = 80.0f;
            Taimatsu_2[i4].end[2] = 128.0f;
            Taimatsu_2[i4].end[1] = 128.0f;
            Taimatsu_2[i4].end[0] = 128.0f;
            strcpy(n, 0x1ddef58 /* "effect" */);
            InitObjAnime(TaimatsuFrame_2->frames[i4], n);
        }
        OBJ_ANIME_SEQ_Initialize(Taimatsu_2 + 8);
        opTaimatsu(g_machine.ram, 8).type = 3;
        opTaimatsu(g_machine.ram, 8).mode = 4;
        opTaimatsu(g_machine.ram, 8).start[0] = 110.0f;
        opTaimatsu(g_machine.ram, 8).start[2] = 120.0f;
        opTaimatsu(g_machine.ram, 8).start[1] = 120.0f;
        opTaimatsu(g_machine.ram, 8).end[0] = 128.0f;
        opTaimatsu(g_machine.ram, 8).end[2] = 125.0f;
        opTaimatsu(g_machine.ram, 8).end[1] = 125.0f;
        strcpy(0x1e2b170, 0x1ddef60 /* "hikari" */);
        InitObjAnime(taimatsuFrames().frames[8], Taimatsu_2 + 8);
        *Pointer<Quad>(frame + 0x390) = *Pointer<Quad>(0x1dd7cb0);
        *Pointer<Quad>(frame + 0x3a0) = *Pointer<Quad>(0x1dd7cc0);
        *Pointer<Quad>(frame + 0x3b0) = *Pointer<Quad>(0x1dd7cd0);
        *Pointer<Quad>(frame + 0x3c0) = *Pointer<Quad>(0x1dd7ce0);
        CWater_SetVertex(Water_2, frame + 0x390, frame + 0x3a0, frame + 0x3b0, frame + 0x3c0);
        CFrame_SetPosition2(AddressOf(Water_2 + 1, heights), 0.0f, -10.0f, 0.0f);
        CWater_SetSize(Water_2, 32, 32, WaterBuffer);
        CWater_SetParam(Water_2, 0.1f, 0.015f, 0.0f, 2.0f);
        CWater_SetColor(Water_2, 128, 128, 128, 128);
        for (int i4 = 0; turn(i4 < 3); i4++)
        {
            for (int i5 = 0; turn(i5 < 8); i5++)
                CBomb[i4].active[i5] = 0;
        }
        int i4 = 0;
        for (;;)
        {
            if (i4 >= 3)
            {
                w.opCBeamPoint = 0;
                w.opCGlow = 1.0f;
                opScript().initAct = 0;
                return;
            }
            loopTurned();
            Member(CMajinBeem, active, uint32_t(i4 * 1728 + 0x1e2c494)) = 0;
            Member(CMajinBeem, glowAlpha, uint32_t(i4 * 1728 + 0x1e2c490)) = 0.0f;
            i4++;
        }
    }
    DC_OVERLAY_WAITS(title, 0x1dbc030);

    // void MajinBeemProcess(): the opening's demon beam: while on (0x1DE2064), from the next of the six body points
    // (opCBeamPoint into "yubi", "heso", "l_asi", "r_asi", "kuti", "toutyou": CFrame::SearchFrame, GetLWMatrix) its
    // place, the beam stepped and drawn (CMajinBeem::Step, Draw, Draw2) with its texture group reloaded.
    DC_OVERLAY_FUNCTION(title, 0x1dc24a0, "MajinBeemProcess__Fv", void, MajinBeemProcess, ())
    {
        Frame<0x130> frame;
        Pointer<MajinBeemProcessFrame> majinBeemProcessFrame(frame + 0x0);
        Pointer<FMatrix> matrix(frame + 0x90);
        Pointer<FVector> vector(frame + 0xd0);
        Pointer<FMatrix> matrix2(frame + 0xe0);
        World &w = world();
        int i = 0x1dda960;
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
        *Pointer<uint64_t>(i2) = *Pointer<uint64_t>(i);
        if (opScript().beamOn)
        {
            Float f2;
            if (opScript().act == 5)
                f2 = 4.5f;
            else
                f2 = 8.0f;
            int beamPoint = opScript().beamPoint;
            if (opScript().byte565)
            {
                int frame2 = CFrame_SearchFrame(opChara(g_machine.ram, 1).rootFrame, majinBeemProcessFrame->beamFrames[w.opCBeamPoint]);
                w.opCBeamPoint++;
                if (frame2)
                {
                    CFrame_GetLWMatrix(frame2, matrix);
                    beemPos().x = matrix->m30;
                    beemPos().y = matrix->m31;
                    beemPos().z = matrix->m32;
                }
                int frame3 = CFrame_SearchFrame(Cam[w.opDancerScene].rootFrame, 0x1ddf9b0 /* "end" */);
                if (frame3)
                {
                    CFrame_GetLWMatrix(frame3, matrix);
                    beemPos2().x = matrix->m30;
                    beemPos2().y = matrix->m31;
                    beemPos2().z = matrix->m32;
                }
                int n = w.opCBeamPoint - 1;
                if (n != 2 && n != 3)
                {
                    int n2 = AddressOf(CBeem, points[beamPoint * 108]).address;
                    sceVu0CopyVector(n2 + 960, pos2.address);
                    Member(CMajinBeem, speed, uint32_t(beamPoint * 1728 + 0x1e2c4a0)) = f2;
                    for (int i4 = 0; turn(i4 < 60); i4++)
                    {
                        sceVu0CopyVector(n2 + (i4 << 4), pos.address);
                        Member(CMajinBeem, phase, uint32_t(beamPoint * 1728 + 0x1e2c1c0)) = 0;
                        CBeem->ages[i4 + beamPoint * 432] = 0 - i4;
                        CBeem->alphas[i4 + beamPoint * 432] = 128.0f - Float(i4 << 1);
                        Float f3 = 20.0f - Float(i4 / 3);
                        CBeem->sizes[i4 + beamPoint * 432] = f3;
                        if (f3 < 8.0f)
                            CBeem->sizes[i4 + beamPoint * 432] = 8.0f;
                        Member(CMajinBeem, active, uint32_t(beamPoint * 1728 + 0x1e2c494)) = 1;
                    }
                    for (int i4 = 0; turn(i4 < 10); i4++)
                        CBeem->sizes[i4 + beamPoint * 432] = 20.0f;
                    Member(CMajinBeem, glowAlpha, uint32_t(beamPoint * 1728 + 0x1e2c490)) = 128.0f;
                    Member(CMajinBeem, glowSize, uint32_t(beamPoint * 1728 + 0x1e2c3a0)) = 32.0f;
                }
                else
                {
                    int n2 = AddressOf(CBeem, points[beamPoint * 108]).address;
                    sceVu0CopyVector(n2 + 960, pos2.address);
                    Member(CMajinBeem, speed, uint32_t(beamPoint * 1728 + 0x1e2c4a0)) = f2;
                    for (int i4 = 0; turn(i4 < 60); i4++)
                    {
                        sceVu0CopyVector(n2 + (i4 << 4), pos.address);
                        Member(CMajinBeem, phase, uint32_t(beamPoint * 1728 + 0x1e2c1c0)) = 0;
                        CBeem->ages[i4 + beamPoint * 432] = 0 - i4;
                        CBeem->alphas[i4 + beamPoint * 432] = 128.0f - Float(i4 << 1);
                        Float f3 = 20.0f - Float(i4 / 3);
                        CBeem->sizes[i4 + beamPoint * 432] = f3;
                        if (f3 < 8.0f)
                            CBeem->sizes[i4 + beamPoint * 432] = 8.0f;
                        Member(CMajinBeem, active, uint32_t(beamPoint * 1728 + 0x1e2c494)) = 1;
                    }
                    for (int i4 = 0; turn(i4 < 10); i4++)
                        CBeem->sizes[i4 + beamPoint * 432] = 20.0f;
                    Member(CMajinBeem, glowAlpha, uint32_t(beamPoint * 1728 + 0x1e2c490)) = 128.0f;
                    Member(CMajinBeem, glowSize, uint32_t(beamPoint * 1728 + 0x1e2c3a0)) = 48.0f;
                }
            }
            else
            {
                int n = AddressOf(CBeem, points[beamPoint * 108]).address;
                int n2 = (beamPoint << 4) + g_CScript.address;
                sceVu0CopyVector(n + 960, n2 + 1440);
                Member(CMajinBeem, speed, uint32_t(beamPoint * 1728 + 0x1e2c4a0)) = f2;
                for (int i4 = 0; turn(i4 < 60); i4++)
                {
                    sceVu0CopyVector(n + (i4 << 4), n2 + 1392);
                    Member(CMajinBeem, phase, uint32_t(beamPoint * 1728 + 0x1e2c1c0)) = 0;
                    CBeem->ages[i4 + beamPoint * 432] = 0 - i4;
                    CBeem->alphas[i4 + beamPoint * 432] = 128.0f - Float(i4 << 1);
                    Float f3 = 20.0f - Float(i4 / 3);
                    CBeem->sizes[i4 + beamPoint * 432] = f3;
                    if (f3 < 8.0f)
                        CBeem->sizes[i4 + beamPoint * 432] = 8.0f;
                    Member(CMajinBeem, active, uint32_t(beamPoint * 1728 + 0x1e2c494)) = 1;
                }
                for (int i4 = 0; turn(i4 < 10); i4++)
                    CBeem->sizes[i4 + beamPoint * 432] = 20.0f;
                Member(CMajinBeem, glowAlpha, uint32_t(beamPoint * 1728 + 0x1e2c490)) = 128.0f;
                Member(CMajinBeem, glowSize, uint32_t(beamPoint * 1728 + 0x1e2c3a0)) = 0.0f;
            }
            opScript().beamOn = 0;
        }
        CTextureManager_ReloadTexture(TexManager, 0, 17);
        for (int i4 = 0; turn(i4 < 3); i4++)
        {
            if (!w.opPause)
            {
                int n = i4 * 9;
                CMajinBeem_Step(AddressOf(CBeem, points[n * 12]));
            }
            int n = i4 * 9;
            CMajinBeem_Draw(AddressOf(CBeem, points[n * 12]), OP_MainCamera);
        }
        if (!opScript().actors[1].on)
            return;
        if (opScript().act != 5)
            return;
        int opCBeamPoint = w.opCBeamPoint;
        int n;
        if (uint32_t(opCBeamPoint) < 1)
            n = 0;
        else
            n = opCBeamPoint - 1;
        int frame2 = CFrame_SearchFrame(opChara(g_machine.ram, 1).rootFrame, *Pointer<uint32_t>(n * 4 + majinBeemProcessFrame.address + 96));
        if (!frame2)
            return;
        CFrame_GetLWMatrix(frame2, matrix2);
        vector->x = matrix2->m30;
        vector->y = matrix2->m31;
        vector->z = matrix2->m32;
        w.opBScene = Cam[w.opDancerScene].rootFrame.address;
        sceVu0CopyVector(frame + 0x120, w.opBScene + 544);
        int beamPoint = opScript().beamPoint;
        int n2 = beamPoint * 9;
        CMajinBeem_Draw2(AddressOf(CBeem, points[n2 * 12]), OP_MainCamera, vector, frame + 0x120);
    }

    // void OpB_DrawProcess(): the opening's second part drawn: its scene (opBScene), the dancers, the map.
    DC_OVERLAY_FUNCTION(title, 0x1dbb220, "OpB_DrawProcess__Fv", void, OpB_DrawProcess, ())
    {
        Frame<0x60> frame;
        World &w = world();
        MGSetRenderInfo(mgRenderInfo().projScaleX, 0.5f, Float(65535));
        CTextureManager_ReloadTexture(TexManager, 0, 10);
        int act = opScript().act;
        if (act != 2)
        {
            if (act == 1)
            {
                for (int i = 0; turn(i < 68); i++)
                    callAt<void>(OP_NornMapObj[i].vtable->draw, int((OP_NornMapObj + i).address));
                CTextureManager_ReloadTexture(TexManager, 0, 11);
                for (int i = 0; turn(i < 23); i++)
                    callAt<void>(OP_NornMapObj2[i].vtable->draw, int((OP_NornMapObj2 + i).address));
            }
        }
        else
        {
            setTexAnime();
            CMapObject_Draw(OP_ToanMapObj);
        }
        if (w.opObjCount > 0)
        {
            CTextureManager_ReloadTexture(TexManager, GetVif1Packet(), 0);
            w.opBScene = Cam[w.opDancerScene].rootFrame.address;
            sceVu0CopyVector(frame + 0x40, w.opBScene + 544);
            if (!w.opPause)
                CFireOmni_FireStep(g_CFire_2);
            CFireOmni_FireCreate(g_CFire_2);
            for (int i = 0; turn(i < w.opObjCount); i++)
            {
                Float z = Member(FVector, z, uint32_t((OP_FirePosition + (i * 16 + 8)).address));
                Float y4 = Member(FVector, y, uint32_t((OP_FirePosition + (i * 16 + 4)).address));
                opFireB().posX = 10.0f * (OP_FirePosition + i * 16).as<FVector>()->x;
                opFireB().posY = 10.0f * y4;
                opFireB().posZ = 10.0f * z;
                opFireB().posW = 1.0f;
                if (Element(OpFires, kind, (OP_FireFlg + i * 4).address) == 1)
                    CFireOmni_DrawFire(g_CFire_2, 1, 1, OP_MainCamera, frame + 0x40, Element(OpFires, size, (OP_FireScale + i * 4).address), 3, 15.0f);
                else
                    CFireOmni_DrawFire(g_CFire_2, 1, 1, OP_MainCamera, frame + 0x40, Element(OpFires, size, (OP_FireScale + i * 4).address), 2, 15.0f);
            }
        }
        if (opScript().cue == 3)
        {
            Pointer<CFrame> frame2(CFrame_SearchFrame(opChara(g_machine.ram, 8).rootFrame, 0x1ddeb48 /* "soup_nakami" */));
            if (frame2)
                frame2->attr.drawFlags = 0;
        }
        CTextureManager_ReloadTexture(TexManager, 0, 23);
        Pointer<CTexture> texture2(CTextureManager_GetTexture2(TexManager, 0x1ddeb58 /* "shadow_buff" */, -1));
        MGBeginDrawShadow(int(texture2->tex0));
        for (int i = 8; turn(i < 12); i++)
        {
            if (g_CScript->actors[i].on)
            {
                if (!w.opPause)
                    CCharacter_ShadowStep(Chara_3 + i);
                CCharacter_DrawShadow(Chara_3 + i);
            }
        }
        MGEndDrawShadow(52);
        for (int i = 8; turn(i < 12); i++)
        {
            if (g_CScript->actors[i].on)
            {
                CTextureManager_ReloadTexture(TexManager, 0, CharaTex->texSlot[i]);
                if (!w.opPause)
                {
                    int n = (Chara_3 + i).address;
                    CCharacter_Step(n);
                    CCharacter_ClothStep(n, 0);
                }
                if (i == 9)
                    FaceChange_title(i);
                CCharacter_Draw(Chara_3 + i);
            }
        }
        if (opScript().act == 2)
        {
            CTextureManager_ReloadTexture(TexManager, 0, 22);
            if (!w.opPause)
                CCharacter_Step(Komono);
            CCharacter_Draw(Komono);
        }
        if (opScript().act == 1)
        {
            CTextureManager_ReloadTexture(TexManager, 0, 23);
            Pointer<CTexture> texture22(CTextureManager_GetTexture2(TexManager, 0x1ddeb58 /* "shadow_buff" */, -1));
            MGBeginDrawShadow(int(texture22->tex0));
            int act2 = opScript().act;
            if (act2 != 2)
            {
                if (act2 == 1)
                {
                    for (int i = 0; turn(i < 68); i++)
                        CMapObject_DrawShadow(OP_NornMapObj + i, 0);
                }
            }
            else
                CMapObject_DrawShadow(OP_ToanMapObj, 0);
            MGEndDrawShadow(52);
        }
        if (opScript().act == 2)
            return;
        CTextureManager_ReloadTexture(TexManager, 0, 21);
        *Pointer<uint64_t>(frame + 0x58) = *Pointer<uint64_t>(0x2a2258);
        DepthOfField(frame + 0x58, 2, 64, 0);
    }

    // void MoveDancers(): the opening's dancers stepped by their scene (opDancerScene).
    DC_OVERLAY_FUNCTION(title, 0x1db75d0, "MoveDancers__Fv", void, MoveDancers, ())
    {
        Frame<0x100> frame;
        Pointer<FMatrix> matrix(frame + 0xc0);
        int i = 0x1dd6700;
        int i2 = frame + 0x30;
        int i3 = 4;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            Quad quad2 = *Pointer<Quad>(i + 16);
            i += 32;
            i3--;
            *Pointer<Quad>(i2) = quad;
            *Pointer<Quad>(i2 + 16) = quad2;
            i2 += 32;
        } while (turn(i3 > 0));
        Float f2 = asFloat(*Pointer<uint32_t>(i + 8));
        *Pointer<uint64_t>(i2) = *Pointer<uint64_t>(i);
        *Pointer<uint32_t>(i2 + 8) = f2.bits;
        if (!opScript().actors[7].onDancer)
            return;
        for (int i4 = 0; turn(i4 < 35); i4++)
        {
            int frame2 = CFrame_SearchFrame(Cam[world().opDancerScene].rootFrame, *Pointer<uint32_t>(i4 * 4 + (frame + 0) + 48));
            if (frame2)
            {
                CFrame_GetLWMatrix(frame2, matrix);
                DancerPos[i4].x = matrix->m30;
                DancerPos[i4].y = matrix->m31;
                DancerPos[i4].z = matrix->m32;
                DancerRot[i4].x = 0.0f;
                uint64_t fptodp2 = fptodp(atan2f(matrix->m20, matrix->m22));
                DancerRot[i4].y = dptofp(dpadd(0x400921fb54442d18, fptodp2));
                DancerRot[i4].z = 0.0f;
            }
        }
    }

    // void DrawDancer(): the opening's dancers drawn.
    DC_OVERLAY_FUNCTION(title, 0x1dc1a00, "DrawDancer__Fv", void, DrawDancer, ())
    {
        Frame<0xd0> frame;
        Pointer<FMatrix> matrix(frame + 0x50);
        Pointer<FMatrix> matrix2(frame + 0x90);
        World &w = world();
        if (opScript().actors[19].on)
        {
            CTextureManager_ReloadTexture(TexManager, 0, opCharaTex().texSlot[19]);
            opCharaF().frameA = opChara(g_machine.ram, 19).rootFrame.address;
            int frame2 = CFrame_SearchFrame(Cam[w.opDancerScene].rootFrame, 0x1ddf948 /* "p15a1" */);
            if (frame2)
            {
                CFrame_GetLWMatrix(frame2, matrix);
                Float atan2f2 = atan2f(matrix->m20, matrix->m22);
                CFrame_SetRotation(opCharaF().frameA, 0.0f, atan2f2, 0.0f);
                CFrame_SetPosition2(opCharaF().frameA, matrix->m30, matrix->m31, matrix->m32);
                LightSet(matrix->m30, matrix->m31, matrix->m32, 0);
                MGDraw(opCharaF().frameA);
                int frame3 = CFrame_SearchFrame(opCharaF().frameA, 0x1ddf950 /* "r_foot" */);
                if (frame3)
                {
                    CFrame_GetLWMatrix(frame3, matrix);
                    DrawShadow_title(10, matrix->m30, matrix->m31, matrix->m32);
                }
                int frame4 = CFrame_SearchFrame(opCharaF().frameA, 0x1ddf958 /* "l_foot" */);
                if (frame4)
                {
                    CFrame_GetLWMatrix(frame4, matrix);
                    DrawShadow_title(11, matrix->m30, matrix->m31, matrix->m32);
                }
            }
            CTextureManager_ReloadTexture(TexManager, 0, opCharaTex().texSlot[19]);
            opCharaF().frameB = opChara(g_machine.ram, 19).rootFrame.address;
            int frame3 = CFrame_SearchFrame(Cam[w.opDancerScene].rootFrame, 0x1ddf960 /* "p15a2" */);
            if (frame3)
            {
                CFrame_GetLWMatrix(frame3, matrix);
                Float atan2f2 = atan2f(matrix->m20, matrix->m22);
                CFrame_SetRotation(opCharaF().frameB, 0.0f, atan2f2, 0.0f);
                CFrame_SetPosition2(opCharaF().frameB, matrix->m30, matrix->m31, matrix->m32);
                LightSet(matrix->m30, matrix->m31, matrix->m32, 0);
                MGDraw(opCharaF().frameB);
                int frame4 = CFrame_SearchFrame(opCharaF().frameB, 0x1ddf950 /* "r_foot" */);
                if (frame4)
                {
                    CFrame_GetLWMatrix(frame4, matrix);
                    DrawShadow_title(12, matrix->m30, matrix->m31, matrix->m32);
                }
                int frame5 = CFrame_SearchFrame(opCharaF().frameB, 0x1ddf958 /* "l_foot" */);
                if (frame5)
                {
                    CFrame_GetLWMatrix(frame5, matrix);
                    DrawShadow_title(13, matrix->m30, matrix->m31, matrix->m32);
                }
            }
        }
        if (!opScript().actors[20].on)
            return;
        CTextureManager_ReloadTexture(TexManager, 0, opCharaTex().texSlot[20]);
        opCharaF().frameC = opChara(g_machine.ram, 20).rootFrame.address;
        int frame2 = CFrame_SearchFrame(Cam[w.opDancerScene].rootFrame, 0x1ddf968 /* "p16a1" */);
        if (!frame2)
            return;
        CFrame_GetLWMatrix(frame2, matrix2);
        Float atan2f2 = atan2f(matrix2->m20, matrix2->m22);
        CFrame_SetRotation(opCharaF().frameC, 0.0f, atan2f2, 0.0f);
        CFrame_SetPosition2(opCharaF().frameC, matrix2->m30, matrix2->m31, matrix2->m32);
        LightSet(matrix2->m30, matrix2->m31, matrix2->m32, 0);
        MGDraw(opCharaF().frameC);
        int frame3 = CFrame_SearchFrame(opCharaF().frameC, 0x1ddf950 /* "r_foot" */);
        if (frame3)
        {
            CFrame_GetLWMatrix(frame3, matrix2);
            DrawShadow_title(14, matrix2->m30, matrix2->m31, matrix2->m32);
        }
        int frame4 = CFrame_SearchFrame(opCharaF().frameC, 0x1ddf958 /* "l_foot" */);
        if (!frame4)
            return;
        CFrame_GetLWMatrix(frame4, matrix2);
        DrawShadow_title(15, matrix2->m30, matrix2->m31, matrix2->m32);
    }

    // void MapLoad(): the opening's map loaded (opMapModels): its models, collisions and textures. It waits:
    // DC_OVERLAY_WAITS.
    DC_OVERLAY_FUNCTION(title, 0x1dbe5a0, "MapLoad__Fv", void, MapLoad, ())
    {
        Frame<0x1570> frame;
        Pointer<OpMapLoadFrame> opMapLoadFrame(frame + 0x0);
        Pointer<FrameAttributes> frameAttributes(frame + 0x9f0);
        Pointer<FVector3> vector3(frame + 0x1530);
        Pointer<FVector3> vector32(frame + 0x1540);
        Pointer<FVector3> vector33(frame + 0x1550);
        Pointer<FVector3> vector34(frame + 0x1560);
        World &w = world();
        int i = 0x1dd7f30;
        int i2 = frame + 0x90;
        int i3 = 75;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            Quad quad2 = *Pointer<Quad>(i + 16);
            i += 32;
            i3--;
            *Pointer<Quad>(i2) = quad;
            *Pointer<Quad>(i2 + 16) = quad2;
            i2 += 32;
        } while (turn(i3 > 0));
        CFrameAttr_construct(frameAttributes);
        frameAttributes->renderByte = 1;
        mapDataBuffer().used = 0;
        int loadMDSFile2 = 0;
        for (int i4 = 0; turn(i4 < 75); i4++)
        {
            int file = Member(OpMapLoadFrame, places[0].file, i4 * 32 + opMapLoadFrame.address + 144);
            if (file)
            {
                LoadFile(file, w.readBuffer, 0);
                loadMDSFile2 = LoadMDSFile2(w.readBuffer, MapDataBuffer, 2, 0, 0);
            }
            if (i4 == 4)
                w.opMapModels[0] = loadMDSFile2;
            if (i4 == 5)
                w.opMapModels[1] = loadMDSFile2;
            if (i4 >= 67 && i4 < 75)
                Fuusya_2->speed[i4 + 1].bits = loadMDSFile2;
            SetFrameAttr(loadMDSFile2, 1);
            CFrame_SetAttr(loadMDSFile2, frameAttributes, 1, 64);
            CMapObject_Initialize(OP_NornMapObj + i4);
            CObjectFrame_SetFrame(OP_NornMapObj + i4, loadMDSFile2, 0);
            OP_NornMapObj[i4].index = 0;
            OP_NornMapObj[i4].category = 0;
            Float f2 = 10.0f * Member(OpMapLoadFrame, places[0].z, i4 * 32 + opMapLoadFrame.address + 160);
            Float f3 = 10.0f * Member(OpMapLoadFrame, places[0].y, i4 * 32 + opMapLoadFrame.address + 156);
            vector3->x = 10.0f * Member(OpMapLoadFrame, places[0].x, i4 * 32 + opMapLoadFrame.address + 152);
            vector3->y = f3;
            vector3->z = f2;
            callAt<void>(OP_NornMapObj[i4].vtable->setPositionVec, int((OP_NornMapObj + i4).address), int(vector3.address), 0);
            uint64_t dpmul2 = dpmul(0x400921fb54442d18, fptodp(Member(OpMapLoadFrame, places[0].rotZ, i4 * 32 + opMapLoadFrame.address + 172)));
            uint64_t dpdiv2 = dpdiv(dpmul2, litodp(180));
            dptofp(dpdiv2);
            uint64_t dpmul3 = dpmul(0x400921fb54442d18, fptodp(Member(OpMapLoadFrame, places[0].rotY, i4 * 32 + opMapLoadFrame.address + 168)));
            uint64_t dpdiv3 = dpdiv(dpmul3, litodp(180));
            dptofp(dpdiv3);
            Float rotX = Member(OpMapLoadFrame, places[0].rotX, i4 * 32 + opMapLoadFrame.address + 164);
            uint64_t dpmul4 = dpmul(0x400921fb54442d18, fptodp(rotX));
            vector32->x = dptofp(dpdiv(dpmul4, litodp(180)));
            vector32->y = dptofp(dpdiv3);
            vector32->z = dptofp(dpdiv2);
            callAt<void>(OP_NornMapObj[i4].vtable->setRotationVec, int((OP_NornMapObj + i4).address), int(vector32.address), Float(rotX));
            callAt<void>(OP_NornMapObj[i4].vtable->frameObjectOnOff, int((OP_NornMapObj + i4).address), int(0x1ddf5e8 /* "win1" */), 0);
            callAt<void>(OP_NornMapObj[i4].vtable->frameObjectOnOff, int((OP_NornMapObj + i4).address), int(0x1ddf5f0 /* "light1" */), 0);
            int word04 = Member(OpMapLoadFrame, places[0].word04, i4 * 32 + opMapLoadFrame.address + 148);
            if (word04)
            {
                LoadFile(word04, w.readBuffer, 0);
                OP_NornMapObj[i4].shadowFrame = LoadMDSFile2(w.readBuffer, MapDataBuffer, 14, 0, 0);
                OP_NornMapObj[i4].shadowY = -20.0f;
            }
        }
        int i4 = 0x1dd8890;
        int i5 = frame + 0xa50;
        int i6 = 87;
        do
        {
            Quad quad = *Pointer<Quad>(i4);
            Quad quad2 = *Pointer<Quad>(i4 + 16);
            i4 += 32;
            i6--;
            *Pointer<Quad>(i5) = quad;
            *Pointer<Quad>(i5 + 16) = quad2;
            i5 += 32;
        } while (turn(i6 > 0));
        int loadMDSFile22 = 0;
        for (int i7 = 0; turn(i7 < 87); i7++)
        {
            int file = opMapLoadFrame->places2[i7].file;
            if (file)
            {
                LoadFile(file, w.readBuffer, 0);
                loadMDSFile22 = LoadMDSFile2(w.readBuffer, MapDataBuffer, 2, 0, 0);
            }
            if (i7 > 0)
            {
                CFrame_SetAttr(loadMDSFile22, frameAttributes, 1, 64);
                SetFrameAttr(loadMDSFile22, 1);
            }
            if (i7 == 41)
                taimatsuFrames().frames[8] = Pointer<CFrame>(loadMDSFile22);
            if (!i7)
                CFrame_SetPosition2(CFrame_SearchFrame(loadMDSFile22, 0x1ddf5f8 /* "sun3" */), 420.0f, 400.0f, -30.0f);
            CMapObject_Initialize(OP_NornMapObj2 + i7);
            CObjectFrame_SetFrame(OP_NornMapObj2 + i7, loadMDSFile22, 0);
            OP_NornMapObj2[i7].index = 0;
            OP_NornMapObj2[i7].category = 0;
            Float f2 = 10.0f * opMapLoadFrame->places2[i7].z;
            Float f3 = 10.0f * opMapLoadFrame->places2[i7].y;
            vector33->x = 10.0f * opMapLoadFrame->places2[i7].x;
            vector33->y = f3;
            vector33->z = f2;
            callAt<void>(OP_NornMapObj2[i7].vtable->setPositionVec, int((OP_NornMapObj2 + i7).address), int(vector33.address), 0);
            uint64_t dpmul2 = dpmul(0x400921fb54442d18, fptodp(opMapLoadFrame->places2[i7].rotZ));
            uint64_t dpdiv2 = dpdiv(dpmul2, litodp(180));
            dptofp(dpdiv2);
            uint64_t dpmul3 = dpmul(0x400921fb54442d18, fptodp(opMapLoadFrame->places2[i7].rotY));
            uint64_t dpdiv3 = dpdiv(dpmul3, litodp(180));
            dptofp(dpdiv3);
            Float rotX = opMapLoadFrame->places2[i7].rotX;
            uint64_t dpmul4 = dpmul(0x400921fb54442d18, fptodp(rotX));
            vector34->x = dptofp(dpdiv(dpmul4, litodp(180)));
            vector34->y = dptofp(dpdiv3);
            vector34->z = dptofp(dpdiv2);
            callAt<void>(OP_NornMapObj2[i7].vtable->setRotationVec, int((OP_NornMapObj2 + i7).address), int(vector34.address), Float(rotX));
        }
    }
    DC_OVERLAY_WAITS(title, 0x1dbe5a0);

    // void MapLoad2(): the opening's second map loaded the same. It waits: DC_OVERLAY_WAITS.
    DC_OVERLAY_FUNCTION(title, 0x1dbec60, "MapLoad2__Fv", void, MapLoad2, ())
    {
        Frame<0x1270> frame;
        Pointer<OpMapLoad2Frame> opMapLoad2Frame(frame + 0x0);
        Pointer<FrameAttributes> frameAttributes(frame + 0xa10);
        Pointer<FVector3> vector3(frame + 0x1230);
        Pointer<FVector3> vector32(frame + 0x1240);
        Pointer<FVector3> vector33(frame + 0x1250);
        Pointer<FVector3> vector34(frame + 0x1260);
        World &w = world();
        int i = 0x1dd9370;
        int i2 = frame + 0x90;
        int i3 = 76;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            Quad quad2 = *Pointer<Quad>(i + 16);
            i += 32;
            i3--;
            *Pointer<Quad>(i2) = quad;
            *Pointer<Quad>(i2 + 16) = quad2;
            i2 += 32;
        } while (turn(i3 > 0));
        CFrameAttr_construct(frameAttributes);
        frameAttributes->renderByte = 1;
        opCharaDataBuffer(g_machine.ram, 0).used = 0;
        int loadMDSFile2 = 0;
        for (int i4 = 0; turn(i4 < 76); i4++)
        {
            int file = Member(OpMapLoad2Frame, places[0].file, i4 * 32 + opMapLoad2Frame.address + 144);
            if (file)
                loadMDSFile2 = LoadMDSFile2(GetPackFile2(w.readBuffer, file, 0), CharaDataBuffer, 2, 0, 0);
            if (i4 == 4)
                w.opMapModels[0] = loadMDSFile2;
            if (i4 == 74)
                w.opMapModels[1] = loadMDSFile2;
            if (i4 >= 69 && i4 < 74)
                Fuusya_2->end[i4 + 3].bits = loadMDSFile2;
            CFrame_SetAttr(loadMDSFile2, frameAttributes, 1, 64);
            SetFrameAttr(loadMDSFile2, 1);
            CMapObject_Initialize(OP_NornMapObj + i4);
            CObjectFrame_SetFrame(OP_NornMapObj + i4, loadMDSFile2, 0);
            OP_NornMapObj[i4].index = 0;
            OP_NornMapObj[i4].category = 0;
            Float f2 = 10.0f * Member(OpMapLoad2Frame, places[0].z, i4 * 32 + opMapLoad2Frame.address + 160);
            Float f3 = 10.0f * Member(OpMapLoad2Frame, places[0].y, i4 * 32 + opMapLoad2Frame.address + 156);
            vector3->x = 10.0f * Member(OpMapLoad2Frame, places[0].x, i4 * 32 + opMapLoad2Frame.address + 152);
            vector3->y = f3;
            vector3->z = f2;
            callAt<void>(OP_NornMapObj[i4].vtable->setPositionVec, int((OP_NornMapObj + i4).address), int(vector3.address), 0);
            uint64_t dpmul2 = dpmul(0x400921fb54442d18, fptodp(Member(OpMapLoad2Frame, places[0].rotZ, i4 * 32 + opMapLoad2Frame.address + 172)));
            uint64_t dpdiv2 = dpdiv(dpmul2, litodp(180));
            dptofp(dpdiv2);
            uint64_t dpmul3 = dpmul(0x400921fb54442d18, fptodp(Member(OpMapLoad2Frame, places[0].rotY, i4 * 32 + opMapLoad2Frame.address + 168)));
            uint64_t dpdiv3 = dpdiv(dpmul3, litodp(180));
            dptofp(dpdiv3);
            Float rotX = Member(OpMapLoad2Frame, places[0].rotX, i4 * 32 + opMapLoad2Frame.address + 164);
            uint64_t dpmul4 = dpmul(0x400921fb54442d18, fptodp(rotX));
            vector32->x = dptofp(dpdiv(dpmul4, litodp(180)));
            vector32->y = dptofp(dpdiv3);
            vector32->z = dptofp(dpdiv2);
            callAt<void>(OP_NornMapObj[i4].vtable->setRotationVec, int((OP_NornMapObj + i4).address), int(vector32.address), Float(rotX));
            callAt<void>(OP_NornMapObj[i4].vtable->frameObjectOnOff, int((OP_NornMapObj + i4).address), int(0x1ddf5e8 /* "win1" */), 0);
            callAt<void>(OP_NornMapObj[i4].vtable->frameObjectOnOff, int((OP_NornMapObj + i4).address), int(0x1ddf5f0 /* "light1" */), 0);
            int word04 = Member(OpMapLoad2Frame, places[0].word04, i4 * 32 + opMapLoad2Frame.address + 148);
            if (word04)
            {
                LoadFile(word04, w.readBuffer, 0);
                OP_NornMapObj[i4].shadowFrame = LoadMDSFile2(w.readBuffer, MapDataBuffer, 14, 0, 0);
                OP_NornMapObj[i4].shadowY = -20.0f;
            }
        }
        int i4 = 0x1dd9cf0;
        int i5 = frame + 0xa70;
        int i6 = 62;
        do
        {
            Quad quad = *Pointer<Quad>(i4);
            Quad quad2 = *Pointer<Quad>(i4 + 16);
            i4 += 32;
            i6--;
            *Pointer<Quad>(i5) = quad;
            *Pointer<Quad>(i5 + 16) = quad2;
            i5 += 32;
        } while (turn(i6 > 0));
        int loadMDSFile22 = 0;
        for (int i7 = 0; turn(i7 < 62); i7++)
        {
            int file = opMapLoad2Frame->places2[i7].file;
            if (file)
                loadMDSFile22 = LoadMDSFile2(GetPackFile2(w.readBuffer, file, 0), CharaDataBuffer + 6, 2, 0, 0);
            if (i7 > 0)
            {
                CFrame_SetAttr(loadMDSFile22, frameAttributes, 1, 64);
                SetFrameAttr(loadMDSFile22, 1);
            }
            if (i7 == 26)
                taimatsuFrames().frames[8] = Pointer<CFrame>(loadMDSFile22);
            CMapObject_Initialize(OP_NornMapObj2 + i7);
            CObjectFrame_SetFrame(OP_NornMapObj2 + i7, loadMDSFile22, 0);
            OP_NornMapObj2[i7].index = 0;
            OP_NornMapObj2[i7].category = 0;
            Float f2 = 10.0f * opMapLoad2Frame->places2[i7].z;
            Float f3 = 10.0f * opMapLoad2Frame->places2[i7].y;
            vector33->x = 10.0f * opMapLoad2Frame->places2[i7].x;
            vector33->y = f3;
            vector33->z = f2;
            callAt<void>(OP_NornMapObj2[i7].vtable->setPositionVec, int((OP_NornMapObj2 + i7).address), int(vector33.address), 0);
            uint64_t dpmul2 = dpmul(0x400921fb54442d18, fptodp(opMapLoad2Frame->places2[i7].rotZ));
            uint64_t dpdiv2 = dpdiv(dpmul2, litodp(180));
            dptofp(dpdiv2);
            uint64_t dpmul3 = dpmul(0x400921fb54442d18, fptodp(opMapLoad2Frame->places2[i7].rotY));
            uint64_t dpdiv3 = dpdiv(dpmul3, litodp(180));
            dptofp(dpdiv3);
            Float rotX = opMapLoad2Frame->places2[i7].rotX;
            uint64_t dpmul4 = dpmul(0x400921fb54442d18, fptodp(rotX));
            vector34->x = dptofp(dpdiv(dpmul4, litodp(180)));
            vector34->y = dptofp(dpdiv3);
            vector34->z = dptofp(dpdiv2);
            callAt<void>(OP_NornMapObj2[i7].vtable->setRotationVec, int((OP_NornMapObj2 + i7).address), int(vector34.address), Float(rotX));
            if (!i7)
                callAt<void>(OP_NornMapObj2[i7].vtable->frameObjectOnOff, int((OP_NornMapObj2 + i7).address), int(0x1ddf5f8 /* "sun3" */), 0);
        }
    }
    DC_OVERLAY_WAITS(title, 0x1dbec60);

    // void DrawProcess(): the opening's frame drawn: the scene, its faces, the fade.
    DC_OVERLAY_FUNCTION(title, 0x1db0780, "DrawProcess__Fv", void, DrawProcess, ())
    {
        Frame<0x1a0> frame;
        Pointer<CTexture> texture(frame + 0xf0);
        Pointer<IntRect> intRect(frame + 0x140);
        Pointer<IntRect> intRect2(frame + 0x150);
        Pointer<IntRect> intRect3(frame + 0x160);
        Pointer<IntRect> intRect4(frame + 0x170);
        Pointer<IntRect> intRect5(frame + 0x180);
        Pointer<GsTex0Reg> gsTex0Reg(frame + 0x198);
        CCamera_GetPos(OP_MainCamera, frame + 0x20);
        SndSetCamera(OP_MainCamera);
        CCamera_GetCameraMatrix(OP_MainCamera, frame + 0x30);
        int act = opScript().act;
        if (act == 5 || act == 8)
            CCameraFollow_Step(OP_MainCamera, 1);
        sceVu0UnitMatrix(frame + 0xb0);
        sceVu0MulMatrix(frame + 0x70, frame + 0xb0, frame + 0x30);
        if (opScript().act != 1)
            MGSetViewMatrix2(frame + 0x70, frame + 0x20);
        else
            MGSetViewMatrix(frame + 0x70);
        int act2 = opScript().act;
        if (uint32_t(act2) < 10)
        {
            jumpTable();
            switch (act2)
            {
            case 0:
                OpA_DrawProcess();
                break;
            case 1:
                OpB_DrawProcess();
                break;
            case 2:
                OpB_DrawProcess();
                break;
            case 3:
                OpC_DrawProcess();
                break;
            case 4:
                OpC_DrawProcess();
                break;
            case 5:
                OpC_DrawProcess();
                break;
            case 6:
                OpC_DrawProcess();
                break;
            case 7:
                OpC_DrawProcess();
                break;
            case 8:
                OpD_DrawProcess();
                break;
            default:
                OpD_DrawProcess();
                break;
            }
        }
        DrawMess();
        if (world().opPause == 1)
        {
            setbilinear(0);
            intRect->x = 0;
            intRect->y = 0;
            intRect->w = 10240;
            intRect->h = 3584;
            MGFillBox(intRect, 0, 0, 0, 64);
            CTextureManager_ReloadTexture(TexManager, 0, 19);
            intRect3->x = 0;
            intRect3->y = 0;
            intRect3->w = 128;
            intRect3->h = 128;
            intRect2->x = 256;
            intRect2->y = 160;
            intRect2->w = 128;
            intRect2->h = 128;
            int vif1Packet = GetVif1Packet();
            set2DSprite3(vif1Packet, CTextureManager_GetTexture2(TexManager, 0x1ddd7f8 /* "pause_e" */, -1), intRect2, intRect3, 128);
            setbilinear(1);
        }
        MGGetFBuffBackTex(gsTex0Reg);
        CTexture_construct(texture);
        texture->tex0 = gsTex0Reg->value;
        intRect5->x = 0;
        intRect5->y = 0;
        intRect5->w = 640;
        intRect5->h = 224;
        intRect4->x = 0;
        intRect4->y = 0;
        intRect4->w = 640;
        intRect4->h = 448;
        set2DSprite6(0, texture, intRect4, intRect5, 128, 128, 128, 35);
        CDispFade_FadeIn(DispFade_2, 0);
        CDispFade_FadeOut(DispFade_2, 0);
    }

    // void OPAnalyz(char *): the opening's script read: its entries (opScriptEntries) and their arguments.
    DC_OVERLAY_FUNCTION(title, 0x1db1400, "OPAnalyz__FPc", void, OPAnalyz, (int a0))
    {
        World &w = world();
        w.opScriptArgs = 0;
        if (!LoadFile(a0, teigiBuff, teigiFileSize_2))
            return;
        for (int i = 0; turn(i < int(*teigiFileSize_2)); i++)
        {
            if (int8_t(teigiBuff[i]) == 13 && int8_t(teigiBuff[i + 1]) == 10)
            {
                teigiBuff[i + 1] = 0;
                teigiBuff[i] = 0;
            }
        }
        for (int i = 0; turn(i < 96); i++)
            pointLight[i].used = 0;
        w.opScriptEntries = 0;
        int skipSpace_title2 = 0;
        while (turn(skipSpace_title2 < int(*teigiFileSize_2)))
        {
            int n = 0;
            int skipSpace_title3 = skipSpace_title(teigiBuff, skipSpace_title2);
            int skipSpace_title4 = skipSpace_title3;
            if (!memcmp((teigiBuff + skipSpace_title3).address, 0x1ddd828 /* "GRD_IMG" */, 7))
            {
                int checkArg_title2 = checkArg_title(teigiBuff, skipSpace_title(teigiBuff, skipSpace_title4 + 7), TEIGI_GRD_IMG_2);
                if (checkArg_title2 != -1)
                    n = 1;
                skipSpace_title4 = skipSpace_title(teigiBuff, checkArg_title2);
                w.opScriptArgs++;
            }
            if (!memcmp((teigiBuff + skipSpace_title4).address, 0x1ddd830 /* "BLD_IMG" */, 7))
            {
                int checkArg_title2 = checkArg_title(teigiBuff, skipSpace_title(teigiBuff, skipSpace_title4 + 7), TEIGI_BLD_IMG);
                if (checkArg_title2 != -1)
                    n = 1;
                skipSpace_title4 = skipSpace_title(teigiBuff, checkArg_title2);
                w.opScriptArgs++;
            }
            if (!memcmp((teigiBuff + skipSpace_title4).address, 0x1ddd838 /* "SKY_IMG" */, 7))
            {
                int checkArg_title2 = checkArg_title(teigiBuff, skipSpace_title(teigiBuff, skipSpace_title4 + 7), TEIGI_SKY_IMG);
                if (checkArg_title2 != -1)
                    n = 1;
                skipSpace_title4 = skipSpace_title(teigiBuff, checkArg_title2);
                w.opScriptArgs++;
            }
            if (!memcmp((teigiBuff + skipSpace_title4).address, 0x1ddd840 /* "GND" */, 3))
            {
                int checkArg_title2 = checkArg_title(teigiBuff, skipSpace_title(teigiBuff, skipSpace_title4 + 3), TEIGI_GRD_2);
                if (checkArg_title2 != -1)
                    n = 1;
                skipSpace_title4 = skipSpace_title(teigiBuff, checkArg_title2);
                w.opScriptArgs++;
            }
            int n2 = (teigiBuff + skipSpace_title4).address;
            if (!memcmp(n2, 0x1ddd848 /* "BLD" */, 3) && memcmp(n2, 0x1ddd830 /* "BLD_IMG" */, 7))
            {
                int checkArg_title2 = checkArg_title(teigiBuff, skipSpace_title(teigiBuff, skipSpace_title4 + 3), TEIGI_BLD);
                if (checkArg_title2 != -1)
                    n = 1;
                skipSpace_title4 = skipSpace_title(teigiBuff, checkArg_title2);
                w.opScriptArgs++;
            }
            if (!memcmp((teigiBuff + skipSpace_title4).address, 0x1ddd850 /* "LOD" */, 3))
            {
                int checkArg_title2 = checkArg_title(teigiBuff, skipSpace_title(teigiBuff, skipSpace_title4 + 3), TEIGI_LOD);
                if (checkArg_title2 != -1)
                    n = 1;
                skipSpace_title4 = skipSpace_title(teigiBuff, checkArg_title2);
                w.opScriptArgs++;
            }
            if (!memcmp((teigiBuff + skipSpace_title4).address, 0x1ddd858 /* "SKY" */, 3))
            {
                int checkArg_title2 = checkArg_title(teigiBuff, skipSpace_title(teigiBuff, skipSpace_title4 + 3), TEIGI_SKY);
                if (checkArg_title2 != -1)
                    n = 1;
                skipSpace_title4 = skipSpace_title(teigiBuff, checkArg_title2);
                w.opScriptArgs++;
            }
            if (!memcmp((teigiBuff + skipSpace_title4).address, 0x1ddd860 /* "FOG" */, 3))
            {
                int checkArg_title2 = checkArg_title(teigiBuff, skipSpace_title(teigiBuff, skipSpace_title4 + 3), TEIGI_FOG_2);
                if (checkArg_title2 != -1)
                    n = 1;
                skipSpace_title4 = skipSpace_title(teigiBuff, checkArg_title2);
                w.opScriptArgs++;
            }
            if (!memcmp((teigiBuff + skipSpace_title4).address, 0x1ddd868 /* "CRD" */, 3))
            {
                int checkArg_title2 = checkArg_title(teigiBuff, skipSpace_title(teigiBuff, skipSpace_title4 + 3), TEIGI_CRD);
                if (checkArg_title2 != -1)
                    n = 1;
                skipSpace_title4 = skipSpace_title(teigiBuff, checkArg_title2);
                w.opScriptArgs++;
            }
            if (!memcmp((teigiBuff + skipSpace_title4).address, 0x1ddd870 /* "AMBIENT" */, 7))
            {
                int checkArg_title2 = checkArg_title(teigiBuff, skipSpace_title(teigiBuff, skipSpace_title4 + 7), TEIGI_AMBIENT_2);
                if (checkArg_title2 != -1)
                    n = 1;
                skipSpace_title4 = skipSpace_title(teigiBuff, checkArg_title2);
                w.opScriptArgs++;
            }
            if (!memcmp((teigiBuff + skipSpace_title4).address, 0x1ddd878 /* "LIGHT_C" */, 7))
            {
                int checkArg_title2 = checkArg_title(teigiBuff, skipSpace_title(teigiBuff, skipSpace_title4 + 7), TEIGI_LIGHT_COL);
                if (checkArg_title2 != -1)
                    n = 1;
                skipSpace_title4 = skipSpace_title(teigiBuff, checkArg_title2);
                w.opScriptArgs++;
            }
            if (!memcmp((teigiBuff + skipSpace_title4).address, 0x1ddd880 /* "FARCLIP" */, 7))
            {
                int checkArg_title2 = checkArg_title(teigiBuff, skipSpace_title(teigiBuff, skipSpace_title4 + 7), TEIGI_FARCLIP);
                if (checkArg_title2 != -1)
                    n = 1;
                skipSpace_title4 = skipSpace_title(teigiBuff, checkArg_title2);
                w.opScriptArgs++;
            }
            if (!memcmp((teigiBuff + skipSpace_title4).address, 0x1ddd888 /* "BG_COL2" */, 7))
            {
                int checkArg_title2 = checkArg_title(teigiBuff, skipSpace_title(teigiBuff, skipSpace_title4 + 6), TEIGI_BG_COL2);
                if (checkArg_title2 != -1)
                    n = 1;
                skipSpace_title4 = skipSpace_title(teigiBuff, checkArg_title2);
                w.opScriptArgs++;
            }
            if (!memcmp((teigiBuff + skipSpace_title4).address, 0x1ddd890 /* "BG_COL" */, 6))
            {
                int checkArg_title2 = checkArg_title(teigiBuff, skipSpace_title(teigiBuff, skipSpace_title4 + 6), TEIGI_BG_COL_2);
                if (checkArg_title2 != -1)
                    n = 1;
                skipSpace_title4 = skipSpace_title(teigiBuff, checkArg_title2);
                w.opScriptArgs++;
            }
            if (!memcmp((teigiBuff + skipSpace_title4).address, 0x1ddd898 /* "NORMALCLIP_OFF" */, 14))
            {
                int checkArg_title2 = checkArg_title(teigiBuff, skipSpace_title(teigiBuff, skipSpace_title4 + 14), TEIGI_NORMALCLIP_OFF);
                if (checkArg_title2 != -1)
                    n = 1;
                skipSpace_title4 = skipSpace_title(teigiBuff, checkArg_title2);
                w.opScriptArgs++;
            }
            if (!memcmp((teigiBuff + skipSpace_title4).address, 0x1ddd8a8 /* "RUN_SPEED" */, 9))
            {
                int checkArg_title2 = checkArg_title(teigiBuff, skipSpace_title(teigiBuff, skipSpace_title4 + 9), TEIGI_RUN_SPEED_2);
                if (checkArg_title2 != -1)
                    n = 1;
                skipSpace_title4 = skipSpace_title(teigiBuff, checkArg_title2);
                w.opScriptArgs++;
            }
            if (!memcmp((teigiBuff + skipSpace_title4).address, 0x1ddd8b8 /* "EDIT_FOG" */, 8))
            {
                int checkArg_title2 = checkArg_title(teigiBuff, skipSpace_title(teigiBuff, skipSpace_title4 + 8), TEIGI_EDIT_FOG);
                if (checkArg_title2 != -1)
                    n = 1;
                skipSpace_title4 = skipSpace_title(teigiBuff, checkArg_title2);
                w.opScriptArgs++;
            }
            if (!memcmp((teigiBuff + skipSpace_title4).address, 0x1ddd8c8 /* "WATER_SET" */, 9))
            {
                int checkArg_title2 = checkArg_title(teigiBuff, skipSpace_title(teigiBuff, skipSpace_title4 + 9), TEIGI_WATER_SET);
                if (checkArg_title2 != -1)
                    n = 1;
                skipSpace_title4 = skipSpace_title(teigiBuff, checkArg_title2);
                w.opScriptArgs++;
            }
            if (!memcmp((teigiBuff + skipSpace_title4).address, 0x1ddd8d8 /* "WATER_RGB" */, 9))
            {
                int checkArg_title2 = checkArg_title(teigiBuff, skipSpace_title(teigiBuff, skipSpace_title4 + 9), TEIGI_WATER_RGB);
                if (checkArg_title2 != -1)
                    n = 1;
                skipSpace_title4 = skipSpace_title(teigiBuff, checkArg_title2);
                w.opScriptArgs++;
            }
            if (!memcmp((teigiBuff + skipSpace_title4).address, 0x1ddd8e8 /* "WATER_PARAM" */, 11))
            {
                int checkArg_title2 = checkArg_title(teigiBuff, skipSpace_title(teigiBuff, skipSpace_title4 + 11), TEIGI_WATER_PARAM);
                if (checkArg_title2 != -1)
                    n = 1;
                skipSpace_title4 = skipSpace_title(teigiBuff, checkArg_title2);
                w.opScriptArgs++;
            }
            if (!memcmp((teigiBuff + skipSpace_title4).address, 0x1ddd8f8 /* "LEVEL_FAR" */, 9))
            {
                int checkArg_title2 = checkArg_title(teigiBuff, skipSpace_title(teigiBuff, skipSpace_title4 + 9), TEIGI_LEVEL_FAR);
                if (checkArg_title2 != -1)
                    n = 1;
                skipSpace_title4 = skipSpace_title(teigiBuff, checkArg_title2);
                w.opScriptArgs++;
            }
            if (!memcmp((teigiBuff + skipSpace_title4).address, 0x1ddd908 /* "DebugFlag" */, 9))
            {
                int checkArg_title2 = checkArg_title(teigiBuff, skipSpace_title(teigiBuff, skipSpace_title4 + 9), TEIGI_DebugFlag_2);
                if (checkArg_title2 != -1)
                    n = 1;
                skipSpace_title4 = skipSpace_title(teigiBuff, checkArg_title2);
                w.opScriptArgs++;
            }
            if (!memcmp((teigiBuff + skipSpace_title4).address, 0x1ddd918 /* "AnimeSpeed" */, 10))
            {
                int checkArg_title2 = checkArg_title(teigiBuff, skipSpace_title(teigiBuff, skipSpace_title4 + 10), TEIGI_AnimeSpeed);
                if (checkArg_title2 != -1)
                    n = 1;
                skipSpace_title4 = skipSpace_title(teigiBuff, checkArg_title2);
                w.opScriptArgs++;
            }
            if (!memcmp((teigiBuff + skipSpace_title4).address, 0x1ddd928 /* "UPER" */, 4))
            {
                int checkArg_title2 = checkArg_title(teigiBuff, skipSpace_title(teigiBuff, skipSpace_title4 + 4), TEIGI_UPER);
                if (checkArg_title2 != -1)
                    n = 1;
                skipSpace_title4 = skipSpace_title(teigiBuff, checkArg_title2);
                w.opScriptArgs++;
            }
            if (!memcmp((teigiBuff + skipSpace_title4).address, 0x1ddd930 /* "UPR_IMG" */, 7))
            {
                int checkArg_title2 = checkArg_title(teigiBuff, skipSpace_title(teigiBuff, skipSpace_title4 + 7), TEIGI_UPR_IMG);
                if (checkArg_title2 != -1)
                    n = 1;
                skipSpace_title4 = skipSpace_title(teigiBuff, checkArg_title2);
                w.opScriptArgs++;
            }
            if (!memcmp((teigiBuff + skipSpace_title4).address, 0x1ddd938 /* "PLIGHT" */, 6))
            {
                int checkArg_title2 = checkArg_title(teigiBuff, skipSpace_title(teigiBuff, skipSpace_title4 + 6), TEIGI_PLIGHT);
                if (checkArg_title2 != -1)
                    n = 1;
                skipSpace_title4 = skipSpace_title(teigiBuff, checkArg_title2);
                w.opScriptArgs++;
            }
            if (!memcmp((teigiBuff + skipSpace_title4).address, 0x1ddd940 /* "ADD_CRD" */, 7))
            {
                int checkArg_title2 = checkArg_title(teigiBuff, skipSpace_title(teigiBuff, skipSpace_title4 + 7), TEIGI_ADD_CRD);
                if (checkArg_title2 != -1)
                    n = 1;
                skipSpace_title4 = skipSpace_title(teigiBuff, checkArg_title2);
                w.opScriptArgs++;
            }
            if (!memcmp((teigiBuff + skipSpace_title4).address, 0x1ddd948 /* "DEF_PATS" */, 8))
            {
                skipSpace_title4 = skipSpace_title(teigiBuff, skipSpace_title4 + 8);
                g_argValBuff_2[int(w.opScriptArgs)].values[0] = Float(int(*TEIGI_DEF_PATS_2));
                n = 1;
                w.opScriptArgs++;
            }
            if (!memcmp((teigiBuff + skipSpace_title4).address, 0x1ddd958 /* "DEF_ENDS" */, 8))
            {
                skipSpace_title4 = skipSpace_title(teigiBuff, skipSpace_title4 + 8);
                g_argValBuff_2[int(w.opScriptArgs)].values[0] = Float(int(*TEIGI_DEF_ENDS_2));
                n = 1;
                w.opScriptArgs++;
            }
            if (!memcmp((teigiBuff + skipSpace_title4).address, 0x1ddd968 /* "PT_BASE" */, 7))
            {
                int checkArg_title2 = checkArg_title(teigiBuff, skipSpace_title(teigiBuff, skipSpace_title4 + 7), TEIGI_PT_BASE_2);
                if (checkArg_title2 != -1)
                    n = 1;
                skipSpace_title4 = skipSpace_title(teigiBuff, checkArg_title2);
                w.opScriptArgs++;
            }
            if (!memcmp((teigiBuff + skipSpace_title4).address, 0x1ddd970 /* "MAPD" */, 4))
            {
                int checkArg_title2 = checkArg_title(teigiBuff, skipSpace_title(teigiBuff, skipSpace_title4 + 4), TEIGI_MAPD);
                if (checkArg_title2 != -1)
                    n = 1;
                skipSpace_title4 = skipSpace_title(teigiBuff, checkArg_title2);
                w.opScriptArgs++;
            }
            if (!memcmp((teigiBuff + skipSpace_title4).address, 0x1ddd978 /* "PT_COLS" */, 7))
            {
                int checkArg_title2 = checkArg_title(teigiBuff, skipSpace_title(teigiBuff, skipSpace_title4 + 7), TEIGI_PT_COLS_2);
                if (checkArg_title2 != -1)
                    n = 1;
                skipSpace_title4 = skipSpace_title(teigiBuff, checkArg_title2);
                w.opScriptArgs++;
            }
            if (!memcmp((teigiBuff + skipSpace_title4).address, 0x1ddd980 /* "PT_FIRE" */, 7))
            {
                int checkArg_title2 = checkArg_title(teigiBuff, skipSpace_title(teigiBuff, skipSpace_title4 + 7), TEIGI_PT_FIRE_2);
                if (checkArg_title2 != -1)
                    n = 1;
                skipSpace_title4 = skipSpace_title(teigiBuff, checkArg_title2);
                w.opScriptArgs++;
            }
            if (!memcmp((teigiBuff + skipSpace_title4).address, 0x1ddd988 /* "PT_WATER" */, 8))
            {
                int checkArg_title2 = checkArg_title(teigiBuff, skipSpace_title(teigiBuff, skipSpace_title4 + 8), TEIGI_PT_WATER_2);
                if (checkArg_title2 != -1)
                    n = 1;
                skipSpace_title4 = skipSpace_title(teigiBuff, checkArg_title2);
                w.opScriptArgs++;
            }
            if (!memcmp((teigiBuff + skipSpace_title4).address, 0x1ddd998 /* "S_VOLUME" */, 8))
            {
                int checkArg_title2 = checkArg_title(teigiBuff, skipSpace_title(teigiBuff, skipSpace_title4 + 8), TEIGI_S_VOLUME);
                if (checkArg_title2 != -1)
                    n = 1;
                skipSpace_title4 = skipSpace_title(teigiBuff, checkArg_title2);
                w.opScriptArgs++;
            }
            if (!memcmp((teigiBuff + skipSpace_title4).address, 0x1ddd9a8 /* "PROJECTION" */, 10))
            {
                int checkArg_title2 = checkArg_title(teigiBuff, skipSpace_title(teigiBuff, skipSpace_title4 + 10), TEIGI_PROJECTION);
                if (checkArg_title2 != -1)
                    n = 1;
                skipSpace_title4 = skipSpace_title(teigiBuff, checkArg_title2);
                w.opScriptArgs++;
            }
            if (!memcmp((teigiBuff + skipSpace_title4).address, 0x1ddd9b8 /* "OBJ_ROT" */, 7))
            {
                int checkArg_title2 = checkArg_title(teigiBuff, skipSpace_title(teigiBuff, skipSpace_title4 + 7), TEIGI_OBJ_ROT);
                if (checkArg_title2 != -1)
                    n = 1;
                skipSpace_title4 = skipSpace_title(teigiBuff, checkArg_title2);
                w.opScriptArgs++;
            }
            if (!memcmp((teigiBuff + skipSpace_title4).address, 0x1ddd9c0 /* "MAPINFO" */, 7))
            {
                int checkArg_title2 = checkArg_title(teigiBuff, skipSpace_title(teigiBuff, skipSpace_title4 + 7), TEIGI_MAPINFO);
                if (checkArg_title2 != -1)
                    n = 1;
                skipSpace_title4 = skipSpace_title(teigiBuff, checkArg_title2);
                w.opScriptArgs++;
            }
            if (!memcmp((teigiBuff + skipSpace_title4).address, 0x1ddd9c8 /* "FIRE_IMG" */, 8))
            {
                int checkArg_title2 = checkArg_title(teigiBuff, skipSpace_title(teigiBuff, skipSpace_title4 + 8), TEIGI_FIRE_IMG_2);
                if (checkArg_title2 != -1)
                    n = 1;
                skipSpace_title4 = skipSpace_title(teigiBuff, checkArg_title2);
                w.opScriptArgs++;
            }
            if (!memcmp((teigiBuff + skipSpace_title4).address, 0x1ddd9d8 /* "FIRE" */, 4))
            {
                int checkArg_title2 = checkArg_title(teigiBuff, skipSpace_title(teigiBuff, skipSpace_title4 + 4), TEIGI_FIRE);
                if (checkArg_title2 != -1)
                    n = 1;
                skipSpace_title4 = skipSpace_title(teigiBuff, checkArg_title2);
                w.opScriptArgs++;
            }
            if (!n)
                game_exit2(-1);
            skipSpace_title2 = skipSpace_title(teigiBuff, skipSpace_title4);
        }
    }

    // int checkArg(char *, int, int *): an opening script entry's arguments read (opScriptArgs).
    DC_OVERLAY_FUNCTION(title, 0x1db4940, "checkArg__FPciPi", int, checkArg_title, (int a0, int a1, Pointer<TeigiTag> a2))
    {
        World &w = world();
        int skipSpace_title2 = a1;
        if (!a2->argCount)
            return a1;
        for (int i = 0; turn(i < a2->argCount); i++)
        {
            int opScriptArgs = w.opScriptArgs;
            g_argValBuff_2[opScriptArgs].values[0] = Float(a2->tagId);
            int argKinds = a2->argKinds[i];
            if (argKinds != 2)
            {
                if (argKinds != 1)
                {
                    if (!argKinds)
                    {
                        if (int8_t(*Pointer<uint8_t>(a0 + skipSpace_title2)) != 34)
                            return -1;
                        int i2 = skipSpace_title2 + 1;
                        int i3;
                        for (i3 = 0; turn(i3 < 64); i3++)
                        {
                            int n = int8_t(*Pointer<uint8_t>(a0 + i2));
                            if (n == 34)
                            {
                                argStrBuff_2[opScriptArgs].text[i3] = 0;
                                i2++;
                                break;
                            }
                            argStrBuff_2[opScriptArgs].text[i3] = n;
                            i2++;
                        }
                        if (i3 == 64)
                            return -1;
                        skipSpace_title2 = skipSpace_title(a0, i2);
                    }
                }
                else
                {
                    if (int8_t(*Pointer<uint8_t>(a0 + skipSpace_title2)) != 44)
                        return -1;
                    int skipSpace_title3 = skipSpace_title(a0, skipSpace_title2 + 1);
                    int i2 = skipSpace_title3;
                    int n = a0 + skipSpace_title3;
                    if (!memcmp(n, 0x1ddda00 /* "ON" */, 2))
                    {
                        g_argValBuff_2[int(w.opScriptArgs)].values[i + 1] = 1.0f;
                        i2 += 2;
                    }
                    else if (!memcmp(n, 0x1ddda08 /* "OFF" */, 3))
                    {
                        g_argValBuff_2[int(w.opScriptArgs)].values[i + 1] = 0.0f;
                        i2 += 3;
                    }
                    else
                    {
                        int n2 = 0;
                        int n3 = int8_t(*Pointer<uint8_t>(n));
                        if (n3 == 45)
                            n2 = 1;
                        if (n3 >= 48 && n3 < 58)
                            n2 = 1;
                        if (!n2)
                            return -1;
                        Float dptofp2 = dptofp(atof(n));
                        g_argValBuff_2[int(w.opScriptArgs)].values[i + 1] = dptofp2;
                        int i3;
                        for (i3 = 0; turn(i3 < 32); i3++)
                        {
                            int n4 = 0;
                            if (int8_t(*Pointer<uint8_t>(a0 + i2)) == 45)
                            {
                                i2++;
                                n4 = 1;
                            }
                            int n5 = int8_t(*Pointer<uint8_t>(a0 + i2));
                            if (n5 >= 48 && n5 < 58)
                            {
                                i2++;
                                n4 = 1;
                            }
                            if (int8_t(*Pointer<uint8_t>(a0 + i2)) == 46)
                            {
                                i2++;
                                n4 = 1;
                            }
                            if (!n4)
                                break;
                        }
                        if (i3 == 32)
                            return -1;
                    }
                    skipSpace_title2 = skipSpace_title(a0, i2);
                }
            }
            else
            {
                int n = a0 + skipSpace_title2;
                if (!memcmp(n, 0x1ddda00 /* "ON" */, 2))
                {
                    g_argValBuff_2[int(w.opScriptArgs)].values[i + 1] = 1.0f;
                    skipSpace_title2 += 2;
                }
                else if (!memcmp(n, 0x1ddda08 /* "OFF" */, 3))
                {
                    g_argValBuff_2[int(w.opScriptArgs)].values[i + 1] = 0.0f;
                    skipSpace_title2 += 3;
                }
                else
                {
                    int n2 = 0;
                    int n3 = int8_t(*Pointer<uint8_t>(n));
                    if (n3 == 45)
                        n2 = 1;
                    if (n3 >= 48 && n3 < 58)
                        n2 = 1;
                    if (!n2)
                        return -1;
                    Float dptofp2 = dptofp(atof(n));
                    g_argValBuff_2[int(w.opScriptArgs)].values[i + 1] = dptofp2;
                    int i2;
                    for (i2 = 0; turn(i2 < 32); i2++)
                    {
                        int n4 = 0;
                        if (int8_t(*Pointer<uint8_t>(a0 + skipSpace_title2)) == 45)
                        {
                            skipSpace_title2++;
                            n4 = 1;
                        }
                        int n5 = int8_t(*Pointer<uint8_t>(a0 + skipSpace_title2));
                        if (n5 >= 48 && n5 < 58)
                        {
                            skipSpace_title2++;
                            n4 = 1;
                        }
                        if (int8_t(*Pointer<uint8_t>(a0 + skipSpace_title2)) == 46)
                        {
                            skipSpace_title2++;
                            n4 = 1;
                        }
                        if (!n4)
                            break;
                    }
                    if (i2 == 32)
                        return -1;
                }
                skipSpace_title2 = skipSpace_title(a0, skipSpace_title2);
            }
        }
        return skipSpace_title2;
    }

    // void FaceChange(int): a character's face changed in the opening (unless paused, opPause).
    DC_OVERLAY_FUNCTION(title, 0x1db87d0, "FaceChange__Fi", void, FaceChange, (int a0))
    {
        Frame<0xe0> frame;
        Pointer<IntRect> intRect(frame + 0xc0);
        Pointer<IntRect> intRect2(frame + 0xd0);
        World &w = world();
        *Pointer<Quad>(frame + 0xb0) = *Pointer<Quad>(0x1dd67e0);
        Pointer<CTexture> texture2(CTextureManager_GetTexture2(TexManager, face[a0].texIdA, -1));
        Pointer<CTexture> texture22(CTextureManager_GetTexture2(TexManager, face[a0].texIdB, -1));
        if (!texture2)
            return;
        if (!texture22)
            return;
        int n = uint32_t(texture22->tex0) & 16383;
        int n2 = uint32_t(texture2->tex0) & 16383;
        int n3 = int(texture22->tex0 >> 14) & 63;
        int n4 = int(texture2->tex0 >> 14) & 63;
        if (a0 == 1)
            return;
        if (a0 == 4)
            return;
        if (a0 == 5)
            return;
        if (a0 == 7)
            return;
        if (!w.opPause)
        {
            if (face[a0].eyeLastCell < g_CScript->actors[a0].eyeCell)
                face[a0].blinkState = 0;
            Float eyeTime = g_CScript->actors[a0].eyeTime;
            Float motionSpeed = opScript().motionSpeed;
            if (eyeTime < motionSpeed)
            {
                if (!(rand() % 200))
                {
                    if (!g_CScript->actors[a0].eyeCell)
                    {
                        face[a0].blinkState = 1;
                        g_CScript->actors[a0].eyeCell = 1;
                        g_CScript->actors[a0].eyeTime = 15.0f * opScript().motionSpeed;
                    }
                }
                else if (a0 == 2)
                {
                    if (opScript().actors[2].eyeCell == 5)
                    {
                        opScript().actors[2].eyeCell = 4;
                        opScript().actors[2].eyeTime = opScript().motionSpeed;
                    }
                    else
                    {
                        g_CScript->actors[a0].eyeCell = 0;
                        face[a0].blinkState = 0;
                    }
                }
                else
                {
                    g_CScript->actors[a0].eyeCell = 0;
                    face[a0].blinkState = 0;
                }
            }
            else
            {
                g_CScript->actors[a0].eyeTime = eyeTime - motionSpeed;
                int blinkState = face[a0].blinkState;
                if (blinkState != 2)
                {
                    if (blinkState == 1)
                    {
                        int eyeCell = g_CScript->actors[a0].eyeCell;
                        int eyeLastCell = face[a0].eyeLastCell;
                        if (eyeCell < eyeLastCell)
                        {
                            g_CScript->actors[a0].eyeCell = eyeCell + 1;
                            if (g_CScript->actors[a0].eyeCell == eyeLastCell)
                                face[a0].blinkState = 2;
                        }
                    }
                }
                else
                {
                    int eyeCell = g_CScript->actors[a0].eyeCell;
                    if (eyeCell > 0)
                        g_CScript->actors[a0].eyeCell = eyeCell - 1;
                }
            }
        }
        face[a0].faceIndexA = g_CScript->actors[a0].eyeCell;
        int cellHeightA = face[a0].cellHeightA;
        int baseY = face[a0].baseY;
        int n5 = cellHeightA * (face[a0].faceIndexA + 1);
        intRect->x = 0;
        intRect->y = baseY - n5;
        intRect->w = 128;
        intRect->h = cellHeightA;
        MoveImageTest(0, n, n3, 19, intRect, n2, n4, 19, 0, 88 - face[a0].offsetA, 0);
        int opPause = w.opPause;
        if (!opPause)
        {
            if (opScript().actors[2].eyeTime > 1.0f)
            {
                if (opScript().actors[2].eyeCell == 4)
                    opScript().actors[2].eyeCell = 5;
                if (opScript().actors[2].eyeCell == 6)
                    opScript().actors[2].eyeCell = 7;
            }
            if (opScript().actors[3].eyeTime > 1.0f && opScript().actors[3].eyeCell == 3)
                opScript().actors[3].eyeCell = 4;
        }
        if (!opPause)
        {
            Float talkTime = g_CScript->actors[a0].talkTime;
            Float motionSpeed = opScript().motionSpeed;
            if (talkTime < motionSpeed)
            {
                g_CScript->actors[a0].mouthCell = 0;
                g_CScript->actors[a0].talking = 0;
            }
            else
            {
                g_CScript->actors[a0].talkTime = talkTime - motionSpeed;
                if (g_CScript->actors[a0].talking && !(fptosi(100.0f * g_CScript->actors[a0].talkTime) % 6))
                {
                    int rand2 = rand();
                    int i = rand2 & 3;
                    if (rand2 < 0 && i)
                        i -= 4;
                    g_CScript->actors[a0].mouthCell = i;
                }
            }
        }
        face[a0].faceIndexB = g_CScript->actors[a0].mouthCell;
        int cellHeightB = face[a0].cellHeightB;
        int n6 = face[a0].baseY - cellHeightB * (face[a0].faceIndexB + 1);
        intRect2->x = 128;
        intRect2->y = n6;
        intRect2->w = 128;
        intRect2->h = cellHeightB;
        MoveImageTest(0, n, n3, 19, intRect2, n2, n4, 19, 0, 88 - face[a0].offsetB, 0);
        if (w.opPause)
            return;
        if (opScript().actors[2].mouthCell != 4)
            return;
        opScript().actors[2].mouthCell = 5;
    }

    // void FaceChange(int): a character's face changed in the opening's later scene.
    DC_OVERLAY_FUNCTION(title, 0x1dc3c90, "FaceChange__Fi", void, FaceChange3, (int a0))
    {
        Frame<0xc0> frame;
        Pointer<IntRect> intRect(frame + 0xa0);
        Pointer<IntRect> intRect2(frame + 0xb0);
        int texIdA = face_3[a0].texIdA;
        if (!texIdA)
            return;
        Pointer<CTexture> texture2(CTextureManager_GetTexture2(TexManager, texIdA, -1));
        Pointer<CTexture> texture22(CTextureManager_GetTexture2(TexManager, face_3[a0].texIdB, -1));
        if (!texture2)
            return;
        if (!texture22)
            return;
        int n = uint32_t(texture22->tex0) & 16383;
        int n2 = uint32_t(texture2->tex0) & 16383;
        int n3 = int(texture22->tex0 >> 14) & 63;
        int n4 = int(texture2->tex0 >> 14) & 63;
        face_3[a0].faceIndexA = g_CScript->actors[a0].eyeCell;
        int cellHeightA = face_3[a0].cellHeightA;
        int baseY = face_3[a0].baseY;
        int n5 = cellHeightA * (face_3[a0].faceIndexA + 1);
        intRect->x = 0;
        intRect->y = baseY - n5;
        intRect->w = 128;
        intRect->h = cellHeightA;
        MoveImageTest(0, n, n3, 19, intRect, n2, n4, 19, 0, 128 - cellHeightA - face_3[a0].offsetA, 0);
        if (!world().opPause)
        {
            Float talkTime = g_CScript->actors[a0].talkTime;
            Float motionSpeed = opScript().motionSpeed;
            if (talkTime < motionSpeed)
            {
                g_CScript->actors[a0].mouthCell = 0;
                g_CScript->actors[a0].talking = 0;
            }
            else
            {
                g_CScript->actors[a0].talkTime = talkTime - motionSpeed;
                if (g_CScript->actors[a0].talking && !(fptosi(100.0f * g_CScript->actors[a0].talkTime) % 6))
                {
                    int rand2 = rand();
                    int i = rand2 & 3;
                    if (rand2 < 0 && i)
                        i -= 4;
                    g_CScript->actors[a0].mouthCell = i;
                }
            }
        }
        face_3[a0].faceIndexB = g_CScript->actors[a0].mouthCell;
        int cellHeightB = face_3[a0].cellHeightB;
        int n6 = face_3[a0].baseY - cellHeightB * (face_3[a0].faceIndexB + 1);
        intRect2->x = 128;
        intRect2->y = n6;
        intRect2->w = 128;
        intRect2->h = cellHeightB;
        MoveImageTest(0, n, n3, 19, intRect2, n2, n4, 19, 0, 128 - cellHeightB - face_3[a0].offsetB, 0);
    }

    // void CBombEffect::Step(): the opening's bomb effect stepped.
    DC_OVERLAY_FUNCTION(title, 0x1dad9c0, "Step__11CBombEffectFv", void, CBombEffect_Step, (Pointer<CBombEffect> self))
    {
        for (int i = 0; turn(i < 5); i++)
        {
            if (self->active[i] == 1)
            {
                int phase = self->phase[i];
                if (phase == 3)
                {
                    self->timer[i]++;
                    self->size[i] -= 0.1f;
                    self->alpha[i] -= 2.0f;
                    if (self->timer[i] >= 80)
                        self->active[i] = 0;
                }
                else if (phase == 2)
                {
                    self->timer[i]++;
                    self->size[i] += 0.3f;
                    self->alpha[i] -= 3.0f;
                    if (self->timer[i] >= 20)
                    {
                        self->timer[i] = 0;
                        self->phase[i]++;
                    }
                }
                else if (phase != 1)
                {
                    if (!phase)
                    {
                        self->timer[i]++;
                        self->size[i] += 8.0f;
                        self->alpha[i] += 4.0f;
                        if (self->timer[i] >= 3)
                        {
                            self->timer[i] = 0;
                            self->phase[i]++;
                        }
                    }
                }
                else
                {
                    self->timer[i]++;
                    self->size[i] += 1.0f;
                    self->alpha[i] += 8.0f;
                    if (self->timer[i] >= 4)
                    {
                        self->timer[i] = 0;
                        self->phase[i]++;
                    }
                }
            }
        }
        for (int i = 5; turn(i < 8); i++)
        {
            if (self->active[i] == 1)
            {
                int phase = self->phase[i];
                if (phase == 3)
                {
                    self->timer[i]++;
                    self->size[i] -= 0.1f;
                    self->alpha[i] -= 2.0f;
                    if (self->timer[i] >= 80)
                        self->active[i] = 0;
                }
                else if (phase != 2)
                {
                    if (phase != 1)
                    {
                        if (!phase)
                        {
                            self->timer[i]++;
                            self->size[i] += 16.0f;
                            if (self->timer[i] >= 3)
                            {
                                self->timer[i] = 0;
                                self->phase[i]++;
                            }
                        }
                    }
                    else
                    {
                        self->timer[i]++;
                        self->size[i] += 8.0f;
                        if (self->timer[i] >= 4)
                        {
                            self->timer[i] = 0;
                            self->phase[i]++;
                        }
                    }
                }
                else
                {
                    self->timer[i]++;
                    self->size[i] += 0.3f;
                    if (self->timer[i] >= 20)
                    {
                        self->timer[i] = 0;
                        self->phase[i]++;
                    }
                }
            }
        }
    }

    // void OpSetVolPanSE(float *, float, float, int, int, int): an opening sound effect's volume and pan set from its
    // position.
    DC_OVERLAY_FUNCTION(title, 0x1db10a0, "OpSetVolPanSE__FPfffiii", void, OpSetVolPanSE, (int a0, Float a1, Float a2, int a3, int a4, int a5))
    {
        Frame<0x60> frame;
        Pointer<OpSetVolPanSEFrame> opSetVolPanSEFrame(frame + 0x0);
        SndGetVolPan(frame + 0x58, frame + 0x5c, a0, a1, a2);
        if (opSetVolPanSEFrame->pan < -1.0f)
            opSetVolPanSEFrame->pan = -1.0f;
        if (opSetVolPanSEFrame->pan > 1.0f)
            opSetVolPanSEFrame->pan = 1.0f;
        CSound_SE_SetPan2(CSnd, a3, a4, a5, fptosi(63.0f * opSetVolPanSEFrame->pan) + 64, 0);
        int seNo = CSound_GetSeNo(CSnd, a4, a5);
        int seInfTbl2 = CSound_GetSeInfTbl(CSnd);
        int fptosi2 = fptosi(Float(int16_t(*Pointer<uint16_t>(seNo * 4 + seInfTbl2 + 2))) * opSetVolPanSEFrame->volume);
        if (fptosi2 < 0)
            fptosi2 = 0;
        if (fptosi2 >= 128)
            fptosi2 = 127;
        CSound_SE_SetVol(CSnd, a3, a4, a5, fptosi2, 0);
    }

    // void OpPlayVolSE(int, int, int, float): an opening sound effect played at a volume.
    DC_OVERLAY_FUNCTION(title, 0x1db1210, "OpPlayVolSE__Fiiif", void, OpPlayVolSE, (int a0, int a1, int a2, Float a3))
    {
        int seNo = CSound_GetSeNo(CSnd, a1, a2);
        int seInfTbl2 = CSound_GetSeInfTbl(CSnd);
        int fptosi2 = fptosi(Float(int16_t(*Pointer<uint16_t>(seNo * 4 + seInfTbl2 + 2))) * a3);
        if (fptosi2 < 0)
            fptosi2 = 0;
        if (fptosi2 >= 128)
            fptosi2 = 127;
        CSound_SE_Play4(CSnd, a0, a1, a2, 64, 127, fptosi2, 0);
    }

    // void ReaderShadow(): the opening's shadow drawn.
    DC_OVERLAY_FUNCTION(title, 0x1db7760, "ReaderShadow__Fv", void, ReaderShadow, ())
    {
        Frame<0x50> frame;
        Pointer<FMatrix> matrix(frame + 0x10);
        CTextureManager_ReloadTexture(TexManager, 0, 6);
        int frame2 = CFrame_SearchFrame(opChara(g_machine.ram, 6).rootFrame, 0x1dddf10 /* "eff20" */);
        if (frame2)
        {
            CFrame_GetLWMatrix(frame2, matrix);
            DrawShadow(matrix->m30, matrix->m31, matrix->m32);
        }
        int frame3 = CFrame_SearchFrame(opChara(g_machine.ram, 6).rootFrame, 0x1dddf18 /* "eff14" */);
        if (!frame3)
            return;
        CFrame_GetLWMatrix(frame3, matrix);
        DrawShadow(matrix->m30, matrix->m31, matrix->m32);
    }

    // void FadeCansel(): the opening's fade cancelled (a button skips it).
    DC_OVERLAY_FUNCTION(title, 0x1db1360, "FadeCansel__Fv", void, FadeCansel, ())
    {
        Pointer<MidiState> midiState2(CSound_GetMidiState(CSnd));
        midiState2->fadeCh0On = 0;
        midiState2->fadeCh1On = 0;
        midiState2->fadeChFOn = 0;
        midiState2->fadeChEOn = 0;
        midiState2->fadeChDOn = 0;
        midiState2->fadeChCOn = 0;
        CSound_SetVol(CSnd, 15, 256);
        CSound_SetVol(CSnd, 14, 256);
        CSound_SetVol(CSnd, 13, 256);
        CSound_SetVol(CSnd, 12, 256);
        CSound_Step(CSnd);
    }

    // void LoadScene(): an opening scene's data read.
    DC_OVERLAY_FUNCTION(title, 0x1daf6c0, "LoadScene__Fv", void, LoadScene, ())
    {
        Frame<0x60> frame;
        Pointer<OpLoadSceneFrame> opLoadSceneFrame(frame + 0x0);
        World &w = world();
        uint64_t model2 = opSceneFiles().model2;
        *Pointer<Quad>(frame + 0x40) = *Pointer<Quad>(0x1dd5800);
        *Pointer<uint64_t>(frame + 0x40 + 16) = model2;
        for (int i = 0; turn(i < 3); i++)
        {
            LoadFile(opLoadSceneFrame->models[i].file, w.readBuffer, 0);
            CCharacter_LoadPackData(Cam + i, w.readBuffer, opLoadSceneFrame->models[i].pack, PassDataBuffer + i * 16, 0);
            Cam[i].motionFrame = 1.0f;
            Cam[i].motionSpeed = 1.0f;
            Cam[i].stepMotion = 0;
            Cam[i].lastMotion = 0;
            Cam[i].motionCamera = OP_MainCamera.as<decomp::CCamera>();
        }
    }

    // void LoadTexture(): the opening's textures read.
    DC_OVERLAY_FUNCTION(title, 0x1db5070, "LoadTexture__Fv", void, LoadTexture_title, ())
    {
        Frame<0x180> frame;
        Pointer<OpeningLoadTextureFrame> openingLoadTextureFrame(frame + 0x0);
        World &w = world();
        int i = 0x1dd6280;
        int i2 = frame + 0x10;
        int i3 = 11;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            Quad quad2 = *Pointer<Quad>(i + 16);
            i += 32;
            i3--;
            *Pointer<Quad>(i2) = quad;
            *Pointer<Quad>(i2 + 16) = quad2;
            i2 += 32;
        } while (turn(i3 > 0));
        *Pointer<uint64_t>(i2) = *Pointer<uint64_t>(i);
        CTextureManager_Initialize(TexManager, 16352);
        LoadFile(0x1dddb20 /* "opdat/dungeon/dungeon.pim" */, w.readBuffer, 0);
        openingLoadTextureFrame->textures[4].name = GetPackFile2(w.readBuffer, 0x1dddb40 /* "gaiji.img" */, 0);
        openingLoadTextureFrame->textures[5].name = GetPackFile2(w.readBuffer, 0x1dddb50 /* "fuki256.img" */, 0);
        openingLoadTextureFrame->textures[6].name = GetPackFile2(w.readBuffer, 0x1dddb60 /* "syst04.img" */, 0);
        openingLoadTextureFrame->textures[7].name = GetPackFile2(w.readBuffer, 0x1dddb70 /* "c07a01.img" */, 0);
        openingLoadTextureFrame->textures[8].name = GetPackFile2(w.readBuffer, 0x1dddb80 /* "c07a01an.img" */, 0);
        openingLoadTextureFrame->textures[9].name = GetPackFile2(w.readBuffer, 0x1dddb90 /* "p17a01.img" */, 0);
        openingLoadTextureFrame->textures[10].name = GetPackFile2(w.readBuffer, 0x1dddba0 /* "c08a01.img" */, 0);
        openingLoadTextureFrame->textures[11].name = GetPackFile2(w.readBuffer, 0x1dddbb0 /* "c09a01.img" */, 0);
        openingLoadTextureFrame->textures[12].name = GetPackFile2(w.readBuffer, 0x1dddbc0 /* "c09a01an.img" */, 0);
        openingLoadTextureFrame->textures[13].name = GetPackFile2(w.readBuffer, 0x1dddbd0 /* "c11a01.img" */, 0);
        openingLoadTextureFrame->textures[14].name = GetPackFile2(w.readBuffer, 0x1dddbe0 /* "c11a01an.img" */, 0);
        openingLoadTextureFrame->textures[15].name = GetPackFile2(w.readBuffer, 0x1dddbf0 /* "p19a01.img" */, 0);
        openingLoadTextureFrame->textures[16].name = GetPackFile2(w.readBuffer, 0x1dddc00 /* "p19a01an.img" */, 0);
        openingLoadTextureFrame->textures[17].name = GetPackFile2(w.readBuffer, 0x1dddc10 /* "ex.img" */, 0);
        openingLoadTextureFrame->textures[18].name = GetPackFile2(w.readBuffer, 0x1dddc18 /* "cloud.img" */, 0);
        openingLoadTextureFrame->textures[19].name = GetPackFile2(w.readBuffer, 0x1dddc28 /* "cloudan.img" */, 0);
        openingLoadTextureFrame->textures[20].name = GetPackFile2(w.readBuffer, 0x1dddc38 /* "cloud2.img" */, 0);
        openingLoadTextureFrame->textures[21].name = GetPackFile2(w.readBuffer, 0x1dddc48 /* "i01t01.img" */, 0);
        openingLoadTextureFrame->textures[22].name = GetPackFile2(w.readBuffer, 0x1dddc58 /* "i01t02.img" */, 0);
        openingLoadTextureFrame->textures[23].name = GetPackFile2(w.readBuffer, 0x1dddc68 /* "e01s01.img" */, 0);
        openingLoadTextureFrame->textures[24].name = GetPackFile2(w.readBuffer, 0x1dddc78 /* "fire.img" */, 0);
        openingLoadTextureFrame->textures[25].name = GetPackFile2(w.readBuffer, 0x1dddc88 /* "pause.img" */, 0);
        openingLoadTextureFrame->textures[26].name = GetPackFile2(w.readBuffer, 0x1dddc98 /* "pause_e.img" */, 0);
        openingLoadTextureFrame->textures[27].name = GetPackFile2(w.readBuffer, 0x1dddca8 /* "start2.img" */, 0);
        openingLoadTextureFrame->textures[28].name = GetPackFile2(w.readBuffer, 0x1dddcb8 /* "ashikage.img" */, 0);
        CTextureManager_LoadTextureBlock2(TexManager, -1, frame + 0x10);
        opCharaTex().texSlot[0] = 1;
        opCharaTex().texSlot[1] = 2;
        opCharaTex().texSlot[4] = 2;
        opCharaTex().texSlot[5] = 2;
        opCharaTex().texSlot[3] = 4;
        opCharaTex().texSlot[2] = 3;
        opCharaTex().texSlot[6] = 5;
        opCharaTex().texSlot[7] = 6;
    }

    // void SetDanceMotion(): the opening's dance motions read and set.
    DC_OVERLAY_FUNCTION(title, 0x1db5750, "SetDanceMotion__Fv", void, SetDanceMotion, ())
    {
        World &w = world();
        LoadFile(0x1dddd50 /* "opdat/chara/01p19a1a.chr" */, w.readBuffer, 0);
        CCharacter_LoadPackData2(AddressOf(UraEventMan, events[41].frame), w.readBuffer, 0x1dddd70 /* "01p19a1a.cfg" */, CharaDataBuffer + 4, CharaDataBuffer + 6, 0);
        opChara(g_machine.ram, 6).motionFrame = 120.0f;
        opChara(g_machine.ram, 6).motionSpeed = 0.1f;
        opChara(g_machine.ram, 6).stepMotion = 0;
        opChara(g_machine.ram, 6).lastMotion = 0;
        opChara(g_machine.ram, 6).keyData->motions[0].startFrame = opNoroiMotion(g_machine.ram, 0).firstFrame;
        opChara(g_machine.ram, 6).keyData->motions[0].endFrame = opNoroiMotion(g_machine.ram, 0).length;
        LoadFile(0x1dddd80 /* "opdat/chara/01p17a1a.chr" */, w.readBuffer, 0);
        CCharacter_LoadPackData2(AddressOf(UraEventMan, slots[48]), w.readBuffer, 0x1dddda0 /* "01p17a1a.cfg" */, CharaDataBuffer + 4, CharaDataBuffer + 6, 0);
        opChara(g_machine.ram, 7).motionFrame = 1.0f;
        opChara(g_machine.ram, 7).motionSpeed = 0.1f;
        opChara(g_machine.ram, 7).stepMotion = 0;
        opChara(g_machine.ram, 7).lastMotion = 0;
        opChara(g_machine.ram, 7).keyData->motions[0].startFrame = opDancerMotion(g_machine.ram, 0).firstFrame;
        opChara(g_machine.ram, 7).keyData->motions[0].endFrame = opDancerMotion(g_machine.ram, 0).length;
    }

    // void LoadCharaData(int, int): an opening character's data read.
    DC_OVERLAY_FUNCTION(title, 0x1db8f00, "LoadCharaData__Fii", void, LoadCharaData, (int a0, int a1))
    {
        Frame<0xa0> frame;
        Pointer<OpLoadCharaDataFrame> opLoadCharaDataFrame(frame + 0x0);
        World &w = world();
        int i = 0x1dd6950;
        int i2 = frame + 0x70;
        int i3 = 3;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            i += 16;
            i3--;
            *Pointer<Quad>(i2) = quad;
            i2 += 16;
        } while (turn(i3 > 0));
        int loadState = g_CScript->actors[a1].loadState;
        if (loadState != 2)
        {
            if (loadState == 1)
            {
                if (ReadBGSync())
                    return;
                g_CScript->actors[a1].loadState = 2;
                return;
            }
            if (loadState)
                return;
            LoadFileBG(opLoadCharaDataFrame->files[a1].file, w.readBuffer, 0);
            g_CScript->actors[a1].loadState = 1;
            return;
        }
        int n = (Chara_3 + a1).address;
        CCharacter_Initialize(n);
        CharaDataBuffer[a0].used = 0;
        CCharacter_LoadPackData(n, w.readBuffer, opLoadCharaDataFrame->files[a1].pack, CharaDataBuffer + a0, 0);
        Chara_3[a1].motionFrame = 10.0f;
        Chara_3[a1].motionSpeed = 0.05f;
        Chara_3[a1].stepMotion = 0;
        Chara_3[a1].lastMotion = 0;
        g_CScript->actors[a1].loadPack = -1;
        g_CScript->actors[a1].loadState = -1;
    }

    // void LoadCharaMajin(): the genie's data read.
    DC_OVERLAY_FUNCTION(title, 0x1dbfb10, "LoadCharaMajin__Fv", void, LoadCharaMajin, ())
    {
        World &w = world();
        int loadState = opScript().actors[4].loadState;
        if (loadState == 2)
        {
            CCharacter_Initialize(AddressOf(DngEventMan, events[59].element));
            CCharacter_LoadPackData(AddressOf(DngEventMan, events[59].element), w.readBuffer, 0x1ddf928 /* "04c08b.cfg" */, CharaDataBuffer + 6, 0);
            opChara(g_machine.ram, 4).motionFrame = 5.0f;
            opChara(g_machine.ram, 4).motionSpeed = 1.0f;
            opChara(g_machine.ram, 4).stepMotion = 0;
            opChara(g_machine.ram, 4).lastMotion = 0;
            opScript().actors[4].loadPack = -1;
            opScript().actors[4].loadState = -1;
            return;
        }
        if (loadState == 1)
        {
            if (ReadBGSync())
                return;
            opScript().actors[4].loadState = 2;
            return;
        }
        if (loadState)
            return;
        LoadFileBG(0x1ddf910 /* "opdat/norn2/majinb.pak" */, w.readBuffer, 0);
        opScript().actors[4].loadState = 1;
    }

    // void OpB_LoadDataBG(): the opening's part B background read.
    DC_OVERLAY_FUNCTION(title, 0x1db93d0, "OpB_LoadDataBG__Fv", void, OpB_LoadDataBG, ())
    {
        do
        {
            if (!ReadBGSync())
            {
                LoadFileBG(0x1dde3d0 /* "opdat/norn/norn.pak" */, world().readBuffer, 0);
                opScript().dataLoad = -1;
                return;
            }
        } while (turn(true));
    }

    // void OpB_LoadDataBG2(): the opening's part B second background read.
    DC_OVERLAY_FUNCTION(title, 0x1db9420, "OpB_LoadDataBG2__Fv", void, OpB_LoadDataBG2, ())
    {
        do
        {
            if (!ReadBGSync())
            {
                LoadFileBG(0x1dde3f0 /* "opdat/toan/toan.pim" */, world().readBuffer, 0);
                opScript().dataLoad = -1;
                return;
            }
        } while (turn(true));
    }

    // void OpC_LoadDataBG(): the opening's part C background read.
    DC_OVERLAY_FUNCTION(title, 0x1dbbea0, "OpC_LoadDataBG__Fv", void, OpC_LoadDataBG, ())
    {
        do
        {
            if (!ReadBGSync())
            {
                LoadFileBG(0x1ddebd0 /* "opdat/norn2/norn2.pim" */, world().readBuffer, 0);
                opScript().dataLoad = -1;
                return;
            }
        } while (turn(true));
    }

    // void OpC_LoadDataBG2(): the opening's part C second background read.
    DC_OVERLAY_FUNCTION(title, 0x1dbbef0, "OpC_LoadDataBG2__Fv", void, OpC_LoadDataBG2, ())
    {
        do
        {
            if (!ReadBGSync())
            {
                LoadFileBG(0x1ddebf0 /* "opdat/norn2/ndance.pak" */, world().readBuffer, 0);
                opScript().dataLoad = -1;
                return;
            }
        } while (turn(true));
    }

    // void OpC_LoadDataBG3(): the opening's part C third background read.
    DC_OVERLAY_FUNCTION(title, 0x1dbbf40, "OpC_LoadDataBG3__Fv", void, OpC_LoadDataBG3, ())
    {
        do
        {
            if (!ReadBGSync())
            {
                LoadFileBG(0x1ddec10 /* "opdat/norn2/majin.pak" */, world().readBuffer, 0);
                opScript().dataLoad = -1;
                return;
            }
        } while (turn(true));
    }

    // void OpC_LoadDataBG4(): the opening's part C fourth background read.
    DC_OVERLAY_FUNCTION(title, 0x1dbbf90, "OpC_LoadDataBG4__Fv", void, OpC_LoadDataBG4, ())
    {
        do
        {
            if (!ReadBGSync())
            {
                LoadFileBG(0x1ddebd0 /* "opdat/norn2/norn2.pim" */, world().readBuffer, 0);
                opScript().dataLoad = -1;
                return;
            }
        } while (turn(true));
    }

    // void OpC_LoadDataBG5(): the opening's part C fifth background read.
    DC_OVERLAY_FUNCTION(title, 0x1dbbfe0, "OpC_LoadDataBG5__Fv", void, OpC_LoadDataBG5, ())
    {
        do
        {
            if (!ReadBGSync())
            {
                LoadFileBG(0x1ddec30 /* "opdat/norn3/norn3.pak" */, world().readBuffer, 0);
                opScript().dataLoad = -1;
                return;
            }
        } while (turn(true));
    }

    // void OpC_InitProcess2(): the opening's part C second process set up.
    DC_OVERLAY_FUNCTION(title, 0x1dbcdd0, "OpC_InitProcess2__Fv", void, OpC_InitProcess2, ())
    {
        Frame<0x2e0> frame;
        Pointer<TextureFileEntry> textureFileEntry(frame + 0x40);
        Pointer<TextureFileEntry> textureFileEntry2(frame + 0x4c);
        Pointer<TextureFileEntry> textureFileEntry3(frame + 0x58);
        Pointer<FrameAttributes> frameAttributes(frame + 0x100);
        Pointer<FrameAttributes> frameAttributes2(frame + 0x160);
        Pointer<FrameAttributes> frameAttributes3(frame + 0x1c0);
        Pointer<FrameAttributes> frameAttributes4(frame + 0x220);
        Pointer<FrameAttributes> frameAttributes5(frame + 0x280);
        World &w = world();
        do
        {
        } while (turn(ReadBGSync()));
        CTextureManager_DeleteTextureBlock(TexManager, 0);
        CTextureManager_DeleteTextureBlock(TexManager, 14);
        CTextureManager_CleanUpBuffer(TexManager);
        int i = 0x1dd7cf0;
        int i2 = textureFileEntry.address;
        int i3 = 11;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            i += 16;
            i3--;
            *Pointer<Quad>(i2) = quad;
            i2 += 16;
        } while (turn(i3 > 0));
        *Pointer<uint32_t>(i2) = *Pointer<uint32_t>(i);
        textureFileEntry2->name = GetPackFile2(w.readBuffer, 0x1dded08 /* "fire.img" */, 0);
        textureFileEntry2->slot = 0;
        textureFileEntry2->value = 0;
        textureFileEntry3->name = 0;
        CTextureManager_LoadTextureBlock2(TexManager, 0, textureFileEntry);
        textureFileEntry->name = GetPackFile2(w.readBuffer, 0x1ddef68 /* "ashikage.img" */, 0);
        textureFileEntry->slot = 17;
        textureFileEntry->value = 0;
        textureFileEntry2->name = 0;
        CTextureManager_LoadTextureBlock2(TexManager, 17, textureFileEntry);
        opCharaDataBuffer(g_machine.ram, 6).used = 0;
        int loadMDSFile2 = LoadMDSFile2(GetPackFile2(w.readBuffer, 0x1ddef78 /* "ashikage.mds" */, 0), CharaDataBuffer + 6, 2, 0, 0);
        for (int i4 = 0; turn(i4 < 16); i4++)
            Shadow_2[i4] = loadMDSFile2;
        textureFileEntry->name = GetPackFile2(w.readBuffer, 0x1ddef88 /* "p05b01.img" */, 0);
        textureFileEntry->slot = 4;
        textureFileEntry->value = 0;
        textureFileEntry2->name = 0;
        CTextureManager_LoadTextureBlock2(TexManager, 4, textureFileEntry);
        CCharacter_LoadPackData(AddressOf(MainMonstorUnit, baseModels[2].charas[0].motionKeyStart[4]), w.readBuffer, 0x1ddef98 /* "04p05b.cfg" */, CharaDataBuffer + 6, 0);
        CFrameAttr_construct(frameAttributes);
        frameAttributes->scissor = 0;
        CFrame_SetAttr(opChara(g_machine.ram, 14).rootFrame, frameAttributes, 1, 4);
        opChara(g_machine.ram, 14).motionFrame = 1.0f;
        opChara(g_machine.ram, 14).motionSpeed = 1.0f;
        opChara(g_machine.ram, 14).stepMotion = 0;
        opChara(g_machine.ram, 14).lastMotion = 0;
        textureFileEntry->name = GetPackFile2(w.readBuffer, 0x1ddefa8 /* "p15a01.img" */, 0);
        textureFileEntry->slot = 9;
        textureFileEntry->value = 0;
        textureFileEntry2->name = 0;
        CTextureManager_LoadTextureBlock2(TexManager, 9, textureFileEntry);
        CCharacter_LoadPackData(AddressOf(MainMonstorUnit, baseModels[3].charas[2].motionKeyStart[4]), w.readBuffer, 0x1ddefb8 /* "04p15a.cfg" */, CharaDataBuffer + 6, 0);
        CFrameAttr_construct(frameAttributes2);
        frameAttributes2->scissor = 0;
        CFrame_SetAttr(opChara(g_machine.ram, 19).rootFrame, frameAttributes2, 1, 4);
        opChara(g_machine.ram, 19).motionFrame = 1.0f;
        opChara(g_machine.ram, 19).motionSpeed = 1.0f;
        opChara(g_machine.ram, 19).stepMotion = 0;
        opChara(g_machine.ram, 19).lastMotion = 0;
        CCharacter_LoadPackData(AddressOf(MainMonstorUnit, baseModels[4].charas[0].motionKeyStart[4]), w.readBuffer, 0x1ddefc8 /* "04p16a.cfg" */, CharaDataBuffer + 6, 0);
        CFrameAttr_construct(frameAttributes3);
        frameAttributes3->scissor = 0;
        CFrame_SetAttr(opChara(g_machine.ram, 20).rootFrame, frameAttributes3, 1, 4);
        opChara(g_machine.ram, 20).motionFrame = 1.0f;
        opChara(g_machine.ram, 20).motionSpeed = 1.0f;
        opChara(g_machine.ram, 20).stepMotion = 0;
        opChara(g_machine.ram, 20).lastMotion = 0;
        textureFileEntry->name = GetPackFile2(w.readBuffer, 0x1ddefd8 /* "p01a01.img" */, 0);
        textureFileEntry->slot = 5;
        textureFileEntry->value = 0;
        textureFileEntry2->name = 0;
        CTextureManager_LoadTextureBlock2(TexManager, 5, textureFileEntry);
        CCharacter_LoadPackData(AddressOf(MainMonstorUnit, baseModels[2].charas[1].motionKeyStart[4]), w.readBuffer, 0x1ddefe8 /* "04p01a.cfg" */, CharaDataBuffer + 6, 0);
        CFrameAttr_construct(frameAttributes4);
        frameAttributes4->scissor = 0;
        CFrame_SetAttr(opChara(g_machine.ram, 15).rootFrame, frameAttributes4, 1, 4);
        opChara(g_machine.ram, 15).motionFrame = 300.0f;
        opChara(g_machine.ram, 15).motionSpeed = 0.5f;
        opChara(g_machine.ram, 15).stepMotion = 0;
        opChara(g_machine.ram, 15).lastMotion = 0;
        textureFileEntry->name = GetPackFile2(w.readBuffer, 0x1ddeff8 /* "p12a01.img" */, 0);
        textureFileEntry->slot = 6;
        textureFileEntry->value = 0;
        textureFileEntry2->name = 0;
        CTextureManager_LoadTextureBlock2(TexManager, 6, textureFileEntry);
        CCharacter_LoadPackData(AddressOf(MainMonstorUnit, baseModels[2].charas[2].motionKeyStart[4]), w.readBuffer, 0x1ddf008 /* "04p12a.cfg" */, CharaDataBuffer + 6, 0);
        CFrameAttr_construct(frameAttributes5);
        frameAttributes5->scissor = 0;
        CFrame_SetAttr(opChara(g_machine.ram, 16).rootFrame, frameAttributes5, 1, 4);
        opChara(g_machine.ram, 16).motionFrame = 300.0f;
        opChara(g_machine.ram, 16).motionSpeed = 0.5f;
        opChara(g_machine.ram, 16).stepMotion = 0;
        opChara(g_machine.ram, 16).lastMotion = 0;
        opScript().initAct = 0;
    }

    // void OpC_InitProcess4(): the opening's part C fourth process set up.
    DC_OVERLAY_FUNCTION(title, 0x1dbda20, "OpC_InitProcess4__Fv", void, OpC_InitProcess4, ())
    {
        Frame<0xd0> frame;
        Pointer<TextureFileEntry> textureFileEntry(frame + 0x1c);
        Pointer<TextureFileEntry> textureFileEntry2(frame + 0x28);
        Pointer<TextureFileEntry> textureFileEntry3(frame + 0x34);
        Pointer<TextureFileEntry> textureFileEntry4(frame + 0x40);
        Pointer<TextureFileEntry> textureFileEntry5(frame + 0x4c);
        Pointer<TextureFileEntry> textureFileEntry6(frame + 0x58);
        Pointer<TextureFileEntry> textureFileEntry7(frame + 0x64);
        Pointer<TextureFileEntry> textureFileEntry8(frame + 0x70);
        Pointer<TextureFileEntry> textureFileEntry9(frame + 0x7c);
        Pointer<TextureFileEntry> textureFileEntry10(frame + 0x88);
        Pointer<TextureFileEntry> textureFileEntry11(frame + 0x94);
        Pointer<TextureFileEntry> textureFileEntry12(frame + 0xa0);
        Pointer<TextureFileEntry> textureFileEntry13(frame + 0xac);
        Pointer<TextureFileEntry> textureFileEntry14(frame + 0xb8);
        World &w = world();
        do
        {
        } while (turn(ReadBGSync()));
        CTextureManager_DeleteTextureBlock(TexManager, 0);
        CTextureManager_DeleteTextureBlock(TexManager, 10);
        CTextureManager_DeleteTextureBlock(TexManager, 11);
        CTextureManager_CleanUpBuffer(TexManager);
        int i = 0x1dd7db0;
        int i2 = frame + 0x10;
        int i3 = 11;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            i += 16;
            i3--;
            *Pointer<Quad>(i2) = quad;
            i2 += 16;
        } while (turn(i3 > 0));
        *Pointer<uint32_t>(i2) = *Pointer<uint32_t>(i);
        textureFileEntry->name = GetPackFile2(w.readBuffer, 0x1dded08 /* "fire.img" */, 0);
        textureFileEntry->slot = 0;
        textureFileEntry->value = 0;
        textureFileEntry2->name = GetPackFile2(w.readBuffer, 0x1dded18 /* "t0203.img" */, 0);
        textureFileEntry2->slot = 10;
        textureFileEntry2->value = 0;
        textureFileEntry3->name = GetPackFile2(w.readBuffer, 0x1dded28 /* "e01b01.img" */, 0);
        textureFileEntry3->slot = 10;
        textureFileEntry3->value = 0;
        textureFileEntry4->name = GetPackFile2(w.readBuffer, 0x1dded38 /* "e01b02.img" */, 0);
        textureFileEntry4->slot = 10;
        textureFileEntry4->value = 0;
        textureFileEntry5->name = GetPackFile2(w.readBuffer, 0x1dded48 /* "e01b03.img" */, 0);
        textureFileEntry5->slot = 10;
        textureFileEntry5->value = 0;
        textureFileEntry6->name = GetPackFile2(w.readBuffer, 0x1dded58 /* "e01t01.img" */, 0);
        textureFileEntry6->slot = 10;
        textureFileEntry6->value = 0;
        textureFileEntry7->name = GetPackFile2(w.readBuffer, 0x1dded68 /* "t0205.img" */, 0);
        textureFileEntry7->slot = 10;
        textureFileEntry7->value = 0;
        textureFileEntry8->name = GetPackFile2(w.readBuffer, 0x1dded78 /* "t0003.img" */, 0);
        textureFileEntry8->slot = 11;
        textureFileEntry8->value = 0;
        textureFileEntry9->name = GetPackFile2(w.readBuffer, 0x1dded88 /* "e01s03.img" */, 0);
        textureFileEntry9->slot = 11;
        textureFileEntry9->value = 0;
        textureFileEntry10->name = GetPackFile2(w.readBuffer, 0x1dded98 /* "e01s06.img" */, 0);
        textureFileEntry10->slot = 11;
        textureFileEntry10->value = 0;
        textureFileEntry11->name = GetPackFile2(w.readBuffer, 0x1ddeda8 /* "t0001.img" */, 0);
        textureFileEntry11->slot = 11;
        textureFileEntry11->value = 0;
        textureFileEntry12->name = GetPackFile2(w.readBuffer, 0x1ddf0e8 /* "bakuhatu.img" */, 0);
        textureFileEntry12->slot = 17;
        textureFileEntry12->value = 0;
        textureFileEntry13->name = GetPackFile2(w.readBuffer, 0x1ddf0f8 /* "sunakemuri.img" */, 0);
        textureFileEntry13->slot = 17;
        textureFileEntry13->value = 0;
        textureFileEntry14->name = 0;
        CTextureManager_LoadTextureBlock2(TexManager, -1, frame + 0x10);
        opScript().initAct = 0;
    }

    // void OpD_LoadDataBG(): the opening's part D background read.
    DC_OVERLAY_FUNCTION(title, 0x1dc40b0, "OpD_LoadDataBG__Fv", void, OpD_LoadDataBG, ())
    {
        do
        {
            if (!ReadBGSync())
            {
                LoadFileBG(0x1ddfa40 /* "opdat/norn4/seirei.pak" */, world().readBuffer, 0);
                opScript().dataLoad = -1;
                return;
            }
        } while (turn(true));
    }

    // void OpD_LoadDataBG2(): the opening's part D second background read.
    DC_OVERLAY_FUNCTION(title, 0x1dc4100, "OpD_LoadDataBG2__Fv", void, OpD_LoadDataBG2, ())
    {
        Frame<0x20> frame;
        Pointer<FileSize> fileSize(frame + 0x1c);
        World &w = world();
        do
        {
            if (!ReadBGSync())
            {
                LoadFileBG(0x1ddfa60 /* "opdat/norn4/seirei2.pak" */, w.readBuffer, fileSize);
                SndBgmLoadBG(0, w.readBuffer + ((fileSize->size >> 4) << 4) + 16, 0);
                opScript().dataLoad = -1;
                return;
            }
        } while (turn(true));
    }

    // void CSeireiKing::Draw(float *, float, int): the spirit king drawn (its sprites and blend: GS packets the
    // original writes in RAM).
    DC_OVERLAY_FUNCTION(title, 0x1dae590, "Draw__11CSeireiKingFPffi", void, CSeireiKing_Draw, (Pointer<CSeireiKing> self, int a1, Float a2, int a3))
    {
        Frame<0x170> frame;
        Pointer<FVector> vector(frame + 0xa0);
        Pointer<IntVector> intVector(frame + 0xb0);
        Pointer<IntVector> intVector2(frame + 0xc0);
        Pointer<IntVector> intVector3(frame + 0xd0);
        Pointer<IntVector> intVector4(frame + 0xe0);
        Pointer<IntRect> intRect(frame + 0xf0);
        Pointer<IntRect> intRect2(frame + 0x100);
        Pointer<IntRect> intRect3(frame + 0x110);
        Pointer<IntRect> intRect4(frame + 0x120);
        Pointer<IntRect> intRect5(frame + 0x130);
        Pointer<IntRect> intRect6(frame + 0x140);
        Pointer<IntRect> intRect7(frame + 0x150);
        Pointer<GsAlphaFields> gsAlphaFields(frame + 0x160);
        Pointer<GsZbufFields> gsZbufFields(frame + 0x168);
        Pointer<GsAlphaReg>(gsAlphaFields.address)->value = *mgAlpha;
        gsAlphaFields->blend &= -4;
        gsAlphaFields->blend = (gsAlphaFields->blend & -13) | 8;
        gsAlphaFields->blend &= -49;
        gsAlphaFields->blend = (gsAlphaFields->blend & -193) | 64;
        MGSetGsALPHA(gsAlphaFields);
        Pointer<GsZbufReg>(gsZbufFields.address)->value = *mgZBuffer;
        gsZbufFields->mask = (gsZbufFields->mask & -2) | 1;
        MGSetGsZBUF(gsZbufFields);
        sceVu0CopyVector(self.address, a1);
        int rand2 = rand();
        int n = a3 * 5;
        int n2 = n * 40;
        int n3 = a3 * 5;
        int n4 = n3 * 20;
        self->trail[0].x += Float(n4 - rand2 % n2) / 100.0f;
        int rand3 = rand();
        self->trail[0].y += Float(n4 - rand3 % n2) / 100.0f;
        int rand4 = rand();
        self->trail[0].z += Float(n4 - rand4 % n2) / 100.0f;
        int i = 0;
        for (;;)
        {
            if (i >= 19)
            {
                MGSetGsALPHA(0);
                MGSetGsZBUF(0);
                return;
            }
            loopTurned();
            if (self->ages[i] >= 0)
            {
                vector->x = self->trail[i].x;
                vector->y = self->trail[i].y;
                vector->z = self->trail[i].z;
                vector->w = 1.0f;
                Float f2 = a2 / 2.0f;
                if (MGRotTransPers3DSprite(intVector, intVector2, vector, a2, f2, 0) == 1)
                {
                    intVector3->x = intVector2->x;
                    intVector3->y = intVector->y;
                    intVector3->z = intVector->z;
                    Pointer<IntVector4>(intVector3.address)->w = Pointer<IntVector4>(intVector.address)->w;
                    intVector4->x = intVector->x;
                    intVector4->y = intVector2->y;
                    intVector4->z = intVector2->z;
                    Pointer<IntVector4>(intVector4.address)->w = Pointer<IntVector4>(intVector2.address)->w;
                    int n5 = rand() % 3;
                    if (n5 != 2)
                    {
                        if (n5 != 1)
                        {
                            if (!n5)
                            {
                                intRect->x = 0;
                                intRect->y = 0;
                                intRect->w = 64;
                                intRect->h = 64;
                                int texture2 = CTextureManager_GetTexture2(TexManager, 0x1ddbf68 /* "eef01" */, -1);
                                set3DSprite2(0, texture2, intRect, intVector, intVector3, intVector4, intVector2, fptoui(self->levels[i]));
                            }
                        }
                        else
                        {
                            intRect2->x = 0;
                            intRect2->y = 0;
                            intRect2->w = 64;
                            intRect2->h = 64;
                            int texture2 = CTextureManager_GetTexture2(TexManager, 0x1ddbf70 /* "eef02" */, -1);
                            set3DSprite2(0, texture2, intRect2, intVector, intVector3, intVector4, intVector2, fptoui(self->levels[i]));
                        }
                    }
                    else
                    {
                        intRect3->x = 0;
                        intRect3->y = 0;
                        intRect3->w = 64;
                        intRect3->h = 64;
                        int texture2 = CTextureManager_GetTexture2(TexManager, 0x1ddbf78 /* "eef04" */, -1);
                        set3DSprite2(0, texture2, intRect3, intVector, intVector3, intVector4, intVector2, fptoui(self->levels[i]));
                    }
                }
                int rand5 = rand();
                vector->x += Float(n4 - rand5 % n2) / 100.0f;
                int rand6 = rand();
                vector->y += Float(n4 - rand6 % n2) / 100.0f;
                int rand7 = rand();
                vector->z += Float(n4 - rand7 % n2) / 100.0f;
                if (MGRotTransPers3DSprite(intVector, intVector2, vector, a2, f2, 0) == 1)
                {
                    intVector3->x = intVector2->x;
                    intVector3->y = intVector->y;
                    intVector3->z = intVector->z;
                    Pointer<IntVector4>(intVector3.address)->w = Pointer<IntVector4>(intVector.address)->w;
                    intVector4->x = intVector->x;
                    intVector4->y = intVector2->y;
                    intVector4->z = intVector2->z;
                    Pointer<IntVector4>(intVector4.address)->w = Pointer<IntVector4>(intVector2.address)->w;
                    int rand8 = rand();
                    int i2 = rand8 & 3;
                    if (rand8 < 0 && i2)
                        i2 -= 4;
                    if (i2 != 3)
                    {
                        if (i2 != 2)
                        {
                            if (i2 != 1)
                            {
                                if (!i2)
                                {
                                    intRect4->x = 0;
                                    intRect4->y = 0;
                                    intRect4->w = 32;
                                    intRect4->h = 32;
                                    int texture2 = CTextureManager_GetTexture2(TexManager, 0x1ddbf80 /* "eef05" */, -1);
                                    set3DSprite2(0, texture2, intRect4, intVector, intVector3, intVector4, intVector2, fptoui(self->levels[i]));
                                }
                            }
                            else
                            {
                                intRect5->x = 32;
                                intRect5->y = 0;
                                intRect5->w = 32;
                                intRect5->h = 32;
                                int texture2 = CTextureManager_GetTexture2(TexManager, 0x1ddbf80 /* "eef05" */, -1);
                                set3DSprite2(0, texture2, intRect5, intVector, intVector3, intVector4, intVector2, fptoui(self->levels[i]));
                            }
                        }
                        else
                        {
                            intRect6->x = 0;
                            intRect6->y = 32;
                            intRect6->w = 32;
                            intRect6->h = 32;
                            int texture2 = CTextureManager_GetTexture2(TexManager, 0x1ddbf80 /* "eef05" */, -1);
                            set3DSprite2(0, texture2, intRect6, intVector, intVector3, intVector4, intVector2, fptoui(self->levels[i]));
                        }
                    }
                    else
                    {
                        intRect7->x = 32;
                        intRect7->y = 32;
                        intRect7->w = 32;
                        intRect7->h = 32;
                        int texture2 = CTextureManager_GetTexture2(TexManager, 0x1ddbf80 /* "eef05" */, -1);
                        set3DSprite2(0, texture2, intRect7, intVector, intVector3, intVector4, intVector2, fptoui(self->levels[i]));
                    }
                }
            }
            i++;
        }
    }

    // void CSeireiKing::Draw2(CCamera *, float *, float *): the spirit king's light drawn.
    DC_OVERLAY_FUNCTION(title, 0x1daedb0, "Draw2__11CSeireiKingFP7CCameraPfPf", void, CSeireiKing_Draw2, (Pointer<CSeireiKing> self, int a1, int a2, int a3))
    {
        Frame<0x140> frame;
        Pointer<SeireiKingDraw2Frame> seireiKingDraw2Frame(frame + 0x0);
        Pointer<FVector> vector(frame + 0xa0);
        Pointer<FVector> vector2(frame + 0xb0);
        Pointer<IntVector4> intVector4(frame + 0xc0);
        Pointer<IntVector4> intVector42(frame + 0xd0);
        Pointer<IntVector4> intVector43(frame + 0x100);
        Pointer<IntVector4> intVector44(frame + 0x110);
        Pointer<IntRect> intRect(frame + 0x120);
        Pointer<GsAlphaFields> gsAlphaFields(frame + 0x130);
        Pointer<GsZbufFields> gsZbufFields(frame + 0x138);
        CCamera_GetPos(a1, vector);
        vector->x -= asFloat(*Pointer<uint32_t>(a3));
        vector->y -= asFloat(*Pointer<uint32_t>(a3 + 4));
        vector->z -= asFloat(*Pointer<uint32_t>(a3 + 8));
        sceVu0Normalize(vector.address, vector.address);
        vector->x *= 25.0f;
        vector->y *= 25.0f;
        vector->z *= 25.0f;
        Pointer<GsAlphaReg>(gsAlphaFields.address)->value = *mgAlpha;
        gsAlphaFields->blend &= -4;
        gsAlphaFields->blend = (gsAlphaFields->blend & -13) | 8;
        gsAlphaFields->blend &= -49;
        gsAlphaFields->blend = (gsAlphaFields->blend & -193) | 64;
        MGSetGsALPHA(gsAlphaFields);
        Pointer<GsZbufReg>(gsZbufFields.address)->value = *mgZBuffer;
        gsZbufFields->mask = (gsZbufFields->mask & -2) | 1;
        MGSetGsZBUF(gsZbufFields);
        Float lightLevel = self->lightLevel;
        if (lightLevel > 0.0f)
        {
            self->lightLevel = lightLevel - 1.0f;
            sceVu0CopyVector(int(AddressOf(self, lightX).address), a2);
            vector2->x = self->lightX;
            vector2->y = self->lightY;
            vector2->z = self->lightZ;
            vector2->w = 1.0f;
            if (MGRotTransPers3DSprite(intVector4, intVector42, vector2, 5.0f, 2.5f, 0) == 1)
            {
                seireiKingDraw2Frame->cornerB.x = seireiKingDraw2Frame->spriteMax.x;
                seireiKingDraw2Frame->cornerB.y = seireiKingDraw2Frame->spriteMin.y;
                seireiKingDraw2Frame->cornerB.z = seireiKingDraw2Frame->spriteMin.z;
                intVector43->w = intVector4->w;
                seireiKingDraw2Frame->cornerC.x = seireiKingDraw2Frame->spriteMin.x;
                seireiKingDraw2Frame->cornerC.y = seireiKingDraw2Frame->spriteMax.y;
                seireiKingDraw2Frame->cornerC.z = seireiKingDraw2Frame->spriteMax.z;
                intVector44->w = intVector42->w;
                vector2->x += vector->x;
                vector2->y += vector->y;
                vector2->z += vector->z;
                if (MGRotTransPers3DSprite(frame + 0xe0, frame + 0xf0, vector2, 5.0f, 2.5f, 0) == 1)
                {
                    int z = seireiKingDraw2Frame->innerMin.z;
                    seireiKingDraw2Frame->spriteMax.z = z;
                    seireiKingDraw2Frame->cornerC.z = z;
                    seireiKingDraw2Frame->spriteMin.z = z;
                    seireiKingDraw2Frame->cornerB.z = z;
                }
                intRect->x = 0;
                intRect->y = 0;
                intRect->w = 64;
                intRect->h = 64;
                int texture2 = CTextureManager_GetTexture2(TexManager, 0x1ddbf68 /* "eef01" */, -1);
                set3DSprite2(0, texture2, intRect, intVector4, intVector43, intVector44, intVector42, fptoui(self->lightLevel));
            }
        }
        MGSetGsALPHA(0);
        MGSetGsZBUF(0);
    }

    // void CMajinBeem::Draw2(CCamera *, float *, float *): the genie's beam drawn.
    DC_OVERLAY_FUNCTION(title, 0x1dadfa0, "Draw2__10CMajinBeemFP7CCameraPfPf", void, CMajinBeem_Draw2, (Pointer<CMajinBeem> self, int a1, int a2, int a3))
    {
        Frame<0x140> frame;
        Pointer<SeireiKingDraw2Frame> seireiKingDraw2Frame(frame + 0x0);
        Pointer<FVector> vector(frame + 0xa0);
        Pointer<FVector> vector2(frame + 0xb0);
        Pointer<IntVector4> intVector4(frame + 0xc0);
        Pointer<IntVector4> intVector42(frame + 0xd0);
        Pointer<IntVector4> intVector43(frame + 0x100);
        Pointer<IntVector4> intVector44(frame + 0x110);
        Pointer<IntRect> intRect(frame + 0x120);
        Pointer<GsAlphaFields> gsAlphaFields(frame + 0x130);
        Pointer<GsZbufFields> gsZbufFields(frame + 0x138);
        CCamera_GetPos(a1, vector);
        vector->x -= asFloat(*Pointer<uint32_t>(a3));
        vector->y -= asFloat(*Pointer<uint32_t>(a3 + 4));
        vector->z -= asFloat(*Pointer<uint32_t>(a3 + 8));
        sceVu0Normalize(vector.address, vector.address);
        vector->x *= 15.0f;
        vector->y *= 15.0f;
        vector->z *= 15.0f;
        Pointer<GsAlphaReg>(gsAlphaFields.address)->value = *mgAlpha;
        gsAlphaFields->blend &= -4;
        gsAlphaFields->blend = (gsAlphaFields->blend & -13) | 8;
        gsAlphaFields->blend &= -49;
        gsAlphaFields->blend = (gsAlphaFields->blend & -193) | 64;
        MGSetGsALPHA(gsAlphaFields);
        Pointer<GsZbufReg>(gsZbufFields.address)->value = *mgZBuffer;
        gsZbufFields->mask = (gsZbufFields->mask & -2) | 1;
        MGSetGsZBUF(gsZbufFields);
        Float glowAlpha = self->glowAlpha;
        if (glowAlpha > 0.0f)
        {
            self->glowAlpha = glowAlpha - 1.0f;
            self->glowSize -= 0.25f;
            sceVu0CopyVector(int(AddressOf(self, glowX).address), a2);
            vector2->x = self->glowX;
            vector2->y = self->glowY;
            vector2->z = self->glowZ;
            vector2->w = 1.0f;
            Float glowSize = self->glowSize;
            if (MGRotTransPers3DSprite(intVector4, intVector42, vector2, glowSize, glowSize / 2.0f, 0) == 1)
            {
                seireiKingDraw2Frame->cornerB.x = seireiKingDraw2Frame->spriteMax.x;
                seireiKingDraw2Frame->cornerB.y = seireiKingDraw2Frame->spriteMin.y;
                seireiKingDraw2Frame->cornerB.z = seireiKingDraw2Frame->spriteMin.z;
                intVector43->w = intVector4->w;
                seireiKingDraw2Frame->cornerC.x = seireiKingDraw2Frame->spriteMin.x;
                seireiKingDraw2Frame->cornerC.y = seireiKingDraw2Frame->spriteMax.y;
                seireiKingDraw2Frame->cornerC.z = seireiKingDraw2Frame->spriteMax.z;
                intVector44->w = intVector42->w;
                vector2->x += vector->x;
                vector2->y += vector->y;
                vector2->z += vector->z;
                Float glowSize2 = self->glowSize;
                if (MGRotTransPers3DSprite(frame + 0xe0, frame + 0xf0, vector2, glowSize2, glowSize2 / 2.0f, 0) == 1)
                {
                    int z = seireiKingDraw2Frame->innerMin.z;
                    seireiKingDraw2Frame->spriteMax.z = z;
                    seireiKingDraw2Frame->cornerC.z = z;
                    seireiKingDraw2Frame->spriteMin.z = z;
                    seireiKingDraw2Frame->cornerB.z = z;
                }
                intRect->x = 0;
                intRect->y = 0;
                intRect->w = 128;
                intRect->h = 128;
                int texture2 = CTextureManager_GetTexture2(TexManager, 0x1ddbf60 /* "beem" */, -1);
                set3DSprite2(0, texture2, intRect, intVector4, intVector43, intVector44, intVector42, fptoui(self->glowAlpha));
            }
        }
        MGSetGsALPHA(0);
        MGSetGsZBUF(0);
    }

    // CScript::Load(const char *): it calls LoadFile.
    DC_OVERLAY_FUNCTION(title, 0x1dabd80, "Load__7CScriptFPCc", int, CScript_Load, (Pointer<CScript> self, int a1))
    {
        self->text = int(AddressOf(self, gap5EC[20]).address);
        int loadFile = LoadFile(a1, self->text, AddressOf(self, scriptSize));
        if (!loadFile)
            return loadFile;
        self->waitTime = 0.0f;
        self->message = 0;
        self->messageAutoFrames = 40;
        self->textPos = 0;
        self->step = -1;
        self->word04 = -1;
        self->fadeRequest = 0;
        self->cue = 0;
        self->halted = 0;
        self->act = 0;
        self->dataLoad = -1;
        self->waiting = 0;
        self->clearIndex = 0;
        self->beamPoint = 0;
        self->byte2C = 0;
        self->seArg = 0;
        self->sePlay = 0;
        self->seStop = 0;
        self->musicFadeOut = 0;
        for (int i = 0; turn(i < 128); i++)
            self->args[i] = 0.0f;
        for (int i = 0; turn(i < 23); i++)
        {
            self->actors[i].on = 1;
            self->actors[i].motion = 0;
            self->actors[i].nextMotion = -1;
            self->actors[i].dancerPart = 0;
            self->actors[i].onDancer = 0;
            self->actors[i].eyeCell = 0;
            self->actors[i].eyeTime = 0.0f;
            self->actors[i].mouthCell = 0;
            self->actors[i].talkTime = 0.0f;
            self->actors[i].talking = 0;
            self->actors[i].loadPack = -1;
            self->actors[i].loadState = -1;
            self->actors[i].motionSpeed = 0.05f;
        }
        return loadFile;
    }

    // CScript::Step(): it calls CScript::SkipSpace, memcmp, CScript::CheckScript, exit.
    DC_OVERLAY_FUNCTION(title, 0x1dabee0, "Step__7CScriptFv", void, CScript_Step, (Pointer<CScript> self))
    {
        if (self->halted)
            return;
        if (self->waiting)
            self->waitTime = 1.0f + self->motionSpeed;
        Float waitTime = self->waitTime;
        if (waitTime >= 1.0f)
        {
            self->waitTime = waitTime - self->motionSpeed;
            return;
        }
        int n = 0;
        self->textPos = CScript_SkipSpace(self, self->text, self->textPos);
        do
        {
            int n2 = 1;
            for (int i = 0; turn(i < 26); i++)
            {
                if (!memcmp(self->text + self->textPos, Command_7[i].name, Command_7[i].nameLength))
                {
                    n2 = 0;
                    self->textPos = CScript_SkipSpace(self, self->text, self->textPos + Command_7[i].nameLength);
                    self->textPos = CScript_CheckScript(self, self->text, self->textPos, Command_7 + i, i);
                    if (self->textPos != 0xffffffff && uint32_t(i - 23) < 3)
                        n = 1;
                    break;
                }
            }
            if (n2)
                game_exit2(-1);
            if (n)
                return;
        } while (turn(true));
    }

    // CScript::CheckScript(char *, int, CSCRIPT_COMMAND *, int): it calls CScript::CheckArg, fptosi.
    DC_OVERLAY_FUNCTION(title, 0x1dac110, "CheckScript__7CScriptFPciP15CSCRIPT_COMMANDi", int, CScript_CheckScript, (Pointer<CScript> self, int a1, int a2, Pointer<ScriptCommand> a3, int a4))
    {
        int arg = a2;
        if (a3->argCount)
            arg = CScript_CheckArg(self, a1, a2, a3);
        if (uint32_t(a4) >= 26)
            return arg;
        jumpTable();
        switch (a4)
        {
        case 0:
        {
            int fptosi2 = fptosi(self->args[1]);
            self->actors[fptosi(self->args[0])].motion = fptosi2;
            int fptosi3 = fptosi(self->args[2]);
            self->actors[fptosi(self->args[0])].nextMotion = fptosi3;
            return arg;
        }
        case 1:
        {
            int fptosi2 = fptosi(self->args[1]);
            self->actors[fptosi(self->args[0])].motion = fptosi2;
            self->actors[fptosi(self->args[0])].nextMotion = -1;
            return arg;
        }
        case 2:
        {
            int fptosi2 = fptosi(self->args[1]);
            self->actors[fptosi(self->args[0])].dancerPart = fptosi2;
            self->actors[fptosi(self->args[0])].onDancer = 1;
            return arg;
        }
        case 3:
            self->actors[fptosi(self->args[0])].talking = 1;
            self->message = fptosi(self->args[1]);
            self->messageTime = self->args[2];
            self->actors[fptosi(self->args[0])].talkTime = self->args[2];
            self->messageX = fptosi(self->args[3]);
            self->messageY = fptosi(self->args[4]);
            self->word4FC = fptosi(self->args[0]);
            self->pointerX = fptosi(self->args[5]);
            self->pointerY = fptosi(self->args[6]);
            return arg;
        case 4:
        {
            int fptosi2 = int8_t(fptosi(self->args[1]));
            self->actors[fptosi(self->args[0])].eyeCell = fptosi2;
            self->actors[fptosi(self->args[0])].eyeTime = self->args[2];
            return arg;
        }
        case 5:
        {
            int fptosi2 = int8_t(fptosi(self->args[1]));
            self->actors[fptosi(self->args[0])].mouthCell = fptosi2;
            self->actors[fptosi(self->args[0])].talkTime = self->args[2];
            return arg;
        }
        case 6:
            if (1.0f == self->args[1])
            {
                self->actors[fptosi(self->args[0])].on = 1;
                return arg;
            }
            self->actors[fptosi(self->args[0])].on = 0;
            return arg;
        case 7:
            self->actors[fptosi(self->args[0])].motionSpeed = self->args[1];
            return arg;
        case 8:
            self->word04 = self->step;
            self->step = fptosi(self->args[0]);
            self->motionStart = fptosi(self->args[1]);
            self->motionEnd = fptosi(self->args[2]);
            self->motionSpeed = self->args[3];
            self->motionReading = 1;
            return arg;
        case 9:
            self->seKind = fptosi(self->args[0]);
            self->seArg = fptosi(self->args[1]);
            self->sePlay = fptosi(self->args[2]);
            self->seStop = 1;
            return arg;
        case 10:
            self->seKind = fptosi(self->args[0]);
            self->seArg = fptosi(self->args[1]);
            self->sePlay = fptosi(self->args[2]);
            self->fadeArg = fptosi(self->args[3]);
            return arg;
        case 11:
            self->seKind = fptosi(self->args[0]);
            self->fadeArg = fptosi(self->args[1]);
            self->musicFadeOut = fptosi(self->args[2]);
            return arg;
        case 12:
            if (0.0f == self->args[0])
                self->fadeRequest = 1;
            else
                self->fadeRequest = 3;
            self->fadeTime = self->args[1];
            return arg;
        case 13:
            if (0.0f == self->args[0])
                self->fadeRequest = 2;
            else
                self->fadeRequest = 4;
            self->fadeTime = self->args[1];
            return arg;
        case 14:
            self->message = fptosi(self->args[0]);
            self->messageTime = self->args[1];
            self->messageX = fptosi(self->args[2]);
            self->messageY = fptosi(self->args[3]);
            self->word4FC = -1;
            self->pointerX = fptosi(self->args[4]);
            self->pointerY = fptosi(self->args[5]);
            return arg;
        case 15:
            self->messageAutoFrames = fptosi(self->args[0]);
            return arg;
        case 16:
            self->message = 0;
            return arg;
        case 17:
        {
            int fptosi2 = fptosi(self->args[0]);
            self->actors[fptosi(self->args[1])].loadPack = fptosi2;
            self->actors[fptosi(self->args[1])].loadState = 0;
            return arg;
        }
        case 18:
            self->cue = int8_t(fptosi(self->args[0]));
            return arg;
        case 19:
            self->clearIndex++;
            if (self->clearIndex >= 3)
                self->clearIndex = 0;
            self->bombPos[self->clearIndex].x = self->args[0];
            self->bombPos[self->clearIndex].y = self->args[1];
            self->bombPos[self->clearIndex].z = self->args[2];
            self->bombArg[self->clearIndex] = self->args[3];
            self->clearPending = 1;
            return arg;
        case 20:
            self->beamPoint++;
            if (self->beamPoint >= 3)
                self->beamPoint = 0;
            if (-1.0f == self->args[0])
                self->byte565 = 1;
            else
            {
                self->byte565 = 0;
                self->beamBody[self->beamPoint].x = self->args[0];
                self->beamBody[self->beamPoint].y = self->args[1];
                self->beamBody[self->beamPoint].z = self->args[2];
                self->beamTarget[self->beamPoint].x = self->args[3];
                self->beamTarget[self->beamPoint].y = self->args[4];
                self->beamTarget[self->beamPoint].z = self->args[5];
            }
            self->beamOn = 1;
            return arg;
        case 21:
            self->dataLoad = fptosi(self->args[0]);
            return arg;
        case 22:
            self->act = fptosi(self->args[0]);
            self->initAct = fptosi(self->args[0]);
            return arg;
        case 23:
            self->halted = 1;
            return arg;
        case 24:
            self->waiting = fptosi(1.0f + self->args[0]);
            return arg;
        default:
            self->waitTime = self->args[0] - 1.0f;
            return arg;
        }
    }

    // CScript::CheckArg(char *, int, CSCRIPT_COMMAND *): it calls CScript::SkipSpace, memcmp, atof, dptofp.
    DC_OVERLAY_FUNCTION(title, 0x1dacc50, "CheckArg__7CScriptFPciP15CSCRIPT_COMMAND", int, CScript_CheckArg, (Pointer<CScript> self, int a1, int a2, Pointer<ScriptCommand> a3))
    {
        int skipSpace2 = a2;
        for (int i = 0; turn(i < a3->argCount); i++)
        {
            int n = *Pointer<uint32_t>(i * 4 + a3.address + 12);
            if (n != 2)
            {
                if (n == 1)
                {
                    if (int8_t(*Pointer<uint8_t>(a1 + skipSpace2)) != 44)
                        return -1;
                    int skipSpace3 = CScript_SkipSpace(self, a1, skipSpace2 + 1);
                    int i2 = skipSpace3;
                    int n2 = a1 + skipSpace3;
                    if (!memcmp(n2, 0x1ddbf28 /* "ON" */, 2))
                    {
                        self->args[i] = 1.0f;
                        i2 += 2;
                    }
                    else if (!memcmp(n2, 0x1ddbf30 /* "OFF" */, 3))
                    {
                        self->args[i] = 0.0f;
                        i2 += 3;
                    }
                    else
                    {
                        int n3 = 0;
                        int n4 = int8_t(*Pointer<uint8_t>(n2));
                        if (n4 == 45)
                            n3 = 1;
                        if (n4 >= 48 && n4 < 58)
                            n3 = 1;
                        if (!n3)
                            return -1;
                        self->args[i] = dptofp(atof(n2));
                        int i3;
                        for (i3 = 0; turn(i3 < 32); i3++)
                        {
                            int n5 = 0;
                            if (int8_t(*Pointer<uint8_t>(a1 + i2)) == 45)
                            {
                                i2++;
                                n5 = 1;
                            }
                            int n6 = int8_t(*Pointer<uint8_t>(a1 + i2));
                            if (n6 >= 48 && n6 < 58)
                            {
                                i2++;
                                n5 = 1;
                            }
                            if (int8_t(*Pointer<uint8_t>(a1 + i2)) == 46)
                            {
                                i2++;
                                n5 = 1;
                            }
                            if (!n5)
                                break;
                        }
                        if (i3 == 32)
                            return -1;
                    }
                    skipSpace2 = CScript_SkipSpace(self, a1, i2);
                }
            }
            else
            {
                int n2 = a1 + skipSpace2;
                if (!memcmp(n2, 0x1ddbf28 /* "ON" */, 2))
                {
                    self->args[i] = 1.0f;
                    skipSpace2 += 2;
                }
                else if (!memcmp(n2, 0x1ddbf30 /* "OFF" */, 3))
                {
                    self->args[i] = 0.0f;
                    skipSpace2 += 3;
                }
                else
                {
                    int n3 = 0;
                    int n4 = int8_t(*Pointer<uint8_t>(n2));
                    if (n4 == 45)
                        n3 = 1;
                    if (n4 >= 48 && n4 < 58)
                        n3 = 1;
                    if (!n3)
                        return -1;
                    self->args[i] = dptofp(atof(n2));
                    int i2;
                    for (i2 = 0; turn(i2 < 32); i2++)
                    {
                        int n5 = 0;
                        if (int8_t(*Pointer<uint8_t>(a1 + skipSpace2)) == 45)
                        {
                            skipSpace2++;
                            n5 = 1;
                        }
                        int n6 = int8_t(*Pointer<uint8_t>(a1 + skipSpace2));
                        if (n6 >= 48 && n6 < 58)
                        {
                            skipSpace2++;
                            n5 = 1;
                        }
                        if (int8_t(*Pointer<uint8_t>(a1 + skipSpace2)) == 46)
                        {
                            skipSpace2++;
                            n5 = 1;
                        }
                        if (!n5)
                            break;
                    }
                    if (i2 == 32)
                        return -1;
                }
                skipSpace2 = CScript_SkipSpace(self, a1, skipSpace2);
            }
        }
        return skipSpace2;
    }

    // CScript::SkipSpace(char *, int): it calls memcmp.
    DC_OVERLAY_FUNCTION(title, 0x1dad090, "SkipSpace__7CScriptFPci", int, CScript_SkipSpace, (Pointer<CScript> self, int a1, int a2))
    {
        int i = a2;
        for (;;)
        {
            int scriptSize = self->scriptSize;
            if (i >= scriptSize)
                return scriptSize;
            loopTurned();
            int n = 1;
            if (!memcmp(a1 + i, 0x1ddbf38, 2))
            {
                i++;
                n = 0;
            }
            int n2 = int8_t(*Pointer<uint8_t>(a1 + i));
            if (n2 == 32)
                n = 0;
            if (n2 == 9)
                n = 0;
            if (n2 == 10)
            {
                i++;
                n = 0;
            }
            if (int8_t(*Pointer<uint8_t>(a1 + i)) == 13)
            {
                i++;
                n = 0;
            }
            if (!memcmp(a1 + i, 0x1ddbf40, 2))
            {
                for (;;)
                {
                    int n3 = int8_t(*Pointer<uint8_t>(a1 + i));
                    if (n3 == 10 || n3 == 13)
                        break;
                    loopTurned();
                    i++;
                }
                i++;
                n = 0;
            }
            if (n)
                return i;
            i++;
        }
    }

    // CDispFade::FadeOutStart(float, int): a leaf (no calls).
    DC_OVERLAY_FUNCTION(title, 0x1dad1e0, "FadeOutStart__9CDispFadeFfi", void, CDispFade_FadeOutStart, (Pointer<CDispFade> self, Float a1, int a2))
    {
        self->speed = a1;
        self->mode = 1;
        self->white = a2;
    }

    // CDispFade::FadeInStart(float, int): a leaf (no calls).
    DC_OVERLAY_FUNCTION(title, 0x1dad200, "FadeInStart__9CDispFadeFfi", void, CDispFade_FadeInStart, (Pointer<CDispFade> self, Float a1, int a2))
    {
        self->speed = a1;
        self->mode = 2;
        self->white = a2;
    }

    // CDispFade::FadeInit(float): a leaf (no calls).
    DC_OVERLAY_FUNCTION(title, 0x1dad220, "FadeInit__9CDispFadeFf", void, CDispFade_FadeInit, (Pointer<CDispFade> self, Float a1))
    {
        self->rate = a1;
        self->mode = -1;
        self->white = 0;
    }

    // CDispFade::GetRate(): a leaf (no calls).
    DC_OVERLAY_FUNCTION(title, 0x1dad240, "GetRate__9CDispFadeFv", Float, CDispFade_GetRate, (Pointer<CDispFade> self))
    {
        return self->rate;
    }

    // CDispFade::FadeOut(sceVif1Packet *): it calls fptoui, MGFillBox.
    DC_OVERLAY_FUNCTION(title, 0x1dad250, "FadeOut__9CDispFadeFP13sceVif1Packet", void, CDispFade_FadeOut, (Pointer<CDispFade> self, int a1))
    {
        Frame<0x60> frame;
        Pointer<IntRect> intRect(frame + 0x40);
        Pointer<IntRect> intRect2(frame + 0x50);
        if (self->mode != 1)
            return;
        if (0.0f == self->rate && 0.0f == self->speed)
            return;
        Float f2 = self->rate + self->speed;
        self->rate = f2;
        if (f2 > 128.0f)
            self->rate = 128.0f;
        for (int i = 0; turn(i < 640); i += 64)
        {
            if (self->white)
            {
                for (int i2 = 0; turn(i2 < 224); i2 += 32)
                {
                    intRect->x = i << 4;
                    intRect->y = i2 << 4;
                    intRect->w = 1024;
                    intRect->h = 512;
                    MGFillBox(intRect, 255, 255, 255, fptoui(self->rate));
                }
            }
            else
            {
                for (int i2 = 0; turn(i2 < 224); i2 += 32)
                {
                    intRect2->x = i << 4;
                    intRect2->y = i2 << 4;
                    intRect2->w = 1024;
                    intRect2->h = 512;
                    MGFillBox(intRect2, 0, 0, 0, fptoui(self->rate));
                }
            }
        }
        if (self->rate >= 128.0f)
        {
            self->rate = 128.0f;
            self->speed = 0.0f;
        }
    }

    // CDispFade::FadeIn(sceVif1Packet *): it calls fptoui, MGFillBox.
    DC_OVERLAY_FUNCTION(title, 0x1dad430, "FadeIn__9CDispFadeFP13sceVif1Packet", void, CDispFade_FadeIn, (Pointer<CDispFade> self, int a1))
    {
        Frame<0x60> frame;
        Pointer<IntRect> intRect(frame + 0x40);
        Pointer<IntRect> intRect2(frame + 0x50);
        if (self->mode != 2)
            return;
        if (0.0f == self->rate && 0.0f == self->speed)
            return;
        Float f2 = self->rate - self->speed;
        self->rate = f2;
        if (f2 < 0.0f)
            self->rate = 0.0f;
        for (int i = 0; turn(i < 640); i += 64)
        {
            if (self->white)
            {
                for (int i2 = 0; turn(i2 < 224); i2 += 32)
                {
                    intRect->x = i << 4;
                    intRect->y = i2 << 4;
                    intRect->w = 1024;
                    intRect->h = 512;
                    MGFillBox(intRect, 255, 255, 255, fptoui(self->rate));
                }
            }
            else
            {
                for (int i2 = 0; turn(i2 < 224); i2 += 32)
                {
                    intRect2->x = i << 4;
                    intRect2->y = i2 << 4;
                    intRect2->w = 1024;
                    intRect2->h = 512;
                    MGFillBox(intRect2, 0, 0, 0, fptoui(self->rate));
                }
            }
        }
        if (self->rate <= 0.0f)
        {
            self->rate = 0.0f;
            self->speed = 0.0f;
            self->mode = -1;
        }
    }

    // CBombEffect::Draw(CCamera *, int): it calls CCamera::GetPos, MGSetGsALPHA, MGSetGsZBUF, sceVu0Normalize,
    // MGRotTransPers3DSprite, CTextureManager::GetTexture, fptoui, set3DSprite.
    DC_OVERLAY_FUNCTION(title, 0x1dad610, "Draw__11CBombEffectFP7CCamerai", void, CBombEffect_Draw, (Pointer<CBombEffect> self, int a1, int a2))
    {
        Frame<0x140> frame;
        Pointer<FVector> vector(frame + 0xa0);
        Pointer<FVector> vector2(frame + 0xb0);
        Pointer<FVector> vector3(frame + 0xc0);
        Pointer<IntVector> intVector(frame + 0xd0);
        Pointer<IntVector> intVector2(frame + 0xe0);
        Pointer<IntVector> intVector3(frame + 0xf0);
        Pointer<IntVector> intVector4(frame + 0x100);
        Pointer<IntRect> intRect(frame + 0x110);
        Pointer<IntRect> intRect2(frame + 0x120);
        Pointer<GsAlphaFields> gsAlphaFields(frame + 0x130);
        Pointer<GsZbufFields> gsZbufFields(frame + 0x138);
        CCamera_GetPos(a1, vector);
        Pointer<GsAlphaReg>(gsAlphaFields.address)->value = *mgAlpha;
        gsAlphaFields->blend &= -4;
        gsAlphaFields->blend = (gsAlphaFields->blend & -13) | 8;
        gsAlphaFields->blend &= -49;
        gsAlphaFields->blend = (gsAlphaFields->blend & -193) | 64;
        MGSetGsALPHA(gsAlphaFields);
        Pointer<GsZbufReg>(gsZbufFields.address)->value = *mgZBuffer;
        gsZbufFields->mask = (gsZbufFields->mask & -2) | 1;
        MGSetGsZBUF(gsZbufFields);
        int i = 0;
        for (;;)
        {
            if (i >= 8)
            {
                MGSetGsALPHA(0);
                MGSetGsZBUF(0);
                return;
            }
            loopTurned();
            if (self->active[i] == 1 && self->timer[i] >= 0)
            {
                vector2->x = vector->x - self->pos[i].x;
                vector2->y = 0.0f;
                vector2->z = vector->z - self->pos[i].z;
                sceVu0Normalize(vector2.address, vector2.address);
                Float f2 = 7.0f * Float(i);
                vector2->x *= f2 + Float(self->phase[i]);
                vector2->z *= f2 + Float(self->phase[i]);
                vector3->x = vector2->x + self->pos[i].x;
                vector3->y = vector2->y + self->pos[i].y;
                vector3->z = vector2->z + self->pos[i].z;
                vector3->w = 1.0f;
                Float size = self->size[i];
                if (MGRotTransPers3DSprite(intVector, intVector2, vector3, size, size / 2.0f, 0) == 1)
                {
                    intVector3->x = intVector2->x;
                    intVector3->y = intVector->y;
                    intVector3->z = intVector->z;
                    Pointer<IntVector4>(intVector3.address)->w = Pointer<IntVector4>(intVector.address)->w;
                    intVector4->x = intVector->x;
                    intVector4->y = intVector2->y;
                    intVector4->z = intVector2->z;
                    Pointer<IntVector4>(intVector4.address)->w = Pointer<IntVector4>(intVector2.address)->w;
                    if (i < 5)
                    {
                        if (!a2)
                        {
                            intRect->x = 0;
                            intRect->y = 0;
                            intRect->w = 128;
                            intRect->h = 128;
                            int texture2 = CTextureManager_GetTexture2(TexManager, 0x1ddbf48 /* "bakuha1" */, -1);
                            set3DSprite2(0, texture2, intRect, intVector, intVector3, intVector4, intVector2, fptoui(self->alpha[i]));
                        }
                    }
                    else
                    {
                        intRect2->x = 0;
                        intRect2->y = 0;
                        intRect2->w = 128;
                        intRect2->h = 128;
                        int texture2 = CTextureManager_GetTexture2(TexManager, 0x1ddbf50 /* "sunakemuri" */, -1);
                        set3DSprite2(0, texture2, intRect2, intVector, intVector3, intVector4, intVector2, fptoui(self->alpha[i]));
                    }
                }
            }
            i++;
        }
    }

    // CMajinBeem::Draw(CCamera *): it calls CCamera::GetPos, MGSetGsALPHA, MGSetGsZBUF, MGRotTransPers3DSprite,
    // CTextureManager::GetTexture, fptoui, set3DSprite.
    DC_OVERLAY_FUNCTION(title, 0x1dadd50, "Draw__10CMajinBeemFP7CCamera", void, CMajinBeem_Draw, (Pointer<CMajinBeem> self, int a1))
    {
        Frame<0xd0> frame;
        Pointer<FVector> vector(frame + 0x60);
        Pointer<IntVector> intVector(frame + 0x70);
        Pointer<IntVector> intVector2(frame + 0x80);
        Pointer<IntVector> intVector3(frame + 0x90);
        Pointer<IntVector> intVector4(frame + 0xa0);
        Pointer<IntRect> intRect(frame + 0xb0);
        Pointer<GsAlphaFields> gsAlphaFields(frame + 0xc0);
        Pointer<GsZbufFields> gsZbufFields(frame + 0xc8);
        CCamera_GetPos(a1, frame + 0x50);
        Pointer<GsAlphaReg>(gsAlphaFields.address)->value = *mgAlpha;
        gsAlphaFields->blend &= -4;
        gsAlphaFields->blend = (gsAlphaFields->blend & -13) | 8;
        gsAlphaFields->blend &= -49;
        gsAlphaFields->blend = (gsAlphaFields->blend & -193) | 64;
        MGSetGsALPHA(gsAlphaFields);
        Pointer<GsZbufReg>(gsZbufFields.address)->value = *mgZBuffer;
        gsZbufFields->mask = (gsZbufFields->mask & -2) | 1;
        MGSetGsZBUF(gsZbufFields);
        int i = 0;
        for (;;)
        {
            if (i >= 59)
            {
                MGSetGsALPHA(0);
                MGSetGsZBUF(0);
                return;
            }
            loopTurned();
            if (self->active == 1 && self->ages[i] >= 0)
            {
                vector->x = self->points[i].x;
                vector->y = self->points[i].y;
                vector->z = self->points[i].z;
                vector->w = 1.0f;
                Float sizes = self->sizes[i];
                if (MGRotTransPers3DSprite(intVector, intVector2, vector, sizes, sizes / 2.0f, 0) == 1)
                {
                    intVector3->x = intVector2->x;
                    intVector3->y = intVector->y;
                    intVector3->z = intVector->z;
                    Pointer<IntVector4>(intVector3.address)->w = Pointer<IntVector4>(intVector.address)->w;
                    intVector4->x = intVector->x;
                    intVector4->y = intVector2->y;
                    intVector4->z = intVector2->z;
                    Pointer<IntVector4>(intVector4.address)->w = Pointer<IntVector4>(intVector2.address)->w;
                    intRect->x = 0;
                    intRect->y = 0;
                    intRect->w = 128;
                    intRect->h = 128;
                    int texture2 = CTextureManager_GetTexture2(TexManager, 0x1ddbf60 /* "beem" */, -1);
                    set3DSprite2(0, texture2, intRect, intVector, intVector3, intVector4, intVector2, fptoui(self->alphas[i]));
                }
            }
            i++;
        }
    }

    // CMajinBeem::Step(): it calls atan2f, sceVu0CopyVector, fptodp, cos, dpmul, dptofp, sin.
    DC_OVERLAY_FUNCTION(title, 0x1dae340, "Step__10CMajinBeemFv", void, CMajinBeem_Step, (Pointer<CMajinBeem> self))
    {
        int phase = self->phase;
        if (phase != 1)
        {
            if (phase)
                return;
            self->angleY = atan2f(self->targetX - self->points[0].x, self->targetY - self->points[0].y);
            self->angleXZ = atan2f(self->targetX - self->points[0].x, self->targetZ - self->points[0].z);
            self->phase++;
            return;
        }
        for (int i = 0; turn(i < 3); i++)
        {
            for (int i2 = 0; turn(i2 < 58); i2++)
            {
                sceVu0CopyVector(int(AddressOf(self, points[58 - i2]).address), int(AddressOf(self, points[57 - i2]).address));
                self->ages[i2]++;
            }
            uint64_t cos2 = cos(fptodp(self->angleY));
            Float dptofp2 = dptofp(dpmul(fptodp(self->speed / 3.0f), cos2));
            self->points[0].y += dptofp2;
            uint64_t sin2 = sin(fptodp(self->angleXZ));
            Float dptofp3 = dptofp(dpmul(fptodp(self->speed / 3.0f), sin2));
            self->points[0].x += dptofp3;
            uint64_t cos3 = cos(fptodp(self->angleXZ));
            Float dptofp4 = dptofp(dpmul(fptodp(self->speed / 3.0f), cos3));
            self->points[0].z += dptofp4;
        }
        if (self->ages[58] < 200)
            return;
        self->active = 0;
    }

    // CSeireiKing::Step(): it calls sceVu0CopyVector.
    DC_OVERLAY_FUNCTION(title, 0x1daf130, "Step__11CSeireiKingFv", void, CSeireiKing_Step, (Pointer<CSeireiKing> self))
    {
        for (int i = 0; turn(i < 18); i++)
        {
            sceVu0CopyVector(int(AddressOf(self, trail[18 - i]).address), int(AddressOf(self, trail[17 - i]).address));
            self->ages[i]++;
        }
    }

    // SceneChange(): it calls OpB_LoadDataBG, OpB_LoadDataBG2, OpC_LoadDataBG, OpC_LoadDataBG2, OpC_LoadDataBG3,
    // OpC_LoadDataBG4, OpC_LoadDataBG5, OpD_LoadDataBG and others.
    DC_OVERLAY_FUNCTION(title, 0x1dafaa0, "SceneChange__Fv", void, SceneChange, ())
    {
        int dataLoad = opScript().dataLoad;
        if (uint32_t(dataLoad) < 10)
        {
            jumpTable();
            switch (dataLoad)
            {
            case 0:
                break;
            case 1:
                OpB_LoadDataBG();
                break;
            case 2:
                OpB_LoadDataBG2();
                break;
            case 3:
                OpC_LoadDataBG();
                break;
            case 4:
                OpC_LoadDataBG2();
                break;
            case 5:
                OpC_LoadDataBG3();
                break;
            case 6:
                OpC_LoadDataBG4();
                break;
            case 7:
                OpC_LoadDataBG5();
                break;
            case 8:
                OpD_LoadDataBG();
                break;
            default:
                OpD_LoadDataBG2();
                break;
            }
        }
        int initAct = opScript().initAct;
        if (uint32_t(initAct) >= 10)
            return;
        jumpTable();
        switch (initAct)
        {
        case 0:
            return;
        case 1:
            SoundStop();
            OpB_InitProcess();
            return;
        case 2:
            OpB_InitProcess2();
            return;
        case 3:
            SoundStop();
            OpC_InitProcess();
            return;
        case 4:
            OpC_InitProcess2();
            return;
        case 5:
            SoundStop();
            OpC_InitProcess3();
            return;
        case 6:
            OpC_InitProcess4();
            return;
        case 7:
            OpC_InitProcess5();
            return;
        case 8:
            SoundStop();
            OpD_InitProcess();
            return;
        default:
            SoundStop();
            OpD_InitProcess2();
            return;
        }
    }
    DC_OVERLAY_WAITS(title, 0x1dafaa0);

    // SoundProcess(): it calls OpPlayVolSE, CSound::SE_Stop, CSound::Fade, OpA_SoundProcess, OpB_SoundProcess,
    // OpC_SoundProcess, OpD_SoundProcess.
    DC_OVERLAY_FUNCTION(title, 0x1db0450, "SoundProcess__Fv", void, SoundProcess, ())
    {
        if (!opScript().seStop)
        {
            int sePlay = opScript().sePlay;
            if (sePlay)
            {
                int seKind = opScript().seKind;
                if (seKind != 1)
                {
                    if (!seKind)
                        OpPlayVolSE(14, opScript().seArg, sePlay, 1.0f);
                }
                else
                    OpPlayVolSE(12, opScript().seArg, sePlay, 1.0f);
                opScript().sePlay = 0;
            }
        }
        else
        {
            int seKind = opScript().seKind;
            if (seKind != 1)
            {
                if (!seKind)
                    CSound_SE_Stop(CSnd, 14, opScript().seArg, opScript().sePlay, 0);
            }
            else
                CSound_SE_Stop(CSnd, 12, opScript().seArg, opScript().sePlay, 0);
            opScript().seStop = 0;
        }
        int musicFadeOut = opScript().musicFadeOut;
        if (musicFadeOut)
        {
            if (opScript().seKind == 0xffffffff)
            {
                CSound_Fade(CSnd, 0, Float(musicFadeOut) / 2.0f, opScript().fadeArg);
                CSound_Fade(CSnd, 1, Float(opScript().musicFadeOut), opScript().fadeArg);
                CSound_Fade(CSnd, 2, Float(opScript().musicFadeOut), opScript().fadeArg);
                CSound_Fade(CSnd, 15, Float(opScript().musicFadeOut), opScript().fadeArg);
                CSound_Fade(CSnd, 14, Float(opScript().musicFadeOut), opScript().fadeArg);
                CSound_Fade(CSnd, 13, Float(opScript().musicFadeOut), opScript().fadeArg);
                CSound_Fade(CSnd, 12, Float(opScript().musicFadeOut), opScript().fadeArg);
            }
            opScript().musicFadeOut = 0;
        }
        int act = opScript().act;
        if (uint32_t(act) >= 10)
            return;
        jumpTable();
        switch (act)
        {
        case 0:
            OpA_SoundProcess();
            return;
        case 1:
            OpB_SoundProcess();
            return;
        case 2:
            OpB_SoundProcess();
            return;
        case 3:
            OpC_SoundProcess();
            return;
        case 4:
            OpC_SoundProcess();
            return;
        case 5:
            OpC_SoundProcess();
            return;
        case 6:
            OpC_SoundProcess();
            return;
        case 7:
            OpC_SoundProcess();
            return;
        case 8:
            OpD_SoundProcess();
            return;
        default:
            OpD_SoundProcess();
            return;
        }
    }

    // OpPlayVolPanSE(float *, float, float, int, int, int): it calls SndGetVolPan, fptosi, CSound::GetSeNo,
    // CSound::GetSeInfTbl, CSound::SE_Play.
    DC_OVERLAY_FUNCTION(title, 0x1db0f40, "OpPlayVolPanSE__FPfffiii", int, OpPlayVolPanSE, (int a0, Float a1, Float a2, int a3, int a4, int a5))
    {
        Frame<0x70> frame;
        Pointer<OpPlayVolPanSEFrame> opPlayVolPanSEFrame(frame + 0x0);
        SndGetVolPan(frame + 0x68, frame + 0x6c, a0, a1, a2);
        if (opPlayVolPanSEFrame->pan < -1.0f)
            opPlayVolPanSEFrame->pan = -1.0f;
        if (opPlayVolPanSEFrame->pan > 1.0f)
            opPlayVolPanSEFrame->pan = 1.0f;
        int n = fptosi(63.0f * opPlayVolPanSEFrame->pan) + 64;
        int seNo = CSound_GetSeNo(CSnd, a4, a5);
        int seInfTbl2 = CSound_GetSeInfTbl(CSnd);
        int fptosi2 = fptosi(Float(int16_t(*Pointer<uint16_t>(seNo * 4 + seInfTbl2 + 2))) * opPlayVolPanSEFrame->volume);
        if (fptosi2 < 0)
            fptosi2 = 0;
        if (fptosi2 >= 128)
            fptosi2 = 127;
        return CSound_SE_Play4(CSnd, a3, a4, a5, n, 127, fptosi2, 0);
    }

    // OpGetVolSQ(int): it calls CSound::GetMidiState.
    DC_OVERLAY_FUNCTION(title, 0x1db12f0, "OpGetVolSQ__Fi", int, OpGetVolSQ, (int a0))
    {
        if (a0 == 1)
        {
            Pointer<MidiState> midiState2(CSound_GetMidiState(CSnd));
            return *Pointer<uint32_t>(midiState2->bankAEe[0] + 12);
        }
        if (a0)
            return 0;
        Pointer<MidiState> midiState2(CSound_GetMidiState(CSnd));
        return *Pointer<uint32_t>(midiState2->bankAEe[0] + 12);
    }

    // skipSpace(char *, int): it calls memcmp.
    DC_OVERLAY_FUNCTION(title, 0x1db4830, "skipSpace__FPci", int, skipSpace_title, (int a0, int a1))
    {
        int i = a1;
        for (;;)
        {
            int n = *teigiFileSize_2;
            if (i >= n)
                return n;
            loopTurned();
            int n2 = 0;
            if (!memcmp(a0 + i, 0x1ddd9f0, 2))
            {
                i++;
                n2 = 1;
            }
            int n3 = int8_t(*Pointer<uint8_t>(a0 + i));
            if (n3 == 32)
                n2 = 1;
            if (n3 == 9)
                n2 = 1;
            if (!n3)
            {
                i++;
                n2 = 1;
            }
            if (!memcmp(a0 + i, 0x1ddd9f8, 2))
            {
                while (turn(*Pointer<uint8_t>(a0 + i)))
                    i++;
                i++;
                n2 = 1;
            }
            if (!n2)
                return i;
            i++;
        }
    }

    // InitDancerPos(): it calls CCharacter::SetPosition, CCharacter::SetRotation.
    DC_OVERLAY_FUNCTION(title, 0x1db58a0, "InitDancerPos__Fv", int, InitDancerPos, ())
    {
        Frame<0x240> frame;
        Pointer<InitDancerPosFrame> initDancerPosFrame(frame + 0x0);
        int i = 0x1dd6410;
        int i2 = frame + 0x10;
        int i3 = 35;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            i += 16;
            i3--;
            *Pointer<Quad>(i2) = quad;
            i2 += 16;
        } while (turn(i3 > 0));
        int i4 = 0;
        for (;;)
        {
            if (i4 >= 35)
            {
                CCharacter_SetPosition3(AddressOf(UraEventMan, events[41].frame), 0.0f, 0.0f, 250.0f);
                CCharacter_SetRotation3(AddressOf(UraEventMan, events[41].frame), 0.0f, 3.1415927f, 0.0f);
                return 0x1df0000;
            }
            loopTurned();
            DancerPos[i4].x = 10.0f * initDancerPosFrame->places[i4].x;
            DancerPos[i4].y = 10.0f * initDancerPosFrame->places[i4].y;
            DancerPos[i4].z = 10.0f + 10.0f * initDancerPosFrame->places[i4].z;
            DancerRot[i4].x = 0.0f;
            DancerRot[i4].y = 3.1415927f;
            DancerRot[i4].x = 0.0f;
            i4++;
        }
    }

    // DancerShadow(): it calls CFrame::SearchFrame, CFrame::GetLWMatrix, DrawShadow.
    DC_OVERLAY_FUNCTION(title, 0x1db7820, "DancerShadow__Fv", void, DancerShadow, ())
    {
        Frame<0x80> frame;
        CFrame_GetLWMatrix(CFrame_SearchFrame(opChara(g_machine.ram, 7).rootFrame, 0x1dddf20 /* "r_foot" */), frame + 0x40);
        DrawShadow(asFloat(*Pointer<uint32_t>(frame + 0x70)), asFloat(*Pointer<uint32_t>(frame + 0x74)), asFloat(*Pointer<uint32_t>(frame + 0x78)));
        CFrame_GetLWMatrix(CFrame_SearchFrame(opChara(g_machine.ram, 7).rootFrame, 0x1dddf28 /* "l_foot" */), frame + 0x40);
        DrawShadow(asFloat(*Pointer<uint32_t>(frame + 0x70)), asFloat(*Pointer<uint32_t>(frame + 0x74)), asFloat(*Pointer<uint32_t>(frame + 0x78)));
    }

    // ShogunShadow(): it calls CTextureManager::ReloadTexture, CFrame::SearchFrame, CFrame::GetLWMatrix, DrawShadow.
    DC_OVERLAY_FUNCTION(title, 0x1db78e0, "ShogunShadow__Fv", void, ShogunShadow, ())
    {
        Frame<0x80> frame;
        CTextureManager_ReloadTexture(TexManager, 0, 6);
        CFrame_GetLWMatrix(CFrame_SearchFrame(opChara(g_machine.ram, 3).rootFrame, 0x1dddf30 /* "eff66" */), frame + 0x40);
        DrawShadow(asFloat(*Pointer<uint32_t>(frame + 0x70)), asFloat(*Pointer<uint32_t>(frame + 0x74)), asFloat(*Pointer<uint32_t>(frame + 0x78)));
        CFrame_GetLWMatrix(CFrame_SearchFrame(opChara(g_machine.ram, 3).rootFrame, 0x1dddf38 /* "eff62" */), frame + 0x40);
        DrawShadow(asFloat(*Pointer<uint32_t>(frame + 0x70)), asFloat(*Pointer<uint32_t>(frame + 0x74)), asFloat(*Pointer<uint32_t>(frame + 0x78)));
    }

    // InchikiShadow(): it calls CFrame::SearchFrame, CFrame::GetLWMatrix, DrawShadow.
    DC_OVERLAY_FUNCTION(title, 0x1dc1ee0, "InchikiShadow__Fv", void, InchikiShadow, ())
    {
        Frame<0x50> frame;
        Pointer<FMatrix> matrix(frame + 0x10);
        if (opScript().actors[14].on)
        {
            int frame2 = CFrame_SearchFrame(opChara(g_machine.ram, 14).rootFrame, 0x1ddf950 /* "r_foot" */);
            if (frame2)
            {
                CFrame_GetLWMatrix(frame2, matrix);
                DrawShadow_title(0, matrix->m30, matrix->m31, matrix->m32);
            }
            int frame3 = CFrame_SearchFrame(opChara(g_machine.ram, 14).rootFrame, 0x1ddf958 /* "l_foot" */);
            if (frame3)
            {
                CFrame_GetLWMatrix(frame3, matrix);
                DrawShadow_title(1, matrix->m30, matrix->m31, matrix->m32);
            }
        }
        if (opScript().actors[15].on)
        {
            int frame2 = CFrame_SearchFrame(opChara(g_machine.ram, 15).rootFrame, 0x1ddf950 /* "r_foot" */);
            if (frame2)
            {
                CFrame_GetLWMatrix(frame2, matrix);
                DrawShadow_title(2, matrix->m30, matrix->m31, matrix->m32);
            }
            int frame3 = CFrame_SearchFrame(opChara(g_machine.ram, 15).rootFrame, 0x1ddf958 /* "l_foot" */);
            if (frame3)
            {
                CFrame_GetLWMatrix(frame3, matrix);
                DrawShadow_title(3, matrix->m30, matrix->m31, matrix->m32);
            }
        }
        if (opScript().actors[16].on)
        {
            int frame2 = CFrame_SearchFrame(opChara(g_machine.ram, 16).rootFrame, 0x1ddf950 /* "r_foot" */);
            if (frame2)
            {
                CFrame_GetLWMatrix(frame2, matrix);
                DrawShadow_title(4, matrix->m30, matrix->m31, matrix->m32);
            }
            int frame3 = CFrame_SearchFrame(opChara(g_machine.ram, 16).rootFrame, 0x1ddf958 /* "l_foot" */);
            if (frame3)
            {
                CFrame_GetLWMatrix(frame3, matrix);
                DrawShadow_title(5, matrix->m30, matrix->m31, matrix->m32);
            }
        }
        if (opScript().actors[17].on)
        {
            int frame2 = CFrame_SearchFrame(opChara(g_machine.ram, 17).rootFrame, 0x1ddf970 /* "eff19" */);
            if (frame2)
            {
                CFrame_GetLWMatrix(frame2, matrix);
                DrawShadow_title(4, matrix->m30, matrix->m31, matrix->m32);
            }
            int frame3 = CFrame_SearchFrame(opChara(g_machine.ram, 17).rootFrame, 0x1ddf978 /* "eff7" */);
            if (frame3)
            {
                CFrame_GetLWMatrix(frame3, matrix);
                DrawShadow_title(5, matrix->m30, matrix->m31, matrix->m32);
            }
        }
        if (opScript().actors[18].on)
        {
            int frame2 = CFrame_SearchFrame(opChara(g_machine.ram, 18).rootFrame, 0x1ddf950 /* "r_foot" */);
            if (frame2)
            {
                CFrame_GetLWMatrix(frame2, matrix);
                DrawShadow_title(4, matrix->m30, matrix->m31, matrix->m32);
            }
            int frame3 = CFrame_SearchFrame(opChara(g_machine.ram, 18).rootFrame, 0x1ddf958 /* "l_foot" */);
            if (frame3)
            {
                CFrame_GetLWMatrix(frame3, matrix);
                DrawShadow_title(5, matrix->m30, matrix->m31, matrix->m32);
            }
        }
        if (opScript().actors[19].on)
        {
            int frame2 = CFrame_SearchFrame(opChara(g_machine.ram, 19).rootFrame, 0x1ddf950 /* "r_foot" */);
            if (frame2)
            {
                CFrame_GetLWMatrix(frame2, matrix);
                DrawShadow_title(6, matrix->m30, matrix->m31, matrix->m32);
            }
            int frame3 = CFrame_SearchFrame(opChara(g_machine.ram, 19).rootFrame, 0x1ddf958 /* "l_foot" */);
            if (frame3)
            {
                CFrame_GetLWMatrix(frame3, matrix);
                DrawShadow_title(7, matrix->m30, matrix->m31, matrix->m32);
            }
        }
        if (!opScript().actors[20].on)
            return;
        int frame2 = CFrame_SearchFrame(opChara(g_machine.ram, 20).rootFrame, 0x1ddf950 /* "r_foot" */);
        if (frame2)
        {
            CFrame_GetLWMatrix(frame2, matrix);
            DrawShadow_title(6, matrix->m30, matrix->m31, matrix->m32);
        }
        int frame3 = CFrame_SearchFrame(opChara(g_machine.ram, 20).rootFrame, 0x1ddf958 /* "l_foot" */);
        if (!frame3)
            return;
        CFrame_GetLWMatrix(frame3, matrix);
        DrawShadow_title(7, matrix->m30, matrix->m31, matrix->m32);
    }

    // DrawShadow(int, float, float, float): it calls CTextureManager::ReloadTexture, MGSetAmbient, atan2f,
    // CFrame::SetPosition, CFrame::SetRotation, MGDraw.
    DC_OVERLAY_FUNCTION(title, 0x1dc2360, "DrawShadow__Fifff", void, DrawShadow_title, (int a0, Float a1, Float a2, Float a3))
    {
        Frame<0x40> frame;
        *Pointer<Quad>(frame + 0x30) = *Pointer<Quad>(0x1dda950);
        CTextureManager_ReloadTexture(TexManager, 0, 17);
        Float f2 = asFloat(*Pointer<uint32_t>(frame + 0x3c)) - 10.0f * a2;
        *Pointer<uint32_t>(frame + 0x3c) = f2.bits;
        if (f2 > 0.0f)
        {
            MGSetAmbient(frame + 0x30);
            Float atan2f2 = atan2f(a1, a3 - 300.0f);
            CFrame_SetPosition2(Shadow_2[a0], a1, 0.05f, a3);
            CFrame_SetRotation(Shadow_2[a0], 1.553343f, atan2f2, 0.0f);
            MGDraw(Shadow_2[a0]);
            MGSetAmbient(ambientlight);
        }
    }

    // SkyColor(CFrameVu1 *): it calls CFrameVu1::GetVisual.
    DC_OVERLAY_FUNCTION(title, 0x1dc4f30, "SkyColor__FP9CFrameVu1", void, SkyColor, (Pointer<CFrameVu1> a0))
    {
        Frame<0x40> frame;
        Pointer<SkyColorFrame> skyColorFrame(frame + 0x0);
        if (!a0)
            return;
        Pointer<CVisualVu1> visual(CFrameVu1_GetVisual(a0));
        if (!visual)
            return;
        Pointer<MdtHeader> mdtHeader(callAt<int>(visual->vtable->getMDTDataAddress, int(visual.address)));
        if (!mdtHeader)
            return;
        if (!mdtHeader->colourCount)
            return;
        Pointer<FVector> fVector(mdtHeader.address + mdtHeader->colourOffset);
        *Pointer<Quad>(frame + 0x20) = *Pointer<Quad>(0x1ddb040);
        *Pointer<Quad>(frame + 0x30) = *Pointer<Quad>(0x1ddb050);
        skyColorFrame->topColour.x /= 128.0f;
        skyColorFrame->topColour.y /= 128.0f;
        skyColorFrame->topColour.z /= 128.0f;
        skyColorFrame->bottomColour.x /= 128.0f;
        skyColorFrame->bottomColour.y /= 128.0f;
        skyColorFrame->bottomColour.z /= 128.0f;
        int i = 0;
        for (;;)
        {
            if (i >= 32)
            {
                a0->frame.attr.visualDirty = 1;
                return;
            }
            loopTurned();
            int i2 = i & 3;
            if (i < 0 && i2)
                i2 -= 4;
            if (i2 < 2)
            {
                fVector[i].x = skyColorFrame->topColour.x;
                fVector[i].y = skyColorFrame->topColour.y;
                fVector[i].z = skyColorFrame->topColour.z;
                fVector[i].w = 1.0f;
            }
            else
            {
                fVector[i].x = skyColorFrame->bottomColour.x;
                fVector[i].y = skyColorFrame->bottomColour.y;
                fVector[i].z = skyColorFrame->bottomColour.z;
                fVector[i].w = 1.0f;
            }
            i++;
        }
    }
}
