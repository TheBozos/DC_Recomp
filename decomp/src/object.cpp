// CObject's accessors (object.h). Every routine here is a leaf: it calls nothing and charges no EE time.
#include "object.h"

#include "dc/decomp/ps2float.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"

#include "bozo/recomp.h"

#include <cstring>

namespace dc::game
{
    using namespace decomp;

    namespace
    {
        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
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

    // CObject::GetDistance(CObject &): it calls sceVu0CopyVector, DistVector.
    DC_ROUTINE(0x156bb0, "GetDistance__7CObjectFR7CObject", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x156bd0: goto L156bd0;
        case 0x156be0: goto L156be0;
        case 0x156bf0: goto L156bf0;
        default: break;
        }
        call.open(0x40, saves);
        r[16] = r[4];
        r[4].ud[0] = sx(call.sp() + 0x30);
        r[5].ud[0] = sx(r[5].uw[0] + 0x10);
        if (call.callGuest(8, 0x121830, 0x156bd0)) // sceVu0CopyVector
            return;
    L156bd0:
        r[4].ud[0] = sx(call.sp() + 0x20);
        r[5].ud[0] = sx(r[16].uw[0] + 0x10);
        if (call.callGuest(8, 0x121830, 0x156be0)) // sceVu0CopyVector
            return;
    L156be0:
        r[4].ud[0] = sx(call.sp() + 0x20);
        r[5].ud[0] = sx(call.sp() + 0x30);
        if (call.callGuest(8, 0x123590, 0x156bf0)) // DistVector
            return;
    L156bf0:
        goto out;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x156bb0, 0x156bd0, 0x156be0, 0x156bf0);

