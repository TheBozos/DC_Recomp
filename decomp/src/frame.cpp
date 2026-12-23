// CFrame: a node of a model's hierarchy (its local transform, its world matrix; methods at 0x127bf0.. in
// SCUS_971.11), and the quaternion to matrix conversion it uses.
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
        const Pointer<FMatrix> local(AddressOf(self, restMatrix));
        const Pointer<FVector> translation = AddressOf(local, m30).as<FVector>();
        const FVector kept = *translation;
        QuatToMat(quaternion, local);
        *translation = kept;
    }

    // void CFrame::SetPosition(float x, float y, float z), SetPosition(float *): a new position invalidates the
    // matrix; the same one does nothing (but `touched`).
    DC_FUNCTION(0x127e80, "SetPosition__6CFrameFfff", void, CFrame_SetPosition2, (Pointer<CFrame> self, Float x, Float y, Float z))
    {
        self->touched = 1;
        if (self->position.x == x && self->position.y == y && self->position.z == z)
            return;
        self->position.x = x;
        self->position.y = y;
        self->position.z = z;
        self->matrixValid = 0;
    }
    DC_FUNCTION(0x127ee0, "SetPosition__6CFrameFPf", void, CFrame_SetPosition, (Pointer<CFrame> self, Pointer<Float> xyz))
    {
        self->touched = 1;
        if (self->position.x == xyz[0] && self->position.y == xyz[1] && self->position.z == xyz[2])
            return;
        self->position.x = xyz[0];
        self->position.y = xyz[1];
        self->position.z = xyz[2];
        self->matrixValid = 0;
    }

    // void CFrame::SetScale(float x, float y, float z), SetScale(float *): as SetPosition, without `touched`.
    DC_FUNCTION(0x127f50, "SetScale__6CFrameFfff", void, CFrame_SetScale2, (Pointer<CFrame> self, Float x, Float y, Float z))
    {
        if (self->scale.x == x && self->scale.y == y && self->scale.z == z)
            return;
        self->scale.x = x;
        self->scale.y = y;
        self->scale.z = z;
        self->matrixValid = 0;
    }
    DC_FUNCTION(0x127fb0, "SetScale__6CFrameFPf", void, CFrame_SetScale, (Pointer<CFrame> self, Pointer<Float> xyz))
    {
        if (self->scale.x == xyz[0] && self->scale.y == xyz[1] && self->scale.z == xyz[2])
            return;
        self->scale.x = xyz[0];
        self->scale.y = xyz[1];
        self->scale.z = xyz[2];
        self->matrixValid = 0;
    }

    // void CFrame::GetRotation(float *out): the Euler angles (16 bytes, sceVu0CopyVector), or zeros.
    DC_FUNCTION(0x128e30, "GetRotation__6CFrameFPf", void, CFrame_GetRotation, (Pointer<CFrame> self, Pointer<Float> out))
    {
        if (self->noRotation)
        {
            for (int i = 0; i < 4; ++i)
                out[i] = 0.0f;
        }
        else
        {
            sceVu0CopyVector(out, AddressOf(self, rotation));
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
    DC_FUNCTION(0x128d60, "GetWorldPosition__6CFrameFPfPf", void, CFrame_GetWorldPosition, (Pointer<CFrame> self, Pointer<FVector> out, Pointer<FVector> local))
    {
        Local<FMatrix> world;
        local->w = 1.0f;
        CFrame_GetLWMatrix(self, &world);
        sceVu0ApplyMatrix(out, &world, local);
    }

    // void CFrame::SetRotation(float x, float y, float z): Euler angles; a new rotation invalidates the matrix and
    // sets `changed` bit 0.
    DC_FUNCTION(0x128dc0, "SetRotation__6CFrameFfff", void, CFrame_SetRotation, (Pointer<CFrame> self, Float x, Float y, Float z))
    {
        self->touched = 1;
        self->noRotation = 0;
        self->rotation.w = 0;
        if (self->rotation.x == x && self->rotation.y == y && self->rotation.z == z)
            return;
        self->rotation.x = x;
        self->rotation.y = y;
        self->rotation.z = z;
        self->matrixValid = 0;
        self->rotType |= 1;
    }

    // float *CFrame::GetInverseMatrix(): the inverse of the frame's world matrix (GetLWMatrix, not decompiled, into
    // a matrix on the stack, then sceVu0InversMatrix), kept in the frame.
    DC_FUNCTION(0x128510, "GetInverseMatrix__6CFrameFv", int, CFrame_GetInverseMatrix, (Pointer<CFrame> self))
    {
        Local<FMatrix> world;
        CFrame_GetLWMatrix(self, &world);
        const Pointer<FMatrix> inverse(AddressOf(self, localMatrix));
        sceVu0InversMatrix(inverse, &world);
        return int(inverse.address);
    }

    DC_FUNCTION(0x128700, "SearchFrame__6CFrameFPc", int, CFrame_SearchFrame, (Pointer<CFrame> self, Address name))
    {
        if (StrCmp(AddressOf(self, name[0]), name))
            return self.address;
        for (Pointer<CFrame> child = self->child; turn(bool(child)); child = child->brother)
            if (int found = CFrame_SearchFrame(child, name).address)
                return found;
        return 0;
    }

    // void CFrameAttr::Initialize(): the defaults.
    DC_FUNCTION(0x127cc0, "Initialize__10CFrameAttrFv", void, CFrameAttr_Initialize, (Pointer<FrameAttributes> self))
    {
        self->attrFloat = 0.0f;
        self->renderByte = 0;
        self->byte09 = 0;
        self->visualDirty = 0;
        self->scissor = 0;
        self->renderBit = 0;
        self->byte0D = 0;
        self->word10 = 0;
        self->ownLight = 0;
        self->ambientA = 128.0f;
        self->ambientB = 128.0f;
        self->ambientG = 128.0f;
        self->ambientR = 128.0f;
        self->alphaRef = -1;
        self->drawFlags = 1;
        self->zWrite = 1;
        self->zAlways = 0;
        self->renderAttr = 0;
        self->billboard = 0;
        self->blend = 0;
        self->boxTest = 1;
        self->lightsToAmbient = 0;
        *Pointer<uint32_t>(self.address + 76) = 0;
        *Pointer<uint32_t>(self.address + 72) = 0;
        *Pointer<uint32_t>(self.address + 64) = 0;
        *Pointer<uint32_t>(self.address + 68) = 0x3f800000;
    }

    // CFrameVu1's visual (+ 0x260) and CVisualMDTVu1's model data (+ 0x20).
    DC_FUNCTION(0x12a220, "GetVisual__9CFrameVu1Fv", Pointer<CVisualVu1>, CFrameVu1_GetVisual, (Pointer<CFrameVu1> self))
    {
        return self->visual;
    }
    DC_FUNCTION(0x12a210, "SetVisual__9CFrameVu1FP10CVisualVu1", void, CFrameVu1_SetVisual, (Pointer<CFrameVu1> self, Pointer<CVisualVu1> visual))
    {
        self->visual = visual;
    }
    DC_FUNCTION(0x134f60, "GetMDTDataAddress__13CVisualMDTVu1Fv", int, CVisualMDTVu1_GetMDTDataAddress, (Pointer<CVisualMDTVu1> self))
    {
        return self->mdtData.address;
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
    DC_FUNCTION(0x128080, "SetParent__6CFrameFP6CFrame", void, CFrame_SetParent, (Pointer<CFrame> self, Pointer<CFrame> parent))
    {
        if (self->parent)
            return;
        self->parent = parent;
        if (!parent)
            return;
        CFrame_SetChild(parent, self);
    }

    // CFrame::SetChild(CFrame *): it calls CFrame::SetBrother.
    DC_FUNCTION(0x128120, "SetChild__6CFrameFP6CFrame", void, CFrame_SetChild, (Pointer<CFrame> self, Pointer<CFrame> child))
    {
        if (!child)
        {
            self->child = nullptr;
            return;
        }
        if (self->child)
        {
            CFrame_SetBrother(self->child, child);
            return;
        }
        self->child = child;
        self->child->parent = self;
    }

    // CFrame::SetReference(CFrame *): a leaf (no calls).
    DC_FUNCTION(0x128180, "SetReference__6CFrameFP6CFrame", void, CFrame_SetReference, (Pointer<CFrame> self, Pointer<CFrame> parent))
    {
        if (!parent)
            return;
        self->parent = parent;
        self->isReference = 1;
    }

    // CFrame::DeleteReference(): a leaf (no calls).
    DC_FUNCTION(0x1281a0, "DeleteReference__6CFrameFv", void, CFrame_DeleteReference, (Pointer<CFrame> self))
    {
        self->parent = nullptr;
        self->isReference = 0;
    }

    // CFrame::SetTransMatrix(float (*)[4]): it calls sceVu0CopyMatrix.
    DC_FUNCTION(0x128560, "SetTransMatrix__6CFrameFPA4_f", void, CFrame_SetTransMatrix, (Pointer<CFrame> self, Pointer<FMatrix> matrix))
    {
        sceVu0CopyMatrix(AddressOf(self, restMatrix), matrix);
        self->matrixValid = 0;
    }

    // FrameNameComp(char *, char *): it calls StrCmp.
    DC_FUNCTION(0x1286e0, "FrameNameComp__FPcPc", int, FrameNameComp, (Pointer<char> nameA, Pointer<char> nameB))
    {
        return StrCmp(nameA, nameB);
    }

    // CFrame::ScaleBoundBox(float *): it calls sceVu0AddVector, sceVu0ScaleVector, sceVu0SubVector.
    DC_FUNCTION(0x128920, "ScaleBoundBox__6CFrameFPf", void, CFrame_ScaleBoundBox, (Pointer<CFrame> self, Pointer<FVector> vector))
    {
        Frame<0xd0> frame;
        Pointer<ScaleBoundBoxFrame> scaleBoundBoxFrame(frame + 0x0);
        Pointer<FVector> vector2(frame + 0x70);
        Pointer<FVector> delta(frame + 0x80);
        Pointer<FVector> delta2(frame + 0x90);
        Pointer<FVector> sum(frame + 0xa0);
        Pointer<FVector> sum2(frame + 0xb0);
        sum->x = self->boxA.x;
        sum->y = self->boxA.y;
        sum->z = self->boxA.z;
        sum2->x = self->boxB.x;
        sum2->y = self->boxB.y;
        sum2->z = self->boxB.z;
        sceVu0AddVector(vector2, sum, sum2);
        sceVu0ScaleVector(vector2, vector2, 0.5f);
        sceVu0SubVector(delta, sum, vector2);
        sceVu0SubVector(delta2, sum2, vector2);
        delta->x *= vector->x;
        delta->y *= vector->y;
        delta->z *= vector->z;
        delta2->x *= vector->x;
        delta2->y *= vector->y;
        delta2->z *= vector->z;
        sceVu0AddVector(sum, delta, vector2);
        sceVu0AddVector(sum2, delta2, vector2);
        self->boxA.x = sum->x;
        self->boxA.y = sum->y;
        self->boxA.z = sum->z;
        self->boxB.x = sum2->x;
        self->boxB.y = sum2->y;
        self->boxB.z = sum2->z;
        scaleBoundBoxFrame->corners[0] = int(AddressOf(self, boxB).address);
        scaleBoundBoxFrame->corners[1] = int(AddressOf(self, boxA).address);
        for (int boxCorner = 0; turn(boxCorner < 8); boxCorner++)
        {
            self->boxCorners[boxCorner].w = 1.0f;
            self->boxCorners[boxCorner].x = Pointer<FVector>(scaleBoundBoxFrame->corners[boxCorner & 1])->x;
            self->boxCorners[boxCorner].y = Pointer<FVector>(scaleBoundBoxFrame->corners[(boxCorner & 2) != 0])->y;
            self->boxCorners[boxCorner].z = Pointer<FVector>(scaleBoundBoxFrame->corners[(boxCorner & 4) != 0])->z;
        }
    }

    // ShadowClipBox(float (*)[4], float (*)[4], float (*)[4], RenderInfo *): it calls ApplyMatrixN, VectorMaxMin,
    // VectorMax, VectorMin.
    DC_FUNCTION(0x129130, "ShadowClipBox__FPA4_fPA4_fPA4_fP10RenderInfo", void, ShadowClipBox, (Pointer<FMatrix> matrix, Pointer<FMatrix> matrix2, Pointer<FMatrix> matrix3, int mgRenderInfo2))
    {
        Frame<0x250> frame;
        Pointer<FMatrix> matrix4(frame + 0x50);
        Pointer<FMatrix> matrix5(frame + 0x90);
        Pointer<FVector> vector(frame + 0xa0);
        Pointer<FVector> vector2(frame + 0xb0);
        Pointer<FVector> vector3(frame + 0xc0);
        Pointer<FVector> vector4(frame + 0xd0);
        Pointer<FVector> vector5(frame + 0xe0);
        Pointer<FVector> vector6(frame + 0xf0);
        Pointer<FVector> vector7(frame + 0x100);
        Pointer<FMatrix> matrix6(frame + 0x110);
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
        ApplyMatrixN(matrix6, matrix3, matrix2, 8);
        int clipMatrix = mgRenderInfo2 + 720;
        loadVector(vf[5], matrix3.address);
        loadVector(vf[1], uint32_t(clipMatrix));
        loadVector(vf[2], uint32_t(clipMatrix + 16));
        loadVector(vf[3], uint32_t(clipMatrix + 32));
        loadVector(vf[4], uint32_t(clipMatrix + 48));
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
        storeVector(vf[20], matrix4.address);
        storeVector(vf[21], int(AddressOf(matrix4, m10).address));
        storeVector(vf[22], int(AddressOf(matrix4, m20).address));
        storeVector(vf[23], int(AddressOf(matrix4, m30).address));
        ApplyMatrixN(matrix5, matrix4, matrix2, 8);
        VectorMaxMin3(vector17, vector21, matrix6, vector8, vector9, vector10);
        VectorMaxMin3(vector18, vector22, vector11, vector12, vector13, vector14);
        VectorMaxMin3(vector19, vector23, matrix5, vector, vector2, vector3);
        VectorMaxMin3(vector20, vector24, vector4, vector5, vector6, vector7);
        VectorMax3(vector15, vector17, vector18, vector19, vector20);
        VectorMin2(vector16, vector21, vector22, vector23, vector24);
        for (int i = 0; turn(i < 8); i++)
        {
            Pointer<FVector> corner = matrix6.as<FVector>() + i;
            corner->w = 1.0f;
            corner->x = vector15[(i & 1) != 0].x;
            corner->y = vector15[(i & 2) != 0].y;
            corner->z = vector15[(i & 4) != 0].z;
        }
        ApplyMatrixN(matrix, mgRenderInfo2 + 16, matrix6, 8);
    }

    // CFrame::SetCollision(CCollision *): a leaf (no calls).
    DC_FUNCTION(0x12a190, "SetCollision__6CFrameFP10CCollision", void, CFrame_SetCollision, (Pointer<CFrame> self, Pointer<CCollision> collision))
    {
        self->collision = collision;
    }

    // CFrame::DrawVu1(sceVif1Packet *, RenderInfo *): a leaf (no calls).
    DC_FUNCTION(0x12a1b0, "DrawVu1__6CFrameFP13sceVif1PacketP10RenderInfo", int, CFrame_DrawVu12, (Pointer<CFrame> self, int packet, int unused))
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
    DC_FUNCTION(0x134bb0, "RemakeData__10CVisualVu1FPUi", int, CVisualVu1_RemakeData, (Pointer<CVisualVu1> self, Pointer<int> unused))
    {
        return 0;
    }

    // SetMaterial(unsigned int *, MDT_MATERIAL *): a leaf (no calls).
    DC_FUNCTION(0x134d40, "SetMaterial__FPUiP12MDT_MATERIAL", int, SetMaterial, (Pointer<int> out, int material))
    {
        Frame<0x10> frame;
        Pointer<Quad> values(frame + 0x0);
        if (!material)
            return 20;
        *out = 0;
        out[1] = 0;
        out[2] = 0;
        out[3] = 0x6c040025;
        copyBytes(values, 0x250eb0, 16);
        *(out + 4).as<Quad>() = *Pointer<Quad>(material);
        *(out + 8).as<Quad>() = *Pointer<Quad>(material + 16);
        *(out + 12).as<Quad>() = *Pointer<Quad>(material + 32);
        *(out + 16).as<Quad>() = values[0];
        return 20;
    }

    // CVisualVu1::Initialize(): it calls CVisual::Initialize.
    DC_FUNCTION(0x134ec0, "Initialize__10CVisualVu1Fv", void, CVisualVu1_Initialize, (Pointer<CVisualVu1> self))
    {
        CVisual_Initialize(self);
        self->vuData = nullptr;
        self->vuDataSize = 0;
        self->word10 = 0;
        self->word14 = 0;
    }

    // CVisualMDTVu1::SetMDTDataAddress(unsigned int *): a leaf (no calls).
    DC_FUNCTION(0x134f50, "SetMDTDataAddress__13CVisualMDTVu1FPUi", void, CVisualMDTVu1_SetMDTDataAddress, (Pointer<CVisualMDTVu1> self, Pointer<int> mdtData))
    {
        self->mdtData = mdtData;
    }

    // CVisualMDTVu1::Initialize(): it calls CVisualVu1::Initialize.
    DC_FUNCTION(0x134f70, "Initialize__13CVisualMDTVu1Fv", void, CVisualMDTVu1_Initialize, (Pointer<CVisualMDTVu1> self))
    {
        CVisualVu1_Initialize(self);
        self->allocEachDraw = 0;
        self->mdtData = nullptr;
        self->vuData1 = 0;
        self->vuData0 = 0;
    }

    // CFrame::GetFrameNum(): it calls CFrame::GetFrameNum.
    DC_FUNCTION(0x128020, "GetFrameNum__6CFrameFv", int, CFrame_GetFrameNum, (Pointer<CFrame> self))
    {
        int i = 1;
        for (Pointer<CFrame> child = self->child; turn(child); child = child->brother)
            i += CFrame_GetFrameNum(child);
        return i;
    }

    // CFrame::SetBrother(CFrame *): it calls CFrame::SetBrother.
    DC_FUNCTION(0x1280d0, "SetBrother__6CFrameFP6CFrame", void, CFrame_SetBrother, (Pointer<CFrame> self, Pointer<CFrame> brother))
    {
        if (!brother)
            return;
        if (self->brother)
        {
            CFrame_SetBrother(self->brother, brother);
            return;
        }
        self->brother = brother;
        self->brother->word140 = self;
    }

    // CFrame::GetLWMatrix(float (*)[4]): it calls sceVu0CopyMatrix, sceVu0CopyVector, sceVu0RotMatrixX,
    // sceVu0RotMatrixY, sceVu0RotMatrixZ, sceVu0AddVector, CFrame::GetLWMatrix.
    DC_FUNCTION(0x1281b0, "GetLWMatrix__6CFrameFPA4_f", int, CFrame_GetLWMatrix, (Pointer<CFrame> self, Pointer<FMatrix> matrix))
    {
        Frame<0xc0> frame;
        Pointer<FMatrix> lWMatrix(frame + 0x30);
        Pointer<FMatrix> rotation(frame + 0x70);
        Pointer<FVector> sum(frame + 0xa0);
        Pointer<FVector> vector(frame + 0xb0);
        R5900Context *ctx = g_machine.ctx;
        auto &vf = ctx->vu0_vf;
        auto &acc = ctx->vu0_acc;
        if (self->isReference)
            self->matrixValid = 0;
        int matrixValid = self->matrixValid;
        if (matrixValid)
        {
            Pointer<CFrame> parent = self->parent;
            if (!parent)
            {
                sceVu0CopyMatrix(matrix, AddressOf(self, worldMatrix));
                return matrixValid;
            }
            while (turn(parent))
            {
                matrixValid = parent->matrixValid;
                if (!matrixValid)
                    break;
                parent = parent->parent;
                if (!parent)
                {
                    sceVu0CopyMatrix(matrix, AddressOf(self, worldMatrix));
                    return matrixValid;
                }
            }
        }
        if (self->child)
        {
            self->child->matrixValid = 0;
            Pointer<CFrame> child = self->child;
            if (child->brother)
            {
                while (turn(child->brother))
                {
                    child->brother->matrixValid = 0;
                    child = child->brother;
                }
            }
        }
        int touched = self->touched;
        if (touched)
        {
            int address = int(AddressOf(self, restMatrix).address);
            loadVector(vf[10], int(AddressOf(self, scale).address));
            loadVector(vf[1], uint32_t(address));
            loadVector(vf[2], uint32_t(address + 16));
            loadVector(vf[3], uint32_t(address + 32));
            loadVector(vf[4], uint32_t(address + 48));
            vu0::mul(ctx, vf[1], vf[1], vu0::bc(vf[10], 0), 15);
            vu0::mul(ctx, vf[2], vf[2], vu0::bc(vf[10], 1), 15);
            vu0::mul(ctx, vf[3], vf[3], vu0::bc(vf[10], 2), 15);
            vu0::mul(ctx, vf[4], vf[4], vu0::bc(vf[0], 3), 15);
            storeVector(vf[1], rotation.address);
            storeVector(vf[2], int(AddressOf(rotation, m10).address));
            storeVector(vf[3], int(AddressOf(rotation, m20).address));
            storeVector(vf[4], int(AddressOf(sum, x).address));
            if (self->rotType & 2)
            {
                sceVu0CopyVector(vector, sum);
                rotation->m32 = 0.0f;
                rotation->m31 = 0.0f;
                rotation->m30 = 0.0f;
            }
            if (self->rotType & 1)
            {
                Float rotX = self->rotation.x;
                if (0.0f != rotX)
                    sceVu0RotMatrixX(rotation, rotation, rotX);
                Float rotY = self->rotation.y;
                if (0.0f != rotY)
                    sceVu0RotMatrixY(rotation, rotation, rotY);
                Float rotZ = self->rotation.z;
                if (0.0f != rotZ)
                    sceVu0RotMatrixZ(rotation, rotation, rotZ);
            }
            touched = self->rotType & 2;
            if (touched)
                sceVu0AddVector(sum, vector, AddressOf(self, position));
            else
                sceVu0AddVector(sum, sum, AddressOf(self, position));
        }
        else
            sceVu0CopyMatrix(rotation, AddressOf(self, restMatrix));
        if (!self->parent)
        {
            sceVu0CopyMatrix(AddressOf(self, worldMatrix), rotation);
            sceVu0CopyMatrix(matrix, AddressOf(self, worldMatrix));
            self->matrixValid = 1;
            return touched;
        }
        if (self->parent->attr.billboard)
            sceVu0CopyMatrix(lWMatrix, AddressOf(self->parent, worldMatrix));
        else
            CFrame_GetLWMatrix(self->parent, lWMatrix);
        int address = int(AddressOf(self, worldMatrix).address);
        loadVector(vf[5], rotation.address);
        loadVector(vf[1], lWMatrix.address);
        loadVector(vf[2], int(AddressOf(lWMatrix, m10).address));
        loadVector(vf[3], int(AddressOf(lWMatrix, m20).address));
        loadVector(vf[4], int(AddressOf(lWMatrix, m30).address));
        vu0::mul(ctx, acc, vf[1], vu0::bc(vf[5], 0), 15);
        vu0::madd(ctx, acc, acc, vf[2], vu0::bc(vf[5], 1), 15);
        vu0::madd(ctx, acc, acc, vf[3], vu0::bc(vf[5], 2), 15);
        vu0::madd(ctx, vf[20], acc, vf[4], vu0::bc(vf[5], 3), 15);
        loadVector(vf[6], int(AddressOf(rotation, m10).address));
        loadVector(vf[7], int(AddressOf(rotation, m20).address));
        loadVector(vf[8], int(AddressOf(sum, x).address));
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
        storeVector(vf[20], uint32_t(address));
        storeVector(vf[21], uint32_t(address + 16));
        storeVector(vf[22], uint32_t(address + 32));
        storeVector(vf[23], uint32_t(address + 48));
        sceVu0CopyMatrix(matrix, address);
        self->matrixValid = 1;
        return rotation.address;
    }

    // CFrame::GetBoundBox(CBoxVu0 *, int): it calls sceVu0CopyVector, sceVu0ApplyMatrix, VectorMaxMin,
    // CFrame::GetBoundBox.
    DC_FUNCTION(0x128790, "GetBoundBox__6CFrameFP7CBoxVu0i", void, CFrame_GetBoundBox, (Pointer<CFrame> self, int box, int children))
    {
        Frame<0xa0> frame;
        Pointer<FVector> vector(frame + 0x50);
        Pointer<FVector> vector2(frame + 0x60);
        Pointer<FVector> transformed(frame + 0x70);
        Pointer<FVector> boundBox(frame + 0x80);
        Pointer<FVector> vector3(frame + 0x90);
        *vector = {self->boxB.x, self->boxB.y, self->boxB.z, 1.0f};
        *vector2 = {self->boxA.x, self->boxA.y, self->boxA.z, 1.0f};
        if (!self->parent)
        {
            sceVu0CopyVector(box + 16, vector);
            sceVu0CopyVector(box, vector2);
        }
        else
        {
            sceVu0ApplyMatrix(box, AddressOf(self, restMatrix), AddressOf(self, boxCorners[0]));
            sceVu0CopyVector(box + 16, box);
            for (int i = 1; turn(i < 8); i++)
            {
                sceVu0ApplyMatrix(transformed, AddressOf(self, restMatrix), AddressOf(self, boxCorners[i]));
                int boxMin = box + 16;
                VectorMaxMin2(box, boxMin, transformed, box, boxMin);
            }
        }
        if (children)
        {
            for (Pointer<CFrame> child = self->child; turn(child); child = child->brother)
            {
                CFrame_GetBoundBox(child, boundBox, 1);
                int boxMin = box + 16;
                VectorMaxMin3(box, boxMin, box, boxMin, boundBox, vector3);
            }
        }
    }

    // CFrame::SetAttr(CFrameAttr &, int, int): it calls CFrame::SetAttr.
    DC_FUNCTION(0x128b50, "SetAttr__6CFrameFR10CFrameAttrii", void, CFrame_SetAttr, (Pointer<CFrame> self, Pointer<FrameAttributes> frameAttributes, int children, int mode))
    {
        if (!mode)
            copyBlock(AddressOf(self, attr), frameAttributes, 96, 32);
        else
        {
            if (mode & 1)
                self->attr.drawFlags = uint16_t(frameAttributes->drawFlags);
            if (mode & 2)
                self->attr.attrFloat = frameAttributes->attrFloat;
            if (mode & 4)
                self->attr.scissor = uint8_t(frameAttributes->scissor);
            if (mode & 8)
                self->attr.byte09 = uint8_t(frameAttributes->byte09);
            if (mode & 16)
                self->attr.visualDirty = uint8_t(frameAttributes->visualDirty);
            if (mode & 32)
                self->attr.renderBit = uint8_t(frameAttributes->renderBit);
            if (mode & 64)
                self->attr.renderByte = uint8_t(frameAttributes->renderByte);
            if (mode & 128)
                self->attr.byte0D = uint8_t(frameAttributes->byte0D);
            if (mode & 256)
                self->attr.word10 = frameAttributes->word10;
            if (mode & 512)
                self->attr.ownLight = uint8_t(frameAttributes->ownLight);
            if (mode & 1024)
                *AddressOf(self, attr.ambientR).as<Quad>() = *AddressOf(frameAttributes, ambientR).as<Quad>();
            if (mode & 2048)
                self->attr.alphaRef = uint16_t(frameAttributes->alphaRef);
            if (mode & 4096)
                self->attr.zWrite = uint8_t(frameAttributes->zWrite);
            if (mode & 8192)
                self->attr.renderAttr = uint16_t(frameAttributes->renderAttr);
            if (mode & 16384)
                self->attr.billboard = uint16_t(frameAttributes->billboard);
            if (mode & 32768)
                self->attr.blend = uint16_t(frameAttributes->blend);
            if (mode & 0x10000)
                self->attr.zAlways = uint8_t(frameAttributes->zAlways);
        }
        if (children)
        {
            for (Pointer<CFrame> child = self->child; turn(child); child = child->brother)
                CFrame_SetAttr(child, frameAttributes, 1, mode);
        }
    }

    // SetShadowData(unsigned int *, float (*)[4]): a leaf (no calls).
    DC_FUNCTION(0x134c90, "SetShadowData__FPUiPA4_f", int, SetShadowData, (Pointer<int> out, Pointer<FMatrix> matrix))
    {
        *out = 0;
        out[1] = 0;
        out[2] = 0;
        out[3] = 0x6c080029;
        out[4] = 32769;
        out[5] = 0x102e8000;
        out[6] = 14;
        out[7] = 0;
        out[8] = 104;
        out[9] = 128;
        out[10] = 66;
        out[11] = 0;
        out[12] = 32769;
        out[13] = 0x102e8000;
        out[14] = 14;
        out[15] = 0;
        out[16] = 98;
        out[17] = 128;
        out[18] = 66;
        out[19] = 0;
        *(out + 20).as<Quad>() = *matrix.as<Quad>();
        *(out + 24).as<Quad>() = *AddressOf(matrix, m10).as<Quad>();
        *(out + 28).as<Quad>() = *AddressOf(matrix, m20).as<Quad>();
        *(out + 32).as<Quad>() = *AddressOf(matrix, m30).as<Quad>();
        return 36;
    }

    // SetTEX0(unsigned int *, unsigned long, unsigned long): a leaf (no calls).
    DC_FUNCTION(0x134dc0, "SetTEX0__FPUiUlUl", int, SetTEX0, (Pointer<int> visualVuData, uint64_t tex, uint64_t tex2))
    {
        *visualVuData = 0;
        visualVuData[1] = 0;
        visualVuData[2] = 0;
        if (!tex2)
            tex2 = *mgTEX1Env.as<uint64_t>();
        Pointer<int> words;
        if (tex2)
        {
            visualVuData[3] = 0x50000003;
            visualVuData[4] = 32770;
            visualVuData[5] = 0x10000000;
            visualVuData[6] = 14;
            visualVuData[7] = 0;
            words = visualVuData + 8;
        }
        else
        {
            visualVuData[3] = 0x50000002;
            visualVuData[4] = 32769;
            visualVuData[5] = 0x10000000;
            visualVuData[6] = 14;
            visualVuData[7] = 0;
            words = visualVuData + 8;
        }
        *words = tex;
        words[1] = int(tex >> 32) & -1;
        words[2] = 6;
        words[3] = 0;
        if (!tex2)
            return 12;
        words[4] = tex2;
        words[5] = int(tex2 >> 32) & -1;
        words[6] = 20;
        words[7] = 0;
        return 16;
    }

    // CFrameVu1::DrawVu1(unsigned int *, RenderInfo *): it calls CFrame::GetWorldPosition, CFrame::GetLWMatrix,
    // DistVector, sceVu0CopyMatrix, sceVu0SubVector, sceVu0Normalize, sceVu0UnitMatrix, sceVu0ScaleVector and others.
    DC_FUNCTION(0x129400, "DrawVu1__9CFrameVu1FPUiP10RenderInfo", int, CFrameVu1_DrawVu1, (Pointer<CFrameVu1> self, Pointer<int> out, Pointer<MgRenderInfo> mgRenderInfo2))
    {
        Frame<0x2f0> frame;
        Pointer<FrameDrawVu1Frame> frameDrawVu1Frame(frame + 0x0);
        Pointer<FMatrix> worldMatrix(frame + 0xa0);
        Pointer<FVector> scaled(frame + 0xb0);
        Pointer<FVector> delta(frame + 0xc0);
        Pointer<FMatrix> matrix(frame + 0xe0);
        Pointer<FMatrix> matrix2(frame + 0x120);
        Pointer<FMatrix> matrix3(frame + 0x160);
        Pointer<Quad> savedAmbient(frame + 0x1a0);
        Pointer<FVector> delta2(frame + 0x1b0);
        Pointer<FVector> worldPos(frame + 0x1c0);
        Pointer<FVector> local(frame + 0x1d0);
        Pointer<FMatrix> matrix4(frame + 0x1e0);
        Pointer<FMatrix> lWMatrix(frame + 0x260);
        Pointer<FVector> vector(frame + 0x270);
        Pointer<FVector> vector2(frame + 0x280);
        Pointer<GsZbufFields> gsZbufFields(frame + 0x2e0);
        Pointer<GsAlphaFields> gsAlphaFields(frame + 0x2e8);
        R5900Context *ctx = g_machine.ctx;
        auto &vf = ctx->vu0_vf;
        auto &acc = ctx->vu0_acc;
        int address = out.address;
        int start = address;
        *local = {0.0f, 0.0f, 0.0f, 1.0f};
        int allInside = 0;
        int corner = 0;
        int flag = 1;
        copyBytes(AddressOf(frameDrawVu1Frame, test), mgPixelTest, 16);
        if (self->attr.billboard)
        {
            self->matrixValid = 0;
            CFrame_GetWorldPosition(self, worldPos, local);
            CFrame_GetLWMatrix(self, lWMatrix);
            Float distance = DistVector(lWMatrix);
            Float distance2 = DistVector(vector);
            Float distance3 = DistVector(vector2);
            if (self->attr.billboard & 2 && !(self->attr.billboard & 1))
            {
                sceVu0CopyMatrix(worldMatrix, mgUnitMatrix);
                sceVu0SubVector(delta, AddressOf(mgRenderInfo2, viewPoint), worldPos);
                delta->y = 0.0f;
                delta->w = 0.0f;
                sceVu0Normalize(delta, delta);
                worldMatrix->m00 = delta->z;
                worldMatrix->m02 = -delta->x;
            }
            if (self->attr.billboard & 2 && self->attr.billboard & 1)
            {
                sceVu0UnitMatrix(matrix2);
                sceVu0SubVector(delta2, AddressOf(mgRenderInfo2, viewPoint), worldPos);
                sceVu0Normalize(delta2, delta2);
                Float y = delta2->y;
                delta2->y = 0.0f;
                delta2->w = 0.0f;
                Float distance4 = DistVector(delta2);
                matrix2->m11 = distance4;
                matrix2->m12 = -y;
                matrix2->m21 = y;
                matrix2->m22 = distance4;
                sceVu0CopyMatrix(worldMatrix, mgUnitMatrix);
                sceVu0SubVector(delta, AddressOf(mgRenderInfo2, viewPoint), worldPos);
                delta->y = 0.0f;
                delta->w = 0.0f;
                sceVu0Normalize(delta, delta);
                worldMatrix->m00 = delta->z;
                worldMatrix->m02 = -delta->x;
                loadVector(vf[5], matrix2.address);
                loadVector(vf[1], worldMatrix.address);
                loadVector(vf[2], int(AddressOf(scaled, x).address));
                loadVector(vf[3], int(AddressOf(delta, x).address));
                loadVector(vf[4], int(AddressOf(worldMatrix, m30).address));
                vu0::mul(ctx, acc, vf[1], vu0::bc(vf[5], 0), 15);
                vu0::madd(ctx, acc, acc, vf[2], vu0::bc(vf[5], 1), 15);
                vu0::madd(ctx, acc, acc, vf[3], vu0::bc(vf[5], 2), 15);
                vu0::madd(ctx, vf[20], acc, vf[4], vu0::bc(vf[5], 3), 15);
                loadVector(vf[6], int(AddressOf(matrix2, m10).address));
                loadVector(vf[7], int(AddressOf(matrix2, m20).address));
                loadVector(vf[8], int(AddressOf(matrix2, m30).address));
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
                storeVector(vf[20], worldMatrix.address);
                storeVector(vf[21], int(AddressOf(scaled, x).address));
                storeVector(vf[22], int(AddressOf(delta, x).address));
                storeVector(vf[23], int(AddressOf(worldMatrix, m30).address));
            }
            sceVu0ScaleVector(worldMatrix, worldMatrix, distance);
            sceVu0ScaleVector(scaled, scaled, distance2);
            sceVu0ScaleVector(delta, delta, distance3);
            worldMatrix->m30 = worldPos->x;
            worldMatrix->m31 = worldPos->y;
            worldMatrix->m32 = worldPos->z;
            copyBytes(AddressOf(self, worldMatrix), worldMatrix, 64);
            if (self->child)
            {
                self->child->matrixValid = 0;
                Pointer<CFrame> child = self->child;
                if (child->brother)
                {
                    while (turn(child->brother))
                    {
                        child->brother->matrixValid = 0;
                        child = child->brother;
                    }
                }
            }
            self->matrixValid = 1;
        }
        else
            CFrame_GetLWMatrix(self, worldMatrix);
        int result;
        if (!(self->attr.drawFlags & 1) && self->attr.drawFlags & 2)
            result = 0;
        else
        {
            if (mgRenderInfo2->drawMode)
                ShadowMatrix(AddressOf(mgRenderInfo2, shadowMatrix), AddressOf(mgRenderInfo2, lightDirs), AddressOf(mgRenderInfo2, shadowPoint), AddressOf(mgRenderInfo2, shadowNormal));
            if (self->visual && self->attr.drawFlags && self->attr.boxTest)
            {
                int address2 = int(AddressOf(mgRenderInfo2, viewMatrix).address);
                loadVector(vf[5], worldMatrix.address);
                loadVector(vf[1], uint32_t(address2));
                loadVector(vf[2], uint32_t(address2 + 16));
                loadVector(vf[3], uint32_t(address2 + 32));
                loadVector(vf[4], uint32_t(address2 + 48));
                vu0::mul(ctx, acc, vf[1], vu0::bc(vf[5], 0), 15);
                vu0::madd(ctx, acc, acc, vf[2], vu0::bc(vf[5], 1), 15);
                vu0::madd(ctx, acc, acc, vf[3], vu0::bc(vf[5], 2), 15);
                vu0::madd(ctx, vf[20], acc, vf[4], vu0::bc(vf[5], 3), 15);
                loadVector(vf[6], int(AddressOf(scaled, x).address));
                loadVector(vf[7], int(AddressOf(delta, x).address));
                loadVector(vf[8], int(AddressOf(worldMatrix, m30).address));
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
                Float projScaleX = 1.0f / mgRenderInfo2->projScaleX;
                if (mgRenderInfo2->drawMode)
                {
                    ShadowClipBox(matrix4, AddressOf(self, boxCorners[0]), worldMatrix, mgRenderInfo2);
                    loadVector(vf[10], matrix4.address);
                    loadVector(vf[11], int(AddressOf(matrix4, m10).address));
                    loadVector(vf[12], int(AddressOf(matrix4, m20).address));
                    loadVector(vf[13], int(AddressOf(matrix4, m30).address));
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
                    ApplyMatrixN(matrix4, matrix, AddressOf(self, boxCorners[0]), 8);
                    loadVector(vf[10], matrix4.address);
                    loadVector(vf[11], int(AddressOf(matrix4, m10).address));
                    loadVector(vf[12], int(AddressOf(matrix4, m20).address));
                    loadVector(vf[13], int(AddressOf(matrix4, m30).address));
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
                Float nearDist = mgRenderInfo2->nearDist;
                Float word31C = asFloat(mgRenderInfo2->word31C);
                loopTurned();
                flag = 0;
                Float limitX;
                Float limitY;
                if (self->attr.visualDirty)
                {
                    limitX = 2.0f * (Float::raw(portSite(0x129ab4, {}, 2)) * projScaleX);
                    limitY = 2.0f * (112.0f * projScaleX);
                }
                else
                {
                    limitX = Float::raw(portSite(0x129ae4, {}, 2)) * projScaleX;
                    limitY = 112.0f * projScaleX;
                }
                if (frameDrawVu1Frame->clipMin.x <= limitX && frameDrawVu1Frame->clipMax.x >= -limitX && frameDrawVu1Frame->clipMin.y <= limitY && frameDrawVu1Frame->clipMax.y >= -limitY && frameDrawVu1Frame->clipMax.z >= nearDist)
                {
                    if (frameDrawVu1Frame->clipMin.z < word31C)
                        allInside = 8;
                    limitX = 0.96f * (2048.0f * projScaleX);
                    if (frameDrawVu1Frame->clipMin.z > nearDist && frameDrawVu1Frame->clipMax.x < limitX && frameDrawVu1Frame->clipMin.x > -limitX && frameDrawVu1Frame->clipMax.y < limitX && frameDrawVu1Frame->clipMin.y > -limitX)
                        corner = 8;
                    flag = 1;
                }
            }
            mgRenderInfo2->word31C = self->attr.attrFloat.bits;
            allInside = allInside && corner < 8;
            if (allInside)
                allInside = self->attr.scissor || mgRenderInfo2->scissorForce;
            mgRenderInfo2->scissor = allInside & 255;
            mgRenderInfo2->word324 = self->attr.renderByte;
            mgRenderInfo2->frameAttrM = self->attr.renderAttr;
            mgRenderInfo2->drawFlags = 0;
            if (corner < 8 || self->attr.visualDirty)
                mgRenderInfo2->drawFlags |= 1;
            if (self->attr.visualDirty)
                flag = 1;
            if (mgRenderInfo2->scissor)
                mgRenderInfo2->drawFlags |= 2;
            if (self->attr.renderBit)
                mgRenderInfo2->drawFlags |= 4;
            if (self->visual && flag && self->attr.drawFlags)
            {
                if (!mgRenderInfo2->drawMode)
                {
                    if (self->attr.alphaRef >= 0)
                        *Pointer<uint16_t>(frame + 0x2d8) = (*Pointer<uint16_t>(frame + 0x2d8) & -4081) | (uint8_t(uint16_t(self->attr.alphaRef)) << 4);
                    if (self->attr.zAlways)
                    {
                        frameDrawVu1Frame->test.depthTest = (frameDrawVu1Frame->test.depthTest & -2) | 1;
                        frameDrawVu1Frame->test.depthTest = (frameDrawVu1Frame->test.depthTest & -7) | 2;
                    }
                    gsZbufFields->mask = (gsZbufFields->mask & -2) | !self->attr.zWrite;
                    copyBytes(gsAlphaFields, mgAlpha, 8);
                    int blend = self->attr.blend;
                    if (blend)
                    {
                        if (blend > 0)
                        {
                            gsAlphaFields->blend &= -4;
                            gsAlphaFields->blend = (gsAlphaFields->blend & -13) | 8;
                            gsAlphaFields->blend &= -49;
                            gsAlphaFields->blend = (gsAlphaFields->blend & -193) | 64;
                        }
                        if (self->attr.blend < 0)
                        {
                            gsAlphaFields->blend = (gsAlphaFields->blend & -4) | 2;
                            gsAlphaFields->blend &= -13;
                            gsAlphaFields->blend &= -49;
                            gsAlphaFields->blend = (gsAlphaFields->blend & -193) | 64;
                        }
                    }
                    address += SetGsReg3(address, AddressOf(frameDrawVu1Frame, test), gsZbufFields, gsAlphaFields) << 2;
                }
                if (self->attr.ownLight || self->attr.lightsToAmbient)
                {
                    if (self->attr.lightsToAmbient)
                    {
                        frameDrawVu1Frame->lightR = mgRenderInfo2->lightColors.m00;
                        frameDrawVu1Frame->lightG = mgRenderInfo2->lightColors.m01;
                        frameDrawVu1Frame->lightB = mgRenderInfo2->lightColors.m02;
                        sceVu0CopyMatrix(matrix3, AddressOf(mgRenderInfo2, lightDirs));
                        allInside = int(AddressOf(mgRenderInfo2, lightDirs).address);
                        vu0::sub(ctx, vf[15], vf[15], vf[15], 15);
                        storeVector(vf[15], uint32_t(allInside));
                        storeVector(vf[15], uint32_t(allInside + 16));
                        storeVector(vf[15], uint32_t(allInside + 32));
                        storeVector(vf[15], uint32_t(allInside + 48));
                        *savedAmbient = *AddressOf(mgRenderInfo2, ambient).as<Quad>();
                        mgRenderInfo2->ambient.x += 0.3f * frameDrawVu1Frame->lightR;
                        mgRenderInfo2->ambient.y += 0.3f * frameDrawVu1Frame->lightG;
                        mgRenderInfo2->ambient.z += 0.3f * frameDrawVu1Frame->lightB;
                    }
                    else
                    {
                        sceVu0CopyMatrix(matrix3, AddressOf(mgRenderInfo2, lightDirs));
                        allInside = int(AddressOf(mgRenderInfo2, lightDirs).address);
                        vu0::sub(ctx, vf[15], vf[15], vf[15], 15);
                        storeVector(vf[15], uint32_t(allInside));
                        storeVector(vf[15], uint32_t(allInside + 16));
                        storeVector(vf[15], uint32_t(allInside + 32));
                        storeVector(vf[15], uint32_t(allInside + 48));
                        *savedAmbient = *AddressOf(mgRenderInfo2, ambient).as<Quad>();
                        mgRenderInfo2->ambient.x = self->attr.ambientR;
                        mgRenderInfo2->ambient.y = self->attr.ambientG;
                        mgRenderInfo2->ambient.z = self->attr.ambientB;
                    }
                }
                if (self->attr.visualDirty)
                {
                    Pointer<CVisualVu1> visual = self->visual;
                    visual->vtable->remakeData(visual, 0);
                }
                self->attr.visualDirty = 0;
                Pointer<CVisualVu1> visual = self->visual;
                address += visual->vtable->drawVu1(visual, address, worldMatrix, mgRenderInfo2, 6, 0, 0, 0) << 2;
                if (self->attr.ownLight || self->attr.lightsToAmbient)
                {
                    sceVu0CopyMatrix(AddressOf(mgRenderInfo2, lightDirs), matrix3);
                    *AddressOf(mgRenderInfo2, ambient).as<Quad>() = *savedAmbient;
                }
                if (!mgRenderInfo2->drawMode)
                    address += SetGsReg3(address, mgPixelTest, mgZBuffer, mgAlpha) << 2;
            }
            if (!(self->attr.drawFlags & 2))
            {
                for (Pointer<CFrame> child = self->child; turn(child); child = child->brother)
                {
                    if (!(child->attr.drawFlags & 4))
                        address += callAt<int>(child->vtable->drawVu1, child, address, mgRenderInfo2) << 2;
                }
            }
            result = (address - start) >> 2;
        }
        return result;
    }

    // ShadowMatrix(float (*)[4], float (*)[4], float *, float *): it calls sceVu0CopyVector, sceVu0InnerProduct,
    // sceVu0Normalize.
    DC_FUNCTION(0x128f00, "ShadowMatrix__FPA4_fPA4_fPfPf", void, ShadowMatrix, (Pointer<FMatrix> matrix, Pointer<FMatrix> matrix2, Pointer<Float> shadowPoint, Pointer<Float> shadowNormal))
    {
        Frame<0x90> frame;
        Pointer<FVector> direction(frame + 0x60);
        Pointer<FVector> vector(frame + 0x70);
        Pointer<FVector> vector2(frame + 0x80);
        *direction = {matrix2->m00, matrix2->m10, matrix2->m20, 0.0f};
        sceVu0CopyVector(vector, shadowPoint);
        sceVu0CopyVector(vector2, shadowNormal);
        Float dot = sceVu0InnerProduct(vector2, vector);
        if (0.0f == dot)
        {
            vector->x -= 0.1f * vector2->x;
            vector->y -= 0.1f * vector2->y;
            vector->z -= 0.1f * vector2->z;
            dot = sceVu0InnerProduct(vector2, vector);
        }
        Float dotX = 1.0f / dot;
        Float x = vector2->x * dotX;
        Float y = vector2->y * dotX;
        Float z = vector2->z * dotX;
        sceVu0Normalize(direction, direction);
        Float x2 = direction->x;
        Float y2 = direction->y;
        Float z2 = direction->z;
        dotX = x * x2;
        Float dotY = y * y2;
        Float dotAll = dotX + dotY + z * z2;
        Float scale = -1.0f / dotAll;
        matrix->m00 = scale * (dotX - dotAll);
        matrix->m10 = scale * (y * x2);
        matrix->m20 = scale * (z * x2);
        matrix->m30 = scale * -x2;
        matrix->m01 = scale * (x * y2);
        matrix->m11 = scale * (dotY - dotAll);
        matrix->m21 = scale * (z * y2);
        matrix->m31 = scale * -y2;
        matrix->m02 = scale * (x * z2);
        matrix->m12 = scale * (y * z2);
        matrix->m22 = scale * (z * z2 - dotAll);
        matrix->m32 = scale * -z2;
        matrix->m03 = 0.0f;
        matrix->m13 = 0.0f;
        matrix->m23 = 0.0f;
        matrix->m33 = scale * -dotAll;
    }

    // CFrame::DrawVu1(unsigned int *, RenderInfo *): a leaf (no calls).
    DC_FUNCTION(0x12a1a0, "DrawVu1__6CFrameFPUiP10RenderInfo", int, CFrame_DrawVu1, (Pointer<CFrame> self, Pointer<int> unused, int unused2))
    {
        return 0;
    }

    // CDataAlloc<1,1690000>::Align64(): it calls printf.
    DC_FUNCTION(0x127aa0, "Align64__21CDataAlloc<1,1690000>Fv", void, CDataAlloc_1_1690000_Align64, (Pointer<CDataAlloc1690000> self))
    {
        int over = (self.address + (self->used << 4)) & 63;
        if (over)
            self->used = self->used + (uint32_t(64 - over) >> 4);
        int used = self->used;
        if (used < 1690000)
            return;
        printf("Alocation Error! %d/%d\n", used, 1690000);
        for (;;)
            loopTurned();
    }

    // SetTextureInfo(CTexture *, char *, unsigned char *): it calls strcmp, SetTextureInfo.
    DC_FUNCTION(0x134a90, "SetTextureInfo__FP8CTexturePcPUc", void, SetTextureInfo2, (Pointer<CTexture> texture, Pointer<char> textureHeader, Pointer<int> tim2Header))
    {
        Pointer<int> words = tim2Header + 4;
        for (int i = 0; turn(uint32_t(i) < uint32_t(tim2Header[1])); i++, words += 12)
        {
            if (!textureHeader || !*textureHeader || !strcmp(words, textureHeader))
                SetTextureInfo(texture, words, tim2Header.address + words[8]);
        }
    }

    // CFrameVu1::__as(CFrameVu1 &): it calls CFrame::__as.
    DC_FUNCTION(0x12a2b0, "__as__9CFrameVu1FR9CFrameVu1", void, CFrameVu1_assign, (Pointer<CFrameVu1> self, Pointer<CFrameVu1> frame2))
    {
        CFrame_assign(self, frame2);
        self->visual = frame2->visual;
    }

    // CDataAlloc2<1>::CDataAlloc2<1>(int): a leaf (no calls).
    DC_FUNCTION(0x127b40, "__ct__14CDataAlloc2<1>Fi", Pointer<CDataAlloc2>, CDataAlloc2_1_construct2, (Pointer<CDataAlloc2> self, int size))
    {
        self->size = size;
        self->used = 0;
        self->word04 = 0;
        if (size < 0)
            return self;
        self->base = self->word04;
        return self;
    }

    // __nw(...): a leaf (no calls).
    DC_FUNCTION(0x127b80, "__nw__FUiP1", int, operator_new, (int unused, int n1_Alloc))
    {
        return n1_Alloc;
    }

    // __nwa(...): a leaf (no calls).
    DC_FUNCTION(0x127b90, "__nwa__FUiP1", int, operator_new_array, (int unused, int n1_Alloc))
    {
        return n1_Alloc;
    }

    // CFrame::__as(CFrame &): it calls memcpy.
    DC_FUNCTION(0x128eb0, "__as__6CFrameFR6CFrame", void, CFrame_assign, (Pointer<CFrame> self, Pointer<CFrame> frame2))
    {
        memcpy(self, frame2, 608);
        self->brother = nullptr;
        self->child = nullptr;
        self->parent = nullptr;
        self->matrixValid = 0;
        self->noRotation = 0;
    }

    // CFrame::CFrame(): it calls CFrameAttr::CFrameAttr, CFrame::Initialize.
    DC_FUNCTION(0x12a1c0, "__ct__6CFrameFv", Pointer<CFrame>, CFrame_construct, (Pointer<CFrame> self))
    {
        self->vtable = CFrameVtable;
        CFrameAttr_construct(AddressOf(self, attr));
        CFrame_Initialize(self);
        return self;
    }

    // CFrameVu1::CFrameVu1(): it calls CFrame::CFrame, CFrameVu1::Initialize.
    DC_FUNCTION(0x12a260, "__ct__9CFrameVu1Fv", Pointer<CFrameVu1>, CFrameVu1_construct, (Pointer<CFrameVu1> self))
    {
        CFrame_construct(self);
        self->vtable = CFrameVu1Vtable.as<CFrameVtbl>();
        CFrameVu1_Initialize(self);
        return self;
    }

    // CVisual::CVisual(): a leaf (no calls).
    DC_FUNCTION(0x134b60, "__ct__7CVisualFv", void, CVisual_construct, (Pointer<CVisual> self))
    {
        self->vtable = CVisualVtable;
        self->vtable->initialize(self);
    }

    // CVisualVu1::CVisualVu1(): it calls CVisual::CVisual.
    DC_FUNCTION(0x134f00, "__ct__10CVisualVu1Fv", Pointer<CVisualVu1>, CVisualVu1_construct, (Pointer<CVisualVu1> self))
    {
        CVisual_construct(self);
        self->vtable = CVisualVu1Vtable;
        self->vtable->initialize(self);
        return self;
    }

    // CVisualMDTVu1::CVisualMDTVu1(): it calls CVisualVu1::CVisualVu1, CVisualMDTVu1::Initialize.
    DC_FUNCTION(0x134fb0, "__ct__13CVisualMDTVu1Fv", Pointer<CVisualMDTVu1>, CVisualMDTVu1_construct, (Pointer<CVisualMDTVu1> self))
    {
        CVisualVu1_construct(self);
        self->vtable = CVisualMDTVu1Vtable.address;
        CVisualMDTVu1_Initialize(self);
        return self;
    }

    // SetGsReg3(unsigned int *, unsigned long *, unsigned long *, unsigned long *): a leaf (no calls).
    DC_FUNCTION(0x129360, "SetGsReg3__FPUiPUlPUlPUl", int, SetGsReg3, (int packet, Pointer<uint64_t> alpha, Pointer<uint64_t> testReg, Pointer<uint64_t> zbuf))
    {
        *Pointer<uint32_t>(packet) = 0x10000005;
        *Pointer<uint32_t>(packet + 4) = 0;
        *Pointer<uint32_t>(packet + 8) = 0;
        *Pointer<uint32_t>(packet + 12) = 0;
        *Pointer<uint32_t>(packet + 16) = 0;
        *Pointer<uint32_t>(packet + 20) = 0;
        *Pointer<uint32_t>(packet + 24) = 0;
        *Pointer<uint32_t>(packet + 28) = 0x50000004;
        *Pointer<uint32_t>(packet + 32) = 32769;
        *Pointer<uint32_t>(packet + 36) = 0x30000000;
        *Pointer<uint32_t>(packet + 40) = 3822;
        *Pointer<uint32_t>(packet + 44) = 0;
        *Pointer<uint64_t>(packet + 48) = *alpha;
        *Pointer<uint32_t>(packet + 56) = 71;
        *Pointer<uint32_t>(packet + 60) = 0;
        *Pointer<uint64_t>(packet + 64) = *testReg;
        *Pointer<uint32_t>(packet + 72) = 78;
        *Pointer<uint32_t>(packet + 76) = 0;
        *Pointer<uint64_t>(packet + 80) = *zbuf;
        *Pointer<uint32_t>(packet + 88) = 66;
        *Pointer<uint32_t>(packet + 92) = 0;
        return 24;
    }
    DC_REPLACED(0x129360);

    // CFrameVu1::DrawVu1(sceVif1Packet *, RenderInfo *): it calls sceVif1PkTerminate, sceVif1PkReserve.
    DC_FUNCTION(0x12a110, "DrawVu1__9CFrameVu1FP13sceVif1PacketP10RenderInfo", int, CFrameVu1_DrawVu12, (Pointer<CFrameVu1> self, Pointer<Vif1Packet> vif1Packet, int renderInfo))
    {
        sceVif1PkTerminate(vif1Packet.address);
        int drawVu = self->vtable->drawVu1(self, vif1Packet->current, renderInfo);
        sceVif1PkReserve(vif1Packet.address, drawVu);
        return drawVu;
    }
    DC_REPLACED(0x12a110);

    // CVisualVu1::DrawVu1(sceVif1Packet *, float (*)[4], RenderInfo *, VU1_PROGRAM, i *, int): it calls
    // sceVif1PkTerminate, CVisualVu1::DrawVu1, sceVif1PkReserve.
    DC_FUNCTION(0x134bc0, "DrawVu1__10CVisualVu1FP13sceVif1PacketPA4_fP10RenderInfo11VU1_PROGRAMP1ii", int, CVisualVu1_DrawVu1, (Pointer<CVisualVu1> self, Pointer<Vif1Packet> vif1Packet, Pointer<FMatrix> matrix, int mgRenderInfo2, int program, int colors, int colorCount, int keepLights))
    {
        sceVif1PkTerminate(vif1Packet.address);
        int packetWords = CVisualVu1_DrawVu12(self, vif1Packet->current, matrix, mgRenderInfo2, program, colors, colorCount, keepLights);
        sceVif1PkReserve(vif1Packet.address, packetWords);
        return packetWords;
    }
    DC_REPLACED(0x134bc0);

    // CVisualVu1::DrawVu1(unsigned int *, float (*)[4], RenderInfo *, VU1_PROGRAM, i *, int): it calls
    // sceVu0CopyVector, MulMatrix, sceVu0ScaleVector, sceVu0CopyMatrix, sceVu0InversMatrix, sceVu0ApplyMatrix,
    // SetShadowData.
    DC_FUNCTION(0x135000, "DrawVu1__10CVisualVu1FPUiPA4_fP10RenderInfo11VU1_PROGRAMP1ii", int, CVisualVu1_DrawVu12, (Pointer<CVisualVu1> self, Pointer<int> current, Pointer<FMatrix> matrix, Pointer<MgRenderInfo> mgRenderInfo2, int program, int unused, int unused2, int keepLights))
    {
        Frame<0x230> frame;
        Pointer<FVector> shadowPoint(frame + 0xc0);
        Pointer<FVector> shadowNormal(frame + 0xd0);
        Pointer<FMatrix> product(frame + 0xe0);
        Pointer<FMatrix> product2(frame + 0x120);
        Pointer<FVector> scaled(frame + 0x160);
        Pointer<FVector> scaled2(frame + 0x170);
        Pointer<FVector> scaled3(frame + 0x180);
        Pointer<Quad> blendColor(frame + 0x190);
        Pointer<FVector> transformed(frame + 0x1a0);
        Pointer<FMatrix> matrix2(frame + 0x1b0);
        Pointer<FMatrix> product3(frame + 0x1f0);
        R5900Context *ctx = g_machine.ctx;
        auto &vf = ctx->vu0_vf;
        if (!self->vuData || !self->vuDataSize)
            return 0;
        sceVu0CopyVector(shadowPoint, AddressOf(mgRenderInfo2, shadowPoint));
        sceVu0CopyVector(shadowNormal, AddressOf(mgRenderInfo2, shadowNormal));
        if (program != 6 && program != 4 && program)
            MulMatrix(product2, AddressOf(mgRenderInfo2, viewMatrix), matrix);
        else
            MulMatrix(product2, AddressOf(mgRenderInfo2, worldToScreen), matrix);
        *current = 0x10000000;
        current[1] = 0;
        current[2] = 0;
        current[3] = 0;
        current[4] = 0;
        current[5] = 0;
        current[6] = 0;
        current[7] = 0x50000004;
        current[8] = 32771;
        current[9] = 0x10000000;
        current[10] = 14;
        current[11] = 0;
        current[12] = 0;
        current[13] = 0;
        current[14] = 26;
        current[15] = 0;
        int flag = 0;
        if (!mgRenderInfo2->drawMode && !mgRenderInfo2->skyFlag)
            flag = 1;
        current[16] = ((program == 15) << 8) | ((!mgRenderInfo2->drawMode << 3) | (((mgRenderInfo2->word324 && !mgRenderInfo2->drawMode) << 5) | 64 | ((flag & 255) << 4)));
        current[17] = 0;
        current[18] = 27;
        current[19] = 0;
        current[20] = uint8_t(mgRenderInfo2->fogR) | (uint8_t(mgRenderInfo2->fogG) << 8) | (uint8_t(mgRenderInfo2->fogB) << 16);
        current[21] = 0;
        current[22] = 61;
        current[23] = 0;
        current[24] = 0;
        current[25] = 0x300003c;
        current[26] = 0x20000aa;
        current[28] = program << 1;
        current[29] = mgRenderInfo2->frameAttrM;
        current[30] = mgRenderInfo2->drawFlags;
        current[31] = 0;
        *(current + 32).as<Quad>() = *product2.as<Quad>();
        *(current + 36).as<Quad>() = *Pointer<Quad>(frame + 0x130);
        *(current + 40).as<Quad>() = *Pointer<Quad>(frame + 0x140);
        *(current + 44).as<Quad>() = *Pointer<Quad>(frame + 0x150);
        loadVector(vf[4], matrix.address);
        vu0::mul(ctx, vf[4], vf[4], vf[4], 14);
        vu0::mr32(vf[5], vf[4], 12);
        vu0::mr32(vf[6], vf[5], 8);
        vu0::add(ctx, vf[7], vf[4], vf[5], 8);
        vu0::add(ctx, vf[5], vf[6], vf[7], 8);
        ctx->vu0_q_bits = vu0::rsqrt(ctx, vf[0].u[3], vf[5].u[0]);
        Float invLengthX = Float::raw(vu0::readControl(ctx, g_machine.rt, 22));
        loadVector(vf[4], int(AddressOf(matrix, m10).address));
        vu0::mul(ctx, vf[4], vf[4], vf[4], 14);
        vu0::mr32(vf[5], vf[4], 12);
        vu0::mr32(vf[6], vf[5], 8);
        vu0::add(ctx, vf[7], vf[4], vf[5], 8);
        vu0::add(ctx, vf[5], vf[6], vf[7], 8);
        ctx->vu0_q_bits = vu0::rsqrt(ctx, vf[0].u[3], vf[5].u[0]);
        Float invLengthY = Float::raw(vu0::readControl(ctx, g_machine.rt, 22));
        loadVector(vf[4], int(AddressOf(matrix, m20).address));
        vu0::mul(ctx, vf[4], vf[4], vf[4], 14);
        vu0::mr32(vf[5], vf[4], 12);
        vu0::mr32(vf[6], vf[5], 8);
        vu0::add(ctx, vf[7], vf[4], vf[5], 8);
        vu0::add(ctx, vf[5], vf[6], vf[7], 8);
        ctx->vu0_q_bits = vu0::rsqrt(ctx, vf[0].u[3], vf[5].u[0]);
        Float invLengthZ = Float::raw(vu0::readControl(ctx, g_machine.rt, 22));
        if (mgRenderInfo2->drawMode)
        {
            sceVu0ScaleVector(scaled, matrix, invLengthX * invLengthX);
            sceVu0ScaleVector(scaled2, AddressOf(matrix, m10), invLengthY * invLengthY);
            sceVu0ScaleVector(scaled3, AddressOf(matrix, m20), invLengthZ * invLengthZ);
        }
        else
        {
            sceVu0ScaleVector(scaled, matrix, invLengthX);
            sceVu0ScaleVector(scaled2, AddressOf(matrix, m10), invLengthY);
            sceVu0ScaleVector(scaled3, AddressOf(matrix, m20), invLengthZ);
        }
        scaled->w = 0.0f;
        scaled2->w = 0.0f;
        scaled3->w = 0.0f;
        *(current + 48).as<Quad>() = *scaled.as<Quad>();
        *(current + 52).as<Quad>() = *scaled2.as<Quad>();
        *(current + 56).as<Quad>() = *scaled3.as<Quad>();
        *(current + 60).as<Quad>() = *blendColor;
        Pointer<int> out = current + 64;
        if (!keepLights)
        {
            *out.as<Quad>() = *AddressOf(mgRenderInfo2, lightDirs).as<Quad>();
            *(out + 4).as<Quad>() = *AddressOf(mgRenderInfo2, lightDirs.m10).as<Quad>();
            *(out + 8).as<Quad>() = *AddressOf(mgRenderInfo2, lightDirs.m20).as<Quad>();
            *(out + 12).as<Quad>() = *AddressOf(mgRenderInfo2, lightDirs.m30).as<Quad>();
            *(out + 16).as<Quad>() = *AddressOf(mgRenderInfo2, lightColors).as<Quad>();
            *(out + 20).as<Quad>() = *AddressOf(mgRenderInfo2, lightColors.m10).as<Quad>();
            *(out + 24).as<Quad>() = *AddressOf(mgRenderInfo2, lightColors.m20).as<Quad>();
            *(out + 28).as<Quad>() = *AddressOf(mgRenderInfo2, lightColors.m30).as<Quad>();
            *(out + 32).as<Quad>() = *AddressOf(mgRenderInfo2, ambient).as<Quad>();
            *(out + 36).as<Quad>() = *AddressOf(mgRenderInfo2, projScaleX).as<Quad>();
            *(out + 40).as<Quad>() = *AddressOf(mgRenderInfo2, screenCenterX).as<Quad>();
            *(out + 44).as<Quad>() = *AddressOf(mgRenderInfo2, farVec2X).as<Quad>();
            *(out + 48).as<Quad>() = *AddressOf(mgRenderInfo2, nearVec2X).as<Quad>();
            out[52] = mgRenderInfo2->fogOffset.bits;
            out[53] = mgRenderInfo2->fogMax.bits;
            out[54] = mgRenderInfo2->fogMin.bits;
            out[55] = mgRenderInfo2->fogScale.bits;
            Pointer<int> words;
            if (mgRenderInfo2->frameAttrM)
            {
                *transformed = {mgRenderInfo2->eye.x, mgRenderInfo2->eye.y, mgRenderInfo2->eye.z, 1.0f};
                sceVu0CopyMatrix(matrix2, matrix);
                sceVu0InversMatrix(matrix2, matrix2);
                sceVu0ApplyMatrix(transformed, matrix2, transformed);
                *(out + 56).as<Quad>() = *transformed.as<Quad>();
                words = out + 60;
            }
            else
                words = out + 60;
            MulMatrix(product3, AddressOf(mgRenderInfo2, clipMatrix), AddressOf(mgRenderInfo2, viewMatrix));
            MulMatrix(product3, product3, matrix);
            *words.as<Quad>() = *product3.as<Quad>();
            *(words + 4).as<Quad>() = *Pointer<Quad>(frame + 0x200);
            *(words + 8).as<Quad>() = *Pointer<Quad>(frame + 0x210);
            *(words + 12).as<Quad>() = *Pointer<Quad>(frame + 0x220);
            *(words + 16).as<Quad>() = *AddressOf(mgRenderInfo2, screenMatrix).as<Quad>();
            *(words + 20).as<Quad>() = *AddressOf(mgRenderInfo2, screenMatrix.m10).as<Quad>();
            *(words + 24).as<Quad>() = *AddressOf(mgRenderInfo2, screenMatrix.m20).as<Quad>();
            *(words + 28).as<Quad>() = *AddressOf(mgRenderInfo2, screenMatrix.m30).as<Quad>();
            if (mgRenderInfo2->drawMode)
            {
                MulMatrix(product, AddressOf(mgRenderInfo2, shadowMatrix), matrix);
                MulMatrix(product, AddressOf(mgRenderInfo2, viewMatrix), product);
                MulMatrix(product, AddressOf(mgRenderInfo2, clipMatrix), product);
            }
            Pointer<int> words2;
            if (!mgRenderInfo2->drawMode)
            {
                words[32] = 32768;
                words[33] = 0x302ec000;
                words[34] = 1042;
                words[35] = 0;
                words2 = words + 36;
            }
            else
            {
                words[32] = 32768;
                words[33] = 0x3022c000;
                words[34] = 1042;
                words[35] = 0;
                words2 = words + 36;
            }
            *words2 = 32769;
            words2[1] = 0x102e8000;
            words2[2] = 14;
            words2[3] = 0;
            words2[4] = 0;
            words2[5] = 0;
            words2[6] = 63;
            words2[7] = 0;
            out = words2 + 8;
        }
        current[27] = (((int(out.address - int((current + 28).address))) >> 2 >> 2) << 16) | 0x6c000000;
        if (mgRenderInfo2->drawMode)
            out = out + SetShadowData(out, product);
        *current |= (int(out.address - int((current + 4).address))) >> 2 >> 2;
        *out = self->vuDataSize | 0x30000000;
        out[1] = self->vuData.address;
        out[2] = 0;
        out[3] = 0;
        out[4] = 0x10000003;
        out[5] = 0;
        out[6] = 0;
        out[7] = 0;
        out[8] = 0;
        out[9] = 0;
        out[10] = 0;
        out[11] = 0x50000002;
        out[12] = 32769;
        out[13] = 0x10000000;
        out[14] = 14;
        out[15] = 0;
        out[16] = 1;
        out[17] = 0;
        out[18] = 26;
        out[19] = 0;
        return (int(int((out + 20).address) - current.address)) >> 2;
    }
    DC_REPLACED(0x135000);
}
