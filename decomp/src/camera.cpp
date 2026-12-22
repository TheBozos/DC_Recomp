// CCamera's and CCameraFollow's accessors (camera.h). Leaves: no calls, no EE time.
#include "camera.h"

#include "vector.h"

#include "dc/decomp/ps2float.h"
#include "dc/decomp/functions.h"
#include "dc/decomp/globals.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"

#include "bozo/recomp.h"

namespace dc::game
{
    using namespace decomp;

    // void CCamera::SetPos(CFrame *, float x, float y, float z): the eye, now and as Step's target (the frame is not
    // used), w 1.
    DC_FUNCTION(0x124260, "SetPos__7CCameraFP6CFramefff", void, CCamera_SetPos2, (Pointer<CCamera> self, Address, Float x, Float y, Float z))
    {
        self->nextPosition.x = self->position.x = float(x);
        self->nextPosition.y = self->position.y = float(y);
        self->nextPosition.z = self->position.z = float(z);
        self->nextPosition.w = self->position.w = 1.0f;
    }

    // void CCamera::SetPos(float *xyz): SetPos(nullptr, x, y, z).
    DC_FUNCTION(0x124290, "SetPos__7CCameraFPf", void, CCamera_SetPos, (Pointer<CCamera> self, Pointer<float> xyz))
    {
        CCamera_SetPos2(self, nullptr, xyz[0], xyz[1], xyz[2]);
    }

    // void CCamera::GetPos(float *), GetRef(float *): the eye, the point looked at (16 bytes, sceVu0CopyVector).
    DC_FUNCTION(0x124670, "GetPos__7CCameraFPf", void, CCamera_GetPos, (int self, int a1))
    {
        sceVu0CopyVector(a1, self + 608);
    }
    DC_FUNCTION(0x1246a0, "GetRef__7CCameraFPf", void, CCamera_GetRef, (Pointer<CCamera> self, Pointer<float> out))
    {
        sceVu0CopyVector(int(out.address), int(self.address + offsetof(CCamera, ref)));
    }

    // void CCamera::SetNextPos(CFrame *, float x, float y, float z): Step's target for the eye.
    DC_FUNCTION(0x1242d0, "SetNextPos__7CCameraFP6CFramefff", void, CCamera_SetNextPos, (Pointer<CCamera> self, int a1, Float x4, Float y4, Float z))
    {
        self->nextPosition.x = float(x4);
        self->nextPosition.y = float(y4);
        self->nextPosition.z = float(z);
    }

    // void CCamera::SetNextRef(CFrame *, float x, float y, float z): Step's target for the point looked at.
    DC_FUNCTION(0x124380, "SetNextRef__7CCameraFP6CFramefff", void, CCamera_SetNextRef, (Pointer<CCamera> self, int a1, Float x4, Float y4, Float z))
    {
        self->nextRef.x = float(x4);
        self->nextRef.y = float(y4);
        self->nextRef.z = float(z);
    }

    // void CCamera::GetDir(float *xyz): from the eye to the point looked at (not normalised).
    DC_FUNCTION(0x1243a0, "GetDir__7CCameraFPf", void, CCamera_GetDir, (Pointer<CCamera> self, Pointer<float> dir))
    {
        dir[0] = float(Float(self->ref.x) - self->position.x);
        dir[1] = float(Float(self->ref.y) - self->position.y);
        dir[2] = float(Float(self->ref.z) - self->position.z);
    }

    DC_FUNCTION(0x124650, "SetSpeed__7CCameraFf", void, CCamera_SetSpeed, (Pointer<CCamera> self, Float a1))
    {
        self->speed = float(a1);
    }
    DC_FUNCTION(0x1246d0, "GetAngleH__7CCameraFv", Float, CCamera_GetAngleH, (Pointer<CCamera> self))
    {
        return Float(self->angleH);
    }

