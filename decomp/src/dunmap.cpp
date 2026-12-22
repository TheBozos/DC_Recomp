// The dungeon's maps (CDungeonMap): the random floors (buildRandomMap, setRoomDivid, setRoomObject: the rooms
// divided, joined and furnished), their events, links and special parts, the floor's map drawn; the event manager's
// collision check. Their state left guest RAM for the native world (world.h: randomMapCount, dunNumber,
// dunCollision).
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
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
    }

    // void setRoomObject(): the random map's rooms' objects placed.
    DC_FUNCTION(0x1c6a40, "setRoomObject__Fv", void, setRoomObject, ())
    {
        int i = 0;
        int i2 = 0;
        int n2;
        int z;
        int x;
        int n3;
        int n4 = 0;
        int n5 = 0;
        int n9;
        int i5;
        int n10;
        int x2;
        int n11;
        for (;;)
        {
            if (i2 >= int(world().randomMapCount))
                return;
            loopTurned();
            if (i < 2)
            {
                int n = 0;
                int i3 = 1;
                for (;;)
                {
                    n2 = i2 << 4;
                    if (i3 >= int(Member(RoomRect, width, uint32_t(n2 + 0x1d65b28)) - 1))
                        break;
                    loopTurned();
                    z = Member(RoomRect, z, uint32_t(n2 + 0x1d65b24));
                    x = Pointer<RoomRect>(n2 + 0x1d65b20)->x;
                    n3 = x + (i3 + (((z << 2) + z) << 2));
                    if ((Member(BuildMapCell, flags, uint32_t((((((n3 << 3) + n3) << 1) + n3) << 2) + 0x1d56de8)) & 5) == 1)
                    {
                        n4 = i3 + x;
                        n5 = z;
                        n = 1;
                    }
                    i3++;
                }
                if (100.0f * Float(at_1046f8()) / 2.1474836e+09f <= 30.0f && n == 1)
                {
                    int n6 = n4 + (((n5 << 2) + n5) << 2);
                    int n7 = (((((n6 << 3) + n6) << 1) + n6) << 2) + 0x1d56de8;
                    Member(BuildMapCell, flags, uint32_t(n7)) |= 8;
                    i++;
                }
            }
            int n8 = 0;
            int i4 = 1;
            for (;;)
            {
                n9 = i2 << 4;
                if (i4 >= int(Member(RoomRect, depth, uint32_t(n9 + 0x1d65b2c)) - 1))
                    break;
                loopTurned();
                for (i5 = 1; turn(i5 < int(Member(RoomRect, width, uint32_t(n9 + 0x1d65b28)) - 1)); i5++)
                {
                    n10 = i4 + Member(RoomRect, z, uint32_t(n9 + 0x1d65b24));
                    x2 = Pointer<RoomRect>(n9 + 0x1d65b20)->x;
                    n11 = x2 + (i5 + (((n10 << 2) + n10) << 2));
                    if ((Member(BuildMapCell, flags, uint32_t((((((n11 << 3) + n11) << 1) + n11) << 2) + 0x1d56de8)) & 77) == 1)
                    {
                        n4 = i5 + x2;
                        n5 = n10;
                        n8 = 1;
                    }
                }
                i4++;
            }
            if (100.0f * Float(at_1046f8()) / 2.1474836e+09f <= 30.0f && n8 == 1)
            {
                int n12 = n4 + (((n5 << 2) + n5) << 2);
                int n13 = (((((n12 << 3) + n12) << 1) + n12) << 2) + 0x1d56de8;
                Member(BuildMapCell, flags, uint32_t(n13)) |= 64;
            }
            i2++;
        }
    }

    // void setRoomDivid(): the random map's rooms divided.
    DC_FUNCTION(0x1c6d70, "setRoomDivid__Fv", void, setRoomDivid, ())
    {
        Frame<0x450> frame;
        int i = 0;
        int n;
        int depth;
        int n2;
        int i4;
        int width;
        int n3;
        int n4;
        Pointer<SetRoomDividFrame> setRoomDividFrame;
        int n5;
        int i6;
        int n6;
        int n7;
        Pointer<SetRoomDividFrame> setRoomDividFrame2;
        int lineLength;
        int lineZ;
        int n9;
        int n10;
        int lineLength2;
        int n13;
        int n14;
        for (;;)
        {
            if (i >= int(world().randomMapCount))
                return;
            loopTurned();
            int i2 = 0;
            int i3 = 1;
            for (;;)
            {
                n = i << 4;
                depth = Member(RoomRect, depth, uint32_t(n + 0x1d65b2c));
                if (i3 >= depth - 1)
                    break;
                loopTurned();
                n2 = 1;
                i4 = 0;
                for (;;)
                {
                    width = Member(RoomRect, width, uint32_t(n + 0x1d65b28));
                    if (i4 >= width)
                        break;
                    loopTurned();
                    n3 = i3 + Member(RoomRect, z, uint32_t(n + 0x1d65b24));
                    n4 = Pointer<RoomRect>(n + 0x1d65b20)->x + (i4 + (((n3 << 2) + n3) << 2));
                    if ((Member(BuildMapCell, flags, uint32_t((((((n4 << 3) + n4) << 1) + n4) << 2) + 0x1d56de8)) & 77) != 1)
                        n2 = 0;
                    i4++;
                }
                if (n2 == 1)
                {
                    setRoomDividFrame = Pointer<SetRoomDividFrame>((i2 << 2) + (frame + 0));
                    setRoomDividFrame->lineX[0] = Pointer<RoomRect>(n + 0x1d65b20)->x;
                    setRoomDividFrame->lineZ[0] = i3 + Member(RoomRect, z, uint32_t(n + 0x1d65b24));
                    setRoomDividFrame->lineLength[0] = width;
                    setRoomDividFrame->lineAlongZ[0] = 0;
                    i2++;
                }
                i3++;
            }
            for (int i5 = 1; turn(i5 < int(Member(RoomRect, width, uint32_t(n + 0x1d65b28)) - 1)); i5++)
            {
                n5 = 1;
                for (i6 = 0; turn(i6 < depth); i6++)
                {
                    n6 = i6 + Member(RoomRect, z, uint32_t(n + 0x1d65b24));
                    n7 = Pointer<RoomRect>(n + 0x1d65b20)->x + (i5 + (((n6 << 2) + n6) << 2));
                    if ((Member(BuildMapCell, flags, uint32_t((((((n7 << 3) + n7) << 1) + n7) << 2) + 0x1d56de8)) & 77) != 1)
                        n5 = 0;
                }
                if (n5 == 1)
                {
                    setRoomDividFrame2 = Pointer<SetRoomDividFrame>((i2 << 2) + (frame + 0));
                    setRoomDividFrame2->lineX[0] = i5 + Pointer<RoomRect>(n + 0x1d65b20)->x;
                    setRoomDividFrame2->lineZ[0] = Member(RoomRect, z, uint32_t(n + 0x1d65b24));
                    setRoomDividFrame2->lineLength[0] = depth;
                    setRoomDividFrame2->lineAlongZ[0] = 1;
                    i2++;
                }
            }
            if (i2 && 100.0f * Float(at_1046f8()) / 2.1474836e+09f <= 40.0f)
            {
                int n8 = fptosi(Float(i2) * Float(at_1046f8()) / 2.1474836e+09f) << 2;
                Pointer<SetRoomDividFrame> setRoomDividFrame3(n8 + (frame + 0));
                if (!setRoomDividFrame3->lineAlongZ[0])
                {
                    int lineX = setRoomDividFrame3->lineX[0];
                    int i7 = lineX;
                    for (;;)
                    {
                        lineLength = Pointer<SetRoomDividFrame>(n8 + (frame + 0))->lineLength[0];
                        if (i7 >= lineX + lineLength)
                            break;
                        loopTurned();
                        lineZ = Pointer<SetRoomDividFrame>(n8 + (frame + 0))->lineZ[0];
                        n9 = i7 + (((lineZ << 2) + lineZ) << 2);
                        n10 = (((((n9 << 3) + n9) << 1) + n9) << 2) + 0x1d56de8;
                        Member(BuildMapCell, flags, uint32_t(n10)) |= 16;
                        i7++;
                    }
                    int fptosi2 = fptosi(Float(lineLength - 2) * Float(at_1046f8()) / 2.1474836e+09f);
                    int lineZ2 = Pointer<SetRoomDividFrame>(n8 + (frame + 0))->lineZ[0];
                    int n11 = lineX + (((lineZ2 << 2) + lineZ2) << 2) + fptosi2;
                    int n12 = (((((n11 << 3) + n11) << 1) + n11) << 2) + 0x1d56e34;
                    Member(BuildMapCell, flags, uint32_t(n12)) |= 32;
                }
                else
                {
                    int lineZ3 = setRoomDividFrame3->lineZ[0];
                    int i8 = lineZ3;
                    for (;;)
                    {
                        lineLength2 = Pointer<SetRoomDividFrame>(n8 + (frame + 0))->lineLength[0];
                        if (i8 >= lineZ3 + lineLength2)
                            break;
                        loopTurned();
                        n13 = (((i8 << 2) + i8) << 2) + Pointer<SetRoomDividFrame>(n8 + (frame + 0))->lineX[0];
                        n14 = (((((n13 << 3) + n13) << 1) + n13) << 2) + 0x1d56de8;
                        Member(BuildMapCell, flags, uint32_t(n14)) |= 16;
                        i8++;
                    }
                    int n15 = lineZ3 + fptosi(Float(lineLength2 - 2) * Float(at_1046f8()) / 2.1474836e+09f) + 1;
                    int n16 = Pointer<SetRoomDividFrame>(n8 + (frame + 0))->lineX[0] + (((n15 << 2) + n15) << 2);
                    int n17 = (((((n16 << 3) + n16) << 1) + n16) << 2) + 0x1d56de8;
                    Member(BuildMapCell, flags, uint32_t(n17)) |= 32;
                }
            }
            i++;
        }
    }

    // void CDungeonMap::buildRandomMap(int, int): a random floor's map built (randomMapCount).
    DC_FUNCTION(0x1cb670, "buildRandomMap__11CDungeonMapFii", void, CDungeonMap_buildRandomMap, (Pointer<DngMap> self, int a1, int a2))
    {
        Frame<0xb0> frame;
        World &w = world();
        if (a2)
        {
            self->randomSeed = fptosi(Float(at_1046f8()) / Float(100000));
            at_1046e8(self->randomSeed);
        }
        for (int i = 0; turn(i < 48); i++)
        {
            int n = (((i << 2) + i) << 4) + self.address;
            Member(DngEvent, kind, uint32_t(n + 36184)) = -1;
            Member(DngEvent, word2C, uint32_t(n + 36220)) = 0;
        }
        for (int i2 = 0; turn(i2 < 24); i2++)
        {
            int n2 = (i2 << 6) + self.address;
            Pointer<DngTreasureBox>(n2 + 46688)->used = 0;
            Member(DngTreasureBox, angle, uint32_t(n2 + 46732)) = 0;
            Member(DngTreasureBox, itemTrap, uint32_t(n2 + 46736)) = 0;
        }
        self->treasureBoxCount = 0;
        for (int i3 = 0; turn(i3 < 8); i3++)
            Member(DngAtlaBall, active, uint32_t((i3 << 5) + self.address + 48276)) = 0;
        self->atlaBallCount = 0;
        for (int i4 = 0; turn(i4 < 4); i4++)
            Member(DngRoomLink, boxSet, uint32_t((((i4 << 1) + i4) << 3) + self.address + 48540)) = 0;
        int n3;
        int n4;
        int i7;
        for (int i5 = 0; turn(i5 < 20); i5++)
        {
            for (int i6 = 0; turn(i6 < 20); i6++)
            {
                n3 = i6 + (((i5 << 2) + i5) << 2);
                n4 = ((((n3 << 3) + n3) << 1) + n3) << 2;
                Pointer<BuildMapCell>(n4 + 0x1d56da0)->kind = -1;
                Member(BuildMapCell, word04, uint32_t(n4 + 0x1d56da4)) = 0;
                for (i7 = 0; turn(i7 < 16); i7++)
                    Element(BuildMapCell, rooms, uint32_t((i7 << 2) + (n4 + 0x1d56da8))) = 0;
                Member(BuildMapCell, flags, uint32_t(n4 + 0x1d56de8)) = 0;
                Member(DngCell, word04, uint32_t((n3 << 4) + self.address + 40020)) = 0;
            }
        }
        w.randomMapCount = 0;
        int i8 = 0;
        int n6;
        int n7;
        int fptosi2;
        int fptosi3;
        int n8;
        while (turn(int(w.randomMapCount) < 2 && i8 < 64))
        {
            int n5 = 0;
            i8 = 0;
            while (turn(!n5))
            {
                n6 = fptosi(2.0f * Float(at_1046f8()) / 2.1474836e+09f) + 3;
                n7 = fptosi(2.0f * Float(at_1046f8()) / 2.1474836e+09f) + 3;
                fptosi2 = fptosi(Float(16 - n6) * Float(at_1046f8()) / 2.1474836e+09f);
                fptosi3 = fptosi(Float(16 - n7) * Float(at_1046f8()) / 2.1474836e+09f);
                if (buildRoom(fptosi2, fptosi3, n6, n7, w.randomMapCount) == 1)
                {
                    n8 = w.randomMapCount << 4;
                    Pointer<RoomRect>(n8 + 0x1d65b20)->x = fptosi2;
                    Member(RoomRect, z, uint32_t(n8 + 0x1d65b24)) = fptosi3;
                    Member(RoomRect, width, uint32_t(n8 + 0x1d65b28)) = n6;
                    Member(RoomRect, depth, uint32_t(n8 + 0x1d65b2c)) = n7;
                    w.randomMapCount++;
                    n5 = 1;
                }
                else
                {
                    i8++;
                    if (i8 >= 64)
                        n5 = 1;
                }
            }
        }
        joinRoom(0, 1);
        int n10;
        int n11;
        int fptosi4;
        int fptosi5;
        int n12;
        int n13;
        int n14;
        int i9;
        int randomMapCount;
        int n15;
        int n16;
        int n17;
        int n18;
        int n19;
        int dptoli2;
        while (turn(a1 - 1 >= int(w.randomMapCount) && i8 < 512))
        {
            int n9 = 0;
            i8 = 0;
            while (turn(!n9))
            {
                n10 = fptosi(2.0f * Float(at_1046f8()) / 2.1474836e+09f) + 3;
                n11 = fptosi(2.0f * Float(at_1046f8()) / 2.1474836e+09f) + 3;
                fptosi4 = fptosi(Float(16 - n10) * Float(at_1046f8()) / 2.1474836e+09f);
                fptosi5 = fptosi(Float(16 - n11) * Float(at_1046f8()) / 2.1474836e+09f);
                if (buildRoom(fptosi4, fptosi5, n10, n11, w.randomMapCount) == 1)
                {
                    n12 = w.randomMapCount << 4;
                    Pointer<RoomRect>(n12 + 0x1d65b20)->x = fptosi4;
                    Member(RoomRect, z, uint32_t(n12 + 0x1d65b24)) = fptosi5;
                    Member(RoomRect, width, uint32_t(n12 + 0x1d65b28)) = n10;
                    Member(RoomRect, depth, uint32_t(n12 + 0x1d65b2c)) = n11;
                    w.randomMapCount++;
                    n13 = -1;
                    n14 = 10000;
                    i9 = 0;
                    for (;;)
                    {
                        randomMapCount = w.randomMapCount;
                        n15 = randomMapCount - 1;
                        if (i9 >= n15)
                            break;
                        loopTurned();
                        n16 = randomMapCount << 4;
                        n17 = i9 << 4;
                        n18 = Pointer<RoomRect>(n16 + 0x1d65b10)->x + (int(Member(RoomRect, width, uint32_t(n16 + 0x1d65b18))) >> 1) - (Pointer<RoomRect>(n17 + 0x1d65b20)->x + (int(Member(RoomRect, width, uint32_t(n17 + 0x1d65b28))) >> 1));
                        n19 = Member(RoomRect, z, uint32_t(n16 + 0x1d65b14)) + (int(Member(RoomRect, depth, uint32_t(n16 + 0x1d65b1c))) >> 1) - (Member(RoomRect, z, uint32_t(n17 + 0x1d65b24)) + (int(Member(RoomRect, depth, uint32_t(n17 + 0x1d65b2c))) >> 1));
                        dptoli2 = dptoli(sqrt(litodp(n18 * n18 + n19 * n19)));
                        if (dptoli2 < n14)
                        {
                            n13 = i9;
                            n14 = dptoli2;
                        }
                        i9++;
                    }
                    joinRoom(n15, n13);
                    n9 = 1;
                }
                else
                {
                    i8++;
                    if (i8 >= 512)
                        n9 = 1;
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
        at_1033b0(self.address + 46416, 0x1d65b20, 256);
        int n20;
        int n21;
        int n22;
        for (int i10 = 0; turn(i10 < 20); i10++)
        {
            for (int i11 = 0; turn(i11 < 20); i11++)
            {
                n20 = i11 + (((i10 << 2) + i10) << 2);
                n21 = ((((n20 << 3) + n20) << 1) + n20) << 2;
                n22 = (n20 << 4) + self.address;
                Pointer<DngCell>(n22 + 40016)->part = Pointer<BuildMapCell>(n21 + 0x1d56da0)->kind;
                Member(DngCell, word04, uint32_t(n22 + 40020)) = Member(BuildMapCell, word04, uint32_t(n21 + 0x1d56da4));
            }
        }
        if (w.dunNumber == 4)
            CDungeonMap_buildDummyModel(self);
        if (fptosi(100.0f * Float(at_1046f8()) / 2.1474836e+09f) < 51 && a2)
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
            int fptosi6 = fptosi(3.0f * Float(at_1046f8()) / 2.1474836e+09f);
            int n23 = frame + 0xa0;
            Float choice2 = asFloat(randomMapChoices().choice2);
            *Pointer<uint64_t>(n23) = *Pointer<uint64_t>(0x27a090);
            Member(BuildRandomMapFrame, choices[2], uint32_t(n23 + 8)) = choice2.bits;
            if (fptosi6 < 0 || fptosi6 >= 3)
                fptosi6 = 0;
            self->gateKeyNo = Pointer<BuildRandomMapFrame>(frame + 0)->choices[fptosi6];
        }
        CDungeonMap_SetUnderLoad(self);
        at_104698(0x29bf50);
    }

    // void CDungeonMap::DrawMap(CCameraFollow *, CFrameVu1 *): the floor's map drawn.
    DC_ROUTINE(0x1c2690, "DrawMap__11CDungeonMapFP13CCameraFollowP9CFrameVu1", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0xc0}, {30, 0xb0}, {23, 0xa0}, {22, 0x90},
                                                                    {21, 0x80}, {20, 0x70}, {19, 0x60}, {18, 0x50},
                                                                    {17, 0x40}, {16, 0x30}};
        switch (call.from)
        {
        case 0x1c26f8: goto L1c26f8;
        case 0x1c2708: goto L1c2708;
        case 0x1c2760: goto L1c2760;
        case 0x1c2770: goto L1c2770;
        case 0x1c2788: goto L1c2788;
        case 0x1c27a0: goto L1c27a0;
        case 0x1c27c8: goto L1c27c8;
        case 0x1c2848: goto L1c2848;
        case 0x1c2994: goto L1c2994;
        case 0x1c29a4: goto L1c29a4;
        case 0x1c2b18: goto L1c2b18;
        case 0x1c2ad0: goto L1c2ad0;
        case 0x1c2b48: goto L1c2b48;
        case 0x1c2b54: goto L1c2b54;
        case 0x1c2bc4: goto L1c2bc4;
        case 0x1c2bec: goto L1c2bec;
        case 0x1c2c0c: goto L1c2c0c;
        case 0x1c2c60: goto L1c2c60;
        case 0x1c2d64: goto L1c2d64;
        case 0x1c2d80: goto L1c2d80;
        case 0x1c2db4: goto L1c2db4;
        case 0x1c2dc8: goto L1c2dc8;
        case 0x1c2e38: goto L1c2e38;
        case 0x1c2d54: goto L1c2d54;
        case 0x1c2e90: goto L1c2e90;
        case 0x1c2c40: goto L1c2c40;
        case 0x1c2c28: goto L1c2c28;
        case 0x1c27f0: goto L1c27f0;
        case 0x1c27e4: goto L1c27e4;
        case 0x1c2f40: goto L1c2f40;
        case 0x1c2f54: goto L1c2f54;
        case 0x1c2f68: goto L1c2f68;
        default: break;
        }
        call.open(0x260, saves);
        DC_MEMBER(FloatSaves, f27, call.ram, call.sp() + 0x2c) = f[27];
        DC_MEMBER(FloatSaves, f26, call.ram, call.sp() + 0x28) = f[26];
        DC_MEMBER(FloatSaves, f25, call.ram, call.sp() + 0x24) = f[25];
        DC_MEMBER(FloatSaves, f24, call.ram, call.sp() + 0x20) = f[24];
        DC_MEMBER(FloatSaves, f23, call.ram, call.sp() + 0x1c) = f[23];
        DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x18) = f[22];
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x14) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp() + 0x10) = f[20];
        r[21] = r[4];
        r[17] = r[5];
        r[16] = r[6];
        r[4] = r[17];
        r[5].ud[0] = sx(call.sp() + 0x120);
        if (call.callGuest(8, 0x124670, 0x1c26f8)) // CCamera::GetPos
            return;
    L1c26f8:
        r[4] = r[17];
        r[5].ud[0] = sx(call.sp() + 0x140);
        if (call.callGuest(8, 0x1246a0, 0x1c2708)) // CCamera::GetRef
            return;
    L1c2708:
        DC_MEMBER(FVector, x, call.ram, call.sp() + 0x130) = bozo::fsub(call.ctx, DC_MEMBER(FVector, x, call.ram, call.sp() + 0x140), DC_MEMBER(FVector, x, call.ram, call.sp() + 0x120));
        DC_MEMBER(FVector, y, call.ram, call.sp() + 0x134) = bozo::fsub(call.ctx, DC_MEMBER(FVector, y, call.ram, call.sp() + 0x144), DC_MEMBER(FVector, y, call.ram, call.sp() + 0x124));
        f[1] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0x148);
        f[0] = bozo::fsub(call.ctx, f[1], DC_MEMBER(FVector, z, call.ram, call.sp() + 0x128));
        DC_MEMBER(FVector, z, call.ram, call.sp() + 0x138) = f[0];
        r[2].ud[0] = 0x3f800000;
        DC_MEMBER(FVector, w, call.ram, call.sp() + 0x13c) = r[2].uw[0];
        r[4].ud[0] = sx(call.sp() + 0x150);
        r[5].ud[0] = sx(call.sp() + 0x130);
        if (call.callGuest(8, 0x121648, 0x1c2760)) // sceVu0Normalize
            return;
    L1c2760:
        r[4].ud[0] = sx(call.sp() + 0x160);
        r[5].ud[0] = sx(r[16].uw[0] + 0x220);
        if (call.callGuest(8, 0x121830, 0x1c2770)) // sceVu0CopyVector
            return;
    L1c2770:
        r[2].ud[0] = 0x43200000;
        f[1] = r[2].uw[0];
        f[0] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x160);
        f[12] = bozo::fdiv(call.ctx, f[0], f[1]);
        if (call.callGuest(8, 0x1110b0, 0x1c2788)) // fptosi
            return;
    L1c2788:
        r[2].ud[0] = 0x43200000;
        f[1] = r[2].uw[0];
        f[0] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0x168);
        f[12] = bozo::fdiv(call.ctx, f[0], f[1]);
        if (call.callGuest(8, 0x1110b0, 0x1c27a0)) // fptosi
            return;
    L1c27a0:
        r[3].ud[0] = sx(w.dunNumber << 2);
        r[2].ud[0] = 0x280000;
        r[2].ud[0] = sx(0x279d50u + r[3].uw[0]);
        r[2].ud[0] = sx(DC_ELEMENT(DunPrizeTables, putAreas, call.ram, r[2].uw[0]));
        DC_MEMBER(DungeonDrawMapFrame, markers, call.ram, call.sp() + 0xd0) = r[2].uw[0];
        r[4] = r[21];
        if (call.callGuest(8, 0x1c1e70, 0x1c27c8)) // CDungeonMap::ClearNPC_Cash
            return;
    L1c27c8:
        r[3].ud[0] = 0x2710;
        f[0] = r[3].uw[0];
        f[22] = bozo::ps2f::fromInt(f[0]);
        r[16] = {};
        goto L1c2ef0;
        for (;;)
        {
        L1c27e4:
            r[22] = {};
            goto L1c2ee0;
            for (;;)
            {
            L1c27f0:
                f[1] = 0x43200000;
                f[23] = bozo::fmul(call.ctx, f[1], bozo::ps2f::fromInt(r[22].uw[0]));
                f[21] = bozo::fsub(call.ctx, f[23], DC_MEMBER(FVector, x, call.ram, call.sp() + 0x120));
                f[24] = bozo::fmul(call.ctx, f[1], bozo::ps2f::fromInt(r[16].uw[0]));
                r[2].ud[0] = sx(call.sp() + 0x128);
                f[0] = DC_MEMBER(FVector, z, call.ram, r[2].uw[0]);
                f[25] = bozo::fsub(call.ctx, f[24], f[0]);
                DC_MEMBER(DungeonDrawMapFrame, distance.x, call.ram, call.sp() + 0x180) = f[21];
                DC_MEMBER(DungeonDrawMapFrame, distance.y, call.ram, call.sp() + 0x184) = 0;
                DC_MEMBER(DungeonDrawMapFrame, distance.z, call.ram, call.sp() + 0x188) = f[25];
                DC_MEMBER(DungeonDrawMapFrame, distance.w, call.ram, call.sp() + 0x18c) = 0;
                r[4].ud[0] = sx(call.sp() + 0x180);
                if (call.callGuest(8, 0x123560, 0x1c2848)) // DistVector
                    return;
            L1c2848:
                f[20] = f[0];
                r[17].ud[0] = sx((r[22].uw[0] + (((r[16].uw[0] << 2) + r[16].uw[0]) << 2)) << 4);
                r[4].ud[0] = sx(r[17].uw[0] + r[21].uw[0]);
                r[1].ud[0] = sx(r[4].uw[0] + 0x10000u);
                DC_MEMBER(DngCell, word08, call.ram, r[1].uw[0] - 0x63a8) = f[0];
                r[19].ud[0] = sx((r[4].uw[0] + 0x1c58) + 0x7ff8);
                r[5].ud[0] = sx(DC_MEMBER(DngCell, part, call.ram, r[19].uw[0]));
                r[3].ud[0] = sx(0xffffffff);
                if (r[5].ud[0] == r[3].ud[0])
                {
                    r[1].ud[0] = sx(r[4].uw[0] + 0x10000u);
                    DC_MEMBER(DngCell, word0C, call.ram, r[1].uw[0] - 0x63a4) = 0;
                }
                else
                {
                    r[3].ud[0] = 0x3b;
                    if (r[5].ud[0] == r[3].ud[0])
                    {
                        r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, dungeon, call.ram, world().dunStatus)));
                        r[3].ud[0] = 2;
                        if (r[4].ud[0] == r[3].ud[0])
                        {
                            {
                                const bool c = bozo::ps2f::lt(f[20], f[22]);
                                call.leaveCondition(c);
                                if (!c)
                                    goto L1c28ec;
                            }
                            f[22] = f[20];
                            DC_MEMBER(FVector, x, call.ram, call.sp() + 0x170) = f[23];
                            DC_MEMBER(FVector, y, call.ram, call.sp() + 0x174) = 0;
                            DC_MEMBER(FVector, z, call.ram, call.sp() + 0x178) = f[24];
                            DC_MEMBER(FVector, w, call.ram, call.sp() + 0x17c) = 0x3f800000;
                            r[3].ud[0] = 0x41;
                            DC_MEMBER(DungeonDrawMapFrame, nearestPart, call.ram, call.sp() + 0xe0) = r[3].uw[0];
                        }
                    }
                L1c28ec:
                    r[3].ud[0] = sx(DC_MEMBER(DngCell, part, call.ram, r[19].uw[0]));
                    r[4].ud[0] = 0x4b;
                    if (r[3].ud[0] == r[4].ud[0])
                    {
                        {
                            const bool c = bozo::ps2f::lt(f[20], f[22]);
                            call.leaveCondition(c);
                            if (!c)
                                goto L1c2928;
                        }
                        f[22] = f[20];
                        DC_MEMBER(FVector, x, call.ram, call.sp() + 0x170) = f[23];
                        DC_MEMBER(FVector, y, call.ram, call.sp() + 0x174) = 0;
                        DC_MEMBER(FVector, z, call.ram, call.sp() + 0x178) = f[24];
                        r[3].ud[0] = 0x3f800000;
                        DC_MEMBER(FVector, w, call.ram, call.sp() + 0x17c) = r[3].uw[0];
                        DC_MEMBER(DungeonDrawMapFrame, nearestPart, call.ram, call.sp() + 0xe0) = r[4].uw[0];
                    }
                L1c2928:
                    r[3].ud[0] = 0x43200000;
                    f[1] = r[3].uw[0];
                    f[0] = bozo::fmul(call.ctx, f[1], DC_FIELD(DngMap, viewLevel, call.ram, r[21].uw[0]));
                    {
                        const bool c = bozo::ps2f::lt(f[20], f[0]);
                        call.leaveCondition(c);
                        if (c)
                            goto L1c2954;
                    }
                    r[5] = {};
                    goto L1c2a38;
                L1c2954:
                    DC_MEMBER(FVector, x, call.ram, call.sp() + 0x140) = bozo::fsub(call.ctx, f[21], DC_MEMBER(FVector, x, call.ram, call.sp() + 0x130));
                    DC_MEMBER(FVector, y, call.ram, call.sp() + 0x144) = 0;
                    f[0] = bozo::fsub(call.ctx, f[25], DC_MEMBER(FVector, z, call.ram, call.sp() + 0x138));
                    DC_MEMBER(FVector, z, call.ram, call.sp() + 0x148) = f[0];
                    r[2].ud[0] = 0x3f800000;
                    DC_MEMBER(FVector, w, call.ram, call.sp() + 0x14c) = r[2].uw[0];
                    r[4].ud[0] = sx(call.sp() + 0x140);
                    r[5] = r[4];
                    if (call.callGuest(8, 0x121648, 0x1c2994)) // sceVu0Normalize
                        return;
                L1c2994:
                    r[4].ud[0] = sx(call.sp() + 0x150);
                    r[5].ud[0] = sx(call.sp() + 0x140);
                    if (call.callGuest(8, 0x121620, 0x1c29a4)) // sceVu0InnerProduct
                        return;
                L1c29a4:
                    r[5].ud[0] = 1;
                    r[6].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, dungeon, call.ram, world().dunStatus)));
                    r[3].ud[0] = 5;
                    if (r[6].ud[0] == r[3].ud[0])
                    {
                        r[4].ud[0] = sx(DC_MEMBER(DngCell, part, call.ram, r[19].uw[0]));
                        r[3].ud[0] = 0x2c;
                        if (r[4].ud[0] == r[3].ud[0])
                        {
                            r[3].ud[0] = 0x3f800000;
                            f[0] = r[3].uw[0];
                        }
                    }
                    f[1] = 0;
                    {
                        const bool c = bozo::ps2f::le(f[0], f[1]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L1c2a0c;
                    }
                    r[3].ud[0] = 0x43200000;
                    f[0] = r[3].uw[0];
                    {
                        const bool c = bozo::ps2f::lt(f[20], f[0]);
                        call.leaveCondition(c);
                        if (c)
                            goto L1c2a0c;
                    }
                    r[5] = {};
                L1c2a0c:
                    r[4].ud[0] = sx(DC_MEMBER(DngCell, part, call.ram, r[19].uw[0]));
                    r[3].ud[0] = sd(r[4].ud[0]) < 40 ? 1 : 0;
                    if (r[3].ud[0] == 0)
                    {
                        r[1].ud[0] = sd(r[4].ud[0]) < 44 ? 1 : 0;
                        if (r[1].ud[0] != 0)
                        {
                            r[3].ud[0] = 5;
                            if (r[6].ud[0] == r[3].ud[0])
                            {
                                r[5].ud[0] = 1;
                            }
                        }
                    }
                L1c2a38:
                    r[4].ud[0] = sx(r[17].uw[0] + r[21].uw[0]);
                    r[1].ud[0] = sx(r[4].uw[0] + 0x10000u);
                    DC_MEMBER(DngCell, word0C, call.ram, r[1].uw[0] - 0x63a4) = r[5].uw[0];
                    r[6].ud[0] = sx(DC_MEMBER(DngCell, part, call.ram, r[19].uw[0]));
                    r[3].ud[0] = sx(0xffffffff);
                    if (r[6].ud[0] != r[3].ud[0])
                    {
                        r[3].ud[0] = 1;
                        if (r[5].ud[0] == r[3].ud[0])
                        {
                            DC_MEMBER(DungeonDrawMapFrame, turnsAddr, call.ram, call.sp() + 0x100) = (r[4].uw[0] + 0x1c5c) + 0x7ff8;
                            r[2].ud[0] = sx(r[21].uw[0] + (((((r[6].uw[0] << 3) - r[6].uw[0]) << 2) + r[6].uw[0]) << 4));
                            DC_MEMBER(CDungeonParts, turns, call.ram, r[2].uw[0] + 0x590) = static_cast<uint16_t>(word(call, DC_MEMBER(DungeonDrawMapFrame, turnsAddr, call.ram, call.sp() + 0x100)));
                            r[3].ud[0] = sx(DC_MEMBER(DngCell, part, call.ram, r[19].uw[0]));
                            r[3].ud[0] = sx(r[21].uw[0] + (((((r[3].uw[0] << 3) - r[3].uw[0]) << 2) + r[3].uw[0]) << 4));
                            DC_MEMBER(CDungeonParts, posX, call.ram, r[3].uw[0] + 0x580) = f[23];
                            DC_MEMBER(CDungeonParts, posY, call.ram, r[3].uw[0] + 0x584) = 0;
                            DC_MEMBER(CDungeonParts, posZ, call.ram, r[3].uw[0] + 0x588) = f[24];
                            r[2].ud[0] = 0x3f800000;
                            DC_MEMBER(CDungeonParts, posW, call.ram, r[3].uw[0] + 0x58c) = r[2].uw[0];
                            r[17] = {};
                            goto L1c2b1c;
                            for (;;)
                            {
                            L1c2ad0:
                                r[2].ud[0] = 0x1330;
                                r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[17].uw[0], r[2].uw[0]);
                                r[1].ud[0] = sx((r[2].uw[0] + r[21].uw[0]) + 0x10000u);
                                r[3].ud[0] = sx(DC_MEMBER(DngNpc, word11D0, call.ram, r[1].uw[0] - 0x3040));
                                r[2].ud[0] = sx(DC_MEMBER(DngCell, part, call.ram, r[19].uw[0]));
                                if (r[3].ud[0] == r[2].ud[0])
                                {
                                    f[13] = 0;
                                    r[4] = r[21];
                                    r[5] = r[17];
                                    f[12] = f[23];
                                    f[14] = f[24];
                                    r[2].ud[0] = sx(DC_MEMBER(DungeonDrawMapFrame, turnsAddr, call.ram, call.sp() + 0x100));
                                    r[6].ud[0] = sx(word(call, r[2].uw[0]));
                                    if (call.callGuest(8, 0x1c1eb0, 0x1c2b18)) // CDungeonMap::ReservNPC_Draw
                                        return;
                                }
                            L1c2b18:
                                r[17].ud[0] = sx(r[17].uw[0] + 0x1);
                            L1c2b1c:
                                r[2].ud[0] = sd(r[17].ud[0]) < 4 ? 1 : 0;
                                if (r[2].ud[0] == 0)
                                    break;
                                if (call.checkpoint(32, 0x1c2ad0))
                                    return;
                            }
                            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, dungeon, call.ram, world().dunStatus)));
                            r[2].ud[0] = 4;
                            if (r[3].ud[0] == r[2].ud[0])
                            {
                                r[4].ud[0] = sx(call.sp() + 0x1a0);
                                if (call.callGuest(8, 0x12dd30, 0x1c2b48)) // MGGetAmbient
                                    return;
                            L1c2b48:
                                r[4].ud[0] = sx(call.sp() + 0x190);
                                if (call.callGuest(8, 0x12dd30, 0x1c2b54)) // MGGetAmbient
                                    return;
                            L1c2b54:
                                r[2].ud[0] = 0x43f00000;
                                f[0] = r[2].uw[0];
                                {
                                    const bool c = bozo::ps2f::le(f[20], f[0]);
                                    call.leaveCondition(c);
                                    if (!c)
                                        goto L1c2b80;
                                }
                                r[2].ud[0] = 0x43000000;
                                DC_MEMBER(DungeonDrawMapFrame, ambient.w, call.ram, call.sp() + 0x19c) = r[2].uw[0];
                                goto L1c2bb8;
                            L1c2b80:
                                f[1] = bozo::fsub(call.ctx, 0x43000000u, bozo::fsub(call.ctx, f[20], f[0]));
                                r[2].ud[0] = sx(call.sp() + 0x19c);
                                DC_MEMBER(DungeonDrawMapFrame, ambient.w, call.ram, r[2].uw[0]) = f[1];
                                f[0] = 0;
                                {
                                    const bool c = bozo::ps2f::lt(f[1], f[0]);
                                    call.leaveCondition(c);
                                    if (!c)
                                        goto L1c2bb8;
                                }
                                DC_MEMBER(DungeonDrawMapFrame, ambient.w, call.ram, r[2].uw[0]) = 0;
                            L1c2bb8:
                                r[4].ud[0] = sx(call.sp() + 0x190);
                                if (call.callGuest(8, 0x12dd00, 0x1c2bc4)) // MGSetAmbient
                                    return;
                            }
                        L1c2bc4:
                            r[3].ud[0] = sx(DC_MEMBER(DngCell, part, call.ram, r[19].uw[0]));
                            r[2].ud[0] = sx(r[21].uw[0] + (((((r[3].uw[0] << 3) - r[3].uw[0]) << 2) + r[3].uw[0]) << 4));
                            r[4].ud[0] = sx(r[2].uw[0] + 0x490);
                            if (call.callGuest(8, 0x1c16d0, 0x1c2bec)) // CDungeonParts::Draw
                                return;
                        L1c2bec:
                            r[6].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, dungeon, call.ram, world().dunStatus)));
                            r[3].ud[0] = 4;
                            if (r[6].ud[0] == r[3].ud[0])
                            {
                                r[4].ud[0] = sx(call.sp() + 0x1a0);
                                if (call.callGuest(8, 0x12dd00, 0x1c2c0c)) // MGSetAmbient
                                    return;
                            }
                        L1c2c0c:
                            r[1].ud[0] = 0x1d50000;
                            r[3].ud[0] = sx(world().debugStatus.setting18);
                            if (r[3].ud[0] != 0)
                            {
                                r[30] = {};
                                goto L1c2eb0;
                                for (;;)
                                {
                                L1c2c28:
                                    r[3].ud[0] = sx(DC_MEMBER(DngCell, part, call.ram, r[19].uw[0]));
                                    if (r[3].ud[0] == r[6].ud[0])
                                    {
                                        r[17] = {};
                                        goto L1c2e94;
                                        for (;;)
                                        {
                                        L1c2c40:
                                            r[2].ud[0] = sx(r[23].uw[0] + DC_MEMBER(DungeonDrawMapFrame, markers, call.ram, call.sp() + 0xd0));
                                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_MEMBER(PutAreaRecord, direction, call.ram, r[2].uw[0] + 0x2)));
                                            f[0] = r[2].uw[0];
                                            f[12] = bozo::ps2f::fromInt(f[0]);
                                            if (call.callGuest(8, 0x1110b0, 0x1c2c60)) // fptosi
                                                return;
                                        L1c2c60:
                                            r[3].ud[0] = sx(word(call, DC_MEMBER(DungeonDrawMapFrame, turnsAddr, call.ram, call.sp() + 0x100)));
                                            r[6].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                            r[1].ud[0] = sd(r[6].ud[0]) < 4 ? 1 : 0;
                                            if (r[1].ud[0] == 0)
                                            {
                                                r[6].ud[0] = sx(r[6].uw[0] - 0x4);
                                            }
                                            DC_MEMBER(DungeonDrawMapFrame, markerDrawn, call.ram, call.sp() + 0xf0) = 1;
                                            r[6].ud[0] = sx(4u - r[6].uw[0]);
                                            r[6].ud[0] = sx((r[6].uw[0] << 4) - r[6].uw[0]);
                                            f[1] = bozo::fmul(call.ctx, gpWord(call, -0x7f50), bozo::ps2f::fromInt(((r[6].uw[0] << 2) - r[6].uw[0]) << 1));
                                            f[20] = bozo::fdiv(call.ctx, f[1], 0x43340000u);
                                            r[6].ud[0] = sx((((r[17].uw[0] << 1) + r[17].uw[0]) << 3) + (r[23].uw[0] + DC_MEMBER(DungeonDrawMapFrame, markers, call.ram, call.sp() + 0xd0)));
                                            f[1] = 0x41200000;
                                            DC_MEMBER(DungeonDrawMapFrame, cornerX[0], call.ram, call.sp() + 0x230) = bozo::fmul(call.ctx, f[1], DC_MEMBER(PutAreaRecord, boxes[0].x0, call.ram, r[6].uw[0] + 0x4));
                                            f[21] = bozo::fmul(call.ctx, f[1], DC_MEMBER(PutAreaRecord, boxes[0].y0, call.ram, r[6].uw[0] + 0x8));
                                            DC_MEMBER(DungeonDrawMapFrame, cornerZ[0], call.ram, call.sp() + 0x240) = bozo::fmul(call.ctx, f[1], DC_MEMBER(PutAreaRecord, boxes[0].z0, call.ram, r[6].uw[0] + 0xc));
                                            r[3].ud[0] = sx(call.sp() + 0x23c);
                                            DC_MEMBER(DungeonDrawMapFrame, cornerX[3], call.ram, r[3].uw[0]) = bozo::fmul(call.ctx, f[1], DC_MEMBER(PutAreaRecord, boxes[0].x1, call.ram, r[6].uw[0] + 0x10));
                                            f[0] = bozo::fmul(call.ctx, f[1], DC_MEMBER(PutAreaRecord, boxes[0].z1, call.ram, r[6].uw[0] + 0x18));
                                            r[6].ud[0] = sx(call.sp() + 0x24c);
                                            DC_MEMBER(DungeonDrawMapFrame, cornerZ[3], call.ram, r[6].uw[0]) = f[0];
                                            DC_MEMBER(DungeonDrawMapFrame, cornerX[1], call.ram, call.sp() + 0x234) = DC_MEMBER(DungeonDrawMapFrame, cornerX[3], call.ram, r[3].uw[0]);
                                            DC_MEMBER(DungeonDrawMapFrame, cornerZ[1], call.ram, call.sp() + 0x244) = DC_MEMBER(DungeonDrawMapFrame, cornerZ[0], call.ram, call.sp() + 0x240);
                                            DC_MEMBER(DungeonDrawMapFrame, cornerX[2], call.ram, call.sp() + 0x238) = DC_MEMBER(DungeonDrawMapFrame, cornerX[0], call.ram, call.sp() + 0x230);
                                            f[0] = DC_MEMBER(DungeonDrawMapFrame, cornerZ[3], call.ram, r[6].uw[0]);
                                            DC_MEMBER(DungeonDrawMapFrame, cornerZ[2], call.ram, call.sp() + 0x248) = f[0];
                                            r[18] = {};
                                            goto L1c2e48;
                                            for (;;)
                                            {
                                            L1c2d54:
                                                r[20].ud[0] = sx(r[18].uw[0] << 2);
                                                f[12] = f[20];
                                                if (call.callGuest(8, 0x11d8a0, 0x1c2d64)) // sinf
                                                    return;
                                            L1c2d64:
                                                r[2].ud[0] = sx(r[20].uw[0] + call.sp());
                                                f[26] = DC_ELEMENT(DungeonDrawMapFrame, cornerZ, call.ram, r[2].uw[0] + 0x240);
                                                f[1] = f[26] ^ 0x80000000;
                                                f[25] = bozo::fmul(call.ctx, f[1], f[0]);
                                                f[12] = f[20];
                                                if (call.callGuest(8, 0x11d6b0, 0x1c2d80)) // cosf
                                                    return;
                                            L1c2d80:
                                                f[27] = DC_ELEMENT(DungeonDrawMapFrame, cornerX, call.ram, (r[20].uw[0] + call.sp()) + 0x230);
                                                f[0] = bozo::fsub(call.ctx, f[25], bozo::fmul(call.ctx, f[27], f[0]));
                                                DC_MEMBER(DungeonDrawMapFrame, cornerOffset, call.ram, call.sp() + 0x110) = r[18].uw[0] << 4;
                                                r[2].ud[0] = sx(DC_MEMBER(DungeonDrawMapFrame, cornerOffset, call.ram, call.sp() + 0x110) + call.sp());
                                                r[20].ud[0] = sx(r[2].uw[0] + 0x1b0);
                                                DC_MEMBER(FVector, x, call.ram, r[20].uw[0]) = f[0];
                                                f[12] = f[20];
                                                if (call.callGuest(8, 0x11d8a0, 0x1c2db4)) // sinf
                                                    return;
                                            L1c2db4:
                                                f[1] = f[27] ^ 0x80000000;
                                                f[25] = bozo::fmul(call.ctx, f[1], f[0]);
                                                f[12] = f[20];
                                                if (call.callGuest(8, 0x11d6b0, 0x1c2dc8)) // cosf
                                                    return;
                                            L1c2dc8:
                                                r[3].ud[0] = sx(DC_MEMBER(DungeonDrawMapFrame, cornerOffset, call.ram, call.sp() + 0x110) + call.sp());
                                                r[4].ud[0] = sx(r[3].uw[0] + 0x1b8);
                                                DC_MEMBER(FVector, z, call.ram, r[4].uw[0]) = bozo::fadd(call.ctx, f[25], bozo::fmul(call.ctx, f[26], f[0]));
                                                r[2].ud[0] = 0xffffffffbf800000ull;
                                                f[1] = r[2].uw[0];
                                                f[0] = bozo::fmul(call.ctx, DC_MEMBER(FVector, x, call.ram, r[20].uw[0]), f[1]);
                                                DC_MEMBER(FVector, x, call.ram, r[20].uw[0]) = f[0];
                                                DC_MEMBER(FVector, x, call.ram, r[20].uw[0]) = bozo::fadd(call.ctx, f[0], f[23]);
                                                DC_MEMBER(DungeonDrawMapFrame, corners[0].y, call.ram, r[3].uw[0] + 0x1b4) = bozo::fadd(call.ctx, 0x40000000u, f[21]);
                                                f[0] = bozo::fadd(call.ctx, DC_MEMBER(FVector, z, call.ram, r[4].uw[0]), f[24]);
                                                DC_MEMBER(FVector, z, call.ram, r[4].uw[0]) = f[0];
                                                r[2].ud[0] = 0x3f800000;
                                                DC_MEMBER(DungeonDrawMapFrame, corners[0].w, call.ram, r[3].uw[0] + 0x1bc) = r[2].uw[0];
                                                r[4].ud[0] = sx(r[3].uw[0] + 0x1f0);
                                                r[5] = r[20];
                                                r[6] = {};
                                                if (call.callGuest(8, 0x12e290, 0x1c2e38)) // MGRotTransPers
                                                    return;
                                            L1c2e38:
                                                if (r[2].ud[0] == 0)
                                                {
                                                    DC_MEMBER(DungeonDrawMapFrame, markerDrawn, call.ram, call.sp() + 0xf0) = 0;
                                                }
                                                r[18].ud[0] = sx(r[18].uw[0] + 0x1);
                                            L1c2e48:
                                                r[3].ud[0] = sd(r[18].ud[0]) < 4 ? 1 : 0;
                                                if (r[3].ud[0] == 0)
                                                    break;
                                                if (call.checkpoint(32, 0x1c2d54))
                                                    return;
                                            }
                                            r[3].ud[0] = sx(DC_MEMBER(DungeonDrawMapFrame, markerDrawn, call.ram, call.sp() + 0xf0));
                                            if (r[3].ud[0] != 0)
                                            {
                                                r[2].ud[0] = 0x40;
                                                DC_MEMBER(StackArgs, arg9, call.ram, call.sp()) = r[2].ud[0];
                                                r[4].ud[0] = 0;
                                                r[5].ud[0] = sx(call.sp() + 0x1f0);
                                                r[6].ud[0] = sx(call.sp() + 0x200);
                                                r[7].ud[0] = sx(call.sp() + 0x210);
                                                r[8].ud[0] = sx(call.sp() + 0x220);
                                                r[9].ud[0] = 0x80;
                                                r[10] = {};
                                                r[11] = {};
                                                if (call.callGuest(8, 0x15ded0, 0x1c2e90)) // setColSprite
                                                    return;
                                            }
                                        L1c2e90:
                                            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
                                        L1c2e94:
                                            r[3].ud[0] = sx(r[23].uw[0] + DC_MEMBER(DungeonDrawMapFrame, markers, call.ram, call.sp() + 0xd0));
                                            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_MEMBER(PutAreaRecord, boxCount, call.ram, r[3].uw[0] + 0x1)));
                                            r[3].ud[0] = sd(r[17].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
                                            if (r[3].ud[0] == 0)
                                                break;
                                            if (call.checkpoint(32, 0x1c2c40))
                                                return;
                                        }
                                    }
                                    r[30].ud[0] = sx(r[30].uw[0] + 0x1);
                                L1c2eb0:
                                    r[6].ud[0] = sx((r[30].uw[0] << 2) + r[30].uw[0]);
                                    r[23].ud[0] = sx((r[6].uw[0] + (r[6].uw[0] << 2)) << 2);
                                    r[6].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(PutAreaRecord, part, call.ram, DC_MEMBER(DungeonDrawMapFrame, markers, call.ram, call.sp() + 0xd0) + r[23].uw[0])));
                                    r[3].ud[0] = sx(0xffffffff);
                                    if (r[6].ud[0] == r[3].ud[0])
                                        break;
                                    if (call.checkpoint(32, 0x1c2c28))
                                        return;
                                }
                            }
                        }
                    }
                }
                r[22].ud[0] = sx(r[22].uw[0] + 0x1);
            L1c2ee0:
                r[3].ud[0] = sd(r[22].ud[0]) < 20 ? 1 : 0;
                if (r[3].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1c27f0))
                    return;
            }
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1c2ef0:
            r[3].ud[0] = sd(r[16].ud[0]) < 20 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1c27e4))
                return;
        }
        r[3].ud[0] = 0x2710;
        f[0] = bozo::ps2f::fromInt(r[3].uw[0]);
        {
            const bool c = bozo::ps2f::lt(f[22], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L1c2f68;
        }
        f[12] = 0x41200000;
        r[2].ud[0] = 0x43fa0000;
        f[13] = r[2].uw[0];
        r[4].ud[0] = sx(call.sp() + 0x258);
        r[5].ud[0] = sx(call.sp() + 0x25c);
        r[6].ud[0] = sx(call.sp() + 0x170);
        if (call.callGuest(8, 0x15ac00, 0x1c2f40)) // SndGetVolPan
            return;
    L1c2f40:
        r[4].ud[0] = sx(DC_MEMBER(DungeonDrawMapFrame, nearestPart, call.ram, call.sp() + 0xe0));
        f[12] = word(call, call.sp() + 0x258);
        r[5] = {};
        if (call.callGuest(8, 0x15aab0, 0x1c2f54)) // SndSetSeVolf
            return;
    L1c2f54:
        r[4].ud[0] = sx(DC_MEMBER(DungeonDrawMapFrame, nearestPart, call.ram, call.sp() + 0xe0));
        f[12] = word(call, call.sp() + 0x25c);
        r[5] = {};
        if (call.callGuest(8, 0x15ab10, 0x1c2f68)) // SndSetSePanf
            return;
    L1c2f68:
        f[27] = DC_MEMBER(FloatSaves, f27, call.ram, call.sp() + 0x2c);
        f[26] = DC_MEMBER(FloatSaves, f26, call.ram, call.sp() + 0x28);
        f[25] = DC_MEMBER(FloatSaves, f25, call.ram, call.sp() + 0x24);
        f[24] = DC_MEMBER(FloatSaves, f24, call.ram, call.sp() + 0x20);
        f[23] = DC_MEMBER(FloatSaves, f23, call.ram, call.sp() + 0x1c);
        f[22] = DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x18);
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x14);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp() + 0x10);
        call.close(0x260, saves);
    }
    DC_RESUMES(0x1c2690, 0x1c26f8, 0x1c2708, 0x1c2760, 0x1c2770, 0x1c2788, 0x1c27a0, 0x1c27c8, 0x1c2848, 0x1c2994,
               0x1c29a4, 0x1c2b18, 0x1c2ad0, 0x1c2b48, 0x1c2b54, 0x1c2bc4, 0x1c2bec, 0x1c2c0c, 0x1c2c60, 0x1c2d64,
               0x1c2d80, 0x1c2db4, 0x1c2dc8, 0x1c2e38, 0x1c2d54, 0x1c2e90, 0x1c2c40, 0x1c2c28, 0x1c27f0, 0x1c27e4,
               0x1c2f40, 0x1c2f54, 0x1c2f68);

    // int CDungeonMap::CheckAtra(float *, float): whether an Atla is near a place.
    DC_FUNCTION(0x1c7fa0, "CheckAtra__11CDungeonMapFPff", int, CDungeonMap_CheckAtra, (Pointer<DngMap> self, int a1, Float a2))
    {
        if (int(world().dunNumber) >= 6)
            return 1;
        int i = 0;
        for (;;)
        {
            if (i >= int(self->atlaBallCount))
                return 1;
            loopTurned();
            int n = (i << 5) + self.address;
            if (Member(DngAtlaBall, active, uint32_t(n + 48276)) && DistVector2(n + 48256, a1) < a2)
                return 0;
            i++;
        }
    }

    // void CDungeonMap::buildEventData(int, int, int): the floor's events built (by dunNumber).
    DC_ROUTINE(0x1c8540, "buildEventData__11CDungeonMapFiii", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
                                                                    {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1c85a0: goto L1c85a0;
        case 0x1c85d4: goto L1c85d4;
        case 0x1c8604: goto L1c8604;
        case 0x1c8620: goto L1c8620;
        case 0x1c8644: goto L1c8644;
        case 0x1c8668: goto L1c8668;
        case 0x1c8684: goto L1c8684;
        case 0x1c86f0: goto L1c86f0;
        case 0x1c8708: goto L1c8708;
        case 0x1c873c: goto L1c873c;
        case 0x1c8770: goto L1c8770;
        case 0x1c8794: goto L1c8794;
        case 0x1c87e0: goto L1c87e0;
        case 0x1c85e0: goto L1c85e0;
        case 0x1c8800: goto L1c8800;
        case 0x1c8814: goto L1c8814;
        case 0x1c8848: goto L1c8848;
        case 0x1c8878: goto L1c8878;
        case 0x1c8894: goto L1c8894;
        case 0x1c88b8: goto L1c88b8;
        case 0x1c88dc: goto L1c88dc;
        case 0x1c8900: goto L1c8900;
        case 0x1c880c: goto L1c880c;
        case 0x1c8930: goto L1c8930;
        case 0x1c8960: goto L1c8960;
        case 0x1c897c: goto L1c897c;
        case 0x1c89a0: goto L1c89a0;
        case 0x1c89c4: goto L1c89c4;
        case 0x1c8a00: goto L1c8a00;
        case 0x1c8a7c: goto L1c8a7c;
        case 0x1c8ad0: goto L1c8ad0;
        case 0x1c8adc: goto L1c8adc;
        case 0x1c8b4c: goto L1c8b4c;
        case 0x1c893c: goto L1c893c;
        default: break;
        }
        call.open(0xe0, saves);
        r[18] = r[4];
        r[17] = r[5];
        r[16] = r[7];
        r[3].ud[0] = 1;
        if (r[6].ud[0] == r[3].ud[0])
        {
            r[19] = {};
            if (r[16].ud[0] == 0)
            {
                r[19] = r[3];
            }
            r[20] = {};
            if (call.callGuest(8, 0x1046f8, 0x1c85a0)) // rand
                return;
        L1c85a0:
            f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
            f[1] = bozo::fmul(call.ctx, 0x40800000u, f[1]);
            r[2].ud[0] = 0x4f000000;
            f[0] = r[2].uw[0];
            f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
            if (call.callGuest(8, 0x1110b0, 0x1c85d4)) // fptosi
                return;
        L1c85d4:
            r[23].ud[0] = sx(r[2].uw[0] + 0x1);
            goto L1c87e4;
            for (;;)
            {
            L1c85e0:
                r[4].ud[0] = sx((r[18].uw[0] + 0x1c58) + 0x7ff8);
                r[5] = {};
                r[6] = {};
                r[7].ud[0] = 0x14;
                r[8] = r[7];
                r[9].ud[0] = sx(call.sp() + 0xa0);
                if (call.callGuest(8, 0x1c03c0, 0x1c8604)) // SearchiDoPutArea
                    return;
            L1c8604:
                r[21].ud[0] = 1;
                r[2].ud[0] = 0x41a00000;
                f[12] = r[2].uw[0];
                r[4] = r[18];
                r[5].ud[0] = sx(call.sp() + 0xa0);
                if (call.callGuest(8, 0x1c7ee0, 0x1c8620)) // CDungeonMap::CheckTreasureBox
                    return;
            L1c8620:
                if (r[2].ud[0] == 0)
                {
                    r[21] = {};
                }
                r[2].ud[0] = 0x41a00000;
                f[12] = r[2].uw[0];
                r[4] = r[18];
                r[5].ud[0] = sx(call.sp() + 0xa0);
                if (call.callGuest(8, 0x1c7fa0, 0x1c8644)) // CDungeonMap::CheckAtra
                    return;
            L1c8644:
                if (r[2].ud[0] == 0)
                {
                    r[21] = {};
                }
                r[2].ud[0] = 0x41a00000;
                f[12] = r[2].uw[0];
                r[4] = r[18];
                r[5].ud[0] = sx(call.sp() + 0xa0);
                if (call.callGuest(8, 0x1c79f0, 0x1c8668)) // CDungeonMap::CheckTrapCircle
                    return;
            L1c8668:
                if (r[2].ud[0] != 0)
                {
                    r[21] = {};
                }
                if (r[21].ud[0] != 0)
                {
                    if (call.callGuest(8, 0x1046f8, 0x1c8684)) // rand
                        return;
                L1c8684:
                    f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
                    f[1] = bozo::fdiv(call.ctx, bozo::fmul(call.ctx, 0x42c80000u, f[1]), 0x4f000000u);
                    r[2].ud[0] = 0x42b00000;
                    f[0] = r[2].uw[0];
                    {
                        const bool c = bozo::ps2f::lt(f[1], f[0]);
                        call.leaveCondition(c);
                        if (c)
                            goto L1c877c;
                    }
                    r[2].ud[0] = sd(r[20].ud[0]) < 2 ? 1 : 0;
                    if (r[2].ud[0] == 0)
                    {
                        r[4].ud[0] = sx(w.dunNumber);
                        r[5] = r[17];
                        r[6] = r[19];
                        r[7] = {};
                        if (call.callGuest(8, 0x1bfef0, 0x1c86f0)) // PresetSmallItemNo_Get
                            return;
                    L1c86f0:
                        r[21] = r[2];
                        r[2].ud[0] = sx(0xffffffff);
                        if (r[21].ud[0] == r[2].ud[0])
                            goto L1c87e4;
                        if (call.callGuest(8, 0x1046f8, 0x1c8708)) // rand
                            return;
                    L1c8708:
                        f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
                        f[1] = bozo::fmul(call.ctx, 0x40c00000u, f[1]);
                        r[2].ud[0] = 0x4f000000;
                        f[0] = r[2].uw[0];
                        f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
                        if (call.callGuest(8, 0x1110b0, 0x1c873c)) // fptosi
                            return;
                    L1c873c:
                        if (sd(r[2].ud[0]) < 0)
                            goto L1c8750;
                        r[3].ud[0] = sd(r[2].ud[0]) < 6 ? 1 : 0;
                        if (r[3].ud[0] == 0)
                        {
                        L1c8750:
                            r[2].ud[0] = 1;
                        }
                        r[4] = r[18];
                        r[5].ud[0] = sx(call.sp() + 0xa0);
                        r[6] = r[21];
                        r[7] = {};
                        r[8] = r[2];
                        if (call.callGuest(8, 0x1c8240, 0x1c8770)) // CDungeonMap::SetTreasureBox
                            return;
                    L1c8770:
                        r[20].ud[0] = sx(r[20].uw[0] + 0x1);
                        goto L1c87e4;
                    }
                L1c877c:
                    r[4].ud[0] = sx(w.dunNumber);
                    r[5] = r[17];
                    r[6] = r[19];
                    r[7].ud[0] = 1;
                    if (call.callGuest(8, 0x1bfef0, 0x1c8794)) // PresetSmallItemNo_Get
                        return;
                L1c8794:
                    if (r[16].ud[0] != 0)
                    {
                        if (r[20].ud[0] == 0)
                        {
                            r[2].ud[0] = 0xe9;
                        }
                        r[3].ud[0] = 1;
                        if (r[20].ud[0] == r[3].ud[0])
                        {
                            r[2].ud[0] = 0xea;
                        }
                    }
                    r[3].ud[0] = sx(0xffffffff);
                    if (r[2].ud[0] != r[3].ud[0])
                    {
                        r[4] = r[18];
                        r[5].ud[0] = sx(call.sp() + 0xa0);
                        r[6] = r[2];
                        r[7].ud[0] = 1;
                        r[8] = {};
                        if (call.callGuest(8, 0x1c8240, 0x1c87e0)) // CDungeonMap::SetTreasureBox
                            return;
                    L1c87e0:
                        r[20].ud[0] = sx(r[20].uw[0] + 0x1);
                    }
                }
            L1c87e4:
                r[2].ud[0] = sd(r[20].ud[0]) < sd(sx(r[23].uw[0] + 0x3)) ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1c85e0))
                    return;
            }
            r[4] = r[18];
            if (call.callGuest(8, 0x1c79b0, 0x1c8800)) // CDungeonMap::initTrapCircle
                return;
        L1c8800:
            r[19] = {};
            goto L1c8904;
            for (;;)
            {
            L1c880c:
                if (call.callGuest(8, 0x1046f8, 0x1c8814)) // rand
                    return;
            L1c8814:
                f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
                f[1] = bozo::fmul(call.ctx, 0x42c80000u, f[1]);
                r[2].ud[0] = 0x4f000000;
                f[0] = r[2].uw[0];
                f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
                if (call.callGuest(8, 0x1110b0, 0x1c8848)) // fptosi
                    return;
            L1c8848:
                r[1].ud[0] = sd(r[2].ud[0]) < 21 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[4].ud[0] = sx((r[18].uw[0] + 0x1c58) + 0x7ff8);
                    r[5] = {};
                    r[6] = {};
                    r[7].ud[0] = 0x14;
                    r[8] = r[7];
                    r[9].ud[0] = sx(call.sp() + 0xb0);
                    if (call.callGuest(8, 0x1c03c0, 0x1c8878)) // SearchiDoPutArea
                        return;
                L1c8878:
                    r[21].ud[0] = 1;
                    r[2].ud[0] = 0x41a00000;
                    f[12] = r[2].uw[0];
                    r[4] = r[18];
                    r[5].ud[0] = sx(call.sp() + 0xb0);
                    if (call.callGuest(8, 0x1c7ee0, 0x1c8894)) // CDungeonMap::CheckTreasureBox
                        return;
                L1c8894:
                    if (r[2].ud[0] == 0)
                    {
                        r[21] = {};
                    }
                    r[2].ud[0] = 0x41a00000;
                    f[12] = r[2].uw[0];
                    r[4] = r[18];
                    r[5].ud[0] = sx(call.sp() + 0xb0);
                    if (call.callGuest(8, 0x1c7fa0, 0x1c88b8)) // CDungeonMap::CheckAtra
                        return;
                L1c88b8:
                    if (r[2].ud[0] == 0)
                    {
                        r[21] = {};
                    }
                    r[2].ud[0] = 0x41a00000;
                    f[12] = r[2].uw[0];
                    r[4] = r[18];
                    r[5].ud[0] = sx(call.sp() + 0xb0);
                    if (call.callGuest(8, 0x1c79f0, 0x1c88dc)) // CDungeonMap::CheckTrapCircle
                        return;
                L1c88dc:
                    if (r[2].ud[0] != 0)
                    {
                        r[21] = {};
                    }
                    if (r[21].ud[0] != 0)
                    {
                        r[4] = r[18];
                        r[5].ud[0] = sx(call.sp() + 0xb0);
                        if (call.callGuest(8, 0x1c7ab0, 0x1c8900)) // CDungeonMap::SetupTrapCircle
                            return;
                    }
                }
            L1c8900:
                r[19].ud[0] = sx(r[19].uw[0] + 0x1);
            L1c8904:
                r[3].ud[0] = sd(r[19].ud[0]) < 3 ? 1 : 0;
                if (r[3].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1c880c))
                    return;
            }
            if (r[16].ud[0] != 0)
            {
                r[20] = {};
                r[4].ud[0] = sx(w.dunNumber);
                r[5] = r[17];
                r[6].ud[0] = sx(call.sp() + 0xc0);
                if (call.callGuest(8, 0x1c0d20, 0x1c8930)) // BtAtraFloorCyoice
                    return;
            L1c8930:
                r[16] = r[2];
                goto L1c8b80;
                for (;;)
                {
                L1c893c:
                    r[4].ud[0] = sx((r[18].uw[0] + 0x1c58) + 0x7ff8);
                    r[5] = {};
                    r[6] = {};
                    r[7].ud[0] = 0x14;
                    r[8] = r[7];
                    r[9].ud[0] = sx(call.sp() + 0xb0);
                    if (call.callGuest(8, 0x1c03c0, 0x1c8960)) // SearchiDoPutArea
                        return;
                L1c8960:
                    r[21].ud[0] = 1;
                    r[2].ud[0] = 0x41a00000;
                    f[12] = r[2].uw[0];
                    r[4] = r[18];
                    r[5].ud[0] = sx(call.sp() + 0xb0);
                    if (call.callGuest(8, 0x1c7ee0, 0x1c897c)) // CDungeonMap::CheckTreasureBox
                        return;
                L1c897c:
                    if (r[2].ud[0] == 0)
                    {
                        r[21] = {};
                    }
                    r[2].ud[0] = 0x41a00000;
                    f[12] = r[2].uw[0];
                    r[4] = r[18];
                    r[5].ud[0] = sx(call.sp() + 0xb0);
                    if (call.callGuest(8, 0x1c7fa0, 0x1c89a0)) // CDungeonMap::CheckAtra
                        return;
                L1c89a0:
                    if (r[2].ud[0] == 0)
                    {
                        r[21] = {};
                    }
                    r[2].ud[0] = 0x41a00000;
                    f[12] = r[2].uw[0];
                    r[4] = r[18];
                    r[5].ud[0] = sx(call.sp() + 0xb0);
                    if (call.callGuest(8, 0x1c79f0, 0x1c89c4)) // CDungeonMap::CheckTrapCircle
                        return;
                L1c89c4:
                    if (r[2].ud[0] != 0)
                    {
                        r[21] = {};
                    }
                    if (r[21].ud[0] != 0)
                    {
                        r[1].ud[0] = sx(r[18].uw[0] + 0x10000u);
                        r[2].ud[0] = sx(r[18].uw[0] + (DC_MEMBER(DngMap, atlaBallCount, call.ram, r[1].uw[0] - 0x4280) << 5));
                        r[4].ud[0] = sx((r[2].uw[0] + 0x3c88) + 0x7ff8);
                        r[5].ud[0] = sx(call.sp() + 0xb0);
                        if (call.callGuest(8, 0x121830, 0x1c8a00)) // sceVu0CopyVector
                            return;
                    L1c8a00:
                        r[1].ud[0] = sx(r[18].uw[0] + 0x10000u);
                        r[2].ud[0] = sx((DC_MEMBER(DngMap, atlaBallCount, call.ram, r[1].uw[0] - 0x4280) << 5) + r[18].uw[0]);
                        r[1].ud[0] = sx(r[2].uw[0] + 0x10000u);
                        DC_MEMBER(DngAtlaBall, bob, call.ram, r[1].uw[0] - 0x4368) = 0;
                        r[1].ud[0] = sx(r[18].uw[0] + 0x10000u);
                        r[2].ud[0] = sx((DC_MEMBER(DngMap, atlaBallCount, call.ram, r[1].uw[0] - 0x4280) << 5) + r[18].uw[0]);
                        r[1].ud[0] = sx(r[2].uw[0] + 0x10000u);
                        DC_MEMBER(DngAtlaBall, atlaNo, call.ram, r[1].uw[0] - 0x4370) = DC_ELEMENT(BuildEventDataFrame, atlaNos, call.ram, ((r[20].uw[0] << 2) + call.sp()) + 0xc0);
                        r[3].ud[0] = 1;
                        r[1].ud[0] = sx(r[18].uw[0] + 0x10000u);
                        r[2].ud[0] = sx((DC_MEMBER(DngMap, atlaBallCount, call.ram, r[1].uw[0] - 0x4280) << 5) + r[18].uw[0]);
                        r[1].ud[0] = sx(r[2].uw[0] + 0x10000u);
                        DC_MEMBER(DngAtlaBall, active, call.ram, r[1].uw[0] - 0x436c) = r[3].uw[0];
                        r[4] = {};
                        goto L1c8ab4;
                    L1c8a7c:
                        r[1].ud[0] = sx(((((r[4].uw[0] << 2) + r[4].uw[0]) << 4) + r[18].uw[0]) + 0x10000u);
                        r[3].ud[0] = sx(DC_MEMBER(DngEvent, kind, call.ram, r[1].uw[0] - 0x72a8));
                        r[2].ud[0] = sx(0xffffffff);
                        if (r[3].ud[0] == r[2].ud[0])
                        {
                            r[22] = r[4];
                        }
                        else
                        {
                            r[4].ud[0] = sx(r[4].uw[0] + 0x1);
                        L1c8ab4:
                            r[2].ud[0] = sd(r[4].ud[0]) < 48 ? 1 : 0;
                            if (r[2].ud[0] != 0)
                            {
                                if (call.checkpoint(32, 0x1c8a7c))
                                    return;
                                goto L1c8a7c;
                            }
                            r[2].ud[0] = 0x2a0000;
                            r[4].ud[0] = 0x29bec0;
                            if (call.callGuest(8, 0x104698, 0x1c8ad0)) // printf
                                return;
                        L1c8ad0:
                            r[4].ud[0] = sx(0xffffffff);
                            if (call.callGuest(8, 0x101770, 0x1c8adc)) // exit
                                return;
                        }
                    L1c8adc:
                        r[17].ud[0] = sx(((r[22].uw[0] << 2) + r[22].uw[0]) << 4);
                        r[3].ud[0] = sx(r[17].uw[0] + r[18].uw[0]);
                        r[1].ud[0] = sx(r[3].uw[0] + 0x10000u);
                        DC_MEMBER(DngEvent, kind, call.ram, r[1].uw[0] - 0x72a8) = 3;
                        r[1].ud[0] = sx(r[3].uw[0] + 0x10000u);
                        DC_MEMBER(DngEvent, word0C, call.ram, r[1].uw[0] - 0x72a4) = 0;
                        r[1].ud[0] = sx(r[3].uw[0] + 0x10000u);
                        DC_MEMBER(DngEvent, cellX, call.ram, r[1].uw[0] - 0x72b0) = r[30].uw[0];
                        r[1].ud[0] = sx(r[3].uw[0] + 0x10000u);
                        DC_MEMBER(DngEvent, cellZ, call.ram, r[1].uw[0] - 0x72ac) = r[30].uw[0];
                        r[1].ud[0] = sx(r[18].uw[0] + 0x10000u);
                        r[2].ud[0] = sx(DC_MEMBER(DngMap, atlaBallCount, call.ram, r[1].uw[0] - 0x4280));
                        r[1].ud[0] = sx(r[3].uw[0] + 0x10000u);
                        DC_MEMBER(DngEvent, index, call.ram, r[1].uw[0] - 0x7288) = r[2].uw[0];
                        r[4].ud[0] = sx((r[3].uw[0] + 0xd68) + 0x7ff8);
                        r[5].ud[0] = sx(call.sp() + 0xb0);
                        if (call.callGuest(8, 0x121830, 0x1c8b4c)) // sceVu0CopyVector
                            return;
                    L1c8b4c:
                        r[4].ud[0] = 0x41500000;
                        r[1].ud[0] = sx((r[17].uw[0] + r[18].uw[0]) + 0x10000u);
                        DC_MEMBER(DngEvent, radius, call.ram, r[1].uw[0] - 0x728c) = r[4].uw[0];
                        r[1].ud[0] = sx(r[18].uw[0] + 0x10000u);
                        r[3].ud[0] = sx(DC_MEMBER(DngMap, atlaBallCount, call.ram, r[1].uw[0] - 0x4280) + 0x1);
                        r[1].ud[0] = sx(r[18].uw[0] + 0x10000u);
                        DC_MEMBER(DngMap, atlaBallCount, call.ram, r[1].uw[0] - 0x4280) = r[3].uw[0];
                        r[20].ud[0] = sx(r[20].uw[0] + 0x1);
                    }
                L1c8b80:
                    r[3].ud[0] = sd(r[20].ud[0]) < sd(r[16].ud[0]) ? 1 : 0;
                    if (r[3].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x1c893c))
                        return;
                }
            }
        }
        call.close(0xe0, saves);
    }
    DC_RESUMES(0x1c8540, 0x1c85a0, 0x1c85d4, 0x1c8604, 0x1c8620, 0x1c8644, 0x1c8668, 0x1c8684, 0x1c86f0, 0x1c8708,
               0x1c873c, 0x1c8770, 0x1c8794, 0x1c87e0, 0x1c85e0, 0x1c8800, 0x1c8814, 0x1c8848, 0x1c8878, 0x1c8894,
               0x1c88b8, 0x1c88dc, 0x1c8900, 0x1c880c, 0x1c8930, 0x1c8960, 0x1c897c, 0x1c89a0, 0x1c89c4, 0x1c8a00,
               0x1c8a7c, 0x1c8ad0, 0x1c8adc, 0x1c8b4c, 0x1c893c);

    // void CDungeonMap::GetRoomLinkInfo(): the rooms' links read.
    DC_FUNCTION(0x1c95d0, "GetRoomLinkInfo__11CDungeonMapFv", void, CDungeonMap_GetRoomLinkInfo, (Pointer<DngMap> self))
    {
        Frame<0x210> frame;
        int i, i2, i3, i4, i5, i6, n = 0, n2 = 0, i7, i8;
        int n3, cells, cells2, n4, n5, n6, n7, n8, n9, n10;
        int n11, n12, n13, n14, i9, i10, n15, cells3, n16, n17;
        int n18, n19 = 0, n20, n21, n22, n23, i11, n24, n25, n26;
        int n27, n28, i12, n29, n30, n31, i13, n32, n33, i14;
        int n34, cells4, i15, n35, i16, n36, fptosi2, n37, n38, n39;
        int n40, cellZ, cellZ2;
        Pointer<GetRoomLinkInfoFrame> getRoomLinkInfoFrame, getRoomLinkInfoFrame2;
        Pointer<ScanRoomInfoWork> scanRoomInfoWork2, scanRoomInfoWork3, scanRoomInfoWork4, scanRoomInfoWork5;
        Pointer<DngRoomLink> dngRoomLink;
        i = 0;
        for (i2 = 0; turn(i2 < 4); i2++)
            Member(DngRoomLink, boxSet, uint32_t((((i2 << 1) + i2) << 3) + self.address + 48540)) = 0;
        for (i3 = 0; turn(i3 < 256); i3++)
            Element(ScanRoomInfoWork, cells, uint32_t((i3 << 2) + 0x1d569a0)) = -1;
        i4 = 0;
        for (i5 = 0; turn(i5 < 16); i5++)
        {
            i6 = 0;
            for (;;)
            {
                if (i6 >= 16)
                    goto L1;
                loopTurned();
                if (Pointer<DngCell>(((i6 + (((i5 << 2) + i5) << 2)) << 4) + self.address + 40016)->part == 30)
                    break;
                i6++;
            }
            n = i6;
            n2 = i5;
        L1:
            ;
        }
        for (i7 = 0; turn(i7 < 16); i7++)
        {
            i8 = 0;
            for (;;)
            {
                if (i8 >= 16)
                    goto L2;
                loopTurned();
                n3 = i8 + (((i7 << 2) + i7) << 2);
                if (Member(BuildMapCell, flags, uint32_t((((((n3 << 3) + n3) << 1) + n3) << 2) + 0x1d56de8)) & 4)
                {
                    getRoomLinkInfoFrame = Pointer<GetRoomLinkInfoFrame>((i4 << 3) + (frame + 0));
                    getRoomLinkInfoFrame->cells[0] = i8;
                    getRoomLinkInfoFrame->cells[1] = i7;
                    i4++;
                    if (i4 >= 32)
                        break;
                }
                i8++;
            }
            i7 = 16;
        L2:
            ;
        }
        getRoomLinkInfoFrame2 = Pointer<GetRoomLinkInfoFrame>((fptosi(Float(i4) * Float(at_1046f8()) / 2.1474836e+09f) << 3) + (frame + 0));
        cells = getRoomLinkInfoFrame2->cells[0];
        cells2 = getRoomLinkInfoFrame2->cells[1];
        n4 = (cells + (cells2 << 4)) << 2;
        Element(ScanRoomInfoWork, cells, uint32_t(n4 + 0x1d569a0)) = 9;
        n5 = cells + (((cells2 << 2) + cells2) << 2);
        n6 = ((((n5 << 3) + n5) << 1) + n5) << 2;
        n7 = n6 + 0x1d56de8;
        Member(BuildMapCell, flags, uint32_t(n7)) |= 1024;
        self->roomLinks[0].cellX = cells;
        self->roomLinks[0].cellZ = cells2;
        self->roomLinks[0].word14 = 0;
        n8 = 0;
        n9 = cells2 - 1;
        n10 = cells + (((n9 << 2) + n9) << 2);
        if ((Member(BuildMapCell, flags, uint32_t((((((n10 << 3) + n10) << 1) + n10) << 2) + 0x1d56de8)) & 2) == 2)
            n8 = 1;
        n11 = cells2 + 1;
        n12 = cells + (((n11 << 2) + n11) << 2);
        if ((Member(BuildMapCell, flags, uint32_t((((((n12 << 3) + n12) << 1) + n12) << 2) + 0x1d56de8)) & 2) == 2)
            n8 = 8;
        if ((Member(BuildMapCell, flags, uint32_t(n6 + 0x1d56e34)) & 2) == 2)
            n8 = 2;
        if ((Member(BuildMapCell, flags, uint32_t(n6 + 0x1d56d9c)) & 2) == 2)
            n8 = 4;
        if (n8 != 4)
        {
            if (n8 != 8)
            {
                if (n8 != 2)
                {
                    if (n8 != 1)
                    {
                        at_104698(0x29bed8);
                        return;
                    }
                    n13 = 36;
                    Element(ScanRoomInfoWork, cells, uint32_t(((cells + ((cells2 - 1) << 4)) << 2) + 0x1d569a0)) = 0;
                    Element(ScanRoomInfoWork, cells, uint32_t(((cells + ((cells2 + 1) << 4)) << 2) + 0x1d569a0)) = 1;
                }
                else
                {
                    n13 = 37;
                    Element(ScanRoomInfoWork, cells, uint32_t(n4 + 0x1d569a4)) = 0;
                    Element(ScanRoomInfoWork, cells, uint32_t(n4 + 0x1d5699c)) = 1;
                }
            }
            else
            {
                n13 = 38;
                Element(ScanRoomInfoWork, cells, uint32_t(((cells + ((cells2 - 1) << 4)) << 2) + 0x1d569a0)) = 0;
                Element(ScanRoomInfoWork, cells, uint32_t(((cells + ((cells2 + 1) << 4)) << 2) + 0x1d569a0)) = 1;
            }
        }
        else
        {
            n13 = 39;
            Element(ScanRoomInfoWork, cells, uint32_t(n4 + 0x1d569a4)) = 0;
            Element(ScanRoomInfoWork, cells, uint32_t(n4 + 0x1d5699c)) = 1;
        }
        n14 = 1;
        while (turn(n14))
        {
            n14 = 0;
            for (i9 = 1; turn(i9 < 15); i9++)
            {
                for (i10 = 1; turn(i10 < 15); i10++)
                {
                    n15 = (i10 + (i9 << 4)) << 2;
                    scanRoomInfoWork2 = Pointer<ScanRoomInfoWork>(n15 + 0x1d569a0);
                    cells3 = scanRoomInfoWork2->cells[0];
                    if (cells3 != -1 && cells3 != 9)
                    {
                        n16 = i10 + (((i9 << 2) + i9) << 2);
                        n17 = ((((n16 << 3) + n16) << 1) + n16) << 2;
                        n18 = Member(BuildMapCell, flags, uint32_t(n17 + 0x1d56de8)) & 7;
                        if (n18 != 5)
                        {
                            if (n18 != 1)
                            {
                                if (n18 == 2)
                                    n19 = 134;
                            }
                            else
                                n19 = 5;
                        }
                        else
                            n19 = 3;
                        n20 = i9 - 1;
                        n21 = i10 + (((n20 << 2) + n20) << 2);
                        n22 = ((((n21 << 3) + n21) << 1) + n21) << 2;
                        if (Pointer<BuildMapCell>(n22 + 0x1d56da0)->kind != 0xffffffff)
                        {
                            scanRoomInfoWork3 = Pointer<ScanRoomInfoWork>(((i10 + (n20 << 4)) << 2) + 0x1d569a0);
                            if (scanRoomInfoWork3->cells[0] == 0xffffffff && n19 & Member(BuildMapCell, flags, uint32_t(n22 + 0x1d56de8)))
                            {
                                n23 = 0;
                                for (i11 = 0; turn(i11 < 16); i11++)
                                {
                                    n24 = i11 << 2;
                                    if (Element(BuildMapCell, rooms, uint32_t(n24 + (n17 + 0x1d56da8))) == 1 && Element(BuildMapCell, rooms, uint32_t(n24 + (n22 + 0x1d56da8))) == 1)
                                        n23 = 1;
                                }
                                if (n23)
                                {
                                    scanRoomInfoWork3->cells[0] = cells3;
                                    n14 = 1;
                                }
                            }
                        }
                        n25 = i9 + 1;
                        n26 = i10 + (((n25 << 2) + n25) << 2);
                        n27 = ((((n26 << 3) + n26) << 1) + n26) << 2;
                        if (Pointer<BuildMapCell>(n27 + 0x1d56da0)->kind != 0xffffffff)
                        {
                            scanRoomInfoWork4 = Pointer<ScanRoomInfoWork>(((i10 + (n25 << 4)) << 2) + 0x1d569a0);
                            if (scanRoomInfoWork4->cells[0] == 0xffffffff && n19 & Member(BuildMapCell, flags, uint32_t(n27 + 0x1d56de8)))
                            {
                                n28 = 0;
                                for (i12 = 0; turn(i12 < 16); i12++)
                                {
                                    n29 = i12 << 2;
                                    if (Element(BuildMapCell, rooms, uint32_t(n29 + (n17 + 0x1d56da8))) == 1 && Element(BuildMapCell, rooms, uint32_t(n29 + (n27 + 0x1d56da8))) == 1)
                                        n28 = 1;
                                }
                                if (n28)
                                {
                                    scanRoomInfoWork4->cells[0] = scanRoomInfoWork2->cells[0];
                                    n14 = 1;
                                }
                            }
                        }
                        if (Pointer<BuildMapCell>(n17 + 0x1d56d54)->kind != 0xffffffff)
                        {
                            n30 = n15 + 0x1d5699c;
                            if (*Pointer<uint32_t>(n30) == 0xffffffff && n19 & Member(BuildMapCell, flags, uint32_t(n17 + 0x1d56d9c)))
                            {
                                n31 = 0;
                                for (i13 = 0; turn(i13 < 16); i13++)
                                {
                                    n32 = i13 << 2;
                                    if (Element(BuildMapCell, rooms, uint32_t(n32 + (n17 + 0x1d56da8))) == 1 && *Pointer<uint32_t>(n32 + (n17 + 0x1d56d5c)) == 1)
                                        n31 = 1;
                                }
                                if (n31)
                                {
                                    *Pointer<uint32_t>(n30) = scanRoomInfoWork2->cells[0];
                                    n14 = 1;
                                }
                            }
                        }
                        if (Pointer<BuildMapCell>(n17 + 0x1d56dec)->kind != 0xffffffff)
                        {
                            scanRoomInfoWork5 = Pointer<ScanRoomInfoWork>(n15 + 0x1d569a4);
                            if (scanRoomInfoWork5->cells[0] == 0xffffffff && n19 & Member(BuildMapCell, flags, uint32_t(n17 + 0x1d56e34)))
                            {
                                n33 = 0;
                                for (i14 = 0; turn(i14 < 16); i14++)
                                {
                                    n34 = i14 << 2;
                                    if (Element(BuildMapCell, rooms, uint32_t(n34 + (n17 + 0x1d56da8))) == 1 && *Pointer<uint32_t>(n34 + (n17 + 0x1d56df4)) == 1)
                                        n33 = 1;
                                }
                                if (n33)
                                {
                                    scanRoomInfoWork5->cells[0] = scanRoomInfoWork2->cells[0];
                                    n14 = 1;
                                }
                            }
                        }
                    }
                }
            }
        }
        cells4 = Element(ScanRoomInfoWork, cells, uint32_t(((n + ((n2 + 1) << 4)) << 2) + 0x1d569a0));
        i15 = 0;
        n35 = 1;
        for (i16 = 0; turn(i16 < int(self->roomCount)); i16++)
        {
            n36 = (i16 << 4) + self.address;
            if (cells4 == Element(ScanRoomInfoWork, cells, uint32_t(((Pointer<DngRoom>(n36 + 46416)->x + ((Member(DngRoom, y, uint32_t(n36 + 46420)) + 1) << 4)) << 2) + 0x1d569a4)))
            {
                Pointer<GetRoomLinkInfoFrame>(frame + 0)->rooms[i15] = i16;
                i15++;
            }
        }
        if (!i15)
        {
            at_104698(0x29bef0);
            n35 = 0;
        }
        for (;;)
        {
            if (!n35)
                return;
            loopTurned();
            fptosi2 = fptosi(Float(i15) * Float(at_1046f8()) / 2.1474836e+09f);
            if (fptosi2 < 0 || i15 < fptosi2)
                fptosi2 = 0;
            n37 = (Pointer<GetRoomLinkInfoFrame>(frame + 0)->rooms[fptosi2] << 4) + self.address;
            SearchiDoPutArea(self.address + 40016, Pointer<DngRoom>(n37 + 46416)->x, Member(DngRoom, y, uint32_t(n37 + 46420)), Member(DngRoom, width, uint32_t(n37 + 46424)), Member(DngRoom, height, uint32_t(n37 + 46428)), frame + 0x200);
            n38 = 1;
            if (!CDungeonMap_CheckTreasureBox(self, frame + 0x200, 20.0f))
                n38 = 0;
            if (!CDungeonMap_CheckAtra(self, frame + 0x200, 20.0f))
                n38 = 0;
            if (CDungeonMap_CheckTrapCircle(self, frame + 0x200, 20.0f))
                n38 = 0;
            if (n38)
            {
                if (CDungeonMap_SetTreasureBox(self, frame + 0x200, world().dunNumber + 216, 1, 0) == -1)
                    return;
                self->roomLinks[0].boxCellX = ((80.0f + asFloat(Pointer<FVector>(frame + 0x200)->x)) / 160.0f).bits;
                self->roomLinks[0].boxCellZ = ((80.0f + asFloat(Member(FVector, z, frame + 0x208))) / 160.0f).bits;
                n39 = (((i << 1) + i) << 3) + self.address;
                dngRoomLink = Pointer<DngRoomLink>(n39 + 48524);
                n40 = n39 + 48528;
                cellZ = Member(DngRoomLink, cellZ, uint32_t(n40));
                self->cells[dngRoomLink->cellX + (((cellZ << 2) + cellZ) << 2)].part = n13;
                cellZ2 = Member(DngRoomLink, cellZ, uint32_t(n40));
                self->cells[dngRoomLink->cellX + (((cellZ2 << 2) + cellZ2) << 2)].word04 = 0;
                self->roomLinks[0].boxSet = 1;
                i++;
                n35 = 0;
            }
        }
    }

    // void CDungeonMap::BuildCharaSpecialParts(): the characters' special parts placed on the floor.
    DC_FUNCTION(0x1ca480, "BuildCharaSpecialParts__11CDungeonMapFv", void, CDungeonMap_BuildCharaSpecialParts, (Pointer<DngMap> self))
    {
        Frame<0x250> frame;
        World &w = world();
        if (int(w.dunNumber) >= 6)
            return;
        int limitZone = Pointer<CDngStatusData>(w.dunStatus)->limitZone;
        if (limitZone >= 0 && limitZone < 6)
        {
            if (limitZone != 1)
            {
                CDungeonMap_SetCharaDoor(self, limitZone);
                return;
            }
            fptosi(100.0f * Float(at_1046f8()) / 2.1474836e+09f) >= 50;
            CDungeonMap_SetCharaDoor(self, 0);
            return;
        }
        int fptosi2 = fptosi(100.0f * Float(at_1046f8()) / 2.1474836e+09f);
        if (!w.dunNumber && int8_t(Pointer<CDngStatusData>(w.dunStatus)->floor) < 8)
            fptosi2 = 0;
        if (int8_t(Pointer<CDngStatusData>(w.dunStatus)->partySize) >= 2 && fptosi2 >= 51)
        {
            int creatPartsList = CDungeonMap_CreatPartsList(self, frame + 0x50, 64, 0, -1);
            if (creatPartsList > 0)
            {
                Pointer<BuildCharaSpecialPartsFrame> buildCharaSpecialPartsFrame((fptosi(Float(creatPartsList) * Float(at_1046f8()) / 2.1474836e+09f) << 3) + (frame + 0));
                int cells = buildCharaSpecialPartsFrame->cells[1];
                self->cells[buildCharaSpecialPartsFrame->cells[0] + (((cells << 2) + cells) << 2)].part = 59;
            }
        }
        int fptosi3 = fptosi(100.0f * Float(at_1046f8()) / 2.1474836e+09f);
        Pointer<CDngStatusData> dunStatus(w.dunStatus);
        int floor2 = int8_t(dunStatus->floor);
        int dunNumber = w.dunNumber;
        if (dunNumber == 5)
        {
            if (int8_t(dunStatus->partySize) >= 3 && fptosi3 < 10)
            {
                int creatPartsList2 = CDungeonMap_CreatPartsList(self, frame + 0x50, 64, 9, 12);
                if (creatPartsList2 > 0)
                {
                    Pointer<BuildCharaSpecialPartsFrame> buildCharaSpecialPartsFrame2((fptosi(Float(creatPartsList2) * Float(at_1046f8()) / 2.1474836e+09f) << 3) + (frame + 0));
                    int cells2 = buildCharaSpecialPartsFrame2->cells[1];
                    Pointer<DngCell> dngCell(((buildCharaSpecialPartsFrame2->cells[0] + (((cells2 << 2) + cells2) << 2)) << 4) + self.address + 40016);
                    dngCell->part += 51;
                    return;
                }
            }
            if (int8_t(Pointer<CDngStatusData>(w.dunStatus)->partySize) >= 4 && fptosi3 < 20)
            {
                int creatPartsList3 = CDungeonMap_CreatPartsList(self, frame + 0x50, 64, 9, 12);
                if (creatPartsList3 > 0)
                {
                    Pointer<BuildCharaSpecialPartsFrame> buildCharaSpecialPartsFrame3((fptosi(Float(creatPartsList3) * Float(at_1046f8()) / 2.1474836e+09f) << 3) + (frame + 0));
                    int cells3 = buildCharaSpecialPartsFrame3->cells[1];
                    Pointer<DngCell> dngCell2(((buildCharaSpecialPartsFrame3->cells[0] + (((cells3 << 2) + cells3) << 2)) << 4) + self.address + 40016);
                    dngCell2->part += 55;
                    return;
                }
            }
            if (int8_t(Pointer<CDngStatusData>(w.dunStatus)->partySize) >= 5 && fptosi3 < 30)
            {
                int creatPartsList4 = CDungeonMap_CreatPartsList(self, frame + 0x50, 64, 0, -1);
                if (creatPartsList4 > 0)
                {
                    Pointer<BuildCharaSpecialPartsFrame> buildCharaSpecialPartsFrame4((fptosi(Float(creatPartsList4) * Float(at_1046f8()) / 2.1474836e+09f) << 3) + (frame + 0));
                    int cells4 = buildCharaSpecialPartsFrame4->cells[1];
                    self->cells[buildCharaSpecialPartsFrame4->cells[0] + (((cells4 << 2) + cells4) << 2)].part = 68;
                    return;
                }
            }
            if (int8_t(Pointer<CDngStatusData>(w.dunStatus)->partySize) < 6)
                return;
            if (fptosi3 < 41)
                return;
            int creatPartsList5 = CDungeonMap_CreatPartsList(self, frame + 0x50, 64, 0, -1);
            if (creatPartsList5 <= 0)
                return;
            Pointer<BuildCharaSpecialPartsFrame> buildCharaSpecialPartsFrame5((fptosi(Float(creatPartsList5) * Float(at_1046f8()) / 2.1474836e+09f) << 3) + (frame + 0));
            int cells5 = buildCharaSpecialPartsFrame5->cells[1];
            self->cells[buildCharaSpecialPartsFrame5->cells[0] + (((cells5 << 2) + cells5) << 2)].part = 69;
            return;
        }
        if (dunNumber == 4)
        {
            if (int8_t(dunStatus->partySize) >= 3 && fptosi3 < 10)
            {
                int creatPartsList6 = CDungeonMap_CreatPartsList(self, frame + 0x50, 64, 9, 12);
                if (creatPartsList6 > 0)
                {
                    Pointer<BuildCharaSpecialPartsFrame> buildCharaSpecialPartsFrame6((fptosi(Float(creatPartsList6) * Float(at_1046f8()) / 2.1474836e+09f) << 3) + (frame + 0));
                    int cells6 = buildCharaSpecialPartsFrame6->cells[1];
                    Pointer<DngCell> dngCell3(((buildCharaSpecialPartsFrame6->cells[0] + (((cells6 << 2) + cells6) << 2)) << 4) + self.address + 40016);
                    dngCell3->part += 51;
                    return;
                }
            }
            if (int8_t(Pointer<CDngStatusData>(w.dunStatus)->partySize) >= 4 && fptosi3 < 20)
            {
                int creatPartsList7 = CDungeonMap_CreatPartsList(self, frame + 0x50, 64, 9, 12);
                if (creatPartsList7 > 0)
                {
                    Pointer<BuildCharaSpecialPartsFrame> buildCharaSpecialPartsFrame7((fptosi(Float(creatPartsList7) * Float(at_1046f8()) / 2.1474836e+09f) << 3) + (frame + 0));
                    int cells7 = buildCharaSpecialPartsFrame7->cells[1];
                    Pointer<DngCell> dngCell4(((buildCharaSpecialPartsFrame7->cells[0] + (((cells7 << 2) + cells7) << 2)) << 4) + self.address + 40016);
                    dngCell4->part += 55;
                    return;
                }
            }
            if (int8_t(Pointer<CDngStatusData>(w.dunStatus)->partySize) >= 5 && fptosi3 < 30)
            {
                int creatPartsList8 = CDungeonMap_CreatPartsList(self, frame + 0x50, 64, 0, -1);
                if (creatPartsList8 > 0)
                {
                    Pointer<BuildCharaSpecialPartsFrame> buildCharaSpecialPartsFrame8((fptosi(Float(creatPartsList8) * Float(at_1046f8()) / 2.1474836e+09f) << 3) + (frame + 0));
                    int cells8 = buildCharaSpecialPartsFrame8->cells[1];
                    self->cells[buildCharaSpecialPartsFrame8->cells[0] + (((cells8 << 2) + cells8) << 2)].part = 68;
                    return;
                }
            }
            if (int8_t(Pointer<CDngStatusData>(w.dunStatus)->partySize) < 6)
                return;
            if (fptosi3 < 41)
                return;
            if (floor2 < 8)
                return;
            int creatPartsList9 = CDungeonMap_CreatPartsList(self, frame + 0x50, 64, 0, -1);
            if (creatPartsList9 <= 0)
                return;
            Pointer<BuildCharaSpecialPartsFrame> buildCharaSpecialPartsFrame9((fptosi(Float(creatPartsList9) * Float(at_1046f8()) / 2.1474836e+09f) << 3) + (frame + 0));
            int cells9 = buildCharaSpecialPartsFrame9->cells[1];
            self->cells[buildCharaSpecialPartsFrame9->cells[0] + (((cells9 << 2) + cells9) << 2)].part = 69;
            return;
        }
        if (dunNumber == 3)
        {
            if (int8_t(dunStatus->partySize) >= 3 && fptosi3 < 20)
            {
                int creatPartsList10 = CDungeonMap_CreatPartsList(self, frame + 0x50, 64, 9, 12);
                if (creatPartsList10 > 0)
                {
                    Pointer<BuildCharaSpecialPartsFrame> buildCharaSpecialPartsFrame10((fptosi(Float(creatPartsList10) * Float(at_1046f8()) / 2.1474836e+09f) << 3) + (frame + 0));
                    int cells10 = buildCharaSpecialPartsFrame10->cells[1];
                    Pointer<DngCell> dngCell5(((buildCharaSpecialPartsFrame10->cells[0] + (((cells10 << 2) + cells10) << 2)) << 4) + self.address + 40016);
                    dngCell5->part += 51;
                    return;
                }
            }
            if (int8_t(Pointer<CDngStatusData>(w.dunStatus)->partySize) >= 4 && fptosi3 < 40)
            {
                int creatPartsList11 = CDungeonMap_CreatPartsList(self, frame + 0x50, 64, 9, 12);
                if (creatPartsList11 > 0)
                {
                    Pointer<BuildCharaSpecialPartsFrame> buildCharaSpecialPartsFrame11((fptosi(Float(creatPartsList11) * Float(at_1046f8()) / 2.1474836e+09f) << 3) + (frame + 0));
                    int cells11 = buildCharaSpecialPartsFrame11->cells[1];
                    Pointer<DngCell> dngCell6(((buildCharaSpecialPartsFrame11->cells[0] + (((cells11 << 2) + cells11) << 2)) << 4) + self.address + 40016);
                    dngCell6->part += 55;
                    return;
                }
            }
            if (int8_t(Pointer<CDngStatusData>(w.dunStatus)->partySize) < 5)
                return;
            if (fptosi3 < 40)
                return;
            if (floor2 < 9)
                return;
            int creatPartsList12 = CDungeonMap_CreatPartsList(self, frame + 0x50, 64, 0, -1);
            if (creatPartsList12 <= 0)
                return;
            Pointer<BuildCharaSpecialPartsFrame> buildCharaSpecialPartsFrame12((fptosi(Float(creatPartsList12) * Float(at_1046f8()) / 2.1474836e+09f) << 3) + (frame + 0));
            int cells12 = buildCharaSpecialPartsFrame12->cells[1];
            self->cells[buildCharaSpecialPartsFrame12->cells[0] + (((cells12 << 2) + cells12) << 2)].part = 68;
            return;
        }
        if (dunNumber != 2)
        {
            if (dunNumber != 1)
                return;
            if (int8_t(dunStatus->partySize) < 3)
                return;
            if (fptosi3 < 11)
                return;
            if (floor2 < 9)
                return;
            int creatPartsList13 = CDungeonMap_CreatPartsList(self, frame + 0x50, 64, 9, 12);
            if (creatPartsList13 <= 0)
                return;
            Pointer<BuildCharaSpecialPartsFrame> buildCharaSpecialPartsFrame13((fptosi(Float(creatPartsList13) * Float(at_1046f8()) / 2.1474836e+09f) << 3) + (frame + 0));
            int cells13 = buildCharaSpecialPartsFrame13->cells[1];
            Pointer<DngCell> dngCell7(((buildCharaSpecialPartsFrame13->cells[0] + (((cells13 << 2) + cells13) << 2)) << 4) + self.address + 40016);
            dngCell7->part += 51;
            return;
        }
        if (int8_t(dunStatus->partySize) >= 3 && fptosi3 < 40)
        {
            int creatPartsList14 = CDungeonMap_CreatPartsList(self, frame + 0x50, 64, 9, 12);
            if (creatPartsList14 > 0)
            {
                Pointer<BuildCharaSpecialPartsFrame> buildCharaSpecialPartsFrame14((fptosi(Float(creatPartsList14) * Float(at_1046f8()) / 2.1474836e+09f) << 3) + (frame + 0));
                int cells14 = buildCharaSpecialPartsFrame14->cells[1];
                Pointer<DngCell> dngCell8(((buildCharaSpecialPartsFrame14->cells[0] + (((cells14 << 2) + cells14) << 2)) << 4) + self.address + 40016);
                dngCell8->part += 51;
                return;
            }
        }
        if (int8_t(Pointer<CDngStatusData>(w.dunStatus)->partySize) < 4)
            return;
        if (fptosi3 < 40)
            return;
        if (floor2 < 9)
            return;
        int creatPartsList15 = CDungeonMap_CreatPartsList(self, frame + 0x50, 64, 9, 12);
        if (creatPartsList15 <= 0)
            return;
        Pointer<BuildCharaSpecialPartsFrame> buildCharaSpecialPartsFrame15((fptosi(Float(creatPartsList15) * Float(at_1046f8()) / 2.1474836e+09f) << 3) + (frame + 0));
        int cells15 = buildCharaSpecialPartsFrame15->cells[1];
        Pointer<DngCell> dngCell9(((buildCharaSpecialPartsFrame15->cells[0] + (((cells15 << 2) + cells15) << 2)) << 4) + self.address + 40016);
        dngCell9->part += 55;
    }

    // int SearchiDoPutArea(MAPPARTS *, int, int, int, int, float *): a free area to put something in.
    DC_FUNCTION(0x1c03c0, "SearchiDoPutArea__FP8MAPPARTSiiiiPf", int, SearchiDoPutArea, (int a0, int a1, int a2, int a3, int a4, Pointer<FVector> a5))
    {
        Frame<0x2620> frame;
        Member(SearchiDoPutAreaFrame, cells, frame + 0x12c) = a0;
        Member(SearchiDoPutAreaFrame, column, frame + 0x128) = a1;
        Member(SearchiDoPutAreaFrame, row, frame + 0x124) = a2;
        Member(SearchiDoPutAreaFrame, columns, frame + 0x120) = a3;
        Member(SearchiDoPutAreaFrame, rows, frame + 0x11c) = a4;
        int i = 0;
        Member(SearchiDoPutAreaFrame, putTable, frame + 0xb0) = Element(DunPrizeTables, putAreas, uint32_t((world().dunNumber << 2) + 0x279d50));
        Pointer<DngCell> dngCell;
        int i2;
        int n;
        int n2;
        int part;
        int i3;
        int i4;
        Float f;
        Pointer<PutAreaRecord> putAreaRecord;
        int n3;
        int n4;
        int i5;
        Float sinf2;
        Float cornerZ;
        Float cosf2;
        Float cornerX;
        int n5;
        Float f2;
        Float cosf3;
        Pointer<SearchiDoPutAreaFrame> searchiDoPutAreaFrame;
        int n6;
        Float f3;
        for (int row = Member(SearchiDoPutAreaFrame, row, frame + 0x124); turn(row < int(Member(SearchiDoPutAreaFrame, row, frame + 0x124) + Member(SearchiDoPutAreaFrame, rows, frame + 0x11c))); row++)
        {
            for (int column = Member(SearchiDoPutAreaFrame, column, frame + 0x128); turn(column < int(Member(SearchiDoPutAreaFrame, column, frame + 0x128) + Member(SearchiDoPutAreaFrame, columns, frame + 0x120))); column++)
            {
                dngCell = Pointer<DngCell>(Member(SearchiDoPutAreaFrame, cells, frame + 0x12c) + (((row << 2) + row) << 6) + (column << 4));
                Member(SearchiDoPutAreaFrame, cellPart, frame + 0xc0) = dngCell->part;
                Member(SearchiDoPutAreaFrame, cellDirection, frame + 0xd0) = dngCell->word04;
                i2 = 0;
                for (;;)
                {
                    n = (i2 << 2) + i2;
                    n2 = (n + (n << 2)) << 2;
                    part = Pointer<PutAreaRecord>(Member(SearchiDoPutAreaFrame, putTable, frame + 0xb0) + n2)->part;
                    if (part == -1 || i >= 196)
                        break;
                    loopTurned();
                    if (Member(SearchiDoPutAreaFrame, cellPart, frame + 0xc0) == part)
                    {
                        for (i3 = 0; turn(i3 < Pointer<PutAreaRecord>(n2 + Member(SearchiDoPutAreaFrame, putTable, frame + 0xb0))->boxCount); i3++)
                        {
                            i4 = Pointer<PutAreaRecord>(n2 + Member(SearchiDoPutAreaFrame, putTable, frame + 0xb0))->direction + Member(SearchiDoPutAreaFrame, cellDirection, frame + 0xd0);
                            if (i4 >= 4)
                                i4 -= 4;
                            f = asFloat(*Pointer<uint32_t>(0x2a18a0)) * (90.0f * Float(4 - i4)) / 180.0f;
                            putAreaRecord = Pointer<PutAreaRecord>((((i3 << 1) + i3) << 3) + (n2 + Member(SearchiDoPutAreaFrame, putTable, frame + 0xb0)));
                            Member(SearchiDoPutAreaFrame, cornerX[0], frame + 0x25f0) = (10.0f * asFloat(putAreaRecord->boxes[0].x0)).bits;
                            Member(SearchiDoPutAreaFrame, cornerY[0], frame + 0x2600) = (10.0f * asFloat(putAreaRecord->boxes[0].y0)).bits;
                            Member(SearchiDoPutAreaFrame, cornerZ[0], frame + 0x2610) = (10.0f * asFloat(putAreaRecord->boxes[0].z0)).bits;
                            n3 = frame + 0x25fc;
                            Member(SearchiDoPutAreaFrame, cornerX[3], uint32_t(n3)) = (10.0f * asFloat(putAreaRecord->boxes[0].x1)).bits;
                            Member(SearchiDoPutAreaFrame, cornerY[3], frame + 0x260c) = (10.0f * asFloat(putAreaRecord->boxes[0].y1)).bits;
                            n4 = frame + 0x261c;
                            Member(SearchiDoPutAreaFrame, cornerZ[3], uint32_t(n4)) = (10.0f * asFloat(putAreaRecord->boxes[0].z1)).bits;
                            Member(SearchiDoPutAreaFrame, cornerX[1], frame + 0x25f4) = Member(SearchiDoPutAreaFrame, cornerX[3], uint32_t(n3));
                            Member(SearchiDoPutAreaFrame, cornerY[1], frame + 0x2604) = Member(SearchiDoPutAreaFrame, cornerY[0], frame + 0x2600);
                            Member(SearchiDoPutAreaFrame, cornerZ[1], frame + 0x2614) = Member(SearchiDoPutAreaFrame, cornerZ[0], frame + 0x2610);
                            Member(SearchiDoPutAreaFrame, cornerX[2], frame + 0x25f8) = Member(SearchiDoPutAreaFrame, cornerX[0], frame + 0x25f0);
                            Member(SearchiDoPutAreaFrame, cornerY[2], frame + 0x2608) = Member(SearchiDoPutAreaFrame, cornerY[0], frame + 0x2600);
                            Member(SearchiDoPutAreaFrame, cornerZ[2], frame + 0x2618) = Member(SearchiDoPutAreaFrame, cornerZ[3], uint32_t(n4));
                            for (i5 = 0; turn(i5 < 4); i5++)
                            {
                                if (i < 196)
                                {
                                    Member(SearchiDoPutAreaFrame, cornerOffset, frame + 0xe0) = i5 << 2;
                                    sinf2 = sinf(f);
                                    cornerZ = asFloat(Pointer<SearchiDoPutAreaFrame>(Member(SearchiDoPutAreaFrame, cornerOffset, frame + 0xe0) + (frame + 0))->cornerZ[0]);
                                    cosf2 = cosf(f);
                                    cornerX = asFloat(Pointer<SearchiDoPutAreaFrame>(Member(SearchiDoPutAreaFrame, cornerOffset, frame + 0xe0) + (frame + 0))->cornerX[0]);
                                    Member(SearchiDoPutAreaFrame, pointOffset, frame + 0x100) = ((i << 1) + i) << 4;
                                    Member(SearchiDoPutAreaFrame, pointCorner, frame + 0xf0) = ((i5 << 1) + i5) << 2;
                                    n5 = Member(SearchiDoPutAreaFrame, pointCorner, frame + 0xf0) + (Member(SearchiDoPutAreaFrame, pointOffset, frame + 0x100) + (frame + 0)) + 304;
                                    Element(SearchiDoPutAreaFrame, points, uint32_t(n5)) = (-cornerZ * sinf2 - cornerX * cosf2).bits;
                                    f2 = -cornerX * sinf(f);
                                    cosf3 = cosf(f);
                                    searchiDoPutAreaFrame = Pointer<SearchiDoPutAreaFrame>(Member(SearchiDoPutAreaFrame, pointCorner, frame + 0xf0) + (Member(SearchiDoPutAreaFrame, pointOffset, frame + 0x100) + (frame + 0)));
                                    n6 = searchiDoPutAreaFrame.address + 312;
                                    Element(SearchiDoPutAreaFrame, points, uint32_t(n6)) = (f2 + cornerZ * cosf3).bits;
                                    f3 = asFloat(Element(SearchiDoPutAreaFrame, points, uint32_t(n5))) * -1.0f;
                                    Element(SearchiDoPutAreaFrame, points, uint32_t(n5)) = f3.bits;
                                    Element(SearchiDoPutAreaFrame, points, uint32_t(n5)) = (f3 + 160.0f * Float(column)).bits;
                                    Element(SearchiDoPutAreaFrame, points, uint32_t(n6)) = (asFloat(Element(SearchiDoPutAreaFrame, points, uint32_t(n6))) + 160.0f * Float(row)).bits;
                                    searchiDoPutAreaFrame->points[1] = Pointer<SearchiDoPutAreaFrame>(Member(SearchiDoPutAreaFrame, cornerOffset, frame + 0xe0) + (frame + 0))->cornerY[0];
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
        int fptosi2 = fptosi(Float(i) * Float(at_1046f8()) / 2.1474836e+09f);
        int n7 = ((fptosi2 << 1) + fptosi2) << 4;
        int n8 = n7 + (frame + 0);
        int n9 = n8 + 304;
        Float points = asFloat(Element(SearchiDoPutAreaFrame, points, uint32_t(n9)));
        Float f4 = points;
        int n10 = n8 + 312;
        Float points2 = asFloat(Element(SearchiDoPutAreaFrame, points, uint32_t(n10)));
        Float f5 = points2;
        for (int i6 = 1; turn(i6 < 4); i6++)
        {
            int n11 = ((i6 << 1) + i6) << 2;
            Float points3 = asFloat(Element(SearchiDoPutAreaFrame, points, uint32_t(n9 + n11)));
            if (f4 > points3)
                f4 = points3;
            if (points < points3)
                points = points3;
            Float points4 = asFloat(Element(SearchiDoPutAreaFrame, points, uint32_t(n10 + n11)));
            if (f5 > points4)
                f5 = points4;
            if (points2 < points4)
                points2 = points4;
        }
        a5->x = (f4 + (points - f4) * Float(at_1046f8()) / 2.1474836e+09f).bits;
        a5->y = Pointer<SearchiDoPutAreaFrame>(n7 + (frame + 0))->points[1];
        a5->z = (f5 + (points2 - f5) * Float(at_1046f8()) / 2.1474836e+09f).bits;
        a5->w = Float(1.0f).bits;
        return i;
    }

    // int CDungeonEventMan::CheckCollisionDataHit(int): whether an event's collision is hit (dunCollision).
    DC_FUNCTION(0x1ccba0, "CheckCollisionDataHit__16CDungeonEventManFi", int, CDungeonEventMan_CheckCollisionDataHit, (int self, int a1))
    {
        Frame<0xa0> frame;
        int n = a1 << 6;
        int n2 = n + self;
        Pointer<CDungeonEventData> dungeonEventData(n2 + 4096);
        Pointer<CDungeonEvent> event(Pointer<CDungeonEventData>(n2 + 4096)->event);
        int hitKind = event->hitKind;
        int element = event->element;
        if (hitKind != -1)
        {
            for (int i = 0; turn(i < 96); i++)
            {
                int dunCollision = world().dunCollision;
                int n3 = i << 2;
                if (Pointer<CCollisionData>(n3 + dunCollision)->used[0])
                {
                    int n4 = (n3 + i) << 5;
                    Pointer<CollisionEntry> collisionEntry(n4 + dunCollision);
                    if (hitKind == collisionEntry->tagKind && (element == -1 || element == collisionEntry->tagId))
                    {
                        sceVu0CopyVector(frame + 0x90, dunCollision + n4);
                        int n5 = self + n;
                        if (DistVector2(frame + 0x90, n5 + 4112) <= asFloat(Pointer<CDungeonEvent>(dungeonEventData->event)->radius))
                            return n5 + 4096;
                    }
                }
            }
        }
        return 0;
    }

    // void CDungeonMap::DrawMiniMap(float *, float): the floor's mini map drawn (by the HUD's hook).
    DC_FUNCTION(0x1c3180, "DrawMiniMap__11CDungeonMapFPff", void, CDungeonMap_DrawMiniMap, (Pointer<DngMap> self, Pointer<FVector> a1, Float a2))
    {
        Frame<0x190> frame;
        World &w = world();
        int minimapMode = Pointer<CDngStatusData>(w.dunStatus)->minimapMode;
        if (minimapMode == 3)
            return;
        int n = frame + 0x184;
        int n2 = *Pointer<uint8_t>(0x2a1fc2);
        *Pointer<uint16_t>(n) = *Pointer<uint16_t>(0x2a1fc0);
        Member(DrawMiniMapFrame, modeTable0[2], uint32_t(n + 2)) = n2;
        int n3 = frame + 0x188;
        int n4 = *Pointer<uint8_t>(0x2a1fc6);
        *Pointer<uint16_t>(n3) = *Pointer<uint16_t>(0x2a1fc4);
        Member(DrawMiniMapFrame, modeTable1[2], uint32_t(n3 + 2)) = n4;
        int n5 = frame + 0x18c;
        int n6 = *Pointer<uint8_t>(0x2a1fca);
        *Pointer<uint16_t>(n5) = *Pointer<uint16_t>(0x2a1fc8);
        Member(DrawMiniMapFrame, modeTable2[2], uint32_t(n5 + 2)) = n6;
        Pointer<DrawMiniMapFrame> drawMiniMapFrame(minimapMode + (frame + 0));
        Member(DrawMiniMapFrame, cellValue, frame + 0xb0) = drawMiniMapFrame->modeTable0[0];
        int modeTable1 = drawMiniMapFrame->modeTable1[0];
        int modeTable2 = drawMiniMapFrame->modeTable2[0];
        Member(DrawMiniMapFrame, savedMapReady, frame + 0xc0) = w.dunMapReady;
        Member(DrawMiniMapFrame, savedMasuisyou, frame + 0xd0) = w.equipMasuisyou;
        if (w.debugStatus.setting0C)
        {
            w.dunMapReady = 1;
            w.equipMasuisyou = 1;
        }
        int n7 = 0;
        if (!w.dunMapReady)
            n7 = 1;
        int texture2 = CTextureManager_GetTexture2(0x1c75870, 0x29be28, -1);
        int texture22 = CTextureManager_GetTexture2(0x1c75870, 0x29be38, -1);
        int n8;
        int cellMarks;
        int cellValue;
        int n9;
        int part;
        int n10;
        int i3;
        for (int i = 0; turn(i < 20); i++)
        {
            for (int i2 = 0; turn(i2 < 20); i2++)
            {
                n8 = i2 + (((i << 2) + i) << 2);
                cellMarks = self->cellMarks[n8];
                if (!n7 && !cellMarks)
                {
                    cellMarks = 1;
                    cellValue = Member(DrawMiniMapFrame, cellValue, frame + 0xb0);
                }
                else
                    cellValue = modeTable1 & 255;
                n9 = (n8 << 4) + self.address;
                part = Pointer<DngCell>(n9 + 40016)->part;
                if (part != -1 && cellMarks == 1)
                {
                    n10 = Member(DngCell, word04, uint32_t(n9 + 40020)) + int16_t(Pointer<CDungeonParts>((((((part << 3) - part) << 2) + part) << 4) + self.address + 1168)->half000);
                    i3 = n10 & 7;
                    if (n10 < 0 && i3)
                        i3 -= 8;
                    Pointer<IntRect>(frame + 0xf0)->x = i3 << 4;
                    Member(IntRect, y, frame + 0xf4) = (n10 >> 3) << 4;
                    Member(IntRect, w, frame + 0xf8) = 16;
                    Member(IntRect, h, frame + 0xfc) = 16;
                    Pointer<IntRect>(frame + 0xe0)->x = (i2 << 4) + 380;
                    Member(IntRect, y, frame + 0xe4) = (i << 4) + 64;
                    Member(IntRect, w, frame + 0xe8) = 16;
                    Member(IntRect, h, frame + 0xec) = 16;
                    set2DSprite6(0, texture2, frame + 0xe0, frame + 0xf0, cellValue, cellValue, cellValue, modeTable2);
                }
            }
        }
        a1->x = (asFloat(a1->x) * asFloat(*Pointer<uint32_t>(0x2a1870))).bits;
        a1->z = (asFloat(a1->z) * asFloat(*Pointer<uint32_t>(0x2a1870))).bits;
        Pointer<IntRect>(frame + 0x110)->x = 88;
        Member(IntRect, y, frame + 0x114) = 96;
        Member(IntRect, w, frame + 0x118) = 12;
        Member(IntRect, h, frame + 0x11c) = 12;
        int fptosi2 = fptosi(8.0f + (64.0f + asFloat(a1->z)));
        Float f = 8.0f + (380.0f + asFloat(a1->x));
        fptosi(f);
        Pointer<IntRect>(frame + 0x100)->x = fptosi(f);
        Member(IntRect, y, frame + 0x104) = fptosi2;
        Member(IntRect, w, frame + 0x108) = 12;
        Member(IntRect, h, frame + 0x10c) = 12;
        set2DSprite5(0, texture22, frame + 0x100, frame + 0x110, 7, 7, a2);
        for (int i4 = 0; turn(i4 < 3); i4++)
        {
            int n11 = i4 << 5;
            int n12 = n11 + self.address;
            if (Member(DngTrapCircle, active, uint32_t(n12 + 0x10ac0)))
            {
                Float posX = asFloat(Pointer<DngTrapCircle>(n12 + 0x10ab0)->posX);
                int fptosi3 = fptosi(asFloat(*Pointer<uint32_t>(0x2a1870)) * posX);
                Float posZ = asFloat(Member(DngTrapCircle, posZ, uint32_t(n11 + self.address + 0x10ab8)));
                int fptosi4 = fptosi(asFloat(*Pointer<uint32_t>(0x2a1870)) * posZ);
                int fptosi5 = fptosi((80.0f + posX) / 160.0f);
                int fptosi6 = fptosi((80.0f + posZ) / 160.0f);
                int n13 = fptosi5 + (((fptosi6 << 2) + fptosi6) << 2);
                int cellMarks2 = self->cellMarks[n13];
                if (w.equipMasuisyou == 1)
                    cellMarks2 = 1;
                if (Pointer<DngCell>((n13 << 4) + self.address + 40016)->part != 0xffffffff && cellMarks2 == 1)
                {
                    Pointer<IntRect>(frame + 0x130)->x = 88;
                    Member(IntRect, y, frame + 0x134) = 112;
                    Member(IntRect, w, frame + 0x138) = 8;
                    Member(IntRect, h, frame + 0x13c) = 8;
                    Pointer<IntRect>(frame + 0x120)->x = fptosi3 + 384;
                    Member(IntRect, y, frame + 0x124) = fptosi4 + 68;
                    Member(IntRect, w, frame + 0x128) = 8;
                    Member(IntRect, h, frame + 0x12c) = 8;
                    set2DSprite3(0, texture22, frame + 0x120, frame + 0x130, modeTable2);
                }
            }
        }
        for (int i5 = 0; turn(i5 < 24); i5++)
        {
            int n14 = i5 << 6;
            int n15 = n14 + self.address;
            if (Pointer<DngTreasureBox>(n15 + 46688)->used && Member(DngTreasureBox, closed, uint32_t(n15 + 46724)))
            {
                Float posX2 = asFloat(Member(DngTreasureBox, posX, uint32_t(n15 + 46704)));
                int fptosi7 = fptosi(asFloat(*Pointer<uint32_t>(0x2a1870)) * posX2);
                Float posZ2 = asFloat(Member(DngTreasureBox, posZ, uint32_t(n14 + self.address + 46712)));
                int fptosi8 = fptosi(asFloat(*Pointer<uint32_t>(0x2a1870)) * posZ2);
                int fptosi9 = fptosi((80.0f + posX2) / 160.0f);
                int fptosi10 = fptosi((80.0f + posZ2) / 160.0f);
                int n16 = fptosi9 + (((fptosi10 << 2) + fptosi10) << 2);
                int cellMarks3 = self->cellMarks[n16];
                if (w.equipMasuisyou == 1)
                    cellMarks3 = 1;
                if (Pointer<DngCell>((n16 << 4) + self.address + 40016)->part != 0xffffffff && cellMarks3 == 1)
                {
                    Pointer<IntRect>(frame + 0x150)->x = 80;
                    Member(IntRect, y, frame + 0x154) = 96;
                    Member(IntRect, w, frame + 0x158) = 8;
                    Member(IntRect, h, frame + 0x15c) = 8;
                    Pointer<IntRect>(frame + 0x140)->x = fptosi7 + 384;
                    Member(IntRect, y, frame + 0x144) = fptosi8 + 68;
                    Member(IntRect, w, frame + 0x148) = 8;
                    Member(IntRect, h, frame + 0x14c) = 8;
                    set2DSprite3(0, texture22, frame + 0x140, frame + 0x150, modeTable2);
                }
            }
        }
        int i6 = 0;
        for (;;)
        {
            if (i6 >= 8)
            {
                w.dunMapReady = Member(DrawMiniMapFrame, savedMapReady, frame + 0xc0);
                w.equipMasuisyou = Member(DrawMiniMapFrame, savedMasuisyou, frame + 0xd0);
                return;
            }
            loopTurned();
            int n17 = i6 << 5;
            int n18 = n17 + self.address;
            if (Member(DngAtlaBall, active, uint32_t(n18 + 48276)))
            {
                Float posX3 = asFloat(Pointer<DngAtlaBall>(n18 + 48256)->posX);
                int fptosi11 = fptosi(asFloat(*Pointer<uint32_t>(0x2a1870)) * posX3);
                Float posZ3 = asFloat(Member(DngAtlaBall, posZ, uint32_t(n17 + self.address + 48264)));
                int fptosi12 = fptosi(asFloat(*Pointer<uint32_t>(0x2a1870)) * posZ3);
                int fptosi13 = fptosi((80.0f + posX3) / 160.0f);
                int fptosi14 = fptosi((80.0f + posZ3) / 160.0f);
                int n19 = fptosi13 + (((fptosi14 << 2) + fptosi14) << 2);
                int cellMarks4 = self->cellMarks[n19];
                if (w.equipMasuisyou == 1)
                    cellMarks4 = 1;
                if (Pointer<DngCell>((n19 << 4) + self.address + 40016)->part != 0xffffffff && cellMarks4 == 1)
                {
                    Pointer<IntRect>(frame + 0x170)->x = 72;
                    Member(IntRect, y, frame + 0x174) = 104;
                    Member(IntRect, w, frame + 0x178) = 8;
                    Member(IntRect, h, frame + 0x17c) = 8;
                    Pointer<IntRect>(frame + 0x160)->x = fptosi11 + 384;
                    Member(IntRect, y, frame + 0x164) = fptosi12 + 68;
                    Member(IntRect, w, frame + 0x168) = 8;
                    Member(IntRect, h, frame + 0x16c) = 8;
                    set2DSprite3(0, texture22, frame + 0x160, frame + 0x170, modeTable2);
                }
            }
            i6++;
        }
    }

    // int CDungeonMap::SetCharaDoor(int): the doors near the character set.
    DC_FUNCTION(0x1cb230, "SetCharaDoor__11CDungeonMapFi", int, CDungeonMap_SetCharaDoor, (Pointer<DngMap> self, int a1))
    {
        Frame<0x230> frame;
        if (uint32_t(a1) >= 6)
            return 0;
        jumpTable();
        switch (a1)
        {
        case 0:
        {
            if (int8_t(Pointer<CDngStatusData>(world().dunStatus)->partySize) < 2)
                return 0;
            int creatPartsList = CDungeonMap_CreatPartsList(self, frame + 0x30, 64, 0, -1);
            if (creatPartsList <= 0)
                return creatPartsList;
            Pointer<SetCharaDoorFrame> setCharaDoorFrame((fptosi(Float(creatPartsList) * Float(at_1046f8()) / 2.1474836e+09f) << 3) + (frame + 0));
            int cells = setCharaDoorFrame->cells[1];
            self->cells[setCharaDoorFrame->cells[0] + (((cells << 2) + cells) << 2)].part = 59;
            return creatPartsList;
        }
        case 1:
        {
            int creatPartsList2 = CDungeonMap_CreatPartsList(self, frame + 0x30, 64, 9, 12);
            if (creatPartsList2 <= 0)
                return creatPartsList2;
            Pointer<SetCharaDoorFrame> setCharaDoorFrame2((fptosi(Float(creatPartsList2) * Float(at_1046f8()) / 2.1474836e+09f) << 3) + (frame + 0));
            int cells2 = setCharaDoorFrame2->cells[1];
            Pointer<DngCell> dngCell(((setCharaDoorFrame2->cells[0] + (((cells2 << 2) + cells2) << 2)) << 4) + self.address + 40016);
            dngCell->part += 46;
            return creatPartsList2;
        }
        case 2:
        {
            int creatPartsList3 = CDungeonMap_CreatPartsList(self, frame + 0x30, 64, 9, 12);
            if (creatPartsList3 <= 0)
                return creatPartsList3;
            Pointer<SetCharaDoorFrame> setCharaDoorFrame3((fptosi(Float(creatPartsList3) * Float(at_1046f8()) / 2.1474836e+09f) << 3) + (frame + 0));
            int cells3 = setCharaDoorFrame3->cells[1];
            Pointer<DngCell> dngCell2(((setCharaDoorFrame3->cells[0] + (((cells3 << 2) + cells3) << 2)) << 4) + self.address + 40016);
            dngCell2->part += 51;
            return creatPartsList3;
        }
        case 3:
        {
            int creatPartsList4 = CDungeonMap_CreatPartsList(self, frame + 0x30, 64, 9, 12);
            if (creatPartsList4 <= 0)
                return creatPartsList4;
            Pointer<SetCharaDoorFrame> setCharaDoorFrame4((fptosi(Float(creatPartsList4) * Float(at_1046f8()) / 2.1474836e+09f) << 3) + (frame + 0));
            int cells4 = setCharaDoorFrame4->cells[1];
            Pointer<DngCell> dngCell3(((setCharaDoorFrame4->cells[0] + (((cells4 << 2) + cells4) << 2)) << 4) + self.address + 40016);
            dngCell3->part += 55;
            return creatPartsList4;
        }
        case 4:
        {
            int creatPartsList5 = CDungeonMap_CreatPartsList(self, frame + 0x30, 64, 0, -1);
            if (creatPartsList5 <= 0)
                return creatPartsList5;
            Pointer<SetCharaDoorFrame> setCharaDoorFrame5((fptosi(Float(creatPartsList5) * Float(at_1046f8()) / 2.1474836e+09f) << 3) + (frame + 0));
            int cells5 = setCharaDoorFrame5->cells[1];
            self->cells[setCharaDoorFrame5->cells[0] + (((cells5 << 2) + cells5) << 2)].part = 68;
            return creatPartsList5;
        }
        default:
        {
            int creatPartsList6 = CDungeonMap_CreatPartsList(self, frame + 0x30, 64, 0, -1);
            if (creatPartsList6 <= 0)
                return creatPartsList6;
            Pointer<SetCharaDoorFrame> setCharaDoorFrame6((fptosi(Float(creatPartsList6) * Float(at_1046f8()) / 2.1474836e+09f) << 3) + (frame + 0));
            int cells6 = setCharaDoorFrame6->cells[1];
            self->cells[setCharaDoorFrame6->cells[0] + (((cells6 << 2) + cells6) << 2)].part = 69;
            return creatPartsList6;
        }
        }
    }

    // CDungeonMap::DrawNPCDraw(): it calls sceVu0CopyVector, CTextureManager::ReloadTexture, CCharacter::TextureAnime.
    DC_FUNCTION(0x1c1f80, "DrawNPCDraw__11CDungeonMapFv", void, CDungeonMap_DrawNPCDraw, (int self))
    {
        Frame<0x90> frame;
        int i = 0;
        int n;
        int n2;
        int n3;
        Pointer<CCharacter> character;
        int drawDirs;
        Float f;
        Float f2;
        for (;;)
        {
            if (i >= 4)
                return;
            loopTurned();
            int i2 = 0;
            for (;;)
            {
                n = i * 4912;
                if (i2 >= int(Member(DngNpc, drawCount, uint32_t(n + self + 53520))))
                    break;
                loopTurned();
                n2 = n + self;
                if (!Member(DngNpc, chara.rootFrame, uint32_t(n2 + 48812)))
                    break;
                n3 = n2 + (i2 << 4) + 53200;
                sceVu0CopyVector(frame + 0x70, n3);
                sceVu0CopyVector(frame + 0x80, n3);
                Pointer<FVector>(frame + 0x70)->x = (asFloat(Pointer<FVector>(frame + 0x70)->x) + asFloat(Member(DngNpc, place.x, uint32_t(n2 + 53152)))).bits;
                Member(FVector, y, frame + 0x74) = (asFloat(Member(FVector, y, frame + 0x74)) + asFloat(Member(DngNpc, place.y, uint32_t(n2 + 53156)))).bits;
                Member(FVector, z, frame + 0x78) = (asFloat(Member(FVector, z, frame + 0x78)) + asFloat(Member(DngNpc, place.z, uint32_t(n2 + 53160)))).bits;
                Member(FVector, w, frame + 0x7c) = Float(1.0f).bits;
                character = Pointer<CCharacter>(n2 + 48624);
                callAt<void>(Pointer<CCharacterVtbl>(character->vtable)->setPositionPtr, int(character.address), int(frame + 0x70));
                drawDirs = Member(DngNpc, drawDirs[0], uint32_t((i2 << 2) + (n + self) + 53456));
                if (drawDirs >= 4)
                    drawDirs -= 3;
                if (drawDirs == 3)
                    drawDirs = -1;
                f = asFloat(*Pointer<uint32_t>(0x2a18a0));
                f2 = f * (-90.0f * Float(drawDirs)) / 180.0f + asFloat(Member(DngNpc, turn.y, uint32_t(n + self + 53172)));
                if (f2 > f)
                    f2 -= asFloat(*Pointer<uint32_t>(0x2a1dbc));
                if (f2 < asFloat(*Pointer<uint32_t>(0x2a1dcc)))
                    f2 += asFloat(*Pointer<uint32_t>(0x2a1dd0));
                callAt<void>(Pointer<CCharacterVtbl>(character->vtable)->setRotationXyz, int(character.address), Float(0.0f), Float(f2), Float(0.0f));
                CTextureManager_ReloadTexture(0x1c75870, 0, i + 64);
                CCharacter_TextureAnime(character, i + 64);
                callAt<void>(Pointer<CCharacterVtbl>(character->vtable)->draw, int(character.address));
                i2++;
            }
            i++;
        }
    }

    // CDungeonMap::StepNPC(): a leaf (no calls).
    DC_FUNCTION(0x1c21f0, "StepNPC__11CDungeonMapFv", void, CDungeonMap_StepNPC, (int self))
    {
        int i = 0;
        for (;;)
        {
            if (i >= 4)
                return;
            loopTurned();
            int n = i * 4912 + self;
            if (Member(DngNpc, setUp, uint32_t(n + 53188)) && Member(DngNpc, on, uint32_t(n + 53192)) && Member(DngNpc, chara.rootFrame, uint32_t(n + 48812)) && Member(DngNpc, word11DC, uint32_t(n + 53196)) != 0xffffffff)
            {
                Pointer<DngNpc> dngNpc(n + 48624);
                callAt<void>(Pointer<CCharacterVtbl>(dngNpc->chara.vtable)->step, int(dngNpc.address), n);
            }
            i++;
        }
    }

    // CDungeonMap::NPCSetMotion(int, int): a leaf (no calls).
    DC_FUNCTION(0x1c22b0, "NPCSetMotion__11CDungeonMapFii", void, CDungeonMap_NPCSetMotion, (int self, int a1, int a2))
    {
        int n = a1 * 4912 + self;
        Member(DngNpc, chara.motionNo, uint32_t(n + 51800)) = a2;
        Member(DngNpc, chara.motionFlags, uint32_t(n + 51796)) = 0;
        Member(DngNpc, chara.motionOverride, uint32_t(n + 51792)) = Float(-1.0f).bits;
    }

    // CDungeonMap::NPCSetMotion(int, int, float, int): a leaf (no calls).
    DC_FUNCTION(0x1c22f0, "NPCSetMotion__11CDungeonMapFiifi", void, CDungeonMap_NPCSetMotion2, (int self, int a1, int a2, Float a3, int a4))
    {
        int n = a1 * 4912 + self;
        Member(DngNpc, chara.motionNo, uint32_t(n + 51800)) = a2;
        Member(DngNpc, chara.motionFlags, uint32_t(n + 51796)) = a4;
        int n2 = n + 51792;
        Member(DngNpc, chara.motionOverride, uint32_t(n2)) = Float(-1.0f).bits;
        Member(DngNpc, chara.motionOverride, uint32_t(n2)) = a3.bits;
    }

    // CDungeonMap::GetFrameSearch(char *): it calls CDungeonParts::GetSearchFrame.
    DC_FUNCTION(0x1c2330, "GetFrameSearch__11CDungeonMapFPc", int, CDungeonMap_GetFrameSearch, (int self, int a1))
    {
        int i = 0;
        for (;;)
        {
            if (i >= 72)
                return 0;
            loopTurned();
            int searchFrame = CDungeonParts_GetSearchFrame(self + (((((i << 3) - i) << 2) + i) << 4) + 1168, a1);
            if (searchFrame)
                return searchFrame;
            i++;
        }
    }

    // CDungeonMap::DrawMapFreeStyle(): it calls CDungeonMap::ClearNPC_Cash, CDungeonParts::Draw,
    // CDungeonMap::ReservNPC_Draw.
    DC_FUNCTION(0x1c23c0, "DrawMapFreeStyle__11CDungeonMapFv", void, CDungeonMap_DrawMapFreeStyle, (int self))
    {
        CDungeonMap_ClearNPC_Cash(self);
        int i = 0;
        for (;;)
        {
            int n = ((((i << 3) - i) << 2) + i) << 4;
            if (!Pointer<CDungeonParts>(n + self)->subFrames[292])
                return;
            loopTurned();
            int n2 = n + self;
            Member(CDungeonParts, posX, uint32_t(n2 + 1408)) = 0;
            Member(CDungeonParts, posY, uint32_t(n2 + 1412)) = 0;
            Member(CDungeonParts, posZ, uint32_t(n2 + 1416)) = 0;
            Member(CDungeonParts, posW, uint32_t(n2 + 1420)) = 0x3f800000;
            Member(CDungeonParts, turns, uint32_t(n2 + 1424)) = 0;
            CDungeonParts_Draw(n2 + 1168);
            for (int i2 = 0; turn(i2 < 4); i2++)
            {
                if (Member(DngNpc, word11D0, uint32_t(i2 * 4912 + self + 53184)) == i)
                    CDungeonMap_ReservNPC_Draw(self, i2, 0.0f, 0.0f, 0.0f, 0);
            }
            i++;
        }
    }

    // CDungeonMap::DrawMapCalc(int): it calls CDungeonParts::DrawCalc.
    DC_FUNCTION(0x1c24c0, "DrawMapCalc__11CDungeonMapFi", void, CDungeonMap_DrawMapCalc, (int self, int a1))
    {
        if (a1 != 1)
        {
            int i = 0;
            for (;;)
            {
                int n = ((((i << 3) - i) << 2) + i) << 4;
                if (!Pointer<CDungeonParts>(n + self)->subFrames[292])
                    return;
                loopTurned();
                CDungeonParts_DrawCalc(self + n + 1168, 0, 0, 0, a1);
                i++;
            }
        }
        int i2 = 0;
        int n2;
        Pointer<DngCell> dngCell;
        int part;
        int n3;
        int part2;
        int n4;
        int part3;
        for (;;)
        {
            if (i2 >= 20)
                return;
            loopTurned();
            for (int i3 = 0; turn(i3 < 20); i3++)
            {
                n2 = ((i3 + (((i2 << 2) + i2) << 2)) << 4) + self;
                dngCell = Pointer<DngCell>(n2 + 40016);
                part = dngCell->part;
                if (part != -1)
                {
                    n3 = n2 + 40020;
                    Member(CDungeonParts, turns, uint32_t(self + (((((part << 3) - part) << 2) + part) << 4) + 1424)) = Member(DngCell, word04, uint32_t(n3));
                    part2 = dngCell->part;
                    n4 = self + (((((part2 << 3) - part2) << 2) + part2) << 4);
                    Member(CDungeonParts, posX, uint32_t(n4 + 1408)) = (160.0f * Float(i3)).bits;
                    Member(CDungeonParts, posY, uint32_t(n4 + 1412)) = 0;
                    Member(CDungeonParts, posZ, uint32_t(n4 + 1416)) = (160.0f * Float(i2)).bits;
                    Member(CDungeonParts, posW, uint32_t(n4 + 1420)) = 0x3f800000;
                    part3 = dngCell->part;
                    CDungeonParts_DrawCalc(self + (((((part3 << 3) - part3) << 2) + part3) << 4) + 1168, i3, i2, Member(DngCell, word04, uint32_t(n3)), a1);
                }
            }
            i2++;
        }
    }

    // CDungeonMap::DrawBGModel(CCamera *): it calls CCamera::GetPos, CFrame::SetPosition, MGDraw.
    DC_FUNCTION(0x1c2fc0, "DrawBGModel__11CDungeonMapFP7CCamera", void, CDungeonMap_DrawBGModel, (int self, int a1))
    {
        Frame<0x50> frame;
        CCamera_GetPos(a1, frame + 0x40);
        *Pointer<uint32_t>(frame + 0x44) = 0;
        int i = 0;
        for (;;)
        {
            if (i >= 6)
                return;
            loopTurned();
            Pointer<DngMap> dngMap((i << 2) + self);
            int n = dngMap.address + 1144;
            int bgModels = dngMap->bgModels[0];
            if (bgModels)
            {
                CFrame_SetPosition(bgModels, frame + 0x40);
                MGDraw(Element(DngMap, bgModels, uint32_t(n)));
            }
            i++;
        }
    }

    // CDungeonMap::DrawDummyModel(CCamera *): it calls CCamera::GetPos, DistVector, CFrame::SetPosition, MGDraw.
    DC_FUNCTION(0x1c3060, "DrawDummyModel__11CDungeonMapFP7CCamera", void, CDungeonMap_DrawDummyModel, (Pointer<DngMap> self, int a1))
    {
        Frame<0x60> frame;
        if (!self->dummyCount)
            return;
        CCamera_GetPos(a1, frame + 0x50);
        int i = 0;
        for (;;)
        {
            if (i >= int(self->dummyCount))
                return;
            loopTurned();
            Pointer<DngMap> dngMap((i << 2) + self.address);
            int n = dngMap.address + 1088;
            if (self->dummyModels[int(dngMap->dummyKinds[0])])
            {
                int n2 = self.address + (i << 4) + 960;
                Float distVector2 = DistVector2(n2, frame + 0x50);
                if (distVector2 < 160.0f * (1.0f + asFloat(self->viewLevel)))
                {
                    CFrame_SetPosition(self->dummyModels[int(Element(DngMap, dummyKinds, uint32_t(n)))], n2);
                    MGDraw(self->dummyModels[int(Element(DngMap, dummyKinds, uint32_t(n)))]);
                }
            }
            i++;
        }
    }

    // CDungeonMap::checkMask(float, float): it calls fptosi.
    DC_FUNCTION(0x1c39c0, "checkMask__11CDungeonMapFff", int, CDungeonMap_checkMask, (Pointer<DngMap> self, Float a1, Float a2))
    {
        int n = -1;
        int fptosi2 = fptosi((80.0f + a1) / 160.0f);
        int fptosi3 = fptosi((80.0f + a2) / 160.0f);
        for (int i = 0; turn(i < int(self->roomCount)); i++)
        {
            int n2 = (i << 4) + self.address;
            int x = Pointer<DngRoom>(n2 + 46416)->x;
            if (fptosi2 >= x && fptosi2 < int(x + Member(DngRoom, width, uint32_t(n2 + 46424))))
            {
                int y = Member(DngRoom, y, uint32_t(n2 + 46420));
                if (fptosi3 >= y && fptosi3 < int(y + Member(DngRoom, height, uint32_t(n2 + 46428))))
                    n = i;
            }
        }
        if (n != -1)
        {
            Pointer<DngMap> dngMap((n << 2) + self.address);
            int n3 = dngMap.address + 8;
            if (!dngMap->roomsSeen[0])
            {
                int n4 = n << 4;
                int n5 = n4 + self.address;
                int n6 = n5 + 46424;
                if (Member(DngRoom, width, uint32_t(n6)))
                {
                    Element(DngMap, roomsSeen, uint32_t(n3)) = 1;
                    int n7 = n5 + 46420;
                    for (int y2 = Member(DngRoom, y, uint32_t(n7)); turn(y2 < int(Member(DngRoom, y, uint32_t(n7)) + Member(DngRoom, height, uint32_t(n4 + self.address + 46428)))); y2++)
                    {
                        Pointer<DngRoom> dngRoom(n4 + self.address + 46416);
                        for (int x2 = dngRoom->x; turn(x2 < int(dngRoom->x + Member(DngRoom, width, uint32_t(n6)))); x2++)
                            self->cellMarks[x2 + (((y2 << 2) + y2) << 2)] = 1;
                    }
                }
            }
        }
        self->cellMarks[fptosi2 + (((fptosi3 << 2) + fptosi3) << 2)] = 1;
        return fptosi3;
    }

    // CDungeonMap::FlushCheckMask(): a leaf (no calls).
    DC_FUNCTION(0x1c3c00, "FlushCheckMask__11CDungeonMapFv", void, CDungeonMap_FlushCheckMask, (Pointer<DngMap> self))
    {
        for (int i = 0; turn(i < 400); i++)
            self->cellMarks[i] = 0;
        for (int i2 = 0; turn(i2 < 16); i2++)
            self->roomsSeen[i2] = 0;
        int i3 = 0;
        for (;;)
        {
            if (i3 >= 400)
                return;
            loopTurned();
            if (Pointer<DngCell>((i3 << 4) + self.address + 40016)->part == 30)
                self->cellMarks[i3] = 1;
            i3++;
        }
    }

    // CDungeonMap::DrawFireFreeStyle(CFrameVu1 *, CCameraFollow *): it calls sceVu0CopyVector, CCamera::GetPos,
    // sceVu0ScaleVectorXYZ, CTextureManager::GetTexture, CFireOmni::SetTexture, CFireOmni::FireCreate, sinf, cosf and
    // others.
    DC_FUNCTION(0x1c3cc0, "DrawFireFreeStyle__11CDungeonMapFP9CFrameVu1P13CCameraFollow", void, CDungeonMap_DrawFireFreeStyle, (Pointer<DngMap> self, int a1, int a2))
    {
        Frame<0x100> frame;
        sceVu0CopyVector(frame + 0xe0, a1 + 544);
        CCamera_GetPos(a2, frame + 0xc0);
        int n = frame + 0xc0;
        sceVu0ScaleVectorXYZ(n, n, asFloat(*Pointer<uint32_t>(0x2a1870)));
        int texture2 = CTextureManager_GetTexture2(0x1c75870, 0x29be48, -1);
        CFireOmni_SetTexture(self.address + 80, texture2, CTextureManager_GetTexture2(0x1c75870, 0x29be58, -1));
        CFireOmni_FireCreate(self.address + 80);
        Float f = 16000.0f;
        int i = 0;
        Pointer<CDungeonParts> dungeonParts;
        Pointer<CDungeonParts> dungeonParts2;
        int n3;
        int n4;
        int pointKinds;
        Float subTurns;
        Float x;
        Float z;
        Float f2;
        Float sinf2;
        Float f3;
        Float cosf2;
        Float f4;
        Float sinf3;
        Float f5;
        Float cosf3;
        Float f6;
        Float y;
        Float distVector2;
        int n5;
        for (;;)
        {
            int n2 = ((((i << 3) - i) << 2) + i) << 4;
            if (!Pointer<CDungeonParts>(n2 + self.address)->subFrames[292])
                break;
            loopTurned();
            sceVu0CopyVector(frame + 0xb0, self.address + n2 + 1440);
            for (int i2 = 0; turn(i2 < int16_t(*Pointer<uint16_t>(n2 + self.address + 1186))); i2++)
            {
                dungeonParts = Pointer<CDungeonParts>(n2 + self.address);
                dungeonParts2 = Pointer<CDungeonParts>((i2 << 4) + dungeonParts.address);
                Pointer<FVector>(frame + 0xa0)->x = dungeonParts2->points[73].x;
                n3 = frame + 0xa4;
                Member(FVector, y, uint32_t(n3)) = dungeonParts2->points[73].y;
                n4 = frame + 0xa8;
                Member(FVector, z, uint32_t(n4)) = dungeonParts2->points[73].z;
                Member(FVector, w, frame + 0xac) = Float(1.0f).bits;
                pointKinds = int8_t(Pointer<CDungeonParts>(i2 + dungeonParts.address)->pointKinds[1168]);
                subTurns = asFloat(dungeonParts->subTurns[292]);
                if (0.0f == subTurns)
                {
                    x = asFloat(Pointer<FVector>(frame + 0xa0)->x);
                    z = asFloat(Member(FVector, z, uint32_t(n4)));
                }
                else
                {
                    f2 = asFloat(*Pointer<uint32_t>(0x2a18a0)) * (90.0f * (4.0f - subTurns)) / 180.0f;
                    sinf2 = sinf(f2);
                    f3 = -asFloat(Member(FVector, z, uint32_t(n4))) * sinf2;
                    cosf2 = cosf(f2);
                    f4 = f3 - asFloat(Pointer<FVector>(frame + 0xa0)->x) * cosf2;
                    sinf3 = sinf(f2);
                    f5 = -asFloat(Pointer<FVector>(frame + 0xa0)->x) * sinf3;
                    cosf3 = cosf(f2);
                    z = f5 + asFloat(Member(FVector, z, uint32_t(n4))) * cosf3;
                    x = f4 * -1.0f;
                }
                Pointer<FVector>(frame + 0xa0)->x = (asFloat(Pointer<FVector>(frame + 0xb0)->x) / 10.0f + x).bits;
                Member(FVector, y, uint32_t(n3)) = (asFloat(Member(FVector, y, uint32_t(n3))) + asFloat(Member(FVector, y, frame + 0xb4)) / 10.0f).bits;
                f6 = asFloat(Member(FVector, z, frame + 0xb8)) / 10.0f + z;
                Member(FVector, z, uint32_t(n4)) = f6.bits;
                y = asFloat(Member(FVector, y, uint32_t(n3)));
                self->fireX = (10.0f * asFloat(Pointer<FVector>(frame + 0xa0)->x)).bits;
                self->fireY = (10.0f * y).bits;
                self->fireZ = (10.0f * f6).bits;
                self->fireW = 0x3f800000;
                CFireOmni_DrawFire(self.address + 80, 1, 1, a2, frame + 0xe0, 1.0f, pointKinds, 15.0f);
                distVector2 = DistVector2(frame + 0xc0, frame + 0xa0);
                if (f >= distVector2)
                {
                    f = distVector2;
                    sceVu0CopyVector(frame + 0xd0, frame + 0xa0);
                    n5 = frame + 0xd0;
                    sceVu0ScaleVectorXYZ(n5, n5, 10.0f);
                }
            }
            i++;
        }
        if (f <= 30.0f)
        {
            SndGetVolPan(frame + 0xf8, frame + 0xfc, frame + 0xd0, 10.0f, 500.0f);
            SndSetSeVolf(53, asFloat(*Pointer<uint32_t>(frame + 0xf8)), 0);
            SndSetSePanf(53, asFloat(*Pointer<uint32_t>(frame + 0xfc)), 0);
        }
        else
            SndSetSeVol(53, 0, 0);
    }

    // copyMapInfo(BUILD_MAP_INFO *, BUILD_MAP_INFO *): a leaf (no calls).
    DC_FUNCTION(0x1c6130, "copyMapInfo__FP14BUILD_MAP_INFOP14BUILD_MAP_INFO", void, copyMapInfo, (int a0, int a1))
    {
        int i = 0;
        int n2;
        for (;;)
        {
            if (i >= 400)
                return;
            loopTurned();
            int n = ((((i << 3) + i) << 1) + i) << 2;
            Pointer<BuildMapCell>(a0 + n)->kind = Pointer<BuildMapCell>(a1 + n)->kind;
            for (int i2 = 0; turn(i2 < 16); i2++)
            {
                n2 = i2 << 2;
                Pointer<BuildMapCell>(n2 + n + a0)->rooms[0] = *Pointer<uint32_t>(n2 + (n + a1) + 8);
            }
            Pointer<BuildMapCell>(n + a0)->flags = Pointer<BuildMapCell>(n + a1)->flags;
            i++;
        }
    }

    // joinRoom(int, int): it calls copyMapInfo.
    DC_ROUTINE(0x1c61c0, "joinRoom__Fii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1c61e8: goto L1c61e8;
        case 0x1c677c: goto L1c677c;
        case 0x1c68a8: goto L1c68a8;
        case 0x1c65bc: goto L1c65bc;
        case 0x1c6a24: goto L1c6a24;
        default: break;
        }
        call.open(0x10, saves);
        r[12] = r[4];
        r[14] = r[5];
        r[3].ud[0] = 0x1d60000;
        r[4].ud[0] = 0x1d5e460;
        r[3].ud[0] = 0x1d50000;
        r[5].ud[0] = 0x1d56da0;
        if (call.callGuest(8, 0x1c6130, 0x1c61e8)) // copyMapInfo
            return;
    L1c61e8:
        r[7].ud[0] = sx(r[12].uw[0] << 4);
        r[3].ud[0] = 0x1d60000;
        r[3].ud[0] = sx(0x1d65b20u + r[7].uw[0]);
        r[4].ud[0] = sx(DC_FIELD(RoomRect, x, call.ram, r[3].uw[0]));
        r[5].ud[0] = sx(r[14].uw[0] << 4);
        r[3].ud[0] = 0x1d60000;
        r[3].ud[0] = sx(0x1d65b20u + r[5].uw[0]);
        r[10].ud[0] = sx(DC_FIELD(RoomRect, x, call.ram, r[3].uw[0]));
        r[14].ud[0] = sx(r[4].uw[0] - r[10].uw[0]);
        r[3].ud[0] = 0x1d60000;
        r[3].ud[0] = sx(0x1d65b24u + r[7].uw[0]);
        r[8].ud[0] = sx(DC_MEMBER(RoomRect, z, call.ram, r[3].uw[0]));
        r[3].ud[0] = 0x1d60000;
        r[3].ud[0] = sx(0x1d65b24u + r[5].uw[0]);
        r[9].ud[0] = sx(DC_MEMBER(RoomRect, z, call.ram, r[3].uw[0]));
        r[15].ud[0] = sx(r[8].uw[0] - r[9].uw[0]);
        r[6].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[14].uw[0], r[14].uw[0]);
        r[3].ud[0] = bozo::mult(call.ctx->hi1, call.ctx->lo1, r[15].uw[0], r[15].uw[0]);
        r[1].ud[0] = sd(r[3].ud[0]) < sd(r[6].ud[0]) ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            if (sd(r[14].ud[0]) < 0)
            {
                r[6].ud[0] = 2;
                goto L1c6284;
            }
            r[6].ud[0] = 4;
        }
        else
        {
            if (sd(r[15].ud[0]) < 0)
            {
                r[6].ud[0] = 8;
                goto L1c6284;
            }
            r[6].ud[0] = 1;
        }
    L1c6284:
        r[3].ud[0] = 4;
        if (r[6].ud[0] != r[3].ud[0])
        {
            r[3].ud[0] = 2;
            if (r[6].ud[0] != r[3].ud[0])
            {
                r[3].ud[0] = 8;
                if (r[6].ud[0] != r[3].ud[0])
                {
                    r[3].ud[0] = 1;
                    if (r[6].ud[0] != r[3].ud[0])
                    {
                        goto L1c6500;
                    }
                    r[2].ud[0] = 0x1d60000;
                    r[2].ud[0] = sx(0x1d65b28u + r[7].uw[0]);
                    r[11].ud[0] = sx(r[4].uw[0] + static_cast<uint32_t>(static_cast<int32_t>(DC_MEMBER(RoomRect, width, call.ram, r[2].uw[0])) >> 1));
                    r[2].ud[0] = sx(r[8].uw[0] - 0x1);
                    r[13].ud[0] = sx(r[2].uw[0] + 0x1);
                    r[13].ud[0] = sx(r[11].uw[0] + (((r[13].uw[0] << 2) + r[13].uw[0]) << 2));
                    r[14].ud[0] = sx(((((r[13].uw[0] << 3) + r[13].uw[0]) << 1) + r[13].uw[0]) << 2);
                    r[4].ud[0] = 0x1d60000;
                    r[13].ud[0] = sx(0x1d5e4a8u + r[14].uw[0]);
                    r[4].ud[0] = sx(DC_MEMBER(BuildMapCell, flags, call.ram, r[13].uw[0])) | 0x4;
                    DC_MEMBER(BuildMapCell, flags, call.ram, r[13].uw[0]) = r[4].uw[0];
                    r[4].ud[0] = 0x1d60000;
                    r[13].ud[0] = sx(0x1d5e468u + r[14].uw[0]);
                    r[4].ud[0] = sx((r[12].uw[0] << 2) + r[13].uw[0]);
                    DC_ELEMENT(BuildMapCell, rooms, call.ram, r[4].uw[0]) = r[3].uw[0];
                    r[3].ud[0] = 0x1d60000;
                    r[3].ud[0] = sx(0x1d65b2cu + r[5].uw[0]);
                    r[3].ud[0] = sx(r[9].uw[0] + DC_MEMBER(RoomRect, depth, call.ram, r[3].uw[0]));
                    r[13].ud[0] = sx(r[8].uw[0] - r[3].uw[0]);
                    goto L1c6500;
                }
                r[2].ud[0] = 0x1d60000;
                r[2].ud[0] = sx(0x1d65b28u + r[7].uw[0]);
                r[11].ud[0] = sx(r[4].uw[0] + static_cast<uint32_t>(static_cast<int32_t>(DC_MEMBER(RoomRect, width, call.ram, r[2].uw[0])) >> 1));
                r[2].ud[0] = 0x1d60000;
                r[2].ud[0] = sx(0x1d65b2cu + r[7].uw[0]);
                r[2].ud[0] = sx(r[8].uw[0] + DC_MEMBER(RoomRect, depth, call.ram, r[2].uw[0]));
                r[4].ud[0] = sx(r[2].uw[0] - 0x1);
                r[4].ud[0] = sx(r[11].uw[0] + (((r[4].uw[0] << 2) + r[4].uw[0]) << 2));
                r[14].ud[0] = sx(((((r[4].uw[0] << 3) + r[4].uw[0]) << 1) + r[4].uw[0]) << 2);
                r[3].ud[0] = 0x1d60000;
                r[4].ud[0] = sx(0x1d5e4a8u + r[14].uw[0]);
                r[3].ud[0] = sx(DC_MEMBER(BuildMapCell, flags, call.ram, r[4].uw[0])) | 0x4;
                DC_MEMBER(BuildMapCell, flags, call.ram, r[4].uw[0]) = r[3].uw[0];
                r[3].ud[0] = 0x1d60000;
                r[4].ud[0] = sx(0x1d5e468u + r[14].uw[0]);
                r[3].ud[0] = sx((r[12].uw[0] << 2) + r[4].uw[0]);
                DC_ELEMENT(BuildMapCell, rooms, call.ram, r[3].uw[0]) = 1;
                r[13].ud[0] = sx(r[9].uw[0] - r[2].uw[0]);
                goto L1c6500;
            }
            r[2].ud[0] = 0x1d60000;
            r[2].ud[0] = sx(0x1d65b28u + r[7].uw[0]);
            r[11].ud[0] = sx(r[4].uw[0] + DC_MEMBER(RoomRect, width, call.ram, r[2].uw[0]));
            r[2].ud[0] = 0x1d60000;
            r[2].ud[0] = sx(0x1d65b2cu + r[7].uw[0]);
            r[2].ud[0] = sx(r[8].uw[0] + static_cast<uint32_t>(static_cast<int32_t>(DC_MEMBER(RoomRect, depth, call.ram, r[2].uw[0])) >> 1));
            r[4].ud[0] = sx(r[11].uw[0] + (((r[2].uw[0] << 2) + r[2].uw[0]) << 2));
            r[14].ud[0] = sx(((((r[4].uw[0] << 3) + r[4].uw[0]) << 1) + r[4].uw[0]) << 2);
            r[3].ud[0] = 0x1d60000;
            r[4].ud[0] = sx(0x1d5e45cu + r[14].uw[0]);
            r[3].ud[0] = sx(DC_MEMBER(BuildMapCell, flags, call.ram, r[4].uw[0])) | 0x4;
            DC_MEMBER(BuildMapCell, flags, call.ram, r[4].uw[0]) = r[3].uw[0];
            r[3].ud[0] = 0x1d60000;
            r[4].ud[0] = sx(0x1d5e41cu + r[14].uw[0]);
            r[3].ud[0] = sx((r[12].uw[0] << 2) + r[4].uw[0]);
            word(call, r[3].uw[0]) = 1;
            r[13].ud[0] = sx(r[10].uw[0] - r[11].uw[0]);
        }
        else
        {
            r[11].ud[0] = sx(r[4].uw[0] - 0x1);
            r[2].ud[0] = 0x1d60000;
            r[2].ud[0] = sx(0x1d65b2cu + r[7].uw[0]);
            r[2].ud[0] = sx(r[8].uw[0] + static_cast<uint32_t>(static_cast<int32_t>(DC_MEMBER(RoomRect, depth, call.ram, r[2].uw[0])) >> 1));
            r[13].ud[0] = sx(r[11].uw[0] + (((r[2].uw[0] << 2) + r[2].uw[0]) << 2));
            r[15].ud[0] = sx(((((r[13].uw[0] << 3) + r[13].uw[0]) << 1) + r[13].uw[0]) << 2);
            r[3].ud[0] = 0x1d60000;
            r[13].ud[0] = sx(0x1d5e4f4u + r[15].uw[0]);
            r[3].ud[0] = sx(DC_MEMBER(BuildMapCell, flags, call.ram, r[13].uw[0])) | 0x4;
            DC_MEMBER(BuildMapCell, flags, call.ram, r[13].uw[0]) = r[3].uw[0];
            r[14].ud[0] = 1;
            r[3].ud[0] = 0x1d60000;
            r[13].ud[0] = sx(0x1d5e4b4u + r[15].uw[0]);
            word(call, (r[12].uw[0] << 2) + r[13].uw[0]) = r[14].uw[0];
            r[3].ud[0] = 0x1d60000;
            r[3].ud[0] = sx(0x1d65b28u + r[5].uw[0]);
            r[3].ud[0] = sx(r[10].uw[0] + DC_MEMBER(RoomRect, width, call.ram, r[3].uw[0]));
            r[13].ud[0] = sx(r[4].uw[0] - r[3].uw[0]);
        }
    L1c6500:
        r[3].ud[0] = 0x1d60000;
        r[3].ud[0] = sx(0x1d65b28u + r[5].uw[0]);
        r[4].ud[0] = sx(r[10].uw[0] + static_cast<uint32_t>(static_cast<int32_t>(DC_MEMBER(RoomRect, width, call.ram, r[3].uw[0])) >> 1));
        r[3].ud[0] = 0x1d60000;
        r[3].ud[0] = sx(0x1d65b2cu + r[5].uw[0]);
        r[10].ud[0] = sx(DC_MEMBER(RoomRect, depth, call.ram, r[3].uw[0]));
        r[5].ud[0] = sx(r[9].uw[0] + static_cast<uint32_t>(static_cast<int32_t>(r[10].uw[0]) >> 1));
        r[13].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[13].uw[0]) >> 1) + 0x1);
        r[3].ud[0] = sx(r[9].uw[0] + r[10].uw[0]);
        if (r[8].ud[0] == r[3].ud[0])
        {
            r[3].ud[0] = 1;
            if (r[6].ud[0] != r[3].ud[0])
            {
                r[3].ud[0] = 8;
                if (r[6].ud[0] != r[3].ud[0])
                    goto L1c656c;
            }
            r[1].ud[0] = sd(r[13].ud[0]) < 2 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[13].ud[0] = 2;
            }
        }
    L1c656c:
        r[3].ud[0] = 0x1d60000;
        r[3].ud[0] = sx(0x1d65b2cu + r[7].uw[0]);
        r[3].ud[0] = sx(r[8].uw[0] + DC_MEMBER(RoomRect, depth, call.ram, r[3].uw[0]));
        if (r[9].ud[0] == r[3].ud[0])
        {
            r[3].ud[0] = 1;
            if (r[6].ud[0] != r[3].ud[0])
            {
                r[3].ud[0] = 8;
                if (r[6].ud[0] != r[3].ud[0])
                    goto L1c65b0;
            }
            r[1].ud[0] = sd(r[13].ud[0]) < 2 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[13].ud[0] = 2;
            }
        }
    L1c65b0:
        r[3] = {};
        goto L1c6a04;
        for (;;)
        {
        L1c65bc:
            if (r[13].ud[0] != 0)
            {
                r[8].ud[0] = sx(r[11].uw[0] + (((r[2].uw[0] << 2) + r[2].uw[0]) << 2));
                r[7].ud[0] = sx(((((r[8].uw[0] << 3) + r[8].uw[0]) << 1) + r[8].uw[0]) << 2);
                r[8].ud[0] = 0x1d60000;
                r[10].ud[0] = sx(0x1d5e460u + r[7].uw[0]);
                r[9].ud[0] = sx(DC_FIELD(BuildMapCell, kind, call.ram, r[10].uw[0]));
                r[8].ud[0] = sx(0xffffffff);
                if (r[9].ud[0] == r[8].ud[0])
                {
                    DC_FIELD(BuildMapCell, kind, call.ram, r[10].uw[0]) = r[12].uw[0];
                    r[10].ud[0] = 1;
                    r[8].ud[0] = 0x1d60000;
                    r[9].ud[0] = sx(0x1d5e468u + r[7].uw[0]);
                    DC_ELEMENT(BuildMapCell, rooms, call.ram, (r[12].uw[0] << 2) + r[9].uw[0]) = r[10].uw[0];
                    r[8].ud[0] = 0x1d60000;
                    r[8].ud[0] = sx(0x1d5e4a8u + r[7].uw[0]);
                    r[7].ud[0] = sx(DC_MEMBER(BuildMapCell, flags, call.ram, r[8].uw[0])) | 0x2;
                    DC_MEMBER(BuildMapCell, flags, call.ram, r[8].uw[0]) = r[7].uw[0];
                    r[13].ud[0] = sx(r[13].uw[0] - 0x1);
                    if (r[13].ud[0] == 0)
                        goto L1c6a04;
                    r[7].ud[0] = 4;
                    if (r[6].ud[0] != r[7].ud[0])
                    {
                        r[7].ud[0] = 2;
                        if (r[6].ud[0] != r[7].ud[0])
                        {
                            r[7].ud[0] = 8;
                            if (r[6].ud[0] != r[7].ud[0])
                            {
                                if (r[6].ud[0] != r[10].ud[0])
                                {
                                    goto L1c6a04;
                                }
                                r[2].ud[0] = sx(r[2].uw[0] - 0x1);
                                goto L1c6a04;
                            }
                            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                            goto L1c6a04;
                        }
                        r[11].ud[0] = sx(r[11].uw[0] + 0x1);
                        goto L1c6a04;
                    }
                    r[11].ud[0] = sx(r[11].uw[0] - 0x1);
                    goto L1c6a04;
                }
                r[3].ud[0] = 0x1d60000;
                r[10].ud[0] = sx(0x1d5e4a8u + r[7].uw[0]);
                r[9].ud[0] = sx(DC_MEMBER(BuildMapCell, flags, call.ram, r[10].uw[0]));
                r[3].ud[0] = r[9].ud[0] & 0x1;
                r[8].ud[0] = 1;
                if (r[3].ud[0] == r[8].ud[0])
                {
                    r[3].ud[0] = r[9].ud[0] | 0x4;
                    DC_MEMBER(BuildMapCell, flags, call.ram, r[10].uw[0]) = r[3].uw[0];
                    r[3].ud[0] = 0x1d60000;
                    r[7].ud[0] = sx(0x1d5e468u + r[7].uw[0]);
                    r[3].ud[0] = sx((r[12].uw[0] << 2) + r[7].uw[0]);
                    DC_ELEMENT(BuildMapCell, rooms, call.ram, r[3].uw[0]) = r[8].uw[0];
                }
                else
                {
                    r[3].ud[0] = 0x1d60000;
                    r[7].ud[0] = sx(0x1d5e468u + r[7].uw[0]);
                    r[3].ud[0] = sx((r[12].uw[0] << 2) + r[7].uw[0]);
                    DC_ELEMENT(BuildMapCell, rooms, call.ram, r[3].uw[0]) = r[8].uw[0];
                }
                r[3].ud[0] = 1;
            }
            else
            {
                r[7].ud[0] = 4;
                if (r[6].ud[0] != r[7].ud[0])
                {
                    r[7].ud[0] = 2;
                    if (r[6].ud[0] != r[7].ud[0])
                    {
                        r[7].ud[0] = 8;
                        if (r[6].ud[0] != r[7].ud[0])
                        {
                            r[7].ud[0] = 1;
                            if (r[6].ud[0] != r[7].ud[0])
                            {
                                goto L1c69a0;
                            }
                        }
                        r[7].ud[0] = sx(r[4].uw[0] - r[11].uw[0]);
                        if (sd(r[7].ud[0]) < 0)
                        {
                            r[7].ud[0] = sx(0 - r[7].uw[0]);
                            r[8].ud[0] = sx(0xffffffff);
                        }
                        else
                        {
                            r[8].ud[0] = 1;
                        }
                        r[9] = {};
                        goto L1c6868;
                        for (;;)
                        {
                        L1c677c:
                            r[11].ud[0] = sx(r[11].uw[0] + r[8].uw[0]);
                            r[13].ud[0] = sx(r[11].uw[0] + (((r[2].uw[0] << 2) + r[2].uw[0]) << 2));
                            r[10].ud[0] = sx(((((r[13].uw[0] << 3) + r[13].uw[0]) << 1) + r[13].uw[0]) << 2);
                            r[13].ud[0] = 0x1d60000;
                            r[15].ud[0] = sx(0x1d5e460u + r[10].uw[0]);
                            r[14].ud[0] = sx(DC_FIELD(BuildMapCell, kind, call.ram, r[15].uw[0]));
                            r[13].ud[0] = sx(0xffffffff);
                            if (r[14].ud[0] == r[13].ud[0])
                            {
                                DC_FIELD(BuildMapCell, kind, call.ram, r[15].uw[0]) = r[12].uw[0];
                                r[15].ud[0] = 1;
                                r[13].ud[0] = 0x1d60000;
                                r[14].ud[0] = sx(0x1d5e468u + r[10].uw[0]);
                                DC_ELEMENT(BuildMapCell, rooms, call.ram, (r[12].uw[0] << 2) + r[14].uw[0]) = r[15].uw[0];
                                r[13].ud[0] = 0x1d60000;
                                r[13].ud[0] = sx(0x1d5e4a8u + r[10].uw[0]);
                                r[10].ud[0] = sx(DC_MEMBER(BuildMapCell, flags, call.ram, r[13].uw[0])) | 0x2;
                                DC_MEMBER(BuildMapCell, flags, call.ram, r[13].uw[0]) = r[10].uw[0];
                            }
                            else
                            {
                                r[3].ud[0] = 0x1d60000;
                                r[15].ud[0] = sx(0x1d5e4a8u + r[10].uw[0]);
                                r[14].ud[0] = sx(DC_MEMBER(BuildMapCell, flags, call.ram, r[15].uw[0]));
                                r[3].ud[0] = r[14].ud[0] & 0x1;
                                r[13].ud[0] = 1;
                                if (r[3].ud[0] == r[13].ud[0])
                                {
                                    r[3].ud[0] = r[14].ud[0] | 0x4;
                                    DC_MEMBER(BuildMapCell, flags, call.ram, r[15].uw[0]) = r[3].uw[0];
                                    r[3].ud[0] = 0x1d60000;
                                    r[10].ud[0] = sx(0x1d5e468u + r[10].uw[0]);
                                    r[3].ud[0] = sx((r[12].uw[0] << 2) + r[10].uw[0]);
                                    DC_ELEMENT(BuildMapCell, rooms, call.ram, r[3].uw[0]) = r[13].uw[0];
                                }
                                else
                                {
                                    r[3].ud[0] = 0x1d60000;
                                    r[10].ud[0] = sx(0x1d5e468u + r[10].uw[0]);
                                    r[3].ud[0] = sx((r[12].uw[0] << 2) + r[10].uw[0]);
                                    DC_ELEMENT(BuildMapCell, rooms, call.ram, r[3].uw[0]) = r[13].uw[0];
                                }
                                r[3].ud[0] = 1;
                            }
                            r[9].ud[0] = sx(r[9].uw[0] + 0x1);
                        L1c6868:
                            r[10].ud[0] = sd(r[9].ud[0]) < sd(r[7].ud[0]) ? 1 : 0;
                            if (r[10].ud[0] == 0)
                                break;
                            if (call.checkpoint(32, 0x1c677c))
                                return;
                        }
                        goto L1c69a0;
                    }
                }
                r[7].ud[0] = sx(r[5].uw[0] - r[2].uw[0]);
                if (sd(r[7].ud[0]) < 0)
                {
                    r[7].ud[0] = sx(0 - r[7].uw[0]);
                    r[8].ud[0] = sx(0xffffffff);
                }
                else
                {
                    r[8].ud[0] = 1;
                }
                r[9] = {};
                goto L1c6994;
                for (;;)
                {
                L1c68a8:
                    r[2].ud[0] = sx(r[2].uw[0] + r[8].uw[0]);
                    r[13].ud[0] = sx(r[11].uw[0] + (((r[2].uw[0] << 2) + r[2].uw[0]) << 2));
                    r[10].ud[0] = sx(((((r[13].uw[0] << 3) + r[13].uw[0]) << 1) + r[13].uw[0]) << 2);
                    r[13].ud[0] = 0x1d60000;
                    r[15].ud[0] = sx(0x1d5e460u + r[10].uw[0]);
                    r[14].ud[0] = sx(DC_FIELD(BuildMapCell, kind, call.ram, r[15].uw[0]));
                    r[13].ud[0] = sx(0xffffffff);
                    if (r[14].ud[0] == r[13].ud[0])
                    {
                        DC_FIELD(BuildMapCell, kind, call.ram, r[15].uw[0]) = r[12].uw[0];
                        r[15].ud[0] = 1;
                        r[13].ud[0] = 0x1d60000;
                        r[14].ud[0] = sx(0x1d5e468u + r[10].uw[0]);
                        DC_ELEMENT(BuildMapCell, rooms, call.ram, (r[12].uw[0] << 2) + r[14].uw[0]) = r[15].uw[0];
                        r[13].ud[0] = 0x1d60000;
                        r[13].ud[0] = sx(0x1d5e4a8u + r[10].uw[0]);
                        r[10].ud[0] = sx(DC_MEMBER(BuildMapCell, flags, call.ram, r[13].uw[0])) | 0x2;
                        DC_MEMBER(BuildMapCell, flags, call.ram, r[13].uw[0]) = r[10].uw[0];
                    }
                    else
                    {
                        r[3].ud[0] = 0x1d60000;
                        r[15].ud[0] = sx(0x1d5e4a8u + r[10].uw[0]);
                        r[14].ud[0] = sx(DC_MEMBER(BuildMapCell, flags, call.ram, r[15].uw[0]));
                        r[3].ud[0] = r[14].ud[0] & 0x1;
                        r[13].ud[0] = 1;
                        if (r[3].ud[0] == r[13].ud[0])
                        {
                            r[3].ud[0] = r[14].ud[0] | 0x4;
                            DC_MEMBER(BuildMapCell, flags, call.ram, r[15].uw[0]) = r[3].uw[0];
                            r[3].ud[0] = 0x1d60000;
                            r[10].ud[0] = sx(0x1d5e468u + r[10].uw[0]);
                            r[3].ud[0] = sx((r[12].uw[0] << 2) + r[10].uw[0]);
                            DC_ELEMENT(BuildMapCell, rooms, call.ram, r[3].uw[0]) = r[13].uw[0];
                        }
                        else
                        {
                            r[3].ud[0] = 0x1d60000;
                            r[10].ud[0] = sx(0x1d5e468u + r[10].uw[0]);
                            r[3].ud[0] = sx((r[12].uw[0] << 2) + r[10].uw[0]);
                            DC_ELEMENT(BuildMapCell, rooms, call.ram, r[3].uw[0]) = r[13].uw[0];
                        }
                        r[3].ud[0] = 1;
                    }
                    r[9].ud[0] = sx(r[9].uw[0] + 0x1);
                L1c6994:
                    r[10].ud[0] = sd(r[9].ud[0]) < sd(r[7].ud[0]) ? 1 : 0;
                    if (r[10].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x1c68a8))
                        return;
                }
            L1c69a0:
                r[7].ud[0] = 4;
                if (r[6].ud[0] != r[7].ud[0])
                {
                    r[7].ud[0] = 2;
                    if (r[6].ud[0] != r[7].ud[0])
                    {
                        r[7].ud[0] = 8;
                        if (r[6].ud[0] != r[7].ud[0])
                        {
                            r[7].ud[0] = 1;
                            if (r[6].ud[0] != r[7].ud[0])
                            {
                                goto L1c6a00;
                            }
                            r[2].ud[0] = sx(r[2].uw[0] - 0x1);
                            goto L1c6a00;
                        }
                        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                        goto L1c6a00;
                    }
                    r[11].ud[0] = sx(r[11].uw[0] + 0x1);
                }
                else
                {
                    r[11].ud[0] = sx(r[11].uw[0] - 0x1);
                }
            L1c6a00:
                r[13].ud[0] = 0x3e7;
            }
        L1c6a04:
            if (r[3].ud[0] != 0)
                break;
            if (call.checkpoint(32, 0x1c65bc))
                return;
        }
        r[2].ud[0] = 0x1d50000;
        r[4].ud[0] = 0x1d56da0;
        r[2].ud[0] = 0x1d60000;
        r[5].ud[0] = 0x1d5e460;
        if (call.callGuest(8, 0x1c6130, 0x1c6a24)) // copyMapInfo
            return;
    L1c6a24:
        r[2].ud[0] = 1;
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1c61c0, 0x1c61e8, 0x1c677c, 0x1c68a8, 0x1c65bc, 0x1c6a24);

    // setUnderDungeonStart(): it calls rand, fptosi, printf.
    DC_FUNCTION(0x1c72a0, "setUnderDungeonStart__Fv", void, setUnderDungeonStart, ())
    {
        Frame<0x230> frame;
        int i = 0;
        for (int i2 = 0; turn(i2 < 120); i2++)
            *Pointer<uint32_t>((i2 << 2) + (frame + 0) + 80) = -1;
        int n;
        int n2;
        for (int i3 = 0; turn(i3 < 20); i3++)
        {
            for (int i4 = 0; turn(i4 < 20); i4++)
            {
                n = i4 + (((i3 << 2) + i3) << 2);
                if ((Member(BuildMapCell, flags, uint32_t((((((n << 3) + n) << 1) + n) << 2) + 0x1d56de8)) & 21) == 1 && i < 60)
                {
                    n2 = (i << 3) + (frame + 0);
                    *Pointer<uint32_t>(n2 + 80) = i4;
                    *Pointer<uint32_t>(n2 + 84) = i3;
                    i++;
                }
            }
        }
        int n3 = 1;
        int i5 = 0;
        while (turn(n3))
        {
            int fptosi2 = fptosi(Float(i) * Float(at_1046f8()) / 2.1474836e+09f);
            at_104698(0x29be60);
            int n4 = (fptosi2 << 3) + (frame + 0);
            int n5 = *Pointer<uint32_t>(n4 + 80);
            int n6 = *Pointer<uint32_t>(n4 + 84);
            int n7 = n6 - 1;
            int n8 = n5 + (((n7 << 2) + n7) << 2);
            if (!Member(BuildMapCell, flags, uint32_t((((((n8 << 3) + n8) << 1) + n8) << 2) + 0x1d56de8)))
            {
                int n9 = n5 + (((n6 << 2) + n6) << 2);
                int n10 = ((((n9 << 3) + n9) << 1) + n9) << 2;
                if ((Member(BuildMapCell, flags, uint32_t(n10 + 0x1d56e34)) & 5) == 1 && (Member(BuildMapCell, flags, uint32_t(n10 + 0x1d56d9c)) & 5) == 1)
                {
                    Member(BuildMapCell, flags, uint32_t(n10 + 0x1d56de8)) = 513;
                    Pointer<BuildMapCell>(n10 + 0x1d56da0)->kind = 36;
                    Member(BuildMapCell, word04, uint32_t(n10 + 0x1d56da4)) = 0;
                    n3 = 0;
                }
            }
            i5++;
            if (i5 >= 5000)
                n3 = 0;
        }
        if (n3)
            return;
        at_104698(0x29be70);
    }

    // setStair(): it calls rand, fptosi, printf.
    DC_FUNCTION(0x1c7530, "setStair__Fv", int, setStair, ())
    {
        Frame<0x200> frame;
        int i = 0;
        for (int i2 = 0; turn(i2 < 120); i2++)
            Pointer<SetStairFrame>(frame + 0)->cells[i2] = -1;
        int n;
        int n2;
        int n3;
        Pointer<SetStairFrame> setStairFrame;
        for (int i3 = 0; turn(i3 < 20); i3++)
        {
            for (int i4 = 0; turn(i4 < 20); i4++)
            {
                n = i4 + (((i3 << 2) + i3) << 2);
                if ((Member(BuildMapCell, flags, uint32_t((((((n << 3) + n) << 1) + n) << 2) + 0x1d56de8)) & 2) == 2)
                {
                    n2 = i3 - 1;
                    n3 = i4 + (((n2 << 2) + n2) << 2);
                    if (!Member(BuildMapCell, flags, uint32_t((((((n3 << 3) + n3) << 1) + n3) << 2) + 0x1d56de8)))
                    {
                        setStairFrame = Pointer<SetStairFrame>((i << 3) + (frame + 0));
                        setStairFrame->cells[0] = i4;
                        setStairFrame->cells[1] = i3;
                        i++;
                    }
                }
            }
        }
        int fptosi2 = fptosi(Float(i) * Float(at_1046f8()) / 2.1474836e+09f);
        int cells;
        int cells2;
        if (i <= 0)
        {
            at_104698(0x29be90);
            cells = 1;
            cells2 = 1;
        }
        else
        {
            Pointer<SetStairFrame> setStairFrame2((fptosi2 << 3) + (frame + 0));
            cells2 = setStairFrame2->cells[0];
            cells = setStairFrame2->cells[1];
        }
        int n4 = cells - 1;
        int n5 = cells2 + (((n4 << 2) + n4) << 2);
        int n6 = ((((n5 << 3) + n5) << 1) + n5) << 2;
        Member(BuildMapCell, flags, uint32_t(n6 + 0x1d56de8)) = 128;
        int n7 = cells2 + (((cells << 2) + cells) << 2);
        Pointer<BuildMapCell> buildMapCell((((((n7 << 3) + n7) << 1) + n7) << 2) + 0x1d56da0);
        Pointer<BuildMapCell>(n6 + 0x1d56da0)->kind = buildMapCell->kind;
        Element(BuildMapCell, rooms, uint32_t((buildMapCell->kind << 2) + (n6 + 0x1d56da8))) = 1;
        Member(BuildMapCell, word04, uint32_t(n6 + 0x1d56da4)) = 0;
        int i5 = 0;
        for (int i6 = 0; turn(i6 < 120); i6++)
            Pointer<SetStairFrame>(frame + 0)->cells[i6] = -1;
        int n8;
        int n9;
        int n10;
        Pointer<SetStairFrame> setStairFrame3;
        for (int i7 = 0; turn(i7 < 20); i7++)
        {
            for (int i8 = 0; turn(i8 < 20); i8++)
            {
                n8 = i8 + (((i7 << 2) + i7) << 2);
                if ((Member(BuildMapCell, flags, uint32_t((((((n8 << 3) + n8) << 1) + n8) << 2) + 0x1d56de8)) & 2) == 2)
                {
                    n9 = i7 + 1;
                    n10 = i8 + (((n9 << 2) + n9) << 2);
                    if (!Member(BuildMapCell, flags, uint32_t((((((n10 << 3) + n10) << 1) + n10) << 2) + 0x1d56de8)))
                    {
                        setStairFrame3 = Pointer<SetStairFrame>((i5 << 3) + (frame + 0));
                        setStairFrame3->cells[0] = i8;
                        setStairFrame3->cells[1] = i7;
                        i5++;
                    }
                }
            }
        }
        int fptosi3 = fptosi(Float(i5) * Float(at_1046f8()) / 2.1474836e+09f);
        int cells3;
        int cells4;
        if (i5 <= 0)
        {
            fptosi3 = at_104698(0x29beb0);
            cells3 = 1;
            cells4 = 1;
        }
        else
        {
            Pointer<SetStairFrame> setStairFrame4((fptosi3 << 3) + (frame + 0));
            cells4 = setStairFrame4->cells[0];
            cells3 = setStairFrame4->cells[1];
        }
        int n11 = cells3 + 1;
        int n12 = cells4 + (((n11 << 2) + n11) << 2);
        int n13 = ((((n12 << 3) + n12) << 1) + n12) << 2;
        Member(BuildMapCell, flags, uint32_t(n13 + 0x1d56de8)) = 256;
        int n14 = cells4 + (((cells3 << 2) + cells3) << 2);
        Pointer<BuildMapCell> buildMapCell2((((((n14 << 3) + n14) << 1) + n14) << 2) + 0x1d56da0);
        Pointer<BuildMapCell>(n13 + 0x1d56da0)->kind = buildMapCell2->kind;
        Element(BuildMapCell, rooms, uint32_t((buildMapCell2->kind << 2) + (n13 + 0x1d56da8))) = 1;
        Member(BuildMapCell, word04, uint32_t(n13 + 0x1d56da4)) = 2;
        return fptosi3;
    }

    // CDungeonMap::initTrapCircle(): a leaf (no calls).
    DC_FUNCTION(0x1c79b0, "initTrapCircle__11CDungeonMapFv", void, CDungeonMap_initTrapCircle, (int self))
    {
        int i = 0;
        for (;;)
        {
            if (i >= 3)
                return;
            loopTurned();
            Member(DngTrapCircle, active, uint32_t((i << 5) + self + 0x10ac0)) = 0;
            i++;
        }
    }

    // CDungeonMap::CheckTrapCircle(float *, float): it calls DistVector.
    DC_FUNCTION(0x1c79f0, "CheckTrapCircle__11CDungeonMapFPff", int, CDungeonMap_CheckTrapCircle, (int self, int a1, Float a2))
    {
        int i = 0;
        for (;;)
        {
            if (i >= 3)
                return 0;
            loopTurned();
            int n = (i << 5) + self;
            if (Member(DngTrapCircle, active, uint32_t(n + 0x10ac0)))
            {
                int n2 = n + 0x10ab0;
                if (DistVector2(n2, a1) < a2)
                    return n2;
            }
            i++;
        }
    }

    // CDungeonMap::SetupTrapCircle(float *): it calls sceVu0CopyVector, rand, fptosi.
    DC_FUNCTION(0x1c7ab0, "SetupTrapCircle__11CDungeonMapFPf", void, CDungeonMap_SetupTrapCircle, (int self, int a1))
    {
        int i = 0;
        int n;
        int n2;
        int n3;
        for (;;)
        {
            if (i >= 3)
                return;
            loopTurned();
            n = i << 5;
            n2 = n + self;
            n3 = n2 + 0x10ac0;
            if ((Member(DngTrapCircle, active, uint32_t(n3)) ^ 1) & 255)
                break;
            i++;
        }
        sceVu0CopyVector(n2 + 0x10ab0, a1);
        Member(DngTrapCircle, active, uint32_t(n3)) = 1;
        int fptosi2 = fptosi(10.0f * Float(at_1046f8()) / 2.1474836e+09f);
        int n4 = n + self + 0x10ac4;
        Member(DngTrapCircle, kind, uint32_t(n4)) = fptosi2;
        if (int(Member(DngTrapCircle, kind, uint32_t(n4))) >= 10)
            Member(DngTrapCircle, kind, uint32_t(n4)) = 9;
        Member(DngTrapCircle, angle, uint32_t(n + self + 0x10ac8)) = 0;
    }

    // CDungeonMap::DrawTrapCircle(): it calls sceVu0CopyVector, DistVector, CTextureManager::ReloadTexture,
    // CCharacter::TextureAnime, sinf, CCharacter::SetScale, CCharacter::SetPosition, CCharacter::Draw.
    DC_FUNCTION(0x1c7bd0, "DrawTrapCircle__11CDungeonMapFv", void, CDungeonMap_DrawTrapCircle, (Pointer<DngMap> self))
    {
        Frame<0x80> frame;
        int n = 0;
        sceVu0CopyVector(frame + 0x70, 0x1ea1d30);
        int i = 0;
        for (;;)
        {
            if (i >= 3)
                return;
            loopTurned();
            int n2 = i << 5;
            int n3 = n2 + self.address;
            if (Member(DngTrapCircle, active, uint32_t(n3 + 0x10ac0)))
            {
                int n4 = n3 + 0x10ab0;
                Float distVector2 = DistVector2(n4, frame + 0x70);
                if (distVector2 <= 160.0f * asFloat(self->viewLevel))
                {
                    if (!n)
                    {
                        n = 1;
                        CTextureManager_ReloadTexture(0x1c75870, 0, 71);
                        CCharacter_TextureAnime(0x1eb11d0, 71);
                    }
                    int n5 = n2 + self.address + 0x10ac8;
                    Float f = 1.0f + sinf(asFloat(Member(DngTrapCircle, angle, uint32_t(n5))));
                    Float f2 = 1.0f + sinf(asFloat(Member(DngTrapCircle, angle, uint32_t(n5)))) / 2.0f;
                    CCharacter_SetScale2(0x1eb11d0, f2, f, f2);
                    CCharacter_SetPosition(0x1eb11d0, n4);
                    CCharacter_Draw(0x1eb11d0);
                }
            }
            i++;
        }
    }

    // CDungeonMap::DistTrapCircle(): it calls sceVu0CopyVector, DistVector.
    DC_FUNCTION(0x1c7d80, "DistTrapCircle__11CDungeonMapFv", int, CDungeonMap_DistTrapCircle, (int self))
    {
        Frame<0x60> frame;
        sceVu0CopyVector(frame + 0x50, 0x1ea1d30);
        int i = 0;
        for (;;)
        {
            if (i >= 3)
                return 0;
            loopTurned();
            int n = (i << 5) + self;
            int n2 = n + 0x10ac0;
            if (Member(DngTrapCircle, active, uint32_t(n2)) == 1)
            {
                int n3 = n + 0x10ab0;
                if (DistVector2(n3, frame + 0x50) <= 5.0f)
                {
                    Member(DngTrapCircle, active, uint32_t(n2)) = 2;
                    return n3;
                }
            }
            i++;
        }
    }

    // CDungeonMap::StepTrapCircle(): a leaf (no calls).
    DC_FUNCTION(0x1c7e60, "StepTrapCircle__11CDungeonMapFv", void, CDungeonMap_StepTrapCircle, (int self))
    {
        int i = 0;
        for (;;)
        {
            if (i >= 3)
                return;
            loopTurned();
            int n = (i << 5) + self;
            int n2 = n + 0x10ac0;
            if (Member(DngTrapCircle, active, uint32_t(n2)) == 2)
            {
                int n3 = n + 0x10ac8;
                Float f = asFloat(Member(DngTrapCircle, angle, uint32_t(n3))) + asFloat(*Pointer<uint32_t>(0x2a1d98));
                Member(DngTrapCircle, angle, uint32_t(n3)) = f.bits;
                if (f >= asFloat(*Pointer<uint32_t>(0x2a1d9c)))
                    Member(DngTrapCircle, active, uint32_t(n2)) = 0;
            }
            i++;
        }
    }

    // CDungeonMap::CheckTreasureBox(float *, float): it calls DistVector.
    DC_FUNCTION(0x1c7ee0, "CheckTreasureBox__11CDungeonMapFPff", int, CDungeonMap_CheckTreasureBox, (Pointer<DngMap> self, int a1, Float a2))
    {
        int i = 0;
        for (;;)
        {
            if (i >= int(self->treasureBoxCount))
                return 1;
            loopTurned();
            int n = (i << 6) + self.address;
            if (Pointer<DngTreasureBox>(n + 46688)->used && DistVector2(n + 46704, a1) < a2)
                return 0;
            i++;
        }
    }

    // CDungeonMap::SetAtraBoll(float *, int): it calls sceVu0CopyVector, printf, exit.
    DC_FUNCTION(0x1c8080, "SetAtraBoll__11CDungeonMapFPfi", int, CDungeonMap_SetAtraBoll, (Pointer<DngMap> self, int a1, int a2))
    {
        int i, n = 0, n2, n3, atlaBallCount;
        sceVu0CopyVector(self.address + (self->atlaBallCount << 5) + 48256, a1);
        Member(DngAtlaBall, bob, uint32_t((self->atlaBallCount << 5) + self.address + 48280)) = 0;
        Member(DngAtlaBall, atlaNo, uint32_t((self->atlaBallCount << 5) + self.address + 48272)) = a2;
        Member(DngAtlaBall, active, uint32_t((self->atlaBallCount << 5) + self.address + 48276)) = 1;
        for (i = 0; turn(i < 48); i++)
        {
            if (Member(DngEvent, kind, uint32_t((((i << 2) + i) << 4) + self.address + 36184)) == 0xffffffff)
                goto L1;
        }
        at_104698(0x29bec0);
        game_exit2(-1);
        goto L2;
    L1:
        n = i;
    L2:
        n2 = ((n << 2) + n) << 4;
        n3 = n2 + self.address;
        Member(DngEvent, kind, uint32_t(n3 + 36184)) = 3;
        Member(DngEvent, word0C, uint32_t(n3 + 36188)) = 0;
        atlaBallCount = self->atlaBallCount;
        Member(DngEvent, index, uint32_t(n3 + 36216)) = atlaBallCount;
        sceVu0CopyVector(n3 + 36192, a1);
        Member(DngEvent, radius, uint32_t(n2 + self.address + 36212)) = Float(13.0f).bits;
        self->atlaBallCount++;
        return atlaBallCount;
    }

    // CDungeonMap::SetTreasureBox(float *, int, int, int): it calls sceVu0CopyVector, printf, exit, fptosi.
    DC_FUNCTION(0x1c8240, "SetTreasureBox__11CDungeonMapFPfiii", int, CDungeonMap_SetTreasureBox, (Pointer<DngMap> self, Pointer<FVector> a1, int a2, int a3, int a4))
    {
        int n, i, n2, n3, i2, n4 = 0, n5, n6, fptosi2, n7;
        n = -1;
        i = 0;
        for (;;)
        {
            if (i >= 24)
                goto L1;
            loopTurned();
            if (!Pointer<DngTreasureBox>((i << 6) + self.address + 46688)->used)
                break;
            i++;
        }
        n = i;
    L1:
        if (n == -1)
            return -1;
        n2 = n << 6;
        sceVu0CopyVector(self.address + n2 + 46704, a1.address);
        n3 = n2 + self.address;
        Pointer<DngTreasureBox>(n3 + 46688)->used = 1;
        Member(DngTreasureBox, angle, uint32_t(n3 + 46732)) = 0;
        Member(DngTreasureBox, type, uint32_t(n3 + 46728)) = a3;
        Member(DngTreasureBox, unit, uint32_t(n3 + 46720)) = a2;
        Member(DngTreasureBox, closed, uint32_t(n3 + 46724)) = 1;
        Member(DngTreasureBox, itemTrap, uint32_t(n3 + 46736)) = a4;
        for (i2 = 0; turn(i2 < 48); i2++)
        {
            if (Member(DngEvent, kind, uint32_t((((i2 << 2) + i2) << 4) + self.address + 36184)) == 0xffffffff)
                goto L2;
        }
        at_104698(0x29bec0);
        game_exit2(-1);
        goto L3;
    L2:
        n4 = i2;
    L3:
        n5 = ((n4 << 2) + n4) << 4;
        n6 = n5 + self.address;
        Member(DngEvent, kind, uint32_t(n6 + 36184)) = 2;
        Member(DngEvent, word0C, uint32_t(n6 + 36188)) = 0;
        Pointer<DngEvent>(n5 + self.address + 36176)->cellX = fptosi(asFloat(a1->x));
        fptosi2 = fptosi(asFloat(a1->z));
        n7 = n5 + self.address;
        Member(DngEvent, cellZ, uint32_t(n7 + 36180)) = fptosi2;
        Member(DngEvent, index, uint32_t(n7 + 36216)) = self->treasureBoxCount;
        if (a3 != 1)
        {
            if (!a3)
            {
                Member(DngEvent, posX, uint32_t(n7 + 36192)) = a1->x;
                Member(DngEvent, posY, uint32_t(n7 + 36196)) = a1->y;
                Member(DngEvent, posZ, uint32_t(n7 + 36200)) = (10.0f + asFloat(a1->z)).bits;
                Member(DngEvent, radius, uint32_t(n7 + 36212)) = Float(8.0f).bits;
            }
        }
        else
        {
            Member(DngEvent, posX, uint32_t(n7 + 36192)) = a1->x;
            Member(DngEvent, posY, uint32_t(n7 + 36196)) = a1->y;
            Member(DngEvent, posZ, uint32_t(n7 + 36200)) = (8.0f + asFloat(a1->z)).bits;
            Member(DngEvent, radius, uint32_t(n7 + 36212)) = Float(8.0f).bits;
        }
        self->treasureBoxCount++;
        return n4;
    }

    // CDungeonMap::SetMimicEvent(float, float, float, int, int): it calls printf, exit, sceVu0CopyVector.
    DC_FUNCTION(0x1c8bc0, "SetMimicEvent__11CDungeonMapFfffii", void, CDungeonMap_SetMimicEvent, (int self, Float a1, Float a2, Float a3, int a4, int a5))
    {
        Frame<0x80> frame;
        int n, i, i2, n2 = 0, n3, n4, n5, n6, n7, n8;
        Pointer<FVector>(frame + 0x70)->x = a1.bits;
        Member(FVector, y, frame + 0x74) = a2.bits;
        Member(FVector, z, frame + 0x78) = a3.bits;
        n = -1;
        i = 0;
        for (;;)
        {
            if (i >= 24)
                goto L1;
            loopTurned();
            if (!Pointer<DngTreasureBox>((i << 6) + self + 46688)->used)
                break;
            i++;
        }
        n = i;
    L1:
        if (n != -1)
        {
            for (i2 = 0; turn(i2 < 48); i2++)
            {
                if (Member(DngEvent, kind, uint32_t((((i2 << 2) + i2) << 4) + self + 36184)) == 0xffffffff)
                    goto L2;
            }
            at_104698(0x29bec0);
            game_exit2(-1);
            goto L3;
        L2:
            n2 = i2;
        L3:
            if (n2 != -1)
            {
                n3 = ((n2 << 2) + n2) << 4;
                n4 = n3 + self;
                Member(DngEvent, kind, uint32_t(n4 + 36184)) = 8;
                Member(DngEvent, word0C, uint32_t(n4 + 36188)) = 0;
                Member(DngEvent, index, uint32_t(n4 + 36216)) = n;
                n5 = n << 6;
                sceVu0CopyVector(self + n5 + 46704, frame + 0x70);
                n6 = n5 + self;
                Pointer<DngTreasureBox>(n6 + 46688)->used = 1;
                Member(DngTreasureBox, angle, uint32_t(n6 + 46732)) = 0;
                Member(DngTreasureBox, type, uint32_t(n6 + 46728)) = a5;
                Member(DngTreasureBox, unit, uint32_t(n6 + 46720)) = a4;
                Member(DngTreasureBox, closed, uint32_t(n6 + 46724)) = 1;
                if (a5 != 1)
                {
                    if (!a5)
                    {
                        n7 = n3 + self;
                        Member(DngEvent, posX, uint32_t(n7 + 36192)) = a1.bits;
                        Member(DngEvent, posY, uint32_t(n7 + 36196)) = a2.bits;
                        Member(DngEvent, posZ, uint32_t(n7 + 36200)) = (10.0f + a3).bits;
                        Member(DngEvent, radius, uint32_t(n7 + 36212)) = Float(8.0f).bits;
                    }
                }
                else
                {
                    n8 = n3 + self;
                    Member(DngEvent, posX, uint32_t(n8 + 36192)) = a1.bits;
                    Member(DngEvent, posY, uint32_t(n8 + 36196)) = a2.bits;
                    Member(DngEvent, posZ, uint32_t(n8 + 36200)) = (8.0f + a3).bits;
                    Member(DngEvent, radius, uint32_t(n8 + 36212)) = Float(8.0f).bits;
                }
            }
        }
    }

    // CDungeonMap::RsetMimicEvent(): a leaf (no calls).
    DC_FUNCTION(0x1c8e50, "RsetMimicEvent__11CDungeonMapFv", void, CDungeonMap_RsetMimicEvent, (int self))
    {
        int i = 0;
        for (;;)
        {
            if (i >= 48)
                return;
            loopTurned();
            int n = (((i << 2) + i) << 4) + self;
            int n2 = n + 36184;
            int kind = Member(DngEvent, kind, uint32_t(n2));
            if (kind != -1 && kind == 8)
            {
                Member(DngEvent, kind, uint32_t(n2)) = -1;
                Pointer<DngTreasureBox>((Member(DngEvent, index, uint32_t(n + 36216)) << 6) + self + 46688)->used = 0;
            }
            i++;
        }
    }

    // CDungeonMap::GetActiveIvent(CFrameVu1 *): it calls sceVu0CopyVector, fptosi, DistVector.
    DC_FUNCTION(0x1c8ed0, "GetActiveIvent__11CDungeonMapFP9CFrameVu1", int, CDungeonMap_GetActiveIvent, (int self, int a1))
    {
        Frame<0x50> frame;
        sceVu0CopyVector(frame + 0x40, a1 + 544);
        fptosi(Float(fptosi(80.0f + asFloat(Pointer<FVector>(frame + 0x40)->x))) / 160.0f);
        fptosi(Float(fptosi(80.0f + asFloat(Member(FVector, z, frame + 0x48)))) / 160.0f);
        int i = 0;
        for (;;)
        {
            if (i >= 48)
                return -1;
            loopTurned();
            int n = ((i << 2) + i) << 4;
            int n2 = n + self;
            if (Member(DngEvent, kind, uint32_t(n2 + 36184)) != 0xffffffff)
            {
                Float distVector2 = DistVector2(n2 + 36192, frame + 0x40);
                if (distVector2 <= asFloat(Member(DngEvent, radius, uint32_t(n + self + 36212))))
                    return i;
            }
            i++;
        }
    }

    // CDungeonMap::buildDummyModel(): it calls rand, fptosi, DistVector, sceVu0CopyVector.
    DC_FUNCTION(0x1c9020, "buildDummyModel__11CDungeonMapFv", void, CDungeonMap_buildDummyModel, (Pointer<DngMap> self))
    {
        Frame<0x90> frame;
        int i, i2, n, n2, fptosi2, n3, i3, i4, n4, i5;
        int i6, n5, i7, i8, n6, i9, i10, i11, dummyCount;
        i = 0;
        i2 = 0;
        self->dummyCount = 0;
        for (;;)
        {
            if (i >= 8)
                return;
            loopTurned();
            n = fptosi(21.0f * Float(at_1046f8()) / 2.1474836e+09f) - 1;
            n2 = fptosi(21.0f * Float(at_1046f8()) / 2.1474836e+09f) - 1;
            fptosi2 = fptosi(3.0f * Float(at_1046f8()) / 2.1474836e+09f);
            n3 = -1;
            if (fptosi2 == 2)
            {
                n3 = 2;
                for (i3 = 0; turn(i3 < 3); i3++)
                {
                    for (i4 = 0; turn(i4 < 3); i4++)
                    {
                        n4 = i3 + n2;
                        if (Pointer<DngCell>(((n + (i4 + (((n4 << 2) + n4) << 2))) << 4) + self.address + 40016)->part != 0xffffffff)
                            n3 = -1;
                    }
                }
                if (n3 != -1)
                {
                    Pointer<FVector>(frame + 0x70)->x = (240.0f + 160.0f * Float(n)).bits;
                    Member(FVector, y, frame + 0x74) = 0;
                    Member(FVector, z, frame + 0x78) = (240.0f + 160.0f * Float(n2)).bits;
                    Member(FVector, w, frame + 0x7c) = Float(1.0f).bits;
                }
            }
            else if (fptosi2 != 1)
            {
                if (!fptosi2)
                {
                    n3 = 0;
                    for (i5 = 0; turn(i5 < 2); i5++)
                    {
                        for (i6 = 0; turn(i6 < 2); i6++)
                        {
                            n5 = i5 + n2;
                            if (Pointer<DngCell>(((n + (i6 + (((n5 << 2) + n5) << 2))) << 4) + self.address + 40016)->part != 0xffffffff)
                                n3 = -1;
                        }
                    }
                    if (n3 != -1)
                    {
                        Pointer<FVector>(frame + 0x70)->x = (80.0f + 160.0f * Float(n)).bits;
                        Member(FVector, y, frame + 0x74) = 0;
                        Member(FVector, z, frame + 0x78) = (80.0f + 160.0f * Float(n2)).bits;
                        Member(FVector, w, frame + 0x7c) = Float(1.0f).bits;
                    }
                }
            }
            else
            {
                n3 = 1;
                for (i7 = 0; turn(i7 < 2); i7++)
                {
                    for (i8 = 0; turn(i8 < 2); i8++)
                    {
                        n6 = i7 + n2;
                        if (Pointer<DngCell>(((n + (i8 + (((n6 << 2) + n6) << 2))) << 4) + self.address + 40016)->part != 0xffffffff)
                            n3 = -1;
                    }
                }
                if (n3 != -1)
                {
                    Pointer<FVector>(frame + 0x70)->x = (160.0f + 160.0f * Float(n)).bits;
                    Member(FVector, y, frame + 0x74) = 0;
                    Member(FVector, z, frame + 0x78) = (160.0f + 160.0f * Float(n2)).bits;
                    Member(FVector, w, frame + 0x7c) = Float(1.0f).bits;
                }
            }
            if (n3 != -1)
            {
                i9 = 0;
                for (;;)
                {
                    if (i9 >= i)
                        goto L1;
                    loopTurned();
                    if (DistVector2(frame + 0x70, self.address + (i9 << 4) + 960) < 40.0f * Float(n3))
                        break;
                    i9++;
                }
                n3 = -1;
            L1:
                for (i10 = 0; turn(i10 < 20); i10++)
                {
                    for (i11 = 0; turn(i11 < 20); i11++)
                    {
                        if (Pointer<DngCell>(((i11 + (((i10 << 2) + i10) << 2)) << 4) + self.address + 40016)->part == 40)
                        {
                            Pointer<FVector>(frame + 0x80)->x = (80.0f + 160.0f * Float(i11)).bits;
                            Member(FVector, y, frame + 0x84) = 0;
                            Member(FVector, z, frame + 0x88) = (80.0f + 160.0f * Float(i10)).bits;
                            Member(FVector, w, frame + 0x8c) = Float(1.0f).bits;
                            if (DistVector2(frame + 0x80, frame + 0x70) < 160.0f * Float(n3 + 2))
                            {
                                i10 = 21;
                                i11 = 21;
                                n3 = -1;
                            }
                        }
                    }
                }
                if (n3 != -1)
                {
                    dummyCount = self->dummyCount;
                    if (dummyCount < 8)
                    {
                        sceVu0CopyVector(self.address + (dummyCount << 4) + 960, frame + 0x70);
                        self->dummyKinds[int(self->dummyCount)] = n3;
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
        int i = 0;
        for (;;)
        {
            if (i >= 20)
                return;
            loopTurned();
            int n = (((i << 2) + i) << 6) + self;
            Pointer<DngCell>(n + 40320)->part = 44;
            Member(DngCell, word04, uint32_t(n + 40324)) = 0;
            i++;
        }
    }

    // CDungeonMap::CreatPartsList(int *, int, int, int): a leaf (no calls).
    DC_FUNCTION(0x1ca290, "CreatPartsList__11CDungeonMapFPiiii", int, CDungeonMap_CreatPartsList, (int self, int a1, int a2, int a3, int a4))
    {
        Frame<0x20> frame;
        int i, n, i2, i3, part, n2, n3, i4, n4, n5;
        int n6;
        Quad quad;
        Pointer<CreatPartsListFrame> creatPartsListFrame;
        i = 0;
        n = frame + 0;
        quad = *Pointer<Quad>(0x27a080);
        *Pointer<Quad>(n) = *Pointer<Quad>(0x27a070);
        *Pointer<Quad>(n + 16) = quad;
        i2 = 1;
        for (;;)
        {
            if (i2 >= 15)
                return i;
            loopTurned();
            i3 = 1;
            for (;;)
            {
                if (i3 >= 15)
                    goto L1;
                loopTurned();
                if (a4 != -1)
                {
                    part = Pointer<DngCell>(((i3 + (((i2 << 2) + i2) << 2)) << 4) + self + 40016)->part;
                    if (part >= a3 && a4 >= part)
                    {
                        n2 = a1 + (i << 3);
                        *Pointer<uint32_t>(n2) = i3;
                        *Pointer<uint32_t>(n2 + 4) = i2;
                        i++;
                        if (i >= a2 - 1)
                            goto L2;
                    }
                }
                else
                {
                    n3 = 1;
                    for (i4 = 0; turn(i4 < 4); i4++)
                    {
                        creatPartsListFrame = Pointer<CreatPartsListFrame>((i4 << 3) + (frame + 0));
                        n4 = i2 + creatPartsListFrame->sides[1];
                        n5 = creatPartsListFrame->sides[0] + (i3 + (((n4 << 2) + n4) << 2));
                        if (Pointer<DngCell>((n5 << 4) + self + 40016)->part != 0xffffffff && (Member(BuildMapCell, flags, uint32_t((((((n5 << 3) + n5) << 1) + n5) << 2) + 0x1d56de8)) & 1024) == 1024)
                            n3 = 0;
                    }
                    if (Pointer<DngCell>(((i3 + (((i2 << 2) + i2) << 2)) << 4) + self + 40016)->part == a3 && n3)
                    {
                        n6 = a1 + (i << 3);
                        *Pointer<uint32_t>(n6) = i3;
                        *Pointer<uint32_t>(n6 + 4) = i2;
                        i++;
                        if (i >= a2 - 1)
                            break;
                    }
                }
                i3++;
            }
            i2 = 16;
            goto L1;
        L2:
            i2 = 16;
        L1:
            i2++;
        }
    }

    // CDungeonEventMan::SearchItemEventHold(int): a leaf (no calls).
    DC_FUNCTION(0x1cca60, "SearchItemEventHold__16CDungeonEventManFi", void, CDungeonEventMan_SearchItemEventHold, (int self, int a1))
    {
        int i = 0;
        int used;
        for (;;)
        {
            if (i >= 96)
                return;
            loopTurned();
            int n = i << 6;
            int n2 = n + self;
            Pointer<CDungeonEvent> event(Pointer<CDungeonEventData>(n2 + 4096)->event);
            if (event)
                used = Member(CDungeonEventData, used, uint32_t(n2 + 4152));
            else
                used = 0;
            if (used && a1 == event->word20)
                Member(CDungeonEventData, word30, uint32_t(n + self + 4144)) = 0;
            i++;
        }
    }

    // CDungeonEventMan::GetDataNum(): a leaf (no calls).
    DC_FUNCTION(0x1ccad0, "GetDataNum__16CDungeonEventManFv", int, CDungeonEventMan_GetDataNum, (int self))
    {
        int i = 0;
        int i2 = 0;
        int used;
        for (;;)
        {
            if (i2 >= 96)
                return i;
            loopTurned();
            int n = (i2 << 6) + self;
            if (Pointer<CDungeonEventData>(n + 4096)->event)
                used = Member(CDungeonEventData, used, uint32_t(n + 4152));
            else
                used = 0;
            if (!used)
                i++;
            i2++;
        }
    }

    // CDungeonEventMan::SearchDataSlot(): a leaf (no calls).
    DC_FUNCTION(0x1ccb30, "SearchDataSlot__16CDungeonEventManFv", int, CDungeonEventMan_SearchDataSlot, (int self))
    {
        int i = 0;
        int used;
        for (;;)
        {
            if (i >= 96)
                return 0;
            loopTurned();
            int n = i << 6;
            int n2 = n + self;
            if (Pointer<CDungeonEventData>(n2 + 4096)->event)
                used = Member(CDungeonEventData, used, uint32_t(n2 + 4152));
            else
                used = 0;
            if (!used)
                return self + n + 4096;
            i++;
        }
    }

    // CDungeonEventMan::SearchDataSlotPos(float *): it calls CDungeonEventData::CheckSwitch, DistVector,
    // CDungeonEventMan::CheckCollisionDataHit.
    DC_FUNCTION(0x1cccd0, "SearchDataSlotPos__16CDungeonEventManFPf", int, CDungeonEventMan_SearchDataSlotPos, (int self, int a1))
    {
        int i = 0;
        for (;;)
        {
            if (i >= 96)
                return 0;
            loopTurned();
            int n = self + (i << 6);
            Pointer<CDungeonEventData> dungeonEventData(n + 4096);
            if (CDungeonEventData_CheckSwitch(dungeonEventData))
            {
                if (DistVector2(n + 4112, a1) <= asFloat(Pointer<CDungeonEvent>(Pointer<CDungeonEventData>(n + 4096)->event)->radius) && Pointer<CDungeonEvent>(dungeonEventData->event)->hitKind == 0xffffffff)
                    return dungeonEventData.address;
                int collisionDataHit = CDungeonEventMan_CheckCollisionDataHit(self, i);
                if (collisionDataHit)
                    return collisionDataHit;
            }
            i++;
        }
    }

    // CDungeonEventMan::SearchDataSlotPos2(float *): it calls sceVu0CopyVector, CDungeonEventData::CheckSwitch,
    // DistVector.
    DC_FUNCTION(0x1ccde0, "SearchDataSlotPos2__16CDungeonEventManFPf", int, CDungeonEventMan_SearchDataSlotPos2, (int self, int a1))
    {
        Frame<0x90> frame;
        sceVu0CopyVector(frame + 0x80, a1);
        int n = frame + 0x84;
        Float y = asFloat(Member(FVector, y, uint32_t(n)));
        Member(FVector, y, uint32_t(n)) = 0;
        int i = 0;
        for (;;)
        {
            if (i >= 96)
                return 0;
            loopTurned();
            int n2 = i << 6;
            int n3 = self + n2;
            int n4 = n3 + 4096;
            if (CDungeonEventData_CheckSwitch(n4))
            {
                sceVu0CopyVector(frame + 0x70, n3 + 4112);
                int n5 = frame + 0x74;
                Float f = y - asFloat(Member(FVector, y, uint32_t(n5)));
                if (f < 0.0f)
                    f = -f;
                if (f < 40.0f)
                {
                    Member(FVector, y, uint32_t(n5)) = 0;
                    if (DistVector2(frame + 0x70, frame + 0x80) <= 10.0f + asFloat(Pointer<CDungeonEvent>(Pointer<CDungeonEventData>(n2 + self + 4096)->event)->radius))
                        return n4;
                }
            }
            i++;
        }
    }

    // CDungeonEventMan::SetupEvent(CDungeonMap *, int): it calls CDungeonEventMan::SearchPartsID,
    // CDungeonEventMan::SearchDataSlot, printf, CDungeonEventData::Set, CFrame::SetRotation, CFrame::GetLWMatrix,
    // atan2f, CFrame::SetPosition and others.
    DC_FUNCTION(0x1ccf40, "SetupEvent__16CDungeonEventManFP11CDungeonMapi", void, CDungeonEventMan_SetupEvent, (int self, int a1, int a2))
    {
        Frame<0x140> frame;
        int i, n, i2, mainTurns, i3, i4, n2, i5, part2, mainTurns2;
        Pointer<CDungeonEvent> partsID, partsID2;
        Pointer<CDungeonEventData> dataSlot, dataSlot2;
        Pointer<CDungeonParts> dungeonParts;
        Float subTurns, f, f2, f3;
        Pointer<DngCell> dngCell;
        uint32_t part;
        *Pointer<Quad>(frame + 0xb0) = *Pointer<Quad>(0x27a0a0);
        if (a2 != 1)
        {
            i = 0;
            for (;;)
            {
                n = ((((i << 3) - i) << 2) + i) << 4;
                if (!Pointer<CDungeonParts>(n + a1)->subFrames[292])
                    return;
                loopTurned();
                for (i2 = 0; turn(i2 < 64); i2++)
                {
                    partsID = Pointer<CDungeonEvent>(CDungeonEventMan_SearchPartsID(self, i2, i));
                    if (partsID)
                    {
                        dataSlot = Pointer<CDungeonEventData>(CDungeonEventMan_SearchDataSlot(self));
                        CDungeonEventData_Set(dataSlot, partsID);
                        dungeonParts = Pointer<CDungeonParts>(n + a1);
                        subTurns = asFloat(dungeonParts->subTurns[292]);
                        if (i == -1)
                            mainTurns = 0;
                        else
                            mainTurns = int16_t(Member(CDungeonParts, mainTurns, uint32_t(dungeonParts.address + 1184)));
                        f = subTurns + Float(mainTurns);
                        if (f > 3.0f)
                            f -= 3.0f;
                        if (3.0f == f)
                            f = -1.0f;
                        CFrame_SetRotation(partsID->frame, 0.0f, asFloat(*Pointer<uint32_t>(0x2a18a0)) * (-90.0f * f) / 180.0f, 0.0f);
                        CFrame_GetLWMatrix(partsID->markerFrame, frame + 0x100);
                        dataSlot->rot.x = 0;
                        dataSlot->rot.y = atan2f(asFloat(Member(FMatrix, m20, frame + 0x120)), asFloat(Member(FMatrix, m22, frame + 0x128))).bits;
                        dataSlot->rot.z = 0;
                        dataSlot->rot.w = Float(1.0f).bits;
                        CFrame_GetWorldPosition(partsID->markerFrame, dataSlot.address + 16, frame + 0xb0);
                    }
                }
                i++;
            }
        }
        i3 = 0;
        for (;;)
        {
            if (i3 >= 16)
                return;
            loopTurned();
            for (i4 = 0; turn(i4 < 16); i4++)
            {
                n2 = (i4 + (((i3 << 2) + i3) << 2)) << 4;
                dngCell = Pointer<DngCell>(n2 + a1 + 40016);
                part = dngCell->part;
                if (part != 0xffffffff)
                {
                    for (i5 = 0; turn(i5 < 64); i5++)
                    {
                        partsID2 = Pointer<CDungeonEvent>(CDungeonEventMan_SearchPartsID(self, i5, part));
                        if (partsID2)
                        {
                            dataSlot2 = Pointer<CDungeonEventData>(CDungeonEventMan_SearchDataSlot(self));
                            if (!dataSlot2)
                                goto L1;
                            CDungeonEventData_Set(dataSlot2, partsID2);
                            f2 = Float(int(Member(DngCell, word04, uint32_t(n2 + a1 + 40020))));
                            part2 = dngCell->part;
                            if (part2 == -1)
                                mainTurns2 = 0;
                            else
                                mainTurns2 = int16_t(Member(CDungeonParts, mainTurns, uint32_t((((((part2 << 3) - part2) << 2) + part2) << 4) + a1 + 1184)));
                            f3 = f2 + Float(mainTurns2);
                            if (f3 > 3.0f)
                                f3 -= 3.0f;
                            if (3.0f == f3)
                                f3 = -1.0f;
                            CFrame_SetRotation(partsID2->frame, 0.0f, asFloat(*Pointer<uint32_t>(0x2a18a0)) * (-90.0f * f3) / 180.0f, 0.0f);
                            CFrame_GetLWMatrix(partsID2->markerFrame, frame + 0xc0);
                            dataSlot2->rot.x = 0;
                            dataSlot2->rot.y = atan2f(asFloat(Member(FMatrix, m20, frame + 0xe0)), asFloat(Member(FMatrix, m22, frame + 0xe8))).bits;
                            dataSlot2->rot.z = 0;
                            dataSlot2->rot.w = Float(1.0f).bits;
                            CFrame_SetPosition2(partsID2->frame, 160.0f * Float(i4), 0.0f, 160.0f * Float(i3));
                            CFrame_GetWorldPosition(partsID2->markerFrame, dataSlot2.address + 16, frame + 0xb0);
                        }
                    }
                }
            }
            i3++;
        }
    L1:
        at_104698(0x29bfb0);
        while (turn(true))
        {
        }
    }
}
