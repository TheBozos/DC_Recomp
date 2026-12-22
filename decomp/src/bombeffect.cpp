// The items' bombs: SetBombEffect sets one of the three bomb effects off, its blast's collision and, for a big one,
// its light. The effects' and the light's pointers (set by the dungeon's GameInit) left guest RAM for the native
// world (world.h: dunBombEffects, dunBombLight).
#include "dc/decomp/functions.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"
#include "dc/decomp/world.h"

#include "bozo/recomp.h"

#include <cstdint>
#include <initializer_list>

namespace dc::game
{
    using namespace decomp;

    namespace
    {
        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
    }

    // int SetBombEffect(float *pos, int a, int b, float scale): the first of the three bomb effects free
    // (dunBombEffects, 0xC0 bytes each: CItemBombEffect::CheckBomb) set off at pos (SetBomb with the scale), sound
    // 0x6C, the blast's collision set in the floor's collision data (dunCollision: CCollisionData::Set(pos, b, 45 *
    // scale, a, 3), radius 20 * scale; its entry's + 0x70 and + 0x74 10); above scale 1 the light (dunBombLight) at
    // pos, its + 0xC 1.0, range 30 * scale twice, 15 * scale, on. The collision's index, -1 with none free or none set.
    DC_FUNCTION(0x1d5940, "SetBombEffect__FPfiif", int, SetBombEffect, (int pos, int a, int b, Float scale))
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
        int fptosi2 = fptosi(45.0f * scale);
        int set = CCollisionData_Set(w.dunCollision, pos, b, fptosi2, 20.0f * scale, 0.0f, a, 3, 0, 0);
        if (set != -1)
        {
            Pointer<CCollisionData> dunCollision(w.dunCollision);
            int lastSet = dunCollision->lastSet;
            Pointer<CollisionEntry>(lastSet * 160 + dunCollision.address)->hitTimer = 10;
            int lastSet2 = dunCollision->lastSet;
            Pointer<CollisionEntry>(lastSet2 * 160 + dunCollision.address)->hitInterval = 10;
        }
        if (scale <= 1.0f)
            return set;
        Pointer<CShockWave> dunBombLight(w.dunBombLight);
        sceVu0CopyVector(dunBombLight.address, pos);
        dunBombLight->posW = 0x3f800000;
        Float f = 30.0f * scale;
        dunBombLight->sizeGrowth = f.bits;
        dunBombLight->baseSize = f.bits;
        dunBombLight->size = 0;
        dunBombLight->duration = (15.0f * scale).bits;
        dunBombLight->phase = 0;
        dunBombLight->alpha = 0;
        dunBombLight->active = 1;
        return set;
    }

    // CItemBombEffect::Draw(CCamera *): it calls CCamera::GetPos, MGSetGsALPHA, MGSetGsZBUF, sceVu0Normalize,
    // MGRotTransPers3DSprite, CTextureManager::GetTexture, fptoui, set3DSprite.
    DC_FUNCTION(0x1d5b30, "Draw__15CItemBombEffectFP7CCamera", void, CItemBombEffect_Draw, (Pointer<CItemBombEffect> self, int a1))
    {
        Frame<0x130> frame;
        CCamera_GetPos(a1, frame + 0xa0);
        Pointer<GsAlphaReg> gsAlphaReg(frame + 0x120);
        gsAlphaReg->value = *Pointer<uint64_t>(0x2a23e8);
        Pointer<GsAlphaFields>(frame + 0x120)->blend &= -4;
        Pointer<GsAlphaFields>(frame + 0x120)->blend = (Pointer<GsAlphaFields>(frame + 0x120)->blend & -13) | 8;
        Pointer<GsAlphaFields>(frame + 0x120)->blend &= -49;
        Pointer<GsAlphaFields>(frame + 0x120)->blend = (Pointer<GsAlphaFields>(frame + 0x120)->blend & -193) | 64;
        MGSetGsALPHA(gsAlphaReg);
        Pointer<GsZbufReg> gsZbufReg(frame + 0x128);
        gsZbufReg->value = *Pointer<uint64_t>(0x2a23e0);
        Member(GsZbufFields, mask, frame + 0x12c) = (Member(GsZbufFields, mask, frame + 0x12c) & -2) | 1;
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
            int n = i << 2;
            Pointer<CItemBombEffect> itemBombEffect(n + self.address);
            if (itemBombEffect->puffActive[0] == 1 && int(itemBombEffect->puffFrame[0]) >= 0)
            {
                int n2 = i;
                if (i >= 3)
                    n2 = 3;
                int n3 = n2 << 3;
                int n4 = Pointer<BombPuffCell>(n3 + 0x27eb10)->col << 6;
                int n5 = Member(BombPuffCell, row, uint32_t(n3 + 0x27eb14)) << 6;
                Pointer<FVector> fVector(self.address + (i << 4));
                Pointer<FVector>(frame + 0xb0)->x = (asFloat(Pointer<FVector>(frame + 0xa0)->x) - asFloat(fVector->x)).bits;
                Member(FVector, y, frame + 0xb4) = 0;
                int n6 = frame + 0xb8;
                Member(FVector, z, uint32_t(n6)) = (asFloat(Member(FVector, z, frame + 0xa8)) - asFloat(fVector->z)).bits;
                int n7 = frame + 0xb0;
                sceVu0Normalize(n7, n7);
                Pointer<CItemBombEffect> itemBombEffect2(n + self.address);
                Float f = Float(i);
                Pointer<FVector>(frame + 0xb0)->x = (asFloat(Pointer<FVector>(frame + 0xb0)->x) * (2.0f * Float(int(itemBombEffect2->puffPhase[0])) + 5.0f * f)).bits;
                Member(FVector, z, uint32_t(n6)) = (asFloat(Member(FVector, z, uint32_t(n6))) * (5.0f * f + 2.0f * Float(int(itemBombEffect2->puffPhase[0])))).bits;
                Pointer<FVector>(frame + 0xc0)->x = (asFloat(Pointer<FVector>(frame + 0xb0)->x) + asFloat(fVector->x)).bits;
                Member(FVector, y, frame + 0xc4) = (asFloat(Member(FVector, y, frame + 0xb4)) + asFloat(fVector->y)).bits;
                Member(FVector, z, frame + 0xc8) = (asFloat(Member(FVector, z, uint32_t(n6))) + asFloat(fVector->z)).bits;
                Member(FVector, w, frame + 0xcc) = Float(1.0f).bits;
                Float f2 = asFloat(itemBombEffect2->puffSize[0]) * asFloat(self->scale);
                if (MGRotTransPers3DSprite(frame + 0xd0, frame + 0xe0, frame + 0xc0, f2, f2 / 2.0f, 0) == 1)
                {
                    Pointer<IntVector>(frame + 0xf0)->x = Pointer<IntVector>(frame + 0xe0)->x;
                    Member(IntVector, y, frame + 0xf4) = Member(IntVector, y, frame + 0xd4);
                    Member(IntVector, z, frame + 0xf8) = Member(IntVector, z, frame + 0xd8);
                    Member(IntVector4, w, frame + 0xfc) = Member(IntVector4, w, frame + 0xdc);
                    Pointer<IntVector>(frame + 0x100)->x = Pointer<IntVector>(frame + 0xd0)->x;
                    Member(IntVector, y, frame + 0x104) = Member(IntVector, y, frame + 0xe4);
                    Member(IntVector, z, frame + 0x108) = Member(IntVector, z, frame + 0xe8);
                    Member(IntVector4, w, frame + 0x10c) = Member(IntVector4, w, frame + 0xec);
                    Pointer<IntRect>(frame + 0x110)->x = n4;
                    Member(IntRect, y, frame + 0x114) = n5;
                    Member(IntRect, w, frame + 0x118) = Float(Float::raw(0x40)).bits;
                    Member(IntRect, h, frame + 0x11c) = Float(Float::raw(0x40)).bits;
                    int texture2 = CTextureManager_GetTexture2(0x1c75870, 0x29ceb8, -1);
                    set3DSprite2(0, texture2, frame + 0x110, frame + 0xd0, frame + 0xf0, frame + 0x100, frame + 0xe0, fptoui(asFloat(Pointer<CItemBombEffect>(n + self.address)->puffAlpha[0])));
                }
            }
            i++;
        }
    }

    // CItemBombEffect::Step(): a leaf (no calls).
    DC_FUNCTION(0x1d5eb0, "Step__15CItemBombEffectFv", void, CItemBombEffect_Step, (int self))
    {
        int i = 0;
        for (;;)
        {
            if (i >= 5)
                return;
            loopTurned();
            Pointer<CItemBombEffect> itemBombEffect((i << 2) + self);
            int n = itemBombEffect.address + 160;
            if (itemBombEffect->puffActive[0] == 1)
            {
                int n2 = itemBombEffect.address + 80;
                int puffPhase = itemBombEffect->puffPhase[0];
                if (puffPhase == 3)
                {
                    itemBombEffect->puffFrame[0]++;
                    itemBombEffect->puffSize[0] = (asFloat(itemBombEffect->puffSize[0]) + asFloat(*Pointer<uint32_t>(0x2a1870))).bits;
                    itemBombEffect->puffAlpha[0] = (asFloat(itemBombEffect->puffAlpha[0]) - 2.0f).bits;
                    if (int(itemBombEffect->puffFrame[0]) >= 40)
                        Element(CItemBombEffect, puffActive, uint32_t(n)) = 0;
                }
                else if (puffPhase == 2)
                {
                    int n3 = itemBombEffect.address + 100;
                    itemBombEffect->puffFrame[0]++;
                    itemBombEffect->puffSize[0] = (asFloat(itemBombEffect->puffSize[0]) + asFloat(*Pointer<uint32_t>(0x2a1a80))).bits;
                    itemBombEffect->puffAlpha[0] = (asFloat(itemBombEffect->puffAlpha[0]) - 3.0f).bits;
                    if (int(itemBombEffect->puffFrame[0]) >= 20)
                    {
                        Element(CItemBombEffect, puffFrame, uint32_t(n3)) = 0;
                        Element(CItemBombEffect, puffPhase, uint32_t(n2))++;
                    }
                }
                else if (puffPhase != 1)
                {
                    if (!puffPhase)
                    {
                        int n4 = itemBombEffect.address + 100;
                        itemBombEffect->puffFrame[0]++;
                        itemBombEffect->puffSize[0] = (asFloat(itemBombEffect->puffSize[0]) + 2.0f).bits;
                        itemBombEffect->puffAlpha[0] = (asFloat(itemBombEffect->puffAlpha[0]) + 8.0f).bits;
                        if (int(itemBombEffect->puffFrame[0]) >= 3)
                        {
                            Element(CItemBombEffect, puffFrame, uint32_t(n4)) = 0;
                            Element(CItemBombEffect, puffPhase, uint32_t(n2))++;
                        }
                    }
                }
                else
                {
                    int n5 = itemBombEffect.address + 100;
                    itemBombEffect->puffFrame[0]++;
                    itemBombEffect->puffSize[0] = (asFloat(itemBombEffect->puffSize[0]) + 1.0f).bits;
                    itemBombEffect->puffAlpha[0] = (asFloat(itemBombEffect->puffAlpha[0]) + 8.0f).bits;
                    if (int(itemBombEffect->puffFrame[0]) >= 4)
                    {
                        Element(CItemBombEffect, puffFrame, uint32_t(n5)) = 0;
                        Element(CItemBombEffect, puffPhase, uint32_t(n2))++;
                    }
                }
            }
            i++;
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
                self->scale = a2.bits;
                self->puffPhase[0] = 2;
                self->puffPhase[1] = 1;
                return;
            }
            loopTurned();
            sceVu0CopyVector(self.address + (i << 4), a1);
            Pointer<CItemBombEffect> itemBombEffect((i << 2) + self.address);
            itemBombEffect->puffPhase[0] = 0;
            itemBombEffect->puffFrame[0] = 0 - i * 3;
            itemBombEffect->puffAlpha[0] = Float(128.0f).bits;
            itemBombEffect->puffSize[0] = Float(20.0f).bits;
            itemBombEffect->puffActive[0] = 1;
            i++;
        }
    }

    // CItemBombEffect::CheckBomb(): a leaf (no calls).
    DC_FUNCTION(0x1d6160, "CheckBomb__15CItemBombEffectFv", int, CItemBombEffect_CheckBomb, (Pointer<CItemBombEffect> self))
    {
        int i = 0;
        for (;;)
        {
            if (i >= 5)
                return 0;
            loopTurned();
            if (self->puffActive[i])
                return 1;
            i++;
        }
    }

    // CItemBombEffect::Initialize(): a leaf (no calls).
    DC_FUNCTION(0x1d61b0, "Initialize__15CItemBombEffectFv", void, CItemBombEffect_Initialize, (Pointer<CItemBombEffect> self))
    {
        int i = 0;
        for (;;)
        {
            if (i >= 5)
                return;
            loopTurned();
            self->puffActive[i] = 0;
            i++;
        }
    }

    // CShockWave::Draw(CCamera *): it calls CCamera::GetPos, sceVu0Normalize, sceVu0CopyVector, MGRotTransPers,
    // MGSetGsALPHA, MGSetGsZBUF, CTextureManager::GetTexture, fptoui and others.
    DC_FUNCTION(0x1d61e0, "Draw__10CShockWaveFP7CCamera", void, CShockWave_Draw, (Pointer<CShockWave> self, int a1))
    {
        Frame<0xf0> frame;
        if (!self->active)
            return;
        CCamera_GetPos(a1, frame + 0xb0);
        Pointer<FVector>(frame + 0xc0)->x = (asFloat(Pointer<FVector>(frame + 0xb0)->x) - asFloat(self->posX)).bits;
        Member(FVector, y, frame + 0xc4) = 0;
        int n = frame + 0xc8;
        Member(FVector, z, uint32_t(n)) = (asFloat(Member(FVector, z, frame + 0xb8)) - asFloat(self->posZ)).bits;
        int n2 = frame + 0xc0;
        sceVu0Normalize(n2, n2);
        Pointer<FVector>(frame + 0xc0)->x = (asFloat(Pointer<FVector>(frame + 0xc0)->x) * 10.0f).bits;
        Member(FVector, z, uint32_t(n)) = (asFloat(Member(FVector, z, uint32_t(n))) * 10.0f).bits;
        sceVu0CopyVector(frame + 0x30, self.address);
        Pointer<FVector>(frame + 0x30)->x = (asFloat(Pointer<FVector>(frame + 0x30)->x) - asFloat(self->size)).bits;
        Member(FVector, z, frame + 0x38) = (asFloat(Member(FVector, z, frame + 0x38)) - asFloat(self->size)).bits;
        sceVu0CopyVector(frame + 0x40, self.address);
        Pointer<FVector>(frame + 0x40)->x = (asFloat(Pointer<FVector>(frame + 0x40)->x) + asFloat(self->size)).bits;
        Member(FVector, z, frame + 0x48) = (asFloat(Member(FVector, z, frame + 0x48)) - asFloat(self->size)).bits;
        sceVu0CopyVector(frame + 0x50, self.address);
        Pointer<FVector>(frame + 0x50)->x = (asFloat(Pointer<FVector>(frame + 0x50)->x) - asFloat(self->size)).bits;
        Member(FVector, z, frame + 0x58) = (asFloat(Member(FVector, z, frame + 0x58)) + asFloat(self->size)).bits;
        sceVu0CopyVector(frame + 0x60, self.address);
        Pointer<FVector>(frame + 0x60)->x = (asFloat(Pointer<FVector>(frame + 0x60)->x) + asFloat(self->size)).bits;
        Member(FVector, z, frame + 0x68) = (asFloat(Member(FVector, z, frame + 0x68)) + asFloat(self->size)).bits;
        if (!MGRotTransPers(frame + 0x70, frame + 0x30, 0))
            return;
        if (!MGRotTransPers(frame + 0x80, frame + 0x40, 0))
            return;
        if (!MGRotTransPers(frame + 0x90, frame + 0x50, 0))
            return;
        if (!MGRotTransPers(frame + 0xa0, frame + 0x60, 0))
            return;
        Pointer<GsAlphaReg> gsAlphaReg(frame + 0xe0);
        gsAlphaReg->value = *Pointer<uint64_t>(0x2a23e8);
        Pointer<GsAlphaFields>(frame + 0xe0)->blend &= -4;
        Pointer<GsAlphaFields>(frame + 0xe0)->blend = (Pointer<GsAlphaFields>(frame + 0xe0)->blend & -13) | 8;
        Pointer<GsAlphaFields>(frame + 0xe0)->blend &= -49;
        Pointer<GsAlphaFields>(frame + 0xe0)->blend = (Pointer<GsAlphaFields>(frame + 0xe0)->blend & -193) | 64;
        MGSetGsALPHA(gsAlphaReg);
        Pointer<GsZbufReg> gsZbufReg(frame + 0xe8);
        gsZbufReg->value = *Pointer<uint64_t>(0x2a23e0);
        Member(GsZbufFields, mask, frame + 0xec) = (Member(GsZbufFields, mask, frame + 0xec) & -2) | 1;
        MGSetGsZBUF(gsZbufReg);
        Pointer<IntRect>(frame + 0xd0)->x = Float(Float::raw(0x80)).bits;
        Member(IntRect, y, frame + 0xd4) = 0;
        Member(IntRect, w, frame + 0xd8) = Float(Float::raw(0x40)).bits;
        Member(IntRect, h, frame + 0xdc) = Float(Float::raw(0x40)).bits;
        int texture2 = CTextureManager_GetTexture2(0x1c75870, 0x29ceb8, -1);
        set3DSprite2(0, texture2, frame + 0xd0, frame + 0x70, frame + 0x80, frame + 0x90, frame + 0xa0, fptoui(asFloat(self->alpha)));
        MGSetGsALPHA(0);
        MGSetGsZBUF(0);
    }
}
