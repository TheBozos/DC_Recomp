// The game's vector helpers (0x122ff0-0x123800 in SCUS_971.11): VU0 macro code on 4-float vectors. The bounding-box
// helpers here take the field-wise largest and smallest of their vectors (all four fields, w included).
#include "vector.h"

#include "dc/decomp/ps2float.h"
#include "dc/decomp/routine.h"

#include "bozo/recomp.h"

namespace dc::game
{
    using namespace decomp;

    // void sceVu0CopyVector(float *to, float *from) (libvu0): 16 bytes.
    DC_ROUTINE(0x121830, "sceVu0CopyVector", leaf, none) { copyVector(call, call.arg(0), call.arg(1)); }

    // void sceVu0SubVector(float *out, float *a, float *b) (libvu0): a - b, all four fields.
    DC_ROUTINE(0x1217b8, "sceVu0SubVector", leaf, none) { *call.quad(0) = sub(*call.quad(1), *call.quad(2)); }

    // void sceVu0AddVector(float *out, float *a, float *b): a + b, all four fields.
    DC_ROUTINE(0x1217a0, "sceVu0AddVector", leaf, none) { *call.quad(0) = add(*call.quad(1), *call.quad(2)); }

    // void sceVu0ScaleVector(float *out, float *v, float s): v * s, all four fields.
    DC_ROUTINE(0x1217e8, "sceVu0ScaleVector", leaf, none)
    {
        const float s = call.farg(0);
        *call.quad(0) = scale(*call.quad(1), s);
        call.leave(8, ps2::bits(s)); // t0: s, moved to VU0 through it (mfc1 t0, f12; qmtc2 t0, vf5)
    }

    // float sceVu0InnerProduct(float *a, float *b): a . b (x, y, z).
    DC_ROUTINE(0x121620, "sceVu0InnerProduct", leaf, f0)
    {
        const Vec4 a = *call.quad(0), b = *call.quad(1);
        const float product = dot(a, b);
        call.retFloat(product);
        // v0: the whole VU0 register the sum was made in (qmfc2), the products' y and z and b's w left in it.
        const Vec4 left{product, vu::mul(a.y, b.y), vu::mul(a.z, b.z), b.w};
        call.leaveQuad(2, &left);
    }

    // void sceVu0OuterProduct(float *out, float *a, float *b): a x b, w 0.
    DC_ROUTINE(0x121600, "sceVu0OuterProduct", leaf, none) { *call.quad(0) = cross(*call.quad(1), *call.quad(2)); }

    // void sceVu0Normalize(float *out, float *v): v / |v|, w 0.
    DC_ROUTINE(0x121648, "sceVu0Normalize", leaf, none) { *call.quad(0) = normalize(*call.quad(1)); }

    // void sceVu0ApplyMatrix(float *out, sceVu0FMATRIX m, float *p): p through m (all four fields).
    DC_ROUTINE(0x121588, "sceVu0ApplyMatrix", leaf, none)
    {
        *call.quad(0) = apply(*decomp::Ptr<Mat4>{call.ram, call.arg(1) & ~15u}, *call.quad(2));
    }

    // void sceVu0CopyMatrix(sceVu0FMATRIX to, sceVu0FMATRIX from), through a2, a3, t0, t1 (left holding the rows).
    DC_ROUTINE(0x121840, "sceVu0CopyMatrix", leaf, none)
    {
        copyMatrix(call, call.arg(0), call.arg(1));
    }

    // void MulMatrix(float out[4][4], float a[4][4], float b[4][4]): every row of b through a (out may be a or b).
    DC_ROUTINE(0x1235d0, "MulMatrix__FPA4_fPA4_fPA4_f", leaf, none)
    {
        const Mat4 a = *decomp::Ptr<Mat4>{call.ram, call.arg(1) & ~15u}, b = *decomp::Ptr<Mat4>{call.ram, call.arg(2) & ~15u};
        *decomp::Ptr<Mat4>{call.ram, call.arg(0) & ~15u} = multiply(a, b);
    }

    // void StretchBind2(float *a, float *b, float *k): pulls a and b toward a set distance from each other, as a
    // spring: with d = a - b and s = k.x / |d| (x, y, z), the stretch e = d - d * s; then a -= e * k.y and
    // b += e * k.z (x, y, z; the w fields stay). Hair and cloth chains (2.7 million calls in the dungeon walk).
    DC_ROUTINE(0x13b3e0, "StretchBind2__FPfPfPf", leaf, none)
    {
        Vec4 &a = *call.quad(0), &b = *call.quad(1);
        const Vec4 k = *call.quad(2);
        const Vec4 d = sub(a, b);
        // |d|^2 in VU0's accumulator: x*x, then + y*y, then + z*z.
        const float length2 = vu::madd(vu::madd(vu::mul(d.x, d.x), vu::add(0.0f, d.y), d.y), vu::add(0.0f, d.z), d.z);
        const float s = vu::rsqrt(k.x, length2);
        for (int i = 0; i < 3; ++i)
        {
            const float stretch = vu::msub(vu::add(d[i], 0.0f), d[i], s);
            a[i] = vu::msub(vu::add(a[i], 0.0f), stretch, k.y);
            b[i] = vu::madd(vu::add(b[i], 0.0f), stretch, k.z);
        }
    }

    namespace
    {
        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
        Mat4 &matrix(const Call &call, int arg) { return *Ptr<Mat4>{call.ram, call.arg(arg) & ~15u}; }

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

    // void sceVu0UnitMatrix(sceVu0FMATRIX m): the identity.
    DC_ROUTINE(0x1218a8, "sceVu0UnitMatrix", leaf, none)
    {
        matrix(call, 0) = Mat4{{{1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}, {0, 0, 0, 1}}};
    }

