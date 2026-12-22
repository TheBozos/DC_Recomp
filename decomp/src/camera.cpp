// CCamera's and CCameraFollow's accessors (camera.h). Leaves: no calls, no EE time.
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
        const FVector position{x, y, z, 1.0f};
        *AddressOf(self, positionX).as<FVector>() = position;
        *AddressOf(self, nextPosX).as<FVector>() = position;
    }

    // void CCamera::SetPos(float *xyz): SetPos(nullptr, x, y, z).
    DC_FUNCTION(0x124290, "SetPos__7CCameraFPf", void, CCamera_SetPos, (Pointer<CCamera> self, Pointer<Float> xyz))
    {
        CCamera_SetPos2(self, nullptr, xyz[0], xyz[1], xyz[2]);
    }

    // void CCamera::GetPos(float *), GetRef(float *): the eye, the point looked at (16 bytes, sceVu0CopyVector).
    DC_FUNCTION(0x124670, "GetPos__7CCameraFPf", void, CCamera_GetPos, (Pointer<CCamera> self, Pointer<Float> a1))
    {
        sceVu0CopyVector(a1, AddressOf(self, positionX));
    }
    DC_FUNCTION(0x1246a0, "GetRef__7CCameraFPf", void, CCamera_GetRef, (Pointer<CCamera> self, Pointer<Float> out))
    {
        sceVu0CopyVector(out, AddressOf(self, refX));
    }

    // void CCamera::SetNextPos(CFrame *, float x, float y, float z): Step's target for the eye.
    DC_FUNCTION(0x1242d0, "SetNextPos__7CCameraFP6CFramefff", void, CCamera_SetNextPos, (Pointer<CCamera> self, Pointer<CFrame> a1, Float x, Float y, Float z))
    {
        self->nextPosX = x;
        self->nextPosY = y;
        self->nextPosZ = z;
    }

    // void CCamera::SetNextRef(CFrame *, float x, float y, float z): Step's target for the point looked at.
    DC_FUNCTION(0x124380, "SetNextRef__7CCameraFP6CFramefff", void, CCamera_SetNextRef, (Pointer<CCamera> self, Pointer<CFrame> a1, Float x, Float y, Float z))
    {
        self->nextRefX = x;
        self->nextRefY = y;
        self->nextRefZ = z;
    }

    // void CCamera::GetDir(float *xyz): from the eye to the point looked at (not normalised).
    DC_FUNCTION(0x1243a0, "GetDir__7CCameraFPf", void, CCamera_GetDir, (Pointer<CCamera> self, Pointer<Float> dir))
    {
        dir[0] = self->refX - self->positionX;
        dir[1] = self->refY - self->positionY;
        dir[2] = self->refZ - self->positionZ;
    }

    DC_FUNCTION(0x124650, "SetSpeed__7CCameraFf", void, CCamera_SetSpeed, (Pointer<CCamera> self, Float speed2))
    {
        self->speed = speed2;
    }
    DC_FUNCTION(0x1246d0, "GetAngleH__7CCameraFv", Float, CCamera_GetAngleH, (Pointer<CCamera> self))
    {
        return self->angleH;
    }

    // CCameraFollow: the angle (to turn to; the one it is at), the distance and the height.
    DC_FUNCTION(0x124b40, "GetAngle__13CCameraFollowFv", Float, CCameraFollow_GetAngle, (Pointer<CCameraFollow> self))
    {
        return self->angle;
    }
    DC_FUNCTION(0x124b50, "AddAngle__13CCameraFollowFf", void, CCameraFollow_AddAngle, (Pointer<CCameraFollow> self, Float height))
    {
        self->angleTarget += height;
    }
    DC_FUNCTION(0x124b80, "GetDistance__13CCameraFollowFv", Float, CCameraFollow_GetDistance, (Pointer<CCameraFollow> self))
    {
        return self->distance;
    }
    DC_FUNCTION(0x124b90, "AddDistance__13CCameraFollowFf", void, CCameraFollow_AddDistance, (Pointer<CCameraFollow> self, Float height))
    {
        self->distance += height;
    }
    DC_FUNCTION(0x124bc0, "GetHeight__13CCameraFollowFv", Float, CCameraFollow_GetHeight, (Pointer<CCameraFollow> self))
    {
        return self->height;
    }
    DC_FUNCTION(0x124bd0, "AddHeight__13CCameraFollowFf", void, CCameraFollow_AddHeight, (Pointer<CCameraFollow> self, Float height))
    {
        self->height += height;
    }

    // CCamera::Stay(): it calls sceVu0CopyVector.
    DC_FUNCTION(0x124210, "Stay__7CCameraFv", void, CCamera_Stay, (Pointer<CCamera> self))
    {
        sceVu0CopyVector(AddressOf(self, nextPosX), AddressOf(self, positionX));
        sceVu0CopyVector(AddressOf(self, nextRefX), AddressOf(self, refX));
    }

    // CCamera::SetRef(CFrame *, float, float, float): a leaf (no calls).
    DC_FUNCTION(0x1242f0, "SetRef__7CCameraFP6CFramefff", void, CCamera_SetRef3, (Pointer<CCamera> self, Pointer<CFrame> a1, Float nextRefX, Float nextRefY, Float nextRefZ))
    {
        self->refX = nextRefX;
        self->nextRefX = nextRefX;
        self->refY = nextRefY;
        self->nextRefY = nextRefY;
        self->refZ = nextRefZ;
        self->nextRefZ = nextRefZ;
    }

    // CCamera::SetRef(float *): it calls CCamera::SetRef.
    DC_FUNCTION(0x124310, "SetRef__7CCameraFPf", Pointer<FVector>, CCamera_SetRef, (Pointer<CCamera> self, Pointer<FVector> vector))
    {
        CCamera_SetRef3(self, 0, vector->x, vector->y, vector->z);
        return vector;
    }

    // CCamera::SetRef(float, float, float): it calls CCamera::SetRef.
    DC_FUNCTION(0x124350, "SetRef__7CCameraFfff", void, CCamera_SetRef2, (Pointer<CCamera> self, Float nextRefX, Float nextRefY, Float nextRefZ))
    {
        CCamera_SetRef3(self, 0, nextRefX, nextRefY, nextRefZ);
    }

    // CCamera::GetCameraMatrix(float (*)[4]): it calls CCamera::GetDir, sqrtf, sceVu0UnitMatrix, sinf, cosf, MulMatrix.
    DC_FUNCTION(0x1243e0, "GetCameraMatrix__7CCameraFPA4_f", void, CCamera_GetCameraMatrix, (Pointer<CCamera> self, Pointer<FMatrix> matrix))
    {
        Frame<0xb0> frame;
        Pointer<FVector> dir(frame + 0x60);
        Pointer<FMatrix> matrix2(frame + 0x70);
        CCamera_GetDir(self, dir);
        dir->y = -dir->y;
        dir->z = -dir->z;
        Float x = dir->x;
        Float y = dir->y;
        Float z = dir->z;
        Float f = sqrtf(x * x + y * y + z * z);
        Float x2 = dir->x;
        Float z2 = dir->z;
        Float f2 = sqrtf(x2 * x2 + z2 * z2);
        if (0.0f == f2)
            f2 = 1.0f;
        if (0.0f == f)
            f = 1.0f;
        Float m00 = dir->z / f2;
        Float m20 = dir->x / f2;
        Float f3 = f2 / f;
        Float y2 = dir->y / f;
        matrix->m00 = m00;
        matrix->m01 = -m20 * y2;
        matrix->m02 = m20 * f3;
        matrix->m03 = 0.0f;
        matrix->m10 = 0.0f;
        matrix->m11 = -f3;
        matrix->m12 = -y2;
        matrix->m13 = 0.0f;
        matrix->m20 = m20;
        matrix->m21 = m00 * y2;
        matrix->m22 = -m00 * f3;
        matrix->m23 = 0.0f;
        matrix->m30 = -self->positionX * m00 - self->positionZ * m20;
        matrix->m31 = y2 * (self->positionX * m20) + self->positionY * f3 - y2 * (self->positionZ * m00);
        matrix->m32 = f3 * (-self->positionX * m20) + self->positionY * y2 + f3 * (self->positionZ * m00);
        matrix->m33 = 1.0f;
        Float roll = self->roll;
        if (roll > 3.1415927f)
            self->roll = roll - 6.2831855f;
        Float roll2 = self->roll;
        if (roll2 < -3.1415927f)
            self->roll = roll2 + 6.2831855f;
        sceVu0UnitMatrix(matrix2);
        Float sinf2 = sinf(self->roll);
        Float cosf2 = cosf(self->roll);
        matrix2->m00 = cosf2;
        matrix2->m10 = sinf2;
        matrix2->m01 = -sinf2;
        matrix2->m11 = cosf2;
        MulMatrix(matrix, matrix2, matrix);
    }

    // CCamera::SetRoll(float): a leaf (no calls).
    DC_FUNCTION(0x124660, "SetRoll__7CCameraFf", void, CCamera_SetRoll, (Pointer<CCamera> self, Float roll))
    {
        self->roll = roll;
    }

    // CCamera::GetRoll(): a leaf (no calls).
    DC_FUNCTION(0x1246e0, "GetRoll__7CCameraFv", Float, CCamera_GetRoll, (Pointer<CCamera> self))
    {
        return self->roll;
    }

    // CCameraFollow::Stay(): it calls CCamera::Stay, sceVu0CopyVector.
    DC_FUNCTION(0x124a50, "Stay__13CCameraFollowFv", void, CCameraFollow_Stay, (Pointer<CCameraFollow> self))
    {
        CCamera_Stay(self);
        if (!self->following)
            return;
        sceVu0CopyVector(AddressOf(self, followX), AddressOf(self, gap000[656]));
        self->angleTarget = self->angle;
    }

    // CCameraFollow::FollowOn(): a leaf (no calls).
    DC_FUNCTION(0x124b00, "FollowOn__13CCameraFollowFv", void, CCameraFollow_FollowOn, (Pointer<CCameraFollow> self))
    {
        self->following = 1;
    }

    // CCameraFollow::FollowOff(): a leaf (no calls).
    DC_FUNCTION(0x124b10, "FollowOff__13CCameraFollowFv", void, CCameraFollow_FollowOff, (Pointer<CCameraFollow> self))
    {
        self->following = 0;
    }

    // CCameraFollow::SetAngle(float): a leaf (no calls).
    DC_FUNCTION(0x124b20, "SetAngle__13CCameraFollowFf", void, CCameraFollow_SetAngle, (Pointer<CCameraFollow> self, Float angleTarget))
    {
        self->angleTarget = angleTarget;
    }

    // CCameraFollow::SetAngleSoon(float): a leaf (no calls).
    DC_FUNCTION(0x124b30, "SetAngleSoon__13CCameraFollowFf", void, CCameraFollow_SetAngleSoon, (Pointer<CCameraFollow> self, Float angle2))
    {
        self->angleTarget = angle2;
        self->angle = angle2;
    }

    // CCameraFollow::SetDistance(float): a leaf (no calls).
    DC_FUNCTION(0x124b70, "SetDistance__13CCameraFollowFf", void, CCameraFollow_SetDistance, (Pointer<CCameraFollow> self, Float distance))
    {
        self->distance = distance;
    }

    // CCameraFollow::SetHeight(float): a leaf (no calls).
    DC_FUNCTION(0x124bb0, "SetHeight__13CCameraFollowFf", void, CCameraFollow_SetHeight, (Pointer<CCameraFollow> self, Float height))
    {
        self->height = height;
    }

    // vu_maxmin3(float *, float *, float *, float *, float *): a leaf (no calls).
    DC_FUNCTION(0x124cf0, "vu_maxmin3__FPfPfPfPfPf", void, vu_maxmin3, (Pointer<Float> a0, Pointer<Float> a1, Pointer<Float> a2, Pointer<Float> a3, Pointer<Float> a4))
    {
        R5900Context *ctx = g_machine.ctx;
        auto &vf = ctx->vu0_vf;
        loadVector(vf[15], a2.address);
        loadVector(vf[16], a3.address);
        loadVector(vf[17], a4.address);
        vu0::max(vf[18], vf[15], vf[16], 15);
        vu0::mini(vf[20], vf[15], vf[16], 15);
        vu0::max(vf[19], vf[18], vf[17], 15);
        vu0::mini(vf[21], vf[20], vf[17], 15);
        storeVector(vf[19], a0.address);
        storeVector(vf[21], a1.address);
    }

    // vu_normal(float *, float *, float *, float *): a leaf (no calls).
    DC_FUNCTION(0x124d20, "vu_normal__FPfPfPfPf", void, vu_normal, (Pointer<Float> a0, Pointer<Float> a1, Pointer<Float> a2, Pointer<Float> a3))
    {
        R5900Context *ctx = g_machine.ctx;
        auto &vf = ctx->vu0_vf;
        auto &acc = ctx->vu0_acc;
        loadVector(vf[15], a1.address);
        loadVector(vf[16], a2.address);
        loadVector(vf[17], a3.address);
        vu0::sub(ctx, vf[10], vf[16], vf[15], 15);
        vu0::sub(ctx, vf[11], vf[17], vf[15], 15);
        vu0::opmula(ctx, acc, vf[10], vf[11]);
        vu0::opmsub(ctx, vf[12], acc, vf[11], vf[10]);
        storeVector(vf[12], a0.address);
    }

    // CCollision::CreateBBox(): the bounding box (min/max x, y, z) of the points its virtual + 0x10 gives (their
    // count at sp + 0x2c, 16 bytes each); all zero without points.
    DC_FUNCTION(0x124d50, "CreateBBox__10CCollisionFv", void, CCollision_CreateBBox, (Pointer<CCollision> self))
    {
        Frame<0x30> frame;
        Pointer<uint32_t> value(frame + 0x2c);
        Pointer<FVector> vector(callAt<int>(self->vtable[4], self, value));
        if (!vector)
        {
            self->minX = 0.0f;
            self->maxX = 0.0f;
            self->minY = 0.0f;
            self->maxY = 0.0f;
            self->minZ = 0.0f;
            self->maxZ = 0.0f;
            return;
        }
        self->maxX = vector->x;
        self->maxY = vector->y;
        self->maxZ = vector->z;
        self->minX = vector->x;
        self->minY = vector->y;
        self->minZ = vector->z;
        for (int i = 0; turn(i < int(*value)); i++)
        {
            Float x = vector->x;
            if (self->maxX < x)
                self->maxX = x;
            Float y = vector->y;
            if (self->maxY < y)
                self->maxY = y;
            Float z = vector->z;
            if (self->maxZ < z)
                self->maxZ = z;
            Float x2 = vector->x;
            if (self->minX > x2)
                self->minX = x2;
            Float y2 = vector->y;
            if (self->minY > y2)
                self->minY = y2;
            Float z2 = vector->z;
            if (self->minZ > z2)
                self->minZ = z2;
            vector++;
        }
    }

    // CCollision::GetVertexAddress(int *): a leaf (no calls).
    DC_FUNCTION(0x124eb0, "GetVertexAddress__10CCollisionFPi", int, CCollision_GetVertexAddress, (Pointer<CCollision> self, Pointer<int> a1))
    {
        return 0;
    }

    // CCollisionMDT::GetPolygon(int, float (*)[4], float (*)[4], float (*)[4]): a leaf (no calls).
    DC_FUNCTION(0x124ec0, "GetPolygon__13CCollisionMDTFiPA4_fPA4_fPA4_f", int, CCollisionMDT_GetPolygon, (Pointer<CCollisionMDT> self, int a1, Pointer<FMatrix> a2, Pointer<FMatrix> a3, Pointer<FMatrix> a4))
    {
        Pointer<MdtHeader> mdtData = self->mdtData;
        if (!mdtData)
            return 0;
        if (uint32_t(a1) >= *Pointer<uint32_t>(mdtData.address + mdtData->polygonOffset + 20))
            return 0;
        return 1;
    }

    // CCollisionMDT::GetMaxY(float *): it calls vu_maxmin3, vu_normal, IntersectionPoint_line_poly3.
    DC_FUNCTION(0x124f10, "GetMaxY__13CCollisionMDTFPf", int, CCollisionMDT_GetMaxY, (Pointer<CCollisionMDT> self, Pointer<FVector> vector))
    {
        Frame<0x110> frame;
        Pointer<FVector> a(frame + 0x80);
        Pointer<FVector> b(frame + 0x90);
        Pointer<FVector> c(frame + 0xa0);
        Pointer<FVector> vector2(frame + 0xb0);
        Pointer<FVector> q(frame + 0xc0);
        Pointer<FVector> out(frame + 0xd0);
        Pointer<FVector> normal(frame + 0xe0);
        Pointer<FVector> vector3(frame + 0xf0);
        Pointer<FVector> vector4(frame + 0x100);
        int flag = 0;
        if (!self->mdtData)
            return 0;
        Float y = Float(-100000000);
        Float x = vector->x;
        q->x = x;
        vector2->x = x;
        Float z = vector->z;
        q->z = z;
        vector2->z = z;
        vector2->y = 0.0f;
        q->y = 1.0f;
        Pointer<MdtHeader> mdtData = self->mdtData;
        int vertexOffset = mdtData->vertexOffset;
        int polygonOffset = mdtData->polygonOffset;
        Pointer<int> words(mdtData.address + polygonOffset + 24);
        for (int i = 0; turn(uint32_t(i) < *Pointer<uint32_t>(mdtData.address + polygonOffset + 20)); i++)
        {
            *a = *Pointer<FVector>(mdtData.address + vertexOffset + (*words << 4));
            *b = *Pointer<FVector>(mdtData.address + vertexOffset + (words[1] << 4));
            *c = *Pointer<FVector>(mdtData.address + vertexOffset + (words[2] << 4));
            words += 5;
            vu_maxmin3(vector3, vector4, a, b, c);
            Float x2 = vector->x;
            if (x2 >= vector4->x && x2 <= vector3->x)
            {
                Float z2 = vector->z;
                if (z2 >= vector4->z && z2 <= vector3->z)
                {
                    vu_normal(normal, a, b, c);
                    if (IntersectionPoint_line_poly3(vector2, q, a, b, c, normal, out))
                    {
                        flag = 1;
                        Float y2 = out->y;
                        if (y < y2)
                            y = y2;
                    }
                }
            }
        }
        if (flag)
            vector->y = y;
        return flag;
    }

    // CCameraFollow::Step(int): it calls sinf, cosf, CCamera::SetNextPos, CCamera::SetNextRef, CCamera::Step, fptodp,
    // _dpfgt, AngleInterpolate.
    DC_FUNCTION(0x1247d0, "Step__13CCameraFollowFi", void, CCameraFollow_Step, (Pointer<CCameraFollow> self, int a1))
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
                Float x = self->followX + self->distance * sinf2;
                Float cosf2 = cosf(self->angle);
                CCamera_SetNextPos(self, 0, x, self->followY + self->height, self->followZ + self->distance * cosf2);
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
                Float speed2 = self->speed / 2.0f;
                if (speed2 < 1.0f)
                    speed2 = 1.0f;
                self->angle = AngleInterpolate(self->angle, self->angleTarget, speed2, 1);
                if (self->speed < 1.1f)
                    self->angle = self->angleTarget;
                Float sinf2 = sinf(self->angle);
                Float x = self->followX + self->distance * sinf2;
                Float cosf2 = cosf(self->angle);
                CCamera_SetNextPos(self, 0, x, self->followY + self->height, self->followZ + self->distance * cosf2);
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
    DC_FUNCTION(0x124ae0, "SetFollow__13CCameraFollowFfff", void, CCameraFollow_SetFollow, (Pointer<CCameraFollow> self, Float followX, Float followY, Float followZ))
    {
        self->followX = followX;
        self->followY = followY;
        self->followZ = followZ;
    }

    // CCamera::CCamera(float): it calls CFrame::CFrame.
    DC_FUNCTION(0x1246f0, "__ct__7CCameraFf", Pointer<CCamera>, CCamera_construct, (Pointer<CCamera> self, Float speed2))
    {
        self->vtable = CCameraVtable;
        CFrame_construct(self);
        self->speed = speed2;
        if (speed2 <= 0.0f)
            self->speed = 1.0f;
        self->clampEyeStep = 0;
        self->roll = 0.0f;
        self->snapDistance = 0.01f;
        return self;
    }

    // CCamera::~CCamera(): it calls __dl.
    DC_FUNCTION(0x124770, "__dt__7CCameraFv", Pointer<CCamera>, CCamera_destroy, (Pointer<CCamera> self, int a1))
    {
        if (!self)
            return self;
        self->vtable = CCameraVtable;
        if (int16_t(a1) <= 0)
            return self;
        operator_delete(self);
        return self;
    }

    // CCameraFollow::__as(const CCameraFollow &): a leaf (no calls).
    DC_FUNCTION(0x124aa0, "__as__13CCameraFollowFRC13CCameraFollow", void, CCameraFollow_assign, (Pointer<CCameraFollow> self, Pointer<CCameraFollow> cameraFollow))
    {
        self->followX = cameraFollow->followX;
        self->followY = cameraFollow->followY;
        self->followZ = cameraFollow->followZ;
        self->followW = cameraFollow->followW;
        self->distance = cameraFollow->distance;
        self->height = cameraFollow->height;
    }

    // CCameraFollow::CCameraFollow(float, float, float, float): it calls CCamera::CCamera.
    DC_FUNCTION(0x124bf0, "__ct__13CCameraFollowFffff", Pointer<CCameraFollow>, CCameraFollow_construct, (Pointer<CCameraFollow> self, Float distance, Float height, Float angle2, Float speed2))
    {
        CCamera_construct(self, speed2);
        self->vtable = CCameraFollowVtable.address;
        self->followX = 0.0f;
        self->followY = 0.0f;
        self->followZ = 0.0f;
        self->angleTarget = angle2;
        self->angle = angle2;
        self->distance = distance;
        self->height = height;
        self->following = 1;
        return self;
    }

    // CCameraFollow::~CCameraFollow(): it calls CCamera::__dt, __dl.
    DC_FUNCTION(0x124c80, "__dt__13CCameraFollowFv", Pointer<CCameraFollow>, CCameraFollow_destroy, (Pointer<CCameraFollow> self, int a1))
    {
        if (!self)
            return self;
        self->vtable = CCameraFollowVtable.address;
        CCamera_destroy(self, 0);
        if (int16_t(a1) <= 0)
            return self;
        operator_delete(self);
        return self;
    }
}