    // CCameraFollow: the angle (to turn to; the one it is at), the distance and the height.
    DC_FUNCTION(0x124b40, "GetAngle__13CCameraFollowFv", Float, CCameraFollow_GetAngle, (Pointer<CCameraFollow> self))
    {
        return Float(self->angle);
    }
    DC_FUNCTION(0x124b50, "AddAngle__13CCameraFollowFf", void, CCameraFollow_AddAngle, (Pointer<CCameraFollow> self, Float a1))
    {
        self->angleTarget = float(Float(self->angleTarget) + a1);
    }
    DC_FUNCTION(0x124b80, "GetDistance__13CCameraFollowFv", Float, CCameraFollow_GetDistance, (Pointer<CCameraFollow> self))
    {
        return Float(self->distance);
    }
    DC_FUNCTION(0x124b90, "AddDistance__13CCameraFollowFf", void, CCameraFollow_AddDistance, (Pointer<CCameraFollow> self, Float a1))
    {
        self->distance = float(Float(self->distance) + a1);
    }
    DC_FUNCTION(0x124bc0, "GetHeight__13CCameraFollowFv", Float, CCameraFollow_GetHeight, (Pointer<CCameraFollow> self))
    {
        return Float(self->height);
    }
    DC_FUNCTION(0x124bd0, "AddHeight__13CCameraFollowFf", void, CCameraFollow_AddHeight, (Pointer<CCameraFollow> self, Float a1))
    {
        self->height = float(Float(self->height) + a1);
    }

    // CCamera::Stay(): it calls sceVu0CopyVector.
    DC_FUNCTION(0x124210, "Stay__7CCameraFv", void, CCamera_Stay, (int self))
    {
        sceVu0CopyVector(self + 640, self + 608);
        sceVu0CopyVector(self + 656, self + 624);
    }

    // CCamera::SetRef(CFrame *, float, float, float): a leaf (no calls).
    DC_FUNCTION(0x1242f0, "SetRef__7CCameraFP6CFramefff", void, CCamera_SetRef3, (Pointer<decomp::CCamera> self, int a1, Float a2, Float a3, Float a4))
    {
        self->refX = a2;
        self->nextRefX = a2;
        self->refY = a3;
        self->nextRefY = a3;
        self->refZ = a4;
        self->nextRefZ = a4;
    }

    // CCamera::SetRef(float *): it calls CCamera::SetRef.
    DC_FUNCTION(0x124310, "SetRef__7CCameraFPf", int, CCamera_SetRef, (int self, Pointer<FVector> a1))
    {
        CCamera_SetRef3(self, 0, a1->x, a1->y, a1->z);
        return a1.address;
    }

    // CCamera::SetRef(float, float, float): it calls CCamera::SetRef.
    DC_FUNCTION(0x124350, "SetRef__7CCameraFfff", void, CCamera_SetRef2, (int self, Float a1, Float a2, Float a3))
    {
        CCamera_SetRef3(self, 0, a1, a2, a3);
    }

    // CCamera::GetCameraMatrix(float (*)[4]): it calls CCamera::GetDir, sqrtf, sceVu0UnitMatrix, sinf, cosf, MulMatrix.
    DC_FUNCTION(0x1243e0, "GetCameraMatrix__7CCameraFPA4_f", void, CCamera_GetCameraMatrix, (Pointer<decomp::CCamera> self, Pointer<FMatrix> a1))
    {
        Frame<0xb0> frame;
        Pointer<FVector> vector(frame + 0x60);
        Pointer<FMatrix> matrix(frame + 0x70);
        CCamera_GetDir(self, vector);
        vector->y = -vector->y;
        vector->z = -vector->z;
        Float x4 = vector->x;
        Float y4 = vector->y;
        Float z = vector->z;
        Float sqrtf2 = sqrtf(x4 * x4 + y4 * y4 + z * z);
        Float x5 = vector->x;
        Float z2 = vector->z;
        Float sqrtf3 = sqrtf(x5 * x5 + z2 * z2);
        if (0.0f == sqrtf3)
            sqrtf3 = 1.0f;
        if (0.0f == sqrtf2)
            sqrtf2 = 1.0f;
        Float f2 = vector->z / sqrtf3;
        Float f3 = vector->x / sqrtf3;
        Float f4 = sqrtf3 / sqrtf2;
        Float f5 = vector->y / sqrtf2;
        a1->m00 = f2;
        a1->m01 = -f3 * f5;
        a1->m02 = f3 * f4;
        a1->m03 = 0.0f;
        a1->m10 = 0.0f;
        a1->m11 = -f4;
        a1->m12 = -f5;
        a1->m13 = 0.0f;
        a1->m20 = f3;
        a1->m21 = f2 * f5;
        a1->m22 = -f2 * f4;
        a1->m23 = 0.0f;
        a1->m30 = -self->positionX * f2 - self->positionZ * f3;
        a1->m31 = f5 * (self->positionX * f3) + self->positionY * f4 - f5 * (self->positionZ * f2);
        a1->m32 = f4 * (-self->positionX * f3) + self->positionY * f5 + f4 * (self->positionZ * f2);
        a1->m33 = 1.0f;
        Float roll = self->roll;
        if (roll > 3.1415927f)
            self->roll = roll - 6.2831855f;
        Float roll2 = self->roll;
        if (roll2 < -3.1415927f)
            self->roll = roll2 + 6.2831855f;
        sceVu0UnitMatrix(matrix);
        Float sinf2 = sinf(self->roll);
        Float cosf2 = cosf(self->roll);
        matrix->m00 = cosf2;
        matrix->m10 = sinf2;
        matrix->m01 = -sinf2;
        matrix->m11 = cosf2;
        MulMatrix(a1, matrix, a1);
    }

