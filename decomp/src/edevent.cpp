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

        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
        constexpr uint32_t kCopyVector = 0x121830, kGetPosRot = 0x1838f0;
        // The town menu's kind asked for (0x2A2A18, the script's), its records waiting for the item and the number
        // (0x2A2A20, 0x2A2A24), the camera's script targets (0x2A2A38..0x2A2A44): guest, the script's too.
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &local(const Call &call, uint32_t off) { return word(call, call.sp() + off); }
    }

    // int EdEventPointCpPoly(float *pos, ED_EVENT_POINT *points, int count, CCPoly *poly, float range): the
    // character made the first time (its CObject, vtable 0x2A12B0, texture anime, its arrays, then its own
    // virtual +0xC4); its size 3. For each point of kind 2 in range (0x183A60): its position and turn, moved with its
    // map object when it has one (0x1A1880 on the map's parts list, else its own), the character put there and the
    // polygon under it picked up. The number picked up.
    DC_FUNCTION(0x184a50, "EdEventPointCpPoly__FPfP14ED_EVENT_POINTiP6CCPolyf", int, EdEventPointCpPoly, (int pos, int points, int count, int poly, Float range))
    {
        Frame<0xb0> frame;
        World &w = world();
        int i, word0C, i2, i3, n, n2, partsObject;
        i = points;
        word0C = w.edExchangeInfo.word0C;
        if (!w.edEventPolyMade)
        {
            CObject_construct2(kChara, 1.0f);
            *Pointer<uint32_t>(0x1d3b9f0) = 0x2a12b0;
            CTextureAnime_construct2(0x1d3ba2c, 0, 0);
            game_construct_array(0x1d3bd70, 0x143610, 0, 128, 8);
            game_construct_array(0x1d3c170, 0x143610, 0, 128, 8);
            game_construct_array(0x1d3c650, 0x156b60, 0, 48, 2);
            callAt<void>(*Pointer<uint32_t>(*Pointer<uint32_t>(0x1d3b9f0) + 196), kChara);
            w.edEventPolyMade = 1;
        }
        *Pointer<uint32_t>(0x1d3ba00) = 0x40400000;
        i2 = 0;
        i3 = 0;
        for (;;)
        {
            if (i3 >= count)
                return i2;
            loopTurned();
            if (*Pointer<uint32_t>(i + 16) == 2 && CheckEventPoint(i, range))
            {
                sceVu0CopyVector(frame + 0x90, i + 80);
                sceVu0CopyVector(frame + 0xa0, i + 112);
                n = *Pointer<uint32_t>(i + 20);
                n2 = *Pointer<uint32_t>(i + 12);
                if (n2 >= 0)
                {
                    partsObject = CEditGround_GetPartsObject(word0C, n2);
                    if (!partsObject)
                        goto L1;
                    GetPosRot(partsObject, frame + 0x90, frame + 0xa0);
                }
                else if (n)
                    GetPosRot(n, frame + 0x90, frame + 0xa0);
                CCharacter_SetPosition(kChara, frame + 0x90);
                i2 += CCharacter_PickUpPoly(kChara, pos, poly);
            }
        L1:
            i3++;
            i += 144;
        }
    }
    // void EdEventPointDraw(ED_EVENT_POINT *points, int count, float range): nothing while edMapFlag[0] is set. The
    // marker's turn steps by gp - 0x7D6C (0.05), less 2 pi past pi; the twinkle's size, past 1, goes back to 0 with a
    // wait of 10 to 29 frames (rand % 20 + 10), and once the wait is spent grows by gp - 0x7D70 (0.3) a frame; the wait
    // counts down. Each point (0x90 apart) in range (CheckEventPoint) of kind 2, or of kind 3 with a count
    // (+ 0x20), is placed at its position and turn (+ 0x50, + 0x70), moved with its map object (+ 0x14, or the map's
    // part + 0xC from 0x1D19BBC's ground when that is not negative). Kind 2: the marker model (0x1D19BC0) put there,
    // turned to the point's yaw and drawn. Kind 3: the sprite (0x1D19BC4) put there, 2 x the size wide and the size
    // high, its + 4 up by 1, and drawn.
    DC_FUNCTION(0x184750, "EdEventPointDraw__FP14ED_EVENT_POINTif", void, EdEventPointDraw, (int points, int count, Float range))
    {
        Frame<0xa0> frame;
        World &w = world();
        int word0C, word10, word14, i, kind, object, partsNo, partsObject;
        Pointer<EdEventPoint> edEventPoint;
        Float f;
        if (w.edMapFlag[0])
            return;
        word0C = w.edExchangeInfo.word0C;
        word10 = w.edExchangeInfo.word10;
        word14 = w.edExchangeInfo.word14;
        edEventPoint = Pointer<EdEventPoint>(points);
        if (!w.edEventSpinStarted)
        {
            w.edEventSpin = 0;
            w.edEventSpinStarted = 1;
        }
        f = asFloat(w.edEventSpin) + asFloat(*Pointer<uint32_t>(0x2a1a84));
        w.edEventSpin = f.bits;
        if (f > asFloat(*Pointer<uint32_t>(0x2a1918)))
            w.edEventSpin = (asFloat(w.edEventSpin) - asFloat(*Pointer<uint32_t>(0x2a1b18))).bits;
        if (!w.edEventTwinkleStarted)
        {
            w.edEventTwinkle = 0;
            w.edEventTwinkleStarted = 1;
        }
        if (!w.edEventWaitStarted)
        {
            w.edEventWait = 0;
            w.edEventWaitStarted = 1;
        }
        if (asFloat(w.edEventTwinkle) > 1.0f)
        {
            w.edEventTwinkle = 0;
            w.edEventWait = rand() % 20 + 10;
        }
        if (int(w.edEventWait) < 0)
        {
            w.edEventTwinkle = (asFloat(w.edEventTwinkle) + asFloat(*Pointer<uint32_t>(0x2a1a80))).bits;
            w.edEventWait = 0;
        }
        w.edEventWait--;
        i = 0;
        for (;;)
        {
            if (i >= count)
                return;
            loopTurned();
            if (CheckEventPoint(edEventPoint, range))
            {
                kind = edEventPoint->kind;
                if (kind == 3)
                {
                    if (int(edEventPoint->value20) <= 0)
                        goto L1;
                }
                else if (kind != 2)
                    goto L1;
                sceVu0CopyVector(frame + 0x80, edEventPoint.address + 80);
                sceVu0CopyVector(frame + 0x90, edEventPoint.address + 112);
                object = edEventPoint->object;
                partsNo = edEventPoint->partsNo;
                if (partsNo < 0)
                {
                    if (object)
                        GetPosRot(object, frame + 0x80, frame + 0x90);
                }
                else
                {
                    partsObject = CEditGround_GetPartsObject(word0C, partsNo);
                    if (!partsObject)
                        goto L1;
                    GetPosRot(partsObject, frame + 0x80, frame + 0x90);
                }
                if (edEventPoint->kind == 2 && word10)
                {
                    CFrame_SetPosition(word10, frame + 0x80);
                    CFrame_SetRotation(word10, 0.0f, asFloat(Member(FVector, y, frame + 0x94)), 0.0f);
                    MGDraw(word10);
                }
                if (edEventPoint->kind == 3)
                {
                    sceVu0CopyVector(word14, frame + 0x80);
                    *Pointer<uint32_t>(word14 + 16) = (2.0f * asFloat(w.edEventTwinkle)).bits;
                    *Pointer<uint32_t>(word14 + 20) = w.edEventTwinkle;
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
    DC_FUNCTION(0x17cbf0, "EdDrawSysCursor__FP14ED_EVENT_POINTi", void, EdDrawSysCursor, (int points, int count))
    {
        Frame<0xa0> frame;
        World &w = world();
        if (*Pointer<uint32_t>(0x2a2734))
            return;
        if (!w.edCursorBobStarted)
        {
            w.edCursorBob = Float(2.5f).bits;
            w.edCursorBobStarted = 1;
        }
        Float f = asFloat(w.edCursorBob) - asFloat(*Pointer<uint32_t>(0x2a1870));
        w.edCursorBob = f.bits;
        if (f < 0.0f)
            w.edCursorBob = Float(2.5f).bits;
        SetMonsterNameDrawFlag(0);
        for (int i = 0; turn(i < 10 && w.drawNpcCursor); i++)
        {
            int n = 0;
            int n2 = i * 33;
            int n3 = n2 * 160;
            if (Member(CNPCharacter, on, uint32_t(n3 + 0x1d26ffc)) && Member(CNPCharacter, homeReady, uint32_t(n3 + 0x1d27000)))
                n = 1;
            if (n & 255)
            {
                int n4 = n3 + 0x1d25b90;
                sceVu0CopyVector(frame + 0x70, n4 + 16);
                int n5 = frame + 0x74;
                Member(FVector, y, uint32_t(n5)) = (asFloat(Member(FVector, y, uint32_t(n5))) + (2.0f + asFloat(Member(CNPCharacter, shopTalkScale, uint32_t(n3 + 0x1d25c44))))).bits;
                if (!w.edInterior && !CNPCharacter_CheckDraw(n4) && !Member(CNPCharacter, word1468, uint32_t(n3 + 0x1d26ff8)))
                {
                    if (w.mapNo != 3 || Member(CNPCharacter, talkInfo, uint32_t(n3 + 0x1d26fd4)) != 8)
                    {
                        Member(FVector, y, uint32_t(n5)) = (asFloat(Member(FVector, y, uint32_t(n5))) + asFloat(w.edCursorBob)).bits;
                        CFrame_SetPosition(w.edArrowModel, frame + 0x70);
                        CFrame_SetRotation(w.edArrowModel, 0.0f, 0.0f, 0.0f);
                        MGDraw(w.edArrowModel);
                    }
                }
                else if (CNPCharacter_CheckDraw(n4) && Member(CNPCharacter, word1468, uint32_t(n3 + 0x1d26ff8)) && !EdCheckViewMode())
                {
                    CFrame_SetPosition(w.edNameMarkModel, frame + 0x70);
                    MGDraw(w.edNameMarkModel);
                    *Pointer<uint32_t>(frame + 0x7c) = 0x3f800000;
                    if (MGRotTransPers2D(frame + 0x80, frame + 0x70, 0))
                    {
                        int mapNo = w.mapNo;
                        int n6 = mapNo * 5;
                        MonsterNameMake(n6 * 20 - 2000 + Member(CNPCharacter, talkInfo, uint32_t(n3 + 0x1d26fd4)));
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
                Pointer<CMainChara> edChara(w.edChara);
                callAt<void>(Pointer<CCharacterVtbl>(edChara->chara.vtable)->getPositionPtr, int(edChara.address), int(frame + 0x90));
                if (!w.edCursorSpinStarted)
                {
                    w.edCursorSpin = 0;
                    w.edCursorSpinStarted = 1;
                }
                Float f2 = 0.5f * sinf(asFloat(w.edCursorSpin));
                *Pointer<uint32_t>(frame + 0x94) = (asFloat(*Pointer<uint32_t>(frame + 0x94)) + (3.0f + asFloat(Pointer<CMainChara>(w.edChara)->chara.shopTalkScale) + f2)).bits;
                Float f3 = asFloat(w.edCursorSpin) + asFloat(*Pointer<uint32_t>(0x2a1870));
                w.edCursorSpin = f3.bits;
                if (f3 > asFloat(*Pointer<uint32_t>(0x2a1918)))
                    w.edCursorSpin = (asFloat(w.edCursorSpin) - asFloat(*Pointer<uint32_t>(0x2a1b18))).bits;
                CFrame_SetPosition(w.edPointCursorModel, frame + 0x90);
                Pointer<CFrame>(w.edPointCursorModel)->attr.billboard = 2;
                MGDraw(w.edPointCursorModel);
            }
            edEventInfo().exclamationMark = 0;
        }
        EdEventPointDraw(points, count, asFloat(w.editNowTime));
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
    DC_FUNCTION(0x197ad0, "EdEventMode__FP13CCameraFollowi", int, EdEventMode, (int camera, int a1))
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
                n = (edEventDebugChara << 2) + 0x1d3d244;
            CCamera_GetPos(camera, frame + 0x60);
            CCamera_GetRef(camera, frame + 0x70);
            int edEventDebugMode = w.edEventDebugMode;
            if (edEventDebugMode != 2)
            {
                if (edEventDebugMode == 1)
                {
                    CCameraFollow_FollowOff(camera);
                    EdDMoveCameraRef(frame + 0x60, frame + 0x70);
                    CCamera_SetPos(camera, frame + 0x60);
                    CCamera_SetRef(camera, frame + 0x70);
                }
                else if (!edEventDebugMode)
                {
                    CCameraFollow_FollowOff(camera);
                    EdDMoveCamera(frame + 0x60, frame + 0x70);
                    CCamera_SetPos(camera, frame + 0x60);
                    CCamera_SetRef(camera, frame + 0x70);
                }
            }
            else
            {
                if (CGamePad_Down(0x1cbc540, 8192))
                {
                    w.edEventDebugChara++;
                    if (int(w.edEventDebugChara) >= int(edEventInfo().villagerCount))
                        w.edEventDebugChara = -1;
                }
                if (CGamePad_Down(0x1cbc540, 32768))
                {
                    w.edEventDebugChara--;
                    if (int(w.edEventDebugChara) < -1)
                        w.edEventDebugChara = edEventInfo().villagerCount - 1;
                }
                int edEventDebugChara2 = w.edEventDebugChara;
                if (edEventDebugChara2 == -1)
                    EdDMoveChara(edEventInfo().player, camera);
                else
                {
                    int n2 = edEventDebugChara2 * 33;
                    EdDMoveChara(edEventInfo().villagers + n2 * 160, camera);
                }
                if (CGamePad_Down(0x1cbc540, 64))
                    *Pointer<uint32_t>(n) = !*Pointer<uint32_t>(n);
            }
            EdDPrint(*Pointer<uint32_t>((w.edEventDebugMode << 2) + 0x26a5e8));
            Pointer<CCharacter> player(edEventInfo().player);
            int edEventDebugChara3 = w.edEventDebugChara;
            if (edEventDebugChara3 >= 0)
            {
                int n3 = edEventDebugChara3 * 33;
                player = Pointer<CCharacter>(edEventInfo().villagers + n3 * 160);
            }
            callAt<void>(Pointer<CCharacterVtbl>(player->vtable)->getPositionPtr, int(player.address), int(frame + 0x100));
            callAt<void>(Pointer<CCharacterVtbl>(player->vtable)->getRotationPtr, int(player.address), int(frame + 0x110));
            int n4 = frame + 0x100;
            GetLocalPos(n4, n4);
            int n5 = frame + 0x110;
            GetLocalRot(n5, n5);
            sprintf(int(frame + 0x80), int(0x29b1a0), int(w.edEventDebugChara), int(*Pointer<uint32_t>(n)));
            EdDPrint(frame + 0x80);
            EdDPrintVector(0x29b1c0, frame + 0x100);
            EdDPrintVector(0x29b1c8, frame + 0x110);
            int fptodp2 = fptodp(asFloat(player->ambientAddR));
            int fptodp3 = fptodp(asFloat(player->ambientAddG));
            int fptodp4 = fptodp(asFloat(player->ambientAddB));
            sprintf(int(frame + 0x80), int(0x29b1d0), fptodp2, fptodp3, fptodp4, int(fptodp(asFloat(player->ambientAlpha))));
            EdDPrint(frame + 0x80);
            EdDPrint(0x29b1f0);
            int n6 = frame + 0x60;
            GetLocalPos(n6, n6);
            int n7 = frame + 0x70;
            GetLocalPos(n7, n7);
            EdDPrintVector(0x29b1c0, frame + 0x60);
            EdDPrintVector(0x29b1f8, frame + 0x70);
            Float angle = CCameraFollow_GetAngle(camera);
            *Pointer<uint32_t>(frame + 0x118) = 0;
            *Pointer<uint32_t>(frame + 0x110) = 0;
            int n8 = frame + 0x114;
            *Pointer<uint32_t>(n8) = angle.bits;
            int n9 = frame + 0x110;
            GetLocalRot(n9, n9);
            sprintf(int(frame + 0x80), int(0x29b200), int(fptodp(asFloat(*Pointer<uint32_t>(n8)))));
            EdDPrint(frame + 0x80);
            int n10 = frame + 0x64;
            int n11 = frame + 0x74;
            sprintf(int(frame + 0x80), int(0x29b210), int(fptodp(asFloat(*Pointer<uint32_t>(n10)) - asFloat(*Pointer<uint32_t>(n11)))));
            EdDPrint(frame + 0x80);
            *Pointer<uint32_t>(n10) = 0;
            *Pointer<uint32_t>(n11) = 0;
            sprintf(int(frame + 0x80), int(0x29b230), int(fptodp(DistVector2(frame + 0x60, frame + 0x70))));
            EdDPrint(frame + 0x80);
            sprintf(int(frame + 0x80), int(0x29b250), int(fptodp(MGGetProjection())));
            EdDPrint(frame + 0x80);
            EdDCheck();
            if (CGamePad_Down(0x1cbc540, 256))
                EdOutPutFile();
            if (CGamePad_Down(0x1cbc540, 4096))
                w.edEventDebugMode--;
            if (CGamePad_Down(0x1cbc540, 16384))
                w.edEventDebugMode++;
            if (int(w.edEventDebugMode) < 0)
                w.edEventDebugMode = 2;
            if (int(w.edEventDebugMode) >= 3)
                w.edEventDebugMode = 0;
            Float projection = asFloat(edEventInfo().projection);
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
            *Pointer<uint32_t>(0x2a2380) = 1;
            if (CGamePad_Down2(0x1cbc540, 64) && !w.edScriptMenu)
            {
                SndBgmRePlay();
                BreakReadBG();
                EdEventSkip();
                EdEventPause();
            }
            Float projection2 = asFloat(edEventInfo().projection);
            if (projection2 > 0.0f)
                MGSetProjection(projection2);
            Float backR2 = asFloat(edEventInfo().backR);
            Float backG2 = asFloat(edEventInfo().backG);
            Float backB2 = asFloat(edEventInfo().backB);
            if (edEventInfo().drawBack && backR2 >= 0.0f)
                MGSetBGColor2(backR2, backG2, backB2, 128.0f);
            if (CGamePad_Down(0x1cbc540, 32))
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
            *Pointer<uint32_t>(0x2a2380) = 1;
        }
        else
        {
            w.charaStepHold = 0;
            w.texAnimeStopped = 0;
            ObjAnimeAllStart();
            *Pointer<uint32_t>(0x2a2380) = 0;
        }
        ReadBG();
        edEventInfo().camera = camera;
        if (edEventInfo().word04)
            SetWorldCoord(0x1d3d1e0, 0x1d3d1f0);
        for (int i = 0; turn(i < 8); i++)
        {
            int mesWin = Element(EdEventInfo, mesWin, uint32_t((i << 2) + 0x1d3d3d0));
            if (mesWin)
                ClsMes_Step(mesWin);
        }
        if (sceneData().rootFrame)
        {
            Float motionOverride = asFloat(sceneData().motionOverride);
            sceneData().motionNo = 0;
            sceneData().motionFlags = 0;
            sceneData().motionOverride = Float(-1.0f).bits;
            sceneData().motionOverride = motionOverride.bits;
            CCharacter_Step(0x1d48fb0);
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
                    int texture2 = CTextureManager_GetTexture2(0x1c75870, 0x29b268, -1);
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
                    int edScriptMenu2 = w.edScriptMenu;
                    if (edScriptMenu2 != 7)
                    {
                        if (edScriptMenu2 != 6 && (edScriptMenu2 == 9 || edScriptMenu2 == 5))
                        {
                            int edGetUseItem = EdGetUseItem();
                            Pointer<ScriptStackData> edUseItemRecord(w.edUseItemRecord);
                            if (edUseItemRecord)
                                edUseItemRecord->value = edGetUseItem;
                            w.edUseItemRecord = 0;
                        }
                    }
                    else
                    {
                        Pointer<ScriptStackData> edWorldMapResult(w.edWorldMapResult);
                        if (edWorldMapResult)
                            edWorldMapResult->value = w.mapEscape + 1;
                        w.edWorldMapResult = 0;
                    }
                    w.edScriptMenu = 0;
                    EdDrawOnAll();
                    EdExitMenu();
                }
            }
        }
        for (int i2 = 0; turn(i2 < 10); i2++)
            CActionSeq_Play(i2 * 208 + 0x1d41150);
        for (int i3 = 0; turn(i3 < 16); i3++)
            ObjAnimePlay(i3 * 144 + 0x1d3e5a0);
        int result = edEventInfo().result;
        if (result > 0)
        {
            EdEventFinish();
            CGamePad_AutoRepeatOff(0x1cbc540);
            CGamePad_MenuModeOff(0x1cbc540);
        }
        Float projection3 = asFloat(edEventInfo().projection);
        if (projection3 > 0.0f)
            MGSetProjection(projection3);
        Float backR3 = asFloat(edEventInfo().backR);
        Float backG3 = asFloat(edEventInfo().backG);
        Float backB3 = asFloat(edEventInfo().backB);
        if (edEventInfo().drawBack && backR3 >= 0.0f)
            MGSetBGColor2(backR3, backG3, backB3, 128.0f);
        if (camera)
        {
            Pointer<CCharacter> edFollowChara(w.edFollowChara);
            if (edFollowChara)
            {
                callAt<void>(Pointer<CCharacterVtbl>(edFollowChara->vtable)->getPositionPtr, int(edFollowChara.address), int(frame + 0x120));
                CCameraFollow_SetFollow(camera, asFloat(*Pointer<uint32_t>(frame + 0x120)), asFloat(*Pointer<uint32_t>(frame + 0x124)) + asFloat(*Pointer<uint32_t>(0x2a1b1c)) * asFloat(*Pointer<uint32_t>(w.edFollowChara + 180)), asFloat(*Pointer<uint32_t>(frame + 0x128)));
            }
            Pointer<CCharacter> edCamRefChara(w.edCamRefChara);
            if (edCamRefChara)
            {
                int n12 = frame + 0x130;
                *Pointer<Quad>(n12) = *Pointer<Quad>(0x26a600);
                callAt<void>(Pointer<CCharacterVtbl>(edCamRefChara->vtable)->getPositionPtr, int(edCamRefChara.address), n12);
                int n13 = frame + 0x130;
                sceVu0AddVector(n13, n13, 0x1d3ef80);
                CCamera_SetRef2(camera, asFloat(*Pointer<uint32_t>(frame + 0x130)), asFloat(*Pointer<uint32_t>(frame + 0x134)) + asFloat(*Pointer<uint32_t>(0x2a1b1c)) * asFloat(*Pointer<uint32_t>(w.edCamRefChara + 180)), asFloat(*Pointer<uint32_t>(frame + 0x138)));
            }
            int edCamRefObject = w.edCamRefObject;
            if (edCamRefObject)
            {
                get_obj_world_pos(edCamRefObject, frame + 0x140);
                int n14 = frame + 0x140;
                sceVu0AddVector(n14, n14, 0x1d3ef80);
                CCamera_SetRef2(camera, asFloat(*Pointer<uint32_t>(frame + 0x140)), asFloat(*Pointer<uint32_t>(frame + 0x144)), asFloat(*Pointer<uint32_t>(frame + 0x148)));
            }
            int edCamPosObject = w.edCamPosObject;
            if (edCamPosObject)
            {
                get_obj_world_pos(edCamPosObject, frame + 0x150);
                CCamera_SetPos(camera, frame + 0x150);
            }
        }
        if (!result && edEventScript().finished)
        {
            EdEventFinish();
            CGamePad_AutoRepeatOff(0x1cbc540);
            CGamePad_MenuModeOff(0x1cbc540);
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
        if (int(a0->talkInfo) < 0)
            return 0;
        w.edTalkChara = a0.address;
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
        edEventInfo().talkNpc = int(a0.address - 0x1d25b90) / 5280;
        edEventInfo().talkSelect = -1;
        return 1;
    }

    // int EdTalkMode(CCharacter *, CCameraFollow *, int, int *): the talk's frame: the camera on both, the messages,
    // the answers; 0 when it ends.
    DC_FUNCTION(0x199090, "EdTalkMode__FP10CCharacterP13CCameraFollowiPi", int, EdTalkMode, (Pointer<CCharacter> a0, int a1, int a2, int a3))
    {
        Frame<0x190> frame;
        World &w = world();
        Pointer<CNPCharacter> edTalkChara;
        int n, n2, n3, edTalkInfo, n4, n5, n6, i, edNowTalkCharaInfoID, edTalkStep;
        int i2, i3, i4, n7, edTalkWait, edNowTalkCharaInfoID2, edTalkWait2, talkSelect, i5, i6;
        int i7, n8, edTalkWait3, talkSelect2, i8, i9, i10, n9, edTalkStep2;
        Float atan2f2, atan2f3, f, f2, f3, f4;
        Pointer<SaveGrdNpc> grdNPCData;
        CGamePad_MenuModeOn(0x1cbc540, 120);
        ReadBG();
        if (a1)
            CCameraFollow_FollowOff(a1);
        ClsMes_Step(0x1d1b550);
        edTalkChara = Pointer<CNPCharacter>(w.edTalkChara);
        edTalkChara->shown = 1;
        callAt<void>(Pointer<CCharacterVtbl>(a0->vtable)->getPositionPtr, int(a0.address), int(frame + 0x80));
        callAt<void>(Pointer<CCharacterVtbl>(a0->vtable)->getRotationPtr, int(a0.address), int(frame + 0xa0));
        callAt<void>(Pointer<CCharacterVtbl>(edTalkChara->vtable)->getPositionPtr, int(edTalkChara.address), int(frame + 0x90));
        callAt<void>(Pointer<CCharacterVtbl>(edTalkChara->vtable)->getRotationPtr, int(edTalkChara.address), int(frame + 0xb0));
        sceVu0SubVector(frame + 0xc0, frame + 0x90, frame + 0x80);
        n = frame + 0xc8;
        atan2f2 = atan2f(asFloat(Pointer<FVector>(frame + 0xc0)->x), asFloat(Member(FVector, z, uint32_t(n))));
        atan2f3 = atan2f(-asFloat(Pointer<FVector>(frame + 0xc0)->x), -asFloat(Member(FVector, z, uint32_t(n))));
        n2 = frame + 0xa4;
        f = asFloat(*Pointer<uint32_t>(n2));
        f2 = asFloat(*Pointer<uint32_t>(0x2a1870));
        *Pointer<uint32_t>(n2) = AngleInterpolate(f, atan2f2, f2, 0).bits;
        callAt<void>(Pointer<CCharacterVtbl>(a0->vtable)->setRotationPtr, int(a0.address), int(frame + 0xa0), Float(f), Float(atan2f2), Float(f2));
        n3 = frame + 0xb4;
        f3 = asFloat(*Pointer<uint32_t>(n3));
        f4 = asFloat(*Pointer<uint32_t>(0x2a1870));
        *Pointer<uint32_t>(n3) = AngleInterpolate(f3, atan2f3, f4, 0).bits;
        if (w.edInterior)
        {
            edTalkInfo = w.edTalkInfo;
            if (*Pointer<uint32_t>(edTalkInfo * 144 + edEventInfo().villagerInfo + 104))
                goto L1;
        }
        callAt<void>(Pointer<CCharacterVtbl>(edTalkChara->vtable)->setRotationPtr, int(edTalkChara.address), int(frame + 0xb0), Float(f3), Float(atan2f3), Float(f4));
    L1:
        sceVu0AddVector(frame + 0xd0, frame + 0x80, frame + 0x90);
        n4 = frame + 0xd0;
        sceVu0ScaleVector(n4, n4, 0.5f);
        Member(FVector, y, frame + 0xd4) = (asFloat(Member(FVector, y, frame + 0xd4)) + 15.0f).bits;
        if (a1)
        {
            CCameraFollow_FollowOff(a1);
            CCamera_SetRef(a1, frame + 0xd0);
        }
        sceVu0UnitMatrix(frame + 0xf0);
        n5 = frame + 0xf0;
        sceVu0RotMatrixY(n5, n5, atan2f2);
        sceVu0ApplyMatrix(frame + 0xe0, frame + 0xf0, (w.edTalkVariant << 4) + 0x26a610);
        n6 = frame + 0xe0;
        sceVu0AddVector(n6, frame + 0xd0, n6);
        if (a1)
            CCamera_SetPos(a1, frame + 0xe0);
        if (a1)
        {
            CCamera_GetCameraMatrix(a1, frame + 0x130);
            CCamera_GetPos(a1, frame + 0x170);
            MGSetViewMatrix2(frame + 0x130, frame + 0x170);
        }
        if (int(edEventInfo().talkSelect) < 0)
        {
            w.edTalkStep = 1;
            w.edTalkPage = edEventInfo().talkMes[0];
        }
        else
            w.edTalkPage = edEventInfo().talkSelectPage;
        i = 0;
        while (int(Element(EdEventInfo, talkMes, uint32_t((i << 2) + 0x1d3d434))) >= 0)
        {
            i++;
            loopTurned();
        }
        edNowTalkCharaInfoID = EdNowTalkCharaInfoID();
        CSaveData_GetGrdNPCData(w.saveDataPtr, w.mapNo, edNowTalkCharaInfoID);
        edTalkStep = w.edTalkStep;
        if (edTalkStep)
        {
            if (edTalkStep == 1)
            {
                if (CGamePad_Down(0x1cbc540, 96))
                {
                    if (ClsMes_State(0x1d1b550) == 3)
                    {
                        editMes1().textSpeed = editMes1().textSpeedNormal;
                        editMes1().mesId = -1;
                        editMes1().fadeIn = 0;
                        editMes1().cols = 70;
                        editMes1().rows = 10;
                        editMes1().lineCount = 0;
                        editMes1().textWidthPx = 0;
                        editMes1().textHeightPx = 0;
                        editMes1().fade = 0;
                        editMes1().fadeIn = 1;
                        editMes1().textSpeed = editMes1().textSpeedNormal;
                        editMes1().pageEnd = 0;
                        editMes1().shownChars = 0;
                        editMes1().entriesDone = 0;
                        editMes1().pageStart = 0;
                        editMes1().pageLast = 0;
                        ClsMes_InitMesWinTbl(0x1d1b550);
                        editMes1().clutDefault = editMes1().clutNow;
                        editMes1().waitFrames = 0;
                        editMes1().pageFrames = 0;
                        editMes1().pageAutoFrames = 0;
                        editMes1().mesId = -1;
                        editMes1().alpha = 128;
                        for (i2 = 0; turn(i2 < 10); i2++)
                            Element(ClsMes, textVars, uint32_t((i2 << 2) + 0x1d1cc30)) = -1;
                        for (i3 = 0; turn(i3 < 8); i3++)
                            Element(ClsMes, numbers, uint32_t((i3 << 2) + 0x1d1cc58)) = 0;
                        editMes1().number = 0;
                        editMes1().numberSigned = 0;
                        editMes1().numberZero = 1;
                        editMes1().numberNarrow = 0;
                        editMes1().extraW = -1;
                        editMes1().extraH = -1;
                        editMes1().cursorLine = -1;
                        editMes1().cursorY = 0;
                        editMes1().cursorOnly = 0;
                        for (i4 = 0; turn(i4 < 10); i4++)
                        {
                            n7 = i4 << 3;
                            Pointer<MesLinePos>(n7 + 0x1d1cca0)->x = -1;
                            Member(MesLinePos, y, uint32_t(n7 + 0x1d1cca4)) = -1;
                        }
                        if (a1)
                            CCameraFollow_FollowOn(a1);
                        edTalkChara->motionNo = 0;
                        edTalkChara->motionFlags = 0;
                        edTalkChara->motionOverride = 0xbf800000;
                        CGamePad_AutoRepeatOff(0x1cbc540);
                        CGamePad_MenuModeOff(0x1cbc540);
                        return 1;
                    }
                    if (ClsMes_State(0x1d1b550) == 5)
                        ClsMes_GoNextPage(0x1d1b550);
                    else
                        editMes1().textSpeed = 0;
                }
                editMes1().cursorLine = -1;
                edTalkChara->motionNo = 3;
                edTalkChara->motionFlags = 0;
                edTalkChara->motionOverride = 0xbf800000;
            }
        }
        else
        {
            if (CGamePad_Down(0x1cbc540, 4096))
            {
                w.edTalkWait--;
                if (w.edTalkWait < 0)
                    w.edTalkWait = i - 1;
            }
            if (CGamePad_Down(0x1cbc540, 16384))
            {
                w.edTalkWait++;
                if (i - 1 < w.edTalkWait)
                    w.edTalkWait = 0;
            }
            if (CGamePad_Down(0x1cbc540, 64))
            {
                if (ClsMes_State(0x1d1b550) == 3)
                {
                    w.edTalkStep = 1;
                    w.edTalkFirst = 1;
                    edTalkWait = w.edTalkWait;
                    w.edTalkPage = Element(EdEventInfo, talkMes, uint32_t((edTalkWait << 2) + 0x1d3d434));
                    if (!edEventInfo().talkSelect && edTalkWait == 3)
                    {
                        edNowTalkCharaInfoID2 = EdNowTalkCharaInfoID();
                        grdNPCData = Pointer<SaveGrdNpc>(CSaveData_GetGrdNPCData(w.saveDataPtr, w.mapNo, edNowTalkCharaInfoID2));
                        if (grdNPCData)
                            grdNPCData->flags |= 2;
                    }
                    edTalkWait2 = w.edTalkWait;
                    if (!edTalkWait2)
                    {
                        talkSelect = edEventInfo().talkSelect;
                        if (talkSelect > 0 && talkSelect != 4)
                            goto L2;
                    }
                    if (edTalkWait2 <= 0 || edEventInfo().talkSelect != 4)
                        goto L3;
                L2:
                    editMes1().textSpeed = editMes1().textSpeedNormal;
                    editMes1().mesId = -1;
                    editMes1().fadeIn = 0;
                    editMes1().cols = 70;
                    editMes1().rows = 10;
                    editMes1().lineCount = 0;
                    editMes1().textWidthPx = 0;
                    editMes1().textHeightPx = 0;
                    editMes1().fade = 0;
                    editMes1().fadeIn = 1;
                    editMes1().textSpeed = editMes1().textSpeedNormal;
                    editMes1().pageEnd = 0;
                    editMes1().shownChars = 0;
                    editMes1().entriesDone = 0;
                    editMes1().pageStart = 0;
                    editMes1().pageLast = 0;
                    ClsMes_InitMesWinTbl(0x1d1b550);
                    editMes1().clutDefault = editMes1().clutNow;
                    editMes1().waitFrames = 0;
                    editMes1().pageFrames = 0;
                    editMes1().pageAutoFrames = 0;
                    editMes1().mesId = -1;
                    editMes1().alpha = 128;
                    for (i5 = 0; turn(i5 < 10); i5++)
                        Element(ClsMes, textVars, uint32_t((i5 << 2) + 0x1d1cc30)) = -1;
                    for (i6 = 0; turn(i6 < 8); i6++)
                        Element(ClsMes, numbers, uint32_t((i6 << 2) + 0x1d1cc58)) = 0;
                    editMes1().number = 0;
                    editMes1().numberSigned = 0;
                    editMes1().numberZero = 1;
                    editMes1().numberNarrow = 0;
                    editMes1().extraW = -1;
                    editMes1().extraH = -1;
                    editMes1().cursorLine = -1;
                    editMes1().cursorY = 0;
                    editMes1().cursorOnly = 0;
                    for (i7 = 0; turn(i7 < 10); i7++)
                    {
                        n8 = i7 << 3;
                        Pointer<MesLinePos>(n8 + 0x1d1cca0)->x = -1;
                        Member(MesLinePos, y, uint32_t(n8 + 0x1d1cca4)) = -1;
                    }
                    if (a1)
                        CCameraFollow_FollowOn(a1);
                    edTalkChara->motionNo = 0;
                    edTalkChara->motionFlags = 0;
                    edTalkChara->motionOverride = 0xbf800000;
                    CGamePad_AutoRepeatOff(0x1cbc540);
                    CGamePad_MenuModeOff(0x1cbc540);
                    if (edEventInfo().talkSelect == 4)
                    {
                        EdSetShopNo(Element(EdEventInfo, talkMes, uint32_t((w.edTalkWait << 2) + 0x1d3d434)));
                        edTalkWait3 = w.edTalkWait;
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
                    talkSelect2 = edEventInfo().talkSelect;
                    if (talkSelect2 == 1)
                        return 2;
                    if (talkSelect2 == 2)
                        return 3;
                    if (talkSelect2 != 3)
                        return 1;
                    if (a3)
                        *Pointer<uint32_t>(a3) = edEventInfo().talkMes[0];
                    return 4;
                }
                editMes1().textSpeed = 0;
            }
        L3:
            if (CGamePad_Down(0x1cbc540, 32))
            {
                CGamePad_AutoRepeatOff(0x1cbc540);
                CGamePad_MenuModeOff(0x1cbc540);
                editMes1().textSpeed = editMes1().textSpeedNormal;
                editMes1().mesId = -1;
                editMes1().fadeIn = 0;
                editMes1().cols = 70;
                editMes1().rows = 10;
                editMes1().lineCount = 0;
                editMes1().textWidthPx = 0;
                editMes1().textHeightPx = 0;
                editMes1().fade = 0;
                editMes1().fadeIn = 1;
                editMes1().textSpeed = editMes1().textSpeedNormal;
                editMes1().pageEnd = 0;
                editMes1().shownChars = 0;
                editMes1().entriesDone = 0;
                editMes1().pageStart = 0;
                editMes1().pageLast = 0;
                ClsMes_InitMesWinTbl(0x1d1b550);
                editMes1().clutDefault = editMes1().clutNow;
                editMes1().waitFrames = 0;
                editMes1().pageFrames = 0;
                editMes1().pageAutoFrames = 0;
                editMes1().mesId = -1;
                editMes1().alpha = 128;
                for (i8 = 0; turn(i8 < 10); i8++)
                    Element(ClsMes, textVars, uint32_t((i8 << 2) + 0x1d1cc30)) = -1;
                for (i9 = 0; turn(i9 < 8); i9++)
                    Element(ClsMes, numbers, uint32_t((i9 << 2) + 0x1d1cc58)) = 0;
                editMes1().number = 0;
                editMes1().numberSigned = 0;
                editMes1().numberZero = 1;
                editMes1().numberNarrow = 0;
                editMes1().extraW = -1;
                editMes1().extraH = -1;
                editMes1().cursorLine = -1;
                editMes1().cursorY = 0;
                editMes1().cursorOnly = 0;
                for (i10 = 0; turn(i10 < 10); i10++)
                {
                    n9 = i10 << 3;
                    Pointer<MesLinePos>(n9 + 0x1d1cca0)->x = -1;
                    Member(MesLinePos, y, uint32_t(n9 + 0x1d1cca4)) = -1;
                }
                if (a1)
                    CCameraFollow_FollowOn(a1);
                edTalkChara->motionNo = 0;
                edTalkChara->motionFlags = 0;
                edTalkChara->motionOverride = 0xbf800000;
                return 1;
            }
            editMes1().cursorLine = w.edTalkWait;
            edTalkChara->motionNo = 0;
            edTalkChara->motionFlags = 0;
            edTalkChara->motionOverride = 0xbf800000;
        }
        if (!w.edTalkStep)
        {
            if (a2)
            {
                editMes1().tailOn = 0;
                editMes1().anchorMode = 8;
            }
            ClsMes_AutoSetSub(0x1d1b550, a0, edTalkChara, frame + 0x180);
            ClsMes_AutoSet(0x1d1b550, frame + 0x180);
        }
        else
        {
            editMes1().tailOn = 1;
            editMes1().anchorMode = 0;
            ClsMes_AutoSetSub(0x1d1b550, edTalkChara, a0, frame + 0x180);
            ClsMes_AutoSet(0x1d1b550, frame + 0x180);
        }
        edTalkStep2 = w.edTalkStep;
        if (edTalkStep2 != 1)
        {
            if (!edTalkStep2 && w.edTalkFirst)
            {
                editMes1().textSpeed = 0;
                w.edTalkFirst = ClsMes_MakeMesWin(0x1d1b550, w.edTalkPage);
            }
        }
        else if (w.edTalkFirst)
            w.edTalkFirst = ClsMes_MakeMesWin(0x1d1b550, w.edTalkPage);
        return 0;
    }

    // CNPCharacter *EdNowTalkChara(): the villager talked to.
    DC_FUNCTION(0x199070, "EdNowTalkChara__Fv", int, EdNowTalkChara, ())
    {
        return world().edTalkChara;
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
        int i = 45;
        Pointer<EdSprite> sprite;
        int n2;
        int n3;
        int n4;
        int n5;
        int n6;
        int vif1Packet;
        int vif1Packet2;
        for (;;)
        {
            if (i >= 50)
            {
                CTextureManager_ReloadTexture(0x1c75870, GetVif1Packet(), 45);
                CSpriteTable_DrawTable(0x1d48e70);
                return;
            }
            loopTurned();
            int n = 0;
            for (int i2 = 0; turn(i2 < 16); i2++)
            {
                sprite = Pointer<EdSprite>(GetSprite(i2));
                if (!sprite)
                    break;
                if (sprite->textured && sprite->shown)
                {
                    n2 = frame + 0xbc;
                    Member(IntRect, h, uint32_t(n2)) = 0;
                    n3 = frame + 0xb8;
                    Member(IntRect, w, uint32_t(n3)) = 0;
                    Member(IntRect, y, frame + 0xb4) = 0;
                    Pointer<IntRect>(frame + 0xb0)->x = 0;
                    n4 = frame + 0xcc;
                    Member(IntRect, h, uint32_t(n4)) = 0;
                    n5 = frame + 0xc8;
                    Member(IntRect, w, uint32_t(n5)) = 0;
                    n6 = frame + 0xc4;
                    Member(IntRect, y, uint32_t(n6)) = 0;
                    Pointer<IntRect>(frame + 0xc0)->x = 0;
                    Pointer<IntRect>(frame + 0xb0)->x = fptosi(asFloat(sprite->x));
                    Member(IntRect, y, frame + 0xb4) = fptosi(asFloat(sprite->y));
                    Member(IntRect, w, uint32_t(n3)) = int16_t(sprite->width);
                    Member(IntRect, h, uint32_t(n2)) = int16_t(sprite->height);
                    Pointer<IntRect>(frame + 0xc0)->x = int16_t(sprite->texU);
                    Member(IntRect, y, uint32_t(n6)) = int16_t(sprite->texV);
                    Member(IntRect, w, uint32_t(n5)) = int16_t(sprite->texWidth);
                    Member(IntRect, h, uint32_t(n4)) = int16_t(sprite->texHeight);
                    if (int(Member(IntRect, w, uint32_t(n3))) < 0)
                        Member(IntRect, w, uint32_t(n3)) = Member(IntRect, w, uint32_t(n5));
                    if (int(Member(IntRect, h, uint32_t(n2))) < 0)
                        Member(IntRect, h, uint32_t(n2)) = Member(IntRect, h, uint32_t(n4));
                    if (int16_t(sprite->texture.group) == i)
                    {
                        if (!n)
                        {
                            CTextureManager_ReloadTexture(0x1c75870, GetVif1Packet(), i);
                            n = 1;
                        }
                        setbilinear(int16_t(sprite->bilinear));
                        sprite->x = (asFloat(sprite->x) + asFloat(sprite->stepX)).bits;
                        sprite->y = (asFloat(sprite->y) + asFloat(sprite->stepY)).bits;
                        if (!sprite->rotated)
                        {
                            vif1Packet = GetVif1Packet();
                            set2DSprite6(vif1Packet, sprite.address + 56, frame + 0xb0, frame + 0xc0, uint8_t(sprite->red), uint8_t(sprite->green), uint8_t(sprite->blue), uint8_t(sprite->alpha));
                        }
                        else
                        {
                            vif1Packet2 = GetVif1Packet();
                            set2DSpriteRot2(vif1Packet2, sprite.address + 56, frame + 0xb0, frame + 0xc0, int16_t(sprite->pivotX), int16_t(sprite->pivotY), asFloat(sprite->angle), uint8_t(sprite->red), uint8_t(sprite->green), uint8_t(sprite->blue), uint8_t(sprite->alpha));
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
        CTextureManager_ReloadTexture(0x1c75870, GetVif1Packet(), 46);
        CSpriteTable_DrawTable(0x1d48f10);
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
        int word0C, i, object, partsNo, partsObject, n, kind, n2, n3, n4;
        Pointer<EdEventPoint> edEventPoint;
        Float x, distVector, f, y, angleLimit;
        word0C = world().edExchangeInfo.word0C;
        edEventPoint = Pointer<EdEventPoint>(a0);
        x = -1.0f;
        i = 0;
        while (turn(i < a1))
        {
            if (CheckEventPoint(edEventPoint, a5))
            {
                sceVu0CopyVector(frame + 0xa0, edEventPoint.address + 80);
                sceVu0CopyVector(frame + 0xc0, edEventPoint.address + 128);
                sceVu0CopyVector(frame + 0xb0, edEventPoint.address + 112);
                sceVu0CopyVector(frame + 0xd0, edEventPoint.address + 112);
                object = edEventPoint->object;
                partsNo = edEventPoint->partsNo;
                if (partsNo >= 0)
                {
                    partsObject = CEditGround_GetPartsObject(word0C, partsNo);
                    if (!partsObject)
                        goto L1;
                    GetPosRot(partsObject, frame + 0xa0, frame + 0xb0);
                    GetPosRot(partsObject, frame + 0xc0, frame + 0xd0);
                }
                else
                {
                    if (object)
                        GetPosRot(object, frame + 0xa0, frame + 0xb0);
                    if (object)
                        GetPosRot(object, frame + 0xc0, frame + 0xd0);
                }
                if (edEventPoint->kind == 2)
                {
                    sceVu0SubVector(frame + 0xe0, frame + 0xa0, a3);
                    Member(FVector, y, frame + 0xe4) = 0;
                    distVector = DistVector(frame + 0xe0);
                    f = asFloat(*Pointer<uint32_t>(a3 + 4));
                    y = asFloat(Member(FVector, y, frame + 0xa4));
                    if (y < f - 1.0f || y > 20.0f + f)
                        distVector = Float(1000000);
                }
                else
                    distVector = DistVector2(frame + 0xa0, a3);
                n = 0;
                if (distVector < asFloat(edEventPoint->size.x))
                {
                    n = 1;
                    kind = edEventPoint->kind;
                    if (kind != 5)
                    {
                        if ((kind == 1 || kind == 4) && AngleCmp(asFloat(*Pointer<uint32_t>(a4 + 4)), asFloat(Member(FVector, y, frame + 0xb4)), asFloat(*Pointer<uint32_t>(0x2a19f0))))
                            n = 0;
                    }
                    else
                    {
                        angleLimit = AngleLimit(asFloat(*Pointer<uint32_t>(a4 + 4)) - asFloat(*Pointer<uint32_t>(0x2a1a24)));
                        if (AngleCmp(angleLimit, asFloat(Member(FVector, y, frame + 0xb4)), asFloat(*Pointer<uint32_t>(0x2a19f0))))
                            n = 0;
                    }
                }
                if (n && (x < 0.0f || x > asFloat(edEventPoint->size.x)))
                {
                    x = asFloat(edEventPoint->size.x);
                    a2->kind = edEventPoint->kind;
                    a2->partsObject = edEventPoint->partsNo;
                    sceVu0CopyVector(a2.address + 16, frame + 0xa0);
                    sceVu0CopyVector(a2.address + 32, frame + 0xc0);
                    sceVu0CopyVector(a2.address + 48, frame + 0xb0);
                    *Pointer<Quad>(frame + 0xf0) = *Pointer<Quad>(0x269940);
                    sceVu0UnitMatrix(frame + 0x100);
                    n2 = frame + 0x100;
                    sceVu0RotMatrixY(n2, n2, asFloat(Member(FVector, y, frame + 0xb4)));
                    n3 = frame + 0xf0;
                    sceVu0ApplyMatrix(n3, frame + 0x100, n3);
                    n4 = frame + 0xf0;
                    sceVu0AddVector(n4, n4, frame + 0xa0);
                    sceVu0CopyVector(a2.address + 64, frame + 0xf0);
                    a2->point = edEventPoint.address;
                }
            }
        L1:
            i++;
            edEventPoint = Pointer<EdEventPoint>(edEventPoint.address + 144);
        }
        if (x <= 0.0f)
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
        int i = 0;
        for (;;)
        {
            if (i >= 16)
                return;
            loopTurned();
            Member(ObjAnimeSeq, type, uint32_t(i * 144 + 0x1d3e5b0)) = -1;
            i++;
        }
    }

    // SetWorkFlag(int, int): a leaf (no calls).
    DC_FUNCTION(0x18a2d0, "SetWorkFlag__Fii", int, SetWorkFlag, (int a0, int a1))
    {
        if (a0 < 0 || a0 >= 32)
            return 0;
        *Pointer<uint32_t>((a0 << 2) + 0x1d3ef90) = a1;
        return 1;
    }

    // GetWorkFlag(int): a leaf (no calls).
    DC_FUNCTION(0x18a310, "GetWorkFlag__Fi", int, GetWorkFlag, (int a0))
    {
        if (a0 >= 0 && a0 < 32)
            return *Pointer<uint32_t>((a0 << 2) + 0x1d3ef90);
        return 0;
    }

    // GetStackFloat(RS_STACKDATA *): a leaf (no calls).
    DC_FUNCTION(0x18a3a0, "GetStackFloat__FP12RS_STACKDATA", Float, GetStackFloat, (Pointer<ScriptStackData> a0))
    {
        if (!a0->type)
            return Float(int(a0->value));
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
            return a0 * 56 + 0x1d3d620;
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
        objHandle->frames[0] = a1->frames[0];
        objHandle->frames[1] = a1->frames[1];
        objHandle->frames[2] = a1->frames[2];
        objHandle->frames[3] = a1->frames[3];
        objHandle->frames[4] = CMapObject_GetCollisionFrame(a1);
        objHandle->frames[5] = a1->extraModelA;
        objHandle->frames[6] = a1->extraModelB;
        int collisionFrame2 = a1->collisionFrame2;
        int collisionFrame22;
        if (!collisionFrame2)
            collisionFrame22 = 0;
        else
        {
            CFrame_SetPosition2(collisionFrame2, asFloat(a1->positionX), asFloat(a1->positionY), asFloat(a1->positionZ));
            CFrame_SetRotation(a1->collisionFrame2, asFloat(a1->rotationX), asFloat(a1->rotationY), asFloat(a1->rotationZ));
            collisionFrame22 = a1->collisionFrame2;
        }
        objHandle->frames[7] = collisionFrame22;
        objHandle->frames[8] = a1->subFrame;
        for (int i = 9; turn(i < 12); i++)
            objHandle->frames[i] = 0;
        if (*Pointer<uint8_t>(a2))
        {
            for (int i2 = 0; turn(i2 < 12); i2++)
            {
                Pointer<ObjectHandle> objectHandle((i2 << 2) + objHandle.address);
                int n = objectHandle.address + 8;
                int frames = objectHandle->frames[0];
                if (frames)
                    Element(ObjectHandle, frames, uint32_t(n)) = CFrame_SearchFrame(frames, a2);
            }
            objHandle->mapParts = 0;
        }
        else
            objHandle->mapParts = a1.address;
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
        objHandle->frames[1] = a1->partFrame;
        for (int i = 2; turn(i < 12); i++)
            objHandle->frames[i] = 0;
        if (*Pointer<uint8_t>(a2))
        {
            for (int i2 = 0; turn(i2 < 12); i2++)
            {
                Pointer<ObjectHandle> objectHandle((i2 << 2) + objHandle.address);
                int n = objectHandle.address + 8;
                int frames = objectHandle->frames[0];
                if (frames)
                    Element(ObjectHandle, frames, uint32_t(n)) = CFrame_SearchFrame(frames, a2);
            }
            objHandle->mapParts = 0;
        }
        else
            objHandle->character = a1.address;
        return 1;
    }

    // SetObjHandle(int, CFrame *): it calls GetObjHandle, memset.
    DC_FUNCTION(0x18a780, "SetObjHandle__FiP6CFrame", int, SetObjHandle, (int a0, int a1))
    {
        Pointer<ObjectHandle> objHandle(GetObjHandle(a0));
        if (!a1)
            return 0;
        memset(objHandle.address, 0, 56);
        objHandle->frames[0] = a1;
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
        Pointer<CMapParts> mapParts(a0->mapParts);
        if (mapParts)
        {
            mapParts->shown = a1;
            return;
        }
        int i = 0;
        for (;;)
        {
            if (i >= 12)
                return;
            loopTurned();
            Pointer<ObjectHandle> objectHandle((i << 2) + a0.address);
            int n3 = objectHandle.address + 8;
            Pointer<CFrame> frames(objectHandle->frames[0]);
            if (frames)
            {
                frames->attr.drawFlags = n;
                Pointer<CFrame>(Element(ObjectHandle, frames, uint32_t(n3)))->collisionFlags = n2;
            }
            i++;
        }
    }

    // set_obj_pos(OBJ_HANDLE *, float *): it calls CFrame::SetPosition.
    DC_FUNCTION(0x18a870, "set_obj_pos__FP10OBJ_HANDLEPf", void, set_obj_pos, (Pointer<ObjectHandle> a0, int a1))
    {
        Pointer<CMapParts> mapParts(a0->mapParts);
        if (mapParts)
        {
            callAt<void>(Pointer<CObjectFrameVtbl>(mapParts->vtable)->setPositionPtr, int(mapParts.address), a1);
            return;
        }
        Pointer<CCharacter> character(a0->character);
        if (character)
        {
            callAt<void>(Pointer<CCharacterVtbl>(character->vtable)->setPositionPtr, int(character.address), a1);
            return;
        }
        int i = 0;
        for (;;)
        {
            if (i >= 12)
                return;
            loopTurned();
            int frames = a0->frames[i];
            if (frames)
                CFrame_SetPosition(frames, a1);
            i++;
        }
    }

    // get_obj_pos(OBJ_HANDLE *, float *): it calls CMapParts::GetPosition, sceVu0CopyVector.
    DC_FUNCTION(0x18a930, "get_obj_pos__FP10OBJ_HANDLEPf", void, get_obj_pos, (Pointer<ObjectHandle> a0, int a1))
    {
        int mapParts = a0->mapParts;
        if (mapParts)
        {
            CMapParts_GetPosition(mapParts, a1);
            return;
        }
        Pointer<CCharacter> character(a0->character);
        if (character)
        {
            callAt<void>(Pointer<CCharacterVtbl>(character->vtable)->getPositionPtr, int(character.address), a1);
            return;
        }
        int i = 0;
        for (;;)
        {
            if (i >= 12)
                return;
            loopTurned();
            int n = *Pointer<uint32_t>((i << 2) + a0.address + 8);
            if (n)
            {
                sceVu0CopyVector(a1, n + 544);
                return;
            }
            i++;
        }
    }

    // get_obj_world_pos(OBJ_HANDLE *, float *): it calls CMapParts::GetPosition, CFrame::GetWorldPosition.
    DC_FUNCTION(0x18a9e0, "get_obj_world_pos__FP10OBJ_HANDLEPf", void, get_obj_world_pos, (Pointer<ObjectHandle> a0, int a1))
    {
        Frame<0x20> frame;
        int mapParts = a0->mapParts;
        if (mapParts)
        {
            CMapParts_GetPosition(mapParts, a1);
            return;
        }
        Pointer<CCharacter> character(a0->character);
        if (character)
        {
            callAt<void>(Pointer<CCharacterVtbl>(character->vtable)->getPositionPtr, int(character.address), a1);
            return;
        }
        *Pointer<Quad>(frame + 0x10) = *Pointer<Quad>(2530000);
        int i = 0;
        for (;;)
        {
            if (i >= 12)
                return;
            loopTurned();
            int n = *Pointer<uint32_t>((i << 2) + a0.address + 8);
            if (n)
            {
                CFrame_GetWorldPosition(n, a1, frame + 0x10);
                return;
            }
            i++;
        }
    }

    // set_obj_rot(OBJ_HANDLE *, float *): it calls CFrame::SetRotType, CFrame::SetRotation.
    DC_FUNCTION(0x18aaa0, "set_obj_rot__FP10OBJ_HANDLEPf", void, set_obj_rot, (Pointer<ObjectHandle> a0, Pointer<FVector> a1))
    {
        Pointer<CMapParts> mapParts(a0->mapParts);
        if (mapParts)
        {
            callAt<void>(Pointer<CObjectFrameVtbl>(mapParts->vtable)->setRotationXyz, int(mapParts.address), int(a1.address), Float(asFloat(a1->x)), Float(asFloat(a1->y)), Float(asFloat(a1->z)));
            return;
        }
        Pointer<CCharacter> character(a0->character);
        if (character)
        {
            callAt<void>(Pointer<CCharacterVtbl>(character->vtable)->setRotationXyz, int(character.address), int(a1.address), Float(asFloat(a1->x)), Float(asFloat(a1->y)), Float(asFloat(a1->z)));
            return;
        }
        int i = 0;
        for (;;)
        {
            if (i >= 12)
                return;
            loopTurned();
            Pointer<ObjectHandle> objectHandle((i << 2) + a0.address);
            int n = objectHandle.address + 8;
            int frames = objectHandle->frames[0];
            if (frames)
            {
                CFrame_SetRotType(frames, 2);
                CFrame_SetRotation(Element(ObjectHandle, frames, uint32_t(n)), asFloat(a1->x), asFloat(a1->y), asFloat(a1->z));
            }
            i++;
        }
    }

    // get_obj_rot(OBJ_HANDLE *, float *): it calls CFrame::GetRotation.
    DC_FUNCTION(0x18aba0, "get_obj_rot__FP10OBJ_HANDLEPf", void, get_obj_rot, (Pointer<ObjectHandle> a0, int a1))
    {
        Pointer<CMapParts> mapParts(a0->mapParts);
        if (mapParts)
        {
            callAt<void>(Pointer<CObjectFrameVtbl>(mapParts->vtable)->getRotationPtr, int(mapParts.address), a1);
            return;
        }
        Pointer<CCharacter> character(a0->character);
        if (character)
        {
            callAt<void>(Pointer<CCharacterVtbl>(character->vtable)->getRotationPtr, int(character.address), a1);
            return;
        }
        int i = 0;
        for (;;)
        {
            if (i >= 12)
                return;
            loopTurned();
            int n = *Pointer<uint32_t>((i << 2) + a0.address + 8);
            if (n)
            {
                CFrame_GetRotation(n, a1);
                return;
            }
            i++;
        }
    }

    // EdEventFinish(): it calls CFrame::DeleteReference.
    DC_FUNCTION(0x197a50, "EdEventFinish__Fv", void, EdEventFinish, ())
    {
        edEventInfo().drawBack = 0;
        edEventInfo().drawShadow = 0;
        edEventInfo().screenFilter = 0;
        edEventInfo().lightChanged = 0;
        edEventInfo().windW = Float(-1.0f).bits;
        CFrame_DeleteReference(Pointer<CCharacter>(edEventInfo().player)->rootFrame);
        int partFrame = Pointer<CCharacter>(edEventInfo().player)->partFrame;
        if (!partFrame)
            return;
        CFrame_DeleteReference(partFrame);
    }
}
