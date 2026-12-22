// The items' bombs: SetBombEffect sets one of the three bomb effects off, its blast's collision and, for a big one,
// its light. The effects' and the light's pointers (set by the dungeon's GameInit) left guest RAM for the native
// world (world.h: dunBombEffects, dunBombLight).
#include "dc/decomp/functions.h"
#include "dc/decomp/globals.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"
#include "dc/decomp/world.h"

#include "bozo/recomp.h"

#include <cstdint>
#include <initializer_list>

namespace dc::game
{
    using namespace decomp;

    // int SetBombEffect(float *pos, int a, int b, float scale): the first of the three bomb effects free
    // (dunBombEffects, 0xC0 bytes each: CItemBombEffect::CheckBomb) set off at pos (SetBomb with the scale), sound
    // 0x6C, the blast's collision set in the floor's collision data (dunCollision: CCollisionData::Set(pos, b, 45 *
    // scale, a, 3), radius 20 * scale; its entry's + 0x70 and + 0x74 10); above scale 1 the light (dunBombLight) at
    // pos, its + 0xC 1.0, range 30 * scale twice, 15 * scale, on. The collision's index, -1 with none free or none set.
    DC_FUNCTION(0x1d5940, "SetBombEffect__FPfiif", int, SetBombEffect, (Pointer<Float> pos, int a, int b, Float scale))
    {
        World &w = world();
        int i = 0;
        int n;
        for (;;)
        {
            if (i >= 3)
                return -1;
            loopTurned();
            n = i * 192;
            if (!CItemBombEffect_CheckBomb(w.dunBombEffects + n))
                break;
            i++;
        }
        CItemBombEffect_SetBomb(w.dunBombEffects + n, pos, scale);
        SndSePlay(108, -1, 0);
        int life = fptosi(45.0f * scale);
        int set = CCollisionData_Set(w.dunCollision, pos, b, life, 20.0f * scale, 0.0f, a, 3, 0, 0);
        if (set != -1)
        {
            Pointer<CCollisionData> dunCollision = w.dunCollision;
            dunCollision->entries[dunCollision->lastSet].hitTimer = 10;
            dunCollision->entries[dunCollision->lastSet].hitInterval = 10;
        }
        if (scale <= 1.0f)
            return set;
        Pointer<CShockWave> dunBombLight = w.dunBombLight;
        sceVu0CopyVector(dunBombLight, pos);
        dunBombLight->posW = 1.0f;
        Float baseSize = 30.0f * scale;
        dunBombLight->sizeGrowth = baseSize;
        dunBombLight->baseSize = baseSize;
        dunBombLight->size = 0.0f;
        dunBombLight->duration = 15.0f * scale;
        dunBombLight->phase = 0.0f;
        dunBombLight->alpha = 0.0f;
        dunBombLight->active = 1;
        return set;
    }

