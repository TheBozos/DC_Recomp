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
        sceVu0CopyVector(vector, AddressOf(self, position));
        if (!self->sparkCount)
            return;
        int sparkCount = 0;
        for (;;)
        {
            if (sparkCount >= self->sparkCount)
            {
                self->spread -= 0.05f;
                return;
            }
            loopTurned();
            if (self->sparkOn[sparkCount])
            {
                self->sparkPos[sparkCount].x += self->sparkVel[sparkCount].x;
                self->sparkPos[sparkCount].y += self->sparkVel[sparkCount].y;
                self->sparkPos[sparkCount].z += self->sparkVel[sparkCount].z;
                self->sparkVel[sparkCount].y -= self->fallAccel;
                if (vector->y + self->sparkPos[sparkCount].y <= self->floorY)
                    self->sparkVel[sparkCount].y *= -0.7f;
                Float sparkLife = self->sparkLife[sparkCount] - self->fadeStep;
                self->sparkLife[sparkCount] = sparkLife;
                if (sparkLife <= 0.1f)
                {
                    self->sparkOn[sparkCount] = 0;
                    self->sparkCount--;
                }
            }
            sparkCount++;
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
        if (!self->shown)
            return;
        if (MGRotTransPers3DSprite(intVector, intVector4, self, 5.0f, 2.5f, 0) != 1)
            return;
        if (self->blink != 1)
            return;
        *intVector2 = {intVector4->x, intVector->y, intVector->z};
        *intVector3 = {intVector->x, intVector4->y, intVector4->z};
        set3DSprite2(0, CTextureManager_GetTexture2(TexManager, 0x29b6f8 /* "basefx00" */, -1), Rect(0, 32, 48, 48), intVector, intVector2, intVector3, intVector4, 128);
    }

    // int CHitValue::Step(): the damage number's frame (its rise, its fade).
    DC_FUNCTION(0x1b6850, "Step__9CHitValueFv", void, CHitValue_Step, (Pointer<CHitValue> self))
    {
        if (!self->active)
            return;
        if (self->digit0 == -2)
        {
            Float digitRise0 = self->digitRise0 + 0.1570796f;
            self->digitRise0 = digitRise0;
            if (digitRise0 >= 3.141592f)
            {
                self->digitRise0 = 3.141592f;
                self->alphaStep *= -1.2f;
            }
        }
        else
        {
            for (int fadeDigit = 0; turn(fadeDigit < 5); fadeDigit++)
            {
                if (*Pointer<uint32_t>(fadeDigit * 4 + self.address + 40) != 0xffffffff)
                {
                    Float f = asFloat(*Pointer<uint32_t>(fadeDigit * 4 + self.address + 20)) + 3.141592f / (20.0f + 5.0f * Float(fadeDigit));
                    *Pointer<uint32_t>(fadeDigit * 4 + self.address + 20) = f.bits;
                    if (f >= 3.141592f)
                    {
                        *Pointer<uint32_t>(fadeDigit * 4 + self.address + 20) = 0x40490fd8;
                        if (fadeDigit == self->fadeDigit)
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
            Float alpha = self->alpha + alphaStep;
            self->alpha = alpha;
            if (alpha >= 128.0f)
                self->alpha = 128.0f;
        }
        Float alphaStep2 = self->alphaStep;
        if (alphaStep2 >= 0.0f)
            return;
        Float alpha = self->alpha + alphaStep2;
        self->alpha = alpha;
        if (alpha > 0.0f)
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
        Pointer<FMatrix> matrix(frame + 0x90);
        Pointer<FMatrix> matrix2(frame + 0xd0);
        if (!self->active)
            return;
        copyBytes(vector, 0x26b0c0, 16);
        int i = 0;
        for (int angle2 = 0; turn(angle2 < 32); angle2++)
        {
            Float phases = self->phases[angle2];
            if (phases < 3.1415927f)
            {
                Float sinf2 = sinf(phases);
                self->phases[angle2] += 0.05235988f;
                Float alphas = 128.0f * sinf2 - 32.0f;
                self->alphas[angle2] = alphas;
                if (alphas <= 0.0f)
                    self->alphas[angle2] = 0.0f;
                Float angles = self->angles[angle2] + self->spins[angle2];
                self->angles[angle2] = angles;
                if (angles > 3.1415927f)
                    self->angles[angle2] -= 6.2831855f;
                Float angles2 = self->angles[angle2];
                if (angles2 < -3.1415927f)
                    self->angles[angle2] = angles2 + 6.2831855f;
                vector->x = 0.0f;
                int n = rand();
                vector->y = self->offsets[angle2].y + 0.3f * Float(n) / 2.1474836e+09f;
                vector->z = sinf2 * self->radii[angle2];
                sceVu0UnitMatrix(matrix);
                sceVu0RotMatrixY(matrix2, matrix, self->angles[angle2]);
                sceVu0ApplyMatrix(vector, matrix2, vector);
                sceVu0CopyVector(AddressOf(self, offsets[angle2]), vector);
            }
            else
            {
                i++;
                if (i == 32)
                {
                    self->active = 0;
                    printf(0x29b6f0 /* "emd!!\n" */);
                }
            }
        }
    }

    // CHealEffect::Draw(): it calls CTextureManager::GetTexture, sceVu0CopyVector, fptosi, BtSet3DCellModel.
    DC_FUNCTION(0x1b2d50, "Draw__11CHealEffectFv", void, CHealEffect_Draw, (Pointer<CHealEffect> self))
    {
        Frame<0x70> frame;
        Pointer<FVector> out(frame + 0x50);
        Pointer<uint32_t> values(frame + 0x60);
        if (!self->active)
            return;
        copyBytes(values, 0x26b0d0, 16);
        Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, 0x29b6f8 /* "basefx00" */, -1);
        sceVu0CopyVector(self, AddressOf(CharaMain, posX));
        for (int offset2 = 0; turn(offset2 < 32); offset2++)
        {
            if (self->phases[offset2] < 3.1415927f)
            {
                out->x = self->posX + self->offsets[offset2].x;
                out->y = self->posY + self->offsets[offset2].y;
                out->z = self->posZ + self->offsets[offset2].z;
                int alphas = fptosi(self->alphas[offset2]);
                BtSet3DCellModel(out, texture, self->sizes[offset2], 16, 0, 32, 32, alphas);
            }
        }
    }

    // CHitMark::Set(float *, float *, int, float, float, float, float, int, float): it calls sceVu0Normalize, rand.
    DC_FUNCTION(0x1b2e90, "Set__8CHitMarkFPfPfiffffif", void, CHitMark_Set, (Pointer<CHitMark> self, Pointer<Float> a1, Pointer<FVector> direction, int kind, Float spread, Float fadeStep, Float fallAccel, Float speed2, int a8, Float floorY))
    {
        callAt<void>(self->vtable[5], self, a1, direction, kind, a8, Float(spread), Float(fadeStep), Float(fallAccel), Float(speed2), Float(floorY));
        self->kind = kind;
        self->spread = spread;
        self->fadeStep = fadeStep;
        self->fallAccel = fallAccel;
        self->speed = speed2;
        self->floorY = floorY;
        sceVu0Normalize(direction, direction);
        direction->x *= self->speed;
        direction->y *= self->speed;
        direction->z *= self->speed;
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
            Float spread2 = self->spread;
            Float f = spread2 * Float(rand());
            self->sparkVel[i].x = direction->x + f / 2.1474836e+09f - spread2 / 2.0f;
            Float spread3 = self->spread;
            Float f2 = spread3 * Float(rand());
            self->sparkVel[i].y = direction->x + f2 / 2.1474836e+09f - spread3 / 2.0f;
            Float spread4 = self->spread;
            Float f3 = spread4 * Float(rand());
            self->sparkVel[i].z = direction->x + f3 / 2.1474836e+09f - spread4 / 2.0f;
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
        Pointer<FVector> pos(frame + 0x90);
        if (!self->sparkCount)
            return;
        sceVu0CopyVector(vector, AddressOf(self, position));
        Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, 0x29b6f8 /* "basefx00" */, -1);
        for (int sparkCount = 0; turn(sparkCount < self->sparkCount); sparkCount++)
        {
            if (self->sparkOn[sparkCount])
            {
                *pos = {vector->x + self->sparkPos[sparkCount].x, vector->y + self->sparkPos[sparkCount].y, vector->z + self->sparkPos[sparkCount].z, 1.0f};
                Float sparkLife = self->sparkLife[sparkCount];
                if (MGRotTransPers3DSprite(intVector, intVector4, pos, sparkLife, sparkLife / 2.0f, 0) == 1)
                {
                    *intVector2 = {intVector4->x, intVector->y, intVector->z};
                    *intVector3 = {intVector->x, intVector4->y, intVector4->z};
                    switch (int(self->kind))
                    {
                    case 0:
                        set3DSprite2(0, texture, Rect(0, 0, 16, 16), intVector, intVector2, intVector3, intVector4, 128);
                        break;
                    case 1:
                        set3DSprite2(0, texture, Rect(48, 16, 16, 16), intVector, intVector2, intVector3, intVector4, 128);
                        break;
                    case 2:
                        set3DSprite2(0, texture, Rect(64, 0, 16, 16), intVector, intVector2, intVector3, intVector4, 128);
                        break;
                    case 3:
                        set3DSprite2(0, texture, Rect(16, 0, 32, 32), intVector, intVector2, intVector3, intVector4, 64);
                        break;
                    case 4:
                        set3DSprite2(0, texture, Rect(104, 32, 24, 24), intVector, intVector2, intVector3, intVector4, 128);
                        break;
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
    DC_FUNCTION(0x1b69f0, "GetWeaponElementAttr__Fi", int, GetWeaponElementAttr, (int attr))
    {
        if (attr < 0 || attr >= 6)
            attr = 5;
        return element_tbl->attrs[attr];
    }

    // CMotionModel::Step(): it calls SetMotionEX.
    DC_FUNCTION(0x1b6cd0, "Step__12CMotionModelFv", void, CMotionModel_Step, (Pointer<CMotionModel> self))
    {
        self->motionNow = self->motionRequest;
        if (self->motionNow != self->motionLast)
            self->nextKey = self->motionInfo[int(self->motionRequest)].startFrame;
        SetMotionEX(self->frame, AddressOf(self, gap004[12]), self->motionInfo, AddressOf(self, motionTime), self->frameInfo);
    }

    // CMotionModel::Draw(): it calls MGDraw.
    DC_FUNCTION(0x1b6d40, "Draw__12CMotionModelFv", void, CMotionModel_Draw, (Pointer<CMotionModel> self))
    {
        Pointer<CFrame> frame2 = self->frame;
        if (!frame2)
            return;
        MGDraw(frame2);
    }

    // CMotionModel::LoadPack(unsigned int *, char *, CDataAlloc2<1> *, CDataAlloc2<1> *, MOTION_INFO *, int): it calls
    // strcpy, strcat, GetPackFile, printf, exit, LoadMDSFile, CreateAnimeDataEX, AnimeDataInit.
    DC_FUNCTION(0x1b6a30, "LoadPack__12CMotionModelFPUiPcP14CDataAlloc2<1>P14CDataAlloc2<1>P11MOTION_INFOi", void, CMotionModel_LoadPack, (Pointer<CMotionModel> self, Pointer<int> readBuffer, Pointer<char> a2, int alloc, int a4, Pointer<MotionInfo> motionInfo, int a6))
    {
        Frame<0x1e0> frame;
        Pointer<MotionFileInfo> motionFileInfo(frame + 0xa0);
        Pointer<int> packFile2(frame + 0xb4);
        Pointer<int> packFile3(frame + 0xc0);
        Pointer<char> packFile4(frame + 0xd0);
        Pointer<char> bbpName(frame + 0x110);
        Pointer<char> motName(frame + 0x150);
        Pointer<char> wgtName(frame + 0x190);
        Pointer<int> packFile5(frame + 0x1dc);
        strcpy(packFile4, a2);
        strcpy(bbpName, a2);
        strcpy(motName, a2);
        strcpy(wgtName, a2);
        strcat(packFile4, 0x29bb38 /* ".mds" */);
        strcat(bbpName, 0x29bb40 /* ".bbp" */);
        strcat(motName, 0x29bb48 /* ".mot" */);
        strcat(wgtName, 0x29bb50 /* ".wgt" */);
        int attr = 0;
        if (a6)
            attr = 6;
        int packFile = GetPackFile2(readBuffer, packFile4, packFile5);
        if (!packFile)
        {
            printf(0x29bb60 /* "Model NotFound!! %s\n" */, packFile4);
            game_exit2(-1);
        }
        self->frame = LoadMDSFile2(packFile, alloc, attr, 0, 0).as<CFrame>();
        printf(0x29bb78 /* "pack = %s\n" */, packFile4);
        motionFileInfo->motName = motName.address;
        motionFileInfo->bbpName = Pointer<uint8_t>(bbpName.address);
        motionFileInfo->wgtName = Pointer<uint8_t>(wgtName.address);
        motionFileInfo->bbpSize = 0;
        *packFile2 = 0;
        *packFile3 = 0;
        motionFileInfo->bbpData = GetPackFile2(readBuffer, bbpName, AddressOf(motionFileInfo, bbpSize));
        motionFileInfo->motData = Pointer<MotFileList>(GetPackFile2(readBuffer, motName, packFile2));
        motionFileInfo->wgtData = Pointer<MotFileList>(GetPackFile2(readBuffer, wgtName, packFile3));
        if (!motionFileInfo->bbpSize)
            motionFileInfo->bbpName = nullptr;
        if (!*packFile2)
            motionFileInfo->motName = 0;
        if (!*packFile3)
            motionFileInfo->wgtName = nullptr;
        CreateAnimeDataEX(AddressOf(self, gap004[12]), a4, motionFileInfo);
        if (a6)
            AnimeDataInit(self->frame, AddressOf(self, gap004[12]), alloc, AddressOf(self, frameInfo));
        self->motionInfo = motionInfo;
        self->motionTime = Float(motionInfo->startFrame);
        self->blendStep = 1.0f;
        self->motionNow = 0;
        self->motionLast = 0;
        self->blending = 0;
        self->motionRequest = 0;
    }

    // LoadMDSFilePack(unsigned int *, char *, CDataAlloc2<1> *): it calls GetPackFile, printf, exit, LoadMDSFile.
    DC_FUNCTION(0x1b6d70, "LoadMDSFilePack__FPUiPcP14CDataAlloc2<1>", int, LoadMDSFilePack, (Pointer<int> readBuffer, Pointer<char> a1, int alloc))
    {
        Frame<0x50> frame;
        Pointer<int> packFile2(frame + 0x4c);
        int packFile = GetPackFile2(readBuffer, a1, packFile2);
        if (!packFile)
        {
            printf(0x29bb90 /* "Model NotFound!!%s\n" */, a1);
            game_exit2(-1);
        }
        return LoadMDSFile2(packFile, alloc, 0, 0, 0).address;
    }
}
