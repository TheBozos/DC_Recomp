// The town editor's parts (Georama): CEditPartsInfo (each part's state, methods at 0x199f90..) and CEditGround's
// placed objects (0x1a1880..), and the sprite table. The info lives in the save data (save_data + 0x6E4 on): its
// requests and completed events (GetRequest, GetCompEvent, SetCompEvent), the next parts, Clear and Initialize.
#include "dc/decomp/ps2float.h"
#include "dc/decomp/functions.h"
#include "dc/decomp/globals.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"

#include "bozo/recomp.h"
#include "dc/decomp/world.h"

#include <cstdint>
#include <initializer_list>

namespace dc::game
{
    using namespace decomp;

    namespace
    {
        constexpr uint32_t kPartsInfo = 0x64, kPartsInfoSize = 0xe8; // CEditPartsInfo: EDITPARTS_INFO[24] at + 0x64
        constexpr int32_t kParts = 24;     // CEditGround: 128 placed objects at + 0x30
        constexpr uint32_t kObjectCount = 128; // 16 sprites
        constexpr int32_t kSpriteCount = 16;

        // EDITPARTS_INFO *CEditPartsInfo::GetPartsInfo(int i): nullptr (v0 cleared whole) out of range.
        uint32_t partsInfo(const Call &call, uint32_t self, int32_t i)
        {
            if (i < 0 || i >= kParts)
            {
                call.ctx->r[2] = {};
                return 0;
            }
            const uint32_t info = self + static_cast<uint32_t>(i) * kPartsInfoSize + kPartsInfo;
            call.ret(info);
            return info;
        }
    }

    DC_FUNCTION(0x199fd0, "GetPartsInfo__14CEditPartsInfoFi", int, CEditPartsInfo_GetPartsInfo, (Pointer<EditPartsInfo> self, int partsNo))
    {
        uint32_t n = self.address;
        if (partsNo >= 0 && partsNo < kParts)
            return n + partsNo * kPartsInfoSize + kPartsInfo;
        return 0;
    }

    // int CheckPartsInfo(EDITPARTS_INFO *): whether the part is in use (+ 0x08) with a count above 0 (+ 0x18).
    DC_FUNCTION(0x199f90, "CheckPartsInfo__FP14EDITPARTS_INFO", int, CheckPartsInfo, (Pointer<EditPartsInfo> editPartsInfo2))
    {
        if (editPartsInfo2->requests[1] && editPartsInfo2->requests[5] > 0)
            return 1;
        return 0;
    }

    // int CEditPartsInfo::CheckComplete(int i): part i's six pieces all done: none with a state >= 0 (+ 0x24) and
    // + 0x2C zero. The original's registers: v0 the part (GetPartsInfo's answer), a1 the piece's index, a0 the piece,
    // v1 what it last read; its loop's head 0x19A050.
    DC_FUNCTION(0x19a020, "CheckComplete__14CEditPartsInfoFi", int, CEditPartsInfo_CheckComplete, (Pointer<EditPartsInfo> self, int i))
    {
        Pointer<int> partsInfo(CEditPartsInfo_GetPartsInfo(self, i));
        if (!partsInfo)
            return 0;
        for (int i2 = 0; turn(i2 < 6); i2++)
        {
            if (partsInfo[i2 * 8 + 9] >= 0 && !partsInfo[i2 * 8 + 11])
                return 0;
        }
        return 1;
    }

    // CEditObject *CEditGround::GetPartsObject(int id): the placed object with that id (+ 0xF0) among those in use
    // (+ 0xE8 >= 0), nullptr (v0 cleared whole) if none. v0 walks the objects, a0 counts them, v1 what it last
    // compared; its loop's head 0x1A1890.
    DC_FUNCTION(0x1a1880, "GetPartsObject__11CEditGroundFi", int, CEditGround_GetPartsObject, (Pointer<CEditGround> self, int id))
    {
        Pointer<CMapParts> mapParts = AddressOf(self, parts[0]);
        int i = 0;
        while (turn(i < kObjectCount))
        {
            if (mapParts->index >= 0 && mapParts->partsNo == id)
                return mapParts.address;
            i++;
            mapParts++;
        }
        return 0;
    }

    // CSprite *GetSprite(int i): one of the 16 sprites, nullptr (v0 cleared whole) out of range.
    DC_FUNCTION(0x18a150, "GetSprite__Fi", Pointer<EdSprite>, GetSprite, (int i))
    {
        if (i < 0)
            return nullptr;
        if (i >= kSpriteCount)
            return nullptr;
        return (g_Sprite + i * 136).as<EdSprite>();
    }

    // CEditArea: a grid over the town, origin (+ 0x10, + 0x14, + 0x18), cell sizes (+ 0x20 across x and z, + 0x24 up),
    // cells (+ 0x08 across, + 0x0C deep), each cell's code at + 0x38 + 0x1C0 i + 0x1C j.

    // int CEditArea::CheckArea(float x, float y, float z): (x, z) inside the grid, edges included. 1, or v0 cleared
    // whole; f0-f3 and FCR31.C as the original's compares leave them.
    DC_FUNCTION(0x16f090, "CheckArea__9CEditAreaFfff", int, CEditArea_CheckArea, (Pointer<CEditArea> self, Float x, Float y, Float z))
    {
        uint32_t offsetX = self->offsetX.bits;
        uint32_t offsetZ = self->offsetZ.bits;
        uint32_t unitSize = self->unitSize.bits;
        if (x < Float::raw(offsetX))
            return 0;
        if (z < Float::raw(offsetZ))
            return 0;
        if (x > Float::raw(offsetX) + Float::raw(unitSize) * Float(self->width))
            return 0;
        if (z <= Float::raw(offsetZ) + Float::raw(unitSize) * Float(self->height))
            return 1;
        return 0;
    }

    // int CEditArea::GetCode(int i, int j): the cell's code, -1 outside the grid. v1 the row (this + 0x1C0 i) when
    // both are inside.
    DC_FUNCTION(0x16dbd0, "GetCode__9CEditAreaFii", int, CEditArea_GetCode, (Pointer<CEditArea> self, int i, int j))
    {
        if (i < 0 || i >= self->width)
            return -1;
        if (j >= 0 && j < self->height)
            return self->cells[i * 16 + j].code;
        return -1;
    }

    // void CEditArea::GetPos(CVector3<int> *cell, float x, float y, float z): the cell holding a point: (x - left +
    // half) / size, (y - bottom) / height, (z - near + half) / size, each through __fixsfsi (guest code; the half at
    // gp - 0x7F80). s1 this, s0 cell; f21 f20 y and z on the way.
    DC_FUNCTION(0x16d880, "GetPos__9CEditAreaFP11CVector3<i>fff", void, CEditArea_GetPos, (Address self, Pointer<int> out, Float x, Float y, Float z))
    {
        // The cell a point is in: across, half a cell over.
        const Pointer<float> origin(self.address + 0x10), size(self.address + 0x20);
        const Float half = 0.1f;
        x = x - origin[0] + half;
        y = y - origin[1];
        z = z - origin[2] + half;
        out[0] = fptosi(x / size[0]);
        out[1] = fptosi(y / size[1]);
        out[2] = fptosi(z / size[0]);
    }

    // void CEditArea::GetPos(CVector3<float> *p, int i, int j, int k): a cell's corner (origin + cell * size). f0 the
    // last sum, f1 its product.
    DC_FUNCTION(0x16d920, "GetPos__9CEditAreaFP11CVector3<f>iii", void, CEditArea_GetPos2, (Address self, Pointer<float> out, int x, int y, int z))
    {
        const Pointer<float> origin(self.address + 0x10), size(self.address + 0x20);
        out[0] = float(Float(origin[0]) + Float(x) * size[0]);
        out[1] = float(Float(origin[1]) + Float(y) * size[1]);
        out[2] = float(Float(origin[2]) + Float(z) * size[0]);
    }

    // int CEditGround::GetAreaCode(float x, float y, float z): the first of its 4 areas (+ 0x04 + 4 i, up to the first
    // empty) holding the point (CheckArea), -1 if none. s1 this, s0 the area's index; f22 f21 f20 the point; the
    // loop's head 0x1A16E8.
    DC_FUNCTION(0x1a16b0, "GetAreaCode__11CEditGroundFfff", int, CEditGround_GetAreaCode, (Pointer<CEditGround> self, Float x, Float y, Float z))
    {
        for (int area = 0; turn(area < 4); area++)
        {
            Pointer<CEditArea> area2 = self->areas[area];
            if (!area2)
                break;
            if (CEditArea_CheckArea(area2, x, y, z))
                return area;
        }
        return -1;
    }

    // int run_event_check(): whether an event keeps the town editor busy: one of four flags (0x2A2878, 0x2A2888,
    // 0x2A2898, edEventFlag4), the system message (EdSystemMesCheck), the items-over warning (EdCheckItemOver). 1, or
    // v0 cleared whole.
    DC_FUNCTION(0x177ec0, "run_event_check__Fv", int, run_event_check, ())
    {
        const World &w = world();
        return w.gotoDungeon || w.gotoMenu || w.edFadeEventPending || w.edEventFlag4 || EdSystemMesCheck() || EdCheckItemOver();
    }

    // int FadeOutToEvent(int event, int priority): with the editor's events on (gp - 0x78D0), and no fade to an event
    // pending (edFadeEventPending) or one of a lower priority (edFadePriority below this one): the event and its
    // priority kept, the fade to black started (0x189790: colour 0, 0, 0 over 60 frames); 1. Otherwise 0.
    DC_FUNCTION(0x177b70, "FadeOutToEvent__Fii", void, FadeOutToEvent, (int event2, int priority))
    {
        World &w = world();
        if (!*EdDebugEventEnable || (w.edFadeEventPending && w.edFadePriority >= priority))
            return;
        w.edFadeEventPending = event2;
        w.edFadePriority = priority;
        EdFadeOut(60, 0.0f, 0.0f, 0.0f);
    }

    // void CEditPartsInfo::Clear(): the info cleared.
    DC_FUNCTION(0x19a280, "Clear__14CEditPartsInfoFv", void, CEditPartsInfo_Clear, (Pointer<EditPartsInfo> self))
    {
        for (int record = 0; turn(record < 24); record++)
            self->records[record].placedCount = 0;
    }

    // void CEditPartsInfo::Initialize(int, EPARTS_INFO_HEADER *): the info set up from its header.
    DC_FUNCTION(0x19a740, "Initialize__14CEditPartsInfoFiP18EPARTS_INFO_HEADER", void, CEditPartsInfo_Initialize2, (Pointer<EditPartsInfo> self, int record, Pointer<EditPartsInfoHeader> header))
    {
        self->records[record].partNo = record;
        self->records[record].inUse = 0;
        self->records[record].flags = 0;
        self->records[record].placedCount = 0;
        int i = 0;
        for (;;)
        {
            if (i >= 6)
            {
                self->records[record].width = header->width;
                self->records[record].depth = header->depth;
                self->records[record].header = header;
                return;
            }
            loopTurned();
            i++;
        }
    }

    // int CEditPartsInfo::GetRequest(int): a part's request.
    DC_FUNCTION(0x19a140, "GetRequest__14CEditPartsInfoFi", int, CEditPartsInfo_GetRequest, (Pointer<EditPartsInfo> self, int request))
    {
        if (request >= 0 && request < 24)
            return self->requests[request];
        return 0;
    }

    // int CEditPartsInfo::GetCompEvent(int): whether a part's event is completed (GetPartsInfo).
    DC_FUNCTION(0x19a100, "GetCompEvent__14CEditPartsInfoFi", int, CEditPartsInfo_GetCompEvent, (Pointer<EditPartsInfo> self, int partsNo))
    {
        Pointer<EditPartRecord> partsInfo(CEditPartsInfo_GetPartsInfo(self, partsNo));
        if (!partsInfo)
            return 0;
        return partsInfo->flags & 1;
    }

    // void CEditPartsInfo::SetCompEvent(int, int): a part's event marked completed.
    DC_FUNCTION(0x19a0a0, "SetCompEvent__14CEditPartsInfoFii", void, CEditPartsInfo_SetCompEvent, (Pointer<EditPartsInfo> self, int partsNo, int a2))
    {
        Pointer<EditPartRecord> partsInfo(CEditPartsInfo_GetPartsInfo(self, partsNo));
        if (!partsInfo)
            return;
        if (a2)
        {
            partsInfo->flags |= 1;
            return;
        }
        partsInfo->flags &= -2;
    }

    // int CEditPartsInfo::GetNextParts(int): the next part (CheckPartsInfo), -1 if none.
    DC_FUNCTION(0x19a210, "GetNextParts__14CEditPartsInfoFi", int, CEditPartsInfo_GetNextParts, (Pointer<EditPartsInfo> self, int nextParts))
    {
        int partsNo = nextParts;
        do
        {
            partsNo++;
            Pointer<EditPartsInfo> partsInfo(CEditPartsInfo_GetPartsInfo(self, partsNo));
            if (!partsInfo)
                return -1;
            if (CheckPartsInfo(partsInfo))
                return partsNo;
        } while (turn(true));
    }

    // int CEditPartsInfo::GetNextPartsNum(int): the parts left (CheckPartsInfo).
    DC_FUNCTION(0x19a180, "GetNextPartsNum__14CEditPartsInfoFi", int, CEditPartsInfo_GetNextPartsNum, (Pointer<EditPartsInfo> self, int a1))
    {
        int i = 0;
        for (int partsNo = a1 + 1; turn(partsNo < 24); partsNo++)
        {
            Pointer<EditPartsInfo> partsInfo(CEditPartsInfo_GetPartsInfo(self, partsNo));
            if (!partsInfo)
                return i;
            if (CheckPartsInfo(partsInfo))
                i++;
        }
        return i;
    }

    // void CEditPartsInfo::Initialize(int): a village's info set up from its Atla parts data.
    DC_FUNCTION(0x19a570, "Initialize__14CEditPartsInfoFi", void, CEditPartsInfo_Initialize, (Pointer<EditPartsInfo> self, int village))
    {
        Frame<0x100> frame;
        Pointer<uint8_t> bytes(frame + 0x40);
        memset(bytes, 0, 188);
        for (int i = 0; turn(i < 6); i++)
            *Pointer<uint32_t>(i * 28 + (frame + 0) + 88) = -1;
        self->word1624 = 0;
        Pointer<AtlaPartsData> editAtraPartsData;
        for (int record = 0; turn(record < 24); record++)
        {
            if (village >= 0 && village < 6)
                editAtraPartsData = Pointer<AtlaPartsData>(GetEditAtraPartsData(village, record));
            else
                editAtraPartsData = bytes.as<AtlaPartsData>();
            self->records[record].partNo = record;
            self->records[record].inUse = 0;
            self->records[record].flags = 0;
            self->records[record].totalCount = editAtraPartsData->count;
            self->records[record].placedCount = 0;
            self->records[record].icon = editAtraPartsData->icon;
            self->records[record].atla14 = editAtraPartsData->value10;
            for (int piece = 0; turn(piece < 6); piece++)
            {
                self->records[record].pieces[piece].tipId = editAtraPartsData->pieces[piece].tipId;
                self->records[record].pieces[piece].word04 = editAtraPartsData->pieces[piece].word04;
                self->records[record].pieces[piece].got = 0;
                self->records[record].pieces[piece].names[0] = nullptr;
                for (int name = 0; turn(name < 4); name++)
                {
                    self->records[record].pieces[piece].names[name] = nullptr;
                    Pointer<uint8_t> names = editAtraPartsData->pieces[piece].names[name];
                    if (names && *names)
                        self->records[record].pieces[piece].names[name] = names;
                }
                self->records[record].pieces[piece].person = editAtraPartsData->pieces[piece].person;
            }
        }
    }

    // void CEditPartsInfo::Load(int, CSaveData *, int): a village's info loaded from the save data.
    DC_FUNCTION(0x19a3f0, "Load__14CEditPartsInfoFiP9CSaveDatai", void, CEditPartsInfo_Load, (Pointer<EditPartsInfo> self, int edNowMap, Pointer<CSaveData> saveData, int a3))
    {
        if (edNowMap < 0)
            return;
        if (edNowMap >= 6)
            return;
        CEditPartsInfo_Initialize(self, edNowMap);
        Pointer<SaveGround> grdData = CSaveData_GetGrdData(saveData, edNowMap);
        if (!grdData)
            return;
        if (a3)
            self->goalCount = grdData->goalCount;
        for (int record = 0; turn(record < 24); record++)
        {
            Pointer<SavePartInfo> editPartsInfo2 = CSaveData_GetEditPartsInfo(saveData, edNowMap, record);
            if (editPartsInfo2)
            {
                self->records[record].inUse = editPartsInfo2->inUse;
                self->records[record].flags = editPartsInfo2->flags;
                if (a3)
                {
                    self->records[record].placedCount = editPartsInfo2->placedCount;
                    self->requests[record] = grdData->requests[record];
                }
                int totalCount = editPartsInfo2->totalCount;
                if (totalCount > 0)
                    self->records[record].totalCount = totalCount;
                for (int piece = 0; turn(piece < 6); piece++)
                    self->records[record].pieces[piece].got = editPartsInfo2->piecesGot[piece];
            }
        }
    }

