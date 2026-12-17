// CFrame: a node of a model's hierarchy (its local transform, its world matrix; methods at 0x127bf0.. in
// SCUS_971.11), and the quaternion to matrix conversion it uses.
#include "strings.h"
#include "vector.h"

#include "dc/decomp/ps2float.h"
#include "dc/decomp/routine.h"

#include <cstddef>
#include <cstdint>
#include <initializer_list>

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
        if (call.from == 0x1285cc) // run on after QuatToMat: this in a2, the row on the stack
        {
            const uint32_t copy = call.sp() + 0x10;
            call.leave(3, copy);
            call.leaveQuad(3, at(call.ram, copy, 16));
            std::memcpy(&Ptr<CFrame>{call.ram, call.ctx->r[6].uw[0]}->local.row[3], at(call.ram, copy, 16), 16);
            return call.close(0x20, {{31, 0}});
        }
        CFrame &frame = *call.ptr<CFrame>(0);
        const uint32_t self = call.arg(0), q = call.arg(1);
        call.open(0x20, {{31, 0}});
        call.leaveCopy(6, 4); // this, kept in a2 across the call
        frame.matrixValid = 0;
        const uint32_t copy = call.sp() + 0x10; // the translation row, kept on the stack across the call
        std::memcpy(at(call.ram, copy, 16), &frame.local.row[3], 16);
        call.leave(3, copy);
        call.leaveCopy(4, 5); // QuatToMat(q, &local)
        call.leave(5, self + offsetof(CFrame, local));
        if (call.callSite(8, 0x127bf0, 0x1285cc))
            return;
        quatToMat(call, reinterpret_cast<const float *>(at(call.ram, q, 16)), &frame.local.row[0].x);
        call.leave(3, copy);
        call.leaveQuad(3, at(call.ram, copy, 16)); // the row back, through v1
        std::memcpy(&frame.local.row[3], at(call.ram, copy, 16), 16);
        call.close(0x20, {{31, 0}});
    }
    DC_RESUMES(0x1285a0, 0x1285cc);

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
        if (call.from == 0x128e70)
            return call.close(0x10, {{31, 0}});
        const CFrame &frame = *call.ptr<CFrame>(0);
        const uint32_t self = call.arg(0), out = call.arg(1);
        call.open(0x10, {{31, 0}});
        call.leaveCopy(6, 4);
        call.leave(3, frame.noRotation);
        if (frame.noRotation)
        {
            for (uint32_t i = 0; i < 4; ++i)
                *Ptr<uint32_t>{call.ram, out + 4 * i} = 0;
        }
        else
        {
            call.leaveCopy(4, 5);
            call.leave(5, self + offsetof(CFrame, rotation));
            if (call.callSite(8, 0x121830, 0x128e70))
                return;
            copyVector(call, out, self + offsetof(CFrame, rotation));
        }
        call.close(0x10, {{31, 0}});
    }
    DC_RESUMES(0x128e30, 0x128e70);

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
        constexpr uint32_t kGetLWMatrix = 0x1281b0, kApplyMatrix = 0x121588;
        switch (call.from)
        {
        case 0x128d8c: goto apply;
        case 0x128da0: goto done;
        default: break;
        }
        {
        const uint32_t local = call.arg(2);
        call.open(0x70, {{31, 0x20}, {17, 0x10}, {16, 0}});
        call.leaveCopy(17, 5), call.leaveCopy(16, 6); // out, local: kept across the call
        call.leave(2, 0x3f800000u);
        *Ptr<uint32_t>{call.ram, local + 0xc} = 0x3f800000u; // w = 1
        const uint32_t world = call.sp() + 0x30;
        call.leave(5, world); // GetLWMatrix(this, world)
        if (call.callGuest(8, kGetLWMatrix, 0x128d8c))
            return;
        }
    apply:
        call.leaveCopy(4, 17), call.leave(5, call.sp() + 0x30), call.leaveCopy(6, 16); // sceVu0ApplyMatrix(out, world, local)
        if (call.callGuest(8, kApplyMatrix, 0x128da0))
            return;
    done:
        call.close(0x70, {{31, 0x20}, {17, 0x10}, {16, 0}});
    }
    DC_RESUMES(0x128d60, 0x128d8c, 0x128da0);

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
        constexpr uint32_t kGetLWMatrix = 0x1281b0;
        switch (call.from)
        {
        case 0x12852c: goto invert;
        case 0x12853c: goto done;
        default: break;
        }
        call.open(0x60, {{31, 0x10}, {16, 0}});
        call.leaveCopy(16, 4); // this, kept across the call
        call.leave(5, call.sp() + 0x20); // GetLWMatrix(this, world)
        if (call.callGuest(8, kGetLWMatrix, 0x12852c))
            return;
    invert:
        call.leave(4, call.ctx->r[16].uw[0] + offsetof(CFrame, inverse)), call.leave(5, call.sp() + 0x20);
        if (call.callSite(8, 0x1216c8, 0x12853c))
            return;
        inverseMatrix(call, call.ctx->r[16].uw[0] + offsetof(CFrame, inverse), call.sp() + 0x20);
    done:
        call.ret(call.ctx->r[16].uw[0] + offsetof(CFrame, inverse));
        call.close(0x60, {{31, 0x10}, {16, 0}});
    }
    DC_RESUMES(0x128510, 0x12852c, 0x12853c);
    namespace
    {
        // CFrame *CFrame::SearchFrame(char *name), one level of it: this frame (+ 0x118 its name, StrCmp) or the first
        // of its children (+ 0x138 the first, + 0x13C the next) that has the name. The registers move as the
        // original's: t2 the frame, s0 the child, s1 the name (128 bits each, as its moves copy them). A level the
        // thread stopped in runs on from its label (`from`) with them; the levels above it run on at 0x128754 each.
        uint64_t word(const Call &call, uint32_t address)
        {
            return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(*Ptr<uint32_t>{call.ram, address})));
        }
        void searchFrame(const Call &call, uint32_t from)
        {
            auto &r = call.ctx->r;
            switch (from)
            {
            case 0x128724: goto named;
            case 0x128744: goto child;
            case 0x128754: goto searched;
            default: break;
            }
            call.open(0x30, {{31, 0x20}, {17, 0x10}, {16, 0}});
            r[10] = r[4], r[17] = r[5];
            call.leave(4, r[10].uw[0] + 0x118); // StrCmp(name, the name sought)
            if (call.callSite(8, 0x1285f0, 0x128724))
                return;
            strCmp(call);
            if (call.left())
                return;
        named:
            if (r[2].ud[0] != 0)
            {
                r[2] = r[10];
                goto done;
            }
            r[16].ud[0] = word(call, r[10].uw[0] + 0x138);
            while (r[16].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x128744))
                    return;
            child:
                r[4] = r[16], r[5] = r[17];
                if (call.callSite(8, 0x128700, 0x128754))
                    return;
                searchFrame(call, 0);
                if (call.left())
                    return;
            searched:
                if (r[2].ud[0] != 0)
                    goto done;
                r[16].ud[0] = word(call, r[16].uw[0] + 0x13c);
            }
            r[2] = {};
        done:
            call.close(0x30, {{31, 0x20}, {17, 0x10}, {16, 0}});
        }
    }

    DC_ROUTINE(0x128700, "SearchFrame__6CFrameFPc", calls, v0) { searchFrame(call, call.from); }
    DC_RESUMES(0x128700, 0x128724, 0x128744, 0x128754);

    // void CFrameAttr::Initialize(): the defaults.
    DC_ROUTINE(0x127cc0, "Initialize__10CFrameAttrFv", leaf, none)
    {
        const uint32_t a = call.arg(0);
        auto u8 = [&](uint32_t o, uint8_t v) { *Ptr<uint8_t>{call.ram, a + o} = v; };
        auto u16 = [&](uint32_t o, uint16_t v) { *Ptr<uint16_t>{call.ram, a + o} = v; };
        auto u32 = [&](uint32_t o, uint32_t v) { *Ptr<uint32_t>{call.ram, a + o} = v; };
        u32(0x4, 0);
        for (uint32_t o : {0xcu, 0x9u, 0xau, 0x8u, 0xbu, 0xdu})
            u8(o, 0);
        u32(0x10, 0);
        u8(0x14, 0);
        for (uint32_t o : {0x2cu, 0x28u, 0x24u, 0x20u})
            u32(o, 0x43000000); // 128.0f
        u16(0x50, 0xffff);
        u16(0x0, 1);
        u8(0x54, 1), u8(0x55, 0);
        u16(0x56, 0), u16(0x58, 0), u16(0x52, 0);
        u8(0x30, 1), u8(0x31, 0);
        u32(0x4c, 0), u32(0x48, 0), u32(0x40, 0);
        u32(0x44, 0x3f800000); // 1.0f
        call.leave(3, 0x3f800000);
    }

    // CFrameVu1's visual (+ 0x260) and CVisualMDTVu1's model data (+ 0x20).
    DC_ROUTINE(0x12a220, "GetVisual__9CFrameVu1Fv", leaf, v0) { call.ret(*Ptr<uint32_t>{call.ram, call.arg(0) + 0x260}); }
    DC_ROUTINE(0x12a210, "SetVisual__9CFrameVu1FP10CVisualVu1", leaf, none) { *Ptr<uint32_t>{call.ram, call.arg(0) + 0x260} = call.arg(1); }
    DC_ROUTINE(0x134f60, "GetMDTDataAddress__13CVisualMDTVu1Fv", leaf, v0) { call.ret(*Ptr<uint32_t>{call.ram, call.arg(0) + 0x20}); }

    // void CFrameVu1::Initialize(): CFrame's (guest code), then no visual. s0 this.
    DC_ROUTINE(0x12a230, "Initialize__9CFrameVu1Fv", calls, none)
    {
        auto &r = call.ctx->r;
        if (call.from != 0x12a248)
        {
            call.open(0x20, {{31, 0x10}, {16, 0}});
            r[16] = r[4];
            if (call.callGuest(8, 0x127d70, 0x12a248))
                return;
        }
        *Ptr<uint32_t>{call.ram, r[16].uw[0] + 0x260} = 0;
        call.close(0x20, {{31, 0x10}, {16, 0}});
    }
    DC_RESUMES(0x12a230, 0x12a248);
}
