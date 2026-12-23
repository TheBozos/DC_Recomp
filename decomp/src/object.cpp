// CObject's accessors (object.h). Every routine here is a leaf: it calls nothing and charges no EE time.
#include "dc/decomp/ps2float.h"
#include "dc/decomp/functions.h"
#include "dc/decomp/globals.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"

#include "bozo/recomp.h"

#include <cstring>

namespace dc::game
{
    using namespace decomp;

    // void CObject::Step(): nothing (the derived classes step).
    DC_FUNCTION(0x156ba0, "Step__7CObjectFv", void, CObject_Step, (Pointer<CObject> self))
    {
    }

    // void CObject::SetMass(float).
    DC_FUNCTION(0x156c80, "SetMass__7CObjectFf", void, CObject_SetMass, (Pointer<CObject> self, Float mass))
    {
        self->mass = mass;
    }

    // void CObject::SetPosition(CVector3<float>): x, y, z only.
    DC_FUNCTION(0x156c90, "SetPosition__7CObjectF11CVector3<f>", void, CObject_SetPosition, (Pointer<CObject> self, Pointer<FVector> vector))
    {
        self->position.x = vector->x;
        self->position.y = vector->y;
        self->position.z = vector->z;
    }

    // void CObject::SetPosition(float x, float y, float z).
    DC_FUNCTION(0x156cd0, "SetPosition__7CObjectFfff", void, CObject_SetPosition3, (Pointer<CObject> self, Float x, Float y, Float z))
    {
        self->position.x = x;
        self->position.y = y;
        self->position.z = z;
    }

    // The CVector3<float> setters copy the whole 16 bytes, w included.
    DC_FUNCTION(0x156cf0, "SetVelocity__7CObjectF11CVector3<f>", void, CObject_SetVelocity, (Pointer<CObject> self, Pointer<FVector> vector))
    {
        self->velocity = *vector;
    }
    DC_FUNCTION(0x156d20, "SetAcceleration__7CObjectF11CVector3<f>", void, CObject_SetAcceleration, (Pointer<CObject> self, Pointer<FVector> vector))
    {
        self->acceleration = *vector;
    }
    DC_FUNCTION(0x156d50, "SetGravity__7CObjectF11CVector3<f>", void, CObject_SetGravity, (Pointer<CObject> self, Pointer<FVector> vector))
    {
        self->gravity = *vector;
    }
    DC_FUNCTION(0x156d80, "SetMoment__7CObjectF11CVector3<f>", void, CObject_SetMoment, (Pointer<CObject> self, Pointer<FVector> vector))
    {
        self->moment = *vector;
    }
    DC_FUNCTION(0x156db0, "SetRotation__7CObjectF11CVector3<f>", void, CObject_SetRotation, (Pointer<CObject> self, Pointer<FVector> vector))
    {
        self->rotation = *vector;
    }
    DC_FUNCTION(0x156e20, "SetRotVelocity__7CObjectF11CVector3<f>", void, CObject_SetRotVelocity, (Pointer<CObject> self, Pointer<FVector> vector))
    {
        self->rotVelocity = *vector;
    }
    DC_FUNCTION(0x156e50, "SetRotAcceleration__7CObjectF11CVector3<f>", void, CObject_SetRotAcceleration, (Pointer<CObject> self, Pointer<FVector> vector))
    {
        self->rotAcceleration = *vector;
    }

    // void CObject::SetRotation(float x, float y, float z).
    DC_FUNCTION(0x156de0, "SetRotation__7CObjectFfff", void, CObject_SetRotation3, (Pointer<CObject> self, Float x, Float y, Float z))
    {
        self->rotation.x = x;
        self->rotation.y = y;
        self->rotation.z = z;
    }

    // void CObject::SetRotation(float *xyz).
    DC_FUNCTION(0x156e00, "SetRotation__7CObjectFPf", void, CObject_SetRotation2, (Pointer<CObject> self, Pointer<Float> xyz))
    {
        self->rotation.x = xyz[0];
        self->rotation.y = xyz[1];
        self->rotation.z = xyz[2];
    }

    // float CObject::GetMass().
    DC_FUNCTION(0x156e80, "GetMass__7CObjectFv", Float, CObject_GetMass, (Pointer<CObject> self))
    {
        return self->mass;
    }

    // void CObject::GetPosition(CVector3<float> *): x, y, z only.
    DC_FUNCTION(0x156e90, "GetPosition__7CObjectFP11CVector3<f>", void, CObject_GetPosition, (Pointer<CObject> self, Pointer<FVector> out))
    {
        out->x = self->position.x;
        out->y = self->position.y;
        out->z = self->position.z;
    }

