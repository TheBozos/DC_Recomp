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

    namespace
    {
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }

        // f12-f14: the position at s1.
        void position(const Call &call)
        {
            const uint32_t p = call.ctx->r[17].uw[0];
            call.ctx->fu[12] = word(call, p), call.ctx->fu[13] = word(call, p + 4), call.ctx->fu[14] = word(call, p + 8);
        }

    }

    // void CEditGround::DrawPartsCursor(int part, float *pos, float *cursor, int place, float *at, int area): for a
    // part (0..23) over an area of the editor (GetArea at pos), placeable there (CheckAreaRect): pos snapped to the
    // grid (half a unit more for an odd size), lifted 5; the part drawn there (its colour and matrix kept when it
    // cannot be placed: the 0x26AE80 colour), the cursor (CPartsCursor::Draw) when the area is the one shown; the
    // cursor eased towards pos + 50 up. In any other case the cursor is set to pos. Then the part's model (its frame
    // named 0x29B428 kept at 2 while a house's is drawn) moved to `at` and drawn. s2 this, s6 part, s1 pos, s0 cursor,
    // s5 place, s3 the area, s4 the part's data, fp its height, s7 the part under the cursor.
    DC_FUNCTION(0x1a3f30, "DrawPartsCursor__11CEditGroundFiPfPfiPfi", void, CEditGround_DrawPartsCursor, (Pointer<CEditGround> self, int part, Pointer<Float> pos, Pointer<Float> cursor, int place, Pointer<Float> at2, int area))
    {
        Frame<0x1b0> frame;
        Pointer<uint32_t> values(frame + 0xe0);
        Pointer<uint32_t> cell(frame + 0xf0);
        Pointer<FMatrix> light(frame + 0x100);
        Pointer<FMatrix> color(frame + 0x140);
        Pointer<FVector> color2(frame + 0x180);
        Pointer<FVector> color3(frame + 0x190);
        Pointer<FVector> vector(frame + 0x1a0);
        World &w = world();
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
        int areaCode = CEditGround_GetAreaCode(self, *pos, pos[1], pos[2]);
        if (areaCode < 0)
        {
            sceVu0CopyVector(cursor, pos);
            return;
        }
        Pointer<CEditArea> areas = self->areas[areaCode];
        Pointer<CMapParts> partsTable = self->partsTable;
        uint32_t width = CMapParts_GetWidth(partsTable + part);
        int height = CMapParts_GetHeight(partsTable + part);
        if (!CEditArea_CheckAreaRect(areas, *pos, pos[1], pos[2], width, height))
        {
            sceVu0CopyVector(cursor, pos);
            return;
        }
        CEditArea_GetPos(areas, cell, *pos, pos[1], pos[2]);
        int parts = CEditArea_CheckParts(areas, partsTable + part, *pos, pos[1], pos[2], place);
        int partsID = CEditArea_SearchPartsID(areas, *pos, pos[1], pos[2]);
        if (partsTable[part].partsKind == 5)
        {
            // A kind 5 part (deleting): placeable only where CheckDelete finds nothing and over a part of kind 1.
            if (CheckDelete(areas, partsTable + part, *pos, pos[1], pos[2]))
                parts = 0;
            if (partsID >= 0 && self->parts[partsID].index != 1)
                parts = 0;
        }
        if (self->partsInfo)
        {
            Pointer<EditPartRecord> partsInfo(CEditPartsInfo_GetPartsInfo(self->partsInfo, part));
            if (partsInfo)
            {
                // Placeable only while fewer than its limit are placed.
                parts = parts & partsInfo->placedCount < partsInfo->totalCount;
            }
        }
        CEditArea_GetPos2(areas, values, cell[0], cell[1], cell[2]);
        pos->bits = values[0];
        pos[1] = 5.0f + asFloat(values[1]);
        pos[2].bits = values[2];
        pos[3] = 0.0f;
        Pointer<CFrame> frame2(*Pointer<uint32_t>(partsTable.address + part * 672 + (parts ? 252 : 256)));
        uint64_t wide = uint64_t(int(width));
        uint64_t odd = uint64_t(int(wide) & 1);
        if (int64_t(wide) < 0 && odd)
            odd = uint64_t(int(uint32_t(odd) - 2));
        if (odd == 1)
        {
            Float unitSize = 0.5f * CEditArea_GetUnitSize(areas);
            *pos += unitSize;
        }
        uint64_t deep = uint64_t(height);
        uint64_t oddDepth = uint64_t(int(deep) & 1);
        if (int64_t(deep) < 0 && oddDepth)
            oddDepth = uint64_t(int(uint32_t(oddDepth) - 2));
        if (oddDepth == 1)
        {
            Float unitSize = 0.5f * CEditArea_GetUnitSize(areas);
            pos[2] += unitSize;
        }
        if (!parts)
        {
            MGGetAmbient(color2);
            MGGetPLight(light, color);
            *color3 = {60.0f, 60.0f, 60.0f, 128.0f};
            MGSetAmbient(color3);
            MGSetPLight(g_mgZeroMatrix, g_mgZeroMatrix);
        }
        self->cursorUnit = CEditArea_GetUnitSize(areas);
        if (self->groundModelState == area)
            CPartsCursor_Draw(AddressOf(self, groundModelState), pos, width, height);
        if (!parts)
        {
            MGSetAmbient(color2);
            MGSetPLight(light, color);
        }
        pos[1] += 50.0f;
        sceVu0CopyVector(vector, pos);
        Float x = vector->x;
        Float distance = x - *cursor;
        if ((distance < 0.0f ? -distance : distance) < 1.0f)
            *cursor = x;
        else
            *cursor += distance / 8.0f;
        Float y = vector->y;
        distance = y - cursor[1];
        if ((distance < 0.0f ? -distance : distance) < 1.0f)
            cursor[1] = y;
        else
            cursor[1] += distance / 8.0f;
        Float z = vector->z;
        distance = z - cursor[2];
        if ((distance < 0.0f ? -distance : distance) < 1.0f)
            cursor[2] = z;
        else
            cursor[2] += distance / 8.0f;
        // The part's model, when the area is the one shown and the part is one of the placeable kinds.
        if (partsTable[part].category != area)
            return;
        int partsKind = partsTable[part].partsKind;
        if (!frame2)
            return;
        if (partsKind == 2)
            return;
        if (partsKind == 3)
            return;
        Pointer<CFrame> frame3(nullptr);
        uint32_t drawFlags = 0;
        if (partsKind == 5)
        {
            frame3 = CFrame_SearchFrame(frame2, "kawa");
            if (frame3)
            {
                drawFlags = frame3->attr.drawFlags;
                frame3->attr.drawFlags = 2;
            }
            if (partsID >= 0)
            {
                // The part under the cursor's virtual (vtable + 0x58)(its object at entry + 0x30, at).
                self->parts[partsID].vtable->getRotationPtr(AddressOf(self, parts[partsID]), at2);
            }
        }
        CFrame_SetPosition(frame2, cursor);
        CFrame_SetRotation(frame2, *at2, at2[1], at2[2]);
        MGDraw(frame2);
        if (!frame3)
            return;
        frame3->attr.drawFlags = drawFlags;
    }

    // CEditGround::MakePartsBox(): it calls CEditArea::MakePartsBox.
    DC_FUNCTION(0x1a2c10, "MakePartsBox__11CEditGroundFv", void, CEditGround_MakePartsBox, (Pointer<CEditGround> self))
    {
        for (int area = 0; turn(area < 4); area++)
        {
            if (self->areas[area])
                CEditArea_MakePartsBox(self->areas[area]);
        }
    }

    // CEditGround::GetPartsBox(CBoxVu0 *, float, float, float): it calls CEditGround::GetAreaCode,
    // CEditArea::GetPartsBox.
    DC_FUNCTION(0x1a2c80, "GetPartsBox__11CEditGroundFP7CBoxVu0fff", void, CEditGround_GetPartsBox, (Pointer<CEditGround> self, Pointer<BoxCorners> boxCorners, Float x, Float y, Float z))
    {
        int areaCode = CEditGround_GetAreaCode(self, x, y, z);
        if (areaCode >= 0)
        {
            if (!self->areas[areaCode])
                return;
            CEditArea_GetPartsBox(self->areas[areaCode], boxCorners);
            return;
        }
        boxCorners->maxZ = 0.0f;
        boxCorners->maxY = 0.0f;
        boxCorners->maxX = 0.0f;
        boxCorners->maxW = 1.0f;
        boxCorners->minZ = 0.0f;
        boxCorners->minY = 0.0f;
        boxCorners->minX = 0.0f;
        boxCorners->minW = 1.0f;
    }

    // CEditGround::GetPeoplePos(int, float *): it calls CEditGround::GetPartsObject, sceVu0CopyVector,
    // CMapParts::GetPosition, CFrame::SetPosition, CFrame::SetRotation, CFrame::GetWorldPosition, CFrame::GetRotation,
    // AngleLimit.
    DC_FUNCTION(0x1a2d10, "GetPeoplePos__11CEditGroundFiPf", Pointer<EdEventPoint>, CEditGround_GetPeoplePos, (Pointer<CEditGround> self, int number, Pointer<Float> local))
    {
        Frame<0x70> frame;
        Pointer<FVector> position(frame + 0x50);
        Pointer<FVector> rotation(frame + 0x60);
        int peoplePoint = 0;
        Pointer<EdEventPoint> peoplePoints;
        for (;;)
        {
            if (peoplePoint >= self->peoplePointCount)
                return nullptr;
            loopTurned();
            peoplePoints = self->peoplePoints[peoplePoint];
            if (peoplePoints->kind == 1 && peoplePoints->param1 == number)
                break;
            peoplePoint++;
        }
        Pointer<CMapParts> object(peoplePoints->object);
        if (object->partsNo >= 0)
            object = Pointer<CMapParts>(CEditGround_GetPartsObject(self, object->partsNo));
        if (!object)
            return nullptr;
        sceVu0CopyVector(local, AddressOf(peoplePoints, hourFrom));
        Pointer<CFrame> frame2 = object->frames[0];
        if (!frame2)
            return nullptr;
        CMapParts_GetPosition(object, position);
        CFrame_SetPosition(frame2, position);
        object->vtable->getRotationPtr(object, position);
        CFrame_SetRotation(frame2, position->x, position->y, position->z);
        local[3] = 1.0f;
        CFrame_GetWorldPosition(frame2, local, local);
        CFrame_GetRotation(frame2, rotation);
        local[3] = AngleLimit(rotation->y + peoplePoints->point.y);
        return peoplePoints;
    }

    // CEditGround::DrawBaseGround(): it calls CEditArea::DrawGrid.
    DC_FUNCTION(0x1a2ea0, "DrawBaseGround__11CEditGroundFv", void, CEditGround_DrawBaseGround, (Pointer<CEditGround> self))
    {
        for (int area = 0; turn(area < 4); area++)
        {
            if (!self->areas[area])
                return;
            CEditArea_DrawGrid(self->areas[area]);
        }
    }

    // CEditGround::Draw(float, int, int, int, int, int): it calls CMapParts::DrawParts, CMapParts::GetPosition,
    // DistVector, CMapParts::ChangeDigData, MGGetAmbient, MGSetAmbient.
    DC_FUNCTION(0x1a2f10, "Draw__11CEditGroundFfiiiii", void, CEditGround_Draw, (Pointer<CEditGround> self, Float now, int category, int drawFlags, int lod, int moreDrawFlags, int moreLod))
    {
        Frame<0xd0> frame;
        Pointer<FVector> vector(frame + 0x90);
        Pointer<FVector> partPos(frame + 0xa0);
        Pointer<FVector> color(frame + 0xb0);
        Pointer<FVector> color2(frame + 0xc0);
        *vector = {50.0f, 300.0f, 500.0f, 800.0f};
        for (int morePart = 0; turn(morePart < 64); morePart++)
        {
            if (self->moreParts[morePart].category == category)
                CMapParts_DrawParts(AddressOf(self, moreParts[morePart]), now, vector, moreDrawFlags, moreLod, 0);
        }
        Pointer<CMapParts> mapParts = AddressOf(self, parts[0]);
        for (int focusPart = 0; turn(focusPart < 128); focusPart++, mapParts++)
        {
            if (mapParts->category == category && mapParts->index >= 0)
            {
                if (mapParts->areaNo < 0 || self->areaShown[mapParts->areaNo])
                {
                    if (self->clipDist > 0.0f)
                    {
                        CMapParts_GetPosition(mapParts, partPos);
                        Float distance = DistVector2(partPos, AddressOf(self, clipX));
                        if (distance > self->clipDist && !CMapParts_ChangeDigData(mapParts))
                            continue;
                    }
                    *color2 = {32.0f, 32.0f, 128.0f, 128.0f};
                    MGGetAmbient(color);
                    if (self->focusPart == focusPart)
                        MGSetAmbient(color2);
                    CMapParts_DrawParts(mapParts, now, vector, drawFlags, lod, 0);
                    MGSetAmbient(color);
                }
            }
        }
    }

    // CEditGround::StepWater(): it calls CWater::CheckClip, fptosi, rand, CWater::Shake, CWater::Hamon.
    DC_FUNCTION(0x1a3150, "StepWater__11CEditGroundFv", void, CEditGround_StepWater, (Pointer<CEditGround> self))
    {
        Pointer<CGroundWater> groundWater = AddressOf(self, waters[0]);
        for (int i = 0; turn(i < 4); i++, groundWater++)
        {
            if (groundWater->on && !CWater_CheckClip(AddressOf(groundWater, water)))
            {
                for (int shake = 0; turn(shake < 4); shake++)
                {
                    if (0.0f == groundWater->shakes[shake].height && 0.0f == groundWater->shakes[shake].spread)
                        break;
                    int row = fptosi(groundWater->shakes[shake].row);
                    int column = fptosi(groundWater->shakes[shake].column);
                    if (row < 0)
                        row = fptosi(Float(groundWater->water.rows) * Float(rand()) / 2.1474836e+09f);
                    if (column < 0)
                        column = fptosi(Float(groundWater->water.rows) * Float(rand()) / 2.1474836e+09f);
                    Float roll = Float(rand());
                    CWater_Shake(AddressOf(groundWater, water), row, column, groundWater->shakes[shake].height + groundWater->shakes[shake].spread * roll / 2.1474836e+09f);
                }
                CWater_Hamon(AddressOf(groundWater, water));
            }
        }
    }

    // CEditGround::DrawWaterSurface(CCamera *): it calls CCamera::GetPos, CCamera::GetDir, sceVu0Normalize,
    // sceVu0CopyVector, CEditGround::GetPartsObject, CFrame::SearchFrame, CMapParts::GetPosition, DistVector and
    // others.
    DC_FUNCTION(0x1a3360, "DrawWaterSurface__11CEditGroundFP7CCamera", void, CEditGround_DrawWaterSurface, (Pointer<CEditGround> self, Pointer<CCamera> camera2))
    {
        Frame<0xa0> frame;
        Pointer<FVector> pos(frame + 0x60);
        Pointer<FVector> position(frame + 0x70);
        Pointer<FVector> dir(frame + 0x80);
        Pointer<FVector> partPos(frame + 0x90);
        Pointer<CGroundWater> groundWater = AddressOf(self, waters[0]);
        CCamera_GetPos(camera2, pos);
        CCamera_GetDir(camera2, dir);
        dir->y = 0.0f;
        sceVu0Normalize(dir, dir);
        for (int i = 0; turn(i < 4); i++, groundWater++)
        {
            if (groundWater->on)
            {
                Pointer<CWater> water = AddressOf(groundWater, water);
                sceVu0CopyVector(position, AddressOf(groundWater, pos));
                int partsNo = groundWater->partsNo;
                if (partsNo < 0)
                {
                    if (groundWater->groundWater[0])
                        position->x = pos->x + 50.0f * dir->x;
                    if (groundWater->groundWater[1])
                        position->y = pos->y;
                    if (groundWater->groundWater[2])
                        position->z = pos->z + 50.0f * dir->z;
                    CFrame_SetRotation(AddressOf(water, frame), 0.0f, 0.0f, 0.0f);
                    CFrame_SetPosition(AddressOf(water, frame), position);
                    CWater_DrawVu1(water, g_mgRenderInfo, GetVif1Packet(), 0);
                }
                else
                {
                    Pointer<CMapParts> partsObject(CEditGround_GetPartsObject(self, partsNo));
                    if (partsObject)
                    {
                        if (partsObject->subFrame && groundWater->name[0])
                        {
                            Pointer<CFrame> frame2 = CFrame_SearchFrame(partsObject->subFrame, groundWater);
                            if (frame2 && !(frame2->attr.drawFlags & 1))
                                continue;
                        }
                        CMapParts_GetPosition(partsObject, partPos);
                        if (self->clipDist > 0.0f)
                        {
                            Float distance = DistVector2(partPos, AddressOf(self, clipX));
                            if (distance > self->clipDist && !CMapParts_ChangeDigData(partsObject))
                                continue;
                        }
                        sceVu0AddVector(position, position, partPos);
                        CFrame_SetPosition(AddressOf(water, frame), position);
                        partsObject->vtable->getRotationPtr(partsObject, partPos);
                        CFrame_SetRotation(AddressOf(water, frame), partPos->x, partPos->y, partPos->z);
                        CWater_DrawVu1(water, g_mgRenderInfo, GetVif1Packet(), 0);
                    }
                }
            }
        }
    }

    // CEditGround::DrawWater(int): it calls CMapParts::GetPosition, CMapParts::GetWidth, CMapParts::GetHeight,
    // CEditArea::GetUnitSize, sceVu0CopyVector.
    DC_FUNCTION(0x1a3620, "DrawWater__11CEditGroundFi", void, CEditGround_DrawWater, (Pointer<CEditGround> self, int category))
    {
        Frame<0xa0> frame;
        Pointer<FVector> position(frame + 0x80);
        Pointer<FVector> position2(frame + 0x90);
        Pointer<CMapParts> mapParts = AddressOf(self, parts[0]);
        for (int i = 0; turn(i < 128); i++, mapParts++)
        {
            if (self->waterOff)
                break;
            if (mapParts->index >= 0)
            {
                if (mapParts->areaNo < 0 || self->areaShown[mapParts->areaNo])
                {
                    Pointer<CMapParts> riverParts = self->riverParts;
                    CMapParts_GetPosition(mapParts, position);
                    int partsKind = mapParts->partsKind;
                    if (partsKind != 4)
                    {
                        if (partsKind == 3 || partsKind == 5 || partsKind == 2)
                        {
                            Member(CMapParts, vtable, riverParts.address + 4864)->setPositionPtr(riverParts + 7, position);
                            Member(CMapParts, vtable, riverParts.address + 4864)->draw(riverParts + 7);
                        }
                    }
                    else if (mapParts->areaNo >= 0 && CMapParts_GetWidth(mapParts) == 2 && CMapParts_GetHeight(mapParts) == 2)
                    {
                        Float unitSize = CEditArea_GetUnitSize(self->areas[mapParts->areaNo]);
                        Float halfUnit = 0.5f * unitSize;
                        position->x += halfUnit;
                        position->z += halfUnit;
                        Member(CMapParts, vtable, riverParts.address + 4864)->setPositionPtr(riverParts + 7, position);
                        Member(CMapParts, vtable, riverParts.address + 4864)->draw(riverParts + 7);
                        sceVu0CopyVector(position2, position);
                        position2->x = position->x - unitSize;
                        Member(CMapParts, vtable, riverParts.address + 4864)->setPositionPtr(riverParts + 7, position2);
                        Member(CMapParts, vtable, riverParts.address + 4864)->draw(riverParts + 7);
                        position2->z = position->z - unitSize;
                        Member(CMapParts, vtable, riverParts.address + 4864)->setPositionPtr(riverParts + 7, position2);
                        Member(CMapParts, vtable, riverParts.address + 4864)->draw(riverParts + 7);
                        position2->x = position->x;
                        Member(CMapParts, vtable, riverParts.address + 4864)->setPositionPtr(riverParts + 7, position2);
                        Member(CMapParts, vtable, riverParts.address + 4864)->draw(riverParts + 7);
                    }
                }
            }
        }
        for (int morePart = 0; turn(morePart < 64); morePart++)
        {
            if (self->moreParts[morePart].category == category)
                self->moreParts[morePart].vtable->draw(AddressOf(self, moreParts[morePart]));
        }
    }

    // CEditGround::DrawRipple(int): it calls CMapParts::GetPosition, DistVector, CMapParts::ChangeDigData,
    // CFrame::SetPosition, CMapParts::GetRotY, CMapParts::SetRotY, CFrame::SetRotation, MGDraw.
    DC_FUNCTION(0x1a3940, "DrawRipple__11CEditGroundFi", void, CEditGround_DrawRipple, (Pointer<CEditGround> self, int category))
    {
        Frame<0x80> frame;
        Pointer<FVector> position(frame + 0x60);
        Pointer<FVector> partPos(frame + 0x70);
        Pointer<CMapParts> mapParts = AddressOf(self, parts[0]);
        for (int i = 0; turn(i < 128); i++, mapParts++)
        {
            if (self->waterOff)
                break;
            if (mapParts->index >= 0 && mapParts->subFrame && mapParts->shown)
            {
                if (mapParts->areaNo < 0 || self->areaShown[mapParts->areaNo])
                {
                    if (self->clipDist > 0.0f)
                    {
                        CMapParts_GetPosition(mapParts, partPos);
                        Float distance = DistVector2(partPos, AddressOf(self, clipX));
                        if (distance > self->clipDist && !CMapParts_ChangeDigData(mapParts))
                            continue;
                    }
                    if (mapParts->subFrame)
                    {
                        CMapParts_GetPosition(mapParts, position);
                        CFrame_SetPosition(mapParts->subFrame, position);
                        CMapParts_SetRotY(mapParts, CMapParts_GetRotY(mapParts));
                        mapParts->vtable->getRotationPtr(mapParts, position);
                        CFrame_SetRotation(mapParts->subFrame, position->x, position->y, position->z);
                        MGDraw(mapParts->subFrame);
                    }
                }
            }
        }
        for (int morePart = 0; turn(morePart < 64); morePart++)
        {
            if (self->moreParts[morePart].category == category && self->moreParts[morePart].subFrame && self->moreParts[morePart].shown)
            {
                CMapParts_GetPosition(AddressOf(self, moreParts[morePart]), position);
                CFrame_SetPosition(self->moreParts[morePart].subFrame, position);
                self->moreParts[morePart].vtable->getRotationPtr(AddressOf(self, moreParts[morePart]), position);
                CFrame_SetRotation(self->moreParts[morePart].subFrame, position->x, position->y, position->z);
                MGDraw(self->moreParts[morePart].subFrame);
            }
        }
    }

    // CEditGround::DrawShadow(int, float, float): it calls CMapParts::GetPosition, DistVector,
    // CMapParts::ChangeDigData, sceVu0ApplyMatrix, CMapObject::DrawShade, CMapObject::DrawShadow, sceVu0CopyVector.
    DC_FUNCTION(0x1a3be0, "DrawShadow__11CEditGroundFiff", void, CEditGround_DrawShadow, (Pointer<CEditGround> self, int calc, Float shadowDepths, Float shadowDepths2))
    {
        Frame<0xa0> frame;
        Pointer<FVector> position(frame + 0x70);
        Pointer<FVector> transformed(frame + 0x80);
        Pointer<FVector> partPos(frame + 0x90);
        Float farthest = shadowDepths;
        if (farthest < 1.0f)
            farthest = Float(-10000000);
        Pointer<CMapParts> mapParts = AddressOf(self, parts[0]);
        for (int i = 0; turn(i < 128); i++, mapParts++)
        {
            if (mapParts->category >= 0 && mapParts->index >= 0)
            {
                if (mapParts->areaNo < 0 || self->areaShown[mapParts->areaNo])
                {
                    if (self->clipDist > 0.0f)
                    {
                        CMapParts_GetPosition(mapParts, partPos);
                        Float distance = DistVector2(partPos, AddressOf(self, clipX));
                        if (distance > self->clipDist && !CMapParts_ChangeDigData(mapParts))
                            continue;
                    }
                    CMapParts_GetPosition(mapParts, position);
                    position->w = 1.0f;
                    sceVu0ApplyMatrix(transformed, AddressOf(g_mgRenderInfo, viewMatrix), position);
                    if (mapParts->word120 > 0.0f && !calc)
                    {
                        Float distance = DistVector(transformed);
                        if (mapParts->word120 < distance)
                            continue;
                    }
                    if (transformed->z > farthest && transformed->z < shadowDepths2)
                    {
                        CMapObject_DrawShade(mapParts);
                        if (mapParts->extraModelA)
                        {
                            int calc2 = calc != 0;
                            if (transformed->z > 300.0f)
                                calc2 = 1;
                            CMapObject_DrawShadow(mapParts, calc2);
                        }
                    }
                }
            }
        }
        for (int i = 0; turn(i < 64); i++)
        {
            if (AddressOf(self, moreParts[i]).as<CMapObject>()->category >= 0 && AddressOf(self, moreParts[i]).as<CMapObject>()->index >= 0)
            {
                sceVu0CopyVector(position, AddressOf(self, moreParts[i].positionX));
                position->w = 1.0f;
                sceVu0ApplyMatrix(transformed, AddressOf(g_mgRenderInfo, viewMatrix), position);
                if (transformed->z > farthest && transformed->z < shadowDepths2)
                {
                    CMapObject_DrawShade(AddressOf(self, moreParts[i]));
                    if (AddressOf(self, moreParts[i]).as<CMapObject>()->shadowFrame)
                    {
                        int calc2 = calc != 0;
                        if (transformed->z > 300.0f)
                            calc2 = 1;
                        CMapObject_DrawShadow(AddressOf(self, moreParts[i]), calc2);
                    }
                }
            }
        }
    }

    // CEditGround::DrawEffect(CCameraFollow *, float, CEffectGroup *): it calls CMapParts::GetPosition, DistVector,
    // CMapParts::DrawEffect.
    DC_FUNCTION(0x1a4610, "DrawEffect__11CEditGroundFP13CCameraFollowfP12CEffectGroup", void, CEditGround_DrawEffect, (Pointer<CEditGround> self, Pointer<CCameraFollow> cameraFollow, Float editNowTime, Pointer<CEffectGroup> effectGroup))
    {
        Frame<0x80> frame;
        Pointer<FVector> partPos(frame + 0x70);
        Pointer<CMapParts> mapParts = AddressOf(self, parts[0]);
        for (int i = 0; turn(i < 128); i++, mapParts++)
        {
            int areaNo = mapParts->areaNo;
            if (areaNo < 0 || self->areaShown[areaNo])
            {
                if (self->clipDist > 0.0f)
                {
                    CMapParts_GetPosition(mapParts, partPos);
                    Float distance = DistVector2(partPos, AddressOf(self, clipX));
                    if (distance <= self->clipDist)
                        CMapParts_DrawEffect(mapParts, cameraFollow, editNowTime, effectGroup);
                }
                else
                    CMapParts_DrawEffect(mapParts, cameraFollow, editNowTime, effectGroup);
            }
        }
        for (int i = 0; turn(i < 64); i++)
        {
            CMapParts_DrawEffect(AddressOf(self, moreParts[i]), cameraFollow, editNowTime, effectGroup);
        }
    }

    // CEditGround::Save(char *): it calls CMapParts::GetPosition, WriteFile.
    DC_FUNCTION(0x1a4780, "Save__11CEditGroundFPc", void, CEditGround_Save, (Pointer<CEditGround> self, Pointer<char> unused))
    {
        Frame<0x1020> frame;
        Pointer<TownPartsFile> townPartsFile(frame + 0x70);
        Pointer<FVector> partPos(frame + 0x1010);
        Pointer<TownPartsRecord> townPartsRecord(townPartsFile.address + 8);
        townPartsFile->recordsOffset = 8;
        townPartsFile->count = 0;
        for (int part = 0; turn(part < 128); part++)
        {
            int index = self->parts[part].index;
            if (index >= 0)
            {
                int partsKind = self->parts[part].partsKind;
                if (partsKind > 0)
                {
                    for (int i = 0; turn(i < 24); i++)
                    {
                        if (partsKind == self->partsTable[i].partsKind)
                        {
                            index = self->partsTable[i].index;
                            break;
                        }
                    }
                }
                CMapParts_GetPosition(AddressOf(self, parts[part]), partPos);
                townPartsRecord->partsNo = index;
                townPartsRecord->turns = self->parts[part].turns;
                townPartsRecord->x = partPos->x;
                townPartsRecord->y = partPos->y;
                townPartsRecord->z = partPos->z;
                townPartsRecord++;
                townPartsFile->count++;
            }
        }
        townPartsRecord->partsNo = -1;
        townPartsRecord->turns = -1;
        townPartsRecord->x = 0.0f;
        townPartsRecord->y = 0.0f;
        townPartsRecord->z = 0.0f;
        townPartsFile->size = int((townPartsRecord + 1).address) - townPartsFile.address;
        WriteFile("host0:y:/ps2/dc_data/gdata0.edt", townPartsFile, townPartsFile->size);
    }

    // CEditGround::Load(char *): it calls CEditGround::Clear, LoadFile2, CMapParts::ChangeAltData,
    // CEditGround::SetMapParts, CEditArea::RemakeGrid.
    DC_FUNCTION(0x1a4910, "Load__11CEditGroundFPc", void, CEditGround_Load, (Pointer<CEditGround> self, Pointer<char> readBuffer))
    {
        Frame<0x1000> frame;
        Pointer<uint8_t> bytes(frame + 0x60);
        CEditGround_Clear(self);
        Pointer<TownPartsFile> townPartsFile = bytes.as<TownPartsFile>();
        if (readBuffer)
            townPartsFile = readBuffer.as<TownPartsFile>();
        else if (!LoadFile2("gdata0.edt", townPartsFile, 0, 0))
            return;
        int recordsOffset = townPartsFile.address + townPartsFile->recordsOffset;
        Pointer<TownPartsRecord> townPartsRecord(recordsOffset);
        for (int count = 0; turn(count < townPartsFile->count); count++, townPartsRecord++)
        {
            int partsNo = townPartsRecord->partsNo;
            if (partsNo < 0 || partsNo >= 24)
                break;
            if (CMapParts_ChangeAltData(self->partsTable + partsNo))
                CEditGround_SetMapParts(self, townPartsRecord->partsNo, 1.0f + townPartsRecord->x, townPartsRecord->y, 1.0f + townPartsRecord->z, townPartsRecord->turns);
        }
        townPartsRecord = Pointer<TownPartsRecord>(recordsOffset);
        for (int count = 0; turn(count < townPartsFile->count); count++, townPartsRecord++)
        {
            int partsNo = townPartsRecord->partsNo;
            if (partsNo < 0 || partsNo >= 24)
                break;
            Pointer<CMapParts> partsTable = self->partsTable;
            int partsKind = partsTable[partsNo].partsKind;
            if (partsKind != 3 && partsKind != 5)
                CEditGround_SetMapParts(self, partsNo, 1.0f + townPartsRecord->x, townPartsRecord->y, 1.0f + townPartsRecord->z, townPartsRecord->turns);
            else
            {
                for (int partsNo2 = 0; turn(partsNo2 < 24); partsNo2++)
                {
                    if (partsTable[partsNo2].partsKind == 2)
                    {
                        CEditGround_SetMapParts(self, partsNo2, 1.0f + townPartsRecord->x, townPartsRecord->y, 1.0f + townPartsRecord->z, townPartsRecord->turns);
                        break;
                    }
                }
            }
        }
        townPartsRecord = Pointer<TownPartsRecord>(recordsOffset);
        for (int count = 0; turn(count < townPartsFile->count); count++, townPartsRecord++)
        {
            int partsNo = townPartsRecord->partsNo;
            if (partsNo < 0 || partsNo >= 24)
                break;
            int partsKind = self->partsTable[partsNo].partsKind;
            if (partsKind == 5 || partsKind == 3)
                CEditGround_SetMapParts(self, partsNo, 1.0f + townPartsRecord->x, townPartsRecord->y, 1.0f + townPartsRecord->z, townPartsRecord->turns);
        }
        for (int area = 0; turn(area < 4); area++)
        {
            if (self->areas[area])
            {
                CEditArea_RemakeGrid(self->areas[area]);
                CEditArea_RemakeGrid(self->areas[area]);
            }
        }
    }

    // CEditGround::Save(int, CSaveData *): it calls CSaveData::GetParts, CMapParts::GetPosition.
    DC_FUNCTION(0x1a4c90, "Save__11CEditGroundFiP9CSaveData", void, CEditGround_Save2, (Pointer<CEditGround> self, int edNowMap, Pointer<CSaveData> saveData))
    {
        Frame<0x80> frame;
        Pointer<FVector> partPos(frame + 0x60);
        Pointer<int> parts(frame + 0x7c);
        Pointer<TownPartsRecord> parts2 = CSaveData_GetParts(saveData, edNowMap, parts);
        if (!parts2)
            return;
        for (int part = 0; turn(part < 128); part++)
        {
            int index = self->parts[part].index;
            if (index >= 0)
            {
                int partsKind = self->parts[part].partsKind;
                if (partsKind == 3 || partsKind == 2 || partsKind == 1)
                {
                    for (int i = 0; turn(i < 24); i++)
                    {
                        if (partsKind == self->partsTable[i].partsKind)
                        {
                            index = self->partsTable[i].index;
                            break;
                        }
                    }
                }
                CMapParts_GetPosition(AddressOf(self, parts[part]), partPos);
                parts2->partsNo = index;
                parts2->turns = *AddressOf(self, parts[part].turns).as<uint16_t>();
                parts2->x = partPos->x;
                parts2->y = partPos->y;
                parts2->z = partPos->z;
                parts2++;
            }
        }
        parts2->partsNo = -1;
        parts2->turns = -1;
        parts2->x = 0.0f;
        parts2->y = 0.0f;
        parts2->z = 0.0f;
    }

    // CEditGround::Load(int, CSaveData *): it calls CSaveData::GetParts, CEditGround::Load.
    DC_FUNCTION(0x1a4e10, "Load__11CEditGroundFiP9CSaveData", void, CEditGround_Load2, (Pointer<CEditGround> self, int edNowMap, Pointer<CSaveData> saveData))
    {
        Frame<0x5050> frame;
        Pointer<TownPartsFile> townPartsFile(frame + 0x40);
        Pointer<uint8_t> bytes(frame + 0x48);
        Pointer<int> parts(frame + 0x504c);
        Pointer<TownPartsRecord> townPartsRecord = bytes.as<TownPartsRecord>();
        Pointer<TownPartsRecord> parts2 = CSaveData_GetParts(saveData, edNowMap, parts);
        if (!parts2)
            return;
        townPartsFile->count = uint16_t(*parts);
        townPartsFile->recordsOffset = 8;
        for (int i = 0; turn(i < *parts); i++)
        {
            townPartsRecord->partsNo = uint16_t(parts2->partsNo);
            townPartsRecord->turns = uint16_t(parts2->turns);
            townPartsRecord->x = parts2->x;
            townPartsRecord->y = parts2->y;
            townPartsRecord->z = parts2->z;
            parts2++;
            townPartsRecord++;
        }
        townPartsRecord->partsNo = -1;
        townPartsRecord->turns = -1;
        CEditGround_Load(self, townPartsFile);
    }

    // CEditGround::PickUpPoly(CCPoly *, float, float, float): it calls CEditGround::PickUpPoly.
    DC_FUNCTION(0x1a4ee0, "PickUpPoly__11CEditGroundFP6CCPolyfff", int, CEditGround_PickUpPoly2, (Pointer<CEditGround> self, int n1_Alloc, Float x, Float y, Float z))
    {
        Frame<0x30> frame;
        Pointer<BoxCorners> boxCorners(frame + 0x10);
        boxCorners->maxX = 30.0f + x;
        boxCorners->minX = x - 30.0f;
        boxCorners->maxZ = 30.0f + z;
        boxCorners->minZ = z - 30.0f;
        boxCorners->maxY = 100.0f + y;
        boxCorners->minY = y - 100.0f;
        return CEditGround_PickUpPoly(self, n1_Alloc, boxCorners, 0);
    }

    // CEditGround::PickUpPoly(CCPoly *, CBoxVu0, int): it calls CMapObject::GetCollisionFrame, CMapParts::CheckBox,
    // CFrame::PickUpNearPoly, CMapParts::CheckBox2, CEditArea::PickUpPoly.
    DC_FUNCTION(0x1a4f50, "PickUpPoly__11CEditGroundFP6CCPoly7CBoxVu0i", int, CEditGround_PickUpPoly, (Pointer<CEditGround> self, int n1_Alloc, int box, int partsKindsOnly))
    {
        Frame<0xa0> frame;
        Pointer<Quad> boxCorners(frame + 0x80);
        Quad quad = *Pointer<Quad>(box + 16);
        boxCorners[0] = *Pointer<Quad>(box);
        boxCorners[1] = quad;
        int i = 0;
        int polys = n1_Alloc;
        Pointer<CMapParts> mapParts = AddressOf(self, parts[0]);
        for (int i2 = 0; turn(i2 < 128); i2++, mapParts++)
        {
            if (mapParts->index >= 0 && (!partsKindsOnly || mapParts->partsKind))
            {
                Pointer<CFrame> collisionFrame = CMapObject_GetCollisionFrame(mapParts);
                if (collisionFrame && CMapParts_CheckBox(mapParts, boxCorners))
                {
                    int polyCount = CFrame_PickUpNearPoly(collisionFrame, polys, boxCorners);
                    polys += polyCount * 80;
                    i += polyCount;
                }
            }
        }
        for (int morePart = 0; turn(morePart < 64); morePart++)
        {
            if (self->moreParts[morePart].index >= 0)
            {
                mapParts = AddressOf(self, moreParts[morePart]);
                Pointer<CFrame> collisionFrame = CMapObject_GetCollisionFrame(mapParts);
                if (collisionFrame && CMapParts_CheckBox2(mapParts, boxCorners))
                {
                    int polyCount = CFrame_PickUpNearPoly(collisionFrame, polys, boxCorners);
                    polys += polyCount * 80;
                    i += polyCount;
                }
            }
        }
        for (int area = 0; turn(area < 4); area++)
        {
            if (self->areas[area])
            {
                int polyCount = CEditArea_PickUpPoly2(self->areas[area], polys, boxCorners);
                polys += polyCount * 80;
                i += polyCount;
            }
        }
        return i;
    }

    // CEditGround::PickUpEditAreaPoly(CCPoly *, float, float, float): it calls CEditGround::GetAreaCode,
    // CEditArea::PickUpPoly.
    DC_FUNCTION(0x1a5170, "PickUpEditAreaPoly__11CEditGroundFP6CCPolyfff", int, CEditGround_PickUpEditAreaPoly, (Pointer<CEditGround> self, int n1_Alloc, Float x, Float y, Float z))
    {
        int areaCode = CEditGround_GetAreaCode(self, x, y, z);
        int pickUpPoly;
        if (areaCode < 0)
            pickUpPoly = 0;
        else
            pickUpPoly = CEditArea_PickUpPoly3(self->areas[areaCode], n1_Alloc, x, y, z);
        return pickUpPoly;
    }

    // CEditGround::PickUpCameraPoly(CCPoly *, CBoxVu0 &, int): it calls CFrame::SetPosition, CFrame::SetRotation,
    // CMapParts::CheckBox, CFrame::PickUpNearPoly, sceVu0AddVector, sceVu0ScaleVector, CEditArea::PickUpPoly.
    DC_FUNCTION(0x1a5210, "PickUpCameraPoly__11CEditGroundFP6CCPolyR7CBoxVu0i", int, CEditGround_PickUpCameraPoly, (Pointer<CEditGround> self, int n1_Alloc, int boxCorners, int which))
    {
        Frame<0xa0> frame;
        Pointer<FVector> vector(frame + 0x90);
        int i = 0;
        int n1_Alloc2 = n1_Alloc;
        Pointer<CMapParts> mapParts = AddressOf(self, parts[0]);
        for (int i2 = 0; turn(i2 < 128 && which & 2); i2++, mapParts++)
        {
            if (mapParts->index >= 0)
            {
                if (mapParts->collisionFrame2)
                {
                    CFrame_SetPosition2(mapParts->collisionFrame2, mapParts->positionX, mapParts->positionY, mapParts->positionZ);
                    CFrame_SetRotation(mapParts->collisionFrame2, mapParts->rotationX, mapParts->rotationY, mapParts->rotationZ);
                    Pointer<CFrame> collisionFrame = mapParts->collisionFrame2;
                    if (collisionFrame && CMapParts_CheckBox(mapParts, boxCorners))
                    {
                        int polyCount = CFrame_PickUpNearPoly(collisionFrame, n1_Alloc2, boxCorners);
                        n1_Alloc2 += polyCount * 80;
                        i += polyCount;
                    }
                }
            }
        }
        for (int morePart = 0; turn(morePart < 64 && which & 1); morePart++)
        {
            if (self->moreParts[morePart].index >= 0)
            {
                Pointer<CFrame> collisionFrame = self->moreParts[morePart].collisionFrame2;
                if (collisionFrame)
                {
                    CFrame_SetPosition2(collisionFrame, self->moreParts[morePart].positionX, self->moreParts[morePart].positionY, self->moreParts[morePart].positionZ);
                    CFrame_SetRotation(self->moreParts[morePart].collisionFrame2, self->moreParts[morePart].rotationX, self->moreParts[morePart].rotationY, self->moreParts[morePart].rotationZ);
                    collisionFrame = self->moreParts[morePart].collisionFrame2;
                    if (collisionFrame && CMapParts_CheckBox(AddressOf(self, moreParts[morePart]), boxCorners))
                    {
                        int polyCount = CFrame_PickUpNearPoly(collisionFrame, n1_Alloc2, boxCorners);
                        n1_Alloc2 += polyCount * 80;
                        i += polyCount;
                    }
                }
            }
        }
        for (int area = 0; turn(area < 4); area++)
        {
            if (self->areas[area])
            {
                sceVu0AddVector(vector, boxCorners, boxCorners + 16);
                sceVu0ScaleVector(vector, vector, 0.5f);
                i += CEditArea_PickUpPoly3(self->areas[area], n1_Alloc2, vector->x, vector->y, vector->z);
            }
        }
        return i;
    }
}
