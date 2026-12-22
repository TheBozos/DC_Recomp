// Event checks: the dungeon's event data, the town editor's time windows; MGSetAmbient (the scene's ambient light).
#include "dc/decomp/ps2float.h"
#include "dc/decomp/functions.h"
#include "dc/decomp/globals.h"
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
        if (!*Pointer<uint32_t>(self))
            return 0;
        if (!*Pointer<uint32_t>(self + 56))
            return 0;
        if (!*Pointer<uint32_t>(self + 52))
            return 0;
        return 1;
    }

    // int EdCheckTime(float now, float from, float to): the town clock against an event's hours (a window that may wrap past
    // midnight), 1 or 0 (v0 cleared whole) by the original's compares, each in the PS2's order. FCR31.C as the last leaves it.
    DC_FUNCTION(0x187dd0, "EdCheckTime__Ffff", int, EdCheckTime, (Float now, Float from, Float to))
    {
        bool c = true;
        if (from > to && from > now && to <= now)
            c = false;
        else if (from < to && (from > now || to <= now))
            c = false;
        if (c)
            return 1;
        return 0;
    }

    // void MGSetAmbient(float *color): the scene's ambient colour (0x01C756B0), as sceVu0CopyVector.
    DC_FUNCTION(0x12dd00, "MGSetAmbient__FPf", void, MGSetAmbient, (int color2))
    {
        sceVu0CopyVector(0x1c756b0, color2);
    }

    // void MGSetPLight(float light[4][4], float color[4][4]): the parallel lights' directions (0x01C75630) and colours
    // (0x01C75670), as sceVu0CopyMatrix; the colour rows' w and the fourth colour cleared.
    DC_FUNCTION(0x12dc20, "MGSetPLight__FPA4_fPA4_f", void, MGSetPLight, (int light2, int color2))
    {
        sceVu0CopyMatrix(0x1c75630, light2);
        sceVu0CopyMatrix(0x1c75670, color2);
        *Pointer<uint32_t>(0x1c7567c) = 0;
        *Pointer<uint32_t>(0x1c7568c) = 0;
        *Pointer<uint32_t>(0x1c7569c) = 0;
        *Pointer<uint32_t>(0x1c756ac) = 0;
        *Pointer<uint32_t>(0x1c75660) = 0;
        *Pointer<uint32_t>(0x1c75664) = 0;
        *Pointer<uint32_t>(0x1c75668) = 0;
        *Pointer<uint32_t>(0x1c7566c) = 0;
    }

    // void CHitPointMark::Step(): while shown (+ 0x18), blink (+ 0x14 toggled every fourth frame) and count down
    // (+ 0x10), hidden at zero.
    DC_FUNCTION(0x1b3710, "Step__13CHitPointMarkFv", void, CHitPointMark_Step, (Address self))
    {
        int &shown = *Pointer<int>(self.address + 0x18), &blink = *Pointer<int>(self.address + 0x14);
        int &timer = *Pointer<int>(self.address + 0x10);
        if (!shown)
            return;
        if (timer % 4 == 0)
            blink ^= 1;
        if (timer == 0)
            shown = 0;
        else
            --timer;
    }

    // void MGGetAmbient(float *color): the scene's ambient colour copied out (sceVu0CopyVector).
    DC_FUNCTION(0x12dd30, "MGGetAmbient__FPf", void, MGGetAmbient, (int color2))
    {
        sceVu0CopyVector(color2, 0x1c756b0);
    }

    // void MGGetPLight(float light[4][4], float color[4][4]): the parallel lights' directions and colours copied out
    // (sceVu0CopyMatrix each); s0 the colours' destination.
    DC_FUNCTION(0x12dcb0, "MGGetPLight__FPA4_fPA4_f", void, MGGetPLight, (int light2, int color2))
    {
        sceVu0CopyMatrix(light2, 0x1c75630);
        sceVu0CopyMatrix(color2, 0x1c75670);
    }

    namespace
    {
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
    }

    // int CheckEventPoint(ED_EVENT_POINT *point, float now): whether a town event point is live: set (+ 0x00), of a
    // kind > 0 (+ 0x10), its map flag (+ 0x08, when > 0) not yet set, its character (+ 0x18) present (+ 0xB0 bit 0),
    // the hour inside its window (+ 0x40, + 0x44, EdCheckTime); a kind-2 point also wants the dungeon reached far
    // enough: the map's dungeon (the map number folded to 0..4) floor count (GetDngStatus + 0x42BF + map) + 1 at
    // least the point's (+ 0x24, when > 0). 1, or v0 cleared whole. s1 the point, s0 the dungeon, f20 now.
    DC_FUNCTION(0x183a60, "CheckEventPoint__FP14ED_EVENT_POINTf", int, CheckEventPoint, (int point2, Float now))
    {
        World &w = world();
        if (point2 && *Pointer<uint32_t>(point2) && int(*Pointer<uint32_t>(point2 + 16)) > 0)
        {
            int n = *Pointer<uint32_t>(point2 + 8);
            if (n <= 0 || !EdGetMapFlag(n))
            {
                int n2 = *Pointer<uint32_t>(point2 + 24);
                if ((!n2 || *Pointer<int16_t>(n2 + 176) & 1) && EdCheckTime(now, asFloat(*Pointer<uint32_t>(point2 + 64)), asFloat(*Pointer<uint32_t>(point2 + 68))))
                {
                    if (*Pointer<uint32_t>(point2 + 16) == 2)
                    {
                        int mapNo = w.mapNo;
                        if (mapNo == 11)
                            mapNo = 1;
                        if (mapNo == 13)
                            mapNo = 1;
                        if (mapNo == 33)
                            mapNo = 1;
                        if (mapNo == 19)
                            mapNo = 2;
                        if (mapNo == 42)
                            mapNo = 3;
                        if (mapNo == 23)
                            mapNo = 4;
                        if (mapNo == 38)
                            mapNo = 5;
                        if (mapNo == 40)
                            mapNo = 5;
                        if (mapNo < 5)
                        {
                            Pointer<CDngStatusData> dngStatusData(mapNo + CSaveData_GetDngStatus(w.saveDataPtr));
                            int n3 = *Pointer<uint32_t>(point2 + 36);
                            if (n3 > 0 && dngStatusData->deepestFloors[0] + 1 < n3)
                                return 0;
                        }
                    }
                    return 1;
                }
            }
        }
        return 0;
    }

    // CDungeonMap::initalize(): it calls CDungeonParts::initalize.
    DC_FUNCTION(0x1cc490, "initalize__11CDungeonMapFv", void, CDungeonMap_initalize, (Pointer<DngMap> self))
    {
        for (int i = 0; turn(i < 6); i++)
            self->bgModels[i] = 0;
        for (int i = 0; turn(i < 3); i++)
            self->dummyModels[i] = 0;
        self->treasureBoxTop0 = 0;
        self->treasureBoxModel0 = 0;
        self->treasureBoxCollision = 0;
        self->treasureBoxTop1 = 0;
        self->treasureBoxModel1 = 0;
        self->treasureBoxCollision1 = 0;
        self->nearWaterModel = 0;
        for (int i = 0; turn(i < 24); i++)
            self->treasureBoxes[i].used = 0;
        for (int i = 0; turn(i < self->atlaBallCount); i++)
            self->atlaBalls[i].active = 0;
        self->bgModelCount = 0;
        self->dummyModelCount = 0;
        self->dummyCount = 0;
        for (int i = 0; turn(i < 72); i++)
            CDungeonParts_initalize(AddressOf(self, parts[i]));
        for (int i = 0; turn(i < 400); i++)
        {
            self->cells[i].part = -1;
            self->cells[i].word08 = -1.0f;
            self->cellMarks[i] = 0;
            self->cells[i].word0C = 0;
        }
        for (int i = 0; turn(i < 16); i++)
            self->roomsSeen[i] = 0;
        for (int i = 0; turn(i < 4); i++)
        {
            callAt<void>(self->npcs[i].chara.vtable->initialize, int(AddressOf(self, npcs[i]).address));
            self->npcs[i].setUp = 0;
            self->npcs[i].drawCount = 0;
        }
        for (int i = 0; turn(i < 48); i++)
        {
            self->events[i].kind = -1;
            self->events[i].word2C = 0;
        }
        for (int i = 0; turn(i < 24); i++)
        {
            self->treasureBoxes[i].used = 0;
            self->treasureBoxes[i].angle = 0.0f;
            self->treasureBoxes[i].itemTrap = 0;
        }
        self->treasureBoxCount = 0;
        for (int i = 0; turn(i < 8); i++)
            self->atlaBalls[i].active = 0;
        self->atlaBallCount = 0;
        int i = 0;
        for (;;)
        {
            if (i >= 4)
            {
                self->viewLevel = 4.0f;
                return;
            }
            loopTurned();
            self->roomLinks[i].boxSet = 0;
            i++;
        }
    }

    // CDungeonEventData::Set(CDungeonEvent *): it calls printf.
    DC_FUNCTION(0x1cc820, "Set__17CDungeonEventDataFP13CDungeonEvent", void, CDungeonEventData_Set, (Pointer<CDungeonEventData> self, Pointer<CDungeonEvent> a1))
    {
        if (!a1)
        {
            printf(int(0x29bf90 /* "******** event NULL !!\n" */), int(a1.address));
            do
            {
            } while (turn(true));
        }
        self->event = a1;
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
        int partsId;
        if (Pointer<CDungeonEvent>(a1 * 64 + self)->used)
            partsId = Pointer<CDungeonEvent>(a1 * 64 + self)->partsId;
        else
            partsId = -1;
        if (a2 == partsId)
            return self + a1 * 64;
        return 0;
    }

    // CDungeonEventMan::SearchSlot(): a leaf (no calls).
    DC_FUNCTION(0x1cc940, "SearchSlot__16CDungeonEventManFv", int, CDungeonEventMan_SearchSlot, (int self))
    {
        for (int i = 0; turn(i < 64); i++)
        {
            if (!Pointer<CDungeonEvent>(i * 64 + self)->used)
                return i * 64 + self;
        }
        return 0;
    }

    // CDungeonEventMan::SearchDataSwitch(int, int): it calls CDungeonEventData::Start, CDungeonEventData::Stop.
    DC_FUNCTION(0x1cc990, "SearchDataSwitch__16CDungeonEventManFii", void, CDungeonEventMan_SearchDataSwitch, (int self, int a1, int a2))
    {
        int used;
        for (int i = 0; turn(i < 96); i++)
        {
            Pointer<CDungeonEvent> event2 = Pointer<CDungeonEventData>(i * 64 + self + 4096)->event;
            if (event2)
                used = Member(CDungeonEventData, used, uint32_t(i * 64 + self + 4152));
            else
                used = 0;
            if (used && a1 == event2->word20)
            {
                if (a2)
                    CDungeonEventData_Start(self + i * 64 + 4096);
                if (!a2)
                    CDungeonEventData_Stop(self + i * 64 + 4096);
            }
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
        int frames = a0->frames[0].address;
        if (!frames)
            return 0;
        sceVu0CopyVector(frame + 0x40, int(AddressOf(a0, position).address));
        CFrame_SetPosition(frames, frame + 0x40);
        *Pointer<uint32_t>(a1 + 12) = 0x3f800000;
        CFrame_GetWorldPosition(frames, a1, a1);
        CFrame_GetRotation(frames, frame + 0x50);
        a2->x = 0.0f;
        a2->y = asFloat(*Pointer<uint32_t>(frame + 0x54)) + a2->y;
        a2->z = 0.0f;
        Float y4 = a2->y;
        if (y4 > 3.141592f)
            a2->y = y4 - 6.283184f;
        Float y5 = a2->y;
        if (y5 < -3.141592f)
            a2->y = y5 + 6.283184f;
        return 1;
    }

    // GetNewEventPoint(ED_EVENT_POINT *, int): a leaf (no calls).
    DC_FUNCTION(0x183a10, "GetNewEventPoint__FP14ED_EVENT_POINTi", int, GetNewEventPoint, (int a0, int a1))
    {
        for (int i = 1; turn(i < a1); i++)
        {
            if (!Pointer<EdEventPoint>(i * 144 + a0)->kind)
                return i * 144 + a0;
        }
        return 0;
    }

    // GetNewEventPoint(CMapParts *, EPARTS_FUNC_DATA *, ED_EVENT_POINT *, int): it calls GetNewEventPoint, printf,
    // sceVu0CopyVector, ConvertTime, CFrame::SearchFrame.
    DC_FUNCTION(0x183c40, "GetNewEventPoint__FP9CMapPartsP16EPARTS_FUNC_DATAP14ED_EVENT_POINTi", int, GetNewEventPoint2, (Pointer<CMapParts> a0, Pointer<EditPartFunction> a1, int a2, int a3))
    {
        Pointer<EdEventPoint> newEventPoint(GetNewEventPoint(a2, a3));
        if (!newEventPoint)
        {
            printf(int(0x29b040 /* "event over!!\n" */), a3);
            return 0;
        }
        newEventPoint->used = 1;
        if (a0->partsNo >= 0)
        {
            newEventPoint->object = 0;
            newEventPoint->partsNo = a0->partsNo;
        }
        else
        {
            newEventPoint->object = a0.address;
            newEventPoint->partsNo = -1;
        }
        sceVu0CopyVector(int(AddressOf(newEventPoint, point).address), int(AddressOf(a1, point).address));
        sceVu0CopyVector(int(AddressOf(newEventPoint, turn).address), int(AddressOf(a1, dir).address));
        newEventPoint->hourFrom = ConvertTime(a1->hourFrom);
        newEventPoint->hourTo = ConvertTime(a1->hourTo);
        newEventPoint->mapFlag = a1->mapFlag;
        int frames = a0->frames[0].address;
        newEventPoint->frame = 0;
        if (frames)
            newEventPoint->frame = CFrame_SearchFrame(frames, AddressOf(a1, frameName));
        return newEventPoint.address;
    }

    // EdInitEventPoint(CMapParts *, short *, EPARTS_FUNC_DATA *, int, ED_EVENT_POINT *, int): it calls
    // sceVu0CopyVector, fptosi, ConvertTime, sceVu0UnitMatrix, sceVu0RotMatrixY, sceVu0ApplyMatrix, sceVu0AddVector,
    // GetNewEventPoint.
    DC_FUNCTION(0x183d50, "EdInitEventPoint__FP9CMapPartsPsP16EPARTS_FUNC_DATAiP14ED_EVENT_POINTi", int, EdInitEventPoint, (Pointer<CMapParts> a0, int a1, Pointer<EditPartFunction> a2, int a3, Pointer<EdEventPoint> a4, int a5))
    {
        Frame<0x130> frame;
        for (int i = 0; turn(i < 8 && a1); i++)
        {
            int n = int16_t(*Pointer<uint16_t>(a1 + i * 2));
            if (n > 0 && a4[n].kind == 1)
            {
                a4[n].used = 1;
                if (a0->partsNo >= 0)
                {
                    a4[n].object = 0;
                    a4[n].partsNo = a0->partsNo;
                }
                else
                {
                    a4[n].object = a0.address;
                    a4[n].partsNo = -1;
                }
                uint32_t n2 = 0;
                Pointer<EditPartFunction> editPartFunction = a2;
                int i2 = 0;
                while (turn(i2 < a3))
                {
                    int kind = editPartFunction->kind;
                    if ((kind == 16 || kind == 11 || kind == 10 || kind == 2) && editPartFunction->id == a4[n].target)
                    {
                        if (kind == 2)
                        {
                            sceVu0CopyVector(a4.address + n * 144 + 80, int(AddressOf(editPartFunction, point).address));
                            sceVu0CopyVector(a4.address + n * 144 + 112, int(AddressOf(editPartFunction, dir).address));
                            a4[n].size.z = 10.0f;
                            a4[n].size.y = 10.0f;
                            a4[n].size.x = 10.0f;
                            a4[n].value24 = fptosi(editPartFunction->params.x);
                            a4[n].hourFrom = ConvertTime(editPartFunction->hourFrom);
                            a4[n].hourTo = ConvertTime(editPartFunction->hourTo);
                            a4[n].mapFlag = editPartFunction->mapFlag;
                            if (!n2)
                            {
                                *Pointer<Quad>(frame + 0xe0) = *Pointer<Quad>(0x269930);
                                sceVu0UnitMatrix(frame + 0xf0);
                                sceVu0RotMatrixY(frame + 0xf0, frame + 0xf0, a4[n].turn.y);
                                sceVu0ApplyMatrix(frame + 0xe0, frame + 0xf0, frame + 0xe0);
                                sceVu0AddVector(a4.address + n * 144 + 128, frame + 0xe0, a4.address + n * 144 + 80);
                            }
                        }
                        if (editPartFunction->kind == 16)
                        {
                            sceVu0CopyVector(a4.address + n * 144 + 128, int(AddressOf(editPartFunction, point).address));
                            n2 = 1;
                        }
                        if (editPartFunction->kind == 10)
                            a4[n].side = 1;
                        if (editPartFunction->kind == 11)
                            a4[n].side = -1;
                        int kind2 = editPartFunction->kind;
                        if (kind2 == 10 || kind2 == 11)
                            a4[n].value20 = fptosi(editPartFunction->params.x);
                    }
                    i2++;
                    editPartFunction = Pointer<EditPartFunction>(editPartFunction.address + 192);
                }
            }
        }
        uint32_t n = 0;
        Pointer<EditPartFunction> editPartFunction = a2;
        int i = 0;
        while (turn(i < a3))
        {
            Pointer<EdEventPoint> newEventPoint2(nullptr);
            int kind = editPartFunction->kind;
            if (kind == 20)
            {
                newEventPoint2 = Pointer<EdEventPoint>(GetNewEventPoint2(a0, editPartFunction, a4, a5));
                if (newEventPoint2)
                {
                    newEventPoint2->kind = 5;
                    newEventPoint2->size.z = 6.0f;
                    newEventPoint2->size.y = 6.0f;
                    newEventPoint2->size.x = 6.0f;
                    newEventPoint2->size.w = editPartFunction->params.x;
                    newEventPoint2->value20 = fptosi(editPartFunction->params.y);
                    for (int i2 = 0; turn(i2 < a3); i2++)
                    {
                        if (a2[i2].kind == 19 && a2[i2].id == editPartFunction->id)
                        {
                            sceVu0CopyVector(int(AddressOf(newEventPoint2, gap080[0]).address), a2.address + i2 * 192 + 64);
                            newEventPoint2->side = fptosi(a2[i2].params.y);
                            break;
                        }
                    }
                }
            }
            else if (kind != 19)
            {
                if (kind != 18)
                {
                    if (kind == 17)
                    {
                        newEventPoint2 = Pointer<EdEventPoint>(GetNewEventPoint2(a0, editPartFunction, a4, a5));
                        if (newEventPoint2)
                        {
                            newEventPoint2->kind = 2;
                            newEventPoint2->size.z = 15.0f;
                            newEventPoint2->size.y = 15.0f;
                            newEventPoint2->size.x = 15.0f;
                            newEventPoint2->side = fptosi(editPartFunction->params.x);
                            newEventPoint2->value20 = fptosi(editPartFunction->params.y);
                            newEventPoint2->value24 = fptosi(editPartFunction->params.z);
                            newEventPoint2->param3 = fptosi(editPartFunction->params.w);
                        }
                    }
                }
                else if (fptosi(editPartFunction->params.x) > 0)
                {
                    newEventPoint2 = Pointer<EdEventPoint>(GetNewEventPoint2(a0, editPartFunction, a4, a5));
                    if (newEventPoint2)
                    {
                        newEventPoint2->kind = 3;
                        sceVu0CopyVector(int(AddressOf(newEventPoint2, size).address), int(AddressOf(editPartFunction, low).address));
                        newEventPoint2->side = fptosi(editPartFunction->params.x);
                        newEventPoint2->value20 = fptosi(editPartFunction->params.y);
                    }
                }
            }
            else
            {
                newEventPoint2 = Pointer<EdEventPoint>(GetNewEventPoint2(a0, editPartFunction, a4, a5));
                if (newEventPoint2)
                {
                    newEventPoint2->kind = 4;
                    newEventPoint2->size.z = 6.0f;
                    newEventPoint2->size.y = 6.0f;
                    newEventPoint2->size.x = 6.0f;
                    newEventPoint2->size.w = editPartFunction->params.x;
                    newEventPoint2->side = fptosi(editPartFunction->params.y);
                    for (int i2 = 0; turn(i2 < a3); i2++)
                    {
                        if (a2[i2].kind == 20 && a2[i2].id == editPartFunction->id)
                        {
                            sceVu0CopyVector(int(AddressOf(newEventPoint2, gap080[0]).address), a2.address + i2 * 192 + 64);
                            newEventPoint2->value20 = fptosi(a2[i2].params.y);
                            break;
                        }
                    }
                }
            }
            if (newEventPoint2)
                n++;
            i++;
            editPartFunction = Pointer<EditPartFunction>(editPartFunction.address + 192);
        }
        return n;
    }

    // EdSetVillagerNextPos(CNPCharacter *, VILLAGER_INFO *, CEditGround *): it calls CNPCharacter::CheckSeq,
    // sceVu0SubVector, DistVector, CEditGround::GetParts, sceVu0AddVector, sceVu0InnerProduct, fptosi,
    // CEditGround::GetPartsBox and others.
    DC_FUNCTION(0x187710, "EdSetVillagerNextPos__FP12CNPCharacterP13VILLAGER_INFOP11CEditGround", void, EdSetVillagerNextPos, (Pointer<CNPCharacter> a0, int a1, int a2))
    {
        Frame<0x310> frame;
        Pointer<EdSetVillagerNextPosFrame> edSetVillagerNextPosFrame(frame + 0x0);
        Pointer<ArgSpills> argSpills(frame + 0xd8);
        Pointer<FVector> vector(frame + 0xf0);
        Pointer<FVector> vector2(frame + 0x2d0);
        Pointer<BoxCorners> boxCorners(frame + 0x2e0);
        argSpills->r5 = a1;
        if (CNPCharacter_CheckSeq(a0))
            return;
        int i = 0x2699f0;
        int i2 = frame + 0x270;
        int i3 = 4;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            i += 16;
            i3--;
            *Pointer<Quad>(i2) = quad;
            i2 += 16;
        } while (turn(i3 > 0));
        callAt<void>(a0->vtable->getPositionPtr, int(a0.address), int(vector.address), a2);
        callAt<void>(a0->vtable->getRotationPtr, int(a0.address), int(frame + 0xe0));
        int i4 = 0;
        for (int i5 = 0; turn(i5 < 10); i5++)
        {
            if (a0.address != (EdVillager + i5).address)
            {
                int n = EdVillager[i5].on != 0;
                if (n)
                    n = EdVillager[i5].homeReady != 0;
                if (n & 255 && EdVillager[i5].talkVariants)
                {
                    int n2 = i4 << 4;
                    int n3 = n2 + edSetVillagerNextPosFrame.address + 256;
                    callAt<void>(EdVillager[i5].vtable->getPositionPtr, int((EdVillager + i5).address), n3);
                    int n4 = n2 + edSetVillagerNextPosFrame.address + 416;
                    sceVu0SubVector(n4, n3, vector.address);
                    Float distVector = DistVector(n4);
                    edSetVillagerNextPosFrame->distances[i4] = distVector;
                    if (distVector <= 210.0f)
                        i4++;
                }
            }
        }
        int n = 0;
        Float y4 = edSetVillagerNextPosFrame->rotation.y;
        if (y4 >= 0.785398f && y4 < 2.356194f)
            n = 1;
        if (y4 >= 2.356194f || y4 < -2.356194f)
            n = 2;
        if (y4 >= -2.356194f && y4 < -0.785398f)
            n = 3;
        edSetVillagerNextPosFrame->weights[0] = 40;
        edSetVillagerNextPosFrame->weights[1] = 20;
        edSetVillagerNextPosFrame->weights[2] = 5;
        edSetVillagerNextPosFrame->weights[3] = 20;
        edSetVillagerNextPosFrame->weights[4] = 15;
        int weights = edSetVillagerNextPosFrame->weights[4];
        edSetVillagerNextPosFrame->partsHere = Pointer<CMapParts>(CEditGround_GetParts(a2, vector->x, vector->y, vector->z));
        for (int i5 = 0; turn(i5 < 4); i5++)
        {
            int i6 = i5 + n;
            if (i6 >= 4)
                i6 -= 4;
            edSetVillagerNextPosFrame->dirAddr = (i6 << 4) + edSetVillagerNextPosFrame.address + 624;
            sceVu0AddVector(vector2.address, vector.address, edSetVillagerNextPosFrame->dirAddr);
            int weights2 = edSetVillagerNextPosFrame->weights[i5];
            edSetVillagerNextPosFrame->weights[i5] = 0;
            edSetVillagerNextPosFrame->facing = 0;
            for (int i7 = 0; turn(i7 < i4); i7++)
            {
                if (Float(fptosi(sceVu0InnerProduct((i7 << 4) + edSetVillagerNextPosFrame.address + 416, edSetVillagerNextPosFrame->dirAddr))) > 0.0f)
                {
                    edSetVillagerNextPosFrame->facing = 1;
                    break;
                }
            }
            if (!edSetVillagerNextPosFrame->facing)
            {
                CEditGround_GetPartsBox(a2, boxCorners, vector2->x, vector2->y, vector2->z);
                boxCorners->maxX += 200.0f;
                boxCorners->maxZ += 200.0f;
                boxCorners->minX -= 200.0f;
                boxCorners->minZ -= 200.0f;
                Float x4 = vector2->x;
                if (x4 <= boxCorners->maxX && x4 >= boxCorners->minX)
                {
                    Float z = vector2->z;
                    if (z <= boxCorners->maxZ && z >= boxCorners->minZ)
                    {
                        Pointer<CMapParts> parts2(CEditGround_GetParts(a2, x4, vector2->y, z));
                        if (!parts2 && CEditGround_GetAreaCode(a2, vector2->x, vector2->y, vector2->z) >= 0)
                        {
                            weights2 = weights2 / 5;
                            if (weights2 <= 0)
                                weights2 = 1;
                            weights += weights2;
                            edSetVillagerNextPosFrame->weights[i5] = weights2;
                        }
                        if (parts2)
                        {
                            int partsKind = parts2->partsKind;
                            if (partsKind != 1)
                            {
                                Pointer<CMapParts> partsHere = edSetVillagerNextPosFrame->partsHere;
                                if (!partsHere || partsHere->partsKind == 3 || partsKind != 3)
                                    goto L1;
                            }
                            weights += weights2;
                            edSetVillagerNextPosFrame->weights[i5] = weights2;
                        }
                    }
                }
            }
        L1:
            ;
        }
        for (int i5 = 0; turn(i5 < 5); i5++)
        {
            int weights2 = edSetVillagerNextPosFrame->weights[i5];
            int n2 = weights2 * 5;
            edSetVillagerNextPosFrame->weights[i5] = n2 * 20 / weights;
        }
        for (int i5 = 1; turn(i5 < 5); i5++)
            edSetVillagerNextPosFrame->weights[i5] += Element(EdSetVillagerNextPosFrame, weights, i5 * 4 + edSetVillagerNextPosFrame.address + 684);
        for (int i5 = 0; turn(i5 < 5); i5++)
        {
            if (!edSetVillagerNextPosFrame->weights[i5])
                edSetVillagerNextPosFrame->weights[i5] = -1;
        }
        int n2 = rand() % 100;
        int i5;
        for (i5 = 0; turn(i5 < 4); i5++)
        {
            if (n2 < edSetVillagerNextPosFrame->weights[i5])
                break;
        }
        if (i5 >= 4)
        {
            CNPCharacter_SetWait(a0, 60);
            return;
        }
        int i6 = i5 + n;
        if (i6 >= 4)
            i6 -= 4;
        sceVu0AddVector(frame + 0x300, vector.address, (i6 << 4) + edSetVillagerNextPosFrame.address + 624);
        CNPCharacter_SetSeq(a0, frame + 0x300, Pointer<VillagerInfo>(argSpills->r5)->walkSpeed);
    }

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
    DC_FUNCTION(0x1cc0f0, "initSubmap__11CDungeonMapFP14CDataAlloc2<1>", void, CDungeonMap_initSubmap, (Pointer<DngMap> self, int a1))
    {
        for (int i = 0; turn(i < 6); i++)
            self->bgModels[i] = 0;
        for (int i = 0; turn(i < 3); i++)
            self->dummyModels[i] = 0;
        self->treasureBoxTop0 = 0;
        self->treasureBoxModel0 = 0;
        self->treasureBoxCollision = 0;
        self->treasureBoxTop1 = 0;
        self->treasureBoxModel1 = 0;
        self->treasureBoxCollision1 = 0;
        self->nearWaterModel = 0;
        for (int i = 0; turn(i < 24); i++)
            self->treasureBoxes[i].used = 0;
        for (int i = 0; turn(i < self->atlaBallCount); i++)
            self->atlaBalls[i].active = 0;
        self->bgModelCount = 0;
        self->dummyModelCount = 0;
        self->dummyCount = 0;
        CWater_SetSize(AddressOf(self, gap080[16]), 32, 32, a1);
        for (int i = 0; turn(i < 72); i++)
            CDungeonParts_initalize(AddressOf(self, parts[i]));
        for (int i = 0; turn(i < 400); i++)
        {
            self->cells[i].part = -1;
            self->cells[i].word08 = -1.0f;
            self->cellMarks[i] = 0;
            self->cells[i].word0C = 0;
        }
        for (int i = 0; turn(i < 16); i++)
            self->roomsSeen[i] = 0;
        for (int i = 0; turn(i < 4); i++)
        {
            callAt<void>(self->npcs[i].chara.vtable->initialize, int(AddressOf(self, npcs[i]).address));
            self->npcs[i].setUp = 0;
            self->npcs[i].drawCount = 0;
        }
        for (int i = 0; turn(i < 48); i++)
        {
            self->events[i].kind = -1;
            self->events[i].word2C = 0;
        }
        for (int i = 0; turn(i < 24); i++)
        {
            self->treasureBoxes[i].used = 0;
            self->treasureBoxes[i].angle = 0.0f;
            self->treasureBoxes[i].itemTrap = 0;
        }
        self->treasureBoxCount = 0;
        for (int i = 0; turn(i < 8); i++)
            self->atlaBalls[i].active = 0;
        self->atlaBallCount = 0;
        for (int i = 0; turn(i < 4); i++)
            self->roomLinks[i].boxSet = 0;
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
        Pointer<FMatrix> matrix(frame + 0x20);
        Float f2 = a2 - a1;
        mgRenderInfo().projection = a0;
        mgRenderInfo().projScaleX = a0;
        mgRenderInfo().projScaleY = a0;
        mgRenderInfo().depthScale = a1 * a2 * Float(16699999) / f2;
        mgRenderInfo().screenCenterX = 2048.0f;
        mgRenderInfo().screenCenterY = 2048.0f;
        mgRenderInfo().depthOffset = -(Float(16700000) * a1 - 1.0f * a2) / f2;
        mgRenderInfo().nearVecX = 0.0f;
        mgRenderInfo().nearVecY = 0.0f;
        mgRenderInfo().nearDist = a1;
        mgRenderInfo().farVecX = 4095.9f;
        mgRenderInfo().farVecY = 4095.9f;
        mgRenderInfo().farDist = a2;
        mgRenderInfo().nearVec2X = 0;
        mgRenderInfo().nearVec2Y = 0;
        mgRenderInfo().nearVec2Z = 0;
        mgRenderInfo().nearVec2W = mgRenderInfo().nearDist;
        mgRenderInfo().farVec2X = 4095.9f;
        mgRenderInfo().farVec2Y = 4095.9f;
        mgRenderInfo().farVec2Z = 0;
        mgRenderInfo().farVec2W = mgRenderInfo().farDist;
        sceVu0UnitMatrix(matrix.address);
        Float nearDist = mgRenderInfo().nearDist;
        Float farDist = mgRenderInfo().farDist;
        Float projScaleX = mgRenderInfo().projScaleX;
        Float f3 = Float(2047) * nearDist / projScaleX;
        Float f4 = 2.0f * nearDist / (f3 + f3);
        matrix->m00 = f4;
        matrix->m11 = f4;
        Float f5 = farDist - nearDist;
        matrix->m22 = (farDist + nearDist) / f5;
        matrix->m32 = -2.0f * (farDist * nearDist) / f5;
        matrix->m23 = 1.0f;
        matrix->m33 = 0.0f;
        sceVu0CopyMatrix(0x1c75750, matrix.address);
        sceVu0UnitMatrix(0x1c75790);
        Float f6 = f3 * (projScaleX * 1.0f) / nearDist;
        mgRenderInfo().screen00 = f6;
        mgRenderInfo().screen11 = f6;
        mgRenderInfo().screen22 = (-Float(16700000) + 1.0f) / 2.0f;
        mgRenderInfo().screen32 = 8350000.5f;
        mgRenderInfo().screen30 = 2048.0f;
        mgRenderInfo().screen31 = 2048.0f;
        mgRenderInfo().screen33 = 1.0f;
        return 0x1c70000;
    }

    // MGSetProjection(float): it calls MGSetRenderInfo.
    DC_FUNCTION(0x12d960, "MGSetProjection__Ff", int, MGSetProjection, (Float a0))
    {
        return MGSetRenderInfo(a0, mgRenderInfo().nearDist, mgRenderInfo().farDist);
    }

    // MGGetProjection(): a leaf (no calls).
    DC_FUNCTION(0x12d990, "MGGetProjection__Fv", Float, MGGetProjection, ())
    {
        return mgRenderInfo().projection;
    }

    // MGSetViewMatrix_sub(float (*)[4], float, float): it calls sceVu0CopyMatrix, sceVu0UnitMatrix, MulMatrix,
    // sceVu0Normalize, atan2f, sqrtf.
    DC_FUNCTION(0x12dd60, "MGSetViewMatrix_sub__FPA4_fff", void, MGSetViewMatrix_sub, (int a0, Float a1, Float a2))
    {
        Frame<0x100> frame;
        Pointer<FMatrix> matrix(frame + 0x60);
        Pointer<FMatrix> matrix2(frame + 0xa0);
        Pointer<FVector> vector(frame + 0xe0);
        Pointer<FVector> vector2(frame + 0xf0);
        sceVu0CopyMatrix(0x1c755b0, a0);
        mgRenderInfo().eyeX.bits = *Pointer<uint32_t>(a0 + 48);
        mgRenderInfo().eyeY.bits = *Pointer<uint32_t>(a0 + 52);
        mgRenderInfo().eyeZ.bits = *Pointer<uint32_t>(a0 + 56);
        mgRenderInfo().eyeW = 0;
        sceVu0UnitMatrix(matrix.address);
        matrix->m00 = a1;
        matrix->m11 = a2;
        MulMatrix(AddressOf(g_mgRenderInfo, gap004[12]), matrix, a0);
        sceVu0UnitMatrix(matrix2.address);
        Float projScaleX = mgRenderInfo().projScaleX;
        matrix2->m11 = projScaleX;
        matrix2->m00 = projScaleX;
        matrix2->m22 = mgRenderInfo().depthOffset;
        matrix2->m33 = 0.0f;
        matrix2->m21 = 2048.0f;
        matrix2->m20 = 2048.0f;
        matrix2->m23 = 1.0f;
        matrix2->m32 = mgRenderInfo().depthScale;
        MulMatrix(AddressOf(g_mgRenderInfo, gap0BC[20]), matrix2, AddressOf(g_mgRenderInfo, gap004[12]));
        sceVu0CopyMatrix(0x1c75570, matrix2.address);
        vector->x = -mgRenderInfo().viewMat02;
        vector->y = -mgRenderInfo().viewMat12;
        vector->z = -mgRenderInfo().viewMat22;
        vector->w = 0.0f;
        vector2->x = vector->x;
        vector2->y = 0.0f;
        vector2->z = vector->z;
        vector2->w = 0.0f;
        sceVu0Normalize(vector2.address, vector2.address);
        mgRenderInfo().cameraYaw = atan2f(vector2->x, vector2->z);
        Float x4 = vector->x;
        Float z = vector->z;
        Float sqrtf2 = sqrtf(x4 * x4 + z * z);
        mgRenderInfo().cameraPitch = -atan2f(vector->y, sqrtf2);
        vector->w = 0.0f;
        sceVu0Normalize(vector.address, vector.address);
    }

    // MGSetViewMatrix(float (*)[4]): it calls MGSetViewMatrix_sub.
    DC_FUNCTION(0x12df70, "MGSetViewMatrix__FPA4_f", void, MGSetViewMatrix, (int a0))
    {
        MGSetViewMatrix_sub(a0, 1.0f, 0.47f);
    }

    // MGSetViewMatrix(float (*)[4], float *): it calls MGSetViewMatrix, sceVu0CopyVector.
    DC_FUNCTION(0x12dfa0, "MGSetViewMatrix__FPA4_fPf", void, MGSetViewMatrix2, (int a0, Pointer<FVector> a1))
    {
        MGSetViewMatrix(a0);
        sceVu0CopyVector(0x1c75710, a1.address);
        mgRenderInfo().eyeX = a1->x;
        mgRenderInfo().eyeY = a1->y;
        mgRenderInfo().eyeZ = a1->z;
        mgRenderInfo().eyeW = 0;
    }

    // MGSetFogParm(float, float, unsigned char, unsigned char, unsigned char, float, float): a leaf (no calls).
    DC_FUNCTION(0x12e010, "MGSetFogParm__FffUcUcUcff", void, MGSetFogParm, (Float a0, Float a1, int a2, int a3, int a4, Float a5, Float a6))
    {
        mgRenderInfo().fogMin = a5;
        mgRenderInfo().fogMax = a6;
        Float f2 = a5 - a6;
        Float f3 = a1 - a0;
        mgRenderInfo().fogOffset = (a5 + a6 + f2 * (a1 + a0) / f3) / 2.0f;
        mgRenderInfo().fogScale = -a1 * a0 * f2 / f3;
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
        mgBackColor().red = a0;
        mgBackColor().green = a1;
        mgBackColor().blue = a2;
        mgBackColor().alpha = a3;
    }

    // MGSetBGColor(float *): it calls MGSetBGColor.
    DC_FUNCTION(0x12e210, "MGSetBGColor__FPf", void, MGSetBGColor, (Pointer<FVector> a0))
    {
        MGSetBGColor2(a0->x, a0->y, a0->z, a0->w);
    }

    // MGGetBGColor(float *): it calls sceVu0CopyVector.
    DC_FUNCTION(0x12e240, "MGGetBGColor__FPf", void, MGGetBGColor, (int a0))
    {
        sceVu0CopyVector(a0, g_mgBackColor.address);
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
        Pointer<FVector> vector(frame + 0x70);
        int n = 1;
        sceVu0ApplyMatrix(vector.address, 0x1c75530, a1);
        if (vector->z < 1.0f)
        {
            n = 0;
            vector->z = 1.0f;
        }
        Float f2 = 1.0f / vector->z;
        vector->x *= f2;
        vector->y *= f2;
        vector->x *= mgRenderInfo().projScaleX;
        vector->y *= mgRenderInfo().projScaleY;
        vector->z = f2 * mgRenderInfo().depthScale;
        vector->x += mgRenderInfo().screenCenterX;
        vector->y += mgRenderInfo().screenCenterY;
        vector->z += mgRenderInfo().depthOffset;
        *Pointer<uint32_t>(a0) = fptosi(16.0f * vector->x);
        *Pointer<uint32_t>(a0 + 4) = fptosi(16.0f * vector->y);
        *Pointer<uint32_t>(a0 + 8) = fptosi(vector->z);
        if (a2)
        {
            Float f3 = mgRenderInfo().fogOffset + mgRenderInfo().fogScale * f2;
            Float fogMin = mgRenderInfo().fogMin;
            if (fogMin > f3)
                f3 = fogMin;
            Float fogMax = mgRenderInfo().fogMax;
            if (fogMax < f3)
                f3 = fogMax;
            *Pointer<uint32_t>(a0 + 12) = fptosi(f3);
        }
        Float x4 = vector->x;
        if (x4 >= 0.0f)
        {
            Float y4 = vector->y;
            if (y4 >= 0.0f)
            {
                Float f3 = Float(4095);
                if (x4 <= f3 && y4 <= f3)
                    return n;
            }
        }
        return 0;
    }

    // MGRotTransPers2D(int *, float *, int): it calls sceVu0ApplyMatrix, fptosi.
    DC_FUNCTION(0x12e4e0, "MGRotTransPers2D__FPiPfi", int, MGRotTransPers2D, (int a0, int a1, int a2))
    {
        Frame<0x80> frame;
        Pointer<FVector> vector(frame + 0x70);
        int n = 1;
        sceVu0ApplyMatrix(vector.address, 0x1c75530, a1);
        if (vector->z < 1.0f)
        {
            n = 0;
            vector->z = 1.0f;
        }
        Float f2 = 1.0f / vector->z;
        vector->x *= f2;
        vector->y *= 2.0f * f2;
        vector->x *= mgRenderInfo().projScaleX;
        vector->y *= mgRenderInfo().projScaleY;
        vector->z = f2 * mgRenderInfo().depthScale;
        vector->x += mgRenderInfo().screenCenterX;
        vector->y += mgRenderInfo().screenCenterY;
        vector->z += mgRenderInfo().depthOffset;
        *Pointer<uint32_t>(a0) = fptosi(vector->x);
        *Pointer<uint32_t>(a0 + 4) = fptosi(vector->y);
        *Pointer<uint32_t>(a0 + 8) = fptosi(vector->z);
        if (a2)
        {
            Float f3 = mgRenderInfo().fogOffset + mgRenderInfo().fogScale * f2;
            Float fogMin = mgRenderInfo().fogMin;
            if (fogMin > f3)
                f3 = fogMin;
            Float fogMax = mgRenderInfo().fogMax;
            if (fogMax < f3)
                f3 = fogMax;
            *Pointer<uint32_t>(a0 + 12) = fptosi(f3);
        }
        Float x4 = vector->x;
        if (x4 >= 0.0f)
        {
            Float y4 = vector->y;
            if (y4 >= 0.0f)
            {
                Float f3 = Float(4095);
                if (x4 <= f3 && y4 <= f3)
                {
                    *Pointer<uint32_t>(a0) -= 1728;
                    *Pointer<uint32_t>(a0 + 4) -= 1824;
                    return n;
                }
            }
        }
        n = 0;
        *Pointer<uint32_t>(a0) -= 1728;
        *Pointer<uint32_t>(a0 + 4) -= 1824;
        return n;
    }

    // MGRotTransPers3DSprite(int *, int *, float *, float, float, int): a leaf (no calls).
    DC_FUNCTION(0x12e740, "MGRotTransPers3DSprite__FPiPiPfffi", int, MGRotTransPers3DSprite, (int a0, int a1, int a2, Float a3, Float a4, int a5))
    {
        Frame<0x20> frame;
        R5900Context *ctx = g_machine.ctx;
        auto &vf = ctx->vu0_vf;
        auto &acc = ctx->vu0_acc;
        *Pointer<uint32_t>(frame + 0) = (0.5f * a3 * mgRenderInfo().projScaleX).bits;
        *Pointer<uint32_t>(frame + 0x4) = (0.5f * a4 * mgRenderInfo().projScaleY).bits;
        int n;
        if (!a5)
        {
            loadVector(vf[1], 0x1c755f0);
            loadVector(vf[2], 0x1c75600);
            loadVector(vf[3], 0x1c75610);
            loadVector(vf[4], 0x1c75620);
            loadVector(vf[5], uint32_t(a2));
            loadVector(vf[6], frame + 0);
            vu0::mul(ctx, acc, vf[1], vu0::bc(vf[5], 0), 15);
            vu0::madd(ctx, acc, acc, vf[2], vu0::bc(vf[5], 1), 15);
            vu0::madd(ctx, acc, acc, vf[3], vu0::bc(vf[5], 2), 15);
            vu0::madd(ctx, vf[10], acc, vf[4], vu0::bc(vf[5], 3), 15);
            ctx->vu0_q_bits = vu0::div(ctx, vf[0].u[3], vf[10].u[3]);
            vu0::mul(ctx, vf[10], vf[10], vu0::broadcast(ctx->vu0_q_bits), 14);
            vu0::mul(ctx, vf[6], vf[6], vu0::broadcast(ctx->vu0_q_bits), 12);
            vu0::move(vf[11], vf[10], 15);
            vu0::move(vf[12], vf[10], 15);
            vu0::sub(ctx, vf[11], vf[11], vf[6], 12);
            vu0::add(ctx, vf[12], vf[12], vf[6], 12);
            vu0::sub(ctx, vf[20], vf[0], vf[0], 15);
            vf[21].u[0] = 1166016512;
            vf[21].u[1] = 1166016512;
            vu0::writeControl(ctx, g_machine.rt, 16, 0);
            vu0::sub(ctx, vf[25], vf[11], vf[20], 13);
            vu0::sub(ctx, vf[25], vf[21], vf[11], 12);
            vu0::sub(ctx, vf[25], vf[12], vf[20], 13);
            vu0::sub(ctx, vf[25], vf[21], vf[12], 12);
            int n2 = vu0::readControl(ctx, g_machine.rt, 16) & 192;
            vu0::ftoi(vf[11], vf[11], 12, 4);
            vu0::ftoi(vf[11], vf[11], 2, 0);
            vu0::ftoi(vf[12], vf[12], 12, 4);
            vu0::ftoi(vf[12], vf[12], 2, 0);
            storeVector(vf[11], uint32_t(a0));
            storeVector(vf[12], uint32_t(a1));
            n = (n2 != 0 ^ 1) & 255;
        }
        else
        {
            *Pointer<Quad>(frame + 0x10) = *Pointer<Quad>(0x250b60);
            *Pointer<uint32_t>(frame + 0x10) = mgRenderInfo().fogOffset.bits;
            *Pointer<uint32_t>(frame + 0x14) = mgRenderInfo().fogMax.bits;
            *Pointer<uint32_t>(frame + 0x18) = mgRenderInfo().fogMin.bits;
            *Pointer<uint32_t>(frame + 0x1c) = mgRenderInfo().fogScale.bits;
            loadVector(vf[1], 0x1c755f0);
            loadVector(vf[2], 0x1c75600);
            loadVector(vf[3], 0x1c75610);
            loadVector(vf[4], 0x1c75620);
            loadVector(vf[5], uint32_t(a2));
            loadVector(vf[6], frame + 0);
            loadVector(vf[7], frame + 0x10);
            vu0::mul(ctx, acc, vf[1], vu0::bc(vf[5], 0), 15);
            vu0::madd(ctx, acc, acc, vf[2], vu0::bc(vf[5], 1), 15);
            vu0::madd(ctx, acc, acc, vf[3], vu0::bc(vf[5], 2), 15);
            vu0::madd(ctx, vf[10], acc, vf[4], vu0::bc(vf[5], 3), 15);
            ctx->vu0_q_bits = vu0::div(ctx, vf[0].u[3], vf[10].u[3]);
            vu0::mul(ctx, vf[10], vf[10], vu0::broadcast(ctx->vu0_q_bits), 14);
            vu0::mul(ctx, vf[6], vf[6], vu0::broadcast(ctx->vu0_q_bits), 12);
            vu0::mul(ctx, acc, vf[0], vu0::bc(vf[7], 0), 1);
            vu0::madd(ctx, vf[31], acc, vf[7], vu0::broadcast(ctx->vu0_q_bits), 1);
            vu0::mini(vf[31], vf[31], vu0::bc(vf[7], 1), 1);
            vu0::max(vf[31], vf[31], vu0::bc(vf[7], 2), 1);
            vu0::move(vf[11], vf[10], 15);
            vu0::move(vf[12], vf[10], 15);
            vu0::sub(ctx, vf[11], vf[11], vf[6], 12);
            vu0::add(ctx, vf[12], vf[12], vf[6], 12);
            vu0::sub(ctx, vf[20], vf[0], vf[0], 15);
            vf[21].u[0] = 1166016512;
            vf[21].u[1] = 1166016512;
            vu0::writeControl(ctx, g_machine.rt, 16, 0);
            vu0::sub(ctx, vf[25], vf[11], vf[20], 13);
            vu0::sub(ctx, vf[25], vf[21], vf[11], 12);
            vu0::sub(ctx, vf[25], vf[12], vf[20], 13);
            vu0::sub(ctx, vf[25], vf[21], vf[12], 12);
            int n2 = vu0::readControl(ctx, g_machine.rt, 16) & 192;
            vu0::ftoi(vf[11], vf[11], 12, 4);
            vu0::ftoi(vf[11], vf[11], 2, 0);
            vu0::ftoi(vf[11], vf[31], 1, 0);
            vu0::ftoi(vf[12], vf[12], 12, 4);
            vu0::ftoi(vf[12], vf[12], 2, 0);
            vu0::ftoi(vf[12], vf[31], 1, 0);
            storeVector(vf[11], uint32_t(a0));
            storeVector(vf[12], uint32_t(a1));
            n = (n2 != 0 ^ 1) & 255;
        }
        if (!n)
            return 0;
        return n;
    }

    // MGCalcColor(float *, float *): a leaf (no calls).
    DC_FUNCTION(0x12e990, "MGCalcColor__FPfPf", void, MGCalcColor, (int a0, int a1))
    {
        R5900Context *ctx = g_machine.ctx;
        auto &vf = ctx->vu0_vf;
        auto &acc = ctx->vu0_acc;
        *Pointer<uint32_t>(a0) = 0x437f0000;
        loadVector(vf[20], uint32_t(a0));
        loadVector(vf[10], uint32_t(a1));
        loadVector(vf[1], 0x1c75630);
        loadVector(vf[2], 0x1c75640);
        loadVector(vf[3], 0x1c75650);
        loadVector(vf[5], 0x1c75670);
        loadVector(vf[6], 0x1c75680);
        loadVector(vf[7], 0x1c75690);
        loadVector(vf[8], 0x1c756a0);
        loadVector(vf[9], 0x1c756b0);
        vu0::mul(ctx, acc, vf[1], vu0::bc(vf[10], 0), 15);
        vu0::madd(ctx, acc, acc, vf[2], vu0::bc(vf[10], 1), 15);
        vu0::madd(ctx, vf[11], acc, vf[3], vu0::bc(vf[10], 2), 15);
        vu0::max(vf[12], vf[11], vu0::bc(vf[0], 0), 15);
        vu0::mul(ctx, acc, vf[9], vu0::bc(vf[0], 3), 15);
        vu0::madd(ctx, acc, acc, vf[5], vu0::bc(vf[12], 0), 15);
        vu0::madd(ctx, acc, acc, vf[6], vu0::bc(vf[12], 1), 15);
        vu0::madd(ctx, acc, acc, vf[7], vu0::bc(vf[12], 2), 15);
        vu0::madd(ctx, vf[13], acc, vf[8], vu0::bc(vf[12], 3), 15);
        vu0::mini(vf[14], vf[13], vu0::bc(vf[20], 0), 15);
        storeVector(vf[14], uint32_t(a0));
    }

    // MGClipBox(CBoxVu0 *): it calls MGClipVertex.
    DC_FUNCTION(0x12ec80, "MGClipBox__FP7CBoxVu0", int, MGClipBox, (int a0))
    {
        Frame<0xc0> frame;
        Pointer<MGClipBoxFrame> mGClipBoxFrame(frame + 0x0);
        Pointer<ArgSpills> argSpills(frame + 0xb4);
        mGClipBoxFrame->ends[0] = Pointer<FVector>(a0 + 16);
        argSpills->r4 = a0;
        int n = 63;
        for (int i = 0; turn(i < 8); i++)
        {
            mGClipBoxFrame->corners[i].w = 1.0f;
            Pointer<FVector>(i * 16 + mGClipBoxFrame.address + 48)->x = mGClipBoxFrame->ends[i & 1]->x;
            mGClipBoxFrame->corners[i].y = mGClipBoxFrame->ends[(i & 2) != 0]->y;
            mGClipBoxFrame->corners[i].z = mGClipBoxFrame->ends[(i & 4) != 0]->z;
            int mGClipVertex = MGClipVertex(i * 16 + mGClipBoxFrame.address + 48);
            if (!mGClipVertex)
                return 0;
            n = n & mGClipVertex;
            if (!n)
                return 0;
        }
        return 1;
    }

    // CopyCMapParts(CMapParts *, CMapParts *, CDataAlloc2<1> *): it calls CopyFrameVu1, CObjectFrame::SetFrame,
    // CMapObject::GetCollisionFrame, CopyFrame, CFrame::SetPosition, CFrame::SetRotation.
    DC_FUNCTION(0x1837a0, "CopyCMapParts__FP9CMapPartsP9CMapPartsP14CDataAlloc2<1>", void, CopyCMapParts, (Pointer<CMapParts> a0, Pointer<CMapParts> a1, int a2))
    {
        for (int i = 0; turn(i < 4); i++)
            CObjectFrame_SetFrame(a0, CopyFrameVu1(a1->frames[i], a2), i);
        a0->collisionFrame = Pointer<CFrame>(CopyFrame(CMapObject_GetCollisionFrame(a1), a2));
        a0->extraModelA = Pointer<CFrameVu1>(CopyFrameVu1(a1->extraModelA, a2));
        a0->extraModelB = Pointer<CFrameVu1>(CopyFrameVu1(a1->extraModelB, a2));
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
        a0->collisionFrame2 = Pointer<CFrame>(CopyFrame(collisionFrame22, a2));
        a0->subFrame = Pointer<CFrameVu1>(CopyFrameVu1(a1->subFrame, a2));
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
    DC_FUNCTION(0x12d070, "WaitVSync__Fi", void, WaitVSync, (int a0))
    {
        do
        {
            int mGGetVSyncCount = MGGetVSyncCount();
            for (int n = 0; turn(n < 10); n = 0 - (0 - n) + 1)
            {
            }
            if (a0 != mGGetVSyncCount)
                return;
            for (int n = 0; turn(n < 10); n = 0 - (0 - n) + 1)
            {
            }
        } while (turn(true));
    }
    DC_REPLACED(0x12d070);

    namespace
    {
        // The horizontal lines a part of the frame took, in hundredths of a field (262 lines): a debug print's, removed.
        void lineTime(int lines)
        {
            Float count = lines;
            if (lines < 0) // (as unsigned)
            {
                const Float half = int(uint32_t(lines) >> 1 | (lines & 1));
                count = half + half;
            }
            fptodp(Float(100.0f) * (count / 262.0f));
        }

        void beforeWait()
        {
            World &w = world();
            if (!w.frameCountInit)
            {
                w.frameCount = 1;
                w.frameCountInit = 1;
            }
            if (!w.oldVCountInit)
            {
                w.oldVCount = 0;
                w.oldVCountInit = 1;
            }
            if (w.frameCount == 0)
                lineTime(-int(w.hCount));
            // (the port's: its visibility queries answered, in place of the original's depth read back from the GS)
            bozo_native_instruction(g_machine.ram, g_machine.ctx, g_machine.rt, 0x12d268);
            Pointer<uint32_t> late(0x2a2404); // a field ended before the frame did
            *late = 0;
            if (w.oldVCount != uint64_t(int64_t(int(w.vcount))))
                *late = 1;
            if (w.mgWaitVSync)
                w.oldVCount = int(w.vcount);
        }

        void afterWait()
        {
            World &w = world();
            w.oldVCount = int(w.vcount);
            if (!w.captureInit)
            {
                w.capture = 0;
                w.captureInit = 1;
            }
            if (!w.captureStartInit)
            {
                w.captureStart = 0;
                w.captureStartInit = 1;
            }
            if (w.capture && *Pointer<uint32_t>(0x2a23c8))
            {
                StoreImage();
                w.capture = 0;
            }
            if (w.frameCount == 0)
                lineTime(0);
            w.frameCount++;
            if (int(w.frameCount) > 60)
                w.frameCount = 0;
            if (!w.captureFrameInit)
            {
                w.captureFrame = 0;
                w.captureFrameInit = 1;
            }
            w.captureFrame++;
            Pointer<uint32_t> field(0x2a23b0); // the buffer drawn next
            *field = *field == 0;
        }
    }

    // MGEndFrame(): it calls fptodp, sceVif1PkEnd, sceVif1PkTerminate, sceGsSyncPath, printf, Exit,
    // CDataAlloc2_1_::Alloc, FlushCache and others.
    // It waits for the field's end, where a save state is taken: it goes on from there, its frame the original's.
    DC_ROUTINE(0x12d100, "MGEndFrame__Fv", calls, none)
    {
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        if (call.from != 0x12d494)
        {
            call.open(0x60, saves);
            native(call, beforeWait);
            call.ctx->r[4].sd[0] = static_cast<int32_t>(world().oldVCount);
            if (call.callGuest(8, 0x12d070, 0x12d494)) // WaitVSync
                return;
        }
        native(call, afterWait);
        call.close(0x60, saves);
    }
    DC_RESUMES(0x12d100, 0x12d494);
    DC_WAITS(0x12d100); // WaitVSync: the vblank's time, not its own

    // MGSetWindowRect(): it calls GetVif1Packet, sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag,
    // sceVif1PkAddGsAD, sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode.
    DC_FUNCTION(0x12d9a0, "MGSetWindowRect__Fv", void, MGSetWindowRect, ())
    {
        Frame<0x30> frame;
        mgWindowRect().x = 0;
        mgWindowRect().y = 0;
        mgWindowRect().width = 640;
        mgWindowRect().height = 224;
        int x4 = mgWindowRect().x;
        *Pointer<uint16_t>(frame + 0x28) = (*Pointer<uint16_t>(frame + 0x28) & -2048) | ((x4 >> 1) & 2047);
        *Pointer<uint16_t>(frame + 0x2a) = (*Pointer<uint16_t>(frame + 0x2a) & -2048) | ((x4 + mgWindowRect().width) & 2047);
        int y4 = mgWindowRect().y;
        *Pointer<uint16_t>(frame + 0x2c) = (*Pointer<uint16_t>(frame + 0x2c) & -2048) | (y4 & 2047);
        *Pointer<uint16_t>(frame + 0x2e) = (*Pointer<uint16_t>(frame + 0x2e) & -2048) | ((y4 + mgWindowRect().height) & 2047);
        int vif1Packet = GetVif1Packet();
        sceVif1PkCnt(vif1Packet, 0);
        sceVif1PkOpenDirectCode(vif1Packet, 0);
        sceVif1PkOpenGifTag(vif1Packet, *g_GiftagAD.as<Quad>());
        sceVif1PkAddGsAD(vif1Packet, 64, *Pointer<uint64_t>(frame + 0x28));
        sceVif1PkCloseGifTag(vif1Packet);
        sceVif1PkCloseDirectCode(vif1Packet);
    }
    DC_REPLACED(0x12d9a0);

    // MGSetWindowRect(CRect<i>): it calls GetVif1Packet, sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag,
    // sceVif1PkAddGsAD, sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode.
    DC_FUNCTION(0x12dae0, "MGSetWindowRect__F8CRect<i>", void, MGSetWindowRect2, (int a0))
    {
        Frame<0x50> frame;
        *Pointer<Quad>(frame + 0x30) = *Pointer<Quad>(a0);
        *Pointer<Quad>(frame + 0x20) = *Pointer<Quad>(frame + 0x30);
        *g_mgWindowRect.as<Quad>() = *Pointer<Quad>(frame + 0x30);
        int x4 = mgWindowRect().x;
        *Pointer<uint16_t>(frame + 0x48) = (*Pointer<uint16_t>(frame + 0x48) & -2048) | ((x4 >> 1) & 2047);
        *Pointer<uint16_t>(frame + 0x4a) = (*Pointer<uint16_t>(frame + 0x4a) & -2048) | ((x4 + mgWindowRect().width) & 2047);
        int y4 = mgWindowRect().y;
        *Pointer<uint16_t>(frame + 0x4c) = (*Pointer<uint16_t>(frame + 0x4c) & -2048) | (y4 & 2047);
        *Pointer<uint16_t>(frame + 0x4e) = (*Pointer<uint16_t>(frame + 0x4e) & -2048) | ((y4 + mgWindowRect().height) & 2047);
        int vif1Packet = GetVif1Packet();
        sceVif1PkCnt(vif1Packet, 0);
        sceVif1PkOpenDirectCode(vif1Packet, 0);
        sceVif1PkOpenGifTag(vif1Packet, *g_GiftagAD.as<Quad>());
        sceVif1PkAddGsAD(vif1Packet, 64, *Pointer<uint64_t>(frame + 0x48));
        sceVif1PkCloseGifTag(vif1Packet);
        sceVif1PkCloseDirectCode(vif1Packet);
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
        Pointer<FVector> vector(frame + 0x20);
        int n = 0;
        sceVu0ApplyMatrix(vector.address, 0x1c755f0, a0);
        if (0.0f == vector->w)
            vector->w = 1.0f;
        Float f2 = 1.0f / vector->w;
        vector->x *= f2;
        vector->y *= f2;
        Float w = vector->w;
        if (w < mgRenderInfo().nearDist)
            n = 32;
        if (w > mgRenderInfo().farDist)
            n = n | 16;
        if (w <= 0.0f)
        {
            Float f3 = asFloat(*Pointer<uint32_t>(frame + 0x24)) - mgRenderInfo().screenCenterY;
            if (f3 > -112.0f)
                n = n | 8;
            if (f3 < 112.0f)
                n = n | 4;
            Float f4 = vector->x - mgRenderInfo().screenCenterX;
            if (f4 > -320.0f)
                n = n | 2;
            if (f4 < 320.0f)
                return n | 1;
            return n;
        }
        Float f3 = vector->y - mgRenderInfo().screenCenterY;
        if (f3 < -112.0f)
            n = n | 8;
        if (f3 > 112.0f)
            n = n | 4;
        Float f4 = vector->x - mgRenderInfo().screenCenterX;
        if (f4 < -320.0f)
            n = n | 2;
        if (f4 <= 320.0f)
            return n;
        return n | 1;
    }
    DC_REPLACED(0x12ea40);

    // MGDraw(CFrame *): it calls sceVif1PkTerminate, sceVif1PkReserve.
    DC_FUNCTION(0x12ed80, "MGDraw__FP6CFrame", void, MGDraw, (Pointer<CFrame> a0))
    {
        if (!a0)
            return;
        sceVif1PkTerminate(*g_Vif1Packet);
        int n = callAt<int>(a0->vtable->drawVu1, int(a0.address), int(*Pointer<uint32_t>(*g_Vif1Packet)), int(g_mgRenderInfo.address));
        sceVif1PkReserve(*g_Vif1Packet, n);
    }
    DC_REPLACED(0x12ed80);

    // MGSetGsTEST(sceGsTest *): it calls GetVif1Packet, sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag,
    // sceVif1PkAddGsAD, sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode.
    DC_FUNCTION(0x12edf0, "MGSetGsTEST__FP9sceGsTest", void, MGSetGsTEST, (Pointer<GsTestReg> a0))
    {
        int vif1Packet = GetVif1Packet();
        sceVif1PkCnt(vif1Packet, 0);
        sceVif1PkOpenDirectCode(vif1Packet, 0);
        sceVif1PkOpenGifTag(vif1Packet, *g_GiftagAD.as<Quad>());
        if (a0)
            sceVif1PkAddGsAD(vif1Packet, 71, a0->value);
        else
            sceVif1PkAddGsAD(vif1Packet, 71, *mgPixelTest);
        sceVif1PkCloseGifTag(vif1Packet);
        sceVif1PkCloseDirectCode(vif1Packet);
    }
    DC_REPLACED(0x12edf0);

    // MGSetGsZBUF(sceGsZbuf *): it calls GetVif1Packet, sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag,
    // sceVif1PkAddGsAD, sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode.
    DC_FUNCTION(0x12eec0, "MGSetGsZBUF__FP9sceGsZbuf", int, MGSetGsZBUF, (Pointer<GsZbufReg> a0))
    {
        int vif1Packet = GetVif1Packet();
        sceVif1PkCnt(vif1Packet, 0);
        sceVif1PkOpenDirectCode(vif1Packet, 0);
        sceVif1PkOpenGifTag(vif1Packet, *g_GiftagAD.as<Quad>());
        if (a0)
            sceVif1PkAddGsAD(vif1Packet, 78, a0->value);
        else
            sceVif1PkAddGsAD(vif1Packet, 78, *mgZBuffer);
        sceVif1PkCloseGifTag(vif1Packet);
        return sceVif1PkCloseDirectCode(vif1Packet);
    }
    DC_REPLACED(0x12eec0);

    // MGSetGsALPHA(sceGsAlpha *): it calls GetVif1Packet, sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag,
    // sceVif1PkAddGsAD, sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode.
    DC_FUNCTION(0x12ef90, "MGSetGsALPHA__FP10sceGsAlpha", void, MGSetGsALPHA, (Pointer<GsAlphaReg> a0))
    {
        int vif1Packet = GetVif1Packet();
        sceVif1PkCnt(vif1Packet, 0);
        sceVif1PkOpenDirectCode(vif1Packet, 0);
        sceVif1PkOpenGifTag(vif1Packet, *g_GiftagAD.as<Quad>());
        if (a0)
            sceVif1PkAddGsAD(vif1Packet, 66, a0->value);
        else
            sceVif1PkAddGsAD(vif1Packet, 66, *mgAlpha);
        sceVif1PkCloseGifTag(vif1Packet);
        sceVif1PkCloseDirectCode(vif1Packet);
    }
    DC_REPLACED(0x12ef90);

    // MGSetGsTEXA(sceGsTexa *): it calls GetVif1Packet, sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag,
    // sceVif1PkAddGsAD, sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode.
    DC_FUNCTION(0x12f060, "MGSetGsTEXA__FP9sceGsTexa", void, MGSetGsTEXA, (Pointer<GsTexaReg> a0))
    {
        int vif1Packet = GetVif1Packet();
        sceVif1PkCnt(vif1Packet, 0);
        sceVif1PkOpenDirectCode(vif1Packet, 0);
        sceVif1PkOpenGifTag(vif1Packet, *g_GiftagAD.as<Quad>());
        if (a0)
            sceVif1PkAddGsAD(vif1Packet, 59, a0->value);
        else
            sceVif1PkAddGsAD(vif1Packet, 59, *mgTexa);
        sceVif1PkCloseGifTag(vif1Packet);
        sceVif1PkCloseDirectCode(vif1Packet);
    }
    DC_REPLACED(0x12f060);

    // MGGetFBuffTex(sceGsTex0 *): a leaf (no calls).
    DC_FUNCTION(0x12f130, "MGGetFBuffTex__FP9sceGsTex0", void, MGGetFBuffTex, (Pointer<GsTex0Reg> a0))
    {
        int n;
        if (*DBuffID)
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
        if (*DBuffID)
            n = 0x1c75330;
        else
            n = 0x1c75420;
        a0->value = (uint64_t(*Pointer<uint8_t>(n + 3) & 63) << 20) | ((uint64_t(*Pointer<uint8_t>(n + 2) & 63) << 14) | uint64_t((*Pointer<uint16_t>(n) & 511) << 5)) | 0x228000000;
    }
    DC_REPLACED(0x12f1a0);

    // MGMoveImage(sceGsTex0 *, const CRect<i> &, sceGsTex0 *, int, int, int): it calls sceVif1PkCnt,
    // sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag, sceVif1PkAddGsAD, sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode.
    DC_FUNCTION(0x12f210, "MGMoveImage__FP9sceGsTex0RC8CRect<i>P9sceGsTex0iii", void, MGMoveImage, (Pointer<GsTex0Reg> a0, Pointer<IntRect> a1, Pointer<GsTex0Reg> a2, int a3, int a4, int a5))
    {
        int n = *g_Vif1Packet;
        sceVif1PkCnt(n, 0);
        sceVif1PkOpenDirectCode(n, 0);
        sceVif1PkOpenGifTag(n, *g_GiftagAD.as<Quad>());
        uint64_t n2 = (uint64_t(uint16_t(a2->value) & 16383) << 32) | ((((uint64_t(*Pointer<uint16_t>(a0.address + 2)) << 54) >> 58) << 24) | (uint64_t(uint16_t(a0->value) & 16383) | (((a0->value << 44) >> 58) << 16)));
        sceVif1PkAddGsAD(n, 80, (((uint64_t(*Pointer<uint16_t>(a2.address + 2)) << 54) >> 58) << 56) | ((((a2->value << 44) >> 58) << 48) | n2));
        sceVif1PkAddGsAD(n, 81, (uint64_t(a5) << 59) | ((uint64_t(a4) << 48) | ((uint64_t(a3) << 32) | (uint64_t(a1->x) | (uint64_t(a1->y) << 16)))));
        sceVif1PkAddGsAD(n, 82, uint64_t(a1->w) | (uint64_t(a1->h) << 32));
        sceVif1PkAddGsAD(n, 83, 2);
        sceVif1PkCloseGifTag(n);
        sceVif1PkCloseDirectCode(n);
        sceVif1PkCnt(n, 0);
        sceVif1PkOpenDirectCode(n, 0);
        sceVif1PkOpenGifTag(n, *g_GiftagAD.as<Quad>());
        sceVif1PkAddGsAD(n, 63, 0);
        sceVif1PkCloseGifTag(n);
        sceVif1PkCloseDirectCode(n);
    }
    DC_REPLACED(0x12f210);

    // MGStretchMoveImage(sceGsTex0 *, const CRect<i> &, sceGsTex0 *, const CRect<i> &): it calls GetVif1Packet,
    // MGGetFBuffTex, sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag, sceVif1PkAddGsAD,
    // sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode.
    DC_FUNCTION(0x12f430, "MGStretchMoveImage__FP9sceGsTex0RC8CRect<i>P9sceGsTex0RC8CRect<i>", void, MGStretchMoveImage, (Pointer<GsTex0Reg> a0, Pointer<IntRect> a1, Pointer<GsTex0Reg> a2, Pointer<IntRect> a3))
    {
        Frame<0x90> frame;
        Pointer<GsTestFields> gsTestFields(frame + 0x68);
        Pointer<GsTexaFields> gsTexaFields(frame + 0x70);
        Pointer<GsTex1Fields> gsTex1Fields(frame + 0x78);
        Pointer<GsAlphaFields> gsAlphaFields(frame + 0x80);
        Pointer<GsZbufFields> gsZbufFields(frame + 0x88);
        int vif1Packet = GetVif1Packet();
        MGGetFBuffTex(frame + 0x60);
        sceVif1PkCnt(vif1Packet, 0);
        sceVif1PkOpenDirectCode(vif1Packet, 0);
        sceVif1PkOpenGifTag(vif1Packet, *g_GiftagAD.as<Quad>());
        *Pointer<uint64_t>(gsTestFields.address) = *mgPixelTest;
        gsTestFields->alphaTest &= -2;
        gsTestFields->alphaFail &= -65;
        gsTestFields->depthTest = (gsTestFields->depthTest & -2) | 1;
        gsTestFields->depthTest = (gsTestFields->depthTest & -7) | 2;
        *Pointer<uint64_t>(gsTexaFields.address) = *mgTexa;
        gsTexaFields->mode = (gsTexaFields->mode & -129) | 128;
        gsTexaFields->alpha0 = 128;
        *Pointer<uint64_t>(gsTex1Fields.address) = *mgTEX1Env.as<uint64_t>();
        gsTex1Fields->filter = (gsTex1Fields->filter & -449) | 64;
        *Pointer<uint64_t>(gsAlphaFields.address) = *mgAlpha;
        gsAlphaFields->blend = (gsAlphaFields->blend & -4) | 2;
        gsAlphaFields->blend = (gsAlphaFields->blend & -13) | 8;
        gsAlphaFields->blend = (gsAlphaFields->blend & -49) | 32;
        gsAlphaFields->blend &= -193;
        *Pointer<uint64_t>(gsZbufFields.address) = *mgZBuffer;
        gsZbufFields->mask = (gsZbufFields->mask & -2) | 1;
        sceVif1PkAddGsAD(*g_Vif1Packet, 63, 0);
        sceVif1PkAddGsAD(vif1Packet, 71, *Pointer<uint64_t>(gsTestFields.address));
        sceVif1PkAddGsAD(vif1Packet, 6, a0->value);
        sceVif1PkAddGsAD(vif1Packet, 20, *Pointer<uint64_t>(gsTex1Fields.address));
        sceVif1PkAddGsAD(vif1Packet, 59, *Pointer<uint64_t>(gsTexaFields.address));
        sceVif1PkAddGsAD(vif1Packet, 66, *Pointer<uint64_t>(gsAlphaFields.address));
        sceVif1PkAddGsAD(vif1Packet, 78, *Pointer<uint64_t>(gsZbufFields.address));
        if (!*init_10)
        {
            *dyy = -10;
            *init_10 = 1;
        }
        if (!*init_11)
        {
            *dx = -8;
            *init_11 = 1;
        }
        int n;
        if (*VSyncField)
            n = *dyy;
        else
            n = *dyy + 16;
        if (*over_vsync)
            n = 0;
        sceVif1PkAddGsAD(vif1Packet, 76, (((uint64_t(*Pointer<uint16_t>(a2.address + 2)) << 54) >> 58) << 24) | (uint64_t((uint16_t(a2->value) & 16383) >> 5) | (((a2->value << 44) >> 58) << 16)));
        sceVif1PkAddGsAD(vif1Packet, 0, 342);
        sceVif1PkAddGsAD(vif1Packet, 1, 0x80808080);
        sceVif1PkAddGsAD(vif1Packet, 3, uint64_t(a1->x) | (uint64_t(a1->y) << 16));
        sceVif1PkAddGsAD(vif1Packet, 4, uint64_t(int(a3->x + 27648 + *dx)) | (uint64_t(a3->y + 30976 + n) << 16));
        sceVif1PkAddGsAD(vif1Packet, 3, uint64_t(a1->x + a1->w) | (uint64_t(a1->y + a1->h) << 16));
        sceVif1PkAddGsAD(vif1Packet, 4, uint64_t(int(*dx + (a3->x + 27648 + a3->w))) | (uint64_t(n + (a3->y + a3->h + 30976)) << 16));
        sceVif1PkAddGsAD(*g_Vif1Packet, 63, 0);
        sceVif1PkAddGsAD(vif1Packet, 76, (((uint64_t(*Pointer<uint16_t>(frame + 0x62)) << 54) >> 58) << 24) | (uint64_t((*Pointer<uint16_t>(frame + 0x60) & 16383) >> 5) | (((*Pointer<uint64_t>(frame + 0x60) << 44) >> 58) << 16)));
        sceVif1PkAddGsAD(vif1Packet, 71, *mgPixelTest);
        sceVif1PkAddGsAD(vif1Packet, 71, *mgPixelTest);
        sceVif1PkAddGsAD(vif1Packet, 66, *mgAlpha);
        sceVif1PkAddGsAD(vif1Packet, 78, *mgZBuffer);
        sceVif1PkCloseGifTag(vif1Packet);
        sceVif1PkCloseDirectCode(vif1Packet);
    }
    DC_REPLACED(0x12f430);
}