    // The other CVector3<float> getters copy the whole 16 bytes.
    DC_FUNCTION(0x156eb0, "GetVelocity__7CObjectFP11CVector3<f>", void, CObject_GetVelocity2, (Pointer<CObject> self, Pointer<FVector> out))
    {
        *out = self->velocity;
    }
    DC_FUNCTION(0x156ec0, "GetAcceleration__7CObjectFP11CVector3<f>", void, CObject_GetAcceleration2, (Pointer<CObject> self, Pointer<FVector> out))
    {
        *out = self->acceleration;
    }
    DC_FUNCTION(0x156ed0, "GetGravity__7CObjectFP11CVector3<f>", void, CObject_GetGravity2, (Pointer<CObject> self, Pointer<FVector> out))
    {
        *out = self->gravity;
    }
    DC_FUNCTION(0x156ee0, "GetMoment__7CObjectFP11CVector3<f>", void, CObject_GetMoment2, (Pointer<CObject> self, Pointer<FVector> out))
    {
        *out = self->moment;
    }
    DC_FUNCTION(0x156f10, "GetRotation__7CObjectFP11CVector3<f>", void, CObject_GetRotation3, (Pointer<CObject> self, Pointer<FVector> out))
    {
        *out = self->rotation;
    }
    DC_FUNCTION(0x156f20, "GetRotVelocity__7CObjectFP11CVector3<f>", void, CObject_GetRotVelocity2, (Pointer<CObject> self, Pointer<FVector> out))
    {
        *out = self->rotVelocity;
    }
    DC_FUNCTION(0x156f30, "GetRotAcceleration__7CObjectFP11CVector3<f>", void, CObject_GetRotAcceleration2, (Pointer<CObject> self, Pointer<FVector> out))
    {
        *out = self->rotAcceleration;
    }

    // void CObject::GetRotation(float *xyz).
    DC_FUNCTION(0x156ef0, "GetRotation__7CObjectFPf", void, CObject_GetRotation2, (Pointer<CObject> self, Pointer<Float> xyz))
    {
        xyz[0] = self->rotation.x;
        xyz[1] = self->rotation.y;
        xyz[2] = self->rotation.z;
    }

    // The members' addresses.
    DC_FUNCTION(0x156f40, "GetVelocity__7CObjectFv", int, CObject_GetVelocity, (Pointer<CObject> self))
    {
        return int(AddressOf(self, velocity).address);
    }
    DC_FUNCTION(0x156f50, "GetAcceleration__7CObjectFv", int, CObject_GetAcceleration, (Pointer<CObject> self))
    {
        return int(AddressOf(self, acceleration).address);
    }
    DC_FUNCTION(0x156f60, "GetGravity__7CObjectFv", int, CObject_GetGravity, (Pointer<CObject> self))
    {
        return int(AddressOf(self, gravity).address);
    }
    DC_FUNCTION(0x156f70, "GetMoment__7CObjectFv", int, CObject_GetMoment, (Pointer<CObject> self))
    {
        return int(AddressOf(self, moment).address);
    }
    DC_FUNCTION(0x156f80, "GetRotation__7CObjectFv", Pointer<FVector>, CObject_GetRotation, (Pointer<CObject> self))
    {
        return AddressOf(self, rotation);
    }
    DC_FUNCTION(0x156f90, "GetRotVelocity__7CObjectFv", int, CObject_GetRotVelocity, (Pointer<CObject> self))
    {
        return int(AddressOf(self, rotVelocity).address);
    }
    DC_FUNCTION(0x156fa0, "GetRotAcceleration__7CObjectFv", int, CObject_GetRotAcceleration, (Pointer<CObject> self))
    {
        return int(AddressOf(self, rotAcceleration).address);
    }

    // void CObject::SetScale(float x, float y, float z), SetScale(float *), GetScale(float *).
    DC_FUNCTION(0x156fb0, "SetScale__7CObjectFfff", void, CObject_SetScale2, (Pointer<CObject> self, Float x, Float y, Float z))
    {
        self->scale.x = x;
        self->scale.y = y;
        self->scale.z = z;
    }
    DC_FUNCTION(0x156fd0, "SetScale__7CObjectFPf", void, CObject_SetScale, (Pointer<CObject> self, Pointer<Float> xyz))
    {
        self->scale.x = xyz[0];
        self->scale.y = xyz[1];
        self->scale.z = xyz[2];
    }
    DC_FUNCTION(0x156ff0, "GetScale__7CObjectFPf", void, CObject_GetScale, (Pointer<CObject> self, Pointer<Float> xyz))
    {
        xyz[0] = self->scale.x;
        xyz[1] = self->scale.y;
        xyz[2] = self->scale.z;
    }

