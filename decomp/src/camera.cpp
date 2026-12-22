// CCamera's and CCameraFollow's accessors (camera.h). Leaves: no calls, no EE time.
#include "camera.h"

#include "vector.h"

#include "dc/decomp/ps2float.h"
#include "dc/decomp/functions.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"

#include "bozo/recomp.h"

namespace dc::game
{
    using namespace decomp;

    namespace
    {
        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
        void setPos(const Call &call, CCamera &c, float x, float y, float z)
        {
            c.nextPosition.x = c.position.x = x;
            c.nextPosition.y = c.position.y = y;
            c.nextPosition.z = c.position.z = z;
            c.nextPosition.w = c.position.w = 1.0f;
            call.leave(3, 0x3f800000u); // 1.0f, stored from v1
        }
        // GetPos, GetRef: sceVu0CopyVector(out, this + offset) (its call returning to `site`), as the original leaves
        // the registers.
        void copyOut(const Call &call, uint32_t offset, uint32_t site)
        {
            if (call.from == site) // run on after the copy (sceVu0CopyVector's return)
                return call.close(0x10, {{31, 0}});
            const uint32_t self = call.arg(0), out = call.arg(1);
            call.open(0x10, {{31, 0}});
            call.leaveCopy(2, 4);
            call.leaveCopy(4, 5);
            call.leave(5, self + offset);
            if (call.callSite(8, 0x121830, site))
                return;
            copyVector(call, out, self + offset);
            call.close(0x10, {{31, 0}});
        }
    }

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
    DC_FUNCTION(0x1242d0, "SetNextPos__7CCameraFP6CFramefff", void, CCamera_SetNextPos, (int self, int a1, Float x, Float y, Float z))
    {
        uint32_t n = self;
        Pointer<CCamera>(n)->nextPosition.x = float(x);
        Pointer<CCamera>(n)->nextPosition.y = float(y);
        Pointer<CCamera>(n)->nextPosition.z = float(z);
    }

