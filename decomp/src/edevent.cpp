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
            w.edEventWait = at_1046f8() % 20 + 10;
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
            int n2 = (i << 5) + i;
            int n3 = (n2 + (n2 << 2)) << 5;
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
                        int n6 = (mapNo << 2) + mapNo;
                        MonsterNameMake(((n6 + (n6 << 2)) << 2) - 2000 + Member(CNPCharacter, talkInfo, uint32_t(n3 + 0x1d26fd4)));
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
    DC_ROUTINE(0x197ad0, "EdEventMode__FP13CCameraFollowi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30},
                                                                    {18, 0x20}, {17, 0x10}, {16, 0}};
        const auto sp = [&](uint32_t off) { return sx(call.sp() + off); };
        const auto sb = [](uint8_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(v))); };
        // The pad's (0x1CBC540) trigger test (0x12B870) of a button.
        const auto pad = [&](uint32_t bit, uint32_t ret) {
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = sx(0x1cbc540);
            r[5].ud[0] = bit;
            return call.callGuest(8, 0x12b870, ret);
        };
        // true: the projection (0x1D3D20C, f12) to set.
        const auto projection = [&] {
            r[1].ud[0] = 0x1d40000;
            f[12] = edEventInfo(call.ram).projection;
            f[0] = 0;
            const bool c = bozo::ps2f::le(f[12], f[0]);
            call.leaveCondition(c);
            return !c;
        };
        // true: the background colour (the fog's 0x1D3D4C0.., f12..f15) to set.
        const auto background = [&] {
            r[1].ud[0] = 0x1d40000;
            r[2].ud[0] = sx(edEventInfo(call.ram).drawBack);
            if (r[2].ud[0] == 0)
                return false;
            r[1].ud[0] = 0x1d40000;
            f[12] = edEventInfo(call.ram).backR;
            f[0] = 0;
            const bool c = bozo::ps2f::lt(f[12], f[0]);
            call.leaveCondition(c);
            if (c)
                return false;
            r[2].ud[0] = 0x43000000;
            f[15] = r[2].uw[0];
            r[1].ud[0] = 0x1d40000;
            f[13] = edEventInfo(call.ram).backG;
            r[1].ud[0] = 0x1d40000;
            f[14] = edEventInfo(call.ram).backB;
            return true;
        };
        // A villager's record: 0x1D3D228's + the index (r3) x 0x14A0 (r4 or r18).
        const auto villager = [&] {
            r[3].ud[0] = sx((r[3].uw[0] << 5) + r[3].uw[0]);
            r[3].ud[0] = sx((r[3].uw[0] + (r[3].uw[0] << 2)) << 5);
            r[1].ud[0] = 0x1d40000;
            r[2].ud[0] = sx(edEventInfo(call.ram).villagers);
            return sx(r[2].uw[0] + r[3].uw[0]);
        };
        // sprintf(sp + 0x80, format, a2..) then the print (0x170510).
        const auto format = [&](uint32_t text, uint32_t ret) {
            r[4].ud[0] = sp(0x80);
            r[3].ud[0] = 0x2a0000;
            r[5].ud[0] = sx(text);
            return call.callGuest(8, 0x105058, ret);
        };
        const auto print = [&](uint32_t ret) {
            r[4].ud[0] = sp(0x80);
            return call.callGuest(8, 0x170510, ret);
        };
        // A float to a double (fptodp) for the prints.
        const auto toDouble = [&](uint32_t ret) { return call.callGuest(8, 0x111240, ret); };
        const auto vectorPrint = [&](uint32_t text, uint32_t off, uint32_t ret) { // 0x170450(text, sp + off)
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = sx(text);
            r[5].ud[0] = sp(off);
            return call.callGuest(8, 0x170450, ret);
        };
        const auto normalise = [&](uint32_t off, uint32_t target, uint32_t ret) { // 0x18B510 / GetLocalRot on itself
            r[4].ud[0] = sp(off);
            r[5] = r[4];
            return call.callGuest(8, target, ret);
        };
        // The camera's (s0) position (0x124290) or reference (SetRef 0x124310) from sp + off.
        const auto camera = [&](uint32_t target, uint32_t off, uint32_t ret) {
            r[4] = r[16];
            r[5].ud[0] = sp(off);
            return call.callGuest(8, target, ret);
        };
        const auto padCall = [&](uint32_t target, uint32_t ret) {
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = sx(0x1cbc540);
            return call.callGuest(8, target, ret);
        };
        // A script target's height scaled by 0x2A1B1C into f13, the camera's reference from sp + off.
        const auto raised = [&](uint32_t target, uint32_t off) {
            r[2].ud[0] = sx(target);
            f[1] = bozo::fmul(call.ctx, gpWord(call, -0x7cd4), word(call, r[2].uw[0] + 0xb4));
            f[0] = word(call, call.sp() + off + 4);
            f[13] = bozo::fadd(call.ctx, f[0], f[1]);
            r[4] = r[16];
            f[12] = word(call, call.sp() + off);
            f[14] = word(call, call.sp() + off + 8);
        };
        switch (call.from)
        {
        case 0x197b3c: goto L197b3c;
        case 0x197b74: goto L197b74;
        case 0x197b84: goto L197b84;
        case 0x197bbc: goto L197bbc;
        case 0x197bcc: goto L197bcc;
        case 0x197bdc: goto L197bdc;
        case 0x197bec: goto L197bec;
        case 0x197c00: goto L197c00;
        case 0x197c10: goto L197c10;
        case 0x197c20: goto L197c20;
        case 0x197c30: goto L197c30;
        case 0x197c4c: goto L197c4c;
        case 0x197c94: goto L197c94;
        case 0x197cec: goto L197cec;
        case 0x197d20: goto L197d20;
        case 0x197d34: goto L197d34;
        case 0x197d70: goto L197d70;
        case 0x197dbc: goto L197dbc;
        case 0x197dd4: goto L197dd4;
        case 0x197de4: goto L197de4;
        case 0x197df4: goto L197df4;
        case 0x197e10: goto L197e10;
        case 0x197e1c: goto L197e1c;
        case 0x197e30: goto L197e30;
        case 0x197e44: goto L197e44;
        case 0x197e50: goto L197e50;
        case 0x197e60: goto L197e60;
        case 0x197e70: goto L197e70;
        case 0x197e80: goto L197e80;
        case 0x197ea4: goto L197ea4;
        case 0x197eb0: goto L197eb0;
        case 0x197ec0: goto L197ec0;
        case 0x197ed0: goto L197ed0;
        case 0x197ee0: goto L197ee0;
        case 0x197ef4: goto L197ef4;
        case 0x197f08: goto L197f08;
        case 0x197f14: goto L197f14;
        case 0x197f34: goto L197f34;
        case 0x197f40: goto L197f40;
        case 0x197f58: goto L197f58;
        case 0x197f64: goto L197f64;
        case 0x197f80: goto L197f80;
        case 0x197f98: goto L197f98;
        case 0x197fa4: goto L197fa4;
        case 0x197fbc: goto L197fbc;
        case 0x197fc8: goto L197fc8;
        case 0x197fe0: goto L197fe0;
        case 0x197fec: goto L197fec;
        case 0x197ff4: goto L197ff4;
        case 0x198000: goto L198000;
        case 0x198018: goto L198018;
        case 0x198024: goto L198024;
        case 0x19802c: goto L19802c;
        case 0x198040: goto L198040;
        case 0x198050: goto L198050;
        case 0x198064: goto L198064;
        case 0x19808c: goto L19808c;
        case 0x1980f0: goto L1980f0;
        case 0x198140: goto L198140;
        case 0x198170: goto L198170;
        case 0x19818c: goto L19818c;
        case 0x1981a8: goto L1981a8;
        case 0x1981b0: goto L1981b0;
        case 0x1981b8: goto L1981b8;
        case 0x1981c0: goto L1981c0;
        case 0x1981e8: goto L1981e8;
        case 0x198238: goto L198238;
        case 0x19824c: goto L19824c;
        case 0x19825c: goto L19825c;
        case 0x198264: goto L198264;
        case 0x198294: goto L198294;
        case 0x1982b4: goto L1982b4;
        case 0x1982c0: goto L1982c0;
        case 0x1982f0: goto L1982f0;
        case 0x1982fc: goto L1982fc;
        case 0x198320: goto L198320;
        case 0x19837c: goto L19837c;
        case 0x198398: goto L198398;
        case 0x1983b0: goto L1983b0;
        case 0x198418: goto L198418;
        case 0x19842c: goto L19842c;
        case 0x198458: goto L198458;
        case 0x198460: goto L198460;
        case 0x1984ac: goto L1984ac;
        case 0x1984f0: goto L1984f0;
        case 0x1984f8: goto L1984f8;
        case 0x198504: goto L198504;
        case 0x19852c: goto L19852c;
        case 0x198548: goto L198548;
        case 0x198568: goto L198568;
        case 0x198590: goto L198590;
        case 0x1985a0: goto L1985a0;
        case 0x1985b0: goto L1985b0;
        case 0x1985d8: goto L1985d8;
        case 0x198628: goto L198628;
        case 0x198650: goto L198650;
        case 0x19867c: goto L19867c;
        case 0x1986ac: goto L1986ac;
        case 0x1986c4: goto L1986c4;
        case 0x1986f0: goto L1986f0;
        case 0x198708: goto L198708;
        case 0x198720: goto L198720;
        case 0x198738: goto L198738;
        case 0x198750: goto L198750;
        case 0x198760: goto L198760;
        case 0x198780: goto L198780;
        case 0x198790: goto L198790;
        case 0x1987a0: goto L1987a0;
        default: break;
        }
        call.open(0x160, saves);
        r[16] = r[4];
        r[2].ud[0] = sx(w.edEventDebugCamera);
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = sb(w.edEventDebugModeSet);
            if (r[2].ud[0] == 0)
            {
                w.edEventDebugMode = 0;
                r[2].ud[0] = 1;
                w.edEventDebugModeSet = 1;
            }
            r[2].ud[0] = sb(w.edEventDebugCharaSet);
            if (r[2].ud[0] == 0)
            {
                w.edEventDebugChara = 0xffffffff;
                r[2].ud[0] = 1;
                w.edEventDebugCharaSet = 1;
            }
            r[4].ud[0] = 1;
            if (call.callGuest(8, 0x170250, 0x197b3c))
                return;
        L197b3c:
            // s1 the shown flag: the player's (0x1D3D22C) or the villager's (0x1D3D1D0 + 4i + 0x74).
            r[2].ud[0] = 0x1d40000;
            r[17].ud[0] = sx(0x1d3d22c);
            r[2].ud[0] = sx(w.edEventDebugChara);
            if (sd(r[2].ud[0]) >= 0)
            {
                r[3].ud[0] = sx(r[2].uw[0] << 2);
                r[2].ud[0] = 0x1d40000;
                r[2].ud[0] = sx(0x1d3d1d0u + r[3].uw[0]);
                r[17].ud[0] = sx(r[2].uw[0] + 0x74);
            }
            if (camera(0x124670, 0x60, 0x197b74)) // its position
                return;
        L197b74:
            if (camera(0x1246a0, 0x70, 0x197b84)) // its reference
                return;
        L197b84:
            r[3].ud[0] = sx(w.edEventDebugMode);
            r[2].ud[0] = 2;
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = 1;
                if (r[3].ud[0] == r[2].ud[0])
                    goto turn;
                if (r[3].ud[0] != 0)
                    goto modeName;
                r[4] = r[16];
                if (call.callGuest(8, 0x124b10, 0x197bbc)) // FollowOff
                    return;
            L197bbc:
                r[4].ud[0] = sp(0x60);
                r[5].ud[0] = sp(0x70);
                if (call.callGuest(8, 0x170550, 0x197bcc)) // the pad moves both
                    return;
            L197bcc:
                if (camera(0x124290, 0x60, 0x197bdc))
                    return;
            L197bdc:
                if (camera(0x124310, 0x70, 0x197bec))
                    return;
            L197bec:
                goto modeName;
            turn:
                r[4] = r[16];
                if (call.callGuest(8, 0x124b10, 0x197c00))
                    return;
            L197c00:
                r[4].ud[0] = sp(0x60);
                r[5].ud[0] = sp(0x70);
                if (call.callGuest(8, 0x1708d0, 0x197c10)) // the pad turns both
                    return;
            L197c10:
                if (camera(0x124290, 0x60, 0x197c20))
                    return;
            L197c20:
                if (camera(0x124310, 0x70, 0x197c30))
                    return;
            L197c30:
            }
            else
            {
                if (pad(0x2000, 0x197c4c))
                    return;
            L197c4c:
                if (r[2].ud[0] != 0)
                {
                    w.edEventDebugChara = w.edEventDebugChara + 1;
                    r[3].ud[0] = sx(w.edEventDebugChara);
                    r[1].ud[0] = 0x1d40000;
                    r[2].ud[0] = sd(r[3].ud[0]) < sd(sx(edEventInfo(call.ram).villagerCount)) ? 1 : 0;
                    if (r[2].ud[0] == 0)
                    {
                        r[2].ud[0] = sx(0xffffffff);
                        w.edEventDebugChara = r[2].uw[0];
                    }
                }
                if (pad(0x8000, 0x197c94))
                    return;
            L197c94:
                if (r[2].ud[0] != 0)
                {
                    w.edEventDebugChara = w.edEventDebugChara - 1;
                    r[2].ud[0] = sx(w.edEventDebugChara);
                    r[1].ud[0] = sd(r[2].ud[0]) < -1 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        r[1].ud[0] = 0x1d40000;
                        r[2].ud[0] = sx(edEventInfo(call.ram).villagerCount - 1);
                        w.edEventDebugChara = r[2].uw[0];
                    }
                }
                r[3].ud[0] = sx(w.edEventDebugChara);
                r[2].ud[0] = sx(0xffffffff);
                if (r[3].ud[0] == r[2].ud[0])
                {
                    r[1].ud[0] = 0x1d40000;
                    r[4].ud[0] = sx(edEventInfo(call.ram).player);
                    r[5] = r[16];
                    if (call.callGuest(8, 0x170b70, 0x197cec)) // EdDMoveChara: the player
                        return;
                L197cec:
                }
                else
                {
                    r[4].ud[0] = villager();
                    r[5] = r[16];
                    if (call.callGuest(8, 0x170b70, 0x197d20)) // EdDMoveChara
                        return;
                }
            L197d20:
                if (pad(0x40, 0x197d34))
                    return;
            L197d34:
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = sx(word(call, r[17].uw[0])) != 0 ? 0 : 1;
                    word(call, r[17].uw[0]) = r[2].uw[0];
                }
            }
        modeName:
            r[3].ud[0] = sx(w.edEventDebugMode << 2);
            r[2].ud[0] = 0x270000;
            r[2].ud[0] = sx(0x26a5e8u + r[3].uw[0]);
            r[4].ud[0] = sx(word(call, r[2].uw[0]));
            if (call.callGuest(8, 0x170510, 0x197d70))
                return;
        L197d70:
            // s2 the character shown.
            r[1].ud[0] = 0x1d40000;
            r[18].ud[0] = sx(edEventInfo(call.ram).player);
            r[3].ud[0] = sx(w.edEventDebugChara);
            if (sd(r[3].ud[0]) >= 0)
                r[18].ud[0] = villager();
            r[4] = r[18];
            r[5].ud[0] = sp(0x100);
            r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getPositionPtr, call.ram, DC_MEMBER(CCharacter, vtable, call.ram, r[18].uw[0] + 0xa0) + 0xa0));
            if (call.callGuest(8, r[25].uw[0], 0x197dbc)) // its position (virtual)
                return;
        L197dbc:
            r[4] = r[18];
            r[5].ud[0] = sp(0x110);
            r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getRotationPtr, call.ram, DC_MEMBER(CCharacter, vtable, call.ram, r[18].uw[0] + 0xa0) + 0x58));
            if (call.callGuest(8, r[25].uw[0], 0x197dd4)) // its turn (virtual)
                return;
        L197dd4:
            if (normalise(0x100, 0x18b510, 0x197de4))
                return;
        L197de4:
            if (normalise(0x110, 0x18b5b0, 0x197df4)) // GetLocalRot
                return;
        L197df4:
            r[4].ud[0] = sp(0x80);
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = sx(0x29b1a0);
            r[6].ud[0] = sx(w.edEventDebugChara);
            r[7].ud[0] = sx(word(call, r[17].uw[0]));
            if (call.callGuest(8, 0x105058, 0x197e10)) // sprintf
                return;
        L197e10:
            if (print(0x197e1c))
                return;
        L197e1c:
            if (vectorPrint(0x29b1c0, 0x100, 0x197e30))
                return;
        L197e30:
            if (vectorPrint(0x29b1c8, 0x110, 0x197e44))
                return;
        L197e44:
            f[12] = DC_FIELD(CCharacter, ambientAddR, call.ram, r[18].uw[0]);
            if (toDouble(0x197e50))
                return;
        L197e50:
            r[20] = r[2];
            f[12] = DC_FIELD(CCharacter, ambientAddG, call.ram, r[18].uw[0]);
            if (toDouble(0x197e60))
                return;
        L197e60:
            r[19] = r[2];
            f[12] = DC_FIELD(CCharacter, ambientAddB, call.ram, r[18].uw[0]);
            if (toDouble(0x197e70))
                return;
        L197e70:
            r[17] = r[2];
            f[12] = DC_FIELD(CCharacter, ambientAlpha, call.ram, r[18].uw[0]);
            if (toDouble(0x197e80))
                return;
        L197e80:
            r[6] = r[20];
            r[7] = r[19];
            r[8] = r[17];
            r[9] = r[2];
            if (format(0x29b1d0, 0x197ea4))
                return;
        L197ea4:
            if (print(0x197eb0))
                return;
        L197eb0:
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = sx(0x29b1f0);
            if (call.callGuest(8, 0x170510, 0x197ec0))
                return;
        L197ec0:
            if (normalise(0x60, 0x18b510, 0x197ed0))
                return;
        L197ed0:
            if (normalise(0x70, 0x18b510, 0x197ee0))
                return;
        L197ee0:
            if (vectorPrint(0x29b1c0, 0x60, 0x197ef4))
                return;
        L197ef4:
            if (vectorPrint(0x29b1f8, 0x70, 0x197f08))
                return;
        L197f08:
            r[4] = r[16];
            if (call.callGuest(8, 0x124b40, 0x197f14)) // the camera's distance (f0)
                return;
        L197f14:
            local(call, 0x118) = 0;
            local(call, 0x110) = 0;
            r[16].ud[0] = sp(0x114);
            word(call, r[16].uw[0]) = f[0];
            if (normalise(0x110, 0x18b5b0, 0x197f34))
                return;
        L197f34:
            f[12] = word(call, r[16].uw[0]);
            if (toDouble(0x197f40))
                return;
        L197f40:
            r[6] = r[2];
            if (format(0x29b200, 0x197f58))
                return;
        L197f58:
            if (print(0x197f64))
                return;
        L197f64:
            r[16].ud[0] = sp(0x64);
            f[1] = word(call, r[16].uw[0]);
            r[17].ud[0] = sp(0x74);
            f[0] = word(call, r[17].uw[0]);
            f[12] = bozo::fsub(call.ctx, f[1], f[0]);
            if (toDouble(0x197f80))
                return;
        L197f80:
            r[6] = r[2];
            if (format(0x29b210, 0x197f98))
                return;
        L197f98:
            if (print(0x197fa4))
                return;
        L197fa4:
            word(call, r[16].uw[0]) = 0;
            word(call, r[17].uw[0]) = 0;
            r[4].ud[0] = sp(0x60);
            r[5].ud[0] = sp(0x70);
            if (call.callGuest(8, 0x123590, 0x197fbc)) // the distance
                return;
        L197fbc:
            f[12] = f[0];
            if (toDouble(0x197fc8))
                return;
        L197fc8:
            r[6] = r[2];
            if (format(0x29b230, 0x197fe0))
                return;
        L197fe0:
            if (print(0x197fec))
                return;
        L197fec:
            if (call.callGuest(8, 0x12d990, 0x197ff4)) // MGGetProjection
                return;
        L197ff4:
            f[12] = f[0];
            if (toDouble(0x198000))
                return;
        L198000:
            r[6] = r[2];
            if (format(0x29b250, 0x198018))
                return;
        L198018:
            if (print(0x198024))
                return;
        L198024:
            if (call.callGuest(8, 0x170320, 0x19802c))
                return;
        L19802c:
            if (pad(0x100, 0x198040))
                return;
        L198040:
            if (r[2].ud[0] != 0 && call.callGuest(8, 0x170350, 0x198050))
                return;
        L198050:
            if (pad(0x1000, 0x198064))
                return;
        L198064:
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = sx(w.edEventDebugMode - 1);
                w.edEventDebugMode = r[2].uw[0];
            }
            if (pad(0x4000, 0x19808c))
                return;
        L19808c:
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = sx(w.edEventDebugMode + 1);
                w.edEventDebugMode = r[2].uw[0];
            }
            r[2].ud[0] = sx(w.edEventDebugMode);
            if (sd(r[2].ud[0]) < 0)
            {
                r[2].ud[0] = 2;
                w.edEventDebugMode = 2;
            }
            r[2].ud[0] = sx(w.edEventDebugMode);
            r[1].ud[0] = sd(r[2].ud[0]) < 3 ? 1 : 0;
            if (r[1].ud[0] == 0)
                w.edEventDebugMode = 0;
            if (projection() && call.callGuest(8, 0x12d960, 0x1980f0)) // MGSetProjection
                return;
        L1980f0:
            if (background() && call.callGuest(8, 0x12e090, 0x198140)) // MGSetBGColor
                return;
        L198140:
            r[2] = {};
            goto out;
        }
        r[2].ud[0] = sx(w.edEventPaused);
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = 1;
            w.edPaused = 1;
            world().charaStepHold = 1;
            world().texAnimeStopped = 1;
            if (call.callGuest(8, 0x165ce0, 0x198170))
                return;
        L198170:
            r[2].ud[0] = 1;
            gpWord(call, -0x7470) = 1;
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = sx(0x1cbc540);
            r[5].ud[0] = 0x40;
            if (call.callGuest(8, 0x12b8b0, 0x19818c)) // the pad's press
                return;
        L19818c:
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = sx(w.edScriptMenu);
                if (r[2].ud[0] == 0)
                {
                    if (call.callGuest(8, 0x159c00, 0x1981a8))
                        return;
                L1981a8:
                    if (call.callGuest(8, 0x13eec0, 0x1981b0)) // BreakReadBG
                        return;
                L1981b0:
                    if (call.callGuest(8, 0x1977e0, 0x1981b8)) // EdEventSkip
                        return;
                L1981b8:
                    if (call.callGuest(8, 0x18a2b0, 0x1981c0)) // EdEventPause
                        return;
                }
            }
        L1981c0:
            if (projection() && call.callGuest(8, 0x12d960, 0x1981e8))
                return;
        L1981e8:
            if (background() && call.callGuest(8, 0x12e090, 0x198238))
                return;
        L198238:
            if (pad(0x20, 0x19824c))
                return;
        L19824c:
            if (r[2].ud[0] != 0)
            {
                if (call.callGuest(8, 0x159c00, 0x19825c))
                    return;
            L19825c:
                if (call.callGuest(8, 0x18a2b0, 0x198264)) // EdEventPause
                    return;
            }
        L198264:
            r[2] = {};
            goto out;
        }
        w.edPaused = 0;
        r[2].ud[0] = sx(w.edEventFieldShown);
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = 1;
            world().charaStepHold = 1;
            world().texAnimeStopped = 1;
            if (call.callGuest(8, 0x165ce0, 0x198294))
                return;
        L198294:
            r[2].ud[0] = 1;
            gpWord(call, -0x7470) = 1;
        }
        else
        {
            world().charaStepHold = 0;
            world().texAnimeStopped = 0;
            if (call.callGuest(8, 0x165cf0, 0x1982b4))
                return;
        L1982b4:
            gpWord(call, -0x7470) = 0;
        }
        if (call.callGuest(8, 0x13ece0, 0x1982c0))
            return;
    L1982c0:
        r[1].ud[0] = 0x1d40000;
        edEventInfo(call.ram).camera = r[16].uw[0];
        r[1].ud[0] = 0x1d40000;
        r[2].ud[0] = sx(edEventInfo(call.ram).word04);
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = 0x1d40000;
            r[4].ud[0] = sx(0x1d3d1e0);
            r[2].ud[0] = 0x1d40000;
            r[5].ud[0] = sx(0x1d3d1f0);
            if (call.callGuest(8, 0x18b360, 0x1982f0))
                return;
        }
    L1982f0:
        r[17] = {};
        goto messageTest;
        for (;;)
        {
        L1982fc:
            r[3].ud[0] = sx(r[17].uw[0] << 2);
            r[2].ud[0] = 0x1d40000;
            r[2].ud[0] = sx(0x1d3d3d0u + r[3].uw[0]);
            r[4].ud[0] = sx(DC_ELEMENT(EdEventInfo, mesWin, call.ram, r[2].uw[0]));
            if (r[4].ud[0] != 0 && call.callGuest(8, 0x14dd90, 0x198320)) // ClsMes::Step
                return;
        L198320:
            r[17].ud[0] = sx(r[17].uw[0] + 1);
        messageTest:
            r[2].ud[0] = sd(r[17].ud[0]) < 8 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1982fc))
                return;
        }
        r[1].ud[0] = 0x1d50000;
        r[2].ud[0] = sx(sceneData(call.ram).rootFrame);
        if (r[2].ud[0] != 0)
        {
            r[1].ud[0] = 0x1d50000;
            f[0] = sceneData(call.ram).motionOverride;
            r[1].ud[0] = 0x1d50000;
            sceneData(call.ram).motionNo = 0;
            r[1].ud[0] = 0x1d50000;
            sceneData(call.ram).motionFlags = 0;
            r[1].ud[0] = 0x1d50000;
            sceneData(call.ram).motionOverride = 0xbf800000;
            r[1].ud[0] = 0x1d50000;
            sceneData(call.ram).motionOverride = f[0];
            r[2].ud[0] = 0x1d50000;
            r[4].ud[0] = sx(0x1d48fb0);
            if (call.callGuest(8, 0x138530, 0x19837c)) // CCharacter::Step: the partner
                return;
        }
    L19837c:
        r[2].ud[0] = sx(w.edScriptMenu);
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = sx(0xffffffff);
            w.edEventMenuStep = r[2].uw[0];
            if (call.callGuest(8, 0x1977b0, 0x198398)) // EdResumeEvent
                return;
        L198398:
            r[4].ud[0] = sx(w.edScriptMenu);
            if (r[4].ud[0] == 0)
                goto L1984f8;
            w.edEventMenuStep = 0;
            if (call.callGuest(8, 0x172cd0, 0x1983b0)) // EdInitMenu
                return;
        L1983b0:
            if (r[2].ud[0] == 0)
                w.edScriptMenu = 0;
            r[2].ud[0] = 1;
            w.edEventFieldShown = 1;
        }
        else
        {
            r[3].ud[0] = sx(w.edEventMenuStep);
            r[2].ud[0] = 2;
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = 1;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    if (r[3].ud[0] != 0)
                        goto L1984f8;
                    w.edEventFieldShown = r[2].uw[0];
                    r[2].ud[0] = 0x1c70000;
                    r[4].ud[0] = sx(0x1c75870);
                    r[2].ud[0] = 0x2a0000;
                    r[5].ud[0] = sx(0x29b268);
                    r[6].ud[0] = sx(0xffffffff);
                    if (call.callGuest(8, 0x1312d0, 0x198418))
                        return;
                L198418:
                    r[1].ud[0] = 0x1d40000;
                    r[4].ud[0] = sx(edEventInfo(call.ram).camera);
                    r[5] = r[2];
                    if (call.callGuest(8, 0x172d30, 0x19842c)) // the menu's window
                        return;
                L19842c:
                    if (r[2].ud[0] == 0)
                        goto L1984f8;
                    r[2].ud[0] = 1;
                    w.edEventMenuStep = 1;
                    w.edEventFieldShown = 0;
                    r[2].ud[0] = sx(0xffffffff);
                    world().mapEscape = r[2].uw[0];
                    goto L1984f8;
                }
            }
            if (call.callGuest(8, 0x178120, 0x198458)) // EdDrawOffAll
                return;
        L198458:
            if (call.callGuest(8, 0x172f80, 0x198460)) // the menu's frame: true once over
                return;
        L198460:
            if (r[2].ud[0] != 0)
            {
                r[3].ud[0] = sx(w.edScriptMenu);
                r[2].ud[0] = 7;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    r[2].ud[0] = 6;
                    if (r[3].ud[0] == r[2].ud[0])
                        goto closed;
                    r[2].ud[0] = 9;
                    if (r[3].ud[0] != r[2].ud[0])
                    {
                        r[2].ud[0] = 5;
                        if (r[3].ud[0] != r[2].ud[0])
                        {
                            goto closed;
                        }
                    }
                    if (call.callGuest(8, 0x172c80, 0x1984ac)) // EdGetUseItem
                        return;
                L1984ac:
                    r[3].ud[0] = sx(w.edUseItemRecord);
                    if (r[3].ud[0] != 0)
                        DC_MEMBER(ScriptStackData, value, call.ram, r[3].uw[0] + 4) = r[2].uw[0];
                    w.edUseItemRecord = 0;
                }
                else
                {
                    r[3].ud[0] = sx(w.edWorldMapResult);
                    if (r[3].ud[0] != 0)
                    {
                        r[2].ud[0] = sx(world().mapEscape);
                        r[2].ud[0] = sx(r[2].uw[0] + 1);
                        DC_MEMBER(ScriptStackData, value, call.ram, r[3].uw[0] + 4) = r[2].uw[0];
                    }
                    w.edWorldMapResult = 0;
                }
            closed:
                w.edScriptMenu = 0;
                if (call.callGuest(8, 0x178130, 0x1984f0)) // EdDrawOnAll
                    return;
            L1984f0:
                if (call.callGuest(8, 0x172f30, 0x1984f8)) // EdExitMenu
                    return;
            }
        }
    L1984f8:
        r[17] = {};
        goto tenTest;
        for (;;)
        {
        L198504:
            r[3].ud[0] = sx(((((r[17].uw[0] << 1) + r[17].uw[0]) << 2) + r[17].uw[0]) << 4);
            r[2].ud[0] = 0x1d40000;
            r[2].ud[0] = sx(0x1d41150);
            r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            if (call.callGuest(8, 0x1554a0, 0x19852c))
                return;
        L19852c:
            r[17].ud[0] = sx(r[17].uw[0] + 1);
        tenTest:
            r[2].ud[0] = sd(r[17].ud[0]) < 10 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x198504))
                return;
        }
        r[17] = {};
        goto sixteenTest;
        for (;;)
        {
        L198548:
            r[3].ud[0] = sx(((r[17].uw[0] << 3) + r[17].uw[0]) << 4);
            r[2].ud[0] = 0x1d40000;
            r[2].ud[0] = sx(0x1d3e5a0);
            r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            if (call.callGuest(8, 0x1661e0, 0x198568))
                return;
        L198568:
            r[17].ud[0] = sx(r[17].uw[0] + 1);
        sixteenTest:
            r[2].ud[0] = sd(r[17].ud[0]) < 16 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x198548))
                return;
        }
        r[1].ud[0] = 0x1d40000;
        r[17].ud[0] = sx(edEventInfo(call.ram).result);
        if (sd(r[17].ud[0]) > 0)
        {
            if (call.callGuest(8, 0x197a50, 0x198590)) // EdEventFinish
                return;
        L198590:
            if (padCall(0x12b8f0, 0x1985a0)) // AutoRepeatOff
                return;
        L1985a0:
            if (padCall(0x12b930, 0x1985b0)) // MenuModeOff
                return;
        }
    L1985b0:
        if (projection() && call.callGuest(8, 0x12d960, 0x1985d8))
            return;
    L1985d8:
        if (background() && call.callGuest(8, 0x12e090, 0x198628))
            return;
    L198628:
        if (r[16].ud[0] != 0)
        {
            r[4].ud[0] = sx(world().edFollowChara);
            if (r[4].ud[0] != 0)
            {
                r[5].ud[0] = sp(0x120);
                r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getPositionPtr, call.ram, DC_FIELD(CCharacter, vtable, call.ram, r[4].uw[0]) + 0xa0));
                if (call.callGuest(8, r[25].uw[0], 0x198650)) // its position (virtual)
                    return;
            L198650:
                raised(world().edFollowChara, 0x120);
                if (call.callGuest(8, 0x124ae0, 0x19867c)) // the camera's position
                    return;
            }
        L19867c:
            r[4].ud[0] = sx(w.edCamRefChara);
            if (r[4].ud[0] != 0)
            {
                r[2].ud[0] = 0x270000;
                r[2].ud[0] = sx(0x26a600);
                r[5].ud[0] = sp(0x130);
                lq(call.ram, r[2].uw[0], &r[2]);
                sq(call.ram, r[5].uw[0], &r[2]);
                r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getPositionPtr, call.ram, DC_FIELD(CCharacter, vtable, call.ram, r[4].uw[0]) + 0xa0));
                if (call.callGuest(8, r[25].uw[0], 0x1986ac))
                    return;
            L1986ac:
                r[4].ud[0] = sp(0x130);
                r[5] = r[4];
                r[2].ud[0] = 0x1d40000;
                r[6].ud[0] = sx(0x1d3ef80);
                if (call.callGuest(8, 0x1217a0, 0x1986c4)) // by the world matrix
                    return;
            L1986c4:
                raised(w.edCamRefChara, 0x130);
                if (call.callGuest(8, 0x124350, 0x1986f0)) // SetRef(x, y, z)
                    return;
            }
        L1986f0:
            r[4].ud[0] = sx(w.edCamRefObject);
            if (r[4].ud[0] != 0)
            {
                r[5].ud[0] = sp(0x140);
                if (call.callGuest(8, 0x18a9e0, 0x198708)) // get_obj_world_pos
                    return;
            L198708:
                r[4].ud[0] = sp(0x140);
                r[5] = r[4];
                r[2].ud[0] = 0x1d40000;
                r[6].ud[0] = sx(0x1d3ef80);
                if (call.callGuest(8, 0x1217a0, 0x198720))
                    return;
            L198720:
                r[4] = r[16];
                f[12] = local(call, 0x140);
                f[13] = local(call, 0x144);
                f[14] = local(call, 0x148);
                if (call.callGuest(8, 0x124350, 0x198738))
                    return;
            }
        L198738:
            r[4].ud[0] = sx(w.edCamPosObject);
            if (r[4].ud[0] != 0)
            {
                r[5].ud[0] = sp(0x150);
                if (call.callGuest(8, 0x18a9e0, 0x198750))
                    return;
            L198750:
                if (camera(0x124290, 0x150, 0x198760))
                    return;
            }
        }
    L198760:
        if (r[17].ud[0] == 0)
        {
            r[1].ud[0] = 0x1d50000;
            r[2].ud[0] = sx(edEventScript(call.ram).finished);
            if (r[2].ud[0] != 0)
            {
                if (call.callGuest(8, 0x197a50, 0x198780)) // EdEventFinish
                    return;
            L198780:
                if (padCall(0x12b8f0, 0x198790))
                    return;
            L198790:
                if (padCall(0x12b930, 0x1987a0))
                    return;
            L1987a0:
                r[17].ud[0] = 1;
            }
        }
        r[2] = r[17];
    out:
        call.close(0x160, saves);
    }
    DC_RESUMES(0x197ad0, 0x197b3c, 0x197b74, 0x197b84, 0x197bbc, 0x197bcc, 0x197bdc, 0x197bec, 0x197c00, 0x197c10,
               0x197c20, 0x197c30, 0x197c4c, 0x197c94, 0x197cec, 0x197d20, 0x197d34, 0x197d70, 0x197dbc, 0x197dd4,
               0x197de4, 0x197df4, 0x197e10, 0x197e1c, 0x197e30, 0x197e44, 0x197e50, 0x197e60, 0x197e70, 0x197e80,
               0x197ea4, 0x197eb0, 0x197ec0, 0x197ed0, 0x197ee0, 0x197ef4, 0x197f08, 0x197f14, 0x197f34, 0x197f40,
               0x197f58, 0x197f64, 0x197f80, 0x197f98, 0x197fa4, 0x197fbc, 0x197fc8, 0x197fe0, 0x197fec, 0x197ff4,
               0x198000, 0x198018, 0x198024, 0x19802c, 0x198040, 0x198050, 0x198064, 0x19808c, 0x1980f0, 0x198140,
               0x198170, 0x19818c, 0x1981a8, 0x1981b0, 0x1981b8, 0x1981c0, 0x1981e8, 0x198238, 0x19824c, 0x19825c,
               0x198264, 0x198294, 0x1982b4, 0x1982c0, 0x1982f0, 0x1982fc, 0x198320, 0x19837c, 0x198398, 0x1983b0,
               0x198418, 0x19842c, 0x198458, 0x198460, 0x1984ac, 0x1984f0, 0x1984f8, 0x198504, 0x19852c, 0x198548,
               0x198568, 0x198590, 0x1985a0, 0x1985b0, 0x1985d8, 0x198628, 0x198650, 0x19867c, 0x1986ac, 0x1986c4,
               0x1986f0, 0x198708, 0x198720, 0x198738, 0x198750, 0x198760, 0x198780, 0x198790, 0x1987a0);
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
            w.edTalkVariant = at_1046f8() % 3;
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
            if (*Pointer<uint32_t>((((edTalkInfo << 3) + edTalkInfo) << 4) + edEventInfo().villagerInfo + 104))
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
    DC_ROUTINE(0x1989d0, "EdEventSpriteDraw__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0xa0}, {30, 0x90}, {23, 0x80}, {22, 0x70},
                                                                    {21, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30},
                                                                    {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x198a24: goto L198a24;
        case 0x198a8c: goto L198a8c;
        case 0x198a9c: goto L198a9c;
        case 0x198b18: goto L198b18;
        case 0x198b30: goto L198b30;
        case 0x198b40: goto L198b40;
        case 0x198b74: goto L198b74;
        case 0x198b9c: goto L198b9c;
        case 0x198bac: goto L198bac;
        case 0x198be8: goto L198be8;
        case 0x198a18: goto L198a18;
        case 0x198a08: goto L198a08;
        case 0x198c10: goto L198c10;
        case 0x198c28: goto L198c28;
        case 0x198c38: goto L198c38;
        default: break;
        }
        call.open(0xd0, saves);
        r[16].ud[0] = 0x2d;
        goto L198bfc;
        for (;;)
        {
        L198a08:
            r[17] = {};
            r[18] = {};
            goto L198bec;
        L198a18:
            r[4] = r[18];
            if (call.callGuest(8, 0x18a150, 0x198a24)) // GetSprite
                return;
        L198a24:
            r[19] = r[2];
            if (r[19].ud[0] != 0)
            {
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(EdSprite, textured, call.ram, r[19].uw[0])));
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(EdSprite, shown, call.ram, r[19].uw[0])));
                    if (r[2].ud[0] != 0)
                    {
                        r[21].ud[0] = sx(call.sp() + 0xbc);
                        DC_MEMBER(IntRect, h, call.ram, r[21].uw[0]) = 0;
                        r[20].ud[0] = sx(call.sp() + 0xb8);
                        DC_MEMBER(IntRect, w, call.ram, r[20].uw[0]) = 0;
                        r[2].ud[0] = sx(call.sp() + 0xb4);
                        DC_MEMBER(IntRect, y, call.ram, r[2].uw[0]) = 0;
                        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xb0) = 0;
                        r[22].ud[0] = sx(call.sp() + 0xcc);
                        DC_MEMBER(IntRect, h, call.ram, r[22].uw[0]) = 0;
                        r[23].ud[0] = sx(call.sp() + 0xc8);
                        DC_MEMBER(IntRect, w, call.ram, r[23].uw[0]) = 0;
                        r[30].ud[0] = sx(call.sp() + 0xc4);
                        DC_MEMBER(IntRect, y, call.ram, r[30].uw[0]) = 0;
                        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xc0) = 0;
                        f[12] = DC_FIELD(EdSprite, x, call.ram, r[19].uw[0]);
                        if (call.callGuest(8, 0x1110b0, 0x198a8c)) // fptosi
                            return;
                    L198a8c:
                        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xb0) = r[2].uw[0];
                        f[12] = DC_FIELD(EdSprite, y, call.ram, r[19].uw[0]);
                        if (call.callGuest(8, 0x1110b0, 0x198a9c)) // fptosi
                            return;
                    L198a9c:
                        r[3].ud[0] = sx(call.sp() + 0xb4);
                        DC_MEMBER(IntRect, y, call.ram, r[3].uw[0]) = r[2].uw[0];
                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(EdSprite, width, call.ram, r[19].uw[0])));
                        DC_MEMBER(IntRect, w, call.ram, r[20].uw[0]) = r[2].uw[0];
                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(EdSprite, height, call.ram, r[19].uw[0])));
                        DC_MEMBER(IntRect, h, call.ram, r[21].uw[0]) = r[2].uw[0];
                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(EdSprite, texU, call.ram, r[19].uw[0])));
                        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xc0) = r[2].uw[0];
                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(EdSprite, texV, call.ram, r[19].uw[0])));
                        DC_MEMBER(IntRect, y, call.ram, r[30].uw[0]) = r[2].uw[0];
                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(EdSprite, texWidth, call.ram, r[19].uw[0])));
                        DC_MEMBER(IntRect, w, call.ram, r[23].uw[0]) = r[2].uw[0];
                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(EdSprite, texHeight, call.ram, r[19].uw[0])));
                        DC_MEMBER(IntRect, h, call.ram, r[22].uw[0]) = r[2].uw[0];
                        r[2].ud[0] = sx(DC_MEMBER(IntRect, w, call.ram, r[20].uw[0]));
                        if (sd(r[2].ud[0]) < 0)
                        {
                            r[2].ud[0] = sx(DC_MEMBER(IntRect, w, call.ram, r[23].uw[0]));
                            DC_MEMBER(IntRect, w, call.ram, r[20].uw[0]) = r[2].uw[0];
                        }
                        r[2].ud[0] = sx(DC_MEMBER(IntRect, h, call.ram, r[21].uw[0]));
                        if (sd(r[2].ud[0]) < 0)
                        {
                            r[2].ud[0] = sx(DC_MEMBER(IntRect, h, call.ram, r[22].uw[0]));
                            DC_MEMBER(IntRect, h, call.ram, r[21].uw[0]) = r[2].uw[0];
                        }
                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(EdSprite, texture.group, call.ram, r[19].uw[0])));
                        if (r[2].ud[0] == r[16].ud[0])
                        {
                            if (r[17].ud[0] == 0)
                            {
                                if (call.callGuest(8, 0x12e280, 0x198b18)) // GetVif1Packet
                                    return;
                            L198b18:
                                r[3].ud[0] = 0x1c70000;
                                r[4].ud[0] = 0x1c75870;
                                r[5] = r[2];
                                r[6] = r[16];
                                if (call.callGuest(8, 0x133070, 0x198b30)) // CTextureManager::ReloadTexture
                                    return;
                            L198b30:
                                r[17].ud[0] = 1;
                            }
                            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(EdSprite, bilinear, call.ram, r[19].uw[0])));
                            if (call.callGuest(8, 0x15bc10, 0x198b40)) // setbilinear
                                return;
                        L198b40:
                            DC_FIELD(EdSprite, x, call.ram, r[19].uw[0]) = bozo::fadd(call.ctx, DC_FIELD(EdSprite, x, call.ram, r[19].uw[0]), DC_FIELD(EdSprite, stepX, call.ram, r[19].uw[0]));
                            f[1] = DC_FIELD(EdSprite, stepY, call.ram, r[19].uw[0]);
                            f[0] = bozo::fadd(call.ctx, DC_FIELD(EdSprite, y, call.ram, r[19].uw[0]), f[1]);
                            DC_FIELD(EdSprite, y, call.ram, r[19].uw[0]) = f[0];
                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(EdSprite, rotated, call.ram, r[19].uw[0])));
                            if (r[2].ud[0] == 0)
                            {
                                if (call.callGuest(8, 0x12e280, 0x198b74)) // GetVif1Packet
                                    return;
                            L198b74:
                                r[8].ud[0] = static_cast<uint8_t>(DC_FIELD(EdSprite, red, call.ram, r[19].uw[0]));
                                r[9].ud[0] = static_cast<uint8_t>(DC_FIELD(EdSprite, green, call.ram, r[19].uw[0]));
                                r[10].ud[0] = static_cast<uint8_t>(DC_FIELD(EdSprite, blue, call.ram, r[19].uw[0]));
                                r[11].ud[0] = static_cast<uint8_t>(DC_FIELD(EdSprite, alpha, call.ram, r[19].uw[0]));
                                r[4] = r[2];
                                r[5].ud[0] = sx(r[19].uw[0] + 0x38);
                                r[6].ud[0] = sx(call.sp() + 0xb0);
                                r[7].ud[0] = sx(call.sp() + 0xc0);
                                if (call.callGuest(8, 0x15c630, 0x198b9c)) // set2DSprite
                                    return;
                            L198b9c:
                                goto L198be8;
                            }
                            if (call.callGuest(8, 0x12e280, 0x198bac)) // GetVif1Packet
                                return;
                        L198bac:
                            r[3].ud[0] = static_cast<uint8_t>(DC_FIELD(EdSprite, blue, call.ram, r[19].uw[0]));
                            DC_MEMBER(StackArgs, arg9, call.ram, call.sp()) = r[3].ud[0];
                            r[3].ud[0] = static_cast<uint8_t>(DC_FIELD(EdSprite, alpha, call.ram, r[19].uw[0]));
                            DC_MEMBER(StackArgs, arg10, call.ram, call.sp() + 0x8) = r[3].ud[0];
                            r[8].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(EdSprite, pivotX, call.ram, r[19].uw[0])));
                            r[9].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(EdSprite, pivotY, call.ram, r[19].uw[0])));
                            r[10].ud[0] = static_cast<uint8_t>(DC_FIELD(EdSprite, red, call.ram, r[19].uw[0]));
                            r[11].ud[0] = static_cast<uint8_t>(DC_FIELD(EdSprite, green, call.ram, r[19].uw[0]));
                            r[4] = r[2];
                            r[5].ud[0] = sx(r[19].uw[0] + 0x38);
                            r[6].ud[0] = sx(call.sp() + 0xb0);
                            r[7].ud[0] = sx(call.sp() + 0xc0);
                            f[12] = DC_FIELD(EdSprite, angle, call.ram, r[19].uw[0]);
                            if (call.callGuest(8, 0x15ead0, 0x198be8)) // set2DSpriteRot
                                return;
                        }
                    }
                }
            L198be8:
                r[18].ud[0] = sx(r[18].uw[0] + 0x1);
            L198bec:
                r[2].ud[0] = sd(r[18].ud[0]) < 16 ? 1 : 0;
                if (r[2].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x198a18))
                        return;
                    goto L198a18;
                }
            }
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L198bfc:
            r[1].ud[0] = sd(r[16].ud[0]) < 50 ? 1 : 0;
            if (r[1].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x198a08))
                return;
        }
        if (call.callGuest(8, 0x12e280, 0x198c10)) // GetVif1Packet
            return;
    L198c10:
        r[3].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5] = r[2];
        r[6].ud[0] = 0x2d;
        if (call.callGuest(8, 0x133070, 0x198c28)) // CTextureManager::ReloadTexture
            return;
    L198c28:
        r[2].ud[0] = 0x1d50000;
        r[4].ud[0] = 0x1d48e70;
        if (call.callGuest(8, 0x12ba20, 0x198c38)) // CSpriteTable::DrawTable
            return;
    L198c38:
        r[2].ud[0] = 1;
    out:
        call.close(0xd0, saves);
    }
    DC_RESUMES(0x1989d0, 0x198a24, 0x198a8c, 0x198a9c, 0x198b18, 0x198b30, 0x198b40, 0x198b74, 0x198b9c, 0x198bac,
               0x198be8, 0x198a18, 0x198a08, 0x198c10, 0x198c28, 0x198c38);

    // void EdEventBackSpriteDraw(): the town editor's event background picture drawn.
    DC_FUNCTION(0x198c70, "EdEventBackSpriteDraw__Fv", int, EdEventBackSpriteDraw, ())
    {
        CTextureManager_ReloadTexture(0x1c75870, GetVif1Packet(), 46);
        CSpriteTable_DrawTable(0x1d48f10);
        return 1;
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
            Member(ObjAnimeSeq, type, uint32_t((((i << 3) + i) << 4) + 0x1d3e5b0)) = -1;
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
            return (((a0 << 3) - a0) << 3) + 0x1d3d620;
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
        at_103568(objHandle.address, 0, 56);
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
        at_103568(objHandle.address, 0, 56);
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
        at_103568(objHandle.address, 0, 56);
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
    DC_FUNCTION(0x197a50, "EdEventFinish__Fv", int, EdEventFinish, ())
    {
        edEventInfo().drawBack = 0;
        edEventInfo().drawShadow = 0;
        edEventInfo().screenFilter = 0;
        edEventInfo().lightChanged = 0;
        edEventInfo().windW = Float(-1.0f).bits;
        CFrame_DeleteReference(Pointer<CCharacter>(edEventInfo().player)->rootFrame);
        int partFrame = Pointer<CCharacter>(edEventInfo().player)->partFrame;
        if (!partFrame)
            return 1;
        CFrame_DeleteReference(partFrame);
        return 1;
    }
}
