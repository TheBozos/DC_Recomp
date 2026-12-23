// The dungeon map's water (CDungeonMap::DrawWater): of the floor's 16 x 16 cells, the one nearest the player that
// has water (its part's + 0x520) under 320 is drawn: CWater's vertices from the cell's part, its frame at the cell
// (160 apart), its colour, every 30 frames its parameters (speed and height, 11) and a shake, its ripples (Hamon)
// and its VU1 draw (CWater::DrawVu1 with no packet: the port draws the water natively, so the packet argument is a
// GS remnant left as the original passes it); a cell's own frame drawn at it when it has one; and the water's
// sound (SE 0x3D, or 0x34 with no water) by its distance (under 300, SndGetVolPan's volume and pan, silent when
// asked), else off. Its 30-frame counter (a function static with its started byte) left guest RAM for the native
// world (world.h: dunWaterTimer).
#include "dc/decomp/functions.h"
#include "dc/decomp/globals.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"
#include "dc/decomp/world.h"

#include "bozo/recomp.h"

#include <cstdint>
#include <initializer_list>

namespace dc::game
{
    using namespace decomp;

    // void CDungeonMap::DrawWater(float *player, int silent). s5 this; s7 player; s4 silent; s2 the nearest cell's
    // water; s6 the 30th frame; s1, s0 the row and column; s8 and sp + 0xBC the nearest's.
    DC_FUNCTION(0x1c4940, "DrawWater__11CDungeonMapFPfi", void, CDungeonMap_DrawWater, (Pointer<DngMap> self, Pointer<Float> player, int silent))
    {
        Frame<0xf0> frame;
        Pointer<FVector> vector(frame + 0xc0);
        Pointer<FVector> position(frame + 0xd0);
        Pointer<Float> volume(frame + 0xe0);
        Pointer<Float> out(frame + 0xe4);
        Pointer<Float> volume2(frame + 0xe8);
        Pointer<Float> out2(frame + 0xec);
        World &w = world();
        int waterSet = 0;
        Float nearest = 320.0f;
        Float brightness = 300.0f;
        int flag = 0;
        if (!w.dunWaterStarted)
        {
            w.dunWaterTimer = 0;
            w.dunWaterStarted = 1;
        }
        if (w.dunWaterTimer >= 30)
        {
            w.dunWaterTimer = 0;
            flag = 1;
        }
        else
            w.dunWaterTimer++;
        uint32_t cellX = 0;
        int cellZ = 0;
        for (int i = 0; turn(i < 16); i++)
        {
            for (int i2 = 0; turn(i2 < 16); i2++)
            {
                int part = self->cells[i2 + i * 20].part;
                if (part != -1 && self->parts[part].waterSet)
                {
                    vector->x = 160.0f * Float(i2);
                    vector->y = self->parts[part].waterCorners[0].y;
                    vector->z = 160.0f * Float(i);
                    Float distance = DistVector2(player, vector);
                    if (distance < nearest)
                    {
                        waterSet = int(AddressOf(self, parts[part].waterSet).address);
                        nearest = distance;
                        position->x = vector->x;
                        position->y = vector->y;
                        position->z = vector->z;
                        cellX = i2;
                        cellZ = i;
                    }
                    if (brightness >= distance)
                        brightness = distance;
                }
            }
        }
        if (waterSet)
        {
            CWater_SetVertex(AddressOf(self, water), waterSet + 16, waterSet + 32, waterSet + 48, waterSet + 64);
            CFrame_SetPosition(AddressOf(self, water.frame), position);
            CWater_SetColor(AddressOf(self, water), *Pointer<uint8_t>(waterSet + 80), *Pointer<uint8_t>(waterSet + 84), *Pointer<uint8_t>(waterSet + 88), 128);
            if (flag)
            {
                if (!w.dunNumber && w.dunNumber == 6)
                    CWater_SetParam(AddressOf(self, water), 0.12f, 0.018f, 1.0f, 11.0f);
                else
                    CWater_SetParam(AddressOf(self, water), 0.12f, 0.018f, 0.0f, 11.0f);
                CWater_Shake(AddressOf(self, water), 16, 4, 2.15f);
            }
            CWater_Hamon(AddressOf(self, water));
            CWater_DrawVu1(AddressOf(self, water), g_mgRenderInfo, 0, 0);
        }
        if (!waterSet)
        {
            if (brightness >= 300.0f)
            {
                SndSetSeVol(52, 0, 0);
                return;
            }
            SndGetVolPan(volume2, out2, position, 50.0f, 300.0f);
            if (silent)
                *volume2 = 0.0f;
            SndSetSeVolf(52, *volume2, 0);
            SndSetSePanf(52, *out2, 0);
            return;
        }
        if (*Pointer<uint32_t>(waterSet + 92))
        {
            if (self->nearWaterModel)
            {
                CFrame_SetPosition2(self->nearWaterModel, 160.0f * Float(int(cellX)), 0.0f, 160.0f * Float(cellZ));
                MGDraw(self->nearWaterModel);
            }
        }
        if (brightness >= 300.0f)
        {
            SndSetSeVol(61, 0, 0);
            return;
        }
        SndGetVolPan(volume, out, position, 50.0f, 300.0f);
        if (silent)
            *volume = 0.0f;
        SndSetSeVolf(61, *volume, 0);
        SndSetSePanf(61, *out, 0);
    }

