// CFrame: a node of a model's hierarchy (its local transform, its world matrix; methods at 0x127bf0.. in
// SCUS_971.11), and the quaternion to matrix conversion it uses.
#include "strings.h"
#include "vector.h"

#include "dc/decomp/ps2float.h"
#include "dc/decomp/functions.h"
#include "dc/decomp/globals.h"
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
    DC_FUNCTION(0x128e80, "SetRotType__6CFrameFi", void, CFrame_SetRotType, (Pointer<CFrame> self, int type))
    {
        self->rotType = type;
        if (!(type & 2))
            return;
        self->rotType |= 1;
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

    DC_FUNCTION(0x128700, "SearchFrame__6CFrameFPc", int, CFrame_SearchFrame, (Pointer<decomp::CFrame> self, Address name))
    {
        if (StrCmp(self.address + 0x118, name))
            return self.address;
        for (Pointer<decomp::CFrame> child = self->child; turn(bool(child)); child = child->brother)
            if (int found = CFrame_SearchFrame(child, name))
                return found;
        return 0;
    }

    // void CFrameAttr::Initialize(): the defaults.
    DC_FUNCTION(0x127cc0, "Initialize__10CFrameAttrFv", void, CFrameAttr_Initialize, (int self))
    {
        *Pointer<uint32_t>(self + 4) = 0;
        *Pointer<uint8_t>(self + 12) = 0;
        *Pointer<uint8_t>(self + 9) = 0;
        *Pointer<uint8_t>(self + 10) = 0;
        *Pointer<uint8_t>(self + 8) = 0;
        *Pointer<uint8_t>(self + 11) = 0;
        *Pointer<uint8_t>(self + 13) = 0;
        *Pointer<uint32_t>(self + 16) = 0;
        *Pointer<uint8_t>(self + 20) = 0;
        *Pointer<uint32_t>(self + 44) = 0x43000000;
        *Pointer<uint32_t>(self + 40) = 0x43000000;
        *Pointer<uint32_t>(self + 36) = 0x43000000;
        *Pointer<uint32_t>(self + 32) = 0x43000000;
        *Pointer<uint16_t>(self + 80) = 65535;
        *Pointer<uint16_t>(self) = 1;
        *Pointer<uint8_t>(self + 84) = 1;
        *Pointer<uint8_t>(self + 85) = 0;
        *Pointer<uint16_t>(self + 86) = 0;
        *Pointer<uint16_t>(self + 88) = 0;
        *Pointer<uint16_t>(self + 82) = 0;
        *Pointer<uint8_t>(self + 48) = 1;
        *Pointer<uint8_t>(self + 49) = 0;
        *Pointer<uint32_t>(self + 76) = 0;
        *Pointer<uint32_t>(self + 72) = 0;
        *Pointer<uint32_t>(self + 64) = 0;
        *Pointer<uint32_t>(self + 68) = 0x3f800000;
    }

    // CFrameVu1's visual (+ 0x260) and CVisualMDTVu1's model data (+ 0x20).
    DC_FUNCTION(0x12a220, "GetVisual__9CFrameVu1Fv", int, CFrameVu1_GetVisual, (Pointer<CFrameVu1> self))
    {
        return self->visual.address;
    }
    DC_FUNCTION(0x12a210, "SetVisual__9CFrameVu1FP10CVisualVu1", void, CFrameVu1_SetVisual, (Pointer<CFrameVu1> self, int a1))
    {
        self->visual = Pointer<CVisualVu1>(a1);
    }
    DC_FUNCTION(0x134f60, "GetMDTDataAddress__13CVisualMDTVu1Fv", int, CVisualMDTVu1_GetMDTDataAddress, (Pointer<CVisualMDTVu1> self))
    {
        return self->mdtData;
    }

    // void CFrameVu1::Initialize(): CFrame's (guest code), then no visual. s0 this.
    DC_FUNCTION(0x12a230, "Initialize__9CFrameVu1Fv", void, CFrameVu1_Initialize, (Pointer<CFrameVu1> self))
    {
        CFrame_Initialize(self);
        self->visual = nullptr;
    }

    // DevInit(): it calls sceDmaReset, sceDmaGetEnv, sceDmaPutEnv, sceGsResetPath.
    DC_FUNCTION(0x127ba0, "DevInit__Fv", void, DevInit, ())
    {
        Frame<0x30> frame;
        Pointer<uint16_t> values(frame + 0x10);
        sceDmaReset(1);
        sceDmaGetEnv(values.address);
        values[3] = 256;
        sceDmaPutEnv(values.address);
        sceGsResetPath();
    }

    // CFrame::SetParent(CFrame *): it calls CFrame::SetChild.
    DC_FUNCTION(0x128080, "SetParent__6CFrameFP6CFrame", void, CFrame_SetParent, (Pointer<decomp::CFrame> self, int a1))
    {
        if (self->parent)
            return;
        self->parent = Pointer<decomp::CFrame>(a1);
        if (!a1)
            return;
        CFrame_SetChild(a1, self);
    }

    // CFrame::SetChild(CFrame *): it calls CFrame::SetBrother.
    DC_FUNCTION(0x128120, "SetChild__6CFrameFP6CFrame", void, CFrame_SetChild, (Pointer<decomp::CFrame> self, int a1))
    {
        if (!a1)
        {
            self->child = nullptr;
            return;
        }
        int child = self->child.address;
        if (child)
        {
            CFrame_SetBrother(child, a1);
            return;
        }
        self->child = Pointer<decomp::CFrame>(a1);
        self->child->parent = self;
    }

    // CFrame::SetReference(CFrame *): a leaf (no calls).
    DC_FUNCTION(0x128180, "SetReference__6CFrameFP6CFrame", void, CFrame_SetReference, (Pointer<decomp::CFrame> self, int a1))
    {
        if (!a1)
            return;
        self->parent = Pointer<decomp::CFrame>(a1);
        self->isReference = 1;
    }

    // CFrame::DeleteReference(): a leaf (no calls).
    DC_FUNCTION(0x1281a0, "DeleteReference__6CFrameFv", void, CFrame_DeleteReference, (Pointer<decomp::CFrame> self))
    {
        self->parent = nullptr;
        self->isReference = 0;
    }

    // CFrame::SetTransMatrix(float (*)[4]): it calls sceVu0CopyMatrix.
    DC_FUNCTION(0x128560, "SetTransMatrix__6CFrameFPA4_f", void, CFrame_SetTransMatrix, (Pointer<decomp::CFrame> self, int a1))
    {
        sceVu0CopyMatrix(AddressOf(self, gap144[140]), a1);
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
        Pointer<ScaleBoundBoxFrame> scaleBoundBoxFrame(frame + 0x0);
        Pointer<FVector> vector(frame + 0x70);
        Pointer<FVector> vector2(frame + 0x80);
        Pointer<FVector> vector3(frame + 0x90);
        Pointer<FVector> vector4(frame + 0xa0);
        Pointer<FVector> vector5(frame + 0xb0);
        vector4->x = self->boxAX;
        vector4->y = self->boxAY;
        vector4->z = self->boxAZ;
        vector5->x = self->boxBX;
        vector5->y = self->boxBY;
        vector5->z = self->boxBZ;
        sceVu0AddVector(vector, vector4, vector5);
        sceVu0ScaleVector(vector, vector, 0.5f);
        sceVu0SubVector(vector2, vector4, vector);
        sceVu0SubVector(vector3, vector5, vector);
        vector2->x *= a1->x;
        vector2->y *= a1->y;
        vector2->z *= a1->z;
        vector3->x *= a1->x;
        vector3->y *= a1->y;
        vector3->z *= a1->z;
        sceVu0AddVector(vector4, vector2, vector);
        sceVu0AddVector(vector5, vector3, vector);
        self->boxAX = vector4->x;
        self->boxAY = vector4->y;
        self->boxAZ = vector4->z;
        self->boxBX = vector5->x;
        self->boxBY = vector5->y;
        self->boxBZ = vector5->z;
        scaleBoundBoxFrame->corners[0] = int(AddressOf(self, boxBX).address);
        scaleBoundBoxFrame->corners[1] = int(AddressOf(self, boxAX).address);
        for (int i = 0; turn(i < 8); i++)
        {
            self->boxCorners[i].w = 1.0f;
            self->boxCorners[i].x = Pointer<FVector>(scaleBoundBoxFrame->corners[i & 1])->x;
            self->boxCorners[i].y = Pointer<FVector>(scaleBoundBoxFrame->corners[(i & 2) != 0])->y;
            self->boxCorners[i].z = Pointer<FVector>(scaleBoundBoxFrame->corners[(i & 4) != 0])->z;
        }
    }

    // ShadowClipBox(float (*)[4], float (*)[4], float (*)[4], RenderInfo *): it calls ApplyMatrixN, VectorMaxMin,
    // VectorMax, VectorMin.
    DC_FUNCTION(0x129130, "ShadowClipBox__FPA4_fPA4_fPA4_fP10RenderInfo", void, ShadowClipBox, (int a0, int a1, int a2, int a3))
    {
        Frame<0x250> frame;
        Pointer<FMatrix> matrix(frame + 0x50);
        Pointer<FMatrix> matrix2(frame + 0x90);
        Pointer<FVector> vector(frame + 0xa0);
        Pointer<FVector> vector2(frame + 0xb0);
        Pointer<FVector> vector3(frame + 0xc0);
        Pointer<FVector> vector4(frame + 0xd0);
        Pointer<FVector> vector5(frame + 0xe0);
        Pointer<FVector> vector6(frame + 0xf0);
        Pointer<FVector> vector7(frame + 0x100);
        Pointer<FMatrix> matrix3(frame + 0x110);
        Pointer<FVector> vector8(frame + 0x120);
        Pointer<FVector> vector9(frame + 0x130);
        Pointer<FVector> vector10(frame + 0x140);
        Pointer<FVector> vector11(frame + 0x150);
        Pointer<FVector> vector12(frame + 0x160);
        Pointer<FVector> vector13(frame + 0x170);
        Pointer<FVector> vector14(frame + 0x180);
        Pointer<FVector> vector15(frame + 0x190);
        Pointer<FVector> vector16(frame + 0x1a0);
        Pointer<FVector> vector17(frame + 0x1d0);
        Pointer<FVector> vector18(frame + 0x1e0);
        Pointer<FVector> vector19(frame + 0x1f0);
        Pointer<FVector> vector20(frame + 0x200);
        Pointer<FVector> vector21(frame + 0x210);
        Pointer<FVector> vector22(frame + 0x220);
        Pointer<FVector> vector23(frame + 0x230);
        Pointer<FVector> vector24(frame + 0x240);
        R5900Context *ctx = g_machine.ctx;
        auto &vf = ctx->vu0_vf;
        auto &acc = ctx->vu0_acc;
        ApplyMatrixN(matrix3, a2, a1, 8);
        int n = a3 + 720;
        loadVector(vf[5], uint32_t(a2));
        loadVector(vf[1], uint32_t(n));
        loadVector(vf[2], uint32_t(n + 16));
        loadVector(vf[3], uint32_t(n + 32));
        loadVector(vf[4], uint32_t(n + 48));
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
        storeVector(vf[20], matrix.address);
        storeVector(vf[21], int(AddressOf(matrix, m10).address));
        storeVector(vf[22], int(AddressOf(matrix, m20).address));
        storeVector(vf[23], int(AddressOf(matrix, m30).address));
        ApplyMatrixN(matrix2, matrix, a1, 8);
        VectorMaxMin3(vector17, vector21, matrix3, vector8, vector9, vector10);
        VectorMaxMin3(vector18, vector22, vector11, vector12, vector13, vector14);
        VectorMaxMin3(vector19, vector23, matrix2, vector, vector2, vector3);
        VectorMaxMin3(vector20, vector24, vector4, vector5, vector6, vector7);
        VectorMax3(vector15, vector17, vector18, vector19, vector20);
        VectorMin2(vector16, vector21, vector22, vector23, vector24);
        int i = 0;
        for (;;)
        {
            if (i >= 8)
            {
                ApplyMatrixN(a0, a3 + 16, matrix3, 8);
                return;
            }
            loopTurned();
            *Pointer<uint32_t>(i * 16 + (frame + 0) + 284) = 0x3f800000;
            *Pointer<uint32_t>(i * 16 + (frame + 0) + 272) = *Pointer<uint32_t>(((i & 1) << 4) + (frame + 0) + 400);
            *Pointer<uint32_t>(i * 16 + (frame + 0) + 276) = *Pointer<uint32_t>((((i & 2) != 0) << 4) + (frame + 0) + 404);
            *Pointer<uint32_t>(i * 16 + (frame + 0) + 280) = *Pointer<uint32_t>((((i & 4) != 0) << 4) + (frame + 0) + 408);
            i++;
        }
    }

    // CFrame::SetCollision(CCollision *): a leaf (no calls).
    DC_FUNCTION(0x12a190, "SetCollision__6CFrameFP10CCollision", void, CFrame_SetCollision, (Pointer<decomp::CFrame> self, int a1))
    {
        self->collision = Pointer<CCollision>(a1);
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
        Pointer<Quad> values(frame + 0x0);
        if (!a1)
            return 20;
        *Pointer<uint32_t>(a0) = 0;
        *Pointer<uint32_t>(a0 + 4) = 0;
        *Pointer<uint32_t>(a0 + 8) = 0;
        *Pointer<uint32_t>(a0 + 12) = 0x6c040025;
        copyBytes(values, 0x250eb0, 16);
        *Pointer<Quad>(a0 + 16) = *Pointer<Quad>(a1);
        *Pointer<Quad>(a0 + 32) = *Pointer<Quad>(a1 + 16);
        *Pointer<Quad>(a0 + 48) = *Pointer<Quad>(a1 + 32);
        *Pointer<Quad>(a0 + 64) = values[0];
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
        for (Pointer<decomp::CFrame> child = self->child; turn(child); child = child->brother)
            i += CFrame_GetFrameNum(child);
        return i;
    }

    // CFrame::SetBrother(CFrame *): it calls CFrame::SetBrother.
    DC_FUNCTION(0x1280d0, "SetBrother__6CFrameFP6CFrame", void, CFrame_SetBrother, (Pointer<decomp::CFrame> self, int a1))
    {
        if (!a1)
            return;
        int brother = self->brother.address;
        if (brother)
        {
            CFrame_SetBrother(brother, a1);
            return;
        }
        self->brother = Pointer<decomp::CFrame>(a1);
        self->brother->word140 = self;
    }

    // CFrame::GetLWMatrix(float (*)[4]): it calls sceVu0CopyMatrix, sceVu0CopyVector, sceVu0RotMatrixX,
    // sceVu0RotMatrixY, sceVu0RotMatrixZ, sceVu0AddVector, CFrame::GetLWMatrix.
    DC_FUNCTION(0x1281b0, "GetLWMatrix__6CFrameFPA4_f", int, CFrame_GetLWMatrix, (Pointer<decomp::CFrame> self, int a1))
    {
        Frame<0xc0> frame;
        Pointer<FMatrix> matrix(frame + 0x30);
        Pointer<FMatrix> matrix2(frame + 0x70);
        Pointer<FVector> vector(frame + 0xa0);
        Pointer<FVector> vector2(frame + 0xb0);
        R5900Context *ctx = g_machine.ctx;
        auto &vf = ctx->vu0_vf;
        auto &acc = ctx->vu0_acc;
        if (self->isReference)
            self->matrixValid = 0;
        int matrixValid = self->matrixValid;
        if (matrixValid)
        {
            Pointer<decomp::CFrame> parent = self->parent;
            if (!parent)
            {
                sceVu0CopyMatrix(a1, AddressOf(self, gap144[12]));
                return matrixValid;
            }
            while (turn(parent))
            {
                int matrixValid2 = parent->matrixValid;
                if (!matrixValid2)
                    break;
                parent = parent->parent;
                if (!parent)
                {
                    sceVu0CopyMatrix(a1, AddressOf(self, gap144[12]));
                    return matrixValid2;
                }
            }
        }
        Pointer<decomp::CFrame> child = self->child;
        if (child)
        {
            child->matrixValid = 0;
            Pointer<decomp::CFrame> child2 = self->child;
            if (child2->brother)
            {
                while (turn(child2->brother))
                {
                    child2->brother->matrixValid = 0;
                    child2 = child2->brother;
                }
            }
        }
        int touched = self->touched;
        if (touched)
        {
            int n = int(AddressOf(self, gap144[140]).address);
            loadVector(vf[10], int(AddressOf(self, scaleX).address));
            loadVector(vf[1], uint32_t(n));
            loadVector(vf[2], uint32_t(n + 16));
            loadVector(vf[3], uint32_t(n + 32));
            loadVector(vf[4], uint32_t(n + 48));
            vu0::mul(ctx, vf[1], vf[1], vu0::bc(vf[10], 0), 15);
            vu0::mul(ctx, vf[2], vf[2], vu0::bc(vf[10], 1), 15);
            vu0::mul(ctx, vf[3], vf[3], vu0::bc(vf[10], 2), 15);
            vu0::mul(ctx, vf[4], vf[4], vu0::bc(vf[0], 3), 15);
            storeVector(vf[1], matrix2.address);
            storeVector(vf[2], int(AddressOf(matrix2, m10).address));
            storeVector(vf[3], int(AddressOf(matrix2, m20).address));
            storeVector(vf[4], int(AddressOf(vector, x).address));
            if (self->rotType & 2)
            {
                sceVu0CopyVector(vector2, vector);
                matrix2->m32 = 0.0f;
                matrix2->m31 = 0.0f;
                matrix2->m30 = 0.0f;
            }
            if (self->rotType & 1)
            {
                Float rotX = self->rotX;
                if (0.0f != rotX)
                    sceVu0RotMatrixX(matrix2, matrix2, rotX);
                Float rotY = self->rotY;
                if (0.0f != rotY)
                    sceVu0RotMatrixY(matrix2, matrix2, rotY);
                Float rotZ = self->rotZ;
                if (0.0f != rotZ)
                    sceVu0RotMatrixZ(matrix2, matrix2, rotZ);
            }
            touched = self->rotType & 2;
            if (touched)
                sceVu0AddVector(vector, vector2, AddressOf(self, posX));
            else
                sceVu0AddVector(vector, vector, AddressOf(self, posX));
        }
        else
            sceVu0CopyMatrix(matrix2, AddressOf(self, gap144[140]));
        Pointer<decomp::CFrame> parent = self->parent;
        if (!parent)
        {
            sceVu0CopyMatrix(AddressOf(self, gap144[12]), matrix2);
            sceVu0CopyMatrix(a1, AddressOf(self, gap144[12]));
            self->matrixValid = 1;
            return touched;
        }
        if (parent->attr.billboard)
            sceVu0CopyMatrix(matrix, AddressOf(parent, gap144[12]));
        else
            CFrame_GetLWMatrix(parent, matrix);
        int n = int(AddressOf(self, gap144[12]).address);
        loadVector(vf[5], matrix2.address);
        loadVector(vf[1], matrix.address);
        loadVector(vf[2], int(AddressOf(matrix, m10).address));
        loadVector(vf[3], int(AddressOf(matrix, m20).address));
        loadVector(vf[4], int(AddressOf(matrix, m30).address));
        vu0::mul(ctx, acc, vf[1], vu0::bc(vf[5], 0), 15);
        vu0::madd(ctx, acc, acc, vf[2], vu0::bc(vf[5], 1), 15);
        vu0::madd(ctx, acc, acc, vf[3], vu0::bc(vf[5], 2), 15);
        vu0::madd(ctx, vf[20], acc, vf[4], vu0::bc(vf[5], 3), 15);
        loadVector(vf[6], int(AddressOf(matrix2, m10).address));
        loadVector(vf[7], int(AddressOf(matrix2, m20).address));
        loadVector(vf[8], int(AddressOf(vector, x).address));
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
        sceVu0CopyMatrix(a1, n);
        self->matrixValid = 1;
        return matrix2.address;
    }

    // CFrame::GetBoundBox(CBoxVu0 *, int): it calls sceVu0CopyVector, sceVu0ApplyMatrix, VectorMaxMin,
    // CFrame::GetBoundBox.
    DC_FUNCTION(0x128790, "GetBoundBox__6CFrameFP7CBoxVu0i", void, CFrame_GetBoundBox, (Pointer<decomp::CFrame> self, int a1, int a2))
    {
        Frame<0xa0> frame;
        Pointer<FVector> vector(frame + 0x50);
        Pointer<FVector> vector2(frame + 0x60);
        Pointer<FVector> vector3(frame + 0x70);
        Pointer<FVector> vector4(frame + 0x80);
        Pointer<FVector> vector5(frame + 0x90);
        *vector = {self->boxBX, self->boxBY, self->boxBZ, 1.0f};
        *vector2 = {self->boxAX, self->boxAY, self->boxAZ, 1.0f};
        if (!self->parent)
        {
            sceVu0CopyVector(a1 + 16, vector);
            sceVu0CopyVector(a1, vector2);
        }
        else
        {
            sceVu0ApplyMatrix(a1, AddressOf(self, gap144[140]), AddressOf(self, boxCorners[0]));
            sceVu0CopyVector(a1 + 16, a1);
            for (int i = 1; turn(i < 8); i++)
            {
                sceVu0ApplyMatrix(vector3, AddressOf(self, gap144[140]), AddressOf(self, boxCorners[i]));
                int n = a1 + 16;
                VectorMaxMin2(a1, n, vector3, a1, n);
            }
        }
        if (a2)
        {
            for (Pointer<decomp::CFrame> child = self->child; turn(child); child = child->brother)
            {
                CFrame_GetBoundBox(child, vector4, 1);
                int n = a1 + 16;
                VectorMaxMin3(a1, n, a1, n, vector4, vector5);
            }
        }
    }

    // CFrame::SetAttr(CFrameAttr &, int, int): it calls CFrame::SetAttr.
    DC_FUNCTION(0x128b50, "SetAttr__6CFrameFR10CFrameAttrii", void, CFrame_SetAttr, (Pointer<decomp::CFrame> self, Pointer<FrameAttributes> a1, int a2, int a3))
    {
        if (!a3)
            copyBlock(AddressOf(self, attr), a1, 96, 32);
        else
        {
            if (a3 & 1)
                self->attr.drawFlags = uint16_t(a1->drawFlags);
            if (a3 & 2)
                self->attr.attrFloat = a1->attrFloat;
            if (a3 & 4)
                self->attr.scissor = uint8_t(a1->scissor);
            if (a3 & 8)
                self->attr.byte09 = uint8_t(a1->byte09);
            if (a3 & 16)
                self->attr.visualDirty = uint8_t(a1->visualDirty);
            if (a3 & 32)
                self->attr.renderBit = uint8_t(a1->renderBit);
            if (a3 & 64)
                self->attr.renderByte = uint8_t(a1->renderByte);
            if (a3 & 128)
                self->attr.byte0D = uint8_t(a1->byte0D);
            if (a3 & 256)
                self->attr.word10 = a1->word10;
            if (a3 & 512)
                self->attr.ownLight = uint8_t(a1->ownLight);
            if (a3 & 1024)
                *Pointer<Quad>(int(AddressOf(self, attr.ambientR).address)) = *Pointer<Quad>(int(AddressOf(a1, ambientR).address));
            if (a3 & 2048)
                self->attr.alphaRef = uint16_t(a1->alphaRef);
            if (a3 & 4096)
                self->attr.zWrite = uint8_t(a1->zWrite);
            if (a3 & 8192)
                self->attr.renderAttr = uint16_t(a1->renderAttr);
            if (a3 & 16384)
                self->attr.billboard = uint16_t(a1->billboard);
            if (a3 & 32768)
                self->attr.blend = uint16_t(a1->blend);
            if (a3 & 0x10000)
                self->attr.zAlways = uint8_t(a1->zAlways);
        }
        if (a2)
        {
            for (Pointer<decomp::CFrame> child = self->child; turn(child); child = child->brother)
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
            a2 = *mgTEX1Env.as<uint64_t>();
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
    DC_FUNCTION(0x129400, "DrawVu1__9CFrameVu1FPUiP10RenderInfo", int, CFrameVu1_DrawVu1, (Pointer<CFrameVu1> self, int a1, Pointer<MgRenderInfo> a2))
    {
        Frame<0x2f0> frame;
        Pointer<FrameDrawVu1Frame> frameDrawVu1Frame(frame + 0x0);
        Pointer<FMatrix> matrix(frame + 0xa0);
        Pointer<FVector> vector(frame + 0xb0);
        Pointer<FVector> vector2(frame + 0xc0);
        Pointer<FMatrix> matrix2(frame + 0xe0);
        Pointer<FMatrix> matrix3(frame + 0x120);
        Pointer<FMatrix> matrix4(frame + 0x160);
        Pointer<Quad> value(frame + 0x1a0);
        Pointer<FVector> vector3(frame + 0x1b0);
        Pointer<FVector> vector4(frame + 0x1c0);
        Pointer<FVector> vector5(frame + 0x1d0);
        Pointer<FMatrix> matrix5(frame + 0x1e0);
        Pointer<FMatrix> matrix6(frame + 0x260);
        Pointer<FVector> vector6(frame + 0x270);
        Pointer<FVector> vector7(frame + 0x280);
        Pointer<GsZbufFields> gsZbufFields(frame + 0x2e0);
        Pointer<GsAlphaFields> gsAlphaFields(frame + 0x2e8);
        R5900Context *ctx = g_machine.ctx;
        auto &vf = ctx->vu0_vf;
        auto &acc = ctx->vu0_acc;
        int i = a1;
        int n = i;
        copyBytes(vector5, 0x250b30, 16);
        int n2 = 0;
        int n3 = 0;
        int n4 = 1;
        copyBytes(AddressOf(frameDrawVu1Frame, test), mgPixelTest, 16);
        if (self->frame.attr.billboard)
        {
            self->frame.matrixValid = 0;
            CFrame_GetWorldPosition(self, vector4, vector5);
            CFrame_GetLWMatrix(self, matrix6);
            Float distVector = DistVector(matrix6);
            Float distVector2 = DistVector(vector6);
            Float distVector3 = DistVector(vector7);
            int billboard = self->frame.attr.billboard;
            if (billboard & 2 && !(billboard & 1))
            {
                sceVu0CopyMatrix(matrix, mgUnitMatrix);
                sceVu0SubVector(vector2, AddressOf(a2, gap1F0[0]), vector4);
                vector2->y = 0.0f;
                vector2->w = 0.0f;
                sceVu0Normalize(vector2, vector2);
                matrix->m00 = vector2->z;
                matrix->m02 = -vector2->x;
            }
            int billboard2 = self->frame.attr.billboard;
            if (billboard2 & 2 && billboard2 & 1)
            {
                sceVu0UnitMatrix(matrix3);
                sceVu0SubVector(vector3, AddressOf(a2, gap1F0[0]), vector4);
                sceVu0Normalize(vector3, vector3);
                Float y4 = vector3->y;
                vector3->y = 0.0f;
                vector3->w = 0.0f;
                Float distVector4 = DistVector(vector3);
                matrix3->m11 = distVector4;
                matrix3->m12 = -y4;
                matrix3->m21 = y4;
                matrix3->m22 = distVector4;
                sceVu0CopyMatrix(matrix, mgUnitMatrix);
                sceVu0SubVector(vector2, AddressOf(a2, gap1F0[0]), vector4);
                vector2->y = 0.0f;
                vector2->w = 0.0f;
                sceVu0Normalize(vector2, vector2);
                matrix->m00 = vector2->z;
                matrix->m02 = -vector2->x;
                loadVector(vf[5], matrix3.address);
                loadVector(vf[1], matrix.address);
                loadVector(vf[2], int(AddressOf(vector, x).address));
                loadVector(vf[3], int(AddressOf(vector2, x).address));
                loadVector(vf[4], int(AddressOf(matrix, m30).address));
                vu0::mul(ctx, acc, vf[1], vu0::bc(vf[5], 0), 15);
                vu0::madd(ctx, acc, acc, vf[2], vu0::bc(vf[5], 1), 15);
                vu0::madd(ctx, acc, acc, vf[3], vu0::bc(vf[5], 2), 15);
                vu0::madd(ctx, vf[20], acc, vf[4], vu0::bc(vf[5], 3), 15);
                loadVector(vf[6], int(AddressOf(matrix3, m10).address));
                loadVector(vf[7], int(AddressOf(matrix3, m20).address));
                loadVector(vf[8], int(AddressOf(matrix3, m30).address));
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
                storeVector(vf[20], matrix.address);
                storeVector(vf[21], int(AddressOf(vector, x).address));
                storeVector(vf[22], int(AddressOf(vector2, x).address));
                storeVector(vf[23], int(AddressOf(matrix, m30).address));
            }
            sceVu0ScaleVector(matrix, matrix, distVector);
            sceVu0ScaleVector(vector, vector, distVector2);
            sceVu0ScaleVector(vector2, vector2, distVector3);
            matrix->m30 = vector4->x;
            matrix->m31 = vector4->y;
            matrix->m32 = vector4->z;
            Quad quad = *Pointer<Quad>(int(AddressOf(vector, x).address));
            Quad quad2 = *Pointer<Quad>(int(AddressOf(vector2, x).address));
            Quad quad3 = *Pointer<Quad>(int(AddressOf(matrix, m30).address));
            *Pointer<Quad>(self.address + 336) = *matrix.as<Quad>();
            *Pointer<Quad>(self.address + 352) = quad;
            *Pointer<Quad>(self.address + 368) = quad2;
            *Pointer<Quad>(self.address + 384) = quad3;
            Pointer<decomp::CFrame> child = self->frame.child;
            if (child)
            {
                child->matrixValid = 0;
                Pointer<decomp::CFrame> child2 = self->frame.child;
                if (child2->brother)
                {
                    while (turn(child2->brother))
                    {
                        child2->brother->matrixValid = 0;
                        child2 = child2->brother;
                    }
                }
            }
            self->frame.matrixValid = 1;
        }
        else
            CFrame_GetLWMatrix(self, matrix);
        int drawFlags = self->frame.attr.drawFlags;
        int n5;
        if (!(drawFlags & 1) && drawFlags & 2)
            n5 = 0;
        else
        {
            if (a2->drawMode)
                ShadowMatrix(AddressOf(a2, gap2B0[32]), AddressOf(a2, lightDir00), AddressOf(a2, gap2B0[0]), AddressOf(a2, gap2B0[16]));
            if (self->visual && self->frame.attr.drawFlags && self->frame.attr.boxTest)
            {
                int n6 = int(AddressOf(a2, gap004[12]).address);
                loadVector(vf[5], matrix.address);
                loadVector(vf[1], uint32_t(n6));
                loadVector(vf[2], uint32_t(n6 + 16));
                loadVector(vf[3], uint32_t(n6 + 32));
                loadVector(vf[4], uint32_t(n6 + 48));
                vu0::mul(ctx, acc, vf[1], vu0::bc(vf[5], 0), 15);
                vu0::madd(ctx, acc, acc, vf[2], vu0::bc(vf[5], 1), 15);
                vu0::madd(ctx, acc, acc, vf[3], vu0::bc(vf[5], 2), 15);
                vu0::madd(ctx, vf[20], acc, vf[4], vu0::bc(vf[5], 3), 15);
                loadVector(vf[6], int(AddressOf(vector, x).address));
                loadVector(vf[7], int(AddressOf(vector2, x).address));
                loadVector(vf[8], int(AddressOf(matrix, m30).address));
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
                storeVector(vf[20], matrix2.address);
                storeVector(vf[21], int(AddressOf(matrix2, m10).address));
                storeVector(vf[22], int(AddressOf(matrix2, m20).address));
                storeVector(vf[23], int(AddressOf(matrix2, m30).address));
                Float f2 = 1.0f / a2->projScaleX;
                if (a2->drawMode)
                {
                    ShadowClipBox(matrix5, self.address + 48, matrix, a2);
                    loadVector(vf[10], matrix5.address);
                    loadVector(vf[11], int(AddressOf(matrix5, m10).address));
                    loadVector(vf[12], int(AddressOf(matrix5, m20).address));
                    loadVector(vf[13], int(AddressOf(matrix5, m30).address));
                    vu0::abs(vf[20], vf[10], 2);
                    vu0::abs(vf[21], vf[11], 2);
                    vu0::abs(vf[22], vf[12], 2);
                    vu0::abs(vf[23], vf[13], 2);
                    ctx->vu0_q_bits = vu0::div(ctx, vf[0].u[3], vf[20].u[2]);
                    loadVector(vf[14], int(AddressOf(frameDrawVu1Frame, clipBox[4]).address));
                    loadVector(vf[15], int(AddressOf(frameDrawVu1Frame, clipBox[5]).address));
                    loadVector(vf[16], int(AddressOf(frameDrawVu1Frame, clipBox[6]).address));
                    loadVector(vf[17], int(AddressOf(frameDrawVu1Frame, clipBox[7]).address));
                    vu0::mul(ctx, vf[10], vf[10], vu0::broadcast(ctx->vu0_q_bits), 12);
                    ctx->vu0_q_bits = vu0::div(ctx, vf[0].u[3], vf[21].u[2]);
                    vu0::abs(vf[24], vf[14], 2);
                    vu0::abs(vf[25], vf[15], 2);
                    vu0::abs(vf[26], vf[16], 2);
                    vu0::abs(vf[27], vf[17], 2);
                    vu0::mul(ctx, vf[11], vf[11], vu0::broadcast(ctx->vu0_q_bits), 12);
                    ctx->vu0_q_bits = vu0::div(ctx, vf[0].u[3], vf[22].u[2]);
                    vu0::mul(ctx, vf[12], vf[12], vu0::broadcast(ctx->vu0_q_bits), 12);
                    ctx->vu0_q_bits = vu0::div(ctx, vf[0].u[3], vf[23].u[2]);
                    vu0::max(vf[30], vf[10], vf[11], 15);
                    vu0::mini(vf[31], vf[10], vf[11], 15);
                    vu0::mul(ctx, vf[13], vf[13], vu0::broadcast(ctx->vu0_q_bits), 12);
                    vu0::max(vf[30], vf[30], vf[12], 15);
                    vu0::mini(vf[31], vf[31], vf[12], 15);
                    ctx->vu0_q_bits = vu0::div(ctx, vf[0].u[3], vf[24].u[2]);
                    vu0::mul(ctx, vf[14], vf[14], vu0::broadcast(ctx->vu0_q_bits), 12);
                    ctx->vu0_q_bits = vu0::div(ctx, vf[0].u[3], vf[25].u[2]);
                    vu0::max(vf[30], vf[30], vf[13], 15);
                    vu0::mini(vf[31], vf[31], vf[13], 15);
                    vu0::mul(ctx, vf[15], vf[15], vu0::broadcast(ctx->vu0_q_bits), 12);
                    ctx->vu0_q_bits = vu0::div(ctx, vf[0].u[3], vf[26].u[2]);
                    vu0::max(vf[30], vf[30], vf[14], 15);
                    vu0::mini(vf[31], vf[31], vf[14], 15);
                    vu0::mul(ctx, vf[16], vf[16], vu0::broadcast(ctx->vu0_q_bits), 12);
                    ctx->vu0_q_bits = vu0::div(ctx, vf[0].u[3], vf[27].u[2]);
                    vu0::max(vf[30], vf[30], vf[15], 15);
                    vu0::mini(vf[31], vf[31], vf[15], 15);
                    vu0::max(vf[30], vf[30], vf[16], 15);
                    vu0::mini(vf[31], vf[31], vf[16], 15);
                    vu0::mul(ctx, vf[17], vf[17], vu0::broadcast(ctx->vu0_q_bits), 12);
                    vu0::max(vf[30], vf[30], vf[17], 15);
                    vu0::mini(vf[31], vf[31], vf[17], 15);
                    storeVector(vf[30], frame + 0x2a0);
                    storeVector(vf[31], frame + 0x2b0);
                }
                else
                {
                    ApplyMatrixN(matrix5, matrix2, self.address + 48, 8);
                    loadVector(vf[10], matrix5.address);
                    loadVector(vf[11], int(AddressOf(matrix5, m10).address));
                    loadVector(vf[12], int(AddressOf(matrix5, m20).address));
                    loadVector(vf[13], int(AddressOf(matrix5, m30).address));
                    vu0::abs(vf[20], vf[10], 2);
                    vu0::abs(vf[21], vf[11], 2);
                    vu0::abs(vf[22], vf[12], 2);
                    vu0::abs(vf[23], vf[13], 2);
                    ctx->vu0_q_bits = vu0::div(ctx, vf[0].u[3], vf[20].u[2]);
                    loadVector(vf[14], int(AddressOf(frameDrawVu1Frame, clipBox[4]).address));
                    loadVector(vf[15], int(AddressOf(frameDrawVu1Frame, clipBox[5]).address));
                    loadVector(vf[16], int(AddressOf(frameDrawVu1Frame, clipBox[6]).address));
                    loadVector(vf[17], int(AddressOf(frameDrawVu1Frame, clipBox[7]).address));
                    vu0::mul(ctx, vf[10], vf[10], vu0::broadcast(ctx->vu0_q_bits), 12);
                    ctx->vu0_q_bits = vu0::div(ctx, vf[0].u[3], vf[21].u[2]);
                    vu0::abs(vf[24], vf[14], 2);
                    vu0::abs(vf[25], vf[15], 2);
                    vu0::abs(vf[26], vf[16], 2);
                    vu0::abs(vf[27], vf[17], 2);
                    vu0::mul(ctx, vf[11], vf[11], vu0::broadcast(ctx->vu0_q_bits), 12);
                    ctx->vu0_q_bits = vu0::div(ctx, vf[0].u[3], vf[22].u[2]);
                    vu0::mul(ctx, vf[12], vf[12], vu0::broadcast(ctx->vu0_q_bits), 12);
                    ctx->vu0_q_bits = vu0::div(ctx, vf[0].u[3], vf[23].u[2]);
                    vu0::max(vf[30], vf[10], vf[11], 15);
                    vu0::mini(vf[31], vf[10], vf[11], 15);
                    vu0::mul(ctx, vf[13], vf[13], vu0::broadcast(ctx->vu0_q_bits), 12);
                    vu0::max(vf[30], vf[30], vf[12], 15);
                    vu0::mini(vf[31], vf[31], vf[12], 15);
                    ctx->vu0_q_bits = vu0::div(ctx, vf[0].u[3], vf[24].u[2]);
                    vu0::mul(ctx, vf[14], vf[14], vu0::broadcast(ctx->vu0_q_bits), 12);
                    ctx->vu0_q_bits = vu0::div(ctx, vf[0].u[3], vf[25].u[2]);
                    vu0::max(vf[30], vf[30], vf[13], 15);
                    vu0::mini(vf[31], vf[31], vf[13], 15);
                    vu0::mul(ctx, vf[15], vf[15], vu0::broadcast(ctx->vu0_q_bits), 12);
                    ctx->vu0_q_bits = vu0::div(ctx, vf[0].u[3], vf[26].u[2]);
                    vu0::max(vf[30], vf[30], vf[14], 15);
                    vu0::mini(vf[31], vf[31], vf[14], 15);
                    vu0::mul(ctx, vf[16], vf[16], vu0::broadcast(ctx->vu0_q_bits), 12);
                    ctx->vu0_q_bits = vu0::div(ctx, vf[0].u[3], vf[27].u[2]);
                    vu0::max(vf[30], vf[30], vf[15], 15);
                    vu0::mini(vf[31], vf[31], vf[15], 15);
                    vu0::max(vf[30], vf[30], vf[16], 15);
                    vu0::mini(vf[31], vf[31], vf[16], 15);
                    vu0::mul(ctx, vf[17], vf[17], vu0::broadcast(ctx->vu0_q_bits), 12);
                    vu0::max(vf[30], vf[30], vf[17], 15);
                    vu0::mini(vf[31], vf[31], vf[17], 15);
                    storeVector(vf[30], frame + 0x2a0);
                    storeVector(vf[31], frame + 0x2b0);
                }
                Float nearDist = a2->nearDist;
                Float word31C = asFloat(a2->word31C);
                loopTurned();
                n4 = 0;
                Float f3;
                Float f4;
                if (self->frame.attr.visualDirty)
                {
                    f3 = 2.0f * (Float::raw(portSite(0x129ab4, {}, 2)) * f2);
                    f4 = 2.0f * (112.0f * f2);
                }
                else
                {
                    f3 = Float::raw(portSite(0x129ae4, {}, 2)) * f2;
                    f4 = 112.0f * f2;
                }
                if (frameDrawVu1Frame->clipMin.x <= f3 && frameDrawVu1Frame->clipMax.x >= -f3 && frameDrawVu1Frame->clipMin.y <= f4 && frameDrawVu1Frame->clipMax.y >= -f4 && frameDrawVu1Frame->clipMax.z >= nearDist)
                {
                    if (frameDrawVu1Frame->clipMin.z < word31C)
                        n2 = 8;
                    Float f5 = 0.96f * (2048.0f * f2);
                    if (frameDrawVu1Frame->clipMin.z > nearDist && frameDrawVu1Frame->clipMax.x < f5)
                    {
                        Float f6 = -f5;
                        if (frameDrawVu1Frame->clipMin.x > f6 && frameDrawVu1Frame->clipMax.y < f5 && frameDrawVu1Frame->clipMin.y > f6)
                            n3 = 8;
                    }
                    n4 = 1;
                }
            }
            a2->word31C = self->frame.attr.attrFloat.bits;
            int n6 = n2 != 0;
            if (n6)
                n6 = n3 < 8;
            if (n6)
            {
                n6 = uint8_t(self->frame.attr.scissor) != 0;
                if (!n6)
                    n6 = a2->scissorForce != 0;
            }
            a2->scissor = n6 & 255;
            a2->word324 = self->frame.attr.renderByte;
            a2->frameAttrM = self->frame.attr.renderAttr;
            a2->drawFlags = 0;
            if (n3 < 8 || self->frame.attr.visualDirty)
                a2->drawFlags |= 1;
            if (self->frame.attr.visualDirty)
                n4 = 1;
            if (a2->scissor)
                a2->drawFlags |= 2;
            if (self->frame.attr.renderBit)
                a2->drawFlags |= 4;
            if (self->visual && n4 && self->frame.attr.drawFlags)
            {
                if (!a2->drawMode)
                {
                    if (self->frame.attr.alphaRef >= 0)
                        *Pointer<uint16_t>(frame + 0x2d8) = (*Pointer<uint16_t>(frame + 0x2d8) & -4081) | (uint8_t(uint16_t(self->frame.attr.alphaRef)) << 4);
                    if (self->frame.attr.zAlways)
                    {
                        frameDrawVu1Frame->test.depthTest = (frameDrawVu1Frame->test.depthTest & -2) | 1;
                        frameDrawVu1Frame->test.depthTest = (frameDrawVu1Frame->test.depthTest & -7) | 2;
                    }
                    gsZbufFields->mask = (gsZbufFields->mask & -2) | !self->frame.attr.zWrite;
                    copyBytes(gsAlphaFields, mgAlpha, 8);
                    int blend = self->frame.attr.blend;
                    if (blend)
                    {
                        if (blend > 0)
                        {
                            gsAlphaFields->blend &= -4;
                            gsAlphaFields->blend = (gsAlphaFields->blend & -13) | 8;
                            gsAlphaFields->blend &= -49;
                            gsAlphaFields->blend = (gsAlphaFields->blend & -193) | 64;
                        }
                        if (self->frame.attr.blend < 0)
                        {
                            gsAlphaFields->blend = (gsAlphaFields->blend & -4) | 2;
                            gsAlphaFields->blend &= -13;
                            gsAlphaFields->blend &= -49;
                            gsAlphaFields->blend = (gsAlphaFields->blend & -193) | 64;
                        }
                    }
                    i += SetGsReg3(i, AddressOf(frameDrawVu1Frame, test), gsZbufFields, gsAlphaFields) << 2;
                }
                if (self->frame.attr.ownLight || self->frame.attr.lightsToAmbient)
                {
                    if (self->frame.attr.lightsToAmbient)
                    {
                        frameDrawVu1Frame->lightR = a2->light0ColorR;
                        frameDrawVu1Frame->lightG = a2->light0ColorG;
                        frameDrawVu1Frame->lightB = a2->light0ColorB;
                        sceVu0CopyMatrix(matrix4, AddressOf(a2, lightDir00));
                        int n7 = int(AddressOf(a2, lightDir00).address);
                        vu0::sub(ctx, vf[15], vf[15], vf[15], 15);
                        storeVector(vf[15], uint32_t(n7));
                        storeVector(vf[15], uint32_t(n7 + 16));
                        storeVector(vf[15], uint32_t(n7 + 32));
                        storeVector(vf[15], uint32_t(n7 + 48));
                        *value = *Pointer<Quad>(int(AddressOf(a2, ambientR).address));
                        a2->ambientR += 0.3f * frameDrawVu1Frame->lightR;
                        a2->ambientG += 0.3f * frameDrawVu1Frame->lightG;
                        a2->ambientB += 0.3f * frameDrawVu1Frame->lightB;
                    }
                    else
                    {
                        sceVu0CopyMatrix(matrix4, AddressOf(a2, lightDir00));
                        int n7 = int(AddressOf(a2, lightDir00).address);
                        vu0::sub(ctx, vf[15], vf[15], vf[15], 15);
                        storeVector(vf[15], uint32_t(n7));
                        storeVector(vf[15], uint32_t(n7 + 16));
                        storeVector(vf[15], uint32_t(n7 + 32));
                        storeVector(vf[15], uint32_t(n7 + 48));
                        *value = *Pointer<Quad>(int(AddressOf(a2, ambientR).address));
                        a2->ambientR = self->frame.attr.ambientR;
                        a2->ambientG = self->frame.attr.ambientG;
                        a2->ambientB = self->frame.attr.ambientB;
                    }
                }
                if (self->frame.attr.visualDirty)
                {
                    Pointer<CVisualVu1> visual = self->visual;
                    callAt<void>(visual->vtable->remakeData, visual, 0);
                }
                self->frame.attr.visualDirty = 0;
                Pointer<CVisualVu1> visual = self->visual;
                i += callAt<int>(visual->vtable->drawVu1, visual, i, matrix, a2, 6, 0, 0, 0) << 2;
                if (self->frame.attr.ownLight || self->frame.attr.lightsToAmbient)
                {
                    sceVu0CopyMatrix(AddressOf(a2, lightDir00), matrix4);
                    *Pointer<Quad>(int(AddressOf(a2, ambientR).address)) = *value;
                }
                if (!a2->drawMode)
                    i += SetGsReg3(i, mgPixelTest, mgZBuffer, mgAlpha) << 2;
            }
            if (!(self->frame.attr.drawFlags & 2))
            {
                for (Pointer<decomp::CFrame> child = self->frame.child; turn(child); child = child->brother)
                {
                    if (!(child->attr.drawFlags & 4))
                        i += callAt<int>(child->vtable->drawVu1, child, i, a2) << 2;
                }
            }
            n5 = (i - n) >> 2;
        }
        return n5;
    }

    // ShadowMatrix(float (*)[4], float (*)[4], float *, float *): it calls sceVu0CopyVector, sceVu0InnerProduct,
    // sceVu0Normalize.
    DC_FUNCTION(0x128f00, "ShadowMatrix__FPA4_fPA4_fPfPf", void, ShadowMatrix, (Pointer<FMatrix> a0, Pointer<FMatrix> a1, int a2, int a3))
    {
        Frame<0x90> frame;
        Pointer<FVector> vector(frame + 0x60);
        Pointer<FVector> vector2(frame + 0x70);
        Pointer<FVector> vector3(frame + 0x80);
        *vector = {a1->m00, a1->m10, a1->m20, 0.0f};
        sceVu0CopyVector(vector2, a2);
        sceVu0CopyVector(vector3, a3);
        Float sceVu0InnerProduct2 = sceVu0InnerProduct(vector3, vector2);
        if (0.0f == sceVu0InnerProduct2)
        {
            vector2->x -= 0.1f * vector3->x;
            vector2->y -= 0.1f * vector3->y;
            vector2->z -= 0.1f * vector3->z;
            sceVu0InnerProduct2 = sceVu0InnerProduct(vector3, vector2);
        }
        Float f2 = 1.0f / sceVu0InnerProduct2;
        Float f3 = vector3->x * f2;
        Float f4 = vector3->y * f2;
        Float f5 = vector3->z * f2;
        sceVu0Normalize(vector, vector);
        Float x4 = vector->x;
        Float y4 = vector->y;
        Float z = vector->z;
        Float f6 = f3 * x4;
        Float f7 = f4 * y4;
        Float f8 = f6 + f7 + f5 * z;
        Float f9 = -1.0f / f8;
        a0->m00 = f9 * (f6 - f8);
        a0->m10 = f9 * (f4 * x4);
        a0->m20 = f9 * (f5 * x4);
        a0->m30 = f9 * -x4;
        a0->m01 = f9 * (f3 * y4);
        a0->m11 = f9 * (f7 - f8);
        a0->m21 = f9 * (f5 * y4);
        a0->m31 = f9 * -y4;
        a0->m02 = f9 * (f3 * z);
        a0->m12 = f9 * (f4 * z);
        a0->m22 = f9 * (f5 * z - f8);
        a0->m32 = f9 * -z;
        a0->m03 = 0.0f;
        a0->m13 = 0.0f;
        a0->m23 = 0.0f;
        a0->m33 = f9 * -f8;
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
        printf(0x298dd0 /* "Alocation Error! %d/%d\n" */, used2, 1690000);
        do
        {
        } while (turn(true));
    }

    // SetTextureInfo(CTexture *, char *, unsigned char *): it calls strcmp, SetTextureInfo.
    DC_FUNCTION(0x134a90, "SetTextureInfo__FP8CTexturePcPUc", void, SetTextureInfo2, (int a0, int a1, int a2))
    {
        int i = a2 + 16;
        int i2 = 0;
        while (turn(uint32_t(i2) < *Pointer<uint32_t>(a2 + 4)))
        {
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
        memcpy(self, a1, 608);
        self->brother = nullptr;
        self->child = nullptr;
        self->parent = nullptr;
        self->matrixValid = 0;
        self->noRotation = 0;
    }

    // CFrame::CFrame(): it calls CFrameAttr::CFrameAttr, CFrame::Initialize.
    DC_FUNCTION(0x12a1c0, "__ct__6CFrameFv", int, CFrame_construct, (Pointer<decomp::CFrame> self))
    {
        self->vtable = CFrameVtable;
        CFrameAttr_construct(AddressOf(self, attr));
        CFrame_Initialize(self);
        return self.address;
    }

    // CFrameVu1::CFrameVu1(): it calls CFrame::CFrame, CFrameVu1::Initialize.
    DC_FUNCTION(0x12a260, "__ct__9CFrameVu1Fv", int, CFrameVu1_construct, (Pointer<CFrameVu1> self))
    {
        CFrame_construct(self);
        self->frame.vtable = CFrameVu1Vtable.as<CFrameVtbl>();
        CFrameVu1_Initialize(self);
        return self.address;
    }

    // CVisual::CVisual(): a leaf (no calls).
    DC_FUNCTION(0x134b60, "__ct__7CVisualFv", void, CVisual_construct, (Pointer<CVisual> self))
    {
        self->vtable = CVisualVtable;
        callAt<void>(self->vtable->initialize, self);
    }

    // CVisualVu1::CVisualVu1(): it calls CVisual::CVisual.
    DC_FUNCTION(0x134f00, "__ct__10CVisualVu1Fv", int, CVisualVu1_construct, (Pointer<CVisualVu1> self))
    {
        CVisual_construct(self);
        self->vtable = CVisualVu1Vtable;
        callAt<void>(self->vtable->initialize, self);
        return self.address;
    }

    // CVisualMDTVu1::CVisualMDTVu1(): it calls CVisualVu1::CVisualVu1, CVisualMDTVu1::Initialize.
    DC_FUNCTION(0x134fb0, "__ct__13CVisualMDTVu1Fv", int, CVisualMDTVu1_construct, (Pointer<CVisualMDTVu1> self))
    {
        CVisualVu1_construct(self);
        self->vtable = CVisualMDTVu1Vtable.address;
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
        int n = callAt<int>(self->frame.vtable->drawVu1, self, a1->current, a2);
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
        Pointer<FVector> vector(frame + 0xc0);
        Pointer<FVector> vector2(frame + 0xd0);
        Pointer<FMatrix> matrix(frame + 0xe0);
        Pointer<FMatrix> matrix2(frame + 0x120);
        Pointer<FVector> vector3(frame + 0x160);
        Pointer<FVector> vector4(frame + 0x170);
        Pointer<FVector> vector5(frame + 0x180);
        Pointer<Quad> value(frame + 0x190);
        Pointer<FVector> vector6(frame + 0x1a0);
        Pointer<FMatrix> matrix3(frame + 0x1b0);
        Pointer<FMatrix> matrix4(frame + 0x1f0);
        R5900Context *ctx = g_machine.ctx;
        auto &vf = ctx->vu0_vf;
        if (!self->vuData || !self->vuDataSize)
            return 0;
        sceVu0CopyVector(vector, AddressOf(a3, gap2B0[0]));
        sceVu0CopyVector(vector2, AddressOf(a3, gap2B0[16]));
        if (a4 != 6 && a4 != 4 && a4)
            MulMatrix(matrix2, AddressOf(a3, gap004[12]), a2);
        else
            MulMatrix(matrix2, AddressOf(a3, gap0BC[20]), a2);
        uint32_t n = a1;
        *Pointer<uint32_t>(a1) = 0x10000000;
        *Pointer<uint32_t>(a1 + 4) = 0;
        *Pointer<uint32_t>(a1 + 8) = 0;
        *Pointer<uint32_t>(a1 + 12) = 0;
        uint32_t n2 = a1 + 16;
        *Pointer<uint32_t>(a1 + 16) = 0;
        *Pointer<uint32_t>(a1 + 20) = 0;
        *Pointer<uint32_t>(a1 + 24) = 0;
        *Pointer<uint32_t>(a1 + 28) = 0x50000004;
        *Pointer<uint32_t>(a1 + 32) = 32771;
        *Pointer<uint32_t>(a1 + 36) = 0x10000000;
        *Pointer<uint32_t>(a1 + 40) = 14;
        *Pointer<uint32_t>(a1 + 44) = 0;
        *Pointer<uint32_t>(a1 + 48) = 0;
        int n3 = a1 + 52;
        *Pointer<uint32_t>(n3) = 0;
        int n4 = n3 + 4;
        *Pointer<uint32_t>(n4) = 26;
        int n5 = n4 + 4;
        *Pointer<uint32_t>(n5) = 0;
        int n6 = n5 + 4;
        int n7 = 0;
        if (!a3->drawMode && !a3->skyFlag)
            n7 = 1;
        int n8 = a3->word324 != 0;
        if (n8)
            n8 = !a3->drawMode;
        *Pointer<uint32_t>(n6) = ((a4 == 15) << 8) | ((!a3->drawMode << 3) | (((n8 & 255) << 5) | 64 | ((n7 & 255) << 4)));
        int n9 = n6 + 4;
        *Pointer<uint32_t>(n9) = 0;
        int n10 = n9 + 4;
        *Pointer<uint32_t>(n10) = 27;
        int n11 = n10 + 4;
        *Pointer<uint32_t>(n11) = 0;
        int n12 = n11 + 4;
        *Pointer<uint32_t>(n12) = uint8_t(a3->fogR) | (uint8_t(a3->fogG) << 8) | (uint8_t(a3->fogB) << 16);
        int n13 = n12 + 4;
        *Pointer<uint32_t>(n13) = 0;
        int n14 = n13 + 4;
        *Pointer<uint32_t>(n14) = 61;
        int n15 = n14 + 4;
        *Pointer<uint32_t>(n15) = 0;
        int n16 = n15 + 4;
        *Pointer<uint32_t>(n16) = 0;
        int n17 = n16 + 4;
        *Pointer<uint32_t>(n17) = 0x300003c;
        int n18 = n17 + 4;
        *Pointer<uint32_t>(n18) = 0x20000aa;
        int n19 = n18 + 4;
        int n20 = n19 + 4;
        *Pointer<uint32_t>(n20) = a4 << 1;
        int n21 = n20 + 4;
        *Pointer<uint32_t>(n21) = a3->frameAttrM;
        int n22 = n21 + 4;
        *Pointer<uint32_t>(n22) = a3->drawFlags;
        int n23 = n22 + 4;
        *Pointer<uint32_t>(n23) = 0;
        int n24 = n23 + 4;
        *Pointer<Quad>(n24) = *matrix2.as<Quad>();
        int n25 = n24 + 16;
        *Pointer<Quad>(n25) = *Pointer<Quad>(frame + 0x130);
        int n26 = n25 + 16;
        *Pointer<Quad>(n26) = *Pointer<Quad>(frame + 0x140);
        int n27 = n26 + 16;
        *Pointer<Quad>(n27) = *Pointer<Quad>(frame + 0x150);
        int n28 = n27 + 16;
        loadVector(vf[4], uint32_t(a2));
        vu0::mul(ctx, vf[4], vf[4], vf[4], 14);
        vu0::mr32(vf[5], vf[4], 12);
        vu0::mr32(vf[6], vf[5], 8);
        vu0::add(ctx, vf[7], vf[4], vf[5], 8);
        vu0::add(ctx, vf[5], vf[6], vf[7], 8);
        ctx->vu0_q_bits = vu0::rsqrt(ctx, vf[0].u[3], vf[5].u[0]);
        Float f2 = Float::raw(vu0::readControl(ctx, g_machine.rt, 22));
        loadVector(vf[4], uint32_t(a2 + 16));
        vu0::mul(ctx, vf[4], vf[4], vf[4], 14);
        vu0::mr32(vf[5], vf[4], 12);
        vu0::mr32(vf[6], vf[5], 8);
        vu0::add(ctx, vf[7], vf[4], vf[5], 8);
        vu0::add(ctx, vf[5], vf[6], vf[7], 8);
        ctx->vu0_q_bits = vu0::rsqrt(ctx, vf[0].u[3], vf[5].u[0]);
        Float f3 = Float::raw(vu0::readControl(ctx, g_machine.rt, 22));
        loadVector(vf[4], uint32_t(a2 + 32));
        vu0::mul(ctx, vf[4], vf[4], vf[4], 14);
        vu0::mr32(vf[5], vf[4], 12);
        vu0::mr32(vf[6], vf[5], 8);
        vu0::add(ctx, vf[7], vf[4], vf[5], 8);
        vu0::add(ctx, vf[5], vf[6], vf[7], 8);
        ctx->vu0_q_bits = vu0::rsqrt(ctx, vf[0].u[3], vf[5].u[0]);
        Float f4 = Float::raw(vu0::readControl(ctx, g_machine.rt, 22));
        if (a3->drawMode)
        {
            sceVu0ScaleVector(vector3, a2, f2 * f2);
            sceVu0ScaleVector(vector4, a2 + 16, f3 * f3);
            sceVu0ScaleVector(vector5, a2 + 32, f4 * f4);
        }
        else
        {
            sceVu0ScaleVector(vector3, a2, f2);
            sceVu0ScaleVector(vector4, a2 + 16, f3);
            sceVu0ScaleVector(vector5, a2 + 32, f4);
        }
        vector3->w = 0.0f;
        vector4->w = 0.0f;
        vector5->w = 0.0f;
        *Pointer<Quad>(n28) = *vector3.as<Quad>();
        int n29 = n28 + 16;
        *Pointer<Quad>(n29) = *vector4.as<Quad>();
        int n30 = n29 + 16;
        *Pointer<Quad>(n30) = *vector5.as<Quad>();
        int n31 = n30 + 16;
        *Pointer<Quad>(n31) = *value;
        int i = n31 + 16;
        if (!a7)
        {
            *Pointer<Quad>(i) = *Pointer<Quad>(int(AddressOf(a3, lightDir00).address));
            *Pointer<Quad>(i + 16) = *Pointer<Quad>(int(AddressOf(a3, lightDir10).address));
            *Pointer<Quad>(i + 32) = *Pointer<Quad>(int(AddressOf(a3, lightDir20).address));
            *Pointer<Quad>(i + 48) = *Pointer<Quad>(int(AddressOf(a3, gap134[12]).address));
            *Pointer<Quad>(i + 64) = *Pointer<Quad>(int(AddressOf(a3, light0ColorR).address));
            *Pointer<Quad>(i + 80) = *Pointer<Quad>(int(AddressOf(a3, gap15C[4]).address));
            *Pointer<Quad>(i + 96) = *Pointer<Quad>(int(AddressOf(a3, gap15C[20]).address));
            *Pointer<Quad>(i + 112) = *Pointer<Quad>(int(AddressOf(a3, gap15C[36]).address));
            *Pointer<Quad>(i + 128) = *Pointer<Quad>(int(AddressOf(a3, ambientR).address));
            *Pointer<Quad>(i + 144) = *Pointer<Quad>(int(AddressOf(a3, projScaleX).address));
            *Pointer<Quad>(i + 160) = *Pointer<Quad>(int(AddressOf(a3, screenCenterX).address));
            *Pointer<Quad>(i + 176) = *Pointer<Quad>(int(AddressOf(a3, farVec2X).address));
            *Pointer<Quad>(i + 192) = *Pointer<Quad>(int(AddressOf(a3, nearVec2X).address));
            int n32 = i + 208;
            *Pointer<uint32_t>(n32) = a3->fogOffset.bits;
            int n33 = n32 + 4;
            *Pointer<uint32_t>(n33) = a3->fogMax.bits;
            int n34 = n33 + 4;
            *Pointer<uint32_t>(n34) = a3->fogMin.bits;
            int n35 = n34 + 4;
            *Pointer<uint32_t>(n35) = a3->fogScale.bits;
            int n36 = n35 + 4;
            int n37;
            if (a3->frameAttrM)
            {
                *vector6 = {a3->eyeX, a3->eyeY, a3->eyeZ, 1.0f};
                sceVu0CopyMatrix(matrix3, a2);
                sceVu0InversMatrix(matrix3, matrix3);
                sceVu0ApplyMatrix(vector6, matrix3, vector6);
                *Pointer<Quad>(n36) = *vector6.as<Quad>();
                n37 = n36 + 16;
            }
            else
                n37 = n36 + 16;
            MulMatrix(matrix4, AddressOf(a3, gap230[0]), AddressOf(a3, gap004[12]));
            MulMatrix(matrix4, matrix4, a2);
            *Pointer<Quad>(n37) = *matrix4.as<Quad>();
            *Pointer<Quad>(n37 + 16) = *Pointer<Quad>(frame + 0x200);
            *Pointer<Quad>(n37 + 32) = *Pointer<Quad>(frame + 0x210);
            *Pointer<Quad>(n37 + 48) = *Pointer<Quad>(frame + 0x220);
            *Pointer<Quad>(n37 + 64) = *Pointer<Quad>(int(AddressOf(a3, screen00).address));
            *Pointer<Quad>(n37 + 80) = *Pointer<Quad>(int(AddressOf(a3, gap274[12]).address));
            *Pointer<Quad>(n37 + 96) = *Pointer<Quad>(int(AddressOf(a3, gap288[8]).address));
            *Pointer<Quad>(n37 + 112) = *Pointer<Quad>(int(AddressOf(a3, screen30).address));
            if (a3->drawMode)
            {
                MulMatrix(matrix, AddressOf(a3, gap2B0[32]), a2);
                MulMatrix(matrix, AddressOf(a3, gap004[12]), matrix);
                MulMatrix(matrix, AddressOf(a3, gap230[0]), matrix);
            }
            int n38;
            if (!a3->drawMode)
            {
                *Pointer<uint32_t>(n37 + 128) = 32768;
                *Pointer<uint32_t>(n37 + 132) = 0x302ec000;
                *Pointer<uint32_t>(n37 + 136) = 1042;
                *Pointer<uint32_t>(n37 + 140) = 0;
                n38 = n37 + 144;
            }
            else
            {
                *Pointer<uint32_t>(n37 + 128) = 32768;
                *Pointer<uint32_t>(n37 + 132) = 0x3022c000;
                *Pointer<uint32_t>(n37 + 136) = 1042;
                *Pointer<uint32_t>(n37 + 140) = 0;
                n38 = n37 + 144;
            }
            *Pointer<uint32_t>(n38) = 32769;
            *Pointer<uint32_t>(n38 + 4) = 0x102e8000;
            *Pointer<uint32_t>(n38 + 8) = 14;
            *Pointer<uint32_t>(n38 + 12) = 0;
            *Pointer<uint32_t>(n38 + 16) = 0;
            *Pointer<uint32_t>(n38 + 20) = 0;
            *Pointer<uint32_t>(n38 + 24) = 63;
            *Pointer<uint32_t>(n38 + 28) = 0;
            i = n38 + 32;
        }
        *Pointer<uint32_t>(n19) = (((i - n20) >> 2 >> 2) << 16) | 0x6c000000;
        if (a3->drawMode)
            i += SetShadowData(i, matrix) << 2;
        *Pointer<uint32_t>(a1) |= (int(i - n2)) >> 2 >> 2;
        *Pointer<uint32_t>(i) = self->vuDataSize | 0x30000000;
        *Pointer<uint32_t>(i + 4) = self->vuData;
        *Pointer<uint32_t>(i + 8) = 0;
        *Pointer<uint32_t>(i + 12) = 0;
        *Pointer<uint32_t>(i + 16) = 0x10000003;
        *Pointer<uint32_t>(i + 20) = 0;
        *Pointer<uint32_t>(i + 24) = 0;
        *Pointer<uint32_t>(i + 28) = 0;
        *Pointer<uint32_t>(i + 32) = 0;
        *Pointer<uint32_t>(i + 36) = 0;
        *Pointer<uint32_t>(i + 40) = 0;
        *Pointer<uint32_t>(i + 44) = 0x50000002;
        *Pointer<uint32_t>(i + 48) = 32769;
        int n32 = i + 52;
        *Pointer<uint32_t>(n32) = 0x10000000;
        int n33 = n32 + 4;
        *Pointer<uint32_t>(n33) = 14;
        int n34 = n33 + 4;
        *Pointer<uint32_t>(n34) = 0;
        int n35 = n34 + 4;
        *Pointer<uint32_t>(n35) = 1;
        int n36 = n35 + 4;
        *Pointer<uint32_t>(n36) = 0;
        int n37 = n36 + 4;
        *Pointer<uint32_t>(n37) = 26;
        int n38 = n37 + 4;
        *Pointer<uint32_t>(n38) = 0;
        return (int(n38 + 4 - n)) >> 2;
    }
    DC_REPLACED(0x135000);
}
