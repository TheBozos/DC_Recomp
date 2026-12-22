// The dungeon map's water (CDungeonMap::DrawWater): of the floor's 16 x 16 cells, the one nearest the player that
// has water (its part's + 0x520) under 320 is drawn: CWater's vertices from the cell's part, its frame at the cell
// (160 apart), its colour, every 30 frames its parameters (speed and height, 11) and a shake, its ripples (Hamon)
// and its VU1 draw (CWater::DrawVu1 with no packet: the port draws the water natively, so the packet argument is a
// GS remnant left as the original passes it); a cell's own frame drawn at it when it has one; and the water's
// sound (SE 0x3D, or 0x34 with no water) by its distance (under 300, SndGetVolPan's volume and pan, silent when
// asked), else off. Its 30-frame counter (a function static with its started byte) left guest RAM for the native
// world (world.h: dunWaterTimer).
#include "dc/decomp/functions.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"
#include "dc/decomp/world.h"

#include "bozo/recomp.h"

#include <cstdint>
#include <initializer_list>

namespace dc::game
{
    using namespace decomp;

    namespace
    {
        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
    }

    // void CDungeonMap::DrawWater(float *player, int silent). s5 this; s7 player; s4 silent; s2 the nearest cell's
    // water; s6 the 30th frame; s1, s0 the row and column; s8 and sp + 0xBC the nearest's.
    DC_FUNCTION(0x1c4940, "DrawWater__11CDungeonMapFPfi", void, CDungeonMap_DrawWater, (Pointer<DngMap> self, int player, int silent))
    {
        Frame<0xf0> frame;
        World &w = world();
        int n = 0;
        Float f = 320.0f;
        Float f2 = 300.0f;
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
        int part;
        int n3;
        int n4;
        Float distVector2;
        uint32_t n5 = 0;
        int n6 = 0;
        for (int i = 0; turn(i < 16); i++)
        {
            for (int i2 = 0; turn(i2 < 16); i2++)
            {
                part = Pointer<DngCell>(((i2 + i * 20) << 4) + self.address + 40016)->part;
                if (part != -1)
                {
                    n3 = self.address + part * 464;
                    n4 = n3 + 1312;
                    if (Member(CDungeonParts, waterSet, uint32_t(n3 + 1312)))
                    {
                        *Pointer<uint32_t>(frame + 0xc0) = (160.0f * Float(i2)).bits;
                        *Pointer<uint32_t>(frame + 0xc4) = Member(CDungeonParts, waterCorners[0].y, uint32_t(n4 + 20));
                        *Pointer<uint32_t>(frame + 0xc8) = (160.0f * Float(i)).bits;
                        distVector2 = DistVector2(player, frame + 0xc0);
                        if (distVector2 < f)
                        {
                            n = n4;
                            f = distVector2;
                            *Pointer<uint32_t>(frame + 0xd0) = *Pointer<uint32_t>(frame + 0xc0);
                            *Pointer<uint32_t>(frame + 0xd4) = *Pointer<uint32_t>(frame + 0xc4);
                            *Pointer<uint32_t>(frame + 0xd8) = *Pointer<uint32_t>(frame + 0xc8);
                            n5 = i2;
                            n6 = i;
                        }
                        if (f2 >= distVector2)
                            f2 = distVector2;
                    }
                }
            }
        }
        if (n)
        {
            CWater_SetVertex(self.address + 144, n + 16, n + 32, n + 48, n + 64);
            CFrame_SetPosition(self.address + 320, frame + 0xd0);
            CWater_SetColor(self.address + 144, *Pointer<uint8_t>(n + 80), *Pointer<uint8_t>(n + 84), *Pointer<uint8_t>(n + 88), 128);
            if (n2)
            {
                int dunNumber = w.dunNumber;
                if (!dunNumber && dunNumber == 6)
                    CWater_SetParam(self.address + 144, asFloat(*Pointer<uint32_t>(0x2a1d10)), asFloat(*Pointer<uint32_t>(0x2a1d24)), 1.0f, 11.0f);
                else
                    CWater_SetParam(self.address + 144, asFloat(*Pointer<uint32_t>(0x2a1d10)), asFloat(*Pointer<uint32_t>(0x2a1d24)), 0.0f, 11.0f);
                CWater_Shake(self.address + 144, 16, 4, asFloat(*Pointer<uint32_t>(0x2a1dd8)));
            }
            CWater_Hamon(self.address + 144);
            CWater_DrawVu1(self.address + 144, 0x1c75520, 0, 0);
        }
        if (!n)
        {
            if (f2 >= 300.0f)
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
                CFrame_SetPosition2(nearWaterModel, 160.0f * Float(int(n5)), 0.0f, 160.0f * Float(n6));
                MGDraw(self->nearWaterModel);
            }
        }
        if (f2 >= 300.0f)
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
        sceVu0CopyVector(frame + 0xe0, a1 + 544);
        CCamera_GetPos(a2, frame + 0x100);
        CCamera_GetPos(a2, frame + 0xf0);
        int n = frame + 0xf0;
        sceVu0ScaleVectorXYZ(n, n, asFloat(*Pointer<uint32_t>(0x2a1870)));
        int texture2 = CTextureManager_GetTexture2(0x1c75870, 0x29be48, -1);
        CFireOmni_SetTexture(self.address + 80, texture2, CTextureManager_GetTexture2(0x1c75870, 0x29be58, -1));
        CFireOmni_FireCreate(self.address + 80);
        sceVu0CopyVector(frame + 0x120, a1 + 544);
        Pointer<FVector>(frame + 0x120)->x = (asFloat(Pointer<FVector>(frame + 0x120)->x) / 10.0f).bits;
        Member(FVector, y, frame + 0x124) = (asFloat(Member(FVector, y, frame + 0x124)) / 10.0f).bits;
        Member(FVector, z, frame + 0x128) = (asFloat(Member(FVector, z, frame + 0x128)) / 10.0f).bits;
        uint32_t fptosi2 = fptosi(asFloat(Pointer<FVector>(frame + 0x100)->x) / 160.0f);
        int fptosi3 = fptosi(asFloat(Member(FVector, z, frame + 0x108)) / 160.0f);
        Float f = 16000.0f;
        int n2;
        int n3;
        Pointer<DngCell> dngCell;
        int i3;
        int part;
        int n4;
        int n5;
        int n6;
        int n7;
        uint32_t n8;
        int word04;
        int n9;
        int n10;
        Float f2;
        Float sinf2;
        Float f3;
        Float cosf2;
        Float f4;
        Float sinf3;
        Float f5;
        Float cosf3;
        Float z;
        Float x;
        Float f6;
        Float y;
        Float distVector2;
        int n11;
        for (int i = fptosi3 - 5; turn(i < fptosi3 + 5); i++)
        {
            for (int i2 = fptosi2 - 5; turn(i2 < int(fptosi2 + 5)); i2++)
            {
                if (i >= 0 && i < 20 && i2 >= 0 && i2 < 20)
                {
                    n2 = (i2 + i * 20) << 4;
                    n3 = n2 + self.address;
                    dngCell = Pointer<DngCell>(n3 + 40016);
                    if (dngCell->part != 0xffffffff && asFloat(Member(DngCell, word08, uint32_t(n3 + 40024))) <= 160.0f * (3.0f + asFloat(self->viewLevel)))
                    {
                        i3 = 0;
                        for (;;)
                        {
                            part = dngCell->part;
                            n4 = self.address + part * 464;
                            n5 = n4 + 1168;
                            if (i3 >= int16_t(Member(CDungeonParts, pointCount, uint32_t(n4 + 1186))))
                                break;
                            loopTurned();
                            n6 = (i3 << 4) + n5;
                            Pointer<FVector>(frame + 0xd0)->x = *Pointer<uint32_t>(n6 + 32);
                            Member(FVector, y, frame + 0xd4) = *Pointer<uint32_t>(n6 + 36);
                            n7 = frame + 0xd8;
                            Member(FVector, z, uint32_t(n7)) = *Pointer<uint32_t>(n6 + 40);
                            Member(FVector, w, frame + 0xdc) = Float(1.0f).bits;
                            n8 = int8_t(*Pointer<uint8_t>(i3 + n5 + 128));
                            word04 = Member(DngCell, word04, uint32_t(n2 + self.address + 40020));
                            n9 = 4 - word04;
                            n10 = n9 * 15;
                            f2 = asFloat(*Pointer<uint32_t>(0x2a18a0)) * Float(n10 * 6) / 180.0f;
                            if (word04)
                            {
                                sinf2 = sinf(f2);
                                f3 = -asFloat(Member(FVector, z, uint32_t(n7))) * sinf2;
                                cosf2 = cosf(f2);
                                f4 = f3 - asFloat(Pointer<FVector>(frame + 0xd0)->x) * cosf2;
                                sinf3 = sinf(f2);
                                f5 = -asFloat(Pointer<FVector>(frame + 0xd0)->x) * sinf3;
                                cosf3 = cosf(f2);
                                z = f5 + asFloat(Member(FVector, z, uint32_t(n7))) * cosf3;
                                x = f4 * -1.0f;
                            }
                            else
                            {
                                x = asFloat(Pointer<FVector>(frame + 0xd0)->x);
                                z = asFloat(Member(FVector, z, uint32_t(n7)));
                            }
                            Pointer<FVector>(frame + 0xd0)->x = (x + 16.0f * Float(i2)).bits;
                            f6 = z + 16.0f * Float(i);
                            Member(FVector, z, uint32_t(n7)) = f6.bits;
                            y = asFloat(Member(FVector, y, frame + 0xd4));
                            self->fireX = (10.0f * asFloat(Pointer<FVector>(frame + 0xd0)->x)).bits;
                            self->fireY = (10.0f * y).bits;
                            self->fireZ = (10.0f * f6).bits;
                            self->fireW = 0x3f800000;
                            CFireOmni_DrawFire(self.address + 80, 1, 1, a2, frame + 0xe0, 1.0f, n8, 15.0f);
                            distVector2 = DistVector2(frame + 0xf0, frame + 0xd0);
                            if (f >= distVector2)
                            {
                                f = distVector2;
                                sceVu0CopyVector(frame + 0x110, frame + 0xd0);
                                n11 = frame + 0x110;
                                sceVu0ScaleVectorXYZ(n11, n11, 10.0f);
                            }
                            i3++;
                        }
                    }
                }
            }
        }
        if (f <= 30.0f)
        {
            SndGetVolPan(frame + 0x138, frame + 0x13c, frame + 0x110, 10.0f, 500.0f);
            SndSetSeVolf(53, asFloat(Member(DungeonDrawFireFrame, soundVolume, frame + 0x138)), 0);
            SndSetSePanf(53, asFloat(Member(DungeonDrawFireFrame, soundPan, frame + 0x13c)), 0);
        }
        else
            SndSetSeVol(53, 0, 0);
    }

    // CDungeonMap::DrawRaster(CFrameVu1 *): it calls sceVu0CopyVector, fptosi, sinf, cosf, CFireOmni::DrawRaster.
    DC_FUNCTION(0x1c4610, "DrawRaster__11CDungeonMapFP9CFrameVu1", void, CDungeonMap_DrawRaster, (Pointer<DngMap> self, int a1))
    {
        Frame<0xc0> frame;
        sceVu0CopyVector(frame + 0xb0, a1 + 544);
        int fptosi2 = fptosi(asFloat(Pointer<FVector>(frame + 0xb0)->x) / 160.0f);
        int fptosi3 = fptosi(asFloat(Member(FVector, z, frame + 0xb8)) / 160.0f);
        int i = fptosi3 - 4;
        int n;
        int n2;
        Pointer<DngCell> dngCell;
        int i3;
        int part;
        int n3;
        int n4;
        int n5;
        Float f;
        Float f2;
        Float f3;
        int word04;
        int n6;
        int n7;
        Float f4;
        Float f5;
        Float f6;
        Float f7;
        Float f8;
        for (;;)
        {
            if (i >= fptosi3 + 4)
                return;
            loopTurned();
            for (int i2 = fptosi2 - 4; turn(i2 < fptosi2 + 4); i2++)
            {
                if (i >= 0 && i < 20 && i2 >= 0 && i2 < 20)
                {
                    n = (i2 + i * 20) << 4;
                    n2 = n + self.address;
                    dngCell = Pointer<DngCell>(n2 + 40016);
                    if (dngCell->part != 0xffffffff && asFloat(Member(DngCell, word08, uint32_t(n2 + 40024))) <= 240.0f && Member(DngCell, word0C, uint32_t(n2 + 40028)) == 1)
                    {
                        i3 = 0;
                        for (;;)
                        {
                            part = dngCell->part;
                            n3 = self.address + part * 464;
                            n4 = n3 + 1168;
                            if (i3 >= int16_t(Member(CDungeonParts, pointCount, uint32_t(n3 + 1186))))
                                break;
                            loopTurned();
                            n5 = (i3 << 4) + n4;
                            f = asFloat(*Pointer<uint32_t>(n5 + 32));
                            f2 = asFloat(*Pointer<uint32_t>(n5 + 36));
                            f3 = asFloat(*Pointer<uint32_t>(n5 + 40));
                            word04 = Member(DngCell, word04, uint32_t(n + self.address + 40020));
                            n6 = 4 - word04;
                            n7 = n6 * 15;
                            f4 = asFloat(*Pointer<uint32_t>(0x2a18a0)) * Float(n7 * 6) / 180.0f;
                            if (word04)
                            {
                                f5 = -f3 * sinf(f4);
                                f6 = f5 - f * cosf(f4);
                                f7 = -f * sinf(f4);
                                f3 = f7 + f3 * cosf(f4);
                                f8 = f6 * -1.0f;
                            }
                            else
                                f8 = f;
                            self->fireX = (10.0f * (f8 + 16.0f * Float(i2))).bits;
                            self->fireY = (10.0f * f2).bits;
                            self->fireZ = (10.0f * (f3 + 16.0f * Float(i))).bits;
                            self->fireW = 0x3f800000;
                            CFireOmni_DrawRaster(self.address + 80);
                            i3++;
                        }
                    }
                }
            }
            i++;
        }
    }

    // CDungeonMap::DrawItemBox(float *): it calls DistVector, CFrame::SetPosition, sceVu0CopyVector,
    // CFrame::SetRotation, MGDraw.
    DC_FUNCTION(0x1c4de0, "DrawItemBox__11CDungeonMapFPf", void, CDungeonMap_DrawItemBox, (Pointer<DngMap> self, int a1))
    {
        Frame<0x70> frame;
        if (!self->treasureBoxTop0)
            return;
        if (!self->treasureBoxModel0)
            return;
        if (!self->treasureBoxModel1)
            return;
        if (!self->treasureBoxTop1)
            return;
        int i = 0;
        for (;;)
        {
            if (i >= 24)
                return;
            loopTurned();
            int n = i << 6;
            int n2 = n + self.address;
            if (Pointer<DngTreasureBox>(n2 + 46688)->used)
            {
                int n3 = n2 + 46704;
                Float distVector2 = DistVector2(n3, a1);
                if (distVector2 <= 160.0f * asFloat(self->viewLevel))
                {
                    int type = Member(DngTreasureBox, type, uint32_t(n + self.address + 46728));
                    if (type != 1)
                    {
                        if (!type)
                        {
                            CFrame_SetPosition(self->treasureBoxModel0, n3);
                            sceVu0CopyVector(frame + 0x60, self->treasureBoxModel0 + 544);
                            Member(FVector, y, frame + 0x64) = (asFloat(Member(FVector, y, frame + 0x64)) + 8.0f).bits;
                            Member(FVector, z, frame + 0x68) = (asFloat(Member(FVector, z, frame + 0x68)) - 5.0f).bits;
                            CFrame_SetPosition(self->treasureBoxTop0, frame + 0x60);
                            CFrame_SetRotation(self->treasureBoxTop0, asFloat(*Pointer<uint32_t>(0x2a18a0)) * asFloat(Member(DngTreasureBox, angle, uint32_t(n + self.address + 46732))) / 180.0f, 0.0f, 0.0f);
                            MGDraw(self->treasureBoxModel0);
                            MGDraw(self->treasureBoxTop0);
                        }
                    }
                    else
                    {
                        CFrame_SetPosition(self->treasureBoxModel1, n3);
                        sceVu0CopyVector(frame + 0x60, self->treasureBoxModel1 + 544);
                        Member(FVector, y, frame + 0x64) = (asFloat(Member(FVector, y, frame + 0x64)) + 3.0f).bits;
                        Member(FVector, z, frame + 0x68) = (asFloat(Member(FVector, z, frame + 0x68)) - 3.0f).bits;
                        CFrame_SetPosition(self->treasureBoxTop1, frame + 0x60);
                        CFrame_SetRotation(self->treasureBoxTop1, asFloat(*Pointer<uint32_t>(0x2a18a0)) * asFloat(Member(DngTreasureBox, angle, uint32_t(n + self.address + 46732))) / 180.0f, 0.0f, 0.0f);
                        MGDraw(self->treasureBoxModel1);
                        MGDraw(self->treasureBoxTop1);
                    }
                }
            }
            i++;
        }
    }

    // CDungeonMap::DrawAtraBoll(float *): it calls DistVector, sceVu0CopyVector, sinf, CFrame::SetPosition, MGDraw.
    DC_FUNCTION(0x1c5100, "DrawAtraBoll__11CDungeonMapFPf", void, CDungeonMap_DrawAtraBoll, (Pointer<DngMap> self, int a1))
    {
        Frame<0x70> frame;
        if (!self->atlaBallModel)
            return;
        int i = 0;
        for (;;)
        {
            if (i >= int(self->atlaBallCount))
                return;
            loopTurned();
            int n = i << 5;
            int n2 = n + self.address;
            if (Member(DngAtlaBall, active, uint32_t(n2 + 48276)))
            {
                int n3 = n2 + 48256;
                Float distVector2 = DistVector2(n3, a1);
                if (distVector2 <= 160.0f * asFloat(self->viewLevel))
                {
                    sceVu0CopyVector(frame + 0x60, n3);
                    int n4 = n + self.address + 48280;
                    Float sinf2 = sinf(asFloat(Member(DngAtlaBall, bob, uint32_t(n4))));
                    Member(FVector, y, frame + 0x64) = (asFloat(Member(FVector, y, frame + 0x64)) + sinf2).bits;
                    CFrame_SetPosition(self->atlaBallModel, frame + 0x60);
                    MGDraw(self->atlaBallModel);
                    Float bob = asFloat(Member(DngAtlaBall, bob, uint32_t(n4)));
                    if (bob <= 360.0f)
                        Member(DngAtlaBall, bob, uint32_t(n4)) = (bob + asFloat(*Pointer<uint32_t>(0x2a1870))).bits;
                    else
                        Member(DngAtlaBall, bob, uint32_t(n4)) = 0;
                }
            }
            i++;
        }
    }

    // CDungeonMap::CreateCollision(CCPoly *, CBoxVu0, int): it calls sceVu0CopyVector, DistVector, CFrame::SetPosition,
    // CFrame::PickUpNearPoly.
    DC_FUNCTION(0x1c5270, "CreateCollision__11CDungeonMapFP6CCPoly7CBoxVu0i", int, CDungeonMap_CreateCollision, (Pointer<DngMap> self, int a1, int a2, int a3))
    {
        Frame<0xa0> frame;
        int i = a3;
        int n = frame + 0x70;
        Quad quad = *Pointer<Quad>(a2 + 16);
        *Pointer<Quad>(n) = *Pointer<Quad>(a2);
        *Pointer<Quad>(n + 16) = quad;
        int rootFrame = charaMain().rootFrame;
        sceVu0CopyVector(frame + 0x90, rootFrame + 544);
        int atlaBallCollision = self->atlaBallCollision;
        if (!atlaBallCollision)
            return rootFrame;
        int i2 = 0;
        for (;;)
        {
            if (i2 >= int(self->atlaBallCount))
                return i;
            loopTurned();
            int n2 = (i2 << 5) + self.address;
            if (Member(DngAtlaBall, active, uint32_t(n2 + 48276)))
            {
                int n3 = n2 + 48256;
                if (DistVector2(n3, frame + 0x90) <= 400.0f)
                {
                    CFrame_SetPosition(atlaBallCollision, n3);
                    i += CFrame_PickUpNearPoly(atlaBallCollision, a1 + i * 80, frame + 0x70);
                }
            }
            i2++;
        }
    }

    // buildRoom(int, int, int, int, int): a leaf (no calls).
    DC_FUNCTION(0x1c53c0, "buildRoom__Fiiiii", int, buildRoom, (int a0, int a1, int a2, int a3, int a4))
    {
        int n = 1;
        int n2;
        int n3;
        int n4;
        for (int i = -1; turn(i < a3 + 2); i++)
        {
            for (int i2 = -1; turn(i2 < a2 + 2); i2++)
            {
                n2 = i2 + a0;
                if (n2 >= 0 && n2 < 20)
                {
                    n3 = i + a1;
                    if (n3 >= 0 && n3 < 20)
                    {
                        n4 = i2 + (a0 + n3 * 20);
                        if (Pointer<BuildMapCell>(n4 * 76 + 0x1d56da0)->kind != 0xffffffff)
                            n = 0;
                    }
                }
            }
        }
        if (!n)
            return n;
        int i3 = 0;
        int n5;
        int n6;
        int n7;
        int n8;
        for (;;)
        {
            if (i3 >= a3)
                return 1;
            loopTurned();
            for (int i4 = 0; turn(i4 < a2); i4++)
            {
                n5 = a1 + i3;
                n6 = i4 + (a0 + n5 * 20);
                n7 = n6 * 76;
                Pointer<BuildMapCell>(n7 + 0x1d56da0)->kind = 17;
                Element(BuildMapCell, rooms, uint32_t((a4 << 2) + (n7 + 0x1d56da8))) = 1;
                n8 = n7 + 0x1d56de8;
                Member(BuildMapCell, flags, uint32_t(n8)) |= 1;
            }
            i3++;
        }
    }

    // mapPartsFilter(): it calls rand.
    DC_FUNCTION(0x1c5550, "mapPartsFilter__Fv", void, mapPartsFilter, ())
    {
        int i = 0;
        int n;
        int n2;
        int n3;
        int n4;
        int n5;
        int n6;
        int n7;
        int flags;
        int n8;
        int n9;
        int n10;
        int flags2;
        int flags3;
        int flags4;
        int n11;
        int n12;
        int n13;
        int n14;
        int i3;
        int n15;
        int i4;
        int n16;
        int n17;
        int n18;
        int n19;
        int n20;
        int n21;
        int n22;
        int n23;
        int n24;
        int n25;
        int i5;
        int n26;
        int n27;
        int n28;
        int n29;
        int n30;
        int n31;
        int i6;
        int n32;
        int n33;
        int flags5;
        int flags6;
        int flags7;
        int flags8;
        int n34;
        int n35;
        int n36;
        int n37;
        int i7;
        int n38;
        int n39;
        int flags9;
        int flags10;
        int flags11;
        int flags12;
        int n40;
        int n41;
        int n42;
        int n43;
        int i8;
        int n44;
        for (;;)
        {
            if (i >= 20)
                return;
            loopTurned();
            for (int i2 = 0; turn(i2 < 20); i2++)
            {
                n = i2 + i * 20;
                n2 = n * 76;
                n3 = n2 + 0x1d56de8;
                if ((Member(BuildMapCell, flags, uint32_t(n3)) & 2) == 2)
                {
                    n4 = 15;
                    n5 = i - 1;
                    n6 = i2 + n5 * 20;
                    n7 = n6 * 76;
                    flags = Member(BuildMapCell, flags, uint32_t(n7 + 0x1d56de8));
                    n8 = i + 1;
                    n9 = i2 + n8 * 20;
                    n10 = n9 * 76;
                    flags2 = Member(BuildMapCell, flags, uint32_t(n10 + 0x1d56de8));
                    flags3 = Member(BuildMapCell, flags, uint32_t(n2 + 0x1d56e34));
                    flags4 = Member(BuildMapCell, flags, uint32_t(n2 + 0x1d56d9c));
                    n11 = 1;
                    if ((flags & 5) == 1)
                        n11 = 0;
                    if (flags & 384 && Member(BuildMapCell, word04, uint32_t(n7 + 0x1d56da4)))
                        n11 = 0;
                    n12 = 1;
                    if ((flags2 & 5) == 1)
                        n12 = 0;
                    if (flags2 & 384 && Member(BuildMapCell, word04, uint32_t(n10 + 0x1d56da4)) != 2)
                        n12 = 0;
                    n13 = 1;
                    if ((flags3 & 5) == 1)
                        n13 = 0;
                    if (flags3 & 384 && Member(BuildMapCell, word04, uint32_t(n2 + 0x1d56df0)) != 1)
                        n13 = 0;
                    n14 = 1;
                    if ((flags4 & 5) == 1)
                        n14 = 0;
                    if (flags4 & 384 && *Pointer<uint32_t>(n2 + 0x1d56d58) != 3)
                        n14 = 0;
                    for (i3 = 0; turn(i3 < 16); i3++)
                    {
                        n15 = i3 << 2;
                        if (Element(BuildMapCell, rooms, uint32_t(n15 + (n2 + 0x1d56da8))) == 1)
                        {
                            if (Element(BuildMapCell, rooms, uint32_t(n15 + (n7 + 0x1d56da8))) == 1 && n11)
                                n4 = n4 & -2;
                            if (Element(BuildMapCell, rooms, uint32_t(n15 + (n10 + 0x1d56da8))) == 1 && n12)
                                n4 = n4 & -9;
                            if (*Pointer<uint32_t>(n15 + (n2 + 0x1d56df4)) == 1 && n13)
                                n4 = n4 & -3;
                            if (*Pointer<uint32_t>(n15 + (n2 + 0x1d56d5c)) == 1 && n14)
                                n4 = n4 & -5;
                        }
                    }
                    for (i4 = 0; turn(i4 < 15); i4++)
                    {
                        n16 = i4 * 12;
                        if (n4 == Pointer<PartsFilterRule>(n16 + 0x279ee0)->from)
                        {
                            Pointer<BuildMapCell>(n2 + 0x1d56da0)->kind = Member(PartsFilterRule, kind, uint32_t(n16 + 0x279ee4));
                            Member(BuildMapCell, word04, uint32_t(n2 + 0x1d56da4)) = Member(PartsFilterRule, word04, uint32_t(n16 + 0x279ee8));
                        }
                    }
                }
                if ((Member(BuildMapCell, flags, uint32_t(n3)) & 1) == 1)
                {
                    n17 = 15;
                    if (i)
                    {
                        n18 = i - 1;
                        n19 = i2 + n18 * 20;
                        n20 = Member(BuildMapCell, flags, uint32_t(n19 * 76 + 0x1d56de8)) & 1;
                    }
                    else
                        n20 = 0;
                    if (i != 19)
                    {
                        n21 = i + 1;
                        n22 = i2 + n21 * 20;
                        n23 = Member(BuildMapCell, flags, uint32_t(n22 * 76 + 0x1d56de8)) & 1;
                    }
                    else
                        n23 = 0;
                    if (i2 != 19)
                        n24 = Member(BuildMapCell, flags, uint32_t(n2 + 0x1d56e34)) & 1;
                    else
                        n24 = 0;
                    if (i2)
                        n25 = Member(BuildMapCell, flags, uint32_t(n2 + 0x1d56d9c)) & 1;
                    else
                        n25 = 0;
                    if (n20 == 1)
                        n17 = 14;
                    if (n23 == 1)
                        n17 = n17 & -9;
                    if (n24 == 1)
                        n17 = n17 & -3;
                    if (n25 == 1)
                        n17 = n17 & -5;
                    for (i5 = 0; turn(i5 < 8); i5++)
                    {
                        n26 = i5 * 12;
                        if (n17 == Pointer<PartsFilterRule>(n26 + 0x279fa0)->from)
                        {
                            Pointer<BuildMapCell>(n2 + 0x1d56da0)->kind = Member(PartsFilterRule, kind, uint32_t(n26 + 0x279fa4));
                            Member(BuildMapCell, word04, uint32_t(n2 + 0x1d56da4)) = Member(PartsFilterRule, word04, uint32_t(n26 + 0x279fa8));
                        }
                    }
                }
                if ((Member(BuildMapCell, flags, uint32_t(n3)) & 1028) == 4)
                {
                    n27 = 0;
                    n28 = i - 1;
                    n29 = i2 + n28 * 20;
                    if ((Member(BuildMapCell, flags, uint32_t(n29 * 76 + 0x1d56de8)) & 1) == 1)
                        n27 = 1;
                    n30 = i + 1;
                    n31 = i2 + n30 * 20;
                    if ((Member(BuildMapCell, flags, uint32_t(n31 * 76 + 0x1d56de8)) & 1) == 1)
                        n27 = n27 | 8;
                    if ((Member(BuildMapCell, flags, uint32_t(n2 + 0x1d56e34)) & 1) == 1)
                        n27 = n27 | 2;
                    if ((Member(BuildMapCell, flags, uint32_t(n2 + 0x1d56d9c)) & 1) == 1)
                        n27 = n27 | 4;
                    for (i6 = 0; turn(i6 < 4); i6++)
                    {
                        n32 = i6 * 12;
                        if (n27 == Pointer<PartsFilterRule>(n32 + 0x279eb0)->from)
                            Pointer<BuildMapCell>(n2 + 0x1d56da0)->kind = Member(PartsFilterRule, kind, uint32_t(n32 + 0x279eb4));
                    }
                }
                if ((Member(BuildMapCell, flags, uint32_t(n3)) & 8) == 8)
                {
                    Pointer<BuildMapCell>(n2 + 0x1d56da0)->kind = 32;
                    Member(BuildMapCell, word04, uint32_t(n2 + 0x1d56da4)) = 0;
                }
                if ((Member(BuildMapCell, flags, uint32_t(n3)) & 64) == 64)
                {
                    if (100.0f * Float(rand()) / 2.1474836e+09f <= 50.0f)
                        Pointer<BuildMapCell>(n2 + 0x1d56da0)->kind = 45;
                    else
                        Pointer<BuildMapCell>(n2 + 0x1d56da0)->kind = 46;
                    Member(BuildMapCell, word04, uint32_t(n2 + 0x1d56da4)) = 0;
                }
                if ((Member(BuildMapCell, flags, uint32_t(n3)) & 16) == 16)
                {
                    n33 = 0;
                    flags5 = 0;
                    flags6 = 0;
                    flags7 = 0;
                    flags8 = 0;
                    if (i)
                    {
                        n34 = i - 1;
                        n35 = i2 + n34 * 20;
                        flags8 = Member(BuildMapCell, flags, uint32_t(n35 * 76 + 0x1d56de8));
                    }
                    if (i != 19)
                    {
                        n36 = i + 1;
                        n37 = i2 + n36 * 20;
                        flags7 = Member(BuildMapCell, flags, uint32_t(n37 * 76 + 0x1d56de8));
                    }
                    if (i2 != 19)
                        flags6 = Member(BuildMapCell, flags, uint32_t(n2 + 0x1d56e34));
                    if (i2)
                        flags5 = Member(BuildMapCell, flags, uint32_t(n2 + 0x1d56d9c));
                    if ((flags8 & 16) == 16)
                        n33 = 1;
                    if ((flags7 & 16) == 16)
                        n33 = n33 | 8;
                    if ((flags6 & 16) == 16)
                        n33 = n33 | 2;
                    if ((flags5 & 16) == 16)
                        n33 = n33 | 4;
                    if ((flags8 & 1) == 1)
                        n33 = n33 | 16;
                    if ((flags7 & 1) == 1)
                        n33 = n33 | 128;
                    if ((flags6 & 1) == 1)
                        n33 = n33 | 32;
                    if ((flags5 & 1) == 1)
                        n33 = n33 | 64;
                    for (i7 = 0; turn(i7 < 6); i7++)
                    {
                        n38 = i7 * 12;
                        if (n33 == Pointer<PartsFilterRule>(n38 + 0x27a000)->from)
                            Pointer<BuildMapCell>(n2 + 0x1d56da0)->kind = Member(PartsFilterRule, kind, uint32_t(n38 + 0x27a004));
                    }
                }
                if ((Member(BuildMapCell, flags, uint32_t(n3)) & 32) == 32)
                {
                    n39 = 0;
                    flags9 = 0;
                    flags10 = 0;
                    flags11 = 0;
                    flags12 = 0;
                    if (i)
                    {
                        n40 = i - 1;
                        n41 = i2 + n40 * 20;
                        flags12 = Member(BuildMapCell, flags, uint32_t(n41 * 76 + 0x1d56de8));
                    }
                    if (i != 19)
                    {
                        n42 = i + 1;
                        n43 = i2 + n42 * 20;
                        flags11 = Member(BuildMapCell, flags, uint32_t(n43 * 76 + 0x1d56de8));
                    }
                    if (i2 != 19)
                        flags10 = Member(BuildMapCell, flags, uint32_t(n2 + 0x1d56e34));
                    if (i2)
                        flags9 = Member(BuildMapCell, flags, uint32_t(n2 + 0x1d56d9c));
                    if ((flags12 & 16) == 16)
                        n39 = 1;
                    if ((flags11 & 16) == 16)
                        n39 = n39 | 8;
                    if ((flags10 & 16) == 16)
                        n39 = n39 | 2;
                    if ((flags9 & 16) == 16)
                        n39 = n39 | 4;
                    for (i8 = 0; turn(i8 < 2); i8++)
                    {
                        n44 = i8 * 12;
                        if (n39 == Pointer<PartsFilterRule>(n44 + 0x27a050)->from)
                            Pointer<BuildMapCell>(n2 + 0x1d56da0)->kind = Member(PartsFilterRule, kind, uint32_t(n44 + 0x27a054));
                    }
                }
                if ((Member(BuildMapCell, flags, uint32_t(n3)) & 128) == 128)
                    Pointer<BuildMapCell>(n2 + 0x1d56da0)->kind = 30;
                if ((Member(BuildMapCell, flags, uint32_t(n3)) & 256) == 256)
                    Pointer<BuildMapCell>(n2 + 0x1d56da0)->kind = 31;
                if ((Member(BuildMapCell, flags, uint32_t(n3)) & 512) == 512)
                    Pointer<BuildMapCell>(n2 + 0x1d56da0)->kind = 40;
            }
            i++;
        }
    }
}
