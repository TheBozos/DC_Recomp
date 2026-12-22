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
        *Pointer<uint32_t>(frame + 0xec) = 0;
        *Pointer<uint32_t>(frame + 0xe8) = 0;
        *Pointer<uint32_t>(frame + 0xe4) = 0;
        *Pointer<uint32_t>(frame + 0xe0) = 0;
        CEffectParam_Initialize(effectParam);
        if (!w.titleSmokeCount)
        {
            *Pointer<Quad>(frame + 0x100) = *Pointer<Quad>(0x1dd6670);
            *Pointer<Quad>(frame + 0x110) = *Pointer<Quad>(0x1dd6680);
            if (opScript().step == 19)
                sceVu0CopyVector(frame + 0x40, frame + 0x110);
            else
                sceVu0CopyVector(frame + 0x40, frame + 0x100);
            *Pointer<uint32_t>(frame + 0x24) = 1;
            effectParam->waveAmpX = 0.5f * Float(rand()) / 2.1474836e+09f;
            int rand2 = rand();
            effectParam->waveFreqX = 3.1415927f / (20.0f + Float(rand2 * 10) / 2.1474836e+09f);
            effectParam->fadeMode = 2;
            effectParam->blend = 2;
            effectParam->alpha = 0.07f;
            effectParam->velY = 1.5f + 0.2f * Float(rand()) / 2.1474836e+09f;
            effectParam->scaleVelX = 0.04f;
            effectParam->scaleVelY = 0.04f;
            effectParam->life = 120;
            *Pointer<uint32_t>(frame + 0xdc) = CTextureManager_GetTexture2(TexManager, 0x1ddddb8 /* "cloud2" */, -1);
            intRect->x = 0;
            intRect->y = 0;
            intRect->w = 128;
            intRect->h = 128;
            *Pointer<Quad>(frame + 0xe0) = *Pointer<Quad>(intRect.address);
            *Pointer<uint32_t>(frame + 0x28) = 0x41f00000;
            *Pointer<uint32_t>(frame + 0x2c) = 0x41500000;
            effectParam->texAnimeLoop = 60;
            CEffectGroup_EnterEffect(Smoke, effectParam);
        }
        CEffectGroup_Step(Smoke, 1);
        CEffectGroup_Draw(Smoke);
        if (!w.titleSmokeCount)
        {
            *Pointer<Quad>(frame + 0x120) = *Pointer<Quad>(0x1dd6690);
            sceVu0CopyVector(frame + 0x40, frame + 0x120);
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
        *Pointer<Quad>(frame + 0x70) = *Pointer<Quad>(0x1dd67c0);
        Float titleScroll = w.titleScroll;
        if (titleScroll <= 0.0f)
            w.titleScroll = 126.0f;
        else
            w.titleScroll = titleScroll - 0.5f;
        w.titleScrollOffset = fptosi(w.titleScroll);
        int texture2 = CTextureManager_GetTexture2(TexManager, 0x1dddf80 /* "i01t06" */, -1);
        int texture22 = CTextureManager_GetTexture2(TexManager, 0x1dddf88 /* "i01t06a" */, -1);
        if (!texture2)
            return;
        if (!texture22)
            return;
        int n = *Pointer<uint32_t>(texture2 + 40) & 16383;
        int n2 = int(*Pointer<uint64_t>(texture2 + 40) >> 14) & 63;
        int n3 = *Pointer<uint32_t>(texture22 + 40) & 16383;
        int n4 = int(*Pointer<uint64_t>(texture22 + 40) >> 14) & 63;
        int titleScrollOffset = w.titleScrollOffset;
        if (titleScrollOffset != 128)
        {
            texScrollFrame->lower.x = 0;
            texScrollFrame->lower.y = titleScrollOffset;
            texScrollFrame->lower.w = 128;
            texScrollFrame->lower.h = 128 - titleScrollOffset;
            MoveImageTest(0, n3, n4, 0, frame + 0x80, n, n2, 0, 0, 0, 0);
        }
        int titleScrollOffset2 = w.titleScrollOffset;
        if (!titleScrollOffset2)
            return;
        texScrollFrame->upper.x = 0;
        texScrollFrame->upper.y = 0;
        texScrollFrame->upper.w = 128;
        texScrollFrame->upper.h = titleScrollOffset2;
        MoveImageTest(0, n3, n4, 0, frame + 0x90, n, n2, 0, 0, 128 - titleScrollOffset2, 0);
    }

    // void SmokeProcess() (the second): every 8th frame two puffs into the group at gp - 0x6618, from 0x1DDA9B0's
    // point and from (-550, 0, 300), each a random colour; the group is stepped and drawn every frame.
    DC_OVERLAY_FUNCTION(title, 0x1dc2d30, "SmokeProcess__Fv", void, SmokeProcess_title, ())
    {
        Frame<0x270> frame;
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
            *Pointer<Quad>(frame + 0x20) = *Pointer<Quad>(0x1dda9b0);
            int i = 0;
            int n;
            for (;;)
            {
                uint32_t n2 = frame + 0 + (i ? 272 : 48);
                uint32_t n3 = frame + 0 + (i ? 560 : 496);
                *Pointer<uint32_t>(n2 + 204) = 0;
                *Pointer<uint32_t>(n2 + 200) = 0;
                *Pointer<uint32_t>(n2 + 196) = 0;
                *Pointer<uint32_t>(n2 + 192) = 0;
                CEffectParam_Initialize(n2);
                sceVu0CopyVector(n2 + 32, frame + 0x20);
                *Pointer<uint32_t>(n2 + 4) = 1;
                Pointer<CEffectParam>(n2)->waveAmpX = 0.5f * Float(rand()) / 2.1474836e+09f;
                int rand2 = rand();
                Pointer<CEffectParam>(n2)->waveFreqX = 3.1415927f / (20.0f + Float(rand2 * 10) / 2.1474836e+09f);
                Pointer<CEffectParam>(n2)->fadeMode = 2;
                Pointer<CEffectParam>(n2)->blend = 1;
                Pointer<CEffectParam>(n2)->alpha = 0.15f;
                Pointer<CEffectParam>(n2)->velY = 1.5f + 0.2f * Float(rand()) / 2.1474836e+09f;
                Pointer<CEffectParam>(n2)->scaleVelX = 0.04f;
                Pointer<CEffectParam>(n2)->scaleVelY = 0.04f;
                Pointer<CEffectParam>(n2)->life = 120;
                *Pointer<uint32_t>(n2 + 188) = CTextureManager_GetTexture2(TexManager, 0x1ddf9b8 /* "gray smoke" */, -1);
                int rand3 = rand();
                int i2 = rand3 & 3;
                if (rand3 < 0 && i2)
                    i2 -= 4;
                int64_t n4 = int64_t(i2);
                if (n4 >= 0 && n4 <= 3)
                {
                    uint32_t n5 = n3 + 16 * uint32_t(n4);
                    for (uint32_t n6 = 0; n6 < 4; n6++)
                        *Pointer<uint32_t>(n5 + n6 * 4) = n6 > 1 ? 64 : ((uint32_t(n4) >> n6) & 1) * 64;
                    *Pointer<Quad>(n2 + 192) = *Pointer<Quad>(n5);
                }
                *Pointer<uint32_t>(n2 + 8) = 0x41a00000;
                *Pointer<uint32_t>(n2 + 12) = 0x41a00000;
                *Pointer<uint32_t>(n2 + 212) = 60;
                n = n2;
                if (i)
                    break;
                CEffectGroup_EnterEffect(Smoke_2, n);
                *Pointer<uint32_t>(frame + 0x20) = Float(-550).bits;
                *Pointer<uint32_t>(frame + 0x24) = 0;
                *Pointer<uint32_t>(frame + 0x28) = 0x43960000;
                i++;
            }
            CEffectGroup_EnterEffect(Smoke_2, n);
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
        Pointer<GsTex0Reg> gsTex0Reg(frame + 0x50);
        Pointer<GsZbufFields> gsZbufFields(frame + 0x58);
        setTexScroll_title();
        setTexAnim_title();
        MGGetFBuffTex(frame + 0x48);
        intRect->x = 0;
        intRect->y = 0;
        intRect->w = 640;
        intRect->h = 224;
        Pointer<CTexture> texture2(CTextureManager_GetTexture2(TexManager, 0x1ddf9c8 /* "water_buff" */, -1));
        gsTex0Reg->value = texture2->tex0;
        MGMoveImage(frame + 0x48, intRect, gsTex0Reg, 0, 0, 0);
        CCamera_GetRef(OP_MainCamera, frame + 0x30);
        *Pointer<uint32_t>(frame + 0x34) = 0xc1500000;
        CFrame_SetPosition(AddressOf(Water_2 + 1, heights), frame + 0x30);
        Pointer<GsZbufReg>(gsZbufFields.address)->value = *mgZBuffer;
        gsZbufFields->mask = (gsZbufFields->mask & -2) | 1;
        MGSetGsZBUF(gsZbufFields);
        int fptosi2 = fptosi(32.0f * Float(rand()) / 2.1474836e+09f);
        CWater_Shake(Water_2, fptosi2, fptosi(32.0f * Float(rand()) / 2.1474836e+09f), -0.5f);
        CWater_Hamon(Water_2);
        CWater_DrawVu1(Water_2, g_mgRenderInfo, GetVif1Packet(), 0);
        MGSetGsZBUF(mgZBuffer);
    }

    // KageCheck(int): a leaf (no calls).
    DC_OVERLAY_FUNCTION(title, 0x1dc3480, "KageCheck__Fi", int, KageCheck, (int a0))
    {
        if (a0 == 1)
            return 0;
        if (a0 == 3)
            return 0;
        if (a0 == 4)
            return 0;
        if (a0 == 5)
            return 0;
        if (a0 == 14)
            return 0;
        if (a0 == 15)
            return 0;
        if (a0 == 16)
            return 0;
        if (opScript().act < 7 && a0 == 18)
            return 0;
        if (a0 == 17)
            return 0;
        if (a0 == 19)
            return 0;
        if (a0 == 20)
            return 0;
        return 1;
    }

    // LightSet(float, float, float, int): it calls sceVu0Normalize, sceVu0CopyMatrix, DistVector, fptosi, rand,
    // MGSetPLight, sceVu0CopyVector, MGSetAmbient.
    DC_OVERLAY_FUNCTION(title, 0x1dc35b0, "LightSet__Ffffi", void, LightSet, (Float a0, Float a1, Float a2, int a3))
    {
        Frame<0xc0> frame;
        Pointer<FVector> vector(frame + 0x40);
        Pointer<FMatrix> matrix(frame + 0x50);
        Pointer<FVector> vector2(frame + 0x90);
        Pointer<FVector> vector3(frame + 0xa0);
        Pointer<FVector> vector4(frame + 0xb0);
        vector->x = -a0;
        if (!a3)
            vector->y = 50.1f;
        else
            vector->y = 250.1f;
        vector->z = 299.99f - a2;
        sceVu0Normalize(vector.address, vector.address);
        titleLightMatrix().m00 = vector->x;
        titleLightMatrix().m10 = vector->y;
        titleLightMatrix().m20 = vector->z;
        vector->x = a0;
        vector->y = 70.1f;
        vector->z = a2 - 299.99f;
        sceVu0Normalize(vector.address, vector.address);
        titleLightMatrix().m01 = vector->x;
        titleLightMatrix().m11 = vector->y;
        titleLightMatrix().m21 = vector->z;
        sceVu0CopyMatrix(matrix.address, lightcolor.address);
        vector2->x = a0;
        vector2->y = a1;
        vector2->z = a2;
        vector2->w = 0.0f;
        vector3->x = 0.0f;
        vector3->y = 0.0f;
        vector3->z = 299.99f;
        vector3->w = 0.0f;
        int n = fptosi(DistVector2(vector2, vector3)) / 20;
        if (n >= 61)
            n = 60;
        matrix->m00 -= Float(n);
        int rand2 = rand();
        matrix->m00 += Float(rand2 % 20 - 10);
        MGSetPLight(light, matrix);
        sceVu0CopyVector(vector4.address, ambientlight.address);
        if (opScript().act != 7)
        {
            int n2 = fptosi(DistVector2(vector2, vector3)) / 10;
            if (n2 >= 21)
                n2 = 20;
            Float f2 = vector4->x + 20.0f;
            vector4->x = f2;
            vector4->x = f2 - Float(n2);
        }
        else
        {
            vector4->x += 25.0f;
            vector4->y += 10.0f;
        }
        MGSetAmbient(vector4);
    }
}