    // void CEditPartsInfo::Save(int, CSaveData *): a village's info saved to the save data.
    DC_FUNCTION(0x19a2c0, "Save__14CEditPartsInfoFiP9CSaveData", void, CEditPartsInfo_Save, (Pointer<EditPartsInfo> self, int village, Pointer<CSaveData> saveData))
    {
        Pointer<SaveGround> grdData = CSaveData_GetGrdData(saveData, village);
        if (!grdData)
            return;
        grdData->goalCount = self->goalCount;
        for (int record = 0; turn(record < 24); record++)
        {
            grdData->requests[record] = self->requests[record];
            Pointer<SavePartInfo> editPartsInfo2 = CSaveData_GetEditPartsInfo(saveData, village, record);
            if (editPartsInfo2)
            {
                editPartsInfo2->inUse = self->records[record].inUse;
                editPartsInfo2->flags = self->records[record].flags;
                editPartsInfo2->placedCount = self->records[record].placedCount;
                editPartsInfo2->totalCount = self->records[record].totalCount;
                for (int i = 0; turn(i < 6); i++)
                    editPartsInfo2->piecesGot[i] = *AddressOf(self, records[record].pieces[i].got).as<uint16_t>();
            }
        }
    }

    // void CEditGround::NornRequest(CMapParts *(*)[64]): the parts' requests checked against their places (an int
    // flag).
    DC_FUNCTION(0x1a69c0, "NornRequest__11CEditGroundFPA64_P9CMapParts", void, CEditGround_NornRequest, (Pointer<CEditGround> self, Pointer<MapPartsRow> mapPartsRow, Pointer<CMapParts> requestCheckFrame))
    {
        Frame<0x4a0> frame;
        Pointer<NornRequestFrame> nornRequestFrame(frame + 0x0);
        Pointer<IntRect> intRect(frame + 0x30);
        Pointer<IntRect> intRect2(frame + 0x40);
        Pointer<IntRect> intRect3(frame + 0x50);
        Pointer<IntRect> intRect4(frame + 0x60);
        Pointer<IntRect> intRect5(frame + 0x470);
        self->partsInfo->goalCount = 8;
        if (!self->areas[0])
            return;
        Pointer<CMapParts> part = mapPartsRow->parts[0];
        if (part && CMapParts_GetRotY(part) == 1)
            self->partsInfo->requests[0] = 1;
        if (mapPartsRow->parts[64])
        {
            if (CEditGround_CheckPartsRect(self, 1, 0, Rect(10, 0, 4, 5)))
                self->partsInfo->requests[1] = 1;
        }
        if (mapPartsRow->parts[128])
        {
            if (!CEditGround_CheckPartsRect(self, 2, 0, Rect(2, 8, 9, 4)))
                self->partsInfo->requests[2] = 1;
        }
        if (mapPartsRow->parts[192])
        {
            intRect->h = 0;
            intRect->w = 0;
            intRect->y = 0;
            intRect->x = 0;
            CEditGround_GetRectParts(self, intRect, mapPartsRow->parts[768], 2);
            if (CEditGround_CheckPartsRect(self, 3, 0, intRect))
                self->partsInfo->requests[3] = 1;
        }
        if (mapPartsRow->parts[256])
        {
            intRect2->h = 0;
            intRect2->w = 0;
            intRect2->y = 0;
            intRect2->x = 0;
            CEditGround_GetRectParts(self, intRect2, mapPartsRow->parts[384], 4);
            if (CEditGround_CheckPartsRect(self, 4, 0, intRect2))
                self->partsInfo->requests[4] = 1;
        }
        if (mapPartsRow->parts[320])
        {
            intRect3->h = 0;
            intRect3->w = 0;
            intRect3->y = 0;
            intRect3->x = 0;
            CEditGround_GetRectDirParts(self, intRect3, mapPartsRow->parts[512], 2, 4);
            if (CEditGround_CheckPartsRect(self, 5, 0, intRect3) && CSaveData_GetGameIntFlag(world().saveDataPtr, 0) >= 100)
                self->partsInfo->requests[5] = 1;
        }
        if (mapPartsRow->parts[384])
        {
            intRect4->h = 0;
            intRect4->w = 0;
            intRect4->y = 0;
            intRect4->x = 0;
            CEditGround_GetRectParts(self, intRect4, mapPartsRow->parts[64], 4);
            if (!CEditGround_CheckPartsRect(self, 6, 0, intRect4))
                self->partsInfo->requests[6] = 1;
        }
        if (!mapPartsRow->parts[448])
            return;
        intRect5->h = 0;
        intRect5->w = 0;
        intRect5->y = 0;
        intRect5->x = 0;
        CEditGround_GetRectParts(self, intRect5, mapPartsRow->parts[448], 4);
        int partsRect = CEditArea_GetPartsRect(self->areas[0], intRect5, AddressOf(nornRequestFrame, parts[0]), 256);
        int i = 0;
        for (int part2 = 0; turn(part2 < partsRect); part2++)
        {
            if (self->parts[nornRequestFrame->parts[part2]].partsNo < 7)
                i++;
            if (i >= 2)
            {
                self->partsInfo->requests[7] = 1;
                return;
            }
        }
    }

    // int LoadPTS(CMapParts *, unsigned *, ...): a map's parts loaded: their objects, frames, effects, timers and event
    // points; the map flags.
    DC_FUNCTION(0x1828b0, "LoadPTS__FP9CMapPartsPUiP14MAP_PARTS_INFOP13OBJ_ANIME_SEQP16EDIT_EFFECT_INFOP17EDIT_OBJECT_TIMERP14ED_EVENT_POINTP9CMapParts", Pointer<PtsInfo>, LoadPTS3, (Pointer<CMapParts> mapParts, Pointer<PtsPart> ptsPart, Pointer<MapPartsInfo> mapPartsInfo, Pointer<ObjAnimeSeq> objAnimeSeq, Pointer<EditEffectInfo> r8, Pointer<EditObjectTimer> r9, Pointer<EdEventPoint> edEventPoint, Pointer<CMapParts> mapParts2))
    {
        Frame<0x160> frame;
        Pointer<LoadPTSPartsFrame> loadPTSPartsFrame(frame + 0x0);
        Pointer<ArgSpills> argSpills(frame + 0x94);
        Pointer<ArgSpills> argSpills2(frame + 0x9c);
        Pointer<FVector> boundBox(frame + 0x110);
        Pointer<FVector> vector(frame + 0x120);
        Pointer<FVector> boundBox2(frame + 0x130);
        Pointer<FVector> vector2(frame + 0x140);
        Pointer<FVector> vector3(frame + 0x150);
        World &w = world();
        argSpills2->r8 = r8;
        argSpills->r9 = r9;
        int infoOffset = ptsPart->infoOffset;
        Pointer<PtsInfo> n1_Alloc(CDataAlloc2_1_Alloc(EPartsInfoBuff, (Pointer<PtsInfo>(ptsPart.address + infoOffset)->size >> 4) + 1));
        memcpy(n1_Alloc, ptsPart.address + infoOffset, Pointer<PtsInfo>(ptsPart.address + infoOffset)->size);
        n1_Alloc->table3C = n1_Alloc.address + Pointer<PtsInfo>(ptsPart.address + infoOffset)->table3C;
        for (int table = 0; turn(table < 6); table++)
        {
            if (n1_Alloc->tables[table])
                n1_Alloc->tables[table] = n1_Alloc.address + *Pointer<uint32_t>(table * 4 + (ptsPart.address + infoOffset) + 88);
        }
        n1_Alloc->functions = Pointer<EditPartFunction>(n1_Alloc.address + Pointer<PtsInfo>(ptsPart.address + infoOffset)->functions.address);
        Pointer<EditPartFunction> functions = n1_Alloc->functions;
        int i = 0;
        int functionCount;
        for (;;)
        {
            functionCount = n1_Alloc->functionCount;
            if (i >= functionCount)
                break;
            loopTurned();
            functions++;
            i++;
        }
        mapParts->word10C = functionCount;
        mapParts->word110 = n1_Alloc->functions.address;
        if (mapParts2)
            CopyCMapParts(mapParts, mapParts2, DataBuffer_2);
        else
        {
            copyBlock(AddressOf(argSpills2, r9), 0x2698f0, 36, 16);
            if (ptsPart->lodSizes[0] <= 0)
                return n1_Alloc;
            loadPTSPartsFrame->lods[0] = ptsPart.address + ptsPart->lodOffsets[0];
            if (ptsPart->lodSizes[1] > 0)
                loadPTSPartsFrame->lods[1] = ptsPart.address + ptsPart->lodOffsets[1];
            if (ptsPart->lodSizes[2] > 0)
                loadPTSPartsFrame->lods[2] = ptsPart.address + ptsPart->lodOffsets[2];
            if (ptsPart->lodSizes[3] > 0)
                loadPTSPartsFrame->lods[3] = ptsPart.address + ptsPart->lodOffsets[3];
            if (ptsPart->extraASize > 0)
                loadPTSPartsFrame->extraA = ptsPart.address + ptsPart->extraAOffset;
            if (ptsPart->collisionSize > 0)
                loadPTSPartsFrame->collision = ptsPart.address + ptsPart->collisionOffset;
            if (ptsPart->extraBSize > 0)
                loadPTSPartsFrame->extraB = ptsPart.address + ptsPart->extraBOffset;
            if (ptsPart->subSize > 0)
                loadPTSPartsFrame->sub = ptsPart.address + ptsPart->subOffset;
            if (ptsPart->collision2Size > 0)
                loadPTSPartsFrame->collision2 = ptsPart.address + ptsPart->collision2Offset;
            LoadMapObject2(mapParts, AddressOf(argSpills2, r9), DataBuffer_2);
        }
        for (int frame2 = 0; turn(frame2 < 9); frame2++)
            loadPTSPartsFrame->frames[frame2] = nullptr;
        for (int frame2 = 0; turn(frame2 < 4); frame2++)
            loadPTSPartsFrame->frames[frame2] = mapParts->frames[frame2];
        loadPTSPartsFrame->extraModelA = mapParts->extraModelA.address;
        loadPTSPartsFrame->collisionFrame = CMapObject_GetCollisionFrame(mapParts).address;
        loadPTSPartsFrame->extraModelB = mapParts->extraModelB.address;
        loadPTSPartsFrame->subFrame = mapParts->subFrame.address;
        Pointer<CFrame> collisionFrame2 = mapParts->collisionFrame2;
        Pointer<CFrame> collisionFrame22;
        if (!collisionFrame2)
            collisionFrame22 = nullptr;
        else
        {
            CFrame_SetPosition2(collisionFrame2, mapParts->positionX, mapParts->positionY, mapParts->positionZ);
            CFrame_SetRotation(mapParts->collisionFrame2, mapParts->rotationX, mapParts->rotationY, mapParts->rotationZ);
            collisionFrame22 = mapParts->collisionFrame2;
        }
        loadPTSPartsFrame->collisionFrame2 = collisionFrame22.address;
        Pointer<CFrame> frames = loadPTSPartsFrame->frames[0];
        if (!frames)
            return nullptr;
        CFrame_GetBoundBox(frames, boundBox, 1);
        Pointer<CFrame> collisionFrame = CMapObject_GetCollisionFrame(mapParts);
        if (collisionFrame)
        {
            CFrame_GetBoundBox(collisionFrame, boundBox2, 1);
            VectorMaxMin3(boundBox, vector, boundBox, vector, boundBox2, vector2);
        }
        Pointer<CFrame> collisionFrame23 = mapParts->collisionFrame2;
        if (collisionFrame23)
        {
            CFrame_SetPosition2(collisionFrame23, mapParts->positionX, mapParts->positionY, mapParts->positionZ);
            CFrame_SetRotation(mapParts->collisionFrame2, mapParts->rotationX, mapParts->rotationY, mapParts->rotationZ);
            Pointer<CFrame> collisionFrame24 = mapParts->collisionFrame2;
            if (collisionFrame24)
            {
                CFrame_GetBoundBox(collisionFrame24, boundBox2, 1);
                VectorMaxMin3(boundBox, vector, boundBox, vector, boundBox2, vector2);
            }
        }
        memcpy(AddressOf(mapParts, bboxMaxX), boundBox, 32);
        for (int objAnime = 0; turn(objAnime < 8); objAnime++)
        {
            int objAnimes = mapPartsInfo->objAnimes[objAnime];
            if (objAnimes > 0)
                InitObjAnime2(AddressOf(loadPTSPartsFrame, frames[0]), objAnimeSeq + objAnimes);
        }
        int edInitEventPoint = EdInitEventPoint(mapParts, AddressOf(mapPartsInfo, eventPoints[0]), n1_Alloc->functions, n1_Alloc->functionCount, edEventPoint, 256);
        Pointer<EditMapInfo> editMapList = w.editMapList;
        editMapList->eventPointCount += edInitEventPoint;
        Pointer<EditPartFunction> editPartFunction = n1_Alloc->functions;
        int functionCount2 = 0;
        while (turn(functionCount2 < n1_Alloc->functionCount))
        {
            int mapFlag = editPartFunction->mapFlag;
            if (mapFlag > 0 && !CSaveData_GetMapInitFlag(w.saveDataPtr, w.mapNo, mapFlag))
            {
                CSaveData_SetMapInitFlag(w.saveDataPtr, w.mapNo, editPartFunction->mapFlag, 1);
                CSaveData_SetMapFlag(w.saveDataPtr, w.mapNo, editPartFunction->mapFlag, !editPartFunction->startState);
            }
            EnterPartsEffect(mapParts, editPartFunction, argSpills2->r8, 64);
            int objAnimeCount = w.editMapList->objAnimeCount;
            if (objAnimeCount < 128 && InitObjAnime4(AddressOf(loadPTSPartsFrame, frames[0]), 9, editPartFunction, objAnimeSeq + objAnimeCount))
            {
                Pointer<EditMapInfo> editMapList2 = w.editMapList;
                editMapList2->objAnimeCount++;
            }
            if (editPartFunction->kind == 9)
            {
                Pointer<EditMapInfo> editMapList2 = w.editMapList;
                int objTimerCount = editMapList2->objTimerCount;
                editMapList2->objTimerCount = objTimerCount + 1;
                Pointer<EditObjectTimer> r92 = argSpills->r9;
                if (w.editMapList->objTimerCount >= 129)
                    goto L1;
                strcpy(r92 + objTimerCount, AddressOf(editPartFunction, frameName));
                r92[objTimerCount].timeFrom = ConvertTime(editPartFunction->hourFrom).bits;
                r92[objTimerCount].timeTo = ConvertTime(editPartFunction->hourTo).bits;
                r92[objTimerCount].parts = mapParts;
            }
            if (editPartFunction->kind == 1)
            {
                Pointer<CEditGround> editGround = w.editGround;
                int peoplePointCount = editGround->peoplePointCount;
                editGround->peoplePointCount = peoplePointCount + 1;
                editGround->peoplePoints[peoplePointCount] = editPartFunction.as<EdEventPoint>();
                editPartFunction->frame = mapParts.address;
            }
        L1:
            functionCount2++;
            editPartFunction++;
        }
        copyBytes(vector3, 0x269920, 16);
        loadPTSPartsFrame->position.x = Pointer<PtsInfo>(ptsPart.address + infoOffset)->positionX;
        loadPTSPartsFrame->position.y.bits = Pointer<PtsInfo>(ptsPart.address + infoOffset)->positionY;
        loadPTSPartsFrame->position.z.bits = Pointer<PtsInfo>(ptsPart.address + infoOffset)->positionZ;
        mapParts->vtable->setPositionPtr(mapParts, vector3);
        mapParts->vtable->setRotationXyz(mapParts, Pointer<PtsInfo>(ptsPart.address + infoOffset)->rotationX, Pointer<PtsInfo>(ptsPart.address + infoOffset)->rotationY, Pointer<PtsInfo>(ptsPart.address + infoOffset)->rotationZ);
        return n1_Alloc;
    }

