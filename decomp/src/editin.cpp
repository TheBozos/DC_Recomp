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

    // int EditInInit(float scale, char *name): 0. s0 name, then the villager and the background file; s1 the
    // villager's offset, then the file's copy; f20 scale (saved at sp + 0).
    DC_FUNCTION(0x19be30, "EditInInit__FfPc", void, EditInInit, (Float scale, int name2))
    {
        Frame<0x60> frame;
        Pointer<FVector> vector(frame + 0x40);
        World &w = world();
        MGSetFogParm(Float(10000), Float(50000), 0, 0, 0, 255.0f, 255.0f);
        memset(w.interiorInfo.address, 0, 17600);
        w.interiorInfo->projection = 800.0f;
        strcpy(w.interiorInfo.address, name2);
        PlayTimeCountFlag(1);
        w.simpleEvent = 0;
        LoadScript2();
        w.interiorScale = scale;
        fptosi(scale / 3.0f);
        edNPCBuffer().used = 0;
        for (int i = 0; turn(i < 10); i++)
        {
            CNPCharacter_Initialize(EdVillager + i);
            EdVillager[i].textureGroup = 54;
        }
        LoadTexture2();
        Pointer<ReadBGRequest> readBGFile(GetReadBGFile(1));
        if (readBGFile)
        {
            int n1_Alloc = CDataAlloc2_1_Alloc(EdNPCBuffer, (readBGFile->size >> 4) + 1);
            memcpy(n1_Alloc, readBGFile->data, readBGFile->size);
            LoadInfo(n1_Alloc, readBGFile->size);
        }
        LoadData();
        int used = edNPCBuffer().used;
        int n = edNPCBuffer().size - used;
        edVillagerBuffer().base = edNPCBuffer().base + (used << 4);
        edVillagerBuffer().size = n;
        edVillagerBuffer().used = 0;
        printf(int(0x29b2b8 /* "buffer %d\n" */), n);
        LoadChara();
        MGSetRenderInfo(w.interiorInfo->projection, 5.0f, Float(65535));
        int interiorInfo = w.interiorInfo.address;
        MGSetPLight(interiorInfo + 1248, interiorInfo + 1312);
        MGSetAmbient(AddressOf(w.interiorInfo, ambientR));
        MGSetBGColor(AddressOf(w.interiorInfo, bgColorR));
        w.interiorChara = w.edExchangeInfo.chara.as<CMainChara>();
        w.interiorCameraDistance = 1;
        int interiorChara = w.interiorChara.address;
        if (interiorChara)
            callAt<void>(*Pointer<uint32_t>(*Pointer<uint32_t>(interiorChara + 160) + 24), interiorChara, Float(0.0f), Float(0.0f), Float(0.0f));
        EdFadeIn(64, 0.0f, 0.0f, 0.0f);
        w.interiorDoorWord = 0;
        w.interiorGameMode = 0;
        w.interiorChara->chara.clothWind = 0;
        int interiorChara2 = w.interiorChara.address;
        callAt<void>(*Pointer<uint32_t>(*Pointer<uint32_t>(interiorChara2 + 160) + 24), interiorChara2, Float(0.0f), Float(0.0f), Float(0.0f));
        int interiorChara3 = w.interiorChara.address;
        callAt<void>(*Pointer<uint32_t>(*Pointer<uint32_t>(interiorChara3 + 160) + 48), interiorChara3, Float(0.0f), Float(0.0f), Float(0.0f));
        GetMapJumpPos(w.interiorChara);
        int interiorChara4 = w.interiorChara.address;
        callAt<void>(*Pointer<uint32_t>(*Pointer<uint32_t>(interiorChara4 + 160) + 148), interiorChara4, int(-1));
        if (int(*EdInteriorDoorSound) >= 0)
        {
            *Pointer<Quad>(frame + 0x50) = *Pointer<Quad>(0x26a640);
            int interiorChara5 = w.interiorChara.address;
            callAt<void>(*Pointer<uint32_t>(*Pointer<uint32_t>(interiorChara5 + 160) + 160), interiorChara5, int(vector.address));
            vector->z -= 10.0f;
            SndSetCamera2(vector, frame + 0x50);
            int interiorChara6 = w.interiorChara.address;
            callAt<void>(*Pointer<uint32_t>(*Pointer<uint32_t>(interiorChara6 + 160) + 160), interiorChara6, int(vector.address));
            EdDoorCloseSe(*EdInteriorDoorSound, vector);
        }
        EdMoveCharaInit();
        w.interiorCameraFrame = 0;
        w.interiorMapWord = 0;
        CCameraFollow_FollowOff(MainCamera_2);
        w.interiorCamera = MainCamera_2.as<decomp::CCamera>();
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
        Float rXf = CGamePad_GetRXf(GamePad);
        CCameraFollow_AddHeight(follow, -CGamePad_GetRYf(GamePad));
        if (CCameraFollow_GetHeight(follow) > 30.0f)
            CCameraFollow_SetHeight(follow, 30.0f);
        CCameraFollow_AddAngle(follow, 0.04f * -rXf);
        if (CGamePad_On(GamePad, 8))
            CCameraFollow_AddAngle(follow, -0.017453292f);
        if (CGamePad_On(GamePad, 4))
            CCameraFollow_AddAngle(follow, 0.017453292f);
        CCameraFollow_SetDistance(follow, asFloat(camera_distance[w.interiorCameraDistance]));
        if (CGamePad_Down(GamePad, 16))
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
    DC_FUNCTION(0x17ede0, "GotoInterior__FPciiP14ED_EVENT_PARAMi", void, GotoInterior, (int name2, int entrance, int door, Pointer<EdEventParam> event2, int runEvent))
    {
        Frame<0x150> frame;
        World &w = world();
        int n = door;
        Float f2 = asFloat(*Pointer<uint32_t>(0x269490));
        *Pointer<Quad>(frame + 0x70) = *Pointer<Quad>(0x269480);
        *Pointer<uint32_t>(frame + 0x70 + 16) = f2.bits;
        int edGetTime = EdGetTime(w.editNowTime);
        strcpy(EdInteriorName.address, name2);
        sprintf(int(frame + 0x90), int(0x29ac68 /* "%sin/%s/%s%s" */), int(EditDataDir.address), name2, name2, int(*Pointer<uint32_t>(edGetTime * 4 + (frame + 0) + 112)));
        sprintf(int(interior_map_name.address), int(0x29ac78 /* "%s" */), int(frame + 0x90));
        w.interiorEntrance = entrance;
        edNPCBuffer().used = 0;
        if (!event2)
            n = 0;
        w.edDoorObjects = 0;
        if (event2)
            w.edDoorObjects = event2->point->target;
        w.doorOpen = n;
        w.edFadeFrames = 160;
        w.gameMode = 11;
        *EdInteriorDoorSound = -1;
        if (n)
        {
            w.interiorThroughDoor = 1;
            *EdInteriorDoorSound = event2->point->value20;
            int edGetDoorMotion = EdGetDoorMotion(event2->point->value20, n > 0);
            Pointer<CMainChara> edChara = w.edChara;
            edChara->chara.motionNo = edGetDoorMotion;
            edChara->chara.motionFlags = 6;
            edChara->chara.motionOverride = -1.0f;
            sceVu0CopyVector(fix_chara_pos.address, int(AddressOf(event2, gap008[8]).address));
            sceVu0CopyVector(fix_chara_rot.address, int(AddressOf(event2, gap008[40]).address));
            int edChara2 = w.edChara.address;
            callAt<void>(*Pointer<uint32_t>(*Pointer<uint32_t>(edChara2 + 160) + 20), edChara2, int(fix_chara_pos.address));
            int edChara3 = w.edChara.address;
            callAt<void>(*Pointer<uint32_t>(*Pointer<uint32_t>(edChara3 + 160) + 48), edChara3, Float(fixCharaRot().x), Float(fixCharaRot().y), Float(fixCharaRot().z));
            int edChara4 = w.edChara.address;
            callAt<void>(*Pointer<uint32_t>(*Pointer<uint32_t>(edChara4 + 160) + 148), edChara4, int(-1));
            sceVu0CopyVector(fix_camera_pos.address, int(AddressOf(event2, gap008[24]).address));
            CCamera_SetPos(MainCamera, fix_camera_pos);
            CCamera_SetRef2(MainCamera, fixCharaPos().x, 14.0f + fixCharaPos().y, fixCharaPos().z);
            CCameraFollow_FollowOff(MainCamera);
            CCameraFollow_Step(MainCamera, 10);
            CCameraFollow_Step(MainCamera, -1);
        }
        else
        {
            w.interiorThroughDoor = 0;
            w.soundOffCount = 160;
            if (EdSearchEvent(frame + 0xd0, name2, 0, w.editNowTime))
            {
                sceVu0CopyVector(fix_chara_pos.address, frame + 0xe0);
                sceVu0CopyVector(fix_chara_rot.address, frame + 0x100);
                int edChara = w.edChara.address;
                callAt<void>(*Pointer<uint32_t>(*Pointer<uint32_t>(edChara + 160) + 20), edChara, int(fix_chara_pos.address));
                int edChara2 = w.edChara.address;
                callAt<void>(*Pointer<uint32_t>(*Pointer<uint32_t>(edChara2 + 160) + 48), edChara2, Float(fixCharaRot().x), Float(fixCharaRot().y), Float(fixCharaRot().z));
                sceVu0CopyVector(fix_camera_pos.address, frame + 0xf0);
                CCamera_SetPos(MainCamera, fix_camera_pos);
                CCamera_SetRef2(MainCamera, fixCharaPos().x, 14.0f + fixCharaPos().y, fixCharaPos().z);
            }
            else
            {
                // where the player and the camera are
                int edChara = w.edChara.address;
                callAt<void>(*Pointer<uint32_t>(*Pointer<uint32_t>(edChara + 160) + 160), edChara, int(frame + 0x130));
                int edChara2 = w.edChara.address;
                callAt<void>(*Pointer<uint32_t>(*Pointer<uint32_t>(edChara2 + 160) + 88), edChara2, int(frame + 0x140));
                sceVu0CopyVector(fix_chara_pos.address, frame + 0x130);
                sceVu0CopyVector(fix_chara_rot.address, frame + 0x140);
                CCamera_GetPos(MainCamera, frame + 0x130);
                CCamera_GetRef(MainCamera, frame + 0x140);
                sceVu0CopyVector(fix_camera_pos.address, frame + 0x130);
                CCamera_SetRef2(MainCamera, fixCharaPos().x, 14.0f + fixCharaPos().y, fixCharaPos().z);
            }
        }
        EdFadeOut(100, 0.0f, 0.0f, 0.0f);
        for (int i = 0; turn(i < 10); i++)
            EdVillager[i].shown = 0;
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
        Pointer<GsTex0Reg> gsTex0Reg(frame + 0x108);
        Pointer<GsZbufReg> gsZbufReg(frame + 0x110);
        World &w = world();
        if (w.edDrawOff)
            return;
        if (w.interiorGameMode == 5)
            w.texAnimeStopped = 1;
        else
            w.texAnimeStopped = 0;
        w.edMapFlag[0] = edEventInfo().drawBack;
        w.edMapFlag[1] = edEventInfo().drawShadow;
        int interiorChara = w.interiorChara.address;
        callAt<void>(*Pointer<uint32_t>(*Pointer<uint32_t>(interiorChara + 160) + 160), interiorChara, int(frame + 0x50));
        fptosi(w.interiorScale / 3.0f);
        if (!w.edMapFlag[0])
        {
            CTextureManager_ReloadTexture(TexManager, GetVif1Packet(), 15);
            CTextureAnime_TexAnime(TexAnime_2, 15);
            setTexAnim();
            *Pointer<Quad>(frame + 0x60) = *Pointer<Quad>(0x26a650);
            for (int i = 0; turn(i < w.interiorPartsNum); i++)
            {
                int n = i * 7;
                CMapParts_DrawParts(n * 96 + InteriorParts.address, w.interiorScale, frame + 0x60, 0, 0, 0);
            }
        }
        MGGetFBuffTex(frame + 0x100);
        *Pointer<uint32_t>(frame + 0x70) = 0;
        *Pointer<uint32_t>(frame + 0x74) = 0;
        *Pointer<uint32_t>(frame + 0x78) = 640;
        *Pointer<uint32_t>(frame + 0x7c) = 224;
        int texture2 = CTextureManager_GetTexture2(TexManager, 0x29b310 /* "water_buff" */, -1);
        gsTex0Reg->value = *Pointer<uint64_t>(texture2 + 40);
        MGMoveImage(frame + 0x100, frame + 0x70, gsTex0Reg, 0, 0, 0);
        CCamera_GetRef(MainCamera_2, frame + 0x80);
        gsZbufReg->value = *mgZBuffer;
        *Pointer<uint8_t>(frame + 0x114) = (*Pointer<uint8_t>(frame + 0x114) & -2) | 1;
        MGSetGsZBUF(gsZbufReg);
        DrawWaterSurface(w.interiorCamera);
        MGSetGsZBUF(mgZBuffer);
        if (w.interiorGameMode == 4)
            EdEventBackSpriteDraw();
        if (w.interiorGameMode == 4)
            EdDrawItem();
        int n = 0;
        int n2 = 3;
        int n3 = frame + 0x90;
        if (EdCheckViewMode())
            n2 = 0;
        int interiorGameMode = w.interiorGameMode;
        if (interiorGameMode == 2)
            n3 = 0;
        else
        {
            for (int i = 0; turn(i < 10); i++)
                *Pointer<uint32_t>(i * 4 + (frame + 0) + 144) = 3;
        }
        if (interiorGameMode == 4)
        {
            n = g_EdEventInfo.address;
            n2 = 3;
        }
        EdDrawCharacter(w.interiorChara, n2, 10, EdVillager, n3, 1, n);
        CTextureManager_ReloadTexture(TexManager, GetVif1Packet(), 24);
        *Pointer<Quad>(frame + 0xc0) = *Pointer<Quad>(0x26a660);
        if (w.interiorGameMode != 5 || !w.edPaused)
        {
            EditEffectStep();
            EffectMacroStep(frame + 0xc0);
            CEffectGroup_Step(EdEffectGroup, 1);
            for (int i = 0; turn(i < 4); i++)
                CCharacter_Step(MotionParts_2 + i * 4528);
        }
        EditEffectStep2();
        if (!w.edMapFlag[0])
        {
            int i = int(AddressOf(w.interiorInfo, gap1D30[0]).address);
            int i2 = 0;
            while (turn(i2 < w.mapEffectCount))
            {
                if (CheckEditEffect(i, w.interiorScale))
                    DrawEditEffect(i, w.interiorCamera, EdEffectGroup);
                i2++;
                i += 112;
            }
        }
        CEffectGroup_Draw(EdEffectGroup);
        for (int i = 0; turn(i < 4); i++)
        {
            CTextureManager_ReloadTexture(TexManager, GetVif1Packet(), i + 50);
            CCharacter_Draw(MotionParts_2 + i * 4528);
        }
        CTextureManager_ReloadTexture(TexManager, 0, 20);
        EdDrawSysCursor(AddressOf(w.interiorInfo, gap1D30[3584]), 32);
        if (w.interiorGameMode == 4)
            EdEventSpriteDraw();
        if (uint32_t(w.interiorGameMode - 3) < 2)
        {
            CTextureManager_ReloadTexture(TexManager, 0, editMes1().fontTexture);
            ClsMes_DrawMesWin(EditMes1);
            if (w.interiorGameMode == 4)
            {
                ClsMes_DrawMesWin(EditEventMes1);
                ClsMes_DrawMesWin(EditSystemMes);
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
        if (!*EdDebugParamDrawOff)
        {
            int n4 = *Pointer<int16_t>(0x2a1f9c /* "e" */);
            *Pointer<uint32_t>(frame + 0x118) = *Pointer<uint32_t>(0x2a1f98 /* "pause" */);
            *Pointer<uint16_t>(frame + 0x118 + 4) = n4;
            if (w.interiorGameMode == 5 || w.edPaused)
            {
                CTextureManager_ReloadTexture(TexManager, GetVif1Packet(), 20);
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
                set2DSprite3(vif1Packet, CTextureManager_GetTexture2(TexManager, frame + 0x118, -1), frame + 0xe0, frame + 0xf0, 128);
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
        Pointer<EditInLoadDataFrame> editInLoadDataFrame(frame + 0x0);
        World &w = world();
        w.mapRecords = Pointer<EditPartFunction>(operator_new_array(24576, edNPCBuffer().base + (edNPCBuffer().used << 4)));
        CDataAlloc2_1_Alloc(EdNPCBuffer, 1536);
        for (int i = 0; turn(i < 128); i++)
            Pointer<EditPartFunction>(i * 192 + w.mapRecords.address)->kind = 0;
        w.mapRecordCount = 0;
        Pointer<ReadBGRequest> readBGFile(GetReadBGFile(0));
        int data = 0;
        if (readBGFile)
            data = readBGFile->data;
        int i = 0;
        int collisionFrame2;
        int mapRecordCount;
        do
        {
            int pTS2 = SearchPTS2(data, i);
            if (!pTS2)
                break;
            LoadPTS(InteriorParts + i, pTS2);
            InteriorParts[i].index = i;
            InteriorParts[i].category = 15;
            int mapRecordCount2 = w.mapRecordCount;
            int funcPoint = GetFuncPoint(i, pTS2, w.mapRecords.address + mapRecordCount2 * 192);
            w.mapRecordCount += funcPoint;
            int interiorEntrance = w.interiorEntrance;
            if (interiorEntrance >= 0)
            {
                int partsInfo = CEditPartsInfo_GetPartsInfo(g_EditPartsInfo, interiorEntrance);
                if (partsInfo)
                {
                    int i2 = frame + 0x60;
                    int i3 = 29;
                    int i4 = partsInfo;
                    do
                    {
                        int n = *Pointer<uint32_t>(i4);
                        int n2 = *Pointer<uint32_t>(i4 + 4);
                        i4 += 8;
                        i3--;
                        *Pointer<uint32_t>(i2) = n;
                        *Pointer<uint32_t>(i2 + 4) = n2;
                        i2 += 8;
                    } while (turn(i3 > 0));
                    EdPartsObjectOnOff(InteriorParts + i, partsInfo, w.edDoorObjects + 1);
                }
            }
            for (int i2 = 0; turn(i2 < 9); i2++)
                editInLoadDataFrame->frames[i2] = nullptr;
            for (int i2 = 0; turn(i2 < 4); i2++)
                editInLoadDataFrame->frames[i2] = InteriorParts[i].frames[i2].as<CFrame>();
            *Pointer<uint32_t>(frame + 0x160) = InteriorParts[i].extraModelA.address;
            *Pointer<uint32_t>(frame + 0x164) = CMapObject_GetCollisionFrame(InteriorParts + i);
            *Pointer<uint32_t>(frame + 0x168) = InteriorParts[i].extraModelB.address;
            *Pointer<uint32_t>(frame + 0x16c) = InteriorParts[i].subFrame.address;
            int collisionFrame22 = InteriorParts[i].collisionFrame2.address;
            if (!collisionFrame22)
                collisionFrame2 = 0;
            else
            {
                CFrame_SetPosition2(collisionFrame22, InteriorParts[i].positionX, InteriorParts[i].positionY, InteriorParts[i].positionZ);
                CFrame_SetRotation(InteriorParts[i].collisionFrame2, InteriorParts[i].rotationX, InteriorParts[i].rotationY, InteriorParts[i].rotationZ);
                collisionFrame2 = InteriorParts[i].collisionFrame2.address;
            }
            *Pointer<uint32_t>(frame + 0x170) = collisionFrame2;
            int i2 = w.mapRecords.address + mapRecordCount2 * 192;
            w.mapEffectCount = 32;
            for (int i3 = 0; turn(i3 < 24); i3++)
            {
                InteriorParts[i].effectUsed[i3] = 0;
                InteriorParts[i].effects[i3] = nullptr;
            }
            for (;;)
            {
                mapRecordCount = w.mapRecordCount;
                if (mapRecordCount2 >= mapRecordCount)
                    break;
                loopTurned();
                EnterPartsEffect(InteriorParts + i, i2, AddressOf(w.interiorInfo, gap1D30[0]), 32);
                int interiorObjAnimes = w.interiorObjAnimes;
                if (interiorObjAnimes < 32 && InitObjAnime4(frame + 0x150, 9, i2, AddressOf(w.interiorInfo, objAnimes[interiorObjAnimes])))
                    w.interiorObjAnimes++;
                mapRecordCount2++;
                i2 += 192;
            }
            EdInitEventPoint(InteriorParts + i, 0, w.mapRecords, mapRecordCount, AddressOf(w.interiorInfo, gap1D30[3584]), 32);
            i++;
        } while (turn(true));
        w.interiorPartsNum = i;
        int i2 = 0;
        int mapRecordCount2;
        for (;;)
        {
            mapRecordCount2 = w.mapRecordCount;
            if (i2 >= mapRecordCount2)
                break;
            loopTurned();
            Pointer<EditPartFunction> editPartFunction = AddressOf(w.mapRecords, gap000[i2 * 192]).as<EditPartFunction>();
            editPartFunction->frame = InteriorParts[int(editPartFunction->frame)].frames[0].address;
            int mapFlag = Pointer<EditPartFunction>(i2 * 192 + w.mapRecords.address)->mapFlag;
            if (mapFlag > 0 && !CSaveData_GetMapInitFlag(w.saveDataPtr, w.mapNo, mapFlag))
            {
                CSaveData_SetMapInitFlag(w.saveDataPtr, w.mapNo, Pointer<EditPartFunction>(i2 * 192 + w.mapRecords.address)->mapFlag, 1);
                Pointer<EditPartFunction> editPartFunction2 = AddressOf(w.mapRecords, gap000[i2 * 192]).as<EditPartFunction>();
                CSaveData_SetMapFlag(w.saveDataPtr, w.mapNo, editPartFunction2->mapFlag, (uint8_t(editPartFunction2->startState) != 0 ^ 1) & 255);
            }
            i2++;
        }
        w.interiorBoxes = 0;
        Pointer<EditPartFunction> mapRecords = w.mapRecords;
        int i3 = 0;
        while (turn(i3 < mapRecordCount2))
        {
            if (mapRecords->kind == 7)
                w.interiorBoxes++;
            i3++;
            mapRecords = Pointer<EditPartFunction>(mapRecords.address + 192);
        }
        for (int i4 = 0; turn(i4 < 4); i4++)
        {
            int n = i4 * 5;
            int n2 = int(AddressOf(w.interiorInfo, gap1D30[n * 20 + 8192]).address);
            int n3 = (MotionParts_2 + i4 * 4528).address;
            CCharacter_Initialize(n3);
            if (*Pointer<int8_t>(n2))
            {
                LoadFile(n2, w.readBuffer, 0);
                CCharacter_LoadPackData23(n3, w.readBuffer, 0x29b358 /* "info.cfg" */, EdNPCBuffer, i4 + 50, EdNPCBuffer, 0);
                CCharacter_SetPosition3(n3, asFloat(*Pointer<uint32_t>(n2 + 64)), asFloat(*Pointer<uint32_t>(n2 + 68)), asFloat(*Pointer<uint32_t>(n2 + 72)));
                CCharacter_SetRotation3(n3, asFloat(*Pointer<uint32_t>(n2 + 76)), asFloat(*Pointer<uint32_t>(n2 + 80)), asFloat(*Pointer<uint32_t>(n2 + 84)));
                CCharacter_SetScale2(n3, asFloat(*Pointer<uint32_t>(n2 + 88)), asFloat(*Pointer<uint32_t>(n2 + 92)), asFloat(*Pointer<uint32_t>(n2 + 96)));
            }
        }
        for (int i4 = 0; turn(i4 <= 0); i4++)
            Water[i4].on = 0;
        for (int i4 = 0; turn(i4 <= 0); i4++)
        {
            Pointer<WaterSurfaceInfo> waterSurfaceInfo = AddressOf(w.interiorInfo, gap000[i4 * 192]).as<WaterSurfaceInfo>();
            if (Pointer<InteriorInfo>(waterSurfaceInfo.address)->waterSurface.sizeX <= 0)
                return;
            int n = AddressOf(Water + i4, water).address;
            *Pointer<Quad>(frame + 0x180) = *Pointer<Quad>(0x26a770);
            *Pointer<uint32_t>(frame + 0x180) = *Pointer<uint32_t>(waterSurfaceInfo.address + 16096);
            *Pointer<uint32_t>(frame + 0x184) = *Pointer<uint32_t>(waterSurfaceInfo.address + 16100);
            *Pointer<uint32_t>(frame + 0x188) = *Pointer<uint32_t>(waterSurfaceInfo.address + 16104);
            *Pointer<Quad>(frame + 0x190) = *Pointer<Quad>(0x26a780);
            *Pointer<uint32_t>(frame + 0x190) = *Pointer<uint32_t>(waterSurfaceInfo.address + 16112);
            *Pointer<uint32_t>(frame + 0x194) = *Pointer<uint32_t>(waterSurfaceInfo.address + 16100);
            *Pointer<uint32_t>(frame + 0x198) = *Pointer<uint32_t>(waterSurfaceInfo.address + 16104);
            *Pointer<Quad>(frame + 0x1a0) = *Pointer<Quad>(0x26a790);
            *Pointer<uint32_t>(frame + 0x1a0) = *Pointer<uint32_t>(waterSurfaceInfo.address + 16096);
            *Pointer<uint32_t>(frame + 0x1a4) = *Pointer<uint32_t>(waterSurfaceInfo.address + 16100);
            *Pointer<uint32_t>(frame + 0x1a8) = *Pointer<uint32_t>(waterSurfaceInfo.address + 16120);
            *Pointer<Quad>(frame + 0x1b0) = *Pointer<Quad>(0x26a7a0);
            *Pointer<uint32_t>(frame + 0x1b0) = *Pointer<uint32_t>(waterSurfaceInfo.address + 16112);
            *Pointer<uint32_t>(frame + 0x1b4) = *Pointer<uint32_t>(waterSurfaceInfo.address + 16100);
            *Pointer<uint32_t>(frame + 0x1b8) = *Pointer<uint32_t>(waterSurfaceInfo.address + 16120);
            Water[i4].on = 1;
            strcpy((Water + i4).address, waterSurfaceInfo.address + 16064);
            Water[i4].partsNo = Pointer<WaterSurfaceInfo>(waterSurfaceInfo.address + 16064)->partsNo;
            sceVu0CopyVector(AddressOf(Water + i4, pos).address, waterSurfaceInfo.address + 16128);
            for (int i5 = 0; turn(i5 < 3); i5++)
                Water[i4].groundWater[i5] = waterSurfaceInfo->groundWater[i5 + 4016];
            for (int i5 = 0; turn(i5 < 4); i5++)
            {
                int n2 = i5 << 4;
                sceVu0CopyVector((Water + i4).address + n2 + 80, waterSurfaceInfo.address + 16064 + n2 + 128);
            }
            CWater_SetVertex(n, frame + 0x180, frame + 0x190, frame + 0x1a0, frame + 0x1b0);
            CFrame_SetPosition(n + 176, waterSurfaceInfo.address + 16128);
            CWater_SetSize(n, Pointer<WaterSurfaceInfo>(waterSurfaceInfo.address + 16064)->sizeX, Pointer<WaterSurfaceInfo>(waterSurfaceInfo.address + 16064)->sizeZ, EdNPCBuffer);
            CWater_SetParam(n, waterSurfaceInfo->params[4016], waterSurfaceInfo->params[4017], waterSurfaceInfo->params[4018], waterSurfaceInfo->params[4019]);
            CWater_SetColor(n, *Pointer<uint8_t>(waterSurfaceInfo.address + 16144), *Pointer<uint8_t>(waterSurfaceInfo.address + 16148), *Pointer<uint8_t>(waterSurfaceInfo.address + 16152), 128);
        }
    }

    // void MoveCharacter(): an interior's walk: the move info (0x1D19690..), EdMoveChara; with edDebugCamera button
    // 0x20 switches the free camera (interiorFreeCamera, the camera's place kept); the follow camera on or off,
    // MoveCamera, the events (RunSystemEvent, RunEvent), a door's map jump (SearchMapJump, GetDoorPos, the fade).
    DC_FUNCTION(0x19dcf0, "MoveCharacter__Fv", void, MoveCharacter, ())
    {
        Frame<0x70> frame;
        Pointer<FVector> vector(frame + 0x20);
        World &w = world();
        edMoveCharaInfo().scale = w.interiorScale;
        edMoveCharaInfo().camera = MainCamera_2.as<decomp::CCamera>();
        edMoveCharaInfo().viewCamera = ViewCamera_2.address;
        edMoveCharaInfo().eventLock = 0;
        edMoveCharaInfo().chara = w.interiorChara;
        edMoveCharaInfo().inside = 1;
        edMoveCharaInfo().parts = 0x1d4d5f0;
        edMoveCharaInfo().partsNum = w.interiorPartsNum;
        edMoveCharaInfo().eventPoints = AddressOf(w.interiorInfo, gap1D30[3584]).address;
        edMoveCharaInfo().eventPointsNum = 32;
        edMoveCharaInfo().started = 0;
        EdMoveChara();
        if (w.edDebugCamera && CGamePad_Down(GamePad, 32))
        {
            w.interiorFreeCamera = (w.interiorFreeCamera != 0 ^ 1) & 255;
            CCamera_GetPos(MainCamera_2, fix_pos);
        }
        if (w.interiorFreeCamera)
            CCameraFollow_FollowOff(MainCamera_2);
        else
        {
            CCameraFollow_FollowOn(MainCamera_2);
            Pointer<CMainChara> interiorChara = w.interiorChara;
            callAt<void>(interiorChara->chara.vtable->getPositionPtr, int(interiorChara.address), int(vector.address));
            CCameraFollow_SetFollow(MainCamera_2, vector->x, 14.0f + vector->y, vector->z);
            MoveCamera2(MainCamera_2);
        }
        int systemEvent = edMoveCharaInfo().systemEvent;
        if (systemEvent > 0)
        {
            RunSystemEvent2(systemEvent, MainCamera_2);
            return;
        }
        int event2 = edMoveCharaInfo().event;
        if (event2 > 0)
        {
            RunEvent2(event2, MainCamera_2);
            return;
        }
        if (edMoveCharaInfo().started)
            return;
        if (!EdPadDown(64, 1))
            return;
        *Pointer<Quad>(frame + 0x40) = *Pointer<Quad>(0x26a670);
        *Pointer<Quad>(frame + 0x50) = *Pointer<Quad>(0x26a680);
        Pointer<CMainChara> interiorChara = w.interiorChara;
        callAt<void>(interiorChara->chara.vtable->getPositionPtr, int(interiorChara.address), int(frame + 0x30));
        Pointer<CMainChara> interiorChara2 = w.interiorChara;
        callAt<void>(interiorChara2->chara.vtable->getRotationPtr, int(interiorChara2.address), int(frame + 0x50));
        int mapJump = SearchMapJump(frame + 0x30, frame + 0x50);
        if (!mapJump)
            return;
        EdMoveCharaInit();
        *Pointer<uint32_t>(frame + 0x6c) = 0;
        w.interiorDoorWord = 140;
        if (mapJump)
            GetDoorPos(*Pointer<uint32_t>(mapJump + 32), frame + 0x30, frame + 0x50, EdInteriorDoorSound, frame + 0x6c);
        Pointer<CMainChara> interiorChara3 = w.interiorChara;
        interiorChara3->chara.motionNo = *Pointer<uint32_t>(frame + 0x6c);
        interiorChara3->chara.motionFlags = 6;
        interiorChara3->chara.motionOverride = -1.0f;
        sceVu0CopyVector(fix_chara_pos_2.address, frame + 0x30);
        sceVu0CopyVector(fix_chara_rot_2.address, frame + 0x50);
        Pointer<CMainChara> interiorChara4 = w.interiorChara;
        callAt<void>(interiorChara4->chara.vtable->setPositionPtr, int(interiorChara4.address), int(fix_chara_pos_2.address));
        Pointer<CMainChara> interiorChara5 = w.interiorChara;
        callAt<void>(interiorChara5->chara.vtable->setRotationXyz, int(interiorChara5.address), Float(editInFixCharaRot().x), Float(editInFixCharaRot().y), Float(editInFixCharaRot().z));
        Pointer<CMainChara> interiorChara6 = w.interiorChara;
        callAt<void>(interiorChara6->chara.vtable->step, int(interiorChara6.address));
        Pointer<CMainChara> interiorChara7 = w.interiorChara;
        callAt<void>(interiorChara7->chara.vtable->clothStep, int(interiorChara7.address), int(-1));
        w.interiorGameMode = 1;
        EdFadeOut(100, 0.0f, 0.0f, 0.0f);
    }

    // int EditInLoop(): an interior's frame by its GameMode: the characters, the camera, the talk and the events, the
    // door out, the map jumps; MainDraw. 99 to leave.
    DC_FUNCTION(0x19c2b0, "EditInLoop__Fv", int, EditInLoop, ())
    {
        Frame<0x230> frame;
        Pointer<FVector3> vector3(frame + 0xb0);
        Pointer<FVector> vector(frame + 0xd0);
        Pointer<FVector3> vector32(frame + 0x200);
        Pointer<FVector3> vector33(frame + 0x210);
        World &w = world();
        if (!EdSystemMesCheck() && !EdCheckItemOver())
            EdSetKeyMode(65535);
        else
            EdSetKeyMode(0);
        if (EdPadDown(2048, 4))
            w.interiorEvents[1] = 1;
        Float projection = w.interiorScale / 3.0f;
        fptosi(projection);
        if (w.interiorGameMode != 14)
        {
            if (!EdCheckViewMode())
            {
                projection = w.interiorInfo->projection;
                MGSetRenderInfo(projection, 5.0f, Float(65535));
            }
            else
            {
                projection = 600.0f;
                MGSetRenderInfo(600.0f, 4.0f, Float(65535));
            }
        }
        Pointer<CMainChara> interiorChara = w.interiorChara;
        callAt<void>(interiorChara->chara.vtable->getPositionPtr, int(interiorChara.address), int(frame + 0x80), Float(projection));
        int interiorGameMode = w.interiorGameMode;
        if (interiorGameMode != 5 && interiorGameMode != 7 && interiorGameMode != 6)
        {
            Pointer<ObjAnimeSeq> objAnimeSeq = AddressOf(w.interiorInfo, objAnimes[0]);
            int i = 0;
            while (turn(i < w.interiorObjAnimes))
            {
                int word88 = objAnimeSeq->word88;
                if (word88 <= 0 || !EdGetMapFlag(word88))
                    ObjAnimePlay(objAnimeSeq);
                i++;
                objAnimeSeq = Pointer<ObjAnimeSeq>(objAnimeSeq.address + 144);
            }
            StepWater();
        }
        if (w.interiorFreeCamera && w.interiorBoxes > 0 && !w.interiorGameMode)
            SetCameraPos(interiorMapParts(g_machine.ram, 0).frames[0], MainCamera_2, w.interiorChara);
        EdSetCharaCursor(0);
        int interiorGameMode2 = w.interiorGameMode;
        if (uint32_t(interiorGameMode2) < 8)
        {
            jumpTable();
            switch (interiorGameMode2)
            {
            case 0:
                if (w.interiorEvents[3] > 0)
                    MoveCharacter();
                EdSetCharaCursor(1);
                for (int i = 0; turn(i < 10); i++)
                {
                    int n = i * 33;
                    int n2 = n * 160 + EdVillager.address;
                    CNPCharacter_Step(n2);
                    CNPCharacter_ShadowStep(n2);
                    CCharacter_ClothStep(n2, 0);
                }
                w.interiorCamera = MainCamera_2.as<decomp::CCamera>();
                if (EdCheckViewMode())
                    w.interiorCamera = ViewCamera_2.as<decomp::CCamera>();
                break;
            case 1:
            {
                w.interiorCamera = MainCamera_2.as<decomp::CCamera>();
                vector3->x = 0.0f;
                vector3->y = 0.0f;
                vector3->z = 0.0f;
                Pointer<CMainChara> interiorChara2 = w.interiorChara;
                callAt<void>(interiorChara2->chara.vtable->setVelocity, int(interiorChara2.address), int(vector3.address));
                Pointer<CMainChara> interiorChara3 = w.interiorChara;
                callAt<void>(interiorChara3->chara.vtable->step, int(interiorChara3.address));
                Pointer<CMainChara> interiorChara4 = w.interiorChara;
                callAt<void>(interiorChara4->chara.vtable->shadowStep, int(interiorChara4.address));
                Pointer<CMainChara> interiorChara5 = w.interiorChara;
                callAt<void>(interiorChara5->chara.vtable->setPositionPtr, int(interiorChara5.address), int(fix_chara_pos_2.address));
                Pointer<CMainChara> interiorChara6 = w.interiorChara;
                callAt<void>(interiorChara6->chara.vtable->setRotationXyz, int(interiorChara6.address), Float(editInFixCharaRot().x), Float(editInFixCharaRot().y), Float(editInFixCharaRot().z));
                Pointer<CMainChara> interiorChara7 = w.interiorChara;
                callAt<void>(interiorChara7->chara.vtable->clothStep, int(interiorChara7.address), 0);
                for (int i = 0; turn(i < 10); i++)
                {
                    int n = i * 33;
                    int n2 = n * 160 + EdVillager.address;
                    CNPCharacter_Step(n2);
                    CNPCharacter_ShadowStep(n2);
                    CCharacter_ClothStep(n2, 0);
                }
                w.interiorDoorWord--;
                if (w.interiorDoorWord == 100 && int(*EdInteriorDoorSound) >= 0)
                {
                    Pointer<CMainChara> interiorChara8 = w.interiorChara;
                    callAt<void>(interiorChara8->chara.vtable->getPositionPtr, int(interiorChara8.address), int(frame + 0xc0));
                    EdDoorOpenSe(*EdInteriorDoorSound, frame + 0xc0);
                }
                if (w.interiorDoorWord < 0)
                {
                    w.interiorDoorWord = 0;
                    w.interiorGameMode = 2;
                }
                break;
            }
            case 2:
                w.interiorCamera = MainCamera_2.as<decomp::CCamera>();
                EdStopSoundSrc();
                if (edEventInfo().mapJumpBgmStop)
                    SndBgmFadeOutStop();
                else
                    w.edBeforeInBgm = -1;
                return 1;
            case 3:
            {
                w.interiorCamera = MainCamera_2.as<decomp::CCamera>();
                if (EdCheckViewMode())
                    w.interiorCamera = ViewCamera_2.as<decomp::CCamera>();
                Pointer<CMainChara> interiorChara2 = w.interiorChara;
                interiorChara2->chara.motionNo = 0;
                interiorChara2->chara.motionFlags = 0;
                interiorChara2->chara.motionOverride = -1.0f;
                vector33->x = 0.0f;
                vector33->y = 0.0f;
                vector33->z = 0.0f;
                Pointer<CMainChara> interiorChara3 = w.interiorChara;
                callAt<void>(interiorChara3->chara.vtable->setVelocity, int(interiorChara3.address), int(vector33.address));
                Pointer<CMainChara> interiorChara4 = w.interiorChara;
                callAt<void>(interiorChara4->chara.vtable->step, int(interiorChara4.address));
                Pointer<CMainChara> interiorChara5 = w.interiorChara;
                callAt<void>(interiorChara5->chara.vtable->shadowStep, int(interiorChara5.address));
                Pointer<CMainChara> interiorChara6 = w.interiorChara;
                callAt<void>(interiorChara6->chara.vtable->clothStep, int(interiorChara6.address), 0);
                for (int i = 0; turn(i < 10); i++)
                {
                    int n = i * 33;
                    int n2 = n * 160 + EdVillager.address;
                    CNPCharacter_Step(n2);
                    CNPCharacter_ShadowStep(n2);
                    CCharacter_ClothStep(n2, 0);
                }
                int edNowTalkChara = EdNowTalkChara();
                Float distance = CObject_GetDistance(w.interiorChara, edNowTalkChara);
                CObject_GetDir(w.interiorChara, edNowTalkChara, vector);
                Float f2 = -atan2f(-w.interiorChara->chara.shopTalkScale + (1.3f + asFloat(*Pointer<uint32_t>(edNowTalkChara + 180)) + vector->y), distance);
                Float atan2f2 = atan2f(vector->x, vector->z);
                Float edAGetViewAngleH = EdAGetViewAngleH();
                Float edAGetViewAngleV = EdAGetViewAngleV();
                Float angleInterpolate = AngleInterpolate(edAGetViewAngleH, atan2f2, 0.05f, 0);
                Float angleInterpolate2 = AngleInterpolate(edAGetViewAngleV, f2, 0.03f, 0);
                EdASetViewAngle(angleInterpolate, angleInterpolate2);
                EdEyeCamera(ViewCamera_2, w.interiorChara);
                if (EdCheckViewMode())
                {
                    Float f3 = angleInterpolate - atan2f2;
                    if (f3 < 0.0f)
                        f3 = -f3;
                    if (f3 >= 0.001f)
                        break;
                    Float f4 = angleInterpolate2 - f2;
                    if (f4 < 0.0f)
                        f4 = -f4;
                    if (f4 >= 0.001f)
                        break;
                }
                EdASetViewAngle(atan2f2, f2);
                *Pointer<uint32_t>(frame + 0x22c) = 0;
                int edCheckViewMode = EdCheckViewMode();
                int edTalkMode = EdTalkMode(w.interiorChara, 0, edCheckViewMode, frame + 0x22c);
                if (edTalkMode)
                {
                    if (edTalkMode == 2)
                        w.interiorEvents[0] = 3;
                    if (edTalkMode == 3)
                        w.interiorEvents[0] = 4;
                    if (edTalkMode == 4)
                    {
                        int n = *Pointer<uint32_t>(frame + 0x22c);
                        if (n > 0)
                            RunEvent2(n, w.interiorCamera);
                    }
                    w.interiorGameMode = 0;
                }
                break;
            }
            case 4:
            {
                w.interiorCamera = EventCamera_2.as<decomp::CCamera>();
                vector32->x = 0.0f;
                vector32->y = 0.0f;
                vector32->z = 0.0f;
                Pointer<CMainChara> interiorChara2 = w.interiorChara;
                callAt<void>(interiorChara2->chara.vtable->setVelocity, int(interiorChara2.address), int(vector32.address));
                edEventInfo().nowTime = w.interiorScale;
                int edEventMode = EdEventMode(EventCamera_2, 0);
                if (edEventMode)
                {
                    w.interiorGameMode = 0;
                    w.interiorCamera = MainCamera_2.as<decomp::CCamera>();
                    if (edEventMode == 7)
                    {
                        if (w.mapNo == 3 && !strcmp(EdInteriorName.address, 0x29b2c8 /* "i04h04" */))
                            *EdInteriorDoorSound = -1;
                        return 1;
                    }
                    if (edEventMode == 8)
                        return 99;
                    if (edEventMode == 9)
                        w.interiorGameMode = 3;
                    if (edEventInfo().resetCamera < 0)
                    {
                        CCamera_GetPos(EventCamera_2, frame + 0x90);
                        CCamera_GetRef(EventCamera_2, frame + 0xa0);
                        CCamera_SetPos(MainCamera_2, frame + 0x90);
                        CCamera_SetRef(MainCamera_2, frame + 0xa0);
                    }
                    w.interiorMapWord = 0;
                }
                VillagerCollision2();
                EdEventNPCStep();
                w.interiorEvents[1] = 0;
                break;
            }
            case 5:
                break;
            case 6:
            {
                Pointer<CMainChara> interiorChara2 = w.interiorChara;
                interiorChara2->chara.motionNo = interiorChara2->chara.motionNo;
                interiorChara2->chara.motionFlags = 1;
                interiorChara2->chara.motionOverride = -1.0f;
                Pointer<CMainChara> interiorChara3 = w.interiorChara;
                callAt<void>(interiorChara3->chara.vtable->step, int(interiorChara3.address));
                Pointer<CMainChara> interiorChara4 = w.interiorChara;
                callAt<void>(interiorChara4->chara.vtable->shadowStep, int(interiorChara4.address));
                for (int i = 0; turn(i < 10); i++)
                {
                    EdVillager[i].motionNo = EdVillager[i].motionNo;
                    EdVillager[i].motionFlags = 1;
                    EdVillager[i].motionOverride = -1.0f;
                    int n = (EdVillager + i).address;
                    CNPCharacter_Step(n);
                    CNPCharacter_ShadowStep(n);
                }
                break;
            }
            default:
                w.mapEscape = -1;
                if (EdMenuMode())
                {
                    w.interiorGameMode = 0;
                    EdExitMenu();
                    if (GetInteriorOutFlag())
                    {
                        EdViewModeOff();
                        return 1;
                    }
                    for (int i = 0; turn(i < 10); i++)
                    {
                        EdVillager[i].motionNo = EdVillager[i].motionNo;
                        EdVillager[i].motionFlags = 0;
                        EdVillager[i].motionOverride = -1.0f;
                        int n = (EdVillager + i).address;
                        CNPCharacter_Step(n);
                        CNPCharacter_ShadowStep(n);
                    }
                    return 0;
                }
                break;
            }
        }
        if (edEventInfo().lightChanged)
        {
            MGSetPLight(AddressOf(g_EdEventInfo, gap324[12]), AddressOf(g_EdEventInfo, gap324[76]));
            MGSetAmbient(AddressOf(g_EdEventInfo, ambientR));
        }
        Pointer<decomp::CCamera> interiorCamera = w.interiorCamera;
        callAt<void>(interiorCamera->vtable->step, int(interiorCamera.address), 1);
        CCamera_GetCameraMatrix(w.interiorCamera, frame + 0x40);
        CCamera_GetPos(w.interiorCamera, frame + 0xe0);
        CCamera_GetDir(w.interiorCamera, frame + 0xf0);
        MGSetViewMatrix2(frame + 0x40, frame + 0xe0);
        int i = 0;
        int interiorPartsNum;
        for (;;)
        {
            interiorPartsNum = w.interiorPartsNum;
            if (i >= interiorPartsNum)
                break;
            loopTurned();
            int n = i * 7;
            *Pointer<uint32_t>(i * 4 + (frame + 0) + 256) = n * 96 + InteriorParts.address;
            i++;
        }
        EdSetSoundSrcVol(w.interiorScale, frame + 0x100, interiorPartsNum, frame + 0xe0, frame + 0xf0);
        if (w.interiorGameMode != 7)
            MainDraw2();
        else
            EdFadeInOut();
        if (w.interiorGameMode == 6)
        {
            int texture2 = CTextureManager_GetTexture2(TexManager, 0x29b2d0 /* "frame_image" */, -1);
            if (EdInitModeFinish(w.interiorCamera, texture2))
                w.interiorGameMode = 7;
        }
        EdSaveFrameImageTask();
        if (!w.interiorGameMode && ((EdPadDown(16, 1) && w.interiorEvents[3] >= 2) || w.interiorEvents[0] || (!SystemMesCheck() && EdCheckItemOver())))
        {
            int n = 2;
            int interiorEvents = w.interiorEvents[0];
            if (interiorEvents)
            {
                n = interiorEvents;
                w.interiorEvents[0] = 0;
                printf(int(0x29b2e0 /* "%d\n" */), interiorEvents);
            }
            if (EdInitMenu(n))
            {
                SndSePlay(1, -1, 0);
                w.interiorGameMode = 6;
            }
        }
        if (!w.interiorEventClearDelaySet)
        {
            w.interiorEventClearDelay = 0;
            w.interiorEventClearDelaySet = 1;
        }
        if (CGamePad_Down2(GamePad, 128))
        {
            w.interiorEventClearDelay = 4;
            EdEventAllClear();
            w.simpleEvent = 0;
        }
        w.interiorEventClearDelay--;
        if (w.interiorEventClearDelay < 0)
            w.interiorEventClearDelay = 0;
        if (w.interiorEventClearDelay == 1)
            w.interiorStartEvent = 150;
        if (w.interiorGameMode != 4)
        {
            Pointer<CMainChara> interiorChara2 = w.interiorChara;
            if (interiorChara2->word11D0)
            {
                int eventNo = interiorChara2->eventNo;
                if (eventNo > 0)
                    w.interiorStartEvent = eventNo;
            }
        }
        if (*EdDebugEventEnable)
        {
            int interiorStartEvent = w.interiorStartEvent;
            if (interiorStartEvent > 0 || w.interiorSystemEvent > 0)
            {
                int interiorSystemEvent = w.interiorSystemEvent;
                if (interiorSystemEvent > 0)
                {
                    if (EdEventInit(interiorSystemEvent, EdNPCBuffer, w.edSystemEventData))
                    {
                        EdInitMesParam();
                        w.interiorGameMode = 4;
                    }
                }
                else if (EdEventInit(interiorStartEvent, EdNPCBuffer, w.edEventData))
                {
                    EdInitMesParam();
                    w.interiorGameMode = 4;
                }
                else if (edEventInfo().result == 9)
                {
                    EdInitMesParam();
                    w.interiorGameMode = 3;
                    w.simpleEvent = 0;
                }
                w.interiorStartEvent = -1;
                w.interiorSystemEvent = -1;
                goto L1;
            }
        }
        w.simpleEvent = 0;
    L1:
        if (w.interiorGameMode == 5 && CGamePad_Down(GamePad, 2048))
        {
            w.interiorGameMode = w.interiorReturnMode;
            DoEdSePlay(2, -1);
            PlayTimeCountFlag(1);
        }
        else
        {
            int interiorGameMode3 = w.interiorGameMode;
            if (interiorGameMode3 != 4 && w.interiorEvents[1] && w.interiorEvents[3] >= 2 && !interiorGameMode3)
            {
                w.interiorReturnMode = interiorGameMode3;
                w.interiorGameMode = 5;
                DoEdSePlay(1, -1);
                PlayTimeCountFlag(0);
            }
        }
        w.interiorEvents[1] = 0;
        if (!w.interiorJumpResultSet)
        {
            w.interiorJumpResult = 0;
            w.interiorJumpResultSet = 1;
        }
        if (CGamePad_AllOn(GamePad))
            w.interiorEvents[2] = 0;
        int interiorJumpResult = w.interiorJumpResult;
        int n;
        if (interiorJumpResult == 1)
        {
            w.interiorJumpResult = 0;
            MapJump(800, -1);
            n = 99;
        }
        else
        {
            w.interiorJumpResult = interiorJumpResult - 1;
            if (w.interiorJumpResult < 0)
                w.interiorJumpResult = 0;
            w.interiorEvents[2]++;
            w.interiorEvents[3]++;
            SndStep();
            n = 0;
        }
        return n;
    }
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
            CCamera_SetPos(EventCamera_2, frame + 0x30);
            CCamera_SetRef(EventCamera_2, frame + 0x40);
            CCameraFollow_FollowOff(EventCamera_2);
            CCamera_SetRoll(EventCamera_2, 0.0f);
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
            CCamera_SetPos(EventCamera_2, frame + 0x30);
            CCamera_SetRef(EventCamera_2, frame + 0x40);
            CCameraFollow_FollowOff(EventCamera_2);
        }
        w.interiorSystemEvent = a0;
    }

    // int GetCollision(CCPoly *, CBoxVu0 *): the inside view's own: the collision polygons near a box.
    DC_FUNCTION(0x19e920, "GetCollision__FP6CCPolyP7CBoxVu0", int, GetCollision2, (int a0, int a1))
    {
        int i = 0;
        for (int i2 = 0; turn(i2 < world().interiorPartsNum); i2++)
        {
            int n = i2 * 7;
            int collisionFrame = CMapObject_GetCollisionFrame(n * 96 + InteriorParts.address);
            if (collisionFrame)
                i += CFrame_PickUpNearPoly(collisionFrame, a0 + i * 80, a1);
        }
        return i;
    }

    // void VillagerCollision(): the inside view's own: the villagers' collisions.
    DC_FUNCTION(0x19e9e0, "VillagerCollision__Fv", void, VillagerCollision2, ())
    {
        Frame<0x120> frame;
        Pointer<FVector> vector(frame + 0x90);
        Pointer<BoxCorners> boxCorners(frame + 0xa0);
        World &w = world();
        int n1_Alloc, collision2;
        Float x4, z;
        int npcCollisionOf;
        int npcFootSoundOf;
        int interiorChara;
        for (int i = -1; turn(i < 10); i++)
        {
            Pointer<CNPCharacter> nPCharacter(nullptr);
            if (i >= 0)
            {
                int n = i * 33;
                nPCharacter = Pointer<CNPCharacter>(n * 160 + EdVillager.address);
                npcCollisionOf = g_EdEventInfo->npcCollisionOf[i];
                if (!CNPCharacter_CheckDraw(nPCharacter))
                    goto L1;
                callAt<void>(nPCharacter->vtable->getPositionPtr, int(nPCharacter.address), int(vector.address));
                npcFootSoundOf = g_EdEventInfo->npcFootSoundOf[i];
            }
            else
            {
                npcCollisionOf = edEventInfo().npcCollision;
                Pointer<CMainChara> interiorChara2 = w.interiorChara;
                callAt<void>(interiorChara2->chara.vtable->getPositionPtr, int(interiorChara2.address), int(vector.address));
                npcFootSoundOf = edEventInfo().npcFootSound;
            }
            w.workBuffer->used = 0;
            n1_Alloc = CDataAlloc2_1_Alloc(w.workBuffer, 2000);
            x4 = vector->x;
            boxCorners->maxX = 1.0f + x4;
            boxCorners->minX = x4 - 1.0f;
            z = vector->z;
            boxCorners->maxZ = 1.0f + z;
            boxCorners->minZ = z - 1.0f;
            boxCorners->maxY = 1000.0f;
            boxCorners->minY = -1000.0f;
            if (i >= 0)
                interiorChara = nPCharacter.address;
            else
                interiorChara = w.interiorChara.address;
            CCharacter_FootSoundEnable(interiorChara, 0);
            collision2 = GetCollision2(n1_Alloc, boxCorners);
            if (collision2 >= 301)
                printf(int(0x29b330 /* "cpoly over!!!! %d\n" */), collision2);
            if (collision2 <= 0)
                vector->y = 0.0f;
            else
            {
                vector->y += 20.0f;
                if (!GetFootPoly(vector, 1000.0f, frame + 0xd0, frame + 0xc0, n1_Alloc, collision2, 0))
                    vector->y = 0.0f;
                else
                {
                    sceVu0CopyVector(vector.address, frame + 0xc0);
                    CCharacter_FootSoundEnable(interiorChara, npcFootSoundOf);
                    if (npcFootSoundOf == 1)
                        CCharacter_SetFootSoundID(interiorChara, int16_t(*Pointer<uint16_t>(frame + 0x112)));
                }
            }
            if (npcCollisionOf)
            {
                if (i >= 0)
                    callAt<void>(nPCharacter->vtable->setPositionPtr, int(nPCharacter.address), int(vector.address));
                else
                {
                    Pointer<CMainChara> interiorChara2 = w.interiorChara;
                    callAt<void>(interiorChara2->chara.vtable->setPositionPtr, int(interiorChara2.address), int(vector.address));
                }
            }
        L1:
            ;
        }
    }

    // void LoadScript(): the inside view's own: its event scripts and its map info loaded.
    DC_FUNCTION(0x19b9a0, "LoadScript__Fv", void, LoadScript2, ())
    {
        Frame<0x140> frame;
        Pointer<FileSize> fileSize(frame + 0x13c);
        World &w = world();
        edScriptBuffer().used = 0;
        w.edEventData = edScriptBuffer().base + (edScriptBuffer().used << 4);
        sprintf(int(frame + 0x120), int(0x29b278 /* "_%d.mes" */), int(w.languageCode));
        strcpy(frame + 0xe0, w.interiorInfo.address);
        int strlen2 = strlen(frame + 0xe0);
        if (strlen2 > 0)
        {
            int n = int8_t(*Pointer<uint8_t>(strlen2 + (frame + 0) + 223));
            if (n == 109 || n == 110 || n == 101)
                *Pointer<uint8_t>(strlen2 + (frame + 0) + 223) = 0;
        }
        strcat(frame + 0xe0, frame + 0x120);
        printf(int(0x29b280 /* "mes = %s\n" */), int(frame + 0xe0));
        strcpy(frame + 0xa0, w.interiorInfo.address);
        int i = frame + 0xa0;
        int n = i;
        for (;;)
        {
            int n2 = int8_t(*Pointer<uint8_t>(i));
            if (!n2)
                break;
            loopTurned();
            if (int8_t(n2) == 47)
                n = i;
            i++;
        }
        *Pointer<uint8_t>(n) = 0;
        sprintf(int(frame + 0x20), int(0x29b290 /* "%s/event.stb" */), int(frame + 0xa0));
        if (LoadFile2(frame + 0x20, w.edEventData, fileSize, 0))
        {
            CDataAlloc2_1_Alloc(EdScriptBuffer, (fileSize->size >> 4) + 1);
            int n2 = edScriptBuffer().base + (edScriptBuffer().used << 4);
            if (LoadFile2(frame + 0xe0, n2, fileSize, 0))
                CDataAlloc2_1_Alloc(EdScriptBuffer, (fileSize->size >> 4) + 1);
            else
                n2 = 0;
            EdSetEventScript(w.edEventData, n2, EdScriptBuffer);
        }
        else
        {
            w.edEventData = 0;
            EdSetEventScript(0, 0, EdScriptBuffer);
            EdInitEventParam();
        }
        CDataAlloc2_1_Align64(EdScriptBuffer);
        w.edSystemEventData = edScriptBuffer().base + (edScriptBuffer().used << 4);
        if (LoadFile2(0x29b2a0 /* "gedit/system/event.stb" */, w.edSystemEventData, fileSize, 0))
        {
            CDataAlloc2_1_Alloc(EdScriptBuffer, (fileSize->size >> 4) + 1);
            return;
        }
        w.edSystemEventData = 0;
    }

    // void InitWorkBuffer(): the inside view's own: its work buffers set up.
    DC_FUNCTION(0x19bda0, "InitWorkBuffer__Fv", void, InitWorkBuffer2, ())
    {
        int used = edNPCBuffer().used;
        edWorkBuffer().base = (((edNPCBuffer().base + (used << 4)) >> 6) + 1) << 6;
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
        Pointer<FVector> vector(frame + 0x40);
        Pointer<FVector> vector2(frame + 0x50);
        Pointer<FVector> vector3(frame + 0x60);
        Pointer<CGroundWater> groundWater = Water;
        CCamera_GetPos(a0, vector);
        CCamera_GetDir(a0, vector3);
        vector3->y = 0.0f;
        sceVu0Normalize(vector3.address, vector3.address);
        int i = 0;
        while (turn(i <= 0))
        {
            if (groundWater->on)
            {
                int n = int(AddressOf(groundWater, water).address);
                sceVu0CopyVector(vector2.address, int(AddressOf(groundWater, pos).address));
                if (groundWater->groundWater[0])
                    vector2->x = vector->x + 50.0f * vector3->x;
                if (groundWater->groundWater[1])
                    vector2->y = vector->y;
                if (groundWater->groundWater[2])
                    vector2->z = vector->z + 50.0f * vector3->z;
                CFrame_SetRotation(n + 176, 0.0f, 0.0f, 0.0f);
                CFrame_SetPosition(n + 176, vector2);
                CWater_DrawVu1(n, g_mgRenderInfo, GetVif1Packet(), 0);
            }
            i++;
            groundWater = Pointer<CGroundWater>(groundWater.address + 944);
        }
    }

    // StepWater(): it calls CWater::CheckClip, fptosi, rand, CWater::Shake, CWater::Hamon.
    DC_FUNCTION(0x19dae0, "StepWater__Fv", void, StepWater, ())
    {
        Pointer<CGroundWater> groundWater = Water;
        int i = 0;
        while (turn(i <= 0))
        {
            if (groundWater->on && !CWater_CheckClip(AddressOf(groundWater, water)))
            {
                for (int i2 = 0; turn(i2 < 4); i2++)
                {
                    if (0.0f == groundWater->shakes[i2].height && 0.0f == groundWater->shakes[i2].spread)
                        break;
                    int fptosi2 = fptosi(groundWater->shakes[i2].row);
                    int fptosi3 = fptosi(groundWater->shakes[i2].column);
                    if (fptosi2 < 0)
                        fptosi2 = fptosi(Float(groundWater->water.rows) * Float(rand()) / 2.1474836e+09f);
                    if (fptosi3 < 0)
                        fptosi3 = fptosi(Float(groundWater->water.rows) * Float(rand()) / 2.1474836e+09f);
                    Float f2 = Float(rand());
                    CWater_Shake(AddressOf(groundWater, water), fptosi2, fptosi3, groundWater->shakes[i2].height + groundWater->shakes[i2].spread * f2 / 2.1474836e+09f);
                }
                CWater_Hamon(AddressOf(groundWater, water));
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
        Pointer<ReadBGRequest> readBGFile(GetReadBGFile(2));
        if (!readBGFile)
            return;
        int i = int(AddressOf(readBGFile, path[0]).address);
        for (;;)
        {
            int n = int8_t(*Pointer<uint8_t>(i));
            if (!n)
                break;
            loopTurned();
            if (int8_t(n) == 46)
            {
                i++;
                break;
            }
            i++;
        }
        int n = 0;
        CTextureAnime_Initialize(TexAnime_2, 0, 0);
        int n2 = 0;
        if (!strcmp(i, 0x29b348 /* "img" */))
            editInTexData().tex0 = readBGFile->data;
        else
        {
            if (GetPackFileExt(readBGFile->data, 0x29b348 /* "img" */, frame + 0x58, 1, 0, 0) > 0)
                editInTexData().tex0 = *Pointer<uint32_t>(frame + 0x58);
            if (GetPackFileExt(readBGFile->data, 0x29b350 /* "cfg" */, frame + 0x58, 1, frame + 0x5c, 0) > 0)
            {
                CTextureAnime_Initialize(TexAnime_2, TexAnimeData_2, 64);
                n = *Pointer<uint32_t>(frame + 0x58);
                n2 = *Pointer<uint32_t>(frame + 0x5c);
                for (int i2 = 0; turn(i2 < 64); i2++)
                    CTexAnimeData_Initialize(TexAnimeData_2 + i2 * 88);
            }
        }
        CTextureManager_LoadTextureBlockEX(TexManager, 15, texdata_4);
        if (n)
            CTextureAnime_LoadCFGFile(TexAnime_2, n, n2);
        CDataAlloc2_1_Alloc(EdNPCBuffer, (readBGFile->size >> 4) + 1);
    }

    // LoadChara(): a leaf (no calls).
    DC_FUNCTION(0x19eec0, "LoadChara__Fv", void, LoadChara, ())
    {
    }
}
