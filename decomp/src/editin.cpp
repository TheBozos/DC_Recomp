// An interior's set-up (EditInInit, the town editor's inside view): the fog, the interior's info cleared and named,
// play time counting, its script loaded, its ten villagers initialised, its textures, the background read's info file
// (GetReadBGFile 1, copied into the data allocator and parsed by LoadInfo), its data and characters, the render info,
// lights, ambient and background colour from the info, the player reset through its virtual calls and placed at the map
// jump's position, a door's closing sound at the player, the camera's follow off, the event parameters, the work
// buffer, the frame image's save, the menus and the sound sources. The camera box's frame it clears left guest RAM for
// the native world (world.h: interiorCameraFrame; SetCameraPos is its other user), and with GotoInterior and the
// interior's MoveCamera, which are their only other users, the camera's distance, the event to run on arrival and
// whether the way in was a door (world.h: interiorCameraDistance, interiorEvent, interiorThroughDoor). LoadData loads
// an interior's map info, parts, effects, event points, motion parts and water; the entrance it reads and the effect
// count it sets left too (world.h: interiorEntrance, mapEffectCount; GotoInterior, MainDraw and LoadInfo their other
// users). MainDraw draws an interior's frame; its two unused function statics are native too (world.h:
// interiorMainDrawStatic).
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
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }

        // The interior's gp words (0x2A97F0 + off).
        constexpr int16_t kDoor = -0x6fc8;
        constexpr uint32_t kAllocator = 0x1d1b350; // CDataAlloc2<1>: base +0, used blocks +8, size +0xC, ...
        constexpr uint32_t kVillagers = 0x1d25b90, kVillagerSize = 0x14a0,
                           kFollow = 0x1d53ab0, kWorkUsed = 0x1d1b3c8;
        // A virtual call on the player: r25 its slot at vtable (+0xA0) + slot, the call made through it.
        bool virtualCall(const Call &call, uint32_t slot, uint32_t ret)
        {
            auto &r = call.ctx->r;
            r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
            r[25].ud[0] = sx(word(call, r[25].uw[0] + slot));
            return call.callGuest(8, r[25].uw[0], ret);
        }
    }

    // int EditInInit(float scale, char *name): 0. s0 name, then the villager and the background file; s1 the
    // villager's offset, then the file's copy; f20 scale (saved at sp + 0).
    DC_ROUTINE(0x19be30, "EditInInit__FfPc", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x19be90: goto fog;
        case 0x19bea4: goto cleared;
        case 0x19bec0: goto named;
        case 0x19becc: goto counting;
        case 0x19bed8: goto script;
        case 0x19bef4: goto third;
        case 0x19bf08: goto villager;
        case 0x19bf30: goto initialised;
        case 0x19bf5c: goto textures;
        case 0x19bf68: goto file;
        case 0x19bf90: goto allocated;
        case 0x19bfa8: goto copied;
        case 0x19bfb8: goto info;
        case 0x19bfc0: goto data;
        case 0x19c00c: goto printed;
        case 0x19c014: goto charas;
        case 0x19c03c: goto render;
        case 0x19c050: goto light;
        case 0x19c060: goto ambient;
        case 0x19c070: goto colour;
        case 0x19c0b0: goto faded;
        case 0x19c0cc: goto fadeIn;
        case 0x19c100: goto placed;
        case 0x19c124: goto moved;
        case 0x19c130: goto jumped;
        case 0x19c148: goto turned;
        case 0x19c180: goto position;
        case 0x19c1a8: goto heard;
        case 0x19c1c0: goto again;
        case 0x19c1d0: goto door;
        case 0x19c1d8: goto moveInit;
        case 0x19c1f0: goto follow;
        case 0x19c240: goto events;
        case 0x19c248: goto work;
        case 0x19c26c: goto workPrinted;
        case 0x19c274: goto frameImage;
        case 0x19c280: goto menus;
        case 0x19c288: goto out;
        default: break;
        }
        call.open(0x60, saves);
        word(call, call.sp()) = f[20];
        f[20] = f[12];
        r[16] = r[4];
        r[2].ud[0] = 0x2710;
        f[0] = r[2].uw[0];
        f[12] = bozo::ps2f::fromInt(f[0]); // fog 10000 .. 50000, colour (0, 0, 0), 255, 255
        r[2].ud[0] = 0xc350;
        f[0] = r[2].uw[0];
        f[13] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = 0x437f0000;
        f[14] = r[2].uw[0];
        f[15] = f[14];
        r[4] = {};
        r[5] = {};
        r[6] = {};
        if (call.callGuest(8, 0x12e010, 0x19be90)) // MGSetFogParm
            return;
    fog:
        r[4].ud[0] = sx(world().interiorInfo);
        r[5] = {};
        r[6].ud[0] = 0x44c0;
        if (call.callGuest(8, 0x103568, 0x19bea4)) // memset
            return;
    cleared:
        r[3].ud[0] = 0x44480000; // 800.0
        r[2].ud[0] = sx(world().interiorInfo);
        DC_FIELD(InteriorInfo, projection, call.ram, r[2].uw[0]) = r[3].uw[0];
        r[4].ud[0] = sx(world().interiorInfo);
        r[5] = r[16];
        if (call.callGuest(8, 0x105568, 0x19bec0)) // strcpy
            return;
    named:
        r[4].ud[0] = 1;
        if (call.callGuest(8, 0x140f20, 0x19becc)) // PlayTimeCountFlag
            return;
    counting:
        world().simpleEvent = 0;
        if (call.callGuest(8, 0x19b9a0, 0x19bed8)) // LoadScript
            return;
    script:
        world().interiorScale = f[20];
        r[2].ud[0] = 0x40400000;
        f[0] = 0x40400000;
        f[12] = bozo::fdiv(call.ctx, f[20], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x19bef4)) // fptosi(scale / 3), unused
            return;
    third:
        r[1].ud[0] = 0x1d20000;
        edNPCBuffer(call.ram).used = 0;
        r[16] = {};
        for (;;)
        {
            r[2].ud[0] = sd(r[16].ud[0]) < 10 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x19bf08))
                return;
        villager:
            r[2].ud[0] = sx(r[16].uw[0] << 5);
            r[3].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[17].ud[0] = sx(r[2].uw[0] << 5);
            r[2].ud[0] = sx(kVillagers);
            r[4].ud[0] = sx(kVillagers + r[17].uw[0]);
            if (call.callGuest(8, 0x1569e0, 0x19bf30)) // CNPCharacter::Initialize
                return;
        initialised:
            r[3].ud[0] = 0x36;
            r[2].ud[0] = sx(kVillagers + 0x148c + r[17].uw[0]); // 0x1D2701C
            word(call, r[2].uw[0]) = 0x36;
            r[16].ud[0] = sx(r[16].uw[0] + 1);
        }
        static_assert(kVillagers + 0x148c == 0x1d2701c && kVillagerSize == 0x14a0);
        if (call.callGuest(8, 0x19ecb0, 0x19bf5c)) // LoadTexture
            return;
    textures:
        r[4].ud[0] = 1;
        if (call.callGuest(8, 0x13ec60, 0x19bf68)) // GetReadBGFile
            return;
    file:
        r[16] = r[2];
        if (r[16].ud[0] != 0)
        {
            r[2].ud[0] = sx(word(call, r[16].uw[0] + 0x90));
            r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 4));
            r[5].ud[0] = sx(r[2].uw[0] + 1);
            r[2].ud[0] = 0x1d20000;
            r[4].ud[0] = sx(kAllocator);
            if (call.callGuest(8, 0x1278a0, 0x19bf90)) // CDataAlloc2<1>::Alloc
                return;
        allocated:
            r[17] = r[2];
            r[6].ud[0] = sx(word(call, r[16].uw[0] + 0x90));
            r[4] = r[17];
            r[5].ud[0] = sx(word(call, r[16].uw[0] + 0x8c));
            if (call.callGuest(8, 0x1033b0, 0x19bfa8)) // memcpy
                return;
        copied:
            r[4] = r[17];
            r[5].ud[0] = sx(word(call, r[16].uw[0] + 0x90));
            if (call.callGuest(8, 0x19fb70, 0x19bfb8)) // LoadInfo
                return;
        }
    info:
        if (call.callGuest(8, 0x19eed0, 0x19bfc0)) // LoadData
            return;
    data: // the allocator's work area after its used blocks, its free blocks; printf("buffer %d\n", free)
        r[1].ud[0] = 0x1d20000;
        r[4].ud[0] = sx(edNPCBuffer(call.ram).used);
        r[3].ud[0] = sx(r[4].uw[0] << 4);
        r[2].ud[0] = sx(edNPCBuffer(call.ram).base);
        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(edNPCBuffer(call.ram).size);
        r[5].ud[0] = sx(r[2].uw[0] - r[4].uw[0]);
        edVillagerBuffer(call.ram).base = r[3].uw[0];
        edVillagerBuffer(call.ram).size = r[5].uw[0];
        edVillagerBuffer(call.ram).used = 0;
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x29b2b8; // "buffer %d\n"
        if (call.callGuest(8, 0x104698, 0x19c00c)) // printf
            return;
    printed:
        if (call.callGuest(8, 0x19eec0, 0x19c014)) // LoadChara
            return;
    charas:
        r[2].ud[0] = 0x40a00000;
        f[13] = 0x40a00000; // 5.0
        r[3].ud[0] = sx(world().interiorInfo);
        r[2].ud[0] = 0xffff;
        f[0] = 0xffff;
        f[14] = bozo::ps2f::fromInt(f[0]);
        f[12] = DC_FIELD(InteriorInfo, projection, call.ram, r[3].uw[0]);
        if (call.callGuest(8, 0x12d6e0, 0x19c03c)) // MGSetRenderInfo
            return;
    render:
        r[2].ud[0] = sx(world().interiorInfo);
        r[4].ud[0] = sx(r[2].uw[0] + 0x4e0);
        r[5].ud[0] = sx(r[2].uw[0] + 0x520);
        if (call.callGuest(8, 0x12dc20, 0x19c050)) // MGSetPLight
            return;
    light:
        r[2].ud[0] = sx(world().interiorInfo);
        r[4].ud[0] = sx(r[2].uw[0] + 0x4d0);
        if (call.callGuest(8, 0x12dd00, 0x19c060)) // MGSetAmbient
            return;
    ambient:
        r[2].ud[0] = sx(world().interiorInfo);
        r[4].ud[0] = sx(r[2].uw[0] + 0x560);
        if (call.callGuest(8, 0x12e210, 0x19c070)) // MGSetBGColor
            return;
    colour:
        r[1].ud[0] = 0x1d20000;
        r[2].ud[0] = sx(world().edExchangeInfo.chara);
        world().interiorChara = r[2].uw[0];
        r[2].ud[0] = 1;
        w.interiorCameraDistance = 1;
        r[4].ud[0] = sx(world().interiorChara);
        if (r[4].ud[0] != 0)
        {
            f[13] = 0;
            f[12] = f[13];
            f[14] = f[13];
            if (virtualCall(call, 0x18, 0x19c0b0))
                return;
        }
    faded:
        f[12] = 0;
        f[13] = f[12];
        f[14] = f[12];
        r[4].ud[0] = 0x40;
        if (call.callGuest(8, 0x189710, 0x19c0cc)) // EdFadeIn
            return;
    fadeIn:
        world().interiorDoorWord = 0;
        world().interiorGameMode = 0;
        r[2].ud[0] = sx(world().interiorChara);
        DC_FIELD(CMainChara, clothWind, call.ram, r[2].uw[0]) = 0;
        f[12] = 0;
        f[13] = f[12];
        f[14] = f[12];
        r[4].ud[0] = sx(world().interiorChara);
        if (virtualCall(call, 0x18, 0x19c100))
            return;
    placed:
        f[12] = 0;
        f[13] = f[12];
        f[14] = f[12];
        r[4].ud[0] = sx(world().interiorChara);
        if (virtualCall(call, 0x30, 0x19c124))
            return;
    moved:
        r[4].ud[0] = sx(world().interiorChara);
        if (call.callGuest(8, 0x19e2f0, 0x19c130)) // GetMapJumpPos
            return;
    jumped:
        r[4].ud[0] = sx(world().interiorChara);
        r[5].ud[0] = ~0ull;
        if (virtualCall(call, 0x94, 0x19c148))
            return;
    turned:
        r[2].ud[0] = sx(gpWord(call, kDoor));
        if (sd(r[2].ud[0]) >= 0) // a door: its closing sound at the player, 10 lower
        {
            r[2].ud[0] = 0x26a640;
            r[3].ud[0] = sx(call.sp() + 0x50);
            lq(call.ram, r[2].uw[0], &r[2]);
            sq(call.ram, r[3].uw[0], &r[2]);
            r[4].ud[0] = sx(world().interiorChara);
            r[5].ud[0] = sx(call.sp() + 0x40);
            if (virtualCall(call, 0xa0, 0x19c180))
                return;
        position:
            f[1] = word(call, call.sp() + 0x48);
            r[2].ud[0] = 0x41200000;
            f[0] = 0x41200000;
            f[0] = bozo::fsub(call.ctx, f[1], f[0]);
            word(call, call.sp() + 0x48) = f[0];
            r[4].ud[0] = sx(call.sp() + 0x40);
            r[5].ud[0] = sx(call.sp() + 0x50);
            if (call.callGuest(8, 0x159740, 0x19c1a8)) // SndSetCamera
                return;
        heard:
            r[4].ud[0] = sx(world().interiorChara);
            r[5].ud[0] = sx(call.sp() + 0x40);
            if (virtualCall(call, 0xa0, 0x19c1c0))
                return;
        again:
            r[4].ud[0] = sx(gpWord(call, kDoor));
            r[5].ud[0] = sx(call.sp() + 0x40);
            if (call.callGuest(8, 0x172160, 0x19c1d0)) // EdDoorCloseSe
                return;
        }
    door:
        if (call.callGuest(8, 0x169fd0, 0x19c1d8)) // EdMoveCharaInit
            return;
    moveInit:
        w.interiorCameraFrame = 0;
        world().interiorMapWord = 0;
        r[2].ud[0] = 0x1d50000;
        r[4].ud[0] = kFollow;
        if (call.callGuest(8, 0x124b10, 0x19c1f0)) // CCameraFollow::FollowOff
            return;
    follow:
        r[2].ud[0] = 0x1d50000;
        r[2].ud[0] = kFollow;
        world().interiorCamera = kFollow;
        r[2].ud[0] = sx(static_cast<uint32_t>(w.interiorEvent));
        world().interiorStartEvent = r[2].uw[0];
        r[2].ud[0] = ~0ull;
        world().interiorSystemEvent = r[2].uw[0];
        world().interiorEvents[0] = 0;
        world().interiorEvents[1] = 0;
        world().interiorEvents[2] = 0;
        world().interiorEvents[3] = 0;
        r[2].ud[0] = sx(world().interiorPartsNum);
        r[1].ud[0] = 0x1d40000;
        edEventInfo(call.ram).interiorPartsCount = r[2].uw[0];
        r[2].ud[0] = 0x1d50000;
        r[2].ud[0] = 0x1d4d5f0;
        edEventInfo(call.ram).interiorParts = 0x1d4d5f0;
        if (call.callGuest(8, 0x197220, 0x19c240)) // EdInitEventParam
            return;
    events:
        if (call.callGuest(8, 0x19bda0, 0x19c248)) // InitWorkBuffer
            return;
    work: // printf("buffer %d\n", the work buffer's end - its start)
        r[1].ud[0] = 0x1d20000;
        r[3].ud[0] = sx(word(call, kWorkUsed + 4));
        r[2].ud[0] = sx(word(call, kWorkUsed));
        r[5].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x29b2b8;
        if (call.callGuest(8, 0x104698, 0x19c26c)) // printf
            return;
    workPrinted:
        if (call.callGuest(8, 0x173ed0, 0x19c274)) // EdSaveFrameImageInit
            return;
    frameImage:
        r[4].ud[0] = ~0ull;
        if (call.callGuest(8, 0x172cd0, 0x19c280)) // EdInitMenu
            return;
    menus:
        if (call.callGuest(8, 0x171800, 0x19c288)) // EdInitSoundSrc
            return;
    out:
        r[2] = {};
        f[20] = word(call, call.sp());
        call.close(0x60, saves);
    }
    DC_RESUMES(0x19be30, 0x19be90, 0x19bea4, 0x19bec0, 0x19becc, 0x19bed8, 0x19bef4, 0x19bf08, 0x19bf30, 0x19bf5c,
               0x19bf68, 0x19bf90, 0x19bfa8, 0x19bfb8, 0x19bfc0, 0x19c00c, 0x19c014, 0x19c03c, 0x19c050, 0x19c060,
               0x19c070, 0x19c0b0, 0x19c0cc, 0x19c100, 0x19c124, 0x19c130, 0x19c148, 0x19c180, 0x19c1a8, 0x19c1c0,
               0x19c1d0, 0x19c1d8, 0x19c1f0, 0x19c240, 0x19c248, 0x19c26c, 0x19c274, 0x19c280, 0x19c288);

    // void MoveCamera(CCameraFollow *follow), the interior's: the right stick turns the camera (its x by a step) and
    // raises it (its y, the height kept above 30), buttons 8 and 4 turn it by fixed steps, and button 0x10 steps its
    // distance through 20, 60 and 100 (the table at 0x26A690). s0 follow; f20 the stick's x (saved at sp + 0).
    DC_ROUTINE(0x19e080, "MoveCamera__FP13CCameraFollow", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        constexpr uint32_t kPad = 0x1cbc540, kAddAngle = 0x124b50, kOn = 0x12b810;
        constexpr uint32_t kDistances = 0x26a690;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x19e0a4: goto rx;
        case 0x19e0b8: goto ry;
        case 0x19e0c8: goto raised;
        case 0x19e0d4: goto height;
        case 0x19e0fc: goto clamped;
        case 0x19e114: goto turned;
        case 0x19e128: goto on8;
        case 0x19e140: goto step8;
        case 0x19e154: goto on4;
        case 0x19e16c: goto step4;
        case 0x19e190: goto distance;
        case 0x19e1a4: goto down;
        default: break;
        }
        call.open(0x30, saves);
        word(call, call.sp()) = f[20];
        r[16] = r[4];
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = kPad;
        if (call.callGuest(8, 0x12b690, 0x19e0a4)) // CGamePad::GetRXf
            return;
    rx:
        f[20] = f[0];
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = kPad;
        if (call.callGuest(8, 0x12b6d0, 0x19e0b8)) // CGamePad::GetRYf
            return;
    ry:
        f[12] = f[0] ^ 0x80000000u;
        r[4] = r[16];
        if (call.callGuest(8, 0x124bd0, 0x19e0c8)) // CCameraFollow::AddHeight(-ry)
            return;
    raised:
        r[4] = r[16];
        if (call.callGuest(8, 0x124bc0, 0x19e0d4)) // CCameraFollow::GetHeight
            return;
    height:
        r[2].ud[0] = 0x41f00000;
        f[12] = 0x41f00000; // 30
        call.leaveCondition(bozo::ps2f::le(f[0], f[12]));
        if (!bozo::ps2f::le(f[0], f[12]))
        {
            r[4] = r[16];
            if (call.callGuest(8, 0x124bb0, 0x19e0fc)) // CCameraFollow::SetHeight(30)
                return;
        }
    clamped:
        f[1] = f[20] ^ 0x80000000u;
        f[0] = gpWord(call, -0x7dfc);
        f[12] = bozo::fmul(call.ctx, f[0], f[1]);
        r[4] = r[16];
        if (call.callGuest(8, kAddAngle, 0x19e114))
            return;
    turned:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = kPad;
        r[5].ud[0] = 8;
        if (call.callGuest(8, kOn, 0x19e128))
            return;
    on8:
        if (r[2].ud[0] != 0)
        {
            r[4] = r[16];
            f[12] = gpWord(call, -0x7dc8);
            if (call.callGuest(8, kAddAngle, 0x19e140))
                return;
        }
    step8:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = kPad;
        r[5].ud[0] = 4;
        if (call.callGuest(8, kOn, 0x19e154))
            return;
    on4:
        if (r[2].ud[0] != 0)
        {
            r[4] = r[16];
            f[12] = gpWord(call, -0x7e88);
            if (call.callGuest(8, kAddAngle, 0x19e16c))
                return;
        }
    step4:
        r[2].ud[0] = sx(static_cast<uint32_t>(w.interiorCameraDistance));
        r[3].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(kDistances + r[3].uw[0]);
        r[4] = r[16];
        f[12] = word(call, r[2].uw[0]);
        if (call.callGuest(8, 0x124b70, 0x19e190)) // CCameraFollow::SetDistance
            return;
    distance:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = kPad;
        r[5].ud[0] = 0x10;
        if (call.callGuest(8, 0x12b870, 0x19e1a4)) // CGamePad::Down
            return;
    down:
        if (r[2].ud[0] != 0)
        {
            r[3].ud[0] = sx(static_cast<uint32_t>(w.interiorCameraDistance));
            r[3].ud[0] = sx(r[3].uw[0] + 1);
            w.interiorCameraDistance = static_cast<int32_t>(r[3].uw[0]);
        }
        r[3].ud[0] = sx(static_cast<uint32_t>(w.interiorCameraDistance));
        r[3].ud[0] = sd(r[3].ud[0]) < 3 ? 1 : 0;
        if (r[3].ud[0] == 0)
            w.interiorCameraDistance = 0;
        f[20] = word(call, call.sp());
        call.close(0x30, saves);
    }
    DC_RESUMES(0x19e080, 0x19e0a4, 0x19e0b8, 0x19e0c8, 0x19e0d4, 0x19e0fc, 0x19e114, 0x19e128, 0x19e140, 0x19e154,
               0x19e16c, 0x19e190, 0x19e1a4);

    // int GotoInterior(char *name, int entrance, int door, ED_EVENT_PARAM *event, int runEvent): 1. The interior's
    // file name for the time of day ("%sin/%s/%s%s": the town's folder, name, name, the time's suffix) and the
    // interior's name copied; through a door (door != 0, from the event): the player at its place and turned by its
    // virtual calls, opened by EdGetDoorMotion, the camera at the event's; otherwise at the place EdSearchEvent finds
    // for the name, or where the player and camera are; then the fade out (100 frames), the ten villagers' words
    // cleared and the event to run on arrival (0x80 when none). s0 the time; s1 runEvent; s2 event; s3 door;
    // s4 entrance; s5 name.
    DC_ROUTINE(0x17ede0, "GotoInterior__FPciiP14ED_EVENT_PARAMi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        constexpr uint32_t kCopyVector = 0x121830, kSetPos = 0x124290, kSetRef = 0x124350, kStep = 0x1247d0;
        constexpr uint32_t kPos = 0x1d35950, kRot = 0x1d35960, kRef = 0x1d35970, kCameraObject = 0x1d34540;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {21, 0x50}, {20, 0x40}, {19, 0x30},
                                                                    {18, 0x20}, {17, 0x10}, {16, 0}};
        // The camera's reference at the place, 14 higher.
        auto setRef = [&](uint32_t ret) {
            r[2].ud[0] = 0x41600000;
            f[1] = 0x41600000;
            r[1].ud[0] = 0x1d30000;
            f[0] = word(call, kPos + 4);
            f[13] = bozo::fadd(call.ctx, f[1], f[0]);
            r[2].ud[0] = 0x1d30000;
            r[4].ud[0] = kCameraObject;
            f[12] = word(call, kPos);
            f[14] = word(call, kPos + 8);
            return call.callGuest(8, kSetRef, ret);
        };
        auto copy = [&](uint32_t to, uint32_t from, uint32_t ret) {
            r[2].ud[0] = 0x1d30000;
            r[4].ud[0] = to;
            r[5].ud[0] = sx(from);
            return call.callGuest(8, kCopyVector, ret);
        };
        auto place = [&](uint32_t ret) { // the player's position (virtual 0x14)
            r[4].ud[0] = sx(world().edChara);
            r[2].ud[0] = 0x1d30000;
            r[5].ud[0] = kPos;
            return virtualCall(call, 0x14, ret);
        };
        auto turn = [&](uint32_t ret) { // its rotation (virtual 0x30)
            r[4].ud[0] = sx(world().edChara);
            r[1].ud[0] = 0x1d30000;
            f[12] = word(call, kRot);
            f[13] = word(call, kRot + 4);
            f[14] = word(call, kRot + 8);
            return virtualCall(call, 0x30, ret);
        };
        auto cameraAt = [&](uint32_t ret) {
            r[2].ud[0] = 0x1d30000;
            r[4].ud[0] = kCameraObject;
            r[5].ud[0] = kRef;
            return call.callGuest(8, kSetPos, ret);
        };
        switch (call.from)
        {
        case 0x17ee3c: goto time;
        case 0x17ee54: goto copied;
        case 0x17ee84: goto path;
        case 0x17eea0: goto named;
        case 0x17ef1c: goto opened;
        case 0x17ef48: goto doorPos;
        case 0x17ef5c: goto doorRot;
        case 0x17ef78: goto doorPlaced;
        case 0x17efa4: goto doorTurned;
        case 0x17efbc: goto doorMoved;
        case 0x17efd0: goto doorRef;
        case 0x17efe8: goto doorCamera;
        case 0x17f01c: goto doorRefSet;
        case 0x17f02c: goto followOff;
        case 0x17f040: goto stepped;
        case 0x17f054: goto fade;
        case 0x17f07c: goto searched;
        case 0x17f098: goto foundPos;
        case 0x17f0ac: goto foundRot;
        case 0x17f0c8: goto foundPlaced;
        case 0x17f0f4: goto foundTurned;
        case 0x17f108: goto foundRef;
        case 0x17f120: goto foundCamera;
        case 0x17f154: goto fade;
        case 0x17f174: goto herePos;
        case 0x17f18c: goto hereRot;
        case 0x17f1a0: goto hereCopied;
        case 0x17f1b4: goto hereRotCopied;
        case 0x17f1c8: goto cameraPos;
        case 0x17f1dc: goto cameraRef;
        case 0x17f1f0: goto hereRef;
        case 0x17f224: goto fade;
        case 0x17f240: goto faded;
        case 0x17f24c: goto villager;
        default: break;
        }
        call.open(0x150, saves);
        r[21] = r[4];
        r[20] = r[5];
        r[19] = r[6];
        r[18] = r[7];
        r[17] = r[8];
        r[2].ud[0] = 0x269480; // the five suffixes, copied to sp + 0x70
        r[4].ud[0] = sx(call.sp() + 0x70);
        lq(call.ram, r[2].uw[0], &r[3]);
        f[2] = word(call, r[2].uw[0] + 0x10);
        sq(call.ram, r[4].uw[0], &r[3]);
        word(call, r[4].uw[0] + 0x10) = f[2];
        f[12] = world().editNowTime;
        if (call.callGuest(8, 0x187e60, 0x17ee3c)) // EdGetTime
            return;
    time:
        r[16] = r[2];
        r[2].ud[0] = 0x1d20000;
        r[4].ud[0] = 0x1d1b500;
        r[5] = r[21];
        if (call.callGuest(8, 0x105568, 0x17ee54)) // strcpy
            return;
    copied:
        r[2].ud[0] = sx(r[16].uw[0] << 2);
        r[3].ud[0] = sx(r[2].uw[0] + call.sp());
        r[4].ud[0] = sx(call.sp() + 0x90);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29ac68; // "%sin/%s/%s%s"
        r[2].ud[0] = 0x1d20000;
        r[6].ud[0] = 0x1d1b3e0;
        r[7] = r[21];
        r[8] = r[21];
        r[9].ud[0] = sx(word(call, r[3].uw[0] + 0x70));
        if (call.callGuest(8, 0x105058, 0x17ee84)) // sprintf
            return;
    path:
        r[2].ud[0] = 0x1d30000;
        r[4].ud[0] = 0x1d35980;
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29ac78; // "%s"
        r[6].ud[0] = sx(call.sp() + 0x90);
        if (call.callGuest(8, 0x105058, 0x17eea0)) // sprintf
            return;
    named:
        w.interiorEntrance = static_cast<int32_t>(r[20].uw[0]);
        r[1].ud[0] = 0x1d20000;
        edNPCBuffer(call.ram).used = 0;
        if (r[18].ud[0] == 0)
            r[19] = {};
        world().edDoorObjects = 0;
        if (r[18].ud[0] != 0)
        {
            r[2].ud[0] = sx(word(call, r[18].uw[0] + 0x50));
            r[2].ud[0] = sx(word(call, r[2].uw[0] + 4));
            world().edDoorObjects = r[2].uw[0];
        }
        world().doorOpen = r[19].uw[0];
        r[3].ud[0] = 0xa0;
        world().edFadeFrames = 0xa0;
        r[2].ud[0] = 0xb;
        world().gameMode = 0xb; // the town's game mode: 0xB, into an interior
        r[2].ud[0] = ~0ull;
        gpWord(call, -0x6fc8) = r[2].uw[0];
        if (r[19].ud[0] != 0)
        {
            r[2].ud[0] = 1;
            w.interiorThroughDoor = 1;
            r[2].ud[0] = sx(word(call, r[18].uw[0] + 0x50));
            r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x20));
            gpWord(call, -0x6fc8) = r[2].uw[0];
            r[5].ud[0] = 0 < static_cast<int64_t>(r[19].ud[0]) ? 1 : 0;
            r[2].ud[0] = sx(word(call, r[18].uw[0] + 0x50));
            r[4].ud[0] = sx(word(call, r[2].uw[0] + 0x20));
            if (call.callGuest(8, 0x1721c0, 0x17ef1c)) // EdGetDoorMotion
                return;
        opened:
            r[3].ud[0] = sx(world().edChara);
            DC_FIELD(CMainChara, motionNo, call.ram, r[3].uw[0]) = r[2].uw[0];
            r[2].ud[0] = 6;
            DC_FIELD(CMainChara, motionFlags, call.ram, r[3].uw[0]) = 6;
            r[2].ud[0] = 0xffffffffbf800000ull;
            DC_FIELD(CMainChara, motionOverride, call.ram, r[3].uw[0]) = 0xbf800000;
            if (copy(kPos, r[18].uw[0] + 0x10, 0x17ef48))
                return;
        doorPos:
            if (copy(kRot, r[18].uw[0] + 0x30, 0x17ef5c))
                return;
        doorRot:
            if (place(0x17ef78))
                return;
        doorPlaced:
            if (turn(0x17efa4))
                return;
        doorTurned:
            r[4].ud[0] = sx(world().edChara);
            r[5].ud[0] = ~0ull;
            if (virtualCall(call, 0x94, 0x17efbc))
                return;
        doorMoved:
            if (copy(kRef, r[18].uw[0] + 0x20, 0x17efd0))
                return;
        doorRef:
            if (cameraAt(0x17efe8))
                return;
        doorCamera:
            if (setRef(0x17f01c))
                return;
        doorRefSet:
            r[2].ud[0] = 0x1d30000;
            r[4].ud[0] = kCameraObject;
            if (call.callGuest(8, 0x124b10, 0x17f02c)) // CCameraFollow::FollowOff
                return;
        followOff:
            r[2].ud[0] = 0x1d30000;
            r[4].ud[0] = kCameraObject;
            r[5].ud[0] = 0xa;
            if (call.callGuest(8, kStep, 0x17f040))
                return;
        stepped:
            r[2].ud[0] = 0x1d30000;
            r[4].ud[0] = kCameraObject;
            r[5].ud[0] = ~0ull;
            if (call.callGuest(8, kStep, 0x17f054))
                return;
            goto fade;

        }
        w.interiorThroughDoor = 0;
        world().soundOffCount = r[3].uw[0];
        r[4].ud[0] = sx(call.sp() + 0xd0);
        r[5] = r[21];
        r[6] = {};
        f[12] = world().editNowTime;
        if (call.callGuest(8, 0x184cb0, 0x17f07c)) // EdSearchEvent
            return;
    searched:
        if (r[2].ud[0] != 0)
        {
            if (copy(kPos, call.sp() + 0xe0, 0x17f098))
                return;
        foundPos:
            if (copy(kRot, call.sp() + 0x100, 0x17f0ac))
                return;
        foundRot:
            if (place(0x17f0c8))
                return;
        foundPlaced:
            if (turn(0x17f0f4))
                return;
        foundTurned:
            if (copy(kRef, call.sp() + 0xf0, 0x17f108))
                return;
        foundRef:
            if (cameraAt(0x17f120))
                return;
        foundCamera:
            if (setRef(0x17f154))
                return;
            goto fade;

        }
    // where the player and the camera are
        r[4].ud[0] = sx(world().edChara);
        r[5].ud[0] = sx(call.sp() + 0x130);
        if (virtualCall(call, 0xa0, 0x17f174))
            return;
    herePos:
        r[4].ud[0] = sx(world().edChara);
        r[5].ud[0] = sx(call.sp() + 0x140);
        if (virtualCall(call, 0x58, 0x17f18c))
            return;
    hereRot:
        if (copy(kPos, call.sp() + 0x130, 0x17f1a0))
            return;
    hereCopied:
        if (copy(kRot, call.sp() + 0x140, 0x17f1b4))
            return;
    hereRotCopied:
        r[2].ud[0] = 0x1d30000;
        r[4].ud[0] = kCameraObject;
        r[5].ud[0] = sx(call.sp() + 0x130);
        if (call.callGuest(8, 0x124670, 0x17f1c8)) // CCamera::GetPos
            return;
    cameraPos:
        r[2].ud[0] = 0x1d30000;
        r[4].ud[0] = kCameraObject;
        r[5].ud[0] = sx(call.sp() + 0x140);
        if (call.callGuest(8, 0x1246a0, 0x17f1dc)) // CCamera::GetRef
            return;
    cameraRef:
        if (copy(kRef, call.sp() + 0x130, 0x17f1f0))
            return;
    hereRef:
        if (setRef(0x17f224))
            return;

    fade:
        f[12] = 0;
        f[13] = f[12];
        f[14] = f[12];
        r[4].ud[0] = 0x64;
        if (call.callGuest(8, 0x189790, 0x17f240)) // EdFadeOut
            return;
    faded:
        r[4] = {};
        for (;;)
        {
            r[2].ud[0] = sd(r[4].ud[0]) < 10 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x17f24c))
                return;
        villager:
            r[2].ud[0] = sx(r[4].uw[0] << 5);
            r[3].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[3].ud[0] = sx(r[2].uw[0] << 5);
            r[2].ud[0] = sx(0x1d27004 + r[3].uw[0]);
            word(call, r[2].uw[0]) = 0;
            r[4].ud[0] = sx(r[4].uw[0] + 1);
        }
        w.interiorEvent = static_cast<int32_t>(r[17].uw[0]);
        if (static_cast<int64_t>(r[17].ud[0]) < 0)
        {
            r[2].ud[0] = 0x80;
            w.interiorEvent = 0x80;
        }
        r[2].ud[0] = 1;
        call.close(0x150, saves);
    }
    DC_RESUMES(0x17ede0, 0x17ee3c, 0x17ee54, 0x17ee84, 0x17eea0, 0x17ef1c, 0x17ef48, 0x17ef5c, 0x17ef78, 0x17efa4,
               0x17efbc, 0x17efd0, 0x17efe8, 0x17f01c, 0x17f02c, 0x17f040, 0x17f054, 0x17f07c, 0x17f098, 0x17f0ac,
               0x17f0c8, 0x17f0f4, 0x17f108, 0x17f120, 0x17f154, 0x17f174, 0x17f18c, 0x17f1a0, 0x17f1b4, 0x17f1c8,
               0x17f1dc, 0x17f1f0, 0x17f224, 0x17f240, 0x17f24c);

    // void MainDraw(): the interior's frame, unless paused (gp - 0x6F94): the event flag (mode 5), two words from
    // 0x1D3D4AC kept, the player's position (its virtual +0xA0), and unless the second of them is set: the texture
    // group 15 sent, its animation stepped, the map's parts drawn; the frame buffer copied into water_buff, the
    // camera's ref, the water's surface drawn with the Z buffer's test off; on the event screen (mode 4) its
    // sprites and items; the player and the ten villagers (all shown but in mode 2, the event's info on mode 4);
    // the effects stepped (not in event mode 5 with gp - 0x6F84 off) and the four characters stepped; the edit
    // effects checked and drawn, the four characters drawn (texture groups 50..53), the system cursor, the event's
    // sprites, its message windows (modes 3 and 4), the monsters' names (mode 0) or their reset, the system
    // message; two function statics (each a word cleared once, with its started byte: world.h:
    // interiorMainDrawStatic) that nothing reads; then, unless gp - 0x70BC is set, in event mode 5 or with
    // gp - 0x6F84 set, a dark box and the "pause" sprite; the fade.
    // GS use, reported plainly: the texture groups go through GetVif1Packet's packet to ReloadTexture, the frame
    // buffer copy (MGGetFBuffTex, MGMoveImage) and the Z buffer's state (MGSetGsZBUF), MGFillBox and set2DSprite
    // are GS packet calls; the port runs them natively.
    DC_ROUTINE(0x19d2d0, "MainDraw__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        constexpr uint32_t kTextures = 0x1c75870, kPacket = 0x12e280, kReload = 0x133070, kGetTexture = 0x1312d0,
                           kZbuf = 0x12eec0, kMesWin = 0x153310, kCharacters = 0x1d4f030;
        constexpr int16_t kEffectGroup = -0x6fb8;
        const auto local = [&](uint32_t off) -> uint32_t & { return word(call, call.sp() + off); };
        const auto rect = [&](uint32_t at, uint32_t x, uint32_t y, uint32_t width, uint32_t height) {
            local(at) = x;
            local(at + 4) = y;
            local(at + 8) = width;
            local(at + 0xc) = height;
        };
        const auto mode = [&] { return sx(world().interiorGameMode); };
        // CTextureManager::ReloadTexture(&textures, the packet in v0, group).
        const auto reload = [&](uint32_t group, uint32_t ret) {
            r[3].ud[0] = 0x1c70000;
            r[4].ud[0] = sx(kTextures);
            r[5] = r[2];
            r[6].ud[0] = group;
            return call.callGuest(8, kReload, ret);
        };
        const auto character = [&] {
            r[2].ud[0] = 0x11b0;
            r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], 0x11b0);
            r[2].ud[0] = 0x1d50000;
            r[2].ud[0] = sx(kCharacters);
            r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        };
        const auto mesWin = [&](uint32_t mes, uint32_t ret) {
            r[2].ud[0] = 0x1d20000;
            r[4].ud[0] = sx(mes);
            return call.callGuest(8, kMesWin, ret); // ClsMes::DrawMesWin
        };
        const auto guard = [&](uint32_t &value, uint8_t &started) {
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(started)));
            if (r[2].ud[0] == 0)
            {
                value = 0;
                r[2].ud[0] = 1;
                started = 1;
            }
        };
        switch (call.from)
        {
        case 0x19d348: goto placed;
        case 0x19d360: goto truncated;
        case 0x19d374: goto packet1;
        case 0x19d38c: goto reloaded1;
        case 0x19d3a0: goto animated;
        case 0x19d3a8: goto animSet;
        case 0x19d3c8: goto part;
        case 0x19d404: goto partDrawn;
        case 0x19d424: goto fbuff;
        case 0x19d458: goto waterBuff;
        case 0x19d480: goto moved;
        case 0x19d494: goto ref;
        case 0x19d4c0: goto zbufOff;
        case 0x19d4cc: goto water;
        case 0x19d4d8: goto zbufOn;
        case 0x19d4f0: goto backSprites;
        case 0x19d508: goto items;
        case 0x19d51c: goto viewMode;
        case 0x19d550: goto shown;
        case 0x19d5b0: goto charactersDrawn;
        case 0x19d5b8: goto packet2;
        case 0x19d5d0: goto reloaded2;
        case 0x19d608: goto effectStepped;
        case 0x19d614: goto macroStepped;
        case 0x19d624: goto groupStepped;
        case 0x19d630: goto step;
        case 0x19d64c: goto stepped;
        case 0x19d664: goto effectStepped2;
        case 0x19d684: goto effect;
        case 0x19d694: goto checked;
        case 0x19d6b0: goto effectDrawn;
        case 0x19d6d4: goto groupDrawn;
        case 0x19d6e0: goto draw;
        case 0x19d6e8: goto packet3;
        case 0x19d700: goto reloaded3;
        case 0x19d71c: goto drawn;
        case 0x19d744: goto reloaded4;
        case 0x19d758: goto cursor;
        case 0x19d770: goto sprites;
        case 0x19d7a0: goto reloaded5;
        case 0x19d7b0: goto mes1;
        case 0x19d7d0: goto mes2;
        case 0x19d7e0: goto mes3;
        case 0x19d7f4: case 0x19d808: goto names;
        case 0x19d810: goto systemStepped;
        case 0x19d818: goto systemDrawn;
        case 0x19d88c: goto packet4;
        case 0x19d8a4: goto reloaded6;
        case 0x19d8d8: goto filled;
        case 0x19d8e4: goto bilinearOff;
        case 0x19d91c: goto packet5;
        case 0x19d938: goto pauseTexture;
        case 0x19d954: goto fadeIn;
        case 0x19d95c: goto out;
        default: break;
        }
        call.open(0x120, saves);
        r[3].ud[0] = sx(w.edDrawOff);
        if (r[3].ud[0] != 0)
            goto out;
        r[3].ud[0] = mode();
        r[2].ud[0] = 5;
        if (r[3].ud[0] == r[2].ud[0])
        {
            r[2].ud[0] = 1;
            world().texAnimeStopped = 1;
        }
        else
            world().texAnimeStopped = 0;
        r[1].ud[0] = 0x1d40000;
        r[2].ud[0] = sx(edEventInfo(call.ram).drawBack);
        world().edMapFlag[0] = r[2].uw[0];
        r[2].ud[0] = sx(edEventInfo(call.ram).drawShadow);
        world().edMapFlag[1] = r[2].uw[0];
        r[4].ud[0] = sx(world().interiorChara);
        r[5].ud[0] = sx(call.sp() + 0x50);
        if (virtualCall(call, 0xa0, 0x19d348))
            return;
    placed:
        r[2].ud[0] = 0x40400000;
        f[1] = 0x40400000; // 3.0f
        f[0] = world().interiorScale;
        f[12] = bozo::fdiv(call.ctx, f[0], f[1]);
        if (call.callGuest(8, 0x1110b0, 0x19d360)) // __fixsfsi, unused
            return;
    truncated:
        r[2].ud[0] = sx(world().edMapFlag[0]);
        if (r[2].ud[0] == 0)
        {
            if (call.callGuest(8, kPacket, 0x19d374)) // GetVif1Packet
                return;
        packet1:
            if (reload(0xf, 0x19d38c))
                return;
        reloaded1:
            r[2].ud[0] = 0x1d50000;
            r[4].ud[0] = sx(0x1d4bda0);
            r[5].ud[0] = 0xf;
            if (call.callGuest(8, 0x167170, 0x19d3a0)) // CTextureAnime::TexAnime
                return;
        animated:
            if (call.callGuest(8, 0x19f9b0, 0x19d3a8)) // setTexAnim
                return;
        animSet:
            r[2].ud[0] = 0x270000;
            r[2].ud[0] = sx(0x26a650);
            r[3].ud[0] = sx(call.sp() + 0x60);
            lq(call.ram, r[2].uw[0], &r[2]);
            sq(call.ram, r[3].uw[0], &r[2]);
            r[16] = {};
            goto parts;
        part:
            r[2].ud[0] = sx(r[16].uw[0] << 3);
            r[3].ud[0] = sx(r[2].uw[0] - r[16].uw[0]);
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
            r[3].ud[0] = sx(r[2].uw[0] << 5);
            r[2].ud[0] = 0x1d50000;
            r[2].ud[0] = sx(0x1d4d5f0);
            r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            f[12] = world().interiorScale;
            r[5].ud[0] = sx(call.sp() + 0x60);
            r[6] = {};
            r[7] = {};
            r[8] = {};
            if (call.callGuest(8, 0x19b260, 0x19d404)) // CMapParts::DrawParts
                return;
        partDrawn:
            r[16].ud[0] = sx(r[16].uw[0] + 1);
        parts:
            r[2].ud[0] = sx(world().interiorPartsNum);
            r[2].ud[0] = sd(r[16].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x19d3c8))
                    return;
                goto part;
            }
        }
        r[4].ud[0] = sx(call.sp() + 0x100);
        if (call.callGuest(8, 0x12f130, 0x19d424)) // MGGetFBuffTex
            return;
    fbuff:
        rect(0x70, 0, 0, 0x280, 0xe0);
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = sx(kTextures);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = sx(0x29b310); // "water_buff"
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, kGetTexture, 0x19d458)) // CTextureManager::GetTexture
            return;
    waterBuff:
        r[6].ud[0] = sx(call.sp() + 0x108);
        r[2].ud[0] = *Ptr<uint64_t>{call.ram, r[2].uw[0] + 0x28};
        DC_FIELD(GsTex0Reg, value, call.ram, r[6].uw[0]) = r[2].ud[0];
        r[4].ud[0] = sx(call.sp() + 0x100);
        r[5].ud[0] = sx(call.sp() + 0x70);
        r[7] = {};
        r[8] = {};
        r[9] = {};
        if (call.callGuest(8, 0x12f210, 0x19d480)) // MGMoveImage
            return;
    moved:
        r[2].ud[0] = 0x1d50000;
        r[4].ud[0] = sx(kFollow);
        r[5].ud[0] = sx(call.sp() + 0x80);
        if (call.callGuest(8, 0x1246a0, 0x19d494)) // CCamera::GetRef
            return;
    ref:
        r[4].ud[0] = sx(call.sp() + 0x110);
        r[2].ud[0] = *Ptr<uint64_t>{call.ram, call.gpRelative(-0x7410)};
        DC_FIELD(GsZbufReg, value, call.ram, r[4].uw[0]) = r[2].ud[0];
        r[5].ud[0] = *Ptr<uint8_t>{call.ram, call.sp() + 0x114};
        r[3].ud[0] = 1;
        r[2].ud[0] = sx(0xfffffffe);
        r[2].ud[0] = r[5].ud[0] & r[2].ud[0];
        r[2].ud[0] |= r[3].ud[0];
        *Ptr<uint8_t>{call.ram, call.sp() + 0x114} = static_cast<uint8_t>(r[2].uw[0]);
        if (call.callGuest(8, kZbuf, 0x19d4c0)) // MGSetGsZBUF
            return;
    zbufOff:
        r[4].ud[0] = sx(world().interiorCamera);
        if (call.callGuest(8, 0x19d980, 0x19d4cc)) // DrawWaterSurface
            return;
    water:
        r[4].ud[0] = sx(call.gpRelative(-0x7410));
        if (call.callGuest(8, kZbuf, 0x19d4d8))
            return;
    zbufOn:
        r[3].ud[0] = mode();
        r[2].ud[0] = 4;
        if (r[3].ud[0] == r[2].ud[0])
        {
            if (call.callGuest(8, 0x198c70, 0x19d4f0)) // EdEventBackSpriteDraw
                return;
        }
    backSprites:
        r[3].ud[0] = mode();
        r[2].ud[0] = 4;
        if (r[3].ud[0] == r[2].ud[0])
        {
            if (call.callGuest(8, 0x173380, 0x19d508)) // EdDrawItem
                return;
        }
    items:
        r[17] = {};
        r[18].ud[0] = 3;
        r[19].ud[0] = sx(call.sp() + 0x90);
        if (call.callGuest(8, 0x16a120, 0x19d51c)) // EdCheckViewMode
            return;
    viewMode:
        if (r[2].ud[0] != 0)
            r[18] = {};
        r[4].ud[0] = mode();
        r[2].ud[0] = 2;
        if (r[4].ud[0] == r[2].ud[0])
        {
            r[19] = {};
        }
        else
        {
            r[16] = {};
            goto shownTest;
        shown:
            r[3].ud[0] = 3;
            r[2].ud[0] = sx((r[16].uw[0] << 2) + call.sp());
            word(call, r[2].uw[0] + 0x90) = 3;
            r[16].ud[0] = sx(r[16].uw[0] + 1);
        shownTest:
            r[2].ud[0] = sd(r[16].ud[0]) < 10 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x19d550))
                    return;
                goto shown;
            }
        }
        r[2].ud[0] = 4;
        if (r[4].ud[0] == r[2].ud[0])
        {
            r[2].ud[0] = 0x1d40000;
            r[17].ud[0] = sx(0x1d3d1d0);
            r[18].ud[0] = 3;
        }
        r[4].ud[0] = sx(world().interiorChara);
        r[5] = r[18];
        r[6].ud[0] = 0xa;
        r[2].ud[0] = 0x1d20000;
        r[7].ud[0] = sx(kVillagers);
        r[8] = r[19];
        r[9].ud[0] = 1;
        r[10] = r[17];
        if (call.callGuest(8, 0x1725f0, 0x19d5b0)) // EdDrawCharacter
            return;
    charactersDrawn:
        if (call.callGuest(8, kPacket, 0x19d5b8))
            return;
    packet2:
        if (reload(0x18, 0x19d5d0))
            return;
    reloaded2:
        r[2].ud[0] = 0x270000;
        r[2].ud[0] = sx(0x26a660);
        r[3].ud[0] = sx(call.sp() + 0xc0);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        r[3].ud[0] = mode();
        r[2].ud[0] = 5;
        if (r[3].ud[0] == r[2].ud[0])
        {
            r[2].ud[0] = sx(w.edPaused);
            if (r[2].ud[0] != 0)
                goto effects2;
        }
        if (call.callGuest(8, 0x166d10, 0x19d608)) // EditEffectStep
            return;
    effectStepped:
        r[4].ud[0] = sx(call.sp() + 0xc0);
        if (call.callGuest(8, 0x164b30, 0x19d614)) // EffectMacroStep
            return;
    macroStepped:
        r[4].ud[0] = sx(call.gpRelative(kEffectGroup));
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x1649f0, 0x19d624)) // CEffectGroup::Step
            return;
    groupStepped:
        r[16] = {};
        goto steps;
    step:
        character();
        if (call.callGuest(8, 0x138530, 0x19d64c)) // CCharacter::Step
            return;
    stepped:
        r[16].ud[0] = sx(r[16].uw[0] + 1);
    steps:
        r[2].ud[0] = sd(r[16].ud[0]) < 4 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x19d630))
                return;
            goto step;
        }
    effects2:
        if (call.callGuest(8, 0x166de0, 0x19d664)) // EditEffectStep2
            return;
    effectStepped2:
        r[2].ud[0] = sx(world().edMapFlag[0]);
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = sx(world().interiorInfo);
            r[17].ud[0] = sx(r[2].uw[0] + 0x1d30);
            r[16] = {};
            goto effectTest;
        effect:
            r[4] = r[17];
            f[12] = world().interiorScale;
            if (call.callGuest(8, 0x166bb0, 0x19d694)) // CheckEditEffect
                return;
        checked:
            if (r[2].ud[0] != 0)
            {
                r[4] = r[17];
                r[5].ud[0] = sx(world().interiorCamera);
                r[6].ud[0] = sx(call.gpRelative(kEffectGroup));
                if (call.callGuest(8, 0x166e10, 0x19d6b0)) // DrawEditEffect
                    return;
            }
        effectDrawn:
            r[16].ud[0] = sx(r[16].uw[0] + 1);
            r[17].ud[0] = sx(r[17].uw[0] + 0x70);
        effectTest:
            r[2].ud[0] = sx(static_cast<uint32_t>(w.mapEffectCount));
            r[2].ud[0] = sd(r[16].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x19d684))
                    return;
                goto effect;
            }
        }
        r[4].ud[0] = sx(call.gpRelative(kEffectGroup));
        if (call.callGuest(8, 0x164a60, 0x19d6d4)) // CEffectGroup::Draw
            return;
    groupDrawn:
        r[16] = {};
        goto drawTest;
    draw:
        if (call.callGuest(8, kPacket, 0x19d6e8))
            return;
    packet3:
        r[6].ud[0] = sx(r[16].uw[0] + 0x32);
        r[3].ud[0] = 0x1c70000;
        r[4].ud[0] = sx(kTextures);
        r[5] = r[2];
        if (call.callGuest(8, kReload, 0x19d700))
            return;
    reloaded3:
        character();
        if (call.callGuest(8, 0x139310, 0x19d71c)) // CCharacter::Draw
            return;
    drawn:
        r[16].ud[0] = sx(r[16].uw[0] + 1);
    drawTest:
        r[2].ud[0] = sd(r[16].ud[0]) < 4 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x19d6e0))
                return;
            goto draw;
        }
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = sx(kTextures);
        r[5].ud[0] = 0;
        r[6].ud[0] = 0x14;
        if (call.callGuest(8, kReload, 0x19d744))
            return;
    reloaded4:
        r[2].ud[0] = sx(world().interiorInfo);
        r[4].ud[0] = sx(r[2].uw[0] + 0x2b30);
        r[5].ud[0] = 0x20;
        if (call.callGuest(8, 0x17cbf0, 0x19d758)) // EdDrawSysCursor
            return;
    cursor:
        r[3].ud[0] = mode();
        r[2].ud[0] = 4;
        if (r[3].ud[0] == r[2].ud[0])
        {
            if (call.callGuest(8, 0x1989d0, 0x19d770)) // EdEventSpriteDraw
                return;
        }
    sprites:
        r[2].ud[0] = sx(static_cast<uint32_t>(mode()) - 3u);
        r[1].ud[0] = r[2].ud[0] < 2 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = sx(kTextures);
            r[5].ud[0] = 0;
            r[1].ud[0] = 0x1d20000;
            r[6].ud[0] = sx(editMes1(call.ram).fontTexture);
            if (call.callGuest(8, kReload, 0x19d7a0))
                return;
        reloaded5:
            if (mesWin(0x1d1b550, 0x19d7b0))
                return;
        mes1:
            r[3].ud[0] = mode();
            r[2].ud[0] = 4;
            if (r[3].ud[0] == r[2].ud[0])
            {
                if (mesWin(0x1d1e4d0, 0x19d7d0))
                    return;
            mes2:
                if (mesWin(0x1d22c10, 0x19d7e0))
                    return;
            }
        }
    mes3:
        r[2].ud[0] = mode();
        if (r[2].ud[0] == 0)
        {
            if (call.callGuest(8, 0x20ee70, 0x19d7f4)) // MonsterNameDraw
                return;
        }
        else
        {
            r[4].ud[0] = sx(0xffffffff);
            if (call.callGuest(8, 0x20ed90, 0x19d808)) // MonsterNameMake
                return;
        }
    names:
        if (call.callGuest(8, 0x173660, 0x19d810)) // EdSystemMesStep
            return;
    systemStepped:
        if (call.callGuest(8, 0x173750, 0x19d818)) // EdSystemMesDraw
            return;
    systemDrawn:
        guard(w.interiorMainDrawStatic[0], w.interiorMainDrawStarted[0]);
        guard(w.interiorMainDrawStatic[1], w.interiorMainDrawStarted[1]);
        r[2].ud[0] = sx(gpWord(call, -0x70bc));
        if (r[2].ud[0] != 0)
            goto fadeIn;
        r[3].ud[0] = sx(call.sp() + 0x118);
        f[0] = gpWord(call, -0x7858); // "pause"
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int16_t>{call.ram, call.gpRelative(-0x7854)}));
        word(call, r[3].uw[0]) = f[0];
        *Ptr<uint16_t>{call.ram, r[3].uw[0] + 4} = static_cast<uint16_t>(r[2].uw[0]);
        r[3].ud[0] = mode();
        r[2].ud[0] = 5;
        if (r[3].ud[0] != r[2].ud[0])
        {
            r[2].ud[0] = sx(w.edPaused);
            if (r[2].ud[0] == 0)
                goto fadeIn;
        }
        if (call.callGuest(8, kPacket, 0x19d88c))
            return;
    packet4:
        if (reload(0x14, 0x19d8a4))
            return;
    reloaded6:
        rect(0xd0, 0, 0, 0x2800, 0xe00);
        r[2].ud[0] = 0xe00;
        r[4].ud[0] = sx(call.sp() + 0xd0);
        r[5] = {};
        r[6] = {};
        r[7] = {};
        r[8].ud[0] = 0x40;
        if (call.callGuest(8, 0x12fa70, 0x19d8d8)) // MGFillBox
            return;
    filled:
        r[4] = {};
        if (call.callGuest(8, 0x15bc10, 0x19d8e4)) // setbilinear
            return;
    bilinearOff:
        r[4].ud[0] = 0x80;
        r[3].ud[0] = 0x28;
        rect(0xf0, 0, 0, 0x80, 0x28);
        r[2].ud[0] = 0xcc;
        rect(0xe0, 0x100, 0xcc, 0x80, 0x28);
        if (call.callGuest(8, kPacket, 0x19d91c))
            return;
    packet5:
        r[16] = r[2];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = sx(kTextures);
        r[5].ud[0] = sx(call.sp() + 0x118);
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, kGetTexture, 0x19d938))
            return;
    pauseTexture:
        r[4] = r[16];
        r[5] = r[2];
        r[6].ud[0] = sx(call.sp() + 0xe0);
        r[7].ud[0] = sx(call.sp() + 0xf0);
        r[8].ud[0] = 0x80;
        if (call.callGuest(8, 0x15c310, 0x19d954)) // set2DSprite
            return;
    fadeIn:
        if (call.callGuest(8, 0x189860, 0x19d95c)) // EdFadeInOut
            return;
    out:
        call.close(0x120, saves);
    }
    DC_RESUMES(0x19d2d0, 0x19d348, 0x19d360, 0x19d374, 0x19d38c, 0x19d3a0, 0x19d3a8, 0x19d3c8, 0x19d404, 0x19d424,
               0x19d458, 0x19d480, 0x19d494, 0x19d4c0, 0x19d4cc, 0x19d4d8, 0x19d4f0, 0x19d508, 0x19d51c, 0x19d550,
               0x19d5b0, 0x19d5b8, 0x19d5d0, 0x19d608, 0x19d614, 0x19d624, 0x19d630, 0x19d64c, 0x19d664, 0x19d684,
               0x19d694, 0x19d6b0, 0x19d6d4, 0x19d6e0, 0x19d6e8, 0x19d700, 0x19d71c, 0x19d744, 0x19d758, 0x19d770,
               0x19d7a0, 0x19d7b0, 0x19d7d0, 0x19d7e0, 0x19d7f4, 0x19d808, 0x19d810, 0x19d818, 0x19d88c, 0x19d8a4,
               0x19d8d8, 0x19d8e4, 0x19d91c, 0x19d938, 0x19d954, 0x19d95c);

    // void LoadData(): an interior's data. The map info (gp - 0x6D40: 0x6000 bytes and 16 per allocated block of the
    // data allocator) and 0x600 bytes of the allocator; its 128 records' kinds cleared and its count (gp - 0x6D3C) 0.
    // Each parts file (SearchPTS in the background file's PTS list: s1 its index) is loaded into its map parts
    // (0x1D4D5F0, 0x2A0 each: its index, 15) and its function points appended to the map info; at the interior's
    // entrance (world.h: interiorEntrance, from GotoInterior) the editor's part info (0x1D19BF0) copied (29 pairs) and
    // its objects switched on or off by the door (edDoorObjects + 1); its nine frames (four of its own, its collision
    // frame, three more and its frame placed and turned) hold the new records' object animations (up to 32,
    // interiorObjAnimes) and its 24 effect slots cleared before its effects (the count, world.h: mapEffectCount, 32)
    // are entered; its event points. Its parts' count (interiorPartsNum); each record's kind mapped through its part
    // (0x1D4D6A0) and its map flag set once (its init flag); the camera boxes (kind 7) counted (interiorBoxes); the
    // four motion parts (interiorInfo's + 0x3D30) loaded as characters (0x1D4F030) and placed, turned and scaled; the
    // water (0x1D53710 cleared) and the first water surface (+ 0x3EC0) set up as a CWater (0x1D536F0).
    DC_ROUTINE(0x19eed0, "LoadData__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                     {17, 0x10}, {16, 0}};
        constexpr uint32_t kParts = 0x1d4d5f0, kCharas = 0x1d4f030, kWater = 0x1d536f0, kCopy = 0x121830;
        const auto local = [&](uint32_t off) -> uint32_t & { return word(call, call.sp() + off); };
        // r[to] = the map info's record r[i] (0xC0 each), r[tmp] its offset.
        const auto record = [&](int i, int tmp, int to) {
            r[2].ud[0] = sx(r[i].uw[0] << 1);
            r[2].ud[0] = sx(r[2].uw[0] + r[i].uw[0]);
            r[tmp].ud[0] = sx(r[2].uw[0] << 6);
            r[2].ud[0] = sx(w.mapRecords);
            r[to].ud[0] = sx(r[2].uw[0] + r[tmp].uw[0]);
        };
        const auto vector = [&](uint32_t target, uint32_t from, uint32_t ret) {
            f[12] = word(call, from);
            f[13] = word(call, from + 4);
            f[14] = word(call, from + 8);
            return call.callGuest(8, target, ret);
        };
        // A corner (sp + at) of the surface: the 16 bytes at from, then its three floats.
        const auto corner = [&](uint32_t from, uint32_t at, uint32_t x, uint32_t z) {
            r[2].ud[0] = 0x270000;
            r[2].ud[0] = sx(from);
            r[3].ud[0] = sx(call.sp() + at);
            lq(call.ram, r[2].uw[0], &r[2]);
            sq(call.ram, r[3].uw[0], &r[2]);
            f[0] = word(call, r[17].uw[0] + x);
            local(at) = f[0];
            f[0] = word(call, r[17].uw[0] + 0x24);
            local(at + 4) = f[0];
            f[0] = word(call, r[17].uw[0] + z);
            local(at + 8) = f[0];
        };
        // The save's map flags: r4, r5 (saveDataPtr, mapNo).
        const auto save = [&] {
            r[4].ud[0] = sx(world().saveDataPtr);
            r[5].ud[0] = sx(world().mapNo);
        };
        switch (call.from)
        {
        case 0x19ef10: goto allocated;
        case 0x19ef28: goto reserved;
        case 0x19ef34: goto clear;
        case 0x19ef6c: goto bgFile;
        case 0x19ef84: goto pts;
        case 0x19ef94: goto ptsFound;
        case 0x19efd0: goto ptsLoaded;
        case 0x19f004: goto points;
        case 0x19f02c: goto partInfo;
        case 0x19f040: goto pairs;
        case 0x19f07c: goto frames;
        case 0x19f088: goto frameClear;
        case 0x19f0b0: goto frameCopy;
        case 0x19f0e8: goto collision;
        case 0x19f128: goto placed;
        case 0x19f140: goto turned;
        case 0x19f174: goto slots;
        case 0x19f19c: goto effect;
        case 0x19f1b8: goto entered;
        case 0x19f1f4: goto animated;
        case 0x19f240: goto eventPoints;
        case 0x19f25c: goto kind;
        case 0x19f2c0: goto initFlag;
        case 0x19f2e8: goto initSet;
        case 0x19f314: goto kindNext;
        case 0x19f33c: goto box;
        case 0x19f378: goto motion;
        case 0x19f3b8: goto motionInit;
        case 0x19f3d8: goto motionFile;
        case 0x19f408: goto motionPack;
        case 0x19f420: goto motionPos;
        case 0x19f438: goto motionRot;
        case 0x19f450: goto motionNext;
        case 0x19f46c: goto waterClear;
        case 0x19f4a8: goto surface;
        case 0x19f5b8: goto named;
        case 0x19f5d0: goto copied;
        case 0x19f5dc: goto ints;
        case 0x19f60c: goto shakes;
        case 0x19f628: goto shakeNext;
        case 0x19f654: goto vertexed;
        case 0x19f664: goto positioned;
        case 0x19f680: goto sized;
        case 0x19f69c: goto param;
        case 0x19f6b8: goto surfaceNext;
        default: break;
        }
        call.open(0x1c0, saves);
        r[1].ud[0] = 0x1d20000;
        r[2].ud[0] = sx(edNPCBuffer(call.ram).used);
        r[3].ud[0] = sx(r[2].uw[0] << 4);
        r[1].ud[0] = 0x1d20000;
        r[2].ud[0] = sx(edNPCBuffer(call.ram).base);
        r[5].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[4].ud[0] = 0x6000;
        if (call.callGuest(8, 0x127b90, 0x19ef10)) // operator new[]
            return;
    allocated:
        w.mapRecords = r[2].uw[0];
        r[2].ud[0] = 0x1d20000;
        r[4].ud[0] = sx(kAllocator);
        r[5].ud[0] = 0x600;
        if (call.callGuest(8, 0x1278a0, 0x19ef28)) // CDataAlloc2_1::Alloc
            return;
    reserved:
        r[4] = {};
        goto clearTest;
    clear:
        r[3].ud[0] = sx(w.mapRecords);
        r[2].ud[0] = sx(r[4].uw[0] << 1);
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 6);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        word(call, r[2].uw[0] + 0x10) = 0;
        r[4].ud[0] = sx(r[4].uw[0] + 1);
    clearTest:
        r[2].ud[0] = sd(r[4].ud[0]) < 128 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x19ef34))
                return;
            goto clear;
        }
        w.mapRecordCount = 0;
        r[4] = {};
        if (call.callGuest(8, 0x13ec60, 0x19ef6c)) // GetReadBGFile
            return;
    bgFile:
        r[16] = {};
        if (r[2].ud[0] != 0)
            r[16].ud[0] = sx(word(call, r[2].uw[0] + 0x8c));
        r[17] = {};
    pts:
        r[4] = r[16];
        r[5] = r[17];
        if (call.callGuest(8, 0x13e5c0, 0x19ef94)) // SearchPTS
            return;
    ptsFound:
        r[18] = r[2];
        if (r[18].ud[0] != 0)
        {
            r[2].ud[0] = sx(r[17].uw[0] << 3);
            r[3].ud[0] = sx(r[2].uw[0] - r[17].uw[0]);
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
            r[3].ud[0] = sx(r[2].uw[0] << 5);
            r[2].ud[0] = 0x1d50000;
            r[2].ud[0] = sx(kParts);
            r[19].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[4] = r[19];
            r[5] = r[18];
            if (call.callGuest(8, 0x19f6f0, 0x19efd0)) // LoadPTS
                return;
        ptsLoaded:
            DC_FIELD(CMapParts, index, call.ram, r[19].uw[0]) = r[17].uw[0];
            r[2].ud[0] = 0xf;
            word(call, r[19].uw[0] + 0xe4) = 0xf;
            r[20].ud[0] = sx(static_cast<uint32_t>(w.mapRecordCount));
            record(20, 3, 6);
            r[4] = r[17];
            r[5] = r[18];
            if (call.callGuest(8, 0x19f930, 0x19f004)) // GetFuncPoint
                return;
        points:
            r[3].ud[0] = sx(static_cast<uint32_t>(w.mapRecordCount));
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            w.mapRecordCount = static_cast<int32_t>(r[2].uw[0]);
            r[5].ud[0] = sx(static_cast<uint32_t>(w.interiorEntrance));
            if (sd(r[5].ud[0]) >= 0)
            {
                r[2].ud[0] = 0x1d20000;
                r[4].ud[0] = sx(0x1d19bf0);
                if (call.callGuest(8, 0x199fd0, 0x19f02c)) // CEditPartsInfo::GetPartsInfo
                    return;
            partInfo:
                if (r[2].ud[0] != 0)
                {
                    r[6].ud[0] = sx(call.sp() + 0x60);
                    r[5].ud[0] = 0x1d;
                    r[7] = r[2];
                pairs:
                    r[4].ud[0] = sx(word(call, r[7].uw[0]));
                    r[3].ud[0] = sx(word(call, r[7].uw[0] + 4));
                    r[7].ud[0] = sx(r[7].uw[0] + 8);
                    r[5].ud[0] = sx(r[5].uw[0] - 1);
                    word(call, r[6].uw[0]) = r[4].uw[0];
                    word(call, r[6].uw[0] + 4) = r[3].uw[0];
                    r[6].ud[0] = sx(r[6].uw[0] + 8);
                    if (sd(r[5].ud[0]) > 0)
                    {
                        if (call.checkpoint(32, 0x19f040))
                            return;
                        goto pairs;
                    }
                    r[3].ud[0] = sx(world().edDoorObjects);
                    r[6].ud[0] = sx(r[3].uw[0] + 1);
                    r[4] = r[19];
                    r[5] = r[2];
                    if (call.callGuest(8, 0x1850a0, 0x19f07c)) // EdPartsObjectOnOff
                        return;
                }
            }
        frames:
            r[3] = {};
            goto frameClearTest;
        frameClear:
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + call.sp());
            word(call, r[2].uw[0] + 0x150) = 0;
            r[3].ud[0] = sx(r[3].uw[0] + 1);
        frameClearTest:
            r[2].ud[0] = sd(r[3].ud[0]) < 9 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x19f088))
                    return;
                goto frameClear;
            }
            r[3] = {};
            goto frameCopyTest;
        frameCopy:
            r[5].ud[0] = sx(r[3].uw[0] << 2);
            r[2].ud[0] = sx(r[5].uw[0] + r[19].uw[0]);
            r[4].ud[0] = sx(word(call, r[2].uw[0] + 0xb0));
            r[2].ud[0] = sx(r[5].uw[0] + call.sp());
            word(call, r[2].uw[0] + 0x150) = r[4].uw[0];
            r[3].ud[0] = sx(r[3].uw[0] + 1);
        frameCopyTest:
            r[2].ud[0] = sd(r[3].ud[0]) < 4 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x19f0b0))
                    return;
                goto frameCopy;
            }
            r[2].ud[0] = sx(word(call, r[19].uw[0] + 0xd4));
            local(0x160) = r[2].uw[0];
            r[4] = r[19];
            if (call.callGuest(8, 0x1574f0, 0x19f0e8)) // CMapObject::GetCollisionFrame
                return;
        collision:
            local(0x164) = r[2].uw[0];
            r[2].ud[0] = sx(word(call, r[19].uw[0] + 0xd8));
            local(0x168) = r[2].uw[0];
            r[2].ud[0] = sx(word(call, r[19].uw[0] + 0x104));
            local(0x16c) = r[2].uw[0];
            r[4].ud[0] = sx(word(call, r[19].uw[0] + 0xdc));
            if (r[4].ud[0] == 0)
            {
                r[2] = {};
            }
            else
            {
                f[12] = word(call, r[19].uw[0] + 0x10);
                f[13] = word(call, r[19].uw[0] + 0x14);
                f[14] = word(call, r[19].uw[0] + 0x18);
                if (call.callGuest(8, 0x127e80, 0x19f128)) // CFrame::SetPosition
                    return;
            placed:
                r[4].ud[0] = sx(word(call, r[19].uw[0] + 0xdc));
                f[12] = word(call, r[19].uw[0] + 0x60);
                f[13] = word(call, r[19].uw[0] + 0x64);
                f[14] = word(call, r[19].uw[0] + 0x68);
                if (call.callGuest(8, 0x128dc0, 0x19f140)) // CFrame::SetRotation
                    return;
            turned:
                r[2].ud[0] = sx(word(call, r[19].uw[0] + 0xdc));
            }
            local(0x170) = r[2].uw[0];
            record(20, 3, 18);
            r[2].ud[0] = 0x20;
            w.mapEffectCount = 0x20;
            r[3] = {};
            goto slotTest;
        slots:
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
            word(call, r[2].uw[0] + 0x1d8) = 0;
            word(call, r[2].uw[0] + 0x238) = 0;
            r[3].ud[0] = sx(r[3].uw[0] + 1);
        slotTest:
            r[2].ud[0] = sd(r[3].ud[0]) < 24 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x19f174))
                    return;
                goto slots;
            }
            goto effectTest;
        effect:
            r[2].ud[0] = sx(world().interiorInfo);
            r[4] = r[19];
            r[5] = r[18];
            r[6].ud[0] = sx(r[2].uw[0] + 0x1d30);
            r[7].ud[0] = 0x20;
            if (call.callGuest(8, 0x172ac0, 0x19f1b8)) // EnterPartsEffect
                return;
        entered:
            r[3].ud[0] = sx(world().interiorObjAnimes);
            r[1].ud[0] = sd(r[3].ud[0]) < 32 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = sx(r[3].uw[0] << 3);
                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[3].ud[0] = sx(r[2].uw[0] << 4);
                r[2].ud[0] = sx(world().interiorInfo);
                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[7].ud[0] = sx(r[2].uw[0] + 0xb30);
                r[4].ud[0] = sx(call.sp() + 0x150);
                r[5].ud[0] = 9;
                r[6] = r[18];
                if (call.callGuest(8, 0x166010, 0x19f1f4)) // InitObjAnime
                    return;
            animated:
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = sx(world().interiorObjAnimes);
                    r[2].ud[0] = sx(r[2].uw[0] + 1);
                    world().interiorObjAnimes = r[2].uw[0];
                }
            }
            r[20].ud[0] = sx(r[20].uw[0] + 1);
            r[18].ud[0] = sx(r[18].uw[0] + 0xc0);
        effectTest:
            r[7].ud[0] = sx(static_cast<uint32_t>(w.mapRecordCount));
            r[2].ud[0] = sd(r[20].ud[0]) < sd(r[7].ud[0]) ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x19f19c))
                    return;
                goto effect;
            }
            r[2].ud[0] = sx(world().interiorInfo);
            r[4] = r[19];
            r[5] = {};
            r[6].ud[0] = sx(w.mapRecords);
            r[8].ud[0] = sx(r[2].uw[0] + 0x2b30);
            r[9].ud[0] = 0x20;
            if (call.callGuest(8, 0x183d50, 0x19f240)) // EdInitEventPoint
                return;
        eventPoints:
            r[17].ud[0] = sx(r[17].uw[0] + 1);
            if (call.checkpoint(32, 0x19ef84))
                return;
            goto pts;
        }
        world().interiorPartsNum = r[17].uw[0];
        r[16] = {};
        goto kindTest;
    kind:
        r[4].ud[0] = sx(w.mapRecords);
        r[3].ud[0] = sx(r[16].uw[0] << 1);
        r[3].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
        r[17].ud[0] = sx(r[3].uw[0] << 6);
        r[5].ud[0] = sx(r[17].uw[0] + r[4].uw[0]);
        r[4].ud[0] = sx(word(call, r[5].uw[0] + 0x14));
        r[3].ud[0] = sx(r[4].uw[0] << 3);
        r[4].ud[0] = sx(r[3].uw[0] - r[4].uw[0]);
        r[3].ud[0] = sx(r[4].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] - r[4].uw[0]);
        r[4].ud[0] = sx(r[3].uw[0] << 5);
        r[3].ud[0] = 0x1d50000;
        r[3].ud[0] = sx(0x1d4d6a0);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[3].ud[0] = sx(word(call, r[3].uw[0]));
        word(call, r[5].uw[0] + 0x14) = r[3].uw[0];
        r[3].ud[0] = sx(w.mapRecords);
        r[3].ud[0] = sx(r[17].uw[0] + r[3].uw[0]);
        r[6].ud[0] = sx(word(call, r[3].uw[0] + 0x24));
        if (sd(r[6].ud[0]) > 0)
        {
            save();
            if (call.callGuest(8, 0x158500, 0x19f2c0)) // CSaveData::GetMapInitFlag
                return;
        initFlag:
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = sx(w.mapRecords);
                r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
                save();
                r[6].ud[0] = sx(word(call, r[2].uw[0] + 0x24));
                r[7].ud[0] = 1;
                if (call.callGuest(8, 0x1585a0, 0x19f2e8)) // CSaveData::SetMapInitFlag
                    return;
            initSet:
                r[2].ud[0] = sx(w.mapRecords);
                r[3].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int8_t>{call.ram, r[3].uw[0] + 0x28}));
                r[2].ud[0] = r[2].ud[0] != 0 ? 1 : 0;
                r[2].ud[0] ^= 1;
                r[7].ud[0] = r[2].ud[0] & 0xff;
                save();
                r[6].ud[0] = sx(word(call, r[3].uw[0] + 0x24));
                if (call.callGuest(8, 0x158440, 0x19f314)) // CSaveData::SetMapFlag
                    return;
            }
        }
    kindNext:
        r[16].ud[0] = sx(r[16].uw[0] + 1);
    kindTest:
        r[7].ud[0] = sx(static_cast<uint32_t>(w.mapRecordCount));
        r[3].ud[0] = sd(r[16].ud[0]) < sd(r[7].ud[0]) ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x19f25c))
                return;
            goto kind;
        }
        world().interiorBoxes = 0;
        r[5].ud[0] = sx(w.mapRecords);
        r[6] = {};
        goto boxTest;
    box:
        r[4].ud[0] = sx(word(call, r[5].uw[0] + 0x10));
        r[3].ud[0] = 7;
        if (r[4].ud[0] == r[3].ud[0])
        {
            r[3].ud[0] = sx(world().interiorBoxes);
            r[3].ud[0] = sx(r[3].uw[0] + 1);
            world().interiorBoxes = r[3].uw[0];
        }
        r[6].ud[0] = sx(r[6].uw[0] + 1);
        r[5].ud[0] = sx(r[5].uw[0] + 0xc0);
    boxTest:
        r[3].ud[0] = sd(r[6].ud[0]) < sd(r[7].ud[0]) ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x19f33c))
                return;
            goto box;
        }
        r[16] = {};
        goto motionTest;
    motion:
        r[2].ud[0] = sx(r[16].uw[0] << 2);
        r[3].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(world().interiorInfo);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[17].ud[0] = sx(r[2].uw[0] + 0x3d30);
        r[2].ud[0] = 0x11b0;
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
        r[2].ud[0] = 0x1d50000;
        r[2].ud[0] = sx(kCharas);
        r[18].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[4] = r[18];
        if (call.callGuest(8, 0x1399d0, 0x19f3b8)) // CCharacter::Initialize
            return;
    motionInit:
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int8_t>{call.ram, r[17].uw[0]}));
        if (r[3].ud[0] != 0)
        {
            r[4] = r[17];
            r[5].ud[0] = sx(world().readBuffer);
            r[6] = {};
            if (call.callGuest(8, 0x13f360, 0x19f3d8)) // LoadFile
                return;
        motionFile:
            r[5].ud[0] = sx(world().readBuffer);
            r[8].ud[0] = sx(r[16].uw[0] + 0x32);
            r[4] = r[18];
            r[2].ud[0] = 0x2a0000;
            r[6].ud[0] = sx(0x29b358);
            r[2].ud[0] = 0x1d20000;
            r[7].ud[0] = sx(kAllocator);
            r[2].ud[0] = 0x1d20000;
            r[9].ud[0] = sx(kAllocator);
            r[10] = {};
            if (call.callGuest(8, 0x139850, 0x19f408)) // CCharacter::LoadPackData2
                return;
        motionPack:
            r[4] = r[18];
            if (vector(0x138fb0, r[17].uw[0] + 0x40, 0x19f420)) // CCharacter::SetPosition
                return;
        motionPos:
            r[4] = r[18];
            if (vector(0x139150, r[17].uw[0] + 0x4c, 0x19f438)) // CCharacter::SetRotation
                return;
        motionRot:
            r[4] = r[18];
            if (vector(0x139250, r[17].uw[0] + 0x58, 0x19f450)) // CCharacter::SetScale
                return;
        }
    motionNext:
        r[16].ud[0] = sx(r[16].uw[0] + 1);
    motionTest:
        r[3].ud[0] = sd(r[16].ud[0]) < 4 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x19f378))
                return;
            goto motion;
        }
        r[5] = {};
        goto waterTest;
    waterClear:
        r[3].ud[0] = sx(r[5].uw[0] << 4);
        r[3].ud[0] = sx(r[3].uw[0] - r[5].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] - r[5].uw[0]);
        r[4].ud[0] = sx(r[3].uw[0] << 4);
        r[3].ud[0] = 0x1d50000;
        r[3].ud[0] = sx(0x1d53710);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        word(call, r[3].uw[0]) = 0;
        r[5].ud[0] = sx(r[5].uw[0] + 1);
    waterTest:
        if (sd(r[5].ud[0]) <= 0)
        {
            if (call.checkpoint(32, 0x19f46c))
                return;
            goto waterClear;
        }
        r[16] = {};
        goto surfaceTest;
    surface:
        r[3].ud[0] = sx(r[16].uw[0] << 1);
        r[3].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
        r[4].ud[0] = sx(r[3].uw[0] << 6);
        r[3].ud[0] = sx(world().interiorInfo);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[17].ud[0] = sx(r[3].uw[0] + 0x3ec0);
        r[3].ud[0] = sx(word(call, r[3].uw[0] + 0x3ed0));
        if (sd(r[3].ud[0]) <= 0)
            goto out;
        r[2].ud[0] = sx(r[16].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] - r[16].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] - r[16].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = 0x1d50000;
        r[2].ud[0] = sx(kWater);
        r[20].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[18].ud[0] = sx(r[20].uw[0] + 0x90);
        corner(0x26a770, 0x180, 0x20, 0x28);
        corner(0x26a780, 0x190, 0x30, 0x28);
        corner(0x26a790, 0x1a0, 0x20, 0x38);
        corner(0x26a7a0, 0x1b0, 0x30, 0x38);
        r[2].ud[0] = 1;
        word(call, r[20].uw[0] + 0x20) = 1;
        r[4] = r[20];
        r[5] = r[17];
        if (call.callGuest(8, 0x105568, 0x19f5b8)) // strcpy
            return;
    named:
        r[2].ud[0] = sx(word(call, r[17].uw[0] + 0x18));
        word(call, r[20].uw[0] + 0x34) = r[2].uw[0];
        r[4].ud[0] = sx(r[20].uw[0] + 0x40);
        r[5].ud[0] = sx(r[17].uw[0] + 0x40);
        if (call.callGuest(8, kCopy, 0x19f5d0)) // sceVu0CopyVector
            return;
    copied:
        r[4] = {};
        goto intTest;
    ints:
        r[5].ud[0] = sx(r[4].uw[0] << 2);
        r[2].ud[0] = sx(r[5].uw[0] + r[17].uw[0]);
        r[3].ud[0] = sx(word(call, r[2].uw[0] + 0x70));
        r[2].ud[0] = sx(r[5].uw[0] + r[20].uw[0]);
        word(call, r[2].uw[0] + 0x24) = r[3].uw[0];
        r[4].ud[0] = sx(r[4].uw[0] + 1);
    intTest:
        r[2].ud[0] = sd(r[4].ud[0]) < 3 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x19f5dc))
                return;
            goto ints;
        }
        r[19] = {};
        goto shakeTest;
    shakes:
        r[2].ud[0] = sx(r[19].uw[0] << 4);
        r[3].ud[0] = sx(r[20].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
        r[4].ud[0] = sx(r[3].uw[0] + 0x50);
        r[5].ud[0] = sx(r[2].uw[0] + 0x80);
        if (call.callGuest(8, kCopy, 0x19f628))
            return;
    shakeNext:
        r[19].ud[0] = sx(r[19].uw[0] + 1);
    shakeTest:
        r[2].ud[0] = sd(r[19].ud[0]) < 4 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x19f60c))
                return;
            goto shakes;
        }
        r[4] = r[18];
        r[5].ud[0] = sx(call.sp() + 0x180);
        r[6].ud[0] = sx(call.sp() + 0x190);
        r[7].ud[0] = sx(call.sp() + 0x1a0);
        r[8].ud[0] = sx(call.sp() + 0x1b0);
        if (call.callGuest(8, 0x1612e0, 0x19f654)) // CWater::SetVertex
            return;
    vertexed:
        r[4].ud[0] = sx(r[18].uw[0] + 0xb0);
        r[5].ud[0] = sx(r[17].uw[0] + 0x40);
        if (call.callGuest(8, 0x127ee0, 0x19f664)) // CFrame::SetPosition(float *)
            return;
    positioned:
        r[4] = r[18];
        r[5].ud[0] = sx(word(call, r[17].uw[0] + 0x10));
        r[6].ud[0] = sx(word(call, r[17].uw[0] + 0x14));
        r[2].ud[0] = 0x1d20000;
        r[7].ud[0] = sx(kAllocator);
        if (call.callGuest(8, 0x161410, 0x19f680)) // CWater::SetSize
            return;
    sized:
        r[4] = r[18];
        f[12] = word(call, r[17].uw[0] + 0x60);
        f[13] = word(call, r[17].uw[0] + 0x64);
        f[14] = word(call, r[17].uw[0] + 0x68);
        f[15] = word(call, r[17].uw[0] + 0x6c);
        if (call.callGuest(8, 0x1607a0, 0x19f69c)) // CWater::SetParam
            return;
    param:
        r[5].ud[0] = *Ptr<uint8_t>{call.ram, r[17].uw[0] + 0x50};
        r[6].ud[0] = *Ptr<uint8_t>{call.ram, r[17].uw[0] + 0x54};
        r[7].ud[0] = *Ptr<uint8_t>{call.ram, r[17].uw[0] + 0x58};
        r[4] = r[18];
        r[8].ud[0] = 0x80;
        if (call.callGuest(8, 0x1607c0, 0x19f6b8)) // CWater::SetColor
            return;
    surfaceNext:
        r[16].ud[0] = sx(r[16].uw[0] + 1);
    surfaceTest:
        if (sd(r[16].ud[0]) <= 0)
        {
            if (call.checkpoint(32, 0x19f4a8))
                return;
            goto surface;
        }
    out:
        call.close(0x1c0, saves);
    }
    DC_RESUMES(0x19eed0, 0x19ef10, 0x19ef28, 0x19ef34, 0x19ef6c, 0x19ef84, 0x19ef94, 0x19efd0, 0x19f004, 0x19f02c,
               0x19f040, 0x19f07c, 0x19f088, 0x19f0b0, 0x19f0e8, 0x19f128, 0x19f140, 0x19f174, 0x19f19c, 0x19f1b8,
               0x19f1f4, 0x19f240, 0x19f25c, 0x19f2c0, 0x19f2e8, 0x19f314, 0x19f33c, 0x19f378, 0x19f3b8, 0x19f3d8,
               0x19f408, 0x19f420, 0x19f438, 0x19f450, 0x19f46c, 0x19f4a8, 0x19f5b8, 0x19f5d0, 0x19f5dc, 0x19f60c,
               0x19f628, 0x19f654, 0x19f664, 0x19f680, 0x19f69c, 0x19f6b8);

    // void MoveCharacter(): an interior's walk: the move info (0x1D19690..), EdMoveChara; with edDebugCamera button
    // 0x20 switches the free camera (interiorFreeCamera, the camera's place kept); the follow camera on or off,
    // MoveCamera, the events (RunSystemEvent, RunEvent), a door's map jump (SearchMapJump, GetDoorPos, the fade).
    DC_ROUTINE(0x19dcf0, "MoveCharacter__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x19dd90: goto L19dd90;
        case 0x19ddb0: goto L19ddb0;
        case 0x19dde4: goto L19dde4;
        case 0x19de00: goto L19de00;
        case 0x19de18: goto L19de18;
        case 0x19de30: goto L19de30;
        case 0x19de58: goto L19de58;
        case 0x19de68: goto L19de68;
        case 0x19de88: goto L19de88;
        case 0x19deb0: goto L19deb0;
        case 0x19ded8: goto L19ded8;
        case 0x19df20: goto L19df20;
        case 0x19df38: goto L19df38;
        case 0x19df48: goto L19df48;
        case 0x19df5c: goto L19df5c;
        case 0x19df8c: goto L19df8c;
        case 0x19dfbc: goto L19dfbc;
        case 0x19dfd0: goto L19dfd0;
        case 0x19dfec: goto L19dfec;
        case 0x19e018: goto L19e018;
        case 0x19e02c: goto L19e02c;
        case 0x19e044: goto L19e044;
        case 0x19e068: goto L19e068;
        default: break;
        }
        call.open(0x70, saves);
        f[0] = world().interiorScale;
        r[1].ud[0] = 0x1d20000;
        edMoveCharaInfo(call.ram).scale = f[0];
        r[2].ud[0] = 0x1d50000;
        r[2].ud[0] = 0x1d53ab0;
        r[1].ud[0] = 0x1d20000;
        edMoveCharaInfo(call.ram).camera = r[2].uw[0];
        r[2].ud[0] = 0x1d50000;
        r[2].ud[0] = 0x1d543b0;
        r[1].ud[0] = 0x1d20000;
        edMoveCharaInfo(call.ram).viewCamera = r[2].uw[0];
        r[1].ud[0] = 0x1d20000;
        edMoveCharaInfo(call.ram).eventLock = 0;
        r[2].ud[0] = sx(world().interiorChara);
        r[1].ud[0] = 0x1d20000;
        edMoveCharaInfo(call.ram).chara = r[2].uw[0];
        r[2].ud[0] = 1;
        r[1].ud[0] = 0x1d20000;
        edMoveCharaInfo(call.ram).inside = r[2].uw[0];
        r[2].ud[0] = 0x1d50000;
        r[2].ud[0] = 0x1d4d5f0;
        r[1].ud[0] = 0x1d20000;
        edMoveCharaInfo(call.ram).parts = r[2].uw[0];
        r[2].ud[0] = sx(world().interiorPartsNum);
        r[1].ud[0] = 0x1d20000;
        edMoveCharaInfo(call.ram).partsNum = r[2].uw[0];
        r[2].ud[0] = sx(world().interiorInfo);
        r[2].ud[0] = sx(r[2].uw[0] + 0x2b30);
        r[1].ud[0] = 0x1d20000;
        edMoveCharaInfo(call.ram).eventPoints = r[2].uw[0];
        r[2].ud[0] = 0x20;
        r[1].ud[0] = 0x1d20000;
        edMoveCharaInfo(call.ram).eventPointsNum = r[2].uw[0];
        r[1].ud[0] = 0x1d20000;
        edMoveCharaInfo(call.ram).started = 0;
        if (call.callGuest(8, 0x16a160, 0x19dd90)) // EdMoveChara
            return;
    L19dd90:
        r[2].ud[0] = sx(w.edDebugCamera);
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = 0x20;
            if (call.callGuest(8, 0x12b870, 0x19ddb0)) // CGamePad::Down
                return;
        L19ddb0:
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = sx(world().interiorFreeCamera);
                r[2].ud[0] = 0 < r[2].ud[0] ? 1 : 0;
                r[2].ud[0] = r[2].ud[0] ^ 0x1;
                r[2].ud[0] = r[2].ud[0] & 0xff;
                world().interiorFreeCamera = r[2].uw[0];
                r[2].ud[0] = 0x1d50000;
                r[4].ud[0] = 0x1d53ab0;
                r[2].ud[0] = 0x1d50000;
                r[5].ud[0] = 0x1d54940;
                if (call.callGuest(8, 0x124670, 0x19dde4)) // CCamera::GetPos
                    return;
            }
        }
    L19dde4:
        r[2].ud[0] = sx(world().interiorFreeCamera);
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = 0x1d50000;
            r[4].ud[0] = 0x1d53ab0;
            if (call.callGuest(8, 0x124b10, 0x19de00)) // CCamera::FollowOff
                return;
        L19de00:
        }
        else
        {
            r[2].ud[0] = 0x1d50000;
            r[4].ud[0] = 0x1d53ab0;
            if (call.callGuest(8, 0x124b00, 0x19de18)) // CCamera::FollowOn
                return;
        L19de18:
            r[4].ud[0] = sx(world().interiorChara);
            r[5].ud[0] = sx(call.sp() + 0x20);
            r[25].ud[0] = sx(DC_FIELD(CMainChara, vtable, call.ram, r[4].uw[0]));
            r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xa0));
            if (call.callGuest(8, r[25].uw[0], 0x19de30))
                return;
        L19de30:
            r[2].ud[0] = 0x41600000;
            f[1] = r[2].uw[0];
            f[0] = word(call, call.sp() + 0x24);
            f[13] = bozo::fadd(call.ctx, f[1], f[0]);
            r[2].ud[0] = 0x1d50000;
            r[4].ud[0] = 0x1d53ab0;
            f[12] = word(call, call.sp() + 0x20);
            f[14] = word(call, call.sp() + 0x28);
            if (call.callGuest(8, 0x124ae0, 0x19de58)) // CCameraFollow::SetFollow
                return;
        L19de58:
            r[2].ud[0] = 0x1d50000;
            r[4].ud[0] = 0x1d53ab0;
            if (call.callGuest(8, 0x19e080, 0x19de68)) // MoveCamera
                return;
        }
    L19de68:
        r[1].ud[0] = 0x1d20000;
        r[4].ud[0] = sx(edMoveCharaInfo(call.ram).systemEvent);
        if (sd(r[4].ud[0]) > 0)
        {
            r[2].ud[0] = 0x1d50000;
            r[5].ud[0] = 0x1d53ab0;
            if (call.callGuest(8, 0x19bd00, 0x19de88)) // RunSystemEvent
                return;
        L19de88:
        }
        else
        {
            r[1].ud[0] = 0x1d20000;
            r[4].ud[0] = sx(edMoveCharaInfo(call.ram).event);
            if (sd(r[4].ud[0]) > 0)
            {
                r[2].ud[0] = 0x1d50000;
                r[5].ud[0] = 0x1d53ab0;
                if (call.callGuest(8, 0x19bc40, 0x19deb0)) // RunEvent
                    return;
            L19deb0:
                goto L19e068;
            }
            r[1].ud[0] = 0x1d20000;
            r[3].ud[0] = sx(edMoveCharaInfo(call.ram).started);
            if (r[3].ud[0] == 0)
            {
                r[4].ud[0] = 0x40;
                r[5].ud[0] = 1;
                if (call.callGuest(8, 0x169990, 0x19ded8)) // EdPadDown
                    return;
            L19ded8:
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = 0x270000;
                    r[2].ud[0] = 0x26a670;
                    r[3].ud[0] = sx(call.sp() + 0x40);
                    lq(call.ram, r[2].uw[0], &r[2]);
                    sq(call.ram, r[3].uw[0], &r[2]);
                    r[2].ud[0] = 0x270000;
                    r[2].ud[0] = 0x26a680;
                    r[3].ud[0] = sx(call.sp() + 0x50);
                    lq(call.ram, r[2].uw[0], &r[2]);
                    sq(call.ram, r[3].uw[0], &r[2]);
                    r[4].ud[0] = sx(world().interiorChara);
                    r[5].ud[0] = sx(call.sp() + 0x30);
                    r[25].ud[0] = sx(DC_FIELD(CMainChara, vtable, call.ram, r[4].uw[0]));
                    r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xa0));
                    if (call.callGuest(8, r[25].uw[0], 0x19df20))
                        return;
                L19df20:
                    r[4].ud[0] = sx(world().interiorChara);
                    r[5].ud[0] = sx(call.sp() + 0x50);
                    r[25].ud[0] = sx(DC_FIELD(CMainChara, vtable, call.ram, r[4].uw[0]));
                    r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x58));
                    if (call.callGuest(8, r[25].uw[0], 0x19df38))
                        return;
                L19df38:
                    r[4].ud[0] = sx(call.sp() + 0x30);
                    r[5].ud[0] = sx(call.sp() + 0x50);
                    if (call.callGuest(8, 0x19e1f0, 0x19df48)) // SearchMapJump
                        return;
                L19df48:
                    r[16] = r[2];
                    if (r[2].ud[0] != 0)
                    {
                        if (call.callGuest(8, 0x169fd0, 0x19df5c)) // EdMoveCharaInit
                            return;
                    L19df5c:
                        word(call, call.sp() + 0x6c) = 0;
                        r[2].ud[0] = 0x8c;
                        world().interiorDoorWord = r[2].uw[0];
                        if (r[16].ud[0] != 0)
                        {
                            r[4].ud[0] = sx(word(call, r[16].uw[0] + 0x20));
                            r[5].ud[0] = sx(call.sp() + 0x30);
                            r[6].ud[0] = sx(call.sp() + 0x50);
                            r[7].ud[0] = sx(call.gpRelative(-0x6fc8));
                            r[8].ud[0] = sx(call.sp() + 0x6c);
                            if (call.callGuest(8, 0x19e420, 0x19df8c)) // GetDoorPos
                                return;
                        }
                    L19df8c:
                        r[2].ud[0] = sx(word(call, call.sp() + 0x6c));
                        r[3].ud[0] = sx(world().interiorChara);
                        DC_FIELD(CMainChara, motionNo, call.ram, r[3].uw[0]) = r[2].uw[0];
                        r[2].ud[0] = 6;
                        DC_FIELD(CMainChara, motionFlags, call.ram, r[3].uw[0]) = r[2].uw[0];
                        r[2].ud[0] = 0xffffffffbf800000ull;
                        DC_FIELD(CMainChara, motionOverride, call.ram, r[3].uw[0]) = r[2].uw[0];
                        r[2].ud[0] = 0x1d50000;
                        r[4].ud[0] = 0x1d4d5d0;
                        r[5].ud[0] = sx(call.sp() + 0x30);
                        if (call.callGuest(8, 0x121830, 0x19dfbc)) // sceVu0CopyVector
                            return;
                    L19dfbc:
                        r[2].ud[0] = 0x1d50000;
                        r[4].ud[0] = 0x1d4d5e0;
                        r[5].ud[0] = sx(call.sp() + 0x50);
                        if (call.callGuest(8, 0x121830, 0x19dfd0)) // sceVu0CopyVector
                            return;
                    L19dfd0:
                        r[4].ud[0] = sx(world().interiorChara);
                        r[2].ud[0] = 0x1d50000;
                        r[5].ud[0] = 0x1d4d5d0;
                        r[25].ud[0] = sx(DC_FIELD(CMainChara, vtable, call.ram, r[4].uw[0]));
                        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x14));
                        if (call.callGuest(8, r[25].uw[0], 0x19dfec))
                            return;
                    L19dfec:
                        r[4].ud[0] = sx(world().interiorChara);
                        r[1].ud[0] = 0x1d50000;
                        f[12] = editInFixCharaRot(call.ram).x;
                        r[1].ud[0] = 0x1d50000;
                        f[13] = editInFixCharaRot(call.ram).y;
                        r[1].ud[0] = 0x1d50000;
                        f[14] = editInFixCharaRot(call.ram).z;
                        r[25].ud[0] = sx(DC_FIELD(CMainChara, vtable, call.ram, r[4].uw[0]));
                        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x30));
                        if (call.callGuest(8, r[25].uw[0], 0x19e018))
                            return;
                    L19e018:
                        r[4].ud[0] = sx(world().interiorChara);
                        r[25].ud[0] = sx(DC_FIELD(CMainChara, vtable, call.ram, r[4].uw[0]));
                        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x8));
                        if (call.callGuest(8, r[25].uw[0], 0x19e02c))
                            return;
                    L19e02c:
                        r[4].ud[0] = sx(world().interiorChara);
                        r[5].ud[0] = sx(0xffffffff);
                        r[25].ud[0] = sx(DC_FIELD(CMainChara, vtable, call.ram, r[4].uw[0]));
                        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x94));
                        if (call.callGuest(8, r[25].uw[0], 0x19e044))
                            return;
                    L19e044:
                        r[2].ud[0] = 1;
                        world().interiorGameMode = r[2].uw[0];
                        f[12] = 0;
                        f[13] = f[12];
                        f[14] = f[12];
                        r[4].ud[0] = 0x64;
                        if (call.callGuest(8, 0x189790, 0x19e068)) // EdFadeOut
                            return;
                    }
                }
            }
        }
    L19e068:
        call.close(0x70, saves);
    }
    DC_RESUMES(0x19dcf0, 0x19dd90, 0x19ddb0, 0x19dde4, 0x19de00, 0x19de18, 0x19de30, 0x19de58, 0x19de68, 0x19de88,
               0x19deb0, 0x19ded8, 0x19df20, 0x19df38, 0x19df48, 0x19df5c, 0x19df8c, 0x19dfbc, 0x19dfd0, 0x19dfec,
               0x19e018, 0x19e02c, 0x19e044, 0x19e068);

    // int EditInLoop(): an interior's frame by its GameMode: the characters, the camera, the talk and the events, the
    // door out, the map jumps; MainDraw. 99 to leave.
    DC_ROUTINE(0x19c2b0, "EditInLoop__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x19c2d8: goto L19c2d8;
        case 0x19c2e8: goto L19c2e8;
        case 0x19c2fc: goto L19c2fc;
        case 0x19c310: goto L19c310;
        case 0x19c320: goto L19c320;
        case 0x19c348: goto L19c348;
        case 0x19c360: goto L19c360;
        case 0x19c390: goto L19c390;
        case 0x19c3c0: goto L19c3c0;
        case 0x19c3d8: goto L19c3d8;
        case 0x19c430: goto L19c430;
        case 0x19c444: goto L19c444;
        case 0x19c41c: goto L19c41c;
        case 0x19c464: goto L19c464;
        case 0x19c4a4: goto L19c4a4;
        case 0x19c4b0: goto L19c4b0;
        case 0x19c4dc: goto L19c4dc;
        case 0x19c6f4: goto L19c6f4;
        case 0x19c880: goto L19c880;
        case 0x19c8c8: goto L19c8c8;
        case 0x19c590: goto L19c590;
        case 0x19cd94: goto L19cd94;
        case 0x19cbd8: goto L19cbd8;
        case 0x19ccb4: goto L19ccb4;
        case 0x19c4f0: goto L19c4f0;
        case 0x19c4fc: goto L19c4fc;
        case 0x19c534: goto L19c534;
        case 0x19c540: goto L19c540;
        case 0x19c550: goto L19c550;
        case 0x19c508: goto L19c508;
        case 0x19c574: goto L19c574;
        case 0x19c5c0: goto L19c5c0;
        case 0x19c5e0: goto L19c5e0;
        case 0x19c62c: goto L19c62c;
        case 0x19c698: goto L19c698;
        case 0x19c6ac: goto L19c6ac;
        case 0x19c6c0: goto L19c6c0;
        case 0x19c6d4: goto L19c6d4;
        case 0x19c6e0: goto L19c6e0;
        case 0x19c6e8: goto L19c6e8;
        case 0x19c724: goto L19c724;
        case 0x19c738: goto L19c738;
        case 0x19c74c: goto L19c74c;
        case 0x19c768: goto L19c768;
        case 0x19c794: goto L19c794;
        case 0x19c7ac: goto L19c7ac;
        case 0x19c7e4: goto L19c7e4;
        case 0x19c7f0: goto L19c7f0;
        case 0x19c800: goto L19c800;
        case 0x19c7b8: goto L19c7b8;
        case 0x19c850: goto L19c850;
        case 0x19c860: goto L19c860;
        case 0x19c894: goto L19c894;
        case 0x19c8ac: goto L19c8ac;
        case 0x19c8dc: goto L19c8dc;
        case 0x19c928: goto L19c928;
        case 0x19c93c: goto L19c93c;
        case 0x19c950: goto L19c950;
        case 0x19c968: goto L19c968;
        case 0x19c9a0: goto L19c9a0;
        case 0x19c9ac: goto L19c9ac;
        case 0x19c9bc: goto L19c9bc;
        case 0x19c974: goto L19c974;
        case 0x19c9d4: goto L19c9d4;
        case 0x19c9e8: goto L19c9e8;
        case 0x19ca00: goto L19ca00;
        case 0x19ca30: goto L19ca30;
        case 0x19ca44: goto L19ca44;
        case 0x19ca50: goto L19ca50;
        case 0x19ca5c: goto L19ca5c;
        case 0x19ca78: goto L19ca78;
        case 0x19ca94: goto L19ca94;
        case 0x19caa8: goto L19caa8;
        case 0x19cabc: goto L19cabc;
        case 0x19cac4: goto L19cac4;
        case 0x19cb54: goto L19cb54;
        case 0x19cb60: goto L19cb60;
        case 0x19cb78: goto L19cb78;
        case 0x19cbcc: goto L19cbcc;
        case 0x19cc08: goto L19cc08;
        case 0x19cc1c: goto L19cc1c;
        case 0x19cc90: goto L19cc90;
        case 0x19cc9c: goto L19cc9c;
        case 0x19cc28: goto L19cc28;
        case 0x19ccc4: goto L19ccc4;
        case 0x19ccd8: goto L19ccd8;
        case 0x19cce0: goto L19cce0;
        case 0x19ccf0: goto L19ccf0;
        case 0x19cd6c: goto L19cd6c;
        case 0x19cd78: goto L19cd78;
        case 0x19cd08: goto L19cd08;
        case 0x19cdbc: goto L19cdbc;
        case 0x19cdcc: goto L19cdcc;
        case 0x19cde4: goto L19cde4;
        case 0x19cdf4: goto L19cdf4;
        case 0x19ce04: goto L19ce04;
        case 0x19ce14: goto L19ce14;
        case 0x19ce24: goto L19ce24;
        case 0x19ce30: goto L19ce30;
        case 0x19ce88: goto L19ce88;
        case 0x19cea0: goto L19cea0;
        case 0x19ceb0: goto L19ceb0;
        case 0x19cedc: goto L19cedc;
        case 0x19ceec: goto L19ceec;
        case 0x19cf04: goto L19cf04;
        case 0x19cf20: goto L19cf20;
        case 0x19cf4c: goto L19cf4c;
        case 0x19cf5c: goto L19cf5c;
        case 0x19cf8c: goto L19cf8c;
        case 0x19cf98: goto L19cf98;
        case 0x19cfb4: goto L19cfb4;
        case 0x19cfe8: goto L19cfe8;
        case 0x19d000: goto L19d000;
        case 0x19d0ac: goto L19d0ac;
        case 0x19d0bc: goto L19d0bc;
        case 0x19d0e4: goto L19d0e4;
        case 0x19d0f4: goto L19d0f4;
        case 0x19d120: goto L19d120;
        case 0x19d168: goto L19d168;
        case 0x19d188: goto L19d188;
        case 0x19d194: goto L19d194;
        case 0x19d1ec: goto L19d1ec;
        case 0x19d1f8: goto L19d1f8;
        case 0x19d224: goto L19d224;
        case 0x19d254: goto L19d254;
        case 0x19d298: goto L19d298;
        default: break;
        }
        call.open(0x230, saves);
        word(call, call.sp() + 0xc) = f[23];
        word(call, call.sp() + 0x8) = f[22];
        word(call, call.sp() + 0x4) = f[21];
        word(call, call.sp()) = f[20];
        if (call.callGuest(8, 0x173640, 0x19c2d8)) // EdSystemMesCheck
            return;
    L19c2d8:
        if (r[2].ud[0] == 0)
        {
            if (call.callGuest(8, 0x173210, 0x19c2e8)) // EdCheckItemOver
                return;
        L19c2e8:
            if (r[2].ud[0] == 0)
                goto L19c304;
        }
        r[4] = {};
        if (call.callGuest(8, 0x1697f0, 0x19c2fc)) // EdSetKeyMode
            return;
    L19c2fc:
        goto L19c310;
    L19c304:
        r[4].ud[0] = 0xffff;
        if (call.callGuest(8, 0x1697f0, 0x19c310)) // EdSetKeyMode
            return;
    L19c310:
        r[4].ud[0] = 0x800;
        r[5].ud[0] = 4;
        if (call.callGuest(8, 0x169990, 0x19c320)) // EdPadDown
            return;
    L19c320:
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = 1;
            w.interiorEvents[1] = r[2].uw[0];
        }
        r[2].ud[0] = 0x40400000;
        f[1] = r[2].uw[0];
        f[0] = w.interiorScale;
        f[12] = bozo::fdiv(call.ctx, f[0], f[1]);
        if (call.callGuest(8, 0x1110b0, 0x19c348)) // fptosi
            return;
    L19c348:
        r[3].ud[0] = sx(w.interiorGameMode);
        r[2].ud[0] = 0xe;
        if (r[3].ud[0] != r[2].ud[0])
        {
            if (call.callGuest(8, 0x16a120, 0x19c360)) // EdCheckViewMode
                return;
        L19c360:
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = 0x40a00000;
                f[13] = r[2].uw[0];
                r[2].ud[0] = 0xffff;
                f[0] = r[2].uw[0];
                f[14] = bozo::ps2f::fromInt(f[0]);
                r[2].ud[0] = sx(world().interiorInfo);
                f[12] = DC_FIELD(InteriorInfo, projection, call.ram, r[2].uw[0]);
                if (call.callGuest(8, 0x12d6e0, 0x19c390)) // MGSetRenderInfo
                    return;
            L19c390:
                goto L19c3c0;
            }
            r[2].ud[0] = 0x44160000;
            f[12] = r[2].uw[0];
            r[2].ud[0] = 0x40800000;
            f[13] = r[2].uw[0];
            r[2].ud[0] = 0xffff;
            f[0] = r[2].uw[0];
            f[14] = bozo::ps2f::fromInt(f[0]);
            if (call.callGuest(8, 0x12d6e0, 0x19c3c0)) // MGSetRenderInfo
                return;
        }
    L19c3c0:
        r[4].ud[0] = sx(world().interiorChara);
        r[5].ud[0] = sx(call.sp() + 0x80);
        r[25].ud[0] = sx(DC_FIELD(CMainChara, vtable, call.ram, r[4].uw[0]));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xa0));
        if (call.callGuest(8, r[25].uw[0], 0x19c3d8))
            return;
    L19c3d8:
        r[3].ud[0] = sx(w.interiorGameMode);
        r[2].ud[0] = 5;
        if (r[3].ud[0] != r[2].ud[0])
        {
            r[2].ud[0] = 7;
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = 6;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    goto L19c408;
                L19c408:
                    r[2].ud[0] = sx(world().interiorInfo);
                    r[17].ud[0] = sx(r[2].uw[0] + 0xb30);
                    r[16] = {};
                    goto L19c44c;
                L19c41c:
                    r[4].ud[0] = sx(word(call, r[17].uw[0] + 0x88));
                    if (sd(r[4].ud[0]) <= 0)
                        goto L19c438;
                    if (call.callGuest(8, 0x178050, 0x19c430)) // EdGetMapFlag
                        return;
                L19c430:
                    if (r[2].ud[0] == 0)
                    {
                    L19c438:
                        r[4] = r[17];
                        if (call.callGuest(8, 0x1661e0, 0x19c444)) // ObjAnimePlay
                            return;
                    }
                L19c444:
                    r[16].ud[0] = sx(r[16].uw[0] + 0x1);
                    r[17].ud[0] = sx(r[17].uw[0] + 0x90);
                L19c44c:
                    r[2].ud[0] = sx(w.interiorObjAnimes);
                    r[2].ud[0] = sd(r[16].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                    if (r[2].ud[0] != 0)
                    {
                        if (call.checkpoint(32, 0x19c41c))
                            return;
                        goto L19c41c;
                    }
                    if (call.callGuest(8, 0x19dae0, 0x19c464)) // StepWater
                        return;
                }
            }
        }
    L19c464:
        r[2].ud[0] = sx(w.interiorFreeCamera);
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = sx(w.interiorBoxes);
            if (sd(r[2].ud[0]) > 0)
            {
                r[2].ud[0] = sx(w.interiorGameMode);
                if (r[2].ud[0] == 0)
                {
                    r[1].ud[0] = 0x1d50000;
                    r[4].ud[0] = sx(interiorMapParts(call.ram).frame);
                    r[2].ud[0] = 0x1d50000;
                    r[5].ud[0] = 0x1d53ab0;
                    r[6].ud[0] = sx(world().interiorChara);
                    if (call.callGuest(8, 0x19e520, 0x19c4a4)) // SetCameraPos
                        return;
                }
            }
        }
    L19c4a4:
        r[4] = {};
        if (call.callGuest(8, 0x17cbe0, 0x19c4b0)) // EdSetCharaCursor
            return;
    L19c4b0:
        r[4].ud[0] = sx(w.interiorGameMode);
        r[1].ud[0] = r[4].ud[0] < 0x8 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[3].ud[0] = 0x29b2f0;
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
                case 0x19c4dc: goto L19c4dc;
                case 0x19c6f4: goto L19c6f4;
                case 0x19c880: goto L19c880;
                case 0x19c8c8: goto L19c8c8;
                case 0x19c590: goto L19c590;
                case 0x19cd94: goto L19cd94;
                case 0x19cbd8: goto L19cbd8;
                case 0x19ccb4: goto L19ccb4;
                default: break;
                }
                call.tailCall(target); // none of the cases: dispatched (bozo_call_indirect)
                return;
            }
        L19c4dc:
            r[2].ud[0] = sx(w.interiorEvents[3]);
            if (sd(r[2].ud[0]) > 0)
            {
                if (call.callGuest(8, 0x19dcf0, 0x19c4f0)) // MoveCharacter
                    return;
            }
        L19c4f0:
            r[4].ud[0] = 1;
            if (call.callGuest(8, 0x17cbe0, 0x19c4fc)) // EdSetCharaCursor
                return;
        L19c4fc:
            r[16] = {};
            goto L19c554;
        L19c508:
            r[2].ud[0] = sx(r[16].uw[0] << 5);
            r[3].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[3].ud[0] = sx(r[2].uw[0] << 5);
            r[2].ud[0] = 0x1d20000;
            r[2].ud[0] = 0x1d25b90;
            r[17].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[4] = r[17];
            if (call.callGuest(8, 0x155fb0, 0x19c534)) // CNPCharacter::Step
                return;
        L19c534:
            r[4] = r[17];
            if (call.callGuest(8, 0x1560f0, 0x19c540)) // CNPCharacter::ShadowStep
                return;
        L19c540:
            r[4] = r[17];
            r[5] = {};
            if (call.callGuest(8, 0x138e50, 0x19c550)) // CCharacter::ClothStep
                return;
        L19c550:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L19c554:
            r[2].ud[0] = sd(r[16].ud[0]) < 10 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x19c508))
                    return;
                goto L19c508;
            }
            r[2].ud[0] = 0x1d50000;
            r[2].ud[0] = 0x1d53ab0;
            w.interiorCamera = r[2].uw[0];
            if (call.callGuest(8, 0x16a120, 0x19c574)) // EdCheckViewMode
                return;
        L19c574:
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = 0x1d50000;
                r[2].ud[0] = 0x1d543b0;
                w.interiorCamera = r[2].uw[0];
                goto L19cd94;
            L19c590:
                r[2].ud[0] = 0x1d50000;
                r[2].ud[0] = 0x1d540b0;
                w.interiorCamera = r[2].uw[0];
                word(call, call.sp() + 0x200) = 0;
                word(call, call.sp() + 0x204) = 0;
                word(call, call.sp() + 0x208) = 0;
                r[4].ud[0] = sx(world().interiorChara);
                r[5].ud[0] = sx(call.sp() + 0x200);
                r[25].ud[0] = sx(DC_FIELD(CMainChara, vtable, call.ram, r[4].uw[0]));
                r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x1c));
                if (call.callGuest(8, r[25].uw[0], 0x19c5c0))
                    return;
            L19c5c0:
                f[0] = w.interiorScale;
                r[1].ud[0] = 0x1d40000;
                edEventInfo(call.ram).nowTime = f[0];
                r[2].ud[0] = 0x1d50000;
                r[4].ud[0] = 0x1d540b0;
                r[5] = {};
                if (call.callGuest(8, 0x197ad0, 0x19c5e0)) // EdEventMode
                    return;
            L19c5e0:
                if (r[2].ud[0] != 0)
                {
                    w.interiorGameMode = 0;
                    r[3].ud[0] = 0x1d50000;
                    r[3].ud[0] = 0x1d53ab0;
                    w.interiorCamera = r[3].uw[0];
                    r[3].ud[0] = 7;
                    if (r[2].ud[0] == r[3].ud[0])
                    {
                        r[3].ud[0] = sx(world().mapNo);
                        r[2].ud[0] = 3;
                        if (r[3].ud[0] == r[2].ud[0])
                        {
                            r[2].ud[0] = 0x1d20000;
                            r[4].ud[0] = 0x1d1b500;
                            r[2].ud[0] = 0x2a0000;
                            r[5].ud[0] = 0x29b2c8;
                            if (call.callGuest(8, 0x105420, 0x19c62c)) // strcmp
                                return;
                        L19c62c:
                            if (r[2].ud[0] == 0)
                            {
                                r[2].ud[0] = sx(0xffffffff);
                                gpWord(call, -0x6fc8) = r[2].uw[0];
                            }
                        }
                        r[2].ud[0] = 1;
                        goto L19d29c;
                    }
                    r[3].ud[0] = 8;
                    if (r[2].ud[0] == r[3].ud[0])
                    {
                        r[2].ud[0] = 0x63;
                        goto L19d29c;
                    }
                    r[3].ud[0] = 9;
                    if (r[2].ud[0] == r[3].ud[0])
                    {
                        r[2].ud[0] = 3;
                        w.interiorGameMode = r[2].uw[0];
                    }
                    r[1].ud[0] = 0x1d40000;
                    r[2].ud[0] = sx(edEventInfo(call.ram).resetCamera);
                    if (sd(r[2].ud[0]) < 0)
                    {
                        r[2].ud[0] = 0x1d50000;
                        r[4].ud[0] = 0x1d540b0;
                        r[5].ud[0] = sx(call.sp() + 0x90);
                        if (call.callGuest(8, 0x124670, 0x19c698)) // CCamera::GetPos
                            return;
                    L19c698:
                        r[2].ud[0] = 0x1d50000;
                        r[4].ud[0] = 0x1d540b0;
                        r[5].ud[0] = sx(call.sp() + 0xa0);
                        if (call.callGuest(8, 0x1246a0, 0x19c6ac)) // CCamera::GetRef
                            return;
                    L19c6ac:
                        r[2].ud[0] = 0x1d50000;
                        r[4].ud[0] = 0x1d53ab0;
                        r[5].ud[0] = sx(call.sp() + 0x90);
                        if (call.callGuest(8, 0x124290, 0x19c6c0)) // CCamera::SetPos
                            return;
                    L19c6c0:
                        r[2].ud[0] = 0x1d50000;
                        r[4].ud[0] = 0x1d53ab0;
                        r[5].ud[0] = sx(call.sp() + 0xa0);
                        if (call.callGuest(8, 0x124310, 0x19c6d4)) // CCamera::SetRef
                            return;
                    }
                L19c6d4:
                    w.interiorMapWord = 0;
                }
                if (call.callGuest(8, 0x19e9e0, 0x19c6e0)) // VillagerCollision
                    return;
            L19c6e0:
                if (call.callGuest(8, 0x1987d0, 0x19c6e8)) // EdEventNPCStep
                    return;
            L19c6e8:
                w.interiorEvents[1] = 0;
                goto L19cd94;
            L19c6f4:
                r[2].ud[0] = 0x1d50000;
                r[2].ud[0] = 0x1d53ab0;
                w.interiorCamera = r[2].uw[0];
                word(call, call.sp() + 0xb0) = 0;
                word(call, call.sp() + 0xb4) = 0;
                word(call, call.sp() + 0xb8) = 0;
                r[4].ud[0] = sx(world().interiorChara);
                r[5].ud[0] = sx(call.sp() + 0xb0);
                r[25].ud[0] = sx(DC_FIELD(CMainChara, vtable, call.ram, r[4].uw[0]));
                r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x1c));
                if (call.callGuest(8, r[25].uw[0], 0x19c724))
                    return;
            L19c724:
                r[4].ud[0] = sx(world().interiorChara);
                r[25].ud[0] = sx(DC_FIELD(CMainChara, vtable, call.ram, r[4].uw[0]));
                r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x8));
                if (call.callGuest(8, r[25].uw[0], 0x19c738))
                    return;
            L19c738:
                r[4].ud[0] = sx(world().interiorChara);
                r[25].ud[0] = sx(DC_FIELD(CMainChara, vtable, call.ram, r[4].uw[0]));
                r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x90));
                if (call.callGuest(8, r[25].uw[0], 0x19c74c))
                    return;
            L19c74c:
                r[4].ud[0] = sx(world().interiorChara);
                r[2].ud[0] = 0x1d50000;
                r[5].ud[0] = 0x1d4d5d0;
                r[25].ud[0] = sx(DC_FIELD(CMainChara, vtable, call.ram, r[4].uw[0]));
                r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x14));
                if (call.callGuest(8, r[25].uw[0], 0x19c768))
                    return;
            L19c768:
                r[4].ud[0] = sx(world().interiorChara);
                r[1].ud[0] = 0x1d50000;
                f[12] = editInFixCharaRot(call.ram).x;
                r[1].ud[0] = 0x1d50000;
                f[13] = editInFixCharaRot(call.ram).y;
                r[1].ud[0] = 0x1d50000;
                f[14] = editInFixCharaRot(call.ram).z;
                r[25].ud[0] = sx(DC_FIELD(CMainChara, vtable, call.ram, r[4].uw[0]));
                r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x30));
                if (call.callGuest(8, r[25].uw[0], 0x19c794))
                    return;
            L19c794:
                r[4].ud[0] = sx(world().interiorChara);
                r[5] = {};
                r[25].ud[0] = sx(DC_FIELD(CMainChara, vtable, call.ram, r[4].uw[0]));
                r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x94));
                if (call.callGuest(8, r[25].uw[0], 0x19c7ac))
                    return;
            L19c7ac:
                r[16] = {};
                goto L19c804;
            L19c7b8:
                r[2].ud[0] = sx(r[16].uw[0] << 5);
                r[3].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[3].ud[0] = sx(r[2].uw[0] << 5);
                r[2].ud[0] = 0x1d20000;
                r[2].ud[0] = 0x1d25b90;
                r[17].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[4] = r[17];
                if (call.callGuest(8, 0x155fb0, 0x19c7e4)) // CNPCharacter::Step
                    return;
            L19c7e4:
                r[4] = r[17];
                if (call.callGuest(8, 0x1560f0, 0x19c7f0)) // CNPCharacter::ShadowStep
                    return;
            L19c7f0:
                r[4] = r[17];
                r[5] = {};
                if (call.callGuest(8, 0x138e50, 0x19c800)) // CCharacter::ClothStep
                    return;
            L19c800:
                r[16].ud[0] = sx(r[16].uw[0] + 0x1);
            L19c804:
                r[2].ud[0] = sd(r[16].ud[0]) < 10 ? 1 : 0;
                if (r[2].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x19c7b8))
                        return;
                    goto L19c7b8;
                }
                r[2].ud[0] = sx(w.interiorDoorWord);
                r[2].ud[0] = sx(r[2].uw[0] - 0x1);
                w.interiorDoorWord = r[2].uw[0];
                r[3].ud[0] = sx(w.interiorDoorWord);
                r[2].ud[0] = 0x64;
                if (r[3].ud[0] == r[2].ud[0])
                {
                    r[2].ud[0] = sx(gpWord(call, -0x6fc8));
                    if (sd(r[2].ud[0]) >= 0)
                    {
                        r[4].ud[0] = sx(world().interiorChara);
                        r[5].ud[0] = sx(call.sp() + 0xc0);
                        r[25].ud[0] = sx(DC_FIELD(CMainChara, vtable, call.ram, r[4].uw[0]));
                        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xa0));
                        if (call.callGuest(8, r[25].uw[0], 0x19c850))
                            return;
                    L19c850:
                        r[4].ud[0] = sx(gpWord(call, -0x6fc8));
                        r[5].ud[0] = sx(call.sp() + 0xc0);
                        if (call.callGuest(8, 0x172100, 0x19c860)) // EdDoorOpenSe
                            return;
                    }
                }
            L19c860:
                r[2].ud[0] = sx(w.interiorDoorWord);
                if (sd(r[2].ud[0]) < 0)
                {
                    w.interiorDoorWord = 0;
                    r[2].ud[0] = 2;
                    w.interiorGameMode = r[2].uw[0];
                    goto L19cd94;
                L19c880:
                    r[2].ud[0] = 0x1d50000;
                    r[2].ud[0] = 0x1d53ab0;
                    w.interiorCamera = r[2].uw[0];
                    if (call.callGuest(8, 0x171ad0, 0x19c894)) // EdStopSoundSrc
                        return;
                L19c894:
                    r[1].ud[0] = 0x1d40000;
                    r[2].ud[0] = sx(edEventInfo(call.ram).mapJumpBgmStop);
                    if (r[2].ud[0] != 0)
                    {
                        if (call.callGuest(8, 0x159c50, 0x19c8ac)) // SndBgmFadeOutStop
                            return;
                    L19c8ac:
                    }
                    else
                    {
                        r[2].ud[0] = sx(0xffffffff);
                        world().edBeforeInBgm = r[2].uw[0];
                    }
                    r[2].ud[0] = 1;
                    goto L19d29c;
                L19c8c8:
                    r[2].ud[0] = 0x1d50000;
                    r[2].ud[0] = 0x1d53ab0;
                    w.interiorCamera = r[2].uw[0];
                    if (call.callGuest(8, 0x16a120, 0x19c8dc)) // EdCheckViewMode
                        return;
                L19c8dc:
                    if (r[2].ud[0] != 0)
                    {
                        r[2].ud[0] = 0x1d50000;
                        r[2].ud[0] = 0x1d543b0;
                        w.interiorCamera = r[2].uw[0];
                    }
                    r[3].ud[0] = sx(world().interiorChara);
                    DC_FIELD(CMainChara, motionNo, call.ram, r[3].uw[0]) = 0;
                    DC_FIELD(CMainChara, motionFlags, call.ram, r[3].uw[0]) = 0;
                    r[2].ud[0] = 0xffffffffbf800000ull;
                    DC_FIELD(CMainChara, motionOverride, call.ram, r[3].uw[0]) = r[2].uw[0];
                    word(call, call.sp() + 0x210) = 0;
                    word(call, call.sp() + 0x214) = 0;
                    word(call, call.sp() + 0x218) = 0;
                    r[4].ud[0] = sx(world().interiorChara);
                    r[5].ud[0] = sx(call.sp() + 0x210);
                    r[25].ud[0] = sx(DC_FIELD(CMainChara, vtable, call.ram, r[4].uw[0]));
                    r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x1c));
                    if (call.callGuest(8, r[25].uw[0], 0x19c928))
                        return;
                L19c928:
                    r[4].ud[0] = sx(world().interiorChara);
                    r[25].ud[0] = sx(DC_FIELD(CMainChara, vtable, call.ram, r[4].uw[0]));
                    r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x8));
                    if (call.callGuest(8, r[25].uw[0], 0x19c93c))
                        return;
                L19c93c:
                    r[4].ud[0] = sx(world().interiorChara);
                    r[25].ud[0] = sx(DC_FIELD(CMainChara, vtable, call.ram, r[4].uw[0]));
                    r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x90));
                    if (call.callGuest(8, r[25].uw[0], 0x19c950))
                        return;
                L19c950:
                    r[4].ud[0] = sx(world().interiorChara);
                    r[5] = {};
                    r[25].ud[0] = sx(DC_FIELD(CMainChara, vtable, call.ram, r[4].uw[0]));
                    r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x94));
                    if (call.callGuest(8, r[25].uw[0], 0x19c968))
                        return;
                L19c968:
                    r[16] = {};
                    goto L19c9c0;
                L19c974:
                    r[2].ud[0] = sx(r[16].uw[0] << 5);
                    r[3].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
                    r[2].ud[0] = sx(r[3].uw[0] << 2);
                    r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                    r[3].ud[0] = sx(r[2].uw[0] << 5);
                    r[2].ud[0] = 0x1d20000;
                    r[2].ud[0] = 0x1d25b90;
                    r[17].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[4] = r[17];
                    if (call.callGuest(8, 0x155fb0, 0x19c9a0)) // CNPCharacter::Step
                        return;
                L19c9a0:
                    r[4] = r[17];
                    if (call.callGuest(8, 0x1560f0, 0x19c9ac)) // CNPCharacter::ShadowStep
                        return;
                L19c9ac:
                    r[4] = r[17];
                    r[5] = {};
                    if (call.callGuest(8, 0x138e50, 0x19c9bc)) // CCharacter::ClothStep
                        return;
                L19c9bc:
                    r[16].ud[0] = sx(r[16].uw[0] + 0x1);
                L19c9c0:
                    r[2].ud[0] = sd(r[16].ud[0]) < 10 ? 1 : 0;
                    if (r[2].ud[0] != 0)
                    {
                        if (call.checkpoint(32, 0x19c974))
                            return;
                        goto L19c974;
                    }
                    if (call.callGuest(8, 0x199070, 0x19c9d4)) // EdNowTalkChara
                        return;
                L19c9d4:
                    r[16] = r[2];
                    r[4].ud[0] = sx(world().interiorChara);
                    r[5] = r[16];
                    if (call.callGuest(8, 0x156bb0, 0x19c9e8)) // CObject::GetDistance
                        return;
                L19c9e8:
                    f[20] = f[0];
                    r[4].ud[0] = sx(world().interiorChara);
                    r[5] = r[16];
                    r[6].ud[0] = sx(call.sp() + 0xd0);
                    if (call.callGuest(8, 0x156c10, 0x19ca00)) // CObject::GetDir
                        return;
                L19ca00:
                    f[1] = word(call, r[16].uw[0] + 0xb4);
                    f[0] = gpWord(call, -0x7e30);
                    f[1] = bozo::fadd(call.ctx, f[0], f[1]);
                    f[0] = word(call, call.sp() + 0xd4);
                    f[1] = bozo::fadd(call.ctx, f[1], f[0]);
                    r[2].ud[0] = sx(world().interiorChara);
                    f[0] = DC_FIELD(CMainChara, wordB4, call.ram, r[2].uw[0]);
                    f[0] = f[0] ^ 0x80000000;
                    f[12] = bozo::fadd(call.ctx, f[0], f[1]);
                    f[13] = f[20];
                    if (call.callGuest(8, 0x11dd40, 0x19ca30)) // atan2f
                        return;
                L19ca30:
                    f[20] = f[0] ^ 0x80000000;
                    f[12] = word(call, call.sp() + 0xd0);
                    f[13] = word(call, call.sp() + 0xd8);
                    if (call.callGuest(8, 0x11dd40, 0x19ca44)) // atan2f
                        return;
                L19ca44:
                    f[21] = f[0];
                    if (call.callGuest(8, 0x16a130, 0x19ca50)) // EdAGetViewAngleH
                        return;
                L19ca50:
                    f[22] = f[0];
                    if (call.callGuest(8, 0x16a140, 0x19ca5c)) // EdAGetViewAngleV
                        return;
                L19ca5c:
                    f[23] = f[0];
                    f[12] = f[22];
                    f[13] = f[21];
                    f[14] = gpWord(call, -0x7d6c);
                    r[4] = {};
                    if (call.callGuest(8, 0x1239d0, 0x19ca78)) // AngleInterpolate
                        return;
                L19ca78:
                    f[22] = f[0];
                    f[12] = f[23];
                    f[13] = f[20];
                    f[14] = gpWord(call, -0x7e10);
                    r[4] = {};
                    if (call.callGuest(8, 0x1239d0, 0x19ca94)) // AngleInterpolate
                        return;
                L19ca94:
                    f[23] = f[0];
                    f[12] = f[22];
                    f[13] = f[23];
                    if (call.callGuest(8, 0x16a150, 0x19caa8)) // EdASetViewAngle
                        return;
                L19caa8:
                    r[2].ud[0] = 0x1d50000;
                    r[4].ud[0] = 0x1d543b0;
                    r[5].ud[0] = sx(world().interiorChara);
                    if (call.callGuest(8, 0x169ff0, 0x19cabc)) // EdEyeCamera
                        return;
                L19cabc:
                    if (call.callGuest(8, 0x16a120, 0x19cac4)) // EdCheckViewMode
                        return;
                L19cac4:
                    if (r[2].ud[0] != 0)
                    {
                        f[1] = bozo::fsub(call.ctx, f[22], f[21]);
                        f[0] = 0;
                        {
                            const bool c = bozo::ps2f::lt(f[1], f[0]);
                            call.leaveCondition(c);
                            if (!c)
                                goto L19caf4;
                        }
                        f[1] = f[1] ^ 0x80000000;
                        goto L19caf4;
                    L19caf4:
                        f[0] = gpWord(call, -0x7f5c);
                        {
                            const bool c = bozo::ps2f::lt(f[1], f[0]);
                            call.leaveCondition(c);
                            if (!c)
                                goto L19cd94;
                        }
                        f[1] = bozo::fsub(call.ctx, f[23], f[20]);
                        f[0] = 0;
                        {
                            const bool c = bozo::ps2f::lt(f[1], f[0]);
                            call.leaveCondition(c);
                            if (!c)
                                goto L19cb30;
                        }
                        f[1] = f[1] ^ 0x80000000;
                        goto L19cb30;
                    L19cb30:
                        f[0] = gpWord(call, -0x7f5c);
                        {
                            const bool c = bozo::ps2f::lt(f[1], f[0]);
                            call.leaveCondition(c);
                            if (!c)
                                goto L19cd94;
                        }
                    }
                    f[12] = f[21];
                    f[13] = f[20];
                    if (call.callGuest(8, 0x16a150, 0x19cb54)) // EdASetViewAngle
                        return;
                L19cb54:
                    word(call, call.sp() + 0x22c) = 0;
                    if (call.callGuest(8, 0x16a120, 0x19cb60)) // EdCheckViewMode
                        return;
                L19cb60:
                    r[4].ud[0] = sx(world().interiorChara);
                    r[5] = {};
                    r[6] = r[2];
                    r[7].ud[0] = sx(call.sp() + 0x22c);
                    if (call.callGuest(8, 0x199090, 0x19cb78)) // EdTalkMode
                        return;
                L19cb78:
                    if (r[2].ud[0] != 0)
                    {
                        r[3].ud[0] = 2;
                        if (r[2].ud[0] == r[3].ud[0])
                        {
                            r[3].ud[0] = 3;
                            w.interiorEvents[0] = r[3].uw[0];
                        }
                        r[3].ud[0] = 3;
                        if (r[2].ud[0] == r[3].ud[0])
                        {
                            r[3].ud[0] = 4;
                            w.interiorEvents[0] = r[3].uw[0];
                        }
                        r[3].ud[0] = 4;
                        if (r[2].ud[0] == r[3].ud[0])
                        {
                            r[4].ud[0] = sx(word(call, call.sp() + 0x22c));
                            if (sd(r[4].ud[0]) > 0)
                            {
                                r[5].ud[0] = sx(w.interiorCamera);
                                if (call.callGuest(8, 0x19bc40, 0x19cbcc)) // RunEvent
                                    return;
                            }
                        }
                    L19cbcc:
                        w.interiorGameMode = 0;
                        goto L19cd94;
                    L19cbd8:
                        r[3].ud[0] = sx(world().interiorChara);
                        r[2].ud[0] = sx(DC_FIELD(CMainChara, motionNo, call.ram, r[3].uw[0]));
                        DC_FIELD(CMainChara, motionNo, call.ram, r[3].uw[0]) = r[2].uw[0];
                        r[2].ud[0] = 1;
                        DC_FIELD(CMainChara, motionFlags, call.ram, r[3].uw[0]) = r[2].uw[0];
                        r[2].ud[0] = 0xffffffffbf800000ull;
                        DC_FIELD(CMainChara, motionOverride, call.ram, r[3].uw[0]) = r[2].uw[0];
                        r[4].ud[0] = sx(world().interiorChara);
                        r[25].ud[0] = sx(DC_FIELD(CMainChara, vtable, call.ram, r[4].uw[0]));
                        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x8));
                        if (call.callGuest(8, r[25].uw[0], 0x19cc08))
                            return;
                    L19cc08:
                        r[4].ud[0] = sx(world().interiorChara);
                        r[25].ud[0] = sx(DC_FIELD(CMainChara, vtable, call.ram, r[4].uw[0]));
                        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x90));
                        if (call.callGuest(8, r[25].uw[0], 0x19cc1c))
                            return;
                    L19cc1c:
                        r[16] = {};
                        goto L19cca0;
                    L19cc28:
                        r[2].ud[0] = sx(r[16].uw[0] << 5);
                        r[3].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
                        r[2].ud[0] = sx(r[3].uw[0] << 2);
                        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                        r[4].ud[0] = sx(r[2].uw[0] << 5);
                        r[2].ud[0] = 0x1d20000;
                        r[2].ud[0] = 0x1d267f8;
                        r[3].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
                        r[2].ud[0] = sx(word(call, r[3].uw[0]));
                        word(call, r[3].uw[0]) = r[2].uw[0];
                        r[3].ud[0] = 1;
                        r[2].ud[0] = 0x1d20000;
                        r[2].ud[0] = 0x1d267f4;
                        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
                        word(call, r[2].uw[0]) = r[3].uw[0];
                        r[3].ud[0] = 0xffffffffbf800000ull;
                        r[2].ud[0] = 0x1d20000;
                        r[2].ud[0] = 0x1d267f0;
                        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
                        word(call, r[2].uw[0]) = r[3].uw[0];
                        r[2].ud[0] = 0x1d20000;
                        r[2].ud[0] = 0x1d25b90;
                        r[17].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
                        r[4] = r[17];
                        if (call.callGuest(8, 0x155fb0, 0x19cc90)) // CNPCharacter::Step
                            return;
                    L19cc90:
                        r[4] = r[17];
                        if (call.callGuest(8, 0x1560f0, 0x19cc9c)) // CNPCharacter::ShadowStep
                            return;
                    L19cc9c:
                        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
                    L19cca0:
                        r[2].ud[0] = sd(r[16].ud[0]) < 10 ? 1 : 0;
                        if (r[2].ud[0] != 0)
                        {
                            if (call.checkpoint(32, 0x19cc28))
                                return;
                            goto L19cc28;
                        }
                        goto L19cd94;
                    L19ccb4:
                        r[2].ud[0] = sx(0xffffffff);
                        w.mapEscape = r[2].uw[0];
                        if (call.callGuest(8, 0x172f80, 0x19ccc4)) // EdMenuMode
                            return;
                    L19ccc4:
                        if (r[2].ud[0] != 0)
                        {
                            w.interiorGameMode = 0;
                            if (call.callGuest(8, 0x172f30, 0x19ccd8)) // EdExitMenu
                                return;
                        L19ccd8:
                            if (call.callGuest(8, 0x1f3fd0, 0x19cce0)) // GetInteriorOutFlag
                                return;
                        L19cce0:
                            if (r[2].ud[0] != 0)
                            {
                                if (call.callGuest(8, 0x169d80, 0x19ccf0)) // EdViewModeOff
                                    return;
                            L19ccf0:
                                r[2].ud[0] = 1;
                                goto L19d29c;
                            }
                            r[16] = {};
                            goto L19cd7c;
                        L19cd08:
                            r[2].ud[0] = sx(r[16].uw[0] << 5);
                            r[3].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
                            r[2].ud[0] = sx(r[3].uw[0] << 2);
                            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                            r[4].ud[0] = sx(r[2].uw[0] << 5);
                            r[2].ud[0] = 0x1d20000;
                            r[2].ud[0] = 0x1d267f8;
                            r[3].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
                            r[2].ud[0] = sx(word(call, r[3].uw[0]));
                            word(call, r[3].uw[0]) = r[2].uw[0];
                            r[2].ud[0] = 0x1d20000;
                            r[2].ud[0] = 0x1d267f4;
                            r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
                            word(call, r[2].uw[0]) = 0;
                            r[3].ud[0] = 0xffffffffbf800000ull;
                            r[2].ud[0] = 0x1d20000;
                            r[2].ud[0] = 0x1d267f0;
                            r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
                            word(call, r[2].uw[0]) = r[3].uw[0];
                            r[2].ud[0] = 0x1d20000;
                            r[2].ud[0] = 0x1d25b90;
                            r[17].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
                            r[4] = r[17];
                            if (call.callGuest(8, 0x155fb0, 0x19cd6c)) // CNPCharacter::Step
                                return;
                        L19cd6c:
                            r[4] = r[17];
                            if (call.callGuest(8, 0x1560f0, 0x19cd78)) // CNPCharacter::ShadowStep
                                return;
                        L19cd78:
                            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
                        L19cd7c:
                            r[2].ud[0] = sd(r[16].ud[0]) < 10 ? 1 : 0;
                            if (r[2].ud[0] != 0)
                            {
                                if (call.checkpoint(32, 0x19cd08))
                                    return;
                                goto L19cd08;
                            }
                            r[2] = {};
                            goto L19d29c;
                        }
                    }
                }
            }
        }
    L19cd94:
        r[1].ud[0] = 0x1d40000;
        r[2].ud[0] = sx(edEventInfo(call.ram).lightChanged);
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = 0x1d40000;
            r[4].ud[0] = 0x1d3d500;
            r[2].ud[0] = 0x1d40000;
            r[5].ud[0] = 0x1d3d540;
            if (call.callGuest(8, 0x12dc20, 0x19cdbc)) // MGSetPLight
                return;
        L19cdbc:
            r[2].ud[0] = 0x1d40000;
            r[4].ud[0] = 0x1d3d580;
            if (call.callGuest(8, 0x12dd00, 0x19cdcc)) // MGSetAmbient
                return;
        }
    L19cdcc:
        r[4].ud[0] = sx(w.interiorCamera);
        r[5].ud[0] = 1;
        r[25].ud[0] = sx(DC_FIELD(CCamera, vtable, call.ram, r[4].uw[0]));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x8));
        if (call.callGuest(8, r[25].uw[0], 0x19cde4))
            return;
    L19cde4:
        r[4].ud[0] = sx(w.interiorCamera);
        r[5].ud[0] = sx(call.sp() + 0x40);
        if (call.callGuest(8, 0x1243e0, 0x19cdf4)) // CCamera::GetCameraMatrix
            return;
    L19cdf4:
        r[4].ud[0] = sx(w.interiorCamera);
        r[5].ud[0] = sx(call.sp() + 0xe0);
        if (call.callGuest(8, 0x124670, 0x19ce04)) // CCamera::GetPos
            return;
    L19ce04:
        r[4].ud[0] = sx(w.interiorCamera);
        r[5].ud[0] = sx(call.sp() + 0xf0);
        if (call.callGuest(8, 0x1243a0, 0x19ce14)) // CCamera::GetDir
            return;
    L19ce14:
        r[4].ud[0] = sx(call.sp() + 0x40);
        r[5].ud[0] = sx(call.sp() + 0xe0);
        if (call.callGuest(8, 0x12dfa0, 0x19ce24)) // MGSetViewMatrix
            return;
    L19ce24:
        r[4] = {};
        goto L19ce60;
    L19ce30:
        r[2].ud[0] = sx(r[4].uw[0] << 3);
        r[3].ud[0] = sx(r[2].uw[0] - r[4].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] << 5);
        r[2].ud[0] = 0x1d50000;
        r[2].ud[0] = 0x1d4d5f0;
        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[4].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
        word(call, r[2].uw[0] + 0x100) = r[3].uw[0];
        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
    L19ce60:
        r[5].ud[0] = sx(world().interiorPartsNum);
        r[2].ud[0] = sd(r[4].ud[0]) < sd(r[5].ud[0]) ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x19ce30))
                return;
            goto L19ce30;
        }
        f[12] = w.interiorScale;
        r[4].ud[0] = sx(call.sp() + 0x100);
        r[6].ud[0] = sx(call.sp() + 0xe0);
        r[7].ud[0] = sx(call.sp() + 0xf0);
        if (call.callGuest(8, 0x171d20, 0x19ce88)) // EdSetSoundSrcVol
            return;
    L19ce88:
        r[3].ud[0] = sx(w.interiorGameMode);
        r[2].ud[0] = 7;
        if (r[3].ud[0] != r[2].ud[0])
        {
            if (call.callGuest(8, 0x19d2d0, 0x19cea0)) // MainDraw
                return;
        L19cea0:
        }
        else
        {
            if (call.callGuest(8, 0x189860, 0x19ceb0)) // EdFadeInOut
                return;
        }
    L19ceb0:
        r[3].ud[0] = sx(w.interiorGameMode);
        r[2].ud[0] = 6;
        if (r[3].ud[0] == r[2].ud[0])
        {
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = 0x29b2d0;
            r[6].ud[0] = sx(0xffffffff);
            if (call.callGuest(8, 0x1312d0, 0x19cedc)) // CTextureManager::GetTexture
                return;
        L19cedc:
            r[4].ud[0] = sx(w.interiorCamera);
            r[5] = r[2];
            if (call.callGuest(8, 0x172d30, 0x19ceec)) // EdInitModeFinish
                return;
        L19ceec:
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = 7;
                w.interiorGameMode = r[2].uw[0];
            }
        }
        if (call.callGuest(8, 0x173e70, 0x19cf04)) // EdSaveFrameImageTask
            return;
    L19cf04:
        r[2].ud[0] = sx(w.interiorGameMode);
        if (r[2].ud[0] == 0)
        {
            r[4].ud[0] = 0x10;
            r[5].ud[0] = 1;
            if (call.callGuest(8, 0x169990, 0x19cf20)) // EdPadDown
                return;
        L19cf20:
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = sx(w.interiorEvents[3]);
                r[1].ud[0] = sd(r[2].ud[0]) < 2 ? 1 : 0;
                if (r[1].ud[0] == 0)
                    goto L19cf64;
            }
            r[2].ud[0] = sx(w.interiorEvents[0]);
            if (r[2].ud[0] == 0)
            {
                if (call.callGuest(8, 0x160110, 0x19cf4c)) // SystemMesCheck
                    return;
            L19cf4c:
                if (r[2].ud[0] != 0)
                    goto L19cfbc;
                if (call.callGuest(8, 0x173210, 0x19cf5c)) // EdCheckItemOver
                    return;
            L19cf5c:
                if (r[2].ud[0] == 0)
                    goto L19cfbc;
            }
        L19cf64:
            r[16].ud[0] = 2;
            r[5].ud[0] = sx(w.interiorEvents[0]);
            if (r[5].ud[0] != 0)
            {
                r[16] = r[5];
                w.interiorEvents[0] = 0;
                r[2].ud[0] = 0x2a0000;
                r[4].ud[0] = 0x29b2e0;
                if (call.callGuest(8, 0x104698, 0x19cf8c)) // printf
                    return;
            }
        L19cf8c:
            r[4] = r[16];
            if (call.callGuest(8, 0x172cd0, 0x19cf98)) // EdInitMenu
                return;
        L19cf98:
            if (r[2].ud[0] != 0)
            {
                r[4].ud[0] = 1;
                r[5].ud[0] = sx(0xffffffff);
                r[6] = {};
                if (call.callGuest(8, 0x15a6b0, 0x19cfb4)) // SndSePlay
                    return;
            L19cfb4:
                r[2].ud[0] = 6;
                w.interiorGameMode = r[2].uw[0];
            }
        }
    L19cfbc:
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(w.interiorEventClearDelaySet));
        if (r[2].ud[0] == 0)
        {
            w.interiorEventClearDelay = 0;
            r[2].ud[0] = 1;
            w.interiorEventClearDelaySet = static_cast<uint8_t>(r[2].uw[0]);
        }
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x80;
        if (call.callGuest(8, 0x12b8b0, 0x19cfe8)) // CGamePad::Down2
            return;
    L19cfe8:
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = 4;
            w.interiorEventClearDelay = r[2].uw[0];
            if (call.callGuest(8, 0x197810, 0x19d000)) // EdEventAllClear
                return;
        L19d000:
            world().simpleEvent = 0;
        }
        r[2].ud[0] = sx(w.interiorEventClearDelay);
        r[2].ud[0] = sx(r[2].uw[0] - 0x1);
        w.interiorEventClearDelay = r[2].uw[0];
        r[2].ud[0] = sx(w.interiorEventClearDelay);
        if (sd(r[2].ud[0]) < 0)
        {
            w.interiorEventClearDelay = 0;
        }
        r[3].ud[0] = sx(w.interiorEventClearDelay);
        r[2].ud[0] = 1;
        if (r[3].ud[0] == r[2].ud[0])
        {
            r[2].ud[0] = 0x96;
            world().interiorStartEvent = r[2].uw[0];
        }
        r[3].ud[0] = sx(w.interiorGameMode);
        r[2].ud[0] = 4;
        if (r[3].ud[0] != r[2].ud[0])
        {
            r[3].ud[0] = sx(world().interiorChara);
            r[2].ud[0] = sx(DC_FIELD(CMainChara, word11D0, call.ram, r[3].uw[0]));
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CMainChara, eventNo, call.ram, r[3].uw[0])));
                if (sd(r[2].ud[0]) > 0)
                {
                    world().interiorStartEvent = r[2].uw[0];
                }
            }
        }
        r[2].ud[0] = sx(gpWord(call, -0x78d0));
        if (r[2].ud[0] != 0)
        {
            r[3].ud[0] = sx(world().interiorStartEvent);
            if (sd(r[3].ud[0]) <= 0)
            {
                r[2].ud[0] = sx(world().interiorSystemEvent);
                if (sd(r[2].ud[0]) <= 0)
                    goto L19d140;
            }
            r[4].ud[0] = sx(world().interiorSystemEvent);
            if (sd(r[4].ud[0]) > 0)
            {
                r[6].ud[0] = sx(world().edSystemEventData);
                r[2].ud[0] = 0x1d20000;
                r[5].ud[0] = 0x1d1b350;
                if (call.callGuest(8, 0x1973b0, 0x19d0ac)) // EdEventInit
                    return;
            L19d0ac:
                if (r[2].ud[0] == 0)
                    goto L19d12c;
                if (call.callGuest(8, 0x1781d0, 0x19d0bc)) // EdInitMesParam
                    return;
            L19d0bc:
                r[2].ud[0] = 4;
                w.interiorGameMode = r[2].uw[0];
            }
            else
            {
                r[6].ud[0] = sx(world().edEventData);
                r[4] = r[3];
                r[2].ud[0] = 0x1d20000;
                r[5].ud[0] = 0x1d1b350;
                if (call.callGuest(8, 0x1973b0, 0x19d0e4)) // EdEventInit
                    return;
            L19d0e4:
                if (r[2].ud[0] != 0)
                {
                    if (call.callGuest(8, 0x1781d0, 0x19d0f4)) // EdInitMesParam
                        return;
                L19d0f4:
                    r[2].ud[0] = 4;
                    w.interiorGameMode = r[2].uw[0];
                    goto L19d12c;
                }
                r[1].ud[0] = 0x1d40000;
                r[3].ud[0] = sx(edEventInfo(call.ram).result);
                r[2].ud[0] = 9;
                if (r[3].ud[0] == r[2].ud[0])
                {
                    if (call.callGuest(8, 0x1781d0, 0x19d120)) // EdInitMesParam
                        return;
                L19d120:
                    r[2].ud[0] = 3;
                    w.interiorGameMode = r[2].uw[0];
                    world().simpleEvent = 0;
                }
            }
        L19d12c:
            r[2].ud[0] = sx(0xffffffff);
            world().interiorStartEvent = r[2].uw[0];
            world().interiorSystemEvent = r[2].uw[0];
        }
        else
        {
        L19d140:
            world().simpleEvent = 0;
        }
        r[3].ud[0] = sx(w.interiorGameMode);
        r[2].ud[0] = 5;
        if (r[3].ud[0] == r[2].ud[0])
        {
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = 0x800;
            if (call.callGuest(8, 0x12b870, 0x19d168)) // CGamePad::Down
                return;
        L19d168:
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = sx(w.interiorReturnMode);
                w.interiorGameMode = r[2].uw[0];
                r[4].ud[0] = 2;
                r[5].ud[0] = sx(0xffffffff);
                if (call.callGuest(8, 0x18a110, 0x19d188)) // EdSePlay
                    return;
            L19d188:
                r[4].ud[0] = 1;
                if (call.callGuest(8, 0x140f20, 0x19d194)) // PlayTimeCountFlag
                    return;
            L19d194:
                goto L19d1f8;
            }
        }
        r[3].ud[0] = sx(w.interiorGameMode);
        r[2].ud[0] = 4;
        if (r[3].ud[0] != r[2].ud[0])
        {
            r[2].ud[0] = sx(w.interiorEvents[1]);
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = sx(w.interiorEvents[3]);
                r[1].ud[0] = sd(r[2].ud[0]) < 2 ? 1 : 0;
                if (r[1].ud[0] == 0)
                {
                    if (r[3].ud[0] == 0)
                    {
                        w.interiorReturnMode = r[3].uw[0];
                        r[2].ud[0] = 5;
                        w.interiorGameMode = r[2].uw[0];
                        r[4].ud[0] = 1;
                        r[5].ud[0] = sx(0xffffffff);
                        if (call.callGuest(8, 0x18a110, 0x19d1ec)) // EdSePlay
                            return;
                    L19d1ec:
                        r[4] = {};
                        if (call.callGuest(8, 0x140f20, 0x19d1f8)) // PlayTimeCountFlag
                            return;
                    }
                }
            }
        }
    L19d1f8:
        w.interiorEvents[1] = 0;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(w.interiorJumpResultSet));
        if (r[2].ud[0] == 0)
        {
            w.interiorJumpResult = 0;
            r[2].ud[0] = 1;
            w.interiorJumpResultSet = static_cast<uint8_t>(r[2].uw[0]);
        }
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        if (call.callGuest(8, 0x12b430, 0x19d224)) // CGamePad::AllOn
            return;
    L19d224:
        if (r[2].ud[0] != 0)
        {
            w.interiorEvents[2] = 0;
        }
        r[3].ud[0] = sx(w.interiorJumpResult);
        r[2].ud[0] = 1;
        if (r[3].ud[0] == r[2].ud[0])
        {
            w.interiorJumpResult = 0;
            r[4].ud[0] = 0x320;
            r[5].ud[0] = sx(0xffffffff);
            if (call.callGuest(8, 0x141d30, 0x19d254)) // MapJump
                return;
        L19d254:
            r[2].ud[0] = 0x63;
        }
        else
        {
            r[2].ud[0] = sx(r[3].uw[0] - 0x1);
            w.interiorJumpResult = r[2].uw[0];
            r[2].ud[0] = sx(w.interiorJumpResult);
            if (sd(r[2].ud[0]) < 0)
            {
                w.interiorJumpResult = 0;
            }
            r[2].ud[0] = sx(w.interiorEvents[2]);
            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
            w.interiorEvents[2] = r[2].uw[0];
            r[2].ud[0] = sx(w.interiorEvents[3]);
            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
            w.interiorEvents[3] = r[2].uw[0];
            if (call.callGuest(8, 0x159350, 0x19d298)) // SndStep
                return;
        L19d298:
            r[2] = {};
        }
    L19d29c:
        f[23] = word(call, call.sp() + 0xc);
        f[22] = word(call, call.sp() + 0x8);
        f[21] = word(call, call.sp() + 0x4);
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0x230, saves);
    }
    DC_RESUMES(0x19c2b0, 0x19c2d8, 0x19c2e8, 0x19c2fc, 0x19c310, 0x19c320, 0x19c348, 0x19c360, 0x19c390, 0x19c3c0,
               0x19c3d8, 0x19c430, 0x19c444, 0x19c41c, 0x19c464, 0x19c4a4, 0x19c4b0, 0x19c4dc, 0x19c6f4, 0x19c880,
               0x19c8c8, 0x19c590, 0x19cd94, 0x19cbd8, 0x19ccb4, 0x19c4f0, 0x19c4fc, 0x19c534, 0x19c540, 0x19c550,
               0x19c508, 0x19c574, 0x19c5c0, 0x19c5e0, 0x19c62c, 0x19c698, 0x19c6ac, 0x19c6c0, 0x19c6d4, 0x19c6e0,
               0x19c6e8, 0x19c724, 0x19c738, 0x19c74c, 0x19c768, 0x19c794, 0x19c7ac, 0x19c7e4, 0x19c7f0, 0x19c800,
               0x19c7b8, 0x19c850, 0x19c860, 0x19c894, 0x19c8ac, 0x19c8dc, 0x19c928, 0x19c93c, 0x19c950, 0x19c968,
               0x19c9a0, 0x19c9ac, 0x19c9bc, 0x19c974, 0x19c9d4, 0x19c9e8, 0x19ca00, 0x19ca30, 0x19ca44, 0x19ca50,
               0x19ca5c, 0x19ca78, 0x19ca94, 0x19caa8, 0x19cabc, 0x19cac4, 0x19cb54, 0x19cb60, 0x19cb78, 0x19cbcc,
               0x19cc08, 0x19cc1c, 0x19cc90, 0x19cc9c, 0x19cc28, 0x19ccc4, 0x19ccd8, 0x19cce0, 0x19ccf0, 0x19cd6c,
               0x19cd78, 0x19cd08, 0x19cdbc, 0x19cdcc, 0x19cde4, 0x19cdf4, 0x19ce04, 0x19ce14, 0x19ce24, 0x19ce30,
               0x19ce88, 0x19cea0, 0x19ceb0, 0x19cedc, 0x19ceec, 0x19cf04, 0x19cf20, 0x19cf4c, 0x19cf5c, 0x19cf8c,
               0x19cf98, 0x19cfb4, 0x19cfe8, 0x19d000, 0x19d0ac, 0x19d0bc, 0x19d0e4, 0x19d0f4, 0x19d120, 0x19d168,
               0x19d188, 0x19d194, 0x19d1ec, 0x19d1f8, 0x19d224, 0x19d254, 0x19d298);
    // It calls SndBgmFadeOutStop, which waits for vblanks (DC_WAITS): so does it.
    DC_WAITS(0x19c2b0);

    // void RunEvent(int, CCamera *): the inside view's own: an event started.
    DC_ROUTINE(0x19bc40, "RunEvent__FiP7CCamera", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x19bc7c: goto L19bc7c;
        case 0x19bc8c: goto L19bc8c;
        case 0x19bca0: goto L19bca0;
        case 0x19bcb4: goto L19bcb4;
        case 0x19bcc4: goto L19bcc4;
        case 0x19bcd8: goto L19bcd8;
        default: break;
        }
        call.open(0x50, saves);
        r[16] = r[4];
        r[17] = r[5];
        r[3].ud[0] = sx(w.interiorStartEvent);
        if (sd(r[3].ud[0]) <= 0)
        {
            if (r[17].ud[0] != 0)
            {
                r[4] = r[17];
                r[5].ud[0] = sx(call.sp() + 0x30);
                if (call.callGuest(8, 0x124670, 0x19bc7c)) // CCamera::GetPos
                    return;
            L19bc7c:
                r[4] = r[17];
                r[5].ud[0] = sx(call.sp() + 0x40);
                if (call.callGuest(8, 0x1246a0, 0x19bc8c)) // CCamera::GetRef
                    return;
            L19bc8c:
                r[2].ud[0] = 0x1d50000;
                r[4].ud[0] = 0x1d540b0;
                r[5].ud[0] = sx(call.sp() + 0x30);
                if (call.callGuest(8, 0x124290, 0x19bca0)) // CCamera::SetPos
                    return;
            L19bca0:
                r[2].ud[0] = 0x1d50000;
                r[4].ud[0] = 0x1d540b0;
                r[5].ud[0] = sx(call.sp() + 0x40);
                if (call.callGuest(8, 0x124310, 0x19bcb4)) // CCamera::SetRef
                    return;
            L19bcb4:
                r[2].ud[0] = 0x1d50000;
                r[4].ud[0] = 0x1d540b0;
                if (call.callGuest(8, 0x124b10, 0x19bcc4)) // CCamera::FollowOff
                    return;
            L19bcc4:
                f[12] = 0;
                r[2].ud[0] = 0x1d50000;
                r[4].ud[0] = 0x1d540b0;
                if (call.callGuest(8, 0x124660, 0x19bcd8)) // CCamera::SetRoll
                    return;
            }
        L19bcd8:
            w.interiorStartEvent = r[16].uw[0];
        }
        goto out;
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x19bc40, 0x19bc7c, 0x19bc8c, 0x19bca0, 0x19bcb4, 0x19bcc4, 0x19bcd8);

    // void RunSystemEvent(int, CCamera *): the inside view's own: a system event started.
    DC_ROUTINE(0x19bd00, "RunSystemEvent__FiP7CCamera", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x19bd3c: goto L19bd3c;
        case 0x19bd4c: goto L19bd4c;
        case 0x19bd60: goto L19bd60;
        case 0x19bd74: goto L19bd74;
        case 0x19bd84: goto L19bd84;
        default: break;
        }
        call.open(0x50, saves);
        r[17] = r[4];
        r[16] = r[5];
        r[3].ud[0] = sx(w.interiorSystemEvent);
        if (sd(r[3].ud[0]) <= 0)
        {
            if (r[16].ud[0] != 0)
            {
                r[4] = r[16];
                r[5].ud[0] = sx(call.sp() + 0x30);
                if (call.callGuest(8, 0x124670, 0x19bd3c)) // CCamera::GetPos
                    return;
            L19bd3c:
                r[4] = r[16];
                r[5].ud[0] = sx(call.sp() + 0x40);
                if (call.callGuest(8, 0x1246a0, 0x19bd4c)) // CCamera::GetRef
                    return;
            L19bd4c:
                r[2].ud[0] = 0x1d50000;
                r[4].ud[0] = 0x1d540b0;
                r[5].ud[0] = sx(call.sp() + 0x30);
                if (call.callGuest(8, 0x124290, 0x19bd60)) // CCamera::SetPos
                    return;
            L19bd60:
                r[2].ud[0] = 0x1d50000;
                r[4].ud[0] = 0x1d540b0;
                r[5].ud[0] = sx(call.sp() + 0x40);
                if (call.callGuest(8, 0x124310, 0x19bd74)) // CCamera::SetRef
                    return;
            L19bd74:
                r[2].ud[0] = 0x1d50000;
                r[4].ud[0] = 0x1d540b0;
                if (call.callGuest(8, 0x124b10, 0x19bd84)) // CCamera::FollowOff
                    return;
            }
        L19bd84:
            w.interiorSystemEvent = r[17].uw[0];
        }
        goto out;
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x19bd00, 0x19bd3c, 0x19bd4c, 0x19bd60, 0x19bd74, 0x19bd84);

    // int GetCollision(CCPoly *, CBoxVu0 *): the inside view's own: the collision polygons near a box.
    DC_ROUTINE(0x19e920, "GetCollision__FP6CCPolyP7CBoxVu0", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x19e978: goto L19e978;
        case 0x19e9a0: goto L19e9a0;
        case 0x19e950: goto L19e950;
        default: break;
        }
        call.open(0x50, saves);
        r[19] = r[4];
        r[18] = r[5];
        r[16] = {};
        r[17] = {};
        goto L19e9a8;
    L19e950:
        r[2].ud[0] = sx(r[17].uw[0] << 3);
        r[3].ud[0] = sx(r[2].uw[0] - r[17].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] << 5);
        r[2].ud[0] = 0x1d50000;
        r[2].ud[0] = 0x1d4d5f0;
        r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        if (call.callGuest(8, 0x1574f0, 0x19e978)) // CMapObject::GetCollisionFrame
            return;
    L19e978:
        if (r[2].ud[0] != 0)
        {
            r[3].ud[0] = sx(r[16].uw[0] << 2);
            r[3].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
            r[3].ud[0] = sx(r[3].uw[0] << 4);
            r[5].ud[0] = sx(r[19].uw[0] + r[3].uw[0]);
            r[4] = r[2];
            r[6] = r[18];
            if (call.callGuest(8, 0x12a390, 0x19e9a0)) // C::PickUpNearPoly
                return;
        L19e9a0:
            r[16].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
        }
        r[17].ud[0] = sx(r[17].uw[0] + 0x1);
    L19e9a8:
        r[2].ud[0] = sx(w.interiorPartsNum);
        r[2].ud[0] = sd(r[17].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x19e950))
                return;
            goto L19e950;
        }
        r[2] = r[16];
        goto out;
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x19e920, 0x19e978, 0x19e9a0, 0x19e950);

    // void VillagerCollision(): the inside view's own: the villagers' collisions.
    DC_ROUTINE(0x19e9e0, "VillagerCollision__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x80}, {23, 0x70}, {22, 0x60}, {21, 0x50},
                                                                    {20, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x19ea60: goto L19ea60;
        case 0x19ea80: goto L19ea80;
        case 0x19eab8: goto L19eab8;
        case 0x19eadc: goto L19eadc;
        case 0x19eb4c: goto L19eb4c;
        case 0x19eb5c: goto L19eb5c;
        case 0x19eb80: goto L19eb80;
        case 0x19ebcc: goto L19ebcc;
        case 0x19ebe4: goto L19ebe4;
        case 0x19ebf4: goto L19ebf4;
        case 0x19ec10: goto L19ec10;
        case 0x19ec50: goto L19ec50;
        case 0x19ec70: goto L19ec70;
        case 0x19ea14: goto L19ea14;
        default: break;
        }
        call.open(0x120, saves);
        r[16].ud[0] = sx(0xffffffff);
        goto L19ec74;
    L19ea14:
        r[18] = {};
        if (sd(r[16].ud[0]) >= 0)
        {
            r[2].ud[0] = sx(r[16].uw[0] << 5);
            r[3].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[3].ud[0] = sx(r[2].uw[0] << 5);
            r[2].ud[0] = 0x1d20000;
            r[2].ud[0] = 0x1d25b90;
            r[18].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[17].ud[0] = sx(r[16].uw[0] << 2);
            r[2].ud[0] = 0x1d40000;
            r[2].ud[0] = 0x1d3d244;
            r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
            r[22].ud[0] = sx(word(call, r[2].uw[0]));
            r[4] = r[18];
            if (call.callGuest(8, 0x156670, 0x19ea60)) // CNPCharacter::CheckDraw
                return;
        L19ea60:
            if (r[2].ud[0] == 0)
                goto L19ec70;
            r[4] = r[18];
            r[5].ud[0] = sx(call.sp() + 0x90);
            r[25].ud[0] = sx(DC_FIELD(CNPCharacter, vtable, call.ram, r[18].uw[0]));
            r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xa0));
            if (call.callGuest(8, r[25].uw[0], 0x19ea80))
                return;
        L19ea80:
            r[2].ud[0] = 0x1d40000;
            r[2].ud[0] = 0x1d3d304;
            r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
            r[19].ud[0] = sx(word(call, r[2].uw[0]));
        }
        else
        {
            r[1].ud[0] = 0x1d40000;
            r[22].ud[0] = sx(edEventInfo(call.ram).npcCollision);
            r[4].ud[0] = sx(w.interiorChara);
            r[5].ud[0] = sx(call.sp() + 0x90);
            r[25].ud[0] = sx(DC_FIELD(CMainChara, vtable, call.ram, r[4].uw[0]));
            r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xa0));
            if (call.callGuest(8, r[25].uw[0], 0x19eab8))
                return;
        L19eab8:
            r[1].ud[0] = 0x1d40000;
            r[19].ud[0] = sx(edEventInfo(call.ram).npcFootSound);
        }
        r[2].ud[0] = sx(world().workBuffer);
        DC_FIELD(CDataAlloc2, used, call.ram, r[2].uw[0]) = 0;
        r[4].ud[0] = sx(world().workBuffer);
        r[5].ud[0] = 0x7d0;
        if (call.callGuest(8, 0x1278a0, 0x19eadc)) // CDataAlloc2_1_::Alloc
            return;
    L19eadc:
        r[20] = r[2];
        r[2].ud[0] = 0x3f800000;
        f[1] = r[2].uw[0];
        f[2] = word(call, call.sp() + 0x90);
        f[0] = bozo::fadd(call.ctx, f[1], f[2]);
        word(call, call.sp() + 0xa0) = f[0];
        f[0] = bozo::fsub(call.ctx, f[2], f[1]);
        word(call, call.sp() + 0xb0) = f[0];
        f[2] = word(call, call.sp() + 0x98);
        f[0] = bozo::fadd(call.ctx, f[1], f[2]);
        word(call, call.sp() + 0xa8) = f[0];
        f[0] = bozo::fsub(call.ctx, f[2], f[1]);
        word(call, call.sp() + 0xb8) = f[0];
        r[2].ud[0] = 0x447a0000;
        word(call, call.sp() + 0xa4) = r[2].uw[0];
        r[2].ud[0] = 0xffffffffc47a0000ull;
        word(call, call.sp() + 0xb4) = r[2].uw[0];
        if (sd(r[16].ud[0]) >= 0)
        {
            r[17] = r[18];
        }
        else
        {
            r[17].ud[0] = sx(w.interiorChara);
        }
        r[4] = r[17];
        r[5] = {};
        if (call.callGuest(8, 0x138220, 0x19eb4c)) // CCharacter::FootSoundEnable
            return;
    L19eb4c:
        r[4] = r[20];
        r[5].ud[0] = sx(call.sp() + 0xa0);
        if (call.callGuest(8, 0x19e920, 0x19eb5c)) // GetCollision
            return;
    L19eb5c:
        r[21] = r[2];
        r[1].ud[0] = sd(r[21].ud[0]) < 301 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x29b330;
            r[5] = r[21];
            if (call.callGuest(8, 0x104698, 0x19eb80)) // printf
                return;
        }
    L19eb80:
        if (sd(r[21].ud[0]) <= 0)
            goto L19ec24;
        r[23].ud[0] = sx(call.sp() + 0x94);
        f[1] = word(call, r[23].uw[0]);
        r[2].ud[0] = 0x41a00000;
        f[0] = r[2].uw[0];
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        word(call, r[23].uw[0]) = f[0];
        r[2].ud[0] = 0x447a0000;
        f[12] = r[2].uw[0];
        r[4].ud[0] = sx(call.sp() + 0x90);
        r[5].ud[0] = sx(call.sp() + 0xd0);
        r[6].ud[0] = sx(call.sp() + 0xc0);
        r[7] = r[20];
        r[8] = r[21];
        r[9] = {};
        if (call.callGuest(8, 0x14abb0, 0x19ebcc)) // GetFootPoly
            return;
    L19ebcc:
        if (r[2].ud[0] == 0)
            goto L19ec18;
        r[4].ud[0] = sx(call.sp() + 0x90);
        r[5].ud[0] = sx(call.sp() + 0xc0);
        if (call.callGuest(8, 0x121830, 0x19ebe4)) // sceVu0CopyVector
            return;
    L19ebe4:
        r[4] = r[17];
        r[5] = r[19];
        if (call.callGuest(8, 0x138220, 0x19ebf4)) // CCharacter::FootSoundEnable
            return;
    L19ebf4:
        r[3].ud[0] = 1;
        if (r[19].ud[0] == r[3].ud[0])
        {
            r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, call.sp() + 0x112)));
            r[4] = r[17];
            if (call.callGuest(8, 0x138210, 0x19ec10)) // CCharacter::SetFootSoundID
                return;
        L19ec10:
            goto L19ec28;
        L19ec18:
            word(call, r[23].uw[0]) = 0;
            goto L19ec28;
        L19ec24:
            word(call, call.sp() + 0x94) = 0;
        }
    L19ec28:
        if (r[22].ud[0] != 0)
        {
            if (sd(r[16].ud[0]) >= 0)
            {
                r[4] = r[18];
                r[5].ud[0] = sx(call.sp() + 0x90);
                r[25].ud[0] = sx(word(call, r[18].uw[0] + 0xa0));
                r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x14));
                if (call.callGuest(8, r[25].uw[0], 0x19ec50))
                    return;
            L19ec50:
                goto L19ec70;
            }
            r[4].ud[0] = sx(w.interiorChara);
            r[5].ud[0] = sx(call.sp() + 0x90);
            r[25].ud[0] = sx(DC_FIELD(CMainChara, vtable, call.ram, r[4].uw[0]));
            r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x14));
            if (call.callGuest(8, r[25].uw[0], 0x19ec70))
                return;
        }
    L19ec70:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L19ec74:
        r[3].ud[0] = sd(r[16].ud[0]) < 10 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x19ea14))
                return;
            goto L19ea14;
        }
        goto out;
    out:
        call.close(0x120, saves);
    }
    DC_RESUMES(0x19e9e0, 0x19ea60, 0x19ea80, 0x19eab8, 0x19eadc, 0x19eb4c, 0x19eb5c, 0x19eb80, 0x19ebcc, 0x19ebe4,
               0x19ebf4, 0x19ec10, 0x19ec50, 0x19ec70, 0x19ea14);

    // void LoadScript(): the inside view's own: its event scripts and its map info loaded.
    DC_ROUTINE(0x19b9a0, "LoadScript__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x19b9e8: goto L19b9e8;
        case 0x19b9f8: goto L19b9f8;
        case 0x19ba04: goto L19ba04;
        case 0x19ba50: goto L19ba50;
        case 0x19ba64: goto L19ba64;
        case 0x19ba74: goto L19ba74;
        case 0x19ba84: goto L19ba84;
        case 0x19bac8: goto L19bac8;
        case 0x19bae0: goto L19bae0;
        case 0x19bb04: goto L19bb04;
        case 0x19bb34: goto L19bb34;
        case 0x19bb58: goto L19bb58;
        case 0x19bb7c: goto L19bb7c;
        case 0x19bba0: goto L19bba0;
        case 0x19bba8: goto L19bba8;
        case 0x19bbb8: goto L19bbb8;
        case 0x19bbf0: goto L19bbf0;
        case 0x19bc14: goto L19bc14;
        default: break;
        }
        call.open(0x140, saves);
        r[1].ud[0] = 0x1d20000;
        edScriptBuffer(call.ram).used = 0;
        r[1].ud[0] = 0x1d20000;
        r[2].ud[0] = sx(edScriptBuffer(call.ram).used);
        r[3].ud[0] = sx(r[2].uw[0] << 4);
        r[1].ud[0] = 0x1d20000;
        r[2].ud[0] = sx(edScriptBuffer(call.ram).base);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        w.edEventData = r[2].uw[0];
        r[4].ud[0] = sx(call.sp() + 0x120);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29b278;
        r[6].ud[0] = sx(world().languageCode);
        if (call.callGuest(8, 0x105058, 0x19b9e8)) // sprintf
            return;
    L19b9e8:
        r[4].ud[0] = sx(call.sp() + 0xe0);
        r[5].ud[0] = sx(w.interiorInfo);
        if (call.callGuest(8, 0x105568, 0x19b9f8)) // strcpy
            return;
    L19b9f8:
        r[4].ud[0] = sx(call.sp() + 0xe0);
        if (call.callGuest(8, 0x105680, 0x19ba04)) // strlen
            return;
    L19ba04:
        if (sd(r[2].ud[0]) > 0)
        {
            r[2].ud[0] = sx(r[2].uw[0] + call.sp());
            r[4].ud[0] = sx(r[2].uw[0] + 0xdf);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[4].uw[0])));
            r[2].ud[0] = 0x6d;
            if (r[3].ud[0] == r[2].ud[0])
                goto L19ba3c;
            r[2].ud[0] = 0x6e;
            if (r[3].ud[0] == r[2].ud[0])
                goto L19ba3c;
            r[2].ud[0] = 0x65;
            if (r[3].ud[0] == r[2].ud[0])
            {
            L19ba3c:
                byte(call, r[4].uw[0]) = static_cast<uint8_t>(0);
            }
        }
        r[4].ud[0] = sx(call.sp() + 0xe0);
        r[5].ud[0] = sx(call.sp() + 0x120);
        if (call.callGuest(8, 0x1052f0, 0x19ba50)) // strcat
            return;
    L19ba50:
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x29b280;
        r[5].ud[0] = sx(call.sp() + 0xe0);
        if (call.callGuest(8, 0x104698, 0x19ba64)) // printf
            return;
    L19ba64:
        r[4].ud[0] = sx(call.sp() + 0xa0);
        r[5].ud[0] = sx(w.interiorInfo);
        if (call.callGuest(8, 0x105568, 0x19ba74)) // strcpy
            return;
    L19ba74:
        r[4].ud[0] = sx(call.sp() + 0xa0);
        r[5] = r[4];
        goto L19baa0;
    L19ba84:
        r[3].ud[0] = r[2].ud[0] << 56;
        r[3].ud[0] = static_cast<uint64_t>(sd(r[3].ud[0]) >> 56);
        r[2].ud[0] = 0x2f;
        if (r[3].ud[0] == r[2].ud[0])
        {
            r[5] = r[4];
        }
        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
    L19baa0:
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[4].uw[0])));
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x19ba84))
                return;
            goto L19ba84;
        }
        byte(call, r[5].uw[0]) = static_cast<uint8_t>(0);
        r[4].ud[0] = sx(call.sp() + 0x20);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29b290;
        r[6].ud[0] = sx(call.sp() + 0xa0);
        if (call.callGuest(8, 0x105058, 0x19bac8)) // sprintf
            return;
    L19bac8:
        r[4].ud[0] = sx(call.sp() + 0x20);
        r[5].ud[0] = sx(w.edEventData);
        r[6].ud[0] = sx(call.sp() + 0x13c);
        r[7] = {};
        if (call.callGuest(8, 0x13f3d0, 0x19bae0)) // LoadFile2
            return;
    L19bae0:
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = sx(word(call, call.sp() + 0x13c));
            r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 4));
            r[5].ud[0] = sx(r[2].uw[0] + 0x1);
            r[2].ud[0] = 0x1d20000;
            r[4].ud[0] = 0x1d1b3a0;
            if (call.callGuest(8, 0x1278a0, 0x19bb04)) // CDataAlloc2_1_::Alloc
                return;
        L19bb04:
            r[1].ud[0] = 0x1d20000;
            r[2].ud[0] = sx(edScriptBuffer(call.ram).used);
            r[3].ud[0] = sx(r[2].uw[0] << 4);
            r[1].ud[0] = 0x1d20000;
            r[2].ud[0] = sx(edScriptBuffer(call.ram).base);
            r[16].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[4].ud[0] = sx(call.sp() + 0xe0);
            r[5] = r[16];
            r[6].ud[0] = sx(call.sp() + 0x13c);
            r[7] = {};
            if (call.callGuest(8, 0x13f3d0, 0x19bb34)) // LoadFile2
                return;
        L19bb34:
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = sx(word(call, call.sp() + 0x13c));
                r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 4));
                r[5].ud[0] = sx(r[2].uw[0] + 0x1);
                r[2].ud[0] = 0x1d20000;
                r[4].ud[0] = 0x1d1b3a0;
                if (call.callGuest(8, 0x1278a0, 0x19bb58)) // CDataAlloc2_1_::Alloc
                    return;
            L19bb58:
            }
            else
            {
                r[16] = {};
            }
            r[4].ud[0] = sx(w.edEventData);
            r[5] = r[16];
            r[2].ud[0] = 0x1d20000;
            r[6].ud[0] = 0x1d1b3a0;
            if (call.callGuest(8, 0x196cf0, 0x19bb7c)) // EdSetEventScript
                return;
        L19bb7c:
        }
        else
        {
            w.edEventData = 0;
            r[4] = {};
            r[5] = {};
            r[2].ud[0] = 0x1d20000;
            r[6].ud[0] = 0x1d1b3a0;
            if (call.callGuest(8, 0x196cf0, 0x19bba0)) // EdSetEventScript
                return;
        L19bba0:
            if (call.callGuest(8, 0x197220, 0x19bba8)) // EdInitEventParam
                return;
        }
    L19bba8:
        r[2].ud[0] = 0x1d20000;
        r[4].ud[0] = 0x1d1b3a0;
        if (call.callGuest(8, 0x127980, 0x19bbb8)) // CDataAlloc2_1_::Align64
            return;
    L19bbb8:
        r[1].ud[0] = 0x1d20000;
        r[2].ud[0] = sx(edScriptBuffer(call.ram).used);
        r[3].ud[0] = sx(r[2].uw[0] << 4);
        r[1].ud[0] = 0x1d20000;
        r[2].ud[0] = sx(edScriptBuffer(call.ram).base);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        w.edSystemEventData = r[2].uw[0];
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x29b2a0;
        r[5].ud[0] = sx(w.edSystemEventData);
        r[6].ud[0] = sx(call.sp() + 0x13c);
        r[7] = {};
        if (call.callGuest(8, 0x13f3d0, 0x19bbf0)) // LoadFile2
            return;
    L19bbf0:
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = sx(word(call, call.sp() + 0x13c));
            r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 4));
            r[5].ud[0] = sx(r[2].uw[0] + 0x1);
            r[2].ud[0] = 0x1d20000;
            r[4].ud[0] = 0x1d1b3a0;
            if (call.callGuest(8, 0x1278a0, 0x19bc14)) // CDataAlloc2_1_::Alloc
                return;
        L19bc14:
        }
        else
        {
            w.edSystemEventData = 0;
        }
        goto out;
    out:
        call.close(0x140, saves);
    }
    DC_RESUMES(0x19b9a0, 0x19b9e8, 0x19b9f8, 0x19ba04, 0x19ba50, 0x19ba64, 0x19ba74, 0x19ba84, 0x19bac8, 0x19bae0,
               0x19bb04, 0x19bb34, 0x19bb58, 0x19bb7c, 0x19bba0, 0x19bba8, 0x19bbb8, 0x19bbf0, 0x19bc14);

    // void InitWorkBuffer(): the inside view's own: its work buffers set up.
    DC_ROUTINE(0x19bda0, "InitWorkBuffer__Fv", leaf, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        r[1].ud[0] = 0x1d20000;
        r[5].ud[0] = sx(edNPCBuffer(call.ram).used);
        r[4].ud[0] = sx(r[5].uw[0] << 4);
        r[1].ud[0] = 0x1d20000;
        r[3].ud[0] = sx(edNPCBuffer(call.ram).base);
        r[4].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[1].ud[0] = 0x1d20000;
        r[3].ud[0] = sx(edNPCBuffer(call.ram).size);
        r[5].ud[0] = sx(r[3].uw[0] - r[5].uw[0]);
        r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[4].uw[0]) >> 6));
        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
        r[4].ud[0] = sx(r[3].uw[0] << 6);
        r[1].ud[0] = 0x1d20000;
        edWorkBuffer(call.ram).base = r[4].uw[0];
        r[3].ud[0] = sx(r[5].uw[0] - 0x4);
        r[1].ud[0] = 0x1d20000;
        edWorkBuffer(call.ram).size = r[3].uw[0];
        r[1].ud[0] = 0x1d20000;
        edWorkBuffer(call.ram).used = 0;
        r[1].ud[0] = 0x1d20000;
        r[3].ud[0] = sx(edVillagerBuffer(call.ram).used);
        if (sd(r[3].ud[0]) <= 0)
            goto L19bdfc;
    L19bdfc:
        r[4].ud[0] = sx(w.readBuffer);
        r[1].ud[0] = 0xffffffffffe80000ull;
        r[3].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
        r[1].ud[0] = 0x1d20000;
        edMenuBuffer(call.ram).base = r[3].uw[0];
        r[3].ud[0] = 0x30000;
        r[3].ud[0] = r[3].ud[0] | 0xa2e0;
        r[1].ud[0] = 0x1d20000;
        edMenuBuffer(call.ram).size = r[3].uw[0];
        r[1].ud[0] = 0x1d20000;
        edMenuBuffer(call.ram).used = 0;
        return;
    }

    // DrawWaterSurface(CCamera *): it calls CCamera::GetPos, CCamera::GetDir, sceVu0Normalize, sceVu0CopyVector,
    // CFrame::SetRotation, CFrame::SetPosition, GetVif1Packet, CWater::DrawVu1.
    DC_ROUTINE(0x19d980, "DrawWaterSurface__FP7CCamera", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x19d9ac: goto L19d9ac;
        case 0x19d9bc: goto L19d9bc;
        case 0x19d9d0: goto L19d9d0;
        case 0x19d9fc: goto L19d9fc;
        case 0x19da7c: goto L19da7c;
        case 0x19da8c: goto L19da8c;
        case 0x19da94: goto L19da94;
        case 0x19dab0: goto L19dab0;
        case 0x19d9dc: goto L19d9dc;
        default: break;
        }
        call.open(0x70, saves);
        r[16] = r[4];
        r[2].ud[0] = 0x1d50000;
        r[17].ud[0] = 0x1d536f0;
        r[5].ud[0] = sx(call.sp() + 0x40);
        if (call.callGuest(8, 0x124670, 0x19d9ac)) // CCamera::GetPos
            return;
    L19d9ac:
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x60);
        if (call.callGuest(8, 0x1243a0, 0x19d9bc)) // CCamera::GetDir
            return;
    L19d9bc:
        word(call, call.sp() + 0x64) = 0;
        r[4].ud[0] = sx(call.sp() + 0x60);
        r[5] = r[4];
        if (call.callGuest(8, 0x121648, 0x19d9d0)) // sceVu0Normalize
            return;
    L19d9d0:
        r[16] = {};
        goto L19dab8;
    L19d9dc:
        r[3].ud[0] = sx(word(call, r[17].uw[0] + 0x20));
        if (r[3].ud[0] != 0)
        {
            r[18].ud[0] = sx(r[17].uw[0] + 0x90);
            r[4].ud[0] = sx(call.sp() + 0x50);
            r[5].ud[0] = sx(r[17].uw[0] + 0x40);
            if (call.callGuest(8, 0x121830, 0x19d9fc)) // sceVu0CopyVector
                return;
        L19d9fc:
            r[2].ud[0] = sx(word(call, r[17].uw[0] + 0x24));
            if (r[2].ud[0] != 0)
            {
                f[2] = word(call, call.sp() + 0x40);
                r[2].ud[0] = 0x42480000;
                f[1] = r[2].uw[0];
                f[0] = word(call, call.sp() + 0x60);
                f[0] = bozo::fmul(call.ctx, f[1], f[0]);
                f[0] = bozo::fadd(call.ctx, f[2], f[0]);
                word(call, call.sp() + 0x50) = f[0];
            }
            r[2].ud[0] = sx(word(call, r[17].uw[0] + 0x28));
            if (r[2].ud[0] != 0)
            {
                f[0] = word(call, call.sp() + 0x44);
                word(call, call.sp() + 0x54) = f[0];
            }
            r[2].ud[0] = sx(word(call, r[17].uw[0] + 0x2c));
            if (r[2].ud[0] != 0)
            {
                f[2] = word(call, call.sp() + 0x48);
                r[2].ud[0] = 0x42480000;
                f[1] = r[2].uw[0];
                f[0] = word(call, call.sp() + 0x68);
                f[0] = bozo::fmul(call.ctx, f[1], f[0]);
                f[0] = bozo::fadd(call.ctx, f[2], f[0]);
                word(call, call.sp() + 0x58) = f[0];
            }
            f[13] = 0;
            f[12] = f[13];
            f[14] = f[13];
            r[4].ud[0] = sx(r[18].uw[0] + 0xb0);
            if (call.callGuest(8, 0x128dc0, 0x19da7c)) // CFrame::SetRotation
                return;
        L19da7c:
            r[4].ud[0] = sx(r[18].uw[0] + 0xb0);
            r[5].ud[0] = sx(call.sp() + 0x50);
            if (call.callGuest(8, 0x127ee0, 0x19da8c)) // CFrame::SetPosition
                return;
        L19da8c:
            if (call.callGuest(8, 0x12e280, 0x19da94)) // GetVif1Packet
                return;
        L19da94:
            r[4] = r[18];
            r[3].ud[0] = 0x1c70000;
            r[5].ud[0] = 0x1c75520;
            r[6] = r[2];
            r[7] = {};
            if (call.callGuest(8, 0x160f20, 0x19dab0)) // CWater::DrawVu1
                return;
        }
    L19dab0:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        r[17].ud[0] = sx(r[17].uw[0] + 0x3b0);
    L19dab8:
        if (sd(r[16].ud[0]) <= 0)
        {
            if (call.checkpoint(32, 0x19d9dc))
                return;
            goto L19d9dc;
        }
        goto out;
    out:
        call.close(0x70, saves);
    }
    DC_RESUMES(0x19d980, 0x19d9ac, 0x19d9bc, 0x19d9d0, 0x19d9fc, 0x19da7c, 0x19da8c, 0x19da94, 0x19dab0, 0x19d9dc);

    // StepWater(): it calls CWater::CheckClip, fptosi, rand, CWater::Shake, CWater::Hamon.
    DC_ROUTINE(0x19dae0, "StepWater__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x70}, {22, 0x60}, {21, 0x50}, {20, 0x40},
                                                                    {19, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x19db30: goto L19db30;
        case 0x19db90: goto L19db90;
        case 0x19dba4: goto L19dba4;
        case 0x19dbbc: goto L19dbbc;
        case 0x19dbf0: goto L19dbf0;
        case 0x19dc08: goto L19dc08;
        case 0x19dc3c: goto L19dc3c;
        case 0x19dc48: goto L19dc48;
        case 0x19dc8c: goto L19dc8c;
        case 0x19db44: goto L19db44;
        case 0x19dca8: goto L19dca8;
        case 0x19db18: goto L19db18;
        default: break;
        }
        call.open(0x80, saves);
        r[3].ud[0] = 0x1d50000;
        r[18].ud[0] = 0x1d536f0;
        r[16] = {};
        goto L19dcb0;
    L19db18:
        r[3].ud[0] = sx(word(call, r[18].uw[0] + 0x20));
        if (r[3].ud[0] != 0)
        {
            r[4].ud[0] = sx(r[18].uw[0] + 0x90);
            if (call.callGuest(8, 0x161100, 0x19db30)) // CWater::CheckClip
                return;
        L19db30:
            if (r[2].ud[0] == 0)
            {
                r[17] = {};
                goto L19dc90;
            L19db44:
                r[21].ud[0] = sx(r[17].uw[0] << 4);
                r[2].ud[0] = sx(r[21].uw[0] + r[18].uw[0]);
                r[22].ud[0] = sx(r[2].uw[0] + 0x5c);
                f[0] = word(call, r[2].uw[0] + 0x5c);
                f[1] = 0;
                {
                    const bool c = bozo::ps2f::eq(f[1], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L19db80;
                }
                f[0] = word(call, r[2].uw[0] + 0x58);
                {
                    const bool c = bozo::ps2f::eq(f[1], f[0]);
                    call.leaveCondition(c);
                    if (c)
                        goto L19dc9c;
                }
            L19db80:
                r[2].ud[0] = sx(r[21].uw[0] + r[18].uw[0]);
                f[12] = word(call, r[2].uw[0] + 0x50);
                if (call.callGuest(8, 0x1110b0, 0x19db90)) // fptosi
                    return;
            L19db90:
                r[19] = r[2];
                r[2].ud[0] = sx(r[21].uw[0] + r[18].uw[0]);
                f[12] = word(call, r[2].uw[0] + 0x54);
                if (call.callGuest(8, 0x1110b0, 0x19dba4)) // fptosi
                    return;
            L19dba4:
                r[20] = r[2];
                if (sd(r[19].ud[0]) < 0)
                {
                    r[19].ud[0] = sx(word(call, r[18].uw[0] + 0x90));
                    if (call.callGuest(8, 0x1046f8, 0x19dbbc)) // rand
                        return;
                L19dbbc:
                    f[0] = r[2].uw[0];
                    f[1] = bozo::ps2f::fromInt(f[0]);
                    f[0] = r[19].uw[0];
                    f[0] = bozo::ps2f::fromInt(f[0]);
                    f[1] = bozo::fmul(call.ctx, f[0], f[1]);
                    r[2].ud[0] = 0x4f000000;
                    f[0] = r[2].uw[0];
                    f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
                    if (call.callGuest(8, 0x1110b0, 0x19dbf0)) // fptosi
                        return;
                L19dbf0:
                    r[19] = r[2];
                }
                if (sd(r[20].ud[0]) < 0)
                {
                    r[20].ud[0] = sx(word(call, r[18].uw[0] + 0x90));
                    if (call.callGuest(8, 0x1046f8, 0x19dc08)) // rand
                        return;
                L19dc08:
                    f[0] = r[2].uw[0];
                    f[1] = bozo::ps2f::fromInt(f[0]);
                    f[0] = r[20].uw[0];
                    f[0] = bozo::ps2f::fromInt(f[0]);
                    f[1] = bozo::fmul(call.ctx, f[0], f[1]);
                    r[2].ud[0] = 0x4f000000;
                    f[0] = r[2].uw[0];
                    f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
                    if (call.callGuest(8, 0x1110b0, 0x19dc3c)) // fptosi
                        return;
                L19dc3c:
                    r[20] = r[2];
                }
                if (call.callGuest(8, 0x1046f8, 0x19dc48)) // rand
                    return;
            L19dc48:
                f[0] = r[2].uw[0];
                f[1] = bozo::ps2f::fromInt(f[0]);
                r[2].ud[0] = sx(r[21].uw[0] + r[18].uw[0]);
                f[0] = word(call, r[2].uw[0] + 0x58);
                f[1] = bozo::fmul(call.ctx, f[0], f[1]);
                r[2].ud[0] = 0x4f000000;
                f[0] = r[2].uw[0];
                f[1] = bozo::fdiv(call.ctx, f[1], f[0]);
                f[0] = word(call, r[22].uw[0]);
                f[12] = bozo::fadd(call.ctx, f[0], f[1]);
                r[4].ud[0] = sx(r[18].uw[0] + 0x90);
                r[5] = r[19];
                r[6] = r[20];
                if (call.callGuest(8, 0x161370, 0x19dc8c)) // CWater::Shake
                    return;
            L19dc8c:
                r[17].ud[0] = sx(r[17].uw[0] + 0x1);
            L19dc90:
                r[2].ud[0] = sd(r[17].ud[0]) < 4 ? 1 : 0;
                if (r[2].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x19db44))
                        return;
                    goto L19db44;
                }
            L19dc9c:
                r[4].ud[0] = sx(r[18].uw[0] + 0x90);
                if (call.callGuest(8, 0x1611d0, 0x19dca8)) // CWater::Hamon
                    return;
            }
        }
    L19dca8:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        r[18].ud[0] = sx(r[18].uw[0] + 0x3b0);
    L19dcb0:
        if (sd(r[16].ud[0]) <= 0)
        {
            if (call.checkpoint(32, 0x19db18))
                return;
            goto L19db18;
        }
        goto out;
    out:
        call.close(0x80, saves);
    }
    DC_RESUMES(0x19dae0, 0x19db30, 0x19db90, 0x19dba4, 0x19dbbc, 0x19dbf0, 0x19dc08, 0x19dc3c, 0x19dc48, 0x19dc8c,
               0x19db44, 0x19dca8, 0x19db18);

    // LoadTexture(): it calls GetReadBGFile, CTextureAnime::Initialize, strcmp, GetPackFileExt,
    // CTexAnimeData::Initialize, CTextureManager::LoadTextureBlockEX, CTextureAnime::LoadCFGFile,
    // CDataAlloc2_1_::Alloc.
    DC_ROUTINE(0x19ecb0, "LoadTexture__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x19ecd4: goto L19ecd4;
        case 0x19ecf8: goto L19ecf8;
        case 0x19ed44: goto L19ed44;
        case 0x19ed58: goto L19ed58;
        case 0x19ed98: goto L19ed98;
        case 0x19edd0: goto L19edd0;
        case 0x19edf4: goto L19edf4;
        case 0x19ee30: goto L19ee30;
        case 0x19ee08: goto L19ee08;
        case 0x19ee5c: goto L19ee5c;
        case 0x19ee7c: goto L19ee7c;
        case 0x19ee98: goto L19ee98;
        default: break;
        }
        call.open(0x60, saves);
        r[4].ud[0] = 2;
        if (call.callGuest(8, 0x13ec60, 0x19ecd4)) // GetReadBGFile
            return;
    L19ecd4:
        r[16] = r[2];
        if (r[16].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[19].ud[0] = sx(r[16].uw[0] + 0xc);
            goto L19ed1c;
        L19ecf8:
            r[3].ud[0] = r[2].ud[0] << 56;
            r[3].ud[0] = static_cast<uint64_t>(sd(r[3].ud[0]) >> 56);
            r[2].ud[0] = 0x2e;
            if (r[3].ud[0] == r[2].ud[0])
            {
                r[19].ud[0] = sx(r[19].uw[0] + 0x1);
            }
            else
            {
                r[19].ud[0] = sx(r[19].uw[0] + 0x1);
            L19ed1c:
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[19].uw[0])));
                if (r[2].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x19ecf8))
                        return;
                    goto L19ecf8;
                }
            }
            r[17] = {};
            r[2].ud[0] = 0x1d50000;
            r[4].ud[0] = 0x1d4bda0;
            r[5] = {};
            r[6] = {};
            if (call.callGuest(8, 0x167820, 0x19ed44)) // CTextureAnime::Initialize
                return;
        L19ed44:
            r[4] = r[19];
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = 0x29b348;
            if (call.callGuest(8, 0x105420, 0x19ed58)) // strcmp
                return;
        L19ed58:
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = sx(word(call, r[16].uw[0] + 0x8c));
                r[1].ud[0] = 0x270000;
                editInTexData(call.ram).tex0 = r[2].uw[0];
            }
            else
            {
                r[4].ud[0] = sx(word(call, r[16].uw[0] + 0x8c));
                r[2].ud[0] = 0x2a0000;
                r[5].ud[0] = 0x29b348;
                r[6].ud[0] = sx(call.sp() + 0x58);
                r[7].ud[0] = 1;
                r[8] = {};
                r[9] = {};
                if (call.callGuest(8, 0x13f870, 0x19ed98)) // GetPackFileExt
                    return;
            L19ed98:
                if (sd(r[2].ud[0]) > 0)
                {
                    r[2].ud[0] = sx(word(call, call.sp() + 0x58));
                    r[1].ud[0] = 0x270000;
                    editInTexData(call.ram).tex0 = r[2].uw[0];
                }
                r[4].ud[0] = sx(word(call, r[16].uw[0] + 0x8c));
                r[2].ud[0] = 0x2a0000;
                r[5].ud[0] = 0x29b350;
                r[6].ud[0] = sx(call.sp() + 0x58);
                r[7].ud[0] = 1;
                r[8].ud[0] = sx(call.sp() + 0x5c);
                r[9] = {};
                if (call.callGuest(8, 0x13f870, 0x19edd0)) // GetPackFileExt
                    return;
            L19edd0:
                if (sd(r[2].ud[0]) > 0)
                {
                    r[2].ud[0] = 0x1d50000;
                    r[4].ud[0] = 0x1d4bda0;
                    r[2].ud[0] = 0x1d50000;
                    r[5].ud[0] = 0x1d4bf90;
                    r[6].ud[0] = 0x40;
                    if (call.callGuest(8, 0x167820, 0x19edf4)) // CTextureAnime::Initialize
                        return;
                L19edf4:
                    r[17].ud[0] = sx(word(call, call.sp() + 0x58));
                    r[18].ud[0] = sx(word(call, call.sp() + 0x5c));
                    r[19] = {};
                    goto L19ee34;
                L19ee08:
                    r[2].ud[0] = sx(r[19].uw[0] << 2);
                    r[2].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
                    r[2].ud[0] = sx(r[2].uw[0] << 1);
                    r[2].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
                    r[3].ud[0] = sx(r[2].uw[0] << 3);
                    r[2].ud[0] = 0x1d50000;
                    r[2].ud[0] = 0x1d4bf90;
                    r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    if (call.callGuest(8, 0x1670d0, 0x19ee30)) // CTexAnimeData::Initialize
                        return;
                L19ee30:
                    r[19].ud[0] = sx(r[19].uw[0] + 0x1);
                L19ee34:
                    r[2].ud[0] = sd(r[19].ud[0]) < 64 ? 1 : 0;
                    if (r[2].ud[0] != 0)
                    {
                        if (call.checkpoint(32, 0x19ee08))
                            return;
                        goto L19ee08;
                    }
                }
            }
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[5].ud[0] = 0xf;
            r[2].ud[0] = 0x270000;
            r[6].ud[0] = 0x26a6b0;
            if (call.callGuest(8, 0x1340c0, 0x19ee5c)) // CTextureManager::LoadTextureBlockEX
                return;
        L19ee5c:
            if (r[17].ud[0] != 0)
            {
                r[2].ud[0] = 0x1d50000;
                r[4].ud[0] = 0x1d4bda0;
                r[5] = r[17];
                r[6] = r[18];
                if (call.callGuest(8, 0x167bc0, 0x19ee7c)) // CTextureAnime::LoadCFGFile
                    return;
            }
        L19ee7c:
            r[2].ud[0] = sx(word(call, r[16].uw[0] + 0x90));
            r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 4));
            r[5].ud[0] = sx(r[2].uw[0] + 0x1);
            r[2].ud[0] = 0x1d20000;
            r[4].ud[0] = 0x1d1b350;
            if (call.callGuest(8, 0x1278a0, 0x19ee98)) // CDataAlloc2_1_::Alloc
                return;
        L19ee98:
            r[2] = {};
        }
        goto out;
    out:
        call.close(0x60, saves);
    }
    DC_RESUMES(0x19ecb0, 0x19ecd4, 0x19ecf8, 0x19ed44, 0x19ed58, 0x19ed98, 0x19edd0, 0x19edf4, 0x19ee30, 0x19ee08,
               0x19ee5c, 0x19ee7c, 0x19ee98);

    // LoadChara(): a leaf (no calls).
    DC_ROUTINE(0x19eec0, "LoadChara__Fv", leaf, v0)
    {
        return;
    }
}