    // void CObject::Initialize(float mass): moment and scale (1, 1, 1), position (0, 0, 0), the other vectors zero.
    // The vectors are set from one CVector3<float> zero(0, 0, 0) on the stack, copied whole: its w was never written,
    // so every one of them gets the stale stack word there as w (the word 4 bytes under the caller's sp). Kept, as the
    // game does it; moment and scale keep the w they had.
    DC_FUNCTION(0x157050, "Initialize__7CObjectFf", void, CObject_Initialize, (Pointer<CObject> self, Float mass))
    {
        // The original copies a CVector3 (0, 0, 0) whose w it never set: the word its stack held.
        Frame<0x10> frame;
        const FVector zero{0.0f, 0.0f, 0.0f, *Pointer<Float>(frame + 0xc)};
        self->mass = mass;
        self->moment.x = self->moment.y = self->moment.z = 1.0f;
        self->scale.x = self->scale.y = self->scale.z = 1.0f;
        self->position.x = self->position.y = self->position.z = 0.0f;
        self->gravity = self->acceleration = self->velocity = zero;
        self->rotAcceleration = self->rotVelocity = self->rotation = zero;
    }

    // CObject &CObject::operator=(const CObject &): mass and the vectors (the vtable stays); returns this (the whole
    // 128-bit register, as the original's move does).
    DC_FUNCTION(0x1431e0, "__as__7CObjectFRC7CObject", void, CObject_assign, (Pointer<CObject> self, Pointer<CObject> from))
    {
        self->mass = from->mass;
        self->position = from->position;
        self->velocity = from->velocity;
        self->acceleration = from->acceleration;
        self->gravity = from->gravity;
        self->moment = from->moment;
        self->rotation = from->rotation;
        self->rotVelocity = from->rotVelocity;
        self->rotAcceleration = from->rotAcceleration;
        self->scale = from->scale;
    }

    // CObject::GetDistance(CObject &): it calls sceVu0CopyVector, DistVector.
    DC_FUNCTION(0x156bb0, "GetDistance__7CObjectFR7CObject", Float, CObject_GetDistance, (Pointer<CObject> self, Pointer<CObject> object))
    {
        Frame<0x40> frame;
        Pointer<FVector> position(frame + 0x20);
        Pointer<FVector> position2(frame + 0x30);
        sceVu0CopyVector(position2, AddressOf(object, position));
        sceVu0CopyVector(position, AddressOf(self, position));
        return DistVector2(position, position2);
    }

    // CObject::GetDir(CObject &, float *): it calls sceVu0CopyVector, sceVu0SubVector.
    DC_FUNCTION(0x156c10, "GetDir__7CObjectFR7CObjectPf", void, CObject_GetDir, (Pointer<CObject> self, Pointer<CObject> object, Pointer<Float> delta))
    {
        Frame<0x50> frame;
        Pointer<FVector> position(frame + 0x30);
        Pointer<FVector> position2(frame + 0x40);
        sceVu0CopyVector(position2, AddressOf(object, position));
        sceVu0CopyVector(position, AddressOf(self, position));
        sceVu0SubVector(delta, position2, position);
    }

    // CObjectFrame::SetFrame(CFrameVu1 *, int): a leaf (no calls).
    DC_FUNCTION(0x1570c0, "SetFrame__12CObjectFrameFP9CFrameVu1i", void, CObjectFrame_SetFrame, (Pointer<CObjectFrame> self, Pointer<CFrameVu1> frames, int frame2))
    {
        if (frame2 < 0)
            return;
        if (frame2 >= 4)
            return;
        self->frames[frame2] = frames.as<CFrame>();
    }

    // CObjectFrame::FrameObjectOnOff(char *, int): it calls CFrame::SearchFrame.
    DC_FUNCTION(0x1570f0, "FrameObjectOnOff__12CObjectFrameFPci", void, CObjectFrame_FrameObjectOnOff, (Pointer<CObjectFrame> self, Pointer<char> frameName, int drawFlags))
    {
        if (!frameName)
            return;
        for (int frame = 0; turn(frame < 4); frame++)
        {
            Pointer<CFrame> frames = self->frames[frame];
            if (frames)
            {
                Pointer<CFrame> frame2 = CFrame_SearchFrame(frames, frameName);
                if (frame2)
                    frame2->attr.drawFlags = drawFlags;
            }
        }
    }

