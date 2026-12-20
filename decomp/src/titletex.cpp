// The title overlay's texture animations. setTexAnime (0x1DBB8A0, through MoveImageTest) and setTexAnim
// (0x1DC3AD0, through MGMoveImage) copy a 64-pixel-wide band of one texture (its frame times 64 down) into another
// every frame; setCloudTexScroll (0x1DB8550, through MoveImageTest) scrolls the cloud texture by copying it in two
// bands. All work from the textures' GS base pointers: the port runs both copies natively (runtime/dc_native.cpp maps
// each base to its native texture record and copies there; no GS). Each also holds a VIF1 packet's build (sceVif1Pk*)
// that its first jump skips and that the port retires (reaching one throws): kept only for the resumes. Their phases
// and positions left guest RAM for the native world (world.h: titleTexAnime..., titleTexAnim..., cloudScroll...).
#include "dc/decomp/ps2float.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"
#include "dc/decomp/world.h"

#include "bozo/recomp.h"

#include <cstdint>
#include <initializer_list>
#include <utility>

namespace dc::game
{
    using namespace decomp;

    namespace
    {
        constexpr uint32_t kTextures = 0x1c75870, kGetTexture = 0x1312d0, kFptosi = 0x1110b0;

        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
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
        // GetTexture(&0x1C75870, name, -1).
        bool texture(const Call &call, uint32_t name, uint32_t site)
        {
            auto &r = call.ctx->r;
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = sx(kTextures);
            r[2].ud[0] = 0x1de0000;
            r[5].ud[0] = sx(name);
            r[6].ud[0] = sx(0xffffffff);
            return call.callGuest(8, kGetTexture, site);
        }
        // A TEX0's base (its low 14 bits, from lw into t) and width (6 bits from bit 14, from ld into u), as the
        // original takes them.
        void tex0(const Call &call, uint32_t tex, int t, int u, int base, int width)
        {
            auto &r = call.ctx->r;
            r[t].ud[0] = sx(word(call, tex + 0x28));
            r[base].ud[0] = r[t].ud[0] & 0x3fff;
            r[u].ud[0] = *Ptr<uint64_t>{call.ram, tex + 0x28};
            r[u].ud[0] = r[u].ud[0] >> 14;
            r[u].ud[0] = r[u].ud[0] & 0x3f;
            r[width].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(r[u].ud[0] << 32) >> 32);
        }
        // The never-run packet: sceVif1PkCnt, OpenDirectCode, OpenGifTag (the tag from `tag`), AddGsAD(0x3F, 0),
        // CloseGifTag, CloseDirectCode; the sites after each call. Returns true when the call left.
        bool deadPacket(const Call &call, uint32_t tag, const uint32_t (&sites)[6], uint32_t from)
        {
            auto &r = call.ctx->r;
            uint32_t step = 0; // resumed after a call: the step after it
            for (uint32_t i = 0; i < 6; ++i)
                if (from == sites[i])
                    step = i + 1;
            for (; step < 6; ++step)
            {
                switch (step)
                {
                case 0:
                    if (call.callGuest(8, 0x120c80, sites[0])) // sceVif1PkCnt
                        return true;
                    break;
                case 1:
                    r[4].ud[0] = sx(gpWord(call, -0x742c));
                    r[5] = r[0];
                    if (call.callGuest(8, 0x120e38, sites[1])) // sceVif1PkOpenDirectCode
                        return true;
                    break;
                case 2:
                    if (tag == 0x1c752c0)
                        r[2].ud[0] = 0x1c70000;
                    r[2].ud[0] = sx(tag);
                    r[4].ud[0] = sx(gpWord(call, -0x742c));
                    load128(call, 5, r[2].uw[0]);
                    if (call.callGuest(8, 0x120ec0, sites[2])) // sceVif1PkOpenGifTag
                        return true;
                    break;
                case 3:
                    r[4].ud[0] = sx(gpWord(call, -0x742c));
                    r[5].ud[0] = 0x3f;
                    r[6] = r[0];
                    if (call.callGuest(8, 0x121028, sites[3])) // sceVif1PkAddGsAD
                        return true;
                    break;
                case 4:
                    r[4].ud[0] = sx(gpWord(call, -0x742c));
                    if (call.callGuest(8, 0x120ed8, sites[4])) // sceVif1PkCloseGifTag
                        return true;
                    break;
                case 5:
                    r[4].ud[0] = sx(gpWord(call, -0x742c));
                    if (call.callGuest(8, 0x120e90, sites[5])) // sceVif1PkCloseDirectCode
                        return true;
                    break;
                }
            }
            return false;
        }
    }

    // void setTexAnime(): textures 0x1DDEB68 (destination) and 0x1DDEB70 (source); the band at the phase (from 0, up
    // by 0.5 a frame, back to 0 past 7) moved by MoveImageTest(0, dst base, dst width, 0, rect, src base, src width,
    // 0) with rect (0, 64 * (int)phase, 64, 64) at sp + 0x80. The dead packet's tag at sp + 0x70 (from 0x1DD77B0).
    DC_OVERLAY_ROUTINE(title, 0x1dbb8a0, "setTexAnime__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {19, 0x50}, {18, 0x40}, {17, 0x30},
                                                                    {16, 0x20}};
        static constexpr uint32_t kDead[6] = {0x1dbb8dc, 0x1dbb8ec, 0x1dbb900, 0x1dbb914, 0x1dbb920, 0x1dbb92c};
        switch (call.from)
        {
        case 0x1dbb8dc: case 0x1dbb8ec: case 0x1dbb900: case 0x1dbb914: case 0x1dbb920: case 0x1dbb92c:
            goto dead;
        case 0x1dbb938: goto terminated;
        case 0x1dbb954: goto first;
        case 0x1dbb974: goto second;
        case 0x1dbb9e8: goto band;
        case 0x1dbba34: goto moved;
        default: break;
        }
        call.open(0x90, saves);
        r[2].ud[0] = 0x1dd0000;
        r[2].ud[0] = sx(0x1dd77b0);
        r[3].ud[0] = sx(call.sp() + 0x70);
        load128(call, 2, r[2].uw[0]);
        store128(call, r[3].uw[0], 2);
        goto live;
    dead:
        // Never run: the packet (its tag from sp + 0x70), then sceVif1PkTerminate.
        if (deadPacket(call, call.sp() + 0x70, kDead, call.from))
            return;
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        if (call.callGuest(8, 0x120c28, 0x1dbb938)) // sceVif1PkTerminate
            return;
    terminated:
    live:
        if (texture(call, 0x1ddeb68, 0x1dbb954))
            return;
    first:
        r[17] = r[2];
        if (texture(call, 0x1ddeb70, 0x1dbb974))
            return;
    second:
        if (r[17].ud[0] == 0 || r[2].ud[0] == 0)
            goto out;
        tex0(call, r[17].uw[0], 3, 3, 16, 17);
        tex0(call, r[2].uw[0], 3, 2, 18, 19);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(w.titleTexAnimeStarted)));
        if (r[2].ud[0] == 0)
        {
            w.titleTexAnimePhase = 0;
            r[2].ud[0] = 1;
            w.titleTexAnimeStarted = 1;
        }
        f[12] = w.titleTexAnimePhase;
        if (call.callGuest(8, kFptosi, 0x1dbb9e8))
            return;
    band:
        r[2].ud[0] = sx(r[2].uw[0] << 6);
        word(call, call.sp() + 0x80) = 0;
        word(call, call.sp() + 0x84) = r[2].uw[0];
        r[2].ud[0] = 0x40;
        word(call, call.sp() + 0x88) = 0x40;
        word(call, call.sp() + 0x8c) = 0x40;
        for (uint32_t i = 0; i < 3; ++i)
            *Ptr<uint64_t>{call.ram, call.sp() + 8 * i} = 0;
        r[4].ud[0] = 0;
        r[5] = r[18];
        r[6] = r[19];
        r[7] = r[0];
        r[8].ud[0] = sx(call.sp() + 0x80);
        r[9] = r[16];
        r[10] = r[17];
        r[11] = r[0];
        if (call.callGuest(8, 0x140660, 0x1dbba34)) // MoveImageTest
            return;
    moved:
        f[1] = w.titleTexAnimePhase;
        r[3].ud[0] = 0x3f000000;
        f[0] = 0x3f000000; // 0.5
        f[1] = bozo::fadd(call.ctx, f[1], f[0]);
        w.titleTexAnimePhase = f[1];
        r[3].ud[0] = 0x40e00000;
        f[0] = 0x40e00000; // 7
        call.leaveCondition(bozo::ps2f::le(f[1], f[0]));
        if (!bozo::ps2f::le(f[1], f[0]))
            w.titleTexAnimePhase = 0;
    out:
        call.close(0x90, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dbb8a0, 0x1dbb8dc, 0x1dbb8ec, 0x1dbb900, 0x1dbb914, 0x1dbb920, 0x1dbb92c, 0x1dbb938,
                       0x1dbb954, 0x1dbb974, 0x1dbb9e8, 0x1dbba34);

    // void setTexAnim(): the phase (up by gp - 0x7D64's while under 7, else back to 0) as an int is the frame;
    // textures 0x1DDF9E8 and 0x1DDF9F0; MGMoveImage(dst TEX0, rect (0, 64 * frame, 64, 64) at sp + 0x20, src TEX0,
    // 0, 0, 0). Two dead packets (their tag from 0x1C752C0), one before and one after.
    DC_OVERLAY_ROUTINE(title, 0x1dc3ad0, "setTexAnim__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        static constexpr uint32_t kDead1[6] = {0x1dc3aec, 0x1dc3afc, 0x1dc3b14, 0x1dc3b28, 0x1dc3b34, 0x1dc3b40};
        static constexpr uint32_t kDead2[6] = {0x1dc3c28, 0x1dc3c38, 0x1dc3c50, 0x1dc3c64, 0x1dc3c70, 0x1dc3c7c};
        switch (call.from)
        {
        case 0x1dc3aec: case 0x1dc3afc: case 0x1dc3b14: case 0x1dc3b28: case 0x1dc3b34:
            goto dead1;
        case 0x1dc3b40: goto live;
        case 0x1dc3b84: goto frame;
        case 0x1dc3ba4: goto first;
        case 0x1dc3bc4: goto second;
        case 0x1dc3c18: goto out;
        case 0x1dc3c28: case 0x1dc3c38: case 0x1dc3c50: case 0x1dc3c64: case 0x1dc3c70:
            goto dead2;
        case 0x1dc3c7c: goto out;
        default: break;
        }
        call.open(0x30, saves);
        goto live;
    dead1:
        // Never run: the packet before.
        if (deadPacket(call, 0x1c752c0, kDead1, call.from))
            return;
    live:
        f[1] = w.titleTexAnimPhase;
        r[2].ud[0] = 0x40e00000;
        f[0] = 0x40e00000; // 7
        call.leaveCondition(bozo::ps2f::lt(f[1], f[0]));
        if (bozo::ps2f::lt(f[1], f[0]))
        {
            f[0] = gpWord(call, -0x7d64);
            f[0] = bozo::fadd(call.ctx, f[1], f[0]);
            w.titleTexAnimPhase = f[0];
        }
        else
            w.titleTexAnimPhase = 0;
        f[12] = w.titleTexAnimPhase;
        if (call.callGuest(8, kFptosi, 0x1dc3b84))
            return;
    frame:
        w.titleTexAnimFrame = r[2].uw[0];
        if (texture(call, 0x1ddf9e8, 0x1dc3ba4))
            return;
    first:
        r[16] = r[2];
        if (texture(call, 0x1ddf9f0, 0x1dc3bc4))
            return;
    second:
        if (r[16].ud[0] == 0 || r[2].ud[0] == 0)
            goto out;
        r[3].ud[0] = sx(w.titleTexAnimFrame);
        r[3].ud[0] = sx(r[3].uw[0] << 6);
        word(call, call.sp() + 0x20) = 0;
        word(call, call.sp() + 0x24) = r[3].uw[0];
        r[3].ud[0] = 0x40;
        word(call, call.sp() + 0x28) = 0x40;
        word(call, call.sp() + 0x2c) = 0x40;
        r[4].ud[0] = sx(r[16].uw[0] + 0x28);
        r[6].ud[0] = sx(r[2].uw[0] + 0x28);
        r[5].ud[0] = sx(call.sp() + 0x20);
        r[7] = r[0];
        r[8] = r[0];
        r[9] = r[0];
        if (call.callGuest(8, 0x12f210, 0x1dc3c18)) // MGMoveImage
            return;
        goto out;
    dead2:
        // Never run: the packet after.
        if (deadPacket(call, 0x1c752c0, kDead2, call.from))
            return;
    out:
        call.close(0x30, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dc3ad0, 0x1dc3aec, 0x1dc3afc, 0x1dc3b14, 0x1dc3b28, 0x1dc3b34, 0x1dc3b40, 0x1dc3b84,
                       0x1dc3ba4, 0x1dc3bc4, 0x1dc3c18, 0x1dc3c28, 0x1dc3c38, 0x1dc3c50, 0x1dc3c64, 0x1dc3c70,
                       0x1dc3c7c);
    // void setCloudTexScroll(): the cloud texture's scroll: the position runs down from 126 by 0.5 a frame (back to
    // 126 at 0); as an int it splits 0x1DDDF98's 128-line texture into the two bands moved into 0x1DDDF90's by
    // MoveImageTest (from the GS base pointers, which the port maps to its texture records): lines from the
    // position on to the top, then (when it is not 0) the lines above it to the bottom. The dead packet's tag at sp
    // + 0x70 (from 0x1DD67D0).
    DC_OVERLAY_ROUTINE(title, 0x1db8550, "setCloudTexScroll__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {19, 0x50}, {18, 0x40}, {17, 0x30},
                                                                    {16, 0x20}};
        static constexpr uint32_t kDead[6] = {0x1db85bc, 0x1db85cc, 0x1db85e0, 0x1db85f4, 0x1db8600, 0x1db860c};
        // MoveImageTest(0, dst base, dst width, 0, rect, src base, src width, 0) with the three stack words.
        const auto move = [&](uint32_t rect, uint64_t second, uint32_t site) {
            *Ptr<uint64_t>{call.ram, call.sp()} = 0;
            *Ptr<uint64_t>{call.ram, call.sp() + 8} = second;
            *Ptr<uint64_t>{call.ram, call.sp() + 0x10} = 0;
            r[4].ud[0] = 0;
            r[5] = r[18];
            r[6] = r[19];
            r[7] = {};
            r[8].ud[0] = sx(call.sp() + rect);
            r[9] = r[17];
            r[10] = r[16];
            r[11] = {};
            return call.callGuest(8, 0x140660, site); // MoveImageTest
        };
        switch (call.from)
        {
        case 0x1db85bc: case 0x1db85cc: case 0x1db85e0: case 0x1db85f4: case 0x1db8600: case 0x1db860c:
            goto dead;
        case 0x1db8618: goto live;
        case 0x1db8664: goto position;
        case 0x1db8684: goto first;
        case 0x1db86a4: goto second;
        case 0x1db874c: goto moved;
        case 0x1db87a4: goto out;
        default: break;
        }
        call.open(0xa0, saves);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(w.cloudScrollLineStarted)));
        if (r[2].ud[0] == 0)
        {
            w.cloudScrollLine = 0;
            r[2].ud[0] = 1;
            w.cloudScrollLineStarted = 1;
        }
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(w.cloudScrollStarted)));
        if (r[2].ud[0] == 0)
        {
            w.cloudScroll = 0;
            r[2].ud[0] = 1;
            w.cloudScrollStarted = 1;
        }
        r[2].ud[0] = 0x1dd0000;
        r[2].ud[0] = sx(0x1dd67d0);
        r[3].ud[0] = sx(call.sp() + 0x70);
        load128(call, 2, r[2].uw[0]);
        store128(call, r[3].uw[0], 2);
        goto live;
    dead:
        // Never run: the packet (its tag from sp + 0x70), then sceVif1PkTerminate.
        if (deadPacket(call, call.sp() + 0x70, kDead, call.from))
            return;
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        if (call.callGuest(8, 0x120c28, 0x1db8618)) // sceVif1PkTerminate
            return;
    live:
        f[1] = w.cloudScroll;
        f[0] = 0;
        call.leaveCondition(bozo::ps2f::le(f[1], f[0]));
        if (bozo::ps2f::le(f[1], f[0]))
        {
            r[2].ud[0] = 0x42fc0000;
            w.cloudScroll = 0x42fc0000; // 126
        }
        else
        {
            r[2].ud[0] = 0x3f000000;
            f[0] = 0x3f000000; // 0.5
            f[0] = bozo::fsub(call.ctx, f[1], f[0]);
            w.cloudScroll = f[0];
        }
        f[12] = w.cloudScroll;
        if (call.callGuest(8, kFptosi, 0x1db8664))
            return;
    position:
        w.cloudScrollLine = r[2].uw[0];
        if (texture(call, 0x1dddf90, 0x1db8684))
            return;
    first:
        r[16] = r[2];
        if (texture(call, 0x1dddf98, 0x1db86a4))
            return;
    second:
        if (r[16].ud[0] == 0 || r[2].ud[0] == 0)
            goto out;
        r[3].ud[0] = sx(word(call, r[16].uw[0] + 0x28));
        r[17].ud[0] = r[3].ud[0] & 0x3fff;
        r[3].ud[0] = sx(word(call, r[2].uw[0] + 0x28));
        r[18].ud[0] = r[3].ud[0] & 0x3fff;
        for (const auto [tex, width] : {std::pair{16, 16}, {2, 19}})
        {
            r[3].ud[0] = *Ptr<uint64_t>{call.ram, r[tex].uw[0] + 0x28};
            r[3].ud[0] = r[3].ud[0] >> 14;
            r[3].ud[0] = r[3].ud[0] & 0x3f;
            r[width].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(r[3].ud[0] << 32) >> 32);
        }
        r[4].ud[0] = sx(w.cloudScrollLine);
        r[3].ud[0] = 0x80;
        if (r[4].ud[0] == r[3].ud[0])
            goto moved;
        r[2].ud[0] = sx(r[3].uw[0] - r[4].uw[0]);
        word(call, call.sp() + 0x80) = 0;
        word(call, call.sp() + 0x84) = r[4].uw[0];
        word(call, call.sp() + 0x88) = 0x80;
        word(call, call.sp() + 0x8c) = r[2].uw[0];
        if (move(0x80, 0, 0x1db874c))
            return;
    moved:
        r[3].ud[0] = sx(w.cloudScrollLine);
        if (r[3].ud[0] == 0)
            goto out;
        word(call, call.sp() + 0x90) = 0;
        word(call, call.sp() + 0x94) = 0;
        r[2].ud[0] = 0x80;
        word(call, call.sp() + 0x98) = 0x80;
        word(call, call.sp() + 0x9c) = r[3].uw[0];
        r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
        if (move(0x90, r[2].ud[0], 0x1db87a4))
            return;
    out:
        call.close(0xa0, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1db8550, 0x1db85bc, 0x1db85cc, 0x1db85e0, 0x1db85f4, 0x1db8600, 0x1db860c, 0x1db8618,
                       0x1db8664, 0x1db8684, 0x1db86a4, 0x1db874c, 0x1db87a4);

    // FaceChange(int): it calls sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag, sceVif1PkAddGsAD,
    // sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode, CTextureManager::GetTexture, MoveImageTest and others.
    DC_OVERLAY_ROUTINE(title, 0x1dbba90, "FaceChange__Fi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {22, 0x80}, {21, 0x70}, {20, 0x60},
                                                                    {19, 0x50}, {18, 0x40}, {17, 0x30}, {16, 0x20}};
        switch (call.from)
        {
        case 0x1dbbac8: goto L1dbbac8;
        case 0x1dbbad8: goto L1dbbad8;
        case 0x1dbbaf0: goto L1dbbaf0;
        case 0x1dbbb04: goto L1dbbb04;
        case 0x1dbbb10: goto L1dbbb10;
        case 0x1dbbb1c: goto L1dbbb1c;
        case 0x1dbbb5c: goto L1dbbb5c;
        case 0x1dbbb84: goto L1dbbb84;
        case 0x1dbbc98: goto L1dbbc98;
        case 0x1dbbcf8: goto L1dbbcf8;
        case 0x1dbbd1c: goto L1dbbd1c;
        case 0x1dbbe10: goto L1dbbe10;
        case 0x1dbbe20: goto L1dbbe20;
        case 0x1dbbe30: goto L1dbbe30;
        case 0x1dbbe48: goto L1dbbe48;
        case 0x1dbbe5c: goto L1dbbe5c;
        case 0x1dbbe68: goto L1dbbe68;
        case 0x1dbbe74: goto L1dbbe74;
        default: break;
        }
        call.open(0xc0, saves);
        r[20] = r[4];
        goto L1dbbb1c;
        if (call.callGuest(8, 0x120c80, 0x1dbbac8)) // sceVif1PkCnt
            return;
    L1dbbac8:
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        r[5] = {};
        if (call.callGuest(8, 0x120e38, 0x1dbbad8)) // sceVif1PkOpenDirectCode
            return;
    L1dbbad8:
        r[2].ud[0] = 0x1c70000;
        r[2].ud[0] = 0x1c752c0;
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        lq(call.ram, r[2].uw[0], &r[5]);
        if (call.callGuest(8, 0x120ec0, 0x1dbbaf0)) // sceVif1PkOpenGifTag
            return;
    L1dbbaf0:
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        r[5].ud[0] = 0x3f;
        r[6] = {};
        if (call.callGuest(8, 0x121028, 0x1dbbb04)) // sceVif1PkAddGsAD
            return;
    L1dbbb04:
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        if (call.callGuest(8, 0x120ed8, 0x1dbbb10)) // sceVif1PkCloseGifTag
            return;
    L1dbbb10:
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        if (call.callGuest(8, 0x120e90, 0x1dbbb1c)) // sceVif1PkCloseDirectCode
            return;
    L1dbbb1c:
        r[3].ud[0] = sx(r[20].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[20].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 1);
        r[3].ud[0] = sx(r[3].uw[0] + r[20].uw[0]);
        r[19].ud[0] = sx(r[3].uw[0] << 2);
        r[3].ud[0] = 0x1dd0000;
        r[3].ud[0] = 0x1dd77c0;
        r[3].ud[0] = sx(r[3].uw[0] + r[19].uw[0]);
        r[5].ud[0] = sx(word(call, r[3].uw[0]));
        if (r[5].ud[0] != 0)
        {
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[6].ud[0] = sx(0xffffffff);
            if (call.callGuest(8, 0x1312d0, 0x1dbbb5c)) // CTextureManager::GetTexture
                return;
        L1dbbb5c:
            r[18] = r[2];
            r[2].ud[0] = 0x1dd0000;
            r[2].ud[0] = 0x1dd77c4;
            r[3].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[5].ud[0] = sx(word(call, r[3].uw[0]));
            r[6].ud[0] = sx(0xffffffff);
            if (call.callGuest(8, 0x1312d0, 0x1dbbb84)) // CTextureManager::GetTexture
                return;
        L1dbbb84:
            if (r[18].ud[0] != 0)
            {
                if (r[2].ud[0] != 0)
                    goto L1dbbb9c;
            }
            goto L1dbbe74;
        L1dbbb9c:
            r[3].ud[0] = sx(word(call, r[2].uw[0] + 0x28));
            r[22].ud[0] = r[3].ud[0] & 0x3fff;
            r[3].ud[0] = sx(word(call, r[18].uw[0] + 0x28));
            r[16].ud[0] = r[3].ud[0] & 0x3fff;
            r[2].ud[0] = dword(call, r[2].uw[0] + 0x28);
            r[2].ud[0] = r[2].ud[0] >> 14;
            r[2].ud[0] = r[2].ud[0] & 0x3f;
            r[17].ud[0] = r[2].ud[0] << 32;
            r[17].ud[0] = static_cast<uint64_t>(sd(r[17].ud[0]) >> 32);
            r[2].ud[0] = dword(call, r[18].uw[0] + 0x28);
            r[2].ud[0] = r[2].ud[0] >> 14;
            r[2].ud[0] = r[2].ud[0] & 0x3f;
            r[18].ud[0] = r[2].ud[0] << 32;
            r[18].ud[0] = static_cast<uint64_t>(sd(r[18].ud[0]) >> 32);
            r[2].ud[0] = sx(r[20].uw[0] << 1);
            r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
            r[20].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = 0x1de0000;
            r[2].ud[0] = 0x1de1b44;
            r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
            r[3].ud[0] = sx(word(call, r[2].uw[0]));
            r[2].ud[0] = 0x1dd0000;
            r[2].ud[0] = 0x1dd77d8;
            r[4].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
            word(call, r[4].uw[0]) = r[3].uw[0];
            r[2].ud[0] = 0x1dd0000;
            r[2].ud[0] = 0x1dd77cc;
            r[2].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
            r[5].ud[0] = sx(word(call, r[2].uw[0]));
            r[2].ud[0] = 0x1dd0000;
            r[2].ud[0] = 0x1dd77e0;
            r[21].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
            r[3].ud[0] = sx(word(call, r[21].uw[0]));
            r[2].ud[0] = sx(word(call, r[4].uw[0]));
            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
            r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[5].uw[0], r[2].uw[0]);
            r[2].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
            word(call, call.sp() + 0xa0) = 0;
            word(call, call.sp() + 0xa4) = r[2].uw[0];
            r[2].ud[0] = 0x80;
            word(call, call.sp() + 0xa8) = r[2].uw[0];
            word(call, call.sp() + 0xac) = r[5].uw[0];
            dword(call, call.sp()) = 0;
            r[3].ud[0] = sx(r[2].uw[0] - r[5].uw[0]);
            r[2].ud[0] = 0x1dd0000;
            r[2].ud[0] = 0x1dd77c8;
            r[2].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
            r[2].ud[0] = sx(word(call, r[2].uw[0]));
            r[2].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
            dword(call, call.sp() + 0x8) = r[2].ud[0];
            dword(call, call.sp() + 0x10) = 0;
            r[4].ud[0] = 0;
            r[5] = r[22];
            r[6] = r[17];
            r[7].ud[0] = 0x13;
            r[8].ud[0] = sx(call.sp() + 0xa0);
            r[9] = r[16];
            r[10] = r[18];
            r[11] = r[7];
            if (call.callGuest(8, 0x140660, 0x1dbbc98)) // MoveImageTest
                return;
        L1dbbc98:
            r[2].ud[0] = 0x1de0000;
            r[2].ud[0] = 0x1de1b50;
            r[3].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
            f[0] = word(call, r[3].uw[0]);
            r[1].ud[0] = 0x1de0000;
            f[1] = opScript(call.ram).motionSpeed;
            {
                const bool c = bozo::ps2f::lt(f[0], f[1]);
                call.leaveCondition(c);
                if (c)
                    goto L1dbbd4c;
            }
            f[0] = bozo::fsub(call.ctx, f[0], f[1]);
            word(call, r[3].uw[0]) = f[0];
            r[2].ud[0] = 0x1de0000;
            r[2].ud[0] = 0x1de1b54;
            r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
            r[2].ud[0] = byte(call, r[2].uw[0]);
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = 0x42c80000;
                f[1] = r[2].uw[0];
                f[0] = word(call, r[3].uw[0]);
                f[12] = bozo::fmul(call.ctx, f[1], f[0]);
                if (call.callGuest(8, 0x1110b0, 0x1dbbcf8)) // fptosi
                    return;
            L1dbbcf8:
                r[3].ud[0] = 6;
                bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
                r[2].ud[0] = call.ctx->hi;
                if (r[2].ud[0] == 0)
                {
                    if (call.callGuest(8, 0x1046f8, 0x1dbbd1c)) // rand
                        return;
                L1dbbd1c:
                    r[3].ud[0] = r[2].ud[0] & 0x3;
                    if (sd(r[2].ud[0]) < 0)
                    {
                        if (r[3].ud[0] != 0)
                        {
                            r[3].ud[0] = sx(r[3].uw[0] - 0x4);
                        }
                    }
                    r[2].ud[0] = 0x1de0000;
                    r[2].ud[0] = 0x1de1b4c;
                    r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
                    word(call, r[2].uw[0]) = r[3].uw[0];
                    goto L1dbbd6c;
                L1dbbd4c:
                    r[2].ud[0] = 0x1de0000;
                    r[2].ud[0] = 0x1de1b4c;
                    r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
                    word(call, r[2].uw[0]) = 0;
                    r[2].ud[0] = 0x1de0000;
                    r[2].ud[0] = 0x1de1b54;
                    r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
                    byte(call, r[2].uw[0]) = static_cast<uint8_t>(0);
                }
            }
        L1dbbd6c:
            r[2].ud[0] = 0x1de0000;
            r[2].ud[0] = 0x1de1b4c;
            r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
            r[3].ud[0] = sx(word(call, r[2].uw[0]));
            r[2].ud[0] = 0x1dd0000;
            r[2].ud[0] = 0x1dd77dc;
            r[4].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
            word(call, r[4].uw[0]) = r[3].uw[0];
            r[2].ud[0] = 0x1dd0000;
            r[2].ud[0] = 0x1dd77d4;
            r[2].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
            r[5].ud[0] = sx(word(call, r[2].uw[0]));
            r[2].ud[0] = sx(word(call, r[4].uw[0]));
            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
            r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[5].uw[0], r[2].uw[0]);
            r[2].ud[0] = sx(word(call, r[21].uw[0]));
            r[3].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
            r[2].ud[0] = 0x80;
            word(call, call.sp() + 0xb0) = r[2].uw[0];
            word(call, call.sp() + 0xb4) = r[3].uw[0];
            word(call, call.sp() + 0xb8) = r[2].uw[0];
            word(call, call.sp() + 0xbc) = r[5].uw[0];
            dword(call, call.sp()) = 0;
            r[3].ud[0] = sx(r[2].uw[0] - r[5].uw[0]);
            r[2].ud[0] = 0x1dd0000;
            r[2].ud[0] = 0x1dd77d0;
            r[2].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
            r[2].ud[0] = sx(word(call, r[2].uw[0]));
            r[2].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
            dword(call, call.sp() + 0x8) = r[2].ud[0];
            dword(call, call.sp() + 0x10) = 0;
            r[4].ud[0] = 0;
            r[5] = r[22];
            r[6] = r[17];
            r[7].ud[0] = 0x13;
            r[8].ud[0] = sx(call.sp() + 0xb0);
            r[9] = r[16];
            r[10] = r[18];
            r[11] = r[7];
            if (call.callGuest(8, 0x140660, 0x1dbbe10)) // MoveImageTest
                return;
        L1dbbe10:
            goto L1dbbe74;
            if (call.callGuest(8, 0x120c80, 0x1dbbe20)) // sceVif1PkCnt
                return;
        L1dbbe20:
            r[4].ud[0] = sx(gpWord(call, -0x742c));
            r[5] = {};
            if (call.callGuest(8, 0x120e38, 0x1dbbe30)) // sceVif1PkOpenDirectCode
                return;
        L1dbbe30:
            r[2].ud[0] = 0x1c70000;
            r[2].ud[0] = 0x1c752c0;
            r[4].ud[0] = sx(gpWord(call, -0x742c));
            lq(call.ram, r[2].uw[0], &r[5]);
            if (call.callGuest(8, 0x120ec0, 0x1dbbe48)) // sceVif1PkOpenGifTag
                return;
        L1dbbe48:
            r[4].ud[0] = sx(gpWord(call, -0x742c));
            r[5].ud[0] = 0x3f;
            r[6] = {};
            if (call.callGuest(8, 0x121028, 0x1dbbe5c)) // sceVif1PkAddGsAD
                return;
        L1dbbe5c:
            r[4].ud[0] = sx(gpWord(call, -0x742c));
            if (call.callGuest(8, 0x120ed8, 0x1dbbe68)) // sceVif1PkCloseGifTag
                return;
        L1dbbe68:
            r[4].ud[0] = sx(gpWord(call, -0x742c));
            if (call.callGuest(8, 0x120e90, 0x1dbbe74)) // sceVif1PkCloseDirectCode
                return;
        }
    L1dbbe74:
        goto out;
    out:
        call.close(0xc0, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dbba90, 0x1dbbac8, 0x1dbbad8, 0x1dbbaf0, 0x1dbbb04, 0x1dbbb10, 0x1dbbb1c, 0x1dbbb5c,
                              0x1dbbb84, 0x1dbbc98, 0x1dbbcf8, 0x1dbbd1c, 0x1dbbe10, 0x1dbbe20, 0x1dbbe30, 0x1dbbe48,
                              0x1dbbe5c, 0x1dbbe68, 0x1dbbe74);
}
