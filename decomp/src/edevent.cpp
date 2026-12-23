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
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint32_t &local(const Call &call, uint32_t off) { return word(call, call.sp() + off); }
    }

    // int EdEventPointCpPoly(float *pos, ED_EVENT_POINT *points, int count, CCPoly *poly, float range): the
    // character made the first time (its CObject, vtable 0x2A12B0, texture anime, its arrays, then its own
    // virtual +0xC4); its size 3. For each point of kind 2 in range (0x183A60): its position and turn, moved with its
    // map object when it has one (0x1A1880 on the map's parts list, else its own), the character put there and the
    // polygon under it picked up. The number picked up.
    DC_FUNCTION(0x184a50, "EdEventPointCpPoly__FPfP14ED_EVENT_POINTiP6CCPolyf", int, EdEventPointCpPoly, (Pointer<Float> pos, Pointer<EdEventPoint> points, int count2, int poly, Float range))
    {
        Frame<0xb0> frame;
        Pointer<FVector> local(frame + 0x90);
        Pointer<FVector> posRot(frame + 0xa0);
        World &w = world();
        Pointer<EdEventPoint> point = points;
        Pointer<CEditGround> word0C = w.edExchangeInfo.ground;
        if (!w.edEventPolyMade)
        {
            CObject_construct2(chara, 1.0f);
            chara->vtable = CCharacterVtable;
            CTextureAnime_construct2(AddressOf(chara, texAnime), 0, 0);
            game_construct_array(AddressOf(chara, motions), MotionParam_construct.address, 0, 128, 8);
            game_construct_array(AddressOf(chara, shadowMotions), MotionParam_construct.address, 0, 128, 8);
            game_construct_array(AddressOf(chara, pointLights[0]), CFakePointLight_construct.address, 0, 48, 2);
            chara->vtable->initialize(chara);
            w.edEventPolyMade = 1;
        }
        chara->bodyRadius = 3.0f;
        int i = 0;
        for (int i2 = 0; turn(i2 < count2); i2++, point++)
        {
            if (point->kind == 2 && CheckEventPoint(point, range))
            {
                sceVu0CopyVector(local, AddressOf(point, point));
                sceVu0CopyVector(posRot, AddressOf(point, turn));
                Pointer<CMapObject> object(point->object);
                if (point->partsNo >= 0)
                {
                    Pointer<CMapObject> partsObject(CEditGround_GetPartsObject(word0C, point->partsNo));
                    if (partsObject)
                    {
                        GetPosRot(partsObject, local, posRot);
                        CCharacter_SetPosition(chara, local);
                        i += CCharacter_PickUpPoly(chara, pos, poly);
                    }
                }
                else
                {
                    if (object)
                        GetPosRot(object, local, posRot);
                    CCharacter_SetPosition(chara, local);
                    i += CCharacter_PickUpPoly(chara, pos, poly);
                }
            }
        }
        return i;
    }
    // void EdEventPointDraw(ED_EVENT_POINT *points, int count, float range): nothing while edMapFlag[0] is set. The
    // marker's turn steps by gp - 0x7D6C (0.05), less 2 pi past pi; the twinkle's size, past 1, goes back to 0 with a
    // wait of 10 to 29 frames (rand % 20 + 10), and once the wait is spent grows by gp - 0x7D70 (0.3) a frame; the wait
    // counts down. Each point (0x90 apart) in range (CheckEventPoint) of kind 2, or of kind 3 with a count
    // (+ 0x20), is placed at its position and turn (+ 0x50, + 0x70), moved with its map object (+ 0x14, or the map's
    // part + 0xC from 0x1D19BBC's ground when that is not negative). Kind 2: the marker model (0x1D19BC0) put there,
    // turned to the point's yaw and drawn. Kind 3: the sprite (0x1D19BC4) put there, 2 x the size wide and the size
    // high, its + 4 up by 1, and drawn.
    DC_FUNCTION(0x184750, "EdEventPointDraw__FP14ED_EVENT_POINTif", void, EdEventPointDraw, (Pointer<EdEventPoint> points, int count2, Float range))
    {
        Frame<0xa0> frame;
        Pointer<FVector> local(frame + 0x80);
        Pointer<FVector> posRot(frame + 0x90);
        World &w = world();
        if (w.edMapFlag[0])
            return;
        Pointer<CEditGround> word0C = w.edExchangeInfo.ground;
        Pointer<CFrame> frame2 = w.edExchangeInfo.itemBoxModel;
        Pointer<C3DSprite> effect = w.edExchangeInfo.effect;
        Pointer<EdEventPoint> point = points;
        if (!w.edEventSpinStarted)
        {
            w.edEventSpin = 0.0f;
            w.edEventSpinStarted = 1;
        }
        Float edEventSpin = w.edEventSpin + 0.05f;
        w.edEventSpin = edEventSpin;
        if (edEventSpin > 3.141592f)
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
        for (int i = 0; turn(i < count2); i++, point++)
        {
            if (CheckEventPoint(point, range))
            {
                if (point->kind == 3)
                {
                    if (point->param1 <= 0)
                        continue;
                }
                else if (point->kind != 2)
                    continue;
                sceVu0CopyVector(local, AddressOf(point, point));
                sceVu0CopyVector(posRot, AddressOf(point, turn));
                Pointer<CMapObject> object(point->object);
                if (point->partsNo < 0)
                {
                    if (object)
                        GetPosRot(object, local, posRot);
                }
                else
                {
                    Pointer<CMapObject> partsObject(CEditGround_GetPartsObject(word0C, point->partsNo));
                    if (!partsObject)
                        continue;
                    GetPosRot(partsObject, local, posRot);
                }
                if (point->kind == 2 && frame2)
                {
                    CFrame_SetPosition(frame2, local);
                    CFrame_SetRotation(frame2, 0.0f, posRot->y, 0.0f);
                    MGDraw(frame2);
                }
                if (point->kind == 3)
                {
                    sceVu0CopyVector(effect, local);
                    effect->width = 2.0f * w.edEventTwinkle;
                    effect->height = w.edEventTwinkle;
                    effect->position.y += 1.0f;
                    C3DSprite_Draw(effect);
                }
            }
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
    DC_FUNCTION(0x17cbf0, "EdDrawSysCursor__FP14ED_EVENT_POINTi", void, EdDrawSysCursor, (Pointer<EdEventPoint> points, int count2))
    {
        Frame<0xa0> frame;
        Pointer<FVector> position(frame + 0x70);
        Pointer<int> values(frame + 0x80);
        Pointer<FVector> position2(frame + 0x90);
        World &w = world();
        if (*EdDebugParamDrawOff)
            return;
        if (!w.edCursorBobStarted)
        {
            w.edCursorBob = 2.5f;
            w.edCursorBobStarted = 1;
        }
        Float edCursorBob = w.edCursorBob - 0.1f;
        w.edCursorBob = edCursorBob;
        if (edCursorBob < 0.0f)
            w.edCursorBob = 2.5f;
        SetMonsterNameDrawFlag(0);
        for (int i = 0; turn(i < 10 && w.drawNpcCursor); i++)
        {
            int flag = 0;
            if (EdVillager[i].on && EdVillager[i].homeReady)
                flag = 1;
            if (flag & 255)
            {
                Pointer<CNPCharacter> nPCharacter = EdVillager + i;
                sceVu0CopyVector(position, AddressOf(nPCharacter, position));
                position->y += 2.0f + EdVillager[i].shopTalkScale;
                if (!w.edInterior && !CNPCharacter_CheckDraw(nPCharacter) && !EdVillager[i].word1468)
                {
                    if (w.mapNo != 3 || EdVillager[i].talkInfo != 8)
                    {
                        position->y += w.edCursorBob;
                        CFrame_SetPosition(w.edArrowModel, position);
                        CFrame_SetRotation(w.edArrowModel, 0.0f, 0.0f, 0.0f);
                        MGDraw(w.edArrowModel);
                    }
                }
                else if (CNPCharacter_CheckDraw(nPCharacter) && EdVillager[i].word1468 && !EdCheckViewMode())
                {
                    CFrame_SetPosition(w.edNameMarkModel, position);
                    MGDraw(w.edNameMarkModel);
                    position->w = 1.0f;
                    if (MGRotTransPers2D(values, position, 0))
                    {
                        MonsterNameMake(w.mapNo * 5 * 20 - 2000 + EdVillager[i].talkInfo);
                        MonsterNamePosSet(values[0], values[1] - 70);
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
                edChara->vtable->getPositionPtr(edChara, position2);
                if (!w.edCursorSpinStarted)
                {
                    w.edCursorSpin = 0.0f;
                    w.edCursorSpinStarted = 1;
                }
                Float bob = 0.5f * sinf(w.edCursorSpin);
                position2->y += 3.0f + w.edChara->shopTalkScale + bob;
                Float edCursorSpin = w.edCursorSpin + 0.1f;
                w.edCursorSpin = edCursorSpin;
                if (edCursorSpin > 3.141592f)
                    w.edCursorSpin -= 6.2831855f;
                CFrame_SetPosition(w.edPointCursorModel, position2);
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
    DC_FUNCTION(0x197ad0, "EdEventMode__FP13CCameraFollowi", int, EdEventMode, (Pointer<CCameraFollow> camera2, int unused))
    {
        Frame<0x160> frame;
        Pointer<FVector> pos(frame + 0x60);
        Pointer<FVector> ref(frame + 0x70);
        Pointer<char> s(frame + 0x80);
        Pointer<FVector> localPos(frame + 0x100);
        Pointer<FVector> localRot(frame + 0x110);
        Pointer<FVector> position(frame + 0x120);
        Pointer<FVector> position2(frame + 0x130);
        Pointer<FVector> sum(frame + 0x140);
        Pointer<FVector> xyz(frame + 0x150);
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
            Pointer<int> words = AddressOf(g_EdEventInfo, npcCollision).as<int>();
            if (w.edEventDebugChara >= 0)
                words = AddressOf(g_EdEventInfo, npcCollisionOf[w.edEventDebugChara]).as<int>();
            CCamera_GetPos(camera2, pos);
            CCamera_GetRef(camera2, ref);
            switch (w.edEventDebugMode)
            {
            case 0:
                CCameraFollow_FollowOff(camera2);
                EdDMoveCamera(pos, ref);
                CCamera_SetPos(camera2, pos);
                CCamera_SetRef(camera2, ref);
                break;
            case 1:
                CCameraFollow_FollowOff(camera2);
                EdDMoveCameraRef(pos, ref);
                CCamera_SetPos(camera2, pos);
                CCamera_SetRef(camera2, ref);
                break;
            case 2:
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
                if (w.edEventDebugChara == -1)
                    EdDMoveChara(edEventInfo().player, camera2);
                else
                {
                    EdDMoveChara(edEventInfo().villagers.address + (w.edEventDebugChara * 33) * 160, camera2);
                }
                if (CGamePad_Down(GamePad, 64))
                    *words = !*words;
                break;
            }
            }
            EdDPrint(mode_name[w.edEventDebugMode]);
            Pointer<CCharacter> player = edEventInfo().player;
            if (w.edEventDebugChara >= 0)
            {
                player = Pointer<CCharacter>(edEventInfo().villagers.address + (w.edEventDebugChara * 33) * 160);
            }
            player->vtable->getPositionPtr(player, localPos);
            player->vtable->getRotationPtr(player, localRot);
            GetLocalPos(localPos, localPos);
            GetLocalRot(localRot, localRot);
            sprintf(s, "select chara %d\ncollision %d\n", w.edEventDebugChara, *words);
            EdDPrint(s);
            EdDPrintVector(" pos = ", localPos);
            EdDPrintVector(" rot = ", localRot);
            sprintf(s, " amb %5.1f %5.1f %5.1f %5.1f\n", Double(player->ambientAddR), Double(player->ambientAddG), Double(player->ambientAddB), Double(player->ambientAlpha));
            EdDPrint(s);
            EdDPrint("camera\n");
            GetLocalPos(pos, pos);
            GetLocalPos(ref, ref);
            EdDPrintVector(" pos = ", pos);
            EdDPrintVector(" ref = ", ref);
            Float angle = CCameraFollow_GetAngle(camera2);
            localRot->z = 0.0f;
            localRot->x = 0.0f;
            localRot->y = angle;
            GetLocalRot(localRot, localRot);
            sprintf(s, " angle = %4.3f\n", Double(localRot->y));
            EdDPrint(s);
            sprintf(s, " height = %6.2f\n", Double(pos->y - ref->y));
            EdDPrint(s);
            pos->y = 0.0f;
            ref->y = 0.0f;
            sprintf(s, " distance = %6.2f\n", Double(DistVector2(pos, ref)));
            EdDPrint(s);
            sprintf(s, " projection = %7.1f\n", Double(MGGetProjection()));
            EdDPrint(s);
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
            if (edEventInfo().projection > 0.0f)
                MGSetProjection(edEventInfo().projection);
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
            if (edEventInfo().projection > 0.0f)
                MGSetProjection(edEventInfo().projection);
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
        edEventInfo().camera = camera2;
        if (edEventInfo().word04)
            SetWorldCoord(AddressOf(g_EdEventInfo, startPos), AddressOf(g_EdEventInfo, startRot));
        for (int i = 0; turn(i < 8); i++)
        {
            if (g_EdEventInfo->mesWin[i])
                ClsMes_Step(g_EdEventInfo->mesWin[i]);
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
            if (w.edScriptMenu)
            {
                w.edEventMenuStep = 0;
                if (!EdInitMenu(w.edScriptMenu))
                    w.edScriptMenu = 0;
                w.edEventFieldShown = 1;
            }
        }
        else
        {
            if (w.edEventMenuStep != 2 && w.edEventMenuStep != 1)
            {
                if (!w.edEventMenuStep)
                {
                    w.edEventFieldShown = 1;
                    Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, "frame_image", -1);
                    if (EdInitModeFinish(edEventInfo().camera, texture))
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
                    if (w.edScriptMenu != 7)
                    {
                        if (w.edScriptMenu != 6 && (w.edScriptMenu == 9 || w.edScriptMenu == 5))
                        {
                            int usedItem = EdGetUseItem();
                            if (w.edUseItemRecord)
                                w.edUseItemRecord->value = usedItem;
                            w.edUseItemRecord = nullptr;
                        }
                    }
                    else
                    {
                        if (w.edWorldMapResult)
                            w.edWorldMapResult->value = w.mapEscape + 1;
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
        if (edEventInfo().projection > 0.0f)
            MGSetProjection(edEventInfo().projection);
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
                edFollowChara->vtable->getPositionPtr(edFollowChara, position);
                CCameraFollow_SetFollow(camera2, position->x, position->y + 0.8f * w.edFollowChara->shopTalkScale, position->z);
            }
            Pointer<CCharacter> edCamRefChara = w.edCamRefChara;
            if (edCamRefChara)
            {
                *position2 = {0.0f, 0.0f, 0.0f, 1.0f};
                edCamRefChara->vtable->getPositionPtr(edCamRefChara, position2);
                sceVu0AddVector(position2, position2, sync_camera_ref_offset);
                CCamera_SetRef2(camera2, position2->x, position2->y + 0.8f * w.edCamRefChara->shopTalkScale, position2->z);
            }
            if (w.edCamRefObject)
            {
                get_obj_world_pos(w.edCamRefObject, sum);
                sceVu0AddVector(sum, sum, sync_camera_ref_offset);
                CCamera_SetRef2(camera2, sum->x, sum->y, sum->z);
            }
            if (w.edCamPosObject)
            {
                get_obj_world_pos(w.edCamPosObject, xyz);
                CCamera_SetPos(camera2, xyz);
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
    DC_FUNCTION(0x198f90, "EdTalkModeInit__FP12CNPCharacteri", int, EdTalkModeInit, (Pointer<CNPCharacter> edTalkChara, int info))
    {
        World &w = world();
        if (edTalkChara->talkInfo < 0)
            return 0;
        w.edTalkChara = edTalkChara;
        if (info < 0)
            w.edTalkInfo = edTalkChara->talkInfo;
        else
            w.edTalkInfo = info;
        w.edTalkStep = 0;
        w.edTalkFirst = 1;
        w.edTalkPage = 0;
        w.edTalkVariant = 0;
        if (edTalkChara->talkVariants)
            w.edTalkVariant = rand() % 3;
        w.edTalkWait = 0;
        edEventInfo().talkNpc = int(edTalkChara.address - EdVillager.address) / 5280;
        edEventInfo().talkSelect = -1;
        return 1;
    }

    // int EdTalkMode(CCharacter *, CCameraFollow *, int, int *): the talk's frame: the camera on both, the messages,
    // the answers; 0 when it ends.
    DC_FUNCTION(0x199090, "EdTalkMode__FP10CCharacterP13CCameraFollowiPi", int, EdTalkMode, (Pointer<CCharacter> character2, Pointer<CCameraFollow> cameraFollow, int edCheckViewMode, Pointer<int> out))
    {
        Frame<0x190> frame;
        Pointer<FVector> position(frame + 0x80);
        Pointer<FVector> position2(frame + 0x90);
        Pointer<FVector> xyz(frame + 0xa0);
        Pointer<FVector> xyz2(frame + 0xb0);
        Pointer<FVector> delta(frame + 0xc0);
        Pointer<FVector> ref(frame + 0xd0);
        Pointer<FVector> pos(frame + 0xe0);
        Pointer<FMatrix> rotation(frame + 0xf0);
        Pointer<FMatrix> matrix(frame + 0x130);
        Pointer<FVector> pos2(frame + 0x170);
        Pointer<int> intVector(frame + 0x180);
        World &w = world();
        CGamePad_MenuModeOn(GamePad, 120);
        ReadBG();
        if (cameraFollow)
            CCameraFollow_FollowOff(cameraFollow);
        ClsMes_Step(EditMes1);
        Pointer<CNPCharacter> edTalkChara = w.edTalkChara;
        edTalkChara->shown = 1;
        character2->vtable->getPositionPtr(character2, position);
        character2->vtable->getRotationPtr(character2, xyz);
        edTalkChara->vtable->getPositionPtr(edTalkChara, position2);
        edTalkChara->vtable->getRotationPtr(edTalkChara, xyz2);
        sceVu0SubVector(delta, position2, position);
        Float angle = atan2f(delta->x, delta->z);
        Float angle2 = atan2f(-delta->x, -delta->z);
        xyz->y = AngleInterpolate(xyz->y, angle, 0.1f, 0);
        character2->vtable->setRotationPtr(character2, xyz);
        xyz2->y = AngleInterpolate(xyz2->y, angle2, 0.1f, 0);
        if (!w.edInterior || !edEventInfo().villagerInfo[w.edTalkInfo * 36 + 26])
            edTalkChara->vtable->setRotationPtr(edTalkChara, xyz2);
        sceVu0AddVector(ref, position, position2);
        sceVu0ScaleVector(ref, ref, 0.5f);
        ref->y += 15.0f;
        if (cameraFollow)
        {
            CCameraFollow_FollowOff(cameraFollow);
            CCamera_SetRef(cameraFollow, ref);
        }
        sceVu0UnitMatrix(rotation);
        sceVu0RotMatrixY(rotation, rotation, angle);
        sceVu0ApplyMatrix(pos, rotation, vv_2 + w.edTalkVariant * 16);
        sceVu0AddVector(pos, ref, pos);
        if (cameraFollow)
            CCamera_SetPos(cameraFollow, pos);
        if (cameraFollow)
        {
            CCamera_GetCameraMatrix(cameraFollow, matrix);
            CCamera_GetPos(cameraFollow, pos2);
            MGSetViewMatrix2(matrix, pos2);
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
        if (w.edTalkStep)
        {
            if (w.edTalkStep == 1)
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
                        for (int number = 0; turn(number < 8); number++)
                            EditMes1->numbers[number] = 0;
                        editMes1().number = 0;
                        editMes1().numberSigned = 0;
                        editMes1().numberZero = 1;
                        editMes1().numberNarrow = 0;
                        editMes1().extraW = -1;
                        editMes1().extraH = -1;
                        editMes1().cursorLine = -1;
                        editMes1().cursorY = 0;
                        editMes1().cursorOnly = 0;
                        for (int line = 0; turn(line < 10); line++)
                        {
                            EditMes1->lines[line].x = -1;
                            EditMes1->lines[line].y = -1;
                        }
                        if (cameraFollow)
                            CCameraFollow_FollowOn(cameraFollow);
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
                    w.edTalkPage = g_EdEventInfo->talkMes[w.edTalkWait];
                    if (!edEventInfo().talkSelect && w.edTalkWait == 3)
                    {
                        edNowTalkCharaInfoID = EdNowTalkCharaInfoID();
                        Pointer<SaveGrdNpc> grdNPCData = CSaveData_GetGrdNPCData(w.saveDataPtr, w.mapNo, edNowTalkCharaInfoID);
                        if (grdNPCData)
                            grdNPCData->flags |= 2;
                    }
                    int talkSelect = edEventInfo().talkSelect;
                    if (w.edTalkWait > 0 ? talkSelect == 4 : !w.edTalkWait && talkSelect > 0 && talkSelect != 4)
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
                        for (int number = 0; turn(number < 8); number++)
                            EditMes1->numbers[number] = 0;
                        editMes1().number = 0;
                        editMes1().numberSigned = 0;
                        editMes1().numberZero = 1;
                        editMes1().numberNarrow = 0;
                        editMes1().extraW = -1;
                        editMes1().extraH = -1;
                        editMes1().cursorLine = -1;
                        editMes1().cursorY = 0;
                        editMes1().cursorOnly = 0;
                        for (int line = 0; turn(line < 10); line++)
                        {
                            EditMes1->lines[line].x = -1;
                            EditMes1->lines[line].y = -1;
                        }
                        if (cameraFollow)
                            CCameraFollow_FollowOn(cameraFollow);
                        edTalkChara->motionNo = 0;
                        edTalkChara->motionFlags = 0;
                        edTalkChara->motionOverride = -1.0f;
                        CGamePad_AutoRepeatOff(GamePad);
                        CGamePad_MenuModeOff(GamePad);
                        if (edEventInfo().talkSelect == 4)
                        {
                            EdSetShopNo(g_EdEventInfo->talkMes[w.edTalkWait]);
                            if (w.edTalkWait == 1)
                                return 2;
                            if (w.edTalkWait == 2)
                                return 3;
                            if (w.edTalkWait == 3)
                                return 2;
                            if (w.edTalkWait == 4)
                                return 2;
                        }
                        EdSetShopNo(edEventInfo().talkMes[0]);
                        if (edEventInfo().talkSelect == 1)
                            return 2;
                        if (edEventInfo().talkSelect == 2)
                            return 3;
                        if (edEventInfo().talkSelect != 3)
                            return 1;
                        if (out)
                            *out = edEventInfo().talkMes[0];
                        return 4;
                    }
                }
                else
                    editMes1().textSpeed = 0.0f;
            }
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
                for (int number = 0; turn(number < 8); number++)
                    EditMes1->numbers[number] = 0;
                editMes1().number = 0;
                editMes1().numberSigned = 0;
                editMes1().numberZero = 1;
                editMes1().numberNarrow = 0;
                editMes1().extraW = -1;
                editMes1().extraH = -1;
                editMes1().cursorLine = -1;
                editMes1().cursorY = 0;
                editMes1().cursorOnly = 0;
                for (int line = 0; turn(line < 10); line++)
                {
                    EditMes1->lines[line].x = -1;
                    EditMes1->lines[line].y = -1;
                }
                if (cameraFollow)
                    CCameraFollow_FollowOn(cameraFollow);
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
            if (edCheckViewMode)
            {
                editMes1().tailOn = 0;
                editMes1().anchorMode = 8;
            }
            ClsMes_AutoSetSub(EditMes1, character2, edTalkChara, intVector);
            ClsMes_AutoSet(EditMes1, intVector);
        }
        else
        {
            editMes1().tailOn = 1;
            editMes1().anchorMode = 0;
            ClsMes_AutoSetSub(EditMes1, edTalkChara, character2, intVector);
            ClsMes_AutoSet(EditMes1, intVector);
        }
        if (w.edTalkStep != 1)
        {
            if (!w.edTalkStep && w.edTalkFirst)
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
    DC_FUNCTION(0x199070, "EdNowTalkChara__Fv", Pointer<Float>, EdNowTalkChara, ())
    {
        return world().edTalkChara.as<Float>();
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
        Pointer<IntRect> dest(frame + 0xb0);
        Pointer<IntRect> source(frame + 0xc0);
        int block = 45;
        for (;;)
        {
            if (block >= 50)
            {
                CTextureManager_ReloadTexture(TexManager, GetVif1Packet(), 45);
                CSpriteTable_DrawTable(SpriteTable);
                return;
            }
            loopTurned();
            int flag = 0;
            for (int i = 0; turn(i < 16); i++)
            {
                Pointer<EdSprite> sprite = GetSprite(i);
                if (!sprite)
                    break;
                if (sprite->textured && sprite->shown)
                {
                    dest->h = 0;
                    dest->w = 0;
                    dest->y = 0;
                    dest->x = 0;
                    source->h = 0;
                    source->w = 0;
                    source->y = 0;
                    source->x = 0;
                    *dest = {fptosi(sprite->x), fptosi(sprite->y), sprite->width, sprite->height};
                    *source = {sprite->texU, sprite->texV, sprite->texWidth, sprite->texHeight};
                    if (dest->w < 0)
                        dest->w = source->w;
                    if (dest->h < 0)
                        dest->h = source->h;
                    if (sprite->texture.group == block)
                    {
                        if (!flag)
                        {
                            CTextureManager_ReloadTexture(TexManager, GetVif1Packet(), block);
                            flag = 1;
                        }
                        setbilinear(sprite->bilinear);
                        sprite->x += sprite->stepX;
                        sprite->y += sprite->stepY;
                        if (!sprite->rotated)
                        {
                            int vif1Packet = GetVif1Packet();
                            set2DSprite6(vif1Packet, AddressOf(sprite, texture), dest, source, uint8_t(sprite->red), uint8_t(sprite->green), uint8_t(sprite->blue), uint8_t(sprite->alpha));
                        }
                        else
                        {
                            int vif1Packet = GetVif1Packet();
                            set2DSpriteRot2(vif1Packet, AddressOf(sprite, texture), dest, source, sprite->pivotX, sprite->pivotY, sprite->angle, uint8_t(sprite->red), uint8_t(sprite->green), uint8_t(sprite->blue), uint8_t(sprite->alpha));
                        }
                    }
                }
            }
            block++;
        }
    }

    // void EdEventBackSpriteDraw(): the town editor's event background picture drawn.
    DC_FUNCTION(0x198c70, "EdEventBackSpriteDraw__Fv", void, EdEventBackSpriteDraw, ())
    {
        CTextureManager_ReloadTexture(TexManager, GetVif1Packet(), 46);
        CSpriteTable_DrawTable(SpriteTableBack);
    }

    // GetStackInt(RS_STACKDATA *): it calls fptosi.
    DC_FUNCTION(0x18a350, "GetStackInt__FP12RS_STACKDATA", int, GetStackInt, (Pointer<ScriptStackData> scriptStackData))
    {
        if (scriptStackData->type == 1)
            return fptosi(asFloat(scriptStackData->value));
        return scriptStackData->value;
    }

    // GetStackString(RS_STACKDATA *): a leaf (no calls).
    DC_FUNCTION(0x18a3d0, "GetStackString__FP12RS_STACKDATA", int, GetStackString, (Pointer<ScriptStackData> scriptStackData))
    {
        return scriptStackData->value;
    }

    // SetStack(RS_STACKDATA *, int): a leaf (no calls).
    DC_FUNCTION(0x18a3e0, "SetStack__FP12RS_STACKDATAi", void, SetStack, (Pointer<ScriptStackData> args, int argCount))
    {
        if (args->type != 3)
            return;
        Pointer<ScriptStackData>(args->value)->value = argCount;
    }

    // EdGetEvent(ED_EVENT_POINT *, int, ED_EVENT_PARAM *, float *, float *, float): it calls CheckEventPoint,
    // sceVu0CopyVector, CEditGround::GetPartsObject, GetPosRot, sceVu0SubVector, DistVector, AngleCmp, AngleLimit and
    // others.
    DC_FUNCTION(0x184350, "EdGetEvent__FP14ED_EVENT_POINTiP14ED_EVENT_PARAMPfPff", int, EdGetEvent, (Pointer<EdEventPoint> edEventPoint, int eventPointsNum, Pointer<EdEventParam> edEventParam, Pointer<Float> position, Pointer<Float> angles, Float now))
    {
        Frame<0x140> frame;
        Pointer<FVector> local(frame + 0xa0);
        Pointer<FVector> posRot(frame + 0xb0);
        Pointer<FVector> local2(frame + 0xc0);
        Pointer<FVector> posRot2(frame + 0xd0);
        Pointer<FVector> delta(frame + 0xe0);
        Pointer<FVector> front(frame + 0xf0);
        Pointer<FMatrix> rotation(frame + 0x100);
        World &w = world();
        Pointer<CEditGround> word0C = w.edExchangeInfo.ground;
        Pointer<EdEventPoint> point = edEventPoint;
        Float x = -1.0f;
        int count = 0;
        Float distVector;
        for (; turn(count < eventPointsNum); count++, point++)
        {
            if (CheckEventPoint(point, now))
            {
                sceVu0CopyVector(local, AddressOf(point, point));
                sceVu0CopyVector(local2, AddressOf(point, camera));
                sceVu0CopyVector(posRot, AddressOf(point, turn));
                sceVu0CopyVector(posRot2, AddressOf(point, turn));
                Pointer<CMapObject> object(point->object);
                if (point->partsNo >= 0)
                {
                    Pointer<CMapObject> partsObject(CEditGround_GetPartsObject(word0C, point->partsNo));
                    if (!partsObject)
                        continue;
                    GetPosRot(partsObject, local, posRot);
                    GetPosRot(partsObject, local2, posRot2);
                }
                else
                {
                    if (object)
                        GetPosRot(object, local, posRot);
                    if (object)
                        GetPosRot(object, local2, posRot2);
                }
                if (point->kind == 2)
                {
                    sceVu0SubVector(delta, local, position);
                    delta->y = 0.0f;
                    distVector = DistVector(delta);
                    Float posY = position[1];
                    Float y = local->y;
                    if (y < posY - 1.0f || y > 20.0f + posY)
                        distVector = Float(1000000);
                }
                else
                    distVector = DistVector2(local, position);
                int flag = 0;
                if (distVector < point->size.x)
                {
                    flag = 1;
                    int kind = point->kind;
                    if (kind != 5)
                    {
                        if ((kind == 1 || kind == 4) && AngleCmp(angles[1], posRot->y, 0.8f))
                            flag = 0;
                    }
                    else
                    {
                        Float limited = AngleLimit(angles[1] - 3.14f);
                        if (AngleCmp(limited, posRot->y, 0.8f))
                            flag = 0;
                    }
                }
                if (flag && (x < 0.0f || x > point->size.x))
                {
                    x = point->size.x;
                    edEventParam->kind = point->kind;
                    edEventParam->partsObject = point->partsNo;
                    sceVu0CopyVector(AddressOf(edEventParam, pointPos), local);
                    sceVu0CopyVector(AddressOf(edEventParam, cameraPos), local2);
                    sceVu0CopyVector(AddressOf(edEventParam, turn), posRot);
                    *front = {40.0f, 50.0f, -80.0f, 1.0f};
                    sceVu0UnitMatrix(rotation);
                    sceVu0RotMatrixY(rotation, rotation, posRot->y);
                    sceVu0ApplyMatrix(front, rotation, front);
                    sceVu0AddVector(front, front, local);
                    sceVu0CopyVector(AddressOf(edEventParam, front), front);
                    edEventParam->point = point;
                }
            }
        }
        if (x <= 0.0f)
            return 0;
        return 1;
    }

    // ClearObjAnime(int): it calls GetObjAnime.
    DC_FUNCTION(0x18a230, "ClearObjAnime__Fi", void, ClearObjAnime, (int animeNo))
    {
        if (animeNo >= 0)
        {
            Pointer<ObjAnimeSeq> objAnime = GetObjAnime(animeNo);
            if (!objAnime)
                return;
            objAnime->type = -1;
            return;
        }
        for (int i = 0; turn(i < 16); i++)
            obj_anime[i].type = -1;
    }

    // SetWorkFlag(int, int): a leaf (no calls).
    DC_FUNCTION(0x18a2d0, "SetWorkFlag__Fii", int, SetWorkFlag, (int flagNo, int value))
    {
        if (flagNo < 0 || flagNo >= 32)
            return 0;
        work_flag[flagNo] = value;
        return 1;
    }

    // GetWorkFlag(int): a leaf (no calls).
    DC_FUNCTION(0x18a310, "GetWorkFlag__Fi", int, GetWorkFlag, (int flagNo))
    {
        if (flagNo >= 0 && flagNo < 32)
            return work_flag[flagNo];
        return 0;
    }

    // GetStackFloat(RS_STACKDATA *): a leaf (no calls).
    DC_FUNCTION(0x18a3a0, "GetStackFloat__FP12RS_STACKDATA", Float, GetStackFloat, (Pointer<ScriptStackData> scriptStackData))
    {
        if (!scriptStackData->type)
            return Float(scriptStackData->value);
        return asFloat(scriptStackData->value);
    }

    // SetStack(RS_STACKDATA *, float): a leaf (no calls).
    DC_FUNCTION(0x18a400, "SetStack__FP12RS_STACKDATAf", void, SetStack2, (Pointer<ScriptStackData> scriptStackData, Float value))
    {
        if (scriptStackData->type != 3)
            return;
        Pointer<ScriptStackData>(scriptStackData->value)->value = value.bits;
    }

    // PrintMemory(): a leaf (no calls).
    DC_FUNCTION(0x18a420, "PrintMemory__Fv", void, PrintMemory, ())
    {
    }

    // GetObjHandle(int): a leaf (no calls).
    DC_FUNCTION(0x18a430, "GetObjHandle__Fi", int, GetObjHandle, (int handleNo))
    {
        if (handleNo >= 0 && handleNo < 32)
            return (ObjHandle + handleNo).address;
        return 0;
    }

    // SetObjHandle(int, CMapParts *, char *): it calls GetObjHandle, memset, CMapObject::GetCollisionFrame,
    // CFrame::SetPosition, CFrame::SetRotation, CFrame::SearchFrame.
    DC_FUNCTION(0x18a470, "SetObjHandle__FiP9CMapPartsPc", int, SetObjHandle2, (int handleNo, Pointer<CMapParts> mapParts, Pointer<char> frameName))
    {
        Pointer<ObjectHandle> objHandle(GetObjHandle(handleNo));
        if (!objHandle)
            return 0;
        if (!mapParts)
            return 0;
        if (!frameName)
            return 0;
        memset(objHandle, 0, 56);
        objHandle->frames[0] = mapParts->frames[0];
        objHandle->frames[1] = mapParts->frames[1];
        objHandle->frames[2] = mapParts->frames[2];
        objHandle->frames[3] = mapParts->frames[3];
        objHandle->frames[4] = CMapObject_GetCollisionFrame(mapParts);
        objHandle->frames[5] = mapParts->extraModelA.as<CFrame>();
        objHandle->frames[6] = mapParts->extraModelB.as<CFrame>();
        Pointer<CFrame> collisionFrame;
        if (!mapParts->collisionFrame2)
            collisionFrame = nullptr;
        else
        {
            CFrame_SetPosition2(mapParts->collisionFrame2, mapParts->positionX, mapParts->positionY, mapParts->positionZ);
            CFrame_SetRotation(mapParts->collisionFrame2, mapParts->rotationX, mapParts->rotationY, mapParts->rotationZ);
            collisionFrame = mapParts->collisionFrame2;
        }
        objHandle->frames[7] = collisionFrame;
        objHandle->frames[8] = mapParts->subFrame;
        for (int frame = 9; turn(frame < 12); frame++)
            objHandle->frames[frame] = nullptr;
        if (*frameName)
        {
            for (int frame = 0; turn(frame < 12); frame++)
            {
                if (objHandle->frames[frame])
                    objHandle->frames[frame] = CFrame_SearchFrame(objHandle->frames[frame], frameName);
            }
            objHandle->mapParts = nullptr;
        }
        else
            objHandle->mapParts = mapParts;
        return 1;
    }

    // SetObjHandle(int, CCharacter *, char *): it calls GetObjHandle, memset, CFrame::SearchFrame.
    DC_FUNCTION(0x18a640, "SetObjHandle__FiP10CCharacterPc", int, SetObjHandle3, (int handleNo, Pointer<CCharacter> character2, Pointer<char> frameName))
    {
        Pointer<ObjectHandle> objHandle(GetObjHandle(handleNo));
        if (!objHandle)
            return 0;
        if (!character2)
            return 0;
        if (!frameName)
            return 0;
        memset(objHandle, 0, 56);
        objHandle->frames[0] = character2->rootFrame;
        objHandle->frames[1] = character2->partFrame;
        for (int frame = 2; turn(frame < 12); frame++)
            objHandle->frames[frame] = nullptr;
        if (*frameName)
        {
            for (int frame = 0; turn(frame < 12); frame++)
            {
                if (objHandle->frames[frame])
                    objHandle->frames[frame] = CFrame_SearchFrame(objHandle->frames[frame], frameName);
            }
            objHandle->mapParts = nullptr;
        }
        else
            objHandle->character = character2;
        return 1;
    }

    // SetObjHandle(int, CFrame *): it calls GetObjHandle, memset.
    DC_FUNCTION(0x18a780, "SetObjHandle__FiP6CFrame", int, SetObjHandle, (int handleNo, Pointer<CFrame> frames))
    {
        Pointer<ObjectHandle> objHandle(GetObjHandle(handleNo));
        if (!frames)
            return 0;
        memset(objHandle, 0, 56);
        objHandle->frames[0] = frames;
        return 1;
    }

    // obj_draw(OBJ_HANDLE *, int): a leaf (no calls).
    DC_FUNCTION(0x18a7f0, "obj_draw__FP10OBJ_HANDLEi", void, obj_draw, (Pointer<ObjectHandle> objectHandle, int shown))
    {
        if (!objectHandle)
            return;
        int drawFlags = 2;
        int collisionFlags = 4;
        if (shown)
        {
            drawFlags = 1;
            collisionFlags = 1;
        }
        if (objectHandle->mapParts)
        {
            objectHandle->mapParts->shown = shown;
            return;
        }
        for (int frame = 0; turn(frame < 12); frame++)
        {
            if (objectHandle->frames[frame])
            {
                objectHandle->frames[frame]->attr.drawFlags = drawFlags;
                objectHandle->frames[frame]->collisionFlags = Pointer<CFrame>(collisionFlags);
            }
        }
    }

    // set_obj_pos(OBJ_HANDLE *, float *): it calls CFrame::SetPosition.
    DC_FUNCTION(0x18a870, "set_obj_pos__FP10OBJ_HANDLEPf", void, set_obj_pos, (Pointer<ObjectHandle> objectHandle, Pointer<Float> position))
    {
        Pointer<CMapParts> mapParts = objectHandle->mapParts;
        if (mapParts)
        {
            mapParts->vtable->setPositionPtr(mapParts, position);
            return;
        }
        Pointer<CCharacter> character = objectHandle->character;
        if (character)
        {
            character->vtable->setPositionPtr(character, position);
            return;
        }
        for (int frame = 0; turn(frame < 12); frame++)
        {
            if (objectHandle->frames[frame])
                CFrame_SetPosition(objectHandle->frames[frame], position);
        }
    }

    // get_obj_pos(OBJ_HANDLE *, float *): it calls CMapParts::GetPosition, sceVu0CopyVector.
    DC_FUNCTION(0x18a930, "get_obj_pos__FP10OBJ_HANDLEPf", void, get_obj_pos, (Pointer<ObjectHandle> objectHandle, Pointer<Float> out))
    {
        if (objectHandle->mapParts)
        {
            CMapParts_GetPosition(objectHandle->mapParts, out);
            return;
        }
        Pointer<CCharacter> character = objectHandle->character;
        if (character)
        {
            character->vtable->getPositionPtr(character, out);
            return;
        }
        for (int frame = 0; turn(frame < 12); frame++)
        {
            if (objectHandle->frames[frame])
            {
                sceVu0CopyVector(out, AddressOf(objectHandle->frames[frame], position));
                return;
            }
        }
    }

    // get_obj_world_pos(OBJ_HANDLE *, float *): it calls CMapParts::GetPosition, CFrame::GetWorldPosition.
    DC_FUNCTION(0x18a9e0, "get_obj_world_pos__FP10OBJ_HANDLEPf", void, get_obj_world_pos, (Pointer<ObjectHandle> objectHandle, Pointer<Float> out))
    {
        Frame<0x20> frame;
        Pointer<FVector> local(frame + 0x10);
        if (objectHandle->mapParts)
        {
            CMapParts_GetPosition(objectHandle->mapParts, out);
            return;
        }
        Pointer<CCharacter> character = objectHandle->character;
        if (character)
        {
            character->vtable->getPositionPtr(character, out);
            return;
        }
        copyBytes(local, 2530000, 16);
        for (int frame2 = 0; turn(frame2 < 12); frame2++)
        {
            if (objectHandle->frames[frame2])
            {
                CFrame_GetWorldPosition(objectHandle->frames[frame2], out, local);
                return;
            }
        }
    }

    // set_obj_rot(OBJ_HANDLE *, float *): it calls CFrame::SetRotType, CFrame::SetRotation.
    DC_FUNCTION(0x18aaa0, "set_obj_rot__FP10OBJ_HANDLEPf", void, set_obj_rot, (Pointer<ObjectHandle> objectHandle, Pointer<FVector> vector))
    {
        Pointer<CMapParts> mapParts = objectHandle->mapParts;
        if (mapParts)
        {
            mapParts->vtable->setRotationXyz(mapParts, vector->x, vector->y, vector->z);
            return;
        }
        Pointer<CCharacter> character = objectHandle->character;
        if (character)
        {
            character->vtable->setRotationXyz(character, vector->x, vector->y, vector->z);
            return;
        }
        for (int frame = 0; turn(frame < 12); frame++)
        {
            if (objectHandle->frames[frame])
            {
                CFrame_SetRotType(objectHandle->frames[frame], 2);
                CFrame_SetRotation(objectHandle->frames[frame], vector->x, vector->y, vector->z);
            }
        }
    }

    // get_obj_rot(OBJ_HANDLE *, float *): it calls CFrame::GetRotation.
    DC_FUNCTION(0x18aba0, "get_obj_rot__FP10OBJ_HANDLEPf", void, get_obj_rot, (Pointer<ObjectHandle> objectHandle, Pointer<Float> xyz))
    {
        Pointer<CMapParts> mapParts = objectHandle->mapParts;
        if (mapParts)
        {
            mapParts->vtable->getRotationPtr(mapParts, xyz);
            return;
        }
        Pointer<CCharacter> character = objectHandle->character;
        if (character)
        {
            character->vtable->getRotationPtr(character, xyz);
            return;
        }
        for (int frame = 0; turn(frame < 12); frame++)
        {
            if (objectHandle->frames[frame])
            {
                CFrame_GetRotation(objectHandle->frames[frame], xyz);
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
        edEventInfo().wind.w = -1.0f;
        CFrame_DeleteReference(edEventInfo().player->rootFrame);
        if (!edEventInfo().player->partFrame)
            return;
        CFrame_DeleteReference(edEventInfo().player->partFrame);
    }
}
