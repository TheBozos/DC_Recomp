// CFrame: a node of a model's hierarchy (its local transform, its world matrix; methods at 0x127bf0.. in
// SCUS_971.11), and the quaternion to matrix conversion it uses.
#include "strings.h"
#include "vector.h"

#include "dc/decomp/ps2float.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"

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
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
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
            bool recursed = false; // the generated code's (Call::recursedReturn)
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
                recursed = true;
                if (call.callSite(8, 0x128700, 0x128754))
                    return;
                searchFrame(call, 0);
                if (call.left())
                    return;
                if (call.recursionReturned(0x128754))
                    return;
            searched:
                if (r[2].ud[0] != 0)
                    goto done;
                r[16].ud[0] = sword(call, r[16].uw[0] + 0x13c);
            }
            r[2] = {};
        done:
            call.close(0x30, {{31, 0x20}, {17, 0x10}, {16, 0}});
            call.recursedReturn(recursed, {0x128754});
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
    DC_ROUTINE(0x12a220, "GetVisual__9CFrameVu1Fv", leaf, v0) { call.ret(DC_FIELD(CFrameVu1, visual, call.ram, call.arg(0))); }
    DC_ROUTINE(0x12a210, "SetVisual__9CFrameVu1FP10CVisualVu1", leaf, none) { DC_FIELD(CFrameVu1, visual, call.ram, call.arg(0)) = call.arg(1); }
    DC_ROUTINE(0x134f60, "GetMDTDataAddress__13CVisualMDTVu1Fv", leaf, v0) { call.ret(DC_FIELD(CVisualMDTVu1, mdtData, call.ram, call.arg(0))); }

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
        DC_FIELD(CFrameVu1, visual, call.ram, r[16].uw[0]) = 0;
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
        r[3].ud[0] = sx(DC_FIELD(CFrame, parent, call.ram, r[4].uw[0]));
        if (r[3].ud[0] == 0)
        {
            DC_FIELD(CFrame, parent, call.ram, r[6].uw[0]) = r[5].uw[0];
            if (r[5].ud[0] != 0)
            {
                r[4] = r[5];
                r[5] = r[6];
                if (call.callGuest(8, 0x128120, 0x1280b4)) // C::SetChild
                    return;
            }
        }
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
        if (r[5].ud[0] == 0)
        {
            DC_FIELD(CFrame, child, call.ram, r[4].uw[0]) = 0;
        }
        else
        {
            r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x138));
            if (r[3].ud[0] != 0)
            {
                r[4] = r[3];
                if (call.callGuest(8, 0x1280d0, 0x128154)) // C::SetBrother
                    return;
            L128154:
                goto L128168;
            }
            word(call, r[4].uw[0] + 0x138) = r[5].uw[0];
            r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x138));
            word(call, r[3].uw[0] + 0x110) = r[4].uw[0];
        }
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
        if (r[5].ud[0] != 0)
        {
            DC_FIELD(CFrame, parent, call.ram, r[4].uw[0]) = r[5].uw[0];
            r[3].ud[0] = 1;
            DC_FIELD(CFrame, isReference, call.ram, r[4].uw[0]) = r[3].uw[0];
        }
        return;
    }

    // CFrame::DeleteReference(): a leaf (no calls).
    DC_ROUTINE(0x1281a0, "DeleteReference__6CFrameFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        DC_FIELD(CFrame, parent, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(CFrame, isReference, call.ram, r[4].uw[0]) = 0;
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
        DC_FIELD(CFrame, matrixValid, call.ram, r[16].uw[0]) = 0;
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
        f[0] = DC_FIELD(CFrame, boxAX, call.ram, r[4].uw[0]);
        word(call, call.sp() + 0xa0) = f[0];
        f[0] = DC_FIELD(CFrame, boxAY, call.ram, r[4].uw[0]);
        r[17].ud[0] = sx(call.sp() + 0xa4);
        word(call, r[17].uw[0]) = f[0];
        f[0] = DC_FIELD(CFrame, boxAZ, call.ram, r[4].uw[0]);
        r[18].ud[0] = sx(call.sp() + 0xa8);
        word(call, r[18].uw[0]) = f[0];
        f[0] = DC_FIELD(CFrame, boxBX, call.ram, r[4].uw[0]);
        word(call, call.sp() + 0xb0) = f[0];
        f[0] = DC_FIELD(CFrame, boxBY, call.ram, r[4].uw[0]);
        r[19].ud[0] = sx(call.sp() + 0xb4);
        word(call, r[19].uw[0]) = f[0];
        f[0] = DC_FIELD(CFrame, boxBZ, call.ram, r[4].uw[0]);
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
        DC_FIELD(CFrame, boxAX, call.ram, r[16].uw[0]) = f[0];
        f[0] = word(call, r[17].uw[0]);
        DC_FIELD(CFrame, boxAY, call.ram, r[16].uw[0]) = f[0];
        f[0] = word(call, r[18].uw[0]);
        DC_FIELD(CFrame, boxAZ, call.ram, r[16].uw[0]) = f[0];
        f[0] = word(call, call.sp() + 0xb0);
        DC_FIELD(CFrame, boxBX, call.ram, r[16].uw[0]) = f[0];
        f[0] = word(call, r[19].uw[0]);
        DC_FIELD(CFrame, boxBY, call.ram, r[16].uw[0]) = f[0];
        f[0] = word(call, r[20].uw[0]);
        DC_FIELD(CFrame, boxBZ, call.ram, r[16].uw[0]) = f[0];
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
        DC_FIELD(CFrame, collision, call.ram, r[4].uw[0]) = r[5].uw[0];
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
        DC_FIELD(CVisual, word00, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(CVisual, word04, call.ram, r[4].uw[0]) = 0;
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
        if (r[5].ud[0] == 0)
        {
            r[2].ud[0] = 0x14;
        }
        else
        {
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
        }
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
        DC_FIELD(CVisualVu1, vuData, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CVisualVu1, vuDataSize, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CVisualVu1, word10, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CVisualVu1, word14, call.ram, r[16].uw[0]) = 0;
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x134ec0, 0x134ed8);

    // CVisualMDTVu1::SetMDTDataAddress(unsigned int *): a leaf (no calls).
    DC_ROUTINE(0x134f50, "SetMDTDataAddress__13CVisualMDTVu1FPUi", leaf, v0)
    {
        auto &r = call.ctx->r;
        DC_FIELD(CVisualMDTVu1, mdtData, call.ram, r[4].uw[0]) = r[5].uw[0];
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
        DC_FIELD(CVisualMDTVu1, allocEachDraw, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CVisualMDTVu1, mdtData, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CVisualMDTVu1, vuData1, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CVisualMDTVu1, vuData0, call.ram, r[16].uw[0]) = 0;
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x134f70, 0x134f88);

    // CFrame::GetFrameNum(): it calls CFrame::GetFrameNum.
    DC_ROUTINE(0x128020, "GetFrameNum__6CFrameFv", calls, v0)
    {
        bool recursed = false; // the generated code's (Call::recursedReturn)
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
        r[17].ud[0] = sx(DC_FIELD(CFrame, child, call.ram, r[4].uw[0]));
        goto L128058;
    L128040:
        r[4] = r[17];
        recursed = true;
        if (call.callGuest(8, 0x128020, 0x12804c)) // CFrame::GetFrameNum
            return;
        if (call.recursionReturned(0x12804c))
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
        call.recursedReturn(recursed, {0x12804c});
        return;
    }
    DC_RESUMES(0x128020, 0x12804c, 0x128040);

    // CFrame::SetBrother(CFrame *): it calls CFrame::SetBrother.
    DC_ROUTINE(0x1280d0, "SetBrother__6CFrameFP6CFrame", calls, v0)
    {
        bool recursed = false; // the generated code's (Call::recursedReturn)
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x1280f8: goto L1280f8;
        default: break;
        }
        r[29].ud[0] = sx(call.sp() + 0xfffffff0);
        sq(call.ram, call.sp(), &r[31]);
        if (r[5].ud[0] != 0)
        {
            r[3].ud[0] = sx(DC_FIELD(CFrame, brother, call.ram, r[4].uw[0]));
            if (r[3].ud[0] != 0)
            {
                r[4] = r[3];
                recursed = true;
                if (call.callGuest(8, 0x1280d0, 0x1280f8)) // CFrame::SetBrother
                    return;
                if (call.recursionReturned(0x1280f8))
                    return;
            L1280f8:
                goto L12810c;
            }
            word(call, r[4].uw[0] + 0x13c) = r[5].uw[0];
            r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x13c));
            word(call, r[3].uw[0] + 0x140) = r[4].uw[0];
        }
    L12810c:
        lq(call.ram, call.sp(), &r[31]);
        r[29].ud[0] = sx(call.sp() + 0x10);
        call.recursedReturn(recursed, {0x1280f8});
        return;
    }
    DC_RESUMES(0x1280d0, 0x1280f8);

    // CFrame::GetLWMatrix(float (*)[4]): it calls sceVu0CopyMatrix, sceVu0CopyVector, sceVu0RotMatrixX,
    // sceVu0RotMatrixY, sceVu0RotMatrixZ, sceVu0AddVector, CFrame::GetLWMatrix.
    DC_ROUTINE(0x1281b0, "GetLWMatrix__6CFrameFPA4_f", calls, v0)
    {
        bool recursed = false; // the generated code's (Call::recursedReturn)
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
        r[2].ud[0] = sx(DC_FIELD(CFrame, isReference, call.ram, r[4].uw[0]));
        if (r[2].ud[0] != 0)
        {
            DC_FIELD(CFrame, matrixValid, call.ram, r[17].uw[0]) = 0;
        }
        r[2].ud[0] = sx(DC_FIELD(CFrame, matrixValid, call.ram, r[17].uw[0]));
        if (r[2].ud[0] != 0)
        {
            r[3].ud[0] = sx(DC_FIELD(CFrame, parent, call.ram, r[17].uw[0]));
            if (r[3].ud[0] == 0)
            {
                r[4] = r[16];
                r[5].ud[0] = sx(r[17].uw[0] + 0x150);
                if (call.callGuest(8, 0x121840, 0x128200)) // sceVu0CopyMatrix
                    return;
            L128200:
                goto L1284f0;
            }
            goto L128240;
        L128210:
            r[2].ud[0] = sx(word(call, r[3].uw[0] + 0x240));
            if (r[2].ud[0] != 0)
            {
                r[3].ud[0] = sx(word(call, r[3].uw[0] + 0x110));
                if (r[3].ud[0] == 0)
                {
                    r[4] = r[16];
                    r[5].ud[0] = sx(r[17].uw[0] + 0x150);
                    if (call.callGuest(8, 0x121840, 0x128238)) // sceVu0CopyMatrix
                        return;
                L128238:
                    goto L1284f0;
                }
            L128240:
                if (r[3].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x128210))
                        return;
                    goto L128210;
                }
            }
        }
        r[2].ud[0] = sx(DC_FIELD(CFrame, child, call.ram, r[17].uw[0]));
        if (r[2].ud[0] != 0)
        {
            word(call, r[2].uw[0] + 0x240) = 0;
            r[3].ud[0] = sx(DC_FIELD(CFrame, child, call.ram, r[17].uw[0]));
            r[2].ud[0] = sx(word(call, r[3].uw[0] + 0x13c));
            if (r[2].ud[0] != 0)
            {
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
            }
        }
        r[2].ud[0] = sx(DC_FIELD(CFrame, touched, call.ram, r[17].uw[0]));
        if (r[2].ud[0] != 0)
        {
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
            r[2].ud[0] = sx(DC_FIELD(CFrame, rotType, call.ram, r[17].uw[0]));
            r[2].ud[0] = r[2].ud[0] & 0x2;
            if (r[2].ud[0] != 0)
            {
                r[4].ud[0] = sx(call.sp() + 0xb0);
                r[5].ud[0] = sx(call.sp() + 0xa0);
                if (call.callGuest(8, 0x121830, 0x1282f8)) // sceVu0CopyVector
                    return;
            L1282f8:
                word(call, call.sp() + 0xa8) = 0;
                word(call, call.sp() + 0xa4) = 0;
                word(call, call.sp() + 0xa0) = 0;
            }
            r[2].ud[0] = sx(DC_FIELD(CFrame, rotType, call.ram, r[17].uw[0]));
            r[2].ud[0] = r[2].ud[0] & 0x1;
            if (r[2].ud[0] != 0)
            {
                f[12] = DC_FIELD(CFrame, rotX, call.ram, r[17].uw[0]);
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
                f[12] = DC_FIELD(CFrame, rotY, call.ram, r[17].uw[0]);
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
                f[12] = DC_FIELD(CFrame, rotZ, call.ram, r[17].uw[0]);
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
            }
        L128398:
            r[2].ud[0] = sx(DC_FIELD(CFrame, rotType, call.ram, r[17].uw[0]));
            r[2].ud[0] = r[2].ud[0] & 0x2;
            if (r[2].ud[0] != 0)
            {
                r[4].ud[0] = sx(call.sp() + 0xa0);
                r[5].ud[0] = sx(call.sp() + 0xb0);
                r[6].ud[0] = sx(r[17].uw[0] + 0x220);
                if (call.callGuest(8, 0x1217a0, 0x1283bc)) // sceVu0AddVector
                    return;
            L1283bc:
                goto L1283f0;
            }
            r[4].ud[0] = sx(call.sp() + 0xa0);
            r[5] = r[4];
            r[6].ud[0] = sx(r[17].uw[0] + 0x220);
            if (call.callGuest(8, 0x1217a0, 0x1283d8)) // sceVu0AddVector
                return;
        L1283d8:
        }
        else
        {
            r[4].ud[0] = sx(call.sp() + 0x70);
            r[5].ud[0] = sx(r[17].uw[0] + 0x1d0);
            if (call.callGuest(8, 0x121840, 0x1283f0)) // sceVu0CopyMatrix
                return;
        }
    L1283f0:
        r[3].ud[0] = sx(DC_FIELD(CFrame, parent, call.ram, r[17].uw[0]));
        if (r[3].ud[0] == 0)
        {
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
            DC_FIELD(CFrame, matrixValid, call.ram, r[17].uw[0]) = r[3].uw[0];
        }
        else
        {
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] + 0x108)));
            if (r[2].ud[0] != 0)
            {
                r[4].ud[0] = sx(call.sp() + 0x30);
                r[5].ud[0] = sx(r[3].uw[0] + 0x150);
                if (call.callGuest(8, 0x121840, 0x128448)) // sceVu0CopyMatrix
                    return;
            L128448:
            }
            else
            {
                r[4] = r[3];
                r[5].ud[0] = sx(call.sp() + 0x30);
                recursed = true;
                if (call.callGuest(8, 0x1281b0, 0x128460)) // CFrame::GetLWMatrix
                    return;
                if (call.recursionReturned(0x128460))
                    return;
            }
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
            DC_FIELD(CFrame, matrixValid, call.ram, r[17].uw[0]) = r[3].uw[0];
        }
    L1284f0:
        lq(call.ram, (call.sp() + 0x20), &r[31]);
        lq(call.ram, (call.sp() + 0x10), &r[17]);
        lq(call.ram, call.sp(), &r[16]);
        r[29].ud[0] = sx(call.sp() + 0xc0);
        call.recursedReturn(recursed, {0x128460});
        return;
    }
    DC_RESUMES(0x1281b0, 0x128200, 0x128238, 0x128210, 0x128270, 0x1282f8, 0x128340, 0x12836c, 0x128398, 0x1283bc,
               0x1283d8, 0x1283f0, 0x12840c, 0x12841c, 0x128448, 0x128460, 0x1284e8);

    // CFrame::GetBoundBox(CBoxVu0 *, int): it calls sceVu0CopyVector, sceVu0ApplyMatrix, VectorMaxMin,
    // CFrame::GetBoundBox.
    DC_ROUTINE(0x128790, "GetBoundBox__6CFrameFP7CBoxVu0i", calls, v0)
    {
        bool recursed = false; // the generated code's (Call::recursedReturn)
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
        f[0] = DC_FIELD(CFrame, boxBX, call.ram, r[4].uw[0]);
        word(call, call.sp() + 0x50) = f[0];
        f[0] = DC_FIELD(CFrame, boxBY, call.ram, r[4].uw[0]);
        word(call, call.sp() + 0x54) = f[0];
        f[0] = DC_FIELD(CFrame, boxBZ, call.ram, r[4].uw[0]);
        word(call, call.sp() + 0x58) = f[0];
        r[2].ud[0] = 0x3f800000;
        word(call, call.sp() + 0x5c) = r[2].uw[0];
        f[0] = DC_FIELD(CFrame, boxAX, call.ram, r[4].uw[0]);
        word(call, call.sp() + 0x60) = f[0];
        f[0] = DC_FIELD(CFrame, boxAY, call.ram, r[4].uw[0]);
        word(call, call.sp() + 0x64) = f[0];
        f[0] = DC_FIELD(CFrame, boxAZ, call.ram, r[4].uw[0]);
        word(call, call.sp() + 0x68) = f[0];
        word(call, call.sp() + 0x6c) = r[2].uw[0];
        r[2].ud[0] = sx(DC_FIELD(CFrame, parent, call.ram, r[4].uw[0]));
        if (r[2].ud[0] == 0)
        {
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
        }
        else
        {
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
        }
        if (r[16].ud[0] != 0)
        {
            r[16].ud[0] = sx(DC_FIELD(CFrame, child, call.ram, r[18].uw[0]));
            goto L1288ec;
        L1288b0:
            r[4] = r[16];
            r[5].ud[0] = sx(call.sp() + 0x80);
            r[6].ud[0] = 1;
            recursed = true;
            if (call.callGuest(8, 0x128790, 0x1288c4)) // CFrame::GetBoundBox
                return;
            if (call.recursionReturned(0x1288c4))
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
        }
        lq(call.ram, (call.sp() + 0x40), &r[31]);
        lq(call.ram, (call.sp() + 0x30), &r[19]);
        lq(call.ram, (call.sp() + 0x20), &r[18]);
        lq(call.ram, (call.sp() + 0x10), &r[17]);
        lq(call.ram, call.sp(), &r[16]);
        r[29].ud[0] = sx(call.sp() + 0xa0);
        call.recursedReturn(recursed, {0x1288c4});
        return;
    }
    DC_RESUMES(0x128790, 0x12880c, 0x12881c, 0x128838, 0x128848, 0x128870, 0x12888c, 0x128854, 0x1288c4, 0x1288e4,
               0x1288b0);

    // CFrame::SetAttr(CFrameAttr &, int, int): it calls CFrame::SetAttr.
    DC_ROUTINE(0x128b50, "SetAttr__6CFrameFR10CFrameAttrii", calls, v0)
    {
        bool recursed = false; // the generated code's (Call::recursedReturn)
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
        if (r[16].ud[0] == 0)
        {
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
        }
        else
        {
            r[3].ud[0] = r[16].ud[0] & 0x1;
            if (r[3].ud[0] != 0)
            {
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(FrameAttributes, half00, call.ram, r[17].uw[0])));
                half(call, r[4].uw[0] + 0xb0) = static_cast<uint16_t>(r[3].uw[0]);
            }
            r[3].ud[0] = r[16].ud[0] & 0x2;
            if (r[3].ud[0] != 0)
            {
                f[0] = DC_FIELD(FrameAttributes, word04, call.ram, r[17].uw[0]);
                word(call, r[4].uw[0] + 0xb4) = f[0];
            }
            r[3].ud[0] = r[16].ud[0] & 0x4;
            if (r[3].ud[0] != 0)
            {
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(FrameAttributes, byte08, call.ram, r[17].uw[0])));
                byte(call, r[4].uw[0] + 0xb8) = static_cast<uint8_t>(r[3].uw[0]);
            }
            r[3].ud[0] = r[16].ud[0] & 0x8;
            if (r[3].ud[0] != 0)
            {
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(FrameAttributes, byte09, call.ram, r[17].uw[0])));
                byte(call, r[4].uw[0] + 0xb9) = static_cast<uint8_t>(r[3].uw[0]);
            }
            r[3].ud[0] = r[16].ud[0] & 0x10;
            if (r[3].ud[0] != 0)
            {
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(FrameAttributes, byte0A, call.ram, r[17].uw[0])));
                byte(call, r[4].uw[0] + 0xba) = static_cast<uint8_t>(r[3].uw[0]);
            }
            r[3].ud[0] = r[16].ud[0] & 0x20;
            if (r[3].ud[0] != 0)
            {
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(FrameAttributes, byte0B, call.ram, r[17].uw[0])));
                byte(call, r[4].uw[0] + 0xbb) = static_cast<uint8_t>(r[3].uw[0]);
            }
            r[3].ud[0] = r[16].ud[0] & 0x40;
            if (r[3].ud[0] != 0)
            {
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(FrameAttributes, byte0C, call.ram, r[17].uw[0])));
                byte(call, r[4].uw[0] + 0xbc) = static_cast<uint8_t>(r[3].uw[0]);
            }
            r[3].ud[0] = r[16].ud[0] & 0x80;
            if (r[3].ud[0] != 0)
            {
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(FrameAttributes, byte0D, call.ram, r[17].uw[0])));
                byte(call, r[4].uw[0] + 0xbd) = static_cast<uint8_t>(r[3].uw[0]);
            }
            r[3].ud[0] = r[16].ud[0] & 0x100;
            if (r[3].ud[0] != 0)
            {
                f[0] = DC_FIELD(FrameAttributes, word10, call.ram, r[17].uw[0]);
                word(call, r[4].uw[0] + 0xc0) = f[0];
            }
            r[3].ud[0] = r[16].ud[0] & 0x200;
            if (r[3].ud[0] != 0)
            {
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(FrameAttributes, byte14, call.ram, r[17].uw[0])));
                byte(call, r[4].uw[0] + 0xc4) = static_cast<uint8_t>(r[3].uw[0]);
            }
            r[3].ud[0] = r[16].ud[0] & 0x400;
            if (r[3].ud[0] != 0)
            {
                lq(call.ram, (r[17].uw[0] + 0x20), &r[3]);
                sq(call.ram, (r[4].uw[0] + 0xd0), &r[3]);
            }
            r[3].ud[0] = r[16].ud[0] & 0x800;
            if (r[3].ud[0] != 0)
            {
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(FrameAttributes, half50, call.ram, r[17].uw[0])));
                half(call, r[4].uw[0] + 0x100) = static_cast<uint16_t>(r[3].uw[0]);
            }
            r[3].ud[0] = r[16].ud[0] & 0x1000;
            if (r[3].ud[0] != 0)
            {
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(FrameAttributes, byte54, call.ram, r[17].uw[0])));
                byte(call, r[4].uw[0] + 0x104) = static_cast<uint8_t>(r[3].uw[0]);
            }
            r[3].ud[0] = r[16].ud[0] & 0x2000;
            if (r[3].ud[0] != 0)
            {
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(FrameAttributes, half56, call.ram, r[17].uw[0])));
                half(call, r[4].uw[0] + 0x106) = static_cast<uint16_t>(r[3].uw[0]);
            }
            r[3].ud[0] = r[16].ud[0] & 0x4000;
            if (r[3].ud[0] != 0)
            {
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(FrameAttributes, billboard, call.ram, r[17].uw[0])));
                half(call, r[4].uw[0] + 0x108) = static_cast<uint16_t>(r[3].uw[0]);
            }
            r[3].ud[0] = r[16].ud[0] & 0x8000;
            if (r[3].ud[0] != 0)
            {
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(FrameAttributes, half52, call.ram, r[17].uw[0])));
                half(call, r[4].uw[0] + 0x102) = static_cast<uint16_t>(r[3].uw[0]);
            }
            r[3].ud[0] = 0x10000;
            r[3].ud[0] = r[16].ud[0] & r[3].ud[0];
            if (r[3].ud[0] != 0)
            {
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(FrameAttributes, byte55, call.ram, r[17].uw[0])));
                byte(call, r[4].uw[0] + 0x105) = static_cast<uint8_t>(r[3].uw[0]);
            }
        }
        if (r[6].ud[0] != 0)
        {
            r[18].ud[0] = sx(word(call, r[4].uw[0] + 0x138));
            goto L128d38;
        L128d18:
            r[4] = r[18];
            r[5] = r[17];
            r[6].ud[0] = 1;
            r[7] = r[16];
            recursed = true;
            if (call.callGuest(8, 0x128b50, 0x128d30)) // CFrame::SetAttr
                return;
            if (call.recursionReturned(0x128d30))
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
        }
        lq(call.ram, (call.sp() + 0x30), &r[31]);
        lq(call.ram, (call.sp() + 0x20), &r[18]);
        lq(call.ram, (call.sp() + 0x10), &r[17]);
        lq(call.ram, call.sp(), &r[16]);
        r[29].ud[0] = sx(call.sp() + 0x40);
        call.recursedReturn(recursed, {0x128d30});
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
        if (r[6].ud[0] == 0)
        {
            r[2].ud[0] = sx(call.gpRelative(-0x7420));
            r[6].ud[0] = dword(call, r[2].uw[0]);
        }
        if (r[6].ud[0] != 0)
        {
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
        }
        else
        {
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
        }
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
        if (r[6].ud[0] != 0)
        {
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
        }
        else
        {
            r[2].ud[0] = 0xc;
        }
        return;
    }

    // CFrameVu1::DrawVu1(unsigned int *, RenderInfo *): it calls CFrame::GetWorldPosition, CFrame::GetLWMatrix,
    // DistVector, sceVu0CopyMatrix, sceVu0SubVector, sceVu0Normalize, sceVu0UnitMatrix, sceVu0ScaleVector and others.
    DC_ROUTINE(0x129400, "DrawVu1__9CFrameVu1FPUiP10RenderInfo", calls, v0)
    {
        auto &vf = call.ctx->vu0_vf;
        auto &acc = call.ctx->vu0_acc;
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {23, 0x80}, {22, 0x70}, {21, 0x60},
                                                                    {20, 0x50}, {19, 0x40}, {18, 0x30}, {17, 0x20},
                                                                    {16, 0x10}};
        switch (call.from)
        {
        case 0x12949c: goto L12949c;
        case 0x1294ac: goto L1294ac;
        case 0x1294b8: goto L1294b8;
        case 0x1294c8: goto L1294c8;
        case 0x1294d8: goto L1294d8;
        case 0x12950c: goto L12950c;
        case 0x129520: goto L129520;
        case 0x129538: goto L129538;
        case 0x129574: goto L129574;
        case 0x129588: goto L129588;
        case 0x129598: goto L129598;
        case 0x1295b0: goto L1295b0;
        case 0x1295d8: goto L1295d8;
        case 0x1295ec: goto L1295ec;
        case 0x129604: goto L129604;
        case 0x1296a4: goto L1296a4;
        case 0x1296b8: goto L1296b8;
        case 0x1296cc: goto L1296cc;
        case 0x129730: goto L129730;
        case 0x129768: goto L129768;
        case 0x1297b4: goto L1297b4;
        case 0x129888: goto L129888;
        case 0x129998: goto L129998;
        case 0x129a9c: goto L129a9c;
        case 0x129e94: goto L129e94;
        case 0x129ee8: goto L129ee8;
        case 0x129f6c: goto L129f6c;
        case 0x129fcc: goto L129fcc;
        case 0x12a000: goto L12a000;
        case 0x12a030: goto L12a030;
        case 0x12a060: goto L12a060;
        case 0x12a0b0: goto L12a0b0;
        case 0x12a084: goto L12a084;
        default: break;
        }
        call.open(0x2f0, saves);
        word(call, call.sp() + 0xc) = f[23];
        word(call, call.sp() + 0x8) = f[22];
        word(call, call.sp() + 0x4) = f[21];
        word(call, call.sp()) = f[20];
        r[18] = r[4];
        r[17] = r[5];
        r[16] = r[6];
        r[23] = r[17];
        r[2].ud[0] = 0x250000;
        r[2].ud[0] = 0x250b30;
        r[6].ud[0] = sx(call.sp() + 0x1d0);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[6].uw[0], &r[2]);
        r[19] = {};
        r[20] = {};
        r[21].ud[0] = 1;
        r[3].ud[0] = sx(call.sp() + 0x2d8);
        r[2].ud[0] = dword(call, call.gpRelative(-0x7418));
        dword(call, r[3].uw[0]) = r[2].ud[0];
        r[3].ud[0] = sx(call.sp() + 0x2e0);
        r[2].ud[0] = dword(call, call.gpRelative(-0x7410));
        dword(call, r[3].uw[0]) = r[2].ud[0];
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CFrameVu1, billboard, call.ram, r[4].uw[0])));
        if (r[2].ud[0] != 0)
        {
            word(call, r[18].uw[0] + 0x240) = 0;
            r[5].ud[0] = sx(call.sp() + 0x1c0);
            if (call.callGuest(8, 0x128d60, 0x12949c)) // CFrame::GetWorldPosition
                return;
        L12949c:
            r[4] = r[18];
            r[5].ud[0] = sx(call.sp() + 0x260);
            if (call.callGuest(8, 0x1281b0, 0x1294ac)) // C::GetLWMatrix
                return;
        L1294ac:
            r[4].ud[0] = sx(call.sp() + 0x260);
            if (call.callGuest(8, 0x123560, 0x1294b8)) // DistVector
                return;
        L1294b8:
            f[21] = f[0];
            r[4].ud[0] = sx(call.sp() + 0x270);
            if (call.callGuest(8, 0x123560, 0x1294c8)) // DistVector
                return;
        L1294c8:
            f[22] = f[0];
            r[4].ud[0] = sx(call.sp() + 0x280);
            if (call.callGuest(8, 0x123560, 0x1294d8)) // DistVector
                return;
        L1294d8:
            f[23] = f[0];
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CFrameVu1, billboard, call.ram, r[18].uw[0])));
            r[2].ud[0] = r[3].ud[0] & 0x2;
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = r[3].ud[0] & 0x1;
                if (r[2].ud[0] == 0)
                {
                    r[4].ud[0] = sx(call.sp() + 0xa0);
                    r[2].ud[0] = 0x1c80000;
                    r[5].ud[0] = 0x1c7a700;
                    if (call.callGuest(8, 0x121840, 0x12950c)) // sceVu0CopyMatrix
                        return;
                L12950c:
                    r[4].ud[0] = sx(call.sp() + 0xc0);
                    r[5].ud[0] = sx(r[16].uw[0] + 0x1f0);
                    r[6].ud[0] = sx(call.sp() + 0x1c0);
                    if (call.callGuest(8, 0x1217b8, 0x129520)) // sceVu0SubVector
                        return;
                L129520:
                    word(call, call.sp() + 0xc4) = 0;
                    word(call, call.sp() + 0xcc) = 0;
                    r[4].ud[0] = sx(call.sp() + 0xc0);
                    r[5] = r[4];
                    if (call.callGuest(8, 0x121648, 0x129538)) // sceVu0Normalize
                        return;
                L129538:
                    f[0] = word(call, call.sp() + 0xc8);
                    word(call, call.sp() + 0xa0) = f[0];
                    f[0] = word(call, call.sp() + 0xc0);
                    f[0] = f[0] ^ 0x80000000;
                    word(call, call.sp() + 0xa8) = f[0];
                }
            }
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[18].uw[0] + 0x108)));
            r[2].ud[0] = r[3].ud[0] & 0x2;
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = r[3].ud[0] & 0x1;
                if (r[2].ud[0] != 0)
                {
                    r[4].ud[0] = sx(call.sp() + 0x120);
                    if (call.callGuest(8, 0x1218a8, 0x129574)) // sceVu0UnitMatrix
                        return;
                L129574:
                    r[4].ud[0] = sx(call.sp() + 0x1b0);
                    r[5].ud[0] = sx(r[16].uw[0] + 0x1f0);
                    r[6].ud[0] = sx(call.sp() + 0x1c0);
                    if (call.callGuest(8, 0x1217b8, 0x129588)) // sceVu0SubVector
                        return;
                L129588:
                    r[4].ud[0] = sx(call.sp() + 0x1b0);
                    r[5] = r[4];
                    if (call.callGuest(8, 0x121648, 0x129598)) // sceVu0Normalize
                        return;
                L129598:
                    f[20] = word(call, call.sp() + 0x1b4);
                    word(call, call.sp() + 0x1b4) = 0;
                    word(call, call.sp() + 0x1bc) = 0;
                    r[4].ud[0] = sx(call.sp() + 0x1b0);
                    if (call.callGuest(8, 0x123560, 0x1295b0)) // DistVector
                        return;
                L1295b0:
                    word(call, call.sp() + 0x134) = f[0];
                    f[1] = f[20] ^ 0x80000000;
                    word(call, call.sp() + 0x138) = f[1];
                    word(call, call.sp() + 0x144) = f[20];
                    word(call, call.sp() + 0x148) = f[0];
                    r[4].ud[0] = sx(call.sp() + 0xa0);
                    r[2].ud[0] = 0x1c80000;
                    r[5].ud[0] = 0x1c7a700;
                    if (call.callGuest(8, 0x121840, 0x1295d8)) // sceVu0CopyMatrix
                        return;
                L1295d8:
                    r[4].ud[0] = sx(call.sp() + 0xc0);
                    r[5].ud[0] = sx(r[16].uw[0] + 0x1f0);
                    r[6].ud[0] = sx(call.sp() + 0x1c0);
                    if (call.callGuest(8, 0x1217b8, 0x1295ec)) // sceVu0SubVector
                        return;
                L1295ec:
                    word(call, call.sp() + 0xc4) = 0;
                    word(call, call.sp() + 0xcc) = 0;
                    r[4].ud[0] = sx(call.sp() + 0xc0);
                    r[5] = r[4];
                    if (call.callGuest(8, 0x121648, 0x129604)) // sceVu0Normalize
                        return;
                L129604:
                    f[0] = word(call, call.sp() + 0xc8);
                    word(call, call.sp() + 0xa0) = f[0];
                    f[0] = word(call, call.sp() + 0xc0);
                    f[0] = f[0] ^ 0x80000000;
                    word(call, call.sp() + 0xa8) = f[0];
                    r[3].ud[0] = sx(call.sp() + 0xa0);
                    r[2].ud[0] = sx(call.sp() + 0x120);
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
                    sq(call.ram, r[3].uw[0], &vf[20]);
                    sq(call.ram, (r[3].uw[0] + 0x10), &vf[21]);
                    sq(call.ram, (r[3].uw[0] + 0x20), &vf[22]);
                    sq(call.ram, (r[3].uw[0] + 0x30), &vf[23]);
                }
            }
            r[4].ud[0] = sx(call.sp() + 0xa0);
            r[5] = r[4];
            f[12] = f[21];
            if (call.callGuest(8, 0x1217e8, 0x1296a4)) // sceVu0ScaleVector
                return;
        L1296a4:
            r[4].ud[0] = sx(call.sp() + 0xb0);
            r[5] = r[4];
            f[12] = f[22];
            if (call.callGuest(8, 0x1217e8, 0x1296b8)) // sceVu0ScaleVector
                return;
        L1296b8:
            r[4].ud[0] = sx(call.sp() + 0xc0);
            r[5] = r[4];
            f[12] = f[23];
            if (call.callGuest(8, 0x1217e8, 0x1296cc)) // sceVu0ScaleVector
                return;
        L1296cc:
            f[0] = word(call, call.sp() + 0x1c0);
            word(call, call.sp() + 0xd0) = f[0];
            f[0] = word(call, call.sp() + 0x1c4);
            word(call, call.sp() + 0xd4) = f[0];
            f[0] = word(call, call.sp() + 0x1c8);
            word(call, call.sp() + 0xd8) = f[0];
            r[2].ud[0] = sx(call.sp() + 0xa0);
            lq(call.ram, r[2].uw[0], &r[6]);
            lq(call.ram, (r[2].uw[0] + 0x10), &r[7]);
            lq(call.ram, (r[2].uw[0] + 0x20), &r[8]);
            lq(call.ram, (r[2].uw[0] + 0x30), &r[9]);
            sq(call.ram, (r[18].uw[0] + 0x150), &r[6]);
            sq(call.ram, (r[18].uw[0] + 0x160), &r[7]);
            sq(call.ram, (r[18].uw[0] + 0x170), &r[8]);
            sq(call.ram, (r[18].uw[0] + 0x180), &r[9]);
            r[2].ud[0] = sx(word(call, r[18].uw[0] + 0x138));
            if (r[2].ud[0] != 0)
            {
                word(call, r[2].uw[0] + 0x240) = 0;
                r[3].ud[0] = sx(word(call, r[18].uw[0] + 0x138));
                r[2].ud[0] = sx(word(call, r[3].uw[0] + 0x13c));
                if (r[2].ud[0] != 0)
                {
                    goto L129740;
                L129730:
                    r[2].ud[0] = sx(word(call, r[3].uw[0] + 0x13c));
                    word(call, r[2].uw[0] + 0x240) = 0;
                    r[3].ud[0] = sx(word(call, r[3].uw[0] + 0x13c));
                L129740:
                    r[2].ud[0] = sx(word(call, r[3].uw[0] + 0x13c));
                    if (r[2].ud[0] != 0)
                    {
                        if (call.checkpoint(32, 0x129730))
                            return;
                        goto L129730;
                    }
                }
            }
            r[2].ud[0] = 1;
            word(call, r[18].uw[0] + 0x240) = r[2].uw[0];
        }
        else
        {
            r[5].ud[0] = sx(call.sp() + 0xa0);
            if (call.callGuest(8, 0x1281b0, 0x129768)) // C::GetLWMatrix
                return;
        }
    L129768:
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[18].uw[0] + 0xb0)));
        r[2].ud[0] = r[3].ud[0] & 0x1;
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = r[3].ud[0] & 0x2;
            if (r[2].ud[0] != 0)
            {
                r[2] = {};
                goto L12a0d0;
            }
        }
        r[2].ud[0] = sx(DC_FIELD(MgRenderInfo, drawMode, call.ram, r[16].uw[0]));
        if (r[2].ud[0] != 0)
        {
            r[4].ud[0] = sx(r[16].uw[0] + 0x2d0);
            r[5].ud[0] = sx(r[16].uw[0] + 0x110);
            r[6].ud[0] = sx(r[16].uw[0] + 0x2b0);
            r[7].ud[0] = sx(r[16].uw[0] + 0x2c0);
            if (call.callGuest(8, 0x128f00, 0x1297b4)) // ShadowMatrix
                return;
        }
    L1297b4:
        r[2].ud[0] = sx(word(call, r[18].uw[0] + 0x260));
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[18].uw[0] + 0xb0)));
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[18].uw[0] + 0xe0)));
                if (r[2].ud[0] != 0)
                {
                    r[5].ud[0] = sx(call.sp() + 0xe0);
                    r[2].ud[0] = sx(r[16].uw[0] + 0x10);
                    r[6].ud[0] = sx(call.sp() + 0xa0);
                    lq(call.ram, r[6].uw[0], &vf[5]);
                    lq(call.ram, r[2].uw[0], &vf[1]);
                    lq(call.ram, (r[2].uw[0] + 0x10), &vf[2]);
                    lq(call.ram, (r[2].uw[0] + 0x20), &vf[3]);
                    lq(call.ram, (r[2].uw[0] + 0x30), &vf[4]);
                    bozo::vu0::mul(call.ctx, acc, vf[1], bozo::vu0::bc(vf[5], 0), 15);
                    bozo::vu0::madd(call.ctx, acc, acc, vf[2], bozo::vu0::bc(vf[5], 1), 15);
                    bozo::vu0::madd(call.ctx, acc, acc, vf[3], bozo::vu0::bc(vf[5], 2), 15);
                    bozo::vu0::madd(call.ctx, vf[20], acc, vf[4], bozo::vu0::bc(vf[5], 3), 15);
                    lq(call.ram, (r[6].uw[0] + 0x10), &vf[6]);
                    lq(call.ram, (r[6].uw[0] + 0x20), &vf[7]);
                    lq(call.ram, (r[6].uw[0] + 0x30), &vf[8]);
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
                    r[2].ud[0] = 0x3f800000;
                    f[1] = r[2].uw[0];
                    f[0] = DC_FIELD(MgRenderInfo, projScaleX, call.ram, r[16].uw[0]);
                    f[20] = bozo::fdiv(call.ctx, f[1], f[0]);
                    r[22] = {};
                    r[2].ud[0] = sx(DC_FIELD(MgRenderInfo, drawMode, call.ram, r[16].uw[0]));
                    if (r[2].ud[0] != 0)
                    {
                        r[4].ud[0] = sx(call.sp() + 0x1e0);
                        r[5].ud[0] = sx(r[18].uw[0] + 0x30);
                        r[7] = r[16];
                        if (call.callGuest(8, 0x129130, 0x129888)) // ShadowClipBox
                            return;
                    L129888:
                        r[4].ud[0] = sx(call.sp() + 0x1e0);
                        r[3].ud[0] = sx(call.sp() + 0x2a0);
                        r[2].ud[0] = sx(call.sp() + 0x2b0);
                        lq(call.ram, r[4].uw[0], &vf[10]);
                        lq(call.ram, (r[4].uw[0] + 0x10), &vf[11]);
                        lq(call.ram, (r[4].uw[0] + 0x20), &vf[12]);
                        lq(call.ram, (r[4].uw[0] + 0x30), &vf[13]);
                        bozo::vu0::abs(vf[20], vf[10], 2);
                        bozo::vu0::abs(vf[21], vf[11], 2);
                        bozo::vu0::abs(vf[22], vf[12], 2);
                        bozo::vu0::abs(vf[23], vf[13], 2);
                        call.ctx->vu0_q_bits = bozo::vu0::div(call.ctx, vf[0].u[3], vf[20].u[2]);
                        lq(call.ram, (r[4].uw[0] + 0x40), &vf[14]);
                        lq(call.ram, (r[4].uw[0] + 0x50), &vf[15]);
                        lq(call.ram, (r[4].uw[0] + 0x60), &vf[16]);
                        lq(call.ram, (r[4].uw[0] + 0x70), &vf[17]);
                        /* vwaitq: Q is ready at once */
                        bozo::vu0::mul(call.ctx, vf[10], vf[10], bozo::vu0::broadcast(call.ctx->vu0_q_bits), 12);
                        call.ctx->vu0_q_bits = bozo::vu0::div(call.ctx, vf[0].u[3], vf[21].u[2]);
                        bozo::vu0::abs(vf[24], vf[14], 2);
                        bozo::vu0::abs(vf[25], vf[15], 2);
                        bozo::vu0::abs(vf[26], vf[16], 2);
                        bozo::vu0::abs(vf[27], vf[17], 2);
                        /* vwaitq: Q is ready at once */
                        bozo::vu0::mul(call.ctx, vf[11], vf[11], bozo::vu0::broadcast(call.ctx->vu0_q_bits), 12);
                        call.ctx->vu0_q_bits = bozo::vu0::div(call.ctx, vf[0].u[3], vf[22].u[2]);
                        /* vwaitq: Q is ready at once */
                        bozo::vu0::mul(call.ctx, vf[12], vf[12], bozo::vu0::broadcast(call.ctx->vu0_q_bits), 12);
                        call.ctx->vu0_q_bits = bozo::vu0::div(call.ctx, vf[0].u[3], vf[23].u[2]);
                        bozo::vu0::max(vf[30], vf[10], vf[11], 15);
                        bozo::vu0::mini(vf[31], vf[10], vf[11], 15);
                        /* vwaitq: Q is ready at once */
                        bozo::vu0::mul(call.ctx, vf[13], vf[13], bozo::vu0::broadcast(call.ctx->vu0_q_bits), 12);
                        bozo::vu0::max(vf[30], vf[30], vf[12], 15);
                        bozo::vu0::mini(vf[31], vf[31], vf[12], 15);
                        call.ctx->vu0_q_bits = bozo::vu0::div(call.ctx, vf[0].u[3], vf[24].u[2]);
                        /* vwaitq: Q is ready at once */
                        bozo::vu0::mul(call.ctx, vf[14], vf[14], bozo::vu0::broadcast(call.ctx->vu0_q_bits), 12);
                        call.ctx->vu0_q_bits = bozo::vu0::div(call.ctx, vf[0].u[3], vf[25].u[2]);
                        bozo::vu0::max(vf[30], vf[30], vf[13], 15);
                        bozo::vu0::mini(vf[31], vf[31], vf[13], 15);
                        /* vwaitq: Q is ready at once */
                        bozo::vu0::mul(call.ctx, vf[15], vf[15], bozo::vu0::broadcast(call.ctx->vu0_q_bits), 12);
                        call.ctx->vu0_q_bits = bozo::vu0::div(call.ctx, vf[0].u[3], vf[26].u[2]);
                        bozo::vu0::max(vf[30], vf[30], vf[14], 15);
                        bozo::vu0::mini(vf[31], vf[31], vf[14], 15);
                        /* vwaitq: Q is ready at once */
                        bozo::vu0::mul(call.ctx, vf[16], vf[16], bozo::vu0::broadcast(call.ctx->vu0_q_bits), 12);
                        call.ctx->vu0_q_bits = bozo::vu0::div(call.ctx, vf[0].u[3], vf[27].u[2]);
                        bozo::vu0::max(vf[30], vf[30], vf[15], 15);
                        bozo::vu0::mini(vf[31], vf[31], vf[15], 15);
                        bozo::vu0::max(vf[30], vf[30], vf[16], 15);
                        bozo::vu0::mini(vf[31], vf[31], vf[16], 15);
                        /* vwaitq: Q is ready at once */
                        bozo::vu0::mul(call.ctx, vf[17], vf[17], bozo::vu0::broadcast(call.ctx->vu0_q_bits), 12);
                        /* vnop */
                        /* vnop */
                        bozo::vu0::max(vf[30], vf[30], vf[17], 15);
                        bozo::vu0::mini(vf[31], vf[31], vf[17], 15);
                        sq(call.ram, r[3].uw[0], &vf[30]);
                        sq(call.ram, r[2].uw[0], &vf[31]);
                    }
                    else
                    {
                        r[4].ud[0] = sx(call.sp() + 0x1e0);
                        r[6].ud[0] = sx(r[18].uw[0] + 0x30);
                        r[7].ud[0] = 8;
                        if (call.callGuest(8, 0x1237e0, 0x129998)) // ApplyMatrixN
                            return;
                    L129998:
                        r[4].ud[0] = sx(call.sp() + 0x1e0);
                        r[3].ud[0] = sx(call.sp() + 0x2a0);
                        r[2].ud[0] = sx(call.sp() + 0x2b0);
                        lq(call.ram, r[4].uw[0], &vf[10]);
                        lq(call.ram, (r[4].uw[0] + 0x10), &vf[11]);
                        lq(call.ram, (r[4].uw[0] + 0x20), &vf[12]);
                        lq(call.ram, (r[4].uw[0] + 0x30), &vf[13]);
                        bozo::vu0::abs(vf[20], vf[10], 2);
                        bozo::vu0::abs(vf[21], vf[11], 2);
                        bozo::vu0::abs(vf[22], vf[12], 2);
                        bozo::vu0::abs(vf[23], vf[13], 2);
                        call.ctx->vu0_q_bits = bozo::vu0::div(call.ctx, vf[0].u[3], vf[20].u[2]);
                        lq(call.ram, (r[4].uw[0] + 0x40), &vf[14]);
                        lq(call.ram, (r[4].uw[0] + 0x50), &vf[15]);
                        lq(call.ram, (r[4].uw[0] + 0x60), &vf[16]);
                        lq(call.ram, (r[4].uw[0] + 0x70), &vf[17]);
                        /* vwaitq: Q is ready at once */
                        bozo::vu0::mul(call.ctx, vf[10], vf[10], bozo::vu0::broadcast(call.ctx->vu0_q_bits), 12);
                        call.ctx->vu0_q_bits = bozo::vu0::div(call.ctx, vf[0].u[3], vf[21].u[2]);
                        bozo::vu0::abs(vf[24], vf[14], 2);
                        bozo::vu0::abs(vf[25], vf[15], 2);
                        bozo::vu0::abs(vf[26], vf[16], 2);
                        bozo::vu0::abs(vf[27], vf[17], 2);
                        /* vwaitq: Q is ready at once */
                        bozo::vu0::mul(call.ctx, vf[11], vf[11], bozo::vu0::broadcast(call.ctx->vu0_q_bits), 12);
                        call.ctx->vu0_q_bits = bozo::vu0::div(call.ctx, vf[0].u[3], vf[22].u[2]);
                        /* vwaitq: Q is ready at once */
                        bozo::vu0::mul(call.ctx, vf[12], vf[12], bozo::vu0::broadcast(call.ctx->vu0_q_bits), 12);
                        call.ctx->vu0_q_bits = bozo::vu0::div(call.ctx, vf[0].u[3], vf[23].u[2]);
                        bozo::vu0::max(vf[30], vf[10], vf[11], 15);
                        bozo::vu0::mini(vf[31], vf[10], vf[11], 15);
                        /* vwaitq: Q is ready at once */
                        bozo::vu0::mul(call.ctx, vf[13], vf[13], bozo::vu0::broadcast(call.ctx->vu0_q_bits), 12);
                        bozo::vu0::max(vf[30], vf[30], vf[12], 15);
                        bozo::vu0::mini(vf[31], vf[31], vf[12], 15);
                        call.ctx->vu0_q_bits = bozo::vu0::div(call.ctx, vf[0].u[3], vf[24].u[2]);
                        /* vwaitq: Q is ready at once */
                        bozo::vu0::mul(call.ctx, vf[14], vf[14], bozo::vu0::broadcast(call.ctx->vu0_q_bits), 12);
                        call.ctx->vu0_q_bits = bozo::vu0::div(call.ctx, vf[0].u[3], vf[25].u[2]);
                        bozo::vu0::max(vf[30], vf[30], vf[13], 15);
                        bozo::vu0::mini(vf[31], vf[31], vf[13], 15);
                        /* vwaitq: Q is ready at once */
                        bozo::vu0::mul(call.ctx, vf[15], vf[15], bozo::vu0::broadcast(call.ctx->vu0_q_bits), 12);
                        call.ctx->vu0_q_bits = bozo::vu0::div(call.ctx, vf[0].u[3], vf[26].u[2]);
                        bozo::vu0::max(vf[30], vf[30], vf[14], 15);
                        bozo::vu0::mini(vf[31], vf[31], vf[14], 15);
                        /* vwaitq: Q is ready at once */
                        bozo::vu0::mul(call.ctx, vf[16], vf[16], bozo::vu0::broadcast(call.ctx->vu0_q_bits), 12);
                        call.ctx->vu0_q_bits = bozo::vu0::div(call.ctx, vf[0].u[3], vf[27].u[2]);
                        bozo::vu0::max(vf[30], vf[30], vf[15], 15);
                        bozo::vu0::mini(vf[31], vf[31], vf[15], 15);
                        bozo::vu0::max(vf[30], vf[30], vf[16], 15);
                        bozo::vu0::mini(vf[31], vf[31], vf[16], 15);
                        /* vwaitq: Q is ready at once */
                        bozo::vu0::mul(call.ctx, vf[17], vf[17], bozo::vu0::broadcast(call.ctx->vu0_q_bits), 12);
                        /* vnop */
                        /* vnop */
                        bozo::vu0::max(vf[30], vf[30], vf[17], 15);
                        bozo::vu0::mini(vf[31], vf[31], vf[17], 15);
                        sq(call.ram, r[3].uw[0], &vf[30]);
                        sq(call.ram, r[2].uw[0], &vf[31]);
                    }
                    f[4] = DC_FIELD(MgRenderInfo, nearDist, call.ram, r[16].uw[0]);
                    f[5] = DC_FIELD(MgRenderInfo, word31C, call.ram, r[16].uw[0]);
                    goto L129c18;
                L129a9c:
                    r[21] = {};
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[18].uw[0] + 0xba)));
                    if (r[2].ud[0] != 0)
                    {
                        r[2].ud[0] = 0x40000000;
                        f[1] = r[2].uw[0];
                        if (!bozo_native_instruction(call.ram, call.ctx, call.rt, 0x129ab4)) // the port's native site
                            r[2].ud[0] = 0x43a00000;
                        f[0] = r[2].uw[0];
                        f[0] = bozo::fmul(call.ctx, f[0], f[20]);
                        f[2] = bozo::fmul(call.ctx, f[1], f[0]);
                        r[2].ud[0] = 0x42e00000;
                        f[0] = r[2].uw[0];
                        f[0] = bozo::fmul(call.ctx, f[0], f[20]);
                        f[3] = bozo::fmul(call.ctx, f[1], f[0]);
                    }
                    else
                    {
                        if (!bozo_native_instruction(call.ram, call.ctx, call.rt, 0x129ae4)) // the port's native site
                            r[2].ud[0] = 0x43a00000;
                        f[0] = r[2].uw[0];
                        f[2] = bozo::fmul(call.ctx, f[0], f[20]);
                        r[2].ud[0] = 0x42e00000;
                        f[0] = r[2].uw[0];
                        f[3] = bozo::fmul(call.ctx, f[0], f[20]);
                    }
                    f[0] = word(call, call.sp() + 0x2b0);
                    {
                        const bool c = bozo::ps2f::le(f[0], f[2]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L129c20;
                    }
                    f[1] = word(call, call.sp() + 0x2a0);
                    f[0] = f[2] ^ 0x80000000;
                    {
                        const bool c = bozo::ps2f::lt(f[1], f[0]);
                        call.leaveCondition(c);
                        if (c)
                            goto L129c20;
                    }
                    f[0] = word(call, call.sp() + 0x2b4);
                    {
                        const bool c = bozo::ps2f::le(f[0], f[3]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L129c20;
                    }
                    f[1] = word(call, call.sp() + 0x2a4);
                    f[0] = f[3] ^ 0x80000000;
                    {
                        const bool c = bozo::ps2f::lt(f[1], f[0]);
                        call.leaveCondition(c);
                        if (c)
                            goto L129c20;
                    }
                    f[0] = word(call, call.sp() + 0x2a8);
                    {
                        const bool c = bozo::ps2f::lt(f[0], f[4]);
                        call.leaveCondition(c);
                        if (c)
                            goto L129c20;
                    }
                    f[0] = word(call, call.sp() + 0x2b8);
                    {
                        const bool c = bozo::ps2f::lt(f[0], f[5]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L129b88;
                    }
                    r[19].ud[0] = 8;
                L129b88:
                    r[2].ud[0] = 0x45000000;
                    f[0] = r[2].uw[0];
                    f[1] = bozo::fmul(call.ctx, f[0], f[20]);
                    f[0] = gpWord(call, -0x7f70);
                    f[2] = bozo::fmul(call.ctx, f[0], f[1]);
                    f[0] = word(call, call.sp() + 0x2b8);
                    {
                        const bool c = bozo::ps2f::le(f[0], f[4]);
                        call.leaveCondition(c);
                        if (c)
                            goto L129c0c;
                    }
                    f[0] = word(call, call.sp() + 0x2a0);
                    {
                        const bool c = bozo::ps2f::lt(f[0], f[2]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L129c0c;
                    }
                    f[0] = word(call, call.sp() + 0x2b0);
                    f[1] = f[2] ^ 0x80000000;
                    {
                        const bool c = bozo::ps2f::le(f[0], f[1]);
                        call.leaveCondition(c);
                        if (c)
                            goto L129c0c;
                    }
                    f[0] = word(call, call.sp() + 0x2a4);
                    {
                        const bool c = bozo::ps2f::lt(f[0], f[2]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L129c0c;
                    }
                    f[0] = word(call, call.sp() + 0x2b4);
                    {
                        const bool c = bozo::ps2f::le(f[0], f[1]);
                        call.leaveCondition(c);
                        if (c)
                            goto L129c0c;
                    }
                    r[20].ud[0] = 8;
                L129c0c:
                    r[21].ud[0] = 1;
                    goto L129c20;
                L129c18:
                    if (r[22].ud[0] == 0)
                    {
                        if (call.checkpoint(32, 0x129a9c))
                            return;
                        goto L129a9c;
                    }
                }
            }
        }
    L129c20:
        f[0] = word(call, r[18].uw[0] + 0xb4);
        DC_FIELD(MgRenderInfo, word31C, call.ram, r[16].uw[0]) = f[0];
        r[2].ud[0] = 0 < r[19].ud[0] ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = sd(r[20].ud[0]) < 8 ? 1 : 0;
        }
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[18].uw[0] + 0xb8)));
            r[2].ud[0] = 0 < r[2].ud[0] ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = sx(DC_FIELD(MgRenderInfo, scissorForce, call.ram, r[16].uw[0]));
                r[2].ud[0] = 0 < r[2].ud[0] ? 1 : 0;
            }
        }
        r[2].ud[0] = r[2].ud[0] & 0xff;
        DC_FIELD(MgRenderInfo, word314, call.ram, r[16].uw[0]) = r[2].uw[0];
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[18].uw[0] + 0xbc)));
        DC_FIELD(MgRenderInfo, word324, call.ram, r[16].uw[0]) = r[2].uw[0];
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[18].uw[0] + 0x106)));
        DC_FIELD(MgRenderInfo, frameAttrM, call.ram, r[16].uw[0]) = r[2].uw[0];
        DC_FIELD(MgRenderInfo, word310, call.ram, r[16].uw[0]) = 0;
        r[2].ud[0] = sd(r[20].ud[0]) < 8 ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[18].uw[0] + 0xba)));
            if (r[2].ud[0] == 0)
                goto L129c98;
        }
        r[2].ud[0] = sx(DC_FIELD(MgRenderInfo, word310, call.ram, r[16].uw[0]));
        r[2].ud[0] = r[2].ud[0] | 0x1;
        DC_FIELD(MgRenderInfo, word310, call.ram, r[16].uw[0]) = r[2].uw[0];
    L129c98:
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[18].uw[0] + 0xba)));
        if (r[2].ud[0] != 0)
        {
            r[21].ud[0] = 1;
        }
        r[2].ud[0] = sx(DC_FIELD(MgRenderInfo, word314, call.ram, r[16].uw[0]));
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = sx(DC_FIELD(MgRenderInfo, word310, call.ram, r[16].uw[0]));
            r[2].ud[0] = r[2].ud[0] | 0x2;
            DC_FIELD(MgRenderInfo, word310, call.ram, r[16].uw[0]) = r[2].uw[0];
        }
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[18].uw[0] + 0xbb)));
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = sx(DC_FIELD(MgRenderInfo, word310, call.ram, r[16].uw[0]));
            r[2].ud[0] = r[2].ud[0] | 0x4;
            DC_FIELD(MgRenderInfo, word310, call.ram, r[16].uw[0]) = r[2].uw[0];
        }
        r[2].ud[0] = sx(word(call, r[18].uw[0] + 0x260));
        if (r[2].ud[0] != 0)
        {
            if (r[21].ud[0] != 0)
            {
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[18].uw[0] + 0xb0)));
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = sx(DC_FIELD(MgRenderInfo, drawMode, call.ram, r[16].uw[0]));
                    if (r[2].ud[0] == 0)
                    {
                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[18].uw[0] + 0x100)));
                        if (sd(r[2].ud[0]) >= 0)
                        {
                            r[2].ud[0] = byte(call, r[18].uw[0] + 0x100);
                            r[4].ud[0] = half(call, call.sp() + 0x2d8);
                            r[3].ud[0] = sx(r[2].uw[0] << 4);
                            r[2].ud[0] = sx(0xfffff00f);
                            r[2].ud[0] = r[4].ud[0] & r[2].ud[0];
                            r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
                            half(call, call.sp() + 0x2d8) = static_cast<uint16_t>(r[2].uw[0]);
                        }
                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[18].uw[0] + 0x105)));
                        if (r[2].ud[0] != 0)
                        {
                            r[4].ud[0] = byte(call, call.sp() + 0x2da);
                            r[3].ud[0] = 0 + 0x1;
                            r[2].ud[0] = sx(0xfffffffe);
                            r[2].ud[0] = r[4].ud[0] & r[2].ud[0];
                            r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
                            byte(call, call.sp() + 0x2da) = static_cast<uint8_t>(r[2].uw[0]);
                            r[4].ud[0] = byte(call, call.sp() + 0x2da);
                            r[3].ud[0] = 0 + 0x2;
                            r[2].ud[0] = sx(0xfffffff9);
                            r[2].ud[0] = r[4].ud[0] & r[2].ud[0];
                            r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
                            byte(call, call.sp() + 0x2da) = static_cast<uint8_t>(r[2].uw[0]);
                        }
                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[18].uw[0] + 0x104)));
                        r[2].ud[0] = 0 < r[2].ud[0] ? 1 : 0;
                        r[2].ud[0] = r[2].ud[0] ^ 0x1;
                        r[4].ud[0] = byte(call, call.sp() + 0x2e4);
                        r[3].ud[0] = r[2].ud[0] & 0x1;
                        r[2].ud[0] = sx(0xfffffffe);
                        r[2].ud[0] = r[4].ud[0] & r[2].ud[0];
                        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
                        byte(call, call.sp() + 0x2e4) = static_cast<uint8_t>(r[2].uw[0]);
                        r[3].ud[0] = sx(call.sp() + 0x2e8);
                        r[2].ud[0] = dword(call, call.gpRelative(-0x7408));
                        dword(call, r[3].uw[0]) = r[2].ud[0];
                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[18].uw[0] + 0x102)));
                        if (r[2].ud[0] != 0)
                        {
                            if (sd(r[2].ud[0]) > 0)
                            {
                                r[3].ud[0] = byte(call, call.sp() + 0x2e8);
                                r[5].ud[0] = 0 & 0x3;
                                r[2].ud[0] = sx(0xfffffffc);
                                r[2].ud[0] = r[3].ud[0] & r[2].ud[0];
                                r[2].ud[0] = r[2].ud[0] | r[5].ud[0];
                                byte(call, call.sp() + 0x2e8) = static_cast<uint8_t>(r[2].uw[0]);
                                r[4].ud[0] = byte(call, call.sp() + 0x2e8);
                                r[3].ud[0] = 0 + 0x8;
                                r[2].ud[0] = sx(0xfffffff3);
                                r[2].ud[0] = r[4].ud[0] & r[2].ud[0];
                                r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
                                byte(call, call.sp() + 0x2e8) = static_cast<uint8_t>(r[2].uw[0]);
                                r[4].ud[0] = byte(call, call.sp() + 0x2e8);
                                r[3].ud[0] = sx(r[5].uw[0] << 4);
                                r[2].ud[0] = sx(0xffffffcf);
                                r[2].ud[0] = r[4].ud[0] & r[2].ud[0];
                                r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
                                byte(call, call.sp() + 0x2e8) = static_cast<uint8_t>(r[2].uw[0]);
                                r[4].ud[0] = byte(call, call.sp() + 0x2e8);
                                r[3].ud[0] = 0 + 0x40;
                                r[2].ud[0] = sx(0xffffff3f);
                                r[2].ud[0] = r[4].ud[0] & r[2].ud[0];
                                r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
                                byte(call, call.sp() + 0x2e8) = static_cast<uint8_t>(r[2].uw[0]);
                            }
                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[18].uw[0] + 0x102)));
                            if (sd(r[2].ud[0]) < 0)
                            {
                                r[4].ud[0] = byte(call, call.sp() + 0x2e8);
                                r[3].ud[0] = 0 + 0x2;
                                r[2].ud[0] = sx(0xfffffffc);
                                r[2].ud[0] = r[4].ud[0] & r[2].ud[0];
                                r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
                                byte(call, call.sp() + 0x2e8) = static_cast<uint8_t>(r[2].uw[0]);
                                r[4].ud[0] = byte(call, call.sp() + 0x2e8);
                                r[5].ud[0] = 0 & 0x3;
                                r[3].ud[0] = sx(r[5].uw[0] << 2);
                                r[2].ud[0] = sx(0xfffffff3);
                                r[2].ud[0] = r[4].ud[0] & r[2].ud[0];
                                r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
                                byte(call, call.sp() + 0x2e8) = static_cast<uint8_t>(r[2].uw[0]);
                                r[4].ud[0] = byte(call, call.sp() + 0x2e8);
                                r[3].ud[0] = sx(r[5].uw[0] << 4);
                                r[2].ud[0] = sx(0xffffffcf);
                                r[2].ud[0] = r[4].ud[0] & r[2].ud[0];
                                r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
                                byte(call, call.sp() + 0x2e8) = static_cast<uint8_t>(r[2].uw[0]);
                                r[4].ud[0] = byte(call, call.sp() + 0x2e8);
                                r[3].ud[0] = 0 + 0x40;
                                r[2].ud[0] = sx(0xffffff3f);
                                r[2].ud[0] = r[4].ud[0] & r[2].ud[0];
                                r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
                                byte(call, call.sp() + 0x2e8) = static_cast<uint8_t>(r[2].uw[0]);
                            }
                        }
                        r[5].ud[0] = sx(call.sp() + 0x2d8);
                        r[6].ud[0] = sx(call.sp() + 0x2e0);
                        r[7].ud[0] = sx(call.sp() + 0x2e8);
                        r[4] = r[17];
                        if (call.callGuest(8, 0x129360, 0x129e94)) // SetGsReg3
                            return;
                    L129e94:
                        r[2].ud[0] = sx(r[2].uw[0] << 2);
                        r[17].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
                    }
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[18].uw[0] + 0xc4)));
                    if (r[2].ud[0] == 0)
                    {
                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[18].uw[0] + 0xe1)));
                        if (r[2].ud[0] == 0)
                            goto L129fa8;
                    }
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[18].uw[0] + 0xe1)));
                    if (r[2].ud[0] != 0)
                    {
                        f[0] = DC_FIELD(MgRenderInfo, light0ColorR, call.ram, r[16].uw[0]);
                        word(call, call.sp() + 0x2c0) = f[0];
                        f[0] = DC_FIELD(MgRenderInfo, light0ColorG, call.ram, r[16].uw[0]);
                        word(call, call.sp() + 0x2c4) = f[0];
                        f[0] = DC_FIELD(MgRenderInfo, light0ColorB, call.ram, r[16].uw[0]);
                        word(call, call.sp() + 0x2c8) = f[0];
                        r[4].ud[0] = sx(call.sp() + 0x160);
                        r[5].ud[0] = sx(r[16].uw[0] + 0x110);
                        if (call.callGuest(8, 0x121840, 0x129ee8)) // sceVu0CopyMatrix
                            return;
                    L129ee8:
                        r[2].ud[0] = sx(r[16].uw[0] + 0x110);
                        bozo::vu0::sub(call.ctx, vf[15], vf[15], vf[15], 15);
                        sq(call.ram, r[2].uw[0], &vf[15]);
                        sq(call.ram, (r[2].uw[0] + 0x10), &vf[15]);
                        sq(call.ram, (r[2].uw[0] + 0x20), &vf[15]);
                        sq(call.ram, (r[2].uw[0] + 0x30), &vf[15]);
                        lq(call.ram, (r[16].uw[0] + 0x190), &r[3]);
                        r[2].ud[0] = sx(call.sp() + 0x1a0);
                        sq(call.ram, r[2].uw[0], &r[3]);
                        f[2] = DC_FIELD(MgRenderInfo, ambientR, call.ram, r[16].uw[0]);
                        f[1] = gpWord(call, -0x7f84);
                        f[0] = word(call, call.sp() + 0x2c0);
                        f[0] = bozo::fmul(call.ctx, f[1], f[0]);
                        f[0] = bozo::fadd(call.ctx, f[2], f[0]);
                        DC_FIELD(MgRenderInfo, ambientR, call.ram, r[16].uw[0]) = f[0];
                        f[2] = DC_FIELD(MgRenderInfo, ambientG, call.ram, r[16].uw[0]);
                        f[1] = gpWord(call, -0x7f84);
                        f[0] = word(call, call.sp() + 0x2c4);
                        f[0] = bozo::fmul(call.ctx, f[1], f[0]);
                        f[0] = bozo::fadd(call.ctx, f[2], f[0]);
                        DC_FIELD(MgRenderInfo, ambientG, call.ram, r[16].uw[0]) = f[0];
                        f[2] = DC_FIELD(MgRenderInfo, ambientB, call.ram, r[16].uw[0]);
                        f[1] = gpWord(call, -0x7f84);
                        f[0] = word(call, call.sp() + 0x2c8);
                        f[0] = bozo::fmul(call.ctx, f[1], f[0]);
                        f[0] = bozo::fadd(call.ctx, f[2], f[0]);
                        DC_FIELD(MgRenderInfo, ambientB, call.ram, r[16].uw[0]) = f[0];
                    }
                    else
                    {
                        r[4].ud[0] = sx(call.sp() + 0x160);
                        r[5].ud[0] = sx(r[16].uw[0] + 0x110);
                        if (call.callGuest(8, 0x121840, 0x129f6c)) // sceVu0CopyMatrix
                            return;
                    L129f6c:
                        r[2].ud[0] = sx(r[16].uw[0] + 0x110);
                        bozo::vu0::sub(call.ctx, vf[15], vf[15], vf[15], 15);
                        sq(call.ram, r[2].uw[0], &vf[15]);
                        sq(call.ram, (r[2].uw[0] + 0x10), &vf[15]);
                        sq(call.ram, (r[2].uw[0] + 0x20), &vf[15]);
                        sq(call.ram, (r[2].uw[0] + 0x30), &vf[15]);
                        lq(call.ram, (r[16].uw[0] + 0x190), &r[3]);
                        r[2].ud[0] = sx(call.sp() + 0x1a0);
                        sq(call.ram, r[2].uw[0], &r[3]);
                        f[0] = word(call, r[18].uw[0] + 0xd0);
                        DC_FIELD(MgRenderInfo, ambientR, call.ram, r[16].uw[0]) = f[0];
                        f[0] = word(call, r[18].uw[0] + 0xd4);
                        DC_FIELD(MgRenderInfo, ambientG, call.ram, r[16].uw[0]) = f[0];
                        f[0] = word(call, r[18].uw[0] + 0xd8);
                        DC_FIELD(MgRenderInfo, ambientB, call.ram, r[16].uw[0]) = f[0];
                    }
                L129fa8:
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[18].uw[0] + 0xba)));
                    if (r[2].ud[0] != 0)
                    {
                        r[4].ud[0] = sx(word(call, r[18].uw[0] + 0x260));
                        r[5] = {};
                        r[25].ud[0] = sx(word(call, r[4].uw[0] + 0x8));
                        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x14));
                        if (call.callGuest(8, r[25].uw[0], 0x129fcc))
                            return;
                    }
                L129fcc:
                    byte(call, r[18].uw[0] + 0xba) = static_cast<uint8_t>(0);
                    r[4].ud[0] = sx(word(call, r[18].uw[0] + 0x260));
                    r[5] = r[17];
                    r[6].ud[0] = sx(call.sp() + 0xa0);
                    r[7] = r[16];
                    r[8].ud[0] = 6;
                    r[9] = {};
                    r[10] = {};
                    r[11] = {};
                    r[25].ud[0] = sx(word(call, r[4].uw[0] + 0x8));
                    r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x18));
                    if (call.callGuest(8, r[25].uw[0], 0x12a000))
                        return;
                L12a000:
                    r[2].ud[0] = sx(r[2].uw[0] << 2);
                    r[17].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[18].uw[0] + 0xc4)));
                    if (r[2].ud[0] == 0)
                    {
                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[18].uw[0] + 0xe1)));
                        if (r[2].ud[0] == 0)
                            goto L12a03c;
                    }
                    r[4].ud[0] = sx(r[16].uw[0] + 0x110);
                    r[5].ud[0] = sx(call.sp() + 0x160);
                    if (call.callGuest(8, 0x121840, 0x12a030)) // sceVu0CopyMatrix
                        return;
                L12a030:
                    r[2].ud[0] = sx(call.sp() + 0x1a0);
                    lq(call.ram, r[2].uw[0], &r[2]);
                    sq(call.ram, (r[16].uw[0] + 0x190), &r[2]);
                L12a03c:
                    r[2].ud[0] = sx(DC_FIELD(MgRenderInfo, drawMode, call.ram, r[16].uw[0]));
                    if (r[2].ud[0] == 0)
                    {
                        r[5].ud[0] = sx(call.gpRelative(-0x7418));
                        r[6].ud[0] = sx(call.gpRelative(-0x7410));
                        r[7].ud[0] = sx(call.gpRelative(-0x7408));
                        r[4] = r[17];
                        if (call.callGuest(8, 0x129360, 0x12a060)) // SetGsReg3
                            return;
                    L12a060:
                        r[2].ud[0] = sx(r[2].uw[0] << 2);
                        r[17].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
                    }
                }
            }
        }
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[18].uw[0] + 0xb0)));
        r[2].ud[0] = r[2].ud[0] & 0x2;
        if (r[2].ud[0] == 0)
        {
            r[18].ud[0] = sx(word(call, r[18].uw[0] + 0x138));
            goto L12a0c0;
        L12a084:
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[18].uw[0] + 0xb0)));
            r[2].ud[0] = r[2].ud[0] & 0x4;
            if (r[2].ud[0] == 0)
            {
                r[4] = r[18];
                r[5] = r[17];
                r[6] = r[16];
                r[25].ud[0] = sx(word(call, r[18].uw[0] + 0x250));
                r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x8));
                if (call.callGuest(8, r[25].uw[0], 0x12a0b0))
                    return;
            L12a0b0:
                r[2].ud[0] = sx(r[2].uw[0] << 2);
                r[17].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
            }
            r[18].ud[0] = sx(word(call, r[18].uw[0] + 0x13c));
        L12a0c0:
            if (r[18].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x12a084))
                    return;
                goto L12a084;
            }
        }
        r[2].ud[0] = sx(r[17].uw[0] - r[23].uw[0]);
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 2));
    L12a0d0:
        f[23] = word(call, call.sp() + 0xc);
        f[22] = word(call, call.sp() + 0x8);
        f[21] = word(call, call.sp() + 0x4);
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0x2f0, saves);
    }
    DC_RESUMES(0x129400, 0x12949c, 0x1294ac, 0x1294b8, 0x1294c8, 0x1294d8, 0x12950c, 0x129520, 0x129538, 0x129574,
               0x129588, 0x129598, 0x1295b0, 0x1295d8, 0x1295ec, 0x129604, 0x1296a4, 0x1296b8, 0x1296cc, 0x129730,
               0x129768, 0x1297b4, 0x129888, 0x129998, 0x129a9c, 0x129e94, 0x129ee8, 0x129f6c, 0x129fcc, 0x12a000,
               0x12a030, 0x12a060, 0x12a0b0, 0x12a084);

    // ShadowMatrix(float (*)[4], float (*)[4], float *, float *): it calls sceVu0CopyVector, sceVu0InnerProduct,
    // sceVu0Normalize.
    DC_ROUTINE(0x128f00, "ShadowMatrix__FPA4_fPA4_fPfPf", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {19, 0x40}, {18, 0x30}, {17, 0x20},
                                                                    {16, 0x10}};
        switch (call.from)
        {
        case 0x128f60: goto L128f60;
        case 0x128f70: goto L128f70;
        case 0x128f80: goto L128f80;
        case 0x128fe8: goto L128fe8;
        case 0x129020: goto L129020;
        default: break;
        }
        call.open(0x90, saves);
        word(call, call.sp() + 0x8) = f[22];
        word(call, call.sp() + 0x4) = f[21];
        word(call, call.sp()) = f[20];
        r[19] = r[4];
        r[18] = r[7];
        f[0] = word(call, r[5].uw[0]);
        word(call, call.sp() + 0x60) = f[0];
        f[0] = word(call, r[5].uw[0] + 0x10);
        r[16].ud[0] = sx(call.sp() + 0x64);
        word(call, r[16].uw[0]) = f[0];
        f[0] = word(call, r[5].uw[0] + 0x20);
        r[17].ud[0] = sx(call.sp() + 0x68);
        word(call, r[17].uw[0]) = f[0];
        word(call, call.sp() + 0x6c) = 0;
        r[4].ud[0] = sx(call.sp() + 0x70);
        r[5] = r[6];
        if (call.callGuest(8, 0x121830, 0x128f60)) // sceVu0CopyVector
            return;
    L128f60:
        r[4].ud[0] = sx(call.sp() + 0x80);
        r[5] = r[18];
        if (call.callGuest(8, 0x121830, 0x128f70)) // sceVu0CopyVector
            return;
    L128f70:
        r[4].ud[0] = sx(call.sp() + 0x80);
        r[5].ud[0] = sx(call.sp() + 0x70);
        if (call.callGuest(8, 0x121620, 0x128f80)) // sceVu0InnerProduct
            return;
    L128f80:
        f[1] = 0;
        {
            const bool c = bozo::ps2f::eq(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L128fe8;
        }
        f[1] = word(call, call.sp() + 0x70);
        f[2] = gpWord(call, -0x7f80);
        f[0] = word(call, call.sp() + 0x80);
        f[0] = bozo::fmul(call.ctx, f[2], f[0]);
        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
        word(call, call.sp() + 0x70) = f[0];
        f[1] = word(call, call.sp() + 0x74);
        f[0] = word(call, call.sp() + 0x84);
        f[0] = bozo::fmul(call.ctx, f[2], f[0]);
        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
        word(call, call.sp() + 0x74) = f[0];
        f[1] = word(call, call.sp() + 0x78);
        f[0] = word(call, call.sp() + 0x88);
        f[0] = bozo::fmul(call.ctx, f[2], f[0]);
        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
        word(call, call.sp() + 0x78) = f[0];
        r[4].ud[0] = sx(call.sp() + 0x80);
        r[5].ud[0] = sx(call.sp() + 0x70);
        if (call.callGuest(8, 0x121620, 0x128fe8)) // sceVu0InnerProduct
            return;
    L128fe8:
        r[2].ud[0] = 0x3f800000;
        f[1] = r[2].uw[0];
        f[0] = bozo::fdiv(call.ctx, f[1], f[0]);
        f[1] = word(call, call.sp() + 0x80);
        f[20] = bozo::fmul(call.ctx, f[1], f[0]);
        f[1] = word(call, call.sp() + 0x84);
        f[21] = bozo::fmul(call.ctx, f[1], f[0]);
        f[1] = word(call, call.sp() + 0x88);
        f[22] = bozo::fmul(call.ctx, f[1], f[0]);
        r[4].ud[0] = sx(call.sp() + 0x60);
        r[5] = r[4];
        if (call.callGuest(8, 0x121648, 0x129020)) // sceVu0Normalize
            return;
    L129020:
        f[5] = word(call, call.sp() + 0x60);
        f[1] = word(call, r[16].uw[0]);
        f[2] = word(call, r[17].uw[0]);
        f[6] = bozo::fmul(call.ctx, f[20], f[5]);
        f[7] = bozo::fmul(call.ctx, f[21], f[1]);
        call.ctx->facc = bozo::fadd(call.ctx, f[6], f[7]);
        f[8] = bozo::fmul(call.ctx, f[22], f[2]);
        f[3] = bozo::fmadd(call.ctx, call.ctx->facc, f[22], f[2]);
        r[3].ud[0] = 0xffffffffbf800000ull;
        f[0] = r[3].uw[0];
        f[4] = bozo::fdiv(call.ctx, f[0], f[3]);
        f[0] = bozo::fsub(call.ctx, f[6], f[3]);
        f[0] = bozo::fmul(call.ctx, f[4], f[0]);
        word(call, r[19].uw[0]) = f[0];
        f[0] = bozo::fmul(call.ctx, f[21], f[5]);
        f[0] = bozo::fmul(call.ctx, f[4], f[0]);
        word(call, r[19].uw[0] + 0x10) = f[0];
        f[0] = bozo::fmul(call.ctx, f[22], f[5]);
        f[0] = bozo::fmul(call.ctx, f[4], f[0]);
        word(call, r[19].uw[0] + 0x20) = f[0];
        f[0] = f[5] ^ 0x80000000;
        f[0] = bozo::fmul(call.ctx, f[4], f[0]);
        word(call, r[19].uw[0] + 0x30) = f[0];
        f[0] = bozo::fmul(call.ctx, f[20], f[1]);
        f[0] = bozo::fmul(call.ctx, f[4], f[0]);
        word(call, r[19].uw[0] + 0x4) = f[0];
        f[0] = bozo::fsub(call.ctx, f[7], f[3]);
        f[0] = bozo::fmul(call.ctx, f[4], f[0]);
        word(call, r[19].uw[0] + 0x14) = f[0];
        f[0] = bozo::fmul(call.ctx, f[22], f[1]);
        f[0] = bozo::fmul(call.ctx, f[4], f[0]);
        word(call, r[19].uw[0] + 0x24) = f[0];
        f[0] = f[1] ^ 0x80000000;
        f[0] = bozo::fmul(call.ctx, f[4], f[0]);
        word(call, r[19].uw[0] + 0x34) = f[0];
        f[0] = bozo::fmul(call.ctx, f[20], f[2]);
        f[0] = bozo::fmul(call.ctx, f[4], f[0]);
        word(call, r[19].uw[0] + 0x8) = f[0];
        f[0] = bozo::fmul(call.ctx, f[21], f[2]);
        f[0] = bozo::fmul(call.ctx, f[4], f[0]);
        word(call, r[19].uw[0] + 0x18) = f[0];
        f[0] = bozo::fsub(call.ctx, f[8], f[3]);
        f[0] = bozo::fmul(call.ctx, f[4], f[0]);
        word(call, r[19].uw[0] + 0x28) = f[0];
        f[0] = f[2] ^ 0x80000000;
        f[0] = bozo::fmul(call.ctx, f[4], f[0]);
        word(call, r[19].uw[0] + 0x38) = f[0];
        word(call, r[19].uw[0] + 0xc) = 0;
        word(call, r[19].uw[0] + 0x1c) = 0;
        word(call, r[19].uw[0] + 0x2c) = 0;
        f[0] = f[3] ^ 0x80000000;
        f[0] = bozo::fmul(call.ctx, f[4], f[0]);
        word(call, r[19].uw[0] + 0x3c) = f[0];
        f[22] = word(call, call.sp() + 0x8);
        f[21] = word(call, call.sp() + 0x4);
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0x90, saves);
    }
    DC_RESUMES(0x128f00, 0x128f60, 0x128f70, 0x128f80, 0x128fe8, 0x129020);

    // CFrame::DrawVu1(unsigned int *, RenderInfo *): a leaf (no calls).
    DC_ROUTINE(0x12a1a0, "DrawVu1__6CFrameFPUiP10RenderInfo", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2] = {};
        return;
    }

    // CDataAlloc<1,1690000>::Align64(): it calls printf.
    DC_ROUTINE(0x127aa0, "Align64__21CDataAlloc<1,1690000>Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x127b1c: goto L127b1c;
        default: break;
        }
        call.open(0x10, saves);
        r[1].ud[0] = 0x19d0000;
        r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
        r[5].ud[0] = sx(word(call, r[1].uw[0] - 0x6700));
        r[3].ud[0] = sx(r[5].uw[0] << 4);
        r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
        r[6].ud[0] = r[3].ud[0] & 0x3f;
        if (r[6].ud[0] != 0)
        {
            r[3].ud[0] = 0x40;
            r[3].ud[0] = sx(r[3].uw[0] - r[6].uw[0]);
            r[3].ud[0] = sx(r[3].uw[0] >> 4);
            r[3].ud[0] = sx(r[5].uw[0] + r[3].uw[0]);
            r[1].ud[0] = 0x19d0000;
            r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
            word(call, r[1].uw[0] - 0x6700) = r[3].uw[0];
        }
        r[1].ud[0] = 0x19d0000;
        r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
        r[5].ud[0] = sx(word(call, r[1].uw[0] - 0x6700));
        r[3].ud[0] = 0x190000;
        r[6].ud[0] = r[3].ud[0] | 0xc990;
        r[3].ud[0] = sd(r[5].ud[0]) < sd(r[6].ud[0]) ? 1 : 0;
        if (r[3].ud[0] == 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x298dd0;
            if (call.callGuest(8, 0x104698, 0x127b1c)) // printf
                return;
        L127b1c:
            if (call.checkpoint(32, 0x127b1c))
                return;
            goto L127b1c;
        }
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x127aa0, 0x127b1c);

    // SetTextureInfo(CTexture *, char *, unsigned char *): it calls strcmp, SetTextureInfo.
    DC_ROUTINE(0x134a90, "SetTextureInfo__FP8CTexturePcPUc", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x134aec: goto L134aec;
        case 0x134b0c: goto L134b0c;
        case 0x134ac8: goto L134ac8;
        default: break;
        }
        call.open(0x60, saves);
        r[20] = r[4];
        r[19] = r[5];
        r[17] = r[6];
        r[18].ud[0] = sx(r[17].uw[0] + 0x10);
        r[16] = {};
        goto L134b14;
    L134ac8:
        if (r[19].ud[0] != 0)
        {
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[19].uw[0])));
            if (r[2].ud[0] != 0)
            {
                r[4] = r[18];
                r[5] = r[19];
                if (call.callGuest(8, 0x105420, 0x134aec)) // strcmp
                    return;
            L134aec:
                if (r[2].ud[0] != 0)
                    goto L134b0c;
            }
        }
        r[2].ud[0] = sx(word(call, r[18].uw[0] + 0x20));
        r[6].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
        r[4] = r[20];
        r[5] = r[18];
        if (call.callGuest(8, 0x134760, 0x134b0c)) // SetTextureInfo
            return;
    L134b0c:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        r[18].ud[0] = sx(r[18].uw[0] + 0x30);
    L134b14:
        r[3].ud[0] = sx(word(call, r[17].uw[0] + 0x4));
        r[3].ud[0] = r[16].ud[0] < r[3].ud[0] ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x134ac8))
                return;
            goto L134ac8;
        }
        goto out;
    out:
        call.close(0x60, saves);
    }
    DC_RESUMES(0x134a90, 0x134aec, 0x134b0c, 0x134ac8);

    // CFrameVu1::__as(CFrameVu1 &): it calls CFrame::__as.
    DC_ROUTINE(0x12a2b0, "__as__9CFrameVu1FR9CFrameVu1", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x12a2d0: goto L12a2d0;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = r[4];
        r[16] = r[5];
        if (call.callGuest(8, 0x128eb0, 0x12a2d0)) // C::__as
            return;
    L12a2d0:
        r[2].ud[0] = sx(DC_FIELD(CFrameVu1, visual, call.ram, r[16].uw[0]));
        DC_FIELD(CFrameVu1, visual, call.ram, r[17].uw[0]) = r[2].uw[0];
        r[2] = r[17];
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x12a2b0, 0x12a2d0);

    // CDataAlloc2<1>::CDataAlloc2<1>(int): a leaf (no calls).
    DC_ROUTINE(0x127b40, "__ct__14CDataAlloc2<1>Fi", leaf, v0)
    {
        auto &r = call.ctx->r;
        word(call, r[4].uw[0] + 0xc) = r[5].uw[0];
        word(call, r[4].uw[0] + 0x8) = 0;
        word(call, r[4].uw[0] + 0x4) = 0;
        if (sd(r[5].ud[0]) < 0)
        {
            r[2] = r[4];
        }
        else
        {
            r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x4));
            word(call, r[4].uw[0]) = r[2].uw[0];
            r[2] = r[4];
        }
        return;
    }

    // __nw(...): a leaf (no calls).
    DC_ROUTINE(0x127b80, "__nw__FUiP1", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2] = r[5];
        return;
    }

    // __nwa(...): a leaf (no calls).
    DC_ROUTINE(0x127b90, "__nwa__FUiP1", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2] = r[5];
        return;
    }

    // CFrame::__as(CFrame &): it calls memcpy.
    DC_ROUTINE(0x128eb0, "__as__6CFrameFR6CFrame", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x128ecc: goto L128ecc;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        r[6].ud[0] = 0x260;
        if (call.callGuest(8, 0x1033b0, 0x128ecc)) // memcpy
            return;
    L128ecc:
        DC_FIELD(CFrame, brother, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CFrame, child, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CFrame, parent, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CFrame, matrixValid, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CFrame, noRotation, call.ram, r[16].uw[0]) = 0;
        r[2] = r[16];
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x128eb0, 0x128ecc);

    // CFrame::CFrame(): it calls CFrameAttr::CFrameAttr, CFrame::Initialize.
    DC_ROUTINE(0x12a1c0, "__ct__6CFrameFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x12a1e8: goto L12a1e8;
        case 0x12a1f4: goto L12a1f4;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        r[2].ud[0] = 0x2a0000;
        r[2].ud[0] = 0x2a1130;
        DC_FIELD(CFrame, vtable, call.ram, r[4].uw[0]) = r[2].uw[0];
        r[4].ud[0] = sx(r[16].uw[0] + 0xb0);
        if (call.callGuest(8, 0x127d40, 0x12a1e8)) // C::__ct
            return;
    L12a1e8:
        r[4] = r[16];
        if (call.callGuest(8, 0x127d70, 0x12a1f4)) // CFrame::Initialize
            return;
    L12a1f4:
        r[2] = r[16];
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x12a1c0, 0x12a1e8, 0x12a1f4);

    // CFrameVu1::CFrameVu1(): it calls CFrame::CFrame, CFrameVu1::Initialize.
    DC_ROUTINE(0x12a260, "__ct__9CFrameVu1Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x12a278: goto L12a278;
        case 0x12a290: goto L12a290;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        if (call.callGuest(8, 0x12a1c0, 0x12a278)) // C::__ct
            return;
    L12a278:
        r[2].ud[0] = 0x2a0000;
        r[2].ud[0] = 0x2a1150;
        DC_FIELD(CFrameVu1, vtable, call.ram, r[16].uw[0]) = r[2].uw[0];
        r[4] = r[16];
        if (call.callGuest(8, 0x12a230, 0x12a290)) // CFrameVu1::Initialize
            return;
    L12a290:
        r[2] = r[16];
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x12a260, 0x12a278, 0x12a290);

    // CVisual::CVisual(): a leaf (no calls).
    DC_ROUTINE(0x134b60, "__ct__7CVisualFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x134b8c: goto L134b8c;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        r[2].ud[0] = 0x2a0000;
        r[2].ud[0] = 0x2a1168;
        DC_FIELD(CVisual, vtable, call.ram, r[4].uw[0]) = r[2].uw[0];
        r[25].ud[0] = sx(DC_FIELD(CVisual, vtable, call.ram, r[16].uw[0]));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x8));
        if (call.callGuest(8, r[25].uw[0], 0x134b8c))
            return;
    L134b8c:
        r[2] = r[16];
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x134b60, 0x134b8c);

    // CVisualVu1::CVisualVu1(): it calls CVisual::CVisual.
    DC_ROUTINE(0x134f00, "__ct__10CVisualVu1Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x134f18: goto L134f18;
        case 0x134f38: goto L134f38;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        if (call.callGuest(8, 0x134b60, 0x134f18)) // CVisual::__ct
            return;
    L134f18:
        r[2].ud[0] = 0x2a0000;
        r[2].ud[0] = 0x2a11c0;
        DC_FIELD(CVisualVu1, vtable, call.ram, r[16].uw[0]) = r[2].uw[0];
        r[4] = r[16];
        r[25].ud[0] = sx(DC_FIELD(CVisualVu1, vtable, call.ram, r[16].uw[0]));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x8));
        if (call.callGuest(8, r[25].uw[0], 0x134f38))
            return;
    L134f38:
        r[2] = r[16];
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x134f00, 0x134f18, 0x134f38);

    // CVisualMDTVu1::CVisualMDTVu1(): it calls CVisualVu1::CVisualVu1, CVisualMDTVu1::Initialize.
    DC_ROUTINE(0x134fb0, "__ct__13CVisualMDTVu1Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x134fc8: goto L134fc8;
        case 0x134fe0: goto L134fe0;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        if (call.callGuest(8, 0x134f00, 0x134fc8)) // CVisualVu1::__ct
            return;
    L134fc8:
        r[2].ud[0] = 0x2a0000;
        r[2].ud[0] = 0x2a11a0;
        DC_FIELD(CVisualMDTVu1, vtable, call.ram, r[16].uw[0]) = r[2].uw[0];
        r[4] = r[16];
        if (call.callGuest(8, 0x134f70, 0x134fe0)) // CVisualMDTVu1::Initialize
            return;
    L134fe0:
        r[2] = r[16];
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x134fb0, 0x134fc8, 0x134fe0);

    // SetGsReg3(unsigned int *, unsigned long *, unsigned long *, unsigned long *): a leaf (no calls).
    DC_ROUTINE(0x129360, "SetGsReg3__FPUiPUlPUlPUl", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = 0x10000000;
        r[2].ud[0] = r[2].ud[0] | 0x5;
        word(call, r[4].uw[0]) = r[2].uw[0];
        word(call, r[4].uw[0] + 0x4) = 0;
        word(call, r[4].uw[0] + 0x8) = 0;
        word(call, r[4].uw[0] + 0xc) = 0;
        word(call, r[4].uw[0] + 0x10) = 0;
        word(call, r[4].uw[0] + 0x14) = 0;
        word(call, r[4].uw[0] + 0x18) = 0;
        r[2].ud[0] = 0x50000000;
        r[2].ud[0] = r[2].ud[0] | 0x4;
        word(call, r[4].uw[0] + 0x1c) = r[2].uw[0];
        r[2].ud[0] = 0x8001;
        word(call, r[4].uw[0] + 0x20) = r[2].uw[0];
        r[2].ud[0] = 0x30000000;
        word(call, r[4].uw[0] + 0x24) = r[2].uw[0];
        r[2].ud[0] = 0xeee;
        word(call, r[4].uw[0] + 0x28) = r[2].uw[0];
        word(call, r[4].uw[0] + 0x2c) = 0;
        r[2].ud[0] = dword(call, r[5].uw[0]);
        dword(call, r[4].uw[0] + 0x30) = r[2].ud[0];
        r[2].ud[0] = 0x47;
        word(call, r[4].uw[0] + 0x38) = r[2].uw[0];
        word(call, r[4].uw[0] + 0x3c) = 0;
        r[2].ud[0] = dword(call, r[6].uw[0]);
        dword(call, r[4].uw[0] + 0x40) = r[2].ud[0];
        r[2].ud[0] = 0x4e;
        word(call, r[4].uw[0] + 0x48) = r[2].uw[0];
        word(call, r[4].uw[0] + 0x4c) = 0;
        r[2].ud[0] = dword(call, r[7].uw[0]);
        dword(call, r[4].uw[0] + 0x50) = r[2].ud[0];
        r[2].ud[0] = 0x42;
        word(call, r[4].uw[0] + 0x58) = r[2].uw[0];
        word(call, r[4].uw[0] + 0x5c) = 0;
        r[2].ud[0] = 0x18;
        return;
    }
    DC_REPLACED(0x129360);

    // CFrameVu1::DrawVu1(sceVif1Packet *, RenderInfo *): it calls sceVif1PkTerminate, sceVif1PkReserve.
    DC_ROUTINE(0x12a110, "DrawVu1__9CFrameVu1FP13sceVif1PacketP10RenderInfo", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x12a13c: goto L12a13c;
        case 0x12a158: goto L12a158;
        case 0x12a16c: goto L12a16c;
        default: break;
        }
        call.open(0x240, saves);
        r[18] = r[4];
        r[17] = r[5];
        r[16] = r[6];
        r[4] = r[17];
        if (call.callGuest(8, 0x120c28, 0x12a13c)) // sceVif1PkTerminate
            return;
    L12a13c:
        r[4] = r[18];
        r[5].ud[0] = sx(DC_FIELD(Vif1Packet, current, call.ram, r[17].uw[0]));
        r[6] = r[16];
        r[25].ud[0] = sx(DC_FIELD(CFrameVu1, vtable, call.ram, r[18].uw[0]));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x8));
        if (call.callGuest(8, r[25].uw[0], 0x12a158))
            return;
    L12a158:
        r[16] = r[2];
        r[4] = r[17];
        r[5] = r[16];
        if (call.callGuest(8, 0x120f78, 0x12a16c)) // sceVif1PkReserve
            return;
    L12a16c:
        r[2] = r[16];
        goto out;
    out:
        call.close(0x240, saves);
    }
    DC_RESUMES(0x12a110, 0x12a13c, 0x12a158, 0x12a16c);
    DC_REPLACED(0x12a110);

    // CVisualVu1::DrawVu1(sceVif1Packet *, float (*)[4], RenderInfo *, VU1_PROGRAM, i *, int): it calls
    // sceVif1PkTerminate, CVisualVu1::DrawVu1, sceVif1PkReserve.
    DC_ROUTINE(0x134bc0, "DrawVu1__10CVisualVu1FP13sceVif1PacketPA4_fP10RenderInfo11VU1_PROGRAMP1ii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x80}, {23, 0x70}, {22, 0x60}, {21, 0x50},
                                                                    {20, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x134c14: goto L134c14;
        case 0x134c3c: goto L134c3c;
        case 0x134c50: goto L134c50;
        default: break;
        }
        call.open(0x90, saves);
        r[23] = r[4];
        r[22] = r[5];
        r[21] = r[6];
        r[20] = r[7];
        r[19] = r[8];
        r[18] = r[9];
        r[17] = r[10];
        r[16] = r[11];
        r[4] = r[22];
        if (call.callGuest(8, 0x120c28, 0x134c14)) // sceVif1PkTerminate
            return;
    L134c14:
        r[5].ud[0] = sx(word(call, r[22].uw[0]));
        r[4] = r[23];
        r[6] = r[21];
        r[7] = r[20];
        r[8] = r[19];
        r[9] = r[18];
        r[10] = r[17];
        r[11] = r[16];
        if (call.callGuest(8, 0x135000, 0x134c3c)) // CVisualVu1::DrawVu1
            return;
    L134c3c:
        r[16] = r[2];
        r[4] = r[22];
        r[5] = r[2];
        if (call.callGuest(8, 0x120f78, 0x134c50)) // sceVif1PkReserve
            return;
    L134c50:
        r[2] = r[16];
        goto out;
    out:
        call.close(0x90, saves);
    }
    DC_RESUMES(0x134bc0, 0x134c14, 0x134c3c, 0x134c50);
    DC_REPLACED(0x134bc0);

    // CVisualVu1::DrawVu1(unsigned int *, float (*)[4], RenderInfo *, VU1_PROGRAM, i *, int): it calls
    // sceVu0CopyVector, MulMatrix, sceVu0ScaleVector, sceVu0CopyMatrix, sceVu0InversMatrix, sceVu0ApplyMatrix,
    // SetShadowData.
    DC_ROUTINE(0x135000, "DrawVu1__10CVisualVu1FPUiPA4_fP10RenderInfo11VU1_PROGRAMP1ii", calls, v0)
    {
        auto &vf = call.ctx->vu0_vf;
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0xa0}, {30, 0x90}, {23, 0x80}, {22, 0x70},
                                                                    {21, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30},
                                                                    {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x135080: goto L135080;
        case 0x135090: goto L135090;
        case 0x1350c4: goto L1350c4;
        case 0x1350e0: goto L1350e0;
        case 0x135444: goto L135444;
        case 0x135458: goto L135458;
        case 0x13546c: goto L13546c;
        case 0x135484: goto L135484;
        case 0x135498: goto L135498;
        case 0x1354ac: goto L1354ac;
        case 0x135608: goto L135608;
        case 0x135618: goto L135618;
        case 0x13562c: goto L13562c;
        case 0x13565c: goto L13565c;
        case 0x135670: goto L135670;
        case 0x135700: goto L135700;
        case 0x135714: goto L135714;
        case 0x135728: goto L135728;
        case 0x135828: goto L135828;
        default: break;
        }
        call.open(0x230, saves);
        word(call, call.sp() + 0x4) = f[21];
        word(call, call.sp()) = f[20];
        r[22] = r[4];
        r[21] = r[5];
        r[20] = r[6];
        r[19] = r[7];
        r[18] = r[8];
        r[17] = r[11];
        r[2].ud[0] = sx(DC_FIELD(CVisualVu1, vuData, call.ram, r[4].uw[0]));
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = sx(DC_FIELD(CVisualVu1, vuDataSize, call.ram, r[22].uw[0]));
            if (r[2].ud[0] != 0)
                goto L135070;
        }
        r[2] = {};
        goto L135928;
    L135070:
        r[4].ud[0] = sx(call.sp() + 0xc0);
        r[5].ud[0] = sx(r[19].uw[0] + 0x2b0);
        if (call.callGuest(8, 0x121830, 0x135080)) // sceVu0CopyVector
            return;
    L135080:
        r[4].ud[0] = sx(call.sp() + 0xd0);
        r[5].ud[0] = sx(r[19].uw[0] + 0x2c0);
        if (call.callGuest(8, 0x121830, 0x135090)) // sceVu0CopyVector
            return;
    L135090:
        r[2].ud[0] = 6;
        if (r[18].ud[0] != r[2].ud[0])
        {
            r[2].ud[0] = 4;
            if (r[18].ud[0] != r[2].ud[0])
            {
                if (r[18].ud[0] != 0)
                    goto L1350cc;
            }
        }
        r[4].ud[0] = sx(call.sp() + 0x120);
        r[5].ud[0] = sx(r[19].uw[0] + 0xd0);
        r[6] = r[20];
        if (call.callGuest(8, 0x1235d0, 0x1350c4)) // MulMatrix
            return;
    L1350c4:
        goto L1350e0;
    L1350cc:
        r[4].ud[0] = sx(call.sp() + 0x120);
        r[5].ud[0] = sx(r[19].uw[0] + 0x10);
        r[6] = r[20];
        if (call.callGuest(8, 0x1235d0, 0x1350e0)) // MulMatrix
            return;
    L1350e0:
        word(call, call.sp() + 0xb8) = r[21].uw[0];
        r[16] = r[21];
        r[3].ud[0] = 0x10000000;
        word(call, r[21].uw[0]) = r[3].uw[0];
        r[21].ud[0] = sx(r[21].uw[0] + 0x4);
        word(call, r[21].uw[0]) = 0;
        r[21].ud[0] = sx(r[21].uw[0] + 0x4);
        word(call, r[21].uw[0]) = 0;
        r[21].ud[0] = sx(r[21].uw[0] + 0x4);
        word(call, r[21].uw[0]) = 0;
        r[21].ud[0] = sx(r[21].uw[0] + 0x4);
        word(call, call.sp() + 0xbc) = r[21].uw[0];
        word(call, r[21].uw[0]) = 0;
        r[21].ud[0] = sx(r[21].uw[0] + 0x4);
        word(call, r[21].uw[0]) = 0;
        r[21].ud[0] = sx(r[21].uw[0] + 0x4);
        word(call, r[21].uw[0]) = 0;
        r[21].ud[0] = sx(r[21].uw[0] + 0x4);
        r[2].ud[0] = 0x50000000;
        r[2].ud[0] = r[2].ud[0] | 0x4;
        word(call, r[21].uw[0]) = r[2].uw[0];
        r[21].ud[0] = sx(r[21].uw[0] + 0x4);
        r[2].ud[0] = 0x8003;
        word(call, r[21].uw[0]) = r[2].uw[0];
        r[21].ud[0] = sx(r[21].uw[0] + 0x4);
        word(call, r[21].uw[0]) = r[3].uw[0];
        r[21].ud[0] = sx(r[21].uw[0] + 0x4);
        r[2].ud[0] = 0xe;
        word(call, r[21].uw[0]) = r[2].uw[0];
        r[21].ud[0] = sx(r[21].uw[0] + 0x4);
        word(call, r[21].uw[0]) = 0;
        r[21].ud[0] = sx(r[21].uw[0] + 0x4);
        word(call, r[21].uw[0]) = 0;
        r[21].ud[0] = sx(r[21].uw[0] + 0x4);
        word(call, r[21].uw[0]) = 0;
        r[21].ud[0] = sx(r[21].uw[0] + 0x4);
        r[2].ud[0] = 0x1a;
        word(call, r[21].uw[0]) = r[2].uw[0];
        r[21].ud[0] = sx(r[21].uw[0] + 0x4);
        word(call, r[21].uw[0]) = 0;
        r[21].ud[0] = sx(r[21].uw[0] + 0x4);
        r[4] = {};
        r[2].ud[0] = sx(word(call, r[19].uw[0] + 0x320));
        r[2].ud[0] = 0 < r[2].ud[0] ? 1 : 0;
        r[2].ud[0] = r[2].ud[0] ^ 0x1;
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = sx(word(call, r[19].uw[0] + 0x340));
            r[2].ud[0] = 0 < r[2].ud[0] ? 1 : 0;
            r[2].ud[0] = r[2].ud[0] ^ 0x1;
            if (r[2].ud[0] != 0)
            {
                r[4].ud[0] = 0 + 0x1;
            }
        }
        r[2].ud[0] = sx(word(call, r[19].uw[0] + 0x324));
        r[2].ud[0] = 0 < r[2].ud[0] ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = sx(word(call, r[19].uw[0] + 0x320));
            r[2].ud[0] = 0 < r[2].ud[0] ? 1 : 0;
            r[2].ud[0] = r[2].ud[0] ^ 0x1;
        }
        r[2].ud[0] = r[2].ud[0] & 0xff;
        r[2].ud[0] = sx(r[2].uw[0] << 5);
        r[3].ud[0] = r[2].ud[0] | 0x40;
        r[2].ud[0] = r[4].ud[0] & 0xff;
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[3].ud[0] = r[3].ud[0] | r[2].ud[0];
        r[2].ud[0] = sx(word(call, r[19].uw[0] + 0x320));
        r[2].ud[0] = 0 < r[2].ud[0] ? 1 : 0;
        r[2].ud[0] = r[2].ud[0] ^ 0x1;
        r[2].ud[0] = r[2].ud[0] & 0xff;
        r[2].ud[0] = sx(r[2].uw[0] << 3);
        r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[2].ud[0] = r[18].ud[0] ^ 0xf;
        r[2].ud[0] = r[2].ud[0] < 0x1 ? 1 : 0;
        r[2].ud[0] = sx(r[2].uw[0] << 8);
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        word(call, r[21].uw[0]) = r[2].uw[0];
        r[21].ud[0] = sx(r[21].uw[0] + 0x4);
        word(call, r[21].uw[0]) = 0;
        r[21].ud[0] = sx(r[21].uw[0] + 0x4);
        r[2].ud[0] = 0x1b;
        word(call, r[21].uw[0]) = r[2].uw[0];
        r[21].ud[0] = sx(r[21].uw[0] + 0x4);
        word(call, r[21].uw[0]) = 0;
        r[21].ud[0] = sx(r[21].uw[0] + 0x4);
        r[3].ud[0] = byte(call, r[19].uw[0] + 0x338);
        r[2].ud[0] = byte(call, r[19].uw[0] + 0x339);
        r[2].ud[0] = sx(r[2].uw[0] << 8);
        r[3].ud[0] = r[3].ud[0] | r[2].ud[0];
        r[2].ud[0] = byte(call, r[19].uw[0] + 0x33a);
        r[2].ud[0] = sx(r[2].uw[0] << 16);
        r[3].ud[0] = r[3].ud[0] | r[2].ud[0];
        word(call, r[21].uw[0]) = r[3].uw[0];
        r[21].ud[0] = sx(r[21].uw[0] + 0x4);
        word(call, r[21].uw[0]) = 0;
        r[21].ud[0] = sx(r[21].uw[0] + 0x4);
        r[2].ud[0] = 0x3d;
        word(call, r[21].uw[0]) = r[2].uw[0];
        r[21].ud[0] = sx(r[21].uw[0] + 0x4);
        word(call, r[21].uw[0]) = 0;
        r[21].ud[0] = sx(r[21].uw[0] + 0x4);
        word(call, r[21].uw[0]) = 0;
        r[21].ud[0] = sx(r[21].uw[0] + 0x4);
        r[2].ud[0] = 0x3000000;
        r[2].ud[0] = r[2].ud[0] | 0x3c;
        word(call, r[21].uw[0]) = r[2].uw[0];
        r[21].ud[0] = sx(r[21].uw[0] + 0x4);
        r[2].ud[0] = 0x2000000;
        r[2].ud[0] = r[2].ud[0] | 0xaa;
        word(call, r[21].uw[0]) = r[2].uw[0];
        r[21].ud[0] = sx(r[21].uw[0] + 0x4);
        r[30] = r[21];
        r[21].ud[0] = sx(r[21].uw[0] + 0x4);
        r[23] = r[21];
        r[2].ud[0] = sx(r[18].uw[0] << 1);
        word(call, r[21].uw[0]) = r[2].uw[0];
        r[21].ud[0] = sx(r[21].uw[0] + 0x4);
        r[2].ud[0] = sx(word(call, r[19].uw[0] + 0x33c));
        word(call, r[21].uw[0]) = r[2].uw[0];
        r[21].ud[0] = sx(r[21].uw[0] + 0x4);
        r[2].ud[0] = sx(word(call, r[19].uw[0] + 0x310));
        word(call, r[21].uw[0]) = r[2].uw[0];
        r[21].ud[0] = sx(r[21].uw[0] + 0x4);
        word(call, r[21].uw[0]) = 0;
        r[21].ud[0] = sx(r[21].uw[0] + 0x4);
        r[2].ud[0] = sx(call.sp() + 0x120);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[21].uw[0], &r[2]);
        r[21].ud[0] = sx(r[21].uw[0] + 0x10);
        r[2].ud[0] = sx(call.sp() + 0x130);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[21].uw[0], &r[2]);
        r[21].ud[0] = sx(r[21].uw[0] + 0x10);
        r[2].ud[0] = sx(call.sp() + 0x140);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[21].uw[0], &r[2]);
        r[21].ud[0] = sx(r[21].uw[0] + 0x10);
        r[2].ud[0] = sx(call.sp() + 0x150);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[21].uw[0], &r[2]);
        r[21].ud[0] = sx(r[21].uw[0] + 0x10);
        lq(call.ram, r[20].uw[0], &vf[4]);
        bozo::vu0::mul(call.ctx, vf[4], vf[4], vf[4], 14);
        /* vnop */
        /* vnop */
        /* vnop */
        bozo::vu0::mr32(vf[5], vf[4], 12);
        /* vnop */
        /* vnop */
        /* vnop */
        bozo::vu0::mr32(vf[6], vf[5], 8);
        /* vnop */
        /* vnop */
        /* vnop */
        bozo::vu0::add(call.ctx, vf[7], vf[4], vf[5], 8);
        /* vnop */
        /* vnop */
        /* vnop */
        bozo::vu0::add(call.ctx, vf[5], vf[6], vf[7], 8);
        call.ctx->vu0_q_bits = bozo::vu0::rsqrt(call.ctx, vf[0].u[3], vf[5].u[0]);
        /* vwaitq: Q is ready at once */
        r[2].ud[0] = sx(bozo::vu0::readControl(call.ctx, call.rt, 22));
        f[12] = r[2].uw[0];
        r[2].ud[0] = sx(r[20].uw[0] + 0x10);
        lq(call.ram, r[2].uw[0], &vf[4]);
        bozo::vu0::mul(call.ctx, vf[4], vf[4], vf[4], 14);
        /* vnop */
        /* vnop */
        /* vnop */
        bozo::vu0::mr32(vf[5], vf[4], 12);
        /* vnop */
        /* vnop */
        /* vnop */
        bozo::vu0::mr32(vf[6], vf[5], 8);
        /* vnop */
        /* vnop */
        /* vnop */
        bozo::vu0::add(call.ctx, vf[7], vf[4], vf[5], 8);
        /* vnop */
        /* vnop */
        /* vnop */
        bozo::vu0::add(call.ctx, vf[5], vf[6], vf[7], 8);
        call.ctx->vu0_q_bits = bozo::vu0::rsqrt(call.ctx, vf[0].u[3], vf[5].u[0]);
        /* vwaitq: Q is ready at once */
        r[2].ud[0] = sx(bozo::vu0::readControl(call.ctx, call.rt, 22));
        f[20] = r[2].uw[0];
        r[2].ud[0] = sx(r[20].uw[0] + 0x20);
        lq(call.ram, r[2].uw[0], &vf[4]);
        bozo::vu0::mul(call.ctx, vf[4], vf[4], vf[4], 14);
        /* vnop */
        /* vnop */
        /* vnop */
        bozo::vu0::mr32(vf[5], vf[4], 12);
        /* vnop */
        /* vnop */
        /* vnop */
        bozo::vu0::mr32(vf[6], vf[5], 8);
        /* vnop */
        /* vnop */
        /* vnop */
        bozo::vu0::add(call.ctx, vf[7], vf[4], vf[5], 8);
        /* vnop */
        /* vnop */
        /* vnop */
        bozo::vu0::add(call.ctx, vf[5], vf[6], vf[7], 8);
        call.ctx->vu0_q_bits = bozo::vu0::rsqrt(call.ctx, vf[0].u[3], vf[5].u[0]);
        /* vwaitq: Q is ready at once */
        r[2].ud[0] = sx(bozo::vu0::readControl(call.ctx, call.rt, 22));
        f[21] = r[2].uw[0];
        r[2].ud[0] = sx(word(call, r[19].uw[0] + 0x320));
        if (r[2].ud[0] != 0)
        {
            f[12] = bozo::fmul(call.ctx, f[12], f[12]);
            r[4].ud[0] = sx(call.sp() + 0x160);
            r[5] = r[20];
            if (call.callGuest(8, 0x1217e8, 0x135444)) // sceVu0ScaleVector
                return;
        L135444:
            f[12] = bozo::fmul(call.ctx, f[20], f[20]);
            r[4].ud[0] = sx(call.sp() + 0x170);
            r[5].ud[0] = sx(r[20].uw[0] + 0x10);
            if (call.callGuest(8, 0x1217e8, 0x135458)) // sceVu0ScaleVector
                return;
        L135458:
            f[12] = bozo::fmul(call.ctx, f[21], f[21]);
            r[4].ud[0] = sx(call.sp() + 0x180);
            r[5].ud[0] = sx(r[20].uw[0] + 0x20);
            if (call.callGuest(8, 0x1217e8, 0x13546c)) // sceVu0ScaleVector
                return;
        L13546c:
        }
        else
        {
            r[4].ud[0] = sx(call.sp() + 0x160);
            r[5] = r[20];
            if (call.callGuest(8, 0x1217e8, 0x135484)) // sceVu0ScaleVector
                return;
        L135484:
            r[4].ud[0] = sx(call.sp() + 0x170);
            r[5].ud[0] = sx(r[20].uw[0] + 0x10);
            f[12] = f[20];
            if (call.callGuest(8, 0x1217e8, 0x135498)) // sceVu0ScaleVector
                return;
        L135498:
            r[4].ud[0] = sx(call.sp() + 0x180);
            r[5].ud[0] = sx(r[20].uw[0] + 0x20);
            f[12] = f[21];
            if (call.callGuest(8, 0x1217e8, 0x1354ac)) // sceVu0ScaleVector
                return;
        }
    L1354ac:
        word(call, call.sp() + 0x16c) = 0;
        word(call, call.sp() + 0x17c) = 0;
        word(call, call.sp() + 0x18c) = 0;
        r[2].ud[0] = sx(call.sp() + 0x160);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[21].uw[0], &r[2]);
        r[21].ud[0] = sx(r[21].uw[0] + 0x10);
        r[2].ud[0] = sx(call.sp() + 0x170);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[21].uw[0], &r[2]);
        r[21].ud[0] = sx(r[21].uw[0] + 0x10);
        r[2].ud[0] = sx(call.sp() + 0x180);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[21].uw[0], &r[2]);
        r[21].ud[0] = sx(r[21].uw[0] + 0x10);
        r[2].ud[0] = sx(call.sp() + 0x190);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[21].uw[0], &r[2]);
        r[21].ud[0] = sx(r[21].uw[0] + 0x10);
        if (r[17].ud[0] == 0)
        {
            lq(call.ram, (r[19].uw[0] + 0x110), &r[2]);
            sq(call.ram, r[21].uw[0], &r[2]);
            r[21].ud[0] = sx(r[21].uw[0] + 0x10);
            lq(call.ram, (r[19].uw[0] + 0x120), &r[2]);
            sq(call.ram, r[21].uw[0], &r[2]);
            r[21].ud[0] = sx(r[21].uw[0] + 0x10);
            lq(call.ram, (r[19].uw[0] + 0x130), &r[2]);
            sq(call.ram, r[21].uw[0], &r[2]);
            r[21].ud[0] = sx(r[21].uw[0] + 0x10);
            lq(call.ram, (r[19].uw[0] + 0x140), &r[2]);
            sq(call.ram, r[21].uw[0], &r[2]);
            r[21].ud[0] = sx(r[21].uw[0] + 0x10);
            lq(call.ram, (r[19].uw[0] + 0x150), &r[2]);
            sq(call.ram, r[21].uw[0], &r[2]);
            r[21].ud[0] = sx(r[21].uw[0] + 0x10);
            lq(call.ram, (r[19].uw[0] + 0x160), &r[2]);
            sq(call.ram, r[21].uw[0], &r[2]);
            r[21].ud[0] = sx(r[21].uw[0] + 0x10);
            lq(call.ram, (r[19].uw[0] + 0x170), &r[2]);
            sq(call.ram, r[21].uw[0], &r[2]);
            r[21].ud[0] = sx(r[21].uw[0] + 0x10);
            lq(call.ram, (r[19].uw[0] + 0x180), &r[2]);
            sq(call.ram, r[21].uw[0], &r[2]);
            r[21].ud[0] = sx(r[21].uw[0] + 0x10);
            lq(call.ram, (r[19].uw[0] + 0x190), &r[2]);
            sq(call.ram, r[21].uw[0], &r[2]);
            r[21].ud[0] = sx(r[21].uw[0] + 0x10);
            lq(call.ram, (r[19].uw[0] + 0x1a0), &r[2]);
            sq(call.ram, r[21].uw[0], &r[2]);
            r[21].ud[0] = sx(r[21].uw[0] + 0x10);
            lq(call.ram, (r[19].uw[0] + 0x1b0), &r[2]);
            sq(call.ram, r[21].uw[0], &r[2]);
            r[21].ud[0] = sx(r[21].uw[0] + 0x10);
            lq(call.ram, (r[19].uw[0] + 0x210), &r[2]);
            sq(call.ram, r[21].uw[0], &r[2]);
            r[21].ud[0] = sx(r[21].uw[0] + 0x10);
            lq(call.ram, (r[19].uw[0] + 0x220), &r[2]);
            sq(call.ram, r[21].uw[0], &r[2]);
            r[21].ud[0] = sx(r[21].uw[0] + 0x10);
            r[2].ud[0] = sx(word(call, r[19].uw[0] + 0x328));
            word(call, r[21].uw[0]) = r[2].uw[0];
            r[21].ud[0] = sx(r[21].uw[0] + 0x4);
            r[2].ud[0] = sx(word(call, r[19].uw[0] + 0x334));
            word(call, r[21].uw[0]) = r[2].uw[0];
            r[21].ud[0] = sx(r[21].uw[0] + 0x4);
            r[2].ud[0] = sx(word(call, r[19].uw[0] + 0x330));
            word(call, r[21].uw[0]) = r[2].uw[0];
            r[21].ud[0] = sx(r[21].uw[0] + 0x4);
            r[2].ud[0] = sx(word(call, r[19].uw[0] + 0x32c));
            word(call, r[21].uw[0]) = r[2].uw[0];
            r[21].ud[0] = sx(r[21].uw[0] + 0x4);
            r[2].ud[0] = sx(word(call, r[19].uw[0] + 0x33c));
            if (r[2].ud[0] != 0)
            {
                f[0] = word(call, r[19].uw[0] + 0x1e0);
                word(call, call.sp() + 0x1a0) = f[0];
                f[0] = word(call, r[19].uw[0] + 0x1e4);
                word(call, call.sp() + 0x1a4) = f[0];
                f[0] = word(call, r[19].uw[0] + 0x1e8);
                word(call, call.sp() + 0x1a8) = f[0];
                r[2].ud[0] = 0x3f800000;
                word(call, call.sp() + 0x1ac) = r[2].uw[0];
                r[4].ud[0] = sx(call.sp() + 0x1b0);
                r[5] = r[20];
                if (call.callGuest(8, 0x121840, 0x135608)) // sceVu0CopyMatrix
                    return;
            L135608:
                r[4].ud[0] = sx(call.sp() + 0x1b0);
                r[5] = r[4];
                if (call.callGuest(8, 0x1216c8, 0x135618)) // sceVu0InversMatrix
                    return;
            L135618:
                r[4].ud[0] = sx(call.sp() + 0x1a0);
                r[5].ud[0] = sx(call.sp() + 0x1b0);
                r[6] = r[4];
                if (call.callGuest(8, 0x121588, 0x13562c)) // sceVu0ApplyMatrix
                    return;
            L13562c:
                r[2].ud[0] = sx(call.sp() + 0x1a0);
                lq(call.ram, r[2].uw[0], &r[2]);
                sq(call.ram, r[21].uw[0], &r[2]);
                r[21].ud[0] = sx(r[21].uw[0] + 0x10);
            }
            else
            {
                r[21].ud[0] = sx(r[21].uw[0] + 0x10);
            }
            r[4].ud[0] = sx(call.sp() + 0x1f0);
            r[5].ud[0] = sx(r[19].uw[0] + 0x230);
            r[6].ud[0] = sx(r[19].uw[0] + 0x10);
            if (call.callGuest(8, 0x1235d0, 0x13565c)) // MulMatrix
                return;
        L13565c:
            r[4].ud[0] = sx(call.sp() + 0x1f0);
            r[5] = r[4];
            r[6] = r[20];
            if (call.callGuest(8, 0x1235d0, 0x135670)) // MulMatrix
                return;
        L135670:
            r[2].ud[0] = sx(call.sp() + 0x1f0);
            lq(call.ram, r[2].uw[0], &r[2]);
            sq(call.ram, r[21].uw[0], &r[2]);
            r[21].ud[0] = sx(r[21].uw[0] + 0x10);
            r[2].ud[0] = sx(call.sp() + 0x200);
            lq(call.ram, r[2].uw[0], &r[2]);
            sq(call.ram, r[21].uw[0], &r[2]);
            r[21].ud[0] = sx(r[21].uw[0] + 0x10);
            r[2].ud[0] = sx(call.sp() + 0x210);
            lq(call.ram, r[2].uw[0], &r[2]);
            sq(call.ram, r[21].uw[0], &r[2]);
            r[21].ud[0] = sx(r[21].uw[0] + 0x10);
            r[2].ud[0] = sx(call.sp() + 0x220);
            lq(call.ram, r[2].uw[0], &r[2]);
            sq(call.ram, r[21].uw[0], &r[2]);
            r[21].ud[0] = sx(r[21].uw[0] + 0x10);
            lq(call.ram, (r[19].uw[0] + 0x270), &r[2]);
            sq(call.ram, r[21].uw[0], &r[2]);
            r[21].ud[0] = sx(r[21].uw[0] + 0x10);
            lq(call.ram, (r[19].uw[0] + 0x280), &r[2]);
            sq(call.ram, r[21].uw[0], &r[2]);
            r[21].ud[0] = sx(r[21].uw[0] + 0x10);
            lq(call.ram, (r[19].uw[0] + 0x290), &r[2]);
            sq(call.ram, r[21].uw[0], &r[2]);
            r[21].ud[0] = sx(r[21].uw[0] + 0x10);
            lq(call.ram, (r[19].uw[0] + 0x2a0), &r[2]);
            sq(call.ram, r[21].uw[0], &r[2]);
            r[21].ud[0] = sx(r[21].uw[0] + 0x10);
            r[2].ud[0] = sx(word(call, r[19].uw[0] + 0x320));
            if (r[2].ud[0] != 0)
            {
                r[4].ud[0] = sx(call.sp() + 0xe0);
                r[5].ud[0] = sx(r[19].uw[0] + 0x2d0);
                r[6] = r[20];
                if (call.callGuest(8, 0x1235d0, 0x135700)) // MulMatrix
                    return;
            L135700:
                r[4].ud[0] = sx(call.sp() + 0xe0);
                r[5].ud[0] = sx(r[19].uw[0] + 0x10);
                r[6] = r[4];
                if (call.callGuest(8, 0x1235d0, 0x135714)) // MulMatrix
                    return;
            L135714:
                r[4].ud[0] = sx(call.sp() + 0xe0);
                r[5].ud[0] = sx(r[19].uw[0] + 0x230);
                r[6] = r[4];
                if (call.callGuest(8, 0x1235d0, 0x135728)) // MulMatrix
                    return;
            }
        L135728:
            r[2].ud[0] = sx(word(call, r[19].uw[0] + 0x320));
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = 0x8000;
                word(call, r[21].uw[0]) = r[2].uw[0];
                r[21].ud[0] = sx(r[21].uw[0] + 0x4);
                r[2].ud[0] = 0x302e0000;
                r[2].ud[0] = r[2].ud[0] | 0xc000;
                word(call, r[21].uw[0]) = r[2].uw[0];
                r[21].ud[0] = sx(r[21].uw[0] + 0x4);
                r[2].ud[0] = 0x412;
                word(call, r[21].uw[0]) = r[2].uw[0];
                r[21].ud[0] = sx(r[21].uw[0] + 0x4);
                word(call, r[21].uw[0]) = 0;
                r[21].ud[0] = sx(r[21].uw[0] + 0x4);
            }
            else
            {
                r[2].ud[0] = 0x8000;
                word(call, r[21].uw[0]) = r[2].uw[0];
                r[21].ud[0] = sx(r[21].uw[0] + 0x4);
                r[2].ud[0] = 0x30220000;
                r[2].ud[0] = r[2].ud[0] | 0xc000;
                word(call, r[21].uw[0]) = r[2].uw[0];
                r[21].ud[0] = sx(r[21].uw[0] + 0x4);
                r[2].ud[0] = 0x412;
                word(call, r[21].uw[0]) = r[2].uw[0];
                r[21].ud[0] = sx(r[21].uw[0] + 0x4);
                word(call, r[21].uw[0]) = 0;
                r[21].ud[0] = sx(r[21].uw[0] + 0x4);
            }
            r[2].ud[0] = 0x8001;
            word(call, r[21].uw[0]) = r[2].uw[0];
            r[21].ud[0] = sx(r[21].uw[0] + 0x4);
            r[2].ud[0] = 0x102e0000;
            r[2].ud[0] = r[2].ud[0] | 0x8000;
            word(call, r[21].uw[0]) = r[2].uw[0];
            r[21].ud[0] = sx(r[21].uw[0] + 0x4);
            r[2].ud[0] = 0xe;
            word(call, r[21].uw[0]) = r[2].uw[0];
            r[21].ud[0] = sx(r[21].uw[0] + 0x4);
            word(call, r[21].uw[0]) = 0;
            r[21].ud[0] = sx(r[21].uw[0] + 0x4);
            word(call, r[21].uw[0]) = 0;
            r[21].ud[0] = sx(r[21].uw[0] + 0x4);
            word(call, r[21].uw[0]) = 0;
            r[21].ud[0] = sx(r[21].uw[0] + 0x4);
            r[2].ud[0] = 0x3f;
            word(call, r[21].uw[0]) = r[2].uw[0];
            r[21].ud[0] = sx(r[21].uw[0] + 0x4);
            word(call, r[21].uw[0]) = 0;
            r[21].ud[0] = sx(r[21].uw[0] + 0x4);
        }
        r[2].ud[0] = sx(r[21].uw[0] - r[23].uw[0]);
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 2));
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 2));
        r[3].ud[0] = sx(r[2].uw[0] << 16);
        r[2].ud[0] = 0x6c000000;
        r[2].ud[0] = r[3].ud[0] | r[2].ud[0];
        word(call, r[30].uw[0]) = r[2].uw[0];
        r[2].ud[0] = sx(word(call, r[19].uw[0] + 0x320));
        if (r[2].ud[0] != 0)
        {
            r[4] = r[21];
            r[5].ud[0] = sx(call.sp() + 0xe0);
            if (call.callGuest(8, 0x134c90, 0x135828)) // SetShadowData
                return;
        L135828:
            r[2].ud[0] = sx(r[2].uw[0] << 2);
            r[21].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
        }
        r[2].ud[0] = sx(word(call, call.sp() + 0xbc));
        r[2].ud[0] = sx(r[21].uw[0] - r[2].uw[0]);
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 2));
        r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 2));
        r[2].ud[0] = sx(word(call, r[16].uw[0]));
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        word(call, r[16].uw[0]) = r[2].uw[0];
        r[3].ud[0] = sx(DC_FIELD(CVisualVu1, vuDataSize, call.ram, r[22].uw[0]));
        r[2].ud[0] = 0x30000000;
        r[2].ud[0] = r[3].ud[0] | r[2].ud[0];
        word(call, r[21].uw[0]) = r[2].uw[0];
        r[21].ud[0] = sx(r[21].uw[0] + 0x4);
        r[2].ud[0] = sx(DC_FIELD(CVisualVu1, vuData, call.ram, r[22].uw[0]));
        word(call, r[21].uw[0]) = r[2].uw[0];
        r[21].ud[0] = sx(r[21].uw[0] + 0x4);
        word(call, r[21].uw[0]) = 0;
        r[21].ud[0] = sx(r[21].uw[0] + 0x4);
        word(call, r[21].uw[0]) = 0;
        r[21].ud[0] = sx(r[21].uw[0] + 0x4);
        r[3].ud[0] = 0x10000000;
        r[2].ud[0] = r[3].ud[0] | 0x3;
        word(call, r[21].uw[0]) = r[2].uw[0];
        r[21].ud[0] = sx(r[21].uw[0] + 0x4);
        word(call, r[21].uw[0]) = 0;
        r[21].ud[0] = sx(r[21].uw[0] + 0x4);
        word(call, r[21].uw[0]) = 0;
        r[21].ud[0] = sx(r[21].uw[0] + 0x4);
        word(call, r[21].uw[0]) = 0;
        r[21].ud[0] = sx(r[21].uw[0] + 0x4);
        word(call, r[21].uw[0]) = 0;
        r[21].ud[0] = sx(r[21].uw[0] + 0x4);
        word(call, r[21].uw[0]) = 0;
        r[21].ud[0] = sx(r[21].uw[0] + 0x4);
        word(call, r[21].uw[0]) = 0;
        r[21].ud[0] = sx(r[21].uw[0] + 0x4);
        r[2].ud[0] = 0x50000000;
        r[2].ud[0] = r[2].ud[0] | 0x2;
        word(call, r[21].uw[0]) = r[2].uw[0];
        r[21].ud[0] = sx(r[21].uw[0] + 0x4);
        r[2].ud[0] = 0x8001;
        word(call, r[21].uw[0]) = r[2].uw[0];
        r[21].ud[0] = sx(r[21].uw[0] + 0x4);
        word(call, r[21].uw[0]) = r[3].uw[0];
        r[21].ud[0] = sx(r[21].uw[0] + 0x4);
        r[2].ud[0] = 0xe;
        word(call, r[21].uw[0]) = r[2].uw[0];
        r[21].ud[0] = sx(r[21].uw[0] + 0x4);
        word(call, r[21].uw[0]) = 0;
        r[21].ud[0] = sx(r[21].uw[0] + 0x4);
        r[2].ud[0] = 1;
        word(call, r[21].uw[0]) = r[2].uw[0];
        r[21].ud[0] = sx(r[21].uw[0] + 0x4);
        word(call, r[21].uw[0]) = 0;
        r[21].ud[0] = sx(r[21].uw[0] + 0x4);
        r[2].ud[0] = 0x1a;
        word(call, r[21].uw[0]) = r[2].uw[0];
        r[21].ud[0] = sx(r[21].uw[0] + 0x4);
        word(call, r[21].uw[0]) = 0;
        r[21].ud[0] = sx(r[21].uw[0] + 0x4);
        r[2].ud[0] = sx(word(call, call.sp() + 0xb8));
        r[2].ud[0] = sx(r[21].uw[0] - r[2].uw[0]);
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 2));
    L135928:
        f[21] = word(call, call.sp() + 0x4);
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0x230, saves);
    }
    DC_RESUMES(0x135000, 0x135080, 0x135090, 0x1350c4, 0x1350e0, 0x135444, 0x135458, 0x13546c, 0x135484, 0x135498,
               0x1354ac, 0x135608, 0x135618, 0x13562c, 0x13565c, 0x135670, 0x135700, 0x135714, 0x135728, 0x135828);
    DC_REPLACED(0x135000);
}
