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
        Pointer<FMatrix> light2(frame + 0x100);
        Pointer<FMatrix> color2(frame + 0x140);
        Pointer<FVector> color3(frame + 0x180);
        Pointer<FVector> color4(frame + 0x190);
        Pointer<FVector> vector(frame + 0x1a0);
        World &w = world();
        uint32_t category = area;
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
        int parts2 = CEditArea_CheckParts(areas, partsTable + part, *pos, pos[1], pos[2], place);
        int partsID = CEditArea_SearchPartsID(areas, *pos, pos[1], pos[2]);
        if (partsTable[part].partsKind == 5)
        {
            // A kind 5 part (deleting): placeable only where CheckDelete finds nothing and over a part of kind 1.
            if (CheckDelete(areas, partsTable + part, *pos, pos[1], pos[2]))
                parts2 = 0;
            if (partsID >= 0 && self->parts[partsID].index != 1)
                parts2 = 0;
        }
        Pointer<EditPartsInfo> partsInfo = self->partsInfo;
        if (partsInfo)
        {
            Pointer<EditPartRecord> partsInfo2(CEditPartsInfo_GetPartsInfo(partsInfo, part));
            if (partsInfo2)
            {
                // Placeable only while fewer than its limit are placed.
                parts2 = parts2 & partsInfo2->placedCount < partsInfo2->totalCount;
            }
        }
        CEditArea_GetPos2(areas, values, cell[0], cell[1], cell[2]);
        pos->bits = values[0];
        pos[1] = 5.0f + asFloat(values[1]);
        pos[2].bits = values[2];
        pos[3] = 0.0f;
        Pointer<CFrame> frame2(*Pointer<uint32_t>(partsTable.address + part * 672 + (parts2 ? 252 : 256)));
        uint64_t n = uint64_t(int(width));
        uint64_t n2 = uint64_t(int(n) & 1);
        if (int64_t(n) < 0 && n2)
            n2 = uint64_t(int(uint32_t(n2) - 2));
        if (n2 == 1)
        {
            Float unitSize = 0.5f * CEditArea_GetUnitSize(areas);
            *pos += unitSize;
        }
        uint64_t n3 = uint64_t(height);
        uint64_t n4 = uint64_t(int(n3) & 1);
        if (int64_t(n3) < 0 && n4)
            n4 = uint64_t(int(uint32_t(n4) - 2));
        if (n4 == 1)
        {
            Float unitSize = 0.5f * CEditArea_GetUnitSize(areas);
            pos[2] += unitSize;
        }
        if (!parts2)
        {
            MGGetAmbient(color3);
            MGGetPLight(light2, color2);
            copyBytes(color4, 0x26ae80, 16);
            MGSetAmbient(color4);
            MGSetPLight(g_mgZeroMatrix, g_mgZeroMatrix);
        }
        self->word20748 = CEditArea_GetUnitSize(areas);
        if (self->groundModelState == category)
            CPartsCursor_Draw(AddressOf(self, groundModelState), pos, width, height);
        if (!parts2)
        {
            MGSetAmbient(color3);
            MGSetPLight(light2, color2);
        }
        pos[1] += 50.0f;
        sceVu0CopyVector(vector, pos);
        Float x = vector->x;
        Float f = x - *cursor;
        if ((f < 0.0f ? -f : f) < 1.0f)
            *cursor = x;
        else
            *cursor += f / 8.0f;
        Float y = vector->y;
        Float f2 = y - cursor[1];
        if ((f2 < 0.0f ? -f2 : f2) < 1.0f)
            cursor[1] = y;
        else
            cursor[1] += f2 / 8.0f;
        Float z = vector->z;
        Float f3 = z - cursor[2];
        if ((f3 < 0.0f ? -f3 : f3) < 1.0f)
            cursor[2] = z;
        else
            cursor[2] += f3 / 8.0f;
        // The part's model, when the area is the one shown and the part is one of the placeable kinds.
        if (partsTable[part].category != category)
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
            frame3 = CFrame_SearchFrame(frame2, 0x29b428 /* "kawa" */);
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
            Pointer<CEditArea> areas = self->areas[area];
            if (areas)
                CEditArea_MakePartsBox(areas);
        }
    }

    // CEditGround::GetPartsBox(CBoxVu0 *, float, float, float): it calls CEditGround::GetAreaCode,
    // CEditArea::GetPartsBox.
    DC_FUNCTION(0x1a2c80, "GetPartsBox__11CEditGroundFP7CBoxVu0fff", void, CEditGround_GetPartsBox, (Pointer<CEditGround> self, Pointer<BoxCorners> boxCorners, Float x, Float y, Float z))
    {
        int areaCode = CEditGround_GetAreaCode(self, x, y, z);
        if (areaCode >= 0)
        {
            Pointer<CEditArea> areas = self->areas[areaCode];
            if (!areas)
                return;
            CEditArea_GetPartsBox(areas, boxCorners);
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
    DC_FUNCTION(0x1a2d10, "GetPeoplePos__11CEditGroundFiPf", Pointer<EdEventPoint>, CEditGround_GetPeoplePos, (Pointer<CEditGround> self, int value20, Pointer<Float> local))
    {
        Frame<0x70> frame;
        Pointer<FVector> position(frame + 0x50);
        Pointer<FVector> out(frame + 0x60);
        int peoplePoint = 0;
        Pointer<EdEventPoint> peoplePoints;
        for (;;)
        {
            if (peoplePoint >= self->peoplePointCount)
                return nullptr;
            loopTurned();
            peoplePoints = self->peoplePoints[peoplePoint];
            if (peoplePoints->kind == 1 && peoplePoints->value20 == value20)
                break;
            peoplePoint++;
        }
        Pointer<CMapParts> object(peoplePoints->object);
        int partsNo = object->partsNo;
        if (partsNo >= 0)
            object = Pointer<CMapParts>(CEditGround_GetPartsObject(self, partsNo));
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
        CFrame_GetRotation(frame2, out);
        local[3] = AngleLimit(out->y + peoplePoints->point.y);
        return peoplePoints;
    }

    // CEditGround::DrawBaseGround(): it calls CEditArea::DrawGrid.
    DC_FUNCTION(0x1a2ea0, "DrawBaseGround__11CEditGroundFv", void, CEditGround_DrawBaseGround, (Pointer<CEditGround> self))
    {
        for (int area = 0; turn(area < 4); area++)
        {
            Pointer<CEditArea> areas = self->areas[area];
            if (!areas)
                return;
            CEditArea_DrawGrid(areas);
        }
    }

    // CEditGround::Draw(float, int, int, int, int, int): it calls CMapParts::DrawParts, CMapParts::GetPosition,
    // DistVector, CMapParts::ChangeDigData, MGGetAmbient, MGSetAmbient.
    DC_FUNCTION(0x1a2f10, "Draw__11CEditGroundFfiiiii", void, CEditGround_Draw, (Pointer<CEditGround> self, Float now, int category, int a3, int a4, int a5, int a6))
    {
        Frame<0xd0> frame;
        Pointer<FVector> vector(frame + 0x90);
        Pointer<FVector> out(frame + 0xa0);
        Pointer<FVector> color2(frame + 0xb0);
        Pointer<FVector> color3(frame + 0xc0);
        copyBytes(vector, 0x26ae60, 16);
        for (int morePart = 0; turn(morePart < 64); morePart++)
        {
            if (self->moreParts[morePart].category == category)
                CMapParts_DrawParts(AddressOf(self, moreParts[morePart]), now, vector, a5, a6, 0);
        }
        Pointer<CMapParts> mapParts = AddressOf(self, parts[0]);
        int focusPart = 0;
        while (turn(focusPart < 128))
        {
            if (mapParts->category == category && mapParts->index >= 0)
            {
                int areaNo = mapParts->areaNo;
                if (areaNo < 0 || self->areaShown[areaNo])
                {
                    if (self->clipDist > 0.0f)
                    {
                        CMapParts_GetPosition(mapParts, out);
                        Float distVector = DistVector2(out, AddressOf(self, clipX));
                        if (distVector > self->clipDist && !CMapParts_ChangeDigData(mapParts))
                            goto L1;
                    }
                    copyBytes(color3, 0x26ae70, 16);
                    MGGetAmbient(color2);
                    if (self->focusPart == focusPart)
                        MGSetAmbient(color3);
                    CMapParts_DrawParts(mapParts, now, vector, a3, a4, 0);
                    MGSetAmbient(color2);
                }
            }
        L1:
            focusPart++;
            mapParts++;
        }
    }

    // CEditGround::StepWater(): it calls CWater::CheckClip, fptosi, rand, CWater::Shake, CWater::Hamon.
    DC_FUNCTION(0x1a3150, "StepWater__11CEditGroundFv", void, CEditGround_StepWater, (Pointer<CEditGround> self))
    {
        Pointer<CGroundWater> groundWater = AddressOf(self, waters[0]);
        int i = 0;
        while (turn(i < 4))
        {
            if (groundWater->on && !CWater_CheckClip(AddressOf(groundWater, water)))
            {
                for (int shake = 0; turn(shake < 4); shake++)
                {
                    if (0.0f == groundWater->shakes[shake].height && 0.0f == groundWater->shakes[shake].spread)
                        break;
                    int n = fptosi(groundWater->shakes[shake].row);
                    int n2 = fptosi(groundWater->shakes[shake].column);
                    if (n < 0)
                        n = fptosi(Float(groundWater->water.rows) * Float(rand()) / 2.1474836e+09f);
                    if (n2 < 0)
                        n2 = fptosi(Float(groundWater->water.rows) * Float(rand()) / 2.1474836e+09f);
                    Float f = Float(rand());
                    CWater_Shake(AddressOf(groundWater, water), n, n2, groundWater->shakes[shake].height + groundWater->shakes[shake].spread * f / 2.1474836e+09f);
                }
                CWater_Hamon(AddressOf(groundWater, water));
            }
            i++;
            groundWater++;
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
        Pointer<FVector> out(frame + 0x90);
        Pointer<CGroundWater> groundWater = AddressOf(self, waters[0]);
        CCamera_GetPos(camera2, pos);
        CCamera_GetDir(camera2, dir);
        dir->y = 0.0f;
        sceVu0Normalize(dir, dir);
        int i = 0;
        while (turn(i < 4))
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
                    CFrame_SetRotation(water.address + 176, 0.0f, 0.0f, 0.0f);
                    CFrame_SetPosition(water.address + 176, position);
                    CWater_DrawVu1(water, g_mgRenderInfo, GetVif1Packet(), 0);
                }
                else
                {
                    Pointer<CMapParts> partsObject(CEditGround_GetPartsObject(self, partsNo));
                    if (partsObject)
                    {
                        Pointer<CFrame> subFrame = partsObject->subFrame;
                        if (subFrame && groundWater->name[0])
                        {
                            Pointer<CFrame> frame2 = CFrame_SearchFrame(subFrame, groundWater);
                            if (frame2 && !(frame2->attr.drawFlags & 1))
                                goto L1;
                        }
                        CMapParts_GetPosition(partsObject, out);
                        if (self->clipDist > 0.0f)
                        {
                            Float distVector = DistVector2(out, AddressOf(self, clipX));
                            if (distVector > self->clipDist && !CMapParts_ChangeDigData(partsObject))
                                goto L1;
                        }
                        sceVu0AddVector(position, position, out);
                        CFrame_SetPosition(water.address + 176, position);
                        partsObject->vtable->getRotationPtr(partsObject, out);
                        CFrame_SetRotation(water.address + 176, out->x, out->y, out->z);
                        CWater_DrawVu1(water, g_mgRenderInfo, GetVif1Packet(), 0);
                    }
                }
            }
        L1:
            i++;
            groundWater++;
        }
    }

    // CEditGround::DrawWater(int): it calls CMapParts::GetPosition, CMapParts::GetWidth, CMapParts::GetHeight,
    // CEditArea::GetUnitSize, sceVu0CopyVector.
    DC_FUNCTION(0x1a3620, "DrawWater__11CEditGroundFi", void, CEditGround_DrawWater, (Pointer<CEditGround> self, int category))
    {
        Frame<0xa0> frame;
        Pointer<FVector> out(frame + 0x80);
        Pointer<FVector> vector(frame + 0x90);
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
                    Pointer<CMapParts> riverParts = self->riverParts;
                    CMapParts_GetPosition(mapParts, out);
                    int partsKind = mapParts->partsKind;
                    if (partsKind != 4)
                    {
                        if (partsKind == 3 || partsKind == 5 || partsKind == 2)
                        {
                            Member(CMapParts, vtable, riverParts.address + 4864)->setPositionPtr(riverParts + 7, out);
                            Member(CMapParts, vtable, riverParts.address + 4864)->draw(riverParts + 7);
                        }
                    }
                    else if (mapParts->areaNo >= 0 && CMapParts_GetWidth(mapParts) == 2 && CMapParts_GetHeight(mapParts) == 2)
                    {
                        Float unitSize = CEditArea_GetUnitSize(self->areas[mapParts->areaNo]);
                        Float f = 0.5f * unitSize;
                        out->x += f;
                        out->z += f;
                        Member(CMapParts, vtable, riverParts.address + 4864)->setPositionPtr(riverParts + 7, out);
                        Member(CMapParts, vtable, riverParts.address + 4864)->draw(riverParts + 7);
                        sceVu0CopyVector(vector, out);
                        vector->x = out->x - unitSize;
                        Member(CMapParts, vtable, riverParts.address + 4864)->setPositionPtr(riverParts + 7, vector);
                        Member(CMapParts, vtable, riverParts.address + 4864)->draw(riverParts + 7);
                        vector->z = out->z - unitSize;
                        Member(CMapParts, vtable, riverParts.address + 4864)->setPositionPtr(riverParts + 7, vector);
                        Member(CMapParts, vtable, riverParts.address + 4864)->draw(riverParts + 7);
                        vector->x = out->x;
                        Member(CMapParts, vtable, riverParts.address + 4864)->setPositionPtr(riverParts + 7, vector);
                        Member(CMapParts, vtable, riverParts.address + 4864)->draw(riverParts + 7);
                    }
                }
            }
            i++;
            mapParts++;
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
        Pointer<FVector> out(frame + 0x70);
        Pointer<CMapParts> mapParts = AddressOf(self, parts[0]);
        int i = 0;
        while (turn(i < 128))
        {
            if (self->waterOff)
                break;
            if (mapParts->index >= 0 && mapParts->subFrame && mapParts->shown)
            {
                int areaNo = mapParts->areaNo;
                if (areaNo < 0 || self->areaShown[areaNo])
                {
                    if (self->clipDist > 0.0f)
                    {
                        CMapParts_GetPosition(mapParts, out);
                        Float distVector = DistVector2(out, AddressOf(self, clipX));
                        if (distVector > self->clipDist && !CMapParts_ChangeDigData(mapParts))
                            goto L1;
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
        L1:
            i++;
            mapParts++;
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
    DC_FUNCTION(0x1a3be0, "DrawShadow__11CEditGroundFiff", void, CEditGround_DrawShadow, (Pointer<CEditGround> self, int a1, Float shadowDepths, Float shadowDepths2))
    {
        Frame<0xa0> frame;
        Pointer<FVector> out(frame + 0x70);
        Pointer<FVector> vector(frame + 0x80);
        Pointer<FVector> out2(frame + 0x90);
        Float f = shadowDepths;
        if (f < 1.0f)
            f = Float(-10000000);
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
                        CMapParts_GetPosition(mapParts, out2);
                        Float distVector = DistVector2(out2, AddressOf(self, clipX));
                        if (distVector > self->clipDist && !CMapParts_ChangeDigData(mapParts))
                            goto L1;
                    }
                    CMapParts_GetPosition(mapParts, out);
                    out->w = 1.0f;
                    sceVu0ApplyMatrix(vector, AddressOf(g_mgRenderInfo, gap004[12]), out);
                    if (mapParts->word120 > 0.0f && !a1)
                    {
                        Float distVector = DistVector(vector);
                        if (mapParts->word120 < distVector)
                            goto L1;
                    }
                    Float z = vector->z;
                    if (z > f && z < shadowDepths2)
                    {
                        CMapObject_DrawShade(mapParts);
                        if (mapParts->extraModelA)
                        {
                            int n = a1 != 0;
                            if (vector->z > 300.0f)
                                n = 1;
                            CMapObject_DrawShadow(mapParts, n);
                        }
                    }
                }
            }
        L1:
            i++;
            mapParts++;
        }
        for (int i2 = 0; turn(i2 < 64); i2++)
        {
            if (AddressOf(self, moreParts[i2]).as<CMapObject>()->category >= 0 && AddressOf(self, moreParts[i2]).as<CMapObject>()->index >= 0)
            {
                sceVu0CopyVector(out, AddressOf(self, moreParts[i2].positionX));
                out->w = 1.0f;
                sceVu0ApplyMatrix(vector, AddressOf(g_mgRenderInfo, gap004[12]), out);
                Float z = vector->z;
                if (z > f && z < shadowDepths2)
                {
                    CMapObject_DrawShade(AddressOf(self, moreParts[i2]));
                    if (AddressOf(self, moreParts[i2]).as<CMapObject>()->shadowFrame)
                    {
                        int n = a1 != 0;
                        if (vector->z > 300.0f)
                            n = 1;
                        CMapObject_DrawShadow(AddressOf(self, moreParts[i2]), n);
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
        Pointer<FVector> out(frame + 0x70);
        Pointer<CMapParts> mapParts = AddressOf(self, parts[0]);
        int i = 0;
        while (turn(i < 128))
        {
            int areaNo = mapParts->areaNo;
            if (areaNo < 0 || self->areaShown[areaNo])
            {
                if (self->clipDist > 0.0f)
                {
                    CMapParts_GetPosition(mapParts, out);
                    Float distVector = DistVector2(out, AddressOf(self, clipX));
                    if (distVector <= self->clipDist)
                        CMapParts_DrawEffect(mapParts, cameraFollow, editNowTime, effectGroup);
                }
                else
                    CMapParts_DrawEffect(mapParts, cameraFollow, editNowTime, effectGroup);
            }
            i++;
            mapParts++;
        }
        for (int i2 = 0; turn(i2 < 64); i2++)
        {
            int n = i2 * 7;
            CMapParts_DrawEffect(self.address + n * 96 + 0x15f40, cameraFollow, editNowTime, effectGroup);
        }
    }

    // CEditGround::Save(char *): it calls CMapParts::GetPosition, WriteFile.
    DC_FUNCTION(0x1a4780, "Save__11CEditGroundFPc", void, CEditGround_Save, (Pointer<CEditGround> self, Pointer<char> a1))
    {
        Frame<0x1020> frame;
        Pointer<TownPartsFile> townPartsFile(frame + 0x70);
        Pointer<FVector> out(frame + 0x1010);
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
                        Pointer<CMapParts> partsTable = self->partsTable;
                        if (partsKind == partsTable[i].partsKind)
                        {
                            index = partsTable[i].index;
                            break;
                        }
                    }
                }
                CMapParts_GetPosition(AddressOf(self, parts[part]), out);
                townPartsRecord->partsNo = index;
                townPartsRecord->turns = self->parts[part].turns;
                townPartsRecord->x = out->x;
                townPartsRecord->y = out->y;
                townPartsRecord->z = out->z;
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
        WriteFile(0x29b430 /* "host0:y:/ps2/dc_data/gdata0.edt" */, townPartsFile, townPartsFile->size);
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
        else if (!LoadFile2(0x29b450 /* "gdata0.edt" */, townPartsFile, 0, 0))
            return;
        int recordsOffset = townPartsFile.address + townPartsFile->recordsOffset;
        Pointer<TownPartsRecord> townPartsRecord(recordsOffset);
        int count2 = 0;
        while (turn(count2 < townPartsFile->count))
        {
            int partsNo = townPartsRecord->partsNo;
            if (partsNo < 0 || partsNo >= 24)
                break;
            int n = partsNo * 7;
            if (CMapParts_ChangeAltData(self->partsTable.address + n * 96))
                CEditGround_SetMapParts(self, townPartsRecord->partsNo, 1.0f + townPartsRecord->x, townPartsRecord->y, 1.0f + townPartsRecord->z, townPartsRecord->turns);
            count2++;
            townPartsRecord++;
        }
        Pointer<TownPartsRecord> townPartsRecord2(recordsOffset);
        int count3 = 0;
        while (turn(count3 < townPartsFile->count))
        {
            int partsNo = townPartsRecord2->partsNo;
            if (partsNo < 0 || partsNo >= 24)
                break;
            Pointer<CMapParts> partsTable = self->partsTable;
            int partsKind = partsTable[partsNo].partsKind;
            if (partsKind != 3 && partsKind != 5)
                CEditGround_SetMapParts(self, partsNo, 1.0f + townPartsRecord2->x, townPartsRecord2->y, 1.0f + townPartsRecord2->z, townPartsRecord2->turns);
            else
            {
                for (int partsNo2 = 0; turn(partsNo2 < 24); partsNo2++)
                {
                    if (partsTable[partsNo2].partsKind == 2)
                    {
                        CEditGround_SetMapParts(self, partsNo2, 1.0f + townPartsRecord2->x, townPartsRecord2->y, 1.0f + townPartsRecord2->z, townPartsRecord2->turns);
                        break;
                    }
                }
            }
            count3++;
            townPartsRecord2++;
        }
        Pointer<TownPartsRecord> townPartsRecord3(recordsOffset);
        int count4 = 0;
        while (turn(count4 < townPartsFile->count))
        {
            int partsNo = townPartsRecord3->partsNo;
            if (partsNo < 0 || partsNo >= 24)
                break;
            int partsKind = self->partsTable[partsNo].partsKind;
            if (partsKind == 5 || partsKind == 3)
                CEditGround_SetMapParts(self, partsNo, 1.0f + townPartsRecord3->x, townPartsRecord3->y, 1.0f + townPartsRecord3->z, townPartsRecord3->turns);
            count4++;
            townPartsRecord3++;
        }
        for (int area = 0; turn(area < 4); area++)
        {
            Pointer<CEditArea> areas = self->areas[area];
            if (areas)
            {
                CEditArea_RemakeGrid(areas);
                CEditArea_RemakeGrid(self->areas[area]);
            }
        }
    }

    // CEditGround::Save(int, CSaveData *): it calls CSaveData::GetParts, CMapParts::GetPosition.
    DC_FUNCTION(0x1a4c90, "Save__11CEditGroundFiP9CSaveData", void, CEditGround_Save2, (Pointer<CEditGround> self, int edNowMap, Pointer<CSaveData> saveData))
    {
        Frame<0x80> frame;
        Pointer<FVector> out(frame + 0x60);
        Pointer<int> parts3(frame + 0x7c);
        Pointer<TownPartsRecord> parts2 = CSaveData_GetParts(saveData, edNowMap, parts3);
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
                        Pointer<CMapParts> partsTable = self->partsTable;
                        if (partsKind == partsTable[i].partsKind)
                        {
                            index = partsTable[i].index;
                            break;
                        }
                    }
                }
                CMapParts_GetPosition(AddressOf(self, parts[part]), out);
                parts2->partsNo = index;
                parts2->turns = *AddressOf(self, parts[part].turns).as<uint16_t>();
                parts2->x = out->x;
                parts2->y = out->y;
                parts2->z = out->z;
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
        Pointer<int> parts3(frame + 0x504c);
        Pointer<TownPartsRecord> townPartsRecord = bytes.as<TownPartsRecord>();
        Pointer<TownPartsRecord> parts2 = CSaveData_GetParts(saveData, edNowMap, parts3);
        if (!parts2)
            return;
        townPartsFile->count = uint16_t(*parts3);
        townPartsFile->recordsOffset = 8;
        int i = 0;
        for (;;)
        {
            if (i >= *parts3)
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
            parts2++;
            townPartsRecord++;
            i++;
        }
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
    DC_FUNCTION(0x1a4f50, "PickUpPoly__11CEditGroundFP6CCPoly7CBoxVu0i", int, CEditGround_PickUpPoly, (Pointer<CEditGround> self, int n1_Alloc, int a2, int a3))
    {
        Frame<0xa0> frame;
        Pointer<Quad> boxCorners(frame + 0x80);
        Quad quad = *Pointer<Quad>(a2 + 16);
        boxCorners[0] = *Pointer<Quad>(a2);
        boxCorners[1] = quad;
        int i = 0;
        int i2 = n1_Alloc;
        Pointer<CMapParts> mapParts = AddressOf(self, parts[0]);
        int i3 = 0;
        while (turn(i3 < 128))
        {
            if (mapParts->index >= 0 && (!a3 || mapParts->partsKind))
            {
                Pointer<CFrame> collisionFrame = CMapObject_GetCollisionFrame(mapParts);
                if (collisionFrame && CMapParts_CheckBox(mapParts, boxCorners))
                {
                    int pickUpNearPoly = CFrame_PickUpNearPoly(collisionFrame, i2, boxCorners);
                    i2 += pickUpNearPoly * 80;
                    i += pickUpNearPoly;
                }
            }
            i3++;
            mapParts++;
        }
        for (int morePart = 0; turn(morePart < 64); morePart++)
        {
            if (self->moreParts[morePart].index >= 0)
            {
                Pointer<CMapParts> mapParts2 = AddressOf(self, moreParts[morePart]);
                Pointer<CFrame> collisionFrame = CMapObject_GetCollisionFrame(mapParts2);
                if (collisionFrame && CMapParts_CheckBox2(mapParts2, boxCorners))
                {
                    int pickUpNearPoly = CFrame_PickUpNearPoly(collisionFrame, i2, boxCorners);
                    i2 += pickUpNearPoly * 80;
                    i += pickUpNearPoly;
                }
            }
        }
        for (int area = 0; turn(area < 4); area++)
        {
            Pointer<CEditArea> areas = self->areas[area];
            if (areas)
            {
                int pickUpPoly = CEditArea_PickUpPoly2(areas, i2, boxCorners);
                i2 += pickUpPoly * 80;
                i += pickUpPoly;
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
    DC_FUNCTION(0x1a5210, "PickUpCameraPoly__11CEditGroundFP6CCPolyR7CBoxVu0i", int, CEditGround_PickUpCameraPoly, (Pointer<CEditGround> self, int n1_Alloc, int boxCorners, int a3))
    {
        Frame<0xa0> frame;
        Pointer<FVector> vector(frame + 0x90);
        int i = 0;
        int i2 = n1_Alloc;
        Pointer<CMapParts> mapParts = AddressOf(self, parts[0]);
        int i3 = 0;
        while (turn(i3 < 128 && a3 & 2))
        {
            if (mapParts->index >= 0)
            {
                Pointer<CFrame> collisionFrame2 = mapParts->collisionFrame2;
                if (collisionFrame2)
                {
                    CFrame_SetPosition2(collisionFrame2, mapParts->positionX, mapParts->positionY, mapParts->positionZ);
                    CFrame_SetRotation(mapParts->collisionFrame2, mapParts->rotationX, mapParts->rotationY, mapParts->rotationZ);
                    Pointer<CFrame> collisionFrame22 = mapParts->collisionFrame2;
                    if (collisionFrame22 && CMapParts_CheckBox(mapParts, boxCorners))
                    {
                        int pickUpNearPoly = CFrame_PickUpNearPoly(collisionFrame22, i2, boxCorners);
                        i2 += pickUpNearPoly * 80;
                        i += pickUpNearPoly;
                    }
                }
            }
            i3++;
            mapParts++;
        }
        for (int morePart = 0; turn(morePart < 64 && a3 & 1); morePart++)
        {
            if (self->moreParts[morePart].index >= 0)
            {
                Pointer<CFrame> collisionFrame2 = self->moreParts[morePart].collisionFrame2;
                if (collisionFrame2)
                {
                    CFrame_SetPosition2(collisionFrame2, self->moreParts[morePart].positionX, self->moreParts[morePart].positionY, self->moreParts[morePart].positionZ);
                    CFrame_SetRotation(self->moreParts[morePart].collisionFrame2, self->moreParts[morePart].rotationX, self->moreParts[morePart].rotationY, self->moreParts[morePart].rotationZ);
                    Pointer<CFrame> collisionFrame22 = self->moreParts[morePart].collisionFrame2;
                    if (collisionFrame22 && CMapParts_CheckBox(AddressOf(self, moreParts[morePart]), boxCorners))
                    {
                        int pickUpNearPoly = CFrame_PickUpNearPoly(collisionFrame22, i2, boxCorners);
                        i2 += pickUpNearPoly * 80;
                        i += pickUpNearPoly;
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
                i += CEditArea_PickUpPoly3(self->areas[area], i2, vector->x, vector->y, vector->z);
            }
        }
        return i;
    }
}
