// Event checks: the dungeon's event data, the town editor's time windows; MGSetAmbient (the scene's ambient light).
#include "dc/decomp/ps2float.h"
#include "dc/decomp/functions.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"

#include "bozo/recomp.h"
#include "dc/decomp/world.h"

#include "vector.h"

#include <cstdint>
#include <initializer_list>
#include <utility>

namespace dc::game
{
    using namespace decomp;

    // int CDungeonEventData::CheckSwitch(): set (+ 0x00), on (+ 0x38) and armed (+ 0x34). v0 cleared whole when not.
    DC_FUNCTION(0x1cc880, "CheckSwitch__17CDungeonEventDataFv", int, CDungeonEventData_CheckSwitch, (int self))
    {
        uint32_t n = self;
        if (!*Pointer<uint32_t>(n))
            return 0;
        if (!*Pointer<uint32_t>(n + 56))
            return 0;
        if (!*Pointer<uint32_t>(n + 52))
            return 0;
        return 1;
    }

    // int EdCheckTime(float now, float from, float to): the town clock against an event's hours (a window that may wrap past
    // midnight), 1 or 0 (v0 cleared whole) by the original's compares, each in the PS2's order. FCR31.C as the last leaves it.
    DC_ROUTINE(0x187dd0, "EdCheckTime__Ffff", leaf, v0)
    {
        const float now = call.farg(0), from = call.farg(1), to = call.farg(2);
        auto cmp = [&](bool c) { call.leaveCondition(c); return c; };
        bool in = true;
        if (!cmp(ps2::lessEqual(from, to)) && !cmp(ps2::lessEqual(from, now)) && cmp(ps2::lessEqual(to, now)))
            in = false;
        else if (cmp(ps2::less(from, to)) && (!cmp(ps2::lessEqual(from, now)) || cmp(ps2::lessEqual(to, now))))
            in = false;
        if (in)
            call.ret(1);
        else
            call.ctx->r[2] = {};
    }

    // void MGSetAmbient(float *color): the scene's ambient colour (0x01C756B0), as sceVu0CopyVector.
    DC_ROUTINE(0x12dd00, "MGSetAmbient__FPf", calls, none)
    {
        constexpr uint32_t kAmbient = 0x1c756b0;
        if (call.from == 0x12dd1c)
            return call.close(0x10, {{31, 0}});
        const uint32_t color = call.arg(0);
        call.open(0x10, {{31, 0}});
        call.leaveCopy(5, 4);
        call.leave64(2, 0x1c70000);
        call.leave(4, kAmbient);
        if (call.callSite(8, 0x121830, 0x12dd1c))
            return;
        copyVector(call, kAmbient, color);
        call.close(0x10, {{31, 0}});
    }
    DC_RESUMES(0x12dd00, 0x12dd1c);

