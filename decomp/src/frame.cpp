// CFrame: a node of a model's hierarchy (its local transform, its world matrix; methods at 0x127bf0.. in
// SCUS_971.11), and the quaternion to matrix conversion it uses.
#include "strings.h"
#include "vector.h"

#include "dc/decomp/ps2float.h"
#include "dc/decomp/functions.h"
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
    DC_FUNCTION(0x128d60, "GetWorldPosition__6CFrameFPfPf", void, CFrame_GetWorldPosition, (int self, int out, int local))
    {
        Frame<0x70> frame;
        *Pointer<uint32_t>(local + 12) = 0x3f800000;
        CFrame_GetLWMatrix(self, frame + 0x30);
        sceVu0ApplyMatrix(out, frame + 0x30, local);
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
            r[16].ud[0] = sx(DC_FIELD(CFrame, child, call.ram, r[10].uw[0]));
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
                r[16].ud[0] = sx(DC_FIELD(CFrame, brother, call.ram, r[16].uw[0]));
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
    DC_FUNCTION(0x127cc0, "Initialize__10CFrameAttrFv", void, CFrameAttr_Initialize, (int self))
    {
        uint32_t n = self;
        *Pointer<uint32_t>(n + 4) = 0;
        *Pointer<uint8_t>(n + 12) = 0;
        *Pointer<uint8_t>(n + 9) = 0;
        *Pointer<uint8_t>(n + 10) = 0;
        *Pointer<uint8_t>(n + 8) = 0;
        *Pointer<uint8_t>(n + 11) = 0;
        *Pointer<uint8_t>(n + 13) = 0;
        *Pointer<uint32_t>(n + 16) = 0;
        *Pointer<uint8_t>(n + 20) = 0;
        *Pointer<uint32_t>(n + 44) = 0x43000000;
        *Pointer<uint32_t>(n + 40) = 0x43000000;
        *Pointer<uint32_t>(n + 36) = 0x43000000;
        *Pointer<uint32_t>(n + 32) = 0x43000000;
        *Pointer<uint16_t>(n + 80) = 65535;
        *Pointer<uint16_t>(n) = 1;
        *Pointer<uint8_t>(n + 84) = 1;
        *Pointer<uint8_t>(n + 85) = 0;
        *Pointer<uint16_t>(n + 86) = 0;
        *Pointer<uint16_t>(n + 88) = 0;
        *Pointer<uint16_t>(n + 82) = 0;
        *Pointer<uint8_t>(n + 48) = 1;
        *Pointer<uint8_t>(n + 49) = 0;
        *Pointer<uint32_t>(n + 76) = 0;
        *Pointer<uint32_t>(n + 72) = 0;
        *Pointer<uint32_t>(n + 64) = 0;
        *Pointer<uint32_t>(n + 68) = 0x3f800000;
    }

    // CFrameVu1's visual (+ 0x260) and CVisualMDTVu1's model data (+ 0x20).
    DC_FUNCTION(0x12a220, "GetVisual__9CFrameVu1Fv", int, CFrameVu1_GetVisual, (Pointer<CFrameVu1> self))
    {
        return self->visual;
    }
    DC_FUNCTION(0x12a210, "SetVisual__9CFrameVu1FP10CVisualVu1", void, CFrameVu1_SetVisual, (Pointer<CFrameVu1> self, int a1))
    {
        self->visual = a1;
    }
    DC_FUNCTION(0x134f60, "GetMDTDataAddress__13CVisualMDTVu1Fv", int, CVisualMDTVu1_GetMDTDataAddress, (Pointer<CVisualMDTVu1> self))
    {
        return self->mdtData;
    }

    // void CFrameVu1::Initialize(): CFrame's (guest code), then no visual. s0 this.
    DC_FUNCTION(0x12a230, "Initialize__9CFrameVu1Fv", void, CFrameVu1_Initialize, (Pointer<CFrameVu1> self))
    {
        CFrame_Initialize(self);
        self->visual = 0;
    }

    // DevInit(): it calls sceDmaReset, sceDmaGetEnv, sceDmaPutEnv, sceGsResetPath.
    DC_FUNCTION(0x127ba0, "DevInit__Fv", int, DevInit, ())
    {
        Frame<0x30> frame;
        at_10c3d0(1);
        at_10c698(frame + 0x10);
        *Pointer<uint16_t>(frame + 0x16) = 256;
        at_10c4c0(frame + 0x10);
        return at_1123d0();
    }

    // CFrame::SetParent(CFrame *): it calls CFrame::SetChild.
    DC_FUNCTION(0x128080, "SetParent__6CFrameFP6CFrame", void, CFrame_SetParent, (Pointer<decomp::CFrame> self, int a1))
    {
        if (self->parent)
            return;
        self->parent = a1;
        if (!a1)
            return;
        CFrame_SetChild(a1, self);
    }

    // CFrame::SetChild(CFrame *): it calls CFrame::SetBrother.
    DC_FUNCTION(0x128120, "SetChild__6CFrameFP6CFrame", void, CFrame_SetChild, (Pointer<decomp::CFrame> self, int a1))
    {
        if (!a1)
        {
            self->child = 0;
            return;
        }
        int child = self->child;
        if (child)
        {
            CFrame_SetBrother(child, a1);
            return;
        }
        self->child = a1;
        Pointer<decomp::CFrame>(self->child)->parent = self.address;
    }

    // CFrame::SetReference(CFrame *): a leaf (no calls).
    DC_FUNCTION(0x128180, "SetReference__6CFrameFP6CFrame", void, CFrame_SetReference, (Pointer<decomp::CFrame> self, int a1))
    {
        if (!a1)
            return;
        self->parent = a1;
        self->isReference = 1;
    }

    // CFrame::DeleteReference(): a leaf (no calls).
    DC_FUNCTION(0x1281a0, "DeleteReference__6CFrameFv", void, CFrame_DeleteReference, (Pointer<decomp::CFrame> self))
    {
        self->parent = 0;
        self->isReference = 0;
    }

    // CFrame::SetTransMatrix(float (*)[4]): it calls sceVu0CopyMatrix.
    DC_FUNCTION(0x128560, "SetTransMatrix__6CFrameFPA4_f", void, CFrame_SetTransMatrix, (Pointer<decomp::CFrame> self, int a1))
    {
        sceVu0CopyMatrix(self.address + 464, a1);
        self->matrixValid = 0;
    }

    // FrameNameComp(char *, char *): it calls StrCmp.
    DC_FUNCTION(0x1286e0, "FrameNameComp__FPcPc", int, FrameNameComp, (int a0, int a1))
    {
        return StrCmp(a0, a1);
    }

    // CFrame::ScaleBoundBox(float *): it calls sceVu0AddVector, sceVu0ScaleVector, sceVu0SubVector.
    DC_FUNCTION(0x128920, "ScaleBoundBox__6CFrameFPf", int, CFrame_ScaleBoundBox, (Pointer<decomp::CFrame> self, Pointer<FVector> a1))
    {
        Frame<0xd0> frame;
        Pointer<FVector>(frame + 0xa0)->x = self->boxAX;
        int n = frame + 0xa4;
        Member(FVector, y, uint32_t(n)) = self->boxAY;
        int n2 = frame + 0xa8;
        Member(FVector, z, uint32_t(n2)) = self->boxAZ;
        Pointer<FVector>(frame + 0xb0)->x = self->boxBX;
        int n3 = frame + 0xb4;
        Member(FVector, y, uint32_t(n3)) = self->boxBY;
        int n4 = frame + 0xb8;
        Member(FVector, z, uint32_t(n4)) = self->boxBZ;
        sceVu0AddVector(frame + 0x70, frame + 0xa0, frame + 0xb0);
        int n5 = frame + 0x70;
        sceVu0ScaleVector(n5, n5, 0.5f);
        sceVu0SubVector(frame + 0x80, frame + 0xa0, frame + 0x70);
        sceVu0SubVector(frame + 0x90, frame + 0xb0, frame + 0x70);
        Pointer<FVector>(frame + 0x80)->x = (asFloat(Pointer<FVector>(frame + 0x80)->x) * asFloat(a1->x)).bits;
        Member(FVector, y, frame + 0x84) = (asFloat(Member(FVector, y, frame + 0x84)) * asFloat(a1->y)).bits;
        Member(FVector, z, frame + 0x88) = (asFloat(Member(FVector, z, frame + 0x88)) * asFloat(a1->z)).bits;
        Pointer<FVector>(frame + 0x90)->x = (asFloat(Pointer<FVector>(frame + 0x90)->x) * asFloat(a1->x)).bits;
        Member(FVector, y, frame + 0x94) = (asFloat(Member(FVector, y, frame + 0x94)) * asFloat(a1->y)).bits;
        Member(FVector, z, frame + 0x98) = (asFloat(Member(FVector, z, frame + 0x98)) * asFloat(a1->z)).bits;
        sceVu0AddVector(frame + 0xa0, frame + 0x80, frame + 0x70);
        sceVu0AddVector(frame + 0xb0, frame + 0x90, frame + 0x70);
        self->boxAX = Pointer<FVector>(frame + 0xa0)->x;
        self->boxAY = Member(FVector, y, uint32_t(n));
        self->boxAZ = Member(FVector, z, uint32_t(n2));
        self->boxBX = Pointer<FVector>(frame + 0xb0)->x;
        self->boxBY = Member(FVector, y, uint32_t(n3));
        self->boxBZ = Member(FVector, z, uint32_t(n4));
        Member(ScaleBoundBoxFrame, corners[0], frame + 0xc8) = self.address + 32;
        Member(ScaleBoundBoxFrame, corners[1], frame + 0xcc) = self.address + 16;
        int i = 0;
        for (;;)
        {
            if (i >= 8)
                return 0x3f000000;
            loopTurned();
            int n6 = (i << 4) + self.address;
            Member(FVector, w, uint32_t(n6 + 60)) = Float(1.0f).bits;
            Pointer<FVector>(n6 + 48)->x = Pointer<FVector>(Pointer<ScaleBoundBoxFrame>(frame + 0)->corners[i & 1])->x;
            Member(FVector, y, uint32_t(n6 + 52)) = Pointer<FVector>(Pointer<ScaleBoundBoxFrame>(frame + 0)->corners[i & 2])->y;
            Member(FVector, z, uint32_t(n6 + 56)) = Pointer<FVector>(Pointer<ScaleBoundBoxFrame>(frame + 0)->corners[i & 4])->z;
            i++;
        }
    }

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
        for (;;)
        {
        L1292c0:
            r[4].ud[0] = 0x3f800000;
            r[3].ud[0] = sx((r[5].uw[0] << 4) + call.sp());
            word(call, r[3].uw[0] + 0x11c) = r[4].uw[0];
            r[2].ud[0] = 0 < (r[5].ud[0] & 0x1) ? 1 : 0;
            word(call, r[3].uw[0] + 0x110) = word(call, ((r[2].uw[0] << 4) + call.sp()) + 0x190);
            r[2].ud[0] = 0 < (r[5].ud[0] & 0x2) ? 1 : 0;
            word(call, r[3].uw[0] + 0x114) = word(call, ((r[2].uw[0] << 4) + call.sp()) + 0x194);
            r[2].ud[0] = 0 < (r[5].ud[0] & 0x4) ? 1 : 0;
            r[2].ud[0] = sx((r[2].uw[0] << 4) + call.sp());
            f[0] = word(call, r[2].uw[0] + 0x198);
            word(call, r[3].uw[0] + 0x118) = f[0];
            r[5].ud[0] = sx(r[5].uw[0] + 0x1);
        L12931c:
            r[2].ud[0] = sd(r[5].ud[0]) < 8 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1292c0))
                return;
        }
        r[4] = r[17];
        r[5].ud[0] = sx(r[16].uw[0] + 0x10);
        r[6].ud[0] = sx(call.sp() + 0x110);
        r[7].ud[0] = 8;
        if (call.callGuest(8, 0x1237e0, 0x129340)) // ApplyMatrixN
            return;
    L129340:
        call.close(0x250, saves);
    }
    DC_RESUMES(0x129130, 0x129170, 0x1291fc, 0x12921c, 0x12923c, 0x12925c, 0x12927c, 0x129298, 0x1292b4, 0x1292c0,
               0x129340);

    // CFrame::SetCollision(CCollision *): a leaf (no calls).
    DC_FUNCTION(0x12a190, "SetCollision__6CFrameFP10CCollision", void, CFrame_SetCollision, (Pointer<decomp::CFrame> self, int a1))
    {
        self->collision = a1;
    }

    // CFrame::DrawVu1(sceVif1Packet *, RenderInfo *): a leaf (no calls).
    DC_FUNCTION(0x12a1b0, "DrawVu1__6CFrameFP13sceVif1PacketP10RenderInfo", int, CFrame_DrawVu12, (int self, int a1, int a2))
    {
        return 0;
    }

    // CVisual::Initialize(): a leaf (no calls).
    DC_FUNCTION(0x134b50, "Initialize__7CVisualFv", void, CVisual_Initialize, (Pointer<CVisual> self))
    {
        self->word00 = 0;
        self->word04 = 0;
    }

    // CVisualVu1::RemakeData(unsigned int *): a leaf (no calls).
    DC_FUNCTION(0x134bb0, "RemakeData__10CVisualVu1FPUi", int, CVisualVu1_RemakeData, (int self, int a1))
    {
        return 0;
    }

    // SetMaterial(unsigned int *, MDT_MATERIAL *): a leaf (no calls).
    DC_FUNCTION(0x134d40, "SetMaterial__FPUiP12MDT_MATERIAL", int, SetMaterial, (int a0, int a1))
    {
        Frame<0x10> frame;
        if (!a1)
            return 20;
        *Pointer<uint32_t>(a0) = 0;
        *Pointer<uint32_t>(a0 + 4) = 0;
        *Pointer<uint32_t>(a0 + 8) = 0;
        *Pointer<uint32_t>(a0 + 12) = 0x6c040025;
        int n = frame + 0;
        *Pointer<Quad>(n) = *Pointer<Quad>(0x250eb0);
        *Pointer<Quad>(a0 + 16) = *Pointer<Quad>(a1);
        *Pointer<Quad>(a0 + 32) = *Pointer<Quad>(a1 + 16);
        *Pointer<Quad>(a0 + 48) = *Pointer<Quad>(a1 + 32);
        *Pointer<Quad>(a0 + 64) = *Pointer<Quad>(n);
        return 20;
    }

    // CVisualVu1::Initialize(): it calls CVisual::Initialize.
    DC_FUNCTION(0x134ec0, "Initialize__10CVisualVu1Fv", void, CVisualVu1_Initialize, (Pointer<CVisualVu1> self))
    {
        CVisual_Initialize(self);
        self->vuData = 0;
        self->vuDataSize = 0;
        self->word10 = 0;
        self->word14 = 0;
    }

    // CVisualMDTVu1::SetMDTDataAddress(unsigned int *): a leaf (no calls).
    DC_FUNCTION(0x134f50, "SetMDTDataAddress__13CVisualMDTVu1FPUi", void, CVisualMDTVu1_SetMDTDataAddress, (Pointer<CVisualMDTVu1> self, int a1))
    {
        self->mdtData = a1;
    }

    // CVisualMDTVu1::Initialize(): it calls CVisualVu1::Initialize.
    DC_FUNCTION(0x134f70, "Initialize__13CVisualMDTVu1Fv", void, CVisualMDTVu1_Initialize, (Pointer<CVisualMDTVu1> self))
    {
        CVisualVu1_Initialize(self);
        self->allocEachDraw = 0;
        self->mdtData = 0;
        self->vuData1 = 0;
        self->vuData0 = 0;
    }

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
        for (;;)
        {
        L128040:
            r[4] = r[17];
            recursed = true;
            if (call.callGuest(8, 0x128020, 0x12804c)) // CFrame::GetFrameNum
                return;
            if (call.recursionReturned(0x12804c))
                return;
        L12804c:
            r[16].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
            r[17].ud[0] = sx(DC_FIELD(CFrame, brother, call.ram, r[17].uw[0]));
        L128058:
            if (r[17].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x128040))
                return;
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
            DC_FIELD(CFrame, brother, call.ram, r[4].uw[0]) = r[5].uw[0];
            r[3].ud[0] = sx(DC_FIELD(CFrame, brother, call.ram, r[4].uw[0]));
            DC_FIELD(CFrame, word140, call.ram, r[3].uw[0]) = r[4].uw[0];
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
            r[2].ud[0] = sx(DC_FIELD(CFrame, matrixValid, call.ram, r[3].uw[0]));
            if (r[2].ud[0] != 0)
            {
                r[3].ud[0] = sx(DC_FIELD(CFrame, parent, call.ram, r[3].uw[0]));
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
            DC_FIELD(CFrame, matrixValid, call.ram, r[2].uw[0]) = 0;
            r[3].ud[0] = sx(DC_FIELD(CFrame, child, call.ram, r[17].uw[0]));
            r[2].ud[0] = sx(DC_FIELD(CFrame, brother, call.ram, r[3].uw[0]));
            if (r[2].ud[0] != 0)
            {
                goto L128280;
                for (;;)
                {
                L128270:
                    r[2].ud[0] = sx(DC_FIELD(CFrame, brother, call.ram, r[3].uw[0]));
                    DC_FIELD(CFrame, matrixValid, call.ram, r[2].uw[0]) = 0;
                    r[3].ud[0] = sx(DC_FIELD(CFrame, brother, call.ram, r[3].uw[0]));
                L128280:
                    r[2].ud[0] = sx(DC_FIELD(CFrame, brother, call.ram, r[3].uw[0]));
                    if (r[2].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x128270))
                        return;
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
            r[2].ud[0] = sx(DC_FIELD(CFrame, rotType, call.ram, r[17].uw[0])) & 0x2;
            if (r[2].ud[0] != 0)
            {
                r[4].ud[0] = sx(call.sp() + 0xb0);
                r[5].ud[0] = sx(call.sp() + 0xa0);
                if (call.callGuest(8, 0x121830, 0x1282f8)) // sceVu0CopyVector
                    return;
            L1282f8:
                DC_MEMBER(FMatrix, m32, call.ram, call.sp() + 0xa8) = 0;
                DC_MEMBER(FMatrix, m31, call.ram, call.sp() + 0xa4) = 0;
                DC_MEMBER(FMatrix, m30, call.ram, call.sp() + 0xa0) = 0;
            }
            r[2].ud[0] = sx(DC_FIELD(CFrame, rotType, call.ram, r[17].uw[0])) & 0x1;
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
            r[2].ud[0] = sx(DC_FIELD(CFrame, rotType, call.ram, r[17].uw[0])) & 0x2;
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
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CFrame, attr.billboard, call.ram, r[3].uw[0])));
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
        DC_MEMBER(FVector, x, call.ram, call.sp() + 0x50) = DC_FIELD(CFrame, boxBX, call.ram, r[4].uw[0]);
        DC_MEMBER(FVector, y, call.ram, call.sp() + 0x54) = DC_FIELD(CFrame, boxBY, call.ram, r[4].uw[0]);
        DC_MEMBER(FVector, z, call.ram, call.sp() + 0x58) = DC_FIELD(CFrame, boxBZ, call.ram, r[4].uw[0]);
        r[2].ud[0] = 0x3f800000;
        DC_MEMBER(FVector, w, call.ram, call.sp() + 0x5c) = r[2].uw[0];
        DC_MEMBER(FVector, x, call.ram, call.sp() + 0x60) = DC_FIELD(CFrame, boxAX, call.ram, r[4].uw[0]);
        DC_MEMBER(FVector, y, call.ram, call.sp() + 0x64) = DC_FIELD(CFrame, boxAY, call.ram, r[4].uw[0]);
        f[0] = DC_FIELD(CFrame, boxAZ, call.ram, r[4].uw[0]);
        DC_MEMBER(FVector, z, call.ram, call.sp() + 0x68) = f[0];
        DC_MEMBER(FVector, w, call.ram, call.sp() + 0x6c) = r[2].uw[0];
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
            for (;;)
            {
            L128854:
                r[2].ud[0] = sx(r[18].uw[0] + (r[19].uw[0] << 4));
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
                if (r[3].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x128854))
                    return;
            }
        }
        if (r[16].ud[0] != 0)
        {
            r[16].ud[0] = sx(DC_FIELD(CFrame, child, call.ram, r[18].uw[0]));
            goto L1288ec;
            for (;;)
            {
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
                r[16].ud[0] = sx(DC_FIELD(CFrame, brother, call.ram, r[16].uw[0]));
            L1288ec:
                if (r[16].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1288b0))
                    return;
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
            for (;;)
            {
            L128b80:
                lq(call.ram, r[9].uw[0], &r[5]);
                lq(call.ram, (r[9].uw[0] + 0x10), &r[3]);
                r[9].ud[0] = sx(r[9].uw[0] + 0x20);
                r[7].ud[0] = sx(r[7].uw[0] - 0x1);
                sq(call.ram, r[8].uw[0], &r[5]);
                sq(call.ram, (r[8].uw[0] + 0x10), &r[3]);
                r[8].ud[0] = sx(r[8].uw[0] + 0x20);
                if (sd(r[7].ud[0]) <= 0)
                    break;
                if (call.checkpoint(32, 0x128b80))
                    return;
            }
        }
        else
        {
            r[3].ud[0] = r[16].ud[0] & 0x1;
            if (r[3].ud[0] != 0)
            {
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(FrameAttributes, drawFlags, call.ram, r[17].uw[0])));
                DC_FIELD(CFrame, attr.drawFlags, call.ram, r[4].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
            }
            r[3].ud[0] = r[16].ud[0] & 0x2;
            if (r[3].ud[0] != 0)
            {
                f[0] = DC_FIELD(FrameAttributes, attrFloat, call.ram, r[17].uw[0]);
                DC_FIELD(CFrame, attr.attrFloat, call.ram, r[4].uw[0]) = f[0];
            }
            r[3].ud[0] = r[16].ud[0] & 0x4;
            if (r[3].ud[0] != 0)
            {
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(FrameAttributes, scissor, call.ram, r[17].uw[0])));
                DC_FIELD(CFrame, attr.scissor, call.ram, r[4].uw[0]) = static_cast<uint8_t>(r[3].uw[0]);
            }
            r[3].ud[0] = r[16].ud[0] & 0x8;
            if (r[3].ud[0] != 0)
            {
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(FrameAttributes, byte09, call.ram, r[17].uw[0])));
                DC_FIELD(CFrame, attr.byte09, call.ram, r[4].uw[0]) = static_cast<uint8_t>(r[3].uw[0]);
            }
            r[3].ud[0] = r[16].ud[0] & 0x10;
            if (r[3].ud[0] != 0)
            {
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(FrameAttributes, visualDirty, call.ram, r[17].uw[0])));
                DC_FIELD(CFrame, attr.visualDirty, call.ram, r[4].uw[0]) = static_cast<uint8_t>(r[3].uw[0]);
            }
            r[3].ud[0] = r[16].ud[0] & 0x20;
            if (r[3].ud[0] != 0)
            {
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(FrameAttributes, renderBit, call.ram, r[17].uw[0])));
                DC_FIELD(CFrame, attr.renderBit, call.ram, r[4].uw[0]) = static_cast<uint8_t>(r[3].uw[0]);
            }
            r[3].ud[0] = r[16].ud[0] & 0x40;
            if (r[3].ud[0] != 0)
            {
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(FrameAttributes, renderByte, call.ram, r[17].uw[0])));
                DC_FIELD(CFrame, attr.renderByte, call.ram, r[4].uw[0]) = static_cast<uint8_t>(r[3].uw[0]);
            }
            r[3].ud[0] = r[16].ud[0] & 0x80;
            if (r[3].ud[0] != 0)
            {
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(FrameAttributes, byte0D, call.ram, r[17].uw[0])));
                DC_FIELD(CFrame, attr.byte0D, call.ram, r[4].uw[0]) = static_cast<uint8_t>(r[3].uw[0]);
            }
            r[3].ud[0] = r[16].ud[0] & 0x100;
            if (r[3].ud[0] != 0)
            {
                f[0] = DC_FIELD(FrameAttributes, word10, call.ram, r[17].uw[0]);
                DC_FIELD(CFrame, attr.word10, call.ram, r[4].uw[0]) = f[0];
            }
            r[3].ud[0] = r[16].ud[0] & 0x200;
            if (r[3].ud[0] != 0)
            {
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(FrameAttributes, ownLight, call.ram, r[17].uw[0])));
                DC_FIELD(CFrame, attr.ownLight, call.ram, r[4].uw[0]) = static_cast<uint8_t>(r[3].uw[0]);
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
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(FrameAttributes, alphaRef, call.ram, r[17].uw[0])));
                DC_FIELD(CFrame, attr.alphaRef, call.ram, r[4].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
            }
            r[3].ud[0] = r[16].ud[0] & 0x1000;
            if (r[3].ud[0] != 0)
            {
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(FrameAttributes, zWrite, call.ram, r[17].uw[0])));
                DC_FIELD(CFrame, attr.zWrite, call.ram, r[4].uw[0]) = static_cast<uint8_t>(r[3].uw[0]);
            }
            r[3].ud[0] = r[16].ud[0] & 0x2000;
            if (r[3].ud[0] != 0)
            {
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(FrameAttributes, renderAttr, call.ram, r[17].uw[0])));
                DC_FIELD(CFrame, attr.renderAttr, call.ram, r[4].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
            }
            r[3].ud[0] = r[16].ud[0] & 0x4000;
            if (r[3].ud[0] != 0)
            {
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(FrameAttributes, billboard, call.ram, r[17].uw[0])));
                DC_FIELD(CFrame, attr.billboard, call.ram, r[4].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
            }
            r[3].ud[0] = r[16].ud[0] & 0x8000;
            if (r[3].ud[0] != 0)
            {
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(FrameAttributes, blend, call.ram, r[17].uw[0])));
                DC_FIELD(CFrame, attr.blend, call.ram, r[4].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
            }
            r[3].ud[0] = 0x10000;
            r[3].ud[0] = r[16].ud[0] & r[3].ud[0];
            if (r[3].ud[0] != 0)
            {
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(FrameAttributes, zAlways, call.ram, r[17].uw[0])));
                DC_FIELD(CFrame, attr.zAlways, call.ram, r[4].uw[0]) = static_cast<uint8_t>(r[3].uw[0]);
            }
        }
        if (r[6].ud[0] != 0)
        {
            r[18].ud[0] = sx(DC_FIELD(CFrame, child, call.ram, r[4].uw[0]));
            goto L128d38;
            for (;;)
            {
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
                r[18].ud[0] = sx(DC_FIELD(CFrame, brother, call.ram, r[18].uw[0]));
            L128d38:
                if (r[18].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x128d18))
                    return;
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
    DC_FUNCTION(0x134c90, "SetShadowData__FPUiPA4_f", int, SetShadowData, (int a0, int a1))
    {
        *Pointer<uint32_t>(a0) = 0;
        *Pointer<uint32_t>(a0 + 4) = 0;
        *Pointer<uint32_t>(a0 + 8) = 0;
        *Pointer<uint32_t>(a0 + 12) = 0x6c080029;
        *Pointer<uint32_t>(a0 + 16) = 32769;
        *Pointer<uint32_t>(a0 + 20) = 0x102e8000;
        *Pointer<uint32_t>(a0 + 24) = 14;
        *Pointer<uint32_t>(a0 + 28) = 0;
        *Pointer<uint32_t>(a0 + 32) = 104;
        *Pointer<uint32_t>(a0 + 36) = 128;
        *Pointer<uint32_t>(a0 + 40) = 66;
        *Pointer<uint32_t>(a0 + 44) = 0;
        *Pointer<uint32_t>(a0 + 48) = 32769;
        *Pointer<uint32_t>(a0 + 52) = 0x102e8000;
        *Pointer<uint32_t>(a0 + 56) = 14;
        *Pointer<uint32_t>(a0 + 60) = 0;
        *Pointer<uint32_t>(a0 + 64) = 98;
        *Pointer<uint32_t>(a0 + 68) = 128;
        *Pointer<uint32_t>(a0 + 72) = 66;
        *Pointer<uint32_t>(a0 + 76) = 0;
        *Pointer<Quad>(a0 + 80) = *Pointer<Quad>(a1);
        *Pointer<Quad>(a0 + 96) = *Pointer<Quad>(a1 + 16);
        *Pointer<Quad>(a0 + 112) = *Pointer<Quad>(a1 + 32);
        *Pointer<Quad>(a0 + 128) = *Pointer<Quad>(a1 + 48);
        return 36;
    }

    // SetTEX0(unsigned int *, unsigned long, unsigned long): a leaf (no calls).
    DC_FUNCTION(0x134dc0, "SetTEX0__FPUiUlUl", int, SetTEX0, (int a0, uint64_t a1, uint64_t a2))
    {
        *Pointer<uint32_t>(a0) = 0;
        *Pointer<uint32_t>(a0 + 4) = 0;
        *Pointer<uint32_t>(a0 + 8) = 0;
        if (!a2)
            a2 = *Pointer<uint64_t>(0x2a23d0);
        int n;
        if (a2)
        {
            *Pointer<uint32_t>(a0 + 12) = 0x50000003;
            *Pointer<uint32_t>(a0 + 16) = 32770;
            *Pointer<uint32_t>(a0 + 20) = 0x10000000;
            *Pointer<uint32_t>(a0 + 24) = 14;
            *Pointer<uint32_t>(a0 + 28) = 0;
            n = a0 + 32;
        }
        else
        {
            *Pointer<uint32_t>(a0 + 12) = 0x50000002;
            *Pointer<uint32_t>(a0 + 16) = 32769;
            *Pointer<uint32_t>(a0 + 20) = 0x10000000;
            *Pointer<uint32_t>(a0 + 24) = 14;
            *Pointer<uint32_t>(a0 + 28) = 0;
            n = a0 + 32;
        }
        *Pointer<uint32_t>(n) = a1;
        *Pointer<uint32_t>(n + 4) = int(a1 >> 32) & -1;
        *Pointer<uint32_t>(n + 8) = 6;
        *Pointer<uint32_t>(n + 12) = 0;
        if (!a2)
            return 12;
        *Pointer<uint32_t>(n + 16) = a2;
        *Pointer<uint32_t>(n + 20) = int(a2 >> 32) & -1;
        *Pointer<uint32_t>(n + 24) = 20;
        *Pointer<uint32_t>(n + 28) = 0;
        return 16;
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
        DC_MEMBER(FloatSaves, f23, call.ram, call.sp() + 0xc) = f[23];
        DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x8) = f[22];
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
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
        dword(call, call.sp() + 0x2d8) = dword(call, call.gpRelative(-0x7418));
        r[3].ud[0] = sx(call.sp() + 0x2e0);
        dword(call, r[3].uw[0]) = dword(call, call.gpRelative(-0x7410));
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CFrameVu1, frame.attr.billboard, call.ram, r[4].uw[0])));
        if (r[2].ud[0] != 0)
        {
            DC_FIELD(CFrameVu1, frame.matrixValid, call.ram, r[18].uw[0]) = 0;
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
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CFrameVu1, frame.attr.billboard, call.ram, r[18].uw[0])));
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
                    DC_MEMBER(FVector, y, call.ram, call.sp() + 0xc4) = 0;
                    DC_MEMBER(FVector, w, call.ram, call.sp() + 0xcc) = 0;
                    r[4].ud[0] = sx(call.sp() + 0xc0);
                    r[5] = r[4];
                    if (call.callGuest(8, 0x121648, 0x129538)) // sceVu0Normalize
                        return;
                L129538:
                    DC_MEMBER(FMatrix, m00, call.ram, call.sp() + 0xa0) = DC_MEMBER(FVector, z, call.ram, call.sp() + 0xc8);
                    f[0] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0xc0) ^ 0x80000000;
                    DC_MEMBER(FMatrix, m02, call.ram, call.sp() + 0xa8) = f[0];
                }
            }
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CFrameVu1, frame.attr.billboard, call.ram, r[18].uw[0])));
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
                    f[20] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0x1b4);
                    DC_MEMBER(FVector, y, call.ram, call.sp() + 0x1b4) = 0;
                    DC_MEMBER(FVector, w, call.ram, call.sp() + 0x1bc) = 0;
                    r[4].ud[0] = sx(call.sp() + 0x1b0);
                    if (call.callGuest(8, 0x123560, 0x1295b0)) // DistVector
                        return;
                L1295b0:
                    DC_MEMBER(FMatrix, m11, call.ram, call.sp() + 0x134) = f[0];
                    f[1] = f[20] ^ 0x80000000;
                    DC_MEMBER(FMatrix, m12, call.ram, call.sp() + 0x138) = f[1];
                    DC_MEMBER(FMatrix, m21, call.ram, call.sp() + 0x144) = f[20];
                    DC_MEMBER(FMatrix, m22, call.ram, call.sp() + 0x148) = f[0];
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
                    DC_MEMBER(FVector, y, call.ram, call.sp() + 0xc4) = 0;
                    DC_MEMBER(FVector, w, call.ram, call.sp() + 0xcc) = 0;
                    r[4].ud[0] = sx(call.sp() + 0xc0);
                    r[5] = r[4];
                    if (call.callGuest(8, 0x121648, 0x129604)) // sceVu0Normalize
                        return;
                L129604:
                    DC_MEMBER(FMatrix, m00, call.ram, call.sp() + 0xa0) = DC_MEMBER(FVector, z, call.ram, call.sp() + 0xc8);
                    f[0] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0xc0) ^ 0x80000000;
                    DC_MEMBER(FMatrix, m02, call.ram, call.sp() + 0xa8) = f[0];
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
            DC_MEMBER(FMatrix, m30, call.ram, call.sp() + 0xd0) = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x1c0);
            DC_MEMBER(FMatrix, m31, call.ram, call.sp() + 0xd4) = DC_MEMBER(FVector, y, call.ram, call.sp() + 0x1c4);
            f[0] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0x1c8);
            DC_MEMBER(FMatrix, m32, call.ram, call.sp() + 0xd8) = f[0];
            r[2].ud[0] = sx(call.sp() + 0xa0);
            lq(call.ram, r[2].uw[0], &r[6]);
            lq(call.ram, (r[2].uw[0] + 0x10), &r[7]);
            lq(call.ram, (r[2].uw[0] + 0x20), &r[8]);
            lq(call.ram, (r[2].uw[0] + 0x30), &r[9]);
            sq(call.ram, (r[18].uw[0] + 0x150), &r[6]);
            sq(call.ram, (r[18].uw[0] + 0x160), &r[7]);
            sq(call.ram, (r[18].uw[0] + 0x170), &r[8]);
            sq(call.ram, (r[18].uw[0] + 0x180), &r[9]);
            r[2].ud[0] = sx(DC_FIELD(CFrameVu1, frame.child, call.ram, r[18].uw[0]));
            if (r[2].ud[0] != 0)
            {
                DC_FIELD(CFrame, matrixValid, call.ram, r[2].uw[0]) = 0;
                r[3].ud[0] = sx(DC_FIELD(CFrameVu1, frame.child, call.ram, r[18].uw[0]));
                r[2].ud[0] = sx(DC_FIELD(CFrame, brother, call.ram, r[3].uw[0]));
                if (r[2].ud[0] != 0)
                {
                    goto L129740;
                    for (;;)
                    {
                    L129730:
                        r[2].ud[0] = sx(DC_FIELD(CFrame, brother, call.ram, r[3].uw[0]));
                        DC_FIELD(CFrame, matrixValid, call.ram, r[2].uw[0]) = 0;
                        r[3].ud[0] = sx(DC_FIELD(CFrame, brother, call.ram, r[3].uw[0]));
                    L129740:
                        r[2].ud[0] = sx(DC_FIELD(CFrame, brother, call.ram, r[3].uw[0]));
                        if (r[2].ud[0] == 0)
                            break;
                        if (call.checkpoint(32, 0x129730))
                            return;
                    }
                }
            }
            r[2].ud[0] = 1;
            DC_FIELD(CFrameVu1, frame.matrixValid, call.ram, r[18].uw[0]) = r[2].uw[0];
        }
        else
        {
            r[5].ud[0] = sx(call.sp() + 0xa0);
            if (call.callGuest(8, 0x1281b0, 0x129768)) // C::GetLWMatrix
                return;
        }
    L129768:
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CFrameVu1, frame.attr.drawFlags, call.ram, r[18].uw[0])));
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
        r[2].ud[0] = sx(DC_FIELD(CFrameVu1, visual, call.ram, r[18].uw[0]));
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CFrameVu1, frame.attr.drawFlags, call.ram, r[18].uw[0])));
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CFrameVu1, frame.attr.boxTest, call.ram, r[18].uw[0])));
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
                    for (;;)
                    {
                    L129a9c:
                        r[21] = {};
                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CFrameVu1, frame.attr.visualDirty, call.ram, r[18].uw[0])));
                        if (r[2].ud[0] != 0)
                        {
                            r[2].ud[0] = 0x40000000;
                            f[1] = r[2].uw[0];
                            if (!bozo_native_instruction(call.ram, call.ctx, call.rt, 0x129ab4)) // the port's native site
                                r[2].ud[0] = 0x43a00000;
                            f[2] = bozo::fmul(call.ctx, f[1], bozo::fmul(call.ctx, r[2].uw[0], f[20]));
                            r[2].ud[0] = 0x42e00000;
                            f[0] = bozo::fmul(call.ctx, r[2].uw[0], f[20]);
                            f[3] = bozo::fmul(call.ctx, f[1], f[0]);
                        }
                        else
                        {
                            if (!bozo_native_instruction(call.ram, call.ctx, call.rt, 0x129ae4)) // the port's native site
                                r[2].ud[0] = 0x43a00000;
                            f[2] = bozo::fmul(call.ctx, r[2].uw[0], f[20]);
                            r[2].ud[0] = 0x42e00000;
                            f[0] = r[2].uw[0];
                            f[3] = bozo::fmul(call.ctx, f[0], f[20]);
                        }
                        f[0] = DC_MEMBER(FrameDrawVu1Frame, clipMin.x, call.ram, call.sp() + 0x2b0);
                        {
                            const bool c = bozo::ps2f::le(f[0], f[2]);
                            call.leaveCondition(c);
                            if (!c)
                                goto L129c20;
                        }
                        f[1] = DC_MEMBER(FrameDrawVu1Frame, clipMax.x, call.ram, call.sp() + 0x2a0);
                        f[0] = f[2] ^ 0x80000000;
                        {
                            const bool c = bozo::ps2f::lt(f[1], f[0]);
                            call.leaveCondition(c);
                            if (c)
                                goto L129c20;
                        }
                        f[0] = DC_MEMBER(FrameDrawVu1Frame, clipMin.y, call.ram, call.sp() + 0x2b4);
                        {
                            const bool c = bozo::ps2f::le(f[0], f[3]);
                            call.leaveCondition(c);
                            if (!c)
                                goto L129c20;
                        }
                        f[1] = DC_MEMBER(FrameDrawVu1Frame, clipMax.y, call.ram, call.sp() + 0x2a4);
                        f[0] = f[3] ^ 0x80000000;
                        {
                            const bool c = bozo::ps2f::lt(f[1], f[0]);
                            call.leaveCondition(c);
                            if (c)
                                goto L129c20;
                        }
                        f[0] = DC_MEMBER(FrameDrawVu1Frame, clipMax.z, call.ram, call.sp() + 0x2a8);
                        {
                            const bool c = bozo::ps2f::lt(f[0], f[4]);
                            call.leaveCondition(c);
                            if (c)
                                goto L129c20;
                        }
                        f[0] = DC_MEMBER(FrameDrawVu1Frame, clipMin.z, call.ram, call.sp() + 0x2b8);
                        {
                            const bool c = bozo::ps2f::lt(f[0], f[5]);
                            call.leaveCondition(c);
                            if (!c)
                                goto L129b88;
                        }
                        r[19].ud[0] = 8;
                    L129b88:
                        r[2].ud[0] = 0x45000000;
                        f[1] = bozo::fmul(call.ctx, r[2].uw[0], f[20]);
                        f[2] = bozo::fmul(call.ctx, gpWord(call, -0x7f70), f[1]);
                        f[0] = DC_MEMBER(FrameDrawVu1Frame, clipMin.z, call.ram, call.sp() + 0x2b8);
                        {
                            const bool c = bozo::ps2f::le(f[0], f[4]);
                            call.leaveCondition(c);
                            if (c)
                                goto L129c0c;
                        }
                        f[0] = DC_MEMBER(FrameDrawVu1Frame, clipMax.x, call.ram, call.sp() + 0x2a0);
                        {
                            const bool c = bozo::ps2f::lt(f[0], f[2]);
                            call.leaveCondition(c);
                            if (!c)
                                goto L129c0c;
                        }
                        f[0] = DC_MEMBER(FrameDrawVu1Frame, clipMin.x, call.ram, call.sp() + 0x2b0);
                        f[1] = f[2] ^ 0x80000000;
                        {
                            const bool c = bozo::ps2f::le(f[0], f[1]);
                            call.leaveCondition(c);
                            if (c)
                                goto L129c0c;
                        }
                        f[0] = DC_MEMBER(FrameDrawVu1Frame, clipMax.y, call.ram, call.sp() + 0x2a4);
                        {
                            const bool c = bozo::ps2f::lt(f[0], f[2]);
                            call.leaveCondition(c);
                            if (!c)
                                goto L129c0c;
                        }
                        f[0] = DC_MEMBER(FrameDrawVu1Frame, clipMin.y, call.ram, call.sp() + 0x2b4);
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
                        if (r[22].ud[0] != 0)
                            break;
                        if (call.checkpoint(32, 0x129a9c))
                            return;
                    }
                }
            }
        }
    L129c20:
        f[0] = DC_FIELD(CFrameVu1, frame.attr.attrFloat, call.ram, r[18].uw[0]);
        DC_FIELD(MgRenderInfo, word31C, call.ram, r[16].uw[0]) = f[0];
        r[2].ud[0] = 0 < r[19].ud[0] ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = sd(r[20].ud[0]) < 8 ? 1 : 0;
        }
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = 0 < static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CFrameVu1, frame.attr.scissor, call.ram, r[18].uw[0]))) ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = 0 < sx(DC_FIELD(MgRenderInfo, scissorForce, call.ram, r[16].uw[0])) ? 1 : 0;
            }
        }
        r[2].ud[0] = r[2].ud[0] & 0xff;
        DC_FIELD(MgRenderInfo, scissor, call.ram, r[16].uw[0]) = r[2].uw[0];
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CFrameVu1, frame.attr.renderByte, call.ram, r[18].uw[0])));
        DC_FIELD(MgRenderInfo, word324, call.ram, r[16].uw[0]) = r[2].uw[0];
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CFrameVu1, frame.attr.renderAttr, call.ram, r[18].uw[0])));
        DC_FIELD(MgRenderInfo, frameAttrM, call.ram, r[16].uw[0]) = r[2].uw[0];
        DC_FIELD(MgRenderInfo, drawFlags, call.ram, r[16].uw[0]) = 0;
        r[2].ud[0] = sd(r[20].ud[0]) < 8 ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CFrameVu1, frame.attr.visualDirty, call.ram, r[18].uw[0])));
            if (r[2].ud[0] == 0)
                goto L129c98;
        }
        r[2].ud[0] = sx(DC_FIELD(MgRenderInfo, drawFlags, call.ram, r[16].uw[0])) | 0x1;
        DC_FIELD(MgRenderInfo, drawFlags, call.ram, r[16].uw[0]) = r[2].uw[0];
    L129c98:
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CFrameVu1, frame.attr.visualDirty, call.ram, r[18].uw[0])));
        if (r[2].ud[0] != 0)
        {
            r[21].ud[0] = 1;
        }
        r[2].ud[0] = sx(DC_FIELD(MgRenderInfo, scissor, call.ram, r[16].uw[0]));
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = sx(DC_FIELD(MgRenderInfo, drawFlags, call.ram, r[16].uw[0])) | 0x2;
            DC_FIELD(MgRenderInfo, drawFlags, call.ram, r[16].uw[0]) = r[2].uw[0];
        }
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CFrameVu1, frame.attr.renderBit, call.ram, r[18].uw[0])));
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = sx(DC_FIELD(MgRenderInfo, drawFlags, call.ram, r[16].uw[0])) | 0x4;
            DC_FIELD(MgRenderInfo, drawFlags, call.ram, r[16].uw[0]) = r[2].uw[0];
        }
        r[2].ud[0] = sx(DC_FIELD(CFrameVu1, visual, call.ram, r[18].uw[0]));
        if (r[2].ud[0] != 0)
        {
            if (r[21].ud[0] != 0)
            {
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CFrameVu1, frame.attr.drawFlags, call.ram, r[18].uw[0])));
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = sx(DC_FIELD(MgRenderInfo, drawMode, call.ram, r[16].uw[0]));
                    if (r[2].ud[0] == 0)
                    {
                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CFrameVu1, frame.attr.alphaRef, call.ram, r[18].uw[0])));
                        if (sd(r[2].ud[0]) >= 0)
                        {
                            r[2].ud[0] = static_cast<uint8_t>(DC_FIELD(CFrameVu1, frame.attr.alphaRef, call.ram, r[18].uw[0]));
                            r[4].ud[0] = half(call, call.sp() + 0x2d8);
                            r[3].ud[0] = sx(r[2].uw[0] << 4);
                            r[2].ud[0] = (r[4].ud[0] & sx(0xfffff00f)) | r[3].ud[0];
                            half(call, call.sp() + 0x2d8) = static_cast<uint16_t>(r[2].uw[0]);
                        }
                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CFrameVu1, frame.attr.zAlways, call.ram, r[18].uw[0])));
                        if (r[2].ud[0] != 0)
                        {
                            r[4].ud[0] = DC_MEMBER(FrameDrawVu1Frame, test.depthTest, call.ram, call.sp() + 0x2da);
                            r[3].ud[0] = 0 + 0x1;
                            r[2].ud[0] = (r[4].ud[0] & sx(0xfffffffe)) | r[3].ud[0];
                            DC_MEMBER(FrameDrawVu1Frame, test.depthTest, call.ram, call.sp() + 0x2da) = static_cast<uint8_t>(r[2].uw[0]);
                            r[4].ud[0] = DC_MEMBER(FrameDrawVu1Frame, test.depthTest, call.ram, call.sp() + 0x2da);
                            r[3].ud[0] = 0 + 0x2;
                            r[2].ud[0] = (r[4].ud[0] & sx(0xfffffff9)) | r[3].ud[0];
                            DC_MEMBER(FrameDrawVu1Frame, test.depthTest, call.ram, call.sp() + 0x2da) = static_cast<uint8_t>(r[2].uw[0]);
                        }
                        r[2].ud[0] = 0 < static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CFrameVu1, frame.attr.zWrite, call.ram, r[18].uw[0]))) ? 1 : 0;
                        r[4].ud[0] = DC_MEMBER(GsZbufFields, mask, call.ram, call.sp() + 0x2e4);
                        r[3].ud[0] = (r[2].ud[0] ^ 0x1) & 0x1;
                        r[2].ud[0] = (r[4].ud[0] & sx(0xfffffffe)) | r[3].ud[0];
                        DC_MEMBER(GsZbufFields, mask, call.ram, call.sp() + 0x2e4) = static_cast<uint8_t>(r[2].uw[0]);
                        r[3].ud[0] = sx(call.sp() + 0x2e8);
                        dword(call, r[3].uw[0]) = dword(call, call.gpRelative(-0x7408));
                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CFrameVu1, frame.attr.blend, call.ram, r[18].uw[0])));
                        if (r[2].ud[0] != 0)
                        {
                            if (sd(r[2].ud[0]) > 0)
                            {
                                r[3].ud[0] = DC_MEMBER(GsAlphaFields, blend, call.ram, call.sp() + 0x2e8);
                                r[5].ud[0] = 0 & 0x3;
                                r[2].ud[0] = (r[3].ud[0] & sx(0xfffffffc)) | r[5].ud[0];
                                DC_MEMBER(GsAlphaFields, blend, call.ram, call.sp() + 0x2e8) = static_cast<uint8_t>(r[2].uw[0]);
                                r[4].ud[0] = DC_MEMBER(GsAlphaFields, blend, call.ram, call.sp() + 0x2e8);
                                r[3].ud[0] = 0 + 0x8;
                                r[2].ud[0] = (r[4].ud[0] & sx(0xfffffff3)) | r[3].ud[0];
                                DC_MEMBER(GsAlphaFields, blend, call.ram, call.sp() + 0x2e8) = static_cast<uint8_t>(r[2].uw[0]);
                                r[4].ud[0] = DC_MEMBER(GsAlphaFields, blend, call.ram, call.sp() + 0x2e8);
                                r[2].ud[0] = (r[4].ud[0] & sx(0xffffffcf)) | sx(r[5].uw[0] << 4);
                                DC_MEMBER(GsAlphaFields, blend, call.ram, call.sp() + 0x2e8) = static_cast<uint8_t>(r[2].uw[0]);
                                r[4].ud[0] = DC_MEMBER(GsAlphaFields, blend, call.ram, call.sp() + 0x2e8);
                                r[3].ud[0] = 0 + 0x40;
                                r[2].ud[0] = (r[4].ud[0] & sx(0xffffff3f)) | r[3].ud[0];
                                DC_MEMBER(GsAlphaFields, blend, call.ram, call.sp() + 0x2e8) = static_cast<uint8_t>(r[2].uw[0]);
                            }
                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CFrameVu1, frame.attr.blend, call.ram, r[18].uw[0])));
                            if (sd(r[2].ud[0]) < 0)
                            {
                                r[4].ud[0] = DC_MEMBER(GsAlphaFields, blend, call.ram, call.sp() + 0x2e8);
                                r[3].ud[0] = 0 + 0x2;
                                r[2].ud[0] = (r[4].ud[0] & sx(0xfffffffc)) | r[3].ud[0];
                                DC_MEMBER(GsAlphaFields, blend, call.ram, call.sp() + 0x2e8) = static_cast<uint8_t>(r[2].uw[0]);
                                r[4].ud[0] = DC_MEMBER(GsAlphaFields, blend, call.ram, call.sp() + 0x2e8);
                                r[5].ud[0] = 0 & 0x3;
                                r[2].ud[0] = (r[4].ud[0] & sx(0xfffffff3)) | sx(r[5].uw[0] << 2);
                                DC_MEMBER(GsAlphaFields, blend, call.ram, call.sp() + 0x2e8) = static_cast<uint8_t>(r[2].uw[0]);
                                r[4].ud[0] = DC_MEMBER(GsAlphaFields, blend, call.ram, call.sp() + 0x2e8);
                                r[2].ud[0] = (r[4].ud[0] & sx(0xffffffcf)) | sx(r[5].uw[0] << 4);
                                DC_MEMBER(GsAlphaFields, blend, call.ram, call.sp() + 0x2e8) = static_cast<uint8_t>(r[2].uw[0]);
                                r[4].ud[0] = DC_MEMBER(GsAlphaFields, blend, call.ram, call.sp() + 0x2e8);
                                r[3].ud[0] = 0 + 0x40;
                                r[2].ud[0] = (r[4].ud[0] & sx(0xffffff3f)) | r[3].ud[0];
                                DC_MEMBER(GsAlphaFields, blend, call.ram, call.sp() + 0x2e8) = static_cast<uint8_t>(r[2].uw[0]);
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
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CFrameVu1, frame.attr.ownLight, call.ram, r[18].uw[0])));
                    if (r[2].ud[0] == 0)
                    {
                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CFrameVu1, frame.attr.lightsToAmbient, call.ram, r[18].uw[0])));
                        if (r[2].ud[0] == 0)
                            goto L129fa8;
                    }
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CFrameVu1, frame.attr.lightsToAmbient, call.ram, r[18].uw[0])));
                    if (r[2].ud[0] != 0)
                    {
                        DC_MEMBER(FrameDrawVu1Frame, lightR, call.ram, call.sp() + 0x2c0) = DC_FIELD(MgRenderInfo, light0ColorR, call.ram, r[16].uw[0]);
                        DC_MEMBER(FrameDrawVu1Frame, lightG, call.ram, call.sp() + 0x2c4) = DC_FIELD(MgRenderInfo, light0ColorG, call.ram, r[16].uw[0]);
                        f[0] = DC_FIELD(MgRenderInfo, light0ColorB, call.ram, r[16].uw[0]);
                        DC_MEMBER(FrameDrawVu1Frame, lightB, call.ram, call.sp() + 0x2c8) = f[0];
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
                        f[0] = bozo::fmul(call.ctx, gpWord(call, -0x7f84), DC_MEMBER(FrameDrawVu1Frame, lightR, call.ram, call.sp() + 0x2c0));
                        f[0] = bozo::fadd(call.ctx, DC_FIELD(MgRenderInfo, ambientR, call.ram, r[16].uw[0]), f[0]);
                        DC_FIELD(MgRenderInfo, ambientR, call.ram, r[16].uw[0]) = f[0];
                        f[0] = bozo::fmul(call.ctx, gpWord(call, -0x7f84), DC_MEMBER(FrameDrawVu1Frame, lightG, call.ram, call.sp() + 0x2c4));
                        f[0] = bozo::fadd(call.ctx, DC_FIELD(MgRenderInfo, ambientG, call.ram, r[16].uw[0]), f[0]);
                        DC_FIELD(MgRenderInfo, ambientG, call.ram, r[16].uw[0]) = f[0];
                        f[2] = DC_FIELD(MgRenderInfo, ambientB, call.ram, r[16].uw[0]);
                        f[1] = gpWord(call, -0x7f84);
                        f[0] = bozo::fadd(call.ctx, f[2], bozo::fmul(call.ctx, f[1], DC_MEMBER(FrameDrawVu1Frame, lightB, call.ram, call.sp() + 0x2c8)));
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
                        DC_FIELD(MgRenderInfo, ambientR, call.ram, r[16].uw[0]) = DC_FIELD(CFrameVu1, frame.attr.ambientR, call.ram, r[18].uw[0]);
                        DC_FIELD(MgRenderInfo, ambientG, call.ram, r[16].uw[0]) = DC_FIELD(CFrameVu1, frame.attr.ambientG, call.ram, r[18].uw[0]);
                        f[0] = DC_FIELD(CFrameVu1, frame.attr.ambientB, call.ram, r[18].uw[0]);
                        DC_FIELD(MgRenderInfo, ambientB, call.ram, r[16].uw[0]) = f[0];
                    }
                L129fa8:
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CFrameVu1, frame.attr.visualDirty, call.ram, r[18].uw[0])));
                    if (r[2].ud[0] != 0)
                    {
                        r[4].ud[0] = sx(DC_FIELD(CFrameVu1, visual, call.ram, r[18].uw[0]));
                        r[5] = {};
                        r[25].ud[0] = sx(DC_MEMBER(CVisualVu1Vtbl, remakeData, call.ram, DC_FIELD(CVisualVu1, vtable, call.ram, r[4].uw[0]) + 0x14));
                        if (call.callGuest(8, r[25].uw[0], 0x129fcc))
                            return;
                    }
                L129fcc:
                    DC_FIELD(CFrameVu1, frame.attr.visualDirty, call.ram, r[18].uw[0]) = static_cast<uint8_t>(0);
                    r[4].ud[0] = sx(DC_FIELD(CFrameVu1, visual, call.ram, r[18].uw[0]));
                    r[5] = r[17];
                    r[6].ud[0] = sx(call.sp() + 0xa0);
                    r[7] = r[16];
                    r[8].ud[0] = 6;
                    r[9] = {};
                    r[10] = {};
                    r[11] = {};
                    r[25].ud[0] = sx(DC_MEMBER(CVisualVu1Vtbl, drawVu1, call.ram, DC_FIELD(CVisualVu1, vtable, call.ram, r[4].uw[0]) + 0x18));
                    if (call.callGuest(8, r[25].uw[0], 0x12a000))
                        return;
                L12a000:
                    r[17].ud[0] = sx(r[17].uw[0] + (r[2].uw[0] << 2));
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CFrameVu1, frame.attr.ownLight, call.ram, r[18].uw[0])));
                    if (r[2].ud[0] == 0)
                    {
                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CFrameVu1, frame.attr.lightsToAmbient, call.ram, r[18].uw[0])));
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
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CFrameVu1, frame.attr.drawFlags, call.ram, r[18].uw[0]))) & 0x2;
        if (r[2].ud[0] == 0)
        {
            r[18].ud[0] = sx(DC_FIELD(CFrameVu1, frame.child, call.ram, r[18].uw[0]));
            goto L12a0c0;
            for (;;)
            {
            L12a084:
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[18].uw[0] + 0xb0))) & 0x4;
                if (r[2].ud[0] == 0)
                {
                    r[4] = r[18];
                    r[5] = r[17];
                    r[6] = r[16];
                    r[25].ud[0] = sx(word(call, word(call, r[18].uw[0] + 0x250) + 0x8));
                    if (call.callGuest(8, r[25].uw[0], 0x12a0b0))
                        return;
                L12a0b0:
                    r[2].ud[0] = sx(r[2].uw[0] << 2);
                    r[17].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
                }
                r[18].ud[0] = sx(DC_FIELD(CFrame, brother, call.ram, r[18].uw[0]));
            L12a0c0:
                if (r[18].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x12a084))
                    return;
            }
        }
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[17].uw[0] - r[23].uw[0]) >> 2));
    L12a0d0:
        f[23] = DC_MEMBER(FloatSaves, f23, call.ram, call.sp() + 0xc);
        f[22] = DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x8);
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0x2f0, saves);
    }
    DC_RESUMES(0x129400, 0x12949c, 0x1294ac, 0x1294b8, 0x1294c8, 0x1294d8, 0x12950c, 0x129520, 0x129538, 0x129574,
               0x129588, 0x129598, 0x1295b0, 0x1295d8, 0x1295ec, 0x129604, 0x1296a4, 0x1296b8, 0x1296cc, 0x129730,
               0x129768, 0x1297b4, 0x129888, 0x129998, 0x129a9c, 0x129e94, 0x129ee8, 0x129f6c, 0x129fcc, 0x12a000,
               0x12a030, 0x12a060, 0x12a0b0, 0x12a084);

    // ShadowMatrix(float (*)[4], float (*)[4], float *, float *): it calls sceVu0CopyVector, sceVu0InnerProduct,
    // sceVu0Normalize.
    DC_FUNCTION(0x128f00, "ShadowMatrix__FPA4_fPA4_fPfPf", int, ShadowMatrix, (Pointer<FMatrix> a0, Pointer<FMatrix> a1, int a2, int a3))
    {
        Frame<0x90> frame;
        Pointer<FVector>(frame + 0x60)->x = a1->m00;
        int n = frame + 0x64;
        Member(FVector, y, uint32_t(n)) = a1->m10;
        int n2 = frame + 0x68;
        Member(FVector, z, uint32_t(n2)) = a1->m20;
        Member(FVector, w, frame + 0x6c) = 0;
        sceVu0CopyVector(frame + 0x70, a2);
        sceVu0CopyVector(frame + 0x80, a3);
        Float sceVu0InnerProduct2 = sceVu0InnerProduct(frame + 0x80, frame + 0x70);
        if (0.0f == sceVu0InnerProduct2)
        {
            Float f = asFloat(*Pointer<uint32_t>(0x2a1870));
            Pointer<FVector>(frame + 0x70)->x = (asFloat(Pointer<FVector>(frame + 0x70)->x) - f * asFloat(Pointer<FVector>(frame + 0x80)->x)).bits;
            Member(FVector, y, frame + 0x74) = (asFloat(Member(FVector, y, frame + 0x74)) - f * asFloat(Member(FVector, y, frame + 0x84))).bits;
            Member(FVector, z, frame + 0x78) = (asFloat(Member(FVector, z, frame + 0x78)) - f * asFloat(Member(FVector, z, frame + 0x88))).bits;
            sceVu0InnerProduct2 = sceVu0InnerProduct(frame + 0x80, frame + 0x70);
        }
        Float f2 = 1.0f / sceVu0InnerProduct2;
        Float f3 = asFloat(Pointer<FVector>(frame + 0x80)->x) * f2;
        Float f4 = asFloat(Member(FVector, y, frame + 0x84)) * f2;
        Float f5 = asFloat(Member(FVector, z, frame + 0x88)) * f2;
        int n3 = frame + 0x60;
        sceVu0Normalize(n3, n3);
        Float x = asFloat(Pointer<FVector>(frame + 0x60)->x);
        Float y = asFloat(Member(FVector, y, uint32_t(n)));
        Float z = asFloat(Member(FVector, z, uint32_t(n2)));
        Float f6 = f3 * x;
        Float f7 = f4 * y;
        Float f8 = f6 + f7 + f5 * z;
        Float f9 = -1.0f / f8;
        a0->m00 = (f9 * (f6 - f8)).bits;
        a0->m10 = (f9 * (f4 * x)).bits;
        a0->m20 = (f9 * (f5 * x)).bits;
        a0->m30 = (f9 * -x).bits;
        a0->m01 = (f9 * (f3 * y)).bits;
        a0->m11 = (f9 * (f7 - f8)).bits;
        a0->m21 = (f9 * (f5 * y)).bits;
        a0->m31 = (f9 * -y).bits;
        a0->m02 = (f9 * (f3 * z)).bits;
        a0->m12 = (f9 * (f4 * z)).bits;
        a0->m22 = (f9 * (f5 * z - f8)).bits;
        a0->m32 = (f9 * -z).bits;
        a0->m03 = 0;
        a0->m13 = 0;
        a0->m23 = 0;
        a0->m33 = (f9 * -f8).bits;
        return 0x3f800000;
    }

    // CFrame::DrawVu1(unsigned int *, RenderInfo *): a leaf (no calls).
    DC_FUNCTION(0x12a1a0, "DrawVu1__6CFrameFPUiP10RenderInfo", int, CFrame_DrawVu1, (int self, int a1, int a2))
    {
        return 0;
    }

    // CDataAlloc<1,1690000>::Align64(): it calls printf.
    DC_FUNCTION(0x127aa0, "Align64__21CDataAlloc<1,1690000>Fv", void, CDataAlloc_1_1690000_Align64, (Pointer<CDataAlloc1690000> self))
    {
        int used = self->used;
        int n = (self.address + (used << 4)) & 63;
        if (n)
            self->used = used + (uint32_t(64 - n) >> 4);
        if (int(self->used) < 1690000)
            return;
        at_104698(0x298dd0);
        while (turn(true))
        {
        }
    }

    // SetTextureInfo(CTexture *, char *, unsigned char *): it calls strcmp, SetTextureInfo.
    DC_FUNCTION(0x134a90, "SetTextureInfo__FP8CTexturePcPUc", void, SetTextureInfo2, (int a0, int a1, int a2))
    {
        int i = a2 + 16;
        int i2 = 0;
        for (;;)
        {
            if (uint32_t(i2) >= *Pointer<uint32_t>(a2 + 4))
                return;
            loopTurned();
            if (!a1 || !*Pointer<uint8_t>(a1) || !at_105420(i, a1))
                SetTextureInfo(a0, i, a2 + *Pointer<uint32_t>(i + 32));
            i2++;
            i += 48;
        }
    }

    // CFrameVu1::__as(CFrameVu1 &): it calls CFrame::__as.
    DC_FUNCTION(0x12a2b0, "__as__9CFrameVu1FR9CFrameVu1", int, CFrameVu1_assign, (Pointer<CFrameVu1> self, Pointer<CFrameVu1> a1))
    {
        CFrame_assign(self, a1);
        self->visual = a1->visual;
        return self.address;
    }

    // CDataAlloc2<1>::CDataAlloc2<1>(int): a leaf (no calls).
    DC_FUNCTION(0x127b40, "__ct__14CDataAlloc2<1>Fi", int, CDataAlloc2_1_construct2, (Pointer<CDataAlloc2> self, int a1))
    {
        self->size = a1;
        self->used = 0;
        self->word04 = 0;
        if (a1 < 0)
            return self.address;
        self->base = self->word04;
        return self.address;
    }

    // __nw(...): a leaf (no calls).
    DC_FUNCTION(0x127b80, "__nw__FUiP1", int, operator_new, (int a0, int a1))
    {
        return a1;
    }

    // __nwa(...): a leaf (no calls).
    DC_FUNCTION(0x127b90, "__nwa__FUiP1", int, operator_new_array, (int a0, int a1))
    {
        return a1;
    }

    // CFrame::__as(CFrame &): it calls memcpy.
    DC_FUNCTION(0x128eb0, "__as__6CFrameFR6CFrame", int, CFrame_assign, (Pointer<decomp::CFrame> self, int a1))
    {
        at_1033b0(self.address, a1, 608);
        self->brother = 0;
        self->child = 0;
        self->parent = 0;
        self->matrixValid = 0;
        self->noRotation = 0;
        return self.address;
    }

    // CFrame::CFrame(): it calls CFrameAttr::CFrameAttr, CFrame::Initialize.
    DC_FUNCTION(0x12a1c0, "__ct__6CFrameFv", int, CFrame_construct, (Pointer<decomp::CFrame> self))
    {
        self->vtable = 0x2a1130;
        CFrameAttr_construct(self.address + 176);
        CFrame_Initialize(self);
        return self.address;
    }

    // CFrameVu1::CFrameVu1(): it calls CFrame::CFrame, CFrameVu1::Initialize.
    DC_FUNCTION(0x12a260, "__ct__9CFrameVu1Fv", int, CFrameVu1_construct, (Pointer<CFrameVu1> self))
    {
        CFrame_construct(self);
        self->frame.vtable = 0x2a1150;
        CFrameVu1_Initialize(self);
        return self.address;
    }

    // CVisual::CVisual(): a leaf (no calls).
    DC_FUNCTION(0x134b60, "__ct__7CVisualFv", int, CVisual_construct, (Pointer<CVisual> self))
    {
        self->vtable = 0x2a1168;
        callAt<void>(Pointer<CVisualVtbl>(self->vtable)->initialize, int(self.address));
        return self.address;
    }

    // CVisualVu1::CVisualVu1(): it calls CVisual::CVisual.
    DC_FUNCTION(0x134f00, "__ct__10CVisualVu1Fv", int, CVisualVu1_construct, (Pointer<CVisualVu1> self))
    {
        CVisual_construct(self);
        self->vtable = 0x2a11c0;
        callAt<void>(Pointer<CVisualVu1Vtbl>(self->vtable)->initialize, int(self.address));
        return self.address;
    }

    // CVisualMDTVu1::CVisualMDTVu1(): it calls CVisualVu1::CVisualVu1, CVisualMDTVu1::Initialize.
    DC_FUNCTION(0x134fb0, "__ct__13CVisualMDTVu1Fv", int, CVisualMDTVu1_construct, (Pointer<CVisualMDTVu1> self))
    {
        CVisualVu1_construct(self);
        self->vtable = 0x2a11a0;
        CVisualMDTVu1_Initialize(self);
        return self.address;
    }

    // SetGsReg3(unsigned int *, unsigned long *, unsigned long *, unsigned long *): a leaf (no calls).
    DC_FUNCTION(0x129360, "SetGsReg3__FPUiPUlPUlPUl", int, SetGsReg3, (int a0, int a1, int a2, int a3))
    {
        *Pointer<uint32_t>(a0) = 0x10000005;
        *Pointer<uint32_t>(a0 + 4) = 0;
        *Pointer<uint32_t>(a0 + 8) = 0;
        *Pointer<uint32_t>(a0 + 12) = 0;
        *Pointer<uint32_t>(a0 + 16) = 0;
        *Pointer<uint32_t>(a0 + 20) = 0;
        *Pointer<uint32_t>(a0 + 24) = 0;
        *Pointer<uint32_t>(a0 + 28) = 0x50000004;
        *Pointer<uint32_t>(a0 + 32) = 32769;
        *Pointer<uint32_t>(a0 + 36) = 0x30000000;
        *Pointer<uint32_t>(a0 + 40) = 3822;
        *Pointer<uint32_t>(a0 + 44) = 0;
        *Pointer<uint64_t>(a0 + 48) = *Pointer<uint64_t>(a1);
        *Pointer<uint32_t>(a0 + 56) = 71;
        *Pointer<uint32_t>(a0 + 60) = 0;
        *Pointer<uint64_t>(a0 + 64) = *Pointer<uint64_t>(a2);
        *Pointer<uint32_t>(a0 + 72) = 78;
        *Pointer<uint32_t>(a0 + 76) = 0;
        *Pointer<uint64_t>(a0 + 80) = *Pointer<uint64_t>(a3);
        *Pointer<uint32_t>(a0 + 88) = 66;
        *Pointer<uint32_t>(a0 + 92) = 0;
        return 24;
    }
    DC_REPLACED(0x129360);

    // CFrameVu1::DrawVu1(sceVif1Packet *, RenderInfo *): it calls sceVif1PkTerminate, sceVif1PkReserve.
    DC_FUNCTION(0x12a110, "DrawVu1__9CFrameVu1FP13sceVif1PacketP10RenderInfo", int, CFrameVu1_DrawVu12, (Pointer<CFrameVu1> self, Pointer<Vif1Packet> a1, int a2))
    {
        sceVif1PkTerminate(a1.address);
        int n = callAt<int>(Pointer<CFrameVtbl>(self->frame.vtable)->drawVu1, int(self.address), int(a1->current), a2);
        sceVif1PkReserve(a1.address, n);
        return n;
    }
    DC_REPLACED(0x12a110);

    // CVisualVu1::DrawVu1(sceVif1Packet *, float (*)[4], RenderInfo *, VU1_PROGRAM, i *, int): it calls
    // sceVif1PkTerminate, CVisualVu1::DrawVu1, sceVif1PkReserve.
    DC_FUNCTION(0x134bc0, "DrawVu1__10CVisualVu1FP13sceVif1PacketPA4_fP10RenderInfo11VU1_PROGRAMP1ii", int, CVisualVu1_DrawVu1, (int self, Pointer<Vif1Packet> a1, int a2, int a3, int a4, int a5, int a6, int a7))
    {
        sceVif1PkTerminate(a1.address);
        int drawVu12 = CVisualVu1_DrawVu12(self, a1->current, a2, a3, a4, a5, a6, a7);
        sceVif1PkReserve(a1.address, drawVu12);
        return drawVu12;
    }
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
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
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
        word(call, r[21].uw[0]) = 0x8003;
        r[21].ud[0] = sx(r[21].uw[0] + 0x4);
        word(call, r[21].uw[0]) = r[3].uw[0];
        r[21].ud[0] = sx(r[21].uw[0] + 0x4);
        word(call, r[21].uw[0]) = 0xe;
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
        r[2].ud[0] = 0 < sx(DC_FIELD(MgRenderInfo, drawMode, call.ram, r[19].uw[0])) ? 1 : 0;
        r[2].ud[0] = r[2].ud[0] ^ 0x1;
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = 0 < sx(DC_FIELD(MgRenderInfo, skyFlag, call.ram, r[19].uw[0])) ? 1 : 0;
            r[2].ud[0] = r[2].ud[0] ^ 0x1;
            if (r[2].ud[0] != 0)
            {
                r[4].ud[0] = 0 + 0x1;
            }
        }
        r[2].ud[0] = 0 < sx(DC_FIELD(MgRenderInfo, word324, call.ram, r[19].uw[0])) ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = 0 < sx(DC_FIELD(MgRenderInfo, drawMode, call.ram, r[19].uw[0])) ? 1 : 0;
            r[2].ud[0] = r[2].ud[0] ^ 0x1;
        }
        r[2].ud[0] = r[2].ud[0] & 0xff;
        r[3].ud[0] = sx(r[2].uw[0] << 5) | 0x40;
        r[2].ud[0] = r[4].ud[0] & 0xff;
        r[3].ud[0] = r[3].ud[0] | sx(r[2].uw[0] << 4);
        r[2].ud[0] = 0 < sx(DC_FIELD(MgRenderInfo, drawMode, call.ram, r[19].uw[0])) ? 1 : 0;
        r[2].ud[0] = (r[2].ud[0] ^ 0x1) & 0xff;
        r[3].ud[0] = sx(r[2].uw[0] << 3) | r[3].ud[0];
        r[2].ud[0] = (r[18].ud[0] ^ 0xf) < 0x1 ? 1 : 0;
        r[2].ud[0] = sx(r[2].uw[0] << 8) | r[3].ud[0];
        word(call, r[21].uw[0]) = r[2].uw[0];
        r[21].ud[0] = sx(r[21].uw[0] + 0x4);
        word(call, r[21].uw[0]) = 0;
        r[21].ud[0] = sx(r[21].uw[0] + 0x4);
        word(call, r[21].uw[0]) = 0x1b;
        r[21].ud[0] = sx(r[21].uw[0] + 0x4);
        word(call, r[21].uw[0]) = 0;
        r[21].ud[0] = sx(r[21].uw[0] + 0x4);
        r[3].ud[0] = DC_FIELD(MgRenderInfo, fogR, call.ram, r[19].uw[0]);
        r[2].ud[0] = DC_FIELD(MgRenderInfo, fogG, call.ram, r[19].uw[0]);
        r[3].ud[0] = r[3].ud[0] | sx(r[2].uw[0] << 8);
        r[2].ud[0] = DC_FIELD(MgRenderInfo, fogB, call.ram, r[19].uw[0]);
        r[3].ud[0] = r[3].ud[0] | sx(r[2].uw[0] << 16);
        word(call, r[21].uw[0]) = r[3].uw[0];
        r[21].ud[0] = sx(r[21].uw[0] + 0x4);
        word(call, r[21].uw[0]) = 0;
        r[21].ud[0] = sx(r[21].uw[0] + 0x4);
        word(call, r[21].uw[0]) = 0x3d;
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
        word(call, r[21].uw[0]) = r[18].uw[0] << 1;
        r[21].ud[0] = sx(r[21].uw[0] + 0x4);
        word(call, r[21].uw[0]) = DC_FIELD(MgRenderInfo, frameAttrM, call.ram, r[19].uw[0]);
        r[21].ud[0] = sx(r[21].uw[0] + 0x4);
        word(call, r[21].uw[0]) = DC_FIELD(MgRenderInfo, drawFlags, call.ram, r[19].uw[0]);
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
        r[2].ud[0] = sx(DC_FIELD(MgRenderInfo, drawMode, call.ram, r[19].uw[0]));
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
        DC_MEMBER(FVector, w, call.ram, call.sp() + 0x16c) = 0;
        DC_MEMBER(FVector, w, call.ram, call.sp() + 0x17c) = 0;
        DC_MEMBER(FVector, w, call.ram, call.sp() + 0x18c) = 0;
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
            word(call, r[21].uw[0]) = DC_FIELD(MgRenderInfo, fogOffset, call.ram, r[19].uw[0]);
            r[21].ud[0] = sx(r[21].uw[0] + 0x4);
            word(call, r[21].uw[0]) = DC_FIELD(MgRenderInfo, fogMax, call.ram, r[19].uw[0]);
            r[21].ud[0] = sx(r[21].uw[0] + 0x4);
            word(call, r[21].uw[0]) = DC_FIELD(MgRenderInfo, fogMin, call.ram, r[19].uw[0]);
            r[21].ud[0] = sx(r[21].uw[0] + 0x4);
            word(call, r[21].uw[0]) = DC_FIELD(MgRenderInfo, fogScale, call.ram, r[19].uw[0]);
            r[21].ud[0] = sx(r[21].uw[0] + 0x4);
            r[2].ud[0] = sx(DC_FIELD(MgRenderInfo, frameAttrM, call.ram, r[19].uw[0]));
            if (r[2].ud[0] != 0)
            {
                DC_MEMBER(FVector, x, call.ram, call.sp() + 0x1a0) = DC_FIELD(MgRenderInfo, eyeX, call.ram, r[19].uw[0]);
                DC_MEMBER(FVector, y, call.ram, call.sp() + 0x1a4) = DC_FIELD(MgRenderInfo, eyeY, call.ram, r[19].uw[0]);
                f[0] = DC_FIELD(MgRenderInfo, eyeZ, call.ram, r[19].uw[0]);
                DC_MEMBER(FVector, z, call.ram, call.sp() + 0x1a8) = f[0];
                r[2].ud[0] = 0x3f800000;
                DC_MEMBER(FVector, w, call.ram, call.sp() + 0x1ac) = r[2].uw[0];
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
            r[2].ud[0] = sx(DC_FIELD(MgRenderInfo, drawMode, call.ram, r[19].uw[0]));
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
            r[2].ud[0] = sx(DC_FIELD(MgRenderInfo, drawMode, call.ram, r[19].uw[0]));
            if (r[2].ud[0] == 0)
            {
                word(call, r[21].uw[0]) = 0x8000;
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
                word(call, r[21].uw[0]) = 0x8000;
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
            word(call, r[21].uw[0]) = 0x8001;
            r[21].ud[0] = sx(r[21].uw[0] + 0x4);
            r[2].ud[0] = 0x102e0000;
            r[2].ud[0] = r[2].ud[0] | 0x8000;
            word(call, r[21].uw[0]) = r[2].uw[0];
            r[21].ud[0] = sx(r[21].uw[0] + 0x4);
            word(call, r[21].uw[0]) = 0xe;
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
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[21].uw[0] - r[23].uw[0]) >> 2));
        r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 2) << 16);
        r[2].ud[0] = 0x6c000000;
        r[2].ud[0] = r[3].ud[0] | r[2].ud[0];
        word(call, r[30].uw[0]) = r[2].uw[0];
        r[2].ud[0] = sx(DC_FIELD(MgRenderInfo, drawMode, call.ram, r[19].uw[0]));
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
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[21].uw[0] - word(call, call.sp() + 0xbc)) >> 2));
        r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 2));
        r[2].ud[0] = sx(word(call, r[16].uw[0])) | r[3].ud[0];
        word(call, r[16].uw[0]) = r[2].uw[0];
        r[2].ud[0] = 0x30000000;
        r[2].ud[0] = sx(DC_FIELD(CVisualVu1, vuDataSize, call.ram, r[22].uw[0])) | r[2].ud[0];
        word(call, r[21].uw[0]) = r[2].uw[0];
        r[21].ud[0] = sx(r[21].uw[0] + 0x4);
        word(call, r[21].uw[0]) = DC_FIELD(CVisualVu1, vuData, call.ram, r[22].uw[0]);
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
        word(call, r[21].uw[0]) = 0x8001;
        r[21].ud[0] = sx(r[21].uw[0] + 0x4);
        word(call, r[21].uw[0]) = r[3].uw[0];
        r[21].ud[0] = sx(r[21].uw[0] + 0x4);
        word(call, r[21].uw[0]) = 0xe;
        r[21].ud[0] = sx(r[21].uw[0] + 0x4);
        word(call, r[21].uw[0]) = 0;
        r[21].ud[0] = sx(r[21].uw[0] + 0x4);
        word(call, r[21].uw[0]) = 1;
        r[21].ud[0] = sx(r[21].uw[0] + 0x4);
        word(call, r[21].uw[0]) = 0;
        r[21].ud[0] = sx(r[21].uw[0] + 0x4);
        word(call, r[21].uw[0]) = 0x1a;
        r[21].ud[0] = sx(r[21].uw[0] + 0x4);
        word(call, r[21].uw[0]) = 0;
        r[21].ud[0] = sx(r[21].uw[0] + 0x4);
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[21].uw[0] - word(call, call.sp() + 0xb8)) >> 2));
    L135928:
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0x230, saves);
    }
    DC_RESUMES(0x135000, 0x135080, 0x135090, 0x1350c4, 0x1350e0, 0x135444, 0x135458, 0x13546c, 0x135484, 0x135498,
               0x1354ac, 0x135608, 0x135618, 0x13562c, 0x13565c, 0x135670, 0x135700, 0x135714, 0x135728, 0x135828);
    DC_REPLACED(0x135000);
}