    // CCamera::SetRoll(float): a leaf (no calls).
    DC_FUNCTION(0x124660, "SetRoll__7CCameraFf", void, CCamera_SetRoll, (Pointer<decomp::CCamera> self, Float a1))
    {
        self->roll = a1;
    }

    // CCamera::GetRoll(): a leaf (no calls).
    DC_FUNCTION(0x1246e0, "GetRoll__7CCameraFv", Float, CCamera_GetRoll, (Pointer<decomp::CCamera> self))
    {
        return self->roll;
    }

    // CCameraFollow::Stay(): it calls CCamera::Stay, sceVu0CopyVector.
    DC_FUNCTION(0x124a50, "Stay__13CCameraFollowFv", void, CCameraFollow_Stay, (Pointer<decomp::CCameraFollow> self))
    {
        CCamera_Stay(self);
        if (!self->following)
            return;
        sceVu0CopyVector(AddressOf(self, followX), AddressOf(self, gap000[656]));
        self->angleTarget = self->angle;
    }

    // CCameraFollow::FollowOn(): a leaf (no calls).
    DC_FUNCTION(0x124b00, "FollowOn__13CCameraFollowFv", void, CCameraFollow_FollowOn, (Pointer<decomp::CCameraFollow> self))
    {
        self->following = 1;
    }

    // CCameraFollow::FollowOff(): a leaf (no calls).
    DC_FUNCTION(0x124b10, "FollowOff__13CCameraFollowFv", void, CCameraFollow_FollowOff, (Pointer<decomp::CCameraFollow> self))
    {
        self->following = 0;
    }

    // CCameraFollow::SetAngle(float): a leaf (no calls).
    DC_FUNCTION(0x124b20, "SetAngle__13CCameraFollowFf", void, CCameraFollow_SetAngle, (Pointer<decomp::CCameraFollow> self, Float a1))
    {
        self->angleTarget = a1;
    }

    // CCameraFollow::SetAngleSoon(float): a leaf (no calls).
    DC_FUNCTION(0x124b30, "SetAngleSoon__13CCameraFollowFf", void, CCameraFollow_SetAngleSoon, (Pointer<decomp::CCameraFollow> self, Float a1))
    {
        self->angleTarget = a1;
        self->angle = a1;
    }

    // CCameraFollow::SetDistance(float): a leaf (no calls).
    DC_FUNCTION(0x124b70, "SetDistance__13CCameraFollowFf", void, CCameraFollow_SetDistance, (Pointer<decomp::CCameraFollow> self, Float a1))
    {
        self->distance = a1;
    }

    // CCameraFollow::SetHeight(float): a leaf (no calls).
    DC_FUNCTION(0x124bb0, "SetHeight__13CCameraFollowFf", void, CCameraFollow_SetHeight, (Pointer<decomp::CCameraFollow> self, Float a1))
    {
        self->height = a1;
    }

