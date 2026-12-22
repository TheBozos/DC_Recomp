// The title overlay's texture animations. setTexAnime (0x1DBB8A0, through MoveImageTest) and setTexAnim
// (0x1DC3AD0, through MGMoveImage) copy a 64-pixel-wide band of one texture (its frame times 64 down) into another
// every frame; setCloudTexScroll (0x1DB8550, through MoveImageTest) scrolls the cloud texture by copying it in two
// bands. All work from the textures' GS base pointers: the port runs both copies natively (runtime/dc_native.cpp maps
// each base to its native texture record and copies there; no GS). Each also holds a VIF1 packet's build (sceVif1Pk*)
// that its first jump skips and that the port retires (reaching one throws): kept only for the resumes. Their phases
// and positions left guest RAM for the native world (world.h: titleTexAnime..., titleTexAnim..., cloudScroll...).
#include "dc/decomp/ps2float.h"
#include "dc/decomp/functions.h"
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
    DC_OVERLAY_FUNCTION(title, 0x1dbb8a0, "setTexAnime__Fv", void, setTexAnime, ())
    {
        Frame<0x90> frame;
        World &w = world();
        *Pointer<Quad>(frame + 0x70) = *Pointer<Quad>(0x1dd77b0);
        int texture2 = CTextureManager_GetTexture2(kTextures, 0x1ddeb68, -1);
        int texture22 = CTextureManager_GetTexture2(kTextures, 0x1ddeb70, -1);
        if (!texture2)
            return;
        if (!texture22)
            return;
        uint32_t n = texture2;
        int n2 = *Pointer<uint32_t>(n + 40) & 16383;
        int n3 = int(*Pointer<uint64_t>(n + 40) >> 14) & 63;
        uint32_t n4 = texture22;
        int n5 = *Pointer<uint32_t>(n4 + 40) & 16383;
        int n6 = int(*Pointer<uint64_t>(n4 + 40) >> 14) & 63;
        if (!w.titleTexAnimeStarted)
        {
            w.titleTexAnimePhase = 0;
            w.titleTexAnimeStarted = 1;
        }
        int fptosi2 = fptosi(asFloat(w.titleTexAnimePhase));
        Pointer<IntRect>(frame + 0x80)->x = 0;
        Member(IntRect, y, frame + 0x84) = fptosi2 << 6;
        Member(IntRect, w, frame + 0x88) = Float(Float::raw(0x40)).bits;
        Member(IntRect, h, frame + 0x8c) = Float(Float::raw(0x40)).bits;
        for (uint32_t n7 = 0; n7 < 3; n7++)
            *Pointer<uint64_t>(frame + 0 + 8 * n7) = 0;
        MoveImageTest(0, n5, n6, 0, frame + 0x80, n2, n3, 0, *Pointer<uint32_t>(frame + 0), *Pointer<uint32_t>(frame + 0x8), *Pointer<uint32_t>(frame + 0x10));
        Float f = asFloat(w.titleTexAnimePhase) + 0.5f;
        w.titleTexAnimePhase = f.bits;
        if (f <= 7.0f)
            return;
        w.titleTexAnimePhase = 0;
    }

    // void setTexAnim(): the phase (up by gp - 0x7D64's while under 7, else back to 0) as an int is the frame;
    // textures 0x1DDF9E8 and 0x1DDF9F0; MGMoveImage(dst TEX0, rect (0, 64 * frame, 64, 64) at sp + 0x20, src TEX0,
    // 0, 0, 0). Two dead packets (their tag from 0x1C752C0), one before and one after.
    DC_OVERLAY_FUNCTION(title, 0x1dc3ad0, "setTexAnim__Fv", void, setTexAnim_title, ())
    {
        Frame<0x30> frame;
        World &w = world();
        Float titleTexAnimPhase = asFloat(w.titleTexAnimPhase);
        if (titleTexAnimPhase < 7.0f)
            w.titleTexAnimPhase = (titleTexAnimPhase + asFloat(*Pointer<uint32_t>(0x2a1a8c))).bits;
        else
            w.titleTexAnimPhase = 0;
        w.titleTexAnimFrame = fptosi(asFloat(w.titleTexAnimPhase));
        int texture2 = CTextureManager_GetTexture2(kTextures, 0x1ddf9e8, -1);
        int texture22 = CTextureManager_GetTexture2(kTextures, 0x1ddf9f0, -1);
        if (!texture2)
            return;
        if (!texture22)
            return;
        Pointer<IntRect>(frame + 0x20)->x = 0;
        Member(IntRect, y, frame + 0x24) = w.titleTexAnimFrame << 6;
        Member(IntRect, w, frame + 0x28) = Float(Float::raw(0x40)).bits;
        Member(IntRect, h, frame + 0x2c) = Float(Float::raw(0x40)).bits;
        MGMoveImage(texture2 + 40, frame + 0x20, texture22 + 40, 0, 0, 0);
    }
    // void setCloudTexScroll(): the cloud texture's scroll: the position runs down from 126 by 0.5 a frame (back to
    // 126 at 0); as an int it splits 0x1DDDF98's 128-line texture into the two bands moved into 0x1DDDF90's by
    // MoveImageTest (from the GS base pointers, which the port maps to its texture records): lines from the
    // position on to the top, then (when it is not 0) the lines above it to the bottom. The dead packet's tag at sp
    // + 0x70 (from 0x1DD67D0).
    DC_OVERLAY_FUNCTION(title, 0x1db8550, "setCloudTexScroll__Fv", void, setCloudTexScroll, ())
    {
        Frame<0xa0> frame;
        World &w = world();
        if (!w.cloudScrollLineStarted)
        {
            w.cloudScrollLine = 0;
            w.cloudScrollLineStarted = 1;
        }
        if (!w.cloudScrollStarted)
        {
            w.cloudScroll = 0;
            w.cloudScrollStarted = 1;
        }
        *Pointer<Quad>(frame + 0x70) = *Pointer<Quad>(0x1dd67d0);
        Float cloudScroll = asFloat(w.cloudScroll);
        if (cloudScroll <= 0.0f)
            w.cloudScroll = Float(126.0f).bits;
        else
            w.cloudScroll = (cloudScroll - 0.5f).bits;
        w.cloudScrollLine = fptosi(asFloat(w.cloudScroll));
        int texture2 = CTextureManager_GetTexture2(kTextures, 0x1dddf90, -1);
        int texture22 = CTextureManager_GetTexture2(kTextures, 0x1dddf98, -1);
        if (!texture2)
            return;
        if (!texture22)
            return;
        int n = *Pointer<uint32_t>(texture2 + 40) & 16383;
        int n2 = *Pointer<uint32_t>(texture22 + 40) & 16383;
        int n3 = int(*Pointer<uint64_t>(texture2 + 40) >> 14) & 63;
        int n4 = int(*Pointer<uint64_t>(texture22 + 40) >> 14) & 63;
        int cloudScrollLine = w.cloudScrollLine;
        if (cloudScrollLine != 128)
        {
            Pointer<IntRect>(frame + 0x80)->x = 0;
            Member(IntRect, y, frame + 0x84) = cloudScrollLine;
            Member(IntRect, w, frame + 0x88) = Float(Float::raw(0x80)).bits;
            Member(IntRect, h, frame + 0x8c) = 128 - cloudScrollLine;
            *Pointer<uint64_t>(frame + 0) = 0;
            *Pointer<uint64_t>(frame + 0x8) = 0;
            *Pointer<uint64_t>(frame + 0x10) = 0;
            MoveImageTest(0, n2, n4, 0, frame + 0x80, n, n3, 0, *Pointer<uint32_t>(frame + 0), *Pointer<uint32_t>(frame + 0x8), *Pointer<uint32_t>(frame + 0x10));
        }
        int cloudScrollLine2 = w.cloudScrollLine;
        if (!cloudScrollLine2)
            return;
        Pointer<IntRect>(frame + 0x90)->x = 0;
        Member(IntRect, y, frame + 0x94) = 0;
        Member(IntRect, w, frame + 0x98) = Float(Float::raw(0x80)).bits;
        Member(IntRect, h, frame + 0x9c) = cloudScrollLine2;
        *Pointer<uint64_t>(frame + 0) = 0;
        *Pointer<uint64_t>(frame + 0x8) = uint64_t(128 - cloudScrollLine2);
        *Pointer<uint64_t>(frame + 0x10) = 0;
        MoveImageTest(0, n2, n4, 0, frame + 0x90, n, n3, 0, *Pointer<uint32_t>(frame + 0), *Pointer<uint32_t>(frame + 0x8), *Pointer<uint32_t>(frame + 0x10));
    }

    // FaceChange(int): it calls sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag, sceVif1PkAddGsAD,
    // sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode, CTextureManager::GetTexture, MoveImageTest and others.
    DC_OVERLAY_FUNCTION(title, 0x1dbba90, "FaceChange__Fi", void, FaceChange_title, (int a0))
    {
        Frame<0xc0> frame;
        int n = a0 * 44;
        int texIdA = Pointer<Face>(n + 0x1dd77c0)->texIdA;
        if (!texIdA)
            return;
        Pointer<CTexture> texture2(CTextureManager_GetTexture2(0x1c75870, texIdA, -1));
        Pointer<CTexture> texture22(CTextureManager_GetTexture2(0x1c75870, Member(Face, texIdB, uint32_t(n + 0x1dd77c4)), -1));
        if (!texture2)
            return;
        if (!texture22)
            return;
        int n2 = uint32_t(texture22->tex0) & 16383;
        int n3 = uint32_t(texture2->tex0) & 16383;
        int n4 = int(texture22->tex0 >> 14) & 63;
        int n5 = int(texture2->tex0 >> 14) & 63;
        int n6 = a0 * 52;
        int n7 = n + 0x1dd77d8;
        Member(Face, faceIndexA, uint32_t(n7)) = Member(CScriptActor, eyeCell, uint32_t(n6 + 0x1de1b44));
        int cellHeightA = Member(Face, cellHeightA, uint32_t(n + 0x1dd77cc));
        int n8 = n + 0x1dd77e0;
        int baseY = Member(Face, baseY, uint32_t(n8));
        int n9 = cellHeightA * (Member(Face, faceIndexA, uint32_t(n7)) + 1);
        Pointer<IntRect>(frame + 0xa0)->x = 0;
        Member(IntRect, y, frame + 0xa4) = baseY - n9;
        Member(IntRect, w, frame + 0xa8) = Float(Float::raw(0x80)).bits;
        Member(IntRect, h, frame + 0xac) = cellHeightA;
        Pointer<StackArgs>(frame + 0)->arg9 = 0;
        Member(StackArgs, arg10, frame + 0x8) = uint64_t(int(128 - cellHeightA - Member(Face, offsetA, uint32_t(n + 0x1dd77c8))));
        Member(StackArgs, arg11, frame + 0x10) = 0;
        MoveImageTest(0, n2, n4, 19, frame + 0xa0, n3, n5, 19, *Pointer<uint32_t>(frame + 0), *Pointer<uint32_t>(frame + 0x8), *Pointer<uint32_t>(frame + 0x10));
        int n10 = n6 + 0x1de1b50;
        Float talkTime = asFloat(Member(CScriptActor, talkTime, uint32_t(n10)));
        Float motionSpeed = asFloat(opScript().motionSpeed);
        if (talkTime < motionSpeed)
        {
            Member(CScriptActor, mouthCell, uint32_t(n6 + 0x1de1b4c)) = 0;
            Member(CScriptActor, talking, uint32_t(n6 + 0x1de1b54)) = 0;
        }
        else
        {
            Member(CScriptActor, talkTime, uint32_t(n10)) = (talkTime - motionSpeed).bits;
            if (Member(CScriptActor, talking, uint32_t(n6 + 0x1de1b54)) && !(fptosi(100.0f * asFloat(Member(CScriptActor, talkTime, uint32_t(n10)))) % 6))
            {
                int rand2 = rand();
                int i = rand2 & 3;
                if (rand2 < 0 && i)
                    i -= 4;
                Member(CScriptActor, mouthCell, uint32_t(n6 + 0x1de1b4c)) = i;
            }
        }
        int n11 = n + 0x1dd77dc;
        Member(Face, faceIndexB, uint32_t(n11)) = Member(CScriptActor, mouthCell, uint32_t(n6 + 0x1de1b4c));
        int cellHeightB = Member(Face, cellHeightB, uint32_t(n + 0x1dd77d4));
        int n12 = Member(Face, baseY, uint32_t(n8)) - cellHeightB * (Member(Face, faceIndexB, uint32_t(n11)) + 1);
        Pointer<IntRect>(frame + 0xb0)->x = Float(Float::raw(0x80)).bits;
        Member(IntRect, y, frame + 0xb4) = n12;
        Member(IntRect, w, frame + 0xb8) = Float(Float::raw(0x80)).bits;
        Member(IntRect, h, frame + 0xbc) = cellHeightB;
        Pointer<StackArgs>(frame + 0)->arg9 = 0;
        Member(StackArgs, arg10, frame + 0x8) = uint64_t(int(128 - cellHeightB - Member(Face, offsetB, uint32_t(n + 0x1dd77d0))));
        Member(StackArgs, arg11, frame + 0x10) = 0;
        MoveImageTest(0, n2, n4, 19, frame + 0xb0, n3, n5, 19, *Pointer<uint32_t>(frame + 0), *Pointer<uint32_t>(frame + 0x8), *Pointer<uint32_t>(frame + 0x10));
    }
}
