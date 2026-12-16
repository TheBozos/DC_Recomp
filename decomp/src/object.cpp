// CObject's accessors (object.h). Every routine here is a leaf: it calls nothing and charges no EE time.
#include "object.h"

#include "dc/decomp/routine.h"

#include <cstring>

namespace dc::game
{
    namespace
    {
        // A CVector3<float> passed by value: the caller passes the address of its copy (16 bytes, w included).
        Vec4 byValue(const decomp::Call &call, int arg) { return *call.quad(arg); }
        void xyz(Vec4 &to, const Vec4 &from)
        {
            to.x = from.x;
            to.y = from.y;
            to.z = from.z;
        }
        void xyz(Vec4 &to, uint8_t *ram, uint32_t floats)
        {
            std::memcpy(&to, decomp::at(ram, floats, 12), 12);
        }
        void toFloats(uint8_t *ram, uint32_t floats, const Vec4 &from)
        {
            std::memcpy(decomp::at(ram, floats, 12), &from, 12);
        }

        // As the originals leave the registers: the float copies go through f0 (z last); the 16-byte ones through
        // v1; a CVector3 passed by value is first copied to the callee's own frame (a2 = its address).
        void leftInF0(const decomp::Call &call, const Vec4 &v) { call.leaveF(0, v.z); }
        void leftInV1(const decomp::Call &call, const Vec4 &v) { call.leaveQuad(3, &v); }
        void byValueCopied(const decomp::Call &call, const Vec4 &v, uint32_t frame, bool twice)
        {
            leftInV1(call, v);
            if (twice) // copied to sp+0x10, then again to sp (a1 = sp), then stored
            {
                call.leave(6, call.sp() - frame + 0x10);
                call.leave(5, call.sp() - frame);
            }
            else
                call.leave(6, call.sp() - frame);
        }
    }

    // void CObject::Step(): nothing (the derived classes step).
    DC_ROUTINE(0x156ba0, "Step__7CObjectFv", leaf, none) {}

    // void CObject::SetMass(float).
    DC_ROUTINE(0x156c80, "SetMass__7CObjectFf", leaf, none) { call.ptr<CObject>(0)->mass = call.farg(0); }

    // void CObject::SetPosition(CVector3<float>): x, y, z only.
    DC_ROUTINE(0x156c90, "SetPosition__7CObjectF11CVector3<f>", leaf, none)
    {
        const Vec4 v = byValue(call, 1);
        xyz(call.ptr<CObject>(0)->position, v);
        byValueCopied(call, v, 0x10, false);
        leftInF0(call, v);
    }

    // void CObject::SetPosition(float x, float y, float z).
    DC_ROUTINE(0x156cd0, "SetPosition__7CObjectFfff", leaf, none)
    {
        Vec4 &p = call.ptr<CObject>(0)->position;
        p.x = call.farg(0);
        p.y = call.farg(1);
        p.z = call.farg(2);
    }

    // The CVector3<float> setters copy the whole 16 bytes, w included.
    namespace
    {
        void set16(const decomp::Call &call, Vec4 CObject::*member)
        {
            const Vec4 v = byValue(call, 1);
            call.ptr<CObject>(0).get()->*member = v;
            byValueCopied(call, v, 0x20, true);
        }
        void get16(const decomp::Call &call, const Vec4 CObject::*member)
        {
            const Vec4 v = call.ptr<CObject>(0).get()->*member;
            *call.quad(1) = v;
            leftInV1(call, v);
        }
    }
    DC_ROUTINE(0x156cf0, "SetVelocity__7CObjectF11CVector3<f>", leaf, none) { set16(call, &CObject::velocity); }
    DC_ROUTINE(0x156d20, "SetAcceleration__7CObjectF11CVector3<f>", leaf, none) { set16(call, &CObject::acceleration); }
    DC_ROUTINE(0x156d50, "SetGravity__7CObjectF11CVector3<f>", leaf, none) { set16(call, &CObject::gravity); }
    DC_ROUTINE(0x156d80, "SetMoment__7CObjectF11CVector3<f>", leaf, none) { set16(call, &CObject::moment); }
    DC_ROUTINE(0x156db0, "SetRotation__7CObjectF11CVector3<f>", leaf, none) { set16(call, &CObject::rotation); }
    DC_ROUTINE(0x156e20, "SetRotVelocity__7CObjectF11CVector3<f>", leaf, none) { set16(call, &CObject::rotVelocity); }
    DC_ROUTINE(0x156e50, "SetRotAcceleration__7CObjectF11CVector3<f>", leaf, none) { set16(call, &CObject::rotAcceleration); }

