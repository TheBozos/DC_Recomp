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
        Pointer<Float> value(frame + 0xe0);
        Pointer<Float> out(frame + 0xe4);
        Pointer<Float> value2(frame + 0xe8);
        Pointer<Float> out2(frame + 0xec);
        World &w = world();
        int n = 0;
        Float f = 320.0f;
        Float f2 = 300.0f;
        int flag = 0;
        if (!w.dunWaterStarted)
        {
            w.dunWaterTimer = 0;
            w.dunWaterStarted = 1;
        }
        int dunWaterTimer = w.dunWaterTimer;
        if (dunWaterTimer >= 30)
        {
            w.dunWaterTimer = 0;
            flag = 1;
        }
        else
            w.dunWaterTimer = dunWaterTimer + 1;
        uint32_t n2 = 0;
        int n3 = 0;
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
                    Float distVector = DistVector2(player, vector);
                    if (distVector < f)
                    {
                        n = int(AddressOf(self, parts[part].waterSet).address);
                        f = distVector;
                        position->x = vector->x;
                        position->y = vector->y;
                        position->z = vector->z;
                        n2 = i2;
                        n3 = i;
                    }
                    if (f2 >= distVector)
                        f2 = distVector;
                }
            }
        }
        if (n)
        {
            CWater_SetVertex(AddressOf(self, gap080[16]), n + 16, n + 32, n + 48, n + 64);
            CFrame_SetPosition(AddressOf(self, gap080[192]), position);
            CWater_SetColor(AddressOf(self, gap080[16]), *Pointer<uint8_t>(n + 80), *Pointer<uint8_t>(n + 84), *Pointer<uint8_t>(n + 88), 128);
            if (flag)
            {
                int dunNumber = w.dunNumber;
                if (!dunNumber && dunNumber == 6)
                    CWater_SetParam(AddressOf(self, gap080[16]), 0.12f, 0.018f, 1.0f, 11.0f);
                else
                    CWater_SetParam(AddressOf(self, gap080[16]), 0.12f, 0.018f, 0.0f, 11.0f);
                CWater_Shake(AddressOf(self, gap080[16]), 16, 4, 2.15f);
            }
            CWater_Hamon(AddressOf(self, gap080[16]));
            CWater_DrawVu1(AddressOf(self, gap080[16]), g_mgRenderInfo, 0, 0);
        }
        if (!n)
        {
            if (f2 >= 300.0f)
            {
                SndSetSeVol(52, 0, 0);
                return;
            }
            SndGetVolPan(value2, out2, position, 50.0f, 300.0f);
            if (silent)
                *value2 = 0.0f;
            SndSetSeVolf(52, *value2, 0);
            SndSetSePanf(52, *out2, 0);
            return;
        }
        if (*Pointer<uint32_t>(n + 92))
        {
            Pointer<CFrame> nearWaterModel = self->nearWaterModel;
            if (nearWaterModel)
            {
                CFrame_SetPosition2(nearWaterModel, 160.0f * Float(int(n2)), 0.0f, 160.0f * Float(n3));
                MGDraw(self->nearWaterModel);
            }
        }
        if (f2 >= 300.0f)
        {
            SndSetSeVol(61, 0, 0);
            return;
        }
        SndGetVolPan(value, out, position, 50.0f, 300.0f);
        if (silent)
            *value = 0.0f;
        SndSetSeVolf(61, *value, 0);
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
        Pointer<FVector> vector2(frame + 0xe0);
        Pointer<FVector> pos(frame + 0xf0);
        Pointer<FVector> pos2(frame + 0x100);
        Pointer<FVector> vector3(frame + 0x110);
        Pointer<FVector> vector4(frame + 0x120);
        sceVu0CopyVector(vector2, AddressOf(frameVu1, frame.posX));
        CCamera_GetPos(cameraFollow, pos2);
        CCamera_GetPos(cameraFollow, pos);
        sceVu0ScaleVectorXYZ(pos, pos, 0.1f);
        Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, 0x29be48 /* "lightling" */, -1);
        CFireOmni_SetTexture(AddressOf(self, gap048[8]), texture, CTextureManager_GetTexture2(TexManager, 0x29be58 /* "blender" */, -1));
        CFireOmni_FireCreate(AddressOf(self, gap048[8]));
        sceVu0CopyVector(vector4, AddressOf(frameVu1, frame.posX));
        vector4->x /= 10.0f;
        vector4->y /= 10.0f;
        vector4->z /= 10.0f;
        uint32_t x = fptosi(pos2->x / 160.0f);
        int z = fptosi(pos2->z / 160.0f);
        Float f = 16000.0f;
        Float z2;
        Float x2;
        for (int i = z - 5; turn(i < z + 5); i++)
        {
            for (int i2 = x - 5; turn(i2 < int(x + 5)); i2++)
            {
                if (i >= 0 && i < 20 && i2 >= 0 && i2 < 20 && self->cells[i2 + i * 20].part != -1 && self->cells[i2 + i * 20].word08 <= 160.0f * (3.0f + self->viewLevel))
                {
                    int point2 = 0;
                    for (;;)
                    {
                        int part = self->cells[i2 + i * 20].part;
                        if (point2 >= self->parts[part].pointCount)
                            break;
                        loopTurned();
                        *vector = {self->parts[part].points[point2].x, self->parts[part].points[point2].y, self->parts[part].points[point2].z, 1.0f};
                        uint32_t pointKind = self->parts[part].pointKinds[point2];
                        int word04 = self->cells[i2 + i * 20].word04;
                        int n = 4 - word04;
                        int n2 = n * 15;
                        Float f2 = 3.1415927f * Float(n2 * 6) / 180.0f;
                        if (word04)
                        {
                            Float sinf2 = sinf(f2);
                            Float z3 = -vector->z * sinf2;
                            Float cosf2 = cosf(f2);
                            Float x3 = z3 - vector->x * cosf2;
                            Float sinf3 = sinf(f2);
                            Float x4 = -vector->x * sinf3;
                            Float cosf3 = cosf(f2);
                            z2 = x4 + vector->z * cosf3;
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
                        self->fireX = 10.0f * vector->x;
                        self->fireY = 10.0f * y;
                        self->fireZ = 10.0f * z3;
                        self->fireW = 1.0f;
                        CFireOmni_DrawFire(AddressOf(self, gap048[8]), 1, 1, cameraFollow, vector2, 1.0f, pointKind, 15.0f);
                        Float distVector = DistVector2(pos, vector);
                        if (f >= distVector)
                        {
                            f = distVector;
                            sceVu0CopyVector(vector3, vector);
                            sceVu0ScaleVectorXYZ(vector3, vector3, 10.0f);
                        }
                        point2++;
                    }
                }
            }
        }
        if (f <= 30.0f)
        {
            SndGetVolPan(AddressOf(dungeonDrawFireFrame, soundVolume), AddressOf(dungeonDrawFireFrame, soundPan), vector3, 10.0f, 500.0f);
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
        Pointer<FVector> vector(frame + 0xb0);
        sceVu0CopyVector(vector, AddressOf(frameVu1, frame.posX));
        int x = fptosi(vector->x / 160.0f);
        int z = fptosi(vector->z / 160.0f);
        Float f;
        for (int i = z - 4; turn(i < z + 4); i++)
        {
            for (int i2 = x - 4; turn(i2 < x + 4); i2++)
            {
                if (i >= 0 && i < 20 && i2 >= 0 && i2 < 20 && self->cells[i2 + i * 20].part != -1 && self->cells[i2 + i * 20].word08 <= 240.0f && self->cells[i2 + i * 20].word0C == 1)
                {
                    int point2 = 0;
                    for (;;)
                    {
                        int part = self->cells[i2 + i * 20].part;
                        if (point2 >= self->parts[part].pointCount)
                            break;
                        loopTurned();
                        Float x2 = self->parts[part].points[point2].x;
                        Float y = self->parts[part].points[point2].y;
                        Float z2 = self->parts[part].points[point2].z;
                        int word04 = self->cells[i2 + i * 20].word04;
                        int n = 4 - word04;
                        int n2 = n * 15;
                        Float f2 = 3.1415927f * Float(n2 * 6) / 180.0f;
                        if (word04)
                        {
                            Float sinf2 = -z2 * sinf(f2);
                            Float cosf2 = sinf2 - x2 * cosf(f2);
                            Float sinf3 = -x2 * sinf(f2);
                            z2 = sinf3 + z2 * cosf(f2);
                            f = cosf2 * -1.0f;
                        }
                        else
                            f = x2;
                        self->fireX = 10.0f * (f + 16.0f * Float(i2));
                        self->fireY = 10.0f * y;
                        self->fireZ = 10.0f * (z2 + 16.0f * Float(i));
                        self->fireW = 1.0f;
                        CFireOmni_DrawRaster(AddressOf(self, gap048[8]));
                        point2++;
                    }
                }
            }
        }
    }

    // CDungeonMap::DrawItemBox(float *): it calls DistVector, CFrame::SetPosition, sceVu0CopyVector,
    // CFrame::SetRotation, MGDraw.
    DC_FUNCTION(0x1c4de0, "DrawItemBox__11CDungeonMapFPf", void, CDungeonMap_DrawItemBox, (Pointer<DngMap> self, Pointer<Float> a1))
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
        for (int treasureBoxe = 0; turn(treasureBoxe < 24); treasureBoxe++)
        {
            if (self->treasureBoxes[treasureBoxe].used)
            {
                int n = int(AddressOf(self, treasureBoxes[treasureBoxe].posX).address);
                Float distVector = DistVector2(n, a1);
                if (distVector <= 160.0f * self->viewLevel)
                {
                    int type = self->treasureBoxes[treasureBoxe].type;
                    if (type != 1)
                    {
                        if (!type)
                        {
                            CFrame_SetPosition(self->treasureBoxModel0, n);
                            sceVu0CopyVector(position, self->treasureBoxModel0 + 544);
                            position->y += 8.0f;
                            position->z -= 5.0f;
                            CFrame_SetPosition(self->treasureBoxTop0, position);
                            CFrame_SetRotation(self->treasureBoxTop0, 3.1415927f * self->treasureBoxes[treasureBoxe].angle / 180.0f, 0.0f, 0.0f);
                            MGDraw(self->treasureBoxModel0);
                            MGDraw(self->treasureBoxTop0);
                        }
                    }
                    else
                    {
                        CFrame_SetPosition(self->treasureBoxModel1, n);
                        sceVu0CopyVector(position, self->treasureBoxModel1 + 544);
                        position->y += 3.0f;
                        position->z -= 3.0f;
                        CFrame_SetPosition(self->treasureBoxTop1, position);
                        CFrame_SetRotation(self->treasureBoxTop1, 3.1415927f * self->treasureBoxes[treasureBoxe].angle / 180.0f, 0.0f, 0.0f);
                        MGDraw(self->treasureBoxModel1);
                        MGDraw(self->treasureBoxTop1);
                    }
                }
            }
        }
    }

    // CDungeonMap::DrawAtraBoll(float *): it calls DistVector, sceVu0CopyVector, sinf, CFrame::SetPosition, MGDraw.
    DC_FUNCTION(0x1c5100, "DrawAtraBoll__11CDungeonMapFPf", void, CDungeonMap_DrawAtraBoll, (Pointer<DngMap> self, Pointer<Float> a1))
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
                Float distVector = DistVector2(dngAtlaBall, a1);
                if (distVector <= 160.0f * self->viewLevel)
                {
                    sceVu0CopyVector(position, dngAtlaBall);
                    Float sinf2 = sinf(self->atlaBalls[atlaBall].bob);
                    position->y += sinf2;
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
    DC_FUNCTION(0x1c5270, "CreateCollision__11CDungeonMapFP6CCPoly7CBoxVu0i", int, CDungeonMap_CreateCollision, (Pointer<DngMap> self, int n1_Alloc, int a2, int dunMoveCount))
    {
        Frame<0xa0> frame;
        Pointer<Quad> values(frame + 0x70);
        Pointer<FVector> vector(frame + 0x90);
        int i = dunMoveCount;
        Quad quad = *Pointer<Quad>(a2 + 16);
        values[0] = *Pointer<Quad>(a2);
        values[1] = quad;
        Pointer<CFrame> rootFrame = charaMain().rootFrame;
        sceVu0CopyVector(vector, AddressOf(rootFrame, posX));
        Pointer<CFrame> atlaBallCollision = self->atlaBallCollision;
        if (!atlaBallCollision)
            return rootFrame.address;
        for (int atlaBall = 0; turn(atlaBall < self->atlaBallCount); atlaBall++)
        {
            if (self->atlaBalls[atlaBall].active)
            {
                Pointer<DngAtlaBall> dngAtlaBall = AddressOf(self, atlaBalls[atlaBall]);
                if (DistVector2(dngAtlaBall, vector) <= 400.0f)
                {
                    CFrame_SetPosition(atlaBallCollision, dngAtlaBall);
                    i += CFrame_PickUpNearPoly(atlaBallCollision, n1_Alloc + i * 80, values);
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
                int n = i2 + x;
                if (n >= 0 && n < 20)
                {
                    int n2 = i + z;
                    if (n2 >= 0 && n2 < 20 && g_buildMapDat[i2 + (x + n2 * 20)].kind != 0xffffffff)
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
                int n = (i2 + (x + (z + i) * 20)) * 76;
                Pointer<BuildMapCell>(n + g_buildMapDat.address)->kind = 17;
                Element(BuildMapCell, rooms, uint32_t(randomMapCount * 4 + (n + AddressOf(g_buildMapDat, rooms[0]).address))) = 1;
                Member(BuildMapCell, flags, uint32_t(n + AddressOf(g_buildMapDat, flags).address)) |= 1;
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
                    int n = (i2 + (i - 1) * 20) * 76;
                    int flags5 = Member(BuildMapCell, flags, uint32_t(n + AddressOf(g_buildMapDat, flags).address));
                    int n2 = (i2 + (i + 1) * 20) * 76;
                    int flags6 = Member(BuildMapCell, flags, uint32_t(n2 + AddressOf(g_buildMapDat, flags).address));
                    int flags7 = g_buildMapDat[i2 + i * 20 + 1].flags;
                    int flags8 = g_buildMapDat[i2 + i * 20 - 1].flags;
                    int flag = 1;
                    if ((flags5 & 5) == 1)
                        flag = 0;
                    if (flags5 & 384 && Member(BuildMapCell, word04, uint32_t(n + AddressOf(g_buildMapDat, word04).address)))
                        flag = 0;
                    int flag2 = 1;
                    if ((flags6 & 5) == 1)
                        flag2 = 0;
                    if (flags6 & 384 && Member(BuildMapCell, word04, uint32_t(n2 + AddressOf(g_buildMapDat, word04).address)) != 2)
                        flag2 = 0;
                    int flag3 = 1;
                    if ((flags7 & 5) == 1)
                        flag3 = 0;
                    if (flags7 & 384 && g_buildMapDat[i2 + i * 20 + 1].word04 != 1)
                        flag3 = 0;
                    int flag4 = 1;
                    if ((flags8 & 5) == 1)
                        flag4 = 0;
                    if (flags8 & 384 && g_buildMapDat[i2 + i * 20 - 1].word04 != 3)
                        flag4 = 0;
                    for (int room = 0; turn(room < 16); room++)
                    {
                        if (g_buildMapDat[i2 + i * 20].rooms[room] == 1)
                        {
                            if (Element(BuildMapCell, rooms, uint32_t(room * 4 + (n + AddressOf(g_buildMapDat, rooms[0]).address))) == 1 && flag)
                                from = from & -2;
                            if (Element(BuildMapCell, rooms, uint32_t(room * 4 + (n2 + AddressOf(g_buildMapDat, rooms[0]).address))) == 1 && flag2)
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
                            g_buildMapDat[i2 + i * 20].word04 = chainTableRoad[i3].word04;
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
                            g_buildMapDat[i2 + i * 20].word04 = chainTableRoom[i3].word04;
                        }
                    }
                }
                if ((g_buildMapDat[i2 + i * 20].flags & 1028) == 4)
                {
                    int from = 0;
                    if ((g_buildMapDat[i2 + (i - 1) * 20].flags & 1) == 1)
                        from = 1;
                    if ((g_buildMapDat[i2 + (i + 1) * 20].flags & 1) == 1)
                        from = from | 8;
                    if ((g_buildMapDat[i2 + i * 20 + 1].flags & 1) == 1)
                        from = from | 2;
                    if ((g_buildMapDat[i2 + i * 20 - 1].flags & 1) == 1)
                        from = from | 4;
                    for (int i3 = 0; turn(i3 < 4); i3++)
                    {
                        if (from == chainTableDoor[i3].from)
                            g_buildMapDat[i2 + i * 20].kind = chainTableDoor[i3].kind;
                    }
                }
                if ((g_buildMapDat[i2 + i * 20].flags & 8) == 8)
                {
                    g_buildMapDat[i2 + i * 20].kind = 32;
                    g_buildMapDat[i2 + i * 20].word04 = 0;
                }
                if ((g_buildMapDat[i2 + i * 20].flags & 64) == 64)
                {
                    if (100.0f * Float(rand()) / 2.1474836e+09f <= 50.0f)
                        g_buildMapDat[i2 + i * 20].kind = 45;
                    else
                        g_buildMapDat[i2 + i * 20].kind = 46;
                    g_buildMapDat[i2 + i * 20].word04 = 0;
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
                        from = from | 8;
                    if ((flags6 & 16) == 16)
                        from = from | 2;
                    if ((flags5 & 16) == 16)
                        from = from | 4;
                    if ((flags8 & 1) == 1)
                        from = from | 16;
                    if ((flags7 & 1) == 1)
                        from = from | 128;
                    if ((flags6 & 1) == 1)
                        from = from | 32;
                    if ((flags5 & 1) == 1)
                        from = from | 64;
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
                        from = from | 8;
                    if ((flags6 & 16) == 16)
                        from = from | 2;
                    if ((flags5 & 16) == 16)
                        from = from | 4;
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