    // CDungeonMap::DrawFire(CFrameVu1 *, CCameraFollow *): it calls sceVu0CopyVector, CCamera::GetPos,
    // sceVu0ScaleVectorXYZ, CTextureManager::GetTexture, CFireOmni::SetTexture, CFireOmni::FireCreate, fptosi, sinf and
    // others.
    DC_FUNCTION(0x1c40c0, "DrawFire__11CDungeonMapFP9CFrameVu1P13CCameraFollow", void, CDungeonMap_DrawFire, (Pointer<DngMap> self, Pointer<CFrameVu1> frameVu1, Pointer<CCameraFollow> cameraFollow))
    {
        Frame<0x140> frame;
        Pointer<DungeonDrawFireFrame> dungeonDrawFireFrame(frame + 0x0);
        Pointer<FVector> vector(frame + 0xd0);
        Pointer<FVector> position(frame + 0xe0);
        Pointer<FVector> pos(frame + 0xf0);
        Pointer<FVector> pos2(frame + 0x100);
        Pointer<FVector> vector2(frame + 0x110);
        Pointer<FVector> position2(frame + 0x120);
        sceVu0CopyVector(position, AddressOf(frameVu1, position));
        CCamera_GetPos(cameraFollow, pos2);
        CCamera_GetPos(cameraFollow, pos);
        sceVu0ScaleVectorXYZ(pos, pos, 0.1f);
        Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, "lightling", -1);
        CFireOmni_SetTexture(AddressOf(self, fire), texture, CTextureManager_GetTexture2(TexManager, "blender", -1));
        CFireOmni_FireCreate(AddressOf(self, fire));
        sceVu0CopyVector(position2, AddressOf(frameVu1, position));
        position2->x /= 10.0f;
        position2->y /= 10.0f;
        position2->z /= 10.0f;
        uint32_t x = fptosi(pos2->x / 160.0f);
        int z = fptosi(pos2->z / 160.0f);
        Float brightness = 16000.0f;
        Float z2;
        Float x2;
        for (int i = z - 5; turn(i < z + 5); i++)
        {
            for (int i2 = x - 5; turn(i2 < int(x + 5)); i2++)
            {
                if (i >= 0 && i < 20 && i2 >= 0 && i2 < 20 && self->cells[i2 + i * 20].part != -1 && self->cells[i2 + i * 20].word08 <= 160.0f * (3.0f + self->viewLevel))
                {
                    int point = 0;
                    for (;;)
                    {
                        int part = self->cells[i2 + i * 20].part;
                        if (point >= self->parts[part].pointCount)
                            break;
                        loopTurned();
                        *vector = {self->parts[part].points[point].x, self->parts[part].points[point].y, self->parts[part].points[point].z, 1.0f};
                        uint32_t pointKind = self->parts[part].pointKinds[point];
                        int turns = 4 - self->cells[i2 + i * 20].turn;
                        Float angle = 3.1415927f * Float(turns * 90) / 180.0f;
                        if (self->cells[i2 + i * 20].turn)
                        {
                            Float sine = sinf(angle);
                            Float z3 = -vector->z * sine;
                            Float cosine = cosf(angle);
                            Float x3 = z3 - vector->x * cosine;
                            sine = sinf(angle);
                            Float x4 = -vector->x * sine;
                            cosine = cosf(angle);
                            z2 = x4 + vector->z * cosine;
                            x2 = x3 * -1.0f;
                        }
                        else
                        {
                            x2 = vector->x;
                            z2 = vector->z;
                        }
                        vector->x = x2 + 16.0f * Float(i2);
                        Float z3 = z2 + 16.0f * Float(i);
                        vector->z = z3;
                        Float y = vector->y;
                        self->fire.position.x = 10.0f * vector->x;
                        self->fire.position.y = 10.0f * y;
                        self->fire.position.z = 10.0f * z3;
                        self->fire.position.w = 1.0f;
                        CFireOmni_DrawFire(AddressOf(self, fire), 1, 1, cameraFollow, position, 1.0f, pointKind, 15.0f);
                        Float distance = DistVector2(pos, vector);
                        if (brightness >= distance)
                        {
                            brightness = distance;
                            sceVu0CopyVector(vector2, vector);
                            sceVu0ScaleVectorXYZ(vector2, vector2, 10.0f);
                        }
                        point++;
                    }
                }
            }
        }
        if (brightness <= 30.0f)
        {
            SndGetVolPan(AddressOf(dungeonDrawFireFrame, soundVolume), AddressOf(dungeonDrawFireFrame, soundPan), vector2, 10.0f, 500.0f);
            SndSetSeVolf(53, dungeonDrawFireFrame->soundVolume, 0);
            SndSetSePanf(53, dungeonDrawFireFrame->soundPan, 0);
        }
        else
            SndSetSeVol(53, 0, 0);
    }

    // CDungeonMap::DrawRaster(CFrameVu1 *): it calls sceVu0CopyVector, fptosi, sinf, cosf, CFireOmni::DrawRaster.
    DC_FUNCTION(0x1c4610, "DrawRaster__11CDungeonMapFP9CFrameVu1", void, CDungeonMap_DrawRaster, (Pointer<DngMap> self, Pointer<CFrameVu1> frameVu1))
    {
        Frame<0xc0> frame;
        Pointer<FVector> position(frame + 0xb0);
        sceVu0CopyVector(position, AddressOf(frameVu1, position));
        int x = fptosi(position->x / 160.0f);
        int z = fptosi(position->z / 160.0f);
        Float localX;
        for (int i = z - 4; turn(i < z + 4); i++)
        {
            for (int i2 = x - 4; turn(i2 < x + 4); i2++)
            {
                if (i >= 0 && i < 20 && i2 >= 0 && i2 < 20 && self->cells[i2 + i * 20].part != -1 && self->cells[i2 + i * 20].word08 <= 240.0f && self->cells[i2 + i * 20].word0C == 1)
                {
                    int point = 0;
                    for (;;)
                    {
                        int part = self->cells[i2 + i * 20].part;
                        if (point >= self->parts[part].pointCount)
                            break;
                        loopTurned();
                        Float x2 = self->parts[part].points[point].x;
                        Float y = self->parts[part].points[point].y;
                        Float z2 = self->parts[part].points[point].z;
                        int turn = self->cells[i2 + i * 20].turn;
                        int turns = 4 - turn;
                        Float angle = 3.1415927f * Float(turns * 90) / 180.0f;
                        if (turn)
                        {
                            Float sinf2 = -z2 * sinf(angle);
                            Float cosf2 = sinf2 - x2 * cosf(angle);
                            sinf2 = -x2 * sinf(angle);
                            z2 = sinf2 + z2 * cosf(angle);
                            localX = cosf2 * -1.0f;
                        }
                        else
                            localX = x2;
                        self->fire.position.x = 10.0f * (localX + 16.0f * Float(i2));
                        self->fire.position.y = 10.0f * y;
                        self->fire.position.z = 10.0f * (z2 + 16.0f * Float(i));
                        self->fire.position.w = 1.0f;
                        CFireOmni_DrawRaster(AddressOf(self, fire));
                        point++;
                    }
                }
            }
        }
    }

    // CDungeonMap::DrawItemBox(float *): it calls DistVector, CFrame::SetPosition, sceVu0CopyVector,
    // CFrame::SetRotation, MGDraw.
    DC_FUNCTION(0x1c4de0, "DrawItemBox__11CDungeonMapFPf", void, CDungeonMap_DrawItemBox, (Pointer<DngMap> self, Pointer<Float> viewPos))
    {
        Frame<0x70> frame;
        Pointer<FVector> position(frame + 0x60);
        if (!self->treasureBoxTop0)
            return;
        if (!self->treasureBoxModel0)
            return;
        if (!self->treasureBoxModel1)
            return;
        if (!self->treasureBoxTop1)
            return;
        for (int chest = 0; turn(chest < 24); chest++)
        {
            if (self->treasureBoxes[chest].used)
            {
                int address = int(AddressOf(self, treasureBoxes[chest].posX).address);
                Float distance = DistVector2(address, viewPos);
                if (distance <= 160.0f * self->viewLevel)
                {
                    if (self->treasureBoxes[chest].type != 1)
                    {
                        if (!self->treasureBoxes[chest].type)
                        {
                            CFrame_SetPosition(self->treasureBoxModel0, address);
                            sceVu0CopyVector(position, self->treasureBoxModel0 + 544);
                            position->y += 8.0f;
                            position->z -= 5.0f;
                            CFrame_SetPosition(self->treasureBoxTop0, position);
                            CFrame_SetRotation(self->treasureBoxTop0, 3.1415927f * self->treasureBoxes[chest].angle / 180.0f, 0.0f, 0.0f);
                            MGDraw(self->treasureBoxModel0);
                            MGDraw(self->treasureBoxTop0);
                        }
                    }
                    else
                    {
                        CFrame_SetPosition(self->treasureBoxModel1, address);
                        sceVu0CopyVector(position, self->treasureBoxModel1 + 544);
                        position->y += 3.0f;
                        position->z -= 3.0f;
                        CFrame_SetPosition(self->treasureBoxTop1, position);
                        CFrame_SetRotation(self->treasureBoxTop1, 3.1415927f * self->treasureBoxes[chest].angle / 180.0f, 0.0f, 0.0f);
                        MGDraw(self->treasureBoxModel1);
                        MGDraw(self->treasureBoxTop1);
                    }
                }
            }
        }
    }

    // CDungeonMap::DrawAtraBoll(float *): it calls DistVector, sceVu0CopyVector, sinf, CFrame::SetPosition, MGDraw.
    DC_FUNCTION(0x1c5100, "DrawAtraBoll__11CDungeonMapFPf", void, CDungeonMap_DrawAtraBoll, (Pointer<DngMap> self, Pointer<Float> viewPos))
    {
        Frame<0x70> frame;
        Pointer<FVector> position(frame + 0x60);
        if (!self->atlaBallModel)
            return;
        for (int atlaBall = 0; turn(atlaBall < self->atlaBallCount); atlaBall++)
        {
            if (self->atlaBalls[atlaBall].active)
            {
                Pointer<DngAtlaBall> dngAtlaBall = AddressOf(self, atlaBalls[atlaBall]);
                Float distance = DistVector2(dngAtlaBall, viewPos);
                if (distance <= 160.0f * self->viewLevel)
                {
                    sceVu0CopyVector(position, dngAtlaBall);
                    Float sine = sinf(self->atlaBalls[atlaBall].bob);
                    position->y += sine;
                    CFrame_SetPosition(self->atlaBallModel, position);
                    MGDraw(self->atlaBallModel);
                    Float bob = self->atlaBalls[atlaBall].bob;
                    if (bob <= 360.0f)
                        self->atlaBalls[atlaBall].bob = bob + 0.1f;
                    else
                        self->atlaBalls[atlaBall].bob = 0.0f;
                }
            }
        }
    }

    // CDungeonMap::CreateCollision(CCPoly *, CBoxVu0, int): it calls sceVu0CopyVector, DistVector, CFrame::SetPosition,
    // CFrame::PickUpNearPoly.
    DC_FUNCTION(0x1c5270, "CreateCollision__11CDungeonMapFP6CCPoly7CBoxVu0i", int, CDungeonMap_CreateCollision, (Pointer<DngMap> self, int n1_Alloc, int box, int dunMoveCount))
    {
        Frame<0xa0> frame;
        Pointer<Quad> boxCorners(frame + 0x70);
        Pointer<FVector> position(frame + 0x90);
        int i = dunMoveCount;
        Quad quad = *Pointer<Quad>(box + 16);
        boxCorners[0] = *Pointer<Quad>(box);
        boxCorners[1] = quad;
        Pointer<CFrame> rootFrame = charaMain().rootFrame;
        sceVu0CopyVector(position, AddressOf(rootFrame, position));
        Pointer<CFrame> atlaBallCollision = self->atlaBallCollision;
        if (!atlaBallCollision)
            return rootFrame.address;
        for (int atlaBall = 0; turn(atlaBall < self->atlaBallCount); atlaBall++)
        {
            if (self->atlaBalls[atlaBall].active)
            {
                Pointer<DngAtlaBall> dngAtlaBall = AddressOf(self, atlaBalls[atlaBall]);
                if (DistVector2(dngAtlaBall, position) <= 400.0f)
                {
                    CFrame_SetPosition(atlaBallCollision, dngAtlaBall);
                    i += CFrame_PickUpNearPoly(atlaBallCollision, n1_Alloc + i * 80, boxCorners);
                }
            }
        }
        return i;
    }

    // buildRoom(int, int, int, int, int): a leaf (no calls).
    DC_FUNCTION(0x1c53c0, "buildRoom__Fiiiii", int, buildRoom, (int x, int z, int width, int depth2, int randomMapCount))
    {
        int flag = 1;
        for (int i = -1; turn(i < depth2 + 2); i++)
        {
            for (int i2 = -1; turn(i2 < width + 2); i2++)
            {
                int cellX = i2 + x;
                if (cellX >= 0 && cellX < 20)
                {
                    if (i + z >= 0 && i + z < 20 && g_buildMapDat[i2 + (x + (i + z) * 20)].kind != 0xffffffff)
                        flag = 0;
                }
            }
        }
        if (!flag)
            return flag;
        for (int i = 0; turn(i < depth2); i++)
        {
            for (int i2 = 0; turn(i2 < width); i2++)
            {
                int cellOffset = (i2 + (x + (z + i) * 20)) * 76;
                Pointer<BuildMapCell>(cellOffset + g_buildMapDat.address)->kind = 17;
                Element(BuildMapCell, rooms, uint32_t(randomMapCount * 4 + (cellOffset + AddressOf(g_buildMapDat, rooms[0]).address))) = 1;
                Member(BuildMapCell, flags, uint32_t(cellOffset + AddressOf(g_buildMapDat, flags).address)) |= 1;
            }
        }
        return 1;
    }

    // mapPartsFilter(): it calls rand.
    DC_FUNCTION(0x1c5550, "mapPartsFilter__Fv", void, mapPartsFilter, ())
    {
        int flags;
        int flags2;
        int flags3;
        int flags4;
        for (int i = 0; turn(i < 20); i++)
        {
            for (int i2 = 0; turn(i2 < 20); i2++)
            {
                if ((g_buildMapDat[i2 + i * 20].flags & 2) == 2)
                {
                    int from = 15;
                    int cellAbove = (i2 + (i - 1) * 20) * 76;
                    int flags5 = Member(BuildMapCell, flags, uint32_t(cellAbove + AddressOf(g_buildMapDat, flags).address));
                    int cellBelow = (i2 + (i + 1) * 20) * 76;
                    int flags6 = Member(BuildMapCell, flags, uint32_t(cellBelow + AddressOf(g_buildMapDat, flags).address));
                    int flags7 = g_buildMapDat[i2 + i * 20 + 1].flags;
                    int flags8 = g_buildMapDat[i2 + i * 20 - 1].flags;
                    int flag = 1;
                    if ((flags5 & 5) == 1)
                        flag = 0;
                    if (flags5 & 384 && Member(BuildMapCell, turn, uint32_t(cellAbove + AddressOf(g_buildMapDat, turn).address)))
                        flag = 0;
                    int flag2 = 1;
                    if ((flags6 & 5) == 1)
                        flag2 = 0;
                    if (flags6 & 384 && Member(BuildMapCell, turn, uint32_t(cellBelow + AddressOf(g_buildMapDat, turn).address)) != 2)
                        flag2 = 0;
                    int flag3 = 1;
                    if ((flags7 & 5) == 1)
                        flag3 = 0;
                    if (flags7 & 384 && g_buildMapDat[i2 + i * 20 + 1].turn != 1)
                        flag3 = 0;
                    int flag4 = 1;
                    if ((flags8 & 5) == 1)
                        flag4 = 0;
                    if (flags8 & 384 && g_buildMapDat[i2 + i * 20 - 1].turn != 3)
                        flag4 = 0;
                    for (int room = 0; turn(room < 16); room++)
                    {
                        if (g_buildMapDat[i2 + i * 20].rooms[room] == 1)
                        {
                            if (Element(BuildMapCell, rooms, uint32_t(room * 4 + (cellAbove + AddressOf(g_buildMapDat, rooms[0]).address))) == 1 && flag)
                                from = from & -2;
                            if (Element(BuildMapCell, rooms, uint32_t(room * 4 + (cellBelow + AddressOf(g_buildMapDat, rooms[0]).address))) == 1 && flag2)
                                from = from & -9;
                            if (g_buildMapDat[i2 + i * 20 + 1].rooms[room] == 1 && flag3)
                                from = from & -3;
                            if (g_scanRoomInfoWork->cells[room + (i2 + i * 20) * 19 + 239] == 1 && flag4)
                                from = from & -5;
                        }
                    }
                    for (int i3 = 0; turn(i3 < 15); i3++)
                    {
                        if (from == chainTableRoad[i3].from)
                        {
                            g_buildMapDat[i2 + i * 20].kind = chainTableRoad[i3].kind;
                            g_buildMapDat[i2 + i * 20].turn = chainTableRoad[i3].turn;
                        }
                    }
                }
                if ((g_buildMapDat[i2 + i * 20].flags & 1) == 1)
                {
                    int from = 15;
                    if (i)
                        flags = g_buildMapDat[i2 + (i - 1) * 20].flags & 1;
                    else
                        flags = 0;
                    if (i != 19)
                        flags2 = g_buildMapDat[i2 + (i + 1) * 20].flags & 1;
                    else
                        flags2 = 0;
                    if (i2 != 19)
                        flags3 = g_buildMapDat[i2 + i * 20 + 1].flags & 1;
                    else
                        flags3 = 0;
                    if (i2)
                        flags4 = g_buildMapDat[i2 + i * 20 - 1].flags & 1;
                    else
                        flags4 = 0;
                    if (flags == 1)
                        from = 14;
                    if (flags2 == 1)
                        from = from & -9;
                    if (flags3 == 1)
                        from = from & -3;
                    if (flags4 == 1)
                        from = from & -5;
                    for (int i3 = 0; turn(i3 < 8); i3++)
                    {
                        if (from == chainTableRoom[i3].from)
                        {
                            g_buildMapDat[i2 + i * 20].kind = chainTableRoom[i3].kind;
                            g_buildMapDat[i2 + i * 20].turn = chainTableRoom[i3].turn;
                        }
                    }
                }
                if ((g_buildMapDat[i2 + i * 20].flags & 1028) == 4)
                {
                    int from = 0;
                    if ((g_buildMapDat[i2 + (i - 1) * 20].flags & 1) == 1)
                        from = 1;
                    if ((g_buildMapDat[i2 + (i + 1) * 20].flags & 1) == 1)
                        from |= 8;
                    if ((g_buildMapDat[i2 + i * 20 + 1].flags & 1) == 1)
                        from |= 2;
                    if ((g_buildMapDat[i2 + i * 20 - 1].flags & 1) == 1)
                        from |= 4;
                    for (int i3 = 0; turn(i3 < 4); i3++)
                    {
                        if (from == chainTableDoor[i3].from)
                            g_buildMapDat[i2 + i * 20].kind = chainTableDoor[i3].kind;
                    }
                }
                if ((g_buildMapDat[i2 + i * 20].flags & 8) == 8)
                {
                    g_buildMapDat[i2 + i * 20].kind = 32;
                    g_buildMapDat[i2 + i * 20].turn = 0;
                }
                if ((g_buildMapDat[i2 + i * 20].flags & 64) == 64)
                {
                    if (100.0f * Float(rand()) / 2.1474836e+09f <= 50.0f)
                        g_buildMapDat[i2 + i * 20].kind = 45;
                    else
                        g_buildMapDat[i2 + i * 20].kind = 46;
                    g_buildMapDat[i2 + i * 20].turn = 0;
                }
                if ((g_buildMapDat[i2 + i * 20].flags & 16) == 16)
                {
                    int from = 0;
                    int flags5 = 0;
                    int flags6 = 0;
                    int flags7 = 0;
                    int flags8 = 0;
                    if (i)
                        flags8 = g_buildMapDat[i2 + (i - 1) * 20].flags;
                    if (i != 19)
                        flags7 = g_buildMapDat[i2 + (i + 1) * 20].flags;
                    if (i2 != 19)
                        flags6 = g_buildMapDat[i2 + i * 20 + 1].flags;
                    if (i2)
                        flags5 = g_buildMapDat[i2 + i * 20 - 1].flags;
                    if ((flags8 & 16) == 16)
                        from = 1;
                    if ((flags7 & 16) == 16)
                        from |= 8;
                    if ((flags6 & 16) == 16)
                        from |= 2;
                    if ((flags5 & 16) == 16)
                        from |= 4;
                    if ((flags8 & 1) == 1)
                        from |= 16;
                    if ((flags7 & 1) == 1)
                        from |= 128;
                    if ((flags6 & 1) == 1)
                        from |= 32;
                    if ((flags5 & 1) == 1)
                        from |= 64;
                    for (int i3 = 0; turn(i3 < 6); i3++)
                    {
                        if (from == chainTableDivid[i3].from)
                            g_buildMapDat[i2 + i * 20].kind = chainTableDivid[i3].kind;
                    }
                }
                if ((g_buildMapDat[i2 + i * 20].flags & 32) == 32)
                {
                    int from = 0;
                    int flags5 = 0;
                    int flags6 = 0;
                    int flags7 = 0;
                    int flags8 = 0;
                    if (i)
                        flags8 = g_buildMapDat[i2 + (i - 1) * 20].flags;
                    if (i != 19)
                        flags7 = g_buildMapDat[i2 + (i + 1) * 20].flags;
                    if (i2 != 19)
                        flags6 = g_buildMapDat[i2 + i * 20 + 1].flags;
                    if (i2)
                        flags5 = g_buildMapDat[i2 + i * 20 - 1].flags;
                    if ((flags8 & 16) == 16)
                        from = 1;
                    if ((flags7 & 16) == 16)
                        from |= 8;
                    if ((flags6 & 16) == 16)
                        from |= 2;
                    if ((flags5 & 16) == 16)
                        from |= 4;
                    for (int i3 = 0; turn(i3 < 2); i3++)
                    {
                        if (from == chainTableDividDoor[i3].from)
                            g_buildMapDat[i2 + i * 20].kind = chainTableDividDoor[i3].kind;
                    }
                }
                if ((g_buildMapDat[i2 + i * 20].flags & 128) == 128)
                    g_buildMapDat[i2 + i * 20].kind = 30;
                if ((g_buildMapDat[i2 + i * 20].flags & 256) == 256)
                    g_buildMapDat[i2 + i * 20].kind = 31;
                if ((g_buildMapDat[i2 + i * 20].flags & 512) == 512)
                    g_buildMapDat[i2 + i * 20].kind = 40;
            }
        }
    }
}
