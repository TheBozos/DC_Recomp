// The game's vector code: BozoEngine's shared library routines answer libvu0 and the game's vector helpers
// (0x122ff0-0x123800 in SCUS_971.11; decomp/src/shared.cpp). Left here: CFrame::PickUpNearPoly (recursive through
// DC's own Call hooks, it matches nothing elsewhere), and inverseMatrix (vector.h), libvu0's inverse as the game's own
// routines inline it.
#include "vector.h"

#include "dc/decomp/ps2float.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"

#include "bozo/recomp.h"

namespace dc::game
{
    using namespace decomp;

    namespace
    {
        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }

        // libvu0's 4x4 transposition through the MMI (pextlw, pextuw, pcpyld, pcpyud on a0's rows in t0-t3, the
        // interleaved halves in t4-t7): what it leaves in t0-t7, given the four rows it read.
        Mat4 transposeLeaving(const Call &call, const Mat4 &m, bool lastRow)
        {
            const Mat4 t{{{m.row[0].x, m.row[1].x, m.row[2].x, m.row[3].x},
                          {m.row[0].y, m.row[1].y, m.row[2].y, m.row[3].y},
                          {m.row[0].z, m.row[1].z, m.row[2].z, m.row[3].z},
                          {m.row[0].w, m.row[1].w, m.row[2].w, m.row[3].w}}};
            const Vec4 low01{m.row[0].x, m.row[1].x, m.row[0].y, m.row[1].y}, high01{m.row[0].z, m.row[1].z, m.row[0].w, m.row[1].w};
            const Vec4 low23{m.row[2].x, m.row[3].x, m.row[2].y, m.row[3].y}, high23{m.row[2].z, m.row[3].z, m.row[2].w, m.row[3].w};
            for (int i = 0; i < 3; ++i)
                call.leaveQuad(8 + i, &t.row[i]);
            if (lastRow)
                call.leaveQuad(11, &t.row[3]);
            else
                call.leaveQuad(11, &m.row[3]);
            call.leaveQuad(12, &low01), call.leaveQuad(13, &high01), call.leaveQuad(14, &low23), call.leaveQuad(15, &high23);
            return t;
        }
    }

    void inverseMatrix(const Call &call, uint32_t outAddress, uint32_t mAddress)
    {
        Mat4 m = *Ptr<Mat4>{call.ram, mAddress & ~15u};
        const Vec4 t = m.row[3];
        m.row[3] = {0.0f, 0.0f, 0.0f, t.w};
        const Mat4 r = transposeLeaving(call, m, false);
        Vec4 last;
        for (int i = 0; i < 3; ++i)
            last[i] = vu::sub(0.0f, vu::madd(vu::madd(vu::mul(r.row[0][i], t.x), r.row[1][i], t.y), r.row[2][i], t.z));
        last.w = t.w;
        Mat4 &out = *Ptr<Mat4>{call.ram, outAddress & ~15u};
        out.row[0] = r.row[0], out.row[1] = r.row[1], out.row[2] = r.row[2], out.row[3] = last;
    }

    // CFrame::PickUpNearPoly(CCPoly *, const CBoxVu0 &): it calls CFrame::GetLWMatrix, CFrame::GetInverseMatrix,
    // ApplyMatrixN, VectorMaxMin, pre_trance_normal, trance_normal, CFrame::PickUpNearPoly.
    DC_ROUTINE(0x12a390, "PickUpNearPoly__6CFrameFP6CCPolyRC7CBoxVu0", calls, v0)
    {
        bool recursed = false; // the generated code's (Call::recursedReturn)
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        switch (call.from)
        {
        case 0x12a400: goto L12a400;
        case 0x12a40c: goto L12a40c;
        case 0x12a430: goto L12a430;
        case 0x12a4b0: goto L12a4b0;
        case 0x12a4d0: goto L12a4d0;
        case 0x12a4f0: goto L12a4f0;
        case 0x12a510: goto L12a510;
        case 0x12a52c: goto L12a52c;
        case 0x12a540: goto L12a540;
        case 0x12a564: goto L12a564;
        case 0x12a54c: goto L12a54c;
        case 0x12a5b8: goto L12a5b8;
        case 0x12a594: goto L12a594;
        default: break;
        }
        r[29].ud[0] = sx(call.sp() + 0xfffffde0);
        sq(call.ram, (call.sp() + 0x50), &r[31]);
        sq(call.ram, (call.sp() + 0x40), &r[20]);
        sq(call.ram, (call.sp() + 0x30), &r[19]);
        sq(call.ram, (call.sp() + 0x20), &r[18]);
        sq(call.ram, (call.sp() + 0x10), &r[17]);
        sq(call.ram, call.sp(), &r[16]);
        r[20] = r[4];
        r[19] = r[5];
        r[18] = r[6];
        r[8] = r[19];
        r[16] = {};
        r[3].ud[0] = sx(DC_FIELD(CFrame, collisionFlags, call.ram, r[4].uw[0]));
        r[2].ud[0] = 4;
        if (r[3].ud[0] == r[2].ud[0])
        {
            r[2] = {};
        }
        else
        {
            r[2].ud[0] = sx(DC_FIELD(CFrame, collision, call.ram, r[20].uw[0]));
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = r[3].ud[0] & 0x1;
                if (r[2].ud[0] != 0)
                {
                    r[5].ud[0] = sx(call.sp() + 0x1c0);
                    if (call.callGuest(8, 0x1281b0, 0x12a400)) // C::GetLWMatrix
                        return;
                L12a400:
                    r[4] = r[20];
                    if (call.callGuest(8, 0x128510, 0x12a40c)) // CFrame::GetInverseMatrix
                        return;
                L12a40c:
                    lq(call.ram, (r[18].uw[0] + 0x10), &r[4]);
                    r[3].ud[0] = sx(call.sp() + 0x1a0);
                    sq(call.ram, r[3].uw[0], &r[4]);
                    lq(call.ram, r[18].uw[0], &r[4]);
                    r[3].ud[0] = sx(call.sp() + 0x1b0);
                    sq(call.ram, r[3].uw[0], &r[4]);
                    r[3] = {};
                    goto L12a48c;
                L12a430:
                    r[4].ud[0] = 0x3f800000;
                    r[5].ud[0] = sx(r[3].uw[0] << 4);
                    r[5].ud[0] = sx(r[5].uw[0] + call.sp());
                    word(call, r[5].uw[0] + 0x6c) = r[4].uw[0];
                    r[4].ud[0] = r[3].ud[0] & 0x1;
                    r[4].ud[0] = 0 < r[4].ud[0] ? 1 : 0;
                    r[4].ud[0] = sx(r[4].uw[0] << 4);
                    r[4].ud[0] = sx(r[4].uw[0] + call.sp());
                    f[0] = word(call, r[4].uw[0] + 0x1a0);
                    word(call, r[5].uw[0] + 0x60) = f[0];
                    r[4].ud[0] = r[3].ud[0] & 0x2;
                    r[4].ud[0] = 0 < r[4].ud[0] ? 1 : 0;
                    r[4].ud[0] = sx(r[4].uw[0] << 4);
                    r[4].ud[0] = sx(r[4].uw[0] + call.sp());
                    f[0] = word(call, r[4].uw[0] + 0x1a4);
                    word(call, r[5].uw[0] + 0x64) = f[0];
                    r[4].ud[0] = r[3].ud[0] & 0x4;
                    r[4].ud[0] = 0 < r[4].ud[0] ? 1 : 0;
                    r[4].ud[0] = sx(r[4].uw[0] << 4);
                    r[4].ud[0] = sx(r[4].uw[0] + call.sp());
                    f[0] = word(call, r[4].uw[0] + 0x1a8);
                    word(call, r[5].uw[0] + 0x68) = f[0];
                    r[3].ud[0] = sx(r[3].uw[0] + 0x1);
                L12a48c:
                    r[4].ud[0] = sd(r[3].ud[0]) < 8 ? 1 : 0;
                    if (r[4].ud[0] != 0)
                    {
                        if (call.checkpoint(32, 0x12a430))
                            return;
                        goto L12a430;
                    }
                    r[4].ud[0] = sx(call.sp() + 0xe0);
                    r[5] = r[2];
                    r[6].ud[0] = sx(call.sp() + 0x60);
                    r[7].ud[0] = 8;
                    if (call.callGuest(8, 0x1237e0, 0x12a4b0)) // ApplyMatrixN
                        return;
                L12a4b0:
                    r[4].ud[0] = sx(call.sp() + 0x160);
                    r[5].ud[0] = sx(call.sp() + 0x170);
                    r[6].ud[0] = sx(call.sp() + 0xe0);
                    r[7].ud[0] = sx(call.sp() + 0xf0);
                    r[8].ud[0] = sx(call.sp() + 0x100);
                    r[9].ud[0] = sx(call.sp() + 0x110);
                    if (call.callGuest(8, 0x1230c0, 0x12a4d0)) // VectorMaxMin
                        return;
                L12a4d0:
                    r[4].ud[0] = sx(call.sp() + 0x180);
                    r[5].ud[0] = sx(call.sp() + 0x190);
                    r[6].ud[0] = sx(call.sp() + 0x120);
                    r[7].ud[0] = sx(call.sp() + 0x130);
                    r[8].ud[0] = sx(call.sp() + 0x140);
                    r[9].ud[0] = sx(call.sp() + 0x150);
                    if (call.callGuest(8, 0x1230c0, 0x12a4f0)) // VectorMaxMin
                        return;
                L12a4f0:
                    r[4].ud[0] = sx(call.sp() + 0x200);
                    r[5].ud[0] = sx(call.sp() + 0x210);
                    r[6].ud[0] = sx(call.sp() + 0x160);
                    r[7].ud[0] = sx(call.sp() + 0x180);
                    r[8].ud[0] = sx(call.sp() + 0x170);
                    r[9].ud[0] = sx(call.sp() + 0x190);
                    if (call.callGuest(8, 0x1230c0, 0x12a510)) // VectorMaxMin
                        return;
                L12a510:
                    r[4].ud[0] = sx(DC_FIELD(CFrame, collision, call.ram, r[20].uw[0]));
                    r[5] = r[19];
                    r[6].ud[0] = sx(call.sp() + 0x200);
                    r[25].ud[0] = sx(word(call, r[4].uw[0] + 0x20));
                    r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x1c));
                    if (call.callGuest(8, r[25].uw[0], 0x12a52c))
                        return;
                L12a52c:
                    r[16] = r[2];
                    r[8] = r[19];
                    r[4].ud[0] = sx(call.sp() + 0x1c0);
                    if (call.callGuest(8, 0x12a300, 0x12a540)) // pre_trance_normal
                        return;
                L12a540:
                    r[3] = {};
                    goto L12a56c;
                L12a54c:
                    r[4] = r[8];
                    r[5].ud[0] = sx(r[8].uw[0] + 0x10);
                    r[6].ud[0] = sx(r[8].uw[0] + 0x20);
                    r[7].ud[0] = sx(r[8].uw[0] + 0x30);
                    if (call.callGuest(8, 0x12a320, 0x12a564)) // trance_normal
                        return;
                L12a564:
                    r[3].ud[0] = sx(r[3].uw[0] + 0x1);
                    r[8].ud[0] = sx(r[8].uw[0] + 0x50);
                L12a56c:
                    r[2].ud[0] = sd(r[3].ud[0]) < sd(r[16].ud[0]) ? 1 : 0;
                    if (r[2].ud[0] != 0)
                    {
                        if (call.checkpoint(32, 0x12a54c))
                            return;
                        goto L12a54c;
                    }
                }
            }
            r[2].ud[0] = sx(DC_FIELD(CFrame, collisionFlags, call.ram, r[20].uw[0]));
            r[2].ud[0] = r[2].ud[0] & 0x2;
            if (r[2].ud[0] == 0)
            {
                r[17].ud[0] = sx(DC_FIELD(CFrame, child, call.ram, r[20].uw[0]));
                goto L12a5d4;
            L12a594:
                r[2].ud[0] = sx(DC_FIELD(CFrame, collisionFlags, call.ram, r[20].uw[0]));
                r[2].ud[0] = r[2].ud[0] & 0x4;
                if (r[2].ud[0] == 0)
                {
                    r[4] = r[17];
                    r[5] = r[8];
                    r[6] = r[18];
                    recursed = true;
                    if (call.callGuest(8, 0x12a390, 0x12a5b8)) // CFrame::PickUpNearPoly
                        return;
                    if (call.recursionReturned(0x12a5b8))
                        return;
                L12a5b8:
                    r[16].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
                    r[2].ud[0] = sx(r[16].uw[0] << 2);
                    r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
                    r[2].ud[0] = sx(r[2].uw[0] << 4);
                    r[8].ud[0] = sx(r[19].uw[0] + r[2].uw[0]);
                }
                r[17].ud[0] = sx(word(call, r[17].uw[0] + 0x13c));
            L12a5d4:
                if (r[17].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x12a594))
                        return;
                    goto L12a594;
                }
            }
            r[2] = r[16];
        }
        lq(call.ram, (call.sp() + 0x50), &r[31]);
        lq(call.ram, (call.sp() + 0x40), &r[20]);
        lq(call.ram, (call.sp() + 0x30), &r[19]);
        lq(call.ram, (call.sp() + 0x20), &r[18]);
        lq(call.ram, (call.sp() + 0x10), &r[17]);
        lq(call.ram, call.sp(), &r[16]);
        r[29].ud[0] = sx(call.sp() + 0x220);
        call.recursedReturn(recursed, {0x12a5b8});
        return;
    }
    DC_RESUMES(0x12a390, 0x12a400, 0x12a40c, 0x12a430, 0x12a4b0, 0x12a4d0, 0x12a4f0, 0x12a510, 0x12a52c, 0x12a540,
               0x12a564, 0x12a54c, 0x12a5b8, 0x12a594);
}