    // LoadPTS(CMapParts *, MAP_PARTS_INFO *, OBJ_ANIME_SEQ *, EDIT_EFFECT_INFO *, EDIT_OBJECT_TIMER *, ED_EVENT_POINT
    // *): it calls LoadMapObject, CFrame::GetBoundBox, CMapObject::GetCollisionFrame, VectorMaxMin,
    // CFrame::SetPosition, CFrame::SetRotation.
    DC_FUNCTION(0x183010, "LoadPTS__FP9CMapPartsP14MAP_PARTS_INFOP13OBJ_ANIME_SEQP16EDIT_EFFECT_INFOP17EDIT_OBJECT_TIMERP14ED_EVENT_POINT", void, LoadPTS2, (Pointer<CMapParts> mapParts, Pointer<MapPartsInfo> mapPartsInfo, Pointer<ObjAnimeSeq> objAnimeSeq, Pointer<EditEffectInfo> effects, Pointer<EditObjectTimer> objTimers, Pointer<EdEventPoint> eventPoints))
    {
        Frame<0xa0> frame;
        Pointer<LoadPTSInfoFrame> loadPTSInfoFrame(frame + 0x0);
        Pointer<FVector> boundBox(frame + 0x60);
        Pointer<FVector> vector(frame + 0x70);
        Pointer<FVector> boundBox2(frame + 0x80);
        Pointer<FVector> vector2(frame + 0x90);
        if (!mapPartsInfo)
            return;
        if (!mapPartsInfo->names[0].first)
            return;
        for (int name = 0; turn(name < 9); name++)
            loadPTSInfoFrame->names[name] = int(AddressOf(mapPartsInfo, names[name]).address);
        LoadMapObject(mapParts, AddressOf(loadPTSInfoFrame, names[0]));
        for (int frame2 = 0; turn(frame2 < 4); frame2++)
            loadPTSInfoFrame->frames[frame2] = mapParts->frames[frame2];
        Pointer<CFrame> frames = loadPTSInfoFrame->frames[0];
        if (!frames)
            return;
        CFrame_GetBoundBox(frames, boundBox, 1);
        Pointer<CFrame> collisionFrame = CMapObject_GetCollisionFrame(mapParts);
        if (collisionFrame)
        {
            CFrame_GetBoundBox(collisionFrame, boundBox2, 1);
            VectorMaxMin3(boundBox, vector, boundBox, vector, boundBox2, vector2);
        }
        Pointer<CFrame> collisionFrame2 = mapParts->collisionFrame2;
        if (collisionFrame2)
        {
            CFrame_SetPosition2(collisionFrame2, mapParts->positionX, mapParts->positionY, mapParts->positionZ);
            CFrame_SetRotation(mapParts->collisionFrame2, mapParts->rotationX, mapParts->rotationY, mapParts->rotationZ);
            Pointer<CFrame> collisionFrame22 = mapParts->collisionFrame2;
            if (collisionFrame22)
            {
                CFrame_GetBoundBox(collisionFrame22, boundBox2, 1);
                VectorMaxMin3(boundBox, vector, boundBox, vector, boundBox2, vector2);
            }
        }
        Quad quad = *AddressOf(vector, x).as<Quad>();
        *AddressOf(mapParts, bboxMaxX).as<Quad>() = *boundBox.as<Quad>();
        *AddressOf(mapParts, bboxMinX).as<Quad>() = quad;
    }

    // EdSePlay(ED_SOUND_ID, int): it calls SndSePlay.
    DC_FUNCTION(0x18a110, "EdSePlay__F11ED_SOUND_IDi", void, DoEdSePlay, (int se, int vol))
    {
        if (se < 0)
            return;
        if (se >= 15)
            return;
        SndSePlay(se, vol, 0);
    }

    // InitSprite(ED_SPRITE *): it calls memset.
    DC_FUNCTION(0x18a190, "InitSprite__FP9ED_SPRITE", void, InitSprite, (Pointer<EdSprite> edSprite))
    {
        if (!edSprite)
            return;
        memset(edSprite, 0, 136);
        edSprite->alpha = 128;
        edSprite->blue = 128;
        edSprite->green = 128;
        edSprite->red = 128;
        edSprite->height = -1;
        edSprite->width = -1;
    }

    // GetObjAnime(int): a leaf (no calls).
    DC_FUNCTION(0x18a1f0, "GetObjAnime__Fi", Pointer<ObjAnimeSeq>, GetObjAnime, (int a0))
    {
        if (a0 >= 0 && a0 < 16)
            return obj_anime + a0;
        return nullptr;
    }

    // EdInitHashigo(ED_EVENT_INFO *, ED_EVENT_PARAM *): it calls sceVu0CopyVector, fptosi.
    DC_FUNCTION(0x16d720, "EdInitHashigo__FP13ED_EVENT_INFOP14ED_EVENT_PARAM", void, EdInitHashigo, (Pointer<EdEventInfo> edEventInfo2, Pointer<EdEventParam> edEventParam))
    {
        if (edEventParam->kind == 4)
        {
            sceVu0CopyVector(AddressOf(edEventInfo2, gap3C0[16]), AddressOf(edEventParam, gap008[8]));
            sceVu0CopyVector(AddressOf(edEventInfo2, gap3C0[0]), AddressOf(edEventParam, gap008[24]));
            edEventInfo2->iArgs[0] = 0;
        }
        else
        {
            sceVu0CopyVector(AddressOf(edEventInfo2, gap3C0[0]), AddressOf(edEventParam, gap008[8]));
            sceVu0CopyVector(AddressOf(edEventInfo2, gap3C0[16]), AddressOf(edEventParam, gap008[24]));
            edEventInfo2->iArgs[0] = 1;
        }
        sceVu0CopyVector(AddressOf(edEventInfo2, gap3C0[32]), AddressOf(edEventParam, gap008[40]));
        edEventInfo2->fArgs[0] = fptosi(edEventParam->point->size.w);
        edEventInfo2->iArgs[1] = edEventParam->point->side;
        edEventInfo2->iArgs[2] = edEventParam->point->value20;
    }

    // EdInitGotoInterior(ED_EVENT_INFO *, ED_EVENT_PARAM *): it calls sceVu0CopyVector.
    DC_FUNCTION(0x16d7f0, "EdInitGotoInterior__FP13ED_EVENT_INFOP14ED_EVENT_PARAM", int, EdInitGotoInterior, (Pointer<EdEventInfo> edEventInfo2, Pointer<EdEventParam> edEventParam))
    {
        sceVu0CopyVector(AddressOf(edEventInfo2, gap3C0[0]), AddressOf(edEventParam, gap008[8]));
        sceVu0CopyVector(AddressOf(edEventInfo2, gap3C0[16]), AddressOf(edEventParam, gap008[40]));
        sceVu0CopyVector(AddressOf(edEventInfo2, gap3C0[32]), AddressOf(edEventParam, gap008[24]));
        return edEventParam->point->value24;
    }

    // CEditArea::SetSize(int, int, float, float): a leaf (no calls).
    DC_FUNCTION(0x16d860, "SetSize__9CEditAreaFiiff", void, CEditArea_SetSize, (Pointer<CEditArea> self, int width, int height, Float unitSize, Float unitAlt))
    {
        self->width = width;
        self->height = height;
        self->unitSize = unitSize;
        self->unitAlt = unitAlt;
    }

    // CEditArea::SetPartsNo(int, int, int): a leaf (no calls).
    DC_FUNCTION(0x16d990, "SetPartsNo__9CEditAreaFiii", void, CEditArea_SetPartsNo, (Pointer<CEditArea> self, int width, int height, int partsNo))
    {
        if (width < 0)
            return;
        if (width >= self->width)
            return;
        if (height < 0)
            return;
        if (height >= self->height)
            return;
        self->cells[width * 16 + height].partsNo = partsNo;
    }

    // CEditArea::SetPartsID(int, int, int): a leaf (no calls).
    DC_FUNCTION(0x16da00, "SetPartsID__9CEditAreaFiii", void, CEditArea_SetPartsID, (Pointer<CEditArea> self, int width, int height, int partsId))
    {
        if (width < 0)
            return;
        if (width >= self->width)
            return;
        if (height < 0)
            return;
        if (height >= self->height)
            return;
        self->cells[width * 16 + height].partsId = partsId;
    }

    // CEditArea::SetPartsExtra(int, int, int): a leaf (no calls).
    DC_FUNCTION(0x16da70, "SetPartsExtra__9CEditAreaFiii", void, CEditArea_SetPartsExtra, (Pointer<CEditArea> self, int width, int height, int partsExtra))
    {
        if (width < 0)
            return;
        if (width >= self->width)
            return;
        if (height < 0)
            return;
        if (height >= self->height)
            return;
        self->cells[width * 16 + height].partsExtra = partsExtra;
    }

    // CEditArea::SetCode(int, int, int): a leaf (no calls).
    DC_FUNCTION(0x16dae0, "SetCode__9CEditAreaFiii", void, CEditArea_SetCode, (Pointer<CEditArea> self, int width, int height, int code))
    {
        if (width < 0)
            return;
        if (width >= self->width)
            return;
        if (height < 0)
            return;
        if (height >= self->height)
            return;
        self->cells[width * 16 + height].code = code;
    }

    // CEditArea::GetPartsID(int, int): a leaf (no calls).
    DC_FUNCTION(0x16db50, "GetPartsID__9CEditAreaFii", int, CEditArea_GetPartsID, (Pointer<CEditArea> self, int width, int height))
    {
        if (width < 0 || width >= self->width)
            return -1;
        if (height >= 0 && height < self->height)
            return self->cells[width * 16 + height].partsId;
        return -1;
    }

    // CEditArea::SetAlt(int, int, int): a leaf (no calls).
    DC_FUNCTION(0x16dc50, "SetAlt__9CEditAreaFiii", void, CEditArea_SetAlt, (Pointer<CEditArea> self, int width, int height, int alt))
    {
        if (width < 0)
            return;
        if (width >= self->width)
            return;
        if (height < 0)
            return;
        if (height >= self->height)
            return;
        if (alt < 0)
            alt = 0;
        if (alt >= 128)
            alt = 127;
        self->cells[width * 16 + height].alt = alt;
    }

    // CEditArea::GetAlt_i(int, int): a leaf (no calls).
    DC_FUNCTION(0x16dce0, "GetAlt_i__9CEditAreaFii", int, CEditArea_GetAlt_i, (Pointer<CEditArea> self, int width, int height))
    {
        if (width < 0 || width >= self->width)
            return 0;
        if (height >= 0 && height < self->height)
            return self->cells[width * 16 + height].alt;
        return 0;
    }

    // CEditArea::GetAlt(int, int): a leaf (no calls).
    DC_FUNCTION(0x16dd60, "GetAlt__9CEditAreaFii", Float, CEditArea_GetAlt, (Pointer<CEditArea> self, int width, int height))
    {
        if (width < 0 || width >= self->width)
            return Float(0.0f);
        if (height >= 0 && height < self->height)
            return self->offsetY + Float(self->cells[width * 16 + height].alt) * self->unitAlt;
        return Float(0.0f);
    }

    // CEditArea::GetAlt(float, float, float): it calls CEditArea::GetPos, CEditArea::GetAlt.
    DC_FUNCTION(0x16ddf0, "GetAlt__9CEditAreaFfff", Float, CEditArea_GetAlt2, (Pointer<CEditArea> self, Float x, Float y, Float z))
    {
        Frame<0x30> frame;
        Pointer<IntVector> cell(frame + 0x20);
        CEditArea_GetPos(self, cell, x, y, z);
        return CEditArea_GetAlt(self, cell->x, cell->z);
    }

    // CEditArea::GetAlt_i(float, float, float): it calls CEditArea::GetPos, CEditArea::GetAlt_i.
    DC_FUNCTION(0x16de40, "GetAlt_i__9CEditAreaFfff", int, CEditArea_GetAlt_i2, (Pointer<CEditArea> self, Float x, Float y, Float z))
    {
        Frame<0x30> frame;
        Pointer<IntVector> cell(frame + 0x20);
        CEditArea_GetPos(self, cell, x, y, z);
        return CEditArea_GetAlt_i(self, cell->x, cell->z);
    }

    // CEditArea::GetPartsExtra(int, int): a leaf (no calls).
    DC_FUNCTION(0x16de90, "GetPartsExtra__9CEditAreaFii", int, CEditArea_GetPartsExtra, (Pointer<CEditArea> self, int width, int height))
    {
        if (self->mapNo == 1)
        {
            switch (int(self->areaId))
            {
            case 0:
                if (width == 5 && height == -1)
                    return 2;
                if (width == 2 && height == 8)
                    return 2;
                break;
            case 1:
                if (width == 3 && height == 6)
                    return 2;
                if (width == 12 && height == 3)
                    return 2;
                break;
            case 2:
                if (width == 4 && height == -1)
                    return 2;
                if (width == 3 && height == 8)
                    return 2;
                break;
            }
        }
        if (width < 0 || width >= self->width)
            return -1;
        if (height >= 0 && height < self->height)
            return self->cells[width * 16 + height].partsExtra;
        return -1;
    }

    // CEditArea::SetMapParts(int, CMapParts *, float, float, float, int): it calls CMapParts::GetWidth,
    // CMapParts::GetHeight, CEditArea::GetPos, CMapParts::GetInfoData, CEditArea::SetCode, CEditArea::AddAlt,
    // CEditArea::SetPartsNo, CEditArea::SetPartsID and others.
    DC_FUNCTION(0x16e010, "SetMapParts__9CEditAreaFiP9CMapPartsfffi", void, CEditArea_SetMapParts, (Pointer<CEditArea> self, int partsId, Pointer<CMapParts> mapParts, Float x, Float y, Float z, int rotY))
    {
        Frame<0xd0> frame;
        Pointer<IntVector> cell(frame + 0xc0);
        mapParts[partsId].unitSize = self->unitSize;
        uint32_t width = CMapParts_GetWidth(mapParts + partsId);
        int height = CMapParts_GetHeight(mapParts + partsId);
        CEditArea_GetPos(self, cell, x, y, z);
        int i = 0;
        for (;;)
        {
            if (i >= int(width))
            {
                self->gridChanged = 1;
                return;
            }
            loopTurned();
            for (int i2 = 0; turn(i2 < height); i2++)
            {
                int width2 = i + (cell->x - (int(width) >> 1));
                int height2 = i2 + (cell->z - (height >> 1));
                int infoData = CMapParts_GetInfoData(mapParts + partsId, i, i2);
                if (infoData)
                {
                    CEditArea_SetCode(self, width2, height2, infoData);
                    if (infoData < 128)
                        CEditArea_AddAlt(self, width2, height2, infoData);
                    else
                    {
                        CEditArea_SetPartsNo(self, width2, height2, mapParts[partsId].index);
                        CEditArea_SetPartsID(self, width2, height2, partsId);
                        CEditArea_SetPartsExtra(self, width2, height2, mapParts[partsId].partsKind);
                    }
                }
            }
            i++;
        }
    }

    // CEditArea::DeleteMapParts(int, CMapParts *, float, float, float): it calls CEditArea::GetPos,
    // CMapParts::GetWidth, CMapParts::GetHeight, CMapParts::GetInfoData, CEditArea::GetPartsID, CEditArea::AddAlt,
    // CMapParts::GetPosition, CEditArea::GetAlt and others.
    DC_FUNCTION(0x16e210, "DeleteMapParts__9CEditAreaFiP9CMapPartsfff", void, CEditArea_DeleteMapParts, (Pointer<CEditArea> self, int partsID, Pointer<CMapParts> mapParts, Float x, Float y, Float z))
    {
        Frame<0xd0> frame;
        Pointer<DeleteMapPartsFrame> deleteMapPartsFrame(frame + 0x0);
        Pointer<IntVector> cell(frame + 0xb0);
        Pointer<FVector> out(frame + 0xc0);
        CEditArea_GetPos(self, cell, x, y, z);
        if (partsID < 0)
            return;
        int n = partsID * 7;
        Pointer<CMapParts> mapParts2(mapParts.address + n * 96);
        uint32_t width = CMapParts_GetWidth(mapParts2);
        uint32_t height = CMapParts_GetHeight(mapParts2);
        int i = 0;
        for (;;)
        {
            if (i >= int(width))
            {
                self->gridChanged = 1;
                return;
            }
            loopTurned();
            for (int i2 = 0; turn(i2 < int(height)); i2++)
            {
                int width2 = i + (cell->x - (int(width) >> 1));
                int height2 = i2 + (cell->z - (int(height) >> 1));
                int infoData = int16_t(CMapParts_GetInfoData(mapParts2, i, i2));
                if (infoData)
                {
                    if (infoData < 128)
                    {
                        int partsID2 = CEditArea_GetPartsID(self, width2, height2);
                        CEditArea_AddAlt(self, width2, height2, 0 - infoData);
                        if (partsID2 >= 0)
                        {
                            CMapParts_GetPosition(mapParts + partsID2, out);
                            deleteMapPartsFrame->pos.y = CEditArea_GetAlt(self, width2, height2);
                            mapParts[partsID2].vtable->setPositionPtr(mapParts + partsID2, out);
                        }
                    }
                    else
                    {
                        CEditArea_SetPartsNo(self, width2, height2, -1);
                        CEditArea_SetPartsID(self, width2, height2, -1);
                        CEditArea_SetPartsExtra(self, width2, height2, -1);
                        CEditArea_SetCode(self, width2, height2, -1);
                    }
                }
            }
            i++;
        }
    }

