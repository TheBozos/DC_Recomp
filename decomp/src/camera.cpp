// CCamera's and CCameraFollow's accessors (camera.h). Leaves: no calls, no EE time.
#include "camera.h"

#include "dc/decomp/ps2float.h"
#include "dc/decomp/routine.h"

namespace dc::game
{
    using namespace decomp;

    // void CCamera::SetPos(CFrame *, float x, float y, float z): the eye, now and as Step's target (the frame is not
    // used), w 1.
    DC_ROUTINE(0x124260, "SetPos__7CCameraFP6CFramefff", leaf, none)
    {
        CCamera &c = *call.ptr<CCamera>(0);
        c.nextPosition.x = c.position.x = call.farg(0);
        c.nextPosition.y = c.position.y = call.farg(1);
        c.nextPosition.z = c.position.z = call.farg(2);
        c.nextPosition.w = c.position.w = 1.0f;
    }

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
    }

    DC_ROUTINE(0x124650, "SetSpeed__7CCameraFf", leaf, none) { call.ptr<CCamera>(0)->speed = call.farg(0); }
    DC_ROUTINE(0x1246d0, "GetAngleH__7CCameraFv", leaf, f0) { call.retFloat(call.ptr<CCamera>(0)->angleH); }

    // CCameraFollow: the angle (to turn to; the one it is at), the distance and the height.
    DC_ROUTINE(0x124b40, "GetAngle__13CCameraFollowFv", leaf, f0) { call.retFloat(call.ptr<CCameraFollow>(0)->angle); }
    DC_ROUTINE(0x124b50, "AddAngle__13CCameraFollowFf", leaf, none)
    {
        CCameraFollow &c = *call.ptr<CCameraFollow>(0);
        c.angleTarget = ps2::add(c.angleTarget, call.farg(0));
    }
    DC_ROUTINE(0x124b80, "GetDistance__13CCameraFollowFv", leaf, f0) { call.retFloat(call.ptr<CCameraFollow>(0)->distance); }
    DC_ROUTINE(0x124b90, "AddDistance__13CCameraFollowFf", leaf, none)
    {
        CCameraFollow &c = *call.ptr<CCameraFollow>(0);
        c.distance = ps2::add(c.distance, call.farg(0));
    }
    DC_ROUTINE(0x124bc0, "GetHeight__13CCameraFollowFv", leaf, f0) { call.retFloat(call.ptr<CCameraFollow>(0)->height); }
    DC_ROUTINE(0x124bd0, "AddHeight__13CCameraFollowFf", leaf, none)
    {
        CCameraFollow &c = *call.ptr<CCameraFollow>(0);
        c.height = ps2::add(c.height, call.farg(0));
    }
}
