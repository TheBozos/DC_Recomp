// CFrame: a node of a model's hierarchy (its local transform, its world matrix; methods at 0x127bf0.. in
// SCUS_971.11), and the quaternion to matrix conversion it uses.
#include "vector.h"

#include "dc/decomp/ps2float.h"
#include "dc/decomp/routine.h"

#include <cstddef>
#include <cstdint>

namespace dc::game
{
    using namespace decomp;

    struct CFrame
    {
        uint8_t unknown000[0x190];
        Mat4 inverse;           // + 0x190: GetInverseMatrix's result
        Mat4 local;             // + 0x1D0: the local matrix (SetTransMatrix: rotation from a quaternion, row 3 kept)
        Vec4 scale;             // + 0x210 (x, y, z)
        Vec4 position;          // + 0x220 (x, y, z)
        float rotation[3];      // + 0x230: Euler angles
        uint32_t unknown23c;
        uint32_t matrixValid;   // + 0x240: cleared when the transform changes
        uint32_t noRotation;    // + 0x244: GetRotation(float *) gives zeros while set
        uint32_t rotType;       // + 0x248: SetRotType's type; bit 0 also set when the rotation changes
        uint32_t touched;       // + 0x24C: set by every setter
    };
    static_assert(offsetof(CFrame, local) == 0x1D0);
    static_assert(offsetof(CFrame, position) == 0x220);
    static_assert(offsetof(CFrame, matrixValid) == 0x240);
    static_assert(offsetof(CFrame, touched) == 0x24C);

    namespace
    {
        // A float compared with c.eq.s; f0 and the condition bit left as the original's last compare leaves them.
        bool same(const Call &call, float now, float wanted)
        {
            const bool c = ps2::equal(now, wanted);
            call.leaveCondition(c);
            return c;
        }

        // void QuatToMat(float *q, float m[4][4]): the rotation matrix of the unit quaternion q (w, x, y, z), the
        // FPU's arithmetic. Leaves f0-f11 and v1 as the original.
        void quatToMat(const Call &call, const float *q, float *m)
        {
            using ps2::add, ps2::sub, ps2::mul;
            const float w = q[0], x = q[1], y = q[2], z = q[3];
            const float x2 = add(x, x), y2 = add(y, y), z2 = add(z, z);
            const float xx = mul(x, x2), xy = mul(x, y2), xz = mul(x, z2), yy = mul(y, y2), yz = mul(y, z2), zz = mul(z, z2);
            const float wx = mul(w, x2), wy = mul(w, y2), wz = mul(w, z2);
            m[0] = sub(1.0f, add(yy, zz)), m[4] = sub(xy, wz), m[8] = add(xz, wy), m[12] = 0.0f;
            m[1] = add(xy, wz), m[5] = sub(1.0f, add(xx, zz)), m[9] = sub(yz, wx), m[13] = 0.0f;
            m[2] = sub(xz, wy), m[6] = add(yz, wx), m[10] = sub(1.0f, add(xx, yy)), m[14] = 0.0f;
            m[3] = m[7] = m[11] = 0.0f, m[15] = 1.0f;
            call.leaveF(0, m[10]), call.leaveF(1, 1.0f), call.leaveF(2, wx), call.leaveF(3, wy), call.leaveF(4, wz);
            call.leaveF(5, xx), call.leaveF(6, yy), call.leaveF(7, yz), call.leaveF(8, xy), call.leaveF(9, xz);
            call.leaveF(10, zz), call.leaveF(11, w);
            call.leave(3, 0x3f800000u);
        }
    }

    DC_ROUTINE(0x127bf0, "QuatToMat__FPfPA4_f", leaf, none)
    {
        quatToMat(call, reinterpret_cast<const float *>(at(call.ram, call.arg(0), 16)),
                  reinterpret_cast<float *>(at(call.ram, call.arg(1), 64)));
    }

    // void CFrame::SetTransMatrix(float *q): the local rotation from the quaternion q, its translation row kept.
    DC_ROUTINE(0x1285a0, "SetTransMatrix__6CFrameFPf", calls, none)
    {
        CFrame &frame = *call.ptr<CFrame>(0);
        const uint32_t self = call.arg(0), q = call.arg(1);
        frame.matrixValid = 0;
        const Vec4 translation = frame.local.row[3];
        call.leaveCopy(6, 4); // this, kept in a2 across the call
        call.leaveCopy(4, 5); // QuatToMat(q, &local)
        call.leave(5, self + offsetof(CFrame, local));
        call.charge(8);
        quatToMat(call, reinterpret_cast<const float *>(at(call.ram, q, 16)), &frame.local.row[0].x);
        frame.local.row[3] = translation;
        call.leaveQuad(3, &translation); // the row, through a stack copy and v1
    }