    // CEditArea::SetRiverParts(int, int): it calls CEditArea::GetPartsExtra.
    DC_FUNCTION(0x16e470, "SetRiverParts__9CEditAreaFii", int, CEditArea_SetRiverParts, (Pointer<CEditArea> self, int width, int height))
    {
        Frame<0x80> frame;
        Pointer<SetRiverPartsFrame> setRiverPartsFrame(frame + 0x0);
        if (width < 0 || width >= self->width)
            return -1;
        if (height < 0 || height >= self->height)
            return -1;
        if (CEditArea_GetPartsExtra(self, width, height) != 2)
            return -1;
        int partsExtra = CEditArea_GetPartsExtra(self, width, height - 1);
        int partsExtra2 = CEditArea_GetPartsExtra(self, width + 1, height);
        int partsExtra3 = CEditArea_GetPartsExtra(self, width, height + 1);
        int partsExtra4 = CEditArea_GetPartsExtra(self, width - 1, height);
        setRiverPartsFrame->linked[0] = partsExtra == 2;
        setRiverPartsFrame->linked[1] = partsExtra2 == 2;
        setRiverPartsFrame->linked[2] = partsExtra3 == 2;
        setRiverPartsFrame->linked[3] = partsExtra4 == 2;
        setRiverPartsFrame->linked[0] = setRiverPartsFrame->linked[0] || partsExtra == 3;
        setRiverPartsFrame->linked[1] = setRiverPartsFrame->linked[1] || partsExtra2 == 3;
        setRiverPartsFrame->linked[2] = setRiverPartsFrame->linked[2] || partsExtra3 == 3;
        setRiverPartsFrame->linked[3] = setRiverPartsFrame->linked[3] || partsExtra4 == 3;
        setRiverPartsFrame->linked[0] = setRiverPartsFrame->linked[0] || partsExtra == 5;
        setRiverPartsFrame->linked[1] = setRiverPartsFrame->linked[1] || partsExtra2 == 5;
        setRiverPartsFrame->linked[2] = setRiverPartsFrame->linked[2] || partsExtra3 == 5;
        setRiverPartsFrame->linked[3] = setRiverPartsFrame->linked[3] || partsExtra4 == 5;
        int i = 0;
        for (int i2 = 0; turn(i2 < 4); i2++)
            i += setRiverPartsFrame->linked[i2];
        int n = -1;
        int n2 = 0;
        if (i == 4)
            n = 4;
        if (i == 3)
        {
            n = 3;
            if (!setRiverPartsFrame->linked[0])
                n2 = 3;
            if (!setRiverPartsFrame->linked[1])
                n2 = 2;
            if (!setRiverPartsFrame->linked[2])
                n2 = 1;
            if (!setRiverPartsFrame->linked[3])
                n2 = 0;
        }
        if (i == 2)
        {
            if (!setRiverPartsFrame->linked[0] || !setRiverPartsFrame->linked[2])
            {
                int linked = setRiverPartsFrame->linked[1];
                if (!linked || !setRiverPartsFrame->linked[3])
                {
                    n = 1;
                    if (linked && setRiverPartsFrame->linked[2])
                        n2 = 3;
                    if (setRiverPartsFrame->linked[2] && setRiverPartsFrame->linked[3])
                        n2 = 2;
                    if (setRiverPartsFrame->linked[3] && setRiverPartsFrame->linked[0])
                        n2 = 1;
                    if (!setRiverPartsFrame->linked[0] || !linked)
                        goto L1;
                    n2 = 0;
                    goto L1;
                }
            }
            n = 2;
            if (setRiverPartsFrame->linked[0])
                n2 = 0;
            if (setRiverPartsFrame->linked[1])
                n2 = 1;
        }
    L1:
        if (i == 1)
        {
            n = 6;
            if (setRiverPartsFrame->linked[0])
                n2 = 2;
            if (setRiverPartsFrame->linked[1])
                n2 = 1;
            if (setRiverPartsFrame->linked[2])
                n2 = 0;
            if (setRiverPartsFrame->linked[3])
                n2 = 3;
        }
        if (!i)
            n = 5;
        if (n < 0)
            return -1;
        return ((n << 4) & 4080) | (n2 & 15);
    }

    // CEditArea::SetRoadParts(int, int): it calls CEditArea::GetPartsExtra.
    DC_FUNCTION(0x16e8b0, "SetRoadParts__9CEditAreaFii", int, CEditArea_SetRoadParts, (Pointer<CEditArea> self, int width, int height))
    {
        Frame<0x70> frame;
        Pointer<SetRoadPartsFrame> setRoadPartsFrame(frame + 0x0);
        if (width < 0 || width >= self->width)
            return -1;
        if (height < 0 || height >= self->height)
            return -1;
        if (CEditArea_GetPartsExtra(self, width, height) != 1)
            return -1;
        setRoadPartsFrame->linked[0] = CEditArea_GetPartsExtra(self, width, height - 1) == 1;
        setRoadPartsFrame->linked[1] = CEditArea_GetPartsExtra(self, width + 1, height) == 1;
        setRoadPartsFrame->linked[2] = CEditArea_GetPartsExtra(self, width, height + 1) == 1;
        setRoadPartsFrame->linked[3] = CEditArea_GetPartsExtra(self, width - 1, height) == 1;
        int i = 0;
        for (int i2 = 0; turn(i2 < 4); i2++)
            i += setRoadPartsFrame->linked[i2];
        int n = -1;
        int n2 = 0;
        if (i == 4)
            n = 4;
        if (i == 3)
        {
            n = 3;
            if (!setRoadPartsFrame->linked[0])
                n2 = 0;
            if (!setRoadPartsFrame->linked[1])
                n2 = 3;
            if (!setRoadPartsFrame->linked[2])
                n2 = 2;
            if (!setRoadPartsFrame->linked[3])
                n2 = 1;
        }
        if (i == 2)
        {
            if (!setRoadPartsFrame->linked[0] || !setRoadPartsFrame->linked[2])
            {
                int linked = setRoadPartsFrame->linked[1];
                if (!linked || !setRoadPartsFrame->linked[3])
                {
                    n = 1;
                    if (linked && setRoadPartsFrame->linked[2])
                        n2 = 0;
                    if (setRoadPartsFrame->linked[2] && setRoadPartsFrame->linked[3])
                        n2 = 3;
                    if (setRoadPartsFrame->linked[3] && setRoadPartsFrame->linked[0])
                        n2 = 2;
                    if (!setRoadPartsFrame->linked[0] || !linked)
                        goto L1;
                    n2 = 1;
                    goto L1;
                }
            }
            n = 2;
            if (setRoadPartsFrame->linked[0])
                n2 = 0;
            if (setRoadPartsFrame->linked[1])
                n2 = 1;
        }
    L1:
        if (i == 1)
        {
            n = 6;
            if (setRoadPartsFrame->linked[0])
                n2 = 2;
            if (setRoadPartsFrame->linked[1])
                n2 = 1;
            if (setRoadPartsFrame->linked[2])
                n2 = 0;
            if (setRoadPartsFrame->linked[3])
                n2 = 3;
        }
        if (!i)
            n = 5;
        if (n < 0)
            return -1;
        return ((n << 4) & 4080) | (n2 & 15);
    }

    // CEditArea::SearchPartsID(float, float, float): it calls CEditArea::GetPos.
    DC_FUNCTION(0x16ebe0, "SearchPartsID__9CEditAreaFfff", int, CEditArea_SearchPartsID, (Pointer<CEditArea> self, Float x, Float y, Float z))
    {
        Frame<0x30> frame;
        Pointer<IntVector> cell(frame + 0x20);
        CEditArea_GetPos(self, cell, x, y, z);
        return self->cells[cell->x * 16 + cell->z].partsId;
    }

    // CEditArea::SearchPartsExtra(float, float, float): it calls CEditArea::GetPos, CEditArea::GetPartsExtra.
    DC_FUNCTION(0x16ec40, "SearchPartsExtra__9CEditAreaFfff", int, CEditArea_SearchPartsExtra, (Pointer<CEditArea> self, Float x, Float y, Float z))
    {
        Frame<0x30> frame;
        Pointer<IntVector> cell(frame + 0x20);
        CEditArea_GetPos(self, cell, x, y, z);
        return CEditArea_GetPartsExtra(self, cell->x, cell->z);
    }

    // CEditArea::RemakeGrid(): it calls CFrameVu1::GetVisual, CEditArea::GetCode, sceVu0CopyVector.
    DC_FUNCTION(0x16ecf0, "RemakeGrid__9CEditAreaFv", void, CEditArea_RemakeGrid, (Pointer<CEditArea> self))
    {
        Pointer<CFrame> gridFrame = self->gridFrame;
        if (!gridFrame)
            return;
        Pointer<CVisualVu1> visual = CFrameVu1_GetVisual(gridFrame);
        if (!visual)
            return;
        Pointer<MdtHeader> mDTDataAddress(visual->vtable->getMDTDataAddress(visual));
        if (!mDTDataAddress)
            return;
        Pointer<FVector> vector(mDTDataAddress.address + mDTDataAddress->vertexOffset);
        int width = 0;
        for (;;)
        {
            if (width >= self->width)
            {
                self->gridFrame->attr.visualDirty = 1;
                return;
            }
            loopTurned();
            for (int j = 0; turn(j < self->height); j++)
            {
                int width2 = j * self->width;
                if (CEditArea_GetCode(self, width, j) == 129)
                {
                    Pointer<FVector> vector2 = vector + (width + width2) * 4;
                    sceVu0CopyVector(vector + (((width + width2) << 2) + 1), vector2);
                    sceVu0CopyVector(vector + (((width + width2) << 2) + 2), vector2);
                    sceVu0CopyVector(vector + (((width + width2) << 2) + 3), vector2);
                }
                else
                {
                    vector[(width + width2) * 4 + 1].x = 1.002f * self->unitSize + vector[(width + width2) * 4].x;
                    vector[(width + width2) * 4 + 1].z = vector[(width + width2) * 4].z;
                    vector[(width + width2) * 4 + 2].x = vector[(width + width2) * 4].x;
                    vector[(width + width2) * 4 + 2].z = 1.002f * self->unitSize + vector[(width + width2) * 4].z;
                    vector[(width + width2) * 4 + 3].x = 1.002f * self->unitSize + vector[(width + width2) * 4].x;
                    vector[(width + width2) * 4 + 3].z = 1.002f * self->unitSize + vector[(width + width2) * 4].z;
                }
            }
            width++;
        }
    }

    // CEditArea::GetPartsBox(CBoxVu0 *): it calls memcpy.
    DC_FUNCTION(0x16eed0, "GetPartsBox__9CEditAreaFP7CBoxVu0", void, CEditArea_GetPartsBox, (Pointer<CEditArea> self, int boxCorners))
    {
        memcpy(boxCorners, AddressOf(self, partsBoxMaxX), 32);
    }

    // CEditArea::MakePartsBox(): it calls CEditArea::GetPos.
    DC_FUNCTION(0x16ef00, "MakePartsBox__9CEditAreaFv", void, CEditArea_MakePartsBox, (Pointer<CEditArea> self))
    {
        Frame<0x60> frame;
        Pointer<FVector3> vector3(frame + 0x50);
        int n = 0;
        int k = 0;
        int k2 = 0;
        for (int width = 0; turn(width < self->width); width++)
        {
            for (int height = 0; turn(height < self->height); height++)
            {
                if (self->cells[width * 16 + height].partsNo >= 0 && self->cells[width * 16 + height].partsId >= 0)
                {
                    if (n < width)
                        n = width;
                    if (k < height)
                        k = height;
                    if (width < 0)
                        n = width;
                    if (height < k2)
                        k2 = height;
                }
            }
        }
        CEditArea_GetPos2(self, vector3, n, 0, k);
        self->partsBoxMaxX = vector3->x + self->unitSize;
        self->partsBoxMaxY = vector3->y;
        self->partsBoxMaxZ = vector3->z + self->unitSize;
        self->partsBoxMaxW = 0x3f800000;
        CEditArea_GetPos2(self, vector3, 0, 0, k2);
        self->partsBoxMinX = vector3->x;
        self->partsBoxMinY = vector3->y;
        self->partsBoxMinZ = vector3->z;
        self->partsBoxMinW = 0x3f800000;
    }

    // CEditArea::CheckAreaRect(float, float, float, int, int): it calls CEditArea::GetPos.
    DC_FUNCTION(0x16f140, "CheckAreaRect__9CEditAreaFfffii", int, CEditArea_CheckAreaRect, (Pointer<CEditArea> self, Float x, Float y, Float z, int width, int height))
    {
        Frame<0x50> frame;
        Pointer<IntVector> cell(frame + 0x40);
        CEditArea_GetPos(self, cell, x, y, z);
        int x2 = cell->x - (width >> 1);
        int width2 = width + x2 - 1;
        int z2 = cell->z - (height >> 1);
        int height2 = height + z2 - 1;
        if (x2 < 0 || z2 < 0)
            return 0;
        if (width2 < self->width && height2 < self->height)
            return 1;
        return 0;
    }

    // CEditArea::CheckParts(CMapParts *, float, float, float, int): it calls CEditArea::GetPos,
    // CEditArea::GetPartsExtra, CMapParts::SetRotY, CMapParts::GetWidth, CMapParts::GetHeight, CMapParts::GetInfoData,
    // CEditArea::GetAlt_i.
    DC_FUNCTION(0x16f200, "CheckParts__9CEditAreaFP9CMapPartsfffi", int, CEditArea_CheckParts, (Pointer<CEditArea> self, Pointer<CMapParts> mapParts, Float x, Float y, Float z, int turns))
    {
        Frame<0xc0> frame;
        Pointer<CheckPartsFrame> checkPartsFrame(frame + 0x0);
        Pointer<IntVector> cell(frame + 0xa0);
        if (!mapParts->partsInfo)
            return 0;
        CEditArea_GetPos(self, cell, x, y, z);
        if (mapParts->partsKind == 5)
        {
            if (CEditArea_GetPartsExtra(self, cell->x, cell->z) != 2)
                return 0;
            return 1;
        }
        CMapParts_SetRotY(mapParts, turns);
        int width = CMapParts_GetWidth(mapParts);
        int height = CMapParts_GetHeight(mapParts);
        for (int i = 0; turn(i < width); i++)
        {
            for (int i2 = 0; turn(i2 < height); i2++)
            {
                int width2 = i + (cell->x - (width >> 1));
                int height2 = i2 + (cell->z - (height >> 1));
                if (width2 < 0 || width2 >= self->width)
                    return 0;
                if (height2 < 0 || height2 >= self->height)
                    return 0;
                if (int16_t(CMapParts_GetInfoData(mapParts, i, i2)))
                {
                    int partsNo = self->cells[width2 * 16 + height2].partsNo;
                    int partsExtra = CEditArea_GetPartsExtra(self, width2, height2);
                    if ((mapParts->partsKind == 1 || partsExtra != 1) && partsNo >= 0)
                        return 0;
                }
            }
        }
        if (mapParts->partsKind == 2)
        {
            if (CEditArea_GetAlt_i(self, cell->x, cell->z) > 0)
                return 0;
            checkPartsFrame->neighbourExtras[0] = CEditArea_GetPartsExtra(self, cell->x + 1, cell->z);
            checkPartsFrame->neighbourExtras[1] = CEditArea_GetPartsExtra(self, cell->x - 1, cell->z);
            checkPartsFrame->neighbourExtras[2] = CEditArea_GetPartsExtra(self, cell->x, cell->z - 1);
            checkPartsFrame->neighbourExtras[3] = CEditArea_GetPartsExtra(self, cell->x, cell->z + 1);
            for (int neighbourExtra = 0; turn(neighbourExtra < 4); neighbourExtra++)
            {
                int neighbourExtras = checkPartsFrame->neighbourExtras[neighbourExtra];
                if (neighbourExtras == 3)
                    return 0;
                if (neighbourExtras == 4)
                    return 0;
                if (neighbourExtras == 5)
                    return 0;
                if (neighbourExtras == 5)
                    return 0;
            }
        }
        if (mapParts->partsKind == 4)
        {
            if (CEditArea_GetAlt_i(self, cell->x, cell->z) > 0)
                return 0;
            for (int i = -1; turn(i < width + 1); i++)
            {
                for (int i2 = -1; turn(i2 < height + 1); i2++)
                {
                    int partsExtra = CEditArea_GetPartsExtra(self, i + (cell->x - (width >> 1)), i2 + (cell->z - (height >> 1)));
                    if (partsExtra == 3)
                        return 0;
                    if (partsExtra == 2)
                        return 0;
                    if (partsExtra == 5)
                        return 0;
                }
            }
        }
        return 1;
    }

