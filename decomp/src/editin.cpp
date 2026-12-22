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
    DC_FUNCTION(0x19be30, "EditInInit__FfPc", void, EditInInit, (Float scale, Pointer<char> name))
    {
        Frame<0x60> frame;
        Pointer<FVector> vector(frame + 0x40);
        Pointer<FVector> vector2(frame + 0x50);
        World &w = world();
        MGSetFogParm(Float(10000), Float(50000), 0, 0, 0, 255.0f, 255.0f);
        memset(w.interiorInfo, 0, 17600);
        w.interiorInfo->projection = 800.0f;
        strcpy(w.interiorInfo, name);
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
        Pointer<ReadBGRequest> readBGFile = GetReadBGFile(1);
        if (readBGFile)
        {
            int n1_Alloc = CDataAlloc2_1_Alloc(EdNPCBuffer, (readBGFile->size >> 4) + 1);
            memcpy(n1_Alloc, readBGFile->data, readBGFile->size);
            LoadInfo(n1_Alloc, readBGFile->size);
        }
        LoadData();
        int used = edNPCBuffer().used;
        int size = edNPCBuffer().size - used;
        edVillagerBuffer().base = edNPCBuffer().base + (used << 4);
        edVillagerBuffer().size = size;
        edVillagerBuffer().used = 0;
        printf(0x29b2b8 /* "buffer %d\n" */, size);
        LoadChara();
        MGSetRenderInfo(w.interiorInfo->projection, 5.0f, Float(65535));
        Pointer<InteriorInfo> interiorInfo = w.interiorInfo;
        MGSetPLight(AddressOf(interiorInfo, lights), AddressOf(interiorInfo, lights.colours[0]));
        MGSetAmbient(AddressOf(w.interiorInfo, ambientR));
        MGSetBGColor(AddressOf(w.interiorInfo, bgColorR));
        w.interiorChara = w.edExchangeInfo.chara.as<CMainChara>();
        w.interiorCameraDistance = 1;
        Pointer<CMainChara> interiorChara = w.interiorChara;
        if (interiorChara)
            interiorChara->chara.vtable->setPositionXyz(interiorChara, Float(0.0f), Float(0.0f), Float(0.0f));
        EdFadeIn(64, 0.0f, 0.0f, 0.0f);
        w.interiorDoorWord = 0;
        w.interiorGameMode = 0;
        w.interiorChara->chara.clothWind = 0;
        Pointer<CMainChara> interiorChara2 = w.interiorChara;
        interiorChara2->chara.vtable->setPositionXyz(interiorChara2, Float(0.0f), Float(0.0f), Float(0.0f));
        Pointer<CMainChara> interiorChara3 = w.interiorChara;
        interiorChara3->chara.vtable->setRotationXyz(interiorChara3, Float(0.0f), Float(0.0f), Float(0.0f));
        GetMapJumpPos(w.interiorChara);
        Pointer<CMainChara> interiorChara4 = w.interiorChara;
        interiorChara4->chara.vtable->clothStep(interiorChara4, -1);
        if (int(*EdInteriorDoorSound) >= 0)
        {
            copyBytes(vector2, 0x26a640, 16);
            Pointer<CMainChara> interiorChara5 = w.interiorChara;
            interiorChara5->chara.vtable->getPositionPtr(interiorChara5, vector);
            vector->z -= 10.0f;
            SndSetCamera2(vector, vector2);
            Pointer<CMainChara> interiorChara6 = w.interiorChara;
            interiorChara6->chara.vtable->getPositionPtr(interiorChara6, vector);
            EdDoorCloseSe(*EdInteriorDoorSound, vector);
        }
        EdMoveCharaInit();
        w.interiorCameraFrame = 0;
        w.interiorMapWord = 0;
        CCameraFollow_FollowOff(MainCamera_2);
        w.interiorCamera = MainCamera_2.as<CCamera>();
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
        printf(0x29b2b8 /* "buffer %d\n" */, edWorkBuffer().size - edWorkBuffer().used);
        EdSaveFrameImageInit();
        EdInitMenu(-1);
        EdInitSoundSrc();
    }

    // void MoveCamera(CCameraFollow *follow), the interior's: the right stick turns the camera (its x by a step) and
    // raises it (its y, the height kept above 30), buttons 8 and 4 turn it by fixed steps, and button 0x10 steps its
    // distance through 20, 60 and 100 (the table at 0x26A690). s0 follow; f20 the stick's x (saved at sp + 0).
    DC_FUNCTION(0x19e080, "MoveCamera__FP13CCameraFollow", void, MoveCamera2, (Pointer<CCameraFollow> follow))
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
    DC_FUNCTION(0x17ede0, "GotoInterior__FPciiP14ED_EVENT_PARAMi", void, GotoInterior, (Pointer<char> name, int entrance, int door, Pointer<EdEventParam> event2, int runEvent))
    {
        Frame<0x150> frame;
        Pointer<uint32_t> values(frame + 0x70);
        Pointer<uint8_t> bytes(frame + 0x90);
        Pointer<uint8_t> edEventParam(frame + 0xd0);
        Pointer<FVector> vector(frame + 0xe0);
        Pointer<FVector> vector2(frame + 0xf0);
        Pointer<FVector> vector3(frame + 0x100);
        Pointer<FVector> pos(frame + 0x130);
        Pointer<FVector> ref(frame + 0x140);
        World &w = world();
        int doorOpen = door;
        copyBytes(values, 0x269480, 20);
        int edGetTime = EdGetTime(w.editNowTime);
        strcpy(EdInteriorName, name);
        sprintf(bytes, 0x29ac68 /* "%sin/%s/%s%s" */, EditDataDir, name, name, values[edGetTime]);
        sprintf(interior_map_name, 0x29ac78 /* "%s" */, bytes);
        w.interiorEntrance = entrance;
        edNPCBuffer().used = 0;
        if (!event2)
        {
            doorOpen = 0;
        }
        w.edDoorObjects = 0;
        if (event2)
            w.edDoorObjects = event2->point->target;
        w.doorOpen = doorOpen;
        w.edFadeFrames = 160;
        w.gameMode = 11;
        *EdInteriorDoorSound = -1;
        if (doorOpen)
        {
            w.interiorThroughDoor = 1;
            *EdInteriorDoorSound = event2->point->value20;
            int edGetDoorMotion = EdGetDoorMotion(event2->point->value20, doorOpen > 0);
            Pointer<CMainChara> edChara = w.edChara;
            edChara->chara.motionNo = edGetDoorMotion;
            edChara->chara.motionFlags = 6;
            edChara->chara.motionOverride = -1.0f;
            sceVu0CopyVector(fix_chara_pos, AddressOf(event2, gap008[8]));
            sceVu0CopyVector(fix_chara_rot, AddressOf(event2, gap008[40]));
            Pointer<CMainChara> edChara2 = w.edChara;
            edChara2->chara.vtable->setPositionPtr(edChara2, fix_chara_pos);
            Pointer<CMainChara> edChara3 = w.edChara;
            edChara3->chara.vtable->setRotationXyz(edChara3, Float(fixCharaRot().x), Float(fixCharaRot().y), Float(fixCharaRot().z));
            Pointer<CMainChara> edChara4 = w.edChara;
            edChara4->chara.vtable->clothStep(edChara4, -1);
            sceVu0CopyVector(fix_camera_pos, AddressOf(event2, gap008[24]));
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
            if (EdSearchEvent(edEventParam, name, 0, w.editNowTime))
            {
                sceVu0CopyVector(fix_chara_pos, vector);
                sceVu0CopyVector(fix_chara_rot, vector3);
                Pointer<CMainChara> edChara = w.edChara;
                edChara->chara.vtable->setPositionPtr(edChara, fix_chara_pos);
                Pointer<CMainChara> edChara2 = w.edChara;
                edChara2->chara.vtable->setRotationXyz(edChara2, Float(fixCharaRot().x), Float(fixCharaRot().y), Float(fixCharaRot().z));
                sceVu0CopyVector(fix_camera_pos, vector2);
                CCamera_SetPos(MainCamera, fix_camera_pos);
                CCamera_SetRef2(MainCamera, fixCharaPos().x, 14.0f + fixCharaPos().y, fixCharaPos().z);
            }
            else
            {
                // where the player and the camera are
                Pointer<CMainChara> edChara = w.edChara;
                edChara->chara.vtable->getPositionPtr(edChara, pos);
                Pointer<CMainChara> edChara2 = w.edChara;
                edChara2->chara.vtable->getRotationPtr(edChara2, ref);
                sceVu0CopyVector(fix_chara_pos, pos);
                sceVu0CopyVector(fix_chara_rot, ref);
                CCamera_GetPos(MainCamera, pos);
                CCamera_GetRef(MainCamera, ref);
                sceVu0CopyVector(fix_camera_pos, pos);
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
        Pointer<uint8_t> bytes(frame + 0x50);
        Pointer<FVector> vector(frame + 0x60);
        Pointer<IntRect> intRect(frame + 0x70);
        Pointer<FVector> ref(frame + 0x80);
        Pointer<uint32_t> values(frame + 0x90);
        Pointer<FVector> pos(frame + 0xc0);
        Pointer<IntRect> intRect2(frame + 0xe0);
        Pointer<IntRect> intRect3(frame + 0xf0);
        Pointer<GsTex0Reg> gsTex0Reg(frame + 0x100);
        Pointer<GsTex0Reg> gsTex0Reg2(frame + 0x108);
        Pointer<GsZbufReg> gsZbufReg(frame + 0x110);
        Pointer<char> name(frame + 0x118);
        World &w = world();
        if (w.edDrawOff)
            return;
        if (w.interiorGameMode == 5)
            w.texAnimeStopped = 1;
        else
            w.texAnimeStopped = 0;
        w.edMapFlag[0] = edEventInfo().drawBack;
        w.edMapFlag[1] = edEventInfo().drawShadow;
        Pointer<CMainChara> interiorChara = w.interiorChara;
        interiorChara->chara.vtable->getPositionPtr(interiorChara, bytes);
        fptosi(w.interiorScale / 3.0f);
        if (!w.edMapFlag[0])
        {
            CTextureManager_ReloadTexture(TexManager, GetVif1Packet(), 15);
            CTextureAnime_TexAnime(TexAnime_2, 15);
            setTexAnim();
            copyBytes(vector, 0x26a650, 16);
            for (int interiorPartsNum = 0; turn(interiorPartsNum < w.interiorPartsNum); interiorPartsNum++)
            {
                int n = interiorPartsNum * 7;
                CMapParts_DrawParts(n * 96 + InteriorParts.address, w.interiorScale, vector, 0, 0, 0);
            }
        }
        MGGetFBuffTex(gsTex0Reg);
        *intRect = {0, 0, 640, 224};
        Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, 0x29b310 /* "water_buff" */, -1);
        gsTex0Reg2->value = texture->tex0;
        MGMoveImage(gsTex0Reg, intRect, gsTex0Reg2, 0, 0, 0);
        CCamera_GetRef(MainCamera_2, ref);
        gsZbufReg->value = *mgZBuffer;
        *Pointer<uint8_t>(frame + 0x114) = (*Pointer<uint8_t>(frame + 0x114) & -2) | 1;
        MGSetGsZBUF(gsZbufReg);
        DrawWaterSurface(w.interiorCamera);
        MGSetGsZBUF(mgZBuffer);
        if (w.interiorGameMode == 4)
            EdEventBackSpriteDraw();
        if (w.interiorGameMode == 4)
            EdDrawItem();
        Pointer<EdEventInfo> edEventInfo2(nullptr);
        int n = 3;
        int n2 = values.address;
        if (EdCheckViewMode())
            n = 0;
        int interiorGameMode = w.interiorGameMode;
        if (interiorGameMode == 2)
            n2 = 0;
        else
        {
            for (int i = 0; turn(i < 10); i++)
                values[i] = 3;
        }
        if (interiorGameMode == 4)
        {
            edEventInfo2 = g_EdEventInfo;
            n = 3;
        }
        EdDrawCharacter(w.interiorChara, n, 10, EdVillager, n2, 1, edEventInfo2);
        CTextureManager_ReloadTexture(TexManager, GetVif1Packet(), 24);
        copyBytes(pos, 0x26a660, 16);
        if (w.interiorGameMode != 5 || !w.edPaused)
        {
            EditEffectStep();
            EffectMacroStep(pos);
            CEffectGroup_Step(EdEffectGroup, 1);
            for (int i = 0; turn(i < 4); i++)
                CCharacter_Step(MotionParts_2 + i * 4528);
        }
        EditEffectStep2();
        if (!w.edMapFlag[0])
        {
            Pointer<EditEffectInfo> editEffectInfo = AddressOf(w.interiorInfo, gap1D30[0]).as<EditEffectInfo>();
            int mapEffectCount = 0;
            while (turn(mapEffectCount < w.mapEffectCount))
            {
                if (CheckEditEffect(editEffectInfo, w.interiorScale))
                    DrawEditEffect(editEffectInfo, w.interiorCamera, EdEffectGroup);
                mapEffectCount++;
                editEffectInfo++;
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
            int n3 = *Pointer<int16_t>(0x2a1f9c /* "e" */);
            *name.as<uint32_t>() = *Pointer<uint32_t>(0x2a1f98 /* "pause" */);
            *Pointer<uint16_t>(name.address + 4) = n3;
            if (w.interiorGameMode == 5 || w.edPaused)
            {
                CTextureManager_ReloadTexture(TexManager, GetVif1Packet(), 20);
                MGFillBox(Rect(0, 0, 10240, 3584), 0, 0, 0, 64);
                setbilinear(0);
                *intRect3 = {0, 0, 128, 40};
                *intRect2 = {256, 204, 128, 40};
                int vif1Packet = GetVif1Packet();
                set2DSprite3(vif1Packet, CTextureManager_GetTexture2(TexManager, name, -1), intRect2, intRect3, 128);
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
        Pointer<uint8_t> bytes(frame + 0x60);
        Pointer<FVector> vector(frame + 0x180);
        Pointer<FVector> vector2(frame + 0x190);
        Pointer<FVector> vector3(frame + 0x1a0);
        Pointer<FVector> vector4(frame + 0x1b0);
        World &w = world();
        w.mapRecords = Pointer<EditPartFunction>(operator_new_array(24576, edNPCBuffer().base + (edNPCBuffer().used << 4)));
        CDataAlloc2_1_Alloc(EdNPCBuffer, 1536);
        for (int i = 0; turn(i < 128); i++)
            w.mapRecords[i].kind = 0;
        w.mapRecordCount = 0;
        Pointer<ReadBGRequest> readBGFile = GetReadBGFile(0);
        int data = 0;
        if (readBGFile)
            data = readBGFile->data;
        int index = 0;
        Pointer<CFrame> collisionFrame2;
        int mapRecordCount;
        do
        {
            int pTS2 = SearchPTS2(data, index);
            if (!pTS2)
                break;
            LoadPTS(InteriorParts + index, pTS2);
            InteriorParts[index].index = index;
            InteriorParts[index].category = 15;
            int mapRecordCount2 = w.mapRecordCount;
            int funcPoint = GetFuncPoint(index, pTS2, w.mapRecords + mapRecordCount2);
            w.mapRecordCount += funcPoint;
            int interiorEntrance = w.interiorEntrance;
            if (interiorEntrance >= 0)
            {
                Pointer<EditPartsInfo> partsInfo(CEditPartsInfo_GetPartsInfo(g_EditPartsInfo, interiorEntrance));
                if (partsInfo)
                {
                    copyBlock(bytes, partsInfo, 232, 8);
                    EdPartsObjectOnOff(InteriorParts + index, partsInfo, w.edDoorObjects + 1);
                }
            }
            for (int frame2 = 0; turn(frame2 < 9); frame2++)
                editInLoadDataFrame->frames[frame2] = nullptr;
            for (int frame2 = 0; turn(frame2 < 4); frame2++)
                editInLoadDataFrame->frames[frame2] = InteriorParts[index].frames[frame2];
            editInLoadDataFrame->frames[4] = InteriorParts[index].extraModelA.as<CFrame>();
            editInLoadDataFrame->frames[5] = CMapObject_GetCollisionFrame(InteriorParts + index);
            editInLoadDataFrame->frames[6] = InteriorParts[index].extraModelB.as<CFrame>();
            editInLoadDataFrame->frames[7] = InteriorParts[index].subFrame;
            Pointer<CFrame> collisionFrame22 = InteriorParts[index].collisionFrame2;
            if (!collisionFrame22)
                collisionFrame2 = nullptr;
            else
            {
                CFrame_SetPosition2(collisionFrame22, InteriorParts[index].positionX, InteriorParts[index].positionY, InteriorParts[index].positionZ);
                CFrame_SetRotation(InteriorParts[index].collisionFrame2, InteriorParts[index].rotationX, InteriorParts[index].rotationY, InteriorParts[index].rotationZ);
                collisionFrame2 = InteriorParts[index].collisionFrame2;
            }
            editInLoadDataFrame->frames[8] = collisionFrame2;
            Pointer<EditPartFunction> editPartFunction = w.mapRecords + mapRecordCount2;
            w.mapEffectCount = 32;
            for (int effect = 0; turn(effect < 24); effect++)
            {
                InteriorParts[index].effectUsed[effect] = 0;
                InteriorParts[index].effects[effect] = nullptr;
            }
            for (;;)
            {
                mapRecordCount = w.mapRecordCount;
                if (mapRecordCount2 >= mapRecordCount)
                    break;
                loopTurned();
                EnterPartsEffect(InteriorParts + index, editPartFunction, AddressOf(w.interiorInfo, gap1D30[0]), 32);
                int interiorObjAnimes = w.interiorObjAnimes;
                if (interiorObjAnimes < 32 && InitObjAnime4(AddressOf(editInLoadDataFrame, frames[0]), 9, editPartFunction, AddressOf(w.interiorInfo, objAnimes[interiorObjAnimes])))
                    w.interiorObjAnimes++;
                mapRecordCount2++;
                editPartFunction++;
            }
            EdInitEventPoint(InteriorParts + index, 0, w.mapRecords, mapRecordCount, AddressOf(w.interiorInfo, gap1D30[3584]), 32);
            index++;
        } while (turn(true));
        w.interiorPartsNum = index;
        int i = 0;
        int mapRecordCount2;
        for (;;)
        {
            mapRecordCount2 = w.mapRecordCount;
            if (i >= mapRecordCount2)
                break;
            loopTurned();
            Pointer<EditPartFunction> mapRecords = w.mapRecords;
            mapRecords[i].frame = InteriorParts[mapRecords[i].frame].frames[0].address;
            int mapFlag = w.mapRecords[i].mapFlag;
            if (mapFlag > 0 && !CSaveData_GetMapInitFlag(w.saveDataPtr, w.mapNo, mapFlag))
            {
                CSaveData_SetMapInitFlag(w.saveDataPtr, w.mapNo, w.mapRecords[i].mapFlag, 1);
                Pointer<EditPartFunction> mapRecords2 = w.mapRecords;
                CSaveData_SetMapFlag(w.saveDataPtr, w.mapNo, mapRecords2[i].mapFlag, !mapRecords2[i].startState);
            }
            i++;
        }
        w.interiorBoxes = 0;
        Pointer<EditPartFunction> mapRecords = w.mapRecords;
        int i2 = 0;
        while (turn(i2 < mapRecordCount2))
        {
            if (mapRecords->kind == 7)
                w.interiorBoxes++;
            i2++;
            mapRecords++;
        }
        for (int i3 = 0; turn(i3 < 4); i3++)
        {
            Pointer<InteriorInfo> interiorInfo = w.interiorInfo;
            Pointer<CCharacter> character2 = (MotionParts_2 + i3 * 4528).as<CCharacter>();
            CCharacter_Initialize(character2);
            if (interiorInfo->gap1D30[i3 * 100 + 8192])
            {
                LoadFile(AddressOf(interiorInfo, gap1D30[i3 * 100 + 8192]), w.readBuffer, 0);
                CCharacter_LoadPackData23(character2, w.readBuffer, 0x29b358 /* "info.cfg" */, EdNPCBuffer, i3 + 50, EdNPCBuffer, 0);
                CCharacter_SetPosition3(character2, asFloat(*AddressOf(interiorInfo, gap1D30[i3 * 100 + 8256]).as<uint32_t>()), asFloat(*AddressOf(interiorInfo, gap1D30[i3 * 100 + 8260]).as<uint32_t>()), asFloat(*AddressOf(interiorInfo, gap1D30[i3 * 100 + 8264]).as<uint32_t>()));
                CCharacter_SetRotation3(character2, asFloat(*AddressOf(interiorInfo, gap1D30[i3 * 100 + 8268]).as<uint32_t>()), asFloat(*AddressOf(interiorInfo, gap1D30[i3 * 100 + 8272]).as<uint32_t>()), asFloat(*AddressOf(interiorInfo, gap1D30[i3 * 100 + 8276]).as<uint32_t>()));
                CCharacter_SetScale2(character2, asFloat(*AddressOf(interiorInfo, gap1D30[i3 * 100 + 8280]).as<uint32_t>()), asFloat(*AddressOf(interiorInfo, gap1D30[i3 * 100 + 8284]).as<uint32_t>()), asFloat(*AddressOf(interiorInfo, gap1D30[i3 * 100 + 8288]).as<uint32_t>()));
            }
        }
        for (int i3 = 0; turn(i3 <= 0); i3++)
            Water[i3].on = 0;
        for (int i3 = 0; turn(i3 <= 0); i3++)
        {
            Pointer<InteriorInfo> interiorInfo = w.interiorInfo;
            if (Pointer<InteriorInfo>(interiorInfo.address + i3 * 192)->waterSurface.sizeX <= 0)
                return;
            Pointer<CWater> water = AddressOf(Water + i3, water);
            copyBytes(vector, 0x26a770, 16);
            vector->x.bits = *Pointer<uint32_t>(interiorInfo.address + i3 * 192 + 16096);
            vector->y.bits = *Pointer<uint32_t>(interiorInfo.address + i3 * 192 + 16100);
            vector->z.bits = *Pointer<uint32_t>(interiorInfo.address + i3 * 192 + 16104);
            copyBytes(vector2, 0x26a780, 16);
            vector2->x.bits = *Pointer<uint32_t>(interiorInfo.address + i3 * 192 + 16112);
            vector2->y.bits = *Pointer<uint32_t>(interiorInfo.address + i3 * 192 + 16100);
            vector2->z.bits = *Pointer<uint32_t>(interiorInfo.address + i3 * 192 + 16104);
            copyBytes(vector3, 0x26a790, 16);
            vector3->x.bits = *Pointer<uint32_t>(interiorInfo.address + i3 * 192 + 16096);
            vector3->y.bits = *Pointer<uint32_t>(interiorInfo.address + i3 * 192 + 16100);
            vector3->z.bits = *Pointer<uint32_t>(interiorInfo.address + i3 * 192 + 16120);
            copyBytes(vector4, 0x26a7a0, 16);
            vector4->x.bits = *Pointer<uint32_t>(interiorInfo.address + i3 * 192 + 16112);
            vector4->y.bits = *Pointer<uint32_t>(interiorInfo.address + i3 * 192 + 16100);
            vector4->z.bits = *Pointer<uint32_t>(interiorInfo.address + i3 * 192 + 16120);
            Water[i3].on = 1;
            strcpy(Water + i3, interiorInfo.address + i3 * 192 + 16064);
            Water[i3].partsNo = Pointer<WaterSurfaceInfo>(interiorInfo.address + i3 * 192 + 16064)->partsNo;
            sceVu0CopyVector(AddressOf(Water + i3, pos), interiorInfo.address + i3 * 192 + 16128);
            for (int i4 = 0; turn(i4 < 3); i4++)
                Water[i3].groundWater[i4] = interiorInfo->waterSurface.groundWater[i4 + i3 * 48];
            for (int i4 = 0; turn(i4 < 4); i4++)
            {
                int n = i4 << 4;
                sceVu0CopyVector((Water + i3).address + n + 80, interiorInfo.address + i3 * 192 + 16064 + n + 128);
            }
            CWater_SetVertex(water, vector, vector2, vector3, vector4);
            CFrame_SetPosition(water.address + 176, interiorInfo.address + i3 * 192 + 16128);
            CWater_SetSize(water, Pointer<WaterSurfaceInfo>(interiorInfo.address + i3 * 192 + 16064)->sizeX, Pointer<WaterSurfaceInfo>(interiorInfo.address + i3 * 192 + 16064)->sizeZ, EdNPCBuffer);
            CWater_SetParam(water, interiorInfo->waterSurface.params[i3 * 48], interiorInfo->waterSurface.params[i3 * 48 + 1], interiorInfo->waterSurface.params[i3 * 48 + 2], interiorInfo->waterSurface.params[i3 * 48 + 3]);
            CWater_SetColor(water, *Pointer<uint8_t>(interiorInfo.address + i3 * 192 + 16144), *AddressOf(interiorInfo, waterSurface.color[i3 * 48 + 1]).as<uint8_t>(), *AddressOf(interiorInfo, waterSurface.color[i3 * 48 + 2]).as<uint8_t>(), 128);
        }
    }

    // void MoveCharacter(): an interior's walk: the move info (0x1D19690..), EdMoveChara; with edDebugCamera button
    // 0x20 switches the free camera (interiorFreeCamera, the camera's place kept); the follow camera on or off,
    // MoveCamera, the events (RunSystemEvent, RunEvent), a door's map jump (SearchMapJump, GetDoorPos, the fade).
    DC_FUNCTION(0x19dcf0, "MoveCharacter__Fv", void, MoveCharacter, ())
    {
        Frame<0x70> frame;
        Pointer<FVector> out(frame + 0x20);
        Pointer<FVector> pos(frame + 0x30);
        Pointer<uint32_t> values(frame + 0x40);
        Pointer<FVector> dir(frame + 0x50);
        Pointer<int> kind(frame + 0x6c);
        World &w = world();
        edMoveCharaInfo().scale = w.interiorScale;
        edMoveCharaInfo().camera = MainCamera_2.as<CCamera>();
        edMoveCharaInfo().viewCamera = ViewCamera_2.as<CCamera>();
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
            w.interiorFreeCamera = !w.interiorFreeCamera;
            CCamera_GetPos(MainCamera_2, fix_pos);
        }
        if (w.interiorFreeCamera)
            CCameraFollow_FollowOff(MainCamera_2);
        else
        {
            CCameraFollow_FollowOn(MainCamera_2);
            Pointer<CMainChara> interiorChara = w.interiorChara;
            interiorChara->chara.vtable->getPositionPtr(interiorChara, out);
            CCameraFollow_SetFollow(MainCamera_2, out->x, 14.0f + out->y, out->z);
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
        copyBytes(values, 0x26a670, 32);
        Pointer<CMainChara> interiorChara = w.interiorChara;
        interiorChara->chara.vtable->getPositionPtr(interiorChara, pos);
        Pointer<CMainChara> interiorChara2 = w.interiorChara;
        interiorChara2->chara.vtable->getRotationPtr(interiorChara2, dir);
        Pointer<EditPartFunction> mapJump = SearchMapJump(pos, dir);
        if (!mapJump)
            return;
        EdMoveCharaInit();
        *kind = 0;
        w.interiorDoorWord = 140;
        if (mapJump)
            GetDoorPos(mapJump->id, pos, dir, EdInteriorDoorSound, kind);
        Pointer<CMainChara> interiorChara3 = w.interiorChara;
        interiorChara3->chara.motionNo = *kind;
        interiorChara3->chara.motionFlags = 6;
        interiorChara3->chara.motionOverride = -1.0f;
        sceVu0CopyVector(fix_chara_pos_2, pos);
        sceVu0CopyVector(fix_chara_rot_2, dir);
        Pointer<CMainChara> interiorChara4 = w.interiorChara;
        interiorChara4->chara.vtable->setPositionPtr(interiorChara4, fix_chara_pos_2);
        Pointer<CMainChara> interiorChara5 = w.interiorChara;
        interiorChara5->chara.vtable->setRotationXyz(interiorChara5, editInFixCharaRot().x, editInFixCharaRot().y, editInFixCharaRot().z);
        Pointer<CMainChara> interiorChara6 = w.interiorChara;
        interiorChara6->chara.vtable->step(interiorChara6);
        Pointer<CMainChara> interiorChara7 = w.interiorChara;
        interiorChara7->chara.vtable->clothStep(interiorChara7, -1);
        w.interiorGameMode = 1;
        EdFadeOut(100, 0.0f, 0.0f, 0.0f);
    }

    // int EditInLoop(): an interior's frame by its GameMode: the characters, the camera, the talk and the events, the
    // door out, the map jumps; MainDraw. 99 to leave.
    DC_FUNCTION(0x19c2b0, "EditInLoop__Fv", int, EditInLoop, ())
    {
        Frame<0x230> frame;
        Pointer<FMatrix> matrix(frame + 0x40);
        Pointer<FVector> out(frame + 0x80);
        Pointer<FVector> pos(frame + 0x90);
        Pointer<FVector> ref(frame + 0xa0);
        Pointer<FVector3> vector3(frame + 0xb0);
        Pointer<FVector> out2(frame + 0xc0);
        Pointer<FVector> delta(frame + 0xd0);
        Pointer<FVector> pos2(frame + 0xe0);
        Pointer<FVector> dir(frame + 0xf0);
        Pointer<uint32_t> values(frame + 0x100);
        Pointer<FVector3> vector32(frame + 0x200);
        Pointer<FVector3> vector33(frame + 0x210);
        Pointer<int> value(frame + 0x22c);
        World &w = world();
        if (!EdSystemMesCheck() && !EdCheckItemOver())
            EdSetKeyMode(65535);
        else
            EdSetKeyMode(0);
        if (EdPadDown(2048, 4))
            w.interiorEvents[1] = 1;
        Float projScaleX = w.interiorScale / 3.0f;
        fptosi(projScaleX);
        if (w.interiorGameMode != 14)
        {
            if (!EdCheckViewMode())
            {
                projScaleX = w.interiorInfo->projection;
                MGSetRenderInfo(projScaleX, 5.0f, Float(65535));
            }
            else
            {
                projScaleX = 600.0f;
                MGSetRenderInfo(600.0f, 4.0f, Float(65535));
            }
        }
        Pointer<CMainChara> interiorChara = w.interiorChara;
        interiorChara->chara.vtable->getPositionPtr(interiorChara, out);
        int interiorGameMode = w.interiorGameMode;
        if (interiorGameMode != 5 && interiorGameMode != 7 && interiorGameMode != 6)
        {
            Pointer<ObjAnimeSeq> seq = AddressOf(w.interiorInfo, objAnimes[0]);
            int interiorObjAnimes = 0;
            while (turn(interiorObjAnimes < w.interiorObjAnimes))
            {
                int word88 = seq->word88;
                if (word88 <= 0 || !EdGetMapFlag(word88))
                    ObjAnimePlay(seq);
                interiorObjAnimes++;
                seq++;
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
                    Pointer<CNPCharacter> nPCharacter(n * 160 + EdVillager.address);
                    CNPCharacter_Step(nPCharacter);
                    CNPCharacter_ShadowStep(nPCharacter);
                    CCharacter_ClothStep(nPCharacter, 0);
                }
                w.interiorCamera = MainCamera_2.as<CCamera>();
                if (EdCheckViewMode())
                    w.interiorCamera = ViewCamera_2.as<CCamera>();
                break;
            case 1:
            {
                w.interiorCamera = MainCamera_2.as<CCamera>();
                *vector3 = {0.0f, 0.0f, 0.0f};
                Pointer<CMainChara> interiorChara2 = w.interiorChara;
                interiorChara2->chara.vtable->setVelocity(interiorChara2, vector3);
                Pointer<CMainChara> interiorChara3 = w.interiorChara;
                interiorChara3->chara.vtable->step(interiorChara3);
                Pointer<CMainChara> interiorChara4 = w.interiorChara;
                interiorChara4->chara.vtable->shadowStep(interiorChara4);
                Pointer<CMainChara> interiorChara5 = w.interiorChara;
                interiorChara5->chara.vtable->setPositionPtr(interiorChara5, fix_chara_pos_2);
                Pointer<CMainChara> interiorChara6 = w.interiorChara;
                interiorChara6->chara.vtable->setRotationXyz(interiorChara6, editInFixCharaRot().x, editInFixCharaRot().y, editInFixCharaRot().z);
                Pointer<CMainChara> interiorChara7 = w.interiorChara;
                interiorChara7->chara.vtable->clothStep(interiorChara7, 0);
                for (int i = 0; turn(i < 10); i++)
                {
                    int n = i * 33;
                    Pointer<CNPCharacter> nPCharacter(n * 160 + EdVillager.address);
                    CNPCharacter_Step(nPCharacter);
                    CNPCharacter_ShadowStep(nPCharacter);
                    CCharacter_ClothStep(nPCharacter, 0);
                }
                w.interiorDoorWord--;
                if (w.interiorDoorWord == 100 && int(*EdInteriorDoorSound) >= 0)
                {
                    Pointer<CMainChara> interiorChara8 = w.interiorChara;
                    interiorChara8->chara.vtable->getPositionPtr(interiorChara8, out2);
                    EdDoorOpenSe(*EdInteriorDoorSound, out2);
                }
                if (w.interiorDoorWord < 0)
                {
                    w.interiorDoorWord = 0;
                    w.interiorGameMode = 2;
                }
                break;
            }
            case 2:
                w.interiorCamera = MainCamera_2.as<CCamera>();
                EdStopSoundSrc();
                if (edEventInfo().mapJumpBgmStop)
                    SndBgmFadeOutStop();
                else
                    w.edBeforeInBgm = -1;
                return 1;
            case 3:
            {
                w.interiorCamera = MainCamera_2.as<CCamera>();
                if (EdCheckViewMode())
                    w.interiorCamera = ViewCamera_2.as<CCamera>();
                Pointer<CMainChara> interiorChara2 = w.interiorChara;
                interiorChara2->chara.motionNo = 0;
                interiorChara2->chara.motionFlags = 0;
                interiorChara2->chara.motionOverride = -1.0f;
                *vector33 = {0.0f, 0.0f, 0.0f};
                Pointer<CMainChara> interiorChara3 = w.interiorChara;
                interiorChara3->chara.vtable->setVelocity(interiorChara3, vector33);
                Pointer<CMainChara> interiorChara4 = w.interiorChara;
                interiorChara4->chara.vtable->step(interiorChara4);
                Pointer<CMainChara> interiorChara5 = w.interiorChara;
                interiorChara5->chara.vtable->shadowStep(interiorChara5);
                Pointer<CMainChara> interiorChara6 = w.interiorChara;
                interiorChara6->chara.vtable->clothStep(interiorChara6, 0);
                for (int i = 0; turn(i < 10); i++)
                {
                    int n = i * 33;
                    Pointer<CNPCharacter> nPCharacter(n * 160 + EdVillager.address);
                    CNPCharacter_Step(nPCharacter);
                    CNPCharacter_ShadowStep(nPCharacter);
                    CCharacter_ClothStep(nPCharacter, 0);
                }
                Pointer<Float> edNowTalkChara = EdNowTalkChara();
                Float distance = CObject_GetDistance(w.interiorChara, edNowTalkChara);
                CObject_GetDir(w.interiorChara, edNowTalkChara, delta);
                Float pitch = -atan2f(-w.interiorChara->chara.shopTalkScale + (1.3f + edNowTalkChara[45] + delta->y), distance);
                Float atan2f2 = atan2f(delta->x, delta->z);
                Float edAGetViewAngleH = EdAGetViewAngleH();
                Float edAGetViewAngleV = EdAGetViewAngleV();
                Float angleInterpolate = AngleInterpolate(edAGetViewAngleH, atan2f2, 0.05f, 0);
                Float angleInterpolate2 = AngleInterpolate(edAGetViewAngleV, pitch, 0.03f, 0);
                EdASetViewAngle(angleInterpolate, angleInterpolate2);
                EdEyeCamera(ViewCamera_2, w.interiorChara);
                if (EdCheckViewMode())
                {
                    Float f = angleInterpolate - atan2f2;
                    if (f < 0.0f)
                        f = -f;
                    if (f >= 0.001f)
                        break;
                    Float f2 = angleInterpolate2 - pitch;
                    if (f2 < 0.0f)
                        f2 = -f2;
                    if (f2 >= 0.001f)
                        break;
                }
                EdASetViewAngle(atan2f2, pitch);
                *value = 0;
                int edCheckViewMode = EdCheckViewMode();
                int edTalkMode = EdTalkMode(w.interiorChara, 0, edCheckViewMode, value);
                if (edTalkMode)
                {
                    if (edTalkMode == 2)
                        w.interiorEvents[0] = 3;
                    if (edTalkMode == 3)
                        w.interiorEvents[0] = 4;
                    if (edTalkMode == 4)
                    {
                        int n = *value;
                        if (n > 0)
                            RunEvent2(n, w.interiorCamera);
                    }
                    w.interiorGameMode = 0;
                }
                break;
            }
            case 4:
            {
                w.interiorCamera = EventCamera_2.as<CCamera>();
                *vector32 = {0.0f, 0.0f, 0.0f};
                Pointer<CMainChara> interiorChara2 = w.interiorChara;
                interiorChara2->chara.vtable->setVelocity(interiorChara2, vector32);
                edEventInfo().nowTime = w.interiorScale;
                int edEventMode = EdEventMode(EventCamera_2, 0);
                if (edEventMode)
                {
                    w.interiorGameMode = 0;
                    w.interiorCamera = MainCamera_2.as<CCamera>();
                    switch (edEventMode)
                    {
                    case 7:
                        if (w.mapNo == 3 && !strcmp(EdInteriorName, 0x29b2c8 /* "i04h04" */))
                            *EdInteriorDoorSound = -1;
                        return 1;
                    case 8:
                        return 99;
                    case 9:
                        w.interiorGameMode = 3;
                        break;
                    }
                    if (edEventInfo().resetCamera < 0)
                    {
                        CCamera_GetPos(EventCamera_2, pos);
                        CCamera_GetRef(EventCamera_2, ref);
                        CCamera_SetPos(MainCamera_2, pos);
                        CCamera_SetRef(MainCamera_2, ref);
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
                interiorChara3->chara.vtable->step(interiorChara3);
                Pointer<CMainChara> interiorChara4 = w.interiorChara;
                interiorChara4->chara.vtable->shadowStep(interiorChara4);
                for (int i = 0; turn(i < 10); i++)
                {
                    EdVillager[i].motionNo = EdVillager[i].motionNo;
                    EdVillager[i].motionFlags = 1;
                    EdVillager[i].motionOverride = -1.0f;
                    Pointer<CNPCharacter> nPCharacter = EdVillager + i;
                    CNPCharacter_Step(nPCharacter);
                    CNPCharacter_ShadowStep(nPCharacter);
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
                        Pointer<CNPCharacter> nPCharacter = EdVillager + i;
                        CNPCharacter_Step(nPCharacter);
                        CNPCharacter_ShadowStep(nPCharacter);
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
        Pointer<CCamera> interiorCamera = w.interiorCamera;
        interiorCamera->vtable->step(interiorCamera, 1);
        CCamera_GetCameraMatrix(w.interiorCamera, matrix);
        CCamera_GetPos(w.interiorCamera, pos2);
        CCamera_GetDir(w.interiorCamera, dir);
        MGSetViewMatrix2(matrix, pos2);
        int i = 0;
        int interiorPartsNum;
        for (;;)
        {
            interiorPartsNum = w.interiorPartsNum;
            if (i >= interiorPartsNum)
                break;
            loopTurned();
            int n = i * 7;
            values[i] = n * 96 + InteriorParts.address;
            i++;
        }
        EdSetSoundSrcVol(w.interiorScale, values, interiorPartsNum, pos2, dir);
        if (w.interiorGameMode != 7)
            MainDraw2();
        else
            EdFadeInOut();
        if (w.interiorGameMode == 6)
        {
            Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, 0x29b2d0 /* "frame_image" */, -1);
            if (EdInitModeFinish(w.interiorCamera, texture))
                w.interiorGameMode = 7;
        }
        EdSaveFrameImageTask();
        if (!w.interiorGameMode && ((EdPadDown(16, 1) && w.interiorEvents[3] >= 2) || w.interiorEvents[0] || (!SystemMesCheck() && EdCheckItemOver())))
        {
            int kind = 2;
            int interiorEvent = w.interiorEvents[0];
            if (interiorEvent)
            {
                kind = interiorEvent;
                w.interiorEvents[0] = 0;
                printf(0x29b2e0 /* "%d\n" */, interiorEvent);
            }
            if (EdInitMenu(kind))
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
            }
            else
                w.simpleEvent = 0;
        }
        else
            w.simpleEvent = 0;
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
    DC_FUNCTION(0x19bc40, "RunEvent__FiP7CCamera", void, RunEvent2, (int interiorStartEvent, Pointer<CCamera> camera2))
    {
        Frame<0x50> frame;
        Pointer<FVector> pos(frame + 0x30);
        Pointer<FVector> ref(frame + 0x40);
        World &w = world();
        if (w.interiorStartEvent > 0)
            return;
        if (camera2)
        {
            CCamera_GetPos(camera2, pos);
            CCamera_GetRef(camera2, ref);
            CCamera_SetPos(EventCamera_2, pos);
            CCamera_SetRef(EventCamera_2, ref);
            CCameraFollow_FollowOff(EventCamera_2);
            CCamera_SetRoll(EventCamera_2, 0.0f);
        }
        w.interiorStartEvent = interiorStartEvent;
    }

    // void RunSystemEvent(int, CCamera *): the inside view's own: a system event started.
    DC_FUNCTION(0x19bd00, "RunSystemEvent__FiP7CCamera", void, RunSystemEvent2, (int interiorSystemEvent, Pointer<CCamera> camera2))
    {
        Frame<0x50> frame;
        Pointer<FVector> pos(frame + 0x30);
        Pointer<FVector> ref(frame + 0x40);
        World &w = world();
        if (w.interiorSystemEvent > 0)
            return;
        if (camera2)
        {
            CCamera_GetPos(camera2, pos);
            CCamera_GetRef(camera2, ref);
            CCamera_SetPos(EventCamera_2, pos);
            CCamera_SetRef(EventCamera_2, ref);
            CCameraFollow_FollowOff(EventCamera_2);
        }
        w.interiorSystemEvent = interiorSystemEvent;
    }

    // int GetCollision(CCPoly *, CBoxVu0 *): the inside view's own: the collision polygons near a box.
    DC_FUNCTION(0x19e920, "GetCollision__FP6CCPolyP7CBoxVu0", int, GetCollision2, (int n1_Alloc, int a1))
    {
        int i = 0;
        for (int interiorPartsNum = 0; turn(interiorPartsNum < world().interiorPartsNum); interiorPartsNum++)
        {
            int n = interiorPartsNum * 7;
            Pointer<CFrame> collisionFrame = CMapObject_GetCollisionFrame(n * 96 + InteriorParts.address);
            if (collisionFrame)
                i += CFrame_PickUpNearPoly(collisionFrame, n1_Alloc + i * 80, a1);
        }
        return i;
    }

    // void VillagerCollision(): the inside view's own: the villagers' collisions.
    DC_FUNCTION(0x19e9e0, "VillagerCollision__Fv", void, VillagerCollision2, ())
    {
        Frame<0x120> frame;
        Pointer<FVector> out(frame + 0x90);
        Pointer<BoxCorners> boxCorners(frame + 0xa0);
        Pointer<FVector> vector(frame + 0xc0);
        Pointer<uint16_t> collisionPoly(frame + 0xd0);
        World &w = world();
        int n1_Alloc, collision;
        Float x, z;
        int npcCollisionOf;
        int npcFootSoundOf;
        Pointer<CNPCharacter> interiorChara;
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
                nPCharacter->vtable->getPositionPtr(nPCharacter, out);
                npcFootSoundOf = g_EdEventInfo->npcFootSoundOf[i];
            }
            else
            {
                npcCollisionOf = edEventInfo().npcCollision;
                Pointer<CMainChara> interiorChara2 = w.interiorChara;
                interiorChara2->chara.vtable->getPositionPtr(interiorChara2, out);
                npcFootSoundOf = edEventInfo().npcFootSound;
            }
            w.workBuffer->used = 0;
            n1_Alloc = CDataAlloc2_1_Alloc(w.workBuffer, 2000);
            x = out->x;
            boxCorners->maxX = 1.0f + x;
            boxCorners->minX = x - 1.0f;
            z = out->z;
            boxCorners->maxZ = 1.0f + z;
            boxCorners->minZ = z - 1.0f;
            boxCorners->maxY = 1000.0f;
            boxCorners->minY = -1000.0f;
            if (i >= 0)
                interiorChara = nPCharacter;
            else
                interiorChara = w.interiorChara.as<CNPCharacter>();
            CCharacter_FootSoundEnable(interiorChara, 0);
            collision = GetCollision2(n1_Alloc, boxCorners);
            if (collision >= 301)
                printf(0x29b330 /* "cpoly over!!!! %d\n" */, collision);
            if (collision <= 0)
                out->y = 0.0f;
            else
            {
                out->y += 20.0f;
                if (!GetFootPoly(out, 1000.0f, collisionPoly, vector, n1_Alloc, collision, 0))
                    out->y = 0.0f;
                else
                {
                    sceVu0CopyVector(out, vector);
                    CCharacter_FootSoundEnable(interiorChara, npcFootSoundOf);
                    if (npcFootSoundOf == 1)
                        CCharacter_SetFootSoundID(interiorChara, int16_t(collisionPoly[33]));
                }
            }
            if (npcCollisionOf)
            {
                if (i >= 0)
                    nPCharacter->vtable->setPositionPtr(nPCharacter, out);
                else
                {
                    Pointer<CMainChara> interiorChara2 = w.interiorChara;
                    interiorChara2->chara.vtable->setPositionPtr(interiorChara2, out);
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
        Pointer<char> text(frame + 0x20);
        Pointer<uint8_t> bytes3(frame + 0xa0);
        Pointer<uint8_t> bytes4(frame + 0xdf);
        Pointer<char> text2(frame + 0xe0);
        Pointer<uint8_t> bytes5(frame + 0x120);
        Pointer<FileSize> fileSize(frame + 0x13c);
        World &w = world();
        edScriptBuffer().used = 0;
        w.edEventData = edScriptBuffer().base + (edScriptBuffer().used << 4);
        sprintf(bytes5, 0x29b278 /* "_%d.mes" */, w.languageCode);
        strcpy(text2, w.interiorInfo);
        int strlen2 = strlen(text2);
        if (strlen2 > 0)
        {
            int n = int8_t(bytes4[strlen2]);
            if (n == 109 || n == 110 || n == 101)
                bytes4[strlen2] = 0;
        }
        strcat(text2, bytes5);
        printf(0x29b280 /* "mes = %s\n" */, text2);
        strcpy(bytes3, w.interiorInfo);
        Pointer<uint8_t> bytes = bytes3.as<uint8_t>();
        Pointer<uint8_t> bytes2 = bytes;
        for (;;)
        {
            int n = int8_t(*bytes);
            if (!n)
                break;
            loopTurned();
            if (int8_t(n) == 47)
                bytes2 = bytes;
            bytes++;
        }
        *bytes2 = 0;
        sprintf(text, 0x29b290 /* "%s/event.stb" */, bytes3);
        if (LoadFile2(text, w.edEventData, fileSize, 0))
        {
            CDataAlloc2_1_Alloc(EdScriptBuffer, (fileSize->size >> 4) + 1);
            int messages = edScriptBuffer().base + (edScriptBuffer().used << 4);
            if (LoadFile2(text2, messages, fileSize, 0))
                CDataAlloc2_1_Alloc(EdScriptBuffer, (fileSize->size >> 4) + 1);
            else
                messages = 0;
            EdSetEventScript(w.edEventData, messages, EdScriptBuffer);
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
    DC_FUNCTION(0x19d980, "DrawWaterSurface__FP7CCamera", void, DrawWaterSurface, (Pointer<CCamera> camera2))
    {
        Frame<0x70> frame;
        Pointer<FVector> pos(frame + 0x40);
        Pointer<FVector> position(frame + 0x50);
        Pointer<FVector> dir(frame + 0x60);
        Pointer<CGroundWater> groundWater = Water;
        CCamera_GetPos(camera2, pos);
        CCamera_GetDir(camera2, dir);
        dir->y = 0.0f;
        sceVu0Normalize(dir, dir);
        int i = 0;
        while (turn(i <= 0))
        {
            if (groundWater->on)
            {
                Pointer<CWater> water = AddressOf(groundWater, water);
                sceVu0CopyVector(position, AddressOf(groundWater, pos));
                if (groundWater->groundWater[0])
                    position->x = pos->x + 50.0f * dir->x;
                if (groundWater->groundWater[1])
                    position->y = pos->y;
                if (groundWater->groundWater[2])
                    position->z = pos->z + 50.0f * dir->z;
                CFrame_SetRotation(water.address + 176, 0.0f, 0.0f, 0.0f);
                CFrame_SetPosition(water.address + 176, position);
                CWater_DrawVu1(water, g_mgRenderInfo, GetVif1Packet(), 0);
            }
            i++;
            groundWater++;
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
                for (int shake = 0; turn(shake < 4); shake++)
                {
                    if (0.0f == groundWater->shakes[shake].height && 0.0f == groundWater->shakes[shake].spread)
                        break;
                    int n = fptosi(groundWater->shakes[shake].row);
                    int n2 = fptosi(groundWater->shakes[shake].column);
                    if (n < 0)
                        n = fptosi(Float(groundWater->water.rows) * Float(rand()) / 2.1474836e+09f);
                    if (n2 < 0)
                        n2 = fptosi(Float(groundWater->water.rows) * Float(rand()) / 2.1474836e+09f);
                    Float f = Float(rand());
                    CWater_Shake(AddressOf(groundWater, water), n, n2, groundWater->shakes[shake].height + groundWater->shakes[shake].spread * f / 2.1474836e+09f);
                }
                CWater_Hamon(AddressOf(groundWater, water));
            }
            i++;
            groundWater++;
        }
    }

    // LoadTexture(): it calls GetReadBGFile, CTextureAnime::Initialize, strcmp, GetPackFileExt,
    // CTexAnimeData::Initialize, CTextureManager::LoadTextureBlockEX, CTextureAnime::LoadCFGFile,
    // CDataAlloc2_1_::Alloc.
    DC_FUNCTION(0x19ecb0, "LoadTexture__Fv", void, LoadTexture2, ())
    {
        Frame<0x60> frame;
        Pointer<uint32_t> out(frame + 0x58);
        Pointer<int> out2(frame + 0x5c);
        Pointer<ReadBGRequest> readBGFile = GetReadBGFile(2);
        if (!readBGFile)
            return;
        Pointer<uint8_t> bytes = AddressOf(readBGFile, path[0]);
        for (;;)
        {
            int n = int8_t(*bytes);
            if (!n)
                break;
            loopTurned();
            if (int8_t(n) == 46)
            {
                bytes++;
                break;
            }
            bytes++;
        }
        int text = 0;
        CTextureAnime_Initialize(TexAnime_2, 0, 0);
        int size = 0;
        if (!strcmp(bytes, 0x29b348 /* "img" */))
            editInTexData().tex0 = readBGFile->data;
        else
        {
            if (GetPackFileExt(readBGFile->data, 0x29b348 /* "img" */, out, 1, 0, 0) > 0)
                editInTexData().tex0 = *out;
            if (GetPackFileExt(readBGFile->data, 0x29b350 /* "cfg" */, out, 1, out2, 0) > 0)
            {
                CTextureAnime_Initialize(TexAnime_2, TexAnimeData_2, 64);
                text = *out;
                size = *out2;
                for (int i = 0; turn(i < 64); i++)
                    CTexAnimeData_Initialize(TexAnimeData_2 + i * 88);
            }
        }
        CTextureManager_LoadTextureBlockEX(TexManager, 15, texdata_4);
        if (text)
            CTextureAnime_LoadCFGFile(TexAnime_2, text, size);
        CDataAlloc2_1_Alloc(EdNPCBuffer, (readBGFile->size >> 4) + 1);
    }

    // LoadChara(): a leaf (no calls).
    DC_FUNCTION(0x19eec0, "LoadChara__Fv", void, LoadChara, ())
    {
    }
}
