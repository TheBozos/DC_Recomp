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
    DC_FUNCTION(0x1c4940, "DrawWater__11CDungeonMapFPfi", void, CDungeonMap_DrawWater, (Pointer<DngMap> self, int player, int silent))
    {
        Frame<0xf0> frame;
        World &w = world();
        int n = 0;
        Float f2 = 320.0f;
        Float f3 = 300.0f;
        int n2 = 0;
        if (!w.dunWaterStarted)
        {
            w.dunWaterTimer = 0;
            w.dunWaterStarted = 1;
        }
        int dunWaterTimer = w.dunWaterTimer;
        if (dunWaterTimer >= 30)
        {
            w.dunWaterTimer = 0;
            n2 = 1;
        }
        else
            w.dunWaterTimer = dunWaterTimer + 1;
        uint32_t n3 = 0;
        int n4 = 0;
        for (int i = 0; turn(i < 16); i++)
        {
            for (int i2 = 0; turn(i2 < 16); i2++)
            {
                int part = self->cells[i2 + i * 20].part;
                if (part != -1 && self->parts[part].waterSet)
                {
                    *Pointer<uint32_t>(frame + 0xc0) = (160.0f * Float(i2)).bits;
                    *Pointer<uint32_t>(frame + 0xc4) = self->parts[part].waterCorners[0].y.bits;
                    *Pointer<uint32_t>(frame + 0xc8) = (160.0f * Float(i)).bits;
                    Float distVector2 = DistVector2(player, frame + 0xc0);
                    if (distVector2 < f2)
                    {
                        n = int(AddressOf(self, parts[part].waterSet).address);
                        f2 = distVector2;
                        *Pointer<uint32_t>(frame + 0xd0) = *Pointer<uint32_t>(frame + 0xc0);
                        *Pointer<uint32_t>(frame + 0xd4) = *Pointer<uint32_t>(frame + 0xc4);
                        *Pointer<uint32_t>(frame + 0xd8) = *Pointer<uint32_t>(frame + 0xc8);
                        n3 = i2;
                        n4 = i;
                    }
                    if (f3 >= distVector2)
                        f3 = distVector2;
                }
            }
        }
        if (n)
        {
            CWater_SetVertex(AddressOf(self, gap080[16]), n + 16, n + 32, n + 48, n + 64);
            CFrame_SetPosition(AddressOf(self, gap080[192]), frame + 0xd0);
            CWater_SetColor(AddressOf(self, gap080[16]), *Pointer<uint8_t>(n + 80), *Pointer<uint8_t>(n + 84), *Pointer<uint8_t>(n + 88), 128);
            if (n2)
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
            if (f3 >= 300.0f)
            {
                SndSetSeVol(52, 0, 0);
                return;
            }
            SndGetVolPan(frame + 0xe8, frame + 0xec, frame + 0xd0, 50.0f, 300.0f);
            if (silent)
                *Pointer<uint32_t>(frame + 0xe8) = 0;
            SndSetSeVolf(52, asFloat(*Pointer<uint32_t>(frame + 0xe8)), 0);
            SndSetSePanf(52, asFloat(*Pointer<uint32_t>(frame + 0xec)), 0);
            return;
        }
        if (*Pointer<uint32_t>(n + 92))
        {
            int nearWaterModel = self->nearWaterModel;
            if (nearWaterModel)
            {
                CFrame_SetPosition2(nearWaterModel, 160.0f * Float(int(n3)), 0.0f, 160.0f * Float(n4));
                MGDraw(self->nearWaterModel);
            }
        }
        if (f3 >= 300.0f)
        {
            SndSetSeVol(61, 0, 0);
            return;
        }
        SndGetVolPan(frame + 0xe0, frame + 0xe4, frame + 0xd0, 50.0f, 300.0f);
        if (silent)
            *Pointer<uint32_t>(frame + 0xe0) = 0;
        SndSetSeVolf(61, asFloat(*Pointer<uint32_t>(frame + 0xe0)), 0);
        SndSetSePanf(61, asFloat(*Pointer<uint32_t>(frame + 0xe4)), 0);
    }

    // CDungeonMap::DrawFire(CFrameVu1 *, CCameraFollow *): it calls sceVu0CopyVector, CCamera::GetPos,
    // sceVu0ScaleVectorXYZ, CTextureManager::GetTexture, CFireOmni::SetTexture, CFireOmni::FireCreate, fptosi, sinf and
    // others.
    DC_FUNCTION(0x1c40c0, "DrawFire__11CDungeonMapFP9CFrameVu1P13CCameraFollow", void, CDungeonMap_DrawFire, (Pointer<DngMap> self, int a1, int a2))
    {
        Frame<0x140> frame;
        Pointer<DungeonDrawFireFrame> dungeonDrawFireFrame(frame + 0x0);
        Pointer<FVector> vector(frame + 0xd0);
        Pointer<FVector> vector2(frame + 0x100);
        Pointer<FVector> vector3(frame + 0x120);
        sceVu0CopyVector(frame + 0xe0, a1 + 544);
        CCamera_GetPos(a2, vector2);
        CCamera_GetPos(a2, frame + 0xf0);
        sceVu0ScaleVectorXYZ(frame + 0xf0, frame + 0xf0, 0.1f);
        int texture2 = CTextureManager_GetTexture2(TexManager, 0x29be48 /* "lightling" */, -1);
        CFireOmni_SetTexture(AddressOf(self, gap048[8]), texture2, CTextureManager_GetTexture2(TexManager, 0x29be58 /* "blender" */, -1));
        CFireOmni_FireCreate(AddressOf(self, gap048[8]));
        sceVu0CopyVector(vector3.address, a1 + 544);
        vector3->x /= 10.0f;
        vector3->y /= 10.0f;
        vector3->z /= 10.0f;
        uint32_t fptosi2 = fptosi(vector2->x / 160.0f);
        int fptosi3 = fptosi(vector2->z / 160.0f);
        Float f2 = 16000.0f;
        Float z;
        Float x4;
        for (int i = fptosi3 - 5; turn(i < fptosi3 + 5); i++)
        {
            for (int i2 = fptosi2 - 5; turn(i2 < int(fptosi2 + 5)); i2++)
            {
                if (i >= 0 && i < 20 && i2 >= 0 && i2 < 20 && self->cells[i2 + i * 20].part != -1 && self->cells[i2 + i * 20].word08 <= 160.0f * (3.0f + self->viewLevel))
                {
                    int i3 = 0;
                    for (;;)
                    {
                        int part = self->cells[i2 + i * 20].part;
                        if (i3 >= self->parts[part].pointCount)
                            break;
                        loopTurned();
                        vector->x = self->parts[part].points[i3].x;
                        vector->y = self->parts[part].points[i3].y;
                        vector->z = self->parts[part].points[i3].z;
                        vector->w = 1.0f;
                        uint32_t n = self->parts[part].pointKinds[i3];
                        int word04 = self->cells[i2 + i * 20].word04;
                        int n2 = 4 - word04;
                        int n3 = n2 * 15;
                        Float f3 = 3.1415927f * Float(n3 * 6) / 180.0f;
                        if (word04)
                        {
                            Float sinf2 = sinf(f3);
                            Float f4 = -vector->z * sinf2;
                            Float cosf2 = cosf(f3);
                            Float f5 = f4 - vector->x * cosf2;
                            Float sinf3 = sinf(f3);
                            Float f6 = -vector->x * sinf3;
                            Float cosf3 = cosf(f3);
                            z = f6 + vector->z * cosf3;
                            x4 = f5 * -1.0f;
                        }
                        else
                        {
                            x4 = vector->x;
                            z = vector->z;
                        }
                        vector->x = x4 + 16.0f * Float(i2);
                        Float f4 = z + 16.0f * Float(i);
                        vector->z = f4;
                        Float y4 = vector->y;
                        self->fireX = 10.0f * vector->x;
                        self->fireY = 10.0f * y4;
                        self->fireZ = 10.0f * f4;
                        self->fireW = 1.0f;
                        CFireOmni_DrawFire(AddressOf(self, gap048[8]), 1, 1, a2, frame + 0xe0, 1.0f, n, 15.0f);
                        Float distVector2 = DistVector2(frame + 0xf0, vector);
                        if (f2 >= distVector2)
                        {
                            f2 = distVector2;
                            sceVu0CopyVector(frame + 0x110, vector.address);
                            sceVu0ScaleVectorXYZ(frame + 0x110, frame + 0x110, 10.0f);
                        }
                        i3++;
                    }
                }
            }
        }
        if (f2 <= 30.0f)
        {
            SndGetVolPan(frame + 0x138, frame + 0x13c, frame + 0x110, 10.0f, 500.0f);
            SndSetSeVolf(53, dungeonDrawFireFrame->soundVolume, 0);
            SndSetSePanf(53, dungeonDrawFireFrame->soundPan, 0);
        }
        else
            SndSetSeVol(53, 0, 0);
    }

    // CDungeonMap::DrawRaster(CFrameVu1 *): it calls sceVu0CopyVector, fptosi, sinf, cosf, CFireOmni::DrawRaster.
    DC_FUNCTION(0x1c4610, "DrawRaster__11CDungeonMapFP9CFrameVu1", void, CDungeonMap_DrawRaster, (Pointer<DngMap> self, int a1))
    {
        Frame<0xc0> frame;
        Pointer<FVector> vector(frame + 0xb0);
        sceVu0CopyVector(vector.address, a1 + 544);
        int fptosi2 = fptosi(vector->x / 160.0f);
        int fptosi3 = fptosi(vector->z / 160.0f);
        Float f2;
        for (int i = fptosi3 - 4; turn(i < fptosi3 + 4); i++)
        {
            for (int i2 = fptosi2 - 4; turn(i2 < fptosi2 + 4); i2++)
            {
                if (i >= 0 && i < 20 && i2 >= 0 && i2 < 20 && self->cells[i2 + i * 20].part != -1 && self->cells[i2 + i * 20].word08 <= 240.0f && self->cells[i2 + i * 20].word0C == 1)
                {
                    int i3 = 0;
                    for (;;)
                    {
                        int part = self->cells[i2 + i * 20].part;
                        if (i3 >= self->parts[part].pointCount)
                            break;
                        loopTurned();
                        Float f3 = self->parts[part].points[i3].x;
                        Float f4 = self->parts[part].points[i3].y;
                        Float f5 = self->parts[part].points[i3].z;
                        int word04 = self->cells[i2 + i * 20].word04;
                        int n = 4 - word04;
                        int n2 = n * 15;
                        Float f6 = 3.1415927f * Float(n2 * 6) / 180.0f;
                        if (word04)
                        {
                            Float f7 = -f5 * sinf(f6);
                            Float f8 = f7 - f3 * cosf(f6);
                            Float f9 = -f3 * sinf(f6);
                            f5 = f9 + f5 * cosf(f6);
                            f2 = f8 * -1.0f;
                        }
                        else
                            f2 = f3;
                        self->fireX = 10.0f * (f2 + 16.0f * Float(i2));
                        self->fireY = 10.0f * f4;
                        self->fireZ = 10.0f * (f5 + 16.0f * Float(i));
                        self->fireW = 1.0f;
                        CFireOmni_DrawRaster(AddressOf(self, gap048[8]));
                        i3++;
                    }
                }
            }
        }
    }

    // CDungeonMap::DrawItemBox(float *): it calls DistVector, CFrame::SetPosition, sceVu0CopyVector,
    // CFrame::SetRotation, MGDraw.
    DC_FUNCTION(0x1c4de0, "DrawItemBox__11CDungeonMapFPf", void, CDungeonMap_DrawItemBox, (Pointer<DngMap> self, int a1))
    {
        Frame<0x70> frame;
        Pointer<FVector> vector(frame + 0x60);
        if (!self->treasureBoxTop0)
            return;
        if (!self->treasureBoxModel0)
            return;
        if (!self->treasureBoxModel1)
            return;
        if (!self->treasureBoxTop1)
            return;
        for (int i = 0; turn(i < 24); i++)
        {
            if (self->treasureBoxes[i].used)
            {
                int n = int(AddressOf(self, treasureBoxes[i].posX).address);
                Float distVector2 = DistVector2(n, a1);
                if (distVector2 <= 160.0f * self->viewLevel)
                {
                    int type = self->treasureBoxes[i].type;
                    if (type != 1)
                    {
                        if (!type)
                        {
                            CFrame_SetPosition(self->treasureBoxModel0, n);
                            sceVu0CopyVector(vector.address, self->treasureBoxModel0 + 544);
                            vector->y += 8.0f;
                            vector->z -= 5.0f;
                            CFrame_SetPosition(self->treasureBoxTop0, vector);
                            CFrame_SetRotation(self->treasureBoxTop0, 3.1415927f * self->treasureBoxes[i].angle / 180.0f, 0.0f, 0.0f);
                            MGDraw(self->treasureBoxModel0);
                            MGDraw(self->treasureBoxTop0);
                        }
                    }
                    else
                    {
                        CFrame_SetPosition(self->treasureBoxModel1, n);
                        sceVu0CopyVector(vector.address, self->treasureBoxModel1 + 544);
                        vector->y += 3.0f;
                        vector->z -= 3.0f;
                        CFrame_SetPosition(self->treasureBoxTop1, vector);
                        CFrame_SetRotation(self->treasureBoxTop1, 3.1415927f * self->treasureBoxes[i].angle / 180.0f, 0.0f, 0.0f);
                        MGDraw(self->treasureBoxModel1);
                        MGDraw(self->treasureBoxTop1);
                    }
                }
            }
        }
    }

    // CDungeonMap::DrawAtraBoll(float *): it calls DistVector, sceVu0CopyVector, sinf, CFrame::SetPosition, MGDraw.
    DC_FUNCTION(0x1c5100, "DrawAtraBoll__11CDungeonMapFPf", void, CDungeonMap_DrawAtraBoll, (Pointer<DngMap> self, int a1))
    {
        Frame<0x70> frame;
        Pointer<FVector> vector(frame + 0x60);
        if (!self->atlaBallModel)
            return;
        for (int i = 0; turn(i < self->atlaBallCount); i++)
        {
            if (self->atlaBalls[i].active)
            {
                int n = int(AddressOf(self, atlaBalls[i]).address);
                Float distVector2 = DistVector2(n, a1);
                if (distVector2 <= 160.0f * self->viewLevel)
                {
                    sceVu0CopyVector(vector.address, n);
                    Float sinf2 = sinf(self->atlaBalls[i].bob);
                    vector->y += sinf2;
                    CFrame_SetPosition(self->atlaBallModel, vector);
                    MGDraw(self->atlaBallModel);
                    Float bob = self->atlaBalls[i].bob;
                    if (bob <= 360.0f)
                        self->atlaBalls[i].bob = bob + 0.1f;
                    else
                        self->atlaBalls[i].bob = 0.0f;
                }
            }
        }
    }

    // CDungeonMap::CreateCollision(CCPoly *, CBoxVu0, int): it calls sceVu0CopyVector, DistVector, CFrame::SetPosition,
    // CFrame::PickUpNearPoly.
    DC_FUNCTION(0x1c5270, "CreateCollision__11CDungeonMapFP6CCPoly7CBoxVu0i", int, CDungeonMap_CreateCollision, (Pointer<DngMap> self, int a1, int a2, int a3))
    {
        Frame<0xa0> frame;
        int i = a3;
        Quad quad = *Pointer<Quad>(a2 + 16);
        *Pointer<Quad>(frame + 0x70) = *Pointer<Quad>(a2);
        *Pointer<Quad>(frame + 0x70 + 16) = quad;
        int rootFrame = charaMain().rootFrame.address;
        sceVu0CopyVector(frame + 0x90, rootFrame + 544);
        int atlaBallCollision = self->atlaBallCollision;
        if (!atlaBallCollision)
            return rootFrame;
        for (int i2 = 0; turn(i2 < self->atlaBallCount); i2++)
        {
            if (self->atlaBalls[i2].active)
            {
                int n = int(AddressOf(self, atlaBalls[i2]).address);
                if (DistVector2(n, frame + 0x90) <= 400.0f)
                {
                    CFrame_SetPosition(atlaBallCollision, n);
                    i += CFrame_PickUpNearPoly(atlaBallCollision, a1 + i * 80, frame + 0x70);
                }
            }
        }
        return i;
    }

    // buildRoom(int, int, int, int, int): a leaf (no calls).
    DC_FUNCTION(0x1c53c0, "buildRoom__Fiiiii", int, buildRoom, (int a0, int a1, int a2, int a3, int a4))
    {
        int n = 1;
        for (int i = -1; turn(i < a3 + 2); i++)
        {
            for (int i2 = -1; turn(i2 < a2 + 2); i2++)
            {
                int n2 = i2 + a0;
                if (n2 >= 0 && n2 < 20)
                {
                    int n3 = i + a1;
                    if (n3 >= 0 && n3 < 20 && g_buildMapDat[i2 + (a0 + n3 * 20)].kind != 0xffffffff)
                        n = 0;
                }
            }
        }
        if (!n)
            return n;
        for (int i = 0; turn(i < a3); i++)
        {
            for (int i2 = 0; turn(i2 < a2); i2++)
            {
                int n2 = (i2 + (a0 + (a1 + i) * 20)) * 76;
                Pointer<BuildMapCell>(n2 + g_buildMapDat.address)->kind = 17;
                Element(BuildMapCell, rooms, uint32_t(a4 * 4 + (n2 + 0x1d56da8))) = 1;
                Member(BuildMapCell, flags, uint32_t(n2 + 0x1d56de8)) |= 1;
            }
        }
        return 1;
    }

    // mapPartsFilter(): it calls rand.
    DC_FUNCTION(0x1c5550, "mapPartsFilter__Fv", void, mapPartsFilter, ())
    {
        int n;
        int n2;
        int n3;
        int n4;
        for (int i = 0; turn(i < 20); i++)
        {
            for (int i2 = 0; turn(i2 < 20); i2++)
            {
                int n5 = (i2 + i * 20) * 76;
                if ((Member(BuildMapCell, flags, uint32_t(n5 + 0x1d56de8)) & 2) == 2)
                {
                    int n6 = 15;
                    int n7 = (i2 + (i - 1) * 20) * 76;
                    int flags = Member(BuildMapCell, flags, uint32_t(n7 + 0x1d56de8));
                    int n8 = (i2 + (i + 1) * 20) * 76;
                    int flags2 = Member(BuildMapCell, flags, uint32_t(n8 + 0x1d56de8));
                    int flags3 = Member(BuildMapCell, flags, uint32_t(n5 + 0x1d56e34));
                    int flags4 = Member(BuildMapCell, flags, uint32_t(n5 + 0x1d56d9c));
                    int n9 = 1;
                    if ((flags & 5) == 1)
                        n9 = 0;
                    if (flags & 384 && Member(BuildMapCell, word04, uint32_t(n7 + 0x1d56da4)))
                        n9 = 0;
                    int n10 = 1;
                    if ((flags2 & 5) == 1)
                        n10 = 0;
                    if (flags2 & 384 && Member(BuildMapCell, word04, uint32_t(n8 + 0x1d56da4)) != 2)
                        n10 = 0;
                    int n11 = 1;
                    if ((flags3 & 5) == 1)
                        n11 = 0;
                    if (flags3 & 384 && Member(BuildMapCell, word04, uint32_t(n5 + 0x1d56df0)) != 1)
                        n11 = 0;
                    int n12 = 1;
                    if ((flags4 & 5) == 1)
                        n12 = 0;
                    if (flags4 & 384 && *Pointer<uint32_t>(n5 + 0x1d56d58) != 3)
                        n12 = 0;
                    for (int i3 = 0; turn(i3 < 16); i3++)
                    {
                        if (Element(BuildMapCell, rooms, uint32_t(i3 * 4 + (n5 + 0x1d56da8))) == 1)
                        {
                            if (Element(BuildMapCell, rooms, uint32_t(i3 * 4 + (n7 + 0x1d56da8))) == 1 && n9)
                                n6 = n6 & -2;
                            if (Element(BuildMapCell, rooms, uint32_t(i3 * 4 + (n8 + 0x1d56da8))) == 1 && n10)
                                n6 = n6 & -9;
                            if (*Pointer<uint32_t>(i3 * 4 + (n5 + 0x1d56df4)) == 1 && n11)
                                n6 = n6 & -3;
                            if (*Pointer<uint32_t>(i3 * 4 + (n5 + 0x1d56d5c)) == 1 && n12)
                                n6 = n6 & -5;
                        }
                    }
                    for (int i3 = 0; turn(i3 < 15); i3++)
                    {
                        if (n6 == chainTableRoad[i3].from)
                        {
                            Pointer<BuildMapCell>(n5 + g_buildMapDat.address)->kind = chainTableRoad[i3].kind;
                            Member(BuildMapCell, word04, uint32_t(n5 + 0x1d56da4)) = chainTableRoad[i3].word04;
                        }
                    }
                }
                if ((Member(BuildMapCell, flags, uint32_t(n5 + 0x1d56de8)) & 1) == 1)
                {
                    int n6 = 15;
                    if (i)
                        n = g_buildMapDat[i2 + (i - 1) * 20].flags & 1;
                    else
                        n = 0;
                    if (i != 19)
                        n2 = g_buildMapDat[i2 + (i + 1) * 20].flags & 1;
                    else
                        n2 = 0;
                    if (i2 != 19)
                        n3 = Member(BuildMapCell, flags, uint32_t(n5 + 0x1d56e34)) & 1;
                    else
                        n3 = 0;
                    if (i2)
                        n4 = Member(BuildMapCell, flags, uint32_t(n5 + 0x1d56d9c)) & 1;
                    else
                        n4 = 0;
                    if (n == 1)
                        n6 = 14;
                    if (n2 == 1)
                        n6 = n6 & -9;
                    if (n3 == 1)
                        n6 = n6 & -3;
                    if (n4 == 1)
                        n6 = n6 & -5;
                    for (int i3 = 0; turn(i3 < 8); i3++)
                    {
                        if (n6 == chainTableRoom[i3].from)
                        {
                            Pointer<BuildMapCell>(n5 + g_buildMapDat.address)->kind = chainTableRoom[i3].kind;
                            Member(BuildMapCell, word04, uint32_t(n5 + 0x1d56da4)) = chainTableRoom[i3].word04;
                        }
                    }
                }
                if ((Member(BuildMapCell, flags, uint32_t(n5 + 0x1d56de8)) & 1028) == 4)
                {
                    int n6 = 0;
                    if ((g_buildMapDat[i2 + (i - 1) * 20].flags & 1) == 1)
                        n6 = 1;
                    if ((g_buildMapDat[i2 + (i + 1) * 20].flags & 1) == 1)
                        n6 = n6 | 8;
                    if ((Member(BuildMapCell, flags, uint32_t(n5 + 0x1d56e34)) & 1) == 1)
                        n6 = n6 | 2;
                    if ((Member(BuildMapCell, flags, uint32_t(n5 + 0x1d56d9c)) & 1) == 1)
                        n6 = n6 | 4;
                    for (int i3 = 0; turn(i3 < 4); i3++)
                    {
                        if (n6 == chainTableDoor[i3].from)
                            Pointer<BuildMapCell>(n5 + g_buildMapDat.address)->kind = chainTableDoor[i3].kind;
                    }
                }
                if ((Member(BuildMapCell, flags, uint32_t(n5 + 0x1d56de8)) & 8) == 8)
                {
                    Pointer<BuildMapCell>(n5 + g_buildMapDat.address)->kind = 32;
                    Member(BuildMapCell, word04, uint32_t(n5 + 0x1d56da4)) = 0;
                }
                if ((Member(BuildMapCell, flags, uint32_t(n5 + 0x1d56de8)) & 64) == 64)
                {
                    if (100.0f * Float(rand()) / 2.1474836e+09f <= 50.0f)
                        Pointer<BuildMapCell>(n5 + g_buildMapDat.address)->kind = 45;
                    else
                        Pointer<BuildMapCell>(n5 + g_buildMapDat.address)->kind = 46;
                    Member(BuildMapCell, word04, uint32_t(n5 + 0x1d56da4)) = 0;
                }
                if ((Member(BuildMapCell, flags, uint32_t(n5 + 0x1d56de8)) & 16) == 16)
                {
                    int n6 = 0;
                    int flags = 0;
                    int flags2 = 0;
                    int flags3 = 0;
                    int flags4 = 0;
                    if (i)
                        flags4 = g_buildMapDat[i2 + (i - 1) * 20].flags;
                    if (i != 19)
                        flags3 = g_buildMapDat[i2 + (i + 1) * 20].flags;
                    if (i2 != 19)
                        flags2 = Member(BuildMapCell, flags, uint32_t(n5 + 0x1d56e34));
                    if (i2)
                        flags = Member(BuildMapCell, flags, uint32_t(n5 + 0x1d56d9c));
                    if ((flags4 & 16) == 16)
                        n6 = 1;
                    if ((flags3 & 16) == 16)
                        n6 = n6 | 8;
                    if ((flags2 & 16) == 16)
                        n6 = n6 | 2;
                    if ((flags & 16) == 16)
                        n6 = n6 | 4;
                    if ((flags4 & 1) == 1)
                        n6 = n6 | 16;
                    if ((flags3 & 1) == 1)
                        n6 = n6 | 128;
                    if ((flags2 & 1) == 1)
                        n6 = n6 | 32;
                    if ((flags & 1) == 1)
                        n6 = n6 | 64;
                    for (int i3 = 0; turn(i3 < 6); i3++)
                    {
                        if (n6 == chainTableDivid[i3].from)
                            Pointer<BuildMapCell>(n5 + g_buildMapDat.address)->kind = chainTableDivid[i3].kind;
                    }
                }
                if ((Member(BuildMapCell, flags, uint32_t(n5 + 0x1d56de8)) & 32) == 32)
                {
                    int n6 = 0;
                    int flags = 0;
                    int flags2 = 0;
                    int flags3 = 0;
                    int flags4 = 0;
                    if (i)
                        flags4 = g_buildMapDat[i2 + (i - 1) * 20].flags;
                    if (i != 19)
                        flags3 = g_buildMapDat[i2 + (i + 1) * 20].flags;
                    if (i2 != 19)
                        flags2 = Member(BuildMapCell, flags, uint32_t(n5 + 0x1d56e34));
                    if (i2)
                        flags = Member(BuildMapCell, flags, uint32_t(n5 + 0x1d56d9c));
                    if ((flags4 & 16) == 16)
                        n6 = 1;
                    if ((flags3 & 16) == 16)
                        n6 = n6 | 8;
                    if ((flags2 & 16) == 16)
                        n6 = n6 | 2;
                    if ((flags & 16) == 16)
                        n6 = n6 | 4;
                    for (int i3 = 0; turn(i3 < 2); i3++)
                    {
                        if (n6 == chainTableDividDoor[i3].from)
                            Pointer<BuildMapCell>(n5 + g_buildMapDat.address)->kind = chainTableDividDoor[i3].kind;
                    }
                }
                if ((Member(BuildMapCell, flags, uint32_t(n5 + 0x1d56de8)) & 128) == 128)
                    Pointer<BuildMapCell>(n5 + g_buildMapDat.address)->kind = 30;
                if ((Member(BuildMapCell, flags, uint32_t(n5 + 0x1d56de8)) & 256) == 256)
                    Pointer<BuildMapCell>(n5 + g_buildMapDat.address)->kind = 31;
                if ((Member(BuildMapCell, flags, uint32_t(n5 + 0x1d56de8)) & 512) == 512)
                    Pointer<BuildMapCell>(n5 + g_buildMapDat.address)->kind = 40;
            }
        }
    }
}