    // CEditArea::PickUpPoly(CCPoly *, float, float, float): it calls CEditArea::CheckArea, CEditArea::GetPos,
    // CEditArea::PickUpPoly.
    DC_FUNCTION(0x16f660, "PickUpPoly__9CEditAreaFP6CCPolyfff", int, CEditArea_PickUpPoly3, (Pointer<CEditArea> self, int n1_Alloc, Float x, Float y, Float z))
    {
        Frame<0x60> frame;
        Pointer<IntVector> cell(frame + 0x40);
        int pickUpPoly;
        if (!CEditArea_CheckArea(self, x, y, z))
            pickUpPoly = 0;
        else
        {
            CEditArea_GetPos(self, cell, x, y, z);
            int y2 = cell->z - 1;
            pickUpPoly = CEditArea_PickUpPoly(self, n1_Alloc, Rect(cell->x - 1, y2, 2, 2));
        }
        return pickUpPoly;
    }

    // CEditGround::SetRoadParts(float, float, float, int, int): it calls CEditGround::GetAreaCode, CEditArea::GetPos,
    // CEditArea::GetPartsID, CEditArea::SetRoadParts, CObjectFrame::SetFrame, CMapObject::GetCollisionFrame,
    // CMapParts::SetRotY.
    DC_FUNCTION(0x1a0fe0, "SetRoadParts__11CEditGroundFfffii", void, CEditGround_SetRoadParts, (Pointer<CEditGround> self, Float x, Float y, Float z, int a4, int a5))
    {
        Frame<0x80> frame;
        Pointer<IntVector> cell(frame + 0x70);
        int areaCode = CEditGround_GetAreaCode(self, x, y, z);
        if (areaCode >= 0)
        {
            Pointer<CEditArea> areas = self->areas[areaCode];
            CEditArea_GetPos(areas, cell, x, y, z);
            cell->x += a4;
            cell->z += a5;
            int partsID = CEditArea_GetPartsID(areas, cell->x, cell->z);
            if (partsID >= 0 && self->parts[partsID].partsKind == 1 && self->roadParts)
            {
                int setRoadParts = CEditArea_SetRoadParts(areas, cell->x, cell->z);
                if (setRoadParts >= 0)
                {
                    int n = (setRoadParts & 4080) >> 4;
                    int turns = setRoadParts & 15;
                    int n2 = n - 1;
                    if (n2 >= 0 && n2 < 6)
                    {
                        if (turns >= 3)
                            turns = -1;
                        for (int frame2 = 0; turn(frame2 < 4); frame2++)
                            CObjectFrame_SetFrame(AddressOf(self, parts[partsID]), self->roadParts[frame2 + (n - 1) * 168 + 44], frame2);
                        self->parts[partsID].collisionFrame = CMapObject_GetCollisionFrame(self->roadParts + (n - 1) * 168);
                        CMapParts_SetRotY(AddressOf(self, parts[partsID]), turns);
                        self->parts[partsID].index = self->roadParts[(n - 1) * 168 + 58];
                        self->parts[partsID].partsKind = self->roadParts[(n - 1) * 168 + 70];
                        int roadParts = self->roadParts.address;
                        Quad quad = *Pointer<Quad>((n - 1) * 672 + roadParts + 320);
                        *AddressOf(self, parts[partsID].bboxMaxX).as<Quad>() = *Pointer<Quad>((n - 1) * 672 + roadParts + 304);
                        *AddressOf(self, parts[partsID].bboxMinX).as<Quad>() = quad;
                    }
                }
            }
        }
    }

    // CEditGround::DeleteMapParts(int *, int *, float, float, float): it calls CEditGround::GetAreaCode,
    // CEditArea::SearchPartsID, CheckDelete, CMapParts::GetRotY, CMapParts::GetPosition, memcpy, CMapParts::SetRotY,
    // CEditArea::SetMapParts and others.
    DC_FUNCTION(0x1a1290, "DeleteMapParts__11CEditGroundFPiPifff", int, CEditGround_DeleteMapParts, (Pointer<CEditGround> self, Pointer<int> out, Pointer<int> out2, Float x, Float y, Float z))
    {
        Frame<0xd0> frame;
        Pointer<FVector> out3(frame + 0xb0);
        Pointer<FVector> out4(frame + 0xc0);
        int areaCode = CEditGround_GetAreaCode(self, x, y, z);
        int n;
        if (areaCode < 0)
            n = -1;
        else
        {
            Pointer<CEditArea> areas = self->areas[areaCode];
            int partsID = CEditArea_SearchPartsID(areas, x, y, z);
            if (partsID < 0)
                n = -1;
            else if (CheckDelete(areas, AddressOf(self, parts[partsID]), x, y, z))
                n = -1;
            else
            {
                int partsKind = self->parts[partsID].partsKind;
                if (partsKind != 3 && partsKind != 5)
                {
                    Pointer<EditPartsInfo> partsInfo = self->partsInfo;
                    if (partsInfo)
                    {
                        Pointer<EditPartRecord> partsInfo2(CEditPartsInfo_GetPartsInfo(partsInfo, self->parts[partsID].partsNo));
                        if (partsInfo2)
                        {
                            partsInfo2->placedCount--;
                            if (partsInfo2->placedCount < 0)
                                partsInfo2->placedCount = 0;
                        }
                    }
                    CMapParts_GetPosition(AddressOf(self, parts[partsID]), out4);
                    CEditArea_DeleteMapParts(areas, partsID, AddressOf(self, parts[0]), 1.0f + out4->x, out4->y, 1.0f + out4->z);
                    if (self->parts[partsID].partsKind == 2)
                    {
                        CEditGround_SetRiverParts(self, out4->x, out4->y, out4->z, 1, 0);
                        CEditGround_SetRiverParts(self, out4->x, out4->y, out4->z, 0, 1);
                        CEditGround_SetRiverParts(self, out4->x, out4->y, out4->z, -1, 0);
                        CEditGround_SetRiverParts(self, out4->x, out4->y, out4->z, 0, -1);
                    }
                    if (self->parts[partsID].partsKind == 1)
                    {
                        CEditGround_SetRoadParts(self, out4->x, out4->y, out4->z, 1, 0);
                        CEditGround_SetRoadParts(self, out4->x, out4->y, out4->z, 0, 1);
                        CEditGround_SetRoadParts(self, out4->x, out4->y, out4->z, -1, 0);
                        CEditGround_SetRoadParts(self, out4->x, out4->y, out4->z, 0, -1);
                    }
                    *out = self->parts[partsID].partsNo;
                    *out2 = self->parts[partsID].turns;
                    CMapParts_Initialize(AddressOf(self, parts[partsID]));
                    self->parts[partsID].index = -1;
                    n = partsID;
                }
                else
                {
                    int rotY = CMapParts_GetRotY(AddressOf(self, parts[partsID]));
                    CMapParts_GetPosition(AddressOf(self, parts[partsID]), out3);
                    int partsNo = self->parts[partsID].partsNo;
                    *out = partsNo;
                    memcpy(AddressOf(self, parts[partsID]), self->riverParts + 1, 672);
                    self->parts[partsID].vtable->setPositionPtr(AddressOf(self, parts[partsID]), out3);
                    CMapParts_SetRotY(AddressOf(self, parts[partsID]), rotY);
                    CEditArea_SetMapParts(areas, partsID, AddressOf(self, parts[0]), x, y, z, rotY);
                    Pointer<EditPartsInfo> partsInfo = self->partsInfo;
                    if (partsInfo)
                    {
                        Pointer<EditPartRecord> partsInfo2(CEditPartsInfo_GetPartsInfo(partsInfo, partsNo));
                        if (partsInfo2)
                        {
                            partsInfo2->placedCount--;
                            if (partsInfo2->placedCount < 0)
                                partsInfo2->placedCount = 0;
                        }
                    }
                    n = partsID;
                }
            }
        }
        return n;
    }

    // CEditGround::GetAlt(float, float, float): it calls CEditGround::GetAreaCode, CEditArea::GetAlt.
    DC_FUNCTION(0x1a1760, "GetAlt__11CEditGroundFfff", Float, CEditGround_GetAlt, (Pointer<CEditGround> self, Float x, Float y, Float z))
    {
        int areaCode = CEditGround_GetAreaCode(self, x, y, z);
        Float alt;
        if (areaCode < 0)
            alt = 0.0f;
        else
            alt = CEditArea_GetAlt2(self->areas[areaCode], x, y, z);
        return alt;
    }

    // CEditGround::GetAlt_i(float, float, float): it calls CEditGround::GetAreaCode, CEditArea::GetAlt_i.
    DC_FUNCTION(0x1a17f0, "GetAlt_i__11CEditGroundFfff", int, CEditGround_GetAlt_i, (Pointer<CEditGround> self, Float x, Float y, Float z))
    {
        int areaCode = CEditGround_GetAreaCode(self, x, y, z);
        int alt_i;
        if (areaCode < 0)
            alt_i = 0;
        else
            alt_i = CEditArea_GetAlt_i2(self->areas[areaCode], x, y, z);
        return alt_i;
    }

    // CEditGround::GetPartsID(float, float, float): it calls CEditGround::GetAreaCode, CEditArea::SearchPartsID.
    DC_FUNCTION(0x1a18d0, "GetPartsID__11CEditGroundFfff", int, CEditGround_GetPartsID, (Pointer<CEditGround> self, Float x, Float y, Float z))
    {
        int areaCode = CEditGround_GetAreaCode(self, x, y, z);
        int partsID;
        if (areaCode < 0)
            partsID = -1;
        else
            partsID = CEditArea_SearchPartsID(self->areas[areaCode], x, y, z);
        return partsID;
    }

    // CEditGround::GetParts(float, float, float): it calls CEditGround::GetPartsID.
    DC_FUNCTION(0x1a1960, "GetParts__11CEditGroundFfff", Pointer<CMapParts>, CEditGround_GetParts, (Pointer<CEditGround> self, Float x, Float y, Float z))
    {
        int partsID = CEditGround_GetPartsID(self, x, y, z);
        if (partsID < 0)
            return nullptr;
        int n = partsID * 7;
        return Pointer<CMapParts>(self.address + n * 96 + 48);
    }

    // CEditGround::CheckEffect(): a leaf (no calls).
    DC_FUNCTION(0x1a19c0, "CheckEffect__11CEditGroundFv", int, CEditGround_CheckEffect, (Pointer<CEditGround> self))
    {
        return self->effectTime > 0;
    }

    // CEditGround::SetBuildEffect(int): it calls CMapParts::GetPosition.
    DC_FUNCTION(0x1a19e0, "SetBuildEffect__11CEditGroundFi", void, CEditGround_SetBuildEffect, (Pointer<CEditGround> self, int effectPart))
    {
        Frame<0x50> frame;
        Pointer<FVector> out(frame + 0x40);
        if (effectPart < 0)
            return;
        if (effectPart >= 128)
            return;
        if (self->parts[effectPart].partsKind)
            return;
        self->effectPart = effectPart;
        self->effectTime = 15;
        CMapParts_GetPosition(AddressOf(self, parts[effectPart]), out);
        self->effectTo = out->y;
        out->y += 50.0f;
        self->parts[effectPart].vtable->setPositionPtr(AddressOf(self, parts[effectPart]), out);
        self->effectFrom = out->y;
        self->effectStep = (self->effectTo - self->effectFrom) / Float(self->effectTime);
    }

    // CEditGround::EffectTask(): it calls CMapParts::GetPosition.
    DC_FUNCTION(0x1a1b20, "EffectTask__11CEditGroundFv", void, CEditGround_EffectTask, (Pointer<CEditGround> self))
    {
        Frame<0x40> frame;
        Pointer<FVector> out(frame + 0x30);
        int flag = 1;
        int effectPart = self->effectPart;
        if (effectPart >= 0 && effectPart < 128)
            flag = 0;
        int n = flag & 255 || self->effectTime <= 0 || self->parts[effectPart].index < 0;
        if (n & 255)
        {
            self->effectPart = -1;
            self->effectTime = -1;
            return;
        }
        self->effectTime--;
        int effectPart2 = self->effectPart;
        int n2 = effectPart2 * 7;
        CMapParts_GetPosition(self.address + n2 * 96 + 48, out);
        out->y += self->effectStep;
        int effectPart3 = self->effectPart;
        self->parts[effectPart3].vtable->setPositionPtr(AddressOf(self, parts[effectPart3]), out);
        if (self->effectTime > 0)
            return;
        out->y = self->effectTo;
        int effectPart4 = self->effectPart;
        self->parts[effectPart4].vtable->setPositionPtr(AddressOf(self, parts[effectPart4]), out);
    }

    // CEditGround::SetFocusParts(float, float, float): it calls CEditGround::GetAreaCode, CEditArea::SearchPartsID,
    // CheckDelete, CEditGround::GetPartsID.
    DC_FUNCTION(0x1a1d00, "SetFocusParts__11CEditGroundFfff", void, CEditGround_SetFocusParts, (Pointer<CEditGround> self, Float x, Float y, Float z))
    {
        self->focusPart = -1;
        int areaCode = CEditGround_GetAreaCode(self, x, y, z);
        if (areaCode >= 0)
        {
            Pointer<CEditArea> areas = self->areas[areaCode];
            int partsID = CEditArea_SearchPartsID(areas, x, y, z);
            if (partsID >= 0)
            {
                int n = partsID * 7;
                if (!CheckDelete(areas, self.address + n * 96 + 48, x, y, z))
                    self->focusPart = CEditGround_GetPartsID(self, x, y, z);
            }
        }
    }

