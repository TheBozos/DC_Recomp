// The town editor's part cursor (CEditGround::DrawPartsCursor): the part held drawn where it would go, the cursor
// eased towards it. A word it sets once (-1, never read) and its flag left guest RAM for the native world (world.h:
// partsCursor...); this routine is their only reader and writer.
#include "dc/decomp/ps2float.h"
#include "dc/decomp/functions.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"
#include "dc/decomp/world.h"

#include "bozo/recomp.h"
#include "bozo/runtime_api.h"

#include <cstdint>
#include <initializer_list>

namespace dc::game
{
    using namespace decomp;

    namespace
    {
        constexpr uint32_t kCopyVector = 0x121830, kGetArea = 0x1a16b0, kGetWidth = 0x19aa20, kGetHeight = 0x19aa80,
                           kCheckAreaRect = 0x16f140, kGridPos = 0x16d880, kCheckParts = 0x16f200,
                           kSearchPartsID = 0x16ebe0, kCheckDelete = 0x1a5b20, kPartsInfo = 0x199fd0,
                           kSnapPos = 0x16d920, kUnitSize = 0x170200, kGetColor = 0x12dd30, kGetMatrix = 0x12dcb0,
                           kSetColor = 0x12dd00, kSetMatrix = 0x12dc20, kCursorDraw = 0x1a5cb0, kSearchFrame = 0x128700,
                           kSetPos = 0x127ee0, kSetRot = 0x128dc0, kDraw = 0x12ed80;

        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }

        // f12-f14: the position at s1.
        void position(const Call &call)
        {
            const uint32_t p = call.ctx->r[17].uw[0];
            call.ctx->fu[12] = word(call, p), call.ctx->fu[13] = word(call, p + 4), call.ctx->fu[14] = word(call, p + 8);
        }

        // The editor's entry for part `index` (this + index * 0x1A0, as the original's shifts make it).
        uint32_t entry(const Call &call, int reg)
        {
            auto &r = call.ctx->r;
            r[2].ud[0] = sx(r[reg].uw[0] << 3);
            r[3].ud[0] = sx(r[2].uw[0] - r[reg].uw[0]);
            r[2].ud[0] = sx((r[3].uw[0] << 2) - r[3].uw[0]);
            return r[2].uw[0] << 5;
        }

        // An odd size: the position moved half a unit (GetUnitSize's in f0) along the axis at s1 + off.
        void halfUnit(const Call &call, uint32_t off)
        {
            auto &fu = call.ctx->fu;
            call.ctx->r[2].ud[0] = 0x3f000000;
            fu[1] = 0x3f000000;
            fu[1] = bozo::fmul(call.ctx, fu[1], fu[0]);
            fu[0] = word(call, call.ctx->r[17].uw[0] + off);
            fu[0] = bozo::fadd(call.ctx, fu[0], fu[1]);
            word(call, call.ctx->r[17].uw[0] + off) = fu[0];
        }

        // The cursor's axis at s0 + off eased towards the target's (sp + 0x1A0 + off): there when under 1, else an
        // eighth of the way.
        void ease(const Call &call, uint32_t off)
        {
            auto &fu = call.ctx->fu;
            auto &r = call.ctx->r;
            const uint32_t at = r[16].uw[0] + off;
            fu[3] = word(call, call.sp() + 0x1a0 + off);
            fu[0] = word(call, at);
            fu[2] = bozo::fsub(call.ctx, fu[3], fu[0]);
            fu[0] = 0;
            bozo::fcompare(call.ctx, bozo::ps2f::lt(fu[2], fu[0]));
            fu[1] = bozo::fcond(call.ctx) ? fu[2] ^ 0x80000000u : fu[2];
            r[3].ud[0] = 0x3f800000;
            fu[0] = 0x3f800000;
            bozo::fcompare(call.ctx, bozo::ps2f::lt(fu[1], fu[0]));
            if (bozo::fcond(call.ctx))
            {
                word(call, at) = fu[3];
                return;
            }
            fu[1] = word(call, at);
            r[3].ud[0] = 0x41000000;
            fu[0] = 0x41000000;
            fu[0] = bozo::fdiv(call.ctx, fu[2], fu[0]);
            fu[0] = bozo::fadd(call.ctx, fu[1], fu[0]);
            word(call, at) = fu[0];
        }

