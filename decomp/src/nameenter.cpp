// The name entry (InitNameRegist, NameEnterKey, NameEnterDraw and their draws): its name, textures and table left
// guest RAM for the native world (world.h: name...), and its state is a typed record there (world.h: NameSelect, was
// 0x1DABC40).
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

    // void InitNameRegist(int, int, ...): the name entry set up: the character and its name (nameEnterChara,
    // nameEnterName), the cursor.
    DC_ROUTINE(0x2384a0, "InitNameRegist__FiiP1", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x2384c8: goto L2384c8;
        case 0x2384e8: goto L2384e8;
        case 0x2384fc: goto L2384fc;
        case 0x238504: goto L238504;
        case 0x238520: goto L238520;
        case 0x23853c: goto L23853c;
        case 0x2385f8: goto L2385f8;
        case 0x23860c: goto L23860c;
        default: break;
        }
        call.open(0x40, saves);
        r[18] = r[4];
        r[16] = r[5];
        r[17] = r[6];
        if (call.callGuest(8, 0x13ecc0, 0x2384c8)) // StartReadBG
            return;
    L2384c8:
        if (r[17].ud[0] == 0)
        {
            r[17].ud[0] = sx(world().readBuffer);
            goto L2384dc;
        }
    L2384dc:
        r[4] = r[17];
        if (call.callGuest(8, 0x22bc00, 0x2384e8)) // MenuCalcBufAlignment
            return;
    L2384e8:
        r[3].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x29f5d0;
        r[5] = r[2];
        if (call.callGuest(8, 0x22bab0, 0x2384fc)) // LoadFileBGMenuData
            return;
    L2384fc:
        if (call.callGuest(8, 0x22ba00, 0x238504)) // GetMenuLangFlag
            return;
    L238504:
        r[1].ud[0] = 0x1db0000;
        world().nameSelect.lang = static_cast<uint16_t>(r[2].uw[0]);
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x78;
        if (call.callGuest(8, 0x12b920, 0x238520)) // CGamePad::MenuModeOn
            return;
    L238520:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0xf000;
        r[6].ud[0] = 0x1e;
        r[7].ud[0] = 9;
        if (call.callGuest(8, 0x12b560, 0x23853c)) // CGamePad::SetAutoRepeat
            return;
    L23853c:
        r[1].ud[0] = 0x1db0000;
        world().nameSelect.chara = static_cast<uint16_t>(r[18].uw[0]);
        r[2].ud[0] = 4;
        r[1].ud[0] = 0x1db0000;
        world().nameSelect.focus = static_cast<uint16_t>(r[2].uw[0]);
        r[1].ud[0] = 0x1db0000;
        world().nameSelect.cursor = 0;
        r[1].ud[0] = 0x1db0000;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.lang));
        r[2].ud[0] = 1;
        if (r[3].ud[0] != r[2].ud[0])
        {
            if (r[3].ud[0] != 0)
            {
                goto L23858c;
            }
            r[1].ud[0] = 0x1db0000;
            world().nameSelect.table = static_cast<uint16_t>(0);
        }
        else
        {
        L23858c:
            r[2].ud[0] = 2;
            r[1].ud[0] = 0x1db0000;
            world().nameSelect.table = static_cast<uint16_t>(r[2].uw[0]);
        }
        r[1].ud[0] = 0x1db0000;
        world().nameSelect.row = static_cast<uint16_t>(0);
        r[2].ud[0] = 1;
        r[1].ud[0] = 0x1db0000;
        world().nameSelect.state = static_cast<uint16_t>(r[2].uw[0]);
        r[1].ud[0] = 0x1db0000;
        world().nameSelect.frames = 0;
        r[1].ud[0] = 0x1db0000;
        world().nameSelect.drawn = static_cast<uint16_t>(0);
        r[1].ud[0] = 0x1db0000;
        world().nameSelect.textureBlock = static_cast<uint16_t>(r[16].uw[0]);
        r[2].ud[0] = 0x42c80000;
        r[1].ud[0] = 0x1db0000;
        world().nameSelect.x = r[2].uw[0];
        r[2].ud[0] = 0x43720000;
        r[1].ud[0] = 0x1db0000;
        world().nameSelect.y = r[2].uw[0];
        r[1].ud[0] = 0x1db0000;
        world().nameSelect.blink = 0;
        r[1].ud[0] = 0x1db0000;
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.chara));
        r[4].ud[0] = sx(world().saveDataPtr);
        if (call.callGuest(8, 0x157b50, 0x2385f8)) // CSaveData::GetCharaName
            return;
    L2385f8:
        w.nameEnterName = r[2].uw[0];
        r[1].ud[0] = 0x1db0000;
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.chara));
        if (call.callGuest(8, 0x23c770, 0x23860c)) // NameDefaultSet
            return;
    L23860c:
        r[1].ud[0] = 0x1db0000;
        world().nameSelect.length = static_cast<uint16_t>(0);
        call.close(0x40, saves);
    }
    DC_RESUMES(0x2384a0, 0x2384c8, 0x2384e8, 0x2384fc, 0x238504, 0x238520, 0x23853c, 0x2385f8, 0x23860c);

    // void DrawCharaName(int, int, int, int, int): a character's name drawn.
    DC_ROUTINE(0x238760, "DrawCharaName__Fiiiii", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x2387f0: goto L2387f0;
        case 0x238840: goto L238840;
        case 0x2387cc: goto L2387cc;
        default: break;
        }
        call.open(0xa0, saves);
        r[20] = r[6];
        r[19] = r[7];
        r[18] = r[8];
        r[16] = r[5];
        r[3].ud[0] = 0x290000;
        r[5].ud[0] = 0x2959c0;
        r[4].ud[0] = sx(call.sp() + 0x88);
        r[3].ud[0] = dword(call, r[5].uw[0]);
        f[0] = nameTextureInit(call.ram).texture2;
        dword(call, r[4].uw[0]) = r[3].ud[0];
        word(call, r[4].uw[0] + 0x8) = f[0];
        r[3].ud[0] = sx(w.nameTexture3);
        word(call, call.sp() + 0x88) = r[3].uw[0];
        r[3].ud[0] = sx(w.nameTexture2);
        word(call, call.sp() + 0x8c) = r[3].uw[0];
        r[3].ud[0] = sx(w.nameTexture1);
        word(call, call.sp() + 0x90) = r[3].uw[0];
        r[17] = {};
        goto L238848;
    L2387cc:
        r[3].ud[0] = sx(r[17].uw[0] << 1);
        r[2].ud[0] = sx(w.nameEnterName);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0])));
        r[4].ud[0] = sx(call.sp() + 0x88);
        r[6].ud[0] = sx(call.sp() + 0x98);
        r[7].ud[0] = sx(call.sp() + 0x9c);
        if (call.callGuest(8, 0x2386a0, 0x2387f0)) // GetNameTextureInfo
            return;
    L2387f0:
        r[4].ud[0] = sx(word(call, call.sp() + 0x9c));
        r[3].ud[0] = sx(word(call, call.sp() + 0x98));
        word(call, call.sp() + 0x70) = r[3].uw[0];
        word(call, call.sp() + 0x74) = r[4].uw[0];
        r[3].ud[0] = 0x16;
        word(call, call.sp() + 0x78) = r[3].uw[0];
        word(call, call.sp() + 0x7c) = r[3].uw[0];
        word(call, call.sp() + 0x60) = r[16].uw[0];
        word(call, call.sp() + 0x64) = r[20].uw[0];
        word(call, call.sp() + 0x68) = r[3].uw[0];
        word(call, call.sp() + 0x6c) = r[3].uw[0];
        r[7].ud[0] = r[19].ud[0] & 0xff;
        r[8] = r[7];
        r[9] = r[7];
        r[4] = r[2];
        r[5].ud[0] = sx(call.sp() + 0x60);
        r[6].ud[0] = sx(call.sp() + 0x70);
        r[10] = r[18];
        if (call.callGuest(8, 0x22cf90, 0x238840)) // DrawMenu2DSprite
            return;
    L238840:
        r[16].ud[0] = sx(r[16].uw[0] + 0x16);
        r[17].ud[0] = sx(r[17].uw[0] + 0x1);
    L238848:
        r[3].ud[0] = sd(r[17].ud[0]) < 10 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x2387cc))
                return;
            goto L2387cc;
        }
        call.close(0xa0, saves);
    }
    DC_RESUMES(0x238760, 0x2387f0, 0x238840, 0x2387cc);

    // void DrawNameRegiWaku(int, int, int, int, int): the name entry's frame drawn.
    DC_ROUTINE(0x238880, "DrawNameRegiWaku__Fiiiii", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x70}, {21, 0x60}, {20, 0x50}, {19, 0x40},
                                                                    {18, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x238900: goto L238900;
        case 0x23891c: goto L23891c;
        case 0x238940: goto L238940;
        case 0x238964: goto L238964;
        case 0x238a34: goto L238a34;
        case 0x2389d0: goto L2389d0;
        default: break;
        }
        call.open(0xd0, saves);
        word(call, call.sp()) = f[20];
        r[17] = r[4];
        r[21] = r[5];
        r[20] = r[6];
        r[19] = r[7];
        r[18] = r[8];
        r[1].ud[0] = 0x1db0000;
        r[3].ud[0] = sx(world().nameSelect.blink);
        r[2].ud[0] = 0x1d;
        bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
        r[2].ud[0] = call.ctx->hi;
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        f[0] = gpWord(call, -0x7f80);
        f[20] = bozo::fmul(call.ctx, f[0], f[1]);
        f[0] = r[4].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[12] = bozo::fadd(call.ctx, f[0], f[20]);
        if (call.callGuest(8, 0x1110b0, 0x238900)) // fptosi
            return;
    L238900:
        word(call, call.sp() + 0x80) = r[2].uw[0];
        f[0] = r[21].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[12] = bozo::fadd(call.ctx, f[0], f[20]);
        if (call.callGuest(8, 0x1110b0, 0x23891c)) // fptosi
            return;
    L23891c:
        r[16].ud[0] = sx(call.sp() + 0x84);
        word(call, r[16].uw[0]) = r[2].uw[0];
        r[2].ud[0] = sx(r[17].uw[0] + r[20].uw[0]);
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[12] = bozo::fsub(call.ctx, f[0], f[20]);
        if (call.callGuest(8, 0x1110b0, 0x238940)) // fptosi
            return;
    L238940:
        r[17].ud[0] = sx(call.sp() + 0x88);
        word(call, r[17].uw[0]) = r[2].uw[0];
        r[2].ud[0] = sx(r[21].uw[0] + r[20].uw[0]);
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[12] = bozo::fsub(call.ctx, f[0], f[20]);
        if (call.callGuest(8, 0x1110b0, 0x238964)) // fptosi
            return;
    L238964:
        r[6].ud[0] = sx(call.sp() + 0x8c);
        word(call, r[6].uw[0]) = r[2].uw[0];
        r[3].ud[0] = 0x290000;
        r[3].ud[0] = 0x2959d0;
        r[4].ud[0] = sx(call.sp() + 0x90);
        lq(call.ram, r[3].uw[0], &r[3]);
        sq(call.ram, r[4].uw[0], &r[3]);
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, call.sp() + 0x80)));
        half(call, call.sp() + 0x90) = static_cast<uint16_t>(r[5].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[16].uw[0])));
        half(call, call.sp() + 0x92) = static_cast<uint16_t>(r[3].uw[0]);
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[17].uw[0])));
        half(call, call.sp() + 0x94) = static_cast<uint16_t>(r[4].uw[0]);
        half(call, call.sp() + 0x96) = static_cast<uint16_t>(r[3].uw[0]);
        half(call, call.sp() + 0x98) = static_cast<uint16_t>(r[5].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[6].uw[0])));
        half(call, call.sp() + 0x9a) = static_cast<uint16_t>(r[3].uw[0]);
        half(call, call.sp() + 0x9c) = static_cast<uint16_t>(r[4].uw[0]);
        half(call, call.sp() + 0x9e) = static_cast<uint16_t>(r[3].uw[0]);
        r[3].ud[0] = 0x290000;
        r[3].ud[0] = 0x2959e0;
        r[4].ud[0] = sx(call.sp() + 0xa0);
        lq(call.ram, r[3].uw[0], &r[3]);
        sq(call.ram, r[4].uw[0], &r[3]);
        r[16] = {};
        goto L238a38;
    L2389d0:
        r[2].ud[0] = sx(r[16].uw[0] << 2);
        r[4].ud[0] = sx(r[2].uw[0] + call.sp());
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[4].uw[0] + 0xa2)));
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[4].uw[0] + 0xa0)));
        word(call, call.sp() + 0xc0) = r[2].uw[0];
        word(call, call.sp() + 0xc4) = r[3].uw[0];
        r[2].ud[0] = 0x10;
        word(call, call.sp() + 0xc8) = r[2].uw[0];
        word(call, call.sp() + 0xcc) = r[2].uw[0];
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[4].uw[0] + 0x92)));
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[4].uw[0] + 0x90)));
        word(call, call.sp() + 0xb0) = r[2].uw[0];
        word(call, call.sp() + 0xb4) = r[3].uw[0];
        r[2].ud[0] = 0xc;
        word(call, call.sp() + 0xb8) = r[2].uw[0];
        word(call, call.sp() + 0xbc) = r[2].uw[0];
        r[7].ud[0] = r[19].ud[0] & 0xff;
        r[8] = r[7];
        r[9] = r[7];
        r[4].ud[0] = sx(w.nameTexture0);
        r[5].ud[0] = sx(call.sp() + 0xb0);
        r[6].ud[0] = sx(call.sp() + 0xc0);
        r[10] = r[18];
        if (call.callGuest(8, 0x22cf90, 0x238a34)) // DrawMenu2DSprite
            return;
    L238a34:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L238a38:
        r[3].ud[0] = sd(r[16].ud[0]) < 4 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x2389d0))
                return;
            goto L2389d0;
        }
        f[20] = word(call, call.sp());
        call.close(0xd0, saves);
    }
    DC_RESUMES(0x238880, 0x238900, 0x23891c, 0x238940, 0x238964, 0x238a34, 0x2389d0);

    // void DrawCharaNameUp(int, int, int, int): the name being entered drawn above the table.
    DC_ROUTINE(0x238a70, "DrawCharaNameUp__Fiiii", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x80}, {23, 0x70}, {22, 0x60}, {21, 0x50},
                                                                    {20, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x238b1c: goto L238b1c;
        case 0x238b38: goto L238b38;
        case 0x238b60: goto L238b60;
        case 0x238bbc: goto L238bbc;
        case 0x238c20: goto L238c20;
        case 0x238c80: goto L238c80;
        case 0x238c90: goto L238c90;
        case 0x238ca4: goto L238ca4;
        case 0x238d14: goto L238d14;
        case 0x238d40: goto L238d40;
        case 0x238d50: goto L238d50;
        case 0x238d60: goto L238d60;
        case 0x238dbc: goto L238dbc;
        case 0x238de8: goto L238de8;
        case 0x238e0c: goto L238e0c;
        case 0x238e34: goto L238e34;
        case 0x238eec: goto L238eec;
        case 0x238e70: goto L238e70;
        case 0x238f90: goto L238f90;
        case 0x238fe4: goto L238fe4;
        case 0x239010: goto L239010;
        case 0x239068: goto L239068;
        default: break;
        }
        call.open(0x190, saves);
        r[22] = r[4];
        r[23] = r[5];
        r[17] = r[6];
        r[16] = r[7];
        r[1].ud[0] = 0x1db0000;
        r[20].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.chara));
        r[18].ud[0] = sx(r[22].uw[0] - 0x2);
        r[19].ud[0] = sx(r[23].uw[0] + 0xe);
        r[4] = {};
        r[3].ud[0] = 0x6a;
        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[20].uw[0], r[3].uw[0]);
        r[1].ud[0] = sd(r[20].ud[0]) < 3 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[4] = r[3];
            r[2].ud[0] = sx(r[20].uw[0] - 0x3);
            r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
        }
        word(call, call.sp() + 0xe0) = r[4].uw[0];
        word(call, call.sp() + 0xe4) = r[2].uw[0];
        r[2].ud[0] = 0x6a;
        word(call, call.sp() + 0xe8) = r[2].uw[0];
        word(call, call.sp() + 0xec) = r[2].uw[0];
        word(call, call.sp() + 0xd0) = r[18].uw[0];
        word(call, call.sp() + 0xd4) = r[19].uw[0];
        r[2].ud[0] = 0x58;
        word(call, call.sp() + 0xd8) = r[2].uw[0];
        word(call, call.sp() + 0xdc) = r[2].uw[0];
        r[4].ud[0] = sx(w.nameEnterChara);
        r[5].ud[0] = sx(call.sp() + 0xd0);
        r[6].ud[0] = sx(call.sp() + 0xe0);
        r[7] = r[16];
        if (call.callGuest(8, 0x22cf20, 0x238b1c)) // DrawMenu2DSprite
            return;
    L238b1c:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29f5e0;
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x238b38)) // CTextureManager::GetTexture
            return;
    L238b38:
        r[3].ud[0] = 0x3f800000;
        f[13] = r[3].uw[0];
        r[6].ud[0] = sx(r[18].uw[0] + 0x66);
        r[7].ud[0] = sx(r[19].uw[0] + 0x10);
        r[4] = r[2];
        r[5].ud[0] = sx(0xffffffff);
        f[12] = gpWord(call, -0x7e44);
        r[8] = r[16];
        if (call.callGuest(8, 0x217010, 0x238b60)) // DrawMenuHelpWindow
            return;
    L238b60:
        word(call, call.sp() + 0x100) = 0;
        r[2].ud[0] = 0x100;
        word(call, call.sp() + 0x104) = r[2].uw[0];
        r[3].ud[0] = 0x1a;
        word(call, call.sp() + 0x108) = r[3].uw[0];
        r[2].ud[0] = 0x18;
        word(call, call.sp() + 0x10c) = r[2].uw[0];
        r[2].ud[0] = sx(r[18].uw[0] + 0x61);
        word(call, call.sp() + 0xf0) = r[2].uw[0];
        r[2].ud[0] = sx(r[19].uw[0] + 0x10);
        word(call, call.sp() + 0xf4) = r[2].uw[0];
        word(call, call.sp() + 0xf8) = r[3].uw[0];
        r[2].ud[0] = 0x17;
        word(call, call.sp() + 0xfc) = r[2].uw[0];
        r[7].ud[0] = r[17].ud[0] & 0xff;
        r[8] = r[7];
        r[9] = r[7];
        r[4].ud[0] = sx(w.nameTexture0);
        r[5].ud[0] = sx(call.sp() + 0xf0);
        r[6].ud[0] = sx(call.sp() + 0x100);
        r[10] = r[16];
        if (call.callGuest(8, 0x22cf90, 0x238bbc)) // DrawMenu2DSprite
            return;
    L238bbc:
        r[2].ud[0] = 0x1a;
        word(call, call.sp() + 0x120) = r[2].uw[0];
        r[2].ud[0] = 0x100;
        word(call, call.sp() + 0x124) = r[2].uw[0];
        r[2].ud[0] = 0xac;
        word(call, call.sp() + 0x128) = r[2].uw[0];
        r[2].ud[0] = 0x18;
        word(call, call.sp() + 0x12c) = r[2].uw[0];
        r[2].ud[0] = sx(r[18].uw[0] + 0x7b);
        word(call, call.sp() + 0x110) = r[2].uw[0];
        r[2].ud[0] = sx(r[19].uw[0] + 0x10);
        word(call, call.sp() + 0x114) = r[2].uw[0];
        r[2].ud[0] = 0xd2;
        word(call, call.sp() + 0x118) = r[2].uw[0];
        r[2].ud[0] = 0x17;
        word(call, call.sp() + 0x11c) = r[2].uw[0];
        r[7].ud[0] = r[17].ud[0] & 0xff;
        r[8] = r[7];
        r[9] = r[7];
        r[4].ud[0] = sx(w.nameTexture0);
        r[5].ud[0] = sx(call.sp() + 0x110);
        r[6].ud[0] = sx(call.sp() + 0x120);
        r[10] = r[16];
        if (call.callGuest(8, 0x22cf90, 0x238c20)) // DrawMenu2DSprite
            return;
    L238c20:
        r[2].ud[0] = 0xc6;
        word(call, call.sp() + 0x140) = r[2].uw[0];
        r[2].ud[0] = 0x100;
        word(call, call.sp() + 0x144) = r[2].uw[0];
        r[3].ud[0] = 0x1a;
        word(call, call.sp() + 0x148) = r[3].uw[0];
        r[2].ud[0] = 0x18;
        word(call, call.sp() + 0x14c) = r[2].uw[0];
        r[2].ud[0] = sx(r[18].uw[0] + 0x14d);
        word(call, call.sp() + 0x130) = r[2].uw[0];
        r[2].ud[0] = sx(r[19].uw[0] + 0x10);
        word(call, call.sp() + 0x134) = r[2].uw[0];
        word(call, call.sp() + 0x138) = r[3].uw[0];
        r[2].ud[0] = 0x17;
        word(call, call.sp() + 0x13c) = r[2].uw[0];
        r[7].ud[0] = r[17].ud[0] & 0xff;
        r[8] = r[7];
        r[9] = r[7];
        r[4].ud[0] = sx(w.nameTexture0);
        r[5].ud[0] = sx(call.sp() + 0x130);
        r[6].ud[0] = sx(call.sp() + 0x140);
        r[10] = r[16];
        if (call.callGuest(8, 0x22cf90, 0x238c80)) // DrawMenu2DSprite
            return;
    L238c80:
        r[1].ud[0] = 0x1da0000;
        r[4].ud[0] = sx(atoraNameMes(call.ram).fontTexture);
        if (call.callGuest(8, 0x22d0e0, 0x238c90)) // MenuTextureReload
            return;
    L238c90:
        r[5].ud[0] = sx(r[20].uw[0] - 0x4c4);
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = 0x1da52d0;
        if (call.callGuest(8, 0x14eff0, 0x238ca4)) // ClsMes::GetMesLen_system
            return;
    L238ca4:
        r[3].ud[0] = 0x290000;
        r[3].ud[0] = 0x2959f0;
        r[8].ud[0] = sx(call.sp() + 0x90);
        lq(call.ram, r[3].uw[0], &r[7]);
        r[6].ud[0] = nameCharWidths(call.ram).widths45;
        f[3] = nameCharWidths(call.ram).width6;
        sq(call.ram, r[8].uw[0], &r[7]);
        dword(call, r[8].uw[0] + 0x10) = r[6].ud[0];
        word(call, r[8].uw[0] + 0x18) = f[3];
        r[1].ud[0] = 0x1db0000;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.lang));
        r[3].ud[0] = sx(r[3].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + call.sp());
        f[2] = word(call, r[3].uw[0] + 0x90);
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = 0x40000000;
        f[0] = r[2].uw[0];
        f[0] = bozo::fdiv(call.ctx, f[1], f[0]);
        f[1] = bozo::fmul(call.ctx, f[2], f[0]);
        r[2].ud[0] = 0x43910000;
        f[0] = r[2].uw[0];
        f[12] = bozo::fsub(call.ctx, f[0], f[1]);
        if (call.callGuest(8, 0x1110b0, 0x238d14)) // fptosi
            return;
    L238d14:
        r[1].ud[0] = 0x1da0000;
        atoraNameMes(call.ram).line0X = r[2].uw[0];
        r[2].ud[0] = 0x52;
        r[1].ud[0] = 0x1da0000;
        atoraNameMes(call.ram).line0Y = r[2].uw[0];
        r[1].ud[0] = 0x1da0000;
        atoraNameMes(call.ram).alpha = r[16].uw[0];
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = 0x1da52d0;
        if (call.callGuest(8, 0x14dd90, 0x238d40)) // ClsMes::Step
            return;
    L238d40:
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = 0x1da52d0;
        if (call.callGuest(8, 0x153310, 0x238d50)) // ClsMes::DrawMesWin
            return;
    L238d50:
        r[1].ud[0] = 0x1db0000;
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.textureBlock));
        if (call.callGuest(8, 0x22d0e0, 0x238d60)) // MenuTextureReload
            return;
    L238d60:
        r[1].ud[0] = 0x1db0000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.focus));
        r[1].ud[0] = sd(r[2].ud[0]) < 6 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2].ud[0] = sx(r[18].uw[0] + 0x59);
            word(call, call.sp() + 0xb0) = r[2].uw[0];
            r[2].ud[0] = sx(r[19].uw[0] + 0x19);
            word(call, call.sp() + 0xb4) = r[2].uw[0];
            r[3].ud[0] = 0x18;
            word(call, call.sp() + 0xb8) = r[3].uw[0];
            word(call, call.sp() + 0xbc) = r[3].uw[0];
            word(call, call.sp() + 0xc0) = r[3].uw[0];
            r[2].ud[0] = 0x1d8;
            word(call, call.sp() + 0xc4) = r[2].uw[0];
            word(call, call.sp() + 0xc8) = r[3].uw[0];
            word(call, call.sp() + 0xcc) = r[3].uw[0];
            r[4].ud[0] = sx(w.nameTexture0);
            r[5].ud[0] = sx(call.sp() + 0xb0);
            r[6].ud[0] = sx(call.sp() + 0xc0);
            r[7] = r[16];
            if (call.callGuest(8, 0x22cf20, 0x238dbc)) // DrawMenu2DSprite
                return;
        L238dbc:
            r[2].ud[0] = sx(word(call, call.sp() + 0xc0));
            r[2].ud[0] = sx(r[2].uw[0] + 0x19);
            word(call, call.sp() + 0xc0) = r[2].uw[0];
            r[2].ud[0] = sx(r[18].uw[0] + 0x14b);
            word(call, call.sp() + 0xb0) = r[2].uw[0];
            r[4].ud[0] = sx(w.nameTexture0);
            r[5].ud[0] = sx(call.sp() + 0xb0);
            r[6].ud[0] = sx(call.sp() + 0xc0);
            r[7] = r[16];
            if (call.callGuest(8, 0x22cf20, 0x238de8)) // DrawMenu2DSprite
                return;
        }
    L238de8:
        r[18].ud[0] = sx(r[22].uw[0] + 0x78);
        r[19].ud[0] = sx(r[23].uw[0] + 0x3a);
        r[4] = r[20];
        r[5] = r[18];
        r[6] = r[19];
        r[7] = r[17];
        r[8] = r[16];
        if (call.callGuest(8, 0x238760, 0x238e0c)) // DrawCharaName
            return;
    L238e0c:
        r[18].ud[0] = sx(r[22].uw[0] + 0x7a);
        r[19].ud[0] = sx(r[23].uw[0] + 0x52);
        r[1].ud[0] = 0x1db0000;
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.focus));
        r[3].ud[0] = 7;
        if (r[4].ud[0] == r[3].ud[0])
        {
            r[21].ud[0] = 0xa;
            goto L238e5c;
        L238e34:
            r[4].ud[0] = sx(w.nameEnterName);
            r[3].ud[0] = sx(r[21].uw[0] << 1);
            r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] - 0x2)));
            if (r[4].ud[0] != 0)
            {
                r[3].ud[0] = 0xe6;
                if (r[4].ud[0] != r[3].ud[0])
                    goto L238e64;
            }
            r[21].ud[0] = sx(r[21].uw[0] - 0x1);
        L238e5c:
            if (sd(r[21].ud[0]) > 0)
            {
                if (call.checkpoint(32, 0x238e34))
                    return;
                goto L238e34;
            }
        }
    L238e64:
        r[20] = {};
        goto L238ef4;
    L238e70:
        r[4] = r[17];
        r[1].ud[0] = 0x1db0000;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.focus));
        r[2].ud[0] = 7;
        if (r[3].ud[0] == r[2].ud[0])
        {
            r[1].ud[0] = sd(r[20].ud[0]) < sd(r[21].ud[0]) ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[4].ud[0] = 0x38;
            }
        }
        r[2].ud[0] = 0x1d6;
        word(call, call.sp() + 0x160) = r[2].uw[0];
        r[2].ud[0] = 0x148;
        word(call, call.sp() + 0x164) = r[2].uw[0];
        r[3].ud[0] = 0x12;
        word(call, call.sp() + 0x168) = r[3].uw[0];
        r[2].ud[0] = 2;
        word(call, call.sp() + 0x16c) = r[2].uw[0];
        word(call, call.sp() + 0x150) = r[18].uw[0];
        word(call, call.sp() + 0x154) = r[19].uw[0];
        word(call, call.sp() + 0x158) = r[3].uw[0];
        word(call, call.sp() + 0x15c) = r[2].uw[0];
        r[7].ud[0] = r[4].ud[0] & 0xff;
        r[8] = r[7];
        r[9] = r[7];
        r[4].ud[0] = sx(w.nameTexture0);
        r[5].ud[0] = sx(call.sp() + 0x150);
        r[6].ud[0] = sx(call.sp() + 0x160);
        r[10] = r[16];
        if (call.callGuest(8, 0x22cf90, 0x238eec)) // DrawMenu2DSprite
            return;
    L238eec:
        r[18].ud[0] = sx(r[18].uw[0] + 0x16);
        r[20].ud[0] = sx(r[20].uw[0] + 0x1);
    L238ef4:
        r[3].ud[0] = sd(r[20].ud[0]) < 10 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x238e70))
                return;
            goto L238e70;
        }
        r[1].ud[0] = 0x1db0000;
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.length));
        r[3].ud[0] = sd(r[5].ud[0]) < 10 ? 1 : 0;
        if (r[3].ud[0] == 0)
        {
            r[5].ud[0] = 9;
        }
        r[4].ud[0] = sx(r[22].uw[0] + 0x6e);
        r[3].ud[0] = sx(r[5].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 1);
        r[3].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 1);
        r[18].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
        r[19].ud[0] = sx(r[23].uw[0] + 0x30);
        r[1].ud[0] = 0x1db0000;
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.state));
        r[3].ud[0] = 2;
        if (r[4].ud[0] != r[3].ud[0])
        {
            r[3].ud[0] = 1;
            if (r[4].ud[0] != r[3].ud[0])
            {
                goto L238f60;
            L238f60:
                r[1].ud[0] = 0x1db0000;
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.focus));
                r[1].ud[0] = sd(r[3].ud[0]) < 6 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[4] = r[18];
                    r[5] = r[19];
                    r[6].ud[0] = 0x1e;
                    r[7] = r[17];
                    r[8] = r[16];
                    if (call.callGuest(8, 0x238880, 0x238f90)) // DrawNameRegiWaku
                        return;
                L238f90:
                    r[1].ud[0] = 0x1db0000;
                    r[2].ud[0] = sx(world().nameSelect.blink);
                    r[3].ud[0] = sx(r[2].uw[0] - 0xf);
                    r[1].ud[0] = 0x1db0000;
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.focus));
                    r[2].ud[0] = sd(r[2].ud[0]) < 6 ? 1 : 0;
                    if (r[2].ud[0] == 0)
                    {
                        r[3] = {};
                    }
                    r[2].ud[0] = 0x1f;
                    bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                    r[2].ud[0] = call.ctx->hi;
                    f[0] = r[2].uw[0];
                    f[1] = bozo::ps2f::fromInt(f[0]);
                    f[0] = gpWord(call, -0x7e40);
                    f[12] = bozo::fmul(call.ctx, f[0], f[1]);
                    if (call.callGuest(8, 0x11d8a0, 0x238fe4)) // sinf
                        return;
                L238fe4:
                    r[2].ud[0] = 0x40800000;
                    f[1] = r[2].uw[0];
                    f[1] = bozo::fmul(call.ctx, f[1], f[0]);
                    r[2].ud[0] = sx(r[19].uw[0] - 0x14);
                    f[0] = r[2].uw[0];
                    f[0] = bozo::ps2f::fromInt(f[0]);
                    f[12] = bozo::fadd(call.ctx, f[0], f[1]);
                    if (call.callGuest(8, 0x1110b0, 0x239010)) // fptosi
                        return;
                L239010:
                    r[19] = r[2];
                    r[2].ud[0] = 0x1e8;
                    word(call, call.sp() + 0x180) = r[2].uw[0];
                    r[2].ud[0] = 0x148;
                    word(call, call.sp() + 0x184) = r[2].uw[0];
                    r[3].ud[0] = 0x18;
                    word(call, call.sp() + 0x188) = r[3].uw[0];
                    word(call, call.sp() + 0x18c) = r[3].uw[0];
                    r[2].ud[0] = sx(r[18].uw[0] + 0x14);
                    word(call, call.sp() + 0x170) = r[2].uw[0];
                    word(call, call.sp() + 0x174) = r[19].uw[0];
                    word(call, call.sp() + 0x178) = r[3].uw[0];
                    word(call, call.sp() + 0x17c) = r[3].uw[0];
                    r[7].ud[0] = r[17].ud[0] & 0xff;
                    r[8] = r[7];
                    r[9] = r[7];
                    r[4].ud[0] = sx(w.nameTexture0);
                    r[5].ud[0] = sx(call.sp() + 0x170);
                    r[6].ud[0] = sx(call.sp() + 0x180);
                    r[10] = r[16];
                    if (call.callGuest(8, 0x22cf90, 0x239068)) // DrawMenu2DSprite
                        return;
                }
            }
        }
    L239068:
        call.close(0x190, saves);
    }
    DC_RESUMES(0x238a70, 0x238b1c, 0x238b38, 0x238b60, 0x238bbc, 0x238c20, 0x238c80, 0x238c90, 0x238ca4, 0x238d14,
               0x238d40, 0x238d50, 0x238d60, 0x238dbc, 0x238de8, 0x238e0c, 0x238e34, 0x238eec, 0x238e70, 0x238f90,
               0x238fe4, 0x239010, 0x239068);

    // void DrawNameTemplete(int, int, int, int): the letters' table drawn.
    DC_ROUTINE(0x2390a0, "DrawNameTemplete__Fiiii", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
                                                                    {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x239144: goto L239144;
        case 0x239168: goto L239168;
        case 0x2391a4: goto L2391a4;
        case 0x23926c: goto L23926c;
        case 0x2392f4: goto L2392f4;
        case 0x239338: goto L239338;
        case 0x2393b8: goto L2393b8;
        case 0x2394dc: goto L2394dc;
        case 0x239514: goto L239514;
        case 0x23942c: goto L23942c;
        case 0x239764: goto L239764;
        case 0x23979c: goto L23979c;
        case 0x23968c: goto L23968c;
        case 0x23995c: goto L23995c;
        case 0x239860: goto L239860;
        default: break;
        }
        call.open(0x210, saves);
        r[23] = r[4];
        r[30] = r[5];
        r[21] = r[6];
        r[20] = r[7];
        r[1].ud[0] = 0x1db0000;
        r[16].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.table));
        r[1].ud[0] = 0x1db0000;
        r[22].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.lastCursor));
        r[3].ud[0] = sx(call.sp() + 0x208);
        r[2].ud[0] = dword(call, call.gpRelative(-0x75f0));
        dword(call, r[3].uw[0]) = r[2].ud[0];
        word(call, call.sp() + 0x150) = 0;
        word(call, call.sp() + 0x154) = 0;
        r[3].ud[0] = 0x200;
        word(call, call.sp() + 0x158) = r[3].uw[0];
        r[2].ud[0] = 0x100;
        word(call, call.sp() + 0x15c) = r[2].uw[0];
        word(call, call.sp() + 0x140) = r[23].uw[0];
        word(call, call.sp() + 0x144) = r[30].uw[0];
        word(call, call.sp() + 0x148) = r[3].uw[0];
        word(call, call.sp() + 0x14c) = r[2].uw[0];
        r[7].ud[0] = r[6].ud[0] & 0xff;
        r[8] = r[7];
        r[9] = r[7];
        r[4].ud[0] = sx(w.nameTexture0);
        r[5].ud[0] = sx(call.sp() + 0x140);
        r[6].ud[0] = sx(call.sp() + 0x150);
        r[10] = r[20];
        if (call.callGuest(8, 0x22cf90, 0x239144)) // DrawMenu2DSprite
            return;
    L239144:
        r[1].ud[0] = 0x1db0000;
        r[19].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.lang));
        if (sd(r[19].ud[0]) > 0)
        {
            r[19].ud[0] = 1;
        }
        r[2].ud[0] = 0x290000;
        r[5].ud[0] = 0x295a10;
        r[4].ud[0] = sx(call.sp() + 0xc0);
        r[3].ud[0] = 2;
    L239168:
        lq(call.ram, r[5].uw[0], &r[2]);
        r[5].ud[0] = sx(r[5].uw[0] + 0x10);
        r[3].ud[0] = sx(r[3].uw[0] - 0x1);
        sq(call.ram, r[4].uw[0], &r[2]);
        r[4].ud[0] = sx(r[4].uw[0] + 0x10);
        if (sd(r[3].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x239168))
                return;
            goto L239168;
        }
        r[3].ud[0] = dword(call, r[5].uw[0]);
        f[2] = word(call, r[5].uw[0] + 0x8);
        dword(call, r[4].uw[0]) = r[3].ud[0];
        word(call, r[4].uw[0] + 0x8) = f[2];
        r[2].ud[0] = 0x290000;
        r[5].ud[0] = 0x295a40;
        r[4].ud[0] = sx(call.sp() + 0xf0);
        r[3].ud[0] = 2;
    L2391a4:
        lq(call.ram, r[5].uw[0], &r[2]);
        r[5].ud[0] = sx(r[5].uw[0] + 0x10);
        r[3].ud[0] = sx(r[3].uw[0] - 0x1);
        sq(call.ram, r[4].uw[0], &r[2]);
        r[4].ud[0] = sx(r[4].uw[0] + 0x10);
        if (sd(r[3].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x2391a4))
                return;
            goto L2391a4;
        }
        r[3].ud[0] = dword(call, r[5].uw[0]);
        f[2] = word(call, r[5].uw[0] + 0x8);
        dword(call, r[4].uw[0]) = r[3].ud[0];
        word(call, r[4].uw[0] + 0x8) = f[2];
        r[5].ud[0] = 0x18;
        r[1].ud[0] = 0x1db0000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.state));
        r[3].ud[0] = 6;
        if (r[2].ud[0] == r[3].ud[0])
        {
            r[2].ud[0] = sx(r[19].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 1);
            r[2].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
            r[6].ud[0] = sx(r[2].uw[0] << 1);
            r[2].ud[0] = sx(r[6].uw[0] + call.sp());
            r[7].ud[0] = sx(r[22].uw[0] << 1);
            r[2].ud[0] = sx(r[7].uw[0] + r[2].uw[0]);
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0xc0)));
            r[17].ud[0] = sx(r[23].uw[0] + r[2].uw[0]);
            bozo::div(call.ctx->hi, call.ctx->lo, r[22].uw[0], r[3].uw[0]);
            if (r[3].ud[0] == 0)
            {
                call.ctx->pc = 0x23921c; bozo_break(call.ram, call.ctx, call.rt, 0x7);
            }
            r[3].ud[0] = call.ctx->lo;
            r[2].ud[0] = sx(r[3].uw[0] << 3);
            r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[3].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
            r[2].ud[0] = sx(r[30].uw[0] + 0x6);
            r[18].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2] = {};
            r[1].ud[0] = sd(r[22].ud[0]) < 6 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[4] = {};
                r[3].ud[0] = 0x148;
            }
            else
            {
                r[4].ud[0] = 6;
                r[3].ud[0] = 0x160;
                goto L239284;
            L23926c:
                r[9].ud[0] = sx(r[6].uw[0] + call.sp());
                r[8].ud[0] = sx(r[4].uw[0] << 1);
                r[8].ud[0] = sx(r[8].uw[0] + r[9].uw[0]);
                r[8].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[8].uw[0] + 0xf0)));
                r[2].ud[0] = sx(r[2].uw[0] + r[8].uw[0]);
                r[4].ud[0] = sx(r[4].uw[0] + 0x1);
            }
        L239284:
            r[8].ud[0] = sd(r[4].ud[0]) < sd(r[22].ud[0]) ? 1 : 0;
            if (r[8].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x23926c))
                    return;
                goto L23926c;
            }
            r[4].ud[0] = 5;
            if (r[22].ud[0] == r[4].ud[0])
            {
                r[18].ud[0] = sx(r[18].uw[0] + 0x4);
                r[5].ud[0] = 0x28;
            }
            r[4].ud[0] = sx(r[6].uw[0] + call.sp());
            r[4].ud[0] = sx(r[7].uw[0] + r[4].uw[0]);
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[4].uw[0] + 0xf0)));
            word(call, call.sp() + 0x170) = r[2].uw[0];
            word(call, call.sp() + 0x174) = r[3].uw[0];
            word(call, call.sp() + 0x178) = r[4].uw[0];
            word(call, call.sp() + 0x17c) = r[5].uw[0];
            word(call, call.sp() + 0x160) = r[17].uw[0];
            word(call, call.sp() + 0x164) = r[18].uw[0];
            word(call, call.sp() + 0x168) = r[4].uw[0];
            word(call, call.sp() + 0x16c) = r[5].uw[0];
            r[7].ud[0] = r[21].ud[0] & 0xff;
            r[8] = r[7];
            r[9] = r[7];
            r[4].ud[0] = sx(w.nameTexture0);
            r[5].ud[0] = sx(call.sp() + 0x160);
            r[6].ud[0] = sx(call.sp() + 0x170);
            r[10] = r[20];
            if (call.callGuest(8, 0x22cf90, 0x2392f4)) // DrawMenu2DSprite
                return;
        }
    L2392f4:
        r[2].ud[0] = sx(r[19].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 1);
        r[2].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
        r[6].ud[0] = sx(r[2].uw[0] << 1);
        r[3].ud[0] = sx(r[6].uw[0] + call.sp());
        r[2].ud[0] = sx(r[16].uw[0] << 1);
        word(call, call.sp() + 0xb0) = r[2].uw[0];
        r[2].ud[0] = sx(word(call, call.sp() + 0xb0));
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0xc0)));
        r[17].ud[0] = sx(r[23].uw[0] + r[2].uw[0]);
        r[18].ud[0] = sx(r[30].uw[0] + 0x6);
        r[4] = {};
        r[2] = {};
        goto L239350;
    L239338:
        r[5].ud[0] = sx(r[6].uw[0] + call.sp());
        r[3].ud[0] = sx(r[4].uw[0] << 1);
        r[3].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] + 0xf0)));
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
    L239350:
        r[3].ud[0] = sd(r[4].ud[0]) < sd(r[16].ud[0]) ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x239338))
                return;
            goto L239338;
        }
        r[4].ud[0] = sx(r[6].uw[0] + call.sp());
        r[3].ud[0] = sx(word(call, call.sp() + 0xb0));
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] + 0xf0)));
        word(call, call.sp() + 0x190) = r[2].uw[0];
        r[2].ud[0] = 0x148;
        word(call, call.sp() + 0x194) = r[2].uw[0];
        word(call, call.sp() + 0x198) = r[3].uw[0];
        r[2].ud[0] = 0x18;
        word(call, call.sp() + 0x19c) = r[2].uw[0];
        word(call, call.sp() + 0x180) = r[17].uw[0];
        word(call, call.sp() + 0x184) = r[18].uw[0];
        word(call, call.sp() + 0x188) = r[3].uw[0];
        word(call, call.sp() + 0x18c) = r[2].uw[0];
        r[7].ud[0] = r[21].ud[0] & 0xff;
        r[8] = r[7];
        r[9] = r[7];
        r[4].ud[0] = sx(w.nameTexture0);
        r[5].ud[0] = sx(call.sp() + 0x180);
        r[6].ud[0] = sx(call.sp() + 0x190);
        r[10] = r[20];
        if (call.callGuest(8, 0x22cf90, 0x2393b8)) // DrawMenu2DSprite
            return;
    L2393b8:
        r[19].ud[0] = sx(r[23].uw[0] + 0x38);
        r[23].ud[0] = sx(r[30].uw[0] + 0x54);
        r[18] = r[23];
        if (r[16].ud[0] == 0)
        {
            r[3].ud[0] = sx(w.nameTexture2);
            word(call, call.sp() + 0xa0) = r[3].uw[0];
        }
        r[3].ud[0] = 1;
        if (r[16].ud[0] == r[3].ud[0])
        {
            r[3].ud[0] = sx(w.nameTexture1);
            word(call, call.sp() + 0xa0) = r[3].uw[0];
        }
        r[3].ud[0] = 3;
        if (r[16].ud[0] != r[3].ud[0])
        {
            r[3].ud[0] = 2;
            if (r[16].ud[0] != r[3].ud[0])
            {
                r[3].ud[0] = 1;
                if (r[16].ud[0] != r[3].ud[0])
                {
                    if (r[16].ud[0] != 0)
                    {
                        goto L23999c;
                    }
                }
                r[17].ud[0] = sx(r[19].uw[0] - 0x8);
                r[22] = {};
                goto L23965c;
            L23942c:
                r[4].ud[0] = 0xa;
                bozo::div(call.ctx->hi, call.ctx->lo, r[22].uw[0], r[4].uw[0]);
                r[3].ud[0] = call.ctx->hi;
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 1);
                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 1);
                bozo::div(call.ctx->hi, call.ctx->lo, r[22].uw[0], r[4].uw[0]);
                if (r[4].ud[0] == 0)
                {
                    call.ctx->pc = 0x239460; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                }
                r[4].ud[0] = call.ctx->lo;
                r[3].ud[0] = sx(r[4].uw[0] << 2);
                r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                r[3].ud[0] = sx(r[3].uw[0] << 1);
                r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                r[3].ud[0] = sx(r[3].uw[0] << 1);
                word(call, call.sp() + 0x120) = r[2].uw[0];
                word(call, call.sp() + 0x124) = r[3].uw[0];
                r[3].ud[0] = 0x16;
                word(call, call.sp() + 0x128) = r[3].uw[0];
                r[2].ud[0] = 0x17;
                word(call, call.sp() + 0x12c) = r[2].uw[0];
                r[2].ud[0] = sx(r[17].uw[0] + 0x1);
                word(call, call.sp() + 0x1a0) = r[2].uw[0];
                r[2].ud[0] = sx(r[18].uw[0] + 0x1);
                word(call, call.sp() + 0x1a4) = r[2].uw[0];
                word(call, call.sp() + 0x1a8) = r[3].uw[0];
                word(call, call.sp() + 0x1ac) = r[3].uw[0];
                r[2].ud[0] = sx(r[20].uw[0] << 2);
                r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[10].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 7));
                r[4].ud[0] = sx(word(call, call.sp() + 0xa0));
                r[5].ud[0] = sx(call.sp() + 0x1a0);
                r[6].ud[0] = sx(call.sp() + 0x120);
                r[7] = {};
                r[8] = {};
                r[9] = {};
                if (call.callGuest(8, 0x22cf90, 0x2394dc)) // DrawMenu2DSprite
                    return;
            L2394dc:
                word(call, call.sp() + 0x1b0) = r[17].uw[0];
                word(call, call.sp() + 0x1b4) = r[18].uw[0];
                r[2].ud[0] = 0x16;
                word(call, call.sp() + 0x1b8) = r[2].uw[0];
                word(call, call.sp() + 0x1bc) = r[2].uw[0];
                r[7].ud[0] = r[21].ud[0] & 0xff;
                r[8] = r[7];
                r[9] = r[7];
                r[4].ud[0] = sx(word(call, call.sp() + 0xa0));
                r[5].ud[0] = sx(call.sp() + 0x1b0);
                r[6].ud[0] = sx(call.sp() + 0x120);
                r[10] = r[20];
                if (call.callGuest(8, 0x22cf90, 0x239514)) // DrawMenu2DSprite
                    return;
            L239514:
                r[1].ud[0] = sd(r[22].ud[0]) < 35 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[3].ud[0] = 0x1d;
                    if (r[22].ud[0] != r[3].ud[0])
                    {
                        r[17].ud[0] = sx(r[17].uw[0] + 0x26);
                        r[3].ud[0] = 5;
                        bozo::div(call.ctx->hi, call.ctx->lo, r[22].uw[0], r[3].uw[0]);
                        r[4].ud[0] = call.ctx->hi;
                        r[3].ud[0] = 4;
                        if (r[4].ud[0] != r[3].ud[0])
                            goto L239658;
                        r[17].ud[0] = sx(r[17].uw[0] - 0xbe);
                        r[18].ud[0] = sx(r[18].uw[0] + 0x1a);
                        goto L239658;
                    }
                }
                r[3].ud[0] = sd(r[22].ud[0]) < 80 ? 1 : 0;
                if (r[3].ud[0] == 0)
                {
                    r[18].ud[0] = sx(r[18].uw[0] + 0x1a);
                }
                else
                {
                    r[3].ud[0] = 0x36;
                    if (r[22].ud[0] != r[3].ud[0])
                    {
                        r[3].ud[0] = 0x2d;
                        if (r[22].ud[0] != r[3].ud[0])
                        {
                            r[3].ud[0] = 0x2a;
                            if (r[22].ud[0] != r[3].ud[0])
                            {
                                r[3].ud[0] = 0x25;
                                if (r[22].ud[0] != r[3].ud[0])
                                {
                                    r[3].ud[0] = 0x31;
                                    if (r[22].ud[0] != r[3].ud[0])
                                    {
                                        r[3].ud[0] = 0x2c;
                                        if (r[22].ud[0] != r[3].ud[0])
                                        {
                                            r[3].ud[0] = 0x2b;
                                            if (r[22].ud[0] != r[3].ud[0])
                                            {
                                                r[3].ud[0] = 0x24;
                                                if (r[22].ud[0] != r[3].ud[0])
                                                {
                                                    r[3].ud[0] = 0x23;
                                                    if (r[22].ud[0] != r[3].ud[0])
                                                    {
                                                        r[3].ud[0] = 0x1d;
                                                        if (r[22].ud[0] != r[3].ud[0])
                                                        {
                                                            goto L239654;
                                                        }
                                                        r[17].ud[0] = sx(r[19].uw[0] + 0xca);
                                                        r[18] = r[23];
                                                        goto L239658;
                                                    }
                                                }
                                            }
                                        }
                                        r[17].ud[0] = sx(r[17].uw[0] + 0x4c);
                                        goto L239658;
                                    }
                                    r[17].ud[0] = sx(r[17].uw[0] - 0x72);
                                    r[18].ud[0] = sx(r[18].uw[0] + 0x1a);
                                    goto L239658;
                                }
                            }
                        }
                        r[17].ud[0] = sx(r[17].uw[0] - 0x98);
                        r[18].ud[0] = sx(r[18].uw[0] + 0x1a);
                        goto L239658;
                    }
                    r[18] = r[23];
                    if (r[16].ud[0] == 0)
                    {
                        r[22].ud[0] = 0x50;
                    }
                    r[3].ud[0] = 1;
                    if (r[16].ud[0] == r[3].ud[0])
                    {
                        r[22].ud[0] = 0x4f;
                    }
                L239654:
                    r[17].ud[0] = sx(r[17].uw[0] + 0x26);
                }
            L239658:
                r[22].ud[0] = sx(r[22].uw[0] + 0x1);
            L23965c:
                r[3].ud[0] = sx(word(call, call.sp() + 0xb0));
                r[3].ud[0] = sx(r[3].uw[0] + call.sp());
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] + 0x208)));
                r[3].ud[0] = sd(r[22].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
                if (r[3].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x23942c))
                        return;
                    goto L23942c;
                }
                goto L23999c;
            }
            r[17].ud[0] = sx(r[19].uw[0] - 0xe);
            r[16] = {};
            goto L239838;
        L23968c:
            r[4].ud[0] = 0xa;
            bozo::div(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[4].uw[0]);
            r[3].ud[0] = call.ctx->hi;
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 1);
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 1);
            bozo::div(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[4].uw[0]);
            if (r[4].ud[0] == 0)
            {
                call.ctx->pc = 0x2396c0; bozo_break(call.ram, call.ctx, call.rt, 0x7);
            }
            r[4].ud[0] = call.ctx->lo;
            r[3].ud[0] = sx(r[4].uw[0] << 2);
            r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
            r[3].ud[0] = sx(r[3].uw[0] << 1);
            r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
            r[3].ud[0] = sx(r[3].uw[0] << 1);
            r[1].ud[0] = sd(r[16].ud[0]) < 52 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[3].ud[0] = sx(r[16].uw[0] - 0x34);
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 1);
                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 1);
                r[3].ud[0] = 0xb0;
            }
            word(call, call.sp() + 0x130) = r[2].uw[0];
            word(call, call.sp() + 0x134) = r[3].uw[0];
            r[3].ud[0] = 0x16;
            word(call, call.sp() + 0x138) = r[3].uw[0];
            r[2].ud[0] = 0x17;
            word(call, call.sp() + 0x13c) = r[2].uw[0];
            r[2].ud[0] = sx(r[17].uw[0] + 0x1);
            word(call, call.sp() + 0x1c0) = r[2].uw[0];
            r[2].ud[0] = sx(r[18].uw[0] + 0x1);
            word(call, call.sp() + 0x1c4) = r[2].uw[0];
            word(call, call.sp() + 0x1c8) = r[3].uw[0];
            word(call, call.sp() + 0x1cc) = r[3].uw[0];
            r[2].ud[0] = sx(r[20].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[10].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 7));
            r[4].ud[0] = sx(w.nameTexture3);
            r[5].ud[0] = sx(call.sp() + 0x1c0);
            r[6].ud[0] = sx(call.sp() + 0x130);
            r[7] = {};
            r[8] = {};
            r[9] = {};
            if (call.callGuest(8, 0x22cf90, 0x239764)) // DrawMenu2DSprite
                return;
        L239764:
            word(call, call.sp() + 0x1d0) = r[17].uw[0];
            word(call, call.sp() + 0x1d4) = r[18].uw[0];
            r[2].ud[0] = 0x16;
            word(call, call.sp() + 0x1d8) = r[2].uw[0];
            word(call, call.sp() + 0x1dc) = r[2].uw[0];
            r[7].ud[0] = r[21].ud[0] & 0xff;
            r[8] = r[7];
            r[9] = r[7];
            r[4].ud[0] = sx(w.nameTexture3);
            r[5].ud[0] = sx(call.sp() + 0x1d0);
            r[6].ud[0] = sx(call.sp() + 0x130);
            r[10] = r[20];
            if (call.callGuest(8, 0x22cf90, 0x23979c)) // DrawMenu2DSprite
                return;
        L23979c:
            r[17].ud[0] = sx(r[17].uw[0] + 0x22);
            r[1].ud[0] = sd(r[16].ud[0]) < 26 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[3].ud[0] = 0xd;
                bozo::div(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[3].uw[0]);
                r[4].ud[0] = call.ctx->hi;
                r[3].ud[0] = 0xc;
                if (r[4].ud[0] == r[3].ud[0])
                {
                    r[18].ud[0] = sx(r[18].uw[0] + 0x1a);
                    r[17].ud[0] = sx(r[17].uw[0] - 0x1ba);
                }
                r[3].ud[0] = 0x19;
                if (r[16].ud[0] != r[3].ud[0])
                    goto L239834;
                r[17].ud[0] = sx(r[19].uw[0] - 0xe);
            }
            else
            {
                r[1].ud[0] = sd(r[16].ud[0]) < 52 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[5].ud[0] = sx(r[16].uw[0] - 0x1a);
                    r[3].ud[0] = 0xd;
                    bozo::div(call.ctx->hi, call.ctx->lo, r[5].uw[0], r[3].uw[0]);
                    r[4].ud[0] = call.ctx->hi;
                    r[3].ud[0] = 0xc;
                    if (r[4].ud[0] == r[3].ud[0])
                    {
                        r[17].ud[0] = sx(r[17].uw[0] - 0x1ba);
                        r[18].ud[0] = sx(r[18].uw[0] + 0x1e);
                    }
                    r[3].ud[0] = 0x19;
                    if (r[5].ud[0] == r[3].ud[0])
                    {
                        r[17].ud[0] = sx(r[19].uw[0] - 0xe);
                    }
                }
            }
        L239834:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L239838:
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, call.sp() + 0x20c)));
            r[3].ud[0] = sd(r[16].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x23968c))
                    return;
                goto L23968c;
            }
        }
        else
        {
            r[17] = r[19];
            r[16] = {};
            goto L23998c;
        L239860:
            r[5].ud[0] = sx(r[16].uw[0] + 0x2);
            r[2].ud[0] = 0xa;
            if (r[2].ud[0] == 0)
            {
                call.ctx->pc = 0x239870; bozo_break(call.ram, call.ctx, call.rt, 0x7);
            }
            r[2].ud[0] = sd(r[16].ud[0]) < 12 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[1].ud[0] = sd(r[16].ud[0]) < 15 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[5].ud[0] = sx(r[5].uw[0] + 0x1);
                }
            }
            r[2].ud[0] = sd(r[16].ud[0]) < 15 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[1].ud[0] = sd(r[16].ud[0]) < 20 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[5].ud[0] = sx(r[5].uw[0] + 0x2);
                }
            }
            r[2].ud[0] = sd(r[16].ud[0]) < 20 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[5].ud[0] = sx(r[16].uw[0] + 0x17);
            }
            r[4].ud[0] = 0xa;
            bozo::div(call.ctx->hi, call.ctx->lo, r[5].uw[0], r[4].uw[0]);
            r[3].ud[0] = call.ctx->hi;
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 1);
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 1);
            bozo::div(call.ctx->hi, call.ctx->lo, r[5].uw[0], r[4].uw[0]);
            if (r[4].ud[0] == 0)
            {
                call.ctx->pc = 0x2398f0; bozo_break(call.ram, call.ctx, call.rt, 0x7);
            }
            r[4].ud[0] = call.ctx->lo;
            r[3].ud[0] = sx(r[4].uw[0] << 2);
            r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
            r[3].ud[0] = sx(r[3].uw[0] << 1);
            r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
            r[3].ud[0] = sx(r[3].uw[0] << 1);
            r[3].ud[0] = sx(r[3].uw[0] + 0x6e);
            word(call, call.sp() + 0x1f0) = r[2].uw[0];
            word(call, call.sp() + 0x1f4) = r[3].uw[0];
            r[3].ud[0] = 0x16;
            word(call, call.sp() + 0x1f8) = r[3].uw[0];
            r[2].ud[0] = 0x17;
            word(call, call.sp() + 0x1fc) = r[2].uw[0];
            word(call, call.sp() + 0x1e0) = r[17].uw[0];
            word(call, call.sp() + 0x1e4) = r[18].uw[0];
            word(call, call.sp() + 0x1e8) = r[3].uw[0];
            word(call, call.sp() + 0x1ec) = r[3].uw[0];
            r[7].ud[0] = r[21].ud[0] & 0xff;
            r[8] = r[7];
            r[9] = r[7];
            r[4].ud[0] = sx(w.nameTexture3);
            r[5].ud[0] = sx(call.sp() + 0x1e0);
            r[6].ud[0] = sx(call.sp() + 0x1f0);
            r[10] = r[20];
            if (call.callGuest(8, 0x22cf90, 0x23995c)) // DrawMenu2DSprite
                return;
        L23995c:
            r[17].ud[0] = sx(r[17].uw[0] + 0x26);
            r[3].ud[0] = 0xa;
            bozo::div(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[3].uw[0]);
            r[4].ud[0] = call.ctx->hi;
            r[3].ud[0] = 9;
            if (r[4].ud[0] == r[3].ud[0])
            {
                r[17].ud[0] = sx(r[17].uw[0] - 0x17c);
                r[18].ud[0] = sx(r[18].uw[0] + 0x1a);
            }
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L23998c:
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, call.sp() + 0x20e)));
            r[3].ud[0] = sd(r[16].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x239860))
                    return;
                goto L239860;
            }
        }
    L23999c:
        call.close(0x210, saves);
    }
    DC_RESUMES(0x2390a0, 0x239144, 0x239168, 0x2391a4, 0x23926c, 0x2392f4, 0x239338, 0x2393b8, 0x2394dc, 0x239514,
               0x23942c, 0x239764, 0x23979c, 0x23968c, 0x23995c, 0x239860);

    // int CheckName(): whether the name entered is allowed (NameCompare against the others).
    DC_ROUTINE(0x239a40, "CheckName__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x239a5c: goto L239a5c;
        case 0x239a90: goto L239a90;
        case 0x239b0c: goto L239b0c;
        case 0x239aec: goto L239aec;
        case 0x239b54: goto L239b54;
        case 0x239b64: goto L239b64;
        case 0x239b44: goto L239b44;
        default: break;
        }
        call.open(0x50, saves);
        r[2].ud[0] = 0x290000;
        r[5].ud[0] = 0x295a70;
        r[4].ud[0] = sx(call.sp() + 0x20);
        r[3].ud[0] = 2;
    L239a5c:
        lq(call.ram, r[5].uw[0], &r[2]);
        r[5].ud[0] = sx(r[5].uw[0] + 0x10);
        r[3].ud[0] = sx(r[3].uw[0] - 0x1);
        sq(call.ram, r[4].uw[0], &r[2]);
        r[4].ud[0] = sx(r[4].uw[0] + 0x10);
        if (sd(r[3].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x239a5c))
                return;
            goto L239a5c;
        }
        r[2].ud[0] = dword(call, r[5].uw[0]);
        dword(call, r[4].uw[0]) = r[2].ud[0];
        r[4] = {};
        r[5] = {};
        goto L239abc;
    L239a90:
        r[3].ud[0] = sx(r[5].uw[0] << 1);
        r[2].ud[0] = sx(w.nameEnterName);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0])));
        if (r[3].ud[0] == 0)
            goto L239ab4;
        r[2].ud[0] = 0xe6;
        if (r[3].ud[0] == r[2].ud[0])
        {
        L239ab4:
            r[4].ud[0] = sx(r[4].uw[0] + 0x1);
        }
        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
    L239abc:
        r[2].ud[0] = sd(r[5].ud[0]) < 10 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x239a90))
                return;
            goto L239a90;
        }
        r[2].ud[0] = sd(r[4].ud[0]) < 10 ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = 2;
        }
        else
        {
            r[9] = {};
            goto L239b24;
        L239aec:
            r[2].ud[0] = sx(r[9].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + r[9].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + call.sp());
            r[4].ud[0] = sx(w.nameEnterName);
            r[5].ud[0] = sx(r[2].uw[0] + 0x20);
            if (call.callGuest(8, 0x2399d0, 0x239b0c)) // NameCompare
                return;
        L239b0c:
            if (r[2].ud[0] == 0)
            {
                r[2] = {};
                goto L239b8c;
            }
            r[9].ud[0] = sx(r[9].uw[0] + 0x1);
        L239b24:
            r[2].ud[0] = sd(r[9].ud[0]) < 2 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x239aec))
                    return;
                goto L239aec;
            }
            r[1].ud[0] = 0x1db0000;
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.chara));
            r[16].ud[0] = sx(r[2].uw[0] - 0x1);
            goto L239b7c;
        L239b44:
            r[4].ud[0] = sx(world().saveDataPtr);
            r[5] = r[16];
            if (call.callGuest(8, 0x157b50, 0x239b54)) // CSaveData::GetCharaName
                return;
        L239b54:
            r[4].ud[0] = sx(w.nameEnterName);
            r[5] = r[2];
            if (call.callGuest(8, 0x2399d0, 0x239b64)) // NameCompare
                return;
        L239b64:
            if (r[2].ud[0] == 0)
            {
                r[2] = {};
                goto L239b8c;
            }
            r[16].ud[0] = sx(r[16].uw[0] - 0x1);
        L239b7c:
            r[1].ud[0] = sd(r[16].ud[0]) < sd(r[0].ud[0]) ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                if (call.checkpoint(32, 0x239b44))
                    return;
                goto L239b44;
            }
            r[2].ud[0] = 1;
        }
    L239b8c:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x239a40, 0x239a5c, 0x239a90, 0x239b0c, 0x239aec, 0x239b54, 0x239b64, 0x239b44);

    // void NameEnterDraw(): the name entry drawn: its frame, table, name, cursor.
    DC_ROUTINE(0x239ba0, "NameEnterDraw__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {19, 0x40}, {18, 0x30}, {17, 0x20},
                                                                    {16, 0x10}};
        switch (call.from)
        {
        case 0x239bcc: goto L239bcc;
        case 0x239be8: goto L239be8;
        case 0x239c00: goto L239c00;
        case 0x239c08: goto L239c08;
        case 0x239c20: goto L239c20;
        case 0x239c60: goto L239c60;
        case 0x239c7c: goto L239c7c;
        case 0x239c98: goto L239c98;
        case 0x239cb0: goto L239cb0;
        case 0x239ccc: goto L239ccc;
        case 0x239cec: goto L239cec;
        case 0x239d0c: goto L239d0c;
        case 0x239d2c: goto L239d2c;
        case 0x239d4c: goto L239d4c;
        case 0x239d74: goto L239d74;
        case 0x239d90: goto L239d90;
        case 0x239da4: goto L239da4;
        case 0x239db8: goto L239db8;
        case 0x239e3c: goto L239e3c;
        case 0x239e64: goto L239e64;
        case 0x239eec: goto L239eec;
        case 0x239f1c: goto L239f1c;
        case 0x239f3c: goto L239f3c;
        case 0x239f90: goto L239f90;
        case 0x239fe4: goto L239fe4;
        case 0x23a014: goto L23a014;
        case 0x23a02c: goto L23a02c;
        case 0x23a294: goto L23a294;
        case 0x23a2a0: goto L23a2a0;
        case 0x23a374: goto L23a374;
        case 0x23a390: goto L23a390;
        case 0x23a3ac: goto L23a3ac;
        case 0x23a3c8: goto L23a3c8;
        case 0x23a400: goto L23a400;
        case 0x23a464: goto L23a464;
        case 0x23a480: goto L23a480;
        case 0x23a4c0: goto L23a4c0;
        case 0x23a4cc: goto L23a4cc;
        case 0x23a4dc: goto L23a4dc;
        case 0x23a510: goto L23a510;
        case 0x23a5c0: goto L23a5c0;
        case 0x23a674: goto L23a674;
        case 0x23a69c: goto L23a69c;
        case 0x23a6b4: goto L23a6b4;
        case 0x23a6c4: goto L23a6c4;
        case 0x23a710: goto L23a710;
        case 0x23a720: goto L23a720;
        case 0x23a72c: goto L23a72c;
        case 0x23a7a8: goto L23a7a8;
        case 0x23a7b8: goto L23a7b8;
        case 0x23a7e4: goto L23a7e4;
        case 0x23a814: goto L23a814;
        default: break;
        }
        call.open(0x190, saves);
        word(call, call.sp() + 0x4) = f[21];
        word(call, call.sp()) = f[20];
        r[4] = {};
        if (call.callGuest(8, 0x15bc10, 0x239bcc)) // setbilinear
            return;
    L239bcc:
        r[1].ud[0] = 0x1db0000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.chara));
        if (r[2].ud[0] != 0)
        {
            r[4].ud[0] = 0x80;
            if (call.callGuest(8, 0x22d280, 0x239be8)) // AllFadeForMenu
                return;
        }
    L239be8:
        r[1].ud[0] = 0x1db0000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.drawn));
        if (r[2].ud[0] == 0)
        {
            if (call.callGuest(8, 0x13ece0, 0x239c00)) // ReadBG
                return;
        L239c00:
            if (call.callGuest(8, 0x13ee30, 0x239c08)) // ReadBGSync
                return;
        L239c08:
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = 0x290000;
                r[5].ud[0] = 0x295aa0;
                r[4].ud[0] = sx(call.sp() + 0x60);
                r[3].ud[0] = 2;
            L239c20:
                lq(call.ram, r[5].uw[0], &r[2]);
                r[5].ud[0] = sx(r[5].uw[0] + 0x10);
                r[3].ud[0] = sx(r[3].uw[0] - 0x1);
                sq(call.ram, r[4].uw[0], &r[2]);
                r[4].ud[0] = sx(r[4].uw[0] + 0x10);
                if (sd(r[3].ud[0]) > 0)
                {
                    if (call.checkpoint(32, 0x239c20))
                        return;
                    goto L239c20;
                }
                f[2] = word(call, r[5].uw[0]);
                word(call, r[4].uw[0]) = f[2];
                r[1].ud[0] = 0x1db0000;
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.textureBlock));
                word(call, call.sp() + 0x64) = r[2].uw[0];
                word(call, call.sp() + 0x70) = r[2].uw[0];
                r[4] = {};
                if (call.callGuest(8, 0x13ec60, 0x239c60)) // GetReadBGFile
                    return;
            L239c60:
                r[16] = r[2];
                r[4].ud[0] = sx(word(call, r[2].uw[0] + 0x8c));
                r[2].ud[0] = 0x2a0000;
                r[5].ud[0] = 0x29f610;
                r[6] = {};
                if (call.callGuest(8, 0x13f720, 0x239c7c)) // GetPackFile
                    return;
            L239c7c:
                word(call, call.sp() + 0x6c) = r[2].uw[0];
                r[1].ud[0] = 0x1db0000;
                r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.textureBlock));
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                if (call.callGuest(8, 0x133700, 0x239c98)) // CTextureManager::DeleteTextureBlock
                    return;
            L239c98:
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                r[5].ud[0] = sx(0xffffffff);
                r[6].ud[0] = sx(call.sp() + 0x60);
                if (call.callGuest(8, 0x1340c0, 0x239cb0)) // CTextureManager::LoadTextureBlockEX
                    return;
            L239cb0:
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                r[2].ud[0] = 0x2a0000;
                r[5].ud[0] = 0x29f620;
                r[6].ud[0] = sx(0xffffffff);
                if (call.callGuest(8, 0x1312d0, 0x239ccc)) // CTextureManager::GetTexture
                    return;
            L239ccc:
                w.nameTexture0 = r[2].uw[0];
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                r[2].ud[0] = 0x2a0000;
                r[5].ud[0] = 0x29f630;
                r[6].ud[0] = sx(0xffffffff);
                if (call.callGuest(8, 0x1312d0, 0x239cec)) // CTextureManager::GetTexture
                    return;
            L239cec:
                w.nameTexture1 = r[2].uw[0];
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                r[2].ud[0] = 0x2a0000;
                r[5].ud[0] = 0x29f638;
                r[6].ud[0] = sx(0xffffffff);
                if (call.callGuest(8, 0x1312d0, 0x239d0c)) // CTextureManager::GetTexture
                    return;
            L239d0c:
                w.nameTexture2 = r[2].uw[0];
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                r[2].ud[0] = 0x2a0000;
                r[5].ud[0] = 0x29f640;
                r[6].ud[0] = sx(0xffffffff);
                if (call.callGuest(8, 0x1312d0, 0x239d2c)) // CTextureManager::GetTexture
                    return;
            L239d2c:
                w.nameTexture3 = r[2].uw[0];
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                r[2].ud[0] = 0x2a0000;
                r[5].ud[0] = 0x29f650;
                r[6].ud[0] = sx(0xffffffff);
                if (call.callGuest(8, 0x1312d0, 0x239d4c)) // CTextureManager::GetTexture
                    return;
            L239d4c:
                w.nameEnterChara = r[2].uw[0];
                r[2].ud[0] = 1;
                r[1].ud[0] = 0x1db0000;
                world().nameSelect.drawn = static_cast<uint16_t>(r[2].uw[0]);
                r[4].ud[0] = sx(word(call, r[16].uw[0] + 0x8c));
                r[2].ud[0] = 0x2a0000;
                r[5].ud[0] = 0x29f660;
                r[6] = {};
                if (call.callGuest(8, 0x13f720, 0x239d74)) // GetPackFile
                    return;
            L239d74:
                r[17] = r[2];
                r[4].ud[0] = sx(word(call, r[16].uw[0] + 0x8c));
                r[2].ud[0] = 0x2a0000;
                r[5].ud[0] = 0x29f670;
                r[6] = {};
                if (call.callGuest(8, 0x13f720, 0x239d90)) // GetPackFile
                    return;
            L239d90:
                r[16] = r[2];
                r[4].ud[0] = 3;
                r[5] = r[17];
                if (call.callGuest(8, 0x22c140, 0x239da4)) // InitMenuMesSet
                    return;
            L239da4:
                r[2].ud[0] = 0x1da0000;
                r[4].ud[0] = 0x1da2350;
                r[5] = r[16];
                if (call.callGuest(8, 0x14da00, 0x239db8)) // ClsMes::SetBuff
                    return;
            L239db8:
                r[2].ud[0] = 0x290000;
                r[2].ud[0] = 0x295ac8;
                r[4].ud[0] = sx(call.sp() + 0x180);
                r[3].ud[0] = dword(call, r[2].uw[0]);
                f[0] = nameEnterDrawInit(call.ram).scale;
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(nameEnterDrawInit(call.ram).last));
                dword(call, r[4].uw[0]) = r[3].ud[0];
                word(call, r[4].uw[0] + 0x8) = f[0];
                half(call, r[4].uw[0] + 0xc) = static_cast<uint16_t>(r[2].uw[0]);
                r[1].ud[0] = 0x1db0000;
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.lang));
                r[2].ud[0] = sx(r[2].uw[0] << 1);
                r[3].ud[0] = sx(r[2].uw[0] + call.sp());
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[3].uw[0] + 0x180)));
                r[1].ud[0] = 0x1da0000;
                commonMenuMes2(call.ram).cellW = r[2].uw[0];
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[3].uw[0] + 0x181)));
                r[1].ud[0] = 0x1da0000;
                commonMenuMes2(call.ram).cellH = r[2].uw[0];
                r[1].ud[0] = 0x1da0000;
                commonMenuMes2(call.ram).fitToText = 0;
                r[1].ud[0] = 0x1da0000;
                commonMenuMes3(call.ram).fitToText = 0;
                r[1].ud[0] = 0x1db0000;
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.chara));
                r[2].ud[0] = sx(r[2].uw[0] + 0x3c);
                r[1].ud[0] = 0x1da0000;
                atoraNameMes(call.ram).textVar0 = r[2].uw[0];
                r[2].ud[0] = 0x1da0000;
                r[4].ud[0] = 0x1da52d0;
                r[5].ud[0] = 0x1e;
                if (call.callGuest(8, 0x150550, 0x239e3c)) // ClsMes::MakeMesWin
                    return;
            }
        L239e3c:
            r[1].ud[0] = 0x1db0000;
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.chara));
            if (r[3].ud[0] == 0)
                goto L23a814;
        }
        r[1].ud[0] = 0x1db0000;
        r[16].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.lang));
        r[1].ud[0] = 0x1db0000;
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.textureBlock));
        if (call.callGuest(8, 0x22d0e0, 0x239e64)) // MenuTextureReload
            return;
    L239e64:
        r[1].ud[0] = 0x1db0000;
        r[17].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.chara));
        r[18].ud[0] = 0x80;
        r[19] = r[18];
        r[1].ud[0] = 0x1db0000;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.state));
        r[2].ud[0] = 1;
        if (r[3].ud[0] != r[2].ud[0])
        {
        }
        else
        {
            r[1].ud[0] = 0x1db0000;
            r[3].ud[0] = sx(world().nameSelect.frames);
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[18].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[1].ud[0] = sd(r[18].ud[0]) < 129 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[18] = r[19];
                r[1].ud[0] = 0x1db0000;
                world().nameSelect.state = static_cast<uint16_t>(0);
            }
        }
        r[1].ud[0] = 0x1db0000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.focus));
        r[2].ud[0] = sd(r[2].ud[0]) < 6 ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[19].ud[0] = 0x38;
        }
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29f680;
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x239eec)) // CTextureManager::GetTexture
            return;
    L239eec:
        if (r[17].ud[0] == 0)
        {
            r[1].ud[0] = 0x1db0000;
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.drawn));
            if (r[3].ud[0] != 0)
                goto L239f1c;
        }
        if (r[2].ud[0] != 0)
        {
            r[4].ud[0] = 0x80;
            r[5] = r[4];
            if (call.callGuest(8, 0x22d2b0, 0x239f1c)) // FrameImageDraw
                return;
        }
    L239f1c:
        r[1].ud[0] = 0x1db0000;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.drawn));
        if (r[3].ud[0] != 0)
        {
            r[1].ud[0] = 0x1db0000;
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.textureBlock));
            if (call.callGuest(8, 0x22d0e0, 0x239f3c)) // MenuTextureReload
                return;
        L239f3c:
            r[2].ud[0] = 0x1c0;
            word(call, call.sp() + 0xf0) = r[2].uw[0];
            r[2].ud[0] = 0x100;
            word(call, call.sp() + 0xf4) = r[2].uw[0];
            r[3].ud[0] = 0x3c;
            word(call, call.sp() + 0xf8) = r[3].uw[0];
            r[2].ud[0] = 0x28;
            word(call, call.sp() + 0xfc) = r[2].uw[0];
            r[2].ud[0] = 0x30;
            word(call, call.sp() + 0xe0) = r[2].uw[0];
            r[2].ud[0] = 0x21;
            word(call, call.sp() + 0xe4) = r[2].uw[0];
            word(call, call.sp() + 0xe8) = r[3].uw[0];
            r[2].ud[0] = 0x27;
            word(call, call.sp() + 0xec) = r[2].uw[0];
            r[4].ud[0] = sx(w.nameTexture0);
            r[5].ud[0] = sx(call.sp() + 0xe0);
            r[6].ud[0] = sx(call.sp() + 0xf0);
            r[7] = r[18];
            if (call.callGuest(8, 0x22cf20, 0x239f90)) // DrawMenu2DSprite
                return;
        L239f90:
            r[2].ud[0] = 0xc0;
            word(call, call.sp() + 0x110) = r[2].uw[0];
            r[2].ud[0] = 0x178;
            word(call, call.sp() + 0x114) = r[2].uw[0];
            r[3].ud[0] = 0xae;
            word(call, call.sp() + 0x118) = r[3].uw[0];
            r[2].ud[0] = 0x20;
            word(call, call.sp() + 0x11c) = r[2].uw[0];
            r[2].ud[0] = 0x6e;
            word(call, call.sp() + 0x100) = r[2].uw[0];
            r[2].ud[0] = 0x24;
            word(call, call.sp() + 0x104) = r[2].uw[0];
            word(call, call.sp() + 0x108) = r[3].uw[0];
            r[2].ud[0] = 0x1f;
            word(call, call.sp() + 0x10c) = r[2].uw[0];
            r[4].ud[0] = sx(w.nameTexture0);
            r[5].ud[0] = sx(call.sp() + 0x100);
            r[6].ud[0] = sx(call.sp() + 0x110);
            r[7] = r[18];
            if (call.callGuest(8, 0x22cf20, 0x239fe4)) // DrawMenu2DSprite
                return;
        L239fe4:
            r[6] = r[19];
            r[1].ud[0] = 0x1db0000;
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.focus));
            r[2].ud[0] = sd(r[2].ud[0]) < 6 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[6].ud[0] = 0x80;
            }
            r[4].ud[0] = 0x3e;
            r[5].ud[0] = 0x36;
            r[7] = r[18];
            if (call.callGuest(8, 0x238a70, 0x23a014)) // DrawCharaNameUp
                return;
        L23a014:
            r[4].ud[0] = 0x42;
            r[5].ud[0] = 0x9e;
            r[6] = r[19];
            r[7] = r[18];
            if (call.callGuest(8, 0x2390a0, 0x23a02c)) // DrawNameTemplete
                return;
        L23a02c:
            r[1].ud[0] = 0x1db0000;
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.focus));
            r[2].ud[0] = 4;
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = 5;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    goto L23a274;
                }
                r[2].ud[0] = 1;
                if (r[16].ud[0] != r[2].ud[0])
                {
                    if (r[16].ud[0] != 0)
                    {
                        goto L23a0bc;
                    }
                    r[2].ud[0] = 0x290000;
                    r[2].ud[0] = 0x295ae0;
                    r[8].ud[0] = sx(call.sp() + 0x90);
                    lq(call.ram, r[2].uw[0], &r[7]);
                    f[6] = nameEnterDrawInit2(call.ram).scale;
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(nameEnterDrawInit2(call.ram).last));
                    sq(call.ram, r[8].uw[0], &r[7]);
                    word(call, r[8].uw[0] + 0x10) = f[6];
                    half(call, r[8].uw[0] + 0x14) = static_cast<uint16_t>(r[2].uw[0]);
                    r[1].ud[0] = 0x1db0000;
                    r[2].ud[0] = sx(world().nameSelect.cursor);
                    r[2].ud[0] = sx(r[2].uw[0] << 1);
                    r[2].ud[0] = sx(r[2].uw[0] + call.sp());
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x90)));
                    f[0] = r[2].uw[0];
                    f[20] = bozo::ps2f::fromInt(f[0]);
                }
                else
                {
                L23a0bc:
                    r[2].ud[0] = 0x290000;
                    r[2].ud[0] = 0x295b00;
                    r[8].ud[0] = sx(call.sp() + 0xb0);
                    lq(call.ram, r[2].uw[0], &r[7]);
                    f[6] = nameCursorXs(call.ram).cursorX89;
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(nameCursorXs(call.ram).cursorX10));
                    sq(call.ram, r[8].uw[0], &r[7]);
                    word(call, r[8].uw[0] + 0x10) = f[6];
                    half(call, r[8].uw[0] + 0x14) = static_cast<uint16_t>(r[2].uw[0]);
                    r[1].ud[0] = 0x1db0000;
                    r[2].ud[0] = sx(world().nameSelect.cursor);
                    r[2].ud[0] = sx(r[2].uw[0] << 1);
                    r[2].ud[0] = sx(r[2].uw[0] + call.sp());
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0xb0)));
                    f[0] = r[2].uw[0];
                    f[20] = bozo::ps2f::fromInt(f[0]);
                }
                r[1].ud[0] = 0x1db0000;
                r[6].ud[0] = sx(world().nameSelect.cursor);
                r[1].ud[0] = sd(r[6].ud[0]) < 6 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[2].ud[0] = 0x43240000;
                    f[21] = r[2].uw[0];
                    r[2].ud[0] = 5;
                    if (r[6].ud[0] != r[2].ud[0])
                        goto L23a274;
                    r[2].ud[0] = 0x40800000;
                    f[0] = r[2].uw[0];
                    f[21] = bozo::fadd(call.ctx, f[21], f[0]);
                    goto L23a274;
                }
                r[2].ud[0] = 0x433c0000;
                f[21] = r[2].uw[0];
            }
            else
            {
                r[1].ud[0] = 0x1db0000;
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.table));
                r[7].ud[0] = sx(r[2].uw[0] << 1);
                r[6].ud[0] = sx(call.gpRelative(-0x7600));
                r[6].ud[0] = sx(r[6].uw[0] + r[7].uw[0]);
                r[8].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[6].uw[0])));
                r[7].ud[0] = sx(r[2].uw[0] << 2);
                r[6].ud[0] = 0x290000;
                r[6].ud[0] = 0x2959b0;
                r[6].ud[0] = sx(r[6].uw[0] + r[7].uw[0]);
                r[9].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[6].uw[0])));
                r[6].ud[0] = 0x290000;
                r[6].ud[0] = 0x2959b2;
                r[6].ud[0] = sx(r[6].uw[0] + r[7].uw[0]);
                r[10].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[6].uw[0])));
                r[1].ud[0] = 0x1db0000;
                r[7].ud[0] = sx(world().nameSelect.cursor);
                bozo::div(call.ctx->hi, call.ctx->lo, r[7].uw[0], r[8].uw[0]);
                if (r[8].ud[0] == 0)
                {
                    call.ctx->pc = 0x23a1a0; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                }
                r[11].ud[0] = call.ctx->hi;
                r[6].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[9].uw[0], r[11].uw[0]);
                r[6].ud[0] = sx(r[6].uw[0] + 0x62);
                f[0] = r[6].uw[0];
                f[20] = bozo::ps2f::fromInt(f[0]);
                bozo::div(call.ctx->hi, call.ctx->lo, r[7].uw[0], r[8].uw[0]);
                if (r[8].ud[0] == 0)
                {
                    call.ctx->pc = 0x23a1c8; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                }
                r[6].ud[0] = call.ctx->lo;
                r[6].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[10].uw[0], r[6].uw[0]);
                r[6].ud[0] = sx(r[6].uw[0] + 0xee);
                f[0] = r[6].uw[0];
                f[21] = bozo::ps2f::fromInt(f[0]);
                r[1].ud[0] = sd(r[2].ud[0]) < 2 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[6].ud[0] = 0x41000000;
                    f[0] = r[6].uw[0];
                    f[20] = bozo::fsub(call.ctx, f[20], f[0]);
                    r[1].ud[0] = sd(r[11].ud[0]) < 5 ? 1 : 0;
                    if (r[1].ud[0] == 0)
                    {
                        r[6].ud[0] = 0x41a00000;
                        f[0] = r[6].uw[0];
                        f[20] = bozo::fadd(call.ctx, f[20], f[0]);
                    }
                    r[1].ud[0] = 0x1db0000;
                    r[7].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.row));
                    if (sd(r[7].ud[0]) > 0)
                    {
                        r[6].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[9].uw[0], r[8].uw[0]);
                        r[6].ud[0] = sx(r[6].uw[0] + 0x6e);
                        f[0] = r[6].uw[0];
                        f[20] = bozo::ps2f::fromInt(f[0]);
                        r[6].ud[0] = sx(r[7].uw[0] - 0x1);
                        r[6].ud[0] = bozo::mult(call.ctx->hi1, call.ctx->lo1, r[10].uw[0], r[6].uw[0]);
                        r[6].ud[0] = sx(r[6].uw[0] + 0xee);
                        f[0] = r[6].uw[0];
                        f[21] = bozo::ps2f::fromInt(f[0]);
                    }
                }
                r[6].ud[0] = 2;
                if (r[2].ud[0] == r[6].ud[0])
                {
                    r[2].ud[0] = 0x41600000;
                    f[0] = r[2].uw[0];
                    f[20] = bozo::fsub(call.ctx, f[20], f[0]);
                }
            }
        L23a274:
            r[1].ud[0] = sd(r[3].ud[0]) < 6 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[1].ud[0] = 0x1db0000;
                f[0] = world().nameSelect.x;
                f[12] = bozo::fsub(call.ctx, f[20], f[0]);
                if (call.callGuest(8, 0x1110b0, 0x23a294)) // fptosi
                    return;
            L23a294:
                r[4] = r[2];
                if (call.callGuest(8, 0x1001c8, 0x23a2a0)) // abs
                    return;
            L23a2a0:
                r[1].ud[0] = sd(r[2].ud[0]) < 324 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[1].ud[0] = 0x1db0000;
                    f[1] = world().nameSelect.x;
                    f[0] = bozo::fsub(call.ctx, f[20], f[1]);
                    r[2].ud[0] = 0x40800000;
                    f[2] = r[2].uw[0];
                    f[0] = bozo::fdiv(call.ctx, f[0], f[2]);
                    f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                    r[1].ud[0] = 0x1db0000;
                    world().nameSelect.x = f[0];
                    r[1].ud[0] = 0x1db0000;
                    f[1] = world().nameSelect.y;
                    f[0] = bozo::fsub(call.ctx, f[21], f[1]);
                    f[0] = bozo::fdiv(call.ctx, f[0], f[2]);
                    f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                    r[1].ud[0] = 0x1db0000;
                    world().nameSelect.y = f[0];
                    goto L23a300;
                }
                r[1].ud[0] = 0x1db0000;
                world().nameSelect.x = f[20];
            }
        L23a300:
            r[1].ud[0] = 0x1db0000;
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.state));
            r[2].ud[0] = 2;
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = 1;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    goto L23a328;
                L23a328:
                    r[1].ud[0] = 0x1db0000;
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.focus));
                    r[2].ud[0] = 4;
                    if (r[3].ud[0] == r[2].ud[0])
                    {
                        r[2].ud[0] = 0x436a0000;
                        f[1] = r[2].uw[0];
                        r[1].ud[0] = 0x1db0000;
                        f[0] = world().nameSelect.y;
                        {
                            const bool c = bozo::ps2f::le(f[1], f[0]);
                            call.leaveCondition(c);
                            if (!c)
                                goto L23a3ac;
                        }
                        r[2].ud[0] = 0x41800000;
                        f[0] = r[2].uw[0];
                        f[12] = bozo::fadd(call.ctx, f[0], f[20]);
                        if (call.callGuest(8, 0x1110b0, 0x23a374)) // fptosi
                            return;
                    L23a374:
                        r[16] = r[2];
                        r[2].ud[0] = 0x40c00000;
                        f[0] = r[2].uw[0];
                        f[12] = bozo::fsub(call.ctx, f[21], f[0]);
                        if (call.callGuest(8, 0x1110b0, 0x23a390)) // fptosi
                            return;
                    L23a390:
                        r[4] = r[16];
                        r[5] = r[2];
                        r[6].ud[0] = 0x1c;
                        r[7] = r[19];
                        r[8] = r[18];
                        if (call.callGuest(8, 0x238880, 0x23a3ac)) // DrawNameRegiWaku
                            return;
                    }
                L23a3ac:
                    r[1].ud[0] = 0x1db0000;
                    f[0] = world().nameSelect.blink;
                    f[1] = bozo::ps2f::fromInt(f[0]);
                    f[0] = gpWord(call, -0x7e3c);
                    f[12] = bozo::fmul(call.ctx, f[0], f[1]);
                    if (call.callGuest(8, 0x11d6b0, 0x23a3c8)) // cosf
                        return;
                L23a3c8:
                    r[2].ud[0] = 0x40a00000;
                    f[1] = r[2].uw[0];
                    f[1] = bozo::fmul(call.ctx, f[1], f[0]);
                    r[1].ud[0] = 0x1db0000;
                    f[0] = world().nameSelect.x;
                    f[20] = bozo::fadd(call.ctx, f[0], f[1]);
                    r[1].ud[0] = 0x1db0000;
                    f[0] = world().nameSelect.blink;
                    f[1] = bozo::ps2f::fromInt(f[0]);
                    f[0] = gpWord(call, -0x7e38);
                    f[12] = bozo::fmul(call.ctx, f[0], f[1]);
                    if (call.callGuest(8, 0x11d8a0, 0x23a400)) // sinf
                        return;
                L23a400:
                    r[2].ud[0] = 0x40400000;
                    f[1] = r[2].uw[0];
                    f[1] = bozo::fmul(call.ctx, f[1], f[0]);
                    r[1].ud[0] = 0x1db0000;
                    f[0] = world().nameSelect.y;
                    f[21] = bozo::fadd(call.ctx, f[0], f[1]);
                    r[1].ud[0] = 0x1db0000;
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.focus));
                    r[1].ud[0] = sd(r[2].ud[0]) < 8 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        r[2].ud[0] = 0x1c0;
                        word(call, call.sp() + 0xd0) = r[2].uw[0];
                        r[2].ud[0] = 0x128;
                        word(call, call.sp() + 0xd4) = r[2].uw[0];
                        r[2].ud[0] = 0x20;
                        word(call, call.sp() + 0xd8) = r[2].uw[0];
                        word(call, call.sp() + 0xdc) = r[2].uw[0];
                        r[2].ud[0] = 0x40000000;
                        f[0] = r[2].uw[0];
                        f[12] = bozo::fadd(call.ctx, f[0], f[20]);
                        if (call.callGuest(8, 0x1110b0, 0x23a464)) // fptosi
                            return;
                    L23a464:
                        word(call, call.sp() + 0x120) = r[2].uw[0];
                        r[2].ud[0] = 0x40000000;
                        f[0] = r[2].uw[0];
                        f[12] = bozo::fadd(call.ctx, f[0], f[21]);
                        if (call.callGuest(8, 0x1110b0, 0x23a480)) // fptosi
                            return;
                    L23a480:
                        word(call, call.sp() + 0x124) = r[2].uw[0];
                        r[2].ud[0] = 0x20;
                        word(call, call.sp() + 0x128) = r[2].uw[0];
                        word(call, call.sp() + 0x12c) = r[2].uw[0];
                        r[2].ud[0] = sx(r[18].uw[0] << 2);
                        r[2].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
                        r[2].ud[0] = sx(r[2].uw[0] << 4);
                        r[10].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 7));
                        r[4].ud[0] = sx(w.nameTexture0);
                        r[5].ud[0] = sx(call.sp() + 0x120);
                        r[6].ud[0] = sx(call.sp() + 0xd0);
                        r[7] = {};
                        r[8] = {};
                        r[9] = {};
                        if (call.callGuest(8, 0x22cf90, 0x23a4c0)) // DrawMenu2DSprite
                            return;
                    L23a4c0:
                        f[12] = f[20];
                        if (call.callGuest(8, 0x1110b0, 0x23a4cc)) // fptosi
                            return;
                    L23a4cc:
                        word(call, call.sp() + 0x130) = r[2].uw[0];
                        f[12] = f[21];
                        if (call.callGuest(8, 0x1110b0, 0x23a4dc)) // fptosi
                            return;
                    L23a4dc:
                        word(call, call.sp() + 0x134) = r[2].uw[0];
                        r[2].ud[0] = 0x20;
                        word(call, call.sp() + 0x138) = r[2].uw[0];
                        word(call, call.sp() + 0x13c) = r[2].uw[0];
                        r[7].ud[0] = r[19].ud[0] & 0xff;
                        r[8] = r[7];
                        r[9] = r[7];
                        r[4].ud[0] = sx(w.nameTexture0);
                        r[5].ud[0] = sx(call.sp() + 0x130);
                        r[6].ud[0] = sx(call.sp() + 0xd0);
                        r[10] = r[18];
                        if (call.callGuest(8, 0x22cf90, 0x23a510)) // DrawMenu2DSprite
                            return;
                    }
                }
            }
        L23a510:
            r[1].ud[0] = 0x1db0000;
            r[2].ud[0] = sx(world().nameSelect.blink);
            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
            r[1].ud[0] = 0x1db0000;
            world().nameSelect.blink = r[2].uw[0];
            r[1].ud[0] = 0x1db0000;
            r[2].ud[0] = sx(world().nameSelect.blink);
            r[1].ud[0] = 0x70000;
            r[1].ud[0] = r[1].ud[0] | 0xa121;
            r[1].ud[0] = sd(r[2].ud[0]) < sd(r[1].ud[0]) ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[1].ud[0] = 0x1db0000;
                world().nameSelect.blink = 0;
            }
            r[2].ud[0] = 0x1b6;
            r[1].ud[0] = 0x1da0000;
            commonMenuMes3(call.ram).x = r[2].uw[0];
            r[2].ud[0] = 0x58;
            r[1].ud[0] = 0x1da0000;
            commonMenuMes3(call.ram).y = r[2].uw[0];
            word(call, call.sp() + 0x150) = 0;
            r[2].ud[0] = 0x178;
            word(call, call.sp() + 0x154) = r[2].uw[0];
            r[2].ud[0] = 0xc0;
            word(call, call.sp() + 0x158) = r[2].uw[0];
            r[2].ud[0] = 0x61;
            word(call, call.sp() + 0x15c) = r[2].uw[0];
            r[2].ud[0] = 0x1a3;
            word(call, call.sp() + 0x140) = r[2].uw[0];
            r[2].ud[0] = 0x46;
            word(call, call.sp() + 0x144) = r[2].uw[0];
            r[2].ud[0] = 0xb8;
            word(call, call.sp() + 0x148) = r[2].uw[0];
            r[2].ud[0] = 0x51;
            word(call, call.sp() + 0x14c) = r[2].uw[0];
            r[4].ud[0] = sx(w.nameTexture0);
            r[5].ud[0] = sx(call.sp() + 0x140);
            r[6].ud[0] = sx(call.sp() + 0x150);
            r[7].ud[0] = 0x64;
            r[8] = r[7];
            r[9] = r[7];
            r[10] = r[18];
            if (call.callGuest(8, 0x22cf90, 0x23a5c0)) // DrawMenu2DSprite
                return;
        L23a5c0:
            r[1].ud[0] = 0x1db0000;
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.focus));
            r[2].ud[0] = sd(r[3].ud[0]) < 6 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[16].ud[0] = 0xae;
                r[17].ud[0] = 0xaa;
                r[4].ud[0] = 0x12c;
                r[2].ud[0] = 8;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    r[2].ud[0] = 7;
                    if (r[3].ud[0] != r[2].ud[0])
                    {
                        goto L23a620;
                    }
                    r[16].ud[0] = 0xd8;
                    r[17].ud[0] = 0xb8;
                    r[4].ud[0] = 0xda;
                }
                else
                {
                    r[16].ud[0] = 0xba;
                    r[17].ud[0] = 0xb8;
                    r[4].ud[0] = 0x116;
                }
            L23a620:
                word(call, call.sp() + 0x170) = 0;
                r[2].ud[0] = 0x178;
                word(call, call.sp() + 0x174) = r[2].uw[0];
                r[2].ud[0] = 0xc0;
                word(call, call.sp() + 0x178) = r[2].uw[0];
                r[2].ud[0] = 0x61;
                word(call, call.sp() + 0x17c) = r[2].uw[0];
                word(call, call.sp() + 0x160) = r[16].uw[0];
                word(call, call.sp() + 0x164) = r[17].uw[0];
                word(call, call.sp() + 0x168) = r[4].uw[0];
                r[2].ud[0] = 0x60;
                word(call, call.sp() + 0x16c) = r[2].uw[0];
                r[4].ud[0] = sx(w.nameTexture0);
                r[5].ud[0] = sx(call.sp() + 0x160);
                r[6].ud[0] = sx(call.sp() + 0x170);
                r[7].ud[0] = 0x64;
                r[8] = r[7];
                r[9] = r[7];
                r[10] = r[18];
                if (call.callGuest(8, 0x22cf90, 0x23a674)) // DrawMenu2DSprite
                    return;
            L23a674:
                r[2].ud[0] = sx(r[16].uw[0] + 0x10);
                r[1].ud[0] = 0x1da0000;
                commonMenuMes2(call.ram).x = r[2].uw[0];
                r[2].ud[0] = sx(r[17].uw[0] + 0xe);
                r[1].ud[0] = 0x1da0000;
                commonMenuMes2(call.ram).y = r[2].uw[0];
            }
            r[1].ud[0] = 0x1da0000;
            r[4].ud[0] = sx(commonMenuMes2(call.ram).fontTexture);
            if (call.callGuest(8, 0x22d0e0, 0x23a69c)) // MenuTextureReload
                return;
        L23a69c:
            r[1].ud[0] = 0x1da0000;
            commonMenuMes3(call.ram).alpha = r[18].uw[0];
            r[2].ud[0] = 0x1da0000;
            r[4].ud[0] = 0x1da3b10;
            if (call.callGuest(8, 0x14dd90, 0x23a6b4)) // ClsMes::Step
                return;
        L23a6b4:
            r[2].ud[0] = 0x1da0000;
            r[4].ud[0] = 0x1da3b10;
            if (call.callGuest(8, 0x153310, 0x23a6c4)) // ClsMes::DrawMesWin
                return;
        L23a6c4:
            r[1].ud[0] = 0x1db0000;
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.focus));
            r[2].ud[0] = 8;
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = 7;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    r[2].ud[0] = 6;
                    if (r[3].ud[0] != r[2].ud[0])
                    {
                        goto L23a720;
                    }
                }
            }
            r[1].ud[0] = 0x1da0000;
            commonMenuMes2(call.ram).alpha = r[18].uw[0];
            r[2].ud[0] = 0x1da0000;
            r[4].ud[0] = 0x1da2350;
            if (call.callGuest(8, 0x14dd90, 0x23a710)) // ClsMes::Step
                return;
        L23a710:
            r[2].ud[0] = 0x1da0000;
            r[4].ud[0] = 0x1da2350;
            if (call.callGuest(8, 0x153310, 0x23a720)) // ClsMes::DrawMesWin
                return;
        L23a720:
            r[4] = {};
            if (call.callGuest(8, 0x15bc10, 0x23a72c)) // setbilinear
                return;
        L23a72c:
            r[1].ud[0] = 0x1db0000;
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.state));
            r[2].ud[0] = 2;
            if (r[3].ud[0] == r[2].ud[0])
                goto L23a7b8;
            r[2].ud[0] = 3;
            if (r[3].ud[0] == r[2].ud[0])
                goto L23a7b0;
            r[2].ud[0] = 1;
            if (r[3].ud[0] != r[2].ud[0])
            {
            }
            else
            {
                r[4].ud[0] = 0x80;
                r[1].ud[0] = 0x1db0000;
                r[3].ud[0] = sx(world().nameSelect.frames);
                r[2].ud[0] = sx(r[3].uw[0] << 1);
                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 1);
                r[18].ud[0] = sx(r[4].uw[0] - r[2].uw[0]);
                if (sd(r[18].ud[0]) < 0)
                {
                    r[18] = {};
                }
                r[1].ud[0] = 0x1db0000;
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.chara));
                if (r[2].ud[0] != 0)
                {
                    r[4].ud[0] = 0x80;
                    r[5] = r[18];
                    if (call.callGuest(8, 0x22d2b0, 0x23a7a8)) // FrameImageDraw
                        return;
                L23a7a8:
                    goto L23a7e4;
                L23a7b0:
                    if (call.callGuest(8, 0x238630, 0x23a7b8)) // ExitNameEnterFunc
                        return;
                L23a7b8:
                    r[1].ud[0] = 0x1db0000;
                    r[3].ud[0] = sx(world().nameSelect.frames);
                    r[2].ud[0] = sx(r[3].uw[0] << 1);
                    r[18].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[1].ud[0] = sd(r[18].ud[0]) < 129 ? 1 : 0;
                    if (r[1].ud[0] == 0)
                    {
                        r[18].ud[0] = 0x80;
                    }
                    r[4] = r[18];
                    if (call.callGuest(8, 0x22d280, 0x23a7e4)) // AllFadeForMenu
                        return;
                }
            }
        L23a7e4:
            r[1].ud[0] = 0x1db0000;
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.state));
            if (r[2].ud[0] != 0)
            {
                r[1].ud[0] = 0x1db0000;
                r[2].ud[0] = sx(world().nameSelect.frames);
                r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                r[1].ud[0] = 0x1db0000;
                world().nameSelect.frames = r[2].uw[0];
            }
            r[4].ud[0] = 1;
            if (call.callGuest(8, 0x15bc10, 0x23a814)) // setbilinear
                return;
        }
    L23a814:
        f[21] = word(call, call.sp() + 0x4);
        f[20] = word(call, call.sp());
        call.close(0x190, saves);
    }
    DC_RESUMES(0x239ba0, 0x239bcc, 0x239be8, 0x239c00, 0x239c08, 0x239c20, 0x239c60, 0x239c7c, 0x239c98, 0x239cb0,
               0x239ccc, 0x239cec, 0x239d0c, 0x239d2c, 0x239d4c, 0x239d74, 0x239d90, 0x239da4, 0x239db8, 0x239e3c,
               0x239e64, 0x239eec, 0x239f1c, 0x239f3c, 0x239f90, 0x239fe4, 0x23a014, 0x23a02c, 0x23a294, 0x23a2a0,
               0x23a374, 0x23a390, 0x23a3ac, 0x23a3c8, 0x23a400, 0x23a464, 0x23a480, 0x23a4c0, 0x23a4cc, 0x23a4dc,
               0x23a510, 0x23a5c0, 0x23a674, 0x23a69c, 0x23a6b4, 0x23a6c4, 0x23a710, 0x23a720, 0x23a72c, 0x23a7a8,
               0x23a7b8, 0x23a7e4, 0x23a814);

    // int NameEnterKey(): the name entry's keys: the cursor, the letters, the table (nameEnterKana), done.
    DC_ROUTINE(0x23a840, "NameEnterKey__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x80}, {23, 0x70}, {22, 0x60}, {21, 0x50},
                                                                    {20, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x23a8e0: goto L23a8e0;
        case 0x23a8f0: goto L23a8f0;
        case 0x23a9b4: goto L23a9b4;
        case 0x23a9d0: goto L23a9d0;
        case 0x23aa28: goto L23aa28;
        case 0x23aa58: goto L23aa58;
        case 0x23aadc: goto L23aadc;
        case 0x23ab70: goto L23ab70;
        case 0x23ac28: goto L23ac28;
        case 0x23ace4: goto L23ace4;
        case 0x23adc4: goto L23adc4;
        case 0x23ae2c: goto L23ae2c;
        case 0x23ae70: goto L23ae70;
        case 0x23ae98: goto L23ae98;
        case 0x23aef8: goto L23aef8;
        case 0x23af20: goto L23af20;
        case 0x23af64: goto L23af64;
        case 0x23b07c: goto L23b07c;
        case 0x23b28c: goto L23b28c;
        case 0x23b3e0: goto L23b3e0;
        case 0x23b514: goto L23b514;
        case 0x23b53c: goto L23b53c;
        case 0x23b5f4: goto L23b5f4;
        case 0x23b628: goto L23b628;
        case 0x23b63c: goto L23b63c;
        case 0x23b65c: goto L23b65c;
        case 0x23b690: goto L23b690;
        case 0x23b6b0: goto L23b6b0;
        case 0x23bc8c: goto L23bc8c;
        case 0x23bf0c: goto L23bf0c;
        case 0x23bfe0: goto L23bfe0;
        case 0x23c024: goto L23c024;
        case 0x23c204: goto L23c204;
        case 0x23c214: goto L23c214;
        case 0x23c254: goto L23c254;
        case 0x23c290: goto L23c290;
        case 0x23c2c8: goto L23c2c8;
        case 0x23c2fc: goto L23c2fc;
        case 0x23c33c: goto L23c33c;
        case 0x23c388: goto L23c388;
        case 0x23c360: goto L23c360;
        case 0x23c3a8: goto L23c3a8;
        case 0x23c3b8: goto L23c3b8;
        case 0x23c4b8: goto L23c4b8;
        case 0x23c4e0: goto L23c4e0;
        case 0x23c5d0: goto L23c5d0;
        case 0x23c614: goto L23c614;
        case 0x23c69c: goto L23c69c;
        case 0x23c6bc: goto L23c6bc;
        case 0x23c704: goto L23c704;
        case 0x23c728: goto L23c728;
        case 0x23c734: goto L23c734;
        default: break;
        }
        call.open(0xc0, saves);
        r[1].ud[0] = 0x1db0000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.drawn));
        if (r[2].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[1].ud[0] = 0x1db0000;
            r[16].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.lang));
            r[1].ud[0] = 0x1db0000;
            r[17].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.chara));
            r[1].ud[0] = 0x1db0000;
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.state));
            r[2].ud[0] = 6;
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = 2;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    goto L23a930;
                }
                r[1].ud[0] = 0x1db0000;
                r[2].ud[0] = sx(world().nameSelect.frames);
                r[2].ud[0] = sd(r[2].ud[0]) < 84 ? 1 : 0;
                if (r[2].ud[0] == 0)
                {
                    r[2].ud[0] = 0x1cc0000;
                    r[4].ud[0] = 0x1cbc540;
                    if (call.callGuest(8, 0x12b8f0, 0x23a8e0)) // CGamePad::AutoRepeatOff
                        return;
                L23a8e0:
                    r[2].ud[0] = 0x1cc0000;
                    r[4].ud[0] = 0x1cbc540;
                    if (call.callGuest(8, 0x12b930, 0x23a8f0)) // CGamePad::MenuModeOff
                        return;
                L23a8f0:
                    r[2].ud[0] = 3;
                    r[1].ud[0] = 0x1db0000;
                    world().nameSelect.state = static_cast<uint16_t>(r[2].uw[0]);
                    r[2].ud[0] = 1;
                    goto L23c738;
                }
                r[2] = {};
                goto L23c738;
            }
            r[1].ud[0] = 0x1db0000;
            r[2].ud[0] = sx(world().nameSelect.frames);
            r[1].ud[0] = sd(r[2].ud[0]) < 9 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[1].ud[0] = 0x1db0000;
                world().nameSelect.state = static_cast<uint16_t>(0);
            }
        L23a930:
            r[1].ud[0] = 0x1db0000;
            r[23].ud[0] = sx(world().nameSelect.cursor);
            r[1].ud[0] = 0x1db0000;
            r[18].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.row));
            r[1].ud[0] = 0x1db0000;
            r[19].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.length));
            r[20].ud[0] = sx(0xffffffff);
            r[21] = r[20];
            r[1].ud[0] = 0x1db0000;
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.focus));
            r[2].ud[0] = 5;
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = 4;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    r[2].ud[0] = 8;
                    if (r[3].ud[0] != r[2].ud[0])
                    {
                        r[2].ud[0] = 7;
                        if (r[3].ud[0] != r[2].ud[0])
                        {
                            r[2].ud[0] = 6;
                            if (r[3].ud[0] != r[2].ud[0])
                            {
                                goto L23b5e0;
                            }
                            r[21].ud[0] = sx(r[17].uw[0] + 0x64);
                            r[2].ud[0] = 0x1cc0000;
                            r[4].ud[0] = 0x1cbc540;
                            r[5].ud[0] = 0x40;
                            if (call.callGuest(8, 0x12b870, 0x23a9b4)) // CGamePad::Down
                                return;
                        L23a9b4:
                            if (r[2].ud[0] == 0)
                            {
                                r[2].ud[0] = 0x1cc0000;
                                r[4].ud[0] = 0x1cbc540;
                                r[5].ud[0] = 0x20;
                                if (call.callGuest(8, 0x12b870, 0x23a9d0)) // CGamePad::Down
                                    return;
                            L23a9d0:
                                if (r[2].ud[0] == 0)
                                    goto L23b5e0;
                            }
                            r[2].ud[0] = 5;
                            r[1].ud[0] = 0x1db0000;
                            world().nameSelect.focus = static_cast<uint16_t>(r[2].uw[0]);
                            r[1].ud[0] = 0x1db0000;
                            world().nameSelect.state = static_cast<uint16_t>(0);
                            goto L23b5e0;
                        }
                    }
                    r[2].ud[0] = 7;
                    if (r[3].ud[0] == r[2].ud[0])
                    {
                        r[21].ud[0] = 0x5b;
                    }
                    r[2].ud[0] = 8;
                    if (r[3].ud[0] == r[2].ud[0])
                    {
                        r[21].ud[0] = 0x5f;
                    }
                    r[2].ud[0] = 0x1cc0000;
                    r[4].ud[0] = 0x1cbc540;
                    r[5].ud[0] = 0x40;
                    if (call.callGuest(8, 0x12b870, 0x23aa28)) // CGamePad::Down
                        return;
                L23aa28:
                    if (r[2].ud[0] != 0)
                    {
                        r[1].ud[0] = 0x1db0000;
                        world().nameSelect.state = static_cast<uint16_t>(0);
                        r[20].ud[0] = 0x32;
                        goto L23b5e0;
                    }
                    r[2].ud[0] = 0x1cc0000;
                    r[4].ud[0] = 0x1cbc540;
                    r[5].ud[0] = 0x20;
                    if (call.callGuest(8, 0x12b870, 0x23aa58)) // CGamePad::Down
                        return;
                L23aa58:
                    if (r[2].ud[0] == 0)
                        goto L23b5e0;
                    r[2].ud[0] = 4;
                    r[1].ud[0] = 0x1db0000;
                    world().nameSelect.focus = static_cast<uint16_t>(r[2].uw[0]);
                    r[1].ud[0] = 0x1db0000;
                    world().nameSelect.state = static_cast<uint16_t>(0);
                    goto L23b5e0;
                }
                r[1].ud[0] = 0x1db0000;
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.table));
                r[1].ud[0] = sd(r[2].ud[0]) < 2 ? 1 : 0;
                if (r[1].ud[0] == 0)
                {
                    r[1].ud[0] = 0x1db0000;
                    world().nameSelect.row = static_cast<uint16_t>(0);
                }
                r[1].ud[0] = 0x1db0000;
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.row));
                if (r[2].ud[0] != 0)
                {
                    goto L23adac;
                }
                r[1].ud[0] = 0x1db0000;
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.table));
                r[3].ud[0] = sx(r[2].uw[0] << 1);
                r[2].ud[0] = sx(call.gpRelative(-0x7600));
                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[22].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0])));
                r[2].ud[0] = 0x1cc0000;
                r[4].ud[0] = 0x1cbc540;
                r[5].ud[0] = 0x4000;
                if (call.callGuest(8, 0x12b870, 0x23aadc)) // CGamePad::Down
                    return;
            L23aadc:
                if (r[2].ud[0] != 0)
                {
                    r[4].ud[0] = 5;
                    r[1].ud[0] = 0x1db0000;
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.table));
                    r[2].ud[0] = 2;
                    if (r[3].ud[0] != r[2].ud[0])
                    {
                        r[2].ud[0] = 3;
                        if (r[3].ud[0] != r[2].ud[0])
                        {
                            goto L23ab18;
                        }
                        r[4].ud[0] = sx(r[4].uw[0] - 0x2);
                    }
                    r[4].ud[0] = sx(r[4].uw[0] - 0x1);
                L23ab18:
                    r[1].ud[0] = 0x1db0000;
                    r[2].ud[0] = sx(world().nameSelect.cursor);
                    bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[22].uw[0]);
                    if (r[22].ud[0] == 0)
                    {
                        call.ctx->pc = 0x23ab2c; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                    }
                    r[2].ud[0] = call.ctx->lo;
                    r[1].ud[0] = sd(r[2].ud[0]) < sd(r[4].ud[0]) ? 1 : 0;
                    if (r[1].ud[0] == 0)
                        goto L23aee4;
                    r[1].ud[0] = 0x1db0000;
                    r[2].ud[0] = sx(world().nameSelect.cursor);
                    r[2].ud[0] = sx(r[2].uw[0] + r[22].uw[0]);
                    r[1].ud[0] = 0x1db0000;
                    world().nameSelect.cursor = r[2].uw[0];
                }
                else
                {
                    r[2].ud[0] = 0x1cc0000;
                    r[4].ud[0] = 0x1cbc540;
                    r[5].ud[0] = 0x8000;
                    if (call.callGuest(8, 0x12b870, 0x23ab70)) // CGamePad::Down
                        return;
                L23ab70:
                    if (r[2].ud[0] != 0)
                    {
                        r[1].ud[0] = 0x1db0000;
                        r[3].ud[0] = sx(world().nameSelect.cursor);
                        bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[22].uw[0]);
                        if (r[22].ud[0] == 0)
                        {
                            call.ctx->pc = 0x23ab8c; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                        }
                        r[2].ud[0] = call.ctx->hi;
                        if (r[2].ud[0] != 0)
                        {
                            r[1].ud[0] = 0x1db0000;
                            r[2].ud[0] = sx(world().nameSelect.cursor);
                            r[2].ud[0] = sx(r[2].uw[0] - 0x1);
                            r[1].ud[0] = 0x1db0000;
                            world().nameSelect.cursor = r[2].uw[0];
                            goto L23aee4;
                        }
                        r[1].ud[0] = 0x1db0000;
                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.table));
                        r[1].ud[0] = sd(r[2].ud[0]) < 2 ? 1 : 0;
                        if (r[1].ud[0] == 0)
                        {
                            r[3].ud[0] = sx(r[22].uw[0] - 0x1);
                            r[1].ud[0] = 0x1db0000;
                            r[2].ud[0] = sx(world().nameSelect.cursor);
                            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                            r[1].ud[0] = 0x1db0000;
                            world().nameSelect.cursor = r[2].uw[0];
                            goto L23aee4;
                        }
                        bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[22].uw[0]);
                        if (r[22].ud[0] == 0)
                        {
                            call.ctx->pc = 0x23abf8; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                        }
                        r[2].ud[0] = call.ctx->lo;
                        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                        r[1].ud[0] = 0x1db0000;
                        world().nameSelect.row = static_cast<uint16_t>(r[2].uw[0]);
                        goto L23aee4;
                    }
                    r[2].ud[0] = 0x1cc0000;
                    r[4].ud[0] = 0x1cbc540;
                    r[5].ud[0] = 0x2000;
                    if (call.callGuest(8, 0x12b870, 0x23ac28)) // CGamePad::Down
                        return;
                L23ac28:
                    if (r[2].ud[0] != 0)
                    {
                        r[3].ud[0] = sx(r[22].uw[0] - 0x1);
                        r[1].ud[0] = 0x1db0000;
                        r[4].ud[0] = sx(world().nameSelect.cursor);
                        bozo::div(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[22].uw[0]);
                        if (r[22].ud[0] == 0)
                        {
                            call.ctx->pc = 0x23ac48; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                        }
                        r[2].ud[0] = call.ctx->hi;
                        if (r[3].ud[0] != r[2].ud[0])
                        {
                            r[1].ud[0] = 0x1db0000;
                            r[2].ud[0] = sx(world().nameSelect.cursor);
                            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                            r[1].ud[0] = 0x1db0000;
                            world().nameSelect.cursor = r[2].uw[0];
                            goto L23aee4;
                        }
                        r[1].ud[0] = 0x1db0000;
                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.table));
                        r[1].ud[0] = sd(r[2].ud[0]) < 2 ? 1 : 0;
                        if (r[1].ud[0] == 0)
                        {
                            r[1].ud[0] = 0x1db0000;
                            r[3].ud[0] = sx(world().nameSelect.cursor);
                            r[2].ud[0] = sx(r[22].uw[0] - 0x1);
                            r[2].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
                            r[1].ud[0] = 0x1db0000;
                            world().nameSelect.cursor = r[2].uw[0];
                            goto L23aee4;
                        }
                        bozo::div(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[22].uw[0]);
                        if (r[22].ud[0] == 0)
                        {
                            call.ctx->pc = 0x23acb4; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                        }
                        r[2].ud[0] = call.ctx->lo;
                        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                        r[1].ud[0] = 0x1db0000;
                        world().nameSelect.row = static_cast<uint16_t>(r[2].uw[0]);
                        goto L23aee4;
                    }
                    r[2].ud[0] = 0x1cc0000;
                    r[4].ud[0] = 0x1cbc540;
                    r[5].ud[0] = 0x1000;
                    if (call.callGuest(8, 0x12b870, 0x23ace4)) // CGamePad::Down
                        return;
                L23ace4:
                    if (r[2].ud[0] != 0)
                    {
                        r[1].ud[0] = 0x1db0000;
                        r[2].ud[0] = sx(world().nameSelect.cursor);
                        bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[22].uw[0]);
                        if (r[22].ud[0] == 0)
                        {
                            call.ctx->pc = 0x23ad00; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                        }
                        r[2].ud[0] = call.ctx->lo;
                        r[1].ud[0] = sd(r[0].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                        if (r[1].ud[0] != 0)
                        {
                            r[1].ud[0] = 0x1db0000;
                            r[2].ud[0] = sx(world().nameSelect.cursor);
                            r[2].ud[0] = sx(r[2].uw[0] - r[22].uw[0]);
                            r[1].ud[0] = 0x1db0000;
                            world().nameSelect.cursor = r[2].uw[0];
                            goto L23aee4;
                        }
                        if (sd(r[2].ud[0]) <= 0)
                        {
                            r[2].ud[0] = 5;
                            r[1].ud[0] = 0x1db0000;
                            world().nameSelect.focus = static_cast<uint16_t>(r[2].uw[0]);
                            r[1].ud[0] = 0x1db0000;
                            r[3].ud[0] = sx(world().nameSelect.cursor);
                            r[1].ud[0] = sd(r[3].ud[0]) < 4 ? 1 : 0;
                            if (r[1].ud[0] != 0)
                            {
                                r[2].ud[0] = sx(r[3].uw[0] + 0x6);
                                r[1].ud[0] = 0x1db0000;
                                world().nameSelect.cursor = r[2].uw[0];
                                goto L23aee4;
                            }
                            r[2].ud[0] = sd(r[3].ud[0]) < 4 ? 1 : 0;
                            if (r[2].ud[0] == 0)
                            {
                                r[1].ud[0] = sd(r[3].ud[0]) < 7 ? 1 : 0;
                                if (r[1].ud[0] != 0)
                                {
                                    r[2].ud[0] = 0xa;
                                    r[1].ud[0] = 0x1db0000;
                                    world().nameSelect.cursor = r[2].uw[0];
                                    goto L23aee4;
                                }
                            }
                            r[2].ud[0] = 5;
                            r[1].ud[0] = 0x1db0000;
                            world().nameSelect.cursor = r[2].uw[0];
                            goto L23aee4;
                        L23adac:
                            r[22].ud[0] = sx(0xffffffff);
                            r[2].ud[0] = 0x1cc0000;
                            r[4].ud[0] = 0x1cbc540;
                            r[5].ud[0] = 0x1000;
                            if (call.callGuest(8, 0x12b870, 0x23adc4)) // CGamePad::Down
                                return;
                        L23adc4:
                            if (r[2].ud[0] != 0)
                            {
                                r[1].ud[0] = 0x1db0000;
                                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.row));
                                r[2].ud[0] = 1;
                                if (r[3].ud[0] == r[2].ud[0])
                                {
                                    r[1].ud[0] = 0x1db0000;
                                    world().nameSelect.row = static_cast<uint16_t>(0);
                                    r[2].ud[0] = 5;
                                    r[1].ud[0] = 0x1db0000;
                                    world().nameSelect.focus = static_cast<uint16_t>(r[2].uw[0]);
                                    r[1].ud[0] = 0x1db0000;
                                    world().nameSelect.cursor = r[2].uw[0];
                                    goto L23aea4;
                                }
                                r[2].ud[0] = sx(r[3].uw[0] - 0x1);
                                r[1].ud[0] = 0x1db0000;
                                world().nameSelect.row = static_cast<uint16_t>(r[2].uw[0]);
                            }
                            else
                            {
                                r[2].ud[0] = 0x1cc0000;
                                r[4].ud[0] = 0x1cbc540;
                                r[5].ud[0] = 0x4000;
                                if (call.callGuest(8, 0x12b870, 0x23ae2c)) // CGamePad::Down
                                    return;
                            L23ae2c:
                                if (r[2].ud[0] != 0)
                                {
                                    r[1].ud[0] = 0x1db0000;
                                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.row));
                                    r[1].ud[0] = sd(r[2].ud[0]) < 6 ? 1 : 0;
                                    if (r[1].ud[0] == 0)
                                        goto L23aea4;
                                    r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                                    r[1].ud[0] = 0x1db0000;
                                    world().nameSelect.row = static_cast<uint16_t>(r[2].uw[0]);
                                    goto L23aea4;
                                }
                                r[2].ud[0] = 0x1cc0000;
                                r[4].ud[0] = 0x1cbc540;
                                r[5].ud[0] = 0x8000;
                                if (call.callGuest(8, 0x12b870, 0x23ae70)) // CGamePad::Down
                                    return;
                            L23ae70:
                                if (r[2].ud[0] != 0)
                                {
                                    r[22].ud[0] = 1;
                                    goto L23aea4;
                                }
                                r[2].ud[0] = 0x1cc0000;
                                r[4].ud[0] = 0x1cbc540;
                                r[5].ud[0] = 0x2000;
                                if (call.callGuest(8, 0x12b870, 0x23ae98)) // CGamePad::Down
                                    return;
                            L23ae98:
                                if (r[2].ud[0] != 0)
                                {
                                    r[22] = {};
                                }
                            }
                        L23aea4:
                            r[2].ud[0] = sx(0xffffffff);
                            if (r[22].ud[0] != r[2].ud[0])
                            {
                                r[1].ud[0] = 0x1db0000;
                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.row));
                                r[3].ud[0] = sx(r[2].uw[0] - 0x1);
                                r[2].ud[0] = sx(r[3].uw[0] << 2);
                                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                r[3].ud[0] = sx(r[2].uw[0] << 1);
                                r[2].ud[0] = sx(r[22].uw[0] << 3);
                                r[2].ud[0] = sx(r[2].uw[0] + r[22].uw[0]);
                                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                                r[1].ud[0] = 0x1db0000;
                                world().nameSelect.cursor = r[2].uw[0];
                                r[1].ud[0] = 0x1db0000;
                                world().nameSelect.row = static_cast<uint16_t>(0);
                            }
                        }
                    }
                }
            L23aee4:
                r[2].ud[0] = 0x1cc0000;
                r[4].ud[0] = 0x1cbc540;
                r[5].ud[0] = 0x40;
                if (call.callGuest(8, 0x12b870, 0x23aef8)) // CGamePad::Down
                    return;
            L23aef8:
                if (r[2].ud[0] != 0)
                {
                    r[20].ud[0] = 0x64;
                    goto L23b5e0;
                }
                r[2].ud[0] = 0x1cc0000;
                r[4].ud[0] = 0x1cbc540;
                r[5].ud[0] = 0x20;
                if (call.callGuest(8, 0x12b870, 0x23af20)) // CGamePad::Down
                    return;
            L23af20:
                if (r[2].ud[0] == 0)
                    goto L23b5e0;
                r[20].ud[0] = 0xfa;
            }
            else
            {
                r[2].ud[0] = 0x290000;
                r[4].ud[0] = 0x295b18;
                r[3].ud[0] = sx(call.sp() + 0xb0);
                r[2].ud[0] = dword(call, r[4].uw[0]);
                f[0] = nameEnterKeyInit(call.ram).word08;
                dword(call, r[3].uw[0]) = r[2].ud[0];
                word(call, r[3].uw[0] + 0x8) = f[0];
                r[2].ud[0] = 0x1cc0000;
                r[4].ud[0] = 0x1cbc540;
                r[5].ud[0] = 0x1000;
                if (call.callGuest(8, 0x12b870, 0x23af64)) // CGamePad::Down
                    return;
            L23af64:
                if (r[2].ud[0] != 0)
                {
                    r[3].ud[0] = 1;
                    if (r[16].ud[0] != r[3].ud[0])
                    {
                        if (r[16].ud[0] != 0)
                        {
                            goto L23aff4;
                        }
                        r[1].ud[0] = 0x1db0000;
                        r[4].ud[0] = sx(world().nameSelect.cursor);
                        r[2].ud[0] = sd(r[4].ud[0]) < 6 ? 1 : 0;
                        if (r[2].ud[0] != 0)
                            goto L23b260;
                        r[1].ud[0] = sd(r[4].ud[0]) < 8 ? 1 : 0;
                        if (r[1].ud[0] != 0)
                        {
                            r[1].ud[0] = 0x1db0000;
                            world().nameSelect.cursor = 0;
                            goto L23b260;
                        }
                        r[1].ud[0] = sd(r[4].ud[0]) < 10 ? 1 : 0;
                        if (r[1].ud[0] != 0)
                        {
                            r[1].ud[0] = 0x1db0000;
                            world().nameSelect.cursor = r[3].uw[0];
                            goto L23b260;
                        }
                        r[2].ud[0] = 0xa;
                        if (r[4].ud[0] != r[2].ud[0])
                            goto L23b260;
                        r[2].ud[0] = 2;
                        r[1].ud[0] = 0x1db0000;
                        world().nameSelect.cursor = r[2].uw[0];
                        goto L23b260;
                    }
                L23aff4:
                    r[1].ud[0] = 0x1db0000;
                    r[3].ud[0] = sx(world().nameSelect.cursor);
                    r[2].ud[0] = sd(r[3].ud[0]) < 6 ? 1 : 0;
                    if (r[2].ud[0] != 0)
                        goto L23b260;
                    r[1].ud[0] = sd(r[3].ud[0]) < 10 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        r[2].ud[0] = 2;
                        r[1].ud[0] = 0x1db0000;
                        world().nameSelect.cursor = r[2].uw[0];
                        goto L23b260;
                    }
                    r[1].ud[0] = sd(r[3].ud[0]) < 11 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        r[2].ud[0] = 3;
                        r[1].ud[0] = 0x1db0000;
                        world().nameSelect.cursor = r[2].uw[0];
                        goto L23b260;
                    }
                    r[2].ud[0] = 0xa;
                    if (r[3].ud[0] != r[2].ud[0])
                        goto L23b260;
                    r[2].ud[0] = 4;
                    r[1].ud[0] = 0x1db0000;
                    world().nameSelect.cursor = r[2].uw[0];
                }
                else
                {
                    r[2].ud[0] = 0x1cc0000;
                    r[4].ud[0] = 0x1cbc540;
                    r[5].ud[0] = 0x4000;
                    if (call.callGuest(8, 0x12b870, 0x23b07c)) // CGamePad::Down
                        return;
                L23b07c:
                    if (r[2].ud[0] != 0)
                    {
                        r[1].ud[0] = 0x1db0000;
                        r[4].ud[0] = sx(world().nameSelect.cursor);
                        r[2].ud[0] = sd(r[4].ud[0]) < 6 ? 1 : 0;
                        if (r[2].ud[0] == 0)
                        {
                            r[4].ud[0] = 4;
                            r[1].ud[0] = 0x1db0000;
                            world().nameSelect.focus = static_cast<uint16_t>(r[4].uw[0]);
                            r[1].ud[0] = 0x1db0000;
                            r[3].ud[0] = sx(world().nameSelect.cursor);
                            r[2].ud[0] = 0xa;
                            if (r[3].ud[0] != r[2].ud[0])
                            {
                                r[2].ud[0] = 9;
                                if (r[3].ud[0] != r[2].ud[0])
                                {
                                    r[2].ud[0] = 8;
                                    if (r[3].ud[0] != r[2].ud[0])
                                    {
                                        r[2].ud[0] = 7;
                                        if (r[3].ud[0] != r[2].ud[0])
                                        {
                                            r[2].ud[0] = 6;
                                            if (r[3].ud[0] != r[2].ud[0])
                                            {
                                                goto L23b260;
                                            }
                                        }
                                        r[1].ud[0] = 0x1db0000;
                                        world().nameSelect.cursor = 0;
                                        goto L23b260;
                                    }
                                    r[2].ud[0] = 1;
                                    r[1].ud[0] = 0x1db0000;
                                    world().nameSelect.cursor = r[2].uw[0];
                                    goto L23b260;
                                }
                                r[2].ud[0] = 3;
                                r[1].ud[0] = 0x1db0000;
                                world().nameSelect.cursor = r[2].uw[0];
                                goto L23b260;
                            }
                            r[1].ud[0] = 0x1db0000;
                            world().nameSelect.cursor = r[4].uw[0];
                            goto L23b260;
                        }
                        r[1].ud[0] = sd(r[4].ud[0]) < 6 ? 1 : 0;
                        if (r[1].ud[0] != 0)
                        {
                            r[3].ud[0] = 1;
                            if (r[16].ud[0] != r[3].ud[0])
                            {
                                if (r[16].ud[0] != 0)
                                {
                                    goto L23b1e0;
                                }
                                r[2].ud[0] = 5;
                                if (r[4].ud[0] != r[2].ud[0])
                                {
                                    if (r[4].ud[0] != r[3].ud[0])
                                    {
                                        if (r[4].ud[0] != 0)
                                        {
                                            goto L23b1cc;
                                        }
                                        r[2].ud[0] = 6;
                                        r[1].ud[0] = 0x1db0000;
                                        world().nameSelect.cursor = r[2].uw[0];
                                        goto L23b260;
                                    }
                                    r[2].ud[0] = 8;
                                    r[1].ud[0] = 0x1db0000;
                                    world().nameSelect.cursor = r[2].uw[0];
                                    goto L23b260;
                                }
                                r[2].ud[0] = 8;
                                r[1].ud[0] = 0x1db0000;
                                world().nameSelect.cursor = r[2].uw[0];
                                r[2].ud[0] = 4;
                                r[1].ud[0] = 0x1db0000;
                                world().nameSelect.focus = static_cast<uint16_t>(r[2].uw[0]);
                                goto L23b260;
                            L23b1cc:
                                r[2].ud[0] = 0xa;
                                r[1].ud[0] = 0x1db0000;
                                world().nameSelect.cursor = r[2].uw[0];
                                goto L23b260;
                            }
                        L23b1e0:
                            r[2].ud[0] = 5;
                            if (r[4].ud[0] != r[2].ud[0])
                            {
                                r[2].ud[0] = 3;
                                if (r[4].ud[0] != r[2].ud[0])
                                {
                                    r[2].ud[0] = 2;
                                    if (r[4].ud[0] != r[2].ud[0])
                                    {
                                        goto L23b254;
                                    }
                                    r[2].ud[0] = 6;
                                    r[1].ud[0] = 0x1db0000;
                                    world().nameSelect.cursor = r[2].uw[0];
                                    goto L23b260;
                                }
                                r[2].ud[0] = 0xa;
                                r[1].ud[0] = 0x1db0000;
                                world().nameSelect.cursor = r[2].uw[0];
                                goto L23b260;
                            }
                            r[2].ud[0] = 8;
                            r[1].ud[0] = 0x1db0000;
                            world().nameSelect.cursor = r[2].uw[0];
                            r[2].ud[0] = 4;
                            r[1].ud[0] = 0x1db0000;
                            world().nameSelect.focus = static_cast<uint16_t>(r[2].uw[0]);
                            goto L23b260;
                        L23b254:
                            r[2].ud[0] = 0xa;
                            r[1].ud[0] = 0x1db0000;
                            world().nameSelect.cursor = r[2].uw[0];
                        }
                    }
                }
            L23b260:
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(w.nameEnterCursorSet));
                if (r[2].ud[0] == 0)
                {
                    w.nameEnterKana = static_cast<uint8_t>(0);
                    r[2].ud[0] = 1;
                    w.nameEnterCursorSet = static_cast<uint8_t>(r[2].uw[0]);
                }
                r[2].ud[0] = 0x1cc0000;
                r[4].ud[0] = 0x1cbc540;
                r[5].ud[0] = 0x8000;
                if (call.callGuest(8, 0x12b870, 0x23b28c)) // CGamePad::Down
                    return;
            L23b28c:
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = 1;
                    if (r[16].ud[0] != r[2].ud[0])
                    {
                        if (r[16].ud[0] != 0)
                        {
                            goto L23b33c;
                        }
                        r[1].ud[0] = 0x1db0000;
                        r[3].ud[0] = sx(world().nameSelect.cursor);
                        r[2].ud[0] = 5;
                        if (r[3].ud[0] != r[2].ud[0])
                        {
                            r[2].ud[0] = 6;
                            if (r[3].ud[0] != r[2].ud[0])
                            {
                                if (r[3].ud[0] != 0)
                                {
                                    goto L23b328;
                                }
                            }
                            r[2].ud[0] = 5;
                            r[1].ud[0] = 0x1db0000;
                            world().nameSelect.cursor = r[2].uw[0];
                            goto L23b500;
                        }
                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(w.nameEnterKana));
                        if (r[2].ud[0] != 0)
                        {
                            r[2].ud[0] = 4;
                            r[1].ud[0] = 0x1db0000;
                            world().nameSelect.cursor = r[2].uw[0];
                            goto L23b500;
                        }
                        r[2].ud[0] = 0xa;
                        r[1].ud[0] = 0x1db0000;
                        world().nameSelect.cursor = r[2].uw[0];
                        goto L23b500;
                    L23b328:
                        r[2].ud[0] = sx(r[3].uw[0] - 0x1);
                        r[1].ud[0] = 0x1db0000;
                        world().nameSelect.cursor = r[2].uw[0];
                        goto L23b500;
                    }
                L23b33c:
                    r[1].ud[0] = 0x1db0000;
                    r[3].ud[0] = sx(world().nameSelect.cursor);
                    r[2].ud[0] = 5;
                    if (r[3].ud[0] != r[2].ud[0])
                    {
                        r[2].ud[0] = 6;
                        if (r[3].ud[0] != r[2].ud[0])
                        {
                            r[2].ud[0] = 2;
                            if (r[3].ud[0] != r[2].ud[0])
                            {
                                goto L23b3b8;
                            }
                        }
                        r[2].ud[0] = 5;
                        r[1].ud[0] = 0x1db0000;
                        world().nameSelect.cursor = r[2].uw[0];
                        goto L23b500;
                    }
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(w.nameEnterKana));
                    if (r[2].ud[0] != 0)
                    {
                        r[2].ud[0] = 4;
                        r[1].ud[0] = 0x1db0000;
                        world().nameSelect.cursor = r[2].uw[0];
                        goto L23b500;
                    }
                    r[2].ud[0] = 0xa;
                    r[1].ud[0] = 0x1db0000;
                    world().nameSelect.cursor = r[2].uw[0];
                    goto L23b500;
                L23b3b8:
                    r[2].ud[0] = sx(r[3].uw[0] - 0x1);
                    r[1].ud[0] = 0x1db0000;
                    world().nameSelect.cursor = r[2].uw[0];
                }
                else
                {
                    r[2].ud[0] = 0x1cc0000;
                    r[4].ud[0] = 0x1cbc540;
                    r[5].ud[0] = 0x2000;
                    if (call.callGuest(8, 0x12b870, 0x23b3e0)) // CGamePad::Down
                        return;
                L23b3e0:
                    if (r[2].ud[0] != 0)
                    {
                        r[2].ud[0] = 1;
                        if (r[16].ud[0] != r[2].ud[0])
                        {
                            if (r[16].ud[0] != 0)
                            {
                                goto L23b484;
                            }
                            r[1].ud[0] = 0x1db0000;
                            r[3].ud[0] = sx(world().nameSelect.cursor);
                            r[2].ud[0] = 0xa;
                            if (r[3].ud[0] != r[2].ud[0])
                            {
                                r[2].ud[0] = 5;
                                if (r[3].ud[0] != r[2].ud[0])
                                {
                                    goto L23b470;
                                }
                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(w.nameEnterKana));
                                if (r[2].ud[0] == 0)
                                {
                                    r[1].ud[0] = 0x1db0000;
                                    world().nameSelect.cursor = 0;
                                    goto L23b500;
                                }
                                r[2].ud[0] = 6;
                                r[1].ud[0] = 0x1db0000;
                                world().nameSelect.cursor = r[2].uw[0];
                                goto L23b500;
                            }
                            r[2].ud[0] = 5;
                            r[1].ud[0] = 0x1db0000;
                            world().nameSelect.cursor = r[2].uw[0];
                            goto L23b500;
                        L23b470:
                            r[2].ud[0] = sx(r[3].uw[0] + 0x1);
                            r[1].ud[0] = 0x1db0000;
                            world().nameSelect.cursor = r[2].uw[0];
                            goto L23b500;
                        }
                    L23b484:
                        r[1].ud[0] = 0x1db0000;
                        r[3].ud[0] = sx(world().nameSelect.cursor);
                        r[2].ud[0] = 0xa;
                        if (r[3].ud[0] != r[2].ud[0])
                        {
                            r[2].ud[0] = 5;
                            if (r[3].ud[0] != r[2].ud[0])
                            {
                                goto L23b4f4;
                            }
                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(w.nameEnterKana));
                            if (r[2].ud[0] == 0)
                            {
                                r[2].ud[0] = 2;
                                r[1].ud[0] = 0x1db0000;
                                world().nameSelect.cursor = r[2].uw[0];
                                goto L23b500;
                            }
                            r[2].ud[0] = 6;
                            r[1].ud[0] = 0x1db0000;
                            world().nameSelect.cursor = r[2].uw[0];
                            goto L23b500;
                        }
                        r[2].ud[0] = 5;
                        r[1].ud[0] = 0x1db0000;
                        world().nameSelect.cursor = r[2].uw[0];
                        goto L23b500;
                    L23b4f4:
                        r[2].ud[0] = sx(r[3].uw[0] + 0x1);
                        r[1].ud[0] = 0x1db0000;
                        world().nameSelect.cursor = r[2].uw[0];
                    }
                }
            L23b500:
                r[2].ud[0] = 0x1cc0000;
                r[4].ud[0] = 0x1cbc540;
                r[5].ud[0] = 0x20;
                if (call.callGuest(8, 0x12b870, 0x23b514)) // CGamePad::Down
                    return;
            L23b514:
                if (r[2].ud[0] != 0)
                {
                    r[20].ud[0] = 0xfa;
                    goto L23b5e0;
                }
                r[2].ud[0] = 0x1cc0000;
                r[4].ud[0] = 0x1cbc540;
                r[5].ud[0] = 0x40;
                if (call.callGuest(8, 0x12b870, 0x23b53c)) // CGamePad::Down
                    return;
            L23b53c:
                if (r[2].ud[0] != 0)
                {
                    r[1].ud[0] = 0x1db0000;
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(static_cast<uint16_t>(world().nameSelect.cursor)));
                    r[1].ud[0] = 0x1db0000;
                    world().nameSelect.lastCursor = static_cast<uint16_t>(r[2].uw[0]);
                    r[1].ud[0] = 0x1db0000;
                    r[3].ud[0] = sx(world().nameSelect.cursor);
                    r[1].ud[0] = sd(r[3].ud[0]) < 4 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        r[1].ud[0] = 0x1db0000;
                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.table));
                        if (r[2].ud[0] == r[3].ud[0])
                            goto L23b5e0;
                        r[1].ud[0] = 0x1db0000;
                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(static_cast<uint16_t>(world().nameSelect.cursor)));
                        r[1].ud[0] = 0x1db0000;
                        world().nameSelect.table = static_cast<uint16_t>(r[2].uw[0]);
                        goto L23b5e0;
                    }
                    r[2].ud[0] = 6;
                    r[1].ud[0] = 0x1db0000;
                    world().nameSelect.state = static_cast<uint16_t>(r[2].uw[0]);
                    r[1].ud[0] = 0x1db0000;
                    world().nameSelect.frames = 0;
                    r[2].ud[0] = 0x290000;
                    r[2].ud[0] = 0x295b30;
                    r[5].ud[0] = sx(call.sp() + 0x90);
                    lq(call.ram, r[2].uw[0], &r[4]);
                    r[3].ud[0] = nameEnterSelInit(call.ram).pair;
                    f[2] = nameEnterSelInit(call.ram).scale;
                    sq(call.ram, r[5].uw[0], &r[4]);
                    dword(call, r[5].uw[0] + 0x10) = r[3].ud[0];
                    word(call, r[5].uw[0] + 0x18) = f[2];
                    r[1].ud[0] = 0x1db0000;
                    r[2].ud[0] = sx(world().nameSelect.cursor);
                    r[2].ud[0] = sx(r[2].uw[0] << 2);
                    r[2].ud[0] = sx(r[2].uw[0] + call.sp());
                    r[20].ud[0] = sx(word(call, r[2].uw[0] + 0x80));
                }
            }
        L23b5e0:
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = 0x800;
            if (call.callGuest(8, 0x12b870, 0x23b5f4)) // CGamePad::Down
                return;
        L23b5f4:
            if (r[2].ud[0] != 0)
            {
                r[1].ud[0] = 0x1db0000;
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.focus));
                r[1].ud[0] = sd(r[2].ud[0]) < 6 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[20].ud[0] = 0x31;
                }
            }
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = 0x10;
            if (call.callGuest(8, 0x12b870, 0x23b628)) // CGamePad::Down
                return;
        L23b628:
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = 4;
            if (call.callGuest(8, 0x12b870, 0x23b63c)) // CGamePad::Down
                return;
        L23b63c:
            if (r[2].ud[0] != 0)
            {
                r[20].ud[0] = 0x1f4;
            }
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = 8;
            if (call.callGuest(8, 0x12b870, 0x23b65c)) // CGamePad::Down
                return;
        L23b65c:
            if (r[2].ud[0] != 0)
            {
                r[20].ud[0] = 0x258;
            }
            r[1].ud[0] = 0x1db0000;
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.focus));
            r[1].ud[0] = sd(r[2].ud[0]) < 6 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = 0x1cc0000;
                r[4].ud[0] = 0x1cbc540;
                r[5].ud[0] = 2;
                if (call.callGuest(8, 0x12b870, 0x23b690)) // CGamePad::Down
                    return;
            L23b690:
                if (r[2].ud[0] != 0)
                {
                    r[20].ud[0] = 0x190;
                }
                r[2].ud[0] = 0x1cc0000;
                r[4].ud[0] = 0x1cbc540;
                r[5].ud[0] = 1;
                if (call.callGuest(8, 0x12b870, 0x23b6b0)) // CGamePad::Down
                    return;
            L23b6b0:
                if (r[2].ud[0] != 0)
                {
                    r[20].ud[0] = 0x1c2;
                }
            }
            r[1].ud[0] = 0x1db0000;
            r[22].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.table));
            r[2].ud[0] = 0x32;
            if (r[20].ud[0] == r[2].ud[0])
                goto L23c354;
            r[2].ud[0] = 0x31;
            if (r[20].ud[0] == r[2].ud[0])
                goto L23c20c;
            r[2].ud[0] = 0x2bc;
            if (r[20].ud[0] == r[2].ud[0])
                goto L23c1f4;
            r[2].ud[0] = 0x320;
            if (r[20].ud[0] == r[2].ud[0])
                goto L23c1d4;
            r[2].ud[0] = 0x258;
            if (r[20].ud[0] == r[2].ud[0])
                goto L23c1ac;
            r[2].ud[0] = 0x1f4;
            if (r[20].ud[0] == r[2].ud[0])
                goto L23c164;
            r[2].ud[0] = 0x1c2;
            if (r[20].ud[0] == r[2].ud[0])
                goto L23c0d8;
            r[2].ud[0] = 0x190;
            if (r[20].ud[0] == r[2].ud[0])
                goto L23c050;
            r[2].ud[0] = 0x12c;
            if (r[20].ud[0] == r[2].ud[0])
                goto L23bfcc;
            r[2].ud[0] = 0xfa;
            if (r[20].ud[0] == r[2].ud[0])
                goto L23bf38;
            r[2].ud[0] = 0xc8;
            if (r[20].ud[0] == r[2].ud[0])
                goto L23bef8;
            r[2].ud[0] = 0x384;
            if (r[20].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = 0x64;
                if (r[20].ud[0] != r[2].ud[0])
                {
                    r[2].ud[0] = sx(0xffffffff);
                    if (r[20].ud[0] == r[2].ud[0])
                        goto L23c3d8;
                    goto L23c3d8;
                }
                r[1].ud[0] = 0x1db0000;
                r[4].ud[0] = sx(world().nameSelect.cursor);
                r[1].ud[0] = 0x1db0000;
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.length));
                r[3].ud[0] = 3;
                if (r[22].ud[0] != r[3].ud[0])
                {
                    r[3].ud[0] = 2;
                    if (r[22].ud[0] != r[3].ud[0])
                    {
                        if (r[22].ud[0] != 0)
                        {
                            r[3].ud[0] = 1;
                            if (r[22].ud[0] != r[3].ud[0])
                            {
                                goto L23c3d8;
                            }
                        }
                        r[3].ud[0] = 1;
                        if (r[22].ud[0] == r[3].ud[0])
                        {
                            r[3].ud[0] = 0x52;
                            goto L23b7d0;
                        }
                    L23b7d0:
                        r[1].ud[0] = 0x1db0000;
                        r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.row));
                        if (r[5].ud[0] == 0)
                        {
                            r[5].ud[0] = 0xa;
                            bozo::div(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[5].uw[0]);
                            r[6].ud[0] = call.ctx->hi;
                            r[1].ud[0] = sd(r[6].ud[0]) < 5 ? 1 : 0;
                            if (r[1].ud[0] != 0)
                            {
                                bozo::div(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[5].uw[0]);
                                if (r[5].ud[0] == 0)
                                {
                                    call.ctx->pc = 0x23b80c; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                                }
                                r[5].ud[0] = call.ctx->lo;
                                r[4].ud[0] = sx(r[5].uw[0] << 2);
                                r[4].ud[0] = sx(r[4].uw[0] + r[5].uw[0]);
                                r[4].ud[0] = sx(r[6].uw[0] + r[4].uw[0]);
                            }
                            else
                            {
                                bozo::div(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[5].uw[0]);
                                if (r[5].ud[0] == 0)
                                {
                                    call.ctx->pc = 0x23b834; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                                }
                                r[5].ud[0] = call.ctx->lo;
                                r[4].ud[0] = sx(r[5].uw[0] << 2);
                                r[5].ud[0] = sx(r[4].uw[0] + r[5].uw[0]);
                                r[4].ud[0] = sx(r[6].uw[0] + 0x19);
                                r[4].ud[0] = sx(r[4].uw[0] + r[5].uw[0]);
                            }
                            r[1].ud[0] = sd(r[4].ud[0]) < 36 ? 1 : 0;
                            if (r[1].ud[0] != 0)
                            {
                            }
                            else
                            {
                                r[5].ud[0] = sd(r[4].ud[0]) < 40 ? 1 : 0;
                                if (r[5].ud[0] == 0)
                                {
                                    r[1].ud[0] = sd(r[4].ud[0]) < 46 ? 1 : 0;
                                    if (r[1].ud[0] != 0)
                                    {
                                        r[4].ud[0] = sx(r[4].uw[0] - 0x2);
                                        goto L23b930;
                                    }
                                }
                                r[5].ud[0] = sd(r[4].ud[0]) < 50 ? 1 : 0;
                                if (r[5].ud[0] == 0)
                                {
                                    r[1].ud[0] = sd(r[4].ud[0]) < 54 ? 1 : 0;
                                    if (r[1].ud[0] != 0)
                                    {
                                        r[4].ud[0] = sx(r[4].uw[0] - 0x4);
                                        goto L23b930;
                                    }
                                }
                                r[5].ud[0] = sd(r[4].ud[0]) < 55 ? 1 : 0;
                                if (r[5].ud[0] == 0)
                                {
                                    r[1].ud[0] = sd(r[4].ud[0]) < 60 ? 1 : 0;
                                    if (r[1].ud[0] != 0)
                                    {
                                        r[4].ud[0] = sx(r[4].uw[0] - 0x5);
                                        goto L23b930;
                                    }
                                }
                                r[5].ud[0] = 0x25;
                                if (r[4].ud[0] != r[5].ud[0])
                                {
                                    r[5].ud[0] = 0x27;
                                    if (r[4].ud[0] != r[5].ud[0])
                                    {
                                        r[5].ud[0] = 0x2d;
                                        if (r[4].ud[0] != r[5].ud[0])
                                        {
                                            r[5].ud[0] = 0x2f;
                                            if (r[4].ud[0] != r[5].ud[0])
                                            {
                                                r[5].ud[0] = 0x31;
                                                if (r[4].ud[0] != r[5].ud[0])
                                                {
                                                    goto L23b928;
                                                }
                                                r[4].ud[0] = sx(r[4].uw[0] - 0x1);
                                            }
                                            r[4].ud[0] = sx(r[4].uw[0] - 0x1);
                                        }
                                    }
                                    r[4].ud[0] = sx(r[4].uw[0] - 0x1);
                                }
                                r[4].ud[0] = sx(r[4].uw[0] - 0x1);
                                goto L23b930;
                            L23b928:
                                r[4].ud[0] = 0xe6;
                                r[4].ud[0] = sx(r[4].uw[0] - r[3].uw[0]);
                            }
                        L23b930:
                            r[5].ud[0] = sd(r[2].ud[0]) < 10 ? 1 : 0;
                            if (r[5].ud[0] == 0)
                            {
                                r[2].ud[0] = sx(r[2].uw[0] - 0x1);
                            }
                            r[4].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
                            r[3].ud[0] = sx(r[2].uw[0] << 1);
                            r[2].ud[0] = sx(w.nameEnterName);
                            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                            half(call, r[2].uw[0]) = static_cast<uint16_t>(r[4].uw[0]);
                            r[1].ud[0] = 0x1db0000;
                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.length));
                            r[1].ud[0] = sd(r[2].ud[0]) < 10 ? 1 : 0;
                            if (r[1].ud[0] == 0)
                                goto L23c3d8;
                            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                            r[1].ud[0] = 0x1db0000;
                            world().nameSelect.length = static_cast<uint16_t>(r[2].uw[0]);
                            goto L23c3d8;
                        }
                        r[4].ud[0] = 3;
                        if (r[5].ud[0] != r[4].ud[0])
                        {
                            r[3].ud[0] = 2;
                            if (r[5].ud[0] != r[3].ud[0])
                            {
                                r[3].ud[0] = 1;
                                if (r[5].ud[0] != r[3].ud[0])
                                {
                                    goto L23bb10;
                                }
                                r[1].ud[0] = sd(r[0].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                                if (r[1].ud[0] == 0)
                                    goto L23c3d8;
                                r[3].ud[0] = sx(w.nameEnterName);
                                r[2].ud[0] = sx(r[2].uw[0] << 1);
                                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                r[4].ud[0] = sx(r[2].uw[0] - 0x2);
                                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] - 0x2)));
                                r[2].ud[0] = sd(r[3].ud[0]) < 6 ? 1 : 0;
                                if (r[2].ud[0] == 0)
                                {
                                    r[2].ud[0] = sd(r[3].ud[0]) < 21 ? 1 : 0;
                                    if (r[2].ud[0] != 0)
                                        goto L23ba28;
                                }
                                r[2].ud[0] = sd(r[3].ud[0]) < 26 ? 1 : 0;
                                if (r[2].ud[0] == 0)
                                {
                                    r[2].ud[0] = sd(r[3].ud[0]) < 31 ? 1 : 0;
                                    if (r[2].ud[0] != 0)
                                        goto L23ba28;
                                }
                                r[2].ud[0] = sd(r[3].ud[0]) < 87 ? 1 : 0;
                                if (r[2].ud[0] == 0)
                                {
                                    r[2].ud[0] = sd(r[3].ud[0]) < 102 ? 1 : 0;
                                    if (r[2].ud[0] != 0)
                                        goto L23ba28;
                                }
                                r[2].ud[0] = sd(r[3].ud[0]) < 107 ? 1 : 0;
                                if (r[2].ud[0] == 0)
                                {
                                    r[1].ud[0] = sd(r[3].ud[0]) < 112 ? 1 : 0;
                                    if (r[1].ud[0] != 0)
                                    {
                                    L23ba28:
                                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[4].uw[0])));
                                        r[2].ud[0] = sx(r[2].uw[0] + 0x32);
                                        half(call, r[4].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
                                        goto L23c3d8;
                                    }
                                }
                                r[2].ud[0] = 3;
                                if (r[3].ud[0] != r[2].ud[0])
                                    goto L23c3d8;
                                r[2].ud[0] = 0x51;
                                half(call, r[4].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
                                goto L23c3d8;
                            }
                            r[1].ud[0] = sd(r[0].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                            if (r[1].ud[0] == 0)
                                goto L23c3d8;
                            r[3].ud[0] = sx(w.nameEnterName);
                            r[2].ud[0] = sx(r[2].uw[0] << 1);
                            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                            r[4].ud[0] = sx(r[2].uw[0] - 0x2);
                            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] - 0x2)));
                            r[2].ud[0] = sd(r[3].ud[0]) < 26 ? 1 : 0;
                            if (r[2].ud[0] == 0)
                            {
                                r[2].ud[0] = sd(r[3].ud[0]) < 31 ? 1 : 0;
                                if (r[2].ud[0] != 0)
                                    goto L23baa8;
                            }
                            r[2].ud[0] = sd(r[3].ud[0]) < 107 ? 1 : 0;
                            if (r[2].ud[0] != 0)
                                goto L23c3d8;
                            r[1].ud[0] = sd(r[3].ud[0]) < 112 ? 1 : 0;
                            if (r[1].ud[0] == 0)
                                goto L23c3d8;
                        L23baa8:
                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[4].uw[0])));
                            r[2].ud[0] = sx(r[2].uw[0] + 0x2d);
                            half(call, r[4].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
                            goto L23c3d8;
                        }
                        r[4].ud[0] = 0xde;
                        r[4].ud[0] = sx(r[4].uw[0] - r[3].uw[0]);
                        r[5].ud[0] = sd(r[2].ud[0]) < 10 ? 1 : 0;
                        if (r[5].ud[0] == 0)
                        {
                            r[2].ud[0] = sx(r[2].uw[0] - 0x1);
                        }
                        r[4].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
                        r[3].ud[0] = sx(r[2].uw[0] << 1);
                        r[2].ud[0] = sx(w.nameEnterName);
                        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                        half(call, r[2].uw[0]) = static_cast<uint16_t>(r[4].uw[0]);
                        r[1].ud[0] = 0x1db0000;
                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.length));
                        r[1].ud[0] = sd(r[2].ud[0]) < 10 ? 1 : 0;
                        if (r[1].ud[0] == 0)
                            goto L23c3d8;
                        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                        r[1].ud[0] = 0x1db0000;
                        world().nameSelect.length = static_cast<uint16_t>(r[2].uw[0]);
                        goto L23c3d8;
                    L23bb10:
                        r[4].ud[0] = 0xe6;
                        r[3].ud[0] = sx(r[2].uw[0] << 1);
                        r[2].ud[0] = sx(w.nameEnterName);
                        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                        half(call, r[2].uw[0]) = static_cast<uint16_t>(r[4].uw[0]);
                        goto L23c3d8;
                    }
                    r[1].ud[0] = sd(r[4].ud[0]) < 52 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                    }
                    else
                    {
                        r[1].ud[0] = sd(r[4].ud[0]) < 62 ? 1 : 0;
                        if (r[1].ud[0] != 0)
                        {
                            r[4].ud[0] = sx(r[4].uw[0] + 0x1c);
                            goto L23bb5c;
                        }
                        r[4].ud[0] = 0x44;
                    }
                L23bb5c:
                    r[3].ud[0] = sd(r[2].ud[0]) < 10 ? 1 : 0;
                    if (r[3].ud[0] == 0)
                    {
                        r[2].ud[0] = sx(r[2].uw[0] - 0x1);
                    }
                    r[4].ud[0] = sx(r[4].uw[0] + 0xa2);
                    r[3].ud[0] = sx(r[2].uw[0] << 1);
                    r[2].ud[0] = sx(w.nameEnterName);
                    r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    half(call, r[2].uw[0]) = static_cast<uint16_t>(r[4].uw[0]);
                    r[1].ud[0] = 0x1db0000;
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.length));
                    r[1].ud[0] = sd(r[2].ud[0]) < 10 ? 1 : 0;
                    if (r[1].ud[0] == 0)
                        goto L23c3d8;
                    r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                    r[1].ud[0] = 0x1db0000;
                    world().nameSelect.length = static_cast<uint16_t>(r[2].uw[0]);
                    goto L23c3d8;
                }
                r[1].ud[0] = sd(r[4].ud[0]) < 12 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                }
                else
                {
                    r[1].ud[0] = sd(r[4].ud[0]) < 12 ? 1 : 0;
                    if (r[1].ud[0] == 0)
                    {
                        r[1].ud[0] = sd(r[4].ud[0]) < 15 ? 1 : 0;
                        if (r[1].ud[0] != 0)
                        {
                            r[4].ud[0] = sx(r[4].uw[0] + 0x1);
                            goto L23bc2c;
                        }
                    }
                    r[3].ud[0] = sd(r[4].ud[0]) < 15 ? 1 : 0;
                    if (r[3].ud[0] == 0)
                    {
                        r[1].ud[0] = sd(r[4].ud[0]) < 20 ? 1 : 0;
                        if (r[1].ud[0] != 0)
                        {
                            r[4].ud[0] = sx(r[4].uw[0] + 0x2);
                            goto L23bc2c;
                        }
                    }
                    r[3].ud[0] = sd(r[4].ud[0]) < 20 ? 1 : 0;
                    if (r[3].ud[0] == 0)
                    {
                        r[1].ud[0] = sd(r[4].ud[0]) < 25 ? 1 : 0;
                        if (r[1].ud[0] != 0)
                        {
                            r[4].ud[0] = sx(r[4].uw[0] + 0x15);
                            goto L23bc2c;
                        }
                    }
                    r[4].ud[0] = 0x10;
                }
            L23bc2c:
                r[3].ud[0] = sd(r[2].ud[0]) < 10 ? 1 : 0;
                if (r[3].ud[0] == 0)
                {
                    r[2].ud[0] = sx(r[2].uw[0] - 0x1);
                }
                r[3].ud[0] = sx(r[4].uw[0] + 0xd6);
                r[4].ud[0] = sx(r[2].uw[0] << 1);
                r[2].ud[0] = sx(w.nameEnterName);
                r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
                half(call, r[2].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
                r[1].ud[0] = 0x1db0000;
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.length));
                r[1].ud[0] = sd(r[2].ud[0]) < 10 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                    r[1].ud[0] = 0x1db0000;
                    world().nameSelect.length = static_cast<uint16_t>(r[2].uw[0]);
                }
                r[2].ud[0] = sx(w.nameEnterName);
                r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
                r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0])));
                r[2].ud[0] = 0x2a0000;
                r[4].ud[0] = 0x29f690;
                if (call.callGuest(8, 0x104698, 0x23bc8c)) // printf
                    return;
            L23bc8c:
            }
            else
            {
                r[1].ud[0] = 0x1db0000;
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.length));
                if (sd(r[2].ud[0]) <= 0)
                {
                    r[2] = {};
                }
                r[3].ud[0] = sx(r[2].uw[0] << 1);
                r[2].ud[0] = sx(w.nameEnterName);
                r[5].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[5].uw[0])));
                r[4].ud[0] = sd(r[2].ud[0]) < 36 ? 1 : 0;
                if (r[4].ud[0] == 0)
                {
                    r[4].ud[0] = sd(r[2].ud[0]) < 39 ? 1 : 0;
                    if (r[4].ud[0] != 0)
                        goto L23bce8;
                }
                r[4].ud[0] = sd(r[2].ud[0]) < 117 ? 1 : 0;
                if (r[4].ud[0] == 0)
                {
                    r[1].ud[0] = sd(r[2].ud[0]) < 120 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                    L23bce8:
                        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[5].uw[0])));
                        r[4].ud[0] = sx(r[4].uw[0] + 0xb);
                        half(call, r[5].uw[0]) = static_cast<uint16_t>(r[4].uw[0]);
                        goto L23bd38;
                    }
                }
                r[4].ud[0] = sd(r[2].ud[0]) < 47 ? 1 : 0;
                if (r[4].ud[0] == 0)
                {
                    r[4].ud[0] = sd(r[2].ud[0]) < 50 ? 1 : 0;
                    if (r[4].ud[0] != 0)
                        goto L23bd2c;
                }
                r[4].ud[0] = sd(r[2].ud[0]) < 128 ? 1 : 0;
                if (r[4].ud[0] == 0)
                {
                    r[1].ud[0] = sd(r[2].ud[0]) < 131 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                    L23bd2c:
                        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[5].uw[0])));
                        r[4].ud[0] = sx(r[4].uw[0] - 0xb);
                        half(call, r[5].uw[0]) = static_cast<uint16_t>(r[4].uw[0]);
                    }
                }
            L23bd38:
                r[5].ud[0] = 0x12;
                if (r[2].ud[0] == r[5].ud[0])
                {
                    r[5].ud[0] = 0x32;
                    r[4].ud[0] = sx(w.nameEnterName);
                    r[4].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
                    half(call, r[4].uw[0]) = static_cast<uint16_t>(r[5].uw[0]);
                }
                else
                {
                    r[4].ud[0] = 0x32;
                    if (r[2].ud[0] == r[4].ud[0])
                    {
                        r[5].ud[0] = 0x44;
                        r[4].ud[0] = sx(w.nameEnterName);
                        r[4].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
                        half(call, r[4].uw[0]) = static_cast<uint16_t>(r[5].uw[0]);
                        goto L23be90;
                    }
                    r[4].ud[0] = 0x44;
                    if (r[2].ud[0] == r[4].ud[0])
                    {
                        r[4].ud[0] = sx(w.nameEnterName);
                        r[4].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
                        half(call, r[4].uw[0]) = static_cast<uint16_t>(r[5].uw[0]);
                        goto L23be90;
                    }
                    r[4].ud[0] = sd(r[2].ud[0]) < 6 ? 1 : 0;
                    if (r[4].ud[0] == 0)
                    {
                        r[4].ud[0] = sd(r[2].ud[0]) < 21 ? 1 : 0;
                        if (r[4].ud[0] != 0)
                            goto L23be00;
                    }
                    r[4].ud[0] = sd(r[2].ud[0]) < 26 ? 1 : 0;
                    if (r[4].ud[0] == 0)
                    {
                        r[4].ud[0] = sd(r[2].ud[0]) < 31 ? 1 : 0;
                        if (r[4].ud[0] != 0)
                            goto L23be00;
                    }
                    r[4].ud[0] = sd(r[2].ud[0]) < 87 ? 1 : 0;
                    if (r[4].ud[0] == 0)
                    {
                        r[4].ud[0] = sd(r[2].ud[0]) < 102 ? 1 : 0;
                        if (r[4].ud[0] != 0)
                            goto L23be00;
                    }
                    r[4].ud[0] = sd(r[2].ud[0]) < 107 ? 1 : 0;
                    if (r[4].ud[0] == 0)
                    {
                        r[1].ud[0] = sd(r[2].ud[0]) < 112 ? 1 : 0;
                        if (r[1].ud[0] != 0)
                        {
                        L23be00:
                            r[4].ud[0] = sx(w.nameEnterName);
                            r[5].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
                            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[5].uw[0])));
                            r[4].ud[0] = sx(r[4].uw[0] + 0x32);
                            half(call, r[5].uw[0]) = static_cast<uint16_t>(r[4].uw[0]);
                            goto L23be90;
                        }
                    }
                    r[4].ud[0] = sd(r[2].ud[0]) < 56 ? 1 : 0;
                    if (r[4].ud[0] == 0)
                    {
                        r[4].ud[0] = sd(r[2].ud[0]) < 71 ? 1 : 0;
                        if (r[4].ud[0] != 0)
                            goto L23be7c;
                    }
                    r[4].ud[0] = sd(r[2].ud[0]) < 76 ? 1 : 0;
                    if (r[4].ud[0] == 0)
                    {
                        r[4].ud[0] = sd(r[2].ud[0]) < 81 ? 1 : 0;
                        if (r[4].ud[0] != 0)
                            goto L23be7c;
                    }
                    r[4].ud[0] = sd(r[2].ud[0]) < 137 ? 1 : 0;
                    if (r[4].ud[0] == 0)
                    {
                        r[4].ud[0] = sd(r[2].ud[0]) < 152 ? 1 : 0;
                        if (r[4].ud[0] != 0)
                            goto L23be7c;
                    }
                    r[4].ud[0] = sd(r[2].ud[0]) < 157 ? 1 : 0;
                    if (r[4].ud[0] == 0)
                    {
                        r[1].ud[0] = sd(r[2].ud[0]) < 162 ? 1 : 0;
                        if (r[1].ud[0] != 0)
                        {
                        L23be7c:
                            r[4].ud[0] = sx(w.nameEnterName);
                            r[5].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
                            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[5].uw[0])));
                            r[4].ud[0] = sx(r[4].uw[0] - 0x32);
                            half(call, r[5].uw[0]) = static_cast<uint16_t>(r[4].uw[0]);
                        }
                    }
                }
            L23be90:
                r[4].ud[0] = sd(r[2].ud[0]) < 162 ? 1 : 0;
                if (r[4].ud[0] == 0)
                {
                    r[1].ud[0] = sd(r[2].ud[0]) < 188 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        r[2].ud[0] = sx(w.nameEnterName);
                        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0])));
                        r[2].ud[0] = sx(r[2].uw[0] + 0x1a);
                        half(call, r[3].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
                        goto L23c3d8;
                    }
                }
                r[4].ud[0] = sd(r[2].ud[0]) < 188 ? 1 : 0;
                if (r[4].ud[0] == 0)
                {
                    r[1].ud[0] = sd(r[2].ud[0]) < 214 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        r[2].ud[0] = sx(w.nameEnterName);
                        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0])));
                        r[2].ud[0] = sx(r[2].uw[0] - 0x1a);
                        half(call, r[3].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
                        goto L23c3d8;
                    L23bef8:
                        r[1].ud[0] = 0x1db0000;
                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.length));
                        r[4].ud[0] = sx(r[2].uw[0] + 0x1);
                        goto L23bf24;
                    L23bf0c:
                        r[2].ud[0] = sx(r[4].uw[0] << 1);
                        r[3].ud[0] = sx(w.nameEnterName);
                        r[3].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0])));
                        half(call, r[3].uw[0] - 0x2) = static_cast<uint16_t>(r[2].uw[0]);
                        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
                    L23bf24:
                        r[1].ud[0] = sd(r[4].ud[0]) < 12 ? 1 : 0;
                        if (r[1].ud[0] != 0)
                        {
                            if (call.checkpoint(32, 0x23bf0c))
                                return;
                            goto L23bf0c;
                        }
                        goto L23c3d8;
                    L23bf38:
                        r[1].ud[0] = 0x1db0000;
                        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.length));
                        r[2].ud[0] = sd(r[3].ud[0]) < 10 ? 1 : 0;
                        if (r[2].ud[0] == 0)
                        {
                            r[2].ud[0] = sx(r[3].uw[0] - 0x1);
                            r[1].ud[0] = 0x1db0000;
                            world().nameSelect.length = static_cast<uint16_t>(r[2].uw[0]);
                            r[4].ud[0] = 0xe6;
                            r[1].ud[0] = 0x1db0000;
                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.length));
                            r[3].ud[0] = sx(r[2].uw[0] << 1);
                            r[2].ud[0] = sx(w.nameEnterName);
                            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                            half(call, r[2].uw[0]) = static_cast<uint16_t>(r[4].uw[0]);
                            goto L23c3d8;
                        }
                        r[1].ud[0] = sd(r[0].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
                        if (r[1].ud[0] != 0)
                        {
                            r[4].ud[0] = 0xe6;
                            r[3].ud[0] = sx(r[3].uw[0] << 1);
                            r[2].ud[0] = sx(w.nameEnterName);
                            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                            half(call, r[2].uw[0]) = static_cast<uint16_t>(r[4].uw[0]);
                            r[1].ud[0] = 0x1db0000;
                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.length));
                            r[2].ud[0] = sx(r[2].uw[0] - 0x1);
                            r[1].ud[0] = 0x1db0000;
                            world().nameSelect.length = static_cast<uint16_t>(r[2].uw[0]);
                            goto L23c3d8;
                        }
                        r[3].ud[0] = 0xe6;
                        r[2].ud[0] = sx(w.nameEnterName);
                        half(call, r[2].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
                        goto L23c3d8;
                    L23bfcc:
                        r[1].ud[0] = 0x1db0000;
                        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.length));
                        r[5].ud[0] = 9;
                        goto L23bff8;
                    L23bfe0:
                        r[2].ud[0] = sx(r[5].uw[0] << 1);
                        r[3].ud[0] = sx(w.nameEnterName);
                        r[3].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0])));
                        half(call, r[3].uw[0] + 0x2) = static_cast<uint16_t>(r[2].uw[0]);
                        r[5].ud[0] = sx(r[5].uw[0] - 0x1);
                    L23bff8:
                        r[1].ud[0] = sd(r[5].ud[0]) < sd(r[4].ud[0]) ? 1 : 0;
                        if (r[1].ud[0] == 0)
                        {
                            if (call.checkpoint(32, 0x23bfe0))
                                return;
                            goto L23bfe0;
                        }
                        r[4].ud[0] = 0xe6;
                        r[3].ud[0] = sx(w.nameEnterName);
                        r[2].ud[0] = sx(r[5].uw[0] << 1);
                        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                        half(call, r[2].uw[0] + 0x2) = static_cast<uint16_t>(r[4].uw[0]);
                        r[5].ud[0] = 0xa;
                        goto L23c03c;
                    L23c024:
                        r[4].ud[0] = 0xe6;
                        r[3].ud[0] = sx(r[5].uw[0] << 1);
                        r[2].ud[0] = sx(w.nameEnterName);
                        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                        half(call, r[2].uw[0]) = static_cast<uint16_t>(r[4].uw[0]);
                        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
                    L23c03c:
                        r[2].ud[0] = sd(r[5].ud[0]) < 32 ? 1 : 0;
                        if (r[2].ud[0] != 0)
                        {
                            if (call.checkpoint(32, 0x23c024))
                                return;
                            goto L23c024;
                        }
                        goto L23c3d8;
                    L23c050:
                        r[2].ud[0] = 1;
                        if (r[16].ud[0] != r[2].ud[0])
                        {
                            if (r[16].ud[0] != 0)
                            {
                                goto L23c09c;
                            }
                            r[1].ud[0] = sd(r[22].ud[0]) < 3 ? 1 : 0;
                            if (r[1].ud[0] != 0)
                            {
                                r[2].ud[0] = sx(r[22].uw[0] + 0x1);
                                r[1].ud[0] = 0x1db0000;
                                world().nameSelect.table = static_cast<uint16_t>(r[2].uw[0]);
                                goto L23c3d8;
                            }
                            r[1].ud[0] = 0x1db0000;
                            world().nameSelect.table = static_cast<uint16_t>(0);
                            goto L23c3d8;
                        }
                    L23c09c:
                        r[1].ud[0] = sd(r[22].ud[0]) < 3 ? 1 : 0;
                        if (r[1].ud[0] != 0)
                        {
                            r[1].ud[0] = 0x1db0000;
                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.table));
                            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                            r[1].ud[0] = 0x1db0000;
                            world().nameSelect.table = static_cast<uint16_t>(r[2].uw[0]);
                            goto L23c3d8;
                        }
                        r[2].ud[0] = 2;
                        r[1].ud[0] = 0x1db0000;
                        world().nameSelect.table = static_cast<uint16_t>(r[2].uw[0]);
                        goto L23c3d8;
                    L23c0d8:
                        r[2].ud[0] = 1;
                        if (r[16].ud[0] != r[2].ud[0])
                        {
                            if (r[16].ud[0] != 0)
                            {
                                goto L23c128;
                            }
                            r[1].ud[0] = sd(r[0].ud[0]) < sd(r[22].ud[0]) ? 1 : 0;
                            if (r[1].ud[0] != 0)
                            {
                                r[2].ud[0] = sx(r[22].uw[0] - 0x1);
                                r[1].ud[0] = 0x1db0000;
                                world().nameSelect.table = static_cast<uint16_t>(r[2].uw[0]);
                                goto L23c3d8;
                            }
                            r[2].ud[0] = 3;
                            r[1].ud[0] = 0x1db0000;
                            world().nameSelect.table = static_cast<uint16_t>(r[2].uw[0]);
                            goto L23c3d8;
                        }
                    L23c128:
                        r[1].ud[0] = sd(r[22].ud[0]) < 3 ? 1 : 0;
                        if (r[1].ud[0] == 0)
                        {
                            r[1].ud[0] = 0x1db0000;
                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.table));
                            r[2].ud[0] = sx(r[2].uw[0] - 0x1);
                            r[1].ud[0] = 0x1db0000;
                            world().nameSelect.table = static_cast<uint16_t>(r[2].uw[0]);
                            goto L23c3d8;
                        }
                        r[2].ud[0] = 3;
                        r[1].ud[0] = 0x1db0000;
                        world().nameSelect.table = static_cast<uint16_t>(r[2].uw[0]);
                        goto L23c3d8;
                    L23c164:
                        r[1].ud[0] = 0x1db0000;
                        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.length));
                        r[1].ud[0] = sd(r[0].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
                        if (r[1].ud[0] != 0)
                        {
                            r[2].ud[0] = sd(r[3].ud[0]) < 10 ? 1 : 0;
                            if (r[2].ud[0] == 0)
                            {
                                r[2].ud[0] = sx(r[3].uw[0] - 0x1);
                                r[1].ud[0] = 0x1db0000;
                                world().nameSelect.length = static_cast<uint16_t>(r[2].uw[0]);
                            }
                            r[1].ud[0] = 0x1db0000;
                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.length));
                            r[2].ud[0] = sx(r[2].uw[0] - 0x1);
                            r[1].ud[0] = 0x1db0000;
                            world().nameSelect.length = static_cast<uint16_t>(r[2].uw[0]);
                            goto L23c3d8;
                        L23c1ac:
                            r[1].ud[0] = 0x1db0000;
                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.length));
                            r[1].ud[0] = sd(r[2].ud[0]) < 10 ? 1 : 0;
                            if (r[1].ud[0] != 0)
                            {
                                r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                                r[1].ud[0] = 0x1db0000;
                                world().nameSelect.length = static_cast<uint16_t>(r[2].uw[0]);
                                goto L23c3d8;
                            L23c1d4:
                                r[2].ud[0] = 6;
                                r[1].ud[0] = 0x1db0000;
                                world().nameSelect.focus = static_cast<uint16_t>(r[2].uw[0]);
                                r[2].ud[0] = 8;
                                r[1].ud[0] = 0x1db0000;
                                world().nameSelect.state = static_cast<uint16_t>(r[2].uw[0]);
                                goto L23c3d8;
                            L23c1f4:
                                r[1].ud[0] = 0x1db0000;
                                r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.chara));
                                if (call.callGuest(8, 0x23c770, 0x23c204)) // NameDefaultSet
                                    return;
                            L23c204:
                                goto L23c3d8;
                            L23c20c:
                                if (call.callGuest(8, 0x239a40, 0x23c214)) // CheckName
                                    return;
                            L23c214:
                                r[3].ud[0] = 2;
                                if (r[2].ud[0] != r[3].ud[0])
                                {
                                    if (r[2].ud[0] != 0)
                                    {
                                        r[3].ud[0] = 1;
                                        if (r[2].ud[0] != r[3].ud[0])
                                        {
                                            goto L23c3d8;
                                        }
                                        r[2].ud[0] = 7;
                                        r[1].ud[0] = 0x1db0000;
                                        world().nameSelect.focus = static_cast<uint16_t>(r[2].uw[0]);
                                        r[4].ud[0] = 0xa;
                                        goto L23c27c;
                                    L23c254:
                                        r[3].ud[0] = sx(w.nameEnterName);
                                        r[2].ud[0] = sx(r[4].uw[0] << 1);
                                        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] - 0x2)));
                                        if (r[3].ud[0] != 0)
                                        {
                                            r[2].ud[0] = 0xe6;
                                            if (r[3].ud[0] != r[2].ud[0])
                                                goto L23c284;
                                        }
                                        r[4].ud[0] = sx(r[4].uw[0] - 0x1);
                                    L23c27c:
                                        if (sd(r[4].ud[0]) > 0)
                                        {
                                            if (call.checkpoint(32, 0x23c254))
                                                return;
                                            goto L23c254;
                                        }
                                    L23c284:
                                        r[5] = {};
                                        goto L23c2b4;
                                    L23c290:
                                        r[3].ud[0] = sx(r[5].uw[0] << 1);
                                        r[2].ud[0] = sx(w.nameEnterName);
                                        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0])));
                                        if (r[2].ud[0] == 0)
                                        {
                                            r[2].ud[0] = 0xe6;
                                            half(call, r[3].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
                                        }
                                        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
                                    L23c2b4:
                                        r[2].ud[0] = sd(r[5].ud[0]) < sd(r[4].ud[0]) ? 1 : 0;
                                        if (r[2].ud[0] != 0)
                                        {
                                            if (call.checkpoint(32, 0x23c290))
                                                return;
                                            goto L23c290;
                                        }
                                        goto L23c2dc;
                                    L23c2c8:
                                        r[3].ud[0] = sx(r[4].uw[0] << 1);
                                        r[2].ud[0] = sx(w.nameEnterName);
                                        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                        half(call, r[2].uw[0]) = static_cast<uint16_t>(0);
                                        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
                                    L23c2dc:
                                        r[2].ud[0] = sd(r[4].ud[0]) < 32 ? 1 : 0;
                                        if (r[2].ud[0] != 0)
                                        {
                                            if (call.checkpoint(32, 0x23c2c8))
                                                return;
                                            goto L23c2c8;
                                        }
                                        goto L23c3d8;
                                    }
                                    r[4] = {};
                                    goto L23c310;
                                L23c2fc:
                                    r[3].ud[0] = sx(r[4].uw[0] << 1);
                                    r[2].ud[0] = sx(w.nameEnterName);
                                    r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                    half(call, r[2].uw[0]) = static_cast<uint16_t>(0);
                                    r[4].ud[0] = sx(r[4].uw[0] + 0x1);
                                L23c310:
                                    r[2].ud[0] = sd(r[4].ud[0]) < 10 ? 1 : 0;
                                    if (r[2].ud[0] != 0)
                                    {
                                        if (call.checkpoint(32, 0x23c2fc))
                                            return;
                                        goto L23c2fc;
                                    }
                                    r[1].ud[0] = 0x1db0000;
                                    world().nameSelect.length = static_cast<uint16_t>(0);
                                    goto L23c3d8;
                                }
                                r[1].ud[0] = 0x1db0000;
                                r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.chara));
                                if (call.callGuest(8, 0x23c770, 0x23c33c)) // NameDefaultSet
                                    return;
                            L23c33c:
                                r[21].ud[0] = 0x5f;
                                r[2].ud[0] = 8;
                                r[1].ud[0] = 0x1db0000;
                                world().nameSelect.focus = static_cast<uint16_t>(r[2].uw[0]);
                                goto L23c3d8;
                            L23c354:
                                r[16] = {};
                                goto L23c38c;
                            L23c360:
                                r[3].ud[0] = sx(r[16].uw[0] << 1);
                                r[2].ud[0] = sx(w.nameEnterName);
                                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                r[7].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0])));
                                r[2].ud[0] = 0x2a0000;
                                r[4].ud[0] = 0x29f6b0;
                                r[5] = r[17];
                                r[6] = r[16];
                                if (call.callGuest(8, 0x104698, 0x23c388)) // printf
                                    return;
                            L23c388:
                                r[16].ud[0] = sx(r[16].uw[0] + 0x1);
                            L23c38c:
                                r[2].ud[0] = sd(r[16].ud[0]) < 10 ? 1 : 0;
                                if (r[2].ud[0] != 0)
                                {
                                    if (call.checkpoint(32, 0x23c360))
                                        return;
                                    goto L23c360;
                                }
                                r[2].ud[0] = 0x1cc0000;
                                r[4].ud[0] = 0x1cbc540;
                                if (call.callGuest(8, 0x12b8f0, 0x23c3a8)) // CGamePad::AutoRepeatOff
                                    return;
                            L23c3a8:
                                r[2].ud[0] = 0x1cc0000;
                                r[4].ud[0] = 0x1cbc540;
                                if (call.callGuest(8, 0x12b930, 0x23c3b8)) // CGamePad::MenuModeOff
                                    return;
                            L23c3b8:
                                r[2].ud[0] = 4;
                                r[1].ud[0] = 0x1db0000;
                                world().nameSelect.focus = static_cast<uint16_t>(r[2].uw[0]);
                                r[2].ud[0] = 2;
                                r[1].ud[0] = 0x1db0000;
                                world().nameSelect.state = static_cast<uint16_t>(r[2].uw[0]);
                                r[1].ud[0] = 0x1db0000;
                                world().nameSelect.frames = 0;
                            }
                        }
                    }
                }
            }
        L23c3d8:
            r[1].ud[0] = 0x1db0000;
            r[6].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.table));
            if (r[22].ud[0] != r[6].ud[0])
            {
                r[1].ud[0] = 0x1db0000;
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.focus));
                r[2].ud[0] = 5;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    r[2].ud[0] = 2;
                    if (r[6].ud[0] != r[2].ud[0])
                    {
                        r[2].ud[0] = 3;
                        if (r[6].ud[0] != r[2].ud[0])
                        {
                            r[2].ud[0] = 1;
                            if (r[6].ud[0] != r[2].ud[0])
                            {
                                goto L23c5b4;
                            }
                        }
                        r[2].ud[0] = 2;
                        if (r[22].ud[0] != r[2].ud[0])
                            goto L23c5b4;
                        r[1].ud[0] = 0x1db0000;
                        r[3].ud[0] = sx(world().nameSelect.cursor);
                        r[2].ud[0] = 0xd;
                        bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                        if (r[2].ud[0] == 0)
                        {
                            call.ctx->pc = 0x23c44c; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                        }
                        r[4].ud[0] = call.ctx->lo;
                        r[2].ud[0] = 0xd;
                        bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                        r[5].ud[0] = call.ctx->hi;
                        r[2].ud[0] = 1;
                        if (r[6].ud[0] == r[2].ud[0])
                        {
                            r[2].ud[0] = 0xc;
                            if (r[5].ud[0] == r[2].ud[0])
                            {
                                r[2].ud[0] = sx(r[4].uw[0] + 0x1);
                                r[1].ud[0] = 0x1db0000;
                                world().nameSelect.row = static_cast<uint16_t>(r[2].uw[0]);
                                goto L23c5b4;
                            }
                        }
                        r[2].ud[0] = sd(r[5].ud[0]) < 5 ? 1 : 0;
                        if (r[2].ud[0] == 0)
                        {
                            r[5].ud[0] = sx(r[5].uw[0] - 0x1);
                        }
                        r[2].ud[0] = 3;
                        if (r[6].ud[0] == r[2].ud[0])
                        {
                            goto L23c4bc;
                        L23c4b8:
                            r[5].ud[0] = sx(r[5].uw[0] - 0x1);
                        L23c4bc:
                            r[1].ud[0] = sd(r[5].ud[0]) < 10 ? 1 : 0;
                            if (r[1].ud[0] == 0)
                            {
                                if (call.checkpoint(32, 0x23c4b8))
                                    return;
                                goto L23c4b8;
                            }
                            r[1].ud[0] = 0x1db0000;
                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.lang));
                            if (sd(r[2].ud[0]) > 0)
                            {
                                goto L23c4e4;
                            L23c4e0:
                                r[4].ud[0] = sx(r[4].uw[0] - 0x1);
                            L23c4e4:
                                r[1].ud[0] = sd(r[4].ud[0]) < 3 ? 1 : 0;
                                if (r[1].ud[0] == 0)
                                {
                                    if (call.checkpoint(32, 0x23c4e0))
                                        return;
                                    goto L23c4e0;
                                }
                            }
                        }
                        r[2].ud[0] = sx(r[4].uw[0] << 2);
                        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
                        r[2].ud[0] = sx(r[2].uw[0] << 1);
                        r[2].ud[0] = sx(r[5].uw[0] + r[2].uw[0]);
                        r[1].ud[0] = 0x1db0000;
                        world().nameSelect.cursor = r[2].uw[0];
                        goto L23c5b4;
                    }
                    r[1].ud[0] = 0x1db0000;
                    r[3].ud[0] = sx(world().nameSelect.cursor);
                    r[2].ud[0] = 0xa;
                    bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                    if (r[2].ud[0] == 0)
                    {
                        call.ctx->pc = 0x23c528; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                    }
                    r[4].ud[0] = call.ctx->lo;
                    r[2].ud[0] = 0xa;
                    bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                    r[5].ud[0] = call.ctx->hi;
                    r[1].ud[0] = 0x1db0000;
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.row));
                    if (sd(r[3].ud[0]) > 0)
                    {
                        r[2].ud[0] = sx(r[3].uw[0] << 1);
                        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                        r[2].ud[0] = sx(r[2].uw[0] << 2);
                        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                        r[2].ud[0] = sx(r[2].uw[0] - 0x1);
                        r[1].ud[0] = 0x1db0000;
                        world().nameSelect.cursor = r[2].uw[0];
                        goto L23c5b4;
                    }
                    r[2].ud[0] = sd(r[5].ud[0]) < 5 ? 1 : 0;
                    if (r[2].ud[0] == 0)
                    {
                        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
                    }
                    r[2].ud[0] = sd(r[4].ud[0]) < 4 ? 1 : 0;
                    if (r[2].ud[0] == 0)
                    {
                        r[4].ud[0] = 4;
                    }
                    r[2].ud[0] = sx(r[4].uw[0] << 1);
                    r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
                    r[2].ud[0] = sx(r[2].uw[0] << 2);
                    r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
                    r[2].ud[0] = sx(r[5].uw[0] + r[2].uw[0]);
                    r[1].ud[0] = 0x1db0000;
                    world().nameSelect.cursor = r[2].uw[0];
                }
            }
        L23c5b4:
            r[1].ud[0] = 0x1db0000;
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.table));
            r[2].ud[0] = 3;
            if (r[3].ud[0] == r[2].ud[0])
            {
                goto L23c5e4;
            L23c5d0:
                r[1].ud[0] = 0x1db0000;
                r[2].ud[0] = sx(world().nameSelect.cursor);
                r[2].ud[0] = sx(r[2].uw[0] - 0xa);
                r[1].ud[0] = 0x1db0000;
                world().nameSelect.cursor = r[2].uw[0];
            L23c5e4:
                r[1].ud[0] = 0x1db0000;
                r[2].ud[0] = sx(world().nameSelect.cursor);
                r[1].ud[0] = sd(r[2].ud[0]) < 40 ? 1 : 0;
                if (r[1].ud[0] == 0)
                {
                    if (call.checkpoint(32, 0x23c5d0))
                        return;
                    goto L23c5d0;
                }
            }
            r[1].ud[0] = 0x1db0000;
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.table));
            r[2].ud[0] = 2;
            if (r[3].ud[0] == r[2].ud[0])
            {
                goto L23c628;
            L23c614:
                r[1].ud[0] = 0x1db0000;
                r[2].ud[0] = sx(world().nameSelect.cursor);
                r[2].ud[0] = sx(r[2].uw[0] - 0xd);
                r[1].ud[0] = 0x1db0000;
                world().nameSelect.cursor = r[2].uw[0];
            L23c628:
                r[1].ud[0] = 0x1db0000;
                r[2].ud[0] = sx(world().nameSelect.cursor);
                r[1].ud[0] = sd(r[2].ud[0]) < 66 ? 1 : 0;
                if (r[1].ud[0] == 0)
                {
                    if (call.checkpoint(32, 0x23c614))
                        return;
                    goto L23c614;
                }
            }
            r[16].ud[0] = sx(0xffffffff);
            r[1].ud[0] = 0x1db0000;
            r[2].ud[0] = sx(world().nameSelect.cursor);
            if (r[23].ud[0] != r[2].ud[0])
                goto L23c660;
            r[1].ud[0] = 0x1db0000;
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.row));
            if (r[18].ud[0] != r[2].ud[0])
            {
            L23c660:
                r[16] = {};
            }
            r[1].ud[0] = 0x1db0000;
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.length));
            if (r[19].ud[0] != r[2].ud[0])
                goto L23c684;
            r[1].ud[0] = 0x1db0000;
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.table));
            if (r[22].ud[0] != r[2].ud[0])
            {
            L23c684:
                r[16].ud[0] = 1;
            }
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = 0x40;
            if (call.callGuest(8, 0x12b870, 0x23c69c)) // CGamePad::Down
                return;
        L23c69c:
            if (r[2].ud[0] != 0)
            {
                r[16].ud[0] = 1;
            }
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = 0x20;
            if (call.callGuest(8, 0x12b870, 0x23c6bc)) // CGamePad::Down
                return;
        L23c6bc:
            if (r[2].ud[0] != 0)
                goto L23c6dc;
            r[2].ud[0] = 0xc8;
            if (r[20].ud[0] == r[2].ud[0])
                goto L23c6dc;
            r[2].ud[0] = 0xfa;
            if (r[20].ud[0] == r[2].ud[0])
            {
            L23c6dc:
                r[16].ud[0] = 2;
            }
            r[1].ud[0] = 0x1da0000;
            r[2].ud[0] = sx(commonMenuMes3(call.ram).mesId);
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = 0x1da0000;
                r[4].ud[0] = 0x1da3b10;
                r[5] = {};
                if (call.callGuest(8, 0x150550, 0x23c704)) // ClsMes::MakeMesWin
                    return;
            }
        L23c704:
            r[1].ud[0] = 0x1da0000;
            r[2].ud[0] = sx(commonMenuMes2(call.ram).mesId);
            if (r[2].ud[0] != r[21].ud[0])
            {
                r[2].ud[0] = 0x1da0000;
                r[4].ud[0] = 0x1da2350;
                r[5] = r[21];
                if (call.callGuest(8, 0x150550, 0x23c728)) // ClsMes::MakeMesWin
                    return;
            }
        L23c728:
            r[4] = r[16];
            if (call.callGuest(8, 0x22cef0, 0x23c734)) // ComMenuSePlay
                return;
        L23c734:
            r[2] = {};
        }
    L23c738:
        call.close(0xc0, saves);
    }
    DC_RESUMES(0x23a840, 0x23a8e0, 0x23a8f0, 0x23a9b4, 0x23a9d0, 0x23aa28, 0x23aa58, 0x23aadc, 0x23ab70, 0x23ac28,
               0x23ace4, 0x23adc4, 0x23ae2c, 0x23ae70, 0x23ae98, 0x23aef8, 0x23af20, 0x23af64, 0x23b07c, 0x23b28c,
               0x23b3e0, 0x23b514, 0x23b53c, 0x23b5f4, 0x23b628, 0x23b63c, 0x23b65c, 0x23b690, 0x23b6b0, 0x23bc8c,
               0x23bf0c, 0x23bfe0, 0x23c024, 0x23c204, 0x23c214, 0x23c254, 0x23c290, 0x23c2c8, 0x23c2fc, 0x23c33c,
               0x23c388, 0x23c360, 0x23c3a8, 0x23c3b8, 0x23c4b8, 0x23c4e0, 0x23c5d0, 0x23c614, 0x23c69c, 0x23c6bc,
               0x23c704, 0x23c728, 0x23c734);

    // CMenuIconAutoGet::IconMoveTarSet(int, int, int, int, float, float): a leaf (no calls).
    DC_ROUTINE(0x238360, "IconMoveTarSet__16CMenuIconAutoGetFiiiiff", leaf, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        r[3].ud[0] = sx(r[5].uw[0] << 4);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        half(call, r[3].uw[0] + 0xa) = static_cast<uint16_t>(r[6].uw[0]);
        half(call, r[3].uw[0] + 0x8) = static_cast<uint16_t>(r[7].uw[0]);
        half(call, r[3].uw[0] + 0xc) = static_cast<uint16_t>(r[8].uw[0]);
        word(call, r[3].uw[0]) = f[12];
        word(call, r[3].uw[0] + 0x4) = f[13];
        return;
    }

    // CMenuIconAutoGet::IconAutoMoveDraw(): it calls fptosi, DrawIconParts.
    DC_ROUTINE(0x238390, "IconAutoMoveDraw__16CMenuIconAutoGetFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x2383e0: goto L2383e0;
        case 0x2383f4: goto L2383f4;
        case 0x238418: goto L238418;
        case 0x2383bc: goto L2383bc;
        default: break;
        }
        call.open(0x60, saves);
        r[16] = r[4];
        r[18] = {};
        goto L23841c;
    L2383bc:
        r[19].ud[0] = sx(r[18].uw[0] << 4);
        r[6].ud[0] = sx(r[19].uw[0] + r[16].uw[0]);
        r[20].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[6].uw[0] + 0x8)));
        r[3].ud[0] = sd(r[20].ud[0]) < 132 ? 1 : 0;
        if (r[3].ud[0] == 0)
        {
            f[12] = word(call, r[6].uw[0]);
            if (call.callGuest(8, 0x1110b0, 0x2383e0)) // fptosi
                return;
        L2383e0:
            r[17] = r[2];
            r[2].ud[0] = sx(r[19].uw[0] + r[16].uw[0]);
            f[12] = word(call, r[2].uw[0] + 0x4);
            if (call.callGuest(8, 0x1110b0, 0x2383f4)) // fptosi
                return;
        L2383f4:
            r[4] = r[20];
            r[5] = r[17];
            r[6] = r[2];
            r[7] = {};
            r[8].ud[0] = 0x280;
            r[9].ud[0] = 0x80;
            r[10] = {};
            if (call.callGuest(8, 0x22d5a0, 0x238418)) // DrawIconParts
                return;
        }
    L238418:
        r[18].ud[0] = sx(r[18].uw[0] + 0x1);
    L23841c:
        r[3].ud[0] = sd(r[18].ud[0]) < 3 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x2383bc))
                return;
            goto L2383bc;
        }
        goto out;
    out:
        call.close(0x60, saves);
    }
    DC_RESUMES(0x238390, 0x2383e0, 0x2383f4, 0x238418, 0x2383bc);

    // GlobalNameInit(): it calls NameDefaultSet.
    DC_ROUTINE(0x238450, "GlobalNameInit__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x238474: goto L238474;
        case 0x238468: goto L238468;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = {};
        goto L238478;
    L238468:
        r[4] = r[16];
        if (call.callGuest(8, 0x23c770, 0x238474)) // NameDefaultSet
            return;
    L238474:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L238478:
        r[3].ud[0] = sd(r[16].ud[0]) < 6 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x238468))
                return;
            goto L238468;
        }
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x238450, 0x238474, 0x238468);

    // ExitNameEnterFunc(): it calls MenuTextureDelete, CTextureManager::CleanUpTextureList, CGamePad::AutoRepeatOff,
    // CGamePad::MenuModeOff.
    DC_ROUTINE(0x238630, "ExitNameEnterFunc__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x238658: goto L238658;
        case 0x238668: goto L238668;
        case 0x238678: goto L238678;
        case 0x238688: goto L238688;
        default: break;
        }
        call.open(0x20, saves);
        r[4].ud[0] = sx(call.sp() + 0x18);
        r[2].ud[0] = dword(call, call.gpRelative(-0x75f8));
        dword(call, r[4].uw[0]) = r[2].ud[0];
        r[1].ud[0] = 0x1db0000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().nameSelect.textureBlock));
        word(call, call.sp() + 0x18) = r[2].uw[0];
        if (call.callGuest(8, 0x22d130, 0x238658)) // MenuTextureDelete
            return;
    L238658:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        if (call.callGuest(8, 0x133a60, 0x238668)) // CTextureManager::CleanUpTextureList
            return;
    L238668:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        if (call.callGuest(8, 0x12b8f0, 0x238678)) // CGamePad::AutoRepeatOff
            return;
    L238678:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        if (call.callGuest(8, 0x12b930, 0x238688)) // CGamePad::MenuModeOff
            return;
    L238688:
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x238630, 0x238658, 0x238668, 0x238678, 0x238688);

    // GetNameTextureInfo(CTexture **, int, int &, int &): a leaf (no calls).
    DC_ROUTINE(0x2386a0, "GetNameTextureInfo__FPP8CTextureiRiRi", leaf, v0)
    {
        auto &r = call.ctx->r;
        if (r[5].ud[0] == 0)
        {
            r[5].ud[0] = 0xe6;
            r[2].ud[0] = sx(word(call, r[4].uw[0]));
        }
        else
        {
            r[1].ud[0] = sd(r[5].ud[0]) < 82 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[5].ud[0] = sx(r[5].uw[0] - 0x1);
                r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x4));
                goto L2386fc;
            }
            r[1].ud[0] = sd(r[5].ud[0]) < 162 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[5].ud[0] = sx(r[5].uw[0] - 0x52);
                r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x8));
                goto L2386fc;
            }
            r[5].ud[0] = sx(r[5].uw[0] - 0xa2);
            r[2].ud[0] = sx(word(call, r[4].uw[0]));
        }
    L2386fc:
        r[8].ud[0] = 0xa;
        bozo::div(call.ctx->hi, call.ctx->lo, r[5].uw[0], r[8].uw[0]);
        r[4].ud[0] = call.ctx->hi;
        r[3].ud[0] = sx(r[4].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 1);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 1);
        word(call, r[6].uw[0]) = r[3].uw[0];
        bozo::div(call.ctx->hi, call.ctx->lo, r[5].uw[0], r[8].uw[0]);
        if (r[8].ud[0] == 0)
        {
            call.ctx->pc = 0x238734; bozo_break(call.ram, call.ctx, call.rt, 0x7);
        }
        r[4].ud[0] = call.ctx->lo;
        r[3].ud[0] = sx(r[4].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 1);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 1);
        word(call, r[7].uw[0]) = r[3].uw[0];
        return;
    }

    // NameCompare(short *, short *): a leaf (no calls).
    DC_ROUTINE(0x2399d0, "NameCompare__FPsPs", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x2399e0: goto L2399e0;
        default: break;
        }
        r[6] = {};
        r[7] = {};
        goto L239a0c;
    L2399e0:
        r[8].ud[0] = sx(r[7].uw[0] << 1);
        r[2].ud[0] = sx(r[4].uw[0] + r[8].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0])));
        r[2].ud[0] = sx(r[5].uw[0] + r[8].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0])));
        r[2].ud[0] = r[3].ud[0] ^ r[2].ud[0];
        r[2].ud[0] = r[2].ud[0] < 0x1 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            r[6].ud[0] = sx(r[6].uw[0] + 0x1);
        }
        r[7].ud[0] = sx(r[7].uw[0] + 0x1);
    L239a0c:
        r[2].ud[0] = sd(r[7].ud[0]) < 10 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x2399e0))
                return;
            goto L2399e0;
        }
        r[2].ud[0] = sd(r[6].ud[0]) < 10 ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[2].ud[0] = 1;
        }
        return;
    }
    DC_RESUMES(0x2399d0, 0x2399e0);
}
