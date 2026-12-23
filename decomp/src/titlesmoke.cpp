// The title overlay's (module "title") smoke and scrolling textures. The title has two copies of each, from two source
// files: SmokeProcess sends a smoke puff into an effect group every 8th frame and steps and draws the group;
// setTexScroll scrolls one texture through another: two MoveImageTest copies a frame, between the textures' GS base
// pointers (their TEX0 words). The port runs MoveImageTest natively (runtime/dc_native.cpp maps each base to its native
// texture record and copies there; no GS); set2DSprite and GetVif1Packet are native too. Their frame counters, scroll
// positions and first-call bytes left guest RAM for the native world (world.h: titleSmoke..., titleScroll...); these
// are their only readers and writers. The effect groups (gp - 0x6728, gp - 0x6618) stay in guest RAM: their addresses
// are passed.
#include "dc/decomp/ps2float.h"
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

    namespace
    {
        constexpr uint32_t kTextures = 0x1c75870; // the CTextureManager

    }

    // void SmokeProcess() (the first): every 8th frame a puff from 0x1DD6670 (or 0x1DD6680 when 0x1DE1B00 is 0x13)
    // into the group at gp - 0x6728, which is stepped and drawn; on those frames a second puff from 0x1DD6690 after
    // the draw, drawn again.
    DC_OVERLAY_FUNCTION(title, 0x1db6940, "SmokeProcess__Fv", void, SmokeProcess, ())
    {
        Frame<0x140> frame;
        Pointer<CEffectParam> effectParam(frame + 0x20);
        Pointer<FVector> vector(frame + 0x40);
        Pointer<FVector> vector2(frame + 0x100);
        Pointer<FVector> vector3(frame + 0x110);
        Pointer<FVector> vector4(frame + 0x120);
        Pointer<IntRect> intRect(frame + 0x130);
        World &w = world();
        if (!w.titleSmokeStarted)
        {
            w.titleSmokeCount = 0;
            w.titleSmokeStarted = 1;
        }
        w.titleSmokeCount++;
        if (w.titleSmokeCount >= 8)
            w.titleSmokeCount = 0;
        effectParam->texH = 0;
        effectParam->texW = 0;
        effectParam->texV = 0;
        effectParam->texU = 0;
        CEffectParam_Initialize(effectParam);
        if (!w.titleSmokeCount)
        {
            *vector2 = FVector{0.0f, 80.0f, 22.0f, 1.0f};
            *vector3 = FVector{-30.0f, 100.0f, 30.0f, 1.0f};
            if (opScript().step == 19)
                sceVu0CopyVector(vector, vector3);
            else
                sceVu0CopyVector(vector, vector2);
            effectParam->swayFlags = 1;
            effectParam->waveAmpX = 0.5f * Float(rand()) / 2.1474836e+09f;
            int roll = rand();
            effectParam->waveFreqX = 3.1415927f / (20.0f + Float(roll * 10) / 2.1474836e+09f);
            effectParam->fadeMode = 2;
            effectParam->blend = 2;
            effectParam->alpha = 0.07f;
            effectParam->velY = 1.5f + 0.2f * Float(rand()) / 2.1474836e+09f;
            effectParam->scaleVelX = 0.04f;
            effectParam->scaleVelY = 0.04f;
            effectParam->life = 120;
            effectParam->texture = CTextureManager_GetTexture2(TexManager, "cloud2", -1).address;
            *intRect = {0, 0, 128, 128};
            *Pointer<Quad>(frame + 0xe0) = *intRect.as<Quad>();
            effectParam->width = 30.0f;
            effectParam->height = 13.0f;
            effectParam->texAnimeLoop = 60;
            CEffectGroup_EnterEffect(Smoke, effectParam);
        }
        CEffectGroup_Step(Smoke, 1);
        CEffectGroup_Draw(Smoke);
        if (!w.titleSmokeCount)
        {
            *vector4 = FVector{0.0f, 50.0f, -17.0f, 1.0f};
            sceVu0CopyVector(vector, vector4);
            CEffectGroup_EnterEffect(Smoke, effectParam);
        }
        CEffectGroup_Draw(Smoke);
    }

    // The scroll's two image moves: the source texture's rows from offset (moved by 128 - offset), then the rest.
    // Arguments of MoveImageTest(0, dst base, dst width, psm, rect, src base, src width, psm): the bases and widths in
    // s1/s0 (source) and s2/s3 (destination), the rectangle at sp + rect, the three stacked words at sp.

    // void setTexScroll() (the first): the scroll position steps down by 0.5 from 126 to 0 and wraps; the texture
    // 0x1DDDF80 names is copied into 0x1DDDF88's, its rows from the position first. The packet-building tail after the
    // jump is never run (resume-only, as the original has it).
    DC_OVERLAY_FUNCTION(title, 0x1db82d0, "setTexScroll__Fv", void, setTexScroll, ())
    {
        Frame<0xa0> frame;
        Pointer<TexScrollFrame> texScrollFrame(frame + 0x0);
        Pointer<IntRect> intRect(frame + 0x80);
        Pointer<IntRect> intRect2(frame + 0x90);
        World &w = world();
        if (!w.titleScrollOffsetStarted)
        {
            w.titleScrollOffset = 0;
            w.titleScrollOffsetStarted = 1;
        }
        if (!w.titleScrollStarted)
        {
            w.titleScroll = 0.0f;
            w.titleScrollStarted = 1;
        }
        Float titleScroll = w.titleScroll;
        if (titleScroll <= 0.0f)
            w.titleScroll = 126.0f;
        else
            w.titleScroll = titleScroll - 0.5f;
        w.titleScrollOffset = fptosi(w.titleScroll);
        Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, "i01t06", -1);
        Pointer<CTexture> texture2 = CTextureManager_GetTexture2(TexManager, "i01t06a", -1);
        if (!texture)
            return;
        if (!texture2)
            return;
        int tex = *AddressOf(texture, tex0).as<uint32_t>() & 16383;
        int tex2 = int(texture->tex0 >> 14) & 63;
        int tex3 = *AddressOf(texture2, tex0).as<uint32_t>() & 16383;
        int tex4 = int(texture2->tex0 >> 14) & 63;
        int titleScrollOffset = w.titleScrollOffset;
        if (titleScrollOffset != 128)
        {
            texScrollFrame->lower.x = 0;
            texScrollFrame->lower.y = titleScrollOffset;
            texScrollFrame->lower.w = 128;
            texScrollFrame->lower.h = 128 - titleScrollOffset;
            MoveImageTest(0, tex3, tex4, 0, intRect, tex, tex2, 0, 0, 0, 0);
        }
        titleScrollOffset = w.titleScrollOffset;
        if (!titleScrollOffset)
            return;
        texScrollFrame->upper.x = 0;
        texScrollFrame->upper.y = 0;
        texScrollFrame->upper.w = 128;
        texScrollFrame->upper.h = titleScrollOffset;
        MoveImageTest(0, tex3, tex4, 0, intRect2, tex, tex2, 0, 0, 128 - titleScrollOffset, 0);
    }

    // void SmokeProcess() (the second): every 8th frame two puffs into the group at gp - 0x6618, from 0x1DDA9B0's
    // point and from (-550, 0, 300), each a random colour; the group is stepped and drawn every frame.
    DC_OVERLAY_FUNCTION(title, 0x1dc2d30, "SmokeProcess__Fv", void, SmokeProcess_title, ())
    {
        Frame<0x270> frame;
        Pointer<uint8_t> bytes(frame + 0x0);
        Pointer<FVector> vector(frame + 0x20);
        World &w = world();
        // Resuming inside a puff: which one, from the return address.
        if (!w.titleSmoke2Started)
        {
            w.titleSmoke2Count = 0;
            w.titleSmoke2Started = 1;
        }
        w.titleSmoke2Count++;
        if (w.titleSmoke2Count >= 8)
            w.titleSmoke2Count = 0;
        if (!w.titleSmoke2Count)
        {
            *vector = FVector{400.0f, 10.0f, -450.0f, 1.0f};
            int count = 0;
            Pointer<CEffectParam> effectParam;
            for (;;)
            {
                uint32_t address = bytes.address + (count ? 272 : 48);
                uint32_t address2 = bytes.address + (count ? 560 : 496);
                *Pointer<uint32_t>(address + 204) = 0;
                *Pointer<uint32_t>(address + 200) = 0;
                *Pointer<uint32_t>(address + 196) = 0;
                *Pointer<uint32_t>(address + 192) = 0;
                CEffectParam_Initialize(address);
                sceVu0CopyVector(address + 32, vector);
                *Pointer<uint32_t>(address + 4) = 1;
                Pointer<CEffectParam>(address)->waveAmpX = 0.5f * Float(rand()) / 2.1474836e+09f;
                int roll = rand();
                Pointer<CEffectParam>(address)->waveFreqX = 3.1415927f / (20.0f + Float(roll * 10) / 2.1474836e+09f);
                Pointer<CEffectParam>(address)->fadeMode = 2;
                Pointer<CEffectParam>(address)->blend = 1;
                Pointer<CEffectParam>(address)->alpha = 0.15f;
                Pointer<CEffectParam>(address)->velY = 1.5f + 0.2f * Float(rand()) / 2.1474836e+09f;
                Pointer<CEffectParam>(address)->scaleVelX = 0.04f;
                Pointer<CEffectParam>(address)->scaleVelY = 0.04f;
                Pointer<CEffectParam>(address)->life = 120;
                *Pointer<uint32_t>(address + 188) = CTextureManager_GetTexture2(TexManager, "gray smoke", -1).address;
                int picture = rand();
                int i = picture & 3;
                if (picture < 0 && i)
                    i -= 4;
                int64_t step = int64_t(i);
                if (step >= 0 && step <= 3)
                {
                    picture = 16 * uint32_t(step);
                    for (uint32_t count2 = 0; count2 < 4; count2++)
                        *Pointer<uint32_t>(address2 + picture + count2 * 4) = count2 > 1 ? 64 : ((uint32_t(step) >> count2) & 1) * 64;
                    *Pointer<Quad>(address + 192) = *Pointer<Quad>(address2 + picture);
                }
                *Pointer<uint32_t>(address + 8) = 0x41a00000;
                *Pointer<uint32_t>(address + 12) = 0x41a00000;
                *Pointer<uint32_t>(address + 212) = 60;
                effectParam = Pointer<CEffectParam>(address);
                if (count)
                    break;
                CEffectGroup_EnterEffect(Smoke_2, effectParam);
                vector->x = Float(-550);
                vector->y = 0.0f;
                vector->z = 300.0f;
                count++;
            }
            CEffectGroup_EnterEffect(Smoke_2, effectParam);
        }
        CEffectGroup_Step(Smoke_2, 1);
        CEffectGroup_Draw(Smoke_2);
    }

    // void setTexScroll() (the second): the scroll position steps up by 0.5 from 0 below 126, then back to 0; the
    // texture 0x1DDF9D8 names is copied into 0x1DDF9E0's (pixel format 0x13, both rectangles' fields set at sp + 0x90
    // and + 0x98 as the original does, though they are unused), its columns from the position first.
    DC_OVERLAY_FUNCTION(title, 0x1dc3880, "setTexScroll__Fv", void, setTexScroll_title, ())
    {
        World &w = world();
        const Float position = w.titleScroll2;
        w.titleScroll2 = position < 126.0f ? position + 0.5f : Float(0.0f);
        w.titleScroll2Offset = fptosi(w.titleScroll2);
        const Pointer<CTexture> source(CTextureManager_GetTexture2(kTextures, 0x1ddf9d8, -1));
        const Pointer<CTexture> target(CTextureManager_GetTexture2(kTextures, 0x1ddf9e0, -1));
        if (!source || !target)
            return;
        const auto base = [](Pointer<CTexture> t) { return int(t->tex0 & 0x3fff); };
        const auto width = [](Pointer<CTexture> t) { return int(t->tex0 >> 14 & 0x3f); };
        const int fromBase = base(source), fromWidth = width(source), toBase = base(target), toWidth = width(target);
        Local<IntRect> columns;
        if (const uint32_t x = w.titleScroll2Offset; x != 128)
        {
            *columns = {x, 0, 128 - x, 128};
            MoveImageTest(0, toBase, toWidth, 0x13, &columns, fromBase, fromWidth, 0x13, 0, 0, 0);
        }
        if (const uint32_t x = w.titleScroll2Offset; x != 0)
        {
            *columns = {0, 0, x, 128};
            MoveImageTest(0, toBase, toWidth, 0x13, &columns, fromBase, fromWidth, 0x13, 128 - x, 0, 0);
        }
    }

    // WaterProcess(): it calls setTexScroll, setTexAnim, MGGetFBuffTex, CTextureManager::GetTexture, MGMoveImage,
    // CCamera::GetRef, CFrame::SetPosition, MGSetGsZBUF and others.
    DC_OVERLAY_FUNCTION(title, 0x1dc32a0, "WaterProcess__Fv", void, WaterProcess, ())
    {
        Frame<0x60> frame;
        Pointer<IntRect> intRect(frame + 0x20);
        Pointer<FVector> position(frame + 0x30);
        Pointer<GsTex0Reg> gsTex0Reg(frame + 0x48);
        Pointer<GsTex0Reg> gsTex0Reg2(frame + 0x50);
        Pointer<GsZbufFields> gsZbufFields(frame + 0x58);
        Pointer<uint8_t> gsZbufReg(frame + 0x58);
        setTexScroll_title();
        setTexAnim_title();
        MGGetFBuffTex(gsTex0Reg);
        *intRect = {0, 0, 640, 224};
        Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, "water_buff", -1);
        gsTex0Reg2->value = texture->tex0;
        MGMoveImage(gsTex0Reg, intRect, gsTex0Reg2, 0, 0, 0);
        CCamera_GetRef(OP_MainCamera, position);
        position->y = -13.0f;
        CFrame_SetPosition(AddressOf(Water_2, frame), position);
        gsZbufFields.as<GsZbufReg>()->value = *mgZBuffer;
        gsZbufFields->mask = (gsZbufFields->mask & -2) | 1;
        MGSetGsZBUF(gsZbufReg);
        int pick = fptosi(32.0f * Float(rand()) / 2.1474836e+09f);
        CWater_Shake(Water_2, pick, fptosi(32.0f * Float(rand()) / 2.1474836e+09f), -0.5f);
        CWater_Hamon(Water_2);
        CWater_DrawVu1(Water_2, g_mgRenderInfo, GetVif1Packet(), 0);
        MGSetGsZBUF(mgZBuffer);
    }

    // KageCheck(int): a leaf (no calls).
    DC_OVERLAY_FUNCTION(title, 0x1dc3480, "KageCheck__Fi", int, KageCheck, (int actor))
    {
        if (actor == 1)
            return 0;
        if (actor == 3)
            return 0;
        if (actor == 4)
            return 0;
        if (actor == 5)
            return 0;
        if (actor == 14)
            return 0;
        if (actor == 15)
            return 0;
        if (actor == 16)
            return 0;
        if (opScript().act < 7 && actor == 18)
            return 0;
        if (actor == 17)
            return 0;
        if (actor == 19)
            return 0;
        if (actor == 20)
            return 0;
        return 1;
    }

    // LightSet(float, float, float, int): it calls sceVu0Normalize, sceVu0CopyMatrix, DistVector, fptosi, rand,
    // MGSetPLight, sceVu0CopyVector, MGSetAmbient.
    DC_OVERLAY_FUNCTION(title, 0x1dc35b0, "LightSet__Ffffi", void, LightSet, (Float x, Float y, Float z, int keepAmbient))
    {
        Frame<0xc0> frame;
        Pointer<FVector> direction(frame + 0x40);
        Pointer<FMatrix> color(frame + 0x50);
        Pointer<FVector> vector(frame + 0x90);
        Pointer<FVector> vector2(frame + 0xa0);
        Pointer<FVector> color2(frame + 0xb0);
        direction->x = -x;
        if (!keepAmbient)
            direction->y = 50.1f;
        else
            direction->y = 250.1f;
        direction->z = 299.99f - z;
        sceVu0Normalize(direction, direction);
        titleLightMatrix().m00 = direction->x;
        titleLightMatrix().m10 = direction->y;
        titleLightMatrix().m20 = direction->z;
        direction->x = x;
        direction->y = 70.1f;
        direction->z = z - 299.99f;
        sceVu0Normalize(direction, direction);
        titleLightMatrix().m01 = direction->x;
        titleLightMatrix().m11 = direction->y;
        titleLightMatrix().m21 = direction->z;
        sceVu0CopyMatrix(color, lightcolor);
        *vector = {x, y, z, 0.0f};
        *vector2 = {0.0f, 0.0f, 299.99f, 0.0f};
        int distance = fptosi(DistVector2(vector, vector2)) / 20;
        if (distance >= 61)
            distance = 60;
        color->m00 -= Float(distance);
        int roll = rand();
        color->m00 += Float(roll % 20 - 10);
        MGSetPLight(light, color);
        sceVu0CopyVector(color2, ambientlight);
        if (opScript().act != 7)
        {
            distance = fptosi(DistVector2(vector, vector2)) / 10;
            if (distance >= 21)
                distance = 20;
            Float x2 = color2->x + 20.0f;
            color2->x = x2;
            color2->x = x2 - Float(distance);
        }
        else
        {
            color2->x += 25.0f;
            color2->y += 10.0f;
        }
        MGSetAmbient(color2);
    }
}
