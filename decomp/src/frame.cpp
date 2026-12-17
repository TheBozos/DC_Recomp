// CFrame: a node of a model's hierarchy (its local transform, its world matrix; methods at 0x127bf0.. in
// SCUS_971.11), and the quaternion to matrix conversion it uses.
#include "strings.h"
#include "vector.h"

#include "dc/decomp/ps2float.h"
#include "dc/decomp/routine.h"

#include "bozo/recomp.h"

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
        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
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
        uint64_t sword(const Call &call, uint32_t address)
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
            r[16].ud[0] = sword(call, r[10].uw[0] + 0x138);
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
                r[16].ud[0] = sword(call, r[16].uw[0] + 0x13c);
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

    // DevInit(): it calls sceDmaReset, sceDmaGetEnv, sceDmaPutEnv, sceGsResetPath.
    DC_ROUTINE(0x127ba0, "DevInit__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x127bb4: goto L127bb4;
        case 0x127bc0: goto L127bc0;
        case 0x127bd4: goto L127bd4;
        case 0x127bdc: goto L127bdc;
        default: break;
        }
        call.open(0x30, saves);
        r[4].ud[0] = 1;
        if (call.callGuest(8, 0x10c3d0, 0x127bb4)) // sceDmaReset
            return;
    L127bb4:
        r[4].ud[0] = sx(call.sp() + 0x10);
        if (call.callGuest(8, 0x10c698, 0x127bc0)) // sceDmaGetEnv
            return;
    L127bc0:
        r[2].ud[0] = 0x100;
        half(call, call.sp() + 0x16) = static_cast<uint16_t>(r[2].uw[0]);
        r[4].ud[0] = sx(call.sp() + 0x10);
        if (call.callGuest(8, 0x10c4c0, 0x127bd4)) // sceDmaPutEnv
            return;
    L127bd4:
        if (call.callGuest(8, 0x1123d0, 0x127bdc)) // sceGsResetPath
            return;
    L127bdc:
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x127ba0, 0x127bb4, 0x127bc0, 0x127bd4, 0x127bdc);

    // CFrame::SetParent(CFrame *): it calls CFrame::SetChild.
    DC_ROUTINE(0x128080, "SetParent__6CFrameFP6CFrame", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1280b4: goto L1280b4;
        default: break;
        }
        call.open(0x10, saves);
        r[6] = r[4];
        r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x110));
        if (r[3].ud[0] != 0)
            goto L1280b4;
        word(call, r[6].uw[0] + 0x110) = r[5].uw[0];
        if (r[5].ud[0] == 0)
            goto L1280b4;
        r[4] = r[5];
        r[5] = r[6];
        if (call.callGuest(8, 0x128120, 0x1280b4)) // C::SetChild
            return;
    L1280b4:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x128080, 0x1280b4);

    // CFrame::SetChild(CFrame *): it calls CFrame::SetBrother.
    DC_ROUTINE(0x128120, "SetChild__6CFrameFP6CFrame", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x128154: goto L128154;
        default: break;
        }
        call.open(0x10, saves);
        if (r[5].ud[0] != 0)
            goto L12813c;
        word(call, r[4].uw[0] + 0x138) = 0;
        goto L128168;
    L12813c:
        r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x138));
        if (r[3].ud[0] == 0)
            goto L12815c;
        r[4] = r[3];
        if (call.callGuest(8, 0x1280d0, 0x128154)) // C::SetBrother
            return;
    L128154:
        goto L128168;
    L12815c:
        word(call, r[4].uw[0] + 0x138) = r[5].uw[0];
        r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x138));
        word(call, r[3].uw[0] + 0x110) = r[4].uw[0];
    L128168:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x128120, 0x128154);

    // CFrame::SetReference(CFrame *): a leaf (no calls).
    DC_ROUTINE(0x128180, "SetReference__6CFrameFP6CFrame", leaf, v0)
    {
        auto &r = call.ctx->r;
        if (r[5].ud[0] == 0)
            goto L128194;
        word(call, r[4].uw[0] + 0x110) = r[5].uw[0];
        r[3].ud[0] = 1;
        word(call, r[4].uw[0] + 0x114) = r[3].uw[0];
    L128194:
        return;
    }

    // CFrame::DeleteReference(): a leaf (no calls).
    DC_ROUTINE(0x1281a0, "DeleteReference__6CFrameFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        word(call, r[4].uw[0] + 0x110) = 0;
        word(call, r[4].uw[0] + 0x114) = 0;
        return;
    }

    // CFrame::SetTransMatrix(float (*)[4]): it calls sceVu0CopyMatrix.
    DC_ROUTINE(0x128560, "SetTransMatrix__6CFrameFPA4_f", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x12857c: goto L12857c;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        r[4].ud[0] = sx(r[16].uw[0] + 0x1d0);
        if (call.callGuest(8, 0x121840, 0x12857c)) // sceVu0CopyMatrix
            return;
    L12857c:
        word(call, r[16].uw[0] + 0x240) = 0;
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x128560, 0x12857c);

    // FrameNameComp(char *, char *): it calls StrCmp.
    DC_ROUTINE(0x1286e0, "FrameNameComp__FPcPc", calls, v0)
    {
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1286f0: goto L1286f0;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x1285f0, 0x1286f0)) // StrCmp
            return;
    L1286f0:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1286e0, 0x1286f0);

    // CFrame::ScaleBoundBox(float *): it calls sceVu0AddVector, sceVu0ScaleVector, sceVu0SubVector.
    DC_ROUTINE(0x128920, "ScaleBoundBox__6CFrameFPf", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {21, 0x50}, {20, 0x40}, {19, 0x30},
                                                                    {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x12899c: goto L12899c;
        case 0x1289b4: goto L1289b4;
        case 0x1289c8: goto L1289c8;
        case 0x1289dc: goto L1289dc;
        case 0x128a50: goto L128a50;
        case 0x128a64: goto L128a64;
        case 0x128ab0: goto L128ab0;
        default: break;
        }
        call.open(0xd0, saves);
        r[16] = r[4];
        r[21] = r[5];
        f[0] = word(call, r[4].uw[0] + 0x10);
        word(call, call.sp() + 0xa0) = f[0];
        f[0] = word(call, r[4].uw[0] + 0x14);
        r[17].ud[0] = sx(call.sp() + 0xa4);
        word(call, r[17].uw[0]) = f[0];
        f[0] = word(call, r[4].uw[0] + 0x18);
        r[18].ud[0] = sx(call.sp() + 0xa8);
        word(call, r[18].uw[0]) = f[0];
        f[0] = word(call, r[4].uw[0] + 0x20);
        word(call, call.sp() + 0xb0) = f[0];
        f[0] = word(call, r[4].uw[0] + 0x24);
        r[19].ud[0] = sx(call.sp() + 0xb4);
        word(call, r[19].uw[0]) = f[0];
        f[0] = word(call, r[4].uw[0] + 0x28);
        r[20].ud[0] = sx(call.sp() + 0xb8);
        word(call, r[20].uw[0]) = f[0];
        r[4].ud[0] = sx(call.sp() + 0x70);
        r[5].ud[0] = sx(call.sp() + 0xa0);
        r[6].ud[0] = sx(call.sp() + 0xb0);
        if (call.callGuest(8, 0x1217a0, 0x12899c)) // sceVu0AddVector
            return;
    L12899c:
        r[2].ud[0] = 0x3f000000;
        f[12] = r[2].uw[0];
        r[4].ud[0] = sx(call.sp() + 0x70);
        r[5] = r[4];
        if (call.callGuest(8, 0x1217e8, 0x1289b4)) // sceVu0ScaleVector
            return;
    L1289b4:
        r[4].ud[0] = sx(call.sp() + 0x80);
        r[5].ud[0] = sx(call.sp() + 0xa0);
        r[6].ud[0] = sx(call.sp() + 0x70);
        if (call.callGuest(8, 0x1217b8, 0x1289c8)) // sceVu0SubVector
            return;
    L1289c8:
        r[4].ud[0] = sx(call.sp() + 0x90);
        r[5].ud[0] = sx(call.sp() + 0xb0);
        r[6].ud[0] = sx(call.sp() + 0x70);
        if (call.callGuest(8, 0x1217b8, 0x1289dc)) // sceVu0SubVector
            return;
    L1289dc:
        f[1] = word(call, call.sp() + 0x80);
        f[0] = word(call, r[21].uw[0]);
        f[0] = bozo::fmul(call.ctx, f[1], f[0]);
        word(call, call.sp() + 0x80) = f[0];
        f[1] = word(call, call.sp() + 0x84);
        f[0] = word(call, r[21].uw[0] + 0x4);
        f[0] = bozo::fmul(call.ctx, f[1], f[0]);
        word(call, call.sp() + 0x84) = f[0];
        f[1] = word(call, call.sp() + 0x88);
        f[0] = word(call, r[21].uw[0] + 0x8);
        f[0] = bozo::fmul(call.ctx, f[1], f[0]);
        word(call, call.sp() + 0x88) = f[0];
        f[1] = word(call, call.sp() + 0x90);
        f[0] = word(call, r[21].uw[0]);
        f[0] = bozo::fmul(call.ctx, f[1], f[0]);
        word(call, call.sp() + 0x90) = f[0];
        f[1] = word(call, call.sp() + 0x94);
        f[0] = word(call, r[21].uw[0] + 0x4);
        f[0] = bozo::fmul(call.ctx, f[1], f[0]);
        word(call, call.sp() + 0x94) = f[0];
        f[1] = word(call, call.sp() + 0x98);
        f[0] = word(call, r[21].uw[0] + 0x8);
        f[0] = bozo::fmul(call.ctx, f[1], f[0]);
        word(call, call.sp() + 0x98) = f[0];
        r[4].ud[0] = sx(call.sp() + 0xa0);
        r[5].ud[0] = sx(call.sp() + 0x80);
        r[6].ud[0] = sx(call.sp() + 0x70);
        if (call.callGuest(8, 0x1217a0, 0x128a50)) // sceVu0AddVector
            return;
    L128a50:
        r[4].ud[0] = sx(call.sp() + 0xb0);
        r[5].ud[0] = sx(call.sp() + 0x90);
        r[6].ud[0] = sx(call.sp() + 0x70);
        if (call.callGuest(8, 0x1217a0, 0x128a64)) // sceVu0AddVector
            return;
    L128a64:
        f[0] = word(call, call.sp() + 0xa0);
        word(call, r[16].uw[0] + 0x10) = f[0];
        f[0] = word(call, r[17].uw[0]);
        word(call, r[16].uw[0] + 0x14) = f[0];
        f[0] = word(call, r[18].uw[0]);
        word(call, r[16].uw[0] + 0x18) = f[0];
        f[0] = word(call, call.sp() + 0xb0);
        word(call, r[16].uw[0] + 0x20) = f[0];
        f[0] = word(call, r[19].uw[0]);
        word(call, r[16].uw[0] + 0x24) = f[0];
        f[0] = word(call, r[20].uw[0]);
        word(call, r[16].uw[0] + 0x28) = f[0];
        r[3].ud[0] = sx(r[16].uw[0] + 0x20);
        word(call, call.sp() + 0xc8) = r[3].uw[0];
        r[3].ud[0] = sx(r[16].uw[0] + 0x10);
        word(call, call.sp() + 0xcc) = r[3].uw[0];
        r[5] = {};
        goto L128b18;
    L128ab0:
        r[3].ud[0] = 0x3f800000;
        r[4].ud[0] = sx(r[5].uw[0] << 4);
        r[4].ud[0] = sx(r[4].uw[0] + r[16].uw[0]);
        word(call, r[4].uw[0] + 0x3c) = r[3].uw[0];
        r[3].ud[0] = r[5].ud[0] & 0x1;
        r[3].ud[0] = 0 < r[3].ud[0] ? 1 : 0;
        r[3].ud[0] = sx(r[3].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + call.sp());
        r[3].ud[0] = sx(word(call, r[3].uw[0] + 0xc8));
        f[0] = word(call, r[3].uw[0]);
        word(call, r[4].uw[0] + 0x30) = f[0];
        r[3].ud[0] = r[5].ud[0] & 0x2;
        r[3].ud[0] = 0 < r[3].ud[0] ? 1 : 0;
        r[3].ud[0] = sx(r[3].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + call.sp());
        r[3].ud[0] = sx(word(call, r[3].uw[0] + 0xc8));
        f[0] = word(call, r[3].uw[0] + 0x4);
        word(call, r[4].uw[0] + 0x34) = f[0];
        r[3].ud[0] = r[5].ud[0] & 0x4;
        r[3].ud[0] = 0 < r[3].ud[0] ? 1 : 0;
        r[3].ud[0] = sx(r[3].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + call.sp());
        r[3].ud[0] = sx(word(call, r[3].uw[0] + 0xc8));
        f[0] = word(call, r[3].uw[0] + 0x8);
        word(call, r[4].uw[0] + 0x38) = f[0];
        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
    L128b18:
        r[3].ud[0] = sd(r[5].ud[0]) < 8 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x128ab0))
                return;
            goto L128ab0;
        }
        goto out;
    out:
        call.close(0xd0, saves);
    }
    DC_RESUMES(0x128920, 0x12899c, 0x1289b4, 0x1289c8, 0x1289dc, 0x128a50, 0x128a64, 0x128ab0);

    // ShadowClipBox(float (*)[4], float (*)[4], float (*)[4], RenderInfo *): it calls ApplyMatrixN, VectorMaxMin,
    // VectorMax, VectorMin.
    DC_ROUTINE(0x129130, "ShadowClipBox__FPA4_fPA4_fPA4_fP10RenderInfo", calls, v0)
    {
        auto &vf = call.ctx->vu0_vf;
        auto &acc = call.ctx->vu0_acc;
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x129170: goto L129170;
        case 0x1291fc: goto L1291fc;
        case 0x12921c: goto L12921c;
        case 0x12923c: goto L12923c;
        case 0x12925c: goto L12925c;
        case 0x12927c: goto L12927c;
        case 0x129298: goto L129298;
        case 0x1292b4: goto L1292b4;
        case 0x1292c0: goto L1292c0;
        case 0x129340: goto L129340;
        default: break;
        }
        call.open(0x250, saves);
        r[17] = r[4];
        r[19] = r[5];
        r[18] = r[6];
        r[16] = r[7];
        r[4].ud[0] = sx(call.sp() + 0x110);
        r[5] = r[18];
        r[6] = r[19];
        r[7].ud[0] = 8;
        if (call.callGuest(8, 0x1237e0, 0x129170)) // ApplyMatrixN
            return;
    L129170:
        r[5].ud[0] = sx(call.sp() + 0x50);
        r[2].ud[0] = sx(r[16].uw[0] + 0x2d0);
        lq(call.ram, r[18].uw[0], &vf[5]);
        lq(call.ram, r[2].uw[0], &vf[1]);
        lq(call.ram, (r[2].uw[0] + 0x10), &vf[2]);
        lq(call.ram, (r[2].uw[0] + 0x20), &vf[3]);
        lq(call.ram, (r[2].uw[0] + 0x30), &vf[4]);
        bozo::vu0::mul(call.ctx, acc, vf[1], bozo::vu0::bc(vf[5], 0), 15);
        bozo::vu0::madd(call.ctx, acc, acc, vf[2], bozo::vu0::bc(vf[5], 1), 15);
        bozo::vu0::madd(call.ctx, acc, acc, vf[3], bozo::vu0::bc(vf[5], 2), 15);
        bozo::vu0::madd(call.ctx, vf[20], acc, vf[4], bozo::vu0::bc(vf[5], 3), 15);
        lq(call.ram, (r[18].uw[0] + 0x10), &vf[6]);
        lq(call.ram, (r[18].uw[0] + 0x20), &vf[7]);
        lq(call.ram, (r[18].uw[0] + 0x30), &vf[8]);
        bozo::vu0::mul(call.ctx, acc, vf[1], bozo::vu0::bc(vf[6], 0), 15);
        bozo::vu0::madd(call.ctx, acc, acc, vf[2], bozo::vu0::bc(vf[6], 1), 15);
        bozo::vu0::madd(call.ctx, acc, acc, vf[3], bozo::vu0::bc(vf[6], 2), 15);
        bozo::vu0::madd(call.ctx, vf[21], acc, vf[4], bozo::vu0::bc(vf[6], 3), 15);
        bozo::vu0::mul(call.ctx, acc, vf[1], bozo::vu0::bc(vf[7], 0), 15);
        bozo::vu0::madd(call.ctx, acc, acc, vf[2], bozo::vu0::bc(vf[7], 1), 15);
        bozo::vu0::madd(call.ctx, acc, acc, vf[3], bozo::vu0::bc(vf[7], 2), 15);
        bozo::vu0::madd(call.ctx, vf[22], acc, vf[4], bozo::vu0::bc(vf[7], 3), 15);
        bozo::vu0::mul(call.ctx, acc, vf[1], bozo::vu0::bc(vf[8], 0), 15);
        bozo::vu0::madd(call.ctx, acc, acc, vf[2], bozo::vu0::bc(vf[8], 1), 15);
        bozo::vu0::madd(call.ctx, acc, acc, vf[3], bozo::vu0::bc(vf[8], 2), 15);
        bozo::vu0::madd(call.ctx, vf[23], acc, vf[4], bozo::vu0::bc(vf[8], 3), 15);
        sq(call.ram, r[5].uw[0], &vf[20]);
        sq(call.ram, (r[5].uw[0] + 0x10), &vf[21]);
        sq(call.ram, (r[5].uw[0] + 0x20), &vf[22]);
        sq(call.ram, (r[5].uw[0] + 0x30), &vf[23]);
        r[4].ud[0] = sx(call.sp() + 0x90);
        r[6] = r[19];
        r[7].ud[0] = 8;
        if (call.callGuest(8, 0x1237e0, 0x1291fc)) // ApplyMatrixN
            return;
    L1291fc:
        r[4].ud[0] = sx(call.sp() + 0x1d0);
        r[5].ud[0] = sx(call.sp() + 0x210);
        r[6].ud[0] = sx(call.sp() + 0x110);
        r[7].ud[0] = sx(call.sp() + 0x120);
        r[8].ud[0] = sx(call.sp() + 0x130);
        r[9].ud[0] = sx(call.sp() + 0x140);
        if (call.callGuest(8, 0x1230c0, 0x12921c)) // VectorMaxMin
            return;
    L12921c:
        r[4].ud[0] = sx(call.sp() + 0x1e0);
        r[5].ud[0] = sx(call.sp() + 0x220);
        r[6].ud[0] = sx(call.sp() + 0x150);
        r[7].ud[0] = sx(call.sp() + 0x160);
        r[8].ud[0] = sx(call.sp() + 0x170);
        r[9].ud[0] = sx(call.sp() + 0x180);
        if (call.callGuest(8, 0x1230c0, 0x12923c)) // VectorMaxMin
            return;
    L12923c:
        r[4].ud[0] = sx(call.sp() + 0x1f0);
        r[5].ud[0] = sx(call.sp() + 0x230);
        r[6].ud[0] = sx(call.sp() + 0x90);
        r[7].ud[0] = sx(call.sp() + 0xa0);
        r[8].ud[0] = sx(call.sp() + 0xb0);
        r[9].ud[0] = sx(call.sp() + 0xc0);
        if (call.callGuest(8, 0x1230c0, 0x12925c)) // VectorMaxMin
            return;
    L12925c:
        r[4].ud[0] = sx(call.sp() + 0x200);
        r[5].ud[0] = sx(call.sp() + 0x240);
        r[6].ud[0] = sx(call.sp() + 0xd0);
        r[7].ud[0] = sx(call.sp() + 0xe0);
        r[8].ud[0] = sx(call.sp() + 0xf0);
        r[9].ud[0] = sx(call.sp() + 0x100);
        if (call.callGuest(8, 0x1230c0, 0x12927c)) // VectorMaxMin
            return;
    L12927c:
        r[4].ud[0] = sx(call.sp() + 0x190);
        r[5].ud[0] = sx(call.sp() + 0x1d0);
        r[6].ud[0] = sx(call.sp() + 0x1e0);
        r[7].ud[0] = sx(call.sp() + 0x1f0);
        r[8].ud[0] = sx(call.sp() + 0x200);
        if (call.callGuest(8, 0x122ff0, 0x129298)) // VectorMax
            return;
    L129298:
        r[4].ud[0] = sx(call.sp() + 0x1a0);
        r[5].ud[0] = sx(call.sp() + 0x210);
        r[6].ud[0] = sx(call.sp() + 0x220);
        r[7].ud[0] = sx(call.sp() + 0x230);
        r[8].ud[0] = sx(call.sp() + 0x240);
        if (call.callGuest(8, 0x123040, 0x1292b4)) // VectorMin
            return;
    L1292b4:
        r[5] = {};
        goto L12931c;
    L1292c0:
        r[4].ud[0] = 0x3f800000;
        r[2].ud[0] = sx(r[5].uw[0] << 4);
        r[3].ud[0] = sx(r[2].uw[0] + call.sp());
        word(call, r[3].uw[0] + 0x11c) = r[4].uw[0];
        r[2].ud[0] = r[5].ud[0] & 0x1;
        r[2].ud[0] = 0 < r[2].ud[0] ? 1 : 0;
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
        f[0] = word(call, r[2].uw[0] + 0x190);
        word(call, r[3].uw[0] + 0x110) = f[0];
        r[2].ud[0] = r[5].ud[0] & 0x2;
        r[2].ud[0] = 0 < r[2].ud[0] ? 1 : 0;
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
        f[0] = word(call, r[2].uw[0] + 0x194);
        word(call, r[3].uw[0] + 0x114) = f[0];
        r[2].ud[0] = r[5].ud[0] & 0x4;
        r[2].ud[0] = 0 < r[2].ud[0] ? 1 : 0;
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
        f[0] = word(call, r[2].uw[0] + 0x198);
        word(call, r[3].uw[0] + 0x118) = f[0];
        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
    L12931c:
        r[2].ud[0] = sd(r[5].ud[0]) < 8 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1292c0))
                return;
            goto L1292c0;
        }
        r[4] = r[17];
        r[5].ud[0] = sx(r[16].uw[0] + 0x10);
        r[6].ud[0] = sx(call.sp() + 0x110);
        r[7].ud[0] = 8;
        if (call.callGuest(8, 0x1237e0, 0x129340)) // ApplyMatrixN
            return;
    L129340:
        goto out;
    out:
        call.close(0x250, saves);
    }
    DC_RESUMES(0x129130, 0x129170, 0x1291fc, 0x12921c, 0x12923c, 0x12925c, 0x12927c, 0x129298, 0x1292b4, 0x1292c0,
               0x129340);

    // CFrame::SetCollision(CCollision *): a leaf (no calls).
    DC_ROUTINE(0x12a190, "SetCollision__6CFrameFP10CCollision", leaf, v0)
    {
        auto &r = call.ctx->r;
        word(call, r[4].uw[0] + 0x4) = r[5].uw[0];
        return;
    }

    // CFrame::DrawVu1(sceVif1Packet *, RenderInfo *): a leaf (no calls).
    DC_ROUTINE(0x12a1b0, "DrawVu1__6CFrameFP13sceVif1PacketP10RenderInfo", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2] = {};
        return;
    }

    // CVisual::Initialize(): a leaf (no calls).
    DC_ROUTINE(0x134b50, "Initialize__7CVisualFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        word(call, r[4].uw[0]) = 0;
        word(call, r[4].uw[0] + 0x4) = 0;
        return;
    }

    // CVisualVu1::RemakeData(unsigned int *): a leaf (no calls).
    DC_ROUTINE(0x134bb0, "RemakeData__10CVisualVu1FPUi", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2] = {};
        return;
    }

    // SetMaterial(unsigned int *, MDT_MATERIAL *): a leaf (no calls).
    DC_ROUTINE(0x134d40, "SetMaterial__FPUiP12MDT_MATERIAL", leaf, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        call.open(0x10, saves);
        if (r[5].ud[0] != 0)
            goto L134d58;
        r[2].ud[0] = 0x14;
        goto L134da8;
    L134d58:
        word(call, r[4].uw[0]) = 0;
        word(call, r[4].uw[0] + 0x4) = 0;
        word(call, r[4].uw[0] + 0x8) = 0;
        r[2].ud[0] = 0x6c040000;
        r[2].ud[0] = r[2].ud[0] | 0x25;
        word(call, r[4].uw[0] + 0xc) = r[2].uw[0];
        r[2].ud[0] = 0x250000;
        r[2].ud[0] = 0x250eb0;
        r[3].ud[0] = sx(call.sp() + 0x0);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        lq(call.ram, r[5].uw[0], &r[2]);
        sq(call.ram, (r[4].uw[0] + 0x10), &r[2]);
        lq(call.ram, (r[5].uw[0] + 0x10), &r[2]);
        sq(call.ram, (r[4].uw[0] + 0x20), &r[2]);
        lq(call.ram, (r[5].uw[0] + 0x20), &r[2]);
        sq(call.ram, (r[4].uw[0] + 0x30), &r[2]);
        lq(call.ram, r[3].uw[0], &r[2]);
        sq(call.ram, (r[4].uw[0] + 0x40), &r[2]);
        r[2].ud[0] = 0x14;
    L134da8:
        goto out;
    out:
        call.close(0x10, saves);
    }

    // CVisualVu1::Initialize(): it calls CVisual::Initialize.
    DC_ROUTINE(0x134ec0, "Initialize__10CVisualVu1Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x134ed8: goto L134ed8;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        if (call.callGuest(8, 0x134b50, 0x134ed8)) // CVisual::Initialize
            return;
    L134ed8:
        word(call, r[16].uw[0] + 0x18) = 0;
        word(call, r[16].uw[0] + 0x1c) = 0;
        word(call, r[16].uw[0] + 0x10) = 0;
        word(call, r[16].uw[0] + 0x14) = 0;
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x134ec0, 0x134ed8);

    // CVisualMDTVu1::SetMDTDataAddress(unsigned int *): a leaf (no calls).
    DC_ROUTINE(0x134f50, "SetMDTDataAddress__13CVisualMDTVu1FPUi", leaf, v0)
    {
        auto &r = call.ctx->r;
        word(call, r[4].uw[0] + 0x20) = r[5].uw[0];
        return;
    }

    // CVisualMDTVu1::Initialize(): it calls CVisualVu1::Initialize.
    DC_ROUTINE(0x134f70, "Initialize__13CVisualMDTVu1Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x134f88: goto L134f88;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        if (call.callGuest(8, 0x134ec0, 0x134f88)) // CVisualVu1::Initialize
            return;
    L134f88:
        word(call, r[16].uw[0] + 0x24) = 0;
        word(call, r[16].uw[0] + 0x20) = 0;
        word(call, r[16].uw[0] + 0x2c) = 0;
        word(call, r[16].uw[0] + 0x28) = 0;
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x134f70, 0x134f88);

    // CFrame::GetFrameNum(): it calls CFrame::GetFrameNum.
    DC_ROUTINE(0x128020, "GetFrameNum__6CFrameFv", calls, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x12804c: goto L12804c;
        case 0x128040: goto L128040;
        default: break;
        }
        r[29].ud[0] = sx(call.sp() + 0xffffffd0);
        sq(call.ram, (call.sp() + 0x20), &r[31]);
        sq(call.ram, (call.sp() + 0x10), &r[17]);
        sq(call.ram, call.sp(), &r[16]);
        r[16].ud[0] = 1;
        r[17].ud[0] = sx(word(call, r[4].uw[0] + 0x138));
        goto L128058;
    L128040:
        r[4] = r[17];
        if (call.callGuest(8, 0x128020, 0x12804c)) // CFrame::GetFrameNum
            return;
    L12804c:
        r[16].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
        r[17].ud[0] = sx(word(call, r[17].uw[0] + 0x13c));
    L128058:
        if (r[17].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x128040))
                return;
            goto L128040;
        }
        r[2] = r[16];
        lq(call.ram, (call.sp() + 0x20), &r[31]);
        lq(call.ram, (call.sp() + 0x10), &r[17]);
        lq(call.ram, call.sp(), &r[16]);
        r[29].ud[0] = sx(call.sp() + 0x30);
        return;
    }
    DC_RESUMES(0x128020, 0x12804c, 0x128040);

    // CFrame::SetBrother(CFrame *): it calls CFrame::SetBrother.
    DC_ROUTINE(0x1280d0, "SetBrother__6CFrameFP6CFrame", calls, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x1280f8: goto L1280f8;
        default: break;
        }
        r[29].ud[0] = sx(call.sp() + 0xfffffff0);
        sq(call.ram, call.sp(), &r[31]);
        if (r[5].ud[0] == 0)
            goto L12810c;
        r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x13c));
        if (r[3].ud[0] == 0)
            goto L128100;
        r[4] = r[3];
        if (call.callGuest(8, 0x1280d0, 0x1280f8)) // CFrame::SetBrother
            return;
    L1280f8:
        goto L12810c;
    L128100:
        word(call, r[4].uw[0] + 0x13c) = r[5].uw[0];
        r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x13c));
        word(call, r[3].uw[0] + 0x140) = r[4].uw[0];
    L12810c:
        lq(call.ram, call.sp(), &r[31]);
        r[29].ud[0] = sx(call.sp() + 0x10);
        return;
    }
    DC_RESUMES(0x1280d0, 0x1280f8);

    // CFrame::GetLWMatrix(float (*)[4]): it calls sceVu0CopyMatrix, sceVu0CopyVector, sceVu0RotMatrixX,
    // sceVu0RotMatrixY, sceVu0RotMatrixZ, sceVu0AddVector, CFrame::GetLWMatrix.
    DC_ROUTINE(0x1281b0, "GetLWMatrix__6CFrameFPA4_f", calls, v0)
    {
        auto &vf = call.ctx->vu0_vf;
        auto &acc = call.ctx->vu0_acc;
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        switch (call.from)
        {
        case 0x128200: goto L128200;
        case 0x128238: goto L128238;
        case 0x128210: goto L128210;
        case 0x128270: goto L128270;
        case 0x1282f8: goto L1282f8;
        case 0x128340: goto L128340;
        case 0x12836c: goto L12836c;
        case 0x128398: goto L128398;
        case 0x1283bc: goto L1283bc;
        case 0x1283d8: goto L1283d8;
        case 0x1283f0: goto L1283f0;
        case 0x12840c: goto L12840c;
        case 0x12841c: goto L12841c;
        case 0x128448: goto L128448;
        case 0x128460: goto L128460;
        case 0x1284e8: goto L1284e8;
        default: break;
        }
        r[29].ud[0] = sx(call.sp() + 0xffffff40);
        sq(call.ram, (call.sp() + 0x20), &r[31]);
        sq(call.ram, (call.sp() + 0x10), &r[17]);
        sq(call.ram, call.sp(), &r[16]);
        r[17] = r[4];
        r[16] = r[5];
        r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x114));
        if (r[2].ud[0] == 0)
            goto L1281d8;
        word(call, r[17].uw[0] + 0x240) = 0;
    L1281d8:
        r[2].ud[0] = sx(word(call, r[17].uw[0] + 0x240));
        if (r[2].ud[0] == 0)
            goto L128248;
        r[3].ud[0] = sx(word(call, r[17].uw[0] + 0x110));
        if (r[3].ud[0] != 0)
            goto L128208;
        r[4] = r[16];
        r[5].ud[0] = sx(r[17].uw[0] + 0x150);
        if (call.callGuest(8, 0x121840, 0x128200)) // sceVu0CopyMatrix
            return;
    L128200:
        goto L1284f0;
    L128208:
        goto L128240;
    L128210:
        r[2].ud[0] = sx(word(call, r[3].uw[0] + 0x240));
        if (r[2].ud[0] == 0)
            goto L128248;
        r[3].ud[0] = sx(word(call, r[3].uw[0] + 0x110));
        if (r[3].ud[0] != 0)
            goto L128240;
        r[4] = r[16];
        r[5].ud[0] = sx(r[17].uw[0] + 0x150);
        if (call.callGuest(8, 0x121840, 0x128238)) // sceVu0CopyMatrix
            return;
    L128238:
        goto L1284f0;
    L128240:
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x128210))
                return;
            goto L128210;
        }
    L128248:
        r[2].ud[0] = sx(word(call, r[17].uw[0] + 0x138));
        if (r[2].ud[0] == 0)
            goto L12828c;
        word(call, r[2].uw[0] + 0x240) = 0;
        r[3].ud[0] = sx(word(call, r[17].uw[0] + 0x138));
        r[2].ud[0] = sx(word(call, r[3].uw[0] + 0x13c));
        if (r[2].ud[0] == 0)
            goto L12828c;
        goto L128280;
    L128270:
        r[2].ud[0] = sx(word(call, r[3].uw[0] + 0x13c));
        word(call, r[2].uw[0] + 0x240) = 0;
        r[3].ud[0] = sx(word(call, r[3].uw[0] + 0x13c));
    L128280:
        r[2].ud[0] = sx(word(call, r[3].uw[0] + 0x13c));
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x128270))
                return;
            goto L128270;
        }
    L12828c:
        r[2].ud[0] = sx(word(call, r[17].uw[0] + 0x24c));
        if (r[2].ud[0] == 0)
            goto L1283e0;
        r[4].ud[0] = sx(call.sp() + 0x70);
        r[3].ud[0] = sx(r[17].uw[0] + 0x1d0);
        r[2].ud[0] = sx(r[17].uw[0] + 0x210);
        lq(call.ram, r[2].uw[0], &vf[10]);
        lq(call.ram, r[3].uw[0], &vf[1]);
        lq(call.ram, (r[3].uw[0] + 0x10), &vf[2]);
        lq(call.ram, (r[3].uw[0] + 0x20), &vf[3]);
        lq(call.ram, (r[3].uw[0] + 0x30), &vf[4]);
        bozo::vu0::mul(call.ctx, vf[1], vf[1], bozo::vu0::bc(vf[10], 0), 15);
        bozo::vu0::mul(call.ctx, vf[2], vf[2], bozo::vu0::bc(vf[10], 1), 15);
        bozo::vu0::mul(call.ctx, vf[3], vf[3], bozo::vu0::bc(vf[10], 2), 15);
        bozo::vu0::mul(call.ctx, vf[4], vf[4], bozo::vu0::bc(vf[0], 3), 15);
        sq(call.ram, r[4].uw[0], &vf[1]);
        sq(call.ram, (r[4].uw[0] + 0x10), &vf[2]);
        sq(call.ram, (r[4].uw[0] + 0x20), &vf[3]);
        sq(call.ram, (r[4].uw[0] + 0x30), &vf[4]);
        r[2].ud[0] = sx(word(call, r[17].uw[0] + 0x248));
        r[2].ud[0] = r[2].ud[0] & 0x2;
        if (r[2].ud[0] == 0)
            goto L128304;
        r[4].ud[0] = sx(call.sp() + 0xb0);
        r[5].ud[0] = sx(call.sp() + 0xa0);
        if (call.callGuest(8, 0x121830, 0x1282f8)) // sceVu0CopyVector
            return;
    L1282f8:
        word(call, call.sp() + 0xa8) = 0;
        word(call, call.sp() + 0xa4) = 0;
        word(call, call.sp() + 0xa0) = 0;
    L128304:
        r[2].ud[0] = sx(word(call, r[17].uw[0] + 0x248));
        r[2].ud[0] = r[2].ud[0] & 0x1;
        if (r[2].ud[0] == 0)
            goto L128398;
        f[12] = word(call, r[17].uw[0] + 0x230);
        f[0] = 0;
        {
            const bool c = bozo::ps2f::eq(f[0], f[12]);
            call.leaveCondition(c);
            if (c)
                goto L128340;
        }
        r[4].ud[0] = sx(call.sp() + 0x70);
        r[5] = r[4];
        if (call.callGuest(8, 0x1219f0, 0x128340)) // sceVu0RotMatrixX
            return;
    L128340:
        f[12] = word(call, r[17].uw[0] + 0x234);
        f[0] = 0;
        {
            const bool c = bozo::ps2f::eq(f[0], f[12]);
            call.leaveCondition(c);
            if (c)
                goto L12836c;
        }
        r[4].ud[0] = sx(call.sp() + 0x70);
        r[5] = r[4];
        if (call.callGuest(8, 0x121a98, 0x12836c)) // sceVu0RotMatrixY
            return;
    L12836c:
        f[12] = word(call, r[17].uw[0] + 0x238);
        f[0] = 0;
        {
            const bool c = bozo::ps2f::eq(f[0], f[12]);
            call.leaveCondition(c);
            if (c)
                goto L128398;
        }
        r[4].ud[0] = sx(call.sp() + 0x70);
        r[5] = r[4];
        if (call.callGuest(8, 0x121948, 0x128398)) // sceVu0RotMatrixZ
            return;
    L128398:
        r[2].ud[0] = sx(word(call, r[17].uw[0] + 0x248));
        r[2].ud[0] = r[2].ud[0] & 0x2;
        if (r[2].ud[0] == 0)
            goto L1283c4;
        r[4].ud[0] = sx(call.sp() + 0xa0);
        r[5].ud[0] = sx(call.sp() + 0xb0);
        r[6].ud[0] = sx(r[17].uw[0] + 0x220);
        if (call.callGuest(8, 0x1217a0, 0x1283bc)) // sceVu0AddVector
            return;
    L1283bc:
        goto L1283f0;
    L1283c4:
        r[4].ud[0] = sx(call.sp() + 0xa0);
        r[5] = r[4];
        r[6].ud[0] = sx(r[17].uw[0] + 0x220);
        if (call.callGuest(8, 0x1217a0, 0x1283d8)) // sceVu0AddVector
            return;
    L1283d8:
        goto L1283f0;
    L1283e0:
        r[4].ud[0] = sx(call.sp() + 0x70);
        r[5].ud[0] = sx(r[17].uw[0] + 0x1d0);
        if (call.callGuest(8, 0x121840, 0x1283f0)) // sceVu0CopyMatrix
            return;
    L1283f0:
        r[3].ud[0] = sx(word(call, r[17].uw[0] + 0x110));
        if (r[3].ud[0] != 0)
            goto L12842c;
        r[4].ud[0] = sx(r[17].uw[0] + 0x150);
        r[5].ud[0] = sx(call.sp() + 0x70);
        if (call.callGuest(8, 0x121840, 0x12840c)) // sceVu0CopyMatrix
            return;
    L12840c:
        r[4] = r[16];
        r[5].ud[0] = sx(r[17].uw[0] + 0x150);
        if (call.callGuest(8, 0x121840, 0x12841c)) // sceVu0CopyMatrix
            return;
    L12841c:
        r[3].ud[0] = 1;
        word(call, r[17].uw[0] + 0x240) = r[3].uw[0];
        goto L1284f0;
    L12842c:
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] + 0x108)));
        if (r[2].ud[0] == 0)
            goto L128450;
        r[4].ud[0] = sx(call.sp() + 0x30);
        r[5].ud[0] = sx(r[3].uw[0] + 0x150);
        if (call.callGuest(8, 0x121840, 0x128448)) // sceVu0CopyMatrix
            return;
    L128448:
        goto L128460;
    L128450:
        r[4] = r[3];
        r[5].ud[0] = sx(call.sp() + 0x30);
        if (call.callGuest(8, 0x1281b0, 0x128460)) // CFrame::GetLWMatrix
            return;
    L128460:
        r[5].ud[0] = sx(r[17].uw[0] + 0x150);
        r[3].ud[0] = sx(call.sp() + 0x30);
        r[2].ud[0] = sx(call.sp() + 0x70);
        lq(call.ram, r[2].uw[0], &vf[5]);
        lq(call.ram, r[3].uw[0], &vf[1]);
        lq(call.ram, (r[3].uw[0] + 0x10), &vf[2]);
        lq(call.ram, (r[3].uw[0] + 0x20), &vf[3]);
        lq(call.ram, (r[3].uw[0] + 0x30), &vf[4]);
        bozo::vu0::mul(call.ctx, acc, vf[1], bozo::vu0::bc(vf[5], 0), 15);
        bozo::vu0::madd(call.ctx, acc, acc, vf[2], bozo::vu0::bc(vf[5], 1), 15);
        bozo::vu0::madd(call.ctx, acc, acc, vf[3], bozo::vu0::bc(vf[5], 2), 15);
        bozo::vu0::madd(call.ctx, vf[20], acc, vf[4], bozo::vu0::bc(vf[5], 3), 15);
        lq(call.ram, (r[2].uw[0] + 0x10), &vf[6]);
        lq(call.ram, (r[2].uw[0] + 0x20), &vf[7]);
        lq(call.ram, (r[2].uw[0] + 0x30), &vf[8]);
        bozo::vu0::mul(call.ctx, acc, vf[1], bozo::vu0::bc(vf[6], 0), 15);
        bozo::vu0::madd(call.ctx, acc, acc, vf[2], bozo::vu0::bc(vf[6], 1), 15);
        bozo::vu0::madd(call.ctx, acc, acc, vf[3], bozo::vu0::bc(vf[6], 2), 15);
        bozo::vu0::madd(call.ctx, vf[21], acc, vf[4], bozo::vu0::bc(vf[6], 3), 15);
        bozo::vu0::mul(call.ctx, acc, vf[1], bozo::vu0::bc(vf[7], 0), 15);
        bozo::vu0::madd(call.ctx, acc, acc, vf[2], bozo::vu0::bc(vf[7], 1), 15);
        bozo::vu0::madd(call.ctx, acc, acc, vf[3], bozo::vu0::bc(vf[7], 2), 15);
        bozo::vu0::madd(call.ctx, vf[22], acc, vf[4], bozo::vu0::bc(vf[7], 3), 15);
        bozo::vu0::mul(call.ctx, acc, vf[1], bozo::vu0::bc(vf[8], 0), 15);
        bozo::vu0::madd(call.ctx, acc, acc, vf[2], bozo::vu0::bc(vf[8], 1), 15);
        bozo::vu0::madd(call.ctx, acc, acc, vf[3], bozo::vu0::bc(vf[8], 2), 15);
        bozo::vu0::madd(call.ctx, vf[23], acc, vf[4], bozo::vu0::bc(vf[8], 3), 15);
        sq(call.ram, r[5].uw[0], &vf[20]);
        sq(call.ram, (r[5].uw[0] + 0x10), &vf[21]);
        sq(call.ram, (r[5].uw[0] + 0x20), &vf[22]);
        sq(call.ram, (r[5].uw[0] + 0x30), &vf[23]);
        r[4] = r[16];
        if (call.callGuest(8, 0x121840, 0x1284e8)) // sceVu0CopyMatrix
            return;
    L1284e8:
        r[3].ud[0] = 1;
        word(call, r[17].uw[0] + 0x240) = r[3].uw[0];
    L1284f0:
        lq(call.ram, (call.sp() + 0x20), &r[31]);
        lq(call.ram, (call.sp() + 0x10), &r[17]);
        lq(call.ram, call.sp(), &r[16]);
        r[29].ud[0] = sx(call.sp() + 0xc0);
        return;
    }
    DC_RESUMES(0x1281b0, 0x128200, 0x128238, 0x128210, 0x128270, 0x1282f8, 0x128340, 0x12836c, 0x128398, 0x1283bc,
               0x1283d8, 0x1283f0, 0x12840c, 0x12841c, 0x128448, 0x128460, 0x1284e8);

    // CFrame::GetBoundBox(CBoxVu0 *, int): it calls sceVu0CopyVector, sceVu0ApplyMatrix, VectorMaxMin,
    // CFrame::GetBoundBox.
    DC_ROUTINE(0x128790, "GetBoundBox__6CFrameFP7CBoxVu0i", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        switch (call.from)
        {
        case 0x12880c: goto L12880c;
        case 0x12881c: goto L12881c;
        case 0x128838: goto L128838;
        case 0x128848: goto L128848;
        case 0x128870: goto L128870;
        case 0x12888c: goto L12888c;
        case 0x128854: goto L128854;
        case 0x1288c4: goto L1288c4;
        case 0x1288e4: goto L1288e4;
        case 0x1288b0: goto L1288b0;
        default: break;
        }
        r[29].ud[0] = sx(call.sp() + 0xffffff60);
        sq(call.ram, (call.sp() + 0x40), &r[31]);
        sq(call.ram, (call.sp() + 0x30), &r[19]);
        sq(call.ram, (call.sp() + 0x20), &r[18]);
        sq(call.ram, (call.sp() + 0x10), &r[17]);
        sq(call.ram, call.sp(), &r[16]);
        r[18] = r[4];
        r[17] = r[5];
        r[16] = r[6];
        f[0] = word(call, r[4].uw[0] + 0x20);
        word(call, call.sp() + 0x50) = f[0];
        f[0] = word(call, r[4].uw[0] + 0x24);
        word(call, call.sp() + 0x54) = f[0];
        f[0] = word(call, r[4].uw[0] + 0x28);
        word(call, call.sp() + 0x58) = f[0];
        r[2].ud[0] = 0x3f800000;
        word(call, call.sp() + 0x5c) = r[2].uw[0];
        f[0] = word(call, r[4].uw[0] + 0x10);
        word(call, call.sp() + 0x60) = f[0];
        f[0] = word(call, r[4].uw[0] + 0x14);
        word(call, call.sp() + 0x64) = f[0];
        f[0] = word(call, r[4].uw[0] + 0x18);
        word(call, call.sp() + 0x68) = f[0];
        word(call, call.sp() + 0x6c) = r[2].uw[0];
        r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x110));
        if (r[2].ud[0] != 0)
            goto L128824;
        r[4].ud[0] = sx(r[17].uw[0] + 0x10);
        r[5].ud[0] = sx(call.sp() + 0x50);
        if (call.callGuest(8, 0x121830, 0x12880c)) // sceVu0CopyVector
            return;
    L12880c:
        r[4] = r[17];
        r[5].ud[0] = sx(call.sp() + 0x60);
        if (call.callGuest(8, 0x121830, 0x12881c)) // sceVu0CopyVector
            return;
    L12881c:
        goto L12889c;
    L128824:
        r[4] = r[17];
        r[5].ud[0] = sx(r[18].uw[0] + 0x1d0);
        r[6].ud[0] = sx(r[18].uw[0] + 0x30);
        if (call.callGuest(8, 0x121588, 0x128838)) // sceVu0ApplyMatrix
            return;
    L128838:
        r[4].ud[0] = sx(r[17].uw[0] + 0x10);
        r[5] = r[17];
        if (call.callGuest(8, 0x121830, 0x128848)) // sceVu0CopyVector
            return;
    L128848:
        r[19].ud[0] = 1;
        goto L128890;
    L128854:
        r[2].ud[0] = sx(r[19].uw[0] << 4);
        r[2].ud[0] = sx(r[18].uw[0] + r[2].uw[0]);
        r[4].ud[0] = sx(call.sp() + 0x70);
        r[5].ud[0] = sx(r[18].uw[0] + 0x1d0);
        r[6].ud[0] = sx(r[2].uw[0] + 0x30);
        if (call.callGuest(8, 0x121588, 0x128870)) // sceVu0ApplyMatrix
            return;
    L128870:
        r[4] = r[17];
        r[5].ud[0] = sx(r[17].uw[0] + 0x10);
        r[6].ud[0] = sx(call.sp() + 0x70);
        r[7] = r[17];
        r[8] = r[5];
        if (call.callGuest(8, 0x123090, 0x12888c)) // VectorMaxMin
            return;
    L12888c:
        r[19].ud[0] = sx(r[19].uw[0] + 0x1);
    L128890:
        r[3].ud[0] = sd(r[19].ud[0]) < 8 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x128854))
                return;
            goto L128854;
        }
    L12889c:
        if (r[16].ud[0] == 0)
            goto L1288f4;
        r[16].ud[0] = sx(word(call, r[18].uw[0] + 0x138));
        goto L1288ec;
    L1288b0:
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x80);
        r[6].ud[0] = 1;
        if (call.callGuest(8, 0x128790, 0x1288c4)) // CFrame::GetBoundBox
            return;
    L1288c4:
        r[4] = r[17];
        r[5].ud[0] = sx(r[17].uw[0] + 0x10);
        r[6] = r[17];
        r[7] = r[5];
        r[8].ud[0] = sx(call.sp() + 0x80);
        r[9].ud[0] = sx(call.sp() + 0x90);
        if (call.callGuest(8, 0x1230c0, 0x1288e4)) // VectorMaxMin
            return;
    L1288e4:
        r[16].ud[0] = sx(word(call, r[16].uw[0] + 0x13c));
    L1288ec:
        if (r[16].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1288b0))
                return;
            goto L1288b0;
        }
    L1288f4:
        lq(call.ram, (call.sp() + 0x40), &r[31]);
        lq(call.ram, (call.sp() + 0x30), &r[19]);
        lq(call.ram, (call.sp() + 0x20), &r[18]);
        lq(call.ram, (call.sp() + 0x10), &r[17]);
        lq(call.ram, call.sp(), &r[16]);
        r[29].ud[0] = sx(call.sp() + 0xa0);
        return;
    }
    DC_RESUMES(0x128790, 0x12880c, 0x12881c, 0x128838, 0x128848, 0x128870, 0x12888c, 0x128854, 0x1288c4, 0x1288e4,
               0x1288b0);

    // CFrame::SetAttr(CFrameAttr &, int, int): it calls CFrame::SetAttr.
    DC_ROUTINE(0x128b50, "SetAttr__6CFrameFR10CFrameAttrii", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        switch (call.from)
        {
        case 0x128b80: goto L128b80;
        case 0x128d30: goto L128d30;
        case 0x128d18: goto L128d18;
        default: break;
        }
        r[29].ud[0] = sx(call.sp() + 0xffffffc0);
        sq(call.ram, (call.sp() + 0x30), &r[31]);
        sq(call.ram, (call.sp() + 0x20), &r[18]);
        sq(call.ram, (call.sp() + 0x10), &r[17]);
        sq(call.ram, call.sp(), &r[16]);
        r[17] = r[5];
        r[16] = r[7];
        if (r[16].ud[0] != 0)
            goto L128bac;
        r[8].ud[0] = sx(r[4].uw[0] + 0xb0);
        r[7].ud[0] = 3;
        r[9] = r[17];
    L128b80:
        lq(call.ram, r[9].uw[0], &r[5]);
        lq(call.ram, (r[9].uw[0] + 0x10), &r[3]);
        r[9].ud[0] = sx(r[9].uw[0] + 0x20);
        r[7].ud[0] = sx(r[7].uw[0] - 0x1);
        sq(call.ram, r[8].uw[0], &r[5]);
        sq(call.ram, (r[8].uw[0] + 0x10), &r[3]);
        r[8].ud[0] = sx(r[8].uw[0] + 0x20);
        if (sd(r[7].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x128b80))
                return;
            goto L128b80;
        }
        goto L128d04;
    L128bac:
        r[3].ud[0] = r[16].ud[0] & 0x1;
        if (r[3].ud[0] == 0)
            goto L128bc0;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[17].uw[0])));
        half(call, r[4].uw[0] + 0xb0) = static_cast<uint16_t>(r[3].uw[0]);
    L128bc0:
        r[3].ud[0] = r[16].ud[0] & 0x2;
        if (r[3].ud[0] == 0)
            goto L128bd4;
        f[0] = word(call, r[17].uw[0] + 0x4);
        word(call, r[4].uw[0] + 0xb4) = f[0];
    L128bd4:
        r[3].ud[0] = r[16].ud[0] & 0x4;
        if (r[3].ud[0] == 0)
            goto L128be8;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[17].uw[0] + 0x8)));
        byte(call, r[4].uw[0] + 0xb8) = static_cast<uint8_t>(r[3].uw[0]);
    L128be8:
        r[3].ud[0] = r[16].ud[0] & 0x8;
        if (r[3].ud[0] == 0)
            goto L128bfc;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[17].uw[0] + 0x9)));
        byte(call, r[4].uw[0] + 0xb9) = static_cast<uint8_t>(r[3].uw[0]);
    L128bfc:
        r[3].ud[0] = r[16].ud[0] & 0x10;
        if (r[3].ud[0] == 0)
            goto L128c10;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[17].uw[0] + 0xa)));
        byte(call, r[4].uw[0] + 0xba) = static_cast<uint8_t>(r[3].uw[0]);
    L128c10:
        r[3].ud[0] = r[16].ud[0] & 0x20;
        if (r[3].ud[0] == 0)
            goto L128c24;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[17].uw[0] + 0xb)));
        byte(call, r[4].uw[0] + 0xbb) = static_cast<uint8_t>(r[3].uw[0]);
    L128c24:
        r[3].ud[0] = r[16].ud[0] & 0x40;
        if (r[3].ud[0] == 0)
            goto L128c38;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[17].uw[0] + 0xc)));
        byte(call, r[4].uw[0] + 0xbc) = static_cast<uint8_t>(r[3].uw[0]);
    L128c38:
        r[3].ud[0] = r[16].ud[0] & 0x80;
        if (r[3].ud[0] == 0)
            goto L128c4c;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[17].uw[0] + 0xd)));
        byte(call, r[4].uw[0] + 0xbd) = static_cast<uint8_t>(r[3].uw[0]);
    L128c4c:
        r[3].ud[0] = r[16].ud[0] & 0x100;
        if (r[3].ud[0] == 0)
            goto L128c60;
        f[0] = word(call, r[17].uw[0] + 0x10);
        word(call, r[4].uw[0] + 0xc0) = f[0];
    L128c60:
        r[3].ud[0] = r[16].ud[0] & 0x200;
        if (r[3].ud[0] == 0)
            goto L128c74;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[17].uw[0] + 0x14)));
        byte(call, r[4].uw[0] + 0xc4) = static_cast<uint8_t>(r[3].uw[0]);
    L128c74:
        r[3].ud[0] = r[16].ud[0] & 0x400;
        if (r[3].ud[0] == 0)
            goto L128c88;
        lq(call.ram, (r[17].uw[0] + 0x20), &r[3]);
        sq(call.ram, (r[4].uw[0] + 0xd0), &r[3]);
    L128c88:
        r[3].ud[0] = r[16].ud[0] & 0x800;
        if (r[3].ud[0] == 0)
            goto L128c9c;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[17].uw[0] + 0x50)));
        half(call, r[4].uw[0] + 0x100) = static_cast<uint16_t>(r[3].uw[0]);
    L128c9c:
        r[3].ud[0] = r[16].ud[0] & 0x1000;
        if (r[3].ud[0] == 0)
            goto L128cb0;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[17].uw[0] + 0x54)));
        byte(call, r[4].uw[0] + 0x104) = static_cast<uint8_t>(r[3].uw[0]);
    L128cb0:
        r[3].ud[0] = r[16].ud[0] & 0x2000;
        if (r[3].ud[0] == 0)
            goto L128cc4;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[17].uw[0] + 0x56)));
        half(call, r[4].uw[0] + 0x106) = static_cast<uint16_t>(r[3].uw[0]);
    L128cc4:
        r[3].ud[0] = r[16].ud[0] & 0x4000;
        if (r[3].ud[0] == 0)
            goto L128cd8;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[17].uw[0] + 0x58)));
        half(call, r[4].uw[0] + 0x108) = static_cast<uint16_t>(r[3].uw[0]);
    L128cd8:
        r[3].ud[0] = r[16].ud[0] & 0x8000;
        if (r[3].ud[0] == 0)
            goto L128cec;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[17].uw[0] + 0x52)));
        half(call, r[4].uw[0] + 0x102) = static_cast<uint16_t>(r[3].uw[0]);
    L128cec:
        r[3].ud[0] = 0x10000;
        r[3].ud[0] = r[16].ud[0] & r[3].ud[0];
        if (r[3].ud[0] == 0)
            goto L128d04;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[17].uw[0] + 0x55)));
        byte(call, r[4].uw[0] + 0x105) = static_cast<uint8_t>(r[3].uw[0]);
    L128d04:
        if (r[6].ud[0] == 0)
            goto L128d40;
        r[18].ud[0] = sx(word(call, r[4].uw[0] + 0x138));
        goto L128d38;
    L128d18:
        r[4] = r[18];
        r[5] = r[17];
        r[6].ud[0] = 1;
        r[7] = r[16];
        if (call.callGuest(8, 0x128b50, 0x128d30)) // CFrame::SetAttr
            return;
    L128d30:
        r[18].ud[0] = sx(word(call, r[18].uw[0] + 0x13c));
    L128d38:
        if (r[18].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x128d18))
                return;
            goto L128d18;
        }
    L128d40:
        lq(call.ram, (call.sp() + 0x30), &r[31]);
        lq(call.ram, (call.sp() + 0x20), &r[18]);
        lq(call.ram, (call.sp() + 0x10), &r[17]);
        lq(call.ram, call.sp(), &r[16]);
        r[29].ud[0] = sx(call.sp() + 0x40);
        return;
    }
    DC_RESUMES(0x128b50, 0x128b80, 0x128d30, 0x128d18);

    // SetShadowData(unsigned int *, float (*)[4]): a leaf (no calls).
    DC_ROUTINE(0x134c90, "SetShadowData__FPUiPA4_f", leaf, v0)
    {
        auto &r = call.ctx->r;
        word(call, r[4].uw[0]) = 0;
        word(call, r[4].uw[0] + 0x4) = 0;
        word(call, r[4].uw[0] + 0x8) = 0;
        r[2].ud[0] = 0x6c080000;
        r[2].ud[0] = r[2].ud[0] | 0x29;
        word(call, r[4].uw[0] + 0xc) = r[2].uw[0];
        r[9].ud[0] = 0x8001;
        word(call, r[4].uw[0] + 0x10) = r[9].uw[0];
        r[2].ud[0] = 0x102e0000;
        r[8].ud[0] = r[2].ud[0] | 0x8000;
        word(call, r[4].uw[0] + 0x14) = r[8].uw[0];
        r[7].ud[0] = 0xe;
        word(call, r[4].uw[0] + 0x18) = r[7].uw[0];
        word(call, r[4].uw[0] + 0x1c) = 0;
        r[2].ud[0] = 0x68;
        word(call, r[4].uw[0] + 0x20) = r[2].uw[0];
        r[6].ud[0] = 0x80;
        word(call, r[4].uw[0] + 0x24) = r[6].uw[0];
        r[3].ud[0] = 0x42;
        word(call, r[4].uw[0] + 0x28) = r[3].uw[0];
        word(call, r[4].uw[0] + 0x2c) = 0;
        word(call, r[4].uw[0] + 0x30) = r[9].uw[0];
        word(call, r[4].uw[0] + 0x34) = r[8].uw[0];
        word(call, r[4].uw[0] + 0x38) = r[7].uw[0];
        word(call, r[4].uw[0] + 0x3c) = 0;
        r[2].ud[0] = 0x62;
        word(call, r[4].uw[0] + 0x40) = r[2].uw[0];
        word(call, r[4].uw[0] + 0x44) = r[6].uw[0];
        word(call, r[4].uw[0] + 0x48) = r[3].uw[0];
        word(call, r[4].uw[0] + 0x4c) = 0;
        lq(call.ram, r[5].uw[0], &r[2]);
        sq(call.ram, (r[4].uw[0] + 0x50), &r[2]);
        lq(call.ram, (r[5].uw[0] + 0x10), &r[2]);
        sq(call.ram, (r[4].uw[0] + 0x60), &r[2]);
        lq(call.ram, (r[5].uw[0] + 0x20), &r[2]);
        sq(call.ram, (r[4].uw[0] + 0x70), &r[2]);
        lq(call.ram, (r[5].uw[0] + 0x30), &r[2]);
        sq(call.ram, (r[4].uw[0] + 0x80), &r[2]);
        r[2].ud[0] = 0x24;
        return;
    }

    // SetTEX0(unsigned int *, unsigned long, unsigned long): a leaf (no calls).
    DC_ROUTINE(0x134dc0, "SetTEX0__FPUiUlUl", leaf, v0)
    {
        auto &r = call.ctx->r;
        word(call, r[4].uw[0]) = 0;
        word(call, r[4].uw[0] + 0x4) = 0;
        word(call, r[4].uw[0] + 0x8) = 0;
        if (r[6].ud[0] != 0)
            goto L134de0;
        r[2].ud[0] = sx(call.gpRelative(-0x7420));
        r[6].ud[0] = dword(call, r[2].uw[0]);
    L134de0:
        if (r[6].ud[0] == 0)
            goto L134e1c;
        r[2].ud[0] = 0x50000000;
        r[2].ud[0] = r[2].ud[0] | 0x3;
        word(call, r[4].uw[0] + 0xc) = r[2].uw[0];
        r[2].ud[0] = 0x8002;
        word(call, r[4].uw[0] + 0x10) = r[2].uw[0];
        r[2].ud[0] = 0x10000000;
        word(call, r[4].uw[0] + 0x14) = r[2].uw[0];
        r[2].ud[0] = 0xe;
        word(call, r[4].uw[0] + 0x18) = r[2].uw[0];
        word(call, r[4].uw[0] + 0x1c) = 0;
        r[4].ud[0] = sx(r[4].uw[0] + 0x20);
        goto L134e48;
    L134e1c:
        r[2].ud[0] = 0x50000000;
        r[2].ud[0] = r[2].ud[0] | 0x2;
        word(call, r[4].uw[0] + 0xc) = r[2].uw[0];
        r[2].ud[0] = 0x8001;
        word(call, r[4].uw[0] + 0x10) = r[2].uw[0];
        r[2].ud[0] = 0x10000000;
        word(call, r[4].uw[0] + 0x14) = r[2].uw[0];
        r[2].ud[0] = 0xe;
        word(call, r[4].uw[0] + 0x18) = r[2].uw[0];
        word(call, r[4].uw[0] + 0x1c) = 0;
        r[4].ud[0] = sx(r[4].uw[0] + 0x20);
    L134e48:
        word(call, r[4].uw[0]) = r[5].uw[0];
        r[5].ud[0] = r[5].ud[0] >> 32;
        r[2].ud[0] = 0xffff;
        r[2].ud[0] = r[2].ud[0] << 16;
        r[3].ud[0] = r[2].ud[0] | 0xffff;
        r[2].ud[0] = r[5].ud[0] & r[3].ud[0];
        r[2].ud[0] = r[2].ud[0] << 32;
        r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
        word(call, r[4].uw[0] + 0x4) = r[2].uw[0];
        r[2].ud[0] = 6;
        word(call, r[4].uw[0] + 0x8) = r[2].uw[0];
        word(call, r[4].uw[0] + 0xc) = 0;
        if (r[6].ud[0] == 0)
            goto L134eb0;
        word(call, r[4].uw[0] + 0x10) = r[6].uw[0];
        r[2].ud[0] = r[6].ud[0] >> 32;
        r[2].ud[0] = r[2].ud[0] & r[3].ud[0];
        r[2].ud[0] = r[2].ud[0] << 32;
        r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
        word(call, r[4].uw[0] + 0x14) = r[2].uw[0];
        r[2].ud[0] = 0x14;
        word(call, r[4].uw[0] + 0x18) = r[2].uw[0];
        word(call, r[4].uw[0] + 0x1c) = 0;
        r[2].ud[0] = 0x10;
        goto L134eb4;
    L134eb0:
        r[2].ud[0] = 0xc;
    L134eb4:
        return;
    }
}
