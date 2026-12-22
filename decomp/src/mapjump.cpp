// A dungeon map jump's load (BtMapJumpLoad): the dungeon's messages for its floor band (steve0N_M.mes, the seventh
// dungeon's steve07_N_M.mes; read again only when the band changed), the item textures' block and the shown monsters
// cleared, then, unless the same map is loaded already, the map named: the characters' frames reset, the sub-map,
// its 64 parts and 96 objects cleared, its config (dun/NAME.cfg) parsed, its map data (dun/mpd_pack/NAME.mpd, at
// most 0x61A800 bytes, else "MAPDATA BUFFER OVER!!" and exit) read and its images and models loaded, the treasure
// boxes' models and collisions (ibox, iboxs) and the item-get motions, then the memory left printed. Returns 1 when
// it loaded, 0 when the map was loaded already. BtMapJumpCashClear forgets the loaded map. The loaded flag and the
// band whose messages are loaded left guest RAM for the native world (world.h: mapJumpLoaded, mapJumpMessages).
#include "dc/decomp/ps2float.h"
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
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }

        constexpr uint32_t kMapName = 0x1d565c0, kMapAlloc = 0x1f06650, kMesAlloc = 0x1f066b0;
    }

    // void BtMapJumpCashClear().
    DC_FUNCTION(0x1b20c0, "BtMapJumpCashClear__Fv", void, BtMapJumpCashClear, ())
    {
        World &w = world();
        *Pointer<uint8_t>(kMapName) = 0;
        w.mapJumpLoaded = 0;
        w.mapJumpMessages = -1;
    }

    // int BtMapJumpLoad(char *name): s3 the name, s0 the floor band (then the work buffer it borrows), s1 the
    // message buffer (then a character index), s2 the characters; sp + 0x50 the map data's path, + 0x90 the
    // config's, + 0xD0 the messages', + 0x110 a frame attribute, + 0x178 / + 0x17C the files' sizes.
    DC_ROUTINE(0x1b20e0, "BtMapJumpLoad__FPc", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        const auto local = [&](uint32_t off) -> uint32_t & { return word(call, call.sp() + off); };
        const auto text = [&](uint32_t target, uint32_t at, uint32_t string, uint32_t ret) {
            r[4].ud[0] = sx(call.sp() + at);
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = sx(string);
            return call.callGuest(8, target, ret);
        };
        const auto withName = [&](uint32_t target, uint32_t at, uint32_t ret) {
            r[4].ud[0] = sx(call.sp() + at);
            r[5] = r[19];
            return call.callGuest(8, target, ret);
        };
        // LoadMDSFilePack / LoadCollisionFilePack(work, name, the map's allocator).
        const auto pack = [&](uint32_t target, uint32_t name, uint32_t ret) {
            r[4].ud[0] = sx(world().readBuffer);
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = sx(name);
            r[2].ud[0] = 0x1f00000;
            r[6].ud[0] = sx(kMapAlloc);
            return call.callGuest(8, target, ret);
        };
        // The floor's (nowDngMap) 0x10000 - 0x4398 + n words.
        const auto floorWord = [&](uint32_t off, int base) -> uint32_t & {
            r[base].ud[0] = sx(world().nowDngMap);
            r[1].ud[0] = sx(r[base].uw[0] + 0x10000u);
            return word(call, r[1].uw[0] + off);
        };
        // CFrame::SetAttr(the floor's model, &attr, 1, 0).
        const auto setAttr = [&](uint32_t off, uint32_t ret) {
            r[4].ud[0] = sx(floorWord(off, 2));
            r[5].ud[0] = sx(call.sp() + 0x110);
            r[6].ud[0] = 1;
            r[7] = {};
            return call.callGuest(8, 0x128b50, ret);
        };
        // CMotionModel::LoadPack(model, work, name, the map's allocator twice, info, 0).
        const auto motion = [&](uint32_t model, uint32_t name, uint32_t info, uint32_t ret) {
            r[2].ud[0] = 0x1eb0000;
            r[4].ud[0] = sx(model);
            r[5].ud[0] = sx(world().readBuffer);
            r[2].ud[0] = 0x2a0000;
            r[6].ud[0] = sx(name);
            r[2].ud[0] = 0x1f00000;
            r[7].ud[0] = sx(kMapAlloc);
            r[2].ud[0] = 0x1f00000;
            r[8].ud[0] = sx(kMapAlloc);
            r[2].ud[0] = 0x1dc0000;
            r[9].ud[0] = sx(info);
            r[10] = {};
            return call.callGuest(8, 0x1b6a30, ret);
        };
        // printf(format, the allocator's start + 16 x used, used, size).
        const auto memory = [&](uint32_t alloc, uint32_t format, uint32_t ret) {
            r[1].ud[0] = 0x1f00000;
            r[7].ud[0] = sx(word(call, alloc + 0xc));
            r[1].ud[0] = 0x1f00000;
            r[6].ud[0] = sx(word(call, alloc + 8));
            r[3].ud[0] = sx(r[6].uw[0] << 4);
            r[1].ud[0] = 0x1f00000;
            r[5].ud[0] = sx(word(call, alloc) + r[3].uw[0]);
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = sx(format);
            return call.callGuest(8, 0x104698, ret);
        };
        switch (call.from)
        {
        case 0x1b21ac: goto messagesNamed;
        case 0x1b21d0: goto messagesNamed;
        case 0x1b21e4: goto messagesRead;
        case 0x1b21ec: goto messagesWaited;
        case 0x1b2200: goto messagesSet;
        case 0x1b2224: goto messagesKept;
        case 0x1b2234: goto messagesAligned;
        case 0x1b224c: goto texturesDeleted;
        case 0x1b2260: goto monstersCleaned;
        case 0x1b228c: goto compared;
        case 0x1b22c0: goto named;
        case 0x1b22e4: goto character;
        case 0x1b2300: goto characterReset;
        case 0x1b2364: goto submap;
        case 0x1b2370: goto part;
        case 0x1b23b4: goto object;
        case 0x1b2400: goto mapPath1;
        case 0x1b2410: goto mapPath2;
        case 0x1b2424: goto mapPath3;
        case 0x1b2438: goto configPath1;
        case 0x1b2448: goto configPath2;
        case 0x1b245c: goto configPath3;
        case 0x1b2468: goto configParsed;
        case 0x1b2480: goto mapRead;
        case 0x1b2488: goto mapWaited;
        case 0x1b24b0: goto overPrinted;
        case 0x1b24bc: goto sized;
        case 0x1b24d0: goto images;
        case 0x1b24e0: goto models;
        case 0x1b24ec: goto attr;
        case 0x1b2520: goto box0;
        case 0x1b254c: goto boxT;
        case 0x1b2578: goto boxA;
        case 0x1b25ac: goto boxAttr0;
        case 0x1b25d0: goto boxAttrT;
        case 0x1b25ec: goto smallBox0;
        case 0x1b2618: goto smallBoxT;
        case 0x1b2644: goto smallBoxA;
        case 0x1b2678: goto smallBoxAttr0;
        case 0x1b269c: goto smallBoxAttrT;
        case 0x1b26d4: goto motionSmall;
        case 0x1b270c: goto motionBig;
        case 0x1b2764: goto totalPrinted;
        case 0x1b2794: goto mapPrinted;
        case 0x1b27c4: goto monstersPrinted;
        default: break;
        }
        call.open(0x180, saves);
        r[19] = r[4];
        r[4].ud[0] = sx(world().dunStatus);
        r[16].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, dungeon, call.ram, r[4].uw[0]))));
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, floor, call.ram, r[4].uw[0]))));
        r[2].ud[0] = sd(r[16].ud[0]) < 6 ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            for (const int64_t band : {20, 40, 60, 80})
            {
                r[2].ud[0] = sd(r[3].ud[0]) < band ? 1 : 0;
                if (r[2].ud[0] == 0)
                    r[16].ud[0] = sx(r[16].uw[0] + 1);
            }
        }
        r[2].ud[0] = sx(static_cast<uint32_t>(w.mapJumpMessages));
        if (r[16].ud[0] != r[2].ud[0])
        {
            r[1].ud[0] = 0x1f00000;
            btSteebMesBuffer(call.ram).used = 0;
            r[1].ud[0] = 0x1f00000;
            r[2].ud[0] = sx(btSteebMesBuffer(call.ram).used);
            r[3].ud[0] = sx(r[2].uw[0] << 4);
            r[1].ud[0] = 0x1f00000;
            r[2].ud[0] = sx(btSteebMesBuffer(call.ram).base);
            r[17].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, dungeon, call.ram, r[4].uw[0]))));
            r[2].ud[0] = 6;
            if (r[3].ud[0] == r[2].ud[0])
            {
                r[6].ud[0] = sx(r[16].uw[0] - 5);
                r[7].ud[0] = sx(world().languageCode);
                if (text(0x105058, 0xd0, 0x29b560, 0x1b21ac)) // sprintf "dun/message/ww_mes/steve07_%d_%d.mes"
                    return;
            }
            else
            {
                r[6].ud[0] = sx(r[16].uw[0] + 1);
                r[7].ud[0] = sx(world().languageCode);
                if (text(0x105058, 0xd0, 0x29b590, 0x1b21d0)) // "dun/message/ww_mes/steve0%d_%d.mes"
                    return;
            }
        messagesNamed:
            r[4].ud[0] = sx(call.sp() + 0xd0);
            r[5] = r[17];
            r[6].ud[0] = sx(call.sp() + 0x178);
            if (call.callGuest(8, 0x13f360, 0x1b21e4)) // LoadFile
                return;
        messagesRead:
            if (call.callGuest(8, 0x153f70, 0x1b21ec)) // wait_now_loading_vsync
                return;
        messagesWaited:
            r[2].ud[0] = 0x1ec0000;
            r[4].ud[0] = sx(0x1eb93a0);
            r[5] = r[17];
            if (call.callGuest(8, 0x14da00, 0x1b2200)) // ClsMes::SetBuff
                return;
        messagesSet:
            r[2].ud[0] = sx(local(0x178));
            r[2].ud[0] = sx((static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 6) + 1) << 6);
            r[5].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 4));
            r[2].ud[0] = 0x1f00000;
            r[4].ud[0] = sx(kMesAlloc);
            if (call.callGuest(8, 0x1278a0, 0x1b2224)) // CDataAlloc2<1>::Alloc
                return;
        messagesKept:
            r[2].ud[0] = 0x1f00000;
            r[4].ud[0] = sx(kMesAlloc);
            if (call.callGuest(8, 0x127980, 0x1b2234)) // CDataAlloc2<1>::Align64
                return;
        messagesAligned:
            w.mapJumpMessages = static_cast<int32_t>(r[16].uw[0]);
        }
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = sx(0x1c75870);
        r[5].ud[0] = 0x2a;
        if (call.callGuest(8, 0x133700, 0x1b224c)) // CTextureManager::DeleteTextureBlock
            return;
    texturesDeleted:
        r[2].ud[0] = 0x1e00000;
        r[4].ud[0] = sx(0x1df87d0);
        r[5] = {};
        if (call.callGuest(8, 0x1df9f0, 0x1b2260)) // CMonstorUnit::CleanViewMonstor
            return;
    monstersCleaned:
        r[2].ud[0] = 0x1dc0000;
        world().nowDngMap = 0x1dc4be0;
        r[2].ud[0] = 0x1df0000;
        world().dunEventMan = 0x1df36b0;
        r[2].ud[0] = 0x1d50000;
        r[4].ud[0] = sx(kMapName);
        r[5] = r[19];
        if (call.callGuest(8, 0x105420, 0x1b228c)) // strcmp
            return;
    compared:
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = sx(static_cast<uint32_t>(w.mapJumpLoaded));
            if (r[2].ud[0] != 0)
            {
                r[2] = {};
                goto out;
            }
        }
        r[2].ud[0] = 0x1d50000;
        r[4].ud[0] = sx(kMapName);
        r[5] = r[19];
        if (call.callGuest(8, 0x105568, 0x1b22c0)) // strcpy
            return;
    named:
        r[1].ud[0] = 0x1f00000;
        mapModelBuffer(call.ram).used = 0;
        r[16].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = sx(w.dunDataBuffer);
        world().readBuffer = r[2].uw[0];
        r[18].ud[0] = sx(world().nowDranMapField);
        r[17] = {};
        goto charactersTest;
        for (;;)
        {
        character:
            r[2].ud[0] = 0x11b0;
            r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[17].uw[0], r[2].uw[0]);
            r[4].ud[0] = sx(r[18].uw[0] + r[2].uw[0]);
            r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, initialize, call.ram, DC_MEMBER(CCharacter, vtable, call.ram, r[4].uw[0] + 0xa0) + 0xc4));
            if (call.callGuest(8, r[25].uw[0], 0x1b2300)) // the character's reset
                return;
        characterReset:
            r[3].ud[0] = sx((r[17].uw[0] << 2) + r[18].uw[0]);
            r[1].ud[0] = sx(r[3].uw[0] + 0x10000u);
            DC_ELEMENT(DranMapField, colFrames, call.ram, r[1].uw[0] + 0xffffd440u) = 0;
            r[2].ud[0] = 3;
            r[1].ud[0] = sx(r[3].uw[0] + 0x10000u);
            DC_ELEMENT(DranMapField, pieceStates, call.ram, r[1].uw[0] + 0xffffd470u) = r[2].uw[0];
            r[17].ud[0] = sx(r[17].uw[0] + 1);
        charactersTest:
            r[2].ud[0] = sd(r[17].ud[0]) < 12 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1b22e4))
                return;
        }
        r[1].ud[0] = sx(r[18].uw[0] + 0x10000u);
        DC_MEMBER(DranMapField, modelCount, call.ram, r[1].uw[0] + 0xffffd4a0u) = 0;
        r[1].ud[0] = sx(r[18].uw[0] + 0x10000u);
        DC_MEMBER(DranMapField, colCount, call.ram, r[1].uw[0] + 0xffffd4a4u) = 0;
        r[2].ud[0] = 0x1dc0000;
        r[4].ud[0] = sx(0x1dc4be0);
        r[2].ud[0] = 0x1f00000;
        r[5].ud[0] = sx(kMapAlloc);
        if (call.callGuest(8, 0x1cc0f0, 0x1b2364)) // CDungeonMap::initSubmap
            return;
    submap:
        r[4] = {};
        goto partsTest;
        for (;;)
        {
        part:
            r[2].ud[0] = 0x1df0000;
            r[2].ud[0] = sx(0x1df36b0);
            r[3].ud[0] = sx(r[2].uw[0] + (r[4].uw[0] << 6));
            *Ptr<uint8_t>{call.ram, r[3].uw[0]} = 0;
            r[2].ud[0] = sx(0xffffffff);
            DC_MEMBER(CDungeonEvent, word20, call.ram, r[3].uw[0] + 0x20) = r[2].uw[0];
            DC_MEMBER(CDungeonEvent, partsId, call.ram, r[3].uw[0] + 0x1c) = r[2].uw[0];
            DC_MEMBER(CDungeonEvent, active, call.ram, r[3].uw[0] + 0x34) = 0;
            DC_MEMBER(CDungeonEvent, used, call.ram, r[3].uw[0] + 0x3c) = 0;
            r[4].ud[0] = sx(r[4].uw[0] + 1);
        partsTest:
            r[2].ud[0] = sd(r[4].ud[0]) < 64 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1b2370))
                return;
        }
        r[4] = {};
        goto objectsTest;
        for (;;)
        {
        object:
            r[2].ud[0] = 0x1df0000;
            r[3].ud[0] = sx(0x1df36b0u + (r[4].uw[0] << 6)); // the event manager's slot i
            DC_MEMBER(CDungeonEventMan, slots[0].event, call.ram, r[3].uw[0] + 0x1000) = 0;
            DC_MEMBER(CDungeonEventMan, slots[0].active, call.ram, r[3].uw[0] + 0x1034) = 0;
            DC_MEMBER(CDungeonEventMan, slots[0].used, call.ram, r[3].uw[0] + 0x1038) = 0;
            DC_MEMBER(CDungeonEventMan, slots[0].word30, call.ram, r[3].uw[0] + 0x1030) = 0;
            r[2].ud[0] = sx(0xffffffff);
            DC_MEMBER(CDungeonEventMan, slots[0].word3C, call.ram, r[3].uw[0] + 0x103c) = r[2].uw[0];
            r[4].ud[0] = sx(r[4].uw[0] + 1);
        objectsTest:
            r[2].ud[0] = sd(r[4].ud[0]) < 96 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1b23b4))
                return;
        }
        if (text(0x105568, 0x50, 0x29b5b8, 0x1b2400)) // strcpy "dun/mpd_pack/"
            return;
    mapPath1:
        if (withName(0x1052f0, 0x50, 0x1b2410)) // strcat
            return;
    mapPath2:
        if (text(0x1052f0, 0x50, 0x29b5c8, 0x1b2424)) // ".mpd"
            return;
    mapPath3:
        if (text(0x105568, 0x90, 0x29b5d0, 0x1b2438)) // "dun/"
            return;
    configPath1:
        if (withName(0x1052f0, 0x90, 0x1b2448))
            return;
    configPath2:
        if (text(0x1052f0, 0x90, 0x29b5d8, 0x1b245c)) // ".cfg"
            return;
    configPath3:
        r[4].ud[0] = sx(call.sp() + 0x90);
        if (call.callGuest(8, 0x1ce090, 0x1b2468)) // TEIGIAnalyz
            return;
    configParsed:
        local(0x17c) = 0;
        r[5].ud[0] = sx(world().readBuffer);
        r[4].ud[0] = sx(call.sp() + 0x50);
        r[6].ud[0] = sx(call.sp() + 0x17c);
        if (call.callGuest(8, 0x13f360, 0x1b2480)) // LoadFile
            return;
    mapRead:
        if (call.callGuest(8, 0x153f70, 0x1b2488))
            return;
    mapWaited:
        r[5].ud[0] = sx(local(0x17c));
        r[2].ud[0] = 0x61a800;
        r[2].ud[0] = sd(r[5].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = sx(0x29b5e0);
            if (call.callGuest(8, 0x104698, 0x1b24b0)) // printf "MAPDATA BUFFER OVER!! %d\n"
                return;
        overPrinted:
            r[4].ud[0] = 1;
            if (call.callGuest(8, 0x101770, 0x1b24bc)) // exit
                return;
        }
    sized:
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1f00000;
        r[5].ud[0] = sx(kMapAlloc);
        if (call.callGuest(8, 0x1ce450, 0x1b24d0)) // TEIGIImgLoad
            return;
    images:
        r[4].ud[0] = sx(world().readBuffer);
        r[5] = {};
        if (call.callGuest(8, 0x1ce9f0, 0x1b24e0)) // TEIGIMdsLoad
            return;
    models:
        r[4].ud[0] = sx(call.sp() + 0x110);
        if (call.callGuest(8, 0x127d40, 0x1b24ec)) // CFrameAttr::CFrameAttr
            return;
    attr:
        r[2].ud[0] = 1;
        *Ptr<uint8_t>{call.ram, call.sp() + 0x11c} = 1;
        r[2].ud[0] = 0x42c80000;
        local(0x114) = 0x42c80000; // 100.0f
        *Ptr<uint8_t>{call.ram, call.sp() + 0x118} = 0;
        *Ptr<uint8_t>{call.ram, call.sp() + 0x11b} = 0;
        if (pack(0x1b6d70, 0x29b600, 0x1b2520)) // LoadMDSFilePack "ibox_0.mds"
            return;
    box0:
        floorWord(0xffffbc68u, 3) = r[2].uw[0];
        if (pack(0x1b6d70, 0x29b610, 0x1b254c)) // "ibox_t.mds"
            return;
    boxT:
        floorWord(0xffffbc64u, 3) = r[2].uw[0];
        if (pack(0x1b6e00, 0x29b620, 0x1b2578)) // LoadCollisionFilePack "ibox_a.mds"
            return;
    boxA:
        floorWord(0xffffbc6cu, 3) = r[2].uw[0];
        if (setAttr(0xffffbc68u, 0x1b25ac))
            return;
    boxAttr0:
        if (setAttr(0xffffbc64u, 0x1b25d0))
            return;
    boxAttrT:
        if (pack(0x1b6d70, 0x29b630, 0x1b25ec)) // "iboxs_0.mds"
            return;
    smallBox0:
        floorWord(0xffffbc74u, 3) = r[2].uw[0];
        if (pack(0x1b6d70, 0x29b640, 0x1b2618)) // "iboxs_t.mds"
            return;
    smallBoxT:
        floorWord(0xffffbc70u, 3) = r[2].uw[0];
        if (pack(0x1b6e00, 0x29b650, 0x1b2644)) // "iboxs_a.mds"
            return;
    smallBoxA:
        floorWord(0xffffbc78u, 3) = r[2].uw[0];
        if (setAttr(0xffffbc74u, 0x1b2678))
            return;
    smallBoxAttr0:
        if (setAttr(0xffffbc70u, 0x1b269c))
            return;
    smallBoxAttrT:
        if (motion(0x1eb5e50, 0x29b660, 0x1dc2510, 0x1b26d4)) // "dun/etc/itemget_s/d01i02m"
            return;
    motionSmall:
        if (motion(0x1eb5f90, 0x29b680, 0x1dc2530, 0x1b270c)) // "dun/etc/itemget_b/d01i01m"
            return;
    motionBig:
        r[1].ud[0] = 0x1f00000;
        r[4].ud[0] = sx(mapModelBuffer(call.ram).used);
        r[1].ud[0] = 0x1f00000;
        r[2].ud[0] = sx(mapModelBuffer(call.ram).base);
        r[3].ud[0] = sx(r[2].uw[0] + (r[4].uw[0] << 4));
        r[2].ud[0] = 0xa0000;
        r[5].ud[0] = 0xa7f80;
        r[1].ud[0] = 0x1f00000;
        monstorModelBuffer(call.ram).base = r[3].uw[0];
        r[1].ud[0] = 0x1f00000;
        monstorModelBuffer(call.ram).size = r[5].uw[0] - r[4].uw[0];
        r[1].ud[0] = 0x1f00000;
        monstorModelBuffer(call.ram).used = 0;
        world().readBuffer = r[16].uw[0];
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = sx(0x29b6a0);
        if (call.callGuest(8, 0x104698, 0x1b2764)) // printf "TotalMem = %d\n"
            return;
    totalPrinted:
        if (memory(kMapAlloc, 0x29b6b0, 0x1b2794)) // "MapVisualData   [%x]  %d/%d\n"
            return;
    mapPrinted:
        if (memory(0x1f066d0, 0x29b6d0, 0x1b27c4)) // "MonstorData     [%x]  %d/%d\n"
            return;
    monstersPrinted:
        r[2].ud[0] = 1;
        w.mapJumpLoaded = 1;
    out:
        call.close(0x180, saves);
    }
    DC_RESUMES(0x1b20e0, 0x1b21ac, 0x1b21d0, 0x1b21e4, 0x1b21ec, 0x1b2200, 0x1b2224, 0x1b2234, 0x1b224c, 0x1b2260,
               0x1b228c, 0x1b22c0, 0x1b22e4, 0x1b2300, 0x1b2364, 0x1b2370, 0x1b23b4, 0x1b2400, 0x1b2410, 0x1b2424,
               0x1b2438, 0x1b2448, 0x1b245c, 0x1b2468, 0x1b2480, 0x1b2488, 0x1b24b0, 0x1b24bc, 0x1b24d0, 0x1b24e0,
               0x1b24ec, 0x1b2520, 0x1b254c, 0x1b2578, 0x1b25ac, 0x1b25d0, 0x1b25ec, 0x1b2618, 0x1b2644, 0x1b2678,
               0x1b269c, 0x1b26d4, 0x1b270c, 0x1b2764, 0x1b2794, 0x1b27c4);
    DC_WAITS(0x1b20e0);

    // void EdMapJump(int, char *): a jump to another town map (its files read).
    DC_FUNCTION(0x184eb0, "EdMapJump__FiPc", void, EdMapJump, (int a0, int a1))
    {
        Frame<0xa0> frame;
        if (!a1)
            return;
        if (!*Pointer<uint8_t>(a1))
            return;
        int n = frame + 0x30;
        Float word10 = asFloat(edMapJumpInit().word10);
        *Pointer<Quad>(n) = *Pointer<Quad>(0x269950);
        *Pointer<uint32_t>(n + 16) = word10.bits;
        StartReadBG();
        int readBuffer = world().readBuffer;
        at_105058(frame + 0x50, 0x29b070);
        if (!LoadFileBG(frame + 0x50, readBuffer, frame + 0x9c))
        {
            *Pointer<uint8_t>(at_105680(a1) + a1 - 1) = 0;
            at_105058(frame + 0x50, 0x29b070);
            if (!LoadFileBG(frame + 0x50, readBuffer, frame + 0x9c))
                return;
        }
        int n2 = readBuffer + (((((int(Pointer<FileSize>(frame + 0x9c)->size) >> 6) + 1) << 6) >> 4) << 4);
        at_105058(frame + 0x50, 0x29b078);
        LoadFileBG(frame + 0x50, n2, frame + 0x9c);
        int n3 = edNPCBuffer().base + (edNPCBuffer().used << 4);
        at_105058(frame + 0x50, 0x29b080);
        if (!LoadFileBG(frame + 0x50, n3, frame + 0x9c))
        {
            at_105058(frame + 0x50, 0x29b088);
            if (!LoadFileBG(frame + 0x50, n3, frame + 0x9c))
                return;
        }
        if (int(Pointer<FileSize>(frame + 0x9c)->size) < 0x200001)
            return;
        at_104698(0x29b090);
        while (turn(true))
        {
        }
    }

    // EdSearchEvent(ED_EVENT_PARAM *, char *, int, float): it calls CheckEventPoint, strcmp, sceVu0CopyVector,
    // CEditGround::GetPartsObject, GetPosRot.
    DC_FUNCTION(0x184cb0, "EdSearchEvent__FP14ED_EVENT_PARAMPcif", int, EdSearchEvent, (Pointer<EdEventParam> a0, int a1, int a2, Float a3))
    {
        Frame<0xc0> frame;
        World &w = world();
        int word0C = w.edExchangeInfo.word0C;
        int i = w.editMapList + 0x23260;
        int i2 = 0;
        for (;;)
        {
            if (i2 >= 256)
                return 0;
            loopTurned();
            if (CheckEventPoint(i, a3) && !at_105420(i + 48, a1) && *Pointer<uint32_t>(i + 4) == a2)
                break;
            i2++;
            i += 144;
        }
        sceVu0CopyVector(frame + 0x80, i + 80);
        sceVu0CopyVector(frame + 0xa0, i + 128);
        sceVu0CopyVector(frame + 0x90, i + 112);
        sceVu0CopyVector(frame + 0xb0, i + 112);
        int n = *Pointer<uint32_t>(i + 20);
        int n2 = *Pointer<uint32_t>(i + 12);
        if (n2 >= 0)
        {
            int partsObject = CEditGround_GetPartsObject(word0C, n2);
            if (partsObject)
                GetPosRot(partsObject, frame + 0x80, frame + 0x90);
            if (partsObject)
                GetPosRot(partsObject, frame + 0xa0, frame + 0xb0);
        }
        else
        {
            if (n)
                GetPosRot(n, frame + 0x80, frame + 0x90);
            if (n)
                GetPosRot(n, frame + 0xa0, frame + 0xb0);
        }
        a0->kind = *Pointer<uint32_t>(i + 16);
        a0->partsObject = *Pointer<uint32_t>(i + 12);
        sceVu0CopyVector(a0.address + 16, frame + 0x80);
        sceVu0CopyVector(a0.address + 32, frame + 0xa0);
        sceVu0CopyVector(a0.address + 48, frame + 0x90);
        a0->point = i;
        return 1;
    }

    // EdPartsObjectOnOff(CMapParts *, EDITPARTS_INFO *, int): it calls GetElementObjName.
    DC_FUNCTION(0x1850a0, "EdPartsObjectOnOff__FP9CMapPartsP14EDITPARTS_INFOi", void, EdPartsObjectOnOff, (Pointer<CMapParts> a0, int a1, int a2))
    {
        Frame<0x510> frame;
        *Pointer<uint64_t>(frame + 0x500) = *Pointer<uint64_t>(0x2a1f80);
        *Pointer<uint64_t>(frame + 0x508) = *Pointer<uint64_t>(0x2a1f88);
        int i = 0;
        int n3;
        int n4;
        int n5;
        int n6;
        int n7;
        for (;;)
        {
            if (i >= 6)
                return;
            loopTurned();
            int n = (i << 5) + a1;
            int tipId = Pointer<EditPartPiece>(n + 36)->tipId;
            if (tipId >= 0 && tipId < 36)
            {
                int n2 = Member(EditPartPiece, got, uint32_t(n + 44));
                for (int i2 = 0; turn(i2 < 32); i2++)
                {
                    n3 = (i2 << 2) + (frame + 0) + 1152;
                    *Pointer<uint32_t>(n3) = (i2 << 5) + (frame + 0) + 128;
                    *Pointer<uint8_t>(*Pointer<uint32_t>(n3)) = 0;
                }
                GetElementObjName(a1, frame + 0x480, i, a2);
                int i3 = 0;
                for (;;)
                {
                    n4 = (i3 << 2) + (frame + 0) + 1152;
                    n5 = *Pointer<uint32_t>(n4);
                    n6 = int8_t(*Pointer<uint8_t>(n5));
                    if (!n6)
                        break;
                    loopTurned();
                    if (int8_t(n6) == 42)
                    {
                        if (n2)
                            callAt<void>(Pointer<CObjectFrameVtbl>(a0->vtable)->frameObjectOnOff, int(a0.address), int(n5 + 1), int(Member(EdPartsObjectOnOffFrame, onOffValues[1], frame + 0x504)));
                        else
                            callAt<void>(Pointer<CObjectFrameVtbl>(a0->vtable)->frameObjectOnOff, int(a0.address), int(n5 + 1), 0);
                    }
                    n7 = *Pointer<uint32_t>(n4);
                    if (int8_t(*Pointer<uint8_t>(n7)) == 45)
                        callAt<void>(Pointer<CObjectFrameVtbl>(a0->vtable)->frameObjectOnOff, int(a0.address), int(n7 + 1), int(Pointer<EdPartsObjectOnOffFrame>(frame + 0)->onOffValues[(n2 ^ 1) & 255]));
                    else
                        callAt<void>(Pointer<CObjectFrameVtbl>(a0->vtable)->frameObjectOnOff, int(a0.address), n7, int(Pointer<EdPartsObjectOnOffFrame>(frame + 0)->onOffValues[n2]));
                    i3++;
                }
            }
            i++;
        }
    }

    // EdInitVillagerControl(): a leaf (no calls).
    DC_FUNCTION(0x1852b0, "EdInitVillagerControl__Fv", void, EdInitVillagerControl, ())
    {
        int i = 0;
        for (;;)
        {
            if (i >= 16)
                return;
            loopTurned();
            int n = ((i << 1) + i) << 2;
            Pointer<VillagerAppear>(n + 0x1d3cb60)->state = 0;
            Member(VillagerAppear, moveTo, uint32_t(n + 0x1d3cb68)) = -1;
            Member(VillagerAppear, priority, uint32_t(n + 0x1d3cb64)) = -1;
            i++;
        }
    }

    // EdCreateVillagerTable(EDIT_MAP_INFO *): it calls rand.
    DC_ROUTINE(0x185320, "EdCreateVillagerTable__FP13EDIT_MAP_INFO", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x185350: goto L185350;
        case 0x18537c: goto L18537c;
        case 0x1853e0: goto L1853e0;
        case 0x1853fc: goto L1853fc;
        case 0x1853d8: goto L1853d8;
        case 0x185454: goto L185454;
        case 0x1853cc: goto L1853cc;
        default: break;
        }
        call.open(0xa0, saves);
        r[19] = r[4];
        r[18] = {};
        r[16] = {};
        goto L185364;
        for (;;)
        {
        L185350:
            r[4].ud[0] = sx(0xffffffff);
            r[3].ud[0] = sx((r[16].uw[0] << 2) + call.sp());
            DC_ELEMENT(EdCreateVillagerTableFrame, people, call.ram, r[3].uw[0] + 0x60) = r[4].uw[0];
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L185364:
            r[3].ud[0] = sd(r[16].ud[0]) < 16 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x185350))
                return;
        }
        r[16] = {};
        goto L1853ac;
        for (;;)
        {
        L18537c:
            r[3].ud[0] = sx((r[16].uw[0] << 2) + r[19].uw[0]);
            r[1].ud[0] = sx(r[3].uw[0] + 0x20000u);
            r[4].ud[0] = sx(DC_ELEMENT(EditMapInfo, peopleList, call.ram, r[1].uw[0] - 0x5e00));
            if (sd(r[4].ud[0]) >= 0)
            {
                r[3].ud[0] = sx((r[18].uw[0] << 2) + call.sp());
                DC_ELEMENT(EdCreateVillagerTableFrame, people, call.ram, r[3].uw[0] + 0x60) = r[4].uw[0];
                r[18].ud[0] = sx(r[18].uw[0] + 0x1);
            }
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1853ac:
            r[3].ud[0] = sd(r[16].ud[0]) < 15 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x18537c))
                return;
        }
        if (sd(r[18].ud[0]) > 0)
        {
            r[17] = {};
            goto L18548c;
            for (;;)
            {
            L1853cc:
                r[16] = {};
                goto L18543c;
                for (;;)
                {
                L1853d8:
                    if (call.callGuest(8, 0x1046f8, 0x1853e0)) // rand
                        return;
                L1853e0:
                    bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[18].uw[0]);
                    if (r[18].ud[0] == 0)
                    {
                        call.ctx->pc = 0x1853ec; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                    }
                    r[20].ud[0] = call.ctx->hi;
                    if (call.callGuest(8, 0x1046f8, 0x1853fc)) // rand
                        return;
                L1853fc:
                    bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[18].uw[0]);
                    if (r[18].ud[0] == 0)
                    {
                        call.ctx->pc = 0x185408; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                    }
                    r[4].ud[0] = call.ctx->hi;
                    r[6].ud[0] = sx(((r[20].uw[0] << 2) + call.sp()) + 0x60);
                    r[5].ud[0] = sx(DC_ELEMENT(EdCreateVillagerTableFrame, people, call.ram, r[6].uw[0]));
                    r[4].ud[0] = sx(((r[4].uw[0] << 2) + call.sp()) + 0x60);
                    r[3].ud[0] = sx(DC_ELEMENT(EdCreateVillagerTableFrame, people, call.ram, r[4].uw[0]));
                    DC_ELEMENT(EdCreateVillagerTableFrame, people, call.ram, r[6].uw[0]) = r[3].uw[0];
                    DC_ELEMENT(EdCreateVillagerTableFrame, people, call.ram, r[4].uw[0]) = r[5].uw[0];
                    r[16].ud[0] = sx(r[16].uw[0] + 0x1);
                L18543c:
                    r[3].ud[0] = sd(r[16].ud[0]) < 100 ? 1 : 0;
                    if (r[3].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x1853d8))
                        return;
                }
                r[16] = {};
                goto L18547c;
                for (;;)
                {
                L185454:
                    r[5].ud[0] = sx(r[16].uw[0] << 2);
                    r[4].ud[0] = sx(DC_ELEMENT(EdCreateVillagerTableFrame, people, call.ram, (r[5].uw[0] + call.sp()) + 0x60));
                    r[3].ud[0] = sx(r[5].uw[0] + ((r[17].uw[0] << 6) + r[19].uw[0]));
                    r[1].ud[0] = sx(r[3].uw[0] + 0x20000u);
                    DC_ELEMENT(EditMapInfo, timeTables, call.ram, r[1].uw[0] - 0x7300) = r[4].uw[0];
                    r[16].ud[0] = sx(r[16].uw[0] + 0x1);
                L18547c:
                    r[3].ud[0] = sd(r[16].ud[0]) < 10 ? 1 : 0;
                    if (r[3].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x185454))
                        return;
                }
                r[17].ud[0] = sx(r[17].uw[0] + 0x1);
            L18548c:
                r[3].ud[0] = sd(r[17].ud[0]) < 4 ? 1 : 0;
                if (r[3].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1853cc))
                    return;
            }
        }
    out:
        call.close(0xa0, saves);
    }
    DC_RESUMES(0x185320, 0x185350, 0x18537c, 0x1853e0, 0x1853fc, 0x1853d8, 0x185454, 0x1853cc);

    // EdInitVillagerTable(float, EDIT_MAP_INFO *): it calls EdGetTime.
    DC_FUNCTION(0x1854c0, "EdInitVillagerTable__FfP13EDIT_MAP_INFO", void, EdInitVillagerTable, (Float a0, int a1))
    {
        int i = 0;
        for (;;)
        {
            if (i >= 10)
                return;
            loopTurned();
            int n = i << 2;
            int n2 = n + ((EdGetTime(a0) << 6) + a1) + 0x20000;
            Element(VillagerControl, table, uint32_t(n + 0x1d3cb00)) = Element(EditMapInfo, timeTables, uint32_t(n2 - 29440));
            i++;
        }
    }

    // EdVillagerAppearOut(int, int): a leaf (no calls).
    DC_FUNCTION(0x185560, "EdVillagerAppearOut__Fii", void, EdVillagerAppearOut, (int a0, int a1))
    {
        if (a0 < 0)
            return;
        if (a0 >= 16)
            return;
        int n = ((a0 << 1) + a0) << 2;
        int n2 = n + 0x1d3cb64;
        if (a1 < int(Member(VillagerAppear, priority, uint32_t(n2))))
            return;
        Pointer<VillagerAppear>(n + 0x1d3cb60)->state = 2;
        Member(VillagerAppear, priority, uint32_t(n2)) = a1;
    }

    // EdVillagerAppearIn(int, int): a leaf (no calls).
    DC_FUNCTION(0x1855d0, "EdVillagerAppearIn__Fii", void, EdVillagerAppearIn, (int a0, int a1))
    {
        if (a0 < 0)
            return;
        if (a0 >= 16)
            return;
        int n = ((a0 << 1) + a0) << 2;
        int n2 = n + 0x1d3cb64;
        if (a1 < int(Member(VillagerAppear, priority, uint32_t(n2))))
            return;
        Pointer<VillagerAppear>(n + 0x1d3cb60)->state = 1;
        Member(VillagerAppear, priority, uint32_t(n2)) = a1;
    }

    // EdVillagerAppearOff(int, int): a leaf (no calls).
    DC_FUNCTION(0x185640, "EdVillagerAppearOff__Fii", void, EdVillagerAppearOff, (int a0, int a1))
    {
        if (a0 < 0)
            return;
        if (a0 >= 16)
            return;
        int n = ((a0 << 1) + a0) << 2;
        int n2 = n + 0x1d3cb64;
        if (a1 < int(Member(VillagerAppear, priority, uint32_t(n2))))
            return;
        Pointer<VillagerAppear>(n + 0x1d3cb60)->state = 3;
        Member(VillagerAppear, priority, uint32_t(n2)) = a1;
    }

    // EdVillagerAppearOn(int, int): a leaf (no calls).
    DC_FUNCTION(0x1856b0, "EdVillagerAppearOn__Fii", void, EdVillagerAppearOn, (int a0, int a1))
    {
        if (a0 < 0)
            return;
        if (a0 >= 16)
            return;
        int n = ((a0 << 1) + a0) << 2;
        int n2 = n + 0x1d3cb64;
        if (a1 < int(Member(VillagerAppear, priority, uint32_t(n2))))
            return;
        Pointer<VillagerAppear>(n + 0x1d3cb60)->state = 4;
        Member(VillagerAppear, priority, uint32_t(n2)) = a1;
    }

    // BtSet3DCellModel(float *, CTexture *, float, int, int, int, int, int): it calls MGRotTransPers3DSprite,
    // set3DSprite.
    DC_FUNCTION(0x1b27f0, "BtSet3DCellModel__FPfP8CTexturefiiiii", void, BtSet3DCellModel, (int a0, int a1, Float a2, int a3, int a4, int a5, int a6, int a7))
    {
        Frame<0xc0> frame;
        *Pointer<uint32_t>(a0 + 12) = 0x3f800000;
        if (MGRotTransPers3DSprite(frame + 0x70, frame + 0xa0, a0, a2, a2 / 2.0f, 0) != 1)
            return;
        Pointer<IntVector>(frame + 0x80)->x = Pointer<IntVector>(frame + 0xa0)->x;
        Member(IntVector, y, frame + 0x84) = Member(IntVector, y, frame + 0x74);
        Member(IntVector, z, frame + 0x88) = Member(IntVector, z, frame + 0x78);
        Pointer<IntVector>(frame + 0x90)->x = Pointer<IntVector>(frame + 0x70)->x;
        Member(IntVector, y, frame + 0x94) = Member(IntVector, y, frame + 0xa4);
        Member(IntVector, z, frame + 0x98) = Member(IntVector, z, frame + 0xa8);
        Pointer<IntRect>(frame + 0xb0)->x = a3;
        Member(IntRect, y, frame + 0xb4) = a4;
        Member(IntRect, w, frame + 0xb8) = a5;
        Member(IntRect, h, frame + 0xbc) = a6;
        set3DSprite2(0, a1, frame + 0xb0, frame + 0x70, frame + 0x80, frame + 0x90, frame + 0xa0, a7 & 255);
    }

    // CHealEffect::Set(float *): it calls sceVu0CopyVector, rand.
    DC_FUNCTION(0x1b2900, "Set__11CHealEffectFPf", void, CHealEffect_Set, (Pointer<CHealEffect> self, int a1))
    {
        sceVu0CopyVector(self.address, a1);
        self->active = 1;
        int i = 0;
        for (;;)
        {
            if (i >= 32)
                return;
            loopTurned();
            Float f = 3.0f + 6.0f * Float(at_1046f8()) / 2.1474836e+09f;
            int n = i << 2;
            Pointer<CHealEffect>(n + self.address)->radii[0] = f.bits;
            int at_1046f82 = at_1046f8();
            Pointer<CHealEffect>(n + self.address)->angles[0] = (asFloat(*Pointer<uint32_t>(0x2a1d20)) * Float(at_1046f82) / 2.1474836e+09f - asFloat(*Pointer<uint32_t>(0x2a18a0))).bits;
            Float f2 = 5.0f * Float(at_1046f8()) / 2.1474836e+09f;
            Pointer<CHealEffect>(n + self.address)->spins[0] = (asFloat(*Pointer<uint32_t>(0x2a1d30)) * f2).bits;
            int at_1046f83 = at_1046f8();
            Pointer<CHealEffect> healEffect2(n + self.address);
            healEffect2->sizes[0] = (asFloat(*Pointer<uint32_t>(0x2a1b5c)) + asFloat(*Pointer<uint32_t>(0x2a1d34)) * Float(at_1046f83) / 2.1474836e+09f).bits;
            healEffect2->alphas[0] = 0;
            int at_1046f84 = at_1046f8();
            Pointer<CHealEffect> healEffect3(n + self.address);
            healEffect3->phases[0] = (asFloat(*Pointer<uint32_t>(0x2a1870)) * Float(at_1046f84) / 2.1474836e+09f).bits;
            healEffect3->phases[0] = 0;
            Member(FVector, y, uint32_t((i << 4) + self.address + 20)) = (2.0f + 10.0f * Float(at_1046f8()) / 2.1474836e+09f).bits;
            i++;
        }
    }
}
