// The memory check's start (MemCheckInit, the debug mode the boot can enter): the data and packet-read buffers
// set, the texture manager made with the font's texture file entered and loaded, a black background; the memory
// card's check started (its failure printed), then the check's state cleared. MemCheckLoop runs a frame of it: the
// save check, then its two screens (a button goes back or on). Its four words left guest RAM for the native world
// (world.h: memCheck...).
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
        constexpr uint32_t kTextures = 0x1c75870;

        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
    }

    // void MemCheckInit(): InitializeDataBuffer; SetDataBuffer(0x2AB030, 100000); SetPacketReadBuffer(10000, 100000);
    // CTextureManager::Initialize(0x3FE0 entries) at 0x1C75870, EnterTextureFile(0x251FD0), LoadTextureBlock(-1,
    // readBuffer's); MGSetBGColor(0, 0, 0, 0); then 0x11DF80, its failure printed (0x299590); the state 0, 2, 0, 0.
    DC_ROUTINE(0x1427a0, "MemCheckInit__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1427b0: goto buffers;
        case 0x1427c8: goto packets;
        case 0x1427dc: goto textures;
        case 0x1427f0: goto entered;
        case 0x142808: goto block;
        case 0x142820: goto background;
        case 0x14283c: goto check;
        case 0x142844: goto checked;
        case 0x14285c: goto cleared;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x125990, 0x1427b0)) // InitializeDataBuffer
            return;
    buffers:
        r[2].ud[0] = 0x2b0000;
        r[4].ud[0] = sx(0x2ab030);
        r[2].ud[0] = 0x10000;
        r[5].ud[0] = 0x186a0;
        if (call.callGuest(8, 0x125a90, 0x1427c8)) // SetDataBuffer
            return;
    packets:
        r[4].ud[0] = 0x2710;
        r[2].ud[0] = 0x10000;
        r[5].ud[0] = 0x186a0;
        if (call.callGuest(8, 0x125ae0, 0x1427dc)) // SetPacketReadBuffer
            return;
    textures:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = sx(kTextures);
        r[5].ud[0] = 0x3fe0;
        if (call.callGuest(8, 0x130fc0, 0x1427f0)) // CTextureManager::Initialize
            return;
    entered:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = sx(kTextures);
        r[2].ud[0] = 0x250000;
        r[5].ud[0] = sx(0x251fd0);
        if (call.callGuest(8, 0x134260, 0x142808)) // CTextureManager::EnterTextureFile
            return;
    block:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = sx(kTextures);
        r[5].ud[0] = sx(0xffffffff);
        r[6].ud[0] = sx(world().readBuffer);
        if (call.callGuest(8, 0x133d30, 0x142820)) // CTextureManager::LoadTextureBlock
            return;
    background:
        f[12] = 0;
        f[15] = f[12];
        f[13] = f[12];
        f[14] = f[12];
        if (call.callGuest(8, 0x12e090, 0x14283c)) // MGSetBGColor
            return;
    check:
        if (call.callGuest(8, 0x11df80, 0x142844))
            return;
    checked:
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = sx(0x299590);
            if (call.callGuest(8, 0x104698, 0x14285c)) // printf
                return;
        }
    cleared:
        w.memCheckState = 0;
        r[3].ud[0] = 2;
        w.memCheckWait = 2;
        w.memCheckA = 0;
        w.memCheckB = 0;
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1427a0, 0x1427b0, 0x1427c8, 0x1427dc, 0x1427f0, 0x142808, 0x142820, 0x14283c, 0x142844, 0x14285c);
    // bool MemCheckLoop(): the frame's draw count cleared (0x1CE7358), the textures' group set from 0x12E280's. By
    // the state: 0, once the wait is out, SaveEnableCheck: -1 to state 3, 0 to state 2, 1 gives 1 (done); 2 and 3
    // draw their screen (0x2995A8's or 0x2995B8's texture, 640 x 448, by 0x15BD00), the pad's 0x20 back to 0 with a
    // wait of 3, its 0x40 on to 4; 4 gives 1. Else the wait counts down to 0, and 0.
    DC_ROUTINE(0x142880, "MemCheckLoop__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        uint32_t rect = 0x20, name = 0x2995a8; // state 2's screen; state 3's at sp + 0x30, 0x2995B8
        // A screen's return sites: from 0x12E280, GetTexture, 0x15BD00, the two pad checks.
        static constexpr uint32_t kScreen2[5] = {0x142980, 0x1429a0, 0x1429bc, 0x1429d0, 0x1429f8};
        static constexpr uint32_t kScreen3[5] = {0x142a30, 0x142a50, 0x142a6c, 0x142a80, 0x142aa8};
        const uint32_t *sites = kScreen2;
        switch (call.from)
        {
        case 0x14289c: goto started;
        case 0x1428b4: goto grouped;
        case 0x14290c: goto checked;
        case 0x142980: goto screen1;
        case 0x1429a0: goto screen2;
        case 0x1429bc: goto screen3;
        case 0x1429d0: goto screen4;
        case 0x1429f8: goto screen5;
        case 0x142a30: sites = kScreen3, rect = 0x30, name = 0x2995b8; goto screen1;
        case 0x142a50: sites = kScreen3, rect = 0x30, name = 0x2995b8; goto screen2;
        case 0x142a6c: sites = kScreen3, rect = 0x30, name = 0x2995b8; goto screen3;
        case 0x142a80: sites = kScreen3, rect = 0x30, name = 0x2995b8; goto screen4;
        case 0x142aa8: sites = kScreen3, rect = 0x30, name = 0x2995b8; goto screen5;
        default: break;
        }
        call.open(0x40, saves);
        r[1].ud[0] = 0x1ce0000;
        menuDebugFont(call.ram).textLen = 0;
        if (call.callGuest(8, 0x12e280, 0x14289c))
            return;
    started:
        r[3].ud[0] = 0x1c70000;
        r[4].ud[0] = sx(kTextures);
        r[5] = r[2];
        r[6] = {};
        if (call.callGuest(8, 0x133070, 0x1428b4))
            return;
    grouped:
        r[3].ud[0] = sx(w.memCheckState);
        switch (r[3].ud[0])
        {
        case 4:
            r[2].ud[0] = 4;
            r[2].ud[0] = 1;
            goto out;
        case 3:
            r[2].ud[0] = 3;
            sites = kScreen3, rect = 0x30, name = 0x2995b8;
            goto screen;
        case 2:
            r[2].ud[0] = 2;
            goto screen;
        case 1:
            r[2].ud[0] = 1;
            goto wait;
        case 0:
            r[2].ud[0] = 1;
            break;
        default:
            r[2].ud[0] = 1;
            goto wait;
        }
        r[2].ud[0] = sx(w.memCheckWait);
        if (!(static_cast<int64_t>(r[2].ud[0]) > 0))
        {
            if (call.callGuest(8, 0x223ac0, 0x14290c)) // SaveEnableCheck
                return;
        checked:
            r[3].ud[0] = sx(0xffffffff);
            if (r[2].ud[0] == r[3].ud[0])
            {
                r[2].ud[0] = 3;
                w.memCheckState = 3;
                goto wait;
            }
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = 2;
                w.memCheckState = 2;
                goto wait;
            }
            r[3].ud[0] = 1;
            if (r[2].ud[0] == r[3].ud[0])
            {
                r[2] = r[3];
                goto out;
            }
            goto wait;
        screen:
            word(call, call.sp() + rect) = 0;
            word(call, call.sp() + rect + 4) = 0;
            r[2].ud[0] = 0x280;
            word(call, call.sp() + rect + 8) = 0x280;
            r[2].ud[0] = 0x1c0;
            word(call, call.sp() + rect + 0xc) = 0x1c0;
            if (call.callGuest(8, 0x12e280, sites[0]))
                return;
        screen1:
            r[16] = r[2];
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = sx(kTextures);
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = sx(name);
            r[6].ud[0] = sx(0xffffffff);
            if (call.callGuest(8, 0x1312d0, sites[1])) // CTextureManager::GetTexture
                return;
        screen2:
            r[4] = r[16];
            r[5] = r[2];
            r[6].ud[0] = sx(call.sp() + rect);
            r[7] = {};
            r[8] = {};
            if (call.callGuest(8, 0x15bd00, sites[2]))
                return;
        screen3:
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = sx(0x1cbc540);
            r[5].ud[0] = 0x20;
            if (call.callGuest(8, 0x12b870, sites[3])) // CGamePad::Down
                return;
        screen4:
            if (r[2].ud[0] != 0)
            {
                w.memCheckState = 0;
                r[2].ud[0] = 3;
                w.memCheckWait = 3;
            }
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = sx(0x1cbc540);
            r[5].ud[0] = 0x40;
            if (call.callGuest(8, 0x12b870, sites[4])) // CGamePad::Down
                return;
        screen5:
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = 4;
                w.memCheckState = 4;
            }
        }
    wait:
        w.memCheckWait = w.memCheckWait - 1;
        r[2].ud[0] = sx(w.memCheckWait);
        if (static_cast<int64_t>(r[2].ud[0]) < 0)
            w.memCheckWait = 0;
        r[2] = {};
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x142880, 0x14289c, 0x1428b4, 0x14290c, 0x142980, 0x1429a0, 0x1429bc, 0x1429d0, 0x1429f8, 0x142a30,
               0x142a50, 0x142a6c, 0x142a80, 0x142aa8);

    // void InitSave(): the save screen's set-up from the title: the data buffers (InitializeDataBuffer;
    // SetDataBuffer(0x2AB030, 100000); SetPacketReadBuffer(10000, 100000)); the textures (CTextureManager::Initialize
    // with 0x3FE0 entries, EnterTextureFile(0x2522D0), LoadTextureBlock(-1, readBuffer's)); the menu's data
    // (0x299688) and its fixed textures; "stayframe"'s texture kept (world.h: stayFrameTexture); the system window's
    // messages (0x1DA2350, systemMesEntry's); 0x1D243C0 = 0x1CF8B40; InitMenuSave(saveMenuMode, 1, the buffer).
    DC_ROUTINE(0x142b00, "InitSave__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        constexpr uint32_t kTextures = 0x1c75870;
        switch (call.from)
        {
        case 0x142b10: goto buffers;
        case 0x142b28: goto packets;
        case 0x142b3c: goto textures;
        case 0x142b50: goto entered;
        case 0x142b68: goto block;
        case 0x142b80: goto menuData;
        case 0x142b94: goto fixed;
        case 0x142ba8: goto stay;
        case 0x142bc4: goto stayGot;
        case 0x142bdc: goto mes;
        case 0x142c00: goto out;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x125990, 0x142b10)) // InitializeDataBuffer
            return;
    buffers:
        r[2].ud[0] = 0x2b0000;
        r[4].ud[0] = sx(0x2ab030);
        r[2].ud[0] = 0x10000;
        r[5].ud[0] = 0x186a0;
        if (call.callGuest(8, 0x125a90, 0x142b28)) // SetDataBuffer
            return;
    packets:
        r[4].ud[0] = 0x2710;
        r[2].ud[0] = 0x10000;
        r[5].ud[0] = 0x186a0;
        if (call.callGuest(8, 0x125ae0, 0x142b3c)) // SetPacketReadBuffer
            return;
    textures:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = sx(kTextures);
        r[5].ud[0] = 0x3fe0;
        if (call.callGuest(8, 0x130fc0, 0x142b50)) // CTextureManager::Initialize
            return;
    entered:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = sx(kTextures);
        r[2].ud[0] = 0x250000;
        r[5].ud[0] = sx(0x2522d0);
        if (call.callGuest(8, 0x134260, 0x142b68)) // CTextureManager::EnterTextureFile
            return;
    block:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = sx(kTextures);
        r[5].ud[0] = sx(0xffffffff);
        r[6].ud[0] = sx(world().readBuffer);
        if (call.callGuest(8, 0x133d30, 0x142b80)) // CTextureManager::LoadTextureBlock
            return;
    menuData:
        r[5].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = sx(0x299688);
        if (call.callGuest(8, 0x22bb40, 0x142b94)) // LoadFileMenuData
            return;
    fixed:
        r[5].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = sx(kTextures);
        if (call.callGuest(8, 0x132930, 0x142ba8)) // CTextureManager::EnterFixTextureZ
            return;
    stay:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = sx(kTextures);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = sx(0x299698);
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x142bc4)) // CTextureManager::GetTexture ("stayframe")
            return;
    stayGot:
        w.stayFrameTexture = r[2].uw[0];
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = sx(0x1da2350);
        r[5].ud[0] = sx(world().systemMesEntry);
        if (call.callGuest(8, 0x14da30, 0x142bdc)) // ClsMes::SetBuff_system
            return;
    mes:
        r[2].ud[0] = 0x1d00000;
        r[2].ud[0] = sx(0x1cf8b40);
        r[1].ud[0] = 0x1d20000;
        editSystemMes(call.ram).glyphBuf = r[2].uw[0];
        r[6].ud[0] = sx(world().readBuffer);
        r[4].ud[0] = sx(world().saveMenuMode);
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x21fb10, 0x142c00)) // InitMenuSave
            return;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x142b00, 0x142b10, 0x142b28, 0x142b3c, 0x142b50, 0x142b68, 0x142b80, 0x142b94, 0x142ba8, 0x142bc4,
               0x142bdc, 0x142c00);

    // LoopSave(): it calls MenuSaveKey, DrawMenuSave.
    DC_ROUTINE(0x142c10, "LoopSave__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x142c24: goto L142c24;
        case 0x142c34: goto L142c34;
        default: break;
        }
        call.open(0x20, saves);
        if (call.callGuest(8, 0x21fed0, 0x142c24)) // MenuSaveKey
            return;
    L142c24:
        r[16] = r[2];
        r[4] = {};
        if (call.callGuest(8, 0x2203d0, 0x142c34)) // DrawMenuSave
            return;
    L142c34:
        r[2] = r[16];
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x142c10, 0x142c24, 0x142c34);

    // TrialEndInit(): a leaf (no calls).
    DC_ROUTINE(0x142c50, "TrialEndInit__Fv", leaf, v0)
    {
        return;
    }

    // TrialEndLoop(): a leaf (no calls).
    DC_ROUTINE(0x142c60, "TrialEndLoop__Fv", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = 1;
        return;
    }

    // TrialStart(): a leaf (no calls).
    DC_ROUTINE(0x142c70, "TrialStart__Fv", leaf, v0)
    {
        return;
    }

    // CheckTrialEnd(): a leaf (no calls).
    DC_ROUTINE(0x142c80, "CheckTrialEnd__Fv", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2] = {};
        return;
    }

    // MAP_NPC_MODEL::__as(const MAP_NPC_MODEL &): it calls CCharacter::__as.
    DC_ROUTINE(0x142c90, "__as__13MAP_NPC_MODELFRC13MAP_NPC_MODEL", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x142cb0: goto L142cb0;
        case 0x142d1c: goto L142d1c;
        case 0x142d4c: goto L142d4c;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = r[4];
        r[16] = r[5];
        if (call.callGuest(8, 0x142da0, 0x142cb0)) // CCharacter::__as
            return;
    L142cb0:
        f[2] = DC_FIELD(MAP_NPC_MODEL, word11B4, call.ram, r[16].uw[0]);
        f[1] = DC_FIELD(MAP_NPC_MODEL, word11B8, call.ram, r[16].uw[0]);
        f[0] = DC_FIELD(MAP_NPC_MODEL, word11BC, call.ram, r[16].uw[0]);
        DC_FIELD(MAP_NPC_MODEL, word11B0, call.ram, r[17].uw[0]) = DC_FIELD(MAP_NPC_MODEL, word11B0, call.ram, r[16].uw[0]);
        DC_FIELD(MAP_NPC_MODEL, word11B4, call.ram, r[17].uw[0]) = f[2];
        DC_FIELD(MAP_NPC_MODEL, word11B8, call.ram, r[17].uw[0]) = f[1];
        DC_FIELD(MAP_NPC_MODEL, word11BC, call.ram, r[17].uw[0]) = f[0];
        f[3] = DC_FIELD(MAP_NPC_MODEL, word11C0, call.ram, r[16].uw[0]);
        f[2] = DC_FIELD(MAP_NPC_MODEL, word11C4, call.ram, r[16].uw[0]);
        f[1] = DC_FIELD(MAP_NPC_MODEL, word11C8, call.ram, r[16].uw[0]);
        f[0] = DC_FIELD(MAP_NPC_MODEL, word11CC, call.ram, r[16].uw[0]);
        DC_FIELD(MAP_NPC_MODEL, word11C0, call.ram, r[17].uw[0]) = f[3];
        DC_FIELD(MAP_NPC_MODEL, word11C4, call.ram, r[17].uw[0]) = f[2];
        DC_FIELD(MAP_NPC_MODEL, word11C8, call.ram, r[17].uw[0]) = f[1];
        DC_FIELD(MAP_NPC_MODEL, word11CC, call.ram, r[17].uw[0]) = f[0];
        DC_FIELD(MAP_NPC_MODEL, word11D0, call.ram, r[17].uw[0]) = DC_FIELD(MAP_NPC_MODEL, word11D0, call.ram, r[16].uw[0]);
        DC_FIELD(MAP_NPC_MODEL, word11D4, call.ram, r[17].uw[0]) = DC_FIELD(MAP_NPC_MODEL, word11D4, call.ram, r[16].uw[0]);
        DC_FIELD(MAP_NPC_MODEL, word11D8, call.ram, r[17].uw[0]) = DC_FIELD(MAP_NPC_MODEL, word11D8, call.ram, r[16].uw[0]);
        r[2].ud[0] = sx(DC_FIELD(MAP_NPC_MODEL, word11DC, call.ram, r[16].uw[0]));
        DC_FIELD(MAP_NPC_MODEL, word11DC, call.ram, r[17].uw[0]) = r[2].uw[0];
        r[6].ud[0] = sx(r[16].uw[0] + 0x11e0);
        r[5].ud[0] = sx(r[17].uw[0] + 0x11e0);
        r[4].ud[0] = 0x20;
        for (;;)
        {
        L142d1c:
            r[3].ud[0] = sx(word(call, r[6].uw[0]));
            r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x4));
            r[6].ud[0] = sx(r[6].uw[0] + 0x8);
            r[4].ud[0] = sx(r[4].uw[0] - 0x1);
            word(call, r[5].uw[0]) = r[3].uw[0];
            word(call, r[5].uw[0] + 0x4) = r[2].uw[0];
            r[5].ud[0] = sx(r[5].uw[0] + 0x8);
            if (sd(r[4].ud[0]) <= 0)
                break;
            if (call.checkpoint(32, 0x142d1c))
                return;
        }
        r[6].ud[0] = sx(r[16].uw[0] + 0x12e0);
        r[5].ud[0] = sx(r[17].uw[0] + 0x12e0);
        r[4].ud[0] = 8;
        for (;;)
        {
        L142d4c:
            r[3].ud[0] = sx(word(call, r[6].uw[0]));
            r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x4));
            r[6].ud[0] = sx(r[6].uw[0] + 0x8);
            r[4].ud[0] = sx(r[4].uw[0] - 0x1);
            word(call, r[5].uw[0]) = r[3].uw[0];
            word(call, r[5].uw[0] + 0x4) = r[2].uw[0];
            r[5].ud[0] = sx(r[5].uw[0] + 0x8);
            if (sd(r[4].ud[0]) <= 0)
                break;
            if (call.checkpoint(32, 0x142d4c))
                return;
        }
        DC_FIELD(MAP_NPC_MODEL, word1320, call.ram, r[17].uw[0]) = DC_FIELD(MAP_NPC_MODEL, word1320, call.ram, r[16].uw[0]);
        r[2] = r[17];
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x142c90, 0x142cb0, 0x142d1c, 0x142d4c);

    // CCharacter::__as(const CCharacter &): it calls CObject::__as.
    DC_ROUTINE(0x142da0, "__as__10CCharacterFRC10CCharacter", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x142dc0: goto L142dc0;
        case 0x142e24: goto L142e24;
        case 0x142e64: goto L142e64;
        case 0x142e94: goto L142e94;
        case 0x142ec4: goto L142ec4;
        case 0x142ef4: goto L142ef4;
        case 0x142f24: goto L142f24;
        case 0x142f54: goto L142f54;
        case 0x142f84: goto L142f84;
        case 0x142fb4: goto L142fb4;
        case 0x143014: goto L143014;
        case 0x14305c: goto L14305c;
        case 0x1430ec: goto L1430ec;
        case 0x14311c: goto L14311c;
        case 0x14316c: goto L14316c;
        case 0x14319c: goto L14319c;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = r[4];
        r[16] = r[5];
        if (call.callGuest(8, 0x1431e0, 0x142dc0)) // CObject::__as
            return;
    L142dc0:
        DC_FIELD(CCharacter, bodyRadius, call.ram, r[17].uw[0]) = DC_FIELD(CCharacter, bodyRadius, call.ram, r[16].uw[0]);
        DC_FIELD(CCharacter, shopTalkScale, call.ram, r[17].uw[0]) = DC_FIELD(CCharacter, shopTalkScale, call.ram, r[16].uw[0]);
        DC_FIELD(CCharacter, bodySizeC, call.ram, r[17].uw[0]) = DC_FIELD(CCharacter, bodySizeC, call.ram, r[16].uw[0]);
        DC_FIELD(CCharacter, rootFrame, call.ram, r[17].uw[0]) = DC_FIELD(CCharacter, rootFrame, call.ram, r[16].uw[0]);
        DC_FIELD(CCharacter, partFrame, call.ram, r[17].uw[0]) = DC_FIELD(CCharacter, partFrame, call.ram, r[16].uw[0]);
        f[3] = DC_FIELD(CCharacter, texName0, call.ram, r[16].uw[0]);
        f[2] = DC_FIELD(CCharacter, texName1, call.ram, r[16].uw[0]);
        f[1] = DC_FIELD(CCharacter, texName2, call.ram, r[16].uw[0]);
        f[0] = DC_FIELD(CCharacter, texName3, call.ram, r[16].uw[0]);
        DC_FIELD(CCharacter, texName0, call.ram, r[17].uw[0]) = f[3];
        DC_FIELD(CCharacter, texName1, call.ram, r[17].uw[0]) = f[2];
        DC_FIELD(CCharacter, texName2, call.ram, r[17].uw[0]) = f[1];
        DC_FIELD(CCharacter, texName3, call.ram, r[17].uw[0]) = f[0];
        DC_FIELD(CCharacter, infoCopy, call.ram, r[17].uw[0]) = DC_FIELD(CCharacter, infoCopy, call.ram, r[16].uw[0]);
        r[2].ud[0] = sx(DC_FIELD(CCharacter, infoSize, call.ram, r[16].uw[0]));
        DC_FIELD(CCharacter, infoSize, call.ram, r[17].uw[0]) = r[2].uw[0];
        r[6].ud[0] = sx(r[16].uw[0] + 0xdc);
        r[5].ud[0] = sx(r[17].uw[0] + 0xdc);
        r[4].ud[0] = 0x3e;
        for (;;)
        {
        L142e24:
            r[3].ud[0] = sx(word(call, r[6].uw[0]));
            r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x4));
            r[6].ud[0] = sx(r[6].uw[0] + 0x8);
            r[4].ud[0] = sx(r[4].uw[0] - 0x1);
            word(call, r[5].uw[0]) = r[3].uw[0];
            word(call, r[5].uw[0] + 0x4) = r[2].uw[0];
            r[5].ud[0] = sx(r[5].uw[0] + 0x8);
            if (sd(r[4].ud[0]) <= 0)
                break;
            if (call.checkpoint(32, 0x142e24))
                return;
        }
        DC_FIELD(CCharacter, frameData, call.ram, r[17].uw[0]) = DC_FIELD(CCharacter, frameData, call.ram, r[16].uw[0]);
        r[2].ud[0] = sx(DC_FIELD(CCharacter, shadowFrameData, call.ram, r[16].uw[0]));
        DC_FIELD(CCharacter, shadowFrameData, call.ram, r[17].uw[0]) = r[2].uw[0];
        r[6].ud[0] = sx(r[16].uw[0] + 0x2e0);
        r[5].ud[0] = sx(r[17].uw[0] + 0x2e0);
        r[4].ud[0] = 4;
        for (;;)
        {
        L142e64:
            lq(call.ram, r[6].uw[0], &r[3]);
            lq(call.ram, (r[6].uw[0] + 0x10), &r[2]);
            r[6].ud[0] = sx(r[6].uw[0] + 0x20);
            r[4].ud[0] = sx(r[4].uw[0] - 0x1);
            sq(call.ram, r[5].uw[0], &r[3]);
            sq(call.ram, (r[5].uw[0] + 0x10), &r[2]);
            r[5].ud[0] = sx(r[5].uw[0] + 0x20);
            if (sd(r[4].ud[0]) <= 0)
                break;
            if (call.checkpoint(32, 0x142e64))
                return;
        }
        r[6].ud[0] = sx(r[16].uw[0] + 0x360);
        r[5].ud[0] = sx(r[17].uw[0] + 0x360);
        r[4].ud[0] = 4;
        for (;;)
        {
        L142e94:
            lq(call.ram, r[6].uw[0], &r[3]);
            lq(call.ram, (r[6].uw[0] + 0x10), &r[2]);
            r[6].ud[0] = sx(r[6].uw[0] + 0x20);
            r[4].ud[0] = sx(r[4].uw[0] - 0x1);
            sq(call.ram, r[5].uw[0], &r[3]);
            sq(call.ram, (r[5].uw[0] + 0x10), &r[2]);
            r[5].ud[0] = sx(r[5].uw[0] + 0x20);
            if (sd(r[4].ud[0]) <= 0)
                break;
            if (call.checkpoint(32, 0x142e94))
                return;
        }
        r[6].ud[0] = sx(r[16].uw[0] + 0x3e0);
        r[5].ud[0] = sx(r[17].uw[0] + 0x3e0);
        r[4].ud[0] = 4;
        for (;;)
        {
        L142ec4:
            r[3].ud[0] = sx(DC_MEMBER(CCharacter, motionKeyStart, call.ram, r[6].uw[0]));
            r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x4));
            r[6].ud[0] = sx(r[6].uw[0] + 0x8);
            r[4].ud[0] = sx(r[4].uw[0] - 0x1);
            DC_MEMBER(CCharacter, motionKeyStart, call.ram, r[5].uw[0]) = r[3].uw[0];
            word(call, r[5].uw[0] + 0x4) = r[2].uw[0];
            r[5].ud[0] = sx(r[5].uw[0] + 0x8);
            if (sd(r[4].ud[0]) <= 0)
                break;
            if (call.checkpoint(32, 0x142ec4))
                return;
        }
        r[6].ud[0] = sx(r[16].uw[0] + 0x400);
        r[5].ud[0] = sx(r[17].uw[0] + 0x400);
        r[4].ud[0] = 4;
        for (;;)
        {
        L142ef4:
            r[3].ud[0] = sx(DC_MEMBER(CCharacter, motionKeyEnd, call.ram, r[6].uw[0]));
            r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x4));
            r[6].ud[0] = sx(r[6].uw[0] + 0x8);
            r[4].ud[0] = sx(r[4].uw[0] - 0x1);
            DC_MEMBER(CCharacter, motionKeyEnd, call.ram, r[5].uw[0]) = r[3].uw[0];
            word(call, r[5].uw[0] + 0x4) = r[2].uw[0];
            r[5].ud[0] = sx(r[5].uw[0] + 0x8);
            if (sd(r[4].ud[0]) <= 0)
                break;
            if (call.checkpoint(32, 0x142ef4))
                return;
        }
        r[6].ud[0] = sx(r[16].uw[0] + 0x420);
        r[5].ud[0] = sx(r[17].uw[0] + 0x420);
        r[4].ud[0] = 0x80;
        for (;;)
        {
        L142f24:
            r[3].ud[0] = sx(word(call, r[6].uw[0]));
            r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x4));
            r[6].ud[0] = sx(r[6].uw[0] + 0x8);
            r[4].ud[0] = sx(r[4].uw[0] - 0x1);
            word(call, r[5].uw[0]) = r[3].uw[0];
            word(call, r[5].uw[0] + 0x4) = r[2].uw[0];
            r[5].ud[0] = sx(r[5].uw[0] + 0x8);
            if (sd(r[4].ud[0]) <= 0)
                break;
            if (call.checkpoint(32, 0x142f24))
                return;
        }
        r[6].ud[0] = sx(r[16].uw[0] + 0x820);
        r[5].ud[0] = sx(r[17].uw[0] + 0x820);
        r[4].ud[0] = 0x80;
        for (;;)
        {
        L142f54:
            r[3].ud[0] = sx(word(call, r[6].uw[0]));
            r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x4));
            r[6].ud[0] = sx(r[6].uw[0] + 0x8);
            r[4].ud[0] = sx(r[4].uw[0] - 0x1);
            word(call, r[5].uw[0]) = r[3].uw[0];
            word(call, r[5].uw[0] + 0x4) = r[2].uw[0];
            r[5].ud[0] = sx(r[5].uw[0] + 0x8);
            if (sd(r[4].ud[0]) <= 0)
                break;
            if (call.checkpoint(32, 0x142f54))
                return;
        }
        r[6].ud[0] = sx(r[16].uw[0] + 0xc20);
        r[5].ud[0] = sx(r[17].uw[0] + 0xc20);
        r[4].ud[0] = 4;
        for (;;)
        {
        L142f84:
            r[3].ud[0] = sx(DC_MEMBER(CCharacter, motionTypes, call.ram, r[6].uw[0]));
            r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x4));
            r[6].ud[0] = sx(r[6].uw[0] + 0x8);
            r[4].ud[0] = sx(r[4].uw[0] - 0x1);
            DC_MEMBER(CCharacter, motionTypes, call.ram, r[5].uw[0]) = r[3].uw[0];
            word(call, r[5].uw[0] + 0x4) = r[2].uw[0];
            r[5].ud[0] = sx(r[5].uw[0] + 0x8);
            if (sd(r[4].ud[0]) <= 0)
                break;
            if (call.checkpoint(32, 0x142f84))
                return;
        }
        r[6].ud[0] = sx(r[16].uw[0] + 0xc40);
        r[5].ud[0] = sx(r[17].uw[0] + 0xc40);
        r[4].ud[0] = 4;
        for (;;)
        {
        L142fb4:
            r[3].ud[0] = sx(DC_MEMBER(CCharacter, shadowMotionTypes, call.ram, r[6].uw[0]));
            r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x4));
            r[6].ud[0] = sx(r[6].uw[0] + 0x8);
            r[4].ud[0] = sx(r[4].uw[0] - 0x1);
            DC_MEMBER(CCharacter, shadowMotionTypes, call.ram, r[5].uw[0]) = r[3].uw[0];
            word(call, r[5].uw[0] + 0x4) = r[2].uw[0];
            r[5].ud[0] = sx(r[5].uw[0] + 0x8);
            if (sd(r[4].ud[0]) <= 0)
                break;
            if (call.checkpoint(32, 0x142fb4))
                return;
        }
        DC_FIELD(CCharacter, motionOverride, call.ram, r[17].uw[0]) = DC_FIELD(CCharacter, motionOverride, call.ram, r[16].uw[0]);
        DC_FIELD(CCharacter, motionFlags, call.ram, r[17].uw[0]) = DC_FIELD(CCharacter, motionFlags, call.ram, r[16].uw[0]);
        DC_FIELD(CCharacter, motionNo, call.ram, r[17].uw[0]) = DC_FIELD(CCharacter, motionNo, call.ram, r[16].uw[0]);
        f[0] = DC_FIELD(CCharacter, wordC6C, call.ram, r[16].uw[0]);
        DC_FIELD(CCharacter, wordC6C, call.ram, r[17].uw[0]) = f[0];
        DC_FIELD(CCharacter, motionState, call.ram, r[17].uw[0]) = DC_FIELD(CCharacter, motionState, call.ram, r[16].uw[0]);
        r[2].ud[0] = sx(DC_FIELD(CCharacter, cloths, call.ram, r[16].uw[0]));
        DC_FIELD(CCharacter, cloths, call.ram, r[17].uw[0]) = r[2].uw[0];
        r[6].ud[0] = sx(r[16].uw[0] + 0xc78);
        r[5].ud[0] = sx(r[17].uw[0] + 0xc78);
        r[4].ud[0] = 4;
        for (;;)
        {
        L143014:
            r[3].ud[0] = sx(word(call, r[6].uw[0]));
            r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x4));
            r[6].ud[0] = sx(r[6].uw[0] + 0x8);
            r[4].ud[0] = sx(r[4].uw[0] - 0x1);
            word(call, r[5].uw[0]) = r[3].uw[0];
            word(call, r[5].uw[0] + 0x4) = r[2].uw[0];
            r[5].ud[0] = sx(r[5].uw[0] + 0x8);
            if (sd(r[4].ud[0]) <= 0)
                break;
            if (call.checkpoint(32, 0x143014))
                return;
        }
        DC_FIELD(CCharacter, clothWind, call.ram, r[17].uw[0]) = DC_FIELD(CCharacter, clothWind, call.ram, r[16].uw[0]);
        DC_FIELD(CCharacter, lightDim, call.ram, r[17].uw[0]) = DC_FIELD(CCharacter, lightDim, call.ram, r[16].uw[0]);
        r[2].ud[0] = sx(DC_FIELD(CCharacter, tintTarget, call.ram, r[16].uw[0]));
        DC_FIELD(CCharacter, tintTarget, call.ram, r[17].uw[0]) = r[2].uw[0];
        r[6].ud[0] = sx(r[16].uw[0] + 0xcb0);
        r[5].ud[0] = sx(r[17].uw[0] + 0xcb0);
        r[4].ud[0] = 4;
        for (;;)
        {
        L14305c:
            r[3].ud[0] = sx(word(call, r[6].uw[0]));
            r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x4));
            r[6].ud[0] = sx(r[6].uw[0] + 0x8);
            r[4].ud[0] = sx(r[4].uw[0] - 0x1);
            word(call, r[5].uw[0]) = r[3].uw[0];
            word(call, r[5].uw[0] + 0x4) = r[2].uw[0];
            r[5].ud[0] = sx(r[5].uw[0] + 0x8);
            if (sd(r[4].ud[0]) <= 0)
                break;
            if (call.checkpoint(32, 0x14305c))
                return;
        }
        f[2] = DC_FIELD(CCharacter, tintG, call.ram, r[16].uw[0]);
        f[1] = DC_FIELD(CCharacter, tintB, call.ram, r[16].uw[0]);
        f[0] = DC_FIELD(CCharacter, tintW, call.ram, r[16].uw[0]);
        DC_FIELD(CCharacter, tintR, call.ram, r[17].uw[0]) = DC_FIELD(CCharacter, tintR, call.ram, r[16].uw[0]);
        DC_FIELD(CCharacter, tintG, call.ram, r[17].uw[0]) = f[2];
        DC_FIELD(CCharacter, tintB, call.ram, r[17].uw[0]) = f[1];
        DC_FIELD(CCharacter, tintW, call.ram, r[17].uw[0]) = f[0];
        f[2] = DC_FIELD(CCharacter, ambientAddG, call.ram, r[16].uw[0]);
        f[1] = DC_FIELD(CCharacter, ambientAddB, call.ram, r[16].uw[0]);
        f[0] = DC_FIELD(CCharacter, ambientAlpha, call.ram, r[16].uw[0]);
        DC_FIELD(CCharacter, ambientAddR, call.ram, r[17].uw[0]) = DC_FIELD(CCharacter, ambientAddR, call.ram, r[16].uw[0]);
        DC_FIELD(CCharacter, ambientAddG, call.ram, r[17].uw[0]) = f[2];
        DC_FIELD(CCharacter, ambientAddB, call.ram, r[17].uw[0]) = f[1];
        DC_FIELD(CCharacter, ambientAlpha, call.ram, r[17].uw[0]) = f[0];
        f[3] = DC_FIELD(CCharacter, lightScale, call.ram, r[16].uw[0]);
        f[2] = DC_FIELD(CCharacter, wordCF4, call.ram, r[16].uw[0]);
        f[1] = DC_FIELD(CCharacter, wordCF8, call.ram, r[16].uw[0]);
        f[0] = DC_FIELD(CCharacter, lightScaleMin, call.ram, r[16].uw[0]);
        DC_FIELD(CCharacter, lightScale, call.ram, r[17].uw[0]) = f[3];
        DC_FIELD(CCharacter, wordCF4, call.ram, r[17].uw[0]) = f[2];
        DC_FIELD(CCharacter, wordCF8, call.ram, r[17].uw[0]) = f[1];
        DC_FIELD(CCharacter, lightScaleMin, call.ram, r[17].uw[0]) = f[0];
        r[6].ud[0] = sx(r[16].uw[0] + 0xd00);
        r[5].ud[0] = sx(r[17].uw[0] + 0xd00);
        r[4].ud[0] = 0xc;
        for (;;)
        {
        L1430ec:
            r[3].ud[0] = sx(word(call, r[6].uw[0]));
            r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x4));
            r[6].ud[0] = sx(r[6].uw[0] + 0x8);
            r[4].ud[0] = sx(r[4].uw[0] - 0x1);
            word(call, r[5].uw[0]) = r[3].uw[0];
            word(call, r[5].uw[0] + 0x4) = r[2].uw[0];
            r[5].ud[0] = sx(r[5].uw[0] + 0x8);
            if (sd(r[4].ud[0]) <= 0)
                break;
            if (call.checkpoint(32, 0x1430ec))
                return;
        }
        r[6].ud[0] = sx(r[16].uw[0] + 0xd60);
        r[5].ud[0] = sx(r[17].uw[0] + 0xd60);
        r[4].ud[0] = 0xf;
        for (;;)
        {
        L14311c:
            r[3].ud[0] = sx(word(call, r[6].uw[0]));
            r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x4));
            r[6].ud[0] = sx(r[6].uw[0] + 0x8);
            r[4].ud[0] = sx(r[4].uw[0] - 0x1);
            word(call, r[5].uw[0]) = r[3].uw[0];
            word(call, r[5].uw[0] + 0x4) = r[2].uw[0];
            r[5].ud[0] = sx(r[5].uw[0] + 0x8);
            if (sd(r[4].ud[0]) <= 0)
                break;
            if (call.checkpoint(32, 0x14311c))
                return;
        }
        DC_FIELD(CCharacter, footSoundId, call.ram, r[17].uw[0]) = DC_FIELD(CCharacter, footSoundId, call.ram, r[16].uw[0]);
        DC_FIELD(CCharacter, footSoundOn, call.ram, r[17].uw[0]) = DC_FIELD(CCharacter, footSoundOn, call.ram, r[16].uw[0]);
        DC_FIELD(CCharacter, footSoundWait, call.ram, r[17].uw[0]) = DC_FIELD(CCharacter, footSoundWait, call.ram, r[16].uw[0]);
        r[2].ud[0] = sx(DC_FIELD(CCharacter, eventsOn, call.ram, r[16].uw[0]));
        DC_FIELD(CCharacter, eventsOn, call.ram, r[17].uw[0]) = r[2].uw[0];
        r[6].ud[0] = sx(r[16].uw[0] + 0xde8);
        r[5].ud[0] = sx(r[17].uw[0] + 0xde8);
        r[4].ud[0] = 0x50;
        for (;;)
        {
        L14316c:
            r[3].ud[0] = sx(word(call, r[6].uw[0]));
            r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x4));
            r[6].ud[0] = sx(r[6].uw[0] + 0x8);
            r[4].ud[0] = sx(r[4].uw[0] - 0x1);
            word(call, r[5].uw[0]) = r[3].uw[0];
            word(call, r[5].uw[0] + 0x4) = r[2].uw[0];
            r[5].ud[0] = sx(r[5].uw[0] + 0x8);
            if (sd(r[4].ud[0]) <= 0)
                break;
            if (call.checkpoint(32, 0x14316c))
                return;
        }
        r[6].ud[0] = sx(r[16].uw[0] + 0x1068);
        r[5].ud[0] = sx(r[17].uw[0] + 0x1068);
        r[4].ud[0] = 0x28;
        for (;;)
        {
        L14319c:
            r[3].ud[0] = sx(word(call, r[6].uw[0]));
            r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x4));
            r[6].ud[0] = sx(r[6].uw[0] + 0x8);
            r[4].ud[0] = sx(r[4].uw[0] - 0x1);
            word(call, r[5].uw[0]) = r[3].uw[0];
            word(call, r[5].uw[0] + 0x4) = r[2].uw[0];
            r[5].ud[0] = sx(r[5].uw[0] + 0x8);
            if (sd(r[4].ud[0]) <= 0)
                break;
            if (call.checkpoint(32, 0x14319c))
                return;
        }
        r[2] = r[17];
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x142da0, 0x142dc0, 0x142e24, 0x142e64, 0x142e94, 0x142ec4, 0x142ef4, 0x142f24, 0x142f54, 0x142f84,
               0x142fb4, 0x143014, 0x14305c, 0x1430ec, 0x14311c, 0x14316c, 0x14319c);
}