    // CObjectFrame::Draw(): it calls CFrame::SetPosition, CFrame::SetRotation, CFrame::SetScale, MGDraw.
    DC_FUNCTION(0x157190, "Draw__12CObjectFrameFv", void, CObjectFrame_Draw, (Pointer<CObjectFrame> self))
    {
        if (!self->visible)
            return;
        if (!self->frames[0])
            return;
        CFrame_SetPosition(self->frames[0], AddressOf(self, position));
        CFrame_SetRotation(self->frames[0], self->rotX, self->rotY, self->rotZ);
        CFrame_SetScale2(self->frames[0], self->scaleX, self->scaleY, self->scaleZ);
        MGDraw(self->frames[0]);
    }

    // CObjectFrame::DrawLOD(float *, int, int, int *): it calls CFrame::SetPosition, CFrame::SetRotation,
    // CFrame::GetLWMatrix, MulMatrix, CFrame::SetScale, MGDraw.
    DC_FUNCTION(0x157220, "DrawLOD__12CObjectFrameFPfiiPi", void, CObjectFrame_DrawLOD, (Pointer<CObjectFrame> self, Pointer<Float> lodDistances, int drawFlags, int lod, Pointer<int> out))
    {
        Frame<0xf0> frame;
        Pointer<FMatrix> lWMatrix(frame + 0x70);
        Pointer<FMatrix> product(frame + 0xb0);
        int firstLod = drawFlags;
        int lastLod = lod;
        if (!self->visible)
            return;
        if (!self->frames[0])
            return;
        if (firstLod < 0)
            firstLod = 0;
        if (lastLod >= 4)
            lastLod = 3;
        if (lastLod < firstLod)
            lastLod = firstLod;
        int frame2;
        if (firstLod == lastLod)
        {
            for (frame2 = firstLod; turn(frame2 >= 0); frame2--)
            {
                if (self->frames[frame2])
                    break;
            }
        }
        else
        {
            CFrame_SetPosition(self->frames[0], AddressOf(self, position));
            CFrame_SetRotation(self->frames[0], self->rotX, self->rotY, self->rotZ);
            CFrame_GetLWMatrix(self->frames[0], lWMatrix);
            MulMatrix(product, AddressOf(g_mgRenderInfo, viewMatrix), lWMatrix);
            Float m = product->m30;
            Float m2 = product->m31;
            Float m3 = product->m32;
            Float distance = m * m + m2 * m2 + m3 * m3;
            int nearLod = 0;
            for (int i = 0; turn(i < 4); i++)
            {
                Float lodDistance = lodDistances[i];
                if (distance < lodDistance * lodDistance)
                    break;
                nearLod = i;
            }
            if (firstLod >= nearLod)
                nearLod = firstLod;
            if (nearLod >= lastLod)
                nearLod = lastLod;
            for (frame2 = nearLod; turn(frame2 >= 0); frame2--)
            {
                if (self->frames[frame2])
                    break;
            }
        }
        if (self->frames[frame2])
        {
            CFrame_SetPosition(self->frames[frame2], AddressOf(self, position));
            CFrame_SetRotation(self->frames[frame2], self->rotX, self->rotY, self->rotZ);
            CFrame_SetScale2(self->frames[frame2], self->scaleX, self->scaleY, self->scaleZ);
            MGDraw(self->frames[frame2]);
        }
        if (!out)
            return;
        *out = frame2;
    }

    // CWater::__as(CWater &): it calls CVisualPolyVu1::__as, CFrameVu1::__as.
    DC_FUNCTION(0x143260, "__as__6CWaterFR6CWater", void, CWater_assign, (Pointer<CWater> self, Pointer<CWater> water))
    {
        self->rows = water->rows;
        self->columns = water->columns;
        self->heights = water->heights;
        self->heightsA = water->heightsA;
        self->heightsB = water->heightsB;
        copyBlock(AddressOf(self, corners), AddressOf(water, corners), 64, 8);
        self->word60 = water->word60;
        self->vuDataA = water->vuDataA;
        self->vuDataB = water->vuDataB;
        CVisualPolyVu1_assign(AddressOf(self, visual), AddressOf(water, visual));
        *AddressOf(self, red).as<uint32_t>() = *AddressOf(water, red).as<uint32_t>();
        self->ripple = water->ripple;
        self->damping = water->damping;
        self->heightScale = water->heightScale;
        self->slopeScale = water->slopeScale;
        self->vuDataBuilt = water->vuDataBuilt;
        CFrameVu1_assign(AddressOf(self, frame), AddressOf(water, frame));
    }
}
