// The dungeon's play (MoveChara): the pad, the main character's move, the camera, the traps, the deaths, the map
// jumps, the floor's script. Its words left guest RAM for the native world (world.h).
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
        uint64_t sb(uint8_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(v))); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
    }

    // void MoveChara(): one frame of the dungeon's play (its mode: dunMode): the pad (the menu, the map, the lock-on,
    // the eye camera, the character change), the main character's move by the sticks (the follow camera's angle and
    // height), its collisions (CDungeonMap, PickUpNearPoly), the traps and heal zones, the items in use, the deaths
    // (DeadMes, AllDeadMes), the map jumps (MapJump) and the floor's script (BtSystemScriptLoad, Run, After), the
    // fades, the sounds. Its words left guest RAM for the native world (world.h: dun..., btBoxIndex, mesWinRemake...).
    // It loads the floor's script, which waits: DC_OVERLAY_WAITS.
    DC_OVERLAY_ROUTINE(dun, 0x1db08a0, "MoveChara__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0xa0}, {23, 0x90}, {22, 0x80}, {21, 0x70},
                                                                    {20, 0x60}, {19, 0x50}, {18, 0x40}, {17, 0x30},
                                                                    {16, 0x20}};
        switch (call.from)
        {
        case 0x1db0930: goto L1db0930;
        case 0x1db0960: goto L1db0960;
        case 0x1db0974: goto L1db0974;
        case 0x1db0980: goto L1db0980;
        case 0x1db09a4: goto L1db09a4;
        case 0x1db09bc: goto L1db09bc;
        case 0x1db09d0: goto L1db09d0;
        case 0x1db09e4: goto L1db09e4;
        case 0x1db0a10: goto L1db0a10;
        case 0x1db0a1c: goto L1db0a1c;
        case 0x1db0a30: goto L1db0a30;
        case 0x1db0a44: goto L1db0a44;
        case 0x1db0a58: goto L1db0a58;
        case 0x1db0a64: goto L1db0a64;
        case 0x1db0a70: goto L1db0a70;
        case 0x1db0a80: goto L1db0a80;
        case 0x1db0a90: goto L1db0a90;
        case 0x1db0aa0: goto L1db0aa0;
        case 0x1db0aac: goto L1db0aac;
        case 0x1db0abc: goto L1db0abc;
        case 0x1db0ac8: goto L1db0ac8;
        case 0x1db0adc: goto L1db0adc;
        case 0x1db0ae8: goto L1db0ae8;
        case 0x1db0af8: goto L1db0af8;
        case 0x1db0b08: goto L1db0b08;
        case 0x1db0b18: goto L1db0b18;
        case 0x1db0b24: goto L1db0b24;
        case 0x1db0b34: goto L1db0b34;
        case 0x1db0b40: goto L1db0b40;
        case 0x1db0b70: goto L1db0b70;
        case 0x1db0b98: goto L1db0b98;
        case 0x1db0bc8: goto L1db0bc8;
        case 0x1db0de8: goto L1db0de8;
        case 0x1db0e14: goto L1db0e14;
        case 0x1db0e2c: goto L1db0e2c;
        case 0x1db0e4c: goto L1db0e4c;
        case 0x1db0e60: goto L1db0e60;
        case 0x1db0e7c: goto L1db0e7c;
        case 0x1db0e88: goto L1db0e88;
        case 0x1db0e98: goto L1db0e98;
        case 0x1db0ea8: goto L1db0ea8;
        case 0x1db0eb8: goto L1db0eb8;
        case 0x1db0ec4: goto L1db0ec4;
        case 0x1db0ed4: goto L1db0ed4;
        case 0x1db0ee0: goto L1db0ee0;
        case 0x1db0ef8: goto L1db0ef8;
        case 0x1db0f04: goto L1db0f04;
        case 0x1db0f14: goto L1db0f14;
        case 0x1db0f24: goto L1db0f24;
        case 0x1db0f34: goto L1db0f34;
        case 0x1db0f40: goto L1db0f40;
        case 0x1db0f50: goto L1db0f50;
        case 0x1db0f5c: goto L1db0f5c;
        case 0x1db0f74: goto L1db0f74;
        case 0x1db0fa4: goto L1db0fa4;
        case 0x1db0fe8: goto L1db0fe8;
        case 0x1db0ff4: goto L1db0ff4;
        case 0x1db1004: goto L1db1004;
        case 0x1db1014: goto L1db1014;
        case 0x1db1024: goto L1db1024;
        case 0x1db1030: goto L1db1030;
        case 0x1db1040: goto L1db1040;
        case 0x1db104c: goto L1db104c;
        case 0x1db1060: goto L1db1060;
        case 0x1db106c: goto L1db106c;
        case 0x1db107c: goto L1db107c;
        case 0x1db108c: goto L1db108c;
        case 0x1db109c: goto L1db109c;
        case 0x1db10a8: goto L1db10a8;
        case 0x1db10b8: goto L1db10b8;
        case 0x1db10c4: goto L1db10c4;
        case 0x1db10dc: goto L1db10dc;
        case 0x1db10f8: goto L1db10f8;
        case 0x1db1144: goto L1db1144;
        case 0x1db1160: goto L1db1160;
        case 0x1db117c: goto L1db117c;
        case 0x1db1240: goto L1db1240;
        case 0x1db125c: goto L1db125c;
        case 0x1db1278: goto L1db1278;
        case 0x1db1324: goto L1db1324;
        case 0x1db1340: goto L1db1340;
        case 0x1db13a4: goto L1db13a4;
        case 0x1db13b4: goto L1db13b4;
        case 0x1db13d0: goto L1db13d0;
        case 0x1db13f8: goto L1db13f8;
        case 0x1db14b0: goto L1db14b0;
        case 0x1db1528: goto L1db1528;
        case 0x1db1544: goto L1db1544;
        case 0x1db1578: goto L1db1578;
        case 0x1db159c: goto L1db159c;
        case 0x1db15d0: goto L1db15d0;
        case 0x1db15ec: goto L1db15ec;
        case 0x1db1634: goto L1db1634;
        case 0x1db1650: goto L1db1650;
        case 0x1db1698: goto L1db1698;
        case 0x1db16c0: goto L1db16c0;
        case 0x1db16d0: goto L1db16d0;
        case 0x1db16dc: goto L1db16dc;
        case 0x1db16ec: goto L1db16ec;
        case 0x1db16f8: goto L1db16f8;
        case 0x1db1708: goto L1db1708;
        case 0x1db173c: goto L1db173c;
        case 0x1db1758: goto L1db1758;
        case 0x1db176c: goto L1db176c;
        case 0x1db17bc: goto L1db17bc;
        case 0x1db17d4: goto L1db17d4;
        case 0x1db17f4: goto L1db17f4;
        case 0x1db180c: goto L1db180c;
        case 0x1db181c: goto L1db181c;
        case 0x1db18ac: goto L1db18ac;
        case 0x1db18d4: goto L1db18d4;
        case 0x1db18f4: goto L1db18f4;
        case 0x1db192c: goto L1db192c;
        case 0x1db1948: goto L1db1948;
        case 0x1db1960: goto L1db1960;
        case 0x1db199c: goto L1db199c;
        case 0x1db1b58: goto L1db1b58;
        case 0x1db1b68: goto L1db1b68;
        case 0x1db1b84: goto L1db1b84;
        case 0x1db1b98: goto L1db1b98;
        case 0x1db1cec: goto L1db1cec;
        case 0x1db1dac: goto L1db1dac;
        case 0x1db1dbc: goto L1db1dbc;
        case 0x1db1dd8: goto L1db1dd8;
        case 0x1db1dfc: goto L1db1dfc;
        case 0x1db1e20: goto L1db1e20;
        case 0x1db1e58: goto L1db1e58;
        case 0x1db1e7c: goto L1db1e7c;
        case 0x1db1ed0: goto L1db1ed0;
        case 0x1db1eec: goto L1db1eec;
        case 0x1db1f00: goto L1db1f00;
        case 0x1db1f20: goto L1db1f20;
        case 0x1db1f38: goto L1db1f38;
        case 0x1db1f4c: goto L1db1f4c;
        case 0x1db1f60: goto L1db1f60;
        case 0x1db1f8c: goto L1db1f8c;
        case 0x1db1fb8: goto L1db1fb8;
        case 0x1db1fd8: goto L1db1fd8;
        case 0x1db2014: goto L1db2014;
        case 0x1db2044: goto L1db2044;
        case 0x1db2028: goto L1db2028;
        case 0x1db2034: goto L1db2034;
        case 0x1db2054: goto L1db2054;
        case 0x1db2074: goto L1db2074;
        case 0x1db207c: goto L1db207c;
        case 0x1db2088: goto L1db2088;
        case 0x1db20a0: goto L1db20a0;
        case 0x1db20bc: goto L1db20bc;
        case 0x1db20dc: goto L1db20dc;
        case 0x1db20e4: goto L1db20e4;
        case 0x1db2114: goto L1db2114;
        case 0x1db21ac: goto L1db21ac;
        case 0x1db21bc: goto L1db21bc;
        case 0x1db21d0: goto L1db21d0;
        case 0x1db21e4: goto L1db21e4;
        case 0x1db221c: goto L1db221c;
        case 0x1db2274: goto L1db2274;
        case 0x1db2290: goto L1db2290;
        case 0x1db22c8: goto L1db22c8;
        case 0x1db2300: goto L1db2300;
        case 0x1db2384: goto L1db2384;
        case 0x1db239c: goto L1db239c;
        case 0x1db23e4: goto L1db23e4;
        case 0x1db23f8: goto L1db23f8;
        case 0x1db2440: goto L1db2440;
        case 0x1db245c: goto L1db245c;
        case 0x1db24bc: goto L1db24bc;
        case 0x1db24d0: goto L1db24d0;
        case 0x1db24f0: goto L1db24f0;
        case 0x1db2584: goto L1db2584;
        case 0x1db26a8: goto L1db26a8;
        case 0x1db26bc: goto L1db26bc;
        case 0x1db26d0: goto L1db26d0;
        case 0x1db2730: goto L1db2730;
        case 0x1db2774: goto L1db2774;
        case 0x1db27a0: goto L1db27a0;
        case 0x1db2804: goto L1db2804;
        case 0x1db2820: goto L1db2820;
        case 0x1db2914: goto L1db2914;
        case 0x1db2924: goto L1db2924;
        case 0x1db2934: goto L1db2934;
        case 0x1db2944: goto L1db2944;
        case 0x1db2954: goto L1db2954;
        case 0x1db2964: goto L1db2964;
        case 0x1db291c: goto L1db291c;
        case 0x1db292c: goto L1db292c;
        case 0x1db293c: goto L1db293c;
        case 0x1db294c: goto L1db294c;
        case 0x1db295c: goto L1db295c;
        case 0x1db297c: goto L1db297c;
        case 0x1db2998: goto L1db2998;
        case 0x1db29b4: goto L1db29b4;
        case 0x1db29f8: goto L1db29f8;
        case 0x1db2a08: goto L1db2a08;
        case 0x1db2a24: goto L1db2a24;
        case 0x1db2a34: goto L1db2a34;
        case 0x1db2a50: goto L1db2a50;
        case 0x1db2a60: goto L1db2a60;
        case 0x1db2a00: goto L1db2a00;
        case 0x1db2a1c: goto L1db2a1c;
        case 0x1db2a2c: goto L1db2a2c;
        case 0x1db2a48: goto L1db2a48;
        case 0x1db2a58: goto L1db2a58;
        case 0x1db2a7c: goto L1db2a7c;
        case 0x1db2a9c: goto L1db2a9c;
        case 0x1db2abc: goto L1db2abc;
        case 0x1db2ad4: goto L1db2ad4;
        case 0x1db2b58: goto L1db2b58;
        case 0x1db2bbc: goto L1db2bbc;
        case 0x1db2bd4: goto L1db2bd4;
        case 0x1db2c04: goto L1db2c04;
        case 0x1db2c64: goto L1db2c64;
        case 0x1db2c78: goto L1db2c78;
        case 0x1db2d0c: goto L1db2d0c;
        case 0x1db2d24: goto L1db2d24;
        case 0x1db2d7c: goto L1db2d7c;
        case 0x1db2d90: goto L1db2d90;
        case 0x1db2db8: goto L1db2db8;
        case 0x1db2e38: goto L1db2e38;
        case 0x1db2e68: goto L1db2e68;
        case 0x1db2e78: goto L1db2e78;
        case 0x1db2ed8: goto L1db2ed8;
        case 0x1db2f1c: goto L1db2f1c;
        case 0x1db2f30: goto L1db2f30;
        case 0x1db2fe4: goto L1db2fe4;
        case 0x1db3068: goto L1db3068;
        case 0x1db3080: goto L1db3080;
        case 0x1db30f8: goto L1db30f8;
        case 0x1db3108: goto L1db3108;
        case 0x1db311c: goto L1db311c;
        case 0x1db3130: goto L1db3130;
        case 0x1db3170: goto L1db3170;
        case 0x1db3178: goto L1db3178;
        case 0x1db3368: goto L1db3368;
        case 0x1db3464: goto L1db3464;
        case 0x1db34ec: goto L1db34ec;
        case 0x1db353c: goto L1db353c;
        case 0x1db367c: goto L1db367c;
        case 0x1db3734: goto L1db3734;
        case 0x1db37e0: goto L1db37e0;
        case 0x1db37f8: goto L1db37f8;
        case 0x1db3868: goto L1db3868;
        case 0x1db3878: goto L1db3878;
        case 0x1db389c: goto L1db389c;
        case 0x1db379c: goto L1db379c;
        case 0x1db3920: goto L1db3920;
        case 0x1db3944: goto L1db3944;
        case 0x1db38e0: goto L1db38e0;
        case 0x1db3978: goto L1db3978;
        case 0x1db3994: goto L1db3994;
        case 0x1db39b4: goto L1db39b4;
        case 0x1db39f4: goto L1db39f4;
        case 0x1db3a14: goto L1db3a14;
        case 0x1db3a2c: goto L1db3a2c;
        case 0x1db3a80: goto L1db3a80;
        case 0x1db3aa0: goto L1db3aa0;
        case 0x1db3b14: goto L1db3b14;
        case 0x1db3d14: goto L1db3d14;
        case 0x1db3d4c: goto L1db3d4c;
        case 0x1db3d70: goto L1db3d70;
        case 0x1db3b88: goto L1db3b88;
        case 0x1db3b7c: goto L1db3b7c;
        case 0x1db3de8: goto L1db3de8;
        case 0x1db3e0c: goto L1db3e0c;
        case 0x1db3da8: goto L1db3da8;
        case 0x1db3e40: goto L1db3e40;
        case 0x1db3e60: goto L1db3e60;
        case 0x1db3ea0: goto L1db3ea0;
        case 0x1db3ec0: goto L1db3ec0;
        case 0x1db3ed8: goto L1db3ed8;
        case 0x1db3f2c: goto L1db3f2c;
        case 0x1db3f4c: goto L1db3f4c;
        case 0x1db400c: goto L1db400c;
        case 0x1db4020: goto L1db4020;
        case 0x1db4038: goto L1db4038;
        case 0x1db40a0: goto L1db40a0;
        case 0x1db4110: goto L1db4110;
        case 0x1db4138: goto L1db4138;
        case 0x1db4140: goto L1db4140;
        case 0x1db4170: goto L1db4170;
        case 0x1db41d8: goto L1db41d8;
        case 0x1db41ec: goto L1db41ec;
        case 0x1db431c: goto L1db431c;
        case 0x1db43d0: goto L1db43d0;
        case 0x1db43f8: goto L1db43f8;
        case 0x1db4400: goto L1db4400;
        case 0x1db4410: goto L1db4410;
        case 0x1db4424: goto L1db4424;
        case 0x1db4434: goto L1db4434;
        case 0x1db4440: goto L1db4440;
        case 0x1db4468: goto L1db4468;
        case 0x1db4480: goto L1db4480;
        case 0x1db44a0: goto L1db44a0;
        case 0x1db44b8: goto L1db44b8;
        case 0x1db44cc: goto L1db44cc;
        case 0x1db44e4: goto L1db44e4;
        case 0x1db44f8: goto L1db44f8;
        case 0x1db4510: goto L1db4510;
        case 0x1db4520: goto L1db4520;
        case 0x1db452c: goto L1db452c;
        case 0x1db453c: goto L1db453c;
        case 0x1db4548: goto L1db4548;
        case 0x1db4558: goto L1db4558;
        case 0x1db456c: goto L1db456c;
        case 0x1db45a0: goto L1db45a0;
        case 0x1db45b0: goto L1db45b0;
        case 0x1db45c0: goto L1db45c0;
        case 0x1db45d8: goto L1db45d8;
        case 0x1db45f8: goto L1db45f8;
        case 0x1db4620: goto L1db4620;
        case 0x1db4628: goto L1db4628;
        case 0x1db4658: goto L1db4658;
        case 0x1db46c0: goto L1db46c0;
        case 0x1db46d0: goto L1db46d0;
        case 0x1db4770: goto L1db4770;
        case 0x1db47b0: goto L1db47b0;
        case 0x1db47c0: goto L1db47c0;
        case 0x1db4834: goto L1db4834;
        case 0x1db4848: goto L1db4848;
        case 0x1db48a0: goto L1db48a0;
        case 0x1db48a8: goto L1db48a8;
        case 0x1db48c4: goto L1db48c4;
        case 0x1db48f0: goto L1db48f0;
        case 0x1db48dc: goto L1db48dc;
        case 0x1db4910: goto L1db4910;
        case 0x1db4938: goto L1db4938;
        case 0x1db49c8: goto L1db49c8;
        case 0x1db49d0: goto L1db49d0;
        case 0x1db49f0: goto L1db49f0;
        case 0x1db4a38: goto L1db4a38;
        case 0x1db4a4c: goto L1db4a4c;
        case 0x1db4a60: goto L1db4a60;
        case 0x1db4a70: goto L1db4a70;
        case 0x1db4a80: goto L1db4a80;
        case 0x1db4aa4: goto L1db4aa4;
        case 0x1db4a90: goto L1db4a90;
        case 0x1db4ac8: goto L1db4ac8;
        case 0x1db4b2c: goto L1db4b2c;
        case 0x1db4b3c: goto L1db4b3c;
        case 0x1db4b6c: goto L1db4b6c;
        case 0x1db4b7c: goto L1db4b7c;
        case 0x1db4bf0: goto L1db4bf0;
        case 0x1db4c1c: goto L1db4c1c;
        case 0x1db7268: goto L1db7268;
        case 0x1db4c4c: goto L1db4c4c;
        case 0x1db4c6c: goto L1db4c6c;
        case 0x1db4c84: goto L1db4c84;
        case 0x1db4ce4: goto L1db4ce4;
        case 0x1db4e0c: goto L1db4e0c;
        case 0x1db4cb0: goto L1db4cb0;
        case 0x1db4c5c: goto L1db4c5c;
        case 0x1db4ca0: goto L1db4ca0;
        case 0x1db4cd4: goto L1db4cd4;
        case 0x1db4cf4: goto L1db4cf4;
        case 0x1db4d04: goto L1db4d04;
        case 0x1db4d18: goto L1db4d18;
        case 0x1db4d98: goto L1db4d98;
        case 0x1db4da8: goto L1db4da8;
        case 0x1db4db4: goto L1db4db4;
        case 0x1db4e04: goto L1db4e04;
        case 0x1db4e1c: goto L1db4e1c;
        case 0x1db4e44: goto L1db4e44;
        case 0x1db4e94: goto L1db4e94;
        case 0x1db4ed0: goto L1db4ed0;
        case 0x1db4ed8: goto L1db4ed8;
        case 0x1db4f10: goto L1db4f10;
        case 0x1db4f2c: goto L1db4f2c;
        case 0x1db4f48: goto L1db4f48;
        case 0x1db4f84: goto L1db4f84;
        case 0x1db4f8c: goto L1db4f8c;
        case 0x1db4f98: goto L1db4f98;
        case 0x1db4fb8: goto L1db4fb8;
        case 0x1db4fd0: goto L1db4fd0;
        case 0x1db5014: goto L1db5014;
        case 0x1db5034: goto L1db5034;
        case 0x1db5054: goto L1db5054;
        case 0x1db50a4: goto L1db50a4;
        case 0x1db50ac: goto L1db50ac;
        case 0x1db50b8: goto L1db50b8;
        case 0x1db50dc: goto L1db50dc;
        case 0x1db50f4: goto L1db50f4;
        case 0x1db513c: goto L1db513c;
        case 0x1db5158: goto L1db5158;
        case 0x1db51d0: goto L1db51d0;
        case 0x1db5200: goto L1db5200;
        case 0x1db522c: goto L1db522c;
        case 0x1db5258: goto L1db5258;
        case 0x1db5280: goto L1db5280;
        case 0x1db52b4: goto L1db52b4;
        case 0x1db5328: goto L1db5328;
        case 0x1db52c0: goto L1db52c0;
        case 0x1db5360: goto L1db5360;
        case 0x1db5390: goto L1db5390;
        case 0x1db53c0: goto L1db53c0;
        case 0x1db53f0: goto L1db53f0;
        case 0x1db5404: goto L1db5404;
        case 0x1db5418: goto L1db5418;
        case 0x1db542c: goto L1db542c;
        case 0x1db5440: goto L1db5440;
        case 0x1db53fc: goto L1db53fc;
        case 0x1db5410: goto L1db5410;
        case 0x1db5424: goto L1db5424;
        case 0x1db5438: goto L1db5438;
        case 0x1db544c: goto L1db544c;
        case 0x1db5498: goto L1db5498;
        case 0x1db54c4: goto L1db54c4;
        case 0x1db5500: goto L1db5500;
        case 0x1db5508: goto L1db5508;
        case 0x1db5514: goto L1db5514;
        case 0x1db5524: goto L1db5524;
        case 0x1db5544: goto L1db5544;
        case 0x1db556c: goto L1db556c;
        case 0x1db55a8: goto L1db55a8;
        case 0x1db55b0: goto L1db55b0;
        case 0x1db55bc: goto L1db55bc;
        case 0x1db55cc: goto L1db55cc;
        case 0x1db55f0: goto L1db55f0;
        case 0x1db5610: goto L1db5610;
        case 0x1db563c: goto L1db563c;
        case 0x1db5648: goto L1db5648;
        case 0x1db5684: goto L1db5684;
        case 0x1db569c: goto L1db569c;
        case 0x1db56a4: goto L1db56a4;
        case 0x1db56c0: goto L1db56c0;
        case 0x1db56d0: goto L1db56d0;
        case 0x1db56fc: goto L1db56fc;
        case 0x1db5714: goto L1db5714;
        case 0x1db5730: goto L1db5730;
        case 0x1db5750: goto L1db5750;
        case 0x1db5774: goto L1db5774;
        case 0x1db578c: goto L1db578c;
        case 0x1db5794: goto L1db5794;
        case 0x1db57b0: goto L1db57b0;
        case 0x1db57c0: goto L1db57c0;
        case 0x1db5808: goto L1db5808;
        case 0x1db5814: goto L1db5814;
        case 0x1db5820: goto L1db5820;
        case 0x1db582c: goto L1db582c;
        case 0x1db5838: goto L1db5838;
        case 0x1db5844: goto L1db5844;
        case 0x1db5850: goto L1db5850;
        case 0x1db5864: goto L1db5864;
        case 0x1db5890: goto L1db5890;
        case 0x1db58a0: goto L1db58a0;
        case 0x1db58c0: goto L1db58c0;
        case 0x1db58d0: goto L1db58d0;
        case 0x1db58e4: goto L1db58e4;
        case 0x1db58f4: goto L1db58f4;
        case 0x1db5910: goto L1db5910;
        case 0x1db5924: goto L1db5924;
        case 0x1db594c: goto L1db594c;
        case 0x1db5960: goto L1db5960;
        case 0x1db597c: goto L1db597c;
        case 0x1db5998: goto L1db5998;
        case 0x1db59ec: goto L1db59ec;
        case 0x1db5a14: goto L1db5a14;
        case 0x1db5ac0: goto L1db5ac0;
        case 0x1db5ad8: goto L1db5ad8;
        case 0x1db5b48: goto L1db5b48;
        case 0x1db5b58: goto L1db5b58;
        case 0x1db5b7c: goto L1db5b7c;
        case 0x1db5a7c: goto L1db5a7c;
        case 0x1db5bcc: goto L1db5bcc;
        case 0x1db5c10: goto L1db5c10;
        case 0x1db5c30: goto L1db5c30;
        case 0x1db5c48: goto L1db5c48;
        case 0x1db5c9c: goto L1db5c9c;
        case 0x1db5cbc: goto L1db5cbc;
        case 0x1db5d24: goto L1db5d24;
        case 0x1db5d5c: goto L1db5d5c;
        case 0x1db5da4: goto L1db5da4;
        case 0x1db5dc8: goto L1db5dc8;
        case 0x1db5e28: goto L1db5e28;
        case 0x1db5ebc: goto L1db5ebc;
        case 0x1db5f08: goto L1db5f08;
        case 0x1db5f18: goto L1db5f18;
        case 0x1db5f34: goto L1db5f34;
        case 0x1db5f44: goto L1db5f44;
        case 0x1db5f60: goto L1db5f60;
        case 0x1db5f80: goto L1db5f80;
        case 0x1db5f9c: goto L1db5f9c;
        case 0x1db5fb8: goto L1db5fb8;
        case 0x1db600c: goto L1db600c;
        case 0x1db6024: goto L1db6024;
        case 0x1db6048: goto L1db6048;
        case 0x1db6064: goto L1db6064;
        case 0x1db6084: goto L1db6084;
        case 0x1db6094: goto L1db6094;
        case 0x1db60a8: goto L1db60a8;
        case 0x1db6120: goto L1db6120;
        case 0x1db613c: goto L1db613c;
        case 0x1db6154: goto L1db6154;
        case 0x1db61c8: goto L1db61c8;
        case 0x1db61d8: goto L1db61d8;
        case 0x1db61ec: goto L1db61ec;
        case 0x1db6200: goto L1db6200;
        case 0x1db625c: goto L1db625c;
        case 0x1db626c: goto L1db626c;
        case 0x1db6288: goto L1db6288;
        case 0x1db62a4: goto L1db62a4;
        case 0x1db62b8: goto L1db62b8;
        case 0x1db62f0: goto L1db62f0;
        case 0x1db6304: goto L1db6304;
        case 0x1db6360: goto L1db6360;
        case 0x1db6374: goto L1db6374;
        case 0x1db638c: goto L1db638c;
        case 0x1db63a8: goto L1db63a8;
        case 0x1db63c8: goto L1db63c8;
        case 0x1db63d4: goto L1db63d4;
        case 0x1db6418: goto L1db6418;
        case 0x1db6428: goto L1db6428;
        case 0x1db644c: goto L1db644c;
        case 0x1db6468: goto L1db6468;
        case 0x1db6484: goto L1db6484;
        case 0x1db64a4: goto L1db64a4;
        case 0x1db64b4: goto L1db64b4;
        case 0x1db64c8: goto L1db64c8;
        case 0x1db64e0: goto L1db64e0;
        case 0x1db64f4: goto L1db64f4;
        case 0x1db6508: goto L1db6508;
        case 0x1db6524: goto L1db6524;
        case 0x1db655c: goto L1db655c;
        case 0x1db658c: goto L1db658c;
        case 0x1db65fc: goto L1db65fc;
        case 0x1db6638: goto L1db6638;
        case 0x1db66c8: goto L1db66c8;
        case 0x1db66ec: goto L1db66ec;
        case 0x1db6768: goto L1db6768;
        case 0x1db6798: goto L1db6798;
        case 0x1db67f8: goto L1db67f8;
        case 0x1db6814: goto L1db6814;
        case 0x1db6824: goto L1db6824;
        case 0x1db6838: goto L1db6838;
        case 0x1db6850: goto L1db6850;
        case 0x1db6864: goto L1db6864;
        case 0x1db6878: goto L1db6878;
        case 0x1db6894: goto L1db6894;
        case 0x1db68cc: goto L1db68cc;
        case 0x1db68fc: goto L1db68fc;
        case 0x1db6908: goto L1db6908;
        case 0x1db6910: goto L1db6910;
        case 0x1db6918: goto L1db6918;
        case 0x1db6990: goto L1db6990;
        case 0x1db69a0: goto L1db69a0;
        case 0x1db69e8: goto L1db69e8;
        case 0x1db69fc: goto L1db69fc;
        case 0x1db6a30: goto L1db6a30;
        case 0x1db6a44: goto L1db6a44;
        case 0x1db6a54: goto L1db6a54;
        case 0x1db6a64: goto L1db6a64;
        case 0x1db6a84: goto L1db6a84;
        case 0x1db6aa0: goto L1db6aa0;
        case 0x1db6b4c: goto L1db6b4c;
        case 0x1db6b5c: goto L1db6b5c;
        case 0x1db6b78: goto L1db6b78;
        case 0x1db6b98: goto L1db6b98;
        case 0x1db6bb4: goto L1db6bb4;
        case 0x1db6bd0: goto L1db6bd0;
        case 0x1db6bfc: goto L1db6bfc;
        case 0x1db6c4c: goto L1db6c4c;
        case 0x1db6c7c: goto L1db6c7c;
        case 0x1db6cb0: goto L1db6cb0;
        case 0x1db6d10: goto L1db6d10;
        case 0x1db6d28: goto L1db6d28;
        case 0x1db6d64: goto L1db6d64;
        case 0x1db6dc8: goto L1db6dc8;
        case 0x1db6e18: goto L1db6e18;
        case 0x1db6e5c: goto L1db6e5c;
        case 0x1db6e70: goto L1db6e70;
        case 0x1db6e78: goto L1db6e78;
        case 0x1db6ef4: goto L1db6ef4;
        case 0x1db6fa0: goto L1db6fa0;
        case 0x1db6fb8: goto L1db6fb8;
        case 0x1db6ffc: goto L1db6ffc;
        case 0x1db7054: goto L1db7054;
        case 0x1db7068: goto L1db7068;
        case 0x1db707c: goto L1db707c;
        case 0x1db7098: goto L1db7098;
        case 0x1db70b4: goto L1db70b4;
        case 0x1db70bc: goto L1db70bc;
        case 0x1db7104: goto L1db7104;
        case 0x1db7118: goto L1db7118;
        case 0x1db7134: goto L1db7134;
        case 0x1db7140: goto L1db7140;
        case 0x1db7180: goto L1db7180;
        case 0x1db71d4: goto L1db71d4;
        case 0x1db71f0: goto L1db71f0;
        case 0x1db7200: goto L1db7200;
        case 0x1db7260: goto L1db7260;
        case 0x1db73fc: goto L1db73fc;
        default: break;
        }
        call.open(0x710, saves);
        word(call, call.sp() + 0x18) = f[26];
        word(call, call.sp() + 0x14) = f[25];
        word(call, call.sp() + 0x10) = f[24];
        word(call, call.sp() + 0xc) = f[23];
        word(call, call.sp() + 0x8) = f[22];
        word(call, call.sp() + 0x4) = f[21];
        word(call, call.sp()) = f[20];
        r[2].ud[0] = sx(world().dunEventMode);
        if (r[2].ud[0] != 0)
        {
            r[1].ud[0] = 0x1d40000;
            f[12] = edEventInfo(call.ram).projection;
            f[0] = 0;
            {
                const bool c = bozo::ps2f::le(f[12], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L1db0938;
            }
            r[2].ud[0] = 0x3f800000;
            f[13] = r[2].uw[0];
            r[2].ud[0] = 0xffff;
            f[0] = r[2].uw[0];
            f[14] = bozo::ps2f::fromInt(f[0]);
            if (call.callGuest(8, 0x12d6e0, 0x1db0930)) // MGSetRenderInfo
                return;
        L1db0930:
        }
        else
        {
        L1db0938:
            r[2].ud[0] = 0x44480000;
            f[12] = r[2].uw[0];
            r[2].ud[0] = 0x3f800000;
            f[13] = r[2].uw[0];
            r[2].ud[0] = 0xffff;
            f[0] = r[2].uw[0];
            f[14] = bozo::ps2f::fromInt(f[0]);
            if (call.callGuest(8, 0x12d6e0, 0x1db0960)) // MGSetRenderInfo
                return;
        }
    L1db0960:
        r[2].ud[0] = sx(world().dunMainChara);
        r[4].ud[0] = sx(call.sp() + 0xb0);
        r[5].ud[0] = sx(r[2].uw[0] + 0x220);
        if (call.callGuest(8, 0x121830, 0x1db0974)) // sceVu0CopyVector
            return;
    L1db0974:
        r[4].ud[0] = sx(world().dunCamera);
        if (call.callGuest(8, 0x1246d0, 0x1db0980)) // CCamera::GetAngleH
            return;
    L1db0980:
        f[24] = f[0];
        r[2].ud[0] = sx(world().dunCamera);
        w.dunCameraKeep2 = r[2].uw[0];
        r[2].ud[0] = sx(world().dunMainChara);
        w.dunCameraKeep = r[2].uw[0];
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        if (call.callGuest(8, 0x12b710, 0x1db09a4)) // CGamePad::GetLXf
            return;
    L1db09a4:
        f[23] = f[0];
        w.dunCamAngle = f[0];
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        if (call.callGuest(8, 0x12b750, 0x1db09bc)) // CGamePad::GetLYf
            return;
    L1db09bc:
        f[22] = f[0];
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        if (call.callGuest(8, 0x12b690, 0x1db09d0)) // CGamePad::GetRXf
            return;
    L1db09d0:
        f[25] = f[0];
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        if (call.callGuest(8, 0x12b6d0, 0x1db09e4)) // CGamePad::GetRYf
            return;
    L1db09e4:
        f[26] = f[0];
        r[2].ud[0] = 0x1dc0000;
        r[2].ud[0] = 0x1dc2770;
        r[3].ud[0] = sx(call.sp() + 0xc0);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        r[1].ud[0] = 0x1ea0000;
        r[4].ud[0] = sx(charaMain(call.ram).rootFrame);
        r[5].ud[0] = sx(call.sp() + 0xd0);
        if (call.callGuest(8, 0x128e30, 0x1db0a10)) // CFrame::GetRotation
            return;
    L1db0a10:
        r[4].ud[0] = sx(call.sp() + 0xf0);
        if (call.callGuest(8, 0x1218a8, 0x1db0a1c)) // sceVu0UnitMatrix
            return;
    L1db0a1c:
        r[4].ud[0] = sx(call.sp() + 0xf0);
        r[5] = r[4];
        f[12] = word(call, call.sp() + 0xd4);
        if (call.callGuest(8, 0x121a98, 0x1db0a30)) // sceVu0RotMatrixY
            return;
    L1db0a30:
        r[4].ud[0] = sx(call.sp() + 0xe0);
        r[5].ud[0] = sx(call.sp() + 0xf0);
        r[6].ud[0] = sx(call.sp() + 0xc0);
        if (call.callGuest(8, 0x121588, 0x1db0a44)) // sceVu0ApplyMatrix
            return;
    L1db0a44:
        r[2].ud[0] = 0x1dc0000;
        r[4].ud[0] = 0x1dc4540;
        r[5].ud[0] = sx(call.sp() + 0xe0);
        if (call.callGuest(8, 0x121648, 0x1db0a58)) // sceVu0Normalize
            return;
    L1db0a58:
        f[12] = f[24];
        if (call.callGuest(8, 0x111240, 0x1db0a64)) // fptodp
            return;
    L1db0a64:
        r[4] = r[2];
        if (call.callGuest(8, 0x11cfd0, 0x1db0a70)) // cos
            return;
    L1db0a70:
        r[17] = r[2];
        f[12] = f[23];
        if (call.callGuest(8, 0x111240, 0x1db0a80)) // fptodp
            return;
    L1db0a80:
        r[4] = r[2];
        r[5] = r[17];
        if (call.callGuest(8, 0x10fe78, 0x1db0a90)) // dpmul
            return;
    L1db0a90:
        r[17] = r[2];
        f[12] = f[24];
        if (call.callGuest(8, 0x11d8a0, 0x1db0aa0)) // sinf
            return;
    L1db0aa0:
        f[12] = bozo::fmul(call.ctx, f[22], f[0]);
        if (call.callGuest(8, 0x111240, 0x1db0aac)) // fptodp
            return;
    L1db0aac:
        r[4] = r[17];
        r[5] = r[2];
        if (call.callGuest(8, 0x10fdb8, 0x1db0abc)) // dpadd
            return;
    L1db0abc:
        r[4] = r[2];
        if (call.callGuest(8, 0x110648, 0x1db0ac8)) // dptofp
            return;
    L1db0ac8:
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).dirX = f[0];
        f[12] = f[24];
        if (call.callGuest(8, 0x111240, 0x1db0adc)) // fptodp
            return;
    L1db0adc:
        r[4] = r[2];
        if (call.callGuest(8, 0x11cfd0, 0x1db0ae8)) // cos
            return;
    L1db0ae8:
        r[17] = r[2];
        f[12] = f[22];
        if (call.callGuest(8, 0x111240, 0x1db0af8)) // fptodp
            return;
    L1db0af8:
        r[4] = r[2];
        r[5] = r[17];
        if (call.callGuest(8, 0x10fe78, 0x1db0b08)) // dpmul
            return;
    L1db0b08:
        r[17] = r[2];
        f[12] = f[24];
        if (call.callGuest(8, 0x11d8a0, 0x1db0b18)) // sinf
            return;
    L1db0b18:
        f[12] = bozo::fmul(call.ctx, f[23], f[0]);
        if (call.callGuest(8, 0x111240, 0x1db0b24)) // fptodp
            return;
    L1db0b24:
        r[4] = r[17];
        r[5] = r[2];
        if (call.callGuest(8, 0x10fe10, 0x1db0b34)) // dpsub
            return;
    L1db0b34:
        r[4] = r[2];
        if (call.callGuest(8, 0x110648, 0x1db0b40)) // dptofp
            return;
    L1db0b40:
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).dirZ = f[0];
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).dirY = 0;
        r[2].ud[0] = 0x3f800000;
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).dirW = r[2].uw[0];
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x40;
        if (call.callGuest(8, 0x12b8b0, 0x1db0b70)) // CGamePad::Down2
            return;
    L1db0b70:
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = sx(w.dunPaused);
            r[2].ud[0] = r[2].ud[0] ^ 0x1;
            w.dunPaused = r[2].uw[0];
        }
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x80;
        if (call.callGuest(8, 0x12b8b0, 0x1db0b98)) // CGamePad::Down2
            return;
    L1db0b98:
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = sx(w.btScriptActive);
            r[2].ud[0] = r[2].ud[0] ^ 0x1;
            w.btScriptActive = r[2].uw[0];
            r[2].ud[0] = sx(w.btScriptActive);
            world().mesAbsDrawOff = r[2].uw[0];
        }
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x100;
        if (call.callGuest(8, 0x12b870, 0x1db0bc8)) // CGamePad::Down
            return;
    L1db0bc8:
        r[2].ud[0] = sx(w.dunMode);
        r[3].ud[0] = 0x213;
        if (r[2].ud[0] == r[3].ud[0])
            goto L1db71dc;
        r[3].ud[0] = 0x212;
        if (r[2].ud[0] == r[3].ud[0])
            goto L1db7188;
        r[3].ud[0] = 0xca;
        if (r[2].ud[0] == r[3].ud[0])
            goto L1db70c4;
        r[3].ud[0] = 0xc9;
        if (r[2].ud[0] == r[3].ud[0])
            goto L1db7004;
        r[3].ud[0] = 0xc8;
        if (r[2].ud[0] == r[3].ud[0])
            goto L1db6cbc;
        r[3].ud[0] = 0x8f;
        if (r[2].ud[0] == r[3].ud[0])
            goto L1db6c60;
        r[3].ud[0] = 0x8e;
        if (r[2].ud[0] == r[3].ud[0])
            goto L1db6c14;
        r[3].ud[0] = 0x8d;
        if (r[2].ud[0] == r[3].ud[0])
            goto L1db6be8;
        r[3].ud[0] = 0x8c;
        if (r[2].ud[0] == r[3].ud[0])
            goto L1db6bc8;
        r[3].ud[0] = 0x83;
        if (r[2].ud[0] == r[3].ud[0])
            goto L1db6bac;
        r[3].ud[0] = 0x82;
        if (r[2].ud[0] == r[3].ud[0])
            goto L1db6b8c;
        r[3].ud[0] = 0x79;
        if (r[2].ud[0] == r[3].ud[0])
            goto L1db6b70;
        r[3].ud[0] = 0x78;
        if (r[2].ud[0] == r[3].ud[0])
            goto L1db6b54;
        r[3].ud[0] = 0x127;
        if (r[2].ud[0] == r[3].ud[0])
            goto L1db6a5c;
        r[3].ud[0] = 0x123;
        if (r[2].ud[0] != r[3].ud[0])
        {
            r[3].ud[0] = 0x122;
            if (r[2].ud[0] == r[3].ud[0])
                goto L1db6940;
            r[3].ud[0] = 0x22;
            if (r[2].ud[0] == r[3].ud[0])
                goto L1db677c;
            r[3].ud[0] = 0x21;
            if (r[2].ud[0] == r[3].ud[0])
                goto L1db669c;
            r[3].ud[0] = 0x20;
            if (r[2].ud[0] == r[3].ud[0])
                goto L1db668c;
            r[3].ud[0] = 0x1f;
            if (r[2].ud[0] == r[3].ud[0])
                goto L1db6654;
            r[3].ud[0] = 0x1e;
            if (r[2].ud[0] == r[3].ud[0])
                goto L1db65c0;
            r[3].ud[0] = 0xa;
            if (r[2].ud[0] == r[3].ud[0])
                goto L1db5908;
            r[3].ud[0] = 0x208;
            if (r[2].ud[0] == r[3].ud[0])
                goto L1db58ec;
            r[3].ud[0] = 0x1fe;
            if (r[2].ud[0] == r[3].ud[0])
                goto L1db58c8;
            r[3].ud[0] = 0x21c;
            if (r[2].ud[0] == r[3].ud[0])
                goto L1db5874;
            r[3].ud[0] = 0xb0;
            if (r[2].ud[0] == r[3].ud[0])
                goto L1db57a8;
            r[3].ud[0] = 0xaf;
            if (r[2].ud[0] == r[3].ud[0])
                goto L1db5760;
            r[3].ud[0] = 0xab;
            if (r[2].ud[0] == r[3].ud[0])
                goto L1db5728;
            r[3].ud[0] = 0xaa;
            if (r[2].ud[0] == r[3].ud[0])
                goto L1db570c;
            r[3].ud[0] = 0x98;
            if (r[2].ud[0] == r[3].ud[0])
                goto L1db56b8;
            r[3].ud[0] = 0x97;
            if (r[2].ud[0] == r[3].ud[0])
                goto L1db5670;
            r[3].ud[0] = 0x9b;
            if (r[2].ud[0] == r[3].ud[0])
                goto L1db55fc;
            r[3].ud[0] = 0xe4;
            if (r[2].ud[0] == r[3].ud[0])
                goto L1db5550;
            r[3].ud[0] = 0xe3;
            if (r[2].ud[0] == r[3].ud[0])
                goto L1db54a8;
            r[3].ud[0] = 0xde;
            if (r[2].ud[0] == r[3].ud[0])
                goto L1db5464;
            r[3].ud[0] = 0xdd;
            if (r[2].ud[0] == r[3].ud[0])
                goto L1db5150;
            r[3].ud[0] = 0xdc;
            if (r[2].ud[0] == r[3].ud[0])
                goto L1db5108;
            r[3].ud[0] = 0xa0;
            if (r[2].ud[0] == r[3].ud[0])
                goto L1db4e78;
            r[3].ud[0] = 0x19a;
            if (r[2].ud[0] == r[3].ud[0])
                goto L1db4e3c;
            r[3].ud[0] = 0x191;
            if (r[2].ud[0] == r[3].ud[0])
                goto L1db4b5c;
            r[4].ud[0] = 0x190;
            if (r[2].ud[0] == r[4].ud[0])
                goto L1db4930;
            r[3].ud[0] = 0x226;
            if (r[2].ud[0] != r[3].ud[0])
            {
                r[3].ud[0] = 0x1f4;
                if (r[2].ud[0] != r[3].ud[0])
                {
                    if (r[2].ud[0] != 0)
                    {
                        goto L1db7268;
                    }
                    if (call.callGuest(8, 0x142c80, 0x1db0de8)) // CheckTrialEnd
                        return;
                L1db0de8:
                    if (r[2].ud[0] != 0)
                    {
                        r[2].ud[0] = 1;
                        w.dunExitDungeon = r[2].uw[0];
                        goto L1db7268;
                    }
                    r[2].ud[0] = 0x1cc0000;
                    r[4].ud[0] = 0x1cbc540;
                    r[5].ud[0] = 0x800;
                    if (call.callGuest(8, 0x12b870, 0x1db0e14)) // CGamePad::Down
                        return;
                L1db0e14:
                    if (r[2].ud[0] != 0)
                    {
                        r[2].ud[0] = 0x1dc0000;
                        r[4].ud[0] = 0x1dc2ef8;
                        if (call.callGuest(8, 0x104698, 0x1db0e2c)) // printf
                            return;
                    L1db0e2c:
                        r[2].ud[0] = 1;
                        w.dunPlayStarted = r[2].uw[0];
                        w.dunPaused = r[2].uw[0];
                        world().dunHudFlag3 = r[2].uw[0];
                        world().dunHudFlag4 = r[2].uw[0];
                        r[4] = {};
                        if (call.callGuest(8, 0x140f20, 0x1db0e4c)) // PlayTimeCountFlag
                            return;
                    L1db0e4c:
                        r[4].ud[0] = 1;
                        r[5].ud[0] = sx(0xffffffff);
                        r[6] = {};
                        if (call.callGuest(8, 0x15a6b0, 0x1db0e60)) // SndSePlay
                            return;
                    L1db0e60:
                        r[2].ud[0] = 0x9b;
                        w.dunMode = r[2].uw[0];
                        goto L1db7268;
                    }
                    f[12] = f[24];
                    if (call.callGuest(8, 0x111240, 0x1db0e7c)) // fptodp
                        return;
                L1db0e7c:
                    r[4] = r[2];
                    if (call.callGuest(8, 0x11cfd0, 0x1db0e88)) // cos
                        return;
                L1db0e88:
                    r[16] = r[2];
                    f[12] = f[23];
                    if (call.callGuest(8, 0x111240, 0x1db0e98)) // fptodp
                        return;
                L1db0e98:
                    r[4] = r[2];
                    r[5] = r[16];
                    if (call.callGuest(8, 0x10fe78, 0x1db0ea8)) // dpmul
                        return;
                L1db0ea8:
                    r[16] = r[2];
                    f[12] = f[24];
                    if (call.callGuest(8, 0x11d8a0, 0x1db0eb8)) // sinf
                        return;
                L1db0eb8:
                    f[12] = bozo::fmul(call.ctx, f[22], f[0]);
                    if (call.callGuest(8, 0x111240, 0x1db0ec4)) // fptodp
                        return;
                L1db0ec4:
                    r[4] = r[16];
                    r[5] = r[2];
                    if (call.callGuest(8, 0x10fdb8, 0x1db0ed4)) // dpadd
                        return;
                L1db0ed4:
                    r[4] = r[2];
                    if (call.callGuest(8, 0x110648, 0x1db0ee0)) // dptofp
                        return;
                L1db0ee0:
                    f[21] = f[0];
                    r[1].ud[0] = 0x1dc0000;
                    btActStatus(call.ram).moveX = f[0];
                    f[12] = f[24];
                    if (call.callGuest(8, 0x111240, 0x1db0ef8)) // fptodp
                        return;
                L1db0ef8:
                    r[4] = r[2];
                    if (call.callGuest(8, 0x11cfd0, 0x1db0f04)) // cos
                        return;
                L1db0f04:
                    r[16] = r[2];
                    f[12] = f[22];
                    if (call.callGuest(8, 0x111240, 0x1db0f14)) // fptodp
                        return;
                L1db0f14:
                    r[4] = r[2];
                    r[5] = r[16];
                    if (call.callGuest(8, 0x10fe78, 0x1db0f24)) // dpmul
                        return;
                L1db0f24:
                    r[16] = r[2];
                    f[12] = f[24];
                    if (call.callGuest(8, 0x11d8a0, 0x1db0f34)) // sinf
                        return;
                L1db0f34:
                    f[12] = bozo::fmul(call.ctx, f[23], f[0]);
                    if (call.callGuest(8, 0x111240, 0x1db0f40)) // fptodp
                        return;
                L1db0f40:
                    r[4] = r[16];
                    r[5] = r[2];
                    if (call.callGuest(8, 0x10fe10, 0x1db0f50)) // dpsub
                        return;
                L1db0f50:
                    r[4] = r[2];
                    if (call.callGuest(8, 0x110648, 0x1db0f5c)) // dptofp
                        return;
                L1db0f5c:
                    f[20] = f[0];
                    r[1].ud[0] = 0x1dc0000;
                    btActStatus(call.ram).moveZ = f[0];
                    r[4].ud[0] = 0x40;
                    if (call.callGuest(8, 0x1b1930, 0x1db0f74)) // StatusErrCheck
                        return;
                L1db0f74:
                    if (r[2].ud[0] != 0)
                    {
                        r[2].ud[0] = 0x40000000;
                        f[0] = r[2].uw[0];
                        f[21] = bozo::fdiv(call.ctx, f[21], f[0]);
                        f[20] = bozo::fdiv(call.ctx, f[20], f[0]);
                    }
                    r[1].ud[0] = 0x1dc0000;
                    btActStatus(call.ram).frozen = 0;
                    r[4].ud[0] = 4;
                    if (call.callGuest(8, 0x1b1930, 0x1db0fa4)) // StatusErrCheck
                        return;
                L1db0fa4:
                    if (r[2].ud[0] != 0)
                    {
                        f[23] = 0;
                        f[21] = f[23];
                        f[22] = f[23];
                        f[20] = f[23];
                        r[2].ud[0] = 1;
                        r[1].ud[0] = 0x1dc0000;
                        btActStatus(call.ram).frozen = r[2].uw[0];
                    }
                    r[1].ud[0] = 0x1dc0000;
                    velo(call.ram).velX = f[21];
                    r[1].ud[0] = 0x1dc0000;
                    velo(call.ram).velZ = f[20];
                    f[12] = f[24];
                    if (call.callGuest(8, 0x111240, 0x1db0fe8)) // fptodp
                        return;
                L1db0fe8:
                    r[4] = r[2];
                    if (call.callGuest(8, 0x11cfd0, 0x1db0ff4)) // cos
                        return;
                L1db0ff4:
                    r[16] = r[2];
                    f[12] = f[25];
                    if (call.callGuest(8, 0x111240, 0x1db1004)) // fptodp
                        return;
                L1db1004:
                    r[4] = r[2];
                    r[5] = r[16];
                    if (call.callGuest(8, 0x10fe78, 0x1db1014)) // dpmul
                        return;
                L1db1014:
                    r[16] = r[2];
                    f[12] = f[24];
                    if (call.callGuest(8, 0x11d8a0, 0x1db1024)) // sinf
                        return;
                L1db1024:
                    f[12] = bozo::fmul(call.ctx, f[26], f[0]);
                    if (call.callGuest(8, 0x111240, 0x1db1030)) // fptodp
                        return;
                L1db1030:
                    r[4] = r[16];
                    r[5] = r[2];
                    if (call.callGuest(8, 0x10fdb8, 0x1db1040)) // dpadd
                        return;
                L1db1040:
                    r[4] = r[2];
                    if (call.callGuest(8, 0x110648, 0x1db104c)) // dptofp
                        return;
                L1db104c:
                    r[1].ud[0] = 0x1dc0000;
                    velo2(call.ram).x = f[0];
                    f[12] = f[24];
                    if (call.callGuest(8, 0x111240, 0x1db1060)) // fptodp
                        return;
                L1db1060:
                    r[4] = r[2];
                    if (call.callGuest(8, 0x11cfd0, 0x1db106c)) // cos
                        return;
                L1db106c:
                    r[16] = r[2];
                    f[12] = f[26];
                    if (call.callGuest(8, 0x111240, 0x1db107c)) // fptodp
                        return;
                L1db107c:
                    r[4] = r[2];
                    r[5] = r[16];
                    if (call.callGuest(8, 0x10fe78, 0x1db108c)) // dpmul
                        return;
                L1db108c:
                    r[16] = r[2];
                    f[12] = f[24];
                    if (call.callGuest(8, 0x11d8a0, 0x1db109c)) // sinf
                        return;
                L1db109c:
                    f[12] = bozo::fmul(call.ctx, f[25], f[0]);
                    if (call.callGuest(8, 0x111240, 0x1db10a8)) // fptodp
                        return;
                L1db10a8:
                    r[4] = r[16];
                    r[5] = r[2];
                    if (call.callGuest(8, 0x10fe10, 0x1db10b8)) // dpsub
                        return;
                L1db10b8:
                    r[4] = r[2];
                    if (call.callGuest(8, 0x110648, 0x1db10c4)) // dptofp
                        return;
                L1db10c4:
                    r[1].ud[0] = 0x1dc0000;
                    velo2(call.ram).z = f[0];
                    r[2].ud[0] = 0x1dc0000;
                    r[4].ud[0] = 0x1dc2550;
                    if (call.callGuest(8, 0x123560, 0x1db10dc)) // DistVector
                        return;
                L1db10dc:
                    w.dunMoveDist = f[0];
                    r[1].ud[0] = 0x1dc0000;
                    btActStatus(call.ram).moveDist = f[0];
                    r[2].ud[0] = 0x1dc0000;
                    r[4].ud[0] = 0x1dc2550;
                    if (call.callGuest(8, 0x123560, 0x1db10f8)) // DistVector
                        return;
                L1db10f8:
                    w.dunMoveDist2 = f[0];
                    r[1].ud[0] = 0x1dc0000;
                    btActStatus(call.ram).word60 = 0;
                    r[2].ud[0] = sx(world().dunTarget);
                    if (r[2].ud[0] != 0)
                    {
                        r[1].ud[0] = 0x1dc0000;
                        velo(call.ram).velX = f[21];
                        r[1].ud[0] = 0x1dc0000;
                        velo(call.ram).velZ = f[20];
                        r[1].ud[0] = 0x1dc0000;
                        r[2].ud[0] = sx(btActStatus(call.ram).camFastFrames);
                        if (sd(r[2].ud[0]) > 0)
                        {
                            r[2].ud[0] = 0x42000000;
                            f[12] = r[2].uw[0];
                            r[4].ud[0] = sx(world().dunCamera);
                            if (call.callGuest(8, 0x124650, 0x1db1144)) // CCamera::SetSpeed
                                return;
                        L1db1144:
                            goto L1db11c0;
                        }
                        r[2].ud[0] = 0x41600000;
                        f[12] = r[2].uw[0];
                        r[4].ud[0] = sx(world().dunCamera);
                        if (call.callGuest(8, 0x124650, 0x1db1160)) // CCamera::SetSpeed
                            return;
                    L1db1160:
                    }
                    else
                    {
                        r[2].ud[0] = 0x41000000;
                        f[12] = r[2].uw[0];
                        r[4].ud[0] = sx(world().dunCamera);
                        if (call.callGuest(8, 0x124650, 0x1db117c)) // CCamera::SetSpeed
                            return;
                    L1db117c:
                        w.dunCamSpeedSet = 0;
                        r[2].ud[0] = sx(world().dunPulseOn);
                        if (r[2].ud[0] != 0)
                        {
                            r[2].ud[0] = 0x40400000;
                            w.dunMoveScale = r[2].uw[0];
                        }
                        else
                        {
                            f[0] = gpWord(call, -0x7bd8);
                            w.dunMoveScale = f[0];
                        }
                        f[1] = w.dunMoveScale;
                        f[0] = bozo::fmul(call.ctx, f[21], f[1]);
                        r[1].ud[0] = 0x1dc0000;
                        velo(call.ram).velX = f[0];
                        f[0] = bozo::fmul(call.ctx, f[20], f[1]);
                        r[1].ud[0] = 0x1dc0000;
                        velo(call.ram).velZ = f[0];
                    }
                L1db11c0:
                    f[1] = w.dunMoveDist;
                    f[0] = gpWord(call, -0x7bec);
                    {
                        const bool c = bozo::ps2f::le(f[1], f[0]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L1db11f4;
                    }
                    r[3].ud[0] = sx(world().dunStatus);
                    r[2].ud[0] = 1;
                    r[1].ud[0] = 0x10000;
                    r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                    word(call, r[1].uw[0] - 0x74f8) = r[2].uw[0];
                    goto L1db1204;
                L1db11f4:
                    r[2].ud[0] = sx(world().dunStatus);
                    r[1].ud[0] = 0x10000;
                    r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                    word(call, r[1].uw[0] - 0x74f8) = 0;
                L1db1204:
                    r[2].ud[0] = sx(world().dunStatus);
                    r[3].ud[0] = sx(r[2].uw[0] + 0x431c);
                    r[2].ud[0] = sx(DC_FIELD(CDngStatusData, stockFull, call.ram, r[2].uw[0]));
                    if (r[2].ud[0] != 0)
                    {
                        DC_MEMBER(CDngStatusData, stockFull, call.ram, r[3].uw[0]) = 0;
                        r[2].ud[0] = 0x1e;
                        w.dunMode = r[2].uw[0];
                        r[1].ud[0] = 0x1e60000;
                        enemyLifeGage(call.ram).barEnabled = 0;
                        r[2].ud[0] = 1;
                        w.dunPaused = r[2].uw[0];
                        r[4] = {};
                        if (call.callGuest(8, 0x1dc12c0, 0x1db1240)) // SetMIniMapStatus
                            return;
                    L1db1240:
                        r[5].ud[0] = sx(0xffffffff);
                        w.dunLockOn = r[5].uw[0];
                        w.dunFloorTitle = 0;
                        r[4].ud[0] = 1;
                        r[6] = {};
                        if (call.callGuest(8, 0x15a6b0, 0x1db125c)) // SndSePlay
                            return;
                    L1db125c:
                        goto L1db7268;
                    }
                    r[2].ud[0] = 0x1cc0000;
                    r[4].ud[0] = 0x1cbc540;
                    r[5].ud[0] = 0x10;
                    if (call.callGuest(8, 0x12b870, 0x1db1278)) // CGamePad::Down
                        return;
                L1db1278:
                    if (r[2].ud[0] != 0)
                    {
                        r[3] = {};
                        f[0] = 0;
                        {
                            const bool c = bozo::ps2f::eq(f[0], f[21]);
                            call.leaveCondition(c);
                            if (!c)
                                goto L1db12c0;
                        }
                        {
                            const bool c = bozo::ps2f::eq(f[0], f[20]);
                            call.leaveCondition(c);
                            if (!c)
                                goto L1db12c0;
                        }
                        r[1].ud[0] = 0x1dc0000;
                        r[2].ud[0] = sx(btActStatus(call.ram).attackRunning);
                        if (r[2].ud[0] == 0)
                        {
                            r[3].ud[0] = 1;
                        }
                    L1db12c0:
                        r[4].ud[0] = sx(world().dunStatus);
                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[4].uw[0])));
                        r[2].ud[0] = sx(r[2].uw[0] << 1);
                        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x12)));
                        if (sd(r[2].ud[0]) <= 0)
                        {
                            r[3] = {};
                        }
                        r[1].ud[0] = 0x1dc0000;
                        r[2].ud[0] = sx(btActStatus(call.ram).frozen);
                        if (r[2].ud[0] != 0)
                        {
                            r[3].ud[0] = 1;
                        }
                        if (r[3].ud[0] != 0)
                        {
                            word(call, r[4].uw[0] + 0x431c) = 0;
                            r[2].ud[0] = 0x1e;
                            w.dunMode = r[2].uw[0];
                            r[1].ud[0] = 0x1e60000;
                            enemyLifeGage(call.ram).barEnabled = 0;
                            r[2].ud[0] = 1;
                            w.dunPaused = r[2].uw[0];
                            r[4] = {};
                            if (call.callGuest(8, 0x1dc12c0, 0x1db1324)) // SetMIniMapStatus
                                return;
                        L1db1324:
                            r[5].ud[0] = sx(0xffffffff);
                            w.dunLockOn = r[5].uw[0];
                            w.dunFloorTitle = 0;
                            r[4].ud[0] = 1;
                            r[6] = {};
                            if (call.callGuest(8, 0x15a6b0, 0x1db1340)) // SndSePlay
                                return;
                        L1db1340:
                            goto L1db7268;
                        }
                    }
                    f[0] = 0;
                    {
                        const bool c = bozo::ps2f::eq(f[0], f[21]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L1db1370;
                    }
                    {
                        const bool c = bozo::ps2f::eq(f[0], f[20]);
                        call.leaveCondition(c);
                        if (c)
                            goto L1db13d0;
                    }
                L1db1370:
                    r[1].ud[0] = 0x1dc0000;
                    r[2].ud[0] = sx(btActStatus(call.ram).attackRunning);
                    if (r[2].ud[0] != 0)
                    {
                        r[2].ud[0] = sx(world().dunStatus);
                        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[2].uw[0])));
                        r[2].ud[0] = 5;
                        if (r[3].ud[0] != r[2].ud[0])
                            goto L1db13d0;
                    }
                    f[12] = f[21];
                    f[13] = f[20];
                    if (call.callGuest(8, 0x11dd40, 0x1db13a4)) // atan2f
                        return;
                L1db13a4:
                    r[4].ud[0] = sx(world().dunMainChara);
                    f[12] = f[0];
                    if (call.callGuest(8, 0x140810, 0x1db13b4)) // unitRotation
                        return;
                L1db13b4:
                    f[12] = 0;
                    f[14] = f[12];
                    r[4].ud[0] = sx(world().dunMainChara);
                    f[13] = f[0];
                    if (call.callGuest(8, 0x128dc0, 0x1db13d0)) // CFrame::SetRotation
                        return;
                L1db13d0:
                    f[0] = gpWord(call, -0x7c20);
                    r[1].ud[0] = 0x1ea0000;
                    r[2].ud[0] = sx(charaMain(call.ram).keyData);
                    word(call, r[2].uw[0] + 0x8) = f[0];
                    f[12] = f[23];
                    f[13] = f[22];
                    r[1].ud[0] = 0x1ea0000;
                    r[4].ud[0] = sx(charaMain(call.ram).keyData);
                    if (call.callGuest(8, 0x140570, 0x1db13f8)) // keyCtrl
                        return;
                L1db13f8:
                    r[1].ud[0] = 0x1dc0000;
                    btActStatus(call.ram).motion = r[2].uw[0];
                    r[3].ud[0] = sx(world().dunStatus);
                    r[4].ud[0] = sx(r[3].uw[0] + 0x4);
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[3].uw[0])));
                    r[2].ud[0] = sx(r[2].uw[0] << 1);
                    r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x12)));
                    if (sd(r[2].ud[0]) <= 0)
                    {
                        r[2].ud[0] = 0x17;
                        r[1].ud[0] = 0x1dc0000;
                        btActStatus(call.ram).motion = r[2].uw[0];
                    }
                    r[1].ud[0] = 0x1dc0000;
                    r[2].ud[0] = sx(btActStatus(call.ram).hitRecover);
                    if (r[2].ud[0] != 0)
                    {
                        f[1] = w.dunMoveDist;
                        f[0] = gpWord(call, -0x7c24);
                        {
                            const bool c = bozo::ps2f::lt(f[1], f[0]);
                            call.leaveCondition(c);
                            if (c)
                                goto L1db146c;
                        }
                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[4].uw[0])));
                        if (r[2].ud[0] == 0)
                        {
                            r[2].ud[0] = 0x1d;
                            r[1].ud[0] = 0x1dc0000;
                            btActStatus(call.ram).motion = r[2].uw[0];
                        }
                    L1db146c:
                        r[1].ud[0] = 0x1dc0000;
                        r[2].ud[0] = sx(btActStatus(call.ram).hitRecover);
                        r[2].ud[0] = sx(r[2].uw[0] - 0x1);
                        r[1].ud[0] = 0x1dc0000;
                        btActStatus(call.ram).hitRecover = r[2].uw[0];
                    }
                    r[1].ud[0] = 0x1dc0000;
                    r[2].ud[0] = sx(btActStatus(call.ram).attackGuard);
                    if (sd(r[2].ud[0]) > 0)
                    {
                        r[2].ud[0] = sx(r[2].uw[0] - 0x1);
                        r[1].ud[0] = 0x1dc0000;
                        btActStatus(call.ram).attackGuard = r[2].uw[0];
                    }
                    r[2].ud[0] = 0x1cc0000;
                    r[4].ud[0] = 0x1cbc540;
                    r[5].ud[0] = 0x100;
                    if (call.callGuest(8, 0x12b870, 0x1db14b0)) // CGamePad::Down
                        return;
                L1db14b0:
                    if (r[2].ud[0] != 0)
                    {
                        r[2].ud[0] = sx(world().dunStatus);
                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, partySize, call.ram, r[2].uw[0])));
                        r[2].ud[0] = sd(r[2].ud[0]) < 2 ? 1 : 0;
                        if (r[2].ud[0] == 0)
                        {
                            r[1].ud[0] = 0x1dc0000;
                            r[2].ud[0] = sx(btActStatus(call.ram).attackRunning);
                            if (r[2].ud[0] == 0)
                            {
                                r[1].ud[0] = 0x1ea0000;
                                dngMessMan(call.ram).pending = 0;
                                r[2].ud[0] = sx(0xffffffff);
                                r[1].ud[0] = 0x1ea0000;
                                dngMessMan(call.ram).messageId = r[2].uw[0];
                                r[1].ud[0] = 0x1ea0000;
                                dngMessMan(call.ram).framesLeft = 0;
                                r[1].ud[0] = 0x1ea0000;
                                dngMessMan(call.ram).altWindow = 0;
                                r[1].ud[0] = 0x1ea0000;
                                dngMessMan(call.ram).word20 = 0;
                                r[1].ud[0] = 0x1ea0000;
                                dngMessMan(call.ram).holdFrames = 0;
                                w.dunMoveReset = 0;
                                r[1].ud[0] = 0x1e60000;
                                enemyLifeGage(call.ram).barEnabled = 0;
                                r[4] = {};
                                if (call.callGuest(8, 0x1d3290, 0x1db1528)) // BtMiniChrSelect_Init
                                    return;
                            L1db1528:
                                r[2].ud[0] = sx(world().dunStatus);
                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[2].uw[0])));
                                w.dunShownChara = r[2].uw[0];
                                r[2].ud[0] = 0x127;
                                w.dunMode = r[2].uw[0];
                                if (call.callGuest(8, 0x1dbe970, 0x1db1544)) // autoCamTrial
                                    return;
                            L1db1544:
                                goto L1db7268;
                            }
                        }
                    }
                    r[2].ud[0] = sb(w.dunMoveStaticSet[0]);
                    if (r[2].ud[0] == 0)
                    {
                        w.dunMoveStatic[0] = 0;
                        r[2].ud[0] = 1;
                        w.dunMoveStaticSet[0] = static_cast<uint8_t>(r[2].uw[0]);
                    }
                    r[2].ud[0] = sx(world().dunMainChara);
                    r[4].ud[0] = sx(call.sp() + 0x130);
                    r[5].ud[0] = sx(r[2].uw[0] + 0x220);
                    if (call.callGuest(8, 0x121830, 0x1db1578)) // sceVu0CopyVector
                        return;
                L1db1578:
                    r[2].ud[0] = sx(w.dunMoveStatic[0]);
                    r[2].ud[0] = sd(r[2].ud[0]) < 5 ? 1 : 0;
                    if (r[2].ud[0] == 0)
                    {
                        r[4].ud[0] = sx(world().nowDngMap);
                        f[12] = word(call, call.sp() + 0x130);
                        f[13] = word(call, call.sp() + 0x138);
                        if (call.callGuest(8, 0x1c39c0, 0x1db159c)) // CDungeonMap::checkMask
                            return;
                    L1db159c:
                        w.dunMoveStatic[0] = 0;
                    }
                    r[2].ud[0] = sx(w.dunMoveStatic[0]);
                    r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                    w.dunMoveStatic[0] = r[2].uw[0];
                    r[1].ud[0] = 0x1dc0000;
                    r[2].ud[0] = sx(btActStatus(call.ram).attackRunning);
                    if (r[2].ud[0] == 0)
                    {
                        r[2].ud[0] = 0x1cc0000;
                        r[4].ud[0] = 0x1cbc540;
                        r[5].ud[0] = 0x8000;
                        if (call.callGuest(8, 0x12b870, 0x1db15d0)) // CGamePad::Down
                            return;
                    L1db15d0:
                        if (r[2].ud[0] != 0)
                        {
                            r[4] = {};
                            r[5].ud[0] = sx(0xffffffff);
                            r[6] = {};
                            if (call.callGuest(8, 0x15a6b0, 0x1db15ec)) // SndSePlay
                                return;
                        L1db15ec:
                            r[2].ud[0] = sx(world().dunItemSlot);
                            r[1].ud[0] = sd(r[2].ud[0]) < 2 ? 1 : 0;
                            if (r[1].ud[0] != 0)
                            {
                                r[2].ud[0] = 3;
                                world().dunItemSlot = r[2].uw[0];
                            }
                            else
                            {
                                r[2].ud[0] = sx(r[2].uw[0] - 0x1);
                                world().dunItemSlot = r[2].uw[0];
                            }
                            r[2].ud[0] = sx(world().dunItemSlot);
                            r[1].ud[0] = 0x1ec0000;
                            activeItem(call.ram).selectedSlot = r[2].uw[0];
                        }
                        r[2].ud[0] = 0x1cc0000;
                        r[4].ud[0] = 0x1cbc540;
                        r[5].ud[0] = 0x2000;
                        if (call.callGuest(8, 0x12b870, 0x1db1634)) // CGamePad::Down
                            return;
                    L1db1634:
                        if (r[2].ud[0] != 0)
                        {
                            r[4] = {};
                            r[5].ud[0] = sx(0xffffffff);
                            r[6] = {};
                            if (call.callGuest(8, 0x15a6b0, 0x1db1650)) // SndSePlay
                                return;
                        L1db1650:
                            r[3].ud[0] = sx(world().dunItemSlot);
                            r[2].ud[0] = sd(r[3].ud[0]) < 3 ? 1 : 0;
                            if (r[2].ud[0] == 0)
                            {
                                r[2].ud[0] = 1;
                                world().dunItemSlot = r[2].uw[0];
                            }
                            else
                            {
                                r[2].ud[0] = sx(r[3].uw[0] + 0x1);
                                world().dunItemSlot = r[2].uw[0];
                            }
                            r[2].ud[0] = sx(world().dunItemSlot);
                            r[1].ud[0] = 0x1ec0000;
                            activeItem(call.ram).selectedSlot = r[2].uw[0];
                        }
                    }
                    r[2].ud[0] = 0x1cc0000;
                    r[4].ud[0] = 0x1cbc540;
                    r[5].ud[0] = sx(w.dunMenuButton);
                    if (call.callGuest(8, 0x12b870, 0x1db1698)) // CGamePad::Down
                        return;
                L1db1698:
                    if (r[2].ud[0] != 0)
                    {
                        r[3].ud[0] = sx(world().dunLockOnIndex);
                        r[5].ud[0] = sx(0xffffffff);
                        if (r[3].ud[0] == r[5].ud[0])
                        {
                            r[4].ud[0] = sx(world().dunMainChara);
                            r[5].ud[0] = sx(call.sp() + 0x140);
                            if (call.callGuest(8, 0x1281b0, 0x1db16c0)) // CFrame::GetLWMatrix
                                return;
                        L1db16c0:
                            f[12] = word(call, call.sp() + 0x160);
                            f[13] = word(call, call.sp() + 0x168);
                            if (call.callGuest(8, 0x11dd40, 0x1db16d0)) // atan2f
                                return;
                        L1db16d0:
                            f[12] = f[0];
                            if (call.callGuest(8, 0x111240, 0x1db16dc)) // fptodp
                                return;
                        L1db16dc:
                            r[5].ud[0] = dword(call, call.gpRelative(-0x7fe8));
                            r[4] = r[2];
                            if (call.callGuest(8, 0x10fe10, 0x1db16ec)) // dpsub
                                return;
                        L1db16ec:
                            r[4] = r[2];
                            if (call.callGuest(8, 0x110648, 0x1db16f8)) // dptofp
                                return;
                        L1db16f8:
                            r[4].ud[0] = sx(world().dunCamera);
                            f[12] = f[0];
                            if (call.callGuest(8, 0x124b20, 0x1db1708)) // CCameraFollow::SetAngle
                                return;
                        L1db1708:
                            goto L1db1758;
                        }
                        r[2].ud[0] = sx(world().dunTarget);
                        if (r[2].ud[0] == 0)
                        {
                            if (r[3].ud[0] == r[5].ud[0])
                                goto L1db1758;
                            r[2].ud[0] = 1;
                            world().dunTarget = r[2].uw[0];
                            r[4].ud[0] = 0x11;
                            r[6] = {};
                            if (call.callGuest(8, 0x15a6b0, 0x1db173c)) // SndSePlay
                                return;
                        L1db173c:
                            goto L1db1758;
                        }
                        world().dunTarget = 0;
                        r[4].ud[0] = 2;
                        r[6] = {};
                        if (call.callGuest(8, 0x15a6b0, 0x1db1758)) // SndSePlay
                            return;
                    }
                L1db1758:
                    r[2].ud[0] = 0x1cc0000;
                    r[4].ud[0] = 0x1cbc540;
                    r[5].ud[0] = 4;
                    if (call.callGuest(8, 0x12b870, 0x1db176c)) // CGamePad::Down
                        return;
                L1db176c:
                    if (r[2].ud[0] != 0)
                    {
                        r[1].ud[0] = 0x1dc0000;
                        r[2].ud[0] = sx(btActStatus(call.ram).frozen);
                        if (r[2].ud[0] == 0)
                        {
                            r[2].ud[0] = sx(world().dunTarget);
                            if (r[2].ud[0] != 0)
                            {
                                r[3].ud[0] = sx(world().dunCursorTarget);
                                r[2].ud[0] = sx(world().dunCursorStep);
                                r[2].ud[0] = sx(r[2].uw[0] - 0x1);
                                r[2].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                                if (r[2].ud[0] == 0)
                                {
                                    world().dunCursorTarget = 0;
                                    r[4] = {};
                                    r[5] = {};
                                    if (call.callGuest(8, 0x1dc0160, 0x1db17bc)) // SetNearLockOnTarget
                                        return;
                                L1db17bc:
                                    world().dunCursorStep = r[2].uw[0];
                                    r[4].ud[0] = 0x11;
                                    r[5].ud[0] = sx(0xffffffff);
                                    r[6] = {};
                                    if (call.callGuest(8, 0x15a6b0, 0x1db17d4)) // SndSePlay
                                        return;
                                L1db17d4:
                                    goto L1db180c;
                                }
                                r[2].ud[0] = sx(r[3].uw[0] + 0x1);
                                world().dunCursorTarget = r[2].uw[0];
                                r[4].ud[0] = sx(world().dunCursorTarget);
                                r[5] = {};
                                if (call.callGuest(8, 0x1dc0160, 0x1db17f4)) // SetNearLockOnTarget
                                    return;
                            L1db17f4:
                                world().dunCursorStep = r[2].uw[0];
                                r[4].ud[0] = 0x11;
                                r[5].ud[0] = sx(0xffffffff);
                                r[6] = {};
                                if (call.callGuest(8, 0x15a6b0, 0x1db180c)) // SndSePlay
                                    return;
                            }
                        }
                    }
                L1db180c:
                    r[4].ud[0] = sx(world().dunNumber);
                    r[5] = {};
                    if (call.callGuest(8, 0x1afe90, 0x1db181c)) // SetBattleStyle
                        return;
                L1db181c:
                    r[2].ud[0] = 0x42700000;
                    f[1] = r[2].uw[0];
                    {
                        const bool c = bozo::ps2f::le(f[0], f[1]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L1db186c;
                    }
                    f[0] = 0;
                    {
                        const bool c = bozo::ps2f::eq(f[0], f[21]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L1db186c;
                    }
                    {
                        const bool c = bozo::ps2f::eq(f[0], f[20]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L1db186c;
                    }
                    r[2].ud[0] = 0x12;
                    r[1].ud[0] = 0x1dc0000;
                    btActStatus(call.ram).motion = r[2].uw[0];
                L1db186c:
                    r[2].ud[0] = sx(world().dunTarget);
                    if (r[2].ud[0] != 0)
                    {
                        r[3].ud[0] = sx(world().dunLockOnIndex);
                        r[2].ud[0] = 0x3510;
                        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                        r[2].ud[0] = sx(world().nowMonstorUnit);
                        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                        r[1].ud[0] = 0x10000;
                        r[1].ud[0] = r[1].ud[0] | 0xfcd0;
                        r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                        r[5].ud[0] = sx(call.sp() + 0x180);
                        r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
                        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xa0));
                        if (call.callGuest(8, r[25].uw[0], 0x1db18ac))
                            return;
                    L1db18ac:
                        f[1] = word(call, call.sp() + 0xb0);
                        f[0] = word(call, call.sp() + 0x180);
                        f[12] = bozo::fsub(call.ctx, f[1], f[0]);
                        r[16].ud[0] = sx(call.sp() + 0xb8);
                        f[1] = word(call, r[16].uw[0]);
                        r[17].ud[0] = sx(call.sp() + 0x188);
                        f[0] = word(call, r[17].uw[0]);
                        f[13] = bozo::fsub(call.ctx, f[1], f[0]);
                        if (call.callGuest(8, 0x11dd40, 0x1db18d4)) // atan2f
                            return;
                    L1db18d4:
                        f[1] = word(call, call.sp() + 0x180);
                        f[0] = word(call, call.sp() + 0xb0);
                        f[12] = bozo::fsub(call.ctx, f[1], f[0]);
                        f[1] = word(call, r[17].uw[0]);
                        f[0] = word(call, r[16].uw[0]);
                        f[13] = bozo::fsub(call.ctx, f[1], f[0]);
                        if (call.callGuest(8, 0x11dd40, 0x1db18f4)) // atan2f
                            return;
                    L1db18f4:
                        f[23] = f[0];
                        r[1].ud[0] = 0x1dc0000;
                        f[0] = btActStatus(call.ram).moveDist;
                        f[14] = 0;
                        {
                            const bool c = bozo::ps2f::le(f[0], f[14]);
                            call.leaveCondition(c);
                            if (c)
                                goto L1db1934;
                        }
                        f[12] = f[14];
                        r[4].ud[0] = sx(world().dunMainChara);
                        f[13] = f[23];
                        if (call.callGuest(8, 0x128dc0, 0x1db192c)) // CFrame::SetRotation
                            return;
                    L1db192c:
                        goto L1db1960;
                    L1db1934:
                        f[22] = f[14];
                        r[4].ud[0] = sx(world().dunMainChara);
                        f[12] = f[23];
                        if (call.callGuest(8, 0x140810, 0x1db1948)) // unitRotation
                            return;
                    L1db1948:
                        f[14] = f[22];
                        r[4].ud[0] = sx(world().dunMainChara);
                        f[12] = f[22];
                        f[13] = f[0];
                        if (call.callGuest(8, 0x128dc0, 0x1db1960)) // CFrame::SetRotation
                            return;
                    L1db1960:
                        r[1].ud[0] = 0x1dc0000;
                        r[2].ud[0] = sx(btActStatus(call.ram).attackRunning);
                        if (r[2].ud[0] == 0)
                        {
                            r[2].ud[0] = 0x12;
                            r[1].ud[0] = 0x1dc0000;
                            btActStatus(call.ram).motion = r[2].uw[0];
                            f[0] = gpWord(call, -0x7ba0);
                            r[1].ud[0] = 0x1ea0000;
                            r[2].ud[0] = sx(charaMain(call.ram).keyData);
                            word(call, r[2].uw[0] + 0x128) = f[0];
                            f[12] = f[21];
                            f[13] = f[20];
                            if (call.callGuest(8, 0x11dd40, 0x1db199c)) // atan2f
                                return;
                        L1db199c:
                            f[0] = bozo::fsub(call.ctx, f[23], f[0]);
                            f[1] = gpWord(call, -0x7b9c);
                            {
                                const bool c = bozo::ps2f::lt(f[0], f[1]);
                                call.leaveCondition(c);
                                if (!c)
                                    goto L1db19bc;
                            }
                            f[1] = gpWord(call, -0x7b98);
                            f[0] = bozo::fadd(call.ctx, f[0], f[1]);
                        L1db19bc:
                            f[1] = gpWord(call, -0x7bbc);
                            {
                                const bool c = bozo::ps2f::le(f[0], f[1]);
                                call.leaveCondition(c);
                                if (c)
                                    goto L1db19d8;
                            }
                            f[1] = gpWord(call, -0x7b98);
                            f[0] = bozo::fsub(call.ctx, f[0], f[1]);
                        L1db19d8:
                            r[4].ud[0] = 0x12;
                            f[1] = gpWord(call, -0x7b94);
                            {
                                const bool c = bozo::ps2f::le(f[0], f[1]);
                                call.leaveCondition(c);
                                if (c)
                                    goto L1db1a08;
                            }
                            f[1] = gpWord(call, -0x7cf8);
                            {
                                const bool c = bozo::ps2f::lt(f[0], f[1]);
                                call.leaveCondition(c);
                                if (!c)
                                    goto L1db1a08;
                            }
                            r[4].ud[0] = 0x15;
                        L1db1a08:
                            f[1] = gpWord(call, -0x7b90);
                            {
                                const bool c = bozo::ps2f::lt(f[0], f[1]);
                                call.leaveCondition(c);
                                if (c)
                                    goto L1db1a30;
                            }
                            f[1] = gpWord(call, -0x7b8c);
                            {
                                const bool c = bozo::ps2f::le(f[0], f[1]);
                                call.leaveCondition(c);
                                if (c)
                                    goto L1db1a34;
                            }
                        L1db1a30:
                            r[4].ud[0] = 0x16;
                        L1db1a34:
                            f[1] = gpWord(call, -0x7cf8);
                            {
                                const bool c = bozo::ps2f::le(f[0], f[1]);
                                call.leaveCondition(c);
                                if (c)
                                    goto L1db1a60;
                            }
                            f[1] = gpWord(call, -0x7b8c);
                            {
                                const bool c = bozo::ps2f::lt(f[0], f[1]);
                                call.leaveCondition(c);
                                if (!c)
                                    goto L1db1a60;
                            }
                            r[4].ud[0] = 0x13;
                        L1db1a60:
                            f[1] = gpWord(call, -0x7b94);
                            {
                                const bool c = bozo::ps2f::lt(f[0], f[1]);
                                call.leaveCondition(c);
                                if (!c)
                                    goto L1db1a8c;
                            }
                            f[1] = gpWord(call, -0x7b90);
                            {
                                const bool c = bozo::ps2f::le(f[0], f[1]);
                                call.leaveCondition(c);
                                if (c)
                                    goto L1db1a8c;
                            }
                            r[4].ud[0] = 0x14;
                        L1db1a8c:
                            r[1].ud[0] = 0x1dc0000;
                            f[1] = btActStatus(call.ram).moveDist;
                            f[0] = 0;
                            {
                                const bool c = bozo::ps2f::le(f[1], f[0]);
                                call.leaveCondition(c);
                                if (c)
                                    goto L1db1af8;
                            }
                            r[1].ud[0] = 0x1dc0000;
                            btActStatus(call.ram).motion = r[4].uw[0];
                            f[1] = gpWord(call, -0x7ba0);
                            r[1].ud[0] = 0x1dc0000;
                            f[0] = btActStatus(call.ram).moveDist;
                            f[1] = bozo::fadd(call.ctx, f[1], f[0]);
                            r[2].ud[0] = 0x3f800000;
                            f[0] = r[2].uw[0];
                            {
                                const bool c = bozo::ps2f::lt(f[1], f[0]);
                                call.leaveCondition(c);
                                if (c)
                                    goto L1db1ae4;
                            }
                            f[1] = f[0];
                        L1db1ae4:
                            r[1].ud[0] = 0x1ea0000;
                            r[3].ud[0] = sx(charaMain(call.ram).keyData);
                            r[2].ud[0] = sx(r[4].uw[0] << 4);
                            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                            word(call, r[2].uw[0] + 0x8) = f[1];
                        }
                    }
                L1db1af8:
                    r[2].ud[0] = sx(world().dunStatus);
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[2].uw[0])));
                    r[2].ud[0] = 1;
                    if (r[3].ud[0] == r[2].ud[0])
                    {
                        r[1].ud[0] = 0x1dc0000;
                        r[3].ud[0] = sx(btActStatus(call.ram).attackKind);
                        r[2].ud[0] = 0xc;
                        if (r[3].ud[0] == r[2].ud[0])
                        {
                            f[0] = 0;
                            {
                                const bool c = bozo::ps2f::eq(f[0], f[21]);
                                call.leaveCondition(c);
                                if (!c)
                                    goto L1db1b48;
                            }
                            {
                                const bool c = bozo::ps2f::eq(f[0], f[20]);
                                call.leaveCondition(c);
                                if (c)
                                    goto L1db1b84;
                            }
                        L1db1b48:
                            f[12] = f[21];
                            f[13] = f[20];
                            if (call.callGuest(8, 0x11dd40, 0x1db1b58)) // atan2f
                                return;
                        L1db1b58:
                            r[4].ud[0] = sx(world().dunMainChara);
                            f[12] = f[0];
                            if (call.callGuest(8, 0x140810, 0x1db1b68)) // unitRotation
                                return;
                        L1db1b68:
                            f[12] = 0;
                            f[14] = f[12];
                            r[4].ud[0] = sx(world().dunMainChara);
                            f[13] = f[0];
                            if (call.callGuest(8, 0x128dc0, 0x1db1b84)) // CFrame::SetRotation
                                return;
                        }
                    }
                L1db1b84:
                    r[2].ud[0] = 0x1cc0000;
                    r[4].ud[0] = 0x1cbc540;
                    r[5].ud[0] = 8;
                    if (call.callGuest(8, 0x12b810, 0x1db1b98)) // CGamePad::On
                        return;
                L1db1b98:
                    if (r[2].ud[0] != 0)
                    {
                        r[2].ud[0] = sx(world().dunTarget);
                        if (r[2].ud[0] != 0)
                        {
                            r[1].ud[0] = 0x1dc0000;
                            r[2].ud[0] = sx(btActStatus(call.ram).frozen);
                            if (r[2].ud[0] == 0)
                            {
                                r[1].ud[0] = 0x1dc0000;
                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(btActStatus(call.ram).inHealZone));
                                if (r[2].ud[0] == 0)
                                {
                                    r[1].ud[0] = 0x1dc0000;
                                    r[2].ud[0] = sx(btActStatus(call.ram).attackRunning);
                                    if (r[2].ud[0] == 0)
                                    {
                                        r[2].ud[0] = 6;
                                        r[1].ud[0] = 0x1dc0000;
                                        btActStatus(call.ram).attackRunning = r[2].uw[0];
                                        r[2].ud[0] = 8;
                                        r[1].ud[0] = 0x1dc0000;
                                        btActStatus(call.ram).attackKind = r[2].uw[0];
                                        r[2].ud[0] = 1;
                                        world().dunBattleTold = r[2].uw[0];
                                    }
                                }
                            }
                        }
                    }
                    r[1].ud[0] = 0x1dc0000;
                    r[3].ud[0] = sx(btActStatus(call.ram).attackRunning);
                    r[2].ud[0] = 6;
                    if (r[3].ud[0] == r[2].ud[0])
                    {
                        r[2].ud[0] = sx(world().dunTarget);
                        if (r[2].ud[0] == 0)
                        {
                            r[1].ud[0] = 0x1dc0000;
                            btActStatus(call.ram).attackRunning = 0;
                            r[2].ud[0] = 0x12;
                            r[1].ud[0] = 0x1dc0000;
                            btActStatus(call.ram).attackKind = r[2].uw[0];
                        }
                        r[1].ud[0] = 0x1dc0000;
                        r[3].ud[0] = sx(btActStatus(call.ram).attackKind);
                        r[2].ud[0] = 8;
                        if (r[3].ud[0] == r[2].ud[0])
                        {
                            r[1].ud[0] = 0x1dc0000;
                            btActStatus(call.ram).motion = r[2].uw[0];
                            r[1].ud[0] = 0x1ea0000;
                            r[2].ud[0] = sx(charaMain(call.ram).keyData);
                            f[0] = word(call, r[2].uw[0] + 0x84);
                            f[1] = bozo::ps2f::fromInt(f[0]);
                            r[1].ud[0] = 0x1ea0000;
                            f[2] = charaMain(call.ram).motionFrame;
                            r[2].ud[0] = 0x3f800000;
                            f[0] = r[2].uw[0];
                            f[0] = bozo::fsub(call.ctx, f[1], f[0]);
                            {
                                const bool c = bozo::ps2f::lt(f[2], f[0]);
                                call.leaveCondition(c);
                                if (c)
                                    goto L1db1cb0;
                            }
                            {
                                const bool c = bozo::ps2f::lt(f[2], f[1]);
                                call.leaveCondition(c);
                                if (!c)
                                    goto L1db1cb0;
                            }
                            r[2].ud[0] = 9;
                            r[1].ud[0] = 0x1dc0000;
                            btActStatus(call.ram).attackKind = r[2].uw[0];
                            r[1].ud[0] = 0x1dc0000;
                            btActStatus(call.ram).motion = r[2].uw[0];
                            r[2].ud[0] = 1;
                            world().dunBattleTold = r[2].uw[0];
                        }
                    L1db1cb0:
                        r[1].ud[0] = 0x1dc0000;
                        r[3].ud[0] = sx(btActStatus(call.ram).attackKind);
                        r[2].ud[0] = 9;
                        if (r[3].ud[0] == r[2].ud[0])
                        {
                            r[1].ud[0] = 0x1dc0000;
                            btActStatus(call.ram).motion = r[2].uw[0];
                            r[2].ud[0] = 5;
                            r[1].ud[0] = 0x1dc0000;
                            btActStatus(call.ram).word60 = r[2].uw[0];
                            r[2].ud[0] = 0x1cc0000;
                            r[4].ud[0] = 0x1cbc540;
                            r[5].ud[0] = 8;
                            if (call.callGuest(8, 0x12b810, 0x1db1cec)) // CGamePad::On
                                return;
                        L1db1cec:
                            if (r[2].ud[0] == 0)
                            {
                                r[2].ud[0] = 0xa;
                                r[1].ud[0] = 0x1dc0000;
                                btActStatus(call.ram).attackKind = r[2].uw[0];
                                r[1].ud[0] = 0x1dc0000;
                                btActStatus(call.ram).motion = r[2].uw[0];
                                r[2].ud[0] = 1;
                                world().dunBattleTold = r[2].uw[0];
                            }
                        }
                        r[1].ud[0] = 0x1dc0000;
                        r[3].ud[0] = sx(btActStatus(call.ram).attackKind);
                        r[2].ud[0] = 0xa;
                        if (r[3].ud[0] == r[2].ud[0])
                        {
                            r[1].ud[0] = 0x1dc0000;
                            btActStatus(call.ram).motion = r[2].uw[0];
                            r[1].ud[0] = 0x1ea0000;
                            r[2].ud[0] = sx(charaMain(call.ram).keyData);
                            f[0] = word(call, r[2].uw[0] + 0xa4);
                            f[1] = bozo::ps2f::fromInt(f[0]);
                            r[1].ud[0] = 0x1ea0000;
                            f[2] = charaMain(call.ram).motionFrame;
                            r[2].ud[0] = 0x3fc00000;
                            f[0] = r[2].uw[0];
                            f[0] = bozo::fsub(call.ctx, f[1], f[0]);
                            {
                                const bool c = bozo::ps2f::lt(f[2], f[0]);
                                call.leaveCondition(c);
                                if (c)
                                    goto L1db1d7c;
                            }
                            {
                                const bool c = bozo::ps2f::lt(f[2], f[1]);
                                call.leaveCondition(c);
                                if (!c)
                                    goto L1db1d7c;
                            }
                            r[1].ud[0] = 0x1dc0000;
                            btActStatus(call.ram).attackRunning = 0;
                        }
                    }
                L1db1d7c:
                    r[2].ud[0] = sx(world().nowMonstorUnit);
                    r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, pendingEvent, call.ram, r[2].uw[0]));
                    r[2].ud[0] = sx(0xffffffff);
                    if (r[3].ud[0] != r[2].ud[0])
                    {
                        r[1].ud[0] = 0x1d50000;
                        btEventInfo(call.ram).nextEvent = r[3].uw[0];
                        r[2].ud[0] = 1;
                        r[1].ud[0] = 0x1d50000;
                        btEventInfo(call.ram).scriptReload = r[2].uw[0];
                        if (call.callGuest(8, 0x1dc1300, 0x1db1dac)) // ResetStatusInfo
                            return;
                    L1db1dac:
                        r[2].ud[0] = 1;
                        w.dunPaused = r[2].uw[0];
                        if (call.callGuest(8, 0x1896d0, 0x1db1dbc)) // EdFadeInit
                            return;
                    L1db1dbc:
                        f[13] = 0;
                        f[12] = f[13];
                        f[14] = f[13];
                        r[4].ud[0] = 0x78;
                        if (call.callGuest(8, 0x189790, 0x1db1dd8)) // EdFadeOut
                            return;
                    L1db1dd8:
                        r[1].ud[0] = 0x1d50000;
                        btEventInfo(call.ram).fadeBetween = 0;
                        r[2].ud[0] = 0x226;
                        w.dunMode = r[2].uw[0];
                        goto L1db7268;
                    }
                    r[4].ud[0] = sx(world().dunStatus);
                    if (call.callGuest(8, 0x1be890, 0x1db1dfc)) // CUserStatus::CheckLife
                        return;
                L1db1dfc:
                    if (r[2].ud[0] != 0)
                    {
                        r[1].ud[0] = 0x1dc0000;
                        r[2].ud[0] = sx(btActStatus(call.ram).attackRunning);
                        if (r[2].ud[0] == 0)
                        {
                            r[4].ud[0] = sx(world().nowMonstorUnit);
                            if (call.callGuest(8, 0x1d7f30, 0x1db1e20)) // CMonstorUnit::CheckEventFlag2
                                return;
                        L1db1e20:
                            r[3].ud[0] = sx(0xffffffff);
                            if (r[2].ud[0] != r[3].ud[0])
                            {
                                r[1].ud[0] = 0x1d50000;
                                btEventInfo(call.ram).nextEvent = r[2].uw[0];
                                r[1].ud[0] = 0x1d50000;
                                btEventInfo(call.ram).scriptReload = 0;
                                r[2].ud[0] = 0x190;
                                w.dunMode = r[2].uw[0];
                                goto L1db7268;
                            }
                        }
                    }
                    r[4].ud[0] = sx(world().dunStatus);
                    if (call.callGuest(8, 0x1be890, 0x1db1e58)) // CUserStatus::CheckLife
                        return;
                L1db1e58:
                    if (r[2].ud[0] != 0)
                    {
                        r[1].ud[0] = 0x1dc0000;
                        r[2].ud[0] = sx(btActStatus(call.ram).attackRunning);
                        if (r[2].ud[0] == 0)
                        {
                            r[4].ud[0] = sx(world().nowMonstorUnit);
                            if (call.callGuest(8, 0x1d7a40, 0x1db1e7c)) // CMonstorUnit::GetMonstorNum
                                return;
                        L1db1e7c:
                            if (sd(r[2].ud[0]) <= 0)
                            {
                                r[1].ud[0] = 0x1d50000;
                                r[2].ud[0] = sx(btEventInfo(call.ram).clearEvent);
                                r[3].ud[0] = sx(0xffffffff);
                                if (r[2].ud[0] != r[3].ud[0])
                                {
                                    r[1].ud[0] = 0x1d50000;
                                    btEventInfo(call.ram).nextEvent = r[2].uw[0];
                                    r[1].ud[0] = 0x1d50000;
                                    r[2].ud[0] = sx(btEventInfo(call.ram).clearReload);
                                    r[1].ud[0] = 0x1d50000;
                                    btEventInfo(call.ram).scriptReload = r[2].uw[0];
                                    r[1].ud[0] = 0x1d50000;
                                    btEventInfo(call.ram).clearEvent = r[3].uw[0];
                                    r[1].ud[0] = 0x1d50000;
                                    btEventInfo(call.ram).clearReload = 0;
                                    r[2].ud[0] = 0x1dc0000;
                                    r[4].ud[0] = 0x1dc2f10;
                                    if (call.callGuest(8, 0x104698, 0x1db1ed0)) // printf
                                        return;
                                L1db1ed0:
                                    r[2].ud[0] = 0x190;
                                    w.dunMode = r[2].uw[0];
                                    goto L1db7268;
                                }
                            }
                        }
                    }
                    r[4].ud[0] = sx(world().nowDngMap);
                    if (call.callGuest(8, 0x1c7d80, 0x1db1eec)) // CDungeonMap::DistTrapCircle
                        return;
                L1db1eec:
                    if (r[2].ud[0] != 0)
                    {
                        r[4] = r[2];
                        if (call.callGuest(8, 0x1dbfa70, 0x1db1f00)) // Run_TrapCircle
                            return;
                    L1db1f00:
                        r[4].ud[0] = sx(r[2].uw[0] + 0x12c);
                        r[5].ud[0] = 0x96;
                        r[6].ud[0] = 8;
                        r[7] = {};
                        r[8] = {};
                        r[9] = {};
                        if (call.callGuest(8, 0x160650, 0x1db1f20)) // SetSystemMes
                            return;
                    L1db1f20:
                        r[2].ud[0] = 0x96;
                        r[1].ud[0] = 0x1ea0000;
                        dngMessMan(call.ram).holdFrames = r[2].uw[0];
                    }
                    r[4].ud[0] = sx(world().dunStatus);
                    if (call.callGuest(8, 0x1be890, 0x1db1f38)) // CUserStatus::CheckLife
                        return;
                L1db1f38:
                    if (r[2].ud[0] != 0)
                    {
                        r[4].ud[0] = sx(world().dunRandomItem);
                        if (call.callGuest(8, 0x1d6f40, 0x1db1f4c)) // CRandomItem::checkErr
                            return;
                    L1db1f4c:
                        r[16] = r[2];
                        if (r[16].ud[0] != 0)
                        {
                            if (call.callGuest(8, 0x1600d0, 0x1db1f60)) // ClearSystemMes
                                return;
                        L1db1f60:
                            r[2].ud[0] = 1;
                            if (r[16].ud[0] == r[2].ud[0])
                            {
                                r[4].ud[0] = 0x48;
                                r[5].ud[0] = 0x78;
                                r[6].ud[0] = 8;
                                r[7] = {};
                                r[8] = {};
                                r[9] = {};
                                if (call.callGuest(8, 0x160650, 0x1db1f8c)) // SetSystemMes
                                    return;
                            }
                        L1db1f8c:
                            r[2].ud[0] = 2;
                            if (r[16].ud[0] == r[2].ud[0])
                            {
                                r[4].ud[0] = 0x51;
                                r[5].ud[0] = 0x78;
                                r[6].ud[0] = 8;
                                r[7] = {};
                                r[8] = {};
                                r[9] = {};
                                if (call.callGuest(8, 0x160650, 0x1db1fb8)) // SetSystemMes
                                    return;
                            }
                        L1db1fb8:
                            r[2].ud[0] = 0x78;
                            r[1].ud[0] = 0x1ea0000;
                            dngMessMan(call.ram).holdFrames = r[2].uw[0];
                            goto L1db7268;
                        }
                        r[4].ud[0] = sx(world().dunRandomItem);
                        if (call.callGuest(8, 0x1d6ef0, 0x1db1fd8)) // CRandomItem::checkEvent
                            return;
                    L1db1fd8:
                        r[16] = r[2];
                        r[2].ud[0] = sx(0xffffffff);
                        if (r[16].ud[0] != r[2].ud[0])
                        {
                            r[4].ud[0] = sx(r[16].uw[0] - 0xc3);
                            r[1].ud[0] = r[4].ud[0] < 0xc ? 1 : 0;
                            if (r[1].ud[0] != 0)
                            {
                                r[2].ud[0] = 0x1dc0000;
                                r[3].ud[0] = 0x1dc3070;
                                r[2].ud[0] = sx(r[4].uw[0] << 2);
                                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                r[2].ud[0] = sx(word(call, r[2].uw[0]));
                                {
                                    const uint32_t target = r[2].uw[0];
                                    if (call.checkpoint(8, target))
                                        return;
                                    if (call.jump(target))
                                        return;
                                    switch (target)
                                    {
                                    case 0x1db2014: goto L1db2014;
                                    case 0x1db2044: goto L1db2044;
                                    default: break;
                                    }
                                    call.tailCall(target); // none of the cases: dispatched (bozo_call_indirect)
                                    return;
                                }
                            L1db2014:
                                r[4].ud[0] = sx(world().dunStatus);
                                r[5] = r[16];
                                r[6] = {};
                                if (call.callGuest(8, 0x1be060, 0x1db2028)) // CDngStatusData::GetItem
                                    return;
                            L1db2028:
                                r[4] = r[16];
                                if (call.callGuest(8, 0x1d3560, 0x1db2034)) // BtGetGateKey_Init
                                    return;
                            L1db2034:
                                r[2].ud[0] = 0x1fe;
                                w.dunMode = r[2].uw[0];
                                goto L1db207c;
                            }
                        L1db2044:
                            r[4].ud[0] = sx(world().dunNumber);
                            r[5] = r[16];
                            if (call.callGuest(8, 0x1d3a70, 0x1db2054)) // BtGetAttach_Init
                                return;
                        L1db2054:
                            r[2].ud[0] = 0x78;
                            r[1].ud[0] = 0x1ea0000;
                            dngMessMan(call.ram).holdFrames = r[2].uw[0];
                            r[4].ud[0] = 0xdf;
                            r[5].ud[0] = sx(0xffffffff);
                            r[6] = {};
                            if (call.callGuest(8, 0x15a6b0, 0x1db2074)) // SndSePlay
                                return;
                        L1db2074:
                            if (call.callGuest(8, 0x1dbe970, 0x1db207c)) // autoCamTrial
                                return;
                        }
                    }
                L1db207c:
                    r[4].ud[0] = sx(world().dunStatus);
                    if (call.callGuest(8, 0x1be890, 0x1db2088)) // CUserStatus::CheckLife
                        return;
                L1db2088:
                    if (r[2].ud[0] != 0)
                    {
                        r[2].ud[0] = 0x1eb0000;
                        r[4].ud[0] = 0x1ea8300;
                        if (call.callGuest(8, 0x1d79e0, 0x1db20a0)) // CStealItem::checkEvent
                            return;
                    L1db20a0:
                        r[3].ud[0] = sx(0xffffffff);
                        if (r[2].ud[0] != r[3].ud[0])
                        {
                            r[4].ud[0] = sx(world().dunNumber);
                            r[5] = r[2];
                            if (call.callGuest(8, 0x1d3a70, 0x1db20bc)) // BtGetAttach_Init
                                return;
                        L1db20bc:
                            r[2].ud[0] = 0x78;
                            r[1].ud[0] = 0x1ea0000;
                            dngMessMan(call.ram).holdFrames = r[2].uw[0];
                            r[4].ud[0] = 0xdf;
                            r[5].ud[0] = sx(0xffffffff);
                            r[6] = {};
                            if (call.callGuest(8, 0x15a6b0, 0x1db20dc)) // SndSePlay
                                return;
                        L1db20dc:
                            if (call.callGuest(8, 0x1dbe970, 0x1db20e4)) // autoCamTrial
                                return;
                        }
                    }
                L1db20e4:
                    r[1].ud[0] = 0x1dc0000;
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(btActStatus(call.ram).padOn));
                    if (r[2].ud[0] != 0)
                    {
                        r[1].ud[0] = 0x1dc0000;
                        r[2].ud[0] = sx(btActStatus(call.ram).frozen);
                        if (r[2].ud[0] == 0)
                        {
                            r[4].ud[0] = sx(world().dunEventMan);
                            r[5].ud[0] = sx(call.sp() + 0xb0);
                            if (call.callGuest(8, 0x1ccde0, 0x1db2114)) // CDungeonEventMan::SearchDataSlotPos2
                                return;
                        L1db2114:
                            r[16] = r[2];
                            if (r[16].ud[0] != 0)
                            {
                                r[2].ud[0] = sx(word(call, r[16].uw[0]));
                                r[3].ud[0] = sx(word(call, r[2].uw[0] + 0x2c));
                                r[2].ud[0] = sx(0xffffffff);
                                if (r[3].ud[0] != r[2].ud[0])
                                {
                                    r[2].ud[0] = sx(world().dunStatus);
                                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[2].uw[0])));
                                    r[3].ud[0] = sx(word(call, r[16].uw[0] + 0x3c));
                                    if (r[3].ud[0] == r[2].ud[0])
                                    {
                                        r[16] = {};
                                    }
                                }
                            }
                            r[3].ud[0] = sx(0xffffffff);
                            r[1].ud[0] = 0x1d50000;
                            btEventInfo(call.ram).nextEvent = r[3].uw[0];
                            if (r[16].ud[0] != 0)
                            {
                                r[2].ud[0] = sx(word(call, r[16].uw[0]));
                                r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x20));
                                if (r[2].ud[0] != r[3].ud[0])
                                {
                                    r[1].ud[0] = 0x1d50000;
                                    btEventInfo(call.ram).nextEvent = r[2].uw[0];
                                    r[2].ud[0] = sx(word(call, r[16].uw[0]));
                                    r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x38));
                                    r[1].ud[0] = 0x1d50000;
                                    btEventInfo(call.ram).scriptReload = r[2].uw[0];
                                    r[2].ud[0] = 1;
                                    r[1].ud[0] = 0x1d50000;
                                    btEventInfo(call.ram).eventStarted = r[2].uw[0];
                                    r[1].ud[0] = 0x1d50000;
                                    btEventInfo(call.ram).actionMode = 0;
                                    r[4].ud[0] = sx(call.sp() + 0x190);
                                    r[5].ud[0] = sx(r[16].uw[0] + 0x10);
                                    if (call.callGuest(8, 0x121830, 0x1db21ac)) // sceVu0CopyVector
                                        return;
                                L1db21ac:
                                    r[4].ud[0] = sx(call.sp() + 0x1a0);
                                    r[5].ud[0] = sx(r[16].uw[0] + 0x20);
                                    if (call.callGuest(8, 0x121830, 0x1db21bc)) // sceVu0CopyVector
                                        return;
                                L1db21bc:
                                    r[2].ud[0] = 0x1d50000;
                                    r[4].ud[0] = 0x1d56740;
                                    r[5].ud[0] = sx(call.sp() + 0x190);
                                    if (call.callGuest(8, 0x121830, 0x1db21d0)) // sceVu0CopyVector
                                        return;
                                L1db21d0:
                                    r[2].ud[0] = 0x1d50000;
                                    r[4].ud[0] = 0x1d56750;
                                    r[5].ud[0] = sx(call.sp() + 0x1a0);
                                    if (call.callGuest(8, 0x121830, 0x1db21e4)) // sceVu0CopyVector
                                        return;
                                }
                            }
                        L1db21e4:
                            r[1].ud[0] = 0x1d50000;
                            r[2].ud[0] = sx(btEventInfo(call.ram).nextEvent);
                            r[3].ud[0] = sx(0xffffffff);
                            if (r[2].ud[0] != r[3].ud[0])
                            {
                                r[2].ud[0] = sx(word(call, r[16].uw[0]));
                                r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x2c));
                                if (r[2].ud[0] != r[3].ud[0])
                                {
                                    r[2].ud[0] = 0x1cc0000;
                                    r[4].ud[0] = 0x1cbc540;
                                    r[5].ud[0] = sx(world().dunActionButton);
                                    if (call.callGuest(8, 0x12b870, 0x1db221c)) // CGamePad::Down
                                        return;
                                L1db221c:
                                    if (r[2].ud[0] != 0)
                                    {
                                        r[2].ud[0] = sx(world().dunStatus);
                                        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[2].uw[0])));
                                        r[2].ud[0] = sx(word(call, r[16].uw[0]));
                                        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x2c));
                                        if (r[3].ud[0] == r[2].ud[0])
                                        {
                                            word(call, r[16].uw[0] + 0x3c) = r[3].uw[0];
                                        }
                                        r[2].ud[0] = 0x190;
                                        w.dunMode = r[2].uw[0];
                                        r[1].ud[0] = 0x1d50000;
                                        btEventInfo(call.ram).actionMode = 0;
                                        r[2].ud[0] = 1;
                                        r[1].ud[0] = 0x1d50000;
                                        btEventInfo(call.ram).charaHelp = r[2].uw[0];
                                    }
                                }
                                r[2].ud[0] = sx(word(call, r[16].uw[0]));
                                r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x24));
                                if (r[2].ud[0] != 0)
                                {
                                    if (call.callGuest(8, 0x1896d0, 0x1db2274)) // EdFadeInit
                                        return;
                                L1db2274:
                                    f[12] = 0;
                                    f[13] = f[12];
                                    f[14] = f[12];
                                    r[4].ud[0] = 0x78;
                                    if (call.callGuest(8, 0x189790, 0x1db2290)) // EdFadeOut
                                        return;
                                L1db2290:
                                    r[1].ud[0] = 0x1d50000;
                                    btEventInfo(call.ram).eventStarted = 0;
                                    r[2].ud[0] = 0x1f4;
                                    w.dunMode = r[2].uw[0];
                                    goto L1db7268;
                                }
                                r[2].ud[0] = sx(word(call, r[16].uw[0] + 0x30));
                                if (r[2].ud[0] != 0)
                                {
                                    r[2].ud[0] = 0x1cc0000;
                                    r[4].ud[0] = 0x1cbc540;
                                    r[5].ud[0] = 0x80;
                                    if (call.callGuest(8, 0x12b870, 0x1db22c8)) // CGamePad::Down
                                        return;
                                L1db22c8:
                                    if (r[2].ud[0] != 0)
                                    {
                                        r[2].ud[0] = 0x190;
                                        w.dunMode = r[2].uw[0];
                                        r[2].ud[0] = 2;
                                        r[1].ud[0] = 0x1d50000;
                                        btEventInfo(call.ram).actionMode = r[2].uw[0];
                                        goto L1db7268;
                                    }
                                }
                                r[2].ud[0] = 0x1cc0000;
                                r[4].ud[0] = 0x1cbc540;
                                r[5].ud[0] = sx(world().dunActionButton);
                                if (call.callGuest(8, 0x12b870, 0x1db2300)) // CGamePad::Down
                                    return;
                            L1db2300:
                                if (r[2].ud[0] != 0)
                                {
                                    r[2].ud[0] = 0x190;
                                    w.dunMode = r[2].uw[0];
                                    r[2].ud[0] = 1;
                                    r[1].ud[0] = 0x1d50000;
                                    btEventInfo(call.ram).actionMode = r[2].uw[0];
                                    goto L1db7268;
                                }
                            }
                        }
                    }
                    r[1].ud[0] = 0x1dc0000;
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(btActStatus(call.ram).inHealZone));
                    if (r[2].ud[0] != 0)
                    {
                        r[1].ud[0] = 0x1dc0000;
                        btActStatus(call.ram).attackRunning = 0;
                        r[1].ud[0] = 0x1dc0000;
                        btActStatus(call.ram).effectState = 0;
                        r[1].ud[0] = 0x1dc0000;
                        btActStatus(call.ram).jumping = 0;
                        r[1].ud[0] = 0x1dc0000;
                        btActStatus(call.ram).attackProtect = 0;
                        r[2].ud[0] = 1;
                        r[1].ud[0] = 0x1dc0000;
                        btActStatus(call.ram).padOn = static_cast<uint16_t>(r[2].uw[0]);
                        r[1].ud[0] = 0x1dc0000;
                        btActStatus(call.ram).attackKind = 0;
                        r[2].ud[0] = 0x42c80000;
                        r[1].ud[0] = 0x1dc0000;
                        btActStatus(call.ram).gauge = r[2].uw[0];
                        r[1].ud[0] = 0x1dc0000;
                        btActStatus(call.ram).ozumondPending = 0;
                        if (call.callGuest(8, 0x1dc1400, 0x1db2384)) // ResetMovePower
                            return;
                    }
                L1db2384:
                    r[2].ud[0] = sx(world().dunActionButton);
                    r[5].ud[0] = r[2].ud[0] | 0x80;
                    r[2].ud[0] = 0x1cc0000;
                    r[4].ud[0] = 0x1cbc540;
                    if (call.callGuest(8, 0x12b870, 0x1db239c)) // CGamePad::Down
                        return;
                L1db239c:
                    if (r[2].ud[0] != 0)
                    {
                        r[1].ud[0] = 0x1dc0000;
                        r[2].ud[0] = sx(btActStatus(call.ram).frozen);
                        if (r[2].ud[0] == 0)
                        {
                            r[1].ud[0] = 0x1dc0000;
                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(btActStatus(call.ram).inHealZone));
                            if (r[2].ud[0] != 0)
                            {
                                r[4].ud[0] = 0x47;
                                r[5].ud[0] = 0x5a;
                                r[6].ud[0] = 8;
                                r[7] = {};
                                r[8] = {};
                                r[9] = {};
                                if (call.callGuest(8, 0x160650, 0x1db23e4)) // SetSystemMes
                                    return;
                            L1db23e4:
                                r[2].ud[0] = 0x5a;
                                r[1].ud[0] = 0x1ea0000;
                                dngMessMan(call.ram).holdFrames = r[2].uw[0];
                                if (call.callGuest(8, 0x1dbe970, 0x1db23f8)) // autoCamTrial
                                    return;
                            L1db23f8:
                                r[1].ud[0] = 0x1dc0000;
                                btActStatus(call.ram).attackRunning = 0;
                                r[1].ud[0] = 0x1dc0000;
                                btActStatus(call.ram).effectState = 0;
                                r[1].ud[0] = 0x1dc0000;
                                btActStatus(call.ram).jumping = 0;
                                r[1].ud[0] = 0x1dc0000;
                                btActStatus(call.ram).attackProtect = 0;
                                r[2].ud[0] = 1;
                                r[1].ud[0] = 0x1dc0000;
                                btActStatus(call.ram).padOn = static_cast<uint16_t>(r[2].uw[0]);
                                r[2].ud[0] = 0x42c80000;
                                r[1].ud[0] = 0x1dc0000;
                                btActStatus(call.ram).gauge = r[2].uw[0];
                                r[1].ud[0] = 0x1dc0000;
                                btActStatus(call.ram).ozumondPending = 0;
                                if (call.callGuest(8, 0x1dc1400, 0x1db2440)) // ResetMovePower
                                    return;
                            L1db2440:
                                goto L1db7268;
                            }
                        }
                    }
                    r[2].ud[0] = 0x1cc0000;
                    r[4].ud[0] = 0x1cbc540;
                    r[5].ud[0] = sx(world().dunActionButton);
                    if (call.callGuest(8, 0x12b870, 0x1db245c)) // CGamePad::Down
                        return;
                L1db245c:
                    if (r[2].ud[0] != 0)
                    {
                        r[1].ud[0] = 0x1dc0000;
                        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(btActStatus(call.ram).floorAttrA));
                        r[2].ud[0] = 0xa;
                        if (r[3].ud[0] == r[2].ud[0])
                        {
                            r[1].ud[0] = 0x1dc0000;
                            r[2].ud[0] = sx(btActStatus(call.ram).frozen);
                            if (r[2].ud[0] == 0)
                            {
                                r[2].ud[0] = sx(world().dunStatus);
                                r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[2].uw[0])));
                                r[2].ud[0] = 5;
                                if (r[3].ud[0] == r[2].ud[0])
                                {
                                    r[4].ud[0] = 0x50;
                                    r[5].ud[0] = 0x5a;
                                    r[6].ud[0] = 8;
                                    r[7] = {};
                                    r[8] = {};
                                    r[9] = {};
                                    if (call.callGuest(8, 0x160650, 0x1db24bc)) // SetSystemMes
                                        return;
                                L1db24bc:
                                    r[2].ud[0] = 0x5a;
                                    r[1].ud[0] = 0x1ea0000;
                                    dngMessMan(call.ram).holdFrames = r[2].uw[0];
                                    if (call.callGuest(8, 0x1dbe970, 0x1db24d0)) // autoCamTrial
                                        return;
                                L1db24d0:
                                    goto L1db7268;
                                }
                            }
                        }
                    }
                    r[2].ud[0] = sx(0xffffffff);
                    w.dunTrapIndex = r[2].uw[0];
                    r[4].ud[0] = sx(world().nowDngMap);
                    r[5].ud[0] = sx(world().dunMainChara);
                    if (call.callGuest(8, 0x1c8ed0, 0x1db24f0)) // CDungeonMap::GetActiveIvent
                        return;
                L1db24f0:
                    w.btBoxIndex = r[2].uw[0];
                    r[3].ud[0] = sx(0xffffffff);
                    if (r[2].ud[0] != r[3].ud[0])
                    {
                        r[1].ud[0] = 0x1dc0000;
                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(btActStatus(call.ram).padOn));
                        if (r[2].ud[0] != 0)
                        {
                            r[1].ud[0] = 0x1dc0000;
                            r[2].ud[0] = sx(btActStatus(call.ram).frozen);
                            if (r[2].ud[0] == 0)
                            {
                                r[4].ud[0] = sx(world().nowDngMap);
                                r[3].ud[0] = sx(w.btBoxIndex);
                                r[2].ud[0] = sx(r[3].uw[0] << 2);
                                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                r[2].ud[0] = sx(r[2].uw[0] << 4);
                                r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
                                r[1].ud[0] = 0x10000;
                                r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                                r[2].ud[0] = sx(word(call, r[1].uw[0] - 0x72a8));
                                w.dunLockOn = r[2].uw[0];
                                r[2].ud[0] = 1;
                                r[1].ud[0] = 0x1d50000;
                                btEventInfo(call.ram).eventStarted = r[2].uw[0];
                                w.dunLockOn2 = r[2].uw[0];
                                goto L1db2570;
                            }
                        }
                    }
                    r[2].ud[0] = sx(0xffffffff);
                    w.btBoxIndex = r[2].uw[0];
                    w.dunLockOn = r[2].uw[0];
                    w.dunLockOn2 = 0;
                L1db2570:
                    r[2].ud[0] = 0x1cc0000;
                    r[4].ud[0] = 0x1cbc540;
                    r[5].ud[0] = sx(world().dunActionButton);
                    if (call.callGuest(8, 0x12b870, 0x1db2584)) // CGamePad::Down
                        return;
                L1db2584:
                    if (r[2].ud[0] != 0)
                    {
                        r[1].ud[0] = 0x1dc0000;
                        r[2].ud[0] = sx(btActStatus(call.ram).frozen);
                        if (r[2].ud[0] == 0)
                        {
                            r[1].ud[0] = 0x1dc0000;
                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(btActStatus(call.ram).bombWait));
                            if (r[2].ud[0] == 0)
                            {
                                r[3].ud[0] = sx(w.btBoxIndex);
                                r[5].ud[0] = sx(0xffffffff);
                                if (r[3].ud[0] != r[5].ud[0])
                                {
                                    r[1].ud[0] = 0x1dc0000;
                                    r[2].ud[0] = sx(btActStatus(call.ram).hitRecover);
                                    if (r[2].ud[0] == 0)
                                    {
                                        r[16] = {};
                                        r[4].ud[0] = sx(world().nowDngMap);
                                        r[2].ud[0] = sx(r[3].uw[0] << 2);
                                        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                        r[2].ud[0] = sx(r[2].uw[0] << 4);
                                        r[6].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
                                        r[1].ud[0] = 0x10000;
                                        r[1].ud[0] = sx(r[6].uw[0] + r[1].uw[0]);
                                        r[3].ud[0] = sx(word(call, r[1].uw[0] - 0x72a8));
                                        r[2].ud[0] = 8;
                                        if (r[3].ud[0] == r[2].ud[0])
                                            goto L1db2834;
                                        r[2].ud[0] = 3;
                                        if (r[3].ud[0] != r[2].ud[0])
                                        {
                                            r[2].ud[0] = 2;
                                            if (r[3].ud[0] != r[2].ud[0])
                                            {
                                                goto L1db28d4;
                                            }
                                            r[1].ud[0] = 0x1dc0000;
                                            btActStatus(call.ram).motion = 0;
                                            r[1].ud[0] = 0x10000;
                                            r[1].ud[0] = sx(r[6].uw[0] + r[1].uw[0]);
                                            r[18].ud[0] = sx(word(call, r[1].uw[0] - 0x7288));
                                            r[2].ud[0] = sx(r[18].uw[0] << 6);
                                            r[3].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
                                            r[1].ud[0] = 0x10000;
                                            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                                            r[2].ud[0] = sx(word(call, r[1].uw[0] - 0x4978));
                                            if (r[2].ud[0] == 0)
                                            {
                                                r[1].ud[0] = 0x10000;
                                                r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                                                r[3].ud[0] = sx(word(call, r[1].uw[0] - 0x4970));
                                                if (r[3].ud[0] == 0)
                                                {
                                                    r[2].ud[0] = 0x78;
                                                    w.dunMode = r[2].uw[0];
                                                    r[16].ud[0] = 1;
                                                    goto L1db278c;
                                                }
                                                r[2].ud[0] = 5;
                                                if (r[3].ud[0] == r[2].ud[0])
                                                {
                                                    r[2].ud[0] = 0x1dc0000;
                                                    r[2].ud[0] = 0x1dc2780;
                                                    r[3].ud[0] = sx(call.sp() + 0x1c0);
                                                    lq(call.ram, r[2].uw[0], &r[2]);
                                                    sq(call.ram, r[3].uw[0], &r[2]);
                                                    r[4].ud[0] = sx(call.sp() + 0x1b0);
                                                    r[5].ud[0] = sx(r[6].uw[0] + 0xd68);
                                                    r[5].ud[0] = sx(r[5].uw[0] + 0x7ff8);
                                                    if (call.callGuest(8, 0x121830, 0x1db26a8)) // sceVu0CopyVector
                                                        return;
                                                L1db26a8:
                                                    r[2].ud[0] = 0x1d50000;
                                                    r[4].ud[0] = 0x1d56740;
                                                    r[5].ud[0] = sx(call.sp() + 0x1b0);
                                                    if (call.callGuest(8, 0x121830, 0x1db26bc)) // sceVu0CopyVector
                                                        return;
                                                L1db26bc:
                                                    r[2].ud[0] = 0x1d50000;
                                                    r[4].ud[0] = 0x1d56750;
                                                    r[5].ud[0] = sx(call.sp() + 0x1c0);
                                                    if (call.callGuest(8, 0x121830, 0x1db26d0)) // sceVu0CopyVector
                                                        return;
                                                L1db26d0:
                                                    r[5].ud[0] = sx(0xffffffff);
                                                    r[4].ud[0] = sx(world().nowDngMap);
                                                    r[3].ud[0] = sx(w.btBoxIndex);
                                                    r[2].ud[0] = sx(r[3].uw[0] << 2);
                                                    r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                                    r[2].ud[0] = sx(r[2].uw[0] << 4);
                                                    r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
                                                    r[1].ud[0] = 0x10000;
                                                    r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                                                    word(call, r[1].uw[0] - 0x72a8) = r[5].uw[0];
                                                    r[2].ud[0] = 0x10;
                                                    r[1].ud[0] = 0x1d50000;
                                                    btEventInfo(call.ram).nextEvent = r[2].uw[0];
                                                    r[1].ud[0] = 0x1d50000;
                                                    btEventInfo(call.ram).scriptReload = 0;
                                                    r[1].ud[0] = 0x1d50000;
                                                    btEventInfo(call.ram).itemTrapBox = r[18].uw[0];
                                                    r[2].ud[0] = 1;
                                                    r[1].ud[0] = 0x1d50000;
                                                    btEventInfo(call.ram).actionMode = r[2].uw[0];
                                                    r[2].ud[0] = 0x190;
                                                    w.dunMode = r[2].uw[0];
                                                    if (call.callGuest(8, 0x1dc1400, 0x1db2730)) // ResetMovePower
                                                        return;
                                                L1db2730:
                                                    r[16].ud[0] = 1;
                                                    goto L1db28d4;
                                                }
                                                r[2].ud[0] = 0xf;
                                                r[1].ud[0] = 0x1d50000;
                                                btEventInfo(call.ram).nextEvent = r[2].uw[0];
                                                r[1].ud[0] = 0x1d50000;
                                                btEventInfo(call.ram).scriptReload = 0;
                                                r[1].ud[0] = 0x1d50000;
                                                btEventInfo(call.ram).itemTrapBox = r[18].uw[0];
                                                r[2].ud[0] = 1;
                                                r[1].ud[0] = 0x1d50000;
                                                btEventInfo(call.ram).actionMode = r[2].uw[0];
                                                r[2].ud[0] = 0x190;
                                                w.dunMode = r[2].uw[0];
                                                if (call.callGuest(8, 0x1dc1400, 0x1db2774)) // ResetMovePower
                                                    return;
                                            L1db2774:
                                                r[16].ud[0] = 1;
                                                goto L1db28d4;
                                            }
                                            r[16].ud[0] = 1;
                                            r[2].ud[0] = 0x82;
                                            w.dunMode = r[2].uw[0];
                                        L1db278c:
                                            r[4].ud[0] = 1;
                                            r[5].ud[0] = sx(0xffffffff);
                                            r[6] = {};
                                            if (call.callGuest(8, 0x15a6b0, 0x1db27a0)) // SndSePlay
                                                return;
                                        L1db27a0:
                                        }
                                        else
                                        {
                                            r[1].ud[0] = 0x1dc0000;
                                            btActStatus(call.ram).motion = 0;
                                            r[1].ud[0] = 0x10000;
                                            r[1].ud[0] = sx(r[6].uw[0] + r[1].uw[0]);
                                            r[18].ud[0] = sx(word(call, r[1].uw[0] - 0x7288));
                                            r[2].ud[0] = sx(r[18].uw[0] << 5);
                                            r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
                                            r[1].ud[0] = 0x10000;
                                            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                                            r[2].ud[0] = sx(word(call, r[1].uw[0] - 0x436c));
                                            if (r[2].ud[0] != 0)
                                            {
                                                r[2].ud[0] = sx(world().dunStatus);
                                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[2].uw[0])));
                                                if (r[2].ud[0] == 0)
                                                {
                                                    r[2].ud[0] = 0x8c;
                                                    w.dunMode = r[2].uw[0];
                                                    r[16].ud[0] = 1;
                                                    r[4] = r[16];
                                                    r[6] = {};
                                                    if (call.callGuest(8, 0x15a6b0, 0x1db2804)) // SndSePlay
                                                        return;
                                                L1db2804:
                                                    goto L1db28d4;
                                                }
                                                r[4].ud[0] = r[2].ud[0] << 56;
                                                r[4].ud[0] = static_cast<uint64_t>(sd(r[4].ud[0]) >> 56);
                                                r[5].ud[0] = 0x5a;
                                                if (call.callGuest(8, 0x160590, 0x1db2820)) // NotGetAtraMes
                                                    return;
                                            L1db2820:
                                                r[2].ud[0] = 0x5a;
                                                r[1].ud[0] = 0x1ea0000;
                                                dngMessMan(call.ram).holdFrames = r[2].uw[0];
                                                goto L1db28d4;
                                            L1db2834:
                                                r[1].ud[0] = 0x10000;
                                                r[1].ud[0] = sx(r[6].uw[0] + r[1].uw[0]);
                                                r[18].ud[0] = sx(word(call, r[1].uw[0] - 0x7288));
                                                r[6].ud[0] = sx(r[18].uw[0] << 6);
                                                r[2].ud[0] = sx(r[6].uw[0] + r[4].uw[0]);
                                                r[1].ud[0] = 0x10000;
                                                r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                                                r[3].ud[0] = sx(word(call, r[1].uw[0] - 0x4980));
                                                r[5].ud[0] = sx(world().nowMonstorUnit);
                                                if (sd(r[3].ud[0]) >= 0)
                                                {
                                                    r[1].ud[0] = sd(r[3].ud[0]) < 17 ? 1 : 0;
                                                    if (r[1].ud[0] != 0)
                                                    {
                                                        r[4].ud[0] = 1;
                                                        r[2].ud[0] = sx(r[3].uw[0] << 2);
                                                        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                                        r[2].ud[0] = sx(r[3].uw[0] << 2);
                                                        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                                                        r[2].ud[0] = sx(r[2].uw[0] << 4);
                                                        r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
                                                        r[1].ud[0] = 0x20000;
                                                        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                                                        half(call, r[1].uw[0] - 0x1b5c) = static_cast<uint16_t>(r[4].uw[0]);
                                                    }
                                                }
                                                r[2].ud[0] = sx(world().nowDngMap);
                                                r[2].ud[0] = sx(r[6].uw[0] + r[2].uw[0]);
                                                r[1].ud[0] = 0x10000;
                                                r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                                                word(call, r[1].uw[0] - 0x49a0) = 0;
                                                r[5].ud[0] = sx(0xffffffff);
                                                r[4].ud[0] = sx(world().nowDngMap);
                                                r[3].ud[0] = sx(w.btBoxIndex);
                                                r[2].ud[0] = sx(r[3].uw[0] << 2);
                                                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                                r[2].ud[0] = sx(r[2].uw[0] << 4);
                                                r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
                                                r[1].ud[0] = 0x10000;
                                                r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                                                word(call, r[1].uw[0] - 0x72a8) = r[5].uw[0];
                                                r[16].ud[0] = 1;
                                            }
                                        }
                                    L1db28d4:
                                        if (r[16].ud[0] != 0)
                                            goto L1db7268;
                                        goto L1db29b4;
                                    }
                                }
                                r[2].ud[0] = sx(world().dunStatus);
                                r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[2].uw[0])));
                                r[1].ud[0] = r[4].ud[0] < 0x6 ? 1 : 0;
                                if (r[1].ud[0] != 0)
                                {
                                    r[2].ud[0] = 0x1dc0000;
                                    r[3].ud[0] = 0x1dc3050;
                                    r[2].ud[0] = sx(r[4].uw[0] << 2);
                                    r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                    r[2].ud[0] = sx(word(call, r[2].uw[0]));
                                    {
                                        const uint32_t target = r[2].uw[0];
                                        if (call.checkpoint(8, target))
                                            return;
                                        if (call.jump(target))
                                            return;
                                        switch (target)
                                        {
                                        case 0x1db2914: goto L1db2914;
                                        case 0x1db2924: goto L1db2924;
                                        case 0x1db2934: goto L1db2934;
                                        case 0x1db2944: goto L1db2944;
                                        case 0x1db2954: goto L1db2954;
                                        case 0x1db2964: goto L1db2964;
                                        default: break;
                                        }
                                        call.tailCall(target); // none of the cases: dispatched (bozo_call_indirect)
                                        return;
                                    }
                                L1db2914:
                                    if (call.callGuest(8, 0x241450, 0x1db291c)) // ToanKey_On
                                        return;
                                L1db291c:
                                    goto L1db29b4;
                                L1db2924:
                                    if (call.callGuest(8, 0x1dbc8a0, 0x1db292c)) // BattleActionOn_Jinn
                                        return;
                                L1db292c:
                                    goto L1db29b4;
                                L1db2934:
                                    if (call.callGuest(8, 0x244050, 0x1db293c)) // GoroKey_On
                                        return;
                                L1db293c:
                                    goto L1db29b4;
                                L1db2944:
                                    if (call.callGuest(8, 0x1dbcf00, 0x1db294c)) // BattleActionOn_Ruby
                                        return;
                                L1db294c:
                                    goto L1db29b4;
                                L1db2954:
                                    if (call.callGuest(8, 0x2430e0, 0x1db295c)) // UngagaKey_On
                                        return;
                                L1db295c:
                                    goto L1db29b4;
                                L1db2964:
                                    r[1].ud[0] = 0x1dc0000;
                                    r[2].ud[0] = sx(btActStatus(call.ram).weaponEffectKind);
                                    if (r[2].ud[0] == 0)
                                    {
                                        if (call.callGuest(8, 0x1dbdb40, 0x1db297c)) // BattleActionOn_Ozumond
                                            return;
                                    }
                                L1db297c:
                                    r[1].ud[0] = 0x1dc0000;
                                    r[3].ud[0] = sx(btActStatus(call.ram).weaponEffectKind);
                                    r[2].ud[0] = 1;
                                    if (r[3].ud[0] == r[2].ud[0])
                                    {
                                        if (call.callGuest(8, 0x1dbdbd0, 0x1db2998)) // BattleActionOn_Ozumond_H
                                            return;
                                    }
                                L1db2998:
                                    r[1].ud[0] = 0x1dc0000;
                                    r[3].ud[0] = sx(btActStatus(call.ram).weaponEffectKind);
                                    r[2].ud[0] = 2;
                                    if (r[3].ud[0] == r[2].ud[0])
                                    {
                                        if (call.callGuest(8, 0x1dbdc70, 0x1db29b4)) // BattleActionOn_Ozumond_F
                                            return;
                                    }
                                }
                            }
                        }
                    }
                L1db29b4:
                    r[1].ud[0] = 0x1dc0000;
                    r[3].ud[0] = sx(btActStatus(call.ram).attackRunning);
                    r[2].ud[0] = 1;
                    if (r[3].ud[0] == r[2].ud[0])
                    {
                        r[2].ud[0] = sx(world().dunStatus);
                        r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[2].uw[0])));
                        r[1].ud[0] = r[4].ud[0] < 0x6 ? 1 : 0;
                        if (r[1].ud[0] != 0)
                        {
                            r[2].ud[0] = 0x1dc0000;
                            r[3].ud[0] = 0x1dc3030;
                            r[2].ud[0] = sx(r[4].uw[0] << 2);
                            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                            r[2].ud[0] = sx(word(call, r[2].uw[0]));
                            {
                                const uint32_t target = r[2].uw[0];
                                if (call.checkpoint(8, target))
                                    return;
                                if (call.jump(target))
                                    return;
                                switch (target)
                                {
                                case 0x1db29f8: goto L1db29f8;
                                case 0x1db2a08: goto L1db2a08;
                                case 0x1db2a24: goto L1db2a24;
                                case 0x1db2a34: goto L1db2a34;
                                case 0x1db2a50: goto L1db2a50;
                                case 0x1db2a60: goto L1db2a60;
                                default: break;
                                }
                                call.tailCall(target); // none of the cases: dispatched (bozo_call_indirect)
                                return;
                            }
                        L1db29f8:
                            if (call.callGuest(8, 0x241690, 0x1db2a00)) // ToanKey_Play
                                return;
                        L1db2a00:
                            goto L1db2abc;
                        L1db2a08:
                            r[2].ud[0] = 0x1ea0000;
                            r[4].ud[0] = 0x1ea1d20;
                            r[5] = {};
                            if (call.callGuest(8, 0x1dbc930, 0x1db2a1c)) // BattleActionPlay_Jinn
                                return;
                        L1db2a1c:
                            goto L1db2abc;
                        L1db2a24:
                            if (call.callGuest(8, 0x244130, 0x1db2a2c)) // GoroKey_Play
                                return;
                        L1db2a2c:
                            goto L1db2abc;
                        L1db2a34:
                            r[2].ud[0] = 0x1ea0000;
                            r[4].ud[0] = 0x1ea1d20;
                            r[5] = {};
                            if (call.callGuest(8, 0x1dbd350, 0x1db2a48)) // BattleActionPlay_Ruby
                                return;
                        L1db2a48:
                            goto L1db2abc;
                        L1db2a50:
                            if (call.callGuest(8, 0x243260, 0x1db2a58)) // UngagaKey_Play
                                return;
                        L1db2a58:
                            goto L1db2abc;
                        L1db2a60:
                            r[1].ud[0] = 0x1dc0000;
                            r[2].ud[0] = sx(btActStatus(call.ram).weaponEffectKind);
                            if (r[2].ud[0] == 0)
                            {
                                r[4] = {};
                                if (call.callGuest(8, 0x1dbdcf0, 0x1db2a7c)) // BattleActionPlay_Ozumond
                                    return;
                            }
                        L1db2a7c:
                            r[1].ud[0] = 0x1dc0000;
                            r[3].ud[0] = sx(btActStatus(call.ram).weaponEffectKind);
                            r[2].ud[0] = 1;
                            if (r[3].ud[0] == r[2].ud[0])
                            {
                                r[4] = {};
                                if (call.callGuest(8, 0x1dbe0c0, 0x1db2a9c)) // BattleActionPlay_Ozumond_H
                                    return;
                            }
                        L1db2a9c:
                            r[1].ud[0] = 0x1dc0000;
                            r[3].ud[0] = sx(btActStatus(call.ram).weaponEffectKind);
                            r[2].ud[0] = 2;
                            if (r[3].ud[0] == r[2].ud[0])
                            {
                                r[4] = {};
                                if (call.callGuest(8, 0x1dbe3a0, 0x1db2abc)) // BattleActionPlay_Ozumond_F
                                    return;
                            }
                        }
                    }
                L1db2abc:
                    world().dunPulseOn = 0;
                    r[2].ud[0] = 0x1cc0000;
                    r[4].ud[0] = 0x1cbc540;
                    r[5].ud[0] = 0x80;
                    if (call.callGuest(8, 0x12b810, 0x1db2ad4)) // CGamePad::On
                        return;
                L1db2ad4:
                    if (r[2].ud[0] != 0)
                    {
                        r[1].ud[0] = 0x1dc0000;
                        r[2].ud[0] = sx(btActStatus(call.ram).frozen);
                        if (r[2].ud[0] == 0)
                        {
                            r[2].ud[0] = sx(world().dunTarget);
                            if (r[2].ud[0] == 0)
                            {
                                r[1].ud[0] = 0x1d50000;
                                r[2].ud[0] = sx(world().debugStatus.setting14);
                                if (r[2].ud[0] == 0)
                                {
                                    r[2].ud[0] = 1;
                                    world().dunPulseOn = r[2].uw[0];
                                }
                                r[1].ud[0] = 0x1dc0000;
                                r[2].ud[0] = sx(btActStatus(call.ram).attackRunning);
                                if (r[2].ud[0] == 0)
                                {
                                    r[3].ud[0] = sx(w.dunMode);
                                    r[2].ud[0] = 0xf0;
                                    if (r[3].ud[0] != r[2].ud[0])
                                    {
                                        r[1].ud[0] = 0x1dc0000;
                                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(btActStatus(call.ram).padOn));
                                        if (r[2].ud[0] != 0)
                                        {
                                            r[2].ud[0] = sx(world().dunStatus);
                                            r[16].ud[0] = sx(r[2].uw[0] + 0x4360);
                                            r[2].ud[0] = 0x1ec0000;
                                            r[4].ud[0] = 0x1ec7870;
                                            if (call.callGuest(8, 0x1d5430, 0x1db2b58)) // CActiveItemPack::CheckStatusType
                                                return;
                                        L1db2b58:
                                            r[3].ud[0] = 3;
                                            if (r[2].ud[0] == r[3].ud[0])
                                            {
                                                r[3].ud[0] = sx(world().dunItemSlot);
                                                r[2].ud[0] = sx(r[3].uw[0] << 1);
                                                r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
                                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x6)));
                                                if (sd(r[2].ud[0]) > 0)
                                                {
                                                    r[2].ud[0] = 1;
                                                    world().dunPulseOn = r[2].uw[0];
                                                    r[2].ud[0] = sx(r[3].uw[0] - 0x1);
                                                    r[3].ud[0] = sx(world().dunStatus);
                                                    r[2].ud[0] = sx(r[2].uw[0] << 2);
                                                    r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                                    r[3].ud[0] = sx(r[2].uw[0] + 0xb1c);
                                                    r[3].ud[0] = sx(r[3].uw[0] + 0x7ff8);
                                                    r[2].ud[0] = sx(word(call, r[3].uw[0]));
                                                    r[2].ud[0] = sx(r[2].uw[0] - 0x1);
                                                    word(call, r[3].uw[0]) = r[2].uw[0];
                                                    if (sd(r[2].ud[0]) <= 0)
                                                    {
                                                        r[4].ud[0] = sx(world().dunItemSlot);
                                                        if (call.callGuest(8, 0x1dbf9d0, 0x1db2bbc)) // DelActiveItem
                                                            return;
                                                    L1db2bbc:
                                                        r[2].ud[0] = 0xb6;
                                                        r[1].ud[0] = 0x1ea0000;
                                                        dngMessMan(call.ram).messageId = r[2].uw[0];
                                                        r[4].ud[0] = sx(0xffffffff);
                                                        if (call.callGuest(8, 0x1d1000, 0x1db2bd4)) // GetCommonItemDataSystemMsg
                                                            return;
                                                    L1db2bd4:
                                                        r[1].ud[0] = 0x1ea0000;
                                                        dngMessMan(call.ram).itemName1 = r[2].uw[0];
                                                        r[2].ud[0] = 0xb4;
                                                        r[1].ud[0] = 0x1ea0000;
                                                        dngMessMan(call.ram).framesLeft = r[2].uw[0];
                                                        r[1].ud[0] = 0x1ea0000;
                                                        dngMessMan(call.ram).altWindow = 0;
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                    r[2].ud[0] = 0x1cc0000;
                    r[4].ud[0] = 0x1cbc540;
                    r[5].ud[0] = 0x80;
                    if (call.callGuest(8, 0x12b870, 0x1db2c04)) // CGamePad::Down
                        return;
                L1db2c04:
                    if (r[2].ud[0] != 0)
                    {
                        r[1].ud[0] = 0x1dc0000;
                        r[2].ud[0] = sx(btActStatus(call.ram).frozen);
                        if (r[2].ud[0] == 0)
                        {
                            r[1].ud[0] = 0x1dc0000;
                            r[2].ud[0] = sx(btActStatus(call.ram).attackRunning);
                            if (r[2].ud[0] == 0)
                            {
                                r[3].ud[0] = sx(w.dunMode);
                                r[2].ud[0] = 0xf0;
                                if (r[3].ud[0] != r[2].ud[0])
                                {
                                    r[1].ud[0] = 0x1dc0000;
                                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(btActStatus(call.ram).padOn));
                                    if (r[2].ud[0] != 0)
                                    {
                                        r[2].ud[0] = sx(world().dunStatus);
                                        r[17].ud[0] = sx(r[2].uw[0] + 0x4360);
                                        r[2].ud[0] = sx(world().dunItemSlot);
                                        r[4].ud[0] = sx(r[2].uw[0] - 0x1);
                                        if (call.callGuest(8, 0x1d5580, 0x1db2c64)) // checkItemUsed
                                            return;
                                    L1db2c64:
                                        r[16] = r[2];
                                        r[2].ud[0] = 0x1ec0000;
                                        r[4].ud[0] = 0x1ec7870;
                                        if (call.callGuest(8, 0x1d5430, 0x1db2c78)) // CActiveItemPack::CheckStatusType
                                            return;
                                    L1db2c78:
                                        r[3].ud[0] = 2;
                                        if (r[2].ud[0] == r[3].ud[0])
                                        {
                                            if (r[16].ud[0] != 0)
                                            {
                                                r[2].ud[0] = sx(world().dunItemSlot);
                                                r[2].ud[0] = sx(r[2].uw[0] << 1);
                                                r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
                                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x6)));
                                                if (sd(r[2].ud[0]) > 0)
                                                {
                                                    r[3].ud[0] = 1;
                                                    world().dunHudFlag3 = r[3].uw[0];
                                                    world().dunHudFlag4 = r[3].uw[0];
                                                    r[2].ud[0] = 3;
                                                    r[1].ud[0] = 0x1dc0000;
                                                    btActStatus(call.ram).attackRunning = r[2].uw[0];
                                                    r[1].ud[0] = 0x1dc0000;
                                                    btActStatus(call.ram).padOn = static_cast<uint16_t>(0);
                                                    r[1].ud[0] = 0x1dc0000;
                                                    btActStatus(call.ram).attackProtect = r[3].uw[0];
                                                    r[1].ud[0] = 0x1ec0000;
                                                    r[3].ud[0] = sx(activeItem(call.ram).modelHandle);
                                                    r[2].ud[0] = sx(0xffffffff);
                                                    if (r[3].ud[0] == r[2].ud[0])
                                                    {
                                                        r[1].ud[0] = 0x1ec0000;
                                                        r[2].ud[0] = sx(activeItem(call.ram).selectedSlot);
                                                        r[3].ud[0] = sx(r[2].uw[0] << 2);
                                                        r[2].ud[0] = 0x1ec0000;
                                                        r[2].ud[0] = 0x1ec7884;
                                                        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                                        r[1].ud[0] = 0x1ec0000;
                                                        r[4].ud[0] = sx(activeItem(call.ram).modelMan);
                                                        r[5].ud[0] = sx(word(call, r[2].uw[0]));
                                                        if (call.callGuest(8, 0x1d4820, 0x1db2d0c)) // CMainItemModel::SetHandModel
                                                            return;
                                                    L1db2d0c:
                                                        r[1].ud[0] = 0x1ec0000;
                                                        activeItem(call.ram).modelHandle = r[2].uw[0];
                                                    }
                                                }
                                            }
                                        }
                                        r[2].ud[0] = 0x1ec0000;
                                        r[4].ud[0] = 0x1ec7870;
                                        if (call.callGuest(8, 0x1d5430, 0x1db2d24)) // CActiveItemPack::CheckStatusType
                                            return;
                                    L1db2d24:
                                        r[3].ud[0] = 4;
                                        if (r[2].ud[0] == r[3].ud[0])
                                        {
                                            if (r[16].ud[0] != 0)
                                            {
                                                r[2].ud[0] = sx(world().dunItemSlot);
                                                r[2].ud[0] = sx(r[2].uw[0] << 1);
                                                r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
                                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x6)));
                                                if (sd(r[2].ud[0]) > 0)
                                                {
                                                    r[2].ud[0] = 0x42800000;
                                                    f[12] = r[2].uw[0];
                                                    r[2].ud[0] = 0x3f800000;
                                                    f[13] = r[2].uw[0];
                                                    f[14] = 0;
                                                    r[2].ud[0] = 0x42f40000;
                                                    f[15] = r[2].uw[0];
                                                    r[2].ud[0] = 0x43500000;
                                                    f[16] = r[2].uw[0];
                                                    if (call.callGuest(8, 0x1dc1000, 0x1db2d7c)) // setUnitAmbientAnime
                                                        return;
                                                L1db2d7c:
                                                    r[4].ud[0] = 0x13;
                                                    r[5].ud[0] = sx(0xffffffff);
                                                    r[6] = {};
                                                    if (call.callGuest(8, 0x15a6b0, 0x1db2d90)) // SndSePlay
                                                        return;
                                                L1db2d90:
                                                    r[1].ud[0] = 0x1ec0000;
                                                    r[2].ud[0] = sx(activeItem(call.ram).selectedSlot);
                                                    r[3].ud[0] = sx(r[2].uw[0] << 2);
                                                    r[2].ud[0] = 0x1ec0000;
                                                    r[2].ud[0] = 0x1ec7874;
                                                    r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                                    r[5].ud[0] = sx(word(call, r[2].uw[0]));
                                                    r[4].ud[0] = sx(world().dunStatus);
                                                    if (call.callGuest(8, 0x1d56f0, 0x1db2db8)) // usedActiveItem
                                                        return;
                                                L1db2db8:
                                                    r[2].ud[0] = sx(world().dunStatus);
                                                    r[6].ud[0] = sx(r[2].uw[0] + 0x4360);
                                                    r[2].ud[0] = sx(world().dunItemSlot);
                                                    r[2].ud[0] = sx(r[2].uw[0] << 1);
                                                    r[5].ud[0] = sx(r[2].uw[0] + r[6].uw[0]);
                                                    r[4].ud[0] = sx(r[5].uw[0] + 0x6);
                                                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[5].uw[0] + 0x6)));
                                                    r[2].ud[0] = 1;
                                                    if (r[3].ud[0] != r[2].ud[0])
                                                        goto L1db2e48;
                                                    r[4].ud[0] = sx(0xffffffff);
                                                    half(call, r[5].uw[0]) = static_cast<uint16_t>(r[4].uw[0]);
                                                    r[2].ud[0] = sx(world().dunItemSlot);
                                                    r[2].ud[0] = sx(r[2].uw[0] << 1);
                                                    r[2].ud[0] = sx(r[2].uw[0] + r[6].uw[0]);
                                                    half(call, r[2].uw[0] + 0x6) = static_cast<uint16_t>(0);
                                                    r[2].ud[0] = sx(world().dunItemSlot);
                                                    r[3].ud[0] = sx(r[2].uw[0] << 2);
                                                    r[2].ud[0] = 0x1ec0000;
                                                    r[2].ud[0] = 0x1ec7884;
                                                    r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                                    r[2].ud[0] = sx(word(call, r[2].uw[0]));
                                                    if (r[2].ud[0] != r[4].ud[0])
                                                    {
                                                        r[2].ud[0] = 0x1ec0000;
                                                        r[2].ud[0] = 0x1ec7884;
                                                        r[18].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                                        r[1].ud[0] = 0x1ec0000;
                                                        r[4].ud[0] = sx(activeItem(call.ram).modelMan);
                                                        r[5].ud[0] = sx(word(call, r[18].uw[0]));
                                                        if (call.callGuest(8, 0x1d4770, 0x1db2e38)) // CMainItemModel::DeleteModel
                                                            return;
                                                    L1db2e38:
                                                        r[2].ud[0] = sx(0xffffffff);
                                                        word(call, r[18].uw[0]) = r[2].uw[0];
                                                        goto L1db2e54;
                                                    L1db2e48:
                                                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[4].uw[0])));
                                                        r[2].ud[0] = sx(r[2].uw[0] - 0x1);
                                                        half(call, r[4].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
                                                    }
                                                L1db2e54:
                                                    r[4].ud[0] = 0x1b8;
                                                    r[5].ud[0] = sx(0xffffffff);
                                                    r[6] = {};
                                                    if (call.callGuest(8, 0x15a6b0, 0x1db2e68)) // SndSePlay
                                                        return;
                                                }
                                            }
                                        }
                                    L1db2e68:
                                        r[2].ud[0] = 0x1ec0000;
                                        r[4].ud[0] = 0x1ec7870;
                                        if (call.callGuest(8, 0x1d5430, 0x1db2e78)) // CActiveItemPack::CheckStatusType
                                            return;
                                    L1db2e78:
                                        r[3].ud[0] = 1;
                                        if (r[2].ud[0] == r[3].ud[0])
                                        {
                                            r[1].ud[0] = 0x1dc0000;
                                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(btActStatus(call.ram).padOn));
                                            if (r[2].ud[0] != 0)
                                            {
                                                if (r[16].ud[0] != 0)
                                                {
                                                    r[1].ud[0] = 0x1dc0000;
                                                    r[3].ud[0] = sx(btActStatus(call.ram).attackRunning);
                                                    r[2].ud[0] = 2;
                                                    if (r[3].ud[0] != r[2].ud[0])
                                                    {
                                                        r[2].ud[0] = sx(world().dunItemSlot);
                                                        r[2].ud[0] = sx(r[2].uw[0] << 1);
                                                        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
                                                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x6)));
                                                        if (sd(r[2].ud[0]) > 0)
                                                        {
                                                            r[2].ud[0] = 0x1dc0000;
                                                            r[4].ud[0] = 0x1dc2f20;
                                                            if (call.callGuest(8, 0x104698, 0x1db2ed8)) // printf
                                                                return;
                                                        L1db2ed8:
                                                            r[2].ud[0] = sx(world().dunTarget);
                                                            if (r[2].ud[0] != 0)
                                                                goto L1db2ff4;
                                                            r[2].ud[0] = 2;
                                                            r[1].ud[0] = 0x1dc0000;
                                                            btActStatus(call.ram).attackRunning = r[2].uw[0];
                                                            r[2].ud[0] = 1;
                                                            r[1].ud[0] = 0x1eb0000;
                                                            bombInfo(call.ram).aiming = r[2].uw[0];
                                                            r[2].ud[0] = sx(0xffffffff);
                                                            r[1].ud[0] = 0x1eb0000;
                                                            bombInfo(call.ram).throwStep = r[2].uw[0];
                                                            r[4].ud[0] = sx(call.sp() + 0x1d0);
                                                            r[2].ud[0] = 0x1ea0000;
                                                            r[5].ud[0] = 0x1ea1d30;
                                                            if (call.callGuest(8, 0x121830, 0x1db2f1c)) // sceVu0CopyVector
                                                                return;
                                                        L1db2f1c:
                                                            f[12] = 0;
                                                            r[2].ud[0] = 0x1eb0000;
                                                            r[4].ud[0] = 0x1eb62f0;
                                                            if (call.callGuest(8, 0x1d41a0, 0x1db2f30)) // getCharacterVector
                                                                return;
                                                        L1db2f30:
                                                            f[2] = word(call, call.sp() + 0x1d0);
                                                            r[2].ud[0] = 0x41f00000;
                                                            f[3] = r[2].uw[0];
                                                            r[1].ud[0] = 0x1eb0000;
                                                            f[1] = bombInfo(call.ram).targetX;
                                                            f[0] = bozo::fmul(call.ctx, f[3], f[1]);
                                                            f[0] = bozo::fadd(call.ctx, f[2], f[0]);
                                                            f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                                                            r[1].ud[0] = 0x1eb0000;
                                                            bombInfo(call.ram).targetX = f[0];
                                                            f[0] = word(call, call.sp() + 0x1d4);
                                                            r[1].ud[0] = 0x1eb0000;
                                                            bombInfo(call.ram).targetY = f[0];
                                                            f[2] = word(call, call.sp() + 0x1d8);
                                                            r[1].ud[0] = 0x1eb0000;
                                                            f[1] = bombInfo(call.ram).targetZ;
                                                            f[0] = bozo::fmul(call.ctx, f[3], f[1]);
                                                            f[0] = bozo::fadd(call.ctx, f[2], f[0]);
                                                            f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                                                            r[1].ud[0] = 0x1eb0000;
                                                            bombInfo(call.ram).targetZ = f[0];
                                                            r[2].ud[0] = 0x1a;
                                                            r[1].ud[0] = 0x1dc0000;
                                                            btActStatus(call.ram).motion = r[2].uw[0];
                                                            r[1].ud[0] = 0x1dc0000;
                                                            btActStatus(call.ram).padOn = static_cast<uint16_t>(0);
                                                            r[2].ud[0] = 1;
                                                            r[1].ud[0] = 0x1dc0000;
                                                            btActStatus(call.ram).attackProtect = r[2].uw[0];
                                                            r[1].ud[0] = 0x1ec0000;
                                                            r[3].ud[0] = sx(activeItem(call.ram).modelHandle);
                                                            r[2].ud[0] = sx(0xffffffff);
                                                            if (r[3].ud[0] == r[2].ud[0])
                                                            {
                                                                r[1].ud[0] = 0x1ec0000;
                                                                r[2].ud[0] = sx(activeItem(call.ram).selectedSlot);
                                                                r[3].ud[0] = sx(r[2].uw[0] << 2);
                                                                r[2].ud[0] = 0x1ec0000;
                                                                r[2].ud[0] = 0x1ec7884;
                                                                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                                                r[1].ud[0] = 0x1ec0000;
                                                                r[4].ud[0] = sx(activeItem(call.ram).modelMan);
                                                                r[5].ud[0] = sx(word(call, r[2].uw[0]));
                                                                if (call.callGuest(8, 0x1d4820, 0x1db2fe4)) // CMainItemModel::SetHandModel
                                                                    return;
                                                            L1db2fe4:
                                                                r[1].ud[0] = 0x1ec0000;
                                                                activeItem(call.ram).modelHandle = r[2].uw[0];
                                                                goto L1db3070;
                                                            L1db2ff4:
                                                                r[3].ud[0] = 1;
                                                                r[1].ud[0] = 0x1eb0000;
                                                                bombInfo(call.ram).throwStep = r[3].uw[0];
                                                                r[2].ud[0] = 2;
                                                                r[1].ud[0] = 0x1dc0000;
                                                                btActStatus(call.ram).attackRunning = r[2].uw[0];
                                                                r[2].ud[0] = 0x1b;
                                                                r[1].ud[0] = 0x1dc0000;
                                                                btActStatus(call.ram).motion = r[2].uw[0];
                                                                r[1].ud[0] = 0x1dc0000;
                                                                btActStatus(call.ram).padOn = static_cast<uint16_t>(0);
                                                                r[1].ud[0] = 0x1dc0000;
                                                                btActStatus(call.ram).attackProtect = r[3].uw[0];
                                                                r[1].ud[0] = 0x1ec0000;
                                                                r[3].ud[0] = sx(activeItem(call.ram).modelHandle);
                                                                r[2].ud[0] = sx(0xffffffff);
                                                                if (r[3].ud[0] == r[2].ud[0])
                                                                {
                                                                    r[1].ud[0] = 0x1ec0000;
                                                                    r[2].ud[0] = sx(activeItem(call.ram).selectedSlot);
                                                                    r[3].ud[0] = sx(r[2].uw[0] << 2);
                                                                    r[2].ud[0] = 0x1ec0000;
                                                                    r[2].ud[0] = 0x1ec7884;
                                                                    r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                                                    r[1].ud[0] = 0x1ec0000;
                                                                    r[4].ud[0] = sx(activeItem(call.ram).modelMan);
                                                                    r[5].ud[0] = sx(word(call, r[2].uw[0]));
                                                                    if (call.callGuest(8, 0x1d4820, 0x1db3068)) // CMainItemModel::SetHandModel
                                                                        return;
                                                                L1db3068:
                                                                    r[1].ud[0] = 0x1ec0000;
                                                                    activeItem(call.ram).modelHandle = r[2].uw[0];
                                                                }
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                L1db3070:
                    r[4].ud[0] = sx(world().dunEventMan);
                    r[5].ud[0] = sx(call.sp() + 0xb0);
                    if (call.callGuest(8, 0x1cccd0, 0x1db3080)) // CDungeonEventMan::SearchDataSlotPos
                        return;
                L1db3080:
                    r[16] = r[2];
                    if (r[16].ud[0] != 0)
                    {
                        r[1].ud[0] = 0x1dc0000;
                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(btActStatus(call.ram).padOn));
                        if (r[2].ud[0] != 0)
                        {
                            r[2].ud[0] = sx(word(call, r[16].uw[0]));
                            r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x2c));
                            r[3].ud[0] = sx(0xffffffff);
                            if (r[2].ud[0] != r[3].ud[0])
                            {
                                r[1].ud[0] = 0x1d50000;
                                btEventInfo(call.ram).nextEvent = r[3].uw[0];
                                r[2].ud[0] = sx(word(call, r[16].uw[0]));
                                r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x20));
                                if (r[2].ud[0] != r[3].ud[0])
                                {
                                    r[1].ud[0] = 0x1d50000;
                                    btEventInfo(call.ram).nextEvent = r[2].uw[0];
                                    r[2].ud[0] = sx(word(call, r[16].uw[0]));
                                    r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x38));
                                    r[1].ud[0] = 0x1d50000;
                                    btEventInfo(call.ram).scriptReload = r[2].uw[0];
                                    r[1].ud[0] = 0x1d50000;
                                    btEventInfo(call.ram).actionMode = 0;
                                    r[4].ud[0] = sx(call.sp() + 0x1e0);
                                    r[5].ud[0] = sx(r[16].uw[0] + 0x10);
                                    if (call.callGuest(8, 0x121830, 0x1db30f8)) // sceVu0CopyVector
                                        return;
                                L1db30f8:
                                    r[4].ud[0] = sx(call.sp() + 0x1f0);
                                    r[5].ud[0] = sx(r[16].uw[0] + 0x20);
                                    if (call.callGuest(8, 0x121830, 0x1db3108)) // sceVu0CopyVector
                                        return;
                                L1db3108:
                                    r[2].ud[0] = 0x1d50000;
                                    r[4].ud[0] = 0x1d56740;
                                    r[5].ud[0] = sx(call.sp() + 0x1e0);
                                    if (call.callGuest(8, 0x121830, 0x1db311c)) // sceVu0CopyVector
                                        return;
                                L1db311c:
                                    r[2].ud[0] = 0x1d50000;
                                    r[4].ud[0] = 0x1d56750;
                                    r[5].ud[0] = sx(call.sp() + 0x1f0);
                                    if (call.callGuest(8, 0x121830, 0x1db3130)) // sceVu0CopyVector
                                        return;
                                }
                            L1db3130:
                                r[1].ud[0] = 0x1d50000;
                                r[3].ud[0] = sx(btEventInfo(call.ram).nextEvent);
                                r[2].ud[0] = sx(0xffffffff);
                                if (r[3].ud[0] != r[2].ud[0])
                                {
                                    r[2].ud[0] = 0x190;
                                    w.dunMode = r[2].uw[0];
                                    r[2].ud[0] = 1;
                                    r[1].ud[0] = 0x1d50000;
                                    btEventInfo(call.ram).actionMode = r[2].uw[0];
                                    r[1].ud[0] = 0x1d50000;
                                    btEventInfo(call.ram).charaHelp = 0;
                                    goto L1db7268;
                                }
                            }
                        }
                    }
                    if (call.callGuest(8, 0x1dbbee0, 0x1db3170)) // BattleActionThlow
                        return;
                L1db3170:
                    if (call.callGuest(8, 0x1dbc600, 0x1db3178)) // BattleActionDrink
                        return;
                L1db3178:
                    r[4].ud[0] = 1;
                    r[1].ud[0] = 0x1dc0000;
                    r[2].ud[0] = sx(btActStatus(call.ram).attackRunning);
                    if (r[2].ud[0] != 0)
                    {
                        r[4] = {};
                    }
                    r[1].ud[0] = 0x1dc0000;
                    btActStatus(call.ram).pushed = 0;
                    r[1].ud[0] = 0x1dc0000;
                    r[2].ud[0] = sx(btActStatus(call.ram).attackRunning);
                    r[3].ud[0] = 1;
                    if (r[2].ud[0] == r[3].ud[0])
                    {
                        r[5] = {};
                        r[1].ud[0] = 0x1dc0000;
                        r[6].ud[0] = sx(btActStatus(call.ram).attackKind);
                        r[2].ud[0] = 0xe;
                        if (r[6].ud[0] == r[2].ud[0])
                        {
                            r[2].ud[0] = sx(world().dunStatus);
                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[2].uw[0])));
                            if (r[2].ud[0] == 0)
                            {
                                r[5] = r[3];
                            }
                        }
                        r[2].ud[0] = 0xd;
                        if (r[6].ud[0] == r[2].ud[0])
                        {
                            r[2].ud[0] = sx(world().dunStatus);
                            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[2].uw[0])));
                            r[2].ud[0] = 2;
                            if (r[3].ud[0] == r[2].ud[0])
                            {
                                r[5].ud[0] = 1;
                            }
                        }
                        if (r[5].ud[0] != 0)
                        {
                            f[2] = w.dunMoveDist;
                            f[0] = gpWord(call, -0x7f80);
                            {
                                const bool c = bozo::ps2f::lt(f[2], f[0]);
                                call.leaveCondition(c);
                                if (c)
                                    goto L1db3278;
                            }
                            r[1].ud[0] = 0x1dc0000;
                            f[0] = velo(call.ram).velX;
                            f[1] = gpWord(call, -0x7c94);
                            f[0] = bozo::fmul(call.ctx, f[0], f[1]);
                            r[1].ud[0] = 0x1dc0000;
                            velo(call.ram).velX = f[0];
                            r[1].ud[0] = 0x1dc0000;
                            f[0] = velo(call.ram).velZ;
                            f[0] = bozo::fmul(call.ctx, f[0], f[1]);
                            r[1].ud[0] = 0x1dc0000;
                            velo(call.ram).velZ = f[0];
                            r[2].ud[0] = 0x1e;
                            r[1].ud[0] = 0x1dc0000;
                            btActStatus(call.ram).motion = r[2].uw[0];
                            f[1] = gpWord(call, -0x7ae4);
                            r[2].ud[0] = 0x40000000;
                            f[0] = r[2].uw[0];
                            f[0] = bozo::fdiv(call.ctx, f[2], f[0]);
                            f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                            r[1].ud[0] = 0x1ea0000;
                            r[2].ud[0] = sx(charaMain(call.ram).keyData);
                            word(call, r[2].uw[0] + 0x1e8) = f[0];
                        L1db3278:
                            r[4].ud[0] = 1;
                            r[1].ud[0] = 0x1dc0000;
                            btActStatus(call.ram).pushed = r[4].uw[0];
                        }
                    }
                    r[1].ud[0] = 0x1dc0000;
                    r[3].ud[0] = sx(btActStatus(call.ram).word60);
                    r[2].ud[0] = 5;
                    if (r[3].ud[0] == r[2].ud[0])
                    {
                        f[2] = w.dunMoveDist;
                        f[0] = gpWord(call, -0x7f80);
                        {
                            const bool c = bozo::ps2f::lt(f[2], f[0]);
                            call.leaveCondition(c);
                            if (c)
                                goto L1db330c;
                        }
                        r[1].ud[0] = 0x1dc0000;
                        f[0] = velo(call.ram).velX;
                        f[1] = gpWord(call, -0x7c94);
                        f[0] = bozo::fmul(call.ctx, f[0], f[1]);
                        r[1].ud[0] = 0x1dc0000;
                        velo(call.ram).velX = f[0];
                        r[1].ud[0] = 0x1dc0000;
                        f[0] = velo(call.ram).velZ;
                        f[0] = bozo::fmul(call.ctx, f[0], f[1]);
                        r[1].ud[0] = 0x1dc0000;
                        velo(call.ram).velZ = f[0];
                        r[2].ud[0] = 0x21;
                        r[1].ud[0] = 0x1dc0000;
                        btActStatus(call.ram).motion = r[2].uw[0];
                        f[1] = gpWord(call, -0x7ae4);
                        r[2].ud[0] = 0x40000000;
                        f[0] = r[2].uw[0];
                        f[0] = bozo::fdiv(call.ctx, f[2], f[0]);
                        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                        r[1].ud[0] = 0x1ea0000;
                        r[2].ud[0] = sx(charaMain(call.ram).keyData);
                        word(call, r[2].uw[0] + 0x218) = f[0];
                    L1db330c:
                        r[4].ud[0] = 1;
                        r[1].ud[0] = 0x1dc0000;
                        btActStatus(call.ram).pushed = r[4].uw[0];
                    }
                    r[2].ud[0] = sx(world().dunStatus);
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[2].uw[0])));
                    r[2].ud[0] = 5;
                    if (r[3].ud[0] == r[2].ud[0])
                    {
                        r[4].ud[0] = 1;
                    }
                    if (r[4].ud[0] != 0)
                    {
                        r[1].ud[0] = 0x1dc0000;
                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(btActStatus(call.ram).padOn));
                        if (r[2].ud[0] != 0)
                            goto L1db3360;
                    }
                    r[1].ud[0] = 0x1dc0000;
                    velo(call.ram).velZ = 0;
                    r[1].ud[0] = 0x1dc0000;
                    velo(call.ram).velY = 0;
                    r[1].ud[0] = 0x1dc0000;
                    velo(call.ram).velX = 0;
                L1db3360:
                    if (call.callGuest(8, 0x1dbafd0, 0x1db3368)) // BtCheckDamageProc
                        return;
                L1db3368:
                    r[1].ud[0] = 0x1dc0000;
                    r[3].ud[0] = sx(btActStatus(call.ram).attackRunning);
                    r[2].ud[0] = 4;
                    if (r[3].ud[0] == r[2].ud[0])
                    {
                        r[1].ud[0] = 0x1ea0000;
                        r[2].ud[0] = sx(charaMain(call.ram).keyData);
                        f[0] = word(call, r[2].uw[0] + 0x44);
                        f[1] = bozo::ps2f::fromInt(f[0]);
                        r[1].ud[0] = 0x1ea0000;
                        f[2] = charaMain(call.ram).motionFrame;
                        r[2].ud[0] = 0x40000000;
                        f[0] = r[2].uw[0];
                        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
                        {
                            const bool c = bozo::ps2f::lt(f[2], f[0]);
                            call.leaveCondition(c);
                            if (c)
                                goto L1db33d4;
                        }
                        {
                            const bool c = bozo::ps2f::le(f[2], f[1]);
                            call.leaveCondition(c);
                            if (!c)
                                goto L1db33d4;
                        }
                        r[1].ud[0] = 0x1dc0000;
                        btActStatus(call.ram).attackRunning = 0;
                        goto L1db33e0;
                    L1db33d4:
                        r[2].ud[0] = 4;
                        r[1].ud[0] = 0x1dc0000;
                        btActStatus(call.ram).motion = r[2].uw[0];
                    }
                L1db33e0:
                    r[1].ud[0] = 0x1dc0000;
                    r[3].ud[0] = sx(btActStatus(call.ram).attackRunning);
                    r[2].ud[0] = 5;
                    if (r[3].ud[0] == r[2].ud[0])
                    {
                        r[1].ud[0] = 0x1ea0000;
                        r[2].ud[0] = sx(charaMain(call.ram).keyData);
                        f[0] = word(call, r[2].uw[0] + 0x64);
                        f[1] = bozo::ps2f::fromInt(f[0]);
                        r[1].ud[0] = 0x1ea0000;
                        f[2] = charaMain(call.ram).motionFrame;
                        r[2].ud[0] = 0x40000000;
                        f[0] = r[2].uw[0];
                        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
                        {
                            const bool c = bozo::ps2f::lt(f[2], f[0]);
                            call.leaveCondition(c);
                            if (c)
                                goto L1db344c;
                        }
                        {
                            const bool c = bozo::ps2f::le(f[2], f[1]);
                            call.leaveCondition(c);
                            if (!c)
                                goto L1db344c;
                        }
                        r[1].ud[0] = 0x1dc0000;
                        btActStatus(call.ram).attackRunning = 0;
                        goto L1db3458;
                    L1db344c:
                        r[2].ud[0] = 6;
                        r[1].ud[0] = 0x1dc0000;
                        btActStatus(call.ram).motion = r[2].uw[0];
                    }
                L1db3458:
                    r[4].ud[0] = sx(world().dunStatus);
                    if (call.callGuest(8, 0x1be890, 0x1db3464)) // CUserStatus::CheckLife
                        return;
                L1db3464:
                    if (sd(r[2].ud[0]) <= 0)
                    {
                        r[1].ud[0] = 0x1dc0000;
                        r[2].ud[0] = sx(btActStatus(call.ram).attackGuard);
                        if (r[2].ud[0] == 0)
                        {
                            r[1].ud[0] = 0x1dc0000;
                            r[3].ud[0] = sx(btActStatus(call.ram).attackRunning);
                            r[2].ud[0] = 5;
                            if (r[3].ud[0] != r[2].ud[0])
                            {
                                r[3].ud[0] = sx(world().dunStatus);
                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[3].uw[0])));
                                r[2].ud[0] = sx(r[2].uw[0] << 1);
                                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                half(call, r[2].uw[0] + 0x12) = static_cast<uint16_t>(0);
                                r[2].ud[0] = 0x168;
                                w.dunTimer = r[2].uw[0];
                                r[2].ud[0] = 0x3c;
                                w.dunTimer2 = r[2].uw[0];
                                r[1].ud[0] = 0x1dc0000;
                                btActStatus(call.ram).frozen = 0;
                                r[3].ud[0] = sx(world().dunStatus);
                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[3].uw[0])));
                                r[2].ud[0] = sx(r[2].uw[0] << 2);
                                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                word(call, r[2].uw[0] + 0x42c8) = 0;
                                r[3].ud[0] = sx(world().dunStatus);
                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[3].uw[0])));
                                r[2].ud[0] = sx(r[2].uw[0] << 1);
                                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                half(call, r[2].uw[0] + 0x42e0) = static_cast<uint16_t>(0);
                                if (call.callGuest(8, 0x1dbfce0, 0x1db34ec)) // LockOffTargte
                                    return;
                            L1db34ec:
                                r[2].ud[0] = 0xc8;
                                w.dunMode = r[2].uw[0];
                                goto L1db7268;
                            }
                        }
                    }
                    r[1].ud[0] = 0x1dc0000;
                    r[3].ud[0] = sx(btActStatus(call.ram).attackRunning);
                    r[2].ud[0] = 5;
                    if (r[3].ud[0] == r[2].ud[0])
                    {
                        r[1].ud[0] = 0x1dc0000;
                        f[0] = blowVelo(call.ram).x;
                        r[1].ud[0] = 0x1dc0000;
                        velo(call.ram).velX = f[0];
                        r[1].ud[0] = 0x1dc0000;
                        f[0] = blowVelo(call.ram).z;
                        r[1].ud[0] = 0x1dc0000;
                        velo(call.ram).velZ = f[0];
                        r[4] = {};
                        goto L1db35bc;
                    L1db353c:
                        r[3].ud[0] = sx(r[4].uw[0] << 2);
                        r[2].ud[0] = 0x1dc0000;
                        r[2].ud[0] = 0x1dc2570;
                        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                        f[1] = word(call, r[2].uw[0]);
                        f[0] = 0;
                        {
                            const bool c = bozo::ps2f::lt(f[1], f[0]);
                            call.leaveCondition(c);
                            if (!c)
                                goto L1db3594;
                        }
                        f[0] = gpWord(call, -0x7acc);
                        f[1] = bozo::fadd(call.ctx, f[1], f[0]);
                        word(call, r[2].uw[0]) = f[1];
                        f[0] = gpWord(call, -0x7ac8);
                        {
                            const bool c = bozo::ps2f::lt(f[1], f[0]);
                            call.leaveCondition(c);
                            if (c)
                                goto L1db35b8;
                        }
                        word(call, r[2].uw[0]) = 0;
                        goto L1db35b8;
                    L1db3594:
                        f[0] = gpWord(call, -0x7acc);
                        f[1] = bozo::fsub(call.ctx, f[1], f[0]);
                        word(call, r[2].uw[0]) = f[1];
                        f[0] = gpWord(call, -0x7bec);
                        {
                            const bool c = bozo::ps2f::le(f[1], f[0]);
                            call.leaveCondition(c);
                            if (!c)
                                goto L1db35b8;
                        }
                        word(call, r[2].uw[0]) = 0;
                    L1db35b8:
                        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
                    L1db35bc:
                        r[2].ud[0] = sd(r[4].ud[0]) < 3 ? 1 : 0;
                        if (r[2].ud[0] != 0)
                        {
                            if (call.checkpoint(32, 0x1db353c))
                                return;
                            goto L1db353c;
                        }
                    }
                    r[1].ud[0] = 0x1dc0000;
                    r[3].ud[0] = sx(btActStatus(call.ram).jumping);
                    if (sd(r[3].ud[0]) > 0)
                    {
                        r[2].ud[0] = 1;
                        if (r[3].ud[0] == r[2].ud[0])
                        {
                            r[1].ud[0] = 0x1dc0000;
                            f[1] = velo(call.ram).velX;
                            r[1].ud[0] = 0x1dc0000;
                            f[0] = btActStatus(call.ram).jumpVelX;
                            f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                            r[1].ud[0] = 0x1dc0000;
                            velo(call.ram).velX = f[0];
                            r[1].ud[0] = 0x1dc0000;
                            f[0] = velo(call.ram).velY;
                            r[1].ud[0] = 0x1dc0000;
                            f[2] = btActStatus(call.ram).jumpVelY;
                            f[0] = bozo::fadd(call.ctx, f[0], f[2]);
                            r[1].ud[0] = 0x1dc0000;
                            velo(call.ram).velY = f[0];
                            r[1].ud[0] = 0x1dc0000;
                            f[1] = velo(call.ram).velZ;
                            r[1].ud[0] = 0x1dc0000;
                            f[0] = btActStatus(call.ram).jumpVelZ;
                            f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                            r[1].ud[0] = 0x1dc0000;
                            velo(call.ram).velZ = f[0];
                            f[0] = gpWord(call, -0x7f80);
                            f[0] = bozo::fsub(call.ctx, f[2], f[0]);
                            r[1].ud[0] = 0x1dc0000;
                            btActStatus(call.ram).jumpVelY = f[0];
                        }
                    }
                    r[1].ud[0] = 0x1dc0000;
                    f[12] = btActStatus(call.ram).lungeSpeed;
                    f[0] = 0;
                    {
                        const bool c = bozo::ps2f::le(f[12], f[0]);
                        call.leaveCondition(c);
                        if (c)
                            goto L1db36e8;
                    }
                    r[4].ud[0] = sx(call.sp() + 0x200);
                    r[2].ud[0] = 0x1dc0000;
                    r[5].ud[0] = 0x1dc4580;
                    if (call.callGuest(8, 0x122118, 0x1db367c)) // sceVu0ScaleVectorXYZ
                        return;
                L1db367c:
                    r[1].ud[0] = 0x1dc0000;
                    f[1] = velo(call.ram).velX;
                    f[0] = word(call, call.sp() + 0x200);
                    f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                    r[1].ud[0] = 0x1dc0000;
                    velo(call.ram).velX = f[0];
                    r[1].ud[0] = 0x1dc0000;
                    f[1] = velo(call.ram).velZ;
                    f[0] = word(call, call.sp() + 0x208);
                    f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                    r[1].ud[0] = 0x1dc0000;
                    velo(call.ram).velZ = f[0];
                    r[1].ud[0] = 0x1dc0000;
                    f[1] = btActStatus(call.ram).lungeSpeed;
                    r[1].ud[0] = 0x1dc0000;
                    f[0] = btActStatus(call.ram).lungeDecay;
                    f[1] = bozo::fsub(call.ctx, f[1], f[0]);
                    r[1].ud[0] = 0x1dc0000;
                    btActStatus(call.ram).lungeSpeed = f[1];
                    f[0] = 0;
                    {
                        const bool c = bozo::ps2f::le(f[1], f[0]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L1db36e8;
                    }
                    r[1].ud[0] = 0x1dc0000;
                    btActStatus(call.ram).lungeSpeed = 0;
                L1db36e8:
                    r[1].ud[0] = 0x1dc0000;
                    btActStatus(call.ram).floorAttrA = static_cast<uint16_t>(0);
                    r[1].ud[0] = 0x1d50000;
                    r[2].ud[0] = sx(world().debugStatus.setting14);
                    if (r[2].ud[0] == 0)
                        goto L1db3fa8;
                    r[2].ud[0] = sx(world().nowDngMap);
                    r[1].ud[0] = 0x10000;
                    r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                    r[3].ud[0] = sx(word(call, r[1].uw[0] - 0x4214));
                    r[2].ud[0] = 1;
                    if (r[3].ud[0] != r[2].ud[0])
                    {
                        r[2].ud[0] = sx(world().workBuffer);
                        DC_FIELD(CDataAlloc2, used, call.ram, r[2].uw[0]) = 0;
                        r[4].ud[0] = sx(world().workBuffer);
                        r[5].ud[0] = 0x7d0;
                        if (call.callGuest(8, 0x1278a0, 0x1db3734)) // CDataAlloc2::Alloc
                            return;
                    L1db3734:
                        r[16] = r[2];
                        r[2].ud[0] = 0x41a00000;
                        f[1] = r[2].uw[0];
                        f[2] = word(call, call.sp() + 0xb0);
                        f[0] = bozo::fadd(call.ctx, f[1], f[2]);
                        word(call, call.sp() + 0x300) = f[0];
                        r[20].ud[0] = sx(call.sp() + 0xb4);
                        f[3] = word(call, r[20].uw[0]);
                        f[0] = bozo::fadd(call.ctx, f[1], f[3]);
                        word(call, call.sp() + 0x304) = f[0];
                        f[4] = word(call, call.sp() + 0xb8);
                        f[0] = bozo::fadd(call.ctx, f[1], f[4]);
                        word(call, call.sp() + 0x308) = f[0];
                        f[0] = bozo::fsub(call.ctx, f[2], f[1]);
                        word(call, call.sp() + 0x310) = f[0];
                        r[2].ud[0] = 0x42200000;
                        f[0] = r[2].uw[0];
                        f[0] = bozo::fsub(call.ctx, f[3], f[0]);
                        word(call, call.sp() + 0x314) = f[0];
                        f[0] = bozo::fsub(call.ctx, f[4], f[1]);
                        word(call, call.sp() + 0x318) = f[0];
                        r[17] = {};
                        w.dunMoveCount = 0;
                        goto L1db38ac;
                    L1db379c:
                        r[2].ud[0] = sx(0xffffffff);
                        if (r[17].ud[0] == r[2].ud[0])
                        {
                            r[19] = {};
                        }
                        else
                        {
                            r[2].ud[0] = sx(r[18].uw[0] + r[3].uw[0]);
                            r[19].ud[0] = sx(word(call, r[2].uw[0] + 0x49c));
                        }
                        if (r[19].ud[0] != 0)
                        {
                            r[2].ud[0] = sx(r[3].uw[0] + r[18].uw[0]);
                            r[2].ud[0] = sx(r[2].uw[0] + 0x490);
                            r[4].ud[0] = sx(call.sp() + 0x2f0);
                            r[5].ud[0] = sx(r[2].uw[0] + 0x110);
                            if (call.callGuest(8, 0x121830, 0x1db37e0)) // sceVu0CopyVector
                                return;
                        L1db37e0:
                            r[2].ud[0] = sx(world().nowDngMap);
                            r[2].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
                            r[18].ud[0] = sx(r[2].uw[0] + 0x490);
                            f[12] = word(call, r[2].uw[0] + 0x600);
                            if (call.callGuest(8, 0x1110b0, 0x1db37f8)) // fptosi
                                return;
                        L1db37f8:
                            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[18].uw[0] + 0x10)));
                            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                            r[1].ud[0] = sd(r[2].ud[0]) < 4 ? 1 : 0;
                            if (r[1].ud[0] == 0)
                            {
                                r[2].ud[0] = sx(r[2].uw[0] - 0x3);
                            }
                            r[3].ud[0] = 3;
                            if (r[2].ud[0] == r[3].ud[0])
                            {
                                r[2].ud[0] = sx(0xffffffff);
                            }
                            r[3].ud[0] = 0xffffffffc2b40000ull;
                            f[1] = r[3].uw[0];
                            f[0] = r[2].uw[0];
                            f[0] = bozo::ps2f::fromInt(f[0]);
                            f[1] = bozo::fmul(call.ctx, f[1], f[0]);
                            f[0] = gpWord(call, -0x7f50);
                            f[1] = bozo::fmul(call.ctx, f[0], f[1]);
                            r[2].ud[0] = 0x43340000;
                            f[0] = r[2].uw[0];
                            f[13] = bozo::fdiv(call.ctx, f[1], f[0]);
                            f[12] = 0;
                            f[14] = f[12];
                            r[4] = r[19];
                            if (call.callGuest(8, 0x128dc0, 0x1db3868)) // CFrame::SetRotation
                                return;
                        L1db3868:
                            r[4] = r[19];
                            r[5].ud[0] = sx(call.sp() + 0x2f0);
                            if (call.callGuest(8, 0x127ee0, 0x1db3878)) // CFrame::SetPosition
                                return;
                        L1db3878:
                            r[3].ud[0] = sx(w.dunMoveCount);
                            r[2].ud[0] = sx(r[3].uw[0] << 2);
                            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                            r[2].ud[0] = sx(r[2].uw[0] << 4);
                            r[5].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
                            r[4] = r[19];
                            r[6].ud[0] = sx(call.sp() + 0x300);
                            if (call.callGuest(8, 0x12a390, 0x1db389c)) // CFrame::PickUpNearPoly
                                return;
                        L1db389c:
                            r[3].ud[0] = sx(w.dunMoveCount);
                            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                            w.dunMoveCount = r[2].uw[0];
                        }
                        r[17].ud[0] = sx(r[17].uw[0] + 0x1);
                    L1db38ac:
                        r[3].ud[0] = sx(world().nowDngMap);
                        r[2].ud[0] = sx(r[17].uw[0] << 3);
                        r[2].ud[0] = sx(r[2].uw[0] - r[17].uw[0]);
                        r[2].ud[0] = sx(r[2].uw[0] << 2);
                        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
                        r[18].ud[0] = sx(r[2].uw[0] << 4);
                        r[2].ud[0] = sx(r[18].uw[0] + r[3].uw[0]);
                        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x640));
                        if (r[2].ud[0] != 0)
                        {
                            if (call.checkpoint(32, 0x1db379c))
                                return;
                            goto L1db379c;
                        }
                        r[18] = {};
                        goto L1db3954;
                    L1db38e0:
                        r[4].ud[0] = sx(world().nowDngMap);
                        r[2].ud[0] = sx(r[18].uw[0] << 6);
                        r[3].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
                        r[1].ud[0] = 0x10000;
                        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                        r[2].ud[0] = sx(word(call, r[1].uw[0] - 0x49a0));
                        if (r[2].ud[0] != 0)
                        {
                            r[1].ud[0] = 0x10000;
                            r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
                            r[19].ud[0] = sx(word(call, r[1].uw[0] - 0x4394));
                            r[4] = r[19];
                            r[5].ud[0] = sx(r[3].uw[0] + 0x3678);
                            r[5].ud[0] = sx(r[5].uw[0] + 0x7ff8);
                            if (call.callGuest(8, 0x127ee0, 0x1db3920)) // CFrame::SetPosition
                                return;
                        L1db3920:
                            r[3].ud[0] = sx(w.dunMoveCount);
                            r[2].ud[0] = sx(r[3].uw[0] << 2);
                            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                            r[2].ud[0] = sx(r[2].uw[0] << 4);
                            r[5].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
                            r[4] = r[19];
                            r[6].ud[0] = sx(call.sp() + 0x300);
                            if (call.callGuest(8, 0x12a390, 0x1db3944)) // CFrame::PickUpNearPoly
                                return;
                        L1db3944:
                            r[3].ud[0] = sx(w.dunMoveCount);
                            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                            w.dunMoveCount = r[2].uw[0];
                        }
                        r[18].ud[0] = sx(r[18].uw[0] + 0x1);
                    L1db3954:
                        r[2].ud[0] = sd(r[18].ud[0]) < 24 ? 1 : 0;
                        if (r[2].ud[0] != 0)
                        {
                            if (call.checkpoint(32, 0x1db38e0))
                                return;
                            goto L1db38e0;
                        }
                        r[4].ud[0] = sx(world().nowDngMap);
                        r[5] = r[16];
                        r[6].ud[0] = sx(call.sp() + 0x300);
                        r[7].ud[0] = sx(w.dunMoveCount);
                        if (call.callGuest(8, 0x1c5270, 0x1db3978)) // CDungeonMap::CreateCollision
                            return;
                    L1db3978:
                        w.dunMoveCount = r[2].uw[0];
                        r[4].ud[0] = sx(world().nowDranMapField);
                        r[5] = r[16];
                        r[6].ud[0] = sx(w.dunMoveCount);
                        r[7].ud[0] = sx(call.sp() + 0x300);
                        if (call.callGuest(8, 0x1cd510, 0x1db3994)) // CDranMapField::AddCollision
                            return;
                    L1db3994:
                        w.dunMoveCount = r[2].uw[0];
                        r[4].ud[0] = sx(world().nowMonstorUnit);
                        r[5].ud[0] = sx(call.sp() + 0xb0);
                        r[2].ud[0] = 0x1dc0000;
                        r[6].ud[0] = 0x1dc2550;
                        r[7].ud[0] = sx(world().dunTarget);
                        if (call.callGuest(8, 0x1dc820, 0x1db39b4)) // CMonstorUnit::MoveCheck
                            return;
                    L1db39b4:
                        r[10].ud[0] = 1;
                        r[2].ud[0] = sx(world().dunStatus);
                        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[2].uw[0])));
                        r[2].ud[0] = 5;
                        if (r[3].ud[0] == r[2].ud[0])
                        {
                            r[10].ud[0] = 8;
                        }
                        r[4].ud[0] = sx(call.sp() + 0xb0);
                        r[2].ud[0] = 0x1dc0000;
                        r[5].ud[0] = 0x1dc2550;
                        r[6].ud[0] = sx(call.sp() + 0x210);
                        r[7].ud[0] = sx(call.sp() + 0x220);
                        r[8] = r[16];
                        r[9].ud[0] = sx(w.dunMoveCount);
                        if (call.callGuest(8, 0x14a680, 0x1db39f4)) // MoveCheck
                            return;
                    L1db39f4:
                        r[5].ud[0] = sx(w.dunMoveCount);
                        r[2].ud[0] = sd(r[5].ud[0]) < 400 ? 1 : 0;
                        if (r[2].ud[0] == 0)
                        {
                            r[2].ud[0] = 0x1dc0000;
                            r[4].ud[0] = 0x1dc2f30;
                            if (call.callGuest(8, 0x104698, 0x1db3a14)) // printf
                                return;
                        }
                    L1db3a14:
                        r[2].ud[0] = 0x1f00000;
                        r[4].ud[0] = 0x1f068a0;
                        r[5].ud[0] = sx(call.sp() + 0x210);
                        r[6].ud[0] = sx(call.sp() + 0xb0);
                        if (call.callGuest(8, 0x1217b8, 0x1db3a2c)) // sceVu0SubVector
                            return;
                    L1db3a2c:
                        r[1].ud[0] = 0x1dc0000;
                        f[1] = velo(call.ram).velY;
                        r[1].ud[0] = 0x1f00000;
                        veloOld(call.ram).y = f[1];
                        f[0] = gpWord(call, -0x7f80);
                        f[1] = bozo::fsub(call.ctx, f[1], f[0]);
                        r[1].ud[0] = 0x1dc0000;
                        velo(call.ram).velY = f[1];
                        r[2].ud[0] = 0xffffffffc1200000ull;
                        f[0] = r[2].uw[0];
                        {
                            const bool c = bozo::ps2f::lt(f[1], f[0]);
                            call.leaveCondition(c);
                            if (!c)
                                goto L1db3a70;
                        }
                        r[1].ud[0] = 0x1dc0000;
                        velo(call.ram).velY = r[2].uw[0];
                    L1db3a70:
                        r[4].ud[0] = sx(call.sp() + 0xb0);
                        r[5].ud[0] = sx(call.sp() + 0x210);
                        if (call.callGuest(8, 0x121830, 0x1db3a80)) // sceVu0CopyVector
                            return;
                    L1db3a80:
                        r[2].ud[0] = sx(word(call, call.sp() + 0x220));
                        if (r[2].ud[0] != 0)
                        {
                            r[1].ud[0] = 0x1dc0000;
                            velo(call.ram).velY = 0;
                            r[5].ud[0] = sx(call.sp() + 0x290);
                            r[4].ud[0] = sx(call.sp() + 0x320);
                            r[3].ud[0] = 5;
                        L1db3aa0:
                            lq(call.ram, r[5].uw[0], &r[2]);
                            r[5].ud[0] = sx(r[5].uw[0] + 0x10);
                            r[3].ud[0] = sx(r[3].uw[0] - 0x1);
                            sq(call.ram, r[4].uw[0], &r[2]);
                            r[4].ud[0] = sx(r[4].uw[0] + 0x10);
                            if (sd(r[3].ud[0]) > 0)
                            {
                                if (call.checkpoint(32, 0x1db3aa0))
                                    return;
                                goto L1db3aa0;
                            }
                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, call.sp() + 0x362)));
                            r[1].ud[0] = 0x1dc0000;
                            btActStatus(call.ram).floorAttrB = static_cast<uint16_t>(r[2].uw[0]);
                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, call.sp() + 0x360)));
                            r[1].ud[0] = 0x1dc0000;
                            btActStatus(call.ram).floorAttrA = static_cast<uint16_t>(r[2].uw[0]);
                        }
                        r[2].ud[0] = sx(word(call, call.sp() + 0x280));
                        if (r[2].ud[0] == 0)
                            goto L1db3fe4;
                        f[1] = word(call, r[20].uw[0]);
                        f[0] = word(call, call.sp() + 0x2e4);
                        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
                        r[1].ud[0] = 0x1dc0000;
                        btActStatus(call.ram).groundGap = f[0];
                    }
                    else
                    {
                        r[2].ud[0] = sx(world().workBuffer);
                        DC_FIELD(CDataAlloc2, used, call.ram, r[2].uw[0]) = 0;
                        r[4].ud[0] = sx(world().workBuffer);
                        r[5].ud[0] = 0x7d0;
                        if (call.callGuest(8, 0x1278a0, 0x1db3b14)) // CDataAlloc2::Alloc
                            return;
                    L1db3b14:
                        r[20] = r[2];
                        r[2].ud[0] = 0x41a00000;
                        f[1] = r[2].uw[0];
                        f[2] = word(call, call.sp() + 0xb0);
                        f[0] = bozo::fadd(call.ctx, f[1], f[2]);
                        word(call, call.sp() + 0x450) = f[0];
                        r[17].ud[0] = sx(call.sp() + 0xb4);
                        f[3] = word(call, r[17].uw[0]);
                        f[0] = bozo::fadd(call.ctx, f[1], f[3]);
                        word(call, call.sp() + 0x454) = f[0];
                        f[4] = word(call, call.sp() + 0xb8);
                        f[0] = bozo::fadd(call.ctx, f[1], f[4]);
                        word(call, call.sp() + 0x458) = f[0];
                        f[0] = bozo::fsub(call.ctx, f[2], f[1]);
                        word(call, call.sp() + 0x460) = f[0];
                        r[2].ud[0] = 0x42200000;
                        f[0] = r[2].uw[0];
                        f[0] = bozo::fsub(call.ctx, f[3], f[0]);
                        word(call, call.sp() + 0x464) = f[0];
                        f[0] = bozo::fsub(call.ctx, f[4], f[1]);
                        word(call, call.sp() + 0x468) = f[0];
                        w.dunMoveCount = 0;
                        r[19] = {};
                        goto L1db3d90;
                    L1db3b7c:
                        r[18] = {};
                        goto L1db3d80;
                    L1db3b88:
                        r[4].ud[0] = sx(world().nowDngMap);
                        r[2].ud[0] = sx(r[19].uw[0] << 2);
                        r[2].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
                        r[2].ud[0] = sx(r[2].uw[0] << 2);
                        r[2].ud[0] = sx(r[18].uw[0] + r[2].uw[0]);
                        r[6].ud[0] = sx(r[2].uw[0] << 4);
                        r[2].ud[0] = sx(r[6].uw[0] + r[4].uw[0]);
                        r[1].ud[0] = 0x10000;
                        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                        r[2].ud[0] = sx(word(call, r[1].uw[0] - 0x63b0));
                        r[3].ud[0] = sx(0xffffffff);
                        if (r[2].ud[0] == r[3].ud[0])
                        {
                            r[16] = {};
                        }
                        else
                        {
                            r[3].ud[0] = sx(r[2].uw[0] << 3);
                            r[3].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
                            r[3].ud[0] = sx(r[3].uw[0] << 2);
                            r[3].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                            r[3].ud[0] = sx(r[3].uw[0] << 4);
                            r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                            r[16].ud[0] = sx(word(call, r[3].uw[0] + 0x49c));
                        }
                        r[3].ud[0] = sx(r[4].uw[0] + r[6].uw[0]);
                        r[5].ud[0] = sx(r[3].uw[0] + 0x1c58);
                        r[5].ud[0] = sx(r[5].uw[0] + 0x7ff8);
                        r[4].ud[0] = sx(world().dunNumber);
                        r[3].ud[0] = 5;
                        if (r[4].ud[0] == r[3].ud[0])
                        {
                            r[3].ud[0] = sd(r[2].ud[0]) < 40 ? 1 : 0;
                            if (r[3].ud[0] == 0)
                            {
                                r[1].ud[0] = sd(r[2].ud[0]) < 44 ? 1 : 0;
                                if (r[1].ud[0] != 0)
                                {
                                    f[1] = word(call, r[5].uw[0] + 0x8);
                                    r[3].ud[0] = 0x43200000;
                                    f[0] = r[3].uw[0];
                                    f[0] = bozo::fsub(call.ctx, f[1], f[0]);
                                    word(call, r[5].uw[0] + 0x8) = f[0];
                                }
                            }
                        }
                        if (r[16].ud[0] != 0)
                        {
                            f[1] = word(call, r[5].uw[0] + 0x8);
                            r[3].ud[0] = 0x43700000;
                            f[0] = r[3].uw[0];
                            {
                                const bool c = bozo::ps2f::le(f[1], f[0]);
                                call.leaveCondition(c);
                                if (!c)
                                    goto L1db3d7c;
                            }
                            r[5].ud[0] = sx(world().nowDngMap);
                            r[3].ud[0] = sx(r[6].uw[0] + r[5].uw[0]);
                            r[1].ud[0] = 0x10000;
                            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                            r[4].ud[0] = sx(word(call, r[1].uw[0] - 0x63ac));
                            r[3].ud[0] = sx(0xffffffff);
                            if (r[2].ud[0] == r[3].ud[0])
                            {
                                r[2] = {};
                            }
                            else
                            {
                                r[3].ud[0] = sx(r[2].uw[0] << 3);
                                r[3].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
                                r[3].ud[0] = sx(r[3].uw[0] << 2);
                                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                                r[2].ud[0] = sx(r[2].uw[0] << 4);
                                r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x4a0)));
                            }
                            r[4].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
                            r[1].ud[0] = sd(r[4].ud[0]) < 4 ? 1 : 0;
                            if (r[1].ud[0] == 0)
                            {
                                r[4].ud[0] = sx(r[4].uw[0] - 0x3);
                            }
                            r[2].ud[0] = 3;
                            if (r[4].ud[0] == r[2].ud[0])
                            {
                                r[4].ud[0] = sx(0xffffffff);
                            }
                            r[2].ud[0] = 0xffffffffc2b40000ull;
                            f[1] = r[2].uw[0];
                            f[0] = r[4].uw[0];
                            f[0] = bozo::ps2f::fromInt(f[0]);
                            f[1] = bozo::fmul(call.ctx, f[1], f[0]);
                            f[0] = gpWord(call, -0x7f50);
                            f[1] = bozo::fmul(call.ctx, f[0], f[1]);
                            r[2].ud[0] = 0x43340000;
                            f[0] = r[2].uw[0];
                            f[13] = bozo::fdiv(call.ctx, f[1], f[0]);
                            f[12] = 0;
                            f[14] = f[12];
                            r[4] = r[16];
                            if (call.callGuest(8, 0x128dc0, 0x1db3d14)) // CFrame::SetRotation
                                return;
                        L1db3d14:
                            r[2].ud[0] = 0x43200000;
                            f[1] = r[2].uw[0];
                            f[0] = r[18].uw[0];
                            f[0] = bozo::ps2f::fromInt(f[0]);
                            f[12] = bozo::fmul(call.ctx, f[1], f[0]);
                            f[13] = 0;
                            f[0] = r[19].uw[0];
                            f[0] = bozo::ps2f::fromInt(f[0]);
                            f[14] = bozo::fmul(call.ctx, f[1], f[0]);
                            r[4] = r[16];
                            if (call.callGuest(8, 0x127e80, 0x1db3d4c)) // CFrame::SetPosition
                                return;
                        L1db3d4c:
                            r[3].ud[0] = sx(w.dunMoveCount);
                            r[2].ud[0] = sx(r[3].uw[0] << 2);
                            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                            r[2].ud[0] = sx(r[2].uw[0] << 4);
                            r[5].ud[0] = sx(r[20].uw[0] + r[2].uw[0]);
                            r[4] = r[16];
                            r[6].ud[0] = sx(call.sp() + 0x450);
                            if (call.callGuest(8, 0x12a390, 0x1db3d70)) // CFrame::PickUpNearPoly
                                return;
                        L1db3d70:
                            r[3].ud[0] = sx(w.dunMoveCount);
                            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                            w.dunMoveCount = r[2].uw[0];
                        }
                    L1db3d7c:
                        r[18].ud[0] = sx(r[18].uw[0] + 0x1);
                    L1db3d80:
                        r[2].ud[0] = sd(r[18].ud[0]) < 20 ? 1 : 0;
                        if (r[2].ud[0] != 0)
                        {
                            if (call.checkpoint(32, 0x1db3b88))
                                return;
                            goto L1db3b88;
                        }
                        r[19].ud[0] = sx(r[19].uw[0] + 0x1);
                    L1db3d90:
                        r[2].ud[0] = sd(r[19].ud[0]) < 20 ? 1 : 0;
                        if (r[2].ud[0] != 0)
                        {
                            if (call.checkpoint(32, 0x1db3b7c))
                                return;
                            goto L1db3b7c;
                        }
                        r[18] = {};
                        goto L1db3e1c;
                    L1db3da8:
                        r[4].ud[0] = sx(world().nowDngMap);
                        r[2].ud[0] = sx(r[18].uw[0] << 6);
                        r[3].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
                        r[1].ud[0] = 0x10000;
                        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                        r[2].ud[0] = sx(word(call, r[1].uw[0] - 0x49a0));
                        if (r[2].ud[0] != 0)
                        {
                            r[1].ud[0] = 0x10000;
                            r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
                            r[16].ud[0] = sx(word(call, r[1].uw[0] - 0x4394));
                            r[4] = r[16];
                            r[5].ud[0] = sx(r[3].uw[0] + 0x3678);
                            r[5].ud[0] = sx(r[5].uw[0] + 0x7ff8);
                            if (call.callGuest(8, 0x127ee0, 0x1db3de8)) // CFrame::SetPosition
                                return;
                        L1db3de8:
                            r[3].ud[0] = sx(w.dunMoveCount);
                            r[2].ud[0] = sx(r[3].uw[0] << 2);
                            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                            r[2].ud[0] = sx(r[2].uw[0] << 4);
                            r[5].ud[0] = sx(r[20].uw[0] + r[2].uw[0]);
                            r[4] = r[16];
                            r[6].ud[0] = sx(call.sp() + 0x450);
                            if (call.callGuest(8, 0x12a390, 0x1db3e0c)) // CFrame::PickUpNearPoly
                                return;
                        L1db3e0c:
                            r[3].ud[0] = sx(w.dunMoveCount);
                            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                            w.dunMoveCount = r[2].uw[0];
                        }
                        r[18].ud[0] = sx(r[18].uw[0] + 0x1);
                    L1db3e1c:
                        r[2].ud[0] = sd(r[18].ud[0]) < 24 ? 1 : 0;
                        if (r[2].ud[0] != 0)
                        {
                            if (call.checkpoint(32, 0x1db3da8))
                                return;
                            goto L1db3da8;
                        }
                        r[4].ud[0] = sx(world().nowDngMap);
                        r[5] = r[20];
                        r[6].ud[0] = sx(call.sp() + 0x450);
                        r[7].ud[0] = sx(w.dunMoveCount);
                        if (call.callGuest(8, 0x1c5270, 0x1db3e40)) // CDungeonMap::CreateCollision
                            return;
                    L1db3e40:
                        w.dunMoveCount = r[2].uw[0];
                        r[4].ud[0] = sx(world().nowMonstorUnit);
                        r[5].ud[0] = sx(call.sp() + 0xb0);
                        r[2].ud[0] = 0x1dc0000;
                        r[6].ud[0] = 0x1dc2550;
                        r[7].ud[0] = sx(world().dunTarget);
                        if (call.callGuest(8, 0x1dc820, 0x1db3e60)) // CMonstorUnit::MoveCheck
                            return;
                    L1db3e60:
                        r[10].ud[0] = 1;
                        r[2].ud[0] = sx(world().dunStatus);
                        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[2].uw[0])));
                        r[2].ud[0] = 5;
                        if (r[3].ud[0] == r[2].ud[0])
                        {
                            r[10].ud[0] = 8;
                        }
                        r[4].ud[0] = sx(call.sp() + 0xb0);
                        r[2].ud[0] = 0x1dc0000;
                        r[5].ud[0] = 0x1dc2550;
                        r[6].ud[0] = sx(call.sp() + 0x370);
                        r[7].ud[0] = sx(call.sp() + 0x380);
                        r[8] = r[20];
                        r[9].ud[0] = sx(w.dunMoveCount);
                        if (call.callGuest(8, 0x14a680, 0x1db3ea0)) // MoveCheck
                            return;
                    L1db3ea0:
                        r[5].ud[0] = sx(w.dunMoveCount);
                        r[2].ud[0] = sd(r[5].ud[0]) < 400 ? 1 : 0;
                        if (r[2].ud[0] == 0)
                        {
                            r[2].ud[0] = 0x1dc0000;
                            r[4].ud[0] = 0x1dc2f30;
                            if (call.callGuest(8, 0x104698, 0x1db3ec0)) // printf
                                return;
                        }
                    L1db3ec0:
                        r[2].ud[0] = 0x1f00000;
                        r[4].ud[0] = 0x1f068a0;
                        r[5].ud[0] = sx(call.sp() + 0x370);
                        r[6].ud[0] = sx(call.sp() + 0xb0);
                        if (call.callGuest(8, 0x1217b8, 0x1db3ed8)) // sceVu0SubVector
                            return;
                    L1db3ed8:
                        r[1].ud[0] = 0x1dc0000;
                        f[1] = velo(call.ram).velY;
                        r[1].ud[0] = 0x1f00000;
                        veloOld(call.ram).y = f[1];
                        f[0] = gpWord(call, -0x7f80);
                        f[1] = bozo::fsub(call.ctx, f[1], f[0]);
                        r[1].ud[0] = 0x1dc0000;
                        velo(call.ram).velY = f[1];
                        r[2].ud[0] = 0xffffffffc1200000ull;
                        f[0] = r[2].uw[0];
                        {
                            const bool c = bozo::ps2f::lt(f[1], f[0]);
                            call.leaveCondition(c);
                            if (!c)
                                goto L1db3f1c;
                        }
                        r[1].ud[0] = 0x1dc0000;
                        velo(call.ram).velY = r[2].uw[0];
                    L1db3f1c:
                        r[4].ud[0] = sx(call.sp() + 0xb0);
                        r[5].ud[0] = sx(call.sp() + 0x370);
                        if (call.callGuest(8, 0x121830, 0x1db3f2c)) // sceVu0CopyVector
                            return;
                    L1db3f2c:
                        r[2].ud[0] = sx(word(call, call.sp() + 0x380));
                        if (r[2].ud[0] != 0)
                        {
                            r[1].ud[0] = 0x1dc0000;
                            velo(call.ram).velY = 0;
                            r[5].ud[0] = sx(call.sp() + 0x3f0);
                            r[4].ud[0] = sx(call.sp() + 0x470);
                            r[3].ud[0] = 5;
                        L1db3f4c:
                            lq(call.ram, r[5].uw[0], &r[2]);
                            r[5].ud[0] = sx(r[5].uw[0] + 0x10);
                            r[3].ud[0] = sx(r[3].uw[0] - 0x1);
                            sq(call.ram, r[4].uw[0], &r[2]);
                            r[4].ud[0] = sx(r[4].uw[0] + 0x10);
                            if (sd(r[3].ud[0]) > 0)
                            {
                                if (call.checkpoint(32, 0x1db3f4c))
                                    return;
                                goto L1db3f4c;
                            }
                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, call.sp() + 0x4b2)));
                            r[1].ud[0] = 0x1dc0000;
                            btActStatus(call.ram).floorAttrB = static_cast<uint16_t>(r[2].uw[0]);
                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, call.sp() + 0x4b0)));
                            r[1].ud[0] = 0x1dc0000;
                            btActStatus(call.ram).floorAttrA = static_cast<uint16_t>(r[2].uw[0]);
                        }
                        r[2].ud[0] = sx(word(call, call.sp() + 0x3e0));
                        if (r[2].ud[0] != 0)
                        {
                            f[1] = word(call, r[17].uw[0]);
                            f[0] = word(call, call.sp() + 0x444);
                            f[0] = bozo::fsub(call.ctx, f[1], f[0]);
                            r[1].ud[0] = 0x1dc0000;
                            btActStatus(call.ram).groundGap = f[0];
                            goto L1db3fe4;
                        L1db3fa8:
                            f[1] = word(call, call.sp() + 0xb0);
                            r[1].ud[0] = 0x1dc0000;
                            f[0] = velo(call.ram).velX;
                            f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                            word(call, call.sp() + 0xb0) = f[0];
                            f[1] = word(call, call.sp() + 0xb4);
                            r[1].ud[0] = 0x1dc0000;
                            f[0] = velo(call.ram).velY;
                            f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                            word(call, call.sp() + 0xb4) = f[0];
                            f[1] = word(call, call.sp() + 0xb8);
                            r[1].ud[0] = 0x1dc0000;
                            f[0] = velo(call.ram).velZ;
                            f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                            word(call, call.sp() + 0xb8) = f[0];
                        }
                    }
                L1db3fe4:
                    r[2].ud[0] = sx(world().dunStatus);
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[2].uw[0])));
                    r[2].ud[0] = 5;
                    if (r[3].ud[0] != r[2].ud[0])
                    {
                        r[2].ud[0] = 0x1ea0000;
                        r[4].ud[0] = 0x1ea1d20;
                        r[5].ud[0] = 1;
                        if (call.callGuest(8, 0x138220, 0x1db400c)) // CCharacter::FootSoundEnable
                            return;
                    L1db400c:
                        r[2].ud[0] = 0x1ea0000;
                        r[4].ud[0] = 0x1ea1d20;
                        r[5].ud[0] = 1;
                        if (call.callGuest(8, 0x138230, 0x1db4020)) // CCharacter::EventEnable
                            return;
                    L1db4020:
                        r[1].ud[0] = 0x1dc0000;
                        r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(btActStatus(call.ram).floorAttrB));
                        r[2].ud[0] = 0x1ea0000;
                        r[4].ud[0] = 0x1ea1d20;
                        if (call.callGuest(8, 0x138210, 0x1db4038)) // CCharacter::SetFootSoundID
                            return;
                    L1db4038:
                    }
                    else
                    {
                        r[2].ud[0] = sb(w.dunMoveStaticSet[1]);
                        if (r[2].ud[0] == 0)
                        {
                            w.dunMoveStatic[1] = 0;
                            r[2].ud[0] = 1;
                            w.dunMoveStaticSet[1] = static_cast<uint8_t>(r[2].uw[0]);
                        }
                        r[2].ud[0] = sb(w.dunMoveStaticSet[2]);
                        if (r[2].ud[0] == 0)
                        {
                            w.dunMoveStatic[2] = 0;
                            r[2].ud[0] = 1;
                            w.dunMoveStaticSet[2] = static_cast<uint8_t>(r[2].uw[0]);
                        }
                        r[2].ud[0] = sx(w.dunMoveStatic[1]);
                        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                        w.dunMoveStatic[1] = r[2].uw[0];
                        r[2].ud[0] = sx(w.dunMoveStatic[1]);
                        r[2].ud[0] = sd(r[2].ud[0]) < 5 ? 1 : 0;
                        if (r[2].ud[0] == 0)
                        {
                            r[4].ud[0] = 0x1cc;
                            r[5].ud[0] = 5;
                            r[6].ud[0] = sx(w.dunMoveStatic[2]);
                            if (call.callGuest(8, 0x15af20, 0x1db40a0)) // SndSeSeqPlayStop
                                return;
                        L1db40a0:
                            w.dunMoveStatic[1] = 0;
                            r[2].ud[0] = sx(w.dunMoveStatic[2]);
                            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                            w.dunMoveStatic[2] = r[2].uw[0];
                            r[2].ud[0] = sx(w.dunMoveStatic[2]);
                            r[2].ud[0] = sd(r[2].ud[0]) < 10 ? 1 : 0;
                            if (r[2].ud[0] == 0)
                            {
                                w.dunMoveStatic[2] = 0;
                            }
                        }
                    }
                    r[17].ud[0] = sx(call.sp() + 0xb4);
                    f[1] = word(call, r[17].uw[0]);
                    r[2].ud[0] = 0xffffffffc1f00000ull;
                    f[0] = r[2].uw[0];
                    {
                        const bool c = bozo::ps2f::le(f[1], f[0]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L1db4180;
                    }
                    r[2].ud[0] = sx(world().dunNumber);
                    if (r[2].ud[0] == 0)
                    {
                        r[4].ud[0] = sx(world().dunStatus);
                        r[5].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[4].uw[0])));
                        r[2].ud[0] = 0x41200000;
                        f[12] = r[2].uw[0];
                        r[6].ud[0] = sx(0xffffffd8);
                        if (call.callGuest(8, 0x1be710, 0x1db4110)) // CUserStatus::AddNowLife
                            return;
                    L1db4110:
                        r[2].ud[0] = 0x3f800000;
                        f[13] = r[2].uw[0];
                        f[16] = 0;
                        r[2].ud[0] = 0x42f00000;
                        f[12] = r[2].uw[0];
                        r[2].ud[0] = 0x437f0000;
                        f[14] = r[2].uw[0];
                        f[15] = f[16];
                        if (call.callGuest(8, 0x1dc1000, 0x1db4138)) // setUnitAmbientAnime
                            return;
                    L1db4138:
                        if (call.callGuest(8, 0x1dc1300, 0x1db4140)) // ResetStatusInfo
                            return;
                    L1db4140:
                        r[2].ud[0] = 5;
                        r[1].ud[0] = 0x1d50000;
                        btEventInfo(call.ram).nextEvent = r[2].uw[0];
                        r[1].ud[0] = 0x1d50000;
                        btEventInfo(call.ram).scriptReload = 0;
                        f[12] = 0;
                        f[13] = f[12];
                        f[14] = f[12];
                        r[4].ud[0] = 0x78;
                        if (call.callGuest(8, 0x189790, 0x1db4170)) // EdFadeOut
                            return;
                    L1db4170:
                        r[2].ud[0] = 0x1f4;
                        w.dunMode = r[2].uw[0];
                        goto L1db7268;
                    }
                L1db4180:
                    r[1].ud[0] = 0x1ea0000;
                    f[1] = charaMain(call.ram).motionFrame;
                    r[2].ud[0] = 0x12f;
                    f[0] = r[2].uw[0];
                    f[0] = bozo::ps2f::fromInt(f[0]);
                    {
                        const bool c = bozo::ps2f::lt(f[1], f[0]);
                        call.leaveCondition(c);
                        if (c)
                            goto L1db41ec;
                    }
                    r[2].ud[0] = 0x439f0000;
                    f[0] = r[2].uw[0];
                    {
                        const bool c = bozo::ps2f::le(f[1], f[0]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L1db41ec;
                    }
                    r[2].ud[0] = sx(world().dunMainChara);
                    r[4].ud[0] = sx(call.sp() + 0x4c0);
                    r[5].ud[0] = sx(r[2].uw[0] + 0x220);
                    if (call.callGuest(8, 0x121830, 0x1db41d8)) // sceVu0CopyVector
                        return;
                L1db41d8:
                    r[2].ud[0] = 0x1eb0000;
                    r[4].ud[0] = 0x1eb6310;
                    r[5].ud[0] = sx(call.sp() + 0x4c0);
                    if (call.callGuest(8, 0x1638f0, 0x1db41ec)) // CRunEffect::Set
                        return;
                L1db41ec:
                    r[1].ud[0] = 0x1dc0000;
                    r[2].ud[0] = sx(btActStatus(call.ram).frozen);
                    if (r[2].ud[0] == 0)
                    {
                        r[16] = {};
                        r[1].ud[0] = 0x1ea0000;
                        f[20] = charaMain(call.ram).motionFrame;
                        r[2].ud[0] = 0x42960000;
                        f[0] = r[2].uw[0];
                        {
                            const bool c = bozo::ps2f::lt(f[20], f[0]);
                            call.leaveCondition(c);
                            if (c)
                                goto L1db4244;
                        }
                        r[2].ud[0] = 0x42980000;
                        f[0] = r[2].uw[0];
                        {
                            const bool c = bozo::ps2f::le(f[20], f[0]);
                            call.leaveCondition(c);
                            if (!c)
                                goto L1db4244;
                        }
                        r[16].ud[0] = 1;
                    L1db4244:
                        r[2].ud[0] = 0x429a0000;
                        f[0] = r[2].uw[0];
                        {
                            const bool c = bozo::ps2f::lt(f[20], f[0]);
                            call.leaveCondition(c);
                            if (c)
                                goto L1db4280;
                        }
                        r[2].ud[0] = 0x429c0000;
                        f[0] = r[2].uw[0];
                        {
                            const bool c = bozo::ps2f::le(f[20], f[0]);
                            call.leaveCondition(c);
                            if (!c)
                                goto L1db4280;
                        }
                        r[16].ud[0] = 1;
                    L1db4280:
                        r[2].ud[0] = 0x42aa0000;
                        f[0] = r[2].uw[0];
                        {
                            const bool c = bozo::ps2f::lt(f[20], f[0]);
                            call.leaveCondition(c);
                            if (c)
                                goto L1db42bc;
                        }
                        r[2].ud[0] = 0x42ac0000;
                        f[0] = r[2].uw[0];
                        {
                            const bool c = bozo::ps2f::le(f[20], f[0]);
                            call.leaveCondition(c);
                            if (!c)
                                goto L1db42bc;
                        }
                        r[16].ud[0] = 1;
                    L1db42bc:
                        r[2].ud[0] = 0x42ae0000;
                        f[0] = r[2].uw[0];
                        {
                            const bool c = bozo::ps2f::lt(f[20], f[0]);
                            call.leaveCondition(c);
                            if (c)
                                goto L1db42f8;
                        }
                        r[2].ud[0] = 0x42b00000;
                        f[0] = r[2].uw[0];
                        {
                            const bool c = bozo::ps2f::le(f[20], f[0]);
                            call.leaveCondition(c);
                            if (!c)
                                goto L1db42f8;
                        }
                        r[16].ud[0] = 1;
                    L1db42f8:
                        r[1].ud[0] = 0x1ea0000;
                        r[3].ud[0] = sx(charaMain(call.ram).motionNo);
                        r[2].ud[0] = 2;
                        if (r[3].ud[0] == r[2].ud[0])
                        {
                            r[2].ud[0] = 0x1dc0000;
                            r[4].ud[0] = 0x1dc2550;
                            if (call.callGuest(8, 0x123560, 0x1db431c)) // DistVector
                                return;
                        L1db431c:
                            f[1] = gpWord(call, -0x7c94);
                            {
                                const bool c = bozo::ps2f::lt(f[0], f[1]);
                                call.leaveCondition(c);
                                if (c)
                                    goto L1db43b0;
                            }
                            r[2].ud[0] = 0x42180000;
                            f[0] = r[2].uw[0];
                            {
                                const bool c = bozo::ps2f::lt(f[20], f[0]);
                                call.leaveCondition(c);
                                if (c)
                                    goto L1db436c;
                            }
                            r[2].ud[0] = 0x421c0000;
                            f[0] = r[2].uw[0];
                            {
                                const bool c = bozo::ps2f::le(f[20], f[0]);
                                call.leaveCondition(c);
                                if (!c)
                                    goto L1db436c;
                            }
                            r[16].ud[0] = 1;
                        L1db436c:
                            r[2].ud[0] = 0x42340000;
                            f[0] = r[2].uw[0];
                            {
                                const bool c = bozo::ps2f::lt(f[20], f[0]);
                                call.leaveCondition(c);
                                if (c)
                                    goto L1db43b4;
                            }
                            r[2].ud[0] = 0x42380000;
                            f[0] = r[2].uw[0];
                            {
                                const bool c = bozo::ps2f::le(f[20], f[0]);
                                call.leaveCondition(c);
                                if (!c)
                                    goto L1db43b4;
                            }
                            r[16].ud[0] = 1;
                            goto L1db43b4;
                        L1db43b0:
                            r[16] = {};
                        }
                    L1db43b4:
                        if (r[16].ud[0] != 0)
                        {
                            r[2].ud[0] = sx(world().dunMainChara);
                            r[4].ud[0] = sx(call.sp() + 0x4d0);
                            r[5].ud[0] = sx(r[2].uw[0] + 0x220);
                            if (call.callGuest(8, 0x121830, 0x1db43d0)) // sceVu0CopyVector
                                return;
                        L1db43d0:
                            r[2].ud[0] = sx(world().dunStatus);
                            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[2].uw[0])));
                            r[2].ud[0] = 5;
                            if (r[3].ud[0] != r[2].ud[0])
                            {
                                r[2].ud[0] = 0x1eb0000;
                                r[4].ud[0] = 0x1eb6310;
                                r[5].ud[0] = sx(call.sp() + 0x4d0);
                                if (call.callGuest(8, 0x1638f0, 0x1db43f8)) // CRunEffect::Set
                                    return;
                            }
                        }
                    }
                L1db43f8:
                    if (call.callGuest(8, 0x1af980, 0x1db4400)) // HealingWater
                        return;
                L1db4400:
                    r[2].ud[0] = 0x1cc0000;
                    r[4].ud[0] = 0x1cbc540;
                    if (call.callGuest(8, 0x12b690, 0x1db4410)) // CGamePad::GetRXf
                        return;
                L1db4410:
                    f[20] = f[0];
                    r[2].ud[0] = 0x1cc0000;
                    r[4].ud[0] = 0x1cbc540;
                    if (call.callGuest(8, 0x12b6d0, 0x1db4424)) // CGamePad::GetRYf
                        return;
                L1db4424:
                    f[12] = f[0] ^ 0x80000000;
                    r[4].ud[0] = sx(world().dunCamera);
                    if (call.callGuest(8, 0x124bd0, 0x1db4434)) // CCameraFollow::AddHeight
                        return;
                L1db4434:
                    r[4].ud[0] = sx(world().dunCamera);
                    if (call.callGuest(8, 0x124bc0, 0x1db4440)) // CCameraFollow::GetHeight
                        return;
                L1db4440:
                    r[2].ud[0] = 0x41f00000;
                    f[12] = r[2].uw[0];
                    {
                        const bool c = bozo::ps2f::lt(f[0], f[12]);
                        call.leaveCondition(c);
                        if (c)
                            goto L1db4468;
                    }
                    r[4].ud[0] = sx(world().dunCamera);
                    if (call.callGuest(8, 0x124bb0, 0x1db4468)) // CCameraFollow::SetHeight
                        return;
                L1db4468:
                    f[1] = f[20] ^ 0x80000000;
                    f[0] = gpWord(call, -0x7dfc);
                    f[12] = bozo::fmul(call.ctx, f[0], f[1]);
                    r[4].ud[0] = sx(world().dunCamera);
                    if (call.callGuest(8, 0x124b50, 0x1db4480)) // CCameraFollow::AddAngle
                        return;
                L1db4480:
                    r[2].ud[0] = sx(world().dunTarget);
                    if (r[2].ud[0] == 0)
                    {
                        r[2].ud[0] = 0x1cc0000;
                        r[4].ud[0] = 0x1cbc540;
                        r[5].ud[0] = 8;
                        if (call.callGuest(8, 0x12b810, 0x1db44a0)) // CGamePad::On
                            return;
                    L1db44a0:
                        if (r[2].ud[0] != 0)
                        {
                            r[4].ud[0] = sx(world().dunCamera);
                            f[12] = gpWord(call, -0x7ab8);
                            if (call.callGuest(8, 0x124b50, 0x1db44b8)) // CCameraFollow::AddAngle
                                return;
                        }
                    L1db44b8:
                        r[2].ud[0] = 0x1cc0000;
                        r[4].ud[0] = 0x1cbc540;
                        r[5].ud[0] = 4;
                        if (call.callGuest(8, 0x12b810, 0x1db44cc)) // CGamePad::On
                            return;
                    L1db44cc:
                        if (r[2].ud[0] != 0)
                        {
                            r[4].ud[0] = sx(world().dunCamera);
                            f[12] = gpWord(call, -0x7ac0);
                            if (call.callGuest(8, 0x124b50, 0x1db44e4)) // CCameraFollow::AddAngle
                                return;
                        }
                    }
                L1db44e4:
                    r[2].ud[0] = 0x1cc0000;
                    r[4].ud[0] = 0x1cbc540;
                    r[5].ud[0] = 1;
                    if (call.callGuest(8, 0x12b810, 0x1db44f8)) // CGamePad::On
                        return;
                L1db44f8:
                    if (r[2].ud[0] != 0)
                    {
                        r[4].ud[0] = sx(world().dunMainChara);
                        r[5].ud[0] = sx(call.sp() + 0x4e0);
                        if (call.callGuest(8, 0x1281b0, 0x1db4510)) // CFrame::GetLWMatrix
                            return;
                    L1db4510:
                        f[12] = word(call, call.sp() + 0x500);
                        f[13] = word(call, call.sp() + 0x508);
                        if (call.callGuest(8, 0x11dd40, 0x1db4520)) // atan2f
                            return;
                    L1db4520:
                        f[12] = f[0];
                        if (call.callGuest(8, 0x111240, 0x1db452c)) // fptodp
                            return;
                    L1db452c:
                        r[5].ud[0] = dword(call, call.gpRelative(-0x7fe8));
                        r[4] = r[2];
                        if (call.callGuest(8, 0x10fe10, 0x1db453c)) // dpsub
                            return;
                    L1db453c:
                        r[4] = r[2];
                        if (call.callGuest(8, 0x110648, 0x1db4548)) // dptofp
                            return;
                    L1db4548:
                        r[4].ud[0] = sx(world().dunCamera);
                        f[12] = f[0];
                        if (call.callGuest(8, 0x124b20, 0x1db4558)) // CCameraFollow::SetAngle
                            return;
                    }
                L1db4558:
                    r[2].ud[0] = 0x1cc0000;
                    r[4].ud[0] = 0x1cbc540;
                    r[5].ud[0] = 2;
                    if (call.callGuest(8, 0x12b870, 0x1db456c)) // CGamePad::Down
                        return;
                L1db456c:
                    if (r[2].ud[0] != 0)
                    {
                        r[1].ud[0] = 0x1dc0000;
                        r[2].ud[0] = sx(btActStatus(call.ram).hitRecover);
                        if (r[2].ud[0] == 0)
                        {
                            r[1].ud[0] = 0x1dc0000;
                            r[2].ud[0] = sx(btActStatus(call.ram).attackProtect);
                            if (r[2].ud[0] == 0)
                            {
                                r[4].ud[0] = sx(world().dunCamera);
                                if (call.callGuest(8, 0x124b40, 0x1db45a0)) // CCameraFollow::GetAngle
                                    return;
                            L1db45a0:
                                w.dunCamHeight = f[0];
                                r[4].ud[0] = sx(world().dunCamera);
                                if (call.callGuest(8, 0x124bc0, 0x1db45b0)) // CCameraFollow::GetHeight
                                    return;
                            L1db45b0:
                                w.dunCamDistance = f[0];
                                r[4].ud[0] = sx(world().dunCamera);
                                if (call.callGuest(8, 0x124b10, 0x1db45c0)) // CCameraFollow::FollowOff
                                    return;
                            L1db45c0:
                                r[1].ud[0] = 0x1dc0000;
                                btActStatus(call.ram).charaOn = 0;
                                r[2].ud[0] = 1;
                                w.dunEyeCameraOn = r[2].uw[0];
                                if (call.callGuest(8, 0x1dc1790, 0x1db45d8)) // InitEyeCamera
                                    return;
                            L1db45d8:
                                r[2].ud[0] = sx(world().dunStatus);
                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[2].uw[0])));
                                r[5].ud[0] = 1;
                                if (r[2].ud[0] == r[5].ud[0])
                                {
                                    r[4].ud[0] = sx(world().dunPlayerChara);
                                    if (call.callGuest(8, 0x1db9590, 0x1db45f8)) // EquipReAttach
                                        return;
                                }
                            L1db45f8:
                                r[1].ud[0] = 0x1dc0000;
                                btActStatus(call.ram).effectState = 0;
                                r[1].ud[0] = 0x1dc0000;
                                btActStatus(call.ram).motion = 0;
                                r[1].ud[0] = 0x1dc0000;
                                btActStatus(call.ram).attackRunning = 0;
                                r[1].ud[0] = 0x1dc0000;
                                btActStatus(call.ram).attackKind = 0;
                                if (call.callGuest(8, 0x1dbfce0, 0x1db4620)) // LockOffTargte
                                    return;
                            L1db4620:
                                if (call.callGuest(8, 0x1dc1400, 0x1db4628)) // ResetMovePower
                                    return;
                            L1db4628:
                                r[5].ud[0] = sx(world().dunRubyShot);
                                r[2].ud[0] = sx(0xffffffff);
                                if (r[5].ud[0] != r[2].ud[0])
                                {
                                    r[2].ud[0] = sx(world().dunStatus);
                                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[2].uw[0])));
                                    r[2].ud[0] = 3;
                                    if (r[3].ud[0] == r[2].ud[0])
                                    {
                                        r[4].ud[0] = sx(world().dunShotEffect);
                                        if (call.callGuest(8, 0x1acc10, 0x1db4658)) // CSHOT_EFFECT::OffEffect
                                            return;
                                    L1db4658:
                                        r[2].ud[0] = sx(0xffffffff);
                                        world().dunRubyShot = r[2].uw[0];
                                    }
                                }
                                r[2].ud[0] = 0xa;
                                w.dunMode = r[2].uw[0];
                                goto L1db7268;
                            }
                        }
                    }
                    f[1] = word(call, r[17].uw[0]);
                    r[2].ud[0] = 0xffffffffc2c80000ull;
                    f[0] = r[2].uw[0];
                    {
                        const bool c = bozo::ps2f::lt(f[1], f[0]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L1db46a4;
                    }
                    r[2].ud[0] = 0x43480000;
                    f[0] = r[2].uw[0];
                    f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                    word(call, r[17].uw[0]) = f[0];
                L1db46a4:
                    r[16].ud[0] = sx(call.sp() + 0xb8);
                    r[4].ud[0] = sx(world().dunMainChara);
                    f[12] = word(call, call.sp() + 0xb0);
                    f[13] = word(call, r[17].uw[0]);
                    f[14] = word(call, r[16].uw[0]);
                    if (call.callGuest(8, 0x127e80, 0x1db46c0)) // CFrame::SetPosition
                        return;
                L1db46c0:
                    r[4].ud[0] = sx(call.sp() + 0x520);
                    r[5].ud[0] = sx(call.sp() + 0xb0);
                    if (call.callGuest(8, 0x121830, 0x1db46d0)) // sceVu0CopyVector
                        return;
                L1db46d0:
                    f[1] = word(call, call.sp() + 0x520);
                    r[2].ud[0] = 0x40e00000;
                    f[2] = r[2].uw[0];
                    r[1].ud[0] = 0x1f00000;
                    f[0] = refOff(call.ram).x;
                    f[0] = bozo::fmul(call.ctx, f[2], f[0]);
                    f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                    word(call, call.sp() + 0x520) = f[0];
                    r[2].ud[0] = 0x40000000;
                    f[1] = r[2].uw[0];
                    r[1].ud[0] = 0x1f00000;
                    f[0] = refOff(call.ram).y;
                    f[1] = bozo::fmul(call.ctx, f[1], f[0]);
                    r[1].ud[0] = 0x1dc0000;
                    f[0] = moveCharaReference(call.ram).y;
                    f[1] = bozo::fadd(call.ctx, f[1], f[0]);
                    r[2].ud[0] = 0x40c00000;
                    f[0] = r[2].uw[0];
                    f[1] = bozo::fadd(call.ctx, f[0], f[1]);
                    r[1].ud[0] = 0x1dc0000;
                    f[0] = btActStatus(call.ram).shakeOffset;
                    f[1] = bozo::fadd(call.ctx, f[0], f[1]);
                    r[3].ud[0] = sx(call.sp() + 0x524);
                    f[0] = word(call, r[3].uw[0]);
                    f[0] = bozo::fadd(call.ctx, f[0], f[1]);
                    word(call, r[3].uw[0]) = f[0];
                    r[2].ud[0] = sx(call.sp() + 0x528);
                    f[1] = word(call, r[2].uw[0]);
                    r[1].ud[0] = 0x1f00000;
                    f[0] = refOff(call.ram).z;
                    f[0] = bozo::fmul(call.ctx, f[2], f[0]);
                    f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                    word(call, r[2].uw[0]) = f[0];
                    r[4].ud[0] = sx(world().dunCamera);
                    f[12] = word(call, call.sp() + 0x520);
                    f[13] = word(call, r[3].uw[0]);
                    f[14] = word(call, r[2].uw[0]);
                    if (call.callGuest(8, 0x124ae0, 0x1db4770)) // CCameraFollow::SetFollow
                        return;
                L1db4770:
                    r[2].ud[0] = sx(world().dunTarget);
                    if (r[2].ud[0] != 0)
                    {
                        r[3].ud[0] = sx(world().dunLockOnIndex);
                        r[2].ud[0] = 0x3510;
                        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                        r[2].ud[0] = sx(world().nowMonstorUnit);
                        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                        r[1].ud[0] = 0x10000;
                        r[1].ud[0] = r[1].ud[0] | 0xfcd0;
                        r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                        r[5].ud[0] = sx(call.sp() + 0x540);
                        r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
                        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xa0));
                        if (call.callGuest(8, r[25].uw[0], 0x1db47b0))
                            return;
                    L1db47b0:
                        r[4].ud[0] = sx(call.sp() + 0x540);
                        r[5].ud[0] = sx(call.sp() + 0xb0);
                        if (call.callGuest(8, 0x123590, 0x1db47c0)) // DistVector
                            return;
                    L1db47c0:
                        f[20] = f[0];
                        f[1] = word(call, call.sp() + 0x540);
                        f[0] = word(call, call.sp() + 0xb0);
                        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
                        word(call, call.sp() + 0x530) = f[0];
                        f[1] = word(call, call.sp() + 0x544);
                        f[0] = word(call, r[17].uw[0]);
                        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
                        r[18].ud[0] = sx(call.sp() + 0x534);
                        word(call, r[18].uw[0]) = f[0];
                        f[1] = word(call, call.sp() + 0x548);
                        f[0] = word(call, r[16].uw[0]);
                        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
                        r[19].ud[0] = sx(call.sp() + 0x538);
                        word(call, r[19].uw[0]) = f[0];
                        r[2].ud[0] = 0x3f800000;
                        word(call, call.sp() + 0x53c) = r[2].uw[0];
                        r[2].ud[0] = 0x41a00000;
                        f[0] = r[2].uw[0];
                        {
                            const bool c = bozo::ps2f::lt(f[20], f[0]);
                            call.leaveCondition(c);
                            if (c)
                                goto L1db4824;
                        }
                        f[20] = f[0];
                    L1db4824:
                        r[4].ud[0] = sx(call.sp() + 0x530);
                        r[5] = r[4];
                        if (call.callGuest(8, 0x121648, 0x1db4834)) // sceVu0Normalize
                            return;
                    L1db4834:
                        r[4].ud[0] = sx(call.sp() + 0x530);
                        r[5] = r[4];
                        f[12] = f[20];
                        if (call.callGuest(8, 0x122118, 0x1db4848)) // sceVu0ScaleVectorXYZ
                            return;
                    L1db4848:
                        word(call, r[18].uw[0]) = 0;
                        r[2].ud[0] = 0x40c00000;
                        f[1] = r[2].uw[0];
                        f[0] = word(call, r[17].uw[0]);
                        f[1] = bozo::fadd(call.ctx, f[1], f[0]);
                        r[1].ud[0] = 0x1dc0000;
                        f[0] = moveCharaReference(call.ram).y;
                        f[1] = bozo::fadd(call.ctx, f[1], f[0]);
                        f[0] = word(call, r[18].uw[0]);
                        f[1] = bozo::fadd(call.ctx, f[0], f[1]);
                        r[1].ud[0] = 0x1dc0000;
                        f[0] = btActStatus(call.ram).shakeOffset;
                        f[13] = bozo::fadd(call.ctx, f[0], f[1]);
                        f[1] = word(call, call.sp() + 0xb0);
                        f[0] = word(call, call.sp() + 0x530);
                        f[12] = bozo::fadd(call.ctx, f[1], f[0]);
                        f[1] = word(call, r[16].uw[0]);
                        f[0] = word(call, r[19].uw[0]);
                        f[14] = bozo::fadd(call.ctx, f[1], f[0]);
                        r[4].ud[0] = sx(world().dunCamera);
                        if (call.callGuest(8, 0x124ae0, 0x1db48a0)) // CCameraFollow::SetFollow
                            return;
                    }
                L1db48a0:
                    if (call.callGuest(8, 0x1dbe970, 0x1db48a8)) // autoCamTrial
                        return;
                L1db48a8:
                    goto L1db7268;
                }
                w.dunMode = r[4].uw[0];
                goto L1db7268;
            }
            if (call.callGuest(8, 0x189810, 0x1db48c4)) // EdFadeOutCheck
                return;
        L1db48c4:
            if (r[2].ud[0] != 0)
            {
                r[17].ud[0] = sx(world().dunMonsterData);
                r[16] = {};
                goto L1db48f4;
            L1db48dc:
                r[2].ud[0] = 0xa160;
                r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
                r[4].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
                if (call.callGuest(8, 0x1ae440, 0x1db48f0)) // CSHOT_EFFECT::Initialize
                    return;
            L1db48f0:
                r[16].ud[0] = sx(r[16].uw[0] + 0x1);
            L1db48f4:
                r[2].ud[0] = sd(r[16].ud[0]) < 5 ? 1 : 0;
                if (r[2].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x1db48dc))
                        return;
                    goto L1db48dc;
                }
                r[4].ud[0] = sx(world().nowMonstorUnit);
                r[5].ud[0] = sx(world().btUraDungeon);
                if (call.callGuest(8, 0x1df9f0, 0x1db4910)) // CMonstorUnit::CleanViewMonstor
                    return;
            L1db4910:
                r[3].ud[0] = sx(world().nowMonstorUnit);
                r[2].ud[0] = sx(0xffffffff);
                DC_FIELD(CMonstorUnit, pendingEvent, call.ram, r[3].uw[0]) = r[2].uw[0];
                w.dunPaused = 0;
                r[2].ud[0] = 0x190;
                w.dunMode = r[2].uw[0];
                goto L1db7268;
            L1db4930:
                if (call.callGuest(8, 0x1dbfce0, 0x1db4938)) // LockOffTargte
                    return;
            L1db4938:
                r[1].ud[0] = 0x1ea0000;
                charaMain(call.ram).motionNo = 0;
                r[1].ud[0] = 0x1ea0000;
                charaMain(call.ram).motionFlags = 0;
                r[2].ud[0] = 0xffffffffbf800000ull;
                r[1].ud[0] = 0x1ea0000;
                charaMain(call.ram).motionOverride = r[2].uw[0];
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).attackRunning = 0;
                r[1].ud[0] = 0x1ea0000;
                dngMessMan(call.ram).pending = 0;
                r[3].ud[0] = sx(0xffffffff);
                r[1].ud[0] = 0x1ea0000;
                dngMessMan(call.ram).messageId = r[3].uw[0];
                r[1].ud[0] = 0x1ea0000;
                dngMessMan(call.ram).framesLeft = 0;
                r[1].ud[0] = 0x1ea0000;
                dngMessMan(call.ram).altWindow = 0;
                r[1].ud[0] = 0x1ea0000;
                dngMessMan(call.ram).word20 = 0;
                r[1].ud[0] = 0x1ea0000;
                dngMessMan(call.ram).holdFrames = 0;
                r[1].ud[0] = 0x1eb0000;
                dngMes1(call.ram).mesId = r[3].uw[0];
                r[1].ud[0] = 0x1ec0000;
                dngMes2(call.ram).mesId = r[3].uw[0];
                r[1].ud[0] = 0x1ec0000;
                dngMesStb(call.ram).mesId = r[3].uw[0];
                r[1].ud[0] = 0x1d50000;
                r[2].ud[0] = sx(btEventInfo(call.ram).nextEvent);
                r[1].ud[0] = 0x1d50000;
                btEventInfo(call.ram).runEvent = r[2].uw[0];
                r[1].ud[0] = 0x1d50000;
                btEventInfo(call.ram).nextEvent = r[3].uw[0];
                if (call.callGuest(8, 0x1dc1400, 0x1db49c8)) // ResetMovePower
                    return;
            L1db49c8:
                if (call.callGuest(8, 0x1bb310, 0x1db49d0)) // BtSystemScriptInit
                    return;
            L1db49d0:
                r[1].ud[0] = 0x1d50000;
                r[2].ud[0] = sx(btEventInfo(call.ram).scriptReload);
                if (r[2].ud[0] == 0)
                {
                    r[2].ud[0] = 0x1dc0000;
                    r[4].ud[0] = 0x1dc2f40;
                    if (call.callGuest(8, 0x104698, 0x1db49f0)) // printf
                        return;
                L1db49f0:
                    r[1].ud[0] = 0x1f00000;
                    r[2].ud[0] = sx(btScriptWorkBuffer(call.ram).base);
                    r[1].ud[0] = 0x1f00000;
                    btCashBuffer(call.ram).base = r[2].uw[0];
                    r[2].ud[0] = 0x10000;
                    r[2].ud[0] = r[2].ud[0] | 0x86a0;
                    r[1].ud[0] = 0x1f00000;
                    btCashBuffer(call.ram).size = r[2].uw[0];
                    r[1].ud[0] = 0x1f00000;
                    btCashBuffer(call.ram).used = 0;
                }
                r[1].ud[0] = 0x1d50000;
                r[2].ud[0] = sx(btEventInfo(call.ram).scriptReload);
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = 0x1dc0000;
                    r[4].ud[0] = 0x1dc2f60;
                    if (call.callGuest(8, 0x104698, 0x1db4a38)) // printf
                        return;
                L1db4a38:
                    r[2].ud[0] = 0x1c70000;
                    r[4].ud[0] = 0x1c75870;
                    r[5].ud[0] = 0x2a;
                    if (call.callGuest(8, 0x133700, 0x1db4a4c)) // CTextureManager::DeleteTextureBlock
                        return;
                L1db4a4c:
                    r[2].ud[0] = 0x1c70000;
                    r[4].ud[0] = 0x1c75870;
                    r[5].ud[0] = 0x26;
                    if (call.callGuest(8, 0x133700, 0x1db4a60)) // CTextureManager::DeleteTextureBlock
                        return;
                L1db4a60:
                    r[2].ud[0] = 0x1c70000;
                    r[4].ud[0] = 0x1c75870;
                    if (call.callGuest(8, 0x1337f0, 0x1db4a70)) // CTextureManager::CleanUpBuffer
                        return;
                L1db4a70:
                    r[2].ud[0] = 0x1c70000;
                    r[4].ud[0] = 0x1c75870;
                    if (call.callGuest(8, 0x133a60, 0x1db4a80)) // CTextureManager::CleanUpTextureList
                        return;
                L1db4a80:
                    r[17].ud[0] = sx(world().dunMonsterData);
                    r[16] = {};
                    goto L1db4aa8;
                L1db4a90:
                    r[2].ud[0] = 0xa160;
                    r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
                    r[4].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
                    if (call.callGuest(8, 0x1ae440, 0x1db4aa4)) // CSHOT_EFFECT::Initialize
                        return;
                L1db4aa4:
                    r[16].ud[0] = sx(r[16].uw[0] + 0x1);
                L1db4aa8:
                    r[2].ud[0] = sd(r[16].ud[0]) < 5 ? 1 : 0;
                    if (r[2].ud[0] != 0)
                    {
                        if (call.checkpoint(32, 0x1db4a90))
                            return;
                        goto L1db4a90;
                    }
                    r[2].ud[0] = 0x1e00000;
                    r[4].ud[0] = 0x1df87d0;
                    r[5].ud[0] = sx(world().btUraDungeon);
                    if (call.callGuest(8, 0x1df9f0, 0x1db4ac8)) // CMonstorUnit::CleanViewMonstor
                        return;
                L1db4ac8:
                    r[1].ud[0] = 0x1f00000;
                    monstorModelBuffer(call.ram).used = 0;
                    r[1].ud[0] = 0x1f00000;
                    r[3].ud[0] = sx(monstorModelBuffer(call.ram).base);
                    r[1].ud[0] = 0x1f00000;
                    r[2].ud[0] = sx(monstorModelBuffer(call.ram).size);
                    r[1].ud[0] = 0x1f00000;
                    btCashBuffer(call.ram).base = r[3].uw[0];
                    r[2].ud[0] = sx(r[2].uw[0] + 0x7fff);
                    r[2].ud[0] = sx(r[2].uw[0] + 0x8b9);
                    r[1].ud[0] = 0x1f00000;
                    btCashBuffer(call.ram).size = r[2].uw[0];
                    r[1].ud[0] = 0x1f00000;
                    btCashBuffer(call.ram).used = 0;
                    r[2].ud[0] = sx(w.dunDataBuffer);
                    r[1].ud[0] = 0x80000;
                    r[1].ud[0] = r[1].ud[0] | 0x8b80;
                    r[2].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                    world().readBuffer = r[2].uw[0];
                }
                r[1].ud[0] = 0x1d50000;
                r[4].ud[0] = sx(btEventInfo(call.ram).runEvent);
                r[2].ud[0] = 0x1f00000;
                r[5].ud[0] = 0x1f06850;
                if (call.callGuest(8, 0x1bb8f0, 0x1db4b2c)) // BtSystemScriptRun
                    return;
            L1db4b2c:
                if (r[2].ud[0] == 0)
                {
                    if (call.callGuest(8, 0x1bb5e0, 0x1db4b3c)) // BtSystemScriptAfter
                        return;
                L1db4b3c:
                    w.dunMode = 0;
                    goto L1db7268;
                }
                r[2].ud[0] = sx(w.dunMode);
                r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                w.dunMode = r[2].uw[0];
                goto L1db7268;
            L1db4b5c:
                r[4].ud[0] = sx(world().dunCamera);
                r[5] = {};
                if (call.callGuest(8, 0x197ad0, 0x1db4b6c)) // EdEventMode
                    return;
            L1db4b6c:
                if (sd(r[2].ud[0]) > 0)
                {
                    if (call.callGuest(8, 0x1bb5e0, 0x1db4b7c)) // BtSystemScriptAfter
                        return;
                L1db4b7c:
                    r[2].ud[0] = sx(w.dunDataBuffer);
                    world().readBuffer = r[2].uw[0];
                    r[3].ud[0] = sx(0xffffffff);
                    r[1].ud[0] = 0x1eb0000;
                    dngMes1(call.ram).mesId = r[3].uw[0];
                    r[1].ud[0] = 0x1ec0000;
                    dngMes2(call.ram).mesId = r[3].uw[0];
                    r[1].ud[0] = 0x1ec0000;
                    dngMesStb(call.ram).mesId = r[3].uw[0];
                    r[2].ud[0] = 1;
                    w.mesWinRemake = r[2].uw[0];
                    w.mesWinRemake2 = r[2].uw[0];
                    r[1].ud[0] = 0x1ea0000;
                    dngMessMan(call.ram).messageId = r[3].uw[0];
                    r[1].ud[0] = 0x1ea0000;
                    dngMessMan(call.ram).framesLeft = 0;
                    r[1].ud[0] = 0x1ea0000;
                    dngMessMan(call.ram).altWindow = 0;
                    r[1].ud[0] = 0x1ea0000;
                    dngMessMan(call.ram).word20 = 0;
                    r[1].ud[0] = 0x1ea0000;
                    dngMessMan(call.ram).holdFrames = 0;
                    r[1].ud[0] = 0x1ea0000;
                    dngMessMan(call.ram).pending = r[2].uw[0];
                    w.dunMode = 0;
                    r[2].ud[0] = 0x1dc0000;
                    r[4].ud[0] = 0x1dc2f78;
                    if (call.callGuest(8, 0x104698, 0x1db4bf0)) // printf
                        return;
                L1db4bf0:
                    r[1].ud[0] = 0x1d40000;
                    r[3].ud[0] = sx(edEventInfo(call.ram).result);
                    r[2].ud[0] = 8;
                    if (r[3].ud[0] == r[2].ud[0])
                    {
                        r[2].ud[0] = 1;
                        w.dunExitFloor = r[2].uw[0];
                    }
                }
                r[4].ud[0] = sx(world().dunNumber);
                r[5].ud[0] = 1;
                if (call.callGuest(8, 0x1afe90, 0x1db4c1c)) // SetBattleStyle
                    return;
            L1db4c1c:
                r[1].ud[0] = 0x1d50000;
                r[4].ud[0] = sx(btEventInfo(call.ram).request);
                r[1].ud[0] = r[4].ud[0] < 0x7 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[2].ud[0] = 0x1dc0000;
                    r[3].ud[0] = 0x1dc3010;
                    r[2].ud[0] = sx(r[4].uw[0] << 2);
                    r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[2].ud[0] = sx(word(call, r[2].uw[0]));
                    {
                        const uint32_t target = r[2].uw[0];
                        if (call.checkpoint(8, target))
                            return;
                        if (call.jump(target))
                            return;
                        switch (target)
                        {
                        case 0x1db7268: goto L1db7268;
                        case 0x1db4c4c: goto L1db4c4c;
                        case 0x1db4c6c: goto L1db4c6c;
                        case 0x1db4c84: goto L1db4c84;
                        case 0x1db4ce4: goto L1db4ce4;
                        case 0x1db4e0c: goto L1db4e0c;
                        case 0x1db4cb0: goto L1db4cb0;
                        default: break;
                        }
                        call.tailCall(target); // none of the cases: dispatched (bozo_call_indirect)
                        return;
                    }
                L1db4c4c:
                    r[1].ud[0] = 0x1d50000;
                    btEventInfo(call.ram).request = 0;
                    if (call.callGuest(8, 0x1d3400, 0x1db4c5c)) // BtMiniItemSelect
                        return;
                L1db4c5c:
                    r[2].ud[0] = 0x19a;
                    w.dunMode = r[2].uw[0];
                    goto L1db7268;
                L1db4c6c:
                    r[1].ud[0] = 0x1d50000;
                    btEventInfo(call.ram).request = 0;
                    r[2].ud[0] = 0xa0;
                    w.dunMode = r[2].uw[0];
                    goto L1db7268;
                L1db4c84:
                    r[1].ud[0] = 0x1d50000;
                    btEventInfo(call.ram).request = 0;
                    r[4].ud[0] = 0x17;
                    r[5].ud[0] = sx(world().dunNumber);
                    r[6].ud[0] = sx(0xffffffff);
                    if (call.callGuest(8, 0x226110, 0x1db4ca0)) // InitDunEnterMenu
                        return;
                L1db4ca0:
                    r[2].ud[0] = 4;
                    w.dunMenuMode = r[2].uw[0];
                    goto L1db7268;
                L1db4cb0:
                    r[1].ud[0] = 0x1d50000;
                    btEventInfo(call.ram).request = 0;
                    r[2].ud[0] = 0x1eb0000;
                    r[4].ud[0] = 0x1eb7be0;
                    r[2].ud[0] = 0x1eb0000;
                    r[5].ud[0] = 0x1eb6420;
                    r[6] = {};
                    if (call.callGuest(8, 0x20ef90, 0x1db4cd4)) // DngEscapeMsgInit
                        return;
                L1db4cd4:
                    r[2].ud[0] = 7;
                    w.dunMenuMode = r[2].uw[0];
                    goto L1db7268;
                L1db4ce4:
                    r[1].ud[0] = 0x1d50000;
                    btEventInfo(call.ram).request = 0;
                    if (call.callGuest(8, 0x1bb5e0, 0x1db4cf4)) // BtSystemScriptAfter
                        return;
                L1db4cf4:
                    r[2].ud[0] = sx(w.dunDataBuffer);
                    world().readBuffer = r[2].uw[0];
                    if (call.callGuest(8, 0x1b5640, 0x1db4d04)) // ClearGateKeyStack
                        return;
                L1db4d04:
                    r[2].ud[0] = 0x3f800000;
                    f[12] = r[2].uw[0];
                    r[4].ud[0] = sx(world().saveDataPtr);
                    if (call.callGuest(8, 0x157be0, 0x1db4d18)) // CSaveData::AddNowTime
                        return;
                L1db4d18:
                    r[3].ud[0] = sx(0xffffffff);
                    r[1].ud[0] = 0x1eb0000;
                    dngMes1(call.ram).mesId = r[3].uw[0];
                    r[1].ud[0] = 0x1ec0000;
                    dngMes2(call.ram).mesId = r[3].uw[0];
                    r[1].ud[0] = 0x1ec0000;
                    dngMesStb(call.ram).mesId = r[3].uw[0];
                    r[2].ud[0] = 1;
                    w.mesWinRemake = r[2].uw[0];
                    w.mesWinRemake2 = r[2].uw[0];
                    r[1].ud[0] = 0x1ea0000;
                    dngMessMan(call.ram).messageId = r[3].uw[0];
                    r[1].ud[0] = 0x1ea0000;
                    dngMessMan(call.ram).framesLeft = 0;
                    r[1].ud[0] = 0x1ea0000;
                    dngMessMan(call.ram).altWindow = 0;
                    r[1].ud[0] = 0x1ea0000;
                    dngMessMan(call.ram).word20 = 0;
                    r[1].ud[0] = 0x1ea0000;
                    dngMessMan(call.ram).holdFrames = 0;
                    r[1].ud[0] = 0x1ea0000;
                    dngMessMan(call.ram).pending = r[2].uw[0];
                    r[2].ud[0] = sx(world().dunStatus);
                    r[1].ud[0] = 0x10000;
                    r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                    r[2].ud[0] = sx(word(call, r[1].uw[0] - 0x74f0));
                    if (r[2].ud[0] != r[3].ud[0])
                    {
                        r[2].ud[0] = 0x1ea0000;
                        r[4].ud[0] = 0x1ea7690;
                        if (call.callGuest(8, 0x1b5b90, 0x1db4d98)) // CDngMessageMan::LimmitZone
                            return;
                    L1db4d98:
                        r[4].ud[0] = 0x1b;
                        r[5].ud[0] = sx(0xffffffff);
                        if (call.callGuest(8, 0x15b880, 0x1db4da8)) // SndSPSePlay
                            return;
                    }
                L1db4da8:
                    r[4].ud[0] = sx(world().dunStatus);
                    if (call.callGuest(8, 0x1be890, 0x1db4db4)) // CUserStatus::CheckLife
                        return;
                L1db4db4:
                    if (sd(r[2].ud[0]) <= 0)
                    {
                        r[4].ud[0] = sx(world().dunStatus);
                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[4].uw[0])));
                        r[3].ud[0] = 1;
                        r[2].ud[0] = sx(r[2].uw[0] << 1);
                        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
                        half(call, r[2].uw[0] + 0x12) = static_cast<uint16_t>(r[3].uw[0]);
                    }
                    r[2].ud[0] = 1;
                    w.dunFloorTitle = r[2].uw[0];
                    w.dunMiniMapStatus = 0;
                    w.dunMiniMapSaved = 0;
                    r[2].ud[0] = sx(0xffffffa0);
                    w.dunFloorTitleStep = r[2].uw[0];
                    w.dunFloorTitleFrame = 0;
                    w.dunMode = 0;
                    r[2].ud[0] = 0x1dc0000;
                    r[4].ud[0] = 0x1dc2f88;
                    if (call.callGuest(8, 0x104698, 0x1db4e04)) // printf
                        return;
                L1db4e04:
                    goto L1db7268;
                L1db4e0c:
                    r[1].ud[0] = 0x1d50000;
                    btEventInfo(call.ram).request = 0;
                    if (call.callGuest(8, 0x1bb5e0, 0x1db4e1c)) // BtSystemScriptAfter
                        return;
                L1db4e1c:
                    r[1].ud[0] = 0x1d50000;
                    r[2].ud[0] = sx(btEventInfo(call.ram).requestEvent);
                    r[1].ud[0] = 0x1d50000;
                    btEventInfo(call.ram).nextEvent = r[2].uw[0];
                    r[2].ud[0] = 0x190;
                    w.dunMode = r[2].uw[0];
                    goto L1db7268;
                L1db4e3c:
                    if (call.callGuest(8, 0x1d3440, 0x1db4e44)) // BtMiniItemSelect_Loop
                        return;
                L1db4e44:
                    if (r[2].ud[0] != 0)
                    {
                        r[2].ud[0] = 0x191;
                        w.dunMode = r[2].uw[0];
                        r[2].ud[0] = sx(0xffffffff);
                        r[1].ud[0] = 0x1eb0000;
                        dngMes1(call.ram).mesId = r[2].uw[0];
                        r[1].ud[0] = 0x1ec0000;
                        dngMes2(call.ram).mesId = r[2].uw[0];
                        r[1].ud[0] = 0x1ec0000;
                        dngMesStb(call.ram).mesId = r[2].uw[0];
                        goto L1db7268;
                    L1db4e78:
                        r[5].ud[0] = sx(world().btUraDungeon);
                        r[4].ud[0] = sx(world().nowMonstorUnit);
                        DC_FIELD(CMonstorUnit, baseModelCount, call.ram, r[4].uw[0]) = 0;
                        DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[4].uw[0]) = 0;
                        r[6] = {};
                        goto L1db4eb4;
                    L1db4e94:
                        r[3].ud[0] = sx(r[6].uw[0] << 4);
                        r[2].ud[0] = 0x1f00000;
                        r[2].ud[0] = 0x1f066e0;
                        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                        r[2].ud[0] = sx(r[6].uw[0] << 2);
                        r[2].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
                        word(call, r[2].uw[0]) = r[3].uw[0];
                        r[6].ud[0] = sx(r[6].uw[0] + 0x1);
                    L1db4eb4:
                        r[2].ud[0] = sd(r[6].ud[0]) < 16 ? 1 : 0;
                        if (r[2].ud[0] != 0)
                        {
                            if (call.checkpoint(32, 0x1db4e94))
                                return;
                            goto L1db4e94;
                        }
                        r[2].ud[0] = sx(0xffffffff);
                        word(call, r[4].uw[0] + 0x94) = r[2].uw[0];
                        if (call.callGuest(8, 0x1df9f0, 0x1db4ed0)) // CMonstorUnit::CleanViewMonstor
                            return;
                    L1db4ed0:
                        if (call.callGuest(8, 0x1e67a0, 0x1db4ed8)) // BtSetEventExtendTable
                            return;
                    L1db4ed8:
                        r[2].ud[0] = sx(world().btUraDungeon);
                        if (r[2].ud[0] == 0)
                        {
                            r[2].ud[0] = 1;
                            world().btUraDungeon = r[2].uw[0];
                            r[2].ud[0] = 0x1dd0000;
                            r[2].ud[0] = 0x1dd56f0;
                            world().nowDngMap = r[2].uw[0];
                            r[2].ud[0] = 0x1df0000;
                            r[2].ud[0] = 0x1df5eb0;
                            world().dunEventMan = r[2].uw[0];
                            r[4].ud[0] = sx(world().nowDngMap);
                            if (call.callGuest(8, 0x1c8e50, 0x1db4f10)) // CDungeonMap::RsetMimicEvent
                                return;
                        L1db4f10:
                            r[2].ud[0] = 0x1ea0000;
                            r[2].ud[0] = 0x1ea7ce0;
                            world().dunRandomItem = r[2].uw[0];
                            r[4].ud[0] = sx(world().nowMonstorUnit);
                            r[5].ud[0] = sx(world().btUraDungeon);
                            if (call.callGuest(8, 0x1df9f0, 0x1db4f2c)) // CMonstorUnit::CleanViewMonstor
                                return;
                        L1db4f2c:
                            r[5].ud[0] = sx(world().btUraDungeon);
                            r[4].ud[0] = sx(world().nowMonstorUnit);
                            DC_FIELD(CMonstorUnit, baseModelCount, call.ram, r[4].uw[0]) = 0;
                            DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[4].uw[0]) = 0;
                            r[6] = {};
                            goto L1db4f68;
                        L1db4f48:
                            r[3].ud[0] = sx(r[6].uw[0] << 4);
                            r[2].ud[0] = 0x1f00000;
                            r[2].ud[0] = 0x1f066e0;
                            r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                            r[2].ud[0] = sx(r[6].uw[0] << 2);
                            r[2].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
                            word(call, r[2].uw[0]) = r[3].uw[0];
                            r[6].ud[0] = sx(r[6].uw[0] + 0x1);
                        L1db4f68:
                            r[2].ud[0] = sd(r[6].ud[0]) < 16 ? 1 : 0;
                            if (r[2].ud[0] != 0)
                            {
                                if (call.checkpoint(32, 0x1db4f48))
                                    return;
                                goto L1db4f48;
                            }
                            r[2].ud[0] = sx(0xffffffff);
                            word(call, r[4].uw[0] + 0x94) = r[2].uw[0];
                            if (call.callGuest(8, 0x1df9f0, 0x1db4f84)) // CMonstorUnit::CleanViewMonstor
                                return;
                        L1db4f84:
                            if (call.callGuest(8, 0x1e67a0, 0x1db4f8c)) // BtSetEventExtendTable
                                return;
                        L1db4f8c:
                            r[4].ud[0] = 1;
                            if (call.callGuest(8, 0x1db9330, 0x1db4f98)) // BtLoadMonstor
                                return;
                        L1db4f98:
                            r[4].ud[0] = sx(world().nowMonstorUnit);
                            r[2].ud[0] = 0x1dd0000;
                            r[5].ud[0] = 0x1dd56f0;
                            r[6].ud[0] = 8;
                            r[7].ud[0] = sx(0xffffffff);
                            r[8] = {};
                            if (call.callGuest(8, 0x1d7fc0, 0x1db4fb8)) // CMonstorUnit::ArrangementPos
                                return;
                        L1db4fb8:
                            r[4].ud[0] = sx(world().nowDngMap);
                            r[1].ud[0] = 0x10000;
                            r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
                            r[5].ud[0] = sx(word(call, r[1].uw[0] - 0x4214));
                            if (call.callGuest(8, 0x1c24c0, 0x1db4fd0)) // CDungeonMap::DrawMapCalc
                                return;
                        L1db4fd0:
                            r[2].ud[0] = 1;
                            w.dunMapCalc = r[2].uw[0];
                        }
                        else
                        {
                            world().btUraDungeon = 0;
                            r[2].ud[0] = 0x1dc0000;
                            r[2].ud[0] = 0x1dc4be0;
                            world().nowDngMap = r[2].uw[0];
                            r[2].ud[0] = 0x1df0000;
                            r[2].ud[0] = 0x1df36b0;
                            world().dunEventMan = r[2].uw[0];
                            r[2].ud[0] = 0x1e00000;
                            r[2].ud[0] = 0x1df87d0;
                            world().nowMonstorUnit = r[2].uw[0];
                            r[4].ud[0] = sx(world().nowDngMap);
                            if (call.callGuest(8, 0x1c8e50, 0x1db5014)) // CDungeonMap::RsetMimicEvent
                                return;
                        L1db5014:
                            r[2].ud[0] = 0x1ea0000;
                            r[2].ud[0] = 0x1ea76c0;
                            world().dunRandomItem = r[2].uw[0];
                            r[2].ud[0] = 0x1e00000;
                            r[4].ud[0] = 0x1df87d0;
                            r[5].ud[0] = sx(world().btUraDungeon);
                            if (call.callGuest(8, 0x1df9f0, 0x1db5034)) // CMonstorUnit::CleanViewMonstor
                                return;
                        L1db5034:
                            r[5].ud[0] = sx(world().btUraDungeon);
                            r[1].ud[0] = 0x1e00000;
                            mainMonstorUnit(call.ram).word48 = 0;
                            r[1].ud[0] = 0x1e00000;
                            mainMonstorUnit(call.ram).currentUnit = 0;
                            r[6] = {};
                            goto L1db507c;
                        L1db5054:
                            r[3].ud[0] = sx(r[6].uw[0] << 4);
                            r[2].ud[0] = 0x1f00000;
                            r[2].ud[0] = 0x1f066e0;
                            r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                            r[3].ud[0] = sx(r[6].uw[0] << 2);
                            r[2].ud[0] = 0x1e00000;
                            r[2].ud[0] = 0x1df87d0;
                            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                            word(call, r[2].uw[0]) = r[4].uw[0];
                            r[6].ud[0] = sx(r[6].uw[0] + 0x1);
                        L1db507c:
                            r[2].ud[0] = sd(r[6].ud[0]) < 16 ? 1 : 0;
                            if (r[2].ud[0] != 0)
                            {
                                if (call.checkpoint(32, 0x1db5054))
                                    return;
                                goto L1db5054;
                            }
                            r[2].ud[0] = sx(0xffffffff);
                            r[1].ud[0] = 0x1e00000;
                            mainMonstorUnit(call.ram).pendingEvent = r[2].uw[0];
                            r[2].ud[0] = 0x1e00000;
                            r[4].ud[0] = 0x1df87d0;
                            if (call.callGuest(8, 0x1df9f0, 0x1db50a4)) // CMonstorUnit::CleanViewMonstor
                                return;
                        L1db50a4:
                            if (call.callGuest(8, 0x1e67a0, 0x1db50ac)) // BtSetEventExtendTable
                                return;
                        L1db50ac:
                            r[4] = {};
                            if (call.callGuest(8, 0x1db9330, 0x1db50b8)) // BtLoadMonstor
                                return;
                        L1db50b8:
                            r[2].ud[0] = 0x1e00000;
                            r[4].ud[0] = 0x1df87d0;
                            r[2].ud[0] = 0x1dc0000;
                            r[5].ud[0] = 0x1dc4be0;
                            r[6].ud[0] = 0xf;
                            r[7].ud[0] = sx(0xffffffff);
                            r[8] = {};
                            if (call.callGuest(8, 0x1d7fc0, 0x1db50dc)) // CMonstorUnit::ArrangementPos
                                return;
                        L1db50dc:
                            r[4].ud[0] = sx(world().nowDngMap);
                            r[1].ud[0] = 0x10000;
                            r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
                            r[5].ud[0] = sx(word(call, r[1].uw[0] - 0x4214));
                            if (call.callGuest(8, 0x1c24c0, 0x1db50f4)) // CDungeonMap::DrawMapCalc
                                return;
                        L1db50f4:
                            w.dunMapCalc = 0;
                        }
                        r[2].ud[0] = 0x191;
                        w.dunMode = r[2].uw[0];
                        goto L1db7268;
                    L1db5108:
                        r[2].ud[0] = 1;
                        w.dunPaused = r[2].uw[0];
                        world().dunHudFlag3 = r[2].uw[0];
                        world().dunHudFlag4 = r[2].uw[0];
                        r[1].ud[0] = 0x1d50000;
                        world().debugStatus.page = r[2].uw[0];
                        r[2].ud[0] = 0x1cc0000;
                        r[4].ud[0] = 0x1cbc540;
                        r[5].ud[0] = 0xf00f;
                        r[6].ud[0] = 0x14;
                        r[7].ud[0] = 3;
                        if (call.callGuest(8, 0x12b560, 0x1db513c)) // CGamePad::SetAutoRepeat
                            return;
                    L1db513c:
                        r[2].ud[0] = sx(w.dunMode);
                        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                        w.dunMode = r[2].uw[0];
                        goto L1db7268;
                    L1db5150:
                        if (call.callGuest(8, 0x1b47c0, 0x1db5158)) // DebugInfomationIF
                            return;
                    L1db5158:
                        r[3].ud[0] = 0x78;
                        if (r[2].ud[0] != r[3].ud[0])
                        {
                            r[3].ud[0] = 0x5a;
                            if (r[2].ud[0] != r[3].ud[0])
                            {
                                r[3].ud[0] = 0x50;
                                if (r[2].ud[0] != r[3].ud[0])
                                {
                                    r[3].ud[0] = 1;
                                    if (r[2].ud[0] != r[3].ud[0])
                                    {
                                        r[3].ud[0] = 0x8c;
                                        if (r[2].ud[0] != r[3].ud[0])
                                        {
                                            r[3].ud[0] = 0x64;
                                            if (r[2].ud[0] != r[3].ud[0])
                                            {
                                                r[3].ud[0] = 0x3c;
                                                if (r[2].ud[0] != r[3].ud[0])
                                                {
                                                    r[3].ud[0] = 0x28;
                                                    if (r[2].ud[0] != r[3].ud[0])
                                                    {
                                                        goto L1db7268;
                                                    }
                                                    r[2].ud[0] = 0x1cc0000;
                                                    r[4].ud[0] = 0x1cbc540;
                                                    if (call.callGuest(8, 0x12b8f0, 0x1db51d0)) // CGamePad::AutoRepeatOff
                                                        return;
                                                L1db51d0:
                                                    w.dunPaused = 0;
                                                    world().dunHudFlag3 = 0;
                                                    world().dunHudFlag4 = 0;
                                                    r[2].ud[0] = sx(w.dunMode);
                                                    r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                                                    w.dunMode = r[2].uw[0];
                                                    goto L1db7268;
                                                }
                                                r[2].ud[0] = 0x1cc0000;
                                                r[4].ud[0] = 0x1cbc540;
                                                if (call.callGuest(8, 0x12b8f0, 0x1db5200)) // CGamePad::AutoRepeatOff
                                                    return;
                                            L1db5200:
                                                w.dunPaused = 0;
                                                world().dunHudFlag3 = 0;
                                                world().dunHudFlag4 = 0;
                                                r[2].ud[0] = 0xe3;
                                                w.dunMode = r[2].uw[0];
                                                goto L1db7268;
                                            }
                                            r[2].ud[0] = 0x1cc0000;
                                            r[4].ud[0] = 0x1cbc540;
                                            if (call.callGuest(8, 0x12b8f0, 0x1db522c)) // CGamePad::AutoRepeatOff
                                                return;
                                        L1db522c:
                                            w.dunPaused = 0;
                                            world().dunHudFlag3 = 0;
                                            world().dunHudFlag4 = 0;
                                            r[2].ud[0] = 0xe4;
                                            w.dunMode = r[2].uw[0];
                                            goto L1db7268;
                                        }
                                        r[2].ud[0] = 0x1cc0000;
                                        r[4].ud[0] = 0x1cbc540;
                                        if (call.callGuest(8, 0x12b8f0, 0x1db5258)) // CGamePad::AutoRepeatOff
                                            return;
                                    L1db5258:
                                        w.dunPaused = 0;
                                        world().dunHudFlag3 = 0;
                                        world().dunHudFlag4 = 0;
                                        w.dunMode = 0;
                                        goto L1db7268;
                                    }
                                    r[2].ud[0] = 0x1cc0000;
                                    r[4].ud[0] = 0x1cbc540;
                                    if (call.callGuest(8, 0x12b8f0, 0x1db5280)) // CGamePad::AutoRepeatOff
                                        return;
                                L1db5280:
                                    w.dunPaused = 0;
                                    world().dunHudFlag3 = 0;
                                    world().dunHudFlag4 = 0;
                                    r[1].ud[0] = 0x1d50000;
                                    r[2].ud[0] = sx(world().debugStatus.setting40);
                                    w.dunMapCalc = r[2].uw[0];
                                    w.dunMode = 0;
                                    goto L1db7268;
                                }
                                r[2].ud[0] = 0x1cc0000;
                                r[4].ud[0] = 0x1cbc540;
                                if (call.callGuest(8, 0x12b8f0, 0x1db52b4)) // CGamePad::AutoRepeatOff
                                    return;
                            L1db52b4:
                                r[16] = {};
                                goto L1db532c;
                            L1db52c0:
                                r[3].ud[0] = sx(world().nowDngMap);
                                r[2].ud[0] = sx(r[16].uw[0] << 5);
                                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                r[1].ud[0] = 0x10000;
                                r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                                r[5].ud[0] = sx(word(call, r[1].uw[0] - 0x4370));
                                r[2].ud[0] = sx(0xffffffff);
                                if (r[5].ud[0] != r[2].ud[0])
                                {
                                    r[6].ud[0] = sx(world().dunStatus);
                                    r[7].ud[0] = sx(world().dunNumber);
                                    r[2].ud[0] = sx(r[7].uw[0] << 4);
                                    r[3].ud[0] = sx(r[2].uw[0] - r[7].uw[0]);
                                    r[2].ud[0] = sx(r[3].uw[0] << 2);
                                    r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                                    r[2].ud[0] = sx(r[2].uw[0] << 4);
                                    r[3].ud[0] = sx(r[2].uw[0] + r[6].uw[0]);
                                    r[2].ud[0] = sx(r[5].uw[0] << 1);
                                    r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
                                    r[2].ud[0] = sx(r[2].uw[0] << 2);
                                    r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                    r[4].ud[0] = sx(word(call, r[2].uw[0] + 0x2078));
                                    r[8].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, floor, call.ram, r[6].uw[0])));
                                    r[6].ud[0] = sx(world().saveDataPtr);
                                    if (call.callGuest(8, 0x1b7470, 0x1db5328)) // getAtraToSaveData
                                        return;
                                }
                            L1db5328:
                                r[16].ud[0] = sx(r[16].uw[0] + 0x1);
                            L1db532c:
                                r[2].ud[0] = sd(r[16].ud[0]) < 8 ? 1 : 0;
                                if (r[2].ud[0] != 0)
                                {
                                    if (call.checkpoint(32, 0x1db52c0))
                                        return;
                                    goto L1db52c0;
                                }
                                w.dunPaused = 0;
                                world().dunHudFlag3 = 0;
                                world().dunHudFlag4 = 0;
                                w.dunMode = 0;
                                goto L1db7268;
                            }
                            r[2].ud[0] = 0x1cc0000;
                            r[4].ud[0] = 0x1cbc540;
                            if (call.callGuest(8, 0x12b8f0, 0x1db5360)) // CGamePad::AutoRepeatOff
                                return;
                        L1db5360:
                            w.dunPaused = 0;
                            world().dunHudFlag3 = 0;
                            world().dunHudFlag4 = 0;
                            r[2].ud[0] = sx(w.dunMode);
                            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                            w.dunMode = r[2].uw[0];
                            goto L1db7268;
                        }
                        r[2].ud[0] = 0x1cc0000;
                        r[4].ud[0] = 0x1cbc540;
                        if (call.callGuest(8, 0x12b8f0, 0x1db5390)) // CGamePad::AutoRepeatOff
                            return;
                    L1db5390:
                        r[1].ud[0] = 0x1d50000;
                        r[4].ud[0] = sx(world().debugStatus.setting44);
                        r[1].ud[0] = r[4].ud[0] < 0x6 ? 1 : 0;
                        if (r[1].ud[0] != 0)
                        {
                            r[2].ud[0] = 0x1dc0000;
                            r[3].ud[0] = 0x1dc2ff0;
                            r[2].ud[0] = sx(r[4].uw[0] << 2);
                            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                            r[2].ud[0] = sx(word(call, r[2].uw[0]));
                            {
                                const uint32_t target = r[2].uw[0];
                                if (call.checkpoint(8, target))
                                    return;
                                if (call.jump(target))
                                    return;
                                switch (target)
                                {
                                case 0x1db53c0: goto L1db53c0;
                                case 0x1db53f0: goto L1db53f0;
                                case 0x1db5404: goto L1db5404;
                                case 0x1db5418: goto L1db5418;
                                case 0x1db542c: goto L1db542c;
                                case 0x1db5440: goto L1db5440;
                                default: break;
                                }
                                call.tailCall(target); // none of the cases: dispatched (bozo_call_indirect)
                                return;
                            }
                        L1db53c0:
                            r[3].ud[0] = sx(world().dunStatus);
                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[3].uw[0])));
                            r[2].ud[0] = sx(r[2].uw[0] << 2);
                            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                            word(call, r[2].uw[0] + 0x42c8) = 0;
                            r[3].ud[0] = sx(world().dunStatus);
                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[3].uw[0])));
                            r[2].ud[0] = sx(r[2].uw[0] << 1);
                            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                            half(call, r[2].uw[0] + 0x42e0) = static_cast<uint16_t>(0);
                            goto L1db544c;
                        L1db53f0:
                            r[4].ud[0] = 4;
                            if (call.callGuest(8, 0x1b1bb0, 0x1db53fc)) // BtSetStatusErr
                                return;
                        L1db53fc:
                            goto L1db544c;
                        L1db5404:
                            r[4].ud[0] = 8;
                            if (call.callGuest(8, 0x1b1bb0, 0x1db5410)) // BtSetStatusErr
                                return;
                        L1db5410:
                            goto L1db544c;
                        L1db5418:
                            r[4].ud[0] = 0x10;
                            if (call.callGuest(8, 0x1b1bb0, 0x1db5424)) // BtSetStatusErr
                                return;
                        L1db5424:
                            goto L1db544c;
                        L1db542c:
                            r[4].ud[0] = 0x20;
                            if (call.callGuest(8, 0x1b1bb0, 0x1db5438)) // BtSetStatusErr
                                return;
                        L1db5438:
                            goto L1db544c;
                        L1db5440:
                            r[4].ud[0] = 0x40;
                            if (call.callGuest(8, 0x1b1bb0, 0x1db544c)) // BtSetStatusErr
                                return;
                        }
                    L1db544c:
                        w.dunPaused = 0;
                        world().dunHudFlag3 = 0;
                        world().dunHudFlag4 = 0;
                        w.dunMode = 0;
                        goto L1db7268;
                    L1db5464:
                        r[1].ud[0] = 0x1d50000;
                        r[2].ud[0] = sx(world().debugStatus.setting2C);
                        r[1].ud[0] = 0x1d50000;
                        btEventInfo(call.ram).nextEvent = r[2].uw[0];
                        r[1].ud[0] = 0x1d50000;
                        r[2].ud[0] = sx(world().debugStatus.setting30);
                        r[1].ud[0] = 0x1d50000;
                        btEventInfo(call.ram).scriptReload = r[2].uw[0];
                        r[1].ud[0] = 0x1d50000;
                        btEventInfo(call.ram).actionMode = 0;
                        r[4].ud[0] = sx(world().dunNumber);
                        if (call.callGuest(8, 0x1bb260, 0x1db5498)) // BtSystemScriptLoad
                            return;
                    L1db5498:
                        r[2].ud[0] = 0x190;
                        w.dunMode = r[2].uw[0];
                        goto L1db7268;
                    L1db54a8:
                        r[5].ud[0] = sx(world().btUraDungeon);
                        r[4].ud[0] = sx(world().nowMonstorUnit);
                        DC_FIELD(CMonstorUnit, baseModelCount, call.ram, r[4].uw[0]) = 0;
                        DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[4].uw[0]) = 0;
                        r[6] = {};
                        goto L1db54e4;
                    L1db54c4:
                        r[3].ud[0] = sx(r[6].uw[0] << 4);
                        r[2].ud[0] = 0x1f00000;
                        r[2].ud[0] = 0x1f066e0;
                        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                        r[2].ud[0] = sx(r[6].uw[0] << 2);
                        r[2].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
                        word(call, r[2].uw[0]) = r[3].uw[0];
                        r[6].ud[0] = sx(r[6].uw[0] + 0x1);
                    L1db54e4:
                        r[2].ud[0] = sd(r[6].ud[0]) < 16 ? 1 : 0;
                        if (r[2].ud[0] != 0)
                        {
                            if (call.checkpoint(32, 0x1db54c4))
                                return;
                            goto L1db54c4;
                        }
                        r[2].ud[0] = sx(0xffffffff);
                        word(call, r[4].uw[0] + 0x94) = r[2].uw[0];
                        if (call.callGuest(8, 0x1df9f0, 0x1db5500)) // CMonstorUnit::CleanViewMonstor
                            return;
                    L1db5500:
                        if (call.callGuest(8, 0x1e67a0, 0x1db5508)) // BtSetEventExtendTable
                            return;
                    L1db5508:
                        r[4] = {};
                        if (call.callGuest(8, 0x1db9330, 0x1db5514)) // BtLoadMonstor
                            return;
                    L1db5514:
                        r[4].ud[0] = sx(world().nowMonstorUnit);
                        r[5].ud[0] = sx(world().btUraDungeon);
                        if (call.callGuest(8, 0x1df9f0, 0x1db5524)) // CMonstorUnit::CleanViewMonstor
                            return;
                    L1db5524:
                        r[4].ud[0] = sx(world().nowMonstorUnit);
                        r[5].ud[0] = sx(world().nowDngMap);
                        r[1].ud[0] = 0x1d50000;
                        r[6].ud[0] = sx(world().debugStatus.setting34);
                        r[7].ud[0] = sx(0xffffffff);
                        r[8] = {};
                        if (call.callGuest(8, 0x1d7fc0, 0x1db5544)) // CMonstorUnit::ArrangementPos
                            return;
                    L1db5544:
                        w.dunMode = 0;
                        goto L1db7268;
                    L1db5550:
                        r[5].ud[0] = sx(world().btUraDungeon);
                        r[4].ud[0] = sx(world().nowMonstorUnit);
                        DC_FIELD(CMonstorUnit, baseModelCount, call.ram, r[4].uw[0]) = 0;
                        DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[4].uw[0]) = 0;
                        r[6] = {};
                        goto L1db558c;
                    L1db556c:
                        r[3].ud[0] = sx(r[6].uw[0] << 4);
                        r[2].ud[0] = 0x1f00000;
                        r[2].ud[0] = 0x1f066e0;
                        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                        r[2].ud[0] = sx(r[6].uw[0] << 2);
                        r[2].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
                        word(call, r[2].uw[0]) = r[3].uw[0];
                        r[6].ud[0] = sx(r[6].uw[0] + 0x1);
                    L1db558c:
                        r[2].ud[0] = sd(r[6].ud[0]) < 16 ? 1 : 0;
                        if (r[2].ud[0] != 0)
                        {
                            if (call.checkpoint(32, 0x1db556c))
                                return;
                            goto L1db556c;
                        }
                        r[2].ud[0] = sx(0xffffffff);
                        word(call, r[4].uw[0] + 0x94) = r[2].uw[0];
                        if (call.callGuest(8, 0x1df9f0, 0x1db55a8)) // CMonstorUnit::CleanViewMonstor
                            return;
                    L1db55a8:
                        if (call.callGuest(8, 0x1e67a0, 0x1db55b0)) // BtSetEventExtendTable
                            return;
                    L1db55b0:
                        r[4] = {};
                        if (call.callGuest(8, 0x1db9330, 0x1db55bc)) // BtLoadMonstor
                            return;
                    L1db55bc:
                        r[4].ud[0] = sx(world().nowMonstorUnit);
                        r[5].ud[0] = sx(world().btUraDungeon);
                        if (call.callGuest(8, 0x1df9f0, 0x1db55cc)) // CMonstorUnit::CleanViewMonstor
                            return;
                    L1db55cc:
                        r[4].ud[0] = sx(world().nowMonstorUnit);
                        r[5].ud[0] = sx(world().nowDngMap);
                        r[1].ud[0] = 0x1d50000;
                        r[6].ud[0] = sx(world().debugStatus.setting3C);
                        r[1].ud[0] = 0x1d50000;
                        r[7].ud[0] = sx(world().debugStatus.setting38);
                        r[8] = {};
                        if (call.callGuest(8, 0x1d7fc0, 0x1db55f0)) // CMonstorUnit::ArrangementPos
                            return;
                    L1db55f0:
                        w.dunMode = 0;
                        goto L1db7268;
                    L1db55fc:
                        r[2].ud[0] = 0x1cc0000;
                        r[4].ud[0] = 0x1cbc540;
                        r[5].ud[0] = 0x800;
                        if (call.callGuest(8, 0x12b870, 0x1db5610)) // CGamePad::Down
                            return;
                    L1db5610:
                        if (r[2].ud[0] != 0)
                        {
                            w.dunPaused = 0;
                            w.dunPlayStarted = 0;
                            world().dunHudFlag3 = 0;
                            world().dunHudFlag4 = 0;
                            r[4].ud[0] = 1;
                            r[5].ud[0] = sx(0xffffffff);
                            r[6] = {};
                            if (call.callGuest(8, 0x15a6b0, 0x1db563c)) // SndSePlay
                                return;
                        L1db563c:
                            r[4].ud[0] = 1;
                            if (call.callGuest(8, 0x140f20, 0x1db5648)) // PlayTimeCountFlag
                                return;
                        L1db5648:
                            r[2].ud[0] = sx(w.dunEyeCameraOn);
                            if (r[2].ud[0] != 0)
                            {
                                r[2].ud[0] = 0xa;
                                w.dunMode = r[2].uw[0];
                                goto L1db7268;
                            }
                            w.dunMode = 0;
                            goto L1db7268;
                        L1db5670:
                            f[12] = 0;
                            r[2].ud[0] = 0x1dc0000;
                            r[4].ud[0] = 0x1dc4bd0;
                            if (call.callGuest(8, 0x13e650, 0x1db5684)) // CDispCtrl::FadeInit
                                return;
                        L1db5684:
                            r[2].ud[0] = 0x41000000;
                            f[12] = r[2].uw[0];
                            r[2].ud[0] = 0x1dc0000;
                            r[4].ud[0] = 0x1dc4bd0;
                            if (call.callGuest(8, 0x13e610, 0x1db569c)) // CDispCtrl::FadeOutStart
                                return;
                        L1db569c:
                            if (call.callGuest(8, 0x1dbe970, 0x1db56a4)) // autoCamTrial
                                return;
                        L1db56a4:
                            r[2].ud[0] = sx(w.dunMode);
                            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                            w.dunMode = r[2].uw[0];
                            goto L1db7268;
                        L1db56b8:
                            if (call.callGuest(8, 0x1dbe970, 0x1db56c0)) // autoCamTrial
                                return;
                        L1db56c0:
                            r[2].ud[0] = 0x1dc0000;
                            r[4].ud[0] = 0x1dc4bd0;
                            if (call.callGuest(8, 0x13e670, 0x1db56d0)) // CDispCtrl::GetRate
                                return;
                        L1db56d0:
                            r[2].ud[0] = 0x43000000;
                            f[1] = r[2].uw[0];
                            {
                                const bool c = bozo::ps2f::lt(f[0], f[1]);
                                call.leaveCondition(c);
                                if (c)
                                    goto L1db7268;
                            }
                            r[4].ud[0] = 0x320;
                            r[5].ud[0] = sx(0xffffffff);
                            if (call.callGuest(8, 0x141d30, 0x1db56fc)) // MapJump
                                return;
                        L1db56fc:
                            r[2].ud[0] = 1;
                            w.dunExitFloor = r[2].uw[0];
                            goto L1db7268;
                        L1db570c:
                            if (call.callGuest(8, 0x1d3bf0, 0x1db5714)) // BtEscape_Init
                                return;
                        L1db5714:
                            r[2].ud[0] = sx(w.dunMode);
                            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                            w.dunMode = r[2].uw[0];
                            goto L1db7268;
                        L1db5728:
                            if (call.callGuest(8, 0x1d3d40, 0x1db5730)) // BtEscape_Loop
                                return;
                        L1db5730:
                            if (r[2].ud[0] != 0)
                            {
                                r[2].ud[0] = 0x43000000;
                                f[12] = r[2].uw[0];
                                r[2].ud[0] = 0x1dc0000;
                                r[4].ud[0] = 0x1dc4bd0;
                                if (call.callGuest(8, 0x13e650, 0x1db5750)) // CDispCtrl::FadeInit
                                    return;
                            L1db5750:
                                r[2].ud[0] = 0xb0;
                                w.dunMode = r[2].uw[0];
                                goto L1db7268;
                            L1db5760:
                                f[12] = 0;
                                r[2].ud[0] = 0x1dc0000;
                                r[4].ud[0] = 0x1dc4bd0;
                                if (call.callGuest(8, 0x13e650, 0x1db5774)) // CDispCtrl::FadeInit
                                    return;
                            L1db5774:
                                r[2].ud[0] = 0x41000000;
                                f[12] = r[2].uw[0];
                                r[2].ud[0] = 0x1dc0000;
                                r[4].ud[0] = 0x1dc4bd0;
                                if (call.callGuest(8, 0x13e610, 0x1db578c)) // CDispCtrl::FadeOutStart
                                    return;
                            L1db578c:
                                if (call.callGuest(8, 0x1dbe970, 0x1db5794)) // autoCamTrial
                                    return;
                            L1db5794:
                                r[2].ud[0] = sx(w.dunMode);
                                r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                                w.dunMode = r[2].uw[0];
                                goto L1db7268;
                            L1db57a8:
                                if (call.callGuest(8, 0x1dbe970, 0x1db57b0)) // autoCamTrial
                                    return;
                            L1db57b0:
                                r[2].ud[0] = 0x1dc0000;
                                r[4].ud[0] = 0x1dc4bd0;
                                if (call.callGuest(8, 0x13e670, 0x1db57c0)) // CDispCtrl::GetRate
                                    return;
                            L1db57c0:
                                r[2].ud[0] = 0x43000000;
                                f[1] = r[2].uw[0];
                                {
                                    const bool c = bozo::ps2f::lt(f[0], f[1]);
                                    call.leaveCondition(c);
                                    if (c)
                                        goto L1db7268;
                                }
                                r[4].ud[0] = sx(world().dunNumber);
                                r[1].ud[0] = r[4].ud[0] < 0x7 ? 1 : 0;
                                if (r[1].ud[0] != 0)
                                {
                                    r[2].ud[0] = 0x1dc0000;
                                    r[3].ud[0] = 0x1dc2fd0;
                                    r[2].ud[0] = sx(r[4].uw[0] << 2);
                                    r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                    r[2].ud[0] = sx(word(call, r[2].uw[0]));
                                    {
                                        const uint32_t target = r[2].uw[0];
                                        if (call.checkpoint(8, target))
                                            return;
                                        if (call.jump(target))
                                            return;
                                        switch (target)
                                        {
                                        case 0x1db5808: goto L1db5808;
                                        case 0x1db5814: goto L1db5814;
                                        case 0x1db5820: goto L1db5820;
                                        case 0x1db582c: goto L1db582c;
                                        case 0x1db5838: goto L1db5838;
                                        case 0x1db5844: goto L1db5844;
                                        case 0x1db5850: goto L1db5850;
                                        default: break;
                                        }
                                        call.tailCall(target); // none of the cases: dispatched (bozo_call_indirect)
                                        return;
                                    }
                                L1db5808:
                                    r[16] = {};
                                    goto L1db5854;
                                L1db5814:
                                    r[16].ud[0] = 1;
                                    goto L1db5854;
                                L1db5820:
                                    r[16].ud[0] = 0x13;
                                    goto L1db5854;
                                L1db582c:
                                    r[16].ud[0] = 0x2a;
                                    goto L1db5854;
                                L1db5838:
                                    r[16].ud[0] = 0x17;
                                    goto L1db5854;
                                L1db5844:
                                    r[16].ud[0] = 0x26;
                                    goto L1db5854;
                                L1db5850:
                                    r[16].ud[0] = 0x3c;
                                }
                            L1db5854:
                                r[4] = r[16];
                                r[5].ud[0] = sx(0xffffffff);
                                if (call.callGuest(8, 0x141d30, 0x1db5864)) // MapJump
                                    return;
                            L1db5864:
                                r[2].ud[0] = 2;
                                w.dunExitFloor = r[2].uw[0];
                                goto L1db7268;
                            L1db5874:
                                r[3].ud[0] = sx(world().dunActionButton);
                                r[2].ud[0] = sx(w.dunMenuButton);
                                r[5].ud[0] = r[3].ud[0] | r[2].ud[0];
                                r[2].ud[0] = 0x1cc0000;
                                r[4].ud[0] = 0x1cbc540;
                                if (call.callGuest(8, 0x12b870, 0x1db5890)) // CGamePad::Down
                                    return;
                            L1db5890:
                                if (r[2].ud[0] != 0)
                                {
                                    if (call.callGuest(8, 0x1600d0, 0x1db58a0)) // ClearSystemMes
                                        return;
                                L1db58a0:
                                    w.dunPaused = 0;
                                    world().dunHudFlag3 = 0;
                                    w.dunHudFlag2 = 0;
                                    world().dunHudFlag4 = 0;
                                    w.dunHudFlag = 0;
                                    w.dunMode = 0;
                                }
                                if (call.callGuest(8, 0x1dbe970, 0x1db58c0)) // autoCamTrial
                                    return;
                            L1db58c0:
                                goto L1db7268;
                            L1db58c8:
                                if (call.callGuest(8, 0x1d36a0, 0x1db58d0)) // BtGetGateKey_Loop
                                    return;
                            L1db58d0:
                                if (r[2].ud[0] != 0)
                                {
                                    w.dunMode = 0;
                                }
                                if (call.callGuest(8, 0x1dbe970, 0x1db58e4)) // autoCamTrial
                                    return;
                            L1db58e4:
                                goto L1db7268;
                            L1db58ec:
                                if (call.callGuest(8, 0x1d3b00, 0x1db58f4)) // BtGetAttach_Loop
                                    return;
                            L1db58f4:
                                if (r[2].ud[0] != 0)
                                {
                                    w.dunMode = 0;
                                    goto L1db7268;
                                L1db5908:
                                    if (call.callGuest(8, 0x1dc17e0, 0x1db5910)) // EyeCamera
                                        return;
                                L1db5910:
                                    r[2].ud[0] = 0x1cc0000;
                                    r[4].ud[0] = 0x1cbc540;
                                    r[5].ud[0] = 0x800;
                                    if (call.callGuest(8, 0x12b870, 0x1db5924)) // CGamePad::Down
                                        return;
                                L1db5924:
                                    if (r[2].ud[0] != 0)
                                    {
                                        r[2].ud[0] = 1;
                                        w.dunPlayStarted = r[2].uw[0];
                                        w.dunPaused = r[2].uw[0];
                                        world().dunHudFlag3 = r[2].uw[0];
                                        world().dunHudFlag4 = r[2].uw[0];
                                        r[4] = {};
                                        if (call.callGuest(8, 0x140f20, 0x1db594c)) // PlayTimeCountFlag
                                            return;
                                    L1db594c:
                                        r[4].ud[0] = 1;
                                        r[5].ud[0] = sx(0xffffffff);
                                        r[6] = {};
                                        if (call.callGuest(8, 0x15a6b0, 0x1db5960)) // SndSePlay
                                            return;
                                    L1db5960:
                                        r[2].ud[0] = 0x9b;
                                        w.dunMode = r[2].uw[0];
                                        goto L1db7268;
                                    }
                                    r[4].ud[0] = 4;
                                    if (call.callGuest(8, 0x1b1930, 0x1db597c)) // StatusErrCheck
                                        return;
                                L1db597c:
                                    if (r[2].ud[0] != 0)
                                    {
                                        r[2].ud[0] = 1;
                                        r[1].ud[0] = 0x1dc0000;
                                        btActStatus(call.ram).frozen = r[2].uw[0];
                                    }
                                    if (call.callGuest(8, 0x1af980, 0x1db5998)) // HealingWater
                                        return;
                                L1db5998:
                                    r[2].ud[0] = sx(world().dunStatus);
                                    r[18].ud[0] = 1;
                                    r[1].ud[0] = 0x10000;
                                    r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                                    word(call, r[1].uw[0] - 0x74f8) = r[18].uw[0];
                                    r[16] = {};
                                    r[17] = {};
                                    r[2].ud[0] = sx(world().nowDngMap);
                                    r[1].ud[0] = 0x10000;
                                    r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                                    r[2].ud[0] = sx(word(call, r[1].uw[0] - 0x4214));
                                    if (r[2].ud[0] != r[18].ud[0])
                                    {
                                        r[2].ud[0] = sx(world().dunNumber);
                                        if (r[2].ud[0] == 0)
                                        {
                                            r[4].ud[0] = sx(call.sp() + 0xb0);
                                            r[2].ud[0] = 0x1ea0000;
                                            r[5].ud[0] = 0x1ea1d30;
                                            if (call.callGuest(8, 0x121830, 0x1db59ec)) // sceVu0CopyVector
                                                return;
                                        L1db59ec:
                                            r[1].ud[0] = 0x1dc0000;
                                            velo(call.ram).velZ = 0;
                                            r[1].ud[0] = 0x1dc0000;
                                            velo(call.ram).velX = 0;
                                            r[2].ud[0] = sx(world().workBuffer);
                                            DC_FIELD(CDataAlloc2, used, call.ram, r[2].uw[0]) = 0;
                                            r[4].ud[0] = sx(world().workBuffer);
                                            r[5].ud[0] = 0x7d0;
                                            if (call.callGuest(8, 0x1278a0, 0x1db5a14)) // CDataAlloc2::Alloc
                                                return;
                                        L1db5a14:
                                            r[22] = r[2];
                                            r[2].ud[0] = 0x41a00000;
                                            f[1] = r[2].uw[0];
                                            f[2] = word(call, call.sp() + 0xb0);
                                            f[0] = bozo::fadd(call.ctx, f[1], f[2]);
                                            word(call, call.sp() + 0x640) = f[0];
                                            r[23].ud[0] = sx(call.sp() + 0xb4);
                                            f[3] = word(call, r[23].uw[0]);
                                            f[0] = bozo::fadd(call.ctx, f[1], f[3]);
                                            word(call, call.sp() + 0x644) = f[0];
                                            f[4] = word(call, call.sp() + 0xb8);
                                            f[0] = bozo::fadd(call.ctx, f[1], f[4]);
                                            word(call, call.sp() + 0x648) = f[0];
                                            f[0] = bozo::fsub(call.ctx, f[2], f[1]);
                                            word(call, call.sp() + 0x650) = f[0];
                                            r[2].ud[0] = 0x42200000;
                                            f[0] = r[2].uw[0];
                                            f[0] = bozo::fsub(call.ctx, f[3], f[0]);
                                            word(call, call.sp() + 0x654) = f[0];
                                            f[0] = bozo::fsub(call.ctx, f[4], f[1]);
                                            word(call, call.sp() + 0x658) = f[0];
                                            r[19] = {};
                                            w.dunMoveCount = 0;
                                            goto L1db5b8c;
                                        L1db5a7c:
                                            r[2].ud[0] = sx(0xffffffff);
                                            if (r[19].ud[0] == r[2].ud[0])
                                            {
                                                r[21] = {};
                                            }
                                            else
                                            {
                                                r[2].ud[0] = sx(r[20].uw[0] + r[3].uw[0]);
                                                r[21].ud[0] = sx(word(call, r[2].uw[0] + 0x49c));
                                            }
                                            if (r[21].ud[0] != 0)
                                            {
                                                r[2].ud[0] = sx(r[3].uw[0] + r[20].uw[0]);
                                                r[2].ud[0] = sx(r[2].uw[0] + 0x490);
                                                r[4].ud[0] = sx(call.sp() + 0x630);
                                                r[5].ud[0] = sx(r[2].uw[0] + 0x110);
                                                if (call.callGuest(8, 0x121830, 0x1db5ac0)) // sceVu0CopyVector
                                                    return;
                                            L1db5ac0:
                                                r[2].ud[0] = sx(world().nowDngMap);
                                                r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
                                                r[20].ud[0] = sx(r[2].uw[0] + 0x490);
                                                f[12] = word(call, r[2].uw[0] + 0x600);
                                                if (call.callGuest(8, 0x1110b0, 0x1db5ad8)) // fptosi
                                                    return;
                                            L1db5ad8:
                                                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[20].uw[0] + 0x10)));
                                                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                                r[1].ud[0] = sd(r[2].ud[0]) < 4 ? 1 : 0;
                                                if (r[1].ud[0] == 0)
                                                {
                                                    r[2].ud[0] = sx(r[2].uw[0] - 0x3);
                                                }
                                                r[3].ud[0] = 3;
                                                if (r[2].ud[0] == r[3].ud[0])
                                                {
                                                    r[2].ud[0] = sx(0xffffffff);
                                                }
                                                r[3].ud[0] = 0xffffffffc2b40000ull;
                                                f[1] = r[3].uw[0];
                                                f[0] = r[2].uw[0];
                                                f[0] = bozo::ps2f::fromInt(f[0]);
                                                f[1] = bozo::fmul(call.ctx, f[1], f[0]);
                                                f[0] = gpWord(call, -0x7f50);
                                                f[1] = bozo::fmul(call.ctx, f[0], f[1]);
                                                r[2].ud[0] = 0x43340000;
                                                f[0] = r[2].uw[0];
                                                f[13] = bozo::fdiv(call.ctx, f[1], f[0]);
                                                f[12] = 0;
                                                f[14] = f[12];
                                                r[4] = r[21];
                                                if (call.callGuest(8, 0x128dc0, 0x1db5b48)) // CFrame::SetRotation
                                                    return;
                                            L1db5b48:
                                                r[4] = r[21];
                                                r[5].ud[0] = sx(call.sp() + 0x630);
                                                if (call.callGuest(8, 0x127ee0, 0x1db5b58)) // CFrame::SetPosition
                                                    return;
                                            L1db5b58:
                                                r[3].ud[0] = sx(w.dunMoveCount);
                                                r[2].ud[0] = sx(r[3].uw[0] << 2);
                                                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                                r[2].ud[0] = sx(r[2].uw[0] << 4);
                                                r[5].ud[0] = sx(r[22].uw[0] + r[2].uw[0]);
                                                r[4] = r[21];
                                                r[6].ud[0] = sx(call.sp() + 0x640);
                                                if (call.callGuest(8, 0x12a390, 0x1db5b7c)) // CFrame::PickUpNearPoly
                                                    return;
                                            L1db5b7c:
                                                r[3].ud[0] = sx(w.dunMoveCount);
                                                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                                                w.dunMoveCount = r[2].uw[0];
                                            }
                                            r[19].ud[0] = sx(r[19].uw[0] + 0x1);
                                        L1db5b8c:
                                            r[3].ud[0] = sx(world().nowDngMap);
                                            r[2].ud[0] = sx(r[19].uw[0] << 3);
                                            r[2].ud[0] = sx(r[2].uw[0] - r[19].uw[0]);
                                            r[2].ud[0] = sx(r[2].uw[0] << 2);
                                            r[2].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
                                            r[20].ud[0] = sx(r[2].uw[0] << 4);
                                            r[2].ud[0] = sx(r[20].uw[0] + r[3].uw[0]);
                                            r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x640));
                                            if (r[2].ud[0] != 0)
                                            {
                                                if (call.checkpoint(32, 0x1db5a7c))
                                                    return;
                                                goto L1db5a7c;
                                            }
                                            r[4].ud[0] = sx(world().nowDranMapField);
                                            r[5] = r[22];
                                            r[6].ud[0] = sx(w.dunMoveCount);
                                            r[7].ud[0] = sx(call.sp() + 0x640);
                                            if (call.callGuest(8, 0x1cd510, 0x1db5bcc)) // CDranMapField::AddCollision
                                                return;
                                        L1db5bcc:
                                            w.dunMoveCount = r[2].uw[0];
                                            r[10].ud[0] = 1;
                                            r[2].ud[0] = sx(world().dunStatus);
                                            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[2].uw[0])));
                                            r[2].ud[0] = 5;
                                            if (r[3].ud[0] == r[2].ud[0])
                                            {
                                                r[10].ud[0] = 8;
                                            }
                                            r[4].ud[0] = sx(call.sp() + 0xb0);
                                            r[2].ud[0] = 0x1dc0000;
                                            r[5].ud[0] = 0x1dc2550;
                                            r[6].ud[0] = sx(call.sp() + 0x550);
                                            r[7].ud[0] = sx(call.sp() + 0x560);
                                            r[8] = r[22];
                                            r[9].ud[0] = sx(w.dunMoveCount);
                                            if (call.callGuest(8, 0x14a680, 0x1db5c10)) // MoveCheck
                                                return;
                                        L1db5c10:
                                            r[5].ud[0] = sx(w.dunMoveCount);
                                            r[2].ud[0] = sd(r[5].ud[0]) < 400 ? 1 : 0;
                                            if (r[2].ud[0] == 0)
                                            {
                                                r[2].ud[0] = 0x1dc0000;
                                                r[4].ud[0] = 0x1dc2f30;
                                                if (call.callGuest(8, 0x104698, 0x1db5c30)) // printf
                                                    return;
                                            }
                                        L1db5c30:
                                            r[2].ud[0] = 0x1f00000;
                                            r[4].ud[0] = 0x1f068a0;
                                            r[5].ud[0] = sx(call.sp() + 0x550);
                                            r[6].ud[0] = sx(call.sp() + 0xb0);
                                            if (call.callGuest(8, 0x1217b8, 0x1db5c48)) // sceVu0SubVector
                                                return;
                                        L1db5c48:
                                            r[1].ud[0] = 0x1dc0000;
                                            f[1] = velo(call.ram).velY;
                                            r[1].ud[0] = 0x1f00000;
                                            veloOld(call.ram).y = f[1];
                                            f[0] = gpWord(call, -0x7f80);
                                            f[1] = bozo::fsub(call.ctx, f[1], f[0]);
                                            r[1].ud[0] = 0x1dc0000;
                                            velo(call.ram).velY = f[1];
                                            r[2].ud[0] = 0xffffffffc1200000ull;
                                            f[0] = r[2].uw[0];
                                            {
                                                const bool c = bozo::ps2f::lt(f[1], f[0]);
                                                call.leaveCondition(c);
                                                if (!c)
                                                    goto L1db5c8c;
                                            }
                                            r[1].ud[0] = 0x1dc0000;
                                            velo(call.ram).velY = r[2].uw[0];
                                        L1db5c8c:
                                            r[4].ud[0] = sx(call.sp() + 0xb0);
                                            r[5].ud[0] = sx(call.sp() + 0x550);
                                            if (call.callGuest(8, 0x121830, 0x1db5c9c)) // sceVu0CopyVector
                                                return;
                                        L1db5c9c:
                                            r[2].ud[0] = sx(word(call, call.sp() + 0x560));
                                            if (r[2].ud[0] != 0)
                                            {
                                                r[1].ud[0] = 0x1dc0000;
                                                velo(call.ram).velY = 0;
                                                r[5].ud[0] = sx(call.sp() + 0x5d0);
                                                r[4].ud[0] = sx(call.sp() + 0x660);
                                                r[3].ud[0] = 5;
                                            L1db5cbc:
                                                lq(call.ram, r[5].uw[0], &r[2]);
                                                r[5].ud[0] = sx(r[5].uw[0] + 0x10);
                                                r[3].ud[0] = sx(r[3].uw[0] - 0x1);
                                                sq(call.ram, r[4].uw[0], &r[2]);
                                                r[4].ud[0] = sx(r[4].uw[0] + 0x10);
                                                if (sd(r[3].ud[0]) > 0)
                                                {
                                                    if (call.checkpoint(32, 0x1db5cbc))
                                                        return;
                                                    goto L1db5cbc;
                                                }
                                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, call.sp() + 0x6a2)));
                                                r[1].ud[0] = 0x1dc0000;
                                                btActStatus(call.ram).floorAttrB = static_cast<uint16_t>(r[2].uw[0]);
                                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, call.sp() + 0x6a0)));
                                                r[1].ud[0] = 0x1dc0000;
                                                btActStatus(call.ram).floorAttrA = static_cast<uint16_t>(r[2].uw[0]);
                                            }
                                            r[2].ud[0] = sx(word(call, call.sp() + 0x5c0));
                                            if (r[2].ud[0] != 0)
                                            {
                                                f[1] = word(call, r[23].uw[0]);
                                                f[0] = word(call, call.sp() + 0x624);
                                                f[0] = bozo::fsub(call.ctx, f[1], f[0]);
                                                r[1].ud[0] = 0x1dc0000;
                                                btActStatus(call.ram).groundGap = f[0];
                                            }
                                            r[2].ud[0] = 0x1ea0000;
                                            r[4].ud[0] = 0x1ea1d20;
                                            r[5].ud[0] = sx(call.sp() + 0xb0);
                                            if (call.callGuest(8, 0x1390e0, 0x1db5d24)) // CCharacter::SetPosition
                                                return;
                                        L1db5d24:
                                            f[1] = word(call, r[23].uw[0]);
                                            r[2].ud[0] = 0xffffffffc1f00000ull;
                                            f[0] = r[2].uw[0];
                                            {
                                                const bool c = bozo::ps2f::le(f[1], f[0]);
                                                call.leaveCondition(c);
                                                if (!c)
                                                    goto L1db5d48;
                                            }
                                            r[17].ud[0] = 1;
                                        }
                                    }
                                L1db5d48:
                                    r[2].ud[0] = 0x1cc0000;
                                    r[4].ud[0] = 0x1cbc540;
                                    r[5].ud[0] = sx(world().dunActionButton);
                                    if (call.callGuest(8, 0x12b870, 0x1db5d5c)) // CGamePad::Down
                                        return;
                                L1db5d5c:
                                    if (r[2].ud[0] != 0)
                                    {
                                        r[1].ud[0] = 0x1dc0000;
                                        r[2].ud[0] = sx(btActStatus(call.ram).frozen);
                                        if (r[2].ud[0] == 0)
                                        {
                                            r[1].ud[0] = 0x1dc0000;
                                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(btActStatus(call.ram).inHealZone));
                                            if (r[2].ud[0] != 0)
                                            {
                                                r[4].ud[0] = 0x47;
                                                r[5].ud[0] = 0x5a;
                                                r[6].ud[0] = 8;
                                                r[7] = {};
                                                r[8] = {};
                                                r[9] = {};
                                                if (call.callGuest(8, 0x160650, 0x1db5da4)) // SetSystemMes
                                                    return;
                                            L1db5da4:
                                                r[2].ud[0] = 0x5a;
                                                r[1].ud[0] = 0x1ea0000;
                                                dngMessMan(call.ram).holdFrames = r[2].uw[0];
                                                r[18] = {};
                                            }
                                        }
                                    }
                                    r[2].ud[0] = 0x1cc0000;
                                    r[4].ud[0] = 0x1cbc540;
                                    r[5].ud[0] = sx(world().dunActionButton);
                                    if (call.callGuest(8, 0x12b870, 0x1db5dc8)) // CGamePad::Down
                                        return;
                                L1db5dc8:
                                    if (r[2].ud[0] != 0)
                                    {
                                        r[1].ud[0] = 0x1dc0000;
                                        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(btActStatus(call.ram).floorAttrA));
                                        r[2].ud[0] = 0xa;
                                        if (r[3].ud[0] == r[2].ud[0])
                                        {
                                            r[1].ud[0] = 0x1dc0000;
                                            r[2].ud[0] = sx(btActStatus(call.ram).frozen);
                                            if (r[2].ud[0] == 0)
                                            {
                                                r[2].ud[0] = sx(world().dunStatus);
                                                r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[2].uw[0])));
                                                r[2].ud[0] = 5;
                                                if (r[3].ud[0] == r[2].ud[0])
                                                {
                                                    r[4].ud[0] = 0x50;
                                                    r[5].ud[0] = 0x5a;
                                                    r[6].ud[0] = 8;
                                                    r[7] = {};
                                                    r[8] = {};
                                                    r[9] = {};
                                                    if (call.callGuest(8, 0x160650, 0x1db5e28)) // SetSystemMes
                                                        return;
                                                L1db5e28:
                                                    r[2].ud[0] = 0x5a;
                                                    r[1].ud[0] = 0x1ea0000;
                                                    dngMessMan(call.ram).holdFrames = r[2].uw[0];
                                                    r[18] = {};
                                                }
                                            }
                                        }
                                    }
                                    r[2].ud[0] = sx(world().dunStatus);
                                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[2].uw[0])));
                                    r[2].ud[0] = 1;
                                    if (r[3].ud[0] != r[2].ud[0])
                                    {
                                        r[3].ud[0] = r[3].ud[0] << 56;
                                        r[3].ud[0] = static_cast<uint64_t>(sd(r[3].ud[0]) >> 56);
                                        r[2].ud[0] = 3;
                                        if (r[3].ud[0] != r[2].ud[0])
                                        {
                                            r[2].ud[0] = 5;
                                            if (r[3].ud[0] != r[2].ud[0])
                                                goto L1db6084;
                                        }
                                    }
                                    if (r[18].ud[0] != 0)
                                    {
                                        r[1].ud[0] = 0x1dc0000;
                                        r[2].ud[0] = sx(btActStatus(call.ram).frozen);
                                        if (r[2].ud[0] == 0)
                                        {
                                            f[13] = world().dunEyeYaw;
                                            f[0] = gpWord(call, -0x7f50);
                                            f[1] = bozo::fsub(call.ctx, f[13], f[0]);
                                            f[0] = gpWord(call, -0x7aa4);
                                            {
                                                const bool c = bozo::ps2f::le(f[1], f[0]);
                                                call.leaveCondition(c);
                                                if (!c)
                                                    goto L1db5ea4;
                                            }
                                        L1db5ea4:
                                            f[14] = 0;
                                            r[2].ud[0] = 0x1ea0000;
                                            r[4].ud[0] = 0x1ea2ed0;
                                            f[12] = world().dunEyePitch;
                                            if (call.callGuest(8, 0x139150, 0x1db5ebc)) // CCharacter::SetRotation
                                                return;
                                        L1db5ebc:
                                            r[4].ud[0] = 1;
                                            world().dunWeaponFlag = r[4].uw[0];
                                            r[2].ud[0] = sx(world().dunStatus);
                                            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[2].uw[0])));
                                            r[2].ud[0] = 5;
                                            if (r[3].ud[0] != r[2].ud[0])
                                            {
                                                r[2].ud[0] = 3;
                                                if (r[3].ud[0] != r[2].ud[0])
                                                {
                                                    if (r[3].ud[0] != r[4].ud[0])
                                                    {
                                                        goto L1db5fb8;
                                                    }
                                                    r[2].ud[0] = 0x1cc0000;
                                                    r[4].ud[0] = 0x1cbc540;
                                                    r[5].ud[0] = sx(world().dunActionButton);
                                                    if (call.callGuest(8, 0x12b870, 0x1db5f08)) // CGamePad::Down
                                                        return;
                                                L1db5f08:
                                                    if (r[2].ud[0] == 0)
                                                        goto L1db5fb8;
                                                    if (call.callGuest(8, 0x1dbc8a0, 0x1db5f18)) // BattleActionOn_Jinn
                                                        return;
                                                L1db5f18:
                                                    goto L1db5fb8;
                                                }
                                                r[2].ud[0] = 0x1cc0000;
                                                r[4].ud[0] = 0x1cbc540;
                                                r[5].ud[0] = sx(world().dunActionButton);
                                                if (call.callGuest(8, 0x12b870, 0x1db5f34)) // CGamePad::Down
                                                    return;
                                            L1db5f34:
                                                if (r[2].ud[0] == 0)
                                                    goto L1db5fb8;
                                                if (call.callGuest(8, 0x1dbcf00, 0x1db5f44)) // BattleActionOn_Ruby
                                                    return;
                                            L1db5f44:
                                            }
                                            else
                                            {
                                                r[2].ud[0] = 0x1cc0000;
                                                r[4].ud[0] = 0x1cbc540;
                                                r[5].ud[0] = sx(world().dunActionButton);
                                                if (call.callGuest(8, 0x12b870, 0x1db5f60)) // CGamePad::Down
                                                    return;
                                            L1db5f60:
                                                if (r[2].ud[0] != 0)
                                                {
                                                    r[1].ud[0] = 0x1dc0000;
                                                    r[2].ud[0] = sx(btActStatus(call.ram).weaponEffectKind);
                                                    if (r[2].ud[0] == 0)
                                                    {
                                                        if (call.callGuest(8, 0x1dbdb40, 0x1db5f80)) // BattleActionOn_Ozumond
                                                            return;
                                                    }
                                                L1db5f80:
                                                    r[1].ud[0] = 0x1dc0000;
                                                    r[3].ud[0] = sx(btActStatus(call.ram).weaponEffectKind);
                                                    r[2].ud[0] = 1;
                                                    if (r[3].ud[0] == r[2].ud[0])
                                                    {
                                                        if (call.callGuest(8, 0x1dbdbd0, 0x1db5f9c)) // BattleActionOn_Ozumond_H
                                                            return;
                                                    }
                                                L1db5f9c:
                                                    r[1].ud[0] = 0x1dc0000;
                                                    r[3].ud[0] = sx(btActStatus(call.ram).weaponEffectKind);
                                                    r[2].ud[0] = 2;
                                                    if (r[3].ud[0] == r[2].ud[0])
                                                    {
                                                        if (call.callGuest(8, 0x1dbdc70, 0x1db5fb8)) // BattleActionOn_Ozumond_F
                                                            return;
                                                    }
                                                }
                                            }
                                        L1db5fb8:
                                            r[1].ud[0] = 0x1dc0000;
                                            r[2].ud[0] = sx(btActStatus(call.ram).attackRunning);
                                            r[5].ud[0] = 1;
                                            if (r[2].ud[0] == r[5].ud[0])
                                            {
                                                r[2].ud[0] = sx(world().dunStatus);
                                                r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[2].uw[0])));
                                                r[2].ud[0] = 5;
                                                if (r[3].ud[0] != r[2].ud[0])
                                                {
                                                    r[2].ud[0] = 3;
                                                    if (r[3].ud[0] != r[2].ud[0])
                                                    {
                                                        if (r[3].ud[0] != r[5].ud[0])
                                                        {
                                                            goto L1db6084;
                                                        }
                                                        r[2].ud[0] = 0x1ea0000;
                                                        r[4].ud[0] = 0x1ea2ed0;
                                                        if (call.callGuest(8, 0x1dbc930, 0x1db600c)) // BattleActionPlay_Jinn
                                                            return;
                                                    L1db600c:
                                                        goto L1db6084;
                                                    }
                                                    r[2].ud[0] = 0x1ea0000;
                                                    r[4].ud[0] = 0x1ea2ed0;
                                                    if (call.callGuest(8, 0x1dbd350, 0x1db6024)) // BattleActionPlay_Ruby
                                                        return;
                                                L1db6024:
                                                    goto L1db6084;
                                                }
                                                r[1].ud[0] = 0x1dc0000;
                                                r[2].ud[0] = sx(btActStatus(call.ram).weaponEffectKind);
                                                if (r[2].ud[0] == 0)
                                                {
                                                    r[4] = r[5];
                                                    if (call.callGuest(8, 0x1dbdcf0, 0x1db6048)) // BattleActionPlay_Ozumond
                                                        return;
                                                }
                                            L1db6048:
                                                r[1].ud[0] = 0x1dc0000;
                                                r[2].ud[0] = sx(btActStatus(call.ram).weaponEffectKind);
                                                r[4].ud[0] = 1;
                                                if (r[2].ud[0] == r[4].ud[0])
                                                {
                                                    if (call.callGuest(8, 0x1dbe0c0, 0x1db6064)) // BattleActionPlay_Ozumond_H
                                                        return;
                                                }
                                            L1db6064:
                                                r[1].ud[0] = 0x1dc0000;
                                                r[3].ud[0] = sx(btActStatus(call.ram).weaponEffectKind);
                                                r[2].ud[0] = 2;
                                                if (r[3].ud[0] == r[2].ud[0])
                                                {
                                                    r[4].ud[0] = 1;
                                                    if (call.callGuest(8, 0x1dbe3a0, 0x1db6084)) // BattleActionPlay_Ozumond_F
                                                        return;
                                                }
                                            }
                                        }
                                    }
                                L1db6084:
                                    r[4].ud[0] = sx(world().dunNumber);
                                    r[5] = {};
                                    if (call.callGuest(8, 0x1afe90, 0x1db6094)) // SetBattleStyle
                                        return;
                                L1db6094:
                                    r[2].ud[0] = 0x1cc0000;
                                    r[4].ud[0] = 0x1cbc540;
                                    r[5].ud[0] = 0x10;
                                    if (call.callGuest(8, 0x12b870, 0x1db60a8)) // CGamePad::Down
                                        return;
                                L1db60a8:
                                    if (r[2].ud[0] != 0)
                                    {
                                        r[3].ud[0] = 1;
                                        r[1].ud[0] = 0x1dc0000;
                                        r[2].ud[0] = sx(btActStatus(call.ram).attackRunning);
                                        if (r[2].ud[0] != 0)
                                        {
                                            r[3] = {};
                                        }
                                        r[1].ud[0] = 0x1dc0000;
                                        r[2].ud[0] = sx(btActStatus(call.ram).frozen);
                                        if (r[2].ud[0] != 0)
                                        {
                                            r[3].ud[0] = 1;
                                        }
                                        r[4].ud[0] = sx(world().dunStatus);
                                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[4].uw[0])));
                                        r[2].ud[0] = sx(r[2].uw[0] << 1);
                                        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
                                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x12)));
                                        if (sd(r[2].ud[0]) <= 0)
                                        {
                                            r[3] = {};
                                        }
                                        if (r[3].ud[0] != 0)
                                        {
                                            r[2].ud[0] = 0x1e;
                                            w.dunMode = r[2].uw[0];
                                            r[2].ud[0] = 1;
                                            w.dunPaused = r[2].uw[0];
                                            r[4] = {};
                                            if (call.callGuest(8, 0x1dc12c0, 0x1db6120)) // SetMIniMapStatus
                                                return;
                                        L1db6120:
                                            r[5].ud[0] = sx(0xffffffff);
                                            w.dunLockOn = r[5].uw[0];
                                            w.dunFloorTitle = 0;
                                            r[4].ud[0] = 1;
                                            r[6] = {};
                                            if (call.callGuest(8, 0x15a6b0, 0x1db613c)) // SndSePlay
                                                return;
                                        L1db613c:
                                            goto L1db7268;
                                        }
                                    }
                                    r[4].ud[0] = sx(world().dunEventMan);
                                    r[5].ud[0] = sx(call.sp() + 0xb0);
                                    if (call.callGuest(8, 0x1cccd0, 0x1db6154)) // CDungeonEventMan::SearchDataSlotPos
                                        return;
                                L1db6154:
                                    r[18] = r[2];
                                    if (r[18].ud[0] != 0)
                                    {
                                        r[2].ud[0] = sx(word(call, r[18].uw[0]));
                                        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x2c));
                                        r[3].ud[0] = sx(0xffffffff);
                                        if (r[2].ud[0] != r[3].ud[0])
                                        {
                                            r[1].ud[0] = 0x1d50000;
                                            btEventInfo(call.ram).nextEvent = r[3].uw[0];
                                            r[2].ud[0] = sx(word(call, r[18].uw[0]));
                                            r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x20));
                                            if (r[2].ud[0] != r[3].ud[0])
                                            {
                                                r[1].ud[0] = 0x1d50000;
                                                btEventInfo(call.ram).nextEvent = r[2].uw[0];
                                                r[2].ud[0] = sx(word(call, r[18].uw[0]));
                                                r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x38));
                                                r[1].ud[0] = 0x1d50000;
                                                btEventInfo(call.ram).scriptReload = r[2].uw[0];
                                                r[2].ud[0] = 1;
                                                r[1].ud[0] = 0x1d50000;
                                                btEventInfo(call.ram).eventStarted = r[2].uw[0];
                                                r[1].ud[0] = 0x1d50000;
                                                btEventInfo(call.ram).actionMode = 0;
                                                r[4].ud[0] = sx(call.sp() + 0x6b0);
                                                r[5].ud[0] = sx(r[18].uw[0] + 0x10);
                                                if (call.callGuest(8, 0x121830, 0x1db61c8)) // sceVu0CopyVector
                                                    return;
                                            L1db61c8:
                                                r[4].ud[0] = sx(call.sp() + 0x6c0);
                                                r[5].ud[0] = sx(r[18].uw[0] + 0x20);
                                                if (call.callGuest(8, 0x121830, 0x1db61d8)) // sceVu0CopyVector
                                                    return;
                                            L1db61d8:
                                                r[2].ud[0] = 0x1d50000;
                                                r[4].ud[0] = 0x1d56740;
                                                r[5].ud[0] = sx(call.sp() + 0x6b0);
                                                if (call.callGuest(8, 0x121830, 0x1db61ec)) // sceVu0CopyVector
                                                    return;
                                            L1db61ec:
                                                r[2].ud[0] = 0x1d50000;
                                                r[4].ud[0] = 0x1d56750;
                                                r[5].ud[0] = sx(call.sp() + 0x6c0);
                                                if (call.callGuest(8, 0x121830, 0x1db6200)) // sceVu0CopyVector
                                                    return;
                                            }
                                        L1db6200:
                                            r[1].ud[0] = 0x1d50000;
                                            r[3].ud[0] = sx(btEventInfo(call.ram).nextEvent);
                                            r[2].ud[0] = sx(0xffffffff);
                                            if (r[3].ud[0] != r[2].ud[0])
                                            {
                                                r[17].ud[0] = 1;
                                                r[1].ud[0] = 0x1d50000;
                                                btEventInfo(call.ram).actionMode = r[17].uw[0];
                                                r[1].ud[0] = 0x1d50000;
                                                btEventInfo(call.ram).charaHelp = 0;
                                                r[16].ud[0] = 0x190;
                                            }
                                        }
                                    }
                                    r[2].ud[0] = sx(world().nowMonstorUnit);
                                    r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, pendingEvent, call.ram, r[2].uw[0]));
                                    r[2].ud[0] = sx(0xffffffff);
                                    if (r[3].ud[0] != r[2].ud[0])
                                    {
                                        r[1].ud[0] = 0x1d50000;
                                        btEventInfo(call.ram).nextEvent = r[3].uw[0];
                                        r[2].ud[0] = 1;
                                        r[1].ud[0] = 0x1d50000;
                                        btEventInfo(call.ram).scriptReload = r[2].uw[0];
                                        if (call.callGuest(8, 0x1dc1300, 0x1db625c)) // ResetStatusInfo
                                            return;
                                    L1db625c:
                                        r[2].ud[0] = 1;
                                        w.dunPaused = r[2].uw[0];
                                        if (call.callGuest(8, 0x1896d0, 0x1db626c)) // EdFadeInit
                                            return;
                                    L1db626c:
                                        f[13] = 0;
                                        f[12] = f[13];
                                        f[14] = f[13];
                                        r[4].ud[0] = 0x78;
                                        if (call.callGuest(8, 0x189790, 0x1db6288)) // EdFadeOut
                                            return;
                                    L1db6288:
                                        r[1].ud[0] = 0x1d50000;
                                        btEventInfo(call.ram).fadeBetween = 0;
                                        r[16].ud[0] = 0x226;
                                        r[17].ud[0] = 1;
                                    }
                                    r[4].ud[0] = sx(world().dunStatus);
                                    if (call.callGuest(8, 0x1be890, 0x1db62a4)) // CUserStatus::CheckLife
                                        return;
                                L1db62a4:
                                    if (r[2].ud[0] != 0)
                                    {
                                        r[4].ud[0] = sx(world().nowMonstorUnit);
                                        if (call.callGuest(8, 0x1d7f30, 0x1db62b8)) // CMonstorUnit::CheckEventFlag2
                                            return;
                                    L1db62b8:
                                        r[3].ud[0] = sx(0xffffffff);
                                        if (r[2].ud[0] != r[3].ud[0])
                                        {
                                            r[1].ud[0] = 0x1d50000;
                                            btEventInfo(call.ram).nextEvent = r[2].uw[0];
                                            r[1].ud[0] = 0x1d50000;
                                            btEventInfo(call.ram).scriptReload = 0;
                                            r[1].ud[0] = 0x1dc0000;
                                            btActStatus(call.ram).attackProtect = 0;
                                            r[16].ud[0] = 0x190;
                                            r[17].ud[0] = 1;
                                        }
                                    }
                                    r[4].ud[0] = sx(world().dunStatus);
                                    if (call.callGuest(8, 0x1be890, 0x1db62f0)) // CUserStatus::CheckLife
                                        return;
                                L1db62f0:
                                    if (r[2].ud[0] != 0)
                                    {
                                        r[4].ud[0] = sx(world().nowMonstorUnit);
                                        if (call.callGuest(8, 0x1d7a40, 0x1db6304)) // CMonstorUnit::GetMonstorNum
                                            return;
                                    L1db6304:
                                        if (sd(r[2].ud[0]) <= 0)
                                        {
                                            r[1].ud[0] = 0x1d50000;
                                            r[2].ud[0] = sx(btEventInfo(call.ram).clearEvent);
                                            r[3].ud[0] = sx(0xffffffff);
                                            if (r[2].ud[0] != r[3].ud[0])
                                            {
                                                r[1].ud[0] = 0x1d50000;
                                                btEventInfo(call.ram).nextEvent = r[2].uw[0];
                                                r[1].ud[0] = 0x1d50000;
                                                r[2].ud[0] = sx(btEventInfo(call.ram).clearReload);
                                                r[1].ud[0] = 0x1d50000;
                                                btEventInfo(call.ram).scriptReload = r[2].uw[0];
                                                r[1].ud[0] = 0x1d50000;
                                                btEventInfo(call.ram).clearEvent = r[3].uw[0];
                                                r[1].ud[0] = 0x1d50000;
                                                btEventInfo(call.ram).clearReload = 0;
                                                r[1].ud[0] = 0x1dc0000;
                                                btActStatus(call.ram).attackProtect = 0;
                                                r[2].ud[0] = 0x1dc0000;
                                                r[4].ud[0] = 0x1dc2f10;
                                                if (call.callGuest(8, 0x104698, 0x1db6360)) // printf
                                                    return;
                                            L1db6360:
                                                r[16].ud[0] = 0x190;
                                                r[17].ud[0] = 1;
                                            }
                                        }
                                    }
                                    r[4].ud[0] = sx(world().dunStatus);
                                    if (call.callGuest(8, 0x1be890, 0x1db6374)) // CUserStatus::CheckLife
                                        return;
                                L1db6374:
                                    if (r[2].ud[0] != 0)
                                    {
                                        r[2].ud[0] = 0x1eb0000;
                                        r[4].ud[0] = 0x1ea8300;
                                        if (call.callGuest(8, 0x1d79e0, 0x1db638c)) // CStealItem::checkEvent
                                            return;
                                    L1db638c:
                                        r[3].ud[0] = sx(0xffffffff);
                                        if (r[2].ud[0] != r[3].ud[0])
                                        {
                                            r[4].ud[0] = sx(world().dunNumber);
                                            r[5] = r[2];
                                            if (call.callGuest(8, 0x1d3a70, 0x1db63a8)) // BtGetAttach_Init
                                                return;
                                        L1db63a8:
                                            r[2].ud[0] = 0x78;
                                            r[1].ud[0] = 0x1ea0000;
                                            dngMessMan(call.ram).holdFrames = r[2].uw[0];
                                            r[4].ud[0] = 0xdf;
                                            r[5].ud[0] = sx(0xffffffff);
                                            r[6] = {};
                                            if (call.callGuest(8, 0x15a6b0, 0x1db63c8)) // SndSePlay
                                                return;
                                        }
                                    }
                                L1db63c8:
                                    r[4].ud[0] = sx(world().dunStatus);
                                    if (call.callGuest(8, 0x1be890, 0x1db63d4)) // CUserStatus::CheckLife
                                        return;
                                L1db63d4:
                                    if (sd(r[2].ud[0]) <= 0)
                                    {
                                        r[1].ud[0] = 0x1dc0000;
                                        r[2].ud[0] = sx(btActStatus(call.ram).attackGuard);
                                        if (r[2].ud[0] == 0)
                                        {
                                            r[3].ud[0] = sx(world().dunStatus);
                                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[3].uw[0])));
                                            r[2].ud[0] = sx(r[2].uw[0] << 1);
                                            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                            half(call, r[2].uw[0] + 0x12) = static_cast<uint16_t>(0);
                                            r[2].ud[0] = 0x168;
                                            w.dunTimer = r[2].uw[0];
                                            r[2].ud[0] = 0x3c;
                                            w.dunTimer2 = r[2].uw[0];
                                            if (call.callGuest(8, 0x1dbfce0, 0x1db6418)) // LockOffTargte
                                                return;
                                        L1db6418:
                                            r[16].ud[0] = 0xc8;
                                            r[17].ud[0] = 1;
                                        }
                                    }
                                    if (call.callGuest(8, 0x1dbafd0, 0x1db6428)) // BtCheckDamageProc
                                        return;
                                L1db6428:
                                    r[18] = r[2];
                                    if (r[18].ud[0] != 0)
                                    {
                                        r[17].ud[0] = 1;
                                    }
                                    r[2].ud[0] = 0x1cc0000;
                                    r[4].ud[0] = 0x1cbc540;
                                    r[5].ud[0] = 2;
                                    if (call.callGuest(8, 0x12b870, 0x1db644c)) // CGamePad::Down
                                        return;
                                L1db644c:
                                    if (r[2].ud[0] == 0)
                                    {
                                        r[2].ud[0] = 0x1cc0000;
                                        r[4].ud[0] = 0x1cbc540;
                                        r[5].ud[0] = 4;
                                        if (call.callGuest(8, 0x12b870, 0x1db6468)) // CGamePad::Down
                                            return;
                                    L1db6468:
                                        if (r[2].ud[0] == 0)
                                        {
                                            r[2].ud[0] = 0x1cc0000;
                                            r[4].ud[0] = 0x1cbc540;
                                            r[5].ud[0] = sx(w.dunMenuButton);
                                            if (call.callGuest(8, 0x12b870, 0x1db6484)) // CGamePad::Down
                                                return;
                                        L1db6484:
                                            if (r[2].ud[0] == 0)
                                            {
                                                if (r[17].ud[0] == 0)
                                                    goto L1db7268;
                                            }
                                        }
                                    }
                                    world().dunWeaponFlag = 0;
                                    r[4].ud[0] = sx(world().dunCamera);
                                    if (call.callGuest(8, 0x124b00, 0x1db64a4)) // CCameraFollow::FollowOn
                                        return;
                                L1db64a4:
                                    r[4].ud[0] = sx(world().dunCamera);
                                    f[12] = w.dunCamDistance;
                                    if (call.callGuest(8, 0x124bb0, 0x1db64b4)) // CCameraFollow::SetHeight
                                        return;
                                L1db64b4:
                                    r[2].ud[0] = 0x3f800000;
                                    f[12] = r[2].uw[0];
                                    r[4].ud[0] = sx(world().dunCamera);
                                    if (call.callGuest(8, 0x124650, 0x1db64c8)) // CCamera::SetSpeed
                                        return;
                                L1db64c8:
                                    r[4].ud[0] = sx(world().dunCamera);
                                    r[5].ud[0] = 1;
                                    r[25].ud[0] = sx(DC_FIELD(CCamera, vtable, call.ram, r[4].uw[0]));
                                    r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x8));
                                    if (call.callGuest(8, r[25].uw[0], 0x1db64e0))
                                        return;
                                L1db64e0:
                                    r[2].ud[0] = 0x41000000;
                                    f[12] = r[2].uw[0];
                                    r[4].ud[0] = sx(world().dunCamera);
                                    if (call.callGuest(8, 0x124650, 0x1db64f4)) // CCamera::SetSpeed
                                        return;
                                L1db64f4:
                                    r[2].ud[0] = 0x1ea0000;
                                    r[4].ud[0] = 0x1ea1d20;
                                    r[5].ud[0] = sx(call.sp() + 0x6d0);
                                    if (call.callGuest(8, 0x156ef0, 0x1db6508)) // CObject::GetRotation
                                        return;
                                L1db6508:
                                    f[0] = world().dunEyeYaw;
                                    word(call, call.sp() + 0x6d4) = f[0];
                                    r[2].ud[0] = 0x1ea0000;
                                    r[4].ud[0] = 0x1ea1d20;
                                    r[5].ud[0] = sx(call.sp() + 0x6d0);
                                    if (call.callGuest(8, 0x1391e0, 0x1db6524)) // CCharacter::SetRotation
                                        return;
                                L1db6524:
                                    r[3].ud[0] = 1;
                                    r[1].ud[0] = 0x1dc0000;
                                    btActStatus(call.ram).charaOn = r[3].uw[0];
                                    w.dunEyeCameraOn = 0;
                                    r[2].ud[0] = sx(gpWord(call, -0x6340));
                                    w.dunFloorKeep = r[2].uw[0];
                                    r[2].ud[0] = sx(world().dunStatus);
                                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[2].uw[0])));
                                    if (r[2].ud[0] == r[3].ud[0])
                                    {
                                        r[4].ud[0] = sx(world().dunPlayerChara);
                                        r[5] = {};
                                        if (call.callGuest(8, 0x1db9590, 0x1db655c)) // EquipReAttach
                                            return;
                                    }
                                L1db655c:
                                    r[5].ud[0] = sx(world().dunRubyShot);
                                    r[2].ud[0] = sx(0xffffffff);
                                    if (r[5].ud[0] != r[2].ud[0])
                                    {
                                        r[2].ud[0] = sx(world().dunStatus);
                                        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[2].uw[0])));
                                        r[2].ud[0] = 3;
                                        if (r[3].ud[0] == r[2].ud[0])
                                        {
                                            r[4].ud[0] = sx(world().dunShotEffect);
                                            if (call.callGuest(8, 0x1acc10, 0x1db658c)) // CSHOT_EFFECT::OffEffect
                                                return;
                                        L1db658c:
                                            r[2].ud[0] = sx(0xffffffff);
                                            world().dunRubyShot = r[2].uw[0];
                                        }
                                    }
                                    if (r[18].ud[0] == 0)
                                    {
                                        r[1].ud[0] = 0x1dc0000;
                                        btActStatus(call.ram).effectState = 0;
                                        r[1].ud[0] = 0x1dc0000;
                                        btActStatus(call.ram).motion = 0;
                                        r[1].ud[0] = 0x1dc0000;
                                        btActStatus(call.ram).attackRunning = 0;
                                    }
                                    w.dunMode = r[16].uw[0];
                                    goto L1db7268;
                                L1db65c0:
                                    r[2].ud[0] = sx(w.dunFloorTitleStep);
                                    w.dunPrevStep = r[2].uw[0];
                                    r[2].ud[0] = sx(0xffffffa0);
                                    w.dunFloorTitleStep = r[2].uw[0];
                                    r[2].ud[0] = sx(0xffffffff);
                                    w.dunLockOn = r[2].uw[0];
                                    w.dunLockTarget2 = r[2].uw[0];
                                    w.dunLockTarget = r[2].uw[0];
                                    w.dunMoveFlag = 0;
                                    r[2].ud[0] = 1;
                                    w.dunMoveReset = r[2].uw[0];
                                    f[12] = 0;
                                    r[4].ud[0] = sx(world().dunCamera);
                                    if (call.callGuest(8, 0x124650, 0x1db65fc)) // CCamera::SetSpeed
                                        return;
                                L1db65fc:
                                    r[1].ud[0] = 0x1ea0000;
                                    dngMessMan(call.ram).pending = 0;
                                    r[2].ud[0] = sx(0xffffffff);
                                    r[1].ud[0] = 0x1ea0000;
                                    dngMessMan(call.ram).messageId = r[2].uw[0];
                                    r[1].ud[0] = 0x1ea0000;
                                    dngMessMan(call.ram).framesLeft = 0;
                                    r[1].ud[0] = 0x1ea0000;
                                    dngMessMan(call.ram).altWindow = 0;
                                    r[1].ud[0] = 0x1ea0000;
                                    dngMessMan(call.ram).word20 = 0;
                                    r[1].ud[0] = 0x1ea0000;
                                    dngMessMan(call.ram).holdFrames = 0;
                                    if (call.callGuest(8, 0x1600d0, 0x1db6638)) // ClearSystemMes
                                        return;
                                L1db6638:
                                    r[2].ud[0] = 1;
                                    w.dunPaused = r[2].uw[0];
                                    r[2].ud[0] = sx(w.dunMode);
                                    r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                                    w.dunMode = r[2].uw[0];
                                    goto L1db7268;
                                L1db6654:
                                    r[3].ud[0] = sx(w.dunMoveFlag);
                                    r[1].ud[0] = sd(r[3].ud[0]) < 3 ? 1 : 0;
                                    if (r[1].ud[0] != 0)
                                    {
                                        r[2].ud[0] = sx(r[3].uw[0] + 0x1);
                                        w.dunMoveFlag = r[2].uw[0];
                                        goto L1db7268;
                                    }
                                    r[3].ud[0] = 1;
                                    w.dunMenuOpen = r[3].uw[0];
                                    r[2].ud[0] = sx(r[2].uw[0] + 0x2);
                                    w.dunMode = r[2].uw[0];
                                    goto L1db7268;
                                L1db668c:
                                    r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                                    w.dunMode = r[2].uw[0];
                                    goto L1db7268;
                                L1db669c:
                                    w.dunMenuOpen = 0;
                                    r[2].ud[0] = 0x1dc0000;
                                    r[2].ud[0] = 0x1dc2790;
                                    r[4].ud[0] = sx(call.sp() + 0x6e0);
                                    lq(call.ram, r[2].uw[0], &r[3]);
                                    f[2] = dunBattleMenuParams(call.ram).menuTexBlock;
                                    sq(call.ram, r[4].uw[0], &r[3]);
                                    word(call, r[4].uw[0] + 0x10) = f[2];
                                    r[5] = {};
                                    if (call.callGuest(8, 0x1f5cf0, 0x1db66c8)) // BattleMenuInit
                                        return;
                                L1db66c8:
                                    r[2].ud[0] = 2;
                                    w.dunMenuMode = r[2].uw[0];
                                    r[2].ud[0] = sx(w.dunSelectChara);
                                    w.dunShownChara = r[2].uw[0];
                                    r[2].ud[0] = 0x41000000;
                                    f[12] = r[2].uw[0];
                                    r[4].ud[0] = sx(world().dunCamera);
                                    if (call.callGuest(8, 0x124650, 0x1db66ec)) // CCamera::SetSpeed
                                        return;
                                L1db66ec:
                                    w.dunPaused = 0;
                                    r[2].ud[0] = 0x20;
                                    w.dunFloorTitleStep = r[2].uw[0];
                                    r[2].ud[0] = sx(0xffffffff);
                                    r[1].ud[0] = 0x1eb0000;
                                    dngMes1(call.ram).mesId = r[2].uw[0];
                                    r[1].ud[0] = 0x1ec0000;
                                    dngMes2(call.ram).mesId = r[2].uw[0];
                                    r[1].ud[0] = 0x1ec0000;
                                    dngMesStb(call.ram).mesId = r[2].uw[0];
                                    r[3].ud[0] = 1;
                                    w.mesWinRemake = r[3].uw[0];
                                    w.mesWinRemake2 = r[3].uw[0];
                                    r[1].ud[0] = 0x1ea0000;
                                    dngMessMan(call.ram).pending = r[3].uw[0];
                                    r[1].ud[0] = 0x1ea0000;
                                    dngMessMan(call.ram).messageId = r[2].uw[0];
                                    r[1].ud[0] = 0x1ea0000;
                                    dngMessMan(call.ram).framesLeft = 0;
                                    r[1].ud[0] = 0x1ea0000;
                                    dngMessMan(call.ram).altWindow = 0;
                                    r[1].ud[0] = 0x1ea0000;
                                    dngMessMan(call.ram).word20 = 0;
                                    r[2].ud[0] = 0xa;
                                    r[1].ud[0] = 0x1ea0000;
                                    dngMessMan(call.ram).holdFrames = r[2].uw[0];
                                    w.dunMoveReset = 0;
                                    r[1].ud[0] = 0x1e60000;
                                    enemyLifeGage(call.ram).barEnabled = r[3].uw[0];
                                    if (call.callGuest(8, 0x1dbe970, 0x1db6768)) // autoCamTrial
                                        return;
                                L1db6768:
                                    r[2].ud[0] = sx(w.dunMode);
                                    r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                                    w.dunMode = r[2].uw[0];
                                    goto L1db7268;
                                L1db677c:
                                    r[2].ud[0] = sx(world().mapEscape);
                                    if (r[2].ud[0] != 0)
                                    {
                                        r[2].ud[0] = 0xaa;
                                        w.dunMode = r[2].uw[0];
                                        if (call.callGuest(8, 0x1dbe970, 0x1db6798)) // autoCamTrial
                                            return;
                                    L1db6798:
                                        goto L1db7268;
                                    }
                                    r[4].ud[0] = sx(world().dunStatus);
                                    r[3].ud[0] = sx(DC_FIELD(CDngStatusData, minimapMode, call.ram, r[4].uw[0]));
                                    r[2].ud[0] = 3;
                                    if (r[3].ud[0] != r[2].ud[0])
                                    {
                                        r[2].ud[0] = 1;
                                        w.dunMiniMapStatus = r[2].uw[0];
                                        w.dunMiniMapSaved = r[2].uw[0];
                                    }
                                    else
                                    {
                                        w.dunMiniMapStatus = 0;
                                        w.dunMiniMapSaved = 0;
                                    }
                                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[4].uw[0] + 0x4)));
                                    w.dunSelectChara = r[2].uw[0];
                                    r[3].ud[0] = sx(w.dunShownChara);
                                    r[2].ud[0] = sx(w.dunSelectChara);
                                    if (r[3].ud[0] != r[2].ud[0])
                                    {
                                        r[2].ud[0] = 0x122;
                                        w.dunMode = r[2].uw[0];
                                        if (call.callGuest(8, 0x1dbe970, 0x1db67f8)) // autoCamTrial
                                            return;
                                    L1db67f8:
                                        r[2].ud[0] = sx(w.dunEyeCameraOn);
                                        if (r[2].ud[0] == 0)
                                            goto L1db7268;
                                        world().dunWeaponFlag = 0;
                                        r[4].ud[0] = sx(world().dunCamera);
                                        if (call.callGuest(8, 0x124b00, 0x1db6814)) // CCameraFollow::FollowOn
                                            return;
                                    L1db6814:
                                        r[4].ud[0] = sx(world().dunCamera);
                                        f[12] = w.dunCamDistance;
                                        if (call.callGuest(8, 0x124bb0, 0x1db6824)) // CCameraFollow::SetHeight
                                            return;
                                    L1db6824:
                                        r[2].ud[0] = 0x3f800000;
                                        f[12] = r[2].uw[0];
                                        r[4].ud[0] = sx(world().dunCamera);
                                        if (call.callGuest(8, 0x124650, 0x1db6838)) // CCamera::SetSpeed
                                            return;
                                    L1db6838:
                                        r[4].ud[0] = sx(world().dunCamera);
                                        r[5].ud[0] = 1;
                                        r[25].ud[0] = sx(DC_FIELD(CCamera, vtable, call.ram, r[4].uw[0]));
                                        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x8));
                                        if (call.callGuest(8, r[25].uw[0], 0x1db6850))
                                            return;
                                    L1db6850:
                                        r[2].ud[0] = 0x41000000;
                                        f[12] = r[2].uw[0];
                                        r[4].ud[0] = sx(world().dunCamera);
                                        if (call.callGuest(8, 0x124650, 0x1db6864)) // CCamera::SetSpeed
                                            return;
                                    L1db6864:
                                        r[2].ud[0] = 0x1ea0000;
                                        r[4].ud[0] = 0x1ea1d20;
                                        r[5].ud[0] = sx(call.sp() + 0x700);
                                        if (call.callGuest(8, 0x156ef0, 0x1db6878)) // CObject::GetRotation
                                            return;
                                    L1db6878:
                                        f[0] = world().dunEyeYaw;
                                        word(call, call.sp() + 0x704) = f[0];
                                        r[2].ud[0] = 0x1ea0000;
                                        r[4].ud[0] = 0x1ea1d20;
                                        r[5].ud[0] = sx(call.sp() + 0x700);
                                        if (call.callGuest(8, 0x1391e0, 0x1db6894)) // CCharacter::SetRotation
                                            return;
                                    L1db6894:
                                        r[3].ud[0] = 1;
                                        r[1].ud[0] = 0x1dc0000;
                                        btActStatus(call.ram).charaOn = r[3].uw[0];
                                        w.dunEyeCameraOn = 0;
                                        r[2].ud[0] = sx(gpWord(call, -0x6340));
                                        w.dunFloorKeep = r[2].uw[0];
                                        r[2].ud[0] = sx(world().dunStatus);
                                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[2].uw[0])));
                                        if (r[2].ud[0] != r[3].ud[0])
                                            goto L1db7268;
                                        r[4].ud[0] = sx(world().dunPlayerChara);
                                        r[5] = {};
                                        if (call.callGuest(8, 0x1db9590, 0x1db68cc)) // EquipReAttach
                                            return;
                                    L1db68cc:
                                        goto L1db7268;
                                    }
                                    r[3].ud[0] = sx(world().dunPlayerChara);
                                    r[2].ud[0] = 0x1e60000;
                                    r[4].ud[0] = 0x1e58f40;
                                    r[5].ud[0] = sx(DC_FIELD(CCharacter, rootFrame, call.ram, r[3].uw[0]));
                                    r[2].ud[0] = 0x1dc0000;
                                    r[6].ud[0] = 0x1dc2f98;
                                    r[2].ud[0] = 0x1dc0000;
                                    r[7].ud[0] = 0x1dc2fa0;
                                    if (call.callGuest(8, 0x1d65c0, 0x1db68fc)) // CWeaponEffect::InitSet
                                        return;
                                L1db68fc:
                                    r[4].ud[0] = sx(world().nowWeaponHave);
                                    if (call.callGuest(8, 0x225aa0, 0x1db6908)) // SetWeaponAttachStatus
                                        return;
                                L1db6908:
                                    if (call.callGuest(8, 0x1db9e00, 0x1db6910)) // SetWeaponColor
                                        return;
                                L1db6910:
                                    if (call.callGuest(8, 0x1dbe970, 0x1db6918)) // autoCamTrial
                                        return;
                                L1db6918:
                                    r[2].ud[0] = sx(w.dunEyeCameraOn);
                                    if (r[2].ud[0] != 0)
                                    {
                                        r[2].ud[0] = 0xa;
                                        w.dunMode = r[2].uw[0];
                                        goto L1db7268;
                                    }
                                    w.dunMode = 0;
                                    goto L1db7268;
                                L1db6940:
                                    r[1].ud[0] = 0x1dc0000;
                                    btActStatus(call.ram).attackRunning = 0;
                                    r[1].ud[0] = 0x1dc0000;
                                    btActStatus(call.ram).motion = 0;
                                    w.dunMode = 0;
                                    r[1].ud[0] = 0x1eb0000;
                                    newChangeFx(call.ram).motionNo = 0;
                                    r[2].ud[0] = 6;
                                    r[1].ud[0] = 0x1eb0000;
                                    newChangeFx(call.ram).motionFlags = r[2].uw[0];
                                    r[2].ud[0] = 0xffffffffbf800000ull;
                                    r[1].ud[0] = 0x1eb0000;
                                    newChangeFx(call.ram).motionOverride = r[2].uw[0];
                                    r[2].ud[0] = 0x3f800000;
                                    r[1].ud[0] = 0x1eb0000;
                                    newChangeFx(call.ram).motionFrame = r[2].uw[0];
                                    r[2].ud[0] = 1;
                                    w.dunSeStopped = r[2].uw[0];
                                    if (call.callGuest(8, 0x15b060, 0x1db6990)) // SndSeSeqAllStop
                                        return;
                                L1db6990:
                                    r[2].ud[0] = 0x1dc0000;
                                    r[4].ud[0] = 0x1dc2fa8;
                                    if (call.callGuest(8, 0x104698, 0x1db69a0)) // printf
                                        return;
                                L1db69a0:
                                    r[1].ud[0] = 0x1dc0000;
                                    r[2].ud[0] = sx(btActStatus(call.ram).charaChanged);
                                    if (r[2].ud[0] != 0)
                                    {
                                        r[2].ud[0] = 0xa0;
                                        r[1].ud[0] = 0x1dc0000;
                                        btActStatus(call.ram).attackGuard = r[2].uw[0];
                                        r[2].ud[0] = 0x43200000;
                                        f[12] = r[2].uw[0];
                                        r[2].ud[0] = 0x3f800000;
                                        f[13] = r[2].uw[0];
                                        r[2].ud[0] = 0x437f0000;
                                        f[14] = r[2].uw[0];
                                        f[15] = 0;
                                        f[16] = f[15];
                                        if (call.callGuest(8, 0x1dc1000, 0x1db69e8)) // setUnitAmbientAnime
                                            return;
                                    L1db69e8:
                                        r[4].ud[0] = 0xf;
                                        r[5].ud[0] = sx(0xffffffff);
                                        r[6] = {};
                                        if (call.callGuest(8, 0x15a6b0, 0x1db69fc)) // SndSePlay
                                            return;
                                    L1db69fc:
                                    }
                                    else
                                    {
                                        r[2].ud[0] = 0x42b40000;
                                        f[12] = r[2].uw[0];
                                        r[2].ud[0] = 0x3f800000;
                                        f[13] = r[2].uw[0];
                                        r[2].ud[0] = 0x437a0000;
                                        f[14] = r[2].uw[0];
                                        f[15] = f[14];
                                        f[16] = f[14];
                                        if (call.callGuest(8, 0x1dc1000, 0x1db6a30)) // setUnitAmbientAnime
                                            return;
                                    L1db6a30:
                                        r[4].ud[0] = 0xf;
                                        r[5].ud[0] = sx(0xffffffff);
                                        r[6] = {};
                                        if (call.callGuest(8, 0x15a6b0, 0x1db6a44)) // SndSePlay
                                            return;
                                    }
                                L1db6a44:
                                    r[1].ud[0] = 0x1dc0000;
                                    btActStatus(call.ram).charaChanged = 0;
                                    if (call.callGuest(8, 0x1dbe970, 0x1db6a54)) // autoCamTrial
                                        return;
                                L1db6a54:
                                    goto L1db7268;
                                L1db6a5c:
                                    if (call.callGuest(8, 0x1d32d0, 0x1db6a64)) // BtMiniChrSelect_Loop
                                        return;
                                L1db6a64:
                                    if (r[2].ud[0] != 0)
                                    {
                                        r[3].ud[0] = sx(w.dunCharaChanged);
                                        r[2].ud[0] = 2;
                                        if (r[3].ud[0] == r[2].ud[0])
                                        {
                                            if (call.callGuest(8, 0x1600d0, 0x1db6a84)) // ClearSystemMes
                                                return;
                                        L1db6a84:
                                            r[2].ud[0] = 1;
                                            w.dunPaused = r[2].uw[0];
                                            r[2].ud[0] = 0xaf;
                                            w.dunMode = r[2].uw[0];
                                            r[4].ud[0] = sx(world().dunStatus);
                                            if (call.callGuest(8, 0x1beef0, 0x1db6aa0)) // CDngStatusData::SetDead
                                                return;
                                        L1db6aa0:
                                            goto L1db7268;
                                        }
                                        r[3].ud[0] = sx(w.dunShownChara);
                                        r[2].ud[0] = sx(w.dunSelectChara);
                                        if (r[3].ud[0] == r[2].ud[0])
                                        {
                                            r[2].ud[0] = sx(0xffffffff);
                                            r[1].ud[0] = 0x1eb0000;
                                            dngMes1(call.ram).mesId = r[2].uw[0];
                                            r[1].ud[0] = 0x1ec0000;
                                            dngMes2(call.ram).mesId = r[2].uw[0];
                                            r[1].ud[0] = 0x1ec0000;
                                            dngMesStb(call.ram).mesId = r[2].uw[0];
                                            r[2].ud[0] = 1;
                                            w.mesWinRemake = r[2].uw[0];
                                            w.mesWinRemake2 = r[2].uw[0];
                                            r[1].ud[0] = 0x1ea0000;
                                            dngMessMan(call.ram).pending = r[2].uw[0];
                                            w.dunMoveReset = 0;
                                            r[1].ud[0] = 0x1e60000;
                                            enemyLifeGage(call.ram).barEnabled = r[2].uw[0];
                                            w.dunMode = 0;
                                            goto L1db6b44;
                                        }
                                        r[2].ud[0] = sx(0xffffffff);
                                        r[1].ud[0] = 0x1eb0000;
                                        dngMes1(call.ram).mesId = r[2].uw[0];
                                        r[1].ud[0] = 0x1ec0000;
                                        dngMes2(call.ram).mesId = r[2].uw[0];
                                        r[1].ud[0] = 0x1ec0000;
                                        dngMesStb(call.ram).mesId = r[2].uw[0];
                                        r[2].ud[0] = 1;
                                        w.mesWinRemake = r[2].uw[0];
                                        w.mesWinRemake2 = r[2].uw[0];
                                        r[1].ud[0] = 0x1ea0000;
                                        dngMessMan(call.ram).pending = r[2].uw[0];
                                        w.dunMoveReset = 0;
                                        r[1].ud[0] = 0x1e60000;
                                        enemyLifeGage(call.ram).barEnabled = r[2].uw[0];
                                        r[2].ud[0] = 0x122;
                                        w.dunMode = r[2].uw[0];
                                    }
                                L1db6b44:
                                    if (call.callGuest(8, 0x1dbe970, 0x1db6b4c)) // autoCamTrial
                                        return;
                                L1db6b4c:
                                    goto L1db7268;
                                L1db6b54:
                                    if (call.callGuest(8, 0x1d13f0, 0x1db6b5c)) // BtGetTreasureboxBig_Init
                                        return;
                                L1db6b5c:
                                    r[2].ud[0] = sx(w.dunMode);
                                    r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                                    w.dunMode = r[2].uw[0];
                                    goto L1db7268;
                                L1db6b70:
                                    if (call.callGuest(8, 0x1d1810, 0x1db6b78)) // BtGetTreasureboxBig_Loop
                                        return;
                                L1db6b78:
                                    if (r[2].ud[0] != 0)
                                    {
                                        w.dunMode = 0;
                                        goto L1db7268;
                                    L1db6b8c:
                                        r[4].ud[0] = sx(world().dunNumber);
                                        if (call.callGuest(8, 0x1d1fc0, 0x1db6b98)) // BtGetTreasureboxSmall_Init
                                            return;
                                    L1db6b98:
                                        r[2].ud[0] = sx(w.dunMode);
                                        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                                        w.dunMode = r[2].uw[0];
                                        goto L1db7268;
                                    L1db6bac:
                                        if (call.callGuest(8, 0x1d2460, 0x1db6bb4)) // BtGetTreasureboxSmall_Loop
                                            return;
                                    L1db6bb4:
                                        if (r[2].ud[0] != 0)
                                        {
                                            w.dunMode = 0;
                                            goto L1db7268;
                                        L1db6bc8:
                                            if (call.callGuest(8, 0x1d2af0, 0x1db6bd0)) // BtAtraGetShort_Init
                                                return;
                                        L1db6bd0:
                                            w.dunLockOn2 = 0;
                                            r[2].ud[0] = sx(w.dunMode);
                                            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                                            w.dunMode = r[2].uw[0];
                                            goto L1db7268;
                                        L1db6be8:
                                            r[2].ud[0] = sx(world().dunStatus);
                                            r[5].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, floor, call.ram, r[2].uw[0])));
                                            r[4].ud[0] = sx(world().dunNumber);
                                            if (call.callGuest(8, 0x1d2c70, 0x1db6bfc)) // BtAtraGetShort_Loop
                                                return;
                                        L1db6bfc:
                                            r[3].ud[0] = 1;
                                            if (r[2].ud[0] == r[3].ud[0])
                                            {
                                                w.dunMode = 0;
                                                goto L1db7268;
                                            L1db6c14:
                                                r[2].ud[0] = 1;
                                                world().dunHudFlag3 = r[2].uw[0];
                                                world().dunHudFlag4 = r[2].uw[0];
                                                r[3].ud[0] = sx(world().dunStatus);
                                                r[1].ud[0] = 0x10000;
                                                r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                                                word(call, r[1].uw[0] - 0x74f4) = r[2].uw[0];
                                                r[1].ud[0] = 0x1ea0000;
                                                dngMessMan(call.ram).pending = 0;
                                                r[2].ud[0] = sx(world().dunStatus);
                                                r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[2].uw[0])));
                                                r[5].ud[0] = sx(0xffffffff);
                                                if (call.callGuest(8, 0x160590, 0x1db6c4c)) // NotGetAtraMes
                                                    return;
                                            L1db6c4c:
                                                r[2].ud[0] = sx(w.dunMode);
                                                r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                                                w.dunMode = r[2].uw[0];
                                                goto L1db7268;
                                            L1db6c60:
                                                r[3].ud[0] = sx(world().dunActionButton);
                                                r[2].ud[0] = sx(w.dunMenuButton);
                                                r[5].ud[0] = r[3].ud[0] | r[2].ud[0];
                                                r[2].ud[0] = 0x1cc0000;
                                                r[4].ud[0] = 0x1cbc540;
                                                if (call.callGuest(8, 0x12b870, 0x1db6c7c)) // CGamePad::Down
                                                    return;
                                            L1db6c7c:
                                                if (r[2].ud[0] != 0)
                                                {
                                                    world().dunHudFlag3 = 0;
                                                    world().dunHudFlag4 = 0;
                                                    r[2].ud[0] = sx(world().dunStatus);
                                                    r[1].ud[0] = 0x10000;
                                                    r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                                                    word(call, r[1].uw[0] - 0x74f4) = 0;
                                                    r[2].ud[0] = 1;
                                                    r[1].ud[0] = 0x1ea0000;
                                                    dngMessMan(call.ram).pending = r[2].uw[0];
                                                    if (call.callGuest(8, 0x1600d0, 0x1db6cb0)) // ClearSystemMes
                                                        return;
                                                L1db6cb0:
                                                    w.dunMode = 0;
                                                    goto L1db7268;
                                                L1db6cbc:
                                                    r[3].ud[0] = sx(world().dunStatus);
                                                    r[2].ud[0] = 1;
                                                    r[1].ud[0] = 0x10000;
                                                    r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                                                    word(call, r[1].uw[0] - 0x74f4) = r[2].uw[0];
                                                    r[1].ud[0] = 0x1dc0000;
                                                    btActStatus(call.ram).word6C = r[2].uw[0];
                                                    r[1].ud[0] = 0x1ea0000;
                                                    dngMessMan(call.ram).pending = 0;
                                                    r[5].ud[0] = sx(world().dunRubyShot);
                                                    r[2].ud[0] = sx(0xffffffff);
                                                    if (r[5].ud[0] != r[2].ud[0])
                                                    {
                                                        r[2].ud[0] = sx(world().dunStatus);
                                                        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[2].uw[0])));
                                                        r[2].ud[0] = 3;
                                                        if (r[3].ud[0] == r[2].ud[0])
                                                        {
                                                            r[4].ud[0] = sx(world().dunShotEffect);
                                                            if (call.callGuest(8, 0x1acc10, 0x1db6d10)) // CSHOT_EFFECT::OffEffect
                                                                return;
                                                        L1db6d10:
                                                            r[2].ud[0] = sx(0xffffffff);
                                                            world().dunRubyShot = r[2].uw[0];
                                                        }
                                                    }
                                                    r[4].ud[0] = sx(world().dunStatus);
                                                    r[5].ud[0] = 0xb0;
                                                    if (call.callGuest(8, 0x1be460, 0x1db6d28)) // CDngStatusData::CheckActItemSlot
                                                        return;
                                                L1db6d28:
                                                    r[16] = r[2];
                                                    r[5].ud[0] = sx(0xffffffff);
                                                    if (r[16].ud[0] != r[5].ud[0])
                                                    {
                                                        r[2].ud[0] = 0x42800000;
                                                        f[12] = r[2].uw[0];
                                                        r[2].ud[0] = 0x3f800000;
                                                        f[13] = r[2].uw[0];
                                                        f[14] = 0;
                                                        r[2].ud[0] = 0x42f40000;
                                                        f[15] = r[2].uw[0];
                                                        r[2].ud[0] = 0x43500000;
                                                        f[16] = r[2].uw[0];
                                                        if (call.callGuest(8, 0x1dc1000, 0x1db6d64)) // setUnitAmbientAnime
                                                            return;
                                                    L1db6d64:
                                                        r[3].ud[0] = sx(world().dunStatus);
                                                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[3].uw[0])));
                                                        r[2].ud[0] = sx(r[2].uw[0] << 1);
                                                        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] + 0x6)));
                                                        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 1));
                                                        half(call, r[3].uw[0] + 0x12) = static_cast<uint16_t>(r[2].uw[0]);
                                                        r[3].ud[0] = sx(world().dunStatus);
                                                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[3].uw[0])));
                                                        r[2].ud[0] = sx(r[2].uw[0] << 2);
                                                        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                                        word(call, r[2].uw[0] + 0x42c8) = 0;
                                                        r[3].ud[0] = sx(world().dunStatus);
                                                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[3].uw[0])));
                                                        r[2].ud[0] = sx(r[2].uw[0] << 1);
                                                        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                                        half(call, r[2].uw[0] + 0x42e0) = static_cast<uint16_t>(0);
                                                        r[4].ud[0] = 0x3e;
                                                        r[5].ud[0] = sx(0xffffffff);
                                                        r[6].ud[0] = 8;
                                                        r[7] = {};
                                                        r[8] = {};
                                                        r[9] = {};
                                                        if (call.callGuest(8, 0x160650, 0x1db6dc8)) // SetSystemMes
                                                            return;
                                                    L1db6dc8:
                                                        r[1].ud[0] = 0x1eb0000;
                                                        bombInfo(call.ram).aiming = 0;
                                                        r[3].ud[0] = sx(0xffffffff);
                                                        r[1].ud[0] = 0x1eb0000;
                                                        bombInfo(call.ram).throwStep = r[3].uw[0];
                                                        r[2].ud[0] = 1;
                                                        r[1].ud[0] = 0x1dc0000;
                                                        btActStatus(call.ram).padOn = static_cast<uint16_t>(r[2].uw[0]);
                                                        r[1].ud[0] = 0x1dc0000;
                                                        btActStatus(call.ram).attackRunning = 0;
                                                        r[1].ud[0] = 0x1dc0000;
                                                        btActStatus(call.ram).attackProtect = 0;
                                                        r[1].ud[0] = 0x1ec0000;
                                                        r[2].ud[0] = sx(activeItem(call.ram).modelHandle);
                                                        if (r[2].ud[0] != r[3].ud[0])
                                                        {
                                                            r[1].ud[0] = 0x1ec0000;
                                                            r[4].ud[0] = sx(activeItem(call.ram).modelMan);
                                                            if (call.callGuest(8, 0x1d4940, 0x1db6e18)) // CMainItemModel::AllReleasItem
                                                                return;
                                                        L1db6e18:
                                                            r[2].ud[0] = sx(0xffffffff);
                                                            r[1].ud[0] = 0x1ec0000;
                                                            activeItem(call.ram).modelHandle = r[2].uw[0];
                                                        }
                                                        r[1].ud[0] = 0x1dc0000;
                                                        btActStatus(call.ram).motion = 0;
                                                        r[1].ud[0] = 0x1dc0000;
                                                        btActStatus(call.ram).word6C = 0;
                                                        r[1].ud[0] = 0x1ea0000;
                                                        dngMessMan(call.ram).pending = 0;
                                                        r[2].ud[0] = 1;
                                                        world().dunHudFlag3 = r[2].uw[0];
                                                        world().dunHudFlag4 = r[2].uw[0];
                                                        r[2].ud[0] = 0x1dc0000;
                                                        r[4].ud[0] = 0x1dc2fb8;
                                                        r[5] = r[16];
                                                        if (call.callGuest(8, 0x104698, 0x1db6e5c)) // printf
                                                            return;
                                                    L1db6e5c:
                                                        r[2].ud[0] = 0x212;
                                                        w.dunMode = r[2].uw[0];
                                                        r[4].ud[0] = sx(r[16].uw[0] + 0x1);
                                                        if (call.callGuest(8, 0x1dbf9d0, 0x1db6e70)) // DelActiveItem
                                                            return;
                                                    L1db6e70:
                                                        if (call.callGuest(8, 0x1dbe970, 0x1db6e78)) // autoCamTrial
                                                            return;
                                                    L1db6e78:
                                                        goto L1db7268;
                                                    }
                                                    r[2].ud[0] = 0x17;
                                                    r[1].ud[0] = 0x1dc0000;
                                                    btActStatus(call.ram).motion = r[2].uw[0];
                                                    r[1].ud[0] = 0x1ea0000;
                                                    r[2].ud[0] = sx(charaMain(call.ram).keyData);
                                                    f[0] = word(call, r[2].uw[0] + 0x170);
                                                    f[1] = bozo::ps2f::fromInt(f[0]);
                                                    f[0] = word(call, r[2].uw[0] + 0x174);
                                                    f[20] = bozo::ps2f::fromInt(f[0]);
                                                    r[1].ud[0] = 0x1ea0000;
                                                    f[2] = charaMain(call.ram).motionFrame;
                                                    r[2].ud[0] = 0x40000000;
                                                    f[0] = r[2].uw[0];
                                                    f[0] = bozo::fadd(call.ctx, f[0], f[1]);
                                                    {
                                                        const bool c = bozo::ps2f::lt(f[2], f[0]);
                                                        call.leaveCondition(c);
                                                        if (c)
                                                            goto L1db6ef4;
                                                    }
                                                    f[0] = gpWord(call, -0x7a8c);
                                                    f[0] = bozo::fadd(call.ctx, f[0], f[1]);
                                                    {
                                                        const bool c = bozo::ps2f::lt(f[2], f[0]);
                                                        call.leaveCondition(c);
                                                        if (!c)
                                                            goto L1db6ef4;
                                                    }
                                                    r[4].ud[0] = 0x1b1;
                                                    r[6] = {};
                                                    if (call.callGuest(8, 0x15a6b0, 0x1db6ef4)) // SndSePlay
                                                        return;
                                                L1db6ef4:
                                                    r[1].ud[0] = 0x1ea0000;
                                                    f[1] = charaMain(call.ram).motionFrame;
                                                    r[2].ud[0] = 0x40000000;
                                                    f[0] = r[2].uw[0];
                                                    f[0] = bozo::fsub(call.ctx, f[20], f[0]);
                                                    {
                                                        const bool c = bozo::ps2f::lt(f[1], f[0]);
                                                        call.leaveCondition(c);
                                                        if (c)
                                                            goto L1db6ff4;
                                                    }
                                                    {
                                                        const bool c = bozo::ps2f::le(f[1], f[20]);
                                                        call.leaveCondition(c);
                                                        if (!c)
                                                            goto L1db6ff4;
                                                    }
                                                    r[1].ud[0] = 0x1dc0000;
                                                    r[2].ud[0] = sx(btActStatus(call.ram).motion);
                                                    r[1].ud[0] = 0x1ea0000;
                                                    charaMain(call.ram).motionNo = r[2].uw[0];
                                                    r[4].ud[0] = 1;
                                                    r[1].ud[0] = 0x1ea0000;
                                                    charaMain(call.ram).motionFlags = r[4].uw[0];
                                                    r[2].ud[0] = 0xffffffffbf800000ull;
                                                    r[1].ud[0] = 0x1ea0000;
                                                    charaMain(call.ram).motionOverride = r[2].uw[0];
                                                    r[1].ud[0] = 0x1eb0000;
                                                    bombInfo(call.ram).aiming = 0;
                                                    r[3].ud[0] = sx(0xffffffff);
                                                    r[1].ud[0] = 0x1eb0000;
                                                    bombInfo(call.ram).throwStep = r[3].uw[0];
                                                    r[1].ud[0] = 0x1dc0000;
                                                    btActStatus(call.ram).padOn = static_cast<uint16_t>(r[4].uw[0]);
                                                    r[1].ud[0] = 0x1dc0000;
                                                    btActStatus(call.ram).attackRunning = 0;
                                                    r[1].ud[0] = 0x1dc0000;
                                                    btActStatus(call.ram).attackProtect = 0;
                                                    r[1].ud[0] = 0x1ec0000;
                                                    r[2].ud[0] = sx(activeItem(call.ram).modelHandle);
                                                    if (r[2].ud[0] != r[3].ud[0])
                                                    {
                                                        r[1].ud[0] = 0x1ec0000;
                                                        r[4].ud[0] = sx(activeItem(call.ram).modelMan);
                                                        if (call.callGuest(8, 0x1d4940, 0x1db6fa0)) // CMainItemModel::AllReleasItem
                                                            return;
                                                    L1db6fa0:
                                                        r[2].ud[0] = sx(0xffffffff);
                                                        r[1].ud[0] = 0x1ec0000;
                                                        activeItem(call.ram).modelHandle = r[2].uw[0];
                                                    }
                                                    r[4].ud[0] = sx(world().dunStatus);
                                                    if (call.callGuest(8, 0x1bdcf0, 0x1db6fb8)) // CDngStatusData::GetLiveUnit
                                                        return;
                                                L1db6fb8:
                                                    if (r[2].ud[0] != 0)
                                                    {
                                                        r[2].ud[0] = sx(world().dunStatus);
                                                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, partySize, call.ram, r[2].uw[0])));
                                                        r[1].ud[0] = sd(r[2].ud[0]) < 2 ? 1 : 0;
                                                        if (r[1].ud[0] == 0)
                                                        {
                                                            r[2].ud[0] = sx(w.dunMode);
                                                            r[2].ud[0] = sx(r[2].uw[0] + 0x2);
                                                            w.dunMode = r[2].uw[0];
                                                            goto L1db6ff4;
                                                        }
                                                    }
                                                    r[2].ud[0] = sx(w.dunMode);
                                                    r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                                                    w.dunMode = r[2].uw[0];
                                                L1db6ff4:
                                                    if (call.callGuest(8, 0x1dbe970, 0x1db6ffc)) // autoCamTrial
                                                        return;
                                                L1db6ffc:
                                                    goto L1db7268;
                                                L1db7004:
                                                    r[2].ud[0] = sx(w.dunTimer);
                                                    r[2].ud[0] = sx(r[2].uw[0] - 0x1);
                                                    w.dunTimer = r[2].uw[0];
                                                    r[2].ud[0] = sx(w.dunTimer2);
                                                    if (sd(r[2].ud[0]) > 0)
                                                    {
                                                        r[2].ud[0] = sx(r[2].uw[0] - 0x1);
                                                        w.dunTimer2 = r[2].uw[0];
                                                        r[2].ud[0] = sx(w.dunTimer2);
                                                        if (r[2].ud[0] == 0)
                                                        {
                                                            r[4].ud[0] = sx(world().dunStatus);
                                                            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, partySize, call.ram, r[4].uw[0])));
                                                            r[2].ud[0] = 1;
                                                            if (r[3].ud[0] == r[2].ud[0])
                                                            {
                                                                r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[4].uw[0])));
                                                                r[5].ud[0] = 0x168;
                                                                if (call.callGuest(8, 0x1604e0, 0x1db7054)) // DeadMes
                                                                    return;
                                                            L1db7054:
                                                                goto L1db7068;
                                                            }
                                                            r[4].ud[0] = 0x168;
                                                            if (call.callGuest(8, 0x160550, 0x1db7068)) // AllDeadMes
                                                                return;
                                                        }
                                                    }
                                                L1db7068:
                                                    r[2].ud[0] = 0x1cc0000;
                                                    r[4].ud[0] = 0x1cbc540;
                                                    r[5].ud[0] = 0x60;
                                                    if (call.callGuest(8, 0x12b870, 0x1db707c)) // CGamePad::Down
                                                        return;
                                                L1db707c:
                                                    if (r[2].ud[0] == 0)
                                                    {
                                                        r[2].ud[0] = sx(w.dunTimer);
                                                        if (sd(r[2].ud[0]) > 0)
                                                            goto L1db70b4;
                                                    }
                                                    if (call.callGuest(8, 0x1600d0, 0x1db7098)) // ClearSystemMes
                                                        return;
                                                L1db7098:
                                                    r[1].ud[0] = 0x1dc0000;
                                                    btActStatus(call.ram).word6C = 0;
                                                    r[2].ud[0] = 0xaf;
                                                    w.dunMode = r[2].uw[0];
                                                    r[4].ud[0] = sx(world().dunStatus);
                                                    if (call.callGuest(8, 0x1beef0, 0x1db70b4)) // CDngStatusData::SetDead
                                                        return;
                                                L1db70b4:
                                                    if (call.callGuest(8, 0x1dbe970, 0x1db70bc)) // autoCamTrial
                                                        return;
                                                L1db70bc:
                                                    goto L1db7268;
                                                L1db70c4:
                                                    r[2].ud[0] = 0x17;
                                                    r[1].ud[0] = 0x1dc0000;
                                                    btActStatus(call.ram).motion = r[2].uw[0];
                                                    r[2].ud[0] = sx(w.dunTimer2);
                                                    if (sd(r[2].ud[0]) > 0)
                                                    {
                                                        r[2].ud[0] = sx(r[2].uw[0] - 0x1);
                                                        w.dunTimer2 = r[2].uw[0];
                                                        r[2].ud[0] = sx(w.dunTimer2);
                                                        if (r[2].ud[0] == 0)
                                                        {
                                                            r[2].ud[0] = sx(world().dunStatus);
                                                            r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[2].uw[0])));
                                                            r[5].ud[0] = 0x168;
                                                            if (call.callGuest(8, 0x1604e0, 0x1db7104)) // DeadMes
                                                                return;
                                                        }
                                                    }
                                                L1db7104:
                                                    r[2].ud[0] = 0x1cc0000;
                                                    r[4].ud[0] = 0x1cbc540;
                                                    r[5].ud[0] = 0x60;
                                                    if (call.callGuest(8, 0x12b870, 0x1db7118)) // CGamePad::Down
                                                        return;
                                                L1db7118:
                                                    if (r[2].ud[0] == 0)
                                                    {
                                                        r[2].ud[0] = sx(w.dunTimer);
                                                        if (sd(r[2].ud[0]) > 0)
                                                            goto L1db7178;
                                                    }
                                                    if (call.callGuest(8, 0x1600d0, 0x1db7134)) // ClearSystemMes
                                                        return;
                                                L1db7134:
                                                    r[4].ud[0] = 1;
                                                    if (call.callGuest(8, 0x1d3290, 0x1db7140)) // BtMiniChrSelect_Init
                                                        return;
                                                L1db7140:
                                                    r[2].ud[0] = sx(world().dunStatus);
                                                    r[1].ud[0] = 0x10000;
                                                    r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                                                    word(call, r[1].uw[0] - 0x74f4) = 0;
                                                    r[2].ud[0] = sx(world().dunStatus);
                                                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[2].uw[0])));
                                                    w.dunShownChara = r[2].uw[0];
                                                    r[1].ud[0] = 0x1dc0000;
                                                    btActStatus(call.ram).word6C = 0;
                                                    r[2].ud[0] = 1;
                                                    r[1].ud[0] = 0x1dc0000;
                                                    btActStatus(call.ram).charaChanged = r[2].uw[0];
                                                    r[2].ud[0] = 0x127;
                                                    w.dunMode = r[2].uw[0];
                                                L1db7178:
                                                    if (call.callGuest(8, 0x1dbe970, 0x1db7180)) // autoCamTrial
                                                        return;
                                                L1db7180:
                                                    goto L1db7268;
                                                L1db7188:
                                                    r[4].ud[0] = sx(world().dunStatus);
                                                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[4].uw[0])));
                                                    r[2].ud[0] = sx(r[2].uw[0] << 1);
                                                    r[3].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
                                                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] + 0x6)));
                                                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] + 0x12)));
                                                    r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 1));
                                                    r[2].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                                                    if (r[2].ud[0] == 0)
                                                    {
                                                        r[2].ud[0] = 1;
                                                        r[1].ud[0] = 0x10000;
                                                        r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
                                                        word(call, r[1].uw[0] - 0x74f4) = r[2].uw[0];
                                                        r[2].ud[0] = sx(w.dunMode);
                                                        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                                                        w.dunMode = r[2].uw[0];
                                                    }
                                                    if (call.callGuest(8, 0x1dbe970, 0x1db71d4)) // autoCamTrial
                                                        return;
                                                L1db71d4:
                                                    goto L1db7268;
                                                L1db71dc:
                                                    r[2].ud[0] = 0x1cc0000;
                                                    r[4].ud[0] = 0x1cbc540;
                                                    r[5].ud[0] = 0x60;
                                                    if (call.callGuest(8, 0x12b870, 0x1db71f0)) // CGamePad::Down
                                                        return;
                                                L1db71f0:
                                                    if (r[2].ud[0] != 0)
                                                    {
                                                        if (call.callGuest(8, 0x1600d0, 0x1db7200)) // ClearSystemMes
                                                            return;
                                                    L1db7200:
                                                        r[2].ud[0] = sx(world().dunStatus);
                                                        r[1].ud[0] = 0x10000;
                                                        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                                                        word(call, r[1].uw[0] - 0x74f4) = 0;
                                                        r[2].ud[0] = 1;
                                                        r[1].ud[0] = 0x1ea0000;
                                                        dngMessMan(call.ram).pending = r[2].uw[0];
                                                        world().dunHudFlag3 = 0;
                                                        world().dunHudFlag4 = 0;
                                                        w.dunMode = 0;
                                                        r[2].ud[0] = 0xa0;
                                                        r[1].ud[0] = 0x1dc0000;
                                                        btActStatus(call.ram).attackGuard = r[2].uw[0];
                                                        r[2].ud[0] = 0x43200000;
                                                        f[12] = r[2].uw[0];
                                                        f[15] = 0;
                                                        f[16] = f[15];
                                                        r[2].ud[0] = 0x3f800000;
                                                        f[13] = r[2].uw[0];
                                                        r[2].ud[0] = 0x437f0000;
                                                        f[14] = r[2].uw[0];
                                                        if (call.callGuest(8, 0x1dc1000, 0x1db7260)) // setUnitAmbientAnime
                                                            return;
                                                    }
                                                L1db7260:
                                                    if (call.callGuest(8, 0x1dbe970, 0x1db7268)) // autoCamTrial
                                                        return;
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    L1db7268:
        r[2].ud[0] = sx(w.dunFloorTitle);
        if (r[2].ud[0] != 0)
        {
            r[4].ud[0] = sx(w.dunFloorTitleFrame);
            r[3].ud[0] = sx(0xffffffff);
            if (r[4].ud[0] != r[3].ud[0])
            {
                r[2].ud[0] = 3;
                if (r[4].ud[0] == r[2].ud[0])
                    goto L1db73bc;
                r[2].ud[0] = 2;
                if (r[4].ud[0] == r[2].ud[0])
                    goto L1db7360;
                r[2].ud[0] = 1;
                if (r[4].ud[0] != r[2].ud[0])
                {
                    if (r[4].ud[0] != 0)
                    {
                        goto L1db73c4;
                    }
                    r[1].ud[0] = 0x1eb0000;
                    r[2].ud[0] = sx(rogoAlphaA(call.ram).alpha);
                    r[1].ud[0] = sd(r[2].ud[0]) < 128 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        r[2].ud[0] = sx(r[2].uw[0] + 0x4);
                        r[1].ud[0] = 0x1eb0000;
                        rogoAlphaA(call.ram).alpha = r[2].uw[0];
                    }
                    else
                    {
                        r[2].ud[0] = 0x78;
                        r[1].ud[0] = 0x1eb0000;
                        rogoAlphaW(call.ram).wait = r[2].uw[0];
                        r[2].ud[0] = sx(r[4].uw[0] + 0x1);
                        w.dunFloorTitleFrame = r[2].uw[0];
                    }
                    r[2].ud[0] = sx(w.dunFloorTitleStep);
                    r[1].ud[0] = sd(r[2].ud[0]) < 32 ? 1 : 0;
                    if (r[1].ud[0] == 0)
                        goto L1db73c4;
                    r[2].ud[0] = sx(r[2].uw[0] + 0x2);
                    w.dunFloorTitleStep = r[2].uw[0];
                    goto L1db73c4;
                }
                r[1].ud[0] = 0x1eb0000;
                r[2].ud[0] = sx(rogoAlphaW(call.ram).wait);
                if (sd(r[2].ud[0]) > 0)
                {
                    r[2].ud[0] = sx(r[2].uw[0] - 0x1);
                    r[1].ud[0] = 0x1eb0000;
                    rogoAlphaW(call.ram).wait = r[2].uw[0];
                }
                else
                {
                    r[2].ud[0] = sx(r[4].uw[0] + 0x1);
                    w.dunFloorTitleFrame = r[2].uw[0];
                }
                r[2].ud[0] = sx(w.dunFloorTitleStep);
                r[1].ud[0] = sd(r[2].ud[0]) < 32 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[2].ud[0] = sx(r[2].uw[0] + 0x2);
                    w.dunFloorTitleStep = r[2].uw[0];
                    goto L1db73c4;
                L1db7360:
                    r[1].ud[0] = 0x1eb0000;
                    r[2].ud[0] = sx(rogoAlphaA(call.ram).alpha);
                    if (sd(r[2].ud[0]) > 0)
                    {
                        r[2].ud[0] = sx(r[2].uw[0] - 0x4);
                        r[1].ud[0] = 0x1eb0000;
                        rogoAlphaA(call.ram).alpha = r[2].uw[0];
                    }
                    else
                    {
                        r[2].ud[0] = sx(w.dunFloorTitleStep);
                        r[2].ud[0] = sd(r[2].ud[0]) < 32 ? 1 : 0;
                        if (r[2].ud[0] == 0)
                        {
                            r[2].ud[0] = sx(r[4].uw[0] + 0x1);
                            w.dunFloorTitleFrame = r[2].uw[0];
                        }
                    }
                    r[2].ud[0] = sx(w.dunFloorTitleStep);
                    r[1].ud[0] = sd(r[2].ud[0]) < 32 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        r[2].ud[0] = sx(r[2].uw[0] + 0x2);
                        w.dunFloorTitleStep = r[2].uw[0];
                        goto L1db73c4;
                    L1db73bc:
                        w.dunFloorTitle = 0;
                        w.dunFloorTitleFrame = r[3].uw[0];
                    }
                }
            }
        L1db73c4:
            r[2].ud[0] = sx(w.dunFloorTitleStep);
            r[2].ud[0] = sd(r[2].ud[0]) < 32 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = sx(world().dunStatus);
                r[3].ud[0] = sx(DC_FIELD(CDngStatusData, minimapMode, call.ram, r[2].uw[0]));
                r[2].ud[0] = 3;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    r[2].ud[0] = 1;
                    w.dunMiniMapStatus = r[2].uw[0];
                    w.dunMiniMapSaved = r[2].uw[0];
                }
            }
        }
        if (call.callGuest(8, 0x1db7450, 0x1db73fc)) // motionDrive
            return;
    L1db73fc:
        f[26] = word(call, call.sp() + 0x18);
        f[25] = word(call, call.sp() + 0x14);
        f[24] = word(call, call.sp() + 0x10);
        f[23] = word(call, call.sp() + 0xc);
        f[22] = word(call, call.sp() + 0x8);
        f[21] = word(call, call.sp() + 0x4);
        f[20] = word(call, call.sp());
        call.close(0x710, saves);
    }
    DC_OVERLAY_RESUMES(dun, 0x1db08a0, 0x1db0930, 0x1db0960, 0x1db0974, 0x1db0980, 0x1db09a4, 0x1db09bc, 0x1db09d0,
                            0x1db09e4, 0x1db0a10, 0x1db0a1c, 0x1db0a30, 0x1db0a44, 0x1db0a58, 0x1db0a64, 0x1db0a70,
                            0x1db0a80, 0x1db0a90, 0x1db0aa0, 0x1db0aac, 0x1db0abc, 0x1db0ac8, 0x1db0adc, 0x1db0ae8,
                            0x1db0af8, 0x1db0b08, 0x1db0b18, 0x1db0b24, 0x1db0b34, 0x1db0b40, 0x1db0b70, 0x1db0b98,
                            0x1db0bc8, 0x1db0de8, 0x1db0e14, 0x1db0e2c, 0x1db0e4c, 0x1db0e60, 0x1db0e7c, 0x1db0e88,
                            0x1db0e98, 0x1db0ea8, 0x1db0eb8, 0x1db0ec4, 0x1db0ed4, 0x1db0ee0, 0x1db0ef8, 0x1db0f04,
                            0x1db0f14, 0x1db0f24, 0x1db0f34, 0x1db0f40, 0x1db0f50, 0x1db0f5c, 0x1db0f74, 0x1db0fa4,
                            0x1db0fe8, 0x1db0ff4, 0x1db1004, 0x1db1014, 0x1db1024, 0x1db1030, 0x1db1040, 0x1db104c,
                            0x1db1060, 0x1db106c, 0x1db107c, 0x1db108c, 0x1db109c, 0x1db10a8, 0x1db10b8, 0x1db10c4,
                            0x1db10dc, 0x1db10f8, 0x1db1144, 0x1db1160, 0x1db117c, 0x1db1240, 0x1db125c, 0x1db1278,
                            0x1db1324, 0x1db1340, 0x1db13a4, 0x1db13b4, 0x1db13d0, 0x1db13f8, 0x1db14b0, 0x1db1528,
                            0x1db1544, 0x1db1578, 0x1db159c, 0x1db15d0, 0x1db15ec, 0x1db1634, 0x1db1650, 0x1db1698,
                            0x1db16c0, 0x1db16d0, 0x1db16dc, 0x1db16ec, 0x1db16f8, 0x1db1708, 0x1db173c, 0x1db1758,
                            0x1db176c, 0x1db17bc, 0x1db17d4, 0x1db17f4, 0x1db180c, 0x1db181c, 0x1db18ac, 0x1db18d4,
                            0x1db18f4, 0x1db192c, 0x1db1948, 0x1db1960, 0x1db199c, 0x1db1b58, 0x1db1b68, 0x1db1b84,
                            0x1db1b98, 0x1db1cec, 0x1db1dac, 0x1db1dbc, 0x1db1dd8, 0x1db1dfc, 0x1db1e20, 0x1db1e58,
                            0x1db1e7c, 0x1db1ed0, 0x1db1eec, 0x1db1f00, 0x1db1f20, 0x1db1f38, 0x1db1f4c, 0x1db1f60,
                            0x1db1f8c, 0x1db1fb8, 0x1db1fd8, 0x1db2014, 0x1db2044, 0x1db2028, 0x1db2034, 0x1db2054,
                            0x1db2074, 0x1db207c, 0x1db2088, 0x1db20a0, 0x1db20bc, 0x1db20dc, 0x1db20e4, 0x1db2114,
                            0x1db21ac, 0x1db21bc, 0x1db21d0, 0x1db21e4, 0x1db221c, 0x1db2274, 0x1db2290, 0x1db22c8,
                            0x1db2300, 0x1db2384, 0x1db239c, 0x1db23e4, 0x1db23f8, 0x1db2440, 0x1db245c, 0x1db24bc,
                            0x1db24d0, 0x1db24f0, 0x1db2584, 0x1db26a8, 0x1db26bc, 0x1db26d0, 0x1db2730, 0x1db2774,
                            0x1db27a0, 0x1db2804, 0x1db2820, 0x1db2914, 0x1db2924, 0x1db2934, 0x1db2944, 0x1db2954,
                            0x1db2964, 0x1db291c, 0x1db292c, 0x1db293c, 0x1db294c, 0x1db295c, 0x1db297c, 0x1db2998,
                            0x1db29b4, 0x1db29f8, 0x1db2a08, 0x1db2a24, 0x1db2a34, 0x1db2a50, 0x1db2a60, 0x1db2a00,
                            0x1db2a1c, 0x1db2a2c, 0x1db2a48, 0x1db2a58, 0x1db2a7c, 0x1db2a9c, 0x1db2abc, 0x1db2ad4,
                            0x1db2b58, 0x1db2bbc, 0x1db2bd4, 0x1db2c04, 0x1db2c64, 0x1db2c78, 0x1db2d0c, 0x1db2d24,
                            0x1db2d7c, 0x1db2d90, 0x1db2db8, 0x1db2e38, 0x1db2e68, 0x1db2e78, 0x1db2ed8, 0x1db2f1c,
                            0x1db2f30, 0x1db2fe4, 0x1db3068, 0x1db3080, 0x1db30f8, 0x1db3108, 0x1db311c, 0x1db3130,
                            0x1db3170, 0x1db3178, 0x1db3368, 0x1db3464, 0x1db34ec, 0x1db353c, 0x1db367c, 0x1db3734,
                            0x1db37e0, 0x1db37f8, 0x1db3868, 0x1db3878, 0x1db389c, 0x1db379c, 0x1db3920, 0x1db3944,
                            0x1db38e0, 0x1db3978, 0x1db3994, 0x1db39b4, 0x1db39f4, 0x1db3a14, 0x1db3a2c, 0x1db3a80,
                            0x1db3aa0, 0x1db3b14, 0x1db3d14, 0x1db3d4c, 0x1db3d70, 0x1db3b88, 0x1db3b7c, 0x1db3de8,
                            0x1db3e0c, 0x1db3da8, 0x1db3e40, 0x1db3e60, 0x1db3ea0, 0x1db3ec0, 0x1db3ed8, 0x1db3f2c,
                            0x1db3f4c, 0x1db400c, 0x1db4020, 0x1db4038, 0x1db40a0, 0x1db4110, 0x1db4138, 0x1db4140,
                            0x1db4170, 0x1db41d8, 0x1db41ec, 0x1db431c, 0x1db43d0, 0x1db43f8, 0x1db4400, 0x1db4410,
                            0x1db4424, 0x1db4434, 0x1db4440, 0x1db4468, 0x1db4480, 0x1db44a0, 0x1db44b8, 0x1db44cc,
                            0x1db44e4, 0x1db44f8, 0x1db4510, 0x1db4520, 0x1db452c, 0x1db453c, 0x1db4548, 0x1db4558,
                            0x1db456c, 0x1db45a0, 0x1db45b0, 0x1db45c0, 0x1db45d8, 0x1db45f8, 0x1db4620, 0x1db4628,
                            0x1db4658, 0x1db46c0, 0x1db46d0, 0x1db4770, 0x1db47b0, 0x1db47c0, 0x1db4834, 0x1db4848,
                            0x1db48a0, 0x1db48a8, 0x1db48c4, 0x1db48f0, 0x1db48dc, 0x1db4910, 0x1db4938, 0x1db49c8,
                            0x1db49d0, 0x1db49f0, 0x1db4a38, 0x1db4a4c, 0x1db4a60, 0x1db4a70, 0x1db4a80, 0x1db4aa4,
                            0x1db4a90, 0x1db4ac8, 0x1db4b2c, 0x1db4b3c, 0x1db4b6c, 0x1db4b7c, 0x1db4bf0, 0x1db4c1c,
                            0x1db7268, 0x1db4c4c, 0x1db4c6c, 0x1db4c84, 0x1db4ce4, 0x1db4e0c, 0x1db4cb0, 0x1db4c5c,
                            0x1db4ca0, 0x1db4cd4, 0x1db4cf4, 0x1db4d04, 0x1db4d18, 0x1db4d98, 0x1db4da8, 0x1db4db4,
                            0x1db4e04, 0x1db4e1c, 0x1db4e44, 0x1db4e94, 0x1db4ed0, 0x1db4ed8, 0x1db4f10, 0x1db4f2c,
                            0x1db4f48, 0x1db4f84, 0x1db4f8c, 0x1db4f98, 0x1db4fb8, 0x1db4fd0, 0x1db5014, 0x1db5034,
                            0x1db5054, 0x1db50a4, 0x1db50ac, 0x1db50b8, 0x1db50dc, 0x1db50f4, 0x1db513c, 0x1db5158,
                            0x1db51d0, 0x1db5200, 0x1db522c, 0x1db5258, 0x1db5280, 0x1db52b4, 0x1db5328, 0x1db52c0,
                            0x1db5360, 0x1db5390, 0x1db53c0, 0x1db53f0, 0x1db5404, 0x1db5418, 0x1db542c, 0x1db5440,
                            0x1db53fc, 0x1db5410, 0x1db5424, 0x1db5438, 0x1db544c, 0x1db5498, 0x1db54c4, 0x1db5500,
                            0x1db5508, 0x1db5514, 0x1db5524, 0x1db5544, 0x1db556c, 0x1db55a8, 0x1db55b0, 0x1db55bc,
                            0x1db55cc, 0x1db55f0, 0x1db5610, 0x1db563c, 0x1db5648, 0x1db5684, 0x1db569c, 0x1db56a4,
                            0x1db56c0, 0x1db56d0, 0x1db56fc, 0x1db5714, 0x1db5730, 0x1db5750, 0x1db5774, 0x1db578c,
                            0x1db5794, 0x1db57b0, 0x1db57c0, 0x1db5808, 0x1db5814, 0x1db5820, 0x1db582c, 0x1db5838,
                            0x1db5844, 0x1db5850, 0x1db5864, 0x1db5890, 0x1db58a0, 0x1db58c0, 0x1db58d0, 0x1db58e4,
                            0x1db58f4, 0x1db5910, 0x1db5924, 0x1db594c, 0x1db5960, 0x1db597c, 0x1db5998, 0x1db59ec,
                            0x1db5a14, 0x1db5ac0, 0x1db5ad8, 0x1db5b48, 0x1db5b58, 0x1db5b7c, 0x1db5a7c, 0x1db5bcc,
                            0x1db5c10, 0x1db5c30, 0x1db5c48, 0x1db5c9c, 0x1db5cbc, 0x1db5d24, 0x1db5d5c, 0x1db5da4,
                            0x1db5dc8, 0x1db5e28, 0x1db5ebc, 0x1db5f08, 0x1db5f18, 0x1db5f34, 0x1db5f44, 0x1db5f60,
                            0x1db5f80, 0x1db5f9c, 0x1db5fb8, 0x1db600c, 0x1db6024, 0x1db6048, 0x1db6064, 0x1db6084,
                            0x1db6094, 0x1db60a8, 0x1db6120, 0x1db613c, 0x1db6154, 0x1db61c8, 0x1db61d8, 0x1db61ec,
                            0x1db6200, 0x1db625c, 0x1db626c, 0x1db6288, 0x1db62a4, 0x1db62b8, 0x1db62f0, 0x1db6304,
                            0x1db6360, 0x1db6374, 0x1db638c, 0x1db63a8, 0x1db63c8, 0x1db63d4, 0x1db6418, 0x1db6428,
                            0x1db644c, 0x1db6468, 0x1db6484, 0x1db64a4, 0x1db64b4, 0x1db64c8, 0x1db64e0, 0x1db64f4,
                            0x1db6508, 0x1db6524, 0x1db655c, 0x1db658c, 0x1db65fc, 0x1db6638, 0x1db66c8, 0x1db66ec,
                            0x1db6768, 0x1db6798, 0x1db67f8, 0x1db6814, 0x1db6824, 0x1db6838, 0x1db6850, 0x1db6864,
                            0x1db6878, 0x1db6894, 0x1db68cc, 0x1db68fc, 0x1db6908, 0x1db6910, 0x1db6918, 0x1db6990,
                            0x1db69a0, 0x1db69e8, 0x1db69fc, 0x1db6a30, 0x1db6a44, 0x1db6a54, 0x1db6a64, 0x1db6a84,
                            0x1db6aa0, 0x1db6b4c, 0x1db6b5c, 0x1db6b78, 0x1db6b98, 0x1db6bb4, 0x1db6bd0, 0x1db6bfc,
                            0x1db6c4c, 0x1db6c7c, 0x1db6cb0, 0x1db6d10, 0x1db6d28, 0x1db6d64, 0x1db6dc8, 0x1db6e18,
                            0x1db6e5c, 0x1db6e70, 0x1db6e78, 0x1db6ef4, 0x1db6fa0, 0x1db6fb8, 0x1db6ffc, 0x1db7054,
                            0x1db7068, 0x1db707c, 0x1db7098, 0x1db70b4, 0x1db70bc, 0x1db7104, 0x1db7118, 0x1db7134,
                            0x1db7140, 0x1db7180, 0x1db71d4, 0x1db71f0, 0x1db7200, 0x1db7260, 0x1db73fc);
    DC_OVERLAY_WAITS(dun, 0x1db08a0);
}