    // CEditGround::EditAreaClip(CCamera *, float): it calls CCamera::GetPos, CCamera::GetRef, sceVu0SubVector,
    // CEditGround::GetAreaCode, sceVu0Normalize, sceVu0ScaleVector, sceVu0AddVector, sceVu0CopyVector and others.
    DC_FUNCTION(0x1a1e30, "EditAreaClip__11CEditGroundFP7CCameraf", void, CEditGround_EditAreaClip, (Pointer<CEditGround> self, Pointer<CCamera> camera2, Float a2))
    {
        Frame<0x170> frame;
        Pointer<EditAreaClipFrame> editAreaClipFrame(frame + 0x0);
        Pointer<FVector> r(frame + 0x90);
        Pointer<FVector> offset2(frame + 0xa0);
        Pointer<FVector> pos(frame + 0xb0);
        Pointer<FVector> ref(frame + 0xc0);
        Pointer<FVector> delta(frame + 0xd0);
        Pointer<FVector> delta2(frame + 0xe0);
        Pointer<FVector> vector(frame + 0xf0);
        Pointer<FVector> delta3(frame + 0x110);
        Pointer<FVector> vector2(frame + 0x120);
        Pointer<FVector> vector3(frame + 0x130);
        Pointer<FVector> vector4(frame + 0x140);
        Pointer<FVector> vector5(frame + 0x150);
        Pointer<FVector> vector6(frame + 0x160);
        copyBytes(pos, 0x26ae50, 16);
        if (!camera2)
        {
            sceVu0CopyVector(pos, ref);
            sceVu0CopyVector(delta, ref);
        }
        else
        {
            CCamera_GetPos(camera2, pos);
            CCamera_GetRef(camera2, ref);
            sceVu0SubVector(delta, ref, pos);
            if (CEditGround_GetAreaCode(self, pos->x, pos->y, pos->z) < 0)
            {
                sceVu0SubVector(delta2, ref, pos);
                delta2->y = 0.0f;
                sceVu0Normalize(delta2, delta2);
                sceVu0ScaleVector(delta2, delta2, 500.0f);
                sceVu0AddVector(ref, pos, delta2);
            }
        }
        Float f = 0.0f;
        for (int areaDepth = 0; turn(areaDepth < 4); areaDepth++)
        {
            Pointer<CEditArea> areas = self->areas[areaDepth];
            if (!areas)
                break;
            CEditArea_GetOffset(areas, offset2);
            Float unitAlt = 2.0f * CEditArea_GetUnitAlt(areas);
            offset2->y -= unitAlt;
            offset2->w = 1.0f;
            sceVu0CopyVector(r, offset2);
            Float unitSize = CEditArea_GetUnitSize(areas);
            Float width = unitSize * Float(CEditArea_GetWidth(areas));
            editAreaClipFrame->box[0].x += width;
            Float unitAlt2 = 32.0f * CEditArea_GetUnitAlt(areas);
            editAreaClipFrame->box[0].y += unitAlt2;
            Float unitSize2 = CEditArea_GetUnitSize(areas);
            Float height = unitSize2 * Float(CEditArea_GetHeight(areas));
            editAreaClipFrame->box[0].z += height;
            editAreaClipFrame->areaDepths[areaDepth] = -1.0f;
            editAreaClipFrame->areaDots[areaDepth] = -1.0f;
            if (MGClipBox(r))
                self->areaShown[areaDepth] = 0;
            else
            {
                self->areaShown[areaDepth] = 1;
                sceVu0AddVector(vector2, r, offset2);
                sceVu0ScaleVector(vector2, vector2, 0.5f);
                sceVu0SubVector(delta3, vector2, pos);
                Float sceVu0InnerProduct2 = sceVu0InnerProduct(delta3, delta);
                editAreaClipFrame->areaDots[areaDepth] = sceVu0InnerProduct2;
                if (sceVu0InnerProduct2 > 0.0f)
                    f += 1.0f;
                sceVu0CopyVector(vector5, r);
                vector5->y = 0.0f;
                sceVu0CopyVector(vector6, offset2);
                vector6->y = 0.0f;
                Float x = editAreaClipFrame->box[0].x;
                vector3->x = x;
                vector3->y = 0.0f;
                Float z = offset2->z;
                vector3->z = z;
                Float x2 = offset2->x;
                vector4->x = x2;
                vector4->y = 0.0f;
                Float z2 = editAreaClipFrame->box[0].z;
                vector4->z = z2;
                int n = 0;
                int n2 = 0;
                Float x3 = ref->x;
                if (x3 < x2)
                    n = -1;
                if (x3 > x)
                    n = 1;
                Float z3 = ref->z;
                if (z3 < z)
                    n2 = -1;
                if (z3 > z2)
                    n2 = 1;
                if (n < 0 && n2 < 0)
                    editAreaClipFrame->areaDepths[areaDepth] = DistVector2(ref, vector6);
                else if (!n && n2 < 0)
                {
                    Float areaDepths = z3 - vector6->z;
                    if (areaDepths < 0.0f)
                        areaDepths = -areaDepths;
                    editAreaClipFrame->areaDepths[areaDepth] = areaDepths;
                }
                else if (n > 0 && n2 < 0)
                    editAreaClipFrame->areaDepths[areaDepth] = DistVector2(ref, vector3);
                else if (n < 0 && !n2)
                {
                    Float areaDepths = x3 - vector6->x;
                    if (areaDepths < 0.0f)
                        areaDepths = -areaDepths;
                    editAreaClipFrame->areaDepths[areaDepth] = areaDepths;
                }
                else if (!n && !n2)
                    editAreaClipFrame->areaDepths[areaDepth] = 0.0f;
                else if (n > 0 && !n2)
                {
                    Float areaDepths = x3 - vector5->x;
                    if (areaDepths < 0.0f)
                        areaDepths = -areaDepths;
                    editAreaClipFrame->areaDepths[areaDepth] = areaDepths;
                }
                else if (n < 0 && n2 > 0)
                    editAreaClipFrame->areaDepths[areaDepth] = DistVector2(ref, vector4);
                else if (!n && n2 > 0)
                {
                    Float areaDepths = z3 - vector5->z;
                    if (areaDepths < 0.0f)
                        areaDepths = -areaDepths;
                    editAreaClipFrame->areaDepths[areaDepth] = areaDepths;
                }
                else if (n > 0 && n2 > 0)
                    editAreaClipFrame->areaDepths[areaDepth] = DistVector2(ref, vector5);
                if (a2 > 0.0f && editAreaClipFrame->areaDepths[areaDepth] > a2)
                    self->areaShown[areaDepth] = 0;
            }
        }
        if (a2 < 0.0f)
            self->clipDist = -1.0f;
        else
        {
            int n = -1;
            int n2 = -1;
            for (int area = 0; turn(area < 4); area++)
            {
                if (!self->areas[area])
                    break;
                if (self->areaShown[area])
                {
                    Float areaDepths = editAreaClipFrame->areaDepths[area];
                    if (areaDepths >= 0.0f)
                    {
                        if (n < 0)
                        {
                            n = area;
                            n2 = fptosi(areaDepths);
                        }
                        else if (Float(n2) > areaDepths)
                        {
                            n = area;
                            n2 = fptosi(areaDepths);
                        }
                    }
                }
            }
            int town = self->town;
            if (town != 2)
            {
                if (town == 1)
                {
                    if (editAreaClipFrame->areaDepths[0] <= vector->z)
                    {
                        if (self->areaShown[0])
                        {
                            self->areaShown[0] = 1;
                            self->areaShown[2] = 0;
                        }
                    }
                    else if (self->areaShown[2])
                    {
                        self->areaShown[0] = 0;
                        self->areaShown[2] = 1;
                    }
                    if (a2 <= 0.0f)
                        self->clipDist = -1.0f;
                    else
                    {
                        Float clipDist = self->clipDist;
                        if (clipDist < 0.0f || clipDist >= 1200.0f)
                        {
                            self->clipX = pos->x;
                            self->clipY = pos->y;
                            self->clipZ = pos->z;
                            self->clipDist = 1200.0f;
                        }
                    }
                }
            }
            else
            {
                for (int area = 0; turn(area < 4); area++)
                {
                    if (!self->areas[area])
                        break;
                    if (area == n)
                        self->areaShown[area] = 1;
                    else
                        self->areaShown[area] = 0;
                    Float areaDepths = editAreaClipFrame->areaDepths[area];
                    if (areaDepths > 0.0f && areaDepths < 600.0f)
                        self->areaShown[area] = 1;
                }
            }
        }
    }

    // CEditGround::GetRandomPlanePos(float *, float (*)[4], int, float *): it calls CEditArea::GetWidth,
    // CEditArea::GetHeight, CEditArea::GetPartsID, CEditArea::GetPartsExtra, CEditArea::GetPos, CEditArea::GetAlt,
    // DistVector, CEditArea::GetAlt_i and others.
    DC_FUNCTION(0x1a26d0, "GetRandomPlanePos__11CEditGroundFPfPA4_fiPf", int, CEditGround_GetRandomPlanePos, (Pointer<CEditGround> self, Pointer<Float> r5, Pointer<FMatrix> r6, int r7, Pointer<Float> r8))
    {
        Frame<0x2120> frame;
        Pointer<GetRandomPlanePosFrame> getRandomPlanePosFrame(frame + 0x0);
        Pointer<ArgSpills> argSpills(frame + 0xb0);
        Pointer<ArgSpills> argSpills2(frame + 0xc0);
        Pointer<ArgSpills> argSpills3(frame + 0xc8);
        Pointer<ArgSpills> argSpills4(frame + 0xdc);
        Pointer<FVector> vector(frame + 0x20f0);
        Pointer<FVector3> vector3(frame + 0x2100);
        Pointer<FVector3> vector32(frame + 0x2110);
        argSpills4->r5 = r5.as<VillagerInfo>();
        argSpills3->r6 = r6;
        argSpills2->r7 = r7;
        argSpills->r8 = r8.as<EditEffectInfo>();
        int cell = 0;
        int i = 0;
        int area = 0;
        while (self->areas[area])
        {
            i++;
            area++;
            loopTurned();
        }
        if (!i)
            return 0;
        for (int area2 = 0; turn(area2 < i); area2++)
        {
            getRandomPlanePosFrame->areaWidth = CEditArea_GetWidth(self->areas[area2]);
            getRandomPlanePosFrame->areaHeight = CEditArea_GetHeight(self->areas[area2]);
            for (int width = 2; turn(width < int(getRandomPlanePosFrame->areaWidth - 2)); width++)
            {
                for (int height = 2; turn(height < int(getRandomPlanePosFrame->areaHeight - 2)); height++)
                {
                    if (CEditArea_GetPartsID(self->areas[area2], width, height) < 0 || CEditArea_GetPartsExtra(self->areas[area2], width, height) == 1)
                    {
                        int flag = 0;
                        CEditArea_GetPos2(self->areas[area2], vector3, width, 0, height);
                        getRandomPlanePosFrame->partPos.x = vector3->x;
                        getRandomPlanePosFrame->partPos.y = CEditArea_GetAlt(self->areas[area2], width, height);
                        getRandomPlanePosFrame->partPos.z = vector3->z;
                        Pointer<EditEffectInfo> r82 = argSpills->r8;
                        if (asFloat(*AddressOf(r82, gap000[12]).as<uint32_t>()) > 0.0f)
                        {
                            Float distVector = DistVector2(r82, vector);
                            if (distVector > asFloat(*AddressOf(argSpills->r8, gap000[12]).as<uint32_t>()))
                                flag = 1;
                        }
                        for (int r72 = 0; turn(r72 < argSpills2->r7); r72++)
                        {
                            getRandomPlanePosFrame->pointOffset = r72 << 4;
                            Float distVector = DistVector2(argSpills3->r6.address + getRandomPlanePosFrame->pointOffset, vector);
                            if (distVector < asFloat(*Pointer<uint32_t>(getRandomPlanePosFrame->pointOffset + argSpills3->r6.address + 12)))
                            {
                                flag = 1;
                                break;
                            }
                        }
                        if (CEditArea_GetAlt_i(self->areas[area2], width, height) <= 0 && !flag)
                        {
                            getRandomPlanePosFrame->cells[cell] = (area2 << 16) | (width | (height << 8));
                            cell++;
                        }
                    }
                }
            }
        }
        if (!cell)
            return 0;
        int n = rand();
        int cells = getRandomPlanePosFrame->cells[n % cell];
        int width = cells & 255;
        int height = (cells >> 8) & 255;
        int area2 = (cells >> 16) & 255;
        CEditArea_GetPos2(self->areas[area2], vector32, width, 0, height);
        Float f = 0.5f * CEditArea_GetUnitSize(self->areas[area2]);
        *argSpills4->r5.as<uint32_t>() = (vector32->x + f).bits;
        Float alt = CEditArea_GetAlt(self->areas[0], width, height);
        *AddressOf(argSpills4->r5, name[4]).as<uint32_t>() = alt.bits;
        Float f2 = 0.5f * CEditArea_GetUnitSize(self->areas[area2]);
        *AddressOf(argSpills4->r5, name[8]).as<uint32_t>() = (vector32->z + f2).bits;
        return 1;
    }

    // CEditGround::GetNearParts(CMapParts **, int, CBoxVu0 *, CBoxVu0 *): it calls CMapParts::CheckBox,
    // CMapParts::CheckBox2.
    DC_FUNCTION(0x1a2a90, "GetNearParts__11CEditGroundFPP9CMapPartsiP7CBoxVu0P7CBoxVu0", int, CEditGround_GetNearParts, (Pointer<CEditGround> self, int a1, int a2, int boxCorners, int a4))
    {
        Pointer<int> words(a1);
        int n = a4;
        int i = 0;
        Pointer<CMapParts> mapParts = AddressOf(self, parts[0]);
        int i2 = 0;
        while (turn(i2 < 128))
        {
            if (mapParts->index >= 0 && CMapParts_CheckBox(mapParts, boxCorners))
            {
                if (i >= a2)
                    return i;
                *words = mapParts.address;
                words++;
                i++;
            }
            i2++;
            mapParts++;
        }
        if (!n)
            n = boxCorners;
        for (int morePart = 0; turn(morePart < 64); morePart++)
        {
            if (self->moreParts[morePart].index >= 0)
            {
                Pointer<CMapParts> mapParts2 = AddressOf(self, moreParts[morePart]);
                if (CMapParts_CheckBox2(mapParts2, n))
                {
                    if (i >= a2)
                        return i;
                    *words = mapParts2.address;
                    words++;
                    i++;
                }
            }
        }
        return i;
    }

    // CEditGround::Clear(): it calls CMapParts::Initialize, CEditArea::Clear, CEditPartsInfo::Clear,
    // CEditPartsInfo::GetPartsInfo, CEditArea::GetPos, CEditGround::SetMapParts.
    DC_FUNCTION(0x1a5510, "Clear__11CEditGroundFv", void, CEditGround_Clear, (Pointer<CEditGround> self))
    {
        Frame<0x70> frame;
        Pointer<FVector3> vector3(frame + 0x60);
        for (int i = 0; turn(i < 128); i++)
        {
            int n = i * 7;
            CMapParts_Initialize(self.address + n * 96 + 48);
        }
        for (int area = 0; turn(area < 4); area++)
        {
            Pointer<CEditArea> areas = self->areas[area];
            if (areas)
                CEditArea_Clear(areas);
            self->areaShown[area] = 1;
        }
        self->effectTime = -1;
        self->effectPart = -1;
        self->effectFrom = 0.0f;
        self->effectTo = 0.0f;
        self->effectStep = 0.0f;
        Pointer<EditPartsInfo> partsInfo = self->partsInfo;
        if (partsInfo)
            CEditPartsInfo_Clear(partsInfo);
        if (self->town != 1)
            return;
        Pointer<EditPartRecord> partsInfo2(CEditPartsInfo_GetPartsInfo(self->partsInfo, 16));
        int inUse = partsInfo2->inUse;
        partsInfo2->totalCount += 6;
        partsInfo2->inUse = 0;
        CEditArea_GetPos2(self->areas[0], vector3, 5, 0, 0);
        CEditGround_SetMapParts(self, 16, vector3->x, vector3->y, vector3->z, 0);
        CEditArea_GetPos2(self->areas[0], vector3, 2, 0, 7);
        CEditGround_SetMapParts(self, 16, vector3->x, vector3->y, vector3->z, 0);
        CEditArea_GetPos2(self->areas[1], vector3, 3, 0, 5);
        CEditGround_SetMapParts(self, 16, vector3->x, vector3->y, vector3->z, 0);
        CEditArea_GetPos2(self->areas[1], vector3, 11, 0, 3);
        CEditGround_SetMapParts(self, 16, vector3->x, vector3->y, vector3->z, 0);
        CEditArea_GetPos2(self->areas[2], vector3, 4, 0, 0);
        CEditGround_SetMapParts(self, 16, vector3->x, vector3->y, vector3->z, 0);
        CEditArea_GetPos2(self->areas[2], vector3, 3, 0, 7);
        CEditGround_SetMapParts(self, 16, vector3->x, vector3->y, vector3->z, 0);
        partsInfo2->placedCount = 0;
        partsInfo2->totalCount -= 6;
        partsInfo2->inUse = inUse;
    }

    // CEditGround::Initialize(): it calls CMapParts::Initialize, CEditGround::Clear.
    DC_FUNCTION(0x1a5800, "Initialize__11CEditGroundFv", void, CEditGround_Initialize, (Pointer<CEditGround> self))
    {
        self->town = 0;
        self->partsTable = nullptr;
        self->riverParts = nullptr;
        self->roadParts = nullptr;
        self->partsInfo = nullptr;
        for (int area = 0; turn(area < 4); area++)
        {
            self->areas[area] = nullptr;
            self->areaShown[area] = 1;
        }
        for (int i = 0; turn(i < 64); i++)
        {
            int n = i * 7;
            CMapParts_Initialize(self.address + n * 96 + 0x15f40);
        }
        for (int i = 0; turn(i <= 0); i++)
            Pointer<CEditGround>(i * 4 + self.address)->word20740 = 0;
        for (int water = 0; turn(water < 4); water++)
            self->waters[water].on = 0;
        for (int peoplePoint = 0; turn(peoplePoint < 128); peoplePoint++)
            self->peoplePoints[peoplePoint] = nullptr;
        self->peoplePointCount = 0;
        self->waterOff = 0;
        CEditGround_Clear(self);
        self->clipDist = -1.0f;
    }

    // CEditGround::RemakeGrid(): a leaf (no calls).
    DC_FUNCTION(0x1a59b0, "RemakeGrid__11CEditGroundFv", void, CEditGround_RemakeGrid, (Pointer<CEditGround> self))
    {
        for (int area = 0; turn(area < 4); area++)
        {
            Pointer<CEditArea> areas = self->areas[area];
            if (areas)
                areas->gridChanged = 1;
        }
    }