    // CObject::GetDir(CObject &, float *): it calls sceVu0CopyVector, sceVu0SubVector.
    DC_ROUTINE(0x156c10, "GetDir__7CObjectFR7CObjectPf", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x156c38: goto L156c38;
        case 0x156c48: goto L156c48;
        case 0x156c5c: goto L156c5c;
        default: break;
        }
        call.open(0x50, saves);
        r[17] = r[4];
        r[16] = r[6];
        r[4].ud[0] = sx(call.sp() + 0x40);
        r[5].ud[0] = sx(r[5].uw[0] + 0x10);
        if (call.callGuest(8, 0x121830, 0x156c38)) // sceVu0CopyVector
            return;
    L156c38:
        r[4].ud[0] = sx(call.sp() + 0x30);
        r[5].ud[0] = sx(r[17].uw[0] + 0x10);
        if (call.callGuest(8, 0x121830, 0x156c48)) // sceVu0CopyVector
            return;
    L156c48:
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x40);
        r[6].ud[0] = sx(call.sp() + 0x30);
        if (call.callGuest(8, 0x1217b8, 0x156c5c)) // sceVu0SubVector
            return;
    L156c5c:
        goto out;
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x156c10, 0x156c38, 0x156c48, 0x156c5c);

    // CObjectFrame::SetFrame(CFrameVu1 *, int): a leaf (no calls).
    DC_ROUTINE(0x1570c0, "SetFrame__12CObjectFrameFP9CFrameVu1i", leaf, v0)
    {
        auto &r = call.ctx->r;
        if (sd(r[6].ud[0]) >= 0)
        {
            r[1].ud[0] = sd(r[6].ud[0]) < 4 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[3].ud[0] = sx(r[6].uw[0] << 2);
                r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                word(call, r[3].uw[0] + 0xb0) = r[5].uw[0];
            }
        }
        return;
    }

    // CObjectFrame::FrameObjectOnOff(char *, int): it calls CFrame::SearchFrame.
    DC_ROUTINE(0x1570f0, "FrameObjectOnOff__12CObjectFrameFPci", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x157148: goto L157148;
        case 0x157128: goto L157128;
        default: break;
        }
        call.open(0x50, saves);
        r[19] = r[4];
        r[18] = r[5];
        r[17] = r[6];
        if (r[18].ud[0] != 0)
        {
            r[16] = {};
            goto L157158;
        L157128:
            r[3].ud[0] = sx(r[16].uw[0] << 2);
            r[3].ud[0] = sx(r[3].uw[0] + r[19].uw[0]);
            r[4].ud[0] = sx(word(call, r[3].uw[0] + 0xb0));
            if (r[4].ud[0] != 0)
            {
                r[5] = r[18];
                if (call.callGuest(8, 0x128700, 0x157148)) // CFrame::SearchFrame
                    return;
            L157148:
                if (r[2].ud[0] != 0)
                {
                    half(call, r[2].uw[0] + 0xb0) = static_cast<uint16_t>(r[17].uw[0]);
                }
            }
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L157158:
            r[3].ud[0] = sd(r[16].ud[0]) < 4 ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x157128))
                    return;
                goto L157128;
            }
        }
        goto out;
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x1570f0, 0x157148, 0x157128);

    // CObjectFrame::Draw(): it calls CFrame::SetPosition, CFrame::SetRotation, CFrame::SetScale, MGDraw.
    DC_ROUTINE(0x157190, "Draw__12CObjectFrameFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1571c4: goto L1571c4;
        case 0x1571dc: goto L1571dc;
        case 0x1571f4: goto L1571f4;
        case 0x157200: goto L157200;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        r[3].ud[0] = sx(DC_FIELD(CObjectFrame, visible, call.ram, r[4].uw[0]));
        if (r[3].ud[0] != 0)
        {
            r[4].ud[0] = sx(DC_FIELD(CObjectFrame, frame, call.ram, r[16].uw[0]));
            if (r[4].ud[0] != 0)
            {
                r[5].ud[0] = sx(r[16].uw[0] + 0x10);
                if (call.callGuest(8, 0x127ee0, 0x1571c4)) // CFrame::SetPosition
                    return;
            L1571c4:
                r[4].ud[0] = sx(DC_FIELD(CObjectFrame, frame, call.ram, r[16].uw[0]));
                f[12] = DC_FIELD(CObjectFrame, rotX, call.ram, r[16].uw[0]);
                f[13] = DC_FIELD(CObjectFrame, rotY, call.ram, r[16].uw[0]);
                f[14] = DC_FIELD(CObjectFrame, rotZ, call.ram, r[16].uw[0]);
                if (call.callGuest(8, 0x128dc0, 0x1571dc)) // CFrame::SetRotation
                    return;
            L1571dc:
                r[4].ud[0] = sx(DC_FIELD(CObjectFrame, frame, call.ram, r[16].uw[0]));
                f[12] = DC_FIELD(CObjectFrame, scaleX, call.ram, r[16].uw[0]);
                f[13] = DC_FIELD(CObjectFrame, scaleY, call.ram, r[16].uw[0]);
                f[14] = DC_FIELD(CObjectFrame, scaleZ, call.ram, r[16].uw[0]);
                if (call.callGuest(8, 0x127f50, 0x1571f4)) // CFrame::SetScale
                    return;
            L1571f4:
                r[4].ud[0] = sx(DC_FIELD(CObjectFrame, frame, call.ram, r[16].uw[0]));
                if (call.callGuest(8, 0x12ed80, 0x157200)) // MGDraw
                    return;
            }
        }
    L157200:
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x157190, 0x1571c4, 0x1571dc, 0x1571f4, 0x157200);

    // CObjectFrame::DrawLOD(float *, int, int, int *): it calls CFrame::SetPosition, CFrame::SetRotation,
    // CFrame::GetLWMatrix, MulMatrix, CFrame::SetScale, MGDraw.
    DC_ROUTINE(0x157220, "DrawLOD__12CObjectFrameFPfiiPi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {21, 0x50}, {20, 0x40}, {19, 0x30},
                                                                    {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1572ac: goto L1572ac;
        case 0x1572e0: goto L1572e0;
        case 0x1572f8: goto L1572f8;
        case 0x157308: goto L157308;
        case 0x157320: goto L157320;
        case 0x15734c: goto L15734c;
        case 0x1573ac: goto L1573ac;
        case 0x1573f0: goto L1573f0;
        case 0x157408: goto L157408;
        case 0x157420: goto L157420;
        case 0x15742c: goto L15742c;
        default: break;
        }
        call.open(0xf0, saves);
        r[21] = r[4];
        r[20] = r[5];
        r[19] = r[6];
        r[18] = r[7];
        r[17] = r[8];
        r[3].ud[0] = sx(DC_FIELD(CObjectFrame, visible, call.ram, r[4].uw[0]));
        if (r[3].ud[0] != 0)
        {
            r[4].ud[0] = sx(DC_FIELD(CObjectFrame, frame, call.ram, r[21].uw[0]));
            if (r[4].ud[0] != 0)
            {
                if (sd(r[19].ud[0]) < 0)
                {
                    r[19] = {};
                }
                r[3].ud[0] = sd(r[18].ud[0]) < 4 ? 1 : 0;
                if (r[3].ud[0] == 0)
                {
                    r[18].ud[0] = 3;
                }
                r[1].ud[0] = sd(r[18].ud[0]) < sd(r[19].ud[0]) ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[18] = r[19];
                }
                if (r[19].ud[0] == r[18].ud[0])
                {
                    r[16] = r[19];
                    goto L1572c4;
                L1572ac:
                    r[3].ud[0] = sx(r[16].uw[0] << 2);
                    r[3].ud[0] = sx(r[3].uw[0] + r[21].uw[0]);
                    r[3].ud[0] = sx(word(call, r[3].uw[0] + 0xb0));
                    if (r[3].ud[0] != 0)
                        goto L1573cc;
                    r[16].ud[0] = sx(r[16].uw[0] - 0x1);
                L1572c4:
                    if (sd(r[16].ud[0]) >= 0)
                    {
                        if (call.checkpoint(32, 0x1572ac))
                            return;
                        goto L1572ac;
                    }
                }
                else
                {
                    r[5].ud[0] = sx(r[21].uw[0] + 0x10);
                    if (call.callGuest(8, 0x127ee0, 0x1572e0)) // CFrame::SetPosition
                        return;
                L1572e0:
                    r[4].ud[0] = sx(DC_FIELD(CObjectFrame, frame, call.ram, r[21].uw[0]));
                    f[12] = DC_FIELD(CObjectFrame, rotX, call.ram, r[21].uw[0]);
                    f[13] = DC_FIELD(CObjectFrame, rotY, call.ram, r[21].uw[0]);
                    f[14] = DC_FIELD(CObjectFrame, rotZ, call.ram, r[21].uw[0]);
                    if (call.callGuest(8, 0x128dc0, 0x1572f8)) // CFrame::SetRotation
                        return;
                L1572f8:
                    r[4].ud[0] = sx(DC_FIELD(CObjectFrame, frame, call.ram, r[21].uw[0]));
                    r[5].ud[0] = sx(call.sp() + 0x70);
                    if (call.callGuest(8, 0x1281b0, 0x157308)) // C::GetLWMatrix
                        return;
                L157308:
                    r[4].ud[0] = sx(call.sp() + 0xb0);
                    r[2].ud[0] = 0x1c70000;
                    r[5].ud[0] = 0x1c75530;
                    r[6].ud[0] = sx(call.sp() + 0x70);
                    if (call.callGuest(8, 0x1235d0, 0x157320)) // MulMatrix
                        return;
                L157320:
                    f[0] = word(call, call.sp() + 0xe0);
                    f[1] = bozo::fmul(call.ctx, f[0], f[0]);
                    f[0] = word(call, call.sp() + 0xe4);
                    f[0] = bozo::fmul(call.ctx, f[0], f[0]);
                    call.ctx->facc = bozo::fadd(call.ctx, f[1], f[0]);
                    f[0] = word(call, call.sp() + 0xe8);
                    f[1] = bozo::fmadd(call.ctx, call.ctx->facc, f[0], f[0]);
                    r[4] = {};
                    r[16] = {};
                    goto L157374;
                L15734c:
                    r[3].ud[0] = sx(r[16].uw[0] << 2);
                    r[3].ud[0] = sx(r[20].uw[0] + r[3].uw[0]);
                    f[0] = word(call, r[3].uw[0]);
                    f[0] = bozo::fmul(call.ctx, f[0], f[0]);
                    {
                        const bool c = bozo::ps2f::lt(f[1], f[0]);
                        call.leaveCondition(c);
                        if (c)
                            goto L157380;
                    }
                    r[4] = r[16];
                    r[16].ud[0] = sx(r[16].uw[0] + 0x1);
                L157374:
                    r[3].ud[0] = sd(r[16].ud[0]) < 4 ? 1 : 0;
                    if (r[3].ud[0] != 0)
                    {
                        if (call.checkpoint(32, 0x15734c))
                            return;
                        goto L15734c;
                    }
                L157380:
                    r[1].ud[0] = sd(r[19].ud[0]) < sd(r[4].ud[0]) ? 1 : 0;
                    if (r[1].ud[0] == 0)
                    {
                        r[4] = r[19];
                    }
                    r[3].ud[0] = sd(r[4].ud[0]) < sd(r[18].ud[0]) ? 1 : 0;
                    if (r[3].ud[0] == 0)
                    {
                        r[4] = r[18];
                    }
                    r[16] = r[4];
                    goto L1573c4;
                L1573ac:
                    r[3].ud[0] = sx(r[16].uw[0] << 2);
                    r[3].ud[0] = sx(r[3].uw[0] + r[21].uw[0]);
                    r[3].ud[0] = sx(word(call, r[3].uw[0] + 0xb0));
                    if (r[3].ud[0] == 0)
                    {
                        r[16].ud[0] = sx(r[16].uw[0] - 0x1);
                    L1573c4:
                        if (sd(r[16].ud[0]) >= 0)
                        {
                            if (call.checkpoint(32, 0x1573ac))
                                return;
                            goto L1573ac;
                        }
                    }
                }
            L1573cc:
                r[3].ud[0] = sx(r[16].uw[0] << 2);
                r[3].ud[0] = sx(r[3].uw[0] + r[21].uw[0]);
                r[18].ud[0] = sx(r[3].uw[0] + 0xb0);
                r[4].ud[0] = sx(word(call, r[3].uw[0] + 0xb0));
                if (r[4].ud[0] != 0)
                {
                    r[5].ud[0] = sx(r[21].uw[0] + 0x10);
                    if (call.callGuest(8, 0x127ee0, 0x1573f0)) // CFrame::SetPosition
                        return;
                L1573f0:
                    r[4].ud[0] = sx(word(call, r[18].uw[0]));
                    f[12] = DC_FIELD(CObjectFrame, rotX, call.ram, r[21].uw[0]);
                    f[13] = DC_FIELD(CObjectFrame, rotY, call.ram, r[21].uw[0]);
                    f[14] = DC_FIELD(CObjectFrame, rotZ, call.ram, r[21].uw[0]);
                    if (call.callGuest(8, 0x128dc0, 0x157408)) // CFrame::SetRotation
                        return;
                L157408:
                    r[4].ud[0] = sx(word(call, r[18].uw[0]));
                    f[12] = DC_FIELD(CObjectFrame, scaleX, call.ram, r[21].uw[0]);
                    f[13] = DC_FIELD(CObjectFrame, scaleY, call.ram, r[21].uw[0]);
                    f[14] = DC_FIELD(CObjectFrame, scaleZ, call.ram, r[21].uw[0]);
                    if (call.callGuest(8, 0x127f50, 0x157420)) // CFrame::SetScale
                        return;
                L157420:
                    r[4].ud[0] = sx(word(call, r[18].uw[0]));
                    if (call.callGuest(8, 0x12ed80, 0x15742c)) // MGDraw
                        return;
                }
            L15742c:
                if (r[17].ud[0] != 0)
                {
                    word(call, r[17].uw[0]) = r[16].uw[0];
                }
            }
        }
        goto out;
    out:
        call.close(0xf0, saves);
    }
    DC_RESUMES(0x157220, 0x1572ac, 0x1572e0, 0x1572f8, 0x157308, 0x157320, 0x15734c, 0x1573ac, 0x1573f0, 0x157408,
               0x157420, 0x15742c);

    // CWater::__as(CWater &): it calls CVisualPolyVu1::__as, CFrameVu1::__as.
    DC_ROUTINE(0x143260, "__as__6CWaterFR6CWater", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1432ac: goto L1432ac;
        case 0x1432f8: goto L1432f8;
        case 0x143338: goto L143338;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = r[4];
        r[16] = r[5];
        r[2].ud[0] = sx(DC_FIELD(CWater, rows, call.ram, r[5].uw[0]));
        DC_FIELD(CWater, rows, call.ram, r[4].uw[0]) = r[2].uw[0];
        r[2].ud[0] = sx(DC_FIELD(CWater, columns, call.ram, r[5].uw[0]));
        DC_FIELD(CWater, columns, call.ram, r[4].uw[0]) = r[2].uw[0];
        r[2].ud[0] = sx(DC_FIELD(CWater, heights, call.ram, r[5].uw[0]));
        DC_FIELD(CWater, heights, call.ram, r[4].uw[0]) = r[2].uw[0];
        f[1] = DC_FIELD(CWater, heightsA, call.ram, r[5].uw[0]);
        f[0] = DC_FIELD(CWater, heightsB, call.ram, r[5].uw[0]);
        DC_FIELD(CWater, heightsA, call.ram, r[4].uw[0]) = f[1];
        DC_FIELD(CWater, heightsB, call.ram, r[4].uw[0]) = f[0];
        r[6].ud[0] = sx(r[16].uw[0] + 0x20);
        r[5].ud[0] = sx(r[17].uw[0] + 0x20);
        r[4].ud[0] = 8;
    L1432ac:
        r[3].ud[0] = sx(word(call, r[6].uw[0]));
        r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x4));
        r[6].ud[0] = sx(r[6].uw[0] + 0x8);
        r[4].ud[0] = sx(r[4].uw[0] - 0x1);
        word(call, r[5].uw[0]) = r[3].uw[0];
        word(call, r[5].uw[0] + 0x4) = r[2].uw[0];
        r[5].ud[0] = sx(r[5].uw[0] + 0x8);
        if (sd(r[4].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x1432ac))
                return;
            goto L1432ac;
        }
        r[2].ud[0] = sx(DC_FIELD(CWater, word60, call.ram, r[16].uw[0]));
        DC_FIELD(CWater, word60, call.ram, r[17].uw[0]) = r[2].uw[0];
        f[1] = DC_FIELD(CWater, vuDataA, call.ram, r[16].uw[0]);
        f[0] = DC_FIELD(CWater, vuDataB, call.ram, r[16].uw[0]);
        DC_FIELD(CWater, vuDataA, call.ram, r[17].uw[0]) = f[1];
        DC_FIELD(CWater, vuDataB, call.ram, r[17].uw[0]) = f[0];
        r[4].ud[0] = sx(r[17].uw[0] + 0x70);
        r[5].ud[0] = sx(r[16].uw[0] + 0x70);
        if (call.callGuest(8, 0x143360, 0x1432f8)) // CVisualPolyVu1::__as
            return;
    L1432f8:
        f[0] = DC_FIELD(CWater, color, call.ram, r[16].uw[0]);
        DC_FIELD(CWater, color, call.ram, r[17].uw[0]) = f[0];
        f[0] = DC_FIELD(CWater, ripple, call.ram, r[16].uw[0]);
        DC_FIELD(CWater, ripple, call.ram, r[17].uw[0]) = f[0];
        f[0] = DC_FIELD(CWater, damping, call.ram, r[16].uw[0]);
        DC_FIELD(CWater, damping, call.ram, r[17].uw[0]) = f[0];
        f[0] = DC_FIELD(CWater, heightScale, call.ram, r[16].uw[0]);
        DC_FIELD(CWater, heightScale, call.ram, r[17].uw[0]) = f[0];
        f[0] = DC_FIELD(CWater, slopeScale, call.ram, r[16].uw[0]);
        DC_FIELD(CWater, slopeScale, call.ram, r[17].uw[0]) = f[0];
        r[2].ud[0] = sx(DC_FIELD(CWater, vuDataBuilt, call.ram, r[16].uw[0]));
        DC_FIELD(CWater, vuDataBuilt, call.ram, r[17].uw[0]) = r[2].uw[0];
        r[4].ud[0] = sx(r[17].uw[0] + 0xb0);
        r[5].ud[0] = sx(r[16].uw[0] + 0xb0);
        if (call.callGuest(8, 0x12a2b0, 0x143338)) // C::__as
            return;
    L143338:
        r[2] = r[17];
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x143260, 0x1432ac, 0x1432f8, 0x143338);
}