    // void sceVu0TransposeMatrix(sceVu0FMATRIX out, sceVu0FMATRIX m).
    DC_ROUTINE(0x121680, "sceVu0TransposeMatrix", leaf, none)
    {
        const Mat4 m = matrix(call, 1);
        matrix(call, 0) = transposeLeaving(call, m, true);
    }

    // void sceVu0InversMatrix(sceVu0FMATRIX out, sceVu0FMATRIX m): the inverse of a rotation and translation: the
    // 3x3 part transposed (its fourth column 0), the translation -t through it; w of the last row kept.
    DC_ROUTINE(0x1216c8, "sceVu0InversMatrix", leaf, none) { inverseMatrix(call, call.arg(0), call.arg(1)); }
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

    // void sceVu0TransMatrix(sceVu0FMATRIX out, sceVu0FMATRIX m, float *t): m moved by t (x, y, z), through t0-t2
    // (left holding the first three rows).
    DC_ROUTINE(0x121800, "sceVu0TransMatrix", leaf, none)
    {
        const Mat4 m = matrix(call, 1);
        const Vec4 t = *call.quad(2);
        Mat4 &out = matrix(call, 0);
        out.row[0] = m.row[0], out.row[1] = m.row[1], out.row[2] = m.row[2];
        out.row[3] = {vu::add(m.row[3].x, t.x), vu::add(m.row[3].y, t.y), vu::add(m.row[3].z, t.z), m.row[3].w};
        for (int i = 0; i < 3; ++i)
            call.leaveQuad(7 + i, &m.row[i]);
    }

    // void ApplyMatrixN(float out[][4], float m[4][4], float in[][4], int n): n points through m (one at least).
    // Its loop (label 0x123804, a checkpoint of 32 cycles at each turn back) keeps m in vf10-vf13 and the next point
    // in vf16, a3 counting down; a0, a2 and a3 are left past the end.
    DC_ROUTINE(0x1237e0, "ApplyMatrixN__FPA4_fPA4_fPA4_fi", leaf, none)
    {
        Mat4 m;
        Vec4 p;
        if (call.from == 0x123804) // run on at the loop's head: m in vf10-vf13, the point in vf16
        {
            for (int i = 0; i < 4; ++i)
                call.readVf(10 + i, &m.row[i]);
            call.readVf(16, &p);
        }
        else
        {
            m = matrix(call, 1);
            for (int i = 0; i < 4; ++i)
                call.leaveVf(10 + i, &m.row[i]);
            call.leave(7, call.arg(3) - 1);
            p = *Ptr<Vec4>{call.ram, call.arg(2) & ~15u};
            call.leaveVf(16, &p);
        }
        for (;;)
        {
            const Vec4 q = apply(m, p);
            call.leaveVf(17, &q);
            const uint32_t left = call.arg(3) - 1, out = call.arg(0) + 16, in = call.arg(2) + 16;
            call.leave(7, left), call.leave(4, out), call.leave(6, in);
            *Ptr<Vec4>{call.ram, (out - 16) & ~15u} = q;
            p = *Ptr<Vec4>{call.ram, in & ~15u};
            call.leaveVf(16, &p);
            if (static_cast<int32_t>(left) < 0)
                break;
            if (call.checkpoint(32, 0x123804))
                return;
        }
    }
    DC_RESUMES(0x1237e0, 0x123804);

    // void sceVu0CopyVectorXYZ(float *to, float *from): x, y, z (through f0, f1).
    DC_ROUTINE(0x1220c8, "sceVu0CopyVectorXYZ", leaf, none)
    {
        const float *from = reinterpret_cast<const float *>(at(call.ram, call.arg(1), 12));
        float *to = reinterpret_cast<float *>(at(call.ram, call.arg(0), 12));
        const float x = from[0], y = from[1], z = from[2];
        to[0] = x, to[1] = y, to[2] = z;
        call.leaveF(0, z), call.leaveF(1, y);
    }

    // void sceVu0ScaleVectorXYZ(float *out, float *v, float s): v * s (x, y, z; w kept).
    DC_ROUTINE(0x122118, "sceVu0ScaleVectorXYZ", leaf, none)
    {
        const float s = call.farg(0);
        const Vec4 v = *call.quad(1);
        *call.quad(0) = {vu::mul(v.x, s), vu::mul(v.y, s), vu::mul(v.z, s), v.w};
        call.leave(8, ps2::bits(s));
    }

    // void sceVu0InterVectorXYZ(float *out, float *a, float *b, float t): a * t + b * (1 - t) (x, y, z; w a's).
    DC_ROUTINE(0x1220e8, "sceVu0InterVectorXYZ", leaf, none)
    {
        const float t = call.farg(0);
        const Vec4 a = *call.quad(1), b = *call.quad(2);
        const float u = vu::sub(vu::add(0.0f, 1.0f), t);
        *call.quad(0) = {vu::madd(vu::mul(a.x, t), b.x, u), vu::madd(vu::mul(a.y, t), b.y, u), vu::madd(vu::mul(a.z, t), b.z, u), a.w};
        call.leave(8, ps2::bits(t));
    }

    // void pre_trance_normal(float m[4][4]): loads m into VU0 (vf10-vf13) for trance_normal: VU0 state that lives
    // between two routines.
    DC_ROUTINE(0x12a300, "pre_trance_normal__FPA4_f", leaf, none)
    {
        const Mat4 &m = matrix(call, 0);
        for (int i = 0; i < 4; ++i)
            call.leaveVf(10 + i, &m.row[i]);
    }

