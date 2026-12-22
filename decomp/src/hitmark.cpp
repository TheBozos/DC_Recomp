// The marks a hit leaves in the dungeon: CHitMark (the flash where a blow lands), CHitPointMark (its sprite) and
// CHitValue (the damage number that rises and fades), each stepped a frame and drawn as 3D sprites.
#include "dc/decomp/ps2float.h"
#include "dc/decomp/functions.h"
#include "dc/decomp/globals.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"

#include "bozo/recomp.h"

#include <cstdint>
#include <initializer_list>

namespace dc::game
{
    using namespace decomp;

    // int CHitMark::Step(): the hit flash's frame (its size and fade).
    DC_FUNCTION(0x1b3490, "Step__8CHitMarkFv", void, CHitMark_Step, (Pointer<CHitMark> self))
    {
        Frame<0x30> frame;
        Pointer<FVector> vector(frame + 0x20);
        sceVu0CopyVector(vector.address, int(AddressOf(self, position).address));
        if (!self->sparkCount)
            return;
        int i = 0;
        for (;;)
        {
            if (i >= self->sparkCount)
            {
                self->spread -= 0.05f;
                return;
            }
            loopTurned();
            if (self->sparkOn[i])
            {
                self->sparkPos[i].x += self->sparkVel[i].x;
                self->sparkPos[i].y += self->sparkVel[i].y;
                self->sparkPos[i].z += self->sparkVel[i].z;
                self->sparkVel[i].y -= self->fallAccel;
                if (vector->y + self->sparkPos[i].y <= self->floorY)
                    self->sparkVel[i].y *= -0.7f;
                Float f2 = self->sparkLife[i] - self->fadeStep;
                self->sparkLife[i] = f2;
                if (f2 <= 0.1f)
                {
                    self->sparkOn[i] = 0;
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
        Pointer<IntVector> intVector(frame + 0x20);
        Pointer<IntVector> intVector2(frame + 0x30);
        Pointer<IntVector> intVector3(frame + 0x40);
        Pointer<IntVector> intVector4(frame + 0x50);
        Pointer<IntRect> intRect(frame + 0x60);
        if (!self->shown)
            return;
        if (MGRotTransPers3DSprite(intVector, intVector4, self, 5.0f, 2.5f, 0) != 1)
            return;
        if (self->blink != 1)
            return;
        intVector2->x = intVector4->x;
        intVector2->y = intVector->y;
        intVector2->z = intVector->z;
        intVector3->x = intVector->x;
        intVector3->y = intVector4->y;
        intVector3->z = intVector4->z;
        intRect->x = 0;
        intRect->y = 32;
        intRect->w = 48;
        intRect->h = 48;
        set3DSprite2(0, CTextureManager_GetTexture2(TexManager, 0x29b6f8 /* "basefx00" */, -1), intRect, intVector, intVector2, intVector3, intVector4, 128);
    }

    // int CHitValue::Step(): the damage number's frame (its rise, its fade).
    DC_FUNCTION(0x1b6850, "Step__9CHitValueFv", void, CHitValue_Step, (Pointer<CHitValue> self))
    {
        if (!self->active)
            return;
        if (self->digit0 == -2)
        {
            Float f2 = self->digitRise0 + 0.1570796f;
            self->digitRise0 = f2;
            if (f2 >= 3.141592f)
            {
                self->digitRise0 = 3.141592f;
                self->alphaStep *= -1.2f;
            }
        }
        else
        {
            for (int i = 0; turn(i < 5); i++)
            {
                if (*Pointer<uint32_t>(i * 4 + self.address + 40) != 0xffffffff)
                {
                    Float f2 = asFloat(*Pointer<uint32_t>(i * 4 + self.address + 20)) + 3.141592f / (20.0f + 5.0f * Float(i));
                    *Pointer<uint32_t>(i * 4 + self.address + 20) = f2.bits;
                    if (f2 >= 3.141592f)
                    {
                        *Pointer<uint32_t>(i * 4 + self.address + 20) = 0x40490fd8;
                        if (i == self->fadeDigit)
                        {
                            self->alphaStep *= -1.2f;
                            self->fadeDigit = -1;
                        }
                    }
                }
            }
        }
        Float alphaStep = self->alphaStep;
        if (alphaStep > 0.0f)
        {
            Float f2 = self->alpha + alphaStep;
            self->alpha = f2;
            if (f2 >= 128.0f)
                self->alpha = 128.0f;
        }
        Float alphaStep2 = self->alphaStep;
        if (alphaStep2 >= 0.0f)
            return;
        Float f2 = self->alpha + alphaStep2;
        self->alpha = f2;
        if (f2 > 0.0f)
            return;
        self->alpha = 0.0f;
        self->active = 0;
    }

    // CHealEffect::Step(): it calls sinf, rand, sceVu0UnitMatrix, sceVu0RotMatrixY, sceVu0ApplyMatrix,
    // sceVu0CopyVector, printf.
    DC_FUNCTION(0x1b2b00, "Step__11CHealEffectFv", void, CHealEffect_Step, (Pointer<CHealEffect> self))
    {
        Frame<0x110> frame;
        Pointer<FVector> vector(frame + 0x80);
        if (!self->active)
            return;
        *Pointer<Quad>(vector.address) = *Pointer<Quad>(0x26b0c0);
        int i = 0;
        for (int i2 = 0; turn(i2 < 32); i2++)
        {
            Float phases = self->phases[i2];
            if (phases < 3.1415927f)
            {
                Float sinf2 = sinf(phases);
                self->phases[i2] += 0.05235988f;
                Float f2 = 128.0f * sinf2 - 32.0f;
                self->alphas[i2] = f2;
                if (f2 <= 0.0f)
                    self->alphas[i2] = 0.0f;
                Float f3 = self->angles[i2] + self->spins[i2];
                self->angles[i2] = f3;
                if (f3 > 3.1415927f)
                    self->angles[i2] -= 6.2831855f;
                Float angles = self->angles[i2];
                if (angles < -3.1415927f)
                    self->angles[i2] = angles + 6.2831855f;
                vector->x = 0.0f;
                int rand2 = rand();
                vector->y = self->offsets[i2].y + 0.3f * Float(rand2) / 2.1474836e+09f;
                vector->z = sinf2 * self->radii[i2];
                sceVu0UnitMatrix(frame + 0x90);
                sceVu0RotMatrixY(frame + 0xd0, frame + 0x90, self->angles[i2]);
                sceVu0ApplyMatrix(vector.address, frame + 0xd0, vector.address);
                sceVu0CopyVector(int(AddressOf(self, offsets[i2]).address), vector.address);
            }
            else
            {
                i++;
                if (i == 32)
                {
                    self->active = 0;
                    printf(int(0x29b6f0 /* "emd!!\n" */));
                }
            }
        }
    }

    // CHealEffect::Draw(): it calls CTextureManager::GetTexture, sceVu0CopyVector, fptosi, BtSet3DCellModel.
    DC_FUNCTION(0x1b2d50, "Draw__11CHealEffectFv", void, CHealEffect_Draw, (Pointer<CHealEffect> self))
    {
        Frame<0x70> frame;
        Pointer<FVector> vector(frame + 0x50);
        if (!self->active)
            return;
        *Pointer<Quad>(frame + 0x60) = *Pointer<Quad>(0x26b0d0);
        int texture2 = CTextureManager_GetTexture2(TexManager, 0x29b6f8 /* "basefx00" */, -1);
        sceVu0CopyVector(self.address, 0x1ea1d30);
        for (int i = 0; turn(i < 32); i++)
        {
            if (self->phases[i] < 3.1415927f)
            {
                vector->x = self->posX + self->offsets[i].x;
                vector->y = self->posY + self->offsets[i].y;
                vector->z = self->posZ + self->offsets[i].z;
                int fptosi2 = fptosi(self->alphas[i]);
                BtSet3DCellModel(vector, texture2, self->sizes[i], 16, 0, 32, 32, fptosi2);
            }
        }
    }

    // CHitMark::Set(float *, float *, int, float, float, float, float, int, float): it calls sceVu0Normalize, rand.
    DC_FUNCTION(0x1b2e90, "Set__8CHitMarkFPfPfiffffif", void, CHitMark_Set, (Pointer<CHitMark> self, int a1, Pointer<FVector> a2, int a3, Float a4, Float a5, Float a6, Float a7, int a8, Float a9))
    {
        callAt<void>(*Pointer<uint32_t>(self->vtable + 20), int(self.address), a1, int(a2.address), a3, a8, Float(a4), Float(a5), Float(a6), Float(a7), Float(a9));
        self->kind = a3;
        self->spread = a4;
        self->fadeStep = a5;
        self->fallAccel = a6;
        self->speed = a7;
        self->floorY = a9;
        sceVu0Normalize(a2.address, a2.address);
        a2->x *= self->speed;
        a2->y *= self->speed;
        a2->z *= self->speed;
        int i = 0;
        for (;;)
        {
            if (i >= a8)
            {
                self->sparkCount = 32;
                return;
            }
            loopTurned();
            self->sparkPos[i].x = Float(rand()) / 2.1474836e+09f - 0.5f;
            self->sparkPos[i].y = Float(rand()) / 2.1474836e+09f - 0.5f;
            self->sparkPos[i].z = Float(rand()) / 2.1474836e+09f - 0.5f;
            self->sparkPos[i].w = 1.0f;
            Float spread = self->spread;
            Float f2 = spread * Float(rand());
            self->sparkVel[i].x = a2->x + f2 / 2.1474836e+09f - spread / 2.0f;
            Float spread2 = self->spread;
            Float f3 = spread2 * Float(rand());
            self->sparkVel[i].y = a2->x + f3 / 2.1474836e+09f - spread2 / 2.0f;
            Float spread3 = self->spread;
            Float f4 = spread3 * Float(rand());
            self->sparkVel[i].z = a2->x + f4 / 2.1474836e+09f - spread3 / 2.0f;
            self->sparkLife[i] = 0.1f + 1.2f * Float(rand()) / 2.1474836e+09f;
            self->sparkOn[i] = 1;
            i++;
        }
    }

    // CHitMark::Draw(): it calls sceVu0CopyVector, CTextureManager::GetTexture, MGRotTransPers3DSprite, set3DSprite.
    DC_FUNCTION(0x1b31a0, "Draw__8CHitMarkFv", void, CHitMark_Draw, (Pointer<CHitMark> self))
    {
        Frame<0xf0> frame;
        Pointer<IntVector> intVector(frame + 0x40);
        Pointer<IntVector> intVector2(frame + 0x50);
        Pointer<IntVector> intVector3(frame + 0x60);
        Pointer<IntVector> intVector4(frame + 0x70);
        Pointer<FVector> vector(frame + 0x80);
        Pointer<FVector> vector2(frame + 0x90);
        Pointer<IntRect> intRect(frame + 0xa0);
        Pointer<IntRect> intRect2(frame + 0xb0);
        Pointer<IntRect> intRect3(frame + 0xc0);
        Pointer<IntRect> intRect4(frame + 0xd0);
        Pointer<IntRect> intRect5(frame + 0xe0);
        if (!self->sparkCount)
            return;
        sceVu0CopyVector(vector.address, int(AddressOf(self, position).address));
        int texture2 = CTextureManager_GetTexture2(TexManager, 0x29b6f8 /* "basefx00" */, -1);
        for (int i = 0; turn(i < self->sparkCount); i++)
        {
            if (self->sparkOn[i])
            {
                vector2->x = vector->x + self->sparkPos[i].x;
                vector2->y = vector->y + self->sparkPos[i].y;
                vector2->z = vector->z + self->sparkPos[i].z;
                vector2->w = 1.0f;
                Float sparkLife = self->sparkLife[i];
                if (MGRotTransPers3DSprite(intVector, intVector4, vector2, sparkLife, sparkLife / 2.0f, 0) == 1)
                {
                    intVector2->x = intVector4->x;
                    intVector2->y = intVector->y;
                    intVector2->z = intVector->z;
                    intVector3->x = intVector->x;
                    intVector3->y = intVector4->y;
                    intVector3->z = intVector4->z;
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
                                        intRect->x = 0;
                                        intRect->y = 0;
                                        intRect->w = 16;
                                        intRect->h = 16;
                                        set3DSprite2(0, texture2, intRect, intVector, intVector2, intVector3, intVector4, 128);
                                    }
                                }
                                else
                                {
                                    intRect2->x = 48;
                                    intRect2->y = 16;
                                    intRect2->w = 16;
                                    intRect2->h = 16;
                                    set3DSprite2(0, texture2, intRect2, intVector, intVector2, intVector3, intVector4, 128);
                                }
                            }
                            else
                            {
                                intRect3->x = 64;
                                intRect3->y = 0;
                                intRect3->w = 16;
                                intRect3->h = 16;
                                set3DSprite2(0, texture2, intRect3, intVector, intVector2, intVector3, intVector4, 128);
                            }
                        }
                        else
                        {
                            intRect4->x = 16;
                            intRect4->y = 0;
                            intRect4->w = 32;
                            intRect4->h = 32;
                            set3DSprite2(0, texture2, intRect4, intVector, intVector2, intVector3, intVector4, 64);
                        }
                    }
                    else
                    {
                        intRect5->x = 104;
                        intRect5->y = 32;
                        intRect5->w = 24;
                        intRect5->h = 24;
                        set3DSprite2(0, texture2, intRect5, intVector, intVector2, intVector3, intVector4, 128);
                    }
                }
            }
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
        return element_tbl->attrs[a0];
    }

    // CMotionModel::Step(): it calls SetMotionEX.
    DC_FUNCTION(0x1b6cd0, "Step__12CMotionModelFv", void, CMotionModel_Step, (Pointer<CMotionModel> self))
    {
        self->motionNow = self->motionRequest;
        if (self->motionNow != self->motionLast)
            self->nextKey = *Pointer<uint32_t>(self->motionInfo.address + (self->motionRequest << 4));
        SetMotionEX(self->frame, AddressOf(self, gap004[12]), self->motionInfo, AddressOf(self, motionTime), self->frameInfo);
    }

    // CMotionModel::Draw(): it calls MGDraw.
    DC_FUNCTION(0x1b6d40, "Draw__12CMotionModelFv", void, CMotionModel_Draw, (Pointer<CMotionModel> self))
    {
        int frame2 = self->frame.address;
        if (!frame2)
            return;
        MGDraw(frame2);
    }

    // CMotionModel::LoadPack(unsigned int *, char *, CDataAlloc2<1> *, CDataAlloc2<1> *, MOTION_INFO *, int): it calls
    // strcpy, strcat, GetPackFile, printf, exit, LoadMDSFile, CreateAnimeDataEX, AnimeDataInit.
    DC_FUNCTION(0x1b6a30, "LoadPack__12CMotionModelFPUiPcP14CDataAlloc2<1>P14CDataAlloc2<1>P11MOTION_INFOi", void, CMotionModel_LoadPack, (Pointer<CMotionModel> self, int a1, int a2, int a3, int a4, Pointer<MotionInfo> a5, int a6))
    {
        Frame<0x1e0> frame;
        Pointer<MotionFileInfo> motionFileInfo(frame + 0xa0);
        strcpy(frame + 0xd0, a2);
        strcpy(frame + 0x110, a2);
        strcpy(frame + 0x150, a2);
        strcpy(frame + 0x190, a2);
        strcat(frame + 0xd0, 0x29bb38 /* ".mds" */);
        strcat(frame + 0x110, 0x29bb40 /* ".bbp" */);
        strcat(frame + 0x150, 0x29bb48 /* ".mot" */);
        strcat(frame + 0x190, 0x29bb50 /* ".wgt" */);
        int n = 0;
        if (a6)
            n = 6;
        int packFile2 = GetPackFile2(a1, frame + 0xd0, frame + 0x1dc);
        if (!packFile2)
        {
            printf(int(0x29bb60 /* "Model NotFound!! %s\n" */), int(frame + 0xd0));
            game_exit2(-1);
        }
        self->frame = Pointer<CFrame>(LoadMDSFile2(packFile2, a3, n, 0, 0));
        printf(int(0x29bb78 /* "pack = %s\n" */), int(frame + 0xd0));
        motionFileInfo->motName = frame + 0x150;
        motionFileInfo->bbpName = frame + 0x110;
        motionFileInfo->wgtName = frame + 0x190;
        motionFileInfo->bbpSize = 0;
        *Pointer<uint32_t>(frame + 0xb4) = 0;
        *Pointer<uint32_t>(frame + 0xc0) = 0;
        motionFileInfo->bbpData = GetPackFile2(a1, frame + 0x110, frame + 0xa8);
        motionFileInfo->motData = Pointer<MotFileList>(GetPackFile2(a1, frame + 0x150, frame + 0xb4));
        motionFileInfo->wgtData = Pointer<MotFileList>(GetPackFile2(a1, frame + 0x190, frame + 0xc0));
        if (!motionFileInfo->bbpSize)
            motionFileInfo->bbpName = 0;
        if (!*Pointer<uint32_t>(frame + 0xb4))
            motionFileInfo->motName = 0;
        if (!*Pointer<uint32_t>(frame + 0xc0))
            motionFileInfo->wgtName = 0;
        CreateAnimeDataEX(AddressOf(self, gap004[12]), a4, motionFileInfo);
        if (a6)
            AnimeDataInit(self->frame, AddressOf(self, gap004[12]), a3, AddressOf(self, frameInfo));
        self->motionInfo = a5;
        self->motionTime = Float(a5->startFrame);
        self->blendStep = 1.0f;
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
            printf(int(0x29bb90 /* "Model NotFound!!%s\n" */), a1);
            game_exit2(-1);
        }
        return LoadMDSFile2(packFile2, a2, 0, 0, 0);
    }
}