    // void CCamera::SetNextRef(CFrame *, float x, float y, float z): Step's target for the point looked at.
    DC_FUNCTION(0x124380, "SetNextRef__7CCameraFP6CFramefff", void, CCamera_SetNextRef, (int self, int a1, Float x, Float y, Float z))
    {
        uint32_t n = self;
        Pointer<CCamera>(n)->nextRef.x = float(x);
        Pointer<CCamera>(n)->nextRef.y = float(y);
        Pointer<CCamera>(n)->nextRef.z = float(z);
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
    DC_FUNCTION(0x124b50, "AddAngle__13CCameraFollowFf", void, CCameraFollow_AddAngle, (int self, Float a1))
    {
        uint32_t n = self;
        Pointer<CCameraFollow>(n)->angleTarget = float(Float(Pointer<CCameraFollow>(n)->angleTarget) + a1);
    }
    DC_FUNCTION(0x124b80, "GetDistance__13CCameraFollowFv", Float, CCameraFollow_GetDistance, (Pointer<CCameraFollow> self))
    {
        return Float(self->distance);
    }
    DC_FUNCTION(0x124b90, "AddDistance__13CCameraFollowFf", void, CCameraFollow_AddDistance, (int self, Float a1))
    {
        uint32_t n = self;
        Pointer<CCameraFollow>(n)->distance = float(Float(Pointer<CCameraFollow>(n)->distance) + a1);
    }
    DC_FUNCTION(0x124bc0, "GetHeight__13CCameraFollowFv", Float, CCameraFollow_GetHeight, (Pointer<CCameraFollow> self))
    {
        return Float(self->height);
    }
    DC_FUNCTION(0x124bd0, "AddHeight__13CCameraFollowFf", void, CCameraFollow_AddHeight, (int self, Float a1))
    {
        uint32_t n = self;
        Pointer<CCameraFollow>(n)->height = float(Float(Pointer<CCameraFollow>(n)->height) + a1);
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
        self->refX = a2.bits;
        self->nextRefX = a2.bits;
        self->refY = a3.bits;
        self->nextRefY = a3.bits;
        self->refZ = a4.bits;
        self->nextRefZ = a4.bits;
    }

    // CCamera::SetRef(float *): it calls CCamera::SetRef.
    DC_FUNCTION(0x124310, "SetRef__7CCameraFPf", int, CCamera_SetRef, (int self, Pointer<FVector> a1))
    {
        CCamera_SetRef3(self, 0, asFloat(a1->x), asFloat(a1->y), asFloat(a1->z));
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
        CCamera_GetDir(self, frame + 0x60);
        int n = frame + 0x64;
        Member(FVector, y, uint32_t(n)) = Member(FVector, y, uint32_t(n)) ^ 0x80000000;
        int n2 = frame + 0x68;
        Member(FVector, z, uint32_t(n2)) = Member(FVector, z, uint32_t(n2)) ^ 0x80000000;
        Float x = asFloat(Pointer<FVector>(frame + 0x60)->x);
        Float y = asFloat(Member(FVector, y, uint32_t(n)));
        Float z = asFloat(Member(FVector, z, uint32_t(n2)));
        Float sqrtf2 = sqrtf(x * x + y * y + z * z);
        Float x2 = asFloat(Pointer<FVector>(frame + 0x60)->x);
        Float z2 = asFloat(Member(FVector, z, uint32_t(n2)));
        Float sqrtf3 = sqrtf(x2 * x2 + z2 * z2);
        if (0.0f == sqrtf3)
            sqrtf3 = 1.0f;
        if (0.0f == sqrtf2)
            sqrtf2 = 1.0f;
        Float f = asFloat(Member(FVector, z, uint32_t(n2))) / sqrtf3;
        Float f2 = asFloat(Pointer<FVector>(frame + 0x60)->x) / sqrtf3;
        Float f3 = sqrtf3 / sqrtf2;
        Float f4 = asFloat(Member(FVector, y, uint32_t(n))) / sqrtf2;
        a1->m00 = f.bits;
        a1->m01 = (-f2 * f4).bits;
        a1->m02 = (f2 * f3).bits;
        a1->m03 = 0;
        a1->m10 = 0;
        a1->m11 = (-f3).bits;
        a1->m12 = (-f4).bits;
        a1->m13 = 0;
        a1->m20 = f2.bits;
        a1->m21 = (f * f4).bits;
        a1->m22 = (-f * f3).bits;
        a1->m23 = 0;
        a1->m30 = (-asFloat(self->positionX) * f - asFloat(self->positionZ) * f2).bits;
        a1->m31 = (f4 * (asFloat(self->positionX) * f2) + asFloat(self->positionY) * f3 - f4 * (asFloat(self->positionZ) * f)).bits;
        a1->m32 = (f3 * (-asFloat(self->positionX) * f2) + asFloat(self->positionY) * f4 + f3 * (asFloat(self->positionZ) * f)).bits;
        a1->m33 = Float(1.0f).bits;
        Float roll = asFloat(self->roll);
        if (roll > asFloat(*Pointer<uint32_t>(0x2a18a0)))
            self->roll = (roll - asFloat(*Pointer<uint32_t>(0x2a1934))).bits;
        Float roll2 = asFloat(self->roll);
        if (roll2 < asFloat(*Pointer<uint32_t>(0x2a1944)))
            self->roll = (roll2 + asFloat(*Pointer<uint32_t>(0x2a1948))).bits;
        sceVu0UnitMatrix(frame + 0x70);
        Float sinf2 = sinf(asFloat(self->roll));
        Float cosf2 = cosf(asFloat(self->roll));
        Pointer<FMatrix>(frame + 0x70)->m00 = cosf2.bits;
        Member(FMatrix, m10, frame + 0x80) = sinf2.bits;
        Member(FMatrix, m01, frame + 0x74) = (-sinf2).bits;
        Member(FMatrix, m11, frame + 0x84) = cosf2.bits;
        MulMatrix(a1, frame + 0x70, a1);
    }

    // CCamera::SetRoll(float): a leaf (no calls).
    DC_FUNCTION(0x124660, "SetRoll__7CCameraFf", void, CCamera_SetRoll, (Pointer<decomp::CCamera> self, Float a1))
    {
        self->roll = a1.bits;
    }

    // CCamera::GetRoll(): a leaf (no calls).
    DC_FUNCTION(0x1246e0, "GetRoll__7CCameraFv", Float, CCamera_GetRoll, (Pointer<decomp::CCamera> self))
    {
        return asFloat(self->roll);
    }

    // CCameraFollow::Stay(): it calls CCamera::Stay, sceVu0CopyVector.
    DC_FUNCTION(0x124a50, "Stay__13CCameraFollowFv", void, CCameraFollow_Stay, (Pointer<decomp::CCameraFollow> self))
    {
        CCamera_Stay(self);
        if (!self->following)
            return;
        sceVu0CopyVector(self.address + 704, self.address + 656);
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
        self->angleTarget = a1.bits;
    }

    // CCameraFollow::SetAngleSoon(float): a leaf (no calls).
    DC_FUNCTION(0x124b30, "SetAngleSoon__13CCameraFollowFf", void, CCameraFollow_SetAngleSoon, (Pointer<decomp::CCameraFollow> self, Float a1))
    {
        self->angleTarget = a1.bits;
        self->angle = a1.bits;
    }

    // CCameraFollow::SetDistance(float): a leaf (no calls).
    DC_FUNCTION(0x124b70, "SetDistance__13CCameraFollowFf", void, CCameraFollow_SetDistance, (Pointer<decomp::CCameraFollow> self, Float a1))
    {
        self->distance = a1.bits;
    }

    // CCameraFollow::SetHeight(float): a leaf (no calls).
    DC_FUNCTION(0x124bb0, "SetHeight__13CCameraFollowFf", void, CCameraFollow_SetHeight, (Pointer<decomp::CCameraFollow> self, Float a1))
    {
        self->height = a1.bits;
    }

    // vu_maxmin3(float *, float *, float *, float *, float *): a leaf (no calls).
    DC_ROUTINE(0x124cf0, "vu_maxmin3__FPfPfPfPfPf", leaf, none)
    {
        auto &vf = call.ctx->vu0_vf;
        auto &r = call.ctx->r;
        lq(call.ram, r[6].uw[0], &vf[15]);
        lq(call.ram, r[7].uw[0], &vf[16]);
        lq(call.ram, r[8].uw[0], &vf[17]);
        bozo::vu0::max(vf[18], vf[15], vf[16], 15);
        bozo::vu0::mini(vf[20], vf[15], vf[16], 15);
        bozo::vu0::max(vf[19], vf[18], vf[17], 15);
        bozo::vu0::mini(vf[21], vf[20], vf[17], 15);
        sq(call.ram, r[4].uw[0], &vf[19]);
        sq(call.ram, r[5].uw[0], &vf[21]);
        return;
    }

    // vu_normal(float *, float *, float *, float *): a leaf (no calls).
    DC_ROUTINE(0x124d20, "vu_normal__FPfPfPfPf", leaf, none)
    {
        auto &vf = call.ctx->vu0_vf;
        auto &acc = call.ctx->vu0_acc;
        auto &r = call.ctx->r;
        lq(call.ram, r[5].uw[0], &vf[15]);
        lq(call.ram, r[6].uw[0], &vf[16]);
        lq(call.ram, r[7].uw[0], &vf[17]);
        bozo::vu0::sub(call.ctx, vf[10], vf[16], vf[15], 15);
        bozo::vu0::sub(call.ctx, vf[11], vf[17], vf[15], 15);
        bozo::vu0::opmula(call.ctx, acc, vf[10], vf[11]);
        bozo::vu0::opmsub(call.ctx, vf[12], acc, vf[11], vf[10]);
        sq(call.ram, r[4].uw[0], &vf[12]);
        return;
    }

    // CCollision::CreateBBox(): the bounding box (min/max x, y, z) of the points its virtual + 0x10 gives (their
    // count at sp + 0x2c, 16 bytes each); all zero without points.
    DC_FUNCTION(0x124d50, "CreateBBox__10CCollisionFv", void, CCollision_CreateBBox, (Pointer<CCollision> self))
    {
        Frame<0x30> frame;
        Pointer<FVector> fVector(callAt<int>(*Pointer<uint32_t>(self->vtable + 16), int(self.address), int(frame + 0x2c)));
        if (!fVector)
        {
            self->minX = 0;
            self->maxX = 0;
            self->minY = 0;
            self->maxY = 0;
            self->minZ = 0;
            self->maxZ = 0;
            return;
        }
        self->maxX = fVector->x;
        self->maxY = fVector->y;
        self->maxZ = fVector->z;
        self->minX = fVector->x;
        self->minY = fVector->y;
        self->minZ = fVector->z;
        int i = 0;
        for (;;)
        {
            if (i >= int(*Pointer<uint32_t>(frame + 0x2c)))
                return;
            loopTurned();
            Float x = asFloat(fVector->x);
            if (asFloat(self->maxX) < x)
                self->maxX = x.bits;
            Float y = asFloat(fVector->y);
            if (asFloat(self->maxY) < y)
                self->maxY = y.bits;
            Float z = asFloat(fVector->z);
            if (asFloat(self->maxZ) < z)
                self->maxZ = z.bits;
            Float x2 = asFloat(fVector->x);
            if (asFloat(self->minX) > x2)
                self->minX = x2.bits;
            Float y2 = asFloat(fVector->y);
            if (asFloat(self->minY) > y2)
                self->minY = y2.bits;
            Float z2 = asFloat(fVector->z);
            if (asFloat(self->minZ) > z2)
                self->minZ = z2.bits;
            fVector = Pointer<FVector>(fVector.address + 16);
            i++;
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
        Pointer<MdtHeader> mdtData(self->mdtData);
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
        int n = 0;
        if (!self->mdtData)
            return 0;
        Float f = Float(-100000000);
        Float x = asFloat(a1->x);
        Pointer<FVector>(frame + 0xc0)->x = x.bits;
        Pointer<FVector>(frame + 0xb0)->x = x.bits;
        Float z = asFloat(a1->z);
        Member(FVector, z, frame + 0xc8) = z.bits;
        Member(FVector, z, frame + 0xb8) = z.bits;
        Member(FVector, y, frame + 0xb4) = 0;
        Member(FVector, y, frame + 0xc4) = Float(1.0f).bits;
        Pointer<MdtHeader> mdtData(self->mdtData);
        int n2 = mdtData.address + mdtData->vertexOffset;
        int n3 = mdtData.address + mdtData->polygonOffset + 16;
        int i = n3 + 8;
        for (int i2 = 0; turn(uint32_t(i2) < *Pointer<uint32_t>(n3 + 4)); i2++)
        {
            int n4 = frame + 0x80;
            *Pointer<Quad>(n4) = *Pointer<Quad>(n2 + (*Pointer<uint32_t>(i) << 4));
            int n5 = frame + 0x90;
            *Pointer<Quad>(n5) = *Pointer<Quad>(n2 + (*Pointer<uint32_t>(i + 4) << 4));
            int n6 = frame + 0xa0;
            *Pointer<Quad>(n6) = *Pointer<Quad>(n2 + (*Pointer<uint32_t>(i + 8) << 4));
            i += 20;
            vu_maxmin3(frame + 0xf0, frame + 0x100, n4, n5, n6);
            Float x2 = asFloat(a1->x);
            if (x2 >= asFloat(Pointer<FVector>(frame + 0x100)->x) && x2 <= asFloat(Pointer<FVector>(frame + 0xf0)->x))
            {
                Float z2 = asFloat(a1->z);
                if (z2 >= asFloat(Member(FVector, z, frame + 0x108)) && z2 <= asFloat(Member(FVector, z, frame + 0xf8)))
                {
                    vu_normal(frame + 0xe0, n4, n5, n6);
                    if (IntersectionPoint_line_poly3(frame + 0xb0, frame + 0xc0, frame + 0x80, frame + 0x90, n6, frame + 0xe0, frame + 0xd0))
                    {
                        n = 1;
                        Float f2 = asFloat(*Pointer<uint32_t>(frame + 0xd4));
                        if (f < f2)
                            f = f2;
                    }
                }
            }
        }
        if (n)
            a1->y = f.bits;
        return n;
    }

    // CCameraFollow::Step(int): it calls sinf, cosf, CCamera::SetNextPos, CCamera::SetNextRef, CCamera::Step, fptodp,
    // _dpfgt, AngleInterpolate.
    DC_FUNCTION(0x1247d0, "Step__13CCameraFollowFi", void, CCameraFollow_Step, (Pointer<decomp::CCameraFollow> self, int a1))
    {
        if (*Pointer<uint32_t>(0x2a2380))
            return;
        if (a1 < 0)
        {
            if (self->following)
            {
                Float angleTarget = asFloat(self->angleTarget);
                self->angle = angleTarget.bits;
                Float sinf2 = sinf(angleTarget);
                Float f = asFloat(self->followX) + asFloat(self->distance) * sinf2;
                Float cosf2 = cosf(asFloat(self->angle));
                CCamera_SetNextPos(self, 0, f, asFloat(self->followY) + asFloat(self->height), asFloat(self->followZ) + asFloat(self->distance) * cosf2);
                CCamera_SetNextRef(self, 0, asFloat(self->followX), asFloat(self->followY), asFloat(self->followZ));
            }
            CCamera_Step(self, a1);
            return;
        }
        uint64_t fptodp2 = fptodp(asFloat(self->angleTarget));
        if (game_dpfgt(fptodp2, *Pointer<uint64_t>(0x2a1800)))
            self->angleTarget = (asFloat(self->angleTarget) - asFloat(*Pointer<uint32_t>(0x2a18d0))).bits;
        Float angleTarget2 = asFloat(self->angleTarget);
        if (angleTarget2 < 0.0f)
            self->angleTarget = (angleTarget2 + asFloat(*Pointer<uint32_t>(0x2a18d0))).bits;
        for (int i = 0; turn(i < a1); i++)
        {
            if (self->following)
            {
                Float f2 = asFloat(self->speed) / 2.0f;
                if (f2 < 1.0f)
                    f2 = 1.0f;
                self->angle = AngleInterpolate(asFloat(self->angle), asFloat(self->angleTarget), f2, 1).bits;
                if (asFloat(self->speed) < asFloat(*Pointer<uint32_t>(0x2a18e4)))
                    self->angle = self->angleTarget;
                Float sinf3 = sinf(asFloat(self->angle));
                Float f3 = asFloat(self->followX) + asFloat(self->distance) * sinf3;
                Float cosf3 = cosf(asFloat(self->angle));
                CCamera_SetNextPos(self, 0, f3, asFloat(self->followY) + asFloat(self->height), asFloat(self->followZ) + asFloat(self->distance) * cosf3);
                CCamera_SetNextRef(self, 0, asFloat(self->followX), asFloat(self->followY), asFloat(self->followZ));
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
        self->followX = a1.bits;
        self->followY = a2.bits;
        self->followZ = a3.bits;
    }

    // CCamera::CCamera(float): it calls CFrame::CFrame.
    DC_FUNCTION(0x1246f0, "__ct__7CCameraFf", int, CCamera_construct, (Pointer<decomp::CCamera> self, Float a1))
    {
        self->vtable = 0x2a10b0;
        CFrame_construct(self);
        self->speed = a1.bits;
        if (a1 <= 0.0f)
            self->speed = Float(1.0f).bits;
        self->clampEyeStep = 0;
        self->roll = 0;
        self->snapDistance = *Pointer<uint32_t>(0x2a18bc);
        return self.address;
    }

    // CCamera::~CCamera(): it calls __dl.
    DC_FUNCTION(0x124770, "__dt__7CCameraFv", int, CCamera_destroy, (Pointer<decomp::CCamera> self, int a1))
    {
        if (!self)
            return self.address;
        self->vtable = 0x2a10b0;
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
        self->vtable = 0x2a1090;
        self->followX = 0;
        self->followY = 0;
        self->followZ = 0;
        self->angleTarget = a3.bits;
        self->angle = a3.bits;
        self->distance = a1.bits;
        self->height = a2.bits;
        self->following = 1;
        return self.address;
    }

    // CCameraFollow::~CCameraFollow(): it calls CCamera::__dt, __dl.
    DC_FUNCTION(0x124c80, "__dt__13CCameraFollowFv", int, CCameraFollow_destroy, (Pointer<decomp::CCameraFollow> self, int a1))
    {
        if (!self)
            return self.address;
        self->vtable = 0x2a1090;
        CCamera_destroy(self, 0);
        if (int16_t(a1) <= 0)
            return self.address;
        operator_delete(self);
        return self.address;
    }
}
