// Five of the title overlay's draws (RollLight's and EffectAtraPrizum's below): the title menu's frame (DrawProcess:
// the camera, the mode's draw, the blink, the last frame over the screen), the title screen itself (DrawProcTitle: the
// spinning ring, the logo's two halves and "press start" fading in) and the light on Atla (AtraLight: a point light at
// the Atla frame, its strength by the camera's distance, its colour pulsing). The menu's shown flag, the blink and its
// first-call byte, the spin, the fade, its wait and the pulse left guest RAM for the native world (world.h:
// titleMenuShown, titleBlink..., titleSpin, titleStartAlpha, titleStartWait, atraLightPhase); RushInit sets most of
// them.
#include "dc/decomp/functions.h"
#include "dc/decomp/globals.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"
#include "dc/decomp/world.h"

#include "bozo/recomp.h"

#include <cstdint>
#include <initializer_list>
#include <utility>

namespace dc::game
{
    using namespace decomp;

    // void AtraLight(): from 40 on the title's clock (0x1DF2530), the frame named 0x1DE0498 in the model at
    // 0x1DF22FC: its world position (from its matrix's translation) less the camera's (titleCamera, from 0x1DEFF9C,
    // its position at + 0x220), 12 higher; the light's direction is that, normalized and scaled by 500 / d^2 (d at
    // least 10), set into the point light (0x251B80) with a colour of (0.836, 0.977, 0.660, 0.5) x the pulse, which
    // rises by 2 a frame; then MGSetPLight.
    DC_OVERLAY_FUNCTION(title, 0x1dcd1d0, "AtraLight__Fv", void, AtraLight, ())
    {
        World &w = world();
        CCharacter &atra = opChara(g_machine.ram, 2);
        if (atra.motionFrame < 40.0f)
            return;
        const Pointer<CFrame> frame(CFrame_SearchFrame(atra.rootFrame, 0x1de0498));
        if (!frame)
            return;
        // The light: Atla's place less the camera's (12 lower), as long as 500 / the distance squared (10 at least).
        Local<FMatrix> placed;
        Local<FVector> own, at, camera, light;
        sceVu0CopyMatrix((&placed).address, frame.address + 0x1d0);
        own->x = placed->m30;
        own->y = placed->m31;
        own->z = placed->m32;
        CFrame_GetWorldPosition(frame.address, &at, &own);
        w.titleCamera = opChara(g_machine.ram, 0).rootFrame.address;
        sceVu0CopyVector((&camera).address, w.titleCamera + 0x220);
        const Float x = at->x - camera->x;
        const Float y = at->y - camera->y - 12.0f;
        const Float z = at->z - camera->z;
        light->x = x;
        light->y = y;
        light->z = z;
        Float distance = dptofp(sqrt(fptodp(x * x + y * y + z * z)));
        if (distance <= 10.0f)
            distance = 10.0f;
        const Float strength = Float(5.0f) * (Float(100.0f) / (distance * distance));
        sceVu0Normalize((&light).address, (&light).address);
        FMatrix &direction = titleLightMatrix();
        direction.m03 = light->x * strength;
        direction.m13 = light->y * strength;
        direction.m23 = light->z * strength;
        direction.m33 = 0.0f;
        // Its colour, pulsing.
        const Float phase = w.atraLightPhase;
        const Pointer<Float> colour(0x251bf0);
        colour[0] = 0.8359375f * phase;
        colour[1] = 0.9765625f * phase;
        colour[2] = 0.66015625f * phase;
        colour[3] = 0.5f * phase;
        w.atraLightPhase = phase + 2.0f;
        MGSetPLight(0x251b80, 0x251bc0);
    }

