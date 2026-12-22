// The save menu: its textures and memory card icon loaded once (SaveMenuTextureEnter), its screen (DrawMenuSave) and
// each of the twelve slots, a saved game's board (DrawSaveBoard) or an empty one (DrawNewFileTemplete). What they keep
// in globals (the menu's texture and the cursor's breathing counter with its first-call byte) left guest RAM for the
// native world (world.h: save...); these are its only readers and writers. The menu's own state is a typed record of
// the native world (world.h: SaveMenu, was 0x1DA8AD0); the slots (the memory card access object, 0x1DA8280) stay in
// guest memory.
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
    DC_FUNCTION(0x222640, "SaveMenuTextureEnter__Fv", int, SaveMenuTextureEnter, ())
    {
        Frame<0xc0> frame;
        World &w = world();
        ReadBG();
        if (ReadBGSync())
            return 0;
        int i = 0x293fe0;
        int i2 = frame + 0x50;
        int i3 = 2;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            i += 16;
            i3--;
            *Pointer<Quad>(i2) = quad;
            i2 += 16;
        } while (turn(i3 > 0));
        *Pointer<uint32_t>(i2) = *Pointer<uint32_t>(i);
        int textureId = w.saveMenu.textureId;
        *Pointer<uint32_t>(frame + 0x54) = textureId;
        *Pointer<uint32_t>(frame + 0x60) = textureId;
        Pointer<ReadBGRequest> readBGFile(GetReadBGFile(0));
        int packFile2 = GetPackFile2(readBGFile->data, 0x29ece0, 0);
        *Pointer<uint32_t>(frame + 0x5c) = packFile2;
        CTextureManager_DeleteTextureBlock(kTextures, w.saveMenu.textureId);
        CTextureManager_CleanUpTextureList(kTextures);
        CTextureManager_LoadTextureBlockEX(kTextures, -1, frame + 0x50);
        w.saveTexture = CTextureManager_GetTexture2(kTextures, 0x29ecf0, -1);
        *Pointer<Quad>(frame + 0x80) = *Pointer<Quad>(0x294010);
        for (int i4 = 0; turn(i4 < 4); i4++)
        {
            int n = i4 << 2;
            *Pointer<uint32_t>(n + kSlotTextures) = CTextureManager_GetTexture2(kTextures, Pointer<SaveMenuTextureEnterFrame>(n + (frame + 0))->slotTexNames[0], -1);
        }
        int mode = w.saveMenu.mode;
        if (!mode || mode == 2)
            InitMenuMesSet(0, GetPackFile2(readBGFile->data, 0x29eb18, 0));
        *Pointer<uint32_t>(0x1da23e8) = 1;
        *Pointer<uint32_t>(0x1da3a80) = 1;
        *Pointer<uint32_t>(0x1da3a7c) = 0;
        *Pointer<uint32_t>(0x1da3a98) = 1;
        int n2 = packFile2 + readBGFile->size;
        int i5 = 0x294020;
        int i6 = frame + 0x90;
        int i7 = 2;
        do
        {
            Quad quad2 = *Pointer<Quad>(i5);
            i5 += 16;
            i7--;
            *Pointer<Quad>(i6) = quad2;
            i6 += 16;
        } while (turn(i7 > 0));
        *Pointer<uint32_t>(i6) = *Pointer<uint32_t>(i5);
        int i8 = 0;
        for (;;)
        {
            if (i8 >= 3)
            {
                CMemoryCardAccess_SetBuff(kCard, n2);
                CMemoryCardAccess_SetIconData(kCard, frame + 0x90);
                CMemoryCardAccess_MakeMcIconSysInfo(kCard);
                return 1;
            }
            loopTurned();
            int n3 = i8 * 12;
            Pointer<PackFileRequest> packFileRequest(n3 + (frame + 0) + 144);
            Pointer<SaveMenuTextureEnterFrame>(n3 + (frame + 0))->parts[0].file = GetPackFile2(readBGFile->data, packFileRequest->name, packFileRequest.address + 8);
            i8++;
        }
    }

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
    DC_FUNCTION(0x223460, "DrawNewFileTemplete__Fiii", void, DrawNewFileTemplete, (int x, int y, int alpha))
    {
        Frame<0x190> frame;
        World &w = world();
        int i = y;
        int i2 = y & 1;
        if (i < 0 && i2)
            i2 -= 2;
        if (i2)
            i++;
        *Pointer<uint32_t>(frame + 0x188) = *Pointer<uint32_t>(0x2a2168);
        int n = frame + 0x18b;
        *Pointer<uint8_t>(n) = alpha;
        *Pointer<uint32_t>(frame + 0x18c) = *Pointer<uint32_t>(0x2a216c);
        int n2 = frame + 0x18f;
        *Pointer<uint8_t>(n2) = alpha;
        GetSaveBoardAlphaInfo(i, 16, frame + 0x180, frame + 0x184, 128);
        *Pointer<uint8_t>(n) = *Pointer<uint8_t>(frame + 0x180);
        *Pointer<uint8_t>(n2) = *Pointer<uint8_t>(frame + 0x184);
        *Pointer<uint32_t>(frame + 0x70) = 288;
        *Pointer<uint32_t>(frame + 0x74) = 136;
        *Pointer<uint32_t>(frame + 0x78) = 16;
        *Pointer<uint32_t>(frame + 0x7c) = 16;
        *Pointer<uint32_t>(frame + 0x60) = x;
        *Pointer<uint32_t>(frame + 0x64) = i;
        *Pointer<uint32_t>(frame + 0x68) = 16;
        *Pointer<uint32_t>(frame + 0x6c) = 15;
        *Pointer<uint64_t>(frame + 0) = 1;
        int n3 = frame + 0x188;
        int n4 = frame + 0x18c;
        set2DSprite7(0, w.saveTexture, frame + 0x60, frame + 0x70, n3, n3, n4, n4, *Pointer<uint32_t>(frame + 0));
        *Pointer<uint32_t>(frame + 0x90) = 320;
        *Pointer<uint32_t>(frame + 0x94) = 136;
        *Pointer<uint32_t>(frame + 0x98) = 16;
        *Pointer<uint32_t>(frame + 0x9c) = 16;
        *Pointer<uint32_t>(frame + 0x80) = x + 368;
        *Pointer<uint32_t>(frame + 0x84) = i;
        *Pointer<uint32_t>(frame + 0x88) = 16;
        *Pointer<uint32_t>(frame + 0x8c) = 15;
        *Pointer<uint64_t>(frame + 0) = 1;
        int n5 = frame + 0x188;
        int n6 = frame + 0x18c;
        set2DSprite7(0, w.saveTexture, frame + 0x80, frame + 0x90, n5, n5, n6, n6, *Pointer<uint32_t>(frame + 0));
        *Pointer<uint32_t>(frame + 0xb0) = 304;
        *Pointer<uint32_t>(frame + 0xb4) = 136;
        *Pointer<uint32_t>(frame + 0xb8) = 16;
        *Pointer<uint32_t>(frame + 0xbc) = 16;
        *Pointer<uint32_t>(frame + 0xa0) = x + 16;
        *Pointer<uint32_t>(frame + 0xa4) = i;
        *Pointer<uint32_t>(frame + 0xa8) = 352;
        *Pointer<uint32_t>(frame + 0xac) = 15;
        *Pointer<uint64_t>(frame + 0) = 1;
        int n7 = frame + 0x188;
        int n8 = frame + 0x18c;
        set2DSprite7(0, w.saveTexture, frame + 0xa0, frame + 0xb0, n7, n7, n8, n8, *Pointer<uint32_t>(frame + 0));
        GetSaveBoardAlphaInfo(i + 120, 16, frame + 0x180, frame + 0x184, 128);
        *Pointer<uint8_t>(n) = *Pointer<uint8_t>(frame + 0x180);
        *Pointer<uint8_t>(n2) = *Pointer<uint8_t>(frame + 0x184);
        *Pointer<uint32_t>(frame + 0xd0) = 288;
        *Pointer<uint32_t>(frame + 0xd4) = 168;
        *Pointer<uint32_t>(frame + 0xd8) = 16;
        *Pointer<uint32_t>(frame + 0xdc) = 16;
        *Pointer<uint32_t>(frame + 0xc0) = x;
        *Pointer<uint32_t>(frame + 0xc4) = i + 120;
        *Pointer<uint32_t>(frame + 0xc8) = 16;
        *Pointer<uint32_t>(frame + 0xcc) = 15;
        *Pointer<uint64_t>(frame + 0) = 1;
        int n9 = frame + 0x188;
        int n10 = frame + 0x18c;
        set2DSprite7(0, w.saveTexture, frame + 0xc0, frame + 0xd0, n9, n9, n10, n10, *Pointer<uint32_t>(frame + 0));
        *Pointer<uint32_t>(frame + 0xf0) = 320;
        *Pointer<uint32_t>(frame + 0xf4) = 168;
        *Pointer<uint32_t>(frame + 0xf8) = 16;
        *Pointer<uint32_t>(frame + 0xfc) = 16;
        *Pointer<uint32_t>(frame + 0xe0) = x + 368;
        *Pointer<uint32_t>(frame + 0xe4) = i + 120;
        *Pointer<uint32_t>(frame + 0xe8) = 16;
        *Pointer<uint32_t>(frame + 0xec) = 15;
        *Pointer<uint64_t>(frame + 0) = 1;
        int n11 = frame + 0x188;
        int n12 = frame + 0x18c;
        set2DSprite7(0, w.saveTexture, frame + 0xe0, frame + 0xf0, n11, n11, n12, n12, *Pointer<uint32_t>(frame + 0));
        *Pointer<uint32_t>(frame + 0x110) = 304;
        *Pointer<uint32_t>(frame + 0x114) = 168;
        *Pointer<uint32_t>(frame + 0x118) = 16;
        *Pointer<uint32_t>(frame + 0x11c) = 16;
        *Pointer<uint32_t>(frame + 0x100) = x + 16;
        *Pointer<uint32_t>(frame + 0x104) = i + 120;
        *Pointer<uint32_t>(frame + 0x108) = 352;
        *Pointer<uint32_t>(frame + 0x10c) = 15;
        *Pointer<uint64_t>(frame + 0) = 1;
        int n13 = frame + 0x188;
        int n14 = frame + 0x18c;
        set2DSprite7(0, w.saveTexture, frame + 0x100, frame + 0x110, n13, n13, n14, n14, *Pointer<uint32_t>(frame + 0));
        GetSaveBoardAlphaInfo(i + 16, 104, frame + 0x180, frame + 0x184, 128);
        *Pointer<uint8_t>(n) = *Pointer<uint8_t>(frame + 0x180);
        *Pointer<uint8_t>(n2) = *Pointer<uint8_t>(frame + 0x184);
        *Pointer<uint32_t>(frame + 0x130) = 288;
        *Pointer<uint32_t>(frame + 0x134) = 152;
        *Pointer<uint32_t>(frame + 0x138) = 16;
        *Pointer<uint32_t>(frame + 0x13c) = 16;
        *Pointer<uint32_t>(frame + 0x120) = x;
        *Pointer<uint32_t>(frame + 0x124) = i + 15;
        *Pointer<uint32_t>(frame + 0x128) = 16;
        *Pointer<uint32_t>(frame + 0x12c) = 105;
        *Pointer<uint64_t>(frame + 0) = 1;
        int n15 = frame + 0x188;
        int n16 = frame + 0x18c;
        set2DSprite7(0, w.saveTexture, frame + 0x120, frame + 0x130, n15, n15, n16, n16, *Pointer<uint32_t>(frame + 0));
        *Pointer<uint32_t>(frame + 0x150) = 320;
        *Pointer<uint32_t>(frame + 0x154) = 152;
        *Pointer<uint32_t>(frame + 0x158) = 16;
        *Pointer<uint32_t>(frame + 0x15c) = 16;
        *Pointer<uint32_t>(frame + 0x140) = x + 368;
        *Pointer<uint32_t>(frame + 0x144) = i + 15;
        *Pointer<uint32_t>(frame + 0x148) = 16;
        *Pointer<uint32_t>(frame + 0x14c) = 105;
        *Pointer<uint64_t>(frame + 0) = 1;
        int n17 = frame + 0x188;
        int n18 = frame + 0x18c;
        set2DSprite7(0, w.saveTexture, frame + 0x140, frame + 0x150, n17, n17, n18, n18, *Pointer<uint32_t>(frame + 0));
        GetSaveBoardAlphaInfo(i + 53, 30, frame + 0x180, frame + 0x184, 128);
        *Pointer<uint8_t>(n) = *Pointer<uint8_t>(frame + 0x180);
        *Pointer<uint8_t>(n2) = *Pointer<uint8_t>(frame + 0x184);
        *Pointer<uint32_t>(frame + 0x170) = 268;
        *Pointer<uint32_t>(frame + 0x174) = 184;
        *Pointer<uint32_t>(frame + 0x178) = 116;
        *Pointer<uint32_t>(frame + 0x17c) = 30;
        *Pointer<uint32_t>(frame + 0x160) = x + 134;
        *Pointer<uint32_t>(frame + 0x164) = i + 53;
        *Pointer<uint32_t>(frame + 0x168) = 116;
        *Pointer<uint32_t>(frame + 0x16c) = 30;
        int vif1Packet = GetVif1Packet();
        *Pointer<uint64_t>(frame + 0) = 1;
        int n19 = frame + 0x188;
        int n20 = frame + 0x18c;
        set2DSprite7(vif1Packet, w.saveTexture, frame + 0x160, frame + 0x170, n19, n19, n20, n20, *Pointer<uint32_t>(frame + 0));
    }

    // void DrawSaveBoard(SAVEDATA_INFO *info, CTexture **textures, int x, int y, int unused, int alpha): a saved game's
    // board at (x, y): its frame, the saved floor's digits, the characters' names, the play time (h:mm:ss, at most
    // 99:59:59 + ...), the saved hours' digits, the dungeon's map icon (14 a row, its second texture past 14) and its
    // item boxes, each colour's alpha by its row (GetSaveBoardAlphaInfo).
    DC_FUNCTION(0x222aa0, "DrawSaveBoard__FP13SAVEDATA_INFOPP8CTextureiiii", void, DrawSaveBoard, (Pointer<McFileInfo> info, int textures, int x, int y, int unused, int alpha))
    {
        Frame<0x360> frame;
        World &w = world();
        *Pointer<uint32_t>(frame + 0x16c) = textures;
        if (!info)
            return;
        *Pointer<uint32_t>(frame + 0x338) = *Pointer<uint32_t>(0x2a2160);
        int n = frame + 0x33b;
        *Pointer<uint8_t>(n) = alpha;
        *Pointer<uint32_t>(frame + 0x33c) = *Pointer<uint32_t>(0x2a2164);
        int n2 = frame + 0x33f;
        *Pointer<uint8_t>(n2) = alpha;
        GetSaveBoardAlphaInfo(y, 136, frame + 0x340, frame + 0x344, alpha);
        *Pointer<uint8_t>(n) = *Pointer<uint8_t>(frame + 0x340);
        *Pointer<uint8_t>(n2) = *Pointer<uint8_t>(frame + 0x344);
        *Pointer<uint32_t>(frame + 0x230) = 0;
        *Pointer<uint32_t>(frame + 0x234) = 0;
        *Pointer<uint32_t>(frame + 0x238) = 384;
        *Pointer<uint32_t>(frame + 0x23c) = 136;
        *Pointer<uint32_t>(frame + 0x220) = x;
        *Pointer<uint32_t>(frame + 0x224) = y;
        *Pointer<uint32_t>(frame + 0x228) = 384;
        *Pointer<uint32_t>(frame + 0x22c) = 135;
        int n3 = frame + 0x338;
        int n4 = frame + 0x33c;
        DrawMenu2DSprite3(w.saveTexture, frame + 0x220, frame + 0x230, n3, n3, n4, n4);
        int i = x + 84;
        int n5 = y + 8;
        *Pointer<Quad>(frame + 0x170) = *Pointer<Quad>(0x294050);
        GetSaveBoardAlphaInfo(y, 16, frame + 0x340, frame + 0x344, alpha);
        *Pointer<uint8_t>(n) = *Pointer<uint8_t>(frame + 0x340);
        *Pointer<uint8_t>(n2) = *Pointer<uint8_t>(frame + 0x344);
        if (info)
        {
            *Pointer<uint32_t>(frame + 0xc0) = info->number;
            *Pointer<uint32_t>(frame + 0xb0) = GetNumberKeta(*Pointer<uint32_t>(frame + 0xc0));
            while (turn(int(*Pointer<uint32_t>(frame + 0xb0)) > 0))
            {
                *Pointer<uint32_t>(frame + 0x348) = n5;
                int n6 = *Pointer<uint32_t>(frame + 0x178);
                i -= n6 - 1;
                *Pointer<uint32_t>(frame + 0x120) = *Pointer<uint32_t>(frame + 0x170) + n6 * (int(*Pointer<uint32_t>(frame + 0xc0)) % 10);
                *Pointer<uint32_t>(frame + 0x34c) = *Pointer<uint32_t>(frame + 0x174);
                *Pointer<uint32_t>(frame + 0x350) = *Pointer<uint32_t>(frame + 0x17c);
                MenuTextureClip(frame + 0x348, frame + 0x34c, frame + 0x350, 0, 448);
                int n7 = *Pointer<uint32_t>(frame + 0x350);
                *Pointer<uint32_t>(frame + 0x250) = *Pointer<uint32_t>(frame + 0x120);
                *Pointer<uint32_t>(frame + 0x254) = *Pointer<uint32_t>(frame + 0x34c);
                *Pointer<uint32_t>(frame + 0x258) = n6;
                *Pointer<uint32_t>(frame + 0x25c) = n7;
                *Pointer<uint32_t>(frame + 0x240) = i;
                *Pointer<uint32_t>(frame + 0x244) = *Pointer<uint32_t>(frame + 0x348);
                *Pointer<uint32_t>(frame + 0x248) = n6;
                *Pointer<uint32_t>(frame + 0x24c) = n7 - 1;
                int n8 = frame + 0x338;
                int n9 = frame + 0x33c;
                DrawMenu2DSprite3(w.saveTexture, frame + 0x240, frame + 0x250, n8, n8, n9, n9);
                *Pointer<uint32_t>(frame + 0xc0) = int(*Pointer<uint32_t>(frame + 0xc0)) / 10;
                --*Pointer<uint32_t>(frame + 0xb0);
            }
        }
        int n10 = y + 28;
        GetSaveBoardAlphaInfo(y, 22, frame + 0x340, frame + 0x344, alpha);
        *Pointer<uint8_t>(n) = *Pointer<uint8_t>(frame + 0x340);
        *Pointer<uint8_t>(n2) = *Pointer<uint8_t>(frame + 0x344);
        int n11 = x + 34;
        int n12 = info.address + 8;
        if (n12)
            DrawSaveBoardCharaName2(n11, n10, n12, *Pointer<uint32_t>(frame + 0x16c), *Pointer<uint32_t>(frame + 0x338), *Pointer<uint32_t>(frame + 0x33c));
        *Pointer<Quad>(frame + 0x180) = *Pointer<Quad>(0x294060);
        *Pointer<uint32_t>(frame + 0xd0) = x + 146;
        int i2 = *Pointer<uint32_t>(frame + 0xd0) + 10;
        int n13 = y + 54;
        GetSaveBoardAlphaInfo(n13, 18, frame + 0x340, frame + 0x344, alpha);
        *Pointer<uint8_t>(n) = *Pointer<uint8_t>(frame + 0x340);
        *Pointer<uint8_t>(n2) = *Pointer<uint8_t>(frame + 0x344);
        int fptosi2 = fptosi(asFloat(info->playTime));
        // Seconds (the frames / 60, at most 0x14996C4 frames: 99:59:59 + ...), then hours, minutes, seconds.
        if (fptosi2 >= 0x1499700)
            fptosi2 = 0x14996c4;
        int n14 = fptosi2 / 60;
        int n15 = n14 / 3600;
        *Pointer<uint32_t>(frame + 0x328) = n15;
        *Pointer<uint32_t>(frame + 0x32c) = (n14 / 60 - n15 * 60) % 60;
        *Pointer<uint32_t>(frame + 0x330) = n14 % 60;
        *Pointer<uint32_t>(frame + 0xe0) = 2;
        while (turn(int(*Pointer<uint32_t>(frame + 0xe0)) >= 0))
        {
            *Pointer<uint32_t>(frame + 0xf0) = *Pointer<uint32_t>((*Pointer<uint32_t>(frame + 0xe0) << 2) + (frame + 0) + 808);
            *Pointer<uint32_t>(frame + 0x140) = *Pointer<uint32_t>(frame + 0x18c);
            int n16 = *Pointer<uint32_t>(frame + 0x188);
            *Pointer<uint32_t>(frame + 0x130) = *Pointer<uint32_t>(frame + 0x184);
            *Pointer<uint32_t>(frame + 0x270) = *Pointer<uint32_t>(frame + 0x180) + n16 * (int(*Pointer<uint32_t>(frame + 0xf0)) / 10);
            *Pointer<uint32_t>(frame + 0x274) = *Pointer<uint32_t>(frame + 0x130);
            *Pointer<uint32_t>(frame + 0x278) = n16;
            *Pointer<uint32_t>(frame + 0x27c) = *Pointer<uint32_t>(frame + 0x140);
            *Pointer<uint32_t>(frame + 0x260) = i2;
            *Pointer<uint32_t>(frame + 0x264) = n13;
            *Pointer<uint32_t>(frame + 0x268) = n16;
            *Pointer<uint32_t>(frame + 0x26c) = *Pointer<uint32_t>(frame + 0x140);
            int n17 = frame + 0x338;
            int n18 = frame + 0x33c;
            DrawMenu2DSprite3(w.saveTexture, frame + 0x260, frame + 0x270, n17, n17, n18, n18);
            *Pointer<uint32_t>(frame + 0x290) = *Pointer<uint32_t>(frame + 0x180) + n16 * (int(*Pointer<uint32_t>(frame + 0xf0)) % 10);
            *Pointer<uint32_t>(frame + 0x294) = *Pointer<uint32_t>(frame + 0x130);
            *Pointer<uint32_t>(frame + 0x298) = n16;
            *Pointer<uint32_t>(frame + 0x29c) = *Pointer<uint32_t>(frame + 0x140);
            *Pointer<uint32_t>(frame + 0x280) = i2 + n16;
            *Pointer<uint32_t>(frame + 0x284) = n13;
            *Pointer<uint32_t>(frame + 0x288) = n16;
            *Pointer<uint32_t>(frame + 0x28c) = *Pointer<uint32_t>(frame + 0x140);
            int n19 = frame + 0x338;
            int n20 = frame + 0x33c;
            DrawMenu2DSprite3(w.saveTexture, frame + 0x280, frame + 0x290, n19, n19, n20, n20);
            i2 -= 30;
            --*Pointer<uint32_t>(frame + 0xe0);
        }
        *Pointer<uint32_t>(frame + 0x190) = 256;
        *Pointer<uint32_t>(frame + 0x194) = 184;
        *Pointer<uint32_t>(frame + 0x198) = 12;
        *Pointer<uint32_t>(frame + 0x19c) = 18;
        GetSaveBoardAlphaInfo(n13, 18, frame + 0x340, frame + 0x344, alpha);
        *Pointer<uint8_t>(n) = *Pointer<uint8_t>(frame + 0x340);
        *Pointer<uint8_t>(n2) = *Pointer<uint8_t>(frame + 0x344);
        int n21 = *Pointer<uint32_t>(frame + 0xd0) + 2;
        *Pointer<uint32_t>(frame + 0x2a0) = n21;
        *Pointer<uint32_t>(frame + 0x2a4) = n13;
        *Pointer<uint32_t>(frame + 0x2a8) = 12;
        *Pointer<uint32_t>(frame + 0x2ac) = 18;
        int n22 = frame + 0x338;
        int n23 = frame + 0x33c;
        DrawMenu2DSprite3(w.saveTexture, frame + 0x2a0, frame + 0x190, n22, n22, n23, n23);
        *Pointer<uint32_t>(frame + 0x2b0) = n21 - 30;
        *Pointer<uint32_t>(frame + 0x2b4) = n13;
        *Pointer<uint32_t>(frame + 0x2b8) = 12;
        *Pointer<uint32_t>(frame + 0x2bc) = 18;
        int n24 = frame + 0x338;
        int n25 = frame + 0x33c;
        DrawMenu2DSprite3(w.saveTexture, frame + 0x2b0, frame + 0x190, n24, n24, n25, n25);
        int i3 = x + 136;
        int n26 = y + 82;
        GetSaveBoardAlphaInfo(n26, 18, frame + 0x340, frame + 0x344, alpha);
        *Pointer<uint8_t>(n) = *Pointer<uint8_t>(frame + 0x340);
        *Pointer<uint8_t>(n2) = *Pointer<uint8_t>(frame + 0x344);
        *Pointer<uint32_t>(frame + 0x110) = info->questSum;
        *Pointer<uint32_t>(frame + 0x100) = GetNumberKeta(*Pointer<uint32_t>(frame + 0x110));
        while (turn(int(*Pointer<uint32_t>(frame + 0x100)) > 0))
        {
            *Pointer<uint32_t>(frame + 0x354) = n26;
            int n27 = *Pointer<uint32_t>(frame + 0x178);
            i3 -= n27 - 1;
            *Pointer<uint32_t>(frame + 0x150) = *Pointer<uint32_t>(frame + 0x170) + n27 * (int(*Pointer<uint32_t>(frame + 0x110)) % 10);
            *Pointer<uint32_t>(frame + 0x358) = *Pointer<uint32_t>(frame + 0x174);
            *Pointer<uint32_t>(frame + 0x35c) = *Pointer<uint32_t>(frame + 0x17c);
            MenuTextureClip(frame + 0x354, frame + 0x358, frame + 0x35c, 0, 448);
            int n28 = *Pointer<uint32_t>(frame + 0x35c);
            *Pointer<uint32_t>(frame + 0x2d0) = *Pointer<uint32_t>(frame + 0x150);
            *Pointer<uint32_t>(frame + 0x2d4) = *Pointer<uint32_t>(frame + 0x358);
            *Pointer<uint32_t>(frame + 0x2d8) = n27;
            *Pointer<uint32_t>(frame + 0x2dc) = n28;
            *Pointer<uint32_t>(frame + 0x2c0) = i3;
            *Pointer<uint32_t>(frame + 0x2c4) = *Pointer<uint32_t>(frame + 0x354);
            *Pointer<uint32_t>(frame + 0x2c8) = n27;
            *Pointer<uint32_t>(frame + 0x2cc) = n28 - 1;
            int n29 = frame + 0x338;
            int n30 = frame + 0x33c;
            DrawMenu2DSprite3(w.saveTexture, frame + 0x2c0, frame + 0x2d0, n29, n29, n30, n30);
            *Pointer<uint32_t>(frame + 0x110) = int(*Pointer<uint32_t>(frame + 0x110)) / 10;
            --*Pointer<uint32_t>(frame + 0x100);
        }
        // The dungeon's map icon: its cell from the 0x294070 table (one of 15 halves by the saved dungeon).
        int mapNo = info->mapNo;
        int i4 = 0x294070;
        int i5 = frame + 0x1a0;
        int i6 = 7;
        do
        {
            Quad quad = *Pointer<Quad>(i4);
            i4 += 16;
            i6--;
            *Pointer<Quad>(i5) = quad;
            i5 += 16;
        } while (turn(i6 > 0));
        Float f = asFloat(*Pointer<uint32_t>(i4 + 8));
        *Pointer<uint64_t>(i5) = *Pointer<uint64_t>(i4);
        *Pointer<uint32_t>(i5 + 8) = f.bits;
        int n31 = (mapNo << 1) + (frame + 0) + 416;
        int n32 = *Pointer<int16_t>(n31);
        int n34;
        int n36;
        if (n32 < 14)
        {
            int n33 = n32 / 7;
            n34 = n33 * 136;
            int n35 = n32 % 7;
            n36 = n35 * 20 + 184;
        }
        else
        {
            *Pointer<uint16_t>(n31) = n32 - 14;
            int n37 = *Pointer<int16_t>(n31);
            int n38 = n37 / 7;
            n34 = n38 * 136;
            int n39 = n37 % 7;
            n36 = n39 * 20 + 324;
        }
        int n40 = y + 99;
        GetSaveBoardAlphaInfo(n40, 20, frame + 0x340, frame + 0x344, alpha);
        *Pointer<uint8_t>(n) = *Pointer<uint8_t>(frame + 0x340);
        *Pointer<uint8_t>(n2) = *Pointer<uint8_t>(frame + 0x344);
        *Pointer<uint32_t>(frame + 0x2f0) = n34;
        *Pointer<uint32_t>(frame + 0x2f4) = n36;
        *Pointer<uint32_t>(frame + 0x2f8) = 136;
        *Pointer<uint32_t>(frame + 0x2fc) = 20;
        *Pointer<uint32_t>(frame + 0x2e0) = x + 35;
        *Pointer<uint32_t>(frame + 0x2e4) = n40;
        *Pointer<uint32_t>(frame + 0x2e8) = 136;
        *Pointer<uint32_t>(frame + 0x2ec) = 21;
        int n41 = frame + 0x338;
        int n42 = frame + 0x33c;
        DrawMenu2DSprite3(w.saveTexture, frame + 0x2e0, frame + 0x2f0, n41, n41, n42, n42);
        int n43 = x + 207;
        int i7 = n43;
        int i8 = y + 26;
        GetSaveBoardAlphaInfo(i8, 48, frame + 0x340, frame + 0x344, alpha);
        *Pointer<uint8_t>(n) = *Pointer<uint8_t>(frame + 0x340);
        *Pointer<uint8_t>(n2) = *Pointer<uint8_t>(frame + 0x344);
        // The item boxes: info's count (a byte), three a row.
        int i9 = 0;
        for (;;)
        {
            if (i9 >= int8_t(info->partySize))
                return;
            loopTurned();
            *Pointer<uint32_t>(frame + 0x310) = i9 * 48;
            *Pointer<uint32_t>(frame + 0x314) = 136;
            *Pointer<uint32_t>(frame + 0x318) = 48;
            *Pointer<uint32_t>(frame + 0x31c) = 48;
            *Pointer<uint32_t>(frame + 0x300) = i7;
            *Pointer<uint32_t>(frame + 0x304) = i8;
            *Pointer<uint32_t>(frame + 0x308) = 48;
            *Pointer<uint32_t>(frame + 0x30c) = 49;
            int n44 = frame + 0x338;
            int n45 = frame + 0x33c;
            DrawMenu2DSprite3(w.saveTexture, frame + 0x300, frame + 0x310, n44, n44, n45, n45);
            i7 += 56;
            if (i9 == 2)
            {
                i7 = n43;
                i8 += 52;
                GetSaveBoardAlphaInfo(i8, 48, frame + 0x340, frame + 0x344, alpha);
                *Pointer<uint8_t>(n) = *Pointer<uint8_t>(frame + 0x340);
                *Pointer<uint8_t>(n2) = *Pointer<uint8_t>(frame + 0x344);
            }
            i9++;
        }
    }

    // void DrawMenuSave(char *): with the menu on, its fade, its window (fading by step), the twelve slots scrolled
    // into place (a board each, or an empty one; not while the card is being formatted or checked), the message
    // window placed by the step (and the card's function), the cursor breathing over the chosen slot, and the
    // step's buttons or the main menu's icon.
    DC_FUNCTION(0x2203d0, "DrawMenuSave__FPc", void, DrawMenuSave, (int a0))
    {
        Frame<0x100> frame;
        World &w = world();
        int n, step, timer, n2, step2, n3, i, n4, fptosi2, fptosi3;
        int funcNo, fptosi4, n5, n6, step3, n7, n8, step4, mode;
        Float f, f2, f3, f4;
        if (!w.saveMenu.on)
            return;
        setbilinear(0);
        if (w.saveMenu.mode == 2)
            AllFillBoxForMenu(0, 0, 0, 128);
        n = 128;
        step = w.saveMenu.step;
        if (step == 1)
        {
            n = 128 - (w.saveMenu.timer << 2);
            if (n < 0)
                n = 0;
        }
        else if (!step)
        {
            timer = w.saveMenu.timer;
            n = timer * 6;
            if (n >= 129)
                n = 128;
        }
        MenuTextureReload(w.saveMenu.textureId);
        // The slots' scroll: 150 - 150 * the chosen slot, eased by a quarter (an int).
        f = Float(w.saveMenu.scrolled);
        w.saveMenu.scrolled = fptosi(f + (150.0f - 150.0f * Float(w.saveMenu.slot) - f) / 4.0f);
        f2 = Float(w.saveMenu.scrolled);
        n2 = 128;
        step2 = w.saveMenu.step;
        if (step2 == 19)
            n2 = 64;
        else if (step2 == 17)
            n2 = 64;
        else if (step2 == 14)
            n2 = 64;
        else if (step2 == 13)
            n2 = 64;
        else if (step2 == 12)
            n2 = 64;
        else if (step2 == 9)
            n2 = 64;
        n3 = 0;
        if (step2 == 13)
            n3 = 1;
        else if (step2 == 12)
            n3 = 1;
        else if (step2 == 9)
            n3 = 1;
        else if (step2 == 8)
            n3 = 1;
        else if (step2 == 7)
            n3 = 1;
        if (step2 == 1 && !w.saveMenu.mode && w.saveMenu.newFile)
            n3 = 1;
        if (n3 && uint32_t(CMemoryCardAccess_GetFuncNo(kCard) - 4) >= 2)
        {
            for (i = 0; turn(i < 12); i++)
            {
                n4 = i * 56 + 0x1da879c;
                if (n4)
                {
                    if (!*Pointer<uint32_t>(n4))
                    {
                        fptosi2 = fptosi(140.0f);
                        DrawNewFileTemplete(fptosi2, fptosi(f2), n);
                    }
                    else
                    {
                        fptosi3 = fptosi(140.0f);
                        DrawSaveBoard(n4, kSlotTextures, fptosi3, fptosi(f2), n2, n);
                    }
                    f2 += 150.0f;
                }
            }
        }
        *Pointer<uint64_t>(frame + 0xf8) = *Pointer<uint64_t>(0x2a2158);
        *Pointer<uint32_t>(0x1da23a4) = -1;
        funcNo = CMemoryCardAccess_GetFuncNo(kCard);
        // The message window's place: by the card's function (7: formatting), else, while saving (1), by the step.
        if (funcNo == 7)
        {
            *Pointer<uint32_t>(frame + 0xf8) = 0x43580000;
            *Pointer<uint32_t>(frame + 0xfc) = 0x43340000;
            *Pointer<uint32_t>(0x1da23a4) = 5;
        }
        else if (funcNo == 1)
        {
            switch (uint64_t(w.saveMenu.step))
            {
            case 14:
                *Pointer<uint32_t>(frame + 0xf8) = 0x43660000;
                *Pointer<uint32_t>(frame + 0xfc) = 0x430c0000;
                *Pointer<uint32_t>(0x1da23a4) = 5;
                break;
            case 22:
                break;
            case 11:
            case 25:
            case 19:
                goto L1;
            case 12:
            case 9:
                *Pointer<uint32_t>(frame + 0xf8) = 0x43760000;
                *Pointer<uint32_t>(frame + 0xfc) = 0x431c0000;
                *Pointer<uint32_t>(0x1da23a4) = 5;
                goto L2;
            case 17:
            case 3:
            case 16:
            case 15:
                *Pointer<uint32_t>(frame + 0xf8) = 0x43380000;
                *Pointer<uint32_t>(frame + 0xfc) = 0x43180000;
                *Pointer<uint32_t>(0x1da23a4) = 5;
                goto L2;
            case 2:
                *Pointer<uint32_t>(frame + 0xf8) = 0x43700000;
                *Pointer<uint32_t>(frame + 0xfc) = 0x431a0000;
                *Pointer<uint32_t>(0x1da23a4) = 5;
                goto L2;
            default:
                goto L2;
            }
            *Pointer<uint32_t>(frame + 0xf8) = 0x43440000;
            *Pointer<uint32_t>(frame + 0xfc) = 0x430c0000;
            *Pointer<uint32_t>(0x1da23a4) = 5;
        L1:
            *Pointer<uint32_t>(frame + 0xf8) = 0x43440000;
            *Pointer<uint32_t>(frame + 0xfc) = 0x430c0000;
            *Pointer<uint32_t>(0x1da23a4) = 5;
        }
        else
        {
            *Pointer<uint32_t>(frame + 0xf8) = 0x43380000;
            *Pointer<uint32_t>(frame + 0xfc) = 0x43180000;
            *Pointer<uint32_t>(0x1da23a4) = 5;
        }
    L2:
        MenuTextureReload(*Pointer<uint32_t>(0x1da3a9c));
        *Pointer<uint32_t>(0x1da3a24) = n;
        if (int(*Pointer<uint32_t>(0x1da3a24)) >= 129)
            *Pointer<uint32_t>(0x1da3a24) = 128;
        if (int(*Pointer<uint32_t>(0x1da3a24)) < 0)
            *Pointer<uint32_t>(0x1da3a24) = 0;
        fptosi4 = fptosi(asFloat(*Pointer<uint32_t>(frame + 0xf8)));
        DrawMenuClsMes(kMes, fptosi4, fptosi(asFloat(*Pointer<uint32_t>(frame + 0xfc))));
        // the chosen slot + 2 as the message's cursor at steps 2 and 3.
        n5 = -1;
        n6 = -1;
        *Pointer<uint32_t>(0x1da3a90) = -1;
        step3 = w.saveMenu.step;
        if (step3 == 7)
        {
            if (CMemoryCardAccess_GetFuncNo(kCard) != 4 && CMemoryCardAccess_GetFuncNo(kCard) != 5)
            {
                n5 = 120;
                n6 = 188;
            }
        }
        else if (step3 == 3 || step3 == 2)
            *Pointer<uint32_t>(0x1da3a90) = w.saveMenu.slot + 2;
        if (n5 > 0 && n6 > 0)
        {
            if (!w.saveBlinkStarted)
            {
                w.saveBlink = 0;
                w.saveBlinkStarted = 1;
            }
            *Pointer<Quad>(frame + 0x70) = *Pointer<Quad>(0x293fd0);
            f3 = Float(n5) + 7.0f * cosf(asFloat(*Pointer<uint32_t>(0x2a19a4)) * Float(w.saveBlink));
            f4 = Float(n6) + 5.0f * sinf(asFloat(*Pointer<uint32_t>(0x2a19a8)) * Float(w.saveBlink));
            *Pointer<uint32_t>(frame + 0x80) = 352;
            *Pointer<uint32_t>(frame + 0x84) = 214;
            *Pointer<uint32_t>(frame + 0x88) = 32;
            *Pointer<uint32_t>(frame + 0x8c) = 32;
            n7 = *Pointer<uint32_t>(frame + 0x7c);
            n8 = *Pointer<uint32_t>(frame + 0x78);
            *Pointer<uint32_t>(frame + 0x90) = fptosi(5.0f + f3);
            *Pointer<uint32_t>(frame + 0x94) = fptosi(3.0f + f4);
            *Pointer<uint32_t>(frame + 0x98) = n8;
            *Pointer<uint32_t>(frame + 0x9c) = n7;
            DrawMenu2DSprite2(w.saveTexture, frame + 0x90, frame + 0x80, 0, 0, 0, n);
            *Pointer<uint32_t>(frame + 0xa0) = fptosi(f3);
            *Pointer<uint32_t>(frame + 0xa4) = fptosi(f4);
            *Pointer<uint32_t>(frame + 0xa8) = n8;
            *Pointer<uint32_t>(frame + 0xac) = n7;
            DrawMenu2DSprite(w.saveTexture, frame + 0xa0, frame + 0x80, n);
            w.saveBlink++;
            if (Float(w.saveBlink) >= Float(105299))
                w.saveBlink = 0;
        }
        step4 = w.saveMenu.step;
        if (step4 && step4 != 3 && step4 != 1)
            w.saveMenu.timer = 0;
        else
            w.saveMenu.timer++;
        mode = w.saveMenu.mode;
        if (mode == 2)
        {
            DrawMainMenuIcon(70, 50, 5, 1, 128, n);
            return;
        }
        if (mode)
            return;
        *Pointer<uint32_t>(frame + 0xc0) = 272;
        *Pointer<uint32_t>(frame + 0xc4) = 216;
        *Pointer<uint32_t>(frame + 0xc8) = 58;
        *Pointer<uint32_t>(frame + 0xcc) = 40;
        *Pointer<uint32_t>(frame + 0xb0) = 70;
        *Pointer<uint32_t>(frame + 0xb4) = 50;
        *Pointer<uint32_t>(frame + 0xb8) = 58;
        *Pointer<uint32_t>(frame + 0xbc) = 39;
        DrawMenu2DSprite(w.saveTexture, frame + 0xb0, frame + 0xc0, n);
        *Pointer<uint32_t>(frame + 0xe0) = 272;
        *Pointer<uint32_t>(frame + 0xe4) = 256;
        *Pointer<uint32_t>(frame + 0xe8) = 74;
        *Pointer<uint32_t>(frame + 0xec) = 30;
        *Pointer<uint32_t>(frame + 0xd0) = 134;
        *Pointer<uint32_t>(frame + 0xd4) = 55;
        *Pointer<uint32_t>(frame + 0xd8) = 74;
        *Pointer<uint32_t>(frame + 0xdc) = 30;
        DrawMenu2DSprite(w.saveTexture, frame + 0xd0, frame + 0xe0, n);
    }

    // void InitMenuSave(int, int, void *): the save screen's set-up: its buffer aligned (MenuCalcBufAlignment), its
    // data read in the background (StartReadBG, LoadFileBGMenuData), the card access (CMemoryCardAccess::InitForMC),
    // the pad's repeat and menu mode; from the editor (EditSave) the config's (CSaveData::GetConfigData) read flag
    // (saveMenuConfigRead: the screen's mode 0x1DA8AD0 was 2), the mode 2, the card's function.
    DC_FUNCTION(0x21fb10, "InitMenuSave__FiiP1", void, InitMenuSave, (int a0, int a1, int a2))
    {
        World &w = world();
        int readBuffer = a2;
        if (!a2)
            readBuffer = w.readBuffer;
        int menuCalcBufAlignment = MenuCalcBufAlignment(readBuffer);
        w.saveMenu.mode = a0;
        w.saveMenu.textureId = a1;
        w.saveMenu.result = 0;
        w.saveMenu.timer = 0;
        w.saveMenu.on = 0;
        w.saveMenu.slot = 0;
        w.saveMenu.newFile = 0;
        StartReadBG();
        LoadFileBGMenuData(0x29eb28, menuCalcBufAlignment);
        if (CMemoryCardAccess_InitForMC(0x1da8280))
            return;
        int mode = w.saveMenu.mode;
        if (mode != 3 && mode != 2)
        {
            if (mode != 1)
            {
                if (!mode)
                {
                    CGamePad_SetAutoRepeat(0x1cbc540, 40960, 30, 5);
                    CGamePad_MenuModeOn(0x1cbc540, 120);
                    w.saveMenu.step = 3;
                    w.saveMenu.word1C = 1;
                }
            }
            else
            {
                w.saveMenu.step = 3;
                w.saveMenu.word1C = 2;
                EditSave();
            }
        }
        else
        {
            Pointer<CSaveData>(CSaveData_GetConfigData(w.saveDataPtr))->config14 = uint32_t(mode ^ 2) < 1;
            Pointer<CSaveData> configData(CSaveData_GetConfigData(w.saveDataPtr));
            printf(int(0x29eb40), int(configData->config14));
            w.saveMenuConfigRead = uint32_t(w.saveMenu.mode ^ 2) < 1;
            w.saveMenu.mode = 2;
            CGamePad_SetAutoRepeat(0x1cbc540, 40960, 30, 5);
            CGamePad_MenuModeOn(0x1cbc540, 120);
            w.saveMenu.step = 22;
            w.saveMenu.word1C = 2;
        }
        w.saveMenu.savedStep = -1;
        commonMenuMes2().fitToText = 1;
        commonMenuMes2().numberZero = 1;
        commonMenuMes2().anchorMode = 5;
        CMemoryCardAccess_SetFuncNo(0x1da8280, 1);
        commonMenuMes2().cursorOnly = 1;
    }

    // int SaveMenuKeyLoadConfig(): the card's function 4 (load the config), the screen's step 7; saveMenuConfigRead set
    // when the save's config (saveDataPtr's, + 0x38) says so, its + 0x44 kept at 0x1DA8ADC; 1.
    DC_FUNCTION(0x2214b0, "SaveMenuKeyLoadConfig__Fv", int, SaveMenuKeyLoadConfig, ())
    {
        World &w = world();
        CMemoryCardAccess_SetFuncNo(0x1da8280, 4);
        w.saveMenu.step = 7;
        Pointer<CSaveData> configData(CSaveData_GetConfigData(w.saveDataPtr));
        if (configData->config14)
            w.saveMenuConfigRead = 1;
        Pointer<CSaveData> configData2(CSaveData_GetConfigData(w.saveDataPtr));
        w.saveMenu.slot = configData2->cardSlot;
        return 1;
    }

    // OptionMenuFadeOutStart(): a leaf (no calls).
    DC_FUNCTION(0x21fae0, "OptionMenuFadeOutStart__Fv", int, OptionMenuFadeOutStart, ())
    {
        if (optionMenu().mode == 2)
            return 1;
        return 0;
    }

    // SaveMenuKeyFileSelect(): it calls CGamePad::Down, ComMenuSePlay, CMemoryCardAccess::SetFuncNo.
    DC_FUNCTION(0x221530, "SaveMenuKeyFileSelect__Fv", int, SaveMenuKeyFileSelect, ())
    {
        World &w = world();
        int slot = w.saveMenu.slot;
        if (CGamePad_Down(0x1cbc540, 16384))
        {
            w.saveMenu.slot++;
            int slot2 = w.saveMenu.slot;
            if (slot2 >= 12)
                w.saveMenu.slot = slot2 - 1;
        }
        if (CGamePad_Down(0x1cbc540, 4096))
        {
            int slot3 = w.saveMenu.slot;
            if (slot3 > 0)
                w.saveMenu.slot = slot3 - 1;
        }
        if (slot != w.saveMenu.slot)
            ComMenuSePlay(0);
        if (CGamePad_Down(0x1cbc540, 32))
        {
            w.saveMenu.step = 3;
            w.saveMenu.slot = mcAccess().slot;
            w.saveMenu.timer = 0;
            ComMenuSePlay(2);
            return 1;
        }
        if (!CGamePad_Down(0x1cbc540, 64))
            return 1;
        int word1C = w.saveMenu.word1C;
        if (word1C != 1)
        {
            if (word1C == 2)
            {
                w.saveMenu.step = 8;
                CMemoryCardAccess_SetFuncNo(0x1da8280, 0);
            }
        }
        else
        {
            int slot4 = w.saveMenu.slot;
            if (Member(McAccess, files[0].used, uint32_t(slot4 * 56 + 0x1da879c)))
                w.saveMenu.step = 12;
            else
                ComMenuSePlay(2);
        }
        ComMenuSePlay(1);
        return 1;
    }

    // SaveMenuKeyFormat(): it calls McCheckMCPs2, CGamePad::Down, CMemoryCardAccess::SetFuncNo, ComMenuSePlay.
    DC_FUNCTION(0x222020, "SaveMenuKeyFormat__Fv", int, SaveMenuKeyFormat, ())
    {
        World &w = world();
        int slot = mcAccess().slot;
        Pointer<MemoryCardInfo> memoryCardInfo(slot * 36 + 0x1da8754);
        if (!McCheckMCPs2(memoryCardInfo))
        {
            w.saveMenu.step = 14;
            w.saveMenu.message = 1;
            return 1;
        }
        if (int(memoryCardInfo->result) < 0)
        {
            w.saveMenu.step = 14;
            w.saveMenu.message = 6;
            return 1;
        }
        if (CGamePad_Down(0x1cbc540, 64))
        {
            CMemoryCardAccess_SetFuncNo(0x1da8280, 9);
            w.saveMenu.step = 15;
            ComMenuSePlay(1);
            return 1;
        }
        if (!CGamePad_Down(0x1cbc540, 32))
            return 1;
        w.saveMenu.step = 3;
        w.saveMenu.slot = mcAccess().slot;
        ComMenuSePlay(2);
        return 1;
    }

    // SaveMenuKeyUnFormat(): it calls CMemoryCardAccess::SetFuncNo.
    DC_FUNCTION(0x222170, "SaveMenuKeyUnFormat__Fv", int, SaveMenuKeyUnFormat, ())
    {
        World &w = world();
        int slot = mcAccess().slot;
        if (Member(McAccess, cards[0].formatted, uint32_t(slot * 36 + 0x1da875c)))
        {
            CMemoryCardAccess_SetFuncNo(0x1da8280, 10);
            return 1;
        }
        w.saveMenu.step = 3;
        w.saveMenu.slot = slot;
        return 1;
    }

    // SaveMenuKeyDifVersion(): it calls CGamePad::Down, CMemoryCardAccess::SetFuncNo.
    DC_FUNCTION(0x2221f0, "SaveMenuKeyDifVersion__Fv", int, SaveMenuKeyDifVersion, ())
    {
        if (!CGamePad_Down(0x1cbc540, 240))
            return 1;
        CMemoryCardAccess_SetFuncNo(0x1da8280, 7);
        mcAccess().savedSlot = mcAccess().savedSlot;
        return 1;
    }

    // SaveMenuKeyDelete(): a leaf (no calls).
    DC_FUNCTION(0x222250, "SaveMenuKeyDelete__Fv", int, SaveMenuKeyDelete, ())
    {
        return 1;
    }

    // SaveMenuKeyCopy(): a leaf (no calls).
    DC_FUNCTION(0x222260, "SaveMenuKeyCopy__Fv", int, SaveMenuKeyCopy, ())
    {
        return 1;
    }

    // SaveMenuKeyAfterEnding(): it calls CGamePad::Down, ExitSaveSelect.
    DC_FUNCTION(0x222270, "SaveMenuKeyAfterEnding__Fv", int, SaveMenuKeyAfterEnding, ())
    {
        World &w = world();
        if (CGamePad_Down(0x1cbc540, 64))
        {
            w.saveMenu.step = 3;
            return 1;
        }
        if (!CGamePad_Down(0x1cbc540, 32))
            return 1;
        w.saveMenu.step = 1;
        ExitSaveSelect();
        return 1;
    }

    // SaveMenuKeySaveDecideEnding(): it calls CGamePad::Down, ExitSaveSelect.
    DC_FUNCTION(0x2222f0, "SaveMenuKeySaveDecideEnding__Fv", int, SaveMenuKeySaveDecideEnding, ())
    {
        World &w = world();
        if (CGamePad_Down(0x1cbc540, 64))
        {
            w.saveMenu.step = 23;
            return 1;
        }
        if (!CGamePad_Down(0x1cbc540, 32))
            return 1;
        w.saveMenu.step = 1;
        ExitSaveSelect();
        return 1;
    }

    // SaveMenuKeySaveEnding(): it calls CMemoryCardAccess::SetFuncNo.
    DC_FUNCTION(0x222370, "SaveMenuKeySaveEnding__Fv", int, SaveMenuKeySaveEnding, ())
    {
        world().saveMenu.step = 25;
        CMemoryCardAccess_SetFuncNo(0x1da8280, 14);
        return 1;
    }

    // SaveMenuKeyEndSaveEnding(): it calls CGamePad::Down, CMemoryCardAccess::SetFuncNo.
    DC_FUNCTION(0x2223b0, "SaveMenuKeyEndSaveEnding__Fv", int, SaveMenuKeyEndSaveEnding, ())
    {
        if (!CGamePad_Down(0x1cbc540, 64))
            return 1;
        world().saveMenu.step = 3;
        CMemoryCardAccess_SetFuncNo(0x1da8280, 1);
        return 1;
    }

    // GetSaveMenuMsgNo(): it calls CMemoryCardAccess::GetFuncNo, CMemoryCardAccess::GetMsgNo.
    DC_FUNCTION(0x222410, "GetSaveMenuMsgNo__Fv", int, GetSaveMenuMsgNo, ())
    {
        World &w = world();
        int n = 0;
        int funcNo = CMemoryCardAccess_GetFuncNo(0x1da8280);
        if (funcNo != 1)
        {
            if (funcNo)
                return CMemoryCardAccess_GetMsgNo(0x1da8280, 250);
            int step = w.saveMenu.step;
            if (step == 15 || step == 13 || step == 10 || step == 7 || step == 8 || step == 4)
                n = 255;
        }
        int step2 = w.saveMenu.step;
        if (uint32_t(step2) >= 26)
            return n;
        jumpTable();
        switch (step2)
        {
        case 0:
        case 1:
        case 4:
        case 6:
        case 7:
        case 8:
        case 10:
        case 13:
        case 15:
        case 18:
            return n;
        case 2:
            return 250;
        case 3:
            return 251;
        case 5:
            return 255;
        case 9:
            return 264;
        case 12:
            return 270;
        case 14:
        {
            int message = w.saveMenu.message;
            if (uint32_t(message) >= 13)
                return n;
            jumpTable();
            switch (message)
            {
            case 0:
            case 3:
            case 4:
            case 5:
                return n;
            case 1:
                return 253;
            case 2:
                return 283;
            case 6:
                return 257;
            case 7:
                return 282;
            case 8:
                return 266;
            case 9:
                return 274;
            case 10:
                return 279;
            case 11:
                return 256;
            default:
                return 273;
            }
        }
        case 16:
            return 280;
        case 17:
            return 267;
        case 19:
            return 299;
        case 20:
            return 290;
        case 21:
            return 292;
        case 22:
            return 298;
        case 23:
        case 24:
            return 0;
        default:
            return 262;
        }
    }

    // SaveMenuEffectFadeOut(): a leaf (no calls).
    DC_FUNCTION(0x222910, "SaveMenuEffectFadeOut__Fv", int, SaveMenuEffectFadeOut, ())
    {
        if (world().saveMenu.step == 1)
            return 1;
        return 0;
    }

    // GetSaveBoardAlphaInfo(int, int, int &, int &, int): a leaf (no calls).
    DC_FUNCTION(0x222940, "GetSaveBoardAlphaInfo__FiiRiRii", void, GetSaveBoardAlphaInfo, (int a0, int a1, int a2, int a3, int a4))
    {
        if (a0 < 0)
            *Pointer<uint32_t>(a2) = 0;
        else if (a0 >= 0 && a0 < 129)
            *Pointer<uint32_t>(a2) = (a0 * a4) >> 7;
        else if (a0 >= 129 && a0 < 321)
            *Pointer<uint32_t>(a2) = int64_t(uint64_t(a4) << 39) >> 39;
        else if (a0 >= 321 && a0 < 449)
            *Pointer<uint32_t>(a2) = ((448 - a0) * a4) >> 7;
        else
            *Pointer<uint32_t>(a2) = 0;
        int n = a0 + a1;
        if (n < 0)
        {
            *Pointer<uint32_t>(a3) = 0;
            return;
        }
        if (n >= 0 && n < 129)
        {
            *Pointer<uint32_t>(a3) = (n * a4) >> 7;
            return;
        }
        if (n >= 129 && n < 321)
        {
            *Pointer<uint32_t>(a3) = int64_t(uint64_t(a4) << 39) >> 39;
            return;
        }
        if (n >= 321 && n < 449)
        {
            *Pointer<uint32_t>(a3) = ((448 - n) * a4) >> 7;
            return;
        }
        *Pointer<uint32_t>(a3) = 0;
    }
}
