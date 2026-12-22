// A dungeon map jump's load (BtMapJumpLoad): the dungeon's messages for its floor band (steve0N_M.mes, the seventh
// dungeon's steve07_N_M.mes; read again only when the band changed), the item textures' block and the shown monsters
// cleared, then, unless the same map is loaded already, the map named: the characters' frames reset, the sub-map,
// its 64 parts and 96 objects cleared, its config (dun/NAME.cfg) parsed, its map data (dun/mpd_pack/NAME.mpd, at
// most 0x61A800 bytes, else "MAPDATA BUFFER OVER!!" and exit) read and its images and models loaded, the treasure
// boxes' models and collisions (ibox, iboxs) and the item-get motions, then the memory left printed. Returns 1 when
// it loaded, 0 when the map was loaded already. BtMapJumpCashClear forgets the loaded map. The loaded flag and the
// band whose messages are loaded left guest RAM for the native world (world.h: mapJumpLoaded, mapJumpMessages).
#include "dc/decomp/ps2float.h"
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
    DC_ROUTINE(0x1b20c0, "BtMapJumpCashClear__Fv", leaf, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        r[1].ud[0] = 0x1d50000;
        *Ptr<uint8_t>{call.ram, kMapName} = 0;
        w.mapJumpLoaded = 0;
        r[3].ud[0] = sx(0xffffffff);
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
    DC_ROUTINE(0x184eb0, "EdMapJump__FiPc", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x184f10: goto L184f10;
        case 0x184f2c: goto L184f2c;
        case 0x184f40: goto L184f40;
        case 0x184f54: goto L184f54;
        case 0x184f74: goto L184f74;
        case 0x184f88: goto L184f88;
        case 0x184fc4: goto L184fc4;
        case 0x184fd8: goto L184fd8;
        case 0x185008: goto L185008;
        case 0x18501c: goto L18501c;
        case 0x18503c: goto L18503c;
        case 0x185050: goto L185050;
        case 0x185080: goto L185080;
        default: break;
        }
        call.open(0xa0, saves);
        r[17] = r[5];
        if (r[17].ud[0] == 0)
            goto L184ed8;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[17].uw[0])));
        if (r[3].ud[0] == 0)
        {
        L184ed8:
        }
        else
        {
            r[2].ud[0] = sd(r[4].ud[0]) < 3 ? 1 : 0;
            if (r[2].ud[0] != 0)
                goto L184eec;
        L184eec:
            r[2].ud[0] = 0x270000;
            r[2].ud[0] = 0x269950;
            r[4].ud[0] = sx(call.sp() + 0x30);
            lq(call.ram, r[2].uw[0], &r[3]);
            f[2] = edMapJumpInit(call.ram).word10;
            sq(call.ram, r[4].uw[0], &r[3]);
            word(call, r[4].uw[0] + 0x10) = f[2];
            if (call.callGuest(8, 0x13ecc0, 0x184f10)) // StartReadBG
                return;
        L184f10:
            r[16].ud[0] = sx(w.readBuffer);
            r[4].ud[0] = sx(call.sp() + 0x50);
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = 0x29b070;
            r[6] = r[17];
            if (call.callGuest(8, 0x105058, 0x184f2c)) // sprintf
                return;
        L184f2c:
            r[4].ud[0] = sx(call.sp() + 0x50);
            r[5] = r[16];
            r[6].ud[0] = sx(call.sp() + 0x9c);
            if (call.callGuest(8, 0x13eab0, 0x184f40)) // LoadFileBG
                return;
        L184f40:
            if (r[2].ud[0] == 0)
            {
                r[4] = r[17];
                if (call.callGuest(8, 0x105680, 0x184f54)) // strlen
                    return;
            L184f54:
                byte(call, (r[2].uw[0] + r[17].uw[0]) - 0x1) = static_cast<uint8_t>(0);
                r[4].ud[0] = sx(call.sp() + 0x50);
                r[2].ud[0] = 0x2a0000;
                r[5].ud[0] = 0x29b070;
                r[6] = r[17];
                if (call.callGuest(8, 0x105058, 0x184f74)) // sprintf
                    return;
            L184f74:
                r[4].ud[0] = sx(call.sp() + 0x50);
                r[5] = r[16];
                r[6].ud[0] = sx(call.sp() + 0x9c);
                if (call.callGuest(8, 0x13eab0, 0x184f88)) // LoadFileBG
                    return;
            L184f88:
                if (r[2].ud[0] == 0)
                    goto L185088;
            }
            r[2].ud[0] = sx((static_cast<uint32_t>(static_cast<int32_t>(DC_MEMBER(FileSize, size, call.ram, call.sp() + 0x9c)) >> 6) + 0x1) << 6);
            r[16].ud[0] = sx(r[16].uw[0] + (static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 4) << 4));
            r[4].ud[0] = sx(call.sp() + 0x50);
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = 0x29b078;
            r[6] = r[17];
            if (call.callGuest(8, 0x105058, 0x184fc4)) // sprintf
                return;
        L184fc4:
            r[4].ud[0] = sx(call.sp() + 0x50);
            r[5] = r[16];
            r[6].ud[0] = sx(call.sp() + 0x9c);
            if (call.callGuest(8, 0x13eab0, 0x184fd8)) // LoadFileBG
                return;
        L184fd8:
            r[1].ud[0] = 0x1d20000;
            r[3].ud[0] = sx(edNPCBuffer(call.ram).used << 4);
            r[1].ud[0] = 0x1d20000;
            r[16].ud[0] = sx(edNPCBuffer(call.ram).base + r[3].uw[0]);
            r[4].ud[0] = sx(call.sp() + 0x50);
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = 0x29b080;
            r[6] = r[17];
            if (call.callGuest(8, 0x105058, 0x185008)) // sprintf
                return;
        L185008:
            r[4].ud[0] = sx(call.sp() + 0x50);
            r[5] = r[16];
            r[6].ud[0] = sx(call.sp() + 0x9c);
            if (call.callGuest(8, 0x13eab0, 0x18501c)) // LoadFileBG
                return;
        L18501c:
            if (r[2].ud[0] == 0)
            {
                r[4].ud[0] = sx(call.sp() + 0x50);
                r[2].ud[0] = 0x2a0000;
                r[5].ud[0] = 0x29b088;
                r[6] = r[17];
                if (call.callGuest(8, 0x105058, 0x18503c)) // sprintf
                    return;
            L18503c:
                r[4].ud[0] = sx(call.sp() + 0x50);
                r[5] = r[16];
                r[6].ud[0] = sx(call.sp() + 0x9c);
                if (call.callGuest(8, 0x13eab0, 0x185050)) // LoadFileBG
                    return;
            L185050:
                if (r[2].ud[0] == 0)
                    goto L185088;
            }
            r[3].ud[0] = sx(DC_MEMBER(FileSize, size, call.ram, call.sp() + 0x9c));
            r[1].ud[0] = 0x200000;
            r[1].ud[0] = sd(r[3].ud[0]) < sd(r[1].ud[0] | 0x1) ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[2].ud[0] = 0x2a0000;
                r[4].ud[0] = 0x29b090;
                if (call.callGuest(8, 0x104698, 0x185080)) // printf
                    return;
            L185080:
                if (call.checkpoint(32, 0x185080))
                    return;
                goto L185080;
            }
        }
    L185088:
    out:
        call.close(0xa0, saves);
    }
    DC_RESUMES(0x184eb0, 0x184f10, 0x184f2c, 0x184f40, 0x184f54, 0x184f74, 0x184f88, 0x184fc4, 0x184fd8, 0x185008,
               0x18501c, 0x18503c, 0x185050, 0x185080);

    // EdSearchEvent(ED_EVENT_PARAM *, char *, int, float): it calls CheckEventPoint, strcmp, sceVu0CopyVector,
    // CEditGround::GetPartsObject, GetPosRot.
    DC_ROUTINE(0x184cb0, "EdSearchEvent__FP14ED_EVENT_PARAMPcif", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x70}, {21, 0x60}, {20, 0x50}, {19, 0x40},
                                                                    {18, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x184d18: goto L184d18;
        case 0x184d30: goto L184d30;
        case 0x184d54: goto L184d54;
        case 0x184d64: goto L184d64;
        case 0x184d74: goto L184d74;
        case 0x184d84: goto L184d84;
        case 0x184da0: goto L184da0;
        case 0x184dc0: goto L184dc0;
        case 0x184ddc: goto L184ddc;
        case 0x184e00: goto L184e00;
        case 0x184e1c: goto L184e1c;
        case 0x184e3c: goto L184e3c;
        case 0x184e4c: goto L184e4c;
        case 0x184e5c: goto L184e5c;
        case 0x184d08: goto L184d08;
        default: break;
        }
        call.open(0xc0, saves);
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[21] = r[4];
        r[20] = r[5];
        r[19] = r[6];
        f[20] = f[12];
        r[1].ud[0] = 0x1d20000;
        r[17].ud[0] = sx(world().edExchangeInfo.word0C);
        r[2].ud[0] = sx(world().editMapList);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = r[1].ud[0] | 0x3260;
        r[18].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[16] = {};
        goto L184e74;
        for (;;)
        {
        L184d08:
            r[4] = r[18];
            f[12] = f[20];
            if (call.callGuest(8, 0x183a60, 0x184d18)) // CheckEventPoint
                return;
        L184d18:
            if (r[2].ud[0] != 0)
            {
                r[4].ud[0] = sx(r[18].uw[0] + 0x30);
                r[5] = r[20];
                if (call.callGuest(8, 0x105420, 0x184d30)) // strcmp
                    return;
            L184d30:
                if (r[2].ud[0] == 0)
                {
                    r[2].ud[0] = sx(word(call, r[18].uw[0] + 0x4));
                    if (r[2].ud[0] == r[19].ud[0])
                    {
                        r[4].ud[0] = sx(call.sp() + 0x80);
                        r[5].ud[0] = sx(r[18].uw[0] + 0x50);
                        if (call.callGuest(8, 0x121830, 0x184d54)) // sceVu0CopyVector
                            return;
                    L184d54:
                        r[4].ud[0] = sx(call.sp() + 0xa0);
                        r[5].ud[0] = sx(r[18].uw[0] + 0x80);
                        if (call.callGuest(8, 0x121830, 0x184d64)) // sceVu0CopyVector
                            return;
                    L184d64:
                        r[4].ud[0] = sx(call.sp() + 0x90);
                        r[5].ud[0] = sx(r[18].uw[0] + 0x70);
                        if (call.callGuest(8, 0x121830, 0x184d74)) // sceVu0CopyVector
                            return;
                    L184d74:
                        r[4].ud[0] = sx(call.sp() + 0xb0);
                        r[5].ud[0] = sx(r[18].uw[0] + 0x70);
                        if (call.callGuest(8, 0x121830, 0x184d84)) // sceVu0CopyVector
                            return;
                    L184d84:
                        r[16].ud[0] = sx(word(call, r[18].uw[0] + 0x14));
                        r[5].ud[0] = sx(word(call, r[18].uw[0] + 0xc));
                        if (sd(r[5].ud[0]) >= 0)
                        {
                            r[4] = r[17];
                            if (call.callGuest(8, 0x1a1880, 0x184da0)) // CEditGround::GetPartsObject
                                return;
                        L184da0:
                            r[16] = r[2];
                            if (r[16].ud[0] != 0)
                            {
                                r[4] = r[16];
                                r[5].ud[0] = sx(call.sp() + 0x80);
                                r[6].ud[0] = sx(call.sp() + 0x90);
                                if (call.callGuest(8, 0x1838f0, 0x184dc0)) // GetPosRot
                                    return;
                            }
                        L184dc0:
                            if (r[16].ud[0] == 0)
                                goto L184e1c;
                            r[4] = r[16];
                            r[5].ud[0] = sx(call.sp() + 0xa0);
                            r[6].ud[0] = sx(call.sp() + 0xb0);
                            if (call.callGuest(8, 0x1838f0, 0x184ddc)) // GetPosRot
                                return;
                        L184ddc:
                        }
                        else
                        {
                            if (r[16].ud[0] != 0)
                            {
                                r[4] = r[16];
                                r[5].ud[0] = sx(call.sp() + 0x80);
                                r[6].ud[0] = sx(call.sp() + 0x90);
                                if (call.callGuest(8, 0x1838f0, 0x184e00)) // GetPosRot
                                    return;
                            }
                        L184e00:
                            if (r[16].ud[0] != 0)
                            {
                                r[4] = r[16];
                                r[5].ud[0] = sx(call.sp() + 0xa0);
                                r[6].ud[0] = sx(call.sp() + 0xb0);
                                if (call.callGuest(8, 0x1838f0, 0x184e1c)) // GetPosRot
                                    return;
                            }
                        }
                    L184e1c:
                        DC_FIELD(EdEventParam, kind, call.ram, r[21].uw[0]) = word(call, r[18].uw[0] + 0x10);
                        r[2].ud[0] = sx(word(call, r[18].uw[0] + 0xc));
                        DC_FIELD(EdEventParam, partsObject, call.ram, r[21].uw[0]) = r[2].uw[0];
                        r[4].ud[0] = sx(r[21].uw[0] + 0x10);
                        r[5].ud[0] = sx(call.sp() + 0x80);
                        if (call.callGuest(8, 0x121830, 0x184e3c)) // sceVu0CopyVector
                            return;
                    L184e3c:
                        r[4].ud[0] = sx(r[21].uw[0] + 0x20);
                        r[5].ud[0] = sx(call.sp() + 0xa0);
                        if (call.callGuest(8, 0x121830, 0x184e4c)) // sceVu0CopyVector
                            return;
                    L184e4c:
                        r[4].ud[0] = sx(r[21].uw[0] + 0x30);
                        r[5].ud[0] = sx(call.sp() + 0x90);
                        if (call.callGuest(8, 0x121830, 0x184e5c)) // sceVu0CopyVector
                            return;
                    L184e5c:
                        DC_FIELD(EdEventParam, point, call.ram, r[21].uw[0]) = r[18].uw[0];
                        r[2].ud[0] = 1;
                        goto L184e84;
                    }
                }
            }
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
            r[18].ud[0] = sx(r[18].uw[0] + 0x90);
        L184e74:
            r[2].ud[0] = sd(r[16].ud[0]) < 256 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x184d08))
                return;
        }
        r[2] = {};
    L184e84:
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
    out:
        call.close(0xc0, saves);
    }
    DC_RESUMES(0x184cb0, 0x184d18, 0x184d30, 0x184d54, 0x184d64, 0x184d74, 0x184d84, 0x184da0, 0x184dc0, 0x184ddc,
               0x184e00, 0x184e1c, 0x184e3c, 0x184e4c, 0x184e5c, 0x184d08);

    // EdPartsObjectOnOff(CMapParts *, EDITPARTS_INFO *, int): it calls GetElementObjName.
    DC_ROUTINE(0x1850a0, "EdPartsObjectOnOff__FP9CMapPartsP14EDITPARTS_INFOi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x70}, {22, 0x60}, {21, 0x50}, {20, 0x40},
                                                                    {19, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x185128: goto L185128;
        case 0x185174: goto L185174;
        case 0x1851b8: goto L1851b8;
        case 0x1851dc: goto L1851dc;
        case 0x185220: goto L185220;
        case 0x185248: goto L185248;
        case 0x185180: goto L185180;
        case 0x1850f4: goto L1850f4;
        default: break;
        }
        call.open(0x510, saves);
        r[18] = r[4];
        r[17] = r[5];
        r[16] = r[6];
        dword(call, call.sp() + 0x500) = dword(call, call.gpRelative(-0x7870));
        r[4].ud[0] = sx(call.sp() + 0x508);
        r[3].ud[0] = dword(call, call.gpRelative(-0x7868));
        dword(call, r[4].uw[0]) = r[3].ud[0];
        r[19] = {};
        goto L18526c;
        for (;;)
        {
        L1850f4:
            r[3].ud[0] = sx((r[19].uw[0] << 5) + r[17].uw[0]);
            r[4].ud[0] = sx(DC_MEMBER(EditPartPiece, tipId, call.ram, r[3].uw[0] + 0x24));
            if (sd(r[4].ud[0]) >= 0)
            {
                r[1].ud[0] = sd(r[4].ud[0]) < 36 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[2].ud[0] = sx(DC_MEMBER(EditPartPiece, got, call.ram, r[3].uw[0] + 0x2c));
                    r[20].ud[0] = 0 < r[2].ud[0] ? 1 : 0;
                    r[4] = {};
                    goto L185150;
                    for (;;)
                    {
                    L185128:
                        r[3].ud[0] = sx(((r[4].uw[0] << 5) + call.sp()) + 0x80);
                        r[2].ud[0] = sx(((r[4].uw[0] << 2) + call.sp()) + 0x480);
                        word(call, r[2].uw[0]) = r[3].uw[0];
                        r[2].ud[0] = sx(word(call, r[2].uw[0]));
                        byte(call, r[2].uw[0]) = static_cast<uint8_t>(0);
                        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
                    L185150:
                        r[2].ud[0] = sd(r[4].ud[0]) < 32 ? 1 : 0;
                        if (r[2].ud[0] == 0)
                            break;
                        if (call.checkpoint(32, 0x185128))
                            return;
                    }
                    r[4] = r[17];
                    r[5].ud[0] = sx(call.sp() + 0x480);
                    r[6] = r[19];
                    r[7] = r[16];
                    if (call.callGuest(8, 0x19b680, 0x185174)) // GetElementObjName
                        return;
                L185174:
                    r[21] = {};
                    goto L18524c;
                    for (;;)
                    {
                    L185180:
                        r[3].ud[0] = static_cast<uint64_t>(sd(r[3].ud[0] << 56) >> 56);
                        r[2].ud[0] = 0x2a;
                        if (r[3].ud[0] == r[2].ud[0])
                        {
                            if (r[20].ud[0] != 0)
                            {
                                r[4] = r[18];
                                r[5].ud[0] = sx(r[5].uw[0] + 0x1);
                                r[6].ud[0] = sx(DC_MEMBER(EdPartsObjectOnOffFrame, onOffValues[1], call.ram, call.sp() + 0x504));
                                r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, frameObjectOnOff, call.ram, DC_FIELD(CMapParts, vtable, call.ram, r[18].uw[0]) + 0x90));
                                if (call.callGuest(8, r[25].uw[0], 0x1851b8))
                                    return;
                            L1851b8:
                                goto L1851dc;
                            }
                            r[4] = r[18];
                            r[5].ud[0] = sx(r[5].uw[0] + 0x1);
                            r[6] = {};
                            r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, frameObjectOnOff, call.ram, DC_FIELD(CMapParts, vtable, call.ram, r[18].uw[0]) + 0x90));
                            if (call.callGuest(8, r[25].uw[0], 0x1851dc))
                                return;
                        }
                    L1851dc:
                        r[5].ud[0] = sx(word(call, r[22].uw[0]));
                        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[5].uw[0])));
                        r[2].ud[0] = 0x2d;
                        if (r[3].ud[0] == r[2].ud[0])
                        {
                            r[2].ud[0] = 0 < r[20].ud[0] ? 1 : 0;
                            r[2].ud[0] = (r[2].ud[0] ^ 0x1) & 0xff;
                            r[2].ud[0] = sx((r[2].uw[0] << 2) + call.sp());
                            r[4] = r[18];
                            r[5].ud[0] = sx(r[5].uw[0] + 0x1);
                            r[6].ud[0] = sx(DC_ELEMENT(EdPartsObjectOnOffFrame, onOffValues, call.ram, r[2].uw[0] + 0x500));
                            r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, frameObjectOnOff, call.ram, DC_FIELD(CMapParts, vtable, call.ram, r[18].uw[0]) + 0x90));
                            if (call.callGuest(8, r[25].uw[0], 0x185220))
                                return;
                        L185220:
                        }
                        else
                        {
                            r[2].ud[0] = sx((r[20].uw[0] << 2) + call.sp());
                            r[4] = r[18];
                            r[6].ud[0] = sx(DC_ELEMENT(EdPartsObjectOnOffFrame, onOffValues, call.ram, r[2].uw[0] + 0x500));
                            r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, frameObjectOnOff, call.ram, DC_FIELD(CMapParts, vtable, call.ram, r[18].uw[0]) + 0x90));
                            if (call.callGuest(8, r[25].uw[0], 0x185248))
                                return;
                        }
                    L185248:
                        r[21].ud[0] = sx(r[21].uw[0] + 0x1);
                    L18524c:
                        r[22].ud[0] = sx(((r[21].uw[0] << 2) + call.sp()) + 0x480);
                        r[5].ud[0] = sx(word(call, r[22].uw[0]));
                        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[5].uw[0])));
                        if (r[3].ud[0] == 0)
                            break;
                        if (call.checkpoint(32, 0x185180))
                            return;
                    }
                }
            }
            r[19].ud[0] = sx(r[19].uw[0] + 0x1);
        L18526c:
            r[3].ud[0] = sd(r[19].ud[0]) < 6 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1850f4))
                return;
        }
    out:
        call.close(0x510, saves);
    }
    DC_RESUMES(0x1850a0, 0x185128, 0x185174, 0x1851b8, 0x1851dc, 0x185220, 0x185248, 0x185180, 0x1850f4);

    // EdInitVillagerControl(): a leaf (no calls).
    DC_ROUTINE(0x1852b0, "EdInitVillagerControl__Fv", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x1852bc: goto L1852bc;
        default: break;
        }
        r[5] = {};
        goto L185300;
        for (;;)
        {
        L1852bc:
            r[6].ud[0] = sx(((r[5].uw[0] << 1) + r[5].uw[0]) << 2);
            r[3].ud[0] = 0x1d40000;
            r[3].ud[0] = sx(0x1d3cb60u + r[6].uw[0]);
            DC_MEMBER(VillagerAppear, state, call.ram, r[3].uw[0]) = 0;
            r[4].ud[0] = sx(0xffffffff);
            r[3].ud[0] = 0x1d40000;
            r[3].ud[0] = sx(0x1d3cb68u + r[6].uw[0]);
            DC_MEMBER(VillagerAppear, moveTo, call.ram, r[3].uw[0]) = r[4].uw[0];
            r[3].ud[0] = 0x1d40000;
            r[3].ud[0] = sx(0x1d3cb64u + r[6].uw[0]);
            DC_MEMBER(VillagerAppear, priority, call.ram, r[3].uw[0]) = r[4].uw[0];
            r[5].ud[0] = sx(r[5].uw[0] + 0x1);
        L185300:
            r[3].ud[0] = sd(r[5].ud[0]) < 16 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1852bc))
                return;
        }
        return;
    }
    DC_RESUMES(0x1852b0, 0x1852bc);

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
    DC_ROUTINE(0x1854c0, "EdInitVillagerTable__FfP13EDIT_MAP_INFO", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {18, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1854fc: goto L1854fc;
        case 0x1854ec: goto L1854ec;
        default: break;
        }
        call.open(0x50, saves);
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        f[20] = f[12];
        r[17] = r[4];
        r[16] = {};
        goto L185528;
        for (;;)
        {
        L1854ec:
            r[18].ud[0] = sx(r[16].uw[0] << 2);
            f[12] = f[20];
            if (call.callGuest(8, 0x187e60, 0x1854fc)) // EdGetTime
                return;
        L1854fc:
            r[1].ud[0] = sx((r[18].uw[0] + ((r[2].uw[0] << 6) + r[17].uw[0])) + 0x20000u);
            r[4].ud[0] = sx(DC_ELEMENT(EditMapInfo, timeTables, call.ram, r[1].uw[0] - 0x7300));
            r[3].ud[0] = 0x1d40000;
            r[3].ud[0] = sx(0x1d3cb00u + r[18].uw[0]);
            DC_ELEMENT(VillagerControl, table, call.ram, r[3].uw[0]) = r[4].uw[0];
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L185528:
            r[3].ud[0] = sd(r[16].ud[0]) < 10 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1854ec))
                return;
        }
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x1854c0, 0x1854fc, 0x1854ec);

    // EdVillagerAppearOut(int, int): a leaf (no calls).
    DC_ROUTINE(0x185560, "EdVillagerAppearOut__Fii", leaf, v0)
    {
        auto &r = call.ctx->r;
        if (sd(r[4].ud[0]) < 0)
            goto L185574;
        r[3].ud[0] = sd(r[4].ud[0]) < 16 ? 1 : 0;
        if (r[3].ud[0] == 0)
        {
        L185574:
        }
        else
        {
            r[6].ud[0] = sx(((r[4].uw[0] << 1) + r[4].uw[0]) << 2);
            r[3].ud[0] = 0x1d40000;
            r[7].ud[0] = sx(0x1d3cb64u + r[6].uw[0]);
            r[3].ud[0] = sx(DC_MEMBER(VillagerAppear, priority, call.ram, r[7].uw[0]));
            r[1].ud[0] = sd(r[5].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[4].ud[0] = 2;
                r[3].ud[0] = 0x1d40000;
                r[3].ud[0] = sx(0x1d3cb60u + r[6].uw[0]);
                DC_MEMBER(VillagerAppear, state, call.ram, r[3].uw[0]) = r[4].uw[0];
                DC_MEMBER(VillagerAppear, priority, call.ram, r[7].uw[0]) = r[5].uw[0];
            }
        }
        return;
    }

    // EdVillagerAppearIn(int, int): a leaf (no calls).
    DC_ROUTINE(0x1855d0, "EdVillagerAppearIn__Fii", leaf, v0)
    {
        auto &r = call.ctx->r;
        if (sd(r[4].ud[0]) < 0)
            goto L1855e4;
        r[3].ud[0] = sd(r[4].ud[0]) < 16 ? 1 : 0;
        if (r[3].ud[0] == 0)
        {
        L1855e4:
        }
        else
        {
            r[6].ud[0] = sx(((r[4].uw[0] << 1) + r[4].uw[0]) << 2);
            r[3].ud[0] = 0x1d40000;
            r[7].ud[0] = sx(0x1d3cb64u + r[6].uw[0]);
            r[3].ud[0] = sx(DC_MEMBER(VillagerAppear, priority, call.ram, r[7].uw[0]));
            r[1].ud[0] = sd(r[5].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[4].ud[0] = 1;
                r[3].ud[0] = 0x1d40000;
                r[3].ud[0] = sx(0x1d3cb60u + r[6].uw[0]);
                DC_MEMBER(VillagerAppear, state, call.ram, r[3].uw[0]) = r[4].uw[0];
                DC_MEMBER(VillagerAppear, priority, call.ram, r[7].uw[0]) = r[5].uw[0];
            }
        }
        return;
    }

    // EdVillagerAppearOff(int, int): a leaf (no calls).
    DC_ROUTINE(0x185640, "EdVillagerAppearOff__Fii", leaf, v0)
    {
        auto &r = call.ctx->r;
        if (sd(r[4].ud[0]) < 0)
            goto L185654;
        r[3].ud[0] = sd(r[4].ud[0]) < 16 ? 1 : 0;
        if (r[3].ud[0] == 0)
        {
        L185654:
        }
        else
        {
            r[6].ud[0] = sx(((r[4].uw[0] << 1) + r[4].uw[0]) << 2);
            r[3].ud[0] = 0x1d40000;
            r[7].ud[0] = sx(0x1d3cb64u + r[6].uw[0]);
            r[3].ud[0] = sx(DC_MEMBER(VillagerAppear, priority, call.ram, r[7].uw[0]));
            r[1].ud[0] = sd(r[5].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[4].ud[0] = 3;
                r[3].ud[0] = 0x1d40000;
                r[3].ud[0] = sx(0x1d3cb60u + r[6].uw[0]);
                DC_MEMBER(VillagerAppear, state, call.ram, r[3].uw[0]) = r[4].uw[0];
                DC_MEMBER(VillagerAppear, priority, call.ram, r[7].uw[0]) = r[5].uw[0];
            }
        }
        return;
    }

    // EdVillagerAppearOn(int, int): a leaf (no calls).
    DC_ROUTINE(0x1856b0, "EdVillagerAppearOn__Fii", leaf, v0)
    {
        auto &r = call.ctx->r;
        if (sd(r[4].ud[0]) < 0)
            goto L1856c4;
        r[3].ud[0] = sd(r[4].ud[0]) < 16 ? 1 : 0;
        if (r[3].ud[0] == 0)
        {
        L1856c4:
        }
        else
        {
            r[6].ud[0] = sx(((r[4].uw[0] << 1) + r[4].uw[0]) << 2);
            r[3].ud[0] = 0x1d40000;
            r[7].ud[0] = sx(0x1d3cb64u + r[6].uw[0]);
            r[3].ud[0] = sx(DC_MEMBER(VillagerAppear, priority, call.ram, r[7].uw[0]));
            r[1].ud[0] = sd(r[5].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[4].ud[0] = 4;
                r[3].ud[0] = 0x1d40000;
                r[3].ud[0] = sx(0x1d3cb60u + r[6].uw[0]);
                DC_MEMBER(VillagerAppear, state, call.ram, r[3].uw[0]) = r[4].uw[0];
                DC_MEMBER(VillagerAppear, priority, call.ram, r[7].uw[0]) = r[5].uw[0];
            }
        }
        return;
    }

    // BtSet3DCellModel(float *, CTexture *, float, int, int, int, int, int): it calls MGRotTransPers3DSprite,
    // set3DSprite.
    DC_ROUTINE(0x1b27f0, "BtSet3DCellModel__FPfP8CTexturefiiiii", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {21, 0x50}, {20, 0x40}, {19, 0x30},
                                                                    {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1b285c: goto L1b285c;
        case 0x1b28d0: goto L1b28d0;
        default: break;
        }
        call.open(0xc0, saves);
        r[3] = r[4];
        r[21] = r[5];
        r[20] = r[6];
        r[19] = r[7];
        r[18] = r[8];
        r[17] = r[9];
        r[16] = r[10];
        word(call, r[4].uw[0] + 0xc) = 0x3f800000;
        r[2].ud[0] = 0x40000000;
        f[0] = r[2].uw[0];
        f[13] = bozo::fdiv(call.ctx, f[12], f[0]);
        r[4].ud[0] = sx(call.sp() + 0x70);
        r[5].ud[0] = sx(call.sp() + 0xa0);
        r[6] = r[3];
        r[7] = {};
        if (call.callGuest(8, 0x12e740, 0x1b285c)) // MGRotTransPers3DSprite
            return;
    L1b285c:
        r[3].ud[0] = 1;
        if (r[2].ud[0] == r[3].ud[0])
        {
            DC_MEMBER(IntVector, x, call.ram, call.sp() + 0x80) = DC_MEMBER(IntVector, x, call.ram, call.sp() + 0xa0);
            DC_MEMBER(IntVector, y, call.ram, call.sp() + 0x84) = DC_MEMBER(IntVector, y, call.ram, call.sp() + 0x74);
            DC_MEMBER(IntVector, z, call.ram, call.sp() + 0x88) = DC_MEMBER(IntVector, z, call.ram, call.sp() + 0x78);
            DC_MEMBER(IntVector, x, call.ram, call.sp() + 0x90) = DC_MEMBER(IntVector, x, call.ram, call.sp() + 0x70);
            DC_MEMBER(IntVector, y, call.ram, call.sp() + 0x94) = DC_MEMBER(IntVector, y, call.ram, call.sp() + 0xa4);
            r[2].ud[0] = sx(DC_MEMBER(IntVector, z, call.ram, call.sp() + 0xa8));
            DC_MEMBER(IntVector, z, call.ram, call.sp() + 0x98) = r[2].uw[0];
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xb0) = r[20].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xb4) = r[19].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xb8) = r[18].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xbc) = r[17].uw[0];
            r[11].ud[0] = r[16].ud[0] & 0xff;
            r[4].ud[0] = 0;
            r[5] = r[21];
            r[6].ud[0] = sx(call.sp() + 0xb0);
            r[7].ud[0] = sx(call.sp() + 0x70);
            r[8].ud[0] = sx(call.sp() + 0x80);
            r[9].ud[0] = sx(call.sp() + 0x90);
            r[10].ud[0] = sx(call.sp() + 0xa0);
            if (call.callGuest(8, 0x15d470, 0x1b28d0)) // set3DSprite
                return;
        }
    L1b28d0:
    out:
        call.close(0xc0, saves);
    }
    DC_RESUMES(0x1b27f0, 0x1b285c, 0x1b28d0);

    // CHealEffect::Set(float *): it calls sceVu0CopyVector, rand.
    DC_ROUTINE(0x1b2900, "Set__11CHealEffectFPf", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1b2920: goto L1b2920;
        case 0x1b293c: goto L1b293c;
        case 0x1b298c: goto L1b298c;
        case 0x1b29c8: goto L1b29c8;
        case 0x1b2a0c: goto L1b2a0c;
        case 0x1b2a4c: goto L1b2a4c;
        case 0x1b2a84: goto L1b2a84;
        case 0x1b2934: goto L1b2934;
        default: break;
        }
        call.open(0x40, saves);
        r[18] = r[4];
        if (call.callGuest(8, 0x121830, 0x1b2920)) // sceVu0CopyVector
            return;
    L1b2920:
        r[3].ud[0] = 1;
        DC_FIELD(CHealEffect, active, call.ram, r[18].uw[0]) = r[3].uw[0];
        r[16] = {};
        goto L1b2ad0;
        for (;;)
        {
        L1b2934:
            if (call.callGuest(8, 0x1046f8, 0x1b293c)) // rand
                return;
        L1b293c:
            f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
            f[1] = bozo::fdiv(call.ctx, bozo::fmul(call.ctx, 0x40c00000u, f[1]), 0x4f000000u);
            f[0] = bozo::fadd(call.ctx, 0x40400000u, f[1]);
            r[17].ud[0] = sx(r[16].uw[0] << 2);
            r[2].ud[0] = sx(r[17].uw[0] + r[18].uw[0]);
            DC_ELEMENT(CHealEffect, radii, call.ram, r[2].uw[0] + 0x310) = f[0];
            if (call.callGuest(8, 0x1046f8, 0x1b298c)) // rand
                return;
        L1b298c:
            f[1] = bozo::fmul(call.ctx, gpWord(call, -0x7ad0), bozo::ps2f::fromInt(r[2].uw[0]));
            f[1] = bozo::fdiv(call.ctx, f[1], 0x4f000000u);
            f[0] = bozo::fsub(call.ctx, f[1], gpWord(call, -0x7f50));
            r[2].ud[0] = sx(r[17].uw[0] + r[18].uw[0]);
            DC_ELEMENT(CHealEffect, angles, call.ram, r[2].uw[0] + 0x210) = f[0];
            if (call.callGuest(8, 0x1046f8, 0x1b29c8)) // rand
                return;
        L1b29c8:
            f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
            f[1] = bozo::fdiv(call.ctx, bozo::fmul(call.ctx, 0x40a00000u, f[1]), 0x4f000000u);
            f[0] = bozo::fmul(call.ctx, gpWord(call, -0x7ac0), f[1]);
            r[2].ud[0] = sx(r[17].uw[0] + r[18].uw[0]);
            DC_ELEMENT(CHealEffect, spins, call.ram, r[2].uw[0] + 0x290) = f[0];
            if (call.callGuest(8, 0x1046f8, 0x1b2a0c)) // rand
                return;
        L1b2a0c:
            f[1] = bozo::fmul(call.ctx, gpWord(call, -0x7abc), bozo::ps2f::fromInt(r[2].uw[0]));
            f[1] = bozo::fdiv(call.ctx, f[1], 0x4f000000u);
            f[0] = bozo::fadd(call.ctx, gpWord(call, -0x7c94), f[1]);
            r[2].ud[0] = sx(r[17].uw[0] + r[18].uw[0]);
            DC_ELEMENT(CHealEffect, sizes, call.ram, r[2].uw[0] + 0x490) = f[0];
            DC_ELEMENT(CHealEffect, alphas, call.ram, r[2].uw[0] + 0x390) = 0;
            if (call.callGuest(8, 0x1046f8, 0x1b2a4c)) // rand
                return;
        L1b2a4c:
            f[1] = bozo::fmul(call.ctx, gpWord(call, -0x7f80), bozo::ps2f::fromInt(r[2].uw[0]));
            f[0] = bozo::fdiv(call.ctx, f[1], 0x4f000000u);
            r[2].ud[0] = sx(r[17].uw[0] + r[18].uw[0]);
            DC_ELEMENT(CHealEffect, phases, call.ram, r[2].uw[0] + 0x410) = f[0];
            DC_ELEMENT(CHealEffect, phases, call.ram, r[2].uw[0] + 0x410) = 0;
            if (call.callGuest(8, 0x1046f8, 0x1b2a84)) // rand
                return;
        L1b2a84:
            f[1] = bozo::fdiv(call.ctx, bozo::fmul(call.ctx, 0x41200000u, bozo::ps2f::fromInt(r[2].uw[0])), 0x4f000000u);
            f[0] = bozo::fadd(call.ctx, 0x40000000u, f[1]);
            r[3].ud[0] = sx((r[16].uw[0] << 4) + r[18].uw[0]);
            DC_MEMBER(FVector, y, call.ram, r[3].uw[0] + 0x14) = f[0];
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1b2ad0:
            r[3].ud[0] = sd(r[16].ud[0]) < 32 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1b2934))
                return;
        }
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x1b2900, 0x1b2920, 0x1b293c, 0x1b298c, 0x1b29c8, 0x1b2a0c, 0x1b2a4c, 0x1b2a84, 0x1b2934);
}
