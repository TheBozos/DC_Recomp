// The town editor's thunder (rain and storm weathers): now and then a flash, the point light's colour pushed to
// white and faded back, and a thunderclap. Its counters left guest RAM for the native world (world.h: thunder...);
// these two routines are their only readers and writers. The light itself stays in guest RAM (0x1D19980: the
// colour before the first flash, 0x1D199C0: the colour now).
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
        constexpr uint32_t kRand = 0x1046f8, kSePlay = 0x15a6b0, kGetPLight = 0x12dcb0, kSetPLight = 0x12dc20;
        constexpr uint32_t kBefore = 0x1d19980, kLight = 0x1d199c0; // two rows of three colour words each

        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
    }

    // void EdInitThunderEffect(): no flash, none yet, the first in 60 frames.
    DC_ROUTINE(0x172350, "EdInitThunderEffect__Fv", leaf, none)
    {
        World &w = world();
        w.thunderFlash = 0;
        call.ctx->r[3].ud[0] = 0x3c;
        w.thunderWait = 0x3c;
        w.thunderSeen = 0;
    }

    // void EdThunderEffect(int weather, CEditGround *ground): for weathers 24, 40 and 50, with the ground's sky frame
    // ("0x29A298"): the light read (and kept the first time), then either a flash going on (the sky's state 1), or
    // when the wait is over a new one (the light made white, a clap of SE 67..72, SE 74 the first time, the next in
    // 10..209 frames; state 2). The counters run down and the light fades back by 6 a frame, to no less than it was.
    DC_ROUTINE(0x172370, "EdThunderEffect__FiP11CEditGround", calls, none)
    {
        auto &r = call.ctx->r;
        auto &fu = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1723c8: goto searched;
        case 0x1723f8: goto kept;
        case 0x172408: goto read;
        case 0x172448: goto whiteRow;
        case 0x172454: goto white;
        case 0x17249c: goto clap;
        case 0x1724c4: goto clapped;
        case 0x1724e4: goto first;
        case 0x1724f4: goto waited;
        case 0x17253c: goto fadeRow;
        case 0x172548: goto fade;
        case 0x1725d0: goto done;
        default: break;
        }
        call.open(0xa0, saves);
        r[3].ud[0] = 0x28;
        if (r[4].ud[0] != r[3].ud[0])
        {
            r[3].ud[0] = 0x32;
            if (r[4].ud[0] != r[3].ud[0])
            {
                r[3].ud[0] = 0x18;
                if (r[4].ud[0] != r[3].ud[0])
                    goto done;
            }
        }
        r[1].ud[0] = sx(r[5].uw[0] + 0x10000u);
        r[16].ud[0] = sx(DC_MEMBER(CEditGround, moreParts[1].frames[0], call.ram, r[1].uw[0] + 0x6290)); // the ground's frame
        if (r[16].ud[0] != 0)
        {
            r[4] = r[16];
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = sx(0x29a298);
            if (call.callGuest(8, 0x128700, 0x1723c8)) // CFrame::SearchFrame
                return;
        searched:
            r[16] = r[2];
        }
        if (r[16].ud[0] != 0)
        {
            r[2].ud[0] = sx(static_cast<uint32_t>(w.thunderSeen));
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = 0x1d20000;
                r[4].ud[0] = sx(kBefore);
                r[2].ud[0] = 0x1d20000;
                r[5].ud[0] = sx(kLight);
                if (call.callGuest(8, kGetPLight, 0x1723f8))
                    return;
            }
        kept:
            r[4].ud[0] = sx(call.sp() + 0x60);
            r[5].ud[0] = sx(call.sp() + 0x20);
            if (call.callGuest(8, kGetPLight, 0x172408))
                return;
        read:
            r[2].ud[0] = sx(static_cast<uint32_t>(w.thunderFlash));
            if (sd(r[2].ud[0]) > 0)
            {
                r[2].ud[0] = 1;
                *Ptr<uint16_t>{call.ram, r[16].uw[0] + 0xb0} = 1;
            }
            else
            {
                w.thunderFlash = 0;
                r[2].ud[0] = sx(static_cast<uint32_t>(w.thunderWait));
                if (r[2].ud[0] == 0)
                {
                    r[2].ud[0] = 4;
                    w.thunderFlash = 4;
                    r[5] = r[0];
                    // The light made white: 255 in each of its two rows' three words.
                    goto whiteRows;
                    for (;;)
                    {
                    white:
                        r[4].ud[0] = 0x437f0000;
                        r[2].ud[0] = 0x1d20000;
                        r[2].ud[0] = sx(kLight);
                        r[3].ud[0] = sx(r[2].uw[0] + (r[5].uw[0] << 4));
                        r[2].ud[0] = sx((r[6].uw[0] << 2) + r[3].uw[0]);
                        word(call, r[2].uw[0]) = r[4].uw[0];
                        r[6].ud[0] = sx(r[6].uw[0] + 1);
                    whiteCells:
                        r[2].ud[0] = sd(r[6].ud[0]) < 3 ? 1 : 0;
                        if (r[2].ud[0] == 0)
                            break;
                        if (call.checkpoint(32, 0x172454))
                            return;
                    }
                    r[5].ud[0] = sx(r[5].uw[0] + 1);
                whiteRows:
                    r[2].ud[0] = sd(r[5].ud[0]) < 2 ? 1 : 0;
                    if (r[2].ud[0] != 0)
                    {
                        if (call.checkpoint(32, 0x172448))
                            return;
                    whiteRow:
                        r[6] = r[0];
                        goto whiteCells;
                    }
                    if (call.callGuest(8, kRand, 0x17249c))
                        return;
                clap:
                    r[3].ud[0] = 6;
                    bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
                    r[2].ud[0] = call.ctx->hi;
                    r[4].ud[0] = sx(r[2].uw[0] + 0x43);
                    r[5].ud[0] = sx(0xffffffffu);
                    r[6] = r[0];
                    if (call.callGuest(8, kSePlay, 0x1724c4))
                        return;
                clapped:
                    r[2].ud[0] = sx(static_cast<uint32_t>(w.thunderSeen));
                    if (r[2].ud[0] == 0)
                    {
                        r[4].ud[0] = 0x4a;
                        r[5].ud[0] = sx(0xffffffffu);
                        r[6] = r[0];
                        if (call.callGuest(8, kSePlay, 0x1724e4))
                            return;
                    first:
                        r[2].ud[0] = 1;
                        w.thunderSeen = 1;
                    }
                    if (call.callGuest(8, kRand, 0x1724f4))
                        return;
                waited:
                    r[3].ud[0] = 0xc8;
                    bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
                    r[2].ud[0] = call.ctx->hi;
                    r[2].ud[0] = sx(r[2].uw[0] + 0xa);
                    w.thunderWait = static_cast<int32_t>(r[2].uw[0]);
                }
                r[2].ud[0] = 2;
                *Ptr<uint16_t>{call.ram, r[16].uw[0] + 0xb0} = 2;
            }
            w.thunderFlash = static_cast<int32_t>(static_cast<uint32_t>(w.thunderFlash) - 1);
            r[2].ud[0] = sx(static_cast<uint32_t>(w.thunderWait) - 1);
            w.thunderWait = static_cast<int32_t>(r[2].uw[0]);
            r[3] = r[0];
            // The fade: each colour word down by 6, but not below the light read this frame (sp + 0x20).
            goto fadeRows;
            for (;;)
            {
            fade:
                r[6].ud[0] = sx(r[3].uw[0] << 4);
                r[2].ud[0] = 0x1d20000;
                r[2].ud[0] = sx(kLight);
                r[5].ud[0] = sx(r[4].uw[0] << 2);
                r[7].ud[0] = sx(r[5].uw[0] + (r[2].uw[0] + r[6].uw[0]));
                fu[1] = word(call, r[7].uw[0]);
                r[2].ud[0] = 0x40c00000;
                fu[0] = 0x40c00000;
                fu[0] = bozo::fsub(call.ctx, fu[1], fu[0]);
                word(call, r[7].uw[0]) = fu[0];
                r[2].ud[0] = sx(r[5].uw[0] + (r[6].uw[0] + call.sp()));
                fu[1] = word(call, r[2].uw[0] + 0x20);
                fu[0] = word(call, r[7].uw[0]);
                bozo::fcompare(call.ctx, bozo::ps2f::lt(fu[0], fu[1]));
                if (bozo::fcond(call.ctx))
                    word(call, r[7].uw[0]) = fu[1];
                r[4].ud[0] = sx(r[4].uw[0] + 1);
            fadeCells:
                r[2].ud[0] = sd(r[4].ud[0]) < 3 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x172548))
                    return;
            }
            r[3].ud[0] = sx(r[3].uw[0] + 1);
        fadeRows:
            r[2].ud[0] = sd(r[3].ud[0]) < 2 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x17253c))
                    return;
            fadeRow:
                r[4] = r[0];
                goto fadeCells;
            }
            r[4].ud[0] = sx(call.sp() + 0x60);
            r[2].ud[0] = 0x1d20000;
            r[5].ud[0] = sx(kLight);
            if (call.callGuest(8, kSetPLight, 0x1725d0))
                return;
        }
    done:
        call.close(0xa0, saves);
    }
    DC_RESUMES(0x172370, 0x1723c8, 0x1723f8, 0x172408, 0x172448, 0x172454, 0x17249c, 0x1724c4, 0x1724e4, 0x1724f4,
               0x17253c, 0x172548, 0x1725d0);

    // init_sound_src(): a leaf (no calls).
    DC_ROUTINE(0x171630, "init_sound_src__Fv", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x17163c: goto L17163c;
        default: break;
        }
        r[5] = {};
        goto L171670;
        for (;;)
        {
        L17163c:
            r[4].ud[0] = sx(0xffffffff);
            r[6].ud[0] = sx(((r[5].uw[0] << 4) + r[5].uw[0]) << 3);
            r[3].ud[0] = 0x1d20000;
            r[3].ud[0] = sx(0x1d19720u + r[6].uw[0]);
            DC_MEMBER(SoundSrc, sound, call.ram, r[3].uw[0]) = r[4].uw[0];
            r[3].ud[0] = 0x1d20000;
            r[3].ud[0] = sx(0x1d19724u + r[6].uw[0]);
            DC_MEMBER(SoundSrc, count, call.ram, r[3].uw[0]) = 0;
            r[5].ud[0] = sx(r[5].uw[0] + 0x1);
        L171670:
            r[3].ud[0] = sd(r[5].ud[0]) < 4 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x17163c))
                return;
        }
        return;
    }
    DC_RESUMES(0x171630, 0x17163c);

    // get_sound_src(int): a leaf (no calls).
    DC_ROUTINE(0x171690, "get_sound_src__Fi", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x17169c: goto L17169c;
        case 0x1716e4: goto L1716e4;
        default: break;
        }
        r[5] = {};
        goto L1716cc;
    L17169c:
        r[2].ud[0] = 0x1d20000;
        r[2].ud[0] = sx(0x1d19720u + (((r[5].uw[0] << 4) + r[5].uw[0]) << 3));
        r[3].ud[0] = sx(DC_MEMBER(SoundSrc, sound, call.ram, r[2].uw[0]));
        if (r[4].ud[0] == r[3].ud[0])
        {
        }
        else
        {
            r[5].ud[0] = sx(r[5].uw[0] + 0x1);
        L1716cc:
            r[2].ud[0] = sd(r[5].ud[0]) < 4 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x17169c))
                    return;
                goto L17169c;
            }
            r[5] = {};
            goto L171714;
            for (;;)
            {
            L1716e4:
                r[2].ud[0] = 0x1d20000;
                r[2].ud[0] = sx(0x1d19720u + (((r[5].uw[0] << 4) + r[5].uw[0]) << 3));
                r[3].ud[0] = sx(DC_MEMBER(SoundSrc, sound, call.ram, r[2].uw[0]));
                if (sd(r[3].ud[0]) < 0)
                {
                    goto L171724;
                }
                r[5].ud[0] = sx(r[5].uw[0] + 0x1);
            L171714:
                r[2].ud[0] = sd(r[5].ud[0]) < 4 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1716e4))
                    return;
            }
            r[2] = {};
        }
    L171724:
        return;
    }
    DC_RESUMES(0x171690, 0x17169c, 0x1716e4);

    // check_se_play(int): a leaf (no calls).
    DC_ROUTINE(0x171730, "check_se_play__Fi", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x171750: goto L171750;
        case 0x1717a4: goto L1717a4;
        default: break;
        }
        if (sd(r[4].ud[0]) < 0)
        {
            r[2] = {};
        }
        else
        {
            r[3] = {};
            goto L17178c;
            for (;;)
            {
            L171750:
                r[5].ud[0] = sx(r[3].uw[0] << 2);
                r[2].ud[0] = 0x1d20000;
                r[2].ud[0] = sx(0x1d19940u + r[5].uw[0]);
                r[2].ud[0] = sx(DC_ELEMENT(EdSePlay, seNo, call.ram, r[2].uw[0]));
                if (r[4].ud[0] == r[2].ud[0])
                {
                    r[2].ud[0] = 1;
                    r[3].ud[0] = 0x1d20000;
                    r[3].ud[0] = sx(0x1d19950u + r[5].uw[0]);
                    DC_ELEMENT(EdSePlay, seen, call.ram, r[3].uw[0]) = r[2].uw[0];
                    goto L1717f8;
                }
                r[3].ud[0] = sx(r[3].uw[0] + 0x1);
            L17178c:
                r[2].ud[0] = sd(r[3].ud[0]) < 4 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x171750))
                    return;
            }
            r[3] = {};
            goto L1717e8;
            for (;;)
            {
            L1717a4:
                r[6].ud[0] = sx(r[3].uw[0] << 2);
                r[2].ud[0] = 0x1d20000;
                r[5].ud[0] = sx(0x1d19940u + r[6].uw[0]);
                r[2].ud[0] = sx(DC_ELEMENT(EdSePlay, seNo, call.ram, r[5].uw[0]));
                if (sd(r[2].ud[0]) < 0)
                {
                    DC_ELEMENT(EdSePlay, seNo, call.ram, r[5].uw[0]) = r[4].uw[0];
                    r[3].ud[0] = 1;
                    r[2].ud[0] = 0x1d20000;
                    r[2].ud[0] = sx(0x1d19950u + r[6].uw[0]);
                    DC_ELEMENT(EdSePlay, seen, call.ram, r[2].uw[0]) = r[3].uw[0];
                    r[2] = {};
                    goto L1717f8;
                }
                r[3].ud[0] = sx(r[3].uw[0] + 0x1);
            L1717e8:
                r[2].ud[0] = sd(r[3].ud[0]) < 4 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1717a4))
                    return;
            }
            r[2].ud[0] = sx(0xffffffff);
        }
    L1717f8:
        return;
    }
    DC_RESUMES(0x171730, 0x171750, 0x1717a4);

    // EdInitSoundSrc(): it calls init_sound_src.
    DC_ROUTINE(0x171800, "EdInitSoundSrc__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x171814: goto L171814;
        case 0x171854: goto L171854;
        default: break;
        }
        call.open(0x10, saves);
        r[5] = {};
        goto L171840;
        for (;;)
        {
        L171814:
            r[4].ud[0] = sx(0xffffffff);
            r[6].ud[0] = sx(r[5].uw[0] << 2);
            r[3].ud[0] = 0x1d20000;
            r[3].ud[0] = sx(0x1d19940u + r[6].uw[0]);
            DC_ELEMENT(EdSePlay, seNo, call.ram, r[3].uw[0]) = r[4].uw[0];
            r[3].ud[0] = 0x1d20000;
            r[3].ud[0] = sx(0x1d19950u + r[6].uw[0]);
            DC_ELEMENT(EdSePlay, seen, call.ram, r[3].uw[0]) = 0;
            r[5].ud[0] = sx(r[5].uw[0] + 0x1);
        L171840:
            r[3].ud[0] = sd(r[5].ud[0]) < 4 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x171814))
                return;
        }
        if (call.callGuest(8, 0x171630, 0x171854)) // init_sound_src
            return;
    L171854:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x171800, 0x171814, 0x171854);

    // EdPlaySoundSrc(): it calls check_se_play, SndSePlay, SndSetSeVolf, SndSetSePanf, SndSeStop.
    DC_ROUTINE(0x171870, "EdPlaySoundSrc__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {18, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x171894: goto L171894;
        case 0x1718f4: goto L1718f4;
        case 0x171914: goto L171914;
        case 0x171924: goto L171924;
        case 0x171970: goto L171970;
        case 0x1719e8: goto L1719e8;
        case 0x171a3c: goto L171a3c;
        case 0x1718c4: goto L1718c4;
        case 0x171a98: goto L171a98;
        case 0x171a58: goto L171a58;
        default: break;
        }
        call.open(0x50, saves);
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[16] = {};
        goto L1718ac;
        for (;;)
        {
        L171894:
            r[4].ud[0] = sx(r[16].uw[0] << 2);
            r[3].ud[0] = 0x1d20000;
            r[3].ud[0] = sx(0x1d19950u + r[4].uw[0]);
            DC_ELEMENT(EdSePlay, seen, call.ram, r[3].uw[0]) = 0;
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1718ac:
            r[3].ud[0] = sd(r[16].ud[0]) < 4 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x171894))
                return;
        }
        r[16] = {};
        goto L171a40;
        for (;;)
        {
        L1718c4:
            r[18].ud[0] = sx(((r[16].uw[0] << 4) + r[16].uw[0]) << 3);
            r[3].ud[0] = 0x1d20000;
            r[3].ud[0] = sx(0x1d19720u + r[18].uw[0]);
            r[17].ud[0] = sx(DC_MEMBER(SoundSrc, sound, call.ram, r[3].uw[0]));
            if (sd(r[17].ud[0]) >= 0)
            {
                r[4] = r[17];
                if (call.callGuest(8, 0x171730, 0x1718f4)) // check_se_play
                    return;
            L1718f4:
                if (sd(r[2].ud[0]) >= 0)
                {
                    if (r[2].ud[0] == 0)
                    {
                        r[5] = {};
                        r[6] = {};
                        if (call.callGuest(8, 0x15a6b0, 0x171914)) // SndSePlay
                            return;
                    }
                L171914:
                    f[12] = 0;
                    r[4] = {};
                    goto L171944;
                    for (;;)
                    {
                    L171924:
                        r[2].ud[0] = 0x1d20000;
                        r[3].ud[0] = sx(0x1d19728u + r[18].uw[0]);
                        r[2].ud[0] = sx((r[4].uw[0] << 2) + r[3].uw[0]);
                        f[0] = DC_ELEMENT(SoundSrc, volumes, call.ram, r[2].uw[0]);
                        f[12] = bozo::fadd(call.ctx, f[12], f[0]);
                        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
                    L171944:
                        r[2].ud[0] = 0x1d20000;
                        r[2].ud[0] = sx(0x1d19724u + r[18].uw[0]);
                        r[6].ud[0] = sx(DC_MEMBER(SoundSrc, count, call.ram, r[2].uw[0]));
                        r[2].ud[0] = sd(r[4].ud[0]) < sd(r[6].ud[0]) ? 1 : 0;
                        if (r[2].ud[0] == 0)
                            break;
                        if (call.checkpoint(32, 0x171924))
                            return;
                    }
                    f[20] = 0;
                    r[4] = {};
                    goto L1719ac;
                    for (;;)
                    {
                    L171970:
                        r[5].ud[0] = sx(r[4].uw[0] << 2);
                        r[2].ud[0] = 0x1d20000;
                        r[2].ud[0] = sx(0x1d19768u + r[18].uw[0]);
                        r[3].ud[0] = sx(r[5].uw[0] + r[2].uw[0]);
                        r[2].ud[0] = 0x1d20000;
                        r[2].ud[0] = sx(0x1d19728u + r[18].uw[0]);
                        r[2].ud[0] = sx(r[5].uw[0] + r[2].uw[0]);
                        f[1] = DC_ELEMENT(SoundSrc, pans, call.ram, r[3].uw[0]);
                        f[0] = bozo::fdiv(call.ctx, bozo::fmul(call.ctx, f[1], DC_ELEMENT(SoundSrc, volumes, call.ram, r[2].uw[0])), f[12]);
                        f[20] = bozo::fadd(call.ctx, f[20], f[0]);
                        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
                    L1719ac:
                        r[2].ud[0] = sd(r[4].ud[0]) < sd(r[6].ud[0]) ? 1 : 0;
                        if (r[2].ud[0] == 0)
                            break;
                        if (call.checkpoint(32, 0x171970))
                            return;
                    }
                    r[2].ud[0] = 0x3f800000;
                    f[0] = r[2].uw[0];
                    {
                        const bool c = bozo::ps2f::le(f[12], f[0]);
                        call.leaveCondition(c);
                        if (c)
                            goto L1719d8;
                    }
                    f[12] = f[0];
                L1719d8:
                    r[4] = r[17];
                    r[5] = {};
                    if (call.callGuest(8, 0x15aab0, 0x1719e8)) // SndSetSeVolf
                        return;
                L1719e8:
                    r[2].ud[0] = 0x3f800000;
                    f[0] = r[2].uw[0];
                    {
                        const bool c = bozo::ps2f::le(f[20], f[0]);
                        call.leaveCondition(c);
                        if (c)
                            goto L171a08;
                    }
                    f[20] = f[0];
                L171a08:
                    r[2].ud[0] = 0xffffffffbf800000ull;
                    f[0] = r[2].uw[0];
                    {
                        const bool c = bozo::ps2f::lt(f[20], f[0]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L171a28;
                    }
                    f[20] = f[0];
                L171a28:
                    r[4] = r[17];
                    f[12] = f[20];
                    r[5] = {};
                    if (call.callGuest(8, 0x15ab10, 0x171a3c)) // SndSetSePanf
                        return;
                }
            }
        L171a3c:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L171a40:
            r[3].ud[0] = sd(r[16].ud[0]) < 4 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1718c4))
                return;
        }
        r[16] = {};
        goto L171aa4;
        for (;;)
        {
        L171a58:
            r[4].ud[0] = sx(r[16].uw[0] << 2);
            r[3].ud[0] = 0x1d20000;
            r[3].ud[0] = sx(0x1d19950u + r[4].uw[0]);
            r[3].ud[0] = sx(DC_ELEMENT(EdSePlay, seen, call.ram, r[3].uw[0]));
            if (r[3].ud[0] == 0)
            {
                r[3].ud[0] = 0x1d20000;
                r[3].ud[0] = 0x1d19940;
                r[17].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                r[4].ud[0] = sx(DC_ELEMENT(EdSePlay, seNo, call.ram, r[17].uw[0]));
                if (sd(r[4].ud[0]) >= 0)
                {
                    r[5] = {};
                    if (call.callGuest(8, 0x15a8b0, 0x171a98)) // SndSeStop
                        return;
                L171a98:
                    r[3].ud[0] = sx(0xffffffff);
                    DC_ELEMENT(EdSePlay, seNo, call.ram, r[17].uw[0]) = r[3].uw[0];
                }
            }
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L171aa4:
            r[3].ud[0] = sd(r[16].ud[0]) < 4 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x171a58))
                return;
        }
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0x50, saves);
    }
    DC_RESUMES(0x171870, 0x171894, 0x1718f4, 0x171914, 0x171924, 0x171970, 0x1719e8, 0x171a3c, 0x1718c4, 0x171a98,
               0x171a58);

    // EdStopSoundSrc(): it calls SndSeStop.
    DC_ROUTINE(0x171ad0, "EdStopSoundSrc__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x171b14: goto L171b14;
        case 0x171aec: goto L171aec;
        case 0x171b3c: goto L171b3c;
        case 0x171b4c: goto L171b4c;
        default: break;
        }
        call.open(0x30, saves);
        r[16] = {};
        goto L171b20;
        for (;;)
        {
        L171aec:
            r[3].ud[0] = sx(r[16].uw[0] << 2);
            r[2].ud[0] = 0x1d20000;
            r[2].ud[0] = 0x1d19940;
            r[17].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[4].ud[0] = sx(DC_ELEMENT(EdSePlay, seNo, call.ram, r[17].uw[0]));
            if (sd(r[4].ud[0]) >= 0)
            {
                r[5] = {};
                if (call.callGuest(8, 0x15a8b0, 0x171b14)) // SndSeStop
                    return;
            L171b14:
                r[2].ud[0] = sx(0xffffffff);
                DC_ELEMENT(EdSePlay, seNo, call.ram, r[17].uw[0]) = r[2].uw[0];
            }
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L171b20:
            r[2].ud[0] = sd(r[16].ud[0]) < 4 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x171aec))
                return;
        }
        r[4].ud[0] = 0x36;
        r[5] = {};
        if (call.callGuest(8, 0x15a8b0, 0x171b3c)) // SndSeStop
            return;
    L171b3c:
        r[4].ud[0] = 0x34;
        r[5] = {};
        if (call.callGuest(8, 0x15a8b0, 0x171b4c)) // SndSeStop
            return;
    L171b4c:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x171ad0, 0x171b14, 0x171aec, 0x171b3c, 0x171b4c);

    // GetDistLine(float *, float *, float *, float *): it calls sceVu0SubVector, DistVector, sceVu0InnerProduct,
    // sceVu0CopyVector, sceVu0ScaleVector, sceVu0AddVector.
    DC_ROUTINE(0x171b70, "GetDistLine__FPfPfPfPf", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {19, 0x40}, {18, 0x30}, {17, 0x20},
                                                                    {16, 0x10}};
        switch (call.from)
        {
        case 0x171bb0: goto L171bb0;
        case 0x171bc4: goto L171bc4;
        case 0x171bd8: goto L171bd8;
        case 0x171be4: goto L171be4;
        case 0x171bfc: goto L171bfc;
        case 0x171c48: goto L171c48;
        case 0x171c5c: goto L171c5c;
        case 0x171c80: goto L171c80;
        case 0x171c9c: goto L171c9c;
        case 0x171cb8: goto L171cb8;
        case 0x171ccc: goto L171ccc;
        case 0x171ce0: goto L171ce0;
        case 0x171cec: goto L171cec;
        default: break;
        }
        call.open(0xa0, saves);
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[19] = r[4];
        r[18] = r[5];
        r[17] = r[6];
        r[16] = r[7];
        r[4].ud[0] = sx(call.sp() + 0x60);
        r[6] = r[19];
        if (call.callGuest(8, 0x1217b8, 0x171bb0)) // sceVu0SubVector
            return;
    L171bb0:
        r[4].ud[0] = sx(call.sp() + 0x70);
        r[5] = r[17];
        r[6] = r[19];
        if (call.callGuest(8, 0x1217b8, 0x171bc4)) // sceVu0SubVector
            return;
    L171bc4:
        r[4].ud[0] = sx(call.sp() + 0x90);
        r[5].ud[0] = sx(call.sp() + 0x70);
        r[6].ud[0] = sx(call.sp() + 0x60);
        if (call.callGuest(8, 0x1217b8, 0x171bd8)) // sceVu0SubVector
            return;
    L171bd8:
        r[4].ud[0] = sx(call.sp() + 0x90);
        if (call.callGuest(8, 0x123560, 0x171be4)) // DistVector
            return;
    L171be4:
        f[20] = f[0];
        f[20] = bozo::fmul(call.ctx, f[20], f[20]);
        r[4].ud[0] = sx(call.sp() + 0x60);
        r[5].ud[0] = sx(call.sp() + 0x90);
        if (call.callGuest(8, 0x121620, 0x171bfc)) // sceVu0InnerProduct
            return;
    L171bfc:
        f[12] = bozo::fdiv(call.ctx, f[0] ^ 0x80000000, f[20]);
        f[0] = 0;
        {
            const bool c = bozo::ps2f::lt(f[12], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L171c38;
        }
        r[2].ud[0] = 0x3f800000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::le(f[12], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L171ca8;
        }
    L171c38:
        r[4] = r[19];
        r[5] = r[18];
        if (call.callGuest(8, 0x123590, 0x171c48)) // DistVector
            return;
    L171c48:
        f[20] = f[0];
        r[4] = r[19];
        r[5] = r[17];
        if (call.callGuest(8, 0x123590, 0x171c5c)) // DistVector
            return;
    L171c5c:
        f[21] = f[0];
        {
            const bool c = bozo::ps2f::lt(f[20], f[21]);
            call.leaveCondition(c);
            if (!c)
                goto L171c8c;
        }
        r[4] = r[16];
        r[5] = r[18];
        if (call.callGuest(8, 0x121830, 0x171c80)) // sceVu0CopyVector
            return;
    L171c80:
        f[0] = f[20];
        goto L171cec;
    L171c8c:
        r[4] = r[16];
        r[5] = r[17];
        if (call.callGuest(8, 0x121830, 0x171c9c)) // sceVu0CopyVector
            return;
    L171c9c:
        f[0] = f[21];
        goto L171cec;
    L171ca8:
        r[4].ud[0] = sx(call.sp() + 0x80);
        r[5].ud[0] = sx(call.sp() + 0x90);
        if (call.callGuest(8, 0x1217e8, 0x171cb8)) // sceVu0ScaleVector
            return;
    L171cb8:
        r[4].ud[0] = sx(call.sp() + 0x80);
        r[5].ud[0] = sx(call.sp() + 0x60);
        r[6] = r[4];
        if (call.callGuest(8, 0x1217a0, 0x171ccc)) // sceVu0AddVector
            return;
    L171ccc:
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x80);
        r[6] = r[19];
        if (call.callGuest(8, 0x1217a0, 0x171ce0)) // sceVu0AddVector
            return;
    L171ce0:
        r[4].ud[0] = sx(call.sp() + 0x80);
        if (call.callGuest(8, 0x123560, 0x171cec)) // DistVector
            return;
    L171cec:
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0xa0, saves);
    }
    DC_RESUMES(0x171b70, 0x171bb0, 0x171bc4, 0x171bd8, 0x171be4, 0x171bfc, 0x171c48, 0x171c5c, 0x171c80, 0x171c9c,
               0x171cb8, 0x171ccc, 0x171ce0, 0x171cec);

    // EdSetSoundSrcVol(float, CMapParts **, int, float *, float *): it calls SndSetCamera, init_sound_src,
    // CMapParts::GetPosition, CFrame::SetPosition, CFrame::SetRotation, CheckEditEffect, CFrame::GetWorldPosition,
    // sceVu0CopyVector and others.
    DC_ROUTINE(0x171d20, "EdSetSoundSrcVol__FfPP9CMapPartsiPfPf", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {23, 0x80}, {22, 0x70}, {21, 0x60},
                                                                    {20, 0x50}, {19, 0x40}, {18, 0x30}, {17, 0x20},
                                                                    {16, 0x10}};
        switch (call.from)
        {
        case 0x171d78: goto L171d78;
        case 0x171d80: goto L171d80;
        case 0x171db8: goto L171db8;
        case 0x171dc8: goto L171dc8;
        case 0x171de0: goto L171de0;
        case 0x171df8: goto L171df8;
        case 0x171e6c: goto L171e6c;
        case 0x171e88: goto L171e88;
        case 0x171ebc: goto L171ebc;
        case 0x171ecc: goto L171ecc;
        case 0x171ee4: goto L171ee4;
        case 0x171f00: goto L171f00;
        case 0x171f18: goto L171f18;
        case 0x171f68: goto L171f68;
        case 0x171f90: goto L171f90;
        case 0x171e04: goto L171e04;
        case 0x172008: goto L172008;
        case 0x172030: goto L172030;
        case 0x172060: goto L172060;
        case 0x171d8c: goto L171d8c;
        case 0x1720c0: goto L1720c0;
        default: break;
        }
        call.open(0x100, saves);
        DC_MEMBER(FloatSaves, f23, call.ram, call.sp() + 0xc) = f[23];
        DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x8) = f[22];
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        f[23] = f[12];
        r[18] = r[4];
        r[23] = r[5];
        r[17] = r[6];
        r[4] = r[17];
        r[5] = r[7];
        if (call.callGuest(8, 0x159740, 0x171d78)) // SndSetCamera
            return;
    L171d78:
        if (call.callGuest(8, 0x171630, 0x171d80)) // init_sound_src
            return;
    L171d80:
        r[19] = {};
        goto L1720ac;
        for (;;)
        {
        L171d8c:
            r[2].ud[0] = sx(r[19].uw[0] << 2);
            r[16].ud[0] = sx(r[18].uw[0] + r[2].uw[0]);
            r[4].ud[0] = sx(word(call, r[16].uw[0]));
            if (r[4].ud[0] != 0)
            {
                r[20].ud[0] = sx(DC_FIELD(CMapParts, frames[0], call.ram, r[4].uw[0]));
                if (r[20].ud[0] != 0)
                {
                    r[5].ud[0] = sx(call.sp() + 0xa0);
                    if (call.callGuest(8, 0x19a7b0, 0x171db8)) // CMapParts::GetPosition
                        return;
                L171db8:
                    r[4] = r[20];
                    r[5].ud[0] = sx(call.sp() + 0xa0);
                    if (call.callGuest(8, 0x127ee0, 0x171dc8)) // CFrame::SetPosition
                        return;
                L171dc8:
                    r[4].ud[0] = sx(word(call, r[16].uw[0]));
                    r[5].ud[0] = sx(call.sp() + 0xb0);
                    r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, getRotationPtr, call.ram, DC_FIELD(CMapParts, vtable, call.ram, r[4].uw[0]) + 0x58));
                    if (call.callGuest(8, r[25].uw[0], 0x171de0))
                        return;
                L171de0:
                    r[4] = r[20];
                    f[12] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0xb0);
                    f[13] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0xb4);
                    f[14] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0xb8);
                    if (call.callGuest(8, 0x128dc0, 0x171df8)) // CFrame::SetRotation
                        return;
                L171df8:
                    r[20] = {};
                    goto L171fd8;
                    for (;;)
                    {
                    L171e04:
                        r[3].ud[0] = sx(word(call, r[16].uw[0]));
                        r[2].ud[0] = sx((r[20].uw[0] << 2) + r[3].uw[0]);
                        r[21].ud[0] = sx(DC_ELEMENT(CMapParts, effects, call.ram, r[2].uw[0] + 0x238));
                        r[2].ud[0] = sx(DC_ELEMENT(CMapParts, effectUsed, call.ram, r[2].uw[0] + 0x1d8));
                        if (r[2].ud[0] != 0)
                        {
                            if (r[21].ud[0] != 0)
                            {
                                r[3].ud[0] = sx(DC_FIELD(EditEffectInfo, kind, call.ram, r[21].uw[0]));
                                r[2].ud[0] = 7;
                                if (r[3].ud[0] != r[2].ud[0])
                                {
                                    r[2].ud[0] = 1;
                                    if (r[3].ud[0] != r[2].ud[0])
                                    {
                                        r[2].ud[0] = 2;
                                        if (r[3].ud[0] != r[2].ud[0])
                                            goto L171fd4;
                                    }
                                }
                                r[2].ud[0] = sx(DC_FIELD(EditEffectInfo, frame, call.ram, r[21].uw[0]));
                                if (r[2].ud[0] != 0)
                                {
                                    r[4] = r[21];
                                    f[12] = f[23];
                                    if (call.callGuest(8, 0x166bb0, 0x171e6c)) // CheckEditEffect
                                        return;
                                L171e6c:
                                    if (r[2].ud[0] != 0)
                                    {
                                        r[4].ud[0] = sx(DC_FIELD(EditEffectInfo, frame, call.ram, r[21].uw[0]));
                                        r[5].ud[0] = sx(call.sp() + 0xc0);
                                        r[6].ud[0] = sx(r[21].uw[0] + 0x30);
                                        if (call.callGuest(8, 0x128d60, 0x171e88)) // CFrame::GetWorldPosition
                                            return;
                                    L171e88:
                                        f[1] = DC_FIELD(EditEffectInfo, scaleW, call.ram, r[21].uw[0]);
                                        r[2].ud[0] = 0x3f800000;
                                        f[0] = r[2].uw[0];
                                        {
                                            const bool c = bozo::ps2f::eq(f[0], f[1]);
                                            call.leaveCondition(c);
                                            if (!c)
                                                goto L171ef0;
                                        }
                                        r[4].ud[0] = sx(DC_FIELD(EditEffectInfo, frame, call.ram, r[21].uw[0]));
                                        r[5].ud[0] = sx(call.sp() + 0xd0);
                                        r[6].ud[0] = sx(r[21].uw[0] + 0x50);
                                        if (call.callGuest(8, 0x128d60, 0x171ebc)) // CFrame::GetWorldPosition
                                            return;
                                    L171ebc:
                                        r[4].ud[0] = sx(call.sp() + 0xe0);
                                        r[5].ud[0] = sx(call.sp() + 0xc0);
                                        if (call.callGuest(8, 0x121830, 0x171ecc)) // sceVu0CopyVector
                                            return;
                                    L171ecc:
                                        r[4] = r[17];
                                        r[5].ud[0] = sx(call.sp() + 0xe0);
                                        r[6].ud[0] = sx(call.sp() + 0xd0);
                                        r[7].ud[0] = sx(call.sp() + 0xc0);
                                        if (call.callGuest(8, 0x171b70, 0x171ee4)) // GetDistLine
                                            return;
                                    L171ee4:
                                        f[20] = f[0];
                                        goto L171f04;
                                    L171ef0:
                                        r[4] = r[17];
                                        r[5].ud[0] = sx(call.sp() + 0xc0);
                                        if (call.callGuest(8, 0x123590, 0x171f00)) // DistVector
                                            return;
                                    L171f00:
                                        f[20] = f[0];
                                    L171f04:
                                        f[21] = DC_FIELD(EditEffectInfo, soundFar, call.ram, r[21].uw[0]);
                                        f[22] = DC_FIELD(EditEffectInfo, soundNear, call.ram, r[21].uw[0]);
                                        f[12] = DC_FIELD(EditEffectInfo, word60, call.ram, r[21].uw[0]);
                                        if (call.callGuest(8, 0x1110b0, 0x171f18)) // fptosi
                                            return;
                                    L171f18:
                                        r[22] = r[2];
                                        r[3].ud[0] = sx(DC_FIELD(EditEffectInfo, kind, call.ram, r[21].uw[0]));
                                        r[2].ud[0] = 1;
                                        if (r[3].ud[0] != r[2].ud[0])
                                        {
                                            r[2].ud[0] = 2;
                                            if (r[3].ud[0] != r[2].ud[0])
                                                goto L171f4c;
                                        }
                                        r[22].ud[0] = 0x36;
                                        f[22] = 0x41a00000;
                                        r[2].ud[0] = 0x43160000;
                                        f[21] = r[2].uw[0];
                                    L171f4c:
                                        {
                                            const bool c = bozo::ps2f::le(f[20], f[21]);
                                            call.leaveCondition(c);
                                            if (!c)
                                                goto L171fd4;
                                        }
                                        r[4] = r[22];
                                        if (call.callGuest(8, 0x171690, 0x171f68)) // get_sound_src
                                            return;
                                    L171f68:
                                        r[21] = r[2];
                                        if (r[21].ud[0] != 0)
                                        {
                                            r[4].ud[0] = sx(call.sp() + 0xf0);
                                            r[5].ud[0] = sx(call.sp() + 0xf4);
                                            r[6].ud[0] = sx(call.sp() + 0xc0);
                                            f[12] = f[22];
                                            f[13] = f[21];
                                            if (call.callGuest(8, 0x15ac00, 0x171f90)) // SndGetVolPan
                                                return;
                                        L171f90:
                                            DC_FIELD(SoundSrc, sound, call.ram, r[21].uw[0]) = r[22].uw[0];
                                            r[2].ud[0] = sx(DC_FIELD(SoundSrc, count, call.ram, r[21].uw[0]));
                                            r[1].ud[0] = sd(r[2].ud[0]) < 16 ? 1 : 0;
                                            if (r[1].ud[0] != 0)
                                            {
                                                DC_ELEMENT(SoundSrc, volumes, call.ram, ((r[2].uw[0] << 2) + r[21].uw[0]) + 0x8) = DC_MEMBER(EdSetSoundSrcVolFrame, volume, call.ram, call.sp() + 0xf0);
                                                f[0] = DC_MEMBER(EdSetSoundSrcVolFrame, pan, call.ram, call.sp() + 0xf4);
                                                DC_ELEMENT(SoundSrc, pans, call.ram, ((DC_FIELD(SoundSrc, count, call.ram, r[21].uw[0]) << 2) + r[21].uw[0]) + 0x48) = f[0];
                                                r[2].ud[0] = sx(DC_FIELD(SoundSrc, count, call.ram, r[21].uw[0]) + 0x1);
                                                DC_FIELD(SoundSrc, count, call.ram, r[21].uw[0]) = r[2].uw[0];
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    L171fd4:
                        r[20].ud[0] = sx(r[20].uw[0] + 0x1);
                    L171fd8:
                        r[2].ud[0] = sd(r[20].ud[0]) < 24 ? 1 : 0;
                        if (r[2].ud[0] == 0)
                            break;
                        if (call.checkpoint(32, 0x171e04))
                            return;
                    }
                    r[3].ud[0] = sx(word(call, word(call, r[16].uw[0]) + 0x118));
                    r[2].ud[0] = 2;
                    if (r[3].ud[0] == r[2].ud[0])
                    {
                        r[4] = r[17];
                        r[5].ud[0] = sx(call.sp() + 0xa0);
                        if (call.callGuest(8, 0x123590, 0x172008)) // DistVector
                            return;
                    L172008:
                        r[2].ud[0] = 0x43960000;
                        f[1] = r[2].uw[0];
                        {
                            const bool c = bozo::ps2f::lt(f[0], f[1]);
                            call.leaveCondition(c);
                            if (!c)
                                goto L1720a8;
                        }
                        r[4].ud[0] = 0x34;
                        if (call.callGuest(8, 0x171690, 0x172030)) // get_sound_src
                            return;
                    L172030:
                        r[16] = r[2];
                        if (r[16].ud[0] != 0)
                        {
                            f[12] = 0x42c80000;
                            r[2].ud[0] = 0x43960000;
                            f[13] = r[2].uw[0];
                            r[4].ud[0] = sx(call.sp() + 0xf8);
                            r[5].ud[0] = sx(call.sp() + 0xfc);
                            r[6].ud[0] = sx(call.sp() + 0xa0);
                            if (call.callGuest(8, 0x15ac00, 0x172060)) // SndGetVolPan
                                return;
                        L172060:
                            DC_FIELD(SoundSrc, sound, call.ram, r[16].uw[0]) = 0x34;
                            r[2].ud[0] = sx(DC_FIELD(SoundSrc, count, call.ram, r[16].uw[0]));
                            r[1].ud[0] = sd(r[2].ud[0]) < 16 ? 1 : 0;
                            if (r[1].ud[0] != 0)
                            {
                                DC_ELEMENT(SoundSrc, volumes, call.ram, ((r[2].uw[0] << 2) + r[16].uw[0]) + 0x8) = DC_MEMBER(EdSetSoundSrcVolFrame, volume2, call.ram, call.sp() + 0xf8);
                                f[0] = DC_MEMBER(EdSetSoundSrcVolFrame, pan2, call.ram, call.sp() + 0xfc);
                                DC_ELEMENT(SoundSrc, pans, call.ram, ((DC_FIELD(SoundSrc, count, call.ram, r[16].uw[0]) << 2) + r[16].uw[0]) + 0x48) = f[0];
                                r[2].ud[0] = sx(DC_FIELD(SoundSrc, count, call.ram, r[16].uw[0]) + 0x1);
                                DC_FIELD(SoundSrc, count, call.ram, r[16].uw[0]) = r[2].uw[0];
                            }
                        }
                    }
                }
            }
        L1720a8:
            r[19].ud[0] = sx(r[19].uw[0] + 0x1);
        L1720ac:
            r[2].ud[0] = sd(r[19].ud[0]) < sd(r[23].ud[0]) ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x171d8c))
                return;
        }
        if (call.callGuest(8, 0x171870, 0x1720c0)) // EdPlaySoundSrc
            return;
    L1720c0:
        f[23] = DC_MEMBER(FloatSaves, f23, call.ram, call.sp() + 0xc);
        f[22] = DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x8);
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0x100, saves);
    }
    DC_RESUMES(0x171d20, 0x171d78, 0x171d80, 0x171db8, 0x171dc8, 0x171de0, 0x171df8, 0x171e6c, 0x171e88, 0x171ebc,
               0x171ecc, 0x171ee4, 0x171f00, 0x171f18, 0x171f68, 0x171f90, 0x171e04, 0x172008, 0x172030, 0x172060,
               0x171d8c, 0x1720c0);

    // EdDoorOpenSe(int, float *): it calls SndSePlay.
    DC_ROUTINE(0x172100, "EdDoorOpenSe__FiPf", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x172148: goto L172148;
        default: break;
        }
        call.open(0x10, saves);
        if (sd(r[4].ud[0]) < 0)
            goto L17211c;
        r[3].ud[0] = sd(r[4].ud[0]) < 8 ? 1 : 0;
        if (r[3].ud[0] == 0)
        {
        L17211c:
        }
        else
        {
            r[3].ud[0] = sx(r[4].uw[0] << 2);
            r[2].ud[0] = 0x260000;
            r[2].ud[0] = sx(0x266ef0u + r[3].uw[0]);
            r[4].ud[0] = sx(word(call, r[2].uw[0]));
            r[5].ud[0] = sx(0xffffffff);
            r[6] = {};
            if (call.callGuest(8, 0x15a6b0, 0x172148)) // SndSePlay
                return;
        }
    L172148:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x172100, 0x172148);

    // EdDoorCloseSe(int, float *): it calls SndSePlay.
    DC_ROUTINE(0x172160, "EdDoorCloseSe__FiPf", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1721a8: goto L1721a8;
        default: break;
        }
        call.open(0x10, saves);
        if (sd(r[4].ud[0]) < 0)
            goto L17217c;
        r[3].ud[0] = sd(r[4].ud[0]) < 8 ? 1 : 0;
        if (r[3].ud[0] == 0)
        {
        L17217c:
        }
        else
        {
            r[3].ud[0] = sx(r[4].uw[0] << 2);
            r[2].ud[0] = 0x260000;
            r[2].ud[0] = sx(0x266f10u + r[3].uw[0]);
            r[4].ud[0] = sx(word(call, r[2].uw[0]));
            r[5].ud[0] = sx(0xffffffff);
            r[6] = {};
            if (call.callGuest(8, 0x15a6b0, 0x1721a8)) // SndSePlay
                return;
        }
    L1721a8:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x172160, 0x1721a8);

    // EdGetDoorMotion(int, int): a leaf (no calls).
    DC_ROUTINE(0x1721c0, "EdGetDoorMotion__Fii", leaf, v0)
    {
        auto &r = call.ctx->r;
        if (sd(r[4].ud[0]) >= 0)
        {
            r[2].ud[0] = sd(r[4].ud[0]) < 8 ? 1 : 0;
            if (r[2].ud[0] != 0)
                goto L1721e0;
        }
        r[2] = {};
        goto L172204;
    L1721e0:
        r[2].ud[0] = 0x260000;
        r[3].ud[0] = sx(0x266f30u + (r[4].uw[0] << 3));
        r[2].ud[0] = 0 < r[5].ud[0] ? 1 : 0;
        r[2].ud[0] = sx(word(call, (r[2].uw[0] << 2) + r[3].uw[0]));
    L172204:
        return;
    }

    // EdSetDOFLevel(int): it calls ConvertTime.
    DC_ROUTINE(0x172210, "EdSetDOFLevel__Fi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x172234: goto L172234;
        case 0x17224c: goto L17224c;
        default: break;
        }
        call.open(0x10, saves);
        r[1].ud[0] = 0x1d20000;
        dof(call.ram).level = r[4].uw[0];
        if (r[4].ud[0] == 0)
        {
            f[12] = 0;
            if (call.callGuest(8, 0x1740f0, 0x172234)) // ConvertTime
                return;
        L172234:
            r[1].ud[0] = 0x1d20000;
            dof(call.ram).word00 = f[0];
            r[2].ud[0] = 0x41c00000;
            f[12] = r[2].uw[0];
            if (call.callGuest(8, 0x1740f0, 0x17224c)) // ConvertTime
                return;
        L17224c:
            r[1].ud[0] = 0x1d20000;
            dof(call.ram).word04 = f[0];
            r[1].ud[0] = 0x1d20000;
            dof(call.ram).rangeNear = 0x43c80000;
            r[1].ud[0] = 0x1d20000;
            dof(call.ram).rangeFar = 0x447a0000;
            r[1].ud[0] = 0x1d20000;
            dof(call.ram).level = 2;
            r[3].ud[0] = 0x40;
            r[1].ud[0] = 0x1d20000;
            dof(call.ram).alpha = r[3].uw[0];
            r[1].ud[0] = 0x1d20000;
            dof(call.ram).word18 = 0;
        }
        call.close(0x10, saves);
    }
    DC_RESUMES(0x172210, 0x172234, 0x17224c);

    // EdSetDOF(DEPTH_OF_FIELD_INFO *): it calls EdSetDOFLevel.
    DC_ROUTINE(0x1722a0, "EdSetDOF__FP19DEPTH_OF_FIELD_INFO", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1722b8: goto L1722b8;
        case 0x1722e0: goto L1722e0;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = 0x1d20000;
        r[5].ud[0] = 0x1d19960;
        r[3].ud[0] = 7;
        r[6] = r[4];
        for (;;)
        {
        L1722b8:
            r[2].ud[0] = sx(word(call, r[6].uw[0]));
            r[6].ud[0] = sx(r[6].uw[0] + 0x4);
            r[3].ud[0] = sx(r[3].uw[0] - 0x1);
            word(call, r[5].uw[0]) = r[2].uw[0];
            r[5].ud[0] = sx(r[5].uw[0] + 0x4);
            if (sd(r[3].ud[0]) <= 0)
                break;
            if (call.checkpoint(32, 0x1722b8))
                return;
        }
        r[4].ud[0] = sx(word(call, r[4].uw[0] + 0x10));
        if (call.callGuest(8, 0x172210, 0x1722e0)) // EdSetDOFLevel
            return;
    L1722e0:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1722a0, 0x1722b8, 0x1722e0);

    // EdDrawDOF(int): it calls DepthOfField.
    DC_ROUTINE(0x1722f0, "EdDrawDOF__Fi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x172338: goto L172338;
        default: break;
        }
        call.open(0x10, saves);
        r[1].ud[0] = 0x1d20000;
        r[5].ud[0] = sx(dof(call.ram).level);
        if (sd(r[5].ud[0]) >= 0)
        {
            r[1].ud[0] = sd(r[4].ud[0]) < sd(r[5].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[5] = r[4];
            }
            r[2].ud[0] = 0x1d20000;
            r[4].ud[0] = 0x1d19968;
            r[1].ud[0] = 0x1d20000;
            r[6].ud[0] = sx(dof(call.ram).alpha);
            r[1].ud[0] = 0x1d20000;
            r[7].ud[0] = sx(dof(call.ram).word18);
            if (call.callGuest(8, 0x1652c0, 0x172338)) // DepthOfField
                return;
        }
    L172338:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1722f0, 0x172338);
}
