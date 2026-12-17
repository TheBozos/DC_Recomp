// CCamera's and CCameraFollow's accessors (camera.h). Leaves: no calls, no EE time.
#include "camera.h"

#include "vector.h"

#include "dc/decomp/ps2float.h"
#include "dc/decomp/routine.h"

namespace dc::game
{
    using namespace decomp;

    namespace
    {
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
}
