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
        World &w = world();
        CTextureManager_ReloadTexture(TexManager, 0, 1);
        *Pointer<uint32_t>(frame + 0x30) = 0;
        *Pointer<uint32_t>(frame + 0x34) = 0;
        *Pointer<uint32_t>(frame + 0x38) = 768;
        *Pointer<uint32_t>(frame + 0x3c) = 768;
        *Pointer<uint32_t>(frame + 0x20) = 320;
        *Pointer<uint32_t>(frame + 0x24) = 224;
        *Pointer<uint32_t>(frame + 0x28) = 768;
        *Pointer<uint32_t>(frame + 0x2c) = 768;
        int vif1Packet = GetVif1Packet();
        int texture2 = CTextureManager_GetTexture2(TexManager, 0x1de0bd8 /* "bg01" */, -1);
        set2DSprite5(vif1Packet, texture2, frame + 0x20, frame + 0x30, 384, 384, w.titleSpin);
        w.titleSpin -= 0.0005f;
        *Pointer<uint32_t>(frame + 0x50) = 0;
        *Pointer<uint32_t>(frame + 0x54) = 0;
        *Pointer<uint32_t>(frame + 0x58) = 288;
        *Pointer<uint32_t>(frame + 0x5c) = 160;
        *Pointer<uint32_t>(frame + 0x40) = 0;
        *Pointer<uint32_t>(frame + 0x44) = 80;
        *Pointer<uint32_t>(frame + 0x48) = 288;
        *Pointer<uint32_t>(frame + 0x4c) = 160;
        int vif1Packet2 = GetVif1Packet();
        set2DSprite3(vif1Packet2, CTextureManager_GetTexture2(TexManager, 0x1de0be0 /* "dc01" */, -1), frame + 0x40, frame + 0x50, 128);
        *Pointer<uint32_t>(frame + 0x70) = 288;
        *Pointer<uint32_t>(frame + 0x74) = 49;
        *Pointer<uint32_t>(frame + 0x78) = 352;
        *Pointer<uint32_t>(frame + 0x7c) = 160;
        *Pointer<uint32_t>(frame + 0x60) = 288;
        *Pointer<uint32_t>(frame + 0x64) = 129;
        *Pointer<uint32_t>(frame + 0x68) = 352;
        *Pointer<uint32_t>(frame + 0x6c) = 160;
        int vif1Packet3 = GetVif1Packet();
        set2DSprite3(vif1Packet3, CTextureManager_GetTexture2(TexManager, 0x1de0be0 /* "dc01" */, -1), frame + 0x60, frame + 0x70, 128);
        *Pointer<uint32_t>(frame + 0x90) = 0;
        *Pointer<uint32_t>(frame + 0x94) = 208;
        *Pointer<uint32_t>(frame + 0x98) = 640;
        *Pointer<uint32_t>(frame + 0x9c) = 48;
        *Pointer<uint32_t>(frame + 0x80) = 0;
        *Pointer<uint32_t>(frame + 0x84) = 366;
        *Pointer<uint32_t>(frame + 0x88) = 640;
        *Pointer<uint32_t>(frame + 0x8c) = 48;
        int vif1Packet4 = GetVif1Packet();
        int texture22 = CTextureManager_GetTexture2(TexManager, 0x1de0be0 /* "dc01" */, -1);
        set2DSprite3(vif1Packet4, texture22, frame + 0x80, frame + 0x90, uint8_t(w.titleStartAlpha));
        w.titleStartWait++;
        if (w.titleStartWait >= 60)
        {
            w.titleStartAlpha++;
            if (w.titleStartAlpha >= 128)
                w.titleStartAlpha = 128;
        }
        CTextureManager_ReloadTexture(TexManager, 0, 22);
        Float f2 = asFloat(*Pointer<uint32_t>(0x1ddbab8));
        *Pointer<uint64_t>(frame + 0xa0) = *Pointer<uint64_t>(0x1ddbab0);
        *Pointer<uint32_t>(frame + 0xa0 + 8) = f2.bits;
        DepthOfField(frame + 0xa0, 3, 32, 0);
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
        World &w = world();
        static constexpr int kDraws0[] = {0x1dcbd90, 0x1dccd20, 0x1dcdae0, 0x1dce480, 0x1dcebe0, 0x1dcf4a0,
            0x1dcfcf0, 0x1dd08e0, 0x1dd14c0, 0x1dd1800};
        // The modes' draws and their return sites.
        if (game_dpfeq(0x4060000000000000, fptodp(CDispFade_GetRate(DispFade_3))))
            return;
        CCamera_GetPos(MainCamera_4, frame + 0x20);
        SndSetCamera(MainCamera_4);
        CCamera_GetCameraMatrix(MainCamera_4, frame + 0x30);
        CCameraFollow_Step(MainCamera_4, 1);
        sceVu0UnitMatrix(frame + 0xb0);
        sceVu0MulMatrix(frame + 0x70, frame + 0xb0, frame + 0x30);
        MGSetViewMatrix2(frame + 0x70, frame + 0x20);
        int act = titleScript().act;
        if (uint32_t(act) < 10)
        {
            uint32_t n = *Pointer<uint32_t>(act * 4 + 0x1ddff30);
            jumpTable();
            // The table is the overlay's own: its targets are 0x1DC9F84 + 16 n, each calling the n-th draw.
            uint32_t n2 = (n - 0x1dc9f84) / 16u;
            if (n >= 0x1dc9f84 && n2 < 10 && !((n - 0x1dc9f84) % 16u))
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
                *Pointer<uint32_t>(frame + 0x150) = 0;
                *Pointer<uint32_t>(frame + 0x154) = 0;
                *Pointer<uint32_t>(frame + 0x158) = 256;
                *Pointer<uint32_t>(frame + 0x15c) = 32;
                *Pointer<uint32_t>(frame + 0x140) = 192;
                *Pointer<uint32_t>(frame + 0x144) = 360;
                *Pointer<uint32_t>(frame + 0x148) = 256;
                *Pointer<uint32_t>(frame + 0x14c) = 32;
                int vif1Packet = GetVif1Packet();
                int texture2 = CTextureManager_GetTexture2(TexManager, 0x1ddff28 /* "start2" */, -1);
                set2DSprite3(vif1Packet, texture2, frame + 0x140, frame + 0x150, uint8_t(w.titleBlink));
                w.titleBlink = (w.titleBlink + 2) & 127;
            }
            if (CGamePad_Down(GamePad, 240))
                w.titleMenuShown = w.titleMenuShown ^ 1;
            if (!w.titleMenuShown)
                w.titleBlink = 0;
        }
        MGGetFBuffBackTex(frame + 0x188);
        CTexture_construct(frame + 0xf0);
        *Pointer<uint64_t>(frame + 0x118) = *Pointer<uint64_t>(frame + 0x188);
        *Pointer<uint32_t>(frame + 0x170) = 0;
        *Pointer<uint32_t>(frame + 0x174) = 0;
        *Pointer<uint32_t>(frame + 0x178) = 640;
        *Pointer<uint32_t>(frame + 0x17c) = 224;
        *Pointer<uint32_t>(frame + 0x160) = 0;
        *Pointer<uint32_t>(frame + 0x164) = 0;
        *Pointer<uint32_t>(frame + 0x168) = 640;
        *Pointer<uint32_t>(frame + 0x16c) = 448;
        set2DSprite6(0, frame + 0xf0, frame + 0x160, frame + 0x170, 128, 128, 128, 35);
    }

    // void RollLight(float *at): on the title's steps 111..113 (0x1DE1B00), a light from a frame's world matrix (step
    // 111: the frame named at 0x1DDFE18 in the character model gp - 0x67FC picks; else the one named at 0x1DDFE10 in
    // the model at 0x1DFC22C). Steps 111 and 112: its direction is the frame's position, x and z less `at`'s,
    // normalized, colour 255. Step 113: a light rolling round the frame, its angle (from 0 on the first call) up 0.03
    // a frame and wrapped past pi; its direction (x + 25 sin a less `at`'s, y + 5, z + 25 cos a less `at`'s, in
    // doubles as the original's soft double library), colour 128. Copied into the light matrices (0x251B80,
    // 0x251BC0), the direction put in and MGSetPLight. The angle and its first-call byte left guest RAM for the native
    // world (world.h: rollLight...).
    DC_OVERLAY_FUNCTION(title, 0x1dc68f0, "RollLight__FPf", void, RollLight, (int at2))
    {
        Frame<0x110> frame;
        World &w = world();
        int step2 = opScript().step;
        if (step2 < 111)
            return;
        if (step2 >= 114)
            return;
        int frame2;
        if (step2 == 111)
            frame2 = CFrame_SearchFrame(Cam[w.opDancerScene].rootFrame, 0x1ddfe18 /* "hikari" */);
        else
            frame2 = CFrame_SearchFrame(opChara(g_machine.ram, 11).rootFrame, 0x1ddfe10 /* "atrp" */);
        CFrame_GetLWMatrix(frame2, frame + 0x40);
        int step3 = opScript().step;
        if (step3 != 113)
        {
            if (step3 == 112 || step3 == 111)
            {
                *Pointer<uint32_t>(frame + 0x100) = (asFloat(*Pointer<uint32_t>(frame + 0x70)) - asFloat(*Pointer<uint32_t>(at2))).bits;
                *Pointer<uint32_t>(frame + 0x104) = *Pointer<uint32_t>(frame + 0x74);
                *Pointer<uint32_t>(frame + 0x108) = (asFloat(*Pointer<uint32_t>(frame + 0x78)) - asFloat(*Pointer<uint32_t>(at2 + 8))).bits;
                sceVu0Normalize(frame + 0x100, frame + 0x100);
                sceVu0CopyMatrix(frame + 0x80, light.address);
                sceVu0CopyMatrix(frame + 0xc0, lightcolor.address);
                *Pointer<uint32_t>(frame + 0x84) = *Pointer<uint32_t>(frame + 0x100);
                *Pointer<uint32_t>(frame + 0x94) = *Pointer<uint32_t>(frame + 0x104);
                *Pointer<uint32_t>(frame + 0xa4) = *Pointer<uint32_t>(frame + 0x108);
                *Pointer<uint32_t>(frame + 0xd0) = 0x437f0000;
                *Pointer<uint32_t>(frame + 0xd4) = 0x437f0000;
                *Pointer<uint32_t>(frame + 0xd8) = 0x437f0000;
            }
        }
        else
        {
            if (!w.rollLightStarted)
            {
                w.rollLightAngle = 0.0f;
                w.rollLightStarted = 1;
            }
            Float f2 = w.rollLightAngle + 0.03f;
            w.rollLightAngle = f2;
            if (f2 > 3.14f)
                w.rollLightAngle -= 6.28f;
            uint64_t dpmul2 = dpmul(0x4039000000000000, sin(fptodp(w.rollLightAngle)));
            uint64_t dpadd2 = dpadd(fptodp(asFloat(*Pointer<uint32_t>(frame + 0x70))), dpmul2);
            *Pointer<uint32_t>(frame + 0x100) = dptofp(dpsub(dpadd2, fptodp(asFloat(*Pointer<uint32_t>(at2))))).bits;
            *Pointer<uint32_t>(frame + 0x104) = dptofp(dpadd(0x4014000000000000, fptodp(asFloat(*Pointer<uint32_t>(frame + 0x74))))).bits;
            uint64_t dpmul3 = dpmul(0x4039000000000000, cos(fptodp(w.rollLightAngle)));
            uint64_t dpadd3 = dpadd(fptodp(asFloat(*Pointer<uint32_t>(frame + 0x78))), dpmul3);
            *Pointer<uint32_t>(frame + 0x108) = dptofp(dpsub(dpadd3, fptodp(asFloat(*Pointer<uint32_t>(at2 + 8))))).bits;
            sceVu0Normalize(frame + 0x100, frame + 0x100);
            sceVu0CopyMatrix(frame + 0x80, light.address);
            sceVu0CopyMatrix(frame + 0xc0, lightcolor.address);
            *Pointer<uint32_t>(frame + 0x84) = *Pointer<uint32_t>(frame + 0x100);
            *Pointer<uint32_t>(frame + 0x94) = *Pointer<uint32_t>(frame + 0x104);
            *Pointer<uint32_t>(frame + 0xa4) = *Pointer<uint32_t>(frame + 0x108);
            *Pointer<uint32_t>(frame + 0xd0) = 0x43000000;
            *Pointer<uint32_t>(frame + 0xd4) = 0x43000000;
            *Pointer<uint32_t>(frame + 0xd8) = 0x43000000;
        }
        MGSetPLight(frame + 0x80, frame + 0xc0);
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
        Pointer<FVector> vector(frame + 0x70);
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
            Float f2 = w.prizumAngle1 + 0.01f;
            w.prizumAngle1 = f2;
            if (f2 > 3.14f)
                w.prizumAngle1 -= 6.28f;
            Float f3 = w.prizumAngle2 - 0.01f;
            w.prizumAngle2 = f3;
            if (f3 < -3.14f)
                w.prizumAngle2 += 6.28f;
        }
        sceVu0CopyVector(vector.address, ambientlight.address);
        vector->w = 32.0f;
        MGSetAmbient(vector);
        gsAlphaReg->value = *mgAlpha;
        *Pointer<uint8_t>(gsAlphaReg.address) = (*Pointer<uint8_t>(gsAlphaReg.address) & -4) | 3;
        *Pointer<uint8_t>(gsAlphaReg.address) = (*Pointer<uint8_t>(gsAlphaReg.address) & -13) | 8;
        *Pointer<uint8_t>(gsAlphaReg.address) = (*Pointer<uint8_t>(gsAlphaReg.address) & -49) | 48;
        *Pointer<uint8_t>(gsAlphaReg.address) = (*Pointer<uint8_t>(gsAlphaReg.address) & -193) | 64;
        setAlphaFlag(0, gsAlphaReg);
        CTextureManager_ReloadTexture(TexManager, 0, 4);
        int frame2 = CFrame_SearchFrame(opChara(g_machine.ram, 11).rootFrame, 0x1ddfe10 /* "atrp" */);
        if (frame2)
        {
            CFrame_GetLWMatrix(frame2, frame + 0x30);
            if (opScript().step == 112)
            {
                sceVu0CopyVector(frame + 0x80, frame + 0x60);
                sceVu0UnitMatrix(frame + 0x90);
                sceVu0RotMatrixY(frame + 0x90, frame + 0x90, w.prizumAngle1);
                sceVu0MulMatrix(frame + 0x30, frame + 0x30, frame + 0x90);
                sceVu0CopyVector(frame + 0x60, frame + 0x80);
                CFrame_SetTransMatrix(titleEffect().rootFrame, frame + 0x30);
                titleEffect().motionNo = 0;
                titleEffect().motionFlags = 0;
                titleEffect().motionOverride = -1.0f;
                if (!w.opPause)
                    CCharacter_Step(Effect);
                CCharacter_Draw(Effect);
                CFrame_GetLWMatrix(frame2, frame + 0x30);
                sceVu0CopyVector(frame + 0x80, frame + 0x60);
                sceVu0UnitMatrix(frame + 0x90);
                sceVu0RotMatrixY(frame + 0x90, frame + 0x90, w.prizumAngle2);
                sceVu0MulMatrix(frame + 0x30, frame + 0x30, frame + 0x90);
                sceVu0CopyVector(frame + 0x60, frame + 0x80);
                CFrame_SetTransMatrix(titleEffect().rootFrame, frame + 0x30);
                MGDraw(titleEffect().rootFrame);
            }
        }
        if (!w.opPause)
            CSeireiKing_Step(g_SeireiKing);
        CSeireiKing_Draw(g_SeireiKing, frame + 0x60, 0.2f, 1);
        sceVu0CopyVector(frame + 0xd0, w.opBScene + 544);
        CSeireiKing_Draw2(g_SeireiKing, OP_MainCamera, frame + 0x60, frame + 0xd0);
        setAlphaFlag(0, mgAlpha);
        MGSetAmbient(ambientlight);
    }
}