    // void CFrame::SetPosition(float x, float y, float z), SetPosition(float *): a new position invalidates the
    // matrix; the same one does nothing (but `touched`).
    DC_ROUTINE(0x127e80, "SetPosition__6CFrameFfff", leaf, none)
    {
        CFrame &frame = *call.ptr<CFrame>(0);
        const float x = call.farg(0), y = call.farg(1), z = call.farg(2);
        frame.touched = 1;
        call.leave(3, 1);
        bool unchanged = same(call, frame.position.x, x);
        call.leaveF(0, frame.position.x);
        if (unchanged)
            unchanged = same(call, frame.position.y, y), call.leaveF(0, frame.position.y);
        if (unchanged)
            unchanged = same(call, frame.position.z, z), call.leaveF(0, frame.position.z);
        if (!unchanged)
        {
            frame.position.x = x, frame.position.y = y, frame.position.z = z;
            frame.matrixValid = 0;
        }
    }
    DC_ROUTINE(0x127ee0, "SetPosition__6CFrameFPf", leaf, none)
    {
        CFrame &frame = *call.ptr<CFrame>(0);
        const float *p = reinterpret_cast<const float *>(at(call.ram, call.arg(1), 12));
        frame.touched = 1;
        call.leave(3, 1);
        call.leaveF(2, p[0]);
        bool unchanged = same(call, frame.position.x, p[0]);
        if (unchanged)
            call.leaveF(1, frame.position.y), unchanged = same(call, frame.position.y, p[1]);
        if (unchanged)
            call.leaveF(1, frame.position.z), unchanged = same(call, frame.position.z, p[2]);
        if (!unchanged)
        {
            frame.position.x = p[0], frame.position.y = p[1], frame.position.z = p[2];
            frame.matrixValid = 0;
        }
        call.leaveF(0, p[2]); // read again after the stores (the same value unless p overlaps the frame)
    }

    // void CFrame::SetScale(float x, float y, float z), SetScale(float *): as SetPosition, without `touched`.
    DC_ROUTINE(0x127f50, "SetScale__6CFrameFfff", leaf, none)
    {
        CFrame &frame = *call.ptr<CFrame>(0);
        const float x = call.farg(0), y = call.farg(1), z = call.farg(2);
        bool unchanged = same(call, frame.scale.x, x);
        call.leaveF(0, frame.scale.x);
        if (unchanged)
            unchanged = same(call, frame.scale.y, y), call.leaveF(0, frame.scale.y);
        if (unchanged)
            unchanged = same(call, frame.scale.z, z), call.leaveF(0, frame.scale.z);
        if (!unchanged)
        {
            frame.scale.x = x, frame.scale.y = y, frame.scale.z = z;
            frame.matrixValid = 0;
        }
    }
    DC_ROUTINE(0x127fb0, "SetScale__6CFrameFPf", leaf, none)
    {
        CFrame &frame = *call.ptr<CFrame>(0);
        const float *p = reinterpret_cast<const float *>(at(call.ram, call.arg(1), 12));
        call.leaveF(2, p[0]);
        bool unchanged = same(call, frame.scale.x, p[0]);
        if (unchanged)
            call.leaveF(1, frame.scale.y), unchanged = same(call, frame.scale.y, p[1]);
        if (unchanged)
            call.leaveF(1, frame.scale.z), unchanged = same(call, frame.scale.z, p[2]);
        if (!unchanged)
        {
            frame.scale.x = p[0], frame.scale.y = p[1], frame.scale.z = p[2];
            frame.matrixValid = 0;
        }
        call.leaveF(0, p[2]);
    }

