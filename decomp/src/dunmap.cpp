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
        int count = 0;
        int cellX = 0;
        int cellZ = 0;
        for (int randomMapCount = 0; turn(randomMapCount < world().randomMapCount); randomMapCount++)
        {
            if (count < 2)
            {
                int flag = 0;
                for (int i = 1; turn(i < g_roomStack[randomMapCount].width - 1); i++)
                {
                    if ((g_buildMapDat[g_roomStack[randomMapCount].x + (i + g_roomStack[randomMapCount].z * 20)].flags & 5) == 1)
                    {
                        cellX = i + g_roomStack[randomMapCount].x;
                        cellZ = g_roomStack[randomMapCount].z;
                        flag = 1;
                    }
                }
                if (100.0f * Float(rand()) / 2.1474836e+09f <= 30.0f && flag == 1)
                {
                    g_buildMapDat[cellX + cellZ * 20].flags |= 8;
                    count++;
                }
            }
            int flag = 0;
            for (int i = 1; turn(i < g_roomStack[randomMapCount].depth - 1); i++)
            {
                for (int i2 = 1; turn(i2 < g_roomStack[randomMapCount].width - 1); i2++)
                {
                    if ((g_buildMapDat[g_roomStack[randomMapCount].x + (i2 + (i + g_roomStack[randomMapCount].z) * 20)].flags & 77) == 1)
                    {
                        cellX = i2 + g_roomStack[randomMapCount].x;
                        cellZ = i + g_roomStack[randomMapCount].z;
                        flag = 1;
                    }
                }
            }
            if (100.0f * Float(rand()) / 2.1474836e+09f <= 30.0f && flag == 1)
                g_buildMapDat[cellX + cellZ * 20].flags |= 64;
        }
    }

    // void setRoomDivid(): the random map's rooms divided.
    DC_FUNCTION(0x1c6d70, "setRoomDivid__Fv", void, setRoomDivid, ())
    {
        Frame<0x450> frame;
        Pointer<SetRoomDividFrame> setRoomDividFrame(frame + 0x0);
        int depth;
        int width;
        int lineLength;
        int lineLength2;
        for (int randomMapCount = 0; turn(randomMapCount < world().randomMapCount); randomMapCount++)
        {
            int i = 0;
            int i2 = 1;
            for (;;)
            {
                depth = g_roomStack[randomMapCount].depth;
                if (i2 >= depth - 1)
                    break;
                loopTurned();
                int flag = 1;
                int count = 0;
                for (;;)
                {
                    width = g_roomStack[randomMapCount].width;
                    if (count >= width)
                        break;
                    loopTurned();
                    if ((g_buildMapDat[g_roomStack[randomMapCount].x + (count + (i2 + g_roomStack[randomMapCount].z) * 20)].flags & 77) != 1)
                        flag = 0;
                    count++;
                }
                if (flag == 1)
                {
                    setRoomDividFrame->lineX[i] = g_roomStack[randomMapCount].x;
                    setRoomDividFrame->lineZ[i] = i2 + g_roomStack[randomMapCount].z;
                    setRoomDividFrame->lineLength[i] = width;
                    setRoomDividFrame->lineAlongZ[i] = 0;
                    i++;
                }
                i2++;
            }
            for (int i3 = 1; turn(i3 < g_roomStack[randomMapCount].width - 1); i3++)
            {
                int flag = 1;
                for (int i4 = 0; turn(i4 < depth); i4++)
                {
                    if ((g_buildMapDat[g_roomStack[randomMapCount].x + (i3 + (i4 + g_roomStack[randomMapCount].z) * 20)].flags & 77) != 1)
                        flag = 0;
                }
                if (flag == 1)
                {
                    setRoomDividFrame->lineX[i] = i3 + g_roomStack[randomMapCount].x;
                    setRoomDividFrame->lineZ[i] = g_roomStack[randomMapCount].z;
                    setRoomDividFrame->lineLength[i] = depth;
                    setRoomDividFrame->lineAlongZ[i] = 1;
                    i++;
                }
            }
            if (i && 100.0f * Float(rand()) / 2.1474836e+09f <= 40.0f)
            {
                int line = fptosi(Float(i) * Float(rand()) / 2.1474836e+09f);
                if (!setRoomDividFrame->lineAlongZ[line])
                {
                    int lineX = setRoomDividFrame->lineX[line];
                    i = lineX;
                    for (;;)
                    {
                        lineLength = setRoomDividFrame->lineLength[line];
                        if (i >= lineX + lineLength)
                            break;
                        loopTurned();
                        g_buildMapDat[i + setRoomDividFrame->lineZ[line] * 20].flags |= 16;
                        i++;
                    }
                    int pick = fptosi(Float(lineLength - 2) * Float(rand()) / 2.1474836e+09f);
                    int lineZ = setRoomDividFrame->lineZ[line];
                    g_buildMapDat[lineX + lineZ * 20 + pick + 1].flags |= 32;
                }
                else
                {
                    int lineZ = setRoomDividFrame->lineZ[line];
                    i = lineZ;
                    for (;;)
                    {
                        lineLength2 = setRoomDividFrame->lineLength[line];
                        if (i >= lineZ + lineLength2)
                            break;
                        loopTurned();
                        g_buildMapDat[i * 20 + setRoomDividFrame->lineX[line]].flags |= 16;
                        i++;
                    }
                    int pick = fptosi(Float(lineLength2 - 2) * Float(rand()) / 2.1474836e+09f);
                    line = AddressOf(g_buildMapDat + (setRoomDividFrame->lineX[line] + (lineZ + pick + 1) * 20), flags).address;
                    Member(BuildMapCell, flags, uint32_t(line)) |= 32;
                }
            }
        }
    }

    // void CDungeonMap::buildRandomMap(int, int): a random floor's map built (randomMapCount).
    DC_FUNCTION(0x1cb670, "buildRandomMap__11CDungeonMapFii", void, CDungeonMap_buildRandomMap, (Pointer<DngMap> self, int roomCount, int branches))
    {
        Frame<0xb0> frame;
        Pointer<BuildRandomMapFrame> buildRandomMapFrame(frame + 0x0);
        World &w = world();
        if (branches)
        {
            self->randomSeed = fptosi(Float(rand()) / Float(100000));
            srand(self->randomSeed);
        }
        for (int event = 0; turn(event < 48); event++)
        {
            self->events[event].kind = -1;
            self->events[event].word2C = 0;
        }
        for (int chest = 0; turn(chest < 24); chest++)
        {
            self->treasureBoxes[chest].used = 0;
            self->treasureBoxes[chest].angle = 0.0f;
            self->treasureBoxes[chest].itemTrap = 0;
        }
        self->treasureBoxCount = 0;
        for (int atlaBall = 0; turn(atlaBall < 8); atlaBall++)
            self->atlaBalls[atlaBall].active = 0;
        self->atlaBallCount = 0;
        for (int roomLink = 0; turn(roomLink < 4); roomLink++)
            self->roomLinks[roomLink].boxSet = 0;
        for (int i = 0; turn(i < 20); i++)
        {
            for (int i2 = 0; turn(i2 < 20); i2++)
            {
                g_buildMapDat[i2 + i * 20].kind = -1;
                g_buildMapDat[i2 + i * 20].turn = 0;
                for (int room = 0; turn(room < 16); room++)
                    g_buildMapDat[i2 + i * 20].rooms[room] = 0;
                g_buildMapDat[i2 + i * 20].flags = 0;
                self->cells[i2 + i * 20].turn = 0;
            }
        }
        w.randomMapCount = 0;
        int i = 0;
        while (turn(w.randomMapCount < 2 && i < 64))
        {
            int flag = 0;
            i = 0;
            while (turn(!flag))
            {
                int width = fptosi(2.0f * Float(rand()) / 2.1474836e+09f) + 3;
                int depth = fptosi(2.0f * Float(rand()) / 2.1474836e+09f) + 3;
                int x = fptosi(Float(16 - width) * Float(rand()) / 2.1474836e+09f);
                int z = fptosi(Float(16 - depth) * Float(rand()) / 2.1474836e+09f);
                if (buildRoom(x, z, width, depth, w.randomMapCount) == 1)
                {
                    int randomMapCount = w.randomMapCount;
                    g_roomStack[randomMapCount].x = x;
                    g_roomStack[randomMapCount].z = z;
                    g_roomStack[randomMapCount].width = width;
                    g_roomStack[randomMapCount].depth = depth;
                    w.randomMapCount++;
                    flag = 1;
                }
                else
                {
                    i++;
                    if (i >= 64)
                        flag = 1;
                }
            }
        }
        joinRoom(0, 1);
        int kind;
        while (turn(roomCount - 1 >= w.randomMapCount && i < 512))
        {
            int flag = 0;
            i = 0;
            while (turn(!flag))
            {
                int width = fptosi(2.0f * Float(rand()) / 2.1474836e+09f) + 3;
                int depth = fptosi(2.0f * Float(rand()) / 2.1474836e+09f) + 3;
                int x = fptosi(Float(16 - width) * Float(rand()) / 2.1474836e+09f);
                int z = fptosi(Float(16 - depth) * Float(rand()) / 2.1474836e+09f);
                if (buildRoom(x, z, width, depth, w.randomMapCount) == 1)
                {
                    int randomMapCount = w.randomMapCount;
                    g_roomStack[randomMapCount].x = x;
                    g_roomStack[randomMapCount].z = z;
                    g_roomStack[randomMapCount].width = width;
                    g_roomStack[randomMapCount].depth = depth;
                    w.randomMapCount++;
                    int stackPos = -1;
                    int nearest = 10000;
                    int i2 = 0;
                    for (;;)
                    {
                        randomMapCount = w.randomMapCount;
                        kind = randomMapCount - 1;
                        if (i2 >= kind)
                            break;
                        loopTurned();
                        int dx = g_roomStack[randomMapCount - 1].x + (g_roomStack[randomMapCount - 1].width >> 1) - (g_roomStack[i2].x + (g_roomStack[i2].width >> 1));
                        int dz = g_roomStack[randomMapCount - 1].z + (g_roomStack[randomMapCount - 1].depth >> 1) - (g_roomStack[i2].z + (g_roomStack[i2].depth >> 1));
                        int distance = int(sqrt(Double(dx * dx + dz * dz)));
                        if (distance < nearest)
                        {
                            stackPos = i2;
                            nearest = distance;
                        }
                        i2++;
                    }
                    joinRoom(kind, stackPos);
                    flag = 1;
                }
                else
                {
                    i++;
                    if (i >= 512)
                        flag = 1;
                }
            }
        }
        setRoomObject();
        if (branches)
            setRoomDivid();
        setUnderDungeonStart();
        if (branches)
            setStair();
        mapPartsFilter();
        self->roomCount = w.randomMapCount;
        memcpy(AddressOf(self, rooms[0]), g_roomStack, 256);
        for (int i2 = 0; turn(i2 < 20); i2++)
        {
            for (int i3 = 0; turn(i3 < 20); i3++)
            {
                self->cells[i3 + i2 * 20].part = g_buildMapDat[i3 + i2 * 20].kind;
                self->cells[i3 + i2 * 20].turn = g_buildMapDat[i3 + i2 * 20].turn;
            }
        }
        if (w.dunNumber == 4)
            CDungeonMap_buildDummyModel(self);
        if (fptosi(100.0f * Float(rand()) / 2.1474836e+09f) < 51 && branches)
            CDungeonMap_GetRoomLinkInfo(self);
        if (branches)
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
            int choice = fptosi(3.0f * Float(rand()) / 2.1474836e+09f);
            uint32_t choice2 = randomMapChoices().choice2;
            copyBytes(AddressOf(buildRandomMapFrame, choices[0]), 0x27a090, 8);
            buildRandomMapFrame->choices[2] = choice2;
            if (choice < 0 || choice >= 3)
                choice = 0;
            self->gateKeyNo = buildRandomMapFrame->choices[choice];
        }
        CDungeonMap_SetUnderLoad(self);
        printf("map build success!!\n");
    }

    // void CDungeonMap::DrawMap(CCameraFollow *, CFrameVu1 *): the floor's map drawn.
    DC_FUNCTION(0x1c2690, "DrawMap__11CDungeonMapFP13CCameraFollowP9CFrameVu1", void, CDungeonMap_DrawMap, (Pointer<DngMap> self, Pointer<CCameraFollow> cameraFollow, Pointer<CFrameVu1> frameVu1))
    {
        Frame<0x260> frame;
        Pointer<DungeonDrawMapFrame> dungeonDrawMapFrame(frame + 0x0);
        Pointer<uint64_t> value(frame + 0x0);
        Pointer<FVector> pos(frame + 0x120);
        Pointer<FVector> vector(frame + 0x130);
        Pointer<FVector> ref(frame + 0x140);
        Pointer<FVector> direction(frame + 0x150);
        Pointer<FVector> position(frame + 0x160);
        Pointer<FVector> vector2(frame + 0x170);
        Pointer<FVector> vector3(frame + 0x180);
        Pointer<FVector> color(frame + 0x190);
        Pointer<FVector> color2(frame + 0x1a0);
        Pointer<Float> volume(frame + 0x258);
        Pointer<Float> out(frame + 0x25c);
        CCamera_GetPos(cameraFollow, pos);
        CCamera_GetRef.from(0x1c2708)(cameraFollow, ref);
        *vector = {ref->x - pos->x, ref->y - pos->y, ref->z - pos->z, 1.0f};
        sceVu0Normalize(direction, vector);
        sceVu0CopyVector(position, AddressOf(frameVu1, position));
        fptosi(position->x / 160.0f);
        fptosi(position->z / 160.0f);
        dungeonDrawMapFrame->markers = Pointer<PutAreaRecord>(ItemFreeAreaAll[world().dunNumber]);
        CDungeonMap_ClearNPC_Cash(self);
        Float nearest = Float(10000);
        int flag;
        for (int i = 0; turn(i < 20); i++)
        {
            for (int i2 = 0; turn(i2 < 20); i2++)
            {
                Float x = 160.0f * Float(i2);
                Float x2 = x - pos->x;
                Float z = 160.0f * Float(i);
                Float z2 = z - pos->z;
                dungeonDrawMapFrame->distance.x = x2;
                dungeonDrawMapFrame->distance.y = 0.0f;
                dungeonDrawMapFrame->distance.z = z2;
                dungeonDrawMapFrame->distance.w = 0.0f;
                Float distance = DistVector(vector3);
                self->cells[i2 + i * 20].word08 = distance;
                if (self->cells[i2 + i * 20].part == -1)
                    self->cells[i2 + i * 20].word0C = 0;
                else
                {
                    if (self->cells[i2 + i * 20].part == 59 && world().dunStatus->dungeon == 2 && distance < nearest)
                    {
                        nearest = distance;
                        *vector2 = {x, 0.0f, z, 1.0f};
                        dungeonDrawMapFrame->nearestPart = 65;
                    }
                    if (self->cells[i2 + i * 20].part == 75 && distance < nearest)
                    {
                        nearest = distance;
                        *vector2 = {x, 0.0f, z, 1.0f};
                        dungeonDrawMapFrame->nearestPart = 75;
                    }
                    if (distance < 160.0f * self->viewLevel)
                    {
                        *ref = {x2 - vector->x, 0.0f, z2 - vector->z, 1.0f};
                        sceVu0Normalize(ref, ref);
                        Float dot = sceVu0InnerProduct(direction, ref);
                        flag = 1;
                        int dungeon = world().dunStatus->dungeon;
                        if (dungeon == 5 && self->cells[i2 + i * 20].part == 44)
                            dot = 1.0f;
                        if (dot <= 0.0f && distance >= 160.0f)
                            flag = 0;
                        int part = self->cells[i2 + i * 20].part;
                        if (part >= 40 && part < 44 && dungeon == 5)
                            flag = 1;
                    }
                    else
                        flag = 0;
                    self->cells[i2 + i * 20].word0C = flag;
                    int part = self->cells[i2 + i * 20].part;
                    if (part != -1 && flag == 1)
                    {
                        dungeonDrawMapFrame->turnsAddr = AddressOf(self, cells[i2 + i * 20].turn);
                        self->parts[part].turns = *dungeonDrawMapFrame->turnsAddr;
                        part = self->cells[i2 + i * 20].part;
                        self->parts[part].posX = x;
                        self->parts[part].posY = 0.0f;
                        self->parts[part].posZ = z;
                        self->parts[part].posW = 1.0f;
                        for (int npc = 0; turn(npc < 4); npc++)
                        {
                            if (self->npcs[npc].part == self->cells[i2 + i * 20].part)
                                CDungeonMap_ReservNPC_Draw(self, npc, x, 0.0f, z, *dungeonDrawMapFrame->turnsAddr);
                        }
                        if (world().dunStatus->dungeon == 4)
                        {
                            MGGetAmbient(color2);
                            MGGetAmbient(color);
                            if (distance <= 480.0f)
                                dungeonDrawMapFrame->ambient.w = 128.0f;
                            else
                            {
                                Float w = 128.0f - (distance - 480.0f);
                                dungeonDrawMapFrame->ambient.w = w;
                                if (w < 0.0f)
                                    dungeonDrawMapFrame->ambient.w = 0.0f;
                            }
                            MGSetAmbient(color);
                        }
                        CDungeonParts_Draw(AddressOf(self, parts[self->cells[i2 + i * 20].part]));
                        if (world().dunStatus->dungeon == 4)
                            MGSetAmbient(color2);
                        if (world().debugStatus.itemPutZone)
                        {
                            int marker = 0;
                            for (;;)
                            {
                                part = dungeonDrawMapFrame->markers[marker].part;
                                if (part == -1)
                                    break;
                                loopTurned();
                                if (self->cells[i2 + i * 20].part == part)
                                {
                                    for (int chest = 0; turn(chest < dungeonDrawMapFrame->markers[marker].boxCount); chest++)
                                    {
                                        int turns = fptosi(Float(dungeonDrawMapFrame->markers[marker].direction));
                                        int i3 = turns + *dungeonDrawMapFrame->turnsAddr;
                                        if (i3 >= 4)
                                            i3 -= 4;
                                        dungeonDrawMapFrame->markerDrawn = 1;
                                        turns = 4 - i3;
                                        Float angle = 3.1415927f * Float(turns * 15 * 6) / 180.0f;
                                        Pointer<PutAreaRecord> markers = dungeonDrawMapFrame->markers;
                                        dungeonDrawMapFrame->cornerX[0] = 10.0f * markers[marker].boxes[chest].x0;
                                        Float y = 10.0f * markers[marker].boxes[chest].y0;
                                        dungeonDrawMapFrame->cornerZ[0] = 10.0f * markers[marker].boxes[chest].z0;
                                        dungeonDrawMapFrame->cornerX[3] = 10.0f * markers[marker].boxes[chest].x1;
                                        dungeonDrawMapFrame->cornerZ[3] = 10.0f * markers[marker].boxes[chest].z1;
                                        dungeonDrawMapFrame->cornerX[1] = dungeonDrawMapFrame->cornerX[3];
                                        dungeonDrawMapFrame->cornerZ[1] = dungeonDrawMapFrame->cornerZ[0];
                                        dungeonDrawMapFrame->cornerX[2] = dungeonDrawMapFrame->cornerX[0];
                                        dungeonDrawMapFrame->cornerZ[2] = dungeonDrawMapFrame->cornerZ[3];
                                        for (int i4 = 0; turn(i4 < 4); i4++)
                                        {
                                            Float sine = sinf(angle);
                                            Float cornerZ = dungeonDrawMapFrame->cornerZ[i4];
                                            Float cosine = cosf(angle);
                                            Float cornerX = dungeonDrawMapFrame->cornerX[i4];
                                            dungeonDrawMapFrame->cornerOffset = i4 << 4;
                                            int cornerOffset = dungeonDrawMapFrame->cornerOffset;
                                            Pointer<FVector>(cornerOffset + value.address + 432)->x = -cornerZ * sine - cornerX * cosine;
                                            sine = -cornerX * sinf(angle);
                                            cosine = cosf(angle);
                                            int cornerOffset2 = dungeonDrawMapFrame->cornerOffset;
                                            Member(FVector, z, cornerOffset2 + value.address + 440) = sine + cornerZ * cosine;
                                            x2 = Pointer<FVector>(cornerOffset + value.address + 432)->x * -1.0f;
                                            Pointer<FVector>(cornerOffset + value.address + 432)->x = x2;
                                            Pointer<FVector>(cornerOffset + value.address + 432)->x = x2 + x;
                                            Pointer<DungeonDrawMapFrame>(cornerOffset2 + value.address)->corners[0].y = 2.0f + y;
                                            Member(FVector, z, cornerOffset2 + value.address + 440) += z;
                                            Pointer<DungeonDrawMapFrame>(cornerOffset2 + value.address)->corners[0].w = 1.0f;
                                            if (!MGRotTransPers(cornerOffset2 + value.address + 496, cornerOffset + value.address + 432, 0))
                                                dungeonDrawMapFrame->markerDrawn = 0;
                                        }
                                        if (dungeonDrawMapFrame->markerDrawn)
                                        {
                                            dungeonDrawMapFrame.as<StackArgs>()->arg9 = 64;
                                            setColSprite(0, AddressOf(dungeonDrawMapFrame, screenCorners[0]), AddressOf(dungeonDrawMapFrame, screenCorners[1]), AddressOf(dungeonDrawMapFrame, screenCorners[2]), AddressOf(dungeonDrawMapFrame, screenCorners[3]), 128, 0, 0, *value);
                                        }
                                    }
                                }
                                marker++;
                            }
                        }
                    }
                }
            }
        }
        if (nearest < Float(10000))
        {
            SndGetVolPan(volume, out, vector2, 10.0f, 500.0f);
            SndSetSeVolf(dungeonDrawMapFrame->nearestPart, *volume, 0);
            SndSetSePanf(dungeonDrawMapFrame->nearestPart, *out, 0);
        }
    }

    // int CDungeonMap::CheckAtra(float *, float): whether an Atla is near a place.
    DC_FUNCTION(0x1c7fa0, "CheckAtra__11CDungeonMapFPff", int, CDungeonMap_CheckAtra, (Pointer<DngMap> self, Pointer<Float> pos, Float radius))
    {
        if (world().dunNumber >= 6)
            return 1;
        for (int atlaBall = 0; turn(atlaBall < self->atlaBallCount); atlaBall++)
        {
            if (self->atlaBalls[atlaBall].active && DistVector2(AddressOf(self, atlaBalls[atlaBall]), pos) < radius)
                return 0;
        }
        return 1;
    }

    // void CDungeonMap::buildEventData(int, int, int): the floor's events built (by dunNumber).
    DC_FUNCTION(0x1c8540, "buildEventData__11CDungeonMapFiii", void, CDungeonMap_buildEventData, (Pointer<DngMap> self, int deepFloors, int mapNumber, int keepBoxes))
    {
        Frame<0xe0> frame;
        Pointer<BuildEventDataFrame> buildEventDataFrame(frame + 0x0);
        Pointer<FVector> vector(frame + 0xa0);
        Pointer<FVector> vector2(frame + 0xb0);
        World &w = world();
        if (mapNumber != 1)
            return;
        int flag = 0;
        if (!keepBoxes)
            flag = 1;
        int i = 0;
        int pick = fptosi(4.0f * Float(rand()) / 2.1474836e+09f) + 1;
        while (turn(i < pick + 3))
        {
            SearchiDoPutArea(AddressOf(self, cells[0]), 0, 0, 20, 20, vector);
            int flag2 = 1;
            if (!CDungeonMap_CheckTreasureBox(self, vector, 20.0f))
                flag2 = 0;
            if (!CDungeonMap_CheckAtra(self, vector, 20.0f))
                flag2 = 0;
            if (!CDungeonMap_CheckTrapCircle(self, vector, 20.0f).address && flag2)
            {
                if (100.0f * Float(rand()) / 2.1474836e+09f >= 88.0f && i >= 2)
                {
                    int unit = PresetSmallItemNo_Get(w.dunNumber, deepFloors, flag, 0);
                    if (unit != -1)
                    {
                        int itemTrap = fptosi(6.0f * Float(rand()) / 2.1474836e+09f);
                        if (itemTrap < 0 || itemTrap >= 6)
                            itemTrap = 1;
                        CDungeonMap_SetTreasureBox(self, vector, unit, 0, itemTrap);
                        i++;
                    }
                }
                else
                {
                    int unit = PresetSmallItemNo_Get(w.dunNumber, deepFloors, flag, 1);
                    if (keepBoxes)
                    {
                        if (!i)
                            unit = 233;
                        if (i == 1)
                            unit = 234;
                    }
                    if (unit != -1)
                    {
                        CDungeonMap_SetTreasureBox(self, vector, unit, 1, 0);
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
                flag = 1;
                if (!CDungeonMap_CheckTreasureBox(self, vector2, 20.0f))
                    flag = 0;
                if (!CDungeonMap_CheckAtra(self, vector2, 20.0f))
                    flag = 0;
                if (!CDungeonMap_CheckTrapCircle(self, vector2, 20.0f).address && flag)
                    CDungeonMap_SetupTrapCircle(self, vector2);
            }
        }
        if (!keepBoxes)
            return;
        i = 0;
        int btAtraFloorCyoice = BtAtraFloorCyoice(w.dunNumber, deepFloors, AddressOf(buildEventDataFrame, atlaNos[0]));
        while (turn(i < btAtraFloorCyoice))
        {
            SearchiDoPutArea(AddressOf(self, cells[0]), 0, 0, 20, 20, vector2);
            flag = 1;
            if (!CDungeonMap_CheckTreasureBox(self, vector2, 20.0f))
                flag = 0;
            if (!CDungeonMap_CheckAtra(self, vector2, 20.0f))
                flag = 0;
            if (!CDungeonMap_CheckTrapCircle(self, vector2, 20.0f).address && flag)
            {
                sceVu0CopyVector(AddressOf(self, atlaBalls[self->atlaBallCount]), vector2);
                self->atlaBalls[self->atlaBallCount].bob = 0.0f;
                self->atlaBalls[self->atlaBallCount].atlaNo = buildEventDataFrame->atlaNos[i];
                self->atlaBalls[self->atlaBallCount].active = 1;
                int event = 0;
                while (turn(event < 48) && self->events[event].kind != -1)
                    event++;
                if (event >= 48)
                {
                    printf("ivent buffer over !!\n", vector2);
                    game_exit2(-1);
                }
                self->events[event].kind = 3;
                self->events[event].word0C = 0;
                self->events[event].cellX = 0;
                self->events[event].cellZ = 0;
                self->events[event].index = self->atlaBallCount;
                sceVu0CopyVector(AddressOf(self, events[event].posX), vector2);
                self->events[event].radius = 13.0f;
                self->atlaBallCount++;
                i++;
            }
        }
    }

    // void CDungeonMap::GetRoomLinkInfo(): the rooms' links read.
    DC_FUNCTION(0x1c95d0, "GetRoomLinkInfo__11CDungeonMapFv", void, CDungeonMap_GetRoomLinkInfo, (Pointer<DngMap> self))
    {
        Frame<0x210> frame;
        Pointer<GetRoomLinkInfoFrame> getRoomLinkInfoFrame(frame + 0x0);
        Pointer<FVector> vector(frame + 0x200);
        int roomLink = 0;
        for (int roomLink2 = 0; turn(roomLink2 < 4); roomLink2++)
            self->roomLinks[roomLink2].boxSet = 0;
        for (int cell = 0; turn(cell < 256); cell++)
            g_scanRoomInfoWork->cells[cell] = -1;
        int i = 0;
        int linkX = 0;
        int linkZ = 0;
        for (int i2 = 0; turn(i2 < 16); i2++)
        {
            for (int i3 = 0; turn(i3 < 16); i3++)
            {
                if (self->cells[i3 + i2 * 20].part == 30)
                {
                    linkX = i3;
                    linkZ = i2;
                    break;
                }
            }
        }
        for (int cells = 0; turn(cells < 16); cells++)
        {
            for (int cells2 = 0; turn(cells2 < 16); cells2++)
            {
                if (g_buildMapDat[cells2 + cells * 20].flags & 4)
                {
                    getRoomLinkInfoFrame->cells[i * 2] = cells2;
                    getRoomLinkInfoFrame->cells[i * 2 + 1] = cells;
                    i++;
                    if (i >= 32)
                    {
                        cells = 16;
                        break;
                    }
                }
            }
        }
        int pick = fptosi(Float(i) * Float(rand()) / 2.1474836e+09f);
        int cellX = getRoomLinkInfoFrame->cells[pick * 2];
        int cellZ = getRoomLinkInfoFrame->cells[pick * 2 + 1];
        g_scanRoomInfoWork->cells[cellX + (cellZ << 4)] = 9;
        g_buildMapDat[cellX + cellZ * 20].flags |= 1024;
        self->roomLinks[0].cellX = cellX;
        self->roomLinks[0].cellZ = cellZ;
        self->roomLinks[0].word14 = 0;
        pick = 0;
        if ((g_buildMapDat[cellX + (cellZ - 1) * 20].flags & 2) == 2)
            pick = 1;
        if ((g_buildMapDat[cellX + (cellZ + 1) * 20].flags & 2) == 2)
            pick = 8;
        int flags = g_buildMapDat[cellX + cellZ * 20 + 1].flags & 2;
        if (flags == 2)
            pick = 2;
        int room = g_buildMapDat[cellX + cellZ * 20 - 1].flags & 2;
        if (room == 2)
            pick = 4;
        int part;
        switch (pick)
        {
        case 1:
            part = 36;
            g_scanRoomInfoWork->cells[cellX + ((cellZ - 1) << 4)] = 0;
            g_scanRoomInfoWork->cells[cellX + ((cellZ + 1) << 4)] = 1;
            break;
        case 2:
            part = 37;
            g_scanRoomInfoWork->cells[cellX + (cellZ << 4) + 1] = 0;
            Element(ScanRoomInfoWork, cells, uint32_t((BtLoadMapFileName + ((cellX + (cellZ << 4)) * 4 + 28)).address)) = 1;
            break;
        case 4:
            part = 39;
            g_scanRoomInfoWork->cells[cellX + (cellZ << 4) + 1] = 0;
            Element(ScanRoomInfoWork, cells, uint32_t((BtLoadMapFileName + ((cellX + (cellZ << 4)) * 4 + 28)).address)) = 1;
            break;
        case 8:
            part = 38;
            g_scanRoomInfoWork->cells[cellX + ((cellZ - 1) << 4)] = 0;
            g_scanRoomInfoWork->cells[cellX + ((cellZ + 1) << 4)] = 1;
            break;
        default:
            printf("ERROR !!\n", (cellX + (cellZ << 4)) << 2, room, flags, cellX, cellZ);
            return;
        }
        int flag = 1;
        pick = 0;
        while (turn(flag))
        {
            flag = 0;
            for (cellZ = 1; turn(cellZ < 15); cellZ++)
            {
                for (cellX = 1; turn(cellX < 15); cellX++)
                {
                    int cells = g_scanRoomInfoWork->cells[cellX + (cellZ << 4)];
                    if (cells != -1 && cells != 9)
                    {
                        switch (g_buildMapDat[cellX + cellZ * 20].flags & 7)
                        {
                        case 1:
                            pick = 5;
                            break;
                        case 2:
                            pick = 134;
                            break;
                        case 5:
                            pick = 3;
                            break;
                        }
                        int cellOffset = (cellX + (cellZ - 1) * 20) * 76;
                        if (Pointer<BuildMapCell>(cellOffset + g_buildMapDat.address)->kind != 0xffffffff && g_scanRoomInfoWork->cells[cellX + ((cellZ - 1) << 4)] == -1 && pick & Member(BuildMapCell, flags, uint32_t(cellOffset + AddressOf(g_buildMapDat, flags).address)))
                        {
                            int flag2 = 0;
                            for (int room2 = 0; turn(room2 < 16); room2++)
                            {
                                if (g_buildMapDat[cellX + cellZ * 20].rooms[room2] == 1 && Element(BuildMapCell, rooms, uint32_t(room2 * 4 + (cellOffset + AddressOf(g_buildMapDat, rooms[0]).address))) == 1)
                                    flag2 = 1;
                            }
                            if (flag2)
                            {
                                g_scanRoomInfoWork->cells[cellX + ((cellZ - 1) << 4)] = cells;
                                flag = 1;
                            }
                        }
                        cellOffset = (cellX + (cellZ + 1) * 20) * 76;
                        if (Pointer<BuildMapCell>(cellOffset + g_buildMapDat.address)->kind != 0xffffffff && g_scanRoomInfoWork->cells[cellX + ((cellZ + 1) << 4)] == -1 && pick & Member(BuildMapCell, flags, uint32_t(cellOffset + AddressOf(g_buildMapDat, flags).address)))
                        {
                            int flag2 = 0;
                            for (int room2 = 0; turn(room2 < 16); room2++)
                            {
                                if (g_buildMapDat[cellX + cellZ * 20].rooms[room2] == 1 && Element(BuildMapCell, rooms, uint32_t(room2 * 4 + (cellOffset + AddressOf(g_buildMapDat, rooms[0]).address))) == 1)
                                    flag2 = 1;
                            }
                            if (flag2)
                            {
                                g_scanRoomInfoWork->cells[cellX + ((cellZ + 1) << 4)] = g_scanRoomInfoWork->cells[cellX + (cellZ << 4)];
                                flag = 1;
                            }
                        }
                        if (g_buildMapDat[cellX + cellZ * 20 - 1].kind != 0xffffffff && *(BtLoadMapFileName + ((cellX + (cellZ << 4)) * 4 + 28)).as<uint32_t>() == 0xffffffff && pick & g_buildMapDat[cellX + cellZ * 20 - 1].flags)
                        {
                            int flag2 = 0;
                            for (int room2 = 0; turn(room2 < 16); room2++)
                            {
                                if (g_buildMapDat[cellX + cellZ * 20].rooms[room2] == 1 && g_scanRoomInfoWork->cells[room2 + (cellX + cellZ * 20) * 19 + 239] == 1)
                                    flag2 = 1;
                            }
                            if (flag2)
                            {
                                *(BtLoadMapFileName + ((cellX + (cellZ << 4)) * 4 + 28)).as<uint32_t>() = g_scanRoomInfoWork->cells[cellX + (cellZ << 4)];
                                flag = 1;
                            }
                        }
                        room = g_buildMapDat[cellX + cellZ * 20 + 1].kind;
                        if (room != -1)
                        {
                            room = AddressOf(g_scanRoomInfoWork, cells[1]).address;
                            if (g_scanRoomInfoWork->cells[cellX + (cellZ << 4) + 1] == -1 && pick & g_buildMapDat[cellX + cellZ * 20 + 1].flags)
                            {
                                int flag2 = 0;
                                for (room = 0; turn(room < 16); room++)
                                {
                                    if (g_buildMapDat[cellX + cellZ * 20].rooms[room] == 1 && g_buildMapDat[cellX + cellZ * 20 + 1].rooms[room] == 1)
                                        flag2 = 1;
                                }
                                if (flag2)
                                {
                                    g_scanRoomInfoWork->cells[cellX + (cellZ << 4) + 1] = g_scanRoomInfoWork->cells[cellX + (cellZ << 4)];
                                    flag = 1;
                                }
                            }
                        }
                    }
                }
            }
        }
        int cells = g_scanRoomInfoWork->cells[linkX + ((linkZ + 1) << 4)];
        int room2 = 0;
        flag = 1;
        int rooms;
        for (rooms = 0; turn(rooms < self->roomCount); rooms++)
        {
            room = (rooms << 4) + self.address;
            if (cells == g_scanRoomInfoWork->cells[Pointer<DngRoom>(room + 46416)->x + ((Member(DngRoom, y, uint32_t(room + 46420)) + 1) << 4) + 1])
            {
                getRoomLinkInfoFrame->rooms[room2] = rooms;
                room2++;
            }
        }
        if (!room2)
        {
            printf(0x29bef0, cells, room, rooms, cellX, cellZ);
            flag = 0;
        }
        while (turn(flag))
        {
            room = fptosi(Float(room2) * Float(rand()) / 2.1474836e+09f);
            if (room < 0 || room2 < room)
                room = 0;
            rooms = getRoomLinkInfoFrame->rooms[room];
            SearchiDoPutArea(AddressOf(self, cells[0]), self->rooms[rooms].x, self->rooms[rooms].y, self->rooms[rooms].width, self->rooms[rooms].height, vector);
            int flag2 = 1;
            if (!CDungeonMap_CheckTreasureBox(self, vector, 20.0f))
                flag2 = 0;
            if (!CDungeonMap_CheckAtra(self, vector, 20.0f))
                flag2 = 0;
            if (!CDungeonMap_CheckTrapCircle(self, vector, 20.0f).address && flag2)
            {
                if (CDungeonMap_SetTreasureBox(self, vector, world().dunNumber + 216, 1, 0) == -1)
                    return;
                self->roomLinks[0].boxCellX = (80.0f + vector->x) / 160.0f;
                self->roomLinks[0].boxCellZ = (80.0f + vector->z) / 160.0f;
                cellZ = self->roomLinks[roomLink].cellZ;
                self->cells[self->roomLinks[roomLink].cellX + cellZ * 20].part = part;
                int cellZ2 = self->roomLinks[roomLink].cellZ;
                self->cells[self->roomLinks[roomLink].cellX + cellZ2 * 20].turn = 0;
                self->roomLinks[0].boxSet = 1;
                roomLink++;
                flag = 0;
            }
        }
    }

    // void CDungeonMap::BuildCharaSpecialParts(): the characters' special parts placed on the floor.
    DC_FUNCTION(0x1ca480, "BuildCharaSpecialParts__11CDungeonMapFv", void, CDungeonMap_BuildCharaSpecialParts, (Pointer<DngMap> self))
    {
        Frame<0x250> frame;
        Pointer<BuildCharaSpecialPartsFrame> buildCharaSpecialPartsFrame(frame + 0x0);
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
        int pick2 = fptosi(100.0f * Float(rand()) / 2.1474836e+09f);
        if (!w.dunNumber && w.dunStatus->floor < 8)
            pick2 = 0;
        if (w.dunStatus->partySize >= 2 && pick2 >= 51)
        {
            int partCount = CDungeonMap_CreatPartsList(self, AddressOf(buildCharaSpecialPartsFrame, cells[0]), 64, 0, -1);
            if (partCount > 0)
            {
                pick2 = fptosi(Float(partCount) * Float(rand()) / 2.1474836e+09f);
                self->cells[buildCharaSpecialPartsFrame->cells[pick2 * 2] + buildCharaSpecialPartsFrame->cells[pick2 * 2 + 1] * 20].part = 59;
            }
        }
        pick2 = fptosi(100.0f * Float(rand()) / 2.1474836e+09f);
        Pointer<CDngStatusData> dunStatus = w.dunStatus;
        int floor = dunStatus->floor;
        switch (w.dunNumber)
        {
        case 3:
        {
            if (dunStatus->partySize >= 3 && pick2 < 20)
            {
                int partCount = CDungeonMap_CreatPartsList(self, AddressOf(buildCharaSpecialPartsFrame, cells[0]), 64, 9, 12);
                if (partCount > 0)
                {
                    int pick = fptosi(Float(partCount) * Float(rand()) / 2.1474836e+09f);
                    self->cells[buildCharaSpecialPartsFrame->cells[pick * 2] + buildCharaSpecialPartsFrame->cells[pick * 2 + 1] * 20].part += 51;
                    return;
                }
            }
            if (w.dunStatus->partySize >= 4 && pick2 < 40)
            {
                int partCount = CDungeonMap_CreatPartsList(self, AddressOf(buildCharaSpecialPartsFrame, cells[0]), 64, 9, 12);
                if (partCount > 0)
                {
                    int pick = fptosi(Float(partCount) * Float(rand()) / 2.1474836e+09f);
                    self->cells[buildCharaSpecialPartsFrame->cells[pick * 2] + buildCharaSpecialPartsFrame->cells[pick * 2 + 1] * 20].part += 55;
                    return;
                }
            }
            if (w.dunStatus->partySize < 5)
                return;
            if (pick2 < 40)
                return;
            if (floor < 9)
                return;
            int partCount = CDungeonMap_CreatPartsList(self, AddressOf(buildCharaSpecialPartsFrame, cells[0]), 64, 0, -1);
            if (partCount <= 0)
                return;
            int pick = fptosi(Float(partCount) * Float(rand()) / 2.1474836e+09f);
            self->cells[buildCharaSpecialPartsFrame->cells[pick * 2] + buildCharaSpecialPartsFrame->cells[pick * 2 + 1] * 20].part = 68;
            return;
        }
        case 4:
        {
            if (dunStatus->partySize >= 3 && pick2 < 10)
            {
                int partCount = CDungeonMap_CreatPartsList(self, AddressOf(buildCharaSpecialPartsFrame, cells[0]), 64, 9, 12);
                if (partCount > 0)
                {
                    int pick = fptosi(Float(partCount) * Float(rand()) / 2.1474836e+09f);
                    self->cells[buildCharaSpecialPartsFrame->cells[pick * 2] + buildCharaSpecialPartsFrame->cells[pick * 2 + 1] * 20].part += 51;
                    return;
                }
            }
            if (w.dunStatus->partySize >= 4 && pick2 < 20)
            {
                int partCount = CDungeonMap_CreatPartsList(self, AddressOf(buildCharaSpecialPartsFrame, cells[0]), 64, 9, 12);
                if (partCount > 0)
                {
                    int pick = fptosi(Float(partCount) * Float(rand()) / 2.1474836e+09f);
                    self->cells[buildCharaSpecialPartsFrame->cells[pick * 2] + buildCharaSpecialPartsFrame->cells[pick * 2 + 1] * 20].part += 55;
                    return;
                }
            }
            if (w.dunStatus->partySize >= 5 && pick2 < 30)
            {
                int partCount = CDungeonMap_CreatPartsList(self, AddressOf(buildCharaSpecialPartsFrame, cells[0]), 64, 0, -1);
                if (partCount > 0)
                {
                    int pick = fptosi(Float(partCount) * Float(rand()) / 2.1474836e+09f);
                    self->cells[buildCharaSpecialPartsFrame->cells[pick * 2] + buildCharaSpecialPartsFrame->cells[pick * 2 + 1] * 20].part = 68;
                    return;
                }
            }
            if (w.dunStatus->partySize < 6)
                return;
            if (pick2 < 41)
                return;
            if (floor < 8)
                return;
            int partCount = CDungeonMap_CreatPartsList(self, AddressOf(buildCharaSpecialPartsFrame, cells[0]), 64, 0, -1);
            if (partCount <= 0)
                return;
            int pick = fptosi(Float(partCount) * Float(rand()) / 2.1474836e+09f);
            self->cells[buildCharaSpecialPartsFrame->cells[pick * 2] + buildCharaSpecialPartsFrame->cells[pick * 2 + 1] * 20].part = 69;
            return;
        }
        case 5:
        {
            if (dunStatus->partySize >= 3 && pick2 < 10)
            {
                int partCount = CDungeonMap_CreatPartsList(self, AddressOf(buildCharaSpecialPartsFrame, cells[0]), 64, 9, 12);
                if (partCount > 0)
                {
                    int pick = fptosi(Float(partCount) * Float(rand()) / 2.1474836e+09f);
                    self->cells[buildCharaSpecialPartsFrame->cells[pick * 2] + buildCharaSpecialPartsFrame->cells[pick * 2 + 1] * 20].part += 51;
                    return;
                }
            }
            if (w.dunStatus->partySize >= 4 && pick2 < 20)
            {
                int partCount = CDungeonMap_CreatPartsList(self, AddressOf(buildCharaSpecialPartsFrame, cells[0]), 64, 9, 12);
                if (partCount > 0)
                {
                    int pick = fptosi(Float(partCount) * Float(rand()) / 2.1474836e+09f);
                    self->cells[buildCharaSpecialPartsFrame->cells[pick * 2] + buildCharaSpecialPartsFrame->cells[pick * 2 + 1] * 20].part += 55;
                    return;
                }
            }
            if (w.dunStatus->partySize >= 5 && pick2 < 30)
            {
                int partCount = CDungeonMap_CreatPartsList(self, AddressOf(buildCharaSpecialPartsFrame, cells[0]), 64, 0, -1);
                if (partCount > 0)
                {
                    int pick = fptosi(Float(partCount) * Float(rand()) / 2.1474836e+09f);
                    self->cells[buildCharaSpecialPartsFrame->cells[pick * 2] + buildCharaSpecialPartsFrame->cells[pick * 2 + 1] * 20].part = 68;
                    return;
                }
            }
            if (w.dunStatus->partySize < 6)
                return;
            if (pick2 < 41)
                return;
            int partCount = CDungeonMap_CreatPartsList(self, AddressOf(buildCharaSpecialPartsFrame, cells[0]), 64, 0, -1);
            if (partCount <= 0)
                return;
            int pick = fptosi(Float(partCount) * Float(rand()) / 2.1474836e+09f);
            self->cells[buildCharaSpecialPartsFrame->cells[pick * 2] + buildCharaSpecialPartsFrame->cells[pick * 2 + 1] * 20].part = 69;
            return;
        }
        }
        if (w.dunNumber != 2)
        {
            if (w.dunNumber != 1)
                return;
            if (dunStatus->partySize < 3)
                return;
            if (pick2 < 11)
                return;
            if (floor < 9)
                return;
            int partCount = CDungeonMap_CreatPartsList(self, AddressOf(buildCharaSpecialPartsFrame, cells[0]), 64, 9, 12);
            if (partCount <= 0)
                return;
            int pick = fptosi(Float(partCount) * Float(rand()) / 2.1474836e+09f);
            self->cells[buildCharaSpecialPartsFrame->cells[pick * 2] + buildCharaSpecialPartsFrame->cells[pick * 2 + 1] * 20].part += 51;
            return;
        }
        if (dunStatus->partySize >= 3 && pick2 < 40)
        {
            int partCount = CDungeonMap_CreatPartsList(self, AddressOf(buildCharaSpecialPartsFrame, cells[0]), 64, 9, 12);
            if (partCount > 0)
            {
                int pick = fptosi(Float(partCount) * Float(rand()) / 2.1474836e+09f);
                self->cells[buildCharaSpecialPartsFrame->cells[pick * 2] + buildCharaSpecialPartsFrame->cells[pick * 2 + 1] * 20].part += 51;
                return;
            }
        }
        if (w.dunStatus->partySize < 4)
            return;
        if (pick2 < 40)
            return;
        if (floor < 9)
            return;
        int partCount = CDungeonMap_CreatPartsList(self, AddressOf(buildCharaSpecialPartsFrame, cells[0]), 64, 9, 12);
        if (partCount <= 0)
            return;
        pick2 = fptosi(Float(partCount) * Float(rand()) / 2.1474836e+09f);
        self->cells[buildCharaSpecialPartsFrame->cells[pick2 * 2] + buildCharaSpecialPartsFrame->cells[pick2 * 2 + 1] * 20].part += 55;
    }

    // int SearchiDoPutArea(MAPPARTS *, int, int, int, int, float *): a free area to put something in.
    DC_FUNCTION(0x1c03c0, "SearchiDoPutArea__FP8MAPPARTSiiiiPf", void, SearchiDoPutArea, (Pointer<CMapParts> cells, int column, int row, int columns, int rows, Pointer<FVector> vector))
    {
        Frame<0x2620> frame;
        Pointer<SearchiDoPutAreaFrame> searchiDoPutAreaFrame(frame + 0x0);
        Pointer<uint8_t> bytes(frame + 0x0);
        World &w = world();
        searchiDoPutAreaFrame->cells = cells;
        searchiDoPutAreaFrame->column = column;
        searchiDoPutAreaFrame->row = row;
        searchiDoPutAreaFrame->columns = columns;
        searchiDoPutAreaFrame->rows = rows;
        int count = 0;
        searchiDoPutAreaFrame->putTable = Pointer<PutAreaRecord>(ItemFreeAreaAll[w.dunNumber]);
        for (int row2 = searchiDoPutAreaFrame->row; turn(row2 < int(searchiDoPutAreaFrame->row + searchiDoPutAreaFrame->rows)); row2++)
        {
            for (int column2 = searchiDoPutAreaFrame->column; turn(column2 < int(searchiDoPutAreaFrame->column + searchiDoPutAreaFrame->columns)); column2++)
            {
                searchiDoPutAreaFrame->cellPart = Pointer<DngCell>(searchiDoPutAreaFrame->cells.address + row2 * 320 + column2 * 16)->part;
                searchiDoPutAreaFrame->cellDirection = Pointer<DngCell>(searchiDoPutAreaFrame->cells.address + row2 * 320 + column2 * 16)->turn;
                int i = 0;
                for (;;)
                {
                    int part = searchiDoPutAreaFrame->putTable[i].part;
                    if (part == -1 || count >= 196)
                        break;
                    loopTurned();
                    if (searchiDoPutAreaFrame->cellPart == part)
                    {
                        for (int chest = 0; turn(chest < searchiDoPutAreaFrame->putTable[i].boxCount); chest++)
                        {
                            int i2 = searchiDoPutAreaFrame->putTable[i].direction + searchiDoPutAreaFrame->cellDirection;
                            if (i2 >= 4)
                                i2 -= 4;
                            Float angle = 3.1415927f * (90.0f * Float(4 - i2)) / 180.0f;
                            Pointer<PutAreaRecord> putTable = searchiDoPutAreaFrame->putTable;
                            searchiDoPutAreaFrame->cornerX[0] = 10.0f * putTable[i].boxes[chest].x0;
                            searchiDoPutAreaFrame->cornerY[0] = 10.0f * putTable[i].boxes[chest].y0;
                            searchiDoPutAreaFrame->cornerZ[0] = 10.0f * putTable[i].boxes[chest].z0;
                            searchiDoPutAreaFrame->cornerX[3] = 10.0f * putTable[i].boxes[chest].x1;
                            searchiDoPutAreaFrame->cornerY[3] = 10.0f * putTable[i].boxes[chest].y1;
                            searchiDoPutAreaFrame->cornerZ[3] = 10.0f * putTable[i].boxes[chest].z1;
                            searchiDoPutAreaFrame->cornerX[1] = searchiDoPutAreaFrame->cornerX[3];
                            searchiDoPutAreaFrame->cornerY[1] = searchiDoPutAreaFrame->cornerY[0];
                            searchiDoPutAreaFrame->cornerZ[1] = searchiDoPutAreaFrame->cornerZ[0];
                            searchiDoPutAreaFrame->cornerX[2] = searchiDoPutAreaFrame->cornerX[0];
                            searchiDoPutAreaFrame->cornerY[2] = searchiDoPutAreaFrame->cornerY[0];
                            searchiDoPutAreaFrame->cornerZ[2] = searchiDoPutAreaFrame->cornerZ[3];
                            for (int i3 = 0; turn(i3 < 4); i3++)
                            {
                                if (count < 196)
                                {
                                    searchiDoPutAreaFrame->cornerOffset = i3 << 2;
                                    Float sine = sinf(angle);
                                    Float cornerZ = Pointer<SearchiDoPutAreaFrame>(searchiDoPutAreaFrame->cornerOffset + bytes.address)->cornerZ[0];
                                    Float cosine = cosf(angle);
                                    Float cornerX = Pointer<SearchiDoPutAreaFrame>(searchiDoPutAreaFrame->cornerOffset + bytes.address)->cornerX[0];
                                    searchiDoPutAreaFrame->pointOffset = count * 48;
                                    searchiDoPutAreaFrame->pointCorner = i3 * 12;
                                    int pointCorner = searchiDoPutAreaFrame->pointCorner;
                                    int pointOffset = searchiDoPutAreaFrame->pointOffset;
                                    Pointer<SearchiDoPutAreaFrame>(pointCorner + pointOffset + bytes.address)->points[0] = -cornerZ * sine - cornerX * cosine;
                                    sine = -cornerX * sinf(angle);
                                    cosine = cosf(angle);
                                    int pointCorner2 = searchiDoPutAreaFrame->pointCorner;
                                    int pointOffset2 = searchiDoPutAreaFrame->pointOffset;
                                    Pointer<SearchiDoPutAreaFrame>(pointCorner2 + pointOffset2 + bytes.address)->points[2] = sine + cornerZ * cosine;
                                    Float points = Pointer<SearchiDoPutAreaFrame>(pointCorner + pointOffset + bytes.address)->points[0] * -1.0f;
                                    Pointer<SearchiDoPutAreaFrame>(pointCorner + pointOffset + bytes.address)->points[0] = points;
                                    Pointer<SearchiDoPutAreaFrame>(pointCorner + pointOffset + bytes.address)->points[0] = points + 160.0f * Float(column2);
                                    Pointer<SearchiDoPutAreaFrame>(pointCorner2 + pointOffset2 + bytes.address)->points[2] += 160.0f * Float(row2);
                                    Pointer<SearchiDoPutAreaFrame>(pointCorner2 + pointOffset2 + bytes.address)->points[1] = Pointer<SearchiDoPutAreaFrame>(searchiDoPutAreaFrame->cornerOffset + bytes.address)->cornerY[0];
                                }
                            }
                            count++;
                            if (count >= 196)
                                break;
                        }
                    }
                    i++;
                }
            }
        }
        int pick = fptosi(Float(count) * Float(rand()) / 2.1474836e+09f);
        Float points = searchiDoPutAreaFrame->points[pick * 12];
        Float minX = points;
        Float points2 = searchiDoPutAreaFrame->points[pick * 12 + 2];
        Float minZ = points2;
        for (int i = 1; turn(i < 4); i++)
        {
            Float points3 = searchiDoPutAreaFrame->points[i * 3 + pick * 12];
            if (minX > points3)
                minX = points3;
            if (points < points3)
                points = points3;
            points3 = searchiDoPutAreaFrame->points[i * 3 + pick * 12 + 2];
            if (minZ > points3)
                minZ = points3;
            if (points2 < points3)
                points2 = points3;
        }
        vector->x = minX + (points - minX) * Float(rand()) / 2.1474836e+09f;
        vector->y = searchiDoPutAreaFrame->points[pick * 12 + 1];
        vector->z = minZ + (points2 - minZ) * Float(rand()) / 2.1474836e+09f;
        vector->w = 1.0f;
    }

    // int CDungeonEventMan::CheckCollisionDataHit(int): whether an event's collision is hit (dunCollision).
    DC_FUNCTION(0x1ccba0, "CheckCollisionDataHit__16CDungeonEventManFi", int, CDungeonEventMan_CheckCollisionDataHit, (Pointer<CDungeonEventMan> self, int slot))
    {
        Frame<0xa0> frame;
        Pointer<FVector> entries(frame + 0x90);
        int hitKind = self->slots[slot].event->hitKind;
        int element = self->slots[slot].event->element;
        if (hitKind != -1)
        {
            for (int entry = 0; turn(entry < 96); entry++)
            {
                Pointer<CCollisionData> dunCollision = world().dunCollision;
                if (dunCollision->used[entry] && hitKind == dunCollision->entries[entry].tagKind && (element == -1 || element == dunCollision->entries[entry].tagId))
                {
                    sceVu0CopyVector(entries, AddressOf(dunCollision, entries[entry]));
                    Pointer<CDungeonEvent> dungeonEvent = AddressOf(self, events[slot]);
                    if (DistVector2(entries, dungeonEvent.address + 4112) <= self->slots[slot].event->radius)
                        return int((dungeonEvent + 64).address);
                }
            }
        }
        return 0;
    }

    // void CDungeonMap::DrawMiniMap(float *, float): the floor's mini map drawn (by the HUD's hook).
    DC_FUNCTION(0x1c3180, "DrawMiniMap__11CDungeonMapFPff", void, CDungeonMap_DrawMiniMap, (Pointer<DngMap> self, Pointer<FVector> vector, Float titleSpin))
    {
        Frame<0x190> frame;
        Pointer<DrawMiniMapFrame> drawMiniMapFrame(frame + 0x0);
        Pointer<uint8_t> bytes(frame + 0x0);
        Pointer<IntRect> intRect(frame + 0x110);
        World &w = world();
        int minimapMode = w.dunStatus->minimapMode;
        if (minimapMode == 3)
            return;
        copyBytes(frame + 0x184, 0x2a1fc0 /* 32, 64, 96 */, 3);
        copyBytes(frame + 0x188, 0x2a1fc4 /* 96, 128, 162 */, 3);
        copyBytes(frame + 0x18c, 0x2a1fc8 /* 64, 96, 162 */, 3);
        drawMiniMapFrame->cellValue = drawMiniMapFrame->modeTable0[minimapMode];
        int modeTable = drawMiniMapFrame->modeTable1[minimapMode];
        int modeTable2 = drawMiniMapFrame->modeTable2[minimapMode];
        drawMiniMapFrame->savedMapReady = w.dunMapReady;
        drawMiniMapFrame->savedMasuisyou = w.equipMasuisyou;
        if (w.debugStatus.miniMapView)
        {
            w.dunMapReady = 1;
            w.equipMasuisyou = 1;
        }
        int flag = 0;
        if (!w.dunMapReady)
            flag = 1;
        Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, "minimap1", -1);
        Pointer<CTexture> texture2 = CTextureManager_GetTexture2(TexManager, "itempack", -1);
        int cellValue;
        for (int i = 0; turn(i < 20); i++)
        {
            for (int i2 = 0; turn(i2 < 20); i2++)
            {
                int cellMarks = self->cellMarks[i2 + i * 20];
                if (!flag && !cellMarks)
                {
                    cellMarks = 1;
                    cellValue = drawMiniMapFrame->cellValue;
                }
                else
                    cellValue = modeTable & 255;
                int part = self->cells[i2 + i * 20].part;
                if (part != -1 && cellMarks == 1)
                {
                    int mapShape = self->cells[i2 + i * 20].turn + self->parts[part].mapShape;
                    int i3 = mapShape & 7;
                    if (mapShape < 0 && i3)
                        i3 -= 8;
                    set2DSprite6(0, texture, Rect((i2 << 4) + 380, (i << 4) + 64, 16, 16), Rect(i3 << 4, (mapShape >> 3) << 4, 16, 16), cellValue, cellValue, cellValue, modeTable2);
                }
            }
        }
        vector->x *= 0.1f;
        vector->z *= 0.1f;
        *intRect = {88, 96, 12, 12};
        int y = fptosi(8.0f + (64.0f + vector->z));
        Float x = 8.0f + (380.0f + vector->x);
        fptosi(x);
        set2DSprite5(0, texture2, Rect(fptosi(x), y, 12, 12), intRect, 7, 7, titleSpin);
        for (int trapCircle = 0; turn(trapCircle < 3); trapCircle++)
        {
            if (self->trapCircles[trapCircle].active)
            {
                Float posX = self->trapCircles[trapCircle].posX;
                int mapX = fptosi(0.1f * posX);
                Float posZ = self->trapCircles[trapCircle].posZ;
                int mapY = fptosi(0.1f * posZ);
                int cellX = fptosi((80.0f + posX) / 160.0f);
                int cellZ = fptosi((80.0f + posZ) / 160.0f);
                int cellMarks = self->cellMarks[cellX + cellZ * 20];
                if (w.equipMasuisyou == 1)
                    cellMarks = 1;
                if (self->cells[cellX + cellZ * 20].part != -1 && cellMarks == 1)
                {
                    set2DSprite3(0, texture2, Rect(mapX + 384, mapY + 68, 8, 8), Rect(88, 112, 8, 8), modeTable2);
                }
            }
        }
        for (int chest = 0; turn(chest < 24); chest++)
        {
            if (self->treasureBoxes[chest].used && self->treasureBoxes[chest].closed)
            {
                Float posX = self->treasureBoxes[chest].posX;
                int mapX = fptosi(0.1f * posX);
                Float posZ = self->treasureBoxes[chest].posZ;
                int mapY = fptosi(0.1f * posZ);
                int cellX = fptosi((80.0f + posX) / 160.0f);
                int cellZ = fptosi((80.0f + posZ) / 160.0f);
                int cellMarks = self->cellMarks[cellX + cellZ * 20];
                if (w.equipMasuisyou == 1)
                    cellMarks = 1;
                if (self->cells[cellX + cellZ * 20].part != -1 && cellMarks == 1)
                {
                    set2DSprite3(0, texture2, Rect(mapX + 384, mapY + 68, 8, 8), Rect(80, 96, 8, 8), modeTable2);
                }
            }
        }
        for (int atlaBall = 0; turn(atlaBall < 8); atlaBall++)
        {
            if (self->atlaBalls[atlaBall].active)
            {
                Float posX = self->atlaBalls[atlaBall].posX;
                int mapX = fptosi(0.1f * posX);
                Float posZ = self->atlaBalls[atlaBall].posZ;
                int mapY = fptosi(0.1f * posZ);
                int cellX = fptosi((80.0f + posX) / 160.0f);
                int cellZ = fptosi((80.0f + posZ) / 160.0f);
                int cellMarks = self->cellMarks[cellX + cellZ * 20];
                if (w.equipMasuisyou == 1)
                    cellMarks = 1;
                if (self->cells[cellX + cellZ * 20].part != -1 && cellMarks == 1)
                {
                    set2DSprite3(0, texture2, Rect(mapX + 384, mapY + 68, 8, 8), Rect(72, 104, 8, 8), modeTable2);
                }
            }
        }
        w.dunMapReady = drawMiniMapFrame->savedMapReady;
        w.equipMasuisyou = drawMiniMapFrame->savedMasuisyou;
    }

    // int CDungeonMap::SetCharaDoor(int): the doors near the character set.
    DC_FUNCTION(0x1cb230, "SetCharaDoor__11CDungeonMapFi", int, CDungeonMap_SetCharaDoor, (Pointer<DngMap> self, int limitZone))
    {
        Frame<0x230> frame;
        Pointer<SetCharaDoorFrame> setCharaDoorFrame(frame + 0x0);
        if (uint32_t(limitZone) >= 6)
            return 0;
        jumpTable();
        switch (limitZone)
        {
        case 0:
        {
            if (world().dunStatus->partySize < 2)
                return 0;
            int partCount = CDungeonMap_CreatPartsList(self, AddressOf(setCharaDoorFrame, cells[0]), 64, 0, -1);
            if (partCount <= 0)
                return partCount;
            int pick = fptosi(Float(partCount) * Float(rand()) / 2.1474836e+09f);
            self->cells[setCharaDoorFrame->cells[pick * 2] + setCharaDoorFrame->cells[pick * 2 + 1] * 20].part = 59;
            return partCount;
        }
        case 1:
        {
            int partCount = CDungeonMap_CreatPartsList(self, AddressOf(setCharaDoorFrame, cells[0]), 64, 9, 12);
            if (partCount <= 0)
                return partCount;
            int pick = fptosi(Float(partCount) * Float(rand()) / 2.1474836e+09f);
            self->cells[setCharaDoorFrame->cells[pick * 2] + setCharaDoorFrame->cells[pick * 2 + 1] * 20].part += 46;
            return partCount;
        }
        case 2:
        {
            int partCount = CDungeonMap_CreatPartsList(self, AddressOf(setCharaDoorFrame, cells[0]), 64, 9, 12);
            if (partCount <= 0)
                return partCount;
            int pick = fptosi(Float(partCount) * Float(rand()) / 2.1474836e+09f);
            self->cells[setCharaDoorFrame->cells[pick * 2] + setCharaDoorFrame->cells[pick * 2 + 1] * 20].part += 51;
            return partCount;
        }
        case 3:
        {
            int partCount = CDungeonMap_CreatPartsList(self, AddressOf(setCharaDoorFrame, cells[0]), 64, 9, 12);
            if (partCount <= 0)
                return partCount;
            int pick = fptosi(Float(partCount) * Float(rand()) / 2.1474836e+09f);
            self->cells[setCharaDoorFrame->cells[pick * 2] + setCharaDoorFrame->cells[pick * 2 + 1] * 20].part += 55;
            return partCount;
        }
        case 4:
        {
            int partCount = CDungeonMap_CreatPartsList(self, AddressOf(setCharaDoorFrame, cells[0]), 64, 0, -1);
            if (partCount <= 0)
                return partCount;
            int pick = fptosi(Float(partCount) * Float(rand()) / 2.1474836e+09f);
            self->cells[setCharaDoorFrame->cells[pick * 2] + setCharaDoorFrame->cells[pick * 2 + 1] * 20].part = 68;
            return partCount;
        }
        default:
        {
            int partCount = CDungeonMap_CreatPartsList(self, AddressOf(setCharaDoorFrame, cells[0]), 64, 0, -1);
            if (partCount <= 0)
                return partCount;
            int pick = fptosi(Float(partCount) * Float(rand()) / 2.1474836e+09f);
            self->cells[setCharaDoorFrame->cells[pick * 2] + setCharaDoorFrame->cells[pick * 2 + 1] * 20].part = 69;
            return partCount;
        }
        }
    }

    // CDungeonMap::DrawNPCDraw(): it calls sceVu0CopyVector, CTextureManager::ReloadTexture, CCharacter::TextureAnime.
    DC_FUNCTION(0x1c1f80, "DrawNPCDraw__11CDungeonMapFv", void, CDungeonMap_DrawNPCDraw, (Pointer<DngMap> self))
    {
        Frame<0x90> frame;
        Pointer<FVector> position(frame + 0x70);
        Pointer<FVector> vector(frame + 0x80);
        for (int npc = 0; turn(npc < 4); npc++)
        {
            for (int drawCount = 0; turn(drawCount < self->npcs[npc].drawCount); drawCount++)
            {
                if (!self->npcs[npc].rootFrame)
                    break;
                Pointer<FVector> vector2 = AddressOf(self, npcs[npc].drawPlaces[drawCount]);
                sceVu0CopyVector(position, vector2);
                sceVu0CopyVector(vector, vector2);
                position->x += self->npcs[npc].place.x;
                position->y += self->npcs[npc].place.y;
                position->z += self->npcs[npc].place.z;
                position->w = 1.0f;
                self->npcs[npc].vtable->setPositionPtr(AddressOf(self, npcs[npc]), position);
                int drawDirs = self->npcs[npc].drawDirs[drawCount];
                if (drawDirs >= 4)
                    drawDirs -= 3;
                if (drawDirs == 3)
                    drawDirs = -1;
                Float y = 3.1415927f * (-90.0f * Float(drawDirs)) / 180.0f + self->npcs[npc].turn.y;
                if (y > 3.1415927f)
                    y -= 6.2831855f;
                if (y < -3.1415927f)
                    y += 6.2831855f;
                self->npcs[npc].vtable->setRotationXyz(AddressOf(self, npcs[npc]), 0.0f, y, 0.0f);
                CTextureManager_ReloadTexture(TexManager, 0, npc + 64);
                CCharacter_TextureAnime(AddressOf(self, npcs[npc]), npc + 64);
                self->npcs[npc].vtable->draw(AddressOf(self, npcs[npc]));
            }
        }
    }

    // CDungeonMap::StepNPC(): a leaf (no calls).
    DC_FUNCTION(0x1c21f0, "StepNPC__11CDungeonMapFv", void, CDungeonMap_StepNPC, (Pointer<DngMap> self))
    {
        for (int npc = 0; turn(npc < 4); npc++)
        {
            if (self->npcs[npc].setUp && self->npcs[npc].on && self->npcs[npc].rootFrame && self->npcs[npc].word11DC != 0xffffffff)
                self->npcs[npc].vtable->step(AddressOf(self, npcs[npc]));
        }
    }

    // CDungeonMap::NPCSetMotion(int, int): a leaf (no calls).
    DC_FUNCTION(0x1c22b0, "NPCSetMotion__11CDungeonMapFii", void, CDungeonMap_NPCSetMotion, (Pointer<DngMap> self, int npc, int motionNo))
    {
        self->npcs[npc].motionNo = motionNo;
        self->npcs[npc].motionFlags = 0;
        self->npcs[npc].motionOverride = -1.0f;
    }

    // CDungeonMap::NPCSetMotion(int, int, float, int): a leaf (no calls).
    DC_FUNCTION(0x1c22f0, "NPCSetMotion__11CDungeonMapFiifi", void, CDungeonMap_NPCSetMotion2, (Pointer<DngMap> self, int npc, int motionNo, Float motionOverride, int motionFlags))
    {
        self->npcs[npc].motionNo = motionNo;
        self->npcs[npc].motionFlags = motionFlags;
        self->npcs[npc].motionOverride = -1.0f;
        self->npcs[npc].motionOverride = motionOverride;
    }

    // CDungeonMap::GetFrameSearch(char *): it calls CDungeonParts::GetSearchFrame.
    DC_FUNCTION(0x1c2330, "GetFrameSearch__11CDungeonMapFPc", int, CDungeonMap_GetFrameSearch, (Pointer<DngMap> self, Pointer<char> stackString))
    {
        for (int i = 0; turn(i < 72); i++)
        {
            Pointer<CFrame> searchFrame = CDungeonParts_GetSearchFrame(AddressOf(self, parts[i]), stackString);
            if (searchFrame)
                return searchFrame.address;
        }
        return 0;
    }

    // CDungeonMap::DrawMapFreeStyle(): it calls CDungeonMap::ClearNPC_Cash, CDungeonParts::Draw,
    // CDungeonMap::ReservNPC_Draw.
    DC_FUNCTION(0x1c23c0, "DrawMapFreeStyle__11CDungeonMapFv", void, CDungeonMap_DrawMapFreeStyle, (Pointer<DngMap> self))
    {
        CDungeonMap_ClearNPC_Cash(self);
        for (int part = 0; turn(self->parts[part].subFrames[0]); part++)
        {
            self->parts[part].posX = 0.0f;
            self->parts[part].posY = 0.0f;
            self->parts[part].posZ = 0.0f;
            self->parts[part].posW = 1.0f;
            self->parts[part].turns = 0;
            CDungeonParts_Draw(AddressOf(self, parts[part]));
            for (int npc = 0; turn(npc < 4); npc++)
            {
                if (self->npcs[npc].part == part)
                    CDungeonMap_ReservNPC_Draw(self, npc, 0.0f, 0.0f, 0.0f, 0);
            }
        }
    }

    // CDungeonMap::DrawMapCalc(int): it calls CDungeonParts::DrawCalc.
    DC_FUNCTION(0x1c24c0, "DrawMapCalc__11CDungeonMapFi", void, CDungeonMap_DrawMapCalc, (Pointer<DngMap> self, int mapNumber))
    {
        if (mapNumber != 1)
        {
            for (int part = 0; turn(self->parts[part].subFrames[0]); part++)
                CDungeonParts_DrawCalc(AddressOf(self, parts[part]), 0, 0, 0, mapNumber);
            return;
        }
        for (int i = 0; turn(i < 20); i++)
        {
            for (int i2 = 0; turn(i2 < 20); i2++)
            {
                if (self->cells[i2 + i * 20].part != -1)
                {
                    self->parts[self->cells[i2 + i * 20].part].turns = self->cells[i2 + i * 20].turn;
                    int part = self->cells[i2 + i * 20].part;
                    self->parts[part].posX = 160.0f * Float(i2);
                    self->parts[part].posY = 0.0f;
                    self->parts[part].posZ = 160.0f * Float(i);
                    self->parts[part].posW = 1.0f;
                    part = self->cells[i2 + i * 20].part;
                    CDungeonParts_DrawCalc(AddressOf(self, parts[part]), i2, i, self->cells[i2 + i * 20].turn, mapNumber);
                }
            }
        }
    }

    // CDungeonMap::DrawBGModel(CCamera *): it calls CCamera::GetPos, CFrame::SetPosition, MGDraw.
    DC_FUNCTION(0x1c2fc0, "DrawBGModel__11CDungeonMapFP7CCamera", void, CDungeonMap_DrawBGModel, (Pointer<DngMap> self, Pointer<CCamera> camera2))
    {
        Frame<0x50> frame;
        Pointer<FVector> pos(frame + 0x40);
        CCamera_GetPos(camera2, pos);
        pos->y = 0.0f;
        for (int bgModel = 0; turn(bgModel < 6); bgModel++)
        {
            Pointer<CFrame> bgModels(self->bgModels[bgModel]);
            if (bgModels)
            {
                CFrame_SetPosition(bgModels, pos);
                MGDraw(self->bgModels[bgModel]);
            }
        }
    }

    // CDungeonMap::DrawDummyModel(CCamera *): it calls CCamera::GetPos, DistVector, CFrame::SetPosition, MGDraw.
    DC_FUNCTION(0x1c3060, "DrawDummyModel__11CDungeonMapFP7CCamera", void, CDungeonMap_DrawDummyModel, (Pointer<DngMap> self, Pointer<CCamera> camera2))
    {
        Frame<0x60> frame;
        Pointer<FVector> pos(frame + 0x50);
        if (!self->dummyCount)
            return;
        CCamera_GetPos(camera2, pos);
        for (int dummyKind = 0; turn(dummyKind < self->dummyCount); dummyKind++)
        {
            if (self->dummyModels[int(self->dummyKinds[dummyKind])])
            {
                Pointer<FVector> vector = AddressOf(self, dummyPlaces[dummyKind]);
                Float distance = DistVector2(vector, pos);
                if (distance < 160.0f * (1.0f + self->viewLevel))
                {
                    CFrame_SetPosition(self->dummyModels[int(self->dummyKinds[dummyKind])], vector);
                    MGDraw(self->dummyModels[int(self->dummyKinds[dummyKind])]);
                }
            }
        }
    }

    // CDungeonMap::checkMask(float, float): it calls fptosi.
    DC_FUNCTION(0x1c39c0, "checkMask__11CDungeonMapFff", void, CDungeonMap_checkMask, (Pointer<DngMap> self, Float x, Float z))
    {
        int room = -1;
        int cellX = fptosi((80.0f + x) / 160.0f);
        int cellZ = fptosi((80.0f + z) / 160.0f);
        for (int room2 = 0; turn(room2 < self->roomCount); room2++)
        {
            if (cellX >= self->rooms[room2].x && cellX < self->rooms[room2].x + self->rooms[room2].width)
            {
                int y = self->rooms[room2].y;
                if (cellZ >= y && cellZ < y + self->rooms[room2].height)
                    room = room2;
            }
        }
        if (room != -1 && !self->roomsSeen[room] && self->rooms[room].width)
        {
            self->roomsSeen[room] = 1;
            for (int y = self->rooms[room].y; turn(y < int(self->rooms[room].y + self->rooms[room].height)); y++)
            {
                for (int x2 = self->rooms[room].x; turn(x2 < self->rooms[room].x + self->rooms[room].width); x2++)
                    self->cellMarks[x2 + y * 20] = 1;
            }
        }
        self->cellMarks[cellX + cellZ * 20] = 1;
    }

    // CDungeonMap::FlushCheckMask(): a leaf (no calls).
    DC_FUNCTION(0x1c3c00, "FlushCheckMask__11CDungeonMapFv", void, CDungeonMap_FlushCheckMask, (Pointer<DngMap> self))
    {
        for (int cellMark = 0; turn(cellMark < 400); cellMark++)
            self->cellMarks[cellMark] = 0;
        for (int i = 0; turn(i < 16); i++)
            self->roomsSeen[i] = 0;
        for (int cell = 0; turn(cell < 400); cell++)
        {
            if (self->cells[cell].part == 30)
                self->cellMarks[cell] = 1;
        }
    }

    // CDungeonMap::DrawFireFreeStyle(CFrameVu1 *, CCameraFollow *): it calls sceVu0CopyVector, CCamera::GetPos,
    // sceVu0ScaleVectorXYZ, CTextureManager::GetTexture, CFireOmni::SetTexture, CFireOmni::FireCreate, sinf, cosf and
    // others.
    DC_FUNCTION(0x1c3cc0, "DrawFireFreeStyle__11CDungeonMapFP9CFrameVu1P13CCameraFollow", void, CDungeonMap_DrawFireFreeStyle, (Pointer<DngMap> self, Pointer<CFrameVu1> frameVu1, Pointer<CCameraFollow> cameraFollow))
    {
        Frame<0x100> frame;
        Pointer<FVector> vector(frame + 0xa0);
        Pointer<FVector> subOffsets(frame + 0xb0);
        Pointer<FVector> pos(frame + 0xc0);
        Pointer<FVector> vector2(frame + 0xd0);
        Pointer<FVector> position(frame + 0xe0);
        Pointer<Float> volume(frame + 0xf8);
        Pointer<Float> out(frame + 0xfc);
        sceVu0CopyVector(position, AddressOf(frameVu1, position));
        CCamera_GetPos(cameraFollow, pos);
        sceVu0ScaleVectorXYZ(pos, pos, 0.1f);
        Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, "lightling", -1);
        CFireOmni_SetTexture(AddressOf(self, fire), texture, CTextureManager_GetTexture2(TexManager, "blender", -1));
        CFireOmni_FireCreate(AddressOf(self, fire));
        Float brightness = 16000.0f;
        Float x;
        Float z;
        for (int part = 0; turn(self->parts[part].subFrames[0]); part++)
        {
            sceVu0CopyVector(subOffsets, AddressOf(self, parts[part].subOffsets[0]));
            for (int point = 0; turn(point < self->parts[part].pointCount); point++)
            {
                *vector = {self->parts[part].points[point].x, self->parts[part].points[point].y, self->parts[part].points[point].z, 1.0f};
                int pointKinds = self->parts[part].pointKinds[point];
                Float subTurns = self->parts[part].subTurns[0];
                if (0.0f == subTurns)
                {
                    x = vector->x;
                    z = vector->z;
                }
                else
                {
                    Float angle = 3.1415927f * (90.0f * (4.0f - subTurns)) / 180.0f;
                    Float sine = sinf(angle);
                    Float z2 = -vector->z * sine;
                    Float cosine = cosf(angle);
                    Float x2 = z2 - vector->x * cosine;
                    sine = sinf(angle);
                    Float x3 = -vector->x * sine;
                    cosine = cosf(angle);
                    z = x3 + vector->z * cosine;
                    x = x2 * -1.0f;
                }
                vector->x = subOffsets->x / 10.0f + x;
                vector->y += subOffsets->y / 10.0f;
                Float z2 = subOffsets->z / 10.0f + z;
                vector->z = z2;
                Float y = vector->y;
                self->fire.position.x = 10.0f * vector->x;
                self->fire.position.y = 10.0f * y;
                self->fire.position.z = 10.0f * z2;
                self->fire.position.w = 1.0f;
                CFireOmni_DrawFire(AddressOf(self, fire), 1, 1, cameraFollow, position, 1.0f, pointKinds, 15.0f);
                Float distance = DistVector2(pos, vector);
                if (brightness >= distance)
                {
                    brightness = distance;
                    sceVu0CopyVector(vector2, vector);
                    sceVu0ScaleVectorXYZ(vector2, vector2, 10.0f);
                }
            }
        }
        if (brightness <= 30.0f)
        {
            SndGetVolPan(volume, out, vector2, 10.0f, 500.0f);
            SndSetSeVolf(53, *volume, 0);
            SndSetSePanf(53, *out, 0);
        }
        else
            SndSetSeVol(53, 0, 0);
    }

    // copyMapInfo(BUILD_MAP_INFO *, BUILD_MAP_INFO *): a leaf (no calls).
    DC_FUNCTION(0x1c6130, "copyMapInfo__FP14BUILD_MAP_INFOP14BUILD_MAP_INFO", void, copyMapInfo, (Pointer<BuildMapCell> buildMapCell, Pointer<BuildMapCell> buildMapCell2))
    {
        for (int i = 0; turn(i < 400); i++)
        {
            buildMapCell[i].kind = buildMapCell2[i].kind;
            for (int i2 = 0; turn(i2 < 16); i2++)
                buildMapCell->rooms[i2 + i * 19] = buildMapCell2->rooms[i2 + i * 19];
            buildMapCell[i].flags = buildMapCell2[i].flags;
        }
    }

    // joinRoom(int, int): it calls copyMapInfo.
    DC_FUNCTION(0x1c61c0, "joinRoom__Fii", void, joinRoom, (int room, int stackPos))
    {
        int i = 0;
        copyMapInfo(g_buildMapWork, g_buildMapDat);
        int x = g_roomStack[room].x;
        int x2 = g_roomStack[stackPos].x;
        int dx = x - x2;
        int z = g_roomStack[room].z;
        int z2 = g_roomStack[stackPos].z;
        int dz = z - z2;
        int way;
        if (dz * dz < dx * dx)
        {
            if (dx < 0)
                way = 2;
            else
                way = 4;
        }
        else if (dz < 0)
            way = 8;
        else
            way = 1;
        int i2 = 0;
        dx = 0;
        switch (way)
        {
        case 1:
        {
            i = x + (g_roomStack[room].width >> 1);
            i2 = z - 1;
            dz = (i + (i2 + 1) * 20) * 76;
            Member(BuildMapCell, flags, uint32_t(dz + AddressOf(g_buildMapWork, flags).address)) |= 4;
            Element(BuildMapCell, rooms, uint32_t(room * 4 + (dz + AddressOf(g_buildMapWork, rooms[0]).address))) = 1;
            dx = z - (z2 + g_roomStack[stackPos].depth);
            break;
        }
        case 2:
            i = x + g_roomStack[room].width;
            i2 = z + (g_roomStack[room].depth >> 1);
            g_buildMapDat[i + i2 * 20 + 399].flags |= 4;
            g_buildMapDat[i + i2 * 20 + 399].rooms[room] = 1;
            dx = x2 - i;
            break;
        case 4:
            i = x - 1;
            i2 = z + (g_roomStack[room].depth >> 1);
            g_buildMapWork[i + i2 * 20 + 1].flags |= 4;
            g_buildMapWork[i + i2 * 20 + 1].rooms[room] = 1;
            dx = x - (x2 + g_roomStack[stackPos].width);
            break;
        case 8:
        {
            i = x + (g_roomStack[room].width >> 1);
            i2 = z + g_roomStack[room].depth;
            dz = (i + (i2 - 1) * 20) * 76;
            Member(BuildMapCell, flags, uint32_t(dz + AddressOf(g_buildMapWork, flags).address)) |= 4;
            Element(BuildMapCell, rooms, uint32_t(room * 4 + (dz + AddressOf(g_buildMapWork, rooms[0]).address))) = 1;
            dx = z2 - i2;
            break;
        }
        }
        int width = x2 + (g_roomStack[stackPos].width >> 1);
        dz = z2 + (g_roomStack[stackPos].depth >> 1);
        int i3 = (dx >> 1) + 1;
        if (z == z2 + g_roomStack[stackPos].depth && (way == 1 || way == 8) && i3 < 2)
            i3 = 2;
        if (z2 == z + g_roomStack[room].depth && (way == 1 || way == 8) && i3 < 2)
            i3 = 2;
        int flag = 0;
        int stepZ;
        for (;;)
        {
            if (flag)
            {
                copyMapInfo(g_buildMapDat, g_buildMapWork);
                return;
            }
            loopTurned();
            if (i3)
            {
                if (g_buildMapWork[i + i2 * 20].kind == 0xffffffff)
                {
                    g_buildMapWork[i + i2 * 20].kind = room;
                    g_buildMapWork[i + i2 * 20].rooms[room] = 1;
                    g_buildMapWork[i + i2 * 20].flags |= 2;
                    i3--;
                    if (i3)
                    {
                        switch (way)
                        {
                        case 1:
                            i2--;
                            break;
                        case 2:
                            i++;
                            break;
                        case 4:
                            i--;
                            break;
                        case 8:
                            i2++;
                            break;
                        }
                    }
                }
                else
                {
                    if ((g_buildMapWork[i + i2 * 20].flags & 1) == 1)
                    {
                        g_buildMapWork[i + i2 * 20].flags = g_buildMapWork[i + i2 * 20].flags | 4;
                        g_buildMapWork[i + i2 * 20].rooms[room] = 1;
                    }
                    else
                        g_buildMapWork[i + i2 * 20].rooms[room] = 1;
                    flag = 1;
                }
            }
            else
            {
                if (way != 4 && way != 2)
                {
                    if (way == 8 || way == 1)
                    {
                        int i4 = width - i;
                        if (i4 < 0)
                        {
                            i4 = 0 - i4;
                            dx = -1;
                        }
                        else
                            dx = 1;
                        for (int i5 = 0; turn(i5 < i4); i5++)
                        {
                            i += dx;
                            if (g_buildMapWork[i + i2 * 20].kind == 0xffffffff)
                            {
                                g_buildMapWork[i + i2 * 20].kind = room;
                                g_buildMapWork[i + i2 * 20].rooms[room] = 1;
                                g_buildMapWork[i + i2 * 20].flags |= 2;
                            }
                            else
                            {
                                if ((g_buildMapWork[i + i2 * 20].flags & 1) == 1)
                                {
                                    g_buildMapWork[i + i2 * 20].flags = g_buildMapWork[i + i2 * 20].flags | 4;
                                    g_buildMapWork[i + i2 * 20].rooms[room] = 1;
                                }
                                else
                                    g_buildMapWork[i + i2 * 20].rooms[room] = 1;
                                flag = 1;
                            }
                        }
                    }
                }
                else
                {
                    int i4 = dz - i2;
                    if (i4 < 0)
                    {
                        i4 = 0 - i4;
                        stepZ = -1;
                    }
                    else
                        stepZ = 1;
                    for (int i5 = 0; turn(i5 < i4); i5++)
                    {
                        i2 += stepZ;
                        if (g_buildMapWork[i + i2 * 20].kind == 0xffffffff)
                        {
                            g_buildMapWork[i + i2 * 20].kind = room;
                            g_buildMapWork[i + i2 * 20].rooms[room] = 1;
                            g_buildMapWork[i + i2 * 20].flags |= 2;
                        }
                        else
                        {
                            if ((g_buildMapWork[i + i2 * 20].flags & 1) == 1)
                            {
                                g_buildMapWork[i + i2 * 20].flags = g_buildMapWork[i + i2 * 20].flags | 4;
                                g_buildMapWork[i + i2 * 20].rooms[room] = 1;
                            }
                            else
                                g_buildMapWork[i + i2 * 20].rooms[room] = 1;
                            flag = 1;
                        }
                    }
                }
                switch (way)
                {
                case 1:
                    i2--;
                    break;
                case 2:
                    i++;
                    break;
                case 4:
                    i--;
                    break;
                case 8:
                    i2++;
                    break;
                }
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
                    values[i * 2] = i3;
                    values[i * 2 + 1] = i2;
                    i++;
                }
            }
        }
        int flag = 1;
        int count = 0;
        while (turn(flag))
        {
            int startZ = fptosi(Float(i) * Float(rand()) / 2.1474836e+09f);
            printf("[s]%d\n", startZ);
            int startX = values[startZ * 2];
            startZ = values[startZ * 2 + 1];
            if (!g_buildMapDat[startX + (startZ - 1) * 20].flags && (g_buildMapDat[startX + startZ * 20 + 1].flags & 5) == 1 && (g_buildMapDat[startX + startZ * 20 - 1].flags & 5) == 1)
            {
                g_buildMapDat[startX + startZ * 20].flags = 513;
                g_buildMapDat[startX + startZ * 20].kind = 36;
                g_buildMapDat[startX + startZ * 20].turn = 0;
                flag = 0;
            }
            count++;
            if (count >= 5000)
                flag = 0;
        }
        if (flag)
            return;
        printf("safeNum = %d, escapeCnt = %d\n", i, count);
    }

    // setStair(): it calls rand, fptosi, printf.
    DC_FUNCTION(0x1c7530, "setStair__Fv", void, setStair, ())
    {
        Frame<0x200> frame;
        Pointer<SetStairFrame> setStairFrame(frame + 0x0);
        int i = 0;
        for (int cell = 0; turn(cell < 120); cell++)
            setStairFrame->cells[cell] = -1;
        for (int cells = 0; turn(cells < 20); cells++)
        {
            for (int cells2 = 0; turn(cells2 < 20); cells2++)
            {
                if ((g_buildMapDat[cells2 + cells * 20].flags & 2) == 2 && !g_buildMapDat[cells2 + (cells - 1) * 20].flags)
                {
                    setStairFrame->cells[i * 2] = cells2;
                    setStairFrame->cells[i * 2 + 1] = cells;
                    i++;
                }
            }
        }
        int pick = fptosi(Float(i) * Float(rand()) / 2.1474836e+09f);
        int cells;
        int cells2;
        if (i <= 0)
        {
            printf("ERR: DownStair!!\n");
            cells = 1;
            cells2 = 1;
        }
        else
        {
            cells2 = setStairFrame->cells[pick * 2];
            cells = setStairFrame->cells[pick * 2 + 1];
        }
        int cellOffset = (cells2 + (cells - 1) * 20) * 76;
        Member(BuildMapCell, flags, uint32_t(cellOffset + AddressOf(g_buildMapDat, flags).address)) = 128;
        Pointer<BuildMapCell>(cellOffset + g_buildMapDat.address)->kind = g_buildMapDat[cells2 + cells * 20].kind;
        Element(BuildMapCell, rooms, (g_buildMapDat[cells2 + cells * 20].kind << 2) + (cellOffset + AddressOf(g_buildMapDat, rooms[0]).address)) = 1;
        Member(BuildMapCell, turn, uint32_t(cellOffset + AddressOf(g_buildMapDat, turn).address)) = 0;
        i = 0;
        for (int cell = 0; turn(cell < 120); cell++)
            setStairFrame->cells[cell] = -1;
        for (int cells3 = 0; turn(cells3 < 20); cells3++)
        {
            for (int cells4 = 0; turn(cells4 < 20); cells4++)
            {
                if ((g_buildMapDat[cells4 + cells3 * 20].flags & 2) == 2 && !g_buildMapDat[cells4 + (cells3 + 1) * 20].flags)
                {
                    setStairFrame->cells[i * 2] = cells4;
                    setStairFrame->cells[i * 2 + 1] = cells3;
                    i++;
                }
            }
        }
        cellOffset = fptosi(Float(i) * Float(rand()) / 2.1474836e+09f);
        if (i <= 0)
        {
            printf("ERR: UpStair!!\n");
            cells = 1;
            cells2 = 1;
        }
        else
        {
            cells2 = setStairFrame->cells[cellOffset * 2];
            cells = setStairFrame->cells[cellOffset * 2 + 1];
        }
        cellOffset = (cells2 + (cells + 1) * 20) * 76;
        Member(BuildMapCell, flags, uint32_t(cellOffset + AddressOf(g_buildMapDat, flags).address)) = 256;
        Pointer<BuildMapCell>(cellOffset + g_buildMapDat.address)->kind = g_buildMapDat[cells2 + cells * 20].kind;
        Element(BuildMapCell, rooms, (g_buildMapDat[cells2 + cells * 20].kind << 2) + (cellOffset + AddressOf(g_buildMapDat, rooms[0]).address)) = 1;
        Member(BuildMapCell, turn, uint32_t(cellOffset + AddressOf(g_buildMapDat, turn).address)) = 2;
    }

    // CDungeonMap::initTrapCircle(): a leaf (no calls).
    DC_FUNCTION(0x1c79b0, "initTrapCircle__11CDungeonMapFv", void, CDungeonMap_initTrapCircle, (Pointer<DngMap> self))
    {
        for (int trapCircle = 0; turn(trapCircle < 3); trapCircle++)
            self->trapCircles[trapCircle].active = 0;
    }

    // CDungeonMap::CheckTrapCircle(float *, float): it calls DistVector.
    DC_FUNCTION(0x1c79f0, "CheckTrapCircle__11CDungeonMapFPff", Pointer<DngTrapCircle>, CDungeonMap_CheckTrapCircle, (Pointer<DngMap> self, Pointer<Float> pos, Float radius))
    {
        for (int trapCircle = 0; turn(trapCircle < 3); trapCircle++)
        {
            if (self->trapCircles[trapCircle].active)
            {
                Pointer<DngTrapCircle> dngTrapCircle = AddressOf(self, trapCircles[trapCircle]);
                if (DistVector2(dngTrapCircle, pos) < radius)
                    return dngTrapCircle;
            }
        }
        return nullptr;
    }

    // CDungeonMap::SetupTrapCircle(float *): it calls sceVu0CopyVector, rand, fptosi.
    DC_FUNCTION(0x1c7ab0, "SetupTrapCircle__11CDungeonMapFPf", void, CDungeonMap_SetupTrapCircle, (Pointer<DngMap> self, Pointer<Float> pos))
    {
        int trapCircle = 0;
        for (;;)
        {
            if (trapCircle >= 3)
                return;
            loopTurned();
            if (!self->trapCircles[trapCircle].active)
                break;
            trapCircle++;
        }
        sceVu0CopyVector(AddressOf(self, trapCircles[trapCircle]), pos);
        self->trapCircles[trapCircle].active = 1;
        self->trapCircles[trapCircle].kind = fptosi(10.0f * Float(rand()) / 2.1474836e+09f);
        if (self->trapCircles[trapCircle].kind >= 10)
            self->trapCircles[trapCircle].kind = 9;
        self->trapCircles[trapCircle].angle = 0.0f;
    }

    // CDungeonMap::DrawTrapCircle(): it calls sceVu0CopyVector, DistVector, CTextureManager::ReloadTexture,
    // CCharacter::TextureAnime, sinf, CCharacter::SetScale, CCharacter::SetPosition, CCharacter::Draw.
    DC_FUNCTION(0x1c7bd0, "DrawTrapCircle__11CDungeonMapFv", void, CDungeonMap_DrawTrapCircle, (Pointer<DngMap> self))
    {
        Frame<0x80> frame;
        Pointer<FVector> position(frame + 0x70);
        int flag = 0;
        sceVu0CopyVector(position, AddressOf(CharaMain, position));
        for (int trapCircle = 0; turn(trapCircle < 3); trapCircle++)
        {
            if (self->trapCircles[trapCircle].active)
            {
                Pointer<DngTrapCircle> dngTrapCircle = AddressOf(self, trapCircles[trapCircle]);
                Float distance = DistVector2(dngTrapCircle, position);
                if (distance <= 160.0f * self->viewLevel)
                {
                    if (!flag)
                    {
                        flag = 1;
                        CTextureManager_ReloadTexture(TexManager, 0, 71);
                        CCharacter_TextureAnime(Trap_Circle, 71);
                    }
                    Float y = 1.0f + sinf(self->trapCircles[trapCircle].angle);
                    Float pulse = 1.0f + sinf(self->trapCircles[trapCircle].angle) / 2.0f;
                    CCharacter_SetScale2(Trap_Circle, pulse, y, pulse);
                    CCharacter_SetPosition(Trap_Circle, dngTrapCircle);
                    CCharacter_Draw(Trap_Circle);
                }
            }
        }
    }

    // CDungeonMap::DistTrapCircle(): it calls sceVu0CopyVector, DistVector.
    DC_FUNCTION(0x1c7d80, "DistTrapCircle__11CDungeonMapFv", Pointer<DngTrapCircle>, CDungeonMap_DistTrapCircle, (Pointer<DngMap> self))
    {
        Frame<0x60> frame;
        Pointer<FVector> position(frame + 0x50);
        sceVu0CopyVector(position, AddressOf(CharaMain, position));
        for (int trapCircle = 0; turn(trapCircle < 3); trapCircle++)
        {
            if (self->trapCircles[trapCircle].active == 1)
            {
                Pointer<DngTrapCircle> dngTrapCircle = AddressOf(self, trapCircles[trapCircle]);
                if (DistVector2(dngTrapCircle, position) <= 5.0f)
                {
                    self->trapCircles[trapCircle].active = 2;
                    return dngTrapCircle;
                }
            }
        }
        return nullptr;
    }

    // CDungeonMap::StepTrapCircle(): a leaf (no calls).
    DC_FUNCTION(0x1c7e60, "StepTrapCircle__11CDungeonMapFv", void, CDungeonMap_StepTrapCircle, (Pointer<DngMap> self))
    {
        for (int trapCircle = 0; turn(trapCircle < 3); trapCircle++)
        {
            if (self->trapCircles[trapCircle].active == 2)
            {
                Float angle = self->trapCircles[trapCircle].angle + 0.10471976f;
                self->trapCircles[trapCircle].angle = angle;
                if (angle >= 4.712389f)
                    self->trapCircles[trapCircle].active = 0;
            }
        }
    }

    // CDungeonMap::CheckTreasureBox(float *, float): it calls DistVector.
    DC_FUNCTION(0x1c7ee0, "CheckTreasureBox__11CDungeonMapFPff", int, CDungeonMap_CheckTreasureBox, (Pointer<DngMap> self, Pointer<Float> pos, Float radius))
    {
        for (int treasureBoxCount = 0; turn(treasureBoxCount < self->treasureBoxCount); treasureBoxCount++)
        {
            if (self->treasureBoxes[treasureBoxCount].used && DistVector2(AddressOf(self, treasureBoxes[treasureBoxCount].posX), pos) < radius)
                return 0;
        }
        return 1;
    }

    // CDungeonMap::SetAtraBoll(float *, int): it calls sceVu0CopyVector, printf, exit.
    DC_FUNCTION(0x1c8080, "SetAtraBoll__11CDungeonMapFPfi", void, CDungeonMap_SetAtraBoll, (Pointer<DngMap> self, Pointer<Float> pos, int atlaNo))
    {
        sceVu0CopyVector(AddressOf(self, atlaBalls[self->atlaBallCount]), pos);
        self->atlaBalls[self->atlaBallCount].bob = 0.0f;
        self->atlaBalls[self->atlaBallCount].atlaNo = atlaNo;
        self->atlaBalls[self->atlaBallCount].active = 1;
        int event = 0;
        while (turn(event < 48) && self->events[event].kind != -1)
            event++;
        if (event >= 48)
        {
            printf("ivent buffer over !!\n", pos);
            game_exit2(-1);
        }
        self->events[event].kind = 3;
        self->events[event].word0C = 0;
        self->events[event].index = self->atlaBallCount;
        sceVu0CopyVector(AddressOf(self, events[event].posX), pos);
        self->events[event].radius = 13.0f;
        self->atlaBallCount++;
    }

    // CDungeonMap::SetTreasureBox(float *, int, int, int): it calls sceVu0CopyVector, printf, exit, fptosi.
    DC_FUNCTION(0x1c8240, "SetTreasureBox__11CDungeonMapFPfiii", int, CDungeonMap_SetTreasureBox, (Pointer<DngMap> self, Pointer<FVector> vector, int unit, int type, int itemTrap))
    {
        int chest = -1;
        for (int chest2 = 0; turn(chest2 < 24); chest2++)
        {
            if (!self->treasureBoxes[chest2].used)
            {
                chest = chest2;
                break;
            }
        }
        if (chest == -1)
            return -1;
        sceVu0CopyVector(AddressOf(self, treasureBoxes[chest].posX), vector);
        self->treasureBoxes[chest].used = 1;
        self->treasureBoxes[chest].angle = 0.0f;
        self->treasureBoxes[chest].type = type;
        self->treasureBoxes[chest].unit = unit;
        self->treasureBoxes[chest].closed = 1;
        self->treasureBoxes[chest].itemTrap = itemTrap;
        int event = 0;
        while (turn(event < 48) && self->events[event].kind != -1)
            event++;
        if (event >= 48)
        {
            printf("ivent buffer over !!\n", vector, event, type, itemTrap);
            game_exit2(-1);
        }
        self->events[event].kind = 2;
        self->events[event].word0C = 0;
        self->events[event].cellX = fptosi(vector->x);
        self->events[event].cellZ = fptosi(vector->z);
        self->events[event].index = self->treasureBoxCount;
        if (type != 1)
        {
            if (!type)
            {
                self->events[event].posX = vector->x;
                self->events[event].posY = vector->y;
                self->events[event].posZ = 10.0f + vector->z;
                self->events[event].radius = 8.0f;
            }
        }
        else
        {
            self->events[event].posX = vector->x;
            self->events[event].posY = vector->y;
            self->events[event].posZ = 8.0f + vector->z;
            self->events[event].radius = 8.0f;
        }
        self->treasureBoxCount++;
        return event;
    }

    // CDungeonMap::SetMimicEvent(float, float, float, int, int): it calls printf, exit, sceVu0CopyVector.
    DC_FUNCTION(0x1c8bc0, "SetMimicEvent__11CDungeonMapFfffii", void, CDungeonMap_SetMimicEvent, (Pointer<DngMap> self, Float posX, Float posY, Float z, int unit, int type))
    {
        Frame<0x80> frame;
        Pointer<FVector> position(frame + 0x70);
        position->x = posX;
        position->y = posY;
        position->z = z;
        int chest = -1;
        for (int chest2 = 0; turn(chest2 < 24); chest2++)
        {
            if (!self->treasureBoxes[chest2].used)
            {
                chest = chest2;
                break;
            }
        }
        if (chest != -1)
        {
            int event = 0;
            while (turn(event < 48) && self->events[event].kind != -1)
                event++;
            if (event >= 48)
            {
                printf("ivent buffer over !!\n", event, type);
                game_exit2(-1);
            }
            self->events[event].kind = 8;
            self->events[event].word0C = 0;
            self->events[event].index = chest;
            sceVu0CopyVector(AddressOf(self, treasureBoxes[chest].posX), position);
            self->treasureBoxes[chest].used = 1;
            self->treasureBoxes[chest].angle = 0.0f;
            self->treasureBoxes[chest].type = type;
            self->treasureBoxes[chest].unit = unit;
            self->treasureBoxes[chest].closed = 1;
            if (type != 1)
            {
                if (!type)
                {
                    self->events[event].posX = posX;
                    self->events[event].posY = posY;
                    self->events[event].posZ = 10.0f + z;
                    self->events[event].radius = 8.0f;
                }
            }
            else
            {
                self->events[event].posX = posX;
                self->events[event].posY = posY;
                self->events[event].posZ = 8.0f + z;
                self->events[event].radius = 8.0f;
            }
        }
    }

    // CDungeonMap::RsetMimicEvent(): a leaf (no calls).
    DC_FUNCTION(0x1c8e50, "RsetMimicEvent__11CDungeonMapFv", void, CDungeonMap_RsetMimicEvent, (Pointer<DngMap> self))
    {
        for (int event = 0; turn(event < 48); event++)
        {
            int kind = self->events[event].kind;
            if (kind != -1 && kind == 8)
            {
                self->events[event].kind = -1;
                self->treasureBoxes[int(self->events[event].index)].used = 0;
            }
        }
    }

    // CDungeonMap::GetActiveIvent(CFrameVu1 *): it calls sceVu0CopyVector, fptosi, DistVector.
    DC_FUNCTION(0x1c8ed0, "GetActiveIvent__11CDungeonMapFP9CFrameVu1", int, CDungeonMap_GetActiveIvent, (Pointer<DngMap> self, Pointer<CFrameVu1> frameVu1))
    {
        Frame<0x50> frame;
        Pointer<FVector> position(frame + 0x40);
        sceVu0CopyVector(position, AddressOf(frameVu1, position));
        fptosi(Float(fptosi(80.0f + position->x)) / 160.0f);
        fptosi(Float(fptosi(80.0f + position->z)) / 160.0f);
        for (int event = 0; turn(event < 48); event++)
        {
            if (self->events[event].kind != -1)
            {
                Float distance = DistVector2(AddressOf(self, events[event].posX), position);
                if (distance <= self->events[event].radius)
                    return event;
            }
        }
        return -1;
    }

    // CDungeonMap::buildDummyModel(): it calls rand, fptosi, DistVector, sceVu0CopyVector.
    DC_FUNCTION(0x1c9020, "buildDummyModel__11CDungeonMapFv", void, CDungeonMap_buildDummyModel, (Pointer<DngMap> self))
    {
        Frame<0x90> frame;
        Pointer<FVector> dummyPlaces(frame + 0x70);
        int count = 0;
        int count2 = 0;
        self->dummyCount = 0;
        while (turn(count < 8))
        {
            int pick = fptosi(21.0f * Float(rand()) / 2.1474836e+09f) - 1;
            int pick2 = fptosi(21.0f * Float(rand()) / 2.1474836e+09f) - 1;
            int pick3 = fptosi(3.0f * Float(rand()) / 2.1474836e+09f);
            int dummyKinds = -1;
            switch (pick3)
            {
            case 0:
                dummyKinds = 0;
                for (int i = 0; turn(i < 2); i++)
                {
                    for (int i2 = 0; turn(i2 < 2); i2++)
                    {
                        if (self->cells[pick + (i2 + (i + pick2) * 20)].part != -1)
                            dummyKinds = -1;
                    }
                }
                if (dummyKinds != -1)
                {
                    *dummyPlaces = {80.0f + 160.0f * Float(pick), 0.0f, 80.0f + 160.0f * Float(pick2), 1.0f};
                }
                break;
            case 1:
                dummyKinds = 1;
                for (int i = 0; turn(i < 2); i++)
                {
                    for (int i2 = 0; turn(i2 < 2); i2++)
                    {
                        if (self->cells[pick + (i2 + (i + pick2) * 20)].part != -1)
                            dummyKinds = -1;
                    }
                }
                if (dummyKinds != -1)
                {
                    *dummyPlaces = {160.0f + 160.0f * Float(pick), 0.0f, 160.0f + 160.0f * Float(pick2), 1.0f};
                }
                break;
            case 2:
                dummyKinds = 2;
                for (int i = 0; turn(i < 3); i++)
                {
                    for (int i2 = 0; turn(i2 < 3); i2++)
                    {
                        if (self->cells[pick + (i2 + (i + pick2) * 20)].part != -1)
                            dummyKinds = -1;
                    }
                }
                if (dummyKinds != -1)
                {
                    *dummyPlaces = {240.0f + 160.0f * Float(pick), 0.0f, 240.0f + 160.0f * Float(pick2), 1.0f};
                }
                break;
            }
            if (dummyKinds != -1)
            {
                for (int i = 0; turn(i < count); i++)
                {
                    if (DistVector2(dummyPlaces, AddressOf(self, dummyPlaces[i])) < 40.0f * Float(dummyKinds))
                    {
                        dummyKinds = -1;
                        break;
                    }
                }
                for (int i = 0; turn(i < 20); i++)
                {
                    for (int i2 = 0; turn(i2 < 20); i2++)
                    {
                        if (self->cells[i2 + i * 20].part == 40)
                        {
                            if (DistVector2(Vector(80.0f + 160.0f * Float(i2), 0.0f, 80.0f + 160.0f * Float(i), 1.0f), dummyPlaces) < 160.0f * Float(dummyKinds + 2))
                            {
                                i = 21;
                                i2 = 21;
                                dummyKinds = -1;
                            }
                        }
                    }
                }
                if (dummyKinds != -1)
                {
                    if (self->dummyCount < 8)
                    {
                        sceVu0CopyVector(AddressOf(self, dummyPlaces[self->dummyCount]), dummyPlaces);
                        self->dummyKinds[self->dummyCount] = dummyKinds;
                        self->dummyCount++;
                    }
                    count++;
                }
            }
            if (count2 >= 10001)
                return;
            count2++;
        }
    }

    // CDungeonMap::SetUnderLoad(): a leaf (no calls).
    DC_FUNCTION(0x1ca240, "SetUnderLoad__11CDungeonMapFv", void, CDungeonMap_SetUnderLoad, (Pointer<DngMap> self))
    {
        for (int i = 0; turn(i < 20); i++)
        {
            self->cells[i * 20 + 19].part = 44;
            self->cells[i * 20 + 19].turn = 0;
        }
    }

    // CDungeonMap::CreatPartsList(int *, int, int, int): a leaf (no calls).
    DC_FUNCTION(0x1ca290, "CreatPartsList__11CDungeonMapFPiiii", int, CDungeonMap_CreatPartsList, (Pointer<DngMap> self, Pointer<int> out, int listMax, int part, int lastPart))
    {
        Frame<0x20> frame;
        Pointer<CreatPartsListFrame> creatPartsListFrame(frame + 0x0);
        int i = 0;
        copyBytes(AddressOf(creatPartsListFrame, sides[0]), 0x27a070, 32);
        for (int i2 = 1; turn(i2 < 15); i2++)
        {
            for (int i3 = 1; turn(i3 < 15); i3++)
            {
                if (lastPart != -1)
                {
                    int part2 = self->cells[i3 + i2 * 20].part;
                    if (part2 >= part && lastPart >= part2)
                    {
                        out[i * 2] = i3;
                        out[i * 2 + 1] = i2;
                        i++;
                        if (i >= listMax - 1)
                        {
                            i2 = 16;
                            break;
                        }
                    }
                }
                else
                {
                    int flag = 1;
                    for (int i4 = 0; turn(i4 < 4); i4++)
                    {
                        int sides = creatPartsListFrame->sides[i4 * 2 + 1];
                        int sides2 = creatPartsListFrame->sides[i4 * 2];
                        if (self->cells[sides2 + (i3 + (i2 + sides) * 20)].part != -1 && (g_buildMapDat[sides2 + (i3 + (i2 + sides) * 20)].flags & 1024) == 1024)
                            flag = 0;
                    }
                    if (self->cells[i3 + i2 * 20].part == part && flag)
                    {
                        out[i * 2] = i3;
                        out[i * 2 + 1] = i2;
                        i++;
                        if (i >= listMax - 1)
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
    DC_FUNCTION(0x1cca60, "SearchItemEventHold__16CDungeonEventManFi", void, CDungeonEventMan_SearchItemEventHold, (Pointer<CDungeonEventMan> self, int stackInt))
    {
        for (int slot = 0; turn(slot < 96); slot++)
        {
            if (self->slots[slot].event && self->slots[slot].used && stackInt == self->slots[slot].event->nextEvent)
                self->slots[slot].word30 = 0;
        }
    }

    // CDungeonEventMan::GetDataNum(): a leaf (no calls).
    DC_FUNCTION(0x1ccad0, "GetDataNum__16CDungeonEventManFv", int, CDungeonEventMan_GetDataNum, (Pointer<CDungeonEventMan> self))
    {
        int count = 0;
        for (int slot = 0; turn(slot < 96); slot++)
        {
            if (!self->slots[slot].event || !self->slots[slot].used)
                count++;
        }
        return count;
    }

    // CDungeonEventMan::SearchDataSlot(): a leaf (no calls).
    DC_FUNCTION(0x1ccb30, "SearchDataSlot__16CDungeonEventManFv", Pointer<CDungeonEventData>, CDungeonEventMan_SearchDataSlot, (Pointer<CDungeonEventMan> self))
    {
        for (int slot = 0; turn(slot < 96); slot++)
        {
            if (!self->slots[slot].event || !self->slots[slot].used)
                return AddressOf(self, slots[slot]);
        }
        return nullptr;
    }

    // CDungeonEventMan::SearchDataSlotPos(float *): it calls CDungeonEventData::CheckSwitch, DistVector,
    // CDungeonEventMan::CheckCollisionDataHit.
    DC_FUNCTION(0x1cccd0, "SearchDataSlotPos__16CDungeonEventManFPf", Pointer<CDungeonEventData>, CDungeonEventMan_SearchDataSlotPos, (Pointer<CDungeonEventMan> self, Pointer<Float> dataSlotPos))
    {
        for (int slot = 0; turn(slot < 96); slot++)
        {
            if (CDungeonEventData_CheckSwitch(AddressOf(self, slots[slot])))
            {
                if (DistVector2(AddressOf(self, slots[slot].pos), dataSlotPos) <= self->slots[slot].event->radius && self->slots[slot].event->hitKind == -1)
                    return AddressOf(self, slots[slot]);
                int collisionDataHit = CDungeonEventMan_CheckCollisionDataHit(self, slot);
                if (collisionDataHit)
                    return Pointer<CDungeonEventData>(collisionDataHit);
            }
        }
        return nullptr;
    }

    // CDungeonEventMan::SearchDataSlotPos2(float *): it calls sceVu0CopyVector, CDungeonEventData::CheckSwitch,
    // DistVector.
    DC_FUNCTION(0x1ccde0, "SearchDataSlotPos2__16CDungeonEventManFPf", Pointer<CDungeonEventData>, CDungeonEventMan_SearchDataSlotPos2, (Pointer<CDungeonEventMan> self, Pointer<Float> dataSlotPos))
    {
        Frame<0x90> frame;
        Pointer<FVector> vector(frame + 0x70);
        Pointer<FVector> vector2(frame + 0x80);
        sceVu0CopyVector(vector2, dataSlotPos);
        Float y = vector2->y;
        vector2->y = 0.0f;
        for (int slot = 0; turn(slot < 96); slot++)
        {
            Pointer<CDungeonEvent> dungeonEvent = AddressOf(self, events[slot]);
            Pointer<CDungeonEventData> dungeonEventData = (dungeonEvent + 64).as<CDungeonEventData>();
            if (CDungeonEventData_CheckSwitch(dungeonEventData))
            {
                sceVu0CopyVector(vector, dungeonEvent.address + 4112);
                Float y2 = y - vector->y;
                if (y2 < 0.0f)
                    y2 = -y2;
                if (y2 < 40.0f)
                {
                    vector->y = 0.0f;
                    if (DistVector2(vector, vector2) <= 10.0f + self->slots[slot].event->radius)
                        return dungeonEventData;
                }
            }
        }
        return nullptr;
    }

    // CDungeonEventMan::SetupEvent(CDungeonMap *, int): it calls CDungeonEventMan::SearchPartsID,
    // CDungeonEventMan::SearchDataSlot, printf, CDungeonEventData::Set, CFrame::SetRotation, CFrame::GetLWMatrix,
    // atan2f, CFrame::SetPosition and others.
    DC_FUNCTION(0x1ccf40, "SetupEvent__16CDungeonEventManFP11CDungeonMapi", void, CDungeonEventMan_SetupEvent, (Pointer<CDungeonEventMan> self, Pointer<DngMap> dngMap, int mapNumber))
    {
        Frame<0x140> frame;
        Pointer<FVector> local(frame + 0xb0);
        Pointer<FMatrix> lWMatrix(frame + 0xc0);
        Pointer<FMatrix> lWMatrix2(frame + 0x100);
        *local = {0.0f, 0.0f, 0.0f, 0.0f};
        if (mapNumber != 1)
        {
            int mainTurns;
            for (int part = 0; turn(dngMap->parts[part].subFrames[0]); part++)
            {
                for (int event = 0; turn(event < 64); event++)
                {
                    Pointer<CDungeonEvent> partsID = CDungeonEventMan_SearchPartsID(self, event, part);
                    if (partsID)
                    {
                        Pointer<CDungeonEventData> dataSlot = CDungeonEventMan_SearchDataSlot(self);
                        CDungeonEventData_Set(dataSlot, partsID);
                        Float subTurns = dngMap->parts[part].subTurns[0];
                        if (part == -1)
                            mainTurns = 0;
                        else
                            mainTurns = dngMap->parts[part].mainTurns;
                        Float quarterTurns = subTurns + Float(mainTurns);
                        if (quarterTurns > 3.0f)
                            quarterTurns -= 3.0f;
                        if (3.0f == quarterTurns)
                            quarterTurns = -1.0f;
                        CFrame_SetRotation(partsID->frame, 0.0f, 3.1415927f * (-90.0f * quarterTurns) / 180.0f, 0.0f);
                        CFrame_GetLWMatrix(partsID->markerFrame, lWMatrix2);
                        dataSlot->rot.x = 0.0f;
                        dataSlot->rot.y = atan2f(lWMatrix2->m20, lWMatrix2->m22);
                        dataSlot->rot.z = 0.0f;
                        dataSlot->rot.w = 1.0f;
                        CFrame_GetWorldPosition(partsID->markerFrame, AddressOf(dataSlot, pos), local);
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
                uint32_t part = dngMap->cells[i2 + i * 20].part;
                if (part != 0xffffffff)
                {
                    for (int event = 0; turn(event < 64); event++)
                    {
                        Pointer<CDungeonEvent> partsID = CDungeonEventMan_SearchPartsID(self, event, part);
                        if (partsID)
                        {
                            Pointer<CDungeonEventData> dataSlot = CDungeonEventMan_SearchDataSlot(self);
                            if (!dataSlot)
                            {
                                printf("** eventdata err \n");
                                for (;;)
                                    loopTurned();
                            }
                            CDungeonEventData_Set(dataSlot, partsID);
                            Float quarterTurns = Float(dngMap->cells[i2 + i * 20].turn);
                            if (dngMap->cells[i2 + i * 20].part == -1)
                                mainTurns = 0;
                            else
                                mainTurns = dngMap->parts[dngMap->cells[i2 + i * 20].part].mainTurns;
                            quarterTurns = quarterTurns + Float(mainTurns);
                            if (quarterTurns > 3.0f)
                                quarterTurns -= 3.0f;
                            if (3.0f == quarterTurns)
                                quarterTurns = -1.0f;
                            CFrame_SetRotation(partsID->frame, 0.0f, 3.1415927f * (-90.0f * quarterTurns) / 180.0f, 0.0f);
                            CFrame_GetLWMatrix(partsID->markerFrame, lWMatrix);
                            dataSlot->rot.x = 0.0f;
                            dataSlot->rot.y = atan2f(lWMatrix->m20, lWMatrix->m22);
                            dataSlot->rot.z = 0.0f;
                            dataSlot->rot.w = 1.0f;
                            CFrame_SetPosition2(partsID->frame, 160.0f * Float(i2), 0.0f, 160.0f * Float(i));
                            CFrame_GetWorldPosition(partsID->markerFrame, AddressOf(dataSlot, pos), local);
                        }
                    }
                }
            }
        }
    }
}
