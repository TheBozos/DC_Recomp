// The town editor's event points: EdEventPointDraw shows them (a turning marker model for kind 2, a twinkling
// sprite for kind 3 with a count) and EdEventPointCpPoly drops them onto the ground: it makes, once, a bare
// CCharacter (0x1D3B950) to stand at each point and pick up the polygon under it. The marker's turn, the twinkle's
// size and wait, their first-call bytes and whether the character is made left guest RAM for the native world
// (world.h: edEventSpin..., edEventTwinkle..., edEventPolyMade); these routines are their only readers and writers.
// EdDrawSysCursor draws the villagers' arrows and names, the active point's cursor, then the points (its bob and spin:
// edCursorBob, edCursorSpin). EdEventMode runs a town event's frame (its debug camera, pause, menus, the camera's
// script targets); its debug camera, mode and character, the pause, the scene shown and the menu's step left guest
// RAM (world.h: edEventDebug..., edEventPaused, edEventFieldShown, edEventMenuStep).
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
        constexpr uint32_t kChara = 0x1d3b950, kConstructArray = 0x1222d0;

    }

    // int EdEventPointCpPoly(float *pos, ED_EVENT_POINT *points, int count, CCPoly *poly, float range): the
    // character made the first time (its CObject, vtable 0x2A12B0, texture anime, its arrays, then its own
    // virtual +0xC4); its size 3. For each point of kind 2 in range (0x183A60): its position and turn, moved with its
    // map object when it has one (0x1A1880 on the map's parts list, else its own), the character put there and the
    // polygon under it picked up. The number picked up.
    DC_FUNCTION(0x184a50, "EdEventPointCpPoly__FPfP14ED_EVENT_POINTiP6CCPolyf", int, EdEventPointCpPoly, (int pos3, int points, int count2, int poly, Float range))
    {
        Frame<0xb0> frame;
        World &w = world();
        int i = points;
        int word0C = w.edExchangeInfo.word0C;
        if (!w.edEventPolyMade)
        {
            CObject_construct2(chara, 1.0f);
            chara->vtable = CCharacterVtable;
            CTextureAnime_construct2(AddressOf(chara, texAnime), 0, 0);
            game_construct_array(0x1d3bd70, 0x143610, 0, 128, 8);
            game_construct_array(0x1d3c170, 0x143610, 0, 128, 8);
            game_construct_array(0x1d3c650, 0x156b60, 0, 48, 2);
            callAt<void>(chara->vtable->initialize, kChara);
            w.edEventPolyMade = 1;
        }
        chara->bodyRadius = 3.0f;
        int i2 = 0;
        int i3 = 0;
        while (turn(i3 < count2))
        {
            if (*Pointer<uint32_t>(i + 16) == 2 && CheckEventPoint(i, range))
            {
                sceVu0CopyVector(frame + 0x90, i + 80);
                sceVu0CopyVector(frame + 0xa0, i + 112);
                int n = *Pointer<uint32_t>(i + 20);
                int n2 = *Pointer<uint32_t>(i + 12);
                if (n2 >= 0)
                {
                    int partsObject = CEditGround_GetPartsObject(word0C, n2);
                    if (!partsObject)
                        goto L1;
                    GetPosRot(partsObject, frame + 0x90, frame + 0xa0);
                }
                else if (n)
                    GetPosRot(n, frame + 0x90, frame + 0xa0);
                CCharacter_SetPosition(chara, frame + 0x90);
                i2 += CCharacter_PickUpPoly(chara, pos3, poly);
            }
        L1:
            i3++;
            i += 144;
        }
        return i2;
    }
    // void EdEventPointDraw(ED_EVENT_POINT *points, int count, float range): nothing while edMapFlag[0] is set. The
    // marker's turn steps by gp - 0x7D6C (0.05), less 2 pi past pi; the twinkle's size, past 1, goes back to 0 with a
    // wait of 10 to 29 frames (rand % 20 + 10), and once the wait is spent grows by gp - 0x7D70 (0.3) a frame; the wait
    // counts down. Each point (0x90 apart) in range (CheckEventPoint) of kind 2, or of kind 3 with a count
    // (+ 0x20), is placed at its position and turn (+ 0x50, + 0x70), moved with its map object (+ 0x14, or the map's
    // part + 0xC from 0x1D19BBC's ground when that is not negative). Kind 2: the marker model (0x1D19BC0) put there,
    // turned to the point's yaw and drawn. Kind 3: the sprite (0x1D19BC4) put there, 2 x the size wide and the size
    // high, its + 4 up by 1, and drawn.
    DC_FUNCTION(0x184750, "EdEventPointDraw__FP14ED_EVENT_POINTif", void, EdEventPointDraw, (int points, int count2, Float range))
    {
        Frame<0xa0> frame;
        Pointer<FVector> vector(frame + 0x90);
        World &w = world();
        if (w.edMapFlag[0])
            return;
        int word0C = w.edExchangeInfo.word0C;
        int word10 = w.edExchangeInfo.word10;
        int word14 = w.edExchangeInfo.word14;
        Pointer<EdEventPoint> edEventPoint(points);
        if (!w.edEventSpinStarted)
        {
            w.edEventSpin = 0.0f;
            w.edEventSpinStarted = 1;
        }
        Float f2 = w.edEventSpin + 0.05f;
        w.edEventSpin = f2;
        if (f2 > 3.141592f)
            w.edEventSpin -= 6.2831855f;
        if (!w.edEventTwinkleStarted)
        {
            w.edEventTwinkle = 0.0f;
            w.edEventTwinkleStarted = 1;
        }
        if (!w.edEventWaitStarted)
        {
            w.edEventWait = 0;
            w.edEventWaitStarted = 1;
        }
        if (w.edEventTwinkle > 1.0f)
        {
            w.edEventTwinkle = 0.0f;
            w.edEventWait = rand() % 20 + 10;
        }
        if (w.edEventWait < 0)
        {
            w.edEventTwinkle += 0.3f;
            w.edEventWait = 0;
        }
        w.edEventWait--;
        int i = 0;
        while (turn(i < count2))
        {
            if (CheckEventPoint(edEventPoint, range))
            {
                int kind = edEventPoint->kind;
                if (kind == 3)
                {
                    if (edEventPoint->value20 <= 0)
                        goto L1;
                }
                else if (kind != 2)
                    goto L1;
                sceVu0CopyVector(frame + 0x80, int(AddressOf(edEventPoint, point).address));
                sceVu0CopyVector(vector.address, int(AddressOf(edEventPoint, turn).address));
                int object = edEventPoint->object;
                int partsNo = edEventPoint->partsNo;
                if (partsNo < 0)
                {
                    if (object)
                        GetPosRot(object, frame + 0x80, vector);
                }
                else
                {
                    int partsObject = CEditGround_GetPartsObject(word0C, partsNo);
                    if (!partsObject)
                        goto L1;
                    GetPosRot(partsObject, frame + 0x80, vector);
                }
                if (edEventPoint->kind == 2 && word10)
                {
                    CFrame_SetPosition(word10, frame + 0x80);
                    CFrame_SetRotation(word10, 0.0f, vector->y, 0.0f);
                    MGDraw(word10);
                }
                if (edEventPoint->kind == 3)
                {
                    sceVu0CopyVector(word14, frame + 0x80);
                    *Pointer<uint32_t>(word14 + 16) = (2.0f * w.edEventTwinkle).bits;
                    *Pointer<uint32_t>(word14 + 20) = w.edEventTwinkle.bits;
                    *Pointer<uint32_t>(word14 + 4) = (asFloat(*Pointer<uint32_t>(word14 + 4)) + 1.0f).bits;
                    C3DSprite_Draw(word14);
                }
            }
        L1:
            i++;
            edEventPoint = Pointer<EdEventPoint>(edEventPoint.address + 144);
        }
    }

    // void EdDrawSysCursor(ED_EVENT_POINT *points, int count): unless the editor's draw is off (gp - 0x70BC): the
    // villagers' marks (the bob, 2.5 less the frame step each frame, back to 2.5 below 0), for each of the 10 villagers
    // while there are (drawNpcCursor) and the one is there and active (0x1D26FFC, 0x1D27000): with edInterior off, not
    // drawn (CheckDraw) and its 0x1D26FF8 clear, the arrow (world.h: edArrowModel) 2 + its height + the bob above it,
    // but for the 8th of map 3; else, when drawn, flagged and not the view mode, the name mark (edNameMarkModel) and
    // the name (MonsterNameMake, PosSet, the draw flag); then the one active point's cursor (0x1D3D4A8:
    // edPointCursorModel, 3 + its height + sin(spin) / 2 above it, the spin a frame step on, wrapped past 2 pi)
    // cleared, the points (EdEventPointDraw) and the open item box. The bob and the spin (function statics, each with
    // its started byte) left guest RAM for the native world (world.h: edCursorBob, edCursorSpin).
    DC_FUNCTION(0x17cbf0, "EdDrawSysCursor__FP14ED_EVENT_POINTi", void, EdDrawSysCursor, (int points, int count2))
    {
        Frame<0xa0> frame;
        Pointer<FVector> vector(frame + 0x70);
        World &w = world();
        if (*EdDebugParamDrawOff)
            return;
        if (!w.edCursorBobStarted)
        {
            w.edCursorBob = 2.5f;
            w.edCursorBobStarted = 1;
        }
        Float f2 = w.edCursorBob - 0.1f;
        w.edCursorBob = f2;
        if (f2 < 0.0f)
            w.edCursorBob = 2.5f;
        SetMonsterNameDrawFlag(0);
        for (int i = 0; turn(i < 10 && w.drawNpcCursor); i++)
        {
            int n = 0;
            if (EdVillager[i].on && EdVillager[i].homeReady)
                n = 1;
            if (n & 255)
            {
                int n2 = (EdVillager + i).address;
                sceVu0CopyVector(vector.address, n2 + 16);
                vector->y += 2.0f + EdVillager[i].shopTalkScale;
                if (!w.edInterior && !CNPCharacter_CheckDraw(n2) && !EdVillager[i].word1468)
                {
                    if (w.mapNo != 3 || EdVillager[i].talkInfo != 8)
                    {
                        vector->y += w.edCursorBob;
                        CFrame_SetPosition(w.edArrowModel, vector);
                        CFrame_SetRotation(w.edArrowModel, 0.0f, 0.0f, 0.0f);
                        MGDraw(w.edArrowModel);
                    }
                }
                else if (CNPCharacter_CheckDraw(n2) && EdVillager[i].word1468 && !EdCheckViewMode())
                {
                    CFrame_SetPosition(w.edNameMarkModel, vector);
                    MGDraw(w.edNameMarkModel);
                    *Pointer<uint32_t>(frame + 0x7c) = 0x3f800000;
                    if (MGRotTransPers2D(frame + 0x80, vector, 0))
                    {
                        int mapNo = w.mapNo;
                        int n3 = mapNo * 5;
                        MonsterNameMake(n3 * 20 - 2000 + EdVillager[i].talkInfo);
                        MonsterNamePosSet(*Pointer<uint32_t>(frame + 0x80), *Pointer<uint32_t>(frame + 0x84) - 70);
                        SetMonsterNameDrawFlag(1);
                    }
                }
            }
        }
        if (edEventInfo().exclamationMark)
        {
            if (w.edPointCursorModel)
            {
                Pointer<CMainChara> edChara = w.edChara;
                callAt<void>(edChara->chara.vtable->getPositionPtr, int(edChara.address), int(frame + 0x90));
                if (!w.edCursorSpinStarted)
                {
                    w.edCursorSpin = 0.0f;
                    w.edCursorSpinStarted = 1;
                }
                Float f3 = 0.5f * sinf(w.edCursorSpin);
                *Pointer<uint32_t>(frame + 0x94) = (asFloat(*Pointer<uint32_t>(frame + 0x94)) + (3.0f + w.edChara->chara.shopTalkScale + f3)).bits;
                Float f4 = w.edCursorSpin + 0.1f;
                w.edCursorSpin = f4;
                if (f4 > 3.141592f)
                    w.edCursorSpin -= 6.2831855f;
                CFrame_SetPosition(w.edPointCursorModel, frame + 0x90);
                w.edPointCursorModel->attr.billboard = 2;
                MGDraw(w.edPointCursorModel);
            }
            edEventInfo().exclamationMark = 0;
        }
        EdEventPointDraw(points, count2, w.editNowTime);
        EdDrawOpenItemBox();
    }

    // void EdEventPause(): the event's pause flipped (world.h: edEventPaused).
    DC_FUNCTION(0x18a2b0, "EdEventPause__Fv", void, EdEventPause, ())
    {
        World &w = world();
        w.edEventPaused = !w.edEventPaused;
    }

    // int EdEventMode(CCameraFollow *camera, int): the town event's frame. With the debug camera on
    // (edEventDebugCamera): its mode (0..2, edEventDebugMode: L1 / R1 down / up) moves the camera by the pad (0x170550,
    // 0x1708D0) or the character picked (edEventDebugChara: the player -1, else the villagers of 0x1D3D228 by 0x2000 /
    // 0x8000; 0x40 flips the one shown), then the debug prints (the mode's name, the character's position, turn and
    // four floats, the camera's, their height and distance, the projection), 0x100 a reset (0x170350); 0. Else paused
    // (edEventPaused): the scene drawn and the pad's 0x40 starts the skip (0x159C00, BreakReadBG, EdEventSkip,
    // EdEventPause) unless a menu is up, 0x20 a step (0x159C00, EdEventPause); 0. Running: the scene shown or not
    // (edEventFieldShown), the event's step (0x13ECE0), the camera kept, the eight message windows stepped, the partner
    // stepped; the menu: none (0x2A2A18 = 0) resumes the event (EdResumeEvent), a new kind opens it (EdInitMenu;
    // edEventMenuStep 0), step 0 its window (0x172D30), steps 1 and 2 run it (0x172F80) until it ends: the item picked
    // (5, 9: EdGetUseItem) or the number (7) given to the script's waiting record, all shown again (EdDrawOnAll,
    // EdExitMenu). Then the ten and sixteen effects stepped; the event over (0x1D3D618 > 0) finishes it (EdEventFinish,
    // the pad's auto repeat and menu mode off). The projection and the background colour (by the fog's) set each time;
    // the camera follows the script's targets (0x2A2A38..0x2A2A44: characters by their height scaled, map objects by
    // their world position). The result: 1 once the event ended.
    DC_FUNCTION(0x197ad0, "EdEventMode__FP13CCameraFollowi", int, EdEventMode, (int camera2, int a1))
    {
        Frame<0x160> frame;
        World &w = world();
        if (w.edEventDebugCamera)
        {
            if (!w.edEventDebugModeSet)
            {
                w.edEventDebugMode = 0;
                w.edEventDebugModeSet = 1;
            }
            if (!w.edEventDebugCharaSet)
            {
                w.edEventDebugChara = -1;
                w.edEventDebugCharaSet = 1;
            }
            EdDDebug(1);
            int n = 0x1d3d22c;
            int edEventDebugChara = w.edEventDebugChara;
            if (edEventDebugChara >= 0)
                n = AddressOf(g_EdEventInfo, npcCollisionOf[edEventDebugChara]).address;
            CCamera_GetPos(camera2, frame + 0x60);
            CCamera_GetRef(camera2, frame + 0x70);
            int edEventDebugMode = w.edEventDebugMode;
            if (edEventDebugMode != 2)
            {
                if (edEventDebugMode == 1)
                {
                    CCameraFollow_FollowOff(camera2);
                    EdDMoveCameraRef(frame + 0x60, frame + 0x70);
                    CCamera_SetPos(camera2, frame + 0x60);
                    CCamera_SetRef(camera2, frame + 0x70);
                }
                else if (!edEventDebugMode)
                {
                    CCameraFollow_FollowOff(camera2);
                    EdDMoveCamera(frame + 0x60, frame + 0x70);
                    CCamera_SetPos(camera2, frame + 0x60);
                    CCamera_SetRef(camera2, frame + 0x70);
                }
            }
            else
            {
                if (CGamePad_Down(GamePad, 8192))
                {
                    w.edEventDebugChara++;
                    if (w.edEventDebugChara >= edEventInfo().villagerCount)
                        w.edEventDebugChara = -1;
                }
                if (CGamePad_Down(GamePad, 32768))
                {
                    w.edEventDebugChara--;
                    if (w.edEventDebugChara < -1)
                        w.edEventDebugChara = edEventInfo().villagerCount - 1;
                }
                int edEventDebugChara2 = w.edEventDebugChara;
                if (edEventDebugChara2 == -1)
                    EdDMoveChara(edEventInfo().player, camera2);
                else
                {
                    int n2 = edEventDebugChara2 * 33;
                    EdDMoveChara(edEventInfo().villagers + n2 * 160, camera2);
                }
                if (CGamePad_Down(GamePad, 64))
                    *Pointer<uint32_t>(n) = !*Pointer<uint32_t>(n);
            }
            EdDPrint(mode_name[w.edEventDebugMode]);
            Pointer<CCharacter> player = edEventInfo().player;
            int edEventDebugChara2 = w.edEventDebugChara;
            if (edEventDebugChara2 >= 0)
            {
                int n2 = edEventDebugChara2 * 33;
                player = Pointer<CCharacter>(edEventInfo().villagers + n2 * 160);
            }
            callAt<void>(player->vtable->getPositionPtr, int(player.address), int(frame + 0x100));
            callAt<void>(player->vtable->getRotationPtr, int(player.address), int(frame + 0x110));
            GetLocalPos(frame + 0x100, frame + 0x100);
            GetLocalRot(frame + 0x110, frame + 0x110);
            sprintf(int(frame + 0x80), int(0x29b1a0 /* "select chara %d\ncollision %d\n" */), int(w.edEventDebugChara), int(*Pointer<uint32_t>(n)));
            EdDPrint(frame + 0x80);
            EdDPrintVector(0x29b1c0 /* " pos = " */, frame + 0x100);
            EdDPrintVector(0x29b1c8 /* " rot = " */, frame + 0x110);
            int fptodp2 = fptodp(player->ambientAddR);
            int fptodp3 = fptodp(player->ambientAddG);
            int fptodp4 = fptodp(player->ambientAddB);
            sprintf(int(frame + 0x80), int(0x29b1d0 /* " amb %5.1f %5.1f %5.1f %5.1f\n" */), fptodp2, fptodp3, fptodp4, int(fptodp(player->ambientAlpha)));
            EdDPrint(frame + 0x80);
            EdDPrint(0x29b1f0 /* "camera\n" */);
            GetLocalPos(frame + 0x60, frame + 0x60);
            GetLocalPos(frame + 0x70, frame + 0x70);
            EdDPrintVector(0x29b1c0 /* " pos = " */, frame + 0x60);
            EdDPrintVector(0x29b1f8 /* " ref = " */, frame + 0x70);
            Float angle2 = CCameraFollow_GetAngle(camera2);
            *Pointer<uint32_t>(frame + 0x118) = 0;
            *Pointer<uint32_t>(frame + 0x110) = 0;
            *Pointer<uint32_t>(frame + 0x114) = angle2.bits;
            GetLocalRot(frame + 0x110, frame + 0x110);
            sprintf(int(frame + 0x80), int(0x29b200 /* " angle = %4.3f\n" */), int(fptodp(asFloat(*Pointer<uint32_t>(frame + 0x114)))));
            EdDPrint(frame + 0x80);
            sprintf(int(frame + 0x80), int(0x29b210 /* " height = %6.2f\n" */), int(fptodp(asFloat(*Pointer<uint32_t>(frame + 0x64)) - asFloat(*Pointer<uint32_t>(frame + 0x74)))));
            EdDPrint(frame + 0x80);
            *Pointer<uint32_t>(frame + 0x64) = 0;
            *Pointer<uint32_t>(frame + 0x74) = 0;
            sprintf(int(frame + 0x80), int(0x29b230 /* " distance = %6.2f\n" */), int(fptodp(DistVector2(frame + 0x60, frame + 0x70))));
            EdDPrint(frame + 0x80);
            sprintf(int(frame + 0x80), int(0x29b250 /* " projection = %7.1f\n" */), int(fptodp(MGGetProjection())));
            EdDPrint(frame + 0x80);
            EdDCheck();
            if (CGamePad_Down(GamePad, 256))
                EdOutPutFile();
            if (CGamePad_Down(GamePad, 4096))
                w.edEventDebugMode--;
            if (CGamePad_Down(GamePad, 16384))
                w.edEventDebugMode++;
            if (w.edEventDebugMode < 0)
                w.edEventDebugMode = 2;
            if (w.edEventDebugMode >= 3)
                w.edEventDebugMode = 0;
            Float projection = edEventInfo().projection;
            if (projection > 0.0f)
                MGSetProjection(projection);
            Float backR = asFloat(edEventInfo().backR);
            Float backG = asFloat(edEventInfo().backG);
            Float backB = asFloat(edEventInfo().backB);
            if (edEventInfo().drawBack && backR >= 0.0f)
                MGSetBGColor2(backR, backG, backB, 128.0f);
            return 0;
        }
        if (w.edEventPaused)
        {
            w.edPaused = 1;
            w.charaStepHold = 1;
            w.texAnimeStopped = 1;
            ObjAnimeAllStop();
            *StopCamera__7CCamera = 1;
            if (CGamePad_Down2(GamePad, 64) && !w.edScriptMenu)
            {
                SndBgmRePlay();
                BreakReadBG();
                EdEventSkip();
                EdEventPause();
            }
            Float projection = edEventInfo().projection;
            if (projection > 0.0f)
                MGSetProjection(projection);
            Float backR = asFloat(edEventInfo().backR);
            Float backG = asFloat(edEventInfo().backG);
            Float backB = asFloat(edEventInfo().backB);
            if (edEventInfo().drawBack && backR >= 0.0f)
                MGSetBGColor2(backR, backG, backB, 128.0f);
            if (CGamePad_Down(GamePad, 32))
            {
                SndBgmRePlay();
                EdEventPause();
            }
            return 0;
        }
        w.edPaused = 0;
        if (w.edEventFieldShown)
        {
            w.charaStepHold = 1;
            w.texAnimeStopped = 1;
            ObjAnimeAllStop();
            *StopCamera__7CCamera = 1;
        }
        else
        {
            w.charaStepHold = 0;
            w.texAnimeStopped = 0;
            ObjAnimeAllStart();
            *StopCamera__7CCamera = 0;
        }
        ReadBG();
        edEventInfo().camera = Pointer<decomp::CCamera>(camera2);
        if (edEventInfo().word04)
            SetWorldCoord(AddressOf(g_EdEventInfo, gap008[8]), AddressOf(g_EdEventInfo, gap008[24]));
        for (int i = 0; turn(i < 8); i++)
        {
            int mesWin = g_EdEventInfo->mesWin[i].address;
            if (mesWin)
                ClsMes_Step(mesWin);
        }
        if (sceneData().rootFrame)
        {
            Float motionOverride = sceneData().motionOverride;
            sceneData().motionNo = 0;
            sceneData().motionFlags = 0;
            sceneData().motionOverride = -1.0f;
            sceneData().motionOverride = motionOverride;
            CCharacter_Step(SceneData);
        }
        if (!w.edScriptMenu)
        {
            w.edEventMenuStep = -1;
            EdResumeEvent();
            int edScriptMenu = w.edScriptMenu;
            if (edScriptMenu)
            {
                w.edEventMenuStep = 0;
                if (!EdInitMenu(edScriptMenu))
                    w.edScriptMenu = 0;
                w.edEventFieldShown = 1;
            }
        }
        else
        {
            int edEventMenuStep = w.edEventMenuStep;
            if (edEventMenuStep != 2 && edEventMenuStep != 1)
            {
                if (!edEventMenuStep)
                {
                    w.edEventFieldShown = 1;
                    int texture2 = CTextureManager_GetTexture2(TexManager, 0x29b268 /* "frame_image" */, -1);
                    if (EdInitModeFinish(edEventInfo().camera, texture2))
                    {
                        w.edEventMenuStep = 1;
                        w.edEventFieldShown = 0;
                        w.mapEscape = -1;
                    }
                }
            }
            else
            {
                EdDrawOffAll();
                if (EdMenuMode())
                {
                    int edScriptMenu = w.edScriptMenu;
                    if (edScriptMenu != 7)
                    {
                        if (edScriptMenu != 6 && (edScriptMenu == 9 || edScriptMenu == 5))
                        {
                            int edGetUseItem = EdGetUseItem();
                            Pointer<ScriptStackData> edUseItemRecord = w.edUseItemRecord;
                            if (edUseItemRecord)
                                edUseItemRecord->value = edGetUseItem;
                            w.edUseItemRecord = nullptr;
                        }
                    }
                    else
                    {
                        Pointer<ScriptStackData> edWorldMapResult = w.edWorldMapResult;
                        if (edWorldMapResult)
                            edWorldMapResult->value = w.mapEscape + 1;
                        w.edWorldMapResult = nullptr;
                    }
                    w.edScriptMenu = 0;
                    EdDrawOnAll();
                    EdExitMenu();
                }
            }
        }
        for (int i = 0; turn(i < 10); i++)
            CActionSeq_Play(g_ActSeq + i * 208);
        for (int i = 0; turn(i < 16); i++)
            ObjAnimePlay(obj_anime + i);
        int result = edEventInfo().result;
        if (result > 0)
        {
            EdEventFinish();
            CGamePad_AutoRepeatOff(GamePad);
            CGamePad_MenuModeOff(GamePad);
        }
        Float projection = edEventInfo().projection;
        if (projection > 0.0f)
            MGSetProjection(projection);
        Float backR = asFloat(edEventInfo().backR);
        Float backG = asFloat(edEventInfo().backG);
        Float backB = asFloat(edEventInfo().backB);
        if (edEventInfo().drawBack && backR >= 0.0f)
            MGSetBGColor2(backR, backG, backB, 128.0f);
        if (camera2)
        {
            Pointer<CCharacter> edFollowChara = w.edFollowChara;
            if (edFollowChara)
            {
                callAt<void>(edFollowChara->vtable->getPositionPtr, int(edFollowChara.address), int(frame + 0x120));
                CCameraFollow_SetFollow(camera2, asFloat(*Pointer<uint32_t>(frame + 0x120)), asFloat(*Pointer<uint32_t>(frame + 0x124)) + 0.8f * w.edFollowChara->shopTalkScale, asFloat(*Pointer<uint32_t>(frame + 0x128)));
            }
            Pointer<CCharacter> edCamRefChara = w.edCamRefChara;
            if (edCamRefChara)
            {
                *Pointer<Quad>(frame + 0x130) = *Pointer<Quad>(0x26a600);
                callAt<void>(edCamRefChara->vtable->getPositionPtr, int(edCamRefChara.address), int(frame + 0x130));
                sceVu0AddVector(frame + 0x130, frame + 0x130, sync_camera_ref_offset.address);
                CCamera_SetRef2(camera2, asFloat(*Pointer<uint32_t>(frame + 0x130)), asFloat(*Pointer<uint32_t>(frame + 0x134)) + 0.8f * w.edCamRefChara->shopTalkScale, asFloat(*Pointer<uint32_t>(frame + 0x138)));
            }
            int edCamRefObject = w.edCamRefObject;
            if (edCamRefObject)
            {
                get_obj_world_pos(edCamRefObject, frame + 0x140);
                sceVu0AddVector(frame + 0x140, frame + 0x140, sync_camera_ref_offset.address);
                CCamera_SetRef2(camera2, asFloat(*Pointer<uint32_t>(frame + 0x140)), asFloat(*Pointer<uint32_t>(frame + 0x144)), asFloat(*Pointer<uint32_t>(frame + 0x148)));
            }
            int edCamPosObject = w.edCamPosObject;
            if (edCamPosObject)
            {
                get_obj_world_pos(edCamPosObject, frame + 0x150);
                CCamera_SetPos(camera2, frame + 0x150);
            }
        }
        if (!result && edEventScript().finished)
        {
            EdEventFinish();
            CGamePad_AutoRepeatOff(GamePad);
            CGamePad_MenuModeOff(GamePad);
            result = 1;
        }
        return result;
    }
    DC_WAITS(0x197ad0);

    // int EdTalkModeInit(CNPCharacter *, int info): the talk with a villager started (edTalk...): its info id (the
    // villager's own when below 0), one of its talks at random when it has several; 0 when it cannot talk.
    DC_FUNCTION(0x198f90, "EdTalkModeInit__FP12CNPCharacteri", int, EdTalkModeInit, (Pointer<CNPCharacter> a0, int info))
    {
        World &w = world();
        if (a0->talkInfo < 0)
            return 0;
        w.edTalkChara = a0;
        if (info < 0)
            w.edTalkInfo = a0->talkInfo;
        else
            w.edTalkInfo = info;
        w.edTalkStep = 0;
        w.edTalkFirst = 1;
        w.edTalkPage = 0;
        w.edTalkVariant = 0;
        if (a0->talkVariants)
            w.edTalkVariant = rand() % 3;
        w.edTalkWait = 0;
        edEventInfo().talkNpc = int(a0.address - EdVillager.address) / 5280;
        edEventInfo().talkSelect = -1;
        return 1;
    }

    // int EdTalkMode(CCharacter *, CCameraFollow *, int, int *): the talk's frame: the camera on both, the messages,
    // the answers; 0 when it ends.
    DC_FUNCTION(0x199090, "EdTalkMode__FP10CCharacterP13CCameraFollowiPi", int, EdTalkMode, (Pointer<CCharacter> a0, int a1, int a2, int a3))
    {
        Frame<0x190> frame;
        Pointer<FVector> vector(frame + 0xc0);
        Pointer<FVector> vector2(frame + 0xd0);
        World &w = world();
        CGamePad_MenuModeOn(GamePad, 120);
        ReadBG();
        if (a1)
            CCameraFollow_FollowOff(a1);
        ClsMes_Step(EditMes1);
        Pointer<CNPCharacter> edTalkChara = w.edTalkChara;
        edTalkChara->shown = 1;
        callAt<void>(a0->vtable->getPositionPtr, int(a0.address), int(frame + 0x80));
        callAt<void>(a0->vtable->getRotationPtr, int(a0.address), int(frame + 0xa0));
        callAt<void>(edTalkChara->vtable->getPositionPtr, int(edTalkChara.address), int(frame + 0x90));
        callAt<void>(edTalkChara->vtable->getRotationPtr, int(edTalkChara.address), int(frame + 0xb0));
        sceVu0SubVector(vector.address, frame + 0x90, frame + 0x80);
        Float atan2f2 = atan2f(vector->x, vector->z);
        Float atan2f3 = atan2f(-vector->x, -vector->z);
        Float f2 = asFloat(*Pointer<uint32_t>(frame + 0xa4));
        *Pointer<uint32_t>(frame + 0xa4) = AngleInterpolate(f2, atan2f2, 0.1f, 0).bits;
        callAt<void>(a0->vtable->setRotationPtr, int(a0.address), int(frame + 0xa0), Float(f2), Float(atan2f2), Float(0.1f));
        Float f3 = asFloat(*Pointer<uint32_t>(frame + 0xb4));
        *Pointer<uint32_t>(frame + 0xb4) = AngleInterpolate(f3, atan2f3, 0.1f, 0).bits;
        if (!w.edInterior || !*Pointer<uint32_t>(w.edTalkInfo * 144 + edEventInfo().villagerInfo + 104))
            callAt<void>(edTalkChara->vtable->setRotationPtr, int(edTalkChara.address), int(frame + 0xb0), Float(f3), Float(atan2f3), Float(0.1f));
        sceVu0AddVector(vector2.address, frame + 0x80, frame + 0x90);
        sceVu0ScaleVector(vector2.address, vector2.address, 0.5f);
        vector2->y += 15.0f;
        if (a1)
        {
            CCameraFollow_FollowOff(a1);
            CCamera_SetRef(a1, vector2);
        }
        sceVu0UnitMatrix(frame + 0xf0);
        sceVu0RotMatrixY(frame + 0xf0, frame + 0xf0, atan2f2);
        sceVu0ApplyMatrix(frame + 0xe0, frame + 0xf0, (vv_2 + w.edTalkVariant * 16).address);
        sceVu0AddVector(frame + 0xe0, vector2.address, frame + 0xe0);
        if (a1)
            CCamera_SetPos(a1, frame + 0xe0);
        if (a1)
        {
            CCamera_GetCameraMatrix(a1, frame + 0x130);
            CCamera_GetPos(a1, frame + 0x170);
            MGSetViewMatrix2(frame + 0x130, frame + 0x170);
        }
        if (edEventInfo().talkSelect < 0)
        {
            w.edTalkStep = 1;
            w.edTalkPage = edEventInfo().talkMes[0];
        }
        else
            w.edTalkPage = edEventInfo().talkSelectPage;
        int i = 0;
        while (g_EdEventInfo->talkMes[i] >= 0)
        {
            i++;
            loopTurned();
        }
        int edNowTalkCharaInfoID = EdNowTalkCharaInfoID();
        CSaveData_GetGrdNPCData(w.saveDataPtr, w.mapNo, edNowTalkCharaInfoID);
        int edTalkStep = w.edTalkStep;
        if (edTalkStep)
        {
            if (edTalkStep == 1)
            {
                if (CGamePad_Down(GamePad, 96))
                {
                    if (ClsMes_State(EditMes1) == 3)
                    {
                        editMes1().textSpeed = editMes1().textSpeedNormal;
                        editMes1().mesId = -1;
                        editMes1().fadeIn = 0;
                        editMes1().cols = 70;
                        editMes1().rows = 10;
                        editMes1().lineCount = 0;
                        editMes1().textWidthPx = 0;
                        editMes1().textHeightPx = 0;
                        editMes1().fade = 0.0f;
                        editMes1().fadeIn = 1;
                        editMes1().textSpeed = editMes1().textSpeedNormal;
                        editMes1().pageEnd = 0;
                        editMes1().shownChars = 0.0f;
                        editMes1().entriesDone = 0;
                        editMes1().pageStart = 0;
                        editMes1().pageLast = 0;
                        ClsMes_InitMesWinTbl(EditMes1);
                        editMes1().clutDefault = editMes1().clutNow;
                        editMes1().waitFrames = 0;
                        editMes1().pageFrames = 0;
                        editMes1().pageAutoFrames = 0;
                        editMes1().mesId = -1;
                        editMes1().alpha = 128;
                        for (int i2 = 0; turn(i2 < 10); i2++)
                            EditMes1->textVars[i2] = -1;
                        for (int i2 = 0; turn(i2 < 8); i2++)
                            EditMes1->numbers[i2] = 0;
                        editMes1().number = 0;
                        editMes1().numberSigned = 0;
                        editMes1().numberZero = 1;
                        editMes1().numberNarrow = 0;
                        editMes1().extraW = -1;
                        editMes1().extraH = -1;
                        editMes1().cursorLine = -1;
                        editMes1().cursorY = 0;
                        editMes1().cursorOnly = 0;
                        for (int i2 = 0; turn(i2 < 10); i2++)
                        {
                            EditMes1->lines[i2].x = -1;
                            EditMes1->lines[i2].y = -1;
                        }
                        if (a1)
                            CCameraFollow_FollowOn(a1);
                        edTalkChara->motionNo = 0;
                        edTalkChara->motionFlags = 0;
                        edTalkChara->motionOverride = -1.0f;
                        CGamePad_AutoRepeatOff(GamePad);
                        CGamePad_MenuModeOff(GamePad);
                        return 1;
                    }
                    if (ClsMes_State(EditMes1) == 5)
                        ClsMes_GoNextPage(EditMes1);
                    else
                        editMes1().textSpeed = 0.0f;
                }
                editMes1().cursorLine = -1;
                edTalkChara->motionNo = 3;
                edTalkChara->motionFlags = 0;
                edTalkChara->motionOverride = -1.0f;
            }
        }
        else
        {
            if (CGamePad_Down(GamePad, 4096))
            {
                w.edTalkWait--;
                if (w.edTalkWait < 0)
                    w.edTalkWait = i - 1;
            }
            if (CGamePad_Down(GamePad, 16384))
            {
                w.edTalkWait++;
                if (i - 1 < w.edTalkWait)
                    w.edTalkWait = 0;
            }
            if (CGamePad_Down(GamePad, 64))
            {
                if (ClsMes_State(EditMes1) == 3)
                {
                    w.edTalkStep = 1;
                    w.edTalkFirst = 1;
                    int edTalkWait = w.edTalkWait;
                    w.edTalkPage = g_EdEventInfo->talkMes[edTalkWait];
                    if (!edEventInfo().talkSelect && edTalkWait == 3)
                    {
                        int edNowTalkCharaInfoID2 = EdNowTalkCharaInfoID();
                        Pointer<SaveGrdNpc> grdNPCData(CSaveData_GetGrdNPCData(w.saveDataPtr, w.mapNo, edNowTalkCharaInfoID2));
                        if (grdNPCData)
                            grdNPCData->flags |= 2;
                    }
                    int edTalkWait2 = w.edTalkWait;
                    if (!edTalkWait2)
                    {
                        int talkSelect = edEventInfo().talkSelect;
                        if (talkSelect > 0 && talkSelect != 4)
                            goto L1;
                    }
                    if (edTalkWait2 <= 0 || edEventInfo().talkSelect != 4)
                        goto L2;
                L1:
                    editMes1().textSpeed = editMes1().textSpeedNormal;
                    editMes1().mesId = -1;
                    editMes1().fadeIn = 0;
                    editMes1().cols = 70;
                    editMes1().rows = 10;
                    editMes1().lineCount = 0;
                    editMes1().textWidthPx = 0;
                    editMes1().textHeightPx = 0;
                    editMes1().fade = 0.0f;
                    editMes1().fadeIn = 1;
                    editMes1().textSpeed = editMes1().textSpeedNormal;
                    editMes1().pageEnd = 0;
                    editMes1().shownChars = 0.0f;
                    editMes1().entriesDone = 0;
                    editMes1().pageStart = 0;
                    editMes1().pageLast = 0;
                    ClsMes_InitMesWinTbl(EditMes1);
                    editMes1().clutDefault = editMes1().clutNow;
                    editMes1().waitFrames = 0;
                    editMes1().pageFrames = 0;
                    editMes1().pageAutoFrames = 0;
                    editMes1().mesId = -1;
                    editMes1().alpha = 128;
                    for (int i2 = 0; turn(i2 < 10); i2++)
                        EditMes1->textVars[i2] = -1;
                    for (int i2 = 0; turn(i2 < 8); i2++)
                        EditMes1->numbers[i2] = 0;
                    editMes1().number = 0;
                    editMes1().numberSigned = 0;
                    editMes1().numberZero = 1;
                    editMes1().numberNarrow = 0;
                    editMes1().extraW = -1;
                    editMes1().extraH = -1;
                    editMes1().cursorLine = -1;
                    editMes1().cursorY = 0;
                    editMes1().cursorOnly = 0;
                    for (int i2 = 0; turn(i2 < 10); i2++)
                    {
                        EditMes1->lines[i2].x = -1;
                        EditMes1->lines[i2].y = -1;
                    }
                    if (a1)
                        CCameraFollow_FollowOn(a1);
                    edTalkChara->motionNo = 0;
                    edTalkChara->motionFlags = 0;
                    edTalkChara->motionOverride = -1.0f;
                    CGamePad_AutoRepeatOff(GamePad);
                    CGamePad_MenuModeOff(GamePad);
                    if (edEventInfo().talkSelect == 4)
                    {
                        EdSetShopNo(g_EdEventInfo->talkMes[w.edTalkWait]);
                        int edTalkWait3 = w.edTalkWait;
                        if (edTalkWait3 == 1)
                            return 2;
                        if (edTalkWait3 == 2)
                            return 3;
                        if (edTalkWait3 == 3)
                            return 2;
                        if (edTalkWait3 == 4)
                            return 2;
                    }
                    EdSetShopNo(edEventInfo().talkMes[0]);
                    int talkSelect = edEventInfo().talkSelect;
                    if (talkSelect == 1)
                        return 2;
                    if (talkSelect == 2)
                        return 3;
                    if (talkSelect != 3)
                        return 1;
                    if (a3)
                        *Pointer<uint32_t>(a3) = edEventInfo().talkMes[0];
                    return 4;
                }
                editMes1().textSpeed = 0.0f;
            }
        L2:
            if (CGamePad_Down(GamePad, 32))
            {
                CGamePad_AutoRepeatOff(GamePad);
                CGamePad_MenuModeOff(GamePad);
                editMes1().textSpeed = editMes1().textSpeedNormal;
                editMes1().mesId = -1;
                editMes1().fadeIn = 0;
                editMes1().cols = 70;
                editMes1().rows = 10;
                editMes1().lineCount = 0;
                editMes1().textWidthPx = 0;
                editMes1().textHeightPx = 0;
                editMes1().fade = 0.0f;
                editMes1().fadeIn = 1;
                editMes1().textSpeed = editMes1().textSpeedNormal;
                editMes1().pageEnd = 0;
                editMes1().shownChars = 0.0f;
                editMes1().entriesDone = 0;
                editMes1().pageStart = 0;
                editMes1().pageLast = 0;
                ClsMes_InitMesWinTbl(EditMes1);
                editMes1().clutDefault = editMes1().clutNow;
                editMes1().waitFrames = 0;
                editMes1().pageFrames = 0;
                editMes1().pageAutoFrames = 0;
                editMes1().mesId = -1;
                editMes1().alpha = 128;
                for (int i2 = 0; turn(i2 < 10); i2++)
                    EditMes1->textVars[i2] = -1;
                for (int i2 = 0; turn(i2 < 8); i2++)
                    EditMes1->numbers[i2] = 0;
                editMes1().number = 0;
                editMes1().numberSigned = 0;
                editMes1().numberZero = 1;
                editMes1().numberNarrow = 0;
                editMes1().extraW = -1;
                editMes1().extraH = -1;
                editMes1().cursorLine = -1;
                editMes1().cursorY = 0;
                editMes1().cursorOnly = 0;
                for (int i2 = 0; turn(i2 < 10); i2++)
                {
                    EditMes1->lines[i2].x = -1;
                    EditMes1->lines[i2].y = -1;
                }
                if (a1)
                    CCameraFollow_FollowOn(a1);
                edTalkChara->motionNo = 0;
                edTalkChara->motionFlags = 0;
                edTalkChara->motionOverride = -1.0f;
                return 1;
            }
            editMes1().cursorLine = w.edTalkWait;
            edTalkChara->motionNo = 0;
            edTalkChara->motionFlags = 0;
            edTalkChara->motionOverride = -1.0f;
        }
        if (!w.edTalkStep)
        {
            if (a2)
            {
                editMes1().tailOn = 0;
                editMes1().anchorMode = 8;
            }
            ClsMes_AutoSetSub(EditMes1, a0, edTalkChara, frame + 0x180);
            ClsMes_AutoSet(EditMes1, frame + 0x180);
        }
        else
        {
            editMes1().tailOn = 1;
            editMes1().anchorMode = 0;
            ClsMes_AutoSetSub(EditMes1, edTalkChara, a0, frame + 0x180);
            ClsMes_AutoSet(EditMes1, frame + 0x180);
        }
        int edTalkStep2 = w.edTalkStep;
        if (edTalkStep2 != 1)
        {
            if (!edTalkStep2 && w.edTalkFirst)
            {
                editMes1().textSpeed = 0.0f;
                w.edTalkFirst = ClsMes_MakeMesWin(EditMes1, w.edTalkPage);
            }
        }
        else if (w.edTalkFirst)
            w.edTalkFirst = ClsMes_MakeMesWin(EditMes1, w.edTalkPage);
        return 0;
    }

    // CNPCharacter *EdNowTalkChara(): the villager talked to.
    DC_FUNCTION(0x199070, "EdNowTalkChara__Fv", int, EdNowTalkChara, ())
    {
        return world().edTalkChara.address;
    }

    // int EdNowTalkCharaInfoID(): its talk's info id.
    DC_FUNCTION(0x199080, "EdNowTalkCharaInfoID__Fv", int, EdNowTalkCharaInfoID, ())
    {
        return world().edTalkInfo;
    }

    // void EdEventSpriteDraw(): the town editor's event pictures (its sprite table) drawn.
    DC_FUNCTION(0x1989d0, "EdEventSpriteDraw__Fv", void, EdEventSpriteDraw, ())
    {
        Frame<0xd0> frame;
        Pointer<IntRect> intRect(frame + 0xb0);
        Pointer<IntRect> intRect2(frame + 0xc0);
        int i = 45;
        for (;;)
        {
            if (i >= 50)
            {
                CTextureManager_ReloadTexture(TexManager, GetVif1Packet(), 45);
                CSpriteTable_DrawTable(SpriteTable);
                return;
            }
            loopTurned();
            int n = 0;
            for (int i2 = 0; turn(i2 < 16); i2++)
            {
                Pointer<EdSprite> sprite(GetSprite(i2));
                if (!sprite)
                    break;
                if (sprite->textured && sprite->shown)
                {
                    intRect->h = 0;
                    intRect->w = 0;
                    intRect->y = 0;
                    intRect->x = 0;
                    intRect2->h = 0;
                    intRect2->w = 0;
                    intRect2->y = 0;
                    intRect2->x = 0;
                    intRect->x = fptosi(sprite->x);
                    intRect->y = fptosi(sprite->y);
                    intRect->w = sprite->width;
                    intRect->h = sprite->height;
                    intRect2->x = sprite->texU;
                    intRect2->y = sprite->texV;
                    intRect2->w = sprite->texWidth;
                    intRect2->h = sprite->texHeight;
                    if (intRect->w < 0)
                        intRect->w = intRect2->w;
                    if (intRect->h < 0)
                        intRect->h = intRect2->h;
                    if (sprite->texture.group == i)
                    {
                        if (!n)
                        {
                            CTextureManager_ReloadTexture(TexManager, GetVif1Packet(), i);
                            n = 1;
                        }
                        setbilinear(sprite->bilinear);
                        sprite->x += sprite->stepX;
                        sprite->y += sprite->stepY;
                        if (!sprite->rotated)
                        {
                            int vif1Packet = GetVif1Packet();
                            set2DSprite6(vif1Packet, AddressOf(sprite, texture), intRect, intRect2, uint8_t(sprite->red), uint8_t(sprite->green), uint8_t(sprite->blue), uint8_t(sprite->alpha));
                        }
                        else
                        {
                            int vif1Packet = GetVif1Packet();
                            set2DSpriteRot2(vif1Packet, AddressOf(sprite, texture), intRect, intRect2, sprite->pivotX, sprite->pivotY, sprite->angle, uint8_t(sprite->red), uint8_t(sprite->green), uint8_t(sprite->blue), uint8_t(sprite->alpha));
                        }
                    }
                }
            }
            i++;
        }
    }

    // void EdEventBackSpriteDraw(): the town editor's event background picture drawn.
    DC_FUNCTION(0x198c70, "EdEventBackSpriteDraw__Fv", void, EdEventBackSpriteDraw, ())
    {
        CTextureManager_ReloadTexture(TexManager, GetVif1Packet(), 46);
        CSpriteTable_DrawTable(SpriteTableBack);
    }

    // GetStackInt(RS_STACKDATA *): it calls fptosi.
    DC_FUNCTION(0x18a350, "GetStackInt__FP12RS_STACKDATA", int, GetStackInt, (Pointer<ScriptStackData> a0))
    {
        if (a0->type == 1)
            return fptosi(asFloat(a0->value));
        return a0->value;
    }

    // GetStackString(RS_STACKDATA *): a leaf (no calls).
    DC_FUNCTION(0x18a3d0, "GetStackString__FP12RS_STACKDATA", int, GetStackString, (Pointer<ScriptStackData> a0))
    {
        return a0->value;
    }

    // SetStack(RS_STACKDATA *, int): a leaf (no calls).
    DC_FUNCTION(0x18a3e0, "SetStack__FP12RS_STACKDATAi", void, SetStack, (Pointer<ScriptStackData> a0, int a1))
    {
        if (a0->type != 3)
            return;
        Pointer<ScriptStackData>(a0->value)->value = a1;
    }

    // EdGetEvent(ED_EVENT_POINT *, int, ED_EVENT_PARAM *, float *, float *, float): it calls CheckEventPoint,
    // sceVu0CopyVector, CEditGround::GetPartsObject, GetPosRot, sceVu0SubVector, DistVector, AngleCmp, AngleLimit and
    // others.
    DC_FUNCTION(0x184350, "EdGetEvent__FP14ED_EVENT_POINTiP14ED_EVENT_PARAMPfPff", int, EdGetEvent, (int a0, int a1, Pointer<EdEventParam> a2, int a3, int a4, Float a5))
    {
        Frame<0x140> frame;
        Pointer<FVector> vector(frame + 0xa0);
        Pointer<FVector> vector2(frame + 0xb0);
        Pointer<FVector> vector3(frame + 0xe0);
        World &w = world();
        int word0C = w.edExchangeInfo.word0C;
        Pointer<EdEventPoint> edEventPoint(a0);
        Float x4 = -1.0f;
        int i = 0;
        Float distVector;
        while (turn(i < a1))
        {
            if (CheckEventPoint(edEventPoint, a5))
            {
                sceVu0CopyVector(vector.address, int(AddressOf(edEventPoint, point).address));
                sceVu0CopyVector(frame + 0xc0, int(AddressOf(edEventPoint, gap080[0]).address));
                sceVu0CopyVector(vector2.address, int(AddressOf(edEventPoint, turn).address));
                sceVu0CopyVector(frame + 0xd0, int(AddressOf(edEventPoint, turn).address));
                int object = edEventPoint->object;
                int partsNo = edEventPoint->partsNo;
                if (partsNo >= 0)
                {
                    int partsObject = CEditGround_GetPartsObject(word0C, partsNo);
                    if (!partsObject)
                        goto L1;
                    GetPosRot(partsObject, vector, vector2);
                    GetPosRot(partsObject, frame + 0xc0, frame + 0xd0);
                }
                else
                {
                    if (object)
                        GetPosRot(object, vector, vector2);
                    if (object)
                        GetPosRot(object, frame + 0xc0, frame + 0xd0);
                }
                if (edEventPoint->kind == 2)
                {
                    sceVu0SubVector(vector3.address, vector.address, a3);
                    vector3->y = 0.0f;
                    distVector = DistVector(vector3);
                    Float f2 = asFloat(*Pointer<uint32_t>(a3 + 4));
                    Float y4 = vector->y;
                    if (y4 < f2 - 1.0f || y4 > 20.0f + f2)
                        distVector = Float(1000000);
                }
                else
                    distVector = DistVector2(vector, a3);
                int n = 0;
                if (distVector < edEventPoint->size.x)
                {
                    n = 1;
                    int kind = edEventPoint->kind;
                    if (kind != 5)
                    {
                        if ((kind == 1 || kind == 4) && AngleCmp(asFloat(*Pointer<uint32_t>(a4 + 4)), vector2->y, 0.8f))
                            n = 0;
                    }
                    else
                    {
                        Float angleLimit = AngleLimit(asFloat(*Pointer<uint32_t>(a4 + 4)) - 3.14f);
                        if (AngleCmp(angleLimit, vector2->y, 0.8f))
                            n = 0;
                    }
                }
                if (n && (x4 < 0.0f || x4 > edEventPoint->size.x))
                {
                    x4 = edEventPoint->size.x;
                    a2->kind = edEventPoint->kind;
                    a2->partsObject = edEventPoint->partsNo;
                    sceVu0CopyVector(int(AddressOf(a2, gap008[8]).address), vector.address);
                    sceVu0CopyVector(int(AddressOf(a2, gap008[24]).address), frame + 0xc0);
                    sceVu0CopyVector(int(AddressOf(a2, gap008[40]).address), vector2.address);
                    *Pointer<Quad>(frame + 0xf0) = *Pointer<Quad>(0x269940);
                    sceVu0UnitMatrix(frame + 0x100);
                    sceVu0RotMatrixY(frame + 0x100, frame + 0x100, vector2->y);
                    sceVu0ApplyMatrix(frame + 0xf0, frame + 0x100, frame + 0xf0);
                    sceVu0AddVector(frame + 0xf0, frame + 0xf0, vector.address);
                    sceVu0CopyVector(int(AddressOf(a2, gap008[56]).address), frame + 0xf0);
                    a2->point = edEventPoint;
                }
            }
        L1:
            i++;
            edEventPoint = Pointer<EdEventPoint>(edEventPoint.address + 144);
        }
        if (x4 <= 0.0f)
            return 0;
        return 1;
    }

    // ClearObjAnime(int): it calls GetObjAnime.
    DC_FUNCTION(0x18a230, "ClearObjAnime__Fi", void, ClearObjAnime, (int a0))
    {
        if (a0 >= 0)
        {
            Pointer<ObjAnimeSeq> objAnime(GetObjAnime(a0));
            if (!objAnime)
                return;
            objAnime->type = -1;
            return;
        }
        for (int i = 0; turn(i < 16); i++)
            obj_anime[i].type = -1;
    }

    // SetWorkFlag(int, int): a leaf (no calls).
    DC_FUNCTION(0x18a2d0, "SetWorkFlag__Fii", int, SetWorkFlag, (int a0, int a1))
    {
        if (a0 < 0 || a0 >= 32)
            return 0;
        work_flag[a0] = a1;
        return 1;
    }

    // GetWorkFlag(int): a leaf (no calls).
    DC_FUNCTION(0x18a310, "GetWorkFlag__Fi", int, GetWorkFlag, (int a0))
    {
        if (a0 >= 0 && a0 < 32)
            return work_flag[a0];
        return 0;
    }

    // GetStackFloat(RS_STACKDATA *): a leaf (no calls).
    DC_FUNCTION(0x18a3a0, "GetStackFloat__FP12RS_STACKDATA", Float, GetStackFloat, (Pointer<ScriptStackData> a0))
    {
        if (!a0->type)
            return Float(a0->value);
        return asFloat(a0->value);
    }

    // SetStack(RS_STACKDATA *, float): a leaf (no calls).
    DC_FUNCTION(0x18a400, "SetStack__FP12RS_STACKDATAf", void, SetStack2, (Pointer<ScriptStackData> a0, Float a1))
    {
        if (a0->type != 3)
            return;
        Pointer<ScriptStackData>(a0->value)->value = a1.bits;
    }

    // PrintMemory(): a leaf (no calls).
    DC_FUNCTION(0x18a420, "PrintMemory__Fv", void, PrintMemory, ())
    {
    }

    // GetObjHandle(int): a leaf (no calls).
    DC_FUNCTION(0x18a430, "GetObjHandle__Fi", int, GetObjHandle, (int a0))
    {
        if (a0 >= 0 && a0 < 32)
            return (ObjHandle + a0).address;
        return 0;
    }

    // SetObjHandle(int, CMapParts *, char *): it calls GetObjHandle, memset, CMapObject::GetCollisionFrame,
    // CFrame::SetPosition, CFrame::SetRotation, CFrame::SearchFrame.
    DC_FUNCTION(0x18a470, "SetObjHandle__FiP9CMapPartsPc", int, SetObjHandle2, (int a0, Pointer<CMapParts> a1, int a2))
    {
        Pointer<ObjectHandle> objHandle(GetObjHandle(a0));
        if (!objHandle)
            return 0;
        if (!a1)
            return 0;
        if (!a2)
            return 0;
        memset(objHandle.address, 0, 56);
        objHandle->frames[0] = a1->frames[0].as<CFrame>();
        objHandle->frames[1] = a1->frames[1].as<CFrame>();
        objHandle->frames[2] = a1->frames[2].as<CFrame>();
        objHandle->frames[3] = a1->frames[3].as<CFrame>();
        objHandle->frames[4] = Pointer<CFrame>(CMapObject_GetCollisionFrame(a1));
        objHandle->frames[5] = a1->extraModelA.as<CFrame>();
        objHandle->frames[6] = a1->extraModelB.as<CFrame>();
        int collisionFrame2 = a1->collisionFrame2.address;
        int collisionFrame22;
        if (!collisionFrame2)
            collisionFrame22 = 0;
        else
        {
            CFrame_SetPosition2(collisionFrame2, a1->positionX, a1->positionY, a1->positionZ);
            CFrame_SetRotation(a1->collisionFrame2, a1->rotationX, a1->rotationY, a1->rotationZ);
            collisionFrame22 = a1->collisionFrame2.address;
        }
        objHandle->frames[7] = Pointer<CFrame>(collisionFrame22);
        objHandle->frames[8] = a1->subFrame.as<CFrame>();
        for (int i = 9; turn(i < 12); i++)
            objHandle->frames[i] = nullptr;
        if (*Pointer<uint8_t>(a2))
        {
            for (int i = 0; turn(i < 12); i++)
            {
                int frames = objHandle->frames[i].address;
                if (frames)
                    objHandle->frames[i] = Pointer<CFrame>(CFrame_SearchFrame(frames, a2));
            }
            objHandle->mapParts = nullptr;
        }
        else
            objHandle->mapParts = a1;
        return 1;
    }

    // SetObjHandle(int, CCharacter *, char *): it calls GetObjHandle, memset, CFrame::SearchFrame.
    DC_FUNCTION(0x18a640, "SetObjHandle__FiP10CCharacterPc", int, SetObjHandle3, (int a0, Pointer<CCharacter> a1, int a2))
    {
        Pointer<ObjectHandle> objHandle(GetObjHandle(a0));
        if (!objHandle)
            return 0;
        if (!a1)
            return 0;
        if (!a2)
            return 0;
        memset(objHandle.address, 0, 56);
        objHandle->frames[0] = a1->rootFrame;
        objHandle->frames[1] = Pointer<CFrame>(a1->partFrame);
        for (int i = 2; turn(i < 12); i++)
            objHandle->frames[i] = nullptr;
        if (*Pointer<uint8_t>(a2))
        {
            for (int i = 0; turn(i < 12); i++)
            {
                int frames = objHandle->frames[i].address;
                if (frames)
                    objHandle->frames[i] = Pointer<CFrame>(CFrame_SearchFrame(frames, a2));
            }
            objHandle->mapParts = nullptr;
        }
        else
            objHandle->character = a1;
        return 1;
    }

    // SetObjHandle(int, CFrame *): it calls GetObjHandle, memset.
    DC_FUNCTION(0x18a780, "SetObjHandle__FiP6CFrame", int, SetObjHandle, (int a0, int a1))
    {
        Pointer<ObjectHandle> objHandle(GetObjHandle(a0));
        if (!a1)
            return 0;
        memset(objHandle.address, 0, 56);
        objHandle->frames[0] = Pointer<CFrame>(a1);
        return 1;
    }

    // obj_draw(OBJ_HANDLE *, int): a leaf (no calls).
    DC_FUNCTION(0x18a7f0, "obj_draw__FP10OBJ_HANDLEi", void, obj_draw, (Pointer<ObjectHandle> a0, int a1))
    {
        if (!a0)
            return;
        int n = 2;
        int n2 = 4;
        if (a1)
        {
            n = 1;
            n2 = 1;
        }
        Pointer<CMapParts> mapParts = a0->mapParts;
        if (mapParts)
        {
            mapParts->shown = a1;
            return;
        }
        for (int i = 0; turn(i < 12); i++)
        {
            Pointer<CFrame> frames = a0->frames[i];
            if (frames)
            {
                frames->attr.drawFlags = n;
                a0->frames[i]->collisionFlags = n2;
            }
        }
    }

    // set_obj_pos(OBJ_HANDLE *, float *): it calls CFrame::SetPosition.
    DC_FUNCTION(0x18a870, "set_obj_pos__FP10OBJ_HANDLEPf", void, set_obj_pos, (Pointer<ObjectHandle> a0, int a1))
    {
        Pointer<CMapParts> mapParts = a0->mapParts;
        if (mapParts)
        {
            callAt<void>(mapParts->vtable->setPositionPtr, int(mapParts.address), a1);
            return;
        }
        Pointer<CCharacter> character2 = a0->character;
        if (character2)
        {
            callAt<void>(character2->vtable->setPositionPtr, int(character2.address), a1);
            return;
        }
        for (int i = 0; turn(i < 12); i++)
        {
            int frames = a0->frames[i].address;
            if (frames)
                CFrame_SetPosition(frames, a1);
        }
    }

    // get_obj_pos(OBJ_HANDLE *, float *): it calls CMapParts::GetPosition, sceVu0CopyVector.
    DC_FUNCTION(0x18a930, "get_obj_pos__FP10OBJ_HANDLEPf", void, get_obj_pos, (Pointer<ObjectHandle> a0, int a1))
    {
        int mapParts = a0->mapParts.address;
        if (mapParts)
        {
            CMapParts_GetPosition(mapParts, a1);
            return;
        }
        Pointer<CCharacter> character2 = a0->character;
        if (character2)
        {
            callAt<void>(character2->vtable->getPositionPtr, int(character2.address), a1);
            return;
        }
        for (int i = 0; turn(i < 12); i++)
        {
            int n = a0->frames[i].address;
            if (n)
            {
                sceVu0CopyVector(a1, n + 544);
                return;
            }
        }
    }

    // get_obj_world_pos(OBJ_HANDLE *, float *): it calls CMapParts::GetPosition, CFrame::GetWorldPosition.
    DC_FUNCTION(0x18a9e0, "get_obj_world_pos__FP10OBJ_HANDLEPf", void, get_obj_world_pos, (Pointer<ObjectHandle> a0, int a1))
    {
        Frame<0x20> frame;
        int mapParts = a0->mapParts.address;
        if (mapParts)
        {
            CMapParts_GetPosition(mapParts, a1);
            return;
        }
        Pointer<CCharacter> character2 = a0->character;
        if (character2)
        {
            callAt<void>(character2->vtable->getPositionPtr, int(character2.address), a1);
            return;
        }
        *Pointer<Quad>(frame + 0x10) = *Pointer<Quad>(2530000);
        for (int i = 0; turn(i < 12); i++)
        {
            int n = a0->frames[i].address;
            if (n)
            {
                CFrame_GetWorldPosition(n, a1, frame + 0x10);
                return;
            }
        }
    }

    // set_obj_rot(OBJ_HANDLE *, float *): it calls CFrame::SetRotType, CFrame::SetRotation.
    DC_FUNCTION(0x18aaa0, "set_obj_rot__FP10OBJ_HANDLEPf", void, set_obj_rot, (Pointer<ObjectHandle> a0, Pointer<FVector> a1))
    {
        Pointer<CMapParts> mapParts = a0->mapParts;
        if (mapParts)
        {
            callAt<void>(mapParts->vtable->setRotationXyz, int(mapParts.address), int(a1.address), Float(a1->x), Float(a1->y), Float(a1->z));
            return;
        }
        Pointer<CCharacter> character2 = a0->character;
        if (character2)
        {
            callAt<void>(character2->vtable->setRotationXyz, int(character2.address), int(a1.address), Float(a1->x), Float(a1->y), Float(a1->z));
            return;
        }
        for (int i = 0; turn(i < 12); i++)
        {
            int frames = a0->frames[i].address;
            if (frames)
            {
                CFrame_SetRotType(frames, 2);
                CFrame_SetRotation(a0->frames[i], a1->x, a1->y, a1->z);
            }
        }
    }

    // get_obj_rot(OBJ_HANDLE *, float *): it calls CFrame::GetRotation.
    DC_FUNCTION(0x18aba0, "get_obj_rot__FP10OBJ_HANDLEPf", void, get_obj_rot, (Pointer<ObjectHandle> a0, int a1))
    {
        Pointer<CMapParts> mapParts = a0->mapParts;
        if (mapParts)
        {
            callAt<void>(mapParts->vtable->getRotationPtr, int(mapParts.address), a1);
            return;
        }
        Pointer<CCharacter> character2 = a0->character;
        if (character2)
        {
            callAt<void>(character2->vtable->getRotationPtr, int(character2.address), a1);
            return;
        }
        for (int i = 0; turn(i < 12); i++)
        {
            int n = a0->frames[i].address;
            if (n)
            {
                CFrame_GetRotation(n, a1);
                return;
            }
        }
    }

    // EdEventFinish(): it calls CFrame::DeleteReference.
    DC_FUNCTION(0x197a50, "EdEventFinish__Fv", void, EdEventFinish, ())
    {
        edEventInfo().drawBack = 0;
        edEventInfo().drawShadow = 0;
        edEventInfo().screenFilter = 0;
        edEventInfo().lightChanged = 0;
        edEventInfo().windW = -1.0f;
        CFrame_DeleteReference(edEventInfo().player->rootFrame);
        int partFrame = edEventInfo().player->partFrame;
        if (!partFrame)
            return;
        CFrame_DeleteReference(partFrame);
    }
}