    // void CObject::SetRotation(float x, float y, float z).
    DC_ROUTINE(0x156de0, "SetRotation__7CObjectFfff", leaf, none)
    {
        Vec4 &r = call.ptr<CObject>(0)->rotation;
        r.x = call.farg(0);
        r.y = call.farg(1);
        r.z = call.farg(2);
    }

    // void CObject::SetRotation(float *xyz).
    DC_ROUTINE(0x156e00, "SetRotation__7CObjectFPf", leaf, none)
    {
        Vec4 &r = call.ptr<CObject>(0)->rotation;
        xyz(r, call.ram, call.arg(1));
        leftInF0(call, r);
    }

    // float CObject::GetMass().
    DC_ROUTINE(0x156e80, "GetMass__7CObjectFv", leaf, f0) { call.retFloat(call.ptr<CObject>(0)->mass); }

    // void CObject::GetPosition(CVector3<float> *): x, y, z only.
    DC_ROUTINE(0x156e90, "GetPosition__7CObjectFP11CVector3<f>", leaf, none)
    {
        toFloats(call.ram, call.arg(1), call.ptr<CObject>(0)->position);
        leftInF0(call, call.ptr<CObject>(0)->position);
    }

    // The other CVector3<float> getters copy the whole 16 bytes.
    DC_ROUTINE(0x156eb0, "GetVelocity__7CObjectFP11CVector3<f>", leaf, none) { get16(call, &CObject::velocity); }
    DC_ROUTINE(0x156ec0, "GetAcceleration__7CObjectFP11CVector3<f>", leaf, none) { get16(call, &CObject::acceleration); }
    DC_ROUTINE(0x156ed0, "GetGravity__7CObjectFP11CVector3<f>", leaf, none) { get16(call, &CObject::gravity); }
    DC_ROUTINE(0x156ee0, "GetMoment__7CObjectFP11CVector3<f>", leaf, none) { get16(call, &CObject::moment); }
    DC_ROUTINE(0x156f10, "GetRotation__7CObjectFP11CVector3<f>", leaf, none) { get16(call, &CObject::rotation); }
    DC_ROUTINE(0x156f20, "GetRotVelocity__7CObjectFP11CVector3<f>", leaf, none) { get16(call, &CObject::rotVelocity); }
    DC_ROUTINE(0x156f30, "GetRotAcceleration__7CObjectFP11CVector3<f>", leaf, none) { get16(call, &CObject::rotAcceleration); }

    // void CObject::GetRotation(float *xyz).
    DC_ROUTINE(0x156ef0, "GetRotation__7CObjectFPf", leaf, none)
    {
        toFloats(call.ram, call.arg(1), call.ptr<CObject>(0)->rotation);
        leftInF0(call, call.ptr<CObject>(0)->rotation);
    }

