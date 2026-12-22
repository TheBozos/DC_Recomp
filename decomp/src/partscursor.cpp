// The town editor's part cursor (CEditGround::DrawPartsCursor): the part held drawn where it would go, the cursor
// eased towards it. A word it sets once (-1, never read) and its flag left guest RAM for the native world (world.h:
// partsCursor...); this routine is their only reader and writer.
#include "dc/decomp/ps2float.h"
#include "dc/decomp/functions.h"
#include "dc/decomp/globals.h"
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

    // void CEditGround::DrawPartsCursor(int part, float *pos, float *cursor, int place, float *at, int area): for a
    // part (0..23) over an area of the editor (GetArea at pos), placeable there (CheckAreaRect): pos snapped to the
    // grid (half a unit more for an odd size), lifted 5; the part drawn there (its colour and matrix kept when it
    // cannot be placed: the 0x26AE80 colour), the cursor (CPartsCursor::Draw) when the area is the one shown; the
    // cursor eased towards pos + 50 up. In any other case the cursor is set to pos. Then the part's model (its frame
    // named 0x29B428 kept at 2 while a house's is drawn) moved to `at` and drawn. s2 this, s6 part, s1 pos, s0 cursor,
    // s5 place, s3 the area, s4 the part's data, fp its height, s7 the part under the cursor.
    DC_FUNCTION(0x1a3f30, "DrawPartsCursor__11CEditGroundFiPfPfiPfi", void, CEditGround_DrawPartsCursor, (Pointer<CEditGround> self, int part, int pos3, int cursor, int place, int at2, int area))
    {
        Frame<0x1b0> frame;
        Pointer<uint32_t> values(frame + 0xe0);
        Pointer<uint32_t> values2(frame + 0xf0);
        Pointer<FMatrix> matrix(frame + 0x100);
        Pointer<FMatrix> matrix2(frame + 0x140);
        Pointer<FVector> vector(frame + 0x180);
        Pointer<FVector> vector2(frame + 0x190);
        Pointer<FVector> vector3(frame + 0x1a0);
        World &w = world();
        uint32_t n = area;
        if (!w.partsCursorStarted)
        {
            w.partsCursorWord = -1;
            w.partsCursorStarted = 1;
        }
        if (part < 0 || part >= 24)
        {
            sceVu0CopyVector(cursor, pos3);
            return;
        }
        int areaCode = CEditGround_GetAreaCode(self, asFloat(*Pointer<uint32_t>(pos3)), asFloat(*Pointer<uint32_t>(pos3 + 4)), asFloat(*Pointer<uint32_t>(pos3 + 8)));
        if (areaCode < 0)
        {
            sceVu0CopyVector(cursor, pos3);
            return;
        }
        int areas = self->areas[areaCode].address;
        int n2 = part * 7;
        Pointer<CMapParts> mapParts(self->partsTable.address + n2 * 96);
        uint32_t width = CMapParts_GetWidth(mapParts);
        int height = CMapParts_GetHeight(mapParts);
        if (!CEditArea_CheckAreaRect(areas, asFloat(*Pointer<uint32_t>(pos3)), asFloat(*Pointer<uint32_t>(pos3 + 4)), asFloat(*Pointer<uint32_t>(pos3 + 8)), width, height))
        {
            sceVu0CopyVector(cursor, pos3);
            return;
        }
        CEditArea_GetPos(areas, values2, asFloat(*Pointer<uint32_t>(pos3)), asFloat(*Pointer<uint32_t>(pos3 + 4)), asFloat(*Pointer<uint32_t>(pos3 + 8)));
        int parts2 = CEditArea_CheckParts(areas, mapParts, asFloat(*Pointer<uint32_t>(pos3)), asFloat(*Pointer<uint32_t>(pos3 + 4)), asFloat(*Pointer<uint32_t>(pos3 + 8)), place);
        int partsID = CEditArea_SearchPartsID(areas, asFloat(*Pointer<uint32_t>(pos3)), asFloat(*Pointer<uint32_t>(pos3 + 4)), asFloat(*Pointer<uint32_t>(pos3 + 8)));
        if (mapParts->partsKind == 5)
        {
            // A kind 5 part (deleting): placeable only where CheckDelete finds nothing and over a part of kind 1.
            if (CheckDelete(areas, mapParts, asFloat(*Pointer<uint32_t>(pos3)), asFloat(*Pointer<uint32_t>(pos3 + 4)), asFloat(*Pointer<uint32_t>(pos3 + 8))))
                parts2 = 0;
            if (partsID >= 0 && self->parts[partsID].index != 1)
                parts2 = 0;
        }
        int partsInfo = self->partsInfo.address;
        if (partsInfo)
        {
            Pointer<EditPartRecord> partsInfo2(CEditPartsInfo_GetPartsInfo(partsInfo, part));
            if (partsInfo2)
            {
                // Placeable only while fewer than its limit are placed.
                parts2 = parts2 & partsInfo2->placedCount < partsInfo2->totalCount;
            }
        }
        CEditArea_GetPos2(areas, values, values2[0], values2[1], values2[2]);
        *Pointer<uint32_t>(pos3) = values[0];
        *Pointer<uint32_t>(pos3 + 4) = (5.0f + asFloat(values[1])).bits;
        *Pointer<uint32_t>(pos3 + 8) = values[2];
        *Pointer<uint32_t>(pos3 + 12) = 0;
        int n3 = *Pointer<uint32_t>(mapParts.address + (parts2 ? 252 : 256));
        uint64_t n4 = uint64_t(int(width));
        uint64_t n5 = uint64_t(int(n4) & 1);
        if (int64_t(n4) < 0 && n5)
            n5 = uint64_t(int(uint32_t(n5) - 2));
        if (n5 == 1)
        {
            Float f2 = 0.5f * CEditArea_GetUnitSize(areas);
            *Pointer<uint32_t>(pos3) = (asFloat(*Pointer<uint32_t>(pos3)) + f2).bits;
        }
        uint64_t n6 = uint64_t(height);
        uint64_t n7 = uint64_t(int(n6) & 1);
        if (int64_t(n6) < 0 && n7)
            n7 = uint64_t(int(uint32_t(n7) - 2));
        if (n7 == 1)
        {
            Float f2 = 0.5f * CEditArea_GetUnitSize(areas);
            *Pointer<uint32_t>(pos3 + 8) = (asFloat(*Pointer<uint32_t>(pos3 + 8)) + f2).bits;
        }
        if (!parts2)
        {
            MGGetAmbient(vector);
            MGGetPLight(matrix, matrix2);
            copyBytes(vector2, 0x26ae80, 16);
            MGSetAmbient(vector2);
            MGSetPLight(g_mgZeroMatrix, g_mgZeroMatrix);
        }
        self->word20748 = CEditArea_GetUnitSize(areas);
        if (self->groundModelState == n)
            CPartsCursor_Draw(AddressOf(self, groundModelState), pos3, width, height);
        if (!parts2)
        {
            MGSetAmbient(vector);
            MGSetPLight(matrix, matrix2);
        }
        *Pointer<uint32_t>(pos3 + 4) = (asFloat(*Pointer<uint32_t>(pos3 + 4)) + 50.0f).bits;
        sceVu0CopyVector(vector3, pos3);
        Float x4 = vector3->x;
        Float f2 = x4 - asFloat(*Pointer<uint32_t>(cursor));
        if ((f2 < 0.0f ? -f2 : f2) < 1.0f)
            *Pointer<uint32_t>(cursor) = x4.bits;
        else
            *Pointer<uint32_t>(cursor) = (asFloat(*Pointer<uint32_t>(cursor)) + f2 / 8.0f).bits;
        Float y4 = vector3->y;
        Float f3 = y4 - asFloat(*Pointer<uint32_t>(cursor + 4));
        if ((f3 < 0.0f ? -f3 : f3) < 1.0f)
            *Pointer<uint32_t>(cursor + 4) = y4.bits;
        else
            *Pointer<uint32_t>(cursor + 4) = (asFloat(*Pointer<uint32_t>(cursor + 4)) + f3 / 8.0f).bits;
        Float z = vector3->z;
        Float f4 = z - asFloat(*Pointer<uint32_t>(cursor + 8));
        if ((f4 < 0.0f ? -f4 : f4) < 1.0f)
            *Pointer<uint32_t>(cursor + 8) = z.bits;
        else
            *Pointer<uint32_t>(cursor + 8) = (asFloat(*Pointer<uint32_t>(cursor + 8)) + f4 / 8.0f).bits;
        // The part's model, when the area is the one shown and the part is one of the placeable kinds.
        if (mapParts->category != n)
            return;
        int partsKind = mapParts->partsKind;
        if (!n3)
            return;
        if (partsKind == 2)
            return;
        if (partsKind == 3)
            return;
        int frame2 = 0;
        uint32_t n8 = 0;
        if (partsKind == 5)
        {
            frame2 = CFrame_SearchFrame(n3, 0x29b428 /* "kawa" */);
            if (frame2)
            {
                n8 = *Pointer<int16_t>(frame2 + 176);
                *Pointer<uint16_t>(frame2 + 176) = 2;
            }
            if (partsID >= 0)
            {
                // The part under the cursor's virtual (vtable + 0x58)(its object at entry + 0x30, at).
                callAt<void>(self->parts[partsID].vtable->getRotationPtr, AddressOf(self, parts[partsID]), at2);
            }
        }
        CFrame_SetPosition(n3, cursor);
        CFrame_SetRotation(n3, asFloat(*Pointer<uint32_t>(at2)), asFloat(*Pointer<uint32_t>(at2 + 4)), asFloat(*Pointer<uint32_t>(at2 + 8)));
        MGDraw(n3);
        if (!frame2)
            return;
        *Pointer<uint16_t>(frame2 + 176) = n8;
    }

    // CEditGround::MakePartsBox(): it calls CEditArea::MakePartsBox.
    DC_FUNCTION(0x1a2c10, "MakePartsBox__11CEditGroundFv", void, CEditGround_MakePartsBox, (Pointer<CEditGround> self))
    {
        for (int i = 0; turn(i < 4); i++)
        {
            int areas = self->areas[i].address;
            if (areas)
                CEditArea_MakePartsBox(areas);
        }
    }

    // CEditGround::GetPartsBox(CBoxVu0 *, float, float, float): it calls CEditGround::GetAreaCode,
    // CEditArea::GetPartsBox.
    DC_FUNCTION(0x1a2c80, "GetPartsBox__11CEditGroundFP7CBoxVu0fff", void, CEditGround_GetPartsBox, (Pointer<CEditGround> self, Pointer<BoxCorners> a1, Float a2, Float a3, Float a4))
    {
        int areaCode = CEditGround_GetAreaCode(self, a2, a3, a4);
        if (areaCode >= 0)
        {
            int areas = self->areas[areaCode].address;
            if (!areas)
                return;
            CEditArea_GetPartsBox(areas, a1);
            return;
        }
        a1->maxZ = 0.0f;
        a1->maxY = 0.0f;
        a1->maxX = 0.0f;
        a1->maxW = 1.0f;
        a1->minZ = 0.0f;
        a1->minY = 0.0f;
        a1->minX = 0.0f;
        a1->minW = 1.0f;
    }

    // CEditGround::GetPeoplePos(int, float *): it calls CEditGround::GetPartsObject, sceVu0CopyVector,
    // CMapParts::GetPosition, CFrame::SetPosition, CFrame::SetRotation, CFrame::GetWorldPosition, CFrame::GetRotation,
    // AngleLimit.
    DC_FUNCTION(0x1a2d10, "GetPeoplePos__11CEditGroundFiPf", int, CEditGround_GetPeoplePos, (Pointer<CEditGround> self, int a1, int a2))
    {
        Frame<0x70> frame;
        Pointer<FVector> vector(frame + 0x50);
        Pointer<FVector> vector2(frame + 0x60);
        int i = 0;
        Pointer<EdEventPoint> peoplePoints;
        for (;;)
        {
            if (i >= self->peoplePointCount)
                return 0;
            loopTurned();
            peoplePoints = self->peoplePoints[i];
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
        sceVu0CopyVector(a2, AddressOf(peoplePoints, hourFrom));
        int frames = object->frames[0].address;
        if (!frames)
            return 0;
        CMapParts_GetPosition(object, vector);
        CFrame_SetPosition(frames, vector);
        callAt<void>(object->vtable->getRotationPtr, object, vector);
        CFrame_SetRotation(frames, vector->x, vector->y, vector->z);
        *Pointer<uint32_t>(a2 + 12) = 0x3f800000;
        CFrame_GetWorldPosition(frames, a2, a2);
        CFrame_GetRotation(frames, vector2);
        *Pointer<uint32_t>(a2 + 12) = AngleLimit(vector2->y + peoplePoints->point.y).bits;
        return peoplePoints.address;
    }

    // CEditGround::DrawBaseGround(): it calls CEditArea::DrawGrid.
    DC_FUNCTION(0x1a2ea0, "DrawBaseGround__11CEditGroundFv", void, CEditGround_DrawBaseGround, (Pointer<CEditGround> self))
    {
        for (int i = 0; turn(i < 4); i++)
        {
            int areas = self->areas[i].address;
            if (!areas)
                return;
            CEditArea_DrawGrid(areas);
        }
    }

    // CEditGround::Draw(float, int, int, int, int, int): it calls CMapParts::DrawParts, CMapParts::GetPosition,
    // DistVector, CMapParts::ChangeDigData, MGGetAmbient, MGSetAmbient.
    DC_FUNCTION(0x1a2f10, "Draw__11CEditGroundFfiiiii", void, CEditGround_Draw, (Pointer<CEditGround> self, Float a1, int a2, int a3, int a4, int a5, int a6))
    {
        Frame<0xd0> frame;
        Pointer<FVector> vector(frame + 0x90);
        Pointer<FVector> vector2(frame + 0xa0);
        Pointer<FVector> vector3(frame + 0xb0);
        Pointer<FVector> vector4(frame + 0xc0);
        copyBytes(vector, 0x26ae60, 16);
        for (int i = 0; turn(i < 64); i++)
        {
            if (self->moreParts[i].category == a2)
                CMapParts_DrawParts(AddressOf(self, moreParts[i]), a1, vector, a5, a6, 0);
        }
        int i = int(AddressOf(self, parts[0]).address);
        int i2 = 0;
        while (turn(i2 < 128))
        {
            if (*Pointer<uint32_t>(i + 228) == a2 && int(*Pointer<uint32_t>(i + 232)) >= 0)
            {
                int n = *Pointer<uint32_t>(i + 244);
                if (n < 0 || self->areaShown[n])
                {
                    if (self->clipDist > 0.0f)
                    {
                        CMapParts_GetPosition(i, vector2);
                        Float distVector2 = DistVector2(vector2, AddressOf(self, clipX));
                        if (distVector2 > self->clipDist && !CMapParts_ChangeDigData(i))
                            goto L1;
                    }
                    copyBytes(vector4, 0x26ae70, 16);
                    MGGetAmbient(vector3);
                    if (self->focusPart == i2)
                        MGSetAmbient(vector4);
                    CMapParts_DrawParts(i, a1, vector, a3, a4, 0);
                    MGSetAmbient(vector3);
                }
            }
        L1:
            i2++;
            i += 672;
        }
    }

    // CEditGround::StepWater(): it calls CWater::CheckClip, fptosi, rand, CWater::Shake, CWater::Hamon.
    DC_FUNCTION(0x1a3150, "StepWater__11CEditGroundFv", void, CEditGround_StepWater, (int self))
    {
        Pointer<CGroundWater> groundWater(self + 0x15040);
        int i = 0;
        while (turn(i < 4))
        {
            if (groundWater->on && !CWater_CheckClip(AddressOf(groundWater, water)))
            {
                for (int i2 = 0; turn(i2 < 4); i2++)
                {
                    if (0.0f == groundWater->shakes[i2].height && 0.0f == groundWater->shakes[i2].spread)
                        break;
                    int fptosi2 = fptosi(groundWater->shakes[i2].row);
                    int fptosi3 = fptosi(groundWater->shakes[i2].column);
                    if (fptosi2 < 0)
                        fptosi2 = fptosi(Float(groundWater->water.rows) * Float(rand()) / 2.1474836e+09f);
                    if (fptosi3 < 0)
                        fptosi3 = fptosi(Float(groundWater->water.rows) * Float(rand()) / 2.1474836e+09f);
                    Float f2 = Float(rand());
                    CWater_Shake(AddressOf(groundWater, water), fptosi2, fptosi3, groundWater->shakes[i2].height + groundWater->shakes[i2].spread * f2 / 2.1474836e+09f);
                }
                CWater_Hamon(AddressOf(groundWater, water));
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
        Pointer<FVector> vector(frame + 0x60);
        Pointer<FVector> vector2(frame + 0x70);
        Pointer<FVector> vector3(frame + 0x80);
        Pointer<FVector> vector4(frame + 0x90);
        int i = int(AddressOf(self, waters[0]).address);
        CCamera_GetPos(a1, vector);
        CCamera_GetDir(a1, vector3);
        vector3->y = 0.0f;
        sceVu0Normalize(vector3, vector3);
        int i2 = 0;
        while (turn(i2 < 4))
        {
            if (*Pointer<uint32_t>(i + 32))
            {
                int n = i + 144;
                sceVu0CopyVector(vector2, i + 64);
                int n2 = *Pointer<uint32_t>(i + 52);
                if (n2 < 0)
                {
                    if (*Pointer<uint32_t>(i + 36))
                        vector2->x = vector->x + 50.0f * vector3->x;
                    if (*Pointer<uint32_t>(i + 40))
                        vector2->y = vector->y;
                    if (*Pointer<uint32_t>(i + 44))
                        vector2->z = vector->z + 50.0f * vector3->z;
                    CFrame_SetRotation(n + 176, 0.0f, 0.0f, 0.0f);
                    CFrame_SetPosition(n + 176, vector2);
                }
                else
                {
                    Pointer<CMapParts> partsObject(CEditGround_GetPartsObject(self, n2));
                    if (!partsObject)
                        goto L1;
                    int subFrame = partsObject->subFrame.address;
                    if (subFrame && *Pointer<uint8_t>(i))
                    {
                        Pointer<CFrame> frame2(CFrame_SearchFrame(subFrame, i));
                        if (frame2 && !(frame2->attr.drawFlags & 1))
                            goto L1;
                    }
                    CMapParts_GetPosition(partsObject, vector4);
                    if (self->clipDist > 0.0f)
                    {
                        Float distVector2 = DistVector2(vector4, AddressOf(self, clipX));
                        if (distVector2 > self->clipDist && !CMapParts_ChangeDigData(partsObject))
                            goto L1;
                    }
                    sceVu0AddVector(vector2, vector2, vector4);
                    CFrame_SetPosition(n + 176, vector2);
                    callAt<void>(partsObject->vtable->getRotationPtr, partsObject, vector4, vector4);
                    CFrame_SetRotation(n + 176, vector4->x, vector4->y, vector4->z);
                }
                CWater_DrawVu1(n, g_mgRenderInfo, GetVif1Packet(), 0);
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
        Pointer<FVector> vector(frame + 0x80);
        Pointer<FVector> vector2(frame + 0x90);
        Pointer<CMapParts> mapParts = AddressOf(self, parts[0]);
        int i = 0;
        while (turn(i < 128))
        {
            if (self->waterOff)
                break;
            if (mapParts->index >= 0)
            {
                int areaNo = mapParts->areaNo;
                if (areaNo < 0 || self->areaShown[areaNo])
                {
                    Pointer<CMapParts> mapParts2(self->riverParts + 4704);
                    CMapParts_GetPosition(mapParts, vector);
                    int partsKind = mapParts->partsKind;
                    if (partsKind != 4)
                    {
                        if (partsKind == 3 || partsKind == 5 || partsKind == 2)
                        {
                            callAt<void>(mapParts2->vtable->setPositionPtr, mapParts2, vector);
                            callAt<void>(mapParts2->vtable->draw, mapParts2);
                        }
                    }
                    else if (mapParts->areaNo >= 0 && CMapParts_GetWidth(mapParts) == 2 && CMapParts_GetHeight(mapParts) == 2)
                    {
                        Float unitSize = CEditArea_GetUnitSize(self->areas[mapParts->areaNo]);
                        Float f2 = 0.5f * unitSize;
                        vector->x += f2;
                        vector->z += f2;
                        callAt<void>(mapParts2->vtable->setPositionPtr, mapParts2, vector);
                        callAt<void>(mapParts2->vtable->draw, mapParts2);
                        sceVu0CopyVector(vector2, vector);
                        vector2->x = vector->x - unitSize;
                        callAt<void>(mapParts2->vtable->setPositionPtr, mapParts2, vector2);
                        callAt<void>(mapParts2->vtable->draw, mapParts2);
                        vector2->z = vector->z - unitSize;
                        callAt<void>(mapParts2->vtable->setPositionPtr, mapParts2, vector2);
                        callAt<void>(mapParts2->vtable->draw, mapParts2);
                        vector2->x = vector->x;
                        callAt<void>(mapParts2->vtable->setPositionPtr, mapParts2, vector2);
                        callAt<void>(mapParts2->vtable->draw, mapParts2);
                    }
                }
            }
            i++;
            mapParts = Pointer<CMapParts>(mapParts.address + 672);
        }
        for (int i2 = 0; turn(i2 < 64); i2++)
        {
            if (self->moreParts[i2].category == a1)
                callAt<void>(self->moreParts[i2].vtable->draw, AddressOf(self, moreParts[i2]));
        }
    }

    // CEditGround::DrawRipple(int): it calls CMapParts::GetPosition, DistVector, CMapParts::ChangeDigData,
    // CFrame::SetPosition, CMapParts::GetRotY, CMapParts::SetRotY, CFrame::SetRotation, MGDraw.
    DC_FUNCTION(0x1a3940, "DrawRipple__11CEditGroundFi", void, CEditGround_DrawRipple, (Pointer<CMapParts> self, int a1))
    {
        Frame<0x80> frame;
        Pointer<FVector> vector(frame + 0x60);
        Pointer<FVector> vector2(frame + 0x70);
        Pointer<CMapParts> mapParts = AddressOf(self, acceleration).as<CMapParts>();
        int i = 0;
        while (turn(i < 128))
        {
            if (Pointer<CEditGround>(self.address)->waterOff)
                break;
            if (mapParts->index >= 0 && mapParts->subFrame && mapParts->shown)
            {
                int areaNo = mapParts->areaNo;
                if (areaNo < 0 || Pointer<CEditGround>(self.address)->areaShown[areaNo])
                {
                    if (Pointer<CEditGround>(self.address)->clipDist > 0.0f)
                    {
                        CMapParts_GetPosition(mapParts, vector2);
                        Float distVector2 = DistVector2(vector2, self.address + 0x15f20);
                        if (distVector2 > Pointer<CEditGround>(self.address)->clipDist && !CMapParts_ChangeDigData(mapParts))
                            goto L1;
                    }
                    if (mapParts->subFrame)
                    {
                        CMapParts_GetPosition(mapParts, vector);
                        CFrame_SetPosition(mapParts->subFrame, vector);
                        CMapParts_SetRotY(mapParts, CMapParts_GetRotY(mapParts));
                        callAt<void>(mapParts->vtable->getRotationPtr, mapParts, vector);
                        CFrame_SetRotation(mapParts->subFrame, vector->x, vector->y, vector->z);
                        MGDraw(mapParts->subFrame);
                    }
                }
            }
        L1:
            i++;
            mapParts = Pointer<CMapParts>(mapParts.address + 672);
        }
        for (int i2 = 0; turn(i2 < 64); i2++)
        {
            if (Member(CMapParts, category, i2 * 672 + self.address + 0x16024) == a1 && Member(CMapParts, subFrame, i2 * 672 + self.address + 0x16044) && Member(CMapParts, shown, i2 * 672 + self.address + 0x16004))
            {
                CMapParts_GetPosition(i2 * 672 + self.address + 0x15f40, vector);
                CFrame_SetPosition(Member(CMapParts, subFrame, i2 * 672 + self.address + 0x16044), vector);
                callAt<void>(Pointer<CMapParts>(i2 * 672 + self.address + 0x15f40)->vtable->getRotationPtr, i2 * 672 + self.address + 0x15f40, vector);
                CFrame_SetRotation(Member(CMapParts, subFrame, i2 * 672 + self.address + 0x16044), vector->x, vector->y, vector->z);
                MGDraw(Member(CMapParts, subFrame, i2 * 672 + self.address + 0x16044));
            }
        }
    }

    // CEditGround::DrawShadow(int, float, float): it calls CMapParts::GetPosition, DistVector,
    // CMapParts::ChangeDigData, sceVu0ApplyMatrix, CMapObject::DrawShade, CMapObject::DrawShadow, sceVu0CopyVector.
    DC_FUNCTION(0x1a3be0, "DrawShadow__11CEditGroundFiff", void, CEditGround_DrawShadow, (Pointer<CEditGround> self, int a1, Float a2, Float a3))
    {
        Frame<0xa0> frame;
        Pointer<FVector> vector(frame + 0x70);
        Pointer<FVector> vector2(frame + 0x80);
        Pointer<FVector> vector3(frame + 0x90);
        Float f2 = a2;
        if (f2 < 1.0f)
            f2 = Float(-10000000);
        Pointer<CMapParts> mapParts = AddressOf(self, parts[0]);
        int i = 0;
        while (turn(i < 128))
        {
            if (mapParts->category >= 0 && mapParts->index >= 0)
            {
                int areaNo = mapParts->areaNo;
                if (areaNo < 0 || self->areaShown[areaNo])
                {
                    if (self->clipDist > 0.0f)
                    {
                        CMapParts_GetPosition(mapParts, vector3);
                        Float distVector2 = DistVector2(vector3, AddressOf(self, clipX));
                        if (distVector2 > self->clipDist && !CMapParts_ChangeDigData(mapParts))
                            goto L1;
                    }
                    CMapParts_GetPosition(mapParts, vector);
                    vector->w = 1.0f;
                    sceVu0ApplyMatrix(vector2, AddressOf(g_mgRenderInfo, gap004[12]), vector);
                    if (mapParts->word120 > 0.0f && !a1)
                    {
                        Float distVector = DistVector(vector2);
                        if (mapParts->word120 < distVector)
                            goto L1;
                    }
                    Float z = vector2->z;
                    if (z > f2 && z < a3)
                    {
                        CMapObject_DrawShade(mapParts);
                        if (mapParts->extraModelA)
                        {
                            int n = a1 != 0;
                            if (vector2->z > 300.0f)
                                n = 1;
                            CMapObject_DrawShadow(mapParts, n);
                        }
                    }
                }
            }
        L1:
            i++;
            mapParts = Pointer<CMapParts>(mapParts.address + 672);
        }
        for (int i2 = 0; turn(i2 < 64); i2++)
        {
            if (Pointer<CMapObject>(int(AddressOf(self, moreParts[i2]).address))->category >= 0 && Pointer<CMapObject>(int(AddressOf(self, moreParts[i2]).address))->index >= 0)
            {
                sceVu0CopyVector(vector, AddressOf(self, moreParts[i2].positionX));
                vector->w = 1.0f;
                sceVu0ApplyMatrix(vector2, AddressOf(g_mgRenderInfo, gap004[12]), vector);
                Float z = vector2->z;
                if (z > f2 && z < a3)
                {
                    CMapObject_DrawShade(AddressOf(self, moreParts[i2]));
                    if (Pointer<CMapObject>(int(AddressOf(self, moreParts[i2]).address))->shadowFrame)
                    {
                        int n = a1 != 0;
                        if (vector2->z > 300.0f)
                            n = 1;
                        CMapObject_DrawShadow(AddressOf(self, moreParts[i2]), n);
                    }
                }
            }
        }
    }

    // CEditGround::DrawEffect(CCameraFollow *, float, CEffectGroup *): it calls CMapParts::GetPosition, DistVector,
    // CMapParts::DrawEffect.
    DC_FUNCTION(0x1a4610, "DrawEffect__11CEditGroundFP13CCameraFollowfP12CEffectGroup", void, CEditGround_DrawEffect, (Pointer<CEditGround> self, int a1, Float a2, int a3))
    {
        Frame<0x80> frame;
        Pointer<FVector> vector(frame + 0x70);
        int i = int(AddressOf(self, parts[0]).address);
        int i2 = 0;
        while (turn(i2 < 128))
        {
            int n = *Pointer<uint32_t>(i + 244);
            if (n < 0 || self->areaShown[n])
            {
                if (self->clipDist > 0.0f)
                {
                    CMapParts_GetPosition(i, vector);
                    Float distVector2 = DistVector2(vector, AddressOf(self, clipX));
                    if (distVector2 > self->clipDist)
                        goto L1;
                }
                CMapParts_DrawEffect(i, a1, a2, a3);
            }
        L1:
            i2++;
            i += 672;
        }
        for (int i3 = 0; turn(i3 < 64); i3++)
        {
            int n = i3 * 7;
            CMapParts_DrawEffect(self.address + n * 96 + 0x15f40, a1, a2, a3);
        }
    }

    // CEditGround::Save(char *): it calls CMapParts::GetPosition, WriteFile.
    DC_FUNCTION(0x1a4780, "Save__11CEditGroundFPc", void, CEditGround_Save, (Pointer<CMapParts> self, int a1))
    {
        Frame<0x1020> frame;
        Pointer<TownPartsFile> townPartsFile(frame + 0x70);
        Pointer<FVector> vector(frame + 0x1010);
        Pointer<TownPartsRecord> townPartsRecord(townPartsFile.address + 8);
        townPartsFile->recordsOffset = 8;
        townPartsFile->count = 0;
        for (int i = 0; turn(i < 128); i++)
        {
            int index = Member(CMapParts, index, self.address + i * 672 + 280);
            if (index >= 0)
            {
                int partsKind = Member(CMapParts, partsKind, self.address + i * 672 + 328);
                if (partsKind > 0)
                {
                    for (int i2 = 0; turn(i2 < 24); i2++)
                    {
                        int n = i2 * 7;
                        Pointer<CMapParts> mapParts(n * 96 + Pointer<CEditGround>(self.address)->partsTable.address);
                        if (partsKind == mapParts->partsKind)
                        {
                            index = mapParts->index;
                            break;
                        }
                    }
                }
                CMapParts_GetPosition(self.address + i * 672 + 48, vector);
                townPartsRecord->partsNo = index;
                townPartsRecord->turns = Member(CMapParts, turns, int(AddressOf(self, gap124[i * 672 + 4]).address));
                townPartsRecord->x = vector->x;
                townPartsRecord->y = vector->y;
                townPartsRecord->z = vector->z;
                townPartsRecord = Pointer<TownPartsRecord>(townPartsRecord.address + 16);
                townPartsFile->count++;
            }
        }
        townPartsRecord->partsNo = -1;
        townPartsRecord->turns = -1;
        townPartsRecord->x = 0.0f;
        townPartsRecord->y = 0.0f;
        townPartsRecord->z = 0.0f;
        townPartsFile->size = townPartsRecord.address + 16 - townPartsFile.address;
        WriteFile(0x29b430 /* "host0:y:/ps2/dc_data/gdata0.edt" */, townPartsFile, townPartsFile->size);
    }

    // CEditGround::Load(char *): it calls CEditGround::Clear, LoadFile2, CMapParts::ChangeAltData,
    // CEditGround::SetMapParts, CEditArea::RemakeGrid.
    DC_FUNCTION(0x1a4910, "Load__11CEditGroundFPc", void, CEditGround_Load, (Pointer<CEditGround> self, int a1))
    {
        Frame<0x1000> frame;
        Pointer<uint8_t> bytes(frame + 0x60);
        CEditGround_Clear(self);
        Pointer<TownPartsFile> townPartsFile(bytes.address);
        if (a1)
            townPartsFile = Pointer<TownPartsFile>(a1);
        else if (!LoadFile2(0x29b450 /* "gdata0.edt" */, townPartsFile, 0, 0))
            return;
        int n = townPartsFile.address + townPartsFile->recordsOffset;
        Pointer<TownPartsRecord> townPartsRecord(n);
        int i = 0;
        while (turn(i < townPartsFile->count))
        {
            int partsNo = townPartsRecord->partsNo;
            if (partsNo < 0 || partsNo >= 24)
                break;
            int n2 = partsNo * 7;
            if (CMapParts_ChangeAltData(self->partsTable.address + n2 * 96))
                CEditGround_SetMapParts(self, townPartsRecord->partsNo, 1.0f + townPartsRecord->x, townPartsRecord->y, 1.0f + townPartsRecord->z, townPartsRecord->turns);
            i++;
            townPartsRecord = Pointer<TownPartsRecord>(townPartsRecord.address + 16);
        }
        Pointer<TownPartsRecord> townPartsRecord2(n);
        int i2 = 0;
        while (turn(i2 < townPartsFile->count))
        {
            int partsNo = townPartsRecord2->partsNo;
            if (partsNo < 0 || partsNo >= 24)
                break;
            int n2 = AddressOf(self->partsTable, partsKind).address;
            int n3 = *Pointer<uint32_t>(n2 + partsNo * 672);
            if (n3 != 3 && n3 != 5)
                CEditGround_SetMapParts(self, partsNo, 1.0f + townPartsRecord2->x, townPartsRecord2->y, 1.0f + townPartsRecord2->z, townPartsRecord2->turns);
            else
            {
                for (int i3 = 0; turn(i3 < 24); i3++)
                {
                    if (*Pointer<uint32_t>(n2 + i3 * 672) == 2)
                    {
                        CEditGround_SetMapParts(self, i3, 1.0f + townPartsRecord2->x, townPartsRecord2->y, 1.0f + townPartsRecord2->z, townPartsRecord2->turns);
                        break;
                    }
                }
            }
            i2++;
            townPartsRecord2 = Pointer<TownPartsRecord>(townPartsRecord2.address + 16);
        }
        Pointer<TownPartsRecord> townPartsRecord3(n);
        int i3 = 0;
        while (turn(i3 < townPartsFile->count))
        {
            int partsNo = townPartsRecord3->partsNo;
            if (partsNo < 0 || partsNo >= 24)
                break;
            int partsKind = Pointer<CMapParts>(partsNo * 672 + self->partsTable.address)->partsKind;
            if (partsKind == 5 || partsKind == 3)
                CEditGround_SetMapParts(self, partsNo, 1.0f + townPartsRecord3->x, townPartsRecord3->y, 1.0f + townPartsRecord3->z, townPartsRecord3->turns);
            i3++;
            townPartsRecord3 = Pointer<TownPartsRecord>(townPartsRecord3.address + 16);
        }
        for (int i4 = 0; turn(i4 < 4); i4++)
        {
            int areas = self->areas[i4].address;
            if (areas)
            {
                CEditArea_RemakeGrid(areas);
                CEditArea_RemakeGrid(self->areas[i4]);
            }
        }
    }

    // CEditGround::Save(int, CSaveData *): it calls CSaveData::GetParts, CMapParts::GetPosition.
    DC_FUNCTION(0x1a4c90, "Save__11CEditGroundFiP9CSaveData", void, CEditGround_Save2, (Pointer<CMapParts> self, int a1, int a2))
    {
        Frame<0x80> frame;
        Pointer<FVector> vector(frame + 0x60);
        Pointer<int> value(frame + 0x7c);
        Pointer<TownPartsRecord> parts2(CSaveData_GetParts(a2, a1, value));
        if (!parts2)
            return;
        for (int i = 0; turn(i < 128); i++)
        {
            int index = Member(CMapParts, index, self.address + i * 672 + 280);
            if (index >= 0)
            {
                int partsKind = Member(CMapParts, partsKind, self.address + i * 672 + 328);
                if (partsKind == 3 || partsKind == 2 || partsKind == 1)
                {
                    for (int i2 = 0; turn(i2 < 24); i2++)
                    {
                        int n = i2 * 7;
                        Pointer<CMapParts> mapParts(n * 96 + Pointer<CEditGround>(self.address)->partsTable.address);
                        if (partsKind == mapParts->partsKind)
                        {
                            index = mapParts->index;
                            break;
                        }
                    }
                }
                CMapParts_GetPosition(self.address + i * 672 + 48, vector);
                parts2->partsNo = index;
                parts2->turns = *Pointer<uint16_t>(int(AddressOf(self, gap124[i * 672 + 4]).address));
                parts2->x = vector->x;
                parts2->y = vector->y;
                parts2->z = vector->z;
                parts2 = Pointer<TownPartsRecord>(parts2.address + 16);
            }
        }
        parts2->partsNo = -1;
        parts2->turns = -1;
        parts2->x = 0.0f;
        parts2->y = 0.0f;
        parts2->z = 0.0f;
    }

    // CEditGround::Load(int, CSaveData *): it calls CSaveData::GetParts, CEditGround::Load.
    DC_FUNCTION(0x1a4e10, "Load__11CEditGroundFiP9CSaveData", void, CEditGround_Load2, (int self, int a1, int a2))
    {
        Frame<0x5050> frame;
        Pointer<TownPartsFile> townPartsFile(frame + 0x40);
        Pointer<uint8_t> bytes(frame + 0x48);
        Pointer<int> value(frame + 0x504c);
        Pointer<TownPartsRecord> townPartsRecord(bytes.address);
        Pointer<TownPartsRecord> parts2(CSaveData_GetParts(a2, a1, value));
        if (!parts2)
            return;
        townPartsFile->count = uint16_t(*value);
        townPartsFile->recordsOffset = 8;
        int i = 0;
        for (;;)
        {
            if (i >= *value)
            {
                townPartsRecord->partsNo = -1;
                townPartsRecord->turns = -1;
                CEditGround_Load(self, townPartsFile);
                return;
            }
            loopTurned();
            townPartsRecord->partsNo = uint16_t(parts2->partsNo);
            townPartsRecord->turns = uint16_t(parts2->turns);
            townPartsRecord->x = parts2->x;
            townPartsRecord->y = parts2->y;
            townPartsRecord->z = parts2->z;
            parts2 = Pointer<TownPartsRecord>(parts2.address + 16);
            townPartsRecord = Pointer<TownPartsRecord>(townPartsRecord.address + 16);
            i++;
        }
    }

    // CEditGround::PickUpPoly(CCPoly *, float, float, float): it calls CEditGround::PickUpPoly.
    DC_FUNCTION(0x1a4ee0, "PickUpPoly__11CEditGroundFP6CCPolyfff", int, CEditGround_PickUpPoly2, (int self, int a1, Float a2, Float a3, Float a4))
    {
        Frame<0x30> frame;
        Pointer<BoxCorners> boxCorners(frame + 0x10);
        boxCorners->maxX = 30.0f + a2;
        boxCorners->minX = a2 - 30.0f;
        boxCorners->maxZ = 30.0f + a4;
        boxCorners->minZ = a4 - 30.0f;
        boxCorners->maxY = 100.0f + a3;
        boxCorners->minY = a3 - 100.0f;
        return CEditGround_PickUpPoly(self, a1, boxCorners, 0);
    }

    // CEditGround::PickUpPoly(CCPoly *, CBoxVu0, int): it calls CMapObject::GetCollisionFrame, CMapParts::CheckBox,
    // CFrame::PickUpNearPoly, CMapParts::CheckBox2, CEditArea::PickUpPoly.
    DC_FUNCTION(0x1a4f50, "PickUpPoly__11CEditGroundFP6CCPoly7CBoxVu0i", int, CEditGround_PickUpPoly, (Pointer<CMapParts> self, int a1, int a2, int a3))
    {
        Frame<0xa0> frame;
        Pointer<Quad> values(frame + 0x80);
        Quad quad = *Pointer<Quad>(a2 + 16);
        values[0] = *Pointer<Quad>(a2);
        values[1] = quad;
        int i = 0;
        int i2 = a1;
        int i3 = int(AddressOf(self, acceleration).address);
        int i4 = 0;
        while (turn(i4 < 128))
        {
            if (int(*Pointer<uint32_t>(i3 + 232)) >= 0 && (!a3 || *Pointer<uint32_t>(i3 + 280)))
            {
                int collisionFrame = CMapObject_GetCollisionFrame(i3);
                if (collisionFrame && CMapParts_CheckBox(i3, values))
                {
                    int pickUpNearPoly = CFrame_PickUpNearPoly(collisionFrame, i2, values);
                    i2 += pickUpNearPoly * 80;
                    i += pickUpNearPoly;
                }
            }
            i4++;
            i3 += 672;
        }
        for (int i5 = 0; turn(i5 < 64); i5++)
        {
            if (Member(CMapParts, index, i5 * 672 + self.address + 0x16028) >= 0)
            {
                int n = i5 * 672 + self.address + 0x15f40;
                int collisionFrame = CMapObject_GetCollisionFrame(n);
                if (collisionFrame && CMapParts_CheckBox2(n, values))
                {
                    int pickUpNearPoly = CFrame_PickUpNearPoly(collisionFrame, i2, values);
                    i2 += pickUpNearPoly * 80;
                    i += pickUpNearPoly;
                }
            }
        }
        for (int i5 = 0; turn(i5 < 4); i5++)
        {
            int areas = Pointer<CEditGround>(self.address)->areas[i5].address;
            if (areas)
            {
                int pickUpPoly2 = CEditArea_PickUpPoly2(areas, i2, values);
                i2 += pickUpPoly2 * 80;
                i += pickUpPoly2;
            }
        }
        return i;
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
    DC_FUNCTION(0x1a5210, "PickUpCameraPoly__11CEditGroundFP6CCPolyR7CBoxVu0i", int, CEditGround_PickUpCameraPoly, (Pointer<CMapParts> self, int a1, int a2, int a3))
    {
        Frame<0xa0> frame;
        Pointer<FVector> vector(frame + 0x90);
        int i = 0;
        int i2 = a1;
        Pointer<CMapParts> mapParts = AddressOf(self, acceleration).as<CMapParts>();
        int i3 = 0;
        int collisionFrame2;
        while (turn(i3 < 128 && a3 & 2))
        {
            if (mapParts->index >= 0)
            {
                int collisionFrame22 = mapParts->collisionFrame2.address;
                if (!collisionFrame22)
                    collisionFrame2 = 0;
                else
                {
                    CFrame_SetPosition2(collisionFrame22, mapParts->positionX, mapParts->positionY, mapParts->positionZ);
                    CFrame_SetRotation(mapParts->collisionFrame2, mapParts->rotationX, mapParts->rotationY, mapParts->rotationZ);
                    collisionFrame2 = mapParts->collisionFrame2.address;
                }
                if (collisionFrame2 && CMapParts_CheckBox(mapParts, a2))
                {
                    int pickUpNearPoly = CFrame_PickUpNearPoly(collisionFrame2, i2, a2);
                    i2 += pickUpNearPoly * 80;
                    i += pickUpNearPoly;
                }
            }
            i3++;
            mapParts = Pointer<CMapParts>(mapParts.address + 672);
        }
        int collisionFrame22;
        for (int i4 = 0; turn(i4 < 64 && a3 & 1); i4++)
        {
            if (Member(CMapParts, index, i4 * 672 + self.address + 0x16028) >= 0)
            {
                int collisionFrame23 = Member(CMapParts, collisionFrame2, i4 * 672 + self.address + 0x1601c).address;
                if (!collisionFrame23)
                    collisionFrame22 = 0;
                else
                {
                    CFrame_SetPosition2(collisionFrame23, Member(CMapParts, positionX, i4 * 672 + self.address + 0x15f50), Member(CMapParts, positionY, i4 * 672 + self.address + 0x15f54), Member(CMapParts, positionZ, i4 * 672 + self.address + 0x15f58));
                    CFrame_SetRotation(Member(CMapParts, collisionFrame2, i4 * 672 + self.address + 0x1601c), Member(CMapParts, rotationX, i4 * 672 + self.address + 0x15fa0), Member(CMapParts, rotationY, i4 * 672 + self.address + 0x15fa4), Member(CMapParts, rotationZ, i4 * 672 + self.address + 0x15fa8));
                    collisionFrame22 = Member(CMapParts, collisionFrame2, i4 * 672 + self.address + 0x1601c).address;
                }
                if (collisionFrame22 && CMapParts_CheckBox(self.address + i4 * 672 + 0x15f40, a2))
                {
                    int pickUpNearPoly = CFrame_PickUpNearPoly(collisionFrame22, i2, a2);
                    i2 += pickUpNearPoly * 80;
                    i += pickUpNearPoly;
                }
            }
        }
        for (int i4 = 0; turn(i4 < 4); i4++)
        {
            if (Pointer<CEditGround>(self.address)->areas[i4])
            {
                sceVu0AddVector(vector, a2, a2 + 16);
                sceVu0ScaleVector(vector, vector, 0.5f);
                i += CEditArea_PickUpPoly3(Pointer<CEditGround>(self.address)->areas[i4], i2, vector->x, vector->y, vector->z);
            }
        }
        return i;
    }
}