    // CItemBombEffect::Draw(CCamera *): it calls CCamera::GetPos, MGSetGsALPHA, MGSetGsZBUF, sceVu0Normalize,
    // MGRotTransPers3DSprite, CTextureManager::GetTexture, fptoui, set3DSprite.
    DC_FUNCTION(0x1d5b30, "Draw__15CItemBombEffectFP7CCamera", void, CItemBombEffect_Draw, (Pointer<CItemBombEffect> self, Pointer<CCamera> camera2))
    {
        Frame<0x130> frame;
        Pointer<FVector> pos(frame + 0xa0);
        Pointer<FVector> direction(frame + 0xb0);
        Pointer<FVector> pos2(frame + 0xc0);
        Pointer<IntVector> intVector(frame + 0xd0);
        Pointer<IntVector> intVector2(frame + 0xe0);
        Pointer<IntVector> intVector3(frame + 0xf0);
        Pointer<IntVector> intVector4(frame + 0x100);
        Pointer<IntRect> intRect(frame + 0x110);
        Pointer<GsAlphaFields> gsAlphaFields(frame + 0x120);
        Pointer<GsZbufFields> gsZbufFields(frame + 0x128);
        Pointer<uint8_t> gsZbufReg(frame + 0x128);
        CCamera_GetPos(camera2, pos);
        gsAlphaFields.as<GsAlphaReg>()->value = *mgAlpha;
        gsAlphaFields->blend &= -4;
        gsAlphaFields->blend = (gsAlphaFields->blend & -13) | 8;
        gsAlphaFields->blend &= -49;
        gsAlphaFields->blend = (gsAlphaFields->blend & -193) | 64;
        MGSetGsALPHA(gsAlphaFields);
        gsZbufFields.as<GsZbufReg>()->value = *mgZBuffer;
        gsZbufFields->mask = (gsZbufFields->mask & -2) | 1;
        MGSetGsZBUF(gsZbufReg);
        int i = 0;
        for (;;)
        {
            if (i >= 5)
            {
                MGSetGsALPHA(0);
                MGSetGsZBUF(0);
                return;
            }
            loopTurned();
            if (self->puffActive[i] == 1 && self->puffFrame[i] >= 0)
            {
                int n = i;
                if (i >= 3)
                    n = 3;
                int x = uvTable[n].col << 6;
                int y = uvTable[n].row << 6;
                direction->x = pos->x - self->puffPos[i].x;
                direction->y = 0.0f;
                direction->z = pos->z - self->puffPos[i].z;
                sceVu0Normalize(direction, direction);
                Float f = Float(i);
                direction->x *= 2.0f * Float(self->puffPhase[i]) + 5.0f * f;
                direction->z *= 5.0f * f + 2.0f * Float(self->puffPhase[i]);
                *pos2 = {direction->x + self->puffPos[i].x, direction->y + self->puffPos[i].y, direction->z + self->puffPos[i].z, 1.0f};
                Float f2 = self->puffSize[i] * self->scale;
                if (MGRotTransPers3DSprite(intVector, intVector2, pos2, f2, f2 / 2.0f, 0) == 1)
                {
                    *intVector3 = {intVector2->x, intVector->y, intVector->z};
                    intVector3.as<IntVector4>()->w = intVector.as<IntVector4>()->w;
                    *intVector4 = {intVector->x, intVector2->y, intVector2->z};
                    intVector4.as<IntVector4>()->w = intVector2.as<IntVector4>()->w;
                    *intRect = {x, y, 64, 64};
                    Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, 0x29ceb8 /* "bomb_ex" */, -1);
                    set3DSprite2(0, texture, intRect, intVector, intVector3, intVector4, intVector2, fptoui(self->puffAlpha[i]));
                }
            }
            i++;
        }
    }

    // CItemBombEffect::Step(): a leaf (no calls).
    DC_FUNCTION(0x1d5eb0, "Step__15CItemBombEffectFv", void, CItemBombEffect_Step, (Pointer<CItemBombEffect> self))
    {
        for (int i = 0; turn(i < 5); i++)
        {
            if (self->puffActive[i] == 1)
            {
                switch (self->puffPhase[i])
                {
                case 0:
                    self->puffFrame[i]++;
                    self->puffSize[i] += 2.0f;
                    self->puffAlpha[i] += 8.0f;
                    if (self->puffFrame[i] >= 3)
                    {
                        self->puffFrame[i] = 0;
                        self->puffPhase[i]++;
                    }
                    break;
                case 1:
                    self->puffFrame[i]++;
                    self->puffSize[i] += 1.0f;
                    self->puffAlpha[i] += 8.0f;
                    if (self->puffFrame[i] >= 4)
                    {
                        self->puffFrame[i] = 0;
                        self->puffPhase[i]++;
                    }
                    break;
                case 2:
                    self->puffFrame[i]++;
                    self->puffSize[i] += 0.3f;
                    self->puffAlpha[i] -= 3.0f;
                    if (self->puffFrame[i] >= 20)
                    {
                        self->puffFrame[i] = 0;
                        self->puffPhase[i]++;
                    }
                    break;
                case 3:
                    self->puffFrame[i]++;
                    self->puffSize[i] += 0.1f;
                    self->puffAlpha[i] -= 2.0f;
                    if (self->puffFrame[i] >= 40)
                        self->puffActive[i] = 0;
                    break;
                }
            }
        }
    }

    // CItemBombEffect::SetBomb(float *, float): it calls sceVu0CopyVector.
    DC_FUNCTION(0x1d60a0, "SetBomb__15CItemBombEffectFPff", void, CItemBombEffect_SetBomb, (Pointer<CItemBombEffect> self, Pointer<Float> pos, Float scale))
    {
        int i = 0;
        for (;;)
        {
            if (i >= 5)
            {
                self->scale = scale;
                self->puffPhase[0] = 2;
                self->puffPhase[1] = 1;
                return;
            }
            loopTurned();
            sceVu0CopyVector(AddressOf(self, puffPos[i]), pos);
            self->puffPhase[i] = 0;
            self->puffFrame[i] = 0 - i * 3;
            self->puffAlpha[i] = 128.0f;
            self->puffSize[i] = 20.0f;
            self->puffActive[i] = 1;
            i++;
        }
    }

    // CItemBombEffect::CheckBomb(): a leaf (no calls).
    DC_FUNCTION(0x1d6160, "CheckBomb__15CItemBombEffectFv", int, CItemBombEffect_CheckBomb, (Pointer<CItemBombEffect> self))
    {
        for (int i = 0; turn(i < 5); i++)
        {
            if (self->puffActive[i])
                return 1;
        }
        return 0;
    }

    // CItemBombEffect::Initialize(): a leaf (no calls).
    DC_FUNCTION(0x1d61b0, "Initialize__15CItemBombEffectFv", void, CItemBombEffect_Initialize, (Pointer<CItemBombEffect> self))
    {
        for (int i = 0; turn(i < 5); i++)
            self->puffActive[i] = 0;
    }

    // CShockWave::Draw(CCamera *): it calls CCamera::GetPos, sceVu0Normalize, sceVu0CopyVector, MGRotTransPers,
    // MGSetGsALPHA, MGSetGsZBUF, CTextureManager::GetTexture, fptoui and others.
    DC_FUNCTION(0x1d61e0, "Draw__10CShockWaveFP7CCamera", void, CShockWave_Draw, (Pointer<CShockWave> self, Pointer<CCamera> camera2))
    {
        Frame<0xf0> frame;
        Pointer<FVector> vector(frame + 0x30);
        Pointer<FVector> vector2(frame + 0x40);
        Pointer<FVector> vector3(frame + 0x50);
        Pointer<FVector> vector4(frame + 0x60);
        Pointer<int> intVector(frame + 0x70);
        Pointer<int> intVector2(frame + 0x80);
        Pointer<int> intVector3(frame + 0x90);
        Pointer<int> intVector4(frame + 0xa0);
        Pointer<FVector> pos(frame + 0xb0);
        Pointer<FVector> direction(frame + 0xc0);
        Pointer<IntRect> intRect(frame + 0xd0);
        Pointer<GsAlphaFields> gsAlphaFields(frame + 0xe0);
        Pointer<GsZbufFields> gsZbufFields(frame + 0xe8);
        Pointer<uint8_t> gsZbufReg(frame + 0xe8);
        if (!self->active)
            return;
        CCamera_GetPos(camera2, pos);
        direction->x = pos->x - self->posX;
        direction->y = 0.0f;
        direction->z = pos->z - self->posZ;
        sceVu0Normalize(direction, direction);
        direction->x *= 10.0f;
        direction->z *= 10.0f;
        sceVu0CopyVector(vector, self);
        vector->x -= self->size;
        vector->z -= self->size;
        sceVu0CopyVector(vector2, self);
        vector2->x += self->size;
        vector2->z -= self->size;
        sceVu0CopyVector(vector3, self);
        vector3->x -= self->size;
        vector3->z += self->size;
        sceVu0CopyVector(vector4, self);
        vector4->x += self->size;
        vector4->z += self->size;
        if (!MGRotTransPers(intVector, vector, 0))
            return;
        if (!MGRotTransPers(intVector2, vector2, 0))
            return;
        if (!MGRotTransPers(intVector3, vector3, 0))
            return;
        if (!MGRotTransPers(intVector4, vector4, 0))
            return;
        gsAlphaFields.as<GsAlphaReg>()->value = *mgAlpha;
        gsAlphaFields->blend &= -4;
        gsAlphaFields->blend = (gsAlphaFields->blend & -13) | 8;
        gsAlphaFields->blend &= -49;
        gsAlphaFields->blend = (gsAlphaFields->blend & -193) | 64;
        MGSetGsALPHA(gsAlphaFields);
        gsZbufFields.as<GsZbufReg>()->value = *mgZBuffer;
        gsZbufFields->mask = (gsZbufFields->mask & -2) | 1;
        MGSetGsZBUF(gsZbufReg);
        *intRect = {128, 0, 64, 64};
        Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, 0x29ceb8 /* "bomb_ex" */, -1);
        set3DSprite2(0, texture, intRect, intVector, intVector2, intVector3, intVector4, fptoui(self->alpha));
        MGSetGsALPHA(0);
        MGSetGsZBUF(0);
    }
}