    // vu_maxmin3(float *, float *, float *, float *, float *): a leaf (no calls).
    DC_FUNCTION(0x124cf0, "vu_maxmin3__FPfPfPfPfPf", void, vu_maxmin3, (int a0, int a1, int a2, int a3, int a4))
    {
        R5900Context *ctx = g_machine.ctx;
        auto &vf = ctx->vu0_vf;
        loadVector(vf[15], uint32_t(a2));
        loadVector(vf[16], uint32_t(a3));
        loadVector(vf[17], uint32_t(a4));
        vu0::max(vf[18], vf[15], vf[16], 15);
        vu0::mini(vf[20], vf[15], vf[16], 15);
        vu0::max(vf[19], vf[18], vf[17], 15);
        vu0::mini(vf[21], vf[20], vf[17], 15);
        storeVector(vf[19], uint32_t(a0));
        storeVector(vf[21], uint32_t(a1));
    }

    // vu_normal(float *, float *, float *, float *): a leaf (no calls).
    DC_FUNCTION(0x124d20, "vu_normal__FPfPfPfPf", void, vu_normal, (int a0, int a1, int a2, int a3))
    {
        R5900Context *ctx = g_machine.ctx;
        auto &vf = ctx->vu0_vf;
        auto &acc = ctx->vu0_acc;
        loadVector(vf[15], uint32_t(a1));
        loadVector(vf[16], uint32_t(a2));
        loadVector(vf[17], uint32_t(a3));
        vu0::sub(ctx, vf[10], vf[16], vf[15], 15);
        vu0::sub(ctx, vf[11], vf[17], vf[15], 15);
        vu0::opmula(ctx, acc, vf[10], vf[11]);
        vu0::opmsub(ctx, vf[12], acc, vf[11], vf[10]);
        storeVector(vf[12], uint32_t(a0));
    }

    // CCollision::CreateBBox(): the bounding box (min/max x, y, z) of the points its virtual + 0x10 gives (their
    // count at sp + 0x2c, 16 bytes each); all zero without points.
    DC_FUNCTION(0x124d50, "CreateBBox__10CCollisionFv", void, CCollision_CreateBBox, (Pointer<CCollision> self))
    {
        Frame<0x30> frame;
        Pointer<uint32_t> value(frame + 0x2c);
        Pointer<FVector> fVector(callAt<int>(*Pointer<uint32_t>(self->vtable + 16), self, value));
        if (!fVector)
        {
            self->minX = 0.0f;
            self->maxX = 0.0f;
            self->minY = 0.0f;
            self->maxY = 0.0f;
            self->minZ = 0.0f;
            self->maxZ = 0.0f;
            return;
        }
        self->maxX = fVector->x;
        self->maxY = fVector->y;
        self->maxZ = fVector->z;
        self->minX = fVector->x;
        self->minY = fVector->y;
        self->minZ = fVector->z;
        for (int i = 0; turn(i < int(*value)); i++)
        {
            Float x4 = fVector->x;
            if (self->maxX < x4)
                self->maxX = x4;
            Float y4 = fVector->y;
            if (self->maxY < y4)
                self->maxY = y4;
            Float z = fVector->z;
            if (self->maxZ < z)
                self->maxZ = z;
            Float x5 = fVector->x;
            if (self->minX > x5)
                self->minX = x5;
            Float y5 = fVector->y;
            if (self->minY > y5)
                self->minY = y5;
            Float z2 = fVector->z;
            if (self->minZ > z2)
                self->minZ = z2;
            fVector = Pointer<FVector>(fVector.address + 16);
        }
    }

    // CCollision::GetVertexAddress(int *): a leaf (no calls).
    DC_FUNCTION(0x124eb0, "GetVertexAddress__10CCollisionFPi", int, CCollision_GetVertexAddress, (int self, int a1))
    {
        return 0;
    }

    // CCollisionMDT::GetPolygon(int, float (*)[4], float (*)[4], float (*)[4]): a leaf (no calls).
    DC_FUNCTION(0x124ec0, "GetPolygon__13CCollisionMDTFiPA4_fPA4_fPA4_f", int, CCollisionMDT_GetPolygon, (Pointer<CCollisionMDT> self, int a1, int a2, int a3, int a4))
    {
        Pointer<MdtHeader> mdtData = self->mdtData;
        if (!mdtData)
            return 0;
        if (uint32_t(a1) >= *Pointer<uint32_t>(mdtData.address + mdtData->polygonOffset + 20))
            return 0;
        return 1;
    }

