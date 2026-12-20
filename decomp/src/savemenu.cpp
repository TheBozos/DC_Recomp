// The save menu: its textures and memory card icon loaded once (SaveMenuTextureEnter), its screen (DrawMenuSave) and
// each of the twelve slots, a saved game's board (DrawSaveBoard) or an empty one (DrawNewFileTemplete). What they keep
// in globals (the menu's texture and the cursor's breathing counter with its first-call byte) left guest RAM for the
// native world (world.h: save...); these are its only readers and writers. The menu's own state is a typed record of
// the native world (world.h: SaveMenu, was 0x1DA8AD0); the slots (the memory card access object, 0x1DA8280) stay in
// guest memory.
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
        constexpr uint32_t kA = 0x1da0000, kB = 0x1db0000; // the upper halves the original loads into at (r1)
        constexpr uint32_t kCard = 0x1da8280;     // CMemoryCardAccess
        constexpr uint32_t kSlotTextures = 0x1da8b10; // the boards' four textures
        constexpr uint32_t kTextures = 0x1c75870, kMes = 0x1da2350;
        constexpr uint32_t kReadBG = 0x13ece0, kReadBGSync = 0x13ee30, kGetReadBGFile = 0x13ec60,
                           kGetPackFile = 0x13f720,
                           kDeleteTextureBlock = 0x133700, kTextureBlockSync = 0x133a60,
                           kLoadTextureBlockEX = 0x1340c0, kGetTexture = 0x1312d0, kInitMenuMesSet = 0x22c140,
                           kSetBuff = 0x213850, kSetIconData = 0x213990, kMakeMcIconSysInfo = 0x213a00,
                           kMenuDrawMode = 0x15bc10, kAllFillBox = 0x22d1b0, kMenuWindow = 0x22d0e0,
                           kFptosi = 0x1110b0, kGetFuncNo = 0x213be0, kDrawNewFileTemplete = 0x223460,
                           kDrawSaveBoard = 0x222aa0, kPrintf = 0x104698, kDrawMenuClsMes = 0x22cea0,
                           kCosf = 0x11d6b0, kSinf = 0x11d8a0, kSpriteRGB = 0x22cf90, kSprite = 0x22cf20,
                           kDrawMainMenuIcon = 0x22dfa0, kAlphaInfo = 0x222940, kSpriteGradient = 0x22d030,
                           kDigits = 0x22df00, kTextureClip = 0x22de80, kCharaName = 0x23cb50, kSpriteEx = 0x15c980,
                           kLanguage = 0x12e280;

        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t lo(uint32_t base, uint32_t low)
        {
            return base + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(low)));
        }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint32_t &wA(const Call &call, uint32_t low) { call.ctx->r[1].ud[0] = kA; return word(call, lo(kA, low)); }
        // The menu's state (world().saveMenu), with the original's upper half left in at (r1) as its access does.
        template <typename T> T &nB(const Call &call, T &field) { call.ctx->r[1].ud[0] = kB; return field; }
        uint32_t &stack(const Call &call, uint32_t off) { return word(call, call.sp() + off); }
        void load128(const Call &call, int n, uint32_t a)
        {
            for (uint32_t i = 0; i < 4; ++i)
                call.ctx->r[n].uw[i] = word(call, a + i * 4);
        }
        void store128(const Call &call, uint32_t a, int n)
        {
            for (uint32_t i = 0; i < 4; ++i)
                word(call, a + i * 4) = call.ctx->r[n].uw[i];
        }
        void textures(const Call &call)
        {
            call.ctx->r[2].ud[0] = 0x1c70000;
            call.ctx->r[4].ud[0] = sx(kTextures);
        }
        void card(const Call &call)
        {
            call.ctx->r[2].ud[0] = kB;
            call.ctx->r[4].ud[0] = sx(kCard);
        }
        // Quads from register src to register dst, count of them (the original's lq/sq do-while, its back edge
        // checkpointed at head); resumed, on from the registers as they are.
        bool copyQuads(const Call &call, int src, int dst, uint32_t from, uint32_t to, uint32_t count, uint32_t head,
                       bool resumed)
        {
            auto &r = call.ctx->r;
            if (!resumed)
            {
                r[2].ud[0] = 0x290000;
                r[src].ud[0] = sx(from);
                r[dst].ud[0] = sx(call.sp() + to);
                r[3].ud[0] = count;
            }
            for (;;)
            {
                load128(call, 2, r[src].uw[0]);
                r[src].ud[0] = sx(r[src].uw[0] + 0x10);
                r[3].ud[0] = sx(r[3].uw[0] - 1);
                store128(call, r[dst].uw[0], 2);
                r[dst].ud[0] = sx(r[dst].uw[0] + 0x10);
                if (sd(r[3].ud[0]) <= 0)
                    return false;
                if (call.checkpoint(32, head))
                    return true;
            }
        }
        // One quad from a to sp + to (through v0, v1 the address).
        void copyQuad(const Call &call, uint32_t a, uint32_t to)
        {
            auto &r = call.ctx->r;
            r[2].ud[0] = sx(a);
            r[3].ud[0] = sx(call.sp() + to);
            load128(call, 2, r[2].uw[0]);
            store128(call, r[3].uw[0], 2);
        }
        void rect(const Call &call, uint32_t off, uint32_t x, uint32_t y, uint32_t w, uint32_t h)
        {
            stack(call, off) = x, stack(call, off + 4) = y, stack(call, off + 8) = w, stack(call, off + 12) = h;
        }
    }

    // int SaveMenuTextureEnter(): once the menu's background file is read (0, while it is not), its texture block
    // loaded, the menu's texture and the boards' four looked up, the menu's messages set (fade 0 or 2), the menu's
    // window state set, and the memory card's icon (the file's three parts) made. 1.
    DC_ROUTINE(0x222640, "SaveMenuTextureEnter__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x222660: goto served;
        case 0x222668: goto synced;
        case 0x222680: goto copyInfo;
        case 0x2226c0: goto file;
        case 0x2226dc: goto packed;
        case 0x2226fc: goto deleted;
        case 0x22270c: goto blockSynced;
        case 0x222724: goto loaded;
        case 0x222740: goto textured;
        case 0x222764: goto slot;
        case 0x222784: goto slotTextured;
        case 0x2227e0: goto mesPacked;
        case 0x2227f0: goto mesSet;
        case 0x22282c: goto copyIcon;
        case 0x22285c: goto part;
        case 0x222884: goto partPacked;
        case 0x2228b0: goto buffSet;
        case 0x2228c4: goto iconSet;
        case 0x2228d4: goto made;
        default: break;
        }
        call.open(0xc0, saves);
        if (call.callGuest(8, kReadBG, 0x222660))
            return;
    served:
        if (call.callGuest(8, kReadBGSync, 0x222668))
            return;
    synced:
        if (r[2].ud[0] != 0)
        {
            r[2] = r[0];
            goto out;
        }
        if (copyQuads(call, 5, 4, 0x293fe0, 0x50, 2, 0x222680, false))
            return;
        goto infoCopied;
    copyInfo:
        if (copyQuads(call, 5, 4, 0, 0, 0, 0x222680, true))
            return;
    infoCopied:
        f[2] = word(call, r[5].uw[0]);
        word(call, r[4].uw[0]) = f[2];
        r[2].ud[0] = sx(nB(call, world().saveMenu.textureId));
        stack(call, 0x54) = r[2].uw[0];
        stack(call, 0x60) = r[2].uw[0];
        r[4] = r[0];
        if (call.callGuest(8, kGetReadBGFile, 0x2226c0))
            return;
    file:
        r[16] = r[2];
        r[4].ud[0] = sx(word(call, r[2].uw[0] + 0x8c));
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = sx(0x29ece0);
        r[6] = r[0];
        if (call.callGuest(8, kGetPackFile, 0x2226dc))
            return;
    packed:
        r[17] = r[2];
        stack(call, 0x5c) = r[17].uw[0];
        textures(call);
        r[5].ud[0] = sx(nB(call, world().saveMenu.textureId));
        if (call.callGuest(8, kDeleteTextureBlock, 0x2226fc))
            return;
    deleted:
        textures(call);
        if (call.callGuest(8, kTextureBlockSync, 0x22270c))
            return;
    blockSynced:
        textures(call);
        r[5].ud[0] = sx(0xffffffff);
        r[6].ud[0] = sx(call.sp() + 0x50);
        if (call.callGuest(8, kLoadTextureBlockEX, 0x222724))
            return;
    loaded:
        textures(call);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = sx(0x29ecf0);
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, kGetTexture, 0x222740))
            return;
    textured:
        world().saveTexture = r[2].uw[0];
        copyQuad(call, 0x294010, 0x80);
        r[18] = r[0];
        for (;;)
        {
            r[2].ud[0] = sd(r[18].ud[0]) < 4 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x222764))
                return;
        slot:
            r[19].ud[0] = sx(r[18].uw[0] << 2);
            r[3].ud[0] = sx(r[19].uw[0] + call.sp());
            textures(call);
            r[5].ud[0] = sx(word(call, r[3].uw[0] + 0x80));
            r[6].ud[0] = sx(0xffffffff);
            if (call.callGuest(8, kGetTexture, 0x222784))
                return;
        slotTextured:
            r[3].ud[0] = sx(kSlotTextures);
            r[3].ud[0] = sx(r[3].uw[0] + r[19].uw[0]);
            word(call, r[3].uw[0]) = r[2].uw[0];
            r[18].ud[0] = sx(r[18].uw[0] + 1);
        }
        r[3].ud[0] = sx(nB(call, world().saveMenu.mode));
        r[2].ud[0] = 2;
        if (r[3].ud[0] == 0 || r[3].ud[0] == 2)
        {
            r[4].ud[0] = sx(word(call, r[16].uw[0] + 0x8c));
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = sx(0x29eb18);
            r[6] = r[0];
            if (call.callGuest(8, kGetPackFile, 0x2227e0))
                return;
        mesPacked:
            r[4] = r[0];
            r[5] = r[2];
            if (call.callGuest(8, kInitMenuMesSet, 0x2227f0))
                return;
        }
    mesSet:
        r[2].ud[0] = 1;
        wA(call, 0x23e8) = 1;
        wA(call, 0x3a80) = 1;
        wA(call, 0x3a7c) = 0;
        wA(call, 0x3a98) = 1;
        r[2].ud[0] = sx(word(call, r[16].uw[0] + 0x90));
        r[17].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
        if (copyQuads(call, 5, 4, 0x294020, 0x90, 2, 0x22282c, false))
            return;
        goto iconCopied;
    copyIcon:
        if (copyQuads(call, 5, 4, 0, 0, 0, 0x22282c, true))
            return;
    iconCopied:
        f[2] = word(call, r[5].uw[0]);
        word(call, r[4].uw[0]) = f[2];
        r[18] = r[0];
        for (;;)
        {
            r[2].ud[0] = sd(r[18].ud[0]) < 3 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x22285c))
                return;
        part:
            r[2].ud[0] = sx(r[18].uw[0] << 1);
            r[2].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
            r[19].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = sx(r[19].uw[0] + call.sp());
            r[2].ud[0] = sx(r[2].uw[0] + 0x90);
            r[4].ud[0] = sx(word(call, r[16].uw[0] + 0x8c));
            r[5].ud[0] = sx(word(call, r[2].uw[0]));
            r[6].ud[0] = sx(r[2].uw[0] + 8);
            if (call.callGuest(8, kGetPackFile, 0x222884))
                return;
        partPacked:
            r[3].ud[0] = sx(r[19].uw[0] + call.sp());
            word(call, r[3].uw[0] + 0x94) = r[2].uw[0];
            r[18].ud[0] = sx(r[18].uw[0] + 1);
        }
        card(call);
        r[5] = r[17];
        if (call.callGuest(8, kSetBuff, 0x2228b0))
            return;
    buffSet:
        card(call);
        r[5].ud[0] = sx(call.sp() + 0x90);
        if (call.callGuest(8, kSetIconData, 0x2228c4))
            return;
    iconSet:
        card(call);
        if (call.callGuest(8, kMakeMcIconSysInfo, 0x2228d4))
            return;
    made:
        r[2].ud[0] = 1;
    out:
        call.close(0xc0, saves);
    }
    DC_RESUMES(0x222640, 0x222660, 0x222668, 0x222680, 0x2226c0, 0x2226dc, 0x2226fc, 0x22270c, 0x222724, 0x222740,
        0x222764, 0x222784, 0x2227e0, 0x2227f0, 0x22282c, 0x22285c, 0x222884, 0x2228b0, 0x2228c4, 0x2228d4);

    namespace
    {
        // DrawSaveBoard's and DrawNewFileTemplete's colour pair: the board's alpha bytes (GetSaveBoardAlphaInfo's two
        // outputs at sp + a, sp + b) into the two colours' alpha (registers ca, cb hold their addresses), read through
        // register t.
        void alphaBytes(const Call &call, int t, uint32_t a, uint32_t b, int ca, int cb)
        {
            auto &r = call.ctx->r;
            r[t].ud[0] = byte(call, call.sp() + a);
            byte(call, r[ca].uw[0]) = static_cast<uint8_t>(r[t].uw[0]);
            r[t].ud[0] = byte(call, call.sp() + b);
            byte(call, r[cb].uw[0]) = static_cast<uint8_t>(r[t].uw[0]);
        }
    }

    // void DrawNewFileTemplete(int x, int y, int alpha): an empty slot's board at (x, y rounded up to even): its three
    // strips of frame (each a left end, a middle and a right end), fading in by row, and the "new file" text in the
    // language's sprite.
    DC_ROUTINE(0x223460, "DrawNewFileTemplete__Fiii", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {19, 0x40}, {18, 0x30}, {17, 0x20},
                                                                    {16, 0x10}};
        // GetSaveBoardAlphaInfo(a0 from register s + k, a1, &sp[0x180], &sp[0x184], 0x80).
        const auto alphaInfo = [&](uint32_t a0, uint32_t a1) {
            r[4].ud[0] = sx(a0);
            r[5].ud[0] = a1;
            r[6].ud[0] = sx(call.sp() + 0x180);
            r[7].ud[0] = sx(call.sp() + 0x184);
            r[8].ud[0] = 0x80;
        };
        // DrawMenu2DSprite(0 (a0 from register a0from), texture, &sp[screen], &sp[tex], the two colours twice, 1).
        const auto sprite = [&](uint32_t screen, uint32_t tex) {
            r[2].ud[0] = 1;
            *Ptr<uint64_t>{call.ram, call.sp()} = r[2].ud[0];
            r[4].ud[0] = 0;
            r[5].ud[0] = sx(world().saveTexture);
            r[6].ud[0] = sx(call.sp() + screen);
            r[7].ud[0] = sx(call.sp() + tex);
            r[8].ud[0] = sx(call.sp() + 0x188);
            r[9] = r[8];
            r[10].ud[0] = sx(call.sp() + 0x18c);
            r[11] = r[10];
        };
        switch (call.from)
        {
        case 0x2234e8: goto row1;
        case 0x223558: goto left1;
        case 0x2235bc: goto right1;
        case 0x223624: goto middle1;
        case 0x223640: goto row2;
        case 0x2236b4: goto left2;
        case 0x22371c: goto right2;
        case 0x223788: goto middle2;
        case 0x2237a4: goto row3;
        case 0x223818: goto left3;
        case 0x223880: goto right3;
        case 0x22389c: goto text;
        case 0x2238ec: goto language;
        case 0x22391c: goto out;
        default: break;
        }
        call.open(0x190, saves);
        r[19] = r[4];
        r[18] = r[5];
        r[2].ud[0] = r[5].ud[0] & 1;
        if (sd(r[18].ud[0]) < 0 && r[2].ud[0] != 0)
            r[2].ud[0] = sx(r[2].uw[0] - 2);
        if (r[2].ud[0] != 0)
            r[18].ud[0] = sx(r[18].uw[0] + 1);
        r[2].ud[0] = sx(call.sp() + 0x188);
        f[0] = gpWord(call, -0x7688);
        word(call, r[2].uw[0]) = f[0];
        r[16].ud[0] = sx(call.sp() + 0x18b);
        byte(call, r[16].uw[0]) = static_cast<uint8_t>(r[6].uw[0]);
        r[2].ud[0] = sx(call.sp() + 0x18c);
        f[0] = gpWord(call, -0x7684);
        word(call, r[2].uw[0]) = f[0];
        r[17].ud[0] = sx(call.sp() + 0x18f);
        byte(call, r[17].uw[0]) = static_cast<uint8_t>(r[6].uw[0]);
        alphaInfo(r[18].uw[0], 0x10);
        if (call.callGuest(8, kAlphaInfo, 0x2234e8))
            return;
    row1:
        alphaBytes(call, 2, 0x180, 0x184, 16, 17);
        r[2].ud[0] = 0x120;
        stack(call, 0x70) = 0x120;
        r[2].ud[0] = 0x88;
        stack(call, 0x74) = 0x88;
        r[2] = r[5];
        stack(call, 0x78) = r[2].uw[0];
        stack(call, 0x7c) = r[2].uw[0];
        rect(call, 0x60, r[19].uw[0], r[18].uw[0], r[2].uw[0], 0xf);
        sprite(0x60, 0x70);
        if (call.callGuest(8, kSpriteEx, 0x223558))
            return;
    left1:
        rect(call, 0x90, 0x140, 0x88, 0x10, 0x10);
        r[3].ud[0] = 0x10;
        rect(call, 0x80, r[19].uw[0] + 0x170, r[18].uw[0], 0x10, 0xf);
        sprite(0x80, 0x90);
        if (call.callGuest(8, kSpriteEx, 0x2235bc))
            return;
    right1:
        rect(call, 0xb0, 0x130, 0x88, 0x10, 0x10);
        rect(call, 0xa0, r[19].uw[0] + 0x10, r[18].uw[0], 0x160, 0xf);
        sprite(0xa0, 0xb0);
        if (call.callGuest(8, kSpriteEx, 0x223624))
            return;
    middle1:
        alphaInfo(r[18].uw[0] + 0x78, 0x10);
        if (call.callGuest(8, kAlphaInfo, 0x223640))
            return;
    row2:
        alphaBytes(call, 2, 0x180, 0x184, 16, 17);
        r[3] = r[5];
        rect(call, 0xd0, 0x120, 0xa8, r[3].uw[0], r[3].uw[0]);
        rect(call, 0xc0, r[19].uw[0], r[18].uw[0] + 0x78, r[3].uw[0], 0xf);
        sprite(0xc0, 0xd0);
        if (call.callGuest(8, kSpriteEx, 0x2236b4))
            return;
    left2:
        r[3].ud[0] = 0x10;
        rect(call, 0xf0, 0x140, 0xa8, 0x10, 0x10);
        rect(call, 0xe0, r[19].uw[0] + 0x170, r[18].uw[0] + 0x78, 0x10, 0xf);
        sprite(0xe0, 0xf0);
        if (call.callGuest(8, kSpriteEx, 0x22371c))
            return;
    right2:
        rect(call, 0x110, 0x130, 0xa8, 0x10, 0x10);
        rect(call, 0x100, r[19].uw[0] + 0x10, r[18].uw[0] + 0x78, 0x160, 0xf);
        sprite(0x100, 0x110);
        if (call.callGuest(8, kSpriteEx, 0x223788))
            return;
    middle2:
        alphaInfo(r[18].uw[0] + 0x10, 0x68);
        if (call.callGuest(8, kAlphaInfo, 0x2237a4))
            return;
    row3:
        alphaBytes(call, 2, 0x180, 0x184, 16, 17);
        r[3].ud[0] = 0x10;
        rect(call, 0x130, 0x120, 0x98, 0x10, 0x10);
        rect(call, 0x120, r[19].uw[0], r[18].uw[0] + 0xf, 0x10, 0x69);
        sprite(0x120, 0x130);
        if (call.callGuest(8, kSpriteEx, 0x223818))
            return;
    left3:
        r[3].ud[0] = 0x10;
        rect(call, 0x150, 0x140, 0x98, 0x10, 0x10);
        rect(call, 0x140, r[19].uw[0] + 0x170, r[18].uw[0] + 0xf, 0x10, 0x69);
        sprite(0x140, 0x150);
        if (call.callGuest(8, kSpriteEx, 0x223880))
            return;
    right3:
        alphaInfo(r[18].uw[0] + 0x35, 0x1e);
        if (call.callGuest(8, kAlphaInfo, 0x22389c))
            return;
    text:
        alphaBytes(call, 2, 0x180, 0x184, 16, 17);
        r[4].ud[0] = 0x74;
        r[3] = r[5];
        rect(call, 0x170, 0x10c, 0xb8, 0x74, r[3].uw[0]);
        rect(call, 0x160, r[19].uw[0] + 0x86, r[18].uw[0] + 0x35, 0x74, r[3].uw[0]);
        r[2].ud[0] = sx(r[18].uw[0] + 0x35);
        if (call.callGuest(8, kLanguage, 0x2238ec))
            return;
    language:
        r[3].ud[0] = 1;
        *Ptr<uint64_t>{call.ram, call.sp()} = r[3].ud[0];
        r[4] = r[2];
        r[5].ud[0] = sx(world().saveTexture);
        r[6].ud[0] = sx(call.sp() + 0x160);
        r[7].ud[0] = sx(call.sp() + 0x170);
        r[8].ud[0] = sx(call.sp() + 0x188);
        r[9] = r[8];
        r[10].ud[0] = sx(call.sp() + 0x18c);
        r[11] = r[10];
        if (call.callGuest(8, kSpriteEx, 0x22391c))
            return;
    out:
        call.close(0x190, saves);
    }
    DC_RESUMES(0x223460, 0x2234e8, 0x223558, 0x2235bc, 0x223624, 0x223640, 0x2236b4, 0x22371c, 0x223788, 0x2237a4,
        0x223818, 0x223880, 0x22389c, 0x2238ec, 0x22391c);

    // void DrawSaveBoard(SAVEDATA_INFO *info, CTexture **textures, int x, int y, int unused, int alpha): a saved game's
    // board at (x, y): its frame, the saved floor's digits, the characters' names, the play time (h:mm:ss, at most
    // 99:59:59 + ...), the saved hours' digits, the dungeon's map icon (14 a row, its second texture past 14) and its
    // item boxes, each colour's alpha by its row (GetSaveBoardAlphaInfo).
    DC_ROUTINE(0x222aa0, "DrawSaveBoard__FP13SAVEDATA_INFOPP8CTextureiiii", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0xa0}, {30, 0x90}, {23, 0x80}, {22, 0x70},
            {21, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30}, {17, 0x20}, {16, 0x10}};
        // GetSaveBoardAlphaInfo(a0, a1, &sp[0x340], &sp[0x344], alpha).
        const auto alphaInfo = [&](int a0, uint32_t a1) {
            r[4] = r[a0];
            r[5].ud[0] = a1;
            r[6].ud[0] = sx(call.sp() + 0x340);
            r[7].ud[0] = sx(call.sp() + 0x344);
            r[8] = r[19];
        };
        // DrawMenu2DSprite(texture, &sp[screen], &sp[tex], the two colours twice).
        const auto sprite = [&](uint32_t screen, uint32_t tex) {
            r[4].ud[0] = sx(world().saveTexture);
            r[5].ud[0] = sx(call.sp() + screen);
            r[6].ud[0] = sx(call.sp() + tex);
            r[7].ud[0] = sx(call.sp() + 0x338);
            r[8] = r[7];
            r[9].ud[0] = sx(call.sp() + 0x33c);
            r[10] = r[9];
        };
        // v0 = register a / 10 (lo) or % 10 (hi), through v1 = 10.
        const auto tenth = [&](uint32_t value) {
            r[3].ud[0] = 0xa;
            r[2].ud[0] = sx(value);
            bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
        };
        // A number's digits right to left (digits at sp + n, count at sp + count, x in s0, y at sp + y): the digit's
        // cell clipped to the menu's 0x1C0 (MenuTextureClip), drawn, the number divided by ten.
        const auto digitClip = [&](uint32_t n, uint32_t yAt, uint32_t cellX) {
            stack(call, yAt) = r[17].uw[0];
            tenth(stack(call, n));
            r[3].ud[0] = call.ctx->hi;
            r[30].ud[0] = sx(stack(call, 0x178));
            r[2].ud[0] = sx(r[30].uw[0] - 1);
            r[16].ud[0] = sx(r[16].uw[0] - r[2].uw[0]);
            r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[30].uw[0], r[3].uw[0]);
            r[2].ud[0] = sx(stack(call, 0x170));
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            stack(call, cellX) = r[2].uw[0];
            r[2].ud[0] = sx(stack(call, 0x174));
            stack(call, yAt + 4) = r[2].uw[0];
            r[2].ud[0] = sx(stack(call, 0x17c));
            stack(call, yAt + 8) = r[2].uw[0];
            r[4].ud[0] = sx(call.sp() + yAt);
            r[5].ud[0] = sx(call.sp() + yAt + 4);
            r[6].ud[0] = sx(call.sp() + yAt + 8);
            r[7] = r[0];
            r[8].ud[0] = 0x1c0;
        };
        const auto digitDraw = [&](uint32_t yAt, uint32_t cellX, uint32_t screen) {
            r[4].ud[0] = sx(stack(call, yAt + 8));
            r[3].ud[0] = sx(stack(call, yAt + 4));
            r[2].ud[0] = sx(stack(call, cellX));
            rect(call, screen + 0x10, r[2].uw[0], r[3].uw[0], r[30].uw[0], r[4].uw[0]);
            r[3].ud[0] = sx(r[4].uw[0] - 1);
            r[2].ud[0] = sx(stack(call, yAt));
            rect(call, screen, r[16].uw[0], r[2].uw[0], r[30].uw[0], r[3].uw[0]);
            sprite(screen, screen + 0x10);
        };
        const auto digitNext = [&](uint32_t n, uint32_t count) {
            tenth(stack(call, n));
            r[2].ud[0] = call.ctx->lo;
            stack(call, n) = r[2].uw[0];
            r[2].ud[0] = sx(stack(call, count));
            r[2].ud[0] = sx(r[2].uw[0] - 1);
            stack(call, count) = r[2].uw[0];
        };
        // The play time's three numbers' two digits each: digit (lo or hi of / 10) as the cell's x.
        const auto timeDigit = [&](bool high, uint32_t screen) {
            tenth(stack(call, 0xf0));
            r[2].ud[0] = high ? call.ctx->hi : call.ctx->lo;
            r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[30].uw[0], r[2].uw[0]);
            r[2].ud[0] = sx(stack(call, 0x180));
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            stack(call, screen + 0x10) = r[2].uw[0];
            r[2].ud[0] = sx(stack(call, 0x130));
            stack(call, screen + 0x14) = r[2].uw[0];
            stack(call, screen + 0x18) = r[30].uw[0];
            r[2].ud[0] = sx(stack(call, 0x140));
            stack(call, screen + 0x1c) = r[2].uw[0];
            if (high)
            {
                r[2].ud[0] = sx(r[16].uw[0] + r[30].uw[0]);
                stack(call, screen) = r[2].uw[0];
            }
            else
                stack(call, screen) = r[16].uw[0];
            stack(call, screen + 4) = r[17].uw[0];
            stack(call, screen + 8) = r[30].uw[0];
            r[2].ud[0] = sx(stack(call, 0x140));
            stack(call, screen + 0xc) = r[2].uw[0];
            sprite(screen, screen + 0x10);
        };
        // v1 = 7 after v0 = register a / 7: lo * 0x88 (as shifts) in v0, the % 7 * 20 in v1.
        const auto iconCell = [&]() {
            r[2].ud[0] = 7;
            bozo::div(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[2].uw[0]);
            r[3].ud[0] = call.ctx->lo;
            r[2].ud[0] = sx(r[3].uw[0] << 4);
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 3);
            r[3].ud[0] = 7;
            bozo::div(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[3].uw[0]);
            r[4].ud[0] = call.ctx->hi;
            r[3].ud[0] = sx(r[4].uw[0] << 2);
            r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
            r[3].ud[0] = sx(r[3].uw[0] << 2);
        };
        switch (call.from)
        {
        case 0x222b2c: goto frameAlpha;
        case 0x222b8c: goto framed;
        case 0x222bc4: goto floorAlpha;
        case 0x222bf0: goto floorCounted;
        case 0x222bfc: goto floorDigit;
        case 0x222c60: goto floorClipped;
        case 0x222cb8: goto floorDrawn;
        case 0x222d18: goto namesAlpha;
        case 0x222d50: goto named;
        case 0x222d94: goto timeAlpha;
        case 0x222db0: goto timeRead;
        case 0x222e60: goto timeNumber;
        case 0x222efc: goto timeHigh;
        case 0x222f74: goto timeLow;
        case 0x222fc8: goto colonAlpha;
        case 0x22301c: goto colon1;
        case 0x22305c: goto colon2;
        case 0x223080: goto hoursAlpha;
        case 0x2230a4: goto hoursCounted;
        case 0x2230b0: goto hoursDigit;
        case 0x223114: goto hoursClipped;
        case 0x22316c: goto hoursDrawn;
        case 0x2231bc: goto copyIcons;
        case 0x2232cc: goto iconAlpha;
        case 0x22332c: goto iconDrawn;
        case 0x223354: goto boxesAlpha;
        case 0x223370: goto box;
        case 0x2233cc: goto boxDrawn;
        case 0x223400: goto boxRowAlpha;
        default: break;
        }
        call.open(0x360, saves);
        r[21] = r[4];
        stack(call, 0x16c) = r[5].uw[0];
        r[23] = r[6];
        r[20] = r[7];
        r[19] = r[9];
        if (r[21].ud[0] == 0)
            goto out;
        r[2].ud[0] = sx(call.sp() + 0x338);
        f[0] = gpWord(call, -0x7690);
        word(call, r[2].uw[0]) = f[0];
        r[22].ud[0] = sx(call.sp() + 0x33b);
        byte(call, r[22].uw[0]) = static_cast<uint8_t>(r[19].uw[0]);
        r[2].ud[0] = sx(call.sp() + 0x33c);
        f[0] = gpWord(call, -0x768c);
        word(call, r[2].uw[0]) = f[0];
        r[18].ud[0] = sx(call.sp() + 0x33f);
        byte(call, r[18].uw[0]) = static_cast<uint8_t>(r[19].uw[0]);
        alphaInfo(20, 0x88);
        if (call.callGuest(8, kAlphaInfo, 0x222b2c))
            return;
    frameAlpha:
        alphaBytes(call, 2, 0x340, 0x344, 22, 18);
        r[3].ud[0] = 0x180;
        r[2] = r[5];
        rect(call, 0x230, 0, 0, 0x180, r[2].uw[0]);
        rect(call, 0x220, r[23].uw[0], r[20].uw[0], 0x180, 0x87);
        r[2].ud[0] = 0x87;
        sprite(0x220, 0x230);
        if (call.callGuest(8, kSpriteGradient, 0x222b8c))
            return;
    framed:
        r[16].ud[0] = sx(r[23].uw[0] + 0x54);
        r[17].ud[0] = sx(r[20].uw[0] + 8);
        copyQuad(call, 0x294050, 0x170);
        alphaInfo(20, 0x10);
        if (call.callGuest(8, kAlphaInfo, 0x222bc4))
            return;
    floorAlpha:
        alphaBytes(call, 2, 0x340, 0x344, 22, 18);
        if (r[21].ud[0] != 0)
        {
            r[2].ud[0] = sx(word(call, r[21].uw[0] + 4));
            stack(call, 0xc0) = r[2].uw[0];
            r[4].ud[0] = sx(stack(call, 0xc0));
            if (call.callGuest(8, kDigits, 0x222bf0))
                return;
        floorCounted:
            stack(call, 0xb0) = r[2].uw[0];
            for (;;)
            {
                r[2].ud[0] = sx(stack(call, 0xb0));
                r[2].ud[0] = 0 < sd(r[2].ud[0]) ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x222bfc))
                    return;
            floorDigit:
                digitClip(0xc0, 0x348, 0x120);
                if (call.callGuest(8, kTextureClip, 0x222c60))
                    return;
            floorClipped:
                digitDraw(0x348, 0x120, 0x240);
                if (call.callGuest(8, kSpriteGradient, 0x222cb8))
                    return;
            floorDrawn:
                digitNext(0xc0, 0xb0);
            }
        }
        r[16].ud[0] = sx(r[23].uw[0] + 0x1a);
        r[17].ud[0] = sx(r[20].uw[0] + 0x1c);
        alphaInfo(20, 0x16);
        if (call.callGuest(8, kAlphaInfo, 0x222d18))
            return;
    namesAlpha:
        alphaBytes(call, 2, 0x340, 0x344, 22, 18);
        r[4].ud[0] = sx(r[16].uw[0] + 8);
        r[6].ud[0] = sx(r[21].uw[0] + 8);
        if (r[6].ud[0] != 0)
        {
            r[5] = r[17];
            r[7].ud[0] = sx(stack(call, 0x16c));
            r[8].ud[0] = sx(stack(call, 0x338));
            r[9].ud[0] = sx(stack(call, 0x33c));
            if (call.callGuest(8, kCharaName, 0x222d50))
                return;
        }
    named:
        copyQuad(call, 0x294060, 0x180);
        r[2].ud[0] = sx(r[23].uw[0] + 0x92);
        stack(call, 0xd0) = r[2].uw[0];
        r[2].ud[0] = sx(stack(call, 0xd0));
        r[16].ud[0] = sx(r[2].uw[0] + 0xa);
        r[17].ud[0] = sx(r[20].uw[0] + 0x36);
        alphaInfo(17, 0x12);
        if (call.callGuest(8, kAlphaInfo, 0x222d94))
            return;
    timeAlpha:
        alphaBytes(call, 2, 0x340, 0x344, 22, 18);
        f[12] = word(call, r[21].uw[0] + 0x28);
        if (call.callGuest(8, kFptosi, 0x222db0))
            return;
    timeRead:
        // Seconds (the frames / 60, at most 0x14996C4 frames: 99:59:59 + ...), then hours, minutes, seconds.
        r[4].ud[0] = 0x1490000;
        r[3].ud[0] = r[4].ud[0] | 0x9700;
        r[3].ud[0] = sd(r[2].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[3].ud[0] == 0)
            r[2].ud[0] = r[4].ud[0] | 0x96c4;
        r[3].ud[0] = 0x3c;
        bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
        r[2].ud[0] = call.ctx->lo;
        r[3].ud[0] = 0xe10;
        bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
        r[5].ud[0] = call.ctx->lo;
        stack(call, 0x328) = r[5].uw[0];
        r[3].ud[0] = 0x3c;
        bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
        r[4].ud[0] = call.ctx->lo;
        r[3].ud[0] = sx(r[5].uw[0] << 4);
        r[3].ud[0] = sx(r[3].uw[0] - r[5].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 2);
        r[3].ud[0] = sx(r[4].uw[0] - r[3].uw[0]);
        r[4].ud[0] = 0x3c;
        bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[4].uw[0]);
        r[3].ud[0] = call.ctx->hi;
        stack(call, 0x32c) = r[3].uw[0];
        bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[4].uw[0]);
        r[2].ud[0] = call.ctx->hi;
        stack(call, 0x330) = r[2].uw[0];
        r[2].ud[0] = 2;
        stack(call, 0xe0) = 2;
        for (;;)
        {
            r[2].ud[0] = sx(stack(call, 0xe0));
            if (sd(r[2].ud[0]) < 0)
                break;
            if (call.checkpoint(32, 0x222e60))
                return;
        timeNumber:
            r[2].ud[0] = sx(stack(call, 0xe0));
            r[2].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + call.sp());
            r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x328));
            stack(call, 0xf0) = r[2].uw[0];
            r[2].ud[0] = sx(stack(call, 0x18c));
            stack(call, 0x140) = r[2].uw[0];
            r[30].ud[0] = sx(stack(call, 0x188));
            r[2].ud[0] = sx(stack(call, 0x184));
            stack(call, 0x130) = r[2].uw[0];
            timeDigit(false, 0x260);
            if (call.callGuest(8, kSpriteGradient, 0x222efc))
                return;
        timeHigh:
            timeDigit(true, 0x280);
            if (call.callGuest(8, kSpriteGradient, 0x222f74))
                return;
        timeLow:
            r[16].ud[0] = sx(r[16].uw[0] - 0x1e);
            r[2].ud[0] = sx(stack(call, 0xe0));
            r[2].ud[0] = sx(r[2].uw[0] - 1);
            stack(call, 0xe0) = r[2].uw[0];
        }
        rect(call, 0x190, 0x100, 0xb8, 0xc, 0x12);
        r[5].ud[0] = 0x12;
        r[2].ud[0] = 0xc;
        r[4] = r[17];
        r[6].ud[0] = sx(call.sp() + 0x340);
        r[7].ud[0] = sx(call.sp() + 0x344);
        r[8] = r[19];
        if (call.callGuest(8, kAlphaInfo, 0x222fc8))
            return;
    colonAlpha:
        alphaBytes(call, 2, 0x340, 0x344, 22, 18);
        r[2].ud[0] = sx(stack(call, 0xd0));
        r[16].ud[0] = sx(r[2].uw[0] + 2);
        r[2] = r[5];
        rect(call, 0x2a0, r[16].uw[0], r[17].uw[0], 0xc, r[2].uw[0]);
        sprite(0x2a0, 0x190);
        if (call.callGuest(8, kSpriteGradient, 0x22301c))
            return;
    colon1:
        rect(call, 0x2b0, r[16].uw[0] - 0x1e, r[17].uw[0], 0xc, 0x12);
        r[2].ud[0] = 0x12;
        sprite(0x2b0, 0x190);
        if (call.callGuest(8, kSpriteGradient, 0x22305c))
            return;
    colon2:
        r[16].ud[0] = sx(r[23].uw[0] + 0x88);
        r[17].ud[0] = sx(r[20].uw[0] + 0x52);
        alphaInfo(17, 0x12);
        if (call.callGuest(8, kAlphaInfo, 0x223080))
            return;
    hoursAlpha:
        alphaBytes(call, 2, 0x340, 0x344, 22, 18);
        r[2].ud[0] = sx(word(call, r[21].uw[0] + 0x34));
        stack(call, 0x110) = r[2].uw[0];
        r[4].ud[0] = sx(stack(call, 0x110));
        if (call.callGuest(8, kDigits, 0x2230a4))
            return;
    hoursCounted:
        stack(call, 0x100) = r[2].uw[0];
        for (;;)
        {
            r[2].ud[0] = sx(stack(call, 0x100));
            r[2].ud[0] = 0 < sd(r[2].ud[0]) ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x2230b0))
                return;
        hoursDigit:
            digitClip(0x110, 0x354, 0x150);
            if (call.callGuest(8, kTextureClip, 0x223114))
                return;
        hoursClipped:
            digitDraw(0x354, 0x150, 0x2c0);
            if (call.callGuest(8, kSpriteGradient, 0x22316c))
                return;
        hoursDrawn:
            digitNext(0x110, 0x100);
        }
        // The dungeon's map icon: its cell from the 0x294070 table (one of 15 halves by the saved dungeon).
        r[6].ud[0] = sx(word(call, r[21].uw[0] + 0x30));
        if (copyQuads(call, 5, 4, 0x294070, 0x1a0, 7, 0x2231bc, false))
            return;
        goto iconsCopied;
    copyIcons:
        if (copyQuads(call, 5, 4, 0, 0, 0, 0x2231bc, true))
            return;
    iconsCopied:
        r[3].ud[0] = *Ptr<uint64_t>{call.ram, r[5].uw[0]};
        f[2] = word(call, r[5].uw[0] + 8);
        *Ptr<uint64_t>{call.ram, r[4].uw[0]} = r[3].ud[0];
        word(call, r[4].uw[0] + 8) = f[2];
        r[2].ud[0] = sx(r[6].uw[0] << 1);
        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
        r[3].ud[0] = sx(r[2].uw[0] + 0x1a0);
        r[4].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(*Ptr<int16_t>{call.ram, r[3].uw[0]})));
        r[1].ud[0] = sd(r[4].ud[0]) < 14 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            iconCell();
            r[9].ud[0] = sx(r[3].uw[0] + 0xb8);
        }
        else
        {
            r[2].ud[0] = sx(r[4].uw[0] - 14);
            *Ptr<uint16_t>{call.ram, r[3].uw[0]} = static_cast<uint16_t>(r[2].uw[0]);
            r[4].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(*Ptr<int16_t>{call.ram, r[3].uw[0]})));
            iconCell();
            r[9].ud[0] = sx(r[3].uw[0] + 0x144);
        }
        r[16].ud[0] = sx(r[23].uw[0] + 0x23);
        r[17].ud[0] = sx(r[20].uw[0] + 0x63);
        r[4] = r[17];
        r[5].ud[0] = 0x14;
        r[6].ud[0] = sx(call.sp() + 0x340);
        r[7].ud[0] = sx(call.sp() + 0x344);
        r[8] = r[19];
        if (call.callGuest(8, kAlphaInfo, 0x2232cc))
            return;
    iconAlpha:
        // The icon's cell (v0, t1) carried over the call, as the original does.
        alphaBytes(call, 3, 0x340, 0x344, 22, 18);
        stack(call, 0x2f0) = r[2].uw[0];
        stack(call, 0x2f4) = r[9].uw[0];
        r[3].ud[0] = 0x88;
        stack(call, 0x2f8) = 0x88;
        r[2] = r[5];
        stack(call, 0x2fc) = r[2].uw[0];
        rect(call, 0x2e0, r[16].uw[0], r[17].uw[0], 0x88, 0x15);
        r[2].ud[0] = 0x15;
        sprite(0x2e0, 0x2f0);
        if (call.callGuest(8, kSpriteGradient, 0x22332c))
            return;
    iconDrawn:
        r[23].ud[0] = sx(r[23].uw[0] + 0xcf);
        r[16] = r[23];
        r[17].ud[0] = sx(r[20].uw[0] + 0x1a);
        alphaInfo(17, 0x30);
        if (call.callGuest(8, kAlphaInfo, 0x223354))
            return;
    boxesAlpha:
        alphaBytes(call, 3, 0x340, 0x344, 22, 18);
        // The item boxes: info's count (a byte), three a row.
        r[20] = r[0];
        for (;;)
        {
            r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(
                byte(call, r[21].uw[0] + 0x2c)))));
            r[3].ud[0] = sd(r[20].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x223370))
                return;
        box:
            r[2].ud[0] = sx(r[20].uw[0] << 1);
            r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            rect(call, 0x310, r[2].uw[0], 0x88, 0x30, 0x30);
            rect(call, 0x300, r[16].uw[0], r[17].uw[0], 0x30, 0x31);
            r[2].ud[0] = 0x31;
            sprite(0x300, 0x310);
            if (call.callGuest(8, kSpriteGradient, 0x2233cc))
                return;
        boxDrawn:
            r[16].ud[0] = sx(r[16].uw[0] + 0x38);
            r[3].ud[0] = 2;
            if (r[20].ud[0] == 2)
            {
                r[16] = r[23];
                r[17].ud[0] = sx(r[17].uw[0] + 0x34);
                alphaInfo(17, 0x30);
                if (call.callGuest(8, kAlphaInfo, 0x223400))
                    return;
            boxRowAlpha:
                alphaBytes(call, 3, 0x340, 0x344, 22, 18);
            }
            r[20].ud[0] = sx(r[20].uw[0] + 1);
        }
    out:
        call.close(0x360, saves);
    }
    DC_RESUMES(0x222aa0, 0x222b2c, 0x222b8c, 0x222bc4, 0x222bf0, 0x222bfc, 0x222c60, 0x222cb8, 0x222d18, 0x222d50,
        0x222d94, 0x222db0, 0x222e60, 0x222efc, 0x222f74, 0x222fc8, 0x22301c, 0x22305c, 0x223080, 0x2230a4, 0x2230b0,
        0x223114, 0x22316c, 0x2231bc, 0x2232cc, 0x22332c, 0x223354, 0x223370, 0x2233cc, 0x223400);

    // void DrawMenuSave(char *): with the menu on, its fade, its window (fading by step), the twelve slots scrolled
    // into place (a board each, or an empty one; not while the card is being formatted or checked), the message
    // window placed by the step (and the card's function), the cursor breathing over the chosen slot, and the
    // step's buttons or the main menu's icon.
    DC_ROUTINE(0x2203d0, "DrawMenuSave__FPc", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30},
                                                                    {17, 0x20}, {16, 0x10}};
        const auto cond = [&](bool c) { call.leaveCondition(c); return c; };
        // The message window's place (two floats at sp + 0xF8) and its kind (5).
        const auto place = [&](uint32_t x, uint32_t y) {
            stack(call, 0xf8) = x;
            stack(call, 0xfc) = y;
            r[2].ud[0] = 5;
            wA(call, 0x23a4) = 5;
        };
        // DrawMenu2DSprite(texture, &sp[screen], &sp[tex], alpha).
        const auto sprite = [&](uint32_t screen, uint32_t tex) {
            r[4].ud[0] = sx(w.saveTexture);
            r[5].ud[0] = sx(call.sp() + screen);
            r[6].ud[0] = sx(call.sp() + tex);
            r[7] = r[16];
        };
        switch (call.from)
        {
        case 0x220410: goto modeSet;
        case 0x220458: goto filled;
        case 0x2204d8: goto framed;
        case 0x220520: goto scrolled;
        case 0x220628: goto funcNo;
        case 0x220654: goto slot;
        case 0x220694: goto newX;
        case 0x2206a4: goto newY;
        case 0x2206b8: goto slotDrawn;
        case 0x2206d0: goto boardX;
        case 0x2206e0: goto boardY;
        case 0x220704: goto slotDrawn;
        case 0x22073c: goto slots;
        case 0x220764: goto placeFunc;
        case 0x220960: goto windowed;
        case 0x2209ac: goto mesX;
        case 0x2209bc: goto mesY;
        case 0x2209d4: goto mesDrawn;
        case 0x220a44: goto func1;
        case 0x220a60: goto func2;
        case 0x220ad0: goto cosDone;
        case 0x220b08: goto sinDone;
        case 0x220b58: goto shadowX;
        case 0x220b74: goto shadowY;
        case 0x220ba4: goto shadowDrawn;
        case 0x220bb0: goto cursorX;
        case 0x220bc0: goto cursorY;
        case 0x220be4: goto cursorDrawn;
        case 0x220cec: goto button1;
        case 0x220d3c: goto out;
        case 0x220d64: goto out;
        default: break;
        }
        call.open(0x100, saves);
        stack(call, 4) = f[21];
        stack(call, 0) = f[20];
        r[3].ud[0] = sx(nB(call, world().saveMenu.on));
        if (r[3].ud[0] == 0)
            goto out;
        r[4] = r[0];
        if (call.callGuest(8, kMenuDrawMode, 0x220410))
            return;
    modeSet:
        r[3].ud[0] = sx(nB(call, world().saveMenu.mode));
        r[2].ud[0] = 2;
        if (r[3].ud[0] == 2)
        {
            r[4] = r[0], r[5] = r[0], r[6] = r[0];
            r[7].ud[0] = 0x80;
            if (call.callGuest(8, kAllFillBox, 0x220458))
                return;
        }
        else
            r[2].ud[0] = 1;
    filled:
        // The window's alpha (s0): 0x80, fading out at step 1 (4 a frame) or in at step 0 (6 a frame).
        r[16].ud[0] = 0x80;
        r[3].ud[0] = sx(nB(call, world().saveMenu.step));
        r[2].ud[0] = 1;
        if (r[3].ud[0] == 1)
        {
            r[2].ud[0] = sx(nB(call, world().saveMenu.timer));
            r[2].ud[0] = sx(r[2].uw[0] << 2);
            r[16].ud[0] = sx(r[16].uw[0] - r[2].uw[0]);
            if (sd(r[16].ud[0]) < 0)
                r[16] = r[0];
        }
        else if (r[3].ud[0] == 0)
        {
            r[3].ud[0] = sx(nB(call, world().saveMenu.timer));
            r[2].ud[0] = sx(r[3].uw[0] << 1);
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[16].ud[0] = sx(r[2].uw[0] << 1);
            r[1].ud[0] = sd(r[16].ud[0]) < 129 ? 1 : 0;
            if (r[1].ud[0] == 0)
                r[16].ud[0] = 0x80;
        }
        r[4].ud[0] = sx(nB(call, world().saveMenu.textureId));
        if (call.callGuest(8, kMenuWindow, 0x2204d8))
            return;
    framed:
        // The slots' scroll: 150 - 150 * the chosen slot, eased by a quarter (an int).
        r[2].ud[0] = 0x43160000;
        f[1] = 0x43160000;
        f[0] = nB(call, world().saveMenu.slot);
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[0] = bozo::fmul(call.ctx, f[1], f[0]);
        f[20] = bozo::fsub(call.ctx, f[1], f[0]);
        f[0] = nB(call, world().saveMenu.scrolled);
        f[2] = bozo::ps2f::fromInt(f[0]);
        f[1] = bozo::fsub(call.ctx, f[20], f[2]);
        r[2].ud[0] = 0x40800000;
        f[0] = 0x40800000;
        f[0] = bozo::fdiv(call.ctx, f[1], f[0]);
        f[12] = bozo::fadd(call.ctx, f[2], f[0]);
        if (call.callGuest(8, kFptosi, 0x220520))
            return;
    scrolled:
        nB(call, world().saveMenu.scrolled) = r[2].uw[0];
        f[0] = nB(call, world().saveMenu.scrolled);
        f[20] = bozo::ps2f::fromInt(f[0]);
        // The boards' alpha argument (s1): 0x40 at the steps that dim them; whether the slots show (a0).
        r[17].ud[0] = 0x80;
        r[5].ud[0] = sx(nB(call, world().saveMenu.step));
        for (const uint32_t step : {0x13u, 0x11u, 0xeu, 0xdu, 0xcu, 9u})
        {
            r[2].ud[0] = step;
            if (r[5].ud[0] == step)
            {
                r[17].ud[0] = 0x40;
                break;
            }
        }
        r[4] = r[0];
        for (const uint32_t step : {0xdu, 0xcu, 9u, 8u, 7u})
        {
            r[2].ud[0] = step;
            if (r[5].ud[0] == step)
            {
                r[4].ud[0] = 1;
                break;
            }
        }
        r[3].ud[0] = 1;
        if (r[5].ud[0] == 1)
        {
            r[2].ud[0] = sx(nB(call, world().saveMenu.mode));
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = sx(nB(call, world().saveMenu.newFile));
                if (r[2].ud[0] != 0)
                    r[4] = r[3];
            }
        }
        if (r[4].ud[0] != 0)
        {
            card(call);
            if (call.callGuest(8, kGetFuncNo, 0x220628))
                return;
        funcNo:
            r[2].ud[0] = sx(r[2].uw[0] - 4);
            r[1].ud[0] = r[2].ud[0] < 2 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[2].ud[0] = kB;
                r[2].ud[0] = sx(0x1da8754);
                if (r[2].ud[0] == 0)
                {
                    r[2].ud[0] = 0x2a0000;
                    r[4].ud[0] = sx(0x29eb70);
                    if (call.callGuest(8, kPrintf, 0x22073c))
                        return;
                    goto slots;
                }
                r[18] = r[0];
                for (;;)
                {
                    r[2].ud[0] = sd(r[18].ud[0]) < 12 ? 1 : 0;
                    if (r[2].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x220654))
                        return;
                slot:
                    r[2].ud[0] = sx(r[18].uw[0] << 3);
                    r[2].ud[0] = sx(r[2].uw[0] - r[18].uw[0]);
                    r[3].ud[0] = sx(r[2].uw[0] << 3);
                    r[2].ud[0] = sx(kCard);
                    r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[19].ud[0] = sx(r[2].uw[0] + 0x51c);
                    if (r[19].ud[0] != 0)
                    {
                        r[2].ud[0] = sx(word(call, r[19].uw[0]));
                        r[2].ud[0] = 0x430c0000;
                        f[12] = 0x430c0000;
                        if (word(call, r[19].uw[0]) == 0)
                        {
                            if (call.callGuest(8, kFptosi, 0x220694))
                                return;
                        newX:
                            r[19] = r[2];
                            f[12] = f[20];
                            if (call.callGuest(8, kFptosi, 0x2206a4))
                                return;
                        newY:
                            r[4] = r[19];
                            r[5] = r[2];
                            r[6] = r[16];
                            if (call.callGuest(8, kDrawNewFileTemplete, 0x2206b8))
                                return;
                        }
                        else
                        {
                            if (call.callGuest(8, kFptosi, 0x2206d0))
                                return;
                        boardX:
                            r[20] = r[2];
                            f[12] = f[20];
                            if (call.callGuest(8, kFptosi, 0x2206e0))
                                return;
                        boardY:
                            r[4] = r[19];
                            r[3].ud[0] = kB;
                            r[5].ud[0] = sx(kSlotTextures);
                            r[6] = r[20];
                            r[7] = r[2];
                            r[8] = r[17];
                            r[9] = r[16];
                            if (call.callGuest(8, kDrawSaveBoard, 0x220704))
                                return;
                        }
                    slotDrawn:
                        r[2].ud[0] = 0x43160000;
                        f[0] = 0x43160000;
                        f[20] = bozo::fadd(call.ctx, f[20], f[0]);
                    }
                    r[18].ud[0] = sx(r[18].uw[0] + 1);
                }
            }
        }
    slots:
        r[3].ud[0] = sx(call.sp() + 0xf8);
        r[2].ud[0] = *Ptr<uint64_t>{call.ram, call.gpRelative(-0x7698)};
        *Ptr<uint64_t>{call.ram, r[3].uw[0]} = r[2].ud[0];
        r[2].ud[0] = sx(0xffffffff);
        wA(call, 0x23a4) = r[2].uw[0];
        card(call);
        if (call.callGuest(8, kGetFuncNo, 0x220764))
            return;
    placeFunc:
        // The message window's place: by the card's function (7: formatting), else, while saving (1), by the step.
        r[3].ud[0] = 7;
        if (r[2].ud[0] == 7)
            place(0x43580000, 0x43340000);
        else if (r[3].ud[0] = 1, r[2].ud[0] == 1)
        {
            r[3].ud[0] = sx(nB(call, world().saveMenu.step));
            switch (r[3].uw[0])
            {
            case 0xe:
                place(0x43660000, 0x430c0000);
                [[fallthrough]];
            case 0x16: // and 0xE run on through 0xB's place, as the original's cases fall through
                place(0x43440000, 0x430c0000);
                [[fallthrough]];
            case 0xb:
            case 0x19:
            case 0x13:
                place(0x43440000, 0x430c0000);
                break;
            case 0xc:
            case 9:
                place(0x43760000, 0x431c0000);
                break;
            case 0x11:
            case 3:
            case 0x10:
            case 0xf:
                place(0x43380000, 0x43180000);
                break;
            case 2:
                place(0x43700000, 0x431a0000);
                break;
            default:
                r[2].ud[0] = 2; // the last step compared
                break;
            }
        }
        else
            place(0x43380000, 0x43180000);
        r[4].ud[0] = sx(wA(call, 0x3a9c));
        if (call.callGuest(8, kMenuWindow, 0x220960))
            return;
    windowed:
        wA(call, 0x3a24) = r[16].uw[0];
        r[2].ud[0] = sx(wA(call, 0x3a24));
        r[1].ud[0] = sd(r[2].ud[0]) < 129 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[2].ud[0] = 0x80;
            wA(call, 0x3a24) = 0x80;
        }
        r[2].ud[0] = sx(wA(call, 0x3a24));
        if (sd(r[2].ud[0]) < 0)
            wA(call, 0x3a24) = 0;
        f[12] = stack(call, 0xf8);
        if (call.callGuest(8, kFptosi, 0x2209ac))
            return;
    mesX:
        r[17] = r[2];
        f[12] = stack(call, 0xfc);
        if (call.callGuest(8, kFptosi, 0x2209bc))
            return;
    mesY:
        r[3].ud[0] = kA;
        r[4].ud[0] = sx(kMes);
        r[5] = r[17];
        r[6] = r[2];
        if (call.callGuest(8, kDrawMenuClsMes, 0x2209d4))
            return;
    mesDrawn:
        // The cursor's place (s1, s2): none (-1), or the slot's 0x78, 0xBC at step 7 unless the card is busy (4, 5);
        // the chosen slot + 2 as the message's cursor at steps 2 and 3.
        r[17].ud[0] = sx(0xffffffff);
        r[18] = r[17];
        wA(call, 0x3a90) = r[17].uw[0];
        r[4].ud[0] = sx(nB(call, world().saveMenu.step));
        r[3].ud[0] = 7;
        if (r[4].ud[0] == 7)
        {
            card(call);
            if (call.callGuest(8, kGetFuncNo, 0x220a44))
                return;
        func1:
            r[3].ud[0] = 4;
            if (r[2].ud[0] == 4)
                goto placed;
            card(call);
            if (call.callGuest(8, kGetFuncNo, 0x220a60))
                return;
        func2:
            r[3].ud[0] = 5;
            if (r[2].ud[0] == 5)
                goto placed;
            r[17].ud[0] = 0x78;
            r[18].ud[0] = 0xbc;
        }
        else
        {
            r[3].ud[0] = 3;
            if (r[4].ud[0] == 3 || (r[3].ud[0] = 2, r[4].ud[0] == 2))
            {
                r[3].ud[0] = sx(nB(call, world().saveMenu.slot));
                r[3].ud[0] = sx(r[3].uw[0] + 2);
                wA(call, 0x3a90) = r[3].uw[0];
            }
        }
    placed:
        r[1].ud[0] = 0 < sd(r[17].ud[0]) ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[1].ud[0] = 0 < sd(r[18].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(w.saveBlinkStarted))));
                if (r[2].ud[0] == 0)
                {
                    w.saveBlink = 0;
                    r[2].ud[0] = 1;
                    w.saveBlinkStarted = 1;
                }
                copyQuad(call, 0x293fd0, 0x70);
                f[0] = static_cast<uint32_t>(w.saveBlink);
                f[1] = bozo::ps2f::fromInt(f[0]);
                f[0] = gpWord(call, -0x7e4c);
                f[12] = bozo::fmul(call.ctx, f[0], f[1]);
                if (call.callGuest(8, kCosf, 0x220ad0))
                    return;
            cosDone:
                r[2].ud[0] = 0x40e00000;
                f[1] = 0x40e00000;
                f[1] = bozo::fmul(call.ctx, f[1], f[0]);
                f[0] = r[17].uw[0];
                f[0] = bozo::ps2f::fromInt(f[0]);
                f[20] = bozo::fadd(call.ctx, f[0], f[1]);
                f[0] = static_cast<uint32_t>(w.saveBlink);
                f[1] = bozo::ps2f::fromInt(f[0]);
                f[0] = gpWord(call, -0x7e48);
                f[12] = bozo::fmul(call.ctx, f[0], f[1]);
                if (call.callGuest(8, kSinf, 0x220b08))
                    return;
            sinDone:
                r[2].ud[0] = 0x40a00000;
                f[2] = 0x40a00000;
                f[1] = bozo::fmul(call.ctx, f[2], f[0]);
                f[0] = r[18].uw[0];
                f[0] = bozo::ps2f::fromInt(f[0]);
                f[21] = bozo::fadd(call.ctx, f[0], f[1]);
                rect(call, 0x80, 0x160, 0xd6, 0x20, 0x20);
                r[2].ud[0] = 0x20;
                r[18].ud[0] = sx(stack(call, 0x7c));
                r[17].ud[0] = sx(stack(call, 0x78));
                f[12] = bozo::fadd(call.ctx, f[2], f[20]);
                if (call.callGuest(8, kFptosi, 0x220b58))
                    return;
            shadowX:
                stack(call, 0x90) = r[2].uw[0];
                r[2].ud[0] = 0x40400000;
                f[0] = 0x40400000;
                f[12] = bozo::fadd(call.ctx, f[0], f[21]);
                if (call.callGuest(8, kFptosi, 0x220b74))
                    return;
            shadowY:
                stack(call, 0x94) = r[2].uw[0];
                stack(call, 0x98) = r[17].uw[0];
                stack(call, 0x9c) = r[18].uw[0];
                r[4].ud[0] = sx(w.saveTexture);
                r[5].ud[0] = sx(call.sp() + 0x90);
                r[6].ud[0] = sx(call.sp() + 0x80);
                r[7] = r[0], r[8] = r[0], r[9] = r[0];
                r[10] = r[16];
                if (call.callGuest(8, kSpriteRGB, 0x220ba4))
                    return;
            shadowDrawn:
                f[12] = f[20];
                if (call.callGuest(8, kFptosi, 0x220bb0))
                    return;
            cursorX:
                stack(call, 0xa0) = r[2].uw[0];
                f[12] = f[21];
                if (call.callGuest(8, kFptosi, 0x220bc0))
                    return;
            cursorY:
                stack(call, 0xa4) = r[2].uw[0];
                stack(call, 0xa8) = r[17].uw[0];
                stack(call, 0xac) = r[18].uw[0];
                sprite(0xa0, 0x80);
                if (call.callGuest(8, kSprite, 0x220be4))
                    return;
            cursorDrawn:
                r[3].ud[0] = sx(static_cast<uint32_t>(w.saveBlink));
                r[3].ud[0] = sx(r[3].uw[0] + 1);
                w.saveBlink = static_cast<int32_t>(r[3].uw[0]);
                f[0] = static_cast<uint32_t>(w.saveBlink);
                f[1] = bozo::ps2f::fromInt(f[0]);
                r[3].ud[0] = 0x10000;
                r[3].ud[0] = r[3].ud[0] | 0x9b53;
                f[0] = r[3].uw[0];
                f[0] = bozo::ps2f::fromInt(f[0]);
                if (!cond(bozo::ps2f::lt(f[1], f[0])))
                    w.saveBlink = 0;
            }
        }
        r[4].ud[0] = sx(nB(call, world().saveMenu.step));
        if (r[4].ud[0] == 0 || (r[3].ud[0] = 3, r[4].ud[0] == 3) || (r[3].ud[0] = 1, r[4].ud[0] == 1))
        {
            r[3].ud[0] = sx(nB(call, world().saveMenu.timer));
            r[3].ud[0] = sx(r[3].uw[0] + 1);
            nB(call, world().saveMenu.timer) = r[3].uw[0];
        }
        else
            nB(call, world().saveMenu.timer) = 0;
        r[4].ud[0] = sx(nB(call, world().saveMenu.mode));
        r[3].ud[0] = 2;
        if (r[4].ud[0] == 2)
        {
            r[4].ud[0] = 0x46;
            r[5].ud[0] = 0x32;
            r[6].ud[0] = 5;
            r[7].ud[0] = 1;
            r[8].ud[0] = 0x80;
            r[9] = r[16];
            if (call.callGuest(8, kDrawMainMenuIcon, 0x220d64))
                return;
            goto out;
        }
        if (r[4].ud[0] != 0)
            goto out;
        r[3].ud[0] = 0x3a;
        rect(call, 0xc0, 0x110, 0xd8, 0x3a, 0x28);
        rect(call, 0xb0, 0x46, 0x32, 0x3a, 0x27);
        r[2].ud[0] = 0x27;
        sprite(0xb0, 0xc0);
        if (call.callGuest(8, kSprite, 0x220cec))
            return;
    button1:
        r[4].ud[0] = 0x4a;
        r[3].ud[0] = 0x1e;
        rect(call, 0xe0, 0x110, 0x100, 0x4a, 0x1e);
        rect(call, 0xd0, 0x86, 0x37, 0x4a, 0x1e);
        r[2].ud[0] = 0x37;
        sprite(0xd0, 0xe0);
        if (call.callGuest(8, kSprite, 0x220d3c))
            return;
    out:
        f[21] = stack(call, 4);
        f[20] = stack(call, 0);
        call.close(0x100, saves);
    }
    DC_RESUMES(0x2203d0, 0x220410, 0x220458, 0x2204d8, 0x220520, 0x220628, 0x220654, 0x220694, 0x2206a4, 0x2206b8,
        0x2206d0, 0x2206e0, 0x220704, 0x22073c, 0x220764, 0x220960, 0x2209ac, 0x2209bc, 0x2209d4, 0x220a44, 0x220a60,
        0x220ad0, 0x220b08, 0x220b58, 0x220b74, 0x220ba4, 0x220bb0, 0x220bc0, 0x220be4, 0x220cec, 0x220d3c, 0x220d64);

    // void InitMenuSave(int, int, void *): the save screen's set-up: its buffer aligned (MenuCalcBufAlignment), its
    // data read in the background (StartReadBG, LoadFileBGMenuData), the card access (CMemoryCardAccess::InitForMC),
    // the pad's repeat and menu mode; from the editor (EditSave) the config's (CSaveData::GetConfigData) read flag
    // (saveMenuConfigRead: the screen's mode 0x1DA8AD0 was 2), the mode 2, the card's function.
    DC_ROUTINE(0x21fb10, "InitMenuSave__FiiP1", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x21fb4c: goto L21fb4c;
        case 0x21fb90: goto L21fb90;
        case 0x21fba4: goto L21fba4;
        case 0x21fbb4: goto L21fbb4;
        case 0x21fc20: goto L21fc20;
        case 0x21fc34: goto L21fc34;
        case 0x21fc6c: goto L21fc6c;
        case 0x21fc88: goto L21fc88;
        case 0x21fc98: goto L21fc98;
        case 0x21fcac: goto L21fcac;
        case 0x21fce8: goto L21fce8;
        case 0x21fcfc: goto L21fcfc;
        case 0x21fd50: goto L21fd50;
        default: break;
        }
        call.open(0x40, saves);
        r[18] = r[4];
        r[17] = r[5];
        r[16] = r[6];
        if (r[6].ud[0] == 0)
        {
            r[16].ud[0] = sx(world().readBuffer);
        }
        r[4] = r[16];
        if (call.callGuest(8, 0x22bc00, 0x21fb4c)) // MenuCalcBufAlignment
            return;
    L21fb4c:
        r[16] = r[2];
        r[1].ud[0] = 0x1db0000;
        world().saveMenu.mode = r[18].uw[0];
        r[1].ud[0] = 0x1db0000;
        world().saveMenu.textureId = r[17].uw[0];
        r[1].ud[0] = 0x1db0000;
        world().saveMenu.result = static_cast<uint8_t>(0);
        r[1].ud[0] = 0x1db0000;
        world().saveMenu.timer = 0;
        r[1].ud[0] = 0x1db0000;
        world().saveMenu.on = 0;
        r[1].ud[0] = 0x1db0000;
        world().saveMenu.slot = 0;
        r[1].ud[0] = 0x1db0000;
        world().saveMenu.newFile = 0;
        if (call.callGuest(8, 0x13ecc0, 0x21fb90)) // StartReadBG
            return;
    L21fb90:
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x29eb28;
        r[5] = r[16];
        if (call.callGuest(8, 0x22bab0, 0x21fba4)) // LoadFileBGMenuData
            return;
    L21fba4:
        r[2].ud[0] = 0x1db0000;
        r[4].ud[0] = 0x1da8280;
        if (call.callGuest(8, 0x213750, 0x21fbb4)) // CMemoryCardAccess::InitForMC
            return;
    L21fbb4:
        if (r[2].ud[0] != 0)
        {
            r[2] = {};
        }
        else
        {
            r[1].ud[0] = 0x1db0000;
            r[5].ud[0] = sx(world().saveMenu.mode);
            r[4].ud[0] = 3;
            if (r[5].ud[0] != r[4].ud[0])
            {
                r[3].ud[0] = 2;
                if (r[5].ud[0] != r[3].ud[0])
                {
                    r[2].ud[0] = 1;
                    if (r[5].ud[0] != r[2].ud[0])
                    {
                        if (r[5].ud[0] != 0)
                        {
                            goto L21fd14;
                        }
                        r[2].ud[0] = 0x1cc0000;
                        r[4].ud[0] = 0x1cbc540;
                        r[5].ud[0] = 0xa000;
                        r[6].ud[0] = 0x1e;
                        r[7].ud[0] = 5;
                        if (call.callGuest(8, 0x12b560, 0x21fc20)) // CGamePad::SetAutoRepeat
                            return;
                    L21fc20:
                        r[2].ud[0] = 0x1cc0000;
                        r[4].ud[0] = 0x1cbc540;
                        r[5].ud[0] = 0x78;
                        if (call.callGuest(8, 0x12b920, 0x21fc34)) // CGamePad::MenuModeOn
                            return;
                    L21fc34:
                        r[2].ud[0] = 3;
                        r[1].ud[0] = 0x1db0000;
                        world().saveMenu.step = r[2].uw[0];
                        r[2].ud[0] = 1;
                        r[1].ud[0] = 0x1db0000;
                        world().saveMenu.word1C = r[2].uw[0];
                        goto L21fd14;
                    }
                    r[1].ud[0] = 0x1db0000;
                    world().saveMenu.step = r[4].uw[0];
                    r[1].ud[0] = 0x1db0000;
                    world().saveMenu.word1C = r[3].uw[0];
                    if (call.callGuest(8, 0x177bf0, 0x21fc6c)) // EditSave
                        return;
                L21fc6c:
                    goto L21fd14;
                }
            }
            r[2].ud[0] = r[5].ud[0] ^ 0x2;
            r[16].ud[0] = r[2].ud[0] < 0x1 ? 1 : 0;
            r[4].ud[0] = sx(world().saveDataPtr);
            if (call.callGuest(8, 0x157b30, 0x21fc88)) // CSaveData::GetConfigData
                return;
        L21fc88:
            word(call, r[2].uw[0] + 0x38) = r[16].uw[0];
            r[4].ud[0] = sx(world().saveDataPtr);
            if (call.callGuest(8, 0x157b30, 0x21fc98)) // CSaveData::GetConfigData
                return;
        L21fc98:
            r[3].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x29eb40;
            r[5].ud[0] = sx(word(call, r[2].uw[0] + 0x38));
            if (call.callGuest(8, 0x104698, 0x21fcac)) // printf
                return;
        L21fcac:
            r[1].ud[0] = 0x1db0000;
            r[2].ud[0] = sx(world().saveMenu.mode);
            r[2].ud[0] = r[2].ud[0] ^ 0x2;
            r[2].ud[0] = r[2].ud[0] < 0x1 ? 1 : 0;
            w.saveMenuConfigRead = r[2].uw[0];
            r[2].ud[0] = 2;
            r[1].ud[0] = 0x1db0000;
            world().saveMenu.mode = r[2].uw[0];
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = 0xa000;
            r[6].ud[0] = 0x1e;
            r[7].ud[0] = 5;
            if (call.callGuest(8, 0x12b560, 0x21fce8)) // CGamePad::SetAutoRepeat
                return;
        L21fce8:
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = 0x78;
            if (call.callGuest(8, 0x12b920, 0x21fcfc)) // CGamePad::MenuModeOn
                return;
        L21fcfc:
            r[2].ud[0] = 0x16;
            r[1].ud[0] = 0x1db0000;
            world().saveMenu.step = r[2].uw[0];
            r[2].ud[0] = 2;
            r[1].ud[0] = 0x1db0000;
            world().saveMenu.word1C = r[2].uw[0];
        L21fd14:
            r[2].ud[0] = sx(0xffffffff);
            r[1].ud[0] = 0x1db0000;
            world().saveMenu.savedStep = r[2].uw[0];
            r[5].ud[0] = 1;
            r[1].ud[0] = 0x1da0000;
            commonMenuMes2(call.ram).fitToText = r[5].uw[0];
            r[1].ud[0] = 0x1da0000;
            commonMenuMes2(call.ram).numberZero = r[5].uw[0];
            r[2].ud[0] = 5;
            r[1].ud[0] = 0x1da0000;
            commonMenuMes2(call.ram).anchorMode = r[2].uw[0];
            r[2].ud[0] = 0x1db0000;
            r[4].ud[0] = 0x1da8280;
            if (call.callGuest(8, 0x213b90, 0x21fd50)) // CMemoryCardAccess::SetFuncNo
                return;
        L21fd50:
            r[2].ud[0] = 1;
            r[1].ud[0] = 0x1da0000;
            commonMenuMes2(call.ram).cursorOnly = r[2].uw[0];
        }
        call.close(0x40, saves);
    }
    DC_RESUMES(0x21fb10, 0x21fb4c, 0x21fb90, 0x21fba4, 0x21fbb4, 0x21fc20, 0x21fc34, 0x21fc6c, 0x21fc88, 0x21fc98,
               0x21fcac, 0x21fce8, 0x21fcfc, 0x21fd50);

    // int SaveMenuKeyLoadConfig(): the card's function 4 (load the config), the screen's step 7; saveMenuConfigRead set
    // when the save's config (saveDataPtr's, + 0x38) says so, its + 0x44 kept at 0x1DA8ADC; 1.
    DC_ROUTINE(0x2214b0, "SaveMenuKeyLoadConfig__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x2214cc: goto L2214cc;
        case 0x2214e4: goto L2214e4;
        case 0x221504: goto L221504;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = 0x1db0000;
        r[4].ud[0] = 0x1da8280;
        r[5].ud[0] = 4;
        if (call.callGuest(8, 0x213b90, 0x2214cc)) // CMemoryCardAccess::SetFuncNo
            return;
    L2214cc:
        r[2].ud[0] = 7;
        r[1].ud[0] = 0x1db0000;
        world().saveMenu.step = r[2].uw[0];
        r[4].ud[0] = sx(world().saveDataPtr);
        if (call.callGuest(8, 0x157b30, 0x2214e4)) // CSaveData::GetConfigData
            return;
    L2214e4:
        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x38));
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = 1;
            w.saveMenuConfigRead = r[2].uw[0];
        }
        r[4].ud[0] = sx(world().saveDataPtr);
        if (call.callGuest(8, 0x157b30, 0x221504)) // CSaveData::GetConfigData
            return;
    L221504:
        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x44));
        r[1].ud[0] = 0x1db0000;
        world().saveMenu.slot = r[2].uw[0];
        r[2].ud[0] = 1;
        call.close(0x10, saves);
    }
    DC_RESUMES(0x2214b0, 0x2214cc, 0x2214e4, 0x221504);

    // OptionMenuFadeOutStart(): a leaf (no calls).
    DC_ROUTINE(0x21fae0, "OptionMenuFadeOutStart__Fv", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2] = {};
        r[1].ud[0] = 0x1db0000;
        r[4].ud[0] = sx(optionMenu(call.ram).mode);
        r[3].ud[0] = 2;
        if (r[4].ud[0] == r[3].ud[0])
        {
            r[2].ud[0] = 1;
        }
        return;
    }

    // SaveMenuKeyFileSelect(): it calls CGamePad::Down, ComMenuSePlay, CMemoryCardAccess::SetFuncNo.
    DC_ROUTINE(0x221530, "SaveMenuKeyFileSelect__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x221558: goto L221558;
        case 0x2215a8: goto L2215a8;
        case 0x2215ec: goto L2215ec;
        case 0x221600: goto L221600;
        case 0x221638: goto L221638;
        case 0x221658: goto L221658;
        case 0x2216a8: goto L2216a8;
        case 0x2216fc: goto L2216fc;
        case 0x221708: goto L221708;
        default: break;
        }
        call.open(0x20, saves);
        r[1].ud[0] = 0x1db0000;
        r[16].ud[0] = sx(world().saveMenu.slot);
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x4000;
        if (call.callGuest(8, 0x12b870, 0x221558)) // CGamePad::Down
            return;
    L221558:
        if (r[2].ud[0] != 0)
        {
            r[1].ud[0] = 0x1db0000;
            r[2].ud[0] = sx(world().saveMenu.slot);
            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
            r[1].ud[0] = 0x1db0000;
            world().saveMenu.slot = r[2].uw[0];
            r[1].ud[0] = 0x1db0000;
            r[3].ud[0] = sx(world().saveMenu.slot);
            r[2].ud[0] = sd(r[3].ud[0]) < 12 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = sx(r[3].uw[0] - 0x1);
                r[1].ud[0] = 0x1db0000;
                world().saveMenu.slot = r[2].uw[0];
            }
        }
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x1000;
        if (call.callGuest(8, 0x12b870, 0x2215a8)) // CGamePad::Down
            return;
    L2215a8:
        if (r[2].ud[0] != 0)
        {
            r[1].ud[0] = 0x1db0000;
            r[2].ud[0] = sx(world().saveMenu.slot);
            r[1].ud[0] = sd(r[0].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = sx(r[2].uw[0] - 0x1);
                r[1].ud[0] = 0x1db0000;
                world().saveMenu.slot = r[2].uw[0];
            }
        }
        r[1].ud[0] = 0x1db0000;
        r[2].ud[0] = sx(world().saveMenu.slot);
        if (r[16].ud[0] != r[2].ud[0])
        {
            r[4] = {};
            if (call.callGuest(8, 0x22cef0, 0x2215ec)) // ComMenuSePlay
                return;
        }
    L2215ec:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x20;
        if (call.callGuest(8, 0x12b870, 0x221600)) // CGamePad::Down
            return;
    L221600:
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = 3;
            r[1].ud[0] = 0x1db0000;
            world().saveMenu.step = r[2].uw[0];
            r[1].ud[0] = 0x1db0000;
            r[2].ud[0] = sx(mcAccess(call.ram).slot);
            r[1].ud[0] = 0x1db0000;
            world().saveMenu.slot = r[2].uw[0];
            r[1].ud[0] = 0x1db0000;
            world().saveMenu.timer = 0;
            r[4].ud[0] = 2;
            if (call.callGuest(8, 0x22cef0, 0x221638)) // ComMenuSePlay
                return;
        L221638:
            r[2].ud[0] = 1;
        }
        else
        {
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = 0x40;
            if (call.callGuest(8, 0x12b870, 0x221658)) // CGamePad::Down
                return;
        L221658:
            if (r[2].ud[0] != 0)
            {
                r[1].ud[0] = 0x1db0000;
                r[3].ud[0] = sx(world().saveMenu.word1C);
                r[2].ud[0] = 1;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    r[2].ud[0] = 2;
                    if (r[3].ud[0] != r[2].ud[0])
                    {
                        goto L2216fc;
                    }
                    r[2].ud[0] = 8;
                    r[1].ud[0] = 0x1db0000;
                    world().saveMenu.step = r[2].uw[0];
                    r[2].ud[0] = 0x1db0000;
                    r[4].ud[0] = 0x1da8280;
                    r[5] = {};
                    if (call.callGuest(8, 0x213b90, 0x2216a8)) // CMemoryCardAccess::SetFuncNo
                        return;
                L2216a8:
                }
                else
                {
                    r[1].ud[0] = 0x1db0000;
                    r[3].ud[0] = sx(world().saveMenu.slot);
                    r[2].ud[0] = sx(r[3].uw[0] << 3);
                    r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
                    r[3].ud[0] = sx(r[2].uw[0] << 3);
                    r[2].ud[0] = 0x1db0000;
                    r[2].ud[0] = 0x1da8280;
                    r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x51c));
                    if (r[2].ud[0] != 0)
                    {
                        r[2].ud[0] = 0xc;
                        r[1].ud[0] = 0x1db0000;
                        world().saveMenu.step = r[2].uw[0];
                        goto L2216fc;
                    }
                    r[4].ud[0] = 2;
                    if (call.callGuest(8, 0x22cef0, 0x2216fc)) // ComMenuSePlay
                        return;
                }
            L2216fc:
                r[4].ud[0] = 1;
                if (call.callGuest(8, 0x22cef0, 0x221708)) // ComMenuSePlay
                    return;
            L221708:
                r[2].ud[0] = 1;
                goto L221718;
            }
            r[2].ud[0] = 1;
        }
    L221718:
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x221530, 0x221558, 0x2215a8, 0x2215ec, 0x221600, 0x221638, 0x221658, 0x2216a8, 0x2216fc, 0x221708);

    // SaveMenuKeyFormat(): it calls McCheckMCPs2, CGamePad::Down, CMemoryCardAccess::SetFuncNo, ComMenuSePlay.
    DC_ROUTINE(0x222020, "SaveMenuKeyFormat__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x22205c: goto L22205c;
        case 0x2220c8: goto L2220c8;
        case 0x2220e4: goto L2220e4;
        case 0x2220fc: goto L2220fc;
        case 0x22211c: goto L22211c;
        case 0x22214c: goto L22214c;
        default: break;
        }
        call.open(0x20, saves);
        r[1].ud[0] = 0x1db0000;
        r[3].ud[0] = sx(mcAccess(call.ram).slot);
        r[2].ud[0] = sx(r[3].uw[0] << 3);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = 0x1db0000;
        r[2].ud[0] = 0x1da8280;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[16].ud[0] = sx(r[2].uw[0] + 0x4d4);
        r[4] = r[16];
        if (call.callGuest(8, 0x216d50, 0x22205c)) // McCheckMCPs2
            return;
    L22205c:
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = 0xe;
            r[1].ud[0] = 0x1db0000;
            world().saveMenu.step = r[2].uw[0];
            r[2].ud[0] = 1;
            r[1].ud[0] = 0x1db0000;
            world().saveMenu.message = r[2].uw[0];
        }
        else
        {
            r[2].ud[0] = sx(word(call, r[16].uw[0] + 0x20));
            if (sd(r[2].ud[0]) < 0)
            {
                r[2].ud[0] = 0xe;
                r[1].ud[0] = 0x1db0000;
                world().saveMenu.step = r[2].uw[0];
                r[2].ud[0] = 6;
                r[1].ud[0] = 0x1db0000;
                world().saveMenu.message = r[2].uw[0];
                r[2].ud[0] = 1;
                goto L22215c;
            }
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = 0x40;
            if (call.callGuest(8, 0x12b870, 0x2220c8)) // CGamePad::Down
                return;
        L2220c8:
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = 0x1db0000;
                r[4].ud[0] = 0x1da8280;
                r[5].ud[0] = 9;
                if (call.callGuest(8, 0x213b90, 0x2220e4)) // CMemoryCardAccess::SetFuncNo
                    return;
            L2220e4:
                r[2].ud[0] = 0xf;
                r[1].ud[0] = 0x1db0000;
                world().saveMenu.step = r[2].uw[0];
                r[4].ud[0] = 1;
                if (call.callGuest(8, 0x22cef0, 0x2220fc)) // ComMenuSePlay
                    return;
            L2220fc:
                r[2].ud[0] = 1;
                goto L22215c;
            }
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = 0x20;
            if (call.callGuest(8, 0x12b870, 0x22211c)) // CGamePad::Down
                return;
        L22211c:
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = 3;
                r[1].ud[0] = 0x1db0000;
                world().saveMenu.step = r[2].uw[0];
                r[1].ud[0] = 0x1db0000;
                r[2].ud[0] = sx(mcAccess(call.ram).slot);
                r[1].ud[0] = 0x1db0000;
                world().saveMenu.slot = r[2].uw[0];
                r[4].ud[0] = 2;
                if (call.callGuest(8, 0x22cef0, 0x22214c)) // ComMenuSePlay
                    return;
            L22214c:
                r[2].ud[0] = 1;
                goto L22215c;
            }
            r[2].ud[0] = 1;
        }
    L22215c:
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x222020, 0x22205c, 0x2220c8, 0x2220e4, 0x2220fc, 0x22211c, 0x22214c);

    // SaveMenuKeyUnFormat(): it calls CMemoryCardAccess::SetFuncNo.
    DC_ROUTINE(0x222170, "SaveMenuKeyUnFormat__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x2221b8: goto L2221b8;
        default: break;
        }
        call.open(0x10, saves);
        r[1].ud[0] = 0x1db0000;
        r[4].ud[0] = sx(mcAccess(call.ram).slot);
        r[2].ud[0] = sx(r[4].uw[0] << 3);
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = 0x1db0000;
        r[2].ud[0] = 0x1da8280;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x4dc));
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = 0x1db0000;
            r[4].ud[0] = 0x1da8280;
            r[5].ud[0] = 0xa;
            if (call.callGuest(8, 0x213b90, 0x2221b8)) // CMemoryCardAccess::SetFuncNo
                return;
        L2221b8:
        }
        else
        {
            r[2].ud[0] = 3;
            r[1].ud[0] = 0x1db0000;
            world().saveMenu.step = r[2].uw[0];
            r[1].ud[0] = 0x1db0000;
            world().saveMenu.slot = r[4].uw[0];
        }
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x222170, 0x2221b8);

    // SaveMenuKeyDifVersion(): it calls CGamePad::Down, CMemoryCardAccess::SetFuncNo.
    DC_ROUTINE(0x2221f0, "SaveMenuKeyDifVersion__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x22220c: goto L22220c;
        case 0x222228: goto L222228;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0xf0;
        if (call.callGuest(8, 0x12b870, 0x22220c)) // CGamePad::Down
            return;
    L22220c:
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = 0x1db0000;
            r[4].ud[0] = 0x1da8280;
            r[5].ud[0] = 7;
            if (call.callGuest(8, 0x213b90, 0x222228)) // CMemoryCardAccess::SetFuncNo
                return;
        L222228:
            r[1].ud[0] = 0x1db0000;
            r[2].ud[0] = sx(mcAccess(call.ram).savedSlot);
            r[1].ud[0] = 0x1db0000;
            mcAccess(call.ram).savedSlot = r[2].uw[0];
        }
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x2221f0, 0x22220c, 0x222228);

    // SaveMenuKeyDelete(): a leaf (no calls).
    DC_ROUTINE(0x222250, "SaveMenuKeyDelete__Fv", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = 1;
        return;
    }

    // SaveMenuKeyCopy(): a leaf (no calls).
    DC_ROUTINE(0x222260, "SaveMenuKeyCopy__Fv", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = 1;
        return;
    }

    // SaveMenuKeyAfterEnding(): it calls CGamePad::Down, ExitSaveSelect.
    DC_ROUTINE(0x222270, "SaveMenuKeyAfterEnding__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x22228c: goto L22228c;
        case 0x2222bc: goto L2222bc;
        case 0x2222d8: goto L2222d8;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x40;
        if (call.callGuest(8, 0x12b870, 0x22228c)) // CGamePad::Down
            return;
    L22228c:
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = 3;
            r[1].ud[0] = 0x1db0000;
            world().saveMenu.step = r[2].uw[0];
        }
        else
        {
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = 0x20;
            if (call.callGuest(8, 0x12b870, 0x2222bc)) // CGamePad::Down
                return;
        L2222bc:
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = 1;
                r[1].ud[0] = 0x1db0000;
                world().saveMenu.step = r[2].uw[0];
                if (call.callGuest(8, 0x21fd80, 0x2222d8)) // ExitSaveSelect
                    return;
            }
        }
    L2222d8:
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x222270, 0x22228c, 0x2222bc, 0x2222d8);

    // SaveMenuKeySaveDecideEnding(): it calls CGamePad::Down, ExitSaveSelect.
    DC_ROUTINE(0x2222f0, "SaveMenuKeySaveDecideEnding__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x22230c: goto L22230c;
        case 0x22233c: goto L22233c;
        case 0x222358: goto L222358;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x40;
        if (call.callGuest(8, 0x12b870, 0x22230c)) // CGamePad::Down
            return;
    L22230c:
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = 0x17;
            r[1].ud[0] = 0x1db0000;
            world().saveMenu.step = r[2].uw[0];
        }
        else
        {
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = 0x20;
            if (call.callGuest(8, 0x12b870, 0x22233c)) // CGamePad::Down
                return;
        L22233c:
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = 1;
                r[1].ud[0] = 0x1db0000;
                world().saveMenu.step = r[2].uw[0];
                if (call.callGuest(8, 0x21fd80, 0x222358)) // ExitSaveSelect
                    return;
            }
        }
    L222358:
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x2222f0, 0x22230c, 0x22233c, 0x222358);

    // SaveMenuKeySaveEnding(): it calls CMemoryCardAccess::SetFuncNo.
    DC_ROUTINE(0x222370, "SaveMenuKeySaveEnding__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x222398: goto L222398;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = 0x19;
        r[1].ud[0] = 0x1db0000;
        world().saveMenu.step = r[2].uw[0];
        r[2].ud[0] = 0x1db0000;
        r[4].ud[0] = 0x1da8280;
        r[5].ud[0] = 0xe;
        if (call.callGuest(8, 0x213b90, 0x222398)) // CMemoryCardAccess::SetFuncNo
            return;
    L222398:
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x222370, 0x222398);

    // SaveMenuKeyEndSaveEnding(): it calls CGamePad::Down, CMemoryCardAccess::SetFuncNo.
    DC_ROUTINE(0x2223b0, "SaveMenuKeyEndSaveEnding__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x2223cc: goto L2223cc;
        case 0x2223f4: goto L2223f4;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x40;
        if (call.callGuest(8, 0x12b870, 0x2223cc)) // CGamePad::Down
            return;
    L2223cc:
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = 3;
            r[1].ud[0] = 0x1db0000;
            world().saveMenu.step = r[2].uw[0];
            r[2].ud[0] = 0x1db0000;
            r[4].ud[0] = 0x1da8280;
            r[5].ud[0] = 1;
            if (call.callGuest(8, 0x213b90, 0x2223f4)) // CMemoryCardAccess::SetFuncNo
                return;
        }
    L2223f4:
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x2223b0, 0x2223cc, 0x2223f4);

    // GetSaveMenuMsgNo(): it calls CMemoryCardAccess::GetFuncNo, CMemoryCardAccess::GetMsgNo.
    DC_ROUTINE(0x222410, "GetSaveMenuMsgNo__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x222430: goto L222430;
        case 0x222628: goto L222628;
        case 0x2224e4: goto L2224e4;
        case 0x2224f0: goto L2224f0;
        case 0x2224d8: goto L2224d8;
        case 0x2224fc: goto L2224fc;
        case 0x222604: goto L222604;
        case 0x222508: goto L222508;
        case 0x222514: goto L222514;
        case 0x2225bc: goto L2225bc;
        case 0x2225b0: goto L2225b0;
        case 0x2225e0: goto L2225e0;
        case 0x2225c8: goto L2225c8;
        case 0x2225d4: goto L2225d4;
        case 0x2225f8: goto L2225f8;
        case 0x2225ec: goto L2225ec;
        case 0x222544: goto L222544;
        case 0x222550: goto L222550;
        case 0x22255c: goto L22255c;
        case 0x222568: goto L222568;
        case 0x222574: goto L222574;
        case 0x2225a4: goto L2225a4;
        case 0x222580: goto L222580;
        case 0x22258c: goto L22258c;
        case 0x222598: goto L222598;
        case 0x222624: goto L222624;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = {};
        r[2].ud[0] = 0x1db0000;
        r[4].ud[0] = 0x1da8280;
        if (call.callGuest(8, 0x213be0, 0x222430)) // CMemoryCardAccess::GetFuncNo
            return;
    L222430:
        r[3].ud[0] = 1;
        if (r[2].ud[0] != r[3].ud[0])
        {
            if (r[2].ud[0] != 0)
            {
                goto L222610;
            }
            r[1].ud[0] = 0x1db0000;
            r[3].ud[0] = sx(world().saveMenu.step);
            r[2].ud[0] = 0xf;
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = 0xd;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    r[2].ud[0] = 0xa;
                    if (r[3].ud[0] != r[2].ud[0])
                    {
                        r[2].ud[0] = 7;
                        if (r[3].ud[0] != r[2].ud[0])
                        {
                            r[2].ud[0] = 8;
                            if (r[3].ud[0] != r[2].ud[0])
                            {
                                r[2].ud[0] = 4;
                                if (r[3].ud[0] != r[2].ud[0])
                                {
                                    goto L2224a8;
                                }
                            }
                        }
                    }
                }
            }
            r[16].ud[0] = 0xff;
        }
    L2224a8:
        r[1].ud[0] = 0x1db0000;
        r[4].ud[0] = sx(world().saveMenu.step);
        r[1].ud[0] = r[4].ud[0] < 0x1a ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[3].ud[0] = 0x29ec00;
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
                case 0x222628: goto L222628;
                case 0x2224e4: goto L2224e4;
                case 0x2224f0: goto L2224f0;
                case 0x2224d8: goto L2224d8;
                case 0x2224fc: goto L2224fc;
                case 0x222604: goto L222604;
                case 0x222508: goto L222508;
                case 0x222514: goto L222514;
                case 0x2225bc: goto L2225bc;
                case 0x2225b0: goto L2225b0;
                case 0x2225e0: goto L2225e0;
                case 0x2225c8: goto L2225c8;
                case 0x2225d4: goto L2225d4;
                case 0x2225f8: goto L2225f8;
                case 0x2225ec: goto L2225ec;
                default: break;
                }
                call.tailCall(target); // none of the cases: dispatched (bozo_call_indirect)
                return;
            }
        L2224d8:
            r[16].ud[0] = 0xff;
            goto L222628;
        L2224e4:
            r[16].ud[0] = 0xfa;
            goto L222628;
        L2224f0:
            r[16].ud[0] = 0xfb;
            goto L222628;
        L2224fc:
            r[16].ud[0] = 0x108;
            goto L222628;
        L222508:
            r[16].ud[0] = 0x10e;
            goto L222628;
        L222514:
            r[1].ud[0] = 0x1db0000;
            r[4].ud[0] = sx(world().saveMenu.message);
            r[1].ud[0] = r[4].ud[0] < 0xd ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = 0x2a0000;
                r[3].ud[0] = 0x29ebc0;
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
                    case 0x222628: goto L222628;
                    case 0x222544: goto L222544;
                    case 0x222550: goto L222550;
                    case 0x22255c: goto L22255c;
                    case 0x222568: goto L222568;
                    case 0x222574: goto L222574;
                    case 0x2225a4: goto L2225a4;
                    case 0x222580: goto L222580;
                    case 0x22258c: goto L22258c;
                    case 0x222598: goto L222598;
                    default: break;
                    }
                    call.tailCall(target); // none of the cases: dispatched (bozo_call_indirect)
                    return;
                }
            L222544:
                r[16].ud[0] = 0xfd;
                goto L222628;
            L222550:
                r[16].ud[0] = 0x11b;
                goto L222628;
            L22255c:
                r[16].ud[0] = 0x101;
                goto L222628;
            L222568:
                r[16].ud[0] = 0x11a;
                goto L222628;
            L222574:
                r[16].ud[0] = 0x10a;
                goto L222628;
            L222580:
                r[16].ud[0] = 0x117;
                goto L222628;
            L22258c:
                r[16].ud[0] = 0x100;
                goto L222628;
            L222598:
                r[16].ud[0] = 0x111;
                goto L222628;
            L2225a4:
                r[16].ud[0] = 0x112;
                goto L222628;
            L2225b0:
                r[16].ud[0] = 0x10b;
                goto L222628;
            L2225bc:
                r[16].ud[0] = 0x118;
                goto L222628;
            L2225c8:
                r[16].ud[0] = 0x122;
                goto L222628;
            L2225d4:
                r[16].ud[0] = 0x124;
                goto L222628;
            L2225e0:
                r[16].ud[0] = 0x12b;
                goto L222628;
            L2225ec:
                r[16] = {};
                goto L222628;
            L2225f8:
                r[16].ud[0] = 0x12a;
                goto L222628;
            L222604:
                r[16].ud[0] = 0x106;
                goto L222628;
            L222610:
                r[2].ud[0] = 0x1db0000;
                r[4].ud[0] = 0x1da8280;
                r[5].ud[0] = 0xfa;
                if (call.callGuest(8, 0x216980, 0x222624)) // CMemoryCardAccess::GetMsgNo
                    return;
            L222624:
                r[16] = r[2];
            }
        }
    L222628:
        r[2] = r[16];
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x222410, 0x222430, 0x222628, 0x2224e4, 0x2224f0, 0x2224d8, 0x2224fc, 0x222604, 0x222508, 0x222514,
               0x2225bc, 0x2225b0, 0x2225e0, 0x2225c8, 0x2225d4, 0x2225f8, 0x2225ec, 0x222544, 0x222550, 0x22255c,
               0x222568, 0x222574, 0x2225a4, 0x222580, 0x22258c, 0x222598, 0x222624);

    // SaveMenuEffectFadeOut(): a leaf (no calls).
    DC_ROUTINE(0x222910, "SaveMenuEffectFadeOut__Fv", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[1].ud[0] = 0x1db0000;
        r[3].ud[0] = sx(world().saveMenu.step);
        r[2].ud[0] = 1;
        if (r[3].ud[0] == r[2].ud[0])
        {
        }
        else
        {
            r[2] = {};
        }
        return;
    }

    // GetSaveBoardAlphaInfo(int, int, int &, int &, int): a leaf (no calls).
    DC_ROUTINE(0x222940, "GetSaveBoardAlphaInfo__FiiRiRii", leaf, v0)
    {
        auto &r = call.ctx->r;
        if (sd(r[4].ud[0]) < 0)
        {
            word(call, r[6].uw[0]) = 0;
        }
        else
        {
            r[1].ud[0] = sd(r[4].ud[0]) < sd(r[0].ud[0]) ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[1].ud[0] = sd(r[4].ud[0]) < 129 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[8].uw[0]);
                    r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[3].uw[0]) >> 7));
                    word(call, r[6].uw[0]) = r[3].uw[0];
                    goto L2229e4;
                }
            }
            r[1].ud[0] = sd(r[4].ud[0]) < 129 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[1].ud[0] = sd(r[4].ud[0]) < 321 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[3].ud[0] = r[8].ud[0] << 39;
                    r[3].ud[0] = static_cast<uint64_t>(sd(r[3].ud[0]) >> 39);
                    word(call, r[6].uw[0]) = r[3].uw[0];
                    goto L2229e4;
                }
            }
            r[1].ud[0] = sd(r[4].ud[0]) < 321 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[1].ud[0] = sd(r[4].ud[0]) < 449 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[3].ud[0] = 0x1c0;
                    r[3].ud[0] = sx(r[3].uw[0] - r[4].uw[0]);
                    r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[8].uw[0]);
                    r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[3].uw[0]) >> 7));
                    word(call, r[6].uw[0]) = r[3].uw[0];
                    goto L2229e4;
                }
            }
            word(call, r[6].uw[0]) = 0;
        }
    L2229e4:
        r[4].ud[0] = sx(r[4].uw[0] + r[5].uw[0]);
        if (sd(r[4].ud[0]) < 0)
        {
            word(call, r[7].uw[0]) = 0;
        }
        else
        {
            r[1].ud[0] = sd(r[4].ud[0]) < sd(r[0].ud[0]) ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[1].ud[0] = sd(r[4].ud[0]) < 129 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[8].uw[0]);
                    r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[3].uw[0]) >> 7));
                    word(call, r[7].uw[0]) = r[3].uw[0];
                    goto L222a8c;
                }
            }
            r[1].ud[0] = sd(r[4].ud[0]) < 129 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[1].ud[0] = sd(r[4].ud[0]) < 321 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[3].ud[0] = r[8].ud[0] << 39;
                    r[3].ud[0] = static_cast<uint64_t>(sd(r[3].ud[0]) >> 39);
                    word(call, r[7].uw[0]) = r[3].uw[0];
                    goto L222a8c;
                }
            }
            r[1].ud[0] = sd(r[4].ud[0]) < 321 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[1].ud[0] = sd(r[4].ud[0]) < 449 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[3].ud[0] = 0x1c0;
                    r[3].ud[0] = sx(r[3].uw[0] - r[4].uw[0]);
                    r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[8].uw[0]);
                    r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[3].uw[0]) >> 7));
                    word(call, r[7].uw[0]) = r[3].uw[0];
                    goto L222a8c;
                }
            }
            word(call, r[7].uw[0]) = 0;
        }
    L222a8c:
        return;
    }
}
