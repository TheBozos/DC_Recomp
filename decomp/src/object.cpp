// CObject's accessors (object.h). Every routine here is a leaf: it calls nothing and charges no EE time.
#include "object.h"

#include "dc/decomp/ps2float.h"
#include "dc/decomp/functions.h"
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
    DC_FUNCTION(0x156ba0, "Step__7CObjectFv", void, CObject_Step, (int self))
    {

    }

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
    DC_FUNCTION(0x156f40, "GetVelocity__7CObjectFv", int, CObject_GetVelocity, (int self))
    {
        return self + 32;
    }
    DC_FUNCTION(0x156f50, "GetAcceleration__7CObjectFv", int, CObject_GetAcceleration, (int self))
    {
        return self + 48;
    }
    DC_FUNCTION(0x156f60, "GetGravity__7CObjectFv", int, CObject_GetGravity, (int self))
    {
        return self + 64;
    }
    DC_FUNCTION(0x156f70, "GetMoment__7CObjectFv", int, CObject_GetMoment, (int self))
    {
        return self + 80;
    }
    DC_FUNCTION(0x156f80, "GetRotation__7CObjectFv", int, CObject_GetRotation, (int self))
    {
        return self + 96;
    }
    DC_FUNCTION(0x156f90, "GetRotVelocity__7CObjectFv", int, CObject_GetRotVelocity, (int self))
    {
        return self + 112;
    }
    DC_FUNCTION(0x156fa0, "GetRotAcceleration__7CObjectFv", int, CObject_GetRotAcceleration, (int self))
    {
        return self + 128;
    }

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
    DC_FUNCTION(0x156bb0, "GetDistance__7CObjectFR7CObject", Float, CObject_GetDistance, (int self, int a1))
    {
        Frame<0x40> frame;
        sceVu0CopyVector(frame + 0x30, a1 + 16);
        sceVu0CopyVector(frame + 0x20, self + 16);
        return DistVector2(frame + 0x20, frame + 0x30);
    }

    // CObject::GetDir(CObject &, float *): it calls sceVu0CopyVector, sceVu0SubVector.
    DC_FUNCTION(0x156c10, "GetDir__7CObjectFR7CObjectPf", void, CObject_GetDir, (int self, int a1, int a2))
    {
        Frame<0x50> frame;
        sceVu0CopyVector(frame + 0x40, a1 + 16);
        sceVu0CopyVector(frame + 0x30, self + 16);
        sceVu0SubVector(a2, frame + 0x40, frame + 0x30);
    }

    // CObjectFrame::SetFrame(CFrameVu1 *, int): a leaf (no calls).
    DC_FUNCTION(0x1570c0, "SetFrame__12CObjectFrameFP9CFrameVu1i", void, CObjectFrame_SetFrame, (Pointer<CObjectFrame> self, int a1, int a2))
    {
        if (a2 < 0)
            return;
        if (a2 >= 4)
            return;
        self->frames[a2] = a1;
    }

    // CObjectFrame::FrameObjectOnOff(char *, int): it calls CFrame::SearchFrame.
    DC_FUNCTION(0x1570f0, "FrameObjectOnOff__12CObjectFrameFPci", void, CObjectFrame_FrameObjectOnOff, (Pointer<CObjectFrame> self, int a1, int a2))
    {
        if (!a1)
            return;
        int i = 0;
        for (;;)
        {
            if (i >= 4)
                return;
            loopTurned();
            int frames = self->frames[i];
            if (frames)
            {
                Pointer<CFrame> frame(CFrame_SearchFrame(frames, a1));
                if (frame)
                    frame->attr.drawFlags = a2;
            }
            i++;
        }
    }

    // CObjectFrame::Draw(): it calls CFrame::SetPosition, CFrame::SetRotation, CFrame::SetScale, MGDraw.
    DC_FUNCTION(0x157190, "Draw__12CObjectFrameFv", void, CObjectFrame_Draw, (Pointer<CObjectFrame> self))
    {
        if (!self->visible)
            return;
        int frames = self->frames[0];
        if (!frames)
            return;
        CFrame_SetPosition(frames, self.address + 16);
        CFrame_SetRotation(self->frames[0], asFloat(self->rotX), asFloat(self->rotY), asFloat(self->rotZ));
        CFrame_SetScale2(self->frames[0], asFloat(self->scaleX), asFloat(self->scaleY), asFloat(self->scaleZ));
        MGDraw(self->frames[0]);
    }

    // CObjectFrame::DrawLOD(float *, int, int, int *): it calls CFrame::SetPosition, CFrame::SetRotation,
    // CFrame::GetLWMatrix, MulMatrix, CFrame::SetScale, MGDraw.
    DC_FUNCTION(0x157220, "DrawLOD__12CObjectFrameFPfiiPi", void, CObjectFrame_DrawLOD, (Pointer<CObjectFrame> self, int a1, int a2, int a3, int a4))
    {
        Frame<0xf0> frame;
        int n = a2;
        int n2 = a3;
        if (!self->visible)
            return;
        int frames = self->frames[0];
        if (!frames)
            return;
        if (n < 0)
            n = 0;
        if (n2 >= 4)
            n2 = 3;
        if (n2 < n)
            n2 = n;
        int i;
        if (n == n2)
        {
            for (i = n; turn(i >= 0); i--)
            {
                if (self->frames[i])
                    break;
            }
        }
        else
        {
            CFrame_SetPosition(frames, self.address + 16);
            CFrame_SetRotation(self->frames[0], asFloat(self->rotX), asFloat(self->rotY), asFloat(self->rotZ));
            CFrame_GetLWMatrix(self->frames[0], frame + 0x70);
            MulMatrix(frame + 0xb0, 0x1c75530, frame + 0x70);
            Float f = asFloat(*Pointer<uint32_t>(frame + 0xe0));
            Float f2 = asFloat(*Pointer<uint32_t>(frame + 0xe4));
            Float f3 = asFloat(*Pointer<uint32_t>(frame + 0xe8));
            Float f4 = f * f + f2 * f2 + f3 * f3;
            int n3 = 0;
            for (int i2 = 0; turn(i2 < 4); i2++)
            {
                Float f5 = asFloat(*Pointer<uint32_t>(a1 + (i2 << 2)));
                if (f4 < f5 * f5)
                    break;
                n3 = i2;
            }
            if (n >= n3)
                n3 = n;
            if (n3 >= n2)
                n3 = n2;
            for (i = n3; turn(i >= 0); i--)
            {
                if (self->frames[i])
                    break;
            }
        }
        Pointer<CObjectFrame> objectFrame((i << 2) + self.address);
        int n4 = objectFrame.address + 176;
        int frames2 = objectFrame->frames[0];
        if (frames2)
        {
            CFrame_SetPosition(frames2, self.address + 16);
            CFrame_SetRotation(Element(CObjectFrame, frames, uint32_t(n4)), asFloat(self->rotX), asFloat(self->rotY), asFloat(self->rotZ));
            CFrame_SetScale2(Element(CObjectFrame, frames, uint32_t(n4)), asFloat(self->scaleX), asFloat(self->scaleY), asFloat(self->scaleZ));
            MGDraw(Element(CObjectFrame, frames, uint32_t(n4)));
        }
        if (!a4)
            return;
        *Pointer<uint32_t>(a4) = i;
    }

    // CWater::__as(CWater &): it calls CVisualPolyVu1::__as, CFrameVu1::__as.
    DC_FUNCTION(0x143260, "__as__6CWaterFR6CWater", int, CWater_assign, (Pointer<CWater> self, Pointer<CWater> a1))
    {
        self->rows = a1->rows;
        self->columns = a1->columns;
        self->heights = a1->heights;
        self->heightsA = a1->heightsA;
        self->heightsB = a1->heightsB;
        int i = a1.address + 32;
        int i2 = self.address + 32;
        int i3 = 8;
        do
        {
            int n = *Pointer<uint32_t>(i);
            int n2 = *Pointer<uint32_t>(i + 4);
            i += 8;
            i3--;
            *Pointer<uint32_t>(i2) = n;
            *Pointer<uint32_t>(i2 + 4) = n2;
            i2 += 8;
        } while (turn(i3 > 0));
        self->word60 = a1->word60;
        self->vuDataA = a1->vuDataA;
        self->vuDataB = a1->vuDataB;
        CVisualPolyVu1_assign(self.address + 112, a1.address + 112);
        *Pointer<uint32_t>(self.address + 144) = *Pointer<uint32_t>(a1.address + 144);
        self->ripple = a1->ripple;
        self->damping = a1->damping;
        self->heightScale = a1->heightScale;
        self->slopeScale = a1->slopeScale;
        self->vuDataBuilt = a1->vuDataBuilt;
        CFrameVu1_assign(self.address + 176, a1.address + 176);
        return self.address;
    }
}