    // void CFrame::GetRotation(float *out): the Euler angles (16 bytes, sceVu0CopyVector), or zeros.
    DC_ROUTINE(0x128e30, "GetRotation__6CFrameFPf", calls, none)
    {
        const CFrame &frame = *call.ptr<CFrame>(0);
        const uint32_t self = call.arg(0), out = call.arg(1);
        call.leaveCopy(6, 4);
        call.leave(3, frame.noRotation);
        if (frame.noRotation)
        {
            for (uint32_t i = 0; i < 4; ++i)
                *Ptr<uint32_t>{call.ram, out + 4 * i} = 0;
            return;
        }
        call.leaveCopy(4, 5);
        call.leave(5, self + offsetof(CFrame, rotation));
        call.charge(8);
        copyVector(call, out, self + offsetof(CFrame, rotation));
    }

    // void CFrame::SetRotType(int type): bit 1 of the type also sets bit 0.
    DC_ROUTINE(0x128e80, "SetRotType__6CFrameFi", leaf, none)
    {
        CFrame &frame = *call.ptr<CFrame>(0);
        frame.rotType = call.arg(1);
        const uint64_t bit = call.ctx->r[5].ud[0] & 2;
        call.leave64(3, bit);
        if (bit)
        {
            frame.rotType |= 1;
            call.leave(3, frame.rotType);
        }
    }

    // void CFrame::GetWorldPosition(float *out, float *local): local (w set to 1) through the frame's world matrix
    // (GetLWMatrix, guest code, into a matrix on the stack; then sceVu0ApplyMatrix).
    DC_ROUTINE(0x128d60, "GetWorldPosition__6CFrameFPfPf", calls, none)
    {
        constexpr uint32_t kGetLWMatrix = 0x1281b0, kApplyMatrix = 0x121588, kFrame = 0x70;
        const uint32_t self = call.arg(0), local = call.arg(2);
        const auto outRegister = call.ctx->r[5], localRegister = call.ctx->r[6]; // kept in s1, s0 across the call
        *Ptr<float>{call.ram, local + 0xc} = 1.0f;
        call.leave(2, 0x3f800000u);
        const uint32_t world = call.sp() - kFrame + 0x30;
        GuestCall(call, kGetLWMatrix, 0x128d8c, 8).arg(0, self).arg(1, world).frame(kFrame).run();
        call.ctx->r[4] = outRegister, call.ctx->r[6] = localRegister;
        call.leave(5, world);
        GuestCall(call, kApplyMatrix, 0x128da0, 8).frame(kFrame).run(); // a0-a2 already in place
    }

    // void CFrame::SetRotation(float x, float y, float z): Euler angles; a new rotation invalidates the matrix and
    // sets `changed` bit 0.
    DC_ROUTINE(0x128dc0, "SetRotation__6CFrameFfff", leaf, none)
    {
        CFrame &frame = *call.ptr<CFrame>(0);
        const float x = call.farg(0), y = call.farg(1), z = call.farg(2);
        frame.touched = 1;
        frame.noRotation = 0;
        frame.unknown23c = 0;
        call.leave(3, 1);
        bool unchanged = same(call, frame.rotation[0], x);
        call.leaveF(0, frame.rotation[0]);
        if (unchanged)
            unchanged = same(call, frame.rotation[1], y), call.leaveF(0, frame.rotation[1]);
        if (unchanged)
            unchanged = same(call, frame.rotation[2], z), call.leaveF(0, frame.rotation[2]);
        if (!unchanged)
        {
            frame.matrixValid = 0;
            frame.rotType |= 1;
            call.leave(3, frame.rotType);
            frame.rotation[0] = x, frame.rotation[1] = y, frame.rotation[2] = z;
        }
    }

    // float *CFrame::GetInverseMatrix(): the inverse of the frame's world matrix (GetLWMatrix, not decompiled, into
    // a matrix on the stack, then sceVu0InversMatrix), kept in the frame.
    DC_ROUTINE(0x128510, "GetInverseMatrix__6CFrameFv", calls, v0)
    {
        constexpr uint32_t kGetLWMatrix = 0x1281b0, kFrame = 0x60;
        const uint32_t self = call.arg(0), world = call.sp() - kFrame + 0x20;
        GuestCall(call, kGetLWMatrix, 0x12852c, 8).arg(0, self).arg(1, world).frame(kFrame).run();
        const uint32_t inverse = self + offsetof(CFrame, inverse);
        call.leave(4, inverse), call.leave(5, world);
        call.charge(8);
        inverseMatrix(call, inverse, world);
        call.ret(inverse);
    }
}
