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
        Pointer<FVector> position(frame + 0x20);
        sceVu0CopyVector(position, AddressOf(self, position));
        if (!self->sparkCount)
            return;
        for (int sparkCount = 0; turn(sparkCount < self->sparkCount); sparkCount++)
        {
            if (self->sparkOn[sparkCount])
            {
                self->sparkPos[sparkCount].x += self->sparkVel[sparkCount].x;
                self->sparkPos[sparkCount].y += self->sparkVel[sparkCount].y;
                self->sparkPos[sparkCount].z += self->sparkVel[sparkCount].z;
                self->sparkVel[sparkCount].y -= self->fallAccel;
                if (position->y + self->sparkPos[sparkCount].y <= self->floorY)
                    self->sparkVel[sparkCount].y *= -0.7f;
                Float sparkLife = self->sparkLife[sparkCount] - self->fadeStep;
                self->sparkLife[sparkCount] = sparkLife;
                if (sparkLife <= 0.1f)
                {
                    self->sparkOn[sparkCount] = 0;
                    self->sparkCount--;
                }
            }
        }
        self->spread -= 0.05f;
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
        set3DSprite2(0, CTextureManager_GetTexture2(TexManager, "basefx00", -1), Rect(0, 32, 48, 48), intVector, intVector2, intVector3, intVector4, 128);
    }

    // int CHitValue::Step(): the damage number's frame (its rise, its fade).
    DC_FUNCTION(0x1b6850, "Step__9CHitValueFv", void, CHitValue_Step, (Pointer<CHitValue> self))
    {
        if (!self->active)
            return;
        if (self->digits[0] == -2)
        {
            Float digitRise = self->digitRise[0] + 0.1570796f;
            self->digitRise[0] = digitRise;
            if (digitRise >= 3.141592f)
            {
                self->digitRise[0] = 3.141592f;
                self->alphaStep *= -1.2f;
            }
        }
        else
        {
            for (int fadeDigit = 0; turn(fadeDigit < 5); fadeDigit++)
            {
                if (self->digits[fadeDigit] != -1)
                {
                    Float digitRise = self->digitRise[fadeDigit] + 3.141592f / (20.0f + 5.0f * Float(fadeDigit));
                    self->digitRise[fadeDigit] = digitRise;
                    if (digitRise >= 3.141592f)
                    {
                        self->digitRise[fadeDigit] = 3.141592f;
                        if (fadeDigit == self->fadeDigit)
                        {
                            self->alphaStep *= -1.2f;
                            self->fadeDigit = -1;
                        }
                    }
                }
            }
        }
        if (self->alphaStep > 0.0f)
        {
            Float alpha = self->alpha + self->alphaStep;
            self->alpha = alpha;
            if (alpha >= 128.0f)
                self->alpha = 128.0f;
        }
        if (self->alphaStep >= 0.0f)
            return;
        Float alpha = self->alpha + self->alphaStep;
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
        Pointer<FVector> offsets(frame + 0x80);
        Pointer<FMatrix> matrix(frame + 0x90);
        Pointer<FMatrix> rotation(frame + 0xd0);
        if (!self->active)
            return;
        *offsets = {0.0f, 0.0f, 1.0f, 1.0f};
        int i = 0;
        for (int angle = 0; turn(angle < 32); angle++)
        {
            if (self->phases[angle] < 3.1415927f)
            {
                Float sine = sinf(self->phases[angle]);
                self->phases[angle] += 0.05235988f;
                Float alphas = 128.0f * sine - 32.0f;
                self->alphas[angle] = alphas;
                if (alphas <= 0.0f)
                    self->alphas[angle] = 0.0f;
                Float angles = self->angles[angle] + self->spins[angle];
                self->angles[angle] = angles;
                if (angles > 3.1415927f)
                    self->angles[angle] -= 6.2831855f;
                Float angles2 = self->angles[angle];
                if (angles2 < -3.1415927f)
                    self->angles[angle] = angles2 + 6.2831855f;
                offsets->x = 0.0f;
                int roll = rand();
                offsets->y = self->offsets[angle].y + 0.3f * Float(roll) / 2.1474836e+09f;
                offsets->z = sine * self->radii[angle];
                sceVu0UnitMatrix(matrix);
                sceVu0RotMatrixY(rotation, matrix, self->angles[angle]);
                sceVu0ApplyMatrix(offsets, rotation, offsets);
                sceVu0CopyVector(AddressOf(self, offsets[angle]), offsets);
            }
            else
            {
                i++;
                if (i == 32)
                {
                    self->active = 0;
                    printf("emd!!\n");
                }
            }
        }
    }

    // CHealEffect::Draw(): it calls CTextureManager::GetTexture, sceVu0CopyVector, fptosi, BtSet3DCellModel.
    DC_FUNCTION(0x1b2d50, "Draw__11CHealEffectFv", void, CHealEffect_Draw, (Pointer<CHealEffect> self))
    {
        Frame<0x70> frame;
        Pointer<FVector> position(frame + 0x50);
        Pointer<uint32_t> values(frame + 0x60);
        if (!self->active)
            return;
        copyBytes(values, 0x26b0d0, 16);
        Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, "basefx00", -1);
        sceVu0CopyVector(self, AddressOf(CharaMain, position));
        for (int offset = 0; turn(offset < 32); offset++)
        {
            if (self->phases[offset] < 3.1415927f)
            {
                position->x = self->posX + self->offsets[offset].x;
                position->y = self->posY + self->offsets[offset].y;
                position->z = self->posZ + self->offsets[offset].z;
                int alphas = fptosi(self->alphas[offset]);
                BtSet3DCellModel(position, texture, self->sizes[offset], 16, 0, 32, 32, alphas);
            }
        }
    }

    // CHitMark::Set(float *, float *, int, float, float, float, float, int, float): it calls sceVu0Normalize, rand.
    DC_FUNCTION(0x1b2e90, "Set__8CHitMarkFPfPfiffffif", void, CHitMark_Set, (Pointer<CHitMark> self, Pointer<Float> pos, Pointer<FVector> direction, int kind, Float spread, Float fadeStep, Float fallAccel, Float speed2, int particles, Float floorY))
    {
        callAt<void>(self->vtable[5], self, pos, direction, kind, particles, Float(spread), Float(fadeStep), Float(fallAccel), Float(speed2), Float(floorY));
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
        for (int i = 0; turn(i < particles); i++)
        {
            self->sparkPos[i].x = Float(rand()) / 2.1474836e+09f - 0.5f;
            self->sparkPos[i].y = Float(rand()) / 2.1474836e+09f - 0.5f;
            self->sparkPos[i].z = Float(rand()) / 2.1474836e+09f - 0.5f;
            self->sparkPos[i].w = 1.0f;
            Float spread2 = self->spread;
            Float roll = spread2 * Float(rand());
            self->sparkVel[i].x = direction->x + roll / 2.1474836e+09f - spread2 / 2.0f;
            spread2 = self->spread;
            roll = spread2 * Float(rand());
            self->sparkVel[i].y = direction->x + roll / 2.1474836e+09f - spread2 / 2.0f;
            spread2 = self->spread;
            roll = spread2 * Float(rand());
            self->sparkVel[i].z = direction->x + roll / 2.1474836e+09f - spread2 / 2.0f;
            self->sparkLife[i] = 0.1f + 1.2f * Float(rand()) / 2.1474836e+09f;
            self->sparkOn[i] = 1;
        }
        self->sparkCount = 32;
    }

    // CHitMark::Draw(): it calls sceVu0CopyVector, CTextureManager::GetTexture, MGRotTransPers3DSprite, set3DSprite.
    DC_FUNCTION(0x1b31a0, "Draw__8CHitMarkFv", void, CHitMark_Draw, (Pointer<CHitMark> self))
    {
        Frame<0xf0> frame;
        Pointer<IntVector> intVector(frame + 0x40);
        Pointer<IntVector> intVector2(frame + 0x50);
        Pointer<IntVector> intVector3(frame + 0x60);
        Pointer<IntVector> intVector4(frame + 0x70);
        Pointer<FVector> position(frame + 0x80);
        Pointer<FVector> pos(frame + 0x90);
        if (!self->sparkCount)
            return;
        sceVu0CopyVector(position, AddressOf(self, position));
        Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, "basefx00", -1);
        for (int sparkCount = 0; turn(sparkCount < self->sparkCount); sparkCount++)
        {
            if (self->sparkOn[sparkCount])
            {
                *pos = {position->x + self->sparkPos[sparkCount].x, position->y + self->sparkPos[sparkCount].y, position->z + self->sparkPos[sparkCount].z, 1.0f};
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
        for (int i = 0; turn(i < 32); i++)
            self->sparkOn[i] = 0;
        self->word5D0 = 32;
        self->sparkCount = 0;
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
        self->motion.state.motion = self->motionRequest;
        if (self->motion.state.motion != self->motion.state.motionPlaying)
            self->motion.state.nextKey = self->motion.motionInfo[int(self->motionRequest)].startFrame;
        SetMotionEX(self->frame, AddressOf(self, motion), self->motion.motionInfo, AddressOf(self, motion.state), self->motion.frameInf);
    }

    // CMotionModel::Draw(): it calls MGDraw.
    DC_FUNCTION(0x1b6d40, "Draw__12CMotionModelFv", void, CMotionModel_Draw, (Pointer<CMotionModel> self))
    {
        if (!self->frame)
            return;
        MGDraw(self->frame);
    }

    // CMotionModel::LoadPack(unsigned int *, char *, CDataAlloc2<1> *, CDataAlloc2<1> *, MOTION_INFO *, int): it calls
    // strcpy, strcat, GetPackFile, printf, exit, LoadMDSFile, CreateAnimeDataEX, AnimeDataInit.
    DC_FUNCTION(0x1b6a30, "LoadPack__12CMotionModelFPUiPcP14CDataAlloc2<1>P14CDataAlloc2<1>P11MOTION_INFOi", void, CMotionModel_LoadPack, (Pointer<CMotionModel> self, Pointer<int> readBuffer, Pointer<char> modelName, int alloc, int dataAlloc, Pointer<MotionInfo> motionInfo, int withMotions))
    {
        Frame<0x1e0> frame;
        Pointer<MotionFileInfo> motionFileInfo(frame + 0xa0);
        Pointer<int> packFile(frame + 0xb4);
        Pointer<int> packFile2(frame + 0xc0);
        Pointer<char> packFile3(frame + 0xd0);
        Pointer<char> bbpName(frame + 0x110);
        Pointer<char> motName(frame + 0x150);
        Pointer<char> wgtName(frame + 0x190);
        Pointer<int> packFile4(frame + 0x1dc);
        strcpy(packFile3, modelName);
        strcpy(bbpName, modelName);
        strcpy(motName, modelName);
        strcpy(wgtName, modelName);
        strcat(packFile3, ".mds");
        strcat(bbpName, ".bbp");
        strcat(motName, ".mot");
        strcat(wgtName, ".wgt");
        int attr = 0;
        if (withMotions)
            attr = 6;
        int packFile5 = GetPackFile2(readBuffer, packFile3, packFile4);
        if (!packFile5)
        {
            printf("Model NotFound!! %s\n", packFile3);
            game_exit2(-1);
        }
        self->frame = LoadMDSFile2(packFile5, alloc, attr, 0, 0).as<CFrame>();
        printf("pack = %s\n", packFile3);
        motionFileInfo->motName = motName.address;
        motionFileInfo->bbpName = Pointer<uint8_t>(bbpName.address);
        motionFileInfo->wgtName = Pointer<uint8_t>(wgtName.address);
        motionFileInfo->bbpSize = 0;
        *packFile = 0;
        *packFile2 = 0;
        motionFileInfo->bbpData = GetPackFile2(readBuffer, bbpName, AddressOf(motionFileInfo, bbpSize));
        motionFileInfo->motData = Pointer<MotFileList>(GetPackFile2(readBuffer, motName, packFile));
        motionFileInfo->wgtData = Pointer<MotFileList>(GetPackFile2(readBuffer, wgtName, packFile2));
        if (!motionFileInfo->bbpSize)
            motionFileInfo->bbpName = nullptr;
        if (!*packFile)
            motionFileInfo->motName = 0;
        if (!*packFile2)
            motionFileInfo->wgtName = nullptr;
        CreateAnimeDataEX(AddressOf(self, motion), dataAlloc, motionFileInfo);
        if (withMotions)
            AnimeDataInit(self->frame, AddressOf(self, motion), alloc, AddressOf(self, motion.frameInf));
        self->motion.motionInfo = motionInfo;
        self->motion.state.time = Float(motionInfo->startFrame);
        self->motion.state.blendStep = 1.0f;
        self->motion.state.motion = 0;
        self->motion.state.motionPlaying = 0;
        self->motion.state.blending = 0;
        self->motionRequest = 0;
    }

    // LoadMDSFilePack(unsigned int *, char *, CDataAlloc2<1> *): it calls GetPackFile, printf, exit, LoadMDSFile.
    DC_FUNCTION(0x1b6d70, "LoadMDSFilePack__FPUiPcP14CDataAlloc2<1>", int, LoadMDSFilePack, (Pointer<int> readBuffer, Pointer<char> fileName, int alloc))
    {
        Frame<0x50> frame;
        Pointer<int> packFile(frame + 0x4c);
        int packFile2 = GetPackFile2(readBuffer, fileName, packFile);
        if (!packFile2)
        {
            printf("Model NotFound!!%s\n", fileName);
            game_exit2(-1);
        }
        return LoadMDSFile2(packFile2, alloc, 0, 0, 0).address;
    }
}