    // CheckDelete(CEditArea *, CMapParts *, float, float, float): it calls CEditArea::GetPos, CEditArea::GetMapNo,
    // CEditArea::GetAreaID.
    DC_FUNCTION(0x1a5b20, "CheckDelete__FP9CEditAreaP9CMapPartsfff", int, CheckDelete, (Pointer<CEditArea> editArea, Pointer<CMapParts> mapParts, Float x, Float y, Float z))
    {
        Frame<0x60> frame;
        Pointer<IntVector> cell(frame + 0x50);
        CEditArea_GetPos(editArea, cell, x, y, z);
        int x2 = cell->x;
        int z2 = cell->z;
        if (CEditArea_GetMapNo(editArea) == 1 && mapParts->partsKind != 3)
        {
            int areaID = CEditArea_GetAreaID(editArea);
            switch (areaID)
            {
            case 0:
                if (x2 == 5 && !z2)
                    return 1;
                if (x2 == 2 && z2 == 7)
                    return 1;
                break;
            case 1:
                if (x2 == 3 && z2 == 5)
                    return 1;
                if (x2 == 11 && z2 == 3)
                    return 1;
                break;
            case 2:
                if (x2 == 4 && !z2)
                    return 1;
                if (x2 == 3 && z2 == 7)
                    return 1;
                break;
            }
        }
        return 0;
    }

    // CPartsCursor::Draw(float *, int, int): it calls sceVu0CopyVector, CFrame::SetPosition, CFrame::SetRotation,
    // CFrame::SetScale, MGDraw.
    DC_FUNCTION(0x1a5cb0, "Draw__12CPartsCursorFPfii", void, CPartsCursor_Draw, (Pointer<CPartsCursor> self, Pointer<Float> pos, int width, int height))
    {
        Frame<0xc0> frame;
        Pointer<FVector> position(frame + 0xa0);
        Pointer<FVector> vector(frame + 0xb0);
        int n = width << 1;
        int n2 = height << 1;
        sceVu0CopyVector(vector, pos);
        vector->x -= 0.5f * (self->unitSize * Float(width));
        vector->z -= 0.5f * (self->unitSize * Float(height));
        vector->x += 0.25f * self->unitSize;
        vector->z += 0.25f * self->unitSize;
        sceVu0CopyVector(position, vector);
        for (int i = 0; turn(i < n); i++)
        {
            position->z = vector->z;
            for (int i2 = 0; turn(i2 < n2); i2++)
            {
                int n3 = 2;
                int n4 = 0;
                if (!i && !i2)
                    n3 = 0;
                if (i > 0 && i < n - 1 && !i2)
                {
                    n3 = 1;
                    n4 = 2;
                }
                if (i == n - 1 && !i2)
                {
                    n3 = 0;
                    n4 = -1;
                }
                if (i == n - 1 && i2 > 0 && i2 < n2 - 1)
                {
                    n3 = 1;
                    n4 = 1;
                }
                if (i == n - 1 && i2 == n2 - 1)
                {
                    n3 = 0;
                    n4 = 2;
                }
                if (i > 0 && i < n - 1 && i2 == n2 - 1)
                {
                    n3 = 1;
                    n4 = 0;
                }
                if (!i && i2 == n2 - 1)
                {
                    n3 = 0;
                    n4 = 1;
                }
                if (!i && i2 > 0 && i2 < n2 - 1)
                {
                    n3 = 1;
                    n4 = -1;
                }
                CFrame_SetPosition(*Pointer<uint32_t>(n3 * 4 + self.address + 8), position);
                CFrame_SetRotation(*Pointer<uint32_t>(n3 * 4 + self.address + 8), 0.0f, 1.5707964f * Float(n4), 0.0f);
                Float x = self->unitSize / 100.0f;
                CFrame_SetScale2(*Pointer<uint32_t>(n3 * 4 + self.address + 8), x, x, x);
                MGDraw(*Pointer<uint32_t>(n3 * 4 + self.address + 8));
                position->z += 0.5f * self->unitSize;
            }
            position->x += 0.5f * self->unitSize;
        }
    }

    // CEditGround::RequestCheck(): it calls memset, CEditGround::NornRequest, CEditGround::MatatagiRequest,
    // CEditGround::QueensRequest, CEditGround::MuskaRequest, CEditGround::YellowRequest, CEditPartsInfo::CheckComplete.
    DC_FUNCTION(0x1a5fe0, "RequestCheck__11CEditGroundFv", void, CEditGround_RequestCheck, (Pointer<CEditGround> self))
    {
        Frame<0x1890> frame;
        Pointer<RequestCheckFrame> requestCheckFrame2(frame + 0x0);
        Pointer<uint8_t> bytes(frame + 0x0);
        memset(AddressOf(requestCheckFrame2, partsByNo[0]), 0, 6144);
        Pointer<CMapParts> partsByNo = AddressOf(self, parts[0]);
        for (int count2 = 0; turn(count2 < 24); count2++)
        {
            requestCheckFrame2->counts[count2] = 0;
            self->partsInfo->requests[count2] = 0;
        }
        int i = 0;
        Pointer<RequestCheckFrame> requestCheckFrame(nullptr);
        while (turn(i < 128))
        {
            if (partsByNo->index >= 0)
            {
                int partsNo = partsByNo->partsNo;
                if (partsNo >= 0 && partsNo < 24)
                {
                    requestCheckFrame = Pointer<RequestCheckFrame>((partsNo << 8) + bytes.address);
                    int counts = requestCheckFrame2->counts[partsNo];
                    requestCheckFrame2->counts[partsNo] = counts + 1;
                    requestCheckFrame->partsByNo[counts] = partsByNo;
                }
            }
            i++;
            partsByNo++;
        }
        switch (int(self->town))
        {
        case 0:
            CEditGround_NornRequest(self, AddressOf(requestCheckFrame2, partsByNo[0]), requestCheckFrame);
            break;
        case 1:
            CEditGround_MatatagiRequest(self, AddressOf(requestCheckFrame2, partsByNo[0]), requestCheckFrame);
            break;
        case 2:
            CEditGround_QueensRequest(self, AddressOf(requestCheckFrame2, partsByNo[0]), requestCheckFrame);
            break;
        case 3:
            CEditGround_MuskaRequest(self, AddressOf(requestCheckFrame2, partsByNo[0]), requestCheckFrame);
            break;
        case 4:
            CEditGround_YellowRequest(self, AddressOf(requestCheckFrame2, partsByNo[0]), requestCheckFrame);
            break;
        }
        for (int request = 0; turn(request < 24); request++)
        {
            if (!CEditPartsInfo_CheckComplete(self->partsInfo, request))
                self->partsInfo->requests[request] = 0;
        }
    }

    // CEditGround::MatatagiRequest(CMapParts (**)[64]): it calls CEditArea::ChainWorkClear, CEditArea::CheckRiverChain,
    // CEditGround::CheckPartsRect, CEditGround::GetRectParts, CEditArea::GetPartsRect, CMapParts::GetPosition,
    // CEditGround::GetAlt_i.
    DC_FUNCTION(0x1a6d90, "MatatagiRequest__11CEditGroundFPA64_P9CMapParts", void, CEditGround_MatatagiRequest, (Pointer<CEditGround> self, Pointer<MapPartsRow> mapPartsRow, Pointer<CMapParts> requestCheckFrame))
    {
        Frame<0x8e0> frame;
        Pointer<MatatagiRequestFrame> matatagiRequestFrame(frame + 0x0);
        Pointer<IntRect> intRect(frame + 0x440);
        Pointer<IntRect> intRect2(frame + 0x450);
        Pointer<IntRect> intRect3(frame + 0x460);
        Pointer<FVector> out(frame + 0x470);
        Pointer<IntRect> intRect4(frame + 0x480);
        Pointer<FVector> out2(frame + 0x490);
        Pointer<IntRect> intRect5(frame + 0x8a0);
        self->partsInfo->goalCount = 10;
        Pointer<CEditArea> area = self->areas[0];
        if (!area)
            return;
        if (!self->areas[1])
            return;
        if (!self->areas[2])
            return;
        CEditArea_ChainWorkClear(area);
        int riverChain = CEditArea_CheckRiverChain(self->areas[0], 5, 0, 2, 7);
        CEditArea_ChainWorkClear(self->areas[1]);
        int n = riverChain & CEditArea_CheckRiverChain(self->areas[1], 3, 5, 11, 3);
        CEditArea_ChainWorkClear(self->areas[2]);
        if (n & CEditArea_CheckRiverChain(self->areas[2], 4, 0, 3, 7))
            self->partsInfo->requests[16] = 1;
        if (mapPartsRow->parts[0])
        {
            if (CEditGround_CheckPartsRect(self, 0, 0, Rect(0, 0, 4, 1)))
                self->partsInfo->requests[0] = 1;
            if (CEditGround_CheckPartsRect(self, 0, 1, Rect(0, 5, 1, 1)))
                self->partsInfo->requests[0] = 1;
        }
        if (mapPartsRow->parts[64])
        {
            intRect->h = 0;
            intRect->w = 0;
            intRect->y = 0;
            intRect->x = 0;
            CEditGround_GetRectParts(self, intRect, mapPartsRow->parts[64], 1);
            int partsRect = CEditArea_GetPartsRect(self->areas[mapPartsRow->parts[64]->areaNo], intRect, AddressOf(matatagiRequestFrame, parts[0]), 256);
            int i = 0;
            for (int part = 0; turn(part < partsRect); part++)
            {
                if (self->parts[matatagiRequestFrame->parts[part]].partsNo == 15)
                    i++;
                if (i >= 4)
                {
                    self->partsInfo->requests[1] = 1;
                    break;
                }
            }
        }
        if (mapPartsRow->parts[128])
        {
            intRect2->h = 0;
            intRect2->w = 0;
            intRect2->y = 0;
            intRect2->x = 0;
            CEditGround_GetRectParts(self, intRect2, mapPartsRow->parts[128], 3);
            int areaNo = mapPartsRow->parts[128]->areaNo;
            if (CEditGround_CheckPartsRect(self, 11, areaNo, intRect2))
                self->partsInfo->requests[2] = 1;
            if (CEditGround_CheckPartsRect(self, 12, areaNo, intRect2))
                self->partsInfo->requests[2] = 1;
            if (CEditGround_CheckPartsRect(self, 13, areaNo, intRect2))
                self->partsInfo->requests[2] = 1;
        }
        if (mapPartsRow->parts[192])
        {
            intRect3->h = 0;
            intRect3->w = 0;
            intRect3->y = 0;
            intRect3->x = 0;
            CEditGround_GetRectParts(self, intRect3, mapPartsRow->parts[192], 4);
            if (CEditGround_CheckPartsRect(self, 14, mapPartsRow->parts[192]->areaNo, intRect3))
                self->partsInfo->requests[3] = 1;
        }
        if (mapPartsRow->parts[256])
        {
            if (CEditGround_CheckPartsRect(self, 4, 2, Rect(0, 5, 7, 3)))
                self->partsInfo->requests[4] = 1;
        }
        Pointer<CMapParts> parts2 = mapPartsRow->parts[320];
        if (parts2)
        {
            CMapParts_GetPosition(parts2, out);
            if (CEditGround_GetAlt_i(self, out->x, out->y, out->z) > 0)
                self->partsInfo->requests[5] = 1;
        }
        if (mapPartsRow->parts[384] && mapPartsRow->parts[192])
        {
            intRect4->h = 0;
            intRect4->w = 0;
            intRect4->y = 0;
            intRect4->x = 0;
            CEditGround_GetRectParts(self, intRect4, mapPartsRow->parts[192], 3);
            if (CEditGround_CheckPartsRect(self, 6, mapPartsRow->parts[192]->areaNo, intRect4))
                self->partsInfo->requests[6] = 1;
        }
        Pointer<CMapParts> parts3 = mapPartsRow->parts[448];
        if (parts3)
        {
            CMapParts_GetPosition(parts3, out2);
            if (CEditGround_GetAlt_i(self, out2->x, out2->y, out2->z) > 0)
                self->partsInfo->requests[7] = 1;
        }
        if (!mapPartsRow->parts[896])
            return;
        intRect5->h = 0;
        intRect5->w = 0;
        intRect5->y = 0;
        intRect5->x = 0;
        CEditGround_GetRectParts(self, intRect5, mapPartsRow->parts[896], 1);
        int partsRect = CEditArea_GetPartsRect(self->areas[mapPartsRow->parts[896]->areaNo], intRect5, AddressOf(matatagiRequestFrame, parts2[0]), 256);
        int i = 0;
        for (int i2 = 0; turn(i2 < partsRect); i2++)
        {
            int partsNo = self->parts[matatagiRequestFrame->parts2[i2]].partsNo;
            if (partsNo == 16)
                i++;
            if (partsNo == 17)
                i++;
            if (partsNo == 11)
                i++;
            if (partsNo == 12)
                i++;
            if (partsNo == 13)
                i++;
            if (i >= 14)
            {
                self->partsInfo->requests[14] = 1;
                return;
            }
        }
    }

    // CEditGround::QueensRequest(CMapParts (**)[64]): it calls CEditGround::CheckPartsRect, CEditGround::GetRectParts,
    // CMapParts::GetRotY.
    DC_FUNCTION(0x1a73f0, "QueensRequest__11CEditGroundFPA64_P9CMapParts", void, CEditGround_QueensRequest, (Pointer<CEditGround> self, Pointer<MapPartsRow> mapPartsRow, Pointer<CMapParts> requestCheckFrame))
    {
        Frame<0xb0> frame;
        Pointer<IntRect> intRect(frame + 0x30);
        Pointer<IntRect> intRect2(frame + 0x40);
        Pointer<IntRect> intRect3(frame + 0x50);
        Pointer<IntRect> intRect4(frame + 0x60);
        Pointer<IntRect> intRect5(frame + 0x70);
        Pointer<IntRect> intRect6(frame + 0x80);
        self->partsInfo->goalCount = 10;
        if (!self->areas[0])
            return;
        if (!self->areas[1])
            return;
        if (!self->areas[2])
            return;
        if (mapPartsRow->parts[0])
        {
            if (CEditGround_CheckPartsRect(self, 0, 1, Rect(0, 0, 1, 7)))
                self->partsInfo->requests[0] = 1;
            if (CEditGround_CheckPartsRect(self, 0, 2, Rect(0, 0, 1, 8)))
                self->partsInfo->requests[0] = 1;
        }
        if (mapPartsRow->parts[64] && mapPartsRow->parts[640])
        {
            intRect->h = 0;
            intRect->w = 0;
            intRect->y = 0;
            intRect->x = 0;
            CEditGround_GetRectParts(self, intRect, mapPartsRow->parts[640], 3);
            if (CEditGround_CheckPartsRect(self, 1, mapPartsRow->parts[640]->areaNo, intRect))
                self->partsInfo->requests[1] = 1;
        }
        if (mapPartsRow->parts[128] && mapPartsRow->parts[512])
        {
            intRect2->h = 0;
            intRect2->w = 0;
            intRect2->y = 0;
            intRect2->x = 0;
            CEditGround_GetRectParts(self, intRect2, mapPartsRow->parts[512], 2);
            if (CEditGround_CheckPartsRect(self, 2, mapPartsRow->parts[512]->areaNo, intRect2))
                self->partsInfo->requests[2] = 1;
        }
        if (mapPartsRow->parts[192] && mapPartsRow->parts[64])
        {
            intRect3->h = 0;
            intRect3->w = 0;
            intRect3->y = 0;
            intRect3->x = 0;
            CEditGround_GetRectParts(self, intRect3, mapPartsRow->parts[64], 2);
            if (CEditGround_CheckPartsRect(self, 3, mapPartsRow->parts[64]->areaNo, intRect3))
                self->partsInfo->requests[3] = 1;
        }
        Pointer<CMapParts> parts2 = mapPartsRow->parts[256];
        if (parts2)
        {
            Pointer<CMapParts> parts3 = mapPartsRow->parts[576];
            if (!parts3)
                self->partsInfo->requests[4] = 1;
            else if (parts2->areaNo != parts3->areaNo)
                self->partsInfo->requests[4] = 1;
        }
        Pointer<CMapParts> parts3 = mapPartsRow->parts[320];
        if (parts3 && !CMapParts_GetRotY(parts3))
            self->partsInfo->requests[5] = 1;
        Pointer<CMapParts> parts4 = mapPartsRow->parts[384];
        if (parts4 && mapPartsRow->parts[704] && CMapParts_GetRotY(parts4) == -1)
        {
            intRect4->h = 0;
            intRect4->w = 0;
            intRect4->y = 0;
            intRect4->x = 0;
            CEditGround_GetRectParts(self, intRect4, mapPartsRow->parts[704], 3);
            if (CEditGround_CheckPartsRect(self, 6, mapPartsRow->parts[704]->areaNo, intRect4))
                self->partsInfo->requests[6] = 1;
        }
        Pointer<CMapParts> parts5 = mapPartsRow->parts[448];
        if (parts5 && !parts5->areaNo)
            self->partsInfo->requests[7] = 1;
        if (mapPartsRow->parts[512])
        {
            intRect5->h = 0;
            intRect5->w = 0;
            intRect5->y = 0;
            intRect5->x = 0;
            CEditGround_GetRectParts2(self, intRect5, mapPartsRow->parts[512], 0, 3);
            if (CEditGround_CheckPartsRect(self, 13, mapPartsRow->parts[512]->areaNo, intRect5))
                self->partsInfo->requests[8] = 1;
        }
        if (!mapPartsRow->parts[576])
            return;
        if (!mapPartsRow->parts[512])
            return;
        intRect6->h = 0;
        intRect6->w = 0;
        intRect6->y = 0;
        intRect6->x = 0;
        CEditGround_GetRectParts(self, intRect6, mapPartsRow->parts[512], 1);
        if (!CEditGround_CheckPartsRect(self, 9, mapPartsRow->parts[512]->areaNo, intRect6))
            return;
        self->partsInfo->requests[9] = 1;
    }