        // Odd (the original's remainder of 2, negative kept negative): 1.
        uint64_t odd(uint64_t v)
        {
            uint64_t m = v & 1;
            if (sd(v) < 0 && m != 0)
                m = sx(static_cast<uint32_t>(m) - 2);
            return m;
        }
    }

    // void CEditGround::DrawPartsCursor(int part, float *pos, float *cursor, int place, float *at, int area): for a
    // part (0..23) over an area of the editor (GetArea at pos), placeable there (CheckAreaRect): pos snapped to the
    // grid (half a unit more for an odd size), lifted 5; the part drawn there (its colour and matrix kept when it
    // cannot be placed: the 0x26AE80 colour), the cursor (CPartsCursor::Draw) when the area is the one shown; the
    // cursor eased towards pos + 50 up. In any other case the cursor is set to pos. Then the part's model (its frame
    // named 0x29B428 kept at 2 while a house's is drawn) moved to `at` and drawn. s2 this, s6 part, s1 pos, s0 cursor,
    // s5 place, s3 the area, s4 the part's data, fp its height, s7 the part under the cursor.
    DC_FUNCTION(0x1a3f30, "DrawPartsCursor__11CEditGroundFiPfPfiPfi", void, CEditGround_DrawPartsCursor, (Pointer<CEditGround> self, int part, int pos, int cursor, int place, int at2, int area))
    {
        Frame<0x1b0> frame;
        World &w = world();
        uint32_t n = at2;
        uint32_t n2 = area;
        if (!w.partsCursorStarted)
        {
            w.partsCursorWord = -1;
            w.partsCursorStarted = 1;
        }
        if (part < 0 || part >= 24)
        {
            sceVu0CopyVector(cursor, pos);
            return;
        }
        uint32_t n3 = pos;
        int areaCode = CEditGround_GetAreaCode(self, asFloat(*Pointer<uint32_t>(n3)), asFloat(*Pointer<uint32_t>(n3 + 4)), asFloat(*Pointer<uint32_t>(n3 + 8)));
        if (areaCode < 0)
        {
            sceVu0CopyVector(cursor, pos);
            return;
        }
        int areas = self->areas[areaCode];
        int n4 = part * 7;
        Pointer<CMapParts> mapParts(self->partsTable + n4 * 96);
        uint32_t width = CMapParts_GetWidth(mapParts);
        int height = CMapParts_GetHeight(mapParts);
        uint32_t n5 = pos;
        if (!CEditArea_CheckAreaRect(areas, asFloat(*Pointer<uint32_t>(n5)), asFloat(*Pointer<uint32_t>(n5 + 4)), asFloat(*Pointer<uint32_t>(n5 + 8)), width, height))
        {
            sceVu0CopyVector(cursor, pos);
            return;
        }
        uint32_t n6 = pos;
        CEditArea_GetPos(areas, frame + 0xf0, asFloat(*Pointer<uint32_t>(n6)), asFloat(*Pointer<uint32_t>(n6 + 4)), asFloat(*Pointer<uint32_t>(n6 + 8)));
        uint32_t n7 = pos;
        int parts = CEditArea_CheckParts(areas, mapParts, asFloat(*Pointer<uint32_t>(n7)), asFloat(*Pointer<uint32_t>(n7 + 4)), asFloat(*Pointer<uint32_t>(n7 + 8)), place);
        uint32_t n8 = pos;
        int partsID = CEditArea_SearchPartsID(areas, asFloat(*Pointer<uint32_t>(n8)), asFloat(*Pointer<uint32_t>(n8 + 4)), asFloat(*Pointer<uint32_t>(n8 + 8)));
        if (mapParts->partsKind == 5)
        {
            // A kind 5 part (deleting): placeable only where CheckDelete finds nothing and over a part of kind 1.
            uint32_t n9 = pos;
            if (CheckDelete(areas, mapParts, asFloat(*Pointer<uint32_t>(n9)), asFloat(*Pointer<uint32_t>(n9 + 4)), asFloat(*Pointer<uint32_t>(n9 + 8))))
                parts = 0;
            if (partsID >= 0)
            {
                int n10 = partsID * 7;
                if (Pointer<CEditGround>(n10 * 96 + self.address)->parts[0].index != 1)
                    parts = 0;
            }
        }
        int partsInfo = self->partsInfo;
        if (partsInfo)
        {
            Pointer<EditPartRecord> partsInfo2(CEditPartsInfo_GetPartsInfo(partsInfo, part));
            if (partsInfo2)
            {
                // Placeable only while fewer than its limit are placed.
                parts = parts & int(partsInfo2->placedCount) < int(partsInfo2->totalCount);
            }
        }
        CEditArea_GetPos2(areas, frame + 0xe0, *Pointer<uint32_t>(frame + 0xf0), *Pointer<uint32_t>(frame + 0xf4), *Pointer<uint32_t>(frame + 0xf8));
        *Pointer<uint32_t>(pos) = *Pointer<uint32_t>(frame + 0xe0);
        *Pointer<uint32_t>(pos + 4) = (5.0f + asFloat(*Pointer<uint32_t>(frame + 0xe4))).bits;
        *Pointer<uint32_t>(pos + 8) = *Pointer<uint32_t>(frame + 0xe8);
        *Pointer<uint32_t>(pos + 12) = 0;
        int n11 = *Pointer<uint32_t>(mapParts.address + (parts ? 252 : 256));
        uint64_t n12 = uint64_t(int(width));
        uint64_t n13 = uint64_t(int(n12) & 1);
        if (int64_t(n12) < 0 && n13)
            n13 = uint64_t(int(uint32_t(n13) - 2));
        if (n13 == 1)
        {
            Float f = 0.5f * CEditArea_GetUnitSize(areas);
            *Pointer<uint32_t>(pos) = (asFloat(*Pointer<uint32_t>(pos)) + f).bits;
        }
        uint64_t n14 = uint64_t(height);
        uint64_t n15 = uint64_t(int(n14) & 1);
        if (int64_t(n14) < 0 && n15)
            n15 = uint64_t(int(uint32_t(n15) - 2));
        if (n15 == 1)
        {
            Float f2 = 0.5f * CEditArea_GetUnitSize(areas);
            *Pointer<uint32_t>(pos + 8) = (asFloat(*Pointer<uint32_t>(pos + 8)) + f2).bits;
        }
        if (!parts)
        {
            MGGetAmbient(frame + 0x180);
            MGGetPLight(frame + 0x100, frame + 0x140);
            int n16 = frame + 0x190;
            *Pointer<Quad>(n16) = *Pointer<Quad>(0x26ae80);
            MGSetAmbient(n16);
            MGSetPLight(0x1c7a740, 0x1c7a740);
        }
        self->word20748 = CEditArea_GetUnitSize(areas).bits;
        if (self->groundModelState == n2)
            CPartsCursor_Draw(self.address + 0x20744, pos, width, height);
        if (!parts)
        {
            MGSetAmbient(frame + 0x180);
            MGSetPLight(frame + 0x100, frame + 0x140);
        }
        *Pointer<uint32_t>(pos + 4) = (asFloat(*Pointer<uint32_t>(pos + 4)) + 50.0f).bits;
        sceVu0CopyVector(frame + 0x1a0, pos);
        uint32_t n17 = cursor;
        Float f3 = asFloat(*Pointer<uint32_t>(frame + 0x1a0));
        Float f4 = f3 - asFloat(*Pointer<uint32_t>(n17));
        if ((f4 < 0.0f ? -f4 : f4) < 1.0f)
            *Pointer<uint32_t>(n17) = f3.bits;
        else
            *Pointer<uint32_t>(n17) = (asFloat(*Pointer<uint32_t>(n17)) + f4 / 8.0f).bits;
        uint32_t n18 = cursor + 4;
        Float f5 = asFloat(*Pointer<uint32_t>(frame + 0x1a4));
        Float f6 = f5 - asFloat(*Pointer<uint32_t>(n18));
        if ((f6 < 0.0f ? -f6 : f6) < 1.0f)
            *Pointer<uint32_t>(n18) = f5.bits;
        else
            *Pointer<uint32_t>(n18) = (asFloat(*Pointer<uint32_t>(n18)) + f6 / 8.0f).bits;
        uint32_t n19 = cursor + 8;
        Float f7 = asFloat(*Pointer<uint32_t>(frame + 0x1a8));
        Float f8 = f7 - asFloat(*Pointer<uint32_t>(n19));
        if ((f8 < 0.0f ? -f8 : f8) < 1.0f)
            *Pointer<uint32_t>(n19) = f7.bits;
        else
            *Pointer<uint32_t>(n19) = (asFloat(*Pointer<uint32_t>(n19)) + f8 / 8.0f).bits;
        // The part's model, when the area is the one shown and the part is one of the placeable kinds.
        if (mapParts->category != n2)
            return;
        int partsKind = mapParts->partsKind;
        if (!n11)
            return;
        if (partsKind == 2)
            return;
        if (partsKind == 3)
            return;
        int frame2 = 0;
        uint32_t n20 = 0;
        if (partsKind == 5)
        {
            frame2 = CFrame_SearchFrame(n11, 0x29b428);
            if (frame2)
            {
                n20 = *Pointer<int16_t>(frame2 + 176);
                *Pointer<uint16_t>(frame2 + 176) = 2;
            }
            if (partsID >= 0)
            {
                // The part under the cursor's virtual (vtable + 0x58)(its object at entry + 0x30, at).
                int n21 = partsID * 7;
                Pointer<CEditGround> editGround(self.address + n21 * 96);
                callAt<void>(Pointer<CObjectFrameVtbl>(editGround->parts[0].vtable)->getRotationPtr, int(editGround.address + 48), n);
            }
        }
        CFrame_SetPosition(n11, cursor);
        int n22 = n;
        CFrame_SetRotation(n11, asFloat(*Pointer<uint32_t>(n22)), asFloat(*Pointer<uint32_t>(n22 + 4)), asFloat(*Pointer<uint32_t>(n22 + 8)));
        MGDraw(n11);
        if (!frame2)
            return;
        *Pointer<uint16_t>(frame2 + 176) = n20;
    }

    // CEditGround::MakePartsBox(): it calls CEditArea::MakePartsBox.
    DC_FUNCTION(0x1a2c10, "MakePartsBox__11CEditGroundFv", void, CEditGround_MakePartsBox, (Pointer<CEditGround> self))
    {
        int i = 0;
        for (;;)
        {
            if (i >= 4)
                return;
            loopTurned();
            int areas = self->areas[i];
            if (areas)
                CEditArea_MakePartsBox(areas);
            i++;
        }
    }

    // CEditGround::GetPartsBox(CBoxVu0 *, float, float, float): it calls CEditGround::GetAreaCode,
    // CEditArea::GetPartsBox.
    DC_FUNCTION(0x1a2c80, "GetPartsBox__11CEditGroundFP7CBoxVu0fff", void, CEditGround_GetPartsBox, (Pointer<CEditGround> self, Pointer<BoxCorners> a1, Float a2, Float a3, Float a4))
    {
        int areaCode = CEditGround_GetAreaCode(self, a2, a3, a4);
        if (areaCode >= 0)
        {
            int areas = self->areas[areaCode];
            if (!areas)
                return;
            CEditArea_GetPartsBox(areas, a1);
            return;
        }
        a1->maxZ = 0;
        a1->maxY = 0;
        a1->maxX = 0;
        a1->maxW = 0x3f800000;
        a1->minZ = 0;
        a1->minY = 0;
        a1->minX = 0;
        a1->minW = 0x3f800000;
    }

    // CEditGround::GetPeoplePos(int, float *): it calls CEditGround::GetPartsObject, sceVu0CopyVector,
    // CMapParts::GetPosition, CFrame::SetPosition, CFrame::SetRotation, CFrame::GetWorldPosition, CFrame::GetRotation,
    // AngleLimit.
    DC_FUNCTION(0x1a2d10, "GetPeoplePos__11CEditGroundFiPf", int, CEditGround_GetPeoplePos, (Pointer<CEditGround> self, int a1, int a2))
    {
        Frame<0x70> frame;
        int i = 0;
        Pointer<EdEventPoint> peoplePoints;
        for (;;)
        {
            if (i >= int(*Pointer<uint32_t>(self.address + 0x20958)))
                return 0;
            loopTurned();
            peoplePoints = Pointer<EdEventPoint>(self->peoplePoints[i]);
            if (peoplePoints->kind == 1 && peoplePoints->value20 == a1)
                break;
            i++;
        }
        Pointer<CMapParts> object(peoplePoints->object);
        int partsNo = object->partsNo;
        if (partsNo >= 0)
            object = Pointer<CMapParts>(CEditGround_GetPartsObject(self, partsNo));
        if (!object)
            return 0;
        sceVu0CopyVector(a2, peoplePoints.address + 64);
        int frames = object->frames[0];
        if (!frames)
            return 0;
        CMapParts_GetPosition(object, frame + 0x50);
        CFrame_SetPosition(frames, frame + 0x50);
        callAt<void>(Pointer<CObjectFrameVtbl>(object->vtable)->getRotationPtr, int(object.address), int(frame + 0x50));
        CFrame_SetRotation(frames, asFloat(Pointer<FVector>(frame + 0x50)->x), asFloat(Member(FVector, y, frame + 0x54)), asFloat(Member(FVector, z, frame + 0x58)));
        *Pointer<uint32_t>(a2 + 12) = 0x3f800000;
        CFrame_GetWorldPosition(frames, a2, a2);
        CFrame_GetRotation(frames, frame + 0x60);
        *Pointer<uint32_t>(a2 + 12) = AngleLimit(asFloat(*Pointer<uint32_t>(frame + 0x64)) + asFloat(peoplePoints->point.y)).bits;
        return peoplePoints.address;
    }

    // CEditGround::DrawBaseGround(): it calls CEditArea::DrawGrid.
    DC_FUNCTION(0x1a2ea0, "DrawBaseGround__11CEditGroundFv", void, CEditGround_DrawBaseGround, (Pointer<CEditGround> self))
    {
        int i = 0;
        for (;;)
        {
            if (i >= 4)
                return;
            loopTurned();
            int areas = self->areas[i];
            if (!areas)
                return;
            CEditArea_DrawGrid(areas);
            i++;
        }
    }

    // CEditGround::Draw(float, int, int, int, int, int): it calls CMapParts::DrawParts, CMapParts::GetPosition,
    // DistVector, CMapParts::ChangeDigData, MGGetAmbient, MGSetAmbient.
    DC_FUNCTION(0x1a2f10, "Draw__11CEditGroundFfiiiii", void, CEditGround_Draw, (Pointer<CEditGround> self, Float a1, int a2, int a3, int a4, int a5, int a6))
    {
        Frame<0xd0> frame;
        int i, n, n2, i2, i3, n3;
        Float distVector2;
        *Pointer<Quad>(frame + 0x90) = *Pointer<Quad>(0x26ae60);
        for (i = 0; turn(i < 64); i++)
        {
            n = i * 7;
            n2 = n * 96 + self.address;
            if (Member(CMapParts, category, uint32_t(n2 + 0x16024)) == a2)
                CMapParts_DrawParts(n2 + 0x15f40, a1, frame + 0x90, a5, a6, 0);
        }
        i2 = self.address + 48;
        i3 = 0;
        for (;;)
        {
            if (i3 >= 128)
                return;
            loopTurned();
            if (*Pointer<uint32_t>(i2 + 228) == a2 && int(*Pointer<uint32_t>(i2 + 232)) >= 0)
            {
                n3 = *Pointer<uint32_t>(i2 + 244);
                if (n3 < 0 || self->areaShown[n3])
                {
                    if (asFloat(self->clipDist) > 0.0f)
                    {
                        CMapParts_GetPosition(i2, frame + 0xa0);
                        distVector2 = DistVector2(frame + 0xa0, self.address + 0x15f20);
                        if (distVector2 > asFloat(self->clipDist) && !CMapParts_ChangeDigData(i2))
                            goto L1;
                    }
                    *Pointer<Quad>(frame + 0xc0) = *Pointer<Quad>(0x26ae70);
                    MGGetAmbient(frame + 0xb0);
                    if (self->focusPart == i3)
                        MGSetAmbient(frame + 0xc0);
                    CMapParts_DrawParts(i2, a1, frame + 0x90, a3, a4, 0);
                    MGSetAmbient(frame + 0xb0);
                }
            }
        L1:
            i3++;
            i2 += 672;
        }
    }

    // CEditGround::StepWater(): it calls CWater::CheckClip, fptosi, rand, CWater::Shake, CWater::Hamon.
    DC_FUNCTION(0x1a3150, "StepWater__11CEditGroundFv", void, CEditGround_StepWater, (int self))
    {
        Pointer<CGroundWater> groundWater(self + 0x15040);
        int i = 0;
        int n;
        Pointer<CGroundWater> groundWater2;
        int n2;
        int fptosi2;
        int fptosi3;
        Float f;
        for (;;)
        {
            if (i >= 4)
                return;
            loopTurned();
            if (groundWater->on && !CWater_CheckClip(groundWater.address + 144))
            {
                for (int i2 = 0; turn(i2 < 4); i2++)
                {
                    n = i2 << 4;
                    groundWater2 = Pointer<CGroundWater>(n + groundWater.address);
                    n2 = groundWater2.address + 92;
                    if (0.0f == asFloat(groundWater2->shakes[0].height) && 0.0f == asFloat(groundWater2->shakes[0].spread))
                        break;
                    fptosi2 = fptosi(asFloat(Pointer<CGroundWater>(n + groundWater.address)->shakes[0].row));
                    fptosi3 = fptosi(asFloat(Pointer<CGroundWater>(n + groundWater.address)->shakes[0].column));
                    if (fptosi2 < 0)
                        fptosi2 = fptosi(Float(int(groundWater->water.rows)) * Float(rand()) / 2.1474836e+09f);
                    if (fptosi3 < 0)
                        fptosi3 = fptosi(Float(int(groundWater->water.rows)) * Float(rand()) / 2.1474836e+09f);
                    f = Float(rand());
                    CWater_Shake(groundWater.address + 144, fptosi2, fptosi3, asFloat(Member(CGroundWater, shakes[0].height, uint32_t(n2))) + asFloat(Pointer<CGroundWater>(n + groundWater.address)->shakes[0].spread) * f / 2.1474836e+09f);
                }
                CWater_Hamon(groundWater.address + 144);
            }
            i++;
            groundWater = Pointer<CGroundWater>(groundWater.address + 944);
        }
    }

    // CEditGround::DrawWaterSurface(CCamera *): it calls CCamera::GetPos, CCamera::GetDir, sceVu0Normalize,
    // sceVu0CopyVector, CEditGround::GetPartsObject, CFrame::SearchFrame, CMapParts::GetPosition, DistVector and
    // others.
    DC_FUNCTION(0x1a3360, "DrawWaterSurface__11CEditGroundFP7CCamera", void, CEditGround_DrawWaterSurface, (Pointer<CEditGround> self, int a1))
    {
        Frame<0xa0> frame;
        int i, n, i2, n2, n3, subFrame, n4, n5;
        Pointer<CMapParts> partsObject;
        Pointer<CFrame> frame2;
        Float distVector2;
        i = self.address + 0x15040;
        CCamera_GetPos(a1, frame + 0x60);
        CCamera_GetDir(a1, frame + 0x80);
        Member(FVector, y, frame + 0x84) = 0;
        n = frame + 0x80;
        sceVu0Normalize(n, n);
        i2 = 0;
        for (;;)
        {
            if (i2 >= 4)
                return;
            loopTurned();
            if (*Pointer<uint32_t>(i + 32))
            {
                n2 = i + 144;
                sceVu0CopyVector(frame + 0x70, i + 64);
                n3 = *Pointer<uint32_t>(i + 52);
                if (n3 < 0)
                {
                    if (*Pointer<uint32_t>(i + 36))
                        Pointer<FVector>(frame + 0x70)->x = (asFloat(Pointer<FVector>(frame + 0x60)->x) + 50.0f * asFloat(Pointer<FVector>(frame + 0x80)->x)).bits;
                    if (*Pointer<uint32_t>(i + 40))
                        Member(FVector, y, frame + 0x74) = Member(FVector, y, frame + 0x64);
                    if (*Pointer<uint32_t>(i + 44))
                        Member(FVector, z, frame + 0x78) = (asFloat(Member(FVector, z, frame + 0x68)) + 50.0f * asFloat(Member(FVector, z, frame + 0x88))).bits;
                    CFrame_SetRotation(n2 + 176, 0.0f, 0.0f, 0.0f);
                    CFrame_SetPosition(n2 + 176, frame + 0x70);
                }
                else
                {
                    partsObject = Pointer<CMapParts>(CEditGround_GetPartsObject(self, n3));
                    if (!partsObject)
                        goto L1;
                    subFrame = partsObject->subFrame;
                    if (subFrame && *Pointer<uint8_t>(i))
                    {
                        frame2 = Pointer<CFrame>(CFrame_SearchFrame(subFrame, i));
                        if (frame2 && !(int16_t(frame2->attr.drawFlags) & 1))
                            goto L1;
                    }
                    CMapParts_GetPosition(partsObject, frame + 0x90);
                    if (asFloat(self->clipDist) > 0.0f)
                    {
                        distVector2 = DistVector2(frame + 0x90, self.address + 0x15f20);
                        if (distVector2 > asFloat(self->clipDist) && !CMapParts_ChangeDigData(partsObject))
                            goto L1;
                    }
                    n4 = frame + 0x70;
                    n5 = frame + 0x90;
                    sceVu0AddVector(n4, n4, n5);
                    CFrame_SetPosition(n2 + 176, frame + 0x70);
                    callAt<void>(Pointer<CObjectFrameVtbl>(partsObject->vtable)->getRotationPtr, int(partsObject.address), int(frame + 0x90), n5);
                    CFrame_SetRotation(n2 + 176, asFloat(Pointer<FVector>(frame + 0x90)->x), asFloat(Member(FVector, y, frame + 0x94)), asFloat(Member(FVector, z, frame + 0x98)));
                }
                CWater_DrawVu1(n2, 0x1c75520, GetVif1Packet(), 0);
            }
        L1:
            i2++;
            i += 944;
        }
    }

    // CEditGround::DrawWater(int): it calls CMapParts::GetPosition, CMapParts::GetWidth, CMapParts::GetHeight,
    // CEditArea::GetUnitSize, sceVu0CopyVector.
    DC_FUNCTION(0x1a3620, "DrawWater__11CEditGroundFi", void, CEditGround_DrawWater, (Pointer<CEditGround> self, int a1))
    {
        Frame<0xa0> frame;
        Pointer<CMapParts> mapParts(self.address + 48);
        int i = 0;
        while (turn(i < 128))
        {
            if (self->waterOff)
                break;
            if (int(mapParts->index) >= 0)
            {
                int areaNo = mapParts->areaNo;
                if (areaNo < 0 || self->areaShown[areaNo])
                {
                    Pointer<CMapParts> mapParts2(self->riverParts + 4704);
                    CMapParts_GetPosition(mapParts, frame + 0x80);
                    int partsKind = mapParts->partsKind;
                    if (partsKind != 4)
                    {
                        if (partsKind == 3 || partsKind == 5 || partsKind == 2)
                        {
                            callAt<void>(Pointer<CObjectFrameVtbl>(mapParts2->vtable)->setPositionPtr, int(mapParts2.address), int(frame + 0x80));
                            callAt<void>(Pointer<CObjectFrameVtbl>(mapParts2->vtable)->draw, int(mapParts2.address));
                        }
                    }
                    else if (int(mapParts->areaNo) >= 0 && CMapParts_GetWidth(mapParts) == 2 && CMapParts_GetHeight(mapParts) == 2)
                    {
                        Float unitSize = CEditArea_GetUnitSize(self->areas[int(mapParts->areaNo)]);
                        Float f = 0.5f * unitSize;
                        Pointer<FVector>(frame + 0x80)->x = (asFloat(Pointer<FVector>(frame + 0x80)->x) + f).bits;
                        int n = frame + 0x88;
                        Member(FVector, z, uint32_t(n)) = (asFloat(Member(FVector, z, uint32_t(n))) + f).bits;
                        callAt<void>(Pointer<CObjectFrameVtbl>(mapParts2->vtable)->setPositionPtr, int(mapParts2.address), int(frame + 0x80));
                        callAt<void>(Pointer<CObjectFrameVtbl>(mapParts2->vtable)->draw, int(mapParts2.address));
                        sceVu0CopyVector(frame + 0x90, frame + 0x80);
                        Pointer<FVector>(frame + 0x90)->x = (asFloat(Pointer<FVector>(frame + 0x80)->x) - unitSize).bits;
                        callAt<void>(Pointer<CObjectFrameVtbl>(mapParts2->vtable)->setPositionPtr, int(mapParts2.address), int(frame + 0x90));
                        callAt<void>(Pointer<CObjectFrameVtbl>(mapParts2->vtable)->draw, int(mapParts2.address));
                        Member(FVector, z, frame + 0x98) = (asFloat(Member(FVector, z, uint32_t(n))) - unitSize).bits;
                        callAt<void>(Pointer<CObjectFrameVtbl>(mapParts2->vtable)->setPositionPtr, int(mapParts2.address), int(frame + 0x90));
                        callAt<void>(Pointer<CObjectFrameVtbl>(mapParts2->vtable)->draw, int(mapParts2.address));
                        Pointer<FVector>(frame + 0x90)->x = Pointer<FVector>(frame + 0x80)->x;
                        callAt<void>(Pointer<CObjectFrameVtbl>(mapParts2->vtable)->setPositionPtr, int(mapParts2.address), int(frame + 0x90));
                        callAt<void>(Pointer<CObjectFrameVtbl>(mapParts2->vtable)->draw, int(mapParts2.address));
                    }
                }
            }
            i++;
            mapParts = Pointer<CMapParts>(mapParts.address + 672);
        }
        int i2 = 0;
        for (;;)
        {
            if (i2 >= 64)
                return;
            loopTurned();
            int n2 = i2 * 7;
            int n3 = n2 * 96 + self.address;
            if (Member(CMapParts, category, uint32_t(n3 + 0x16024)) == a1)
            {
                Pointer<CMapParts> mapParts3(n3 + 0x15f40);
                callAt<void>(Pointer<CObjectFrameVtbl>(mapParts3->vtable)->draw, int(mapParts3.address));
            }
            i2++;
        }
    }

    // CEditGround::DrawRipple(int): it calls CMapParts::GetPosition, DistVector, CMapParts::ChangeDigData,
    // CFrame::SetPosition, CMapParts::GetRotY, CMapParts::SetRotY, CFrame::SetRotation, MGDraw.
    DC_FUNCTION(0x1a3940, "DrawRipple__11CEditGroundFi", void, CEditGround_DrawRipple, (Pointer<CEditGround> self, int a1))
    {
        Frame<0x80> frame;
        Pointer<CMapParts> mapParts, mapParts2;
        int i, areaNo, i2, n, n2, n3;
        Float distVector2;
        mapParts = Pointer<CMapParts>(self.address + 48);
        i = 0;
        while (turn(i < 128))
        {
            if (self->waterOff)
                break;
            if (int(mapParts->index) >= 0 && mapParts->subFrame && mapParts->shown)
            {
                areaNo = mapParts->areaNo;
                if (areaNo < 0 || self->areaShown[areaNo])
                {
                    if (asFloat(self->clipDist) > 0.0f)
                    {
                        CMapParts_GetPosition(mapParts, frame + 0x70);
                        distVector2 = DistVector2(frame + 0x70, self.address + 0x15f20);
                        if (distVector2 > asFloat(self->clipDist) && !CMapParts_ChangeDigData(mapParts))
                            goto L1;
                    }
                    if (mapParts->subFrame)
                    {
                        CMapParts_GetPosition(mapParts, frame + 0x60);
                        CFrame_SetPosition(mapParts->subFrame, frame + 0x60);
                        CMapParts_SetRotY(mapParts, CMapParts_GetRotY(mapParts));
                        callAt<void>(Pointer<CObjectFrameVtbl>(mapParts->vtable)->getRotationPtr, int(mapParts.address), int(frame + 0x60));
                        CFrame_SetRotation(mapParts->subFrame, asFloat(Pointer<FVector>(frame + 0x60)->x), asFloat(Member(FVector, y, frame + 0x64)), asFloat(Member(FVector, z, frame + 0x68)));
                        MGDraw(mapParts->subFrame);
                    }
                }
            }
        L1:
            i++;
            mapParts = Pointer<CMapParts>(mapParts.address + 672);
        }
        i2 = 0;
        for (;;)
        {
            if (i2 >= 64)
                return;
            loopTurned();
            n = i2 * 7;
            n2 = n * 96 + self.address;
            if (Member(CMapParts, category, uint32_t(n2 + 0x16024)) == a1)
            {
                n3 = n2 + 0x16044;
                if (Member(CMapParts, subFrame, uint32_t(n3)) && Member(CMapParts, shown, uint32_t(n2 + 0x16004)))
                {
                    mapParts2 = Pointer<CMapParts>(n2 + 0x15f40);
                    CMapParts_GetPosition(mapParts2, frame + 0x60);
                    CFrame_SetPosition(Member(CMapParts, subFrame, uint32_t(n3)), frame + 0x60);
                    callAt<void>(Pointer<CObjectFrameVtbl>(mapParts2->vtable)->getRotationPtr, int(mapParts2.address), int(frame + 0x60));
                    CFrame_SetRotation(Member(CMapParts, subFrame, uint32_t(n3)), asFloat(Pointer<FVector>(frame + 0x60)->x), asFloat(Member(FVector, y, frame + 0x64)), asFloat(Member(FVector, z, frame + 0x68)));
                    MGDraw(Member(CMapParts, subFrame, uint32_t(n3)));
                }
            }
            i2++;
        }
    }

    // CEditGround::DrawShadow(int, float, float): it calls CMapParts::GetPosition, DistVector,
    // CMapParts::ChangeDigData, sceVu0ApplyMatrix, CMapObject::DrawShade, CMapObject::DrawShadow, sceVu0CopyVector.
    DC_FUNCTION(0x1a3be0, "DrawShadow__11CEditGroundFiff", void, CEditGround_DrawShadow, (Pointer<CEditGround> self, int a1, Float a2, Float a3))
    {
        Frame<0xa0> frame;
        Float f, distVector2, distVector, z, z2;
        Pointer<CMapParts> mapParts;
        int i, areaNo, n, n2, i2, n3, n4, n5;
        Pointer<CMapObject> mapObject;
        f = a2;
        if (f < 1.0f)
            f = Float(-10000000);
        mapParts = Pointer<CMapParts>(self.address + 48);
        i = 0;
        while (turn(i < 128))
        {
            if (int(mapParts->category) >= 0 && int(mapParts->index) >= 0)
            {
                areaNo = mapParts->areaNo;
                if (areaNo < 0 || self->areaShown[areaNo])
                {
                    if (asFloat(self->clipDist) > 0.0f)
                    {
                        CMapParts_GetPosition(mapParts, frame + 0x90);
                        distVector2 = DistVector2(frame + 0x90, self.address + 0x15f20);
                        if (distVector2 > asFloat(self->clipDist) && !CMapParts_ChangeDigData(mapParts))
                            goto L1;
                    }
                    CMapParts_GetPosition(mapParts, frame + 0x70);
                    Member(FVector, w, frame + 0x7c) = Float(1.0f).bits;
                    sceVu0ApplyMatrix(frame + 0x80, 0x1c75530, frame + 0x70);
                    if (asFloat(mapParts->word120) > 0.0f && !a1)
                    {
                        distVector = DistVector(frame + 0x80);
                        if (asFloat(mapParts->word120) < distVector)
                            goto L1;
                    }
                    n = frame + 0x88;
                    z = asFloat(Member(FVector, z, uint32_t(n)));
                    if (z > f && z < a3)
                    {
                        CMapObject_DrawShade(mapParts);
                        if (mapParts->extraModelA)
                        {
                            n2 = a1 != 0;
                            if (asFloat(Member(FVector, z, uint32_t(n))) > 300.0f)
                                n2 = 1;
                            CMapObject_DrawShadow(mapParts, n2);
                        }
                    }
                }
            }
        L1:
            i++;
            mapParts = Pointer<CMapParts>(mapParts.address + 672);
        }
        i2 = 0;
        for (;;)
        {
            if (i2 >= 64)
                return;
            loopTurned();
            n3 = i2 * 7;
            mapObject = Pointer<CMapObject>(self.address + n3 * 96 + 0x15f40);
            if (int(mapObject->category) >= 0 && int(mapObject->index) >= 0)
            {
                sceVu0CopyVector(frame + 0x70, mapObject.address + 16);
                Member(FVector, w, frame + 0x7c) = Float(1.0f).bits;
                sceVu0ApplyMatrix(frame + 0x80, 0x1c75530, frame + 0x70);
                n4 = frame + 0x88;
                z2 = asFloat(Member(FVector, z, uint32_t(n4)));
                if (z2 > f && z2 < a3)
                {
                    CMapObject_DrawShade(mapObject);
                    if (mapObject->shadowFrame)
                    {
                        n5 = a1 != 0;
                        if (asFloat(Member(FVector, z, uint32_t(n4))) > 300.0f)
                            n5 = 1;
                        CMapObject_DrawShadow(mapObject, n5);
                    }
                }
            }
            i2++;
        }
    }

    // CEditGround::DrawEffect(CCameraFollow *, float, CEffectGroup *): it calls CMapParts::GetPosition, DistVector,
    // CMapParts::DrawEffect.
    DC_FUNCTION(0x1a4610, "DrawEffect__11CEditGroundFP13CCameraFollowfP12CEffectGroup", void, CEditGround_DrawEffect, (Pointer<CEditGround> self, int a1, Float a2, int a3))
    {
        Frame<0x80> frame;
        int i, i2, n, i3, n2;
        Float distVector2;
        i = self.address + 48;
        i2 = 0;
        while (turn(i2 < 128))
        {
            n = *Pointer<uint32_t>(i + 244);
            if (n < 0 || self->areaShown[n])
            {
                if (asFloat(self->clipDist) > 0.0f)
                {
                    CMapParts_GetPosition(i, frame + 0x70);
                    distVector2 = DistVector2(frame + 0x70, self.address + 0x15f20);
                    if (distVector2 > asFloat(self->clipDist))
                        goto L1;
                }
                CMapParts_DrawEffect(i, a1, a2, a3);
            }
        L1:
            i2++;
            i += 672;
        }
        i3 = 0;
        for (;;)
        {
            if (i3 >= 64)
                return;
            loopTurned();
            n2 = i3 * 7;
            CMapParts_DrawEffect(self.address + n2 * 96 + 0x15f40, a1, a2, a3);
            i3++;
        }
    }

    // CEditGround::Save(char *): it calls CMapParts::GetPosition, WriteFile.
    DC_FUNCTION(0x1a4780, "Save__11CEditGroundFPc", void, CEditGround_Save, (Pointer<CEditGround> self, int a1))
    {
        Frame<0x1020> frame;
        Pointer<TownPartsFile> townPartsFile;
        Pointer<TownPartsRecord> townPartsRecord;
        int i, n, n2, index, partsKind, i2, n3, n4;
        Pointer<CMapParts> mapParts, mapParts2;
        townPartsFile = Pointer<TownPartsFile>(frame + 0x70);
        townPartsRecord = Pointer<TownPartsRecord>(townPartsFile.address + 8);
        townPartsFile->recordsOffset = 8;
        townPartsFile->count = 0;
        for (i = 0; turn(i < 128); i++)
        {
            n = i * 7;
            n2 = self.address + n * 96;
            mapParts = Pointer<CMapParts>(n2 + 48);
            index = Member(CMapParts, index, uint32_t(n2 + 280));
            if (index >= 0)
            {
                partsKind = mapParts->partsKind;
                if (partsKind > 0)
                {
                    i2 = 0;
                    for (;;)
                    {
                        if (i2 >= 24)
                            goto L1;
                        loopTurned();
                        n3 = i2 * 7;
                        mapParts2 = Pointer<CMapParts>(n3 * 96 + self->partsTable);
                        if (partsKind == mapParts2->partsKind)
                            break;
                        i2++;
                    }
                    index = mapParts2->index;
                }
            L1:
                CMapParts_GetPosition(mapParts, frame + 0x1010);
                townPartsRecord->partsNo = index;
                townPartsRecord->turns = mapParts->turns;
                townPartsRecord->x = Pointer<FVector>(frame + 0x1010)->x;
                townPartsRecord->y = Member(FVector, y, frame + 0x1014);
                townPartsRecord->z = Member(FVector, z, frame + 0x1018);
                townPartsRecord = Pointer<TownPartsRecord>(townPartsRecord.address + 16);
                townPartsFile->count++;
            }
        }
        townPartsRecord->partsNo = 65535;
        townPartsRecord->turns = 65535;
        townPartsRecord->x = 0;
        townPartsRecord->y = 0;
        townPartsRecord->z = 0;
        n4 = frame + 0x70;
        townPartsFile->size = townPartsRecord.address + 16 - n4;
        WriteFile(0x29b430, n4, int16_t(townPartsFile->size));
    }

    // CEditGround::Load(char *): it calls CEditGround::Clear, LoadFile2, CMapParts::ChangeAltData,
    // CEditGround::SetMapParts, CEditArea::RemakeGrid.
    DC_FUNCTION(0x1a4910, "Load__11CEditGroundFPc", void, CEditGround_Load, (Pointer<CEditGround> self, int a1))
    {
        Frame<0x1000> frame;
        Pointer<TownPartsFile> townPartsFile;
        int n, i, partsNo, n2, i2, partsNo2, n3, n4, n5, i3;
        int n6, i4, partsNo3, n7, partsKind, i5, n8, areas;
        Pointer<TownPartsRecord> townPartsRecord, townPartsRecord2, townPartsRecord3;
        Pointer<CEditGround> editGround;
        CEditGround_Clear(self);
        townPartsFile = Pointer<TownPartsFile>(frame + 0x60);
        if (a1)
            townPartsFile = Pointer<TownPartsFile>(a1);
        else if (!LoadFile2(0x29b450, townPartsFile, 0, 0))
            return;
        n = townPartsFile.address + int16_t(townPartsFile->recordsOffset);
        townPartsRecord = Pointer<TownPartsRecord>(n);
        i = 0;
        while (turn(i < int16_t(townPartsFile->count)))
        {
            partsNo = int16_t(townPartsRecord->partsNo);
            if (partsNo < 0 || partsNo >= 24)
                break;
            n2 = partsNo * 7;
            if (CMapParts_ChangeAltData(self->partsTable + n2 * 96))
                CEditGround_SetMapParts(self, int16_t(townPartsRecord->partsNo), 1.0f + asFloat(townPartsRecord->x), asFloat(townPartsRecord->y), 1.0f + asFloat(townPartsRecord->z), int16_t(townPartsRecord->turns));
            i++;
            townPartsRecord = Pointer<TownPartsRecord>(townPartsRecord.address + 16);
        }
        townPartsRecord2 = Pointer<TownPartsRecord>(n);
        i2 = 0;
        while (turn(i2 < int16_t(townPartsFile->count)))
        {
            partsNo2 = int16_t(townPartsRecord2->partsNo);
            if (partsNo2 < 0 || partsNo2 >= 24)
                break;
            n3 = self->partsTable + 280;
            n4 = partsNo2 * 7;
            n5 = *Pointer<uint32_t>(n3 + n4 * 96);
            if (n5 != 3 && n5 != 5)
                CEditGround_SetMapParts(self, partsNo2, 1.0f + asFloat(townPartsRecord2->x), asFloat(townPartsRecord2->y), 1.0f + asFloat(townPartsRecord2->z), int16_t(townPartsRecord2->turns));
            else
            {
                i3 = 0;
                for (;;)
                {
                    if (i3 >= 24)
                        goto L1;
                    loopTurned();
                    n6 = i3 * 7;
                    if (*Pointer<uint32_t>(n3 + n6 * 96) == 2)
                        break;
                    i3++;
                }
                CEditGround_SetMapParts(self, i3, 1.0f + asFloat(townPartsRecord2->x), asFloat(townPartsRecord2->y), 1.0f + asFloat(townPartsRecord2->z), int16_t(townPartsRecord2->turns));
            }
        L1:
            i2++;
            townPartsRecord2 = Pointer<TownPartsRecord>(townPartsRecord2.address + 16);
        }
        townPartsRecord3 = Pointer<TownPartsRecord>(n);
        i4 = 0;
        while (turn(i4 < int16_t(townPartsFile->count)))
        {
            partsNo3 = int16_t(townPartsRecord3->partsNo);
            if (partsNo3 < 0 || partsNo3 >= 24)
                break;
            n7 = partsNo3 * 7;
            partsKind = Pointer<CMapParts>(n7 * 96 + self->partsTable)->partsKind;
            if (partsKind == 5 || partsKind == 3)
                CEditGround_SetMapParts(self, partsNo3, 1.0f + asFloat(townPartsRecord3->x), asFloat(townPartsRecord3->y), 1.0f + asFloat(townPartsRecord3->z), int16_t(townPartsRecord3->turns));
            i4++;
            townPartsRecord3 = Pointer<TownPartsRecord>(townPartsRecord3.address + 16);
        }
        i5 = 0;
        for (;;)
        {
            if (i5 >= 4)
                return;
            loopTurned();
            editGround = Pointer<CEditGround>((i5 << 2) + self.address);
            n8 = editGround.address + 4;
            areas = editGround->areas[0];
            if (areas)
            {
                CEditArea_RemakeGrid(areas);
                CEditArea_RemakeGrid(Element(CEditGround, areas, uint32_t(n8)));
            }
            i5++;
        }
    }

    // CEditGround::Save(int, CSaveData *): it calls CSaveData::GetParts, CMapParts::GetPosition.
    DC_FUNCTION(0x1a4c90, "Save__11CEditGroundFiP9CSaveData", void, CEditGround_Save2, (Pointer<CEditGround> self, int a1, int a2))
    {
        Frame<0x80> frame;
        Pointer<TownPartsRecord> parts;
        int i, n, n2, index, partsKind, i2, n3;
        Pointer<CMapParts> mapParts, mapParts2;
        parts = Pointer<TownPartsRecord>(CSaveData_GetParts(a2, a1, frame + 0x7c));
        if (!parts)
            return;
        for (i = 0; turn(i < 128); i++)
        {
            n = i * 7;
            n2 = self.address + n * 96;
            mapParts = Pointer<CMapParts>(n2 + 48);
            index = Member(CMapParts, index, uint32_t(n2 + 280));
            if (index >= 0)
            {
                partsKind = mapParts->partsKind;
                if (partsKind == 3 || partsKind == 2 || partsKind == 1)
                {
                    i2 = 0;
                    for (;;)
                    {
                        if (i2 >= 24)
                            goto L1;
                        loopTurned();
                        n3 = i2 * 7;
                        mapParts2 = Pointer<CMapParts>(n3 * 96 + self->partsTable);
                        if (partsKind == mapParts2->partsKind)
                            break;
                        i2++;
                    }
                    index = mapParts2->index;
                }
            L1:
                CMapParts_GetPosition(mapParts, frame + 0x60);
                parts->partsNo = index;
                parts->turns = *Pointer<uint16_t>(mapParts.address + 248);
                parts->x = Pointer<FVector>(frame + 0x60)->x;
                parts->y = Member(FVector, y, frame + 0x64);
                parts->z = Member(FVector, z, frame + 0x68);
                parts = Pointer<TownPartsRecord>(parts.address + 16);
            }
        }
        parts->partsNo = 65535;
        parts->turns = 65535;
        parts->x = 0;
        parts->y = 0;
        parts->z = 0;
    }

    // CEditGround::Load(int, CSaveData *): it calls CSaveData::GetParts, CEditGround::Load.
    DC_FUNCTION(0x1a4e10, "Load__11CEditGroundFiP9CSaveData", void, CEditGround_Load2, (int self, int a1, int a2))
    {
        Frame<0x5050> frame;
        Pointer<TownPartsFile> townPartsFile(frame + 0x40);
        Pointer<TownPartsRecord> townPartsRecord(frame + 0x48);
        Pointer<TownPartsRecord> parts(CSaveData_GetParts(a2, a1, frame + 0x504c));
        if (!parts)
            return;
        townPartsFile->count = *Pointer<uint16_t>(frame + 0x504c);
        townPartsFile->recordsOffset = 8;
        int i = 0;
        for (;;)
        {
            if (i >= int(*Pointer<uint32_t>(frame + 0x504c)))
            {
                townPartsRecord->partsNo = 65535;
                townPartsRecord->turns = 65535;
                CEditGround_Load(self, frame + 0x40);
                return;
            }
            loopTurned();
            townPartsRecord->partsNo = parts->partsNo;
            townPartsRecord->turns = parts->turns;
            townPartsRecord->x = parts->x;
            townPartsRecord->y = parts->y;
            townPartsRecord->z = parts->z;
            parts = Pointer<TownPartsRecord>(parts.address + 16);
            townPartsRecord = Pointer<TownPartsRecord>(townPartsRecord.address + 16);
            i++;
        }
    }

    // CEditGround::PickUpPoly(CCPoly *, float, float, float): it calls CEditGround::PickUpPoly.
    DC_FUNCTION(0x1a4ee0, "PickUpPoly__11CEditGroundFP6CCPolyfff", int, CEditGround_PickUpPoly2, (int self, int a1, Float a2, Float a3, Float a4))
    {
        Frame<0x30> frame;
        Pointer<BoxCorners>(frame + 0x10)->maxX = (30.0f + a2).bits;
        Member(BoxCorners, minX, frame + 0x20) = (a2 - 30.0f).bits;
        Member(BoxCorners, maxZ, frame + 0x18) = (30.0f + a4).bits;
        Member(BoxCorners, minZ, frame + 0x28) = (a4 - 30.0f).bits;
        Member(BoxCorners, maxY, frame + 0x14) = (100.0f + a3).bits;
        Member(BoxCorners, minY, frame + 0x24) = (a3 - 100.0f).bits;
        return CEditGround_PickUpPoly(self, a1, frame + 0x10, 0);
    }

    // CEditGround::PickUpPoly(CCPoly *, CBoxVu0, int): it calls CMapObject::GetCollisionFrame, CMapParts::CheckBox,
    // CFrame::PickUpNearPoly, CMapParts::CheckBox2, CEditArea::PickUpPoly.
    DC_FUNCTION(0x1a4f50, "PickUpPoly__11CEditGroundFP6CCPoly7CBoxVu0i", int, CEditGround_PickUpPoly, (Pointer<CEditGround> self, int a1, int a2, int a3))
    {
        Frame<0xa0> frame;
        int n = frame + 0x80;
        Quad quad = *Pointer<Quad>(a2 + 16);
        *Pointer<Quad>(n) = *Pointer<Quad>(a2);
        *Pointer<Quad>(n + 16) = quad;
        int i = 0;
        int i2 = a1;
        int i3 = self.address + 48;
        int i4 = 0;
        while (turn(i4 < 128))
        {
            if (int(*Pointer<uint32_t>(i3 + 232)) >= 0 && (!a3 || *Pointer<uint32_t>(i3 + 280)))
            {
                int collisionFrame = CMapObject_GetCollisionFrame(i3);
                if (collisionFrame && CMapParts_CheckBox(i3, frame + 0x80))
                {
                    int pickUpNearPoly = CFrame_PickUpNearPoly(collisionFrame, i2, frame + 0x80);
                    i2 += pickUpNearPoly * 80;
                    i += pickUpNearPoly;
                }
            }
            i4++;
            i3 += 672;
        }
        for (int i5 = 0; turn(i5 < 64); i5++)
        {
            int n2 = i5 * 7;
            int n3 = n2 * 96 + self.address;
            if (int(Member(CMapParts, index, uint32_t(n3 + 0x16028))) >= 0)
            {
                int n4 = n3 + 0x15f40;
                int collisionFrame2 = CMapObject_GetCollisionFrame(n4);
                if (collisionFrame2 && CMapParts_CheckBox2(n4, frame + 0x80))
                {
                    int pickUpNearPoly2 = CFrame_PickUpNearPoly(collisionFrame2, i2, frame + 0x80);
                    i2 += pickUpNearPoly2 * 80;
                    i += pickUpNearPoly2;
                }
            }
        }
        int i6 = 0;
        for (;;)
        {
            if (i6 >= 4)
                return i;
            loopTurned();
            int areas = self->areas[i6];
            if (areas)
            {
                int pickUpPoly2 = CEditArea_PickUpPoly2(areas, i2, frame + 0x80);
                i2 += pickUpPoly2 * 80;
                i += pickUpPoly2;
            }
            i6++;
        }
    }

    // CEditGround::PickUpEditAreaPoly(CCPoly *, float, float, float): it calls CEditGround::GetAreaCode,
    // CEditArea::PickUpPoly.
    DC_FUNCTION(0x1a5170, "PickUpEditAreaPoly__11CEditGroundFP6CCPolyfff", int, CEditGround_PickUpEditAreaPoly, (Pointer<CEditGround> self, int a1, Float a2, Float a3, Float a4))
    {
        int areaCode = CEditGround_GetAreaCode(self, a2, a3, a4);
        int pickUpPoly3;
        if (areaCode < 0)
            pickUpPoly3 = 0;
        else
            pickUpPoly3 = CEditArea_PickUpPoly3(self->areas[areaCode], a1, a2, a3, a4);
        return pickUpPoly3;
    }

    // CEditGround::PickUpCameraPoly(CCPoly *, CBoxVu0 &, int): it calls CFrame::SetPosition, CFrame::SetRotation,
    // CMapParts::CheckBox, CFrame::PickUpNearPoly, sceVu0AddVector, sceVu0ScaleVector, CEditArea::PickUpPoly.
    DC_FUNCTION(0x1a5210, "PickUpCameraPoly__11CEditGroundFP6CCPolyR7CBoxVu0i", int, CEditGround_PickUpCameraPoly, (int self, int a1, int a2, int a3))
    {
        Frame<0xa0> frame;
        int i = 0;
        int i2 = a1;
        Pointer<CMapParts> mapParts(self + 48);
        int i3 = 0;
        int collisionFrame22;
        while (turn(i3 < 128 && a3 & 2))
        {
            if (int(mapParts->index) >= 0)
            {
                int collisionFrame2 = mapParts->collisionFrame2;
                if (!collisionFrame2)
                    collisionFrame22 = 0;
                else
                {
                    CFrame_SetPosition2(collisionFrame2, asFloat(mapParts->positionX), asFloat(mapParts->positionY), asFloat(mapParts->positionZ));
                    CFrame_SetRotation(mapParts->collisionFrame2, asFloat(mapParts->rotationX), asFloat(mapParts->rotationY), asFloat(mapParts->rotationZ));
                    collisionFrame22 = mapParts->collisionFrame2;
                }
                if (collisionFrame22 && CMapParts_CheckBox(mapParts, a2))
                {
                    int pickUpNearPoly = CFrame_PickUpNearPoly(collisionFrame22, i2, a2);
                    i2 += pickUpNearPoly * 80;
                    i += pickUpNearPoly;
                }
            }
            i3++;
            mapParts = Pointer<CMapParts>(mapParts.address + 672);
        }
        int collisionFrame24;
        for (int i4 = 0; turn(i4 < 64 && a3 & 1); i4++)
        {
            int n = i4 * 7;
            int n2 = n * 96;
            int n3 = n2 + self;
            if (int(Member(CMapParts, index, uint32_t(n3 + 0x16028))) >= 0)
            {
                int n4 = n3 + 0x1601c;
                int collisionFrame23 = Member(CMapParts, collisionFrame2, uint32_t(n4));
                if (!collisionFrame23)
                    collisionFrame24 = 0;
                else
                {
                    CFrame_SetPosition2(collisionFrame23, asFloat(Member(CMapParts, positionX, uint32_t(n3 + 0x15f50))), asFloat(Member(CMapParts, positionY, uint32_t(n3 + 0x15f54))), asFloat(Member(CMapParts, positionZ, uint32_t(n3 + 0x15f58))));
                    int n5 = n2 + self;
                    CFrame_SetRotation(Member(CMapParts, collisionFrame2, uint32_t(n4)), asFloat(Member(CMapParts, rotationX, uint32_t(n5 + 0x15fa0))), asFloat(Member(CMapParts, rotationY, uint32_t(n5 + 0x15fa4))), asFloat(Member(CMapParts, rotationZ, uint32_t(n5 + 0x15fa8))));
                    collisionFrame24 = Member(CMapParts, collisionFrame2, uint32_t(n4));
                }
                if (collisionFrame24 && CMapParts_CheckBox(self + n2 + 0x15f40, a2))
                {
                    int pickUpNearPoly2 = CFrame_PickUpNearPoly(collisionFrame24, i2, a2);
                    i2 += pickUpNearPoly2 * 80;
                    i += pickUpNearPoly2;
                }
            }
        }
        int i5 = 0;
        for (;;)
        {
            if (i5 >= 4)
                return i;
            loopTurned();
            Pointer<CEditGround> editGround((i5 << 2) + self);
            int n6 = editGround.address + 4;
            if (editGround->areas[0])
            {
                sceVu0AddVector(frame + 0x90, a2, a2 + 16);
                int n7 = frame + 0x90;
                sceVu0ScaleVector(n7, n7, 0.5f);
                i += CEditArea_PickUpPoly3(Element(CEditGround, areas, uint32_t(n6)), i2, asFloat(Pointer<FVector>(frame + 0x90)->x), asFloat(Member(FVector, y, frame + 0x94)), asFloat(Member(FVector, z, frame + 0x98)));
            }
            i5++;
        }
    }
}