    // void trance_normal(float *a, float *b, float *c, float *normal): a triangle through pre_trance_normal's matrix
    // (in place), and its normal (b - a) x (c - a), not normalized. The normal's w is whatever VU0's vf22 held (the
    // outer product writes x, y, z only, and the whole register is stored): kept.
    DC_ROUTINE(0x12a320, "trance_normal__FPfPfPfPf", leaf, none)
    {
        Mat4 m;
        for (int i = 0; i < 4; ++i)
            call.readVf(10 + i, &m.row[i]);
        const Vec4 a = apply(m, *call.quad(0)), b = apply(m, *call.quad(1)), c = apply(m, *call.quad(2));
        *call.quad(0) = a, *call.quad(1) = b, *call.quad(2) = c;
        Vec4 normal = cross(sub(b, a), sub(c, a)), stale;
        call.readVf(22, &stale);
        normal.w = stale.w;
        *call.quad(3) = normal;
        call.leaveVf(22, &normal);
    }

    // float DistVector(float *v): the length of v (x, y, z).
    DC_ROUTINE(0x123560, "DistVector__FPf", leaf, f0) { retThroughV0(call, length(*call.quad(0))); }

    // float DistVector(float *a, float *b): the distance from a to b.
    DC_ROUTINE(0x123590, "DistVector__FPfPf", leaf, f0) { retThroughV0(call, distance(*call.quad(0), *call.quad(1))); }

    // float vuabs(float *v): the same as DistVector(v), a second copy of the code.
    DC_ROUTINE(0x13b450, "vuabs__FPf", leaf, f0) { retThroughV0(call, length(*call.quad(0))); }

    // void VectorMax(float *out, float *a, float *b, float *c, float *d).
    DC_ROUTINE(0x122ff0, "VectorMax__FPfPfPfPfPf", leaf, none)
    {
        *call.quad(0) = max(max(max(*call.quad(1), *call.quad(2)), *call.quad(3)), *call.quad(4));
    }

    // void VectorMin(float *out, float *a, float *b, float *c, float *d).
    DC_ROUTINE(0x123040, "VectorMin__FPfPfPfPfPf", leaf, none)
    {
        *call.quad(0) = min(min(min(*call.quad(1), *call.quad(2)), *call.quad(3)), *call.quad(4));
    }

    // void VectorMaxMin(float *max, float *min, float *a, float *b).
    DC_ROUTINE(0x123070, "VectorMaxMin__FPfPfPfPf", leaf, none)
    {
        const Vec4 a = *call.quad(2), b = *call.quad(3);
        *call.quad(0) = max(a, b);
        *call.quad(1) = min(a, b);
    }

    // void VectorMaxMin(float *max, float *min, float *a, float *b, float *c).
    DC_ROUTINE(0x123090, "VectorMaxMin__FPfPfPfPfPf", leaf, none)
    {
        const Vec4 a = *call.quad(2), b = *call.quad(3), c = *call.quad(4);
        *call.quad(0) = max(max(a, b), c);
        *call.quad(1) = min(min(a, b), c);
    }

    // void VectorMaxMin(float *max, float *min, float *a, float *b, float *c, float *d).
    DC_ROUTINE(0x1230c0, "VectorMaxMin__FPfPfPfPfPfPf", leaf, none)
    {
        const Vec4 a = *call.quad(2), b = *call.quad(3), c = *call.quad(4), d = *call.quad(5);
        *call.quad(0) = max(max(max(a, b), c), d);
        *call.quad(1) = min(min(min(a, b), c), d);
    }

    // void sceVu0CameraMatrix(m, p, zd, yd): the view matrix of an eye at p looking along zd with yd up, through the
    // library's own steps (guest code each: UnitMatrix, OuterProduct, Normalize twice, OuterProduct, TransMatrix,
    // InversMatrix) on a matrix at the frame's bottom and two rows of it (+ 0x40, + 0x20). The library saves and moves
    // the registers 64 bits at a time (sd, daddu): s4 m, s3 p, s2 zd, s1 yd, s0 the row being built.
    DC_ROUTINE(0x121bb8, "sceVu0CameraMatrix", calls, none)
    {
        auto &r = call.ctx->r;
        auto d = [&](int to, uint64_t v) { r[to].ud[0] = v; };
        auto sx = [](uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); };
        auto at64 = [&](uint32_t o) -> uint64_t & { return *Ptr<uint64_t>{call.ram, call.sp() + o}; };
        auto sp = [&] { return r[29].ud[0]; };
        switch (call.from)
        {
        case 0x121bec: goto unit;
        case 0x121c00: goto across;
        case 0x121c0c: goto normal1;
        case 0x121c1c: goto normal2;
        case 0x121c2c: goto up;
        case 0x121c3c: goto moved;
        case 0x121c48: goto done;
        default: break;
        }
        d(29, sx(call.sp() - 0xb0));
        at64(0x90) = r[20].ud[0], d(20, r[4].ud[0]);
        at64(0x80) = r[19].ud[0];
        at64(0x70) = r[18].ud[0], d(19, r[5].ud[0]);
        at64(0x60) = r[17].ud[0], d(18, r[6].ud[0]);
        d(17, r[7].ud[0]);
        at64(0x50) = r[16].ud[0];
        at64(0xa0) = r[31].ud[0];
        d(4, sp());
        if (call.callGuest(8, 0x1218a8, 0x121bec)) // sceVu0UnitMatrix(work)
            return;
    unit:
        d(16, sx(call.sp() + 0x40));
        d(5, r[17].ud[0]), d(4, r[16].ud[0]), d(6, r[18].ud[0]);
        if (call.callGuest(8, 0x121600, 0x121c00)) // sceVu0OuterProduct(work + 0x40, yd, zd)
            return;
    across:
        d(5, r[16].ud[0]), d(4, sp());
        if (call.callGuest(8, 0x121648, 0x121c0c)) // sceVu0Normalize(work, work + 0x40)
            return;
    normal1:
        d(16, sx(call.sp() + 0x20));
        d(5, r[18].ud[0]), d(4, r[16].ud[0]);
        if (call.callGuest(8, 0x121648, 0x121c1c)) // sceVu0Normalize(work + 0x20, zd)
            return;
    normal2:
        d(5, r[16].ud[0]), d(4, sx(call.sp() + 0x10)), d(6, sp());
        if (call.callGuest(8, 0x121600, 0x121c2c)) // sceVu0OuterProduct(work + 0x10, work + 0x20, work)
            return;
    up:
        d(6, r[19].ud[0]), d(4, sp()), d(5, sp());
        if (call.callGuest(8, 0x121800, 0x121c3c)) // sceVu0TransMatrix(work, work, p)
            return;
    moved:
        d(4, r[20].ud[0]), d(5, sp());
        if (call.callGuest(8, 0x1216c8, 0x121c48)) // sceVu0InversMatrix(m, work)
            return;
    done:
        d(31, at64(0xa0));
        d(20, at64(0x90)), d(19, at64(0x80)), d(18, at64(0x70)), d(17, at64(0x60)), d(16, at64(0x50));
        d(29, sx(call.sp() + 0xb0));
    }
    DC_RESUMES(0x121bb8, 0x121bec, 0x121c00, 0x121c0c, 0x121c1c, 0x121c2c, 0x121c3c, 0x121c48);

