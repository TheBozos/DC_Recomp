// CCollisionMDT: a map model's collision polygons; PickUpNearPoly gathers the ones near a point (a radius, or a box)
// into a CCPoly list for the moves' and the camera's checks.
#include "dc/decomp/routine.h"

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
    }

    // int CCollisionMDT::PickUpNearPoly(CCPoly *, float *, float): the polygons within a radius of a point gathered.
    DC_ROUTINE(0x125540, "PickUpNearPoly__13CCollisionMDTFP6CCPolyPff", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1255f8: goto L1255f8;
        case 0x125688: goto L125688;
        case 0x12559c: goto L12559c;
        default: break;
        }
        call.open(0x30, saves);
        r[12] = r[5];
        r[2] = {};
        f[0] = word(call, r[6].uw[0]);
        f[1] = bozo::fadd(call.ctx, f[0], f[12]);
        f[5] = word(call, r[6].uw[0] + 0x4);
        f[2] = bozo::fadd(call.ctx, f[5], f[12]);
        f[6] = word(call, r[6].uw[0] + 0x8);
        f[3] = bozo::fadd(call.ctx, f[6], f[12]);
        f[4] = bozo::fsub(call.ctx, f[0], f[12]);
        f[5] = bozo::fsub(call.ctx, f[5], f[12]);
        f[6] = bozo::fsub(call.ctx, f[6], f[12]);
        r[4].ud[0] = sx(word(call, r[4].uw[0] + 0x30));
        r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x10));
        r[9].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
        r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x28));
        r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
        r[10].ud[0] = sx(r[3].uw[0] + 0x10);
        r[11].ud[0] = sx(r[10].uw[0] + 0x8);
        r[3] = {};
        goto L125694;
    L12559c:
        r[4].ud[0] = sx(word(call, r[11].uw[0]));
        r[4].ud[0] = sx(r[4].uw[0] << 4);
        r[4].ud[0] = sx(r[9].uw[0] + r[4].uw[0]);
        lq(call.ram, r[4].uw[0], &r[4]);
        sq(call.ram, r[12].uw[0], &r[4]);
        r[4].ud[0] = sx(word(call, r[11].uw[0] + 0x4));
        r[4].ud[0] = sx(r[4].uw[0] << 4);
        r[4].ud[0] = sx(r[9].uw[0] + r[4].uw[0]);
        lq(call.ram, r[4].uw[0], &r[4]);
        sq(call.ram, (r[12].uw[0] + 0x10), &r[4]);
        r[4].ud[0] = sx(word(call, r[11].uw[0] + 0x8));
        r[4].ud[0] = sx(r[4].uw[0] << 4);
        r[4].ud[0] = sx(r[9].uw[0] + r[4].uw[0]);
        lq(call.ram, r[4].uw[0], &r[4]);
        sq(call.ram, (r[12].uw[0] + 0x20), &r[4]);
        r[11].ud[0] = sx(r[11].uw[0] + 0x14);
        r[4].ud[0] = sx(call.sp() + 0x10);
        r[5].ud[0] = sx(call.sp() + 0x20);
        r[6] = r[12];
        r[7].ud[0] = sx(r[12].uw[0] + 0x10);
        r[8].ud[0] = sx(r[12].uw[0] + 0x20);
        if (call.callGuest(8, 0x124cf0, 0x1255f8)) // vu_maxmin3
            return;
    L1255f8:
        f[0] = word(call, call.sp() + 0x10);
        {
            const bool c = bozo::ps2f::le(f[4], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L125690;
        }
        f[0] = word(call, call.sp() + 0x14);
        {
            const bool c = bozo::ps2f::le(f[5], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L125690;
        }
        f[0] = word(call, call.sp() + 0x18);
        {
            const bool c = bozo::ps2f::le(f[6], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L125690;
        }
        f[0] = word(call, call.sp() + 0x20);
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L125690;
        }
        f[0] = word(call, call.sp() + 0x24);
        {
            const bool c = bozo::ps2f::lt(f[2], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L125690;
        }
        f[0] = word(call, call.sp() + 0x28);
        {
            const bool c = bozo::ps2f::lt(f[3], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L125690;
        }
        r[4].ud[0] = sx(r[12].uw[0] + 0x30);
        r[5] = r[12];
        r[6] = r[7];
        r[7] = r[8];
        if (call.callGuest(8, 0x124d20, 0x125688)) // vu_normal
            return;
    L125688:
        r[12].ud[0] = sx(r[12].uw[0] + 0x50);
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
    L125690:
        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
    L125694:
        r[4].ud[0] = sx(word(call, r[10].uw[0] + 0x4));
        r[4].ud[0] = r[3].ud[0] < r[4].ud[0] ? 1 : 0;
        if (r[4].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x12559c))
                return;
            goto L12559c;
        }
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x125540, 0x1255f8, 0x125688, 0x12559c);

    // int CCollisionMDT::PickUpNearPoly(CCPoly *, const CBoxVu0 &): the polygons a box reaches gathered.
    DC_ROUTINE(0x1256c0, "PickUpNearPoly__13CCollisionMDTFP6CCPolyRC7CBoxVu0", leaf, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x1257ec: goto L1257ec;
        default: break;
        }
        call.open(0x20, saves);
        f[1] = word(call, r[6].uw[0] + 0x10);
        f[0] = word(call, r[4].uw[0]);
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L1256e8;
        }
        r[2] = {};
        goto L125898;
    L1256e8:
        f[1] = word(call, r[6].uw[0] + 0x14);
        f[0] = word(call, r[4].uw[0] + 0x4);
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L12570c;
        }
        r[2] = {};
        goto L125898;
    L12570c:
        f[1] = word(call, r[6].uw[0] + 0x18);
        f[0] = word(call, r[4].uw[0] + 0x8);
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L125730;
        }
        r[2] = {};
        goto L125898;
    L125730:
        f[2] = word(call, r[6].uw[0]);
        f[0] = word(call, r[4].uw[0] + 0x10);
        {
            const bool c = bozo::ps2f::lt(f[2], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L125754;
        }
        r[2] = {};
        goto L125898;
    L125754:
        f[1] = word(call, r[6].uw[0] + 0x4);
        f[0] = word(call, r[4].uw[0] + 0x14);
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L125778;
        }
        r[2] = {};
        goto L125898;
    L125778:
        f[1] = word(call, r[6].uw[0] + 0x8);
        f[0] = word(call, r[4].uw[0] + 0x18);
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L12579c;
        }
        r[2] = {};
        goto L125898;
    L12579c:
        r[2] = {};
        word(call, call.sp()) = f[2];
        f[0] = word(call, r[6].uw[0] + 0x4);
        word(call, call.sp() + 0x4) = f[0];
        f[0] = word(call, r[6].uw[0] + 0x8);
        word(call, call.sp() + 0x8) = f[0];
        f[0] = word(call, r[6].uw[0] + 0x10);
        word(call, call.sp() + 0x10) = f[0];
        f[0] = word(call, r[6].uw[0] + 0x14);
        word(call, call.sp() + 0x14) = f[0];
        f[0] = word(call, r[6].uw[0] + 0x18);
        word(call, call.sp() + 0x18) = f[0];
        r[6].ud[0] = sx(call.sp() + 0x0);
        r[3].ud[0] = sx(call.sp() + 0x10);
        lq(call.ram, r[6].uw[0], &call.ctx->vu0_vf[10]);
        lq(call.ram, r[3].uw[0], &call.ctx->vu0_vf[11]);
        r[7].ud[0] = sx(word(call, r[4].uw[0] + 0x34));
        r[6] = {};
        goto L125888;
    L1257ec:
        r[8].ud[0] = sx(r[7].uw[0] + 0x50);
        r[3].ud[0] = sx(r[7].uw[0] + 0x60);
        lq(call.ram, r[8].uw[0], &call.ctx->vu0_vf[12]);
        lq(call.ram, r[3].uw[0], &call.ctx->vu0_vf[13]);
        /* vnop */
        /* vnop */
        /* vnop */
        bozo::vu0::writeControl(call.ctx, call.rt, 16, 0);
        bozo::vu0::sub(call.ctx, call.ctx->vu0_vf[25], call.ctx->vu0_vf[10], call.ctx->vu0_vf[13], 14);
        bozo::vu0::sub(call.ctx, call.ctx->vu0_vf[25], call.ctx->vu0_vf[12], call.ctx->vu0_vf[11], 14);
        /* vnop */
        /* vnop */
        /* vnop */
        /* vnop */
        /* vnop */
        r[3].ud[0] = sx(bozo::vu0::readControl(call.ctx, call.rt, 16));
        r[3].ud[0] = r[3].ud[0] & 0xc0;
        if (r[3].ud[0] != 0)
            goto L125880;
        lq(call.ram, r[7].uw[0], &r[3]);
        sq(call.ram, r[5].uw[0], &r[3]);
        lq(call.ram, (r[7].uw[0] + 0x10), &r[3]);
        sq(call.ram, (r[5].uw[0] + 0x10), &r[3]);
        lq(call.ram, (r[7].uw[0] + 0x20), &r[3]);
        sq(call.ram, (r[5].uw[0] + 0x20), &r[3]);
        f[3] = word(call, r[7].uw[0] + 0x40);
        f[2] = word(call, r[7].uw[0] + 0x44);
        f[1] = word(call, r[7].uw[0] + 0x48);
        f[0] = word(call, r[7].uw[0] + 0x4c);
        word(call, r[5].uw[0] + 0x40) = f[3];
        word(call, r[5].uw[0] + 0x44) = f[2];
        word(call, r[5].uw[0] + 0x48) = f[1];
        word(call, r[5].uw[0] + 0x4c) = f[0];
        lq(call.ram, (r[7].uw[0] + 0x30), &r[3]);
        sq(call.ram, (r[5].uw[0] + 0x30), &r[3]);
        r[5].ud[0] = sx(r[5].uw[0] + 0x50);
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
    L125880:
        r[6].ud[0] = sx(r[6].uw[0] + 0x1);
        r[7].ud[0] = sx(r[7].uw[0] + 0x70);
    L125888:
        r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x38));
        r[3].ud[0] = sd(r[6].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1257ec))
                return;
            goto L1257ec;
        }
    L125898:
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1256c0, 0x1257ec);

    // int CCollisionMDT::PickUpNearPoly(CCPoly *): all the model's polygons gathered.
    DC_ROUTINE(0x1258b0, "PickUpNearPoly__13CCollisionMDTFP6CCPoly", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x125938: goto L125938;
        case 0x1258e4: goto L1258e4;
        default: break;
        }
        call.open(0x10, saves);
        r[2] = {};
        r[4].ud[0] = sx(word(call, r[4].uw[0] + 0x30));
        r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x10));
        r[9].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
        r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x28));
        r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
        r[10].ud[0] = sx(r[3].uw[0] + 0x10);
        r[11].ud[0] = sx(r[10].uw[0] + 0x8);
        r[8] = {};
        goto L125944;
    L1258e4:
        r[3].ud[0] = sx(word(call, r[11].uw[0]));
        r[3].ud[0] = sx(r[3].uw[0] << 4);
        r[3].ud[0] = sx(r[9].uw[0] + r[3].uw[0]);
        lq(call.ram, r[3].uw[0], &r[3]);
        sq(call.ram, r[5].uw[0], &r[3]);
        r[3].ud[0] = sx(word(call, r[11].uw[0] + 0x4));
        r[3].ud[0] = sx(r[3].uw[0] << 4);
        r[3].ud[0] = sx(r[9].uw[0] + r[3].uw[0]);
        lq(call.ram, r[3].uw[0], &r[3]);
        sq(call.ram, (r[5].uw[0] + 0x10), &r[3]);
        r[3].ud[0] = sx(word(call, r[11].uw[0] + 0x8));
        r[3].ud[0] = sx(r[3].uw[0] << 4);
        r[3].ud[0] = sx(r[9].uw[0] + r[3].uw[0]);
        lq(call.ram, r[3].uw[0], &r[3]);
        sq(call.ram, (r[5].uw[0] + 0x20), &r[3]);
        r[11].ud[0] = sx(r[11].uw[0] + 0x14);
        r[4].ud[0] = sx(r[5].uw[0] + 0x30);
        r[6].ud[0] = sx(r[5].uw[0] + 0x10);
        r[7].ud[0] = sx(r[5].uw[0] + 0x20);
        if (call.callGuest(8, 0x124d20, 0x125938)) // vu_normal
            return;
    L125938:
        r[5].ud[0] = sx(r[5].uw[0] + 0x50);
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        r[8].ud[0] = sx(r[8].uw[0] + 0x1);
    L125944:
        r[3].ud[0] = sx(word(call, r[10].uw[0] + 0x4));
        r[3].ud[0] = r[8].ud[0] < r[3].ud[0] ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1258e4))
                return;
            goto L1258e4;
        }
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1258b0, 0x125938, 0x1258e4);
}
