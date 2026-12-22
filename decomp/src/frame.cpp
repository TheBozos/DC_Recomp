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

    DC_FUNCTION(0x127bf0, "QuatToMat__FPfPA4_f", void, QuatToMat, (Pointer<float> q, Pointer<float> m))
    {
        const Float w = q[0], x = q[1], y = q[2], z = q[3];
        const Float x2 = x + x, y2 = y + y, z2 = z + z;
        const Float xx = x * x2, xy = x * y2, xz = x * z2, yy = y * y2, yz = y * z2, zz = z * z2;
        const Float wx = w * x2, wy = w * y2, wz = w * z2;
        m[0] = float(1.0f - (yy + zz)), m[4] = float(xy - wz), m[8] = float(xz + wy), m[12] = 0.0f;
        m[1] = float(xy + wz), m[5] = float(1.0f - (xx + zz)), m[9] = float(yz - wx), m[13] = 0.0f;
        m[2] = float(xz - wy), m[6] = float(yz + wx), m[10] = float(1.0f - (xx + yy)), m[14] = 0.0f;
        m[3] = m[7] = m[11] = 0.0f, m[15] = 1.0f;
    }

    // void CFrame::SetTransMatrix(float *q): the local rotation from the quaternion q, its translation row kept.
    DC_FUNCTION(0x1285a0, "SetTransMatrix__6CFrameFPf", void, CFrame_SetTransMatrix2, (Pointer<CFrame> self, Address quaternion))
    {
        self->matrixValid = 0;
        const Vec4 translation = self->local.row[3];
        QuatToMat(quaternion, int(self.address + offsetof(CFrame, local)));
        self->local.row[3] = translation;
    }

    // void CFrame::SetPosition(float x, float y, float z), SetPosition(float *): a new position invalidates the
    // matrix; the same one does nothing (but `touched`).
    DC_FUNCTION(0x127e80, "SetPosition__6CFrameFfff", void, CFrame_SetPosition2, (Pointer<CFrame> self, Float x, Float y, Float z))
    {
        self->touched = 1;
        if (Float(self->position.x) == x && Float(self->position.y) == y && Float(self->position.z) == z)
            return;
        self->position.x = float(x);
        self->position.y = float(y);
        self->position.z = float(z);
        self->matrixValid = 0;
    }
    DC_FUNCTION(0x127ee0, "SetPosition__6CFrameFPf", void, CFrame_SetPosition, (Pointer<CFrame> self, Pointer<float> xyz))
    {
        self->touched = 1;
        if (Float(self->position.x) == xyz[0] && Float(self->position.y) == xyz[1] && Float(self->position.z) == xyz[2])
            return;
        self->position.x = xyz[0];
        self->position.y = xyz[1];
        self->position.z = xyz[2];
        self->matrixValid = 0;
    }

    // void CFrame::SetScale(float x, float y, float z), SetScale(float *): as SetPosition, without `touched`.
    DC_FUNCTION(0x127f50, "SetScale__6CFrameFfff", void, CFrame_SetScale2, (Pointer<CFrame> self, Float x, Float y, Float z))
    {
        if (Float(self->scale.x) == x && Float(self->scale.y) == y && Float(self->scale.z) == z)
            return;
        self->scale.x = float(x);
        self->scale.y = float(y);
        self->scale.z = float(z);
        self->matrixValid = 0;
    }
    DC_FUNCTION(0x127fb0, "SetScale__6CFrameFPf", void, CFrame_SetScale, (Pointer<CFrame> self, Pointer<float> xyz))
    {
        if (Float(self->scale.x) == xyz[0] && Float(self->scale.y) == xyz[1] && Float(self->scale.z) == xyz[2])
            return;
        self->scale.x = xyz[0];
        self->scale.y = xyz[1];
        self->scale.z = xyz[2];
        self->matrixValid = 0;
    }

    // void CFrame::GetRotation(float *out): the Euler angles (16 bytes, sceVu0CopyVector), or zeros.
    DC_FUNCTION(0x128e30, "GetRotation__6CFrameFPf", void, CFrame_GetRotation, (Pointer<CFrame> self, Pointer<float> out))
    {
        if (self->noRotation)
        {
            for (int i = 0; i < 4; ++i)
                out[i] = 0.0f;
        }
        else
        {
            sceVu0CopyVector(int(out.address), int(self.address + offsetof(CFrame, rotation)));
        }
    }

    // void CFrame::SetRotType(int type): bit 1 of the type also sets bit 0.
    DC_FUNCTION(0x128e80, "SetRotType__6CFrameFi", void, CFrame_SetRotType, (int self, int type))
    {
        uint32_t n = self;
        Pointer<CFrame>(n)->rotType = type;
        if (!(type & 2))
            return;
        Pointer<CFrame>(n)->rotType |= 1;
    }

    // void CFrame::GetWorldPosition(float *out, float *local): local (w set to 1) through the frame's world matrix
    // (GetLWMatrix, guest code, into a matrix on the stack; then sceVu0ApplyMatrix).
    DC_FUNCTION(0x128d60, "GetWorldPosition__6CFrameFPfPf", void, CFrame_GetWorldPosition, (Pointer<CFrame> self, Pointer<Vec4> out, Pointer<Vec4> local))
    {
        Local<Mat4> world;
        local->w = 1.0f;
        CFrame_GetLWMatrix(self, &world);
        sceVu0ApplyMatrix(int(out.address), int((&world).address), int(local.address));
    }

    // void CFrame::SetRotation(float x, float y, float z): Euler angles; a new rotation invalidates the matrix and
    // sets `changed` bit 0.
    DC_FUNCTION(0x128dc0, "SetRotation__6CFrameFfff", void, CFrame_SetRotation, (Pointer<CFrame> self, Float x, Float y, Float z))
    {
        self->touched = 1;
        self->noRotation = 0;
        self->unknown23c = 0;
        if (Float(self->rotation[0]) == x && Float(self->rotation[1]) == y && Float(self->rotation[2]) == z)
            return;
        self->rotation[0] = float(x);
        self->rotation[1] = float(y);
        self->rotation[2] = float(z);
        self->matrixValid = 0;
        self->rotType |= 1;
    }

    // float *CFrame::GetInverseMatrix(): the inverse of the frame's world matrix (GetLWMatrix, not decompiled, into
    // a matrix on the stack, then sceVu0InversMatrix), kept in the frame.
    DC_FUNCTION(0x128510, "GetInverseMatrix__6CFrameFv", int, CFrame_GetInverseMatrix, (Pointer<CFrame> self))
    {
        Local<Mat4> world;
        CFrame_GetLWMatrix(self, &world);
        const uint32_t inverse = self.address + offsetof(CFrame, inverse);
        sceVu0InversMatrix(int(inverse), int((&world).address));
        return int(inverse);
    }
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

    DC_FUNCTION(0x128700, "SearchFrame__6CFrameFPc", int, CFrame_SearchFrame, (Pointer<decomp::CFrame> self, Address name))
    {
        if (StrCmp(self.address + 0x118, name))
            return self.address;
        for (int child = self->child; turn(child != 0); child = Pointer<decomp::CFrame>(child)->brother)
            if (int found = CFrame_SearchFrame(Pointer<decomp::CFrame>(child), name))
                return found;
        return 0;
    }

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
    DC_FUNCTION(0x127ba0, "DevInit__Fv", void, DevInit, ())
    {
        Frame<0x30> frame;
        sceDmaReset(1);
        sceDmaGetEnv(frame + 0x10);
        *Pointer<uint16_t>(frame + 0x16) = 256;
        sceDmaPutEnv(frame + 0x10);
        sceGsResetPath();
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
    DC_FUNCTION(0x128920, "ScaleBoundBox__6CFrameFPf", void, CFrame_ScaleBoundBox, (Pointer<decomp::CFrame> self, Pointer<FVector> a1))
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
                return;
            loopTurned();
            int n6 = (i << 4) + self.address;
            Member(FVector, w, uint32_t(n6 + 60)) = Float(1.0f).bits;
            Pointer<FVector>(n6 + 48)->x = Pointer<FVector>(Pointer<ScaleBoundBoxFrame>(frame + 0)->corners[i & 1])->x;
            Member(FVector, y, uint32_t(n6 + 52)) = Pointer<FVector>(Pointer<ScaleBoundBoxFrame>(frame + 0)->corners[(i & 2) != 0])->y;
            Member(FVector, z, uint32_t(n6 + 56)) = Pointer<FVector>(Pointer<ScaleBoundBoxFrame>(frame + 0)->corners[(i & 4) != 0])->z;
            i++;
        }
    }

    // ShadowClipBox(float (*)[4], float (*)[4], float (*)[4], RenderInfo *): it calls ApplyMatrixN, VectorMaxMin,
    // VectorMax, VectorMin.
    DC_FUNCTION(0x129130, "ShadowClipBox__FPA4_fPA4_fPA4_fP10RenderInfo", int, ShadowClipBox, (int a0, int a1, int a2, int a3))
    {
        Frame<0x250> frame;
        R5900Context *ctx = g_machine.ctx;
        auto &vf = ctx->vu0_vf;
        auto &acc = ctx->vu0_acc;
        ApplyMatrixN(frame + 0x110, a2, a1, 8);
        int n = frame + 0x50;
        int n2 = a3 + 720;
        loadVector(vf[5], uint32_t(a2));
        loadVector(vf[1], uint32_t(n2));
        loadVector(vf[2], uint32_t(n2 + 16));
        loadVector(vf[3], uint32_t(n2 + 32));
        loadVector(vf[4], uint32_t(n2 + 48));
        vu0::mul(ctx, acc, vf[1], vu0::bc(vf[5], 0), 15);
        vu0::madd(ctx, acc, acc, vf[2], vu0::bc(vf[5], 1), 15);
        vu0::madd(ctx, acc, acc, vf[3], vu0::bc(vf[5], 2), 15);
        vu0::madd(ctx, vf[20], acc, vf[4], vu0::bc(vf[5], 3), 15);
        loadVector(vf[6], uint32_t(a2 + 16));
        loadVector(vf[7], uint32_t(a2 + 32));
        loadVector(vf[8], uint32_t(a2 + 48));
        vu0::mul(ctx, acc, vf[1], vu0::bc(vf[6], 0), 15);
        vu0::madd(ctx, acc, acc, vf[2], vu0::bc(vf[6], 1), 15);
        vu0::madd(ctx, acc, acc, vf[3], vu0::bc(vf[6], 2), 15);
        vu0::madd(ctx, vf[21], acc, vf[4], vu0::bc(vf[6], 3), 15);
        vu0::mul(ctx, acc, vf[1], vu0::bc(vf[7], 0), 15);
        vu0::madd(ctx, acc, acc, vf[2], vu0::bc(vf[7], 1), 15);
        vu0::madd(ctx, acc, acc, vf[3], vu0::bc(vf[7], 2), 15);
        vu0::madd(ctx, vf[22], acc, vf[4], vu0::bc(vf[7], 3), 15);
        vu0::mul(ctx, acc, vf[1], vu0::bc(vf[8], 0), 15);
        vu0::madd(ctx, acc, acc, vf[2], vu0::bc(vf[8], 1), 15);
        vu0::madd(ctx, acc, acc, vf[3], vu0::bc(vf[8], 2), 15);
        vu0::madd(ctx, vf[23], acc, vf[4], vu0::bc(vf[8], 3), 15);
        storeVector(vf[20], uint32_t(n));
        storeVector(vf[21], uint32_t(n + 16));
        storeVector(vf[22], uint32_t(n + 32));
        storeVector(vf[23], uint32_t(n + 48));
        ApplyMatrixN(frame + 0x90, n, a1, 8);
        VectorMaxMin3(frame + 0x1d0, frame + 0x210, frame + 0x110, frame + 0x120, frame + 0x130, frame + 0x140);
        VectorMaxMin3(frame + 0x1e0, frame + 0x220, frame + 0x150, frame + 0x160, frame + 0x170, frame + 0x180);
        VectorMaxMin3(frame + 0x1f0, frame + 0x230, frame + 0x90, frame + 0xa0, frame + 0xb0, frame + 0xc0);
        VectorMaxMin3(frame + 0x200, frame + 0x240, frame + 0xd0, frame + 0xe0, frame + 0xf0, frame + 0x100);
        VectorMax3(frame + 0x190, frame + 0x1d0, frame + 0x1e0, frame + 0x1f0, frame + 0x200);
        VectorMin2(frame + 0x1a0, frame + 0x210, frame + 0x220, frame + 0x230, frame + 0x240);
        int i = 0;
        for (;;)
        {
            int n3 = i < 8;
            if (!n3)
            {
                ApplyMatrixN(a0, a3 + 16, frame + 0x110, 8);
                return n3;
            }
            loopTurned();
            int n4 = (i << 4) + (frame + 0);
            *Pointer<uint32_t>(n4 + 284) = 0x3f800000;
            *Pointer<uint32_t>(n4 + 272) = *Pointer<uint32_t>(((i & 1) << 4) + (frame + 0) + 400);
            *Pointer<uint32_t>(n4 + 276) = *Pointer<uint32_t>((((i & 2) != 0) << 4) + (frame + 0) + 404);
            *Pointer<uint32_t>(n4 + 280) = *Pointer<uint32_t>((((i & 4) != 0) << 4) + (frame + 0) + 408);
            i++;
        }
    }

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
    DC_FUNCTION(0x128020, "GetFrameNum__6CFrameFv", int, CFrame_GetFrameNum, (Pointer<decomp::CFrame> self))
    {
        int i = 1;
        Pointer<decomp::CFrame> child(self->child);
        for (;;)
        {
            if (!child)
                return i;
            loopTurned();
            i += CFrame_GetFrameNum(child);
            child = Pointer<decomp::CFrame>(child->brother);
        }
    }

    // CFrame::SetBrother(CFrame *): it calls CFrame::SetBrother.
    DC_FUNCTION(0x1280d0, "SetBrother__6CFrameFP6CFrame", void, CFrame_SetBrother, (Pointer<decomp::CFrame> self, int a1))
    {
        if (!a1)
            return;
        int brother = self->brother;
        if (brother)
        {
            CFrame_SetBrother(brother, a1);
            return;
        }
        self->brother = a1;
        Pointer<decomp::CFrame>(self->brother)->word140 = self.address;
    }

    // CFrame::GetLWMatrix(float (*)[4]): it calls sceVu0CopyMatrix, sceVu0CopyVector, sceVu0RotMatrixX,
    // sceVu0RotMatrixY, sceVu0RotMatrixZ, sceVu0AddVector, CFrame::GetLWMatrix.
    DC_FUNCTION(0x1281b0, "GetLWMatrix__6CFrameFPA4_f", int, CFrame_GetLWMatrix, (Pointer<decomp::CFrame> self, int a1))
    {
        Frame<0xc0> frame;
        R5900Context *ctx = g_machine.ctx;
        auto &vf = ctx->vu0_vf;
        auto &acc = ctx->vu0_acc;
        if (self->isReference)
            self->matrixValid = 0;
        int matrixValid = self->matrixValid;
        if (matrixValid)
        {
            Pointer<decomp::CFrame> parent(self->parent);
            if (!parent)
            {
                sceVu0CopyMatrix(a1, self.address + 336);
                return matrixValid;
            }
            while (turn(parent))
            {
                int matrixValid2 = parent->matrixValid;
                if (!matrixValid2)
                    break;
                parent = Pointer<decomp::CFrame>(parent->parent);
                if (!parent)
                {
                    sceVu0CopyMatrix(a1, self.address + 336);
                    return matrixValid2;
                }
            }
        }
        Pointer<decomp::CFrame> child(self->child);
        if (child)
        {
            child->matrixValid = 0;
            Pointer<decomp::CFrame> child2(self->child);
            if (child2->brother)
            {
                while (turn(child2->brother))
                {
                    Pointer<decomp::CFrame>(child2->brother)->matrixValid = 0;
                    child2 = Pointer<decomp::CFrame>(child2->brother);
                }
            }
        }
        int touched = self->touched;
        if (touched)
        {
            int n = frame + 0x70;
            int n2 = self.address + 464;
            loadVector(vf[10], uint32_t(self.address + 528));
            loadVector(vf[1], uint32_t(n2));
            loadVector(vf[2], uint32_t(n2 + 16));
            loadVector(vf[3], uint32_t(n2 + 32));
            loadVector(vf[4], uint32_t(n2 + 48));
            vu0::mul(ctx, vf[1], vf[1], vu0::bc(vf[10], 0), 15);
            vu0::mul(ctx, vf[2], vf[2], vu0::bc(vf[10], 1), 15);
            vu0::mul(ctx, vf[3], vf[3], vu0::bc(vf[10], 2), 15);
            vu0::mul(ctx, vf[4], vf[4], vu0::bc(vf[0], 3), 15);
            storeVector(vf[1], uint32_t(n));
            storeVector(vf[2], uint32_t(n + 16));
            storeVector(vf[3], uint32_t(n + 32));
            storeVector(vf[4], uint32_t(n + 48));
            if (self->rotType & 2)
            {
                sceVu0CopyVector(frame + 0xb0, frame + 0xa0);
                Member(FMatrix, m32, frame + 0xa8) = 0;
                Member(FMatrix, m31, frame + 0xa4) = 0;
                Member(FMatrix, m30, frame + 0xa0) = 0;
            }
            if (self->rotType & 1)
            {
                Float rotX = asFloat(self->rotX);
                if (0.0f != rotX)
                {
                    int n3 = frame + 0x70;
                    sceVu0RotMatrixX(n3, n3, rotX);
                }
                Float rotY = asFloat(self->rotY);
                if (0.0f != rotY)
                {
                    int n4 = frame + 0x70;
                    sceVu0RotMatrixY(n4, n4, rotY);
                }
                Float rotZ = asFloat(self->rotZ);
                if (0.0f != rotZ)
                {
                    int n5 = frame + 0x70;
                    sceVu0RotMatrixZ(n5, n5, rotZ);
                }
            }
            touched = self->rotType & 2;
            if (touched)
                sceVu0AddVector(frame + 0xa0, frame + 0xb0, self.address + 544);
            else
            {
                int n6 = frame + 0xa0;
                sceVu0AddVector(n6, n6, self.address + 544);
            }
        }
        else
            sceVu0CopyMatrix(frame + 0x70, self.address + 464);
        Pointer<decomp::CFrame> parent2(self->parent);
        if (!parent2)
        {
            sceVu0CopyMatrix(self.address + 336, frame + 0x70);
            sceVu0CopyMatrix(a1, self.address + 336);
            self->matrixValid = 1;
            return touched;
        }
        if (parent2->attr.billboard)
            sceVu0CopyMatrix(frame + 0x30, parent2.address + 336);
        else
            CFrame_GetLWMatrix(parent2, frame + 0x30);
        int n7 = self.address + 336;
        int n8 = frame + 0x30;
        int n9 = frame + 0x70;
        loadVector(vf[5], uint32_t(n9));
        loadVector(vf[1], uint32_t(n8));
        loadVector(vf[2], uint32_t(n8 + 16));
        loadVector(vf[3], uint32_t(n8 + 32));
        loadVector(vf[4], uint32_t(n8 + 48));
        vu0::mul(ctx, acc, vf[1], vu0::bc(vf[5], 0), 15);
        vu0::madd(ctx, acc, acc, vf[2], vu0::bc(vf[5], 1), 15);
        vu0::madd(ctx, acc, acc, vf[3], vu0::bc(vf[5], 2), 15);
        vu0::madd(ctx, vf[20], acc, vf[4], vu0::bc(vf[5], 3), 15);
        loadVector(vf[6], uint32_t(n9 + 16));
        loadVector(vf[7], uint32_t(n9 + 32));
        loadVector(vf[8], uint32_t(n9 + 48));
        vu0::mul(ctx, acc, vf[1], vu0::bc(vf[6], 0), 15);
        vu0::madd(ctx, acc, acc, vf[2], vu0::bc(vf[6], 1), 15);
        vu0::madd(ctx, acc, acc, vf[3], vu0::bc(vf[6], 2), 15);
        vu0::madd(ctx, vf[21], acc, vf[4], vu0::bc(vf[6], 3), 15);
        vu0::mul(ctx, acc, vf[1], vu0::bc(vf[7], 0), 15);
        vu0::madd(ctx, acc, acc, vf[2], vu0::bc(vf[7], 1), 15);
        vu0::madd(ctx, acc, acc, vf[3], vu0::bc(vf[7], 2), 15);
        vu0::madd(ctx, vf[22], acc, vf[4], vu0::bc(vf[7], 3), 15);
        vu0::mul(ctx, acc, vf[1], vu0::bc(vf[8], 0), 15);
        vu0::madd(ctx, acc, acc, vf[2], vu0::bc(vf[8], 1), 15);
        vu0::madd(ctx, acc, acc, vf[3], vu0::bc(vf[8], 2), 15);
        vu0::madd(ctx, vf[23], acc, vf[4], vu0::bc(vf[8], 3), 15);
        storeVector(vf[20], uint32_t(n7));
        storeVector(vf[21], uint32_t(n7 + 16));
        storeVector(vf[22], uint32_t(n7 + 32));
        storeVector(vf[23], uint32_t(n7 + 48));
        sceVu0CopyMatrix(a1, n7);
        self->matrixValid = 1;
        return n9;
    }

    // CFrame::GetBoundBox(CBoxVu0 *, int): it calls sceVu0CopyVector, sceVu0ApplyMatrix, VectorMaxMin,
    // CFrame::GetBoundBox.
    DC_FUNCTION(0x128790, "GetBoundBox__6CFrameFP7CBoxVu0i", void, CFrame_GetBoundBox, (Pointer<decomp::CFrame> self, int a1, int a2))
    {
        Frame<0xa0> frame;
        Pointer<FVector>(frame + 0x50)->x = self->boxBX;
        Member(FVector, y, frame + 0x54) = self->boxBY;
        Member(FVector, z, frame + 0x58) = self->boxBZ;
        Member(FVector, w, frame + 0x5c) = Float(1.0f).bits;
        Pointer<FVector>(frame + 0x60)->x = self->boxAX;
        Member(FVector, y, frame + 0x64) = self->boxAY;
        Member(FVector, z, frame + 0x68) = self->boxAZ;
        Member(FVector, w, frame + 0x6c) = Float(1.0f).bits;
        if (!self->parent)
        {
            sceVu0CopyVector(a1 + 16, frame + 0x50);
            sceVu0CopyVector(a1, frame + 0x60);
        }
        else
        {
            sceVu0ApplyMatrix(a1, self.address + 464, self.address + 48);
            sceVu0CopyVector(a1 + 16, a1);
            for (int i = 1; turn(i < 8); i++)
            {
                sceVu0ApplyMatrix(frame + 0x70, self.address + 464, self.address + (i << 4) + 48);
                int n = a1 + 16;
                VectorMaxMin2(a1, n, frame + 0x70, a1, n);
            }
        }
        if (a2)
        {
            for (Pointer<decomp::CFrame> child(self->child); turn(child); child = Pointer<decomp::CFrame>(child->brother))
            {
                CFrame_GetBoundBox(child, frame + 0x80, 1);
                int n2 = a1 + 16;
                VectorMaxMin3(a1, n2, a1, n2, frame + 0x80, frame + 0x90);
            }
        }
    }

    // CFrame::SetAttr(CFrameAttr &, int, int): it calls CFrame::SetAttr.
    DC_FUNCTION(0x128b50, "SetAttr__6CFrameFR10CFrameAttrii", void, CFrame_SetAttr, (Pointer<decomp::CFrame> self, Pointer<FrameAttributes> a1, int a2, int a3))
    {
        if (!a3)
        {
            int i = self.address + 176;
            int i2 = 3;
            int i3 = a1.address;
            do
            {
                Quad quad = *Pointer<Quad>(i3);
                Quad quad2 = *Pointer<Quad>(i3 + 16);
                i3 += 32;
                i2--;
                *Pointer<Quad>(i) = quad;
                *Pointer<Quad>(i + 16) = quad2;
                i += 32;
            } while (turn(i2 > 0));
        }
        else
        {
            if (a3 & 1)
                self->attr.drawFlags = a1->drawFlags;
            if (a3 & 2)
                self->attr.attrFloat = a1->attrFloat;
            if (a3 & 4)
                self->attr.scissor = a1->scissor;
            if (a3 & 8)
                self->attr.byte09 = a1->byte09;
            if (a3 & 16)
                self->attr.visualDirty = a1->visualDirty;
            if (a3 & 32)
                self->attr.renderBit = a1->renderBit;
            if (a3 & 64)
                self->attr.renderByte = a1->renderByte;
            if (a3 & 128)
                self->attr.byte0D = a1->byte0D;
            if (a3 & 256)
                self->attr.word10 = a1->word10;
            if (a3 & 512)
                self->attr.ownLight = a1->ownLight;
            if (a3 & 1024)
                *Pointer<Quad>(self.address + 208) = *Pointer<Quad>(a1.address + 32);
            if (a3 & 2048)
                self->attr.alphaRef = a1->alphaRef;
            if (a3 & 4096)
                self->attr.zWrite = a1->zWrite;
            if (a3 & 8192)
                self->attr.renderAttr = a1->renderAttr;
            if (a3 & 16384)
                self->attr.billboard = a1->billboard;
            if (a3 & 32768)
                self->attr.blend = a1->blend;
            if (a3 & 0x10000)
                self->attr.zAlways = a1->zAlways;
        }
        if (a2)
        {
            for (Pointer<decomp::CFrame> child(self->child); turn(child); child = Pointer<decomp::CFrame>(child->brother))
                CFrame_SetAttr(child, a1, 1, a3);
        }
    }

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
    DC_FUNCTION(0x128f00, "ShadowMatrix__FPA4_fPA4_fPfPf", void, ShadowMatrix, (Pointer<FMatrix> a0, Pointer<FMatrix> a1, int a2, int a3))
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
        int used2 = self->used;
        if (used2 < 1690000)
            return;
        printf(int(0x298dd0), used2, 1690000);
        do
        {
        } while (turn(true));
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
            if (!a1 || !*Pointer<uint8_t>(a1) || !strcmp(i, a1))
                SetTextureInfo(a0, i, a2 + *Pointer<uint32_t>(i + 32));
            i2++;
            i += 48;
        }
    }

    // CFrameVu1::__as(CFrameVu1 &): it calls CFrame::__as.
    DC_FUNCTION(0x12a2b0, "__as__9CFrameVu1FR9CFrameVu1", void, CFrameVu1_assign, (Pointer<CFrameVu1> self, Pointer<CFrameVu1> a1))
    {
        CFrame_assign(self, a1);
        self->visual = a1->visual;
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
    DC_FUNCTION(0x128eb0, "__as__6CFrameFR6CFrame", void, CFrame_assign, (Pointer<decomp::CFrame> self, int a1))
    {
        memcpy(self.address, a1, 608);
        self->brother = 0;
        self->child = 0;
        self->parent = 0;
        self->matrixValid = 0;
        self->noRotation = 0;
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
    DC_FUNCTION(0x134b60, "__ct__7CVisualFv", void, CVisual_construct, (Pointer<CVisual> self))
    {
        self->vtable = 0x2a1168;
        callAt<void>(Pointer<CVisualVtbl>(self->vtable)->initialize, int(self.address));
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
    DC_FUNCTION(0x135000, "DrawVu1__10CVisualVu1FPUiPA4_fP10RenderInfo11VU1_PROGRAMP1ii", int, CVisualVu1_DrawVu12, (Pointer<CVisualVu1> self, int a1, int a2, Pointer<MgRenderInfo> a3, int a4, int a5, int a6, int a7))
    {
        Frame<0x230> frame;
        R5900Context *ctx = g_machine.ctx;
        auto &vf = ctx->vu0_vf;
        if (!self->vuData || !self->vuDataSize)
            return 0;
        sceVu0CopyVector(frame + 0xc0, a3.address + 688);
        sceVu0CopyVector(frame + 0xd0, a3.address + 704);
        if (a4 != 6 && a4 != 4 && a4)
            MulMatrix(frame + 0x120, a3.address + 16, a2);
        else
            MulMatrix(frame + 0x120, a3.address + 208, a2);
        uint32_t n = a1;
        *Pointer<uint32_t>(a1) = 0x10000000;
        int n2 = a1 + 4;
        *Pointer<uint32_t>(n2) = 0;
        int n3 = n2 + 4;
        *Pointer<uint32_t>(n3) = 0;
        int n4 = n3 + 4;
        *Pointer<uint32_t>(n4) = 0;
        int n5 = n4 + 4;
        uint32_t n6 = n5;
        *Pointer<uint32_t>(n5) = 0;
        int n7 = n5 + 4;
        *Pointer<uint32_t>(n7) = 0;
        int n8 = n7 + 4;
        *Pointer<uint32_t>(n8) = 0;
        int n9 = n8 + 4;
        *Pointer<uint32_t>(n9) = 0x50000004;
        int n10 = n9 + 4;
        *Pointer<uint32_t>(n10) = 32771;
        int n11 = n10 + 4;
        *Pointer<uint32_t>(n11) = 0x10000000;
        int n12 = n11 + 4;
        *Pointer<uint32_t>(n12) = 14;
        int n13 = n12 + 4;
        *Pointer<uint32_t>(n13) = 0;
        int n14 = n13 + 4;
        *Pointer<uint32_t>(n14) = 0;
        int n15 = n14 + 4;
        *Pointer<uint32_t>(n15) = 0;
        int n16 = n15 + 4;
        *Pointer<uint32_t>(n16) = 26;
        int n17 = n16 + 4;
        *Pointer<uint32_t>(n17) = 0;
        int n18 = n17 + 4;
        int n19 = 0;
        if (a3->drawMode != 0 ^ 1 && a3->skyFlag != 0 ^ 1)
            n19 = 1;
        int n20 = a3->word324 != 0;
        if (n20)
            n20 = a3->drawMode != 0 ^ 1;
        *Pointer<uint32_t>(n18) = ((uint32_t(a4 ^ 15) < 1) << 8) | ((((a3->drawMode != 0 ^ 1) & 255) << 3) | (((n20 & 255) << 5) | 64 | ((n19 & 255) << 4)));
        int n21 = n18 + 4;
        *Pointer<uint32_t>(n21) = 0;
        int n22 = n21 + 4;
        *Pointer<uint32_t>(n22) = 27;
        int n23 = n22 + 4;
        *Pointer<uint32_t>(n23) = 0;
        int n24 = n23 + 4;
        *Pointer<uint32_t>(n24) = a3->fogR | (a3->fogG << 8) | (a3->fogB << 16);
        int n25 = n24 + 4;
        *Pointer<uint32_t>(n25) = 0;
        int n26 = n25 + 4;
        *Pointer<uint32_t>(n26) = 61;
        int n27 = n26 + 4;
        *Pointer<uint32_t>(n27) = 0;
        int n28 = n27 + 4;
        *Pointer<uint32_t>(n28) = 0;
        int n29 = n28 + 4;
        *Pointer<uint32_t>(n29) = 0x300003c;
        int n30 = n29 + 4;
        *Pointer<uint32_t>(n30) = 0x20000aa;
        int n31 = n30 + 4;
        int n32 = n31 + 4;
        *Pointer<uint32_t>(n32) = a4 << 1;
        int n33 = n32 + 4;
        *Pointer<uint32_t>(n33) = a3->frameAttrM;
        int n34 = n33 + 4;
        *Pointer<uint32_t>(n34) = a3->drawFlags;
        int n35 = n34 + 4;
        *Pointer<uint32_t>(n35) = 0;
        int n36 = n35 + 4;
        *Pointer<Quad>(n36) = *Pointer<Quad>(frame + 0x120);
        int n37 = n36 + 16;
        *Pointer<Quad>(n37) = *Pointer<Quad>(frame + 0x130);
        int n38 = n37 + 16;
        *Pointer<Quad>(n38) = *Pointer<Quad>(frame + 0x140);
        int n39 = n38 + 16;
        *Pointer<Quad>(n39) = *Pointer<Quad>(frame + 0x150);
        int n40 = n39 + 16;
        loadVector(vf[4], uint32_t(a2));
        vu0::mul(ctx, vf[4], vf[4], vf[4], 14);
        vu0::mr32(vf[5], vf[4], 12);
        vu0::mr32(vf[6], vf[5], 8);
        vu0::add(ctx, vf[7], vf[4], vf[5], 8);
        vu0::add(ctx, vf[5], vf[6], vf[7], 8);
        ctx->vu0_q_bits = vu0::rsqrt(ctx, vf[0].u[3], vf[5].u[0]);
        Float f = Float::raw(vu0::readControl(ctx, g_machine.rt, 22));
        loadVector(vf[4], uint32_t(a2 + 16));
        vu0::mul(ctx, vf[4], vf[4], vf[4], 14);
        vu0::mr32(vf[5], vf[4], 12);
        vu0::mr32(vf[6], vf[5], 8);
        vu0::add(ctx, vf[7], vf[4], vf[5], 8);
        vu0::add(ctx, vf[5], vf[6], vf[7], 8);
        ctx->vu0_q_bits = vu0::rsqrt(ctx, vf[0].u[3], vf[5].u[0]);
        Float f2 = Float::raw(vu0::readControl(ctx, g_machine.rt, 22));
        loadVector(vf[4], uint32_t(a2 + 32));
        vu0::mul(ctx, vf[4], vf[4], vf[4], 14);
        vu0::mr32(vf[5], vf[4], 12);
        vu0::mr32(vf[6], vf[5], 8);
        vu0::add(ctx, vf[7], vf[4], vf[5], 8);
        vu0::add(ctx, vf[5], vf[6], vf[7], 8);
        ctx->vu0_q_bits = vu0::rsqrt(ctx, vf[0].u[3], vf[5].u[0]);
        Float f3 = Float::raw(vu0::readControl(ctx, g_machine.rt, 22));
        if (a3->drawMode)
        {
            sceVu0ScaleVector(frame + 0x160, a2, f * f);
            sceVu0ScaleVector(frame + 0x170, a2 + 16, f2 * f2);
            sceVu0ScaleVector(frame + 0x180, a2 + 32, f3 * f3);
        }
        else
        {
            sceVu0ScaleVector(frame + 0x160, a2, f);
            sceVu0ScaleVector(frame + 0x170, a2 + 16, f2);
            sceVu0ScaleVector(frame + 0x180, a2 + 32, f3);
        }
        Member(FVector, w, frame + 0x16c) = 0;
        Member(FVector, w, frame + 0x17c) = 0;
        Member(FVector, w, frame + 0x18c) = 0;
        *Pointer<Quad>(n40) = *Pointer<Quad>(frame + 0x160);
        int n41 = n40 + 16;
        *Pointer<Quad>(n41) = *Pointer<Quad>(frame + 0x170);
        int n42 = n41 + 16;
        *Pointer<Quad>(n42) = *Pointer<Quad>(frame + 0x180);
        int n43 = n42 + 16;
        *Pointer<Quad>(n43) = *Pointer<Quad>(frame + 0x190);
        int i = n43 + 16;
        if (!a7)
        {
            *Pointer<Quad>(i) = *Pointer<Quad>(a3.address + 272);
            int n44 = i + 16;
            *Pointer<Quad>(n44) = *Pointer<Quad>(a3.address + 288);
            int n45 = n44 + 16;
            *Pointer<Quad>(n45) = *Pointer<Quad>(a3.address + 304);
            int n46 = n45 + 16;
            *Pointer<Quad>(n46) = *Pointer<Quad>(a3.address + 320);
            int n47 = n46 + 16;
            *Pointer<Quad>(n47) = *Pointer<Quad>(a3.address + 336);
            int n48 = n47 + 16;
            *Pointer<Quad>(n48) = *Pointer<Quad>(a3.address + 352);
            int n49 = n48 + 16;
            *Pointer<Quad>(n49) = *Pointer<Quad>(a3.address + 368);
            int n50 = n49 + 16;
            *Pointer<Quad>(n50) = *Pointer<Quad>(a3.address + 384);
            int n51 = n50 + 16;
            *Pointer<Quad>(n51) = *Pointer<Quad>(a3.address + 400);
            int n52 = n51 + 16;
            *Pointer<Quad>(n52) = *Pointer<Quad>(a3.address + 416);
            int n53 = n52 + 16;
            *Pointer<Quad>(n53) = *Pointer<Quad>(a3.address + 432);
            int n54 = n53 + 16;
            *Pointer<Quad>(n54) = *Pointer<Quad>(a3.address + 528);
            int n55 = n54 + 16;
            *Pointer<Quad>(n55) = *Pointer<Quad>(a3.address + 544);
            int n56 = n55 + 16;
            *Pointer<uint32_t>(n56) = a3->fogOffset;
            int n57 = n56 + 4;
            *Pointer<uint32_t>(n57) = a3->fogMax;
            int n58 = n57 + 4;
            *Pointer<uint32_t>(n58) = a3->fogMin;
            int n59 = n58 + 4;
            *Pointer<uint32_t>(n59) = a3->fogScale;
            int n60 = n59 + 4;
            int n63;
            if (a3->frameAttrM)
            {
                Pointer<FVector>(frame + 0x1a0)->x = a3->eyeX;
                Member(FVector, y, frame + 0x1a4) = a3->eyeY;
                Member(FVector, z, frame + 0x1a8) = a3->eyeZ;
                Member(FVector, w, frame + 0x1ac) = Float(1.0f).bits;
                sceVu0CopyMatrix(frame + 0x1b0, a2);
                int n61 = frame + 0x1b0;
                sceVu0InversMatrix(n61, n61);
                int n62 = frame + 0x1a0;
                sceVu0ApplyMatrix(n62, frame + 0x1b0, n62);
                *Pointer<Quad>(n60) = *Pointer<Quad>(frame + 0x1a0);
                n63 = n60 + 16;
            }
            else
                n63 = n60 + 16;
            MulMatrix(frame + 0x1f0, a3.address + 560, a3.address + 16);
            int n64 = frame + 0x1f0;
            MulMatrix(n64, n64, a2);
            *Pointer<Quad>(n63) = *Pointer<Quad>(frame + 0x1f0);
            int n65 = n63 + 16;
            *Pointer<Quad>(n65) = *Pointer<Quad>(frame + 0x200);
            int n66 = n65 + 16;
            *Pointer<Quad>(n66) = *Pointer<Quad>(frame + 0x210);
            int n67 = n66 + 16;
            *Pointer<Quad>(n67) = *Pointer<Quad>(frame + 0x220);
            int n68 = n67 + 16;
            *Pointer<Quad>(n68) = *Pointer<Quad>(a3.address + 624);
            int n69 = n68 + 16;
            *Pointer<Quad>(n69) = *Pointer<Quad>(a3.address + 640);
            int n70 = n69 + 16;
            *Pointer<Quad>(n70) = *Pointer<Quad>(a3.address + 656);
            int n71 = n70 + 16;
            *Pointer<Quad>(n71) = *Pointer<Quad>(a3.address + 672);
            int n72 = n71 + 16;
            if (a3->drawMode)
            {
                MulMatrix(frame + 0xe0, a3.address + 720, a2);
                int n73 = frame + 0xe0;
                MulMatrix(n73, a3.address + 16, n73);
                int n74 = frame + 0xe0;
                MulMatrix(n74, a3.address + 560, n74);
            }
            int n78;
            if (!a3->drawMode)
            {
                *Pointer<uint32_t>(n72) = 32768;
                int n75 = n72 + 4;
                *Pointer<uint32_t>(n75) = 0x302ec000;
                int n76 = n75 + 4;
                *Pointer<uint32_t>(n76) = 1042;
                int n77 = n76 + 4;
                *Pointer<uint32_t>(n77) = 0;
                n78 = n77 + 4;
            }
            else
            {
                *Pointer<uint32_t>(n72) = 32768;
                int n79 = n72 + 4;
                *Pointer<uint32_t>(n79) = 0x3022c000;
                int n80 = n79 + 4;
                *Pointer<uint32_t>(n80) = 1042;
                int n81 = n80 + 4;
                *Pointer<uint32_t>(n81) = 0;
                n78 = n81 + 4;
            }
            *Pointer<uint32_t>(n78) = 32769;
            int n82 = n78 + 4;
            *Pointer<uint32_t>(n82) = 0x102e8000;
            int n83 = n82 + 4;
            *Pointer<uint32_t>(n83) = 14;
            int n84 = n83 + 4;
            *Pointer<uint32_t>(n84) = 0;
            int n85 = n84 + 4;
            *Pointer<uint32_t>(n85) = 0;
            int n86 = n85 + 4;
            *Pointer<uint32_t>(n86) = 0;
            int n87 = n86 + 4;
            *Pointer<uint32_t>(n87) = 63;
            int n88 = n87 + 4;
            *Pointer<uint32_t>(n88) = 0;
            i = n88 + 4;
        }
        *Pointer<uint32_t>(n31) = (((i - n32) >> 2 >> 2) << 16) | 0x6c000000;
        if (a3->drawMode)
            i += SetShadowData(i, frame + 0xe0) << 2;
        *Pointer<uint32_t>(a1) |= (int(i - n6)) >> 2 >> 2;
        *Pointer<uint32_t>(i) = self->vuDataSize | 0x30000000;
        int n89 = i + 4;
        *Pointer<uint32_t>(n89) = self->vuData;
        int n90 = n89 + 4;
        *Pointer<uint32_t>(n90) = 0;
        int n91 = n90 + 4;
        *Pointer<uint32_t>(n91) = 0;
        int n92 = n91 + 4;
        *Pointer<uint32_t>(n92) = 0x10000003;
        int n93 = n92 + 4;
        *Pointer<uint32_t>(n93) = 0;
        int n94 = n93 + 4;
        *Pointer<uint32_t>(n94) = 0;
        int n95 = n94 + 4;
        *Pointer<uint32_t>(n95) = 0;
        int n96 = n95 + 4;
        *Pointer<uint32_t>(n96) = 0;
        int n97 = n96 + 4;
        *Pointer<uint32_t>(n97) = 0;
        int n98 = n97 + 4;
        *Pointer<uint32_t>(n98) = 0;
        int n99 = n98 + 4;
        *Pointer<uint32_t>(n99) = 0x50000002;
        int n100 = n99 + 4;
        *Pointer<uint32_t>(n100) = 32769;
        int n101 = n100 + 4;
        *Pointer<uint32_t>(n101) = 0x10000000;
        int n102 = n101 + 4;
        *Pointer<uint32_t>(n102) = 14;
        int n103 = n102 + 4;
        *Pointer<uint32_t>(n103) = 0;
        int n104 = n103 + 4;
        *Pointer<uint32_t>(n104) = 1;
        int n105 = n104 + 4;
        *Pointer<uint32_t>(n105) = 0;
        int n106 = n105 + 4;
        *Pointer<uint32_t>(n106) = 26;
        int n107 = n106 + 4;
        *Pointer<uint32_t>(n107) = 0;
        return (int(n107 + 4 - n)) >> 2;
    }
    DC_REPLACED(0x135000);
}
