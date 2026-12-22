// The title screen (TitleInit, TitleLoop, TitleDraw): its state left guest RAM for the native world (world.h:
// title...).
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
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
    }

    // void TitleInit(int): the title screen set up: its model, scenes (CSc), state cleared (title...).
    DC_OVERLAY_ROUTINE(title, 0x1dd1ab0, "TitleInit__Fi", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x1dd1ad4: goto L1dd1ad4;
        case 0x1dd1aec: goto L1dd1aec;
        case 0x1dd1b04: goto L1dd1b04;
        case 0x1dd1b1c: goto L1dd1b1c;
        case 0x1dd1b30: goto L1dd1b30;
        case 0x1dd1b60: goto L1dd1b60;
        case 0x1dd1b84: goto L1dd1b84;
        case 0x1dd1ba8: goto L1dd1ba8;
        case 0x1dd1bc8: goto L1dd1bc8;
        case 0x1dd1bdc: goto L1dd1bdc;
        case 0x1dd1bf4: goto L1dd1bf4;
        case 0x1dd1c0c: goto L1dd1c0c;
        case 0x1dd1c28: goto L1dd1c28;
        case 0x1dd1c34: goto L1dd1c34;
        case 0x1dd1c44: goto L1dd1c44;
        case 0x1dd1c7c: goto L1dd1c7c;
        case 0x1dd1c98: goto L1dd1c98;
        case 0x1dd1cac: goto L1dd1cac;
        case 0x1dd1cc0: goto L1dd1cc0;
        case 0x1dd1cd8: goto L1dd1cd8;
        case 0x1dd1ce8: goto L1dd1ce8;
        case 0x1dd1d2c: goto L1dd1d2c;
        case 0x1dd1d48: goto L1dd1d48;
        case 0x1dd1d64: goto L1dd1d64;
        case 0x1dd1d80: goto L1dd1d80;
        case 0x1dd1d9c: goto L1dd1d9c;
        case 0x1dd1db8: goto L1dd1db8;
        case 0x1dd1dd4: goto L1dd1dd4;
        case 0x1dd1df0: goto L1dd1df0;
        case 0x1dd1e0c: goto L1dd1e0c;
        case 0x1dd1e28: goto L1dd1e28;
        case 0x1dd1e40: goto L1dd1e40;
        case 0x1dd1e54: goto L1dd1e54;
        case 0x1dd1e78: goto L1dd1e78;
        case 0x1dd1ea0: goto L1dd1ea0;
        case 0x1dd1efc: goto L1dd1efc;
        case 0x1dd1f24: goto L1dd1f24;
        case 0x1dd1f6c: goto L1dd1f6c;
        case 0x1dd1fd8: goto L1dd1fd8;
        case 0x1dd2058: goto L1dd2058;
        case 0x1dd1f9c: goto L1dd1f9c;
        case 0x1dd2080: goto L1dd2080;
        case 0x1dd2098: goto L1dd2098;
        case 0x1dd20b0: goto L1dd20b0;
        case 0x1dd20c4: goto L1dd20c4;
        case 0x1dd20d8: goto L1dd20d8;
        case 0x1dd20ec: goto L1dd20ec;
        case 0x1dd2100: goto L1dd2100;
        case 0x1dd2114: goto L1dd2114;
        case 0x1dd2154: goto L1dd2154;
        case 0x1dd2164: goto L1dd2164;
        case 0x1dd2174: goto L1dd2174;
        case 0x1dd21a0: goto L1dd21a0;
        case 0x1dd21bc: goto L1dd21bc;
        case 0x1dd21ac: goto L1dd21ac;
        case 0x1dd21e8: goto L1dd21e8;
        case 0x1dd21fc: goto L1dd21fc;
        default: break;
        }
        call.open(0x1a0, saves);
        r[19] = r[4];
        if (call.callGuest(8, 0x125990, 0x1dd1ad4)) // InitializeDataBuffer
            return;
    L1dd1ad4:
        r[2].ud[0] = 0x2b0000;
        r[4].ud[0] = 0x2ab010;
        r[2].ud[0] = 0x30000;
        r[5].ud[0] = r[2].ud[0] | 0xd40;
        if (call.callGuest(8, 0x125a90, 0x1dd1aec)) // SetDataBuffer
            return;
    L1dd1aec:
        r[2].ud[0] = 0x2b0000;
        r[4].ud[0] = 0x2ab020;
        r[2].ud[0] = 0x70000;
        r[5].ud[0] = r[2].ud[0] | 0xa120;
        if (call.callGuest(8, 0x125a90, 0x1dd1b04)) // SetDataBuffer
            return;
    L1dd1b04:
        r[2].ud[0] = 0x2b0000;
        r[4].ud[0] = 0x2ab030;
        r[2].ud[0] = 0x40000;
        r[5].ud[0] = r[2].ud[0] | 0x93e0;
        if (call.callGuest(8, 0x125a90, 0x1dd1b1c)) // SetDataBuffer
            return;
    L1dd1b1c:
        r[4].ud[0] = 0x9c40;
        r[2].ud[0] = 0x40000;
        r[5].ud[0] = r[2].ud[0] | 0x93e0;
        if (call.callGuest(8, 0x125ae0, 0x1dd1b30)) // SetPacketReadBuffer
            return;
    L1dd1b30:
        f[12] = bozo::ps2f::fromInt(0x2eeu);
        f[0] = 0xffff;
        f[14] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = 0x40800000;
        f[13] = r[2].uw[0];
        if (call.callGuest(8, 0x12d6e0, 0x1dd1b60)) // MGSetRenderInfo
            return;
    L1dd1b60:
        f[12] = 0;
        f[14] = f[12];
        f[13] = f[12];
        r[2].ud[0] = 0x1e50000;
        r[4].ud[0] = 0x1e51620;
        r[5] = {};
        if (call.callGuest(8, 0x1242f0, 0x1dd1b84)) // CCamera::SetRef
            return;
    L1dd1b84:
        f[12] = 0;
        f[13] = f[12];
        f[14] = f[12];
        r[2].ud[0] = 0x1e50000;
        r[4].ud[0] = 0x1e51620;
        r[5] = {};
        if (call.callGuest(8, 0x124260, 0x1dd1ba8)) // CCamera::SetPos
            return;
    L1dd1ba8:
        f[12] = 0;
        f[14] = f[12];
        f[13] = f[12];
        r[2].ud[0] = 0x1e50000;
        r[4].ud[0] = 0x1e518f0;
        if (call.callGuest(8, 0x124ae0, 0x1dd1bc8)) // CCameraFollow::SetFollow
            return;
    L1dd1bc8:
        f[12] = 0;
        r[2].ud[0] = 0x1e50000;
        r[4].ud[0] = 0x1e518f0;
        if (call.callGuest(8, 0x124b20, 0x1dd1bdc)) // CCameraFollow::SetAngle
            return;
    L1dd1bdc:
        f[12] = 0x43340000;
        r[2].ud[0] = 0x1e50000;
        r[4].ud[0] = 0x1e518f0;
        if (call.callGuest(8, 0x124b70, 0x1dd1bf4)) // CCameraFollow::SetDistance
            return;
    L1dd1bf4:
        f[12] = 0x40000000;
        r[2].ud[0] = 0x1e50000;
        r[4].ud[0] = 0x1e518f0;
        if (call.callGuest(8, 0x124bb0, 0x1dd1c0c)) // CCameraFollow::SetHeight
            return;
    L1dd1c0c:
        f[13] = 0;
        r[2].ud[0] = 0x43000000;
        f[15] = r[2].uw[0];
        f[12] = f[13];
        f[14] = f[13];
        if (call.callGuest(8, 0x12e090, 0x1dd1c28)) // MGSetBGColor
            return;
    L1dd1c28:
        r[4].ud[0] = 1;
        if (call.callGuest(8, 0x15bc10, 0x1dd1c34)) // setbilinear
            return;
    L1dd1c34:
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddbac0;
        r[4].ud[0] = sx(call.sp() + 0x50);
        r[3].ud[0] = 5;
        for (;;)
        {
        L1dd1c44:
            lq(call.ram, r[5].uw[0], &r[2]);
            r[5].ud[0] = sx(r[5].uw[0] + 0x10);
            r[3].ud[0] = sx(r[3].uw[0] - 0x1);
            sq(call.ram, r[4].uw[0], &r[2]);
            r[4].ud[0] = sx(r[4].uw[0] + 0x10);
            if (sd(r[3].ud[0]) <= 0)
                break;
            if (call.checkpoint(32, 0x1dd1c44))
                return;
        }
        f[2] = word(call, r[5].uw[0]);
        word(call, r[4].uw[0]) = f[2];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = 0x3fe0;
        if (call.callGuest(8, 0x130fc0, 0x1dd1c7c)) // CTextureManager::Initialize
            return;
    L1dd1c7c:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = sx(0xffffffff);
        r[6].ud[0] = sx(call.sp() + 0x50);
        r[7].ud[0] = sx(world().readBuffer);
        if (call.callGuest(8, 0x133d60, 0x1dd1c98)) // CTextureManager::LoadTextureBlock
            return;
    L1dd1c98:
        r[5].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[4].ud[0] = 0x1de0d58;
        if (call.callGuest(8, 0x22bb40, 0x1dd1cac)) // LoadFileMenuData
            return;
    L1dd1cac:
        r[5].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        if (call.callGuest(8, 0x132930, 0x1dd1cc0)) // CTextureManager::EnterFixTextureZ
            return;
    L1dd1cc0:
        r[5].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[4].ud[0] = 0x1de0d70;
        r[6] = {};
        if (call.callGuest(8, 0x13f360, 0x1dd1cd8)) // LoadFile
            return;
    L1dd1cd8:
        r[2].ud[0] = 0x1de0000;
        r[6].ud[0] = 0x1ddbb20;
        r[5].ud[0] = sx(call.sp() + 0xb0);
        r[4].ud[0] = 5;
        for (;;)
        {
        L1dd1ce8:
            lq(call.ram, r[6].uw[0], &r[3]);
            lq(call.ram, (r[6].uw[0] + 0x10), &r[2]);
            r[6].ud[0] = sx(r[6].uw[0] + 0x20);
            r[4].ud[0] = sx(r[4].uw[0] - 0x1);
            sq(call.ram, r[5].uw[0], &r[3]);
            sq(call.ram, (r[5].uw[0] + 0x10), &r[2]);
            r[5].ud[0] = sx(r[5].uw[0] + 0x20);
            if (sd(r[4].ud[0]) <= 0)
                break;
            if (call.checkpoint(32, 0x1dd1ce8))
                return;
        }
        dword(call, r[5].uw[0]) = dword(call, r[6].uw[0]);
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0d88;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dd1d2c)) // GetPackFile
            return;
    L1dd1d2c:
        DC_MEMBER(TitleInitFrame, textures[4].name, call.ram, call.sp() + 0xe0) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0d90;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dd1d48)) // GetPackFile
            return;
    L1dd1d48:
        DC_MEMBER(TitleInitFrame, textures[5].name, call.ram, call.sp() + 0xec) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0da0;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dd1d64)) // GetPackFile
            return;
    L1dd1d64:
        DC_MEMBER(TitleInitFrame, textures[6].name, call.ram, call.sp() + 0xf8) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0db0;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dd1d80)) // GetPackFile
            return;
    L1dd1d80:
        DC_MEMBER(TitleInitFrame, textures[7].name, call.ram, call.sp() + 0x104) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0dc0;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dd1d9c)) // GetPackFile
            return;
    L1dd1d9c:
        DC_MEMBER(TitleInitFrame, textures[8].name, call.ram, call.sp() + 0x110) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0dd0;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dd1db8)) // GetPackFile
            return;
    L1dd1db8:
        DC_MEMBER(TitleInitFrame, textures[9].name, call.ram, call.sp() + 0x11c) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0de0;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dd1dd4)) // GetPackFile
            return;
    L1dd1dd4:
        DC_MEMBER(TitleInitFrame, textures[10].name, call.ram, call.sp() + 0x128) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0df0;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dd1df0)) // GetPackFile
            return;
    L1dd1df0:
        DC_MEMBER(TitleInitFrame, textures[11].name, call.ram, call.sp() + 0x134) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0e00;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dd1e0c)) // GetPackFile
            return;
    L1dd1e0c:
        DC_MEMBER(TitleInitFrame, textures[12].name, call.ram, call.sp() + 0x140) = r[2].uw[0];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = sx(0xffffffff);
        r[6].ud[0] = sx(call.sp() + 0xb0);
        if (call.callGuest(8, 0x133f20, 0x1dd1e28)) // CTextureManager::LoadTextureBlock
            return;
    L1dd1e28:
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0e10;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dd1e40)) // GetPackFile
            return;
    L1dd1e40:
        r[4] = r[2];
        r[5].ud[0] = 2;
        r[6] = {};
        if (call.callGuest(8, 0x1274a0, 0x1dd1e54)) // LoadMDSFile
            return;
    L1dd1e54:
        w.titleModel = r[2].uw[0];
        DC_MEMBER(FVector, x, call.ram, call.sp() + 0x160) = 0;
        DC_MEMBER(FVector, y, call.ram, call.sp() + 0x164) = 0;
        r[2].ud[0] = 0xffffffffc1e00000ull;
        DC_MEMBER(FVector, z, call.ram, call.sp() + 0x168) = r[2].uw[0];
        r[4].ud[0] = sx(w.titleModel);
        r[5].ud[0] = sx(call.sp() + 0x160);
        if (call.callGuest(8, 0x127ee0, 0x1dd1e78)) // CFrame::SetPosition
            return;
    L1dd1e78:
        r[2].ud[0] = 0x1e50000;
        r[4].ud[0] = 0x1e51be0;
        r[5].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[6].ud[0] = 0x1de0e18;
        r[2].ud[0] = 0x2b0000;
        r[7].ud[0] = 0x2ab020;
        r[8] = {};
        if (call.callGuest(8, 0x1397f0, 0x1dd1ea0)) // CCharacter::LoadPackData
            return;
    L1dd1ea0:
        r[1].ud[0] = 0x1e50000;
        titleCloud(call.ram).motionFrame = 0x42c80000;
        f[0] = gpWord(call, -0x7f80);
        r[1].ud[0] = 0x1e50000;
        titleCloud(call.ram).motionSpeed = f[0];
        r[1].ud[0] = 0x1e50000;
        titleCloud(call.ram).stepMotion = 0;
        r[1].ud[0] = 0x1e50000;
        titleCloud(call.ram).lastMotion = 0;
        r[1].ud[0] = 0x1e50000;
        titleCloud(call.ram).word30C = 0;
        r[1].ud[0] = 0x1e50000;
        titleCloud(call.ram).motionNo = 0;
        f[12] = 0;
        f[13] = f[12];
        r[2].ud[0] = 0xffffffffc0a00000ull;
        f[14] = r[2].uw[0];
        r[2].ud[0] = 0x1e50000;
        r[4].ud[0] = 0x1e51be0;
        if (call.callGuest(8, 0x138fb0, 0x1dd1efc)) // CCharacter::SetPosition
            return;
    L1dd1efc:
        r[2].ud[0] = 0x1e50000;
        r[4].ud[0] = 0x1e52d90;
        r[5].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[6].ud[0] = 0x1de0e28;
        r[2].ud[0] = 0x2b0000;
        r[7].ud[0] = 0x2ab020;
        r[8] = {};
        if (call.callGuest(8, 0x1397f0, 0x1dd1f24)) // CCharacter::LoadPackData
            return;
    L1dd1f24:
        r[1].ud[0] = 0x1e50000;
        titleLogo(call.ram).motionFrame = 0x3f800000;
        f[0] = gpWord(call, -0x7f80);
        r[1].ud[0] = 0x1e50000;
        titleLogo(call.ram).motionSpeed = f[0];
        r[1].ud[0] = 0x1e50000;
        titleLogo(call.ram).stepMotion = 0;
        r[1].ud[0] = 0x1e50000;
        titleLogo(call.ram).lastMotion = 0;
        r[1].ud[0] = 0x1e50000;
        titleLogo(call.ram).word30C = 0;
        r[1].ud[0] = 0x1e50000;
        titleLogo(call.ram).motionNo = 0;
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddbbd0;
        r[4].ud[0] = sx(call.sp() + 0x170);
        r[3].ud[0] = 2;
        for (;;)
        {
        L1dd1f6c:
            lq(call.ram, r[5].uw[0], &r[2]);
            r[5].ud[0] = sx(r[5].uw[0] + 0x10);
            r[3].ud[0] = sx(r[3].uw[0] - 0x1);
            sq(call.ram, r[4].uw[0], &r[2]);
            r[4].ud[0] = sx(r[4].uw[0] + 0x10);
            if (sd(r[3].ud[0]) <= 0)
                break;
            if (call.checkpoint(32, 0x1dd1f6c))
                return;
        }
        f[2] = word(call, r[5].uw[0]);
        word(call, r[4].uw[0]) = f[2];
        r[16] = {};
        goto L1dd205c;
        for (;;)
        {
        L1dd1f9c:
            r[2].ud[0] = 0x11b0;
            r[17].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
            r[2].ud[0] = 0x1e50000;
            r[18].ud[0] = sx(0x1e53f40u + r[17].uw[0]);
            r[4] = r[18];
            r[5].ud[0] = sx(world().readBuffer);
            r[6].ud[0] = sx(DC_ELEMENT(TitleInitFrame, packNames, call.ram, ((r[16].uw[0] << 2) + call.sp()) + 0x170));
            r[2].ud[0] = 0x2b0000;
            r[7].ud[0] = 0x2ab020;
            r[8] = {};
            if (call.callGuest(8, 0x1397f0, 0x1dd1fd8)) // CCharacter::LoadPackData
                return;
        L1dd1fd8:
            r[3].ud[0] = 0x3f800000;
            r[2].ud[0] = 0x1e50000;
            r[2].ud[0] = sx(0x1e54230u + r[17].uw[0]);
            DC_MEMBER(CCharacter, motionFrame, call.ram, r[2].uw[0]) = r[3].uw[0];
            f[0] = gpWord(call, -0x7f80);
            r[2].ud[0] = 0x1e50000;
            r[2].ud[0] = sx(0x1e54238u + r[17].uw[0]);
            DC_MEMBER(CCharacter, motionSpeed, call.ram, r[2].uw[0]) = f[0];
            r[2].ud[0] = 0x1e50000;
            r[2].ud[0] = sx(0x1e54244u + r[17].uw[0]);
            DC_MEMBER(CCharacter, stepMotion, call.ram, r[2].uw[0]) = 0;
            r[2].ud[0] = 0x1e50000;
            r[2].ud[0] = sx(0x1e54248u + r[17].uw[0]);
            DC_MEMBER(CCharacter, lastMotion, call.ram, r[2].uw[0]) = 0;
            r[2].ud[0] = 0x1e50000;
            r[2].ud[0] = sx(0x1e5424cu + r[17].uw[0]);
            DC_MEMBER(CCharacter, word30C, call.ram, r[2].uw[0]) = 0;
            r[2].ud[0] = 0x1e50000;
            r[2].ud[0] = sx(0x1e54ba8u + r[17].uw[0]);
            DC_MEMBER(CCharacter, motionNo, call.ram, r[2].uw[0]) = 0;
            f[12] = 0;
            r[4] = r[18];
            f[13] = gpWord(call, -0x7ef8);
            f[14] = gpWord(call, -0x7ef4);
            if (call.callGuest(8, 0x138fb0, 0x1dd2058)) // CCharacter::SetPosition
                return;
        L1dd2058:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1dd205c:
            r[2].ud[0] = sd(r[16].ud[0]) < 9 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1dd1f9c))
                return;
        }
        r[4].ud[0] = sx(call.gpRelative(-0x72c4));
        r[5] = {};
        r[6].ud[0] = 4;
        r[7].ud[0] = 5;
        if (call.callGuest(8, 0x143c50, 0x1dd2080)) // CSound::SetReverb
            return;
    L1dd2080:
        r[4].ud[0] = sx(call.gpRelative(-0x72c4));
        r[5].ud[0] = 1;
        r[6] = {};
        r[7] = {};
        if (call.callGuest(8, 0x143c50, 0x1dd2098)) // CSound::SetReverb
            return;
    L1dd2098:
        r[4].ud[0] = sx(call.gpRelative(-0x72c4));
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0e38;
        r[6].ud[0] = sx(world().readBuffer);
        if (call.callGuest(8, 0x1440d0, 0x1dd20b0)) // CSound::LoadSoundFileFromPack
            return;
    L1dd20b0:
        r[4].ud[0] = sx(call.gpRelative(-0x72c4));
        r[5].ud[0] = 0xf;
        r[6].ud[0] = 0x100;
        if (call.callGuest(8, 0x146960, 0x1dd20c4)) // CSound::SetVol
            return;
    L1dd20c4:
        r[4].ud[0] = sx(call.gpRelative(-0x72c4));
        r[5].ud[0] = 0xe;
        r[6].ud[0] = 0x100;
        if (call.callGuest(8, 0x146960, 0x1dd20d8)) // CSound::SetVol
            return;
    L1dd20d8:
        r[4].ud[0] = sx(call.gpRelative(-0x72c4));
        r[5].ud[0] = 0xd;
        r[6].ud[0] = 0x100;
        if (call.callGuest(8, 0x146960, 0x1dd20ec)) // CSound::SetVol
            return;
    L1dd20ec:
        r[4].ud[0] = sx(call.gpRelative(-0x72c4));
        r[5].ud[0] = 0xc;
        r[6].ud[0] = 0x100;
        if (call.callGuest(8, 0x146960, 0x1dd2100)) // CSound::SetVol
            return;
    L1dd2100:
        r[4].ud[0] = sx(call.gpRelative(-0x72c4));
        r[5].ud[0] = 1;
        r[6] = {};
        if (call.callGuest(8, 0x145220, 0x1dd2114)) // CSound::SQ_Play
            return;
    L1dd2114:
        w.titleStep = 0;
        w.titleLogoAlpha = 0;
        w.titleSceneC = 0;
        w.titleSceneB = 0;
        w.titleScene = 0;
        w.titleFade = 0;
        w.titleFadeB = 0;
        w.titleOut = 0;
        w.titleFlag = static_cast<uint8_t>(0);
        w.titleLoopWait = 0;
        w.titleMode = 0;
        gpWord(call, -0x63c8) = 0;
        r[2].ud[0] = 0x1e60000;
        r[4].ud[0] = 0x1e5de70;
        if (call.callGuest(8, 0x1dd4470, 0x1dd2154)) // CSprite::Init
            return;
    L1dd2154:
        r[2].ud[0] = 0x1e60000;
        r[4].ud[0] = 0x1e5dee0;
        if (call.callGuest(8, 0x1dd3e40, 0x1dd2164)) // CLogo::Init
            return;
    L1dd2164:
        r[2].ud[0] = 0x1e60000;
        r[4].ud[0] = 0x1e5df40;
        if (call.callGuest(8, 0x1dd4cf0, 0x1dd2174)) // CCursol::Init
            return;
    L1dd2174:
        r[2].ud[0] = 1;
        if (r[19].ud[0] == r[2].ud[0])
        {
            r[1].ud[0] = 0x1e60000;
            titleCursol(call.ram).selected = r[2].uw[0];
            f[12] = 0x439e0000;
            r[2].ud[0] = 0x1e60000;
            r[4].ud[0] = 0x1e5df40;
            if (call.callGuest(8, 0x1dd50b0, 0x1dd21a0)) // CCursol::Set
                return;
        L1dd21a0:
            r[16] = {};
            goto L1dd21c0;
            for (;;)
            {
            L1dd21ac:
                r[2].ud[0] = 0x1e60000;
                r[4].ud[0] = 0x1e5df40;
                if (call.callGuest(8, 0x1dd4d20, 0x1dd21bc)) // CCursol::Move
                    return;
            L1dd21bc:
                r[16].ud[0] = sx(r[16].uw[0] + 0x1);
            L1dd21c0:
                r[2].ud[0] = sd(r[16].ud[0]) < 10 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1dd21ac))
                    return;
            }
        }
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x5000;
        r[6].ud[0] = 0x1e;
        r[7].ud[0] = 9;
        if (call.callGuest(8, 0x12b560, 0x1dd21e8)) // CGamePad::SetAutoRepeat
            return;
    L1dd21e8:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x78;
        if (call.callGuest(8, 0x12b920, 0x1dd21fc)) // CGamePad::MenuModeOn
            return;
    L1dd21fc:
        call.close(0x1a0, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dd1ab0, 0x1dd1ad4, 0x1dd1aec, 0x1dd1b04, 0x1dd1b1c, 0x1dd1b30, 0x1dd1b60, 0x1dd1b84,
                              0x1dd1ba8, 0x1dd1bc8, 0x1dd1bdc, 0x1dd1bf4, 0x1dd1c0c, 0x1dd1c28, 0x1dd1c34, 0x1dd1c44,
                              0x1dd1c7c, 0x1dd1c98, 0x1dd1cac, 0x1dd1cc0, 0x1dd1cd8, 0x1dd1ce8, 0x1dd1d2c, 0x1dd1d48,
                              0x1dd1d64, 0x1dd1d80, 0x1dd1d9c, 0x1dd1db8, 0x1dd1dd4, 0x1dd1df0, 0x1dd1e0c, 0x1dd1e28,
                              0x1dd1e40, 0x1dd1e54, 0x1dd1e78, 0x1dd1ea0, 0x1dd1efc, 0x1dd1f24, 0x1dd1f6c, 0x1dd1fd8,
                              0x1dd2058, 0x1dd1f9c, 0x1dd2080, 0x1dd2098, 0x1dd20b0, 0x1dd20c4, 0x1dd20d8, 0x1dd20ec,
                              0x1dd2100, 0x1dd2114, 0x1dd2154, 0x1dd2164, 0x1dd2174, 0x1dd21a0, 0x1dd21bc, 0x1dd21ac,
                              0x1dd21e8, 0x1dd21fc);

    // int TitleLoop(): the title screen's frame by its mode: the scenes, the choice; nonzero when done.
    DC_OVERLAY_ROUTINE(title, 0x1dd2220, "TitleLoop__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1dd2244: goto L1dd2244;
        case 0x1dd2258: goto L1dd2258;
        case 0x1dd226c: goto L1dd226c;
        case 0x1dd2280: goto L1dd2280;
        case 0x1dd2290: goto L1dd2290;
        case 0x1dd22a0: goto L1dd22a0;
        case 0x1dd22cc: goto L1dd22cc;
        case 0x1dd2348: goto L1dd2348;
        case 0x1dd236c: goto L1dd236c;
        case 0x1dd23c0: goto L1dd23c0;
        case 0x1dd25ec: goto L1dd25ec;
        case 0x1dd2878: goto L1dd2878;
        case 0x1dd28bc: goto L1dd28bc;
        case 0x1dd2944: goto L1dd2944;
        case 0x1dd2990: goto L1dd2990;
        case 0x1dd2a78: goto L1dd2a78;
        case 0x1dd2a98: goto L1dd2a98;
        case 0x1dd2abc: goto L1dd2abc;
        case 0x1dd2b3c: goto L1dd2b3c;
        case 0x1dd2b60: goto L1dd2b60;
        case 0x1dd2b94: goto L1dd2b94;
        case 0x1dd22d8: goto L1dd22d8;
        case 0x1dd22fc: goto L1dd22fc;
        case 0x1dd2320: goto L1dd2320;
        case 0x1dd2354: goto L1dd2354;
        case 0x1dd23a8: goto L1dd23a8;
        case 0x1dd23d0: goto L1dd23d0;
        case 0x1dd23f4: goto L1dd23f4;
        case 0x1dd2404: goto L1dd2404;
        case 0x1dd2418: goto L1dd2418;
        case 0x1dd24b0: goto L1dd24b0;
        case 0x1dd2494: goto L1dd2494;
        case 0x1dd24d0: goto L1dd24d0;
        case 0x1dd24e0: goto L1dd24e0;
        case 0x1dd254c: goto L1dd254c;
        case 0x1dd2570: goto L1dd2570;
        case 0x1dd2594: goto L1dd2594;
        case 0x1dd25fc: goto L1dd25fc;
        case 0x1dd260c: goto L1dd260c;
        case 0x1dd2628: goto L1dd2628;
        case 0x1dd2664: goto L1dd2664;
        case 0x1dd2678: goto L1dd2678;
        case 0x1dd26b4: goto L1dd26b4;
        case 0x1dd2734: goto L1dd2734;
        case 0x1dd2754: goto L1dd2754;
        case 0x1dd2774: goto L1dd2774;
        case 0x1dd2788: goto L1dd2788;
        case 0x1dd27a4: goto L1dd27a4;
        case 0x1dd27c8: goto L1dd27c8;
        case 0x1dd27e8: goto L1dd27e8;
        case 0x1dd2810: goto L1dd2810;
        case 0x1dd2820: goto L1dd2820;
        case 0x1dd2830: goto L1dd2830;
        case 0x1dd2888: goto L1dd2888;
        case 0x1dd28d4: goto L1dd28d4;
        case 0x1dd28ec: goto L1dd28ec;
        case 0x1dd2950: goto L1dd2950;
        case 0x1dd2960: goto L1dd2960;
        case 0x1dd2970: goto L1dd2970;
        case 0x1dd2980: goto L1dd2980;
        case 0x1dd2998: goto L1dd2998;
        case 0x1dd29a8: goto L1dd29a8;
        case 0x1dd29b8: goto L1dd29b8;
        case 0x1dd29d0: goto L1dd29d0;
        case 0x1dd29e4: goto L1dd29e4;
        case 0x1dd29f8: goto L1dd29f8;
        case 0x1dd2a0c: goto L1dd2a0c;
        case 0x1dd2a20: goto L1dd2a20;
        case 0x1dd2a34: goto L1dd2a34;
        case 0x1dd2a50: goto L1dd2a50;
        case 0x1dd2a68: goto L1dd2a68;
        case 0x1dd2a80: goto L1dd2a80;
        case 0x1dd2aac: goto L1dd2aac;
        case 0x1dd2ac4: goto L1dd2ac4;
        case 0x1dd2af8: goto L1dd2af8;
        case 0x1dd2b14: goto L1dd2b14;
        case 0x1dd2b50: goto L1dd2b50;
        case 0x1dd2b6c: goto L1dd2b6c;
        case 0x1dd2b74: goto L1dd2b74;
        case 0x1dd2b9c: goto L1dd2b9c;
        case 0x1dd2bac: goto L1dd2bac;
        case 0x1dd2bbc: goto L1dd2bbc;
        case 0x1dd2bcc: goto L1dd2bcc;
        case 0x1dd2be0: goto L1dd2be0;
        case 0x1dd2bec: goto L1dd2bec;
        default: break;
        }
        call.open(0x80, saves);
        goto L1dd2244;
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        r[6] = {};
        if (call.callGuest(8, 0x120d70, 0x1dd2244)) // sceVif1PkCall
            return;
    L1dd2244:
        r[2].ud[0] = 0x1e50000;
        r[4].ud[0] = 0x1e518f0;
        r[5].ud[0] = sx(call.sp() + 0x20);
        if (call.callGuest(8, 0x124670, 0x1dd2258)) // CCamera::GetPos
            return;
    L1dd2258:
        r[2].ud[0] = 0x1e50000;
        r[4].ud[0] = 0x1e518f0;
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x1247d0, 0x1dd226c)) // CCameraFollow::Step
            return;
    L1dd226c:
        r[2].ud[0] = 0x1e50000;
        r[4].ud[0] = 0x1e518f0;
        r[5].ud[0] = sx(call.sp() + 0x30);
        if (call.callGuest(8, 0x1243e0, 0x1dd2280)) // CCamera::GetCameraMatrix
            return;
    L1dd2280:
        r[4].ud[0] = sx(call.sp() + 0x30);
        r[5].ud[0] = sx(call.sp() + 0x20);
        if (call.callGuest(8, 0x12dfa0, 0x1dd2290)) // MGSetViewMatrix
            return;
    L1dd2290:
        r[2].ud[0] = 0x1e50000;
        r[4].ud[0] = 0x1e51be0;
        if (call.callGuest(8, 0x138530, 0x1dd22a0)) // CCharacter::Step
            return;
    L1dd22a0:
        r[4].ud[0] = sx(w.titleMode);
        r[1].ud[0] = r[4].ud[0] < 0xf ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2].ud[0] = 0x1de0000;
            r[3].ud[0] = 0x1de0e50;
            r[2].ud[0] = sx(word(call, (r[4].uw[0] << 2) + r[3].uw[0]));
            {
                const uint32_t target = r[2].uw[0];
                if (call.checkpoint(8, target))
                    return;
                if (call.jump(target))
                    return;
                switch (target)
                {
                case 0x1dd22cc: goto L1dd22cc;
                case 0x1dd2348: goto L1dd2348;
                case 0x1dd236c: goto L1dd236c;
                case 0x1dd23c0: goto L1dd23c0;
                case 0x1dd25ec: goto L1dd25ec;
                case 0x1dd2878: goto L1dd2878;
                case 0x1dd28bc: goto L1dd28bc;
                case 0x1dd2944: goto L1dd2944;
                case 0x1dd2990: goto L1dd2990;
                case 0x1dd2a78: goto L1dd2a78;
                case 0x1dd2a98: goto L1dd2a98;
                case 0x1dd2abc: goto L1dd2abc;
                case 0x1dd2b3c: goto L1dd2b3c;
                case 0x1dd2b60: goto L1dd2b60;
                case 0x1dd2b94: goto L1dd2b94;
                default: break;
                }
                call.tailCall(target); // none of the cases: dispatched (bozo_call_indirect)
                return;
            }
        L1dd22cc:
            r[4].ud[0] = sx(call.gpRelative(-0x63c8));
            if (call.callGuest(8, 0x1dd5100, 0x1dd22d8)) // CSc::In
                return;
        L1dd22d8:
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = 2;
                w.titleMode = r[2].uw[0];
            }
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = 0x800;
            if (call.callGuest(8, 0x12b870, 0x1dd22fc)) // CGamePad::Down
                return;
        L1dd22fc:
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = sx(w.titleLoopWait);
                r[1].ud[0] = sd(r[2].ud[0]) < 17 ? 1 : 0;
                if (r[1].ud[0] == 0)
                {
                    r[4].ud[0] = sx(call.gpRelative(-0x63c8));
                    if (call.callGuest(8, 0x1dd5230, 0x1dd2320)) // CSc::Skip
                        return;
                L1dd2320:
                    r[2].ud[0] = 3;
                    w.titleMode = r[2].uw[0];
                }
            }
            r[2].ud[0] = sx(w.titleLoopWait);
            r[1].ud[0] = sd(r[2].ud[0]) < 100 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                w.titleLoopWait = r[2].uw[0];
                goto L1dd2bd8;
            L1dd2348:
                r[4].ud[0] = sx(call.gpRelative(-0x63c8));
                if (call.callGuest(8, 0x1dd5150, 0x1dd2354)) // CSc::In2
                    return;
            L1dd2354:
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = 4;
                    w.titleMode = r[2].uw[0];
                    goto L1dd2bd8;
                L1dd236c:
                    r[2].ud[0] = sx(w.titleStep);
                    r[1].ud[0] = sd(r[2].ud[0]) < 120 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                        w.titleStep = r[2].uw[0];
                    }
                    else
                    {
                        r[2].ud[0] = 3;
                        w.titleMode = r[2].uw[0];
                    }
                    r[2].ud[0] = 0x1cc0000;
                    r[4].ud[0] = 0x1cbc540;
                    r[5].ud[0] = 0x800;
                    if (call.callGuest(8, 0x12b870, 0x1dd23a8)) // CGamePad::Down
                        return;
                L1dd23a8:
                    if (r[2].ud[0] != 0)
                    {
                        r[2].ud[0] = 3;
                        w.titleMode = r[2].uw[0];
                        goto L1dd2bd8;
                    L1dd23c0:
                        r[2].ud[0] = 0x1e60000;
                        r[4].ud[0] = 0x1e5de70;
                        if (call.callGuest(8, 0x1dd4cb0, 0x1dd23d0)) // CSprite::Se
                            return;
                    L1dd23d0:
                        if (r[2].ud[0] == 0)
                        {
                            r[2].ud[0] = 0x3f800000;
                            f[12] = r[2].uw[0];
                            r[4].ud[0] = 0xe;
                            r[5].ud[0] = 0x26;
                            r[6].ud[0] = 0x15;
                            if (call.callGuest(8, 0x1dd5240, 0x1dd23f4)) // TiPlayVolSE
                                return;
                        }
                    L1dd23f4:
                        r[2].ud[0] = 0x1e60000;
                        r[4].ud[0] = 0x1e5de70;
                        if (call.callGuest(8, 0x1dd44c0, 0x1dd2404)) // CSprite::Move
                            return;
                    L1dd2404:
                        r[2].ud[0] = 0x1cc0000;
                        r[4].ud[0] = 0x1cbc540;
                        r[5].ud[0] = 0x800;
                        if (call.callGuest(8, 0x12b870, 0x1dd2418)) // CGamePad::Down
                            return;
                    L1dd2418:
                        if (r[2].ud[0] != 0)
                        {
                            r[1].ud[0] = 0x1e50000;
                            titleLogo(call.ram).motionFrame = 0x42e80000;
                            w.titleScene = 0x80;
                            r[2].ud[0] = 0x442f0000;
                            r[1].ud[0] = 0x1e60000;
                            titleSprite(call.ram).timer = r[2].uw[0];
                        }
                        r[1].ud[0] = 0x1e60000;
                        f[1] = titleSprite(call.ram).timer;
                        r[2].ud[0] = 0x42c80000;
                        f[0] = r[2].uw[0];
                        {
                            const bool c = bozo::ps2f::le(f[1], f[0]);
                            call.leaveCondition(c);
                            if (c)
                                goto L1dd2bd8;
                        }
                        r[1].ud[0] = 0x1e50000;
                        f[1] = titleLogo(call.ram).motionFrame;
                        r[2].ud[0] = 0x42e80000;
                        f[0] = r[2].uw[0];
                        {
                            const bool c = bozo::ps2f::lt(f[1], f[0]);
                            call.leaveCondition(c);
                            if (!c)
                                goto L1dd24e8;
                        }
                        r[16] = {};
                        goto L1dd24b4;
                        for (;;)
                        {
                        L1dd2494:
                            r[2].ud[0] = 0x11b0;
                            r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
                            r[2].ud[0] = 0x1e50000;
                            r[2].ud[0] = 0x1e53f40;
                            r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                            if (call.callGuest(8, 0x138530, 0x1dd24b0)) // CCharacter::Step
                                return;
                        L1dd24b0:
                            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
                        L1dd24b4:
                            r[2].ud[0] = sd(r[16].ud[0]) < 9 ? 1 : 0;
                            if (r[2].ud[0] == 0)
                                break;
                            if (call.checkpoint(32, 0x1dd2494))
                                return;
                        }
                        r[2].ud[0] = 0x1e50000;
                        r[4].ud[0] = 0x1e52d90;
                        if (call.callGuest(8, 0x138530, 0x1dd24d0)) // CCharacter::Step
                            return;
                    L1dd24d0:
                        r[2].ud[0] = 0x1e60000;
                        r[4].ud[0] = 0x1e5dee0;
                        if (call.callGuest(8, 0x1dd3f00, 0x1dd24e0)) // CLogo::Fade
                            return;
                    L1dd24e0:
                        goto L1dd254c;
                    L1dd24e8:
                        r[2].ud[0] = sx(w.titleScene);
                        r[1].ud[0] = sd(r[2].ud[0]) < 128 ? 1 : 0;
                        if (r[1].ud[0] != 0)
                        {
                            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                            w.titleScene = r[2].uw[0];
                        }
                        else
                        {
                            r[2].ud[0] = sx(w.titleSceneB + 0x2) & 0x7f;
                            w.titleSceneB = r[2].uw[0];
                            w.titleFadeB = w.titleFadeB + 0x1;
                            r[2].ud[0] = sd(sx(w.titleFadeB)) < 500 ? 1 : 0;
                            if (r[2].ud[0] == 0)
                            {
                                r[2].ud[0] = 0x1f4;
                                w.titleFadeB = r[2].uw[0];
                            }
                        }
                        r[2].ud[0] = 0x1e60000;
                        r[4].ud[0] = 0x1e5dee0;
                        if (call.callGuest(8, 0x1dd43d0, 0x1dd254c)) // CLogo::Move
                            return;
                    L1dd254c:
                        r[2].ud[0] = sx(w.titleScene);
                        r[1].ud[0] = sd(r[2].ud[0]) < 128 ? 1 : 0;
                        if (r[1].ud[0] == 0)
                        {
                            r[2].ud[0] = 0x1cc0000;
                            r[4].ud[0] = 0x1cbc540;
                            r[5].ud[0] = 0x800;
                            if (call.callGuest(8, 0x12b870, 0x1dd2570)) // CGamePad::Down
                                return;
                        L1dd2570:
                            if (r[2].ud[0] != 0)
                            {
                                r[2].ud[0] = 0x3f800000;
                                f[12] = r[2].uw[0];
                                r[4].ud[0] = 0xd;
                                r[5].ud[0] = 0x7a;
                                r[6].ud[0] = 0x19;
                                if (call.callGuest(8, 0x1dd5240, 0x1dd2594)) // TiPlayVolSE
                                    return;
                            L1dd2594:
                                r[2].ud[0] = 4;
                                w.titleMode = r[2].uw[0];
                                w.titleFade = 0;
                            }
                        }
                        r[2].ud[0] = sx(w.titleScene);
                        r[1].ud[0] = sd(r[2].ud[0]) < 128 ? 1 : 0;
                        if (r[1].ud[0] == 0)
                        {
                            r[2].ud[0] = sx(w.titleFade);
                            r[1].ud[0] = sd(r[2].ud[0]) < 1801 ? 1 : 0;
                            if (r[1].ud[0] == 0)
                            {
                                r[1].ud[0] = 0x1e60000;
                                titleCursol(call.ram).selected = 3;
                                r[2].ud[0] = 7;
                                w.titleMode = r[2].uw[0];
                                goto L1dd2bd8;
                            }
                            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                            w.titleFade = r[2].uw[0];
                            goto L1dd2bd8;
                        L1dd25ec:
                            r[2].ud[0] = 0x1e60000;
                            r[4].ud[0] = 0x1e5dee0;
                            if (call.callGuest(8, 0x1dd43d0, 0x1dd25fc)) // CLogo::Move
                                return;
                        L1dd25fc:
                            r[2].ud[0] = 0x1e60000;
                            r[4].ud[0] = 0x1e5df40;
                            if (call.callGuest(8, 0x1dd4d20, 0x1dd260c)) // CCursol::Move
                                return;
                        L1dd260c:
                            if (r[2].ud[0] != 0)
                            {
                                r[2].ud[0] = 0x1cc0000;
                                r[4].ud[0] = 0x1cbc540;
                                r[5].ud[0] = 0x1000;
                                if (call.callGuest(8, 0x12b870, 0x1dd2628)) // CGamePad::Down
                                    return;
                            L1dd2628:
                                if (r[2].ud[0] != 0)
                                {
                                    r[1].ud[0] = 0x1e60000;
                                    r[1].ud[0] = 0x1e60000;
                                    titleCursol(call.ram).selected = titleCursol(call.ram).selected - 0x1;
                                    w.titleFade = 0;
                                    r[2].ud[0] = 0x3f800000;
                                    f[12] = r[2].uw[0];
                                    r[4].ud[0] = 0xd;
                                    r[5].ud[0] = 0x7a;
                                    r[6].ud[0] = 0x18;
                                    if (call.callGuest(8, 0x1dd5240, 0x1dd2664)) // TiPlayVolSE
                                        return;
                                }
                            L1dd2664:
                                r[2].ud[0] = 0x1cc0000;
                                r[4].ud[0] = 0x1cbc540;
                                r[5].ud[0] = 0x4000;
                                if (call.callGuest(8, 0x12b870, 0x1dd2678)) // CGamePad::Down
                                    return;
                            L1dd2678:
                                if (r[2].ud[0] != 0)
                                {
                                    r[1].ud[0] = 0x1e60000;
                                    r[1].ud[0] = 0x1e60000;
                                    titleCursol(call.ram).selected = titleCursol(call.ram).selected + 0x1;
                                    w.titleFade = 0;
                                    r[2].ud[0] = 0x3f800000;
                                    f[12] = r[2].uw[0];
                                    r[4].ud[0] = 0xd;
                                    r[5].ud[0] = 0x7a;
                                    r[6].ud[0] = 0x18;
                                    if (call.callGuest(8, 0x1dd5240, 0x1dd26b4)) // TiPlayVolSE
                                        return;
                                }
                            L1dd26b4:
                                r[1].ud[0] = 0x1e60000;
                                r[2].ud[0] = sx(titleCursol(call.ram).selected);
                                if (sd(r[2].ud[0]) < 0)
                                {
                                    r[2].ud[0] = 2;
                                    r[1].ud[0] = 0x1e60000;
                                    titleCursol(call.ram).selected = r[2].uw[0];
                                }
                                r[1].ud[0] = 0x1e60000;
                                r[2].ud[0] = sx(titleCursol(call.ram).selected);
                                r[1].ud[0] = sd(r[2].ud[0]) < 3 ? 1 : 0;
                                if (r[1].ud[0] == 0)
                                {
                                    r[1].ud[0] = 0x1e60000;
                                    titleCursol(call.ram).selected = 0;
                                }
                                r[1].ud[0] = 0x1e60000;
                                r[3].ud[0] = sx(titleCursol(call.ram).selected);
                                r[2].ud[0] = 2;
                                if (r[3].ud[0] != r[2].ud[0])
                                {
                                    r[2].ud[0] = 1;
                                    if (r[3].ud[0] != r[2].ud[0])
                                    {
                                        if (r[3].ud[0] != 0)
                                        {
                                            goto L1dd2774;
                                        }
                                        f[12] = 0x43900000;
                                        r[2].ud[0] = 0x1e60000;
                                        r[4].ud[0] = 0x1e5df40;
                                        if (call.callGuest(8, 0x1dd50b0, 0x1dd2734)) // CCursol::Set
                                            return;
                                    L1dd2734:
                                        goto L1dd2774;
                                    }
                                    f[12] = 0x439e0000;
                                    r[2].ud[0] = 0x1e60000;
                                    r[4].ud[0] = 0x1e5df40;
                                    if (call.callGuest(8, 0x1dd50b0, 0x1dd2754)) // CCursol::Set
                                        return;
                                L1dd2754:
                                }
                                else
                                {
                                    f[12] = 0x43ae0000;
                                    r[2].ud[0] = 0x1e60000;
                                    r[4].ud[0] = 0x1e5df40;
                                    if (call.callGuest(8, 0x1dd50b0, 0x1dd2774)) // CCursol::Set
                                        return;
                                }
                            L1dd2774:
                                r[2].ud[0] = 0x1cc0000;
                                r[4].ud[0] = 0x1cbc540;
                                r[5].ud[0] = 0x800;
                                if (call.callGuest(8, 0x12b870, 0x1dd2788)) // CGamePad::Down
                                    return;
                            L1dd2788:
                                if (r[2].ud[0] == 0)
                                {
                                    r[2].ud[0] = 0x1cc0000;
                                    r[4].ud[0] = 0x1cbc540;
                                    r[5].ud[0] = 0x40;
                                    if (call.callGuest(8, 0x12b870, 0x1dd27a4)) // CGamePad::Down
                                        return;
                                L1dd27a4:
                                    if (r[2].ud[0] == 0)
                                        goto L1dd27d4;
                                }
                                r[2].ud[0] = 0x3f800000;
                                f[12] = r[2].uw[0];
                                r[4].ud[0] = 0xe;
                                r[5].ud[0] = 0x26;
                                r[6].ud[0] = 0x14;
                                if (call.callGuest(8, 0x1dd5240, 0x1dd27c8)) // TiPlayVolSE
                                    return;
                            L1dd27c8:
                                r[2].ud[0] = 5;
                                w.titleMode = r[2].uw[0];
                                w.titleFade = 0;
                            L1dd27d4:
                                r[2].ud[0] = 0x1cc0000;
                                r[4].ud[0] = 0x1cbc540;
                                r[5].ud[0] = 0x20;
                                if (call.callGuest(8, 0x12b870, 0x1dd27e8)) // CGamePad::Down
                                    return;
                            L1dd27e8:
                                if (r[2].ud[0] != 0)
                                {
                                    w.titleLogoAlpha = 0;
                                    w.titleSceneC = 0;
                                    w.titleSceneB = 0;
                                    w.titleScene = 0;
                                    r[2].ud[0] = 0x1e60000;
                                    r[4].ud[0] = 0x1e5de70;
                                    if (call.callGuest(8, 0x1dd4470, 0x1dd2810)) // CSprite::Init
                                        return;
                                L1dd2810:
                                    r[2].ud[0] = 0x1e60000;
                                    r[4].ud[0] = 0x1e5dee0;
                                    if (call.callGuest(8, 0x1dd3e40, 0x1dd2820)) // CLogo::Init
                                        return;
                                L1dd2820:
                                    r[2].ud[0] = 0x1e60000;
                                    r[4].ud[0] = 0x1e5df40;
                                    if (call.callGuest(8, 0x1dd4cf0, 0x1dd2830)) // CCursol::Init
                                        return;
                                L1dd2830:
                                    r[2].ud[0] = 3;
                                    w.titleMode = r[2].uw[0];
                                    w.titleFade = 0;
                                }
                                r[2].ud[0] = sx(w.titleFade);
                                r[1].ud[0] = sd(r[2].ud[0]) < 1801 ? 1 : 0;
                                if (r[1].ud[0] == 0)
                                {
                                    r[1].ud[0] = 0x1e60000;
                                    titleCursol(call.ram).selected = 3;
                                    r[2].ud[0] = 7;
                                    w.titleMode = r[2].uw[0];
                                    goto L1dd2bd8;
                                }
                                r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                                w.titleFade = r[2].uw[0];
                                goto L1dd2bd8;
                            L1dd2878:
                                r[2].ud[0] = 0x1e60000;
                                r[4].ud[0] = 0x1e5dee0;
                                if (call.callGuest(8, 0x1dd43d0, 0x1dd2888)) // CLogo::Move
                                    return;
                            L1dd2888:
                                w.titleFlag = static_cast<uint8_t>(1);
                                r[2].ud[0] = sx(w.titleOut);
                                w.titleOut = r[2].uw[0] + 0x1;
                                r[2].ud[0] = sx(w.titleOut);
                                r[1].ud[0] = sd(r[2].ud[0]) < 61 ? 1 : 0;
                                if (r[1].ud[0] == 0)
                                {
                                    r[2].ud[0] = 6;
                                    w.titleMode = r[2].uw[0];
                                    goto L1dd2bd8;
                                L1dd28bc:
                                    r[2].ud[0] = sx(w.titleOut);
                                    r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                                    w.titleOut = r[2].uw[0];
                                    r[4].ud[0] = sx(call.gpRelative(-0x63c8));
                                    if (call.callGuest(8, 0x1dd51a0, 0x1dd28d4)) // CSc::Out
                                        return;
                                L1dd28d4:
                                    if (r[2].ud[0] != 0)
                                    {
                                        r[2].ud[0] = 0x1e60000;
                                        r[4].ud[0] = 0x1e5df40;
                                        if (call.callGuest(8, 0x1dd50c0, 0x1dd28ec)) // CCursol::GetSelect
                                            return;
                                    L1dd28ec:
                                        r[3].ud[0] = 2;
                                        if (r[2].ud[0] != r[3].ud[0])
                                        {
                                            r[3].ud[0] = 1;
                                            if (r[2].ud[0] != r[3].ud[0])
                                            {
                                                if (r[2].ud[0] != 0)
                                                {
                                                    goto L1dd2bd8;
                                                }
                                                r[2].ud[0] = 8;
                                                w.titleMode = r[2].uw[0];
                                                goto L1dd2bd8;
                                            }
                                            r[2].ud[0] = 0xa;
                                            w.titleMode = r[2].uw[0];
                                            goto L1dd2bd8;
                                        }
                                        r[2].ud[0] = 0xc;
                                        w.titleMode = r[2].uw[0];
                                        goto L1dd2bd8;
                                    L1dd2944:
                                        r[4].ud[0] = sx(call.gpRelative(-0x63c8));
                                        if (call.callGuest(8, 0x1dd51a0, 0x1dd2950)) // CSc::Out
                                            return;
                                    L1dd2950:
                                        if (r[2].ud[0] != 0)
                                        {
                                            if (call.callGuest(8, 0x15a450, 0x1dd2960)) // SndStopAllSe
                                                return;
                                        L1dd2960:
                                            r[4].ud[0] = sx(call.gpRelative(-0x72c4));
                                            r[5] = {};
                                            if (call.callGuest(8, 0x146910, 0x1dd2970)) // CSound::Stop
                                                return;
                                        L1dd2970:
                                            r[4].ud[0] = sx(call.gpRelative(-0x72c4));
                                            r[5] = {};
                                            if (call.callGuest(8, 0x143bf0, 0x1dd2980)) // CSound::StopVoice
                                                return;
                                        L1dd2980:
                                            r[2].ud[0] = 0xe;
                                            w.titleMode = r[2].uw[0];
                                            goto L1dd2bd8;
                                        L1dd2990:
                                            if (call.callGuest(8, 0x15a450, 0x1dd2998)) // SndStopAllSe
                                                return;
                                        L1dd2998:
                                            r[4].ud[0] = sx(call.gpRelative(-0x72c4));
                                            r[5] = {};
                                            if (call.callGuest(8, 0x146910, 0x1dd29a8)) // CSound::Stop
                                                return;
                                        L1dd29a8:
                                            r[4].ud[0] = sx(call.gpRelative(-0x72c4));
                                            r[5] = {};
                                            if (call.callGuest(8, 0x143bf0, 0x1dd29b8)) // CSound::StopVoice
                                                return;
                                        L1dd29b8:
                                            r[4].ud[0] = sx(call.gpRelative(-0x72c4));
                                            r[5] = {};
                                            r[6].ud[0] = 4;
                                            r[7].ud[0] = 0x28;
                                            if (call.callGuest(8, 0x143c50, 0x1dd29d0)) // CSound::SetReverb
                                                return;
                                        L1dd29d0:
                                            r[4].ud[0] = sx(call.gpRelative(-0x72c4));
                                            r[5].ud[0] = 0xf;
                                            r[6].ud[0] = 0x100;
                                            if (call.callGuest(8, 0x146960, 0x1dd29e4)) // CSound::SetVol
                                                return;
                                        L1dd29e4:
                                            r[4].ud[0] = sx(call.gpRelative(-0x72c4));
                                            r[5].ud[0] = 0xe;
                                            r[6].ud[0] = 0x100;
                                            if (call.callGuest(8, 0x146960, 0x1dd29f8)) // CSound::SetVol
                                                return;
                                        L1dd29f8:
                                            r[4].ud[0] = sx(call.gpRelative(-0x72c4));
                                            r[5].ud[0] = 0xd;
                                            r[6].ud[0] = 0x100;
                                            if (call.callGuest(8, 0x146960, 0x1dd2a0c)) // CSound::SetVol
                                                return;
                                        L1dd2a0c:
                                            r[4].ud[0] = sx(call.gpRelative(-0x72c4));
                                            r[5].ud[0] = 0xc;
                                            r[6].ud[0] = 0x100;
                                            if (call.callGuest(8, 0x146960, 0x1dd2a20)) // CSound::SetVol
                                                return;
                                        L1dd2a20:
                                            r[4].ud[0] = sx(call.gpRelative(-0x72c4));
                                            r[5] = {};
                                            r[6] = {};
                                            if (call.callGuest(8, 0x145220, 0x1dd2a34)) // CSound::SQ_Play
                                                return;
                                        L1dd2a34:
                                            r[2].ud[0] = 0x3f000000;
                                            f[12] = r[2].uw[0];
                                            r[4].ud[0] = 0xf;
                                            r[5].ud[0] = 0x10;
                                            r[6].ud[0] = 0x18;
                                            if (call.callGuest(8, 0x1dd5240, 0x1dd2a50)) // TiPlayVolSE
                                                return;
                                        L1dd2a50:
                                            r[5].ud[0] = sx(call.sp() + 0x78);
                                            r[2].ud[0] = dword(call, call.gpRelative(-0x7520));
                                            dword(call, r[5].uw[0]) = r[2].ud[0];
                                            r[4].ud[0] = sx(world().readBuffer);
                                            if (call.callGuest(8, 0x23ce60, 0x1dd2a68)) // InitOpeningBook
                                                return;
                                        L1dd2a68:
                                            r[2].ud[0] = 9;
                                            w.titleMode = r[2].uw[0];
                                            goto L1dd2bd8;
                                        L1dd2a78:
                                            if (call.callGuest(8, 0x23cf10, 0x1dd2a80)) // OpeningBookKey
                                                return;
                                        L1dd2a80:
                                            if (r[2].ud[0] != 0)
                                            {
                                                r[2].ud[0] = 0xe;
                                                w.titleMode = r[2].uw[0];
                                                goto L1dd2bd8;
                                            L1dd2a98:
                                                r[4] = {};
                                                r[5].ud[0] = 2;
                                                r[6] = {};
                                                if (call.callGuest(8, 0x21fb10, 0x1dd2aac)) // InitMenuSave
                                                    return;
                                            L1dd2aac:
                                                r[2].ud[0] = 0xb;
                                                w.titleMode = r[2].uw[0];
                                                goto L1dd2bd8;
                                            L1dd2abc:
                                                if (call.callGuest(8, 0x21fed0, 0x1dd2ac4)) // MenuSaveKey
                                                    return;
                                            L1dd2ac4:
                                                r[3].ud[0] = 2;
                                                if (r[2].ud[0] != r[3].ud[0])
                                                {
                                                    r[3].ud[0] = 1;
                                                    if (r[2].ud[0] != r[3].ud[0])
                                                    {
                                                        if (r[2].ud[0] != 0)
                                                        {
                                                            goto L1dd2bd8;
                                                        }
                                                        r[4].ud[0] = sx(call.gpRelative(-0x63c8));
                                                        if (call.callGuest(8, 0x1dd5100, 0x1dd2af8)) // CSc::In
                                                            return;
                                                    L1dd2af8:
                                                        goto L1dd2bd8;
                                                    }
                                                    r[2].ud[0] = sx(world().saveDataPtr);
                                                    r[4].ud[0] = sx(DC_FIELD(CSaveData, mapNo, call.ram, r[2].uw[0]));
                                                    r[5].ud[0] = sx(0xffffffff);
                                                    if (call.callGuest(8, 0x141d30, 0x1dd2b14)) // MapJump
                                                        return;
                                                L1dd2b14:
                                                    r[2].ud[0] = 0xe;
                                                    w.titleMode = r[2].uw[0];
                                                    goto L1dd2bd8;
                                                }
                                                w.titleFlag = static_cast<uint8_t>(0);
                                                gpWord(call, -0x63c8) = 0;
                                                r[2].ud[0] = 1;
                                                w.titleMode = r[2].uw[0];
                                                goto L1dd2bd8;
                                            L1dd2b3c:
                                                r[4] = {};
                                                r[5].ud[0] = 2;
                                                r[6] = {};
                                                if (call.callGuest(8, 0x21e4d0, 0x1dd2b50)) // InitMenuOption
                                                    return;
                                            L1dd2b50:
                                                r[2].ud[0] = 0xd;
                                                w.titleMode = r[2].uw[0];
                                                goto L1dd2bd8;
                                            L1dd2b60:
                                                r[4].ud[0] = sx(call.gpRelative(-0x63c8));
                                                if (call.callGuest(8, 0x1dd5100, 0x1dd2b6c)) // CSc::In
                                                    return;
                                            L1dd2b6c:
                                                if (call.callGuest(8, 0x21e9b0, 0x1dd2b74)) // MenuOptionKey
                                                    return;
                                            L1dd2b74:
                                                if (r[2].ud[0] != 0)
                                                {
                                                    w.titleFlag = static_cast<uint8_t>(0);
                                                    gpWord(call, -0x63c8) = 0;
                                                    r[2].ud[0] = 1;
                                                    w.titleMode = r[2].uw[0];
                                                    goto L1dd2bd8;
                                                L1dd2b94:
                                                    if (call.callGuest(8, 0x15a450, 0x1dd2b9c)) // SndStopAllSe
                                                        return;
                                                L1dd2b9c:
                                                    r[4].ud[0] = sx(call.gpRelative(-0x72c4));
                                                    r[5] = {};
                                                    if (call.callGuest(8, 0x146910, 0x1dd2bac)) // CSound::Stop
                                                        return;
                                                L1dd2bac:
                                                    r[4].ud[0] = sx(call.gpRelative(-0x72c4));
                                                    r[5] = {};
                                                    if (call.callGuest(8, 0x143bf0, 0x1dd2bbc)) // CSound::StopVoice
                                                        return;
                                                L1dd2bbc:
                                                    r[2].ud[0] = 0x1e60000;
                                                    r[4].ud[0] = 0x1e5df40;
                                                    if (call.callGuest(8, 0x1dd50c0, 0x1dd2bcc)) // CCursol::GetSelect
                                                        return;
                                                L1dd2bcc:
                                                    r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                                                    goto L1dd2bf0;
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
    L1dd2bd8:
        if (call.callGuest(8, 0x1dd2c10, 0x1dd2be0)) // TitleDraw
            return;
    L1dd2be0:
        r[4].ud[0] = sx(call.gpRelative(-0x72c4));
        if (call.callGuest(8, 0x145f20, 0x1dd2bec)) // CSound::Step
            return;
    L1dd2bec:
        r[2] = {};
    L1dd2bf0:
        call.close(0x80, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dd2220, 0x1dd2244, 0x1dd2258, 0x1dd226c, 0x1dd2280, 0x1dd2290, 0x1dd22a0, 0x1dd22cc,
                              0x1dd2348, 0x1dd236c, 0x1dd23c0, 0x1dd25ec, 0x1dd2878, 0x1dd28bc, 0x1dd2944, 0x1dd2990,
                              0x1dd2a78, 0x1dd2a98, 0x1dd2abc, 0x1dd2b3c, 0x1dd2b60, 0x1dd2b94, 0x1dd22d8, 0x1dd22fc,
                              0x1dd2320, 0x1dd2354, 0x1dd23a8, 0x1dd23d0, 0x1dd23f4, 0x1dd2404, 0x1dd2418, 0x1dd24b0,
                              0x1dd2494, 0x1dd24d0, 0x1dd24e0, 0x1dd254c, 0x1dd2570, 0x1dd2594, 0x1dd25fc, 0x1dd260c,
                              0x1dd2628, 0x1dd2664, 0x1dd2678, 0x1dd26b4, 0x1dd2734, 0x1dd2754, 0x1dd2774, 0x1dd2788,
                              0x1dd27a4, 0x1dd27c8, 0x1dd27e8, 0x1dd2810, 0x1dd2820, 0x1dd2830, 0x1dd2888, 0x1dd28d4,
                              0x1dd28ec, 0x1dd2950, 0x1dd2960, 0x1dd2970, 0x1dd2980, 0x1dd2998, 0x1dd29a8, 0x1dd29b8,
                              0x1dd29d0, 0x1dd29e4, 0x1dd29f8, 0x1dd2a0c, 0x1dd2a20, 0x1dd2a34, 0x1dd2a50, 0x1dd2a68,
                              0x1dd2a80, 0x1dd2aac, 0x1dd2ac4, 0x1dd2af8, 0x1dd2b14, 0x1dd2b50, 0x1dd2b6c, 0x1dd2b74,
                              0x1dd2b9c, 0x1dd2bac, 0x1dd2bbc, 0x1dd2bcc, 0x1dd2be0, 0x1dd2bec);

    // void TitleDraw(): the title screen drawn: its scenes, the logo, the menu.
    DC_OVERLAY_ROUTINE(title, 0x1dd2c10, "TitleDraw__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1dd2c6c: goto L1dd2c6c;
        case 0x1dd2cd4: goto L1dd2cd4;
        case 0x1dd2d2c: goto L1dd2d2c;
        case 0x1dd2d54: goto L1dd2d54;
        case 0x1dd2d80: goto L1dd2d80;
        case 0x1dd2d90: goto L1dd2d90;
        case 0x1dd2da0: goto L1dd2da0;
        case 0x1dd2db0: goto L1dd2db0;
        case 0x1dd2dc8: goto L1dd2dc8;
        case 0x1dd2dd8: goto L1dd2dd8;
        case 0x1dd2dfc: goto L1dd2dfc;
        case 0x1dd2e14: goto L1dd2e14;
        case 0x1dd2e7c: goto L1dd2e7c;
        case 0x1dd2e88: goto L1dd2e88;
        case 0x1dd2eac: goto L1dd2eac;
        case 0x1dd2ec4: goto L1dd2ec4;
        case 0x1dd2eec: goto L1dd2eec;
        case 0x1dd2f14: goto L1dd2f14;
        case 0x1dd2f40: goto L1dd2f40;
        case 0x1dd2f50: goto L1dd2f50;
        case 0x1dd2f6c: goto L1dd2f6c;
        case 0x1dd2f84: goto L1dd2f84;
        case 0x1dd2fc0: goto L1dd2fc0;
        case 0x1dd2fcc: goto L1dd2fcc;
        case 0x1dd3008: goto L1dd3008;
        case 0x1dd3028: goto L1dd3028;
        case 0x1dd3044: goto L1dd3044;
        case 0x1dd30a8: goto L1dd30a8;
        case 0x1dd30c8: goto L1dd30c8;
        case 0x1dd30e4: goto L1dd30e4;
        case 0x1dd3050: goto L1dd3050;
        case 0x1dd3138: goto L1dd3138;
        case 0x1dd3158: goto L1dd3158;
        case 0x1dd3174: goto L1dd3174;
        case 0x1dd31b8: goto L1dd31b8;
        case 0x1dd31d8: goto L1dd31d8;
        case 0x1dd31f4: goto L1dd31f4;
        case 0x1dd3200: goto L1dd3200;
        case 0x1dd320c: goto L1dd320c;
        case 0x1dd3228: goto L1dd3228;
        case 0x1dd3288: goto L1dd3288;
        case 0x1dd3294: goto L1dd3294;
        case 0x1dd331c: goto L1dd331c;
        case 0x1dd332c: goto L1dd332c;
        case 0x1dd333c: goto L1dd333c;
        case 0x1dd3354: goto L1dd3354;
        case 0x1dd3364: goto L1dd3364;
        case 0x1dd337c: goto L1dd337c;
        case 0x1dd338c: goto L1dd338c;
        case 0x1dd33c0: goto L1dd33c0;
        case 0x1dd33e0: goto L1dd33e0;
        case 0x1dd33f4: goto L1dd33f4;
        case 0x1dd3410: goto L1dd3410;
        case 0x1dd344c: goto L1dd344c;
        case 0x1dd346c: goto L1dd346c;
        case 0x1dd3480: goto L1dd3480;
        case 0x1dd349c: goto L1dd349c;
        case 0x1dd34d8: goto L1dd34d8;
        case 0x1dd34f8: goto L1dd34f8;
        case 0x1dd350c: goto L1dd350c;
        case 0x1dd3528: goto L1dd3528;
        case 0x1dd3538: goto L1dd3538;
        case 0x1dd3554: goto L1dd3554;
        case 0x1dd3564: goto L1dd3564;
        case 0x1dd3580: goto L1dd3580;
        case 0x1dd35b4: goto L1dd35b4;
        case 0x1dd35d4: goto L1dd35d4;
        case 0x1dd35e8: goto L1dd35e8;
        case 0x1dd3604: goto L1dd3604;
        case 0x1dd3648: goto L1dd3648;
        case 0x1dd3668: goto L1dd3668;
        case 0x1dd367c: goto L1dd367c;
        case 0x1dd3698: goto L1dd3698;
        case 0x1dd3720: goto L1dd3720;
        case 0x1dd3780: goto L1dd3780;
        case 0x1dd37a0: goto L1dd37a0;
        case 0x1dd37b4: goto L1dd37b4;
        case 0x1dd37d0: goto L1dd37d0;
        case 0x1dd3808: goto L1dd3808;
        case 0x1dd3828: goto L1dd3828;
        case 0x1dd383c: goto L1dd383c;
        case 0x1dd3858: goto L1dd3858;
        case 0x1dd3894: goto L1dd3894;
        case 0x1dd38b4: goto L1dd38b4;
        case 0x1dd38c8: goto L1dd38c8;
        case 0x1dd38e4: goto L1dd38e4;
        case 0x1dd3924: goto L1dd3924;
        case 0x1dd3944: goto L1dd3944;
        case 0x1dd3958: goto L1dd3958;
        case 0x1dd3974: goto L1dd3974;
        case 0x1dd39ac: goto L1dd39ac;
        case 0x1dd39cc: goto L1dd39cc;
        case 0x1dd39e0: goto L1dd39e0;
        case 0x1dd39fc: goto L1dd39fc;
        case 0x1dd3a38: goto L1dd3a38;
        case 0x1dd3a58: goto L1dd3a58;
        case 0x1dd3a6c: goto L1dd3a6c;
        case 0x1dd3a88: goto L1dd3a88;
        case 0x1dd3ac8: goto L1dd3ac8;
        case 0x1dd3ae8: goto L1dd3ae8;
        case 0x1dd3afc: goto L1dd3afc;
        case 0x1dd3b18: goto L1dd3b18;
        case 0x1dd3b50: goto L1dd3b50;
        case 0x1dd3b70: goto L1dd3b70;
        case 0x1dd3b84: goto L1dd3b84;
        case 0x1dd3ba0: goto L1dd3ba0;
        case 0x1dd3bdc: goto L1dd3bdc;
        case 0x1dd3bfc: goto L1dd3bfc;
        case 0x1dd3c10: goto L1dd3c10;
        case 0x1dd3c2c: goto L1dd3c2c;
        case 0x1dd3c48: goto L1dd3c48;
        case 0x1dd3c78: goto L1dd3c78;
        case 0x1dd3c98: goto L1dd3c98;
        case 0x1dd3cac: goto L1dd3cac;
        case 0x1dd3ccc: goto L1dd3ccc;
        case 0x1dd3cd8: goto L1dd3cd8;
        case 0x1dd3ce8: goto L1dd3ce8;
        case 0x1dd3d00: goto L1dd3d00;
        case 0x1dd3d08: goto L1dd3d08;
        case 0x1dd3d18: goto L1dd3d18;
        case 0x1dd3d30: goto L1dd3d30;
        case 0x1dd3d3c: goto L1dd3d3c;
        case 0x1dd3d4c: goto L1dd3d4c;
        case 0x1dd3d64: goto L1dd3d64;
        case 0x1dd3d6c: goto L1dd3d6c;
        case 0x1dd3d78: goto L1dd3d78;
        case 0x1dd3d84: goto L1dd3d84;
        case 0x1dd3de4: goto L1dd3de4;
        default: break;
        }
        call.open(0x4a0, saves);
        r[2].ud[0] = 0x1de0000;
        r[2].ud[0] = 0x1ddbc00;
        r[3].ud[0] = sx(call.sp() + 0x30);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        r[2].ud[0] = 0x1de0000;
        r[2].ud[0] = 0x1ddbc10;
        r[3].ud[0] = sx(call.sp() + 0x40);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        r[2].ud[0] = 0x1de0000;
        r[2].ud[0] = 0x1ddbc20;
        r[3].ud[0] = sx(call.sp() + 0x50);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddbc30;
        r[4].ud[0] = sx(call.sp() + 0xa0);
        r[3].ud[0] = 4;
        for (;;)
        {
        L1dd2c6c:
            lq(call.ram, r[5].uw[0], &r[2]);
            r[5].ud[0] = sx(r[5].uw[0] + 0x10);
            r[3].ud[0] = sx(r[3].uw[0] - 0x1);
            sq(call.ram, r[4].uw[0], &r[2]);
            r[4].ud[0] = sx(r[4].uw[0] + 0x10);
            if (sd(r[3].ud[0]) <= 0)
                break;
            if (call.checkpoint(32, 0x1dd2c6c))
                return;
        }
        r[2].ud[0] = 0x1de0000;
        r[2].ud[0] = 0x1ddbc70;
        r[3].ud[0] = sx(call.sp() + 0xe0);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        r[2].ud[0] = 0x1de0000;
        r[2].ud[0] = 0x1ddbc80;
        r[3].ud[0] = sx(call.sp() + 0xf0);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        r[2].ud[0] = 0x1de0000;
        r[2].ud[0] = 0x1ddbc90;
        r[3].ud[0] = sx(call.sp() + 0x100);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddbca0;
        r[4].ud[0] = sx(call.sp() + 0x150);
        r[3].ud[0] = 4;
        for (;;)
        {
        L1dd2cd4:
            lq(call.ram, r[5].uw[0], &r[2]);
            r[5].ud[0] = sx(r[5].uw[0] + 0x10);
            r[3].ud[0] = sx(r[3].uw[0] - 0x1);
            sq(call.ram, r[4].uw[0], &r[2]);
            r[4].ud[0] = sx(r[4].uw[0] + 0x10);
            if (sd(r[3].ud[0]) <= 0)
                break;
            if (call.checkpoint(32, 0x1dd2cd4))
                return;
        }
        r[2].ud[0] = 0x1de0000;
        r[2].ud[0] = 0x1ddbce0;
        r[3].ud[0] = sx(call.sp() + 0x190);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        r[3].ud[0] = sx(w.titleMode);
        if (r[3].ud[0] != 0)
        {
            r[2].ud[0] = 6;
            if (r[3].ud[0] != r[2].ud[0])
                goto L1dd2d34;
            r[2].ud[0] = 0x1e60000;
            r[4].ud[0] = 0x1e5df40;
            if (call.callGuest(8, 0x1dd50c0, 0x1dd2d2c)) // CCursol::GetSelect
                return;
        L1dd2d2c:
            if (r[2].ud[0] != 0)
            {
            L1dd2d34:
                r[3].ud[0] = sx(w.titleMode);
                r[2].ud[0] = 7;
                if (r[3].ud[0] != r[2].ud[0])
                    goto L1dd2d6c;
            }
        }
        r[4].ud[0] = sx(call.gpRelative(-0x63c8));
        r[5].ud[0] = 0x80;
        if (call.callGuest(8, 0x1dd51f0, 0x1dd2d54)) // CSc::Get
            return;
    L1dd2d54:
        f[0] = bozo::ps2f::fromInt(r[2].uw[0]);
        word(call, call.sp() + 0x19c) = f[0];
        goto L1dd2d74;
    L1dd2d6c:
        r[2].ud[0] = 0x43000000;
        word(call, call.sp() + 0x19c) = r[2].uw[0];
    L1dd2d74:
        r[4].ud[0] = sx(call.sp() + 0x190);
        if (call.callGuest(8, 0x12dd00, 0x1dd2d80)) // MGSetAmbient
            return;
    L1dd2d80:
        r[4].ud[0] = sx(call.sp() + 0x30);
        r[5] = r[4];
        if (call.callGuest(8, 0x121648, 0x1dd2d90)) // sceVu0Normalize
            return;
    L1dd2d90:
        r[4].ud[0] = sx(call.sp() + 0x40);
        r[5] = r[4];
        if (call.callGuest(8, 0x121648, 0x1dd2da0)) // sceVu0Normalize
            return;
    L1dd2da0:
        r[4].ud[0] = sx(call.sp() + 0x50);
        r[5] = r[4];
        if (call.callGuest(8, 0x121648, 0x1dd2db0)) // sceVu0Normalize
            return;
    L1dd2db0:
        r[4].ud[0] = sx(call.sp() + 0x60);
        r[5].ud[0] = sx(call.sp() + 0x30);
        r[6].ud[0] = sx(call.sp() + 0x40);
        r[7].ud[0] = sx(call.sp() + 0x50);
        if (call.callGuest(8, 0x121c68, 0x1dd2dc8)) // sceVu0NormalLightMatrix
            return;
    L1dd2dc8:
        r[4].ud[0] = sx(call.sp() + 0x60);
        r[5].ud[0] = sx(call.sp() + 0xa0);
        if (call.callGuest(8, 0x12dc20, 0x1dd2dd8)) // MGSetPLight
            return;
    L1dd2dd8:
        r[3].ud[0] = sx(w.titleMode);
        r[2].ud[0] = 9;
        if (r[3].ud[0] != r[2].ud[0])
        {
            r[2].ud[0] = 0xe;
            if (r[3].ud[0] != r[2].ud[0])
            {
                if (call.callGuest(8, 0x12e280, 0x1dd2dfc)) // GetVif1Packet
                    return;
            L1dd2dfc:
                r[3].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                r[5] = r[2];
                r[6] = {};
                if (call.callGuest(8, 0x133070, 0x1dd2e14)) // CTextureManager::ReloadTexture
                    return;
            L1dd2e14:
                r[1].ud[0] = 0x1de0000;
                f[1] = bozo::fadd(call.ctx, titleRot(call.ram).y, gpWord(call, -0x7f5c));
                r[1].ud[0] = 0x1de0000;
                titleRot(call.ram).y = f[1];
                f[0] = gpWord(call, -0x7e54);
                {
                    const bool c = bozo::ps2f::le(f[1], f[0]);
                    call.leaveCondition(c);
                    if (c)
                        goto L1dd2e58;
                }
                r[1].ud[0] = 0x1de0000;
                f[1] = titleRot(call.ram).y;
                f[0] = bozo::fsub(call.ctx, f[1], gpWord(call, -0x7e50));
                r[1].ud[0] = 0x1de0000;
                titleRot(call.ram).y = f[0];
            L1dd2e58:
                r[4].ud[0] = sx(w.titleModel);
                r[1].ud[0] = 0x1de0000;
                f[12] = titleRot(call.ram).x;
                r[1].ud[0] = 0x1de0000;
                f[13] = titleRot(call.ram).y;
                r[1].ud[0] = 0x1de0000;
                f[14] = titleRot(call.ram).z;
                if (call.callGuest(8, 0x128dc0, 0x1dd2e7c)) // CFrame::SetRotation
                    return;
            L1dd2e7c:
                r[4].ud[0] = sx(w.titleModel);
                if (call.callGuest(8, 0x12ed80, 0x1dd2e88)) // MGDraw
                    return;
            }
        }
    L1dd2e88:
        r[3].ud[0] = sx(w.titleMode);
        r[2].ud[0] = 9;
        if (r[3].ud[0] != r[2].ud[0])
        {
            r[2].ud[0] = 0xe;
            if (r[3].ud[0] != r[2].ud[0])
            {
                if (call.callGuest(8, 0x12e280, 0x1dd2eac)) // GetVif1Packet
                    return;
            L1dd2eac:
                r[3].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                r[5] = r[2];
                r[6].ud[0] = 1;
                if (call.callGuest(8, 0x133070, 0x1dd2ec4)) // CTextureManager::ReloadTexture
                    return;
            L1dd2ec4:
                r[3].ud[0] = sx(w.titleMode);
                if (r[3].ud[0] != 0)
                {
                    r[2].ud[0] = 6;
                    if (r[3].ud[0] != r[2].ud[0])
                        goto L1dd2ef4;
                    r[2].ud[0] = 0x1e60000;
                    r[4].ud[0] = 0x1e5df40;
                    if (call.callGuest(8, 0x1dd50c0, 0x1dd2eec)) // CCursol::GetSelect
                        return;
                L1dd2eec:
                    if (r[2].ud[0] != 0)
                    {
                    L1dd2ef4:
                        r[3].ud[0] = sx(w.titleMode);
                        r[2].ud[0] = 7;
                        if (r[3].ud[0] != r[2].ud[0])
                            goto L1dd2f2c;
                    }
                }
                r[4].ud[0] = sx(call.gpRelative(-0x63c8));
                r[5].ud[0] = 0x64;
                if (call.callGuest(8, 0x1dd51f0, 0x1dd2f14)) // CSc::Get
                    return;
            L1dd2f14:
                f[0] = bozo::ps2f::fromInt(r[2].uw[0]);
                word(call, call.sp() + 0x19c) = f[0];
                goto L1dd2f34;
            L1dd2f2c:
                r[2].ud[0] = 0x42c80000;
                word(call, call.sp() + 0x19c) = r[2].uw[0];
            L1dd2f34:
                r[4].ud[0] = sx(call.sp() + 0x190);
                if (call.callGuest(8, 0x12dd00, 0x1dd2f40)) // MGSetAmbient
                    return;
            L1dd2f40:
                r[2].ud[0] = 0x1e50000;
                r[4].ud[0] = 0x1e51be0;
                if (call.callGuest(8, 0x139310, 0x1dd2f50)) // CCharacter::Draw
                    return;
            }
        }
    L1dd2f50:
        r[2].ud[0] = sx(w.titleMode);
        if (r[2].ud[0] == 0)
        {
            r[4].ud[0] = sx(call.gpRelative(-0x63c8));
            r[5].ud[0] = 0x80;
            if (call.callGuest(8, 0x1dd51f0, 0x1dd2f6c)) // CSc::Get
                return;
        L1dd2f6c:
            r[2].ud[0] = sd(r[2].ud[0]) < 4 ? 1 : 0;
            if (r[2].ud[0] != 0)
                goto L1dd3200;
        }
        r[4].ud[0] = sx(call.sp() + 0x480);
        if (call.callGuest(8, 0x12edf0, 0x1dd2f84)) // MGSetGsTEST
            return;
    L1dd2f84:
        r[5].ud[0] = DC_MEMBER(GsTestFields, alphaFail, call.ram, call.sp() + 0x481);
        r[4].ud[0] = 0 & 0x1;
        r[2].ud[0] = (r[5].ud[0] & sx(0xffffffbf)) | sx(r[4].uw[0] << 6);
        DC_MEMBER(GsTestFields, alphaFail, call.ram, call.sp() + 0x481) = static_cast<uint8_t>(r[2].uw[0]);
        r[3].ud[0] = DC_MEMBER(GsTestFields, alphaTest, call.ram, call.sp() + 0x480);
        r[2].ud[0] = (r[3].ud[0] & sx(0xfffffffe)) | r[4].ud[0];
        DC_MEMBER(GsTestFields, alphaTest, call.ram, call.sp() + 0x480) = static_cast<uint8_t>(r[2].uw[0]);
        r[4].ud[0] = sx(call.sp() + 0x480);
        if (call.callGuest(8, 0x12edf0, 0x1dd2fc0)) // MGSetGsTEST
            return;
    L1dd2fc0:
        r[4].ud[0] = 1;
        if (call.callGuest(8, 0x15bc10, 0x1dd2fcc)) // setbilinear
            return;
    L1dd2fcc:
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x210) = 1;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x214) = 0;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x218) = 0x27f;
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x21c) = 0x2d;
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x200) = 0;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x204) = 0;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x208) = 0x280;
        r[2].ud[0] = 0x55;
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x20c) = r[2].uw[0];
        if (call.callGuest(8, 0x12e280, 0x1dd3008)) // GetVif1Packet
            return;
    L1dd3008:
        r[16] = r[2];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0e90;
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x1dd3028)) // CTextureManager::GetTexture
            return;
    L1dd3028:
        r[4] = r[16];
        r[5] = r[2];
        r[6].ud[0] = sx(call.sp() + 0x200);
        r[7].ud[0] = sx(call.sp() + 0x210);
        r[8].ud[0] = 0x70;
        if (call.callGuest(8, 0x15c310, 0x1dd3044)) // set2DSprite
            return;
    L1dd3044:
        r[16].ud[0] = 1;
        goto L1dd30e8;
        for (;;)
        {
        L1dd3050:
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x230) = 1;
            r[3].ud[0] = sx((r[16].uw[0] << 3) - r[16].uw[0]);
            r[3].ud[0] = sx((r[3].uw[0] << 2) - r[3].uw[0]);
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x234) = r[3].uw[0] << 1;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x238) = 0x27f;
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x23c) = 0x2d;
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x220) = 0;
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x224) = (r[3].uw[0] << 2) + 0x1;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x228) = 0x280;
            r[2].ud[0] = 0x54;
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x22c) = r[2].uw[0];
            if (call.callGuest(8, 0x12e280, 0x1dd30a8)) // GetVif1Packet
                return;
        L1dd30a8:
            r[17] = r[2];
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[2].ud[0] = 0x1de0000;
            r[5].ud[0] = 0x1de0e90;
            r[6].ud[0] = sx(0xffffffff);
            if (call.callGuest(8, 0x1312d0, 0x1dd30c8)) // CTextureManager::GetTexture
                return;
        L1dd30c8:
            r[4] = r[17];
            r[5] = r[2];
            r[6].ud[0] = sx(call.sp() + 0x220);
            r[7].ud[0] = sx(call.sp() + 0x230);
            r[8].ud[0] = 0x72;
            if (call.callGuest(8, 0x15c310, 0x1dd30e4)) // set2DSprite
                return;
        L1dd30e4:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1dd30e8:
            r[2].ud[0] = sd(r[16].ud[0]) < 4 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1dd3050))
                return;
        }
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x250) = 1;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x254) = 0xa7;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x258) = 0x27f;
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x25c) = 0x39;
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x240) = 0;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x244) = 0x150;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x248) = 0x280;
        r[2].ud[0] = 0x69;
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x24c) = r[2].uw[0];
        if (call.callGuest(8, 0x12e280, 0x1dd3138)) // GetVif1Packet
            return;
    L1dd3138:
        r[16] = r[2];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0e90;
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x1dd3158)) // CTextureManager::GetTexture
            return;
    L1dd3158:
        r[4] = r[16];
        r[5] = r[2];
        r[6].ud[0] = sx(call.sp() + 0x240);
        r[7].ud[0] = sx(call.sp() + 0x250);
        r[8].ud[0] = 0x72;
        if (call.callGuest(8, 0x15c310, 0x1dd3174)) // set2DSprite
            return;
    L1dd3174:
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x270) = 1;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x274) = 0xdc;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x278) = 0x27f;
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x27c) = 3;
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x260) = 0;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x264) = 0x1b8;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x268) = 0x280;
        r[2].ud[0] = 8;
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x26c) = r[2].uw[0];
        if (call.callGuest(8, 0x12e280, 0x1dd31b8)) // GetVif1Packet
            return;
    L1dd31b8:
        r[16] = r[2];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0e90;
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x1dd31d8)) // CTextureManager::GetTexture
            return;
    L1dd31d8:
        r[4] = r[16];
        r[5] = r[2];
        r[6].ud[0] = sx(call.sp() + 0x260);
        r[7].ud[0] = sx(call.sp() + 0x270);
        r[8].ud[0] = 0x72;
        if (call.callGuest(8, 0x15c310, 0x1dd31f4)) // set2DSprite
            return;
    L1dd31f4:
        r[4] = {};
        if (call.callGuest(8, 0x12edf0, 0x1dd3200)) // MGSetGsTEST
            return;
    L1dd3200:
        r[4].ud[0] = sx(call.sp() + 0x488);
        if (call.callGuest(8, 0x12f130, 0x1dd320c)) // MGGetFBuffTex
            return;
    L1dd320c:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0e90;
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x1dd3228)) // CTextureManager::GetTexture
            return;
    L1dd3228:
        r[6].ud[0] = sx(call.sp() + 0x490);
        DC_FIELD(GsTex0Reg, value, call.ram, r[6].uw[0]) = DC_FIELD(CTexture, tex0, call.ram, r[2].uw[0]);
        r[4].ud[0] = half(call, call.sp() + 0x48a);
        r[3].ud[0] = 0 + 0x10;
        r[2].ud[0] = (r[4].ud[0] & sx(0xfffffc0f)) | r[3].ud[0];
        half(call, call.sp() + 0x48a) = static_cast<uint16_t>(r[2].uw[0]);
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x290) = 0;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x294) = 0;
        r[3].ud[0] = 0x2800;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x298) = r[3].uw[0];
        r[2].ud[0] = 0xe00;
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x29c) = r[2].uw[0];
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x280) = 0;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x284) = 0;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x288) = r[3].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x28c) = r[2].uw[0];
        r[4].ud[0] = sx(call.sp() + 0x488);
        r[5].ud[0] = sx(call.sp() + 0x280);
        r[7].ud[0] = sx(call.sp() + 0x290);
        if (call.callGuest(8, 0x12f430, 0x1dd3288)) // MGStretchMoveImage
            return;
    L1dd3288:
        r[4] = {};
        if (call.callGuest(8, 0x12fd30, 0x1dd3294)) // MGClearZBuffer
            return;
    L1dd3294:
        r[3].ud[0] = sx(w.titleMode);
        r[2].ud[0] = 0xd;
        if (r[3].ud[0] == r[2].ud[0])
            goto L1dd3d44;
        r[2].ud[0] = 0xb;
        if (r[3].ud[0] == r[2].ud[0])
            goto L1dd3d10;
        r[2].ud[0] = 9;
        if (r[3].ud[0] == r[2].ud[0])
            goto L1dd3ce0;
        r[2].ud[0] = 7;
        if (r[3].ud[0] != r[2].ud[0])
        {
            r[2].ud[0] = 6;
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = 5;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    r[2].ud[0] = 4;
                    if (r[3].ud[0] != r[2].ud[0])
                    {
                        r[2].ud[0] = 1;
                        if (r[3].ud[0] != r[2].ud[0])
                        {
                            r[2].ud[0] = 3;
                            if (r[3].ud[0] != r[2].ud[0])
                            {
                                goto L1dd3d6c;
                            }
                        }
                    }
                }
            }
        }
        r[4].ud[0] = sx(call.sp() + 0xe0);
        r[5] = r[4];
        if (call.callGuest(8, 0x121648, 0x1dd331c)) // sceVu0Normalize
            return;
    L1dd331c:
        r[4].ud[0] = sx(call.sp() + 0xf0);
        r[5] = r[4];
        if (call.callGuest(8, 0x121648, 0x1dd332c)) // sceVu0Normalize
            return;
    L1dd332c:
        r[4].ud[0] = sx(call.sp() + 0x100);
        r[5] = r[4];
        if (call.callGuest(8, 0x121648, 0x1dd333c)) // sceVu0Normalize
            return;
    L1dd333c:
        r[4].ud[0] = sx(call.sp() + 0x110);
        r[5].ud[0] = sx(call.sp() + 0xe0);
        r[6].ud[0] = sx(call.sp() + 0xf0);
        r[7].ud[0] = sx(call.sp() + 0x100);
        if (call.callGuest(8, 0x121c68, 0x1dd3354)) // sceVu0NormalLightMatrix
            return;
    L1dd3354:
        r[4].ud[0] = sx(call.sp() + 0x110);
        r[5].ud[0] = sx(call.sp() + 0x150);
        if (call.callGuest(8, 0x12dc20, 0x1dd3364)) // MGSetPLight
            return;
    L1dd3364:
        r[2].ud[0] = 0x1e60000;
        r[4].ud[0] = 0x1e5dee0;
        r[1].ud[0] = 0x1e50000;
        f[12] = titleLogo(call.ram).motionFrame;
        if (call.callGuest(8, 0x1dd3fc0, 0x1dd337c)) // CLogo::Sparkdraw
            return;
    L1dd337c:
        r[2].ud[0] = 0x1e60000;
        r[4].ud[0] = 0x1e5dee0;
        if (call.callGuest(8, 0x1dd4290, 0x1dd338c)) // CLogo::Draw
            return;
    L1dd338c:
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x2b0) = 0;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x2b4) = 0;
        r[4].ud[0] = 0x120;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x2b8) = r[4].uw[0];
        r[3].ud[0] = 0xaa;
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x2bc) = r[3].uw[0];
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x2a0) = 0;
        r[2].ud[0] = 0x3e;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x2a4) = r[2].uw[0];
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x2a8) = r[4].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x2ac) = r[3].uw[0];
        if (call.callGuest(8, 0x12e280, 0x1dd33c0)) // GetVif1Packet
            return;
    L1dd33c0:
        r[17] = r[2];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0ea0;
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x1dd33e0)) // CTextureManager::GetTexture
            return;
    L1dd33e0:
        r[16] = r[2];
        r[4].ud[0] = sx(call.gpRelative(-0x63c8));
        r[5].ud[0] = sx(w.titleLogoAlpha);
        if (call.callGuest(8, 0x1dd51f0, 0x1dd33f4)) // CSc::Get
            return;
    L1dd33f4:
        r[8].ud[0] = r[2].ud[0] & 0xff;
        r[4] = r[17];
        r[5] = r[16];
        r[6].ud[0] = sx(call.sp() + 0x2a0);
        r[7].ud[0] = sx(call.sp() + 0x2b0);
        if (call.callGuest(8, 0x15c310, 0x1dd3410)) // set2DSprite
            return;
    L1dd3410:
        r[5].ud[0] = 0x120;
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x2d0) = r[5].uw[0];
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x2d4) = 0x32;
        r[4].ud[0] = 0x48;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x2d8) = r[4].uw[0];
        r[3].ud[0] = 0xbe;
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x2dc) = r[3].uw[0];
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x2c0) = r[5].uw[0];
        r[2].ud[0] = 0x70;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x2c4) = r[2].uw[0];
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x2c8) = r[4].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x2cc) = r[3].uw[0];
        if (call.callGuest(8, 0x12e280, 0x1dd344c)) // GetVif1Packet
            return;
    L1dd344c:
        r[17] = r[2];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0ea0;
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x1dd346c)) // CTextureManager::GetTexture
            return;
    L1dd346c:
        r[16] = r[2];
        r[4].ud[0] = sx(call.gpRelative(-0x63c8));
        r[5].ud[0] = sx(w.titleLogoAlpha);
        if (call.callGuest(8, 0x1dd51f0, 0x1dd3480)) // CSc::Get
            return;
    L1dd3480:
        r[8].ud[0] = r[2].ud[0] & 0xff;
        r[4] = r[17];
        r[5] = r[16];
        r[6].ud[0] = sx(call.sp() + 0x2c0);
        r[7].ud[0] = sx(call.sp() + 0x2d0);
        if (call.callGuest(8, 0x15c310, 0x1dd349c)) // set2DSprite
            return;
    L1dd349c:
        r[5].ud[0] = 0x168;
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x2f0) = r[5].uw[0];
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x2f4) = 0x50;
        r[4].ud[0] = 0x19c;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x2f8) = r[4].uw[0];
        r[3].ud[0] = 0xa0;
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x2fc) = r[3].uw[0];
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x2e0) = r[5].uw[0];
        r[2].ud[0] = 0x8e;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x2e4) = r[2].uw[0];
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x2e8) = r[4].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x2ec) = r[3].uw[0];
        if (call.callGuest(8, 0x12e280, 0x1dd34d8)) // GetVif1Packet
            return;
    L1dd34d8:
        r[17] = r[2];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0ea0;
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x1dd34f8)) // CTextureManager::GetTexture
            return;
    L1dd34f8:
        r[16] = r[2];
        r[4].ud[0] = sx(call.gpRelative(-0x63c8));
        r[5].ud[0] = sx(w.titleLogoAlpha);
        if (call.callGuest(8, 0x1dd51f0, 0x1dd350c)) // CSc::Get
            return;
    L1dd350c:
        r[8].ud[0] = r[2].ud[0] & 0xff;
        r[4] = r[17];
        r[5] = r[16];
        r[6].ud[0] = sx(call.sp() + 0x2e0);
        r[7].ud[0] = sx(call.sp() + 0x2f0);
        if (call.callGuest(8, 0x15c310, 0x1dd3528)) // set2DSprite
            return;
    L1dd3528:
        r[4].ud[0] = sx(call.gpRelative(-0x63c8));
        r[5].ud[0] = 0x80;
        if (call.callGuest(8, 0x1dd51f0, 0x1dd3538)) // CSc::Get
            return;
    L1dd3538:
        f[0] = bozo::ps2f::fromInt(r[2].uw[0]);
        word(call, call.sp() + 0x19c) = f[0];
        r[4].ud[0] = sx(call.sp() + 0x190);
        if (call.callGuest(8, 0x12dd00, 0x1dd3554)) // MGSetAmbient
            return;
    L1dd3554:
        r[4].ud[0] = sx(call.gpRelative(-0x63c8));
        r[5].ud[0] = 0x80;
        if (call.callGuest(8, 0x1dd51f0, 0x1dd3564)) // CSc::Get
            return;
    L1dd3564:
        r[3].ud[0] = 0x80;
        if (r[2].ud[0] == r[3].ud[0])
        {
            r[2].ud[0] = 0x1e60000;
            r[4].ud[0] = 0x1e5de70;
            if (call.callGuest(8, 0x1dd4760, 0x1dd3580)) // CSprite::Draw
                return;
        }
    L1dd3580:
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x310) = 0;
        r[4].ud[0] = 0x40;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x314) = r[4].uw[0];
        r[3].ud[0] = 0x200;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x318) = r[3].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x31c) = r[4].uw[0];
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x300) = r[4].uw[0];
        r[2].ud[0] = 0x16a;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x304) = r[2].uw[0];
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x308) = r[3].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x30c) = r[4].uw[0];
        if (call.callGuest(8, 0x12e280, 0x1dd35b4)) // GetVif1Packet
            return;
    L1dd35b4:
        r[17] = r[2];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0ea8;
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x1dd35d4)) // CTextureManager::GetTexture
            return;
    L1dd35d4:
        r[16] = r[2];
        r[4].ud[0] = sx(call.gpRelative(-0x63c8));
        r[5].ud[0] = sx(w.titleScene);
        if (call.callGuest(8, 0x1dd51f0, 0x1dd35e8)) // CSc::Get
            return;
    L1dd35e8:
        r[8].ud[0] = r[2].ud[0] & 0xff;
        r[4] = r[17];
        r[5] = r[16];
        r[6].ud[0] = sx(call.sp() + 0x300);
        r[7].ud[0] = sx(call.sp() + 0x310);
        if (call.callGuest(8, 0x15c310, 0x1dd3604)) // set2DSprite
            return;
    L1dd3604:
        r[3].ud[0] = sx(w.titleMode);
        r[2].ud[0] = 3;
        if (r[3].ud[0] == r[2].ud[0])
        {
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x330) = 0;
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x334) = 0;
            r[4].ud[0] = 0x200;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x338) = r[4].uw[0];
            r[3].ud[0] = 0x40;
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x33c) = r[3].uw[0];
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x320) = r[3].uw[0];
            r[2].ud[0] = 0x128;
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x324) = r[2].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x328) = r[4].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x32c) = r[3].uw[0];
            if (call.callGuest(8, 0x12e280, 0x1dd3648)) // GetVif1Packet
                return;
        L1dd3648:
            r[17] = r[2];
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[2].ud[0] = 0x1de0000;
            r[5].ud[0] = 0x1de0ea8;
            r[6].ud[0] = sx(0xffffffff);
            if (call.callGuest(8, 0x1312d0, 0x1dd3668)) // CTextureManager::GetTexture
                return;
        L1dd3668:
            r[16] = r[2];
            r[4].ud[0] = sx(call.gpRelative(-0x63c8));
            r[5].ud[0] = sx(w.titleSceneB);
            if (call.callGuest(8, 0x1dd51f0, 0x1dd367c)) // CSc::Get
                return;
        L1dd367c:
            r[8].ud[0] = r[2].ud[0] & 0xff;
            r[4] = r[17];
            r[5] = r[16];
            r[6].ud[0] = sx(call.sp() + 0x320);
            r[7].ud[0] = sx(call.sp() + 0x330);
            if (call.callGuest(8, 0x15c310, 0x1dd3698)) // set2DSprite
                return;
        L1dd3698:
        }
        else
        {
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(w.titleFlagB));
            if (r[2].ud[0] == 0)
            {
                w.titleSceneE = 0x80;
                r[2].ud[0] = 1;
                w.titleFlagB = static_cast<uint8_t>(r[2].uw[0]);
            }
            r[2].ud[0] = w.titleFlag;
            if (r[2].ud[0] != 0)
            {
                r[3].ud[0] = sx(w.titleOut);
                r[2].ud[0] = 3;
                bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                r[2].ud[0] = call.ctx->hi;
                if (r[2].ud[0] == 0)
                {
                    r[2].ud[0] = 0x20;
                    w.titleSceneE = r[2].uw[0];
                    goto L1dd3710;
                }
                r[2].ud[0] = 0x80;
                w.titleSceneE = r[2].uw[0];
            }
            else
            {
                r[2].ud[0] = 0x80;
                w.titleSceneE = r[2].uw[0];
            }
        L1dd3710:
            r[2].ud[0] = 0x1e60000;
            r[4].ud[0] = 0x1e5df40;
            if (call.callGuest(8, 0x1dd50c0, 0x1dd3720)) // CCursol::GetSelect
                return;
        L1dd3720:
            r[3].ud[0] = 2;
            if (r[2].ud[0] != r[3].ud[0])
            {
                r[3].ud[0] = 1;
                if (r[2].ud[0] != r[3].ud[0])
                {
                    if (r[2].ud[0] != 0)
                    {
                        goto L1dd3c2c;
                    }
                    DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x350) = 0;
                    DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x354) = 0;
                    r[4].ud[0] = 0x100;
                    DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x358) = r[4].uw[0];
                    r[3].ud[0] = 0x20;
                    DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x35c) = r[3].uw[0];
                    DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x340) = 0xc1;
                    r[2].ud[0] = 0x118;
                    DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x344) = r[2].uw[0];
                    DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x348) = r[4].uw[0];
                    DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x34c) = r[3].uw[0];
                    if (call.callGuest(8, 0x12e280, 0x1dd3780)) // GetVif1Packet
                        return;
                L1dd3780:
                    r[17] = r[2];
                    r[2].ud[0] = 0x1c70000;
                    r[4].ud[0] = 0x1c75870;
                    r[2].ud[0] = 0x1de0000;
                    r[5].ud[0] = 0x1de0eb0;
                    r[6].ud[0] = sx(0xffffffff);
                    if (call.callGuest(8, 0x1312d0, 0x1dd37a0)) // CTextureManager::GetTexture
                        return;
                L1dd37a0:
                    r[16] = r[2];
                    r[4].ud[0] = sx(call.gpRelative(-0x63c8));
                    r[5].ud[0] = sx(w.titleSceneE);
                    if (call.callGuest(8, 0x1dd51f0, 0x1dd37b4)) // CSc::Get
                        return;
                L1dd37b4:
                    r[8].ud[0] = r[2].ud[0] & 0xff;
                    r[4] = r[17];
                    r[5] = r[16];
                    r[6].ud[0] = sx(call.sp() + 0x340);
                    r[7].ud[0] = sx(call.sp() + 0x350);
                    if (call.callGuest(8, 0x15c310, 0x1dd37d0)) // set2DSprite
                        return;
                L1dd37d0:
                    DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x370) = 0;
                    r[4].ud[0] = 0x20;
                    DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x374) = r[4].uw[0];
                    r[3].ud[0] = 0x100;
                    DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x378) = r[3].uw[0];
                    DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x37c) = r[4].uw[0];
                    DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x360) = 0xc1;
                    r[2].ud[0] = 0x138;
                    DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x364) = r[2].uw[0];
                    DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x368) = r[3].uw[0];
                    DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x36c) = r[4].uw[0];
                    if (call.callGuest(8, 0x12e280, 0x1dd3808)) // GetVif1Packet
                        return;
                L1dd3808:
                    r[17] = r[2];
                    r[2].ud[0] = 0x1c70000;
                    r[4].ud[0] = 0x1c75870;
                    r[2].ud[0] = 0x1de0000;
                    r[5].ud[0] = 0x1de0eb0;
                    r[6].ud[0] = sx(0xffffffff);
                    if (call.callGuest(8, 0x1312d0, 0x1dd3828)) // CTextureManager::GetTexture
                        return;
                L1dd3828:
                    r[16] = r[2];
                    r[4].ud[0] = sx(call.gpRelative(-0x63c8));
                    r[5].ud[0] = 0x20;
                    if (call.callGuest(8, 0x1dd51f0, 0x1dd383c)) // CSc::Get
                        return;
                L1dd383c:
                    r[8].ud[0] = r[2].ud[0] & 0xff;
                    r[4] = r[17];
                    r[5] = r[16];
                    r[6].ud[0] = sx(call.sp() + 0x360);
                    r[7].ud[0] = sx(call.sp() + 0x370);
                    if (call.callGuest(8, 0x15c310, 0x1dd3858)) // set2DSprite
                        return;
                L1dd3858:
                    DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x390) = 0;
                    DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x394) = 0x40;
                    r[4].ud[0] = 0x100;
                    DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x398) = r[4].uw[0];
                    r[3].ud[0] = 0x20;
                    DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x39c) = r[3].uw[0];
                    DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x380) = 0xc1;
                    r[2].ud[0] = 0x158;
                    DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x384) = r[2].uw[0];
                    DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x388) = r[4].uw[0];
                    DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x38c) = r[3].uw[0];
                    if (call.callGuest(8, 0x12e280, 0x1dd3894)) // GetVif1Packet
                        return;
                L1dd3894:
                    r[17] = r[2];
                    r[2].ud[0] = 0x1c70000;
                    r[4].ud[0] = 0x1c75870;
                    r[2].ud[0] = 0x1de0000;
                    r[5].ud[0] = 0x1de0eb0;
                    r[6].ud[0] = sx(0xffffffff);
                    if (call.callGuest(8, 0x1312d0, 0x1dd38b4)) // CTextureManager::GetTexture
                        return;
                L1dd38b4:
                    r[16] = r[2];
                    r[4].ud[0] = sx(call.gpRelative(-0x63c8));
                    r[5].ud[0] = 0x20;
                    if (call.callGuest(8, 0x1dd51f0, 0x1dd38c8)) // CSc::Get
                        return;
                L1dd38c8:
                    r[8].ud[0] = r[2].ud[0] & 0xff;
                    r[4] = r[17];
                    r[5] = r[16];
                    r[6].ud[0] = sx(call.sp() + 0x380);
                    r[7].ud[0] = sx(call.sp() + 0x390);
                    if (call.callGuest(8, 0x15c310, 0x1dd38e4)) // set2DSprite
                        return;
                L1dd38e4:
                    goto L1dd3c2c;
                }
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x3b0) = 0;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x3b4) = 0;
                r[4].ud[0] = 0x100;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x3b8) = r[4].uw[0];
                r[3].ud[0] = 0x20;
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x3bc) = r[3].uw[0];
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x3a0) = 0xc1;
                r[2].ud[0] = 0x118;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x3a4) = r[2].uw[0];
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x3a8) = r[4].uw[0];
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x3ac) = r[3].uw[0];
                if (call.callGuest(8, 0x12e280, 0x1dd3924)) // GetVif1Packet
                    return;
            L1dd3924:
                r[17] = r[2];
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                r[2].ud[0] = 0x1de0000;
                r[5].ud[0] = 0x1de0eb0;
                r[6].ud[0] = sx(0xffffffff);
                if (call.callGuest(8, 0x1312d0, 0x1dd3944)) // CTextureManager::GetTexture
                    return;
            L1dd3944:
                r[16] = r[2];
                r[4].ud[0] = sx(call.gpRelative(-0x63c8));
                r[5].ud[0] = 0x20;
                if (call.callGuest(8, 0x1dd51f0, 0x1dd3958)) // CSc::Get
                    return;
            L1dd3958:
                r[8].ud[0] = r[2].ud[0] & 0xff;
                r[4] = r[17];
                r[5] = r[16];
                r[6].ud[0] = sx(call.sp() + 0x3a0);
                r[7].ud[0] = sx(call.sp() + 0x3b0);
                if (call.callGuest(8, 0x15c310, 0x1dd3974)) // set2DSprite
                    return;
            L1dd3974:
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x3d0) = 0;
                r[4].ud[0] = 0x20;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x3d4) = r[4].uw[0];
                r[3].ud[0] = 0x100;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x3d8) = r[3].uw[0];
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x3dc) = r[4].uw[0];
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x3c0) = 0xc1;
                r[2].ud[0] = 0x138;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x3c4) = r[2].uw[0];
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x3c8) = r[3].uw[0];
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x3cc) = r[4].uw[0];
                if (call.callGuest(8, 0x12e280, 0x1dd39ac)) // GetVif1Packet
                    return;
            L1dd39ac:
                r[17] = r[2];
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                r[2].ud[0] = 0x1de0000;
                r[5].ud[0] = 0x1de0eb0;
                r[6].ud[0] = sx(0xffffffff);
                if (call.callGuest(8, 0x1312d0, 0x1dd39cc)) // CTextureManager::GetTexture
                    return;
            L1dd39cc:
                r[16] = r[2];
                r[4].ud[0] = sx(call.gpRelative(-0x63c8));
                r[5].ud[0] = sx(w.titleSceneE);
                if (call.callGuest(8, 0x1dd51f0, 0x1dd39e0)) // CSc::Get
                    return;
            L1dd39e0:
                r[8].ud[0] = r[2].ud[0] & 0xff;
                r[4] = r[17];
                r[5] = r[16];
                r[6].ud[0] = sx(call.sp() + 0x3c0);
                r[7].ud[0] = sx(call.sp() + 0x3d0);
                if (call.callGuest(8, 0x15c310, 0x1dd39fc)) // set2DSprite
                    return;
            L1dd39fc:
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x3f0) = 0;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x3f4) = 0x40;
                r[4].ud[0] = 0x100;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x3f8) = r[4].uw[0];
                r[3].ud[0] = 0x20;
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x3fc) = r[3].uw[0];
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x3e0) = 0xc1;
                r[2].ud[0] = 0x158;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x3e4) = r[2].uw[0];
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x3e8) = r[4].uw[0];
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x3ec) = r[3].uw[0];
                if (call.callGuest(8, 0x12e280, 0x1dd3a38)) // GetVif1Packet
                    return;
            L1dd3a38:
                r[17] = r[2];
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                r[2].ud[0] = 0x1de0000;
                r[5].ud[0] = 0x1de0eb0;
                r[6].ud[0] = sx(0xffffffff);
                if (call.callGuest(8, 0x1312d0, 0x1dd3a58)) // CTextureManager::GetTexture
                    return;
            L1dd3a58:
                r[16] = r[2];
                r[4].ud[0] = sx(call.gpRelative(-0x63c8));
                r[5].ud[0] = 0x20;
                if (call.callGuest(8, 0x1dd51f0, 0x1dd3a6c)) // CSc::Get
                    return;
            L1dd3a6c:
                r[8].ud[0] = r[2].ud[0] & 0xff;
                r[4] = r[17];
                r[5] = r[16];
                r[6].ud[0] = sx(call.sp() + 0x3e0);
                r[7].ud[0] = sx(call.sp() + 0x3f0);
                if (call.callGuest(8, 0x15c310, 0x1dd3a88)) // set2DSprite
                    return;
            L1dd3a88:
            }
            else
            {
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x410) = 0;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x414) = 0;
                r[4].ud[0] = 0x100;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x418) = r[4].uw[0];
                r[3].ud[0] = 0x20;
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x41c) = r[3].uw[0];
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x400) = 0xc1;
                r[2].ud[0] = 0x118;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x404) = r[2].uw[0];
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x408) = r[4].uw[0];
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x40c) = r[3].uw[0];
                if (call.callGuest(8, 0x12e280, 0x1dd3ac8)) // GetVif1Packet
                    return;
            L1dd3ac8:
                r[17] = r[2];
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                r[2].ud[0] = 0x1de0000;
                r[5].ud[0] = 0x1de0eb0;
                r[6].ud[0] = sx(0xffffffff);
                if (call.callGuest(8, 0x1312d0, 0x1dd3ae8)) // CTextureManager::GetTexture
                    return;
            L1dd3ae8:
                r[16] = r[2];
                r[4].ud[0] = sx(call.gpRelative(-0x63c8));
                r[5].ud[0] = 0x20;
                if (call.callGuest(8, 0x1dd51f0, 0x1dd3afc)) // CSc::Get
                    return;
            L1dd3afc:
                r[8].ud[0] = r[2].ud[0] & 0xff;
                r[4] = r[17];
                r[5] = r[16];
                r[6].ud[0] = sx(call.sp() + 0x400);
                r[7].ud[0] = sx(call.sp() + 0x410);
                if (call.callGuest(8, 0x15c310, 0x1dd3b18)) // set2DSprite
                    return;
            L1dd3b18:
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x430) = 0;
                r[4].ud[0] = 0x20;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x434) = r[4].uw[0];
                r[3].ud[0] = 0x100;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x438) = r[3].uw[0];
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x43c) = r[4].uw[0];
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x420) = 0xc1;
                r[2].ud[0] = 0x138;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x424) = r[2].uw[0];
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x428) = r[3].uw[0];
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x42c) = r[4].uw[0];
                if (call.callGuest(8, 0x12e280, 0x1dd3b50)) // GetVif1Packet
                    return;
            L1dd3b50:
                r[17] = r[2];
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                r[2].ud[0] = 0x1de0000;
                r[5].ud[0] = 0x1de0eb0;
                r[6].ud[0] = sx(0xffffffff);
                if (call.callGuest(8, 0x1312d0, 0x1dd3b70)) // CTextureManager::GetTexture
                    return;
            L1dd3b70:
                r[16] = r[2];
                r[4].ud[0] = sx(call.gpRelative(-0x63c8));
                r[5].ud[0] = 0x20;
                if (call.callGuest(8, 0x1dd51f0, 0x1dd3b84)) // CSc::Get
                    return;
            L1dd3b84:
                r[8].ud[0] = r[2].ud[0] & 0xff;
                r[4] = r[17];
                r[5] = r[16];
                r[6].ud[0] = sx(call.sp() + 0x420);
                r[7].ud[0] = sx(call.sp() + 0x430);
                if (call.callGuest(8, 0x15c310, 0x1dd3ba0)) // set2DSprite
                    return;
            L1dd3ba0:
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x450) = 0;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x454) = 0x40;
                r[4].ud[0] = 0x100;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x458) = r[4].uw[0];
                r[3].ud[0] = 0x20;
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x45c) = r[3].uw[0];
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x440) = 0xc1;
                r[2].ud[0] = 0x158;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x444) = r[2].uw[0];
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x448) = r[4].uw[0];
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x44c) = r[3].uw[0];
                if (call.callGuest(8, 0x12e280, 0x1dd3bdc)) // GetVif1Packet
                    return;
            L1dd3bdc:
                r[17] = r[2];
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                r[2].ud[0] = 0x1de0000;
                r[5].ud[0] = 0x1de0eb0;
                r[6].ud[0] = sx(0xffffffff);
                if (call.callGuest(8, 0x1312d0, 0x1dd3bfc)) // CTextureManager::GetTexture
                    return;
            L1dd3bfc:
                r[16] = r[2];
                r[4].ud[0] = sx(call.gpRelative(-0x63c8));
                r[5].ud[0] = sx(w.titleSceneE);
                if (call.callGuest(8, 0x1dd51f0, 0x1dd3c10)) // CSc::Get
                    return;
            L1dd3c10:
                r[8].ud[0] = r[2].ud[0] & 0xff;
                r[4] = r[17];
                r[5] = r[16];
                r[6].ud[0] = sx(call.sp() + 0x440);
                r[7].ud[0] = sx(call.sp() + 0x450);
                if (call.callGuest(8, 0x15c310, 0x1dd3c2c)) // set2DSprite
                    return;
            }
        L1dd3c2c:
            r[3].ud[0] = sx(w.titleMode);
            r[2].ud[0] = 7;
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[4] = {};
                if (call.callGuest(8, 0x15bc10, 0x1dd3c48)) // setbilinear
                    return;
            L1dd3c48:
                world().cursorVibeCnt = world().cursorVibeCnt + 0x1;
                r[2].ud[0] = 0x1de0000;
                r[2].ud[0] = 0x1ddbd00;
                r[3].ud[0] = sx(call.sp() + 0x1a0);
                lq(call.ram, r[2].uw[0], &r[2]);
                sq(call.ram, r[3].uw[0], &r[2]);
                r[2].ud[0] = 0x1e60000;
                r[4].ud[0] = 0x1e5df40;
                if (call.callGuest(8, 0x1dd50d0, 0x1dd3c78)) // CCursol::GetPos
                    return;
            L1dd3c78:
                r[17] = r[2];
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                r[2].ud[0] = 0x1de0000;
                r[5].ud[0] = 0x1de0eb8;
                r[6].ud[0] = sx(0xffffffff);
                if (call.callGuest(8, 0x1312d0, 0x1dd3c98)) // CTextureManager::GetTexture
                    return;
            L1dd3c98:
                r[16] = r[2];
                r[4].ud[0] = sx(call.gpRelative(-0x63c8));
                r[5].ud[0] = 0x80;
                if (call.callGuest(8, 0x1dd51f0, 0x1dd3cac)) // CSc::Get
                    return;
            L1dd3cac:
                r[4].ud[0] = 0xe1;
                r[5] = r[17];
                r[6] = r[16];
                r[7].ud[0] = sx(call.sp() + 0x1a0);
                r[8].ud[0] = 0x80;
                r[9] = r[2];
                if (call.callGuest(8, 0x216ed0, 0x1dd3ccc)) // DrawObjectVibe
                    return;
            L1dd3ccc:
                r[4].ud[0] = 1;
                if (call.callGuest(8, 0x15bc10, 0x1dd3cd8)) // setbilinear
                    return;
            L1dd3cd8:
                goto L1dd3d6c;
            L1dd3ce0:
                if (call.callGuest(8, 0x12e280, 0x1dd3ce8)) // GetVif1Packet
                    return;
            L1dd3ce8:
                r[3].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                r[5] = r[2];
                r[6].ud[0] = 2;
                if (call.callGuest(8, 0x133070, 0x1dd3d00)) // CTextureManager::ReloadTexture
                    return;
            L1dd3d00:
                if (call.callGuest(8, 0x23d580, 0x1dd3d08)) // OpeningBookDraw
                    return;
            L1dd3d08:
                goto L1dd3d6c;
            L1dd3d10:
                if (call.callGuest(8, 0x12e280, 0x1dd3d18)) // GetVif1Packet
                    return;
            L1dd3d18:
                r[3].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                r[5] = r[2];
                r[6].ud[0] = 2;
                if (call.callGuest(8, 0x133070, 0x1dd3d30)) // CTextureManager::ReloadTexture
                    return;
            L1dd3d30:
                r[4] = {};
                if (call.callGuest(8, 0x2203d0, 0x1dd3d3c)) // DrawMenuSave
                    return;
            L1dd3d3c:
                goto L1dd3d6c;
            L1dd3d44:
                if (call.callGuest(8, 0x12e280, 0x1dd3d4c)) // GetVif1Packet
                    return;
            L1dd3d4c:
                r[3].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                r[5] = r[2];
                r[6].ud[0] = 2;
                if (call.callGuest(8, 0x133070, 0x1dd3d64)) // CTextureManager::ReloadTexture
                    return;
            L1dd3d64:
                if (call.callGuest(8, 0x21f2b0, 0x1dd3d6c)) // DrawMenuOption
                    return;
            }
        }
    L1dd3d6c:
        r[4].ud[0] = sx(call.sp() + 0x498);
        if (call.callGuest(8, 0x12f1a0, 0x1dd3d78)) // MGGetFBuffBackTex
            return;
    L1dd3d78:
        r[4].ud[0] = sx(call.sp() + 0x1b0);
        if (call.callGuest(8, 0x130ef0, 0x1dd3d84)) // CTexture::CTexture
            return;
    L1dd3d84:
        DC_MEMBER(CTexture, tex0, call.ram, call.sp() + 0x1d8) = DC_MEMBER(GsTex0Reg, value, call.ram, call.sp() + 0x498);
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x470) = 0;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x474) = 0;
        r[3].ud[0] = 0x280;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x478) = r[3].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x47c) = 0xe0;
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x460) = 0;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x464) = 0;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x468) = r[3].uw[0];
        r[2].ud[0] = 0x1c0;
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x46c) = r[2].uw[0];
        r[4].ud[0] = 0;
        r[5].ud[0] = sx(call.sp() + 0x1b0);
        r[6].ud[0] = sx(call.sp() + 0x460);
        r[7].ud[0] = sx(call.sp() + 0x470);
        r[8].ud[0] = 0x80;
        r[9] = r[8];
        r[10] = r[8];
        r[11].ud[0] = 0x23;
        if (call.callGuest(8, 0x15c630, 0x1dd3de4)) // set2DSprite
            return;
    L1dd3de4:
        call.close(0x4a0, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dd2c10, 0x1dd2c6c, 0x1dd2cd4, 0x1dd2d2c, 0x1dd2d54, 0x1dd2d80, 0x1dd2d90, 0x1dd2da0,
                              0x1dd2db0, 0x1dd2dc8, 0x1dd2dd8, 0x1dd2dfc, 0x1dd2e14, 0x1dd2e7c, 0x1dd2e88, 0x1dd2eac,
                              0x1dd2ec4, 0x1dd2eec, 0x1dd2f14, 0x1dd2f40, 0x1dd2f50, 0x1dd2f6c, 0x1dd2f84, 0x1dd2fc0,
                              0x1dd2fcc, 0x1dd3008, 0x1dd3028, 0x1dd3044, 0x1dd30a8, 0x1dd30c8, 0x1dd30e4, 0x1dd3050,
                              0x1dd3138, 0x1dd3158, 0x1dd3174, 0x1dd31b8, 0x1dd31d8, 0x1dd31f4, 0x1dd3200, 0x1dd320c,
                              0x1dd3228, 0x1dd3288, 0x1dd3294, 0x1dd331c, 0x1dd332c, 0x1dd333c, 0x1dd3354, 0x1dd3364,
                              0x1dd337c, 0x1dd338c, 0x1dd33c0, 0x1dd33e0, 0x1dd33f4, 0x1dd3410, 0x1dd344c, 0x1dd346c,
                              0x1dd3480, 0x1dd349c, 0x1dd34d8, 0x1dd34f8, 0x1dd350c, 0x1dd3528, 0x1dd3538, 0x1dd3554,
                              0x1dd3564, 0x1dd3580, 0x1dd35b4, 0x1dd35d4, 0x1dd35e8, 0x1dd3604, 0x1dd3648, 0x1dd3668,
                              0x1dd367c, 0x1dd3698, 0x1dd3720, 0x1dd3780, 0x1dd37a0, 0x1dd37b4, 0x1dd37d0, 0x1dd3808,
                              0x1dd3828, 0x1dd383c, 0x1dd3858, 0x1dd3894, 0x1dd38b4, 0x1dd38c8, 0x1dd38e4, 0x1dd3924,
                              0x1dd3944, 0x1dd3958, 0x1dd3974, 0x1dd39ac, 0x1dd39cc, 0x1dd39e0, 0x1dd39fc, 0x1dd3a38,
                              0x1dd3a58, 0x1dd3a6c, 0x1dd3a88, 0x1dd3ac8, 0x1dd3ae8, 0x1dd3afc, 0x1dd3b18, 0x1dd3b50,
                              0x1dd3b70, 0x1dd3b84, 0x1dd3ba0, 0x1dd3bdc, 0x1dd3bfc, 0x1dd3c10, 0x1dd3c2c, 0x1dd3c48,
                              0x1dd3c78, 0x1dd3c98, 0x1dd3cac, 0x1dd3ccc, 0x1dd3cd8, 0x1dd3ce8, 0x1dd3d00, 0x1dd3d08,
                              0x1dd3d18, 0x1dd3d30, 0x1dd3d3c, 0x1dd3d4c, 0x1dd3d64, 0x1dd3d6c, 0x1dd3d78, 0x1dd3d84,
                              0x1dd3de4);

    // __sinit_title.cpp: the title overlay's statics built (its cameras, scenes and lights: their constructors and
    // destructors registered), the title's mode 0.
    DC_OVERLAY_ROUTINE(title, 0x1de1860, "__sinit_title.cpp", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1de1880: goto L1de1880;
        case 0x1de189c: goto L1de189c;
        case 0x1de18c8: goto L1de18c8;
        case 0x1de18e4: goto L1de18e4;
        case 0x1de18fc: goto L1de18fc;
        case 0x1de1924: goto L1de1924;
        case 0x1de1948: goto L1de1948;
        case 0x1de196c: goto L1de196c;
        case 0x1de1990: goto L1de1990;
        case 0x1de19a8: goto L1de19a8;
        case 0x1de19c0: goto L1de19c0;
        case 0x1de19e8: goto L1de19e8;
        case 0x1de1a0c: goto L1de1a0c;
        case 0x1de1a30: goto L1de1a30;
        case 0x1de1a54: goto L1de1a54;
        case 0x1de1a6c: goto L1de1a6c;
        case 0x1de1a90: goto L1de1a90;
        case 0x1de1aa8: goto L1de1aa8;
        case 0x1de1ab8: goto L1de1ab8;
        case 0x1de1ac8: goto L1de1ac8;
        default: break;
        }
        call.open(0x10, saves);
        f[12] = 0x40800000;
        r[2].ud[0] = 0x1e50000;
        r[4].ud[0] = 0x1e51620;
        if (call.callGuest(8, 0x1246f0, 0x1de1880)) // CCamera::CCamera
            return;
    L1de1880:
        r[4] = r[2];
        r[2].ud[0] = 0x120000;
        r[5].ud[0] = 0x124770;
        r[2].ud[0] = 0x1e50000;
        r[6].ud[0] = 0x1e51610;
        if (call.callGuest(8, 0x122930, 0x1de189c)) // __register_global_object
            return;
    L1de189c:
        f[12] = 0x42700000;
        f[13] = 0x41a00000;
        f[15] = 0x40800000;
        f[14] = 0;
        r[2].ud[0] = 0x1e50000;
        r[4].ud[0] = 0x1e518f0;
        if (call.callGuest(8, 0x124bf0, 0x1de18c8)) // CCameraFollow::CCameraFollow
            return;
    L1de18c8:
        r[4] = r[2];
        r[2].ud[0] = 0x120000;
        r[5].ud[0] = 0x124c80;
        r[2].ud[0] = 0x1e50000;
        r[6].ud[0] = 0x1e518e0;
        if (call.callGuest(8, 0x122930, 0x1de18e4)) // __register_global_object
            return;
    L1de18e4:
        f[12] = 0x3f800000;
        r[2].ud[0] = 0x1e50000;
        r[4].ud[0] = 0x1e51be0;
        if (call.callGuest(8, 0x157010, 0x1de18fc)) // CObject::CObject
            return;
    L1de18fc:
        r[2].ud[0] = 0x2a0000;
        r[1].ud[0] = 0x1e50000;
        titleCloud(call.ram).vtable = 0x2a12b0;
        r[2].ud[0] = 0x1e50000;
        r[4].ud[0] = 0x1e51cbc;
        r[5] = {};
        r[6] = {};
        if (call.callGuest(8, 0x167870, 0x1de1924)) // CTextureAnime::CTextureAnime
            return;
    L1de1924:
        r[2].ud[0] = 0x1e50000;
        r[4].ud[0] = 0x1e52000;
        r[2].ud[0] = 0x140000;
        r[5].ud[0] = 0x143610;
        r[6] = {};
        r[7].ud[0] = 0x80;
        r[8].ud[0] = 8;
        if (call.callGuest(8, 0x1222d0, 0x1de1948)) // __construct_array
            return;
    L1de1948:
        r[2].ud[0] = 0x1e50000;
        r[4].ud[0] = 0x1e52400;
        r[2].ud[0] = 0x140000;
        r[5].ud[0] = 0x143610;
        r[6] = {};
        r[7].ud[0] = 0x80;
        r[8].ud[0] = 8;
        if (call.callGuest(8, 0x1222d0, 0x1de196c)) // __construct_array
            return;
    L1de196c:
        r[2].ud[0] = 0x1e50000;
        r[4].ud[0] = 0x1e528e0;
        r[2].ud[0] = 0x150000;
        r[5].ud[0] = 0x156b60;
        r[6] = {};
        r[7].ud[0] = 0x30;
        r[8].ud[0] = 2;
        if (call.callGuest(8, 0x1222d0, 0x1de1990)) // __construct_array
            return;
    L1de1990:
        r[2].ud[0] = 0x1e50000;
        r[4].ud[0] = 0x1e51be0;
        r[25].ud[0] = sx(word(call, titleCloud(call.ram).vtable + 0xc4));
        if (call.callGuest(8, r[25].uw[0], 0x1de19a8))
            return;
    L1de19a8:
        f[12] = 0x3f800000;
        r[2].ud[0] = 0x1e50000;
        r[4].ud[0] = 0x1e52d90;
        if (call.callGuest(8, 0x157010, 0x1de19c0)) // CObject::CObject
            return;
    L1de19c0:
        r[2].ud[0] = 0x2a0000;
        r[1].ud[0] = 0x1e50000;
        titleLogo(call.ram).vtable = 0x2a12b0;
        r[2].ud[0] = 0x1e50000;
        r[4].ud[0] = 0x1e52e6c;
        r[5] = {};
        r[6] = {};
        if (call.callGuest(8, 0x167870, 0x1de19e8)) // CTextureAnime::CTextureAnime
            return;
    L1de19e8:
        r[2].ud[0] = 0x1e50000;
        r[4].ud[0] = 0x1e531b0;
        r[2].ud[0] = 0x140000;
        r[5].ud[0] = 0x143610;
        r[6] = {};
        r[7].ud[0] = 0x80;
        r[8].ud[0] = 8;
        if (call.callGuest(8, 0x1222d0, 0x1de1a0c)) // __construct_array
            return;
    L1de1a0c:
        r[2].ud[0] = 0x1e50000;
        r[4].ud[0] = 0x1e535b0;
        r[2].ud[0] = 0x140000;
        r[5].ud[0] = 0x143610;
        r[6] = {};
        r[7].ud[0] = 0x80;
        r[8].ud[0] = 8;
        if (call.callGuest(8, 0x1222d0, 0x1de1a30)) // __construct_array
            return;
    L1de1a30:
        r[2].ud[0] = 0x1e50000;
        r[4].ud[0] = 0x1e53a90;
        r[2].ud[0] = 0x150000;
        r[5].ud[0] = 0x156b60;
        r[6] = {};
        r[7].ud[0] = 0x30;
        r[8].ud[0] = 2;
        if (call.callGuest(8, 0x1222d0, 0x1de1a54)) // __construct_array
            return;
    L1de1a54:
        r[2].ud[0] = 0x1e50000;
        r[4].ud[0] = 0x1e52d90;
        r[25].ud[0] = sx(word(call, titleLogo(call.ram).vtable + 0xc4));
        if (call.callGuest(8, r[25].uw[0], 0x1de1a6c))
            return;
    L1de1a6c:
        r[2].ud[0] = 0x1e50000;
        r[4].ud[0] = 0x1e53f40;
        r[2].ud[0] = 0x140000;
        r[5].ud[0] = 0x143530;
        r[6] = {};
        r[7].ud[0] = 0x11b0;
        r[8].ud[0] = 9;
        if (call.callGuest(8, 0x1222d0, 0x1de1a90)) // __construct_array
            return;
    L1de1a90:
        w.titleMode = 0;
        gpWord(call, -0x63c8) = 0;
        r[2].ud[0] = 0x1e60000;
        r[4].ud[0] = 0x1e5de70;
        if (call.callGuest(8, 0x1dd4420, 0x1de1aa8)) // CSprite::__ct
            return;
    L1de1aa8:
        r[2].ud[0] = 0x1e60000;
        r[4].ud[0] = 0x1e5dee0;
        if (call.callGuest(8, 0x1dd3e00, 0x1de1ab8)) // CLogo::__ct
            return;
    L1de1ab8:
        r[2].ud[0] = 0x1e60000;
        r[4].ud[0] = 0x1e5df40;
        if (call.callGuest(8, 0x1dd4cc0, 0x1de1ac8)) // CCursol::__ct
            return;
    L1de1ac8:
        call.close(0x10, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1de1860, 0x1de1880, 0x1de189c, 0x1de18c8, 0x1de18e4, 0x1de18fc, 0x1de1924, 0x1de1948,
                              0x1de196c, 0x1de1990, 0x1de19a8, 0x1de19c0, 0x1de19e8, 0x1de1a0c, 0x1de1a30, 0x1de1a54,
                              0x1de1a6c, 0x1de1a90, 0x1de1aa8, 0x1de1ab8, 0x1de1ac8);

    // void CLogo::Move(): the logo fading in by 4 to 128 (titleLogoAlpha), out once past 64.
    DC_OVERLAY_ROUTINE(title, 0x1dd43d0, "Move__5CLogoFv", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1dd4408: goto L1dd4408;
        default: break;
        }
        call.open(0x10, saves);
        r[3].ud[0] = sx(w.titleLogoAlpha);
        r[1].ud[0] = sd(r[3].ud[0]) < 128 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[3].ud[0] = sx(r[3].uw[0] + 0x4);
            w.titleLogoAlpha = r[3].uw[0];
        }
        r[3].ud[0] = sx(w.titleLogoAlpha);
        r[1].ud[0] = sd(r[3].ud[0]) < 65 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            if (call.callGuest(8, 0x1dd3f80, 0x1dd4408)) // CLogo::FadeOut
                return;
        }
    L1dd4408:
        call.close(0x10, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dd43d0, 0x1dd4408);

    // CLogo::CLogo(): a leaf (no calls).
    DC_OVERLAY_ROUTINE(title, 0x1dd3e00, "__ct__5CLogoFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x1dd3e0c: goto L1dd3e0c;
        default: break;
        }
        r[3] = {};
        goto L1dd3e1c;
        for (;;)
        {
        L1dd3e0c:
            r[2].ud[0] = sx(r[4].uw[0] + (r[3].uw[0] << 2));
            word(call, r[2].uw[0]) = 0;
            r[3].ud[0] = sx(r[3].uw[0] + 0x1);
        L1dd3e1c:
            r[2].ud[0] = sd(r[3].ud[0]) < 9 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1dd3e0c))
                return;
        }
        DC_FIELD(CLogo, fadeFrame, call.ram, r[4].uw[0]) = 0;
        word(call, r[4].uw[0] + 0x4c) = 0;
        r[2] = r[4];
        return;
    }
    DC_OVERLAY_RESUMES(title, 0x1dd3e00, 0x1dd3e0c);

    // CLogo::Init(): it calls CFrame::SetPosition.
    DC_OVERLAY_ROUTINE(title, 0x1dd3e40, "Init__5CLogoFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1dd3e58: goto L1dd3e58;
        case 0x1dd3eac: goto L1dd3eac;
        case 0x1dd3ec4: goto L1dd3ec4;
        default: break;
        }
        call.open(0x10, saves);
        r[5] = r[4];
        r[6] = {};
        goto L1dd3e70;
        for (;;)
        {
        L1dd3e58:
            r[3].ud[0] = sx(r[5].uw[0] + (r[6].uw[0] << 2));
            word(call, r[3].uw[0]) = 0;
            r[2].ud[0] = 0x28;
            word(call, r[3].uw[0] + 0x24) = r[2].uw[0];
            r[6].ud[0] = sx(r[6].uw[0] + 0x1);
        L1dd3e70:
            r[2].ud[0] = sd(r[6].ud[0]) < 9 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1dd3e58))
                return;
        }
        DC_FIELD(CLogo, fadeFrame, call.ram, r[5].uw[0]) = 0;
        word(call, r[5].uw[0] + 0x4c) = 0;
        word(call, r[5].uw[0] + 0x50) = 0;
        word(call, r[5].uw[0] + 0x54) = gpWord(call, -0x7ef0);
        f[0] = gpWord(call, -0x7ef4);
        word(call, r[5].uw[0] + 0x58) = f[0];
        r[1].ud[0] = 0x1e50000;
        r[4].ud[0] = sx(titleLogo(call.ram).rootFrame);
        r[5].ud[0] = sx(r[5].uw[0] + 0x50);
        if (call.callGuest(8, 0x127ee0, 0x1dd3eac)) // CFrame::SetPosition
            return;
    L1dd3eac:
        r[3].ud[0] = 0x3f800000;
        r[1].ud[0] = 0x1e50000;
        titleLogo(call.ram).motionFrame = r[3].uw[0];
        r[6] = {};
        goto L1dd3ee4;
        for (;;)
        {
        L1dd3ec4:
            r[5].ud[0] = 0x3f800000;
            r[3].ud[0] = 0x11b0;
            r[4].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[6].uw[0], r[3].uw[0]);
            r[3].ud[0] = 0x1e50000;
            r[3].ud[0] = sx(0x1e54230u + r[4].uw[0]);
            DC_MEMBER(CCharacter, motionFrame, call.ram, r[3].uw[0]) = r[5].uw[0];
            r[6].ud[0] = sx(r[6].uw[0] + 0x1);
        L1dd3ee4:
            r[3].ud[0] = sd(r[6].ud[0]) < 9 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1dd3ec4))
                return;
        }
        call.close(0x10, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dd3e40, 0x1dd3e58, 0x1dd3eac, 0x1dd3ec4);

    // CLogo::Fade(): a leaf (no calls).
    DC_OVERLAY_ROUTINE(title, 0x1dd3f00, "Fade__5CLogoFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x1dd3f24: goto L1dd3f24;
        default: break;
        }
        r[3].ud[0] = sx(DC_FIELD(CLogo, fadeFrame, call.ram, r[4].uw[0]));
        r[1].ud[0] = sd(r[3].ud[0]) < 2000 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[3].ud[0] = sx(r[3].uw[0] + 0x1);
            DC_FIELD(CLogo, fadeFrame, call.ram, r[4].uw[0]) = r[3].uw[0];
            r[7] = {};
            goto L1dd3f6c;
            for (;;)
            {
            L1dd3f24:
                r[6].ud[0] = sx(DC_FIELD(CLogo, fadeFrame, call.ram, r[4].uw[0]));
                r[5].ud[0] = sx(r[7].uw[0] << 2);
                r[3].ud[0] = sx((r[5].uw[0] + r[7].uw[0]) << 1);
                r[1].ud[0] = sd(r[3].ud[0]) < sd(r[6].ud[0]) ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[5].ud[0] = sx(r[4].uw[0] + r[5].uw[0]);
                    word(call, r[5].uw[0]) = word(call, r[5].uw[0]) + 0x4;
                    r[3].ud[0] = sx(word(call, r[5].uw[0]));
                    r[1].ud[0] = sd(r[3].ud[0]) < 129 ? 1 : 0;
                    if (r[1].ud[0] == 0)
                    {
                        r[3].ud[0] = 0x80;
                        word(call, r[5].uw[0]) = r[3].uw[0];
                    }
                }
                r[7].ud[0] = sx(r[7].uw[0] + 0x1);
            L1dd3f6c:
                r[3].ud[0] = sd(r[7].ud[0]) < 9 ? 1 : 0;
                if (r[3].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1dd3f24))
                    return;
            }
        }
        return;
    }
    DC_OVERLAY_RESUMES(title, 0x1dd3f00, 0x1dd3f24);

    // CLogo::FadeOut(): a leaf (no calls).
    DC_OVERLAY_ROUTINE(title, 0x1dd3f80, "FadeOut__5CLogoFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x1dd3f8c: goto L1dd3f8c;
        default: break;
        }
        r[5] = {};
        goto L1dd3fac;
        for (;;)
        {
        L1dd3f8c:
            r[6].ud[0] = sx(r[4].uw[0] + (r[5].uw[0] << 2));
            r[3].ud[0] = sx(word(call, r[6].uw[0]));
            if (sd(r[3].ud[0]) > 0)
            {
                r[3].ud[0] = sx(r[3].uw[0] - 0x4);
                word(call, r[6].uw[0]) = r[3].uw[0];
            }
            r[5].ud[0] = sx(r[5].uw[0] + 0x1);
        L1dd3fac:
            r[3].ud[0] = sd(r[5].ud[0]) < 9 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1dd3f8c))
                return;
        }
        return;
    }
    DC_OVERLAY_RESUMES(title, 0x1dd3f80, 0x1dd3f8c);

    // CLogo::Sparkdraw(float): it calls MGSetAmbient, CCharacter::Draw.
    DC_OVERLAY_ROUTINE(title, 0x1dd3fc0, "Sparkdraw__5CLogoFf", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}};
        switch (call.from)
        {
        case 0x1dd3fec: goto L1dd3fec;
        case 0x1dd4034: goto L1dd4034;
        case 0x1dd407c: goto L1dd407c;
        case 0x1dd40c4: goto L1dd40c4;
        case 0x1dd410c: goto L1dd410c;
        case 0x1dd4154: goto L1dd4154;
        case 0x1dd419c: goto L1dd419c;
        case 0x1dd41e4: goto L1dd41e4;
        case 0x1dd422c: goto L1dd422c;
        case 0x1dd4274: goto L1dd4274;
        default: break;
        }
        call.open(0x30, saves);
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        f[20] = f[12];
        r[2].ud[0] = 0x1de0000;
        r[2].ud[0] = 0x1ddbd10;
        r[4].ud[0] = sx(call.sp() + 0x20);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[4].uw[0], &r[2]);
        if (call.callGuest(8, 0x12dd00, 0x1dd3fec)) // MGSetAmbient
            return;
    L1dd3fec:
        r[3].ud[0] = 0x3f800000;
        f[0] = r[3].uw[0];
        {
            const bool c = bozo::ps2f::le(f[20], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L1dd4034;
        }
        r[3].ud[0] = 0x42240000;
        f[0] = r[3].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[20], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L1dd4034;
        }
        r[2].ud[0] = 0x1e50000;
        r[4].ud[0] = 0x1e53f40;
        if (call.callGuest(8, 0x139310, 0x1dd4034)) // CCharacter::Draw
            return;
    L1dd4034:
        r[3].ud[0] = 0x41200000;
        f[0] = r[3].uw[0];
        {
            const bool c = bozo::ps2f::le(f[20], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L1dd407c;
        }
        r[3].ud[0] = 0x42480000;
        f[0] = r[3].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[20], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L1dd407c;
        }
        r[2].ud[0] = 0x1e50000;
        r[4].ud[0] = 0x1e550f0;
        if (call.callGuest(8, 0x139310, 0x1dd407c)) // CCharacter::Draw
            return;
    L1dd407c:
        r[3].ud[0] = 0x41a00000;
        f[0] = r[3].uw[0];
        {
            const bool c = bozo::ps2f::le(f[20], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L1dd40c4;
        }
        r[3].ud[0] = 0x42700000;
        f[0] = r[3].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[20], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L1dd40c4;
        }
        r[2].ud[0] = 0x1e50000;
        r[4].ud[0] = 0x1e562a0;
        if (call.callGuest(8, 0x139310, 0x1dd40c4)) // CCharacter::Draw
            return;
    L1dd40c4:
        r[3].ud[0] = 0x41f00000;
        f[0] = r[3].uw[0];
        {
            const bool c = bozo::ps2f::le(f[20], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L1dd410c;
        }
        r[3].ud[0] = 0x428c0000;
        f[0] = r[3].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[20], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L1dd410c;
        }
        r[2].ud[0] = 0x1e50000;
        r[4].ud[0] = 0x1e57450;
        if (call.callGuest(8, 0x139310, 0x1dd410c)) // CCharacter::Draw
            return;
    L1dd410c:
        r[3].ud[0] = 0x42200000;
        f[0] = r[3].uw[0];
        {
            const bool c = bozo::ps2f::le(f[20], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L1dd4154;
        }
        r[3].ud[0] = 0x42a00000;
        f[0] = r[3].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[20], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L1dd4154;
        }
        r[2].ud[0] = 0x1e60000;
        r[4].ud[0] = 0x1e58600;
        if (call.callGuest(8, 0x139310, 0x1dd4154)) // CCharacter::Draw
            return;
    L1dd4154:
        r[3].ud[0] = 0x42480000;
        f[0] = r[3].uw[0];
        {
            const bool c = bozo::ps2f::le(f[20], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L1dd419c;
        }
        r[3].ud[0] = 0x42b40000;
        f[0] = r[3].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[20], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L1dd419c;
        }
        r[2].ud[0] = 0x1e60000;
        r[4].ud[0] = 0x1e597b0;
        if (call.callGuest(8, 0x139310, 0x1dd419c)) // CCharacter::Draw
            return;
    L1dd419c:
        r[3].ud[0] = 0x42700000;
        f[0] = r[3].uw[0];
        {
            const bool c = bozo::ps2f::le(f[20], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L1dd41e4;
        }
        r[3].ud[0] = 0x42c80000;
        f[0] = r[3].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[20], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L1dd41e4;
        }
        r[2].ud[0] = 0x1e60000;
        r[4].ud[0] = 0x1e5a960;
        if (call.callGuest(8, 0x139310, 0x1dd41e4)) // CCharacter::Draw
            return;
    L1dd41e4:
        r[3].ud[0] = 0x428c0000;
        f[0] = r[3].uw[0];
        {
            const bool c = bozo::ps2f::le(f[20], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L1dd422c;
        }
        r[3].ud[0] = 0x42dc0000;
        f[0] = r[3].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[20], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L1dd422c;
        }
        r[2].ud[0] = 0x1e60000;
        r[4].ud[0] = 0x1e5bb10;
        if (call.callGuest(8, 0x139310, 0x1dd422c)) // CCharacter::Draw
            return;
    L1dd422c:
        r[3].ud[0] = 0x42a00000;
        f[0] = r[3].uw[0];
        {
            const bool c = bozo::ps2f::le(f[20], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L1dd4274;
        }
        r[3].ud[0] = 0x42d20000;
        f[0] = r[3].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[20], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L1dd4274;
        }
        r[2].ud[0] = 0x1e60000;
        r[4].ud[0] = 0x1e5ccc0;
        if (call.callGuest(8, 0x139310, 0x1dd4274)) // CCharacter::Draw
            return;
    L1dd4274:
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0x30, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dd3fc0, 0x1dd3fec, 0x1dd4034, 0x1dd407c, 0x1dd40c4, 0x1dd410c, 0x1dd4154, 0x1dd419c,
                              0x1dd41e4, 0x1dd422c, 0x1dd4274);

    // CLogo::Draw(): it calls CFrame::SearchFrame, MGSetAmbient, MGDraw.
    DC_OVERLAY_ROUTINE(title, 0x1dd4290, "Draw__5CLogoFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x1dd42dc: goto L1dd42dc;
        case 0x1dd431c: goto L1dd431c;
        case 0x1dd4388: goto L1dd4388;
        case 0x1dd4394: goto L1dd4394;
        case 0x1dd42cc: goto L1dd42cc;
        default: break;
        }
        call.open(0x90, saves);
        r[17] = r[4];
        r[3].ud[0] = 0x1de0000;
        r[3].ud[0] = 0x1ddbd20;
        r[4].ud[0] = sx(call.sp() + 0x50);
        lq(call.ram, r[3].uw[0], &r[3]);
        sq(call.ram, r[4].uw[0], &r[3]);
        r[16] = {};
        goto L1dd4398;
        for (;;)
        {
        L1dd42cc:
            r[2].ud[0] = 0x1de0000;
            r[5].ud[0] = 0x1ddbd30;
            r[4].ud[0] = sx(call.sp() + 0x60);
            r[3].ud[0] = 2;
            for (;;)
            {
            L1dd42dc:
                lq(call.ram, r[5].uw[0], &r[2]);
                r[5].ud[0] = sx(r[5].uw[0] + 0x10);
                r[3].ud[0] = sx(r[3].uw[0] - 0x1);
                sq(call.ram, r[4].uw[0], &r[2]);
                r[4].ud[0] = sx(r[4].uw[0] + 0x10);
                if (sd(r[3].ud[0]) <= 0)
                    break;
                if (call.checkpoint(32, 0x1dd42dc))
                    return;
            }
            f[2] = word(call, r[5].uw[0]);
            word(call, r[4].uw[0]) = f[2];
            r[19].ud[0] = sx(r[16].uw[0] << 2);
            r[2].ud[0] = sx(r[19].uw[0] + call.sp());
            r[1].ud[0] = 0x1e50000;
            r[4].ud[0] = sx(titleLogo(call.ram).rootFrame);
            r[5].ud[0] = sx(word(call, r[2].uw[0] + 0x60));
            if (call.callGuest(8, 0x128700, 0x1dd431c)) // CFrame::SearchFrame
                return;
        L1dd431c:
            r[18] = r[2];
            r[3].ud[0] = sx(r[17].uw[0] + r[19].uw[0]);
            DC_MEMBER(FVector, w, call.ram, call.sp() + 0x5c) = bozo::ps2f::fromInt(word(call, r[3].uw[0]));
            word(call, r[3].uw[0] + 0x24) = 0x28;
            DC_MEMBER(FVector, x, call.ram, call.sp() + 0x50) = bozo::fdiv(call.ctx, bozo::ps2f::fromInt(word(call, r[3].uw[0] + 0x24)), 0x40000000u);
            f[1] = bozo::ps2f::fromInt(word(call, r[3].uw[0] + 0x24));
            r[2].ud[0] = 0x40800000;
            DC_MEMBER(FVector, y, call.ram, call.sp() + 0x54) = bozo::fdiv(call.ctx, f[1], r[2].uw[0]);
            f[0] = bozo::ps2f::fromInt(word(call, r[3].uw[0] + 0x24));
            DC_MEMBER(FVector, z, call.ram, call.sp() + 0x58) = f[0];
            r[4].ud[0] = sx(call.sp() + 0x50);
            if (call.callGuest(8, 0x12dd00, 0x1dd4388)) // MGSetAmbient
                return;
        L1dd4388:
            r[4] = r[18];
            if (call.callGuest(8, 0x12ed80, 0x1dd4394)) // MGDraw
                return;
        L1dd4394:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1dd4398:
            r[3].ud[0] = sd(r[16].ud[0]) < 9 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1dd42cc))
                return;
        }
        call.close(0x90, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dd4290, 0x1dd42dc, 0x1dd431c, 0x1dd4388, 0x1dd4394, 0x1dd42cc);

    // CSprite::CSprite(): a leaf (no calls).
    DC_OVERLAY_ROUTINE(title, 0x1dd4420, "__ct__7CSpriteFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        switch (call.from)
        {
        case 0x1dd442c: goto L1dd442c;
        default: break;
        }
        r[5] = {};
        goto L1dd4444;
        for (;;)
        {
        L1dd442c:
            r[3].ud[0] = sx(r[4].uw[0] + (r[5].uw[0] << 2));
            word(call, r[3].uw[0]) = 0;
            r[2].ud[0] = 0x43160000;
            word(call, r[3].uw[0] + 0x30) = r[2].uw[0];
            r[5].ud[0] = sx(r[5].uw[0] + 0x1);
        L1dd4444:
            r[2].ud[0] = sd(r[5].ud[0]) < 12 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1dd442c))
                return;
        }
        f[0] = gpWord(call, -0x7efc);
        DC_FIELD(CSprite, heading, call.ram, r[4].uw[0]) = f[0];
        DC_FIELD(CSprite, started, call.ram, r[4].uw[0]) = 0;
        r[2] = r[4];
        return;
    }
    DC_OVERLAY_RESUMES(title, 0x1dd4420, 0x1dd442c);

    // CSprite::Init(): a leaf (no calls).
    DC_OVERLAY_ROUTINE(title, 0x1dd4470, "Init__7CSpriteFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        switch (call.from)
        {
        case 0x1dd447c: goto L1dd447c;
        default: break;
        }
        r[6] = {};
        goto L1dd4494;
        for (;;)
        {
        L1dd447c:
            r[5].ud[0] = sx(r[4].uw[0] + (r[6].uw[0] << 2));
            word(call, r[5].uw[0]) = 0;
            r[3].ud[0] = 0x43160000;
            word(call, r[5].uw[0] + 0x30) = r[3].uw[0];
            r[6].ud[0] = sx(r[6].uw[0] + 0x1);
        L1dd4494:
            r[3].ud[0] = sd(r[6].ud[0]) < 12 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1dd447c))
                return;
        }
        f[0] = gpWord(call, -0x7efc);
        DC_FIELD(CSprite, heading, call.ram, r[4].uw[0]) = f[0];
        DC_FIELD(CSprite, started, call.ram, r[4].uw[0]) = 0;
        return;
    }
    DC_OVERLAY_RESUMES(title, 0x1dd4470, 0x1dd447c);

    // CSprite::Move(): it calls fptodp, atan2, dptofp, sin, dpmul, cos.
    DC_OVERLAY_ROUTINE(title, 0x1dd44c0, "Move__7CSpriteFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1dd44f8: goto L1dd44f8;
        case 0x1dd464c: goto L1dd464c;
        case 0x1dd4660: goto L1dd4660;
        case 0x1dd4670: goto L1dd4670;
        case 0x1dd467c: goto L1dd467c;
        case 0x1dd46c8: goto L1dd46c8;
        case 0x1dd46d4: goto L1dd46d4;
        case 0x1dd46e8: goto L1dd46e8;
        case 0x1dd46f4: goto L1dd46f4;
        case 0x1dd470c: goto L1dd470c;
        case 0x1dd4718: goto L1dd4718;
        case 0x1dd472c: goto L1dd472c;
        case 0x1dd4738: goto L1dd4738;
        default: break;
        }
        call.open(0x40, saves);
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[16] = r[4];
        r[3].ud[0] = sx(DC_FIELD(CSprite, started, call.ram, r[4].uw[0]));
        if (r[3].ud[0] == 0)
        {
            r[3].ud[0] = 1;
            DC_FIELD(CSprite, started, call.ram, r[16].uw[0]) = r[3].uw[0];
        }
        r[7] = {};
        goto L1dd452c;
        for (;;)
        {
        L1dd44f8:
            r[3].ud[0] = sx(0xau - r[7].uw[0]);
            r[6].ud[0] = sx(r[16].uw[0] + (r[3].uw[0] << 2));
            r[3].ud[0] = sx(0xbu - r[7].uw[0]);
            r[3].ud[0] = sx(r[16].uw[0] + (r[3].uw[0] << 2));
            word(call, r[3].uw[0]) = word(call, r[6].uw[0]);
            f[0] = word(call, r[6].uw[0] + 0x30);
            word(call, r[3].uw[0] + 0x30) = f[0];
            r[7].ud[0] = sx(r[7].uw[0] + 0x1);
        L1dd452c:
            r[3].ud[0] = sd(r[7].ud[0]) < 11 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1dd44f8))
                return;
        }
        f[2] = DC_FIELD(CSprite, trailX0, call.ram, r[16].uw[0]);
        r[3].ud[0] = 0x442f0000;
        f[0] = r[3].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[2], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L1dd4744;
        }
        {
            const bool c = bozo::ps2f::lt(f[2], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L1dd4574;
        }
        f[1] = f[0];
        r[2].ud[0] = 0x42bc0000;
        f[20] = r[2].uw[0];
    L1dd4574:
        r[2].ud[0] = 0x43ff0000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[2], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L1dd459c;
        }
        f[1] = f[0];
        r[2].ud[0] = 0x431a0000;
        f[20] = r[2].uw[0];
    L1dd459c:
        r[2].ud[0] = 0x43c80000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[2], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L1dd45c4;
        }
        f[1] = f[0];
        r[2].ud[0] = 0x43420000;
        f[20] = r[2].uw[0];
    L1dd45c4:
        r[2].ud[0] = 0x43a00000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[2], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L1dd45ec;
        }
        f[1] = f[0];
        r[2].ud[0] = 0x431a0000;
        f[20] = r[2].uw[0];
    L1dd45ec:
        r[2].ud[0] = 0x43660000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[2], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L1dd4618;
        }
        f[1] = 0x437a0000;
        r[2].ud[0] = 0x42bc0000;
        f[20] = r[2].uw[0];
    L1dd4618:
        r[2].ud[0] = 0x43160000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[2], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L1dd4640;
        }
        f[1] = f[0];
        r[2].ud[0] = 0x431a0000;
        f[20] = r[2].uw[0];
    L1dd4640:
        f[12] = bozo::fsub(call.ctx, f[1], f[2]);
        if (call.callGuest(8, 0x111240, 0x1dd464c)) // fptodp
            return;
    L1dd464c:
        r[17] = r[2];
        f[0] = DC_FIELD(CSprite, trailY0, call.ram, r[16].uw[0]);
        f[12] = bozo::fsub(call.ctx, f[20], f[0]);
        if (call.callGuest(8, 0x111240, 0x1dd4660)) // fptodp
            return;
    L1dd4660:
        r[4] = r[17];
        r[5] = r[2];
        if (call.callGuest(8, 0x11da18, 0x1dd4670)) // atan2
            return;
    L1dd4670:
        r[4] = r[2];
        if (call.callGuest(8, 0x110648, 0x1dd467c)) // dptofp
            return;
    L1dd467c:
        f[2] = DC_FIELD(CSprite, heading, call.ram, r[16].uw[0]);
        {
            const bool c = bozo::ps2f::le(f[2], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L1dd469c;
        }
        f[1] = bozo::fsub(call.ctx, f[2], gpWord(call, -0x7f30));
        DC_FIELD(CSprite, heading, call.ram, r[16].uw[0]) = f[1];
    L1dd469c:
        f[1] = DC_FIELD(CSprite, heading, call.ram, r[16].uw[0]);
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L1dd46bc;
        }
        f[0] = bozo::fadd(call.ctx, f[1], gpWord(call, -0x7f30));
        DC_FIELD(CSprite, heading, call.ram, r[16].uw[0]) = f[0];
    L1dd46bc:
        f[12] = DC_FIELD(CSprite, heading, call.ram, r[16].uw[0]);
        if (call.callGuest(8, 0x111240, 0x1dd46c8)) // fptodp
            return;
    L1dd46c8:
        r[4] = r[2];
        if (call.callGuest(8, 0x11d310, 0x1dd46d4)) // sin
            return;
    L1dd46d4:
        r[3].ud[0] = 0x401e0000;
        r[4].ud[0] = r[3].ud[0] << 32;
        r[5] = r[2];
        if (call.callGuest(8, 0x10fe78, 0x1dd46e8)) // dpmul
            return;
    L1dd46e8:
        r[4] = r[2];
        if (call.callGuest(8, 0x110648, 0x1dd46f4)) // dptofp
            return;
    L1dd46f4:
        f[1] = DC_FIELD(CSprite, trailX0, call.ram, r[16].uw[0]);
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        DC_FIELD(CSprite, trailX0, call.ram, r[16].uw[0]) = f[0];
        f[12] = DC_FIELD(CSprite, heading, call.ram, r[16].uw[0]);
        if (call.callGuest(8, 0x111240, 0x1dd470c)) // fptodp
            return;
    L1dd470c:
        r[4] = r[2];
        if (call.callGuest(8, 0x11cfd0, 0x1dd4718)) // cos
            return;
    L1dd4718:
        r[3].ud[0] = 0x401e0000;
        r[4].ud[0] = r[3].ud[0] << 32;
        r[5] = r[2];
        if (call.callGuest(8, 0x10fe78, 0x1dd472c)) // dpmul
            return;
    L1dd472c:
        r[4] = r[2];
        if (call.callGuest(8, 0x110648, 0x1dd4738)) // dptofp
            return;
    L1dd4738:
        f[1] = DC_FIELD(CSprite, trailY0, call.ram, r[16].uw[0]);
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        DC_FIELD(CSprite, trailY0, call.ram, r[16].uw[0]) = f[0];
    L1dd4744:
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0x40, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dd44c0, 0x1dd44f8, 0x1dd464c, 0x1dd4660, 0x1dd4670, 0x1dd467c, 0x1dd46c8, 0x1dd46d4,
                              0x1dd46e8, 0x1dd46f4, 0x1dd470c, 0x1dd4718, 0x1dd472c, 0x1dd4738);

    // CSprite::Draw(): it calls fptosi, GetVif1Packet, CTextureManager::GetTexture, rand, CScFader::Get, set2DSprite.
    DC_OVERLAY_ROUTINE(title, 0x1dd4760, "Draw__7CSpriteFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {19, 0x40}, {18, 0x30}, {17, 0x20},
                                                                    {16, 0x10}};
        switch (call.from)
        {
        case 0x1dd47f8: goto L1dd47f8;
        case 0x1dd4810: goto L1dd4810;
        case 0x1dd481c: goto L1dd481c;
        case 0x1dd4838: goto L1dd4838;
        case 0x1dd4858: goto L1dd4858;
        case 0x1dd4864: goto L1dd4864;
        case 0x1dd488c: goto L1dd488c;
        case 0x1dd48a8: goto L1dd48a8;
        case 0x1dd47c0: goto L1dd47c0;
        case 0x1dd48d4: goto L1dd48d4;
        case 0x1dd4908: goto L1dd4908;
        case 0x1dd4914: goto L1dd4914;
        case 0x1dd4958: goto L1dd4958;
        case 0x1dd4974: goto L1dd4974;
        case 0x1dd4994: goto L1dd4994;
        case 0x1dd49a0: goto L1dd49a0;
        case 0x1dd49c4: goto L1dd49c4;
        case 0x1dd49e0: goto L1dd49e0;
        case 0x1dd49fc: goto L1dd49fc;
        case 0x1dd4a3c: goto L1dd4a3c;
        case 0x1dd4a48: goto L1dd4a48;
        case 0x1dd4a8c: goto L1dd4a8c;
        case 0x1dd4aa8: goto L1dd4aa8;
        case 0x1dd4ac8: goto L1dd4ac8;
        case 0x1dd4ad4: goto L1dd4ad4;
        case 0x1dd4af8: goto L1dd4af8;
        case 0x1dd4b14: goto L1dd4b14;
        case 0x1dd4b60: goto L1dd4b60;
        case 0x1dd4bac: goto L1dd4bac;
        case 0x1dd4bb8: goto L1dd4bb8;
        case 0x1dd4c00: goto L1dd4c00;
        case 0x1dd4c1c: goto L1dd4c1c;
        case 0x1dd4c3c: goto L1dd4c3c;
        case 0x1dd4c54: goto L1dd4c54;
        case 0x1dd4c70: goto L1dd4c70;
        case 0x1dd4b44: goto L1dd4b44;
        default: break;
        }
        call.open(0x100, saves);
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[19] = r[4];
        f[1] = DC_FIELD(CSprite, trailX0, call.ram, r[4].uw[0]);
        r[3].ud[0] = 0x442f0000;
        f[0] = r[3].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L1dd4c80;
        }
        r[3].ud[0] = sx(call.sp() + 0xe8);
        f[0] = gpWord(call, -0x7518);
        r[2].ud[0] = byte(call, call.gpRelative(-0x7514));
        word(call, r[3].uw[0]) = f[0];
        byte(call, r[3].uw[0] + 0x4) = static_cast<uint8_t>(r[2].uw[0]);
        r[17] = {};
        goto L1dd48ac;
        for (;;)
        {
        L1dd47c0:
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x70) = 0;
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x74) = 0;
            r[2].ud[0] = 0x40;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x78) = r[2].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x7c) = r[2].uw[0];
            r[18].ud[0] = sx(r[17].uw[0] << 2);
            f[1] = word(call, (r[18].uw[0] + r[19].uw[0]) + 0x30);
            r[2].ud[0] = 0x41800000;
            f[0] = r[2].uw[0];
            f[12] = bozo::fsub(call.ctx, f[1], f[0]);
            if (call.callGuest(8, 0x1110b0, 0x1dd47f8)) // fptosi
                return;
        L1dd47f8:
            r[16] = r[2];
            r[2].ud[0] = sx(r[19].uw[0] + r[18].uw[0]);
            f[20] = word(call, r[2].uw[0]);
            f[12] = f[20];
            if (call.callGuest(8, 0x1110b0, 0x1dd4810)) // fptosi
                return;
        L1dd4810:
            f[12] = f[20];
            if (call.callGuest(8, 0x1110b0, 0x1dd481c)) // fptosi
                return;
        L1dd481c:
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x60) = r[2].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x64) = r[16].uw[0];
            r[2].ud[0] = 0x40;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x68) = r[2].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x6c) = r[2].uw[0];
            if (call.callGuest(8, 0x12e280, 0x1dd4838)) // GetVif1Packet
                return;
        L1dd4838:
            r[16] = r[2];
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[2].ud[0] = 0x1de0000;
            r[5].ud[0] = 0x1de0f08;
            r[6].ud[0] = sx(0xffffffff);
            if (call.callGuest(8, 0x1312d0, 0x1dd4858)) // CTextureManager::GetTexture
                return;
        L1dd4858:
            r[18] = r[2];
            if (call.callGuest(8, 0x1046f8, 0x1dd4864)) // rand
                return;
        L1dd4864:
            r[3].ud[0] = byte(call, (r[17].uw[0] + call.sp()) + 0xe8);
            bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
            if (r[3].ud[0] == 0)
            {
                call.ctx->pc = 0x1dd4878; bozo_break(call.ram, call.ctx, call.rt, 0x7);
            }
            r[5].ud[0] = call.ctx->hi;
            r[4].ud[0] = sx(call.gpRelative(-0x63c8));
            if (call.callGuest(8, 0x1dd51f0, 0x1dd488c)) // CSc::Get
                return;
        L1dd488c:
            r[8].ud[0] = r[2].ud[0] & 0xff;
            r[4] = r[16];
            r[5] = r[18];
            r[6].ud[0] = sx(call.sp() + 0x60);
            r[7].ud[0] = sx(call.sp() + 0x70);
            if (call.callGuest(8, 0x15c310, 0x1dd48a8)) // set2DSprite
                return;
        L1dd48a8:
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        L1dd48ac:
            r[2].ud[0] = sd(r[17].ud[0]) < 5 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1dd47c0))
                return;
        }
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x90) = 0;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x94) = 0;
        r[2].ud[0] = 0x20;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x98) = r[2].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x9c) = r[2].uw[0];
        if (call.callGuest(8, 0x1046f8, 0x1dd48d4)) // rand
            return;
    L1dd48d4:
        r[3].ud[0] = r[2].ud[0] & 0xf;
        if (sd(r[2].ud[0]) < 0)
        {
            if (r[3].ud[0] != 0)
            {
                r[3].ud[0] = sx(r[3].uw[0] - 0x10);
            }
        }
        f[1] = bozo::ps2f::fromInt(r[3].uw[0]);
        f[0] = DC_FIELD(CSprite, trailY0, call.ram, r[19].uw[0]);
        f[12] = bozo::fadd(call.ctx, f[0], f[1]);
        if (call.callGuest(8, 0x1110b0, 0x1dd4908)) // fptosi
            return;
    L1dd4908:
        r[16] = r[2];
        if (call.callGuest(8, 0x1046f8, 0x1dd4914)) // rand
            return;
    L1dd4914:
        r[3].ud[0] = r[2].ud[0] & 0x7;
        if (sd(r[2].ud[0]) < 0)
        {
            if (r[3].ud[0] != 0)
            {
                r[3].ud[0] = sx(r[3].uw[0] - 0x8);
            }
        }
        f[1] = bozo::fsub(call.ctx, DC_FIELD(CSprite, trailX0, call.ram, r[19].uw[0]), bozo::ps2f::fromInt(r[3].uw[0]));
        r[2].ud[0] = 0x41000000;
        f[0] = r[2].uw[0];
        f[12] = bozo::fadd(call.ctx, f[0], f[1]);
        if (call.callGuest(8, 0x1110b0, 0x1dd4958)) // fptosi
            return;
    L1dd4958:
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x80) = r[2].uw[0];
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x84) = r[16].uw[0];
        r[2].ud[0] = 0x10;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x88) = r[2].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x8c) = r[2].uw[0];
        if (call.callGuest(8, 0x12e280, 0x1dd4974)) // GetVif1Packet
            return;
    L1dd4974:
        r[17] = r[2];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0f10;
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x1dd4994)) // CTextureManager::GetTexture
            return;
    L1dd4994:
        r[16] = r[2];
        if (call.callGuest(8, 0x1046f8, 0x1dd49a0)) // rand
            return;
    L1dd49a0:
        r[5].ud[0] = r[2].ud[0] & 0x7f;
        if (sd(r[2].ud[0]) < 0)
        {
            if (r[5].ud[0] != 0)
            {
                r[5].ud[0] = sx(r[5].uw[0] - 0x80);
            }
        }
        r[4].ud[0] = sx(call.gpRelative(-0x63c8));
        if (call.callGuest(8, 0x1dd51f0, 0x1dd49c4)) // CSc::Get
            return;
    L1dd49c4:
        r[8].ud[0] = r[2].ud[0] & 0xff;
        r[4] = r[17];
        r[5] = r[16];
        r[6].ud[0] = sx(call.sp() + 0x80);
        r[7].ud[0] = sx(call.sp() + 0x90);
        if (call.callGuest(8, 0x15c310, 0x1dd49e0)) // set2DSprite
            return;
    L1dd49e0:
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xb0) = 0;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xb4) = 0;
        r[2].ud[0] = 0x20;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xb8) = r[2].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xbc) = r[2].uw[0];
        if (call.callGuest(8, 0x1046f8, 0x1dd49fc)) // rand
            return;
    L1dd49fc:
        r[3].ud[0] = 0x18;
        bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
        r[2].ud[0] = call.ctx->hi;
        f[1] = bozo::fadd(call.ctx, DC_FIELD(CSprite, trailY0, call.ram, r[19].uw[0]), bozo::ps2f::fromInt(r[2].uw[0]));
        r[2].ud[0] = 0x40c00000;
        f[0] = r[2].uw[0];
        f[12] = bozo::fsub(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x1dd4a3c)) // fptosi
            return;
    L1dd4a3c:
        r[16] = r[2];
        if (call.callGuest(8, 0x1046f8, 0x1dd4a48)) // rand
            return;
    L1dd4a48:
        r[3].ud[0] = r[2].ud[0] & 0xf;
        if (sd(r[2].ud[0]) < 0)
        {
            if (r[3].ud[0] != 0)
            {
                r[3].ud[0] = sx(r[3].uw[0] - 0x10);
            }
        }
        f[1] = bozo::fsub(call.ctx, DC_FIELD(CSprite, trailX0, call.ram, r[19].uw[0]), bozo::ps2f::fromInt(r[3].uw[0]));
        r[2].ud[0] = 0x41000000;
        f[0] = r[2].uw[0];
        f[12] = bozo::fadd(call.ctx, f[0], f[1]);
        if (call.callGuest(8, 0x1110b0, 0x1dd4a8c)) // fptosi
            return;
    L1dd4a8c:
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xa0) = r[2].uw[0];
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xa4) = r[16].uw[0];
        r[2].ud[0] = 0x10;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xa8) = r[2].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xac) = r[2].uw[0];
        if (call.callGuest(8, 0x12e280, 0x1dd4aa8)) // GetVif1Packet
            return;
    L1dd4aa8:
        r[17] = r[2];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1de0f10;
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x1dd4ac8)) // CTextureManager::GetTexture
            return;
    L1dd4ac8:
        r[16] = r[2];
        if (call.callGuest(8, 0x1046f8, 0x1dd4ad4)) // rand
            return;
    L1dd4ad4:
        r[5].ud[0] = r[2].ud[0] & 0x7f;
        if (sd(r[2].ud[0]) < 0)
        {
            if (r[5].ud[0] != 0)
            {
                r[5].ud[0] = sx(r[5].uw[0] - 0x80);
            }
        }
        r[4].ud[0] = sx(call.gpRelative(-0x63c8));
        if (call.callGuest(8, 0x1dd51f0, 0x1dd4af8)) // CSc::Get
            return;
    L1dd4af8:
        r[8].ud[0] = r[2].ud[0] & 0xff;
        r[4] = r[17];
        r[5] = r[16];
        r[6].ud[0] = sx(call.sp() + 0xa0);
        r[7].ud[0] = sx(call.sp() + 0xb0);
        if (call.callGuest(8, 0x15c310, 0x1dd4b14)) // set2DSprite
            return;
    L1dd4b14:
        r[3].ud[0] = 0x1de0000;
        r[6].ud[0] = sx(call.sp() + 0xf0);
        r[5].ud[0] = dword(call, 0x1ddbd58u);
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(titleSpriteFaders(call.ram).faderNo8To9));
        r[3].ud[0] = titleSpriteFaders(call.ram).faderNo10;
        dword(call, r[6].uw[0]) = r[5].ud[0];
        half(call, r[6].uw[0] + 0x8) = static_cast<uint16_t>(r[4].uw[0]);
        byte(call, r[6].uw[0] + 0xa) = static_cast<uint8_t>(r[3].uw[0]);
        r[17].ud[0] = 1;
        goto L1dd4c74;
        for (;;)
        {
        L1dd4b44:
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xd0) = 0;
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xd4) = 0;
            r[2].ud[0] = 0x20;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xd8) = r[2].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xdc) = r[2].uw[0];
            if (call.callGuest(8, 0x1046f8, 0x1dd4b60)) // rand
                return;
        L1dd4b60:
            r[3].ud[0] = r[2].ud[0] & 0xf;
            if (sd(r[2].ud[0]) < 0)
            {
                if (r[3].ud[0] != 0)
                {
                    r[3].ud[0] = sx(r[3].uw[0] - 0x10);
                }
            }
            r[18].ud[0] = sx(r[17].uw[0] << 2);
            f[1] = bozo::fadd(call.ctx, word(call, (r[18].uw[0] + r[19].uw[0]) + 0x30), bozo::ps2f::fromInt(r[3].uw[0]));
            r[2].ud[0] = 0x40800000;
            f[0] = r[2].uw[0];
            f[12] = bozo::fadd(call.ctx, f[0], f[1]);
            if (call.callGuest(8, 0x1110b0, 0x1dd4bac)) // fptosi
                return;
        L1dd4bac:
            r[16] = r[2];
            if (call.callGuest(8, 0x1046f8, 0x1dd4bb8)) // rand
                return;
        L1dd4bb8:
            r[3].ud[0] = r[2].ud[0] & 0x7;
            if (sd(r[2].ud[0]) < 0)
            {
                if (r[3].ud[0] != 0)
                {
                    r[3].ud[0] = sx(r[3].uw[0] - 0x8);
                }
            }
            f[1] = bozo::fsub(call.ctx, word(call, r[19].uw[0] + r[18].uw[0]), bozo::ps2f::fromInt(r[3].uw[0]));
            r[2].ud[0] = 0x41000000;
            f[0] = r[2].uw[0];
            f[12] = bozo::fadd(call.ctx, f[0], f[1]);
            if (call.callGuest(8, 0x1110b0, 0x1dd4c00)) // fptosi
                return;
        L1dd4c00:
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xc0) = r[2].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xc4) = r[16].uw[0];
            r[2].ud[0] = 8;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xc8) = r[2].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xcc) = r[2].uw[0];
            if (call.callGuest(8, 0x12e280, 0x1dd4c1c)) // GetVif1Packet
                return;
        L1dd4c1c:
            r[16] = r[2];
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[2].ud[0] = 0x1de0000;
            r[5].ud[0] = 0x1de0f10;
            r[6].ud[0] = sx(0xffffffff);
            if (call.callGuest(8, 0x1312d0, 0x1dd4c3c)) // CTextureManager::GetTexture
                return;
        L1dd4c3c:
            r[18] = r[2];
            r[2].ud[0] = sx(r[17].uw[0] + call.sp());
            r[5].ud[0] = byte(call, r[2].uw[0] + 0xf0);
            r[4].ud[0] = sx(call.gpRelative(-0x63c8));
            if (call.callGuest(8, 0x1dd51f0, 0x1dd4c54)) // CSc::Get
                return;
        L1dd4c54:
            r[8].ud[0] = r[2].ud[0] & 0xff;
            r[4] = r[16];
            r[5] = r[18];
            r[6].ud[0] = sx(call.sp() + 0xc0);
            r[7].ud[0] = sx(call.sp() + 0xd0);
            if (call.callGuest(8, 0x15c310, 0x1dd4c70)) // set2DSprite
                return;
        L1dd4c70:
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        L1dd4c74:
            r[3].ud[0] = sd(r[17].ud[0]) < 12 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1dd4b44))
                return;
        }
    L1dd4c80:
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0x100, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dd4760, 0x1dd47f8, 0x1dd4810, 0x1dd481c, 0x1dd4838, 0x1dd4858, 0x1dd4864, 0x1dd488c,
                              0x1dd48a8, 0x1dd47c0, 0x1dd48d4, 0x1dd4908, 0x1dd4914, 0x1dd4958, 0x1dd4974, 0x1dd4994,
                              0x1dd49a0, 0x1dd49c4, 0x1dd49e0, 0x1dd49fc, 0x1dd4a3c, 0x1dd4a48, 0x1dd4a8c, 0x1dd4aa8,
                              0x1dd4ac8, 0x1dd4ad4, 0x1dd4af8, 0x1dd4b14, 0x1dd4b60, 0x1dd4bac, 0x1dd4bb8, 0x1dd4c00,
                              0x1dd4c1c, 0x1dd4c3c, 0x1dd4c54, 0x1dd4c70, 0x1dd4b44);

    // CSprite::Se(): a leaf (no calls).
    DC_OVERLAY_ROUTINE(title, 0x1dd4cb0, "Se__7CSpriteFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = sx(DC_FIELD(CSprite, started, call.ram, r[4].uw[0]));
        return;
    }

    // CCursol::CCursol(): a leaf (no calls).
    DC_OVERLAY_ROUTINE(title, 0x1dd4cc0, "__ct__7CCursolFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        DC_FIELD(CCursol, selected, call.ram, r[4].uw[0]) = 0;
        r[2].ud[0] = 0x43900000;
        DC_FIELD(CCursol, posY, call.ram, r[4].uw[0]) = r[2].uw[0];
        DC_FIELD(CCursol, targetY, call.ram, r[4].uw[0]) = r[2].uw[0];
        DC_FIELD(CCursol, rowLevel4, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(CCursol, rowLevel3, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(CCursol, rowLevel2, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(CCursol, rowLevel1, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(CCursol, rowLevel0, call.ram, r[4].uw[0]) = 0;
        r[2] = r[4];
        return;
    }

    // CCursol::Init(): a leaf (no calls).
    DC_OVERLAY_ROUTINE(title, 0x1dd4cf0, "Init__7CCursolFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        DC_FIELD(CCursol, selected, call.ram, r[4].uw[0]) = 0;
        r[3].ud[0] = 0x43900000;
        DC_FIELD(CCursol, posY, call.ram, r[4].uw[0]) = r[3].uw[0];
        DC_FIELD(CCursol, targetY, call.ram, r[4].uw[0]) = r[3].uw[0];
        DC_FIELD(CCursol, rowLevel4, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(CCursol, rowLevel3, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(CCursol, rowLevel2, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(CCursol, rowLevel1, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(CCursol, rowLevel0, call.ram, r[4].uw[0]) = 0;
        return;
    }

    // CCursol::Move(): a leaf (no calls).
    DC_OVERLAY_ROUTINE(title, 0x1dd4d20, "Move__7CCursolFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        f[0] = DC_FIELD(CCursol, targetY, call.ram, r[4].uw[0]);
        f[2] = DC_FIELD(CCursol, posY, call.ram, r[4].uw[0]);
        {
            const bool c = bozo::ps2f::le(f[0], f[2]);
            call.leaveCondition(c);
            if (c)
                goto L1dd4d94;
        }
        f[1] = bozo::fsub(call.ctx, f[0], f[2]);
        DC_FIELD(CCursol, posY, call.ram, r[4].uw[0]) = bozo::fadd(call.ctx, f[2], bozo::fdiv(call.ctx, f[1], 0x40800000u));
        f[2] = DC_FIELD(CCursol, targetY, call.ram, r[4].uw[0]);
        f[1] = bozo::fsub(call.ctx, f[2], DC_FIELD(CCursol, posY, call.ram, r[4].uw[0]));
        r[2].ud[0] = 0x3f800000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L1dd4d90;
        }
        DC_FIELD(CCursol, posY, call.ram, r[4].uw[0]) = f[2];
        r[2].ud[0] = 1;
        DC_FIELD(CCursol, arrived, call.ram, r[4].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
        goto L1dd4d94;
    L1dd4d90:
        DC_FIELD(CCursol, arrived, call.ram, r[4].uw[0]) = static_cast<uint8_t>(0);
    L1dd4d94:
        f[0] = DC_FIELD(CCursol, targetY, call.ram, r[4].uw[0]);
        f[2] = DC_FIELD(CCursol, posY, call.ram, r[4].uw[0]);
        {
            const bool c = bozo::ps2f::lt(f[0], f[2]);
            call.leaveCondition(c);
            if (!c)
                goto L1dd4e08;
        }
        f[1] = bozo::fsub(call.ctx, f[2], f[0]);
        DC_FIELD(CCursol, posY, call.ram, r[4].uw[0]) = bozo::fsub(call.ctx, f[2], bozo::fdiv(call.ctx, f[1], 0x40800000u));
        f[2] = DC_FIELD(CCursol, targetY, call.ram, r[4].uw[0]);
        f[1] = bozo::fsub(call.ctx, DC_FIELD(CCursol, posY, call.ram, r[4].uw[0]), f[2]);
        r[2].ud[0] = 0x3f800000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L1dd4e04;
        }
        DC_FIELD(CCursol, posY, call.ram, r[4].uw[0]) = f[2];
        r[2].ud[0] = 1;
        DC_FIELD(CCursol, arrived, call.ram, r[4].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
        goto L1dd4e08;
    L1dd4e04:
        DC_FIELD(CCursol, arrived, call.ram, r[4].uw[0]) = static_cast<uint8_t>(0);
    L1dd4e08:
        r[3].ud[0] = sx(DC_FIELD(CCursol, selected, call.ram, r[4].uw[0]));
        r[2].ud[0] = 4;
        if (r[3].ud[0] == r[2].ud[0])
            goto L1dd500c;
        r[2].ud[0] = 3;
        if (r[3].ud[0] == r[2].ud[0])
            goto L1dd4f9c;
        r[2].ud[0] = 2;
        if (r[3].ud[0] != r[2].ud[0])
        {
            r[2].ud[0] = 1;
            if (r[3].ud[0] != r[2].ud[0])
            {
                if (r[3].ud[0] != 0)
                {
                    goto L1dd5074;
                }
                r[2].ud[0] = sx(DC_FIELD(CCursol, rowLevel0, call.ram, r[4].uw[0]));
                r[1].ud[0] = sd(r[2].ud[0]) < 127 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[2].ud[0] = sx(r[2].uw[0] + 0x8);
                    DC_FIELD(CCursol, rowLevel0, call.ram, r[4].uw[0]) = r[2].uw[0];
                }
                r[2].ud[0] = sx(DC_FIELD(CCursol, rowLevel1, call.ram, r[4].uw[0]));
                if (sd(r[2].ud[0]) > 0)
                {
                    r[2].ud[0] = sx(r[2].uw[0] - 0x8);
                    DC_FIELD(CCursol, rowLevel1, call.ram, r[4].uw[0]) = r[2].uw[0];
                }
                r[2].ud[0] = sx(DC_FIELD(CCursol, rowLevel2, call.ram, r[4].uw[0]));
                if (sd(r[2].ud[0]) > 0)
                {
                    r[2].ud[0] = sx(r[2].uw[0] - 0x8);
                    DC_FIELD(CCursol, rowLevel2, call.ram, r[4].uw[0]) = r[2].uw[0];
                }
                r[2].ud[0] = sx(DC_FIELD(CCursol, rowLevel3, call.ram, r[4].uw[0]));
                if (sd(r[2].ud[0]) > 0)
                {
                    r[2].ud[0] = sx(r[2].uw[0] - 0x8);
                    DC_FIELD(CCursol, rowLevel3, call.ram, r[4].uw[0]) = r[2].uw[0];
                }
                r[2].ud[0] = sx(DC_FIELD(CCursol, rowLevel4, call.ram, r[4].uw[0]));
                if (sd(r[2].ud[0]) <= 0)
                    goto L1dd5074;
                r[2].ud[0] = sx(r[2].uw[0] - 0x8);
                DC_FIELD(CCursol, rowLevel4, call.ram, r[4].uw[0]) = r[2].uw[0];
                goto L1dd5074;
            }
            r[2].ud[0] = sx(DC_FIELD(CCursol, rowLevel0, call.ram, r[4].uw[0]));
            if (sd(r[2].ud[0]) > 0)
            {
                r[2].ud[0] = sx(r[2].uw[0] - 0x8);
                DC_FIELD(CCursol, rowLevel0, call.ram, r[4].uw[0]) = r[2].uw[0];
            }
            r[2].ud[0] = sx(DC_FIELD(CCursol, rowLevel1, call.ram, r[4].uw[0]));
            r[1].ud[0] = sd(r[2].ud[0]) < 127 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = sx(r[2].uw[0] + 0x8);
                DC_FIELD(CCursol, rowLevel1, call.ram, r[4].uw[0]) = r[2].uw[0];
            }
            r[2].ud[0] = sx(DC_FIELD(CCursol, rowLevel2, call.ram, r[4].uw[0]));
            if (sd(r[2].ud[0]) > 0)
            {
                r[2].ud[0] = sx(r[2].uw[0] - 0x8);
                DC_FIELD(CCursol, rowLevel2, call.ram, r[4].uw[0]) = r[2].uw[0];
            }
            r[2].ud[0] = sx(DC_FIELD(CCursol, rowLevel3, call.ram, r[4].uw[0]));
            if (sd(r[2].ud[0]) > 0)
            {
                r[2].ud[0] = sx(r[2].uw[0] - 0x8);
                DC_FIELD(CCursol, rowLevel3, call.ram, r[4].uw[0]) = r[2].uw[0];
            }
            r[2].ud[0] = sx(DC_FIELD(CCursol, rowLevel4, call.ram, r[4].uw[0]));
            if (sd(r[2].ud[0]) <= 0)
                goto L1dd5074;
            r[2].ud[0] = sx(r[2].uw[0] - 0x8);
            DC_FIELD(CCursol, rowLevel4, call.ram, r[4].uw[0]) = r[2].uw[0];
        }
        else
        {
            r[2].ud[0] = sx(DC_FIELD(CCursol, rowLevel0, call.ram, r[4].uw[0]));
            if (sd(r[2].ud[0]) > 0)
            {
                r[2].ud[0] = sx(r[2].uw[0] - 0x8);
                DC_FIELD(CCursol, rowLevel0, call.ram, r[4].uw[0]) = r[2].uw[0];
            }
            r[2].ud[0] = sx(DC_FIELD(CCursol, rowLevel1, call.ram, r[4].uw[0]));
            if (sd(r[2].ud[0]) > 0)
            {
                r[2].ud[0] = sx(r[2].uw[0] - 0x8);
                DC_FIELD(CCursol, rowLevel1, call.ram, r[4].uw[0]) = r[2].uw[0];
            }
            r[2].ud[0] = sx(DC_FIELD(CCursol, rowLevel2, call.ram, r[4].uw[0]));
            r[1].ud[0] = sd(r[2].ud[0]) < 127 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = sx(r[2].uw[0] + 0x8);
                DC_FIELD(CCursol, rowLevel2, call.ram, r[4].uw[0]) = r[2].uw[0];
            }
            r[2].ud[0] = sx(DC_FIELD(CCursol, rowLevel3, call.ram, r[4].uw[0]));
            if (sd(r[2].ud[0]) > 0)
            {
                r[2].ud[0] = sx(r[2].uw[0] - 0x8);
                DC_FIELD(CCursol, rowLevel3, call.ram, r[4].uw[0]) = r[2].uw[0];
            }
            r[2].ud[0] = sx(DC_FIELD(CCursol, rowLevel4, call.ram, r[4].uw[0]));
            if (sd(r[2].ud[0]) > 0)
            {
                r[2].ud[0] = sx(r[2].uw[0] - 0x8);
                DC_FIELD(CCursol, rowLevel4, call.ram, r[4].uw[0]) = r[2].uw[0];
                goto L1dd5074;
            L1dd4f9c:
                r[2].ud[0] = sx(DC_FIELD(CCursol, rowLevel0, call.ram, r[4].uw[0]));
                if (sd(r[2].ud[0]) > 0)
                {
                    r[2].ud[0] = sx(r[2].uw[0] - 0x8);
                    DC_FIELD(CCursol, rowLevel0, call.ram, r[4].uw[0]) = r[2].uw[0];
                }
                r[2].ud[0] = sx(DC_FIELD(CCursol, rowLevel1, call.ram, r[4].uw[0]));
                if (sd(r[2].ud[0]) > 0)
                {
                    r[2].ud[0] = sx(r[2].uw[0] - 0x8);
                    DC_FIELD(CCursol, rowLevel1, call.ram, r[4].uw[0]) = r[2].uw[0];
                }
                r[2].ud[0] = sx(DC_FIELD(CCursol, rowLevel2, call.ram, r[4].uw[0]));
                if (sd(r[2].ud[0]) > 0)
                {
                    r[2].ud[0] = sx(r[2].uw[0] - 0x8);
                    DC_FIELD(CCursol, rowLevel2, call.ram, r[4].uw[0]) = r[2].uw[0];
                }
                r[2].ud[0] = sx(DC_FIELD(CCursol, rowLevel3, call.ram, r[4].uw[0]));
                r[1].ud[0] = sd(r[2].ud[0]) < 127 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[2].ud[0] = sx(r[2].uw[0] + 0x8);
                    DC_FIELD(CCursol, rowLevel3, call.ram, r[4].uw[0]) = r[2].uw[0];
                }
                r[2].ud[0] = sx(DC_FIELD(CCursol, rowLevel4, call.ram, r[4].uw[0]));
                if (sd(r[2].ud[0]) > 0)
                {
                    r[2].ud[0] = sx(r[2].uw[0] - 0x8);
                    DC_FIELD(CCursol, rowLevel4, call.ram, r[4].uw[0]) = r[2].uw[0];
                    goto L1dd5074;
                L1dd500c:
                    r[2].ud[0] = sx(DC_FIELD(CCursol, rowLevel0, call.ram, r[4].uw[0]));
                    if (sd(r[2].ud[0]) > 0)
                    {
                        r[2].ud[0] = sx(r[2].uw[0] - 0x8);
                        DC_FIELD(CCursol, rowLevel0, call.ram, r[4].uw[0]) = r[2].uw[0];
                    }
                    r[2].ud[0] = sx(DC_FIELD(CCursol, rowLevel1, call.ram, r[4].uw[0]));
                    if (sd(r[2].ud[0]) > 0)
                    {
                        r[2].ud[0] = sx(r[2].uw[0] - 0x8);
                        DC_FIELD(CCursol, rowLevel1, call.ram, r[4].uw[0]) = r[2].uw[0];
                    }
                    r[2].ud[0] = sx(DC_FIELD(CCursol, rowLevel2, call.ram, r[4].uw[0]));
                    if (sd(r[2].ud[0]) > 0)
                    {
                        r[2].ud[0] = sx(r[2].uw[0] - 0x8);
                        DC_FIELD(CCursol, rowLevel2, call.ram, r[4].uw[0]) = r[2].uw[0];
                    }
                    r[2].ud[0] = sx(DC_FIELD(CCursol, rowLevel3, call.ram, r[4].uw[0]));
                    if (sd(r[2].ud[0]) > 0)
                    {
                        r[2].ud[0] = sx(r[2].uw[0] - 0x8);
                        DC_FIELD(CCursol, rowLevel3, call.ram, r[4].uw[0]) = r[2].uw[0];
                    }
                    r[2].ud[0] = sx(DC_FIELD(CCursol, rowLevel4, call.ram, r[4].uw[0]));
                    r[1].ud[0] = sd(r[2].ud[0]) < 127 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        r[2].ud[0] = sx(r[2].uw[0] + 0x8);
                        DC_FIELD(CCursol, rowLevel4, call.ram, r[4].uw[0]) = r[2].uw[0];
                    }
                }
            }
        }
    L1dd5074:
        f[1] = DC_FIELD(CCursol, targetY, call.ram, r[4].uw[0]);
        f[0] = DC_FIELD(CCursol, posY, call.ram, r[4].uw[0]);
        {
            const bool c = bozo::ps2f::eq(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L1dd5098;
        }
        r[2].ud[0] = 1;
        goto L1dd509c;
    L1dd5098:
        r[2] = {};
    L1dd509c:
        return;
    }

    // CCursol::Set(float): a leaf (no calls).
    DC_OVERLAY_ROUTINE(title, 0x1dd50b0, "Set__7CCursolFf", leaf, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        DC_FIELD(CCursol, targetY, call.ram, r[4].uw[0]) = f[12];
        return;
    }

    // CCursol::GetSelect(): a leaf (no calls).
    DC_OVERLAY_ROUTINE(title, 0x1dd50c0, "GetSelect__7CCursolFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = sx(DC_FIELD(CCursol, selected, call.ram, r[4].uw[0]));
        return;
    }

    // CCursol::GetPos(): it calls fptosi.
    DC_OVERLAY_ROUTINE(title, 0x1dd50d0, "GetPos__7CCursolFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1dd50e4: goto L1dd50e4;
        default: break;
        }
        call.open(0x10, saves);
        f[12] = DC_FIELD(CCursol, posY, call.ram, r[4].uw[0]);
        if (call.callGuest(8, 0x1110b0, 0x1dd50e4)) // fptosi
            return;
    L1dd50e4:
        call.close(0x10, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dd50d0, 0x1dd50e4);

    // CScFader::In(): a leaf (no calls).
    DC_OVERLAY_ROUTINE(title, 0x1dd5100, "In__8CScFaderFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = sx(DC_FIELD(CScFader, level, call.ram, r[4].uw[0]));
        r[1].ud[0] = sd(r[2].ud[0]) < 128 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            DC_FIELD(CScFader, level, call.ram, r[4].uw[0]) = r[2].uw[0] + 0x2;
            r[2].ud[0] = sx(DC_FIELD(CScFader, level, call.ram, r[4].uw[0]));
            r[1].ud[0] = sd(r[2].ud[0]) < 129 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[2].ud[0] = 0x80;
                DC_FIELD(CScFader, level, call.ram, r[4].uw[0]) = r[2].uw[0];
            }
            r[2] = {};
        }
        else
        {
            r[2].ud[0] = 1;
        }
        return;
    }

    // CScFader::In2(): a leaf (no calls).
    DC_OVERLAY_ROUTINE(title, 0x1dd5150, "In2__8CScFaderFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = sx(DC_FIELD(CScFader, level, call.ram, r[4].uw[0]));
        r[1].ud[0] = sd(r[2].ud[0]) < 128 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            DC_FIELD(CScFader, level, call.ram, r[4].uw[0]) = r[2].uw[0] + 0x8;
            r[2].ud[0] = sx(DC_FIELD(CScFader, level, call.ram, r[4].uw[0]));
            r[1].ud[0] = sd(r[2].ud[0]) < 129 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[2].ud[0] = 0x80;
                DC_FIELD(CScFader, level, call.ram, r[4].uw[0]) = r[2].uw[0];
            }
            r[2] = {};
        }
        else
        {
            r[2].ud[0] = 1;
        }
        return;
    }

    // CScFader::Out(): a leaf (no calls).
    DC_OVERLAY_ROUTINE(title, 0x1dd51a0, "Out__8CScFaderFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = sx(DC_FIELD(CScFader, level, call.ram, r[4].uw[0]));
        r[1].ud[0] = sd(r[2].ud[0]) < -3 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            DC_FIELD(CScFader, level, call.ram, r[4].uw[0]) = r[2].uw[0] - 0x2;
            r[2].ud[0] = sx(DC_FIELD(CScFader, level, call.ram, r[4].uw[0]));
            r[1].ud[0] = sd(r[2].ud[0]) < -4 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = sx(0xfffffffc);
                DC_FIELD(CScFader, level, call.ram, r[4].uw[0]) = r[2].uw[0];
            }
            r[2] = {};
        }
        else
        {
            r[2].ud[0] = 1;
        }
        return;
    }

    // CScFader::Get(int): a leaf (no calls).
    DC_OVERLAY_ROUTINE(title, 0x1dd51f0, "Get__8CScFaderFi", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = sx(DC_FIELD(CScFader, level, call.ram, r[4].uw[0]));
        r[1].ud[0] = sd(r[2].ud[0]) < sd(r[5].ud[0]) ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            if (sd(r[2].ud[0]) < 0)
            {
                r[2] = {};
                goto L1dd5214;
            }
        L1dd5214:
        }
        else
        {
            r[2] = r[5];
        }
        return;
    }

    // CScFader::Skip(): a leaf (no calls).
    DC_OVERLAY_ROUTINE(title, 0x1dd5230, "Skip__8CScFaderFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = 0x80;
        DC_FIELD(CScFader, level, call.ram, r[4].uw[0]) = r[3].uw[0];
        return;
    }

    // TiPlayVolSE(int, int, int, float): it calls CSound::GetSeNo, CSound::GetSeInfTbl, fptosi, CSound::SE_Play.
    DC_OVERLAY_ROUTINE(title, 0x1dd5240, "TiPlayVolSE__Fiiif", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {19, 0x40}, {18, 0x30}, {17, 0x20},
                                                                    {16, 0x10}};
        switch (call.from)
        {
        case 0x1dd5278: goto L1dd5278;
        case 0x1dd5288: goto L1dd5288;
        case 0x1dd52ac: goto L1dd52ac;
        case 0x1dd52f0: goto L1dd52f0;
        default: break;
        }
        call.open(0x60, saves);
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[19] = r[4];
        r[18] = r[5];
        r[17] = r[6];
        f[20] = f[12];
        r[4].ud[0] = sx(call.gpRelative(-0x72c4));
        if (call.callGuest(8, 0x143b70, 0x1dd5278)) // CSound::GetSeNo
            return;
    L1dd5278:
        r[16] = r[2];
        r[4].ud[0] = sx(call.gpRelative(-0x72c4));
        if (call.callGuest(8, 0x143b60, 0x1dd5288)) // CSound::GetSeInfTbl
            return;
    L1dd5288:
        r[3].ud[0] = sx(r[16].uw[0] << 2);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, (r[3].uw[0] + r[2].uw[0]) + 0x2)));
        f[0] = bozo::ps2f::fromInt(r[2].uw[0]);
        f[12] = bozo::fmul(call.ctx, f[0], f[20]);
        if (call.callGuest(8, 0x1110b0, 0x1dd52ac)) // fptosi
            return;
    L1dd52ac:
        if (sd(r[2].ud[0]) < 0)
        {
            r[2] = {};
        }
        r[1].ud[0] = sd(r[2].ud[0]) < 128 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[2].ud[0] = 0x7f;
        }
        r[4].ud[0] = sx(call.gpRelative(-0x72c4));
        r[5] = r[19];
        r[6] = r[18];
        r[7] = r[17];
        r[8].ud[0] = 0x40;
        r[9].ud[0] = 0x7f;
        r[10] = r[2];
        r[11] = {};
        if (call.callGuest(8, 0x1455f0, 0x1dd52f0)) // CSound::SE_Play
            return;
    L1dd52f0:
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0x60, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dd5240, 0x1dd5278, 0x1dd5288, 0x1dd52ac, 0x1dd52f0);
}
