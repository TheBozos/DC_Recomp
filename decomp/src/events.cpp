// Event checks: the dungeon's event data, the town editor's time windows; MGSetAmbient (the scene's ambient light).
#include "dc/decomp/ps2float.h"
#include "dc/decomp/functions.h"
#include "dc/decomp/globals.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"

#include "bozo/recomp.h"
#include "dc/decomp/world.h"

#include <cstdint>
#include <initializer_list>
#include <utility>

namespace dc::game
{
    using namespace decomp;

    // int CDungeonEventData::CheckSwitch(): set (+ 0x00), on (+ 0x38) and armed (+ 0x34). v0 cleared whole when not.
    DC_FUNCTION(0x1cc880, "CheckSwitch__17CDungeonEventDataFv", int, CDungeonEventData_CheckSwitch, (Pointer<CDungeonEventData> self))
    {
        if (!self->event)
            return 0;
        if (!self->used)
            return 0;
        if (!self->active)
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
    DC_FUNCTION(0x12dd00, "MGSetAmbient__FPf", void, MGSetAmbient, (Pointer<Float> color2))
    {
        sceVu0CopyVector(AddressOf(g_mgRenderInfo, ambientR), color2);
    }

    // void MGSetPLight(float light[4][4], float color[4][4]): the parallel lights' directions (0x01C75630) and colours
    // (0x01C75670), as sceVu0CopyMatrix; the colour rows' w and the fourth colour cleared.
    DC_FUNCTION(0x12dc20, "MGSetPLight__FPA4_fPA4_f", void, MGSetPLight, (Pointer<FMatrix> light2, Pointer<FMatrix> color2))
    {
        sceVu0CopyMatrix(AddressOf(g_mgRenderInfo, lightDir00), light2);
        sceVu0CopyMatrix(AddressOf(g_mgRenderInfo, light0ColorR), color2);
        *AddressOf(g_mgRenderInfo, gap15C[0]).as<uint32_t>() = 0;
        *AddressOf(g_mgRenderInfo, gap15C[16]).as<uint32_t>() = 0;
        *AddressOf(g_mgRenderInfo, gap15C[32]).as<uint32_t>() = 0;
        *AddressOf(g_mgRenderInfo, gap15C[48]).as<uint32_t>() = 0;
        *AddressOf(g_mgRenderInfo, gap134[12]).as<uint32_t>() = 0;
        *AddressOf(g_mgRenderInfo, gap134[16]).as<uint32_t>() = 0;
        *AddressOf(g_mgRenderInfo, gap134[20]).as<uint32_t>() = 0;
        *AddressOf(g_mgRenderInfo, gap134[24]).as<uint32_t>() = 0;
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
    DC_FUNCTION(0x12dd30, "MGGetAmbient__FPf", void, MGGetAmbient, (Pointer<Float> color2))
    {
        sceVu0CopyVector(color2, AddressOf(g_mgRenderInfo, ambientR));
    }

    // void MGGetPLight(float light[4][4], float color[4][4]): the parallel lights' directions and colours copied out
    // (sceVu0CopyMatrix each); s0 the colours' destination.
    DC_FUNCTION(0x12dcb0, "MGGetPLight__FPA4_fPA4_f", void, MGGetPLight, (Pointer<FMatrix> light2, Pointer<FMatrix> color2))
    {
        sceVu0CopyMatrix(light2, AddressOf(g_mgRenderInfo, lightDir00));
        sceVu0CopyMatrix(color2, AddressOf(g_mgRenderInfo, light0ColorR));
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
    DC_FUNCTION(0x183a60, "CheckEventPoint__FP14ED_EVENT_POINTf", int, CheckEventPoint, (Pointer<EdEventPoint> point2, Float now))
    {
        World &w = world();
        if (point2 && point2->used && point2->kind > 0)
        {
            int mapFlag = point2->mapFlag;
            if (mapFlag <= 0 || !EdGetMapFlag(mapFlag))
            {
                Pointer<int16_t> frame2 = point2->frame;
                if ((!frame2 || int16_t(frame2[88]) & 1) && EdCheckTime(now, point2->hourFrom, point2->hourTo))
                {
                    if (point2->kind != 2)
                        return 1;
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
                    if (mapNo >= 5)
                        return 1;
                    Pointer<CDngStatusData> dngStatusData(mapNo + CSaveData_GetDngStatus(w.saveDataPtr).address);
                    int value24 = point2->value24;
                    if (value24 <= 0 || dngStatusData->deepestFloors[0] + 1 >= value24)
                        return 1;
                }
            }
        }
        return 0;
    }

    // CDungeonMap::initalize(): it calls CDungeonParts::initalize.
    DC_FUNCTION(0x1cc490, "initalize__11CDungeonMapFv", void, CDungeonMap_initalize, (Pointer<DngMap> self))
    {
        for (int bgModel = 0; turn(bgModel < 6); bgModel++)
            self->bgModels[bgModel] = 0;
        for (int dummyModel = 0; turn(dummyModel < 3); dummyModel++)
            self->dummyModels[dummyModel] = nullptr;
        self->treasureBoxTop0 = 0;
        self->treasureBoxModel0 = 0;
        self->treasureBoxCollision = nullptr;
        self->treasureBoxTop1 = 0;
        self->treasureBoxModel1 = 0;
        self->treasureBoxCollision1 = 0;
        self->nearWaterModel = nullptr;
        for (int treasureBoxe = 0; turn(treasureBoxe < 24); treasureBoxe++)
            self->treasureBoxes[treasureBoxe].used = 0;
        for (int atlaBall = 0; turn(atlaBall < self->atlaBallCount); atlaBall++)
            self->atlaBalls[atlaBall].active = 0;
        self->bgModelCount = 0;
        self->dummyModelCount = 0;
        self->dummyCount = 0;
        for (int i = 0; turn(i < 72); i++)
            CDungeonParts_initalize(AddressOf(self, parts[i]));
        for (int cell = 0; turn(cell < 400); cell++)
        {
            self->cells[cell].part = -1;
            self->cells[cell].word08 = -1.0f;
            self->cellMarks[cell] = 0;
            self->cells[cell].word0C = 0;
        }
        for (int i = 0; turn(i < 16); i++)
            self->roomsSeen[i] = 0;
        for (int npc = 0; turn(npc < 4); npc++)
        {
            self->npcs[npc].chara.vtable->initialize(AddressOf(self, npcs[npc]));
            self->npcs[npc].setUp = 0;
            self->npcs[npc].drawCount = 0;
        }
        for (int event2 = 0; turn(event2 < 48); event2++)
        {
            self->events[event2].kind = -1;
            self->events[event2].word2C = 0;
        }
        for (int treasureBoxe = 0; turn(treasureBoxe < 24); treasureBoxe++)
        {
            self->treasureBoxes[treasureBoxe].used = 0;
            self->treasureBoxes[treasureBoxe].angle = 0.0f;
            self->treasureBoxes[treasureBoxe].itemTrap = 0;
        }
        self->treasureBoxCount = 0;
        for (int atlaBall = 0; turn(atlaBall < 8); atlaBall++)
            self->atlaBalls[atlaBall].active = 0;
        self->atlaBallCount = 0;
        int roomLink = 0;
        for (;;)
        {
            if (roomLink >= 4)
            {
                self->viewLevel = 4.0f;
                return;
            }
            loopTurned();
            self->roomLinks[roomLink].boxSet = 0;
            roomLink++;
        }
    }

    // CDungeonEventData::Set(CDungeonEvent *): it calls printf.
    DC_FUNCTION(0x1cc820, "Set__17CDungeonEventDataFP13CDungeonEvent", void, CDungeonEventData_Set, (Pointer<CDungeonEventData> self, Pointer<CDungeonEvent> event2))
    {
        if (!event2)
        {
            printf(0x29bf90 /* "******** event NULL !!\n" */, event2);
            do
            {
            } while (turn(true));
        }
        self->event = event2;
        self->word30 = event2->word28;
        self->active = event2->active;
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
    DC_FUNCTION(0x1cc8f0, "SearchPartsID__16CDungeonEventManFii", Pointer<CDungeonEvent>, CDungeonEventMan_SearchPartsID, (Pointer<CDungeonEventMan> self, int event2, int part))
    {
        int partsId;
        if (self->events[event2].used)
            partsId = self->events[event2].partsId;
        else
            partsId = -1;
        if (part == partsId)
            return AddressOf(self, events[event2]);
        return nullptr;
    }

    // CDungeonEventMan::SearchSlot(): a leaf (no calls).
    DC_FUNCTION(0x1cc940, "SearchSlot__16CDungeonEventManFv", Pointer<CDungeonEvent>, CDungeonEventMan_SearchSlot, (Pointer<CDungeonEventMan> self))
    {
        for (int event2 = 0; turn(event2 < 64); event2++)
        {
            if (!self->events[event2].used)
                return AddressOf(self, events[event2]);
        }
        return nullptr;
    }

    // CDungeonEventMan::SearchDataSwitch(int, int): it calls CDungeonEventData::Start, CDungeonEventData::Stop.
    DC_FUNCTION(0x1cc990, "SearchDataSwitch__16CDungeonEventManFii", void, CDungeonEventMan_SearchDataSwitch, (Pointer<CDungeonEventMan> self, int stackInt, int stackInt2))
    {
        for (int slot = 0; turn(slot < 96); slot++)
        {
            Pointer<CDungeonEvent> event2 = self->slots[slot].event;
            if (event2 && self->slots[slot].used && stackInt == event2->word20)
            {
                if (stackInt2)
                    CDungeonEventData_Start(AddressOf(self, slots[slot]));
                if (!stackInt2)
                    CDungeonEventData_Stop(AddressOf(self, slots[slot]));
            }
        }
    }

    // LoadMapObject(CMapParts *, char **): a leaf (no calls).
    DC_FUNCTION(0x1831c0, "LoadMapObject__FP9CMapPartsPPc", void, LoadMapObject, (Pointer<CMapParts> mapParts, int a1))
    {
    }

    // GetPosRot(CMapObject *, float *, float *): it calls sceVu0CopyVector, CFrame::SetPosition,
    // CFrame::GetWorldPosition, CFrame::GetRotation.
    DC_FUNCTION(0x1838f0, "GetPosRot__FP10CMapObjectPfPf", int, GetPosRot, (Pointer<CMapObject> mapObject, Pointer<Float> local, Pointer<FVector> vector))
    {
        Frame<0x60> frame;
        Pointer<FVector> position(frame + 0x40);
        Pointer<FVector> out(frame + 0x50);
        if (!mapObject)
            return 0;
        Pointer<CFrame> frame2 = mapObject->frames[0];
        if (!frame2)
            return 0;
        sceVu0CopyVector(position, AddressOf(mapObject, position));
        CFrame_SetPosition(frame2, position);
        local[3] = 1.0f;
        CFrame_GetWorldPosition(frame2, local, local);
        CFrame_GetRotation(frame2, out);
        vector->x = 0.0f;
        vector->y = out->y + vector->y;
        vector->z = 0.0f;
        Float y = vector->y;
        if (y > 3.141592f)
            vector->y = y - 6.283184f;
        Float y2 = vector->y;
        if (y2 < -3.141592f)
            vector->y = y2 + 6.283184f;
        return 1;
    }

    // GetNewEventPoint(ED_EVENT_POINT *, int): a leaf (no calls).
    DC_FUNCTION(0x183a10, "GetNewEventPoint__FP14ED_EVENT_POINTi", Pointer<EdEventPoint>, GetNewEventPoint, (Pointer<EdEventPoint> edEventPoint, int a1))
    {
        for (int i = 1; turn(i < a1); i++)
        {
            if (!edEventPoint[i].kind)
                return edEventPoint + i;
        }
        return nullptr;
    }

    // GetNewEventPoint(CMapParts *, EPARTS_FUNC_DATA *, ED_EVENT_POINT *, int): it calls GetNewEventPoint, printf,
    // sceVu0CopyVector, ConvertTime, CFrame::SearchFrame.
    DC_FUNCTION(0x183c40, "GetNewEventPoint__FP9CMapPartsP16EPARTS_FUNC_DATAP14ED_EVENT_POINTi", Pointer<EdEventPoint>, GetNewEventPoint2, (Pointer<CMapParts> object, Pointer<EditPartFunction> editPartFunction, Pointer<EdEventPoint> edEventPoint, int a3))
    {
        Pointer<EdEventPoint> newEventPoint = GetNewEventPoint(edEventPoint, a3);
        if (!newEventPoint)
        {
            printf(0x29b040 /* "event over!!\n" */, a3);
            return nullptr;
        }
        newEventPoint->used = 1;
        if (object->partsNo >= 0)
        {
            newEventPoint->object = 0;
            newEventPoint->partsNo = object->partsNo;
        }
        else
        {
            newEventPoint->object = object.address;
            newEventPoint->partsNo = -1;
        }
        sceVu0CopyVector(AddressOf(newEventPoint, point), AddressOf(editPartFunction, point));
        sceVu0CopyVector(AddressOf(newEventPoint, turn), AddressOf(editPartFunction, dir));
        newEventPoint->hourFrom = ConvertTime(editPartFunction->hourFrom);
        newEventPoint->hourTo = ConvertTime(editPartFunction->hourTo);
        newEventPoint->mapFlag = editPartFunction->mapFlag;
        Pointer<CFrame> frame2 = object->frames[0];
        newEventPoint->frame = nullptr;
        if (frame2)
            newEventPoint->frame = CFrame_SearchFrame(frame2, AddressOf(editPartFunction, frameName)).as<int16_t>();
        return newEventPoint;
    }

    // EdInitEventPoint(CMapParts *, short *, EPARTS_FUNC_DATA *, int, ED_EVENT_POINT *, int): it calls
    // sceVu0CopyVector, fptosi, ConvertTime, sceVu0UnitMatrix, sceVu0RotMatrixY, sceVu0ApplyMatrix, sceVu0AddVector,
    // GetNewEventPoint.
    DC_FUNCTION(0x183d50, "EdInitEventPoint__FP9CMapPartsPsP16EPARTS_FUNC_DATAiP14ED_EVENT_POINTi", int, EdInitEventPoint, (Pointer<CMapParts> object, Pointer<int16_t> a1, Pointer<EditPartFunction> editPartFunction, int functionCount, Pointer<EdEventPoint> edEventPoint, int a5))
    {
        Frame<0x130> frame;
        Pointer<FVector> vector(frame + 0xe0);
        Pointer<FMatrix> matrix(frame + 0xf0);
        for (int i = 0; turn(i < 8 && a1); i++)
        {
            int n = a1[i];
            if (n > 0 && edEventPoint[n].kind == 1)
            {
                edEventPoint[n].used = 1;
                if (object->partsNo >= 0)
                {
                    edEventPoint[n].object = 0;
                    edEventPoint[n].partsNo = object->partsNo;
                }
                else
                {
                    edEventPoint[n].object = object.address;
                    edEventPoint[n].partsNo = -1;
                }
                uint32_t n2 = 0;
                Pointer<EditPartFunction> editPartFunction2 = editPartFunction;
                int i2 = 0;
                while (turn(i2 < functionCount))
                {
                    int kind = editPartFunction2->kind;
                    if ((kind == 16 || kind == 11 || kind == 10 || kind == 2) && editPartFunction2->id == edEventPoint[n].target)
                    {
                        if (kind == 2)
                        {
                            sceVu0CopyVector(AddressOf(edEventPoint + n, point), AddressOf(editPartFunction2, point));
                            sceVu0CopyVector(AddressOf(edEventPoint + n, turn), AddressOf(editPartFunction2, dir));
                            edEventPoint[n].size.z = 10.0f;
                            edEventPoint[n].size.y = 10.0f;
                            edEventPoint[n].size.x = 10.0f;
                            edEventPoint[n].value24 = fptosi(editPartFunction2->params.x);
                            edEventPoint[n].hourFrom = ConvertTime(editPartFunction2->hourFrom);
                            edEventPoint[n].hourTo = ConvertTime(editPartFunction2->hourTo);
                            edEventPoint[n].mapFlag = editPartFunction2->mapFlag;
                            if (!n2)
                            {
                                copyBytes(vector, 0x269930, 16);
                                sceVu0UnitMatrix(matrix);
                                sceVu0RotMatrixY(matrix, matrix, edEventPoint[n].turn.y);
                                sceVu0ApplyMatrix(vector, matrix, vector);
                                sceVu0AddVector(edEventPoint.address + n * 144 + 128, vector, AddressOf(edEventPoint + n, point));
                            }
                        }
                        if (editPartFunction2->kind == 16)
                        {
                            sceVu0CopyVector(edEventPoint.address + n * 144 + 128, AddressOf(editPartFunction2, point));
                            n2 = 1;
                        }
                        if (editPartFunction2->kind == 10)
                            edEventPoint[n].side = 1;
                        if (editPartFunction2->kind == 11)
                            edEventPoint[n].side = -1;
                        int kind2 = editPartFunction2->kind;
                        if (kind2 == 10 || kind2 == 11)
                            edEventPoint[n].value20 = fptosi(editPartFunction2->params.x);
                    }
                    i2++;
                    editPartFunction2++;
                }
            }
        }
        uint32_t n = 0;
        Pointer<EditPartFunction> editPartFunction2 = editPartFunction;
        int i = 0;
        while (turn(i < functionCount))
        {
            Pointer<EdEventPoint> newEventPoint(nullptr);
            switch (int(editPartFunction2->kind))
            {
            case 17:
                newEventPoint = GetNewEventPoint2(object, editPartFunction2, edEventPoint, a5);
                if (newEventPoint)
                {
                    newEventPoint->kind = 2;
                    newEventPoint->size.z = 15.0f;
                    newEventPoint->size.y = 15.0f;
                    newEventPoint->size.x = 15.0f;
                    newEventPoint->side = fptosi(editPartFunction2->params.x);
                    newEventPoint->value20 = fptosi(editPartFunction2->params.y);
                    newEventPoint->value24 = fptosi(editPartFunction2->params.z);
                    newEventPoint->param3 = fptosi(editPartFunction2->params.w);
                }
                break;
            case 18:
                if (fptosi(editPartFunction2->params.x) > 0)
                {
                    newEventPoint = GetNewEventPoint2(object, editPartFunction2, edEventPoint, a5);
                    if (newEventPoint)
                    {
                        newEventPoint->kind = 3;
                        sceVu0CopyVector(AddressOf(newEventPoint, size), AddressOf(editPartFunction2, low));
                        newEventPoint->side = fptosi(editPartFunction2->params.x);
                        newEventPoint->value20 = fptosi(editPartFunction2->params.y);
                    }
                }
                break;
            case 19:
                newEventPoint = GetNewEventPoint2(object, editPartFunction2, edEventPoint, a5);
                if (newEventPoint)
                {
                    newEventPoint->kind = 4;
                    newEventPoint->size.z = 6.0f;
                    newEventPoint->size.y = 6.0f;
                    newEventPoint->size.x = 6.0f;
                    newEventPoint->size.w = editPartFunction2->params.x;
                    newEventPoint->side = fptosi(editPartFunction2->params.y);
                    for (int i2 = 0; turn(i2 < functionCount); i2++)
                    {
                        if (editPartFunction[i2].kind == 20 && editPartFunction[i2].id == editPartFunction2->id)
                        {
                            sceVu0CopyVector(AddressOf(newEventPoint, gap080[0]), AddressOf(editPartFunction + i2, point));
                            newEventPoint->value20 = fptosi(editPartFunction[i2].params.y);
                            break;
                        }
                    }
                }
                break;
            case 20:
                newEventPoint = GetNewEventPoint2(object, editPartFunction2, edEventPoint, a5);
                if (newEventPoint)
                {
                    newEventPoint->kind = 5;
                    newEventPoint->size.z = 6.0f;
                    newEventPoint->size.y = 6.0f;
                    newEventPoint->size.x = 6.0f;
                    newEventPoint->size.w = editPartFunction2->params.x;
                    newEventPoint->value20 = fptosi(editPartFunction2->params.y);
                    for (int i2 = 0; turn(i2 < functionCount); i2++)
                    {
                        if (editPartFunction[i2].kind == 19 && editPartFunction[i2].id == editPartFunction2->id)
                        {
                            sceVu0CopyVector(AddressOf(newEventPoint, gap080[0]), AddressOf(editPartFunction + i2, point));
                            newEventPoint->side = fptosi(editPartFunction[i2].params.y);
                            break;
                        }
                    }
                }
                break;
            }
            if (newEventPoint)
                n++;
            i++;
            editPartFunction2++;
        }
        return n;
    }

    // EdSetVillagerNextPos(CNPCharacter *, VILLAGER_INFO *, CEditGround *): it calls CNPCharacter::CheckSeq,
    // sceVu0SubVector, DistVector, CEditGround::GetParts, sceVu0AddVector, sceVu0InnerProduct, fptosi,
    // CEditGround::GetPartsBox and others.
    DC_FUNCTION(0x187710, "EdSetVillagerNextPos__FP12CNPCharacterP13VILLAGER_INFOP11CEditGround", void, EdSetVillagerNextPos, (Pointer<CNPCharacter> nPCharacter, Pointer<VillagerInfo> r5, Pointer<CEditGround> editGround))
    {
        Frame<0x310> frame;
        Pointer<EdSetVillagerNextPosFrame> edSetVillagerNextPosFrame(frame + 0x0);
        Pointer<uint8_t> bytes(frame + 0x0);
        Pointer<ArgSpills> argSpills(frame + 0xd8);
        Pointer<FVector> xyz(frame + 0xe0);
        Pointer<FVector> out2(frame + 0xf0);
        Pointer<FVector> vector(frame + 0x2d0);
        Pointer<BoxCorners> boxCorners(frame + 0x2e0);
        Pointer<FVector> seq(frame + 0x300);
        argSpills->r5 = r5;
        if (CNPCharacter_CheckSeq(nPCharacter))
            return;
        copyBlock(AddressOf(edSetVillagerNextPosFrame, dirs[0]), 0x2699f0, 64, 16);
        nPCharacter->vtable->getPositionPtr(nPCharacter, out2);
        nPCharacter->vtable->getRotationPtr(nPCharacter, xyz);
        int distance = 0;
        for (int i = 0; turn(i < 10); i++)
        {
            if (nPCharacter.address != (EdVillager + i).address)
            {
                int n = EdVillager[i].on && EdVillager[i].homeReady;
                if (n & 255 && EdVillager[i].talkVariants)
                {
                    int n2 = distance << 4;
                    int out = n2 + bytes.address + 256;
                    EdVillager[i].vtable->getPositionPtr(EdVillager + i, out);
                    int delta = n2 + bytes.address + 416;
                    sceVu0SubVector(delta, out, out2);
                    Float distVector = DistVector(delta);
                    edSetVillagerNextPosFrame->distances[distance] = distVector;
                    if (distVector <= 210.0f)
                        distance++;
                }
            }
        }
        int n = 0;
        Float y = edSetVillagerNextPosFrame->rotation.y;
        if (y >= 0.785398f && y < 2.356194f)
            n = 1;
        if (y >= 2.356194f || y < -2.356194f)
            n = 2;
        if (y >= -2.356194f && y < -0.785398f)
            n = 3;
        edSetVillagerNextPosFrame->weights[0] = 40;
        edSetVillagerNextPosFrame->weights[1] = 20;
        edSetVillagerNextPosFrame->weights[2] = 5;
        edSetVillagerNextPosFrame->weights[3] = 20;
        edSetVillagerNextPosFrame->weights[4] = 15;
        int weights = edSetVillagerNextPosFrame->weights[4];
        edSetVillagerNextPosFrame->partsHere = CEditGround_GetParts(editGround, out2->x, out2->y, out2->z);
        for (int weight = 0; turn(weight < 4); weight++)
        {
            int i = weight + n;
            if (i >= 4)
                i -= 4;
            edSetVillagerNextPosFrame->dirAddr = int(AddressOf(edSetVillagerNextPosFrame, dirs[i]).address);
            sceVu0AddVector(vector, out2, edSetVillagerNextPosFrame->dirAddr);
            int weights2 = edSetVillagerNextPosFrame->weights[weight];
            edSetVillagerNextPosFrame->weights[weight] = 0;
            edSetVillagerNextPosFrame->facing = 0;
            for (int i2 = 0; turn(i2 < distance); i2++)
            {
                if (Float(fptosi(sceVu0InnerProduct(AddressOf(edSetVillagerNextPosFrame, offsets[i2]), edSetVillagerNextPosFrame->dirAddr))) > 0.0f)
                {
                    edSetVillagerNextPosFrame->facing = 1;
                    break;
                }
            }
            if (!edSetVillagerNextPosFrame->facing)
            {
                CEditGround_GetPartsBox(editGround, boxCorners, vector->x, vector->y, vector->z);
                boxCorners->maxX += 200.0f;
                boxCorners->maxZ += 200.0f;
                boxCorners->minX -= 200.0f;
                boxCorners->minZ -= 200.0f;
                Float x = vector->x;
                if (x <= boxCorners->maxX && x >= boxCorners->minX)
                {
                    Float z = vector->z;
                    if (z <= boxCorners->maxZ && z >= boxCorners->minZ)
                    {
                        Pointer<CMapParts> parts2 = CEditGround_GetParts(editGround, x, vector->y, z);
                        if (!parts2 && CEditGround_GetAreaCode(editGround, vector->x, vector->y, vector->z) >= 0)
                        {
                            weights2 = weights2 / 5;
                            if (weights2 <= 0)
                                weights2 = 1;
                            weights += weights2;
                            edSetVillagerNextPosFrame->weights[weight] = weights2;
                        }
                        if (parts2)
                        {
                            int partsKind = parts2->partsKind;
                            if (partsKind != 1)
                            {
                                Pointer<CMapParts> partsHere = edSetVillagerNextPosFrame->partsHere;
                                if (partsHere && partsHere->partsKind != 3 && partsKind == 3)
                                {
                                    weights += weights2;
                                    edSetVillagerNextPosFrame->weights[weight] = weights2;
                                }
                            }
                            else
                            {
                                weights += weights2;
                                edSetVillagerNextPosFrame->weights[weight] = weights2;
                            }
                        }
                    }
                }
            }
        }
        for (int weight = 0; turn(weight < 5); weight++)
        {
            int weights2 = edSetVillagerNextPosFrame->weights[weight];
            int n2 = weights2 * 5;
            edSetVillagerNextPosFrame->weights[weight] = n2 * 20 / weights;
        }
        for (int weight = 1; turn(weight < 5); weight++)
            edSetVillagerNextPosFrame->weights[weight] += Element(EdSetVillagerNextPosFrame, weights, weight * 4 + bytes.address + 684);
        for (int weight = 0; turn(weight < 5); weight++)
        {
            if (!edSetVillagerNextPosFrame->weights[weight])
                edSetVillagerNextPosFrame->weights[weight] = -1;
        }
        int weights2 = rand() % 100;
        int weight;
        for (weight = 0; turn(weight < 4); weight++)
        {
            if (weights2 < edSetVillagerNextPosFrame->weights[weight])
                break;
        }
        if (weight >= 4)
        {
            CNPCharacter_SetWait(nPCharacter, 60);
            return;
        }
        int i = weight + n;
        if (i >= 4)
            i -= 4;
        sceVu0AddVector(seq, out2, AddressOf(edSetVillagerNextPosFrame, dirs[i]));
        CNPCharacter_SetSeq(nPCharacter, seq, argSpills->r5->walkSpeed);
    }

    // EdGetTime(float): it calls fptosi, EdCheckTime.
    DC_FUNCTION(0x187e60, "EdGetTime__Ff", int, EdGetTime, (Float now))
    {
        int n = fptosi(now / 3.0f);
        if (EdCheckTime(now, 11.5f, 2.5f))
            n = 0;
        if (EdCheckTime(now, 2.5f, 5.5f))
            n = 1;
        if (EdCheckTime(now, 5.5f, 8.5f))
            n = 2;
        if (EdCheckTime(now, 8.5f, 11.5f))
            return 3;
        return n;
    }

    // CDungeonMap::initSubmap(CDataAlloc2<1> *): it calls CWater::SetSize, CDungeonParts::initalize.
    DC_FUNCTION(0x1cc0f0, "initSubmap__11CDungeonMapFP14CDataAlloc2<1>", void, CDungeonMap_initSubmap, (Pointer<DngMap> self, int a1))
    {
        for (int bgModel = 0; turn(bgModel < 6); bgModel++)
            self->bgModels[bgModel] = 0;
        for (int dummyModel = 0; turn(dummyModel < 3); dummyModel++)
            self->dummyModels[dummyModel] = nullptr;
        self->treasureBoxTop0 = 0;
        self->treasureBoxModel0 = 0;
        self->treasureBoxCollision = nullptr;
        self->treasureBoxTop1 = 0;
        self->treasureBoxModel1 = 0;
        self->treasureBoxCollision1 = 0;
        self->nearWaterModel = nullptr;
        for (int treasureBoxe = 0; turn(treasureBoxe < 24); treasureBoxe++)
            self->treasureBoxes[treasureBoxe].used = 0;
        for (int atlaBall = 0; turn(atlaBall < self->atlaBallCount); atlaBall++)
            self->atlaBalls[atlaBall].active = 0;
        self->bgModelCount = 0;
        self->dummyModelCount = 0;
        self->dummyCount = 0;
        CWater_SetSize(AddressOf(self, gap080[16]), 32, 32, a1);
        for (int i = 0; turn(i < 72); i++)
            CDungeonParts_initalize(AddressOf(self, parts[i]));
        for (int cell = 0; turn(cell < 400); cell++)
        {
            self->cells[cell].part = -1;
            self->cells[cell].word08 = -1.0f;
            self->cellMarks[cell] = 0;
            self->cells[cell].word0C = 0;
        }
        for (int i = 0; turn(i < 16); i++)
            self->roomsSeen[i] = 0;
        for (int npc = 0; turn(npc < 4); npc++)
        {
            self->npcs[npc].chara.vtable->initialize(AddressOf(self, npcs[npc]));
            self->npcs[npc].setUp = 0;
            self->npcs[npc].drawCount = 0;
        }
        for (int event2 = 0; turn(event2 < 48); event2++)
        {
            self->events[event2].kind = -1;
            self->events[event2].word2C = 0;
        }
        for (int treasureBoxe = 0; turn(treasureBoxe < 24); treasureBoxe++)
        {
            self->treasureBoxes[treasureBoxe].used = 0;
            self->treasureBoxes[treasureBoxe].angle = 0.0f;
            self->treasureBoxes[treasureBoxe].itemTrap = 0;
        }
        self->treasureBoxCount = 0;
        for (int atlaBall = 0; turn(atlaBall < 8); atlaBall++)
            self->atlaBalls[atlaBall].active = 0;
        self->atlaBallCount = 0;
        for (int roomLink = 0; turn(roomLink < 4); roomLink++)
            self->roomLinks[roomLink].boxSet = 0;
    }

    // MGFlipWaitVSync(int): a leaf (no calls).
    DC_FUNCTION(0x12d6d0, "MGFlipWaitVSync__Fi", void, MGFlipWaitVSync, (int mgWaitVSync2))
    {
        world().mgWaitVSync = mgWaitVSync2;
    }

    // MGSetRenderInfo(float, float, float): it calls sceVu0UnitMatrix, sceVu0CopyMatrix.
    DC_FUNCTION(0x12d6e0, "MGSetRenderInfo__Ffff", int, MGSetRenderInfo, (Float projScaleX, Float nearDist, Float farDist))
    {
        Frame<0x60> frame;
        Pointer<FMatrix> matrix(frame + 0x20);
        Float f = farDist - nearDist;
        mgRenderInfo().projection = projScaleX;
        mgRenderInfo().projScaleX = projScaleX;
        mgRenderInfo().projScaleY = projScaleX;
        mgRenderInfo().depthScale = nearDist * farDist * Float(16699999) / f;
        mgRenderInfo().screenCenterX = 2048.0f;
        mgRenderInfo().screenCenterY = 2048.0f;
        mgRenderInfo().depthOffset = -(Float(16700000) * nearDist - 1.0f * farDist) / f;
        mgRenderInfo().nearVecX = 0.0f;
        mgRenderInfo().nearVecY = 0.0f;
        mgRenderInfo().nearDist = nearDist;
        mgRenderInfo().farVecX = 4095.9f;
        mgRenderInfo().farVecY = 4095.9f;
        mgRenderInfo().farDist = farDist;
        mgRenderInfo().nearVec2X = 0;
        mgRenderInfo().nearVec2Y = 0;
        mgRenderInfo().nearVec2Z = 0;
        mgRenderInfo().nearVec2W = mgRenderInfo().nearDist;
        mgRenderInfo().farVec2X = 4095.9f;
        mgRenderInfo().farVec2Y = 4095.9f;
        mgRenderInfo().farVec2Z = 0;
        mgRenderInfo().farVec2W = mgRenderInfo().farDist;
        sceVu0UnitMatrix(matrix);
        Float nearDist2 = mgRenderInfo().nearDist;
        Float farDist2 = mgRenderInfo().farDist;
        Float projScaleX2 = mgRenderInfo().projScaleX;
        Float f2 = Float(2047) * nearDist2 / projScaleX2;
        Float m00 = 2.0f * nearDist2 / (f2 + f2);
        matrix->m00 = m00;
        matrix->m11 = m00;
        Float f3 = farDist2 - nearDist2;
        matrix->m22 = (farDist2 + nearDist2) / f3;
        matrix->m32 = -2.0f * (farDist2 * nearDist2) / f3;
        matrix->m23 = 1.0f;
        matrix->m33 = 0.0f;
        sceVu0CopyMatrix(AddressOf(g_mgRenderInfo, gap230[0]), matrix);
        sceVu0UnitMatrix(AddressOf(g_mgRenderInfo, screen00));
        Float screen00 = f2 * (projScaleX2 * 1.0f) / nearDist2;
        mgRenderInfo().screen00 = screen00;
        mgRenderInfo().screen11 = screen00;
        mgRenderInfo().screen22 = (-Float(16700000) + 1.0f) / 2.0f;
        mgRenderInfo().screen32 = 8350000.5f;
        mgRenderInfo().screen30 = 2048.0f;
        mgRenderInfo().screen31 = 2048.0f;
        mgRenderInfo().screen33 = 1.0f;
        return (GlobalDataBuffer + (GlobalDataBuffer + (GlobalDataBuffer + (GlobalDataBuffer + (GlobalDataBuffer + (GlobalDataBuffer + (GlobalDataBuffer + (GlobalDataBuffer + (GlobalDataBuffer + (GlobalDataBuffer + 0x1c1b00).address).address).address).address).address).address).address).address).address).address;
    }

    // MGSetProjection(float): it calls MGSetRenderInfo.
    DC_FUNCTION(0x12d960, "MGSetProjection__Ff", int, MGSetProjection, (Float projScaleX))
    {
        return MGSetRenderInfo(projScaleX, mgRenderInfo().nearDist, mgRenderInfo().farDist);
    }

    // MGGetProjection(): a leaf (no calls).
    DC_FUNCTION(0x12d990, "MGGetProjection__Fv", Float, MGGetProjection, ())
    {
        return mgRenderInfo().projection;
    }

    // MGSetViewMatrix_sub(float (*)[4], float, float): it calls sceVu0CopyMatrix, sceVu0UnitMatrix, MulMatrix,
    // sceVu0Normalize, atan2f, sqrtf.
    DC_FUNCTION(0x12dd60, "MGSetViewMatrix_sub__FPA4_fff", void, MGSetViewMatrix_sub, (Pointer<FMatrix> matrix, Float m00, Float m11))
    {
        Frame<0x100> frame;
        Pointer<FMatrix> matrix2(frame + 0x60);
        Pointer<FMatrix> matrix3(frame + 0xa0);
        Pointer<FVector> direction(frame + 0xe0);
        Pointer<FVector> direction2(frame + 0xf0);
        sceVu0CopyMatrix(AddressOf(g_mgRenderInfo, gap004[140]), matrix);
        mgRenderInfo().eyeX = matrix->m30;
        mgRenderInfo().eyeY = matrix->m31;
        mgRenderInfo().eyeZ = matrix->m32;
        mgRenderInfo().eyeW = 0;
        sceVu0UnitMatrix(matrix2);
        matrix2->m00 = m00;
        matrix2->m11 = m11;
        MulMatrix(AddressOf(g_mgRenderInfo, gap004[12]), matrix2, matrix);
        sceVu0UnitMatrix(matrix3);
        Float projScaleX = mgRenderInfo().projScaleX;
        matrix3->m11 = projScaleX;
        matrix3->m00 = projScaleX;
        matrix3->m22 = mgRenderInfo().depthOffset;
        matrix3->m33 = 0.0f;
        matrix3->m21 = 2048.0f;
        matrix3->m20 = 2048.0f;
        matrix3->m23 = 1.0f;
        matrix3->m32 = mgRenderInfo().depthScale;
        MulMatrix(AddressOf(g_mgRenderInfo, gap0BC[20]), matrix3, AddressOf(g_mgRenderInfo, gap004[12]));
        sceVu0CopyMatrix(AddressOf(g_mgRenderInfo, gap004[76]), matrix3);
        direction->x = -mgRenderInfo().viewMat02;
        direction->y = -mgRenderInfo().viewMat12;
        direction->z = -mgRenderInfo().viewMat22;
        direction->w = 0.0f;
        *direction2 = {direction->x, 0.0f, direction->z, 0.0f};
        sceVu0Normalize(direction2, direction2);
        mgRenderInfo().cameraYaw = atan2f(direction2->x, direction2->z);
        Float x = direction->x;
        Float z = direction->z;
        Float f = sqrtf(x * x + z * z);
        mgRenderInfo().cameraPitch = -atan2f(direction->y, f);
        direction->w = 0.0f;
        sceVu0Normalize(direction, direction);
    }

    // MGSetViewMatrix(float (*)[4]): it calls MGSetViewMatrix_sub.
    DC_FUNCTION(0x12df70, "MGSetViewMatrix__FPA4_f", void, MGSetViewMatrix, (Pointer<FMatrix> matrix))
    {
        MGSetViewMatrix_sub(matrix, 1.0f, 0.47f);
    }

    // MGSetViewMatrix(float (*)[4], float *): it calls MGSetViewMatrix, sceVu0CopyVector.
    DC_FUNCTION(0x12dfa0, "MGSetViewMatrix__FPA4_fPf", void, MGSetViewMatrix2, (Pointer<FMatrix> matrix, Pointer<FVector> vector))
    {
        MGSetViewMatrix(matrix);
        sceVu0CopyVector(AddressOf(g_mgRenderInfo, gap1F0[0]), vector);
        mgRenderInfo().eyeX = vector->x;
        mgRenderInfo().eyeY = vector->y;
        mgRenderInfo().eyeZ = vector->z;
        mgRenderInfo().eyeW = 0;
    }

    // MGSetFogParm(float, float, unsigned char, unsigned char, unsigned char, float, float): a leaf (no calls).
    DC_FUNCTION(0x12e010, "MGSetFogParm__FffUcUcUcff", void, MGSetFogParm, (Float fogNear, Float fogFar, int fogR, int fogG, int fogB, Float fogMin, Float fogMax))
    {
        mgRenderInfo().fogMin = fogMin;
        mgRenderInfo().fogMax = fogMax;
        Float f = fogMin - fogMax;
        Float f2 = fogFar - fogNear;
        mgRenderInfo().fogOffset = (fogMin + fogMax + f * (fogFar + fogNear) / f2) / 2.0f;
        mgRenderInfo().fogScale = -fogFar * fogNear * f / f2;
        mgRenderInfo().fogR = fogR;
        mgRenderInfo().fogG = fogG;
        mgRenderInfo().fogB = fogB;
    }

    // MGSetBGColor(float, float, float, float): a leaf (no calls).
    DC_FUNCTION(0x12e090, "MGSetBGColor__Fffff", void, MGSetBGColor2, (Float red, Float green, Float blue, Float alpha))
    {
        World &w = world();
        if (red < 0.0f && green < 0.0f && blue < 0.0f && alpha < 0.0f)
            w.mgClearBackFlag = 0;
        else
            w.mgClearBackFlag = 1;
        if (red < 0.0f)
            red = 0.0f;
        if (green < 0.0f)
            green = 0.0f;
        if (blue < 0.0f)
            blue = 0.0f;
        if (alpha < 0.0f)
            alpha = 0.0f;
        if (red > 255.0f)
            red = 255.0f;
        if (green > 255.0f)
            green = 255.0f;
        if (blue > 255.0f)
            blue = 255.0f;
        if (alpha > 255.0f)
            alpha = 255.0f;
        mgBackColor().red = red;
        mgBackColor().green = green;
        mgBackColor().blue = blue;
        mgBackColor().alpha = alpha;
    }

    // MGSetBGColor(float *): it calls MGSetBGColor.
    DC_FUNCTION(0x12e210, "MGSetBGColor__FPf", void, MGSetBGColor, (Pointer<FVector> vector))
    {
        MGSetBGColor2(vector->x, vector->y, vector->z, vector->w);
    }

    // MGGetBGColor(float *): it calls sceVu0CopyVector.
    DC_FUNCTION(0x12e240, "MGGetBGColor__FPf", void, MGGetBGColor, (Pointer<Float> a0))
    {
        sceVu0CopyVector(a0, g_mgBackColor);
    }

    // MGScisioringForce(int): a leaf (no calls).
    DC_FUNCTION(0x12e270, "MGScisioringForce__Fi", void, MGScisioringForce, (int scissorForce))
    {
        mgRenderInfo().scissorForce = scissorForce;
    }

    // MGRotTransPers(int *, float *, int): it calls sceVu0ApplyMatrix, fptosi.
    DC_FUNCTION(0x12e290, "MGRotTransPers__FPiPfi", int, MGRotTransPers, (Pointer<int> out, Pointer<Float> a1, int a2))
    {
        Frame<0x80> frame;
        Pointer<FVector> vector(frame + 0x70);
        int flag = 1;
        sceVu0ApplyMatrix(vector, AddressOf(g_mgRenderInfo, gap004[12]), a1);
        if (vector->z < 1.0f)
        {
            flag = 0;
            vector->z = 1.0f;
        }
        Float z = 1.0f / vector->z;
        vector->x *= z;
        vector->y *= z;
        vector->x *= mgRenderInfo().projScaleX;
        vector->y *= mgRenderInfo().projScaleY;
        vector->z = z * mgRenderInfo().depthScale;
        vector->x += mgRenderInfo().screenCenterX;
        vector->y += mgRenderInfo().screenCenterY;
        vector->z += mgRenderInfo().depthOffset;
        *out = fptosi(16.0f * vector->x);
        out[1] = fptosi(16.0f * vector->y);
        out[2] = fptosi(vector->z);
        if (a2)
        {
            Float f = mgRenderInfo().fogOffset + mgRenderInfo().fogScale * z;
            Float fogMin = mgRenderInfo().fogMin;
            if (fogMin > f)
                f = fogMin;
            Float fogMax = mgRenderInfo().fogMax;
            if (fogMax < f)
                f = fogMax;
            out[3] = fptosi(f);
        }
        Float x = vector->x;
        if (x >= 0.0f)
        {
            Float y = vector->y;
            if (y >= 0.0f && x <= Float(4095) && y <= Float(4095))
                return flag;
        }
        return 0;
    }

    // MGRotTransPers2D(int *, float *, int): it calls sceVu0ApplyMatrix, fptosi.
    DC_FUNCTION(0x12e4e0, "MGRotTransPers2D__FPiPfi", int, MGRotTransPers2D, (Pointer<int> a0, Pointer<Float> a1, int a2))
    {
        Frame<0x80> frame;
        Pointer<FVector> vector(frame + 0x70);
        int flag = 1;
        sceVu0ApplyMatrix(vector, AddressOf(g_mgRenderInfo, gap004[12]), a1);
        if (vector->z < 1.0f)
        {
            flag = 0;
            vector->z = 1.0f;
        }
        Float z = 1.0f / vector->z;
        vector->x *= z;
        vector->y *= 2.0f * z;
        vector->x *= mgRenderInfo().projScaleX;
        vector->y *= mgRenderInfo().projScaleY;
        vector->z = z * mgRenderInfo().depthScale;
        vector->x += mgRenderInfo().screenCenterX;
        vector->y += mgRenderInfo().screenCenterY;
        vector->z += mgRenderInfo().depthOffset;
        *a0 = fptosi(vector->x);
        a0[1] = fptosi(vector->y);
        a0[2] = fptosi(vector->z);
        if (a2)
        {
            Float f = mgRenderInfo().fogOffset + mgRenderInfo().fogScale * z;
            Float fogMin = mgRenderInfo().fogMin;
            if (fogMin > f)
                f = fogMin;
            Float fogMax = mgRenderInfo().fogMax;
            if (fogMax < f)
                f = fogMax;
            a0[3] = fptosi(f);
        }
        Float x = vector->x;
        if (x >= 0.0f)
        {
            Float y = vector->y;
            if (y < 0.0f || x > Float(4095) || y > Float(4095))
                flag = 0;
        }
        else
            flag = 0;
        *a0 -= 1728;
        a0[1] -= 1824;
        return flag;
    }

    // MGRotTransPers3DSprite(int *, int *, float *, float, float, int): a leaf (no calls).
    DC_FUNCTION(0x12e740, "MGRotTransPers3DSprite__FPiPiPfffi", int, MGRotTransPers3DSprite, (Pointer<int> a0, Pointer<int> a1, Pointer<Float> pos, Float a3, Float a4, int a5))
    {
        Frame<0x20> frame;
        Pointer<uint32_t> values(frame + 0x0);
        Pointer<uint32_t> values2(frame + 0x10);
        R5900Context *ctx = g_machine.ctx;
        auto &vf = ctx->vu0_vf;
        auto &acc = ctx->vu0_acc;
        values[0] = (0.5f * a3 * mgRenderInfo().projScaleX).bits;
        values[1] = (0.5f * a4 * mgRenderInfo().projScaleY).bits;
        int n;
        if (!a5)
        {
            loadVector(vf[1], AddressOf(g_mgRenderInfo, gap0BC[20]).address);
            loadVector(vf[2], AddressOf(g_mgRenderInfo, gap0BC[36]).address);
            loadVector(vf[3], AddressOf(g_mgRenderInfo, gap0BC[52]).address);
            loadVector(vf[4], AddressOf(g_mgRenderInfo, gap0BC[68]).address);
            loadVector(vf[5], pos.address);
            loadVector(vf[6], values.address);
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
            storeVector(vf[11], a0.address);
            storeVector(vf[12], a1.address);
            n = !n2;
        }
        else
        {
            copyBytes(values2, 0x250b60, 16);
            values2[0] = mgRenderInfo().fogOffset.bits;
            values2[1] = mgRenderInfo().fogMax.bits;
            values2[2] = mgRenderInfo().fogMin.bits;
            values2[3] = mgRenderInfo().fogScale.bits;
            loadVector(vf[1], AddressOf(g_mgRenderInfo, gap0BC[20]).address);
            loadVector(vf[2], AddressOf(g_mgRenderInfo, gap0BC[36]).address);
            loadVector(vf[3], AddressOf(g_mgRenderInfo, gap0BC[52]).address);
            loadVector(vf[4], AddressOf(g_mgRenderInfo, gap0BC[68]).address);
            loadVector(vf[5], pos.address);
            loadVector(vf[6], values.address);
            loadVector(vf[7], values2.address);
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
            storeVector(vf[11], a0.address);
            storeVector(vf[12], a1.address);
            n = !n2;
        }
        if (!n)
            return 0;
        return n;
    }

    // MGCalcColor(float *, float *): a leaf (no calls).
    DC_FUNCTION(0x12e990, "MGCalcColor__FPfPf", void, MGCalcColor, (Pointer<Float> out, Pointer<Float> a1))
    {
        R5900Context *ctx = g_machine.ctx;
        auto &vf = ctx->vu0_vf;
        auto &acc = ctx->vu0_acc;
        *out = 255.0f;
        loadVector(vf[20], out.address);
        loadVector(vf[10], a1.address);
        loadVector(vf[1], AddressOf(g_mgRenderInfo, lightDir00).address);
        loadVector(vf[2], AddressOf(g_mgRenderInfo, lightDir10).address);
        loadVector(vf[3], AddressOf(g_mgRenderInfo, lightDir20).address);
        loadVector(vf[5], AddressOf(g_mgRenderInfo, light0ColorR).address);
        loadVector(vf[6], AddressOf(g_mgRenderInfo, gap15C[4]).address);
        loadVector(vf[7], AddressOf(g_mgRenderInfo, gap15C[20]).address);
        loadVector(vf[8], AddressOf(g_mgRenderInfo, gap15C[36]).address);
        loadVector(vf[9], AddressOf(g_mgRenderInfo, ambientR).address);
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
        storeVector(vf[14], out.address);
    }

    // MGClipBox(CBoxVu0 *): it calls MGClipVertex.
    DC_FUNCTION(0x12ec80, "MGClipBox__FP7CBoxVu0", int, MGClipBox, (int r4))
    {
        Frame<0xc0> frame;
        Pointer<MGClipBoxFrame> mGClipBoxFrame(frame + 0x0);
        Pointer<FVector> vector(frame + 0x30);
        Pointer<ArgSpills> argSpills(frame + 0xb4);
        mGClipBoxFrame->ends[0] = Pointer<FVector>(r4 + 16);
        argSpills->r4 = r4;
        int n = 63;
        for (int corner = 0; turn(corner < 8); corner++)
        {
            mGClipBoxFrame->corners[corner].w = 1.0f;
            vector[corner].x = mGClipBoxFrame->ends[corner & 1]->x;
            mGClipBoxFrame->corners[corner].y = mGClipBoxFrame->ends[(corner & 2) != 0]->y;
            mGClipBoxFrame->corners[corner].z = mGClipBoxFrame->ends[(corner & 4) != 0]->z;
            int mGClipVertex = MGClipVertex(vector + corner);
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
    DC_FUNCTION(0x1837a0, "CopyCMapParts__FP9CMapPartsP9CMapPartsP14CDataAlloc2<1>", void, CopyCMapParts, (Pointer<CMapParts> mapParts, Pointer<CMapParts> mapParts2, int dataAlloc))
    {
        for (int frame2 = 0; turn(frame2 < 4); frame2++)
            CObjectFrame_SetFrame(mapParts, CopyFrameVu1(mapParts2->frames[frame2], dataAlloc), frame2);
        mapParts->collisionFrame = CopyFrame(CMapObject_GetCollisionFrame(mapParts2), dataAlloc);
        mapParts->extraModelA = CopyFrameVu1(mapParts2->extraModelA, dataAlloc).as<CFrameVu1>();
        mapParts->extraModelB = CopyFrameVu1(mapParts2->extraModelB, dataAlloc).as<CFrameVu1>();
        Pointer<CFrame> collisionFrame2 = mapParts2->collisionFrame2;
        Pointer<CFrame> collisionFrame22;
        if (!collisionFrame2)
            collisionFrame22 = nullptr;
        else
        {
            CFrame_SetPosition2(collisionFrame2, mapParts2->positionX, mapParts2->positionY, mapParts2->positionZ);
            CFrame_SetRotation(mapParts2->collisionFrame2, mapParts2->rotationX, mapParts2->rotationY, mapParts2->rotationZ);
            collisionFrame22 = mapParts2->collisionFrame2;
        }
        mapParts->collisionFrame2 = CopyFrame(collisionFrame22, dataAlloc);
        mapParts->subFrame = CopyFrameVu1(mapParts2->subFrame, dataAlloc);
    }

    // C3DSprite::C3DSprite(): it calls C3DSprite::Initialize.
    DC_FUNCTION(0x183760, "__ct__9C3DSpriteFv", Pointer<C3DSprite>, C3DSprite_construct, (Pointer<C3DSprite> self))
    {
        self->texRectH = 0;
        self->texRectW = 0;
        self->texRectY = 0;
        self->texRectX = 0;
        C3DSprite_Initialize(self);
        return self;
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
        Pointer<uint64_t> value(frame + 0x28);
        mgWindowRect().x = 0;
        mgWindowRect().y = 0;
        mgWindowRect().width = 640;
        mgWindowRect().height = 224;
        int vif1Packet = GetVif1Packet();
        sceVif1PkCnt(vif1Packet, 0);
        sceVif1PkOpenDirectCode(vif1Packet, 0);
        sceVif1PkOpenGifTag(vif1Packet, *g_GiftagAD.as<Quad>());
        sceVif1PkAddGsAD(vif1Packet, 64, *value);
        sceVif1PkCloseGifTag(vif1Packet);
        sceVif1PkCloseDirectCode(vif1Packet);
    }
    DC_REPLACED(0x12d9a0);

    // MGSetWindowRect(CRect<i>): it calls GetVif1Packet, sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag,
    // sceVif1PkAddGsAD, sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode.
    DC_FUNCTION(0x12dae0, "MGSetWindowRect__F8CRect<i>", void, MGSetWindowRect2, (Pointer<IntRect> intRect))
    {
        Frame<0x50> frame;
        Pointer<Quad> values(frame + 0x20);
        values[1] = *intRect.as<Quad>();
        values[0] = values[1];
        *g_mgWindowRect.as<Quad>() = values[1];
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
    DC_FUNCTION(0x12ea40, "MGClipVertex__FPf", int, MGClipVertex, (Pointer<Float> a0))
    {
        Frame<0x30> frame;
        Pointer<FVector> vector(frame + 0x20);
        int n = 0;
        sceVu0ApplyMatrix(vector, AddressOf(g_mgRenderInfo, gap0BC[20]), a0);
        if (0.0f == vector->w)
            vector->w = 1.0f;
        Float w = 1.0f / vector->w;
        vector->x *= w;
        vector->y *= w;
        Float w2 = vector->w;
        if (w2 < mgRenderInfo().nearDist)
            n = 32;
        if (w2 > mgRenderInfo().farDist)
            n = n | 16;
        if (w2 <= 0.0f)
        {
            Float f = vector->y - mgRenderInfo().screenCenterY;
            if (f > -112.0f)
                n = n | 8;
            if (f < 112.0f)
                n = n | 4;
            Float f2 = vector->x - mgRenderInfo().screenCenterX;
            if (f2 > -320.0f)
                n = n | 2;
            if (f2 < 320.0f)
                return n | 1;
            return n;
        }
        Float f = vector->y - mgRenderInfo().screenCenterY;
        if (f < -112.0f)
            n = n | 8;
        if (f > 112.0f)
            n = n | 4;
        Float f2 = vector->x - mgRenderInfo().screenCenterX;
        if (f2 < -320.0f)
            n = n | 2;
        if (f2 <= 320.0f)
            return n;
        return n | 1;
    }
    DC_REPLACED(0x12ea40);

    // MGDraw(CFrame *): it calls sceVif1PkTerminate, sceVif1PkReserve.
    DC_FUNCTION(0x12ed80, "MGDraw__FP6CFrame", void, MGDraw, (Pointer<CFrame> frame2))
    {
        if (!frame2)
            return;
        sceVif1PkTerminate(*g_Vif1Packet);
        int drawVu = frame2->vtable->drawVu1(frame2, *Pointer<uint32_t>(*g_Vif1Packet), g_mgRenderInfo);
        sceVif1PkReserve(*g_Vif1Packet, drawVu);
    }
    DC_REPLACED(0x12ed80);

    // MGSetGsTEST(sceGsTest *): it calls GetVif1Packet, sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag,
    // sceVif1PkAddGsAD, sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode.
    DC_FUNCTION(0x12edf0, "MGSetGsTEST__FP9sceGsTest", void, MGSetGsTEST, (Pointer<GsTestReg> gsTestReg))
    {
        int vif1Packet = GetVif1Packet();
        sceVif1PkCnt(vif1Packet, 0);
        sceVif1PkOpenDirectCode(vif1Packet, 0);
        sceVif1PkOpenGifTag(vif1Packet, *g_GiftagAD.as<Quad>());
        if (gsTestReg)
            sceVif1PkAddGsAD(vif1Packet, 71, gsTestReg->value);
        else
            sceVif1PkAddGsAD(vif1Packet, 71, *mgPixelTest);
        sceVif1PkCloseGifTag(vif1Packet);
        sceVif1PkCloseDirectCode(vif1Packet);
    }
    DC_REPLACED(0x12edf0);

    // MGSetGsZBUF(sceGsZbuf *): it calls GetVif1Packet, sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag,
    // sceVif1PkAddGsAD, sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode.
    DC_FUNCTION(0x12eec0, "MGSetGsZBUF__FP9sceGsZbuf", int, MGSetGsZBUF, (Pointer<GsZbufReg> gsZbufReg))
    {
        int vif1Packet = GetVif1Packet();
        sceVif1PkCnt(vif1Packet, 0);
        sceVif1PkOpenDirectCode(vif1Packet, 0);
        sceVif1PkOpenGifTag(vif1Packet, *g_GiftagAD.as<Quad>());
        if (gsZbufReg)
            sceVif1PkAddGsAD(vif1Packet, 78, gsZbufReg->value);
        else
            sceVif1PkAddGsAD(vif1Packet, 78, *mgZBuffer);
        sceVif1PkCloseGifTag(vif1Packet);
        return sceVif1PkCloseDirectCode(vif1Packet);
    }
    DC_REPLACED(0x12eec0);

    // MGSetGsALPHA(sceGsAlpha *): it calls GetVif1Packet, sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag,
    // sceVif1PkAddGsAD, sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode.
    DC_FUNCTION(0x12ef90, "MGSetGsALPHA__FP10sceGsAlpha", void, MGSetGsALPHA, (Pointer<GsAlphaReg> gsAlphaReg))
    {
        int vif1Packet = GetVif1Packet();
        sceVif1PkCnt(vif1Packet, 0);
        sceVif1PkOpenDirectCode(vif1Packet, 0);
        sceVif1PkOpenGifTag(vif1Packet, *g_GiftagAD.as<Quad>());
        if (gsAlphaReg)
            sceVif1PkAddGsAD(vif1Packet, 66, gsAlphaReg->value);
        else
            sceVif1PkAddGsAD(vif1Packet, 66, *mgAlpha);
        sceVif1PkCloseGifTag(vif1Packet);
        sceVif1PkCloseDirectCode(vif1Packet);
    }
    DC_REPLACED(0x12ef90);

    // MGSetGsTEXA(sceGsTexa *): it calls GetVif1Packet, sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag,
    // sceVif1PkAddGsAD, sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode.
    DC_FUNCTION(0x12f060, "MGSetGsTEXA__FP9sceGsTexa", void, MGSetGsTEXA, (Pointer<GsTexaReg> gsTexaReg))
    {
        int vif1Packet = GetVif1Packet();
        sceVif1PkCnt(vif1Packet, 0);
        sceVif1PkOpenDirectCode(vif1Packet, 0);
        sceVif1PkOpenGifTag(vif1Packet, *g_GiftagAD.as<Quad>());
        if (gsTexaReg)
            sceVif1PkAddGsAD(vif1Packet, 59, gsTexaReg->value);
        else
            sceVif1PkAddGsAD(vif1Packet, 59, *mgTexa);
        sceVif1PkCloseGifTag(vif1Packet);
        sceVif1PkCloseDirectCode(vif1Packet);
    }
    DC_REPLACED(0x12f060);

    // MGGetFBuffTex(sceGsTex0 *): a leaf (no calls).
    DC_FUNCTION(0x12f130, "MGGetFBuffTex__FP9sceGsTex0", void, MGGetFBuffTex, (Pointer<GsTex0Reg> gsTex0Reg))
    {
        int n;
        if (*DBuffID)
            n = AddressOf(g_mgDBuff, gap104[76]).address;
        else
            n = AddressOf(g_mgDBuff, gap000[96]).address;
        gsTex0Reg->value = (uint64_t(*Pointer<uint8_t>(n + 3) & 63) << 20) | ((uint64_t(*Pointer<uint8_t>(n + 2) & 63) << 14) | uint64_t((*Pointer<uint16_t>(n) & 511) << 5)) | 0x228000000;
    }
    DC_REPLACED(0x12f130);

    // MGGetFBuffBackTex(sceGsTex0 *): a leaf (no calls).
    DC_FUNCTION(0x12f1a0, "MGGetFBuffBackTex__FP9sceGsTex0", void, MGGetFBuffBackTex, (Pointer<GsTex0Reg> gsTex0Reg))
    {
        int n;
        if (*DBuffID)
            n = AddressOf(g_mgDBuff, gap000[96]).address;
        else
            n = AddressOf(g_mgDBuff, gap104[76]).address;
        gsTex0Reg->value = (uint64_t(*Pointer<uint8_t>(n + 3) & 63) << 20) | ((uint64_t(*Pointer<uint8_t>(n + 2) & 63) << 14) | uint64_t((*Pointer<uint16_t>(n) & 511) << 5)) | 0x228000000;
    }
    DC_REPLACED(0x12f1a0);

    // MGMoveImage(sceGsTex0 *, const CRect<i> &, sceGsTex0 *, int, int, int): it calls sceVif1PkCnt,
    // sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag, sceVif1PkAddGsAD, sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode.
    DC_FUNCTION(0x12f210, "MGMoveImage__FP9sceGsTex0RC8CRect<i>P9sceGsTex0iii", void, MGMoveImage, (Pointer<GsTex0Reg> gsTex0Reg, Pointer<IntRect> intRect, Pointer<GsTex0Reg> gsTex0Reg2, int dstX, int dstY, int a5))
    {
        int vif1Packet = *g_Vif1Packet;
        sceVif1PkCnt(vif1Packet, 0);
        sceVif1PkOpenDirectCode(vif1Packet, 0);
        sceVif1PkOpenGifTag(vif1Packet, *g_GiftagAD.as<Quad>());
        uint64_t n = (uint64_t(uint16_t(gsTex0Reg2->value) & 16383) << 32) | ((((uint64_t(*Pointer<uint16_t>(gsTex0Reg.address + 2)) << 54) >> 58) << 24) | (uint64_t(uint16_t(gsTex0Reg->value) & 16383) | (((gsTex0Reg->value << 44) >> 58) << 16)));
        sceVif1PkAddGsAD(vif1Packet, 80, (((uint64_t(*Pointer<uint16_t>(gsTex0Reg2.address + 2)) << 54) >> 58) << 56) | ((((gsTex0Reg2->value << 44) >> 58) << 48) | n));
        sceVif1PkAddGsAD(vif1Packet, 81, (uint64_t(a5) << 59) | ((uint64_t(dstY) << 48) | ((uint64_t(dstX) << 32) | (uint64_t(intRect->x) | (uint64_t(intRect->y) << 16)))));
        sceVif1PkAddGsAD(vif1Packet, 82, uint64_t(intRect->w) | (uint64_t(intRect->h) << 32));
        sceVif1PkAddGsAD(vif1Packet, 83, 2);
        sceVif1PkCloseGifTag(vif1Packet);
        sceVif1PkCloseDirectCode(vif1Packet);
        sceVif1PkCnt(vif1Packet, 0);
        sceVif1PkOpenDirectCode(vif1Packet, 0);
        sceVif1PkOpenGifTag(vif1Packet, *g_GiftagAD.as<Quad>());
        sceVif1PkAddGsAD(vif1Packet, 63, 0);
        sceVif1PkCloseGifTag(vif1Packet);
        sceVif1PkCloseDirectCode(vif1Packet);
    }
    DC_REPLACED(0x12f210);

    // MGStretchMoveImage(sceGsTex0 *, const CRect<i> &, sceGsTex0 *, const CRect<i> &): it calls GetVif1Packet,
    // MGGetFBuffTex, sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag, sceVif1PkAddGsAD,
    // sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode.
    DC_FUNCTION(0x12f430, "MGStretchMoveImage__FP9sceGsTex0RC8CRect<i>P9sceGsTex0RC8CRect<i>", void, MGStretchMoveImage, (Pointer<GsTex0Reg> gsTex0Reg, Pointer<IntRect> intRect, Pointer<GsTex0Reg> gsTex0Reg2, Pointer<IntRect> intRect2))
    {
        Frame<0x90> frame;
        Pointer<GsTex0Reg> gsTex0Reg3(frame + 0x60);
        Pointer<GsTestFields> gsTestFields(frame + 0x68);
        Pointer<GsTexaFields> gsTexaFields(frame + 0x70);
        Pointer<GsTex1Fields> gsTex1Fields(frame + 0x78);
        Pointer<GsAlphaFields> gsAlphaFields(frame + 0x80);
        Pointer<GsZbufFields> gsZbufFields(frame + 0x88);
        Pointer<uint64_t> values(frame + 0x88);
        int vif1Packet = GetVif1Packet();
        MGGetFBuffTex(gsTex0Reg3);
        sceVif1PkCnt(vif1Packet, 0);
        sceVif1PkOpenDirectCode(vif1Packet, 0);
        sceVif1PkOpenGifTag(vif1Packet, *g_GiftagAD.as<Quad>());
        copyBytes(gsTestFields, mgPixelTest, 8);
        gsTestFields->alphaTest &= -2;
        gsTestFields->alphaFail &= -65;
        gsTestFields->depthTest = (gsTestFields->depthTest & -2) | 1;
        gsTestFields->depthTest = (gsTestFields->depthTest & -7) | 2;
        copyBytes(gsTexaFields, mgTexa, 8);
        gsTexaFields->mode = (gsTexaFields->mode & -129) | 128;
        gsTexaFields->alpha0 = 128;
        copyBytes(gsTex1Fields, mgTEX1Env, 8);
        gsTex1Fields->filter = (gsTex1Fields->filter & -449) | 64;
        copyBytes(gsAlphaFields, mgAlpha, 8);
        gsAlphaFields->blend = (gsAlphaFields->blend & -4) | 2;
        gsAlphaFields->blend = (gsAlphaFields->blend & -13) | 8;
        gsAlphaFields->blend = (gsAlphaFields->blend & -49) | 32;
        gsAlphaFields->blend &= -193;
        copyBytes(values, mgZBuffer, 8);
        gsZbufFields->mask = (gsZbufFields->mask & -2) | 1;
        sceVif1PkAddGsAD(*g_Vif1Packet, 63, 0);
        sceVif1PkAddGsAD(vif1Packet, 71, *gsTestFields.as<uint64_t>());
        sceVif1PkAddGsAD(vif1Packet, 6, gsTex0Reg->value);
        sceVif1PkAddGsAD(vif1Packet, 20, *gsTex1Fields.as<uint64_t>());
        sceVif1PkAddGsAD(vif1Packet, 59, *gsTexaFields.as<uint64_t>());
        sceVif1PkAddGsAD(vif1Packet, 66, *gsAlphaFields.as<uint64_t>());
        sceVif1PkAddGsAD(vif1Packet, 78, values[0]);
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
        sceVif1PkAddGsAD(vif1Packet, 76, (((uint64_t(*Pointer<uint16_t>(gsTex0Reg2.address + 2)) << 54) >> 58) << 24) | (uint64_t((uint16_t(gsTex0Reg2->value) & 16383) >> 5) | (((gsTex0Reg2->value << 44) >> 58) << 16)));
        sceVif1PkAddGsAD(vif1Packet, 0, 342);
        sceVif1PkAddGsAD(vif1Packet, 1, 0x80808080);
        sceVif1PkAddGsAD(vif1Packet, 3, uint64_t(intRect->x) | (uint64_t(intRect->y) << 16));
        sceVif1PkAddGsAD(vif1Packet, 4, uint64_t(int(intRect2->x + 27648 + *dx)) | (uint64_t(intRect2->y + 30976 + n) << 16));
        sceVif1PkAddGsAD(vif1Packet, 3, uint64_t(intRect->x + intRect->w) | (uint64_t(intRect->y + intRect->h) << 16));
        sceVif1PkAddGsAD(vif1Packet, 4, uint64_t(int(*dx + (intRect2->x + 27648 + intRect2->w))) | (uint64_t(n + (intRect2->y + intRect2->h + 30976)) << 16));
        sceVif1PkAddGsAD(*g_Vif1Packet, 63, 0);
        sceVif1PkAddGsAD(vif1Packet, 76, (((uint64_t(*Pointer<uint16_t>(frame + 0x62)) << 54) >> 58) << 24) | (uint64_t((*gsTex0Reg3.as<uint16_t>() & 16383) >> 5) | (((gsTex0Reg3->value << 44) >> 58) << 16)));
        sceVif1PkAddGsAD(vif1Packet, 71, *mgPixelTest);
        sceVif1PkAddGsAD(vif1Packet, 71, *mgPixelTest);
        sceVif1PkAddGsAD(vif1Packet, 66, *mgAlpha);
        sceVif1PkAddGsAD(vif1Packet, 78, *mgZBuffer);
        sceVif1PkCloseGifTag(vif1Packet);
        sceVif1PkCloseDirectCode(vif1Packet);
    }
    DC_REPLACED(0x12f430);
}