    // void sceVu0RotMatrixY(float out[4][4], float m[4][4], float angle): m turned about y. The angle goes to
    // _sceVu0ecossin as pi/2 - angle (pi/2 + angle when negative, a3 1), which leaves cos and sin in vf5's fields; the
    // rotation's rows are built in vf6-vf9 (vf4's z, w zeroed) and every row of m goes through them as ApplyMatrix
    // does. Registers as the original's: ra kept in a2 across the call, t0/vf6 the angle's bits, a3 the rows left, a0
    // and a1 past the end; the loop's head 0x121B10.
    DC_ROUTINE(0x121a98, "sceVu0RotMatrixY", calls, none)
    {
        auto &r = call.ctx->r;
        auto &vf = call.ctx->vu0_vf;
        switch (call.from)
        {
        case 0x121adc: goto rotation;
        case 0x121b10: goto row;
        default: break;
        }
        {
            call.ctx->fu[0] = 0;
            const bool negative = ps2::less(call.farg(0), 0.0f);
            call.leaveCondition(negative);
            r[1].ud[0] = 0x3fc90fdb;
            call.ctx->fu[0] = 0x3fc90fdb;
            const float quarter = ps2::value(0x3fc90fdb);
            if (negative)
                call.leaveF(12, ps2::add(quarter, call.farg(0))), r[7].ud[0] = 1;
            else
                call.leaveF(12, ps2::sub(quarter, call.farg(0))), r[7].ud[0] = 0;
            r[8].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(call.ctx->fu[12])));
            std::memcpy(&vf[6], &r[8], 16);
            r[6].ud[0] = r[31].ud[0];
            if (call.callGuest(8, 0x1218d0, 0x121adc)) // _sceVu0ecossin
                return;
        }
    rotation:
        r[31].ud[0] = r[6].ud[0];
        vf[6] = vf[5], vf[7] = vf[5], vf[8] = vf[5], vf[9] = vf[5];
        vf[7].f[1] = vu::add(vf[5].f[1], 1.0f);
        vf[9].f[3] = vu::add(vf[5].f[3], 1.0f);
        vf[4].f[2] = vu::sub(vf[4].f[2], vf[4].f[2]);
        vf[4].f[3] = vu::sub(vf[4].f[3], vf[4].f[3]);
        vf[6].f[2] = vu::sub(vf[5].f[2], vf[4].f[0]);
        vf[6].f[0] = vu::add(vf[5].f[0], vf[4].f[1]);
        vf[8].f[0] = vu::add(vf[5].f[0], vf[4].f[0]);
        vf[8].f[2] = vu::add(vf[5].f[2], vf[4].f[1]);
        r[7].ud[0] = 4;
    row:
        {
            Mat4 m;
            for (int i = 0; i < 4; ++i)
                std::memcpy(&m.row[i], &vf[6 + i], 16);
            Vec4 p = *Ptr<Vec4>{call.ram, r[5].uw[0] & ~15u};
            call.leaveVf(4, &p);
            const Vec4 q = apply(m, p);
            call.leaveVf(5, &q);
            *Ptr<Vec4>{call.ram, r[4].uw[0] & ~15u} = q;
        }
        r[7].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(r[7].uw[0] - 1)));
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(r[5].uw[0] + 16)));
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(r[4].uw[0] + 16)));
        if (r[7].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x121b10))
                return;
            goto row;
        }
    }
    DC_RESUMES(0x121a98, 0x121adc, 0x121b10);

    // mwInit(): it calls __initialize_cpp_rts.
    DC_ROUTINE(0x122da0, "mwInit", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x122dd0: goto L122dd0;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x2a1010;
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x2a1064;
        r[2].ud[0] = 0x2a0000;
        r[6].ud[0] = 0x2a17b0;
        r[2].ud[0] = 0x2a0000;
        r[7].ud[0] = 0x2a17b0;
        if (call.callGuest(8, 0x122960, 0x122dd0)) // __initialize_cpp_rts
            return;
    L122dd0:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x122da0, 0x122dd0);

    // mwOverlayInit(): it calls FlushCache, memset, __initialize_cpp_rts.
    DC_ROUTINE(0x122de0, "mwOverlayInit", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x122e14: goto L122e14;
        case 0x122e34: goto L122e34;
        case 0x122e4c: goto L122e4c;
        default: break;
        }
        call.open(0x50, saves);
        r[19] = r[5];
        r[16] = r[4];
        r[17] = r[4];
        r[18].ud[0] = sx(word(call, r[4].uw[0] + 0x14));
        r[4].ud[0] = 2;
        if (call.callGuest(8, 0x1145a0, 0x122e14)) // FlushCache
            return;
    L122e14:
        if (r[18].ud[0] == 0)
            goto L122e34;
        r[16].ud[0] = sx(r[16].uw[0] + r[19].uw[0]);
        r[4] = r[16];
        r[5] = {};
        r[6] = r[18];
        if (call.callGuest(8, 0x103568, 0x122e34)) // memset
            return;
    L122e34:
        r[4].ud[0] = sx(word(call, r[17].uw[0] + 0x18));
        r[5].ud[0] = sx(word(call, r[17].uw[0] + 0x1c));
        r[6] = {};
        r[7] = {};
        if (call.callGuest(8, 0x122960, 0x122e4c)) // __initialize_cpp_rts
            return;
    L122e4c:
        goto out;
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x122de0, 0x122e14, 0x122e34, 0x122e4c);

    // MWNotifyOverlayLoaded(): a leaf (no calls).
    DC_ROUTINE(0x122e70, "MWNotifyOverlayLoaded", leaf, v0)
    {
        return;
    }

    // mwBload(): it calls sceOpen, sceLseek, sceRead, sceClose.
    DC_ROUTINE(0x122e80, "mwBload", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x122ea8: goto L122ea8;
        case 0x122ec8: goto L122ec8;
        case 0x122ee0: goto L122ee0;
        case 0x122efc: goto L122efc;
        case 0x122f14: goto L122f14;
        default: break;
        }
        call.open(0x40, saves);
        r[18] = r[5];
        r[17] = {};
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x117e18, 0x122ea8)) // sceOpen
            return;
    L122ea8:
        r[16] = r[2];
        if (sd(r[16].ud[0]) < 0)
            goto L122ee0;
        r[4] = r[16];
        r[5] = {};
        r[6].ud[0] = 2;
        if (call.callGuest(8, 0x1180d0, 0x122ec8)) // sceLseek
            return;
    L122ec8:
        r[17] = r[2];
        r[4] = r[16];
        r[5] = {};
        r[6] = {};
        if (call.callGuest(8, 0x1180d0, 0x122ee0)) // sceLseek
            return;
    L122ee0:
        if (sd(r[17].ud[0]) <= 0)
            goto L122f00;
        r[4] = r[16];
        r[5] = r[18];
        r[6] = r[17];
        if (call.callGuest(8, 0x1182b8, 0x122efc)) // sceRead
            return;
    L122efc:
        r[17] = r[2];
    L122f00:
        if (sd(r[16].ud[0]) < 0)
            goto L122f14;
        r[4] = r[16];
        if (call.callGuest(8, 0x117fd8, 0x122f14)) // sceClose
            return;
    L122f14:
        r[2] = r[17];
        goto out;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x122e80, 0x122ea8, 0x122ec8, 0x122ee0, 0x122efc, 0x122f14);

    // mwLoadOverlay(): it calls mwBload, MWNotifyOverlayLoaded, mwOverlayInit.
    DC_ROUTINE(0x122f40, "mwLoadOverlay", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x122f64: goto L122f64;
        case 0x122f7c: goto L122f7c;
        case 0x122f8c: goto L122f8c;
        default: break;
        }
        call.open(0x40, saves);
        r[18] = r[5];
        r[17] = {};
        if (call.callGuest(8, 0x122e80, 0x122f64)) // mwBload
            return;
    L122f64:
        r[16] = r[2];
        if (sd(r[16].ud[0]) <= 0)
            goto L122f90;
        r[4] = r[18];
        if (call.callGuest(8, 0x122e70, 0x122f7c)) // MWNotifyOverlayLoaded
            return;
    L122f7c:
        r[4] = r[18];
        r[5] = r[16];
        if (call.callGuest(8, 0x122de0, 0x122f8c)) // mwOverlayInit
            return;
    L122f8c:
        r[17].ud[0] = 1;
    L122f90:
        r[2] = r[17];
        goto out;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x122f40, 0x122f64, 0x122f7c, 0x122f8c);

    // VectorMax(float *, float *, float *): a leaf (no calls).
    DC_ROUTINE(0x122fb0, "VectorMax__FPfPfPf", leaf, v0)
    {
        auto &vf = call.ctx->vu0_vf;
        auto &r = call.ctx->r;
        lq(call.ram, r[5].uw[0], &vf[15]);
        lq(call.ram, r[6].uw[0], &vf[16]);
        bozo::vu0::max(vf[18], vf[15], vf[16], 15);
        sq(call.ram, r[4].uw[0], &vf[18]);
        return;
    }

    // VectorMax(float *, float *, float *, float *): a leaf (no calls).
    DC_ROUTINE(0x122fd0, "VectorMax__FPfPfPfPf", leaf, v0)
    {
        auto &vf = call.ctx->vu0_vf;
        auto &r = call.ctx->r;
        lq(call.ram, r[5].uw[0], &vf[15]);
        lq(call.ram, r[6].uw[0], &vf[16]);
        lq(call.ram, r[7].uw[0], &vf[17]);
        bozo::vu0::max(vf[18], vf[15], vf[16], 15);
        bozo::vu0::max(vf[19], vf[18], vf[17], 15);
        sq(call.ram, r[4].uw[0], &vf[19]);
        return;
    }

    // VectorMin(float *, float *, float *): a leaf (no calls).
    DC_ROUTINE(0x123020, "VectorMin__FPfPfPf", leaf, v0)
    {
        auto &vf = call.ctx->vu0_vf;
        auto &r = call.ctx->r;
        lq(call.ram, r[5].uw[0], &vf[15]);
        lq(call.ram, r[6].uw[0], &vf[16]);
        bozo::vu0::mini(vf[18], vf[15], vf[16], 15);
        sq(call.ram, r[4].uw[0], &vf[18]);
        return;
    }

    // PlaneNormal(float *, float *, float *, float *): a leaf (no calls).
    DC_ROUTINE(0x123100, "PlaneNormal__FPfPfPfPf", leaf, v0)
    {
        auto &vf = call.ctx->vu0_vf;
        auto &acc = call.ctx->vu0_acc;
        auto &r = call.ctx->r;
        lq(call.ram, r[5].uw[0], &vf[15]);
        lq(call.ram, r[6].uw[0], &vf[16]);
        lq(call.ram, r[7].uw[0], &vf[17]);
        bozo::vu0::sub(call.ctx, vf[10], vf[16], vf[15], 15);
        bozo::vu0::sub(call.ctx, vf[11], vf[17], vf[15], 15);
        bozo::vu0::opmula(call.ctx, acc, vf[10], vf[11]);
        bozo::vu0::opmsub(call.ctx, vf[12], acc, vf[11], vf[10]);
        sq(call.ram, r[4].uw[0], &vf[12]);
        return;
    }

    // DistPlanePoint(float *, float *, float *): it calls sceVu0SubVector, sceVu0InnerProduct.
    DC_ROUTINE(0x123130, "DistPlanePoint__FPfPfPf", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x123158: goto L123158;
        case 0x123168: goto L123168;
        default: break;
        }
        call.open(0x30, saves);
        r[16] = r[4];
        r[2] = r[5];
        r[4].ud[0] = sx(call.sp() + 0x20);
        r[5] = r[6];
        r[6] = r[2];
        if (call.callGuest(8, 0x1217b8, 0x123158)) // sceVu0SubVector
            return;
    L123158:
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x20);
        if (call.callGuest(8, 0x121620, 0x123168)) // sceVu0InnerProduct
            return;
    L123168:
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x123130, 0x123158, 0x123168);

    // VectorInterpolate(float *, float *, float *, float, int): it calls sceVu0SubVector.
    DC_ROUTINE(0x123840, "VectorInterpolate__FPfPfPffi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {19, 0x40}, {18, 0x30}, {17, 0x20},
                                                                    {16, 0x10}};
        switch (call.from)
        {
        case 0x123884: goto L123884;
        case 0x1238ac: goto L1238ac;
        case 0x123974: goto L123974;
        default: break;
        }
        call.open(0x70, saves);
        word(call, call.sp()) = f[20];
        r[18] = r[4];
        r[17] = r[5];
        r[16] = r[6];
        f[20] = f[12];
        r[19] = r[7];
        r[4].ud[0] = sx(call.sp() + 0x60);
        r[5] = r[16];
        r[6] = r[17];
        if (call.callGuest(8, 0x1217b8, 0x123884)) // sceVu0SubVector
            return;
    L123884:
        r[3].ud[0] = 1;
        if (r[19].ud[0] == r[3].ud[0])
            goto L123968;
        if (r[19].ud[0] == 0)
            goto L1238a0;
        goto L1239a8;
    L1238a0:
        r[4] = {};
        goto L123954;
    L1238ac:
        r[5].ud[0] = sx(r[4].uw[0] << 2);
        r[3].ud[0] = sx(r[5].uw[0] + call.sp());
        f[2] = word(call, r[3].uw[0] + 0x60);
        f[1] = f[2];
        f[0] = 0;
        {
            const bool c = bozo::ps2f::lt(f[2], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L1238e0;
        }
        f[1] = f[2] ^ 0x80000000;
        goto L1238e0;
    L1238e0:
        {
            const bool c = bozo::ps2f::lt(f[1], f[20]);
            call.leaveCondition(c);
            if (!c)
                goto L123908;
        }
        r[3].ud[0] = sx(r[16].uw[0] + r[5].uw[0]);
        f[0] = word(call, r[3].uw[0]);
        r[3].ud[0] = sx(r[18].uw[0] + r[5].uw[0]);
        word(call, r[3].uw[0]) = f[0];
        goto L123950;
    L123908:
        f[0] = 0;
        {
            const bool c = bozo::ps2f::lt(f[2], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L12393c;
        }
        r[3].ud[0] = sx(r[17].uw[0] + r[5].uw[0]);
        f[0] = word(call, r[3].uw[0]);
        f[0] = bozo::fsub(call.ctx, f[0], f[20]);
        r[3].ud[0] = sx(r[18].uw[0] + r[5].uw[0]);
        word(call, r[3].uw[0]) = f[0];
        goto L123950;
    L12393c:
        r[3].ud[0] = sx(r[17].uw[0] + r[5].uw[0]);
        f[0] = word(call, r[3].uw[0]);
        f[0] = bozo::fadd(call.ctx, f[20], f[0]);
        r[3].ud[0] = sx(r[18].uw[0] + r[5].uw[0]);
        word(call, r[3].uw[0]) = f[0];
    L123950:
        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
    L123954:
        r[3].ud[0] = sd(r[4].ud[0]) < 3 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1238ac))
                return;
            goto L1238ac;
        }
        goto L1239a8;
    L123968:
        r[4] = {};
        goto L12399c;
    L123974:
        r[5].ud[0] = sx(r[4].uw[0] << 2);
        r[3].ud[0] = sx(r[17].uw[0] + r[5].uw[0]);
        f[1] = word(call, r[3].uw[0]);
        r[3].ud[0] = sx(r[5].uw[0] + call.sp());
        f[0] = word(call, r[3].uw[0] + 0x60);
        f[0] = bozo::fdiv(call.ctx, f[0], f[20]);
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        r[3].ud[0] = sx(r[18].uw[0] + r[5].uw[0]);
        word(call, r[3].uw[0]) = f[0];
        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
    L12399c:
        r[3].ud[0] = sd(r[4].ud[0]) < 3 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x123974))
                return;
            goto L123974;
        }
    L1239a8:
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0x70, saves);
    }
    DC_RESUMES(0x123840, 0x123884, 0x1238ac, 0x123974);

    // AngleInterpolate(float, float, float, int): a leaf (no calls).
    DC_ROUTINE(0x1239d0, "AngleInterpolate__Ffffi", leaf, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        f[1] = bozo::fsub(call.ctx, f[13], f[12]);
        f[0] = gpWord(call, -0x7f50);
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L1239f0;
        }
        f[0] = gpWord(call, -0x7f20);
        f[1] = bozo::fsub(call.ctx, f[1], f[0]);
    L1239f0:
        f[0] = gpWord(call, -0x7f1c);
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L123a0c;
        }
        f[0] = gpWord(call, -0x7f18);
        f[1] = bozo::fadd(call.ctx, f[1], f[0]);
    L123a0c:
        f[2] = 0;
        if (r[4].ud[0] != 0)
            goto L123a54;
        {
            const bool c = bozo::ps2f::lt(f[1], f[2]);
            call.leaveCondition(c);
            if (!c)
                goto L123a34;
        }
        f[0] = f[1] ^ 0x80000000;
        goto L123a38;
    L123a34:
        f[0] = f[1];
    L123a38:
        {
            const bool c = bozo::ps2f::lt(f[0], f[14]);
            call.leaveCondition(c);
            if (!c)
                goto L123a54;
        }
        f[0] = f[13];
        goto L123b28;
    L123a54:
        r[2].ud[0] = 1;
        if (r[4].ud[0] == r[2].ud[0])
            goto L123ae8;
        if (r[4].ud[0] == 0)
            goto L123a70;
        goto L123aec;
    L123a70:
        f[0] = 0;
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L123aa8;
        }
        {
            const bool c = bozo::ps2f::lt(f[14], f[1]);
            call.leaveCondition(c);
            if (!c)
                goto L123aa4;
        }
        f[0] = f[13];
        goto L123b28;
    L123aa4:
        f[2] = bozo::fsub(call.ctx, f[2], f[14]);
    L123aa8:
        f[0] = 0;
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L123aec;
        }
        {
            const bool c = bozo::ps2f::le(f[14], f[1]);
            call.leaveCondition(c);
            if (c)
                goto L123adc;
        }
        f[0] = f[13];
        goto L123b28;
    L123adc:
        f[2] = bozo::fadd(call.ctx, f[2], f[14]);
        goto L123aec;
    L123ae8:
        f[2] = bozo::fdiv(call.ctx, f[1], f[14]);
    L123aec:
        f[0] = bozo::fadd(call.ctx, f[12], f[2]);
        f[1] = gpWord(call, -0x7f50);
        {
            const bool c = bozo::ps2f::le(f[0], f[1]);
            call.leaveCondition(c);
            if (c)
                goto L123b0c;
        }
        f[1] = gpWord(call, -0x7f18);
        f[0] = bozo::fsub(call.ctx, f[0], f[1]);
    L123b0c:
        f[1] = gpWord(call, -0x7f14);
        {
            const bool c = bozo::ps2f::le(f[0], f[1]);
            call.leaveCondition(c);
            if (!c)
                goto L123b28;
        }
        f[1] = gpWord(call, -0x7f10);
        f[0] = bozo::fadd(call.ctx, f[0], f[1]);
    L123b28:
        return;
    }

    // CCharacter::StopCloth(int): a leaf (no calls).
    DC_ROUTINE(0x13b390, "StopCloth__10CCharacterFi", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x13b39c: goto L13b39c;
        default: break;
        }
        r[6] = {};
        goto L13b3c0;
    L13b39c:
        r[5].ud[0] = sx(r[6].uw[0] << 2);
        r[3].ud[0] = sx(word(call, r[4].uw[0] + 0xc74));
        r[3].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
        r[5].ud[0] = sx(word(call, r[3].uw[0]));
        if (r[5].ud[0] == 0)
            goto L13b3bc;
        r[3].ud[0] = 1;
        word(call, r[5].uw[0] + 0x38) = r[3].uw[0];
    L13b3bc:
        r[6].ud[0] = sx(r[6].uw[0] + 0x1);
    L13b3c0:
        r[3].ud[0] = sd(r[6].ud[0]) < 4 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x13b39c))
                return;
            goto L13b39c;
        }
        return;
    }
    DC_RESUMES(0x13b390, 0x13b39c);

    // CWind::SetDir(float *): it calls sceVu0Normalize.
    DC_ROUTINE(0x13b480, "SetDir__5CWindFPf", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x13b494: goto L13b494;
        default: break;
        }
        call.open(0x10, saves);
        r[4].ud[0] = sx(r[4].uw[0] + 0x10);
        if (call.callGuest(8, 0x121648, 0x13b494)) // sceVu0Normalize
            return;
    L13b494:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x13b480, 0x13b494);

    // CFrame::PickUpNearPoly(CCPoly *, const CBoxVu0 &): it calls CFrame::GetLWMatrix, CFrame::GetInverseMatrix,
    // ApplyMatrixN, VectorMaxMin, pre_trance_normal, trance_normal, CFrame::PickUpNearPoly.
    DC_ROUTINE(0x12a390, "PickUpNearPoly__6CFrameFP6CCPolyRC7CBoxVu0", calls, v0)
    {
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
        r[3].ud[0] = sx(word(call, r[4].uw[0]));
        r[2].ud[0] = 4;
        if (r[3].ud[0] != r[2].ud[0])
            goto L12a3dc;
        r[2] = {};
        goto L12a5e0;
    L12a3dc:
        r[2].ud[0] = sx(word(call, r[20].uw[0] + 0x4));
        if (r[2].ud[0] == 0)
            goto L12a578;
        r[2].ud[0] = r[3].ud[0] & 0x1;
        if (r[2].ud[0] == 0)
            goto L12a578;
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
        r[4].ud[0] = sx(word(call, r[20].uw[0] + 0x4));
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
    L12a578:
        r[2].ud[0] = sx(word(call, r[20].uw[0]));
        r[2].ud[0] = r[2].ud[0] & 0x2;
        if (r[2].ud[0] != 0)
            goto L12a5dc;
        r[17].ud[0] = sx(word(call, r[20].uw[0] + 0x138));
        goto L12a5d4;
    L12a594:
        r[2].ud[0] = sx(word(call, r[20].uw[0]));
        r[2].ud[0] = r[2].ud[0] & 0x4;
        if (r[2].ud[0] != 0)
            goto L12a5cc;
        r[4] = r[17];
        r[5] = r[8];
        r[6] = r[18];
        if (call.callGuest(8, 0x12a390, 0x12a5b8)) // CFrame::PickUpNearPoly
            return;
    L12a5b8:
        r[16].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[16].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[8].ud[0] = sx(r[19].uw[0] + r[2].uw[0]);
    L12a5cc:
        r[17].ud[0] = sx(word(call, r[17].uw[0] + 0x13c));
    L12a5d4:
        if (r[17].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x12a594))
                return;
            goto L12a594;
        }
    L12a5dc:
        r[2] = r[16];
    L12a5e0:
        lq(call.ram, (call.sp() + 0x50), &r[31]);
        lq(call.ram, (call.sp() + 0x40), &r[20]);
        lq(call.ram, (call.sp() + 0x30), &r[19]);
        lq(call.ram, (call.sp() + 0x20), &r[18]);
        lq(call.ram, (call.sp() + 0x10), &r[17]);
        lq(call.ram, call.sp(), &r[16]);
        r[29].ud[0] = sx(call.sp() + 0x220);
        return;
    }
    DC_RESUMES(0x12a390, 0x12a400, 0x12a40c, 0x12a430, 0x12a4b0, 0x12a4d0, 0x12a4f0, 0x12a510, 0x12a52c, 0x12a540,
               0x12a564, 0x12a54c, 0x12a5b8, 0x12a594);

    // sceGsSetHalfOffset(): a leaf (no calls).
    DC_ROUTINE(0x113e48, "sceGsSetHalfOffset", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = dword(call, r[4].uw[0] + 0x30);
        r[5].ud[0] = sx(r[5].uw[0] << 16);
        r[6].ud[0] = sx(r[6].uw[0] << 16);
        r[5].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[5].uw[0]) >> 16));
        r[3].ud[0] = r[2].ud[0] >> 16;
        r[6].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[6].uw[0]) >> 16));
        r[2].ud[0] = r[2].ud[0] >> 48;
        r[3].ud[0] = r[3].ud[0] & 0x7ff;
        r[2].ud[0] = r[2].ud[0] & 0x7ff;
        r[3].ud[0] = r[3].ud[0] << 32;
        r[3].ud[0] = static_cast<uint64_t>(sd(r[3].ud[0]) >> 32);
        r[2].ud[0] = r[2].ud[0] << 32;
        r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
        r[6].ud[0] = r[6].ud[0] << 48;
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        r[5].ud[0] = r[5].ud[0] << 48;
        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
        r[2].ud[0] = r[2].ud[0] >> 1;
        r[6].ud[0] = static_cast<uint64_t>(sd(r[6].ud[0]) >> 48);
        r[5].ud[0] = static_cast<uint64_t>(sd(r[5].ud[0]) >> 48);
        r[3].ud[0] = r[3].ud[0] >> 1;
        r[6].ud[0] = r[6].ud[0] - r[2].ud[0];
        r[5].ud[0] = r[5].ud[0] - r[3].ud[0];
        r[2].ud[0] = r[6].ud[0] << 4;
        r[7].ud[0] = sx(r[7].uw[0] << 16);
        {
            const bool c = r[7].ud[0] == 0;
            r[5].ud[0] = r[5].ud[0] << 4;
            if (c)
                goto L113ec0;
        }
        r[2].ud[0] = r[2].ud[0] + 0x8;
        r[2].ud[0] = r[2].ud[0] << 32;
        goto L113ec4;
    L113ec0:
        r[2].ud[0] = r[6].ud[0] << 36;
    L113ec4:
        r[2].ud[0] = r[5].ud[0] | r[2].ud[0];
        dword(call, r[4].uw[0] + 0x20) = r[2].ud[0];
        return;
    }
}
