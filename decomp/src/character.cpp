// CCharacter (0x1390b0..): accessors.
#include "dc/decomp/ps2float.h"
#include "dc/decomp/routine.h"

#include "vector.h"

#include <cstdint>
#include <initializer_list>

namespace dc::game
{
    using namespace decomp;

    // void CCharacter::GetPosition(float *out): + 0x10, as sceVu0CopyVector.
    DC_ROUTINE(0x1390b0, "GetPosition__10CCharacterFPf", calls, none)
    {
        if (call.from == 0x1390cc)
            return call.close(0x10, {{31, 0}});
        const uint32_t self = call.arg(0), out = call.arg(1);
        call.open(0x10, {{31, 0}});
        call.leaveCopy(2, 4), call.leaveCopy(4, 5);
        call.leave(5, self + 0x10);
        if (call.callSite(8, 0x121830, 0x1390cc))
            return;
        copyVector(call, out, self + 0x10);
        call.close(0x10, {{31, 0}});
    }
    DC_RESUMES(0x1390b0, 0x1390cc);

    // void CCharacter::TextureAnime(int frame): the texture animation at + 0xDC (guest code).
    DC_ROUTINE(0x138050, "TextureAnime__10CCharacterFi", calls, none)
    {
        if (call.from != 0x138064)
        {
            call.open(0x10, {{31, 0}});
            call.leave(4, call.arg(0) + 0xdc);
            if (call.callGuest(8, 0x167170, 0x138064))
                return;
        }
        call.close(0x10, {{31, 0}});
    }
    DC_RESUMES(0x138050, 0x138064);

    // bool CNPCharacter::CheckDraw(): drawn when it is on (+ 0x146C) and shown (+ 0xBC) and its fade (+ 0xCEC) is
    // above 0. v0 cleared whole when not (f0 0 and f1 the fade, FCR31.C the compare, once it gets there).
    DC_ROUTINE(0x156670, "CheckDraw__12CNPCharacterFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        const uint32_t self = call.arg(0);
        for (uint32_t o : {0x146cu, 0xbcu})
        {
            const uint32_t v = *Ptr<uint32_t>{call.ram, self + o};
            call.leave(2, v);
            if (v == 0)
            {
                r[2] = {};
                return;
            }
        }
        const uint32_t fade = *Ptr<uint32_t>{call.ram, self + 0xcec};
        call.leaveFBits(1, fade);
        call.leaveFBits(0, 0);
        const bool atMost = ps2::lessEqual(ps2::value(fade), 0.0f);
        call.leaveCondition(atMost);
        if (atMost)
            r[2] = {};
        else
            call.ret(1);
    }

    // void CNPCharacter::ShadowStep(): CCharacter's (guest code) when it is on (+ 0x146C), shown (+ 0xBC) and has a
    // shadow (+ 0x1474). v1 the last flag read.
    DC_ROUTINE(0x1560f0, "ShadowStep__12CNPCharacterFv", calls, none)
    {
        if (call.from != 0x15612c)
        {
            const uint32_t self = call.arg(0);
            call.open(0x10, {{31, 0}});
            bool all = true;
            for (uint32_t o : {0x146cu, 0xbcu, 0x1474u})
            {
                const uint32_t v = *Ptr<uint32_t>{call.ram, self + o};
                call.leave(3, v);
                if (v == 0)
                {
                    all = false;
                    break;
                }
            }
            if (all && call.callGuest(8, 0x138c90, 0x15612c))
                return;
        }
        call.close(0x10, {{31, 0}});
    }
    DC_RESUMES(0x1560f0, 0x15612c);

    namespace
    {
        uint64_t sx64(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd64(uint64_t v) { return static_cast<int64_t>(v); }
    }

