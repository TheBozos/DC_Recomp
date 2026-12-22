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
    DC_ROUTINE(0x184a50, "EdEventPointCpPoly__FPfP14ED_EVENT_POINTiP6CCPolyf", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &fu = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x80}, {22, 0x70}, {21, 0x60}, {20, 0x50},
                                                                    {19, 0x40}, {18, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x184ab8: goto object;
        case 0x184ae0: goto anime;
        case 0x184b04: goto array1;
        case 0x184b28: goto array2;
        case 0x184b4c: goto array3;
        case 0x184b64: goto made;
        case 0x184b88: goto point;
        case 0x184ba8: goto ranged;
        case 0x184bc0: goto pos;
        case 0x184bd0: goto turn;
        case 0x184bec: goto part;
        case 0x184c08: goto placed;
        case 0x184c2c: goto placed;
        case 0x184c40: goto put;
        case 0x184c58: goto picked;
        default: break;
        }
        call.open(0xb0, saves);
        word(call, call.sp()) = fu[20];
        r[19] = r[4], r[18] = r[5], r[17] = r[6], r[16] = r[7];
        fu[20] = fu[12];
        r[1].ud[0] = 0x1d20000;
        r[20].ud[0] = sx(world().edExchangeInfo.word0C); // the map's parts
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(world().edEventPolyMade)));
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = 0x3f800000;
            fu[12] = 0x3f800000;
            r[2].ud[0] = 0x1d40000;
            r[4].ud[0] = sx(kChara);
            if (call.callGuest(8, 0x157010, 0x184ab8)) // CObject::CObject(float)
                return;
        object:
            r[2].ud[0] = 0x2a0000;
            r[1].ud[0] = 0x1d40000;
            word(call, kChara + 0xa0) = 0x2a12b0;
            r[2].ud[0] = 0x1d40000;
            r[4].ud[0] = sx(kChara + 0xdc);
            r[5] = r[0];
            r[6] = r[0];
            if (call.callGuest(8, 0x167870, 0x184ae0)) // CTextureAnime::CTextureAnime
                return;
        anime:
            r[2].ud[0] = 0x1d40000;
            r[4].ud[0] = sx(kChara + 0x420);
            r[2].ud[0] = 0x140000;
            r[5].ud[0] = sx(0x143610);
            r[6] = r[0];
            r[7].ud[0] = 0x80;
            r[8].ud[0] = 8;
            if (call.callGuest(8, kConstructArray, 0x184b04))
                return;
        array1:
            r[2].ud[0] = 0x1d40000;
            r[4].ud[0] = sx(kChara + 0x820);
            r[2].ud[0] = 0x140000;
            r[5].ud[0] = sx(0x143610);
            r[6] = r[0];
            r[7].ud[0] = 0x80;
            r[8].ud[0] = 8;
            if (call.callGuest(8, kConstructArray, 0x184b28))
                return;
        array2:
            r[2].ud[0] = 0x1d40000;
            r[4].ud[0] = sx(kChara + 0xd00);
            r[2].ud[0] = 0x150000;
            r[5].ud[0] = sx(0x156b60);
            r[6] = r[0];
            r[7].ud[0] = 0x30;
            r[8].ud[0] = 2;
            if (call.callGuest(8, kConstructArray, 0x184b4c))
                return;
        array3:
            r[2].ud[0] = 0x1d40000;
            r[4].ud[0] = sx(kChara);
            r[25].ud[0] = sx(word(call, word(call, r[4].uw[0] + 0xa0) + 0xc4));
            if (call.callGuest(8, r[25].uw[0], 0x184b64)) // its virtual +0xC4
                return;
        made:
            r[2].ud[0] = 1;
            world().edEventPolyMade = 1;
        }
        r[2].ud[0] = 0x40400000;
        r[1].ud[0] = 0x1d40000;
        word(call, kChara + 0xb0) = 0x40400000;
        r[22] = r[0];
        r[21] = r[0];
        for (;;)
        {
            r[2].ud[0] = static_cast<int64_t>(r[21].ud[0]) < static_cast<int64_t>(r[17].ud[0]) ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x184b88))
                return;
        point:
            r[3].ud[0] = sx(word(call, r[18].uw[0] + 0x10));
            r[2].ud[0] = 2;
            if (r[3].ud[0] != r[2].ud[0])
                goto next;
            r[4] = r[18];
            fu[12] = fu[20];
            if (call.callGuest(8, 0x183a60, 0x184ba8)) // in range
                return;
        ranged:
            if (r[2].ud[0] == 0)
                goto next;
            r[4].ud[0] = sx(call.sp() + 0x90);
            r[5].ud[0] = sx(r[18].uw[0] + 0x50);
            if (call.callGuest(8, 0x121830, 0x184bc0)) // sceVu0CopyVector
                return;
        pos:
            r[4].ud[0] = sx(call.sp() + 0xa0);
            r[5].ud[0] = sx(r[18].uw[0] + 0x70);
            if (call.callGuest(8, 0x121830, 0x184bd0))
                return;
        turn:
            r[2].ud[0] = sx(word(call, r[18].uw[0] + 0x14));
            r[5].ud[0] = sx(word(call, r[18].uw[0] + 0xc));
            if (static_cast<int64_t>(r[5].ud[0]) >= 0)
            {
                r[4] = r[20];
                if (call.callGuest(8, 0x1a1880, 0x184bec)) // the map part by number
                    return;
            part:
                if (r[2].ud[0] == 0)
                    goto next;
                r[4] = r[2];
                r[5].ud[0] = sx(call.sp() + 0x90);
                r[6].ud[0] = sx(call.sp() + 0xa0);
                if (call.callGuest(8, 0x1838f0, 0x184c08)) // GetPosRot
                    return;
            }
            else if (r[2].ud[0] != 0)
            {
                r[4] = r[2];
                r[5].ud[0] = sx(call.sp() + 0x90);
                r[6].ud[0] = sx(call.sp() + 0xa0);
                if (call.callGuest(8, 0x1838f0, 0x184c2c))
                    return;
            }
        placed:
            r[2].ud[0] = 0x1d40000;
            r[4].ud[0] = sx(kChara);
            r[5].ud[0] = sx(call.sp() + 0x90);
            if (call.callGuest(8, 0x1390e0, 0x184c40)) // CCharacter::SetPosition(float *)
                return;
        put:
            r[2].ud[0] = 0x1d40000;
            r[4].ud[0] = sx(kChara);
            r[5] = r[19];
            r[6] = r[16];
            if (call.callGuest(8, 0x156710, 0x184c58)) // CCharacter::PickUpPoly
                return;
        picked:
            r[22].ud[0] = sx(r[22].uw[0] + r[2].uw[0]);
        next:
            r[21].ud[0] = sx(r[21].uw[0] + 1);
            r[18].ud[0] = sx(r[18].uw[0] + 0x90);
        }
        r[2] = r[22];
        fu[20] = word(call, call.sp());
        call.close(0xb0, saves);
    }
    DC_RESUMES(0x184a50, 0x184ab8, 0x184ae0, 0x184b04, 0x184b28, 0x184b4c, 0x184b64, 0x184b88, 0x184ba8, 0x184bc0,
               0x184bd0, 0x184bec, 0x184c08, 0x184c2c, 0x184c40, 0x184c58);
    // void EdEventPointDraw(ED_EVENT_POINT *points, int count, float range): nothing while edMapFlag[0] is set. The
    // marker's turn steps by gp - 0x7D6C (0.05), less 2 pi past pi; the twinkle's size, past 1, goes back to 0 with a
    // wait of 10 to 29 frames (rand % 20 + 10), and once the wait is spent grows by gp - 0x7D70 (0.3) a frame; the wait
    // counts down. Each point (0x90 apart) in range (CheckEventPoint) of kind 2, or of kind 3 with a count
    // (+ 0x20), is placed at its position and turn (+ 0x50, + 0x70), moved with its map object (+ 0x14, or the map's
    // part + 0xC from 0x1D19BBC's ground when that is not negative). Kind 2: the marker model (0x1D19BC0) put there,
    // turned to the point's yaw and drawn. Kind 3: the sprite (0x1D19BC4) put there, 2 x the size wide and the size
    // high, its + 4 up by 1, and drawn.
    DC_ROUTINE(0x184750, "EdEventPointDraw__FP14ED_EVENT_POINTif", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x70}, {21, 0x60}, {20, 0x50}, {19, 0x40},
                                                                    {18, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x18484c: goto waited;
        case 0x1848a0: goto point;
        case 0x1848b0: goto checked;
        case 0x1848f8: goto position;
        case 0x184908: goto turn;
        case 0x184924: goto part;
        case 0x184940: goto placed;
        case 0x184960: goto placed;
        case 0x184988: goto markerPlaced;
        case 0x1849a4: goto markerTurned;
        case 0x1849b0: goto sprite;
        case 0x1849d0: goto spritePlaced;
        case 0x184a10: goto next;
        default: break;
        }
        call.open(0xa0, saves);
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[21] = r[5];
        f[20] = f[12];
        r[3].ud[0] = sx(world().edMapFlag[0]);
        if (r[3].ud[0] != 0)
            goto out;
        r[1].ud[0] = 0x1d20000;
        r[16].ud[0] = sx(world().edExchangeInfo.word0C);
        r[17].ud[0] = sx(world().edExchangeInfo.word10);
        r[18].ud[0] = sx(world().edExchangeInfo.word14);
        r[19] = r[4];
        if (static_cast<int8_t>(w.edEventSpinStarted) == 0)
        {
            w.edEventSpin = 0;
            w.edEventSpinStarted = 1;
        }
        f[1] = bozo::fadd(call.ctx, w.edEventSpin, gpWord(call, -0x7d6c));
        w.edEventSpin = f[1];
        f[0] = gpWord(call, -0x7ed8); // pi
        call.leaveCondition(bozo::ps2f::le(f[1], f[0]));
        if (!bozo::ps2f::le(f[1], f[0]))
        {
            f[1] = w.edEventSpin;
            f[0] = gpWord(call, -0x7cd8); // 2 pi
            f[0] = bozo::fsub(call.ctx, f[1], f[0]);
            w.edEventSpin = f[0];
        }
        if (static_cast<int8_t>(w.edEventTwinkleStarted) == 0)
        {
            w.edEventTwinkle = 0;
            w.edEventTwinkleStarted = 1;
        }
        if (static_cast<int8_t>(w.edEventWaitStarted) == 0)
        {
            w.edEventWait = 0;
            w.edEventWaitStarted = 1;
        }
        f[1] = w.edEventTwinkle;
        r[3].ud[0] = 0x3f800000;
        f[0] = 0x3f800000; // 1
        call.leaveCondition(bozo::ps2f::le(f[1], f[0]));
        if (!(bozo::ps2f::le(f[1], f[0])))
        {
            w.edEventTwinkle = 0;
            if (call.callGuest(8, 0x1046f8, 0x18484c)) // rand
                return;
        waited:
            r[3].ud[0] = 0x14;
            bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
            r[3].ud[0] = call.ctx->hi;
            r[3].ud[0] = sx(r[3].uw[0] + 10);
            w.edEventWait = r[3].uw[0];
        }
        r[3].ud[0] = sx(w.edEventWait);
        if (static_cast<int64_t>(r[3].ud[0]) < 0)
        {
            f[1] = w.edEventTwinkle;
            f[0] = bozo::fadd(call.ctx, f[1], gpWord(call, -0x7d70));
            w.edEventTwinkle = f[0];
            w.edEventWait = 0;
        }
        r[3].ud[0] = sx(w.edEventWait - 1);
        w.edEventWait = r[3].uw[0];
        r[20] = {};
        goto test;
    point:
        r[4] = r[19];
        f[12] = f[20];
        if (call.callGuest(8, 0x183a60, 0x1848b0)) // CheckEventPoint
            return;
    checked:
        if (r[2].ud[0] == 0)
            goto next;
        r[4].ud[0] = sx(DC_FIELD(EdEventPoint, kind, call.ram, r[19].uw[0]));
        r[3].ud[0] = 3;
        if (r[4].ud[0] == r[3].ud[0])
        {
            r[3].ud[0] = sx(DC_FIELD(EdEventPoint, value20, call.ram, r[19].uw[0]));
            if (static_cast<int64_t>(r[3].ud[0]) <= 0)
                goto next;
        }
        else
        {
            r[3].ud[0] = 2;
            if (r[4].ud[0] != r[3].ud[0])
                goto next;
        }
        r[4].ud[0] = sx(call.sp() + 0x80);
        r[5].ud[0] = sx(r[19].uw[0] + 0x50);
        if (call.callGuest(8, kCopyVector, 0x1848f8))
            return;
    position:
        r[4].ud[0] = sx(call.sp() + 0x90);
        r[5].ud[0] = sx(r[19].uw[0] + 0x70);
        if (call.callGuest(8, kCopyVector, 0x184908))
            return;
    turn:
        r[4].ud[0] = sx(DC_FIELD(EdEventPoint, object, call.ram, r[19].uw[0]));
        r[5].ud[0] = sx(DC_FIELD(EdEventPoint, partsNo, call.ram, r[19].uw[0]));
        if (static_cast<int64_t>(r[5].ud[0]) < 0)
        {
            if (r[4].ud[0] == 0)
                goto placed;
            r[5].ud[0] = sx(call.sp() + 0x80);
            r[6].ud[0] = sx(call.sp() + 0x90);
            if (call.callGuest(8, kGetPosRot, 0x184960))
                return;
            goto placed;
        }
        r[4] = r[16];
        if (call.callGuest(8, 0x1a1880, 0x184924)) // CEditGround::GetPartsObject
            return;
    part:
        r[4] = r[2];
        if (r[4].ud[0] == 0)
            goto next;
        r[5].ud[0] = sx(call.sp() + 0x80);
        r[6].ud[0] = sx(call.sp() + 0x90);
        if (call.callGuest(8, kGetPosRot, 0x184940))
            return;
    placed:
        r[4].ud[0] = sx(DC_FIELD(EdEventPoint, kind, call.ram, r[19].uw[0]));
        r[3].ud[0] = 2;
        if (!(r[4].ud[0] != r[3].ud[0] || r[17].ud[0] == 0))
        {
            r[4] = r[17];
            r[5].ud[0] = sx(call.sp() + 0x80);
            if (call.callGuest(8, 0x127ee0, 0x184988)) // CFrame::SetPosition
                return;
        markerPlaced:
            f[12] = 0;
            f[14] = f[12];
            r[4] = r[17];
            f[13] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0x94);
            if (call.callGuest(8, 0x128dc0, 0x1849a4)) // CFrame::SetRotation
                return;
        markerTurned:
            r[4] = r[17];
            if (call.callGuest(8, 0x12ed80, 0x1849b0)) // MGDraw
                return;
        }
    sprite:
        r[4].ud[0] = sx(DC_FIELD(EdEventPoint, kind, call.ram, r[19].uw[0]));
        r[3].ud[0] = 3;
        if (r[4].ud[0] != r[3].ud[0])
            goto next;
        r[4] = r[18];
        r[5].ud[0] = sx(call.sp() + 0x80);
        if (call.callGuest(8, kCopyVector, 0x1849d0))
            return;
    spritePlaced:
        r[2].ud[0] = 0x40000000;
        f[1] = 0x40000000; // 2
        word(call, r[18].uw[0] + 0x10) = bozo::fmul(call.ctx, f[1], w.edEventTwinkle);
        word(call, r[18].uw[0] + 0x14) = w.edEventTwinkle;
        f[1] = word(call, r[18].uw[0] + 4);
        r[2].ud[0] = 0x3f800000;
        f[0] = bozo::fadd(call.ctx, f[1], 0x3f800000u);
        word(call, r[18].uw[0] + 4) = f[0];
        r[4] = r[18];
        if (call.callGuest(8, 0x163d20, 0x184a10)) // C3DSprite::Draw
            return;
    next:
        r[20].ud[0] = sx(r[20].uw[0] + 1);
        r[19].ud[0] = sx(r[19].uw[0] + 0x90);
    test:
        r[3].ud[0] = static_cast<int64_t>(r[20].ud[0]) < static_cast<int64_t>(r[21].ud[0]) ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1848a0))
                return;
            goto point;
        }
    out:
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0xa0, saves);
    }
    DC_RESUMES(0x184750, 0x18484c, 0x1848a0, 0x1848b0, 0x1848f8, 0x184908, 0x184924, 0x184940, 0x184960, 0x184988,
               0x1849a4, 0x1849b0, 0x1849d0, 0x184a10);

    // void EdDrawSysCursor(ED_EVENT_POINT *points, int count): unless the editor's draw is off (gp - 0x70BC): the
    // villagers' marks (the bob, 2.5 less the frame step each frame, back to 2.5 below 0), for each of the 10 villagers
    // while there are (drawNpcCursor) and the one is there and active (0x1D26FFC, 0x1D27000): with edInterior off, not
    // drawn (CheckDraw) and its 0x1D26FF8 clear, the arrow (world.h: edArrowModel) 2 + its height + the bob above it,
    // but for the 8th of map 3; else, when drawn, flagged and not the view mode, the name mark (edNameMarkModel) and
    // the name (MonsterNameMake, PosSet, the draw flag); then the one active point's cursor (0x1D3D4A8:
    // edPointCursorModel, 3 + its height + sin(spin) / 2 above it, the spin a frame step on, wrapped past 2 pi)
    // cleared, the points (EdEventPointDraw) and the open item box. The bob and the spin (function statics, each with
    // its started byte) left guest RAM for the native world (world.h: edCursorBob, edCursorSpin).
    DC_ROUTINE(0x17cbf0, "EdDrawSysCursor__FP14ED_EVENT_POINTi", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {21, 0x50}, {20, 0x40}, {19, 0x30},
                                                                    {18, 0x20}, {17, 0x10}, {16, 0}};
        const auto local = [&](uint32_t off) -> uint32_t & { return word(call, call.sp() + off); };
        switch (call.from)
        {
        case 0x17cc7c: goto flagged;
        case 0x17ccfc: goto copied;
        case 0x17cd44: goto shownArrow;
        case 0x17cdb0: goto arrowPlaced;
        case 0x17cdcc: goto arrowTurned;
        case 0x17cdd8: goto next;
        case 0x17cdec: goto shownName;
        case 0x17ce14: goto viewMode;
        case 0x17ce2c: goto markPlaced;
        case 0x17ce38: goto markDrawn;
        case 0x17ce54: goto projected;
        case 0x17ce94: goto named;
        case 0x17cea8: goto placed;
        case 0x17ceb4: goto next;
        case 0x17cc88: goto villager;
        case 0x17cf04: goto pointPos;
        case 0x17cf28: goto sined;
        case 0x17cfa4: goto cursorPlaced;
        case 0x17cfbc: goto cursorDrawn;
        case 0x17cfd8: goto pointsDrawn;
        case 0x17cfe0: goto out;
        default: break;
        }
        call.open(0xa0, saves);
        r[21] = r[4];
        r[20] = r[5];
        r[3].ud[0] = sx(gpWord(call, -0x70bc));
        if (r[3].ud[0] != 0)
            goto out;
    {
        r[2].ud[0] = sx(w.edCursorBobStarted);
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = 0x40200000;
            w.edCursorBob = 0x40200000; // 2.5f
            r[2].ud[0] = 1;
            w.edCursorBobStarted = 1;
        }
        f[1] = bozo::fsub(call.ctx, w.edCursorBob, gpWord(call, -0x7f80));
        w.edCursorBob = f[1];
        f[0] = 0;
        const bool lt = bozo::ps2f::lt(f[1], f[0]);
        call.leaveCondition(lt);
        if (lt)
        {
            r[2].ud[0] = 0x40200000;
            w.edCursorBob = 0x40200000;
        }
    }
        r[4] = {};
        if (call.callGuest(8, 0x20eb60, 0x17cc7c)) // SetMonsterNameDrawFlag
            return;
    flagged:
        r[16] = {};
        goto test;
    villager:
        r[4] = {};
        r[3].ud[0] = sx((r[16].uw[0] << 5) + r[16].uw[0]);
        r[17].ud[0] = sx((r[3].uw[0] + (r[3].uw[0] << 2)) << 5);
        r[2].ud[0] = sx(DC_MEMBER(CNPCharacter, on, call.ram, 0x1d26ffc + r[17].uw[0]));
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = sx(DC_MEMBER(CNPCharacter, homeReady, call.ram, 0x1d27000 + r[17].uw[0]));
            if (r[2].ud[0] != 0)
                r[4].ud[0] = 1;
        }
        r[2].ud[0] = r[4].ud[0] & 0xff;
        if (r[2].ud[0] == 0)
            goto next;
        r[18].ud[0] = sx(0x1d25b90 + r[17].uw[0]);
        r[4].ud[0] = sx(call.sp() + 0x70);
        r[5].ud[0] = sx(r[18].uw[0] + 0x10);
        if (call.callGuest(8, 0x121830, 0x17ccfc)) // sceVu0CopyVector
            return;
    copied:
        r[2].ud[0] = 0x40000000;
        f[0] = 0x40000000; // 2.0f
        f[1] = bozo::fadd(call.ctx, f[0], DC_MEMBER(CNPCharacter, shopTalkScale, call.ram, 0x1d25c44 + r[17].uw[0]));
        r[19].ud[0] = sx(call.sp() + 0x74);
        f[0] = bozo::fadd(call.ctx, DC_MEMBER(FVector, y, call.ram, r[19].uw[0]), f[1]);
        DC_MEMBER(FVector, y, call.ram, r[19].uw[0]) = f[0];
        r[2].ud[0] = sx(world().edInterior);
        if (r[2].ud[0] == 0)
        {
            r[4] = r[18];
            if (call.callGuest(8, 0x156670, 0x17cd44)) // CNPCharacter::CheckDraw
                return;
        shownArrow:
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = sx(DC_MEMBER(CNPCharacter, word1468, call.ram, 0x1d26ff8 + r[17].uw[0]));
                if (r[2].ud[0] == 0)
                {
                    r[3].ud[0] = sx(world().mapNo);
                    r[2].ud[0] = 3;
                    if (r[3].ud[0] == 3)
                    {
                        r[3].ud[0] = sx(DC_MEMBER(CNPCharacter, talkInfo, call.ram, 0x1d26fd4 + r[17].uw[0]));
                        r[2].ud[0] = 8;
                        if (r[3].ud[0] == 8)
                            goto next;
                    }
                    f[1] = DC_MEMBER(FVector, y, call.ram, r[19].uw[0]);
                    f[0] = bozo::fadd(call.ctx, f[1], w.edCursorBob);
                    DC_MEMBER(FVector, y, call.ram, r[19].uw[0]) = f[0];
                    r[4].ud[0] = sx(w.edArrowModel);
                    r[5].ud[0] = sx(call.sp() + 0x70);
                    if (call.callGuest(8, 0x127ee0, 0x17cdb0)) // CFrame::SetPosition
                        return;
                arrowPlaced:
                    f[12] = 0;
                    f[14] = f[12];
                    f[13] = f[12];
                    r[4].ud[0] = sx(w.edArrowModel);
                    if (call.callGuest(8, 0x128dc0, 0x17cdcc)) // CFrame::SetRotation
                        return;
                arrowTurned:
                    r[4].ud[0] = sx(w.edArrowModel);
                    if (call.callGuest(8, 0x12ed80, 0x17cdd8)) // MGDraw
                        return;
                    goto next;
                }
            }
        }
        r[4] = r[18];
        if (call.callGuest(8, 0x156670, 0x17cdec))
            return;
    shownName:
        if (r[2].ud[0] == 0)
            goto next;
        r[2].ud[0] = sx(DC_MEMBER(CNPCharacter, word1468, call.ram, 0x1d26ff8 + r[17].uw[0]));
        if (r[2].ud[0] == 0)
            goto next;
        if (call.callGuest(8, 0x16a120, 0x17ce14)) // EdCheckViewMode
            return;
    viewMode:
        if (r[2].ud[0] != 0)
            goto next;
        r[4].ud[0] = sx(w.edNameMarkModel);
        r[5].ud[0] = sx(call.sp() + 0x70);
        if (call.callGuest(8, 0x127ee0, 0x17ce2c))
            return;
    markPlaced:
        r[4].ud[0] = sx(w.edNameMarkModel);
        if (call.callGuest(8, 0x12ed80, 0x17ce38))
            return;
    markDrawn:
        r[2].ud[0] = 0x3f800000;
        local(0x7c) = 0x3f800000; // 1.0f
        r[4].ud[0] = sx(call.sp() + 0x80);
        r[5].ud[0] = sx(call.sp() + 0x70);
        r[6] = {};
        if (call.callGuest(8, 0x12e4e0, 0x17ce54)) // MGRotTransPers2D
            return;
    projected:
        if (r[2].ud[0] == 0)
            goto next;
        r[3].ud[0] = sx(world().mapNo);
        r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
        r[3].ud[0] = sx(((r[3].uw[0] + (r[3].uw[0] << 2)) << 2) + 0xfffff830u);
        r[2].ud[0] = sx(DC_MEMBER(CNPCharacter, talkInfo, call.ram, 0x1d26fd4 + r[17].uw[0]));
        r[4].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        if (call.callGuest(8, 0x20ed90, 0x17ce94)) // MonsterNameMake
            return;
    named:
        r[2].ud[0] = sx(local(0x84));
        r[5].ud[0] = sx(r[2].uw[0] + 0xffffffbau);
        r[4].ud[0] = sx(local(0x80));
        if (call.callGuest(8, 0x20ee10, 0x17cea8)) // MonsterNamePosSet
            return;
    placed:
        r[4].ud[0] = 1;
        if (call.callGuest(8, 0x20eb60, 0x17ceb4))
            return;
    next:
        r[16].ud[0] = sx(r[16].uw[0] + 1);
    test:
        r[1].ud[0] = static_cast<int64_t>(r[16].ud[0]) < 10 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2].ud[0] = sx(world().drawNpcCursor);
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x17cc88))
                    return;
                goto villager;
            }
        }
        r[1].ud[0] = 0x1d40000;
        r[2].ud[0] = sx(edEventInfo(call.ram).exclamationMark);
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = sx(w.edPointCursorModel);
            if (r[2].ud[0] != 0)
            {
                r[4].ud[0] = sx(world().edChara);
                r[5].ud[0] = sx(call.sp() + 0x90);
                r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getPositionPtr, call.ram, DC_FIELD(CMainChara, chara.vtable, call.ram, r[4].uw[0]) + 0xa0));
                if (call.callGuest(8, r[25].uw[0], 0x17cf04)) // its position (virtual)
                    return;
            pointPos:
                r[2].ud[0] = sx(w.edCursorSpinStarted);
                if (r[2].ud[0] == 0)
                {
                    w.edCursorSpin = 0;
                    r[2].ud[0] = 1;
                    w.edCursorSpinStarted = 1;
                }
                f[12] = w.edCursorSpin;
                if (call.callGuest(8, 0x11d8a0, 0x17cf28)) // sinf
                    return;
            sined:
            {
                r[2].ud[0] = 0x3f000000;
                f[1] = 0x3f000000; // 0.5f
                f[2] = bozo::fmul(call.ctx, f[1], f[0]);
                r[2].ud[0] = 0x40400000;
                f[0] = 0x40400000; // 3.0f
                f[1] = bozo::fadd(call.ctx, bozo::fadd(call.ctx, f[0], DC_FIELD(CMainChara, chara.shopTalkScale, call.ram, world().edChara)), f[2]);
                f[0] = local(0x94);
                local(0x94) = bozo::fadd(call.ctx, f[0], f[1]);
                f[1] = bozo::fadd(call.ctx, w.edCursorSpin, gpWord(call, -0x7f80));
                w.edCursorSpin = f[1];
                f[0] = gpWord(call, -0x7ed8);
                const bool le = bozo::ps2f::le(f[1], f[0]);
                call.leaveCondition(le);
                if (!le)
                {
                    f[1] = w.edCursorSpin;
                    f[0] = bozo::fsub(call.ctx, f[1], gpWord(call, -0x7cd8));
                    w.edCursorSpin = f[0];
                }
            }
                r[4].ud[0] = sx(w.edPointCursorModel);
                r[5].ud[0] = sx(call.sp() + 0x90);
                if (call.callGuest(8, 0x127ee0, 0x17cfa4))
                    return;
            cursorPlaced:
                r[3].ud[0] = sx(w.edPointCursorModel);
                r[2].ud[0] = 2;
                DC_FIELD(CFrame, attr.billboard, call.ram, r[3].uw[0]) = 2;
                r[4].ud[0] = sx(w.edPointCursorModel);
                if (call.callGuest(8, 0x12ed80, 0x17cfbc))
                    return;
            }
        cursorDrawn:
            r[1].ud[0] = 0x1d40000;
            edEventInfo(call.ram).exclamationMark = 0;
        }
        r[4] = r[21];
        r[5] = r[20];
        f[12] = world().editNowTime;
        if (call.callGuest(8, 0x184750, 0x17cfd8)) // EdEventPointDraw
            return;
    pointsDrawn:
        if (call.callGuest(8, 0x173d00, 0x17cfe0)) // EdDrawOpenItemBox
            return;
    out:
        call.close(0xa0, saves);
    }
    DC_RESUMES(0x17cbf0, 0x17cc7c, 0x17cc88, 0x17ccfc, 0x17cd44, 0x17cdb0, 0x17cdcc, 0x17cdd8, 0x17cdec, 0x17ce14,
               0x17ce2c, 0x17ce38, 0x17ce54, 0x17ce94, 0x17cea8, 0x17ceb4, 0x17cf04, 0x17cf28, 0x17cfa4, 0x17cfbc,
               0x17cfd8, 0x17cfe0);

    // void EdEventPause(): the event's pause flipped (world.h: edEventPaused).
    DC_ROUTINE(0x18a2b0, "EdEventPause__Fv", leaf, none)
    {
        World &w = world();
        call.ctx->r[3].ud[0] = w.edEventPaused != 0 ? 0 : 1;
        w.edEventPaused = call.ctx->r[3].uw[0];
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
    DC_ROUTINE(0x198f90, "EdTalkModeInit__FP12CNPCharacteri", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x199000: goto L199000;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        r[2].ud[0] = sx(DC_FIELD(CNPCharacter, talkInfo, call.ram, r[4].uw[0]));
        if (sd(r[2].ud[0]) < 0)
        {
            r[2] = {};
        }
        else
        {
            w.edTalkChara = r[16].uw[0];
            if (sd(r[5].ud[0]) < 0)
            {
                r[2].ud[0] = sx(DC_FIELD(CNPCharacter, talkInfo, call.ram, r[16].uw[0]));
                w.edTalkInfo = r[2].uw[0];
            }
            else
            {
                w.edTalkInfo = r[5].uw[0];
            }
            w.edTalkStep = 0;
            w.edTalkFirst = 1;
            w.edTalkPage = 0;
            w.edTalkVariant = 0;
            r[2].ud[0] = sx(DC_FIELD(CNPCharacter, talkVariants, call.ram, r[16].uw[0]));
            if (r[2].ud[0] != 0)
            {
                if (call.callGuest(8, 0x1046f8, 0x199000)) // rand
                    return;
            L199000:
                r[3].ud[0] = 3;
                bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
                r[2].ud[0] = call.ctx->hi;
                w.edTalkVariant = r[2].uw[0];
            }
            w.edTalkWait = 0;
            r[2].ud[0] = 0x1d20000;
            r[3].ud[0] = sx(r[16].uw[0] - 0x1d25b90u);
            r[2].ud[0] = 0x14a0;
            bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
            r[2].ud[0] = call.ctx->lo;
            r[1].ud[0] = 0x1d40000;
            edEventInfo(call.ram).talkNpc = r[2].uw[0];
            r[1].ud[0] = 0x1d40000;
            edEventInfo(call.ram).talkSelect = 0xffffffff;
            r[2].ud[0] = 1;
        }
        call.close(0x20, saves);
    }
    DC_RESUMES(0x198f90, 0x199000);

    // int EdTalkMode(CCharacter *, CCameraFollow *, int, int *): the talk's frame: the camera on both, the messages,
    // the answers; 0 when it ends.
    DC_ROUTINE(0x199090, "EdTalkMode__FP10CCharacterP13CCameraFollowiPi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x70}, {21, 0x60}, {20, 0x50}, {19, 0x40},
                                                                    {18, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1990dc: goto L1990dc;
        case 0x1990e4: goto L1990e4;
        case 0x1990f8: goto L1990f8;
        case 0x199108: goto L199108;
        case 0x19912c: goto L19912c;
        case 0x199144: goto L199144;
        case 0x19915c: goto L19915c;
        case 0x199174: goto L199174;
        case 0x199188: goto L199188;
        case 0x19919c: goto L19919c;
        case 0x1991b8: goto L1991b8;
        case 0x1991d8: goto L1991d8;
        case 0x1991f4: goto L1991f4;
        case 0x199210: goto L199210;
        case 0x199260: goto L199260;
        case 0x199274: goto L199274;
        case 0x19928c: goto L19928c;
        case 0x1992b8: goto L1992b8;
        case 0x1992c8: goto L1992c8;
        case 0x1992d4: goto L1992d4;
        case 0x1992e8: goto L1992e8;
        case 0x19930c: goto L19930c;
        case 0x199320: goto L199320;
        case 0x199338: goto L199338;
        case 0x199350: goto L199350;
        case 0x199360: goto L199360;
        case 0x199370: goto L199370;
        case 0x1993ac: goto L1993ac;
        case 0x1993dc: goto L1993dc;
        case 0x1993f0: goto L1993f0;
        case 0x199424: goto L199424;
        case 0x19943c: goto L19943c;
        case 0x1994f8: goto L1994f8;
        case 0x199544: goto L199544;
        case 0x199578: goto L199578;
        case 0x1995f8: goto L1995f8;
        case 0x199644: goto L199644;
        case 0x199664: goto L199664;
        case 0x199674: goto L199674;
        case 0x199690: goto L199690;
        case 0x1996ac: goto L1996ac;
        case 0x1996f8: goto L1996f8;
        case 0x199734: goto L199734;
        case 0x199774: goto L199774;
        case 0x19978c: goto L19978c;
        case 0x1997e0: goto L1997e0;
        case 0x1997f4: goto L1997f4;
        case 0x1998fc: goto L1998fc;
        case 0x199948: goto L199948;
        case 0x19997c: goto L19997c;
        case 0x1999fc: goto L1999fc;
        case 0x199a48: goto L199a48;
        case 0x199a68: goto L199a68;
        case 0x199a78: goto L199a78;
        case 0x199aac: goto L199aac;
        case 0x199b18: goto L199b18;
        case 0x199ba0: goto L199ba0;
        case 0x199bb8: goto L199bb8;
        case 0x199bc8: goto L199bc8;
        case 0x199c78: goto L199c78;
        case 0x199cc4: goto L199cc4;
        case 0x199cf8: goto L199cf8;
        case 0x199d78: goto L199d78;
        case 0x199dc4: goto L199dc4;
        case 0x199e40: goto L199e40;
        case 0x199e54: goto L199e54;
        case 0x199e8c: goto L199e8c;
        case 0x199ea0: goto L199ea0;
        case 0x199ee8: goto L199ee8;
        case 0x199f14: goto L199f14;
        default: break;
        }
        call.open(0x190, saves);
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[21] = r[4];
        r[20] = r[5];
        r[19] = r[6];
        r[18] = r[7];
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x78;
        if (call.callGuest(8, 0x12b920, 0x1990dc)) // CGamePad::MenuModeOn
            return;
    L1990dc:
        if (call.callGuest(8, 0x13ece0, 0x1990e4)) // ReadBG
            return;
    L1990e4:
        if (r[20].ud[0] != 0)
        {
            r[4] = r[20];
            if (call.callGuest(8, 0x124b10, 0x1990f8)) // CCamera::FollowOff
                return;
        }
    L1990f8:
        r[2].ud[0] = 0x1d20000;
        r[4].ud[0] = 0x1d1b550;
        if (call.callGuest(8, 0x14dd90, 0x199108)) // ClsMes::Step
            return;
    L199108:
        r[17].ud[0] = sx(w.edTalkChara);
        r[2].ud[0] = 1;
        DC_FIELD(CNPCharacter, shown, call.ram, r[17].uw[0]) = r[2].uw[0];
        r[4] = r[21];
        r[5].ud[0] = sx(call.sp() + 0x80);
        r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getPositionPtr, call.ram, DC_FIELD(CCharacter, vtable, call.ram, r[21].uw[0]) + 0xa0));
        if (call.callGuest(8, r[25].uw[0], 0x19912c))
            return;
    L19912c:
        r[4] = r[21];
        r[5].ud[0] = sx(call.sp() + 0xa0);
        r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getRotationPtr, call.ram, DC_FIELD(CCharacter, vtable, call.ram, r[21].uw[0]) + 0x58));
        if (call.callGuest(8, r[25].uw[0], 0x199144))
            return;
    L199144:
        r[4] = r[17];
        r[5].ud[0] = sx(call.sp() + 0x90);
        r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getPositionPtr, call.ram, DC_FIELD(CNPCharacter, vtable, call.ram, r[17].uw[0]) + 0xa0));
        if (call.callGuest(8, r[25].uw[0], 0x19915c))
            return;
    L19915c:
        r[4] = r[17];
        r[5].ud[0] = sx(call.sp() + 0xb0);
        r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getRotationPtr, call.ram, DC_FIELD(CNPCharacter, vtable, call.ram, r[17].uw[0]) + 0x58));
        if (call.callGuest(8, r[25].uw[0], 0x199174))
            return;
    L199174:
        r[4].ud[0] = sx(call.sp() + 0xc0);
        r[5].ud[0] = sx(call.sp() + 0x90);
        r[6].ud[0] = sx(call.sp() + 0x80);
        if (call.callGuest(8, 0x1217b8, 0x199188)) // sceVu0SubVector
            return;
    L199188:
        r[16].ud[0] = sx(call.sp() + 0xc8);
        f[12] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0xc0);
        f[13] = DC_MEMBER(FVector, z, call.ram, r[16].uw[0]);
        if (call.callGuest(8, 0x11dd40, 0x19919c)) // atan2f
            return;
    L19919c:
        f[20] = f[0];
        f[12] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0xc0) ^ 0x80000000;
        f[0] = DC_MEMBER(FVector, z, call.ram, r[16].uw[0]);
        f[13] = f[0] ^ 0x80000000;
        if (call.callGuest(8, 0x11dd40, 0x1991b8)) // atan2f
            return;
    L1991b8:
        f[21] = f[0];
        r[16].ud[0] = sx(call.sp() + 0xa4);
        f[12] = word(call, r[16].uw[0]);
        f[13] = f[20];
        f[14] = gpWord(call, -0x7f80);
        r[4] = {};
        if (call.callGuest(8, 0x1239d0, 0x1991d8)) // AngleInterpolate
            return;
    L1991d8:
        word(call, r[16].uw[0]) = f[0];
        r[4] = r[21];
        r[5].ud[0] = sx(call.sp() + 0xa0);
        r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, setRotationPtr, call.ram, DC_FIELD(CCharacter, vtable, call.ram, r[21].uw[0]) + 0x34));
        if (call.callGuest(8, r[25].uw[0], 0x1991f4))
            return;
    L1991f4:
        r[16].ud[0] = sx(call.sp() + 0xb4);
        f[12] = word(call, r[16].uw[0]);
        f[13] = f[21];
        f[14] = gpWord(call, -0x7f80);
        r[4] = {};
        if (call.callGuest(8, 0x1239d0, 0x199210)) // AngleInterpolate
            return;
    L199210:
        word(call, r[16].uw[0]) = f[0];
        r[2].ud[0] = sx(world().edInterior);
        if (r[2].ud[0] == 0)
            goto L199248;
        r[1].ud[0] = 0x1d40000;
        r[4].ud[0] = sx(edEventInfo(call.ram).villagerInfo);
        r[3].ud[0] = sx(w.edTalkInfo);
        r[2].ud[0] = sx(word(call, ((((r[3].uw[0] << 3) + r[3].uw[0]) << 4) + r[4].uw[0]) + 0x68));
        if (r[2].ud[0] == 0)
        {
        L199248:
            r[4] = r[17];
            r[5].ud[0] = sx(call.sp() + 0xb0);
            r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, setRotationPtr, call.ram, DC_FIELD(CNPCharacter, vtable, call.ram, r[17].uw[0]) + 0x34));
            if (call.callGuest(8, r[25].uw[0], 0x199260))
                return;
        }
    L199260:
        r[4].ud[0] = sx(call.sp() + 0xd0);
        r[5].ud[0] = sx(call.sp() + 0x80);
        r[6].ud[0] = sx(call.sp() + 0x90);
        if (call.callGuest(8, 0x1217a0, 0x199274)) // sceVu0AddVector
            return;
    L199274:
        r[2].ud[0] = 0x3f000000;
        f[12] = r[2].uw[0];
        r[4].ud[0] = sx(call.sp() + 0xd0);
        r[5] = r[4];
        if (call.callGuest(8, 0x1217e8, 0x19928c)) // sceVu0ScaleVector
            return;
    L19928c:
        f[1] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0xd4);
        r[2].ud[0] = 0x41700000;
        f[0] = bozo::fadd(call.ctx, f[1], r[2].uw[0]);
        DC_MEMBER(FVector, y, call.ram, call.sp() + 0xd4) = f[0];
        if (r[20].ud[0] != 0)
        {
            r[4] = r[20];
            if (call.callGuest(8, 0x124b10, 0x1992b8)) // CCamera::FollowOff
                return;
        L1992b8:
            r[4] = r[20];
            r[5].ud[0] = sx(call.sp() + 0xd0);
            if (call.callGuest(8, 0x124310, 0x1992c8)) // CCamera::SetRef
                return;
        }
    L1992c8:
        r[4].ud[0] = sx(call.sp() + 0xf0);
        if (call.callGuest(8, 0x1218a8, 0x1992d4)) // sceVu0UnitMatrix
            return;
    L1992d4:
        r[4].ud[0] = sx(call.sp() + 0xf0);
        r[5] = r[4];
        f[12] = f[20];
        if (call.callGuest(8, 0x121a98, 0x1992e8)) // sceVu0RotMatrixY
            return;
    L1992e8:
        r[2].ud[0] = sx(w.edTalkVariant);
        r[3].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = 0x270000;
        r[2].ud[0] = 0x26a610;
        r[6].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[4].ud[0] = sx(call.sp() + 0xe0);
        r[5].ud[0] = sx(call.sp() + 0xf0);
        if (call.callGuest(8, 0x121588, 0x19930c)) // sceVu0ApplyMatrix
            return;
    L19930c:
        r[4].ud[0] = sx(call.sp() + 0xe0);
        r[5].ud[0] = sx(call.sp() + 0xd0);
        r[6] = r[4];
        if (call.callGuest(8, 0x1217a0, 0x199320)) // sceVu0AddVector
            return;
    L199320:
        if (r[20].ud[0] != 0)
        {
            r[4] = r[20];
            r[5].ud[0] = sx(call.sp() + 0xe0);
            if (call.callGuest(8, 0x124290, 0x199338)) // CCamera::SetPos
                return;
        }
    L199338:
        if (r[20].ud[0] != 0)
        {
            r[4] = r[20];
            r[5].ud[0] = sx(call.sp() + 0x130);
            if (call.callGuest(8, 0x1243e0, 0x199350)) // CCamera::GetCameraMatrix
                return;
        L199350:
            r[4] = r[20];
            r[5].ud[0] = sx(call.sp() + 0x170);
            if (call.callGuest(8, 0x124670, 0x199360)) // CCamera::GetPos
                return;
        L199360:
            r[4].ud[0] = sx(call.sp() + 0x130);
            r[5].ud[0] = sx(call.sp() + 0x170);
            if (call.callGuest(8, 0x12dfa0, 0x199370)) // MGSetViewMatrix
                return;
        }
    L199370:
        r[1].ud[0] = 0x1d40000;
        r[2].ud[0] = sx(edEventInfo(call.ram).talkSelect);
        if (sd(r[2].ud[0]) < 0)
        {
            w.edTalkStep = 1;
            r[1].ud[0] = 0x1d40000;
            r[2].ud[0] = sx(edEventInfo(call.ram).talkMes[0]);
            w.edTalkPage = r[2].uw[0];
        }
        else
        {
            r[1].ud[0] = 0x1d40000;
            r[2].ud[0] = sx(edEventInfo(call.ram).talkSelectPage);
            w.edTalkPage = r[2].uw[0];
        }
        r[16] = {};
    L1993ac:
        r[3].ud[0] = sx(r[16].uw[0] << 2);
        r[2].ud[0] = 0x1d40000;
        r[2].ud[0] = sx(0x1d3d434u + r[3].uw[0]);
        r[2].ud[0] = sx(DC_ELEMENT(EdEventInfo, talkMes, call.ram, r[2].uw[0]));
        if (sd(r[2].ud[0]) >= 0)
        {
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
            if (call.checkpoint(32, 0x1993ac))
                return;
            goto L1993ac;
        }
        if (call.callGuest(8, 0x199080, 0x1993dc)) // EdNowTalkCharaInfoID
            return;
    L1993dc:
        r[4].ud[0] = sx(world().saveDataPtr);
        r[5].ud[0] = sx(world().mapNo);
        r[6] = r[2];
        if (call.callGuest(8, 0x1580d0, 0x1993f0)) // CSaveData::GetGrdNPCData
            return;
    L1993f0:
        r[3].ud[0] = sx(w.edTalkStep);
        if (r[3].ud[0] != 0)
        {
            r[2].ud[0] = 1;
            if (r[3].ud[0] != r[2].ud[0])
            {
                goto L199dfc;
            }
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = 0x60;
            if (call.callGuest(8, 0x12b870, 0x199424)) // CGamePad::Down
                return;
        L199424:
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = 0x1d20000;
                r[4].ud[0] = 0x1d1b550;
                if (call.callGuest(8, 0x14e080, 0x19943c)) // ClsMes::State
                    return;
            L19943c:
                r[3].ud[0] = 3;
                if (r[2].ud[0] == r[3].ud[0])
                {
                    r[1].ud[0] = 0x1d20000;
                    r[1].ud[0] = 0x1d20000;
                    editMes1(call.ram).textSpeed = editMes1(call.ram).textSpeedNormal;
                    r[1].ud[0] = 0x1d20000;
                    editMes1(call.ram).mesId = 0xffffffff;
                    r[1].ud[0] = 0x1d20000;
                    editMes1(call.ram).fadeIn = 0;
                    r[1].ud[0] = 0x1d20000;
                    editMes1(call.ram).cols = 0x46;
                    r[1].ud[0] = 0x1d20000;
                    editMes1(call.ram).rows = 0xa;
                    r[1].ud[0] = 0x1d20000;
                    editMes1(call.ram).lineCount = 0;
                    r[1].ud[0] = 0x1d20000;
                    editMes1(call.ram).textWidthPx = 0;
                    r[1].ud[0] = 0x1d20000;
                    editMes1(call.ram).textHeightPx = 0;
                    r[1].ud[0] = 0x1d20000;
                    editMes1(call.ram).fade = 0;
                    r[1].ud[0] = 0x1d20000;
                    editMes1(call.ram).fadeIn = 1;
                    r[1].ud[0] = 0x1d20000;
                    f[0] = editMes1(call.ram).textSpeedNormal;
                    r[1].ud[0] = 0x1d20000;
                    editMes1(call.ram).textSpeed = f[0];
                    r[1].ud[0] = 0x1d20000;
                    editMes1(call.ram).pageEnd = 0;
                    r[1].ud[0] = 0x1d20000;
                    editMes1(call.ram).shownChars = 0;
                    r[1].ud[0] = 0x1d20000;
                    editMes1(call.ram).entriesDone = 0;
                    r[1].ud[0] = 0x1d20000;
                    editMes1(call.ram).pageStart = 0;
                    r[1].ud[0] = 0x1d20000;
                    editMes1(call.ram).pageLast = 0;
                    r[2].ud[0] = 0x1d20000;
                    r[4].ud[0] = 0x1d1b550;
                    if (call.callGuest(8, 0x14f590, 0x1994f8)) // ClsMes::InitMesWinTbl
                        return;
                L1994f8:
                    r[1].ud[0] = 0x1d20000;
                    r[1].ud[0] = 0x1d20000;
                    editMes1(call.ram).clutDefault = editMes1(call.ram).clutNow;
                    r[1].ud[0] = 0x1d20000;
                    editMes1(call.ram).waitFrames = 0;
                    r[1].ud[0] = 0x1d20000;
                    editMes1(call.ram).pageFrames = 0;
                    r[1].ud[0] = 0x1d20000;
                    editMes1(call.ram).pageAutoFrames = 0;
                    r[1].ud[0] = 0x1d20000;
                    editMes1(call.ram).mesId = 0xffffffff;
                    r[2].ud[0] = 0x80;
                    r[1].ud[0] = 0x1d20000;
                    editMes1(call.ram).alpha = r[2].uw[0];
                    r[5] = {};
                    goto L199560;
                    for (;;)
                    {
                    L199544:
                        r[4].ud[0] = sx(0xffffffff);
                        r[3].ud[0] = sx(r[5].uw[0] << 2);
                        r[2].ud[0] = 0x1d20000;
                        r[2].ud[0] = sx(0x1d1cc30u + r[3].uw[0]);
                        DC_ELEMENT(ClsMes, textVars, call.ram, r[2].uw[0]) = r[4].uw[0];
                        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
                    L199560:
                        r[2].ud[0] = sd(r[5].ud[0]) < 10 ? 1 : 0;
                        if (r[2].ud[0] == 0)
                            break;
                        if (call.checkpoint(32, 0x199544))
                            return;
                    }
                    r[4] = {};
                    goto L199590;
                    for (;;)
                    {
                    L199578:
                        r[3].ud[0] = sx(r[4].uw[0] << 2);
                        r[2].ud[0] = 0x1d20000;
                        r[2].ud[0] = sx(0x1d1cc58u + r[3].uw[0]);
                        DC_ELEMENT(ClsMes, numbers, call.ram, r[2].uw[0]) = 0;
                        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
                    L199590:
                        r[2].ud[0] = sd(r[4].ud[0]) < 8 ? 1 : 0;
                        if (r[2].ud[0] == 0)
                            break;
                        if (call.checkpoint(32, 0x199578))
                            return;
                    }
                    r[1].ud[0] = 0x1d20000;
                    editMes1(call.ram).number = 0;
                    r[1].ud[0] = 0x1d20000;
                    editMes1(call.ram).numberSigned = 0;
                    r[1].ud[0] = 0x1d20000;
                    editMes1(call.ram).numberZero = 1;
                    r[1].ud[0] = 0x1d20000;
                    editMes1(call.ram).numberNarrow = 0;
                    r[2].ud[0] = sx(0xffffffff);
                    r[1].ud[0] = 0x1d20000;
                    editMes1(call.ram).extraW = r[2].uw[0];
                    r[1].ud[0] = 0x1d20000;
                    editMes1(call.ram).extraH = r[2].uw[0];
                    r[1].ud[0] = 0x1d20000;
                    editMes1(call.ram).cursorLine = r[2].uw[0];
                    r[1].ud[0] = 0x1d20000;
                    editMes1(call.ram).cursorY = 0;
                    r[1].ud[0] = 0x1d20000;
                    editMes1(call.ram).cursorOnly = 0;
                    r[4] = {};
                    goto L199624;
                    for (;;)
                    {
                    L1995f8:
                        r[3].ud[0] = sx(0xffffffff);
                        r[5].ud[0] = sx(r[4].uw[0] << 3);
                        r[2].ud[0] = 0x1d20000;
                        r[2].ud[0] = sx(0x1d1cca0u + r[5].uw[0]);
                        DC_MEMBER(MesLinePos, x, call.ram, r[2].uw[0]) = r[3].uw[0];
                        r[2].ud[0] = 0x1d20000;
                        r[2].ud[0] = sx(0x1d1cca4u + r[5].uw[0]);
                        DC_MEMBER(MesLinePos, y, call.ram, r[2].uw[0]) = r[3].uw[0];
                        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
                    L199624:
                        r[2].ud[0] = sd(r[4].ud[0]) < 10 ? 1 : 0;
                        if (r[2].ud[0] == 0)
                            break;
                        if (call.checkpoint(32, 0x1995f8))
                            return;
                    }
                    if (r[20].ud[0] != 0)
                    {
                        r[4] = r[20];
                        if (call.callGuest(8, 0x124b00, 0x199644)) // CCamera::FollowOn
                            return;
                    }
                L199644:
                    DC_FIELD(CNPCharacter, motionNo, call.ram, r[17].uw[0]) = 0;
                    DC_FIELD(CNPCharacter, motionFlags, call.ram, r[17].uw[0]) = 0;
                    r[2].ud[0] = 0xffffffffbf800000ull;
                    DC_FIELD(CNPCharacter, motionOverride, call.ram, r[17].uw[0]) = r[2].uw[0];
                    r[2].ud[0] = 0x1cc0000;
                    r[4].ud[0] = 0x1cbc540;
                    if (call.callGuest(8, 0x12b8f0, 0x199664)) // CGamePad::AutoRepeatOff
                        return;
                L199664:
                    r[2].ud[0] = 0x1cc0000;
                    r[4].ud[0] = 0x1cbc540;
                    if (call.callGuest(8, 0x12b930, 0x199674)) // CGamePad::MenuModeOff
                        return;
                L199674:
                    r[2].ud[0] = 1;
                    goto L199f1c;
                }
                r[2].ud[0] = 0x1d20000;
                r[4].ud[0] = 0x1d1b550;
                if (call.callGuest(8, 0x14e080, 0x199690)) // ClsMes::State
                    return;
            L199690:
                r[3].ud[0] = 5;
                if (r[2].ud[0] == r[3].ud[0])
                {
                    r[2].ud[0] = 0x1d20000;
                    r[4].ud[0] = 0x1d1b550;
                    if (call.callGuest(8, 0x14e170, 0x1996ac)) // ClsMes::GoNextPage
                        return;
                L1996ac:
                    goto L1996bc;
                }
                r[1].ud[0] = 0x1d20000;
                editMes1(call.ram).textSpeed = 0;
            }
        L1996bc:
            r[1].ud[0] = 0x1d20000;
            editMes1(call.ram).cursorLine = 0xffffffff;
            DC_FIELD(CNPCharacter, motionNo, call.ram, r[17].uw[0]) = 3;
            DC_FIELD(CNPCharacter, motionFlags, call.ram, r[17].uw[0]) = 0;
            r[2].ud[0] = 0xffffffffbf800000ull;
            DC_FIELD(CNPCharacter, motionOverride, call.ram, r[17].uw[0]) = r[2].uw[0];
        }
        else
        {
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = 0x1000;
            if (call.callGuest(8, 0x12b870, 0x1996f8)) // CGamePad::Down
                return;
        L1996f8:
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = sx(w.edTalkWait);
                w.edTalkWait = r[2].uw[0] - 0x1;
                r[2].ud[0] = sx(w.edTalkWait);
                if (sd(r[2].ud[0]) < 0)
                {
                    r[2].ud[0] = sx(r[16].uw[0] - 0x1);
                    w.edTalkWait = r[2].uw[0];
                }
            }
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = 0x4000;
            if (call.callGuest(8, 0x12b870, 0x199734)) // CGamePad::Down
                return;
        L199734:
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = sx(w.edTalkWait);
                w.edTalkWait = r[2].uw[0] + 0x1;
                r[3].ud[0] = sx(w.edTalkWait);
                r[2].ud[0] = sx(r[16].uw[0] - 0x1);
                r[1].ud[0] = sd(r[2].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    w.edTalkWait = 0;
                }
            }
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = 0x40;
            if (call.callGuest(8, 0x12b870, 0x199774)) // CGamePad::Down
                return;
        L199774:
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = 0x1d20000;
                r[4].ud[0] = 0x1d1b550;
                if (call.callGuest(8, 0x14e080, 0x19978c)) // ClsMes::State
                    return;
            L19978c:
                r[4].ud[0] = 3;
                if (r[2].ud[0] != r[4].ud[0])
                    goto L199b84;
                r[2].ud[0] = 1;
                w.edTalkStep = r[2].uw[0];
                w.edTalkFirst = r[2].uw[0];
                r[5].ud[0] = sx(w.edTalkWait);
                r[3].ud[0] = sx(r[5].uw[0] << 2);
                r[2].ud[0] = 0x1d40000;
                r[2].ud[0] = sx(0x1d3d434u + r[3].uw[0]);
                w.edTalkPage = DC_ELEMENT(EdEventInfo, talkMes, call.ram, r[2].uw[0]);
                r[1].ud[0] = 0x1d40000;
                r[2].ud[0] = sx(edEventInfo(call.ram).talkSelect);
                if (r[2].ud[0] == 0)
                {
                    if (r[5].ud[0] == r[4].ud[0])
                    {
                        if (call.callGuest(8, 0x199080, 0x1997e0)) // EdNowTalkCharaInfoID
                            return;
                    L1997e0:
                        r[4].ud[0] = sx(world().saveDataPtr);
                        r[5].ud[0] = sx(world().mapNo);
                        r[6] = r[2];
                        if (call.callGuest(8, 0x1580d0, 0x1997f4)) // CSaveData::GetGrdNPCData
                            return;
                    L1997f4:
                        if (r[2].ud[0] != 0)
                        {
                            r[3].ud[0] = sx(DC_FIELD(SaveGrdNpc, flags, call.ram, r[2].uw[0])) | 0x2;
                            DC_FIELD(SaveGrdNpc, flags, call.ram, r[2].uw[0]) = r[3].uw[0];
                        }
                    }
                }
                r[4].ud[0] = sx(w.edTalkWait);
                if (r[4].ud[0] == 0)
                {
                    r[1].ud[0] = 0x1d40000;
                    r[3].ud[0] = sx(edEventInfo(call.ram).talkSelect);
                    if (sd(r[3].ud[0]) > 0)
                    {
                        r[2].ud[0] = 4;
                        if (r[3].ud[0] != r[2].ud[0])
                            goto L19984c;
                    }
                }
                if (sd(r[4].ud[0]) > 0)
                {
                    r[1].ud[0] = 0x1d40000;
                    r[3].ud[0] = sx(edEventInfo(call.ram).talkSelect);
                    r[2].ud[0] = 4;
                    if (r[3].ud[0] == r[2].ud[0])
                    {
                    L19984c:
                        r[1].ud[0] = 0x1d20000;
                        r[1].ud[0] = 0x1d20000;
                        editMes1(call.ram).textSpeed = editMes1(call.ram).textSpeedNormal;
                        r[1].ud[0] = 0x1d20000;
                        editMes1(call.ram).mesId = 0xffffffff;
                        r[1].ud[0] = 0x1d20000;
                        editMes1(call.ram).fadeIn = 0;
                        r[1].ud[0] = 0x1d20000;
                        editMes1(call.ram).cols = 0x46;
                        r[1].ud[0] = 0x1d20000;
                        editMes1(call.ram).rows = 0xa;
                        r[1].ud[0] = 0x1d20000;
                        editMes1(call.ram).lineCount = 0;
                        r[1].ud[0] = 0x1d20000;
                        editMes1(call.ram).textWidthPx = 0;
                        r[1].ud[0] = 0x1d20000;
                        editMes1(call.ram).textHeightPx = 0;
                        r[1].ud[0] = 0x1d20000;
                        editMes1(call.ram).fade = 0;
                        r[1].ud[0] = 0x1d20000;
                        editMes1(call.ram).fadeIn = 1;
                        r[1].ud[0] = 0x1d20000;
                        f[0] = editMes1(call.ram).textSpeedNormal;
                        r[1].ud[0] = 0x1d20000;
                        editMes1(call.ram).textSpeed = f[0];
                        r[1].ud[0] = 0x1d20000;
                        editMes1(call.ram).pageEnd = 0;
                        r[1].ud[0] = 0x1d20000;
                        editMes1(call.ram).shownChars = 0;
                        r[1].ud[0] = 0x1d20000;
                        editMes1(call.ram).entriesDone = 0;
                        r[1].ud[0] = 0x1d20000;
                        editMes1(call.ram).pageStart = 0;
                        r[1].ud[0] = 0x1d20000;
                        editMes1(call.ram).pageLast = 0;
                        r[2].ud[0] = 0x1d20000;
                        r[4].ud[0] = 0x1d1b550;
                        if (call.callGuest(8, 0x14f590, 0x1998fc)) // ClsMes::InitMesWinTbl
                            return;
                    L1998fc:
                        r[1].ud[0] = 0x1d20000;
                        r[1].ud[0] = 0x1d20000;
                        editMes1(call.ram).clutDefault = editMes1(call.ram).clutNow;
                        r[1].ud[0] = 0x1d20000;
                        editMes1(call.ram).waitFrames = 0;
                        r[1].ud[0] = 0x1d20000;
                        editMes1(call.ram).pageFrames = 0;
                        r[1].ud[0] = 0x1d20000;
                        editMes1(call.ram).pageAutoFrames = 0;
                        r[1].ud[0] = 0x1d20000;
                        editMes1(call.ram).mesId = 0xffffffff;
                        r[2].ud[0] = 0x80;
                        r[1].ud[0] = 0x1d20000;
                        editMes1(call.ram).alpha = r[2].uw[0];
                        r[5] = {};
                        goto L199964;
                        for (;;)
                        {
                        L199948:
                            r[4].ud[0] = sx(0xffffffff);
                            r[3].ud[0] = sx(r[5].uw[0] << 2);
                            r[2].ud[0] = 0x1d20000;
                            r[2].ud[0] = sx(0x1d1cc30u + r[3].uw[0]);
                            DC_ELEMENT(ClsMes, textVars, call.ram, r[2].uw[0]) = r[4].uw[0];
                            r[5].ud[0] = sx(r[5].uw[0] + 0x1);
                        L199964:
                            r[2].ud[0] = sd(r[5].ud[0]) < 10 ? 1 : 0;
                            if (r[2].ud[0] == 0)
                                break;
                            if (call.checkpoint(32, 0x199948))
                                return;
                        }
                        r[4] = {};
                        goto L199994;
                        for (;;)
                        {
                        L19997c:
                            r[3].ud[0] = sx(r[4].uw[0] << 2);
                            r[2].ud[0] = 0x1d20000;
                            r[2].ud[0] = sx(0x1d1cc58u + r[3].uw[0]);
                            DC_ELEMENT(ClsMes, numbers, call.ram, r[2].uw[0]) = 0;
                            r[4].ud[0] = sx(r[4].uw[0] + 0x1);
                        L199994:
                            r[2].ud[0] = sd(r[4].ud[0]) < 8 ? 1 : 0;
                            if (r[2].ud[0] == 0)
                                break;
                            if (call.checkpoint(32, 0x19997c))
                                return;
                        }
                        r[1].ud[0] = 0x1d20000;
                        editMes1(call.ram).number = 0;
                        r[1].ud[0] = 0x1d20000;
                        editMes1(call.ram).numberSigned = 0;
                        r[1].ud[0] = 0x1d20000;
                        editMes1(call.ram).numberZero = 1;
                        r[1].ud[0] = 0x1d20000;
                        editMes1(call.ram).numberNarrow = 0;
                        r[2].ud[0] = sx(0xffffffff);
                        r[1].ud[0] = 0x1d20000;
                        editMes1(call.ram).extraW = r[2].uw[0];
                        r[1].ud[0] = 0x1d20000;
                        editMes1(call.ram).extraH = r[2].uw[0];
                        r[1].ud[0] = 0x1d20000;
                        editMes1(call.ram).cursorLine = r[2].uw[0];
                        r[1].ud[0] = 0x1d20000;
                        editMes1(call.ram).cursorY = 0;
                        r[1].ud[0] = 0x1d20000;
                        editMes1(call.ram).cursorOnly = 0;
                        r[4] = {};
                        goto L199a28;
                        for (;;)
                        {
                        L1999fc:
                            r[3].ud[0] = sx(0xffffffff);
                            r[5].ud[0] = sx(r[4].uw[0] << 3);
                            r[2].ud[0] = 0x1d20000;
                            r[2].ud[0] = sx(0x1d1cca0u + r[5].uw[0]);
                            DC_MEMBER(MesLinePos, x, call.ram, r[2].uw[0]) = r[3].uw[0];
                            r[2].ud[0] = 0x1d20000;
                            r[2].ud[0] = sx(0x1d1cca4u + r[5].uw[0]);
                            DC_MEMBER(MesLinePos, y, call.ram, r[2].uw[0]) = r[3].uw[0];
                            r[4].ud[0] = sx(r[4].uw[0] + 0x1);
                        L199a28:
                            r[2].ud[0] = sd(r[4].ud[0]) < 10 ? 1 : 0;
                            if (r[2].ud[0] == 0)
                                break;
                            if (call.checkpoint(32, 0x1999fc))
                                return;
                        }
                        if (r[20].ud[0] != 0)
                        {
                            r[4] = r[20];
                            if (call.callGuest(8, 0x124b00, 0x199a48)) // CCamera::FollowOn
                                return;
                        }
                    L199a48:
                        DC_FIELD(CNPCharacter, motionNo, call.ram, r[17].uw[0]) = 0;
                        DC_FIELD(CNPCharacter, motionFlags, call.ram, r[17].uw[0]) = 0;
                        r[2].ud[0] = 0xffffffffbf800000ull;
                        DC_FIELD(CNPCharacter, motionOverride, call.ram, r[17].uw[0]) = r[2].uw[0];
                        r[2].ud[0] = 0x1cc0000;
                        r[4].ud[0] = 0x1cbc540;
                        if (call.callGuest(8, 0x12b8f0, 0x199a68)) // CGamePad::AutoRepeatOff
                            return;
                    L199a68:
                        r[2].ud[0] = 0x1cc0000;
                        r[4].ud[0] = 0x1cbc540;
                        if (call.callGuest(8, 0x12b930, 0x199a78)) // CGamePad::MenuModeOff
                            return;
                    L199a78:
                        r[1].ud[0] = 0x1d40000;
                        r[3].ud[0] = sx(edEventInfo(call.ram).talkSelect);
                        r[2].ud[0] = 4;
                        if (r[3].ud[0] == r[2].ud[0])
                        {
                            r[2].ud[0] = sx(w.edTalkWait);
                            r[3].ud[0] = sx(r[2].uw[0] << 2);
                            r[2].ud[0] = 0x1d40000;
                            r[2].ud[0] = sx(0x1d3d434u + r[3].uw[0]);
                            r[4].ud[0] = sx(DC_ELEMENT(EdEventInfo, talkMes, call.ram, r[2].uw[0]));
                            if (call.callGuest(8, 0x172cc0, 0x199aac)) // EdSetShopNo
                                return;
                        L199aac:
                            r[4].ud[0] = sx(w.edTalkWait);
                            r[2].ud[0] = 1;
                            if (r[4].ud[0] == r[2].ud[0])
                            {
                                r[2].ud[0] = 2;
                                goto L199f1c;
                            }
                            r[2].ud[0] = 2;
                            if (r[4].ud[0] == r[2].ud[0])
                            {
                                r[2].ud[0] = 3;
                                goto L199f1c;
                            }
                            r[3].ud[0] = 3;
                            if (r[4].ud[0] == r[3].ud[0])
                            {
                                goto L199f1c;
                            }
                            r[3].ud[0] = 4;
                            if (r[4].ud[0] == r[3].ud[0])
                            {
                                goto L199f1c;
                            }
                        }
                        r[1].ud[0] = 0x1d40000;
                        r[4].ud[0] = sx(edEventInfo(call.ram).talkMes[0]);
                        if (call.callGuest(8, 0x172cc0, 0x199b18)) // EdSetShopNo
                            return;
                    L199b18:
                        r[1].ud[0] = 0x1d40000;
                        r[4].ud[0] = sx(edEventInfo(call.ram).talkSelect);
                        r[2].ud[0] = 1;
                        if (r[4].ud[0] == r[2].ud[0])
                        {
                            r[2].ud[0] = 2;
                            goto L199f1c;
                        }
                        r[3].ud[0] = 2;
                        if (r[4].ud[0] == r[3].ud[0])
                        {
                            r[2].ud[0] = 3;
                            goto L199f1c;
                        }
                        r[3].ud[0] = 3;
                        if (r[4].ud[0] == r[3].ud[0])
                        {
                            if (r[18].ud[0] != 0)
                            {
                                r[1].ud[0] = 0x1d40000;
                                r[2].ud[0] = sx(edEventInfo(call.ram).talkMes[0]);
                                word(call, r[18].uw[0]) = r[2].uw[0];
                            }
                            r[2].ud[0] = 4;
                            goto L199f1c;
                        }
                        goto L199f1c;
                    L199b84:
                        r[1].ud[0] = 0x1d20000;
                        editMes1(call.ram).textSpeed = 0;
                    }
                }
            }
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = 0x20;
            if (call.callGuest(8, 0x12b870, 0x199ba0)) // CGamePad::Down
                return;
        L199ba0:
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = 0x1cc0000;
                r[4].ud[0] = 0x1cbc540;
                if (call.callGuest(8, 0x12b8f0, 0x199bb8)) // CGamePad::AutoRepeatOff
                    return;
            L199bb8:
                r[2].ud[0] = 0x1cc0000;
                r[4].ud[0] = 0x1cbc540;
                if (call.callGuest(8, 0x12b930, 0x199bc8)) // CGamePad::MenuModeOff
                    return;
            L199bc8:
                r[1].ud[0] = 0x1d20000;
                r[1].ud[0] = 0x1d20000;
                editMes1(call.ram).textSpeed = editMes1(call.ram).textSpeedNormal;
                r[1].ud[0] = 0x1d20000;
                editMes1(call.ram).mesId = 0xffffffff;
                r[1].ud[0] = 0x1d20000;
                editMes1(call.ram).fadeIn = 0;
                r[1].ud[0] = 0x1d20000;
                editMes1(call.ram).cols = 0x46;
                r[1].ud[0] = 0x1d20000;
                editMes1(call.ram).rows = 0xa;
                r[1].ud[0] = 0x1d20000;
                editMes1(call.ram).lineCount = 0;
                r[1].ud[0] = 0x1d20000;
                editMes1(call.ram).textWidthPx = 0;
                r[1].ud[0] = 0x1d20000;
                editMes1(call.ram).textHeightPx = 0;
                r[1].ud[0] = 0x1d20000;
                editMes1(call.ram).fade = 0;
                r[1].ud[0] = 0x1d20000;
                editMes1(call.ram).fadeIn = 1;
                r[1].ud[0] = 0x1d20000;
                f[0] = editMes1(call.ram).textSpeedNormal;
                r[1].ud[0] = 0x1d20000;
                editMes1(call.ram).textSpeed = f[0];
                r[1].ud[0] = 0x1d20000;
                editMes1(call.ram).pageEnd = 0;
                r[1].ud[0] = 0x1d20000;
                editMes1(call.ram).shownChars = 0;
                r[1].ud[0] = 0x1d20000;
                editMes1(call.ram).entriesDone = 0;
                r[1].ud[0] = 0x1d20000;
                editMes1(call.ram).pageStart = 0;
                r[1].ud[0] = 0x1d20000;
                editMes1(call.ram).pageLast = 0;
                r[2].ud[0] = 0x1d20000;
                r[4].ud[0] = 0x1d1b550;
                if (call.callGuest(8, 0x14f590, 0x199c78)) // ClsMes::InitMesWinTbl
                    return;
            L199c78:
                r[1].ud[0] = 0x1d20000;
                r[1].ud[0] = 0x1d20000;
                editMes1(call.ram).clutDefault = editMes1(call.ram).clutNow;
                r[1].ud[0] = 0x1d20000;
                editMes1(call.ram).waitFrames = 0;
                r[1].ud[0] = 0x1d20000;
                editMes1(call.ram).pageFrames = 0;
                r[1].ud[0] = 0x1d20000;
                editMes1(call.ram).pageAutoFrames = 0;
                r[1].ud[0] = 0x1d20000;
                editMes1(call.ram).mesId = 0xffffffff;
                r[2].ud[0] = 0x80;
                r[1].ud[0] = 0x1d20000;
                editMes1(call.ram).alpha = r[2].uw[0];
                r[5] = {};
                goto L199ce0;
                for (;;)
                {
                L199cc4:
                    r[4].ud[0] = sx(0xffffffff);
                    r[3].ud[0] = sx(r[5].uw[0] << 2);
                    r[2].ud[0] = 0x1d20000;
                    r[2].ud[0] = sx(0x1d1cc30u + r[3].uw[0]);
                    DC_ELEMENT(ClsMes, textVars, call.ram, r[2].uw[0]) = r[4].uw[0];
                    r[5].ud[0] = sx(r[5].uw[0] + 0x1);
                L199ce0:
                    r[2].ud[0] = sd(r[5].ud[0]) < 10 ? 1 : 0;
                    if (r[2].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x199cc4))
                        return;
                }
                r[4] = {};
                goto L199d10;
                for (;;)
                {
                L199cf8:
                    r[3].ud[0] = sx(r[4].uw[0] << 2);
                    r[2].ud[0] = 0x1d20000;
                    r[2].ud[0] = sx(0x1d1cc58u + r[3].uw[0]);
                    DC_ELEMENT(ClsMes, numbers, call.ram, r[2].uw[0]) = 0;
                    r[4].ud[0] = sx(r[4].uw[0] + 0x1);
                L199d10:
                    r[2].ud[0] = sd(r[4].ud[0]) < 8 ? 1 : 0;
                    if (r[2].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x199cf8))
                        return;
                }
                r[1].ud[0] = 0x1d20000;
                editMes1(call.ram).number = 0;
                r[1].ud[0] = 0x1d20000;
                editMes1(call.ram).numberSigned = 0;
                r[1].ud[0] = 0x1d20000;
                editMes1(call.ram).numberZero = 1;
                r[1].ud[0] = 0x1d20000;
                editMes1(call.ram).numberNarrow = 0;
                r[2].ud[0] = sx(0xffffffff);
                r[1].ud[0] = 0x1d20000;
                editMes1(call.ram).extraW = r[2].uw[0];
                r[1].ud[0] = 0x1d20000;
                editMes1(call.ram).extraH = r[2].uw[0];
                r[1].ud[0] = 0x1d20000;
                editMes1(call.ram).cursorLine = r[2].uw[0];
                r[1].ud[0] = 0x1d20000;
                editMes1(call.ram).cursorY = 0;
                r[1].ud[0] = 0x1d20000;
                editMes1(call.ram).cursorOnly = 0;
                r[4] = {};
                goto L199da4;
                for (;;)
                {
                L199d78:
                    r[3].ud[0] = sx(0xffffffff);
                    r[5].ud[0] = sx(r[4].uw[0] << 3);
                    r[2].ud[0] = 0x1d20000;
                    r[2].ud[0] = sx(0x1d1cca0u + r[5].uw[0]);
                    DC_MEMBER(MesLinePos, x, call.ram, r[2].uw[0]) = r[3].uw[0];
                    r[2].ud[0] = 0x1d20000;
                    r[2].ud[0] = sx(0x1d1cca4u + r[5].uw[0]);
                    DC_MEMBER(MesLinePos, y, call.ram, r[2].uw[0]) = r[3].uw[0];
                    r[4].ud[0] = sx(r[4].uw[0] + 0x1);
                L199da4:
                    r[2].ud[0] = sd(r[4].ud[0]) < 10 ? 1 : 0;
                    if (r[2].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x199d78))
                        return;
                }
                if (r[20].ud[0] != 0)
                {
                    r[4] = r[20];
                    if (call.callGuest(8, 0x124b00, 0x199dc4)) // CCamera::FollowOn
                        return;
                }
            L199dc4:
                DC_FIELD(CNPCharacter, motionNo, call.ram, r[17].uw[0]) = 0;
                DC_FIELD(CNPCharacter, motionFlags, call.ram, r[17].uw[0]) = 0;
                r[2].ud[0] = 0xffffffffbf800000ull;
                DC_FIELD(CNPCharacter, motionOverride, call.ram, r[17].uw[0]) = r[2].uw[0];
                r[2].ud[0] = 1;
                goto L199f1c;
            }
            r[1].ud[0] = 0x1d20000;
            editMes1(call.ram).cursorLine = w.edTalkWait;
            DC_FIELD(CNPCharacter, motionNo, call.ram, r[17].uw[0]) = 0;
            DC_FIELD(CNPCharacter, motionFlags, call.ram, r[17].uw[0]) = 0;
            r[2].ud[0] = 0xffffffffbf800000ull;
            DC_FIELD(CNPCharacter, motionOverride, call.ram, r[17].uw[0]) = r[2].uw[0];
        }
    L199dfc:
        r[2].ud[0] = sx(w.edTalkStep);
        if (r[2].ud[0] == 0)
        {
            if (r[19].ud[0] != 0)
            {
                r[1].ud[0] = 0x1d20000;
                editMes1(call.ram).tailOn = 0;
                r[2].ud[0] = 8;
                r[1].ud[0] = 0x1d20000;
                editMes1(call.ram).anchorMode = r[2].uw[0];
            }
            r[2].ud[0] = 0x1d20000;
            r[4].ud[0] = 0x1d1b550;
            r[5] = r[21];
            r[6] = r[17];
            r[7].ud[0] = sx(call.sp() + 0x180);
            if (call.callGuest(8, 0x14cfe0, 0x199e40)) // ClsMes::AutoSetSub
                return;
        L199e40:
            r[2].ud[0] = 0x1d20000;
            r[4].ud[0] = 0x1d1b550;
            r[5].ud[0] = sx(call.sp() + 0x180);
            if (call.callGuest(8, 0x14d030, 0x199e54)) // ClsMes::AutoSet
                return;
        L199e54:
        }
        else
        {
            r[1].ud[0] = 0x1d20000;
            editMes1(call.ram).tailOn = 1;
            r[1].ud[0] = 0x1d20000;
            editMes1(call.ram).anchorMode = 0;
            r[2].ud[0] = 0x1d20000;
            r[4].ud[0] = 0x1d1b550;
            r[5] = r[17];
            r[6] = r[21];
            r[7].ud[0] = sx(call.sp() + 0x180);
            if (call.callGuest(8, 0x14cfe0, 0x199e8c)) // ClsMes::AutoSetSub
                return;
        L199e8c:
            r[2].ud[0] = 0x1d20000;
            r[4].ud[0] = 0x1d1b550;
            r[5].ud[0] = sx(call.sp() + 0x180);
            if (call.callGuest(8, 0x14d030, 0x199ea0)) // ClsMes::AutoSet
                return;
        }
    L199ea0:
        r[3].ud[0] = sx(w.edTalkStep);
        r[2].ud[0] = 1;
        if (r[3].ud[0] != r[2].ud[0])
        {
            if (r[3].ud[0] != 0)
            {
                goto L199f18;
            }
            r[2].ud[0] = sx(w.edTalkFirst);
            if (r[2].ud[0] == 0)
                goto L199f18;
            r[1].ud[0] = 0x1d20000;
            editMes1(call.ram).textSpeed = 0;
            r[2].ud[0] = 0x1d20000;
            r[4].ud[0] = 0x1d1b550;
            r[5].ud[0] = sx(w.edTalkPage);
            if (call.callGuest(8, 0x150550, 0x199ee8)) // ClsMes::MakeMesWin
                return;
        L199ee8:
            w.edTalkFirst = r[2].uw[0];
        }
        else
        {
            r[2].ud[0] = sx(w.edTalkFirst);
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = 0x1d20000;
                r[4].ud[0] = 0x1d1b550;
                r[5].ud[0] = sx(w.edTalkPage);
                if (call.callGuest(8, 0x150550, 0x199f14)) // ClsMes::MakeMesWin
                    return;
            L199f14:
                w.edTalkFirst = r[2].uw[0];
            }
        }
    L199f18:
        r[2] = {};
    L199f1c:
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0x190, saves);
    }
    DC_RESUMES(0x199090, 0x1990dc, 0x1990e4, 0x1990f8, 0x199108, 0x19912c, 0x199144, 0x19915c, 0x199174, 0x199188,
               0x19919c, 0x1991b8, 0x1991d8, 0x1991f4, 0x199210, 0x199260, 0x199274, 0x19928c, 0x1992b8, 0x1992c8,
               0x1992d4, 0x1992e8, 0x19930c, 0x199320, 0x199338, 0x199350, 0x199360, 0x199370, 0x1993ac, 0x1993dc,
               0x1993f0, 0x199424, 0x19943c, 0x1994f8, 0x199544, 0x199578, 0x1995f8, 0x199644, 0x199664, 0x199674,
               0x199690, 0x1996ac, 0x1996f8, 0x199734, 0x199774, 0x19978c, 0x1997e0, 0x1997f4, 0x1998fc, 0x199948,
               0x19997c, 0x1999fc, 0x199a48, 0x199a68, 0x199a78, 0x199aac, 0x199b18, 0x199ba0, 0x199bb8, 0x199bc8,
               0x199c78, 0x199cc4, 0x199cf8, 0x199d78, 0x199dc4, 0x199e40, 0x199e54, 0x199e8c, 0x199ea0, 0x199ee8,
               0x199f14);

    // CNPCharacter *EdNowTalkChara(): the villager talked to.
    DC_ROUTINE(0x199070, "EdNowTalkChara__Fv", leaf, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        r[2].ud[0] = sx(w.edTalkChara);
        return;
    }

    // int EdNowTalkCharaInfoID(): its talk's info id.
    DC_ROUTINE(0x199080, "EdNowTalkCharaInfoID__Fv", leaf, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        r[2].ud[0] = sx(w.edTalkInfo);
        return;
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
    DC_ROUTINE(0x198c70, "EdEventBackSpriteDraw__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x198c80: goto L198c80;
        case 0x198c98: goto L198c98;
        case 0x198ca8: goto L198ca8;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x12e280, 0x198c80)) // GetVif1Packet
            return;
    L198c80:
        r[3].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5] = r[2];
        r[6].ud[0] = 0x2e;
        if (call.callGuest(8, 0x133070, 0x198c98)) // CTextureManager::ReloadTexture
            return;
    L198c98:
        r[2].ud[0] = 0x1d50000;
        r[4].ud[0] = 0x1d48f10;
        if (call.callGuest(8, 0x12ba20, 0x198ca8)) // CSpriteTable::DrawTable
            return;
    L198ca8:
        r[2].ud[0] = 1;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x198c70, 0x198c80, 0x198c98, 0x198ca8);

    // GetStackInt(RS_STACKDATA *): it calls fptosi.
    DC_ROUTINE(0x18a350, "GetStackInt__FP12RS_STACKDATA", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x18a374: goto L18a374;
        default: break;
        }
        call.open(0x10, saves);
        r[3].ud[0] = sx(DC_FIELD(ScriptStackData, type, call.ram, r[4].uw[0]));
        r[2].ud[0] = 1;
        if (r[3].ud[0] == r[2].ud[0])
        {
            f[12] = DC_FIELD(ScriptStackData, value, call.ram, r[4].uw[0]);
            if (call.callGuest(8, 0x1110b0, 0x18a374)) // fptosi
                return;
        L18a374:
        }
        else
        {
            r[2].ud[0] = sx(DC_FIELD(ScriptStackData, value, call.ram, r[4].uw[0]));
        }
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x18a350, 0x18a374);

    // GetStackString(RS_STACKDATA *): a leaf (no calls).
    DC_ROUTINE(0x18a3d0, "GetStackString__FP12RS_STACKDATA", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = sx(DC_FIELD(ScriptStackData, value, call.ram, r[4].uw[0]));
        return;
    }

    // SetStack(RS_STACKDATA *, int): a leaf (no calls).
    DC_ROUTINE(0x18a3e0, "SetStack__FP12RS_STACKDATAi", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[6].ud[0] = sx(DC_FIELD(ScriptStackData, type, call.ram, r[4].uw[0]));
        r[3].ud[0] = 3;
        if (r[6].ud[0] == r[3].ud[0])
        {
            r[3].ud[0] = sx(DC_FIELD(ScriptStackData, value, call.ram, r[4].uw[0]));
            DC_MEMBER(ScriptStackData, value, call.ram, r[3].uw[0] + 0x4) = r[5].uw[0];
        }
        return;
    }

    // EdGetEvent(ED_EVENT_POINT *, int, ED_EVENT_PARAM *, float *, float *, float): it calls CheckEventPoint,
    // sceVu0CopyVector, CEditGround::GetPartsObject, GetPosRot, sceVu0SubVector, DistVector, AngleCmp, AngleLimit and
    // others.
    DC_ROUTINE(0x184350, "EdGetEvent__FP14ED_EVENT_POINTiP14ED_EVENT_PARAMPfPff", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {23, 0x80}, {22, 0x70}, {21, 0x60},
                                                                    {20, 0x50}, {19, 0x40}, {18, 0x30}, {17, 0x20},
                                                                    {16, 0x10}};
        switch (call.from)
        {
        case 0x1843c4: goto L1843c4;
        case 0x1843dc: goto L1843dc;
        case 0x1843ec: goto L1843ec;
        case 0x1843fc: goto L1843fc;
        case 0x18440c: goto L18440c;
        case 0x184428: goto L184428;
        case 0x184448: goto L184448;
        case 0x18445c: goto L18445c;
        case 0x184480: goto L184480;
        case 0x18449c: goto L18449c;
        case 0x1844c0: goto L1844c0;
        case 0x1844d0: goto L1844d0;
        case 0x184544: goto L184544;
        case 0x1845a0: goto L1845a0;
        case 0x1845c8: goto L1845c8;
        case 0x1845dc: goto L1845dc;
        case 0x184640: goto L184640;
        case 0x184650: goto L184650;
        case 0x184660: goto L184660;
        case 0x184680: goto L184680;
        case 0x184694: goto L184694;
        case 0x1846a8: goto L1846a8;
        case 0x1846bc: goto L1846bc;
        case 0x1846cc: goto L1846cc;
        case 0x1843b4: goto L1843b4;
        default: break;
        }
        call.open(0x140, saves);
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[22] = r[5];
        r[18] = r[6];
        r[17] = r[7];
        r[16] = r[8];
        f[21] = f[12];
        r[1].ud[0] = 0x1d20000;
        r[23].ud[0] = sx(world().edExchangeInfo.word0C);
        r[20] = r[4];
        r[2].ud[0] = 0xffffffffbf800000ull;
        f[20] = r[2].uw[0];
        r[19] = {};
        goto L1846d8;
        for (;;)
        {
        L1843b4:
            r[4] = r[20];
            f[12] = f[21];
            if (call.callGuest(8, 0x183a60, 0x1843c4)) // CheckEventPoint
                return;
        L1843c4:
            if (r[2].ud[0] != 0)
            {
                r[4].ud[0] = sx(call.sp() + 0xa0);
                r[5].ud[0] = sx(r[20].uw[0] + 0x50);
                if (call.callGuest(8, 0x121830, 0x1843dc)) // sceVu0CopyVector
                    return;
            L1843dc:
                r[4].ud[0] = sx(call.sp() + 0xc0);
                r[5].ud[0] = sx(r[20].uw[0] + 0x80);
                if (call.callGuest(8, 0x121830, 0x1843ec)) // sceVu0CopyVector
                    return;
            L1843ec:
                r[4].ud[0] = sx(call.sp() + 0xb0);
                r[5].ud[0] = sx(r[20].uw[0] + 0x70);
                if (call.callGuest(8, 0x121830, 0x1843fc)) // sceVu0CopyVector
                    return;
            L1843fc:
                r[4].ud[0] = sx(call.sp() + 0xd0);
                r[5].ud[0] = sx(r[20].uw[0] + 0x70);
                if (call.callGuest(8, 0x121830, 0x18440c)) // sceVu0CopyVector
                    return;
            L18440c:
                r[21].ud[0] = sx(DC_FIELD(EdEventPoint, object, call.ram, r[20].uw[0]));
                r[5].ud[0] = sx(DC_FIELD(EdEventPoint, partsNo, call.ram, r[20].uw[0]));
                if (sd(r[5].ud[0]) >= 0)
                {
                    r[4] = r[23];
                    if (call.callGuest(8, 0x1a1880, 0x184428)) // CEditGround::GetPartsObject
                        return;
                L184428:
                    r[21] = r[2];
                    if (r[21].ud[0] == 0)
                        goto L1846d0;
                    r[4] = r[21];
                    r[5].ud[0] = sx(call.sp() + 0xa0);
                    r[6].ud[0] = sx(call.sp() + 0xb0);
                    if (call.callGuest(8, 0x1838f0, 0x184448)) // GetPosRot
                        return;
                L184448:
                    r[4] = r[21];
                    r[5].ud[0] = sx(call.sp() + 0xc0);
                    r[6].ud[0] = sx(call.sp() + 0xd0);
                    if (call.callGuest(8, 0x1838f0, 0x18445c)) // GetPosRot
                        return;
                L18445c:
                }
                else
                {
                    if (r[21].ud[0] != 0)
                    {
                        r[4] = r[21];
                        r[5].ud[0] = sx(call.sp() + 0xa0);
                        r[6].ud[0] = sx(call.sp() + 0xb0);
                        if (call.callGuest(8, 0x1838f0, 0x184480)) // GetPosRot
                            return;
                    }
                L184480:
                    if (r[21].ud[0] != 0)
                    {
                        r[4] = r[21];
                        r[5].ud[0] = sx(call.sp() + 0xc0);
                        r[6].ud[0] = sx(call.sp() + 0xd0);
                        if (call.callGuest(8, 0x1838f0, 0x18449c)) // GetPosRot
                            return;
                    }
                }
            L18449c:
                r[3].ud[0] = sx(DC_FIELD(EdEventPoint, kind, call.ram, r[20].uw[0]));
                r[2].ud[0] = 2;
                if (r[3].ud[0] == r[2].ud[0])
                {
                    r[4].ud[0] = sx(call.sp() + 0xe0);
                    r[5].ud[0] = sx(call.sp() + 0xa0);
                    r[6] = r[17];
                    if (call.callGuest(8, 0x1217b8, 0x1844c0)) // sceVu0SubVector
                        return;
                L1844c0:
                    DC_MEMBER(FVector, y, call.ram, call.sp() + 0xe4) = 0;
                    r[4].ud[0] = sx(call.sp() + 0xe0);
                    if (call.callGuest(8, 0x123560, 0x1844d0)) // DistVector
                        return;
                L1844d0:
                    f[2] = word(call, r[17].uw[0] + 0x4);
                    r[2].ud[0] = 0x3f800000;
                    f[1] = bozo::fsub(call.ctx, f[2], r[2].uw[0]);
                    f[3] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0xa4);
                    {
                        const bool c = bozo::ps2f::lt(f[3], f[1]);
                        call.leaveCondition(c);
                        if (c)
                            goto L184518;
                    }
                    r[2].ud[0] = 0x41a00000;
                    f[1] = bozo::fadd(call.ctx, r[2].uw[0], f[2]);
                    {
                        const bool c = bozo::ps2f::le(f[3], f[1]);
                        call.leaveCondition(c);
                        if (c)
                            goto L184544;
                    }
                L184518:
                    r[2].ud[0] = 0xf0000;
                    r[2].ud[0] = r[2].ud[0] | 0x4240;
                    f[0] = bozo::ps2f::fromInt(r[2].uw[0]);
                }
                else
                {
                    r[4].ud[0] = sx(call.sp() + 0xa0);
                    r[5] = r[17];
                    if (call.callGuest(8, 0x123590, 0x184544)) // DistVector
                        return;
                }
            L184544:
                r[21] = {};
                f[1] = DC_FIELD(EdEventPoint, size.x, call.ram, r[20].uw[0]);
                {
                    const bool c = bozo::ps2f::lt(f[0], f[1]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L1845e8;
                }
                r[21].ud[0] = 1;
                r[3].ud[0] = sx(DC_FIELD(EdEventPoint, kind, call.ram, r[20].uw[0]));
                r[2].ud[0] = 5;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    if (r[3].ud[0] != r[21].ud[0])
                    {
                        r[2].ud[0] = 4;
                        if (r[3].ud[0] != r[2].ud[0])
                        {
                            goto L1845e8;
                        }
                    }
                    f[12] = word(call, r[16].uw[0] + 0x4);
                    f[13] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0xb4);
                    f[14] = gpWord(call, -0x7e00);
                    if (call.callGuest(8, 0x123b30, 0x1845a0)) // AngleCmp
                        return;
                L1845a0:
                    if (r[2].ud[0] == 0)
                        goto L1845e8;
                    r[21] = {};
                }
                else
                {
                    f[1] = word(call, r[16].uw[0] + 0x4);
                    f[0] = gpWord(call, -0x7dcc);
                    f[12] = bozo::fsub(call.ctx, f[1], f[0]);
                    if (call.callGuest(8, 0x123be0, 0x1845c8)) // AngleLimit
                        return;
                L1845c8:
                    f[12] = f[0];
                    f[13] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0xb4);
                    f[14] = gpWord(call, -0x7e00);
                    if (call.callGuest(8, 0x123b30, 0x1845dc)) // AngleCmp
                        return;
                L1845dc:
                    if (r[2].ud[0] != 0)
                    {
                        r[21] = {};
                    }
                }
            L1845e8:
                if (r[21].ud[0] != 0)
                {
                    f[0] = 0;
                    {
                        const bool c = bozo::ps2f::lt(f[20], f[0]);
                        call.leaveCondition(c);
                        if (c)
                            goto L18461c;
                    }
                    f[0] = DC_FIELD(EdEventPoint, size.x, call.ram, r[20].uw[0]);
                    {
                        const bool c = bozo::ps2f::le(f[20], f[0]);
                        call.leaveCondition(c);
                        if (c)
                            goto L1846d0;
                    }
                L18461c:
                    f[20] = DC_FIELD(EdEventPoint, size.x, call.ram, r[20].uw[0]);
                    DC_FIELD(EdEventParam, kind, call.ram, r[18].uw[0]) = DC_FIELD(EdEventPoint, kind, call.ram, r[20].uw[0]);
                    r[2].ud[0] = sx(DC_FIELD(EdEventPoint, partsNo, call.ram, r[20].uw[0]));
                    DC_FIELD(EdEventParam, partsObject, call.ram, r[18].uw[0]) = r[2].uw[0];
                    r[4].ud[0] = sx(r[18].uw[0] + 0x10);
                    r[5].ud[0] = sx(call.sp() + 0xa0);
                    if (call.callGuest(8, 0x121830, 0x184640)) // sceVu0CopyVector
                        return;
                L184640:
                    r[4].ud[0] = sx(r[18].uw[0] + 0x20);
                    r[5].ud[0] = sx(call.sp() + 0xc0);
                    if (call.callGuest(8, 0x121830, 0x184650)) // sceVu0CopyVector
                        return;
                L184650:
                    r[4].ud[0] = sx(r[18].uw[0] + 0x30);
                    r[5].ud[0] = sx(call.sp() + 0xb0);
                    if (call.callGuest(8, 0x121830, 0x184660)) // sceVu0CopyVector
                        return;
                L184660:
                    r[2].ud[0] = 0x270000;
                    r[2].ud[0] = 0x269940;
                    r[3].ud[0] = sx(call.sp() + 0xf0);
                    lq(call.ram, r[2].uw[0], &r[2]);
                    sq(call.ram, r[3].uw[0], &r[2]);
                    r[4].ud[0] = sx(call.sp() + 0x100);
                    if (call.callGuest(8, 0x1218a8, 0x184680)) // sceVu0UnitMatrix
                        return;
                L184680:
                    r[4].ud[0] = sx(call.sp() + 0x100);
                    r[5] = r[4];
                    f[12] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0xb4);
                    if (call.callGuest(8, 0x121a98, 0x184694)) // sceVu0RotMatrixY
                        return;
                L184694:
                    r[4].ud[0] = sx(call.sp() + 0xf0);
                    r[5].ud[0] = sx(call.sp() + 0x100);
                    r[6] = r[4];
                    if (call.callGuest(8, 0x121588, 0x1846a8)) // sceVu0ApplyMatrix
                        return;
                L1846a8:
                    r[4].ud[0] = sx(call.sp() + 0xf0);
                    r[5] = r[4];
                    r[6].ud[0] = sx(call.sp() + 0xa0);
                    if (call.callGuest(8, 0x1217a0, 0x1846bc)) // sceVu0AddVector
                        return;
                L1846bc:
                    r[4].ud[0] = sx(r[18].uw[0] + 0x40);
                    r[5].ud[0] = sx(call.sp() + 0xf0);
                    if (call.callGuest(8, 0x121830, 0x1846cc)) // sceVu0CopyVector
                        return;
                L1846cc:
                    DC_FIELD(EdEventParam, point, call.ram, r[18].uw[0]) = r[20].uw[0];
                }
            }
        L1846d0:
            r[19].ud[0] = sx(r[19].uw[0] + 0x1);
            r[20].ud[0] = sx(r[20].uw[0] + 0x90);
        L1846d8:
            r[2].ud[0] = sd(r[19].ud[0]) < sd(r[22].ud[0]) ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1843b4))
                return;
        }
        f[0] = 0;
        {
            const bool c = bozo::ps2f::le(f[20], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L184708;
        }
        r[2].ud[0] = 1;
        goto L18470c;
    L184708:
        r[2] = {};
    L18470c:
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
    out:
        call.close(0x140, saves);
    }
    DC_RESUMES(0x184350, 0x1843c4, 0x1843dc, 0x1843ec, 0x1843fc, 0x18440c, 0x184428, 0x184448, 0x18445c, 0x184480,
               0x18449c, 0x1844c0, 0x1844d0, 0x184544, 0x1845a0, 0x1845c8, 0x1845dc, 0x184640, 0x184650, 0x184660,
               0x184680, 0x184694, 0x1846a8, 0x1846bc, 0x1846cc, 0x1843b4);

    // ClearObjAnime(int): it calls GetObjAnime.
    DC_ROUTINE(0x18a230, "ClearObjAnime__Fi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x18a24c: goto L18a24c;
        case 0x18a28c: goto L18a28c;
        default: break;
        }
        call.open(0x10, saves);
        if (sd(r[4].ud[0]) < 0)
        {
            r[6] = {};
            goto L18a270;
            for (;;)
            {
            L18a24c:
                r[5].ud[0] = sx(0xffffffff);
                r[4].ud[0] = sx(((r[6].uw[0] << 3) + r[6].uw[0]) << 4);
                r[3].ud[0] = 0x1d40000;
                r[3].ud[0] = sx(0x1d3e5b0u + r[4].uw[0]);
                DC_MEMBER(ObjAnimeSeq, type, call.ram, r[3].uw[0]) = r[5].uw[0];
                r[6].ud[0] = sx(r[6].uw[0] + 0x1);
            L18a270:
                r[3].ud[0] = sd(r[6].ud[0]) < 16 ? 1 : 0;
                if (r[3].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x18a24c))
                    return;
            }
        }
        else
        {
            if (call.callGuest(8, 0x18a1f0, 0x18a28c)) // GetObjAnime
                return;
        L18a28c:
            if (r[2].ud[0] != 0)
            {
                r[3].ud[0] = sx(0xffffffff);
                DC_FIELD(ObjAnimeSeq, type, call.ram, r[2].uw[0]) = r[3].uw[0];
            }
        }
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x18a230, 0x18a24c, 0x18a28c);

    // SetWorkFlag(int, int): a leaf (no calls).
    DC_ROUTINE(0x18a2d0, "SetWorkFlag__Fii", leaf, v0)
    {
        auto &r = call.ctx->r;
        if (sd(r[4].ud[0]) >= 0)
        {
            r[2].ud[0] = sd(r[4].ud[0]) < 32 ? 1 : 0;
            if (r[2].ud[0] != 0)
                goto L18a2f0;
        }
        r[2] = {};
        goto L18a308;
    L18a2f0:
        r[3].ud[0] = sx(r[4].uw[0] << 2);
        r[2].ud[0] = 0x1d40000;
        r[2].ud[0] = sx(0x1d3ef90u + r[3].uw[0]);
        word(call, r[2].uw[0]) = r[5].uw[0];
        r[2].ud[0] = 1;
    L18a308:
        return;
    }

    // GetWorkFlag(int): a leaf (no calls).
    DC_ROUTINE(0x18a310, "GetWorkFlag__Fi", leaf, v0)
    {
        auto &r = call.ctx->r;
        if (sd(r[4].ud[0]) >= 0)
        {
            r[2].ud[0] = sd(r[4].ud[0]) < 32 ? 1 : 0;
            if (r[2].ud[0] != 0)
                goto L18a330;
        }
        r[2] = {};
        goto L18a348;
    L18a330:
        r[3].ud[0] = sx(r[4].uw[0] << 2);
        r[2].ud[0] = 0x1d40000;
        r[2].ud[0] = sx(0x1d3ef90u + r[3].uw[0]);
        r[2].ud[0] = sx(word(call, r[2].uw[0]));
    L18a348:
        return;
    }

    // GetStackFloat(RS_STACKDATA *): a leaf (no calls).
    DC_ROUTINE(0x18a3a0, "GetStackFloat__FP12RS_STACKDATA", leaf, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        r[2].ud[0] = sx(DC_FIELD(ScriptStackData, type, call.ram, r[4].uw[0]));
        if (r[2].ud[0] == 0)
        {
            f[0] = bozo::ps2f::fromInt(DC_FIELD(ScriptStackData, value, call.ram, r[4].uw[0]));
        }
        else
        {
            f[0] = DC_FIELD(ScriptStackData, value, call.ram, r[4].uw[0]);
        }
        return;
    }

    // SetStack(RS_STACKDATA *, float): a leaf (no calls).
    DC_ROUTINE(0x18a400, "SetStack__FP12RS_STACKDATAf", leaf, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        r[5].ud[0] = sx(DC_FIELD(ScriptStackData, type, call.ram, r[4].uw[0]));
        r[3].ud[0] = 3;
        if (r[5].ud[0] == r[3].ud[0])
        {
            r[3].ud[0] = sx(DC_FIELD(ScriptStackData, value, call.ram, r[4].uw[0]));
            DC_MEMBER(ScriptStackData, value, call.ram, r[3].uw[0] + 0x4) = f[12];
        }
        return;
    }

    // PrintMemory(): a leaf (no calls).
    DC_ROUTINE(0x18a420, "PrintMemory__Fv", leaf, v0)
    {
        return;
    }

    // GetObjHandle(int): a leaf (no calls).
    DC_ROUTINE(0x18a430, "GetObjHandle__Fi", leaf, v0)
    {
        auto &r = call.ctx->r;
        if (sd(r[4].ud[0]) >= 0)
        {
            r[2].ud[0] = sd(r[4].ud[0]) < 32 ? 1 : 0;
            if (r[2].ud[0] != 0)
                goto L18a450;
        }
        r[2] = {};
        goto L18a468;
    L18a450:
        r[3].ud[0] = sx(((r[4].uw[0] << 3) - r[4].uw[0]) << 3);
        r[2].ud[0] = 0x1d40000;
        r[2].ud[0] = sx(0x1d3d620u + r[3].uw[0]);
    L18a468:
        return;
    }

    // SetObjHandle(int, CMapParts *, char *): it calls GetObjHandle, memset, CMapObject::GetCollisionFrame,
    // CFrame::SetPosition, CFrame::SetRotation, CFrame::SearchFrame.
    DC_ROUTINE(0x18a470, "SetObjHandle__FiP9CMapPartsPc", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x18a498: goto L18a498;
        case 0x18a4ec: goto L18a4ec;
        case 0x18a51c: goto L18a51c;
        case 0x18a55c: goto L18a55c;
        case 0x18a574: goto L18a574;
        case 0x18a594: goto L18a594;
        case 0x18a5ec: goto L18a5ec;
        case 0x18a5c8: goto L18a5c8;
        default: break;
        }
        call.open(0x50, saves);
        r[19] = r[5];
        r[18] = r[6];
        if (call.callGuest(8, 0x18a430, 0x18a498)) // GetObjHandle
            return;
    L18a498:
        r[16] = r[2];
        if (r[16].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            if (r[19].ud[0] == 0)
            {
                r[2] = {};
                goto L18a614;
            }
            if (r[18].ud[0] == 0)
            {
                r[2] = {};
                goto L18a614;
            }
            r[4] = r[16];
            r[5] = {};
            r[6].ud[0] = 0x38;
            if (call.callGuest(8, 0x103568, 0x18a4ec)) // memset
                return;
        L18a4ec:
            r[17] = {};
            DC_FIELD(ObjectHandle, frames[0], call.ram, r[16].uw[0]) = DC_FIELD(CMapParts, frames[0], call.ram, r[19].uw[0]);
            DC_FIELD(ObjectHandle, frames[1], call.ram, r[16].uw[0]) = DC_FIELD(CMapParts, frames[1], call.ram, r[19].uw[0]);
            DC_FIELD(ObjectHandle, frames[2], call.ram, r[16].uw[0]) = DC_FIELD(CMapParts, frames[2], call.ram, r[19].uw[0]);
            r[2].ud[0] = sx(DC_FIELD(CMapParts, frames[3], call.ram, r[19].uw[0]));
            DC_FIELD(ObjectHandle, frames[3], call.ram, r[16].uw[0]) = r[2].uw[0];
            r[4] = r[19];
            if (call.callGuest(8, 0x1574f0, 0x18a51c)) // CMapObject::GetCollisionFrame
                return;
        L18a51c:
            DC_FIELD(ObjectHandle, frames[4], call.ram, r[16].uw[0]) = r[2].uw[0];
            DC_FIELD(ObjectHandle, frames[5], call.ram, r[16].uw[0]) = DC_FIELD(CMapParts, extraModelA, call.ram, r[19].uw[0]);
            r[2].ud[0] = sx(DC_FIELD(CMapParts, extraModelB, call.ram, r[19].uw[0]));
            DC_FIELD(ObjectHandle, frames[6], call.ram, r[16].uw[0]) = r[2].uw[0];
            r[4].ud[0] = sx(DC_FIELD(CMapParts, collisionFrame2, call.ram, r[19].uw[0]));
            if (r[4].ud[0] == 0)
            {
                r[2] = {};
            }
            else
            {
                f[12] = DC_FIELD(CMapParts, positionX, call.ram, r[19].uw[0]);
                f[13] = DC_FIELD(CMapParts, positionY, call.ram, r[19].uw[0]);
                f[14] = DC_FIELD(CMapParts, positionZ, call.ram, r[19].uw[0]);
                if (call.callGuest(8, 0x127e80, 0x18a55c)) // CFrame::SetPosition
                    return;
            L18a55c:
                r[4].ud[0] = sx(DC_FIELD(CMapParts, collisionFrame2, call.ram, r[19].uw[0]));
                f[12] = DC_FIELD(CMapParts, rotationX, call.ram, r[19].uw[0]);
                f[13] = DC_FIELD(CMapParts, rotationY, call.ram, r[19].uw[0]);
                f[14] = DC_FIELD(CMapParts, rotationZ, call.ram, r[19].uw[0]);
                if (call.callGuest(8, 0x128dc0, 0x18a574)) // CFrame::SetRotation
                    return;
            L18a574:
                r[2].ud[0] = sx(DC_FIELD(CMapParts, collisionFrame2, call.ram, r[19].uw[0]));
            }
            DC_FIELD(ObjectHandle, frames[7], call.ram, r[16].uw[0]) = r[2].uw[0];
            r[2].ud[0] = sx(DC_FIELD(CMapParts, subFrame, call.ram, r[19].uw[0]));
            DC_FIELD(ObjectHandle, frames[8], call.ram, r[16].uw[0]) = r[2].uw[0];
            r[17].ud[0] = sx(r[17].uw[0] + 0x9);
            goto L18a5a4;
            for (;;)
            {
            L18a594:
                r[2].ud[0] = sx((r[17].uw[0] << 2) + r[16].uw[0]);
                DC_ELEMENT(ObjectHandle, frames, call.ram, r[2].uw[0] + 0x8) = 0;
                r[17].ud[0] = sx(r[17].uw[0] + 0x1);
            L18a5a4:
                r[2].ud[0] = sd(r[17].ud[0]) < 12 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x18a594))
                    return;
            }
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[18].uw[0])));
            if (r[2].ud[0] != 0)
            {
                r[17] = {};
                goto L18a5f4;
                for (;;)
                {
                L18a5c8:
                    r[2].ud[0] = sx((r[17].uw[0] << 2) + r[16].uw[0]);
                    r[19].ud[0] = sx(r[2].uw[0] + 0x8);
                    r[4].ud[0] = sx(DC_ELEMENT(ObjectHandle, frames, call.ram, r[2].uw[0] + 0x8));
                    if (r[4].ud[0] != 0)
                    {
                        r[5] = r[18];
                        if (call.callGuest(8, 0x128700, 0x18a5ec)) // CFrame::SearchFrame
                            return;
                    L18a5ec:
                        DC_ELEMENT(ObjectHandle, frames, call.ram, r[19].uw[0]) = r[2].uw[0];
                    }
                    r[17].ud[0] = sx(r[17].uw[0] + 0x1);
                L18a5f4:
                    r[2].ud[0] = sd(r[17].ud[0]) < 12 ? 1 : 0;
                    if (r[2].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x18a5c8))
                        return;
                }
                DC_FIELD(ObjectHandle, mapParts, call.ram, r[16].uw[0]) = 0;
            }
            else
            {
                DC_FIELD(ObjectHandle, mapParts, call.ram, r[16].uw[0]) = r[19].uw[0];
            }
            r[2].ud[0] = 1;
        }
    L18a614:
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x18a470, 0x18a498, 0x18a4ec, 0x18a51c, 0x18a55c, 0x18a574, 0x18a594, 0x18a5ec, 0x18a5c8);

    // SetObjHandle(int, CCharacter *, char *): it calls GetObjHandle, memset, CFrame::SearchFrame.
    DC_ROUTINE(0x18a640, "SetObjHandle__FiP10CCharacterPc", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x18a668: goto L18a668;
        case 0x18a6bc: goto L18a6bc;
        case 0x18a6dc: goto L18a6dc;
        case 0x18a734: goto L18a734;
        case 0x18a710: goto L18a710;
        default: break;
        }
        call.open(0x50, saves);
        r[19] = r[5];
        r[18] = r[6];
        if (call.callGuest(8, 0x18a430, 0x18a668)) // GetObjHandle
            return;
    L18a668:
        r[16] = r[2];
        if (r[16].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            if (r[19].ud[0] == 0)
            {
                r[2] = {};
                goto L18a75c;
            }
            if (r[18].ud[0] == 0)
            {
                r[2] = {};
                goto L18a75c;
            }
            r[4] = r[16];
            r[5] = {};
            r[6].ud[0] = 0x38;
            if (call.callGuest(8, 0x103568, 0x18a6bc)) // memset
                return;
        L18a6bc:
            r[17] = {};
            DC_FIELD(ObjectHandle, frames[0], call.ram, r[16].uw[0]) = DC_FIELD(CCharacter, rootFrame, call.ram, r[19].uw[0]);
            r[2].ud[0] = sx(DC_FIELD(CCharacter, partFrame, call.ram, r[19].uw[0]));
            DC_FIELD(ObjectHandle, frames[1], call.ram, r[16].uw[0]) = r[2].uw[0];
            r[17].ud[0] = sx(r[17].uw[0] + 0x2);
            goto L18a6ec;
            for (;;)
            {
            L18a6dc:
                r[2].ud[0] = sx((r[17].uw[0] << 2) + r[16].uw[0]);
                DC_ELEMENT(ObjectHandle, frames, call.ram, r[2].uw[0] + 0x8) = 0;
                r[17].ud[0] = sx(r[17].uw[0] + 0x1);
            L18a6ec:
                r[2].ud[0] = sd(r[17].ud[0]) < 12 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x18a6dc))
                    return;
            }
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[18].uw[0])));
            if (r[2].ud[0] != 0)
            {
                r[17] = {};
                goto L18a73c;
                for (;;)
                {
                L18a710:
                    r[2].ud[0] = sx((r[17].uw[0] << 2) + r[16].uw[0]);
                    r[19].ud[0] = sx(r[2].uw[0] + 0x8);
                    r[4].ud[0] = sx(DC_ELEMENT(ObjectHandle, frames, call.ram, r[2].uw[0] + 0x8));
                    if (r[4].ud[0] != 0)
                    {
                        r[5] = r[18];
                        if (call.callGuest(8, 0x128700, 0x18a734)) // CFrame::SearchFrame
                            return;
                    L18a734:
                        DC_ELEMENT(ObjectHandle, frames, call.ram, r[19].uw[0]) = r[2].uw[0];
                    }
                    r[17].ud[0] = sx(r[17].uw[0] + 0x1);
                L18a73c:
                    r[2].ud[0] = sd(r[17].ud[0]) < 12 ? 1 : 0;
                    if (r[2].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x18a710))
                        return;
                }
                DC_FIELD(ObjectHandle, mapParts, call.ram, r[16].uw[0]) = 0;
            }
            else
            {
                DC_FIELD(ObjectHandle, character, call.ram, r[16].uw[0]) = r[19].uw[0];
            }
            r[2].ud[0] = 1;
        }
    L18a75c:
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x18a640, 0x18a668, 0x18a6bc, 0x18a6dc, 0x18a734, 0x18a710);

    // SetObjHandle(int, CFrame *): it calls GetObjHandle, memset.
    DC_ROUTINE(0x18a780, "SetObjHandle__FiP6CFrame", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x18a79c: goto L18a79c;
        case 0x18a7c8: goto L18a7c8;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = r[5];
        if (call.callGuest(8, 0x18a430, 0x18a79c)) // GetObjHandle
            return;
    L18a79c:
        r[16] = r[2];
        if (r[17].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[4] = r[16];
            r[5] = {};
            r[6].ud[0] = 0x38;
            if (call.callGuest(8, 0x103568, 0x18a7c8)) // memset
                return;
        L18a7c8:
            DC_FIELD(ObjectHandle, frames[0], call.ram, r[16].uw[0]) = r[17].uw[0];
            r[2].ud[0] = 1;
        }
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x18a780, 0x18a79c, 0x18a7c8);

    // obj_draw(OBJ_HANDLE *, int): a leaf (no calls).
    DC_ROUTINE(0x18a7f0, "obj_draw__FP10OBJ_HANDLEi", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x18a834: goto L18a834;
        default: break;
        }
        if (r[4].ud[0] != 0)
        {
            r[6].ud[0] = 2;
            r[7].ud[0] = 4;
            if (r[5].ud[0] != 0)
            {
                r[6].ud[0] = 1;
                r[7] = r[6];
            }
            r[3].ud[0] = sx(DC_FIELD(ObjectHandle, mapParts, call.ram, r[4].uw[0]));
            if (r[3].ud[0] != 0)
            {
                DC_FIELD(CMapParts, shown, call.ram, r[3].uw[0]) = r[5].uw[0];
                goto L18a868;
            }
            r[5] = {};
            goto L18a85c;
            for (;;)
            {
            L18a834:
                r[3].ud[0] = sx((r[5].uw[0] << 2) + r[4].uw[0]);
                r[8].ud[0] = sx(r[3].uw[0] + 0x8);
                r[3].ud[0] = sx(DC_ELEMENT(ObjectHandle, frames, call.ram, r[3].uw[0] + 0x8));
                if (r[3].ud[0] != 0)
                {
                    DC_FIELD(CFrame, attr.drawFlags, call.ram, r[3].uw[0]) = static_cast<uint16_t>(r[6].uw[0]);
                    r[3].ud[0] = sx(DC_ELEMENT(ObjectHandle, frames, call.ram, r[8].uw[0]));
                    DC_FIELD(CFrame, collisionFlags, call.ram, r[3].uw[0]) = r[7].uw[0];
                }
                r[5].ud[0] = sx(r[5].uw[0] + 0x1);
            L18a85c:
                r[3].ud[0] = sd(r[5].ud[0]) < 12 ? 1 : 0;
                if (r[3].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x18a834))
                    return;
            }
        }
    L18a868:
        return;
    }
    DC_RESUMES(0x18a7f0, 0x18a834);

    // set_obj_pos(OBJ_HANDLE *, float *): it calls CFrame::SetPosition.
    DC_ROUTINE(0x18a870, "set_obj_pos__FP10OBJ_HANDLEPf", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x18a8a8: goto L18a8a8;
        case 0x18a8cc: goto L18a8cc;
        case 0x18a900: goto L18a900;
        case 0x18a8e0: goto L18a8e0;
        default: break;
        }
        call.open(0x40, saves);
        r[18] = r[4];
        r[17] = r[5];
        r[4].ud[0] = sx(DC_FIELD(ObjectHandle, mapParts, call.ram, r[4].uw[0]));
        if (r[4].ud[0] != 0)
        {
            r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, setPositionPtr, call.ram, DC_FIELD(CMapParts, vtable, call.ram, r[4].uw[0]) + 0x14));
            if (call.callGuest(8, r[25].uw[0], 0x18a8a8))
                return;
        L18a8a8:
        }
        else
        {
            r[4].ud[0] = sx(DC_FIELD(ObjectHandle, character, call.ram, r[18].uw[0]));
            if (r[4].ud[0] != 0)
            {
                r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, setPositionPtr, call.ram, DC_FIELD(CCharacter, vtable, call.ram, r[4].uw[0]) + 0x14));
                if (call.callGuest(8, r[25].uw[0], 0x18a8cc))
                    return;
            L18a8cc:
                goto L18a910;
            }
            r[16] = {};
            goto L18a904;
            for (;;)
            {
            L18a8e0:
                r[3].ud[0] = sx((r[16].uw[0] << 2) + r[18].uw[0]);
                r[4].ud[0] = sx(DC_ELEMENT(ObjectHandle, frames, call.ram, r[3].uw[0] + 0x8));
                if (r[4].ud[0] != 0)
                {
                    r[5] = r[17];
                    if (call.callGuest(8, 0x127ee0, 0x18a900)) // CFrame::SetPosition
                        return;
                }
            L18a900:
                r[16].ud[0] = sx(r[16].uw[0] + 0x1);
            L18a904:
                r[3].ud[0] = sd(r[16].ud[0]) < 12 ? 1 : 0;
                if (r[3].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x18a8e0))
                    return;
            }
        }
    L18a910:
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x18a870, 0x18a8a8, 0x18a8cc, 0x18a900, 0x18a8e0);

    // get_obj_pos(OBJ_HANDLE *, float *): it calls CMapParts::GetPosition, sceVu0CopyVector.
    DC_ROUTINE(0x18a930, "get_obj_pos__FP10OBJ_HANDLEPf", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x18a950: goto L18a950;
        case 0x18a978: goto L18a978;
        case 0x18a9b0: goto L18a9b0;
        case 0x18a98c: goto L18a98c;
        default: break;
        }
        call.open(0x10, saves);
        r[3].ud[0] = sx(DC_FIELD(ObjectHandle, mapParts, call.ram, r[4].uw[0]));
        if (r[3].ud[0] != 0)
        {
            r[4] = r[3];
            if (call.callGuest(8, 0x19a7b0, 0x18a950)) // CMapParts::GetPosition
                return;
        L18a950:
        }
        else
        {
            r[3].ud[0] = sx(DC_FIELD(ObjectHandle, character, call.ram, r[4].uw[0]));
            if (r[3].ud[0] != 0)
            {
                r[4] = r[3];
                r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getPositionPtr, call.ram, DC_FIELD(CCharacter, vtable, call.ram, r[3].uw[0]) + 0xa0));
                if (call.callGuest(8, r[25].uw[0], 0x18a978))
                    return;
            L18a978:
                goto L18a9c8;
            }
            r[6] = {};
            goto L18a9bc;
            for (;;)
            {
            L18a98c:
                r[3].ud[0] = sx(word(call, ((r[6].uw[0] << 2) + r[4].uw[0]) + 0x8));
                if (r[3].ud[0] != 0)
                {
                    r[4] = r[5];
                    r[5].ud[0] = sx(r[3].uw[0] + 0x220);
                    if (call.callGuest(8, 0x121830, 0x18a9b0)) // sceVu0CopyVector
                        return;
                L18a9b0:
                    goto L18a9c8;
                }
                r[6].ud[0] = sx(r[6].uw[0] + 0x1);
            L18a9bc:
                r[3].ud[0] = sd(r[6].ud[0]) < 12 ? 1 : 0;
                if (r[3].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x18a98c))
                    return;
            }
        }
    L18a9c8:
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x18a930, 0x18a950, 0x18a978, 0x18a9b0, 0x18a98c);

    // get_obj_world_pos(OBJ_HANDLE *, float *): it calls CMapParts::GetPosition, CFrame::GetWorldPosition.
    DC_ROUTINE(0x18a9e0, "get_obj_world_pos__FP10OBJ_HANDLEPf", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x18aa00: goto L18aa00;
        case 0x18aa28: goto L18aa28;
        case 0x18aa74: goto L18aa74;
        case 0x18aa50: goto L18aa50;
        default: break;
        }
        call.open(0x20, saves);
        r[3].ud[0] = sx(DC_FIELD(ObjectHandle, mapParts, call.ram, r[4].uw[0]));
        if (r[3].ud[0] != 0)
        {
            r[4] = r[3];
            if (call.callGuest(8, 0x19a7b0, 0x18aa00)) // CMapParts::GetPosition
                return;
        L18aa00:
        }
        else
        {
            r[3].ud[0] = sx(DC_FIELD(ObjectHandle, character, call.ram, r[4].uw[0]));
            if (r[3].ud[0] != 0)
            {
                r[4] = r[3];
                r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getPositionPtr, call.ram, DC_FIELD(CCharacter, vtable, call.ram, r[3].uw[0]) + 0xa0));
                if (call.callGuest(8, r[25].uw[0], 0x18aa28))
                    return;
            L18aa28:
                goto L18aa8c;
            }
            r[3].ud[0] = 0x270000;
            r[3].ud[0] = 0x269ad0;
            r[6].ud[0] = sx(call.sp() + 0x10);
            lq(call.ram, r[3].uw[0], &r[3]);
            sq(call.ram, r[6].uw[0], &r[3]);
            r[6] = {};
            goto L18aa80;
            for (;;)
            {
            L18aa50:
                r[3].ud[0] = sx(word(call, ((r[6].uw[0] << 2) + r[4].uw[0]) + 0x8));
                if (r[3].ud[0] != 0)
                {
                    r[4] = r[3];
                    r[6].ud[0] = sx(call.sp() + 0x10);
                    if (call.callGuest(8, 0x128d60, 0x18aa74)) // CFrame::GetWorldPosition
                        return;
                L18aa74:
                    goto L18aa8c;
                }
                r[6].ud[0] = sx(r[6].uw[0] + 0x1);
            L18aa80:
                r[3].ud[0] = sd(r[6].ud[0]) < 12 ? 1 : 0;
                if (r[3].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x18aa50))
                    return;
            }
        }
    L18aa8c:
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x18a9e0, 0x18aa00, 0x18aa28, 0x18aa74, 0x18aa50);

    // set_obj_rot(OBJ_HANDLE *, float *): it calls CFrame::SetRotType, CFrame::SetRotation.
    DC_ROUTINE(0x18aaa0, "set_obj_rot__FP10OBJ_HANDLEPf", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x18aae8: goto L18aae8;
        case 0x18ab18: goto L18ab18;
        case 0x18ab50: goto L18ab50;
        case 0x18ab68: goto L18ab68;
        case 0x18ab2c: goto L18ab2c;
        default: break;
        }
        call.open(0x50, saves);
        r[19] = r[4];
        r[18] = r[5];
        r[4].ud[0] = sx(DC_FIELD(ObjectHandle, mapParts, call.ram, r[4].uw[0]));
        if (r[4].ud[0] != 0)
        {
            f[12] = DC_FIELD(FVector, x, call.ram, r[18].uw[0]);
            f[13] = DC_FIELD(FVector, y, call.ram, r[18].uw[0]);
            f[14] = DC_FIELD(FVector, z, call.ram, r[18].uw[0]);
            r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, setRotationXyz, call.ram, DC_FIELD(CMapParts, vtable, call.ram, r[4].uw[0]) + 0x30));
            if (call.callGuest(8, r[25].uw[0], 0x18aae8))
                return;
        L18aae8:
        }
        else
        {
            r[4].ud[0] = sx(DC_FIELD(ObjectHandle, character, call.ram, r[19].uw[0]));
            if (r[4].ud[0] != 0)
            {
                f[12] = DC_FIELD(FVector, x, call.ram, r[18].uw[0]);
                f[13] = DC_FIELD(FVector, y, call.ram, r[18].uw[0]);
                f[14] = DC_FIELD(FVector, z, call.ram, r[18].uw[0]);
                r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, setRotationXyz, call.ram, DC_FIELD(CCharacter, vtable, call.ram, r[4].uw[0]) + 0x30));
                if (call.callGuest(8, r[25].uw[0], 0x18ab18))
                    return;
            L18ab18:
                goto L18ab78;
            }
            r[16] = {};
            goto L18ab6c;
            for (;;)
            {
            L18ab2c:
                r[3].ud[0] = sx((r[16].uw[0] << 2) + r[19].uw[0]);
                r[17].ud[0] = sx(r[3].uw[0] + 0x8);
                r[4].ud[0] = sx(DC_ELEMENT(ObjectHandle, frames, call.ram, r[3].uw[0] + 0x8));
                if (r[4].ud[0] != 0)
                {
                    r[5].ud[0] = 2;
                    if (call.callGuest(8, 0x128e80, 0x18ab50)) // CFrame::SetRotType
                        return;
                L18ab50:
                    r[4].ud[0] = sx(DC_ELEMENT(ObjectHandle, frames, call.ram, r[17].uw[0]));
                    f[12] = DC_FIELD(FVector, x, call.ram, r[18].uw[0]);
                    f[13] = DC_FIELD(FVector, y, call.ram, r[18].uw[0]);
                    f[14] = DC_FIELD(FVector, z, call.ram, r[18].uw[0]);
                    if (call.callGuest(8, 0x128dc0, 0x18ab68)) // CFrame::SetRotation
                        return;
                }
            L18ab68:
                r[16].ud[0] = sx(r[16].uw[0] + 0x1);
            L18ab6c:
                r[3].ud[0] = sd(r[16].ud[0]) < 12 ? 1 : 0;
                if (r[3].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x18ab2c))
                    return;
            }
        }
    L18ab78:
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x18aaa0, 0x18aae8, 0x18ab18, 0x18ab50, 0x18ab68, 0x18ab2c);

    // get_obj_rot(OBJ_HANDLE *, float *): it calls CFrame::GetRotation.
    DC_ROUTINE(0x18aba0, "get_obj_rot__FP10OBJ_HANDLEPf", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x18abc8: goto L18abc8;
        case 0x18abf0: goto L18abf0;
        case 0x18ac24: goto L18ac24;
        case 0x18ac04: goto L18ac04;
        default: break;
        }
        call.open(0x10, saves);
        r[3].ud[0] = sx(DC_FIELD(ObjectHandle, mapParts, call.ram, r[4].uw[0]));
        if (r[3].ud[0] != 0)
        {
            r[4] = r[3];
            r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, getRotationPtr, call.ram, DC_FIELD(CMapParts, vtable, call.ram, r[3].uw[0]) + 0x58));
            if (call.callGuest(8, r[25].uw[0], 0x18abc8))
                return;
        L18abc8:
        }
        else
        {
            r[3].ud[0] = sx(DC_FIELD(ObjectHandle, character, call.ram, r[4].uw[0]));
            if (r[3].ud[0] != 0)
            {
                r[4] = r[3];
                r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getRotationPtr, call.ram, DC_FIELD(CCharacter, vtable, call.ram, r[3].uw[0]) + 0x58));
                if (call.callGuest(8, r[25].uw[0], 0x18abf0))
                    return;
            L18abf0:
                goto L18ac3c;
            }
            r[6] = {};
            goto L18ac30;
            for (;;)
            {
            L18ac04:
                r[3].ud[0] = sx(word(call, ((r[6].uw[0] << 2) + r[4].uw[0]) + 0x8));
                if (r[3].ud[0] != 0)
                {
                    r[4] = r[3];
                    if (call.callGuest(8, 0x128e30, 0x18ac24)) // CFrame::GetRotation
                        return;
                L18ac24:
                    goto L18ac3c;
                }
                r[6].ud[0] = sx(r[6].uw[0] + 0x1);
            L18ac30:
                r[3].ud[0] = sd(r[6].ud[0]) < 12 ? 1 : 0;
                if (r[3].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x18ac04))
                    return;
            }
        }
    L18ac3c:
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x18aba0, 0x18abc8, 0x18abf0, 0x18ac24, 0x18ac04);

    // EdEventFinish(): it calls CFrame::DeleteReference.
    DC_ROUTINE(0x197a50, "EdEventFinish__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x197a98: goto L197a98;
        case 0x197ab4: goto L197ab4;
        default: break;
        }
        call.open(0x10, saves);
        r[1].ud[0] = 0x1d40000;
        edEventInfo(call.ram).drawBack = 0;
        r[1].ud[0] = 0x1d40000;
        edEventInfo(call.ram).drawShadow = 0;
        r[1].ud[0] = 0x1d40000;
        edEventInfo(call.ram).screenFilter = 0;
        r[1].ud[0] = 0x1d40000;
        edEventInfo(call.ram).lightChanged = 0;
        r[2].ud[0] = 0xffffffffbf800000ull;
        r[1].ud[0] = 0x1d40000;
        edEventInfo(call.ram).windW = r[2].uw[0];
        r[1].ud[0] = 0x1d40000;
        r[2].ud[0] = sx(edEventInfo(call.ram).player);
        r[4].ud[0] = sx(DC_FIELD(CCharacter, rootFrame, call.ram, r[2].uw[0]));
        if (call.callGuest(8, 0x1281a0, 0x197a98)) // C::DeleteReference
            return;
    L197a98:
        r[1].ud[0] = 0x1d40000;
        r[2].ud[0] = sx(edEventInfo(call.ram).player);
        r[4].ud[0] = sx(DC_FIELD(CCharacter, partFrame, call.ram, r[2].uw[0]));
        if (r[4].ud[0] != 0)
        {
            if (call.callGuest(8, 0x1281a0, 0x197ab4)) // C::DeleteReference
                return;
        }
    L197ab4:
        r[2].ud[0] = 1;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x197a50, 0x197a98, 0x197ab4);
}
