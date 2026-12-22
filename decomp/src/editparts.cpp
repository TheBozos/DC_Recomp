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
        constexpr int32_t kParts = 24;
        constexpr uint32_t kObjects = 0x30, kObjectSize = 0x2a0;     // CEditGround: 128 placed objects at + 0x30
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

    DC_FUNCTION(0x199fd0, "GetPartsInfo__14CEditPartsInfoFi", int, CEditPartsInfo_GetPartsInfo, (int self, int a1))
    {
        uint32_t n = self;
        if (a1 >= 0 && a1 < kParts)
            return n + a1 * kPartsInfoSize + kPartsInfo;
        return 0;
    }

    // int CheckPartsInfo(EDITPARTS_INFO *): whether the part is in use (+ 0x08) with a count above 0 (+ 0x18).
    DC_FUNCTION(0x199f90, "CheckPartsInfo__FP14EDITPARTS_INFO", int, CheckPartsInfo, (int a0))
    {
        if (*Pointer<uint32_t>(a0 + 8) && int(*Pointer<uint32_t>(a0 + 24)) > 0)
            return 1;
        return 0;
    }

    // int CEditPartsInfo::CheckComplete(int i): part i's six pieces all done: none with a state >= 0 (+ 0x24) and
    // + 0x2C zero. The original's registers: v0 the part (GetPartsInfo's answer), a1 the piece's index, a0 the piece,
    // v1 what it last read; its loop's head 0x19A050.
    DC_FUNCTION(0x19a020, "CheckComplete__14CEditPartsInfoFi", int, CEditPartsInfo_CheckComplete, (int self, int i))
    {
        int partsInfo = CEditPartsInfo_GetPartsInfo(self, i);
        if (!partsInfo)
            return 0;
        for (int i2 = 0; turn(i2 < 6); i2++)
        {
            if (int(*Pointer<uint32_t>(i2 * 32 + partsInfo + 36)) >= 0 && !*Pointer<uint32_t>(i2 * 32 + partsInfo + 44))
                return 0;
        }
        return 1;
    }

    // CEditObject *CEditGround::GetPartsObject(int id): the placed object with that id (+ 0xF0) among those in use
    // (+ 0xE8 >= 0), nullptr (v0 cleared whole) if none. v0 walks the objects, a0 counts them, v1 what it last
    // compared; its loop's head 0x1A1890.
    DC_FUNCTION(0x1a1880, "GetPartsObject__11CEditGroundFi", int, CEditGround_GetPartsObject, (int self, int id))
    {
        Pointer<CMapParts> mapParts(self + kObjects);
        int i = 0;
        while (turn(i < kObjectCount))
        {
            if (mapParts->index >= 0 && mapParts->partsNo == id)
                return mapParts.address;
            i++;
            mapParts = Pointer<CMapParts>(mapParts.address + kObjectSize);
        }
        return 0;
    }

    // CSprite *GetSprite(int i): one of the 16 sprites, nullptr (v0 cleared whole) out of range.
    DC_FUNCTION(0x18a150, "GetSprite__Fi", int, GetSprite, (int i))
    {
        if (i < 0)
            return 0;
        if (i >= kSpriteCount)
            return 0;
        return (g_Sprite + i * 136).address;
    }

    // CEditArea: a grid over the town, origin (+ 0x10, + 0x14, + 0x18), cell sizes (+ 0x20 across x and z, + 0x24 up),
    // cells (+ 0x08 across, + 0x0C deep), each cell's code at + 0x38 + 0x1C0 i + 0x1C j.

    // int CEditArea::CheckArea(float x, float y, float z): (x, z) inside the grid, edges included. 1, or v0 cleared
    // whole; f0-f3 and FCR31.C as the original's compares leave them.
    DC_FUNCTION(0x16f090, "CheckArea__9CEditAreaFfff", int, CEditArea_CheckArea, (int self, Float x4, Float y, Float z))
    {
        uint32_t n = *Pointer<uint32_t>(self + 16);
        uint32_t n2 = *Pointer<uint32_t>(self + 24);
        uint32_t n3 = *Pointer<uint32_t>(self + 32);
        if (x4 < Float::raw(n))
            return 0;
        if (z < Float::raw(n2))
            return 0;
        if (x4 > Float::raw(n) + Float::raw(n3) * Float(int(*Pointer<uint32_t>(self + 8))))
            return 0;
        if (z <= Float::raw(n2) + Float::raw(n3) * Float(int(*Pointer<uint32_t>(self + 12))))
            return 1;
        return 0;
    }

    // int CEditArea::GetCode(int i, int j): the cell's code, -1 outside the grid. v1 the row (this + 0x1C0 i) when
    // both are inside.
    DC_FUNCTION(0x16dbd0, "GetCode__9CEditAreaFii", int, CEditArea_GetCode, (int self, int i, int j))
    {
        bool c;
        if (i < 0)
            c = false;
        else
            c = i < int(*Pointer<uint32_t>(self + 8));
        if (!c)
            return -1;
        bool c2;
        if (j < 0)
            c2 = false;
        else
            c2 = j < int(*Pointer<uint32_t>(self + 12));
        if (c2)
            return *Pointer<uint32_t>(self + i * 448 + j * 28 + 56);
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
    DC_FUNCTION(0x1a16b0, "GetAreaCode__11CEditGroundFfff", int, CEditGround_GetAreaCode, (int self, Float x4, Float y4, Float z))
    {
        for (int i = 0; turn(i < 4); i++)
        {
            int n = *Pointer<uint32_t>(i * 4 + self + 4);
            if (!n)
                break;
            if (CEditArea_CheckArea(n, x4, y4, z))
                return i;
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
    DC_FUNCTION(0x19a280, "Clear__14CEditPartsInfoFv", void, CEditPartsInfo_Clear, (int self))
    {
        for (int i = 0; turn(i < 24); i++)
            Member(EditPartRecord, placedCount, uint32_t(i * 232 + self + 112)) = 0;
    }

    // void CEditPartsInfo::Initialize(int, EPARTS_INFO_HEADER *): the info set up from its header.
    DC_FUNCTION(0x19a740, "Initialize__14CEditPartsInfoFiP18EPARTS_INFO_HEADER", void, CEditPartsInfo_Initialize2, (int self, int a1, Pointer<EditPartsInfoHeader> a2))
    {
        Pointer<EditPartRecord>(a1 * 232 + self + 100)->partNo = a1;
        Member(EditPartRecord, inUse, uint32_t(a1 * 232 + self + 108)) = 0;
        Member(EditPartRecord, flags, uint32_t(a1 * 232 + self + 104)) = 0;
        Member(EditPartRecord, placedCount, uint32_t(a1 * 232 + self + 112)) = 0;
        int i = 0;
        for (;;)
        {
            if (i >= 6)
            {
                Member(EditPartRecord, width, uint32_t(a1 * 232 + self + 128)) = a2->width;
                Member(EditPartRecord, depth, uint32_t(a1 * 232 + self + 132)) = a2->depth;
                Member(EditPartRecord, header, uint32_t(a1 * 232 + self + 328)) = a2;
                return;
            }
            loopTurned();
            i++;
        }
    }

    // int CEditPartsInfo::GetRequest(int): a part's request.
    DC_FUNCTION(0x19a140, "GetRequest__14CEditPartsInfoFi", int, CEditPartsInfo_GetRequest, (Pointer<EditPartsInfo> self, int a1))
    {
        if (a1 >= 0 && a1 < 24)
            return self->requests[a1];
        return 0;
    }

    // int CEditPartsInfo::GetCompEvent(int): whether a part's event is completed (GetPartsInfo).
    DC_FUNCTION(0x19a100, "GetCompEvent__14CEditPartsInfoFi", int, CEditPartsInfo_GetCompEvent, (int self, int a1))
    {
        Pointer<EditPartRecord> partsInfo(CEditPartsInfo_GetPartsInfo(self, a1));
        if (!partsInfo)
            return 0;
        return partsInfo->flags & 1;
    }

    // void CEditPartsInfo::SetCompEvent(int, int): a part's event marked completed.
    DC_FUNCTION(0x19a0a0, "SetCompEvent__14CEditPartsInfoFii", void, CEditPartsInfo_SetCompEvent, (int self, int a1, int a2))
    {
        Pointer<EditPartRecord> partsInfo(CEditPartsInfo_GetPartsInfo(self, a1));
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
    DC_FUNCTION(0x19a210, "GetNextParts__14CEditPartsInfoFi", int, CEditPartsInfo_GetNextParts, (int self, int a1))
    {
        int i = a1;
        do
        {
            i++;
            int partsInfo = CEditPartsInfo_GetPartsInfo(self, i);
            if (!partsInfo)
                return -1;
            if (CheckPartsInfo(partsInfo))
                return i;
        } while (turn(true));
    }

    // int CEditPartsInfo::GetNextPartsNum(int): the parts left (CheckPartsInfo).
    DC_FUNCTION(0x19a180, "GetNextPartsNum__14CEditPartsInfoFi", int, CEditPartsInfo_GetNextPartsNum, (int self, int a1))
    {
        int i = 0;
        for (int i2 = a1 + 1; turn(i2 < 24); i2++)
        {
            int partsInfo = CEditPartsInfo_GetPartsInfo(self, i2);
            if (!partsInfo)
                return i;
            if (CheckPartsInfo(partsInfo))
                i++;
        }
        return i;
    }

    // void CEditPartsInfo::Initialize(int): a village's info set up from its Atla parts data.
    DC_FUNCTION(0x19a570, "Initialize__14CEditPartsInfoFi", void, CEditPartsInfo_Initialize, (Pointer<EditPartRecord> self, int a1))
    {
        Frame<0x100> frame;
        Pointer<uint8_t> bytes(frame + 0x40);
        memset(bytes, 0, 188);
        for (int i = 0; turn(i < 6); i++)
            *Pointer<uint32_t>(i * 28 + (frame + 0) + 88) = -1;
        Pointer<EditPartsInfo>(self.address)->word1624 = 0;
        Pointer<AtlaPartsData> editAtraPartsData;
        for (int i = 0; turn(i < 24); i++)
        {
            if (a1 >= 0 && a1 < 6)
                editAtraPartsData = Pointer<AtlaPartsData>(GetEditAtraPartsData(a1, i));
            else
                editAtraPartsData = Pointer<AtlaPartsData>(bytes.address);
            Pointer<EditPartRecord>(i * 232 + self.address + 100)->partNo = i;
            Member(EditPartRecord, inUse, i * 232 + self.address + 108) = 0;
            Member(EditPartRecord, flags, i * 232 + self.address + 104) = 0;
            Member(EditPartRecord, totalCount, int(AddressOf(self, pieces[2].names[i * 58 + 3]).address)) = editAtraPartsData->count;
            Member(EditPartRecord, placedCount, i * 232 + self.address + 112) = 0;
            Member(EditPartRecord, icon, int(AddressOf(self, pieces[2].names[i * 58 + 1]).address)) = editAtraPartsData->icon;
            Member(EditPartRecord, atla14, int(AddressOf(self, pieces[2].names[i * 58 + 2]).address)) = editAtraPartsData->value10;
            for (int i2 = 0; turn(i2 < 6); i2++)
            {
                Pointer<EditPartsInfo>(self.address)->records[i].pieces[i2].tipId = editAtraPartsData->pieces[i2].tipId;
                Pointer<EditPartsInfo>(self.address)->records[i].pieces[i2].word04 = editAtraPartsData->pieces[i2].word04;
                Pointer<EditPartsInfo>(self.address)->records[i].pieces[i2].got = 0;
                self->pieces[i2 + 3].names[i * 58 + 1] = 0;
                for (int i3 = 0; turn(i3 < 4); i3++)
                {
                    self->pieces[i2 + 3].names[i * 58 + i3 + 1] = 0;
                    int names = editAtraPartsData->pieces[i2].names[i3];
                    if (names && *Pointer<uint8_t>(names))
                        self->pieces[i2 + 3].names[i * 58 + i3 + 1] = names;
                }
                Pointer<EditPartsInfo>(self.address)->records[i].pieces[i2].person = editAtraPartsData->pieces[i2].person;
            }
        }
    }

    // void CEditPartsInfo::Load(int, CSaveData *, int): a village's info loaded from the save data.
    DC_FUNCTION(0x19a3f0, "Load__14CEditPartsInfoFiP9CSaveDatai", void, CEditPartsInfo_Load, (Pointer<EditPartRecord> self, int a1, int a2, int a3))
    {
        if (a1 < 0)
            return;
        if (a1 >= 6)
            return;
        CEditPartsInfo_Initialize(self, a1);
        Pointer<SaveGround> grdData(CSaveData_GetGrdData(a2, a1));
        if (!grdData)
            return;
        if (a3)
            Pointer<EditPartsInfo>(self.address)->goalCount = grdData->goalCount;
        for (int i = 0; turn(i < 24); i++)
        {
            Pointer<SavePartInfo> editPartsInfo2(CSaveData_GetEditPartsInfo(a2, a1, i));
            if (editPartsInfo2)
            {
                Member(EditPartRecord, inUse, i * 232 + self.address + 108) = editPartsInfo2->inUse;
                Member(EditPartRecord, flags, i * 232 + self.address + 104) = editPartsInfo2->flags;
                if (a3)
                {
                    Member(EditPartRecord, placedCount, i * 232 + self.address + 112) = editPartsInfo2->placedCount;
                    Pointer<EditPartsInfo>(self.address)->requests[i] = grdData->requests[i];
                }
                int totalCount = editPartsInfo2->totalCount;
                if (totalCount > 0)
                    Member(EditPartRecord, totalCount, int(AddressOf(self, pieces[2].names[i * 58 + 3]).address)) = totalCount;
                for (int i2 = 0; turn(i2 < 6); i2++)
                    Member(EditPartPiece, got, i2 * 32 + (i * 232 + self.address) + 144) = editPartsInfo2->piecesGot[i2];
            }
        }
    }

    // void CEditPartsInfo::Save(int, CSaveData *): a village's info saved to the save data.
    DC_FUNCTION(0x19a2c0, "Save__14CEditPartsInfoFiP9CSaveData", void, CEditPartsInfo_Save, (Pointer<EditPartRecord> self, int a1, int a2))
    {
        Pointer<SaveGround> grdData(CSaveData_GetGrdData(a2, a1));
        if (!grdData)
            return;
        grdData->goalCount = Pointer<EditPartsInfo>(self.address)->goalCount;
        for (int i = 0; turn(i < 24); i++)
        {
            grdData->requests[i] = Pointer<EditPartsInfo>(self.address)->requests[i];
            Pointer<SavePartInfo> editPartsInfo2(CSaveData_GetEditPartsInfo(a2, a1, i));
            if (editPartsInfo2)
            {
                editPartsInfo2->inUse = Member(EditPartRecord, inUse, i * 232 + self.address + 108);
                editPartsInfo2->flags = Member(EditPartRecord, flags, i * 232 + self.address + 104);
                editPartsInfo2->placedCount = Member(EditPartRecord, placedCount, i * 232 + self.address + 112);
                editPartsInfo2->totalCount = Member(EditPartRecord, totalCount, int(AddressOf(self, pieces[2].names[i * 58 + 3]).address));
                for (int i2 = 0; turn(i2 < 6); i2++)
                    editPartsInfo2->piecesGot[i2] = *Pointer<uint16_t>(i2 * 32 + (i * 232 + self.address) + 144);
            }
        }
    }

    // void CEditGround::NornRequest(CMapParts *(*)[64]): the parts' requests checked against their places (an int
    // flag).
    DC_FUNCTION(0x1a69c0, "NornRequest__11CEditGroundFPA64_P9CMapParts", void, CEditGround_NornRequest, (Pointer<CEditGround> self, Pointer<MapPartsRow> a1, int a2))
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
        int parts2 = a1->parts[0].address;
        if (parts2 && CMapParts_GetRotY(parts2) == 1)
            self->partsInfo->requests[0] = 1;
        if (a1->parts[64])
        {
            if (CEditGround_CheckPartsRect(self, 1, 0, Rect(10, 0, 4, 5)))
                self->partsInfo->requests[1] = 1;
        }
        if (a1->parts[128])
        {
            if (!CEditGround_CheckPartsRect(self, 2, 0, Rect(2, 8, 9, 4)))
                self->partsInfo->requests[2] = 1;
        }
        if (a1->parts[192])
        {
            intRect->h = 0;
            intRect->w = 0;
            intRect->y = 0;
            intRect->x = 0;
            CEditGround_GetRectParts(self, intRect, a1->parts[768], 2);
            if (CEditGround_CheckPartsRect(self, 3, 0, intRect))
                self->partsInfo->requests[3] = 1;
        }
        if (a1->parts[256])
        {
            intRect2->h = 0;
            intRect2->w = 0;
            intRect2->y = 0;
            intRect2->x = 0;
            CEditGround_GetRectParts(self, intRect2, a1->parts[384], 4);
            if (CEditGround_CheckPartsRect(self, 4, 0, intRect2))
                self->partsInfo->requests[4] = 1;
        }
        if (a1->parts[320])
        {
            intRect3->h = 0;
            intRect3->w = 0;
            intRect3->y = 0;
            intRect3->x = 0;
            CEditGround_GetRectDirParts(self, intRect3, a1->parts[512], 2, 4);
            if (CEditGround_CheckPartsRect(self, 5, 0, intRect3) && CSaveData_GetGameIntFlag(world().saveDataPtr, 0) >= 100)
                self->partsInfo->requests[5] = 1;
        }
        if (a1->parts[384])
        {
            intRect4->h = 0;
            intRect4->w = 0;
            intRect4->y = 0;
            intRect4->x = 0;
            CEditGround_GetRectParts(self, intRect4, a1->parts[64], 4);
            if (!CEditGround_CheckPartsRect(self, 6, 0, intRect4))
                self->partsInfo->requests[6] = 1;
        }
        if (!a1->parts[448])
            return;
        intRect5->h = 0;
        intRect5->w = 0;
        intRect5->y = 0;
        intRect5->x = 0;
        CEditGround_GetRectParts(self, intRect5, a1->parts[448], 4);
        int partsRect = CEditArea_GetPartsRect(self->areas[0], intRect5, AddressOf(nornRequestFrame, parts[0]), 256);
        int i = 0;
        for (int i2 = 0; turn(i2 < partsRect); i2++)
        {
            if (self->parts[nornRequestFrame->parts[i2]].partsNo < 7)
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
    DC_FUNCTION(0x1828b0, "LoadPTS__FP9CMapPartsPUiP14MAP_PARTS_INFOP13OBJ_ANIME_SEQP16EDIT_EFFECT_INFOP17EDIT_OBJECT_TIMERP14ED_EVENT_POINTP9CMapParts", int, LoadPTS3, (Pointer<CMapParts> a0, Pointer<PtsPart> a1, Pointer<MapPartsInfo> a2, int a3, int a4, int a5, int a6, int a7))
    {
        Frame<0x160> frame;
        Pointer<LoadPTSPartsFrame> loadPTSPartsFrame(frame + 0x0);
        Pointer<ArgSpills> argSpills(frame + 0x94);
        Pointer<ArgSpills> argSpills2(frame + 0x9c);
        Pointer<FVector> vector(frame + 0x110);
        Pointer<FVector> vector2(frame + 0x120);
        Pointer<FVector> vector3(frame + 0x130);
        Pointer<FVector> vector4(frame + 0x140);
        World &w = world();
        argSpills2->r8 = a4;
        argSpills->r9 = a5;
        Pointer<PtsInfo> ptsInfo(a1.address + a1->infoOffset);
        Pointer<PtsInfo> n1_Alloc(CDataAlloc2_1_Alloc(EPartsInfoBuff, (ptsInfo->size >> 4) + 1));
        memcpy(n1_Alloc, ptsInfo, ptsInfo->size);
        n1_Alloc->table3C = n1_Alloc.address + ptsInfo->table3C;
        for (int i = 0; turn(i < 6); i++)
        {
            if (n1_Alloc->tables[i])
                n1_Alloc->tables[i] = n1_Alloc.address + ptsInfo->tables[i];
        }
        n1_Alloc->functions = Pointer<EditPartFunction>(n1_Alloc.address + ptsInfo->functions.address);
        int functions = n1_Alloc->functions.address;
        int i = 0;
        int functionCount;
        for (;;)
        {
            functionCount = n1_Alloc->functionCount;
            if (i >= functionCount)
                break;
            loopTurned();
            functions += 192;
            i++;
        }
        a0->word10C = functionCount;
        a0->word110 = n1_Alloc->functions.address;
        if (a7)
            CopyCMapParts(a0, a7, DataBuffer_2);
        else
        {
            copyBlock(AddressOf(argSpills2, r9), 0x2698f0, 36, 16);
            if (a1->lodSizes[0] <= 0)
                return n1_Alloc.address;
            loadPTSPartsFrame->lods[0] = a1.address + a1->lodOffsets[0];
            if (a1->lodSizes[1] > 0)
                loadPTSPartsFrame->lods[1] = a1.address + a1->lodOffsets[1];
            if (a1->lodSizes[2] > 0)
                loadPTSPartsFrame->lods[2] = a1.address + a1->lodOffsets[2];
            if (a1->lodSizes[3] > 0)
                loadPTSPartsFrame->lods[3] = a1.address + a1->lodOffsets[3];
            if (a1->extraASize > 0)
                loadPTSPartsFrame->extraA = a1.address + a1->extraAOffset;
            if (a1->collisionSize > 0)
                loadPTSPartsFrame->collision = a1.address + a1->collisionOffset;
            if (a1->extraBSize > 0)
                loadPTSPartsFrame->extraB = a1.address + a1->extraBOffset;
            if (a1->subSize > 0)
                loadPTSPartsFrame->sub = a1.address + a1->subOffset;
            if (a1->collision2Size > 0)
                loadPTSPartsFrame->collision2 = a1.address + a1->collision2Offset;
            LoadMapObject2(a0, AddressOf(argSpills2, r9), DataBuffer_2);
        }
        for (int i2 = 0; turn(i2 < 9); i2++)
            loadPTSPartsFrame->frames[i2] = 0;
        for (int i2 = 0; turn(i2 < 4); i2++)
            loadPTSPartsFrame->frames[i2] = a0->frames[i2].address;
        loadPTSPartsFrame->extraModelA = a0->extraModelA.address;
        loadPTSPartsFrame->collisionFrame = CMapObject_GetCollisionFrame(a0);
        loadPTSPartsFrame->extraModelB = a0->extraModelB.address;
        loadPTSPartsFrame->subFrame = a0->subFrame.address;
        int collisionFrame2 = a0->collisionFrame2.address;
        int collisionFrame22;
        if (!collisionFrame2)
            collisionFrame22 = 0;
        else
        {
            CFrame_SetPosition2(collisionFrame2, a0->positionX, a0->positionY, a0->positionZ);
            CFrame_SetRotation(a0->collisionFrame2, a0->rotationX, a0->rotationY, a0->rotationZ);
            collisionFrame22 = a0->collisionFrame2.address;
        }
        loadPTSPartsFrame->collisionFrame2 = collisionFrame22;
        int frames = loadPTSPartsFrame->frames[0];
        if (!frames)
            return 0;
        CFrame_GetBoundBox(frames, vector, 1);
        int collisionFrame = CMapObject_GetCollisionFrame(a0);
        if (collisionFrame)
        {
            CFrame_GetBoundBox(collisionFrame, vector3, 1);
            VectorMaxMin3(vector, vector2, vector, vector2, vector3, vector4);
        }
        int collisionFrame23 = a0->collisionFrame2.address;
        int collisionFrame24;
        if (!collisionFrame23)
            collisionFrame24 = 0;
        else
        {
            CFrame_SetPosition2(collisionFrame23, a0->positionX, a0->positionY, a0->positionZ);
            CFrame_SetRotation(a0->collisionFrame2, a0->rotationX, a0->rotationY, a0->rotationZ);
            collisionFrame24 = a0->collisionFrame2.address;
        }
        if (collisionFrame24)
        {
            CFrame_GetBoundBox(collisionFrame24, vector3, 1);
            VectorMaxMin3(vector, vector2, vector, vector2, vector3, vector4);
        }
        memcpy(AddressOf(a0, bboxMaxX), vector, 32);
        for (int i2 = 0; turn(i2 < 8); i2++)
        {
            int objAnimes = a2->objAnimes[i2];
            if (objAnimes > 0)
                InitObjAnime2(AddressOf(loadPTSPartsFrame, frames[0]), a3 + objAnimes * 144);
        }
        int edInitEventPoint = EdInitEventPoint(a0, AddressOf(a2, eventPoints[0]), n1_Alloc->functions, n1_Alloc->functionCount, a6, 256);
        Pointer<EditMapInfo> editMapList = w.editMapList;
        editMapList->eventPointCount += edInitEventPoint;
        Pointer<EditPartFunction> functions2 = n1_Alloc->functions;
        int i2 = 0;
        while (turn(i2 < n1_Alloc->functionCount))
        {
            int mapFlag = functions2->mapFlag;
            if (mapFlag > 0 && !CSaveData_GetMapInitFlag(w.saveDataPtr, w.mapNo, mapFlag))
            {
                CSaveData_SetMapInitFlag(w.saveDataPtr, w.mapNo, functions2->mapFlag, 1);
                CSaveData_SetMapFlag(w.saveDataPtr, w.mapNo, functions2->mapFlag, !functions2->startState);
            }
            EnterPartsEffect(a0, functions2, argSpills2->r8, 64);
            int objAnimeCount = w.editMapList->objAnimeCount;
            if (objAnimeCount < 128 && InitObjAnime4(AddressOf(loadPTSPartsFrame, frames[0]), 9, functions2, a3 + objAnimeCount * 144))
            {
                Pointer<EditMapInfo> editMapList2 = w.editMapList;
                editMapList2->objAnimeCount++;
            }
            if (functions2->kind == 9)
            {
                Pointer<EditMapInfo> editMapList2 = w.editMapList;
                int objTimerCount = editMapList2->objTimerCount;
                editMapList2->objTimerCount = objTimerCount + 1;
                int n = argSpills->r9 + (objTimerCount << 5);
                if (w.editMapList->objTimerCount >= 129)
                    goto L1;
                strcpy(n, AddressOf(functions2, frameName));
                *Pointer<uint32_t>(n + 24) = ConvertTime(functions2->hourFrom).bits;
                *Pointer<uint32_t>(n + 28) = ConvertTime(functions2->hourTo).bits;
                *Pointer<uint32_t>(n + 16) = a0.address;
            }
            if (functions2->kind == 1)
            {
                Pointer<CEditGround> editGround = w.editGround;
                int peoplePointCount = editGround->peoplePointCount;
                editGround->peoplePointCount = peoplePointCount + 1;
                editGround->peoplePoints[peoplePointCount] = functions2.as<EdEventPoint>();
                functions2->frame = a0.address;
            }
        L1:
            i2++;
            functions2 = Pointer<EditPartFunction>(functions2.address + 192);
        }
        copyBytes(AddressOf(loadPTSPartsFrame, position), 0x269920, 16);
        loadPTSPartsFrame->position.x = ptsInfo->positionX;
        loadPTSPartsFrame->position.y.bits = ptsInfo->positionY;
        loadPTSPartsFrame->position.z.bits = ptsInfo->positionZ;
        callAt<void>(a0->vtable->setPositionPtr, a0, frame + 0x150);
        callAt<void>(a0->vtable->setRotationXyz, a0, Float(ptsInfo->rotationX), Float(ptsInfo->rotationY), Float(ptsInfo->rotationZ));
        return n1_Alloc.address;
    }

    // LoadPTS(CMapParts *, MAP_PARTS_INFO *, OBJ_ANIME_SEQ *, EDIT_EFFECT_INFO *, EDIT_OBJECT_TIMER *, ED_EVENT_POINT
    // *): it calls LoadMapObject, CFrame::GetBoundBox, CMapObject::GetCollisionFrame, VectorMaxMin,
    // CFrame::SetPosition, CFrame::SetRotation.
    DC_FUNCTION(0x183010, "LoadPTS__FP9CMapPartsP14MAP_PARTS_INFOP13OBJ_ANIME_SEQP16EDIT_EFFECT_INFOP17EDIT_OBJECT_TIMERP14ED_EVENT_POINT", void, LoadPTS2, (Pointer<CMapParts> a0, Pointer<MapPartsInfo> a1, int a2, int a3, int a4, int a5))
    {
        Frame<0xa0> frame;
        Pointer<LoadPTSInfoFrame> loadPTSInfoFrame(frame + 0x0);
        Pointer<FVector> vector(frame + 0x60);
        Pointer<FVector> vector2(frame + 0x70);
        Pointer<FVector> vector3(frame + 0x80);
        Pointer<FVector> vector4(frame + 0x90);
        if (!a1)
            return;
        if (!a1->names[0].first)
            return;
        for (int i = 0; turn(i < 9); i++)
            loadPTSInfoFrame->names[i] = int(AddressOf(a1, names[i]).address);
        LoadMapObject(a0, AddressOf(loadPTSInfoFrame, names[0]));
        for (int i = 0; turn(i < 4); i++)
            loadPTSInfoFrame->frames[i] = a0->frames[i].as<CFrame>();
        int frames = loadPTSInfoFrame->frames[0].address;
        if (!frames)
            return;
        CFrame_GetBoundBox(frames, vector, 1);
        int collisionFrame = CMapObject_GetCollisionFrame(a0);
        if (collisionFrame)
        {
            CFrame_GetBoundBox(collisionFrame, vector3, 1);
            VectorMaxMin3(vector, vector2, vector, vector2, vector3, vector4);
        }
        int collisionFrame2 = a0->collisionFrame2.address;
        int collisionFrame22;
        if (!collisionFrame2)
            collisionFrame22 = 0;
        else
        {
            CFrame_SetPosition2(collisionFrame2, a0->positionX, a0->positionY, a0->positionZ);
            CFrame_SetRotation(a0->collisionFrame2, a0->rotationX, a0->rotationY, a0->rotationZ);
            collisionFrame22 = a0->collisionFrame2.address;
        }
        if (collisionFrame22)
        {
            CFrame_GetBoundBox(collisionFrame22, vector3, 1);
            VectorMaxMin3(vector, vector2, vector, vector2, vector3, vector4);
        }
        Quad quad = *Pointer<Quad>(int(AddressOf(vector2, x).address));
        *Pointer<Quad>(int(AddressOf(a0, bboxMaxX).address)) = *vector.as<Quad>();
        *Pointer<Quad>(int(AddressOf(a0, bboxMinX).address)) = quad;
    }

    // EdSePlay(ED_SOUND_ID, int): it calls SndSePlay.
    DC_FUNCTION(0x18a110, "EdSePlay__F11ED_SOUND_IDi", void, DoEdSePlay, (int a0, int a1))
    {
        if (a0 < 0)
            return;
        if (a0 >= 15)
            return;
        SndSePlay(a0, a1, 0);
    }

    // InitSprite(ED_SPRITE *): it calls memset.
    DC_FUNCTION(0x18a190, "InitSprite__FP9ED_SPRITE", void, InitSprite, (Pointer<EdSprite> a0))
    {
        if (!a0)
            return;
        memset(a0, 0, 136);
        a0->alpha = 128;
        a0->blue = 128;
        a0->green = 128;
        a0->red = 128;
        a0->height = -1;
        a0->width = -1;
    }

    // GetObjAnime(int): a leaf (no calls).
    DC_FUNCTION(0x18a1f0, "GetObjAnime__Fi", int, GetObjAnime, (int a0))
    {
        if (a0 >= 0 && a0 < 16)
            return (obj_anime + a0).address;
        return 0;
    }

    // EdInitHashigo(ED_EVENT_INFO *, ED_EVENT_PARAM *): it calls sceVu0CopyVector, fptosi.
    DC_FUNCTION(0x16d720, "EdInitHashigo__FP13ED_EVENT_INFOP14ED_EVENT_PARAM", void, EdInitHashigo, (Pointer<EdEventInfo> a0, Pointer<EdEventParam> a1))
    {
        if (a1->kind == 4)
        {
            sceVu0CopyVector(AddressOf(a0, gap3C0[16]), AddressOf(a1, gap008[8]));
            sceVu0CopyVector(AddressOf(a0, gap3C0[0]), AddressOf(a1, gap008[24]));
            a0->iArgs[0] = 0;
        }
        else
        {
            sceVu0CopyVector(AddressOf(a0, gap3C0[0]), AddressOf(a1, gap008[8]));
            sceVu0CopyVector(AddressOf(a0, gap3C0[16]), AddressOf(a1, gap008[24]));
            a0->iArgs[0] = 1;
        }
        sceVu0CopyVector(AddressOf(a0, gap3C0[32]), AddressOf(a1, gap008[40]));
        a0->fArgs[0] = fptosi(a1->point->size.w);
        a0->iArgs[1] = a1->point->side;
        a0->iArgs[2] = a1->point->value20;
    }

    // EdInitGotoInterior(ED_EVENT_INFO *, ED_EVENT_PARAM *): it calls sceVu0CopyVector.
    DC_FUNCTION(0x16d7f0, "EdInitGotoInterior__FP13ED_EVENT_INFOP14ED_EVENT_PARAM", int, EdInitGotoInterior, (int a0, Pointer<EdEventParam> a1))
    {
        sceVu0CopyVector(a0 + 960, AddressOf(a1, gap008[8]));
        sceVu0CopyVector(a0 + 976, AddressOf(a1, gap008[40]));
        sceVu0CopyVector(a0 + 992, AddressOf(a1, gap008[24]));
        return a1->point->value24;
    }

    // CEditArea::SetSize(int, int, float, float): a leaf (no calls).
    DC_FUNCTION(0x16d860, "SetSize__9CEditAreaFiiff", void, CEditArea_SetSize, (Pointer<CEditArea> self, int a1, int a2, Float a3, Float a4))
    {
        self->width = a1;
        self->height = a2;
        self->unitSize = a3;
        self->unitAlt = a4;
    }

    // CEditArea::SetPartsNo(int, int, int): a leaf (no calls).
    DC_FUNCTION(0x16d990, "SetPartsNo__9CEditAreaFiii", void, CEditArea_SetPartsNo, (Pointer<CEditArea> self, int a1, int a2, int a3))
    {
        if (a1 < 0)
            return;
        if (a1 >= self->width)
            return;
        if (a2 < 0)
            return;
        if (a2 >= self->height)
            return;
        self->cells[a1 * 16 + a2].partsNo = a3;
    }

    // CEditArea::SetPartsID(int, int, int): a leaf (no calls).
    DC_FUNCTION(0x16da00, "SetPartsID__9CEditAreaFiii", void, CEditArea_SetPartsID, (Pointer<CEditArea> self, int a1, int a2, int a3))
    {
        if (a1 < 0)
            return;
        if (a1 >= self->width)
            return;
        if (a2 < 0)
            return;
        if (a2 >= self->height)
            return;
        self->cells[a1 * 16 + a2].partsId = a3;
    }

    // CEditArea::SetPartsExtra(int, int, int): a leaf (no calls).
    DC_FUNCTION(0x16da70, "SetPartsExtra__9CEditAreaFiii", void, CEditArea_SetPartsExtra, (Pointer<CEditArea> self, int a1, int a2, int a3))
    {
        if (a1 < 0)
            return;
        if (a1 >= self->width)
            return;
        if (a2 < 0)
            return;
        if (a2 >= self->height)
            return;
        self->cells[a1 * 16 + a2].partsExtra = a3;
    }

    // CEditArea::SetCode(int, int, int): a leaf (no calls).
    DC_FUNCTION(0x16dae0, "SetCode__9CEditAreaFiii", void, CEditArea_SetCode, (Pointer<CEditArea> self, int a1, int a2, int a3))
    {
        if (a1 < 0)
            return;
        if (a1 >= self->width)
            return;
        if (a2 < 0)
            return;
        if (a2 >= self->height)
            return;
        self->cells[a1 * 16 + a2].code = a3;
    }

    // CEditArea::GetPartsID(int, int): a leaf (no calls).
    DC_FUNCTION(0x16db50, "GetPartsID__9CEditAreaFii", int, CEditArea_GetPartsID, (Pointer<CEditArea> self, int a1, int a2))
    {
        if (a1 < 0 || a1 >= self->width)
            return -1;
        if (a2 >= 0 && a2 < self->height)
            return self->cells[a1 * 16 + a2].partsId;
        return -1;
    }

    // CEditArea::SetAlt(int, int, int): a leaf (no calls).
    DC_FUNCTION(0x16dc50, "SetAlt__9CEditAreaFiii", void, CEditArea_SetAlt, (Pointer<CEditArea> self, int a1, int a2, int a3))
    {
        if (a1 < 0)
            return;
        if (a1 >= self->width)
            return;
        if (a2 < 0)
            return;
        if (a2 >= self->height)
            return;
        if (a3 < 0)
            a3 = 0;
        if (a3 >= 128)
            a3 = 127;
        self->cells[a1 * 16 + a2].alt = a3;
    }

    // CEditArea::GetAlt_i(int, int): a leaf (no calls).
    DC_FUNCTION(0x16dce0, "GetAlt_i__9CEditAreaFii", int, CEditArea_GetAlt_i, (Pointer<CEditArea> self, int a1, int a2))
    {
        if (a1 < 0 || a1 >= self->width)
            return 0;
        if (a2 >= 0 && a2 < self->height)
            return self->cells[a1 * 16 + a2].alt;
        return 0;
    }

    // CEditArea::GetAlt(int, int): a leaf (no calls).
    DC_FUNCTION(0x16dd60, "GetAlt__9CEditAreaFii", Float, CEditArea_GetAlt, (Pointer<CEditArea> self, int a1, int a2))
    {
        if (a1 < 0 || a1 >= self->width)
            return Float(0.0f);
        if (a2 >= 0 && a2 < self->height)
            return self->offsetY + Float(self->cells[a1 * 16 + a2].alt) * self->unitAlt;
        return Float(0.0f);
    }

    // CEditArea::GetAlt(float, float, float): it calls CEditArea::GetPos, CEditArea::GetAlt.
    DC_FUNCTION(0x16ddf0, "GetAlt__9CEditAreaFfff", Float, CEditArea_GetAlt2, (int self, Float a1, Float a2, Float a3))
    {
        Frame<0x30> frame;
        Pointer<IntVector> intVector(frame + 0x20);
        CEditArea_GetPos(self, intVector, a1, a2, a3);
        return CEditArea_GetAlt(self, intVector->x, intVector->z);
    }

    // CEditArea::GetAlt_i(float, float, float): it calls CEditArea::GetPos, CEditArea::GetAlt_i.
    DC_FUNCTION(0x16de40, "GetAlt_i__9CEditAreaFfff", int, CEditArea_GetAlt_i2, (int self, Float a1, Float a2, Float a3))
    {
        Frame<0x30> frame;
        Pointer<IntVector> intVector(frame + 0x20);
        CEditArea_GetPos(self, intVector, a1, a2, a3);
        return CEditArea_GetAlt_i(self, intVector->x, intVector->z);
    }

    // CEditArea::GetPartsExtra(int, int): a leaf (no calls).
    DC_FUNCTION(0x16de90, "GetPartsExtra__9CEditAreaFii", int, CEditArea_GetPartsExtra, (Pointer<CEditArea> self, int a1, int a2))
    {
        if (self->mapNo == 1)
        {
            int areaId = self->areaId;
            if (areaId == 2)
            {
                if (a1 == 4 && a2 == -1)
                    return 2;
                if (a1 == 3 && a2 == 8)
                    return 2;
            }
            else if (areaId != 1)
            {
                if (!areaId)
                {
                    if (a1 == 5 && a2 == -1)
                        return 2;
                    if (a1 == 2 && a2 == 8)
                        return 2;
                }
            }
            else
            {
                if (a1 == 3 && a2 == 6)
                    return 2;
                if (a1 == 12 && a2 == 3)
                    return 2;
            }
        }
        if (a1 < 0 || a1 >= self->width)
            return -1;
        if (a2 >= 0 && a2 < self->height)
            return self->cells[a1 * 16 + a2].partsExtra;
        return -1;
    }

    // CEditArea::SetMapParts(int, CMapParts *, float, float, float, int): it calls CMapParts::GetWidth,
    // CMapParts::GetHeight, CEditArea::GetPos, CMapParts::GetInfoData, CEditArea::SetCode, CEditArea::AddAlt,
    // CEditArea::SetPartsNo, CEditArea::SetPartsID and others.
    DC_FUNCTION(0x16e010, "SetMapParts__9CEditAreaFiP9CMapPartsfffi", void, CEditArea_SetMapParts, (Pointer<CEditArea> self, int a1, Pointer<CMapParts> a2, Float a3, Float a4, Float a5, int a6))
    {
        Frame<0xd0> frame;
        Pointer<IntVector> intVector(frame + 0xc0);
        a2[a1].unitSize = self->unitSize;
        uint32_t width = CMapParts_GetWidth(a2.address + a1 * 672);
        int height = CMapParts_GetHeight(a2.address + a1 * 672);
        CEditArea_GetPos(self, intVector, a3, a4, a5);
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
                int n = i + (intVector->x - (int(width) >> 1));
                int n2 = i2 + (intVector->z - (height >> 1));
                int infoData = CMapParts_GetInfoData(a2.address + a1 * 672, i, i2);
                if (infoData)
                {
                    CEditArea_SetCode(self, n, n2, infoData);
                    if (infoData < 128)
                        CEditArea_AddAlt(self, n, n2, infoData);
                    else
                    {
                        CEditArea_SetPartsNo(self, n, n2, a2[a1].index);
                        CEditArea_SetPartsID(self, n, n2, a1);
                        CEditArea_SetPartsExtra(self, n, n2, a2[a1].partsKind);
                    }
                }
            }
            i++;
        }
    }

    // CEditArea::DeleteMapParts(int, CMapParts *, float, float, float): it calls CEditArea::GetPos,
    // CMapParts::GetWidth, CMapParts::GetHeight, CMapParts::GetInfoData, CEditArea::GetPartsID, CEditArea::AddAlt,
    // CMapParts::GetPosition, CEditArea::GetAlt and others.
    DC_FUNCTION(0x16e210, "DeleteMapParts__9CEditAreaFiP9CMapPartsfff", void, CEditArea_DeleteMapParts, (Pointer<CEditArea> self, int a1, Pointer<CMapParts> a2, Float a3, Float a4, Float a5))
    {
        Frame<0xd0> frame;
        Pointer<DeleteMapPartsFrame> deleteMapPartsFrame(frame + 0x0);
        Pointer<IntVector> intVector(frame + 0xb0);
        Pointer<FVector> vector(frame + 0xc0);
        CEditArea_GetPos(self, intVector, a3, a4, a5);
        if (a1 < 0)
            return;
        int n = a1 * 7;
        int n2 = a2.address + n * 96;
        uint32_t width = CMapParts_GetWidth(n2);
        uint32_t height = CMapParts_GetHeight(n2);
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
                int n3 = i + (intVector->x - (int(width) >> 1));
                int n4 = i2 + (intVector->z - (int(height) >> 1));
                int infoData = int16_t(CMapParts_GetInfoData(n2, i, i2));
                if (infoData)
                {
                    if (infoData < 128)
                    {
                        int partsID = CEditArea_GetPartsID(self, n3, n4);
                        CEditArea_AddAlt(self, n3, n4, 0 - infoData);
                        if (partsID >= 0)
                        {
                            CMapParts_GetPosition(a2.address + partsID * 672, vector);
                            deleteMapPartsFrame->pos.y = CEditArea_GetAlt(self, n3, n4);
                            callAt<void>(a2[partsID].vtable->setPositionPtr, a2.address + partsID * 672, vector, n4);
                        }
                    }
                    else
                    {
                        CEditArea_SetPartsNo(self, n3, n4, -1);
                        CEditArea_SetPartsID(self, n3, n4, -1);
                        CEditArea_SetPartsExtra(self, n3, n4, -1);
                        CEditArea_SetCode(self, n3, n4, -1);
                    }
                }
            }
            i++;
        }
    }

    // CEditArea::SetRiverParts(int, int): it calls CEditArea::GetPartsExtra.
    DC_FUNCTION(0x16e470, "SetRiverParts__9CEditAreaFii", int, CEditArea_SetRiverParts, (Pointer<CEditArea> self, int a1, int a2))
    {
        Frame<0x80> frame;
        Pointer<SetRiverPartsFrame> setRiverPartsFrame(frame + 0x0);
        if (a1 < 0 || a1 >= self->width)
            return -1;
        if (a2 < 0 || a2 >= self->height)
            return -1;
        if (CEditArea_GetPartsExtra(self, a1, a2) != 2)
            return -1;
        int partsExtra = CEditArea_GetPartsExtra(self, a1, a2 - 1);
        int partsExtra2 = CEditArea_GetPartsExtra(self, a1 + 1, a2);
        int partsExtra3 = CEditArea_GetPartsExtra(self, a1, a2 + 1);
        int partsExtra4 = CEditArea_GetPartsExtra(self, a1 - 1, a2);
        setRiverPartsFrame->linked[0] = partsExtra == 2;
        setRiverPartsFrame->linked[1] = partsExtra2 == 2;
        setRiverPartsFrame->linked[2] = partsExtra3 == 2;
        setRiverPartsFrame->linked[3] = partsExtra4 == 2;
        int n = setRiverPartsFrame->linked[0] != 0;
        if (!n)
            n = partsExtra == 3;
        setRiverPartsFrame->linked[0] = n & 255;
        int n2 = setRiverPartsFrame->linked[1] != 0;
        if (!n2)
            n2 = partsExtra2 == 3;
        setRiverPartsFrame->linked[1] = n2 & 255;
        int n3 = setRiverPartsFrame->linked[2] != 0;
        if (!n3)
            n3 = partsExtra3 == 3;
        setRiverPartsFrame->linked[2] = n3 & 255;
        int n4 = setRiverPartsFrame->linked[3] != 0;
        if (!n4)
            n4 = partsExtra4 == 3;
        setRiverPartsFrame->linked[3] = n4 & 255;
        int n5 = setRiverPartsFrame->linked[0] != 0;
        if (!n5)
            n5 = partsExtra == 5;
        setRiverPartsFrame->linked[0] = n5 & 255;
        int n6 = setRiverPartsFrame->linked[1] != 0;
        if (!n6)
            n6 = partsExtra2 == 5;
        setRiverPartsFrame->linked[1] = n6 & 255;
        int n7 = setRiverPartsFrame->linked[2] != 0;
        if (!n7)
            n7 = partsExtra3 == 5;
        setRiverPartsFrame->linked[2] = n7 & 255;
        int n8 = setRiverPartsFrame->linked[3] != 0;
        if (!n8)
            n8 = partsExtra4 == 5;
        setRiverPartsFrame->linked[3] = n8 & 255;
        int i = 0;
        for (int i2 = 0; turn(i2 < 4); i2++)
            i += setRiverPartsFrame->linked[i2];
        int n9 = -1;
        int n10 = 0;
        if (i == 4)
            n9 = 4;
        if (i == 3)
        {
            n9 = 3;
            if (!setRiverPartsFrame->linked[0])
                n10 = 3;
            if (!setRiverPartsFrame->linked[1])
                n10 = 2;
            if (!setRiverPartsFrame->linked[2])
                n10 = 1;
            if (!setRiverPartsFrame->linked[3])
                n10 = 0;
        }
        if (i == 2)
        {
            if (!setRiverPartsFrame->linked[0] || !setRiverPartsFrame->linked[2])
            {
                int linked = setRiverPartsFrame->linked[1];
                if (!linked || !setRiverPartsFrame->linked[3])
                {
                    n9 = 1;
                    if (linked && setRiverPartsFrame->linked[2])
                        n10 = 3;
                    if (setRiverPartsFrame->linked[2] && setRiverPartsFrame->linked[3])
                        n10 = 2;
                    if (setRiverPartsFrame->linked[3] && setRiverPartsFrame->linked[0])
                        n10 = 1;
                    if (!setRiverPartsFrame->linked[0] || !linked)
                        goto L1;
                    n10 = 0;
                    goto L1;
                }
            }
            n9 = 2;
            if (setRiverPartsFrame->linked[0])
                n10 = 0;
            if (setRiverPartsFrame->linked[1])
                n10 = 1;
        }
    L1:
        if (i == 1)
        {
            n9 = 6;
            if (setRiverPartsFrame->linked[0])
                n10 = 2;
            if (setRiverPartsFrame->linked[1])
                n10 = 1;
            if (setRiverPartsFrame->linked[2])
                n10 = 0;
            if (setRiverPartsFrame->linked[3])
                n10 = 3;
        }
        if (!i)
            n9 = 5;
        if (n9 < 0)
            return -1;
        return ((n9 << 4) & 4080) | (n10 & 15);
    }

    // CEditArea::SetRoadParts(int, int): it calls CEditArea::GetPartsExtra.
    DC_FUNCTION(0x16e8b0, "SetRoadParts__9CEditAreaFii", int, CEditArea_SetRoadParts, (Pointer<CEditArea> self, int a1, int a2))
    {
        Frame<0x70> frame;
        Pointer<SetRoadPartsFrame> setRoadPartsFrame(frame + 0x0);
        if (a1 < 0 || a1 >= self->width)
            return -1;
        if (a2 < 0 || a2 >= self->height)
            return -1;
        if (CEditArea_GetPartsExtra(self, a1, a2) != 1)
            return -1;
        setRoadPartsFrame->linked[0] = CEditArea_GetPartsExtra(self, a1, a2 - 1) == 1;
        setRoadPartsFrame->linked[1] = CEditArea_GetPartsExtra(self, a1 + 1, a2) == 1;
        setRoadPartsFrame->linked[2] = CEditArea_GetPartsExtra(self, a1, a2 + 1) == 1;
        setRoadPartsFrame->linked[3] = CEditArea_GetPartsExtra(self, a1 - 1, a2) == 1;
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
    DC_FUNCTION(0x16ebe0, "SearchPartsID__9CEditAreaFfff", int, CEditArea_SearchPartsID, (Pointer<CEditArea> self, Float a1, Float a2, Float a3))
    {
        Frame<0x30> frame;
        Pointer<IntVector> intVector(frame + 0x20);
        CEditArea_GetPos(self, intVector, a1, a2, a3);
        return self->cells[intVector->x * 16 + intVector->z].partsId;
    }

    // CEditArea::SearchPartsExtra(float, float, float): it calls CEditArea::GetPos, CEditArea::GetPartsExtra.
    DC_FUNCTION(0x16ec40, "SearchPartsExtra__9CEditAreaFfff", int, CEditArea_SearchPartsExtra, (int self, Float a1, Float a2, Float a3))
    {
        Frame<0x30> frame;
        Pointer<IntVector> intVector(frame + 0x20);
        CEditArea_GetPos(self, intVector, a1, a2, a3);
        return CEditArea_GetPartsExtra(self, intVector->x, intVector->z);
    }

    // CEditArea::RemakeGrid(): it calls CFrameVu1::GetVisual, CEditArea::GetCode, sceVu0CopyVector.
    DC_FUNCTION(0x16ecf0, "RemakeGrid__9CEditAreaFv", void, CEditArea_RemakeGrid, (Pointer<CEditArea> self))
    {
        int gridFrame = self->gridFrame.address;
        if (!gridFrame)
            return;
        Pointer<CVisualVu1> visual(CFrameVu1_GetVisual(gridFrame));
        if (!visual)
            return;
        Pointer<MdtHeader> mdtHeader(callAt<int>(visual->vtable->getMDTDataAddress, visual));
        if (!mdtHeader)
            return;
        Pointer<FVector> fVector(mdtHeader.address + mdtHeader->vertexOffset);
        int i = 0;
        for (;;)
        {
            if (i >= self->width)
            {
                self->gridFrame->attr.visualDirty = 1;
                return;
            }
            loopTurned();
            for (int i2 = 0; turn(i2 < self->height); i2++)
            {
                int n = (i + i2 * self->width) << 2;
                if (CEditArea_GetCode(self, i, i2) == 129)
                {
                    int n2 = fVector.address + (n << 4);
                    sceVu0CopyVector(fVector.address + ((n + 1) << 4), n2);
                    sceVu0CopyVector(fVector.address + ((n + 2) << 4), n2);
                    sceVu0CopyVector(fVector.address + ((n + 3) << 4), n2);
                }
                else
                {
                    Pointer<FVector>(fVector.address + n * 16 + 16)->x = 1.002f * self->unitSize + fVector[n].x;
                    Member(FVector, z, fVector.address + n * 16 + 24) = fVector[n].z;
                    Pointer<FVector>(fVector.address + n * 16 + 32)->x = fVector[n].x;
                    Member(FVector, z, fVector.address + n * 16 + 40) = 1.002f * self->unitSize + fVector[n].z;
                    Pointer<FVector>(fVector.address + n * 16 + 48)->x = 1.002f * self->unitSize + fVector[n].x;
                    Member(FVector, z, fVector.address + n * 16 + 56) = 1.002f * self->unitSize + fVector[n].z;
                }
            }
            i++;
        }
    }

    // CEditArea::GetPartsBox(CBoxVu0 *): it calls memcpy.
    DC_FUNCTION(0x16eed0, "GetPartsBox__9CEditAreaFP7CBoxVu0", void, CEditArea_GetPartsBox, (int self, int a1))
    {
        memcpy(a1, self + 8240, 32);
    }

    // CEditArea::MakePartsBox(): it calls CEditArea::GetPos.
    DC_FUNCTION(0x16ef00, "MakePartsBox__9CEditAreaFv", void, CEditArea_MakePartsBox, (Pointer<CEditArea> self))
    {
        Frame<0x60> frame;
        Pointer<FVector3> vector3(frame + 0x50);
        int n = 0;
        int n2 = 0;
        int n3 = 0;
        for (int i = 0; turn(i < self->width); i++)
        {
            for (int i2 = 0; turn(i2 < self->height); i2++)
            {
                if (self->cells[i * 16 + i2].partsNo >= 0 && self->cells[i * 16 + i2].partsId >= 0)
                {
                    if (n < i)
                        n = i;
                    if (n2 < i2)
                        n2 = i2;
                    if (i < 0)
                        n = i;
                    if (i2 < n3)
                        n3 = i2;
                }
            }
        }
        CEditArea_GetPos2(self, vector3, n, 0, n2);
        self->partsBoxMaxX = vector3->x + self->unitSize;
        self->partsBoxMaxY = vector3->y;
        self->partsBoxMaxZ = vector3->z + self->unitSize;
        self->partsBoxMaxW = 0x3f800000;
        CEditArea_GetPos2(self, vector3, 0, 0, n3);
        self->partsBoxMinX = vector3->x;
        self->partsBoxMinY = vector3->y;
        self->partsBoxMinZ = vector3->z;
        self->partsBoxMinW = 0x3f800000;
    }

    // CEditArea::CheckAreaRect(float, float, float, int, int): it calls CEditArea::GetPos.
    DC_FUNCTION(0x16f140, "CheckAreaRect__9CEditAreaFfffii", int, CEditArea_CheckAreaRect, (Pointer<CEditArea> self, Float a1, Float a2, Float a3, int a4, int a5))
    {
        Frame<0x50> frame;
        Pointer<IntVector> intVector(frame + 0x40);
        CEditArea_GetPos(self, intVector, a1, a2, a3);
        int n = intVector->x - (a4 >> 1);
        int n2 = a4 + n - 1;
        int n3 = intVector->z - (a5 >> 1);
        int n4 = a5 + n3 - 1;
        if (n < 0 || n3 < 0)
            return 0;
        if (n2 < self->width && n4 < self->height)
            return 1;
        return 0;
    }

    // CEditArea::CheckParts(CMapParts *, float, float, float, int): it calls CEditArea::GetPos,
    // CEditArea::GetPartsExtra, CMapParts::SetRotY, CMapParts::GetWidth, CMapParts::GetHeight, CMapParts::GetInfoData,
    // CEditArea::GetAlt_i.
    DC_FUNCTION(0x16f200, "CheckParts__9CEditAreaFP9CMapPartsfffi", int, CEditArea_CheckParts, (Pointer<CEditArea> self, Pointer<CMapParts> a1, Float a2, Float a3, Float a4, int a5))
    {
        Frame<0xc0> frame;
        Pointer<CheckPartsFrame> checkPartsFrame(frame + 0x0);
        Pointer<IntVector> intVector(frame + 0xa0);
        if (!a1->partsInfo)
            return 0;
        CEditArea_GetPos(self, intVector, a2, a3, a4);
        if (a1->partsKind == 5)
        {
            if (CEditArea_GetPartsExtra(self, intVector->x, intVector->z) != 2)
                return 0;
            return 1;
        }
        CMapParts_SetRotY(a1, a5);
        int width = CMapParts_GetWidth(a1);
        int height = CMapParts_GetHeight(a1);
        for (int i = 0; turn(i < width); i++)
        {
            for (int i2 = 0; turn(i2 < height); i2++)
            {
                int n = i + (intVector->x - (width >> 1));
                int n2 = i2 + (intVector->z - (height >> 1));
                if (n < 0 || n >= self->width)
                    return 0;
                if (n2 < 0 || n2 >= self->height)
                    return 0;
                if (int16_t(CMapParts_GetInfoData(a1, i, i2)))
                {
                    int partsNo = self->cells[n * 16 + n2].partsNo;
                    int partsExtra = CEditArea_GetPartsExtra(self, n, n2);
                    if ((a1->partsKind == 1 || partsExtra != 1) && partsNo >= 0)
                        return 0;
                }
            }
        }
        if (a1->partsKind == 2)
        {
            if (CEditArea_GetAlt_i(self, intVector->x, intVector->z) > 0)
                return 0;
            checkPartsFrame->neighbourExtras[0] = CEditArea_GetPartsExtra(self, intVector->x + 1, intVector->z);
            checkPartsFrame->neighbourExtras[1] = CEditArea_GetPartsExtra(self, intVector->x - 1, intVector->z);
            checkPartsFrame->neighbourExtras[2] = CEditArea_GetPartsExtra(self, intVector->x, intVector->z - 1);
            checkPartsFrame->neighbourExtras[3] = CEditArea_GetPartsExtra(self, intVector->x, intVector->z + 1);
            for (int i = 0; turn(i < 4); i++)
            {
                int neighbourExtras = checkPartsFrame->neighbourExtras[i];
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
        if (a1->partsKind == 4)
        {
            if (CEditArea_GetAlt_i(self, intVector->x, intVector->z) > 0)
                return 0;
            for (int i = -1; turn(i < width + 1); i++)
            {
                for (int i2 = -1; turn(i2 < height + 1); i2++)
                {
                    int partsExtra = CEditArea_GetPartsExtra(self, i + (intVector->x - (width >> 1)), i2 + (intVector->z - (height >> 1)));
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
    DC_FUNCTION(0x16f660, "PickUpPoly__9CEditAreaFP6CCPolyfff", int, CEditArea_PickUpPoly3, (int self, int a1, Float a2, Float a3, Float a4))
    {
        Frame<0x60> frame;
        Pointer<IntVector> intVector(frame + 0x40);
        int pickUpPoly;
        if (!CEditArea_CheckArea(self, a2, a3, a4))
            pickUpPoly = 0;
        else
        {
            CEditArea_GetPos(self, intVector, a2, a3, a4);
            int n = intVector->z - 1;
            pickUpPoly = CEditArea_PickUpPoly(self, a1, Rect(intVector->x - 1, n, 2, 2));
        }
        return pickUpPoly;
    }

    // CEditGround::SetRoadParts(float, float, float, int, int): it calls CEditGround::GetAreaCode, CEditArea::GetPos,
    // CEditArea::GetPartsID, CEditArea::SetRoadParts, CObjectFrame::SetFrame, CMapObject::GetCollisionFrame,
    // CMapParts::SetRotY.
    DC_FUNCTION(0x1a0fe0, "SetRoadParts__11CEditGroundFfffii", void, CEditGround_SetRoadParts, (Pointer<CEditGround> self, Float a1, Float a2, Float a3, int a4, int a5))
    {
        Frame<0x80> frame;
        Pointer<IntVector> intVector(frame + 0x70);
        int areaCode = CEditGround_GetAreaCode(self, a1, a2, a3);
        if (areaCode >= 0)
        {
            int areas = self->areas[areaCode].address;
            CEditArea_GetPos(areas, intVector, a1, a2, a3);
            intVector->x += a4;
            intVector->z += a5;
            int partsID = CEditArea_GetPartsID(areas, intVector->x, intVector->z);
            if (partsID >= 0 && self->parts[partsID].partsKind == 1 && self->roadParts)
            {
                int setRoadParts = CEditArea_SetRoadParts(areas, intVector->x, intVector->z);
                if (setRoadParts >= 0)
                {
                    int n = (setRoadParts & 4080) >> 4;
                    int n2 = setRoadParts & 15;
                    int n3 = n - 1;
                    if (n3 >= 0 && n3 < 6)
                    {
                        if (n2 >= 3)
                            n2 = -1;
                        for (int i = 0; turn(i < 4); i++)
                            CObjectFrame_SetFrame(AddressOf(self, parts[partsID]), *Pointer<uint32_t>(i * 4 + (self->roadParts + (n - 1) * 672) + 176), i);
                        int n4 = (n - 1) * 672;
                        self->parts[partsID].collisionFrame = Pointer<CFrame>(CMapObject_GetCollisionFrame(self->roadParts + n4));
                        CMapParts_SetRotY(AddressOf(self, parts[partsID]), n2);
                        self->parts[partsID].index = *Pointer<uint32_t>(n4 + self->roadParts + 232);
                        self->parts[partsID].partsKind = *Pointer<uint32_t>(n4 + self->roadParts + 280);
                        int n5 = n4 + self->roadParts;
                        Quad quad = *Pointer<Quad>(n5 + 320);
                        *Pointer<Quad>(int(AddressOf(self, parts[partsID].bboxMaxX).address)) = *Pointer<Quad>(n5 + 304);
                        *Pointer<Quad>(int(AddressOf(self, parts[partsID].bboxMinX).address)) = quad;
                    }
                }
            }
        }
    }

    // CEditGround::DeleteMapParts(int *, int *, float, float, float): it calls CEditGround::GetAreaCode,
    // CEditArea::SearchPartsID, CheckDelete, CMapParts::GetRotY, CMapParts::GetPosition, memcpy, CMapParts::SetRotY,
    // CEditArea::SetMapParts and others.
    DC_FUNCTION(0x1a1290, "DeleteMapParts__11CEditGroundFPiPifff", int, CEditGround_DeleteMapParts, (Pointer<CMapParts> self, int a1, int a2, Float a3, Float a4, Float a5))
    {
        Frame<0xd0> frame;
        Pointer<FVector> vector(frame + 0xb0);
        Pointer<FVector> vector2(frame + 0xc0);
        int areaCode = CEditGround_GetAreaCode(self, a3, a4, a5);
        int n;
        if (areaCode < 0)
            n = -1;
        else
        {
            int areas = Pointer<CEditGround>(self.address)->areas[areaCode].address;
            int partsID = CEditArea_SearchPartsID(areas, a3, a4, a5);
            if (partsID < 0)
                n = -1;
            else if (CheckDelete(areas, self.address + partsID * 672 + 48, a3, a4, a5))
                n = -1;
            else
            {
                int partsKind = Pointer<CMapParts>(self.address + partsID * 672 + 48)->partsKind;
                if (partsKind != 3 && partsKind != 5)
                {
                    int partsInfo = Pointer<CEditGround>(self.address)->partsInfo.address;
                    if (partsInfo)
                    {
                        Pointer<EditPartRecord> partsInfo2(CEditPartsInfo_GetPartsInfo(partsInfo, Member(CMapParts, partsNo, partsID * 672 + self.address + 288)));
                        if (partsInfo2)
                        {
                            partsInfo2->placedCount--;
                            if (partsInfo2->placedCount < 0)
                                partsInfo2->placedCount = 0;
                        }
                    }
                    CMapParts_GetPosition(self.address + partsID * 672 + 48, vector2);
                    CEditArea_DeleteMapParts(areas, partsID, AddressOf(self, acceleration), 1.0f + vector2->x, vector2->y, 1.0f + vector2->z);
                    if (Member(CMapParts, partsKind, partsID * 672 + self.address + 328) == 2)
                    {
                        CEditGround_SetRiverParts(self, vector2->x, vector2->y, vector2->z, 1, 0);
                        CEditGround_SetRiverParts(self, vector2->x, vector2->y, vector2->z, 0, 1);
                        CEditGround_SetRiverParts(self, vector2->x, vector2->y, vector2->z, -1, 0);
                        CEditGround_SetRiverParts(self, vector2->x, vector2->y, vector2->z, 0, -1);
                    }
                    if (Member(CMapParts, partsKind, partsID * 672 + self.address + 328) == 1)
                    {
                        CEditGround_SetRoadParts(self, vector2->x, vector2->y, vector2->z, 1, 0);
                        CEditGround_SetRoadParts(self, vector2->x, vector2->y, vector2->z, 0, 1);
                        CEditGround_SetRoadParts(self, vector2->x, vector2->y, vector2->z, -1, 0);
                        CEditGround_SetRoadParts(self, vector2->x, vector2->y, vector2->z, 0, -1);
                    }
                    *Pointer<uint32_t>(a1) = Member(CMapParts, partsNo, partsID * 672 + self.address + 288);
                    *Pointer<uint32_t>(a2) = Member(CMapParts, turns, int(AddressOf(self, gap124[partsID * 672 + 4]).address));
                    CMapParts_Initialize(self.address + partsID * 672 + 48);
                    Member(CMapParts, index, partsID * 672 + self.address + 280) = -1;
                    n = partsID;
                }
                else
                {
                    int rotY = CMapParts_GetRotY(self.address + partsID * 672 + 48);
                    CMapParts_GetPosition(self.address + partsID * 672 + 48, vector);
                    int partsNo = Pointer<CMapParts>(self.address + partsID * 672 + 48)->partsNo;
                    *Pointer<uint32_t>(a1) = partsNo;
                    memcpy(self.address + partsID * 672 + 48, Pointer<CEditGround>(self.address)->riverParts + 672, 672);
                    callAt<void>(Pointer<CMapParts>(self.address + partsID * 672 + 48)->vtable->setPositionPtr, self.address + partsID * 672 + 48, vector);
                    CMapParts_SetRotY(self.address + partsID * 672 + 48, rotY);
                    CEditArea_SetMapParts(areas, partsID, AddressOf(self, acceleration), a3, a4, a5, rotY);
                    int partsInfo = Pointer<CEditGround>(self.address)->partsInfo.address;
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
    DC_FUNCTION(0x1a1760, "GetAlt__11CEditGroundFfff", Float, CEditGround_GetAlt, (Pointer<CEditGround> self, Float a1, Float a2, Float a3))
    {
        int areaCode = CEditGround_GetAreaCode(self, a1, a2, a3);
        Float alt2;
        if (areaCode < 0)
            alt2 = 0.0f;
        else
            alt2 = CEditArea_GetAlt2(self->areas[areaCode], a1, a2, a3);
        return alt2;
    }

    // CEditGround::GetAlt_i(float, float, float): it calls CEditGround::GetAreaCode, CEditArea::GetAlt_i.
    DC_FUNCTION(0x1a17f0, "GetAlt_i__11CEditGroundFfff", int, CEditGround_GetAlt_i, (Pointer<CEditGround> self, Float a1, Float a2, Float a3))
    {
        int areaCode = CEditGround_GetAreaCode(self, a1, a2, a3);
        int alt_i2;
        if (areaCode < 0)
            alt_i2 = 0;
        else
            alt_i2 = CEditArea_GetAlt_i2(self->areas[areaCode], a1, a2, a3);
        return alt_i2;
    }

    // CEditGround::GetPartsID(float, float, float): it calls CEditGround::GetAreaCode, CEditArea::SearchPartsID.
    DC_FUNCTION(0x1a18d0, "GetPartsID__11CEditGroundFfff", int, CEditGround_GetPartsID, (Pointer<CEditGround> self, Float a1, Float a2, Float a3))
    {
        int areaCode = CEditGround_GetAreaCode(self, a1, a2, a3);
        int partsID;
        if (areaCode < 0)
            partsID = -1;
        else
            partsID = CEditArea_SearchPartsID(self->areas[areaCode], a1, a2, a3);
        return partsID;
    }

    // CEditGround::GetParts(float, float, float): it calls CEditGround::GetPartsID.
    DC_FUNCTION(0x1a1960, "GetParts__11CEditGroundFfff", int, CEditGround_GetParts, (int self, Float a1, Float a2, Float a3))
    {
        int partsID = CEditGround_GetPartsID(self, a1, a2, a3);
        if (partsID < 0)
            return 0;
        int n = partsID * 7;
        return self + n * 96 + 48;
    }

    // CEditGround::CheckEffect(): a leaf (no calls).
    DC_FUNCTION(0x1a19c0, "CheckEffect__11CEditGroundFv", int, CEditGround_CheckEffect, (Pointer<CEditGround> self))
    {
        return self->effectTime > 0;
    }

    // CEditGround::SetBuildEffect(int): it calls CMapParts::GetPosition.
    DC_FUNCTION(0x1a19e0, "SetBuildEffect__11CEditGroundFi", void, CEditGround_SetBuildEffect, (Pointer<CEditGround> self, int a1))
    {
        Frame<0x50> frame;
        Pointer<FVector> vector(frame + 0x40);
        if (a1 < 0)
            return;
        if (a1 >= 128)
            return;
        if (self->parts[a1].partsKind)
            return;
        self->effectPart = a1;
        self->effectTime = 15;
        CMapParts_GetPosition(AddressOf(self, parts[a1]), vector);
        self->effectTo = vector->y;
        vector->y += 50.0f;
        callAt<void>(self->parts[a1].vtable->setPositionPtr, AddressOf(self, parts[a1]), vector);
        self->effectFrom = vector->y;
        self->effectStep = (self->effectTo - self->effectFrom) / Float(self->effectTime);
    }

    // CEditGround::EffectTask(): it calls CMapParts::GetPosition.
    DC_FUNCTION(0x1a1b20, "EffectTask__11CEditGroundFv", void, CEditGround_EffectTask, (Pointer<CEditGround> self))
    {
        Frame<0x40> frame;
        Pointer<FVector> vector(frame + 0x30);
        int n = 1;
        int effectPart = self->effectPart;
        if (effectPart >= 0 && effectPart < 128)
            n = 0;
        int n2 = (n & 255) != 0;
        if (!n2)
            n2 = self->effectTime <= 0;
        int n3 = (n2 & 255) != 0;
        if (!n3)
            n3 = self->parts[effectPart].index < 0;
        if (n3 & 255)
        {
            self->effectPart = -1;
            self->effectTime = -1;
            return;
        }
        self->effectTime--;
        int effectPart2 = self->effectPart;
        int n4 = effectPart2 * 7;
        CMapParts_GetPosition(self.address + n4 * 96 + 48, vector);
        vector->y += self->effectStep;
        int effectPart3 = self->effectPart;
        callAt<void>(self->parts[effectPart3].vtable->setPositionPtr, AddressOf(self, parts[effectPart3]), vector);
        if (self->effectTime > 0)
            return;
        vector->y = self->effectTo;
        int effectPart4 = self->effectPart;
        callAt<void>(self->parts[effectPart4].vtable->setPositionPtr, AddressOf(self, parts[effectPart4]), vector);
    }

    // CEditGround::SetFocusParts(float, float, float): it calls CEditGround::GetAreaCode, CEditArea::SearchPartsID,
    // CheckDelete, CEditGround::GetPartsID.
    DC_FUNCTION(0x1a1d00, "SetFocusParts__11CEditGroundFfff", void, CEditGround_SetFocusParts, (Pointer<CEditGround> self, Float a1, Float a2, Float a3))
    {
        self->focusPart = -1;
        int areaCode = CEditGround_GetAreaCode(self, a1, a2, a3);
        if (areaCode >= 0)
        {
            int areas = self->areas[areaCode].address;
            int partsID = CEditArea_SearchPartsID(areas, a1, a2, a3);
            if (partsID >= 0)
            {
                int n = partsID * 7;
                if (!CheckDelete(areas, self.address + n * 96 + 48, a1, a2, a3))
                    self->focusPart = CEditGround_GetPartsID(self, a1, a2, a3);
            }
        }
    }

    // CEditGround::EditAreaClip(CCamera *, float): it calls CCamera::GetPos, CCamera::GetRef, sceVu0SubVector,
    // CEditGround::GetAreaCode, sceVu0Normalize, sceVu0ScaleVector, sceVu0AddVector, sceVu0CopyVector and others.
    DC_FUNCTION(0x1a1e30, "EditAreaClip__11CEditGroundFP7CCameraf", void, CEditGround_EditAreaClip, (Pointer<CEditGround> self, int a1, Float a2))
    {
        Frame<0x170> frame;
        Pointer<EditAreaClipFrame> editAreaClipFrame(frame + 0x0);
        Pointer<FVector> vector(frame + 0x90);
        Pointer<FVector> vector2(frame + 0xa0);
        Pointer<FVector> vector3(frame + 0xb0);
        Pointer<FVector> vector4(frame + 0xc0);
        Pointer<FVector> vector5(frame + 0xd0);
        Pointer<FVector> vector6(frame + 0xe0);
        Pointer<FVector> vector7(frame + 0xf0);
        Pointer<FVector> vector8(frame + 0x110);
        Pointer<FVector> vector9(frame + 0x120);
        Pointer<FVector> vector10(frame + 0x130);
        Pointer<FVector> vector11(frame + 0x140);
        Pointer<FVector> vector12(frame + 0x150);
        Pointer<FVector> vector13(frame + 0x160);
        copyBytes(vector3, 0x26ae50, 16);
        if (!a1)
        {
            sceVu0CopyVector(vector3, vector4);
            sceVu0CopyVector(vector5, vector4);
        }
        else
        {
            CCamera_GetPos(a1, vector3);
            CCamera_GetRef(a1, vector4);
            sceVu0SubVector(vector5, vector4, vector3);
            if (CEditGround_GetAreaCode(self, vector3->x, vector3->y, vector3->z) < 0)
            {
                sceVu0SubVector(vector6, vector4, vector3);
                vector6->y = 0.0f;
                sceVu0Normalize(vector6, vector6);
                sceVu0ScaleVector(vector6, vector6, 500.0f);
                sceVu0AddVector(vector4, vector3, vector6);
            }
        }
        Float f2 = 0.0f;
        for (int i = 0; turn(i < 4); i++)
        {
            int areas = self->areas[i].address;
            if (!areas)
                break;
            CEditArea_GetOffset(areas, vector2);
            Float f3 = 2.0f * CEditArea_GetUnitAlt(areas);
            vector2->y -= f3;
            vector2->w = 1.0f;
            sceVu0CopyVector(vector, vector2);
            Float unitSize = CEditArea_GetUnitSize(areas);
            Float f4 = unitSize * Float(CEditArea_GetWidth(areas));
            editAreaClipFrame->box[0].x += f4;
            Float f5 = 32.0f * CEditArea_GetUnitAlt(areas);
            editAreaClipFrame->box[0].y += f5;
            Float unitSize2 = CEditArea_GetUnitSize(areas);
            Float f6 = unitSize2 * Float(CEditArea_GetHeight(areas));
            editAreaClipFrame->box[0].z += f6;
            editAreaClipFrame->areaDepths[i] = -1.0f;
            editAreaClipFrame->areaDots[i] = -1.0f;
            if (MGClipBox(vector))
                self->areaShown[i] = 0;
            else
            {
                self->areaShown[i] = 1;
                sceVu0AddVector(vector9, vector, vector2);
                sceVu0ScaleVector(vector9, vector9, 0.5f);
                sceVu0SubVector(vector8, vector9, vector3);
                Float sceVu0InnerProduct2 = sceVu0InnerProduct(vector8, vector5);
                editAreaClipFrame->areaDots[i] = sceVu0InnerProduct2;
                if (sceVu0InnerProduct2 > 0.0f)
                    f2 += 1.0f;
                sceVu0CopyVector(vector12, vector);
                vector12->y = 0.0f;
                sceVu0CopyVector(vector13, vector2);
                vector13->y = 0.0f;
                Float x4 = editAreaClipFrame->box[0].x;
                vector10->x = x4;
                vector10->y = 0.0f;
                Float z = vector2->z;
                vector10->z = z;
                Float x5 = vector2->x;
                vector11->x = x5;
                vector11->y = 0.0f;
                Float z2 = editAreaClipFrame->box[0].z;
                vector11->z = z2;
                int n = 0;
                int n2 = 0;
                Float x6 = vector4->x;
                if (x6 < x5)
                    n = -1;
                if (x6 > x4)
                    n = 1;
                Float z3 = vector4->z;
                if (z3 < z)
                    n2 = -1;
                if (z3 > z2)
                    n2 = 1;
                if (n < 0 && n2 < 0)
                    editAreaClipFrame->areaDepths[i] = DistVector2(vector4, vector13);
                else if (!n && n2 < 0)
                {
                    Float f7 = z3 - vector13->z;
                    if (f7 < 0.0f)
                        f7 = -f7;
                    editAreaClipFrame->areaDepths[i] = f7;
                }
                else if (n > 0 && n2 < 0)
                    editAreaClipFrame->areaDepths[i] = DistVector2(vector4, vector10);
                else if (n < 0 && !n2)
                {
                    Float f7 = x6 - vector13->x;
                    if (f7 < 0.0f)
                        f7 = -f7;
                    editAreaClipFrame->areaDepths[i] = f7;
                }
                else if (!n && !n2)
                    editAreaClipFrame->areaDepths[i] = 0.0f;
                else if (n > 0 && !n2)
                {
                    Float f7 = x6 - vector12->x;
                    if (f7 < 0.0f)
                        f7 = -f7;
                    editAreaClipFrame->areaDepths[i] = f7;
                }
                else if (n < 0 && n2 > 0)
                    editAreaClipFrame->areaDepths[i] = DistVector2(vector4, vector11);
                else if (!n && n2 > 0)
                {
                    Float f7 = z3 - vector12->z;
                    if (f7 < 0.0f)
                        f7 = -f7;
                    editAreaClipFrame->areaDepths[i] = f7;
                }
                else if (n > 0 && n2 > 0)
                    editAreaClipFrame->areaDepths[i] = DistVector2(vector4, vector12);
                if (a2 > 0.0f && editAreaClipFrame->areaDepths[i] > a2)
                    self->areaShown[i] = 0;
            }
        }
        if (a2 < 0.0f)
            self->clipDist = -1.0f;
        else
        {
            int n = -1;
            int fptosi2 = -1;
            for (int i = 0; turn(i < 4); i++)
            {
                if (!self->areas[i])
                    break;
                if (self->areaShown[i])
                {
                    Float areaDepths = editAreaClipFrame->areaDepths[i];
                    if (areaDepths >= 0.0f)
                    {
                        if (n < 0)
                        {
                            n = i;
                            fptosi2 = fptosi(areaDepths);
                        }
                        else if (Float(fptosi2) > areaDepths)
                        {
                            n = i;
                            fptosi2 = fptosi(areaDepths);
                        }
                    }
                }
            }
            int town = self->town;
            if (town != 2)
            {
                if (town == 1)
                {
                    if (editAreaClipFrame->areaDepths[0] <= vector7->z)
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
                            self->clipX = vector3->x;
                            self->clipY = vector3->y;
                            self->clipZ = vector3->z;
                            self->clipDist = 1200.0f;
                        }
                    }
                }
            }
            else
            {
                for (int i = 0; turn(i < 4); i++)
                {
                    if (!self->areas[i])
                        break;
                    if (i == n)
                        self->areaShown[i] = 1;
                    else
                        self->areaShown[i] = 0;
                    Float areaDepths = editAreaClipFrame->areaDepths[i];
                    if (areaDepths > 0.0f && areaDepths < 600.0f)
                        self->areaShown[i] = 1;
                }
            }
        }
    }

    // CEditGround::GetRandomPlanePos(float *, float (*)[4], int, float *): it calls CEditArea::GetWidth,
    // CEditArea::GetHeight, CEditArea::GetPartsID, CEditArea::GetPartsExtra, CEditArea::GetPos, CEditArea::GetAlt,
    // DistVector, CEditArea::GetAlt_i and others.
    DC_FUNCTION(0x1a26d0, "GetRandomPlanePos__11CEditGroundFPfPA4_fiPf", int, CEditGround_GetRandomPlanePos, (Pointer<CEditGround> self, int a1, int a2, int a3, int a4))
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
        argSpills4->r5 = a1;
        argSpills3->r6 = a2;
        argSpills2->r7 = a3;
        argSpills->r8 = a4;
        int i = 0;
        int i2 = 0;
        int i3 = 0;
        while (self->areas[i3])
        {
            i2++;
            i3++;
            loopTurned();
        }
        if (!i2)
            return 0;
        for (int i4 = 0; turn(i4 < i2); i4++)
        {
            getRandomPlanePosFrame->areaWidth = CEditArea_GetWidth(self->areas[i4]);
            getRandomPlanePosFrame->areaHeight = CEditArea_GetHeight(self->areas[i4]);
            for (int i5 = 2; turn(i5 < int(getRandomPlanePosFrame->areaWidth - 2)); i5++)
            {
                for (int i6 = 2; turn(i6 < int(getRandomPlanePosFrame->areaHeight - 2)); i6++)
                {
                    if (CEditArea_GetPartsID(self->areas[i4], i5, i6) < 0 || CEditArea_GetPartsExtra(self->areas[i4], i5, i6) == 1)
                    {
                        int n = 0;
                        CEditArea_GetPos2(self->areas[i4], vector3, i5, 0, i6);
                        getRandomPlanePosFrame->partPos.x = vector3->x;
                        getRandomPlanePosFrame->partPos.y = CEditArea_GetAlt(self->areas[i4], i5, i6);
                        getRandomPlanePosFrame->partPos.z = vector3->z;
                        int r8 = argSpills->r8;
                        if (asFloat(*Pointer<uint32_t>(r8 + 12)) > 0.0f)
                        {
                            Float distVector2 = DistVector2(r8, vector);
                            if (distVector2 > asFloat(*Pointer<uint32_t>(argSpills->r8 + 12)))
                                n = 1;
                        }
                        for (int i7 = 0; turn(i7 < argSpills2->r7); i7++)
                        {
                            getRandomPlanePosFrame->pointOffset = i7 << 4;
                            Float distVector2 = DistVector2(argSpills3->r6 + getRandomPlanePosFrame->pointOffset, vector);
                            if (distVector2 < asFloat(*Pointer<uint32_t>(getRandomPlanePosFrame->pointOffset + argSpills3->r6 + 12)))
                            {
                                n = 1;
                                break;
                            }
                        }
                        if (CEditArea_GetAlt_i(self->areas[i4], i5, i6) > 0)
                            n = 1;
                        if (!n)
                        {
                            getRandomPlanePosFrame->cells[i] = (i4 << 16) | (i5 | (i6 << 8));
                            i++;
                        }
                    }
                }
            }
        }
        if (!i)
            return 0;
        int rand2 = rand();
        int cells = getRandomPlanePosFrame->cells[rand2 % i];
        int n = cells & 255;
        int n2 = (cells >> 8) & 255;
        Pointer<CEditGround> editGround((((cells >> 16) & 255) << 2) + self.address);
        CEditArea_GetPos2(editGround->areas[0], vector32, n, 0, n2);
        Float f2 = 0.5f * CEditArea_GetUnitSize(editGround->areas[0]);
        *Pointer<uint32_t>(argSpills4->r5) = (vector32->x + f2).bits;
        Float alt = CEditArea_GetAlt(self->areas[0], n, n2);
        *Pointer<uint32_t>(argSpills4->r5 + 4) = alt.bits;
        Float f3 = 0.5f * CEditArea_GetUnitSize(editGround->areas[0]);
        *Pointer<uint32_t>(argSpills4->r5 + 8) = (vector32->z + f3).bits;
        return 1;
    }

    // CEditGround::GetNearParts(CMapParts **, int, CBoxVu0 *, CBoxVu0 *): it calls CMapParts::CheckBox,
    // CMapParts::CheckBox2.
    DC_FUNCTION(0x1a2a90, "GetNearParts__11CEditGroundFPP9CMapPartsiP7CBoxVu0P7CBoxVu0", int, CEditGround_GetNearParts, (int self, int a1, int a2, int a3, int a4))
    {
        int i = a1;
        int n = a4;
        int i2 = 0;
        int i3 = self + 48;
        int i4 = 0;
        while (turn(i4 < 128))
        {
            if (int(*Pointer<uint32_t>(i3 + 232)) >= 0 && CMapParts_CheckBox(i3, a3))
            {
                if (i2 >= a2)
                    return i2;
                *Pointer<uint32_t>(i) = i3;
                i += 4;
                i2++;
            }
            i4++;
            i3 += 672;
        }
        if (!n)
            n = a3;
        for (int i5 = 0; turn(i5 < 64); i5++)
        {
            if (Member(CMapParts, index, uint32_t(i5 * 672 + self + 0x16028)) >= 0)
            {
                int n2 = i5 * 672 + self + 0x15f40;
                if (CMapParts_CheckBox2(n2, n))
                {
                    if (i2 >= a2)
                        return i2;
                    *Pointer<uint32_t>(i) = n2;
                    i += 4;
                    i2++;
                }
            }
        }
        return i2;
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
        for (int i = 0; turn(i < 4); i++)
        {
            int areas = self->areas[i].address;
            if (areas)
                CEditArea_Clear(areas);
            self->areaShown[i] = 1;
        }
        self->effectTime = -1;
        self->effectPart = -1;
        self->effectFrom = 0.0f;
        self->effectTo = 0.0f;
        self->effectStep = 0.0f;
        int partsInfo = self->partsInfo.address;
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
        self->riverParts = 0;
        self->roadParts = 0;
        self->partsInfo = nullptr;
        for (int i = 0; turn(i < 4); i++)
        {
            self->areas[i] = nullptr;
            self->areaShown[i] = 1;
        }
        for (int i = 0; turn(i < 64); i++)
        {
            int n = i * 7;
            CMapParts_Initialize(self.address + n * 96 + 0x15f40);
        }
        for (int i = 0; turn(i <= 0); i++)
            Pointer<CEditGround>(i * 4 + self.address)->word20740 = 0;
        for (int i = 0; turn(i < 4); i++)
            self->waters[i].on = 0;
        for (int i = 0; turn(i < 128); i++)
            self->peoplePoints[i] = nullptr;
        self->peoplePointCount = 0;
        self->waterOff = 0;
        CEditGround_Clear(self);
        self->clipDist = -1.0f;
    }

    // CEditGround::RemakeGrid(): a leaf (no calls).
    DC_FUNCTION(0x1a59b0, "RemakeGrid__11CEditGroundFv", void, CEditGround_RemakeGrid, (Pointer<CEditGround> self))
    {
        for (int i = 0; turn(i < 4); i++)
        {
            Pointer<CEditArea> areas = self->areas[i];
            if (areas)
                areas->gridChanged = 1;
        }
    }

    // CheckDelete(CEditArea *, CMapParts *, float, float, float): it calls CEditArea::GetPos, CEditArea::GetMapNo,
    // CEditArea::GetAreaID.
    DC_FUNCTION(0x1a5b20, "CheckDelete__FP9CEditAreaP9CMapPartsfff", int, CheckDelete, (int a0, Pointer<CMapParts> a1, Float a2, Float a3, Float a4))
    {
        Frame<0x60> frame;
        Pointer<IntVector> intVector(frame + 0x50);
        CEditArea_GetPos(a0, intVector, a2, a3, a4);
        int x4 = intVector->x;
        int z = intVector->z;
        if (CEditArea_GetMapNo(a0) == 1 && a1->partsKind != 3)
        {
            int areaID = CEditArea_GetAreaID(a0);
            if (areaID == 2)
            {
                if (x4 == 4 && !z)
                    return 1;
                if (x4 == 3 && z == 7)
                    return 1;
            }
            else if (areaID != 1)
            {
                if (!areaID)
                {
                    if (x4 == 5 && !z)
                        return 1;
                    if (x4 == 2 && z == 7)
                        return 1;
                }
            }
            else
            {
                if (x4 == 3 && z == 5)
                    return 1;
                if (x4 == 11 && z == 3)
                    return 1;
            }
        }
        return 0;
    }

    // CPartsCursor::Draw(float *, int, int): it calls sceVu0CopyVector, CFrame::SetPosition, CFrame::SetRotation,
    // CFrame::SetScale, MGDraw.
    DC_FUNCTION(0x1a5cb0, "Draw__12CPartsCursorFPfii", void, CPartsCursor_Draw, (Pointer<CPartsCursor> self, int a1, int a2, int a3))
    {
        Frame<0xc0> frame;
        Pointer<FVector> vector(frame + 0xa0);
        Pointer<FVector> vector2(frame + 0xb0);
        int n = a2 << 1;
        int n2 = a3 << 1;
        sceVu0CopyVector(vector2, a1);
        vector2->x -= 0.5f * (self->unitSize * Float(a2));
        vector2->z -= 0.5f * (self->unitSize * Float(a3));
        vector2->x += 0.25f * self->unitSize;
        vector2->z += 0.25f * self->unitSize;
        sceVu0CopyVector(vector, vector2);
        for (int i = 0; turn(i < n); i++)
        {
            vector->z = vector2->z;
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
                CFrame_SetPosition(*Pointer<uint32_t>(n3 * 4 + self.address + 8), vector);
                CFrame_SetRotation(*Pointer<uint32_t>(n3 * 4 + self.address + 8), 0.0f, 1.5707964f * Float(n4), 0.0f);
                Float f2 = self->unitSize / 100.0f;
                CFrame_SetScale2(*Pointer<uint32_t>(n3 * 4 + self.address + 8), f2, f2, f2);
                MGDraw(*Pointer<uint32_t>(n3 * 4 + self.address + 8));
                vector->z += 0.5f * self->unitSize;
            }
            vector->x += 0.5f * self->unitSize;
        }
    }

    // CEditGround::RequestCheck(): it calls memset, CEditGround::NornRequest, CEditGround::MatatagiRequest,
    // CEditGround::QueensRequest, CEditGround::MuskaRequest, CEditGround::YellowRequest, CEditPartsInfo::CheckComplete.
    DC_FUNCTION(0x1a5fe0, "RequestCheck__11CEditGroundFv", void, CEditGround_RequestCheck, (Pointer<CEditGround> self))
    {
        Frame<0x1890> frame;
        Pointer<RequestCheckFrame> requestCheckFrame(frame + 0x0);
        Pointer<uint8_t> bytes(frame + 0x0);
        memset(AddressOf(requestCheckFrame, partsByNo[0]), 0, 6144);
        Pointer<CMapParts> mapParts = AddressOf(self, parts[0]);
        for (int i = 0; turn(i < 24); i++)
        {
            requestCheckFrame->counts[i] = 0;
            self->partsInfo->requests[i] = 0;
        }
        int i = 0;
        Pointer<RequestCheckFrame> requestCheckFrame2(nullptr);
        while (turn(i < 128))
        {
            if (mapParts->index >= 0)
            {
                int partsNo = mapParts->partsNo;
                if (partsNo >= 0 && partsNo < 24)
                {
                    requestCheckFrame2 = Pointer<RequestCheckFrame>((partsNo << 8) + bytes.address);
                    int counts = requestCheckFrame->counts[partsNo];
                    requestCheckFrame->counts[partsNo] = counts + 1;
                    requestCheckFrame2->partsByNo[counts] = mapParts;
                }
            }
            i++;
            mapParts = Pointer<CMapParts>(mapParts.address + 672);
        }
        int town = self->town;
        if (town != 4)
        {
            if (town != 3)
            {
                if (town != 2)
                {
                    if (town != 1)
                    {
                        if (!town)
                            CEditGround_NornRequest(self, AddressOf(requestCheckFrame, partsByNo[0]), requestCheckFrame2);
                    }
                    else
                        CEditGround_MatatagiRequest(self, AddressOf(requestCheckFrame, partsByNo[0]), requestCheckFrame2);
                }
                else
                    CEditGround_QueensRequest(self, AddressOf(requestCheckFrame, partsByNo[0]), requestCheckFrame2);
            }
            else
                CEditGround_MuskaRequest(self, AddressOf(requestCheckFrame, partsByNo[0]), requestCheckFrame2);
        }
        else
            CEditGround_YellowRequest(self, AddressOf(requestCheckFrame, partsByNo[0]), requestCheckFrame2);
        for (int i2 = 0; turn(i2 < 24); i2++)
        {
            if (!CEditPartsInfo_CheckComplete(self->partsInfo, i2))
                self->partsInfo->requests[i2] = 0;
        }
    }

    // CEditGround::MatatagiRequest(CMapParts (**)[64]): it calls CEditArea::ChainWorkClear, CEditArea::CheckRiverChain,
    // CEditGround::CheckPartsRect, CEditGround::GetRectParts, CEditArea::GetPartsRect, CMapParts::GetPosition,
    // CEditGround::GetAlt_i.
    DC_FUNCTION(0x1a6d90, "MatatagiRequest__11CEditGroundFPA64_P9CMapParts", void, CEditGround_MatatagiRequest, (Pointer<CEditGround> self, Pointer<MapPartsRow> a1, int a2))
    {
        Frame<0x8e0> frame;
        Pointer<MatatagiRequestFrame> matatagiRequestFrame(frame + 0x0);
        Pointer<IntRect> intRect(frame + 0x440);
        Pointer<IntRect> intRect2(frame + 0x450);
        Pointer<IntRect> intRect3(frame + 0x460);
        Pointer<FVector> vector(frame + 0x470);
        Pointer<IntRect> intRect4(frame + 0x480);
        Pointer<FVector> vector2(frame + 0x490);
        Pointer<IntRect> intRect5(frame + 0x8a0);
        self->partsInfo->goalCount = 10;
        int areas = self->areas[0].address;
        if (!areas)
            return;
        if (!self->areas[1])
            return;
        if (!self->areas[2])
            return;
        CEditArea_ChainWorkClear(areas);
        int riverChain = CEditArea_CheckRiverChain(self->areas[0], 5, 0, 2, 7);
        CEditArea_ChainWorkClear(self->areas[1]);
        int n = riverChain & CEditArea_CheckRiverChain(self->areas[1], 3, 5, 11, 3);
        CEditArea_ChainWorkClear(self->areas[2]);
        if (n & CEditArea_CheckRiverChain(self->areas[2], 4, 0, 3, 7))
            self->partsInfo->requests[16] = 1;
        if (a1->parts[0])
        {
            if (CEditGround_CheckPartsRect(self, 0, 0, Rect(0, 0, 4, 1)))
                self->partsInfo->requests[0] = 1;
            if (CEditGround_CheckPartsRect(self, 0, 1, Rect(0, 5, 1, 1)))
                self->partsInfo->requests[0] = 1;
        }
        if (a1->parts[64])
        {
            intRect->h = 0;
            intRect->w = 0;
            intRect->y = 0;
            intRect->x = 0;
            CEditGround_GetRectParts(self, intRect, a1->parts[64], 1);
            int partsRect = CEditArea_GetPartsRect(self->areas[a1->parts[64]->areaNo], intRect, AddressOf(matatagiRequestFrame, parts[0]), 256);
            int i = 0;
            for (int i2 = 0; turn(i2 < partsRect); i2++)
            {
                if (self->parts[matatagiRequestFrame->parts[i2]].partsNo == 15)
                    i++;
                if (i >= 4)
                {
                    self->partsInfo->requests[1] = 1;
                    break;
                }
            }
        }
        if (a1->parts[128])
        {
            intRect2->h = 0;
            intRect2->w = 0;
            intRect2->y = 0;
            intRect2->x = 0;
            CEditGround_GetRectParts(self, intRect2, a1->parts[128], 3);
            int areaNo = a1->parts[128]->areaNo;
            if (CEditGround_CheckPartsRect(self, 11, areaNo, intRect2))
                self->partsInfo->requests[2] = 1;
            if (CEditGround_CheckPartsRect(self, 12, areaNo, intRect2))
                self->partsInfo->requests[2] = 1;
            if (CEditGround_CheckPartsRect(self, 13, areaNo, intRect2))
                self->partsInfo->requests[2] = 1;
        }
        if (a1->parts[192])
        {
            intRect3->h = 0;
            intRect3->w = 0;
            intRect3->y = 0;
            intRect3->x = 0;
            CEditGround_GetRectParts(self, intRect3, a1->parts[192], 4);
            if (CEditGround_CheckPartsRect(self, 14, a1->parts[192]->areaNo, intRect3))
                self->partsInfo->requests[3] = 1;
        }
        if (a1->parts[256])
        {
            if (CEditGround_CheckPartsRect(self, 4, 2, Rect(0, 5, 7, 3)))
                self->partsInfo->requests[4] = 1;
        }
        int parts2 = a1->parts[320].address;
        if (parts2)
        {
            CMapParts_GetPosition(parts2, vector);
            if (CEditGround_GetAlt_i(self, vector->x, vector->y, vector->z) > 0)
                self->partsInfo->requests[5] = 1;
        }
        if (a1->parts[384] && a1->parts[192])
        {
            intRect4->h = 0;
            intRect4->w = 0;
            intRect4->y = 0;
            intRect4->x = 0;
            CEditGround_GetRectParts(self, intRect4, a1->parts[192], 3);
            if (CEditGround_CheckPartsRect(self, 6, a1->parts[192]->areaNo, intRect4))
                self->partsInfo->requests[6] = 1;
        }
        int parts3 = a1->parts[448].address;
        if (parts3)
        {
            CMapParts_GetPosition(parts3, vector2);
            if (CEditGround_GetAlt_i(self, vector2->x, vector2->y, vector2->z) > 0)
                self->partsInfo->requests[7] = 1;
        }
        if (!a1->parts[896])
            return;
        intRect5->h = 0;
        intRect5->w = 0;
        intRect5->y = 0;
        intRect5->x = 0;
        CEditGround_GetRectParts(self, intRect5, a1->parts[896], 1);
        int partsRect = CEditArea_GetPartsRect(self->areas[a1->parts[896]->areaNo], intRect5, AddressOf(matatagiRequestFrame, parts2[0]), 256);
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
    DC_FUNCTION(0x1a73f0, "QueensRequest__11CEditGroundFPA64_P9CMapParts", void, CEditGround_QueensRequest, (Pointer<CEditGround> self, Pointer<MapPartsRow> a1, int a2))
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
        if (a1->parts[0])
        {
            if (CEditGround_CheckPartsRect(self, 0, 1, Rect(0, 0, 1, 7)))
                self->partsInfo->requests[0] = 1;
            if (CEditGround_CheckPartsRect(self, 0, 2, Rect(0, 0, 1, 8)))
                self->partsInfo->requests[0] = 1;
        }
        if (a1->parts[64] && a1->parts[640])
        {
            intRect->h = 0;
            intRect->w = 0;
            intRect->y = 0;
            intRect->x = 0;
            CEditGround_GetRectParts(self, intRect, a1->parts[640], 3);
            if (CEditGround_CheckPartsRect(self, 1, a1->parts[640]->areaNo, intRect))
                self->partsInfo->requests[1] = 1;
        }
        if (a1->parts[128] && a1->parts[512])
        {
            intRect2->h = 0;
            intRect2->w = 0;
            intRect2->y = 0;
            intRect2->x = 0;
            CEditGround_GetRectParts(self, intRect2, a1->parts[512], 2);
            if (CEditGround_CheckPartsRect(self, 2, a1->parts[512]->areaNo, intRect2))
                self->partsInfo->requests[2] = 1;
        }
        if (a1->parts[192] && a1->parts[64])
        {
            intRect3->h = 0;
            intRect3->w = 0;
            intRect3->y = 0;
            intRect3->x = 0;
            CEditGround_GetRectParts(self, intRect3, a1->parts[64], 2);
            if (CEditGround_CheckPartsRect(self, 3, a1->parts[64]->areaNo, intRect3))
                self->partsInfo->requests[3] = 1;
        }
        Pointer<CMapParts> parts2 = a1->parts[256];
        if (parts2)
        {
            Pointer<CMapParts> parts3 = a1->parts[576];
            if (!parts3)
                self->partsInfo->requests[4] = 1;
            else if (parts2->areaNo != parts3->areaNo)
                self->partsInfo->requests[4] = 1;
        }
        int parts3 = a1->parts[320].address;
        if (parts3 && !CMapParts_GetRotY(parts3))
            self->partsInfo->requests[5] = 1;
        int parts4 = a1->parts[384].address;
        if (parts4 && a1->parts[704] && CMapParts_GetRotY(parts4) == -1)
        {
            intRect4->h = 0;
            intRect4->w = 0;
            intRect4->y = 0;
            intRect4->x = 0;
            CEditGround_GetRectParts(self, intRect4, a1->parts[704], 3);
            if (CEditGround_CheckPartsRect(self, 6, a1->parts[704]->areaNo, intRect4))
                self->partsInfo->requests[6] = 1;
        }
        Pointer<CMapParts> parts5 = a1->parts[448];
        if (parts5 && !parts5->areaNo)
            self->partsInfo->requests[7] = 1;
        if (a1->parts[512])
        {
            intRect5->h = 0;
            intRect5->w = 0;
            intRect5->y = 0;
            intRect5->x = 0;
            CEditGround_GetRectParts2(self, intRect5, a1->parts[512], 0, 3);
            if (CEditGround_CheckPartsRect(self, 13, a1->parts[512]->areaNo, intRect5))
                self->partsInfo->requests[8] = 1;
        }
        if (!a1->parts[576])
            return;
        if (!a1->parts[512])
            return;
        intRect6->h = 0;
        intRect6->w = 0;
        intRect6->y = 0;
        intRect6->x = 0;
        CEditGround_GetRectParts(self, intRect6, a1->parts[512], 1);
        if (!CEditGround_CheckPartsRect(self, 9, a1->parts[512]->areaNo, intRect6))
            return;
        self->partsInfo->requests[9] = 1;
    }

    // CheckRot(CMapParts *, CMapParts *, int): it calls CMapParts::GetRotY.
    DC_FUNCTION(0x1a7890, "CheckRot__FP9CMapPartsP9CMapPartsi", int, CheckRot, (int a0, int a1, int a2))
    {
        if (!a0 || !a1)
            return 0;
        int i = a2 + CMapParts_GetRotY(a0);
        int rotY = CMapParts_GetRotY(a1);
        if (i >= 3)
            i -= 4;
        if (i < -1)
            i += 4;
        return i == rotY;
    }

    // CEditArea::GetGrid(CVector3<f> *, float, float, float): it calls CEditArea::GetPos.
    DC_FUNCTION(0x16ec90, "GetGrid__9CEditAreaFP11CVector3<f>fff", void, CEditArea_GetGrid, (int self, int a1, Float a2, Float a3, Float a4))
    {
        Frame<0x40> frame;
        Pointer<IntVector> intVector(frame + 0x30);
        CEditArea_GetPos(self, intVector, a2, a3, a4);
        CEditArea_GetPos2(self, a1, intVector->x, intVector->y, intVector->z);
    }

    // CEditArea::PickUpPoly(CCPoly *, CRect<i>): it calls CEditArea::GetCode, CEditArea::GetPos, memset,
    // sceVu0CopyVector.
    DC_FUNCTION(0x16f730, "PickUpPoly__9CEditAreaFP6CCPoly8CRect<i>", int, CEditArea_PickUpPoly, (Pointer<CEditArea> self, int a1, int a2))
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
        *Pointer<Quad>(frame + 0xa0) = *Pointer<Quad>(a2);
        int i = 0;
        for (int x4 = pickUpPolyFrame->area.x; turn(x4 < pickUpPolyFrame->area.x + pickUpPolyFrame->area.w); x4++)
        {
            int y4 = pickUpPolyFrame->area.y;
            for (int i2 = y4; turn(i2 < y4 + pickUpPolyFrame->area.h); i2++)
            {
                if (x4 >= 0 && x4 < self->width && i2 >= 0 && i2 < self->height && CEditArea_GetCode(self, x4, i2) != 129)
                {
                    CEditArea_GetPos2(self, vector3, x4, 0, i2);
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
                    sceVu0CopyVector(collisionPoly.address + 80, vector4);
                    sceVu0CopyVector(collisionPoly.address + 96, vector2);
                    sceVu0CopyVector(collisionPoly.address + 112, vector5);
                    sceVu0CopyVector(collisionPoly.address + 128, vector6);
                    Float attr442 = asFloat(pickUpPolyFrame->attr44);
                    Float word482 = asFloat(pickUpPolyFrame->word48);
                    Float word4C2 = asFloat(pickUpPolyFrame->word4C);
                    Pointer<CollisionPoly>(collisionPoly.address + 80)->attr40 = pickUpPolyFrame->attr40;
                    Pointer<CollisionPoly>(collisionPoly.address + 80)->attr44 = attr442.bits;
                    Pointer<CollisionPoly>(collisionPoly.address + 80)->word48 = word482.bits;
                    Pointer<CollisionPoly>(collisionPoly.address + 80)->word4C = word4C2.bits;
                    collisionPoly = Pointer<CollisionPoly>(collisionPoly.address + 160);
                    i += 2;
                }
            }
        }
        return i;
    }

    // CEditGround::CheckPartsRect(int, int, CRect<i> &): it calls CEditArea::GetPartsRect.
    DC_FUNCTION(0x1a61e0, "CheckPartsRect__11CEditGroundFiiR8CRect<i>", int, CEditGround_CheckPartsRect, (Pointer<CEditGround> self, int a1, int a2, int a3))
    {
        Frame<0x430> frame;
        Pointer<CheckPartsRectFrame> checkPartsRectFrame(frame + 0x0);
        if (a2 < 0 || a2 >= 4)
            return 0;
        int areas = self->areas[a2].address;
        if (!areas)
            return 0;
        int partsRect = CEditArea_GetPartsRect(areas, a3, AddressOf(checkPartsRectFrame, parts[0]), 256);
        for (int i = 0; turn(i < partsRect); i++)
        {
            if (self->parts[checkPartsRectFrame->parts[i]].partsNo == a1)
                return 1;
        }
        return 0;
    }

    // CEditGround::GetRectParts(CRect<i> *, CMapParts *, int): it calls CMapParts::GetPosition,
    // CEditGround::GetAreaCode, CEditArea::GetPos, CMapParts::GetWidth, CMapParts::GetHeight.
    DC_FUNCTION(0x1a62c0, "GetRectParts__11CEditGroundFP8CRect<i>P9CMapPartsi", void, CEditGround_GetRectParts, (Pointer<CEditGround> self, Pointer<IntRect> a1, int a2, int a3))
    {
        Frame<0xa0> frame;
        Pointer<FVector> vector(frame + 0x70);
        Pointer<IntVector> intVector(frame + 0x80);
        Pointer<uint32_t> values(frame + 0x90);
        values[0] = 0;
        values[1] = 0;
        values[2] = 0;
        values[3] = 0;
        *Pointer<Quad>(a1.address) = *Pointer<Quad>(values.address);
        if (!a2)
            return;
        CMapParts_GetPosition(a2, vector);
        int areaCode = CEditGround_GetAreaCode(self, vector->x, vector->y, vector->z);
        if (areaCode < 0)
            return;
        if (areaCode >= 4)
            return;
        int areas = self->areas[areaCode].address;
        if (!areas)
            return;
        CEditArea_GetPos(areas, intVector, vector->x, vector->y, vector->z);
        int width = CMapParts_GetWidth(a2);
        int height = CMapParts_GetHeight(a2);
        a1->x = intVector->x - (width >> 1) - a3;
        a1->y = intVector->z - (height >> 1) - a3;
        int n = a3 << 1;
        a1->w = width + n;
        a1->h = height + n;
    }

    // CEditGround::GetRectParts(CRect<i> *, CMapParts *, int, int): it calls CMapParts::GetPosition,
    // CEditGround::GetAreaCode, CEditArea::GetPos, CMapParts::GetRotY, CMapParts::SetRotY, CMapParts::GetWidth,
    // CMapParts::GetHeight.
    DC_FUNCTION(0x1a6410, "GetRectParts__11CEditGroundFP8CRect<i>P9CMapPartsii", void, CEditGround_GetRectParts2, (Pointer<CEditGround> self, Pointer<IntRect> a1, int a2, int a3, int a4))
    {
        Frame<0xf0> frame;
        Pointer<GetRectPartsFrame> getRectPartsFrame(frame + 0x0);
        Pointer<FVector> vector(frame + 0xc0);
        Pointer<IntVector> intVector(frame + 0xd0);
        getRectPartsFrame->empty.x = 0;
        getRectPartsFrame->empty.y = 0;
        getRectPartsFrame->empty.w = 0;
        getRectPartsFrame->empty.h = 0;
        *Pointer<Quad>(a1.address) = *Pointer<Quad>(frame + 0xe0);
        if (!a2)
            return;
        CMapParts_GetPosition(a2, vector);
        int areaCode = CEditGround_GetAreaCode(self, vector->x, vector->y, vector->z);
        if (areaCode < 0)
            return;
        if (areaCode >= 4)
            return;
        int areas = self->areas[areaCode].address;
        if (!areas)
            return;
        CEditArea_GetPos(areas, intVector, vector->x, vector->y, vector->z);
        int rotY = CMapParts_GetRotY(a2);
        CMapParts_SetRotY(a2, 0);
        uint32_t width = CMapParts_GetWidth(a2);
        int height = CMapParts_GetHeight(a2);
        CMapParts_SetRotY(a2, rotY);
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
        int rotY2 = CMapParts_GetRotY(a2);
        uint32_t n6 = 0;
        int n7 = 0;
        if (rotY2 != -1)
        {
            if (rotY2 != 2)
            {
                if (rotY2 != 1)
                {
                    if (!rotY2)
                    {
                        n6 = n;
                        n7 = n2;
                    }
                }
                else
                {
                    n6 = n2;
                    n7 = 0 - n;
                }
            }
            else
            {
                n6 = 0 - n;
                n7 = 0 - n2;
            }
        }
        else
        {
            n6 = 0 - n2;
            n7 = n;
        }
        a1->x = n3 + (intVector->x + n6);
        a1->y = n4 + (intVector->z + n7);
        a1->w = 1;
        a1->h = 1;
    }

    // CEditGround::GetRectDirParts(CRect<i> *, CMapParts *, int, int): it calls CMapParts::GetPosition,
    // CEditGround::GetAreaCode, CEditArea::GetPos, CMapParts::GetWidth, CMapParts::GetHeight, CMapParts::GetRotY.
    DC_FUNCTION(0x1a6750, "GetRectDirParts__11CEditGroundFP8CRect<i>P9CMapPartsii", void, CEditGround_GetRectDirParts, (Pointer<CEditGround> self, Pointer<IntRect> a1, int a2, int a3, int a4))
    {
        Frame<0xb0> frame;
        Pointer<FVector> vector(frame + 0x80);
        Pointer<IntVector> intVector(frame + 0x90);
        Pointer<uint32_t> values(frame + 0xa0);
        values[0] = 0;
        values[1] = 0;
        values[2] = 0;
        values[3] = 0;
        *Pointer<Quad>(a1.address) = *Pointer<Quad>(values.address);
        if (!a2)
            return;
        CMapParts_GetPosition(a2, vector);
        int areaCode = CEditGround_GetAreaCode(self, vector->x, vector->y, vector->z);
        if (areaCode < 0)
            return;
        if (areaCode >= 4)
            return;
        int areas = self->areas[areaCode].address;
        if (!areas)
            return;
        CEditArea_GetPos(areas, intVector, vector->x, vector->y, vector->z);
        int width = CMapParts_GetWidth(a2);
        int height = CMapParts_GetHeight(a2);
        int i = a3 + CMapParts_GetRotY(a2);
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
            a1->w = a4;
            a1->h = height;
            if (i == 1)
            {
                a1->x = intVector->x - (width >> 1) - a1->w;
                a1->y = intVector->z - (height >> 1);
                return;
            }
            a1->x = width + (intVector->x - (width >> 1));
            a1->y = intVector->z - (height >> 1);
            return;
        }
        a1->w = width;
        a1->h = a4;
        if (!i)
        {
            a1->x = intVector->x - (width >> 1);
            a1->y = intVector->z - (height >> 1) - a1->h;
            return;
        }
        a1->x = intVector->x - (width >> 1);
        a1->y = height + (intVector->z - (height >> 1));
    }

    // ED_SPRITE::ED_SPRITE(): it calls CTexture::CTexture.
    DC_FUNCTION(0x199f50, "__ct__9ED_SPRITEFv", int, ED_SPRITE_construct, (int self))
    {
        CTexture_construct(self + 56);
        return self;
    }

    // CEditGround::CEditGround(): it calls __construct_array, CEditGround::Initialize.
    DC_FUNCTION(0x1a59f0, "__ct__11CEditGroundFv", int, CEditGround_construct, (Pointer<CEditGround> self))
    {
        game_construct_array(AddressOf(self, parts[0]), 0x19a960, 0, 672, 128);
        game_construct_array(AddressOf(self, waters[0]), 0x1a5ae0, 0, 944, 4);
        game_construct_array(AddressOf(self, moreParts[0]), 0x19a960, 0, 672, 64);
        self->groundModelState = 0;
        self->peoplePoints[0] = nullptr;
        self->groundModel1 = 0;
        self->groundModel0 = 0;
        self->word20748 = 1.0f;
        CEditGround_Initialize(self);
        return self.address;
    }

    // CGroundWater::CGroundWater(): it calls CWater::CWater.
    DC_FUNCTION(0x1a5ae0, "__ct__12CGroundWaterFv", int, CGroundWater_construct, (int self))
    {
        CWater_construct(self + 144);
        return self;
    }
}
