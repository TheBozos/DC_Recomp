// The town editor's parts (Georama): CEditPartsInfo (each part's state, methods at 0x199f90..) and CEditGround's
// placed objects (0x1a1880..), and the sprite table. The info lives in the save data (save_data + 0x6E4 on): its
// requests and completed events (GetRequest, GetCompEvent, SetCompEvent), the next parts, Clear and Initialize.
#include "dc/decomp/ps2float.h"
#include "dc/decomp/functions.h"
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
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        constexpr uint32_t kPartsInfo = 0x64, kPartsInfoSize = 0xe8; // CEditPartsInfo: EDITPARTS_INFO[24] at + 0x64
        constexpr int32_t kParts = 24;
        constexpr uint32_t kObjects = 0x30, kObjectSize = 0x2a0;     // CEditGround: 128 placed objects at + 0x30
        constexpr uint32_t kObjectCount = 128;
        constexpr uint32_t kSprites = 0x1d3dd20, kSpriteSize = 0x88; // 16 sprites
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
        uint32_t n = a0;
        if (*Pointer<uint32_t>(n + 8) && int(*Pointer<uint32_t>(n + 24)) > 0)
            return 1;
        return 0;
    }

    namespace
    {
        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
    }

    // int CEditPartsInfo::CheckComplete(int i): part i's six pieces all done: none with a state >= 0 (+ 0x24) and
    // + 0x2C zero. The original's registers: v0 the part (GetPartsInfo's answer), a1 the piece's index, a0 the piece,
    // v1 what it last read; its loop's head 0x19A050.
    DC_FUNCTION(0x19a020, "CheckComplete__14CEditPartsInfoFi", int, CEditPartsInfo_CheckComplete, (int self, int i))
    {
        int partsInfo = CEditPartsInfo_GetPartsInfo(self, i);
        if (!partsInfo)
            return 0;
        int i2 = 0;
        for (;;)
        {
            if (i2 >= 6)
                return 1;
            loopTurned();
            int n = (i2 << 5) + partsInfo;
            if (int(*Pointer<uint32_t>(n + 36)) >= 0 && !*Pointer<uint32_t>(n + 44))
                return 0;
            i2++;
        }
    }

    // CEditObject *CEditGround::GetPartsObject(int id): the placed object with that id (+ 0xF0) among those in use
    // (+ 0xE8 >= 0), nullptr (v0 cleared whole) if none. v0 walks the objects, a0 counts them, v1 what it last
    // compared; its loop's head 0x1A1890.
    DC_FUNCTION(0x1a1880, "GetPartsObject__11CEditGroundFi", int, CEditGround_GetPartsObject, (int self, int id))
    {
        Pointer<CMapParts> mapParts(self + kObjects);
        int i = 0;
        for (;;)
        {
            if (i >= kObjectCount)
                return 0;
            loopTurned();
            if (int(mapParts->index) >= 0 && mapParts->partsNo == id)
                return mapParts.address;
            i++;
            mapParts = Pointer<CMapParts>(mapParts.address + kObjectSize);
        }
    }

    // CSprite *GetSprite(int i): one of the 16 sprites, nullptr (v0 cleared whole) out of range.
    DC_FUNCTION(0x18a150, "GetSprite__Fi", int, GetSprite, (int i))
    {
        if (i < 0)
            return 0;
        if (i >= kSpriteCount)
            return 0;
        return i * kSpriteSize + kSprites;
    }

    namespace
    {
        float fword(const Call &call, uint32_t a) { return ps2::value(*Ptr<uint32_t>{call.ram, a}); }
        float wordInt(const Call &call, uint32_t a) { return ps2::fromInt(static_cast<int32_t>(*Ptr<uint32_t>{call.ram, a})); }
        float fdiv(const Call &call, float a, float b)
        {
            if (bozo::ps2f::isZero(ps2::bits(b)))
                call.ctx->fcr31 |= bozo::ps2f::kFlagDivZeroSeen;
            return ps2::div(a, b);
        }
    }

    // CEditArea: a grid over the town, origin (+ 0x10, + 0x14, + 0x18), cell sizes (+ 0x20 across x and z, + 0x24 up),
    // cells (+ 0x08 across, + 0x0C deep), each cell's code at + 0x38 + 0x1C0 i + 0x1C j.

    // int CEditArea::CheckArea(float x, float y, float z): (x, z) inside the grid, edges included. 1, or v0 cleared
    // whole; f0-f3 and FCR31.C as the original's compares leave them.
    DC_FUNCTION(0x16f090, "CheckArea__9CEditAreaFfff", int, CEditArea_CheckArea, (int self, Float x, Float y, Float z))
    {
        uint32_t n = self;
        uint32_t n2 = *Pointer<uint32_t>(n + 16);
        uint32_t n3 = *Pointer<uint32_t>(n + 24);
        uint32_t n4 = *Pointer<uint32_t>(n + 32);
        if (x < Float::raw(n2))
            return 0;
        if (z < Float::raw(n3))
            return 0;
        if (x > Float::raw(n2) + Float::raw(n4) * Float(int(*Pointer<uint32_t>(n + 8))))
            return 0;
        if (z <= Float::raw(n3) + Float::raw(n4) * Float(int(*Pointer<uint32_t>(n + 12))))
            return 1;
        return 0;
    }

    // int CEditArea::GetCode(int i, int j): the cell's code, -1 outside the grid. v1 the row (this + 0x1C0 i) when
    // both are inside.
    DC_FUNCTION(0x16dbd0, "GetCode__9CEditAreaFii", int, CEditArea_GetCode, (int self, int i, int j))
    {
        uint32_t n = self;
        bool c;
        if (i < 0)
            c = false;
        else
            c = i < int(*Pointer<uint32_t>(n + 8));
        if (!c)
            return -1;
        bool c2;
        if (j < 0)
            c2 = false;
        else
            c2 = j < int(*Pointer<uint32_t>(n + 12));
        if (c2)
            return *Pointer<uint32_t>(n + i * 448 + j * 28 + 56);
        return -1;
    }

    // void CEditArea::GetPos(CVector3<int> *cell, float x, float y, float z): the cell holding a point: (x - left +
    // half) / size, (y - bottom) / height, (z - near + half) / size, each through __fixsfsi (guest code; the half at
    // gp - 0x7F80). s1 this, s0 cell; f21 f20 y and z on the way.
    DC_ROUTINE(0x16d880, "GetPos__9CEditAreaFP11CVector3<i>fff", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x16d8d4: goto x;
        case 0x16d8e8: goto y;
        case 0x16d8fc: goto z;
        default: break;
        }
        call.open(0x40, saves);
        *Ptr<uint32_t>{call.ram, call.sp() + 4} = call.ctx->fu[21];
        *Ptr<uint32_t>{call.ram, call.sp()} = call.ctx->fu[20];
        r[17] = r[4], r[16] = r[5];
        {
            const uint32_t self = r[4].uw[0];
            float fx = ps2::sub(call.farg(0), fword(call, self + 0x10));
            call.leaveF(21, ps2::sub(call.farg(1), fword(call, self + 0x14)));
            float fz = ps2::sub(call.farg(2), fword(call, self + 0x18));
            const float half = fword(call, call.gpRelative(-0x7f80));
            fx = ps2::add(fx, half), fz = ps2::add(fz, half);
            call.leaveF(20, fz);
            const float size = fword(call, self + 0x20);
            call.leaveF(0, size);
            call.leaveF(12, fdiv(call, fx, size));
        }
        if (call.callGuest(8, 0x1110b0, 0x16d8d4))
            return;
    x:
        *Ptr<uint32_t>{call.ram, r[16].uw[0]} = r[2].uw[0];
        call.leaveF(0, fword(call, r[17].uw[0] + 0x24));
        call.leaveF(12, fdiv(call, ps2::value(call.ctx->fu[21]), ps2::value(call.ctx->fu[0])));
        if (call.callGuest(8, 0x1110b0, 0x16d8e8))
            return;
    y:
        *Ptr<uint32_t>{call.ram, r[16].uw[0] + 4} = r[2].uw[0];
        call.leaveF(0, fword(call, r[17].uw[0] + 0x20));
        call.leaveF(12, fdiv(call, ps2::value(call.ctx->fu[20]), ps2::value(call.ctx->fu[0])));
        if (call.callGuest(8, 0x1110b0, 0x16d8fc))
            return;
    z:
        *Ptr<uint32_t>{call.ram, r[16].uw[0] + 8} = r[2].uw[0];
        call.ctx->fu[21] = *Ptr<uint32_t>{call.ram, call.sp() + 4};
        call.ctx->fu[20] = *Ptr<uint32_t>{call.ram, call.sp()};
        call.close(0x40, saves);
    }
    DC_RESUMES(0x16d880, 0x16d8d4, 0x16d8e8, 0x16d8fc);

    // void CEditArea::GetPos(CVector3<float> *p, int i, int j, int k): a cell's corner (origin + cell * size). f0 the
    // last sum, f1 its product.
    DC_ROUTINE(0x16d920, "GetPos__9CEditAreaFP11CVector3<f>iii", leaf, none)
    {
        const uint32_t self = call.arg(0), out = call.arg(1);
        const uint32_t size[3] = {0x20, 0x24, 0x20};
        for (int a = 0; a < 3; ++a)
        {
            const float product =
                ps2::mul(ps2::fromInt(static_cast<int32_t>(call.arg(2 + a))), fword(call, self + size[a]));
            const float sum = ps2::add(fword(call, self + 0x10 + 4 * a), product);
            call.leaveF(1, product), call.leaveF(0, sum);
            *Ptr<uint32_t>{call.ram, out + 4 * a} = ps2::bits(sum);
        }
    }

    // int CEditGround::GetAreaCode(float x, float y, float z): the first of its 4 areas (+ 0x04 + 4 i, up to the first
    // empty) holding the point (CheckArea), -1 if none. s1 this, s0 the area's index; f22 f21 f20 the point; the
    // loop's head 0x1A16E8.
    DC_FUNCTION(0x1a16b0, "GetAreaCode__11CEditGroundFfff", int, CEditGround_GetAreaCode, (int self, Float x, Float y, Float z))
    {
        int i, n, n2;
        for (i = 0; turn(i < 4); i++)
        {
            n = *Pointer<uint32_t>(i * 4 + self + 4);
            if (!n)
                break;
            if (CEditArea_CheckArea(n, x, y, z))
                goto L1;
        }
        n2 = -1;
        goto L2;
    L1:
        n2 = i;
    L2:
        return n2;
    }

    // int run_event_check(): whether an event keeps the town editor busy: one of four flags (0x2A2878, 0x2A2888,
    // 0x2A2898, edEventFlag4), the system message (EdSystemMesCheck), the items-over warning (EdCheckItemOver). 1, or
    // v0 cleared whole.
    DC_ROUTINE(0x177ec0, "run_event_check__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x177f00: goto message;
        case 0x177f10: goto items;
        default: break;
        }
        call.open(0x10, {{31, 0}});
        for (int32_t flag : {world().gotoDungeon, world().gotoMenu})
        {
            r[2].ud[0] = sx(static_cast<uint32_t>(flag));
            if (r[2].ud[0] != 0)
                goto yes;
        }
        r[2].ud[0] = sx(static_cast<uint32_t>(world().edFadeEventPending));
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = sx(static_cast<uint32_t>(world().edEventFlag4));
            if (r[2].ud[0] == 0)
            {
                if (call.callGuest(8, 0x173640, 0x177f00))
                    return;
            message:
                if (r[2].ud[0] == 0)
                {
                    if (call.callGuest(8, 0x173210, 0x177f10))
                        return;
                items:
                    if (r[2].ud[0] == 0)
                    {
                        r[2] = {};
                        goto done;
                    }
                }
            }
        }
    yes:
        r[2].ud[0] = 1;
    done:
        call.close(0x10, {{31, 0}});
    }
    DC_RESUMES(0x177ec0, 0x177f00, 0x177f10);

    // int FadeOutToEvent(int event, int priority): with the editor's events on (gp - 0x78D0), and no fade to an event
    // pending (edFadeEventPending) or one of a lower priority (edFadePriority below this one): the event and its
    // priority kept, the fade to black started (0x189790: colour 0, 0, 0 over 60 frames); 1. Otherwise 0.
    DC_FUNCTION(0x177b70, "FadeOutToEvent__Fii", void, FadeOutToEvent, (int event, int priority))
    {
        World &w = world();
        if (!*Pointer<uint32_t>(0x2a1f20) || (w.edFadeEventPending && w.edFadePriority >= priority))
            return;
        w.edFadeEventPending = event;
        w.edFadePriority = priority;
        EdFadeOut(60, 0.0f, 0.0f, 0.0f);
    }


    // void CEditPartsInfo::Clear(): the info cleared.
    DC_FUNCTION(0x19a280, "Clear__14CEditPartsInfoFv", void, CEditPartsInfo_Clear, (int self))
    {
        int i = 0;
        for (;;)
        {
            if (i >= 24)
                return;
            loopTurned();
            Member(EditPartRecord, placedCount, uint32_t(i * 232 + self + 112)) = 0;
            i++;
        }
    }

    // void CEditPartsInfo::Initialize(int, EPARTS_INFO_HEADER *): the info set up from its header.
    DC_FUNCTION(0x19a740, "Initialize__14CEditPartsInfoFiP18EPARTS_INFO_HEADER", void, CEditPartsInfo_Initialize2, (int self, int a1, Pointer<EditPartsInfoHeader> a2))
    {
        int n = a1 * 232;
        int n2 = n + self;
        Pointer<EditPartRecord>(n2 + 100)->partNo = a1;
        Member(EditPartRecord, inUse, uint32_t(n2 + 108)) = 0;
        Member(EditPartRecord, flags, uint32_t(n2 + 104)) = 0;
        Member(EditPartRecord, placedCount, uint32_t(n2 + 112)) = 0;
        for (int i = 0; turn(i < 6); i++)
        {
        }
        int n3 = n + self;
        Member(EditPartRecord, width, uint32_t(n3 + 128)) = a2->width;
        Member(EditPartRecord, depth, uint32_t(n3 + 132)) = a2->depth;
        Member(EditPartRecord, header, uint32_t(n3 + 328)) = a2.address;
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
        int i2 = a1 + 1;
        for (;;)
        {
            if (i2 >= 24)
                return i;
            loopTurned();
            int partsInfo = CEditPartsInfo_GetPartsInfo(self, i2);
            if (!partsInfo)
                return i;
            if (CheckPartsInfo(partsInfo))
                i++;
            i2++;
        }
    }

    // void CEditPartsInfo::Initialize(int): a village's info set up from its Atla parts data.
    DC_FUNCTION(0x19a570, "Initialize__14CEditPartsInfoFi", void, CEditPartsInfo_Initialize, (Pointer<EditPartsInfo> self, int a1))
    {
        Frame<0x100> frame;
        memset(frame + 0x40, 0, 188);
        for (int i = 0; turn(i < 6); i++)
            *Pointer<uint32_t>(i * 28 + (frame + 0) + 88) = -1;
        self->word1624 = 0;
        int i2 = 0;
        Pointer<AtlaPartsData> editAtraPartsData;
        int n3;
        Pointer<AtlaPartsData> atlaPartsData;
        int n4;
        Pointer<EditPartsInfo> editPartsInfo2;
        int n5;
        int i4;
        int n6;
        int n7;
        int names;
        for (;;)
        {
            if (i2 >= 24)
                return;
            loopTurned();
            if (a1 >= 0 && a1 < 6)
                editAtraPartsData = Pointer<AtlaPartsData>(GetEditAtraPartsData(a1, i2));
            else
                editAtraPartsData = Pointer<AtlaPartsData>(frame + 0x40);
            int n = i2 * 232;
            int n2 = n + self.address;
            Pointer<EditPartRecord>(n2 + 100)->partNo = i2;
            Member(EditPartRecord, inUse, uint32_t(n2 + 108)) = 0;
            Member(EditPartRecord, flags, uint32_t(n2 + 104)) = 0;
            Member(EditPartRecord, totalCount, uint32_t(n2 + 124)) = editAtraPartsData->count;
            Member(EditPartRecord, placedCount, uint32_t(n2 + 112)) = 0;
            Member(EditPartRecord, icon, uint32_t(n2 + 116)) = editAtraPartsData->icon;
            Member(EditPartRecord, atla14, uint32_t(n2 + 120)) = editAtraPartsData->value10;
            for (int i3 = 0; turn(i3 < 6); i3++)
            {
                n3 = i3 * 28;
                atlaPartsData = Pointer<AtlaPartsData>(n3 + editAtraPartsData.address);
                n4 = i3 << 5;
                editPartsInfo2 = Pointer<EditPartsInfo>(n4 + (n + self.address));
                editPartsInfo2->records[0].pieces[0].tipId = atlaPartsData->pieces[0].tipId;
                editPartsInfo2->records[0].pieces[0].word04 = atlaPartsData->pieces[0].word04;
                editPartsInfo2->records[0].pieces[0].got = 0;
                n5 = editPartsInfo2.address + 148;
                Pointer<EditPartPiece>(editPartsInfo2.address)->names[34] = 0;
                for (i4 = 0; turn(i4 < 4); i4++)
                {
                    n6 = i4 << 2;
                    n7 = n5 + n6;
                    Element(EditPartPiece, names, uint32_t(n7)) = 0;
                    names = Pointer<AtlaPartsData>(n6 + n3 + editAtraPartsData.address)->pieces[0].names[0];
                    if (names && *Pointer<uint8_t>(names))
                        Element(EditPartPiece, names, uint32_t(n7)) = names;
                }
                Pointer<EditPartsInfo>(n4 + n + self.address)->records[0].pieces[0].person = Pointer<AtlaPartsData>(n3 + editAtraPartsData.address)->pieces[0].person;
            }
            i2++;
        }
    }

    // void CEditPartsInfo::Load(int, CSaveData *, int): a village's info loaded from the save data.
    DC_FUNCTION(0x19a3f0, "Load__14CEditPartsInfoFiP9CSaveDatai", void, CEditPartsInfo_Load, (Pointer<EditPartsInfo> self, int a1, int a2, int a3))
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
            self->goalCount = grdData->goalCount;
        int i = 0;
        for (;;)
        {
            if (i >= 24)
                return;
            loopTurned();
            Pointer<SavePartInfo> editPartsInfo2(CSaveData_GetEditPartsInfo(a2, a1, i));
            if (editPartsInfo2)
            {
                int n = i * 232;
                int n2 = n + self.address;
                Member(EditPartRecord, inUse, uint32_t(n2 + 108)) = int16_t(editPartsInfo2->inUse);
                Member(EditPartRecord, flags, uint32_t(n2 + 104)) = editPartsInfo2->flags;
                if (a3)
                {
                    Member(EditPartRecord, placedCount, uint32_t(n2 + 112)) = int16_t(editPartsInfo2->placedCount);
                    int n3 = i << 2;
                    Pointer<EditPartsInfo>(n3 + self.address)->requests[0] = Pointer<SaveGround>(n3 + grdData.address)->requests[0];
                }
                int totalCount = int16_t(editPartsInfo2->totalCount);
                if (totalCount > 0)
                    Member(EditPartRecord, totalCount, uint32_t(n + self.address + 124)) = totalCount;
                for (int i2 = 0; turn(i2 < 6); i2++)
                    Member(EditPartPiece, got, uint32_t((i2 << 5) + (n + self.address) + 144)) = int16_t(editPartsInfo2->piecesGot[i2]);
            }
            i++;
        }
    }

    // void CEditPartsInfo::Save(int, CSaveData *): a village's info saved to the save data.
    DC_FUNCTION(0x19a2c0, "Save__14CEditPartsInfoFiP9CSaveData", void, CEditPartsInfo_Save, (Pointer<EditPartsInfo> self, int a1, int a2))
    {
        Pointer<SaveGround> grdData(CSaveData_GetGrdData(a2, a1));
        if (!grdData)
            return;
        grdData->goalCount = self->goalCount;
        int i = 0;
        for (;;)
        {
            if (i >= 24)
                return;
            loopTurned();
            int n = i << 2;
            Pointer<SaveGround>(n + grdData.address)->requests[0] = Pointer<EditPartsInfo>(n + self.address)->requests[0];
            Pointer<SavePartInfo> editPartsInfo2(CSaveData_GetEditPartsInfo(a2, a1, i));
            if (editPartsInfo2)
            {
                int n2 = i * 232;
                int n3 = n2 + self.address;
                editPartsInfo2->inUse = Member(EditPartRecord, inUse, uint32_t(n3 + 108));
                editPartsInfo2->flags = Member(EditPartRecord, flags, uint32_t(n3 + 104));
                editPartsInfo2->placedCount = Member(EditPartRecord, placedCount, uint32_t(n3 + 112));
                editPartsInfo2->totalCount = Member(EditPartRecord, totalCount, uint32_t(n3 + 124));
                for (int i2 = 0; turn(i2 < 6); i2++)
                    editPartsInfo2->piecesGot[i2] = *Pointer<uint16_t>((i2 << 5) + (n2 + self.address) + 144);
            }
            i++;
        }
    }

    namespace
    {
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
    }

    // void CEditGround::NornRequest(CMapParts *(*)[64]): the parts' requests checked against their places (an int
    // flag).
    DC_FUNCTION(0x1a69c0, "NornRequest__11CEditGroundFPA64_P9CMapParts", void, CEditGround_NornRequest, (Pointer<CEditGround> self, Pointer<MapPartsRow> a1, int a2))
    {
        Frame<0x4a0> frame;
        Pointer<EditPartsInfo>(self->partsInfo)->goalCount = 8;
        if (!self->areas[0])
            return;
        int parts = a1->parts[0];
        if (parts && CMapParts_GetRotY(parts) == 1)
            Pointer<EditPartsInfo>(self->partsInfo)->requests[0] = 1;
        if (a1->parts[64])
        {
            Pointer<IntRect>(frame + 0x480)->x = Float(Float::raw(0xa)).bits;
            Member(IntRect, y, frame + 0x484) = 0;
            Member(IntRect, w, frame + 0x488) = Float(Float::raw(0x4)).bits;
            Member(IntRect, h, frame + 0x48c) = Float(Float::raw(0x5)).bits;
            if (CEditGround_CheckPartsRect(self, 1, 0, frame + 0x480))
                Pointer<EditPartsInfo>(self->partsInfo)->requests[1] = 1;
        }
        if (a1->parts[128])
        {
            Pointer<IntRect>(frame + 0x490)->x = Float(Float::raw(0x2)).bits;
            Member(IntRect, y, frame + 0x494) = Float(Float::raw(0x8)).bits;
            Member(IntRect, w, frame + 0x498) = Float(Float::raw(0x9)).bits;
            Member(IntRect, h, frame + 0x49c) = Float(Float::raw(0x4)).bits;
            if (!CEditGround_CheckPartsRect(self, 2, 0, frame + 0x490))
                Pointer<EditPartsInfo>(self->partsInfo)->requests[2] = 1;
        }
        if (a1->parts[192])
        {
            Member(IntRect, h, frame + 0x3c) = 0;
            Member(IntRect, w, frame + 0x38) = 0;
            Member(IntRect, y, frame + 0x34) = 0;
            Pointer<IntRect>(frame + 0x30)->x = 0;
            CEditGround_GetRectParts(self, frame + 0x30, a1->parts[768], 2);
            if (CEditGround_CheckPartsRect(self, 3, 0, frame + 0x30))
                Pointer<EditPartsInfo>(self->partsInfo)->requests[3] = 1;
        }
        if (a1->parts[256])
        {
            Member(IntRect, h, frame + 0x4c) = 0;
            Member(IntRect, w, frame + 0x48) = 0;
            Member(IntRect, y, frame + 0x44) = 0;
            Pointer<IntRect>(frame + 0x40)->x = 0;
            CEditGround_GetRectParts(self, frame + 0x40, a1->parts[384], 4);
            if (CEditGround_CheckPartsRect(self, 4, 0, frame + 0x40))
                Pointer<EditPartsInfo>(self->partsInfo)->requests[4] = 1;
        }
        if (a1->parts[320])
        {
            Member(IntRect, h, frame + 0x5c) = 0;
            Member(IntRect, w, frame + 0x58) = 0;
            Member(IntRect, y, frame + 0x54) = 0;
            Pointer<IntRect>(frame + 0x50)->x = 0;
            CEditGround_GetRectDirParts(self, frame + 0x50, a1->parts[512], 2, 4);
            if (CEditGround_CheckPartsRect(self, 5, 0, frame + 0x50) && CSaveData_GetGameIntFlag(world().saveDataPtr, 0) >= 100)
                Pointer<EditPartsInfo>(self->partsInfo)->requests[5] = 1;
        }
        if (a1->parts[384])
        {
            Member(IntRect, h, frame + 0x6c) = 0;
            Member(IntRect, w, frame + 0x68) = 0;
            Member(IntRect, y, frame + 0x64) = 0;
            Pointer<IntRect>(frame + 0x60)->x = 0;
            CEditGround_GetRectParts(self, frame + 0x60, a1->parts[64], 4);
            if (!CEditGround_CheckPartsRect(self, 6, 0, frame + 0x60))
                Pointer<EditPartsInfo>(self->partsInfo)->requests[6] = 1;
        }
        if (!a1->parts[448])
            return;
        Member(IntRect, h, frame + 0x47c) = 0;
        Member(IntRect, w, frame + 0x478) = 0;
        Member(IntRect, y, frame + 0x474) = 0;
        Pointer<IntRect>(frame + 0x470)->x = 0;
        CEditGround_GetRectParts(self, frame + 0x470, a1->parts[448], 4);
        int partsRect = CEditArea_GetPartsRect(self->areas[0], frame + 0x470, frame + 0x70, 256);
        int i = 0;
        int i2 = 0;
        for (;;)
        {
            if (i2 >= partsRect)
                return;
            loopTurned();
            int parts2 = Pointer<NornRequestFrame>(frame + 0)->parts[i2];
            int n = parts2 * 7;
            if (int(Member(CMapParts, partsNo, uint32_t(n * 96 + self.address + 288))) < 7)
                i++;
            if (i >= 2)
            {
                Pointer<EditPartsInfo>(self->partsInfo)->requests[7] = 1;
                return;
            }
            i2++;
        }
    }

    // int LoadPTS(CMapParts *, unsigned *, ...): a map's parts loaded: their objects, frames, effects, timers and event
    // points; the map flags.
    DC_ROUTINE(0x1828b0,
               "LoadPTS__FP9CMapPartsPUiP14MAP_PARTS_INFOP13OBJ_ANIME_SEQP16EDIT_EFFECT_INFO"
               "P17EDIT_OBJECT_TIMERP14ED_EVENT_POINTP9CMapParts",
               calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
                                                                    {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x182920: goto L182920;
        case 0x182938: goto L182938;
        case 0x182950: goto L182950;
        case 0x1829a4: goto L1829a4;
        case 0x1829e8: goto L1829e8;
        case 0x182a00: goto L182a00;
        case 0x182b28: goto L182b28;
        case 0x182b34: goto L182b34;
        case 0x182b5c: goto L182b5c;
        case 0x182b94: goto L182b94;
        case 0x182bd4: goto L182bd4;
        case 0x182bec: goto L182bec;
        case 0x182c20: goto L182c20;
        case 0x182c2c: goto L182c2c;
        case 0x182c48: goto L182c48;
        case 0x182c68: goto L182c68;
        case 0x182c94: goto L182c94;
        case 0x182cac: goto L182cac;
        case 0x182cd0: goto L182cd0;
        case 0x182cf0: goto L182cf0;
        case 0x182d04: goto L182d04;
        case 0x182d40: goto L182d40;
        case 0x182d10: goto L182d10;
        case 0x182d70: goto L182d70;
        case 0x182dbc: goto L182dbc;
        case 0x182ddc: goto L182ddc;
        case 0x182e00: goto L182e00;
        case 0x182e18: goto L182e18;
        case 0x182e58: goto L182e58;
        case 0x182ee8: goto L182ee8;
        case 0x182ef4: goto L182ef4;
        case 0x182f04: goto L182f04;
        case 0x182da0: goto L182da0;
        case 0x182fac: goto L182fac;
        case 0x182fcc: goto L182fcc;
        default: break;
        }
        call.open(0x160, saves);
        r[21] = r[4];
        r[20] = r[6];
        r[23] = r[7];
        DC_MEMBER(ArgSpills, r8, call.ram, call.sp() + 0xac) = r[8].uw[0];
        DC_MEMBER(ArgSpills, r9, call.ram, call.sp() + 0xa8) = r[9].uw[0];
        r[30] = r[10];
        r[22] = r[11];
        r[17] = r[5];
        r[2].ud[0] = sx(word(call, r[5].uw[0] + 0x4));
        r[16].ud[0] = sx(r[5].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(DC_FIELD(PtsInfo, size, call.ram, r[16].uw[0]));
        r[5].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 4) + 0x1);
        r[2].ud[0] = 0x1d30000;
        r[4].ud[0] = 0x1d331b0;
        if (call.callGuest(8, 0x1278a0, 0x182920)) // CDataAlloc2_1_::Alloc
            return;
    L182920:
        r[19] = r[2];
        r[6].ud[0] = sx(DC_FIELD(PtsInfo, size, call.ram, r[16].uw[0]));
        r[4] = r[19];
        r[5] = r[16];
        if (call.callGuest(8, 0x1033b0, 0x182938)) // memcpy
            return;
    L182938:
        r[2].ud[0] = sx(DC_FIELD(PtsInfo, table3C, call.ram, r[16].uw[0]));
        r[2].ud[0] = sx(r[19].uw[0] + r[2].uw[0]);
        DC_FIELD(PtsInfo, table3C, call.ram, r[19].uw[0]) = r[2].uw[0];
        r[18] = {};
        goto L18297c;
        for (;;)
        {
        L182950:
            r[3].ud[0] = sx(r[18].uw[0] << 2);
            r[2].ud[0] = sx(r[3].uw[0] + r[19].uw[0]);
            r[4].ud[0] = sx(r[2].uw[0] + 0x58);
            r[2].ud[0] = sx(DC_MEMBER(PtsInfo, tables[0], call.ram, r[2].uw[0] + 0x58));
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = sx(word(call, (r[3].uw[0] + r[16].uw[0]) + 0x58));
                r[2].ud[0] = sx(r[19].uw[0] + r[2].uw[0]);
                DC_MEMBER(PtsInfo, tables[0], call.ram, r[4].uw[0]) = r[2].uw[0];
            }
            r[18].ud[0] = sx(r[18].uw[0] + 0x1);
        L18297c:
            r[2].ud[0] = sd(r[18].ud[0]) < 6 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x182950))
                return;
        }
        r[2].ud[0] = sx(DC_FIELD(PtsInfo, functions, call.ram, r[16].uw[0]));
        r[2].ud[0] = sx(r[19].uw[0] + r[2].uw[0]);
        DC_FIELD(PtsInfo, functions, call.ram, r[19].uw[0]) = r[2].uw[0];
        r[3].ud[0] = sx(DC_FIELD(PtsInfo, functions, call.ram, r[19].uw[0]));
        r[18] = {};
        goto L1829ac;
        for (;;)
        {
        L1829a4:
            r[3].ud[0] = sx(r[3].uw[0] + 0xc0);
            r[18].ud[0] = sx(r[18].uw[0] + 0x1);
        L1829ac:
            r[4].ud[0] = sx(DC_FIELD(PtsInfo, functionCount, call.ram, r[19].uw[0]));
            r[2].ud[0] = sd(r[18].ud[0]) < sd(r[4].ud[0]) ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1829a4))
                return;
        }
        DC_FIELD(CMapParts, word10C, call.ram, r[21].uw[0]) = r[4].uw[0];
        r[2].ud[0] = sx(DC_FIELD(PtsInfo, functions, call.ram, r[19].uw[0]));
        DC_FIELD(CMapParts, word110, call.ram, r[21].uw[0]) = r[2].uw[0];
        if (r[22].ud[0] != 0)
        {
            r[4] = r[21];
            r[5] = r[22];
            r[2].ud[0] = 0x1d40000;
            r[6].ud[0] = 0x1d3a050;
            if (call.callGuest(8, 0x1837a0, 0x1829e8)) // CopyCMapParts
                return;
        L1829e8:
        }
        else
        {
            r[2].ud[0] = 0x270000;
            r[5].ud[0] = 0x2698f0;
            r[4].ud[0] = sx(call.sp() + 0xb0);
            r[3].ud[0] = 2;
            for (;;)
            {
            L182a00:
                lq(call.ram, r[5].uw[0], &r[2]);
                r[5].ud[0] = sx(r[5].uw[0] + 0x10);
                r[3].ud[0] = sx(r[3].uw[0] - 0x1);
                sq(call.ram, r[4].uw[0], &r[2]);
                r[4].ud[0] = sx(r[4].uw[0] + 0x10);
                if (sd(r[3].ud[0]) <= 0)
                    break;
                if (call.checkpoint(32, 0x182a00))
                    return;
            }
            f[2] = word(call, r[5].uw[0]);
            word(call, r[4].uw[0]) = f[2];
            r[2].ud[0] = sx(DC_FIELD(PtsPart, lodSizes[0], call.ram, r[17].uw[0]));
            if (sd(r[2].ud[0]) > 0)
            {
                r[2].ud[0] = sx(DC_FIELD(PtsPart, lodOffsets[0], call.ram, r[17].uw[0]));
                r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
                DC_MEMBER(LoadPTSPartsFrame, lods[0], call.ram, call.sp() + 0xb0) = r[2].uw[0];
            }
            else
            {
                r[2] = r[19];
                goto L182fd0;
            }
            r[2].ud[0] = sx(DC_FIELD(PtsPart, lodSizes[1], call.ram, r[17].uw[0]));
            if (sd(r[2].ud[0]) > 0)
            {
                r[2].ud[0] = sx(DC_FIELD(PtsPart, lodOffsets[1], call.ram, r[17].uw[0]));
                r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
                DC_MEMBER(LoadPTSPartsFrame, lods[1], call.ram, call.sp() + 0xb4) = r[2].uw[0];
            }
            r[2].ud[0] = sx(DC_FIELD(PtsPart, lodSizes[2], call.ram, r[17].uw[0]));
            if (sd(r[2].ud[0]) > 0)
            {
                r[2].ud[0] = sx(DC_FIELD(PtsPart, lodOffsets[2], call.ram, r[17].uw[0]));
                r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
                DC_MEMBER(LoadPTSPartsFrame, lods[2], call.ram, call.sp() + 0xb8) = r[2].uw[0];
            }
            r[2].ud[0] = sx(DC_FIELD(PtsPart, lodSizes[3], call.ram, r[17].uw[0]));
            if (sd(r[2].ud[0]) > 0)
            {
                r[2].ud[0] = sx(DC_FIELD(PtsPart, lodOffsets[3], call.ram, r[17].uw[0]));
                r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
                DC_MEMBER(LoadPTSPartsFrame, lods[3], call.ram, call.sp() + 0xbc) = r[2].uw[0];
            }
            r[2].ud[0] = sx(DC_FIELD(PtsPart, extraASize, call.ram, r[17].uw[0]));
            if (sd(r[2].ud[0]) > 0)
            {
                r[2].ud[0] = sx(DC_FIELD(PtsPart, extraAOffset, call.ram, r[17].uw[0]));
                r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
                DC_MEMBER(LoadPTSPartsFrame, extraA, call.ram, call.sp() + 0xc0) = r[2].uw[0];
            }
            r[2].ud[0] = sx(DC_FIELD(PtsPart, collisionSize, call.ram, r[17].uw[0]));
            if (sd(r[2].ud[0]) > 0)
            {
                r[2].ud[0] = sx(DC_FIELD(PtsPart, collisionOffset, call.ram, r[17].uw[0]));
                r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
                DC_MEMBER(LoadPTSPartsFrame, collision, call.ram, call.sp() + 0xc4) = r[2].uw[0];
            }
            r[2].ud[0] = sx(DC_FIELD(PtsPart, extraBSize, call.ram, r[17].uw[0]));
            if (sd(r[2].ud[0]) > 0)
            {
                r[2].ud[0] = sx(DC_FIELD(PtsPart, extraBOffset, call.ram, r[17].uw[0]));
                r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
                DC_MEMBER(LoadPTSPartsFrame, extraB, call.ram, call.sp() + 0xc8) = r[2].uw[0];
            }
            r[2].ud[0] = sx(DC_FIELD(PtsPart, subSize, call.ram, r[17].uw[0]));
            if (sd(r[2].ud[0]) > 0)
            {
                r[2].ud[0] = sx(DC_FIELD(PtsPart, subOffset, call.ram, r[17].uw[0]));
                r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
                DC_MEMBER(LoadPTSPartsFrame, sub, call.ram, call.sp() + 0xcc) = r[2].uw[0];
            }
            r[2].ud[0] = sx(DC_FIELD(PtsPart, collision2Size, call.ram, r[17].uw[0]));
            if (sd(r[2].ud[0]) > 0)
            {
                r[2].ud[0] = sx(DC_FIELD(PtsPart, collision2Offset, call.ram, r[17].uw[0]));
                r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
                DC_MEMBER(LoadPTSPartsFrame, collision2, call.ram, call.sp() + 0xd0) = r[2].uw[0];
            }
            r[5].ud[0] = sx(call.sp() + 0xb0);
            r[4] = r[21];
            r[2].ud[0] = 0x1d40000;
            r[6].ud[0] = 0x1d3a050;
            if (call.callGuest(8, 0x19b790, 0x182b28)) // LoadMapObject
                return;
        }
    L182b28:
        r[3] = {};
        goto L182b44;
        for (;;)
        {
        L182b34:
            r[2].ud[0] = sx((r[3].uw[0] << 2) + call.sp());
            DC_ELEMENT(LoadPTSPartsFrame, frames, call.ram, r[2].uw[0] + 0xe0) = 0;
            r[3].ud[0] = sx(r[3].uw[0] + 0x1);
        L182b44:
            r[2].ud[0] = sd(r[3].ud[0]) < 9 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x182b34))
                return;
        }
        r[3] = {};
        goto L182b74;
        for (;;)
        {
        L182b5c:
            r[5].ud[0] = sx(r[3].uw[0] << 2);
            r[4].ud[0] = sx(DC_ELEMENT(CMapParts, frames, call.ram, (r[5].uw[0] + r[21].uw[0]) + 0xb0));
            r[2].ud[0] = sx(r[5].uw[0] + call.sp());
            DC_ELEMENT(LoadPTSPartsFrame, frames, call.ram, r[2].uw[0] + 0xe0) = r[4].uw[0];
            r[3].ud[0] = sx(r[3].uw[0] + 0x1);
        L182b74:
            r[2].ud[0] = sd(r[3].ud[0]) < 4 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x182b5c))
                return;
        }
        r[2].ud[0] = sx(DC_FIELD(CMapParts, extraModelA, call.ram, r[21].uw[0]));
        DC_MEMBER(LoadPTSPartsFrame, extraModelA, call.ram, call.sp() + 0xf0) = r[2].uw[0];
        r[4] = r[21];
        if (call.callGuest(8, 0x1574f0, 0x182b94)) // CMapObject::GetCollisionFrame
            return;
    L182b94:
        DC_MEMBER(LoadPTSPartsFrame, collisionFrame, call.ram, call.sp() + 0xf4) = r[2].uw[0];
        r[2].ud[0] = sx(DC_FIELD(CMapParts, extraModelB, call.ram, r[21].uw[0]));
        DC_MEMBER(LoadPTSPartsFrame, extraModelB, call.ram, call.sp() + 0xf8) = r[2].uw[0];
        r[2].ud[0] = sx(DC_FIELD(CMapParts, subFrame, call.ram, r[21].uw[0]));
        DC_MEMBER(LoadPTSPartsFrame, subFrame, call.ram, call.sp() + 0xfc) = r[2].uw[0];
        r[4].ud[0] = sx(DC_FIELD(CMapParts, collisionFrame2, call.ram, r[21].uw[0]));
        if (r[4].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            f[12] = DC_FIELD(CMapParts, positionX, call.ram, r[21].uw[0]);
            f[13] = DC_FIELD(CMapParts, positionY, call.ram, r[21].uw[0]);
            f[14] = DC_FIELD(CMapParts, positionZ, call.ram, r[21].uw[0]);
            if (call.callGuest(8, 0x127e80, 0x182bd4)) // CFrame::SetPosition
                return;
        L182bd4:
            r[4].ud[0] = sx(DC_FIELD(CMapParts, collisionFrame2, call.ram, r[21].uw[0]));
            f[12] = DC_FIELD(CMapParts, rotationX, call.ram, r[21].uw[0]);
            f[13] = DC_FIELD(CMapParts, rotationY, call.ram, r[21].uw[0]);
            f[14] = DC_FIELD(CMapParts, rotationZ, call.ram, r[21].uw[0]);
            if (call.callGuest(8, 0x128dc0, 0x182bec)) // CFrame::SetRotation
                return;
        L182bec:
            r[2].ud[0] = sx(DC_FIELD(CMapParts, collisionFrame2, call.ram, r[21].uw[0]));
        }
        DC_MEMBER(LoadPTSPartsFrame, collisionFrame2, call.ram, call.sp() + 0x100) = r[2].uw[0];
        r[4].ud[0] = sx(DC_MEMBER(LoadPTSPartsFrame, frames[0], call.ram, call.sp() + 0xe0));
        if (r[4].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[5].ud[0] = sx(call.sp() + 0x110);
            r[6].ud[0] = 1;
            if (call.callGuest(8, 0x128790, 0x182c20)) // C::GetBoundBox
                return;
        L182c20:
            r[4] = r[21];
            if (call.callGuest(8, 0x1574f0, 0x182c2c)) // CMapObject::GetCollisionFrame
                return;
        L182c2c:
            if (r[2].ud[0] != 0)
            {
                r[4] = r[2];
                r[5].ud[0] = sx(call.sp() + 0x130);
                r[6].ud[0] = 1;
                if (call.callGuest(8, 0x128790, 0x182c48)) // C::GetBoundBox
                    return;
            L182c48:
                r[5].ud[0] = sx(call.sp() + 0x120);
                r[4].ud[0] = sx(call.sp() + 0x110);
                r[6] = r[4];
                r[7] = r[5];
                r[8].ud[0] = sx(call.sp() + 0x130);
                r[9].ud[0] = sx(call.sp() + 0x140);
                if (call.callGuest(8, 0x1230c0, 0x182c68)) // VectorMaxMin
                    return;
            }
        L182c68:
            r[4].ud[0] = sx(DC_FIELD(CMapParts, collisionFrame2, call.ram, r[21].uw[0]));
            if (r[4].ud[0] == 0)
            {
                r[2] = {};
            }
            else
            {
                f[12] = DC_FIELD(CMapParts, positionX, call.ram, r[21].uw[0]);
                f[13] = DC_FIELD(CMapParts, positionY, call.ram, r[21].uw[0]);
                f[14] = DC_FIELD(CMapParts, positionZ, call.ram, r[21].uw[0]);
                if (call.callGuest(8, 0x127e80, 0x182c94)) // CFrame::SetPosition
                    return;
            L182c94:
                r[4].ud[0] = sx(DC_FIELD(CMapParts, collisionFrame2, call.ram, r[21].uw[0]));
                f[12] = DC_FIELD(CMapParts, rotationX, call.ram, r[21].uw[0]);
                f[13] = DC_FIELD(CMapParts, rotationY, call.ram, r[21].uw[0]);
                f[14] = DC_FIELD(CMapParts, rotationZ, call.ram, r[21].uw[0]);
                if (call.callGuest(8, 0x128dc0, 0x182cac)) // CFrame::SetRotation
                    return;
            L182cac:
                r[2].ud[0] = sx(DC_FIELD(CMapParts, collisionFrame2, call.ram, r[21].uw[0]));
            }
            if (r[2].ud[0] != 0)
            {
                r[4] = r[2];
                r[5].ud[0] = sx(call.sp() + 0x130);
                r[6].ud[0] = 1;
                if (call.callGuest(8, 0x128790, 0x182cd0)) // C::GetBoundBox
                    return;
            L182cd0:
                r[5].ud[0] = sx(call.sp() + 0x120);
                r[4].ud[0] = sx(call.sp() + 0x110);
                r[6] = r[4];
                r[7] = r[5];
                r[8].ud[0] = sx(call.sp() + 0x130);
                r[9].ud[0] = sx(call.sp() + 0x140);
                if (call.callGuest(8, 0x1230c0, 0x182cf0)) // VectorMaxMin
                    return;
            }
        L182cf0:
            r[4].ud[0] = sx(r[21].uw[0] + 0x130);
            r[5].ud[0] = sx(call.sp() + 0x110);
            r[6].ud[0] = 0x20;
            if (call.callGuest(8, 0x1033b0, 0x182d04)) // memcpy
                return;
        L182d04:
            r[17] = {};
            goto L182d44;
            for (;;)
            {
            L182d10:
                r[2].ud[0] = sx((r[17].uw[0] << 1) + r[20].uw[0]);
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(MapPartsInfo, objAnimes, call.ram, r[2].uw[0] + 0x268)));
                if (sd(r[3].ud[0]) > 0)
                {
                    r[2].ud[0] = sx(((r[3].uw[0] << 3) + r[3].uw[0]) << 4);
                    r[5].ud[0] = sx(r[23].uw[0] + r[2].uw[0]);
                    r[4].ud[0] = sx(call.sp() + 0xe0);
                    if (call.callGuest(8, 0x165dd0, 0x182d40)) // InitObjAnime
                        return;
                }
            L182d40:
                r[17].ud[0] = sx(r[17].uw[0] + 0x1);
            L182d44:
                r[2].ud[0] = sd(r[17].ud[0]) < 8 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x182d10))
                    return;
            }
            r[6].ud[0] = sx(DC_FIELD(PtsInfo, functions, call.ram, r[19].uw[0]));
            r[4] = r[21];
            r[5].ud[0] = sx(r[20].uw[0] + 0x2c8);
            r[7].ud[0] = sx(DC_FIELD(PtsInfo, functionCount, call.ram, r[19].uw[0]));
            r[8] = r[30];
            r[9].ud[0] = 0x100;
            if (call.callGuest(8, 0x183d50, 0x182d70)) // EdInitEventPoint
                return;
        L182d70:
            r[4].ud[0] = sx(world().editMapList);
            r[1].ud[0] = sx(r[4].uw[0] + 0x20000u);
            r[3].ud[0] = sx(DC_MEMBER(EditMapInfo, eventPointCount, call.ram, r[1].uw[0] - 0x5db0));
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[1].ud[0] = sx(r[4].uw[0] + 0x20000u);
            DC_MEMBER(EditMapInfo, eventPointCount, call.ram, r[1].uw[0] - 0x5db0) = r[2].uw[0];
            r[17].ud[0] = sx(DC_FIELD(PtsInfo, functions, call.ram, r[19].uw[0]));
            r[18] = {};
            goto L182f5c;
            for (;;)
            {
            L182da0:
                r[6].ud[0] = sx(DC_FIELD(EditPartFunction, mapFlag, call.ram, r[17].uw[0]));
                if (sd(r[6].ud[0]) > 0)
                {
                    r[4].ud[0] = sx(world().saveDataPtr);
                    r[5].ud[0] = sx(world().mapNo);
                    if (call.callGuest(8, 0x158500, 0x182dbc)) // CSaveData::GetMapInitFlag
                        return;
                L182dbc:
                    if (r[2].ud[0] == 0)
                    {
                        r[4].ud[0] = sx(world().saveDataPtr);
                        r[5].ud[0] = sx(world().mapNo);
                        r[6].ud[0] = sx(DC_FIELD(EditPartFunction, mapFlag, call.ram, r[17].uw[0]));
                        r[7].ud[0] = 1;
                        if (call.callGuest(8, 0x1585a0, 0x182ddc)) // CSaveData::SetMapInitFlag
                            return;
                    L182ddc:
                        r[2].ud[0] = 0 < static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(EditPartFunction, startState, call.ram, r[17].uw[0]))) ? 1 : 0;
                        r[2].ud[0] = r[2].ud[0] ^ 0x1;
                        r[7].ud[0] = r[2].ud[0] & 0xff;
                        r[4].ud[0] = sx(world().saveDataPtr);
                        r[5].ud[0] = sx(world().mapNo);
                        r[6].ud[0] = sx(DC_FIELD(EditPartFunction, mapFlag, call.ram, r[17].uw[0]));
                        if (call.callGuest(8, 0x158440, 0x182e00)) // CSaveData::SetMapFlag
                            return;
                    }
                }
            L182e00:
                r[4] = r[21];
                r[5] = r[17];
                r[6].ud[0] = sx(DC_MEMBER(ArgSpills, r8, call.ram, call.sp() + 0xac));
                r[7].ud[0] = 0x40;
                if (call.callGuest(8, 0x172ac0, 0x182e18)) // EnterPartsEffect
                    return;
            L182e18:
                r[2].ud[0] = sx(world().editMapList);
                r[1].ud[0] = sx(r[2].uw[0] + 0x20000u);
                r[3].ud[0] = sx(DC_MEMBER(EditMapInfo, objAnimeCount, call.ram, r[1].uw[0] - 0x5dc0));
                r[1].ud[0] = sd(r[3].ud[0]) < 128 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[2].ud[0] = sx(((r[3].uw[0] << 3) + r[3].uw[0]) << 4);
                    r[7].ud[0] = sx(r[23].uw[0] + r[2].uw[0]);
                    r[4].ud[0] = sx(call.sp() + 0xe0);
                    r[5].ud[0] = 9;
                    r[6] = r[17];
                    if (call.callGuest(8, 0x166010, 0x182e58)) // InitObjAnime
                        return;
                L182e58:
                    if (r[2].ud[0] != 0)
                    {
                        r[3].ud[0] = sx(world().editMapList);
                        r[1].ud[0] = sx(r[3].uw[0] + 0x20000u);
                        r[2].ud[0] = sx(DC_MEMBER(EditMapInfo, objAnimeCount, call.ram, r[1].uw[0] - 0x5dc0));
                        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                        r[1].ud[0] = sx(r[3].uw[0] + 0x20000u);
                        DC_MEMBER(EditMapInfo, objAnimeCount, call.ram, r[1].uw[0] - 0x5dc0) = r[2].uw[0];
                    }
                }
                r[3].ud[0] = sx(DC_FIELD(EditPartFunction, kind, call.ram, r[17].uw[0]));
                r[2].ud[0] = 9;
                if (r[3].ud[0] == r[2].ud[0])
                {
                    r[4].ud[0] = sx(world().editMapList);
                    r[1].ud[0] = sx(r[4].uw[0] + 0x20000u);
                    r[3].ud[0] = sx(DC_MEMBER(EditMapInfo, objTimerCount, call.ram, r[1].uw[0] - 0x5db4));
                    r[1].ud[0] = sx(r[4].uw[0] + 0x20000u);
                    DC_MEMBER(EditMapInfo, objTimerCount, call.ram, r[1].uw[0] - 0x5db4) = r[3].uw[0] + 0x1;
                    r[3].ud[0] = sx(r[3].uw[0] << 5);
                    r[2].ud[0] = sx(DC_MEMBER(ArgSpills, r9, call.ram, call.sp() + 0xa8));
                    r[20].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[1].ud[0] = sx(world().editMapList + 0x20000u);
                    r[2].ud[0] = sx(DC_MEMBER(EditMapInfo, objTimerCount, call.ram, r[1].uw[0] - 0x5db4));
                    r[1].ud[0] = sd(r[2].ud[0]) < 129 ? 1 : 0;
                    if (r[1].ud[0] == 0)
                        goto L182f54;
                    r[5].ud[0] = sx(r[17].uw[0] + 0x30);
                    r[4] = r[20];
                    if (call.callGuest(8, 0x105568, 0x182ee8)) // strcpy
                        return;
                L182ee8:
                    f[12] = DC_FIELD(EditPartFunction, hourFrom, call.ram, r[17].uw[0]);
                    if (call.callGuest(8, 0x1740f0, 0x182ef4)) // ConvertTime
                        return;
                L182ef4:
                    word(call, r[20].uw[0] + 0x18) = f[0];
                    f[12] = DC_FIELD(EditPartFunction, hourTo, call.ram, r[17].uw[0]);
                    if (call.callGuest(8, 0x1740f0, 0x182f04)) // ConvertTime
                        return;
                L182f04:
                    word(call, r[20].uw[0] + 0x1c) = f[0];
                    word(call, r[20].uw[0] + 0x10) = r[21].uw[0];
                }
                r[3].ud[0] = sx(DC_FIELD(EditPartFunction, kind, call.ram, r[17].uw[0]));
                r[2].ud[0] = 1;
                if (r[3].ud[0] == r[2].ud[0])
                {
                    r[4].ud[0] = sx(world().editGround);
                    r[1].ud[0] = sx(r[4].uw[0] + 0x20000u);
                    r[3].ud[0] = sx(DC_MEMBER(CEditGround, peoplePointCount, call.ram, r[1].uw[0] + 0x958));
                    r[1].ud[0] = sx(r[4].uw[0] + 0x20000u);
                    DC_MEMBER(CEditGround, peoplePointCount, call.ram, r[1].uw[0] + 0x958) = r[3].uw[0] + 0x1;
                    r[2].ud[0] = sx((r[3].uw[0] << 2) + r[4].uw[0]);
                    r[1].ud[0] = sx(r[2].uw[0] + 0x20000u);
                    DC_MEMBER(CEditGround, peoplePoints[0], call.ram, r[1].uw[0] + 0x758) = r[17].uw[0];
                    DC_FIELD(EditPartFunction, frame, call.ram, r[17].uw[0]) = r[21].uw[0];
                }
            L182f54:
                r[18].ud[0] = sx(r[18].uw[0] + 0x1);
                r[17].ud[0] = sx(r[17].uw[0] + 0xc0);
            L182f5c:
                r[2].ud[0] = sd(r[18].ud[0]) < sd(sx(DC_FIELD(PtsInfo, functionCount, call.ram, r[19].uw[0]))) ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x182da0))
                    return;
            }
            r[2].ud[0] = 0x270000;
            r[2].ud[0] = 0x269920;
            r[5].ud[0] = sx(call.sp() + 0x150);
            lq(call.ram, r[2].uw[0], &r[2]);
            sq(call.ram, r[5].uw[0], &r[2]);
            f[0] = DC_FIELD(PtsInfo, positionX, call.ram, r[16].uw[0]);
            DC_MEMBER(LoadPTSPartsFrame, position.x, call.ram, call.sp() + 0x150) = f[0];
            f[0] = DC_FIELD(PtsInfo, positionY, call.ram, r[16].uw[0]);
            DC_MEMBER(LoadPTSPartsFrame, position.y, call.ram, call.sp() + 0x154) = f[0];
            f[0] = DC_FIELD(PtsInfo, positionZ, call.ram, r[16].uw[0]);
            DC_MEMBER(LoadPTSPartsFrame, position.z, call.ram, call.sp() + 0x158) = f[0];
            r[4] = r[21];
            r[25].ud[0] = sx(DC_FIELD(CMapParts, vtable, call.ram, r[21].uw[0]));
            r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, setPositionPtr, call.ram, r[25].uw[0] + 0x14));
            if (call.callGuest(8, r[25].uw[0], 0x182fac))
                return;
        L182fac:
            r[4] = r[21];
            f[12] = DC_FIELD(PtsInfo, rotationX, call.ram, r[16].uw[0]);
            f[13] = DC_FIELD(PtsInfo, rotationY, call.ram, r[16].uw[0]);
            f[14] = DC_FIELD(PtsInfo, rotationZ, call.ram, r[16].uw[0]);
            r[25].ud[0] = sx(DC_FIELD(CMapParts, vtable, call.ram, r[21].uw[0]));
            r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, setRotationXyz, call.ram, r[25].uw[0] + 0x30));
            if (call.callGuest(8, r[25].uw[0], 0x182fcc))
                return;
        L182fcc:
            r[2] = r[19];
        }
    L182fd0:
        call.close(0x160, saves);
    }
    DC_RESUMES(0x1828b0, 0x182920, 0x182938, 0x182950, 0x1829a4, 0x1829e8, 0x182a00, 0x182b28, 0x182b34, 0x182b5c,
               0x182b94, 0x182bd4, 0x182bec, 0x182c20, 0x182c2c, 0x182c48, 0x182c68, 0x182c94, 0x182cac, 0x182cd0,
               0x182cf0, 0x182d04, 0x182d40, 0x182d10, 0x182d70, 0x182dbc, 0x182ddc, 0x182e00, 0x182e18, 0x182e58,
               0x182ee8, 0x182ef4, 0x182f04, 0x182da0, 0x182fac, 0x182fcc);

    // LoadPTS(CMapParts *, MAP_PARTS_INFO *, OBJ_ANIME_SEQ *, EDIT_EFFECT_INFO *, EDIT_OBJECT_TIMER *, ED_EVENT_POINT
    // *): it calls LoadMapObject, CFrame::GetBoundBox, CMapObject::GetCollisionFrame, VectorMaxMin,
    // CFrame::SetPosition, CFrame::SetRotation.
    DC_ROUTINE(0x183010,
               "LoadPTS__FP9CMapPartsP14MAP_PARTS_INFOP13OBJ_ANIME_SEQP16EDIT_EFFECT_INFOP17EDIT_OBJECT_TIMERP14ED_E"
               "VENT_POINT", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x183048: goto L183048;
        case 0x18307c: goto L18307c;
        case 0x183088: goto L183088;
        case 0x1830c8: goto L1830c8;
        case 0x1830d4: goto L1830d4;
        case 0x1830f0: goto L1830f0;
        case 0x183110: goto L183110;
        case 0x18313c: goto L18313c;
        case 0x183154: goto L183154;
        case 0x183174: goto L183174;
        case 0x183194: goto L183194;
        default: break;
        }
        call.open(0xa0, saves);
        r[16] = r[4];
        if (r[5].ud[0] == 0)
            goto L183034;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(MapPartsInfo, names[0].first, call.ram, r[5].uw[0])));
        if (r[3].ud[0] == 0)
        {
        L183034:
        }
        else
        {
            r[4] = {};
            goto L183060;
            for (;;)
            {
            L183048:
                r[3].ud[0] = sx(r[5].uw[0] + (r[4].uw[0] << 6));
                r[2].ud[0] = sx((r[4].uw[0] << 2) + call.sp());
                DC_ELEMENT(LoadPTSInfoFrame, names, call.ram, r[2].uw[0] + 0x20) = r[3].uw[0];
                r[4].ud[0] = sx(r[4].uw[0] + 0x1);
            L183060:
                r[2].ud[0] = sd(r[4].ud[0]) < 9 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x183048))
                    return;
            }
            r[4] = r[16];
            r[5].ud[0] = sx(call.sp() + 0x20);
            if (call.callGuest(8, 0x1831c0, 0x18307c)) // LoadMapObject
                return;
        L18307c:
            r[4] = {};
            goto L1830a0;
            for (;;)
            {
            L183088:
                r[6].ud[0] = sx(r[4].uw[0] << 2);
                r[5].ud[0] = sx(DC_ELEMENT(CMapParts, frames, call.ram, (r[6].uw[0] + r[16].uw[0]) + 0xb0));
                r[3].ud[0] = sx(r[6].uw[0] + call.sp());
                DC_ELEMENT(LoadPTSInfoFrame, frames, call.ram, r[3].uw[0] + 0x50) = r[5].uw[0];
                r[4].ud[0] = sx(r[4].uw[0] + 0x1);
            L1830a0:
                r[3].ud[0] = sd(r[4].ud[0]) < 4 ? 1 : 0;
                if (r[3].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x183088))
                    return;
            }
            r[4].ud[0] = sx(DC_MEMBER(LoadPTSInfoFrame, frames[0], call.ram, call.sp() + 0x50));
            if (r[4].ud[0] != 0)
            {
                r[5].ud[0] = sx(call.sp() + 0x60);
                r[6].ud[0] = 1;
                if (call.callGuest(8, 0x128790, 0x1830c8)) // C::GetBoundBox
                    return;
            L1830c8:
                r[4] = r[16];
                if (call.callGuest(8, 0x1574f0, 0x1830d4)) // CMapObject::GetCollisionFrame
                    return;
            L1830d4:
                r[4] = r[2];
                if (r[4].ud[0] != 0)
                {
                    r[5].ud[0] = sx(call.sp() + 0x80);
                    r[6].ud[0] = 1;
                    if (call.callGuest(8, 0x128790, 0x1830f0)) // C::GetBoundBox
                        return;
                L1830f0:
                    r[5].ud[0] = sx(call.sp() + 0x70);
                    r[4].ud[0] = sx(call.sp() + 0x60);
                    r[6] = r[4];
                    r[7] = r[5];
                    r[8].ud[0] = sx(call.sp() + 0x80);
                    r[9].ud[0] = sx(call.sp() + 0x90);
                    if (call.callGuest(8, 0x1230c0, 0x183110)) // VectorMaxMin
                        return;
                }
            L183110:
                r[4].ud[0] = sx(DC_FIELD(CMapParts, collisionFrame2, call.ram, r[16].uw[0]));
                if (r[4].ud[0] == 0)
                {
                    r[4] = {};
                }
                else
                {
                    f[12] = DC_FIELD(CMapParts, positionX, call.ram, r[16].uw[0]);
                    f[13] = DC_FIELD(CMapParts, positionY, call.ram, r[16].uw[0]);
                    f[14] = DC_FIELD(CMapParts, positionZ, call.ram, r[16].uw[0]);
                    if (call.callGuest(8, 0x127e80, 0x18313c)) // CFrame::SetPosition
                        return;
                L18313c:
                    r[4].ud[0] = sx(DC_FIELD(CMapParts, collisionFrame2, call.ram, r[16].uw[0]));
                    f[12] = DC_FIELD(CMapParts, rotationX, call.ram, r[16].uw[0]);
                    f[13] = DC_FIELD(CMapParts, rotationY, call.ram, r[16].uw[0]);
                    f[14] = DC_FIELD(CMapParts, rotationZ, call.ram, r[16].uw[0]);
                    if (call.callGuest(8, 0x128dc0, 0x183154)) // CFrame::SetRotation
                        return;
                L183154:
                    r[4].ud[0] = sx(DC_FIELD(CMapParts, collisionFrame2, call.ram, r[16].uw[0]));
                }
                if (r[4].ud[0] != 0)
                {
                    r[5].ud[0] = sx(call.sp() + 0x80);
                    r[6].ud[0] = 1;
                    if (call.callGuest(8, 0x128790, 0x183174)) // C::GetBoundBox
                        return;
                L183174:
                    r[5].ud[0] = sx(call.sp() + 0x70);
                    r[4].ud[0] = sx(call.sp() + 0x60);
                    r[6] = r[4];
                    r[7] = r[5];
                    r[8].ud[0] = sx(call.sp() + 0x80);
                    r[9].ud[0] = sx(call.sp() + 0x90);
                    if (call.callGuest(8, 0x1230c0, 0x183194)) // VectorMaxMin
                        return;
                }
            L183194:
                r[3].ud[0] = sx(call.sp() + 0x60);
                lq(call.ram, r[3].uw[0], &r[4]);
                lq(call.ram, (r[3].uw[0] + 0x10), &r[3]);
                sq(call.ram, (r[16].uw[0] + 0x130), &r[4]);
                sq(call.ram, (r[16].uw[0] + 0x140), &r[3]);
            }
        }
    out:
        call.close(0xa0, saves);
    }
    DC_RESUMES(0x183010, 0x183048, 0x18307c, 0x183088, 0x1830c8, 0x1830d4, 0x1830f0, 0x183110, 0x18313c, 0x183154,
               0x183174, 0x183194);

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
        memset(a0.address, 0, 136);
        a0->alpha = 128;
        a0->blue = 128;
        a0->green = 128;
        a0->red = 128;
        a0->height = 65535;
        a0->width = 65535;
    }

    // GetObjAnime(int): a leaf (no calls).
    DC_FUNCTION(0x18a1f0, "GetObjAnime__Fi", int, GetObjAnime, (int a0))
    {
        if (a0 >= 0 && a0 < 16)
            return a0 * 144 + 0x1d3e5a0;
        return 0;
    }

    // EdInitHashigo(ED_EVENT_INFO *, ED_EVENT_PARAM *): it calls sceVu0CopyVector, fptosi.
    DC_FUNCTION(0x16d720, "EdInitHashigo__FP13ED_EVENT_INFOP14ED_EVENT_PARAM", void, EdInitHashigo, (Pointer<EdEventInfo> a0, Pointer<EdEventParam> a1))
    {
        if (a1->kind == 4)
        {
            sceVu0CopyVector(a0.address + 976, a1.address + 16);
            sceVu0CopyVector(a0.address + 960, a1.address + 32);
            a0->iArgs[0] = 0;
        }
        else
        {
            sceVu0CopyVector(a0.address + 960, a1.address + 16);
            sceVu0CopyVector(a0.address + 976, a1.address + 32);
            a0->iArgs[0] = 1;
        }
        sceVu0CopyVector(a0.address + 992, a1.address + 48);
        a0->fArgs[0] = fptosi(asFloat(Pointer<EdEventPoint>(a1->point)->size.w));
        a0->iArgs[1] = Pointer<EdEventPoint>(a1->point)->side;
        a0->iArgs[2] = Pointer<EdEventPoint>(a1->point)->value20;
    }

    // EdInitGotoInterior(ED_EVENT_INFO *, ED_EVENT_PARAM *): it calls sceVu0CopyVector.
    DC_FUNCTION(0x16d7f0, "EdInitGotoInterior__FP13ED_EVENT_INFOP14ED_EVENT_PARAM", int, EdInitGotoInterior, (int a0, Pointer<EdEventParam> a1))
    {
        sceVu0CopyVector(a0 + 960, a1.address + 16);
        sceVu0CopyVector(a0 + 976, a1.address + 48);
        sceVu0CopyVector(a0 + 992, a1.address + 32);
        return Pointer<EdEventPoint>(a1->point)->value24;
    }

    // CEditArea::SetSize(int, int, float, float): a leaf (no calls).
    DC_FUNCTION(0x16d860, "SetSize__9CEditAreaFiiff", void, CEditArea_SetSize, (Pointer<CEditArea> self, int a1, int a2, Float a3, Float a4))
    {
        self->width = a1;
        self->height = a2;
        self->unitSize = a3.bits;
        self->unitAlt = a4.bits;
    }

    // CEditArea::SetPartsNo(int, int, int): a leaf (no calls).
    DC_FUNCTION(0x16d990, "SetPartsNo__9CEditAreaFiii", void, CEditArea_SetPartsNo, (Pointer<CEditArea> self, int a1, int a2, int a3))
    {
        if (a1 < 0)
            return;
        if (a1 >= int(self->width))
            return;
        if (a2 < 0)
            return;
        if (a2 >= int(self->height))
            return;
        self->cells[a1 * 16 + a2].partsNo = a3;
    }

    // CEditArea::SetPartsID(int, int, int): a leaf (no calls).
    DC_FUNCTION(0x16da00, "SetPartsID__9CEditAreaFiii", void, CEditArea_SetPartsID, (Pointer<CEditArea> self, int a1, int a2, int a3))
    {
        if (a1 < 0)
            return;
        if (a1 >= int(self->width))
            return;
        if (a2 < 0)
            return;
        if (a2 >= int(self->height))
            return;
        self->cells[a1 * 16 + a2].partsId = a3;
    }

    // CEditArea::SetPartsExtra(int, int, int): a leaf (no calls).
    DC_FUNCTION(0x16da70, "SetPartsExtra__9CEditAreaFiii", void, CEditArea_SetPartsExtra, (Pointer<CEditArea> self, int a1, int a2, int a3))
    {
        if (a1 < 0)
            return;
        if (a1 >= int(self->width))
            return;
        if (a2 < 0)
            return;
        if (a2 >= int(self->height))
            return;
        self->cells[a1 * 16 + a2].partsExtra = a3;
    }

    // CEditArea::SetCode(int, int, int): a leaf (no calls).
    DC_FUNCTION(0x16dae0, "SetCode__9CEditAreaFiii", void, CEditArea_SetCode, (Pointer<CEditArea> self, int a1, int a2, int a3))
    {
        if (a1 < 0)
            return;
        if (a1 >= int(self->width))
            return;
        if (a2 < 0)
            return;
        if (a2 >= int(self->height))
            return;
        self->cells[a1 * 16 + a2].code = a3;
    }

    // CEditArea::GetPartsID(int, int): a leaf (no calls).
    DC_FUNCTION(0x16db50, "GetPartsID__9CEditAreaFii", int, CEditArea_GetPartsID, (Pointer<CEditArea> self, int a1, int a2))
    {
        if (a1 < 0 || a1 >= int(self->width))
            return -1;
        if (a2 >= 0 && a2 < int(self->height))
            return self->cells[a1 * 16 + a2].partsId;
        return -1;
    }

    // CEditArea::SetAlt(int, int, int): a leaf (no calls).
    DC_FUNCTION(0x16dc50, "SetAlt__9CEditAreaFiii", void, CEditArea_SetAlt, (Pointer<CEditArea> self, int a1, int a2, int a3))
    {
        if (a1 < 0)
            return;
        if (a1 >= int(self->width))
            return;
        if (a2 < 0)
            return;
        if (a2 >= int(self->height))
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
        if (a1 < 0 || a1 >= int(self->width))
            return 0;
        if (a2 >= 0 && a2 < int(self->height))
            return self->cells[a1 * 16 + a2].alt;
        return 0;
    }

    // CEditArea::GetAlt(int, int): a leaf (no calls).
    DC_FUNCTION(0x16dd60, "GetAlt__9CEditAreaFii", Float, CEditArea_GetAlt, (Pointer<CEditArea> self, int a1, int a2))
    {
        if (a1 < 0 || a1 >= int(self->width))
            return Float(0.0f);
        if (a2 >= 0 && a2 < int(self->height))
            return asFloat(self->offsetY) + Float(int(self->cells[a1 * 16 + a2].alt)) * asFloat(self->unitAlt);
        return Float(0.0f);
    }

    // CEditArea::GetAlt(float, float, float): it calls CEditArea::GetPos, CEditArea::GetAlt.
    DC_FUNCTION(0x16ddf0, "GetAlt__9CEditAreaFfff", Float, CEditArea_GetAlt2, (int self, Float a1, Float a2, Float a3))
    {
        Frame<0x30> frame;
        CEditArea_GetPos(self, frame + 0x20, a1, a2, a3);
        return CEditArea_GetAlt(self, Pointer<IntVector>(frame + 0x20)->x, Member(IntVector, z, frame + 0x28));
    }

    // CEditArea::GetAlt_i(float, float, float): it calls CEditArea::GetPos, CEditArea::GetAlt_i.
    DC_FUNCTION(0x16de40, "GetAlt_i__9CEditAreaFfff", int, CEditArea_GetAlt_i2, (int self, Float a1, Float a2, Float a3))
    {
        Frame<0x30> frame;
        CEditArea_GetPos(self, frame + 0x20, a1, a2, a3);
        return CEditArea_GetAlt_i(self, Pointer<IntVector>(frame + 0x20)->x, Member(IntVector, z, frame + 0x28));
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
        if (a1 < 0 || a1 >= int(self->width))
            return -1;
        if (a2 >= 0 && a2 < int(self->height))
            return self->cells[a1 * 16 + a2].partsExtra;
        return -1;
    }

    // CEditArea::SetMapParts(int, CMapParts *, float, float, float, int): it calls CMapParts::GetWidth,
    // CMapParts::GetHeight, CEditArea::GetPos, CMapParts::GetInfoData, CEditArea::SetCode, CEditArea::AddAlt,
    // CEditArea::SetPartsNo, CEditArea::SetPartsID and others.
    DC_FUNCTION(0x16e010, "SetMapParts__9CEditAreaFiP9CMapPartsfffi", void, CEditArea_SetMapParts, (Pointer<CEditArea> self, int a1, int a2, Float a3, Float a4, Float a5, int a6))
    {
        Frame<0xd0> frame;
        int n = a1 * 7;
        Pointer<CMapParts> mapParts(a2 + n * 96);
        mapParts->unitSize = self->unitSize;
        uint32_t width = CMapParts_GetWidth(mapParts);
        int height = CMapParts_GetHeight(mapParts);
        CEditArea_GetPos(self, frame + 0xc0, a3, a4, a5);
        int i = 0;
        int n2;
        int n3;
        int infoData;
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
                n2 = i + (Pointer<IntVector>(frame + 0xc0)->x - (int(width) >> 1));
                n3 = i2 + (Member(IntVector, z, frame + 0xc8) - (height >> 1));
                infoData = CMapParts_GetInfoData(mapParts, i, i2);
                if (infoData)
                {
                    CEditArea_SetCode(self, n2, n3, infoData);
                    if (infoData < 128)
                        CEditArea_AddAlt(self, n2, n3, infoData);
                    else
                    {
                        CEditArea_SetPartsNo(self, n2, n3, mapParts->index);
                        CEditArea_SetPartsID(self, n2, n3, a1);
                        CEditArea_SetPartsExtra(self, n2, n3, mapParts->partsKind);
                    }
                }
            }
            i++;
        }
    }

    // CEditArea::DeleteMapParts(int, CMapParts *, float, float, float): it calls CEditArea::GetPos,
    // CMapParts::GetWidth, CMapParts::GetHeight, CMapParts::GetInfoData, CEditArea::GetPartsID, CEditArea::AddAlt,
    // CMapParts::GetPosition, CEditArea::GetAlt and others.
    DC_FUNCTION(0x16e210, "DeleteMapParts__9CEditAreaFiP9CMapPartsfff", void, CEditArea_DeleteMapParts, (Pointer<CEditArea> self, int a1, int a2, Float a3, Float a4, Float a5))
    {
        Frame<0xd0> frame;
        CEditArea_GetPos(self, frame + 0xb0, a3, a4, a5);
        if (a1 < 0)
            return;
        int n = a1 * 7;
        int n2 = a2 + n * 96;
        uint32_t width = CMapParts_GetWidth(n2);
        uint32_t height = CMapParts_GetHeight(n2);
        int i = 0;
        int n3;
        int n4;
        int infoData;
        int partsID;
        int n5;
        Pointer<CMapParts> mapParts;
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
                n3 = i + (Pointer<IntVector>(frame + 0xb0)->x - (int(width) >> 1));
                n4 = i2 + (Member(IntVector, z, frame + 0xb8) - (int(height) >> 1));
                infoData = int16_t(CMapParts_GetInfoData(n2, i, i2));
                if (infoData)
                {
                    if (infoData < 128)
                    {
                        partsID = CEditArea_GetPartsID(self, n3, n4);
                        CEditArea_AddAlt(self, n3, n4, 0 - infoData);
                        if (partsID >= 0)
                        {
                            n5 = partsID * 7;
                            mapParts = Pointer<CMapParts>(a2 + n5 * 96);
                            CMapParts_GetPosition(mapParts, frame + 0xc0);
                            Member(DeleteMapPartsFrame, pos.y, frame + 0xc4) = CEditArea_GetAlt(self, n3, n4).bits;
                            callAt<void>(Pointer<CObjectFrameVtbl>(mapParts->vtable)->setPositionPtr, int(mapParts.address), int(frame + 0xc0), n4);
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
        int partsExtra, partsExtra2, partsExtra3, partsExtra4, n, n2, n3, n4, n5, n6;
        int n7, n8, n9, n10, n11, i, i2, n12, n13, linked;
        if (a1 < 0 || a1 >= int(self->width))
            return -1;
        if (a2 < 0 || a2 >= int(self->height))
            return -1;
        if (CEditArea_GetPartsExtra(self, a1, a2) != 2)
            return -1;
        partsExtra = CEditArea_GetPartsExtra(self, a1, a2 - 1);
        partsExtra2 = CEditArea_GetPartsExtra(self, a1 + 1, a2);
        partsExtra3 = CEditArea_GetPartsExtra(self, a1, a2 + 1);
        partsExtra4 = CEditArea_GetPartsExtra(self, a1 - 1, a2);
        Member(SetRiverPartsFrame, linked[0], frame + 0x70) = uint32_t(partsExtra ^ 2) < 1;
        n = frame + 0x74;
        Member(SetRiverPartsFrame, linked[1], uint32_t(n)) = uint32_t(partsExtra2 ^ 2) < 1;
        n2 = frame + 0x78;
        Member(SetRiverPartsFrame, linked[2], uint32_t(n2)) = uint32_t(partsExtra3 ^ 2) < 1;
        n3 = frame + 0x7c;
        Member(SetRiverPartsFrame, linked[3], uint32_t(n3)) = uint32_t(partsExtra4 ^ 2) < 1;
        n4 = Member(SetRiverPartsFrame, linked[0], frame + 0x70) != 0;
        if (!n4)
            n4 = uint32_t(partsExtra ^ 3) < 1;
        Member(SetRiverPartsFrame, linked[0], frame + 0x70) = n4 & 255;
        n5 = Member(SetRiverPartsFrame, linked[1], uint32_t(n)) != 0;
        if (!n5)
            n5 = uint32_t(partsExtra2 ^ 3) < 1;
        Member(SetRiverPartsFrame, linked[1], uint32_t(n)) = n5 & 255;
        n6 = Member(SetRiverPartsFrame, linked[2], uint32_t(n2)) != 0;
        if (!n6)
            n6 = uint32_t(partsExtra3 ^ 3) < 1;
        Member(SetRiverPartsFrame, linked[2], uint32_t(n2)) = n6 & 255;
        n7 = Member(SetRiverPartsFrame, linked[3], uint32_t(n3)) != 0;
        if (!n7)
            n7 = uint32_t(partsExtra4 ^ 3) < 1;
        Member(SetRiverPartsFrame, linked[3], uint32_t(n3)) = n7 & 255;
        n8 = Member(SetRiverPartsFrame, linked[0], frame + 0x70) != 0;
        if (!n8)
            n8 = uint32_t(partsExtra ^ 5) < 1;
        Member(SetRiverPartsFrame, linked[0], frame + 0x70) = n8 & 255;
        n9 = Member(SetRiverPartsFrame, linked[1], uint32_t(n)) != 0;
        if (!n9)
            n9 = uint32_t(partsExtra2 ^ 5) < 1;
        Member(SetRiverPartsFrame, linked[1], uint32_t(n)) = n9 & 255;
        n10 = Member(SetRiverPartsFrame, linked[2], uint32_t(n2)) != 0;
        if (!n10)
            n10 = uint32_t(partsExtra3 ^ 5) < 1;
        Member(SetRiverPartsFrame, linked[2], uint32_t(n2)) = n10 & 255;
        n11 = Member(SetRiverPartsFrame, linked[3], uint32_t(n3)) != 0;
        if (!n11)
            n11 = uint32_t(partsExtra4 ^ 5) < 1;
        Member(SetRiverPartsFrame, linked[3], uint32_t(n3)) = n11 & 255;
        i = 0;
        for (i2 = 0; turn(i2 < 4); i2++)
            i += int(Pointer<SetRiverPartsFrame>(frame + 0)->linked[i2]);
        n12 = -1;
        n13 = 0;
        if (i == 4)
            n12 = 4;
        if (i == 3)
        {
            n12 = 3;
            if (!Member(SetRiverPartsFrame, linked[0], frame + 0x70))
                n13 = 3;
            if (!Member(SetRiverPartsFrame, linked[1], uint32_t(n)))
                n13 = 2;
            if (!Member(SetRiverPartsFrame, linked[2], uint32_t(n2)))
                n13 = 1;
            if (!Member(SetRiverPartsFrame, linked[3], uint32_t(n3)))
                n13 = 0;
        }
        if (i == 2)
        {
            if (!Member(SetRiverPartsFrame, linked[0], frame + 0x70) || !Member(SetRiverPartsFrame, linked[2], uint32_t(n2)))
            {
                linked = Member(SetRiverPartsFrame, linked[1], uint32_t(n));
                if (!linked || !Member(SetRiverPartsFrame, linked[3], uint32_t(n3)))
                {
                    n12 = 1;
                    if (linked && Member(SetRiverPartsFrame, linked[2], uint32_t(n2)))
                        n13 = 3;
                    if (Member(SetRiverPartsFrame, linked[2], uint32_t(n2)) && Member(SetRiverPartsFrame, linked[3], uint32_t(n3)))
                        n13 = 2;
                    if (Member(SetRiverPartsFrame, linked[3], uint32_t(n3)) && Member(SetRiverPartsFrame, linked[0], frame + 0x70))
                        n13 = 1;
                    if (!Member(SetRiverPartsFrame, linked[0], frame + 0x70) || !linked)
                        goto L1;
                    n13 = 0;
                    goto L1;
                }
            }
            n12 = 2;
            if (Member(SetRiverPartsFrame, linked[0], frame + 0x70))
                n13 = 0;
            if (Member(SetRiverPartsFrame, linked[1], uint32_t(n)))
                n13 = 1;
        }
    L1:
        if (i == 1)
        {
            n12 = 6;
            if (Member(SetRiverPartsFrame, linked[0], frame + 0x70))
                n13 = 2;
            if (Member(SetRiverPartsFrame, linked[1], uint32_t(n)))
                n13 = 1;
            if (Member(SetRiverPartsFrame, linked[2], uint32_t(n2)))
                n13 = 0;
            if (Member(SetRiverPartsFrame, linked[3], uint32_t(n3)))
                n13 = 3;
        }
        if (!i)
            n12 = 5;
        if (n12 < 0)
            return -1;
        return ((n12 << 4) & 4080) | (n13 & 15);
    }

    // CEditArea::SetRoadParts(int, int): it calls CEditArea::GetPartsExtra.
    DC_FUNCTION(0x16e8b0, "SetRoadParts__9CEditAreaFii", int, CEditArea_SetRoadParts, (Pointer<CEditArea> self, int a1, int a2))
    {
        Frame<0x70> frame;
        int n, n2, n3, n4, n5, n6, i, i2, n7, n8;
        int linked;
        if (a1 < 0 || a1 >= int(self->width))
            return -1;
        if (a2 < 0 || a2 >= int(self->height))
            return -1;
        if (CEditArea_GetPartsExtra(self, a1, a2) != 1)
            return -1;
        Member(SetRoadPartsFrame, linked[0], frame + 0x60) = uint32_t(CEditArea_GetPartsExtra(self, a1, a2 - 1) ^ 1) < 1;
        n = uint32_t(CEditArea_GetPartsExtra(self, a1 + 1, a2) ^ 1) < 1;
        n2 = frame + 0x64;
        Member(SetRoadPartsFrame, linked[1], uint32_t(n2)) = n;
        n3 = uint32_t(CEditArea_GetPartsExtra(self, a1, a2 + 1) ^ 1) < 1;
        n4 = frame + 0x68;
        Member(SetRoadPartsFrame, linked[2], uint32_t(n4)) = n3;
        n5 = uint32_t(CEditArea_GetPartsExtra(self, a1 - 1, a2) ^ 1) < 1;
        n6 = frame + 0x6c;
        Member(SetRoadPartsFrame, linked[3], uint32_t(n6)) = n5;
        i = 0;
        for (i2 = 0; turn(i2 < 4); i2++)
            i += int(Pointer<SetRoadPartsFrame>(frame + 0)->linked[i2]);
        n7 = -1;
        n8 = 0;
        if (i == 4)
            n7 = 4;
        if (i == 3)
        {
            n7 = 3;
            if (!Member(SetRoadPartsFrame, linked[0], frame + 0x60))
                n8 = 0;
            if (!Member(SetRoadPartsFrame, linked[1], uint32_t(n2)))
                n8 = 3;
            if (!Member(SetRoadPartsFrame, linked[2], uint32_t(n4)))
                n8 = 2;
            if (!Member(SetRoadPartsFrame, linked[3], uint32_t(n6)))
                n8 = 1;
        }
        if (i == 2)
        {
            if (!Member(SetRoadPartsFrame, linked[0], frame + 0x60) || !Member(SetRoadPartsFrame, linked[2], uint32_t(n4)))
            {
                linked = Member(SetRoadPartsFrame, linked[1], uint32_t(n2));
                if (!linked || !Member(SetRoadPartsFrame, linked[3], uint32_t(n6)))
                {
                    n7 = 1;
                    if (linked && Member(SetRoadPartsFrame, linked[2], uint32_t(n4)))
                        n8 = 0;
                    if (Member(SetRoadPartsFrame, linked[2], uint32_t(n4)) && Member(SetRoadPartsFrame, linked[3], uint32_t(n6)))
                        n8 = 3;
                    if (Member(SetRoadPartsFrame, linked[3], uint32_t(n6)) && Member(SetRoadPartsFrame, linked[0], frame + 0x60))
                        n8 = 2;
                    if (!Member(SetRoadPartsFrame, linked[0], frame + 0x60) || !linked)
                        goto L1;
                    n8 = 1;
                    goto L1;
                }
            }
            n7 = 2;
            if (Member(SetRoadPartsFrame, linked[0], frame + 0x60))
                n8 = 0;
            if (Member(SetRoadPartsFrame, linked[1], uint32_t(n2)))
                n8 = 1;
        }
    L1:
        if (i == 1)
        {
            n7 = 6;
            if (Member(SetRoadPartsFrame, linked[0], frame + 0x60))
                n8 = 2;
            if (Member(SetRoadPartsFrame, linked[1], uint32_t(n2)))
                n8 = 1;
            if (Member(SetRoadPartsFrame, linked[2], uint32_t(n4)))
                n8 = 0;
            if (Member(SetRoadPartsFrame, linked[3], uint32_t(n6)))
                n8 = 3;
        }
        if (!i)
            n7 = 5;
        if (n7 < 0)
            return -1;
        return ((n7 << 4) & 4080) | (n8 & 15);
    }

    // CEditArea::SearchPartsID(float, float, float): it calls CEditArea::GetPos.
    DC_FUNCTION(0x16ebe0, "SearchPartsID__9CEditAreaFfff", int, CEditArea_SearchPartsID, (Pointer<CEditArea> self, Float a1, Float a2, Float a3))
    {
        Frame<0x30> frame;
        CEditArea_GetPos(self, frame + 0x20, a1, a2, a3);
        int x = Pointer<IntVector>(frame + 0x20)->x;
        int z = Member(IntVector, z, frame + 0x28);
        return self->cells[x * 16 + z].partsId;
    }

    // CEditArea::SearchPartsExtra(float, float, float): it calls CEditArea::GetPos, CEditArea::GetPartsExtra.
    DC_FUNCTION(0x16ec40, "SearchPartsExtra__9CEditAreaFfff", int, CEditArea_SearchPartsExtra, (int self, Float a1, Float a2, Float a3))
    {
        Frame<0x30> frame;
        CEditArea_GetPos(self, frame + 0x20, a1, a2, a3);
        return CEditArea_GetPartsExtra(self, Pointer<IntVector>(frame + 0x20)->x, Member(IntVector, z, frame + 0x28));
    }

    // CEditArea::RemakeGrid(): it calls CFrameVu1::GetVisual, CEditArea::GetCode, sceVu0CopyVector.
    DC_FUNCTION(0x16ecf0, "RemakeGrid__9CEditAreaFv", void, CEditArea_RemakeGrid, (Pointer<CEditArea> self))
    {
        int gridFrame = self->gridFrame;
        if (!gridFrame)
            return;
        Pointer<CVisualVu1> visual(CFrameVu1_GetVisual(gridFrame));
        if (!visual)
            return;
        Pointer<MdtHeader> mdtHeader(callAt<int>(Pointer<CVisualVu1Vtbl>(visual->vtable)->getMDTDataAddress, int(visual.address)));
        if (!mdtHeader)
            return;
        int n = mdtHeader.address + mdtHeader->vertexOffset;
        int i = 0;
        int n2;
        int n3;
        Pointer<FVector> fVector;
        for (;;)
        {
            if (i >= int(self->width))
            {
                Pointer<CFrame>(self->gridFrame)->attr.visualDirty = 1;
                return;
            }
            loopTurned();
            for (int i2 = 0; turn(i2 < int(self->height)); i2++)
            {
                n2 = (i + i2 * self->width) << 2;
                if (CEditArea_GetCode(self, i, i2) == 129)
                {
                    n3 = n + (n2 << 4);
                    sceVu0CopyVector(n + ((n2 + 1) << 4), n3);
                    sceVu0CopyVector(n + ((n2 + 2) << 4), n3);
                    sceVu0CopyVector(n + ((n2 + 3) << 4), n3);
                }
                else
                {
                    fVector = Pointer<FVector>(n + (n2 << 4));
                    Pointer<FVector>(fVector.address + 16)->x = (asFloat(*Pointer<uint32_t>(0x2a1964)) * asFloat(self->unitSize) + asFloat(fVector->x)).bits;
                    Member(FVector, z, uint32_t(fVector.address + 24)) = fVector->z;
                    Pointer<FVector>(fVector.address + 32)->x = fVector->x;
                    Member(FVector, z, uint32_t(fVector.address + 40)) = (asFloat(*Pointer<uint32_t>(0x2a1964)) * asFloat(self->unitSize) + asFloat(fVector->z)).bits;
                    Pointer<FVector>(fVector.address + 48)->x = (asFloat(*Pointer<uint32_t>(0x2a1964)) * asFloat(self->unitSize) + asFloat(fVector->x)).bits;
                    Member(FVector, z, uint32_t(fVector.address + 56)) = (asFloat(*Pointer<uint32_t>(0x2a1964)) * asFloat(self->unitSize) + asFloat(fVector->z)).bits;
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
        int n = 0;
        int n2 = 0;
        int n3 = 0;
        Pointer<CEditArea> editArea;
        for (int i = 0; turn(i < int(self->width)); i++)
        {
            for (int i2 = 0; turn(i2 < int(self->height)); i2++)
            {
                editArea = Pointer<CEditArea>(i2 * 28 + (i * 448 + self.address));
                if (int(editArea->cells[0].partsNo) >= 0 && int(editArea->cells[0].partsId) >= 0)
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
        CEditArea_GetPos2(self, frame + 0x50, n, 0, n2);
        self->partsBoxMaxX = (asFloat(Pointer<FVector3>(frame + 0x50)->x) + asFloat(self->unitSize)).bits;
        int n4 = frame + 0x54;
        self->partsBoxMaxY = Member(FVector3, y, uint32_t(n4));
        int n5 = frame + 0x58;
        self->partsBoxMaxZ = (asFloat(Member(FVector3, z, uint32_t(n5))) + asFloat(self->unitSize)).bits;
        self->partsBoxMaxW = 0x3f800000;
        CEditArea_GetPos2(self, frame + 0x50, 0, 0, n3);
        self->partsBoxMinX = Pointer<FVector3>(frame + 0x50)->x;
        self->partsBoxMinY = Member(FVector3, y, uint32_t(n4));
        self->partsBoxMinZ = Member(FVector3, z, uint32_t(n5));
        self->partsBoxMinW = 0x3f800000;
    }

    // CEditArea::CheckAreaRect(float, float, float, int, int): it calls CEditArea::GetPos.
    DC_FUNCTION(0x16f140, "CheckAreaRect__9CEditAreaFfffii", int, CEditArea_CheckAreaRect, (Pointer<CEditArea> self, Float a1, Float a2, Float a3, int a4, int a5))
    {
        Frame<0x50> frame;
        CEditArea_GetPos(self, frame + 0x40, a1, a2, a3);
        int n = Pointer<IntVector>(frame + 0x40)->x - (a4 >> 1);
        int n2 = a4 + n - 1;
        int n3 = Member(IntVector, z, frame + 0x48) - (a5 >> 1);
        int n4 = a5 + n3 - 1;
        if (n < 0 || n3 < 0)
            return 0;
        if (n2 < int(self->width) && n4 < int(self->height))
            return 1;
        return 0;
    }

    // CEditArea::CheckParts(CMapParts *, float, float, float, int): it calls CEditArea::GetPos,
    // CEditArea::GetPartsExtra, CMapParts::SetRotY, CMapParts::GetWidth, CMapParts::GetHeight, CMapParts::GetInfoData,
    // CEditArea::GetAlt_i.
    DC_FUNCTION(0x16f200, "CheckParts__9CEditAreaFP9CMapPartsfffi", int, CEditArea_CheckParts, (Pointer<CEditArea> self, Pointer<CMapParts> a1, Float a2, Float a3, Float a4, int a5))
    {
        Frame<0xc0> frame;
        if (!a1->partsInfo)
            return 0;
        CEditArea_GetPos(self, frame + 0xa0, a2, a3, a4);
        if (a1->partsKind == 5)
        {
            if (CEditArea_GetPartsExtra(self, Pointer<IntVector>(frame + 0xa0)->x, Member(IntVector, z, frame + 0xa8)) != 2)
                return 0;
            return 1;
        }
        CMapParts_SetRotY(a1, a5);
        int width = CMapParts_GetWidth(a1);
        int height = CMapParts_GetHeight(a1);
        int n;
        int n2;
        int partsNo;
        int partsExtra;
        for (int i = 0; turn(i < width); i++)
        {
            for (int i2 = 0; turn(i2 < height); i2++)
            {
                n = i + (Pointer<IntVector>(frame + 0xa0)->x - (width >> 1));
                n2 = i2 + (Member(IntVector, z, frame + 0xa8) - (height >> 1));
                if (n < 0 || n >= int(self->width))
                    return 0;
                if (n2 < 0 || n2 >= int(self->height))
                    return 0;
                if (int16_t(CMapParts_GetInfoData(a1, i, i2)))
                {
                    partsNo = self->cells[n * 16 + n2].partsNo;
                    partsExtra = CEditArea_GetPartsExtra(self, n, n2);
                    if ((a1->partsKind == 1 || partsExtra != 1) && partsNo >= 0)
                        return 0;
                }
            }
        }
        if (a1->partsKind == 2)
        {
            int n3 = frame + 0xa8;
            if (CEditArea_GetAlt_i(self, Pointer<IntVector>(frame + 0xa0)->x, Member(IntVector, z, uint32_t(n3))) > 0)
                return 0;
            Member(CheckPartsFrame, neighbourExtras[0], frame + 0xb0) = CEditArea_GetPartsExtra(self, Pointer<IntVector>(frame + 0xa0)->x + 1, Member(IntVector, z, uint32_t(n3)));
            Member(CheckPartsFrame, neighbourExtras[1], frame + 0xb4) = CEditArea_GetPartsExtra(self, Pointer<IntVector>(frame + 0xa0)->x - 1, Member(IntVector, z, uint32_t(n3)));
            Member(CheckPartsFrame, neighbourExtras[2], frame + 0xb8) = CEditArea_GetPartsExtra(self, Pointer<IntVector>(frame + 0xa0)->x, Member(IntVector, z, uint32_t(n3)) - 1);
            Member(CheckPartsFrame, neighbourExtras[3], frame + 0xbc) = CEditArea_GetPartsExtra(self, Pointer<IntVector>(frame + 0xa0)->x, Member(IntVector, z, uint32_t(n3)) + 1);
            for (int i3 = 0; turn(i3 < 4); i3++)
            {
                int neighbourExtras = Pointer<CheckPartsFrame>(frame + 0)->neighbourExtras[i3];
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
            int n4 = frame + 0xa8;
            if (CEditArea_GetAlt_i(self, Pointer<IntVector>(frame + 0xa0)->x, Member(IntVector, z, uint32_t(n4))) > 0)
                return 0;
            int partsExtra2;
            for (int i4 = -1; turn(i4 < width + 1); i4++)
            {
                for (int i5 = -1; turn(i5 < height + 1); i5++)
                {
                    partsExtra2 = CEditArea_GetPartsExtra(self, i4 + (Pointer<IntVector>(frame + 0xa0)->x - (width >> 1)), i5 + (Member(IntVector, z, uint32_t(n4)) - (height >> 1)));
                    if (partsExtra2 == 3)
                        return 0;
                    if (partsExtra2 == 2)
                        return 0;
                    if (partsExtra2 == 5)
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
        int pickUpPoly;
        if (!CEditArea_CheckArea(self, a2, a3, a4))
            pickUpPoly = 0;
        else
        {
            CEditArea_GetPos(self, frame + 0x40, a2, a3, a4);
            int n = Member(IntVector, z, frame + 0x48) - 1;
            Pointer<IntRect>(frame + 0x50)->x = Pointer<IntVector>(frame + 0x40)->x - 1;
            Member(IntRect, y, frame + 0x54) = n;
            Member(IntRect, w, frame + 0x58) = Float(Float::raw(0x2)).bits;
            Member(IntRect, h, frame + 0x5c) = Float(Float::raw(0x2)).bits;
            pickUpPoly = CEditArea_PickUpPoly(self, a1, frame + 0x50);
        }
        return pickUpPoly;
    }

    // CEditGround::SetRoadParts(float, float, float, int, int): it calls CEditGround::GetAreaCode, CEditArea::GetPos,
    // CEditArea::GetPartsID, CEditArea::SetRoadParts, CObjectFrame::SetFrame, CMapObject::GetCollisionFrame,
    // CMapParts::SetRotY.
    DC_FUNCTION(0x1a0fe0, "SetRoadParts__11CEditGroundFfffii", void, CEditGround_SetRoadParts, (Pointer<CEditGround> self, Float a1, Float a2, Float a3, int a4, int a5))
    {
        Frame<0x80> frame;
        int areaCode = CEditGround_GetAreaCode(self, a1, a2, a3);
        if (areaCode >= 0)
        {
            int areas = self->areas[areaCode];
            CEditArea_GetPos(areas, frame + 0x70, a1, a2, a3);
            Pointer<IntVector>(frame + 0x70)->x += a4;
            int n = frame + 0x78;
            Member(IntVector, z, uint32_t(n)) += a5;
            int partsID = CEditArea_GetPartsID(areas, Pointer<IntVector>(frame + 0x70)->x, Member(IntVector, z, uint32_t(n)));
            if (partsID >= 0)
            {
                int n2 = partsID * 7;
                int n3 = self.address + n2 * 96;
                Pointer<CMapParts> mapParts(n3 + 48);
                if (Member(CMapParts, partsKind, uint32_t(n3 + 328)) == 1 && self->roadParts)
                {
                    int setRoadParts = CEditArea_SetRoadParts(areas, Pointer<IntVector>(frame + 0x70)->x, Member(IntVector, z, uint32_t(n)));
                    if (setRoadParts >= 0)
                    {
                        int n4 = (setRoadParts & 4080) >> 4;
                        int n5 = setRoadParts & 15;
                        int n6 = n4 - 1;
                        if (n6 >= 0 && n6 < 6)
                        {
                            if (n5 >= 3)
                                n5 = -1;
                            for (int i = 0; turn(i < 4); i++)
                            {
                                int n7 = n4 - 1;
                                int n8 = n7 * 7;
                                CObjectFrame_SetFrame(mapParts, *Pointer<uint32_t>((i << 2) + (self->roadParts + n8 * 96) + 176), i);
                            }
                            int n9 = n4 - 1;
                            int n10 = n9 * 7;
                            int n11 = n10 * 96;
                            mapParts->collisionFrame = CMapObject_GetCollisionFrame(self->roadParts + n11);
                            CMapParts_SetRotY(mapParts, n5);
                            mapParts->index = *Pointer<uint32_t>(n11 + self->roadParts + 232);
                            mapParts->partsKind = *Pointer<uint32_t>(n11 + self->roadParts + 280);
                            int n12 = n11 + self->roadParts;
                            Quad quad = *Pointer<Quad>(n12 + 320);
                            *Pointer<Quad>(mapParts.address + 304) = *Pointer<Quad>(n12 + 304);
                            *Pointer<Quad>(mapParts.address + 320) = quad;
                        }
                    }
                }
            }
        }
    }

    // CEditGround::DeleteMapParts(int *, int *, float, float, float): it calls CEditGround::GetAreaCode,
    // CEditArea::SearchPartsID, CheckDelete, CMapParts::GetRotY, CMapParts::GetPosition, memcpy, CMapParts::SetRotY,
    // CEditArea::SetMapParts and others.
    DC_FUNCTION(0x1a1290, "DeleteMapParts__11CEditGroundFPiPifff", int, CEditGround_DeleteMapParts, (Pointer<CEditGround> self, int a1, int a2, Float a3, Float a4, Float a5))
    {
        Frame<0xd0> frame;
        int areaCode = CEditGround_GetAreaCode(self, a3, a4, a5);
        int n;
        if (areaCode < 0)
            n = -1;
        else
        {
            int areas = self->areas[areaCode];
            int partsID = CEditArea_SearchPartsID(areas, a3, a4, a5);
            if (partsID < 0)
                n = -1;
            else
            {
                int n2 = partsID * 7;
                int n3 = n2 * 96;
                Pointer<CMapParts> mapParts(self.address + n3 + 48);
                if (CheckDelete(areas, mapParts, a3, a4, a5))
                    n = -1;
                else
                {
                    int partsKind = mapParts->partsKind;
                    if (partsKind != 3 && partsKind != 5)
                    {
                        int partsInfo = self->partsInfo;
                        if (partsInfo)
                        {
                            Pointer<EditPartRecord> partsInfo2(CEditPartsInfo_GetPartsInfo(partsInfo, Member(CMapParts, partsNo, uint32_t(n3 + self.address + 288))));
                            if (partsInfo2)
                            {
                                partsInfo2->placedCount--;
                                if (int(partsInfo2->placedCount) < 0)
                                    partsInfo2->placedCount = 0;
                            }
                        }
                        CMapParts_GetPosition(mapParts, frame + 0xc0);
                        int n4 = frame + 0xc8;
                        int n5 = frame + 0xc4;
                        CEditArea_DeleteMapParts(areas, partsID, self.address + 48, 1.0f + asFloat(Pointer<FVector>(frame + 0xc0)->x), asFloat(Member(FVector, y, uint32_t(n5))), 1.0f + asFloat(Member(FVector, z, uint32_t(n4))));
                        int n6 = n3 + self.address;
                        int n7 = n6 + 328;
                        if (Member(CMapParts, partsKind, uint32_t(n6 + 328)) == 2)
                        {
                            CEditGround_SetRiverParts(self, asFloat(Pointer<FVector>(frame + 0xc0)->x), asFloat(Member(FVector, y, uint32_t(n5))), asFloat(Member(FVector, z, uint32_t(n4))), 1, 0);
                            CEditGround_SetRiverParts(self, asFloat(Pointer<FVector>(frame + 0xc0)->x), asFloat(Member(FVector, y, uint32_t(n5))), asFloat(Member(FVector, z, uint32_t(n4))), 0, 1);
                            CEditGround_SetRiverParts(self, asFloat(Pointer<FVector>(frame + 0xc0)->x), asFloat(Member(FVector, y, uint32_t(n5))), asFloat(Member(FVector, z, uint32_t(n4))), -1, 0);
                            CEditGround_SetRiverParts(self, asFloat(Pointer<FVector>(frame + 0xc0)->x), asFloat(Member(FVector, y, uint32_t(n5))), asFloat(Member(FVector, z, uint32_t(n4))), 0, -1);
                        }
                        if (Member(CMapParts, partsKind, uint32_t(n7)) == 1)
                        {
                            CEditGround_SetRoadParts(self, asFloat(Pointer<FVector>(frame + 0xc0)->x), asFloat(Member(FVector, y, uint32_t(n5))), asFloat(Member(FVector, z, uint32_t(n4))), 1, 0);
                            CEditGround_SetRoadParts(self, asFloat(Pointer<FVector>(frame + 0xc0)->x), asFloat(Member(FVector, y, uint32_t(n5))), asFloat(Member(FVector, z, uint32_t(n4))), 0, 1);
                            CEditGround_SetRoadParts(self, asFloat(Pointer<FVector>(frame + 0xc0)->x), asFloat(Member(FVector, y, uint32_t(n5))), asFloat(Member(FVector, z, uint32_t(n4))), -1, 0);
                            CEditGround_SetRoadParts(self, asFloat(Pointer<FVector>(frame + 0xc0)->x), asFloat(Member(FVector, y, uint32_t(n5))), asFloat(Member(FVector, z, uint32_t(n4))), 0, -1);
                        }
                        int n8 = n3 + self.address;
                        *Pointer<uint32_t>(a1) = Member(CMapParts, partsNo, uint32_t(n8 + 288));
                        *Pointer<uint32_t>(a2) = Member(CMapParts, turns, uint32_t(n8 + 296));
                        CMapParts_Initialize(mapParts);
                        Member(CMapParts, index, uint32_t(n3 + self.address + 280)) = -1;
                        n = partsID;
                    }
                    else
                    {
                        int rotY = CMapParts_GetRotY(mapParts);
                        CMapParts_GetPosition(mapParts, frame + 0xb0);
                        int partsNo = mapParts->partsNo;
                        *Pointer<uint32_t>(a1) = partsNo;
                        memcpy(mapParts.address, self->riverParts + 672, 672);
                        callAt<void>(Pointer<CObjectFrameVtbl>(mapParts->vtable)->setPositionPtr, int(mapParts.address), int(frame + 0xb0));
                        CMapParts_SetRotY(mapParts, rotY);
                        CEditArea_SetMapParts(areas, partsID, self.address + 48, a3, a4, a5, rotY);
                        int partsInfo3 = self->partsInfo;
                        if (partsInfo3)
                        {
                            Pointer<EditPartRecord> partsInfo4(CEditPartsInfo_GetPartsInfo(partsInfo3, partsNo));
                            if (partsInfo4)
                            {
                                partsInfo4->placedCount--;
                                if (int(partsInfo4->placedCount) < 0)
                                    partsInfo4->placedCount = 0;
                            }
                        }
                        n = partsID;
                    }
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
        return int(self->effectTime) > 0;
    }

    // CEditGround::SetBuildEffect(int): it calls CMapParts::GetPosition.
    DC_FUNCTION(0x1a19e0, "SetBuildEffect__11CEditGroundFi", void, CEditGround_SetBuildEffect, (Pointer<CEditGround> self, int a1))
    {
        Frame<0x50> frame;
        if (a1 < 0)
            return;
        if (a1 >= 128)
            return;
        int n = a1 * 7;
        int n2 = n * 96 + self.address;
        if (Member(CMapParts, partsKind, uint32_t(n2 + 328)))
            return;
        self->effectPart = a1;
        self->effectTime = 15;
        Pointer<CMapParts> mapParts(n2 + 48);
        CMapParts_GetPosition(mapParts, frame + 0x40);
        int n3 = frame + 0x44;
        self->effectTo = *Pointer<uint32_t>(n3);
        *Pointer<uint32_t>(n3) = (asFloat(*Pointer<uint32_t>(n3)) + 50.0f).bits;
        callAt<void>(Pointer<CObjectFrameVtbl>(mapParts->vtable)->setPositionPtr, int(mapParts.address), int(frame + 0x40));
        self->effectFrom = *Pointer<uint32_t>(n3);
        self->effectStep = ((asFloat(self->effectTo) - asFloat(self->effectFrom)) / Float(int(self->effectTime))).bits;
    }

    // CEditGround::EffectTask(): it calls CMapParts::GetPosition.
    DC_FUNCTION(0x1a1b20, "EffectTask__11CEditGroundFv", void, CEditGround_EffectTask, (Pointer<CEditGround> self))
    {
        Frame<0x40> frame;
        int n = 1;
        int effectPart = self->effectPart;
        if (effectPart >= 0 && effectPart < 128)
            n = 0;
        int n2 = (n & 255) != 0;
        if (!n2)
            n2 = int(self->effectTime) > 0 ^ 1;
        int n3 = (n2 & 255) != 0;
        if (!n3)
        {
            int n4 = effectPart * 7;
            n3 = int(Member(CMapParts, index, uint32_t(n4 * 96 + self.address + 280))) < 0;
        }
        if (n3 & 255)
        {
            self->effectPart = -1;
            self->effectTime = -1;
            return;
        }
        self->effectTime--;
        int effectPart2 = self->effectPart;
        int n5 = effectPart2 * 7;
        CMapParts_GetPosition(self.address + n5 * 96 + 48, frame + 0x30);
        int n6 = frame + 0x34;
        *Pointer<uint32_t>(n6) = (asFloat(*Pointer<uint32_t>(n6)) + asFloat(self->effectStep)).bits;
        int effectPart3 = self->effectPart;
        int n7 = effectPart3 * 7;
        int n8 = self.address + n7 * 96;
        callAt<void>(Pointer<CObjectFrameVtbl>(Member(CMapParts, vtable, uint32_t(n8 + 208)))->setPositionPtr, int(n8 + 48), int(frame + 0x30));
        if (int(self->effectTime) > 0)
            return;
        *Pointer<uint32_t>(n6) = self->effectTo;
        int effectPart4 = self->effectPart;
        int n9 = effectPart4 * 7;
        int n10 = self.address + n9 * 96;
        callAt<void>(Pointer<CObjectFrameVtbl>(Member(CMapParts, vtable, uint32_t(n10 + 208)))->setPositionPtr, int(n10 + 48), int(frame + 0x30));
    }

    // CEditGround::SetFocusParts(float, float, float): it calls CEditGround::GetAreaCode, CEditArea::SearchPartsID,
    // CheckDelete, CEditGround::GetPartsID.
    DC_FUNCTION(0x1a1d00, "SetFocusParts__11CEditGroundFfff", void, CEditGround_SetFocusParts, (Pointer<CEditGround> self, Float a1, Float a2, Float a3))
    {
        self->focusPart = -1;
        int areaCode = CEditGround_GetAreaCode(self, a1, a2, a3);
        if (areaCode >= 0)
        {
            int areas = self->areas[areaCode];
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
        int n = frame + 0xb0;
        *Pointer<Quad>(n) = *Pointer<Quad>(0x26ae50);
        if (!a1)
        {
            sceVu0CopyVector(n, frame + 0xc0);
            sceVu0CopyVector(frame + 0xd0, frame + 0xc0);
        }
        else
        {
            CCamera_GetPos(a1, n);
            CCamera_GetRef(a1, frame + 0xc0);
            sceVu0SubVector(frame + 0xd0, frame + 0xc0, frame + 0xb0);
            if (CEditGround_GetAreaCode(self, asFloat(Pointer<FVector>(frame + 0xb0)->x), asFloat(Member(FVector, y, frame + 0xb4)), asFloat(Member(FVector, z, frame + 0xb8))) < 0)
            {
                sceVu0SubVector(frame + 0xe0, frame + 0xc0, frame + 0xb0);
                Member(FVector, y, frame + 0xe4) = 0;
                int n2 = frame + 0xe0;
                sceVu0Normalize(n2, n2);
                int n3 = frame + 0xe0;
                sceVu0ScaleVector(n3, n3, 500.0f);
                sceVu0AddVector(frame + 0xc0, frame + 0xb0, frame + 0xe0);
            }
        }
        Float f = 0.0f;
        for (int i = 0; turn(i < 4); i++)
        {
            int n4 = i << 2;
            int areas = Pointer<CEditGround>(n4 + self.address)->areas[0];
            if (!areas)
                break;
            Pointer<FVector> fVector(frame + 0xa0);
            CEditArea_GetOffset(areas, fVector);
            Float f2 = 2.0f * CEditArea_GetUnitAlt(areas);
            Member(FVector, y, frame + 0xa4) = (asFloat(Member(FVector, y, frame + 0xa4)) - f2).bits;
            Member(FVector, w, frame + 0xac) = Float(1.0f).bits;
            sceVu0CopyVector(frame + 0x90, fVector.address);
            Float unitSize = CEditArea_GetUnitSize(areas);
            Float f3 = unitSize * Float(CEditArea_GetWidth(areas));
            Member(EditAreaClipFrame, box[0].x, frame + 0x90) = (asFloat(Member(EditAreaClipFrame, box[0].x, frame + 0x90)) + f3).bits;
            Float f4 = 32.0f * CEditArea_GetUnitAlt(areas);
            Member(EditAreaClipFrame, box[0].y, frame + 0x94) = (asFloat(Member(EditAreaClipFrame, box[0].y, frame + 0x94)) + f4).bits;
            Float unitSize2 = CEditArea_GetUnitSize(areas);
            Float f5 = unitSize2 * Float(CEditArea_GetHeight(areas));
            int n5 = frame + 0x98;
            Member(EditAreaClipFrame, box[0].z, uint32_t(n5)) = (asFloat(Member(EditAreaClipFrame, box[0].z, uint32_t(n5))) + f5).bits;
            int n6 = n4 + (frame + 0);
            int n7 = n6 + 240;
            Element(EditAreaClipFrame, areaDepths, uint32_t(n7)) = Float(-1.0f).bits;
            int n8 = n6 + 256;
            Element(EditAreaClipFrame, areaDots, uint32_t(n8)) = Float(-1.0f).bits;
            if (MGClipBox(frame + 0x90))
                Pointer<CEditGround>(n4 + self.address)->areaShown[0] = 0;
            else
            {
                Pointer<CEditGround> editGround(n4 + self.address);
                int n9 = editGround.address + 20;
                editGround->areaShown[0] = 1;
                sceVu0AddVector(frame + 0x120, frame + 0x90, fVector.address);
                int n10 = frame + 0x120;
                sceVu0ScaleVector(n10, n10, 0.5f);
                sceVu0SubVector(frame + 0x110, frame + 0x120, frame + 0xb0);
                Float sceVu0InnerProduct2 = sceVu0InnerProduct(frame + 0x110, frame + 0xd0);
                Element(EditAreaClipFrame, areaDots, uint32_t(n8)) = sceVu0InnerProduct2.bits;
                if (sceVu0InnerProduct2 > 0.0f)
                    f += 1.0f;
                sceVu0CopyVector(frame + 0x150, frame + 0x90);
                Member(FVector, y, frame + 0x154) = 0;
                sceVu0CopyVector(frame + 0x160, fVector.address);
                Member(FVector, y, frame + 0x164) = 0;
                Float x = asFloat(Member(EditAreaClipFrame, box[0].x, frame + 0x90));
                Pointer<FVector>(frame + 0x130)->x = x.bits;
                Member(FVector, y, frame + 0x134) = 0;
                Float z = asFloat(Member(FVector, z, frame + 0xa8));
                Member(FVector, z, frame + 0x138) = z.bits;
                Float x2 = asFloat(fVector->x);
                Pointer<FVector>(frame + 0x140)->x = x2.bits;
                Member(FVector, y, frame + 0x144) = 0;
                Float z2 = asFloat(Member(EditAreaClipFrame, box[0].z, uint32_t(n5)));
                Member(FVector, z, frame + 0x148) = z2.bits;
                int n11 = 0;
                int n12 = 0;
                Float x3 = asFloat(Pointer<FVector>(frame + 0xc0)->x);
                if (x3 < x2)
                    n11 = -1;
                if (x3 > x)
                    n11 = 1;
                Float z3 = asFloat(Member(FVector, z, frame + 0xc8));
                if (z3 < z)
                    n12 = -1;
                if (z3 > z2)
                    n12 = 1;
                if (n11 < 0 && n12 < 0)
                    Element(EditAreaClipFrame, areaDepths, uint32_t(n7)) = DistVector2(frame + 0xc0, frame + 0x160).bits;
                else if (!n11 && n12 < 0)
                {
                    Float f6 = z3 - asFloat(Member(FVector, z, frame + 0x168));
                    if (f6 < 0.0f)
                        f6 = -f6;
                    Element(EditAreaClipFrame, areaDepths, uint32_t(n7)) = f6.bits;
                }
                else if (n11 > 0 && n12 < 0)
                    Element(EditAreaClipFrame, areaDepths, uint32_t(n7)) = DistVector2(frame + 0xc0, frame + 0x130).bits;
                else if (n11 < 0 && !n12)
                {
                    Float f7 = x3 - asFloat(Pointer<FVector>(frame + 0x160)->x);
                    if (f7 < 0.0f)
                        f7 = -f7;
                    Element(EditAreaClipFrame, areaDepths, uint32_t(n7)) = f7.bits;
                }
                else if (!n11 && !n12)
                    Element(EditAreaClipFrame, areaDepths, uint32_t(n7)) = 0;
                else if (n11 > 0 && !n12)
                {
                    Float f8 = x3 - asFloat(Pointer<FVector>(frame + 0x150)->x);
                    if (f8 < 0.0f)
                        f8 = -f8;
                    Element(EditAreaClipFrame, areaDepths, uint32_t(n7)) = f8.bits;
                }
                else if (n11 < 0 && n12 > 0)
                    Element(EditAreaClipFrame, areaDepths, uint32_t(n7)) = DistVector2(frame + 0xc0, frame + 0x140).bits;
                else if (!n11 && n12 > 0)
                {
                    Float f9 = z3 - asFloat(Member(FVector, z, frame + 0x158));
                    if (f9 < 0.0f)
                        f9 = -f9;
                    Element(EditAreaClipFrame, areaDepths, uint32_t(n7)) = f9.bits;
                }
                else if (n11 > 0 && n12 > 0)
                    Element(EditAreaClipFrame, areaDepths, uint32_t(n7)) = DistVector2(frame + 0xc0, frame + 0x150).bits;
                if (a2 > 0.0f && asFloat(Element(EditAreaClipFrame, areaDepths, uint32_t(n7))) > a2)
                    Element(CEditGround, areaShown, uint32_t(n9)) = 0;
            }
        }
        if (a2 < 0.0f)
            self->clipDist = Float(-1.0f).bits;
        else
        {
            int n13 = -1;
            int fptosi2 = -1;
            for (int i2 = 0; turn(i2 < 4); i2++)
            {
                int n14 = i2 << 2;
                Pointer<CEditGround> editGround2(n14 + self.address);
                if (!editGround2->areas[0])
                    break;
                if (editGround2->areaShown[0])
                {
                    Float areaDepths = asFloat(Pointer<EditAreaClipFrame>(n14 + (frame + 0))->areaDepths[0]);
                    if (areaDepths >= 0.0f)
                    {
                        if (n13 < 0)
                        {
                            n13 = i2;
                            fptosi2 = fptosi(areaDepths);
                        }
                        else if (Float(fptosi2) > areaDepths)
                        {
                            n13 = i2;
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
                    if (asFloat(Member(EditAreaClipFrame, areaDepths[0], frame + 0xf0)) <= asFloat(Member(FVector, z, frame + 0xf8)))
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
                        self->clipDist = Float(-1.0f).bits;
                    else
                    {
                        Float clipDist = asFloat(self->clipDist);
                        if (clipDist < 0.0f || clipDist >= 1200.0f)
                        {
                            self->clipX = Pointer<FVector>(frame + 0xb0)->x;
                            self->clipY = Member(FVector, y, frame + 0xb4);
                            self->clipZ = Member(FVector, z, frame + 0xb8);
                            self->clipDist = Float(1200.0f).bits;
                        }
                    }
                }
            }
            else
            {
                for (int i3 = 0; turn(i3 < 4); i3++)
                {
                    int n15 = i3 << 2;
                    Pointer<CEditGround> editGround3(n15 + self.address);
                    if (!editGround3->areas[0])
                        break;
                    if (i3 == n13)
                        editGround3->areaShown[0] = 1;
                    else
                        editGround3->areaShown[0] = 0;
                    Float areaDepths2 = asFloat(Pointer<EditAreaClipFrame>(n15 + (frame + 0))->areaDepths[0]);
                    if (areaDepths2 > 0.0f && areaDepths2 < 600.0f)
                        Pointer<CEditGround>(n15 + self.address)->areaShown[0] = 1;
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
        int i, i2, i3, i4, n, i5, i6, n2, r8, i7;
        int rand2, cells, n3, n4, n5;
        Pointer<CEditGround> editGround, editGround2;
        Float distVector2, distVector22, f, alt, f2;
        Member(ArgSpills, r5, frame + 0xe0) = a1;
        Member(ArgSpills, r6, frame + 0xd0) = a2;
        Member(ArgSpills, r7, frame + 0xcc) = a3;
        Member(ArgSpills, r8, frame + 0xc0) = a4;
        i = 0;
        i2 = 0;
        i3 = 0;
        while (self->areas[i3])
        {
            i2++;
            i3++;
            loopTurned();
        }
        if (!i2)
            return 0;
        for (i4 = 0; turn(i4 < i2); i4++)
        {
            editGround = Pointer<CEditGround>((i4 << 2) + self.address);
            n = editGround.address + 4;
            Member(GetRandomPlanePosFrame, areaWidth, frame + 0xa8) = CEditArea_GetWidth(editGround->areas[0]);
            Member(GetRandomPlanePosFrame, areaHeight, frame + 0xac) = CEditArea_GetHeight(Element(CEditGround, areas, uint32_t(n)));
            for (i5 = 2; turn(i5 < int(Member(GetRandomPlanePosFrame, areaWidth, frame + 0xa8) - 2)); i5++)
            {
                for (i6 = 2; turn(i6 < int(Member(GetRandomPlanePosFrame, areaHeight, frame + 0xac) - 2)); i6++)
                {
                    if (CEditArea_GetPartsID(Element(CEditGround, areas, uint32_t(n)), i5, i6) < 0 || CEditArea_GetPartsExtra(Element(CEditGround, areas, uint32_t(n)), i5, i6) == 1)
                    {
                        n2 = 0;
                        CEditArea_GetPos2(Element(CEditGround, areas, uint32_t(n)), frame + 0x2100, i5, 0, i6);
                        Member(GetRandomPlanePosFrame, partPos.x, frame + 0x20f0) = Pointer<FVector3>(frame + 0x2100)->x;
                        Member(GetRandomPlanePosFrame, partPos.y, frame + 0x20f4) = CEditArea_GetAlt(Element(CEditGround, areas, uint32_t(n)), i5, i6).bits;
                        Member(GetRandomPlanePosFrame, partPos.z, frame + 0x20f8) = Member(FVector3, z, frame + 0x2108);
                        r8 = Member(ArgSpills, r8, frame + 0xc0);
                        if (asFloat(*Pointer<uint32_t>(r8 + 12)) > 0.0f)
                        {
                            distVector2 = DistVector2(r8, frame + 0x20f0);
                            if (distVector2 > asFloat(*Pointer<uint32_t>(Member(ArgSpills, r8, frame + 0xc0) + 12)))
                                n2 = 1;
                        }
                        i7 = 0;
                        for (;;)
                        {
                            if (i7 >= int(Member(ArgSpills, r7, frame + 0xcc)))
                                goto L1;
                            loopTurned();
                            Member(GetRandomPlanePosFrame, pointOffset, frame + 0xb0) = i7 << 4;
                            distVector22 = DistVector2(Member(ArgSpills, r6, frame + 0xd0) + Member(GetRandomPlanePosFrame, pointOffset, frame + 0xb0), frame + 0x20f0);
                            if (distVector22 < asFloat(*Pointer<uint32_t>(Member(GetRandomPlanePosFrame, pointOffset, frame + 0xb0) + Member(ArgSpills, r6, frame + 0xd0) + 12)))
                                break;
                            i7++;
                        }
                        n2 = 1;
                    L1:
                        if (CEditArea_GetAlt_i(Element(CEditGround, areas, uint32_t(n)), i5, i6) > 0)
                            n2 = 1;
                        if (!n2)
                        {
                            Pointer<GetRandomPlanePosFrame>(frame + 0)->cells[i] = (i4 << 16) | (i5 | (i6 << 8));
                            i++;
                        }
                    }
                }
            }
        }
        if (!i)
            return 0;
        rand2 = rand();
        cells = Pointer<GetRandomPlanePosFrame>(frame + 0)->cells[rand2 % i];
        n3 = cells & 255;
        n4 = (cells >> 8) & 255;
        editGround2 = Pointer<CEditGround>((((cells >> 16) & 255) << 2) + self.address);
        n5 = editGround2.address + 4;
        CEditArea_GetPos2(editGround2->areas[0], frame + 0x2110, n3, 0, n4);
        f = 0.5f * CEditArea_GetUnitSize(Element(CEditGround, areas, uint32_t(n5)));
        *Pointer<uint32_t>(Member(ArgSpills, r5, frame + 0xe0)) = (asFloat(Pointer<FVector3>(frame + 0x2110)->x) + f).bits;
        alt = CEditArea_GetAlt(self->areas[0], n3, n4);
        *Pointer<uint32_t>(Member(ArgSpills, r5, frame + 0xe0) + 4) = alt.bits;
        f2 = 0.5f * CEditArea_GetUnitSize(Element(CEditGround, areas, uint32_t(n5)));
        *Pointer<uint32_t>(Member(ArgSpills, r5, frame + 0xe0) + 8) = (asFloat(Member(FVector3, z, frame + 0x2118)) + f2).bits;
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
        int i5 = 0;
        for (;;)
        {
            if (i5 >= 64)
                return i2;
            loopTurned();
            int n2 = i5 * 7;
            int n3 = n2 * 96 + self;
            if (int(Member(CMapParts, index, uint32_t(n3 + 0x16028))) >= 0)
            {
                int n4 = n3 + 0x15f40;
                if (CMapParts_CheckBox2(n4, n))
                {
                    if (i2 >= a2)
                        return i2;
                    *Pointer<uint32_t>(i) = n4;
                    i += 4;
                    i2++;
                }
            }
            i5++;
        }
    }

    // CEditGround::Clear(): it calls CMapParts::Initialize, CEditArea::Clear, CEditPartsInfo::Clear,
    // CEditPartsInfo::GetPartsInfo, CEditArea::GetPos, CEditGround::SetMapParts.
    DC_FUNCTION(0x1a5510, "Clear__11CEditGroundFv", void, CEditGround_Clear, (Pointer<CEditGround> self))
    {
        Frame<0x70> frame;
        for (int i = 0; turn(i < 128); i++)
        {
            int n = i * 7;
            CMapParts_Initialize(self.address + n * 96 + 48);
        }
        for (int i2 = 0; turn(i2 < 4); i2++)
        {
            int n2 = i2 << 2;
            int areas = Pointer<CEditGround>(n2 + self.address)->areas[0];
            if (areas)
                CEditArea_Clear(areas);
            Pointer<CEditGround>(n2 + self.address)->areaShown[0] = 1;
        }
        self->effectTime = -1;
        self->effectPart = -1;
        self->effectFrom = 0;
        self->effectTo = 0;
        self->effectStep = 0;
        int partsInfo = self->partsInfo;
        if (partsInfo)
            CEditPartsInfo_Clear(partsInfo);
        if (self->town != 1)
            return;
        Pointer<EditPartRecord> partsInfo2(CEditPartsInfo_GetPartsInfo(self->partsInfo, 16));
        int inUse = partsInfo2->inUse;
        partsInfo2->totalCount += 6;
        partsInfo2->inUse = 0;
        CEditArea_GetPos2(self->areas[0], frame + 0x60, 5, 0, 0);
        int n3 = frame + 0x64;
        int n4 = frame + 0x68;
        CEditGround_SetMapParts(self, 16, asFloat(Pointer<FVector3>(frame + 0x60)->x), asFloat(Member(FVector3, y, uint32_t(n3))), asFloat(Member(FVector3, z, uint32_t(n4))), 0);
        CEditArea_GetPos2(self->areas[0], frame + 0x60, 2, 0, 7);
        CEditGround_SetMapParts(self, 16, asFloat(Pointer<FVector3>(frame + 0x60)->x), asFloat(Member(FVector3, y, uint32_t(n3))), asFloat(Member(FVector3, z, uint32_t(n4))), 0);
        CEditArea_GetPos2(self->areas[1], frame + 0x60, 3, 0, 5);
        CEditGround_SetMapParts(self, 16, asFloat(Pointer<FVector3>(frame + 0x60)->x), asFloat(Member(FVector3, y, uint32_t(n3))), asFloat(Member(FVector3, z, uint32_t(n4))), 0);
        CEditArea_GetPos2(self->areas[1], frame + 0x60, 11, 0, 3);
        CEditGround_SetMapParts(self, 16, asFloat(Pointer<FVector3>(frame + 0x60)->x), asFloat(Member(FVector3, y, uint32_t(n3))), asFloat(Member(FVector3, z, uint32_t(n4))), 0);
        CEditArea_GetPos2(self->areas[2], frame + 0x60, 4, 0, 0);
        CEditGround_SetMapParts(self, 16, asFloat(Pointer<FVector3>(frame + 0x60)->x), asFloat(Member(FVector3, y, uint32_t(n3))), asFloat(Member(FVector3, z, uint32_t(n4))), 0);
        CEditArea_GetPos2(self->areas[2], frame + 0x60, 3, 0, 7);
        CEditGround_SetMapParts(self, 16, asFloat(Pointer<FVector3>(frame + 0x60)->x), asFloat(Member(FVector3, y, uint32_t(n3))), asFloat(Member(FVector3, z, uint32_t(n4))), 0);
        partsInfo2->placedCount = 0;
        partsInfo2->totalCount -= 6;
        partsInfo2->inUse = inUse;
    }

    // CEditGround::Initialize(): it calls CMapParts::Initialize, CEditGround::Clear.
    DC_FUNCTION(0x1a5800, "Initialize__11CEditGroundFv", void, CEditGround_Initialize, (Pointer<CEditGround> self))
    {
        self->town = 0;
        self->partsTable = 0;
        self->riverParts = 0;
        self->roadParts = 0;
        self->partsInfo = 0;
        for (int i = 0; turn(i < 4); i++)
        {
            Pointer<CEditGround> editGround((i << 2) + self.address);
            editGround->areas[0] = 0;
            editGround->areaShown[0] = 1;
        }
        for (int i2 = 0; turn(i2 < 64); i2++)
        {
            int n = i2 * 7;
            CMapParts_Initialize(self.address + n * 96 + 0x15f40);
        }
        for (int i3 = 0; turn(i3 <= 0); i3++)
            Pointer<CEditGround>((i3 << 2) + self.address)->word20740 = 0;
        for (int i4 = 0; turn(i4 < 4); i4++)
            self->waters[i4].on = 0;
        for (int i5 = 0; turn(i5 < 128); i5++)
            self->peoplePoints[i5] = 0;
        self->peoplePointCount = 0;
        self->waterOff = 0;
        CEditGround_Clear(self);
        self->clipDist = Float(-1.0f).bits;
    }

    // CEditGround::RemakeGrid(): a leaf (no calls).
    DC_FUNCTION(0x1a59b0, "RemakeGrid__11CEditGroundFv", void, CEditGround_RemakeGrid, (Pointer<CEditGround> self))
    {
        int i = 0;
        for (;;)
        {
            if (i >= 4)
                return;
            loopTurned();
            Pointer<CEditArea> areas(self->areas[i]);
            if (areas)
                areas->gridChanged = 1;
            i++;
        }
    }

    // CheckDelete(CEditArea *, CMapParts *, float, float, float): it calls CEditArea::GetPos, CEditArea::GetMapNo,
    // CEditArea::GetAreaID.
    DC_FUNCTION(0x1a5b20, "CheckDelete__FP9CEditAreaP9CMapPartsfff", int, CheckDelete, (int a0, Pointer<CMapParts> a1, Float a2, Float a3, Float a4))
    {
        Frame<0x60> frame;
        CEditArea_GetPos(a0, frame + 0x50, a2, a3, a4);
        int x = Pointer<IntVector>(frame + 0x50)->x;
        int z = Member(IntVector, z, frame + 0x58);
        if (CEditArea_GetMapNo(a0) == 1 && a1->partsKind != 3)
        {
            int areaID = CEditArea_GetAreaID(a0);
            if (areaID == 2)
            {
                if (x == 4 && !z)
                    return 1;
                if (x == 3 && z == 7)
                    return 1;
            }
            else if (areaID != 1)
            {
                if (!areaID)
                {
                    if (x == 5 && !z)
                        return 1;
                    if (x == 2 && z == 7)
                        return 1;
                }
            }
            else
            {
                if (x == 3 && z == 5)
                    return 1;
                if (x == 11 && z == 3)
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
        int n = a2 << 1;
        int n2 = a3 << 1;
        sceVu0CopyVector(frame + 0xb0, a1);
        Pointer<FVector>(frame + 0xb0)->x = (asFloat(Pointer<FVector>(frame + 0xb0)->x) - 0.5f * (asFloat(self->unitSize) * Float(a2))).bits;
        int n3 = frame + 0xb8;
        Member(FVector, z, uint32_t(n3)) = (asFloat(Member(FVector, z, uint32_t(n3))) - 0.5f * (asFloat(self->unitSize) * Float(a3))).bits;
        Pointer<FVector>(frame + 0xb0)->x = (asFloat(Pointer<FVector>(frame + 0xb0)->x) + 0.25f * asFloat(self->unitSize)).bits;
        Member(FVector, z, uint32_t(n3)) = (asFloat(Member(FVector, z, uint32_t(n3))) + 0.25f * asFloat(self->unitSize)).bits;
        sceVu0CopyVector(frame + 0xa0, frame + 0xb0);
        int i = 0;
        int n5;
        int n6;
        int n7;
        int n8;
        Float f;
        for (;;)
        {
            if (i >= n)
                return;
            loopTurned();
            int n4 = frame + 0xa8;
            Member(FVector, z, uint32_t(n4)) = Member(FVector, z, uint32_t(n3));
            for (int i2 = 0; turn(i2 < n2); i2++)
            {
                n5 = 2;
                n6 = 0;
                if (!i && !i2)
                    n5 = 0;
                if (i > 0 && i < n - 1 && !i2)
                {
                    n5 = 1;
                    n6 = 2;
                }
                if (i == n - 1 && !i2)
                {
                    n5 = 0;
                    n6 = -1;
                }
                if (i == n - 1 && i2 > 0 && i2 < n2 - 1)
                {
                    n5 = 1;
                    n6 = 1;
                }
                if (i == n - 1 && i2 == n2 - 1)
                {
                    n5 = 0;
                    n6 = 2;
                }
                if (i > 0 && i < n - 1 && i2 == n2 - 1)
                {
                    n5 = 1;
                    n6 = 0;
                }
                if (!i && i2 == n2 - 1)
                {
                    n5 = 0;
                    n6 = 1;
                }
                if (!i && i2 > 0 && i2 < n2 - 1)
                {
                    n5 = 1;
                    n6 = -1;
                }
                n7 = (n5 << 2) + self.address;
                n8 = n7 + 8;
                CFrame_SetPosition(*Pointer<uint32_t>(n7 + 8), frame + 0xa0);
                CFrame_SetRotation(*Pointer<uint32_t>(n8), 0.0f, asFloat(*Pointer<uint32_t>(0x2a18b8)) * Float(n6), 0.0f);
                f = asFloat(self->unitSize) / 100.0f;
                CFrame_SetScale2(*Pointer<uint32_t>(n8), f, f, f);
                MGDraw(*Pointer<uint32_t>(n8));
                Member(FVector, z, uint32_t(n4)) = (asFloat(Member(FVector, z, uint32_t(n4))) + 0.5f * asFloat(self->unitSize)).bits;
            }
            Pointer<FVector>(frame + 0xa0)->x = (asFloat(Pointer<FVector>(frame + 0xa0)->x) + 0.5f * asFloat(self->unitSize)).bits;
            i++;
        }
    }

    // CEditGround::RequestCheck(): it calls memset, CEditGround::NornRequest, CEditGround::MatatagiRequest,
    // CEditGround::QueensRequest, CEditGround::MuskaRequest, CEditGround::YellowRequest, CEditPartsInfo::CheckComplete.
    DC_ROUTINE(0x1a5fe0, "RequestCheck__11CEditGroundFv", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1a6008: goto L1a6008;
        case 0x1a6018: goto L1a6018;
        case 0x1a6054: goto L1a6054;
        case 0x1a6108: goto L1a6108;
        case 0x1a6120: goto L1a6120;
        case 0x1a6138: goto L1a6138;
        case 0x1a6150: goto L1a6150;
        case 0x1a6168: goto L1a6168;
        case 0x1a618c: goto L1a618c;
        case 0x1a6174: goto L1a6174;
        default: break;
        }
        call.open(0x1890, saves);
        r[17] = r[4];
        r[4].ud[0] = sx(call.sp() + 0x30);
        r[5] = {};
        r[6].ud[0] = 0x1800;
        if (call.callGuest(8, 0x103568, 0x1a6008)) // memset
            return;
    L1a6008:
        r[7].ud[0] = sx(r[17].uw[0] + 0x30);
        r[16] = {};
        goto L1a603c;
        for (;;)
        {
        L1a6018:
            r[4].ud[0] = sx(r[16].uw[0] << 2);
            DC_ELEMENT(RequestCheckFrame, counts, call.ram, (r[4].uw[0] + call.sp()) + 0x1830) = 0;
            r[1].ud[0] = sx(r[17].uw[0] + 0x10000u);
            r[3].ud[0] = sx(r[4].uw[0] + DC_MEMBER(CEditGround, partsInfo, call.ram, r[1].uw[0] + 0x5030));
            word(call, r[3].uw[0] + 0x4) = 0;
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1a603c:
            r[3].ud[0] = sd(r[16].ud[0]) < 24 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1a6018))
                return;
        }
        r[16] = {};
        goto L1a60a8;
        for (;;)
        {
        L1a6054:
            r[3].ud[0] = sx(DC_FIELD(CMapParts, index, call.ram, r[7].uw[0]));
            if (sd(r[3].ud[0]) >= 0)
            {
                r[4].ud[0] = sx(DC_FIELD(CMapParts, partsNo, call.ram, r[7].uw[0]));
                if (sd(r[4].ud[0]) >= 0)
                {
                    r[1].ud[0] = sd(r[4].ud[0]) < 24 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        r[6].ud[0] = sx((r[4].uw[0] << 8) + call.sp());
                        r[5].ud[0] = sx((r[4].uw[0] << 2) + call.sp());
                        r[4].ud[0] = sx(DC_ELEMENT(RequestCheckFrame, counts, call.ram, r[5].uw[0] + 0x1830));
                        DC_ELEMENT(RequestCheckFrame, counts, call.ram, r[5].uw[0] + 0x1830) = r[4].uw[0] + 0x1;
                        r[3].ud[0] = sx((r[4].uw[0] << 2) + r[6].uw[0]);
                        DC_ELEMENT(RequestCheckFrame, partsByNo, call.ram, r[3].uw[0] + 0x30) = r[7].uw[0];
                    }
                }
            }
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
            r[7].ud[0] = sx(r[7].uw[0] + 0x2a0);
        L1a60a8:
            r[3].ud[0] = sd(r[16].ud[0]) < 128 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1a6054))
                return;
        }
        r[4].ud[0] = sx(DC_FIELD(CEditGround, town, call.ram, r[17].uw[0]));
        r[3].ud[0] = 4;
        if (r[4].ud[0] != r[3].ud[0])
        {
            r[3].ud[0] = 3;
            if (r[4].ud[0] != r[3].ud[0])
            {
                r[3].ud[0] = 2;
                if (r[4].ud[0] != r[3].ud[0])
                {
                    r[3].ud[0] = 1;
                    if (r[4].ud[0] != r[3].ud[0])
                    {
                        if (r[4].ud[0] != 0)
                        {
                            goto L1a6168;
                        }
                        r[4] = r[17];
                        r[5].ud[0] = sx(call.sp() + 0x30);
                        if (call.callGuest(8, 0x1a69c0, 0x1a6108)) // CEditGround::NornRequest
                            return;
                    L1a6108:
                        goto L1a6168;
                    }
                    r[4] = r[17];
                    r[5].ud[0] = sx(call.sp() + 0x30);
                    if (call.callGuest(8, 0x1a6d90, 0x1a6120)) // CEditGround::MatatagiRequest
                        return;
                L1a6120:
                    goto L1a6168;
                }
                r[4] = r[17];
                r[5].ud[0] = sx(call.sp() + 0x30);
                if (call.callGuest(8, 0x1a73f0, 0x1a6138)) // CEditGround::QueensRequest
                    return;
            L1a6138:
                goto L1a6168;
            }
            r[4] = r[17];
            r[5].ud[0] = sx(call.sp() + 0x30);
            if (call.callGuest(8, 0x1a7920, 0x1a6150)) // CEditGround::MuskaRequest
                return;
        L1a6150:
        }
        else
        {
            r[4] = r[17];
            r[5].ud[0] = sx(call.sp() + 0x30);
            if (call.callGuest(8, 0x1a7f40, 0x1a6168)) // CEditGround::YellowRequest
                return;
        }
    L1a6168:
        r[16] = {};
        goto L1a61b0;
        for (;;)
        {
        L1a6174:
            r[1].ud[0] = sx(r[17].uw[0] + 0x10000u);
            r[4].ud[0] = sx(DC_MEMBER(CEditGround, partsInfo, call.ram, r[1].uw[0] + 0x5030));
            r[5] = r[16];
            if (call.callGuest(8, 0x19a020, 0x1a618c)) // CEditPartsInfo::CheckComplete
                return;
        L1a618c:
            if (r[2].ud[0] == 0)
            {
                r[1].ud[0] = sx(r[17].uw[0] + 0x10000u);
                r[4].ud[0] = sx(DC_MEMBER(CEditGround, partsInfo, call.ram, r[1].uw[0] + 0x5030));
                r[3].ud[0] = sx((r[16].uw[0] << 2) + r[4].uw[0]);
                DC_ELEMENT(EditPartsInfo, requests, call.ram, r[3].uw[0] + 0x4) = 0;
            }
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1a61b0:
            r[3].ud[0] = sd(r[16].ud[0]) < 24 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1a6174))
                return;
        }
    out:
        call.close(0x1890, saves);
    }
    DC_RESUMES(0x1a5fe0, 0x1a6008, 0x1a6018, 0x1a6054, 0x1a6108, 0x1a6120, 0x1a6138, 0x1a6150, 0x1a6168, 0x1a618c,
               0x1a6174);

    // CEditGround::MatatagiRequest(CMapParts (**)[64]): it calls CEditArea::ChainWorkClear, CEditArea::CheckRiverChain,
    // CEditGround::CheckPartsRect, CEditGround::GetRectParts, CEditArea::GetPartsRect, CMapParts::GetPosition,
    // CEditGround::GetAlt_i.
    DC_FUNCTION(0x1a6d90, "MatatagiRequest__11CEditGroundFPA64_P9CMapParts", void, CEditGround_MatatagiRequest, (Pointer<CEditGround> self, Pointer<MapPartsRow> a1, int a2))
    {
        Frame<0x8e0> frame;
        int areas, riverChain, n, partsRect, i, i2, parts, n2, areaNo, parts2;
        int parts3, partsRect2, i3, i4, parts22, n3, partsNo;
        Pointer<EditPartsInfo>(self->partsInfo)->goalCount = 10;
        areas = self->areas[0];
        if (!areas)
            return;
        if (!self->areas[1])
            return;
        if (!self->areas[2])
            return;
        CEditArea_ChainWorkClear(areas);
        riverChain = CEditArea_CheckRiverChain(self->areas[0], 5, 0, 2, 7);
        CEditArea_ChainWorkClear(self->areas[1]);
        n = riverChain & CEditArea_CheckRiverChain(self->areas[1], 3, 5, 11, 3);
        CEditArea_ChainWorkClear(self->areas[2]);
        if (n & CEditArea_CheckRiverChain(self->areas[2], 4, 0, 3, 7))
            Pointer<EditPartsInfo>(self->partsInfo)->requests[16] = 1;
        if (a1->parts[0])
        {
            Pointer<IntRect>(frame + 0x8b0)->x = 0;
            Member(IntRect, y, frame + 0x8b4) = 0;
            Member(IntRect, w, frame + 0x8b8) = Float(Float::raw(0x4)).bits;
            Member(IntRect, h, frame + 0x8bc) = Float(Float::raw(0x1)).bits;
            if (CEditGround_CheckPartsRect(self, 0, 0, frame + 0x8b0))
                Pointer<EditPartsInfo>(self->partsInfo)->requests[0] = 1;
            Pointer<IntRect>(frame + 0x8c0)->x = 0;
            Member(IntRect, y, frame + 0x8c4) = Float(Float::raw(0x5)).bits;
            Member(IntRect, w, frame + 0x8c8) = Float(Float::raw(0x1)).bits;
            Member(IntRect, h, frame + 0x8cc) = Float(Float::raw(0x1)).bits;
            if (CEditGround_CheckPartsRect(self, 0, 1, frame + 0x8c0))
                Pointer<EditPartsInfo>(self->partsInfo)->requests[0] = 1;
        }
        if (a1->parts[64])
        {
            Member(IntRect, h, frame + 0x44c) = 0;
            Member(IntRect, w, frame + 0x448) = 0;
            Member(IntRect, y, frame + 0x444) = 0;
            Pointer<IntRect>(frame + 0x440)->x = 0;
            CEditGround_GetRectParts(self, frame + 0x440, a1->parts[64], 1);
            partsRect = CEditArea_GetPartsRect(self->areas[int(Pointer<CMapParts>(a1->parts[64])->areaNo)], frame + 0x440, frame + 0x40, 256);
            i = 0;
            i2 = 0;
            for (;;)
            {
                if (i2 >= partsRect)
                    goto L1;
                loopTurned();
                parts = Pointer<MatatagiRequestFrame>(frame + 0)->parts[i2];
                n2 = parts * 7;
                if (Member(CMapParts, partsNo, uint32_t(n2 * 96 + self.address + 288)) == 15)
                    i++;
                if (i >= 4)
                    break;
                i2++;
            }
            Pointer<EditPartsInfo>(self->partsInfo)->requests[1] = 1;
        }
    L1:
        if (a1->parts[128])
        {
            Member(IntRect, h, frame + 0x45c) = 0;
            Member(IntRect, w, frame + 0x458) = 0;
            Member(IntRect, y, frame + 0x454) = 0;
            Pointer<IntRect>(frame + 0x450)->x = 0;
            CEditGround_GetRectParts(self, frame + 0x450, a1->parts[128], 3);
            areaNo = Pointer<CMapParts>(a1->parts[128])->areaNo;
            if (CEditGround_CheckPartsRect(self, 11, areaNo, frame + 0x450))
                Pointer<EditPartsInfo>(self->partsInfo)->requests[2] = 1;
            if (CEditGround_CheckPartsRect(self, 12, areaNo, frame + 0x450))
                Pointer<EditPartsInfo>(self->partsInfo)->requests[2] = 1;
            if (CEditGround_CheckPartsRect(self, 13, areaNo, frame + 0x450))
                Pointer<EditPartsInfo>(self->partsInfo)->requests[2] = 1;
        }
        if (a1->parts[192])
        {
            Member(IntRect, h, frame + 0x46c) = 0;
            Member(IntRect, w, frame + 0x468) = 0;
            Member(IntRect, y, frame + 0x464) = 0;
            Pointer<IntRect>(frame + 0x460)->x = 0;
            CEditGround_GetRectParts(self, frame + 0x460, a1->parts[192], 4);
            if (CEditGround_CheckPartsRect(self, 14, Pointer<CMapParts>(a1->parts[192])->areaNo, frame + 0x460))
                Pointer<EditPartsInfo>(self->partsInfo)->requests[3] = 1;
        }
        if (a1->parts[256])
        {
            Pointer<IntRect>(frame + 0x8d0)->x = 0;
            Member(IntRect, y, frame + 0x8d4) = Float(Float::raw(0x5)).bits;
            Member(IntRect, w, frame + 0x8d8) = Float(Float::raw(0x7)).bits;
            Member(IntRect, h, frame + 0x8dc) = Float(Float::raw(0x3)).bits;
            if (CEditGround_CheckPartsRect(self, 4, 2, frame + 0x8d0))
                Pointer<EditPartsInfo>(self->partsInfo)->requests[4] = 1;
        }
        parts2 = a1->parts[320];
        if (parts2)
        {
            CMapParts_GetPosition(parts2, frame + 0x470);
            if (CEditGround_GetAlt_i(self, asFloat(Pointer<FVector>(frame + 0x470)->x), asFloat(Member(FVector, y, frame + 0x474)), asFloat(Member(FVector, z, frame + 0x478))) > 0)
                Pointer<EditPartsInfo>(self->partsInfo)->requests[5] = 1;
        }
        if (a1->parts[384] && a1->parts[192])
        {
            Member(IntRect, h, frame + 0x48c) = 0;
            Member(IntRect, w, frame + 0x488) = 0;
            Member(IntRect, y, frame + 0x484) = 0;
            Pointer<IntRect>(frame + 0x480)->x = 0;
            CEditGround_GetRectParts(self, frame + 0x480, a1->parts[192], 3);
            if (CEditGround_CheckPartsRect(self, 6, Pointer<CMapParts>(a1->parts[192])->areaNo, frame + 0x480))
                Pointer<EditPartsInfo>(self->partsInfo)->requests[6] = 1;
        }
        parts3 = a1->parts[448];
        if (parts3)
        {
            CMapParts_GetPosition(parts3, frame + 0x490);
            if (CEditGround_GetAlt_i(self, asFloat(Pointer<FVector>(frame + 0x490)->x), asFloat(Member(FVector, y, frame + 0x494)), asFloat(Member(FVector, z, frame + 0x498))) > 0)
                Pointer<EditPartsInfo>(self->partsInfo)->requests[7] = 1;
        }
        if (!a1->parts[896])
            return;
        Member(IntRect, h, frame + 0x8ac) = 0;
        Member(IntRect, w, frame + 0x8a8) = 0;
        Member(IntRect, y, frame + 0x8a4) = 0;
        Pointer<IntRect>(frame + 0x8a0)->x = 0;
        CEditGround_GetRectParts(self, frame + 0x8a0, a1->parts[896], 1);
        partsRect2 = CEditArea_GetPartsRect(self->areas[int(Pointer<CMapParts>(a1->parts[896])->areaNo)], frame + 0x8a0, frame + 0x4a0, 256);
        i3 = 0;
        i4 = 0;
        for (;;)
        {
            if (i4 >= partsRect2)
                return;
            loopTurned();
            parts22 = Pointer<MatatagiRequestFrame>(frame + 0)->parts2[i4];
            n3 = parts22 * 7;
            partsNo = Member(CMapParts, partsNo, uint32_t(n3 * 96 + self.address + 288));
            if (partsNo == 16)
                i3++;
            if (partsNo == 17)
                i3++;
            if (partsNo == 11)
                i3++;
            if (partsNo == 12)
                i3++;
            if (partsNo == 13)
                i3++;
            if (i3 >= 14)
            {
                Pointer<EditPartsInfo>(self->partsInfo)->requests[14] = 1;
                return;
            }
            i4++;
        }
    }

    // CEditGround::QueensRequest(CMapParts (**)[64]): it calls CEditGround::CheckPartsRect, CEditGround::GetRectParts,
    // CMapParts::GetRotY.
    DC_FUNCTION(0x1a73f0, "QueensRequest__11CEditGroundFPA64_P9CMapParts", void, CEditGround_QueensRequest, (Pointer<CEditGround> self, Pointer<MapPartsRow> a1, int a2))
    {
        Frame<0xb0> frame;
        *Pointer<uint32_t>(self->partsInfo) = 10;
        if (!self->areas[0])
            return;
        if (!self->areas[1])
            return;
        if (!self->areas[2])
            return;
        if (a1->parts[0])
        {
            Pointer<IntRect>(frame + 0x90)->x = 0;
            Member(IntRect, y, frame + 0x94) = 0;
            Member(IntRect, w, frame + 0x98) = Float(Float::raw(0x1)).bits;
            Member(IntRect, h, frame + 0x9c) = Float(Float::raw(0x7)).bits;
            if (CEditGround_CheckPartsRect(self, 0, 1, frame + 0x90))
                Pointer<EditPartsInfo>(self->partsInfo)->requests[0] = 1;
            Pointer<IntRect>(frame + 0xa0)->x = 0;
            Member(IntRect, y, frame + 0xa4) = 0;
            Member(IntRect, w, frame + 0xa8) = Float(Float::raw(0x1)).bits;
            Member(IntRect, h, frame + 0xac) = Float(Float::raw(0x8)).bits;
            if (CEditGround_CheckPartsRect(self, 0, 2, frame + 0xa0))
                Pointer<EditPartsInfo>(self->partsInfo)->requests[0] = 1;
        }
        if (a1->parts[64] && a1->parts[640])
        {
            Member(IntRect, h, frame + 0x3c) = 0;
            Member(IntRect, w, frame + 0x38) = 0;
            Member(IntRect, y, frame + 0x34) = 0;
            Pointer<IntRect>(frame + 0x30)->x = 0;
            CEditGround_GetRectParts(self, frame + 0x30, a1->parts[640], 3);
            if (CEditGround_CheckPartsRect(self, 1, Pointer<CMapParts>(a1->parts[640])->areaNo, frame + 0x30))
                Pointer<EditPartsInfo>(self->partsInfo)->requests[1] = 1;
        }
        if (a1->parts[128] && a1->parts[512])
        {
            Member(IntRect, h, frame + 0x4c) = 0;
            Member(IntRect, w, frame + 0x48) = 0;
            Member(IntRect, y, frame + 0x44) = 0;
            Pointer<IntRect>(frame + 0x40)->x = 0;
            CEditGround_GetRectParts(self, frame + 0x40, a1->parts[512], 2);
            if (CEditGround_CheckPartsRect(self, 2, Pointer<CMapParts>(a1->parts[512])->areaNo, frame + 0x40))
                Pointer<EditPartsInfo>(self->partsInfo)->requests[2] = 1;
        }
        if (a1->parts[192] && a1->parts[64])
        {
            Member(IntRect, h, frame + 0x5c) = 0;
            Member(IntRect, w, frame + 0x58) = 0;
            Member(IntRect, y, frame + 0x54) = 0;
            Pointer<IntRect>(frame + 0x50)->x = 0;
            CEditGround_GetRectParts(self, frame + 0x50, a1->parts[64], 2);
            if (CEditGround_CheckPartsRect(self, 3, Pointer<CMapParts>(a1->parts[64])->areaNo, frame + 0x50))
                Pointer<EditPartsInfo>(self->partsInfo)->requests[3] = 1;
        }
        Pointer<CMapParts> parts(a1->parts[256]);
        if (parts)
        {
            Pointer<CMapParts> parts2(a1->parts[576]);
            if (!parts2)
                Pointer<EditPartsInfo>(self->partsInfo)->requests[4] = 1;
            else if (parts->areaNo != parts2->areaNo)
                Pointer<EditPartsInfo>(self->partsInfo)->requests[4] = 1;
        }
        int parts3 = a1->parts[320];
        if (parts3 && !CMapParts_GetRotY(parts3))
            Pointer<EditPartsInfo>(self->partsInfo)->requests[5] = 1;
        int parts4 = a1->parts[384];
        if (parts4 && a1->parts[704] && CMapParts_GetRotY(parts4) == -1)
        {
            Member(IntRect, h, frame + 0x6c) = 0;
            Member(IntRect, w, frame + 0x68) = 0;
            Member(IntRect, y, frame + 0x64) = 0;
            Pointer<IntRect>(frame + 0x60)->x = 0;
            CEditGround_GetRectParts(self, frame + 0x60, a1->parts[704], 3);
            if (CEditGround_CheckPartsRect(self, 6, Pointer<CMapParts>(a1->parts[704])->areaNo, frame + 0x60))
                Pointer<EditPartsInfo>(self->partsInfo)->requests[6] = 1;
        }
        Pointer<CMapParts> parts5(a1->parts[448]);
        if (parts5 && !parts5->areaNo)
            Pointer<EditPartsInfo>(self->partsInfo)->requests[7] = 1;
        if (a1->parts[512])
        {
            Member(IntRect, h, frame + 0x7c) = 0;
            Member(IntRect, w, frame + 0x78) = 0;
            Member(IntRect, y, frame + 0x74) = 0;
            Pointer<IntRect>(frame + 0x70)->x = 0;
            CEditGround_GetRectParts2(self, frame + 0x70, a1->parts[512], 0, 3);
            if (CEditGround_CheckPartsRect(self, 13, Pointer<CMapParts>(a1->parts[512])->areaNo, frame + 0x70))
                Pointer<EditPartsInfo>(self->partsInfo)->requests[8] = 1;
        }
        if (!a1->parts[576])
            return;
        if (!a1->parts[512])
            return;
        Member(IntRect, h, frame + 0x8c) = 0;
        Member(IntRect, w, frame + 0x88) = 0;
        Member(IntRect, y, frame + 0x84) = 0;
        Pointer<IntRect>(frame + 0x80)->x = 0;
        CEditGround_GetRectParts(self, frame + 0x80, a1->parts[512], 1);
        if (!CEditGround_CheckPartsRect(self, 9, Pointer<CMapParts>(a1->parts[512])->areaNo, frame + 0x80))
            return;
        Pointer<EditPartsInfo>(self->partsInfo)->requests[9] = 1;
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
        return uint32_t(i ^ rotY) < 1;
    }

    // CEditArea::GetGrid(CVector3<f> *, float, float, float): it calls CEditArea::GetPos.
    DC_FUNCTION(0x16ec90, "GetGrid__9CEditAreaFP11CVector3<f>fff", void, CEditArea_GetGrid, (int self, int a1, Float a2, Float a3, Float a4))
    {
        Frame<0x40> frame;
        CEditArea_GetPos(self, frame + 0x30, a2, a3, a4);
        CEditArea_GetPos2(self, a1, Pointer<IntVector>(frame + 0x30)->x, Member(IntVector, y, frame + 0x34), Member(IntVector, z, frame + 0x38));
    }

    // CEditArea::PickUpPoly(CCPoly *, CRect<i>): it calls CEditArea::GetCode, CEditArea::GetPos, memset,
    // sceVu0CopyVector.
    DC_FUNCTION(0x16f730, "PickUpPoly__9CEditAreaFP6CCPoly8CRect<i>", int, CEditArea_PickUpPoly, (Pointer<CEditArea> self, int a1, int a2))
    {
        Frame<0x120> frame;
        Pointer<CollisionPoly> collisionPoly(a1);
        *Pointer<Quad>(frame + 0xa0) = *Pointer<Quad>(a2);
        int i = 0;
        int x = Member(PickUpPolyFrame, area.x, frame + 0xa0);
        Float f;
        int n;
        int n2;
        Pointer<FVector> fVector;
        Float unitSize;
        Float unitSize2;
        Float f2;
        int n3;
        Float unitSize3;
        Float unitSize4;
        int n4;
        Float attr44;
        Float word48;
        Float word4C;
        int n5;
        Float attr442;
        Float word482;
        Float word4C2;
        for (;;)
        {
            if (x >= int(Member(PickUpPolyFrame, area.x, frame + 0xa0) + Member(PickUpPolyFrame, area.w, frame + 0xa8)))
                return i;
            loopTurned();
            int y = Member(PickUpPolyFrame, area.y, frame + 0xa4);
            for (int i2 = y; turn(i2 < int(y + Member(PickUpPolyFrame, area.h, frame + 0xac))); i2++)
            {
                if (x >= 0 && x < int(self->width) && i2 >= 0 && i2 < int(self->height) && CEditArea_GetCode(self, x, i2) != 129)
                {
                    CEditArea_GetPos2(self, frame + 0xb0, x, 0, i2);
                    memset(frame + 0x110, 0, 16);
                    *Pointer<uint16_t>(frame + 0x112) = *Pointer<uint16_t>((self->mapNo << 2) + 0x266ed0);
                    f = asFloat(*Pointer<uint32_t>(0x2a18bc));
                    Pointer<FVector>(frame + 0xc0)->x = (asFloat(Pointer<FVector3>(frame + 0xb0)->x) - f * asFloat(self->unitSize)).bits;
                    Member(FVector, y, frame + 0xc4) = Member(FVector3, y, frame + 0xb4);
                    Member(FVector, z, frame + 0xc8) = (asFloat(Member(FVector3, z, frame + 0xb8)) - f * asFloat(self->unitSize)).bits;
                    Member(FVector, w, frame + 0xcc) = Float(1.0f).bits;
                    n = frame + 0xd0;
                    sceVu0CopyVector(n, frame + 0xc0);
                    n2 = frame + 0xe0;
                    sceVu0CopyVector(n2, frame + 0xc0);
                    fVector = Pointer<FVector>(frame + 0xf0);
                    sceVu0CopyVector(fVector.address, frame + 0xc0);
                    unitSize = asFloat(self->unitSize);
                    *Pointer<uint32_t>(n) = (asFloat(*Pointer<uint32_t>(0x2a1908)) * unitSize + (asFloat(Pointer<FVector>(frame + 0xc0)->x) + unitSize)).bits;
                    unitSize2 = asFloat(self->unitSize);
                    f2 = asFloat(*Pointer<uint32_t>(0x2a1908));
                    n3 = frame + 0xc8;
                    Member(FVector, z, frame + 0xe8) = (f2 * unitSize2 + (asFloat(Member(FVector, z, uint32_t(n3))) + unitSize2)).bits;
                    unitSize3 = asFloat(self->unitSize);
                    fVector->x = (f2 * unitSize3 + (asFloat(Pointer<FVector>(frame + 0xc0)->x) + unitSize3)).bits;
                    unitSize4 = asFloat(self->unitSize);
                    Member(FVector, z, frame + 0xf8) = (asFloat(*Pointer<uint32_t>(0x2a1908)) * unitSize4 + (asFloat(Member(FVector, z, uint32_t(n3))) + unitSize4)).bits;
                    Pointer<FVector>(frame + 0x100)->x = 0;
                    Member(FVector, y, frame + 0x104) = Float(1.0f).bits;
                    Member(FVector, z, frame + 0x108) = 0;
                    Member(FVector, w, frame + 0x10c) = 0;
                    sceVu0CopyVector(collisionPoly.address, frame + 0xc0);
                    sceVu0CopyVector(collisionPoly.address + 16, n);
                    sceVu0CopyVector(collisionPoly.address + 32, n2);
                    sceVu0CopyVector(collisionPoly.address + 48, frame + 0x100);
                    n4 = frame + 0x110;
                    attr44 = asFloat(Member(PickUpPolyFrame, attr44, uint32_t(n4 + 4)));
                    word48 = asFloat(Member(PickUpPolyFrame, word48, uint32_t(n4 + 8)));
                    word4C = asFloat(Member(PickUpPolyFrame, word4C, uint32_t(n4 + 12)));
                    collisionPoly->attr40 = Member(PickUpPolyFrame, attr40, uint32_t(n4));
                    collisionPoly->attr44 = attr44.bits;
                    collisionPoly->word48 = word48.bits;
                    collisionPoly->word4C = word4C.bits;
                    sceVu0CopyVector(collisionPoly.address + 80, n2);
                    sceVu0CopyVector(collisionPoly.address + 96, n);
                    sceVu0CopyVector(collisionPoly.address + 112, fVector.address);
                    sceVu0CopyVector(collisionPoly.address + 128, frame + 0x100);
                    n5 = frame + 0x110;
                    attr442 = asFloat(Member(PickUpPolyFrame, attr44, uint32_t(n5 + 4)));
                    word482 = asFloat(Member(PickUpPolyFrame, word48, uint32_t(n5 + 8)));
                    word4C2 = asFloat(Member(PickUpPolyFrame, word4C, uint32_t(n5 + 12)));
                    Pointer<CollisionPoly>(collisionPoly.address + 80)->attr40 = Member(PickUpPolyFrame, attr40, uint32_t(n5));
                    Pointer<CollisionPoly>(collisionPoly.address + 80)->attr44 = attr442.bits;
                    Pointer<CollisionPoly>(collisionPoly.address + 80)->word48 = word482.bits;
                    Pointer<CollisionPoly>(collisionPoly.address + 80)->word4C = word4C2.bits;
                    collisionPoly = Pointer<CollisionPoly>(collisionPoly.address + 160);
                    i += 2;
                }
            }
            x++;
        }
    }

    // CEditGround::CheckPartsRect(int, int, CRect<i> &): it calls CEditArea::GetPartsRect.
    DC_FUNCTION(0x1a61e0, "CheckPartsRect__11CEditGroundFiiR8CRect<i>", int, CEditGround_CheckPartsRect, (Pointer<CEditGround> self, int a1, int a2, int a3))
    {
        Frame<0x430> frame;
        if (a2 < 0 || a2 >= 4)
            return 0;
        int areas = self->areas[a2];
        if (!areas)
            return 0;
        int partsRect = CEditArea_GetPartsRect(areas, a3, frame + 0x30, 256);
        int i = 0;
        for (;;)
        {
            if (i >= partsRect)
                return 0;
            loopTurned();
            int parts = Pointer<CheckPartsRectFrame>(frame + 0)->parts[i];
            int n = parts * 7;
            if (Member(CMapParts, partsNo, uint32_t(n * 96 + self.address + 288)) == a1)
                return 1;
            i++;
        }
    }

    // CEditGround::GetRectParts(CRect<i> *, CMapParts *, int): it calls CMapParts::GetPosition,
    // CEditGround::GetAreaCode, CEditArea::GetPos, CMapParts::GetWidth, CMapParts::GetHeight.
    DC_FUNCTION(0x1a62c0, "GetRectParts__11CEditGroundFP8CRect<i>P9CMapPartsi", void, CEditGround_GetRectParts, (Pointer<CEditGround> self, Pointer<IntRect> a1, int a2, int a3))
    {
        Frame<0xa0> frame;
        *Pointer<uint32_t>(frame + 0x90) = 0;
        *Pointer<uint32_t>(frame + 0x94) = 0;
        *Pointer<uint32_t>(frame + 0x98) = 0;
        *Pointer<uint32_t>(frame + 0x9c) = 0;
        *Pointer<Quad>(a1.address) = *Pointer<Quad>(frame + 0x90);
        if (!a2)
            return;
        CMapParts_GetPosition(a2, frame + 0x70);
        int n = frame + 0x74;
        int n2 = frame + 0x78;
        int areaCode = CEditGround_GetAreaCode(self, asFloat(Pointer<FVector>(frame + 0x70)->x), asFloat(Member(FVector, y, uint32_t(n))), asFloat(Member(FVector, z, uint32_t(n2))));
        if (areaCode < 0)
            return;
        if (areaCode >= 4)
            return;
        int areas = self->areas[areaCode];
        if (!areas)
            return;
        CEditArea_GetPos(areas, frame + 0x80, asFloat(Pointer<FVector>(frame + 0x70)->x), asFloat(Member(FVector, y, uint32_t(n))), asFloat(Member(FVector, z, uint32_t(n2))));
        int width = CMapParts_GetWidth(a2);
        int height = CMapParts_GetHeight(a2);
        a1->x = Pointer<IntVector>(frame + 0x80)->x - (width >> 1) - a3;
        a1->y = Member(IntVector, z, frame + 0x88) - (height >> 1) - a3;
        int n3 = a3 << 1;
        a1->w = width + n3;
        a1->h = height + n3;
    }

    // CEditGround::GetRectParts(CRect<i> *, CMapParts *, int, int): it calls CMapParts::GetPosition,
    // CEditGround::GetAreaCode, CEditArea::GetPos, CMapParts::GetRotY, CMapParts::SetRotY, CMapParts::GetWidth,
    // CMapParts::GetHeight.
    DC_ROUTINE(0x1a6410, "GetRectParts__11CEditGroundFP8CRect<i>P9CMapPartsii", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
                                                                    {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1a6484: goto L1a6484;
        case 0x1a64a4: goto L1a64a4;
        case 0x1a64ec: goto L1a64ec;
        case 0x1a64f8: goto L1a64f8;
        case 0x1a650c: goto L1a650c;
        case 0x1a6518: goto L1a6518;
        case 0x1a6528: goto L1a6528;
        case 0x1a653c: goto L1a653c;
        case 0x1a6670: goto L1a6670;
        default: break;
        }
        call.open(0xf0, saves);
        r[17] = r[4];
        r[23] = r[5];
        r[22] = r[6];
        r[21] = r[7];
        r[20] = r[8];
        DC_MEMBER(GetRectPartsFrame, empty.x, call.ram, call.sp() + 0xe0) = 0;
        DC_MEMBER(GetRectPartsFrame, empty.y, call.ram, call.sp() + 0xe4) = 0;
        DC_MEMBER(GetRectPartsFrame, empty.w, call.ram, call.sp() + 0xe8) = 0;
        DC_MEMBER(GetRectPartsFrame, empty.h, call.ram, call.sp() + 0xec) = 0;
        r[3].ud[0] = sx(call.sp() + 0xe0);
        lq(call.ram, r[3].uw[0], &r[3]);
        sq(call.ram, r[5].uw[0], &r[3]);
        if (r[22].ud[0] != 0)
        {
            r[4] = r[22];
            r[5].ud[0] = sx(call.sp() + 0xc0);
            if (call.callGuest(8, 0x19a7b0, 0x1a6484)) // CMapParts::GetPosition
                return;
        L1a6484:
            r[16].ud[0] = sx(call.sp() + 0xc4);
            r[18].ud[0] = sx(call.sp() + 0xc8);
            r[4] = r[17];
            f[12] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0xc0);
            f[13] = DC_MEMBER(FVector, y, call.ram, r[16].uw[0]);
            f[14] = DC_MEMBER(FVector, z, call.ram, r[18].uw[0]);
            if (call.callGuest(8, 0x1a16b0, 0x1a64a4)) // CEditGround::GetAreaCode
                return;
        L1a64a4:
            if (sd(r[2].ud[0]) < 0)
                goto L1a64b8;
            r[3].ud[0] = sd(r[2].ud[0]) < 4 ? 1 : 0;
            if (r[3].ud[0] == 0)
            {
            L1a64b8:
                goto L1a6714;
            }
            r[3].ud[0] = sx((r[2].uw[0] << 2) + r[17].uw[0]);
            r[4].ud[0] = sx(DC_ELEMENT(CEditGround, areas, call.ram, r[3].uw[0] + 0x4));
            if (r[4].ud[0] != 0)
            {
                r[5].ud[0] = sx(call.sp() + 0xd0);
                f[12] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0xc0);
                f[13] = DC_MEMBER(FVector, y, call.ram, r[16].uw[0]);
                f[14] = DC_MEMBER(FVector, z, call.ram, r[18].uw[0]);
                if (call.callGuest(8, 0x16d880, 0x1a64ec)) // CEditArea::GetPos
                    return;
            L1a64ec:
                r[4] = r[22];
                if (call.callGuest(8, 0x19a8b0, 0x1a64f8)) // CMapParts::GetRotY
                    return;
            L1a64f8:
                r[17] = r[2];
                r[4] = r[22];
                r[5] = {};
                if (call.callGuest(8, 0x19a850, 0x1a650c)) // CMapParts::SetRotY
                    return;
            L1a650c:
                r[4] = r[22];
                if (call.callGuest(8, 0x19aa20, 0x1a6518)) // CMapParts::GetWidth
                    return;
            L1a6518:
                DC_MEMBER(GetRectPartsFrame, width, call.ram, call.sp() + 0xac) = r[2].uw[0];
                r[4] = r[22];
                if (call.callGuest(8, 0x19aa80, 0x1a6528)) // CMapParts::GetHeight
                    return;
            L1a6528:
                r[16] = r[2];
                r[4] = r[22];
                r[5] = r[17];
                if (call.callGuest(8, 0x19a850, 0x1a653c)) // CMapParts::SetRotY
                    return;
            L1a653c:
                r[21].ud[0] = sx(r[21].uw[0] - static_cast<uint32_t>(static_cast<int32_t>(DC_MEMBER(GetRectPartsFrame, width, call.ram, call.sp() + 0xac)) >> 1));
                r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[16].uw[0]) >> 1));
                r[20].ud[0] = sx(r[20].uw[0] - r[2].uw[0]);
                r[18] = {};
                r[19] = {};
                r[2].ud[0] = sx(DC_MEMBER(GetRectPartsFrame, width, call.ram, call.sp() + 0xac));
                r[4].ud[0] = r[2].ud[0] & 0x1;
                if (sd(r[2].ud[0]) < 0)
                {
                    if (r[4].ud[0] != 0)
                    {
                        r[4].ud[0] = sx(r[4].uw[0] - 0x2);
                    }
                }
                r[2].ud[0] = 1;
                if (r[4].ud[0] == r[2].ud[0])
                {
                    r[2].ud[0] = r[16].ud[0] & 0x1;
                    if (sd(r[16].ud[0]) < 0)
                    {
                        if (r[2].ud[0] != 0)
                        {
                            r[2].ud[0] = sx(r[2].uw[0] - 0x2);
                        }
                    }
                    if (r[2].ud[0] == 0)
                    {
                        r[2].ud[0] = sx(0xffffffff);
                        if (r[17].ud[0] == r[2].ud[0])
                        {
                            r[18] = r[2];
                        }
                        r[2].ud[0] = 2;
                        if (r[17].ud[0] == r[2].ud[0])
                        {
                            r[19].ud[0] = sx(0xffffffff);
                        }
                    }
                }
                if (r[4].ud[0] == 0)
                {
                    r[3].ud[0] = r[16].ud[0] & 0x1;
                    if (sd(r[16].ud[0]) < 0)
                    {
                        if (r[3].ud[0] != 0)
                        {
                            r[3].ud[0] = sx(r[3].uw[0] - 0x2);
                        }
                    }
                    r[2].ud[0] = 1;
                    if (r[3].ud[0] == r[2].ud[0])
                    {
                        if (r[17].ud[0] == r[2].ud[0])
                        {
                            r[19].ud[0] = sx(0xffffffff);
                        }
                        r[2].ud[0] = 2;
                        if (r[17].ud[0] == r[2].ud[0])
                        {
                            r[18].ud[0] = sx(0xffffffff);
                        }
                    }
                }
                if (r[4].ud[0] == 0)
                {
                    r[2].ud[0] = r[16].ud[0] & 0x1;
                    if (sd(r[16].ud[0]) < 0)
                    {
                        if (r[2].ud[0] != 0)
                        {
                            r[2].ud[0] = sx(r[2].uw[0] - 0x2);
                        }
                    }
                    if (r[2].ud[0] == 0)
                    {
                        r[2].ud[0] = sx(0xffffffff);
                        if (r[17].ud[0] == r[2].ud[0])
                        {
                            r[18] = r[2];
                        }
                        r[2].ud[0] = 1;
                        if (r[17].ud[0] == r[2].ud[0])
                        {
                            r[19].ud[0] = sx(0xffffffff);
                        }
                        r[2].ud[0] = 2;
                        if (r[17].ud[0] == r[2].ud[0])
                        {
                            r[18].ud[0] = sx(0xffffffff);
                            r[19] = r[18];
                        }
                    }
                }
                r[4] = r[22];
                if (call.callGuest(8, 0x19a8b0, 0x1a6670)) // CMapParts::GetRotY
                    return;
            L1a6670:
                r[3].ud[0] = sx(0xffffffff);
                if (r[2].ud[0] != r[3].ud[0])
                {
                    r[3].ud[0] = 2;
                    if (r[2].ud[0] != r[3].ud[0])
                    {
                        r[3].ud[0] = 1;
                        if (r[2].ud[0] != r[3].ud[0])
                        {
                            if (r[2].ud[0] != 0)
                            {
                                goto L1a66e4;
                            }
                            DC_MEMBER(GetRectPartsFrame, offsetX, call.ram, call.sp() + 0xb0) = r[21].uw[0];
                            r[30] = r[20];
                            goto L1a66e4;
                        }
                        DC_MEMBER(GetRectPartsFrame, offsetX, call.ram, call.sp() + 0xb0) = r[20].uw[0];
                        r[30].ud[0] = sx(0 - r[21].uw[0]);
                        goto L1a66e4;
                    }
                    r[3].ud[0] = sx(0 - r[21].uw[0]);
                    DC_MEMBER(GetRectPartsFrame, offsetX, call.ram, call.sp() + 0xb0) = r[3].uw[0];
                    r[30].ud[0] = sx(0 - r[20].uw[0]);
                }
                else
                {
                    r[3].ud[0] = sx(0 - r[20].uw[0]);
                    DC_MEMBER(GetRectPartsFrame, offsetX, call.ram, call.sp() + 0xb0) = r[3].uw[0];
                    r[30] = r[21];
                }
            L1a66e4:
                r[4].ud[0] = sx(DC_MEMBER(IntVector, x, call.ram, call.sp() + 0xd0));
                DC_FIELD(IntRect, x, call.ram, r[23].uw[0]) = r[18].uw[0] + (r[4].uw[0] + DC_MEMBER(GetRectPartsFrame, offsetX, call.ram, call.sp() + 0xb0));
                DC_FIELD(IntRect, y, call.ram, r[23].uw[0]) = r[19].uw[0] + (DC_MEMBER(IntVector, z, call.ram, call.sp() + 0xd8) + r[30].uw[0]);
                r[3].ud[0] = 1;
                DC_FIELD(IntRect, w, call.ram, r[23].uw[0]) = r[3].uw[0];
                DC_FIELD(IntRect, h, call.ram, r[23].uw[0]) = r[3].uw[0];
            }
        }
    L1a6714:
    out:
        call.close(0xf0, saves);
    }
    DC_RESUMES(0x1a6410, 0x1a6484, 0x1a64a4, 0x1a64ec, 0x1a64f8, 0x1a650c, 0x1a6518, 0x1a6528, 0x1a653c, 0x1a6670);

    // CEditGround::GetRectDirParts(CRect<i> *, CMapParts *, int, int): it calls CMapParts::GetPosition,
    // CEditGround::GetAreaCode, CEditArea::GetPos, CMapParts::GetWidth, CMapParts::GetHeight, CMapParts::GetRotY.
    DC_FUNCTION(0x1a6750, "GetRectDirParts__11CEditGroundFP8CRect<i>P9CMapPartsii", void, CEditGround_GetRectDirParts, (Pointer<CEditGround> self, Pointer<IntRect> a1, int a2, int a3, int a4))
    {
        Frame<0xb0> frame;
        *Pointer<uint32_t>(frame + 0xa0) = 0;
        *Pointer<uint32_t>(frame + 0xa4) = 0;
        *Pointer<uint32_t>(frame + 0xa8) = 0;
        *Pointer<uint32_t>(frame + 0xac) = 0;
        *Pointer<Quad>(a1.address) = *Pointer<Quad>(frame + 0xa0);
        if (!a2)
            return;
        CMapParts_GetPosition(a2, frame + 0x80);
        int n = frame + 0x84;
        int n2 = frame + 0x88;
        int areaCode = CEditGround_GetAreaCode(self, asFloat(Pointer<FVector>(frame + 0x80)->x), asFloat(Member(FVector, y, uint32_t(n))), asFloat(Member(FVector, z, uint32_t(n2))));
        if (areaCode < 0)
            return;
        if (areaCode >= 4)
            return;
        int areas = self->areas[areaCode];
        if (!areas)
            return;
        CEditArea_GetPos(areas, frame + 0x90, asFloat(Pointer<FVector>(frame + 0x80)->x), asFloat(Member(FVector, y, uint32_t(n))), asFloat(Member(FVector, z, uint32_t(n2))));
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
                a1->x = Pointer<IntVector>(frame + 0x90)->x - (width >> 1) - a1->w;
                a1->y = Member(IntVector, z, frame + 0x98) - (height >> 1);
                return;
            }
            a1->x = width + (Pointer<IntVector>(frame + 0x90)->x - (width >> 1));
            a1->y = Member(IntVector, z, frame + 0x98) - (height >> 1);
            return;
        }
        a1->w = width;
        a1->h = a4;
        if (!i)
        {
            a1->x = Pointer<IntVector>(frame + 0x90)->x - (width >> 1);
            a1->y = Member(IntVector, z, frame + 0x98) - (height >> 1) - a1->h;
            return;
        }
        a1->x = Pointer<IntVector>(frame + 0x90)->x - (width >> 1);
        a1->y = height + (Member(IntVector, z, frame + 0x98) - (height >> 1));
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
        game_construct_array(self.address + 48, 0x19a960, 0, 672, 128);
        game_construct_array(self.address + 0x15040, 0x1a5ae0, 0, 944, 4);
        game_construct_array(self.address + 0x15f40, 0x19a960, 0, 672, 64);
        self->groundModelState = 0;
        self->peoplePoints[0] = 0;
        self->groundModel1 = 0;
        self->groundModel0 = 0;
        self->word20748 = Float(1.0f).bits;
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
