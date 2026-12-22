// The dungeon's maps (CDungeonMap): the random floors (buildRandomMap, setRoomDivid, setRoomObject: the rooms
// divided, joined and furnished), their events, links and special parts, the floor's map drawn; the event manager's
// collision check. Their state left guest RAM for the native world (world.h: randomMapCount, dunNumber,
// dunCollision).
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

    // void setRoomObject(): the random map's rooms' objects placed.
    DC_FUNCTION(0x1c6a40, "setRoomObject__Fv", void, setRoomObject, ())
    {
        int i = 0;
        int n = 0;
        int n2 = 0;
        for (int i2 = 0; turn(i2 < world().randomMapCount); i2++)
        {
            if (i < 2)
            {
                int n3 = 0;
                for (int i3 = 1; turn(i3 < g_roomStack[i2].width - 1); i3++)
                {
                    int z = g_roomStack[i2].z;
                    int x4 = g_roomStack[i2].x;
                    if ((g_buildMapDat[x4 + (i3 + z * 20)].flags & 5) == 1)
                    {
                        n = i3 + x4;
                        n2 = z;
                        n3 = 1;
                    }
                }
                if (100.0f * Float(rand()) / 2.1474836e+09f <= 30.0f && n3 == 1)
                {
                    int n4 = AddressOf(g_buildMapDat + (n + n2 * 20), flags).address;
                    Member(BuildMapCell, flags, uint32_t(n4)) |= 8;
                    i++;
                }
            }
            int n3 = 0;
            for (int i3 = 1; turn(i3 < g_roomStack[i2].depth - 1); i3++)
            {
                for (int i4 = 1; turn(i4 < g_roomStack[i2].width - 1); i4++)
                {
                    int n4 = i3 + g_roomStack[i2].z;
                    int x4 = g_roomStack[i2].x;
                    if ((g_buildMapDat[x4 + (i4 + n4 * 20)].flags & 77) == 1)
                    {
                        n = i4 + x4;
                        n2 = n4;
                        n3 = 1;
                    }
                }
            }
            if (100.0f * Float(rand()) / 2.1474836e+09f <= 30.0f && n3 == 1)
            {
                int n4 = AddressOf(g_buildMapDat + (n + n2 * 20), flags).address;
                Member(BuildMapCell, flags, uint32_t(n4)) |= 64;
            }
        }
    }

    // void setRoomDivid(): the random map's rooms divided.
    DC_FUNCTION(0x1c6d70, "setRoomDivid__Fv", void, setRoomDivid, ())
    {
        Frame<0x450> frame;
        Pointer<SetRoomDividFrame> setRoomDividFrame(frame + 0x0);
        Pointer<uint8_t> bytes(frame + 0x0);
        int depth2;
        int width;
        int lineLength;
        int lineLength2;
        for (int i = 0; turn(i < world().randomMapCount); i++)
        {
            int i2 = 0;
            int i3 = 1;
            for (;;)
            {
                depth2 = g_roomStack[i].depth;
                if (i3 >= depth2 - 1)
                    break;
                loopTurned();
                int n = 1;
                int i4 = 0;
                for (;;)
                {
                    width = g_roomStack[i].width;
                    if (i4 >= width)
                        break;
                    loopTurned();
                    int n2 = i3 + g_roomStack[i].z;
                    if ((g_buildMapDat[g_roomStack[i].x + (i4 + n2 * 20)].flags & 77) != 1)
                        n = 0;
                    i4++;
                }
                if (n == 1)
                {
                    setRoomDividFrame->lineX[i2] = g_roomStack[i].x;
                    setRoomDividFrame->lineZ[i2] = i3 + g_roomStack[i].z;
                    setRoomDividFrame->lineLength[i2] = width;
                    setRoomDividFrame->lineAlongZ[i2] = 0;
                    i2++;
                }
                i3++;
            }
            for (int i4 = 1; turn(i4 < g_roomStack[i].width - 1); i4++)
            {
                int n = 1;
                for (int i5 = 0; turn(i5 < depth2); i5++)
                {
                    int n2 = i5 + g_roomStack[i].z;
                    if ((g_buildMapDat[g_roomStack[i].x + (i4 + n2 * 20)].flags & 77) != 1)
                        n = 0;
                }
                if (n == 1)
                {
                    setRoomDividFrame->lineX[i2] = i4 + g_roomStack[i].x;
                    setRoomDividFrame->lineZ[i2] = g_roomStack[i].z;
                    setRoomDividFrame->lineLength[i2] = depth2;
                    setRoomDividFrame->lineAlongZ[i2] = 1;
                    i2++;
                }
            }
            if (i2 && 100.0f * Float(rand()) / 2.1474836e+09f <= 40.0f)
            {
                int n = fptosi(Float(i2) * Float(rand()) / 2.1474836e+09f) << 2;
                if (!Pointer<SetRoomDividFrame>(n + bytes.address)->lineAlongZ[0])
                {
                    int lineX = Pointer<SetRoomDividFrame>(n + bytes.address)->lineX[0];
                    int i4 = lineX;
                    for (;;)
                    {
                        lineLength = Pointer<SetRoomDividFrame>(n + bytes.address)->lineLength[0];
                        if (i4 >= lineX + lineLength)
                            break;
                        loopTurned();
                        int lineZ = Pointer<SetRoomDividFrame>(n + bytes.address)->lineZ[0];
                        int n2 = AddressOf(g_buildMapDat + (i4 + lineZ * 20), flags).address;
                        Member(BuildMapCell, flags, uint32_t(n2)) |= 16;
                        i4++;
                    }
                    int fptosi2 = fptosi(Float(lineLength - 2) * Float(rand()) / 2.1474836e+09f);
                    int lineZ = Pointer<SetRoomDividFrame>(n + bytes.address)->lineZ[0];
                    int n2 = AddressOf(g_buildMapDat + (lineX + lineZ * 20 + fptosi2 + 1), flags).address;
                    Member(BuildMapCell, flags, uint32_t(n2)) |= 32;
                }
                else
                {
                    int lineZ = Pointer<SetRoomDividFrame>(n + bytes.address)->lineZ[0];
                    int i4 = lineZ;
                    for (;;)
                    {
                        lineLength2 = Pointer<SetRoomDividFrame>(n + bytes.address)->lineLength[0];
                        if (i4 >= lineZ + lineLength2)
                            break;
                        loopTurned();
                        int n2 = i4 * 20 + Pointer<SetRoomDividFrame>(n + bytes.address)->lineX[0];
                        g_buildMapDat[n2].flags |= 16;
                        i4++;
                    }
                    int n2 = lineZ + fptosi(Float(lineLength2 - 2) * Float(rand()) / 2.1474836e+09f) + 1;
                    int n3 = Pointer<SetRoomDividFrame>(n + bytes.address)->lineX[0] + n2 * 20;
                    g_buildMapDat[n3].flags |= 32;
                }
            }
        }
    }

    // void CDungeonMap::buildRandomMap(int, int): a random floor's map built (randomMapCount).
    DC_FUNCTION(0x1cb670, "buildRandomMap__11CDungeonMapFii", void, CDungeonMap_buildRandomMap, (Pointer<DngMap> self, int a1, int a2))
    {
        Frame<0xb0> frame;
        Pointer<BuildRandomMapFrame> buildRandomMapFrame(frame + 0x0);
        World &w = world();
        if (a2)
        {
            self->randomSeed = fptosi(Float(rand()) / Float(100000));
            srand(self->randomSeed);
        }
        for (int i = 0; turn(i < 48); i++)
        {
            self->events[i].kind = -1;
            self->events[i].word2C = 0;
        }
        for (int i = 0; turn(i < 24); i++)
        {
            self->treasureBoxes[i].used = 0;
            self->treasureBoxes[i].angle = 0.0f;
            self->treasureBoxes[i].itemTrap = 0;
        }
        self->treasureBoxCount = 0;
        for (int i = 0; turn(i < 8); i++)
            self->atlaBalls[i].active = 0;
        self->atlaBallCount = 0;
        for (int i = 0; turn(i < 4); i++)
            self->roomLinks[i].boxSet = 0;
        for (int i = 0; turn(i < 20); i++)
        {
            for (int i2 = 0; turn(i2 < 20); i2++)
            {
                int n = (i2 + i * 20) * 76;
                Pointer<BuildMapCell>(n + g_buildMapDat.address)->kind = -1;
                Member(BuildMapCell, word04, uint32_t(n + AddressOf(g_buildMapDat, word04).address)) = 0;
                for (int i3 = 0; turn(i3 < 16); i3++)
                    Element(BuildMapCell, rooms, uint32_t(i3 * 4 + (n + AddressOf(g_buildMapDat, rooms[0]).address))) = 0;
                Member(BuildMapCell, flags, uint32_t(n + AddressOf(g_buildMapDat, flags).address)) = 0;
                self->cells[i2 + i * 20].word04 = 0;
            }
        }
        w.randomMapCount = 0;
        int i = 0;
        while (turn(w.randomMapCount < 2 && i < 64))
        {
            int n = 0;
            i = 0;
            while (turn(!n))
            {
                int n2 = fptosi(2.0f * Float(rand()) / 2.1474836e+09f) + 3;
                int n3 = fptosi(2.0f * Float(rand()) / 2.1474836e+09f) + 3;
                int fptosi2 = fptosi(Float(16 - n2) * Float(rand()) / 2.1474836e+09f);
                int fptosi3 = fptosi(Float(16 - n3) * Float(rand()) / 2.1474836e+09f);
                if (buildRoom(fptosi2, fptosi3, n2, n3, w.randomMapCount) == 1)
                {
                    int n4 = w.randomMapCount << 4;
                    Pointer<RoomRect>(n4 + g_roomStack.address)->x = fptosi2;
                    Member(RoomRect, z, uint32_t(n4 + AddressOf(g_roomStack, z).address)) = fptosi3;
                    Member(RoomRect, width, uint32_t(n4 + AddressOf(g_roomStack, width).address)) = n2;
                    Member(RoomRect, depth, uint32_t(n4 + AddressOf(g_roomStack, depth).address)) = n3;
                    w.randomMapCount++;
                    n = 1;
                }
                else
                {
                    i++;
                    if (i >= 64)
                        n = 1;
                }
            }
        }
        joinRoom(0, 1);
        int n;
        while (turn(a1 - 1 >= w.randomMapCount && i < 512))
        {
            int n2 = 0;
            i = 0;
            while (turn(!n2))
            {
                int n3 = fptosi(2.0f * Float(rand()) / 2.1474836e+09f) + 3;
                int n4 = fptosi(2.0f * Float(rand()) / 2.1474836e+09f) + 3;
                int fptosi2 = fptosi(Float(16 - n3) * Float(rand()) / 2.1474836e+09f);
                int fptosi3 = fptosi(Float(16 - n4) * Float(rand()) / 2.1474836e+09f);
                if (buildRoom(fptosi2, fptosi3, n3, n4, w.randomMapCount) == 1)
                {
                    int n5 = w.randomMapCount << 4;
                    Pointer<RoomRect>(n5 + g_roomStack.address)->x = fptosi2;
                    Member(RoomRect, z, uint32_t(n5 + AddressOf(g_roomStack, z).address)) = fptosi3;
                    Member(RoomRect, width, uint32_t(n5 + AddressOf(g_roomStack, width).address)) = n3;
                    Member(RoomRect, depth, uint32_t(n5 + AddressOf(g_roomStack, depth).address)) = n4;
                    w.randomMapCount++;
                    int n6 = -1;
                    int n7 = 10000;
                    int i2 = 0;
                    for (;;)
                    {
                        int randomMapCount = w.randomMapCount;
                        n = randomMapCount - 1;
                        if (i2 >= n)
                            break;
                        loopTurned();
                        int n8 = Pointer<RoomRect>(AddressOf(g_buildMapWork + 399, rooms[randomMapCount * 4 + 13]).address)->x + (Member(RoomRect, width, uint32_t(AddressOf(g_buildMapWork + 399, rooms[randomMapCount * 4 + 15]).address)) >> 1) - (g_roomStack[i2].x + (g_roomStack[i2].width >> 1));
                        int n9 = Member(RoomRect, z, uint32_t(AddressOf(g_buildMapWork + 399, rooms[randomMapCount * 4 + 14]).address)) + (Member(RoomRect, depth, uint32_t(randomMapCount * 16 + AddressOf(g_buildMapWork + 399, flags).address)) >> 1) - (g_roomStack[i2].z + (g_roomStack[i2].depth >> 1));
                        int dptoli2 = dptoli(sqrt(litodp(n8 * n8 + n9 * n9)));
                        if (dptoli2 < n7)
                        {
                            n6 = i2;
                            n7 = dptoli2;
                        }
                        i2++;
                    }
                    joinRoom(n, n6);
                    n2 = 1;
                }
                else
                {
                    i++;
                    if (i >= 512)
                        n2 = 1;
                }
            }
        }
        setRoomObject();
        if (a2)
            setRoomDivid();
        setUnderDungeonStart();
        if (a2)
            setStair();
        mapPartsFilter();
        self->roomCount = w.randomMapCount;
        memcpy(AddressOf(self, rooms[0]), g_roomStack, 256);
        for (int i2 = 0; turn(i2 < 20); i2++)
        {
            for (int i3 = 0; turn(i3 < 20); i3++)
            {
                int n2 = (i3 + i2 * 20) * 76;
                self->cells[i3 + i2 * 20].part = Pointer<BuildMapCell>(n2 + g_buildMapDat.address)->kind;
                self->cells[i3 + i2 * 20].word04 = Member(BuildMapCell, word04, uint32_t(n2 + AddressOf(g_buildMapDat, word04).address));
            }
        }
        if (w.dunNumber == 4)
            CDungeonMap_buildDummyModel(self);
        if (fptosi(100.0f * Float(rand()) / 2.1474836e+09f) < 51 && a2)
            CDungeonMap_GetRoomLinkInfo(self);
        if (a2)
            CDungeonMap_BuildCharaSpecialParts(self);
        int dunNumber = w.dunNumber;
        if (uint32_t(dunNumber) < 7)
        {
            jumpTable();
            switch (dunNumber)
            {
            case 0:
                self->gateKeyNo = 195;
                break;
            case 1:
                break;
            case 2:
                self->gateKeyNo = 201;
                break;
            case 3:
                self->gateKeyNo = 202;
                break;
            case 4:
                self->gateKeyNo = 203;
                break;
            case 5:
                self->gateKeyNo = 204;
                break;
            default:
                self->gateKeyNo = 206;
                break;
            }
        }
        if (w.dunNumber == 1)
        {
            int fptosi2 = fptosi(3.0f * Float(rand()) / 2.1474836e+09f);
            Float choice2 = asFloat(randomMapChoices().choice2);
            copyBytes(AddressOf(buildRandomMapFrame, choices[0]), 0x27a090, 8);
            buildRandomMapFrame->choices[2] = choice2.bits;
            if (fptosi2 < 0 || fptosi2 >= 3)
                fptosi2 = 0;
            self->gateKeyNo = buildRandomMapFrame->choices[fptosi2];
        }
        CDungeonMap_SetUnderLoad(self);
        printf(0x29bf50 /* "map build success!!\n" */);
    }

    // void CDungeonMap::DrawMap(CCameraFollow *, CFrameVu1 *): the floor's map drawn.
    DC_FUNCTION(0x1c2690, "DrawMap__11CDungeonMapFP13CCameraFollowP9CFrameVu1", void, CDungeonMap_DrawMap, (Pointer<DngCell> self, int a1, int a2))
    {
        Frame<0x260> frame;
        Pointer<DungeonDrawMapFrame> dungeonDrawMapFrame(frame + 0x0);
        Pointer<uint64_t> value(frame + 0x0);
        Pointer<FVector> vector(frame + 0x120);
        Pointer<FVector> vector2(frame + 0x130);
        Pointer<FVector> vector3(frame + 0x140);
        Pointer<FVector> vector4(frame + 0x150);
        Pointer<FVector> vector5(frame + 0x160);
        Pointer<FVector> vector6(frame + 0x170);
        Pointer<FVector> vector7(frame + 0x180);
        Pointer<FVector> vector8(frame + 0x190);
        Pointer<FVector> vector9(frame + 0x1a0);
        Pointer<Float> value2(frame + 0x258);
        Pointer<Float> value3(frame + 0x25c);
        World &w = world();
        CCamera_GetPos(a1, vector);
        CCamera_GetRef.from(0x1c2708)(a1, vector3);
        *vector2 = {vector3->x - vector->x, vector3->y - vector->y, vector3->z - vector->z, 1.0f};
        sceVu0Normalize(vector4, vector2);
        sceVu0CopyVector(vector5, a2 + 544);
        fptosi(vector5->x / 160.0f);
        fptosi(vector5->z / 160.0f);
        dungeonDrawMapFrame->markers = Pointer<PutAreaRecord>(Element(DunPrizeTables, putAreas, (ItemFreeAreaAll + w.dunNumber * 4).address));
        CDungeonMap_ClearNPC_Cash(self);
        Float f2 = Float(10000);
        int n;
        for (int i = 0; turn(i < 20); i++)
        {
            for (int i2 = 0; turn(i2 < 20); i2++)
            {
                Float f3 = 160.0f * Float(i2);
                Float f4 = f3 - vector->x;
                Float f5 = 160.0f * Float(i);
                Float f6 = f5 - vector->z;
                dungeonDrawMapFrame->distance.x = f4;
                dungeonDrawMapFrame->distance.y = 0.0f;
                dungeonDrawMapFrame->distance.z = f6;
                dungeonDrawMapFrame->distance.w = 0.0f;
                Float distVector = DistVector(vector7);
                Member(DngCell, word08, ((i2 + i * 20) << 4) + self.address + 40024) = distVector;
                int part = Pointer<DngCell>(((i2 + i * 20) << 4) + self.address + 40016)->part;
                if (part == -1)
                    Member(DngCell, word0C, ((i2 + i * 20) << 4) + self.address + 40028) = 0;
                else
                {
                    if (part == 59 && w.dunStatus->dungeon == 2 && distVector < f2)
                    {
                        f2 = distVector;
                        *vector6 = {f3, 0.0f, f5, 1.0f};
                        dungeonDrawMapFrame->nearestPart = 65;
                    }
                    if (Pointer<DngCell>(((i2 + i * 20) << 4) + self.address + 40016)->part == 75 && distVector < f2)
                    {
                        f2 = distVector;
                        *vector6 = {f3, 0.0f, f5, 1.0f};
                        dungeonDrawMapFrame->nearestPart = 75;
                    }
                    if (distVector < 160.0f * Pointer<DngMap>(self.address)->viewLevel)
                    {
                        *vector3 = {f4 - vector2->x, 0.0f, f6 - vector2->z, 1.0f};
                        sceVu0Normalize(vector3, vector3);
                        Float sceVu0InnerProduct2 = sceVu0InnerProduct(vector4, vector3);
                        n = 1;
                        int dungeon = w.dunStatus->dungeon;
                        if (dungeon == 5 && Pointer<DngCell>(((i2 + i * 20) << 4) + self.address + 40016)->part == 44)
                            sceVu0InnerProduct2 = 1.0f;
                        if (sceVu0InnerProduct2 <= 0.0f && distVector >= 160.0f)
                            n = 0;
                        int part2 = Pointer<DngCell>(((i2 + i * 20) << 4) + self.address + 40016)->part;
                        if (part2 >= 40 && part2 < 44 && dungeon == 5)
                            n = 1;
                    }
                    else
                        n = 0;
                    Member(DngCell, word0C, ((i2 + i * 20) << 4) + self.address + 40028) = n;
                    int part2 = Pointer<DngCell>(((i2 + i * 20) << 4) + self.address + 40016)->part;
                    if (part2 != -1 && n == 1)
                    {
                        dungeonDrawMapFrame->turnsAddr = ((i2 + i * 20) << 4) + self.address + 40020;
                        Member(CDungeonParts, turns, self.address + part2 * 464 + 1424) = *Pointer<uint32_t>(dungeonDrawMapFrame->turnsAddr);
                        int part3 = Pointer<DngCell>(((i2 + i * 20) << 4) + self.address + 40016)->part;
                        Member(CDungeonParts, posX, self.address + part3 * 464 + 1408) = f3;
                        Member(CDungeonParts, posY, self.address + part3 * 464 + 1412) = 0.0f;
                        Member(CDungeonParts, posZ, self.address + part3 * 464 + 1416) = f5;
                        Member(CDungeonParts, posW, self.address + part3 * 464 + 1420) = 1.0f;
                        for (int i3 = 0; turn(i3 < 4); i3++)
                        {
                            if (Member(DngNpc, word11D0, i3 * 4912 + self.address + 53184) == Pointer<DngCell>(((i2 + i * 20) << 4) + self.address + 40016)->part)
                                CDungeonMap_ReservNPC_Draw(self, i3, f3, 0.0f, f5, *Pointer<uint32_t>(dungeonDrawMapFrame->turnsAddr));
                        }
                        if (w.dunStatus->dungeon == 4)
                        {
                            MGGetAmbient(vector9);
                            MGGetAmbient(vector8);
                            if (distVector <= 480.0f)
                                dungeonDrawMapFrame->ambient.w = 128.0f;
                            else
                            {
                                Float f7 = 128.0f - (distVector - 480.0f);
                                dungeonDrawMapFrame->ambient.w = f7;
                                if (f7 < 0.0f)
                                    dungeonDrawMapFrame->ambient.w = 0.0f;
                            }
                            MGSetAmbient(vector8);
                        }
                        int part4 = Pointer<DngCell>(((i2 + i * 20) << 4) + self.address + 40016)->part;
                        CDungeonParts_Draw(self.address + part4 * 464 + 1168);
                        if (w.dunStatus->dungeon == 4)
                            MGSetAmbient(vector9);
                        if (w.debugStatus.setting18)
                        {
                            int i3 = 0;
                            for (;;)
                            {
                                int part5 = Pointer<PutAreaRecord>(dungeonDrawMapFrame->markers.address + i3 * 100)->part;
                                if (part5 == -1)
                                    break;
                                loopTurned();
                                if (Pointer<DngCell>(((i2 + i * 20) << 4) + self.address + 40016)->part == part5)
                                {
                                    for (int i4 = 0; turn(i4 < Pointer<PutAreaRecord>(i3 * 100 + dungeonDrawMapFrame->markers.address)->boxCount); i4++)
                                    {
                                        int fptosi2 = fptosi(Float(Pointer<PutAreaRecord>(i3 * 100 + dungeonDrawMapFrame->markers.address)->direction));
                                        int i5 = fptosi2 + *Pointer<uint32_t>(dungeonDrawMapFrame->turnsAddr);
                                        if (i5 >= 4)
                                            i5 -= 4;
                                        dungeonDrawMapFrame->markerDrawn = 1;
                                        int n2 = 4 - i5;
                                        int n3 = n2 * 15;
                                        Float f7 = 3.1415927f * Float(n3 * 6) / 180.0f;
                                        Pointer<PutAreaRecord> putAreaRecord(i4 * 24 + (i3 * 100 + dungeonDrawMapFrame->markers.address));
                                        dungeonDrawMapFrame->cornerX[0] = 10.0f * putAreaRecord->boxes[0].x0;
                                        Float f8 = 10.0f * putAreaRecord->boxes[0].y0;
                                        dungeonDrawMapFrame->cornerZ[0] = 10.0f * putAreaRecord->boxes[0].z0;
                                        dungeonDrawMapFrame->cornerX[3] = 10.0f * putAreaRecord->boxes[0].x1;
                                        dungeonDrawMapFrame->cornerZ[3] = 10.0f * putAreaRecord->boxes[0].z1;
                                        dungeonDrawMapFrame->cornerX[1] = dungeonDrawMapFrame->cornerX[3];
                                        dungeonDrawMapFrame->cornerZ[1] = dungeonDrawMapFrame->cornerZ[0];
                                        dungeonDrawMapFrame->cornerX[2] = dungeonDrawMapFrame->cornerX[0];
                                        dungeonDrawMapFrame->cornerZ[2] = dungeonDrawMapFrame->cornerZ[3];
                                        for (int i6 = 0; turn(i6 < 4); i6++)
                                        {
                                            Float sinf2 = sinf(f7);
                                            Float cornerZ = dungeonDrawMapFrame->cornerZ[i6];
                                            Float cosf2 = cosf(f7);
                                            Float cornerX = dungeonDrawMapFrame->cornerX[i6];
                                            dungeonDrawMapFrame->cornerOffset = i6 << 4;
                                            Pointer<FVector> fVector(dungeonDrawMapFrame->cornerOffset + value.address + 432);
                                            fVector->x = -cornerZ * sinf2 - cornerX * cosf2;
                                            Float f9 = -cornerX * sinf(f7);
                                            Float cosf3 = cosf(f7);
                                            Pointer<FVector> fVector2(dungeonDrawMapFrame->cornerOffset + value.address);
                                            Member(FVector, z, fVector2.address + 440) = f9 + cornerZ * cosf3;
                                            Float f10 = fVector->x * -1.0f;
                                            fVector->x = f10;
                                            fVector->x = f10 + f3;
                                            Pointer<DungeonDrawMapFrame>(fVector2.address)->corners[0].y = 2.0f + f8;
                                            Member(FVector, z, fVector2.address + 440) += f5;
                                            Pointer<DungeonDrawMapFrame>(fVector2.address)->corners[0].w = 1.0f;
                                            if (!MGRotTransPers(fVector2.address + 496, fVector, 0))
                                                dungeonDrawMapFrame->markerDrawn = 0;
                                        }
                                        if (dungeonDrawMapFrame->markerDrawn)
                                        {
                                            dungeonDrawMapFrame.as<StackArgs>()->arg9 = 64;
                                            setColSprite(0, AddressOf(dungeonDrawMapFrame, screenCorners[0]), AddressOf(dungeonDrawMapFrame, screenCorners[1]), AddressOf(dungeonDrawMapFrame, screenCorners[2]), AddressOf(dungeonDrawMapFrame, screenCorners[3]), 128, 0, 0, *value);
                                        }
                                    }
                                }
                                i3++;
                            }
                        }
                    }
                }
            }
        }
        if (f2 < Float(10000))
        {
            SndGetVolPan(value2, value3, vector6, 10.0f, 500.0f);
            SndSetSeVolf(dungeonDrawMapFrame->nearestPart, *value2, 0);
            SndSetSePanf(dungeonDrawMapFrame->nearestPart, *value3, 0);
        }
    }

    // int CDungeonMap::CheckAtra(float *, float): whether an Atla is near a place.
    DC_FUNCTION(0x1c7fa0, "CheckAtra__11CDungeonMapFPff", int, CDungeonMap_CheckAtra, (Pointer<DngMap> self, int a1, Float a2))
    {
        if (world().dunNumber >= 6)
            return 1;
        for (int i = 0; turn(i < self->atlaBallCount); i++)
        {
            if (self->atlaBalls[i].active && DistVector2(AddressOf(self, atlaBalls[i]), a1) < a2)
                return 0;
        }
        return 1;
    }

    // void CDungeonMap::buildEventData(int, int, int): the floor's events built (by dunNumber).
    DC_FUNCTION(0x1c8540, "buildEventData__11CDungeonMapFiii", void, CDungeonMap_buildEventData, (Pointer<DngMap> self, int a1, int a2, int a3))
    {
        Frame<0xe0> frame;
        Pointer<BuildEventDataFrame> buildEventDataFrame(frame + 0x0);
        Pointer<FVector> vector(frame + 0xa0);
        Pointer<FVector> vector2(frame + 0xb0);
        World &w = world();
        if (a2 != 1)
            return;
        int n = 0;
        if (!a3)
            n = 1;
        int i = 0;
        int n2 = fptosi(4.0f * Float(rand()) / 2.1474836e+09f) + 1;
        while (turn(i < n2 + 3))
        {
            SearchiDoPutArea(AddressOf(self, cells[0]), 0, 0, 20, 20, vector);
            int n3 = 1;
            if (!CDungeonMap_CheckTreasureBox(self, vector, 20.0f))
                n3 = 0;
            if (!CDungeonMap_CheckAtra(self, vector, 20.0f))
                n3 = 0;
            if (CDungeonMap_CheckTrapCircle(self, vector, 20.0f))
                n3 = 0;
            if (n3)
            {
                if (100.0f * Float(rand()) / 2.1474836e+09f >= 88.0f && i >= 2)
                {
                    int n4 = PresetSmallItemNo_Get(w.dunNumber, a1, n, 0);
                    if (n4 != -1)
                    {
                        int fptosi2 = fptosi(6.0f * Float(rand()) / 2.1474836e+09f);
                        if (fptosi2 < 0 || fptosi2 >= 6)
                            fptosi2 = 1;
                        CDungeonMap_SetTreasureBox(self, vector, n4, 0, fptosi2);
                        i++;
                    }
                }
                else
                {
                    int n4 = PresetSmallItemNo_Get(w.dunNumber, a1, n, 1);
                    if (a3)
                    {
                        if (!i)
                            n4 = 233;
                        if (i == 1)
                            n4 = 234;
                    }
                    if (n4 != -1)
                    {
                        CDungeonMap_SetTreasureBox(self, vector, n4, 1, 0);
                        i++;
                    }
                }
            }
        }
        CDungeonMap_initTrapCircle(self);
        for (int i2 = 0; turn(i2 < 3); i2++)
        {
            if (fptosi(100.0f * Float(rand()) / 2.1474836e+09f) < 21)
            {
                SearchiDoPutArea(AddressOf(self, cells[0]), 0, 0, 20, 20, vector2);
                int n3 = 1;
                if (!CDungeonMap_CheckTreasureBox(self, vector2, 20.0f))
                    n3 = 0;
                if (!CDungeonMap_CheckAtra(self, vector2, 20.0f))
                    n3 = 0;
                if (CDungeonMap_CheckTrapCircle(self, vector2, 20.0f))
                    n3 = 0;
                if (n3)
                    CDungeonMap_SetupTrapCircle(self, vector2);
            }
        }
        if (!a3)
            return;
        int i2 = 0;
        int btAtraFloorCyoice = BtAtraFloorCyoice(w.dunNumber, a1, AddressOf(buildEventDataFrame, atlaNos[0]));
        int n3 = 0;
        while (turn(i2 < btAtraFloorCyoice))
        {
            SearchiDoPutArea(AddressOf(self, cells[0]), 0, 0, 20, 20, vector2);
            int n4 = 1;
            if (!CDungeonMap_CheckTreasureBox(self, vector2, 20.0f))
                n4 = 0;
            if (!CDungeonMap_CheckAtra(self, vector2, 20.0f))
                n4 = 0;
            if (CDungeonMap_CheckTrapCircle(self, vector2, 20.0f))
                n4 = 0;
            if (n4)
            {
                sceVu0CopyVector(AddressOf(self, atlaBalls[self->atlaBallCount]), vector2);
                self->atlaBalls[self->atlaBallCount].bob = 0.0f;
                self->atlaBalls[self->atlaBallCount].atlaNo = buildEventDataFrame->atlaNos[i2];
                self->atlaBalls[self->atlaBallCount].active = 1;
                int i3 = 0;
                for (;;)
                {
                    if (i3 >= 48)
                    {
                        printf(0x29bec0 /* "ivent buffer over !!\n" */, vector2);
                        game_exit2(-1);
                        break;
                    }
                    loopTurned();
                    if (self->events[i3].kind == -1)
                    {
                        n3 = i3;
                        break;
                    }
                    i3++;
                }
                self->events[n3].kind = 3;
                self->events[n3].word0C = 0;
                self->events[n3].cellX = 0;
                self->events[n3].cellZ = 0;
                self->events[n3].index = self->atlaBallCount;
                sceVu0CopyVector(AddressOf(self, events[n3].posX), vector2);
                self->events[n3].radius = 13.0f;
                self->atlaBallCount++;
                i2++;
            }
        }
    }

    // void CDungeonMap::GetRoomLinkInfo(): the rooms' links read.
    DC_FUNCTION(0x1c95d0, "GetRoomLinkInfo__11CDungeonMapFv", void, CDungeonMap_GetRoomLinkInfo, (Pointer<DngMap> self))
    {
        Frame<0x210> frame;
        Pointer<GetRoomLinkInfoFrame> getRoomLinkInfoFrame(frame + 0x0);
        Pointer<uint8_t> bytes(frame + 0x0);
        Pointer<FVector> vector(frame + 0x200);
        int i = 0;
        for (int i2 = 0; turn(i2 < 4); i2++)
            self->roomLinks[i2].boxSet = 0;
        for (int i2 = 0; turn(i2 < 256); i2++)
            g_scanRoomInfoWork->cells[i2] = -1;
        int i2 = 0;
        int n = 0;
        int n2 = 0;
        for (int i3 = 0; turn(i3 < 16); i3++)
        {
            for (int i4 = 0; turn(i4 < 16); i4++)
            {
                if (self->cells[i4 + i3 * 20].part == 30)
                {
                    n = i4;
                    n2 = i3;
                    break;
                }
            }
        }
        for (int i3 = 0; turn(i3 < 16); i3++)
        {
            for (int i4 = 0; turn(i4 < 16); i4++)
            {
                if (g_buildMapDat[i4 + i3 * 20].flags & 4)
                {
                    getRoomLinkInfoFrame->cells[i2 * 2] = i4;
                    getRoomLinkInfoFrame->cells[i2 * 2 + 1] = i3;
                    i2++;
                    if (i2 >= 32)
                    {
                        i3 = 16;
                        break;
                    }
                }
            }
        }
        Pointer<GetRoomLinkInfoFrame> getRoomLinkInfoFrame2((fptosi(Float(i2) * Float(rand()) / 2.1474836e+09f) << 3) + bytes.address);
        int cells = getRoomLinkInfoFrame2->cells[0];
        int cells2 = getRoomLinkInfoFrame2->cells[1];
        g_scanRoomInfoWork->cells[cells + (cells2 << 4)] = 9;
        int n3 = (cells + cells2 * 20) * 76;
        Member(BuildMapCell, flags, uint32_t(n3 + AddressOf(g_buildMapDat, flags).address)) |= 1024;
        self->roomLinks[0].cellX = cells;
        self->roomLinks[0].cellZ = cells2;
        self->roomLinks[0].word14 = 0;
        int n4 = 0;
        if ((g_buildMapDat[cells + (cells2 - 1) * 20].flags & 2) == 2)
            n4 = 1;
        if ((g_buildMapDat[cells + (cells2 + 1) * 20].flags & 2) == 2)
            n4 = 8;
        int n5 = Member(BuildMapCell, flags, uint32_t(n3 + AddressOf(g_buildMapDat + 1, flags).address)) & 2;
        if (n5 == 2)
            n4 = 2;
        int kind = Member(BuildMapCell, flags, uint32_t(n3 + AddressOf(g_scanRoomInfoWork, cells[255]).address)) & 2;
        if (kind == 2)
            n4 = 4;
        int n6;
        if (n4 != 4)
        {
            if (n4 != 8)
            {
                if (n4 != 2)
                {
                    if (n4 != 1)
                    {
                        printf(0x29bed8 /* "ERROR !!\n" */, (cells + (cells2 << 4)) << 2, kind, n5, cells, cells2);
                        return;
                    }
                    n6 = 36;
                    g_scanRoomInfoWork->cells[cells + ((cells2 - 1) << 4)] = 0;
                    g_scanRoomInfoWork->cells[cells + ((cells2 + 1) << 4)] = 1;
                }
                else
                {
                    n6 = 37;
                    g_scanRoomInfoWork->cells[cells + (cells2 << 4) + 1] = 0;
                    Element(ScanRoomInfoWork, cells, uint32_t((BtLoadMapFileName + ((cells + (cells2 << 4)) * 4 + 28)).address)) = 1;
                }
            }
            else
            {
                n6 = 38;
                g_scanRoomInfoWork->cells[cells + ((cells2 - 1) << 4)] = 0;
                g_scanRoomInfoWork->cells[cells + ((cells2 + 1) << 4)] = 1;
            }
        }
        else
        {
            n6 = 39;
            g_scanRoomInfoWork->cells[cells + (cells2 << 4) + 1] = 0;
            Element(ScanRoomInfoWork, cells, uint32_t((BtLoadMapFileName + ((cells + (cells2 << 4)) * 4 + 28)).address)) = 1;
        }
        int n7 = 1;
        int n8 = 0;
        while (turn(n7))
        {
            n7 = 0;
            for (cells2 = 1; turn(cells2 < 15); cells2++)
            {
                for (cells = 1; turn(cells < 15); cells++)
                {
                    int cells3 = g_scanRoomInfoWork->cells[cells + (cells2 << 4)];
                    if (cells3 != -1 && cells3 != 9)
                    {
                        int n9 = (cells + cells2 * 20) * 76;
                        int n10 = Member(BuildMapCell, flags, uint32_t(n9 + AddressOf(g_buildMapDat, flags).address)) & 7;
                        if (n10 != 5)
                        {
                            if (n10 != 1)
                            {
                                if (n10 == 2)
                                    n8 = 134;
                            }
                            else
                                n8 = 5;
                        }
                        else
                            n8 = 3;
                        int n11 = (cells + (cells2 - 1) * 20) * 76;
                        if (Pointer<BuildMapCell>(n11 + g_buildMapDat.address)->kind != 0xffffffff && g_scanRoomInfoWork->cells[cells + ((cells2 - 1) << 4)] == -1 && n8 & Member(BuildMapCell, flags, uint32_t(n11 + AddressOf(g_buildMapDat, flags).address)))
                        {
                            int n12 = 0;
                            for (int i3 = 0; turn(i3 < 16); i3++)
                            {
                                if (Element(BuildMapCell, rooms, uint32_t(i3 * 4 + (n9 + AddressOf(g_buildMapDat, rooms[0]).address))) == 1 && Element(BuildMapCell, rooms, uint32_t(i3 * 4 + (n11 + AddressOf(g_buildMapDat, rooms[0]).address))) == 1)
                                    n12 = 1;
                            }
                            if (n12)
                            {
                                g_scanRoomInfoWork->cells[cells + ((cells2 - 1) << 4)] = cells3;
                                n7 = 1;
                            }
                        }
                        int n12 = (cells + (cells2 + 1) * 20) * 76;
                        if (Pointer<BuildMapCell>(n12 + g_buildMapDat.address)->kind != 0xffffffff && g_scanRoomInfoWork->cells[cells + ((cells2 + 1) << 4)] == -1 && n8 & Member(BuildMapCell, flags, uint32_t(n12 + AddressOf(g_buildMapDat, flags).address)))
                        {
                            int n13 = 0;
                            for (int i3 = 0; turn(i3 < 16); i3++)
                            {
                                if (Element(BuildMapCell, rooms, uint32_t(i3 * 4 + (n9 + AddressOf(g_buildMapDat, rooms[0]).address))) == 1 && Element(BuildMapCell, rooms, uint32_t(i3 * 4 + (n12 + AddressOf(g_buildMapDat, rooms[0]).address))) == 1)
                                    n13 = 1;
                            }
                            if (n13)
                            {
                                g_scanRoomInfoWork->cells[cells + ((cells2 + 1) << 4)] = g_scanRoomInfoWork->cells[cells + (cells2 << 4)];
                                n7 = 1;
                            }
                        }
                        if (Pointer<BuildMapCell>(n9 + AddressOf(g_scanRoomInfoWork, cells[237]).address)->kind != 0xffffffff && *(BtLoadMapFileName + ((cells + (cells2 << 4)) * 4 + 28)).as<uint32_t>() == 0xffffffff && n8 & Member(BuildMapCell, flags, uint32_t(n9 + AddressOf(g_scanRoomInfoWork, cells[255]).address)))
                        {
                            int n13 = 0;
                            for (int i3 = 0; turn(i3 < 16); i3++)
                            {
                                if (Element(BuildMapCell, rooms, uint32_t(i3 * 4 + (n9 + AddressOf(g_buildMapDat, rooms[0]).address))) == 1 && *Pointer<uint32_t>(i3 * 4 + (n9 + AddressOf(g_scanRoomInfoWork, cells[239]).address)) == 1)
                                    n13 = 1;
                            }
                            if (n13)
                            {
                                *(BtLoadMapFileName + ((cells + (cells2 << 4)) * 4 + 28)).as<uint32_t>() = g_scanRoomInfoWork->cells[cells + (cells2 << 4)];
                                n7 = 1;
                            }
                        }
                        kind = Pointer<BuildMapCell>(n9 + (g_buildMapDat + 1).address)->kind;
                        if (kind != -1)
                        {
                            kind = AddressOf(g_scanRoomInfoWork, cells[1]).address;
                            if (g_scanRoomInfoWork->cells[cells + (cells2 << 4) + 1] == -1 && n8 & Member(BuildMapCell, flags, uint32_t(n9 + AddressOf(g_buildMapDat + 1, flags).address)))
                            {
                                int n13 = 0;
                                for (kind = 0; turn(kind < 16); kind++)
                                {
                                    if (Element(BuildMapCell, rooms, uint32_t(kind * 4 + (n9 + AddressOf(g_buildMapDat, rooms[0]).address))) == 1 && *Pointer<uint32_t>(kind * 4 + (n9 + AddressOf(g_buildMapDat + 1, rooms[0]).address)) == 1)
                                        n13 = 1;
                                }
                                if (n13)
                                {
                                    g_scanRoomInfoWork->cells[cells + (cells2 << 4) + 1] = g_scanRoomInfoWork->cells[cells + (cells2 << 4)];
                                    n7 = 1;
                                }
                            }
                        }
                    }
                }
            }
        }
        int cells3 = g_scanRoomInfoWork->cells[n + ((n2 + 1) << 4)];
        int i3 = 0;
        int n9 = 1;
        int i4;
        for (i4 = 0; turn(i4 < self->roomCount); i4++)
        {
            kind = (i4 << 4) + self.address;
            if (cells3 == g_scanRoomInfoWork->cells[Pointer<DngRoom>(kind + 46416)->x + ((Member(DngRoom, y, uint32_t(kind + 46420)) + 1) << 4) + 1])
            {
                getRoomLinkInfoFrame->rooms[i3] = i4;
                i3++;
            }
        }
        if (!i3)
        {
            printf(0x29bef0, cells3, kind, i4, cells, cells2);
            n9 = 0;
        }
        while (turn(n9))
        {
            int fptosi2 = fptosi(Float(i3) * Float(rand()) / 2.1474836e+09f);
            if (fptosi2 < 0 || i3 < fptosi2)
                fptosi2 = 0;
            int n10 = (getRoomLinkInfoFrame->rooms[fptosi2] << 4) + self.address;
            SearchiDoPutArea(AddressOf(self, cells[0]), Pointer<DngRoom>(n10 + 46416)->x, Member(DngRoom, y, uint32_t(n10 + 46420)), Member(DngRoom, width, uint32_t(n10 + 46424)), Member(DngRoom, height, uint32_t(n10 + 46428)), vector);
            int n11 = 1;
            if (!CDungeonMap_CheckTreasureBox(self, vector, 20.0f))
                n11 = 0;
            if (!CDungeonMap_CheckAtra(self, vector, 20.0f))
                n11 = 0;
            if (CDungeonMap_CheckTrapCircle(self, vector, 20.0f))
                n11 = 0;
            if (n11)
            {
                if (CDungeonMap_SetTreasureBox(self, vector, world().dunNumber + 216, 1, 0) == -1)
                    return;
                self->roomLinks[0].boxCellX = (80.0f + vector->x) / 160.0f;
                self->roomLinks[0].boxCellZ = (80.0f + vector->z) / 160.0f;
                int cellZ = self->roomLinks[i].cellZ;
                self->cells[self->roomLinks[i].cellX + cellZ * 20].part = n6;
                int cellZ2 = self->roomLinks[i].cellZ;
                self->cells[self->roomLinks[i].cellX + cellZ2 * 20].word04 = 0;
                self->roomLinks[0].boxSet = 1;
                i++;
                n9 = 0;
            }
        }
    }

    // void CDungeonMap::BuildCharaSpecialParts(): the characters' special parts placed on the floor.
    DC_FUNCTION(0x1ca480, "BuildCharaSpecialParts__11CDungeonMapFv", void, CDungeonMap_BuildCharaSpecialParts, (Pointer<DngMap> self))
    {
        Frame<0x250> frame;
        Pointer<uint8_t> bytes(frame + 0x0);
        Pointer<int> value(frame + 0x50);
        World &w = world();
        if (w.dunNumber >= 6)
            return;
        int limitZone = w.dunStatus->limitZone;
        if (limitZone >= 0 && limitZone < 6)
        {
            if (limitZone != 1)
            {
                CDungeonMap_SetCharaDoor(self, limitZone);
                return;
            }
            fptosi(100.0f * Float(rand()) / 2.1474836e+09f) >= 50;
            CDungeonMap_SetCharaDoor(self, 0);
            return;
        }
        int fptosi2 = fptosi(100.0f * Float(rand()) / 2.1474836e+09f);
        if (!w.dunNumber && w.dunStatus->floor < 8)
            fptosi2 = 0;
        if (w.dunStatus->partySize >= 2 && fptosi2 >= 51)
        {
            int creatPartsList = CDungeonMap_CreatPartsList(self, value, 64, 0, -1);
            if (creatPartsList > 0)
            {
                Pointer<BuildCharaSpecialPartsFrame> buildCharaSpecialPartsFrame((fptosi(Float(creatPartsList) * Float(rand()) / 2.1474836e+09f) << 3) + bytes.address);
                int cells = buildCharaSpecialPartsFrame->cells[1];
                self->cells[buildCharaSpecialPartsFrame->cells[0] + cells * 20].part = 59;
            }
        }
        int fptosi3 = fptosi(100.0f * Float(rand()) / 2.1474836e+09f);
        Pointer<CDngStatusData> dunStatus = w.dunStatus;
        int floor2 = dunStatus->floor;
        int dunNumber = w.dunNumber;
        if (dunNumber == 5)
        {
            if (dunStatus->partySize >= 3 && fptosi3 < 10)
            {
                int creatPartsList = CDungeonMap_CreatPartsList(self, value, 64, 9, 12);
                if (creatPartsList > 0)
                {
                    Pointer<BuildCharaSpecialPartsFrame> buildCharaSpecialPartsFrame((fptosi(Float(creatPartsList) * Float(rand()) / 2.1474836e+09f) << 3) + bytes.address);
                    int cells = buildCharaSpecialPartsFrame->cells[1];
                    Pointer<DngCell> dngCell = AddressOf(self, cells[buildCharaSpecialPartsFrame->cells[0] + cells * 20]);
                    dngCell->part += 51;
                    return;
                }
            }
            if (w.dunStatus->partySize >= 4 && fptosi3 < 20)
            {
                int creatPartsList = CDungeonMap_CreatPartsList(self, value, 64, 9, 12);
                if (creatPartsList > 0)
                {
                    Pointer<BuildCharaSpecialPartsFrame> buildCharaSpecialPartsFrame((fptosi(Float(creatPartsList) * Float(rand()) / 2.1474836e+09f) << 3) + bytes.address);
                    int cells = buildCharaSpecialPartsFrame->cells[1];
                    Pointer<DngCell> dngCell = AddressOf(self, cells[buildCharaSpecialPartsFrame->cells[0] + cells * 20]);
                    dngCell->part += 55;
                    return;
                }
            }
            if (w.dunStatus->partySize >= 5 && fptosi3 < 30)
            {
                int creatPartsList = CDungeonMap_CreatPartsList(self, value, 64, 0, -1);
                if (creatPartsList > 0)
                {
                    Pointer<BuildCharaSpecialPartsFrame> buildCharaSpecialPartsFrame((fptosi(Float(creatPartsList) * Float(rand()) / 2.1474836e+09f) << 3) + bytes.address);
                    int cells = buildCharaSpecialPartsFrame->cells[1];
                    self->cells[buildCharaSpecialPartsFrame->cells[0] + cells * 20].part = 68;
                    return;
                }
            }
            if (w.dunStatus->partySize < 6)
                return;
            if (fptosi3 < 41)
                return;
            int creatPartsList = CDungeonMap_CreatPartsList(self, value, 64, 0, -1);
            if (creatPartsList <= 0)
                return;
            Pointer<BuildCharaSpecialPartsFrame> buildCharaSpecialPartsFrame((fptosi(Float(creatPartsList) * Float(rand()) / 2.1474836e+09f) << 3) + bytes.address);
            int cells = buildCharaSpecialPartsFrame->cells[1];
            self->cells[buildCharaSpecialPartsFrame->cells[0] + cells * 20].part = 69;
            return;
        }
        if (dunNumber == 4)
        {
            if (dunStatus->partySize >= 3 && fptosi3 < 10)
            {
                int creatPartsList = CDungeonMap_CreatPartsList(self, value, 64, 9, 12);
                if (creatPartsList > 0)
                {
                    Pointer<BuildCharaSpecialPartsFrame> buildCharaSpecialPartsFrame((fptosi(Float(creatPartsList) * Float(rand()) / 2.1474836e+09f) << 3) + bytes.address);
                    int cells = buildCharaSpecialPartsFrame->cells[1];
                    Pointer<DngCell> dngCell = AddressOf(self, cells[buildCharaSpecialPartsFrame->cells[0] + cells * 20]);
                    dngCell->part += 51;
                    return;
                }
            }
            if (w.dunStatus->partySize >= 4 && fptosi3 < 20)
            {
                int creatPartsList = CDungeonMap_CreatPartsList(self, value, 64, 9, 12);
                if (creatPartsList > 0)
                {
                    Pointer<BuildCharaSpecialPartsFrame> buildCharaSpecialPartsFrame((fptosi(Float(creatPartsList) * Float(rand()) / 2.1474836e+09f) << 3) + bytes.address);
                    int cells = buildCharaSpecialPartsFrame->cells[1];
                    Pointer<DngCell> dngCell = AddressOf(self, cells[buildCharaSpecialPartsFrame->cells[0] + cells * 20]);
                    dngCell->part += 55;
                    return;
                }
            }
            if (w.dunStatus->partySize >= 5 && fptosi3 < 30)
            {
                int creatPartsList = CDungeonMap_CreatPartsList(self, value, 64, 0, -1);
                if (creatPartsList > 0)
                {
                    Pointer<BuildCharaSpecialPartsFrame> buildCharaSpecialPartsFrame((fptosi(Float(creatPartsList) * Float(rand()) / 2.1474836e+09f) << 3) + bytes.address);
                    int cells = buildCharaSpecialPartsFrame->cells[1];
                    self->cells[buildCharaSpecialPartsFrame->cells[0] + cells * 20].part = 68;
                    return;
                }
            }
            if (w.dunStatus->partySize < 6)
                return;
            if (fptosi3 < 41)
                return;
            if (floor2 < 8)
                return;
            int creatPartsList = CDungeonMap_CreatPartsList(self, value, 64, 0, -1);
            if (creatPartsList <= 0)
                return;
            Pointer<BuildCharaSpecialPartsFrame> buildCharaSpecialPartsFrame((fptosi(Float(creatPartsList) * Float(rand()) / 2.1474836e+09f) << 3) + bytes.address);
            int cells = buildCharaSpecialPartsFrame->cells[1];
            self->cells[buildCharaSpecialPartsFrame->cells[0] + cells * 20].part = 69;
            return;
        }
        if (dunNumber == 3)
        {
            if (dunStatus->partySize >= 3 && fptosi3 < 20)
            {
                int creatPartsList = CDungeonMap_CreatPartsList(self, value, 64, 9, 12);
                if (creatPartsList > 0)
                {
                    Pointer<BuildCharaSpecialPartsFrame> buildCharaSpecialPartsFrame((fptosi(Float(creatPartsList) * Float(rand()) / 2.1474836e+09f) << 3) + bytes.address);
                    int cells = buildCharaSpecialPartsFrame->cells[1];
                    Pointer<DngCell> dngCell = AddressOf(self, cells[buildCharaSpecialPartsFrame->cells[0] + cells * 20]);
                    dngCell->part += 51;
                    return;
                }
            }
            if (w.dunStatus->partySize >= 4 && fptosi3 < 40)
            {
                int creatPartsList = CDungeonMap_CreatPartsList(self, value, 64, 9, 12);
                if (creatPartsList > 0)
                {
                    Pointer<BuildCharaSpecialPartsFrame> buildCharaSpecialPartsFrame((fptosi(Float(creatPartsList) * Float(rand()) / 2.1474836e+09f) << 3) + bytes.address);
                    int cells = buildCharaSpecialPartsFrame->cells[1];
                    Pointer<DngCell> dngCell = AddressOf(self, cells[buildCharaSpecialPartsFrame->cells[0] + cells * 20]);
                    dngCell->part += 55;
                    return;
                }
            }
            if (w.dunStatus->partySize < 5)
                return;
            if (fptosi3 < 40)
                return;
            if (floor2 < 9)
                return;
            int creatPartsList = CDungeonMap_CreatPartsList(self, value, 64, 0, -1);
            if (creatPartsList <= 0)
                return;
            Pointer<BuildCharaSpecialPartsFrame> buildCharaSpecialPartsFrame((fptosi(Float(creatPartsList) * Float(rand()) / 2.1474836e+09f) << 3) + bytes.address);
            int cells = buildCharaSpecialPartsFrame->cells[1];
            self->cells[buildCharaSpecialPartsFrame->cells[0] + cells * 20].part = 68;
            return;
        }
        if (dunNumber != 2)
        {
            if (dunNumber != 1)
                return;
            if (dunStatus->partySize < 3)
                return;
            if (fptosi3 < 11)
                return;
            if (floor2 < 9)
                return;
            int creatPartsList = CDungeonMap_CreatPartsList(self, value, 64, 9, 12);
            if (creatPartsList <= 0)
                return;
            Pointer<BuildCharaSpecialPartsFrame> buildCharaSpecialPartsFrame((fptosi(Float(creatPartsList) * Float(rand()) / 2.1474836e+09f) << 3) + bytes.address);
            int cells = buildCharaSpecialPartsFrame->cells[1];
            Pointer<DngCell> dngCell = AddressOf(self, cells[buildCharaSpecialPartsFrame->cells[0] + cells * 20]);
            dngCell->part += 51;
            return;
        }
        if (dunStatus->partySize >= 3 && fptosi3 < 40)
        {
            int creatPartsList = CDungeonMap_CreatPartsList(self, value, 64, 9, 12);
            if (creatPartsList > 0)
            {
                Pointer<BuildCharaSpecialPartsFrame> buildCharaSpecialPartsFrame((fptosi(Float(creatPartsList) * Float(rand()) / 2.1474836e+09f) << 3) + bytes.address);
                int cells = buildCharaSpecialPartsFrame->cells[1];
                Pointer<DngCell> dngCell = AddressOf(self, cells[buildCharaSpecialPartsFrame->cells[0] + cells * 20]);
                dngCell->part += 51;
                return;
            }
        }
        if (w.dunStatus->partySize < 4)
            return;
        if (fptosi3 < 40)
            return;
        if (floor2 < 9)
            return;
        int creatPartsList = CDungeonMap_CreatPartsList(self, value, 64, 9, 12);
        if (creatPartsList <= 0)
            return;
        Pointer<BuildCharaSpecialPartsFrame> buildCharaSpecialPartsFrame((fptosi(Float(creatPartsList) * Float(rand()) / 2.1474836e+09f) << 3) + bytes.address);
        int cells = buildCharaSpecialPartsFrame->cells[1];
        Pointer<DngCell> dngCell = AddressOf(self, cells[buildCharaSpecialPartsFrame->cells[0] + cells * 20]);
        dngCell->part += 55;
    }

    // int SearchiDoPutArea(MAPPARTS *, int, int, int, int, float *): a free area to put something in.
    DC_FUNCTION(0x1c03c0, "SearchiDoPutArea__FP8MAPPARTSiiiiPf", void, SearchiDoPutArea, (int a0, int a1, int a2, int a3, int a4, Pointer<FVector> a5))
    {
        Frame<0x2620> frame;
        Pointer<SearchiDoPutAreaFrame> searchiDoPutAreaFrame(frame + 0x0);
        Pointer<uint8_t> bytes(frame + 0x0);
        searchiDoPutAreaFrame->cells = a0;
        searchiDoPutAreaFrame->column = a1;
        searchiDoPutAreaFrame->row = a2;
        searchiDoPutAreaFrame->columns = a3;
        searchiDoPutAreaFrame->rows = a4;
        int i = 0;
        searchiDoPutAreaFrame->putTable = Pointer<PutAreaRecord>(Element(DunPrizeTables, putAreas, (ItemFreeAreaAll + world().dunNumber * 4).address));
        for (int row = searchiDoPutAreaFrame->row; turn(row < int(searchiDoPutAreaFrame->row + searchiDoPutAreaFrame->rows)); row++)
        {
            for (int column = searchiDoPutAreaFrame->column; turn(column < int(searchiDoPutAreaFrame->column + searchiDoPutAreaFrame->columns)); column++)
            {
                Pointer<DngCell> dngCell(searchiDoPutAreaFrame->cells + row * 320 + (column << 4));
                searchiDoPutAreaFrame->cellPart = dngCell->part;
                searchiDoPutAreaFrame->cellDirection = dngCell->word04;
                int i2 = 0;
                for (;;)
                {
                    int part = Pointer<PutAreaRecord>(searchiDoPutAreaFrame->putTable.address + i2 * 100)->part;
                    if (part == -1 || i >= 196)
                        break;
                    loopTurned();
                    if (searchiDoPutAreaFrame->cellPart == part)
                    {
                        for (int i3 = 0; turn(i3 < Pointer<PutAreaRecord>(i2 * 100 + searchiDoPutAreaFrame->putTable.address)->boxCount); i3++)
                        {
                            int i4 = Pointer<PutAreaRecord>(i2 * 100 + searchiDoPutAreaFrame->putTable.address)->direction + searchiDoPutAreaFrame->cellDirection;
                            if (i4 >= 4)
                                i4 -= 4;
                            Float f2 = 3.1415927f * (90.0f * Float(4 - i4)) / 180.0f;
                            Pointer<PutAreaRecord> putAreaRecord(i3 * 24 + (i2 * 100 + searchiDoPutAreaFrame->putTable.address));
                            searchiDoPutAreaFrame->cornerX[0] = 10.0f * putAreaRecord->boxes[0].x0;
                            searchiDoPutAreaFrame->cornerY[0] = 10.0f * putAreaRecord->boxes[0].y0;
                            searchiDoPutAreaFrame->cornerZ[0] = 10.0f * putAreaRecord->boxes[0].z0;
                            searchiDoPutAreaFrame->cornerX[3] = 10.0f * putAreaRecord->boxes[0].x1;
                            searchiDoPutAreaFrame->cornerY[3] = 10.0f * putAreaRecord->boxes[0].y1;
                            searchiDoPutAreaFrame->cornerZ[3] = 10.0f * putAreaRecord->boxes[0].z1;
                            searchiDoPutAreaFrame->cornerX[1] = searchiDoPutAreaFrame->cornerX[3];
                            searchiDoPutAreaFrame->cornerY[1] = searchiDoPutAreaFrame->cornerY[0];
                            searchiDoPutAreaFrame->cornerZ[1] = searchiDoPutAreaFrame->cornerZ[0];
                            searchiDoPutAreaFrame->cornerX[2] = searchiDoPutAreaFrame->cornerX[0];
                            searchiDoPutAreaFrame->cornerY[2] = searchiDoPutAreaFrame->cornerY[0];
                            searchiDoPutAreaFrame->cornerZ[2] = searchiDoPutAreaFrame->cornerZ[3];
                            for (int i5 = 0; turn(i5 < 4); i5++)
                            {
                                if (i < 196)
                                {
                                    searchiDoPutAreaFrame->cornerOffset = i5 << 2;
                                    Float sinf2 = sinf(f2);
                                    Float cornerZ = Pointer<SearchiDoPutAreaFrame>(searchiDoPutAreaFrame->cornerOffset + bytes.address)->cornerZ[0];
                                    Float cosf2 = cosf(f2);
                                    Float cornerX = Pointer<SearchiDoPutAreaFrame>(searchiDoPutAreaFrame->cornerOffset + bytes.address)->cornerX[0];
                                    searchiDoPutAreaFrame->pointOffset = i * 48;
                                    searchiDoPutAreaFrame->pointCorner = i5 * 12;
                                    int n = searchiDoPutAreaFrame->pointCorner + (searchiDoPutAreaFrame->pointOffset + bytes.address) + 304;
                                    Element(SearchiDoPutAreaFrame, points, uint32_t(n)) = -cornerZ * sinf2 - cornerX * cosf2;
                                    Float f3 = -cornerX * sinf(f2);
                                    Float cosf3 = cosf(f2);
                                    Pointer<SearchiDoPutAreaFrame> searchiDoPutAreaFrame2(searchiDoPutAreaFrame->pointCorner + (searchiDoPutAreaFrame->pointOffset + bytes.address));
                                    searchiDoPutAreaFrame2->points[2] = f3 + cornerZ * cosf3;
                                    Float f4 = Element(SearchiDoPutAreaFrame, points, uint32_t(n)) * -1.0f;
                                    Element(SearchiDoPutAreaFrame, points, uint32_t(n)) = f4;
                                    Element(SearchiDoPutAreaFrame, points, uint32_t(n)) = f4 + 160.0f * Float(column);
                                    searchiDoPutAreaFrame2->points[2] += 160.0f * Float(row);
                                    searchiDoPutAreaFrame2->points[1] = Pointer<SearchiDoPutAreaFrame>(searchiDoPutAreaFrame->cornerOffset + bytes.address)->cornerY[0];
                                }
                            }
                            i++;
                            if (i >= 196)
                                break;
                        }
                    }
                    i2++;
                }
            }
        }
        int fptosi2 = fptosi(Float(i) * Float(rand()) / 2.1474836e+09f);
        Float points = searchiDoPutAreaFrame->points[fptosi2 * 12];
        Float f2 = points;
        Float points2 = searchiDoPutAreaFrame->points[fptosi2 * 12 + 2];
        Float f3 = points2;
        for (int i2 = 1; turn(i2 < 4); i2++)
        {
            Float points3 = searchiDoPutAreaFrame->points[i2 * 3 + fptosi2 * 12];
            if (f2 > points3)
                f2 = points3;
            if (points < points3)
                points = points3;
            Float points4 = searchiDoPutAreaFrame->points[i2 * 3 + fptosi2 * 12 + 2];
            if (f3 > points4)
                f3 = points4;
            if (points2 < points4)
                points2 = points4;
        }
        a5->x = f2 + (points - f2) * Float(rand()) / 2.1474836e+09f;
        a5->y = searchiDoPutAreaFrame->points[fptosi2 * 12 + 1];
        a5->z = f3 + (points2 - f3) * Float(rand()) / 2.1474836e+09f;
        a5->w = 1.0f;
    }

    // int CDungeonEventMan::CheckCollisionDataHit(int): whether an event's collision is hit (dunCollision).
    DC_FUNCTION(0x1ccba0, "CheckCollisionDataHit__16CDungeonEventManFi", int, CDungeonEventMan_CheckCollisionDataHit, (int self, int a1))
    {
        Frame<0xa0> frame;
        Pointer<FVector> vector(frame + 0x90);
        Pointer<CDungeonEvent> event2 = Pointer<CDungeonEventData>(a1 * 64 + self + 4096)->event;
        int hitKind = event2->hitKind;
        int element = event2->element;
        if (hitKind != -1)
        {
            for (int i = 0; turn(i < 96); i++)
            {
                Pointer<CollisionEntry> dunCollision = world().dunCollision.as<CollisionEntry>();
                if (Pointer<CCollisionData>(dunCollision.address)->used[i] && hitKind == dunCollision[i].tagKind && (element == -1 || element == dunCollision[i].tagId))
                {
                    sceVu0CopyVector(vector, dunCollision.address + i * 160);
                    int n = self + a1 * 64;
                    if (DistVector2(vector, n + 4112) <= Pointer<CDungeonEventData>(a1 * 64 + self + 4096)->event->radius)
                        return n + 4096;
                }
            }
        }
        return 0;
    }

    // void CDungeonMap::DrawMiniMap(float *, float): the floor's mini map drawn (by the HUD's hook).
    DC_FUNCTION(0x1c3180, "DrawMiniMap__11CDungeonMapFPff", void, CDungeonMap_DrawMiniMap, (Pointer<DngCell> self, Pointer<FVector> a1, Float a2))
    {
        Frame<0x190> frame;
        Pointer<DrawMiniMapFrame> drawMiniMapFrame(frame + 0x0);
        Pointer<uint8_t> bytes(frame + 0x0);
        Pointer<IntRect> intRect(frame + 0x110);
        World &w = world();
        int minimapMode = w.dunStatus->minimapMode;
        if (minimapMode == 3)
            return;
        int n = *Pointer<uint8_t>(0x2a1fc2);
        *Pointer<uint16_t>(frame + 0x184) = *Pointer<uint16_t>(0x2a1fc0);
        drawMiniMapFrame->modeTable0[2] = n;
        int n2 = *Pointer<uint8_t>(0x2a1fc6);
        *Pointer<uint16_t>(frame + 0x188) = *Pointer<uint16_t>(0x2a1fc4);
        drawMiniMapFrame->modeTable1[2] = n2;
        int n3 = *Pointer<uint8_t>(0x2a1fca);
        *Pointer<uint16_t>(frame + 0x18c) = *Pointer<uint16_t>(0x2a1fc8);
        drawMiniMapFrame->modeTable2[2] = n3;
        drawMiniMapFrame->cellValue = Pointer<DrawMiniMapFrame>(minimapMode + bytes.address)->modeTable0[0];
        int modeTable1 = Pointer<DrawMiniMapFrame>(minimapMode + bytes.address)->modeTable1[0];
        int modeTable2 = Pointer<DrawMiniMapFrame>(minimapMode + bytes.address)->modeTable2[0];
        drawMiniMapFrame->savedMapReady = w.dunMapReady;
        drawMiniMapFrame->savedMasuisyou = w.equipMasuisyou;
        if (w.debugStatus.setting0C)
        {
            w.dunMapReady = 1;
            w.equipMasuisyou = 1;
        }
        int n4 = 0;
        if (!w.dunMapReady)
            n4 = 1;
        int texture2 = CTextureManager_GetTexture2(TexManager, 0x29be28 /* "minimap1" */, -1);
        int texture22 = CTextureManager_GetTexture2(TexManager, 0x29be38 /* "itempack" */, -1);
        int cellValue;
        for (int i = 0; turn(i < 20); i++)
        {
            for (int i2 = 0; turn(i2 < 20); i2++)
            {
                int cellMarks = Pointer<DngMap>(self.address)->cellMarks[i2 + i * 20];
                if (!n4 && !cellMarks)
                {
                    cellMarks = 1;
                    cellValue = drawMiniMapFrame->cellValue;
                }
                else
                    cellValue = modeTable1 & 255;
                int part = Pointer<DngCell>(((i2 + i * 20) << 4) + self.address + 40016)->part;
                if (part != -1 && cellMarks == 1)
                {
                    int n5 = Member(DngCell, word04, ((i2 + i * 20) << 4) + self.address + 40020) + Pointer<CDungeonParts>(part * 464 + self.address + 1168)->half000;
                    int i3 = n5 & 7;
                    if (n5 < 0 && i3)
                        i3 -= 8;
                    set2DSprite6(0, texture2, Rect((i2 << 4) + 380, (i << 4) + 64, 16, 16), Rect(i3 << 4, (n5 >> 3) << 4, 16, 16), cellValue, cellValue, cellValue, modeTable2);
                }
            }
        }
        a1->x *= 0.1f;
        a1->z *= 0.1f;
        *intRect = {88, 96, 12, 12};
        int fptosi2 = fptosi(8.0f + (64.0f + a1->z));
        Float f2 = 8.0f + (380.0f + a1->x);
        fptosi(f2);
        set2DSprite5(0, texture22, Rect(fptosi(f2), fptosi2, 12, 12), intRect, 7, 7, a2);
        for (int i = 0; turn(i < 3); i++)
        {
            if (Member(DngTrapCircle, active, i * 32 + self.address + 0x10ac0))
            {
                Float posX = Pointer<DngTrapCircle>(i * 32 + self.address + 0x10ab0)->posX;
                int fptosi3 = fptosi(0.1f * posX);
                Float posZ = Member(DngTrapCircle, posZ, i * 32 + self.address + 0x10ab8);
                int fptosi4 = fptosi(0.1f * posZ);
                int fptosi5 = fptosi((80.0f + posX) / 160.0f);
                int fptosi6 = fptosi((80.0f + posZ) / 160.0f);
                int cellMarks = Pointer<DngMap>(self.address)->cellMarks[fptosi5 + fptosi6 * 20];
                if (w.equipMasuisyou == 1)
                    cellMarks = 1;
                if (Pointer<DngCell>(((fptosi5 + fptosi6 * 20) << 4) + self.address + 40016)->part != -1 && cellMarks == 1)
                {
                    set2DSprite3(0, texture22, Rect(fptosi3 + 384, fptosi4 + 68, 8, 8), Rect(88, 112, 8, 8), modeTable2);
                }
            }
        }
        for (int i = 0; turn(i < 24); i++)
        {
            if (Pointer<DngTreasureBox>(i * 64 + self.address + 46688)->used && Member(DngTreasureBox, closed, i * 64 + self.address + 46724))
            {
                Float posX = Member(DngTreasureBox, posX, i * 64 + self.address + 46704);
                int fptosi3 = fptosi(0.1f * posX);
                Float posZ = Member(DngTreasureBox, posZ, i * 64 + self.address + 46712);
                int fptosi4 = fptosi(0.1f * posZ);
                int fptosi5 = fptosi((80.0f + posX) / 160.0f);
                int fptosi6 = fptosi((80.0f + posZ) / 160.0f);
                int cellMarks = Pointer<DngMap>(self.address)->cellMarks[fptosi5 + fptosi6 * 20];
                if (w.equipMasuisyou == 1)
                    cellMarks = 1;
                if (Pointer<DngCell>(((fptosi5 + fptosi6 * 20) << 4) + self.address + 40016)->part != -1 && cellMarks == 1)
                {
                    set2DSprite3(0, texture22, Rect(fptosi3 + 384, fptosi4 + 68, 8, 8), Rect(80, 96, 8, 8), modeTable2);
                }
            }
        }
        int i = 0;
        for (;;)
        {
            if (i >= 8)
            {
                w.dunMapReady = drawMiniMapFrame->savedMapReady;
                w.equipMasuisyou = drawMiniMapFrame->savedMasuisyou;
                return;
            }
            loopTurned();
            if (Member(DngAtlaBall, active, i * 32 + self.address + 48276))
            {
                Float posX = Pointer<DngAtlaBall>(i * 32 + self.address + 48256)->posX;
                int fptosi3 = fptosi(0.1f * posX);
                Float posZ = Member(DngAtlaBall, posZ, i * 32 + self.address + 48264);
                int fptosi4 = fptosi(0.1f * posZ);
                int fptosi5 = fptosi((80.0f + posX) / 160.0f);
                int fptosi6 = fptosi((80.0f + posZ) / 160.0f);
                int cellMarks = Pointer<DngMap>(self.address)->cellMarks[fptosi5 + fptosi6 * 20];
                if (w.equipMasuisyou == 1)
                    cellMarks = 1;
                if (Pointer<DngCell>(((fptosi5 + fptosi6 * 20) << 4) + self.address + 40016)->part != -1 && cellMarks == 1)
                {
                    set2DSprite3(0, texture22, Rect(fptosi3 + 384, fptosi4 + 68, 8, 8), Rect(72, 104, 8, 8), modeTable2);
                }
            }
            i++;
        }
    }

    // int CDungeonMap::SetCharaDoor(int): the doors near the character set.
    DC_FUNCTION(0x1cb230, "SetCharaDoor__11CDungeonMapFi", int, CDungeonMap_SetCharaDoor, (Pointer<DngMap> self, int a1))
    {
        Frame<0x230> frame;
        Pointer<uint8_t> bytes(frame + 0x0);
        Pointer<int> value(frame + 0x30);
        if (uint32_t(a1) >= 6)
            return 0;
        jumpTable();
        switch (a1)
        {
        case 0:
        {
            if (world().dunStatus->partySize < 2)
                return 0;
            int creatPartsList = CDungeonMap_CreatPartsList(self, value, 64, 0, -1);
            if (creatPartsList <= 0)
                return creatPartsList;
            Pointer<SetCharaDoorFrame> setCharaDoorFrame((fptosi(Float(creatPartsList) * Float(rand()) / 2.1474836e+09f) << 3) + bytes.address);
            int cells = setCharaDoorFrame->cells[1];
            self->cells[setCharaDoorFrame->cells[0] + cells * 20].part = 59;
            return creatPartsList;
        }
        case 1:
        {
            int creatPartsList = CDungeonMap_CreatPartsList(self, value, 64, 9, 12);
            if (creatPartsList <= 0)
                return creatPartsList;
            Pointer<SetCharaDoorFrame> setCharaDoorFrame((fptosi(Float(creatPartsList) * Float(rand()) / 2.1474836e+09f) << 3) + bytes.address);
            int cells = setCharaDoorFrame->cells[1];
            Pointer<DngCell> dngCell = AddressOf(self, cells[setCharaDoorFrame->cells[0] + cells * 20]);
            dngCell->part += 46;
            return creatPartsList;
        }
        case 2:
        {
            int creatPartsList = CDungeonMap_CreatPartsList(self, value, 64, 9, 12);
            if (creatPartsList <= 0)
                return creatPartsList;
            Pointer<SetCharaDoorFrame> setCharaDoorFrame((fptosi(Float(creatPartsList) * Float(rand()) / 2.1474836e+09f) << 3) + bytes.address);
            int cells = setCharaDoorFrame->cells[1];
            Pointer<DngCell> dngCell = AddressOf(self, cells[setCharaDoorFrame->cells[0] + cells * 20]);
            dngCell->part += 51;
            return creatPartsList;
        }
        case 3:
        {
            int creatPartsList = CDungeonMap_CreatPartsList(self, value, 64, 9, 12);
            if (creatPartsList <= 0)
                return creatPartsList;
            Pointer<SetCharaDoorFrame> setCharaDoorFrame((fptosi(Float(creatPartsList) * Float(rand()) / 2.1474836e+09f) << 3) + bytes.address);
            int cells = setCharaDoorFrame->cells[1];
            Pointer<DngCell> dngCell = AddressOf(self, cells[setCharaDoorFrame->cells[0] + cells * 20]);
            dngCell->part += 55;
            return creatPartsList;
        }
        case 4:
        {
            int creatPartsList = CDungeonMap_CreatPartsList(self, value, 64, 0, -1);
            if (creatPartsList <= 0)
                return creatPartsList;
            Pointer<SetCharaDoorFrame> setCharaDoorFrame((fptosi(Float(creatPartsList) * Float(rand()) / 2.1474836e+09f) << 3) + bytes.address);
            int cells = setCharaDoorFrame->cells[1];
            self->cells[setCharaDoorFrame->cells[0] + cells * 20].part = 68;
            return creatPartsList;
        }
        default:
        {
            int creatPartsList = CDungeonMap_CreatPartsList(self, value, 64, 0, -1);
            if (creatPartsList <= 0)
                return creatPartsList;
            Pointer<SetCharaDoorFrame> setCharaDoorFrame((fptosi(Float(creatPartsList) * Float(rand()) / 2.1474836e+09f) << 3) + bytes.address);
            int cells = setCharaDoorFrame->cells[1];
            self->cells[setCharaDoorFrame->cells[0] + cells * 20].part = 69;
            return creatPartsList;
        }
        }
    }

    // CDungeonMap::DrawNPCDraw(): it calls sceVu0CopyVector, CTextureManager::ReloadTexture, CCharacter::TextureAnime.
    DC_FUNCTION(0x1c1f80, "DrawNPCDraw__11CDungeonMapFv", void, CDungeonMap_DrawNPCDraw, (int self))
    {
        Frame<0x90> frame;
        Pointer<FVector> vector(frame + 0x70);
        Pointer<FVector> vector2(frame + 0x80);
        for (int i = 0; turn(i < 4); i++)
        {
            for (int i2 = 0; turn(i2 < int(Member(DngNpc, drawCount, uint32_t(i * 4912 + self + 53520)))); i2++)
            {
                if (!Member(DngNpc, chara.rootFrame, uint32_t(i * 4912 + self + 48812)))
                    break;
                int n = i * 4912 + self + (i2 << 4) + 53200;
                sceVu0CopyVector(vector, n);
                sceVu0CopyVector(vector2, n);
                vector->x += Member(DngNpc, place.x, uint32_t(i * 4912 + self + 53152));
                vector->y += Member(DngNpc, place.y, uint32_t(i * 4912 + self + 53156));
                vector->z += Member(DngNpc, place.z, uint32_t(i * 4912 + self + 53160));
                vector->w = 1.0f;
                callAt<void>(Member(CCharacter, vtable, uint32_t(i * 4912 + self + 48784))->setPositionPtr, i * 4912 + self + 48624, vector);
                int drawDirs = Member(DngNpc, drawDirs[0], uint32_t(i2 * 4 + (i * 4912 + self) + 53456));
                if (drawDirs >= 4)
                    drawDirs -= 3;
                if (drawDirs == 3)
                    drawDirs = -1;
                Float f2 = 3.1415927f * (-90.0f * Float(drawDirs)) / 180.0f + Member(DngNpc, turn.y, uint32_t(i * 4912 + self + 53172));
                if (f2 > 3.1415927f)
                    f2 -= 6.2831855f;
                if (f2 < -3.1415927f)
                    f2 += 6.2831855f;
                callAt<void>(Member(CCharacter, vtable, uint32_t(i * 4912 + self + 48784))->setRotationXyz, i * 4912 + self + 48624, Float(0.0f), Float(f2), Float(0.0f));
                CTextureManager_ReloadTexture(TexManager, 0, i + 64);
                CCharacter_TextureAnime(i * 4912 + self + 48624, i + 64);
                callAt<void>(Member(CCharacter, vtable, uint32_t(i * 4912 + self + 48784))->draw, i * 4912 + self + 48624);
            }
        }
    }

    // CDungeonMap::StepNPC(): a leaf (no calls).
    DC_FUNCTION(0x1c21f0, "StepNPC__11CDungeonMapFv", void, CDungeonMap_StepNPC, (int self))
    {
        for (int i = 0; turn(i < 4); i++)
        {
            if (Member(DngNpc, setUp, uint32_t(i * 4912 + self + 53188)) && Member(DngNpc, on, uint32_t(i * 4912 + self + 53192)) && Member(DngNpc, chara.rootFrame, uint32_t(i * 4912 + self + 48812)) && Member(DngNpc, word11DC, uint32_t(i * 4912 + self + 53196)) != 0xffffffff)
                callAt<void>(Member(DngNpc, chara.vtable, uint32_t(i * 4912 + self + 48784))->step, i * 4912 + self + 48624, i * 4912 + self);
        }
    }

    // CDungeonMap::NPCSetMotion(int, int): a leaf (no calls).
    DC_FUNCTION(0x1c22b0, "NPCSetMotion__11CDungeonMapFii", void, CDungeonMap_NPCSetMotion, (int self, int a1, int a2))
    {
        Member(DngNpc, chara.motionNo, uint32_t(a1 * 4912 + self + 51800)) = a2;
        Member(DngNpc, chara.motionFlags, uint32_t(a1 * 4912 + self + 51796)) = 0;
        Member(DngNpc, chara.motionOverride, uint32_t(a1 * 4912 + self + 51792)) = -1.0f;
    }

    // CDungeonMap::NPCSetMotion(int, int, float, int): a leaf (no calls).
    DC_FUNCTION(0x1c22f0, "NPCSetMotion__11CDungeonMapFiifi", void, CDungeonMap_NPCSetMotion2, (int self, int a1, int a2, Float a3, int a4))
    {
        Member(DngNpc, chara.motionNo, uint32_t(a1 * 4912 + self + 51800)) = a2;
        Member(DngNpc, chara.motionFlags, uint32_t(a1 * 4912 + self + 51796)) = a4;
        Member(DngNpc, chara.motionOverride, uint32_t(a1 * 4912 + self + 51792)) = -1.0f;
        Member(DngNpc, chara.motionOverride, uint32_t(a1 * 4912 + self + 51792)) = a3;
    }

    // CDungeonMap::GetFrameSearch(char *): it calls CDungeonParts::GetSearchFrame.
    DC_FUNCTION(0x1c2330, "GetFrameSearch__11CDungeonMapFPc", int, CDungeonMap_GetFrameSearch, (int self, int a1))
    {
        for (int i = 0; turn(i < 72); i++)
        {
            int searchFrame = CDungeonParts_GetSearchFrame(self + i * 464 + 1168, a1);
            if (searchFrame)
                return searchFrame;
        }
        return 0;
    }

    // CDungeonMap::DrawMapFreeStyle(): it calls CDungeonMap::ClearNPC_Cash, CDungeonParts::Draw,
    // CDungeonMap::ReservNPC_Draw.
    DC_FUNCTION(0x1c23c0, "DrawMapFreeStyle__11CDungeonMapFv", void, CDungeonMap_DrawMapFreeStyle, (Pointer<CDungeonParts> self))
    {
        CDungeonMap_ClearNPC_Cash(self);
        for (int i = 0; turn(self->subFrames[i * 116 + 292]); i++)
        {
            Member(CDungeonParts, posX, i * 464 + self.address + 1408) = 0.0f;
            Member(CDungeonParts, posY, i * 464 + self.address + 1412) = 0.0f;
            Member(CDungeonParts, posZ, i * 464 + self.address + 1416) = 0.0f;
            Member(CDungeonParts, posW, i * 464 + self.address + 1420) = 1.0f;
            Member(CDungeonParts, turns, i * 464 + self.address + 1424) = 0;
            CDungeonParts_Draw(i * 464 + self.address + 1168);
            for (int i2 = 0; turn(i2 < 4); i2++)
            {
                if (Member(DngNpc, word11D0, i2 * 4912 + self.address + 53184) == i)
                    CDungeonMap_ReservNPC_Draw(self, i2, 0.0f, 0.0f, 0.0f, 0);
            }
        }
    }

    // CDungeonMap::DrawMapCalc(int): it calls CDungeonParts::DrawCalc.
    DC_FUNCTION(0x1c24c0, "DrawMapCalc__11CDungeonMapFi", void, CDungeonMap_DrawMapCalc, (Pointer<CDungeonParts> self, int a1))
    {
        if (a1 != 1)
        {
            for (int i = 0; turn(self->subFrames[i * 116 + 292]); i++)
                CDungeonParts_DrawCalc(self.address + i * 464 + 1168, 0, 0, 0, a1);
            return;
        }
        for (int i = 0; turn(i < 20); i++)
        {
            for (int i2 = 0; turn(i2 < 20); i2++)
            {
                int part = Pointer<DngCell>(((i2 + i * 20) << 4) + self.address + 40016)->part;
                if (part != -1)
                {
                    Member(CDungeonParts, turns, self.address + part * 464 + 1424) = Member(DngCell, word04, ((i2 + i * 20) << 4) + self.address + 40020);
                    int part2 = Pointer<DngCell>(((i2 + i * 20) << 4) + self.address + 40016)->part;
                    Member(CDungeonParts, posX, self.address + part2 * 464 + 1408) = 160.0f * Float(i2);
                    Member(CDungeonParts, posY, self.address + part2 * 464 + 1412) = 0.0f;
                    Member(CDungeonParts, posZ, self.address + part2 * 464 + 1416) = 160.0f * Float(i);
                    Member(CDungeonParts, posW, self.address + part2 * 464 + 1420) = 1.0f;
                    int part3 = Pointer<DngCell>(((i2 + i * 20) << 4) + self.address + 40016)->part;
                    CDungeonParts_DrawCalc(self.address + part3 * 464 + 1168, i2, i, Member(DngCell, word04, ((i2 + i * 20) << 4) + self.address + 40020), a1);
                }
            }
        }
    }

    // CDungeonMap::DrawBGModel(CCamera *): it calls CCamera::GetPos, CFrame::SetPosition, MGDraw.
    DC_FUNCTION(0x1c2fc0, "DrawBGModel__11CDungeonMapFP7CCamera", void, CDungeonMap_DrawBGModel, (Pointer<DngMap> self, int a1))
    {
        Frame<0x50> frame;
        Pointer<FVector> vector(frame + 0x40);
        CCamera_GetPos(a1, vector);
        vector->y = 0.0f;
        for (int i = 0; turn(i < 6); i++)
        {
            int bgModels = self->bgModels[i];
            if (bgModels)
            {
                CFrame_SetPosition(bgModels, vector);
                MGDraw(self->bgModels[i]);
            }
        }
    }

    // CDungeonMap::DrawDummyModel(CCamera *): it calls CCamera::GetPos, DistVector, CFrame::SetPosition, MGDraw.
    DC_FUNCTION(0x1c3060, "DrawDummyModel__11CDungeonMapFP7CCamera", void, CDungeonMap_DrawDummyModel, (Pointer<DngMap> self, int a1))
    {
        Frame<0x60> frame;
        Pointer<FVector> vector(frame + 0x50);
        if (!self->dummyCount)
            return;
        CCamera_GetPos(a1, vector);
        for (int i = 0; turn(i < self->dummyCount); i++)
        {
            if (self->dummyModels[int(self->dummyKinds[i])])
            {
                int n = int(AddressOf(self, dummyPlaces[i]).address);
                Float distVector2 = DistVector2(n, vector);
                if (distVector2 < 160.0f * (1.0f + self->viewLevel))
                {
                    CFrame_SetPosition(self->dummyModels[int(self->dummyKinds[i])], n);
                    MGDraw(self->dummyModels[int(self->dummyKinds[i])]);
                }
            }
        }
    }

    // CDungeonMap::checkMask(float, float): it calls fptosi.
    DC_FUNCTION(0x1c39c0, "checkMask__11CDungeonMapFff", void, CDungeonMap_checkMask, (Pointer<DngRoom> self, Float a1, Float a2))
    {
        int n = -1;
        int fptosi2 = fptosi((80.0f + a1) / 160.0f);
        int fptosi3 = fptosi((80.0f + a2) / 160.0f);
        for (int i = 0; turn(i < Pointer<DngMap>(self.address)->roomCount); i++)
        {
            int x4 = Pointer<DngRoom>(i * 16 + self.address + 46416)->x;
            if (fptosi2 >= x4 && fptosi2 < x4 + Member(DngRoom, width, i * 16 + self.address + 46424))
            {
                int y4 = Member(DngRoom, y, i * 16 + self.address + 46420);
                if (fptosi3 >= y4 && fptosi3 < y4 + Member(DngRoom, height, i * 16 + self.address + 46428))
                    n = i;
            }
        }
        if (n != -1 && !Pointer<DngMap>(self.address)->roomsSeen[n] && Member(DngRoom, width, n * 16 + self.address + 46424))
        {
            Pointer<DngMap>(self.address)->roomsSeen[n] = 1;
            for (int y4 = Member(DngRoom, y, n * 16 + self.address + 46420); turn(y4 < int(Member(DngRoom, y, n * 16 + self.address + 46420) + Member(DngRoom, height, n * 16 + self.address + 46428))); y4++)
            {
                for (int x4 = Pointer<DngRoom>(n * 16 + self.address + 46416)->x; turn(x4 < Pointer<DngRoom>(n * 16 + self.address + 46416)->x + Member(DngRoom, width, n * 16 + self.address + 46424)); x4++)
                    Pointer<DngMap>(self.address)->cellMarks[x4 + y4 * 20] = 1;
            }
        }
        Pointer<DngMap>(self.address)->cellMarks[fptosi2 + fptosi3 * 20] = 1;
    }

    // CDungeonMap::FlushCheckMask(): a leaf (no calls).
    DC_FUNCTION(0x1c3c00, "FlushCheckMask__11CDungeonMapFv", void, CDungeonMap_FlushCheckMask, (Pointer<DngMap> self))
    {
        for (int i = 0; turn(i < 400); i++)
            self->cellMarks[i] = 0;
        for (int i = 0; turn(i < 16); i++)
            self->roomsSeen[i] = 0;
        for (int i = 0; turn(i < 400); i++)
        {
            if (self->cells[i].part == 30)
                self->cellMarks[i] = 1;
        }
    }

    // CDungeonMap::DrawFireFreeStyle(CFrameVu1 *, CCameraFollow *): it calls sceVu0CopyVector, CCamera::GetPos,
    // sceVu0ScaleVectorXYZ, CTextureManager::GetTexture, CFireOmni::SetTexture, CFireOmni::FireCreate, sinf, cosf and
    // others.
    DC_FUNCTION(0x1c3cc0, "DrawFireFreeStyle__11CDungeonMapFP9CFrameVu1P13CCameraFollow", void, CDungeonMap_DrawFireFreeStyle, (Pointer<CDungeonParts> self, int a1, int a2))
    {
        Frame<0x100> frame;
        Pointer<FVector> vector(frame + 0xa0);
        Pointer<FVector> vector2(frame + 0xb0);
        Pointer<FVector> vector3(frame + 0xc0);
        Pointer<FVector> vector4(frame + 0xd0);
        Pointer<FVector> vector5(frame + 0xe0);
        Pointer<Float> value(frame + 0xf8);
        Pointer<Float> value2(frame + 0xfc);
        sceVu0CopyVector(vector5, a1 + 544);
        CCamera_GetPos(a2, vector3);
        sceVu0ScaleVectorXYZ(vector3, vector3, 0.1f);
        int texture2 = CTextureManager_GetTexture2(TexManager, 0x29be48 /* "lightling" */, -1);
        CFireOmni_SetTexture(AddressOf(self, points[3]), texture2, CTextureManager_GetTexture2(TexManager, 0x29be58 /* "blender" */, -1));
        CFireOmni_FireCreate(AddressOf(self, points[3]));
        Float f2 = 16000.0f;
        Float x4;
        Float z;
        for (int i = 0; turn(self->subFrames[i * 116 + 292]); i++)
        {
            sceVu0CopyVector(vector2, self.address + i * 464 + 1440);
            for (int i2 = 0; turn(i2 < int16_t(*Pointer<uint16_t>(i * 464 + self.address + 1186))); i2++)
            {
                *vector = {self->points[i * 29 + i2 + 73].x, self->points[i * 29 + i2 + 73].y, self->points[i * 29 + i2 + 73].z, 1.0f};
                int pointKinds = Pointer<CDungeonParts>(i2 + i * 464 + self.address)->pointKinds[1168];
                Float subTurns = self->subTurns[i * 116 + 292];
                if (0.0f == subTurns)
                {
                    x4 = vector->x;
                    z = vector->z;
                }
                else
                {
                    Float f3 = 3.1415927f * (90.0f * (4.0f - subTurns)) / 180.0f;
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
                vector->x = vector2->x / 10.0f + x4;
                vector->y += vector2->y / 10.0f;
                Float f3 = vector2->z / 10.0f + z;
                vector->z = f3;
                Float y4 = vector->y;
                Pointer<DngMap>(self.address)->fireX = 10.0f * vector->x;
                Pointer<DngMap>(self.address)->fireY = 10.0f * y4;
                Pointer<DngMap>(self.address)->fireZ = 10.0f * f3;
                Pointer<DngMap>(self.address)->fireW = 1.0f;
                CFireOmni_DrawFire(AddressOf(self, points[3]), 1, 1, a2, vector5, 1.0f, pointKinds, 15.0f);
                Float distVector2 = DistVector2(vector3, vector);
                if (f2 >= distVector2)
                {
                    f2 = distVector2;
                    sceVu0CopyVector(vector4, vector);
                    sceVu0ScaleVectorXYZ(vector4, vector4, 10.0f);
                }
            }
        }
        if (f2 <= 30.0f)
        {
            SndGetVolPan(value, value2, vector4, 10.0f, 500.0f);
            SndSetSeVolf(53, *value, 0);
            SndSetSePanf(53, *value2, 0);
        }
        else
            SndSetSeVol(53, 0, 0);
    }

    // copyMapInfo(BUILD_MAP_INFO *, BUILD_MAP_INFO *): a leaf (no calls).
    DC_FUNCTION(0x1c6130, "copyMapInfo__FP14BUILD_MAP_INFOP14BUILD_MAP_INFO", void, copyMapInfo, (Pointer<BuildMapCell> a0, Pointer<BuildMapCell> a1))
    {
        for (int i = 0; turn(i < 400); i++)
        {
            a0[i].kind = a1[i].kind;
            for (int i2 = 0; turn(i2 < 16); i2++)
                a0->rooms[i * 19 + i2] = a1->rooms[i2 + i * 19];
            a0[i].flags = a1[i].flags;
        }
    }

    // joinRoom(int, int): it calls copyMapInfo.
    DC_FUNCTION(0x1c61c0, "joinRoom__Fii", void, joinRoom, (int a0, int a1))
    {
        int i = 0;
        copyMapInfo(g_buildMapWork, g_buildMapDat);
        int x4 = g_roomStack[a0].x;
        int x5 = g_roomStack[a1].x;
        int n = x4 - x5;
        int z = g_roomStack[a0].z;
        int z2 = g_roomStack[a1].z;
        int n2 = z - z2;
        int n3;
        if (n2 * n2 < n * n)
        {
            if (n < 0)
                n3 = 2;
            else
                n3 = 4;
        }
        else if (n2 < 0)
            n3 = 8;
        else
            n3 = 1;
        int i2 = 0;
        int n4 = 0;
        if (n3 != 4)
        {
            if (n3 != 2)
            {
                if (n3 != 8)
                {
                    if (n3 == 1)
                    {
                        i = x4 + (g_roomStack[a0].width >> 1);
                        i2 = z - 1;
                        int n5 = (i + (i2 + 1) * 20) * 76;
                        Member(BuildMapCell, flags, uint32_t(n5 + AddressOf(g_buildMapWork, flags).address)) |= 4;
                        Element(BuildMapCell, rooms, uint32_t(a0 * 4 + (n5 + AddressOf(g_buildMapWork, rooms[0]).address))) = 1;
                        n4 = z - (z2 + g_roomStack[a1].depth);
                    }
                }
                else
                {
                    i = x4 + (g_roomStack[a0].width >> 1);
                    i2 = z + g_roomStack[a0].depth;
                    int n5 = (i + (i2 - 1) * 20) * 76;
                    Member(BuildMapCell, flags, uint32_t(n5 + AddressOf(g_buildMapWork, flags).address)) |= 4;
                    Element(BuildMapCell, rooms, uint32_t(a0 * 4 + (n5 + AddressOf(g_buildMapWork, rooms[0]).address))) = 1;
                    n4 = z2 - i2;
                }
            }
            else
            {
                i = x4 + g_roomStack[a0].width;
                i2 = z + (g_roomStack[a0].depth >> 1);
                int n5 = (i + i2 * 20) * 76;
                Member(BuildMapCell, flags, uint32_t(n5 + AddressOf(g_buildMapDat + 399, flags).address)) |= 4;
                *Pointer<uint32_t>(a0 * 4 + (n5 + AddressOf(g_buildMapDat + 399, rooms[0]).address)) = 1;
                n4 = x5 - i;
            }
        }
        else
        {
            i = x4 - 1;
            i2 = z + (g_roomStack[a0].depth >> 1);
            int n5 = (i + i2 * 20) * 76;
            Member(BuildMapCell, flags, uint32_t(n5 + AddressOf(g_buildMapWork + 1, flags).address)) |= 4;
            *Pointer<uint32_t>(a0 * 4 + (n5 + AddressOf(g_buildMapWork + 1, rooms[0]).address)) = 1;
            n4 = x4 - (x5 + g_roomStack[a1].width);
        }
        int n5 = x5 + (g_roomStack[a1].width >> 1);
        int depth2 = g_roomStack[a1].depth;
        int n6 = z2 + (depth2 >> 1);
        int i3 = (n4 >> 1) + 1;
        if (z == z2 + depth2 && (n3 == 1 || n3 == 8) && i3 < 2)
            i3 = 2;
        if (z2 == z + g_roomStack[a0].depth && (n3 == 1 || n3 == 8) && i3 < 2)
            i3 = 2;
        int n7 = 0;
        int n8;
        int n9;
        for (;;)
        {
            if (n7)
            {
                copyMapInfo(g_buildMapDat, g_buildMapWork);
                return;
            }
            loopTurned();
            if (i3)
            {
                int n10 = (i + i2 * 20) * 76;
                if (Pointer<BuildMapCell>(n10 + g_buildMapWork.address)->kind == 0xffffffff)
                {
                    Pointer<BuildMapCell>(n10 + g_buildMapWork.address)->kind = a0;
                    Element(BuildMapCell, rooms, uint32_t(a0 * 4 + (n10 + AddressOf(g_buildMapWork, rooms[0]).address))) = 1;
                    Member(BuildMapCell, flags, uint32_t(n10 + AddressOf(g_buildMapWork, flags).address)) |= 2;
                    i3--;
                    if (i3)
                    {
                        if (n3 != 4)
                        {
                            if (n3 != 2)
                            {
                                if (n3 != 8)
                                {
                                    if (n3 == 1)
                                        i2--;
                                }
                                else
                                    i2++;
                            }
                            else
                                i++;
                        }
                        else
                            i--;
                    }
                }
                else
                {
                    int flags = Member(BuildMapCell, flags, uint32_t(n10 + AddressOf(g_buildMapWork, flags).address));
                    if ((flags & 1) == 1)
                    {
                        Member(BuildMapCell, flags, uint32_t(n10 + AddressOf(g_buildMapWork, flags).address)) = flags | 4;
                        Element(BuildMapCell, rooms, uint32_t(a0 * 4 + (n10 + AddressOf(g_buildMapWork, rooms[0]).address))) = 1;
                    }
                    else
                        Element(BuildMapCell, rooms, uint32_t(a0 * 4 + (n10 + AddressOf(g_buildMapWork, rooms[0]).address))) = 1;
                    n7 = 1;
                }
            }
            else
            {
                if (n3 != 4 && n3 != 2)
                {
                    if (n3 == 8 || n3 == 1)
                    {
                        int i4 = n5 - i;
                        if (i4 < 0)
                        {
                            i4 = 0 - i4;
                            n8 = -1;
                        }
                        else
                            n8 = 1;
                        for (int i5 = 0; turn(i5 < i4); i5++)
                        {
                            i += n8;
                            int n10 = (i + i2 * 20) * 76;
                            if (Pointer<BuildMapCell>(n10 + g_buildMapWork.address)->kind == 0xffffffff)
                            {
                                Pointer<BuildMapCell>(n10 + g_buildMapWork.address)->kind = a0;
                                Element(BuildMapCell, rooms, uint32_t(a0 * 4 + (n10 + AddressOf(g_buildMapWork, rooms[0]).address))) = 1;
                                Member(BuildMapCell, flags, uint32_t(n10 + AddressOf(g_buildMapWork, flags).address)) |= 2;
                            }
                            else
                            {
                                int flags = Member(BuildMapCell, flags, uint32_t(n10 + AddressOf(g_buildMapWork, flags).address));
                                if ((flags & 1) == 1)
                                {
                                    Member(BuildMapCell, flags, uint32_t(n10 + AddressOf(g_buildMapWork, flags).address)) = flags | 4;
                                    Element(BuildMapCell, rooms, uint32_t(a0 * 4 + (n10 + AddressOf(g_buildMapWork, rooms[0]).address))) = 1;
                                }
                                else
                                    Element(BuildMapCell, rooms, uint32_t(a0 * 4 + (n10 + AddressOf(g_buildMapWork, rooms[0]).address))) = 1;
                                n7 = 1;
                            }
                        }
                    }
                }
                else
                {
                    int i4 = n6 - i2;
                    if (i4 < 0)
                    {
                        i4 = 0 - i4;
                        n9 = -1;
                    }
                    else
                        n9 = 1;
                    for (int i5 = 0; turn(i5 < i4); i5++)
                    {
                        i2 += n9;
                        int n10 = (i + i2 * 20) * 76;
                        if (Pointer<BuildMapCell>(n10 + g_buildMapWork.address)->kind == 0xffffffff)
                        {
                            Pointer<BuildMapCell>(n10 + g_buildMapWork.address)->kind = a0;
                            Element(BuildMapCell, rooms, uint32_t(a0 * 4 + (n10 + AddressOf(g_buildMapWork, rooms[0]).address))) = 1;
                            Member(BuildMapCell, flags, uint32_t(n10 + AddressOf(g_buildMapWork, flags).address)) |= 2;
                        }
                        else
                        {
                            int flags = Member(BuildMapCell, flags, uint32_t(n10 + AddressOf(g_buildMapWork, flags).address));
                            if ((flags & 1) == 1)
                            {
                                Member(BuildMapCell, flags, uint32_t(n10 + AddressOf(g_buildMapWork, flags).address)) = flags | 4;
                                Element(BuildMapCell, rooms, uint32_t(a0 * 4 + (n10 + AddressOf(g_buildMapWork, rooms[0]).address))) = 1;
                            }
                            else
                                Element(BuildMapCell, rooms, uint32_t(a0 * 4 + (n10 + AddressOf(g_buildMapWork, rooms[0]).address))) = 1;
                            n7 = 1;
                        }
                    }
                }
                if (n3 != 4)
                {
                    if (n3 != 2)
                    {
                        if (n3 != 8)
                        {
                            if (n3 == 1)
                                i2--;
                        }
                        else
                            i2++;
                    }
                    else
                        i++;
                }
                else
                    i--;
                i3 = 999;
            }
        }
    }

    // setUnderDungeonStart(): it calls rand, fptosi, printf.
    DC_FUNCTION(0x1c72a0, "setUnderDungeonStart__Fv", void, setUnderDungeonStart, ())
    {
        Frame<0x230> frame;
        Pointer<uint32_t> values(frame + 0x50);
        int i = 0;
        for (int i2 = 0; turn(i2 < 120); i2++)
            values[i2] = -1;
        for (int i2 = 0; turn(i2 < 20); i2++)
        {
            for (int i3 = 0; turn(i3 < 20); i3++)
            {
                if ((g_buildMapDat[i3 + i2 * 20].flags & 21) == 1 && i < 60)
                {
                    *Pointer<uint32_t>(i * 8 + (frame + 0) + 80) = i3;
                    *Pointer<uint32_t>(i * 8 + (frame + 0) + 84) = i2;
                    i++;
                }
            }
        }
        int n = 1;
        int i2 = 0;
        while (turn(n))
        {
            int fptosi2 = fptosi(Float(i) * Float(rand()) / 2.1474836e+09f);
            printf(0x29be60 /* "[s]%d\n" */, fptosi2);
            int n2 = *Pointer<uint32_t>(fptosi2 * 8 + (frame + 0) + 80);
            int n3 = *Pointer<uint32_t>(fptosi2 * 8 + (frame + 0) + 84);
            if (!g_buildMapDat[n2 + (n3 - 1) * 20].flags)
            {
                int n4 = (n2 + n3 * 20) * 76;
                if ((Member(BuildMapCell, flags, uint32_t(n4 + AddressOf(g_buildMapDat + 1, flags).address)) & 5) == 1 && (Member(BuildMapCell, flags, uint32_t(n4 + AddressOf(g_scanRoomInfoWork, cells[255]).address)) & 5) == 1)
                {
                    Member(BuildMapCell, flags, uint32_t(n4 + AddressOf(g_buildMapDat, flags).address)) = 513;
                    Pointer<BuildMapCell>(n4 + g_buildMapDat.address)->kind = 36;
                    Member(BuildMapCell, word04, uint32_t(n4 + AddressOf(g_buildMapDat, word04).address)) = 0;
                    n = 0;
                }
            }
            i2++;
            if (i2 >= 5000)
                n = 0;
        }
        if (n)
            return;
        printf(0x29be70 /* "safeNum = %d, escapeCnt = %d\n" */, i, i2);
    }

    // setStair(): it calls rand, fptosi, printf.
    DC_FUNCTION(0x1c7530, "setStair__Fv", void, setStair, ())
    {
        Frame<0x200> frame;
        Pointer<SetStairFrame> setStairFrame(frame + 0x0);
        int i = 0;
        for (int i2 = 0; turn(i2 < 120); i2++)
            setStairFrame->cells[i2] = -1;
        for (int i2 = 0; turn(i2 < 20); i2++)
        {
            for (int i3 = 0; turn(i3 < 20); i3++)
            {
                if ((g_buildMapDat[i3 + i2 * 20].flags & 2) == 2 && !g_buildMapDat[i3 + (i2 - 1) * 20].flags)
                {
                    setStairFrame->cells[i * 2] = i3;
                    setStairFrame->cells[i * 2 + 1] = i2;
                    i++;
                }
            }
        }
        int fptosi2 = fptosi(Float(i) * Float(rand()) / 2.1474836e+09f);
        int cells;
        int cells2;
        if (i <= 0)
        {
            printf(0x29be90 /* "ERR: DownStair!!\n" */);
            cells = 1;
            cells2 = 1;
        }
        else
        {
            cells2 = setStairFrame->cells[fptosi2 * 2];
            cells = setStairFrame->cells[fptosi2 * 2 + 1];
        }
        int n = (cells2 + (cells - 1) * 20) * 76;
        Member(BuildMapCell, flags, uint32_t(n + AddressOf(g_buildMapDat, flags).address)) = 128;
        Pointer<BuildMapCell> buildMapCell = g_buildMapDat + (cells2 + cells * 20);
        Pointer<BuildMapCell>(n + g_buildMapDat.address)->kind = buildMapCell->kind;
        Element(BuildMapCell, rooms, (buildMapCell->kind << 2) + (n + AddressOf(g_buildMapDat, rooms[0]).address)) = 1;
        Member(BuildMapCell, word04, uint32_t(n + AddressOf(g_buildMapDat, word04).address)) = 0;
        int i2 = 0;
        for (int i3 = 0; turn(i3 < 120); i3++)
            setStairFrame->cells[i3] = -1;
        for (int i3 = 0; turn(i3 < 20); i3++)
        {
            for (int i4 = 0; turn(i4 < 20); i4++)
            {
                if ((g_buildMapDat[i4 + i3 * 20].flags & 2) == 2 && !g_buildMapDat[i4 + (i3 + 1) * 20].flags)
                {
                    setStairFrame->cells[i2 * 2] = i4;
                    setStairFrame->cells[i2 * 2 + 1] = i3;
                    i2++;
                }
            }
        }
        int fptosi3 = fptosi(Float(i2) * Float(rand()) / 2.1474836e+09f);
        int cells3;
        int cells4;
        if (i2 <= 0)
        {
            printf(0x29beb0 /* "ERR: UpStair!!\n" */);
            cells3 = 1;
            cells4 = 1;
        }
        else
        {
            cells4 = setStairFrame->cells[fptosi3 * 2];
            cells3 = setStairFrame->cells[fptosi3 * 2 + 1];
        }
        int n2 = (cells4 + (cells3 + 1) * 20) * 76;
        Member(BuildMapCell, flags, uint32_t(n2 + AddressOf(g_buildMapDat, flags).address)) = 256;
        Pointer<BuildMapCell> buildMapCell2 = g_buildMapDat + (cells4 + cells3 * 20);
        Pointer<BuildMapCell>(n2 + g_buildMapDat.address)->kind = buildMapCell2->kind;
        Element(BuildMapCell, rooms, (buildMapCell2->kind << 2) + (n2 + AddressOf(g_buildMapDat, rooms[0]).address)) = 1;
        Member(BuildMapCell, word04, uint32_t(n2 + AddressOf(g_buildMapDat, word04).address)) = 2;
    }

    // CDungeonMap::initTrapCircle(): a leaf (no calls).
    DC_FUNCTION(0x1c79b0, "initTrapCircle__11CDungeonMapFv", void, CDungeonMap_initTrapCircle, (int self))
    {
        for (int i = 0; turn(i < 3); i++)
            Member(DngTrapCircle, active, uint32_t(i * 32 + self + 0x10ac0)) = 0;
    }

    // CDungeonMap::CheckTrapCircle(float *, float): it calls DistVector.
    DC_FUNCTION(0x1c79f0, "CheckTrapCircle__11CDungeonMapFPff", int, CDungeonMap_CheckTrapCircle, (int self, int a1, Float a2))
    {
        for (int i = 0; turn(i < 3); i++)
        {
            if (Member(DngTrapCircle, active, uint32_t(i * 32 + self + 0x10ac0)))
            {
                int n = i * 32 + self + 0x10ab0;
                if (DistVector2(n, a1) < a2)
                    return n;
            }
        }
        return 0;
    }

    // CDungeonMap::SetupTrapCircle(float *): it calls sceVu0CopyVector, rand, fptosi.
    DC_FUNCTION(0x1c7ab0, "SetupTrapCircle__11CDungeonMapFPf", void, CDungeonMap_SetupTrapCircle, (int self, int a1))
    {
        int i = 0;
        for (;;)
        {
            if (i >= 3)
                return;
            loopTurned();
            if (!Member(DngTrapCircle, active, uint32_t(i * 32 + self + 0x10ac0)))
                break;
            i++;
        }
        sceVu0CopyVector(i * 32 + self + 0x10ab0, a1);
        Member(DngTrapCircle, active, uint32_t(i * 32 + self + 0x10ac0)) = 1;
        Member(DngTrapCircle, kind, uint32_t(i * 32 + self + 0x10ac4)) = fptosi(10.0f * Float(rand()) / 2.1474836e+09f);
        if (Member(DngTrapCircle, kind, uint32_t(i * 32 + self + 0x10ac4)) >= 10)
            Member(DngTrapCircle, kind, uint32_t(i * 32 + self + 0x10ac4)) = 9;
        Member(DngTrapCircle, angle, uint32_t(i * 32 + self + 0x10ac8)) = 0.0f;
    }

    // CDungeonMap::DrawTrapCircle(): it calls sceVu0CopyVector, DistVector, CTextureManager::ReloadTexture,
    // CCharacter::TextureAnime, sinf, CCharacter::SetScale, CCharacter::SetPosition, CCharacter::Draw.
    DC_FUNCTION(0x1c7bd0, "DrawTrapCircle__11CDungeonMapFv", void, CDungeonMap_DrawTrapCircle, (Pointer<DngTrapCircle> self))
    {
        Frame<0x80> frame;
        Pointer<FVector> vector(frame + 0x70);
        int n = 0;
        sceVu0CopyVector(vector, AddressOf(CharaMain, posX));
        for (int i = 0; turn(i < 3); i++)
        {
            if (Member(DngTrapCircle, active, i * 32 + self.address + 0x10ac0))
            {
                int n2 = i * 32 + self.address + 0x10ab0;
                Float distVector2 = DistVector2(n2, vector);
                if (distVector2 <= 160.0f * Pointer<DngMap>(self.address)->viewLevel)
                {
                    if (!n)
                    {
                        n = 1;
                        CTextureManager_ReloadTexture(TexManager, 0, 71);
                        CCharacter_TextureAnime(Trap_Circle, 71);
                    }
                    Float f2 = 1.0f + sinf(Member(DngTrapCircle, angle, i * 32 + self.address + 0x10ac8));
                    Float f3 = 1.0f + sinf(Member(DngTrapCircle, angle, i * 32 + self.address + 0x10ac8)) / 2.0f;
                    CCharacter_SetScale2(Trap_Circle, f3, f2, f3);
                    CCharacter_SetPosition(Trap_Circle, n2);
                    CCharacter_Draw(Trap_Circle);
                }
            }
        }
    }

    // CDungeonMap::DistTrapCircle(): it calls sceVu0CopyVector, DistVector.
    DC_FUNCTION(0x1c7d80, "DistTrapCircle__11CDungeonMapFv", int, CDungeonMap_DistTrapCircle, (int self))
    {
        Frame<0x60> frame;
        Pointer<FVector> vector(frame + 0x50);
        sceVu0CopyVector(vector, AddressOf(CharaMain, posX));
        for (int i = 0; turn(i < 3); i++)
        {
            if (Member(DngTrapCircle, active, uint32_t(i * 32 + self + 0x10ac0)) == 1)
            {
                int n = i * 32 + self + 0x10ab0;
                if (DistVector2(n, vector) <= 5.0f)
                {
                    Member(DngTrapCircle, active, uint32_t(i * 32 + self + 0x10ac0)) = 2;
                    return n;
                }
            }
        }
        return 0;
    }

    // CDungeonMap::StepTrapCircle(): a leaf (no calls).
    DC_FUNCTION(0x1c7e60, "StepTrapCircle__11CDungeonMapFv", void, CDungeonMap_StepTrapCircle, (int self))
    {
        for (int i = 0; turn(i < 3); i++)
        {
            if (Member(DngTrapCircle, active, uint32_t(i * 32 + self + 0x10ac0)) == 2)
            {
                Float f2 = Member(DngTrapCircle, angle, uint32_t(i * 32 + self + 0x10ac8)) + 0.10471976f;
                Member(DngTrapCircle, angle, uint32_t(i * 32 + self + 0x10ac8)) = f2;
                if (f2 >= 4.712389f)
                    Member(DngTrapCircle, active, uint32_t(i * 32 + self + 0x10ac0)) = 0;
            }
        }
    }

    // CDungeonMap::CheckTreasureBox(float *, float): it calls DistVector.
    DC_FUNCTION(0x1c7ee0, "CheckTreasureBox__11CDungeonMapFPff", int, CDungeonMap_CheckTreasureBox, (Pointer<DngMap> self, int a1, Float a2))
    {
        for (int i = 0; turn(i < self->treasureBoxCount); i++)
        {
            if (self->treasureBoxes[i].used && DistVector2(AddressOf(self, treasureBoxes[i].posX), a1) < a2)
                return 0;
        }
        return 1;
    }

    // CDungeonMap::SetAtraBoll(float *, int): it calls sceVu0CopyVector, printf, exit.
    DC_FUNCTION(0x1c8080, "SetAtraBoll__11CDungeonMapFPfi", void, CDungeonMap_SetAtraBoll, (Pointer<DngMap> self, int a1, int a2))
    {
        sceVu0CopyVector(AddressOf(self, atlaBalls[self->atlaBallCount]), a1);
        self->atlaBalls[self->atlaBallCount].bob = 0.0f;
        self->atlaBalls[self->atlaBallCount].atlaNo = a2;
        self->atlaBalls[self->atlaBallCount].active = 1;
        int i = 0;
        int n = 0;
        for (;;)
        {
            if (i >= 48)
            {
                printf(0x29bec0 /* "ivent buffer over !!\n" */, a1);
                game_exit2(-1);
                break;
            }
            loopTurned();
            if (self->events[i].kind == -1)
            {
                n = i;
                break;
            }
            i++;
        }
        self->events[n].kind = 3;
        self->events[n].word0C = 0;
        self->events[n].index = self->atlaBallCount;
        sceVu0CopyVector(AddressOf(self, events[n].posX), a1);
        self->events[n].radius = 13.0f;
        self->atlaBallCount++;
    }

    // CDungeonMap::SetTreasureBox(float *, int, int, int): it calls sceVu0CopyVector, printf, exit, fptosi.
    DC_FUNCTION(0x1c8240, "SetTreasureBox__11CDungeonMapFPfiii", int, CDungeonMap_SetTreasureBox, (Pointer<DngEvent> self, Pointer<FVector> a1, int a2, int a3, int a4))
    {
        int n = -1;
        for (int i = 0; turn(i < 24); i++)
        {
            if (!Pointer<DngTreasureBox>(i * 64 + self.address + 46688)->used)
            {
                n = i;
                break;
            }
        }
        if (n == -1)
            return -1;
        sceVu0CopyVector(self.address + n * 64 + 46704, a1);
        Pointer<DngTreasureBox>(n * 64 + self.address + 46688)->used = 1;
        Member(DngTreasureBox, angle, n * 64 + self.address + 46732) = 0.0f;
        Member(DngTreasureBox, type, n * 64 + self.address + 46728) = a3;
        Member(DngTreasureBox, unit, n * 64 + self.address + 46720) = a2;
        Member(DngTreasureBox, closed, n * 64 + self.address + 46724) = 1;
        Member(DngTreasureBox, itemTrap, n * 64 + self.address + 46736) = a4;
        int i = 0;
        int n2 = 0;
        for (;;)
        {
            if (i >= 48)
            {
                printf(0x29bec0 /* "ivent buffer over !!\n" */, a1, i, a3, a4);
                game_exit2(-1);
                break;
            }
            loopTurned();
            if (Member(DngEvent, kind, i * 80 + self.address + 36184) == -1)
            {
                n2 = i;
                break;
            }
            i++;
        }
        Member(DngEvent, kind, n2 * 80 + self.address + 36184) = 2;
        Member(DngEvent, word0C, n2 * 80 + self.address + 36188) = 0;
        Pointer<DngEvent>(n2 * 80 + self.address + 36176)->cellX = fptosi(a1->x);
        Member(DngEvent, cellZ, n2 * 80 + self.address + 36180) = fptosi(a1->z);
        Member(DngEvent, index, n2 * 80 + self.address + 36216) = Pointer<DngMap>(self.address)->treasureBoxCount;
        if (a3 != 1)
        {
            if (!a3)
            {
                Member(DngEvent, posX, n2 * 80 + self.address + 36192) = a1->x;
                Member(DngEvent, posY, n2 * 80 + self.address + 36196) = a1->y;
                Member(DngEvent, posZ, n2 * 80 + self.address + 36200) = 10.0f + a1->z;
                Member(DngEvent, radius, n2 * 80 + self.address + 36212) = 8.0f;
            }
        }
        else
        {
            Member(DngEvent, posX, n2 * 80 + self.address + 36192) = a1->x;
            Member(DngEvent, posY, n2 * 80 + self.address + 36196) = a1->y;
            Member(DngEvent, posZ, n2 * 80 + self.address + 36200) = 8.0f + a1->z;
            Member(DngEvent, radius, n2 * 80 + self.address + 36212) = 8.0f;
        }
        Pointer<DngMap>(self.address)->treasureBoxCount++;
        return n2;
    }

    // CDungeonMap::SetMimicEvent(float, float, float, int, int): it calls printf, exit, sceVu0CopyVector.
    DC_FUNCTION(0x1c8bc0, "SetMimicEvent__11CDungeonMapFfffii", void, CDungeonMap_SetMimicEvent, (int self, Float a1, Float a2, Float a3, int a4, int a5))
    {
        Frame<0x80> frame;
        Pointer<FVector> vector(frame + 0x70);
        vector->x = a1;
        vector->y = a2;
        vector->z = a3;
        int n = -1;
        for (int i = 0; turn(i < 24); i++)
        {
            if (!Pointer<DngTreasureBox>(i * 64 + self + 46688)->used)
            {
                n = i;
                break;
            }
        }
        if (n != -1)
        {
            int i = 0;
            int n2 = 0;
            for (;;)
            {
                if (i >= 48)
                {
                    printf(0x29bec0 /* "ivent buffer over !!\n" */, i, a5);
                    game_exit2(-1);
                    break;
                }
                loopTurned();
                if (Member(DngEvent, kind, uint32_t(i * 80 + self + 36184)) == -1)
                {
                    n2 = i;
                    break;
                }
                i++;
            }
            if (n2 != -1)
            {
                Member(DngEvent, kind, uint32_t(n2 * 80 + self + 36184)) = 8;
                Member(DngEvent, word0C, uint32_t(n2 * 80 + self + 36188)) = 0;
                Member(DngEvent, index, uint32_t(n2 * 80 + self + 36216)) = n;
                sceVu0CopyVector(self + n * 64 + 46704, vector);
                Pointer<DngTreasureBox>(n * 64 + self + 46688)->used = 1;
                Member(DngTreasureBox, angle, uint32_t(n * 64 + self + 46732)) = 0.0f;
                Member(DngTreasureBox, type, uint32_t(n * 64 + self + 46728)) = a5;
                Member(DngTreasureBox, unit, uint32_t(n * 64 + self + 46720)) = a4;
                Member(DngTreasureBox, closed, uint32_t(n * 64 + self + 46724)) = 1;
                if (a5 != 1)
                {
                    if (!a5)
                    {
                        Member(DngEvent, posX, uint32_t(n2 * 80 + self + 36192)) = a1;
                        Member(DngEvent, posY, uint32_t(n2 * 80 + self + 36196)) = a2;
                        Member(DngEvent, posZ, uint32_t(n2 * 80 + self + 36200)) = 10.0f + a3;
                        Member(DngEvent, radius, uint32_t(n2 * 80 + self + 36212)) = 8.0f;
                    }
                }
                else
                {
                    Member(DngEvent, posX, uint32_t(n2 * 80 + self + 36192)) = a1;
                    Member(DngEvent, posY, uint32_t(n2 * 80 + self + 36196)) = a2;
                    Member(DngEvent, posZ, uint32_t(n2 * 80 + self + 36200)) = 8.0f + a3;
                    Member(DngEvent, radius, uint32_t(n2 * 80 + self + 36212)) = 8.0f;
                }
            }
        }
    }

    // CDungeonMap::RsetMimicEvent(): a leaf (no calls).
    DC_FUNCTION(0x1c8e50, "RsetMimicEvent__11CDungeonMapFv", void, CDungeonMap_RsetMimicEvent, (int self))
    {
        for (int i = 0; turn(i < 48); i++)
        {
            int kind = Member(DngEvent, kind, uint32_t(i * 80 + self + 36184));
            if (kind != -1 && kind == 8)
            {
                Member(DngEvent, kind, uint32_t(i * 80 + self + 36184)) = -1;
                Pointer<DngTreasureBox>((Member(DngEvent, index, uint32_t(i * 80 + self + 36216)) << 6) + self + 46688)->used = 0;
            }
        }
    }

    // CDungeonMap::GetActiveIvent(CFrameVu1 *): it calls sceVu0CopyVector, fptosi, DistVector.
    DC_FUNCTION(0x1c8ed0, "GetActiveIvent__11CDungeonMapFP9CFrameVu1", int, CDungeonMap_GetActiveIvent, (int self, int a1))
    {
        Frame<0x50> frame;
        Pointer<FVector> vector(frame + 0x40);
        sceVu0CopyVector(vector, a1 + 544);
        fptosi(Float(fptosi(80.0f + vector->x)) / 160.0f);
        fptosi(Float(fptosi(80.0f + vector->z)) / 160.0f);
        for (int i = 0; turn(i < 48); i++)
        {
            if (Member(DngEvent, kind, uint32_t(i * 80 + self + 36184)) != -1)
            {
                Float distVector2 = DistVector2(i * 80 + self + 36192, vector);
                if (distVector2 <= Member(DngEvent, radius, uint32_t(i * 80 + self + 36212)))
                    return i;
            }
        }
        return -1;
    }

    // CDungeonMap::buildDummyModel(): it calls rand, fptosi, DistVector, sceVu0CopyVector.
    DC_FUNCTION(0x1c9020, "buildDummyModel__11CDungeonMapFv", void, CDungeonMap_buildDummyModel, (Pointer<DngMap> self))
    {
        Frame<0x90> frame;
        Pointer<FVector> vector(frame + 0x70);
        int i = 0;
        int i2 = 0;
        self->dummyCount = 0;
        while (turn(i < 8))
        {
            int n = fptosi(21.0f * Float(rand()) / 2.1474836e+09f) - 1;
            int n2 = fptosi(21.0f * Float(rand()) / 2.1474836e+09f) - 1;
            int fptosi2 = fptosi(3.0f * Float(rand()) / 2.1474836e+09f);
            int n3 = -1;
            if (fptosi2 == 2)
            {
                n3 = 2;
                for (int i3 = 0; turn(i3 < 3); i3++)
                {
                    for (int i4 = 0; turn(i4 < 3); i4++)
                    {
                        if (self->cells[n + (i4 + (i3 + n2) * 20)].part != -1)
                            n3 = -1;
                    }
                }
                if (n3 != -1)
                {
                    *vector = {240.0f + 160.0f * Float(n), 0.0f, 240.0f + 160.0f * Float(n2), 1.0f};
                }
            }
            else if (fptosi2 != 1)
            {
                if (!fptosi2)
                {
                    n3 = 0;
                    for (int i3 = 0; turn(i3 < 2); i3++)
                    {
                        for (int i4 = 0; turn(i4 < 2); i4++)
                        {
                            if (self->cells[n + (i4 + (i3 + n2) * 20)].part != -1)
                                n3 = -1;
                        }
                    }
                    if (n3 != -1)
                    {
                        *vector = {80.0f + 160.0f * Float(n), 0.0f, 80.0f + 160.0f * Float(n2), 1.0f};
                    }
                }
            }
            else
            {
                n3 = 1;
                for (int i3 = 0; turn(i3 < 2); i3++)
                {
                    for (int i4 = 0; turn(i4 < 2); i4++)
                    {
                        if (self->cells[n + (i4 + (i3 + n2) * 20)].part != -1)
                            n3 = -1;
                    }
                }
                if (n3 != -1)
                {
                    *vector = {160.0f + 160.0f * Float(n), 0.0f, 160.0f + 160.0f * Float(n2), 1.0f};
                }
            }
            if (n3 != -1)
            {
                for (int i3 = 0; turn(i3 < i); i3++)
                {
                    if (DistVector2(vector, AddressOf(self, dummyPlaces[i3])) < 40.0f * Float(n3))
                    {
                        n3 = -1;
                        break;
                    }
                }
                for (int i3 = 0; turn(i3 < 20); i3++)
                {
                    for (int i4 = 0; turn(i4 < 20); i4++)
                    {
                        if (self->cells[i4 + i3 * 20].part == 40)
                        {
                            if (DistVector2(Vector(80.0f + 160.0f * Float(i4), 0.0f, 80.0f + 160.0f * Float(i3), 1.0f), vector) < 160.0f * Float(n3 + 2))
                            {
                                i3 = 21;
                                i4 = 21;
                                n3 = -1;
                            }
                        }
                    }
                }
                if (n3 != -1)
                {
                    int dummyCount = self->dummyCount;
                    if (dummyCount < 8)
                    {
                        sceVu0CopyVector(AddressOf(self, dummyPlaces[dummyCount]), vector);
                        self->dummyKinds[self->dummyCount] = n3;
                        self->dummyCount++;
                    }
                    i++;
                }
            }
            if (i2 >= 10001)
                return;
            i2++;
        }
    }

    // CDungeonMap::SetUnderLoad(): a leaf (no calls).
    DC_FUNCTION(0x1ca240, "SetUnderLoad__11CDungeonMapFv", void, CDungeonMap_SetUnderLoad, (int self))
    {
        for (int i = 0; turn(i < 20); i++)
        {
            Pointer<DngCell>(i * 320 + self + 40320)->part = 44;
            Member(DngCell, word04, uint32_t(i * 320 + self + 40324)) = 0;
        }
    }

    // CDungeonMap::CreatPartsList(int *, int, int, int): a leaf (no calls).
    DC_FUNCTION(0x1ca290, "CreatPartsList__11CDungeonMapFPiiii", int, CDungeonMap_CreatPartsList, (int self, int a1, int a2, int a3, int a4))
    {
        Frame<0x20> frame;
        Pointer<CreatPartsListFrame> creatPartsListFrame(frame + 0x0);
        int i = 0;
        copyBytes(AddressOf(creatPartsListFrame, sides[0]), 0x27a070, 32);
        for (int i2 = 1; turn(i2 < 15); i2++)
        {
            for (int i3 = 1; turn(i3 < 15); i3++)
            {
                if (a4 != -1)
                {
                    int part = Pointer<DngCell>(((i3 + i2 * 20) << 4) + self + 40016)->part;
                    if (part >= a3 && a4 >= part)
                    {
                        *Pointer<uint32_t>(a1 + i * 8) = i3;
                        *Pointer<uint32_t>(a1 + i * 8 + 4) = i2;
                        i++;
                        if (i >= a2 - 1)
                        {
                            i2 = 16;
                            break;
                        }
                    }
                }
                else
                {
                    int n = 1;
                    for (int i4 = 0; turn(i4 < 4); i4++)
                    {
                        int n2 = i2 + creatPartsListFrame->sides[i4 * 2 + 1];
                        int n3 = creatPartsListFrame->sides[i4 * 2] + (i3 + n2 * 20);
                        if (Pointer<DngCell>(n3 * 16 + self + 40016)->part != -1 && (g_buildMapDat[n3].flags & 1024) == 1024)
                            n = 0;
                    }
                    if (Pointer<DngCell>(((i3 + i2 * 20) << 4) + self + 40016)->part == a3 && n)
                    {
                        *Pointer<uint32_t>(a1 + i * 8) = i3;
                        *Pointer<uint32_t>(a1 + i * 8 + 4) = i2;
                        i++;
                        if (i >= a2 - 1)
                        {
                            i2 = 16;
                            break;
                        }
                    }
                }
            }
        }
        return i;
    }

    // CDungeonEventMan::SearchItemEventHold(int): a leaf (no calls).
    DC_FUNCTION(0x1cca60, "SearchItemEventHold__16CDungeonEventManFi", void, CDungeonEventMan_SearchItemEventHold, (int self, int a1))
    {
        int used;
        for (int i = 0; turn(i < 96); i++)
        {
            Pointer<CDungeonEvent> event2 = Pointer<CDungeonEventData>(i * 64 + self + 4096)->event;
            if (event2)
                used = Member(CDungeonEventData, used, uint32_t(i * 64 + self + 4152));
            else
                used = 0;
            if (used && a1 == event2->word20)
                Member(CDungeonEventData, word30, uint32_t(i * 64 + self + 4144)) = 0;
        }
    }

    // CDungeonEventMan::GetDataNum(): a leaf (no calls).
    DC_FUNCTION(0x1ccad0, "GetDataNum__16CDungeonEventManFv", int, CDungeonEventMan_GetDataNum, (int self))
    {
        int i = 0;
        int used;
        for (int i2 = 0; turn(i2 < 96); i2++)
        {
            if (Pointer<CDungeonEventData>(i2 * 64 + self + 4096)->event)
                used = Member(CDungeonEventData, used, uint32_t(i2 * 64 + self + 4152));
            else
                used = 0;
            if (!used)
                i++;
        }
        return i;
    }

    // CDungeonEventMan::SearchDataSlot(): a leaf (no calls).
    DC_FUNCTION(0x1ccb30, "SearchDataSlot__16CDungeonEventManFv", int, CDungeonEventMan_SearchDataSlot, (int self))
    {
        int used;
        for (int i = 0; turn(i < 96); i++)
        {
            if (Pointer<CDungeonEventData>(i * 64 + self + 4096)->event)
                used = Member(CDungeonEventData, used, uint32_t(i * 64 + self + 4152));
            else
                used = 0;
            if (!used)
                return self + i * 64 + 4096;
        }
        return 0;
    }

    // CDungeonEventMan::SearchDataSlotPos(float *): it calls CDungeonEventData::CheckSwitch, DistVector,
    // CDungeonEventMan::CheckCollisionDataHit.
    DC_FUNCTION(0x1cccd0, "SearchDataSlotPos__16CDungeonEventManFPf", int, CDungeonEventMan_SearchDataSlotPos, (int self, int a1))
    {
        for (int i = 0; turn(i < 96); i++)
        {
            if (CDungeonEventData_CheckSwitch(self + i * 64 + 4096))
            {
                if (DistVector2(self + i * 64 + 4112, a1) <= Pointer<CDungeonEventData>(self + i * 64 + 4096)->event->radius && Pointer<CDungeonEventData>(self + i * 64 + 4096)->event->hitKind == -1)
                    return self + i * 64 + 4096;
                int collisionDataHit = CDungeonEventMan_CheckCollisionDataHit(self, i);
                if (collisionDataHit)
                    return collisionDataHit;
            }
        }
        return 0;
    }

    // CDungeonEventMan::SearchDataSlotPos2(float *): it calls sceVu0CopyVector, CDungeonEventData::CheckSwitch,
    // DistVector.
    DC_FUNCTION(0x1ccde0, "SearchDataSlotPos2__16CDungeonEventManFPf", int, CDungeonEventMan_SearchDataSlotPos2, (int self, int a1))
    {
        Frame<0x90> frame;
        Pointer<FVector> vector(frame + 0x70);
        Pointer<FVector> vector2(frame + 0x80);
        sceVu0CopyVector(vector2, a1);
        Float y4 = vector2->y;
        vector2->y = 0.0f;
        for (int i = 0; turn(i < 96); i++)
        {
            int n = self + i * 64;
            int n2 = n + 4096;
            if (CDungeonEventData_CheckSwitch(n2))
            {
                sceVu0CopyVector(vector, n + 4112);
                Float f2 = y4 - vector->y;
                if (f2 < 0.0f)
                    f2 = -f2;
                if (f2 < 40.0f)
                {
                    vector->y = 0.0f;
                    if (DistVector2(vector, vector2) <= 10.0f + Pointer<CDungeonEventData>(i * 64 + self + 4096)->event->radius)
                        return n2;
                }
            }
        }
        return 0;
    }

    // CDungeonEventMan::SetupEvent(CDungeonMap *, int): it calls CDungeonEventMan::SearchPartsID,
    // CDungeonEventMan::SearchDataSlot, printf, CDungeonEventData::Set, CFrame::SetRotation, CFrame::GetLWMatrix,
    // atan2f, CFrame::SetPosition and others.
    DC_FUNCTION(0x1ccf40, "SetupEvent__16CDungeonEventManFP11CDungeonMapi", void, CDungeonEventMan_SetupEvent, (int self, Pointer<CDungeonParts> a1, int a2))
    {
        Frame<0x140> frame;
        Pointer<FVector> vector(frame + 0xb0);
        Pointer<FMatrix> matrix(frame + 0xc0);
        Pointer<FMatrix> matrix2(frame + 0x100);
        copyBytes(vector, 0x27a0a0, 16);
        if (a2 != 1)
        {
            int mainTurns;
            for (int i = 0; turn(a1->subFrames[i * 116 + 292]); i++)
            {
                for (int i2 = 0; turn(i2 < 64); i2++)
                {
                    Pointer<CDungeonEvent> partsID(CDungeonEventMan_SearchPartsID(self, i2, i));
                    if (partsID)
                    {
                        Pointer<CDungeonEventData> dataSlot(CDungeonEventMan_SearchDataSlot(self));
                        CDungeonEventData_Set(dataSlot, partsID);
                        Float subTurns = a1->subTurns[i * 116 + 292];
                        if (i == -1)
                            mainTurns = 0;
                        else
                            mainTurns = Member(CDungeonParts, mainTurns, i * 464 + a1.address + 1184);
                        Float f2 = subTurns + Float(mainTurns);
                        if (f2 > 3.0f)
                            f2 -= 3.0f;
                        if (3.0f == f2)
                            f2 = -1.0f;
                        CFrame_SetRotation(partsID->frame, 0.0f, 3.1415927f * (-90.0f * f2) / 180.0f, 0.0f);
                        CFrame_GetLWMatrix(partsID->markerFrame, matrix2);
                        dataSlot->rot.x = 0.0f;
                        dataSlot->rot.y = atan2f(matrix2->m20, matrix2->m22);
                        dataSlot->rot.z = 0.0f;
                        dataSlot->rot.w = 1.0f;
                        CFrame_GetWorldPosition(partsID->markerFrame, AddressOf(dataSlot, pos), vector);
                    }
                }
            }
            return;
        }
        int mainTurns;
        for (int i = 0; turn(i < 16); i++)
        {
            for (int i2 = 0; turn(i2 < 16); i2++)
            {
                uint32_t part = Pointer<DngCell>(((i2 + i * 20) << 4) + a1.address + 40016)->part;
                if (part != 0xffffffff)
                {
                    for (int i3 = 0; turn(i3 < 64); i3++)
                    {
                        Pointer<CDungeonEvent> partsID(CDungeonEventMan_SearchPartsID(self, i3, part));
                        if (partsID)
                        {
                            Pointer<CDungeonEventData> dataSlot(CDungeonEventMan_SearchDataSlot(self));
                            if (!dataSlot)
                            {
                                printf(0x29bfb0 /* "** eventdata err \n" */);
                                do
                                {
                                } while (turn(true));
                            }
                            CDungeonEventData_Set(dataSlot, partsID);
                            Float f2 = Float(Member(DngCell, word04, ((i2 + i * 20) << 4) + a1.address + 40020));
                            int part2 = Pointer<DngCell>(((i2 + i * 20) << 4) + a1.address + 40016)->part;
                            if (part2 == -1)
                                mainTurns = 0;
                            else
                                mainTurns = Member(CDungeonParts, mainTurns, part2 * 464 + a1.address + 1184);
                            Float f3 = f2 + Float(mainTurns);
                            if (f3 > 3.0f)
                                f3 -= 3.0f;
                            if (3.0f == f3)
                                f3 = -1.0f;
                            CFrame_SetRotation(partsID->frame, 0.0f, 3.1415927f * (-90.0f * f3) / 180.0f, 0.0f);
                            CFrame_GetLWMatrix(partsID->markerFrame, matrix);
                            dataSlot->rot.x = 0.0f;
                            dataSlot->rot.y = atan2f(matrix->m20, matrix->m22);
                            dataSlot->rot.z = 0.0f;
                            dataSlot->rot.w = 1.0f;
                            CFrame_SetPosition2(partsID->frame, 160.0f * Float(i2), 0.0f, 160.0f * Float(i));
                            CFrame_GetWorldPosition(partsID->markerFrame, AddressOf(dataSlot, pos), vector);
                        }
                    }
                }
            }
        }
    }
}
