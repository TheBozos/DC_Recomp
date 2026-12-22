// CCollisionMDT: a map model's collision polygons; PickUpNearPoly gathers the ones near a point (a radius, or a box)
// into a CCPoly list for the moves' and the camera's checks.
#include "dc/decomp/ps2float.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"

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
        f[0] = DC_FIELD(FVector, x, call.ram, r[6].uw[0]);
        f[1] = bozo::fadd(call.ctx, f[0], f[12]);
        f[5] = DC_FIELD(FVector, y, call.ram, r[6].uw[0]);
        f[2] = bozo::fadd(call.ctx, f[5], f[12]);
        f[6] = DC_FIELD(FVector, z, call.ram, r[6].uw[0]);
        f[3] = bozo::fadd(call.ctx, f[6], f[12]);
        f[4] = bozo::fsub(call.ctx, f[0], f[12]);
        f[5] = bozo::fsub(call.ctx, f[5], f[12]);
        f[6] = bozo::fsub(call.ctx, f[6], f[12]);
        r[4].ud[0] = sx(DC_FIELD(CCollisionMDT, mdtData, call.ram, r[4].uw[0]));
        r[9].ud[0] = sx(r[4].uw[0] + DC_FIELD(MdtHeader, vertexOffset, call.ram, r[4].uw[0]));
        r[3].ud[0] = sx(r[4].uw[0] + DC_FIELD(MdtHeader, polygonOffset, call.ram, r[4].uw[0]));
        r[10].ud[0] = sx(r[3].uw[0] + 0x10);
        r[11].ud[0] = sx(r[10].uw[0] + 0x8);
        r[3] = {};
        goto L125694;
        for (;;)
        {
        L12559c:
            r[4].ud[0] = sx(r[9].uw[0] + (word(call, r[11].uw[0]) << 4));
            lq(call.ram, r[4].uw[0], &r[4]);
            sq(call.ram, r[12].uw[0], &r[4]);
            r[4].ud[0] = sx(r[9].uw[0] + (word(call, r[11].uw[0] + 0x4) << 4));
            lq(call.ram, r[4].uw[0], &r[4]);
            sq(call.ram, (r[12].uw[0] + 0x10), &r[4]);
            r[4].ud[0] = sx(r[9].uw[0] + (word(call, r[11].uw[0] + 0x8) << 4));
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
            f[0] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x10);
            {
                const bool c = bozo::ps2f::le(f[4], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L125690;
            }
            f[0] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0x14);
            {
                const bool c = bozo::ps2f::le(f[5], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L125690;
            }
            f[0] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0x18);
            {
                const bool c = bozo::ps2f::le(f[6], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L125690;
            }
            f[0] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x20);
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L125690;
            }
            f[0] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0x24);
            {
                const bool c = bozo::ps2f::lt(f[2], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L125690;
            }
            f[0] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0x28);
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
            r[4].ud[0] = r[3].ud[0] < sx(word(call, r[10].uw[0] + 0x4)) ? 1 : 0;
            if (r[4].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x12559c))
                return;
        }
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
        f[1] = DC_FIELD(BoxCorners, minX, call.ram, r[6].uw[0]);
        f[0] = DC_FIELD(CCollisionMDT, bbox.maxX, call.ram, r[4].uw[0]);
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L1256e8;
        }
        r[2] = {};
        goto L125898;
    L1256e8:
        f[1] = DC_FIELD(BoxCorners, minY, call.ram, r[6].uw[0]);
        f[0] = DC_FIELD(CCollisionMDT, bbox.maxY, call.ram, r[4].uw[0]);
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L12570c;
        }
        r[2] = {};
        goto L125898;
    L12570c:
        f[1] = DC_FIELD(BoxCorners, minZ, call.ram, r[6].uw[0]);
        f[0] = DC_FIELD(CCollisionMDT, bbox.maxZ, call.ram, r[4].uw[0]);
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L125730;
        }
        r[2] = {};
        goto L125898;
    L125730:
        f[2] = DC_FIELD(BoxCorners, maxX, call.ram, r[6].uw[0]);
        f[0] = DC_FIELD(CCollisionMDT, bbox.minX, call.ram, r[4].uw[0]);
        {
            const bool c = bozo::ps2f::lt(f[2], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L125754;
        }
        r[2] = {};
        goto L125898;
    L125754:
        f[1] = DC_FIELD(BoxCorners, maxY, call.ram, r[6].uw[0]);
        f[0] = DC_FIELD(CCollisionMDT, bbox.minY, call.ram, r[4].uw[0]);
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L125778;
        }
        r[2] = {};
        goto L125898;
    L125778:
        f[1] = DC_FIELD(BoxCorners, maxZ, call.ram, r[6].uw[0]);
        f[0] = DC_FIELD(CCollisionMDT, bbox.minZ, call.ram, r[4].uw[0]);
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
        word(call, call.sp() + 0x4) = DC_FIELD(BoxCorners, maxY, call.ram, r[6].uw[0]);
        word(call, call.sp() + 0x8) = DC_FIELD(BoxCorners, maxZ, call.ram, r[6].uw[0]);
        word(call, call.sp() + 0x10) = DC_FIELD(BoxCorners, minX, call.ram, r[6].uw[0]);
        word(call, call.sp() + 0x14) = DC_FIELD(BoxCorners, minY, call.ram, r[6].uw[0]);
        f[0] = DC_FIELD(BoxCorners, minZ, call.ram, r[6].uw[0]);
        word(call, call.sp() + 0x18) = f[0];
        r[6].ud[0] = sx(call.sp() + 0x0);
        r[3].ud[0] = sx(call.sp() + 0x10);
        lq(call.ram, r[6].uw[0], &call.ctx->vu0_vf[10]);
        lq(call.ram, r[3].uw[0], &call.ctx->vu0_vf[11]);
        r[7].ud[0] = sx(DC_FIELD(CCollisionMDT, polyList, call.ram, r[4].uw[0]));
        r[6] = {};
        goto L125888;
        for (;;)
        {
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
            if (r[3].ud[0] == 0)
            {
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
            }
            r[6].ud[0] = sx(r[6].uw[0] + 0x1);
            r[7].ud[0] = sx(r[7].uw[0] + 0x70);
        L125888:
            r[3].ud[0] = sd(r[6].ud[0]) < sd(sx(DC_FIELD(CCollisionMDT, polyCount, call.ram, r[4].uw[0]))) ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1257ec))
                return;
        }
    L125898:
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
        r[4].ud[0] = sx(DC_FIELD(CCollisionMDT, mdtData, call.ram, r[4].uw[0]));
        r[9].ud[0] = sx(r[4].uw[0] + DC_FIELD(MdtHeader, vertexOffset, call.ram, r[4].uw[0]));
        r[3].ud[0] = sx(r[4].uw[0] + DC_FIELD(MdtHeader, polygonOffset, call.ram, r[4].uw[0]));
        r[10].ud[0] = sx(r[3].uw[0] + 0x10);
        r[11].ud[0] = sx(r[10].uw[0] + 0x8);
        r[8] = {};
        goto L125944;
        for (;;)
        {
        L1258e4:
            r[3].ud[0] = sx(r[9].uw[0] + (word(call, r[11].uw[0]) << 4));
            lq(call.ram, r[3].uw[0], &r[3]);
            sq(call.ram, r[5].uw[0], &r[3]);
            r[3].ud[0] = sx(r[9].uw[0] + (word(call, r[11].uw[0] + 0x4) << 4));
            lq(call.ram, r[3].uw[0], &r[3]);
            sq(call.ram, (r[5].uw[0] + 0x10), &r[3]);
            r[3].ud[0] = sx(r[9].uw[0] + (word(call, r[11].uw[0] + 0x8) << 4));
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
            r[3].ud[0] = r[8].ud[0] < sx(word(call, r[10].uw[0] + 0x4)) ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1258e4))
                return;
        }
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1258b0, 0x125938, 0x1258e4);

    // CCollisionMDT::Intersection(float *, float *, float *): it calls vu_maxmin3, sceVu0OuterProduct,
    // sceVu0InnerProduct, IntersectionPoint_line_poly3, sceVu0CopyVector.
    DC_ROUTINE(0x125120, "Intersection__13CCollisionMDTFPfPfPf", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {23, 0x80}, {22, 0x70}, {21, 0x60},
                                                                    {20, 0x50}, {19, 0x40}, {18, 0x30}, {17, 0x20},
                                                                    {16, 0x10}};
        switch (call.from)
        {
        case 0x1251e8: goto L1251e8;
        case 0x125354: goto L125354;
        case 0x125368: goto L125368;
        case 0x12537c: goto L12537c;
        case 0x125390: goto L125390;
        case 0x125410: goto L125410;
        case 0x125468: goto L125468;
        case 0x125498: goto L125498;
        case 0x12518c: goto L12518c;
        default: break;
        }
        call.open(0x130, saves);
        DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x8) = f[22];
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[22] = r[5];
        r[21] = r[6];
        r[20] = r[7];
        r[17] = {};
        r[3].ud[0] = sx(DC_FIELD(CCollisionMDT, mdtData, call.ram, r[4].uw[0]));
        r[18].ud[0] = sx(r[3].uw[0] + DC_FIELD(MdtHeader, vertexOffset, call.ram, r[3].uw[0]));
        r[2].ud[0] = sx(r[3].uw[0] + DC_FIELD(MdtHeader, polygonOffset, call.ram, r[3].uw[0]));
        r[23].ud[0] = sx(r[2].uw[0] + 0x10);
        r[19].ud[0] = sx(r[23].uw[0] + 0x8);
        r[16] = {};
        goto L1254a0;
        for (;;)
        {
        L12518c:
            r[2].ud[0] = sx(r[18].uw[0] + (word(call, r[19].uw[0]) << 4));
            lq(call.ram, r[2].uw[0], &r[2]);
            r[6].ud[0] = sx(call.sp() + 0xa0);
            sq(call.ram, r[6].uw[0], &r[2]);
            r[2].ud[0] = sx(r[18].uw[0] + (word(call, r[19].uw[0] + 0x4) << 4));
            lq(call.ram, r[2].uw[0], &r[2]);
            r[7].ud[0] = sx(call.sp() + 0xb0);
            sq(call.ram, r[7].uw[0], &r[2]);
            r[2].ud[0] = sx(r[18].uw[0] + (word(call, r[19].uw[0] + 0x8) << 4));
            lq(call.ram, r[2].uw[0], &r[2]);
            r[8].ud[0] = sx(call.sp() + 0xc0);
            sq(call.ram, r[8].uw[0], &r[2]);
            r[19].ud[0] = sx(r[19].uw[0] + 0x14);
            r[4].ud[0] = sx(call.sp() + 0x110);
            r[5].ud[0] = sx(call.sp() + 0x120);
            if (call.callGuest(8, 0x124cf0, 0x1251e8)) // vu_maxmin3
                return;
        L1251e8:
            f[2] = DC_FIELD(FVector, x, call.ram, r[22].uw[0]);
            f[1] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x120);
            {
                const bool c = bozo::ps2f::lt(f[2], f[1]);
                call.leaveCondition(c);
                if (!c)
                    goto L125214;
            }
            f[0] = DC_FIELD(FVector, x, call.ram, r[21].uw[0]);
            {
                const bool c = bozo::ps2f::lt(f[0], f[1]);
                call.leaveCondition(c);
                if (c)
                    goto L12549c;
            }
        L125214:
            f[3] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x110);
            {
                const bool c = bozo::ps2f::le(f[2], f[3]);
                call.leaveCondition(c);
                if (c)
                    goto L12523c;
            }
            f[0] = DC_FIELD(FVector, x, call.ram, r[21].uw[0]);
            {
                const bool c = bozo::ps2f::le(f[0], f[3]);
                call.leaveCondition(c);
                if (!c)
                    goto L12549c;
            }
        L12523c:
            f[2] = DC_FIELD(FVector, y, call.ram, r[22].uw[0]);
            f[0] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0x124);
            {
                const bool c = bozo::ps2f::lt(f[2], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L125268;
            }
            f[0] = DC_FIELD(FVector, y, call.ram, r[21].uw[0]);
            {
                const bool c = bozo::ps2f::lt(f[0], f[1]);
                call.leaveCondition(c);
                if (c)
                    goto L12549c;
            }
        L125268:
            f[0] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0x114);
            {
                const bool c = bozo::ps2f::le(f[2], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L125290;
            }
            f[0] = DC_FIELD(FVector, y, call.ram, r[21].uw[0]);
            {
                const bool c = bozo::ps2f::le(f[0], f[3]);
                call.leaveCondition(c);
                if (!c)
                    goto L12549c;
            }
        L125290:
            f[2] = DC_FIELD(FVector, z, call.ram, r[22].uw[0]);
            f[1] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0x128);
            {
                const bool c = bozo::ps2f::lt(f[2], f[1]);
                call.leaveCondition(c);
                if (!c)
                    goto L1252bc;
            }
            f[0] = DC_FIELD(FVector, z, call.ram, r[21].uw[0]);
            {
                const bool c = bozo::ps2f::lt(f[0], f[1]);
                call.leaveCondition(c);
                if (c)
                    goto L12549c;
            }
        L1252bc:
            f[1] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0x118);
            {
                const bool c = bozo::ps2f::le(f[2], f[1]);
                call.leaveCondition(c);
                if (c)
                    goto L1252e4;
            }
            f[0] = DC_FIELD(FVector, z, call.ram, r[21].uw[0]);
            {
                const bool c = bozo::ps2f::le(f[0], f[1]);
                call.leaveCondition(c);
                if (!c)
                    goto L12549c;
            }
        L1252e4:
            f[1] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0xa0);
            DC_MEMBER(FVector, x, call.ram, call.sp() + 0xe0) = bozo::fsub(call.ctx, DC_MEMBER(FVector, x, call.ram, call.sp() + 0xb0), f[1]);
            f[2] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0xa4);
            DC_MEMBER(FVector, y, call.ram, call.sp() + 0xe4) = bozo::fsub(call.ctx, DC_MEMBER(FVector, y, call.ram, call.sp() + 0xb4), f[2]);
            f[3] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0xa8);
            DC_MEMBER(FVector, z, call.ram, call.sp() + 0xe8) = bozo::fsub(call.ctx, DC_MEMBER(FVector, z, call.ram, call.sp() + 0xb8), f[3]);
            DC_MEMBER(FVector, w, call.ram, call.sp() + 0xec) = 0;
            DC_MEMBER(FVector, x, call.ram, call.sp() + 0xf0) = bozo::fsub(call.ctx, DC_MEMBER(FVector, x, call.ram, call.sp() + 0xc0), f[1]);
            DC_MEMBER(FVector, y, call.ram, call.sp() + 0xf4) = bozo::fsub(call.ctx, DC_MEMBER(FVector, y, call.ram, call.sp() + 0xc4), f[2]);
            f[0] = bozo::fsub(call.ctx, DC_MEMBER(FVector, z, call.ram, call.sp() + 0xc8), f[3]);
            DC_MEMBER(FVector, z, call.ram, call.sp() + 0xf8) = f[0];
            DC_MEMBER(FVector, w, call.ram, call.sp() + 0xfc) = 0;
            r[4].ud[0] = sx(call.sp() + 0x100);
            r[5].ud[0] = sx(call.sp() + 0xe0);
            r[6].ud[0] = sx(call.sp() + 0xf0);
            if (call.callGuest(8, 0x121600, 0x125354)) // sceVu0OuterProduct
                return;
        L125354:
            DC_MEMBER(FVector, w, call.ram, call.sp() + 0x10c) = 0;
            r[4].ud[0] = sx(call.sp() + 0x100);
            r[5].ud[0] = sx(call.sp() + 0xa0);
            if (call.callGuest(8, 0x121620, 0x125368)) // sceVu0InnerProduct
                return;
        L125368:
            f[21] = f[0];
            r[4].ud[0] = sx(call.sp() + 0x100);
            r[5] = r[22];
            if (call.callGuest(8, 0x121620, 0x12537c)) // sceVu0InnerProduct
                return;
        L12537c:
            f[22] = f[0];
            r[4].ud[0] = sx(call.sp() + 0x100);
            r[5] = r[21];
            if (call.callGuest(8, 0x121620, 0x125390)) // sceVu0InnerProduct
                return;
        L125390:
            f[3] = bozo::fsub(call.ctx, f[21], f[22]);
            f[2] = 0;
            {
                const bool c = bozo::ps2f::le(f[3], f[2]);
                call.leaveCondition(c);
                if (c)
                    goto L1253c0;
            }
            f[1] = bozo::fsub(call.ctx, f[21], f[0]);
            {
                const bool c = bozo::ps2f::le(f[1], f[2]);
                call.leaveCondition(c);
                if (!c)
                    goto L12549c;
            }
        L1253c0:
            f[1] = 0;
            {
                const bool c = bozo::ps2f::lt(f[3], f[1]);
                call.leaveCondition(c);
                if (!c)
                    goto L1253ec;
            }
            f[0] = bozo::fsub(call.ctx, f[21], f[0]);
            {
                const bool c = bozo::ps2f::lt(f[0], f[1]);
                call.leaveCondition(c);
                if (c)
                    goto L12549c;
            }
        L1253ec:
            r[4] = r[22];
            r[5] = r[21];
            r[6].ud[0] = sx(call.sp() + 0xa0);
            r[7].ud[0] = sx(call.sp() + 0xb0);
            r[8].ud[0] = sx(call.sp() + 0xc0);
            r[9].ud[0] = sx(call.sp() + 0x100);
            r[10].ud[0] = sx(call.sp() + 0xd0);
            if (call.callGuest(8, 0x123230, 0x125410)) // IntersectionPoint_line_poly3
                return;
        L125410:
            if (r[2].ud[0] != 0)
            {
                f[2] = bozo::fsub(call.ctx, DC_MEMBER(FVector, x, call.ram, call.sp() + 0xd0), DC_FIELD(FVector, x, call.ram, r[22].uw[0]));
                f[3] = bozo::fsub(call.ctx, DC_MEMBER(FVector, y, call.ram, call.sp() + 0xd4), DC_FIELD(FVector, y, call.ram, r[22].uw[0]));
                f[4] = bozo::fsub(call.ctx, DC_MEMBER(FVector, z, call.ram, call.sp() + 0xd8), DC_FIELD(FVector, z, call.ram, r[22].uw[0]));
                f[1] = bozo::fmul(call.ctx, f[2], f[2]);
                f[0] = bozo::fmul(call.ctx, f[3], f[3]);
                call.ctx->facc = bozo::fadd(call.ctx, f[1], f[0]);
                f[0] = bozo::fmadd(call.ctx, call.ctx->facc, f[4], f[4]);
                if (r[17].ud[0] == 0)
                {
                    f[20] = f[0];
                    r[4] = r[20];
                    r[5].ud[0] = sx(call.sp() + 0xd0);
                    if (call.callGuest(8, 0x121830, 0x125468)) // sceVu0CopyVector
                        return;
                L125468:
                    r[17].ud[0] = 1;
                    goto L12549c;
                }
                {
                    const bool c = bozo::ps2f::lt(f[0], f[20]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L125498;
                }
                f[20] = f[0];
                r[4] = r[20];
                r[5].ud[0] = sx(call.sp() + 0xd0);
                if (call.callGuest(8, 0x121830, 0x125498)) // sceVu0CopyVector
                    return;
            L125498:
                r[17].ud[0] = 1;
            }
        L12549c:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1254a0:
            r[2].ud[0] = r[16].ud[0] < sx(word(call, r[23].uw[0] + 0x4)) ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x12518c))
                return;
        }
        r[2] = r[17];
        f[22] = DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x8);
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0x130, saves);
    }
    DC_RESUMES(0x125120, 0x1251e8, 0x125354, 0x125368, 0x12537c, 0x125390, 0x125410, 0x125468, 0x125498, 0x12518c);

    // CCollisionMDT::GetVertexAddress(int *): a leaf (no calls).
    DC_ROUTINE(0x1254f0, "GetVertexAddress__13CCollisionMDTFPi", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = sx(DC_FIELD(CCollisionMDT, mdtData, call.ram, r[4].uw[0]));
        if (r[2].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            word(call, r[5].uw[0]) = DC_FIELD(MdtHeader, vertexCount, call.ram, r[2].uw[0]);
            r[2].ud[0] = sx(word(call, r[5].uw[0]));
            if (sd(r[2].ud[0]) <= 0)
            {
                r[2] = {};
                goto L125534;
            }
            r[3].ud[0] = sx(DC_FIELD(CCollisionMDT, mdtData, call.ram, r[4].uw[0]));
            r[2].ud[0] = sx(r[3].uw[0] + DC_FIELD(MdtHeader, vertexOffset, call.ram, r[3].uw[0]));
        }
    L125534:
        return;
    }
}