    // void DrawProcTitle(): the textures reloaded (ReloadTexture(packet 0, 1)); the ring (0x1DE0BD8), its 768 x 768
    // centred at (320, 224), at 384 x 384, turned by the spin, which steps back by gp - 0x7E0C (0.0005) a frame; the
    // logo (0x1DE0BE0) in two halves, (0, 0) 288 x 160 at (0, 80) and (288, 49) 64 x 160 at (288, 129), alpha 128;
    // "press start", (0, 208) 640 x 48 at (0, 366), at the fade's alpha, which rises by 1 every 60 frames to 128; the
    // textures reloaded again (22); DepthOfField(0x1DDBAB0's 3 floats, 3, 32, 0).
    DC_OVERLAY_FUNCTION(title, 0x1dd1800, "DrawProcTitle__Fv", void, DrawProcTitle, ())
    {
        Frame<0xb0> frame;
        Pointer<IntRect> intRect(frame + 0x20);
        Pointer<IntRect> intRect2(frame + 0x30);
        Pointer<IntRect> intRect3(frame + 0x40);
        Pointer<IntRect> intRect4(frame + 0x50);
        Pointer<IntRect> intRect5(frame + 0x60);
        Pointer<IntRect> intRect6(frame + 0x70);
        Pointer<IntRect> intRect7(frame + 0x80);
        Pointer<IntRect> intRect8(frame + 0x90);
        Pointer<FVector> vector(frame + 0xa0);
        World &w = world();
        CTextureManager_ReloadTexture(TexManager, 0, 1);
        *intRect2 = {0, 0, 768, 768};
        *intRect = {320, 224, 768, 768};
        int vif1Packet = GetVif1Packet();
        Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, 0x1de0bd8 /* "bg01" */, -1);
        set2DSprite5(vif1Packet, texture, intRect, intRect2, 384, 384, w.titleSpin);
        w.titleSpin -= 0.0005f;
        *intRect4 = {0, 0, 288, 160};
        *intRect3 = {0, 80, 288, 160};
        int vif1Packet2 = GetVif1Packet();
        set2DSprite3(vif1Packet2, CTextureManager_GetTexture2(TexManager, 0x1de0be0 /* "dc01" */, -1), intRect3, intRect4, 128);
        *intRect6 = {288, 49, 352, 160};
        *intRect5 = {288, 129, 352, 160};
        int vif1Packet3 = GetVif1Packet();
        set2DSprite3(vif1Packet3, CTextureManager_GetTexture2(TexManager, 0x1de0be0 /* "dc01" */, -1), intRect5, intRect6, 128);
        *intRect8 = {0, 208, 640, 48};
        *intRect7 = {0, 366, 640, 48};
        int vif1Packet4 = GetVif1Packet();
        Pointer<CTexture> texture2 = CTextureManager_GetTexture2(TexManager, 0x1de0be0 /* "dc01" */, -1);
        set2DSprite3(vif1Packet4, texture2, intRect7, intRect8, uint8_t(w.titleStartAlpha));
        w.titleStartWait++;
        if (w.titleStartWait >= 60)
        {
            w.titleStartAlpha++;
            if (w.titleStartAlpha >= 128)
                w.titleStartAlpha = 128;
        }
        CTextureManager_ReloadTexture(TexManager, 0, 22);
        Float z = asFloat(*Pointer<uint32_t>(0x1ddbab8));
        *vector.as<uint64_t>() = *Pointer<uint64_t>(0x1ddbab0);
        vector->z = z;
        DepthOfField(vector, 3, 32, 0);
    }
    // void DrawProcess() (0x1DC9E70, the title menu's): nothing once the fade (0x1E2E970) is at 128 (_dpfeq on its
    // rate as a double). The camera (0x1E2E680): its position and matrix, the sound's listener, a step, the view
    // matrix set. Then the mode's draw (0x1E2E9D8 below 10, the jump table at 0x1DDFF30): DrawProcA..I or
    // DrawProcTitle. Unless the mode is 9: with the menu shown, "press start"'s blink (0x1DDFF28, (0, 0) 256 x 32 at
    // (192, 360)) at its alpha, which steps by 2 (mod 128); the pad's 0xF0 buttons show or hide it, the blink back
    // to 0 when hidden. Last the frame before (MGGetFBuffBackTex: a GS TEX0 word the port gives as the same identity,
    // runtime/dc_native.cpp, no GS), as a CTexture, drawn over the screen, (0, 0) 640 x 448 from 640 x 224, alpha
    // 0x23. A VIF1 packet's end (sceVif1Pk*) after the view matrix is never run (its jump skips it), kept only for
    // the resumes: the port retires those builders, so reaching one throws.
    DC_OVERLAY_FUNCTION(title, 0x1dc9e70, "DrawProcess__Fv", void, DrawProcess_title, ())
    {
        Frame<0x190> frame;
        Pointer<FVector> pos(frame + 0x20);
        Pointer<FMatrix> cameraMatrix(frame + 0x30);
        Pointer<FMatrix> matrix(frame + 0x70);
        Pointer<FMatrix> matrix2(frame + 0xb0);
        Pointer<CTexture> texture2(frame + 0xf0);
        Pointer<IntRect> intRect(frame + 0x140);
        Pointer<IntRect> intRect2(frame + 0x150);
        Pointer<GsTex0Reg> gsTex0Reg(frame + 0x188);
        World &w = world();
        static constexpr int kDraws0[] = {0x1dcbd90, 0x1dccd20, 0x1dcdae0, 0x1dce480, 0x1dcebe0, 0x1dcf4a0,
            0x1dcfcf0, 0x1dd08e0, 0x1dd14c0, 0x1dd1800};
        // The modes' draws and their return sites.
        if (game_dpfeq(0x4060000000000000, fptodp(CDispFade_GetRate(DispFade_3))))
            return;
        CCamera_GetPos(MainCamera_4, pos);
        SndSetCamera(MainCamera_4);
        CCamera_GetCameraMatrix(MainCamera_4, cameraMatrix);
        CCameraFollow_Step(MainCamera_4, 1);
        sceVu0UnitMatrix(matrix2);
        sceVu0MulMatrix(matrix, matrix2, cameraMatrix);
        MGSetViewMatrix2(matrix, pos);
        int act = titleScript().act;
        if (uint32_t(act) < 10)
        {
            uint32_t n = *Pointer<uint32_t>(act * 4 + 0x1ddff30);
            jumpTable();
            // The table is the overlay's own: its targets are 0x1DC9F84 + 16 n, each calling the n-th draw.
            uint32_t n2 = (n - AddressOf(MainDungeonMap, parts[43].subOffsets[1].y).address) / 16u;
            if (n >= 0x1dc9f84 && n2 < 10 && !((n - AddressOf(MainDungeonMap, parts[43].subOffsets[1].y).address) % 16u))
                callAt<void>(uint32_t(kDraws0[int(n2)]), act);
        }
        if (titleScript().act != 9)
        {
            if (!w.titleBlinkStarted)
            {
                w.titleBlink = 0;
                w.titleBlinkStarted = 1;
            }
            if (w.titleMenuShown)
            {
                CTextureManager_ReloadTexture(TexManager, 0, 20);
                *intRect2 = {0, 0, 256, 32};
                *intRect = {192, 360, 256, 32};
                int vif1Packet = GetVif1Packet();
                Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, 0x1ddff28 /* "start2" */, -1);
                set2DSprite3(vif1Packet, texture, intRect, intRect2, uint8_t(w.titleBlink));
                w.titleBlink = (w.titleBlink + 2) & 127;
            }
            if (CGamePad_Down(GamePad, 240))
                w.titleMenuShown = w.titleMenuShown ^ 1;
            if (!w.titleMenuShown)
                w.titleBlink = 0;
        }
        MGGetFBuffBackTex(gsTex0Reg);
        CTexture_construct(texture2);
        texture2->tex0 = gsTex0Reg->value;
        set2DSprite6(0, texture2, Rect(0, 0, 640, 448), Rect(0, 0, 640, 224), 128, 128, 128, 35);
    }

    // void RollLight(float *at): on the title's steps 111..113 (0x1DE1B00), a light from a frame's world matrix (step
    // 111: the frame named at 0x1DDFE18 in the character model gp - 0x67FC picks; else the one named at 0x1DDFE10 in
    // the model at 0x1DFC22C). Steps 111 and 112: its direction is the frame's position, x and z less `at`'s,
    // normalized, colour 255. Step 113: a light rolling round the frame, its angle (from 0 on the first call) up 0.03
    // a frame and wrapped past pi; its direction (x + 25 sin a less `at`'s, y + 5, z + 25 cos a less `at`'s, in
    // doubles as the original's soft double library), colour 128. Copied into the light matrices (0x251B80,
    // 0x251BC0), the direction put in and MGSetPLight. The angle and its first-call byte left guest RAM for the native
    // world (world.h: rollLight...).
    DC_OVERLAY_FUNCTION(title, 0x1dc68f0, "RollLight__FPf", void, RollLight, (Pointer<Float> at2))
    {
        Frame<0x110> frame;
        Pointer<FMatrix> lWMatrix(frame + 0x40);
        Pointer<FMatrix> light2(frame + 0x80);
        Pointer<FMatrix> color2(frame + 0xc0);
        Pointer<FVector> direction(frame + 0x100);
        World &w = world();
        int step = opScript().step;
        if (step < 111)
            return;
        if (step >= 114)
            return;
        Pointer<CFrame> frame2;
        if (step == 111)
            frame2 = CFrame_SearchFrame(Cam[w.opDancerScene].rootFrame, 0x1ddfe18 /* "hikari" */);
        else
            frame2 = CFrame_SearchFrame(opChara(g_machine.ram, 11).rootFrame, 0x1ddfe10 /* "atrp" */);
        CFrame_GetLWMatrix(frame2, lWMatrix);
        int step2 = opScript().step;
        if (step2 != 113)
        {
            if (step2 == 112 || step2 == 111)
            {
                direction->x = lWMatrix->m30 - *at2;
                direction->y = lWMatrix->m31;
                direction->z = lWMatrix->m32 - at2[2];
                sceVu0Normalize(direction, direction);
                sceVu0CopyMatrix(light2, light);
                sceVu0CopyMatrix(color2, lightcolor);
                light2->m01 = direction->x;
                light2->m11 = direction->y;
                light2->m21 = direction->z;
                color2->m10 = 255.0f;
                color2->m11 = 255.0f;
                color2->m12 = 255.0f;
            }
        }
        else
        {
            if (!w.rollLightStarted)
            {
                w.rollLightAngle = 0.0f;
                w.rollLightStarted = 1;
            }
            Float rollLightAngle = w.rollLightAngle + 0.03f;
            w.rollLightAngle = rollLightAngle;
            if (rollLightAngle > 3.14f)
                w.rollLightAngle -= 6.28f;
            uint64_t dpmul2 = dpmul(0x4039000000000000, sin(fptodp(w.rollLightAngle)));
            uint64_t dpadd2 = dpadd(fptodp(lWMatrix->m30), dpmul2);
            direction->x = dptofp(dpsub(dpadd2, fptodp(*at2)));
            direction->y = dptofp(dpadd(0x4014000000000000, fptodp(lWMatrix->m31)));
            uint64_t dpmul3 = dpmul(0x4039000000000000, cos(fptodp(w.rollLightAngle)));
            uint64_t dpadd3 = dpadd(fptodp(lWMatrix->m32), dpmul3);
            direction->z = dptofp(dpsub(dpadd3, fptodp(at2[2])));
            sceVu0Normalize(direction, direction);
            sceVu0CopyMatrix(light2, light);
            sceVu0CopyMatrix(color2, lightcolor);
            light2->m01 = direction->x;
            light2->m11 = direction->y;
            light2->m21 = direction->z;
            color2->m10 = 128.0f;
            color2->m11 = 128.0f;
            color2->m12 = 128.0f;
        }
        MGSetPLight(light2, color2);
    }

    // void EffectAtraPrizum(): while the title shows Atla's prism (0x1DE1D6C), two angles (each from 0 on its first
    // call) turn 0.01 a frame, one up and one down, wrapped past pi, unless paused (opPause); the ambient light
    // at alpha 32, the alpha blend (gp - 0x7408's, its fields set: 3, 2, 3, 1) through setAlphaFlag, the textures sent
    // again. In the step 112 (0x70) the prism's frame (named at 0x1DDFE10 in the model at 0x1DFC22C) is drawn twice
    // as the character at 0x1E2D2E0 (stepped unless paused), turned by each angle about y; then the Seirei King
    // (0x1E2E490: stepped unless paused, drawn at alpha gp - 0x7D64's, and its second draw at the camera's position),
    // the blend and the ambient light back. The angles and their first-call bytes left guest RAM for the native world
    // (world.h: prizum...). GS: the blend goes through setAlphaFlag's GS alpha register value and ReloadTexture's
    // packet, as the original's; the port takes both natively.
    DC_OVERLAY_FUNCTION(title, 0x1dc6540, "EffectAtraPrizum__Fv", void, EffectAtraPrizum, ())
    {
        Frame<0xf0> frame;
        Pointer<FMatrix> matrix(frame + 0x30);
        Pointer<FVector> vector(frame + 0x60);
        Pointer<FVector> color2(frame + 0x70);
        Pointer<FVector> vector2(frame + 0x80);
        Pointer<FMatrix> matrix2(frame + 0x90);
        Pointer<FVector> vector3(frame + 0xd0);
        Pointer<GsAlphaReg> gsAlphaReg(frame + 0xe8);
        World &w = world();
        if (!opScript().actors[11].on)
            return;
        if (!w.prizumStarted1)
        {
            w.prizumAngle1 = 0.0f;
            w.prizumStarted1 = 1;
        }
        if (!w.prizumStarted2)
        {
            w.prizumAngle2 = 0.0f;
            w.prizumStarted2 = 1;
        }
        if (!w.opPause)
        {
            Float prizumAngle1 = w.prizumAngle1 + 0.01f;
            w.prizumAngle1 = prizumAngle1;
            if (prizumAngle1 > 3.14f)
                w.prizumAngle1 -= 6.28f;
            Float prizumAngle2 = w.prizumAngle2 - 0.01f;
            w.prizumAngle2 = prizumAngle2;
            if (prizumAngle2 < -3.14f)
                w.prizumAngle2 += 6.28f;
        }
        sceVu0CopyVector(color2, ambientlight);
        color2->w = 32.0f;
        MGSetAmbient(color2);
        gsAlphaReg->value = *mgAlpha;
        *gsAlphaReg.as<uint8_t>() = (*gsAlphaReg.as<uint8_t>() & -4) | 3;
        *gsAlphaReg.as<uint8_t>() = (*gsAlphaReg.as<uint8_t>() & -13) | 8;
        *gsAlphaReg.as<uint8_t>() = (*gsAlphaReg.as<uint8_t>() & -49) | 48;
        *gsAlphaReg.as<uint8_t>() = (*gsAlphaReg.as<uint8_t>() & -193) | 64;
        setAlphaFlag(0, gsAlphaReg);
        CTextureManager_ReloadTexture(TexManager, 0, 4);
        Pointer<CFrame> frame2 = CFrame_SearchFrame(opChara(g_machine.ram, 11).rootFrame, 0x1ddfe10 /* "atrp" */);
        if (frame2)
        {
            CFrame_GetLWMatrix(frame2, matrix);
            if (opScript().step == 112)
            {
                sceVu0CopyVector(vector2, vector);
                sceVu0UnitMatrix(matrix2);
                sceVu0RotMatrixY(matrix2, matrix2, w.prizumAngle1);
                sceVu0MulMatrix(matrix, matrix, matrix2);
                sceVu0CopyVector(vector, vector2);
                CFrame_SetTransMatrix(titleEffect().rootFrame, matrix);
                titleEffect().motionNo = 0;
                titleEffect().motionFlags = 0;
                titleEffect().motionOverride = -1.0f;
                if (!w.opPause)
                    CCharacter_Step(Effect);
                CCharacter_Draw(Effect);
                CFrame_GetLWMatrix(frame2, matrix);
                sceVu0CopyVector(vector2, vector);
                sceVu0UnitMatrix(matrix2);
                sceVu0RotMatrixY(matrix2, matrix2, w.prizumAngle2);
                sceVu0MulMatrix(matrix, matrix, matrix2);
                sceVu0CopyVector(vector, vector2);
                CFrame_SetTransMatrix(titleEffect().rootFrame, matrix);
                MGDraw(titleEffect().rootFrame);
            }
        }
        if (!w.opPause)
            CSeireiKing_Step(g_SeireiKing);
        CSeireiKing_Draw(g_SeireiKing, vector, 0.2f, 1);
        sceVu0CopyVector(vector3, w.opBScene + 544);
        CSeireiKing_Draw2(g_SeireiKing, OP_MainCamera, vector, vector3);
        setAlphaFlag(0, mgAlpha);
        MGSetAmbient(ambientlight);
    }
}