    // int CCharacter::GetMotionParam(int frame, int *offset, int *start, int *end, int *index): the motion whose
    // frame window holds frame: among the 8 slots with a motion (+ 0xC20), the first with start (+ 0x3E0) <= frame <
    // end (+ 0x400); the motion returned, frame - start in *offset, the others if asked for. None: v0 cleared whole.
    // The original's registers: t3 the slot, t2 the offset (-1), v1 the slot's address then what it last read; t4-t6
    // as it leaves them; the loop's head 0x1383C4.
    DC_ROUTINE(0x1383b0, "GetMotionParam__10CCharacterFiPiPiPiPi", leaf, v0)
    {
        auto &r = call.ctx->r;
        auto word = [&](uint32_t a) { return sx64(*Ptr<uint32_t>{call.ram, a}); };
        if (call.from == 0x1383c4)
            goto slot;
        r[10].ud[0] = sx64(0xffffffffu);
        r[2] = {}, r[11] = {};
        goto test;
    slot:
        r[3].ud[0] = sx64(r[11].uw[0] << 2);
        r[3].ud[0] = sx64(r[3].uw[0] + r[4].uw[0]);
        r[13].ud[0] = word(r[3].uw[0] + 0xc20);
        if (r[13].ud[0] == 0)
            goto next;
        r[12].ud[0] = word(r[3].uw[0] + 0x3e0);
        r[1].ud[0] = sd64(r[5].ud[0]) < sd64(r[12].ud[0]) ? 1 : 0;
        if (r[1].ud[0] != 0)
            goto next;
        r[14].ud[0] = sx64(r[3].uw[0] + 0x400);
        r[3].ud[0] = word(r[3].uw[0] + 0x400);
        r[1].ud[0] = sd64(r[5].ud[0]) < sd64(r[3].ud[0]) ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto next;
        r[10].ud[0] = sx64(r[5].uw[0] - r[12].uw[0]);
        r[2] = r[13];
        if (r[7].ud[0] != 0)
            *Ptr<uint32_t>{call.ram, r[7].uw[0]} = r[12].uw[0];
        if (r[8].ud[0] != 0)
        {
            r[3].ud[0] = word(r[14].uw[0]);
            *Ptr<uint32_t>{call.ram, r[8].uw[0]} = r[3].uw[0];
        }
        if (r[9].ud[0] != 0)
            *Ptr<uint32_t>{call.ram, r[9].uw[0]} = r[11].uw[0];
        goto found;
    next:
        r[11].ud[0] = sx64(r[11].uw[0] + 1);
    test:
        r[3].ud[0] = sd64(r[11].ud[0]) < 8 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1383c4))
                return;
            goto slot;
        }
    found:
        if (sd64(r[10].ud[0]) >= 0)
            *Ptr<uint32_t>{call.ram, r[6].uw[0]} = r[10].uw[0];
        else
            r[2] = {};
    }
    DC_RESUMES(0x1383b0, 0x1383c4);

    // void CCharacter::FootSoundEnable(int on): + 0xDDC.
    DC_ROUTINE(0x138220, "FootSoundEnable__10CCharacterFi", leaf, none) { *Ptr<uint32_t>{call.ram, call.arg(0) + 0xddc} = call.arg(1); }

    // void CCharacter::SetPosition(float x, float y, float z): its own (0x156CD0), then its two frames' (+ 0xBC,
    // + 0xC0, CFrame::SetPosition, when there). s0 this, f22 f21 f20 x y z.
    DC_ROUTINE(0x138fb0, "SetPosition__10CCharacterFfff", calls, none)
    {
        auto &r = call.ctx->r;
        auto &fu = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x138fe0: goto own;
        case 0x139000: goto first;
        case 0x139020: goto done;
        default: break;
        }
        call.open(0x30, saves);
        *Ptr<uint32_t>{call.ram, call.sp() + 8} = fu[22];
        *Ptr<uint32_t>{call.ram, call.sp() + 4} = fu[21];
        *Ptr<uint32_t>{call.ram, call.sp()} = fu[20];
        r[16] = r[4], fu[22] = fu[12], fu[21] = fu[13], fu[20] = fu[14];
        if (call.callGuest(8, 0x156cd0, 0x138fe0))
            return;
    own:
        r[4].ud[0] = sx64(*Ptr<uint32_t>{call.ram, r[16].uw[0] + 0xbc});
        if (r[4].ud[0] != 0)
        {
            fu[12] = fu[22], fu[13] = fu[21], fu[14] = fu[20];
            if (call.callGuest(8, 0x127e80, 0x139000))
                return;
        }
    first:
        r[4].ud[0] = sx64(*Ptr<uint32_t>{call.ram, r[16].uw[0] + 0xc0});
        if (r[4].ud[0] != 0)
        {
            fu[12] = fu[22], fu[13] = fu[21], fu[14] = fu[20];
            if (call.callGuest(8, 0x127e80, 0x139020))
                return;
        }
    done:
        fu[22] = *Ptr<uint32_t>{call.ram, call.sp() + 8};
        fu[21] = *Ptr<uint32_t>{call.ram, call.sp() + 4};
        fu[20] = *Ptr<uint32_t>{call.ram, call.sp()};
        call.close(0x30, saves);
    }
    DC_RESUMES(0x138fb0, 0x138fe0, 0x139000, 0x139020);

    // void CCharacter::GetWorldPosition(float *out): its position from its virtual (vtable + 0xA0: GetPosition),
    // w 1, then through its frame's (+ 0xBC, + 0x110, when there) CFrame::GetWorldPosition. s1 this, s0 out; t9 the
    // virtual.
    DC_ROUTINE(0x139040, "GetWorldPosition__10CCharacterFPf", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x139068: goto got;
        case 0x139090: goto done;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = r[4], r[16] = r[5];
        r[25].ud[0] = sx64(*Ptr<uint32_t>{call.ram, r[17].uw[0] + 0xa0});
        r[25].ud[0] = sx64(*Ptr<uint32_t>{call.ram, r[25].uw[0] + 0xa0});
        if (call.callGuest(8, r[25].uw[0], 0x139068))
            return;
    got:
        r[3].ud[0] = 0x3f800000;
        *Ptr<uint32_t>{call.ram, r[16].uw[0] + 0xc} = 0x3f800000;
        r[3].ud[0] = sx64(*Ptr<uint32_t>{call.ram, r[17].uw[0] + 0xbc});
        r[4].ud[0] = sx64(*Ptr<uint32_t>{call.ram, r[3].uw[0] + 0x110});
        if (r[4].ud[0] != 0)
        {
            r[5] = r[16], r[6] = r[16];
            if (call.callGuest(8, 0x128d60, 0x139090))
                return;
        }
    done:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x139040, 0x139068, 0x139090);
}