    // CCollisionMDT::GetMaxY(float *): it calls vu_maxmin3, vu_normal, IntersectionPoint_line_poly3.
    DC_FUNCTION(0x124f10, "GetMaxY__13CCollisionMDTFPf", int, CCollisionMDT_GetMaxY, (Pointer<CCollisionMDT> self, Pointer<FVector> a1))
    {
        Frame<0x110> frame;
        Pointer<FVector> vector(frame + 0x80);
        Pointer<FVector> vector2(frame + 0x90);
        Pointer<FVector> vector3(frame + 0xa0);
        Pointer<FVector> vector4(frame + 0xb0);
        Pointer<FVector> vector5(frame + 0xc0);
        Pointer<FVector> vector6(frame + 0xd0);
        Pointer<FVector> vector7(frame + 0xe0);
        Pointer<FVector> vector8(frame + 0xf0);
        Pointer<FVector> vector9(frame + 0x100);
        int n = 0;
        if (!self->mdtData)
            return 0;
        Float f2 = Float(-100000000);
        Float x4 = a1->x;
        vector5->x = x4;
        vector4->x = x4;
        Float z = a1->z;
        vector5->z = z;
        vector4->z = z;
        vector4->y = 0.0f;
        vector5->y = 1.0f;
        Pointer<MdtHeader> mdtData = self->mdtData;
        int n2 = mdtData.address + mdtData->vertexOffset;
        int n3 = mdtData.address + mdtData->polygonOffset + 16;
        int i = n3 + 8;
        for (int i2 = 0; turn(uint32_t(i2) < *Pointer<uint32_t>(n3 + 4)); i2++)
        {
            *vector = *Pointer<FVector>(n2 + (*Pointer<uint32_t>(i) << 4));
            *vector2 = *Pointer<FVector>(n2 + (*Pointer<uint32_t>(i + 4) << 4));
            *vector3 = *Pointer<FVector>(n2 + (*Pointer<uint32_t>(i + 8) << 4));
            i += 20;
            vu_maxmin3(vector8, vector9, vector, vector2, vector3);
            Float x5 = a1->x;
            if (x5 >= vector9->x && x5 <= vector8->x)
            {
                Float z2 = a1->z;
                if (z2 >= vector9->z && z2 <= vector8->z)
                {
                    vu_normal(vector7, vector, vector2, vector3);
                    if (IntersectionPoint_line_poly3(vector4, vector5, vector, vector2, vector3, vector7, vector6))
                    {
                        n = 1;
                        Float y4 = vector6->y;
                        if (f2 < y4)
                            f2 = y4;
                    }
                }
            }
        }
        if (n)
            a1->y = f2;
        return n;
    }

    // CCameraFollow::Step(int): it calls sinf, cosf, CCamera::SetNextPos, CCamera::SetNextRef, CCamera::Step, fptodp,
    // _dpfgt, AngleInterpolate.
    DC_FUNCTION(0x1247d0, "Step__13CCameraFollowFi", void, CCameraFollow_Step, (Pointer<decomp::CCameraFollow> self, int a1))
    {
        if (*StopCamera__7CCamera)
            return;
        if (a1 < 0)
        {
            if (self->following)
            {
                Float angleTarget = self->angleTarget;
                self->angle = angleTarget;
                Float sinf2 = sinf(angleTarget);
                Float f2 = self->followX + self->distance * sinf2;
                Float cosf2 = cosf(self->angle);
                CCamera_SetNextPos(self, 0, f2, self->followY + self->height, self->followZ + self->distance * cosf2);
                CCamera_SetNextRef(self, 0, self->followX, self->followY, self->followZ);
            }
            CCamera_Step(self, a1);
            return;
        }
        uint64_t fptodp2 = fptodp(self->angleTarget);
        if (game_dpfgt(fptodp2, 0x401921fb54442d18))
            self->angleTarget -= 6.2831855f;
        Float angleTarget = self->angleTarget;
        if (angleTarget < 0.0f)
            self->angleTarget = angleTarget + 6.2831855f;
        for (int i = 0; turn(i < a1); i++)
        {
            if (self->following)
            {
                Float f2 = self->speed / 2.0f;
                if (f2 < 1.0f)
                    f2 = 1.0f;
                self->angle = AngleInterpolate(self->angle, self->angleTarget, f2, 1);
                if (self->speed < 1.1f)
                    self->angle = self->angleTarget;
                Float sinf2 = sinf(self->angle);
                Float f3 = self->followX + self->distance * sinf2;
                Float cosf2 = cosf(self->angle);
                CCamera_SetNextPos(self, 0, f3, self->followY + self->height, self->followZ + self->distance * cosf2);
                CCamera_SetNextRef(self, 0, self->followX, self->followY, self->followZ);
            }
            CCamera_Step(self, 1);
        }
        if (self->following)
            return;
        self->angleTarget = self->angleH;
        self->angle = self->angleH;
    }

