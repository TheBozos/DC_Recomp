// The marks a hit leaves in the dungeon: CHitMark (the flash where a blow lands), CHitPointMark (its sprite) and
// CHitValue (the damage number that rises and fades), each stepped a frame and drawn as 3D sprites.
#include "dc/decomp/ps2float.h"
#include "dc/decomp/functions.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"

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
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
    }

    // int CHitMark::Step(): the hit flash's frame (its size and fade).
    DC_FUNCTION(0x1b3490, "Step__8CHitMarkFv", void, CHitMark_Step, (Pointer<CHitMark> self))
    {
        Frame<0x30> frame;
        sceVu0CopyVector(frame + 0x20, self.address + 16);
        if (!self->sparkCount)
            return;
        int i = 0;
        for (;;)
        {
            if (i >= int(self->sparkCount))
            {
                self->spread = (asFloat(self->spread) - asFloat(*Pointer<uint32_t>(0x2a18f0))).bits;
                return;
            }
            loopTurned();
            int n = i << 2;
            Pointer<CHitMark> hitMark(n + self.address);
            int n2 = hitMark.address + 1492;
            if (hitMark->sparkOn[0])
            {
                int n3 = (i << 4) + self.address;
                Pointer<FVector>(n3 + 176)->x = (asFloat(Pointer<FVector>(n3 + 176)->x) + asFloat(Pointer<FVector>(n3 + 688)->x)).bits;
                int n4 = n3 + 692;
                Member(FVector, y, uint32_t(n3 + 180)) = (asFloat(Member(FVector, y, uint32_t(n3 + 180))) + asFloat(Member(FVector, y, uint32_t(n3 + 692)))).bits;
                Member(FVector, z, uint32_t(n3 + 184)) = (asFloat(Member(FVector, z, uint32_t(n3 + 184))) + asFloat(Member(FVector, z, uint32_t(n3 + 696)))).bits;
                Member(FVector, y, uint32_t(n3 + 692)) = (asFloat(Member(FVector, y, uint32_t(n3 + 692))) - asFloat(self->fallAccel)).bits;
                if (asFloat(Member(FVector, y, frame + 0x24)) + asFloat(Member(FVector, y, uint32_t(n3 + 180))) <= asFloat(self->floorY))
                    Member(FVector, y, uint32_t(n4)) = (asFloat(Member(FVector, y, uint32_t(n4))) * asFloat(*Pointer<uint32_t>(0x2a18ec))).bits;
                Pointer<CHitMark> hitMark2(n + self.address);
                Float f = asFloat(hitMark2->sparkLife[0]) - asFloat(self->fadeStep);
                hitMark2->sparkLife[0] = f.bits;
                if (f <= asFloat(*Pointer<uint32_t>(0x2a1870)))
                {
                    Element(CHitMark, sparkOn, uint32_t(n2)) = 0;
                    self->sparkCount--;
                }
            }
            i++;
        }
    }

    // void CHitPointMark::Draw(): the hit point's sprite drawn (set3DSprite, MGRotTransPers3DSprite).
    DC_FUNCTION(0x1b3610, "Draw__13CHitPointMarkFv", void, CHitPointMark_Draw, (Pointer<CHitPointMark> self))
    {
        Frame<0x70> frame;
        if (!self->shown)
            return;
        if (MGRotTransPers3DSprite(frame + 0x20, frame + 0x50, self, 5.0f, 2.5f, 0) != 1)
            return;
        if (self->blink != 1)
            return;
        Pointer<IntVector>(frame + 0x30)->x = Pointer<IntVector>(frame + 0x50)->x;
        Member(IntVector, y, frame + 0x34) = Member(IntVector, y, frame + 0x24);
        Member(IntVector, z, frame + 0x38) = Member(IntVector, z, frame + 0x28);
        Pointer<IntVector>(frame + 0x40)->x = Pointer<IntVector>(frame + 0x20)->x;
        Member(IntVector, y, frame + 0x44) = Member(IntVector, y, frame + 0x54);
        Member(IntVector, z, frame + 0x48) = Member(IntVector, z, frame + 0x58);
        Pointer<IntRect>(frame + 0x60)->x = 0;
        Member(IntRect, y, frame + 0x64) = Float(Float::raw(0x20)).bits;
        Member(IntRect, w, frame + 0x68) = Float(Float::raw(0x30)).bits;
        Member(IntRect, h, frame + 0x6c) = Float(Float::raw(0x30)).bits;
        set3DSprite2(0, CTextureManager_GetTexture2(0x1c75870, 0x29b6f8, -1), frame + 0x60, frame + 0x20, frame + 0x30, frame + 0x40, frame + 0x50, 128);
    }

    // int CHitValue::Step(): the damage number's frame (its rise, its fade).
    DC_FUNCTION(0x1b6850, "Step__9CHitValueFv", void, CHitValue_Step, (Pointer<CHitValue> self))
    {
        if (!self->active)
            return;
        if (self->digit0 == 0xfffffffe)
        {
            Float f = asFloat(self->digitRise0) + asFloat(*Pointer<uint32_t>(0x2a1da0));
            self->digitRise0 = f.bits;
            Float f2 = asFloat(*Pointer<uint32_t>(0x2a1c34));
            if (f >= f2)
            {
                self->digitRise0 = f2.bits;
                self->alphaStep = (asFloat(self->alphaStep) * asFloat(*Pointer<uint32_t>(0x2a1da4))).bits;
            }
        }
        else
        {
            for (int i = 0; turn(i < 5); i++)
            {
                int n = (i << 2) + self.address;
                if (*Pointer<uint32_t>(n + 40) != 0xffffffff)
                {
                    int n2 = n + 20;
                    Float f3 = asFloat(*Pointer<uint32_t>(n + 20)) + asFloat(*Pointer<uint32_t>(0x2a1c34)) / (20.0f + 5.0f * Float(i));
                    *Pointer<uint32_t>(n + 20) = f3.bits;
                    Float f4 = asFloat(*Pointer<uint32_t>(0x2a1c34));
                    if (f3 >= f4)
                    {
                        *Pointer<uint32_t>(n2) = f4.bits;
                        if (i == self->fadeDigit)
                        {
                            self->alphaStep = (asFloat(self->alphaStep) * asFloat(*Pointer<uint32_t>(0x2a1da4))).bits;
                            self->fadeDigit = -1;
                        }
                    }
                }
            }
        }
        Float alphaStep = asFloat(self->alphaStep);
        if (alphaStep > 0.0f)
        {
            Float f5 = asFloat(self->alpha) + alphaStep;
            self->alpha = f5.bits;
            if (f5 >= 128.0f)
                self->alpha = Float(128.0f).bits;
        }
        Float alphaStep2 = asFloat(self->alphaStep);
        if (alphaStep2 >= 0.0f)
            return;
        Float f6 = asFloat(self->alpha) + alphaStep2;
        self->alpha = f6.bits;
        if (f6 > 0.0f)
            return;
        self->alpha = 0;
        self->active = 0;
    }

    // CHealEffect::Step(): it calls sinf, rand, sceVu0UnitMatrix, sceVu0RotMatrixY, sceVu0ApplyMatrix,
    // sceVu0CopyVector, printf.
    DC_FUNCTION(0x1b2b00, "Step__11CHealEffectFv", void, CHealEffect_Step, (Pointer<CHealEffect> self))
    {
        Frame<0x110> frame;
        if (!self->active)
            return;
        *Pointer<Quad>(frame + 0x80) = *Pointer<Quad>(0x26b0c0);
        int i = 0;
        int i2 = 0;
        for (;;)
        {
            if (i2 >= 32)
                return;
            loopTurned();
            int n = i2 << 2;
            Pointer<CHealEffect> healEffect2(n + self.address);
            int n2 = healEffect2.address + 1040;
            Float phases = asFloat(healEffect2->phases[0]);
            if (phases < asFloat(*Pointer<uint32_t>(0x2a18a0)))
            {
                Float sinf2 = sinf(phases);
                Element(CHealEffect, phases, uint32_t(n2)) = (asFloat(Element(CHealEffect, phases, uint32_t(n2))) + asFloat(*Pointer<uint32_t>(0x2a1d8c))).bits;
                Float f = 128.0f * sinf2 - 32.0f;
                Pointer<CHealEffect> healEffect3(n + self.address);
                int n3 = healEffect3.address + 912;
                healEffect3->alphas[0] = f.bits;
                if (f <= 0.0f)
                    Element(CHealEffect, alphas, uint32_t(n3)) = 0;
                Pointer<CHealEffect> healEffect4(n + self.address);
                int n4 = healEffect4.address + 528;
                Float f2 = asFloat(healEffect4->angles[0]) + asFloat(healEffect4->spins[0]);
                healEffect4->angles[0] = f2.bits;
                if (f2 > asFloat(*Pointer<uint32_t>(0x2a18a0)))
                    Element(CHealEffect, angles, uint32_t(n4)) = (asFloat(Element(CHealEffect, angles, uint32_t(n4))) - asFloat(*Pointer<uint32_t>(0x2a1d70))).bits;
                Float angles = asFloat(Element(CHealEffect, angles, uint32_t(n4)));
                if (angles < asFloat(*Pointer<uint32_t>(0x2a1db8)))
                    Element(CHealEffect, angles, uint32_t(n4)) = (angles + asFloat(*Pointer<uint32_t>(0x2a1dbc))).bits;
                Pointer<FVector>(frame + 0x80)->x = 0;
                int rand2 = rand();
                int n5 = i2 << 4;
                Member(FVector, y, frame + 0x84) = (asFloat(Member(FVector, y, uint32_t(n5 + self.address + 20))) + asFloat(*Pointer<uint32_t>(0x2a1a80)) * Float(rand2) / 2.1474836e+09f).bits;
                Member(FVector, z, frame + 0x88) = (sinf2 * asFloat(Pointer<CHealEffect>(n + self.address)->radii[0])).bits;
                sceVu0UnitMatrix(frame + 0x90);
                sceVu0RotMatrixY(frame + 0xd0, frame + 0x90, asFloat(Element(CHealEffect, angles, uint32_t(n4))));
                int n6 = frame + 0x80;
                sceVu0ApplyMatrix(n6, frame + 0xd0, n6);
                sceVu0CopyVector(self.address + n5 + 16, frame + 0x80);
            }
            else
            {
                i++;
                if (i == 32)
                {
                    self->active = 0;
                    printf(int(0x29b6f0));
                }
            }
            i2++;
        }
    }

    // CHealEffect::Draw(): it calls CTextureManager::GetTexture, sceVu0CopyVector, fptosi, BtSet3DCellModel.
    DC_FUNCTION(0x1b2d50, "Draw__11CHealEffectFv", void, CHealEffect_Draw, (Pointer<CHealEffect> self))
    {
        Frame<0x70> frame;
        if (!self->active)
            return;
        *Pointer<Quad>(frame + 0x60) = *Pointer<Quad>(0x26b0d0);
        int texture2 = CTextureManager_GetTexture2(0x1c75870, 0x29b6f8, -1);
        sceVu0CopyVector(self.address, 0x1ea1d30);
        int i = 0;
        for (;;)
        {
            if (i >= 32)
                return;
            loopTurned();
            int n = i << 2;
            Pointer<CHealEffect> healEffect2(n + self.address);
            if (asFloat(healEffect2->phases[0]) < asFloat(*Pointer<uint32_t>(0x2a18a0)))
            {
                int n2 = (i << 4) + self.address;
                Pointer<FVector>(frame + 0x50)->x = (asFloat(self->posX) + asFloat(Pointer<FVector>(n2 + 16)->x)).bits;
                Member(FVector, y, frame + 0x54) = (asFloat(self->posY) + asFloat(Member(FVector, y, uint32_t(n2 + 20)))).bits;
                Member(FVector, z, frame + 0x58) = (asFloat(self->posZ) + asFloat(Member(FVector, z, uint32_t(n2 + 24)))).bits;
                int fptosi2 = fptosi(asFloat(healEffect2->alphas[0]));
                BtSet3DCellModel(frame + 0x50, texture2, asFloat(Pointer<CHealEffect>(n + self.address)->sizes[0]), 16, 0, 32, 32, fptosi2);
            }
            i++;
        }
    }

    // CHitMark::Set(float *, float *, int, float, float, float, float, int, float): it calls sceVu0Normalize, rand.
    DC_FUNCTION(0x1b2e90, "Set__8CHitMarkFPfPfiffffif", void, CHitMark_Set, (Pointer<CHitMark> self, int a1, Pointer<FVector> a2, int a3, Float a4, Float a5, Float a6, Float a7, int a8, Float a9))
    {
        callAt<void>(*Pointer<uint32_t>(self->vtable + 20), int(self.address), a1, int(a2.address), a3, a8, Float(a4), Float(a5), Float(a6), Float(a7), Float(a9));
        self->kind = a3;
        self->spread = a4.bits;
        self->fadeStep = a5.bits;
        self->fallAccel = a6.bits;
        self->speed = a7.bits;
        self->floorY = a9.bits;
        sceVu0Normalize(a2.address, a2.address);
        a2->x = (asFloat(a2->x) * asFloat(self->speed)).bits;
        a2->y = (asFloat(a2->y) * asFloat(self->speed)).bits;
        a2->z = (asFloat(a2->z) * asFloat(self->speed)).bits;
        int i = 0;
        for (;;)
        {
            if (i >= a8)
            {
                self->sparkCount = 32;
                return;
            }
            loopTurned();
            Float f = Float(rand()) / 2.1474836e+09f - 0.5f;
            int n = i << 4;
            Pointer<FVector>(n + self.address + 176)->x = f.bits;
            Member(FVector, y, uint32_t(n + self.address + 180)) = (Float(rand()) / 2.1474836e+09f - 0.5f).bits;
            Float f2 = Float(rand()) / 2.1474836e+09f - 0.5f;
            int n2 = n + self.address;
            Member(FVector, z, uint32_t(n2 + 184)) = f2.bits;
            Member(FVector, w, uint32_t(n2 + 188)) = Float(1.0f).bits;
            Float spread = asFloat(self->spread);
            Float f3 = spread * Float(rand());
            Pointer<FVector>(n + self.address + 688)->x = (asFloat(a2->x) + f3 / 2.1474836e+09f - spread / 2.0f).bits;
            Float spread2 = asFloat(self->spread);
            Float f4 = spread2 * Float(rand());
            Member(FVector, y, uint32_t(n + self.address + 692)) = (asFloat(a2->x) + f4 / 2.1474836e+09f - spread2 / 2.0f).bits;
            Float spread3 = asFloat(self->spread);
            Float f5 = spread3 * Float(rand());
            Member(FVector, z, uint32_t(n + self.address + 696)) = (asFloat(a2->x) + f5 / 2.1474836e+09f - spread3 / 2.0f).bits;
            int rand2 = rand();
            Pointer<CHitMark> hitMark((i << 2) + self.address);
            hitMark->sparkLife[0] = (asFloat(*Pointer<uint32_t>(0x2a1870)) + asFloat(*Pointer<uint32_t>(0x2a1af8)) * Float(rand2) / 2.1474836e+09f).bits;
            hitMark->sparkOn[0] = 1;
            i++;
        }
    }

    // CHitMark::Draw(): it calls sceVu0CopyVector, CTextureManager::GetTexture, MGRotTransPers3DSprite, set3DSprite.
    DC_FUNCTION(0x1b31a0, "Draw__8CHitMarkFv", void, CHitMark_Draw, (Pointer<CHitMark> self))
    {
        Frame<0xf0> frame;
        if (!self->sparkCount)
            return;
        sceVu0CopyVector(frame + 0x80, self.address + 16);
        int texture2 = CTextureManager_GetTexture2(0x1c75870, 0x29b6f8, -1);
        int i = 0;
        for (;;)
        {
            if (i >= int(self->sparkCount))
                return;
            loopTurned();
            Pointer<CHitMark> hitMark((i << 2) + self.address);
            if (hitMark->sparkOn[0])
            {
                int n = (i << 4) + self.address;
                Pointer<FVector>(frame + 0x90)->x = (asFloat(Pointer<FVector>(frame + 0x80)->x) + asFloat(Pointer<FVector>(n + 176)->x)).bits;
                Member(FVector, y, frame + 0x94) = (asFloat(Member(FVector, y, frame + 0x84)) + asFloat(Member(FVector, y, uint32_t(n + 180)))).bits;
                Member(FVector, z, frame + 0x98) = (asFloat(Member(FVector, z, frame + 0x88)) + asFloat(Member(FVector, z, uint32_t(n + 184)))).bits;
                Member(FVector, w, frame + 0x9c) = Float(1.0f).bits;
                Float sparkLife = asFloat(hitMark->sparkLife[0]);
                if (MGRotTransPers3DSprite(frame + 0x40, frame + 0x70, frame + 0x90, sparkLife, sparkLife / 2.0f, 0) == 1)
                {
                    Pointer<IntVector>(frame + 0x50)->x = Pointer<IntVector>(frame + 0x70)->x;
                    Member(IntVector, y, frame + 0x54) = Member(IntVector, y, frame + 0x44);
                    Member(IntVector, z, frame + 0x58) = Member(IntVector, z, frame + 0x48);
                    Pointer<IntVector>(frame + 0x60)->x = Pointer<IntVector>(frame + 0x40)->x;
                    Member(IntVector, y, frame + 0x64) = Member(IntVector, y, frame + 0x74);
                    Member(IntVector, z, frame + 0x68) = Member(IntVector, z, frame + 0x78);
                    int kind = self->kind;
                    if (kind != 4)
                    {
                        if (kind != 3)
                        {
                            if (kind != 2)
                            {
                                if (kind != 1)
                                {
                                    if (!kind)
                                    {
                                        Pointer<IntRect>(frame + 0xa0)->x = 0;
                                        Member(IntRect, y, frame + 0xa4) = 0;
                                        Member(IntRect, w, frame + 0xa8) = Float(Float::raw(0x10)).bits;
                                        Member(IntRect, h, frame + 0xac) = Float(Float::raw(0x10)).bits;
                                        set3DSprite2(0, texture2, frame + 0xa0, frame + 0x40, frame + 0x50, frame + 0x60, frame + 0x70, 128);
                                    }
                                }
                                else
                                {
                                    Pointer<IntRect>(frame + 0xb0)->x = Float(Float::raw(0x30)).bits;
                                    Member(IntRect, y, frame + 0xb4) = Float(Float::raw(0x10)).bits;
                                    Member(IntRect, w, frame + 0xb8) = Float(Float::raw(0x10)).bits;
                                    Member(IntRect, h, frame + 0xbc) = Float(Float::raw(0x10)).bits;
                                    set3DSprite2(0, texture2, frame + 0xb0, frame + 0x40, frame + 0x50, frame + 0x60, frame + 0x70, 128);
                                }
                            }
                            else
                            {
                                Pointer<IntRect>(frame + 0xc0)->x = Float(Float::raw(0x40)).bits;
                                Member(IntRect, y, frame + 0xc4) = 0;
                                Member(IntRect, w, frame + 0xc8) = Float(Float::raw(0x10)).bits;
                                Member(IntRect, h, frame + 0xcc) = Float(Float::raw(0x10)).bits;
                                set3DSprite2(0, texture2, frame + 0xc0, frame + 0x40, frame + 0x50, frame + 0x60, frame + 0x70, 128);
                            }
                        }
                        else
                        {
                            Pointer<IntRect>(frame + 0xd0)->x = Float(Float::raw(0x10)).bits;
                            Member(IntRect, y, frame + 0xd4) = 0;
                            Member(IntRect, w, frame + 0xd8) = Float(Float::raw(0x20)).bits;
                            Member(IntRect, h, frame + 0xdc) = Float(Float::raw(0x20)).bits;
                            set3DSprite2(0, texture2, frame + 0xd0, frame + 0x40, frame + 0x50, frame + 0x60, frame + 0x70, 64);
                        }
                    }
                    else
                    {
                        Pointer<IntRect>(frame + 0xe0)->x = Float(Float::raw(0x68)).bits;
                        Member(IntRect, y, frame + 0xe4) = Float(Float::raw(0x20)).bits;
                        Member(IntRect, w, frame + 0xe8) = Float(Float::raw(0x18)).bits;
                        Member(IntRect, h, frame + 0xec) = Float(Float::raw(0x18)).bits;
                        set3DSprite2(0, texture2, frame + 0xe0, frame + 0x40, frame + 0x50, frame + 0x60, frame + 0x70, 128);
                    }
                }
            }
            i++;
        }
    }

    // CHitMark::Initialize(): a leaf (no calls).
    DC_FUNCTION(0x1b35d0, "Initialize__8CHitMarkFv", void, CHitMark_Initialize, (Pointer<CHitMark> self))
    {
        int i = 0;
        for (;;)
        {
            if (i >= 32)
            {
                self->word5D0 = 32;
                self->sparkCount = 0;
                return;
            }
            loopTurned();
            self->sparkOn[i] = 0;
            i++;
        }
    }

    // GetWeaponElementAttr(int): a leaf (no calls).
    DC_FUNCTION(0x1b69f0, "GetWeaponElementAttr__Fi", int, GetWeaponElementAttr, (int a0))
    {
        if (a0 < 0 || a0 >= 6)
            a0 = 5;
        return Element(WeaponElementAttrs, attrs, uint32_t((a0 << 2) + 0x26b1b0));
    }

    // CMotionModel::Step(): it calls SetMotionEX.
    DC_FUNCTION(0x1b6cd0, "Step__12CMotionModelFv", void, CMotionModel_Step, (Pointer<CMotionModel> self))
    {
        self->motionNow = self->motionRequest;
        if (self->motionNow != self->motionLast)
            self->nextKey = *Pointer<uint32_t>(self->motionInfo + (self->motionRequest << 4));
        SetMotionEX(self->frame, self.address + 16, self->motionInfo, self.address + 32, self->frameInfo);
    }

    // CMotionModel::Draw(): it calls MGDraw.
    DC_FUNCTION(0x1b6d40, "Draw__12CMotionModelFv", void, CMotionModel_Draw, (Pointer<CMotionModel> self))
    {
        int frame2 = self->frame;
        if (!frame2)
            return;
        MGDraw(frame2);
    }

    // CMotionModel::LoadPack(unsigned int *, char *, CDataAlloc2<1> *, CDataAlloc2<1> *, MOTION_INFO *, int): it calls
    // strcpy, strcat, GetPackFile, printf, exit, LoadMDSFile, CreateAnimeDataEX, AnimeDataInit.
    DC_FUNCTION(0x1b6a30, "LoadPack__12CMotionModelFPUiPcP14CDataAlloc2<1>P14CDataAlloc2<1>P11MOTION_INFOi", void, CMotionModel_LoadPack, (Pointer<CMotionModel> self, int a1, int a2, int a3, int a4, Pointer<MotionInfo> a5, int a6))
    {
        Frame<0x1e0> frame;
        strcpy(frame + 0xd0, a2);
        strcpy(frame + 0x110, a2);
        strcpy(frame + 0x150, a2);
        strcpy(frame + 0x190, a2);
        strcat(frame + 0xd0, 0x29bb38);
        strcat(frame + 0x110, 0x29bb40);
        strcat(frame + 0x150, 0x29bb48);
        strcat(frame + 0x190, 0x29bb50);
        int n = 0;
        if (a6)
            n = 6;
        int packFile2 = GetPackFile2(a1, frame + 0xd0, frame + 0x1dc);
        if (!packFile2)
        {
            printf(int(0x29bb60), int(frame + 0xd0));
            game_exit2(-1);
        }
        self->frame = LoadMDSFile2(packFile2, a3, n, 0, 0);
        printf(int(0x29bb78), int(frame + 0xd0));
        Member(MotionFileInfo, motName, frame + 0xac) = frame + 0x150;
        int n2 = frame + 0x110;
        Pointer<MotionFileInfo>(frame + 0xa0)->bbpName = n2;
        Member(MotionFileInfo, wgtName, frame + 0xb8) = frame + 0x190;
        int n3 = frame + 0xa8;
        Member(MotionFileInfo, bbpSize, uint32_t(n3)) = 0;
        int n4 = frame + 0xb4;
        *Pointer<uint32_t>(n4) = 0;
        int n5 = frame + 0xc0;
        *Pointer<uint32_t>(n5) = 0;
        Member(MotionFileInfo, bbpData, frame + 0xa4) = GetPackFile2(a1, n2, n3);
        Member(MotionFileInfo, motData, frame + 0xb0) = GetPackFile2(a1, frame + 0x150, n4);
        Member(MotionFileInfo, wgtData, frame + 0xbc) = GetPackFile2(a1, frame + 0x190, n5);
        if (!Member(MotionFileInfo, bbpSize, uint32_t(n3)))
            Pointer<MotionFileInfo>(frame + 0xa0)->bbpName = 0;
        if (!*Pointer<uint32_t>(n4))
            Member(MotionFileInfo, motName, frame + 0xac) = 0;
        if (!*Pointer<uint32_t>(n5))
            Member(MotionFileInfo, wgtName, frame + 0xb8) = 0;
        CreateAnimeDataEX(self.address + 16, a4, frame + 0xa0);
        if (a6)
            AnimeDataInit(self->frame, self.address + 16, a3, self.address + 112);
        self->motionInfo = a5.address;
        self->motionTime = Float(int(a5->startFrame)).bits;
        self->blendStep = 0x3f800000;
        self->motionNow = 0;
        self->motionLast = 0;
        self->blending = 0;
        self->motionRequest = 0;
    }

    // LoadMDSFilePack(unsigned int *, char *, CDataAlloc2<1> *): it calls GetPackFile, printf, exit, LoadMDSFile.
    DC_FUNCTION(0x1b6d70, "LoadMDSFilePack__FPUiPcP14CDataAlloc2<1>", int, LoadMDSFilePack, (int a0, int a1, int a2))
    {
        Frame<0x50> frame;
        int packFile2 = GetPackFile2(a0, a1, frame + 0x4c);
        if (!packFile2)
        {
            printf(int(0x29bb90), a1);
            game_exit2(-1);
        }
        return LoadMDSFile2(packFile2, a2, 0, 0, 0);
    }
}