    // CheckRot(CMapParts *, CMapParts *, int): it calls CMapParts::GetRotY.
    DC_FUNCTION(0x1a7890, "CheckRot__FP9CMapPartsP9CMapPartsi", int, CheckRot, (Pointer<CMapParts> mapParts, Pointer<CMapParts> mapParts2, int a2))
    {
        if (!mapParts || !mapParts2)
            return 0;
        int i = a2 + CMapParts_GetRotY(mapParts);
        int rotY = CMapParts_GetRotY(mapParts2);
        if (i >= 3)
            i -= 4;
        if (i < -1)
            i += 4;
        return i == rotY;
    }

    // CEditArea::GetGrid(CVector3<f> *, float, float, float): it calls CEditArea::GetPos.
    DC_FUNCTION(0x16ec90, "GetGrid__9CEditAreaFP11CVector3<f>fff", void, CEditArea_GetGrid, (Pointer<CEditArea> self, int a1, Float x, Float y, Float z))
    {
        Frame<0x40> frame;
        Pointer<IntVector> cell(frame + 0x30);
        CEditArea_GetPos(self, cell, x, y, z);
        CEditArea_GetPos2(self, a1, cell->x, cell->y, cell->z);
    }

    // CEditArea::PickUpPoly(CCPoly *, CRect<i>): it calls CEditArea::GetCode, CEditArea::GetPos, memset,
    // sceVu0CopyVector.
    DC_FUNCTION(0x16f730, "PickUpPoly__9CEditAreaFP6CCPoly8CRect<i>", int, CEditArea_PickUpPoly, (Pointer<CEditArea> self, int a1, Pointer<IntRect> intRect))
    {
        Frame<0x120> frame;
        Pointer<PickUpPolyFrame> pickUpPolyFrame(frame + 0x0);
        Pointer<FVector3> vector3(frame + 0xb0);
        Pointer<FVector> vector(frame + 0xc0);
        Pointer<FVector> vector2(frame + 0xd0);
        Pointer<FVector> vector4(frame + 0xe0);
        Pointer<FVector> vector5(frame + 0xf0);
        Pointer<FVector> vector6(frame + 0x100);
        Pointer<CollisionPoly> collisionPoly(a1);
        *Pointer<Quad>(frame + 0xa0) = *intRect.as<Quad>();
        int i = 0;
        for (int width = pickUpPolyFrame->area.x; turn(width < pickUpPolyFrame->area.x + pickUpPolyFrame->area.w); width++)
        {
            int y = pickUpPolyFrame->area.y;
            for (int j = y; turn(j < y + pickUpPolyFrame->area.h); j++)
            {
                if (width >= 0 && width < self->width && j >= 0 && j < self->height && CEditArea_GetCode(self, width, j) != 129)
                {
                    CEditArea_GetPos2(self, vector3, width, 0, j);
                    memset(AddressOf(pickUpPolyFrame, attr40), 0, 16);
                    *Pointer<uint16_t>(frame + 0x112) = sound[self->mapNo * 2];
                    *vector = {vector3->x - 0.01f * self->unitSize, vector3->y, vector3->z - 0.01f * self->unitSize, 1.0f};
                    sceVu0CopyVector(vector2, vector);
                    sceVu0CopyVector(vector4, vector);
                    sceVu0CopyVector(vector5, vector);
                    Float unitSize = self->unitSize;
                    vector2->x = 0.02f * unitSize + (vector->x + unitSize);
                    Float unitSize2 = self->unitSize;
                    vector4->z = 0.02f * unitSize2 + (vector->z + unitSize2);
                    Float unitSize3 = self->unitSize;
                    vector5->x = 0.02f * unitSize3 + (vector->x + unitSize3);
                    Float unitSize4 = self->unitSize;
                    vector5->z = 0.02f * unitSize4 + (vector->z + unitSize4);
                    *vector6 = {0.0f, 1.0f, 0.0f, 0.0f};
                    sceVu0CopyVector(collisionPoly, vector);
                    sceVu0CopyVector(AddressOf(collisionPoly, vertices[1]), vector2);
                    sceVu0CopyVector(AddressOf(collisionPoly, vertices[2]), vector4);
                    sceVu0CopyVector(AddressOf(collisionPoly, normal), vector6);
                    Float attr44 = asFloat(pickUpPolyFrame->attr44);
                    Float word48 = asFloat(pickUpPolyFrame->word48);
                    Float word4C = asFloat(pickUpPolyFrame->word4C);
                    collisionPoly->attr40 = pickUpPolyFrame->attr40;
                    collisionPoly->attr44 = attr44.bits;
                    collisionPoly->word48 = word48.bits;
                    collisionPoly->word4C = word4C.bits;
                    sceVu0CopyVector(collisionPoly + 1, vector4);
                    sceVu0CopyVector(collisionPoly.address + 96, vector2);
                    sceVu0CopyVector(collisionPoly.address + 112, vector5);
                    sceVu0CopyVector(collisionPoly.address + 128, vector6);
                    Float attr442 = asFloat(pickUpPolyFrame->attr44);
                    Float word482 = asFloat(pickUpPolyFrame->word48);
                    Float word4C2 = asFloat(pickUpPolyFrame->word4C);
                    (collisionPoly + 1).as<CollisionPoly>()->attr40 = pickUpPolyFrame->attr40;
                    (collisionPoly + 1).as<CollisionPoly>()->attr44 = attr442.bits;
                    (collisionPoly + 1).as<CollisionPoly>()->word48 = word482.bits;
                    (collisionPoly + 1).as<CollisionPoly>()->word4C = word4C2.bits;
                    collisionPoly += 2;
                    i += 2;
                }
            }
        }
        return i;
    }

    // CEditGround::CheckPartsRect(int, int, CRect<i> &): it calls CEditArea::GetPartsRect.
    DC_FUNCTION(0x1a61e0, "CheckPartsRect__11CEditGroundFiiR8CRect<i>", int, CEditGround_CheckPartsRect, (Pointer<CEditGround> self, int partsNo, int area, Pointer<IntRect> intRect))
    {
        Frame<0x430> frame;
        Pointer<CheckPartsRectFrame> checkPartsRectFrame(frame + 0x0);
        if (area < 0 || area >= 4)
            return 0;
        Pointer<CEditArea> areas = self->areas[area];
        if (!areas)
            return 0;
        int partsRect = CEditArea_GetPartsRect(areas, intRect, AddressOf(checkPartsRectFrame, parts[0]), 256);
        for (int part = 0; turn(part < partsRect); part++)
        {
            if (self->parts[checkPartsRectFrame->parts[part]].partsNo == partsNo)
                return 1;
        }
        return 0;
    }

    // CEditGround::GetRectParts(CRect<i> *, CMapParts *, int): it calls CMapParts::GetPosition,
    // CEditGround::GetAreaCode, CEditArea::GetPos, CMapParts::GetWidth, CMapParts::GetHeight.
    DC_FUNCTION(0x1a62c0, "GetRectParts__11CEditGroundFP8CRect<i>P9CMapPartsi", void, CEditGround_GetRectParts, (Pointer<CEditGround> self, Pointer<IntRect> intRect, Pointer<CMapParts> mapParts, int a3))
    {
        Frame<0xa0> frame;
        Pointer<FVector> out(frame + 0x70);
        Pointer<IntVector> cell(frame + 0x80);
        Pointer<uint32_t> values(frame + 0x90);
        values[0] = 0;
        values[1] = 0;
        values[2] = 0;
        values[3] = 0;
        *intRect.as<Quad>() = *values.as<Quad>();
        if (!mapParts)
            return;
        CMapParts_GetPosition(mapParts, out);
        int areaCode = CEditGround_GetAreaCode(self, out->x, out->y, out->z);
        if (areaCode < 0)
            return;
        if (areaCode >= 4)
            return;
        Pointer<CEditArea> areas = self->areas[areaCode];
        if (!areas)
            return;
        CEditArea_GetPos(areas, cell, out->x, out->y, out->z);
        int width = CMapParts_GetWidth(mapParts);
        int height = CMapParts_GetHeight(mapParts);
        intRect->x = cell->x - (width >> 1) - a3;
        intRect->y = cell->z - (height >> 1) - a3;
        int n = a3 << 1;
        intRect->w = width + n;
        intRect->h = height + n;
    }

    // CEditGround::GetRectParts(CRect<i> *, CMapParts *, int, int): it calls CMapParts::GetPosition,
    // CEditGround::GetAreaCode, CEditArea::GetPos, CMapParts::GetRotY, CMapParts::SetRotY, CMapParts::GetWidth,
    // CMapParts::GetHeight.
    DC_FUNCTION(0x1a6410, "GetRectParts__11CEditGroundFP8CRect<i>P9CMapPartsii", void, CEditGround_GetRectParts2, (Pointer<CEditGround> self, Pointer<IntRect> intRect, Pointer<CMapParts> mapParts, int a3, int a4))
    {
        Frame<0xf0> frame;
        Pointer<GetRectPartsFrame> getRectPartsFrame(frame + 0x0);
        Pointer<FVector> out(frame + 0xc0);
        Pointer<IntVector> cell(frame + 0xd0);
        getRectPartsFrame->empty.x = 0;
        getRectPartsFrame->empty.y = 0;
        getRectPartsFrame->empty.w = 0;
        getRectPartsFrame->empty.h = 0;
        *intRect.as<Quad>() = *Pointer<Quad>(frame + 0xe0);
        if (!mapParts)
            return;
        CMapParts_GetPosition(mapParts, out);
        int areaCode = CEditGround_GetAreaCode(self, out->x, out->y, out->z);
        if (areaCode < 0)
            return;
        if (areaCode >= 4)
            return;
        Pointer<CEditArea> areas = self->areas[areaCode];
        if (!areas)
            return;
        CEditArea_GetPos(areas, cell, out->x, out->y, out->z);
        int rotY = CMapParts_GetRotY(mapParts);
        CMapParts_SetRotY(mapParts, 0);
        uint32_t width = CMapParts_GetWidth(mapParts);
        int height = CMapParts_GetHeight(mapParts);
        CMapParts_SetRotY(mapParts, rotY);
        int n = a3 - (int(width) >> 1);
        int n2 = a4 - (height >> 1);
        int n3 = 0;
        int n4 = 0;
        int n5 = width;
        int i = n5 & 1;
        if (n5 < 0 && i)
            i -= 2;
        if (i == 1)
        {
            int i2 = height & 1;
            if (height < 0 && i2)
                i2 -= 2;
            if (!i2)
            {
                if (rotY == -1)
                    n3 = -1;
                if (rotY == 2)
                    n4 = -1;
            }
        }
        if (!i)
        {
            int i2 = height & 1;
            if (height < 0 && i2)
                i2 -= 2;
            if (i2 == 1)
            {
                if (rotY == 1)
                    n4 = -1;
                if (rotY == 2)
                    n3 = -1;
            }
        }
        if (!i)
        {
            int i2 = height & 1;
            if (height < 0 && i2)
                i2 -= 2;
            if (!i2)
            {
                if (rotY == -1)
                    n3 = -1;
                if (rotY == 1)
                    n4 = -1;
                if (rotY == 2)
                {
                    n3 = -1;
                    n4 = -1;
                }
            }
        }
        int rotY2 = CMapParts_GetRotY(mapParts);
        uint32_t n6 = 0;
        int n7 = 0;
        switch (rotY2)
        {
        case -1:
            n6 = 0 - n2;
            n7 = n;
            break;
        case 0:
            n6 = n;
            n7 = n2;
            break;
        case 1:
            n6 = n2;
            n7 = 0 - n;
            break;
        case 2:
            n6 = 0 - n;
            n7 = 0 - n2;
            break;
        }
        intRect->x = n3 + (cell->x + n6);
        intRect->y = n4 + (cell->z + n7);
        intRect->w = 1;
        intRect->h = 1;
    }

    // CEditGround::GetRectDirParts(CRect<i> *, CMapParts *, int, int): it calls CMapParts::GetPosition,
    // CEditGround::GetAreaCode, CEditArea::GetPos, CMapParts::GetWidth, CMapParts::GetHeight, CMapParts::GetRotY.
    DC_FUNCTION(0x1a6750, "GetRectDirParts__11CEditGroundFP8CRect<i>P9CMapPartsii", void, CEditGround_GetRectDirParts, (Pointer<CEditGround> self, Pointer<IntRect> intRect, Pointer<CMapParts> mapParts, int a3, int h))
    {
        Frame<0xb0> frame;
        Pointer<FVector> out(frame + 0x80);
        Pointer<IntVector> cell(frame + 0x90);
        Pointer<uint32_t> values(frame + 0xa0);
        values[0] = 0;
        values[1] = 0;
        values[2] = 0;
        values[3] = 0;
        *intRect.as<Quad>() = *values.as<Quad>();
        if (!mapParts)
            return;
        CMapParts_GetPosition(mapParts, out);
        int areaCode = CEditGround_GetAreaCode(self, out->x, out->y, out->z);
        if (areaCode < 0)
            return;
        if (areaCode >= 4)
            return;
        Pointer<CEditArea> areas = self->areas[areaCode];
        if (!areas)
            return;
        CEditArea_GetPos(areas, cell, out->x, out->y, out->z);
        int width = CMapParts_GetWidth(mapParts);
        int height = CMapParts_GetHeight(mapParts);
        int i = a3 + CMapParts_GetRotY(mapParts);
        if (i >= 3)
            i -= 4;
        if (i < -1)
            i += 4;
        if (i < -1)
            return;
        if (i >= 3)
            return;
        int i2 = i & 1;
        if (i < 0 && i2)
            i2 -= 2;
        if (i2)
        {
            intRect->w = h;
            intRect->h = height;
            if (i == 1)
            {
                intRect->x = cell->x - (width >> 1) - intRect->w;
                intRect->y = cell->z - (height >> 1);
                return;
            }
            intRect->x = width + (cell->x - (width >> 1));
            intRect->y = cell->z - (height >> 1);
            return;
        }
        intRect->w = width;
        intRect->h = h;
        if (!i)
        {
            intRect->x = cell->x - (width >> 1);
            intRect->y = cell->z - (height >> 1) - intRect->h;
            return;
        }
        intRect->x = cell->x - (width >> 1);
        intRect->y = height + (cell->z - (height >> 1));
    }

    // ED_SPRITE::ED_SPRITE(): it calls CTexture::CTexture.
    DC_FUNCTION(0x199f50, "__ct__9ED_SPRITEFv", Pointer<EdSprite>, ED_SPRITE_construct, (Pointer<EdSprite> self))
    {
        CTexture_construct(AddressOf(self, texture));
        return self;
    }

    // CEditGround::CEditGround(): it calls __construct_array, CEditGround::Initialize.
    DC_FUNCTION(0x1a59f0, "__ct__11CEditGroundFv", Pointer<CEditGround>, CEditGround_construct, (Pointer<CEditGround> self))
    {
        game_construct_array(AddressOf(self, parts[0]), 0x19a960, 0, 672, 128);
        game_construct_array(AddressOf(self, waters[0]), 0x1a5ae0, 0, 944, 4);
        game_construct_array(AddressOf(self, moreParts[0]), 0x19a960, 0, 672, 64);
        self->groundModelState = 0;
        self->peoplePoints[0] = nullptr;
        self->groundModel1 = nullptr;
        self->groundModel0 = nullptr;
        self->word20748 = 1.0f;
        CEditGround_Initialize(self);
        return self;
    }

    // CGroundWater::CGroundWater(): it calls CWater::CWater.
    DC_FUNCTION(0x1a5ae0, "__ct__12CGroundWaterFv", Pointer<CGroundWater>, CGroundWater_construct, (Pointer<CGroundWater> self))
    {
        CWater_construct(AddressOf(self, water));
        return self;
    }
}
