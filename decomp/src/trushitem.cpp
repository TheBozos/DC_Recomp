// The menu's item-throwing window (DrawTrushItem): the items a throw would lose, as icons down a column beside a
// pulsing frame, under the "throw it away?" message. Its 60-frame pulse and first-call byte left guest RAM for the
// native world (world.h: trush...).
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
        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint64_t sh(uint32_t a, const Call &call)
        {
            return static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int16_t>{call.ram, a}));
        }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
        constexpr uint32_t kMenuTextureReload = 0x22d0e0, kMes = 0x1da52d0;
    }

    // void DrawTrushItem(): CheckItemThrow fills 7 items and their counts (sp + 0x60, sp + 0x80); with none, and no
    // throw asked (0x1D9EBFC, a half), nothing. Else the throw's kind (0x1D9EC14) picks its first item from
    // {0, 3, 4} (0x293480; 0x293470's {3, 1, 3} copied too, unused); the menu texture (menuTexture) reloaded; the
    // pulse, 112 + 48 sin((frame - 60) pi / 60), as the frame's colour. For each of the three kinds (0x1D9EBFA's bit
    // kind + 1 set) that is the throw's, its 0x1D9EBFE[kind] items drawn 46 apart from y 126: the 42 x 42 frame from
    // (194, 214) of statusTexture at (312, y), and the item's icon (DrawIconParts) at (316, y + 6). The pulse
    // steps on (back to 0 at 60), the texture at 0x1DA6A1C reloaded, the message window made (187, unless it is
    // already), shown at alpha 128 and drawn at (52, 338).
    DC_ROUTINE(0x202120, "DrawTrushItem__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30},
                                                                    {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x202148: goto clear;
        case 0x202178: goto checked;
        case 0x2021ec: goto reloaded;
        case 0x202238: goto sine;
        case 0x202260: goto pulse;
        case 0x202270: goto kind;
        case 0x2022a4: goto item;
        case 0x2022fc: goto framed;
        case 0x202328: goto drawn;
        case 0x20239c: goto reloaded2;
        case 0x2023c0: goto made;
        case 0x2023f0: goto out;
        default: break;
        }
        call.open(0xe0, saves);
        r[3] = {};
        goto clearTest;
    clear:
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
        word(call, r[2].uw[0] + 0x60) = 0;
        word(call, r[2].uw[0] + 0x80) = 0;
        r[3].ud[0] = sx(r[3].uw[0] + 1);
    clearTest:
        r[2].ud[0] = static_cast<int64_t>(r[3].ud[0]) < 7 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x202148))
                return;
            goto clear;
        }
        r[4].ud[0] = sx(call.sp() + 0x60);
        r[5].ud[0] = sx(call.sp() + 0x80);
        if (call.callGuest(8, 0x20f4d0, 0x202178)) // CheckItemThrow
            return;
    checked:
        if (r[2].ud[0] == 0)
        {
            r[1].ud[0] = 0x1da0000;
            r[3].ud[0] = sh(0x1d9ebfc, call);
            if (r[3].ud[0] == 0)
                goto out;
        }
        r[1].ud[0] = 0x1da0000;
        r[16].ud[0] = sx(itemMenuMode(call.ram).itemCategory);
        for (const auto [from, to] : {std::pair{0x293470u, 0xc0u}, {0x293480u, 0xd0u}})
        {
            r[4].ud[0] = sx(from);
            r[3].ud[0] = sx(call.sp() + to);
            r[2].ud[0] = *Ptr<uint64_t>{call.ram, from};
            f[0] = word(call, from + 8);
            *Ptr<uint64_t>{call.ram, r[3].uw[0]} = r[2].ud[0];
            word(call, r[3].uw[0] + 8) = f[0];
        }
        r[2].ud[0] = sx(r[16].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
        r[17].ud[0] = sx(word(call, r[2].uw[0] + 0xd0));
        r[18].ud[0] = 0x7e;
        r[4].ud[0] = sx(world().menuTexture);
        if (call.callGuest(8, kMenuTextureReload, 0x2021ec))
            return;
    reloaded:
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(w.trushStarted)));
        if (r[2].ud[0] == 0)
        {
            w.trushFrame = 0;
            r[2].ud[0] = 1;
            w.trushStarted = 1;
        }
        r[2].ud[0] = sx(w.trushFrame);
        r[2].ud[0] = sx(r[2].uw[0] - 60);
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        f[0] = gpWord(call, -0x7f50); // pi
        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x42700000;
        f[0] = 0x42700000; // 60
        f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x11d8a0, 0x202238)) // sinf
            return;
    sine:
        r[2].ud[0] = 0x42400000;
        f[1] = 0x42400000; // 48
        f[1] = bozo::fmul(call.ctx, f[1], f[0]);
        r[2].ud[0] = 0x42e00000;
        f[0] = 0x42e00000; // 112
        f[12] = bozo::fadd(call.ctx, f[0], f[1]);
        if (call.callGuest(8, 0x1110b0, 0x202260)) // fptosi
            return;
    pulse:
        r[19] = r[2];
        r[20] = {};
        goto kindTest;
    kind:
        r[3].ud[0] = sx(r[20].uw[0] + 1);
        r[2].ud[0] = 1;
        r[3].ud[0] = sx(1u << (r[3].uw[0] & 31));
        r[1].ud[0] = 0x1da0000;
        r[2].ud[0] = sh(0x1d9ebfa, call);
        r[2].ud[0] = r[2].ud[0] & r[3].ud[0];
        if (!(r[2].ud[0] == 0 || r[16].ud[0] != r[20].ud[0]))
        {
            r[16] = {};
            goto itemTest;
        item:
            r[2].ud[0] = 0xc2;
            word(call, call.sp() + 0xb0) = 0xc2;
            r[2].ud[0] = 0xd6;
            word(call, call.sp() + 0xb4) = 0xd6;
            r[3].ud[0] = 0x2a;
            word(call, call.sp() + 0xb8) = 0x2a;
            word(call, call.sp() + 0xbc) = 0x2a;
            r[2].ud[0] = 0x138;
            word(call, call.sp() + 0xa0) = 0x138;
            word(call, call.sp() + 0xa4) = r[18].uw[0];
            word(call, call.sp() + 0xa8) = 0x2a;
            r[2].ud[0] = 0x29;
            word(call, call.sp() + 0xac) = 0x29;
            r[7].ud[0] = r[19].ud[0] & 0xff;
            r[8] = r[7];
            r[9] = r[7];
            r[4].ud[0] = sx(world().statusTexture);
            r[5].ud[0] = sx(call.sp() + 0xa0);
            r[6].ud[0] = sx(call.sp() + 0xb0);
            r[10].ud[0] = 0x80;
            if (call.callGuest(8, 0x22cf90, 0x2022fc)) // DrawMenu2DSprite
                return;
        framed:
            r[2].ud[0] = sx(r[17].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + call.sp());
            r[6].ud[0] = sx(r[18].uw[0] + 6);
            r[4].ud[0] = sx(word(call, r[2].uw[0] + 0x60));
            r[5].ud[0] = 0x13c;
            r[7] = {};
            r[8].ud[0] = 0x280;
            r[9].ud[0] = 0x80;
            r[10].ud[0] = sx(word(call, r[2].uw[0] + 0x80));
            if (call.callGuest(8, 0x22d5a0, 0x202328)) // DrawIconParts
                return;
        drawn:
            r[18].ud[0] = sx(r[18].uw[0] + 0x2e);
            r[16].ud[0] = sx(r[16].uw[0] + 1);
            r[17].ud[0] = sx(r[17].uw[0] + 1);
        itemTest:
            r[3].ud[0] = sx(r[20].uw[0] << 1);
            r[2].ud[0] = sx(0x1d9ebfe + r[3].uw[0]);
            r[2].ud[0] = sh(r[2].uw[0], call);
            r[2].ud[0] = static_cast<int64_t>(r[16].ud[0]) < static_cast<int64_t>(r[2].ud[0]) ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x2022a4))
                    return;
                goto item;
            }
        }
        else
        {
            r[20].ud[0] = sx(r[20].uw[0] + 1);
        kindTest:
            r[2].ud[0] = static_cast<int64_t>(r[20].ud[0]) < 3 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x202270))
                    return;
                goto kind;
            }
        }
        r[2].ud[0] = sx(w.trushFrame + 1);
        w.trushFrame = r[2].uw[0];
        r[2].ud[0] = sx(w.trushFrame);
        r[1].ud[0] = static_cast<int64_t>(r[2].ud[0]) < 60 ? 1 : 0;
        if (r[1].ud[0] == 0)
            w.trushFrame = 0;
        r[1].ud[0] = 0x1da0000;
        r[4].ud[0] = sx(atoraNameMes(call.ram).fontTexture);
        if (call.callGuest(8, kMenuTextureReload, 0x20239c))
            return;
    reloaded2:
        r[1].ud[0] = 0x1da0000;
        r[2].ud[0] = sx(atoraNameMes(call.ram).mesId);
        r[5].ud[0] = 0xbb;
        if (r[2].ud[0] != r[5].ud[0])
        {
            r[2].ud[0] = 0x1da0000;
            r[4].ud[0] = sx(kMes);
            if (call.callGuest(8, 0x150550, 0x2023c0)) // ClsMes::MakeMesWin
                return;
        }
    made:
        r[2].ud[0] = 1;
        r[1].ud[0] = 0x1da0000;
        atoraNameMes(call.ram).fitToText = 1;
        r[2].ud[0] = 0x80;
        atoraNameMes(call.ram).alpha = 0x80;
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = sx(kMes);
        r[5].ud[0] = 0x34;
        r[6].ud[0] = 0x152;
        if (call.callGuest(8, 0x22cea0, 0x2023f0)) // DrawMenuClsMes
            return;
    out:
        call.close(0xe0, saves);
    }
    DC_RESUMES(0x202120, 0x202148, 0x202178, 0x2021ec, 0x202238, 0x202260, 0x202270, 0x2022a4, 0x2022fc, 0x202328,
               0x20239c, 0x2023c0, 0x2023f0);

    // int ItemThrowStep(float *, float *): a thrown item's step (its flight and its fall on the floor map).
    DC_ROUTINE(0x1d4260, "ItemThrowStep__FPfPf", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {21, 0x50}, {20, 0x40}, {19, 0x30},
                                                                    {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1d42dc: goto L1d42dc;
        case 0x1d434c: goto L1d434c;
        case 0x1d42f4: goto L1d42f4;
        case 0x1d42e8: goto L1d42e8;
        case 0x1d43c8: goto L1d43c8;
        case 0x1d43f0: goto L1d43f0;
        case 0x1d4414: goto L1d4414;
        case 0x1d443c: goto L1d443c;
        case 0x1d444c: goto L1d444c;
        case 0x1d4464: goto L1d4464;
        case 0x1d4474: goto L1d4474;
        case 0x1d4508: goto L1d4508;
        default: break;
        }
        call.open(0xb0, saves);
        r[17] = r[4];
        r[16] = r[5];
        f[1] = word(call, r[4].uw[0]);
        f[0] = word(call, r[5].uw[0]);
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        word(call, call.sp() + 0x70) = f[0];
        f[1] = word(call, r[4].uw[0] + 0x4);
        f[0] = word(call, r[5].uw[0] + 0x4);
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        word(call, call.sp() + 0x74) = f[0];
        f[1] = word(call, r[4].uw[0] + 0x8);
        f[0] = word(call, r[5].uw[0] + 0x8);
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        word(call, call.sp() + 0x78) = f[0];
        r[2].ud[0] = 0x3f800000;
        word(call, call.sp() + 0x7c) = r[2].uw[0];
        f[1] = word(call, r[5].uw[0] + 0x4);
        f[0] = gpWord(call, -0x7ae0);
        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
        word(call, r[5].uw[0] + 0x4) = f[0];
        r[4].ud[0] = sx(call.sp() + 0x80);
        if (call.callGuest(8, 0x121648, 0x1d42dc)) // sceVu0Normalize
            return;
    L1d42dc:
        r[18] = {};
        goto L1d43a4;
    L1d42e8:
        r[19] = {};
        goto L1d4394;
    L1d42f4:
        r[4].ud[0] = sx(world().nowMonstorUnit);
        r[2].ud[0] = sx(r[18].uw[0] << 3);
        r[3].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] << 3);
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[20].ud[0] = sx(r[2].uw[0] << 4);
        r[3].ud[0] = sx(r[20].uw[0] + r[4].uw[0]);
        r[21].ud[0] = sx(r[19].uw[0] << 2);
        r[2].ud[0] = sx(r[21].uw[0] + r[3].uw[0]);
        r[1].ud[0] = 0x50000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[2].ud[0] = sx(word(call, r[1].uw[0] + 0x5450));
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = sx(r[19].uw[0] << 4);
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[1].ud[0] = 0x50000;
            r[1].ud[0] = r[1].ud[0] | 0x5250;
            r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            r[5] = r[17];
            if (call.callGuest(8, 0x123590, 0x1d434c)) // DistVector
                return;
        L1d434c:
            r[2].ud[0] = sx(world().nowMonstorUnit);
            r[2].ud[0] = sx(r[20].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
            r[1].ud[0] = 0x50000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            f[2] = word(call, r[1].uw[0] + 0x5390);
            r[2].ud[0] = 0x3fc00000;
            f[1] = r[2].uw[0];
            f[1] = bozo::fadd(call.ctx, f[1], f[2]);
            {
                const bool c = bozo::ps2f::le(f[0], f[1]);
                call.leaveCondition(c);
                if (!c)
                    goto L1d4390;
            }
            r[2].ud[0] = 2;
        }
        else
        {
        L1d4390:
            r[19].ud[0] = sx(r[19].uw[0] + 0x1);
        L1d4394:
            r[2].ud[0] = sd(r[19].ud[0]) < 16 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1d42f4))
                    return;
                goto L1d42f4;
            }
            r[18].ud[0] = sx(r[18].uw[0] + 0x1);
        L1d43a4:
            r[2].ud[0] = sd(r[18].ud[0]) < 16 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1d42e8))
                    return;
                goto L1d42e8;
            }
            r[2].ud[0] = sx(world().workBuffer);
            DC_FIELD(CDataAlloc2, used, call.ram, r[2].uw[0]) = 0;
            r[4].ud[0] = sx(world().workBuffer);
            r[5].ud[0] = 0x7d0;
            if (call.callGuest(8, 0x1278a0, 0x1d43c8)) // CDataAlloc2_1_::Alloc
                return;
        L1d43c8:
            r[18] = r[2];
            r[2].ud[0] = 0x41a00000;
            f[12] = r[2].uw[0];
            r[2].ud[0] = 0x3fc00000;
            f[13] = r[2].uw[0];
            r[4].ud[0] = sx(w.nowDngMap);
            r[5] = r[18];
            r[6] = r[17];
            if (call.callGuest(8, 0x1c0fc0, 0x1d43f0)) // setCollisionData
                return;
        L1d43f0:
            r[4] = r[18];
            r[5] = r[2];
            r[6] = r[17];
            r[7].ud[0] = sx(call.sp() + 0x70);
            r[8].ud[0] = sx(call.sp() + 0x90);
            r[9].ud[0] = 1;
            r[10].ud[0] = 4;
            if (call.callGuest(8, 0x149d50, 0x1d4414)) // CheckHit
                return;
        L1d4414:
            if (sd(r[2].ud[0]) >= 0)
            {
                r[3].ud[0] = sx(r[2].uw[0] << 2);
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[2].ud[0] = sx(r[18].uw[0] + r[2].uw[0]);
                r[4].ud[0] = sx(call.sp() + 0xa0);
                r[5].ud[0] = sx(r[2].uw[0] + 0x30);
                if (call.callGuest(8, 0x121830, 0x1d443c)) // sceVu0CopyVector
                    return;
            L1d443c:
                r[4].ud[0] = sx(call.sp() + 0xa0);
                r[5] = r[4];
                if (call.callGuest(8, 0x121648, 0x1d444c)) // sceVu0Normalize
                    return;
            L1d444c:
                r[4].ud[0] = sx(call.sp() + 0xa0);
                r[5].ud[0] = sx(call.sp() + 0x90);
                r[6] = r[17];
                r[7] = r[16];
                if (call.callGuest(8, 0x123180, 0x1d4464)) // ReflectionPlane
                    return;
            L1d4464:
                r[4] = r[17];
                r[5].ud[0] = sx(call.sp() + 0x90);
                if (call.callGuest(8, 0x121830, 0x1d4474)) // sceVu0CopyVector
                    return;
            L1d4474:
                f[2] = word(call, r[17].uw[0]);
                f[1] = gpWord(call, -0x7a48);
                f[0] = word(call, call.sp() + 0xa0);
                f[0] = bozo::fmul(call.ctx, f[1], f[0]);
                f[0] = bozo::fadd(call.ctx, f[2], f[0]);
                word(call, r[17].uw[0]) = f[0];
                f[2] = word(call, r[17].uw[0] + 0x4);
                f[1] = gpWord(call, -0x7a48);
                f[0] = word(call, call.sp() + 0xa4);
                f[0] = bozo::fmul(call.ctx, f[1], f[0]);
                f[0] = bozo::fadd(call.ctx, f[2], f[0]);
                word(call, r[17].uw[0] + 0x4) = f[0];
                f[2] = word(call, r[17].uw[0] + 0x8);
                f[1] = gpWord(call, -0x7a48);
                f[0] = word(call, call.sp() + 0xa8);
                f[0] = bozo::fmul(call.ctx, f[1], f[0]);
                f[0] = bozo::fadd(call.ctx, f[2], f[0]);
                word(call, r[17].uw[0] + 0x8) = f[0];
                f[1] = word(call, r[16].uw[0]);
                f[0] = gpWord(call, -0x7c94);
                f[0] = bozo::fmul(call.ctx, f[1], f[0]);
                word(call, r[16].uw[0]) = f[0];
                f[1] = word(call, r[16].uw[0] + 0x4);
                f[0] = gpWord(call, -0x7c94);
                f[0] = bozo::fmul(call.ctx, f[1], f[0]);
                word(call, r[16].uw[0] + 0x4) = f[0];
                f[1] = word(call, r[16].uw[0] + 0x8);
                f[0] = gpWord(call, -0x7c94);
                f[0] = bozo::fmul(call.ctx, f[1], f[0]);
                word(call, r[16].uw[0] + 0x8) = f[0];
                r[2].ud[0] = 1;
                goto L1d450c;
            }
            r[4] = r[17];
            r[5].ud[0] = sx(call.sp() + 0x70);
            if (call.callGuest(8, 0x121830, 0x1d4508)) // sceVu0CopyVector
                return;
        L1d4508:
            r[2] = {};
        }
    L1d450c:
        goto out;
    out:
        call.close(0xb0, saves);
    }
    DC_RESUMES(0x1d4260, 0x1d42dc, 0x1d434c, 0x1d42f4, 0x1d42e8, 0x1d43c8, 0x1d43f0, 0x1d4414, 0x1d443c, 0x1d444c,
               0x1d4464, 0x1d4474, 0x1d4508);

    // setShotVector(float *, float, float, float): it calls sceVu0UnitMatrix, sceVu0RotMatrixX, sceVu0RotMatrixY,
    // sceVu0ApplyMatrix.
    DC_ROUTINE(0x1d4100, "setShotVector__FPffff", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1d4140: goto L1d4140;
        case 0x1d4154: goto L1d4154;
        case 0x1d4168: goto L1d4168;
        case 0x1d417c: goto L1d417c;
        default: break;
        }
        call.open(0xb0, saves);
        word(call, call.sp() + 0x4) = f[21];
        word(call, call.sp()) = f[20];
        r[16] = r[4];
        f[21] = f[13];
        f[20] = f[14];
        word(call, r[4].uw[0]) = 0;
        word(call, r[4].uw[0] + 0x4) = 0;
        word(call, r[4].uw[0] + 0x8) = f[12];
        r[2].ud[0] = 0x3f800000;
        word(call, r[4].uw[0] + 0xc) = r[2].uw[0];
        r[4].ud[0] = sx(call.sp() + 0x70);
        if (call.callGuest(8, 0x1218a8, 0x1d4140)) // sceVu0UnitMatrix
            return;
    L1d4140:
        r[4].ud[0] = sx(call.sp() + 0x30);
        r[5].ud[0] = sx(call.sp() + 0x70);
        f[12] = f[20];
        if (call.callGuest(8, 0x1219f0, 0x1d4154)) // sceVu0RotMatrixX
            return;
    L1d4154:
        r[4].ud[0] = sx(call.sp() + 0x30);
        r[5] = r[4];
        f[12] = f[21];
        if (call.callGuest(8, 0x121a98, 0x1d4168)) // sceVu0RotMatrixY
            return;
    L1d4168:
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x30);
        r[6] = r[16];
        if (call.callGuest(8, 0x121588, 0x1d417c)) // sceVu0ApplyMatrix
            return;
    L1d417c:
        f[21] = word(call, call.sp() + 0x4);
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0xb0, saves);
    }
    DC_RESUMES(0x1d4100, 0x1d4140, 0x1d4154, 0x1d4168, 0x1d417c);

    // getCharacterVector(float *, float): it calls CFrame::GetRotation, sceVu0UnitMatrix, sceVu0RotMatrixY,
    // sceVu0RotMatrixX, sceVu0MulMatrix, sceVu0ApplyMatrix.
    DC_ROUTINE(0x1d41a0, "getCharacterVector__FPff", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1d41e0: goto L1d41e0;
        case 0x1d41ec: goto L1d41ec;
        case 0x1d4200: goto L1d4200;
        case 0x1d420c: goto L1d420c;
        case 0x1d4220: goto L1d4220;
        case 0x1d4234: goto L1d4234;
        case 0x1d4248: goto L1d4248;
        default: break;
        }
        call.open(0x110, saves);
        word(call, call.sp()) = f[20];
        r[16] = r[4];
        f[20] = f[12];
        r[2].ud[0] = 0x280000;
        r[2].ud[0] = 0x27ead0;
        r[3].ud[0] = sx(call.sp() + 0x30);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        r[1].ud[0] = 0x1ea0000;
        r[4].ud[0] = sx(charaMain(call.ram).rootFrame);
        r[5].ud[0] = sx(call.sp() + 0x40);
        if (call.callGuest(8, 0x128e30, 0x1d41e0)) // CFrame::GetRotation
            return;
    L1d41e0:
        r[4].ud[0] = sx(call.sp() + 0x90);
        if (call.callGuest(8, 0x1218a8, 0x1d41ec)) // sceVu0UnitMatrix
            return;
    L1d41ec:
        r[4].ud[0] = sx(call.sp() + 0x90);
        r[5] = r[4];
        f[12] = word(call, call.sp() + 0x44);
        if (call.callGuest(8, 0x121a98, 0x1d4200)) // sceVu0RotMatrixY
            return;
    L1d4200:
        r[4].ud[0] = sx(call.sp() + 0xd0);
        if (call.callGuest(8, 0x1218a8, 0x1d420c)) // sceVu0UnitMatrix
            return;
    L1d420c:
        r[4].ud[0] = sx(call.sp() + 0xd0);
        r[5] = r[4];
        f[12] = f[20];
        if (call.callGuest(8, 0x1219f0, 0x1d4220)) // sceVu0RotMatrixX
            return;
    L1d4220:
        r[4].ud[0] = sx(call.sp() + 0x50);
        r[5].ud[0] = sx(call.sp() + 0x90);
        r[6].ud[0] = sx(call.sp() + 0xd0);
        if (call.callGuest(8, 0x1215b8, 0x1d4234)) // sceVu0MulMatrix
            return;
    L1d4234:
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x50);
        r[6].ud[0] = sx(call.sp() + 0x30);
        if (call.callGuest(8, 0x121588, 0x1d4248)) // sceVu0ApplyMatrix
            return;
    L1d4248:
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0x110, saves);
    }
    DC_RESUMES(0x1d41a0, 0x1d41e0, 0x1d41ec, 0x1d4200, 0x1d420c, 0x1d4220, 0x1d4234, 0x1d4248);

    // CMainItemModel::GetFreeCashNo(): a leaf (no calls).
    DC_ROUTINE(0x1d4540, "GetFreeCashNo__14CMainItemModelFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x1d454c: goto L1d454c;
        default: break;
        }
        r[2] = {};
        goto L1d456c;
    L1d454c:
        r[3].ud[0] = sx(r[2].uw[0] << 2);
        r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
        r[3].ud[0] = sx(word(call, r[3].uw[0]));
        if (r[3].ud[0] == 0)
        {
        }
        else
        {
            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        L1d456c:
            r[3].ud[0] = sd(r[2].ud[0]) < 6 ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1d454c))
                    return;
                goto L1d454c;
            }
            r[2].ud[0] = sx(0xffffffff);
        }
        return;
    }
    DC_RESUMES(0x1d4540, 0x1d454c);

    // CMainItemModel::GetFreeModelNo(): a leaf (no calls).
    DC_ROUTINE(0x1d4590, "GetFreeModelNo__14CMainItemModelFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x1d459c: goto L1d459c;
        default: break;
        }
        r[2] = {};
        goto L1d45c0;
    L1d459c:
        r[3].ud[0] = sx(r[2].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[5].ud[0] = sx(word(call, r[3].uw[0] + 0x48));
        r[3].ud[0] = sx(0xffffffff);
        if (r[5].ud[0] == r[3].ud[0])
        {
        }
        else
        {
            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        L1d45c0:
            r[3].ud[0] = sd(r[2].ud[0]) < 16 ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1d459c))
                    return;
                goto L1d459c;
            }
            r[2].ud[0] = sx(0xffffffff);
        }
        return;
    }
    DC_RESUMES(0x1d4590, 0x1d459c);

    // CMainItemModel::SetCashModel(int, unsigned int *, unsigned int *, int): it calls CMainItemModel::GetFreeCashNo,
    // CDataAlloc2_1_::Alloc, memcpy, CTextureManager::DeleteTextureBlock, CTextureManager::CleanUpBuffer,
    // CTextureManager::LoadTextureBlockEX, LoadMDSFile, CMainItemModel::GetFreeModelNo.
    DC_ROUTINE(0x1d45e0, "SetCashModel__14CMainItemModelFiPUiPUii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x80}, {23, 0x70}, {22, 0x60}, {21, 0x50},
                                                                    {20, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x1d4624: goto L1d4624;
        case 0x1d4680: goto L1d4680;
        case 0x1d4694: goto L1d4694;
        case 0x1d46a8: goto L1d46a8;
        case 0x1d46b8: goto L1d46b8;
        case 0x1d46f0: goto L1d46f0;
        case 0x1d470c: goto L1d470c;
        case 0x1d4730: goto L1d4730;
        default: break;
        }
        call.open(0xb0, saves);
        r[22] = r[4];
        r[21] = r[5];
        r[20] = r[6];
        r[23] = r[7];
        r[19] = r[8];
        if (call.callGuest(8, 0x1d4540, 0x1d4624)) // CMainItemModel::GetFreeCashNo
            return;
    L1d4624:
        r[16] = r[2];
        r[2].ud[0] = sx(0xffffffff);
        if (r[16].ud[0] == r[2].ud[0])
        {
        }
        else
        {
            r[4].ud[0] = sx(r[16].uw[0] << 4);
            r[2].ud[0] = 0x1f00000;
            r[2].ud[0] = 0x1f067e8;
            r[3].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
            word(call, r[3].uw[0]) = 0;
            r[2].ud[0] = 0x1f00000;
            r[2].ud[0] = 0x1f067e0;
            r[18].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
            r[2].ud[0] = sx(word(call, r[3].uw[0]));
            r[3].ud[0] = sx(r[2].uw[0] << 4);
            r[2].ud[0] = sx(word(call, r[18].uw[0]));
            r[17].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[19].uw[0]) >> 4));
            r[5].ud[0] = sx(r[2].uw[0] + 0x1);
            r[4] = r[18];
            if (call.callGuest(8, 0x1278a0, 0x1d4680)) // CDataAlloc2_1_::Alloc
                return;
        L1d4680:
            r[4] = r[17];
            r[5] = r[23];
            r[6] = r[19];
            if (call.callGuest(8, 0x1033b0, 0x1d4694)) // memcpy
                return;
        L1d4694:
            r[5].ud[0] = sx(r[16].uw[0] + 0x38);
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            if (call.callGuest(8, 0x133700, 0x1d46a8)) // CTextureManager::DeleteTextureBlock
                return;
        L1d46a8:
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            if (call.callGuest(8, 0x1337f0, 0x1d46b8)) // CTextureManager::CleanUpBuffer
                return;
        L1d46b8:
            r[2].ud[0] = 0x280000;
            r[2].ud[0] = 0x27eae0;
            r[6].ud[0] = sx(call.sp() + 0x90);
            lq(call.ram, r[2].uw[0], &r[3]);
            r[2].ud[0] = cashModelArgs(call.ram).dword10;
            sq(call.ram, r[6].uw[0], &r[3]);
            dword(call, r[6].uw[0] + 0x10) = r[2].ud[0];
            word(call, call.sp() + 0x90) = r[17].uw[0];
            r[5].ud[0] = sx(r[16].uw[0] + 0x38);
            word(call, call.sp() + 0x94) = r[5].uw[0];
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            if (call.callGuest(8, 0x1340c0, 0x1d46f0)) // CTextureManager::LoadTextureBlockEX
                return;
        L1d46f0:
            r[4] = r[20];
            r[5] = r[18];
            r[6] = {};
            r[7] = {};
            r[8] = {};
            if (call.callGuest(8, 0x1262b0, 0x1d470c)) // LoadMDSFile
                return;
        L1d470c:
            r[3].ud[0] = sx(r[16].uw[0] << 2);
            r[3].ud[0] = sx(r[22].uw[0] + r[3].uw[0]);
            word(call, r[3].uw[0]) = r[2].uw[0];
            r[2].ud[0] = 1;
            word(call, r[3].uw[0] + 0x30) = r[2].uw[0];
            word(call, r[3].uw[0] + 0x18) = r[21].uw[0];
            r[4] = r[22];
            if (call.callGuest(8, 0x1d4590, 0x1d4730)) // CMainItemModel::GetFreeModelNo
                return;
        L1d4730:
            r[3].ud[0] = sx(r[2].uw[0] << 2);
            r[3].ud[0] = sx(r[3].uw[0] + r[22].uw[0]);
            word(call, r[3].uw[0] + 0x48) = 0;
            word(call, r[3].uw[0] + 0x88) = r[16].uw[0];
        }
        goto out;
    out:
        call.close(0xb0, saves);
    }
    DC_RESUMES(0x1d45e0, 0x1d4624, 0x1d4680, 0x1d4694, 0x1d46a8, 0x1d46b8, 0x1d46f0, 0x1d470c, 0x1d4730);

    // CMainItemModel::DeleteModel(int): it calls printf.
    DC_ROUTINE(0x1d4770, "DeleteModel__14CMainItemModelFi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1d47e8: goto L1d47e8;
        default: break;
        }
        call.open(0x40, saves);
        r[18] = r[4];
        r[17].ud[0] = sx(r[5].uw[0] << 2);
        r[6].ud[0] = sx(r[17].uw[0] + r[4].uw[0]);
        r[16].ud[0] = sx(r[6].uw[0] + 0x88);
        r[3].ud[0] = sx(word(call, r[6].uw[0] + 0x88));
        r[3].ud[0] = sx(r[3].uw[0] << 2);
        r[5].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[3].ud[0] = sx(word(call, r[5].uw[0] + 0x30));
        r[3].ud[0] = sx(r[3].uw[0] - 0x1);
        word(call, r[5].uw[0] + 0x30) = r[3].uw[0];
        r[3].ud[0] = sx(word(call, r[6].uw[0] + 0x88));
        r[3].ud[0] = sx(r[3].uw[0] << 2);
        r[4].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x30));
        if (sd(r[3].ud[0]) <= 0)
        {
            word(call, r[4].uw[0]) = 0;
            r[2].ud[0] = sx(word(call, r[16].uw[0]));
            r[2].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
            word(call, r[2].uw[0] + 0x30) = 0;
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x29ce88;
            if (call.callGuest(8, 0x104698, 0x1d47e8)) // printf
                return;
        }
    L1d47e8:
        r[4].ud[0] = sx(0xffffffff);
        r[3].ud[0] = sx(r[17].uw[0] + r[18].uw[0]);
        word(call, r[3].uw[0] + 0x48) = r[4].uw[0];
        word(call, r[16].uw[0]) = r[4].uw[0];
        goto out;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x1d4770, 0x1d47e8);

    // CMainItemModel::SetHandModel(int): it calls CMainItemModel::GetFreeModelNo, CFrame::SetPosition,
    // CFrame::SetRotation, printf.
    DC_ROUTINE(0x1d4820, "SetHandModel__14CMainItemModelFi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1d484c: goto L1d484c;
        case 0x1d48ac: goto L1d48ac;
        case 0x1d48c8: goto L1d48c8;
        case 0x1d4918: goto L1d4918;
        default: break;
        }
        call.open(0x60, saves);
        r[19] = r[4];
        r[18] = r[5];
        if (call.callGuest(8, 0x1d4590, 0x1d484c)) // CMainItemModel::GetFreeModelNo
            return;
    L1d484c:
        r[16] = r[2];
        r[2].ud[0] = sx(0xffffffff);
        if (r[16].ud[0] == r[2].ud[0])
        {
        }
        else
        {
            r[3].ud[0] = 1;
            r[17].ud[0] = sx(r[16].uw[0] << 2);
            r[2].ud[0] = sx(r[17].uw[0] + r[19].uw[0]);
            word(call, r[2].uw[0] + 0x48) = r[3].uw[0];
            f[13] = 0;
            f[14] = f[13];
            r[2].ud[0] = sx(r[16].uw[0] << 3);
            r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 1);
            r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 5);
            r[2].ud[0] = sx(r[19].uw[0] + r[2].uw[0]);
            r[20].ud[0] = sx(r[2].uw[0] + 0xd0);
            f[12] = f[13];
            r[4] = r[20];
            if (call.callGuest(8, 0x127e80, 0x1d48ac)) // CFrame::SetPosition
                return;
        L1d48ac:
            f[14] = 0;
            f[13] = f[14];
            r[4] = r[20];
            f[12] = gpWord(call, -0x7f38);
            if (call.callGuest(8, 0x128dc0, 0x1d48c8)) // CFrame::SetRotation
                return;
        L1d48c8:
            r[2].ud[0] = sx(r[18].uw[0] << 2);
            r[4].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
            r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x88));
            r[2].ud[0] = sx(r[17].uw[0] + r[19].uw[0]);
            word(call, r[2].uw[0] + 0x88) = r[3].uw[0];
            r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x88));
            r[2].ud[0] = sx(r[2].uw[0] << 2);
            r[3].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
            r[2].ud[0] = sx(word(call, r[3].uw[0] + 0x30));
            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
            word(call, r[3].uw[0] + 0x30) = r[2].uw[0];
            r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x88));
            r[2].ud[0] = sx(r[2].uw[0] << 2);
            r[3].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x29cea0;
            r[5] = r[16];
            r[6].ud[0] = sx(word(call, r[3].uw[0] + 0x30));
            if (call.callGuest(8, 0x104698, 0x1d4918)) // printf
                return;
        L1d4918:
            r[2] = r[16];
        }
        goto out;
    out:
        call.close(0x60, saves);
    }
    DC_RESUMES(0x1d4820, 0x1d484c, 0x1d48ac, 0x1d48c8, 0x1d4918);
}
