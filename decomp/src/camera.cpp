// CCamera's and CCameraFollow's accessors (camera.h). Leaves: no calls, no EE time.
#include "camera.h"

#include "vector.h"

#include "dc/decomp/ps2float.h"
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
    DC_ROUTINE(0x124210, "Stay__7CCameraFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x124230: goto L124230;
        case 0x124240: goto L124240;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        r[4].ud[0] = sx(r[16].uw[0] + 0x280);
        r[5].ud[0] = sx(r[16].uw[0] + 0x260);
        if (call.callGuest(8, 0x121830, 0x124230)) // sceVu0CopyVector
            return;
    L124230:
        r[4].ud[0] = sx(r[16].uw[0] + 0x290);
        r[5].ud[0] = sx(r[16].uw[0] + 0x270);
        if (call.callGuest(8, 0x121830, 0x124240)) // sceVu0CopyVector
            return;
    L124240:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x124210, 0x124230, 0x124240);

    // CCamera::SetRef(CFrame *, float, float, float): a leaf (no calls).
    DC_ROUTINE(0x1242f0, "SetRef__7CCameraFP6CFramefff", leaf, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        DC_FIELD(CCamera, refX, call.ram, r[4].uw[0]) = f[12];
        DC_FIELD(CCamera, nextRefX, call.ram, r[4].uw[0]) = f[12];
        DC_FIELD(CCamera, refY, call.ram, r[4].uw[0]) = f[13];
        DC_FIELD(CCamera, nextRefY, call.ram, r[4].uw[0]) = f[13];
        DC_FIELD(CCamera, refZ, call.ram, r[4].uw[0]) = f[14];
        DC_FIELD(CCamera, nextRefZ, call.ram, r[4].uw[0]) = f[14];
        return;
    }

    // CCamera::SetRef(float *): it calls CCamera::SetRef.
    DC_ROUTINE(0x124310, "SetRef__7CCameraFPf", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x124334: goto L124334;
        default: break;
        }
        call.open(0x10, saves);
        r[2] = r[5];
        r[5] = {};
        f[12] = DC_FIELD(FVector, x, call.ram, r[2].uw[0]);
        f[13] = DC_FIELD(FVector, y, call.ram, r[2].uw[0]);
        f[14] = DC_FIELD(FVector, z, call.ram, r[2].uw[0]);
        if (call.callGuest(8, 0x1242f0, 0x124334)) // CCamera::SetRef
            return;
    L124334:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x124310, 0x124334);

    // CCamera::SetRef(float, float, float): it calls CCamera::SetRef.
    DC_ROUTINE(0x124350, "SetRef__7CCameraFfff", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x124364: goto L124364;
        default: break;
        }
        call.open(0x10, saves);
        r[5] = {};
        if (call.callGuest(8, 0x1242f0, 0x124364)) // CCamera::SetRef
            return;
    L124364:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x124350, 0x124364);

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
    DC_ROUTINE(0x124660, "SetRoll__7CCameraFf", leaf, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        DC_FIELD(CCamera, roll, call.ram, r[4].uw[0]) = f[12];
        return;
    }

    // CCamera::GetRoll(): a leaf (no calls).
    DC_ROUTINE(0x1246e0, "GetRoll__7CCameraFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        f[0] = DC_FIELD(CCamera, roll, call.ram, r[4].uw[0]);
        return;
    }

    // CCameraFollow::Stay(): it calls CCamera::Stay, sceVu0CopyVector.
    DC_ROUTINE(0x124a50, "Stay__13CCameraFollowFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x124a68: goto L124a68;
        case 0x124a84: goto L124a84;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        if (call.callGuest(8, 0x124210, 0x124a68)) // CCamera::Stay
            return;
    L124a68:
        r[3].ud[0] = sx(DC_FIELD(CCameraFollow, following, call.ram, r[16].uw[0]));
        if (r[3].ud[0] != 0)
        {
            r[4].ud[0] = sx(r[16].uw[0] + 0x2c0);
            r[5].ud[0] = sx(r[16].uw[0] + 0x290);
            if (call.callGuest(8, 0x121830, 0x124a84)) // sceVu0CopyVector
                return;
        L124a84:
            f[0] = DC_FIELD(CCameraFollow, angle, call.ram, r[16].uw[0]);
            DC_FIELD(CCameraFollow, angleTarget, call.ram, r[16].uw[0]) = f[0];
        }
        call.close(0x20, saves);
    }
    DC_RESUMES(0x124a50, 0x124a68, 0x124a84);

    // CCameraFollow::FollowOn(): a leaf (no calls).
    DC_ROUTINE(0x124b00, "FollowOn__13CCameraFollowFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = 1;
        DC_FIELD(CCameraFollow, following, call.ram, r[4].uw[0]) = r[3].uw[0];
        return;
    }

    // CCameraFollow::FollowOff(): a leaf (no calls).
    DC_ROUTINE(0x124b10, "FollowOff__13CCameraFollowFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        DC_FIELD(CCameraFollow, following, call.ram, r[4].uw[0]) = 0;
        return;
    }

    // CCameraFollow::SetAngle(float): a leaf (no calls).
    DC_ROUTINE(0x124b20, "SetAngle__13CCameraFollowFf", leaf, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        DC_FIELD(CCameraFollow, angleTarget, call.ram, r[4].uw[0]) = f[12];
        return;
    }

    // CCameraFollow::SetAngleSoon(float): a leaf (no calls).
    DC_ROUTINE(0x124b30, "SetAngleSoon__13CCameraFollowFf", leaf, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        DC_FIELD(CCameraFollow, angleTarget, call.ram, r[4].uw[0]) = f[12];
        DC_FIELD(CCameraFollow, angle, call.ram, r[4].uw[0]) = f[12];
        return;
    }

    // CCameraFollow::SetDistance(float): a leaf (no calls).
    DC_ROUTINE(0x124b70, "SetDistance__13CCameraFollowFf", leaf, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        DC_FIELD(CCameraFollow, distance, call.ram, r[4].uw[0]) = f[12];
        return;
    }

    // CCameraFollow::SetHeight(float): a leaf (no calls).
    DC_ROUTINE(0x124bb0, "SetHeight__13CCameraFollowFf", leaf, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        DC_FIELD(CCameraFollow, height, call.ram, r[4].uw[0]) = f[12];
        return;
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
    DC_ROUTINE(0x124d50, "CreateBBox__10CCollisionFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x124d74: goto L124d74;
        case 0x124ddc: goto L124ddc;
        default: break;
        }
        call.open(0x30, saves);
        r[16] = r[4];
        r[5].ud[0] = sx(call.sp() + 0x2c);
        r[25].ud[0] = sx(word(call, DC_FIELD(CCollision, vtable, call.ram, r[16].uw[0]) + 0x10));
        if (call.callGuest(8, r[25].uw[0], 0x124d74))
            return;
    L124d74:
        r[5] = r[2];
        if (r[5].ud[0] == 0)
        {
            DC_FIELD(CCollision, minX, call.ram, r[16].uw[0]) = 0;
            DC_FIELD(CCollision, maxX, call.ram, r[16].uw[0]) = 0;
            DC_FIELD(CCollision, minY, call.ram, r[16].uw[0]) = 0;
            DC_FIELD(CCollision, maxY, call.ram, r[16].uw[0]) = 0;
            DC_FIELD(CCollision, minZ, call.ram, r[16].uw[0]) = 0;
            DC_FIELD(CCollision, maxZ, call.ram, r[16].uw[0]) = 0;
        }
        else
        {
            DC_FIELD(CCollision, maxX, call.ram, r[16].uw[0]) = DC_FIELD(FVector, x, call.ram, r[5].uw[0]);
            DC_FIELD(CCollision, maxY, call.ram, r[16].uw[0]) = DC_FIELD(FVector, y, call.ram, r[5].uw[0]);
            DC_FIELD(CCollision, maxZ, call.ram, r[16].uw[0]) = DC_FIELD(FVector, z, call.ram, r[5].uw[0]);
            DC_FIELD(CCollision, minX, call.ram, r[16].uw[0]) = DC_FIELD(FVector, x, call.ram, r[5].uw[0]);
            DC_FIELD(CCollision, minY, call.ram, r[16].uw[0]) = DC_FIELD(FVector, y, call.ram, r[5].uw[0]);
            f[0] = DC_FIELD(FVector, z, call.ram, r[5].uw[0]);
            DC_FIELD(CCollision, minZ, call.ram, r[16].uw[0]) = f[0];
            r[4] = {};
            goto L124e8c;
            for (;;)
            {
            L124ddc:
                f[0] = DC_FIELD(CCollision, maxX, call.ram, r[16].uw[0]);
                f[1] = DC_FIELD(FVector, x, call.ram, r[5].uw[0]);
                {
                    const bool c = bozo::ps2f::lt(f[0], f[1]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L124df8;
                }
                DC_FIELD(CCollision, maxX, call.ram, r[16].uw[0]) = f[1];
            L124df8:
                f[0] = DC_FIELD(CCollision, maxY, call.ram, r[16].uw[0]);
                f[1] = DC_FIELD(FVector, y, call.ram, r[5].uw[0]);
                {
                    const bool c = bozo::ps2f::lt(f[0], f[1]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L124e14;
                }
                DC_FIELD(CCollision, maxY, call.ram, r[16].uw[0]) = f[1];
            L124e14:
                f[0] = DC_FIELD(CCollision, maxZ, call.ram, r[16].uw[0]);
                f[1] = DC_FIELD(FVector, z, call.ram, r[5].uw[0]);
                {
                    const bool c = bozo::ps2f::lt(f[0], f[1]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L124e30;
                }
                DC_FIELD(CCollision, maxZ, call.ram, r[16].uw[0]) = f[1];
            L124e30:
                f[0] = DC_FIELD(CCollision, minX, call.ram, r[16].uw[0]);
                f[1] = DC_FIELD(FVector, x, call.ram, r[5].uw[0]);
                {
                    const bool c = bozo::ps2f::le(f[0], f[1]);
                    call.leaveCondition(c);
                    if (c)
                        goto L124e4c;
                }
                DC_FIELD(CCollision, minX, call.ram, r[16].uw[0]) = f[1];
            L124e4c:
                f[0] = DC_FIELD(CCollision, minY, call.ram, r[16].uw[0]);
                f[1] = DC_FIELD(FVector, y, call.ram, r[5].uw[0]);
                {
                    const bool c = bozo::ps2f::le(f[0], f[1]);
                    call.leaveCondition(c);
                    if (c)
                        goto L124e68;
                }
                DC_FIELD(CCollision, minY, call.ram, r[16].uw[0]) = f[1];
            L124e68:
                f[0] = DC_FIELD(CCollision, minZ, call.ram, r[16].uw[0]);
                f[1] = DC_FIELD(FVector, z, call.ram, r[5].uw[0]);
                {
                    const bool c = bozo::ps2f::le(f[0], f[1]);
                    call.leaveCondition(c);
                    if (c)
                        goto L124e84;
                }
                DC_FIELD(CCollision, minZ, call.ram, r[16].uw[0]) = f[1];
            L124e84:
                r[5].ud[0] = sx(r[5].uw[0] + 0x10);
                r[4].ud[0] = sx(r[4].uw[0] + 0x1);
            L124e8c:
                r[3].ud[0] = sd(r[4].ud[0]) < sd(sx(word(call, call.sp() + 0x2c))) ? 1 : 0;
                if (r[3].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x124ddc))
                    return;
            }
        }
        call.close(0x30, saves);
    }
    DC_RESUMES(0x124d50, 0x124d74, 0x124ddc);

    // CCollision::GetVertexAddress(int *): a leaf (no calls).
    DC_ROUTINE(0x124eb0, "GetVertexAddress__10CCollisionFPi", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2] = {};
        return;
    }

    // CCollisionMDT::GetPolygon(int, float (*)[4], float (*)[4], float (*)[4]): a leaf (no calls).
    DC_ROUTINE(0x124ec0, "GetPolygon__13CCollisionMDTFiPA4_fPA4_fPA4_f", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = sx(DC_FIELD(CCollisionMDT, mdtData, call.ram, r[4].uw[0]));
        if (r[3].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[2].ud[0] = r[5].ud[0] < sx(word(call, (r[3].uw[0] + DC_FIELD(MdtHeader, polygonOffset, call.ram, r[3].uw[0])) + 0x14)) ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[2] = {};
                goto L124f00;
            }
            r[2].ud[0] = 1;
        }
    L124f00:
        return;
    }

    // CCollisionMDT::GetMaxY(float *): it calls vu_maxmin3, vu_normal, IntersectionPoint_line_poly3.
    DC_ROUTINE(0x124f10, "GetMaxY__13CCollisionMDTFPf", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x70}, {21, 0x60}, {20, 0x50}, {19, 0x40},
                                                                    {18, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x125010: goto L125010;
        case 0x125080: goto L125080;
        case 0x1250a0: goto L1250a0;
        case 0x124fb4: goto L124fb4;
        default: break;
        }
        call.open(0x110, saves);
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[21] = r[5];
        r[17] = {};
        r[2].ud[0] = sx(DC_FIELD(CCollisionMDT, mdtData, call.ram, r[4].uw[0]));
        if (r[2].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[2].ud[0] = 0xfffffffffa0a0000ull;
            r[2].ud[0] = r[2].ud[0] | 0x1f00;
            f[20] = bozo::ps2f::fromInt(r[2].uw[0]);
            f[0] = DC_FIELD(FVector, x, call.ram, r[21].uw[0]);
            DC_MEMBER(FVector, x, call.ram, call.sp() + 0xc0) = f[0];
            DC_MEMBER(FVector, x, call.ram, call.sp() + 0xb0) = f[0];
            f[0] = DC_FIELD(FVector, z, call.ram, r[21].uw[0]);
            DC_MEMBER(FVector, z, call.ram, call.sp() + 0xc8) = f[0];
            DC_MEMBER(FVector, z, call.ram, call.sp() + 0xb8) = f[0];
            DC_MEMBER(FVector, y, call.ram, call.sp() + 0xb4) = 0;
            DC_MEMBER(FVector, y, call.ram, call.sp() + 0xc4) = 0x3f800000;
            r[3].ud[0] = sx(DC_FIELD(CCollisionMDT, mdtData, call.ram, r[4].uw[0]));
            r[18].ud[0] = sx(r[3].uw[0] + DC_FIELD(MdtHeader, vertexOffset, call.ram, r[3].uw[0]));
            r[2].ud[0] = sx(r[3].uw[0] + DC_FIELD(MdtHeader, polygonOffset, call.ram, r[3].uw[0]));
            r[19].ud[0] = sx(r[2].uw[0] + 0x10);
            r[20].ud[0] = sx(r[19].uw[0] + 0x8);
            r[16] = {};
            goto L1250c8;
            for (;;)
            {
            L124fb4:
                r[2].ud[0] = sx(r[18].uw[0] + (word(call, r[20].uw[0]) << 4));
                lq(call.ram, r[2].uw[0], &r[2]);
                r[6].ud[0] = sx(call.sp() + 0x80);
                sq(call.ram, r[6].uw[0], &r[2]);
                r[2].ud[0] = sx(r[18].uw[0] + (word(call, r[20].uw[0] + 0x4) << 4));
                lq(call.ram, r[2].uw[0], &r[2]);
                r[7].ud[0] = sx(call.sp() + 0x90);
                sq(call.ram, r[7].uw[0], &r[2]);
                r[2].ud[0] = sx(r[18].uw[0] + (word(call, r[20].uw[0] + 0x8) << 4));
                lq(call.ram, r[2].uw[0], &r[2]);
                r[8].ud[0] = sx(call.sp() + 0xa0);
                sq(call.ram, r[8].uw[0], &r[2]);
                r[20].ud[0] = sx(r[20].uw[0] + 0x14);
                r[4].ud[0] = sx(call.sp() + 0xf0);
                r[5].ud[0] = sx(call.sp() + 0x100);
                if (call.callGuest(8, 0x124cf0, 0x125010)) // vu_maxmin3
                    return;
            L125010:
                f[1] = DC_FIELD(FVector, x, call.ram, r[21].uw[0]);
                f[0] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x100);
                {
                    const bool c = bozo::ps2f::lt(f[1], f[0]);
                    call.leaveCondition(c);
                    if (c)
                        goto L1250c4;
                }
                f[0] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0xf0);
                {
                    const bool c = bozo::ps2f::le(f[1], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L1250c4;
                }
                f[1] = DC_FIELD(FVector, z, call.ram, r[21].uw[0]);
                f[0] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0x108);
                {
                    const bool c = bozo::ps2f::lt(f[1], f[0]);
                    call.leaveCondition(c);
                    if (c)
                        goto L1250c4;
                }
                f[0] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0xf8);
                {
                    const bool c = bozo::ps2f::le(f[1], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L1250c4;
                }
                r[4].ud[0] = sx(call.sp() + 0xe0);
                r[5] = r[6];
                r[6] = r[7];
                r[7] = r[8];
                if (call.callGuest(8, 0x124d20, 0x125080)) // vu_normal
                    return;
            L125080:
                r[4].ud[0] = sx(call.sp() + 0xb0);
                r[5].ud[0] = sx(call.sp() + 0xc0);
                r[6].ud[0] = sx(call.sp() + 0x80);
                r[7].ud[0] = sx(call.sp() + 0x90);
                r[9].ud[0] = sx(call.sp() + 0xe0);
                r[10].ud[0] = sx(call.sp() + 0xd0);
                if (call.callGuest(8, 0x123230, 0x1250a0)) // IntersectionPoint_line_poly3
                    return;
            L1250a0:
                if (r[2].ud[0] != 0)
                {
                    r[17].ud[0] = 1;
                    f[0] = word(call, call.sp() + 0xd4);
                    {
                        const bool c = bozo::ps2f::lt(f[20], f[0]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L1250c4;
                    }
                    f[20] = f[0];
                }
            L1250c4:
                r[16].ud[0] = sx(r[16].uw[0] + 0x1);
            L1250c8:
                r[2].ud[0] = r[16].ud[0] < sx(word(call, r[19].uw[0] + 0x4)) ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x124fb4))
                    return;
            }
            if (r[17].ud[0] != 0)
            {
                DC_FIELD(FVector, y, call.ram, r[21].uw[0]) = f[20];
            }
            r[2] = r[17];
        }
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0x110, saves);
    }
    DC_RESUMES(0x124f10, 0x125010, 0x125080, 0x1250a0, 0x124fb4);

    // CCameraFollow::Step(int): it calls sinf, cosf, CCamera::SetNextPos, CCamera::SetNextRef, CCamera::Step, fptodp,
    // _dpfgt, AngleInterpolate.
    DC_ROUTINE(0x1247d0, "Step__13CCameraFollowFi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {18, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x124820: goto L124820;
        case 0x12483c: goto L12483c;
        case 0x12486c: goto L12486c;
        case 0x124888: goto L124888;
        case 0x124898: goto L124898;
        case 0x1248ac: goto L1248ac;
        case 0x1248bc: goto L1248bc;
        case 0x124958: goto L124958;
        case 0x124988: goto L124988;
        case 0x1249a4: goto L1249a4;
        case 0x1249d4: goto L1249d4;
        case 0x1249f0: goto L1249f0;
        case 0x124a00: goto L124a00;
        case 0x124908: goto L124908;
        default: break;
        }
        call.open(0x50, saves);
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[17] = r[4];
        r[16] = r[5];
        r[3].ud[0] = sx(gpWord(call, -0x7470));
        if (r[3].ud[0] == 0)
        {
            if (sd(r[16].ud[0]) < 0)
            {
                r[2].ud[0] = sx(DC_FIELD(CCameraFollow, following, call.ram, r[17].uw[0]));
                if (r[2].ud[0] != 0)
                {
                    f[12] = DC_FIELD(CCameraFollow, angleTarget, call.ram, r[17].uw[0]);
                    DC_FIELD(CCameraFollow, angle, call.ram, r[17].uw[0]) = f[12];
                    if (call.callGuest(8, 0x11d8a0, 0x124820)) // sinf
                        return;
                L124820:
                    f[1] = bozo::fmul(call.ctx, DC_FIELD(CCameraFollow, distance, call.ram, r[17].uw[0]), f[0]);
                    f[0] = DC_FIELD(CCameraFollow, followX, call.ram, r[17].uw[0]);
                    f[20] = bozo::fadd(call.ctx, f[0], f[1]);
                    f[12] = DC_FIELD(CCameraFollow, angle, call.ram, r[17].uw[0]);
                    if (call.callGuest(8, 0x11d6b0, 0x12483c)) // cosf
                        return;
                L12483c:
                    f[1] = bozo::fmul(call.ctx, DC_FIELD(CCameraFollow, distance, call.ram, r[17].uw[0]), f[0]);
                    f[14] = bozo::fadd(call.ctx, DC_FIELD(CCameraFollow, followZ, call.ram, r[17].uw[0]), f[1]);
                    f[1] = DC_FIELD(CCameraFollow, followY, call.ram, r[17].uw[0]);
                    f[0] = DC_FIELD(CCameraFollow, height, call.ram, r[17].uw[0]);
                    f[13] = bozo::fadd(call.ctx, f[1], f[0]);
                    r[4] = r[17];
                    r[5] = {};
                    f[12] = f[20];
                    if (call.callGuest(8, 0x1242d0, 0x12486c)) // CCamera::SetNextPos
                        return;
                L12486c:
                    r[4] = r[17];
                    r[5] = {};
                    f[12] = DC_FIELD(CCameraFollow, followX, call.ram, r[17].uw[0]);
                    f[13] = DC_FIELD(CCameraFollow, followY, call.ram, r[17].uw[0]);
                    f[14] = DC_FIELD(CCameraFollow, followZ, call.ram, r[17].uw[0]);
                    if (call.callGuest(8, 0x124380, 0x124888)) // CCamera::SetNextRef
                        return;
                }
            L124888:
                r[4] = r[17];
                r[5] = r[16];
                if (call.callGuest(8, 0x123f30, 0x124898)) // CCamera::Step
                    return;
            L124898:
                goto L124a2c;
            }
            f[12] = DC_FIELD(CCameraFollow, angleTarget, call.ram, r[17].uw[0]);
            if (call.callGuest(8, 0x111240, 0x1248ac)) // fptodp
                return;
        L1248ac:
            r[5].ud[0] = dword(call, call.gpRelative(-0x7ff0));
            r[4] = r[2];
            if (call.callGuest(8, 0x100160, 0x1248bc)) // _dpfgt
                return;
        L1248bc:
            if (r[2].ud[0] != 0)
            {
                f[1] = DC_FIELD(CCameraFollow, angleTarget, call.ram, r[17].uw[0]);
                f[0] = bozo::fsub(call.ctx, f[1], gpWord(call, -0x7f20));
                DC_FIELD(CCameraFollow, angleTarget, call.ram, r[17].uw[0]) = f[0];
            }
            f[1] = DC_FIELD(CCameraFollow, angleTarget, call.ram, r[17].uw[0]);
            f[0] = 0;
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L1248fc;
            }
            f[0] = bozo::fadd(call.ctx, f[1], gpWord(call, -0x7f20));
            DC_FIELD(CCameraFollow, angleTarget, call.ram, r[17].uw[0]) = f[0];
        L1248fc:
            r[18] = {};
            goto L124a04;
            for (;;)
            {
            L124908:
                r[2].ud[0] = sx(DC_FIELD(CCameraFollow, following, call.ram, r[17].uw[0]));
                if (r[2].ud[0] != 0)
                {
                    f[1] = 0x40000000;
                    f[14] = bozo::fdiv(call.ctx, DC_FIELD(CCameraFollow, speed, call.ram, r[17].uw[0]), f[1]);
                    r[2].ud[0] = 0x3f800000;
                    f[0] = r[2].uw[0];
                    {
                        const bool c = bozo::ps2f::lt(f[14], f[0]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L124944;
                    }
                    f[14] = f[0];
                L124944:
                    f[12] = DC_FIELD(CCameraFollow, angle, call.ram, r[17].uw[0]);
                    f[13] = DC_FIELD(CCameraFollow, angleTarget, call.ram, r[17].uw[0]);
                    r[4].ud[0] = 1;
                    if (call.callGuest(8, 0x1239d0, 0x124958)) // AngleInterpolate
                        return;
                L124958:
                    DC_FIELD(CCameraFollow, angle, call.ram, r[17].uw[0]) = f[0];
                    f[1] = DC_FIELD(CCameraFollow, speed, call.ram, r[17].uw[0]);
                    f[0] = gpWord(call, -0x7f0c);
                    {
                        const bool c = bozo::ps2f::lt(f[1], f[0]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L12497c;
                    }
                    f[0] = DC_FIELD(CCameraFollow, angleTarget, call.ram, r[17].uw[0]);
                    DC_FIELD(CCameraFollow, angle, call.ram, r[17].uw[0]) = f[0];
                L12497c:
                    f[12] = DC_FIELD(CCameraFollow, angle, call.ram, r[17].uw[0]);
                    if (call.callGuest(8, 0x11d8a0, 0x124988)) // sinf
                        return;
                L124988:
                    f[1] = bozo::fmul(call.ctx, DC_FIELD(CCameraFollow, distance, call.ram, r[17].uw[0]), f[0]);
                    f[0] = DC_FIELD(CCameraFollow, followX, call.ram, r[17].uw[0]);
                    f[20] = bozo::fadd(call.ctx, f[0], f[1]);
                    f[12] = DC_FIELD(CCameraFollow, angle, call.ram, r[17].uw[0]);
                    if (call.callGuest(8, 0x11d6b0, 0x1249a4)) // cosf
                        return;
                L1249a4:
                    f[1] = bozo::fmul(call.ctx, DC_FIELD(CCameraFollow, distance, call.ram, r[17].uw[0]), f[0]);
                    f[14] = bozo::fadd(call.ctx, DC_FIELD(CCameraFollow, followZ, call.ram, r[17].uw[0]), f[1]);
                    f[1] = DC_FIELD(CCameraFollow, followY, call.ram, r[17].uw[0]);
                    f[0] = DC_FIELD(CCameraFollow, height, call.ram, r[17].uw[0]);
                    f[13] = bozo::fadd(call.ctx, f[1], f[0]);
                    r[4] = r[17];
                    r[5] = {};
                    f[12] = f[20];
                    if (call.callGuest(8, 0x1242d0, 0x1249d4)) // CCamera::SetNextPos
                        return;
                L1249d4:
                    r[4] = r[17];
                    r[5] = {};
                    f[12] = DC_FIELD(CCameraFollow, followX, call.ram, r[17].uw[0]);
                    f[13] = DC_FIELD(CCameraFollow, followY, call.ram, r[17].uw[0]);
                    f[14] = DC_FIELD(CCameraFollow, followZ, call.ram, r[17].uw[0]);
                    if (call.callGuest(8, 0x124380, 0x1249f0)) // CCamera::SetNextRef
                        return;
                }
            L1249f0:
                r[4] = r[17];
                r[5].ud[0] = 1;
                if (call.callGuest(8, 0x123f30, 0x124a00)) // CCamera::Step
                    return;
            L124a00:
                r[18].ud[0] = sx(r[18].uw[0] + 0x1);
            L124a04:
                r[3].ud[0] = sd(r[18].ud[0]) < sd(r[16].ud[0]) ? 1 : 0;
                if (r[3].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x124908))
                    return;
            }
            r[3].ud[0] = sx(DC_FIELD(CCameraFollow, following, call.ram, r[17].uw[0]));
            if (r[3].ud[0] == 0)
            {
                DC_FIELD(CCameraFollow, angleTarget, call.ram, r[17].uw[0]) = DC_FIELD(CCameraFollow, angleH, call.ram, r[17].uw[0]);
                f[0] = DC_FIELD(CCameraFollow, angleH, call.ram, r[17].uw[0]);
                DC_FIELD(CCameraFollow, angle, call.ram, r[17].uw[0]) = f[0];
            }
        }
    L124a2c:
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0x50, saves);
    }
    DC_RESUMES(0x1247d0, 0x124820, 0x12483c, 0x12486c, 0x124888, 0x124898, 0x1248ac, 0x1248bc, 0x124958, 0x124988,
               0x1249a4, 0x1249d4, 0x1249f0, 0x124a00, 0x124908);

    // CCameraFollow::SetFollow(float, float, float): a leaf (no calls).
    DC_ROUTINE(0x124ae0, "SetFollow__13CCameraFollowFfff", leaf, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        DC_FIELD(CCameraFollow, followX, call.ram, r[4].uw[0]) = f[12];
        DC_FIELD(CCameraFollow, followY, call.ram, r[4].uw[0]) = f[13];
        DC_FIELD(CCameraFollow, followZ, call.ram, r[4].uw[0]) = f[14];
        return;
    }

    // CCamera::CCamera(float): it calls CFrame::CFrame.
    DC_ROUTINE(0x1246f0, "__ct__7CCameraFf", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x12471c: goto L12471c;
        default: break;
        }
        call.open(0x30, saves);
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[16] = r[4];
        f[20] = f[12];
        r[2].ud[0] = 0x2a0000;
        r[2].ud[0] = 0x2a10b0;
        DC_FIELD(CCamera, vtable, call.ram, r[4].uw[0]) = r[2].uw[0];
        if (call.callGuest(8, 0x12a1c0, 0x12471c)) // C::__ct
            return;
    L12471c:
        DC_FIELD(CCamera, speed, call.ram, r[16].uw[0]) = f[20];
        f[1] = f[20];
        f[0] = 0;
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L124744;
        }
        r[2].ud[0] = 0x3f800000;
        DC_FIELD(CCamera, speed, call.ram, r[16].uw[0]) = r[2].uw[0];
    L124744:
        DC_FIELD(CCamera, clampEyeStep, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CCamera, roll, call.ram, r[16].uw[0]) = 0;
        f[0] = gpWord(call, -0x7f34);
        DC_FIELD(CCamera, snapDistance, call.ram, r[16].uw[0]) = f[0];
        r[2] = r[16];
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1246f0, 0x12471c);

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
    DC_ROUTINE(0x124aa0, "__as__13CCameraFollowFRC13CCameraFollow", leaf, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        DC_FIELD(CCameraFollow, followX, call.ram, r[4].uw[0]) = DC_FIELD(CCameraFollow, followX, call.ram, r[5].uw[0]);
        DC_FIELD(CCameraFollow, followY, call.ram, r[4].uw[0]) = DC_FIELD(CCameraFollow, followY, call.ram, r[5].uw[0]);
        DC_FIELD(CCameraFollow, followZ, call.ram, r[4].uw[0]) = DC_FIELD(CCameraFollow, followZ, call.ram, r[5].uw[0]);
        DC_FIELD(CCameraFollow, followW, call.ram, r[4].uw[0]) = DC_FIELD(CCameraFollow, followW, call.ram, r[5].uw[0]);
        DC_FIELD(CCameraFollow, distance, call.ram, r[4].uw[0]) = DC_FIELD(CCameraFollow, distance, call.ram, r[5].uw[0]);
        f[0] = DC_FIELD(CCameraFollow, height, call.ram, r[5].uw[0]);
        DC_FIELD(CCameraFollow, height, call.ram, r[4].uw[0]) = f[0];
        r[2] = r[4];
        return;
    }

    // CCameraFollow::CCameraFollow(float, float, float, float): it calls CCamera::CCamera.
    DC_ROUTINE(0x124bf0, "__ct__13CCameraFollowFffff", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x124c24: goto L124c24;
        default: break;
        }
        call.open(0x30, saves);
        DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x8) = f[22];
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[16] = r[4];
        f[22] = f[12];
        f[21] = f[13];
        f[20] = f[14];
        f[12] = f[15];
        if (call.callGuest(8, 0x1246f0, 0x124c24)) // CCamera::__ct
            return;
    L124c24:
        r[2].ud[0] = 0x2a0000;
        DC_FIELD(CCameraFollow, vtable, call.ram, r[16].uw[0]) = 0x2a1090;
        DC_FIELD(CCameraFollow, followX, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CCameraFollow, followY, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CCameraFollow, followZ, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CCameraFollow, angleTarget, call.ram, r[16].uw[0]) = f[20];
        DC_FIELD(CCameraFollow, angle, call.ram, r[16].uw[0]) = f[20];
        DC_FIELD(CCameraFollow, distance, call.ram, r[16].uw[0]) = f[22];
        DC_FIELD(CCameraFollow, height, call.ram, r[16].uw[0]) = f[21];
        DC_FIELD(CCameraFollow, following, call.ram, r[16].uw[0]) = 1;
        r[2] = r[16];
        f[22] = DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x8);
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0x30, saves);
    }
    DC_RESUMES(0x124bf0, 0x124c24);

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