    // The members' addresses.
    DC_ROUTINE(0x156f40, "GetVelocity__7CObjectFv", leaf, v0) { call.ret(call.arg(0) + offsetof(CObject, velocity)); }
    DC_ROUTINE(0x156f50, "GetAcceleration__7CObjectFv", leaf, v0) { call.ret(call.arg(0) + offsetof(CObject, acceleration)); }
    DC_ROUTINE(0x156f60, "GetGravity__7CObjectFv", leaf, v0) { call.ret(call.arg(0) + offsetof(CObject, gravity)); }
    DC_ROUTINE(0x156f70, "GetMoment__7CObjectFv", leaf, v0) { call.ret(call.arg(0) + offsetof(CObject, moment)); }
    DC_ROUTINE(0x156f80, "GetRotation__7CObjectFv", leaf, v0) { call.ret(call.arg(0) + offsetof(CObject, rotation)); }
    DC_ROUTINE(0x156f90, "GetRotVelocity__7CObjectFv", leaf, v0) { call.ret(call.arg(0) + offsetof(CObject, rotVelocity)); }
    DC_ROUTINE(0x156fa0, "GetRotAcceleration__7CObjectFv", leaf, v0) { call.ret(call.arg(0) + offsetof(CObject, rotAcceleration)); }

    // void CObject::SetScale(float x, float y, float z), SetScale(float *), GetScale(float *).
    DC_ROUTINE(0x156fb0, "SetScale__7CObjectFfff", leaf, none)
    {
        Vec4 &s = call.ptr<CObject>(0)->scale;
        s.x = call.farg(0);
        s.y = call.farg(1);
        s.z = call.farg(2);
    }
    DC_ROUTINE(0x156fd0, "SetScale__7CObjectFPf", leaf, none)
    {
        Vec4 &v = call.ptr<CObject>(0)->scale;
        xyz(v, call.ram, call.arg(1));
        leftInF0(call, v);
    }
    DC_ROUTINE(0x156ff0, "GetScale__7CObjectFPf", leaf, none)
    {
        toFloats(call.ram, call.arg(1), call.ptr<CObject>(0)->scale);
        leftInF0(call, call.ptr<CObject>(0)->scale);
    }

    // void CObject::Initialize(float mass): moment and scale (1, 1, 1), position (0, 0, 0), the other vectors zero.
    // The vectors are set from one CVector3<float> zero(0, 0, 0) on the stack, copied whole: its w was never written,
    // so every one of them gets the stale stack word there as w (the word 4 bytes under the caller's sp). Kept, as the
    // game does it; moment and scale keep the w they had.
    DC_ROUTINE(0x157050, "Initialize__7CObjectFf", leaf, none)
    {
        CObject &o = *call.ptr<CObject>(0);
        o.mass = call.farg(0);
        o.moment.x = o.moment.y = o.moment.z = 1.0f;
        o.scale.x = o.scale.y = o.scale.z = 1.0f;
        o.position.x = o.position.y = o.position.z = 0.0f;
        Vec4 zero{0.0f, 0.0f, 0.0f, 0.0f};
        std::memcpy(&zero.w, decomp::at(call.ram, call.ctx->r[29].uw[0] - 4u, 4), 4);
        o.gravity = o.acceleration = o.velocity = zero;
        o.rotAcceleration = o.rotVelocity = o.rotation = zero;
        leftInV1(call, zero);
    }

    // CObject &CObject::operator=(const CObject &): mass and the vectors (the vtable stays); returns this (the whole
    // 128-bit register, as the original's move does).
    DC_ROUTINE(0x1431e0, "__as__7CObjectFRC7CObject", leaf, v0)
    {
        CObject &to = *call.ptr<CObject>(0);
        const CObject &from = *call.ptr<CObject>(1);
        to.mass = from.mass;
        to.position = from.position;
        to.velocity = from.velocity;
        to.acceleration = from.acceleration;
        to.gravity = from.gravity;
        to.moment = from.moment;
        to.rotation = from.rotation;
        to.rotVelocity = from.rotVelocity;
        to.rotAcceleration = from.rotAcceleration;
        to.scale = from.scale;
        call.ctx->r[2] = call.ctx->r[4];
        // As the original leaves them: the position's four floats through f3..f0 (x in f3, w in f0).
        call.leaveF(3, from.position.x), call.leaveF(2, from.position.y);
        call.leaveF(1, from.position.z), call.leaveF(0, from.position.w);
    }
}
