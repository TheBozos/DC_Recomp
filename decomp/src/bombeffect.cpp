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
    DC_FUNCTION(0x1d5940, "SetBombEffect__FPfiif", int, SetBombEffect, (int pos3, int a2, int b, Float scale))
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
        CItemBombEffect_SetBomb(w.dunBombEffects + n, pos3, scale);
        SndSePlay(108, -1, 0);
        int fptosi2 = fptosi(45.0f * scale);
        int set = CCollisionData_Set(w.dunCollision, pos3, b, fptosi2, 20.0f * scale, 0.0f, a2, 3, 0, 0);
        if (set != -1)
        {
            Pointer<CCollisionData> dunCollision = w.dunCollision;
            dunCollision->entries[dunCollision->lastSet].hitTimer = 10;
            dunCollision->entries[dunCollision->lastSet].hitInterval = 10;
        }
        if (scale <= 1.0f)
            return set;
        Pointer<CShockWave> dunBombLight = w.dunBombLight;
        sceVu0CopyVector(dunBombLight.address, pos3);
        dunBombLight->posW = 1.0f;
        Float f2 = 30.0f * scale;
        dunBombLight->sizeGrowth = f2;
        dunBombLight->baseSize = f2;
        dunBombLight->size = 0.0f;
        dunBombLight->duration = 15.0f * scale;
        dunBombLight->phase = 0.0f;
        dunBombLight->alpha = 0.0f;
        dunBombLight->active = 1;
        return set;
    }

    // CItemBombEffect::Draw(CCamera *): it calls CCamera::GetPos, MGSetGsALPHA, MGSetGsZBUF, sceVu0Normalize,
    // MGRotTransPers3DSprite, CTextureManager::GetTexture, fptoui, set3DSprite.
    DC_FUNCTION(0x1d5b30, "Draw__15CItemBombEffectFP7CCamera", void, CItemBombEffect_Draw, (Pointer<CItemBombEffect> self, int a1))
    {
        Frame<0x130> frame;
        Pointer<FVector> vector(frame + 0xa0);
        Pointer<FVector> vector2(frame + 0xb0);
        Pointer<FVector> vector3(frame + 0xc0);
        Pointer<IntVector> intVector(frame + 0xd0);
        Pointer<IntVector> intVector2(frame + 0xe0);
        Pointer<IntVector> intVector3(frame + 0xf0);
        Pointer<IntVector> intVector4(frame + 0x100);
        Pointer<IntRect> intRect(frame + 0x110);
        Pointer<GsAlphaFields> gsAlphaFields(frame + 0x120);
        Pointer<GsZbufFields> gsZbufFields(frame + 0x128);
        CCamera_GetPos(a1, vector);
        Pointer<GsAlphaReg>(gsAlphaFields.address)->value = *mgAlpha;
        gsAlphaFields->blend &= -4;
        gsAlphaFields->blend = (gsAlphaFields->blend & -13) | 8;
        gsAlphaFields->blend &= -49;
        gsAlphaFields->blend = (gsAlphaFields->blend & -193) | 64;
        MGSetGsALPHA(gsAlphaFields);
        Pointer<GsZbufReg>(gsZbufFields.address)->value = *mgZBuffer;
        gsZbufFields->mask = (gsZbufFields->mask & -2) | 1;
        MGSetGsZBUF(gsZbufFields);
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
                int n2 = uvTable[n].col << 6;
                int n3 = uvTable[n].row << 6;
                vector2->x = vector->x - self->puffPos[i].x;
                vector2->y = 0.0f;
                vector2->z = vector->z - self->puffPos[i].z;
                sceVu0Normalize(vector2.address, vector2.address);
                Float f2 = Float(i);
                vector2->x *= 2.0f * Float(self->puffPhase[i]) + 5.0f * f2;
                vector2->z *= 5.0f * f2 + 2.0f * Float(self->puffPhase[i]);
                vector3->x = vector2->x + self->puffPos[i].x;
                vector3->y = vector2->y + self->puffPos[i].y;
                vector3->z = vector2->z + self->puffPos[i].z;
                vector3->w = 1.0f;
                Float f3 = self->puffSize[i] * self->scale;
                if (MGRotTransPers3DSprite(intVector, intVector2, vector3, f3, f3 / 2.0f, 0) == 1)
                {
                    intVector3->x = intVector2->x;
                    intVector3->y = intVector->y;
                    intVector3->z = intVector->z;
                    Pointer<IntVector4>(intVector3.address)->w = Pointer<IntVector4>(intVector.address)->w;
                    intVector4->x = intVector->x;
                    intVector4->y = intVector2->y;
                    intVector4->z = intVector2->z;
                    Pointer<IntVector4>(intVector4.address)->w = Pointer<IntVector4>(intVector2.address)->w;
                    intRect->x = n2;
                    intRect->y = n3;
                    intRect->w = 64;
                    intRect->h = 64;
                    int texture2 = CTextureManager_GetTexture2(TexManager, 0x29ceb8 /* "bomb_ex" */, -1);
                    set3DSprite2(0, texture2, intRect, intVector, intVector3, intVector4, intVector2, fptoui(self->puffAlpha[i]));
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
                int puffPhase = self->puffPhase[i];
                if (puffPhase == 3)
                {
                    self->puffFrame[i]++;
                    self->puffSize[i] += 0.1f;
                    self->puffAlpha[i] -= 2.0f;
                    if (self->puffFrame[i] >= 40)
                        self->puffActive[i] = 0;
                }
                else if (puffPhase == 2)
                {
                    self->puffFrame[i]++;
                    self->puffSize[i] += 0.3f;
                    self->puffAlpha[i] -= 3.0f;
                    if (self->puffFrame[i] >= 20)
                    {
                        self->puffFrame[i] = 0;
                        self->puffPhase[i]++;
                    }
                }
                else if (puffPhase != 1)
                {
                    if (!puffPhase)
                    {
                        self->puffFrame[i]++;
                        self->puffSize[i] += 2.0f;
                        self->puffAlpha[i] += 8.0f;
                        if (self->puffFrame[i] >= 3)
                        {
                            self->puffFrame[i] = 0;
                            self->puffPhase[i]++;
                        }
                    }
                }
                else
                {
                    self->puffFrame[i]++;
                    self->puffSize[i] += 1.0f;
                    self->puffAlpha[i] += 8.0f;
                    if (self->puffFrame[i] >= 4)
                    {
                        self->puffFrame[i] = 0;
                        self->puffPhase[i]++;
                    }
                }
            }
        }
    }

    // CItemBombEffect::SetBomb(float *, float): it calls sceVu0CopyVector.
    DC_FUNCTION(0x1d60a0, "SetBomb__15CItemBombEffectFPff", void, CItemBombEffect_SetBomb, (Pointer<CItemBombEffect> self, int a1, Float a2))
    {
        int i = 0;
        for (;;)
        {
            if (i >= 5)
            {
                self->scale = a2;
                self->puffPhase[0] = 2;
                self->puffPhase[1] = 1;
                return;
            }
            loopTurned();
            sceVu0CopyVector(int(AddressOf(self, puffPos[i]).address), a1);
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
    DC_FUNCTION(0x1d61e0, "Draw__10CShockWaveFP7CCamera", void, CShockWave_Draw, (Pointer<CShockWave> self, int a1))
    {
        Frame<0xf0> frame;
        Pointer<FVector> vector(frame + 0x30);
        Pointer<FVector> vector2(frame + 0x40);
        Pointer<FVector> vector3(frame + 0x50);
        Pointer<FVector> vector4(frame + 0x60);
        Pointer<FVector> vector5(frame + 0xb0);
        Pointer<FVector> vector6(frame + 0xc0);
        Pointer<IntRect> intRect(frame + 0xd0);
        Pointer<GsAlphaFields> gsAlphaFields(frame + 0xe0);
        Pointer<GsZbufFields> gsZbufFields(frame + 0xe8);
        if (!self->active)
            return;
        CCamera_GetPos(a1, vector5);
        vector6->x = vector5->x - self->posX;
        vector6->y = 0.0f;
        vector6->z = vector5->z - self->posZ;
        sceVu0Normalize(vector6.address, vector6.address);
        vector6->x *= 10.0f;
        vector6->z *= 10.0f;
        sceVu0CopyVector(vector.address, self.address);
        vector->x -= self->size;
        vector->z -= self->size;
        sceVu0CopyVector(vector2.address, self.address);
        vector2->x += self->size;
        vector2->z -= self->size;
        sceVu0CopyVector(vector3.address, self.address);
        vector3->x -= self->size;
        vector3->z += self->size;
        sceVu0CopyVector(vector4.address, self.address);
        vector4->x += self->size;
        vector4->z += self->size;
        if (!MGRotTransPers(frame + 0x70, vector, 0))
            return;
        if (!MGRotTransPers(frame + 0x80, vector2, 0))
            return;
        if (!MGRotTransPers(frame + 0x90, vector3, 0))
            return;
        if (!MGRotTransPers(frame + 0xa0, vector4, 0))
            return;
        Pointer<GsAlphaReg>(gsAlphaFields.address)->value = *mgAlpha;
        gsAlphaFields->blend &= -4;
        gsAlphaFields->blend = (gsAlphaFields->blend & -13) | 8;
        gsAlphaFields->blend &= -49;
        gsAlphaFields->blend = (gsAlphaFields->blend & -193) | 64;
        MGSetGsALPHA(gsAlphaFields);
        Pointer<GsZbufReg>(gsZbufFields.address)->value = *mgZBuffer;
        gsZbufFields->mask = (gsZbufFields->mask & -2) | 1;
        MGSetGsZBUF(gsZbufFields);
        intRect->x = 128;
        intRect->y = 0;
        intRect->w = 64;
        intRect->h = 64;
        int texture2 = CTextureManager_GetTexture2(TexManager, 0x29ceb8 /* "bomb_ex" */, -1);
        set3DSprite2(0, texture2, intRect, frame + 0x70, frame + 0x80, frame + 0x90, frame + 0xa0, fptoui(self->alpha));
        MGSetGsALPHA(0);
        MGSetGsZBUF(0);
    }
}
