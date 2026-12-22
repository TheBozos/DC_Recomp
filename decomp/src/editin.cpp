// An interior's set-up (EditInInit, the town editor's inside view): the fog, the interior's info cleared and named,
// play time counting, its script loaded, its ten villagers initialised, its textures, the background read's info file
// (GetReadBGFile 1, copied into the data allocator and parsed by LoadInfo), its data and characters, the render info,
// lights, ambient and background colour from the info, the player reset through its virtual calls and placed at the map
// jump's position, a door's closing sound at the player, the camera's follow off, the event parameters, the work
// buffer, the frame image's save, the menus and the sound sources. The camera box's frame it clears left guest RAM for
// the native world (world.h: interiorCameraFrame; SetCameraPos is its other user), and with GotoInterior and the
// interior's MoveCamera, which are their only other users, the camera's distance, the event to run on arrival and
// whether the way in was a door (world.h: interiorCameraDistance, interiorEvent, interiorThroughDoor). LoadData loads
// an interior's map info, parts, effects, event points, motion parts and water; the entrance it reads and the effect
// count it sets left too (world.h: interiorEntrance, mapEffectCount; GotoInterior, MainDraw and LoadInfo their other
// users). MainDraw draws an interior's frame; its two unused function statics are native too (world.h:
// interiorMainDrawStatic).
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
        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }

        // The interior's gp words (0x2A97F0 + off).
        constexpr int16_t kDoor = -0x6fc8;
        constexpr uint32_t kAllocator = 0x1d1b350; // CDataAlloc2<1>: base +0, used blocks +8, size +0xC, ...
        constexpr uint32_t kVillagers = 0x1d25b90, kVillagerSize = 0x14a0,
                           kFollow = 0x1d53ab0;
        // A virtual call on the player: r25 its slot at vtable (+0xA0) + slot, the call made through it.
        bool virtualCall(const Call &call, uint32_t slot, uint32_t ret)
        {
            auto &r = call.ctx->r;
            r[25].ud[0] = sx(word(call, word(call, r[4].uw[0] + 0xa0) + slot));
            return call.callGuest(8, r[25].uw[0], ret);
        }
    }

    // int EditInInit(float scale, char *name): 0. s0 name, then the villager and the background file; s1 the
    // villager's offset, then the file's copy; f20 scale (saved at sp + 0).
    DC_FUNCTION(0x19be30, "EditInInit__FfPc", void, EditInInit, (Float scale, int name))
    {
        Frame<0x60> frame;
        World &w = world();
        MGSetFogParm(Float(10000), Float(50000), 0, 0, 0, 255.0f, 255.0f);
        memset(w.interiorInfo, 0, 17600);
        Pointer<InteriorInfo>(w.interiorInfo)->projection = Float(800.0f).bits;
        strcpy(w.interiorInfo, name);
        PlayTimeCountFlag(1);
        w.simpleEvent = 0;
        LoadScript2();
        w.interiorScale = scale.bits;
        fptosi(scale / 3.0f);
        edNPCBuffer().used = 0;
        for (int i = 0; turn(i < 10); i++)
        {
            int n = i * 33;
            int n2 = n * 160;
            CNPCharacter_Initialize(n2 + kVillagers);
            *Pointer<uint32_t>(n2 + 0x1d2701c) = 54;
        }
        LoadTexture2();
        Pointer<ReadBGRequest> readBGFile(GetReadBGFile(1));
        if (readBGFile)
        {
            int n1_Alloc = CDataAlloc2_1_Alloc(kAllocator, (int(readBGFile->size) >> 4) + 1);
            memcpy(n1_Alloc, readBGFile->data, readBGFile->size);
            LoadInfo(n1_Alloc, readBGFile->size);
        }
        LoadData();
        int used = edNPCBuffer().used;
        int n3 = edNPCBuffer().size - used;
        edVillagerBuffer().base = edNPCBuffer().base + (used << 4);
        edVillagerBuffer().size = n3;
        edVillagerBuffer().used = 0;
        printf(int(0x29b2b8 /* "buffer %d\n" */), n3);
        LoadChara();
        MGSetRenderInfo(asFloat(Pointer<InteriorInfo>(w.interiorInfo)->projection), 5.0f, Float(65535));
        int interiorInfo = w.interiorInfo;
        MGSetPLight(interiorInfo + 1248, interiorInfo + 1312);
        MGSetAmbient(w.interiorInfo + 1232);
        MGSetBGColor(w.interiorInfo + 1376);
        w.interiorChara = w.edExchangeInfo.chara;
        w.interiorCameraDistance = 1;
        int interiorChara = w.interiorChara;
        if (interiorChara)
            callAt<void>(*Pointer<uint32_t>(*Pointer<uint32_t>(interiorChara + 160) + 24), interiorChara, Float(0.0f), Float(0.0f), Float(0.0f));
        EdFadeIn(64, 0.0f, 0.0f, 0.0f);
        w.interiorDoorWord = 0;
        w.interiorGameMode = 0;
        Pointer<CMainChara>(w.interiorChara)->chara.clothWind = 0;
        int interiorChara2 = w.interiorChara;
        callAt<void>(*Pointer<uint32_t>(*Pointer<uint32_t>(interiorChara2 + 160) + 24), interiorChara2, Float(0.0f), Float(0.0f), Float(0.0f));
        int interiorChara3 = w.interiorChara;
        callAt<void>(*Pointer<uint32_t>(*Pointer<uint32_t>(interiorChara3 + 160) + 48), interiorChara3, Float(0.0f), Float(0.0f), Float(0.0f));
        GetMapJumpPos(w.interiorChara);
        int interiorChara4 = w.interiorChara;
        callAt<void>(*Pointer<uint32_t>(*Pointer<uint32_t>(interiorChara4 + 160) + 148), interiorChara4, int(-1));
        if (int(*Pointer<uint32_t>(0x2a2828)) >= 0)
        {
            *Pointer<Quad>(frame + 0x50) = *Pointer<Quad>(0x26a640);
            int interiorChara5 = w.interiorChara;
            callAt<void>(*Pointer<uint32_t>(*Pointer<uint32_t>(interiorChara5 + 160) + 160), interiorChara5, int(frame + 0x40));
            Member(FVector, z, frame + 0x48) = (asFloat(Member(FVector, z, frame + 0x48)) - 10.0f).bits;
            SndSetCamera2(frame + 0x40, frame + 0x50);
            int interiorChara6 = w.interiorChara;
            callAt<void>(*Pointer<uint32_t>(*Pointer<uint32_t>(interiorChara6 + 160) + 160), interiorChara6, int(frame + 0x40));
            EdDoorCloseSe(*Pointer<uint32_t>(0x2a2828), frame + 0x40);
        }
        EdMoveCharaInit();
        w.interiorCameraFrame = 0;
        w.interiorMapWord = 0;
        CCameraFollow_FollowOff(kFollow);
        w.interiorCamera = kFollow;
        w.interiorStartEvent = w.interiorEvent;
        w.interiorSystemEvent = -1;
        w.interiorEvents[0] = 0;
        w.interiorEvents[1] = 0;
        w.interiorEvents[2] = 0;
        w.interiorEvents[3] = 0;
        edEventInfo().interiorPartsCount = w.interiorPartsNum;
        edEventInfo().interiorParts = 0x1d4d5f0;
        EdInitEventParam();
        InitWorkBuffer2();
        printf(int(0x29b2b8 /* "buffer %d\n" */), int(edWorkBuffer().size - edWorkBuffer().used));
        EdSaveFrameImageInit();
        EdInitMenu(-1);
        EdInitSoundSrc();
    }

    // void MoveCamera(CCameraFollow *follow), the interior's: the right stick turns the camera (its x by a step) and
    // raises it (its y, the height kept above 30), buttons 8 and 4 turn it by fixed steps, and button 0x10 steps its
    // distance through 20, 60 and 100 (the table at 0x26A690). s0 follow; f20 the stick's x (saved at sp + 0).
    DC_FUNCTION(0x19e080, "MoveCamera__FP13CCameraFollow", void, MoveCamera2, (int follow))
    {
        World &w = world();
        Float rXf = CGamePad_GetRXf(0x1cbc540);
        CCameraFollow_AddHeight(follow, -CGamePad_GetRYf(0x1cbc540));
        if (CCameraFollow_GetHeight(follow) > 30.0f)
            CCameraFollow_SetHeight(follow, 30.0f);
        CCameraFollow_AddAngle(follow, asFloat(*Pointer<uint32_t>(0x2a19f4)) * -rXf);
        if (CGamePad_On(0x1cbc540, 8))
            CCameraFollow_AddAngle(follow, asFloat(*Pointer<uint32_t>(0x2a1a28)));
        if (CGamePad_On(0x1cbc540, 4))
            CCameraFollow_AddAngle(follow, asFloat(*Pointer<uint32_t>(0x2a1968)));
        CCameraFollow_SetDistance(follow, asFloat(*Pointer<uint32_t>((w.interiorCameraDistance << 2) + 0x26a690)));
        if (CGamePad_Down(0x1cbc540, 16))
            w.interiorCameraDistance++;
        if (w.interiorCameraDistance < 3)
            return;
        w.interiorCameraDistance = 0;
    }

    // int GotoInterior(char *name, int entrance, int door, ED_EVENT_PARAM *event, int runEvent): 1. The interior's
    // file name for the time of day ("%sin/%s/%s%s": the town's folder, name, name, the time's suffix) and the
    // interior's name copied; through a door (door != 0, from the event): the player at its place and turned by its
    // virtual calls, opened by EdGetDoorMotion, the camera at the event's; otherwise at the place EdSearchEvent finds
    // for the name, or where the player and camera are; then the fade out (100 frames), the ten villagers' words
    // cleared and the event to run on arrival (0x80 when none). s0 the time; s1 runEvent; s2 event; s3 door;
    // s4 entrance; s5 name.
    DC_FUNCTION(0x17ede0, "GotoInterior__FPciiP14ED_EVENT_PARAMi", void, GotoInterior, (int name, int entrance, int door, Pointer<EdEventParam> event, int runEvent))
    {
        Frame<0x150> frame;
        World &w = world();
        int n = door;
        int n2 = frame + 0x70;
        Float f = asFloat(*Pointer<uint32_t>(0x269490));
        *Pointer<Quad>(n2) = *Pointer<Quad>(0x269480);
        *Pointer<uint32_t>(n2 + 16) = f.bits;
        int edGetTime = EdGetTime(asFloat(w.editNowTime));
        strcpy(0x1d1b500, name);
        sprintf(int(frame + 0x90), int(0x29ac68 /* "%sin/%s/%s%s" */), int(0x1d1b3e0), name, name, int(*Pointer<uint32_t>((edGetTime << 2) + (frame + 0) + 112)));
        sprintf(int(0x1d35980), int(0x29ac78 /* "%s" */), int(frame + 0x90));
        w.interiorEntrance = entrance;
        edNPCBuffer().used = 0;
        if (!event)
            n = 0;
        w.edDoorObjects = 0;
        if (event)
            w.edDoorObjects = *Pointer<uint32_t>(event->point + 4);
        w.doorOpen = n;
        w.edFadeFrames = 160;
        w.gameMode = 11;
        *Pointer<uint32_t>(0x2a2828) = -1;
        if (n)
        {
            w.interiorThroughDoor = 1;
            *Pointer<uint32_t>(0x2a2828) = Pointer<EdEventPoint>(event->point)->value20;
            int edGetDoorMotion = EdGetDoorMotion(Pointer<EdEventPoint>(event->point)->value20, n > 0);
            Pointer<CMainChara> edChara(w.edChara);
            edChara->chara.motionNo = edGetDoorMotion;
            edChara->chara.motionFlags = 6;
            edChara->chara.motionOverride = Float(-1.0f).bits;
            sceVu0CopyVector(0x1d35950, event.address + 16);
            sceVu0CopyVector(0x1d35960, event.address + 48);
            int edChara2 = w.edChara;
            callAt<void>(*Pointer<uint32_t>(*Pointer<uint32_t>(edChara2 + 160) + 20), edChara2, int(0x1d35950));
            int edChara3 = w.edChara;
            callAt<void>(*Pointer<uint32_t>(*Pointer<uint32_t>(edChara3 + 160) + 48), edChara3, Float(asFloat(fixCharaRot().x)), Float(asFloat(fixCharaRot().y)), Float(asFloat(fixCharaRot().z)));
            int edChara4 = w.edChara;
            callAt<void>(*Pointer<uint32_t>(*Pointer<uint32_t>(edChara4 + 160) + 148), edChara4, int(-1));
            sceVu0CopyVector(0x1d35970, event.address + 32);
            CCamera_SetPos(0x1d34540, 0x1d35970);
            CCamera_SetRef2(0x1d34540, asFloat(fixCharaPos().x), 14.0f + asFloat(fixCharaPos().y), asFloat(fixCharaPos().z));
            CCameraFollow_FollowOff(0x1d34540);
            CCameraFollow_Step(0x1d34540, 10);
            CCameraFollow_Step(0x1d34540, -1);
        }
        else
        {
            w.interiorThroughDoor = 0;
            w.soundOffCount = 160;
            if (EdSearchEvent(frame + 0xd0, name, 0, asFloat(w.editNowTime)))
            {
                sceVu0CopyVector(0x1d35950, frame + 0xe0);
                sceVu0CopyVector(0x1d35960, frame + 0x100);
                int edChara5 = w.edChara;
                callAt<void>(*Pointer<uint32_t>(*Pointer<uint32_t>(edChara5 + 160) + 20), edChara5, int(0x1d35950));
                int edChara6 = w.edChara;
                callAt<void>(*Pointer<uint32_t>(*Pointer<uint32_t>(edChara6 + 160) + 48), edChara6, Float(asFloat(fixCharaRot().x)), Float(asFloat(fixCharaRot().y)), Float(asFloat(fixCharaRot().z)));
                sceVu0CopyVector(0x1d35970, frame + 0xf0);
                CCamera_SetPos(0x1d34540, 0x1d35970);
                CCamera_SetRef2(0x1d34540, asFloat(fixCharaPos().x), 14.0f + asFloat(fixCharaPos().y), asFloat(fixCharaPos().z));
            }
            else
            {
                // where the player and the camera are
                int edChara7 = w.edChara;
                callAt<void>(*Pointer<uint32_t>(*Pointer<uint32_t>(edChara7 + 160) + 160), edChara7, int(frame + 0x130));
                int edChara8 = w.edChara;
                callAt<void>(*Pointer<uint32_t>(*Pointer<uint32_t>(edChara8 + 160) + 88), edChara8, int(frame + 0x140));
                sceVu0CopyVector(0x1d35950, frame + 0x130);
                sceVu0CopyVector(0x1d35960, frame + 0x140);
                CCamera_GetPos(0x1d34540, frame + 0x130);
                CCamera_GetRef(0x1d34540, frame + 0x140);
                sceVu0CopyVector(0x1d35970, frame + 0x130);
                CCamera_SetRef2(0x1d34540, asFloat(fixCharaPos().x), 14.0f + asFloat(fixCharaPos().y), asFloat(fixCharaPos().z));
            }
        }
        EdFadeOut(100, 0.0f, 0.0f, 0.0f);
        for (int i = 0; turn(i < 10); i++)
        {
            int n3 = i * 33;
            Member(CNPCharacter, shown, uint32_t(n3 * 160 + 0x1d27004)) = 0;
        }
        w.interiorEvent = runEvent;
        if (runEvent >= 0)
            return;
        w.interiorEvent = 128;
    }

    // void MainDraw(): the interior's frame, unless paused (gp - 0x6F94): the event flag (mode 5), two words from
    // 0x1D3D4AC kept, the player's position (its virtual +0xA0), and unless the second of them is set: the texture
    // group 15 sent, its animation stepped, the map's parts drawn; the frame buffer copied into water_buff, the
    // camera's ref, the water's surface drawn with the Z buffer's test off; on the event screen (mode 4) its
    // sprites and items; the player and the ten villagers (all shown but in mode 2, the event's info on mode 4);
    // the effects stepped (not in event mode 5 with gp - 0x6F84 off) and the four characters stepped; the edit
    // effects checked and drawn, the four characters drawn (texture groups 50..53), the system cursor, the event's
    // sprites, its message windows (modes 3 and 4), the monsters' names (mode 0) or their reset, the system
    // message; two function statics (each a word cleared once, with its started byte: world.h:
    // interiorMainDrawStatic) that nothing reads; then, unless gp - 0x70BC is set, in event mode 5 or with
    // gp - 0x6F84 set, a dark box and the "pause" sprite; the fade.
    // GS use, reported plainly: the texture groups go through GetVif1Packet's packet to ReloadTexture, the frame
    // buffer copy (MGGetFBuffTex, MGMoveImage) and the Z buffer's state (MGSetGsZBUF), MGFillBox and set2DSprite
    // are GS packet calls; the port runs them natively.
    DC_FUNCTION(0x19d2d0, "MainDraw__Fv", void, MainDraw2, ())
    {
        Frame<0x120> frame;
        World &w = world();
        if (w.edDrawOff)
            return;
        if (w.interiorGameMode == 5)
            w.texAnimeStopped = 1;
        else
            w.texAnimeStopped = 0;
        w.edMapFlag[0] = edEventInfo().drawBack;
        w.edMapFlag[1] = edEventInfo().drawShadow;
        int interiorChara = w.interiorChara;
        callAt<void>(*Pointer<uint32_t>(*Pointer<uint32_t>(interiorChara + 160) + 160), interiorChara, int(frame + 0x50));
        fptosi(asFloat(w.interiorScale) / 3.0f);
        if (!w.edMapFlag[0])
        {
            CTextureManager_ReloadTexture(0x1c75870, GetVif1Packet(), 15);
            CTextureAnime_TexAnime(0x1d4bda0, 15);
            setTexAnim();
            *Pointer<Quad>(frame + 0x60) = *Pointer<Quad>(0x26a650);
            for (int i = 0; turn(i < w.interiorPartsNum); i++)
            {
                int n = i * 7;
                CMapParts_DrawParts(n * 96 + 0x1d4d5f0, asFloat(w.interiorScale), frame + 0x60, 0, 0, 0);
            }
        }
        MGGetFBuffTex(frame + 0x100);
        *Pointer<uint32_t>(frame + 0x70) = 0;
        *Pointer<uint32_t>(frame + 0x74) = 0;
        *Pointer<uint32_t>(frame + 0x78) = 640;
        *Pointer<uint32_t>(frame + 0x7c) = 224;
        int texture2 = CTextureManager_GetTexture2(0x1c75870, 0x29b310 /* "water_buff" */, -1);
        Pointer<GsTex0Reg> gsTex0Reg(frame + 0x108);
        gsTex0Reg->value = *Pointer<uint64_t>(texture2 + 40);
        MGMoveImage(frame + 0x100, frame + 0x70, gsTex0Reg, 0, 0, 0);
        CCamera_GetRef(kFollow, frame + 0x80);
        Pointer<GsZbufReg> gsZbufReg(frame + 0x110);
        gsZbufReg->value = *Pointer<uint64_t>(0x2a23e0);
        *Pointer<uint8_t>(frame + 0x114) = (*Pointer<uint8_t>(frame + 0x114) & -2) | 1;
        MGSetGsZBUF(gsZbufReg);
        DrawWaterSurface(w.interiorCamera);
        MGSetGsZBUF(0x2a23e0);
        if (w.interiorGameMode == 4)
            EdEventBackSpriteDraw();
        if (w.interiorGameMode == 4)
            EdDrawItem();
        int n2 = 0;
        int n3 = 3;
        int n4 = frame + 0x90;
        if (EdCheckViewMode())
            n3 = 0;
        int interiorGameMode = w.interiorGameMode;
        if (interiorGameMode == 2)
            n4 = 0;
        else
        {
            for (int i2 = 0; turn(i2 < 10); i2++)
                *Pointer<uint32_t>((i2 << 2) + (frame + 0) + 144) = 3;
        }
        if (interiorGameMode == 4)
        {
            n2 = 0x1d3d1d0;
            n3 = 3;
        }
        EdDrawCharacter(w.interiorChara, n3, 10, kVillagers, n4, 1, n2);
        CTextureManager_ReloadTexture(0x1c75870, GetVif1Packet(), 24);
        *Pointer<Quad>(frame + 0xc0) = *Pointer<Quad>(0x26a660);
        if (w.interiorGameMode != 5 || !w.edPaused)
        {
            EditEffectStep();
            EffectMacroStep(frame + 0xc0);
            CEffectGroup_Step(0x2a2838, 1);
            for (int i3 = 0; turn(i3 < 4); i3++)
                CCharacter_Step(i3 * 4528 + 0x1d4f030);
        }
        EditEffectStep2();
        if (!w.edMapFlag[0])
        {
            int i4 = w.interiorInfo + 7472;
            int i5 = 0;
            while (turn(i5 < w.mapEffectCount))
            {
                if (CheckEditEffect(i4, asFloat(w.interiorScale)))
                    DrawEditEffect(i4, w.interiorCamera, 0x2a2838);
                i5++;
                i4 += 112;
            }
        }
        CEffectGroup_Draw(0x2a2838);
        for (int i6 = 0; turn(i6 < 4); i6++)
        {
            CTextureManager_ReloadTexture(0x1c75870, GetVif1Packet(), i6 + 50);
            CCharacter_Draw(i6 * 4528 + 0x1d4f030);
        }
        CTextureManager_ReloadTexture(0x1c75870, 0, 20);
        EdDrawSysCursor(w.interiorInfo + 11056, 32);
        if (w.interiorGameMode == 4)
            EdEventSpriteDraw();
        if (uint32_t(w.interiorGameMode - 3) < 2)
        {
            CTextureManager_ReloadTexture(0x1c75870, 0, editMes1().fontTexture);
            ClsMes_DrawMesWin(0x1d1b550);
            if (w.interiorGameMode == 4)
            {
                ClsMes_DrawMesWin(0x1d1e4d0);
                ClsMes_DrawMesWin(0x1d22c10);
            }
        }
        if (!w.interiorGameMode)
            MonsterNameDraw();
        else
            MonsterNameMake(-1);
        EdSystemMesStep();
        EdSystemMesDraw();
        if (!w.interiorMainDrawStarted[0])
        {
            w.interiorMainDrawStatic[0] = 0;
            w.interiorMainDrawStarted[0] = 1;
        }
        if (!w.interiorMainDrawStarted[1])
        {
            w.interiorMainDrawStatic[1] = 0;
            w.interiorMainDrawStarted[1] = 1;
        }
        if (!*Pointer<uint32_t>(0x2a2734))
        {
            int n5 = frame + 0x118;
            int n6 = *Pointer<int16_t>(0x2a1f9c);
            *Pointer<uint32_t>(n5) = *Pointer<uint32_t>(0x2a1f98);
            *Pointer<uint16_t>(n5 + 4) = n6;
            if (w.interiorGameMode == 5 || w.edPaused)
            {
                CTextureManager_ReloadTexture(0x1c75870, GetVif1Packet(), 20);
                *Pointer<uint32_t>(frame + 0xd0) = 0;
                *Pointer<uint32_t>(frame + 0xd4) = 0;
                *Pointer<uint32_t>(frame + 0xd8) = 10240;
                *Pointer<uint32_t>(frame + 0xdc) = 3584;
                MGFillBox(frame + 0xd0, 0, 0, 0, 64);
                setbilinear(0);
                *Pointer<uint32_t>(frame + 0xf0) = 0;
                *Pointer<uint32_t>(frame + 0xf4) = 0;
                *Pointer<uint32_t>(frame + 0xf8) = 128;
                *Pointer<uint32_t>(frame + 0xfc) = 40;
                *Pointer<uint32_t>(frame + 0xe0) = 256;
                *Pointer<uint32_t>(frame + 0xe4) = 204;
                *Pointer<uint32_t>(frame + 0xe8) = 128;
                *Pointer<uint32_t>(frame + 0xec) = 40;
                int vif1Packet = GetVif1Packet();
                set2DSprite3(vif1Packet, CTextureManager_GetTexture2(0x1c75870, frame + 0x118, -1), frame + 0xe0, frame + 0xf0, 128);
            }
        }
        EdFadeInOut();
    }

    // void LoadData(): an interior's data. The map info (gp - 0x6D40: 0x6000 bytes and 16 per allocated block of the
    // data allocator) and 0x600 bytes of the allocator; its 128 records' kinds cleared and its count (gp - 0x6D3C) 0.
    // Each parts file (SearchPTS in the background file's PTS list: s1 its index) is loaded into its map parts
    // (0x1D4D5F0, 0x2A0 each: its index, 15) and its function points appended to the map info; at the interior's
    // entrance (world.h: interiorEntrance, from GotoInterior) the editor's part info (0x1D19BF0) copied (29 pairs) and
    // its objects switched on or off by the door (edDoorObjects + 1); its nine frames (four of its own, its collision
    // frame, three more and its frame placed and turned) hold the new records' object animations (up to 32,
    // interiorObjAnimes) and its 24 effect slots cleared before its effects (the count, world.h: mapEffectCount, 32)
    // are entered; its event points. Its parts' count (interiorPartsNum); each record's kind mapped through its part
    // (0x1D4D6A0) and its map flag set once (its init flag); the camera boxes (kind 7) counted (interiorBoxes); the
    // four motion parts (interiorInfo's + 0x3D30) loaded as characters (0x1D4F030) and placed, turned and scaled; the
    // water (0x1D53710 cleared) and the first water surface (+ 0x3EC0) set up as a CWater (0x1D536F0).
    DC_FUNCTION(0x19eed0, "LoadData__Fv", void, LoadData, ())
    {
        Frame<0x1c0> frame;
        World &w = world();
        w.mapRecords = operator_new_array(24576, edNPCBuffer().base + (edNPCBuffer().used << 4));
        CDataAlloc2_1_Alloc(kAllocator, 1536);
        for (int i = 0; turn(i < 128); i++)
            Pointer<EditPartFunction>(i * 192 + w.mapRecords)->kind = 0;
        w.mapRecordCount = 0;
        Pointer<ReadBGRequest> readBGFile(GetReadBGFile(0));
        int data = 0;
        if (readBGFile)
            data = readBGFile->data;
        int i2 = 0;
        int n4;
        int collisionFrame22;
        Pointer<CMapParts> mapParts2;
        int mapRecordCount2;
        int interiorObjAnimes;
        do
        {
            int pTS2 = SearchPTS2(data, i2);
            if (!pTS2)
                break;
            int n = i2 * 7;
            Pointer<CMapParts> mapParts(n * 96 + 0x1d4d5f0);
            LoadPTS2(mapParts, pTS2);
            mapParts->index = i2;
            mapParts->category = 15;
            int mapRecordCount = w.mapRecordCount;
            int funcPoint = GetFuncPoint(i2, pTS2, w.mapRecords + mapRecordCount * 192);
            w.mapRecordCount += funcPoint;
            int interiorEntrance = w.interiorEntrance;
            if (interiorEntrance >= 0)
            {
                int partsInfo = CEditPartsInfo_GetPartsInfo(0x1d19bf0, interiorEntrance);
                if (partsInfo)
                {
                    int i3 = frame + 0x60;
                    int i4 = 29;
                    int i5 = partsInfo;
                    do
                    {
                        int n2 = *Pointer<uint32_t>(i5);
                        int n3 = *Pointer<uint32_t>(i5 + 4);
                        i5 += 8;
                        i4--;
                        *Pointer<uint32_t>(i3) = n2;
                        *Pointer<uint32_t>(i3 + 4) = n3;
                        i3 += 8;
                    } while (turn(i4 > 0));
                    EdPartsObjectOnOff(mapParts, partsInfo, w.edDoorObjects + 1);
                }
            }
            for (int i6 = 0; turn(i6 < 9); i6++)
                Pointer<EditInLoadDataFrame>(frame + 0)->frames[i6] = 0;
            for (int i7 = 0; turn(i7 < 4); i7++)
            {
                n4 = i7 << 2;
                Pointer<EditInLoadDataFrame>(n4 + (frame + 0))->frames[0] = Pointer<CMapParts>(n4 + mapParts.address)->frames[0];
            }
            *Pointer<uint32_t>(frame + 0x160) = mapParts->extraModelA;
            *Pointer<uint32_t>(frame + 0x164) = CMapObject_GetCollisionFrame(mapParts);
            *Pointer<uint32_t>(frame + 0x168) = mapParts->extraModelB;
            *Pointer<uint32_t>(frame + 0x16c) = mapParts->subFrame;
            int collisionFrame2 = mapParts->collisionFrame2;
            if (!collisionFrame2)
                collisionFrame22 = 0;
            else
            {
                CFrame_SetPosition2(collisionFrame2, asFloat(mapParts->positionX), asFloat(mapParts->positionY), asFloat(mapParts->positionZ));
                CFrame_SetRotation(mapParts->collisionFrame2, asFloat(mapParts->rotationX), asFloat(mapParts->rotationY), asFloat(mapParts->rotationZ));
                collisionFrame22 = mapParts->collisionFrame2;
            }
            *Pointer<uint32_t>(frame + 0x170) = collisionFrame22;
            int i8 = w.mapRecords + mapRecordCount * 192;
            w.mapEffectCount = 32;
            for (int i9 = 0; turn(i9 < 24); i9++)
            {
                mapParts2 = Pointer<CMapParts>((i9 << 2) + mapParts.address);
                mapParts2->effectUsed[0] = 0;
                mapParts2->effects[0] = 0;
            }
            for (;;)
            {
                mapRecordCount2 = w.mapRecordCount;
                if (mapRecordCount >= mapRecordCount2)
                    break;
                loopTurned();
                EnterPartsEffect(mapParts, i8, w.interiorInfo + 7472, 32);
                interiorObjAnimes = w.interiorObjAnimes;
                if (interiorObjAnimes < 32 && InitObjAnime4(frame + 0x150, 9, i8, w.interiorInfo + interiorObjAnimes * 144 + 2864))
                    w.interiorObjAnimes++;
                mapRecordCount++;
                i8 += 192;
            }
            EdInitEventPoint(mapParts, 0, w.mapRecords, mapRecordCount2, w.interiorInfo + 11056, 32);
            i2++;
        } while (turn(true));
        w.interiorPartsNum = i2;
        int i10 = 0;
        int mapRecordCount3;
        for (;;)
        {
            mapRecordCount3 = w.mapRecordCount;
            if (i10 >= mapRecordCount3)
                break;
            loopTurned();
            int n5 = i10 * 192;
            Pointer<EditPartFunction> editPartFunction(n5 + w.mapRecords);
            int frame2 = editPartFunction->frame;
            int n6 = frame2 * 7;
            editPartFunction->frame = Member(CMapParts, frames[0], uint32_t(n6 * 96 + 0x1d4d6a0));
            int mapFlag = Pointer<EditPartFunction>(n5 + w.mapRecords)->mapFlag;
            if (mapFlag > 0 && !CSaveData_GetMapInitFlag(w.saveDataPtr, w.mapNo, mapFlag))
            {
                CSaveData_SetMapInitFlag(w.saveDataPtr, w.mapNo, Pointer<EditPartFunction>(n5 + w.mapRecords)->mapFlag, 1);
                Pointer<EditPartFunction> editPartFunction2(n5 + w.mapRecords);
                CSaveData_SetMapFlag(w.saveDataPtr, w.mapNo, editPartFunction2->mapFlag, (editPartFunction2->startState != 0 ^ 1) & 255);
            }
            i10++;
        }
        w.interiorBoxes = 0;
        Pointer<EditPartFunction> mapRecords(w.mapRecords);
        int i11 = 0;
        while (turn(i11 < mapRecordCount3))
        {
            if (mapRecords->kind == 7)
                w.interiorBoxes++;
            i11++;
            mapRecords = Pointer<EditPartFunction>(mapRecords.address + 192);
        }
        for (int i12 = 0; turn(i12 < 4); i12++)
        {
            int n7 = i12 * 5;
            int n8 = w.interiorInfo + n7 * 20 + 15664;
            int n9 = i12 * 4528 + 0x1d4f030;
            CCharacter_Initialize(n9);
            if (*Pointer<int8_t>(n8))
            {
                LoadFile(n8, w.readBuffer, 0);
                CCharacter_LoadPackData23(n9, w.readBuffer, 0x29b358, kAllocator, i12 + 50, kAllocator, 0);
                uint32_t n10 = n8 + 64;
                CCharacter_SetPosition3(n9, asFloat(*Pointer<uint32_t>(n10)), asFloat(*Pointer<uint32_t>(n10 + 4)), asFloat(*Pointer<uint32_t>(n10 + 8)));
                uint32_t n11 = n8 + 76;
                CCharacter_SetRotation3(n9, asFloat(*Pointer<uint32_t>(n11)), asFloat(*Pointer<uint32_t>(n11 + 4)), asFloat(*Pointer<uint32_t>(n11 + 8)));
                uint32_t n12 = n8 + 88;
                CCharacter_SetScale2(n9, asFloat(*Pointer<uint32_t>(n12)), asFloat(*Pointer<uint32_t>(n12 + 4)), asFloat(*Pointer<uint32_t>(n12 + 8)));
            }
        }
        for (int i13 = 0; turn(i13 <= 0); i13++)
            Member(CGroundWater, on, uint32_t(i13 * 944 + 0x1d53710)) = 0;
        int i14 = 0;
        int n14;
        int n15;
        for (;;)
        {
            if (i14 > 0)
                return;
            loopTurned();
            Pointer<InteriorInfo> interiorInfo(w.interiorInfo + i14 * 192);
            Pointer<WaterSurfaceInfo> waterSurfaceInfo(interiorInfo.address + 16064);
            if (int(interiorInfo->waterSurface.sizeX) <= 0)
                return;
            Pointer<CGroundWater> groundWater(i14 * 944 + 0x1d536f0);
            int n13 = groundWater.address + 144;
            *Pointer<Quad>(frame + 0x180) = *Pointer<Quad>(0x26a770);
            *Pointer<uint32_t>(frame + 0x180) = *Pointer<uint32_t>(waterSurfaceInfo.address + 32);
            *Pointer<uint32_t>(frame + 0x184) = *Pointer<uint32_t>(waterSurfaceInfo.address + 36);
            *Pointer<uint32_t>(frame + 0x188) = *Pointer<uint32_t>(waterSurfaceInfo.address + 40);
            *Pointer<Quad>(frame + 0x190) = *Pointer<Quad>(0x26a780);
            *Pointer<uint32_t>(frame + 0x190) = *Pointer<uint32_t>(waterSurfaceInfo.address + 48);
            *Pointer<uint32_t>(frame + 0x194) = *Pointer<uint32_t>(waterSurfaceInfo.address + 36);
            *Pointer<uint32_t>(frame + 0x198) = *Pointer<uint32_t>(waterSurfaceInfo.address + 40);
            *Pointer<Quad>(frame + 0x1a0) = *Pointer<Quad>(0x26a790);
            *Pointer<uint32_t>(frame + 0x1a0) = *Pointer<uint32_t>(waterSurfaceInfo.address + 32);
            *Pointer<uint32_t>(frame + 0x1a4) = *Pointer<uint32_t>(waterSurfaceInfo.address + 36);
            *Pointer<uint32_t>(frame + 0x1a8) = *Pointer<uint32_t>(waterSurfaceInfo.address + 56);
            *Pointer<Quad>(frame + 0x1b0) = *Pointer<Quad>(0x26a7a0);
            *Pointer<uint32_t>(frame + 0x1b0) = *Pointer<uint32_t>(waterSurfaceInfo.address + 48);
            *Pointer<uint32_t>(frame + 0x1b4) = *Pointer<uint32_t>(waterSurfaceInfo.address + 36);
            *Pointer<uint32_t>(frame + 0x1b8) = *Pointer<uint32_t>(waterSurfaceInfo.address + 56);
            groundWater->on = 1;
            strcpy(groundWater.address, waterSurfaceInfo.address);
            groundWater->partsNo = waterSurfaceInfo->partsNo;
            sceVu0CopyVector(groundWater.address + 64, waterSurfaceInfo.address + 64);
            for (int i15 = 0; turn(i15 < 3); i15++)
            {
                n14 = i15 << 2;
                Pointer<CGroundWater>(n14 + groundWater.address)->groundWater[0] = Pointer<WaterSurfaceInfo>(n14 + waterSurfaceInfo.address)->groundWater[0];
            }
            for (int i16 = 0; turn(i16 < 4); i16++)
            {
                n15 = i16 << 4;
                sceVu0CopyVector(groundWater.address + n15 + 80, waterSurfaceInfo.address + n15 + 128);
            }
            CWater_SetVertex(n13, frame + 0x180, frame + 0x190, frame + 0x1a0, frame + 0x1b0);
            CFrame_SetPosition(n13 + 176, waterSurfaceInfo.address + 64);
            CWater_SetSize(n13, waterSurfaceInfo->sizeX, waterSurfaceInfo->sizeZ, kAllocator);
            CWater_SetParam(n13, asFloat(waterSurfaceInfo->params[0]), asFloat(waterSurfaceInfo->params[1]), asFloat(waterSurfaceInfo->params[2]), asFloat(waterSurfaceInfo->params[3]));
            CWater_SetColor(n13, *Pointer<uint8_t>(waterSurfaceInfo.address + 80), *Pointer<uint8_t>(waterSurfaceInfo.address + 84), *Pointer<uint8_t>(waterSurfaceInfo.address + 88), 128);
            i14++;
        }
    }

    // void MoveCharacter(): an interior's walk: the move info (0x1D19690..), EdMoveChara; with edDebugCamera button
    // 0x20 switches the free camera (interiorFreeCamera, the camera's place kept); the follow camera on or off,
    // MoveCamera, the events (RunSystemEvent, RunEvent), a door's map jump (SearchMapJump, GetDoorPos, the fade).
    DC_FUNCTION(0x19dcf0, "MoveCharacter__Fv", void, MoveCharacter, ())
    {
        Frame<0x70> frame;
        World &w = world();
        edMoveCharaInfo().scale = w.interiorScale;
        edMoveCharaInfo().camera = 0x1d53ab0;
        edMoveCharaInfo().viewCamera = 0x1d543b0;
        edMoveCharaInfo().eventLock = 0;
        edMoveCharaInfo().chara = w.interiorChara;
        edMoveCharaInfo().inside = 1;
        edMoveCharaInfo().parts = 0x1d4d5f0;
        edMoveCharaInfo().partsNum = w.interiorPartsNum;
        edMoveCharaInfo().eventPoints = w.interiorInfo + 11056;
        edMoveCharaInfo().eventPointsNum = 32;
        edMoveCharaInfo().started = 0;
        EdMoveChara();
        if (w.edDebugCamera && CGamePad_Down(0x1cbc540, 32))
        {
            w.interiorFreeCamera = (w.interiorFreeCamera != 0 ^ 1) & 255;
            CCamera_GetPos(0x1d53ab0, 0x1d54940);
        }
        if (w.interiorFreeCamera)
            CCameraFollow_FollowOff(0x1d53ab0);
        else
        {
            CCameraFollow_FollowOn(0x1d53ab0);
            Pointer<CMainChara> interiorChara(w.interiorChara);
            callAt<void>(Pointer<CCharacterVtbl>(interiorChara->chara.vtable)->getPositionPtr, int(interiorChara.address), int(frame + 0x20));
            CCameraFollow_SetFollow(0x1d53ab0, asFloat(Pointer<FVector>(frame + 0x20)->x), 14.0f + asFloat(Member(FVector, y, frame + 0x24)), asFloat(Member(FVector, z, frame + 0x28)));
            MoveCamera2(0x1d53ab0);
        }
        int systemEvent = edMoveCharaInfo().systemEvent;
        if (systemEvent > 0)
        {
            RunSystemEvent2(systemEvent, 0x1d53ab0);
            return;
        }
        int event = edMoveCharaInfo().event;
        if (event > 0)
        {
            RunEvent2(event, 0x1d53ab0);
            return;
        }
        if (edMoveCharaInfo().started)
            return;
        if (!EdPadDown(64, 1))
            return;
        *Pointer<Quad>(frame + 0x40) = *Pointer<Quad>(0x26a670);
        *Pointer<Quad>(frame + 0x50) = *Pointer<Quad>(0x26a680);
        Pointer<CMainChara> interiorChara2(w.interiorChara);
        callAt<void>(Pointer<CCharacterVtbl>(interiorChara2->chara.vtable)->getPositionPtr, int(interiorChara2.address), int(frame + 0x30));
        Pointer<CMainChara> interiorChara3(w.interiorChara);
        callAt<void>(Pointer<CCharacterVtbl>(interiorChara3->chara.vtable)->getRotationPtr, int(interiorChara3.address), int(frame + 0x50));
        int mapJump = SearchMapJump(frame + 0x30, frame + 0x50);
        if (!mapJump)
            return;
        EdMoveCharaInit();
        *Pointer<uint32_t>(frame + 0x6c) = 0;
        w.interiorDoorWord = 140;
        if (mapJump)
            GetDoorPos(*Pointer<uint32_t>(mapJump + 32), frame + 0x30, frame + 0x50, 0x2a2828, frame + 0x6c);
        Pointer<CMainChara> interiorChara4(w.interiorChara);
        interiorChara4->chara.motionNo = *Pointer<uint32_t>(frame + 0x6c);
        interiorChara4->chara.motionFlags = 6;
        interiorChara4->chara.motionOverride = Float(-1.0f).bits;
        sceVu0CopyVector(0x1d4d5d0, frame + 0x30);
        sceVu0CopyVector(0x1d4d5e0, frame + 0x50);
        Pointer<CMainChara> interiorChara5(w.interiorChara);
        callAt<void>(Pointer<CCharacterVtbl>(interiorChara5->chara.vtable)->setPositionPtr, int(interiorChara5.address), int(0x1d4d5d0));
        Pointer<CMainChara> interiorChara6(w.interiorChara);
        callAt<void>(Pointer<CCharacterVtbl>(interiorChara6->chara.vtable)->setRotationXyz, int(interiorChara6.address), Float(asFloat(editInFixCharaRot().x)), Float(asFloat(editInFixCharaRot().y)), Float(asFloat(editInFixCharaRot().z)));
        Pointer<CMainChara> interiorChara7(w.interiorChara);
        callAt<void>(Pointer<CCharacterVtbl>(interiorChara7->chara.vtable)->step, int(interiorChara7.address));
        Pointer<CMainChara> interiorChara8(w.interiorChara);
        callAt<void>(Pointer<CCharacterVtbl>(interiorChara8->chara.vtable)->clothStep, int(interiorChara8.address), int(-1));
        w.interiorGameMode = 1;
        EdFadeOut(100, 0.0f, 0.0f, 0.0f);
    }

    // int EditInLoop(): an interior's frame by its GameMode: the characters, the camera, the talk and the events, the
    // door out, the map jumps; MainDraw. 99 to leave.
    DC_ROUTINE(0x19c2b0, "EditInLoop__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x19c2d8: goto L19c2d8;
        case 0x19c2e8: goto L19c2e8;
        case 0x19c2fc: goto L19c2fc;
        case 0x19c310: goto L19c310;
        case 0x19c320: goto L19c320;
        case 0x19c348: goto L19c348;
        case 0x19c360: goto L19c360;
        case 0x19c390: goto L19c390;
        case 0x19c3c0: goto L19c3c0;
        case 0x19c3d8: goto L19c3d8;
        case 0x19c430: goto L19c430;
        case 0x19c444: goto L19c444;
        case 0x19c41c: goto L19c41c;
        case 0x19c464: goto L19c464;
        case 0x19c4a4: goto L19c4a4;
        case 0x19c4b0: goto L19c4b0;
        case 0x19c4dc: goto L19c4dc;
        case 0x19c6f4: goto L19c6f4;
        case 0x19c880: goto L19c880;
        case 0x19c8c8: goto L19c8c8;
        case 0x19c590: goto L19c590;
        case 0x19cd94: goto L19cd94;
        case 0x19cbd8: goto L19cbd8;
        case 0x19ccb4: goto L19ccb4;
        case 0x19c4f0: goto L19c4f0;
        case 0x19c4fc: goto L19c4fc;
        case 0x19c534: goto L19c534;
        case 0x19c540: goto L19c540;
        case 0x19c550: goto L19c550;
        case 0x19c508: goto L19c508;
        case 0x19c574: goto L19c574;
        case 0x19c5c0: goto L19c5c0;
        case 0x19c5e0: goto L19c5e0;
        case 0x19c62c: goto L19c62c;
        case 0x19c698: goto L19c698;
        case 0x19c6ac: goto L19c6ac;
        case 0x19c6c0: goto L19c6c0;
        case 0x19c6d4: goto L19c6d4;
        case 0x19c6e0: goto L19c6e0;
        case 0x19c6e8: goto L19c6e8;
        case 0x19c724: goto L19c724;
        case 0x19c738: goto L19c738;
        case 0x19c74c: goto L19c74c;
        case 0x19c768: goto L19c768;
        case 0x19c794: goto L19c794;
        case 0x19c7ac: goto L19c7ac;
        case 0x19c7e4: goto L19c7e4;
        case 0x19c7f0: goto L19c7f0;
        case 0x19c800: goto L19c800;
        case 0x19c7b8: goto L19c7b8;
        case 0x19c850: goto L19c850;
        case 0x19c860: goto L19c860;
        case 0x19c894: goto L19c894;
        case 0x19c8ac: goto L19c8ac;
        case 0x19c8dc: goto L19c8dc;
        case 0x19c928: goto L19c928;
        case 0x19c93c: goto L19c93c;
        case 0x19c950: goto L19c950;
        case 0x19c968: goto L19c968;
        case 0x19c9a0: goto L19c9a0;
        case 0x19c9ac: goto L19c9ac;
        case 0x19c9bc: goto L19c9bc;
        case 0x19c974: goto L19c974;
        case 0x19c9d4: goto L19c9d4;
        case 0x19c9e8: goto L19c9e8;
        case 0x19ca00: goto L19ca00;
        case 0x19ca30: goto L19ca30;
        case 0x19ca44: goto L19ca44;
        case 0x19ca50: goto L19ca50;
        case 0x19ca5c: goto L19ca5c;
        case 0x19ca78: goto L19ca78;
        case 0x19ca94: goto L19ca94;
        case 0x19caa8: goto L19caa8;
        case 0x19cabc: goto L19cabc;
        case 0x19cac4: goto L19cac4;
        case 0x19cb54: goto L19cb54;
        case 0x19cb60: goto L19cb60;
        case 0x19cb78: goto L19cb78;
        case 0x19cbcc: goto L19cbcc;
        case 0x19cc08: goto L19cc08;
        case 0x19cc1c: goto L19cc1c;
        case 0x19cc90: goto L19cc90;
        case 0x19cc9c: goto L19cc9c;
        case 0x19cc28: goto L19cc28;
        case 0x19ccc4: goto L19ccc4;
        case 0x19ccd8: goto L19ccd8;
        case 0x19cce0: goto L19cce0;
        case 0x19ccf0: goto L19ccf0;
        case 0x19cd6c: goto L19cd6c;
        case 0x19cd78: goto L19cd78;
        case 0x19cd08: goto L19cd08;
        case 0x19cdbc: goto L19cdbc;
        case 0x19cdcc: goto L19cdcc;
        case 0x19cde4: goto L19cde4;
        case 0x19cdf4: goto L19cdf4;
        case 0x19ce04: goto L19ce04;
        case 0x19ce14: goto L19ce14;
        case 0x19ce24: goto L19ce24;
        case 0x19ce30: goto L19ce30;
        case 0x19ce88: goto L19ce88;
        case 0x19cea0: goto L19cea0;
        case 0x19ceb0: goto L19ceb0;
        case 0x19cedc: goto L19cedc;
        case 0x19ceec: goto L19ceec;
        case 0x19cf04: goto L19cf04;
        case 0x19cf20: goto L19cf20;
        case 0x19cf4c: goto L19cf4c;
        case 0x19cf5c: goto L19cf5c;
        case 0x19cf8c: goto L19cf8c;
        case 0x19cf98: goto L19cf98;
        case 0x19cfb4: goto L19cfb4;
        case 0x19cfe8: goto L19cfe8;
        case 0x19d000: goto L19d000;
        case 0x19d0ac: goto L19d0ac;
        case 0x19d0bc: goto L19d0bc;
        case 0x19d0e4: goto L19d0e4;
        case 0x19d0f4: goto L19d0f4;
        case 0x19d120: goto L19d120;
        case 0x19d168: goto L19d168;
        case 0x19d188: goto L19d188;
        case 0x19d194: goto L19d194;
        case 0x19d1ec: goto L19d1ec;
        case 0x19d1f8: goto L19d1f8;
        case 0x19d224: goto L19d224;
        case 0x19d254: goto L19d254;
        case 0x19d298: goto L19d298;
        default: break;
        }
        call.open(0x230, saves);
        DC_MEMBER(FloatSaves, f23, call.ram, call.sp() + 0xc) = f[23];
        DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x8) = f[22];
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        if (call.callGuest(8, 0x173640, 0x19c2d8)) // EdSystemMesCheck
            return;
    L19c2d8:
        if (r[2].ud[0] == 0)
        {
            if (call.callGuest(8, 0x173210, 0x19c2e8)) // EdCheckItemOver
                return;
        L19c2e8:
            if (r[2].ud[0] == 0)
                goto L19c304;
        }
        r[4] = {};
        if (call.callGuest(8, 0x1697f0, 0x19c2fc)) // EdSetKeyMode
            return;
    L19c2fc:
        goto L19c310;
    L19c304:
        r[4].ud[0] = 0xffff;
        if (call.callGuest(8, 0x1697f0, 0x19c310)) // EdSetKeyMode
            return;
    L19c310:
        r[4].ud[0] = 0x800;
        r[5].ud[0] = 4;
        if (call.callGuest(8, 0x169990, 0x19c320)) // EdPadDown
            return;
    L19c320:
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = 1;
            w.interiorEvents[1] = r[2].uw[0];
        }
        r[2].ud[0] = 0x40400000;
        f[1] = r[2].uw[0];
        f[0] = w.interiorScale;
        f[12] = bozo::fdiv(call.ctx, f[0], f[1]);
        if (call.callGuest(8, 0x1110b0, 0x19c348)) // fptosi
            return;
    L19c348:
        r[3].ud[0] = sx(w.interiorGameMode);
        r[2].ud[0] = 0xe;
        if (r[3].ud[0] != r[2].ud[0])
        {
            if (call.callGuest(8, 0x16a120, 0x19c360)) // EdCheckViewMode
                return;
        L19c360:
            if (r[2].ud[0] == 0)
            {
                f[13] = 0x40a00000;
                f[0] = 0xffff;
                f[14] = bozo::ps2f::fromInt(f[0]);
                r[2].ud[0] = sx(world().interiorInfo);
                f[12] = DC_FIELD(InteriorInfo, projection, call.ram, r[2].uw[0]);
                if (call.callGuest(8, 0x12d6e0, 0x19c390)) // MGSetRenderInfo
                    return;
            L19c390:
                goto L19c3c0;
            }
            f[12] = 0x44160000;
            f[13] = 0x40800000;
            r[2].ud[0] = 0xffff;
            f[0] = r[2].uw[0];
            f[14] = bozo::ps2f::fromInt(f[0]);
            if (call.callGuest(8, 0x12d6e0, 0x19c3c0)) // MGSetRenderInfo
                return;
        }
    L19c3c0:
        r[4].ud[0] = sx(world().interiorChara);
        r[5].ud[0] = sx(call.sp() + 0x80);
        r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getPositionPtr, call.ram, DC_FIELD(CMainChara, chara.vtable, call.ram, r[4].uw[0]) + 0xa0));
        if (call.callGuest(8, r[25].uw[0], 0x19c3d8))
            return;
    L19c3d8:
        r[3].ud[0] = sx(w.interiorGameMode);
        r[2].ud[0] = 5;
        if (r[3].ud[0] != r[2].ud[0])
        {
            r[2].ud[0] = 7;
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = 6;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    r[2].ud[0] = sx(world().interiorInfo);
                    r[17].ud[0] = sx(r[2].uw[0] + 0xb30);
                    r[16] = {};
                    goto L19c44c;
                    for (;;)
                    {
                    L19c41c:
                        r[4].ud[0] = sx(DC_MEMBER(ObjAnimeSeq, word88, call.ram, r[17].uw[0] + 0x88));
                        if (sd(r[4].ud[0]) <= 0)
                            goto L19c438;
                        if (call.callGuest(8, 0x178050, 0x19c430)) // EdGetMapFlag
                            return;
                    L19c430:
                        if (r[2].ud[0] == 0)
                        {
                        L19c438:
                            r[4] = r[17];
                            if (call.callGuest(8, 0x1661e0, 0x19c444)) // ObjAnimePlay
                                return;
                        }
                    L19c444:
                        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
                        r[17].ud[0] = sx(r[17].uw[0] + 0x90);
                    L19c44c:
                        r[2].ud[0] = sd(r[16].ud[0]) < sd(sx(w.interiorObjAnimes)) ? 1 : 0;
                        if (r[2].ud[0] == 0)
                            break;
                        if (call.checkpoint(32, 0x19c41c))
                            return;
                    }
                    if (call.callGuest(8, 0x19dae0, 0x19c464)) // StepWater
                        return;
                }
            }
        }
    L19c464:
        r[2].ud[0] = sx(w.interiorFreeCamera);
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = sx(w.interiorBoxes);
            if (sd(r[2].ud[0]) > 0)
            {
                r[2].ud[0] = sx(w.interiorGameMode);
                if (r[2].ud[0] == 0)
                {
                    r[1].ud[0] = 0x1d50000;
                    r[4].ud[0] = sx(interiorMapParts(call.ram, 0).frames[0]);
                    r[2].ud[0] = 0x1d50000;
                    r[5].ud[0] = 0x1d53ab0;
                    r[6].ud[0] = sx(world().interiorChara);
                    if (call.callGuest(8, 0x19e520, 0x19c4a4)) // SetCameraPos
                        return;
                }
            }
        }
    L19c4a4:
        r[4] = {};
        if (call.callGuest(8, 0x17cbe0, 0x19c4b0)) // EdSetCharaCursor
            return;
    L19c4b0:
        r[4].ud[0] = sx(w.interiorGameMode);
        r[1].ud[0] = r[4].ud[0] < 0x8 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[3].ud[0] = 0x29b2f0;
            r[2].ud[0] = sx(word(call, (r[4].uw[0] << 2) + r[3].uw[0]));
            {
                const uint32_t target = r[2].uw[0];
                if (call.checkpoint(8, target))
                    return;
                if (call.jump(target))
                    return;
                switch (target)
                {
                case 0x19c4dc: goto L19c4dc;
                case 0x19c6f4: goto L19c6f4;
                case 0x19c880: goto L19c880;
                case 0x19c8c8: goto L19c8c8;
                case 0x19c590: goto L19c590;
                case 0x19cd94: goto L19cd94;
                case 0x19cbd8: goto L19cbd8;
                case 0x19ccb4: goto L19ccb4;
                default: break;
                }
                call.tailCall(target); // none of the cases: dispatched (bozo_call_indirect)
                return;
            }
        L19c4dc:
            r[2].ud[0] = sx(w.interiorEvents[3]);
            if (sd(r[2].ud[0]) > 0)
            {
                if (call.callGuest(8, 0x19dcf0, 0x19c4f0)) // MoveCharacter
                    return;
            }
        L19c4f0:
            r[4].ud[0] = 1;
            if (call.callGuest(8, 0x17cbe0, 0x19c4fc)) // EdSetCharaCursor
                return;
        L19c4fc:
            r[16] = {};
            goto L19c554;
            for (;;)
            {
            L19c508:
                r[3].ud[0] = sx((r[16].uw[0] << 5) + r[16].uw[0]);
                r[3].ud[0] = sx((r[3].uw[0] + (r[3].uw[0] << 2)) << 5);
                r[2].ud[0] = 0x1d20000;
                r[2].ud[0] = 0x1d25b90;
                r[17].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[4] = r[17];
                if (call.callGuest(8, 0x155fb0, 0x19c534)) // CNPCharacter::Step
                    return;
            L19c534:
                r[4] = r[17];
                if (call.callGuest(8, 0x1560f0, 0x19c540)) // CNPCharacter::ShadowStep
                    return;
            L19c540:
                r[4] = r[17];
                r[5] = {};
                if (call.callGuest(8, 0x138e50, 0x19c550)) // CCharacter::ClothStep
                    return;
            L19c550:
                r[16].ud[0] = sx(r[16].uw[0] + 0x1);
            L19c554:
                r[2].ud[0] = sd(r[16].ud[0]) < 10 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x19c508))
                    return;
            }
            r[2].ud[0] = 0x1d50000;
            r[2].ud[0] = 0x1d53ab0;
            w.interiorCamera = r[2].uw[0];
            if (call.callGuest(8, 0x16a120, 0x19c574)) // EdCheckViewMode
                return;
        L19c574:
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = 0x1d50000;
                r[2].ud[0] = 0x1d543b0;
                w.interiorCamera = r[2].uw[0];
                goto L19cd94;
            L19c590:
                r[2].ud[0] = 0x1d50000;
                r[2].ud[0] = 0x1d540b0;
                w.interiorCamera = r[2].uw[0];
                DC_MEMBER(FVector3, x, call.ram, call.sp() + 0x200) = 0;
                DC_MEMBER(FVector3, y, call.ram, call.sp() + 0x204) = 0;
                DC_MEMBER(FVector3, z, call.ram, call.sp() + 0x208) = 0;
                r[4].ud[0] = sx(world().interiorChara);
                r[5].ud[0] = sx(call.sp() + 0x200);
                r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, setVelocity, call.ram, DC_FIELD(CMainChara, chara.vtable, call.ram, r[4].uw[0]) + 0x1c));
                if (call.callGuest(8, r[25].uw[0], 0x19c5c0))
                    return;
            L19c5c0:
                f[0] = w.interiorScale;
                r[1].ud[0] = 0x1d40000;
                edEventInfo(call.ram).nowTime = f[0];
                r[2].ud[0] = 0x1d50000;
                r[4].ud[0] = 0x1d540b0;
                r[5] = {};
                if (call.callGuest(8, 0x197ad0, 0x19c5e0)) // EdEventMode
                    return;
            L19c5e0:
                if (r[2].ud[0] != 0)
                {
                    w.interiorGameMode = 0;
                    r[3].ud[0] = 0x1d50000;
                    w.interiorCamera = 0x1d53ab0;
                    r[3].ud[0] = 7;
                    if (r[2].ud[0] == r[3].ud[0])
                    {
                        r[3].ud[0] = sx(world().mapNo);
                        r[2].ud[0] = 3;
                        if (r[3].ud[0] == r[2].ud[0])
                        {
                            r[2].ud[0] = 0x1d20000;
                            r[4].ud[0] = 0x1d1b500;
                            r[2].ud[0] = 0x2a0000;
                            r[5].ud[0] = 0x29b2c8;
                            if (call.callGuest(8, 0x105420, 0x19c62c)) // strcmp
                                return;
                        L19c62c:
                            if (r[2].ud[0] == 0)
                            {
                                r[2].ud[0] = sx(0xffffffff);
                                gpWord(call, -0x6fc8) = r[2].uw[0];
                            }
                        }
                        r[2].ud[0] = 1;
                        goto L19d29c;
                    }
                    r[3].ud[0] = 8;
                    if (r[2].ud[0] == r[3].ud[0])
                    {
                        r[2].ud[0] = 0x63;
                        goto L19d29c;
                    }
                    r[3].ud[0] = 9;
                    if (r[2].ud[0] == r[3].ud[0])
                    {
                        r[2].ud[0] = 3;
                        w.interiorGameMode = r[2].uw[0];
                    }
                    r[1].ud[0] = 0x1d40000;
                    r[2].ud[0] = sx(edEventInfo(call.ram).resetCamera);
                    if (sd(r[2].ud[0]) < 0)
                    {
                        r[2].ud[0] = 0x1d50000;
                        r[4].ud[0] = 0x1d540b0;
                        r[5].ud[0] = sx(call.sp() + 0x90);
                        if (call.callGuest(8, 0x124670, 0x19c698)) // CCamera::GetPos
                            return;
                    L19c698:
                        r[2].ud[0] = 0x1d50000;
                        r[4].ud[0] = 0x1d540b0;
                        r[5].ud[0] = sx(call.sp() + 0xa0);
                        if (call.callGuest(8, 0x1246a0, 0x19c6ac)) // CCamera::GetRef
                            return;
                    L19c6ac:
                        r[2].ud[0] = 0x1d50000;
                        r[4].ud[0] = 0x1d53ab0;
                        r[5].ud[0] = sx(call.sp() + 0x90);
                        if (call.callGuest(8, 0x124290, 0x19c6c0)) // CCamera::SetPos
                            return;
                    L19c6c0:
                        r[2].ud[0] = 0x1d50000;
                        r[4].ud[0] = 0x1d53ab0;
                        r[5].ud[0] = sx(call.sp() + 0xa0);
                        if (call.callGuest(8, 0x124310, 0x19c6d4)) // CCamera::SetRef
                            return;
                    }
                L19c6d4:
                    w.interiorMapWord = 0;
                }
                if (call.callGuest(8, 0x19e9e0, 0x19c6e0)) // VillagerCollision
                    return;
            L19c6e0:
                if (call.callGuest(8, 0x1987d0, 0x19c6e8)) // EdEventNPCStep
                    return;
            L19c6e8:
                w.interiorEvents[1] = 0;
                goto L19cd94;
            L19c6f4:
                r[2].ud[0] = 0x1d50000;
                r[2].ud[0] = 0x1d53ab0;
                w.interiorCamera = r[2].uw[0];
                DC_MEMBER(FVector3, x, call.ram, call.sp() + 0xb0) = 0;
                DC_MEMBER(FVector3, y, call.ram, call.sp() + 0xb4) = 0;
                DC_MEMBER(FVector3, z, call.ram, call.sp() + 0xb8) = 0;
                r[4].ud[0] = sx(world().interiorChara);
                r[5].ud[0] = sx(call.sp() + 0xb0);
                r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, setVelocity, call.ram, DC_FIELD(CMainChara, chara.vtable, call.ram, r[4].uw[0]) + 0x1c));
                if (call.callGuest(8, r[25].uw[0], 0x19c724))
                    return;
            L19c724:
                r[4].ud[0] = sx(world().interiorChara);
                r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, step, call.ram, DC_FIELD(CMainChara, chara.vtable, call.ram, r[4].uw[0]) + 0x8));
                if (call.callGuest(8, r[25].uw[0], 0x19c738))
                    return;
            L19c738:
                r[4].ud[0] = sx(world().interiorChara);
                r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, shadowStep, call.ram, DC_FIELD(CMainChara, chara.vtable, call.ram, r[4].uw[0]) + 0x90));
                if (call.callGuest(8, r[25].uw[0], 0x19c74c))
                    return;
            L19c74c:
                r[4].ud[0] = sx(world().interiorChara);
                r[2].ud[0] = 0x1d50000;
                r[5].ud[0] = 0x1d4d5d0;
                r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, setPositionPtr, call.ram, DC_FIELD(CMainChara, chara.vtable, call.ram, r[4].uw[0]) + 0x14));
                if (call.callGuest(8, r[25].uw[0], 0x19c768))
                    return;
            L19c768:
                r[4].ud[0] = sx(world().interiorChara);
                r[1].ud[0] = 0x1d50000;
                f[12] = editInFixCharaRot(call.ram).x;
                r[1].ud[0] = 0x1d50000;
                f[13] = editInFixCharaRot(call.ram).y;
                r[1].ud[0] = 0x1d50000;
                f[14] = editInFixCharaRot(call.ram).z;
                r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, setRotationXyz, call.ram, DC_FIELD(CMainChara, chara.vtable, call.ram, r[4].uw[0]) + 0x30));
                if (call.callGuest(8, r[25].uw[0], 0x19c794))
                    return;
            L19c794:
                r[4].ud[0] = sx(world().interiorChara);
                r[5] = {};
                r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, clothStep, call.ram, DC_FIELD(CMainChara, chara.vtable, call.ram, r[4].uw[0]) + 0x94));
                if (call.callGuest(8, r[25].uw[0], 0x19c7ac))
                    return;
            L19c7ac:
                r[16] = {};
                goto L19c804;
                for (;;)
                {
                L19c7b8:
                    r[3].ud[0] = sx((r[16].uw[0] << 5) + r[16].uw[0]);
                    r[3].ud[0] = sx((r[3].uw[0] + (r[3].uw[0] << 2)) << 5);
                    r[2].ud[0] = 0x1d20000;
                    r[2].ud[0] = 0x1d25b90;
                    r[17].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[4] = r[17];
                    if (call.callGuest(8, 0x155fb0, 0x19c7e4)) // CNPCharacter::Step
                        return;
                L19c7e4:
                    r[4] = r[17];
                    if (call.callGuest(8, 0x1560f0, 0x19c7f0)) // CNPCharacter::ShadowStep
                        return;
                L19c7f0:
                    r[4] = r[17];
                    r[5] = {};
                    if (call.callGuest(8, 0x138e50, 0x19c800)) // CCharacter::ClothStep
                        return;
                L19c800:
                    r[16].ud[0] = sx(r[16].uw[0] + 0x1);
                L19c804:
                    r[2].ud[0] = sd(r[16].ud[0]) < 10 ? 1 : 0;
                    if (r[2].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x19c7b8))
                        return;
                }
                r[2].ud[0] = sx(w.interiorDoorWord);
                w.interiorDoorWord = r[2].uw[0] - 0x1;
                r[3].ud[0] = sx(w.interiorDoorWord);
                r[2].ud[0] = 0x64;
                if (r[3].ud[0] == r[2].ud[0])
                {
                    r[2].ud[0] = sx(gpWord(call, -0x6fc8));
                    if (sd(r[2].ud[0]) >= 0)
                    {
                        r[4].ud[0] = sx(world().interiorChara);
                        r[5].ud[0] = sx(call.sp() + 0xc0);
                        r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getPositionPtr, call.ram, DC_FIELD(CMainChara, chara.vtable, call.ram, r[4].uw[0]) + 0xa0));
                        if (call.callGuest(8, r[25].uw[0], 0x19c850))
                            return;
                    L19c850:
                        r[4].ud[0] = sx(gpWord(call, -0x6fc8));
                        r[5].ud[0] = sx(call.sp() + 0xc0);
                        if (call.callGuest(8, 0x172100, 0x19c860)) // EdDoorOpenSe
                            return;
                    }
                }
            L19c860:
                r[2].ud[0] = sx(w.interiorDoorWord);
                if (sd(r[2].ud[0]) < 0)
                {
                    w.interiorDoorWord = 0;
                    r[2].ud[0] = 2;
                    w.interiorGameMode = r[2].uw[0];
                    goto L19cd94;
                L19c880:
                    r[2].ud[0] = 0x1d50000;
                    r[2].ud[0] = 0x1d53ab0;
                    w.interiorCamera = r[2].uw[0];
                    if (call.callGuest(8, 0x171ad0, 0x19c894)) // EdStopSoundSrc
                        return;
                L19c894:
                    r[1].ud[0] = 0x1d40000;
                    r[2].ud[0] = sx(edEventInfo(call.ram).mapJumpBgmStop);
                    if (r[2].ud[0] != 0)
                    {
                        if (call.callGuest(8, 0x159c50, 0x19c8ac)) // SndBgmFadeOutStop
                            return;
                    L19c8ac:
                    }
                    else
                    {
                        r[2].ud[0] = sx(0xffffffff);
                        world().edBeforeInBgm = r[2].uw[0];
                    }
                    r[2].ud[0] = 1;
                    goto L19d29c;
                L19c8c8:
                    r[2].ud[0] = 0x1d50000;
                    r[2].ud[0] = 0x1d53ab0;
                    w.interiorCamera = r[2].uw[0];
                    if (call.callGuest(8, 0x16a120, 0x19c8dc)) // EdCheckViewMode
                        return;
                L19c8dc:
                    if (r[2].ud[0] != 0)
                    {
                        r[2].ud[0] = 0x1d50000;
                        r[2].ud[0] = 0x1d543b0;
                        w.interiorCamera = r[2].uw[0];
                    }
                    r[3].ud[0] = sx(world().interiorChara);
                    DC_FIELD(CMainChara, chara.motionNo, call.ram, r[3].uw[0]) = 0;
                    DC_FIELD(CMainChara, chara.motionFlags, call.ram, r[3].uw[0]) = 0;
                    r[2].ud[0] = 0xffffffffbf800000ull;
                    DC_FIELD(CMainChara, chara.motionOverride, call.ram, r[3].uw[0]) = r[2].uw[0];
                    DC_MEMBER(FVector3, x, call.ram, call.sp() + 0x210) = 0;
                    DC_MEMBER(FVector3, y, call.ram, call.sp() + 0x214) = 0;
                    DC_MEMBER(FVector3, z, call.ram, call.sp() + 0x218) = 0;
                    r[4].ud[0] = sx(world().interiorChara);
                    r[5].ud[0] = sx(call.sp() + 0x210);
                    r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, setVelocity, call.ram, DC_FIELD(CMainChara, chara.vtable, call.ram, r[4].uw[0]) + 0x1c));
                    if (call.callGuest(8, r[25].uw[0], 0x19c928))
                        return;
                L19c928:
                    r[4].ud[0] = sx(world().interiorChara);
                    r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, step, call.ram, DC_FIELD(CMainChara, chara.vtable, call.ram, r[4].uw[0]) + 0x8));
                    if (call.callGuest(8, r[25].uw[0], 0x19c93c))
                        return;
                L19c93c:
                    r[4].ud[0] = sx(world().interiorChara);
                    r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, shadowStep, call.ram, DC_FIELD(CMainChara, chara.vtable, call.ram, r[4].uw[0]) + 0x90));
                    if (call.callGuest(8, r[25].uw[0], 0x19c950))
                        return;
                L19c950:
                    r[4].ud[0] = sx(world().interiorChara);
                    r[5] = {};
                    r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, clothStep, call.ram, DC_FIELD(CMainChara, chara.vtable, call.ram, r[4].uw[0]) + 0x94));
                    if (call.callGuest(8, r[25].uw[0], 0x19c968))
                        return;
                L19c968:
                    r[16] = {};
                    goto L19c9c0;
                    for (;;)
                    {
                    L19c974:
                        r[3].ud[0] = sx((r[16].uw[0] << 5) + r[16].uw[0]);
                        r[3].ud[0] = sx((r[3].uw[0] + (r[3].uw[0] << 2)) << 5);
                        r[2].ud[0] = 0x1d20000;
                        r[2].ud[0] = 0x1d25b90;
                        r[17].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                        r[4] = r[17];
                        if (call.callGuest(8, 0x155fb0, 0x19c9a0)) // CNPCharacter::Step
                            return;
                    L19c9a0:
                        r[4] = r[17];
                        if (call.callGuest(8, 0x1560f0, 0x19c9ac)) // CNPCharacter::ShadowStep
                            return;
                    L19c9ac:
                        r[4] = r[17];
                        r[5] = {};
                        if (call.callGuest(8, 0x138e50, 0x19c9bc)) // CCharacter::ClothStep
                            return;
                    L19c9bc:
                        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
                    L19c9c0:
                        r[2].ud[0] = sd(r[16].ud[0]) < 10 ? 1 : 0;
                        if (r[2].ud[0] == 0)
                            break;
                        if (call.checkpoint(32, 0x19c974))
                            return;
                    }
                    if (call.callGuest(8, 0x199070, 0x19c9d4)) // EdNowTalkChara
                        return;
                L19c9d4:
                    r[16] = r[2];
                    r[4].ud[0] = sx(world().interiorChara);
                    r[5] = r[16];
                    if (call.callGuest(8, 0x156bb0, 0x19c9e8)) // CObject::GetDistance
                        return;
                L19c9e8:
                    f[20] = f[0];
                    r[4].ud[0] = sx(world().interiorChara);
                    r[5] = r[16];
                    r[6].ud[0] = sx(call.sp() + 0xd0);
                    if (call.callGuest(8, 0x156c10, 0x19ca00)) // CObject::GetDir
                        return;
                L19ca00:
                    f[0] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0xd4);
                    f[1] = bozo::fadd(call.ctx, bozo::fadd(call.ctx, gpWord(call, -0x7e30), word(call, r[16].uw[0] + 0xb4)), f[0]);
                    r[2].ud[0] = sx(world().interiorChara);
                    f[0] = DC_FIELD(CMainChara, chara.shopTalkScale, call.ram, r[2].uw[0]) ^ 0x80000000;
                    f[12] = bozo::fadd(call.ctx, f[0], f[1]);
                    f[13] = f[20];
                    if (call.callGuest(8, 0x11dd40, 0x19ca30)) // atan2f
                        return;
                L19ca30:
                    f[20] = f[0] ^ 0x80000000;
                    f[12] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0xd0);
                    f[13] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0xd8);
                    if (call.callGuest(8, 0x11dd40, 0x19ca44)) // atan2f
                        return;
                L19ca44:
                    f[21] = f[0];
                    if (call.callGuest(8, 0x16a130, 0x19ca50)) // EdAGetViewAngleH
                        return;
                L19ca50:
                    f[22] = f[0];
                    if (call.callGuest(8, 0x16a140, 0x19ca5c)) // EdAGetViewAngleV
                        return;
                L19ca5c:
                    f[23] = f[0];
                    f[12] = f[22];
                    f[13] = f[21];
                    f[14] = gpWord(call, -0x7d6c);
                    r[4] = {};
                    if (call.callGuest(8, 0x1239d0, 0x19ca78)) // AngleInterpolate
                        return;
                L19ca78:
                    f[22] = f[0];
                    f[12] = f[23];
                    f[13] = f[20];
                    f[14] = gpWord(call, -0x7e10);
                    r[4] = {};
                    if (call.callGuest(8, 0x1239d0, 0x19ca94)) // AngleInterpolate
                        return;
                L19ca94:
                    f[23] = f[0];
                    f[12] = f[22];
                    f[13] = f[23];
                    if (call.callGuest(8, 0x16a150, 0x19caa8)) // EdASetViewAngle
                        return;
                L19caa8:
                    r[2].ud[0] = 0x1d50000;
                    r[4].ud[0] = 0x1d543b0;
                    r[5].ud[0] = sx(world().interiorChara);
                    if (call.callGuest(8, 0x169ff0, 0x19cabc)) // EdEyeCamera
                        return;
                L19cabc:
                    if (call.callGuest(8, 0x16a120, 0x19cac4)) // EdCheckViewMode
                        return;
                L19cac4:
                    if (r[2].ud[0] != 0)
                    {
                        f[1] = bozo::fsub(call.ctx, f[22], f[21]);
                        f[0] = 0;
                        {
                            const bool c = bozo::ps2f::lt(f[1], f[0]);
                            call.leaveCondition(c);
                            if (!c)
                                goto L19caf4;
                        }
                        f[1] = f[1] ^ 0x80000000;
                    L19caf4:
                        f[0] = gpWord(call, -0x7f5c);
                        {
                            const bool c = bozo::ps2f::lt(f[1], f[0]);
                            call.leaveCondition(c);
                            if (!c)
                                goto L19cd94;
                        }
                        f[1] = bozo::fsub(call.ctx, f[23], f[20]);
                        f[0] = 0;
                        {
                            const bool c = bozo::ps2f::lt(f[1], f[0]);
                            call.leaveCondition(c);
                            if (!c)
                                goto L19cb30;
                        }
                        f[1] = f[1] ^ 0x80000000;
                    L19cb30:
                        f[0] = gpWord(call, -0x7f5c);
                        {
                            const bool c = bozo::ps2f::lt(f[1], f[0]);
                            call.leaveCondition(c);
                            if (!c)
                                goto L19cd94;
                        }
                    }
                    f[12] = f[21];
                    f[13] = f[20];
                    if (call.callGuest(8, 0x16a150, 0x19cb54)) // EdASetViewAngle
                        return;
                L19cb54:
                    word(call, call.sp() + 0x22c) = 0;
                    if (call.callGuest(8, 0x16a120, 0x19cb60)) // EdCheckViewMode
                        return;
                L19cb60:
                    r[4].ud[0] = sx(world().interiorChara);
                    r[5] = {};
                    r[6] = r[2];
                    r[7].ud[0] = sx(call.sp() + 0x22c);
                    if (call.callGuest(8, 0x199090, 0x19cb78)) // EdTalkMode
                        return;
                L19cb78:
                    if (r[2].ud[0] != 0)
                    {
                        r[3].ud[0] = 2;
                        if (r[2].ud[0] == r[3].ud[0])
                        {
                            r[3].ud[0] = 3;
                            w.interiorEvents[0] = r[3].uw[0];
                        }
                        r[3].ud[0] = 3;
                        if (r[2].ud[0] == r[3].ud[0])
                        {
                            r[3].ud[0] = 4;
                            w.interiorEvents[0] = r[3].uw[0];
                        }
                        r[3].ud[0] = 4;
                        if (r[2].ud[0] == r[3].ud[0])
                        {
                            r[4].ud[0] = sx(word(call, call.sp() + 0x22c));
                            if (sd(r[4].ud[0]) > 0)
                            {
                                r[5].ud[0] = sx(w.interiorCamera);
                                if (call.callGuest(8, 0x19bc40, 0x19cbcc)) // RunEvent
                                    return;
                            }
                        }
                    L19cbcc:
                        w.interiorGameMode = 0;
                        goto L19cd94;
                    L19cbd8:
                        r[3].ud[0] = sx(world().interiorChara);
                        DC_FIELD(CMainChara, chara.motionNo, call.ram, r[3].uw[0]) = DC_FIELD(CMainChara, chara.motionNo, call.ram, r[3].uw[0]);
                        DC_FIELD(CMainChara, chara.motionFlags, call.ram, r[3].uw[0]) = 1;
                        r[2].ud[0] = 0xffffffffbf800000ull;
                        DC_FIELD(CMainChara, chara.motionOverride, call.ram, r[3].uw[0]) = r[2].uw[0];
                        r[4].ud[0] = sx(world().interiorChara);
                        r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, step, call.ram, DC_FIELD(CMainChara, chara.vtable, call.ram, r[4].uw[0]) + 0x8));
                        if (call.callGuest(8, r[25].uw[0], 0x19cc08))
                            return;
                    L19cc08:
                        r[4].ud[0] = sx(world().interiorChara);
                        r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, shadowStep, call.ram, DC_FIELD(CMainChara, chara.vtable, call.ram, r[4].uw[0]) + 0x90));
                        if (call.callGuest(8, r[25].uw[0], 0x19cc1c))
                            return;
                    L19cc1c:
                        r[16] = {};
                        goto L19cca0;
                        for (;;)
                        {
                        L19cc28:
                            r[3].ud[0] = sx((r[16].uw[0] << 5) + r[16].uw[0]);
                            r[4].ud[0] = sx((r[3].uw[0] + (r[3].uw[0] << 2)) << 5);
                            r[2].ud[0] = 0x1d20000;
                            r[3].ud[0] = sx(0x1d267f8u + r[4].uw[0]);
                            DC_MEMBER(CNPCharacter, motionNo, call.ram, r[3].uw[0]) = DC_MEMBER(CNPCharacter, motionNo, call.ram, r[3].uw[0]);
                            r[2].ud[0] = 0x1d20000;
                            r[2].ud[0] = sx(0x1d267f4u + r[4].uw[0]);
                            DC_MEMBER(CNPCharacter, motionFlags, call.ram, r[2].uw[0]) = 1;
                            r[3].ud[0] = 0xffffffffbf800000ull;
                            r[2].ud[0] = 0x1d20000;
                            r[2].ud[0] = sx(0x1d267f0u + r[4].uw[0]);
                            DC_MEMBER(CNPCharacter, motionOverride, call.ram, r[2].uw[0]) = r[3].uw[0];
                            r[2].ud[0] = 0x1d20000;
                            r[2].ud[0] = 0x1d25b90;
                            r[17].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
                            r[4] = r[17];
                            if (call.callGuest(8, 0x155fb0, 0x19cc90)) // CNPCharacter::Step
                                return;
                        L19cc90:
                            r[4] = r[17];
                            if (call.callGuest(8, 0x1560f0, 0x19cc9c)) // CNPCharacter::ShadowStep
                                return;
                        L19cc9c:
                            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
                        L19cca0:
                            r[2].ud[0] = sd(r[16].ud[0]) < 10 ? 1 : 0;
                            if (r[2].ud[0] == 0)
                                break;
                            if (call.checkpoint(32, 0x19cc28))
                                return;
                        }
                        goto L19cd94;
                    L19ccb4:
                        r[2].ud[0] = sx(0xffffffff);
                        w.mapEscape = r[2].uw[0];
                        if (call.callGuest(8, 0x172f80, 0x19ccc4)) // EdMenuMode
                            return;
                    L19ccc4:
                        if (r[2].ud[0] != 0)
                        {
                            w.interiorGameMode = 0;
                            if (call.callGuest(8, 0x172f30, 0x19ccd8)) // EdExitMenu
                                return;
                        L19ccd8:
                            if (call.callGuest(8, 0x1f3fd0, 0x19cce0)) // GetInteriorOutFlag
                                return;
                        L19cce0:
                            if (r[2].ud[0] != 0)
                            {
                                if (call.callGuest(8, 0x169d80, 0x19ccf0)) // EdViewModeOff
                                    return;
                            L19ccf0:
                                r[2].ud[0] = 1;
                                goto L19d29c;
                            }
                            r[16] = {};
                            goto L19cd7c;
                            for (;;)
                            {
                            L19cd08:
                                r[3].ud[0] = sx((r[16].uw[0] << 5) + r[16].uw[0]);
                                r[4].ud[0] = sx((r[3].uw[0] + (r[3].uw[0] << 2)) << 5);
                                r[2].ud[0] = 0x1d20000;
                                r[3].ud[0] = sx(0x1d267f8u + r[4].uw[0]);
                                DC_MEMBER(CNPCharacter, motionNo, call.ram, r[3].uw[0]) = DC_MEMBER(CNPCharacter, motionNo, call.ram, r[3].uw[0]);
                                r[2].ud[0] = 0x1d20000;
                                r[2].ud[0] = sx(0x1d267f4u + r[4].uw[0]);
                                DC_MEMBER(CNPCharacter, motionFlags, call.ram, r[2].uw[0]) = 0;
                                r[3].ud[0] = 0xffffffffbf800000ull;
                                r[2].ud[0] = 0x1d20000;
                                r[2].ud[0] = sx(0x1d267f0u + r[4].uw[0]);
                                DC_MEMBER(CNPCharacter, motionOverride, call.ram, r[2].uw[0]) = r[3].uw[0];
                                r[2].ud[0] = 0x1d20000;
                                r[2].ud[0] = 0x1d25b90;
                                r[17].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
                                r[4] = r[17];
                                if (call.callGuest(8, 0x155fb0, 0x19cd6c)) // CNPCharacter::Step
                                    return;
                            L19cd6c:
                                r[4] = r[17];
                                if (call.callGuest(8, 0x1560f0, 0x19cd78)) // CNPCharacter::ShadowStep
                                    return;
                            L19cd78:
                                r[16].ud[0] = sx(r[16].uw[0] + 0x1);
                            L19cd7c:
                                r[2].ud[0] = sd(r[16].ud[0]) < 10 ? 1 : 0;
                                if (r[2].ud[0] == 0)
                                    break;
                                if (call.checkpoint(32, 0x19cd08))
                                    return;
                            }
                            r[2] = {};
                            goto L19d29c;
                        }
                    }
                }
            }
        }
    L19cd94:
        r[1].ud[0] = 0x1d40000;
        r[2].ud[0] = sx(edEventInfo(call.ram).lightChanged);
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = 0x1d40000;
            r[4].ud[0] = 0x1d3d500;
            r[2].ud[0] = 0x1d40000;
            r[5].ud[0] = 0x1d3d540;
            if (call.callGuest(8, 0x12dc20, 0x19cdbc)) // MGSetPLight
                return;
        L19cdbc:
            r[2].ud[0] = 0x1d40000;
            r[4].ud[0] = 0x1d3d580;
            if (call.callGuest(8, 0x12dd00, 0x19cdcc)) // MGSetAmbient
                return;
        }
    L19cdcc:
        r[4].ud[0] = sx(w.interiorCamera);
        r[5].ud[0] = 1;
        r[25].ud[0] = sx(DC_MEMBER(CCameraVtbl, step, call.ram, DC_FIELD(CCamera, vtable, call.ram, r[4].uw[0]) + 0x8));
        if (call.callGuest(8, r[25].uw[0], 0x19cde4))
            return;
    L19cde4:
        r[4].ud[0] = sx(w.interiorCamera);
        r[5].ud[0] = sx(call.sp() + 0x40);
        if (call.callGuest(8, 0x1243e0, 0x19cdf4)) // CCamera::GetCameraMatrix
            return;
    L19cdf4:
        r[4].ud[0] = sx(w.interiorCamera);
        r[5].ud[0] = sx(call.sp() + 0xe0);
        if (call.callGuest(8, 0x124670, 0x19ce04)) // CCamera::GetPos
            return;
    L19ce04:
        r[4].ud[0] = sx(w.interiorCamera);
        r[5].ud[0] = sx(call.sp() + 0xf0);
        if (call.callGuest(8, 0x1243a0, 0x19ce14)) // CCamera::GetDir
            return;
    L19ce14:
        r[4].ud[0] = sx(call.sp() + 0x40);
        r[5].ud[0] = sx(call.sp() + 0xe0);
        if (call.callGuest(8, 0x12dfa0, 0x19ce24)) // MGSetViewMatrix
            return;
    L19ce24:
        r[4] = {};
        goto L19ce60;
        for (;;)
        {
        L19ce30:
            r[3].ud[0] = sx((r[4].uw[0] << 3) - r[4].uw[0]);
            r[2].ud[0] = 0x1d50000;
            r[3].ud[0] = sx(0x1d4d5f0u + (((r[3].uw[0] << 2) - r[3].uw[0]) << 5));
            r[2].ud[0] = sx((r[4].uw[0] << 2) + call.sp());
            word(call, r[2].uw[0] + 0x100) = r[3].uw[0];
            r[4].ud[0] = sx(r[4].uw[0] + 0x1);
        L19ce60:
            r[5].ud[0] = sx(world().interiorPartsNum);
            r[2].ud[0] = sd(r[4].ud[0]) < sd(r[5].ud[0]) ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x19ce30))
                return;
        }
        f[12] = w.interiorScale;
        r[4].ud[0] = sx(call.sp() + 0x100);
        r[6].ud[0] = sx(call.sp() + 0xe0);
        r[7].ud[0] = sx(call.sp() + 0xf0);
        if (call.callGuest(8, 0x171d20, 0x19ce88)) // EdSetSoundSrcVol
            return;
    L19ce88:
        r[3].ud[0] = sx(w.interiorGameMode);
        r[2].ud[0] = 7;
        if (r[3].ud[0] != r[2].ud[0])
        {
            if (call.callGuest(8, 0x19d2d0, 0x19cea0)) // MainDraw
                return;
        L19cea0:
        }
        else
        {
            if (call.callGuest(8, 0x189860, 0x19ceb0)) // EdFadeInOut
                return;
        }
    L19ceb0:
        r[3].ud[0] = sx(w.interiorGameMode);
        r[2].ud[0] = 6;
        if (r[3].ud[0] == r[2].ud[0])
        {
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = 0x29b2d0;
            r[6].ud[0] = sx(0xffffffff);
            if (call.callGuest(8, 0x1312d0, 0x19cedc)) // CTextureManager::GetTexture
                return;
        L19cedc:
            r[4].ud[0] = sx(w.interiorCamera);
            r[5] = r[2];
            if (call.callGuest(8, 0x172d30, 0x19ceec)) // EdInitModeFinish
                return;
        L19ceec:
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = 7;
                w.interiorGameMode = r[2].uw[0];
            }
        }
        if (call.callGuest(8, 0x173e70, 0x19cf04)) // EdSaveFrameImageTask
            return;
    L19cf04:
        r[2].ud[0] = sx(w.interiorGameMode);
        if (r[2].ud[0] == 0)
        {
            r[4].ud[0] = 0x10;
            r[5].ud[0] = 1;
            if (call.callGuest(8, 0x169990, 0x19cf20)) // EdPadDown
                return;
        L19cf20:
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = sx(w.interiorEvents[3]);
                r[1].ud[0] = sd(r[2].ud[0]) < 2 ? 1 : 0;
                if (r[1].ud[0] == 0)
                    goto L19cf64;
            }
            r[2].ud[0] = sx(w.interiorEvents[0]);
            if (r[2].ud[0] == 0)
            {
                if (call.callGuest(8, 0x160110, 0x19cf4c)) // SystemMesCheck
                    return;
            L19cf4c:
                if (r[2].ud[0] != 0)
                    goto L19cfbc;
                if (call.callGuest(8, 0x173210, 0x19cf5c)) // EdCheckItemOver
                    return;
            L19cf5c:
                if (r[2].ud[0] == 0)
                    goto L19cfbc;
            }
        L19cf64:
            r[16].ud[0] = 2;
            r[5].ud[0] = sx(w.interiorEvents[0]);
            if (r[5].ud[0] != 0)
            {
                r[16] = r[5];
                w.interiorEvents[0] = 0;
                r[2].ud[0] = 0x2a0000;
                r[4].ud[0] = 0x29b2e0;
                if (call.callGuest(8, 0x104698, 0x19cf8c)) // printf
                    return;
            }
        L19cf8c:
            r[4] = r[16];
            if (call.callGuest(8, 0x172cd0, 0x19cf98)) // EdInitMenu
                return;
        L19cf98:
            if (r[2].ud[0] != 0)
            {
                r[4].ud[0] = 1;
                r[5].ud[0] = sx(0xffffffff);
                r[6] = {};
                if (call.callGuest(8, 0x15a6b0, 0x19cfb4)) // SndSePlay
                    return;
            L19cfb4:
                r[2].ud[0] = 6;
                w.interiorGameMode = r[2].uw[0];
            }
        }
    L19cfbc:
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(w.interiorEventClearDelaySet));
        if (r[2].ud[0] == 0)
        {
            w.interiorEventClearDelay = 0;
            r[2].ud[0] = 1;
            w.interiorEventClearDelaySet = static_cast<uint8_t>(r[2].uw[0]);
        }
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x80;
        if (call.callGuest(8, 0x12b8b0, 0x19cfe8)) // CGamePad::Down2
            return;
    L19cfe8:
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = 4;
            w.interiorEventClearDelay = r[2].uw[0];
            if (call.callGuest(8, 0x197810, 0x19d000)) // EdEventAllClear
                return;
        L19d000:
            world().simpleEvent = 0;
        }
        r[2].ud[0] = sx(w.interiorEventClearDelay);
        w.interiorEventClearDelay = r[2].uw[0] - 0x1;
        r[2].ud[0] = sx(w.interiorEventClearDelay);
        if (sd(r[2].ud[0]) < 0)
        {
            w.interiorEventClearDelay = 0;
        }
        r[3].ud[0] = sx(w.interiorEventClearDelay);
        r[2].ud[0] = 1;
        if (r[3].ud[0] == r[2].ud[0])
        {
            r[2].ud[0] = 0x96;
            world().interiorStartEvent = r[2].uw[0];
        }
        r[3].ud[0] = sx(w.interiorGameMode);
        r[2].ud[0] = 4;
        if (r[3].ud[0] != r[2].ud[0])
        {
            r[3].ud[0] = sx(world().interiorChara);
            r[2].ud[0] = sx(DC_FIELD(CMainChara, word11D0, call.ram, r[3].uw[0]));
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CMainChara, eventNo, call.ram, r[3].uw[0])));
                if (sd(r[2].ud[0]) > 0)
                {
                    world().interiorStartEvent = r[2].uw[0];
                }
            }
        }
        r[2].ud[0] = sx(gpWord(call, -0x78d0));
        if (r[2].ud[0] != 0)
        {
            r[3].ud[0] = sx(world().interiorStartEvent);
            if (sd(r[3].ud[0]) <= 0)
            {
                r[2].ud[0] = sx(world().interiorSystemEvent);
                if (sd(r[2].ud[0]) <= 0)
                    goto L19d140;
            }
            r[4].ud[0] = sx(world().interiorSystemEvent);
            if (sd(r[4].ud[0]) > 0)
            {
                r[6].ud[0] = sx(world().edSystemEventData);
                r[2].ud[0] = 0x1d20000;
                r[5].ud[0] = 0x1d1b350;
                if (call.callGuest(8, 0x1973b0, 0x19d0ac)) // EdEventInit
                    return;
            L19d0ac:
                if (r[2].ud[0] == 0)
                    goto L19d12c;
                if (call.callGuest(8, 0x1781d0, 0x19d0bc)) // EdInitMesParam
                    return;
            L19d0bc:
                r[2].ud[0] = 4;
                w.interiorGameMode = r[2].uw[0];
            }
            else
            {
                r[6].ud[0] = sx(world().edEventData);
                r[4] = r[3];
                r[2].ud[0] = 0x1d20000;
                r[5].ud[0] = 0x1d1b350;
                if (call.callGuest(8, 0x1973b0, 0x19d0e4)) // EdEventInit
                    return;
            L19d0e4:
                if (r[2].ud[0] != 0)
                {
                    if (call.callGuest(8, 0x1781d0, 0x19d0f4)) // EdInitMesParam
                        return;
                L19d0f4:
                    r[2].ud[0] = 4;
                    w.interiorGameMode = r[2].uw[0];
                    goto L19d12c;
                }
                r[1].ud[0] = 0x1d40000;
                r[3].ud[0] = sx(edEventInfo(call.ram).result);
                r[2].ud[0] = 9;
                if (r[3].ud[0] == r[2].ud[0])
                {
                    if (call.callGuest(8, 0x1781d0, 0x19d120)) // EdInitMesParam
                        return;
                L19d120:
                    r[2].ud[0] = 3;
                    w.interiorGameMode = r[2].uw[0];
                    world().simpleEvent = 0;
                }
            }
        L19d12c:
            r[2].ud[0] = sx(0xffffffff);
            world().interiorStartEvent = r[2].uw[0];
            world().interiorSystemEvent = r[2].uw[0];
        }
        else
        {
        L19d140:
            world().simpleEvent = 0;
        }
        r[3].ud[0] = sx(w.interiorGameMode);
        r[2].ud[0] = 5;
        if (r[3].ud[0] == r[2].ud[0])
        {
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = 0x800;
            if (call.callGuest(8, 0x12b870, 0x19d168)) // CGamePad::Down
                return;
        L19d168:
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = sx(w.interiorReturnMode);
                w.interiorGameMode = r[2].uw[0];
                r[4].ud[0] = 2;
                r[5].ud[0] = sx(0xffffffff);
                if (call.callGuest(8, 0x18a110, 0x19d188)) // EdSePlay
                    return;
            L19d188:
                r[4].ud[0] = 1;
                if (call.callGuest(8, 0x140f20, 0x19d194)) // PlayTimeCountFlag
                    return;
            L19d194:
                goto L19d1f8;
            }
        }
        r[3].ud[0] = sx(w.interiorGameMode);
        r[2].ud[0] = 4;
        if (r[3].ud[0] != r[2].ud[0])
        {
            r[2].ud[0] = sx(w.interiorEvents[1]);
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = sx(w.interiorEvents[3]);
                r[1].ud[0] = sd(r[2].ud[0]) < 2 ? 1 : 0;
                if (r[1].ud[0] == 0)
                {
                    if (r[3].ud[0] == 0)
                    {
                        w.interiorReturnMode = r[3].uw[0];
                        r[2].ud[0] = 5;
                        w.interiorGameMode = r[2].uw[0];
                        r[4].ud[0] = 1;
                        r[5].ud[0] = sx(0xffffffff);
                        if (call.callGuest(8, 0x18a110, 0x19d1ec)) // EdSePlay
                            return;
                    L19d1ec:
                        r[4] = {};
                        if (call.callGuest(8, 0x140f20, 0x19d1f8)) // PlayTimeCountFlag
                            return;
                    }
                }
            }
        }
    L19d1f8:
        w.interiorEvents[1] = 0;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(w.interiorJumpResultSet));
        if (r[2].ud[0] == 0)
        {
            w.interiorJumpResult = 0;
            r[2].ud[0] = 1;
            w.interiorJumpResultSet = static_cast<uint8_t>(r[2].uw[0]);
        }
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        if (call.callGuest(8, 0x12b430, 0x19d224)) // CGamePad::AllOn
            return;
    L19d224:
        if (r[2].ud[0] != 0)
        {
            w.interiorEvents[2] = 0;
        }
        r[3].ud[0] = sx(w.interiorJumpResult);
        r[2].ud[0] = 1;
        if (r[3].ud[0] == r[2].ud[0])
        {
            w.interiorJumpResult = 0;
            r[4].ud[0] = 0x320;
            r[5].ud[0] = sx(0xffffffff);
            if (call.callGuest(8, 0x141d30, 0x19d254)) // MapJump
                return;
        L19d254:
            r[2].ud[0] = 0x63;
        }
        else
        {
            w.interiorJumpResult = r[3].uw[0] - 0x1;
            r[2].ud[0] = sx(w.interiorJumpResult);
            if (sd(r[2].ud[0]) < 0)
            {
                w.interiorJumpResult = 0;
            }
            r[2].ud[0] = sx(w.interiorEvents[2]);
            w.interiorEvents[2] = r[2].uw[0] + 0x1;
            r[2].ud[0] = sx(w.interiorEvents[3]);
            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
            w.interiorEvents[3] = r[2].uw[0];
            if (call.callGuest(8, 0x159350, 0x19d298)) // SndStep
                return;
        L19d298:
            r[2] = {};
        }
    L19d29c:
        f[23] = DC_MEMBER(FloatSaves, f23, call.ram, call.sp() + 0xc);
        f[22] = DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x8);
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
    out:
        call.close(0x230, saves);
    }
    DC_RESUMES(0x19c2b0, 0x19c2d8, 0x19c2e8, 0x19c2fc, 0x19c310, 0x19c320, 0x19c348, 0x19c360, 0x19c390, 0x19c3c0,
               0x19c3d8, 0x19c430, 0x19c444, 0x19c41c, 0x19c464, 0x19c4a4, 0x19c4b0, 0x19c4dc, 0x19c6f4, 0x19c880,
               0x19c8c8, 0x19c590, 0x19cd94, 0x19cbd8, 0x19ccb4, 0x19c4f0, 0x19c4fc, 0x19c534, 0x19c540, 0x19c550,
               0x19c508, 0x19c574, 0x19c5c0, 0x19c5e0, 0x19c62c, 0x19c698, 0x19c6ac, 0x19c6c0, 0x19c6d4, 0x19c6e0,
               0x19c6e8, 0x19c724, 0x19c738, 0x19c74c, 0x19c768, 0x19c794, 0x19c7ac, 0x19c7e4, 0x19c7f0, 0x19c800,
               0x19c7b8, 0x19c850, 0x19c860, 0x19c894, 0x19c8ac, 0x19c8dc, 0x19c928, 0x19c93c, 0x19c950, 0x19c968,
               0x19c9a0, 0x19c9ac, 0x19c9bc, 0x19c974, 0x19c9d4, 0x19c9e8, 0x19ca00, 0x19ca30, 0x19ca44, 0x19ca50,
               0x19ca5c, 0x19ca78, 0x19ca94, 0x19caa8, 0x19cabc, 0x19cac4, 0x19cb54, 0x19cb60, 0x19cb78, 0x19cbcc,
               0x19cc08, 0x19cc1c, 0x19cc90, 0x19cc9c, 0x19cc28, 0x19ccc4, 0x19ccd8, 0x19cce0, 0x19ccf0, 0x19cd6c,
               0x19cd78, 0x19cd08, 0x19cdbc, 0x19cdcc, 0x19cde4, 0x19cdf4, 0x19ce04, 0x19ce14, 0x19ce24, 0x19ce30,
               0x19ce88, 0x19cea0, 0x19ceb0, 0x19cedc, 0x19ceec, 0x19cf04, 0x19cf20, 0x19cf4c, 0x19cf5c, 0x19cf8c,
               0x19cf98, 0x19cfb4, 0x19cfe8, 0x19d000, 0x19d0ac, 0x19d0bc, 0x19d0e4, 0x19d0f4, 0x19d120, 0x19d168,
               0x19d188, 0x19d194, 0x19d1ec, 0x19d1f8, 0x19d224, 0x19d254, 0x19d298);
    // It calls SndBgmFadeOutStop, which waits for vblanks (DC_WAITS): so does it.
    DC_WAITS(0x19c2b0);

    // void RunEvent(int, CCamera *): the inside view's own: an event started.
    DC_FUNCTION(0x19bc40, "RunEvent__FiP7CCamera", void, RunEvent2, (int a0, int a1))
    {
        Frame<0x50> frame;
        World &w = world();
        if (w.interiorStartEvent > 0)
            return;
        if (a1)
        {
            CCamera_GetPos(a1, frame + 0x30);
            CCamera_GetRef(a1, frame + 0x40);
            CCamera_SetPos(0x1d540b0, frame + 0x30);
            CCamera_SetRef(0x1d540b0, frame + 0x40);
            CCameraFollow_FollowOff(0x1d540b0);
            CCamera_SetRoll(0x1d540b0, 0.0f);
        }
        w.interiorStartEvent = a0;
    }

    // void RunSystemEvent(int, CCamera *): the inside view's own: a system event started.
    DC_FUNCTION(0x19bd00, "RunSystemEvent__FiP7CCamera", void, RunSystemEvent2, (int a0, int a1))
    {
        Frame<0x50> frame;
        World &w = world();
        if (w.interiorSystemEvent > 0)
            return;
        if (a1)
        {
            CCamera_GetPos(a1, frame + 0x30);
            CCamera_GetRef(a1, frame + 0x40);
            CCamera_SetPos(0x1d540b0, frame + 0x30);
            CCamera_SetRef(0x1d540b0, frame + 0x40);
            CCameraFollow_FollowOff(0x1d540b0);
        }
        w.interiorSystemEvent = a0;
    }

    // int GetCollision(CCPoly *, CBoxVu0 *): the inside view's own: the collision polygons near a box.
    DC_FUNCTION(0x19e920, "GetCollision__FP6CCPolyP7CBoxVu0", int, GetCollision2, (int a0, int a1))
    {
        int i = 0;
        int i2 = 0;
        for (;;)
        {
            if (i2 >= world().interiorPartsNum)
                return i;
            loopTurned();
            int n = i2 * 7;
            int collisionFrame = CMapObject_GetCollisionFrame(n * 96 + 0x1d4d5f0);
            if (collisionFrame)
                i += CFrame_PickUpNearPoly(collisionFrame, a0 + i * 80, a1);
            i2++;
        }
    }

    // void VillagerCollision(): the inside view's own: the villagers' collisions.
    DC_FUNCTION(0x19e9e0, "VillagerCollision__Fv", void, VillagerCollision2, ())
    {
        Frame<0x120> frame;
        World &w = world();
        int i, n, n2, npcCollisionOf, npcFootSoundOf, n1_Alloc, interiorChara2, collision2, n3;
        Pointer<CNPCharacter> nPCharacter;
        Pointer<CMainChara> interiorChara, interiorChara3;
        Float x, z;
        i = -1;
        for (;;)
        {
            if (i >= 10)
                return;
            loopTurned();
            nPCharacter = nullptr;
            if (i >= 0)
            {
                n = i * 33;
                nPCharacter = Pointer<CNPCharacter>(n * 160 + 0x1d25b90);
                n2 = i << 2;
                npcCollisionOf = Element(EdEventInfo, npcCollisionOf, uint32_t(n2 + 0x1d3d244));
                if (!CNPCharacter_CheckDraw(nPCharacter))
                    goto L1;
                callAt<void>(Pointer<CCharacterVtbl>(nPCharacter->vtable)->getPositionPtr, int(nPCharacter.address), int(frame + 0x90));
                npcFootSoundOf = Element(EdEventInfo, npcFootSoundOf, uint32_t(n2 + 0x1d3d304));
            }
            else
            {
                npcCollisionOf = edEventInfo().npcCollision;
                interiorChara = Pointer<CMainChara>(w.interiorChara);
                callAt<void>(Pointer<CCharacterVtbl>(interiorChara->chara.vtable)->getPositionPtr, int(interiorChara.address), int(frame + 0x90));
                npcFootSoundOf = edEventInfo().npcFootSound;
            }
            Pointer<CDataAlloc2>(w.workBuffer)->used = 0;
            n1_Alloc = CDataAlloc2_1_Alloc(w.workBuffer, 2000);
            x = asFloat(Pointer<FVector>(frame + 0x90)->x);
            Pointer<BoxCorners>(frame + 0xa0)->maxX = (1.0f + x).bits;
            Member(BoxCorners, minX, frame + 0xb0) = (x - 1.0f).bits;
            z = asFloat(Member(FVector, z, frame + 0x98));
            Member(BoxCorners, maxZ, frame + 0xa8) = (1.0f + z).bits;
            Member(BoxCorners, minZ, frame + 0xb8) = (z - 1.0f).bits;
            Member(BoxCorners, maxY, frame + 0xa4) = Float(1000.0f).bits;
            Member(BoxCorners, minY, frame + 0xb4) = Float(-1000.0f).bits;
            if (i >= 0)
                interiorChara2 = nPCharacter.address;
            else
                interiorChara2 = w.interiorChara;
            CCharacter_FootSoundEnable(interiorChara2, 0);
            collision2 = GetCollision2(n1_Alloc, frame + 0xa0);
            if (collision2 >= 301)
                printf(int(0x29b330), collision2);
            if (collision2 <= 0)
                Member(FVector, y, frame + 0x94) = 0;
            else
            {
                n3 = frame + 0x94;
                Member(FVector, y, uint32_t(n3)) = (asFloat(Member(FVector, y, uint32_t(n3))) + 20.0f).bits;
                if (!GetFootPoly(frame + 0x90, 1000.0f, frame + 0xd0, frame + 0xc0, n1_Alloc, collision2, 0))
                    Member(FVector, y, uint32_t(n3)) = 0;
                else
                {
                    sceVu0CopyVector(frame + 0x90, frame + 0xc0);
                    CCharacter_FootSoundEnable(interiorChara2, npcFootSoundOf);
                    if (npcFootSoundOf == 1)
                        CCharacter_SetFootSoundID(interiorChara2, int16_t(*Pointer<uint16_t>(frame + 0x112)));
                }
            }
            if (npcCollisionOf)
            {
                if (i >= 0)
                    callAt<void>(Pointer<CCharacterVtbl>(nPCharacter->vtable)->setPositionPtr, int(nPCharacter.address), int(frame + 0x90));
                else
                {
                    interiorChara3 = Pointer<CMainChara>(w.interiorChara);
                    callAt<void>(Pointer<CCharacterVtbl>(interiorChara3->chara.vtable)->setPositionPtr, int(interiorChara3.address), int(frame + 0x90));
                }
            }
        L1:
            i++;
        }
    }

    // void LoadScript(): the inside view's own: its event scripts and its map info loaded.
    DC_FUNCTION(0x19b9a0, "LoadScript__Fv", void, LoadScript2, ())
    {
        Frame<0x140> frame;
        World &w = world();
        edScriptBuffer().used = 0;
        w.edEventData = edScriptBuffer().base + (edScriptBuffer().used << 4);
        sprintf(int(frame + 0x120), int(0x29b278), int(w.languageCode));
        strcpy(frame + 0xe0, w.interiorInfo);
        int strlen2 = strlen(frame + 0xe0);
        if (strlen2 > 0)
        {
            int n = strlen2 + (frame + 0) + 223;
            int n2 = int8_t(*Pointer<uint8_t>(n));
            if (n2 == 109 || n2 == 110 || n2 == 101)
                *Pointer<uint8_t>(n) = 0;
        }
        strcat(frame + 0xe0, frame + 0x120);
        printf(int(0x29b280), int(frame + 0xe0));
        strcpy(frame + 0xa0, w.interiorInfo);
        int i = frame + 0xa0;
        int n3 = i;
        for (;;)
        {
            int n4 = int8_t(*Pointer<uint8_t>(i));
            if (!n4)
                break;
            loopTurned();
            if (int8_t(n4) == 47)
                n3 = i;
            i++;
        }
        *Pointer<uint8_t>(n3) = 0;
        sprintf(int(frame + 0x20), int(0x29b290), int(frame + 0xa0));
        if (LoadFile2(frame + 0x20, w.edEventData, frame + 0x13c, 0))
        {
            CDataAlloc2_1_Alloc(0x1d1b3a0, (int(Pointer<FileSize>(frame + 0x13c)->size) >> 4) + 1);
            int n5 = edScriptBuffer().base + (edScriptBuffer().used << 4);
            if (LoadFile2(frame + 0xe0, n5, frame + 0x13c, 0))
                CDataAlloc2_1_Alloc(0x1d1b3a0, (int(Pointer<FileSize>(frame + 0x13c)->size) >> 4) + 1);
            else
                n5 = 0;
            EdSetEventScript(w.edEventData, n5, 0x1d1b3a0);
        }
        else
        {
            w.edEventData = 0;
            EdSetEventScript(0, 0, 0x1d1b3a0);
            EdInitEventParam();
        }
        CDataAlloc2_1_Align64(0x1d1b3a0);
        w.edSystemEventData = edScriptBuffer().base + (edScriptBuffer().used << 4);
        if (LoadFile2(0x29b2a0, w.edSystemEventData, frame + 0x13c, 0))
        {
            CDataAlloc2_1_Alloc(0x1d1b3a0, (int(Pointer<FileSize>(frame + 0x13c)->size) >> 4) + 1);
            return;
        }
        w.edSystemEventData = 0;
    }

    // void InitWorkBuffer(): the inside view's own: its work buffers set up.
    DC_FUNCTION(0x19bda0, "InitWorkBuffer__Fv", void, InitWorkBuffer2, ())
    {
        int used = edNPCBuffer().used;
        edWorkBuffer().base = (((int(edNPCBuffer().base + (used << 4))) >> 6) + 1) << 6;
        edWorkBuffer().size = edNPCBuffer().size - used - 4;
        edWorkBuffer().used = 0;
        edMenuBuffer().base = world().readBuffer - 0x180000;
        edMenuBuffer().size = 0x3a2e0;
        edMenuBuffer().used = 0;
    }

    // DrawWaterSurface(CCamera *): it calls CCamera::GetPos, CCamera::GetDir, sceVu0Normalize, sceVu0CopyVector,
    // CFrame::SetRotation, CFrame::SetPosition, GetVif1Packet, CWater::DrawVu1.
    DC_FUNCTION(0x19d980, "DrawWaterSurface__FP7CCamera", void, DrawWaterSurface, (int a0))
    {
        Frame<0x70> frame;
        Pointer<CGroundWater> groundWater(0x1d536f0);
        CCamera_GetPos(a0, frame + 0x40);
        CCamera_GetDir(a0, frame + 0x60);
        Member(FVector, y, frame + 0x64) = 0;
        int n = frame + 0x60;
        sceVu0Normalize(n, n);
        int i = 0;
        for (;;)
        {
            if (i > 0)
                return;
            loopTurned();
            if (groundWater->on)
            {
                int n2 = groundWater.address + 144;
                sceVu0CopyVector(frame + 0x50, groundWater.address + 64);
                if (groundWater->groundWater[0])
                    Pointer<FVector>(frame + 0x50)->x = (asFloat(Pointer<FVector>(frame + 0x40)->x) + 50.0f * asFloat(Pointer<FVector>(frame + 0x60)->x)).bits;
                if (groundWater->groundWater[1])
                    Member(FVector, y, frame + 0x54) = Member(FVector, y, frame + 0x44);
                if (groundWater->groundWater[2])
                    Member(FVector, z, frame + 0x58) = (asFloat(Member(FVector, z, frame + 0x48)) + 50.0f * asFloat(Member(FVector, z, frame + 0x68))).bits;
                CFrame_SetRotation(n2 + 176, 0.0f, 0.0f, 0.0f);
                CFrame_SetPosition(n2 + 176, frame + 0x50);
                CWater_DrawVu1(n2, 0x1c75520, GetVif1Packet(), 0);
            }
            i++;
            groundWater = Pointer<CGroundWater>(groundWater.address + 944);
        }
    }

    // StepWater(): it calls CWater::CheckClip, fptosi, rand, CWater::Shake, CWater::Hamon.
    DC_FUNCTION(0x19dae0, "StepWater__Fv", void, StepWater, ())
    {
        Pointer<CGroundWater> groundWater(0x1d536f0);
        int i = 0;
        int n;
        Pointer<CGroundWater> groundWater2;
        int n2;
        int fptosi2;
        int fptosi3;
        Float f;
        for (;;)
        {
            if (i > 0)
                return;
            loopTurned();
            if (groundWater->on && !CWater_CheckClip(groundWater.address + 144))
            {
                for (int i2 = 0; turn(i2 < 4); i2++)
                {
                    n = i2 << 4;
                    groundWater2 = Pointer<CGroundWater>(n + groundWater.address);
                    n2 = groundWater2.address + 92;
                    if (0.0f == asFloat(groundWater2->shakes[0].height) && 0.0f == asFloat(groundWater2->shakes[0].spread))
                        break;
                    fptosi2 = fptosi(asFloat(Pointer<CGroundWater>(n + groundWater.address)->shakes[0].row));
                    fptosi3 = fptosi(asFloat(Pointer<CGroundWater>(n + groundWater.address)->shakes[0].column));
                    if (fptosi2 < 0)
                        fptosi2 = fptosi(Float(int(groundWater->water.rows)) * Float(rand()) / 2.1474836e+09f);
                    if (fptosi3 < 0)
                        fptosi3 = fptosi(Float(int(groundWater->water.rows)) * Float(rand()) / 2.1474836e+09f);
                    f = Float(rand());
                    CWater_Shake(groundWater.address + 144, fptosi2, fptosi3, asFloat(Member(CGroundWater, shakes[0].height, uint32_t(n2))) + asFloat(Pointer<CGroundWater>(n + groundWater.address)->shakes[0].spread) * f / 2.1474836e+09f);
                }
                CWater_Hamon(groundWater.address + 144);
            }
            i++;
            groundWater = Pointer<CGroundWater>(groundWater.address + 944);
        }
    }

    // LoadTexture(): it calls GetReadBGFile, CTextureAnime::Initialize, strcmp, GetPackFileExt,
    // CTexAnimeData::Initialize, CTextureManager::LoadTextureBlockEX, CTextureAnime::LoadCFGFile,
    // CDataAlloc2_1_::Alloc.
    DC_FUNCTION(0x19ecb0, "LoadTexture__Fv", void, LoadTexture2, ())
    {
        Frame<0x60> frame;
        Pointer<ReadBGRequest> readBGFile;
        int i, n, n2, n3 = 0, i2;
        readBGFile = Pointer<ReadBGRequest>(GetReadBGFile(2));
        if (!readBGFile)
            return;
        i = readBGFile.address + 12;
        for (;;)
        {
            n = int8_t(*Pointer<uint8_t>(i));
            if (!n)
                goto L1;
            loopTurned();
            if (int8_t(n) == 46)
                break;
            i++;
        }
        i++;
    L1:
        n2 = 0;
        CTextureAnime_Initialize(0x1d4bda0, 0, 0);
        if (!strcmp(i, 0x29b348))
            editInTexData().tex0 = readBGFile->data;
        else
        {
            if (GetPackFileExt(readBGFile->data, 0x29b348, frame + 0x58, 1, 0, 0) > 0)
                editInTexData().tex0 = *Pointer<uint32_t>(frame + 0x58);
            if (GetPackFileExt(readBGFile->data, 0x29b350, frame + 0x58, 1, frame + 0x5c, 0) > 0)
            {
                CTextureAnime_Initialize(0x1d4bda0, 0x1d4bf90, 64);
                n2 = *Pointer<uint32_t>(frame + 0x58);
                n3 = *Pointer<uint32_t>(frame + 0x5c);
                for (i2 = 0; turn(i2 < 64); i2++)
                    CTexAnimeData_Initialize(i2 * 88 + 0x1d4bf90);
            }
        }
        CTextureManager_LoadTextureBlockEX(0x1c75870, 15, 0x26a6b0);
        if (n2)
            CTextureAnime_LoadCFGFile(0x1d4bda0, n2, n3);
        CDataAlloc2_1_Alloc(0x1d1b350, (int(readBGFile->size) >> 4) + 1);
    }

    // LoadChara(): a leaf (no calls).
    DC_FUNCTION(0x19eec0, "LoadChara__Fv", void, LoadChara, ())
    {

    }
}