    // void MGSetPLight(float light[4][4], float color[4][4]): the parallel lights' directions (0x01C75630) and colours
    // (0x01C75670), as sceVu0CopyMatrix; the colour rows' w and the fourth colour cleared.
    DC_ROUTINE(0x12dc20, "MGSetPLight__FPA4_fPA4_f", calls, none)
    {
        constexpr uint32_t kLights = 0x1c75630, kColors = 0x1c75670;
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x12dc48: goto colors;
        case 0x12dc5c: goto cleared;
        default: break;
        }
        call.open(0x20, {{31, 0x10}, {16, 0}});
        r[3] = r[4], r[16] = r[5];
        call.leave64(2, 0x1c70000);
        call.leave(4, kLights);
        r[5] = r[3];
        if (call.callSite(8, 0x121840, 0x12dc48))
            return;
        copyMatrix(call, kLights, r[5].uw[0]);
    colors:
        call.leave64(2, 0x1c70000);
        call.leave(4, kColors);
        r[5] = r[16];
        if (call.callSite(8, 0x121840, 0x12dc5c))
            return;
        copyMatrix(call, kColors, r[5].uw[0]);
    cleared:
        for (uint32_t o : {0x567cu, 0x568cu, 0x569cu, 0x56acu, 0x5660u, 0x5664u, 0x5668u, 0x566cu})
            *Ptr<uint32_t>{call.ram, 0x1c70000 + o} = 0;
        call.leave64(1, 0x1c70000);
        call.close(0x20, {{31, 0x10}, {16, 0}});
    }
    DC_RESUMES(0x12dc20, 0x12dc48, 0x12dc5c);

    // void CHitPointMark::Step(): while shown (+ 0x18), blink (+ 0x14 toggled every fourth frame) and count down
    // (+ 0x10), hidden at zero.
    DC_ROUTINE(0x1b3710, "Step__13CHitPointMarkFv", leaf, none)
    {
        const uint32_t self = call.arg(0);
        uint32_t &shown = *Ptr<uint32_t>{call.ram, self + 0x18}, &blink = *Ptr<uint32_t>{call.ram, self + 0x14};
        uint32_t &timer = *Ptr<uint32_t>{call.ram, self + 0x10};
        call.leave(3, shown);
        if (!shown)
            return;
        const int32_t t = static_cast<int32_t>(timer);
        call.leave(5, timer);
        int32_t phase = static_cast<int32_t>(t & 3);
        if (t < 0 && phase != 0)
            phase -= 4;
        call.leave(3, static_cast<uint32_t>(phase));
        if (phase == 0)
        {
            blink ^= 1;
            call.leave(3, blink);
        }
        call.leave(3, timer);
        if (timer == 0)
            shown = 0;
        else
            timer -= 1, call.leave(3, timer);
    }

    // void MGGetAmbient(float *color): the scene's ambient colour copied out (sceVu0CopyVector).
    DC_ROUTINE(0x12dd30, "MGGetAmbient__FPf", calls, none)
    {
        if (call.from != 0x12dd48)
        {
            constexpr uint32_t kAmbient = 0x1c756b0;
            call.open(0x10, {{31, 0}});
            call.leave64(2, 0x1c70000);
            call.leave(5, kAmbient);
            if (call.callSite(8, 0x121830, 0x12dd48))
                return;
            copyVector(call, call.arg(0), kAmbient);
        }
        call.close(0x10, {{31, 0}});
    }
    DC_RESUMES(0x12dd30, 0x12dd48);

    // void MGGetPLight(float light[4][4], float color[4][4]): the parallel lights' directions and colours copied out
    // (sceVu0CopyMatrix each); s0 the colours' destination.
    DC_ROUTINE(0x12dcb0, "MGGetPLight__FPA4_fPA4_f", calls, none)
    {
        constexpr uint32_t kLights = 0x1c75630, kColors = 0x1c75670;
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x12dcd0: goto colors;
        case 0x12dce4: goto done;
        default: break;
        }
        call.open(0x20, {{31, 0x10}, {16, 0}});
        r[16] = r[5];
        call.leave64(2, 0x1c70000);
        call.leave(5, kLights);
        if (call.callSite(8, 0x121840, 0x12dcd0))
            return;
        copyMatrix(call, call.arg(0), kLights);
    colors:
        r[4] = r[16];
        call.leave64(2, 0x1c70000);
        call.leave(5, kColors);
        if (call.callSite(8, 0x121840, 0x12dce4))
            return;
        copyMatrix(call, call.arg(0), kColors);
    done:
        call.close(0x20, {{31, 0x10}, {16, 0}});
    }
    DC_RESUMES(0x12dcb0, 0x12dcd0, 0x12dce4);

    namespace
    {
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        constexpr std::initializer_list<Call::Save> kEventSaves = {{31, 0x30}, {17, 0x20}, {16, 0x10}};
    }

    // int CheckEventPoint(ED_EVENT_POINT *point, float now): whether a town event point is live: set (+ 0x00), of a
    // kind > 0 (+ 0x10), its map flag (+ 0x08, when > 0) not yet set, its character (+ 0x18) present (+ 0xB0 bit 0),
    // the hour inside its window (+ 0x40, + 0x44, EdCheckTime); a kind-2 point also wants the dungeon reached far
    // enough: the map's dungeon (the map number folded to 0..4) floor count (GetDngStatus + 0x42BF + map) + 1 at
    // least the point's (+ 0x24, when > 0). 1, or v0 cleared whole. s1 the point, s0 the dungeon, f20 now.
    DC_ROUTINE(0x183a60, "CheckEventPoint__FP14ED_EVENT_POINTf", calls, v0)
    {
        auto &r = call.ctx->r;
        auto word = [&](uint32_t o) { return sx(*Ptr<uint32_t>{call.ram, r[17].uw[0] + o}); };
        switch (call.from)
        {
        case 0x183ad4: goto mapFlag;
        case 0x183b24: goto timed;
        case 0x183be4: goto status;
        default: break;
        }
        call.open(0x40, kEventSaves);
        *Ptr<uint32_t>{call.ram, call.sp()} = call.ctx->fu[20];
        r[17] = r[4], call.ctx->fu[20] = call.ctx->fu[12];
        if (r[17].ud[0] == 0)
            goto no;
        r[2].ud[0] = word(0);
        if (r[2].ud[0] == 0)
            goto no;
        r[2].ud[0] = word(0x10);
        if (sd(r[2].ud[0]) <= 0)
            goto no;
        r[4].ud[0] = word(8);
        if (sd(r[4].ud[0]) > 0)
        {
            if (call.callGuest(8, 0x178050, 0x183ad4)) // EdGetMapFlag(flag)
                return;
        mapFlag:
            if (r[2].ud[0] != 0)
                goto no;
        }
        r[2].ud[0] = word(0x18);
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int16_t>{call.ram, r[2].uw[0] + 0xb0})) & 1;
            if (r[2].ud[0] == 0)
                goto no;
        }
        call.ctx->fu[12] = call.ctx->fu[20];
        call.ctx->fu[13] = static_cast<uint32_t>(word(0x40));
        call.ctx->fu[14] = static_cast<uint32_t>(word(0x44));
        if (call.callGuest(8, 0x187dd0, 0x183b24)) // EdCheckTime(now, from, to)
            return;
    timed:
        if (r[2].ud[0] == 0)
            goto no;
        r[3].ud[0] = word(0x10);
        r[2].ud[0] = 2;
        if (r[3].ud[0] == 2)
        {
            r[16].ud[0] = sx(static_cast<uint32_t>(world().mapNo));
            using Fold = std::pair<uint32_t, uint32_t>; // map number, its dungeon
            for (const auto [map, dungeon] : {Fold{0xb, 1}, Fold{0xd, 1}, Fold{0x21, 1}, Fold{0x13, 2}, Fold{0x2a, 3},
                                              Fold{0x17, 4}, Fold{0x26, 5}, Fold{0x28, 5}})
            {
                r[2].ud[0] = map;
                if (r[16].ud[0] == map)
                    r[16].ud[0] = dungeon;
            }
            r[1].ud[0] = sd(r[16].ud[0]) < 5 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[4].ud[0] = sx(world().saveDataPtr);
                if (call.callGuest(8, 0x1581e0, 0x183be4)) // GetDngStatus()
                    return;
            status:
                r[2].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(DC_ELEMENT(CDngStatusData, deepestFloors, call.ram, r[2].uw[0] + 0x42bf))));
                r[2].ud[0] = sx(r[2].uw[0] + 1);
                r[3].ud[0] = word(0x24);
                if (sd(r[3].ud[0]) > 0)
                {
                    r[1].ud[0] = sd(r[2].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                    no:
                        r[2] = {};
                        goto done;
                    }
                }
            }
        }
        r[2].ud[0] = 1;
    done:
        call.ctx->fu[20] = *Ptr<uint32_t>{call.ram, call.sp()};
        call.close(0x40, kEventSaves);
    }
    DC_RESUMES(0x183a60, 0x183ad4, 0x183b24, 0x183be4);

    // CDungeonMap::initalize(): it calls CDungeonParts::initalize.
    DC_FUNCTION(0x1cc490, "initalize__11CDungeonMapFv", void, CDungeonMap_initalize, (Pointer<DngMap> self))
    {
        for (int i = 0; turn(i < 6); i++)
            self->bgModels[i] = 0;
        for (int i2 = 0; turn(i2 < 3); i2++)
            self->dummyModels[i2] = 0;
        self->treasureBoxTop0 = 0;
        self->treasureBoxModel0 = 0;
        self->treasureBoxCollision = 0;
        self->treasureBoxTop1 = 0;
        self->treasureBoxModel1 = 0;
        self->treasureBoxCollision1 = 0;
        self->nearWaterModel = 0;
        for (int i3 = 0; turn(i3 < 24); i3++)
            Pointer<DngTreasureBox>((i3 << 6) + self.address + 46688)->used = 0;
        for (int i4 = 0; turn(i4 < int(self->atlaBallCount)); i4++)
            Member(DngAtlaBall, active, uint32_t((i4 << 5) + self.address + 48276)) = 0;
        self->bgModelCount = 0;
        self->dummyModelCount = 0;
        self->dummyCount = 0;
        for (int i5 = 0; turn(i5 < 72); i5++)
            CDungeonParts_initalize(self.address + (((((i5 << 3) - i5) << 2) + i5) << 4) + 1168);
        for (int i6 = 0; turn(i6 < 400); i6++)
        {
            int n = (i6 << 4) + self.address;
            Pointer<DngCell>(n + 40016)->part = -1;
            Member(DngCell, word08, uint32_t(n + 40024)) = Float(-1.0f).bits;
            self->cellMarks[i6] = 0;
            Member(DngCell, word0C, uint32_t(n + 40028)) = 0;
        }
        for (int i7 = 0; turn(i7 < 16); i7++)
            self->roomsSeen[i7] = 0;
        for (int i8 = 0; turn(i8 < 4); i8++)
        {
            int n2 = i8 * 4912;
            Pointer<DngNpc> dngNpc(self.address + n2 + 48624);
            callAt<void>(Pointer<CCharacterVtbl>(dngNpc->chara.vtable)->initialize, int(dngNpc.address));
            int n3 = n2 + self.address;
            Member(DngNpc, setUp, uint32_t(n3 + 53188)) = 0;
            Member(DngNpc, drawCount, uint32_t(n3 + 53520)) = 0;
        }
        for (int i9 = 0; turn(i9 < 48); i9++)
        {
            int n4 = (((i9 << 2) + i9) << 4) + self.address;
            Member(DngEvent, kind, uint32_t(n4 + 36184)) = -1;
            Member(DngEvent, word2C, uint32_t(n4 + 36220)) = 0;
        }
        for (int i10 = 0; turn(i10 < 24); i10++)
        {
            int n5 = (i10 << 6) + self.address;
            Pointer<DngTreasureBox>(n5 + 46688)->used = 0;
            Member(DngTreasureBox, angle, uint32_t(n5 + 46732)) = 0;
            Member(DngTreasureBox, itemTrap, uint32_t(n5 + 46736)) = 0;
        }
        self->treasureBoxCount = 0;
        for (int i11 = 0; turn(i11 < 8); i11++)
            Member(DngAtlaBall, active, uint32_t((i11 << 5) + self.address + 48276)) = 0;
        self->atlaBallCount = 0;
        int i12 = 0;
        for (;;)
        {
            if (i12 >= 4)
            {
                self->viewLevel = Float(4.0f).bits;
                return;
            }
            loopTurned();
            Member(DngRoomLink, boxSet, uint32_t((((i12 << 1) + i12) << 3) + self.address + 48540)) = 0;
            i12++;
        }
    }

    // CDungeonEventData::Set(CDungeonEvent *): it calls printf.
    DC_FUNCTION(0x1cc820, "Set__17CDungeonEventDataFP13CDungeonEvent", void, CDungeonEventData_Set, (Pointer<CDungeonEventData> self, Pointer<CDungeonEvent> a1))
    {
        if (!a1)
        {
            at_104698(0x29bf90);
            while (turn(true))
            {
            }
        }
        self->event = a1.address;
        self->word30 = a1->word28;
        self->active = a1->active;
        self->used = 1;
        self->word3C = -1;
    }

    // CDungeonEventData::Stop(): a leaf (no calls).
    DC_FUNCTION(0x1cc8d0, "Stop__17CDungeonEventDataFv", void, CDungeonEventData_Stop, (Pointer<CDungeonEventData> self))
    {
        self->active = 0;
    }

    // CDungeonEventData::Start(): a leaf (no calls).
    DC_FUNCTION(0x1cc8e0, "Start__17CDungeonEventDataFv", void, CDungeonEventData_Start, (Pointer<CDungeonEventData> self))
    {
        self->active = 1;
    }

    // CDungeonEventMan::SearchPartsID(int, int): a leaf (no calls).
    DC_FUNCTION(0x1cc8f0, "SearchPartsID__16CDungeonEventManFii", int, CDungeonEventMan_SearchPartsID, (int self, int a1, int a2))
    {
        int n = a1 << 6;
        Pointer<CDungeonEvent> dungeonEvent(n + self);
        int partsId;
        if (dungeonEvent->used)
            partsId = dungeonEvent->partsId;
        else
            partsId = -1;
        if (a2 == partsId)
            return self + n;
        return 0;
    }

    // CDungeonEventMan::SearchSlot(): a leaf (no calls).
    DC_FUNCTION(0x1cc940, "SearchSlot__16CDungeonEventManFv", int, CDungeonEventMan_SearchSlot, (int self))
    {
        int i = 0;
        for (;;)
        {
            if (i >= 64)
                return 0;
            loopTurned();
            Pointer<CDungeonEvent> dungeonEvent((i << 6) + self);
            if (!dungeonEvent->used)
                return dungeonEvent.address;
            i++;
        }
    }

    // CDungeonEventMan::SearchDataSwitch(int, int): it calls CDungeonEventData::Start, CDungeonEventData::Stop.
    DC_FUNCTION(0x1cc990, "SearchDataSwitch__16CDungeonEventManFii", void, CDungeonEventMan_SearchDataSwitch, (int self, int a1, int a2))
    {
        int i = 0;
        int used;
        for (;;)
        {
            if (i >= 96)
                return;
            loopTurned();
            int n = i << 6;
            int n2 = n + self;
            Pointer<CDungeonEvent> event(Pointer<CDungeonEventData>(n2 + 4096)->event);
            if (event)
                used = Member(CDungeonEventData, used, uint32_t(n2 + 4152));
            else
                used = 0;
            if (used && a1 == event->word20)
            {
                if (a2)
                    CDungeonEventData_Start(self + n + 4096);
                if (!a2)
                    CDungeonEventData_Stop(self + n + 4096);
            }
            i++;
        }
    }

    // LoadMapObject(CMapParts *, char **): a leaf (no calls).
    DC_FUNCTION(0x1831c0, "LoadMapObject__FP9CMapPartsPPc", void, LoadMapObject, (int a0, int a1))
    {

    }

    // GetPosRot(CMapObject *, float *, float *): it calls sceVu0CopyVector, CFrame::SetPosition,
    // CFrame::GetWorldPosition, CFrame::GetRotation.
    DC_FUNCTION(0x1838f0, "GetPosRot__FP10CMapObjectPfPf", int, GetPosRot, (Pointer<CMapObject> a0, int a1, Pointer<FVector> a2))
    {
        Frame<0x60> frame;
        if (!a0)
            return 0;
        int frames = a0->frames[0];
        if (!frames)
            return 0;
        sceVu0CopyVector(frame + 0x40, a0.address + 16);
        CFrame_SetPosition(frames, frame + 0x40);
        *Pointer<uint32_t>(a1 + 12) = 0x3f800000;
        CFrame_GetWorldPosition(frames, a1, a1);
        CFrame_GetRotation(frames, frame + 0x50);
        a2->x = 0;
        a2->y = (asFloat(*Pointer<uint32_t>(frame + 0x54)) + asFloat(a2->y)).bits;
        a2->z = 0;
        Float y = asFloat(a2->y);
        if (y > asFloat(*Pointer<uint32_t>(0x2a1918)))
            a2->y = (y - asFloat(*Pointer<uint32_t>(0x2a1998))).bits;
        Float y2 = asFloat(a2->y);
        if (y2 < asFloat(*Pointer<uint32_t>(0x2a1a00)))
            a2->y = (y2 + asFloat(*Pointer<uint32_t>(0x2a1a04))).bits;
        return 1;
    }

    // GetNewEventPoint(ED_EVENT_POINT *, int): a leaf (no calls).
    DC_FUNCTION(0x183a10, "GetNewEventPoint__FP14ED_EVENT_POINTi", int, GetNewEventPoint, (int a0, int a1))
    {
        int i = 1;
        for (;;)
        {
            if (i >= a1)
                return 0;
            loopTurned();
            Pointer<EdEventPoint> edEventPoint((((i << 3) + i) << 4) + a0);
            if (!edEventPoint->kind)
                return edEventPoint.address;
            i++;
        }
    }

    // GetNewEventPoint(CMapParts *, EPARTS_FUNC_DATA *, ED_EVENT_POINT *, int): it calls GetNewEventPoint, printf,
    // sceVu0CopyVector, ConvertTime, CFrame::SearchFrame.
    DC_FUNCTION(0x183c40, "GetNewEventPoint__FP9CMapPartsP16EPARTS_FUNC_DATAP14ED_EVENT_POINTi", int, GetNewEventPoint2, (Pointer<CMapParts> a0, Pointer<EditPartFunction> a1, int a2, int a3))
    {
        Pointer<EdEventPoint> newEventPoint(GetNewEventPoint(a2, a3));
        if (!newEventPoint)
        {
            at_104698(0x29b040);
            return 0;
        }
        newEventPoint->used = 1;
        if (int(a0->partsNo) >= 0)
        {
            newEventPoint->object = 0;
            newEventPoint->partsNo = a0->partsNo;
        }
        else
        {
            newEventPoint->object = a0.address;
            newEventPoint->partsNo = -1;
        }
        sceVu0CopyVector(newEventPoint.address + 80, a1.address + 64);
        sceVu0CopyVector(newEventPoint.address + 112, a1.address + 80);
        newEventPoint->hourFrom = ConvertTime(asFloat(a1->hourFrom)).bits;
        newEventPoint->hourTo = ConvertTime(asFloat(a1->hourTo)).bits;
        newEventPoint->mapFlag = a1->mapFlag;
        int frames = a0->frames[0];
        newEventPoint->frame = 0;
        if (frames)
            newEventPoint->frame = CFrame_SearchFrame(frames, a1.address + 48);
        return newEventPoint.address;
    }

    // EdInitEventPoint(CMapParts *, short *, EPARTS_FUNC_DATA *, int, ED_EVENT_POINT *, int): it calls
    // sceVu0CopyVector, fptosi, ConvertTime, sceVu0UnitMatrix, sceVu0RotMatrixY, sceVu0ApplyMatrix, sceVu0AddVector,
    // GetNewEventPoint.
    DC_FUNCTION(0x183d50, "EdInitEventPoint__FP9CMapPartsPsP16EPARTS_FUNC_DATAiP14ED_EVENT_POINTi", int, EdInitEventPoint, (Pointer<CMapParts> a0, int a1, int a2, int a3, int a4, int a5))
    {
        Frame<0x130> frame;
        uint32_t n, n3, n4, n7;
        int i, n2, i2, kind, n5, n6, kind2, i3, kind3, i4;
        int i5;
        Pointer<EdEventPoint> edEventPoint, newEventPoint2;
        Pointer<EditPartFunction> editPartFunction, editPartFunction2, editPartFunction3, editPartFunction4;
        n = a1;
        for (i = 0; turn(i < 8 && n); i++)
        {
            n2 = int16_t(*Pointer<uint16_t>(n + (i << 1)));
            if (n2 > 0)
            {
                n3 = ((n2 << 3) + n2) << 4;
                edEventPoint = Pointer<EdEventPoint>(a4 + n3);
                if (edEventPoint->kind == 1)
                {
                    edEventPoint->used = 1;
                    if (int(a0->partsNo) >= 0)
                    {
                        edEventPoint->object = 0;
                        edEventPoint->partsNo = a0->partsNo;
                    }
                    else
                    {
                        edEventPoint->object = a0.address;
                        edEventPoint->partsNo = -1;
                    }
                    n4 = 0;
                    editPartFunction = Pointer<EditPartFunction>(a2);
                    i2 = 0;
                    while (turn(i2 < a3))
                    {
                        kind = editPartFunction->kind;
                        if ((kind == 16 || kind == 11 || kind == 10 || kind == 2) && editPartFunction->id == Pointer<EdEventPoint>(n3 + a4)->target)
                        {
                            if (kind == 2)
                            {
                                sceVu0CopyVector(edEventPoint.address + 80, editPartFunction.address + 64);
                                sceVu0CopyVector(edEventPoint.address + 112, editPartFunction.address + 80);
                                edEventPoint->size.z = Float(10.0f).bits;
                                edEventPoint->size.y = Float(10.0f).bits;
                                edEventPoint->size.x = Float(10.0f).bits;
                                edEventPoint->value24 = fptosi(asFloat(editPartFunction->params.x));
                                edEventPoint->hourFrom = ConvertTime(asFloat(editPartFunction->hourFrom)).bits;
                                edEventPoint->hourTo = ConvertTime(asFloat(editPartFunction->hourTo)).bits;
                                edEventPoint->mapFlag = editPartFunction->mapFlag;
                                if (!n4)
                                {
                                    *Pointer<Quad>(frame + 0xe0) = *Pointer<Quad>(0x269930);
                                    sceVu0UnitMatrix(frame + 0xf0);
                                    n5 = frame + 0xf0;
                                    sceVu0RotMatrixY(n5, n5, asFloat(edEventPoint->turn.y));
                                    n6 = frame + 0xe0;
                                    sceVu0ApplyMatrix(n6, frame + 0xf0, n6);
                                    sceVu0AddVector(edEventPoint.address + 128, frame + 0xe0, edEventPoint.address + 80);
                                }
                            }
                            if (editPartFunction->kind == 16)
                            {
                                sceVu0CopyVector(edEventPoint.address + 128, editPartFunction.address + 64);
                                n4 = 1;
                            }
                            if (editPartFunction->kind == 10)
                                edEventPoint->side = 1;
                            if (editPartFunction->kind == 11)
                                edEventPoint->side = -1;
                            kind2 = editPartFunction->kind;
                            if (kind2 == 10 || kind2 == 11)
                                edEventPoint->value20 = fptosi(asFloat(editPartFunction->params.x));
                        }
                        i2++;
                        editPartFunction = Pointer<EditPartFunction>(editPartFunction.address + 192);
                    }
                }
            }
        }
        n7 = 0;
        editPartFunction2 = Pointer<EditPartFunction>(a2);
        i3 = 0;
        for (;;)
        {
            if (i3 >= a3)
                return n7;
            loopTurned();
            newEventPoint2 = nullptr;
            kind3 = editPartFunction2->kind;
            if (kind3 == 20)
            {
                newEventPoint2 = Pointer<EdEventPoint>(GetNewEventPoint2(a0, editPartFunction2, a4, a5));
                if (newEventPoint2)
                {
                    newEventPoint2->kind = 5;
                    newEventPoint2->size.z = Float(6.0f).bits;
                    newEventPoint2->size.y = Float(6.0f).bits;
                    newEventPoint2->size.x = Float(6.0f).bits;
                    newEventPoint2->size.w = editPartFunction2->params.x;
                    newEventPoint2->value20 = fptosi(asFloat(editPartFunction2->params.y));
                    i4 = 0;
                    for (;;)
                    {
                        if (i4 >= a3)
                            goto L1;
                        loopTurned();
                        editPartFunction3 = Pointer<EditPartFunction>(a2 + (((i4 << 1) + i4) << 6));
                        if (editPartFunction3->kind == 19 && editPartFunction3->id == editPartFunction2->id)
                            break;
                        i4++;
                    }
                    sceVu0CopyVector(newEventPoint2.address + 128, editPartFunction3.address + 64);
                    newEventPoint2->side = fptosi(asFloat(editPartFunction3->params.y));
                }
            }
            else if (kind3 != 19)
            {
                if (kind3 != 18)
                {
                    if (kind3 == 17)
                    {
                        newEventPoint2 = Pointer<EdEventPoint>(GetNewEventPoint2(a0, editPartFunction2, a4, a5));
                        if (newEventPoint2)
                        {
                            newEventPoint2->kind = 2;
                            newEventPoint2->size.z = Float(15.0f).bits;
                            newEventPoint2->size.y = Float(15.0f).bits;
                            newEventPoint2->size.x = Float(15.0f).bits;
                            newEventPoint2->side = fptosi(asFloat(editPartFunction2->params.x));
                            newEventPoint2->value20 = fptosi(asFloat(editPartFunction2->params.y));
                            newEventPoint2->value24 = fptosi(asFloat(editPartFunction2->params.z));
                            newEventPoint2->param3 = fptosi(asFloat(editPartFunction2->params.w));
                        }
                    }
                }
                else if (fptosi(asFloat(editPartFunction2->params.x)) > 0)
                {
                    newEventPoint2 = Pointer<EdEventPoint>(GetNewEventPoint2(a0, editPartFunction2, a4, a5));
                    if (newEventPoint2)
                    {
                        newEventPoint2->kind = 3;
                        sceVu0CopyVector(newEventPoint2.address + 96, editPartFunction2.address + 96);
                        newEventPoint2->side = fptosi(asFloat(editPartFunction2->params.x));
                        newEventPoint2->value20 = fptosi(asFloat(editPartFunction2->params.y));
                    }
                }
            }
            else
            {
                newEventPoint2 = Pointer<EdEventPoint>(GetNewEventPoint2(a0, editPartFunction2, a4, a5));
                if (newEventPoint2)
                {
                    newEventPoint2->kind = 4;
                    newEventPoint2->size.z = Float(6.0f).bits;
                    newEventPoint2->size.y = Float(6.0f).bits;
                    newEventPoint2->size.x = Float(6.0f).bits;
                    newEventPoint2->size.w = editPartFunction2->params.x;
                    newEventPoint2->side = fptosi(asFloat(editPartFunction2->params.y));
                    i5 = 0;
                    for (;;)
                    {
                        if (i5 >= a3)
                            goto L1;
                        loopTurned();
                        editPartFunction4 = Pointer<EditPartFunction>(a2 + (((i5 << 1) + i5) << 6));
                        if (editPartFunction4->kind == 20 && editPartFunction4->id == editPartFunction2->id)
                            break;
                        i5++;
                    }
                    sceVu0CopyVector(newEventPoint2.address + 128, editPartFunction4.address + 64);
                    newEventPoint2->value20 = fptosi(asFloat(editPartFunction4->params.y));
                }
            }
        L1:
            if (newEventPoint2)
                n7++;
            i3++;
            editPartFunction2 = Pointer<EditPartFunction>(editPartFunction2.address + 192);
        }
    }

    // EdSetVillagerNextPos(CNPCharacter *, VILLAGER_INFO *, CEditGround *): it calls CNPCharacter::CheckSeq,
    // sceVu0SubVector, DistVector, CEditGround::GetParts, sceVu0AddVector, sceVu0InnerProduct, fptosi,
    // CEditGround::GetPartsBox and others.
    DC_ROUTINE(0x187710, "EdSetVillagerNextPos__FP12CNPCharacterP13VILLAGER_INFOP11CEditGround", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
                                                                    {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x187750: goto L187750;
        case 0x187768: goto L187768;
        case 0x18779c: goto L18779c;
        case 0x1877b4: goto L1877b4;
        case 0x18783c: goto L18783c;
        case 0x187858: goto L187858;
        case 0x187864: goto L187864;
        case 0x1877c4: goto L1877c4;
        case 0x18799c: goto L18799c;
        case 0x1879e4: goto L1879e4;
        case 0x187a20: goto L187a20;
        case 0x187a2c: goto L187a2c;
        case 0x187a08: goto L187a08;
        case 0x187aa0: goto L187aa0;
        case 0x187b58: goto L187b58;
        case 0x187b84: goto L187b84;
        case 0x1879ac: goto L1879ac;
        case 0x187c18: goto L187c18;
        case 0x187c70: goto L187c70;
        case 0x187ca8: goto L187ca8;
        case 0x187ce0: goto L187ce0;
        case 0x187d00: goto L187d00;
        case 0x187d64: goto L187d64;
        case 0x187d7c: goto L187d7c;
        case 0x187d94: goto L187d94;
        default: break;
        }
        call.open(0x310, saves);
        r[16] = r[4];
        DC_MEMBER(ArgSpills, r5, call.ram, call.sp() + 0xdc) = r[5].uw[0];
        r[30] = r[6];
        if (call.callGuest(8, 0x156450, 0x187750)) // CNPCharacter::CheckSeq
            return;
    L187750:
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = 0x270000;
            r[5].ud[0] = 0x2699f0;
            r[4].ud[0] = sx(call.sp() + 0x270);
            r[3].ud[0] = 4;
            for (;;)
            {
            L187768:
                lq(call.ram, r[5].uw[0], &r[2]);
                r[5].ud[0] = sx(r[5].uw[0] + 0x10);
                r[3].ud[0] = sx(r[3].uw[0] - 0x1);
                sq(call.ram, r[4].uw[0], &r[2]);
                r[4].ud[0] = sx(r[4].uw[0] + 0x10);
                if (sd(r[3].ud[0]) <= 0)
                    break;
                if (call.checkpoint(32, 0x187768))
                    return;
            }
            r[4] = r[16];
            r[5].ud[0] = sx(call.sp() + 0xf0);
            r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getPositionPtr, call.ram, DC_FIELD(CNPCharacter, vtable, call.ram, r[16].uw[0]) + 0xa0));
            if (call.callGuest(8, r[25].uw[0], 0x18779c))
                return;
        L18779c:
            r[4] = r[16];
            r[5].ud[0] = sx(call.sp() + 0xe0);
            r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getRotationPtr, call.ram, DC_FIELD(CNPCharacter, vtable, call.ram, r[16].uw[0]) + 0x58));
            if (call.callGuest(8, r[25].uw[0], 0x1877b4))
                return;
        L1877b4:
            r[18] = {};
            r[17] = {};
            goto L187898;
            for (;;)
            {
            L1877c4:
                r[3].ud[0] = sx((r[17].uw[0] << 5) + r[17].uw[0]);
                r[3].ud[0] = sx((r[3].uw[0] + (r[3].uw[0] << 2)) << 5);
                r[2].ud[0] = 0x1d20000;
                r[2].ud[0] = 0x1d25b90;
                r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                if (r[16].ud[0] != r[4].ud[0])
                {
                    r[2].ud[0] = 0 < sx(DC_MEMBER(CNPCharacter, on, call.ram, r[4].uw[0] + 0x146c)) ? 1 : 0;
                    if (r[2].ud[0] != 0)
                    {
                        r[2].ud[0] = 0 < sx(DC_MEMBER(CNPCharacter, homeReady, call.ram, r[4].uw[0] + 0x1470)) ? 1 : 0;
                    }
                    r[2].ud[0] = r[2].ud[0] & 0xff;
                    if (r[2].ud[0] != 0)
                    {
                        r[2].ud[0] = sx(DC_MEMBER(CNPCharacter, talkVariants, call.ram, r[4].uw[0] + 0x147c));
                        if (r[2].ud[0] != 0)
                        {
                            r[20].ud[0] = sx(r[18].uw[0] << 4);
                            r[2].ud[0] = sx(r[20].uw[0] + call.sp());
                            r[19].ud[0] = sx(r[2].uw[0] + 0x100);
                            r[5] = r[19];
                            r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getPositionPtr, call.ram, DC_MEMBER(CNPCharacter, vtable, call.ram, r[4].uw[0] + 0xa0) + 0xa0));
                            if (call.callGuest(8, r[25].uw[0], 0x18783c))
                                return;
                        L18783c:
                            r[2].ud[0] = sx(r[20].uw[0] + call.sp());
                            r[20].ud[0] = sx(r[2].uw[0] + 0x1a0);
                            r[4] = r[20];
                            r[5] = r[19];
                            r[6].ud[0] = sx(call.sp() + 0xf0);
                            if (call.callGuest(8, 0x1217b8, 0x187858)) // sceVu0SubVector
                                return;
                        L187858:
                            r[4] = r[20];
                            if (call.callGuest(8, 0x123560, 0x187864)) // DistVector
                                return;
                        L187864:
                            DC_ELEMENT(EdSetVillagerNextPosFrame, distances, call.ram, ((r[18].uw[0] << 2) + call.sp()) + 0x240) = f[0];
                            r[2].ud[0] = 0x43520000;
                            f[1] = r[2].uw[0];
                            {
                                const bool c = bozo::ps2f::le(f[0], f[1]);
                                call.leaveCondition(c);
                                if (!c)
                                    goto L187894;
                            }
                            r[18].ud[0] = sx(r[18].uw[0] + 0x1);
                        }
                    }
                }
            L187894:
                r[17].ud[0] = sx(r[17].uw[0] + 0x1);
            L187898:
                r[2].ud[0] = sd(r[17].ud[0]) < 10 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1877c4))
                    return;
            }
            r[19] = {};
            f[1] = DC_MEMBER(EdSetVillagerNextPosFrame, rotation.y, call.ram, call.sp() + 0xe4);
            f[0] = gpWord(call, -0x7cc4);
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L1878d4;
            }
            f[0] = gpWord(call, -0x7cc0);
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L1878d4;
            }
        L1878d4:
            f[0] = gpWord(call, -0x7cc0);
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L187900;
            }
            f[0] = gpWord(call, -0x7cbc);
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L187900;
            }
            r[19].ud[0] = 1;
        L187900:
            f[0] = gpWord(call, -0x7cbc);
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L187928;
            }
            f[0] = gpWord(call, -0x7cb8);
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L18792c;
            }
        L187928:
            r[19].ud[0] = 2;
        L18792c:
            f[0] = gpWord(call, -0x7cb8);
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L187958;
            }
            f[0] = gpWord(call, -0x7cc4);
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L187958;
            }
            r[19].ud[0] = 3;
        L187958:
            DC_MEMBER(EdSetVillagerNextPosFrame, weights[0], call.ram, call.sp() + 0x2b0) = 0x28;
            r[3].ud[0] = 0x14;
            DC_MEMBER(EdSetVillagerNextPosFrame, weights[1], call.ram, call.sp() + 0x2b4) = r[3].uw[0];
            DC_MEMBER(EdSetVillagerNextPosFrame, weights[2], call.ram, call.sp() + 0x2b8) = 5;
            DC_MEMBER(EdSetVillagerNextPosFrame, weights[3], call.ram, call.sp() + 0x2bc) = r[3].uw[0];
            r[2].ud[0] = 0xf;
            r[3].ud[0] = sx(call.sp() + 0x2c0);
            DC_MEMBER(EdSetVillagerNextPosFrame, weights[4], call.ram, r[3].uw[0]) = r[2].uw[0];
            r[20].ud[0] = sx(DC_MEMBER(EdSetVillagerNextPosFrame, weights[4], call.ram, r[3].uw[0]));
            r[4] = r[30];
            f[12] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0xf0);
            f[13] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0xf4);
            f[14] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0xf8);
            if (call.callGuest(8, 0x1a1960, 0x18799c)) // CEditGround::GetParts
                return;
        L18799c:
            DC_MEMBER(EdSetVillagerNextPosFrame, partsHere, call.ram, call.sp() + 0xac) = r[2].uw[0];
            r[17] = {};
            goto L187c00;
            for (;;)
            {
            L1879ac:
                r[2].ud[0] = sx(r[17].uw[0] + r[19].uw[0]);
                r[1].ud[0] = sd(r[2].ud[0]) < 4 ? 1 : 0;
                if (r[1].ud[0] == 0)
                {
                    r[2].ud[0] = sx(r[2].uw[0] - 0x4);
                }
                r[2].ud[0] = sx(((r[2].uw[0] << 4) + call.sp()) + 0x270);
                DC_MEMBER(EdSetVillagerNextPosFrame, dirAddr, call.ram, call.sp() + 0xc0) = r[2].uw[0];
                r[4].ud[0] = sx(call.sp() + 0x2d0);
                r[5].ud[0] = sx(call.sp() + 0xf0);
                r[6].ud[0] = sx(DC_MEMBER(EdSetVillagerNextPosFrame, dirAddr, call.ram, call.sp() + 0xc0));
                if (call.callGuest(8, 0x1217a0, 0x1879e4)) // sceVu0AddVector
                    return;
            L1879e4:
                r[2].ud[0] = sx((r[17].uw[0] << 2) + call.sp());
                r[22].ud[0] = sx(r[2].uw[0] + 0x2b0);
                r[21].ud[0] = sx(DC_ELEMENT(EdSetVillagerNextPosFrame, weights, call.ram, r[22].uw[0]));
                DC_ELEMENT(EdSetVillagerNextPosFrame, weights, call.ram, r[22].uw[0]) = 0;
                DC_MEMBER(EdSetVillagerNextPosFrame, facing, call.ram, call.sp() + 0xb0) = 0;
                r[23] = {};
                goto L187a64;
                for (;;)
                {
                L187a08:
                    r[2].ud[0] = sx((r[23].uw[0] << 4) + call.sp());
                    r[4].ud[0] = sx(r[2].uw[0] + 0x1a0);
                    r[5].ud[0] = sx(DC_MEMBER(EdSetVillagerNextPosFrame, dirAddr, call.ram, call.sp() + 0xc0));
                    if (call.callGuest(8, 0x121620, 0x187a20)) // sceVu0InnerProduct
                        return;
                L187a20:
                    f[12] = f[0];
                    if (call.callGuest(8, 0x1110b0, 0x187a2c)) // fptosi
                        return;
                L187a2c:
                    f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
                    f[0] = 0;
                    {
                        const bool c = bozo::ps2f::le(f[1], f[0]);
                        call.leaveCondition(c);
                        if (c)
                            goto L187a60;
                    }
                    r[2].ud[0] = 1;
                    DC_MEMBER(EdSetVillagerNextPosFrame, facing, call.ram, call.sp() + 0xb0) = r[2].uw[0];
                    goto L187a70;
                L187a60:
                    r[23].ud[0] = sx(r[23].uw[0] + 0x1);
                L187a64:
                    r[2].ud[0] = sd(r[23].ud[0]) < sd(r[18].ud[0]) ? 1 : 0;
                    if (r[2].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x187a08))
                        return;
                }
            L187a70:
                r[2].ud[0] = sx(DC_MEMBER(EdSetVillagerNextPosFrame, facing, call.ram, call.sp() + 0xb0));
                if (r[2].ud[0] == 0)
                {
                    r[4] = r[30];
                    r[5].ud[0] = sx(call.sp() + 0x2e0);
                    f[12] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x2d0);
                    f[13] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0x2d4);
                    r[2].ud[0] = sx(call.sp() + 0x2d8);
                    f[14] = DC_MEMBER(FVector, z, call.ram, r[2].uw[0]);
                    if (call.callGuest(8, 0x1a2c80, 0x187aa0)) // CEditGround::GetPartsBox
                        return;
                L187aa0:
                    f[1] = 0x43480000;
                    DC_MEMBER(BoxCorners, maxX, call.ram, call.sp() + 0x2e0) = bozo::fadd(call.ctx, DC_MEMBER(BoxCorners, maxX, call.ram, call.sp() + 0x2e0), f[1]);
                    r[3].ud[0] = sx(call.sp() + 0x2e8);
                    DC_MEMBER(BoxCorners, maxZ, call.ram, r[3].uw[0]) = bozo::fadd(call.ctx, DC_MEMBER(BoxCorners, maxZ, call.ram, r[3].uw[0]), f[1]);
                    r[2].ud[0] = sx(call.sp() + 0x2f0);
                    DC_MEMBER(BoxCorners, minX, call.ram, r[2].uw[0]) = bozo::fsub(call.ctx, DC_MEMBER(BoxCorners, minX, call.ram, r[2].uw[0]), f[1]);
                    r[4].ud[0] = sx(call.sp() + 0x2f8);
                    DC_MEMBER(BoxCorners, minZ, call.ram, r[4].uw[0]) = bozo::fsub(call.ctx, DC_MEMBER(BoxCorners, minZ, call.ram, r[4].uw[0]), f[1]);
                    f[12] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x2d0);
                    f[0] = DC_MEMBER(BoxCorners, maxX, call.ram, call.sp() + 0x2e0);
                    {
                        const bool c = bozo::ps2f::le(f[12], f[0]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L187bfc;
                    }
                    f[0] = DC_MEMBER(BoxCorners, minX, call.ram, r[2].uw[0]);
                    {
                        const bool c = bozo::ps2f::lt(f[12], f[0]);
                        call.leaveCondition(c);
                        if (c)
                            goto L187bfc;
                    }
                    r[2].ud[0] = sx(call.sp() + 0x2d8);
                    f[14] = DC_MEMBER(FVector, z, call.ram, r[2].uw[0]);
                    f[0] = DC_MEMBER(BoxCorners, maxZ, call.ram, r[3].uw[0]);
                    {
                        const bool c = bozo::ps2f::le(f[14], f[0]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L187bfc;
                    }
                    f[0] = DC_MEMBER(BoxCorners, minZ, call.ram, r[4].uw[0]);
                    {
                        const bool c = bozo::ps2f::lt(f[14], f[0]);
                        call.leaveCondition(c);
                        if (c)
                            goto L187bfc;
                    }
                    r[4] = r[30];
                    r[2].ud[0] = sx(call.sp() + 0x2d4);
                    f[13] = DC_MEMBER(FVector, y, call.ram, r[2].uw[0]);
                    if (call.callGuest(8, 0x1a1960, 0x187b58)) // CEditGround::GetParts
                        return;
                L187b58:
                    r[23] = r[2];
                    if (r[23].ud[0] == 0)
                    {
                        r[4] = r[30];
                        f[12] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x2d0);
                        f[13] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0x2d4);
                        r[2].ud[0] = sx(call.sp() + 0x2d8);
                        f[14] = DC_MEMBER(FVector, z, call.ram, r[2].uw[0]);
                        if (call.callGuest(8, 0x1a16b0, 0x187b84)) // CEditGround::GetAreaCode
                            return;
                    L187b84:
                        if (sd(r[2].ud[0]) >= 0)
                        {
                            r[2].ud[0] = 5;
                            bozo::div(call.ctx->hi, call.ctx->lo, r[21].uw[0], r[2].uw[0]);
                            if (r[2].ud[0] == 0)
                            {
                                call.ctx->pc = 0x187b9c; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                            }
                            r[21].ud[0] = call.ctx->lo;
                            if (sd(r[21].ud[0]) <= 0)
                            {
                                r[21].ud[0] = 1;
                            }
                            r[20].ud[0] = sx(r[20].uw[0] + r[21].uw[0]);
                            DC_ELEMENT(EdSetVillagerNextPosFrame, weights, call.ram, r[22].uw[0]) = r[21].uw[0];
                        }
                    }
                    if (r[23].ud[0] != 0)
                    {
                        r[4].ud[0] = sx(DC_FIELD(CMapParts, partsKind, call.ram, r[23].uw[0]));
                        r[2].ud[0] = 1;
                        if (r[4].ud[0] == r[2].ud[0])
                            goto L187bf4;
                        r[2].ud[0] = sx(DC_MEMBER(EdSetVillagerNextPosFrame, partsHere, call.ram, call.sp() + 0xac));
                        if (r[2].ud[0] != 0)
                        {
                            r[3].ud[0] = sx(DC_FIELD(CMapParts, partsKind, call.ram, r[2].uw[0]));
                            r[2].ud[0] = 3;
                            if (r[3].ud[0] != r[2].ud[0])
                            {
                                if (r[4].ud[0] == r[2].ud[0])
                                {
                                L187bf4:
                                    r[20].ud[0] = sx(r[20].uw[0] + r[21].uw[0]);
                                    DC_ELEMENT(EdSetVillagerNextPosFrame, weights, call.ram, r[22].uw[0]) = r[21].uw[0];
                                }
                            }
                        }
                    }
                }
            L187bfc:
                r[17].ud[0] = sx(r[17].uw[0] + 0x1);
            L187c00:
                r[2].ud[0] = sd(r[17].ud[0]) < 4 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1879ac))
                    return;
            }
            r[17] = {};
            goto L187c58;
            for (;;)
            {
            L187c18:
                r[4].ud[0] = sx(((r[17].uw[0] << 2) + call.sp()) + 0x2b0);
                r[3].ud[0] = sx(DC_ELEMENT(EdSetVillagerNextPosFrame, weights, call.ram, r[4].uw[0]));
                r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                r[2].ud[0] = sx((r[3].uw[0] + (r[3].uw[0] << 2)) << 2);
                bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[20].uw[0]);
                if (r[20].ud[0] == 0)
                {
                    call.ctx->pc = 0x187c48; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                }
                r[2].ud[0] = call.ctx->lo;
                DC_ELEMENT(EdSetVillagerNextPosFrame, weights, call.ram, r[4].uw[0]) = r[2].uw[0];
                r[17].ud[0] = sx(r[17].uw[0] + 0x1);
            L187c58:
                r[2].ud[0] = sd(r[17].ud[0]) < 5 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x187c18))
                    return;
            }
            r[17].ud[0] = 1;
            goto L187c90;
            for (;;)
            {
            L187c70:
                r[2].ud[0] = sx((r[17].uw[0] << 2) + call.sp());
                r[4].ud[0] = sx(r[2].uw[0] + 0x2b0);
                r[3].ud[0] = sx(DC_ELEMENT(EdSetVillagerNextPosFrame, weights, call.ram, r[4].uw[0]));
                r[2].ud[0] = sx(r[3].uw[0] + DC_ELEMENT(EdSetVillagerNextPosFrame, weights, call.ram, r[2].uw[0] + 0x2ac));
                DC_ELEMENT(EdSetVillagerNextPosFrame, weights, call.ram, r[4].uw[0]) = r[2].uw[0];
                r[17].ud[0] = sx(r[17].uw[0] + 0x1);
            L187c90:
                r[2].ud[0] = sd(r[17].ud[0]) < 5 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x187c70))
                    return;
            }
            r[17] = {};
            goto L187ccc;
            for (;;)
            {
            L187ca8:
                r[3].ud[0] = sx(((r[17].uw[0] << 2) + call.sp()) + 0x2b0);
                r[2].ud[0] = sx(DC_ELEMENT(EdSetVillagerNextPosFrame, weights, call.ram, r[3].uw[0]));
                if (r[2].ud[0] == 0)
                {
                    r[2].ud[0] = sx(0xffffffff);
                    DC_ELEMENT(EdSetVillagerNextPosFrame, weights, call.ram, r[3].uw[0]) = r[2].uw[0];
                }
                r[17].ud[0] = sx(r[17].uw[0] + 0x1);
            L187ccc:
                r[2].ud[0] = sd(r[17].ud[0]) < 5 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x187ca8))
                    return;
            }
            if (call.callGuest(8, 0x1046f8, 0x187ce0)) // rand
                return;
        L187ce0:
            r[3].ud[0] = 0x64;
            bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
            r[3].ud[0] = call.ctx->hi;
            r[17] = {};
            goto L187d1c;
        L187d00:
            r[2].ud[0] = sd(r[3].ud[0]) < sd(sx(DC_ELEMENT(EdSetVillagerNextPosFrame, weights, call.ram, ((r[17].uw[0] << 2) + call.sp()) + 0x2b0))) ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[17].ud[0] = sx(r[17].uw[0] + 0x1);
            L187d1c:
                r[2].ud[0] = sd(r[17].ud[0]) < 4 ? 1 : 0;
                if (r[2].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x187d00))
                        return;
                    goto L187d00;
                }
            }
            r[1].ud[0] = sd(r[17].ud[0]) < 4 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = sx(r[17].uw[0] + r[19].uw[0]);
                r[1].ud[0] = sd(r[2].ud[0]) < 4 ? 1 : 0;
                if (r[1].ud[0] == 0)
                {
                    r[2].ud[0] = sx(r[2].uw[0] - 0x4);
                }
                r[2].ud[0] = sx((r[2].uw[0] << 4) + call.sp());
                r[4].ud[0] = sx(call.sp() + 0x300);
                r[5].ud[0] = sx(call.sp() + 0xf0);
                r[6].ud[0] = sx(r[2].uw[0] + 0x270);
                if (call.callGuest(8, 0x1217a0, 0x187d64)) // sceVu0AddVector
                    return;
            L187d64:
                r[4] = r[16];
                r[5].ud[0] = sx(call.sp() + 0x300);
                r[2].ud[0] = sx(DC_MEMBER(ArgSpills, r5, call.ram, call.sp() + 0xdc));
                f[12] = DC_FIELD(VillagerInfo, walkSpeed, call.ram, r[2].uw[0]);
                if (call.callGuest(8, 0x1563a0, 0x187d7c)) // CNPCharacter::SetSeq
                    return;
            L187d7c:
                goto L187d94;
            }
            r[4] = r[16];
            r[5].ud[0] = 0x3c;
            if (call.callGuest(8, 0x156410, 0x187d94)) // CNPCharacter::SetWait
                return;
        }
    L187d94:
        call.close(0x310, saves);
    }
    DC_RESUMES(0x187710, 0x187750, 0x187768, 0x18779c, 0x1877b4, 0x18783c, 0x187858, 0x187864, 0x1877c4, 0x18799c,
               0x1879e4, 0x187a20, 0x187a2c, 0x187a08, 0x187aa0, 0x187b58, 0x187b84, 0x1879ac, 0x187c18, 0x187c70,
               0x187ca8, 0x187ce0, 0x187d00, 0x187d64, 0x187d7c, 0x187d94);

    // EdGetTime(float): it calls fptosi, EdCheckTime.
    DC_FUNCTION(0x187e60, "EdGetTime__Ff", int, EdGetTime, (Float a0))
    {
        int fptosi2 = fptosi(a0 / 3.0f);
        if (EdCheckTime(a0, 11.5f, 2.5f))
            fptosi2 = 0;
        if (EdCheckTime(a0, 2.5f, 5.5f))
            fptosi2 = 1;
        if (EdCheckTime(a0, 5.5f, 8.5f))
            fptosi2 = 2;
        if (EdCheckTime(a0, 8.5f, 11.5f))
            return 3;
        return fptosi2;
    }

    // CDungeonMap::initSubmap(CDataAlloc2<1> *): it calls CWater::SetSize, CDungeonParts::initalize.
    DC_FUNCTION(0x1cc0f0, "initSubmap__11CDungeonMapFP14CDataAlloc2<1>", int, CDungeonMap_initSubmap, (Pointer<DngMap> self, int a1))
    {
        for (int i = 0; turn(i < 6); i++)
            self->bgModels[i] = 0;
        for (int i2 = 0; turn(i2 < 3); i2++)
            self->dummyModels[i2] = 0;
        self->treasureBoxTop0 = 0;
        self->treasureBoxModel0 = 0;
        self->treasureBoxCollision = 0;
        self->treasureBoxTop1 = 0;
        self->treasureBoxModel1 = 0;
        self->treasureBoxCollision1 = 0;
        self->nearWaterModel = 0;
        for (int i3 = 0; turn(i3 < 24); i3++)
            Pointer<DngTreasureBox>((i3 << 6) + self.address + 46688)->used = 0;
        for (int i4 = 0; turn(i4 < int(self->atlaBallCount)); i4++)
            Member(DngAtlaBall, active, uint32_t((i4 << 5) + self.address + 48276)) = 0;
        self->bgModelCount = 0;
        self->dummyModelCount = 0;
        self->dummyCount = 0;
        int setSize = CWater_SetSize(self.address + 144, 32, 32, a1);
        for (int i5 = 0; turn(i5 < 72); i5++)
        {
            setSize = self.address + (((((i5 << 3) - i5) << 2) + i5) << 4);
            CDungeonParts_initalize(setSize + 1168);
        }
        for (int i6 = 0; turn(i6 < 400); i6++)
        {
            int n = (i6 << 4) + self.address;
            Pointer<DngCell>(n + 40016)->part = -1;
            Member(DngCell, word08, uint32_t(n + 40024)) = Float(-1.0f).bits;
            self->cellMarks[i6] = 0;
            Member(DngCell, word0C, uint32_t(n + 40028)) = 0;
        }
        for (int i7 = 0; turn(i7 < 16); i7++)
            self->roomsSeen[i7] = 0;
        for (int i8 = 0; turn(i8 < 4); i8++)
        {
            int n2 = i8 * 4912;
            Pointer<DngNpc> dngNpc(self.address + n2 + 48624);
            setSize = callAt<int>(Pointer<CCharacterVtbl>(dngNpc->chara.vtable)->initialize, int(dngNpc.address));
            int n3 = n2 + self.address;
            Member(DngNpc, setUp, uint32_t(n3 + 53188)) = 0;
            Member(DngNpc, drawCount, uint32_t(n3 + 53520)) = 0;
        }
        for (int i9 = 0; turn(i9 < 48); i9++)
        {
            int n4 = (((i9 << 2) + i9) << 4) + self.address;
            Member(DngEvent, kind, uint32_t(n4 + 36184)) = -1;
            Member(DngEvent, word2C, uint32_t(n4 + 36220)) = 0;
        }
        for (int i10 = 0; turn(i10 < 24); i10++)
        {
            int n5 = (i10 << 6) + self.address;
            Pointer<DngTreasureBox>(n5 + 46688)->used = 0;
            Member(DngTreasureBox, angle, uint32_t(n5 + 46732)) = 0;
            Member(DngTreasureBox, itemTrap, uint32_t(n5 + 46736)) = 0;
        }
        self->treasureBoxCount = 0;
        for (int i11 = 0; turn(i11 < 8); i11++)
            Member(DngAtlaBall, active, uint32_t((i11 << 5) + self.address + 48276)) = 0;
        self->atlaBallCount = 0;
        int i12 = 0;
        for (;;)
        {
            if (i12 >= 4)
                return setSize;
            loopTurned();
            Member(DngRoomLink, boxSet, uint32_t((((i12 << 1) + i12) << 3) + self.address + 48540)) = 0;
            i12++;
        }
    }

    // MGFlipWaitVSync(int): a leaf (no calls).
    DC_FUNCTION(0x12d6d0, "MGFlipWaitVSync__Fi", void, MGFlipWaitVSync, (int a0))
    {
        world().mgWaitVSync = a0;
    }

    // MGSetRenderInfo(float, float, float): it calls sceVu0UnitMatrix, sceVu0CopyMatrix.
    DC_FUNCTION(0x12d6e0, "MGSetRenderInfo__Ffff", int, MGSetRenderInfo, (Float a0, Float a1, Float a2))
    {
        Frame<0x60> frame;
        Float f = a2 - a1;
        mgRenderInfo().projection = a0.bits;
        mgRenderInfo().projScaleX = a0.bits;
        mgRenderInfo().projScaleY = a0.bits;
        mgRenderInfo().depthScale = (a1 * a2 * Float(16699999) / f).bits;
        mgRenderInfo().screenCenterX = Float(2048.0f).bits;
        mgRenderInfo().screenCenterY = Float(2048.0f).bits;
        mgRenderInfo().depthOffset = (-(Float(16700000) * a1 - 1.0f * a2) / f).bits;
        mgRenderInfo().nearVecX = 0;
        mgRenderInfo().nearVecY = 0;
        mgRenderInfo().nearDist = a1.bits;
        Float f2 = asFloat(*Pointer<uint32_t>(0x2a18a4));
        mgRenderInfo().farVecX = f2.bits;
        mgRenderInfo().farVecY = f2.bits;
        mgRenderInfo().farDist = a2.bits;
        mgRenderInfo().nearVec2X = 0;
        mgRenderInfo().nearVec2Y = 0;
        mgRenderInfo().nearVec2Z = 0;
        mgRenderInfo().nearVec2W = mgRenderInfo().nearDist;
        mgRenderInfo().farVec2X = f2.bits;
        mgRenderInfo().farVec2Y = f2.bits;
        mgRenderInfo().farVec2Z = 0;
        mgRenderInfo().farVec2W = mgRenderInfo().farDist;
        sceVu0UnitMatrix(frame + 0x20);
        Float nearDist = asFloat(mgRenderInfo().nearDist);
        Float farDist = asFloat(mgRenderInfo().farDist);
        Float projScaleX = asFloat(mgRenderInfo().projScaleX);
        Float f3 = Float(2047) * nearDist / projScaleX;
        Float f4 = 2.0f * nearDist / (f3 + f3);
        Pointer<FMatrix>(frame + 0x20)->m00 = f4.bits;
        Member(FMatrix, m11, frame + 0x34) = f4.bits;
        Float f5 = farDist - nearDist;
        Member(FMatrix, m22, frame + 0x48) = ((farDist + nearDist) / f5).bits;
        Member(FMatrix, m32, frame + 0x58) = (-2.0f * (farDist * nearDist) / f5).bits;
        Member(FMatrix, m23, frame + 0x4c) = 0x3f800000;
        Member(FMatrix, m33, frame + 0x5c) = 0;
        sceVu0CopyMatrix(0x1c75750, frame + 0x20);
        sceVu0UnitMatrix(0x1c75790);
        Float f6 = f3 * (projScaleX * 1.0f) / nearDist;
        mgRenderInfo().screen00 = f6.bits;
        mgRenderInfo().screen11 = f6.bits;
        mgRenderInfo().screen22 = ((-Float(16700000) + 1.0f) / 2.0f).bits;
        mgRenderInfo().screen32 = *Pointer<uint32_t>(0x2a18a8);
        mgRenderInfo().screen30 = 0x45000000;
        mgRenderInfo().screen31 = 0x45000000;
        mgRenderInfo().screen33 = 0x3f800000;
        return 0x1c70000;
    }

    // MGSetProjection(float): it calls MGSetRenderInfo.
    DC_FUNCTION(0x12d960, "MGSetProjection__Ff", int, MGSetProjection, (Float a0))
    {
        return MGSetRenderInfo(a0, asFloat(mgRenderInfo().nearDist), asFloat(mgRenderInfo().farDist));
    }

    // MGGetProjection(): a leaf (no calls).
    DC_FUNCTION(0x12d990, "MGGetProjection__Fv", Float, MGGetProjection, ())
    {
        return asFloat(mgRenderInfo().projection);
    }

    // MGSetViewMatrix_sub(float (*)[4], float, float): it calls sceVu0CopyMatrix, sceVu0UnitMatrix, MulMatrix,
    // sceVu0Normalize, atan2f, sqrtf.
    DC_ROUTINE(0x12dd60, "MGSetViewMatrix_sub__FPA4_fff", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {19, 0x40}, {18, 0x30}, {17, 0x20},
                                                                    {16, 0x10}};
        switch (call.from)
        {
        case 0x12dda0: goto L12dda0;
        case 0x12ddd8: goto L12ddd8;
        case 0x12ddf8: goto L12ddf8;
        case 0x12de04: goto L12de04;
        case 0x12de60: goto L12de60;
        case 0x12de74: goto L12de74;
        case 0x12dee0: goto L12dee0;
        case 0x12def0: goto L12def0;
        case 0x12df10: goto L12df10;
        case 0x12df20: goto L12df20;
        case 0x12df40: goto L12df40;
        default: break;
        }
        call.open(0x100, saves);
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[16] = r[4];
        f[21] = f[12];
        f[20] = f[13];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c755b0;
        r[5] = r[16];
        if (call.callGuest(8, 0x121840, 0x12dda0)) // sceVu0CopyMatrix
            return;
    L12dda0:
        r[1].ud[0] = 0x1c70000;
        mgRenderInfo(call.ram).eyeX = word(call, r[16].uw[0] + 0x30);
        r[1].ud[0] = 0x1c70000;
        mgRenderInfo(call.ram).eyeY = word(call, r[16].uw[0] + 0x34);
        f[0] = word(call, r[16].uw[0] + 0x38);
        r[1].ud[0] = 0x1c70000;
        mgRenderInfo(call.ram).eyeZ = f[0];
        r[1].ud[0] = 0x1c70000;
        mgRenderInfo(call.ram).eyeW = 0;
        r[4].ud[0] = sx(call.sp() + 0x60);
        if (call.callGuest(8, 0x1218a8, 0x12ddd8)) // sceVu0UnitMatrix
            return;
    L12ddd8:
        DC_MEMBER(FMatrix, m00, call.ram, call.sp() + 0x60) = f[21];
        DC_MEMBER(FMatrix, m11, call.ram, call.sp() + 0x74) = f[20];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75530;
        r[5].ud[0] = sx(call.sp() + 0x60);
        r[6] = r[16];
        if (call.callGuest(8, 0x1235d0, 0x12ddf8)) // MulMatrix
            return;
    L12ddf8:
        r[4].ud[0] = sx(call.sp() + 0xa0);
        if (call.callGuest(8, 0x1218a8, 0x12de04)) // sceVu0UnitMatrix
            return;
    L12de04:
        r[1].ud[0] = 0x1c70000;
        f[0] = mgRenderInfo(call.ram).projScaleX;
        DC_MEMBER(FMatrix, m11, call.ram, call.sp() + 0xb4) = f[0];
        DC_MEMBER(FMatrix, m00, call.ram, call.sp() + 0xa0) = f[0];
        r[1].ud[0] = 0x1c70000;
        f[0] = mgRenderInfo(call.ram).depthOffset;
        DC_MEMBER(FMatrix, m22, call.ram, call.sp() + 0xc8) = f[0];
        DC_MEMBER(FMatrix, m33, call.ram, call.sp() + 0xdc) = 0;
        r[2].ud[0] = 0x45000000;
        DC_MEMBER(FMatrix, m21, call.ram, call.sp() + 0xc4) = r[2].uw[0];
        DC_MEMBER(FMatrix, m20, call.ram, call.sp() + 0xc0) = r[2].uw[0];
        DC_MEMBER(FMatrix, m23, call.ram, call.sp() + 0xcc) = 0x3f800000;
        r[1].ud[0] = 0x1c70000;
        f[0] = mgRenderInfo(call.ram).depthScale;
        DC_MEMBER(FMatrix, m32, call.ram, call.sp() + 0xd8) = f[0];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c755f0;
        r[5].ud[0] = sx(call.sp() + 0xa0);
        r[2].ud[0] = 0x1c70000;
        r[6].ud[0] = 0x1c75530;
        if (call.callGuest(8, 0x1235d0, 0x12de60)) // MulMatrix
            return;
    L12de60:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75570;
        r[5].ud[0] = sx(call.sp() + 0xa0);
        if (call.callGuest(8, 0x121840, 0x12de74)) // sceVu0CopyMatrix
            return;
    L12de74:
        r[1].ud[0] = 0x1c70000;
        f[0] = mgRenderInfo(call.ram).viewMat02;
        DC_MEMBER(FVector, x, call.ram, call.sp() + 0xe0) = f[0] ^ 0x80000000;
        r[1].ud[0] = 0x1c70000;
        f[0] = mgRenderInfo(call.ram).viewMat12;
        r[18].ud[0] = sx(call.sp() + 0xe4);
        DC_MEMBER(FVector, y, call.ram, r[18].uw[0]) = f[0] ^ 0x80000000;
        r[1].ud[0] = 0x1c70000;
        f[0] = mgRenderInfo(call.ram).viewMat22;
        r[16].ud[0] = sx(call.sp() + 0xe8);
        DC_MEMBER(FVector, z, call.ram, r[16].uw[0]) = f[0] ^ 0x80000000;
        r[19].ud[0] = sx(call.sp() + 0xec);
        DC_MEMBER(FVector, w, call.ram, r[19].uw[0]) = 0;
        DC_MEMBER(FVector, x, call.ram, call.sp() + 0xf0) = DC_MEMBER(FVector, x, call.ram, call.sp() + 0xe0);
        DC_MEMBER(FVector, y, call.ram, call.sp() + 0xf4) = 0;
        f[0] = DC_MEMBER(FVector, z, call.ram, r[16].uw[0]);
        r[17].ud[0] = sx(call.sp() + 0xf8);
        DC_MEMBER(FVector, z, call.ram, r[17].uw[0]) = f[0];
        DC_MEMBER(FVector, w, call.ram, call.sp() + 0xfc) = 0;
        r[4].ud[0] = sx(call.sp() + 0xf0);
        r[5] = r[4];
        if (call.callGuest(8, 0x121648, 0x12dee0)) // sceVu0Normalize
            return;
    L12dee0:
        f[12] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0xf0);
        f[13] = DC_MEMBER(FVector, z, call.ram, r[17].uw[0]);
        if (call.callGuest(8, 0x11dd40, 0x12def0)) // atan2f
            return;
    L12def0:
        r[1].ud[0] = 0x1c70000;
        mgRenderInfo(call.ram).cameraYaw = f[0];
        f[0] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0xe0);
        call.ctx->facc = bozo::fmul(call.ctx, f[0], f[0]);
        f[0] = DC_MEMBER(FVector, z, call.ram, r[16].uw[0]);
        f[12] = bozo::fmadd(call.ctx, call.ctx->facc, f[0], f[0]);
        if (call.callGuest(8, 0x11de68, 0x12df10)) // sqrtf
            return;
    L12df10:
        f[12] = DC_MEMBER(FVector, y, call.ram, r[18].uw[0]);
        f[13] = f[0];
        if (call.callGuest(8, 0x11dd40, 0x12df20)) // atan2f
            return;
    L12df20:
        f[0] = f[0] ^ 0x80000000;
        r[1].ud[0] = 0x1c70000;
        mgRenderInfo(call.ram).cameraPitch = f[0];
        DC_MEMBER(FVector, w, call.ram, r[19].uw[0]) = 0;
        r[4].ud[0] = sx(call.sp() + 0xe0);
        r[5] = r[4];
        if (call.callGuest(8, 0x121648, 0x12df40)) // sceVu0Normalize
            return;
    L12df40:
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0x100, saves);
    }
    DC_RESUMES(0x12dd60, 0x12dda0, 0x12ddd8, 0x12ddf8, 0x12de04, 0x12de60, 0x12de74, 0x12dee0, 0x12def0, 0x12df10,
               0x12df20, 0x12df40);

    // MGSetViewMatrix(float (*)[4]): it calls MGSetViewMatrix_sub.
    DC_FUNCTION(0x12df70, "MGSetViewMatrix__FPA4_f", int, MGSetViewMatrix, (int a0))
    {
        return MGSetViewMatrix_sub(a0, 1.0f, asFloat(*Pointer<uint32_t>(0x2a194c)));
    }

    // MGSetViewMatrix(float (*)[4], float *): it calls MGSetViewMatrix, sceVu0CopyVector.
    DC_FUNCTION(0x12dfa0, "MGSetViewMatrix__FPA4_fPf", int, MGSetViewMatrix2, (int a0, Pointer<FVector> a1))
    {
        MGSetViewMatrix(a0);
        sceVu0CopyVector(0x1c75710, a1.address);
        mgRenderInfo().eyeX = a1->x;
        mgRenderInfo().eyeY = a1->y;
        mgRenderInfo().eyeZ = a1->z;
        mgRenderInfo().eyeW = 0;
        return 0x1c70000;
    }

    // MGSetFogParm(float, float, unsigned char, unsigned char, unsigned char, float, float): a leaf (no calls).
    DC_FUNCTION(0x12e010, "MGSetFogParm__FffUcUcUcff", void, MGSetFogParm, (Float a0, Float a1, int a2, int a3, int a4, Float a5, Float a6))
    {
        mgRenderInfo().fogMin = a5.bits;
        mgRenderInfo().fogMax = a6.bits;
        Float f = a5 - a6;
        Float f2 = a1 - a0;
        mgRenderInfo().fogOffset = ((a5 + a6 + f * (a1 + a0) / f2) / 2.0f).bits;
        mgRenderInfo().fogScale = (-a1 * a0 * f / f2).bits;
        mgRenderInfo().fogR = a2;
        mgRenderInfo().fogG = a3;
        mgRenderInfo().fogB = a4;
    }

    // MGSetBGColor(float, float, float, float): a leaf (no calls).
    DC_FUNCTION(0x12e090, "MGSetBGColor__Fffff", void, MGSetBGColor2, (Float a0, Float a1, Float a2, Float a3))
    {
        World &w = world();
        if (a0 < 0.0f && a1 < 0.0f && a2 < 0.0f && a3 < 0.0f)
            w.mgClearBackFlag = 0;
        else
            w.mgClearBackFlag = 1;
        if (a0 < 0.0f)
            a0 = 0.0f;
        if (a1 < 0.0f)
            a1 = 0.0f;
        if (a2 < 0.0f)
            a2 = 0.0f;
        if (a3 < 0.0f)
            a3 = 0.0f;
        if (a0 > 255.0f)
            a0 = 255.0f;
        if (a1 > 255.0f)
            a1 = 255.0f;
        if (a2 > 255.0f)
            a2 = 255.0f;
        if (a3 > 255.0f)
            a3 = 255.0f;
        mgBackColor().red = a0.bits;
        mgBackColor().green = a1.bits;
        mgBackColor().blue = a2.bits;
        mgBackColor().alpha = a3.bits;
    }

    // MGSetBGColor(float *): it calls MGSetBGColor.
    DC_FUNCTION(0x12e210, "MGSetBGColor__FPf", void, MGSetBGColor, (Pointer<FVector> a0))
    {
        MGSetBGColor2(asFloat(a0->x), asFloat(a0->y), asFloat(a0->z), asFloat(a0->w));
    }

    // MGGetBGColor(float *): it calls sceVu0CopyVector.
    DC_FUNCTION(0x12e240, "MGGetBGColor__FPf", int, MGGetBGColor, (int a0))
    {
        sceVu0CopyVector(a0, 0x1c75500);
        return 0x1c70000;
    }

    // MGScisioringForce(int): a leaf (no calls).
    DC_FUNCTION(0x12e270, "MGScisioringForce__Fi", void, MGScisioringForce, (int a0))
    {
        mgRenderInfo().scissorForce = a0;
    }

    // MGRotTransPers(int *, float *, int): it calls sceVu0ApplyMatrix, fptosi.
    DC_FUNCTION(0x12e290, "MGRotTransPers__FPiPfi", int, MGRotTransPers, (int a0, int a1, int a2))
    {
        Frame<0x80> frame;
        int n = 1;
        sceVu0ApplyMatrix(frame + 0x70, 0x1c75530, a1);
        int n2 = frame + 0x78;
        if (asFloat(Member(FVector, z, uint32_t(n2))) < 1.0f)
        {
            n = 0;
            Member(FVector, z, uint32_t(n2)) = Float(1.0f).bits;
        }
        Float f = 1.0f / asFloat(Member(FVector, z, uint32_t(n2)));
        Pointer<FVector>(frame + 0x70)->x = (asFloat(Pointer<FVector>(frame + 0x70)->x) * f).bits;
        int n3 = frame + 0x74;
        Member(FVector, y, uint32_t(n3)) = (asFloat(Member(FVector, y, uint32_t(n3))) * f).bits;
        Pointer<FVector>(frame + 0x70)->x = (asFloat(Pointer<FVector>(frame + 0x70)->x) * asFloat(mgRenderInfo().projScaleX)).bits;
        Member(FVector, y, uint32_t(n3)) = (asFloat(Member(FVector, y, uint32_t(n3))) * asFloat(mgRenderInfo().projScaleY)).bits;
        Member(FVector, z, uint32_t(n2)) = (f * asFloat(mgRenderInfo().depthScale)).bits;
        Pointer<FVector>(frame + 0x70)->x = (asFloat(Pointer<FVector>(frame + 0x70)->x) + asFloat(mgRenderInfo().screenCenterX)).bits;
        Member(FVector, y, uint32_t(n3)) = (asFloat(Member(FVector, y, uint32_t(n3))) + asFloat(mgRenderInfo().screenCenterY)).bits;
        Member(FVector, z, uint32_t(n2)) = (asFloat(Member(FVector, z, uint32_t(n2))) + asFloat(mgRenderInfo().depthOffset)).bits;
        *Pointer<uint32_t>(a0) = fptosi(16.0f * asFloat(Pointer<FVector>(frame + 0x70)->x));
        *Pointer<uint32_t>(a0 + 4) = fptosi(16.0f * asFloat(Member(FVector, y, uint32_t(n3))));
        *Pointer<uint32_t>(a0 + 8) = fptosi(asFloat(Member(FVector, z, uint32_t(n2))));
        if (a2)
        {
            Float f2 = asFloat(mgRenderInfo().fogOffset) + asFloat(mgRenderInfo().fogScale) * f;
            Float fogMin = asFloat(mgRenderInfo().fogMin);
            if (fogMin > f2)
                f2 = fogMin;
            Float fogMax = asFloat(mgRenderInfo().fogMax);
            if (fogMax < f2)
                f2 = fogMax;
            *Pointer<uint32_t>(a0 + 12) = fptosi(f2);
        }
        Float x = asFloat(Pointer<FVector>(frame + 0x70)->x);
        if (x >= 0.0f)
        {
            Float y = asFloat(Member(FVector, y, uint32_t(n3)));
            if (y >= 0.0f)
            {
                Float f3 = Float(4095);
                if (x <= f3 && y <= f3)
                    return n;
            }
        }
        return 0;
    }

    // MGRotTransPers2D(int *, float *, int): it calls sceVu0ApplyMatrix, fptosi.
    DC_FUNCTION(0x12e4e0, "MGRotTransPers2D__FPiPfi", int, MGRotTransPers2D, (int a0, int a1, int a2))
    {
        Frame<0x80> frame;
        int n, n2, n3;
        Float f, f2, fogMin, fogMax, x, y, f3;
        n = 1;
        sceVu0ApplyMatrix(frame + 0x70, 0x1c75530, a1);
        n2 = frame + 0x78;
        if (asFloat(Member(FVector, z, uint32_t(n2))) < 1.0f)
        {
            n = 0;
            Member(FVector, z, uint32_t(n2)) = Float(1.0f).bits;
        }
        f = 1.0f / asFloat(Member(FVector, z, uint32_t(n2)));
        Pointer<FVector>(frame + 0x70)->x = (asFloat(Pointer<FVector>(frame + 0x70)->x) * f).bits;
        n3 = frame + 0x74;
        Member(FVector, y, uint32_t(n3)) = (asFloat(Member(FVector, y, uint32_t(n3))) * (2.0f * f)).bits;
        Pointer<FVector>(frame + 0x70)->x = (asFloat(Pointer<FVector>(frame + 0x70)->x) * asFloat(mgRenderInfo().projScaleX)).bits;
        Member(FVector, y, uint32_t(n3)) = (asFloat(Member(FVector, y, uint32_t(n3))) * asFloat(mgRenderInfo().projScaleY)).bits;
        Member(FVector, z, uint32_t(n2)) = (f * asFloat(mgRenderInfo().depthScale)).bits;
        Pointer<FVector>(frame + 0x70)->x = (asFloat(Pointer<FVector>(frame + 0x70)->x) + asFloat(mgRenderInfo().screenCenterX)).bits;
        Member(FVector, y, uint32_t(n3)) = (asFloat(Member(FVector, y, uint32_t(n3))) + asFloat(mgRenderInfo().screenCenterY)).bits;
        Member(FVector, z, uint32_t(n2)) = (asFloat(Member(FVector, z, uint32_t(n2))) + asFloat(mgRenderInfo().depthOffset)).bits;
        *Pointer<uint32_t>(a0) = fptosi(asFloat(Pointer<FVector>(frame + 0x70)->x));
        *Pointer<uint32_t>(a0 + 4) = fptosi(asFloat(Member(FVector, y, uint32_t(n3))));
        *Pointer<uint32_t>(a0 + 8) = fptosi(asFloat(Member(FVector, z, uint32_t(n2))));
        if (a2)
        {
            f2 = asFloat(mgRenderInfo().fogOffset) + asFloat(mgRenderInfo().fogScale) * f;
            fogMin = asFloat(mgRenderInfo().fogMin);
            if (fogMin > f2)
                f2 = fogMin;
            fogMax = asFloat(mgRenderInfo().fogMax);
            if (fogMax < f2)
                f2 = fogMax;
            *Pointer<uint32_t>(a0 + 12) = fptosi(f2);
        }
        x = asFloat(Pointer<FVector>(frame + 0x70)->x);
        if (x >= 0.0f)
        {
            y = asFloat(Member(FVector, y, uint32_t(n3)));
            if (y >= 0.0f)
            {
                f3 = Float(4095);
                if (x <= f3 && y <= f3)
                    goto L1;
            }
        }
        n = 0;
    L1:
        *Pointer<uint32_t>(a0) -= 1728;
        *Pointer<uint32_t>(a0 + 4) -= 1824;
        return n;
    }

    // MGRotTransPers3DSprite(int *, int *, float *, float, float, int): a leaf (no calls).
    DC_ROUTINE(0x12e740, "MGRotTransPers3DSprite__FPiPiPfffi", leaf, v0)
    {
        auto &vf = call.ctx->vu0_vf;
        auto &acc = call.ctx->vu0_acc;
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {};
        call.open(0x20, saves);
        r[2].ud[0] = 0x3f000000;
        f[2] = r[2].uw[0];
        r[1].ud[0] = 0x1c70000;
        f[0] = mgRenderInfo(call.ram).projScaleX;
        word(call, call.sp()) = bozo::fmul(call.ctx, bozo::fmul(call.ctx, f[2], f[12]), f[0]);
        f[1] = bozo::fmul(call.ctx, f[2], f[13]);
        r[1].ud[0] = 0x1c70000;
        f[0] = mgRenderInfo(call.ram).projScaleY;
        f[0] = bozo::fmul(call.ctx, f[1], f[0]);
        word(call, call.sp() + 0x4) = f[0];
        if (r[7].ud[0] == 0)
        {
            r[2].ud[0] = 0x1c70000;
            r[3].ud[0] = 0x1c755f0;
            r[2].ud[0] = sx(call.sp() + 0x0);
            lq(call.ram, r[3].uw[0], &vf[1]);
            lq(call.ram, (0x1c75600), &vf[2]);
            lq(call.ram, (0x1c75610), &vf[3]);
            lq(call.ram, (0x1c75620), &vf[4]);
            lq(call.ram, r[6].uw[0], &vf[5]);
            lq(call.ram, r[2].uw[0], &vf[6]);
            bozo::vu0::mul(call.ctx, acc, vf[1], bozo::vu0::bc(vf[5], 0), 15);
            bozo::vu0::madd(call.ctx, acc, acc, vf[2], bozo::vu0::bc(vf[5], 1), 15);
            bozo::vu0::madd(call.ctx, acc, acc, vf[3], bozo::vu0::bc(vf[5], 2), 15);
            bozo::vu0::madd(call.ctx, vf[10], acc, vf[4], bozo::vu0::bc(vf[5], 3), 15);
            call.ctx->vu0_q_bits = bozo::vu0::div(call.ctx, vf[0].u[3], vf[10].u[3]);
            /* vwaitq: Q is ready at once */
            bozo::vu0::mul(call.ctx, vf[10], vf[10], bozo::vu0::broadcast(call.ctx->vu0_q_bits), 14);
            bozo::vu0::mul(call.ctx, vf[6], vf[6], bozo::vu0::broadcast(call.ctx->vu0_q_bits), 12);
            bozo::vu0::move(vf[11], vf[10], 15);
            bozo::vu0::move(vf[12], vf[10], 15);
            bozo::vu0::sub(call.ctx, vf[11], vf[11], vf[6], 12);
            bozo::vu0::add(call.ctx, vf[12], vf[12], vf[6], 12);
            bozo::vu0::sub(call.ctx, vf[20], vf[0], vf[0], 15);
            r[2].ud[0] = 0x4580;
            r[2].ud[0] = (((r[2].ud[0] << 16) << 16) | 0x4580) << 16;
            std::memcpy(&vf[21], &r[2], 16);
            bozo::vu0::writeControl(call.ctx, call.rt, 16, 0);
            bozo::vu0::sub(call.ctx, vf[25], vf[11], vf[20], 13);
            bozo::vu0::sub(call.ctx, vf[25], vf[21], vf[11], 12);
            bozo::vu0::sub(call.ctx, vf[25], vf[12], vf[20], 13);
            bozo::vu0::sub(call.ctx, vf[25], vf[21], vf[12], 12);
            /* vnop */
            /* vnop */
            /* vnop */
            /* vnop */
            /* vnop */
            r[2].ud[0] = sx(bozo::vu0::readControl(call.ctx, call.rt, 16));
            r[2].ud[0] = r[2].ud[0] & 0xc0;
            bozo::vu0::ftoi(vf[11], vf[11], 12, 4);
            bozo::vu0::ftoi(vf[11], vf[11], 2, 0);
            bozo::vu0::ftoi(vf[12], vf[12], 12, 4);
            bozo::vu0::ftoi(vf[12], vf[12], 2, 0);
            sq(call.ram, r[4].uw[0], &vf[11]);
            sq(call.ram, r[5].uw[0], &vf[12]);
            r[2].ud[0] = 0 < r[2].ud[0] ? 1 : 0;
            r[2].ud[0] = (r[2].ud[0] ^ 0x1) & 0xff;
        }
        else
        {
            r[2].ud[0] = 0x250000;
            r[2].ud[0] = 0x250b60;
            r[3].ud[0] = sx(call.sp() + 0x10);
            lq(call.ram, r[2].uw[0], &r[2]);
            sq(call.ram, r[3].uw[0], &r[2]);
            r[1].ud[0] = 0x1c70000;
            f[0] = mgRenderInfo(call.ram).fogOffset;
            word(call, call.sp() + 0x10) = f[0];
            r[1].ud[0] = 0x1c70000;
            f[0] = mgRenderInfo(call.ram).fogMax;
            word(call, call.sp() + 0x14) = f[0];
            r[1].ud[0] = 0x1c70000;
            f[0] = mgRenderInfo(call.ram).fogMin;
            word(call, call.sp() + 0x18) = f[0];
            r[1].ud[0] = 0x1c70000;
            f[0] = mgRenderInfo(call.ram).fogScale;
            word(call, call.sp() + 0x1c) = f[0];
            r[2].ud[0] = 0x1c70000;
            r[7].ud[0] = 0x1c755f0;
            r[2].ud[0] = sx(call.sp() + 0x0);
            lq(call.ram, r[7].uw[0], &vf[1]);
            lq(call.ram, (0x1c75600), &vf[2]);
            lq(call.ram, (0x1c75610), &vf[3]);
            lq(call.ram, (0x1c75620), &vf[4]);
            lq(call.ram, r[6].uw[0], &vf[5]);
            lq(call.ram, r[2].uw[0], &vf[6]);
            lq(call.ram, r[3].uw[0], &vf[7]);
            bozo::vu0::mul(call.ctx, acc, vf[1], bozo::vu0::bc(vf[5], 0), 15);
            bozo::vu0::madd(call.ctx, acc, acc, vf[2], bozo::vu0::bc(vf[5], 1), 15);
            bozo::vu0::madd(call.ctx, acc, acc, vf[3], bozo::vu0::bc(vf[5], 2), 15);
            bozo::vu0::madd(call.ctx, vf[10], acc, vf[4], bozo::vu0::bc(vf[5], 3), 15);
            call.ctx->vu0_q_bits = bozo::vu0::div(call.ctx, vf[0].u[3], vf[10].u[3]);
            /* vwaitq: Q is ready at once */
            bozo::vu0::mul(call.ctx, vf[10], vf[10], bozo::vu0::broadcast(call.ctx->vu0_q_bits), 14);
            bozo::vu0::mul(call.ctx, vf[6], vf[6], bozo::vu0::broadcast(call.ctx->vu0_q_bits), 12);
            bozo::vu0::mul(call.ctx, acc, vf[0], bozo::vu0::bc(vf[7], 0), 1);
            bozo::vu0::madd(call.ctx, vf[31], acc, vf[7], bozo::vu0::broadcast(call.ctx->vu0_q_bits), 1);
            bozo::vu0::mini(vf[31], vf[31], bozo::vu0::bc(vf[7], 1), 1);
            bozo::vu0::max(vf[31], vf[31], bozo::vu0::bc(vf[7], 2), 1);
            bozo::vu0::move(vf[11], vf[10], 15);
            bozo::vu0::move(vf[12], vf[10], 15);
            bozo::vu0::sub(call.ctx, vf[11], vf[11], vf[6], 12);
            bozo::vu0::add(call.ctx, vf[12], vf[12], vf[6], 12);
            bozo::vu0::sub(call.ctx, vf[20], vf[0], vf[0], 15);
            r[2].ud[0] = 0x4580;
            r[2].ud[0] = (((r[2].ud[0] << 16) << 16) | 0x4580) << 16;
            std::memcpy(&vf[21], &r[2], 16);
            bozo::vu0::writeControl(call.ctx, call.rt, 16, 0);
            bozo::vu0::sub(call.ctx, vf[25], vf[11], vf[20], 13);
            bozo::vu0::sub(call.ctx, vf[25], vf[21], vf[11], 12);
            bozo::vu0::sub(call.ctx, vf[25], vf[12], vf[20], 13);
            bozo::vu0::sub(call.ctx, vf[25], vf[21], vf[12], 12);
            /* vnop */
            /* vnop */
            /* vnop */
            /* vnop */
            /* vnop */
            r[2].ud[0] = sx(bozo::vu0::readControl(call.ctx, call.rt, 16));
            r[2].ud[0] = r[2].ud[0] & 0xc0;
            bozo::vu0::ftoi(vf[11], vf[11], 12, 4);
            bozo::vu0::ftoi(vf[11], vf[11], 2, 0);
            bozo::vu0::ftoi(vf[11], vf[31], 1, 0);
            bozo::vu0::ftoi(vf[12], vf[12], 12, 4);
            bozo::vu0::ftoi(vf[12], vf[12], 2, 0);
            bozo::vu0::ftoi(vf[12], vf[31], 1, 0);
            sq(call.ram, r[4].uw[0], &vf[11]);
            sq(call.ram, r[5].uw[0], &vf[12]);
            r[2].ud[0] = 0 < r[2].ud[0] ? 1 : 0;
            r[2].ud[0] = (r[2].ud[0] ^ 0x1) & 0xff;
        }
        if (r[2].ud[0] == 0)
        {
            r[2] = {};
            goto L12e984;
        }
    L12e984:
        call.close(0x20, saves);
    }

    // MGCalcColor(float *, float *): a leaf (no calls).
    DC_ROUTINE(0x12e990, "MGCalcColor__FPfPf", leaf, v0)
    {
        auto &vf = call.ctx->vu0_vf;
        auto &acc = call.ctx->vu0_acc;
        auto &r = call.ctx->r;
        word(call, r[4].uw[0]) = 0x437f0000;
        r[3].ud[0] = 0x1c70000;
        r[7].ud[0] = 0x1c75630;
        r[3].ud[0] = 0x1c70000;
        r[6].ud[0] = 0x1c75670;
        r[3].ud[0] = 0x1c70000;
        r[3].ud[0] = 0x1c756b0;
        lq(call.ram, r[4].uw[0], &vf[20]);
        lq(call.ram, r[5].uw[0], &vf[10]);
        lq(call.ram, r[7].uw[0], &vf[1]);
        lq(call.ram, (0x1c75640), &vf[2]);
        lq(call.ram, (0x1c75650), &vf[3]);
        lq(call.ram, r[6].uw[0], &vf[5]);
        lq(call.ram, (0x1c75680), &vf[6]);
        lq(call.ram, (0x1c75690), &vf[7]);
        lq(call.ram, (0x1c756a0), &vf[8]);
        lq(call.ram, r[3].uw[0], &vf[9]);
        bozo::vu0::mul(call.ctx, acc, vf[1], bozo::vu0::bc(vf[10], 0), 15);
        bozo::vu0::madd(call.ctx, acc, acc, vf[2], bozo::vu0::bc(vf[10], 1), 15);
        bozo::vu0::madd(call.ctx, vf[11], acc, vf[3], bozo::vu0::bc(vf[10], 2), 15);
        /* vnop */
        /* vnop */
        /* vnop */
        bozo::vu0::max(vf[12], vf[11], bozo::vu0::bc(vf[0], 0), 15);
        /* vnop */
        /* vnop */
        bozo::vu0::mul(call.ctx, acc, vf[9], bozo::vu0::bc(vf[0], 3), 15);
        bozo::vu0::madd(call.ctx, acc, acc, vf[5], bozo::vu0::bc(vf[12], 0), 15);
        bozo::vu0::madd(call.ctx, acc, acc, vf[6], bozo::vu0::bc(vf[12], 1), 15);
        bozo::vu0::madd(call.ctx, acc, acc, vf[7], bozo::vu0::bc(vf[12], 2), 15);
        bozo::vu0::madd(call.ctx, vf[13], acc, vf[8], bozo::vu0::bc(vf[12], 3), 15);
        /* vnop */
        /* vnop */
        /* vnop */
        bozo::vu0::mini(vf[14], vf[13], bozo::vu0::bc(vf[20], 0), 15);
        /* vnop */
        /* vnop */
        /* vnop */
        sq(call.ram, r[4].uw[0], &vf[14]);
        return;
    }

    // MGClipBox(CBoxVu0 *): it calls MGClipVertex.
    DC_FUNCTION(0x12ec80, "MGClipBox__FP7CBoxVu0", int, MGClipBox, (int a0))
    {
        Frame<0xc0> frame;
        Member(MGClipBoxFrame, ends[0], frame + 0xb0) = a0 + 16;
        Pointer<ArgSpills>(frame + 0xb4)->r4 = a0;
        int n = 63;
        int i = 0;
        for (;;)
        {
            if (i >= 8)
                return 1;
            loopTurned();
            Pointer<MGClipBoxFrame> mGClipBoxFrame((i << 4) + (frame + 0));
            mGClipBoxFrame->corners[0].w = Float(1.0f).bits;
            Pointer<FVector> fVector(mGClipBoxFrame.address + 48);
            fVector->x = Pointer<FVector>(Pointer<MGClipBoxFrame>(frame + 0)->ends[i & 1])->x;
            mGClipBoxFrame->corners[0].y = Pointer<FVector>(Pointer<MGClipBoxFrame>(frame + 0)->ends[i & 2])->y;
            mGClipBoxFrame->corners[0].z = Pointer<FVector>(Pointer<MGClipBoxFrame>(frame + 0)->ends[i & 4])->z;
            int mGClipVertex = MGClipVertex(fVector);
            if (!mGClipVertex)
                return 0;
            n = n & mGClipVertex;
            if (!n)
                return 0;
            i++;
        }
    }

    // CopyCMapParts(CMapParts *, CMapParts *, CDataAlloc2<1> *): it calls CopyFrameVu1, CObjectFrame::SetFrame,
    // CMapObject::GetCollisionFrame, CopyFrame, CFrame::SetPosition, CFrame::SetRotation.
    DC_FUNCTION(0x1837a0, "CopyCMapParts__FP9CMapPartsP9CMapPartsP14CDataAlloc2<1>", int, CopyCMapParts, (Pointer<CMapParts> a0, Pointer<CMapParts> a1, int a2))
    {
        for (int i = 0; turn(i < 4); i++)
            CObjectFrame_SetFrame(a0, CopyFrameVu1(a1->frames[i], a2), i);
        a0->collisionFrame = CopyFrame(CMapObject_GetCollisionFrame(a1), a2);
        a0->extraModelA = CopyFrameVu1(a1->extraModelA, a2);
        a0->extraModelB = CopyFrameVu1(a1->extraModelB, a2);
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
        a0->collisionFrame2 = CopyFrame(collisionFrame22, a2);
        int copyFrameVu1 = CopyFrameVu1(a1->subFrame, a2);
        a0->subFrame = copyFrameVu1;
        return copyFrameVu1;
    }

    // C3DSprite::C3DSprite(): it calls C3DSprite::Initialize.
    DC_FUNCTION(0x183760, "__ct__9C3DSpriteFv", int, C3DSprite_construct, (Pointer<C3DSprite> self))
    {
        self->texRectH = 0;
        self->texRectW = 0;
        self->texRectY = 0;
        self->texRectX = 0;
        C3DSprite_Initialize(self);
        return self.address;
    }

    // WaitVSync(int): it calls MGGetVSyncCount.
    DC_FUNCTION(0x12d070, "WaitVSync__Fi", int, WaitVSync, (int a0))
    {
        while (turn(true))
        {
            int mGGetVSyncCount = MGGetVSyncCount();
            for (int n = 0; turn(n < 10); n = 0 - (0 - n) + 1)
            {
            }
            if (a0 != mGGetVSyncCount)
                return mGGetVSyncCount;
            for (int n2 = 0; turn(n2 < 10); n2 = 0 - (0 - n2) + 1)
            {
            }
        }
    }
    DC_REPLACED(0x12d070);

    // MGEndFrame(): it calls fptodp, sceVif1PkEnd, sceVif1PkTerminate, sceGsSyncPath, printf, Exit,
    // CDataAlloc2_1_::Alloc, FlushCache and others.
    DC_ROUTINE(0x12d100, "MGEndFrame__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x12d1c8: goto L12d1c8;
        case 0x12d1ec: goto L12d1ec;
        case 0x12d1f8: goto L12d1f8;
        case 0x12d208: goto L12d208;
        case 0x12d220: goto L12d220;
        case 0x12d23c: goto L12d23c;
        case 0x12d25c: goto L12d25c;
        case 0x12d268: goto L12d268;
        case 0x12d330: goto L12d330;
        case 0x12d340: goto L12d340;
        case 0x12d39c: goto L12d39c;
        case 0x12d3a8: goto L12d3a8;
        case 0x12d3bc: goto L12d3bc;
        case 0x12d3cc: goto L12d3cc;
        case 0x12d3e4: goto L12d3e4;
        case 0x12d274: goto L12d274;
        case 0x12d494: goto L12d494;
        case 0x12d4ec: goto L12d4ec;
        case 0x12d568: goto L12d568;
        default: break;
        }
        call.open(0x60, saves);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(reinterpret_cast<uint8_t &>(world().frameCountInit)));
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = 1;
            world().frameCount = r[2].uw[0];
            reinterpret_cast<uint8_t &>(world().frameCountInit) = static_cast<uint8_t>(r[2].uw[0]);
        }
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(reinterpret_cast<uint8_t &>(world().oldVCountInit)));
        if (r[2].ud[0] == 0)
        {
            world().oldVCount = 0;
            r[2].ud[0] = 1;
            reinterpret_cast<uint8_t &>(world().oldVCountInit) = static_cast<uint8_t>(r[2].uw[0]);
        }
        r[2].ud[0] = sx(world().frameCount);
        if (r[2].ud[0] == 0)
        {
            r[1].ud[0] = 0x10000000;
            r[3].ud[0] = 0;
            r[2].ud[0] = sx(r[3].uw[0] - world().hCount);
            if (sd(r[2].ud[0]) >= 0)
            {
                f[0] = r[2].uw[0];
                f[1] = bozo::ps2f::fromInt(f[0]);
            }
            else
            {
                r[3].ud[0] = sx(r[2].uw[0] >> 1);
                r[2].ud[0] = r[2].ud[0] & 0x1;
                r[3].ud[0] = r[3].ud[0] | r[2].ud[0];
                f[0] = r[3].uw[0];
                f[1] = bozo::ps2f::fromInt(f[0]);
                f[1] = bozo::fadd(call.ctx, f[1], f[1]);
            }
            f[1] = bozo::fdiv(call.ctx, f[1], 0x43830000u);
            r[2].ud[0] = 0x42c80000;
            f[0] = r[2].uw[0];
            f[12] = bozo::fmul(call.ctx, f[0], f[1]);
            if (call.callGuest(8, 0x111240, 0x12d1c8)) // fptodp
                return;
        L12d1c8:
            r[3].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x298e48;
            r[5] = r[2];
        }
        r[5] = {};
        goto L12d268;
        if (call.callGuest(8, 0x120de0, 0x12d1ec)) // sceVif1PkEnd
            return;
    L12d1ec:
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        if (call.callGuest(8, 0x120c28, 0x12d1f8)) // sceVif1PkTerminate
            return;
    L12d1f8:
        r[4] = {};
        r[5] = {};
        if (call.callGuest(8, 0x112f98, 0x12d208)) // sceGsSyncPath
            return;
    L12d208:
        if (sd(r[2].ud[0]) < 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x298e58;
            if (call.callGuest(8, 0x104698, 0x12d220)) // printf
                return;
        L12d220:
            r[3].ud[0] = sx(gpWord(call, -0x742c));
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x298e60;
            r[5].ud[0] = sx(word(call, r[3].uw[0] + 0x4));
            r[6].ud[0] = sx(word(call, r[3].uw[0]));
            if (call.callGuest(8, 0x104698, 0x12d23c)) // printf
                return;
        L12d23c:
            r[2].ud[0] = sx(gpWord(call, -0x7464));
            r[3].ud[0] = sx(word(call, r[2].uw[0] + 0xc));
            r[5].ud[0] = sx(r[3].uw[0] - word(call, r[2].uw[0] + 0x8));
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x298e78;
            if (call.callGuest(8, 0x104698, 0x12d25c)) // printf
                return;
        L12d25c:
            r[4].ud[0] = sx(0xffffffff);
            if (call.callGuest(8, 0x113f40, 0x12d268)) // Exit
                return;
        }
    L12d268:
        // the port's native site (its visibility query batch, dc_native.patches)
        if (!bozo_native_instruction(call.ram, call.ctx, call.rt, 0x12d268))
            r[16] = bozo::mmi::paddub(r[0], r[0]); // (zero)
        goto L12d438;
        for (;;)
        {
        L12d274:
            r[18].ud[0] = sx(r[16].uw[0] << 4);
            r[2].ud[0] = 0x1c70000;
            r[2].ud[0] = sx(0x1c751c0u + r[18].uw[0]);
            r[2].ud[0] = sx(DC_MEMBER(MgPickQuery, on, call.ram, r[2].uw[0]));
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = 0x1c70000;
                r[20].ud[0] = sx(0x1c751c4u + r[18].uw[0]);
                r[3].ud[0] = sx(DC_MEMBER(MgPickQuery, x, call.ram, r[20].uw[0]));
                r[2].ud[0] = sd(r[3].ud[0]) < 4 ? 1 : 0;
                if (r[2].ud[0] == 0)
                {
                    r[1].ud[0] = sd(r[3].ud[0]) < 637 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                        goto L12d2d4;
                }
                r[3].ud[0] = sx(0xffffffff);
                r[2].ud[0] = 0x1c70000;
                r[2].ud[0] = sx(0x1c751ccu + r[18].uw[0]);
                DC_MEMBER(MgPickQuery, depth, call.ram, r[2].uw[0]) = r[3].uw[0];
                goto L12d428;
            L12d2d4:
                r[2].ud[0] = 0x1c70000;
                r[19].ud[0] = sx(0x1c751c8u + r[18].uw[0]);
                r[3].ud[0] = sx(DC_MEMBER(MgPickQuery, y, call.ram, r[19].uw[0]));
                r[2].ud[0] = sd(r[3].ud[0]) < 4 ? 1 : 0;
                if (r[2].ud[0] == 0)
                {
                    r[1].ud[0] = sd(r[3].ud[0]) < 445 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                        goto L12d318;
                }
                r[3].ud[0] = sx(0xffffffff);
                r[2].ud[0] = 0x1c70000;
                r[2].ud[0] = sx(0x1c751ccu + r[18].uw[0]);
                DC_MEMBER(MgPickQuery, depth, call.ram, r[2].uw[0]) = r[3].uw[0];
                goto L12d428;
            L12d318:
                r[2].ud[0] = sx(world().workBuffer);
                DC_FIELD(CDataAlloc2, used, call.ram, r[2].uw[0]) = 0;
                r[4].ud[0] = sx(world().workBuffer);
                r[5].ud[0] = 0x800;
                if (call.callGuest(8, 0x1278a0, 0x12d330)) // CDataAlloc2_1_::Alloc
                    return;
            L12d330:
                r[17] = r[2];
                r[4] = {};
                if (call.callGuest(8, 0x1145a0, 0x12d340)) // FlushCache
                    return;
            L12d340:
                r[2].ud[0] = half(call, call.gpRelative(-0x7410));
                r[2].ud[0] = r[2].ud[0] & 0x1ff;
                r[5].ud[0] = static_cast<uint64_t>(sd(sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0] << 11) >> 6)) << 48) >> 48);
                r[8].ud[0] = static_cast<uint64_t>(sd(sx(word(call, r[20].uw[0]) - 0x4) << 48) >> 48);
                r[9].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(word(call, r[19].uw[0])) >> 1) - 0x4) << 48;
                r[9].ud[0] = static_cast<uint64_t>(sd(r[9].ud[0]) >> 48);
                r[2].ud[0] = 0x1c80000;
                r[4].ud[0] = 0x1c7a7c0;
                r[6].ud[0] = 0xa;
                r[7].ud[0] = 0x30;
                r[10].ud[0] = 8;
                r[11] = r[10];
                if (call.callGuest(8, 0x113498, 0x12d39c)) // sceGsSetDefStoreImage
                    return;
            L12d39c:
                r[4] = {};
                if (call.callGuest(8, 0x1145a0, 0x12d3a8)) // FlushCache
                    return;
            L12d3a8:
                r[2].ud[0] = 0x1c80000;
                r[4].ud[0] = 0x1c7a7c0;
                r[5] = r[17];
                if (call.callGuest(8, 0x113758, 0x12d3bc)) // sceGsExecStoreImage
                    return;
            L12d3bc:
                r[4] = {};
                r[5] = {};
                if (call.callGuest(8, 0x112f98, 0x12d3cc)) // sceGsSyncPath
                    return;
            L12d3cc:
                r[3].ud[0] = (sx(word(call, r[17].uw[0])) << 40) >> 40;
                r[4] = {};
                goto L12d40c;
                for (;;)
                {
                L12d3e4:
                    r[2].ud[0] = (sx(word(call, r[17].uw[0] + (r[4].uw[0] << 2))) << 40) >> 40;
                    r[1].ud[0] = sd(r[2].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        r[3] = r[2];
                    }
                    r[4].ud[0] = sx(r[4].uw[0] + 0x1);
                L12d40c:
                    r[2].ud[0] = sd(r[4].ud[0]) < 64 ? 1 : 0;
                    if (r[2].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x12d3e4))
                        return;
                }
                r[2].ud[0] = 0x1c70000;
                r[2].ud[0] = sx(0x1c751ccu + r[18].uw[0]);
                DC_MEMBER(MgPickQuery, depth, call.ram, r[2].uw[0]) = r[3].uw[0];
            }
        L12d428:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
            r[2].ud[0] = sd(r[16].ud[0]) < 16 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x12d274))
                return;
        }
    L12d438:
        r[5].ud[0] = sx(gpWord(call, -0x7438));
        r[4].ud[0] = 0;
        r[3].ud[0] = 0 + 0x40;
        r[2].ud[0] = (r[4].ud[0] & sx(0xffffffbf)) | r[3].ud[0];
        r[1].ud[0] = 0x10000000;
        r[16].ud[0] = 0;
        gpWord(call, -0x73ec) = 0;
        r[2].ud[0] = world().oldVCount;
        r[3].ud[0] = sx(world().vcount);
        if (r[2].ud[0] != r[3].ud[0])
        {
            r[2].ud[0] = 1;
            gpWord(call, -0x73ec) = r[2].uw[0];
        }
        r[2].ud[0] = sx(world().mgWaitVSync);
        if (r[2].ud[0] != 0)
        {
            world().oldVCount = r[3].ud[0];
        }
        r[4].ud[0] = sx(static_cast<uint32_t>(world().oldVCount)); // lw: its low word
        if (call.callGuest(8, 0x12d070, 0x12d494)) // WaitVSync
            return;
    L12d494:
        world().oldVCount = sx(world().vcount);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(reinterpret_cast<uint8_t &>(world().captureInit)));
        if (r[2].ud[0] == 0)
        {
            world().capture = 0;
            r[2].ud[0] = 1;
            reinterpret_cast<uint8_t &>(world().captureInit) = static_cast<uint8_t>(r[2].uw[0]);
        }
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(reinterpret_cast<uint8_t &>(world().captureStartInit)));
        if (r[2].ud[0] == 0)
        {
            world().captureStart = 0;
            r[2].ud[0] = 1;
            reinterpret_cast<uint8_t &>(world().captureStartInit) = static_cast<uint8_t>(r[2].uw[0]);
        }
        r[2].ud[0] = sx(world().capture);
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = sx(gpWord(call, -0x7428));
            if (r[2].ud[0] != 0)
            {
                if (call.callGuest(8, 0x12c800, 0x12d4ec)) // StoreImage
                    return;
            L12d4ec:
                world().capture = 0;
            }
        }
        r[2].ud[0] = sx(world().frameCount);
        if (r[2].ud[0] == 0)
        {
            r[1].ud[0] = 0x10000000;
            r[2].ud[0] = sx(0u - r[16].uw[0]);
            if (sd(r[2].ud[0]) >= 0)
            {
                f[0] = r[2].uw[0];
                f[1] = bozo::ps2f::fromInt(f[0]);
            }
            else
            {
                r[3].ud[0] = sx(r[2].uw[0] >> 1);
                r[2].ud[0] = r[2].ud[0] & 0x1;
                r[3].ud[0] = r[3].ud[0] | r[2].ud[0];
                f[0] = r[3].uw[0];
                f[1] = bozo::ps2f::fromInt(f[0]);
                f[1] = bozo::fadd(call.ctx, f[1], f[1]);
            }
            f[1] = bozo::fdiv(call.ctx, f[1], 0x43830000u);
            r[2].ud[0] = 0x42c80000;
            f[0] = r[2].uw[0];
            f[12] = bozo::fmul(call.ctx, f[0], f[1]);
            if (call.callGuest(8, 0x111240, 0x12d568)) // fptodp
                return;
        L12d568:
            r[3].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x298e88;
            r[5] = r[2];
        }
        world().frameCount = world().frameCount + 0x1;
        r[2].ud[0] = sx(world().frameCount);
        r[1].ud[0] = sd(r[2].ud[0]) < 61 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            world().frameCount = 0;
        }
        r[2].ud[0] = sx(gpWord(call, -0x7440));
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75420;
        }
        else
        {
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75330;
        }
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, call.gpRelative(-0x7428))));
        r[2].ud[0] = 0 < sx(gpWord(call, -0x73ec)) ? 1 : 0;
        r[2].ud[0] = (r[2].ud[0] ^ 0x1) & 0xff;
        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
        r[7].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0] << 48) >> 48);
        r[5].ud[0] = 0x800;
        r[6] = r[5];
        r[4] = {};
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c752d0;
        r[5].ud[0] = sx(gpWord(call, -0x7440));
        r[4].ud[0] = sx(world().dmaCh2);
        r[5] = {};
        r[6] = {};
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(reinterpret_cast<uint8_t &>(world().captureFrameInit)));
        if (r[2].ud[0] == 0)
        {
            world().captureFrame = 0;
            r[2].ud[0] = 1;
            reinterpret_cast<uint8_t &>(world().captureFrameInit) = static_cast<uint8_t>(r[2].uw[0]);
        }
        world().captureFrame = world().captureFrame + 0x1;
        r[4].ud[0] = 1;
        r[5].ud[0] = sx(gpWord(call, -0x7438));
        r[4].ud[0] = 0;
        r[3].ud[0] = 0 + 0x40;
        r[2].ud[0] = (r[4].ud[0] & sx(0xffffffbf)) | r[3].ud[0];
        r[4] = {};
        r[4].ud[0] = sx(gpWord(call, -0x7438));
        r[5].ud[0] = 0;
        r[3].ud[0] = 0 < sx(gpWord(call, -0x7440)) ? 1 : 0;
        r[3].ud[0] = (r[3].ud[0] ^ 0x1) & 0xff;
        gpWord(call, -0x7440) = r[3].uw[0];
        call.close(0x60, saves);
    }
    DC_RESUMES(0x12d100, 0x12d1c8, 0x12d1ec, 0x12d1f8, 0x12d208, 0x12d220, 0x12d23c, 0x12d25c, 0x12d268, 0x12d330,
               0x12d340, 0x12d39c, 0x12d3a8, 0x12d3bc, 0x12d3cc, 0x12d3e4, 0x12d274, 0x12d494, 0x12d4ec, 0x12d568);
    DC_WAITS(0x12d100); // WaitVSync: the vblank's time, not its own

    // MGSetWindowRect(): it calls GetVif1Packet, sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag,
    // sceVif1PkAddGsAD, sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode.
    DC_FUNCTION(0x12d9a0, "MGSetWindowRect__Fv", int, MGSetWindowRect, ())
    {
        Frame<0x30> frame;
        mgWindowRect().x = 0;
        mgWindowRect().y = 0;
        mgWindowRect().width = 640;
        mgWindowRect().height = 224;
        int x = mgWindowRect().x;
        *Pointer<uint16_t>(frame + 0x28) = (*Pointer<uint16_t>(frame + 0x28) & -2048) | ((x >> 1) & 2047);
        *Pointer<uint16_t>(frame + 0x2a) = (*Pointer<uint16_t>(frame + 0x2a) & -2048) | ((x + mgWindowRect().width) & 2047);
        int y = mgWindowRect().y;
        *Pointer<uint16_t>(frame + 0x2c) = (*Pointer<uint16_t>(frame + 0x2c) & -2048) | (y & 2047);
        *Pointer<uint16_t>(frame + 0x2e) = (*Pointer<uint16_t>(frame + 0x2e) & -2048) | ((y + mgWindowRect().height) & 2047);
        int vif1Packet = GetVif1Packet();
        sceVif1PkCnt(vif1Packet, 0);
        sceVif1PkOpenDirectCode(vif1Packet, 0);
        sceVif1PkOpenGifTag(vif1Packet, *Pointer<Quad>(0x1c752c0));
        sceVif1PkAddGsAD(vif1Packet, 64, *Pointer<uint64_t>(frame + 0x28));
        sceVif1PkCloseGifTag(vif1Packet);
        return sceVif1PkCloseDirectCode(vif1Packet);
    }
    DC_REPLACED(0x12d9a0);

    // MGSetWindowRect(CRect<i>): it calls GetVif1Packet, sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag,
    // sceVif1PkAddGsAD, sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode.
    DC_FUNCTION(0x12dae0, "MGSetWindowRect__F8CRect<i>", int, MGSetWindowRect2, (int a0))
    {
        Frame<0x50> frame;
        int n = frame + 0x30;
        *Pointer<Quad>(n) = *Pointer<Quad>(a0);
        *Pointer<Quad>(frame + 0x20) = *Pointer<Quad>(n);
        *Pointer<Quad>(0x1c75510) = *Pointer<Quad>(n);
        int x = mgWindowRect().x;
        *Pointer<uint16_t>(frame + 0x48) = (*Pointer<uint16_t>(frame + 0x48) & -2048) | ((x >> 1) & 2047);
        *Pointer<uint16_t>(frame + 0x4a) = (*Pointer<uint16_t>(frame + 0x4a) & -2048) | ((x + mgWindowRect().width) & 2047);
        int y = mgWindowRect().y;
        *Pointer<uint16_t>(frame + 0x4c) = (*Pointer<uint16_t>(frame + 0x4c) & -2048) | (y & 2047);
        *Pointer<uint16_t>(frame + 0x4e) = (*Pointer<uint16_t>(frame + 0x4e) & -2048) | ((y + mgWindowRect().height) & 2047);
        int vif1Packet = GetVif1Packet();
        sceVif1PkCnt(vif1Packet, 0);
        sceVif1PkOpenDirectCode(vif1Packet, 0);
        sceVif1PkOpenGifTag(vif1Packet, *Pointer<Quad>(0x1c752c0));
        sceVif1PkAddGsAD(vif1Packet, 64, *Pointer<uint64_t>(frame + 0x48));
        sceVif1PkCloseGifTag(vif1Packet);
        return sceVif1PkCloseDirectCode(vif1Packet);
    }
    DC_REPLACED(0x12dae0);

    // GetVif1Packet(): a leaf (no calls).
    DC_FUNCTION(0x12e280, "GetVif1Packet__Fv", int, GetVif1Packet, ())
    {
        return 0;
    }
    DC_REPLACED(0x12e280);

    // MGClipVertex(float *): it calls sceVu0ApplyMatrix.
    DC_FUNCTION(0x12ea40, "MGClipVertex__FPf", int, MGClipVertex, (int a0))
    {
        Frame<0x30> frame;
        int n = 0;
        sceVu0ApplyMatrix(frame + 0x20, 0x1c755f0, a0);
        int n2 = frame + 0x2c;
        if (0.0f == asFloat(Member(FVector, w, uint32_t(n2))))
            Member(FVector, w, uint32_t(n2)) = Float(1.0f).bits;
        Float f = 1.0f / asFloat(Member(FVector, w, uint32_t(n2)));
        Pointer<FVector>(frame + 0x20)->x = (asFloat(Pointer<FVector>(frame + 0x20)->x) * f).bits;
        int n3 = frame + 0x24;
        Member(FVector, y, uint32_t(n3)) = (asFloat(Member(FVector, y, uint32_t(n3))) * f).bits;
        Float w = asFloat(Member(FVector, w, uint32_t(n2)));
        if (w < asFloat(mgRenderInfo().nearDist))
            n = 32;
        if (w > asFloat(mgRenderInfo().farDist))
            n = n | 16;
        if (w <= 0.0f)
        {
            Float f2 = asFloat(*Pointer<uint32_t>(n3)) - asFloat(mgRenderInfo().screenCenterY);
            if (f2 > -112.0f)
                n = n | 8;
            if (f2 < 112.0f)
                n = n | 4;
            Float f3 = asFloat(Pointer<FVector>(frame + 0x20)->x) - asFloat(mgRenderInfo().screenCenterX);
            if (f3 > -320.0f)
                n = n | 2;
            if (f3 < 320.0f)
                return n | 1;
            return n;
        }
        Float f4 = asFloat(Member(FVector, y, uint32_t(n3))) - asFloat(mgRenderInfo().screenCenterY);
        if (f4 < -112.0f)
            n = n | 8;
        if (f4 > 112.0f)
            n = n | 4;
        Float f5 = asFloat(Pointer<FVector>(frame + 0x20)->x) - asFloat(mgRenderInfo().screenCenterX);
        if (f5 < -320.0f)
            n = n | 2;
        if (f5 <= 320.0f)
            return n;
        return n | 1;
    }
    DC_REPLACED(0x12ea40);

    // MGDraw(CFrame *): it calls sceVif1PkTerminate, sceVif1PkReserve.
    DC_FUNCTION(0x12ed80, "MGDraw__FP6CFrame", void, MGDraw, (Pointer<CFrame> a0))
    {
        if (!a0)
            return;
        sceVif1PkTerminate(*Pointer<uint32_t>(0x2a23c4));
        int n = callAt<int>(Pointer<CFrameVtbl>(a0->vtable)->drawVu1, int(a0.address), int(*Pointer<uint32_t>(*Pointer<uint32_t>(0x2a23c4))), int(0x1c75520));
        sceVif1PkReserve(*Pointer<uint32_t>(0x2a23c4), n);
    }
    DC_REPLACED(0x12ed80);

    // MGSetGsTEST(sceGsTest *): it calls GetVif1Packet, sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag,
    // sceVif1PkAddGsAD, sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode.
    DC_FUNCTION(0x12edf0, "MGSetGsTEST__FP9sceGsTest", int, MGSetGsTEST, (Pointer<GsTestReg> a0))
    {
        int vif1Packet = GetVif1Packet();
        sceVif1PkCnt(vif1Packet, 0);
        sceVif1PkOpenDirectCode(vif1Packet, 0);
        sceVif1PkOpenGifTag(vif1Packet, *Pointer<Quad>(0x1c752c0));
        if (a0)
            sceVif1PkAddGsAD(vif1Packet, 71, a0->value);
        else
            sceVif1PkAddGsAD(vif1Packet, 71, *Pointer<uint64_t>(0x2a23d8));
        sceVif1PkCloseGifTag(vif1Packet);
        return sceVif1PkCloseDirectCode(vif1Packet);
    }
    DC_REPLACED(0x12edf0);

    // MGSetGsZBUF(sceGsZbuf *): it calls GetVif1Packet, sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag,
    // sceVif1PkAddGsAD, sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode.
    DC_FUNCTION(0x12eec0, "MGSetGsZBUF__FP9sceGsZbuf", int, MGSetGsZBUF, (Pointer<GsZbufReg> a0))
    {
        int vif1Packet = GetVif1Packet();
        sceVif1PkCnt(vif1Packet, 0);
        sceVif1PkOpenDirectCode(vif1Packet, 0);
        sceVif1PkOpenGifTag(vif1Packet, *Pointer<Quad>(0x1c752c0));
        if (a0)
            sceVif1PkAddGsAD(vif1Packet, 78, a0->value);
        else
            sceVif1PkAddGsAD(vif1Packet, 78, *Pointer<uint64_t>(0x2a23e0));
        sceVif1PkCloseGifTag(vif1Packet);
        return sceVif1PkCloseDirectCode(vif1Packet);
    }
    DC_REPLACED(0x12eec0);

    // MGSetGsALPHA(sceGsAlpha *): it calls GetVif1Packet, sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag,
    // sceVif1PkAddGsAD, sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode.
    DC_FUNCTION(0x12ef90, "MGSetGsALPHA__FP10sceGsAlpha", int, MGSetGsALPHA, (Pointer<GsAlphaReg> a0))
    {
        int vif1Packet = GetVif1Packet();
        sceVif1PkCnt(vif1Packet, 0);
        sceVif1PkOpenDirectCode(vif1Packet, 0);
        sceVif1PkOpenGifTag(vif1Packet, *Pointer<Quad>(0x1c752c0));
        if (a0)
            sceVif1PkAddGsAD(vif1Packet, 66, a0->value);
        else
            sceVif1PkAddGsAD(vif1Packet, 66, *Pointer<uint64_t>(0x2a23e8));
        sceVif1PkCloseGifTag(vif1Packet);
        return sceVif1PkCloseDirectCode(vif1Packet);
    }
    DC_REPLACED(0x12ef90);

    // MGSetGsTEXA(sceGsTexa *): it calls GetVif1Packet, sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag,
    // sceVif1PkAddGsAD, sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode.
    DC_FUNCTION(0x12f060, "MGSetGsTEXA__FP9sceGsTexa", int, MGSetGsTEXA, (Pointer<GsTexaReg> a0))
    {
        int vif1Packet = GetVif1Packet();
        sceVif1PkCnt(vif1Packet, 0);
        sceVif1PkOpenDirectCode(vif1Packet, 0);
        sceVif1PkOpenGifTag(vif1Packet, *Pointer<Quad>(0x1c752c0));
        if (a0)
            sceVif1PkAddGsAD(vif1Packet, 59, a0->value);
        else
            sceVif1PkAddGsAD(vif1Packet, 59, *Pointer<uint64_t>(0x2a23f0));
        sceVif1PkCloseGifTag(vif1Packet);
        return sceVif1PkCloseDirectCode(vif1Packet);
    }
    DC_REPLACED(0x12f060);

    // MGGetFBuffTex(sceGsTex0 *): a leaf (no calls).
    DC_FUNCTION(0x12f130, "MGGetFBuffTex__FP9sceGsTex0", void, MGGetFBuffTex, (Pointer<GsTex0Reg> a0))
    {
        int n;
        if (*Pointer<uint32_t>(0x2a23b0))
            n = 0x1c75420;
        else
            n = 0x1c75330;
        a0->value = (uint64_t(*Pointer<uint8_t>(n + 3) & 63) << 20) | ((uint64_t(*Pointer<uint8_t>(n + 2) & 63) << 14) | uint64_t((*Pointer<uint16_t>(n) & 511) << 5)) | 0x228000000;
    }
    DC_REPLACED(0x12f130);

    // MGGetFBuffBackTex(sceGsTex0 *): a leaf (no calls).
    DC_FUNCTION(0x12f1a0, "MGGetFBuffBackTex__FP9sceGsTex0", void, MGGetFBuffBackTex, (Pointer<GsTex0Reg> a0))
    {
        int n;
        if (*Pointer<uint32_t>(0x2a23b0))
            n = 0x1c75330;
        else
            n = 0x1c75420;
        a0->value = (uint64_t(*Pointer<uint8_t>(n + 3) & 63) << 20) | ((uint64_t(*Pointer<uint8_t>(n + 2) & 63) << 14) | uint64_t((*Pointer<uint16_t>(n) & 511) << 5)) | 0x228000000;
    }
    DC_REPLACED(0x12f1a0);

    // MGMoveImage(sceGsTex0 *, const CRect<i> &, sceGsTex0 *, int, int, int): it calls sceVif1PkCnt,
    // sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag, sceVif1PkAddGsAD, sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode.
    DC_FUNCTION(0x12f210, "MGMoveImage__FP9sceGsTex0RC8CRect<i>P9sceGsTex0iii", int, MGMoveImage, (Pointer<GsTex0Reg> a0, Pointer<IntRect> a1, Pointer<GsTex0Reg> a2, int a3, int a4, int a5))
    {
        int n = *Pointer<uint32_t>(0x2a23c4);
        sceVif1PkCnt(n, 0);
        sceVif1PkOpenDirectCode(n, 0);
        sceVif1PkOpenGifTag(n, *Pointer<Quad>(0x1c752c0));
        uint64_t n2 = (uint64_t(uint16_t(a2->value) & 16383) << 32) | ((((uint64_t(*Pointer<uint16_t>(a0.address + 2)) << 54) >> 58) << 24) | (uint64_t(uint16_t(a0->value) & 16383) | (((a0->value << 44) >> 58) << 16)));
        sceVif1PkAddGsAD(n, 80, (((uint64_t(*Pointer<uint16_t>(a2.address + 2)) << 54) >> 58) << 56) | ((((a2->value << 44) >> 58) << 48) | n2));
        sceVif1PkAddGsAD(n, 81, (uint64_t(a5) << 59) | ((uint64_t(a4) << 48) | ((uint64_t(a3) << 32) | (uint64_t(int(a1->x)) | (uint64_t(int(a1->y)) << 16)))));
        sceVif1PkAddGsAD(n, 82, uint64_t(int(a1->w)) | (uint64_t(int(a1->h)) << 32));
        sceVif1PkAddGsAD(n, 83, 2);
        sceVif1PkCloseGifTag(n);
        sceVif1PkCloseDirectCode(n);
        sceVif1PkCnt(n, 0);
        sceVif1PkOpenDirectCode(n, 0);
        sceVif1PkOpenGifTag(n, *Pointer<Quad>(0x1c752c0));
        sceVif1PkAddGsAD(n, 63, 0);
        sceVif1PkCloseGifTag(n);
        return sceVif1PkCloseDirectCode(n);
    }
    DC_REPLACED(0x12f210);

    // MGStretchMoveImage(sceGsTex0 *, const CRect<i> &, sceGsTex0 *, const CRect<i> &): it calls GetVif1Packet,
    // MGGetFBuffTex, sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag, sceVif1PkAddGsAD,
    // sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode.
    DC_FUNCTION(0x12f430, "MGStretchMoveImage__FP9sceGsTex0RC8CRect<i>P9sceGsTex0RC8CRect<i>", int, MGStretchMoveImage, (Pointer<GsTex0Reg> a0, Pointer<IntRect> a1, Pointer<GsTex0Reg> a2, Pointer<IntRect> a3))
    {
        Frame<0x90> frame;
        int vif1Packet = GetVif1Packet();
        MGGetFBuffTex(frame + 0x60);
        sceVif1PkCnt(vif1Packet, 0);
        sceVif1PkOpenDirectCode(vif1Packet, 0);
        sceVif1PkOpenGifTag(vif1Packet, *Pointer<Quad>(0x1c752c0));
        *Pointer<uint64_t>(frame + 0x68) = *Pointer<uint64_t>(0x2a23d8);
        Pointer<GsTestFields>(frame + 0x68)->alphaTest &= -2;
        Member(GsTestFields, alphaFail, frame + 0x69) &= -65;
        int n = frame + 0x6a;
        Member(GsTestFields, depthTest, uint32_t(n)) = (Member(GsTestFields, depthTest, uint32_t(n)) & -2) | 1;
        Member(GsTestFields, depthTest, uint32_t(n)) = (Member(GsTestFields, depthTest, uint32_t(n)) & -7) | 2;
        *Pointer<uint64_t>(frame + 0x70) = *Pointer<uint64_t>(0x2a23f0);
        Member(GsTexaFields, mode, frame + 0x71) = (Member(GsTexaFields, mode, frame + 0x71) & -129) | 128;
        Pointer<GsTexaFields>(frame + 0x70)->alpha0 = 128;
        *Pointer<uint64_t>(frame + 0x78) = *Pointer<uint64_t>(0x2a23d0);
        Pointer<GsTex1Fields>(frame + 0x78)->filter = (Pointer<GsTex1Fields>(frame + 0x78)->filter & -449) | 64;
        *Pointer<uint64_t>(frame + 0x80) = *Pointer<uint64_t>(0x2a23e8);
        Pointer<GsAlphaFields>(frame + 0x80)->blend = (Pointer<GsAlphaFields>(frame + 0x80)->blend & -4) | 2;
        Pointer<GsAlphaFields>(frame + 0x80)->blend = (Pointer<GsAlphaFields>(frame + 0x80)->blend & -13) | 8;
        Pointer<GsAlphaFields>(frame + 0x80)->blend = (Pointer<GsAlphaFields>(frame + 0x80)->blend & -49) | 32;
        Pointer<GsAlphaFields>(frame + 0x80)->blend &= -193;
        *Pointer<uint64_t>(frame + 0x88) = *Pointer<uint64_t>(0x2a23e0);
        Member(GsZbufFields, mask, frame + 0x8c) = (Member(GsZbufFields, mask, frame + 0x8c) & -2) | 1;
        sceVif1PkAddGsAD(*Pointer<uint32_t>(0x2a23c4), 63, 0);
        sceVif1PkAddGsAD(vif1Packet, 71, *Pointer<uint64_t>(frame + 0x68));
        sceVif1PkAddGsAD(vif1Packet, 6, a0->value);
        sceVif1PkAddGsAD(vif1Packet, 20, *Pointer<uint64_t>(frame + 0x78));
        sceVif1PkAddGsAD(vif1Packet, 59, *Pointer<uint64_t>(frame + 0x70));
        sceVif1PkAddGsAD(vif1Packet, 66, *Pointer<uint64_t>(frame + 0x80));
        sceVif1PkAddGsAD(vif1Packet, 78, *Pointer<uint64_t>(frame + 0x88));
        if (!*Pointer<uint8_t>(0x2a2450))
        {
            *Pointer<uint32_t>(0x2a244c) = -10;
            *Pointer<uint8_t>(0x2a2450) = 1;
        }
        if (!*Pointer<uint8_t>(0x2a2458))
        {
            *Pointer<uint32_t>(0x2a2454) = -8;
            *Pointer<uint8_t>(0x2a2458) = 1;
        }
        int n2;
        if (*Pointer<uint32_t>(0x2a23c8))
            n2 = *Pointer<uint32_t>(0x2a244c);
        else
            n2 = *Pointer<uint32_t>(0x2a244c) + 16;
        if (*Pointer<uint32_t>(0x2a2404))
            n2 = 0;
        sceVif1PkAddGsAD(vif1Packet, 76, (((uint64_t(*Pointer<uint16_t>(a2.address + 2)) << 54) >> 58) << 24) | (uint64_t((uint16_t(a2->value) & 16383) >> 5) | (((a2->value << 44) >> 58) << 16)));
        sceVif1PkAddGsAD(vif1Packet, 0, 342);
        sceVif1PkAddGsAD(vif1Packet, 1, 0x80808080);
        sceVif1PkAddGsAD(vif1Packet, 3, uint64_t(int(a1->x)) | (uint64_t(int(a1->y)) << 16));
        sceVif1PkAddGsAD(vif1Packet, 4, uint64_t(int(a3->x + 27648 + *Pointer<uint32_t>(0x2a2454))) | (uint64_t(int(a3->y + 30976 + n2)) << 16));
        sceVif1PkAddGsAD(vif1Packet, 3, uint64_t(int(a1->x + a1->w)) | (uint64_t(int(a1->y + a1->h)) << 16));
        sceVif1PkAddGsAD(vif1Packet, 4, uint64_t(int(*Pointer<uint32_t>(0x2a2454) + (a3->x + 27648 + a3->w))) | (uint64_t(int(n2 + (a3->y + a3->h + 30976))) << 16));
        sceVif1PkAddGsAD(*Pointer<uint32_t>(0x2a23c4), 63, 0);
        sceVif1PkAddGsAD(vif1Packet, 76, (((uint64_t(*Pointer<uint16_t>(frame + 0x62)) << 54) >> 58) << 24) | (uint64_t((*Pointer<uint16_t>(frame + 0x60) & 16383) >> 5) | (((*Pointer<uint64_t>(frame + 0x60) << 44) >> 58) << 16)));
        sceVif1PkAddGsAD(vif1Packet, 71, *Pointer<uint64_t>(0x2a23d8));
        sceVif1PkAddGsAD(vif1Packet, 71, *Pointer<uint64_t>(0x2a23d8));
        sceVif1PkAddGsAD(vif1Packet, 66, *Pointer<uint64_t>(0x2a23e8));
        sceVif1PkAddGsAD(vif1Packet, 78, *Pointer<uint64_t>(0x2a23e0));
        sceVif1PkCloseGifTag(vif1Packet);
        return sceVif1PkCloseDirectCode(vif1Packet);
    }
    DC_REPLACED(0x12f430);
}
