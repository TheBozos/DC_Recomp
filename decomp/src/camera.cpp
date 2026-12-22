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
    DC_ROUTINE(0x124260, "SetPos__7CCameraFP6CFramefff", leaf, none)
    {
        setPos(call, *call.ptr<CCamera>(0), call.farg(0), call.farg(1), call.farg(2));
    }

    // void CCamera::SetPos(float *xyz): SetPos(nullptr, x, y, z).
    DC_ROUTINE(0x124290, "SetPos__7CCameraFPf", calls, none)
    {
        if (call.from == 0x1242b4)
            return call.close(0x10, {{31, 0}});
        const float *xyz = reinterpret_cast<const float *>(at(call.ram, call.arg(1), 12));
        call.open(0x10, {{31, 0}});
        call.leaveCopy(2, 5);
        call.ctx->r[5] = {};
        call.leaveF(12, xyz[0]), call.leaveF(13, xyz[1]), call.leaveF(14, xyz[2]); // SetPos(nullptr, x, y, z)
        if (call.callSite(8, 0x124260, 0x1242b4))
            return;
        setPos(call, *call.ptr<CCamera>(0), xyz[0], xyz[1], xyz[2]);
        call.close(0x10, {{31, 0}});
    }
    DC_RESUMES(0x124290, 0x1242b4);

    // void CCamera::GetPos(float *), GetRef(float *): the eye, the point looked at (16 bytes, sceVu0CopyVector).
    DC_ROUTINE(0x124670, "GetPos__7CCameraFPf", calls, none) { copyOut(call, offsetof(CCamera, position), 0x12468c); }
    DC_RESUMES(0x124670, 0x12468c);
    DC_ROUTINE(0x1246a0, "GetRef__7CCameraFPf", calls, none) { copyOut(call, offsetof(CCamera, ref), 0x1246bc); }
    DC_RESUMES(0x1246a0, 0x1246bc);

    // void CCamera::SetNextPos(CFrame *, float x, float y, float z): Step's target for the eye.
    DC_ROUTINE(0x1242d0, "SetNextPos__7CCameraFP6CFramefff", leaf, none)
    {
        Vec4 &p = call.ptr<CCamera>(0)->nextPosition;
        p.x = call.farg(0);
        p.y = call.farg(1);
        p.z = call.farg(2);
    }

    // void CCamera::SetNextRef(CFrame *, float x, float y, float z): Step's target for the point looked at.
    DC_ROUTINE(0x124380, "SetNextRef__7CCameraFP6CFramefff", leaf, none)
    {
        Vec4 &r = call.ptr<CCamera>(0)->nextRef;
        r.x = call.farg(0);
        r.y = call.farg(1);
        r.z = call.farg(2);
    }

    // void CCamera::GetDir(float *xyz): from the eye to the point looked at (not normalised).
    DC_ROUTINE(0x1243a0, "GetDir__7CCameraFPf", leaf, none)
    {
        const CCamera &c = *call.ptr<CCamera>(0);
        float *dir = reinterpret_cast<float *>(at(call.ram, call.arg(1), 12));
        dir[0] = ps2::sub(c.ref.x, c.position.x);
        dir[1] = ps2::sub(c.ref.y, c.position.y);
        dir[2] = ps2::sub(c.ref.z, c.position.z);
        call.leaveF(0, dir[2]), call.leaveF(1, c.ref.z);
    }

    DC_ROUTINE(0x124650, "SetSpeed__7CCameraFf", leaf, none) { call.ptr<CCamera>(0)->speed = call.farg(0); }
    DC_ROUTINE(0x1246d0, "GetAngleH__7CCameraFv", leaf, f0) { call.retFloat(call.ptr<CCamera>(0)->angleH); }

    // CCameraFollow: the angle (to turn to; the one it is at), the distance and the height.
    DC_ROUTINE(0x124b40, "GetAngle__13CCameraFollowFv", leaf, f0) { call.retFloat(call.ptr<CCameraFollow>(0)->angle); }
    DC_ROUTINE(0x124b50, "AddAngle__13CCameraFollowFf", leaf, none)
    {
        CCameraFollow &c = *call.ptr<CCameraFollow>(0);
        c.angleTarget = ps2::add(c.angleTarget, call.farg(0));
        call.leaveF(0, c.angleTarget);
    }
    DC_ROUTINE(0x124b80, "GetDistance__13CCameraFollowFv", leaf, f0) { call.retFloat(call.ptr<CCameraFollow>(0)->distance); }
    DC_ROUTINE(0x124b90, "AddDistance__13CCameraFollowFf", leaf, none)
    {
        CCameraFollow &c = *call.ptr<CCameraFollow>(0);
        c.distance = ps2::add(c.distance, call.farg(0));
        call.leaveF(0, c.distance);
    }
    DC_ROUTINE(0x124bc0, "GetHeight__13CCameraFollowFv", leaf, f0) { call.retFloat(call.ptr<CCameraFollow>(0)->height); }
    DC_ROUTINE(0x124bd0, "AddHeight__13CCameraFollowFf", leaf, none)
    {
        CCameraFollow &c = *call.ptr<CCameraFollow>(0);
        c.height = ps2::add(c.height, call.farg(0));
        call.leaveF(0, c.height);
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
    DC_ROUTINE(0x1243e0, "GetCameraMatrix__7CCameraFPA4_f", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {19, 0x40}, {18, 0x30}, {17, 0x20},
                                                                    {16, 0x10}};
        switch (call.from)
        {
        case 0x124410: goto L124410;
        case 0x124454: goto L124454;
        case 0x124470: goto L124470;
        case 0x1245e4: goto L1245e4;
        case 0x1245f0: goto L1245f0;
        case 0x124600: goto L124600;
        case 0x124628: goto L124628;
        default: break;
        }
        call.open(0xb0, saves);
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[17] = r[4];
        r[16] = r[5];
        r[5].ud[0] = sx(call.sp() + 0x60);
        if (call.callGuest(8, 0x1243a0, 0x124410)) // CCamera::GetDir
            return;
    L124410:
        r[18].ud[0] = sx(call.sp() + 0x64);
        DC_MEMBER(FVector, y, call.ram, r[18].uw[0]) = DC_MEMBER(FVector, y, call.ram, r[18].uw[0]) ^ 0x80000000;
        r[19].ud[0] = sx(call.sp() + 0x68);
        DC_MEMBER(FVector, z, call.ram, r[19].uw[0]) = DC_MEMBER(FVector, z, call.ram, r[19].uw[0]) ^ 0x80000000;
        f[0] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x60);
        f[1] = bozo::fmul(call.ctx, f[0], f[0]);
        f[0] = DC_MEMBER(FVector, y, call.ram, r[18].uw[0]);
        f[0] = bozo::fmul(call.ctx, f[0], f[0]);
        call.ctx->facc = bozo::fadd(call.ctx, f[1], f[0]);
        f[0] = DC_MEMBER(FVector, z, call.ram, r[19].uw[0]);
        f[12] = bozo::fmadd(call.ctx, call.ctx->facc, f[0], f[0]);
        if (call.callGuest(8, 0x11de68, 0x124454)) // sqrtf
            return;
    L124454:
        f[20] = f[0];
        f[0] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x60);
        call.ctx->facc = bozo::fmul(call.ctx, f[0], f[0]);
        f[0] = DC_MEMBER(FVector, z, call.ram, r[19].uw[0]);
        f[12] = bozo::fmadd(call.ctx, call.ctx->facc, f[0], f[0]);
        if (call.callGuest(8, 0x11de68, 0x124470)) // sqrtf
            return;
    L124470:
        f[1] = 0;
        {
            const bool c = bozo::ps2f::eq(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L124490;
        }
        r[2].ud[0] = 0x3f800000;
        f[0] = r[2].uw[0];
    L124490:
        f[1] = 0;
        {
            const bool c = bozo::ps2f::eq(f[1], f[20]);
            call.leaveCondition(c);
            if (!c)
                goto L1244b0;
        }
        r[2].ud[0] = 0x3f800000;
        f[20] = r[2].uw[0];
    L1244b0:
        f[1] = bozo::fdiv(call.ctx, DC_MEMBER(FVector, z, call.ram, r[19].uw[0]), f[0]);
        f[4] = bozo::fdiv(call.ctx, DC_MEMBER(FVector, x, call.ram, call.sp() + 0x60), f[0]);
        f[0] = bozo::fdiv(call.ctx, f[0], f[20]);
        f[5] = bozo::fdiv(call.ctx, DC_MEMBER(FVector, y, call.ram, r[18].uw[0]), f[20]);
        DC_FIELD(FMatrix, m00, call.ram, r[16].uw[0]) = f[1];
        DC_FIELD(FMatrix, m01, call.ram, r[16].uw[0]) = bozo::fmul(call.ctx, f[4] ^ 0x80000000, f[5]);
        DC_FIELD(FMatrix, m02, call.ram, r[16].uw[0]) = bozo::fmul(call.ctx, f[4], f[0]);
        DC_FIELD(FMatrix, m03, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(FMatrix, m10, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(FMatrix, m11, call.ram, r[16].uw[0]) = f[0] ^ 0x80000000;
        DC_FIELD(FMatrix, m12, call.ram, r[16].uw[0]) = f[5] ^ 0x80000000;
        DC_FIELD(FMatrix, m13, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(FMatrix, m20, call.ram, r[16].uw[0]) = f[4];
        DC_FIELD(FMatrix, m21, call.ram, r[16].uw[0]) = bozo::fmul(call.ctx, f[1], f[5]);
        DC_FIELD(FMatrix, m22, call.ram, r[16].uw[0]) = bozo::fmul(call.ctx, f[1] ^ 0x80000000, f[0]);
        DC_FIELD(FMatrix, m23, call.ram, r[16].uw[0]) = 0;
        f[2] = DC_FIELD(CCamera, positionX, call.ram, r[17].uw[0]) ^ 0x80000000;
        call.ctx->facc = bozo::fmul(call.ctx, f[2], f[1]);
        f[2] = DC_FIELD(CCamera, positionZ, call.ram, r[17].uw[0]);
        f[2] = bozo::fmsub(call.ctx, call.ctx->facc, f[2], f[4]);
        DC_FIELD(FMatrix, m30, call.ram, r[16].uw[0]) = f[2];
        f[3] = bozo::fmul(call.ctx, f[5], bozo::fmul(call.ctx, DC_FIELD(CCamera, positionX, call.ram, r[17].uw[0]), f[4]));
        f[2] = bozo::fmul(call.ctx, DC_FIELD(CCamera, positionY, call.ram, r[17].uw[0]), f[0]);
        call.ctx->facc = bozo::fadd(call.ctx, f[3], f[2]);
        f[2] = bozo::fmul(call.ctx, DC_FIELD(CCamera, positionZ, call.ram, r[17].uw[0]), f[1]);
        f[2] = bozo::fmsub(call.ctx, call.ctx->facc, f[5], f[2]);
        DC_FIELD(FMatrix, m31, call.ram, r[16].uw[0]) = f[2];
        f[3] = bozo::fmul(call.ctx, f[0], bozo::fmul(call.ctx, DC_FIELD(CCamera, positionX, call.ram, r[17].uw[0]) ^ 0x80000000, f[4]));
        f[2] = bozo::fmul(call.ctx, DC_FIELD(CCamera, positionY, call.ram, r[17].uw[0]), f[5]);
        call.ctx->facc = bozo::fadd(call.ctx, f[3], f[2]);
        f[2] = DC_FIELD(CCamera, positionZ, call.ram, r[17].uw[0]);
        f[1] = bozo::fmul(call.ctx, f[2], f[1]);
        f[0] = bozo::fmadd(call.ctx, call.ctx->facc, f[0], f[1]);
        DC_FIELD(FMatrix, m32, call.ram, r[16].uw[0]) = f[0];
        r[2].ud[0] = 0x3f800000;
        DC_FIELD(FMatrix, m33, call.ram, r[16].uw[0]) = r[2].uw[0];
        f[1] = DC_FIELD(CCamera, roll, call.ram, r[17].uw[0]);
        f[0] = gpWord(call, -0x7f50);
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L1245b4;
        }
        f[0] = bozo::fsub(call.ctx, f[1], gpWord(call, -0x7ebc));
        DC_FIELD(CCamera, roll, call.ram, r[17].uw[0]) = f[0];
    L1245b4:
        f[1] = DC_FIELD(CCamera, roll, call.ram, r[17].uw[0]);
        f[0] = gpWord(call, -0x7eac);
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L1245d8;
        }
        f[0] = bozo::fadd(call.ctx, f[1], gpWord(call, -0x7ea8));
        DC_FIELD(CCamera, roll, call.ram, r[17].uw[0]) = f[0];
    L1245d8:
        r[4].ud[0] = sx(call.sp() + 0x70);
        if (call.callGuest(8, 0x1218a8, 0x1245e4)) // sceVu0UnitMatrix
            return;
    L1245e4:
        f[12] = DC_FIELD(CCamera, roll, call.ram, r[17].uw[0]);
        if (call.callGuest(8, 0x11d8a0, 0x1245f0)) // sinf
            return;
    L1245f0:
        f[20] = f[0];
        f[12] = DC_FIELD(CCamera, roll, call.ram, r[17].uw[0]);
        if (call.callGuest(8, 0x11d6b0, 0x124600)) // cosf
            return;
    L124600:
        DC_MEMBER(FMatrix, m00, call.ram, call.sp() + 0x70) = f[0];
        DC_MEMBER(FMatrix, m10, call.ram, call.sp() + 0x80) = f[20];
        f[1] = f[20] ^ 0x80000000;
        DC_MEMBER(FMatrix, m01, call.ram, call.sp() + 0x74) = f[1];
        DC_MEMBER(FMatrix, m11, call.ram, call.sp() + 0x84) = f[0];
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x70);
        r[6] = r[16];
        if (call.callGuest(8, 0x1235d0, 0x124628)) // MulMatrix
            return;
    L124628:
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0xb0, saves);
    }
    DC_RESUMES(0x1243e0, 0x124410, 0x124454, 0x124470, 0x1245e4, 0x1245f0, 0x124600, 0x124628);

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
    DC_ROUTINE(0x124cf0, "vu_maxmin3__FPfPfPfPfPf", leaf, v0)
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
    DC_ROUTINE(0x124d20, "vu_normal__FPfPfPfPf", leaf, v0)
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
    DC_FUNCTION(0x124d50, "CreateBBox__10CCollisionFv", int, CCollision_CreateBBox, (Pointer<CCollision> self))
    {
        Frame<0x30> frame;
        int n = callAt<int>(*Pointer<uint32_t>(self->vtable + 16), int(self.address), int(frame + 0x2c));
        Pointer<FVector> fVector(n);
        if (!fVector)
        {
            self->minX = 0;
            self->maxX = 0;
            self->minY = 0;
            self->maxY = 0;
            self->minZ = 0;
            self->maxZ = 0;
            return n;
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
                return n;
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
    DC_ROUTINE(0x124770, "__dt__7CCameraFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1247ac: goto L1247ac;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        if (r[16].ud[0] != 0)
        {
            r[2].ud[0] = 0x2a0000;
            DC_FIELD(CCamera, vtable, call.ram, r[16].uw[0]) = 0x2a10b0;
            r[2].ud[0] = static_cast<uint64_t>(sd(r[5].ud[0] << 48) >> 48);
            if (sd(r[2].ud[0]) > 0)
            {
                if (call.callGuest(8, 0x122550, 0x1247ac)) // __dl
                    return;
            }
        }
    L1247ac:
        r[2] = r[16];
        call.close(0x20, saves);
    }
    DC_RESUMES(0x124770, 0x1247ac);

    // CCameraFollow::__as(const CCameraFollow &): a leaf (no calls).
    DC_FUNCTION(0x124aa0, "__as__13CCameraFollowFRC13CCameraFollow", int, CCameraFollow_assign, (Pointer<decomp::CCameraFollow> self, Pointer<decomp::CCameraFollow> a1))
    {
        self->followX = a1->followX;
        self->followY = a1->followY;
        self->followZ = a1->followZ;
        self->followW = a1->followW;
        self->distance = a1->distance;
        self->height = a1->height;
        return self.address;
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
    DC_ROUTINE(0x124c80, "__dt__13CCameraFollowFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x124cb8: goto L124cb8;
        case 0x124cd4: goto L124cd4;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = r[4];
        r[16] = r[5];
        if (r[17].ud[0] != 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[2].ud[0] = 0x2a1090;
            DC_FIELD(CCameraFollow, vtable, call.ram, r[17].uw[0]) = r[2].uw[0];
            r[5] = {};
            if (call.callGuest(8, 0x124770, 0x124cb8)) // CCamera::__dt
                return;
        L124cb8:
            r[2].ud[0] = static_cast<uint64_t>(sd(r[16].ud[0] << 48) >> 48);
            if (sd(r[2].ud[0]) > 0)
            {
                r[4] = r[17];
                if (call.callGuest(8, 0x122550, 0x124cd4)) // __dl
                    return;
            }
        }
    L124cd4:
        r[2] = r[17];
        call.close(0x30, saves);
    }
    DC_RESUMES(0x124c80, 0x124cb8, 0x124cd4);
}