    // CCameraFollow::SetFollow(float, float, float): a leaf (no calls).
    DC_FUNCTION(0x124ae0, "SetFollow__13CCameraFollowFfff", void, CCameraFollow_SetFollow, (Pointer<decomp::CCameraFollow> self, Float a1, Float a2, Float a3))
    {
        self->followX = a1;
        self->followY = a2;
        self->followZ = a3;
    }

    // CCamera::CCamera(float): it calls CFrame::CFrame.
    DC_FUNCTION(0x1246f0, "__ct__7CCameraFf", int, CCamera_construct, (Pointer<decomp::CCamera> self, Float a1))
    {
        self->vtable = CCameraVtable;
        CFrame_construct(self);
        self->speed = a1;
        if (a1 <= 0.0f)
            self->speed = 1.0f;
        self->clampEyeStep = 0;
        self->roll = 0.0f;
        self->snapDistance = 0.01f;
        return self.address;
    }

    // CCamera::~CCamera(): it calls __dl.
    DC_FUNCTION(0x124770, "__dt__7CCameraFv", int, CCamera_destroy, (Pointer<decomp::CCamera> self, int a1))
    {
        if (!self)
            return self.address;
        self->vtable = CCameraVtable;
        if (int16_t(a1) <= 0)
            return self.address;
        operator_delete(self);
        return self.address;
    }

    // CCameraFollow::__as(const CCameraFollow &): a leaf (no calls).
    DC_FUNCTION(0x124aa0, "__as__13CCameraFollowFRC13CCameraFollow", void, CCameraFollow_assign, (Pointer<decomp::CCameraFollow> self, Pointer<decomp::CCameraFollow> a1))
    {
        self->followX = a1->followX;
        self->followY = a1->followY;
        self->followZ = a1->followZ;
        self->followW = a1->followW;
        self->distance = a1->distance;
        self->height = a1->height;
    }

    // CCameraFollow::CCameraFollow(float, float, float, float): it calls CCamera::CCamera.
    DC_FUNCTION(0x124bf0, "__ct__13CCameraFollowFffff", int, CCameraFollow_construct, (Pointer<decomp::CCameraFollow> self, Float a1, Float a2, Float a3, Float a4))
    {
        CCamera_construct(self, a4);
        self->vtable = CCameraFollowVtable.address;
        self->followX = 0.0f;
        self->followY = 0.0f;
        self->followZ = 0.0f;
        self->angleTarget = a3;
        self->angle = a3;
        self->distance = a1;
        self->height = a2;
        self->following = 1;
        return self.address;
    }

    // CCameraFollow::~CCameraFollow(): it calls CCamera::__dt, __dl.
    DC_FUNCTION(0x124c80, "__dt__13CCameraFollowFv", int, CCameraFollow_destroy, (Pointer<decomp::CCameraFollow> self, int a1))
    {
        if (!self)
            return self.address;
        self->vtable = CCameraFollowVtable.address;
        CCamera_destroy(self, 0);
        if (int16_t(a1) <= 0)
            return self.address;
        operator_delete(self);
        return self.address;
    }
}
