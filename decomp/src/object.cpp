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
    }

    // void CObject::Step(): nothing (the derived classes step).
    DC_ROUTINE(0x156ba0, "Step__7CObjectFv", leaf, none) {}

    // void CObject::SetMass(float).
    DC_ROUTINE(0x156c80, "SetMass__7CObjectFf", leaf, none) { call.ptr<CObject>(0)->mass = call.farg(0); }

    // void CObject::SetPosition(CVector3<float>): x, y, z only.
    DC_ROUTINE(0x156c90, "SetPosition__7CObjectF11CVector3<f>", leaf, none)
    {
        xyz(call.ptr<CObject>(0)->position, byValue(call, 1));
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
    DC_ROUTINE(0x156cf0, "SetVelocity__7CObjectF11CVector3<f>", leaf, none) { call.ptr<CObject>(0)->velocity = byValue(call, 1); }
    DC_ROUTINE(0x156d20, "SetAcceleration__7CObjectF11CVector3<f>", leaf, none) { call.ptr<CObject>(0)->acceleration = byValue(call, 1); }
    DC_ROUTINE(0x156d50, "SetGravity__7CObjectF11CVector3<f>", leaf, none) { call.ptr<CObject>(0)->gravity = byValue(call, 1); }
    DC_ROUTINE(0x156d80, "SetMoment__7CObjectF11CVector3<f>", leaf, none) { call.ptr<CObject>(0)->moment = byValue(call, 1); }
    DC_ROUTINE(0x156db0, "SetRotation__7CObjectF11CVector3<f>", leaf, none) { call.ptr<CObject>(0)->rotation = byValue(call, 1); }
    DC_ROUTINE(0x156e20, "SetRotVelocity__7CObjectF11CVector3<f>", leaf, none) { call.ptr<CObject>(0)->rotVelocity = byValue(call, 1); }
    DC_ROUTINE(0x156e50, "SetRotAcceleration__7CObjectF11CVector3<f>", leaf, none) { call.ptr<CObject>(0)->rotAcceleration = byValue(call, 1); }

    // void CObject::SetRotation(float x, float y, float z).
    DC_ROUTINE(0x156de0, "SetRotation__7CObjectFfff", leaf, none)
    {
        Vec4 &r = call.ptr<CObject>(0)->rotation;
        r.x = call.farg(0);
        r.y = call.farg(1);
        r.z = call.farg(2);
    }

    // void CObject::SetRotation(float *xyz).
    DC_ROUTINE(0x156e00, "SetRotation__7CObjectFPf", leaf, none) { xyz(call.ptr<CObject>(0)->rotation, call.ram, call.arg(1)); }

    // float CObject::GetMass().
    DC_ROUTINE(0x156e80, "GetMass__7CObjectFv", leaf, f0) { call.retFloat(call.ptr<CObject>(0)->mass); }

    // void CObject::GetPosition(CVector3<float> *): x, y, z only.
    DC_ROUTINE(0x156e90, "GetPosition__7CObjectFP11CVector3<f>", leaf, none)
    {
        toFloats(call.ram, call.arg(1), call.ptr<CObject>(0)->position);
    }

    // The other CVector3<float> getters copy the whole 16 bytes.
    DC_ROUTINE(0x156eb0, "GetVelocity__7CObjectFP11CVector3<f>", leaf, none) { *call.quad(1) = call.ptr<CObject>(0)->velocity; }
    DC_ROUTINE(0x156ec0, "GetAcceleration__7CObjectFP11CVector3<f>", leaf, none) { *call.quad(1) = call.ptr<CObject>(0)->acceleration; }
    DC_ROUTINE(0x156ed0, "GetGravity__7CObjectFP11CVector3<f>", leaf, none) { *call.quad(1) = call.ptr<CObject>(0)->gravity; }
    DC_ROUTINE(0x156ee0, "GetMoment__7CObjectFP11CVector3<f>", leaf, none) { *call.quad(1) = call.ptr<CObject>(0)->moment; }
    DC_ROUTINE(0x156f10, "GetRotation__7CObjectFP11CVector3<f>", leaf, none) { *call.quad(1) = call.ptr<CObject>(0)->rotation; }
    DC_ROUTINE(0x156f20, "GetRotVelocity__7CObjectFP11CVector3<f>", leaf, none) { *call.quad(1) = call.ptr<CObject>(0)->rotVelocity; }
    DC_ROUTINE(0x156f30, "GetRotAcceleration__7CObjectFP11CVector3<f>", leaf, none) { *call.quad(1) = call.ptr<CObject>(0)->rotAcceleration; }

    // void CObject::GetRotation(float *xyz).
    DC_ROUTINE(0x156ef0, "GetRotation__7CObjectFPf", leaf, none) { toFloats(call.ram, call.arg(1), call.ptr<CObject>(0)->rotation); }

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
    DC_ROUTINE(0x156fd0, "SetScale__7CObjectFPf", leaf, none) { xyz(call.ptr<CObject>(0)->scale, call.ram, call.arg(1)); }
    DC_ROUTINE(0x156ff0, "GetScale__7CObjectFPf", leaf, none) { toFloats(call.ram, call.arg(1), call.ptr<CObject>(0)->scale); }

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
    }
}
