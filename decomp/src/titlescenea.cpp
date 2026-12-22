// The title menu's scene A (DrawProcA, a mode of DrawProcess): the point light's two matrices from their defaults
// (0x1DDB250, 0x251BC0), a storm's lightning (now and then at random, with one of six thunder sounds, and once when
// the player's character passes 20 on the first mode: the flash's frames and a brightness that lifts both lights'
// colours and falls by 2 a light each frame), on mode 2 the two characters doubled in size, the nine characters'
// steps, cloth and draws under the lit matrix, the map's first object (its camera step and its lightning frame or
// its random animation speed), the map's draw with the ambient and alpha, the fires (each with a point light ten
// times its colour) and the depth of field. Its five statics (the flash, the brightness, their first-call bytes, the
// once-only thunder) left guest RAM for the native world (world.h: titleFlash...).
// GS use, reported plainly: the texture groups go through ReloadTexture (with no packet, and once with
// GetVif1Packet's) and the alpha through setAlphaFlag's sceGsAlpha, GS-era calls the port runs natively.
#include "dc/decomp/ps2float.h"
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

    namespace
    {
        constexpr uint32_t kTextures = 0x1c75870, kReloadTexture = 0x133070, kRand = 0x1046f8, kSePlay = 0x15a6b0,
                           kLight = 0x251bc0, kSetPLight = 0x12dc20, kSetAmbient = 0x12dd00,
                           kSetAlpha = 0x15bc20, kFire = 0x1e2e980;
    }

    // void DrawProcA(): sp + 0x30 the light's matrix, + 0x70 the lit copy of 0x251BC0, + 0xB0 the lit copy of
    // 0x1DDB250, + 0xF0 the camera's position, + 0x100 the ambient, + 0x110 the camera's, + 0x128 the alpha.
    DC_OVERLAY_FUNCTION(title, 0x1dcbd90, "DrawProcA__Fv", void, DrawProcA, ())
    {
        Frame<0x140> frame;
        Pointer<GsAlphaFields> gsAlphaFields(frame + 0x128);
        World &w = world();
        int i = 0x1ddb250;
        int i2 = frame + 0x30;
        int i3 = 4;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            i += 16;
            i3--;
            *Pointer<Quad>(i2) = quad;
            i2 += 16;
        } while (turn(i3 > 0));
        sceVu0CopyMatrix(frame + 0x70, kLight);
        sceVu0CopyMatrix(frame + 0xb0, frame + 0x30);
        if (!w.titleFlashStarted)
        {
            w.titleFlash = 0;
            w.titleFlashStarted = 1;
        }
        if (!w.titleBrightStarted)
        {
            w.titleBright = 0;
            w.titleBrightStarted = 1;
        }
        if (!(rand() % 127))
        {
            w.titleBright = 254;
            w.titleFlash = 4;
            int n = rand() % 6;
            if (n < 6)
                SndSePlay(n + 67, -1, 0);
        }
        if (!titleScript().step && Cam_2[w.titleSceneSlot].motionFrame > 20.0f && !w.titleThunderOnce)
        {
            w.titleThunderOnce = 1;
            w.titleBright = 254;
            w.titleFlash = 4;
            SndSePlay(74, -1, 0);
        }
        for (int i4 = 0; turn(i4 < 4); i4++)
        {
            int titleBright = w.titleBright;
            Float f2 = Float(titleBright);
            if (asFloat(lightcolor[i4 * 4]) < f2)
                *Pointer<uint32_t>(i4 * 16 + (frame + 0) + 112) = f2.bits;
            Float f3 = Float(titleBright);
            if (asFloat(lightcolor[i4 * 4 + 1]) < f3)
                *Pointer<uint32_t>(i4 * 16 + (frame + 0) + 116) = f3.bits;
            Float f4 = Float(titleBright);
            if (asFloat(lightcolor[i4 * 4 + 2]) < f4)
                *Pointer<uint32_t>(i4 * 16 + (frame + 0) + 120) = f4.bits;
            Float f5 = Float(titleBright);
            if (asFloat(*Pointer<uint32_t>(i4 * 16 + (frame + 0) + 48)) < f5)
                *Pointer<uint32_t>(i4 * 16 + (frame + 0) + 176) = f5.bits;
            Float f6 = Float(titleBright);
            if (asFloat(*Pointer<uint32_t>(i4 * 16 + (frame + 0) + 52)) < f6)
                *Pointer<uint32_t>(i4 * 16 + (frame + 0) + 180) = f6.bits;
            Float f7 = Float(titleBright);
            if (asFloat(*Pointer<uint32_t>(i4 * 16 + (frame + 0) + 56)) < f7)
                *Pointer<uint32_t>(i4 * 16 + (frame + 0) + 184) = f7.bits;
            if (titleBright >= 3)
                w.titleBright -= 2;
        }
        if (titleScript().step == 2)
        {
            CCharacter_SetScale2(AddressOf(UraEventMan, events[41].frame), 2.0f, 2.0f, 2.0f);
            CCharacter_SetScale2(AddressOf(MainMonstorUnit, baseModels[0].charas[0].motionKeyStart[4]), 2.0f, 2.0f, 2.0f);
        }
        for (int i4 = 0; turn(i4 < 9); i4++)
        {
            if (g_CScript_2->actors[i4].on)
            {
                CTextureManager_ReloadTexture(TexManager, 0, CharaTex_2->texSlot[i4]);
                int n = (Chara_3 + i4).address;
                CCharacter_Step(n);
                CCharacter_ClothStep(n, 0);
                MGSetPLight(light, frame + 0xb0);
                CCharacter_Draw(n);
            }
        }
        MGSetPLight(light, frame + 0x70);
        CTextureManager_ReloadTexture(TexManager, 0, 10);
        int object = CMap_GetObject(OP_GroundMap, 0);
        CCamera_GetPos(MainCamera_4, frame + 0xf0);
        callAt<void>(*Pointer<uint32_t>(*Pointer<uint32_t>(object + 160) + 20), object, int(frame + 0xf0));
        if (w.titleFlash)
            callAt<void>(*Pointer<uint32_t>(*Pointer<uint32_t>(object + 160) + 144), object, int(0x1de02c8 /* "inazuma" */), 1);
        else
        {
            callAt<void>(*Pointer<uint32_t>(*Pointer<uint32_t>(object + 160) + 144), object, int(0x1de02c8 /* "inazuma" */), 0);
            int rand2 = rand();
            int opObjAnimeCount = w.opObjAnimeCount;
            opObjAnimes(g_machine.ram, uint32_t(opObjAnimeCount - 1)).speed[0] = Float(rand2 % 10) / 10.0f;
            ObjAnimePlay(OP_AnimeSeq + (opObjAnimeCount - 1));
        }
        int titleFlash = w.titleFlash;
        if (titleFlash > 0)
            w.titleFlash = titleFlash - 1;
        *Pointer<Quad>(frame + 0x100) = *Pointer<Quad>(0x1ddb290);
        MGSetAmbient(frame + 0x100);
        Pointer<GsAlphaReg>(gsAlphaFields.address)->value = *mgAlpha;
        // The sceGsAlpha's first byte: A 0, B 2, C 0, D 1.
        gsAlphaFields->blend &= -4;
        gsAlphaFields->blend = (gsAlphaFields->blend & -13) | 8;
        gsAlphaFields->blend &= -49;
        gsAlphaFields->blend = (gsAlphaFields->blend & -193) | 64;
        setAlphaFlag(0, gsAlphaFields);
        callAt<void>(*Pointer<uint32_t>(*Pointer<uint32_t>(object + 160) + 148), object);
        MGSetAmbient(ambientlight);
        setAlphaFlag(0, mgAlpha);
        CTextureManager_ReloadTexture(TexManager, 0, 10);
        CMap_Draw(OP_BuildingMap);
        CTextureManager_ReloadTexture(TexManager, GetVif1Packet(), 0);
        w.titleCamera = Cam_2[w.titleSceneSlot].rootFrame.address;
        sceVu0CopyVector(frame + 0x110, w.titleCamera + 544);
        CFireOmni_FireStep(g_CFire_4);
        CFireOmni_FireCreate(g_CFire_4);
        for (int i4 = 0; turn(i4 < w.opObjCount); i4++)
        {
            Float z = Member(FVector, z, uint32_t((OP_FirePosition + (i4 * 16 + 8)).address));
            Float y4 = Member(FVector, y, uint32_t((OP_FirePosition + (i4 * 16 + 4)).address));
            titleFire().posX = 10.0f * (OP_FirePosition + i4 * 16).as<FVector>()->x;
            titleFire().posY = 10.0f * y4;
            titleFire().posZ = 10.0f * z;
            titleFire().posW = 1.0f;
            CFireOmni_DrawFire(g_CFire_4, 1, 1, MainCamera_4, frame + 0x110, Element(OpFires, size, (OP_FireScale + i4 * 4).address), 15, 15.0f);
        }
        CTextureManager_ReloadTexture(TexManager, 0, 22);
        Float f2 = asFloat(*Pointer<uint32_t>(0x1ddb2a8));
        *Pointer<uint64_t>(frame + 0x130) = *Pointer<uint64_t>(0x1ddb2a0);
        *Pointer<uint32_t>(frame + 0x130 + 8) = f2.bits;
        DepthOfField(frame + 0x130, 3, 32, 0);
    }

    // void InitProcA(): the title's scene A set up: its camera (titleCamera), models and lights.
    DC_OVERLAY_FUNCTION(title, 0x1dcb560, "InitProcA__Fv", void, InitProcA, ())
    {
        Frame<0x2a0> frame;
        Pointer<TitleInitProcAFrame> titleInitProcAFrame(frame + 0x0);
        Pointer<FrameAttributes> frameAttributes(frame + 0x110);
        Pointer<FrameAttributes> frameAttributes2(frame + 0x170);
        Pointer<FrameAttributes> frameAttributes3(frame + 0x1d0);
        Pointer<FVector3> vector3(frame + 0x260);
        Pointer<FVector3> vector32(frame + 0x270);
        Pointer<FVector3> vector33(frame + 0x280);
        Pointer<FVector3> vector34(frame + 0x290);
        World &w = world();
        wait_now_loading_vsync();
        int i = 0x1ddb190;
        int i2 = frame + 0x60;
        int i3 = 9;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            i += 16;
            i3--;
            *Pointer<Quad>(i2) = quad;
            i2 += 16;
        } while (turn(i3 > 0));
        titleInitProcAFrame->textures[2].name = GetPackFile2(w.readBuffer, 0x1de0210 /* "start.img" */, 0);
        titleInitProcAFrame->textures[3].name = GetPackFile2(w.readBuffer, 0x1de0220 /* "effect.img" */, 0);
        titleInitProcAFrame->textures[4].name = GetPackFile2(w.readBuffer, 0x1de0230 /* "c01d01.img" */, 0);
        titleInitProcAFrame->textures[5].name = GetPackFile2(w.readBuffer, 0x1de0240 /* "c12a01.img" */, 0);
        titleInitProcAFrame->textures[6].name = GetPackFile2(w.readBuffer, 0x1de0250 /* "c08a01.img" */, 0);
        titleInitProcAFrame->textures[7].name = GetPackFile2(w.readBuffer, 0x1de0260 /* "c09a01.img" */, 0);
        titleInitProcAFrame->textures[8].name = GetPackFile2(w.readBuffer, 0x1de0270 /* "e04a01.img" */, 0);
        titleInitProcAFrame->textures[9].name = GetPackFile2(w.readBuffer, 0x1de0280 /* "s1401.img" */, 0);
        titleInitProcAFrame->textures[10].name = GetPackFile2(w.readBuffer, 0x1de0290 /* "e01s01.img" */, 0);
        CTextureManager_Initialize(TexManager, 16352);
        CTextureManager_LoadTextureBlock2(TexManager, -1, frame + 0x60);
        titleCharaTex().texSlot[0] = 1;
        titleCharaTex().texSlot[1] = 2;
        titleCharaTex().texSlot[2] = 3;
        titleCharaTex().texSlot[3] = 4;
        titleCharaTex().texSlot[4] = 5;
        titleCharaTex().texSlot[5] = 5;
        titleCharaTex().texSlot[6] = 5;
        titleCharaTex().texSlot[7] = 5;
        titleCharaTex().texSlot[8] = 5;
        wait_now_loading_vsync();
        Float name4 = asFloat(sceneAPackNames().name4);
        *Pointer<Quad>(frame + 0xf0) = *Pointer<Quad>(0x1ddb220);
        titleInitProcAFrame->packNames[4] = name4.bits;
        charaDataBuffer().used = 0;
        for (int i4 = 0; turn(i4 < 4); i4++)
        {
            CCharacter_LoadPackData(Chara_3 + i4, w.readBuffer, titleInitProcAFrame->packNames[i4], CharaDataBuffer_2, 0);
            CFrameAttr_construct(frameAttributes);
            frameAttributes->scissor = 0;
            CFrame_SetAttr(Chara_3[i4].rootFrame, frameAttributes, 1, 4);
            Chara_3[i4].motionFrame = 1.0f;
            Chara_3[i4].motionSpeed = 0.05f;
            Chara_3[i4].stepMotion = 0;
            Chara_3[i4].lastMotion = 0;
        }
        opChara(g_machine.ram, 2).motionFrame = 10.0f;
        opChara(g_machine.ram, 3).motionFrame = 10.0f;
        opChara(g_machine.ram, 0).clothWind = Wind_4.address;
        CCharacter_FootSoundEnable(Chara_3 + 1, 0);
        for (int i4 = 4; turn(i4 < 9); i4++)
        {
            int n = (Chara_3 + i4).address;
            CCharacter_LoadPackData(n, w.readBuffer, titleInitProcAFrame->packNames[4], CharaDataBuffer_2, 0);
            CFrameAttr_construct(frameAttributes2);
            frameAttributes2->scissor = 0;
            CFrame_SetAttr(Chara_3[i4].rootFrame, frameAttributes2, 1, 4);
            Chara_3[i4].motionSpeed = 0.05f;
            Chara_3[i4].stepMotion = 0;
            Chara_3[i4].lastMotion = 0;
            CCharacter_SetScale2(n, 5.0f, 5.0f, 5.0f);
        }
        opChara(g_machine.ram, 4).motionFrame = 1.0f;
        opChara(g_machine.ram, 5).motionFrame = 4.0f;
        opChara(g_machine.ram, 6).motionFrame = 8.0f;
        opChara(g_machine.ram, 7).motionFrame = 12.0f;
        opChara(g_machine.ram, 8).motionFrame = 16.0f;
        w.titleCamera = opChara(g_machine.ram, 0).rootFrame.address;
        wait_now_loading_vsync();
        w.opObjCount = 0;
        w.opObjAnimeCount = 0;
        mapDataBuffer().used = 0;
        CMap_Initialize(OP_GroundMap);
        CMap_Initialize(OP_BuildingMap);
        CMap_Initialize(OP_BuildingMap2);
        CFrameAttr_construct(frameAttributes3);
        int loadMDSFile2 = LoadMDSFile2(GetPackFile2(w.readBuffer, 0x1de02a0 /* "s1402.mds" */, 0), MapDataBuffer, 2, 0, 0);
        frameAttributes3->renderByte = 1;
        CFrame_SetAttr(loadMDSFile2, frameAttributes3, 1, 64);
        SetFrameAttr(loadMDSFile2, 1);
        Pointer<CMapObject> setObject(CMap_SetObject(OP_GroundMap, loadMDSFile2, 0, 0));
        vector3->x = 0.0f;
        vector3->y = 0.0f;
        vector3->z = 0.0f;
        callAt<void>(setObject->vtable->setPositionVec, int(setObject.address), int(vector3.address));
        vector32->x = 0.0f;
        vector32->y = 0.0f;
        vector32->z = 0.0f;
        callAt<void>(setObject->vtable->setRotationVec, int(setObject.address), int(vector32.address));
        titleInitProcAFrame->animeStart.x = 0.0f;
        titleInitProcAFrame->animeStart.y = 0.0f;
        titleInitProcAFrame->animeStart.z = 0.0f;
        titleInitProcAFrame->animeSpeed.x = 0.0f;
        titleInitProcAFrame->animeSpeed.y = 0.015f;
        titleInitProcAFrame->animeSpeed.z = 0.0f;
        SetObjAnime(0x1de02b0 /* "tenkyu" */, loadMDSFile2, frame + 0x230, frame + 0x240);
        titleInitProcAFrame->animeStart.x = 0.0f;
        titleInitProcAFrame->animeStart.y = 0.0f;
        titleInitProcAFrame->animeStart.z = 0.0f;
        titleInitProcAFrame->animeSpeed.x = 0.015f;
        titleInitProcAFrame->animeSpeed.y = 0.0f;
        titleInitProcAFrame->animeSpeed.z = 0.0f;
        SetObjAnime(0x1de02b8 /* "tenkyu2" */, loadMDSFile2, frame + 0x230, frame + 0x240);
        titleInitProcAFrame->animeStart.x = 0.0f;
        titleInitProcAFrame->animeStart.y = 0.0f;
        titleInitProcAFrame->animeStart.z = 0.0f;
        titleInitProcAFrame->animeSpeed.x = 0.05f;
        titleInitProcAFrame->animeSpeed.y = 0.0f;
        titleInitProcAFrame->animeSpeed.z = 0.0f;
        SetObjAnime(0x1de02c0 /* "tenkyu3" */, loadMDSFile2, frame + 0x230, frame + 0x240);
        titleInitProcAFrame->animeStart.x = 0.0f;
        titleInitProcAFrame->animeStart.y = 0.0f;
        titleInitProcAFrame->animeStart.z = 0.0f;
        titleInitProcAFrame->animeSpeed.x = 1.0f;
        titleInitProcAFrame->animeSpeed.y = 0.015f;
        titleInitProcAFrame->animeSpeed.z = 0.0f;
        SetObjAnime(0x1de02c8 /* "inazuma" */, loadMDSFile2, frame + 0x230, frame + 0x240);
        int loadMDSFile22 = LoadMDSFile2(GetPackFile2(w.readBuffer, 0x1de02d0 /* "s1401.mds" */, 0), MapDataBuffer, 2, 0, 0);
        CFrame_SetAttr(loadMDSFile22, frameAttributes3, 1, 64);
        SetFrameAttr(loadMDSFile22, 1);
        Pointer<CMapObject> setObject2(CMap_SetObject(OP_BuildingMap, loadMDSFile22, 0, 0));
        vector33->x = 0.0f;
        vector33->y = 0.0f;
        vector33->z = 0.0f;
        callAt<void>(setObject2->vtable->setPositionVec, int(setObject2.address), int(vector33.address));
        vector34->x = 0.0f;
        vector34->y = 0.0f;
        vector34->z = 0.0f;
        callAt<void>(setObject2->vtable->setRotationVec, int(setObject2.address), int(vector34.address));
        wait_now_loading_vsync();
        pathDataBuffer().used = 0;
        w.titleSceneSlot = -1;
        *Pointer<Quad>(frame + 0x250) = *Pointer<Quad>(0x1ddb240);
        int i4 = 0;
        for (;;)
        {
            if (i4 >= 4)
            {
                wait_now_loading_vsync();
                OPAnalyz(0x1de02e0 /* "sim:rmdat/rmdat1.cfg" */);
                OPMdsLoad();
                return;
            }
            loopTurned();
            CCharacter_LoadPackData(Cam_2 + i4, w.readBuffer, titleInitProcAFrame->packNames2[i4], PathDataBuffer, 0);
            Cam_2[i4].motionFrame = 1.0f;
            Cam_2[i4].motionSpeed = 1.0f;
            Cam_2[i4].stepMotion = 0;
            Cam_2[i4].lastMotion = 0;
            Cam_2[i4].motionCamera = MainCamera_4.as<decomp::CCamera>();
            i4++;
        }
    }
    DC_OVERLAY_WAITS(title, 0x1dcb560);

    // void DrawProcB(): the title's scene B drawn.
    DC_OVERLAY_FUNCTION(title, 0x1dccd20, "DrawProcB__Fv", void, DrawProcB, ())
    {
        Frame<0x100> frame;
        World &w = world();
        CTextureManager_ReloadTexture(TexManager, 0, 10);
        CMap_Draw(OP_GroundMap);
        CMap_Draw(OP_BuildingMap);
        WaterProcess_title();
        CTextureManager_ReloadTexture(TexManager, 0, 23);
        Pointer<CTexture> texture2(CTextureManager_GetTexture2(TexManager, 0x1de0488 /* "shadow_buff" */, -1));
        MGBeginDrawShadow(int(texture2->tex0));
        for (int i = 0; turn(i < 9); i++)
        {
            if (g_CScript_2->actors[i].on)
            {
                int n = (Chara_3 + i).address;
                CCharacter_ShadowStep(n);
                CCharacter_DrawShadow(n);
            }
        }
        MGEndDrawShadow(52);
        for (int i = 0; turn(i < 9); i++)
        {
            if (g_CScript_2->actors[i].on)
            {
                sceVu0CopyMatrix(frame + 0x50, light.address);
                sceVu0CopyMatrix(frame + 0x90, lightcolor.address);
                if (!i && titleScript().step == 6)
                    AtraLight();
                CTextureManager_ReloadTexture(TexManager, 0, CharaTex_2->texSlot[i]);
                int n = (Chara_3 + i).address;
                CCharacter_TextureAnime(n, CharaTex_2->texSlot[i]);
                CCharacter_Step(n);
                CCharacter_ClothStep(n, 0);
                CCharacter_Draw(n);
                sceVu0CopyMatrix(light.address, frame + 0x50);
                sceVu0CopyMatrix(lightcolor.address, frame + 0x90);
                MGSetPLight(light, lightcolor);
            }
        }
        CTextureManager_ReloadTexture(TexManager, GetVif1Packet(), 0);
        if (titleScript().step == 4)
        {
            sceVu0CopyVector(frame + 0xd0, int(AddressOf(opChara(g_machine.ram, 0).rootFrame, posX).address));
            CRunEffect_Lighting(CRunFx, 1);
            int fptosi2 = fptosi(opChara(g_machine.ram, 0).motionFrame);
            if ((fptosi2 >= 73 && fptosi2 < 74) || (fptosi2 >= 83 && fptosi2 < 84))
                CRunEffect_Set(CRunFx, frame + 0xd0);
            CRunEffect_Step(CRunFx);
            CRunEffect_Draw(CRunFx);
        }
        w.titleCamera = Cam_2[w.titleSceneSlot].rootFrame.address;
        sceVu0CopyVector(frame + 0xe0, w.titleCamera + 544);
        CFireOmni_FireStep(g_CFire_4);
        CFireOmni_FireCreate(g_CFire_4);
        int i = 0;
        for (;;)
        {
            if (i >= w.opObjCount)
            {
                CTextureManager_ReloadTexture(TexManager, 0, 22);
                *Pointer<uint64_t>(frame + 0xf8) = *Pointer<uint64_t>(0x2a2280);
                DepthOfField(frame + 0xf8, 2, 32, 0);
                return;
            }
            loopTurned();
            Float f2 = Member(FVector, z, uint32_t((OP_FirePosition + (i * 16 + 8)).address)) / 10.0f;
            Float f3 = Member(FVector, y, uint32_t((OP_FirePosition + (i * 16 + 4)).address)) / 10.0f;
            titleFire().posX = 10.0f * ((OP_FirePosition + i * 16).as<FVector>()->x / 10.0f);
            titleFire().posY = 10.0f * f3;
            titleFire().posZ = 10.0f * f2;
            titleFire().posW = 1.0f;
            CFireOmni_DrawFire(g_CFire_4, 1, 1, MainCamera_4, frame + 0xe0, Element(OpFires, size, (OP_FireScale + i * 4).address), 3, 15.0f);
            i++;
        }
    }

    // void DrawProcC(): the title's scene C drawn.
    DC_OVERLAY_FUNCTION(title, 0x1dcdae0, "DrawProcC__Fv", void, DrawProcC, ())
    {
        Frame<0x60> frame;
        World &w = world();
        CTextureManager_ReloadTexture(TexManager, 0, 10);
        for (int i = 0; turn(i < 26); i++)
            callAt<void>(OP_NornMapObj[i].vtable->draw, int((OP_NornMapObj + i).address));
        WaterProcess_title();
        CTextureManager_ReloadTexture(TexManager, 0, 23);
        Pointer<CTexture> texture2(CTextureManager_GetTexture2(TexManager, 0x1de0488 /* "shadow_buff" */, -1));
        MGBeginDrawShadow(int(texture2->tex0));
        for (int i = 0; turn(i < 9); i++)
        {
            if (g_CScript_2->actors[i].on)
            {
                int n = (Chara_3 + i).address;
                CCharacter_ShadowStep(n);
                CCharacter_DrawShadow(n);
            }
        }
        MGEndDrawShadow(52);
        for (int i = 0; turn(i < 9); i++)
        {
            if (g_CScript_2->actors[i].on)
            {
                CTextureManager_ReloadTexture(TexManager, 0, CharaTex_2->texSlot[i]);
                int n = (Chara_3 + i).address;
                CCharacter_Step(n);
                CCharacter_ClothStep(n, 0);
                CCharacter_Draw(n);
            }
        }
        CTextureManager_ReloadTexture(TexManager, GetVif1Packet(), 0);
        w.titleCamera = Cam_2[w.titleSceneSlot].rootFrame.address;
        sceVu0CopyVector(frame + 0x40, w.titleCamera + 544);
        CFireOmni_FireStep(g_CFire_4);
        CFireOmni_FireCreate(g_CFire_4);
        int i = 0;
        for (;;)
        {
            if (i >= w.opObjCount)
            {
                CTextureManager_ReloadTexture(TexManager, 0, 22);
                *Pointer<uint64_t>(frame + 0x58) = *Pointer<uint64_t>(0x2a2288);
                DepthOfField(frame + 0x58, 2, 32, 0);
                return;
            }
            loopTurned();
            Float f2 = Member(FVector, z, uint32_t((OP_FirePosition + (i * 16 + 8)).address)) / 10.0f;
            Float f3 = Member(FVector, y, uint32_t((OP_FirePosition + (i * 16 + 4)).address)) / 10.0f;
            titleFire().posX = 10.0f * ((OP_FirePosition + i * 16).as<FVector>()->x / 10.0f);
            titleFire().posY = 10.0f * f3;
            titleFire().posZ = 10.0f * f2;
            titleFire().posW = 1.0f;
            CFireOmni_DrawFire(g_CFire_4, 1, 1, MainCamera_4, frame + 0x40, Element(OpFires, size, (OP_FireScale + i * 4).address), 2, 15.0f);
            i++;
        }
    }

    // void DrawProcH(): the title's scene H drawn.
    DC_OVERLAY_FUNCTION(title, 0x1dd08e0, "DrawProcH__Fv", void, DrawProcH, ())
    {
        Frame<0x60> frame;
        World &w = world();
        CTextureManager_ReloadTexture(TexManager, 0, 10);
        CMap_Draw(OP_GroundMap);
        CMap_Draw(OP_BuildingMap);
        if (titleScript().actors[3].on)
        {
            CTextureManager_ReloadTexture(TexManager, 0, titleCharaTex().texSlot[3]);
            CCharacter_Step(Chara_3 + 3);
            CCharacter_ClothStep(Chara_3 + 3, 0);
            CCharacter_Draw(Chara_3 + 3);
        }
        CTextureManager_ReloadTexture(TexManager, 0, 23);
        Pointer<CTexture> texture2(CTextureManager_GetTexture2(TexManager, 0x1de0488 /* "shadow_buff" */, -1));
        MGBeginDrawShadow(int(texture2->tex0));
        for (int i = 0; turn(i < 9); i++)
        {
            if (g_CScript_2->actors[i].on)
            {
                int n = (Chara_3 + i).address;
                CCharacter_ShadowStep(n);
                CCharacter_DrawShadow(n);
            }
        }
        MGEndDrawShadow(52);
        for (int i = 0; turn(i < 9); i++)
        {
            if (i != 3 && g_CScript_2->actors[i].on)
            {
                CTextureManager_ReloadTexture(TexManager, 0, CharaTex_2->texSlot[i]);
                int n = (Chara_3 + i).address;
                CCharacter_Step(n);
                CCharacter_ClothStep(n, 0);
                CCharacter_Draw(n);
            }
        }
        CTextureManager_ReloadTexture(TexManager, GetVif1Packet(), 0);
        w.titleCamera = Cam_2[w.titleSceneSlot].rootFrame.address;
        sceVu0CopyVector(frame + 0x40, w.titleCamera + 544);
        CFireOmni_FireStep(g_CFire_4);
        CFireOmni_FireCreate(g_CFire_4);
        int i = 0;
        for (;;)
        {
            if (i >= w.opObjCount)
            {
                CTextureManager_ReloadTexture(TexManager, 0, 22);
                *Pointer<uint64_t>(frame + 0x58) = *Pointer<uint64_t>(0x2a22c0);
                DepthOfField(frame + 0x58, 2, 32, 0);
                return;
            }
            loopTurned();
            Float f2 = Member(FVector, z, uint32_t((OP_FirePosition + (i * 16 + 8)).address)) / 10.0f;
            Float f3 = Member(FVector, y, uint32_t((OP_FirePosition + (i * 16 + 4)).address)) / 10.0f;
            titleFire().posX = 10.0f * ((OP_FirePosition + i * 16).as<FVector>()->x / 10.0f);
            titleFire().posY = 10.0f * f3;
            titleFire().posZ = 10.0f * f2;
            titleFire().posW = 1.0f;
            CFireOmni_DrawFire(g_CFire_4, 1, 1, MainCamera_4, frame + 0x40, Element(OpFires, size, (OP_FireScale + i * 4).address), 3, 15.0f);
            i++;
        }
    }

    // void SetObjAnime(char *, CFrameVu1 *, float *, float *): an object's animation set (opObjAnimeCount).
    DC_OVERLAY_FUNCTION(title, 0x1dcaec0, "SetObjAnime__FPcP9CFrameVu1PfPf", void, SetObjAnime, (int a0, int a1, Pointer<FVector> a2, Pointer<FVector> a3))
    {
        World &w = world();
        int opObjAnimeCount = w.opObjAnimeCount;
        OBJ_ANIME_SEQ_Initialize(OP_AnimeSeq + opObjAnimeCount);
        int opObjAnimeCount2 = w.opObjAnimeCount;
        OP_AnimeSeq[opObjAnimeCount2].type = 0;
        OP_AnimeSeq[opObjAnimeCount2].mode = 0;
        OP_AnimeSeq[opObjAnimeCount2].start[0] = a2->x;
        OP_AnimeSeq[opObjAnimeCount2].start[1] = a2->y;
        OP_AnimeSeq[opObjAnimeCount2].start[2] = a2->z;
        OP_AnimeSeq[opObjAnimeCount2].speed[0] = a3->x;
        OP_AnimeSeq[opObjAnimeCount2].speed[1] = a3->y;
        OP_AnimeSeq[opObjAnimeCount2].speed[2] = a3->z;
        strcpy((OP_AnimeSeq + opObjAnimeCount2).address, a0);
        int opObjAnimeCount3 = w.opObjAnimeCount;
        InitObjAnime(a1, OP_AnimeSeq + opObjAnimeCount3);
        w.opObjAnimeCount++;
    }

    // void InitProcB(): the title's scene B set up: its objects (opObjCount, opObjAnimeCount), its slot
    // (titleSceneSlot), models and camera.
    DC_OVERLAY_FUNCTION(title, 0x1dcc570, "InitProcB__Fv", void, InitProcB, ())
    {
        Frame<0x240> frame;
        Pointer<TitleInitProcBFrame> titleInitProcBFrame(frame + 0x0);
        Pointer<FrameAttributes> frameAttributes(frame + 0xf0);
        Pointer<FrameAttributes> frameAttributes2(frame + 0x150);
        Pointer<FVector3> vector3(frame + 0x200);
        Pointer<FVector3> vector32(frame + 0x210);
        Pointer<FVector3> vector33(frame + 0x220);
        Pointer<FVector3> vector34(frame + 0x230);
        World &w = world();
        int i = 0x1ddb2b0;
        int i2 = frame + 0x30;
        int i3 = 5;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            Quad quad2 = *Pointer<Quad>(i + 16);
            i += 32;
            i3--;
            *Pointer<Quad>(i2) = quad;
            *Pointer<Quad>(i2 + 16) = quad2;
            i2 += 32;
        } while (turn(i3 > 0));
        *Pointer<uint64_t>(i2) = *Pointer<uint64_t>(i);
        titleInitProcBFrame->textures[4].name = GetPackFile2(w.readBuffer, 0x1de0210 /* "start.img" */, 0);
        titleInitProcBFrame->textures[5].name = GetPackFile2(w.readBuffer, 0x1de0220 /* "effect.img" */, 0);
        titleInitProcBFrame->textures[6].name = GetPackFile2(w.readBuffer, 0x1de03a8 /* "d01m01.img" */, 0);
        titleInitProcBFrame->textures[7].name = GetPackFile2(w.readBuffer, 0x1de0230 /* "c01d01.img" */, 0);
        titleInitProcBFrame->textures[8].name = GetPackFile2(w.readBuffer, 0x1de03b8 /* "e01a01.img" */, 0);
        titleInitProcBFrame->textures[9].name = GetPackFile2(w.readBuffer, 0x1de03c8 /* "saget.img" */, 0);
        titleInitProcBFrame->textures[10].name = GetPackFile2(w.readBuffer, 0x1de03d8 /* "d01etc.img" */, 0);
        titleInitProcBFrame->textures[11].name = GetPackFile2(w.readBuffer, 0x1de03e8 /* "rm04ex.img" */, 0);
        titleInitProcBFrame->textures[12].name = GetPackFile2(w.readBuffer, 0x1de03f8 /* "c01w03.img" */, 0);
        CTextureManager_Initialize(TexManager, 16352);
        CTextureManager_LoadTextureBlock2(TexManager, -1, frame + 0x30);
        titleCharaTex().texSlot[0] = 1;
        titleCharaTex().texSlot[1] = 2;
        titleCharaTex().texSlot[2] = 3;
        titleCharaTex().texSlot[3] = 4;
        titleCharaTex().texSlot[7] = 8;
        titleCharaTex().texSlot[8] = 9;
        *Pointer<Quad>(frame + 0xe0) = *Pointer<Quad>(0x1ddb360);
        charaDataBuffer().used = 0;
        for (int i4 = 0; turn(i4 < 30); i4++)
            CTexAnimeData_Initialize(TexAnimeData_3 + i4 * 88);
        CCharacter_InitializeTexAnime(Chara_3 + 3, TexAnimeData_3, 30);
        CCharacter_TexAnimeOn(Chara_3 + 3, 0);
        CCharacter_LoadPackData(Chara_3, w.readBuffer, 0x1de0408 /* "c01d.cfg" */, CharaDataBuffer_2, 0);
        CCharacter_LoadPackData(Chara_3, w.readBuffer, 0x1de0418 /* "rm04c01d.cfg" */, CharaDataBuffer_2, 0);
        for (int i4 = 0; turn(i4 < 4); i4++)
        {
            CCharacter_LoadPackData(Chara_3 + i4, w.readBuffer, titleInitProcBFrame->packNames[i4], CharaDataBuffer_2, 0);
            CFrameAttr_construct(frameAttributes);
            frameAttributes->scissor = 0;
            CFrame_SetAttr(Chara_3[i4].rootFrame, frameAttributes, 1, 4);
            Chara_3[i4].motionFrame = 1.0f;
            Chara_3[i4].motionSpeed = 0.05f;
            Chara_3[i4].stepMotion = 0;
            Chara_3[i4].lastMotion = 0;
        }
        opChara(g_machine.ram, 1).motionFrame = 10.0f;
        opChara(g_machine.ram, 2).motionFrame = 30.0f;
        opChara(g_machine.ram, 0).clothWind = Wind_4.address;
        CCharacter_LoadPackData(AddressOf(UraEventMan, slots[48]), w.readBuffer, 0x1de0428 /* "rm04ex.cfg" */, CharaDataBuffer_2, 0);
        CCharacter_LoadPackData(AddressOf(MainMonstorUnit, baseModels[0].charas[0].motionKeyStart[4]), w.readBuffer, 0x1de0438 /* "c01w03.cfg" */, CharaDataBuffer_2, 0);
        w.opObjCount = 0;
        w.opObjAnimeCount = 0;
        mapDataBuffer().used = 0;
        CMap_Initialize(OP_GroundMap);
        CMap_Initialize(OP_BuildingMap);
        CFrameAttr_construct(frameAttributes2);
        int loadMDSFile2 = LoadMDSFile2(GetPackFile2(w.readBuffer, 0x1de0448 /* "s4201.mds" */, 0), MapDataBuffer, 2, 0, 0);
        frameAttributes2->renderByte = 1;
        CFrame_SetAttr(loadMDSFile2, frameAttributes2, 1, 64);
        SetFrameAttr(loadMDSFile2, 1);
        Pointer<CMapObject> setObject(CMap_SetObject(OP_GroundMap, loadMDSFile2, 0, 0));
        vector3->x = 0.0f;
        vector3->y = 0.0f;
        vector3->z = 0.0f;
        callAt<void>(setObject->vtable->setPositionVec, int(setObject.address), int(vector3.address));
        vector32->x = 0.0f;
        vector32->y = 0.0f;
        vector32->z = 0.0f;
        callAt<void>(setObject->vtable->setRotationVec, int(setObject.address), int(vector32.address));
        int loadMDSFile22 = LoadMDSFile2(GetPackFile2(w.readBuffer, 0x1de0458 /* "s4202.mds" */, 0), MapDataBuffer, 2, 0, 0);
        CFrame_SetAttr(loadMDSFile22, frameAttributes2, 1, 64);
        SetFrameAttr(loadMDSFile22, 1);
        Pointer<CMapObject> setObject2(CMap_SetObject(OP_BuildingMap, loadMDSFile22, 0, 0));
        vector33->x = 0.0f;
        vector33->y = 0.0f;
        vector33->z = 0.0f;
        callAt<void>(setObject2->vtable->setPositionVec, int(setObject2.address), int(vector33.address));
        vector34->x = 0.0f;
        vector34->y = 0.0f;
        vector34->z = 0.0f;
        callAt<void>(setObject2->vtable->setRotationVec, int(setObject2.address), int(vector34.address));
        pathDataBuffer().used = 0;
        w.titleSceneSlot = -1;
        *Pointer<Quad>(frame + 0x1b0) = *Pointer<Quad>(0x1ddb370);
        for (int i4 = 0; turn(i4 < 3); i4++)
        {
            CCharacter_LoadPackData(Cam_2 + i4, w.readBuffer, titleInitProcBFrame->packNames2[i4], PathDataBuffer, 0);
            Cam_2[i4].motionFrame = 1.0f;
            Cam_2[i4].motionSpeed = 1.0f;
            Cam_2[i4].stepMotion = 0;
            Cam_2[i4].lastMotion = 0;
            Cam_2[i4].motionCamera = MainCamera_4.as<decomp::CCamera>();
        }
        w.opObjCount = 0;
        w.opObjAnimeCount = 0;
        OPAnalyz(0x1de0470 /* "sim:rmdat/rmdat2.cfg" */);
        OPMdsLoad();
        *Pointer<Quad>(frame + 0x1c0) = *Pointer<Quad>(0x1ddb380);
        *Pointer<Quad>(frame + 0x1d0) = *Pointer<Quad>(0x1ddb390);
        *Pointer<Quad>(frame + 0x1e0) = *Pointer<Quad>(0x1ddb3a0);
        *Pointer<Quad>(frame + 0x1f0) = *Pointer<Quad>(0x1ddb3b0);
        CWater_SetVertex(Water_3, frame + 0x1c0, frame + 0x1d0, frame + 0x1e0, frame + 0x1f0);
        CFrame_SetPosition2(AddressOf(Water_3 + 1, heights), 0.0f, -4.0f, 0.0f);
        CWater_SetSize(Water_3, 24, 24, WaterBuffer_2);
        CWater_SetParam(Water_3, 0.1f, 0.015f, 0.0f, 2.0f);
        CWater_SetColor(Water_3, 100, 110, 120, 128);
    }

    // void InitProcC(): the title's scene C set up: its objects (opObjCount, opObjAnimeCount), its slot
    // (titleSceneSlot), models and camera.
    DC_OVERLAY_FUNCTION(title, 0x1dcd460, "InitProcC__Fv", void, InitProcC, ())
    {
        Frame<0x430> frame;
        Pointer<TitleInitProcCFrame> titleInitProcCFrame(frame + 0x0);
        Pointer<FrameAttributes> frameAttributes(frame + 0xf0);
        Pointer<FrameAttributes> frameAttributes2(frame + 0x360);
        Pointer<FVector3> vector3(frame + 0x410);
        Pointer<FVector3> vector32(frame + 0x420);
        World &w = world();
        int i = 0x1ddb3c0;
        int i2 = frame + 0x60;
        int i3 = 9;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            i += 16;
            i3--;
            *Pointer<Quad>(i2) = quad;
            i2 += 16;
        } while (turn(i3 > 0));
        titleInitProcCFrame->textures[4].name = GetPackFile2(w.readBuffer, 0x1de0210 /* "start.img" */, 0);
        titleInitProcCFrame->textures[5].name = GetPackFile2(w.readBuffer, 0x1de0220 /* "effect.img" */, 0);
        titleInitProcCFrame->textures[6].name = GetPackFile2(w.readBuffer, 0x1de05e0 /* "s04b01.img" */, 0);
        titleInitProcCFrame->textures[7].name = GetPackFile2(w.readBuffer, 0x1de05f0 /* "s04b02.img" */, 0);
        titleInitProcCFrame->textures[8].name = GetPackFile2(w.readBuffer, 0x1de0600 /* "s04w01.img" */, 0);
        titleInitProcCFrame->textures[9].name = GetPackFile2(w.readBuffer, 0x1de0230 /* "c01d01.img" */, 0);
        titleInitProcCFrame->textures[10].name = GetPackFile2(w.readBuffer, 0x1de0610 /* "pat.img" */, 0);
        CTextureManager_DeleteTextureBlock(TexManager, 0);
        CTextureManager_CleanUpBuffer(TexManager);
        CTextureManager_Initialize(TexManager, 16352);
        CTextureManager_LoadTextureBlock2(TexManager, -1, frame + 0x60);
        titleCharaTex().texSlot[0] = 1;
        titleCharaTex().texSlot[8] = 9;
        charaDataBuffer().used = 0;
        CCharacter_LoadPackData(Chara_3, w.readBuffer, 0x1de0408 /* "c01d.cfg" */, CharaDataBuffer_2, 0);
        CFrameAttr_construct(frameAttributes);
        frameAttributes->scissor = 0;
        CFrame_SetAttr(opChara(g_machine.ram, 0).rootFrame, frameAttributes, 1, 4);
        opChara(g_machine.ram, 0).motionFrame = 10.0f;
        opChara(g_machine.ram, 0).motionSpeed = 0.05f;
        opChara(g_machine.ram, 0).stepMotion = 0;
        opChara(g_machine.ram, 0).lastMotion = 0;
        CCharacter_FootSoundEnable(Chara_3, 0);
        opChara(g_machine.ram, 0).clothWind = Wind_4.address;
        CCharacter_LoadPackData(AddressOf(MainMonstorUnit, baseModels[0].charas[0].motionKeyStart[4]), w.readBuffer, 0x1de0618 /* "pat.cfg" */, CharaDataBuffer_2, 0);
        frameAttributes->scissor = 0;
        CFrame_SetAttr(opChara(g_machine.ram, 8).rootFrame, frameAttributes, 1, 4);
        opChara(g_machine.ram, 8).motionFrame = 1.0f;
        opChara(g_machine.ram, 8).motionSpeed = 0.05f;
        opChara(g_machine.ram, 8).stepMotion = 0;
        opChara(g_machine.ram, 8).lastMotion = 0;
        int i4 = 0x1ddb450;
        int i5 = frame + 0x150;
        int i6 = 16;
        do
        {
            Quad quad = *Pointer<Quad>(i4);
            Quad quad2 = *Pointer<Quad>(i4 + 16);
            i4 += 32;
            i6--;
            *Pointer<Quad>(i5) = quad;
            *Pointer<Quad>(i5 + 16) = quad2;
            i5 += 32;
        } while (turn(i6 > 0));
        *Pointer<uint64_t>(i5) = *Pointer<uint64_t>(i4);
        w.opObjCount = 0;
        w.opObjAnimeCount = 0;
        mapDataBuffer().used = 0;
        CFrameAttr_construct(frameAttributes2);
        for (int i7 = 0; turn(i7 < 26); i7++)
        {
            int loadMDSFile2 = LoadMDSFile2(GetPackFile2(w.readBuffer, titleInitProcCFrame->objects[i7].name, 0), MapDataBuffer, 2, 0, 0);
            frameAttributes2->renderByte = 1;
            CFrame_SetAttr(loadMDSFile2, frameAttributes2, 1, 64);
            SetFrameAttr(loadMDSFile2, 1);
            CMapObject_Initialize(OP_NornMapObj + i7);
            CObjectFrame_SetFrame(OP_NornMapObj + i7, loadMDSFile2, 0);
            OP_NornMapObj[i7].index = 0;
            OP_NornMapObj[i7].category = 0;
            Float z = asFloat(titleInitProcCFrame->objects[i7].z);
            Float y4 = asFloat(titleInitProcCFrame->objects[i7].y);
            vector3->x = titleInitProcCFrame->objects[i7].x;
            vector3->y = y4;
            vector3->z = z;
            callAt<void>(OP_NornMapObj[i7].vtable->setPositionVec, int((OP_NornMapObj + i7).address), int(vector3.address), 0);
            Float rotY = titleInitProcCFrame->objects[i7].rotY;
            uint64_t dpmul2 = dpmul(0x400921fb54442d18, fptodp(rotY));
            uint64_t dpdiv2 = dpdiv(dpmul2, litodp(180));
            dptofp(dpdiv2);
            vector32->x = 0.0f;
            vector32->y = dptofp(dpdiv2);
            vector32->z = 0.0f;
            callAt<void>(OP_NornMapObj[i7].vtable->setRotationVec, int((OP_NornMapObj + i7).address), int(vector32.address), Float(rotY));
        }
        pathDataBuffer().used = 0;
        w.titleSceneSlot = -1;
        *Pointer<Quad>(frame + 0x3c0) = *Pointer<Quad>(0x1ddb660);
        for (int i7 = 0; turn(i7 <= 0); i7++)
        {
            CCharacter_LoadPackData(Cam_2 + i7, w.readBuffer, titleInitProcCFrame->packNames[i7], PathDataBuffer, 0);
            Cam_2[i7].motionFrame = 1.0f;
            Cam_2[i7].motionSpeed = 1.0f;
            Cam_2[i7].stepMotion = 0;
            Cam_2[i7].lastMotion = 0;
            Cam_2[i7].motionCamera = MainCamera_4.as<decomp::CCamera>();
        }
        w.opObjCount = 0;
        w.opObjAnimeCount = 0;
        OPAnalyz(0x1de0620 /* "sim:rmdat/rmdat3.cfg" */);
        OPMdsLoad();
        *Pointer<Quad>(frame + 0x3d0) = *Pointer<Quad>(0x1ddb670);
        *Pointer<Quad>(frame + 0x3e0) = *Pointer<Quad>(0x1ddb680);
        *Pointer<Quad>(frame + 0x3f0) = *Pointer<Quad>(0x1ddb690);
        *Pointer<Quad>(frame + 0x400) = *Pointer<Quad>(0x1ddb6a0);
        CWater_SetVertex(Water_3, frame + 0x3d0, frame + 0x3e0, frame + 0x3f0, frame + 0x400);
        CFrame_SetPosition2(AddressOf(Water_3 + 1, heights), 0.0f, 0.0f, 0.0f);
        CWater_SetSize(Water_3, 32, 32, WaterBuffer_2);
        CWater_SetParam(Water_3, 0.1f, 0.015f, 0.0f, 2.0f);
        CWater_SetColor(Water_3, 128, 128, 128, 128);
    }

    // void InitProcD(): the title's scene D set up: its objects (opObjCount, opObjAnimeCount), its slot
    // (titleSceneSlot), models and camera.
    DC_OVERLAY_FUNCTION(title, 0x1dcde60, "InitProcD__Fv", void, InitProcD, ())
    {
        Frame<0x1c0> frame;
        Pointer<TitleInitProcDFrame> titleInitProcDFrame(frame + 0x0);
        Pointer<FrameAttributes> frameAttributes(frame + 0xb0);
        Pointer<FrameAttributes> frameAttributes2(frame + 0x110);
        Pointer<FVector3> vector3(frame + 0x170);
        Pointer<FVector3> vector32(frame + 0x180);
        Pointer<FVector3> vector33(frame + 0x190);
        Pointer<FVector3> vector34(frame + 0x1a0);
        World &w = world();
        int i = 0x1ddb6b0;
        int i2 = frame + 0x30;
        int i3 = 7;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            i += 16;
            i3--;
            *Pointer<Quad>(i2) = quad;
            i2 += 16;
        } while (turn(i3 > 0));
        *Pointer<uint64_t>(i2) = *Pointer<uint64_t>(i);
        titleInitProcDFrame->textures[3].name = GetPackFile2(w.readBuffer, 0x1de0210 /* "start.img" */, 0);
        titleInitProcDFrame->textures[4].name = GetPackFile2(w.readBuffer, 0x1de0678 /* "d02i01.img" */, 0);
        titleInitProcDFrame->textures[5].name = GetPackFile2(w.readBuffer, 0x1de0230 /* "c01d01.img" */, 0);
        titleInitProcDFrame->textures[6].name = GetPackFile2(w.readBuffer, 0x1de0688 /* "c01d01an.img" */, 0);
        titleInitProcDFrame->textures[7].name = GetPackFile2(w.readBuffer, 0x1de0698 /* "e54a01.img" */, 0);
        titleInitProcDFrame->textures[8].name = GetPackFile2(w.readBuffer, 0x1de06a8 /* "c01w11.img" */, 0);
        CTextureManager_Initialize(TexManager, 16352);
        CTextureManager_LoadTextureBlock2(TexManager, -1, frame + 0x30);
        titleCharaTex().texSlot[0] = 1;
        titleCharaTex().texSlot[1] = 2;
        titleCharaTex().texSlot[2] = 2;
        titleCharaTex().texSlot[8] = 9;
        Float name2 = asFloat(sceneDPackNames().name2);
        *Pointer<uint64_t>(frame + 0x1b0) = *Pointer<uint64_t>(0x1ddb728);
        titleInitProcDFrame->packNames[2] = name2.bits;
        charaDataBuffer().used = 0;
        for (int i4 = 0; turn(i4 < 30); i4++)
            CTexAnimeData_Initialize(TexAnimeData_3 + i4 * 88);
        CCharacter_InitializeTexAnime(Chara_3, TexAnimeData_3, 30);
        CCharacter_LoadPackData(Chara_3, w.readBuffer, 0x1de0408 /* "c01d.cfg" */, CharaDataBuffer_2, 0);
        for (int i4 = 0; turn(i4 < 3); i4++)
        {
            CCharacter_LoadPackData(Chara_3 + i4, w.readBuffer, titleInitProcDFrame->packNames[i4], CharaDataBuffer_2, 0);
            CFrameAttr_construct(frameAttributes);
            frameAttributes->scissor = 0;
            CFrame_SetAttr(Chara_3[i4].rootFrame, frameAttributes, 1, 4);
            Chara_3[i4].motionFrame = 1.0f;
            Chara_3[i4].motionSpeed = 0.05f;
            Chara_3[i4].stepMotion = 0;
            Chara_3[i4].lastMotion = 0;
        }
        opChara(g_machine.ram, 0).motionFrame = 10.0f;
        opChara(g_machine.ram, 1).motionFrame = 10.0f;
        opChara(g_machine.ram, 2).motionFrame = 10.0f;
        CCharacter_LoadPackData(AddressOf(MainMonstorUnit, baseModels[0].charas[0].motionKeyStart[4]), w.readBuffer, 0x1de06b8 /* "c01w11.cfg" */, CharaDataBuffer_2, 0);
        CCharacter_TexAnimeOn(Chara_3, 2);
        opChara(g_machine.ram, 0).clothWind = Wind_4.address;
        w.opObjCount = 0;
        w.opObjAnimeCount = 0;
        mapDataBuffer().used = 0;
        CMap_Initialize(OP_GroundMap);
        CMap_Initialize(OP_BuildingMap);
        CMap_Initialize(OP_BuildingMap2);
        CFrameAttr_construct(frameAttributes2);
        int loadMDSFile2 = LoadMDSFile2(GetPackFile2(w.readBuffer, 0x1de06c8 /* "s44g01_0.mds" */, 0), MapDataBuffer, 2, 0, 0);
        frameAttributes2->renderByte = 1;
        CFrame_SetAttr(loadMDSFile2, frameAttributes2, 1, 64);
        SetFrameAttr(loadMDSFile2, 1);
        Pointer<CMapObject> setObject(CMap_SetObject(OP_GroundMap, loadMDSFile2, 0, 0));
        vector3->x = 0.0f;
        vector3->y = 0.0f;
        vector3->z = 0.0f;
        callAt<void>(setObject->vtable->setPositionVec, int(setObject.address), int(vector3.address));
        vector32->x = 0.0f;
        vector32->y = 0.0f;
        vector32->z = 0.0f;
        callAt<void>(setObject->vtable->setRotationVec, int(setObject.address), int(vector32.address));
        int loadMDSFile22 = LoadMDSFile2(GetPackFile2(w.readBuffer, 0x1de06d8 /* "s44g02_0.mds" */, 0), MapDataBuffer, 2, 0, 0);
        CFrame_SetAttr(loadMDSFile22, frameAttributes2, 1, 64);
        SetFrameAttr(loadMDSFile22, 1);
        Pointer<CMapObject> setObject2(CMap_SetObject(OP_BuildingMap, loadMDSFile22, 0, 0));
        vector33->x = 0.0f;
        vector33->y = 0.0f;
        vector33->z = 0.0f;
        callAt<void>(setObject2->vtable->setPositionVec, int(setObject2.address), int(vector33.address));
        vector34->x = 0.0f;
        vector34->y = 0.0f;
        vector34->z = 0.0f;
        callAt<void>(setObject2->vtable->setRotationVec, int(setObject2.address), int(vector34.address));
        pathDataBuffer().used = 0;
        w.titleSceneSlot = -1;
        titleInitProcDFrame->packNames2 = *Pointer<uint32_t>(0x2a2290);
        for (int i4 = 0; turn(i4 <= 0); i4++)
        {
            CCharacter_LoadPackData(Cam_2 + i4, w.readBuffer, Pointer<TitleInitProcDFrame>(i4 * 4 + titleInitProcDFrame.address)->packNames2, PathDataBuffer, 0);
            Cam_2[i4].motionFrame = 10.0f;
            Cam_2[i4].motionSpeed = 1.0f;
            Cam_2[i4].stepMotion = 0;
            Cam_2[i4].lastMotion = 0;
            Cam_2[i4].motionCamera = MainCamera_4.as<decomp::CCamera>();
        }
        w.opObjCount = 0;
        w.opObjAnimeCount = 0;
        OPAnalyz(0x1de06f0 /* "sim:rmdat/rmdat4.cfg" */);
        OPMdsLoad();
    }

    // void InitProcE(): the title's scene E set up: its objects (opObjCount, opObjAnimeCount), its slot
    // (titleSceneSlot), models and camera.
    DC_OVERLAY_FUNCTION(title, 0x1dce6a0, "InitProcE__Fv", void, InitProcE, ())
    {
        Frame<0x1b0> frame;
        Pointer<TitleInitProcEFrame> titleInitProcEFrame(frame + 0x0);
        Pointer<FrameAttributes> frameAttributes(frame + 0xb0);
        Pointer<FrameAttributes> frameAttributes2(frame + 0x110);
        Pointer<FVector3> vector3(frame + 0x180);
        Pointer<FVector3> vector32(frame + 0x190);
        World &w = world();
        int i = 0x1ddb740;
        int i2 = frame + 0x30;
        int i3 = 7;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            i += 16;
            i3--;
            *Pointer<Quad>(i2) = quad;
            i2 += 16;
        } while (turn(i3 > 0));
        *Pointer<uint64_t>(i2) = *Pointer<uint64_t>(i);
        titleInitProcEFrame->textures[3].name = GetPackFile2(w.readBuffer, 0x1de0210 /* "start.img" */, 0);
        titleInitProcEFrame->textures[4].name = GetPackFile2(w.readBuffer, 0x1de0748 /* "s4501.img" */, 0);
        titleInitProcEFrame->textures[5].name = GetPackFile2(w.readBuffer, 0x1de0230 /* "c01d01.img" */, 0);
        titleInitProcEFrame->textures[6].name = GetPackFile2(w.readBuffer, 0x1de0688 /* "c01d01an.img" */, 0);
        titleInitProcEFrame->textures[7].name = GetPackFile2(w.readBuffer, 0x1de0758 /* "c04b01.img" */, 0);
        titleInitProcEFrame->textures[8].name = GetPackFile2(w.readBuffer, 0x1de0768 /* "c04b01an.img" */, 0);
        CTextureManager_Initialize(TexManager, 16352);
        CTextureManager_LoadTextureBlock2(TexManager, -1, frame + 0x30);
        titleCharaTex().texSlot[0] = 1;
        titleCharaTex().texSlot[1] = 2;
        *Pointer<uint64_t>(frame + 0x1a8) = *Pointer<uint64_t>(0x2a22a0);
        charaDataBuffer().used = 0;
        for (int i4 = 0; turn(i4 < 30); i4++)
            CTexAnimeData_Initialize(TexAnimeData_3 + i4 * 88);
        CCharacter_InitializeTexAnime(Chara_3, TexAnimeData_3, 30);
        CCharacter_InitializeTexAnime(Chara_3 + 1, TexAnimeData_3, 30);
        CCharacter_LoadPackData(Chara_3, w.readBuffer, 0x1de0408 /* "c01d.cfg" */, CharaDataBuffer_2, 0);
        for (int i4 = 0; turn(i4 < 2); i4++)
        {
            CCharacter_LoadPackData(Chara_3 + i4, w.readBuffer, titleInitProcEFrame->packNames[i4], CharaDataBuffer_2, 0);
            CFrameAttr_construct(frameAttributes);
            frameAttributes->scissor = 0;
            CFrame_SetAttr(Chara_3[i4].rootFrame, frameAttributes, 1, 4);
            Chara_3[i4].motionFrame = 1.0f;
            Chara_3[i4].motionSpeed = 0.05f;
            Chara_3[i4].stepMotion = 0;
            Chara_3[i4].lastMotion = 0;
        }
        CCharacter_TexAnimeOn(Chara_3, 2);
        CCharacter_TexAnimeOn(Chara_3 + 1, 1);
        opChara(g_machine.ram, 0).clothWind = Wind_4.address;
        w.opObjCount = 0;
        w.opObjAnimeCount = 0;
        mapDataBuffer().used = 0;
        CMap_Initialize(OP_GroundMap);
        CMap_Initialize(OP_BuildingMap);
        CMap_Initialize(OP_BuildingMap2);
        CFrameAttr_construct(frameAttributes2);
        int loadMDSFile2 = LoadMDSFile2(GetPackFile2(w.readBuffer, 0x1de0778 /* "s4501.mds" */, 0), MapDataBuffer, 2, 0, 0);
        frameAttributes2->renderByte = 1;
        CFrame_SetAttr(loadMDSFile2, frameAttributes2, 1, 64);
        SetFrameAttr(loadMDSFile2, 1);
        Pointer<CMapObject> setObject(CMap_SetObject(OP_GroundMap, loadMDSFile2, 0, 0));
        vector3->x = 0.0f;
        vector3->y = 0.0f;
        vector3->z = 0.0f;
        callAt<void>(setObject->vtable->setPositionVec, int(setObject.address), int(vector3.address));
        vector32->x = 0.0f;
        vector32->y = 0.0f;
        vector32->z = 0.0f;
        callAt<void>(setObject->vtable->setRotationVec, int(setObject.address), int(vector32.address));
        callAt<void>(setObject->vtable->frameObjectOnOff, int(setObject.address), int(0x1de0788 /* "door2" */), 0);
        pathDataBuffer().used = 0;
        w.titleSceneSlot = -1;
        *Pointer<Quad>(frame + 0x170) = *Pointer<Quad>(0x1ddb7c0);
        for (int i4 = 0; turn(i4 < 2); i4++)
        {
            CCharacter_LoadPackData(Cam_2 + i4, w.readBuffer, titleInitProcEFrame->packNames2[i4], PathDataBuffer, 0);
            Cam_2[i4].motionFrame = 1.0f;
            Cam_2[i4].motionSpeed = 1.0f;
            Cam_2[i4].stepMotion = 0;
            Cam_2[i4].lastMotion = 0;
            Cam_2[i4].motionCamera = MainCamera_4.as<decomp::CCamera>();
        }
        w.opObjCount = 0;
        w.opObjAnimeCount = 0;
        OPAnalyz(0x1de0790 /* "sim:rmdat/rmdat5.cfg" */);
        OPMdsLoad();
    }

    // void InitProcF(): the title's scene F set up: its objects (opObjCount, opObjAnimeCount), its slot
    // (titleSceneSlot), models and camera.
    DC_OVERLAY_FUNCTION(title, 0x1dcee10, "InitProcF__Fv", void, InitProcF, ())
    {
        Frame<0x1f0> frame;
        Pointer<TitleInitProcFFrame> titleInitProcFFrame(frame + 0x0);
        Pointer<FrameAttributes> frameAttributes(frame + 0xe0);
        Pointer<FrameAttributes> frameAttributes2(frame + 0x140);
        Pointer<FVector3> vector3(frame + 0x1b0);
        Pointer<FVector3> vector32(frame + 0x1c0);
        Pointer<FVector3> vector33(frame + 0x1d0);
        Pointer<FVector3> vector34(frame + 0x1e0);
        World &w = world();
        int i = 0x1ddb7d0;
        int i2 = frame + 0x30;
        int i3 = 4;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            Quad quad2 = *Pointer<Quad>(i + 16);
            i += 32;
            i3--;
            *Pointer<Quad>(i2) = quad;
            *Pointer<Quad>(i2 + 16) = quad2;
            i2 += 32;
        } while (turn(i3 > 0));
        *Pointer<uint32_t>(i2) = *Pointer<uint32_t>(i);
        titleInitProcFFrame->textures[3].name = GetPackFile2(w.readBuffer, 0x1de0210 /* "start.img" */, 0);
        titleInitProcFFrame->textures[4].name = GetPackFile2(w.readBuffer, 0x1de0828 /* "d02b01.img" */, 0);
        titleInitProcFFrame->textures[5].name = GetPackFile2(w.readBuffer, 0x1de0230 /* "c01d01.img" */, 0);
        titleInitProcFFrame->textures[6].name = GetPackFile2(w.readBuffer, 0x1de0688 /* "c01d01an.img" */, 0);
        titleInitProcFFrame->textures[7].name = GetPackFile2(w.readBuffer, 0x1de0838 /* "c14a01.img" */, 0);
        titleInitProcFFrame->textures[8].name = GetPackFile2(w.readBuffer, 0x1de0848 /* "rm11rock.img" */, 0);
        titleInitProcFFrame->textures[9].name = GetPackFile2(w.readBuffer, 0x1de0858 /* "c01w01.img" */, 0);
        CTextureManager_Initialize(TexManager, 16352);
        CTextureManager_LoadTextureBlock2(TexManager, -1, frame + 0x30);
        titleCharaTex().texSlot[0] = 1;
        titleCharaTex().texSlot[1] = 2;
        titleCharaTex().texSlot[2] = 2;
        titleCharaTex().texSlot[3] = 2;
        titleCharaTex().texSlot[4] = 2;
        titleCharaTex().texSlot[5] = 3;
        titleCharaTex().texSlot[8] = 9;
        uint64_t names45 = sceneFPackNames().names45;
        *Pointer<Quad>(frame + 0xc0) = *Pointer<Quad>(0x1ddb860);
        *Pointer<uint64_t>(frame + 0xc0 + 16) = names45;
        charaDataBuffer().used = 0;
        for (int i4 = 0; turn(i4 < 30); i4++)
            CTexAnimeData_Initialize(TexAnimeData_3 + i4 * 88);
        CCharacter_InitializeTexAnime(Chara_3, TexAnimeData_3, 30);
        CCharacter_LoadPackData(Chara_3, w.readBuffer, 0x1de0408 /* "c01d.cfg" */, CharaDataBuffer_2, 0);
        for (int i4 = 0; turn(i4 < 6); i4++)
        {
            CCharacter_LoadPackData(Chara_3 + i4, w.readBuffer, titleInitProcFFrame->packNames[i4], CharaDataBuffer_2, 0);
            CFrameAttr_construct(frameAttributes);
            frameAttributes->scissor = 0;
            CFrame_SetAttr(Chara_3[i4].rootFrame, frameAttributes, 1, 4);
            Chara_3[i4].motionFrame = 1.0f;
            Chara_3[i4].motionSpeed = 0.05f;
            Chara_3[i4].stepMotion = 0;
            Chara_3[i4].lastMotion = 0;
        }
        CCharacter_TexAnimeOn(Chara_3, 4);
        opChara(g_machine.ram, 0).clothWind = Wind_4.address;
        CCharacter_LoadPackData(AddressOf(MainMonstorUnit, baseModels[0].charas[0].motionKeyStart[4]), w.readBuffer, 0x1de0868 /* "c01w01.cfg" */, CharaDataBuffer_2, 0);
        opChara(g_machine.ram, 0).motionFrame = 150.0f;
        opChara(g_machine.ram, 1).motionFrame = 135.0f;
        opChara(g_machine.ram, 2).motionFrame = 135.0f;
        opChara(g_machine.ram, 3).motionFrame = 135.0f;
        opChara(g_machine.ram, 4).motionFrame = 135.0f;
        w.opObjCount = 0;
        w.opObjAnimeCount = 0;
        mapDataBuffer().used = 0;
        CMap_Initialize(OP_GroundMap);
        CMap_Initialize(OP_BuildingMap);
        CMap_Initialize(OP_BuildingMap2);
        CFrameAttr_construct(frameAttributes2);
        int loadMDSFile2 = LoadMDSFile2(GetPackFile2(w.readBuffer, 0x1de0878 /* "s4601.mds" */, 0), MapDataBuffer, 2, 0, 0);
        frameAttributes2->renderByte = 1;
        CFrame_SetAttr(loadMDSFile2, frameAttributes2, 1, 64);
        SetFrameAttr(loadMDSFile2, 1);
        Pointer<CMapObject> setObject(CMap_SetObject(OP_GroundMap, loadMDSFile2, 0, 0));
        vector3->x = 0.0f;
        vector3->y = 0.0f;
        vector3->z = 0.0f;
        callAt<void>(setObject->vtable->setPositionVec, int(setObject.address), int(vector3.address));
        vector32->x = 0.0f;
        vector32->y = 0.0f;
        vector32->z = 0.0f;
        callAt<void>(setObject->vtable->setRotationVec, int(setObject.address), int(vector32.address));
        int loadMDSFile22 = LoadMDSFile2(GetPackFile2(w.readBuffer, 0x1de0888 /* "s4602.mds" */, 0), MapDataBuffer, 2, 0, 0);
        CFrame_SetAttr(loadMDSFile22, frameAttributes2, 1, 64);
        SetFrameAttr(loadMDSFile22, 1);
        Pointer<CMapObject> setObject2(CMap_SetObject(OP_BuildingMap, loadMDSFile22, 0, 0));
        vector33->x = 0.0f;
        vector33->y = 0.0f;
        vector33->z = 0.0f;
        callAt<void>(setObject2->vtable->setPositionVec, int(setObject2.address), int(vector33.address));
        vector34->x = 0.0f;
        vector34->y = 0.0f;
        vector34->z = 0.0f;
        callAt<void>(setObject2->vtable->setRotationVec, int(setObject2.address), int(vector34.address));
        callAt<void>(setObject2->vtable->frameObjectOnOff, int(setObject2.address), int(0x1de0898 /* "rock1" */), 0);
        pathDataBuffer().used = 0;
        w.titleSceneSlot = -1;
        *Pointer<Quad>(frame + 0x1a0) = *Pointer<Quad>(0x1ddb880);
        for (int i4 = 0; turn(i4 < 2); i4++)
        {
            CCharacter_LoadPackData(Cam_2 + i4, w.readBuffer, titleInitProcFFrame->packNames2[i4], PathDataBuffer, 0);
            Cam_2[i4].motionFrame = 1.0f;
            Cam_2[i4].motionSpeed = 1.0f;
            Cam_2[i4].stepMotion = 0;
            Cam_2[i4].lastMotion = 0;
            Cam_2[i4].motionCamera = MainCamera_4.as<decomp::CCamera>();
        }
        w.opObjCount = 0;
        w.opObjAnimeCount = 0;
        OPAnalyz(0x1de08a0 /* "sim:rmdat/rmdat6.cfg" */);
        OPMdsLoad();
    }

    // void InitProcG(): the title's scene G set up: its objects (opObjCount, opObjAnimeCount), its slot
    // (titleSceneSlot), models and camera.
    DC_OVERLAY_FUNCTION(title, 0x1dcf720, "InitProcG__Fv", void, InitProcG, ())
    {
        Frame<0x1e0> frame;
        Pointer<TitleInitProcGFrame> titleInitProcGFrame(frame + 0x0);
        Pointer<FrameAttributes> frameAttributes(frame + 0xc0);
        Pointer<FrameAttributes> frameAttributes2(frame + 0x120);
        Pointer<FVector3> vector3(frame + 0x180);
        Pointer<FVector3> vector32(frame + 0x190);
        Pointer<FVector3> vector33(frame + 0x1a0);
        Pointer<FVector3> vector34(frame + 0x1b0);
        World &w = world();
        int i = 0x1ddb890;
        int i2 = frame + 0x30;
        int i3 = 9;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            i += 16;
            i3--;
            *Pointer<Quad>(i2) = quad;
            i2 += 16;
        } while (turn(i3 > 0));
        titleInitProcGFrame->textures[3].name = GetPackFile2(w.readBuffer, 0x1de0210 /* "start.img" */, 0);
        titleInitProcGFrame->textures[4].name = GetPackFile2(w.readBuffer, 0x1de0918 /* "s4701.img" */, 0);
        titleInitProcGFrame->textures[5].name = GetPackFile2(w.readBuffer, 0x1de0928 /* "e02s01.img" */, 0);
        titleInitProcGFrame->textures[6].name = GetPackFile2(w.readBuffer, 0x1de0938 /* "e02s06.img" */, 0);
        titleInitProcGFrame->textures[7].name = GetPackFile2(w.readBuffer, 0x1de0230 /* "c01d01.img" */, 0);
        titleInitProcGFrame->textures[8].name = GetPackFile2(w.readBuffer, 0x1de0948 /* "c06a01.img" */, 0);
        titleInitProcGFrame->textures[9].name = GetPackFile2(w.readBuffer, 0x1de0958 /* "c06a01an.img" */, 0);
        titleInitProcGFrame->textures[10].name = GetPackFile2(w.readBuffer, 0x1de0968 /* "c06w01.img" */, 0);
        CTextureManager_Initialize(TexManager, 16352);
        CTextureManager_LoadTextureBlock2(TexManager, -1, frame + 0x30);
        titleCharaTex().texSlot[0] = 1;
        titleCharaTex().texSlot[1] = 2;
        titleCharaTex().texSlot[2] = 2;
        Float name2 = asFloat(sceneGPackNames().name2);
        *Pointer<uint64_t>(frame + 0x1c0) = *Pointer<uint64_t>(0x1ddb920);
        titleInitProcGFrame->packNames[2] = name2.bits;
        charaDataBuffer().used = 0;
        CCharacter_LoadPackData(Chara_3, w.readBuffer, 0x1de0408 /* "c01d.cfg" */, CharaDataBuffer_2, 0);
        for (int i4 = 0; turn(i4 < 3); i4++)
        {
            CCharacter_LoadPackData(Chara_3 + i4, w.readBuffer, titleInitProcGFrame->packNames[i4], CharaDataBuffer_2, 0);
            CFrameAttr_construct(frameAttributes);
            frameAttributes->scissor = 0;
            CFrame_SetAttr(Chara_3[i4].rootFrame, frameAttributes, 1, 4);
            Chara_3[i4].motionFrame = 1.0f;
            Chara_3[i4].motionSpeed = 0.05f;
            Chara_3[i4].stepMotion = 0;
            Chara_3[i4].lastMotion = 0;
        }
        opChara(g_machine.ram, 0).motionFrame = 10.0f;
        opChara(g_machine.ram, 1).motionFrame = 10.0f;
        opChara(g_machine.ram, 2).motionFrame = 82.0f;
        opChara(g_machine.ram, 0).clothWind = Wind_4.address;
        opChara(g_machine.ram, 1).clothWind = Wind_4.address;
        opChara(g_machine.ram, 2).clothWind = Wind_4.address;
        w.opObjCount = 0;
        w.opObjAnimeCount = 0;
        mapDataBuffer().used = 0;
        CMap_Initialize(OP_GroundMap);
        CMap_Initialize(OP_BuildingMap);
        CMap_Initialize(OP_BuildingMap2);
        CFrameAttr_construct(frameAttributes2);
        int loadMDSFile2 = LoadMDSFile2(GetPackFile2(w.readBuffer, 0x1de0978 /* "s4701.mds" */, 0), MapDataBuffer, 2, 0, 0);
        frameAttributes2->renderByte = 1;
        CFrame_SetAttr(loadMDSFile2, frameAttributes2, 1, 64);
        SetFrameAttr(loadMDSFile2, 1);
        Pointer<CMapObject> setObject(CMap_SetObject(OP_GroundMap, loadMDSFile2, 0, 0));
        vector3->x = 0.0f;
        vector3->y = 0.0f;
        vector3->z = 0.0f;
        callAt<void>(setObject->vtable->setPositionVec, int(setObject.address), int(vector3.address));
        vector32->x = 0.0f;
        vector32->y = 0.0f;
        vector32->z = 0.0f;
        callAt<void>(setObject->vtable->setRotationVec, int(setObject.address), int(vector32.address));
        int loadMDSFile22 = LoadMDSFile2(GetPackFile2(w.readBuffer, 0x1de0988 /* "e02s01_0.mds" */, 0), MapDataBuffer, 2, 0, 0);
        CFrame_SetAttr(loadMDSFile22, frameAttributes2, 1, 64);
        SetFrameAttr(loadMDSFile22, 1);
        Pointer<CMapObject> setObject2(CMap_SetObject(OP_BuildingMap, loadMDSFile22, 0, 0));
        vector33->x = 0.0f;
        vector33->y = 0.0f;
        vector33->z = 0.0f;
        callAt<void>(setObject2->vtable->setPositionVec, int(setObject2.address), int(vector33.address));
        vector34->x = 0.0f;
        vector34->y = 0.0f;
        vector34->z = 0.0f;
        callAt<void>(setObject2->vtable->setRotationVec, int(setObject2.address), int(vector34.address));
        pathDataBuffer().used = 0;
        w.titleSceneSlot = -1;
        Float name22 = asFloat(sceneGPackNames2().name2);
        *Pointer<uint64_t>(frame + 0x1d0) = *Pointer<uint64_t>(0x1ddb930);
        titleInitProcGFrame->packNames2[2] = name22.bits;
        for (int i4 = 0; turn(i4 < 3); i4++)
        {
            CCharacter_LoadPackData(Cam_2 + i4, w.readBuffer, titleInitProcGFrame->packNames2[i4], PathDataBuffer, 0);
            Cam_2[i4].motionFrame = 1.0f;
            Cam_2[i4].motionSpeed = 1.0f;
            Cam_2[i4].stepMotion = 0;
            Cam_2[i4].lastMotion = 0;
            Cam_2[i4].motionCamera = MainCamera_4.as<decomp::CCamera>();
        }
        w.opObjCount = 0;
        w.opObjAnimeCount = 0;
        OPAnalyz(0x1de09a0 /* "sim:rmdat/rmdat7.cfg" */);
        OPMdsLoad();
    }

    // void InitProcH(): the title's scene H set up: its objects (opObjCount, opObjAnimeCount), its slot
    // (titleSceneSlot), models and camera.
    DC_OVERLAY_FUNCTION(title, 0x1dcfef0, "InitProcH__Fv", void, InitProcH, ())
    {
        Frame<0x250> frame;
        Pointer<TitleInitProcHFrame> titleInitProcHFrame(frame + 0x0);
        Pointer<FrameAttributes> frameAttributes(frame + 0xc0);
        Pointer<FrameAttributes> frameAttributes2(frame + 0x120);
        Pointer<FVector3> vector3(frame + 0x180);
        Pointer<FVector3> vector32(frame + 0x190);
        Pointer<FVector3> vector33(frame + 0x1a0);
        Pointer<FVector3> vector34(frame + 0x1b0);
        Pointer<FVector3> vector35(frame + 0x1c0);
        Pointer<FVector3> vector36(frame + 0x1d0);
        Pointer<FVector3> vector37(frame + 0x1e0);
        Pointer<FVector3> vector38(frame + 0x1f0);
        Pointer<FVector3> vector39(frame + 0x200);
        Pointer<FVector3> vector310(frame + 0x210);
        Pointer<FVector3> vector311(frame + 0x220);
        Pointer<FVector3> vector312(frame + 0x230);
        World &w = world();
        int i = 0x1ddb940;
        int i2 = frame + 0x30;
        int i3 = 9;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            i += 16;
            i3--;
            *Pointer<Quad>(i2) = quad;
            i2 += 16;
        } while (turn(i3 > 0));
        titleInitProcHFrame->textures[3].name = GetPackFile2(w.readBuffer, 0x1de0210 /* "start.img" */, 0);
        titleInitProcHFrame->textures[4].name = GetPackFile2(w.readBuffer, 0x1de09d8 /* "fire.img" */, 0);
        titleInitProcHFrame->textures[5].name = GetPackFile2(w.readBuffer, 0x1de09e8 /* "d01b01.img" */, 0);
        titleInitProcHFrame->textures[6].name = GetPackFile2(w.readBuffer, 0x1de0240 /* "c12a01.img" */, 0);
        titleInitProcHFrame->textures[7].name = GetPackFile2(w.readBuffer, 0x1de0230 /* "c01d01.img" */, 0);
        titleInitProcHFrame->textures[8].name = GetPackFile2(w.readBuffer, 0x1de09f8 /* "f_boll_2.img" */, 0);
        titleInitProcHFrame->textures[9].name = GetPackFile2(w.readBuffer, 0x1de0a08 /* "rm16yuka.img" */, 0);
        titleInitProcHFrame->textures[10].name = GetPackFile2(w.readBuffer, 0x1de0858 /* "c01w01.img" */, 0);
        CTextureManager_Initialize(TexManager, 16352);
        CTextureManager_LoadTextureBlock2(TexManager, -1, frame + 0x30);
        titleCharaTex().texSlot[0] = 1;
        titleCharaTex().texSlot[1] = 2;
        titleCharaTex().texSlot[2] = 3;
        titleCharaTex().texSlot[3] = 4;
        titleCharaTex().texSlot[8] = 9;
        CCharacter_LoadPackData(Chara_3, w.readBuffer, 0x1de0a18 /* "rm15c12a.cfg" */, CharaDataBuffer_2, 0);
        CFrameAttr_construct(frameAttributes);
        frameAttributes->scissor = 0;
        CFrame_SetAttr(opChara(g_machine.ram, 0).rootFrame, frameAttributes, 1, 4);
        opChara(g_machine.ram, 0).motionFrame = 10.0f;
        opChara(g_machine.ram, 0).motionSpeed = 0.05f;
        opChara(g_machine.ram, 0).stepMotion = 0;
        opChara(g_machine.ram, 0).lastMotion = 0;
        CCharacter_FootSoundEnable(Chara_3, 0);
        CCharacter_LoadPackData(Chara_3 + 1, w.readBuffer, 0x1de0408 /* "c01d.cfg" */, CharaDataBuffer_2, 0);
        frameAttributes->scissor = 0;
        CFrame_SetAttr(opChara(g_machine.ram, 1).rootFrame, frameAttributes, 1, 4);
        opChara(g_machine.ram, 1).motionFrame = 70.0f;
        opChara(g_machine.ram, 1).motionSpeed = 0.05f;
        opChara(g_machine.ram, 1).stepMotion = 0;
        opChara(g_machine.ram, 1).lastMotion = 0;
        CCharacter_LoadPackData(Chara_3 + 2, w.readBuffer, 0x1de0a28 /* "f_boll_2.cfg" */, CharaDataBuffer_2, 0);
        frameAttributes->scissor = 0;
        CFrame_SetAttr(opChara(g_machine.ram, 2).rootFrame, frameAttributes, 1, 4);
        opChara(g_machine.ram, 2).motionFrame = 20.0f;
        opChara(g_machine.ram, 2).motionSpeed = 0.05f;
        opChara(g_machine.ram, 2).stepMotion = 0;
        opChara(g_machine.ram, 2).lastMotion = 0;
        CCharacter_LoadPackData(Chara_3 + 3, w.readBuffer, 0x1de0a38 /* "rm16yuka.cfg" */, CharaDataBuffer_2, 0);
        frameAttributes->scissor = 0;
        CFrame_SetAttr(opChara(g_machine.ram, 3).rootFrame, frameAttributes, 1, 4);
        opChara(g_machine.ram, 3).motionFrame = 2.0f;
        opChara(g_machine.ram, 3).motionSpeed = 0.05f;
        opChara(g_machine.ram, 3).stepMotion = 0;
        opChara(g_machine.ram, 3).lastMotion = 0;
        CCharacter_LoadPackData(AddressOf(MainMonstorUnit, baseModels[0].charas[0].motionKeyStart[4]), w.readBuffer, 0x1de0868 /* "c01w01.cfg" */, CharaDataBuffer_2, 0);
        opChara(g_machine.ram, 1).clothWind = Wind_4.address;
        w.opObjCount = 0;
        w.opObjAnimeCount = 0;
        mapDataBuffer().used = 0;
        CMap_Initialize(OP_GroundMap);
        CMap_Initialize(OP_BuildingMap);
        CMap_Initialize(OP_BuildingMap2);
        CFrameAttr_construct(frameAttributes2);
        int loadMDSFile2 = LoadMDSFile2(GetPackFile2(w.readBuffer, 0x1de0a48 /* "s4801.mds" */, 0), MapDataBuffer, 2, 0, 0);
        frameAttributes2->renderByte = 1;
        CFrame_SetAttr(loadMDSFile2, frameAttributes2, 1, 64);
        SetFrameAttr(loadMDSFile2, 1);
        Pointer<CMapObject> setObject(CMap_SetObject(OP_GroundMap, loadMDSFile2, 0, 0));
        vector3->x = 0.0f;
        vector3->y = 0.0f;
        vector3->z = 0.0f;
        callAt<void>(setObject->vtable->setPositionVec, int(setObject.address), int(vector3.address));
        vector32->x = 0.0f;
        vector32->y = 0.0f;
        vector32->z = 0.0f;
        callAt<void>(setObject->vtable->setRotationVec, int(setObject.address), int(vector32.address));
        int loadMDSFile22 = LoadMDSFile2(GetPackFile2(w.readBuffer, 0x1de0a58 /* "s4802.mds" */, 0), MapDataBuffer, 2, 0, 0);
        frameAttributes2->renderByte = 1;
        CFrame_SetAttr(loadMDSFile22, frameAttributes2, 1, 64);
        SetFrameAttr(loadMDSFile22, 1);
        Pointer<CObjectFrame> setObject2(CMap_SetObject2(OP_BuildingMap, 0, loadMDSFile22, 0, 0));
        vector33->x = 0.0f;
        vector33->y = 0.0f;
        vector33->z = 0.0f;
        callAt<void>(setObject2->vtable->setPositionVec, int(setObject2.address), int(vector33.address));
        vector34->x = 0.0f;
        vector34->y = 0.0f;
        vector34->z = 0.0f;
        callAt<void>(setObject2->vtable->setRotationVec, int(setObject2.address), int(vector34.address));
        int loadMDSFile23 = LoadMDSFile2(GetPackFile2(w.readBuffer, 0x1de0a68 /* "s4803.mds" */, 0), MapDataBuffer, 2, 0, 0);
        frameAttributes2->renderByte = 1;
        CFrame_SetAttr(loadMDSFile23, frameAttributes2, 1, 64);
        SetFrameAttr(loadMDSFile23, 1);
        Pointer<CObjectFrame> setObject22(CMap_SetObject2(OP_BuildingMap, 1, loadMDSFile23, 0, 0));
        vector35->x = 0.0f;
        vector35->y = 0.0f;
        vector35->z = 0.0f;
        callAt<void>(setObject22->vtable->setPositionVec, int(setObject22.address), int(vector35.address));
        vector36->x = 0.0f;
        vector36->y = 0.0f;
        vector36->z = 0.0f;
        callAt<void>(setObject22->vtable->setRotationVec, int(setObject22.address), int(vector36.address));
        int loadMDSFile24 = LoadMDSFile2(GetPackFile2(w.readBuffer, 0x1de0a78 /* "s4804.mds" */, 0), MapDataBuffer, 2, 0, 0);
        frameAttributes2->renderByte = 1;
        CFrame_SetAttr(loadMDSFile24, frameAttributes2, 1, 64);
        SetFrameAttr(loadMDSFile24, 1);
        Pointer<CObjectFrame> setObject23(CMap_SetObject2(OP_BuildingMap, 2, loadMDSFile24, 0, 0));
        vector37->x = 0.0f;
        vector37->y = 0.0f;
        vector37->z = 0.0f;
        callAt<void>(setObject23->vtable->setPositionVec, int(setObject23.address), int(vector37.address));
        vector38->x = 0.0f;
        vector38->y = 0.0f;
        vector38->z = 0.0f;
        callAt<void>(setObject23->vtable->setRotationVec, int(setObject23.address), int(vector38.address));
        int loadMDSFile25 = LoadMDSFile2(GetPackFile2(w.readBuffer, 0x1de0a88 /* "s4805.mds" */, 0), MapDataBuffer, 2, 0, 0);
        frameAttributes2->renderByte = 1;
        CFrame_SetAttr(loadMDSFile25, frameAttributes2, 1, 64);
        SetFrameAttr(loadMDSFile25, 1);
        Pointer<CObjectFrame> setObject24(CMap_SetObject2(OP_BuildingMap, 3, loadMDSFile25, 0, 0));
        vector39->x = 0.0f;
        vector39->y = 0.0f;
        vector39->z = 0.0f;
        callAt<void>(setObject24->vtable->setPositionVec, int(setObject24.address), int(vector39.address));
        vector310->x = 0.0f;
        vector310->y = 0.0f;
        vector310->z = 0.0f;
        callAt<void>(setObject24->vtable->setRotationVec, int(setObject24.address), int(vector310.address));
        int loadMDSFile26 = LoadMDSFile2(GetPackFile2(w.readBuffer, 0x1de0a98 /* "s4806.mds" */, 0), MapDataBuffer, 2, 0, 0);
        frameAttributes2->renderByte = 1;
        CFrame_SetAttr(loadMDSFile26, frameAttributes2, 1, 64);
        SetFrameAttr(loadMDSFile26, 1);
        Pointer<CObjectFrame> setObject25(CMap_SetObject2(OP_BuildingMap, 4, loadMDSFile26, 0, 0));
        vector311->x = 0.0f;
        vector311->y = 0.0f;
        vector311->z = 0.0f;
        callAt<void>(setObject25->vtable->setPositionVec, int(setObject25.address), int(vector311.address));
        vector312->x = 0.0f;
        vector312->y = 0.0f;
        vector312->z = 0.0f;
        callAt<void>(setObject25->vtable->setRotationVec, int(setObject25.address), int(vector312.address));
        pathDataBuffer().used = 0;
        w.titleSceneSlot = -1;
        *Pointer<uint64_t>(frame + 0x248) = *Pointer<uint64_t>(0x2a22b8);
        for (int i4 = 0; turn(i4 < 2); i4++)
        {
            CCharacter_LoadPackData(Cam_2 + i4, w.readBuffer, titleInitProcHFrame->packNames2[i4], PathDataBuffer, 0);
            Cam_2[i4].motionFrame = 1.0f;
            Cam_2[i4].motionSpeed = 1.0f;
            Cam_2[i4].stepMotion = 0;
            Cam_2[i4].lastMotion = 0;
            Cam_2[i4].motionCamera = MainCamera_4.as<decomp::CCamera>();
        }
        w.opObjCount = 0;
        w.opObjAnimeCount = 0;
        OPAnalyz(0x1de0ab0 /* "sim:rmdat/rmdat8.cfg" */);
        OPMdsLoad();
    }

    // void InitProcI(): the title's scene I set up: its objects (opObjCount, opObjAnimeCount), its slot
    // (titleSceneSlot), models and camera.
    DC_OVERLAY_FUNCTION(title, 0x1dd0ca0, "InitProcI__Fv", void, InitProcI, ())
    {
        Frame<0x230> frame;
        Pointer<TitleInitProcIFrame> titleInitProcIFrame(frame + 0x0);
        Pointer<FrameAttributes> frameAttributes(frame + 0xb0);
        Pointer<FrameAttributes> frameAttributes2(frame + 0x110);
        Pointer<FVector3> vector3(frame + 0x180);
        Pointer<FVector3> vector32(frame + 0x190);
        Pointer<FVector3> vector33(frame + 0x1a0);
        Pointer<FVector3> vector34(frame + 0x1b0);
        Pointer<FVector3> vector35(frame + 0x1c0);
        Pointer<FVector3> vector36(frame + 0x1d0);
        Pointer<FVector3> vector37(frame + 0x1e0);
        Pointer<FVector3> vector38(frame + 0x1f0);
        Pointer<FVector3> vector39(frame + 0x200);
        Pointer<FVector3> vector310(frame + 0x210);
        World &w = world();
        int i = 0x1ddb9d0;
        int i2 = frame + 0x30;
        int i3 = 7;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            i += 16;
            i3--;
            *Pointer<Quad>(i2) = quad;
            i2 += 16;
        } while (turn(i3 > 0));
        *Pointer<uint64_t>(i2) = *Pointer<uint64_t>(i);
        titleInitProcIFrame->textures[3].name = GetPackFile2(w.readBuffer, 0x1de0210 /* "start.img" */, 0);
        titleInitProcIFrame->textures[4].name = GetPackFile2(w.readBuffer, 0x1de0b18 /* "e305ex2.img" */, 0);
        titleInitProcIFrame->textures[5].name = GetPackFile2(w.readBuffer, 0x1de0b28 /* "s1202.img" */, 0);
        titleInitProcIFrame->textures[6].name = GetPackFile2(w.readBuffer, 0x1de0b38 /* "s2401.img" */, 0);
        titleInitProcIFrame->textures[7].name = GetPackFile2(w.readBuffer, 0x1de0230 /* "c01d01.img" */, 0);
        titleInitProcIFrame->textures[8].name = GetPackFile2(w.readBuffer, 0x1de0b48 /* "m18ashiba.img" */, 0);
        CTextureManager_Initialize(TexManager, 16352);
        CTextureManager_LoadTextureBlock2(TexManager, -1, frame + 0x30);
        titleCharaTex().texSlot[0] = 1;
        titleCharaTex().texSlot[1] = 2;
        titleCharaTex().texSlot[2] = 3;
        Float name2 = asFloat(sceneIPackNames().name2);
        *Pointer<uint64_t>(frame + 0x220) = *Pointer<uint64_t>(0x1ddba48);
        titleInitProcIFrame->packNames[2] = name2.bits;
        charaDataBuffer().used = 0;
        CCharacter_LoadPackData(Chara_3, w.readBuffer, 0x1de0408 /* "c01d.cfg" */, CharaDataBuffer_2, 0);
        for (int i4 = 0; turn(i4 < 3); i4++)
        {
            CCharacter_LoadPackData(Chara_3 + i4, w.readBuffer, titleInitProcIFrame->packNames[i4], CharaDataBuffer_2, 0);
            CFrameAttr_construct(frameAttributes);
            frameAttributes->scissor = 0;
            CFrame_SetAttr(Chara_3[i4].rootFrame, frameAttributes, 1, 4);
            Chara_3[i4].motionFrame = 1.0f;
            Chara_3[i4].motionSpeed = 0.05f;
            Chara_3[i4].stepMotion = 0;
            Chara_3[i4].lastMotion = 0;
        }
        opChara(g_machine.ram, 1).motionFrame = 23.0f;
        opChara(g_machine.ram, 0).clothWind = Wind_4.address;
        CCharacter_SetScale2(Chara_3 + 2, 20.0f, 20.0f, 20.0f);
        w.opObjCount = 0;
        w.opObjAnimeCount = 0;
        mapDataBuffer().used = 0;
        CMap_Initialize(OP_GroundMap);
        CMap_Initialize(OP_BuildingMap);
        CMap_Initialize(OP_BuildingMap2);
        CFrameAttr_construct(frameAttributes2);
        int loadMDSFile2 = LoadMDSFile2(GetPackFile2(w.readBuffer, 0x1de0b58 /* "s24g01_0.mds" */, 0), MapDataBuffer, 2, 0, 0);
        frameAttributes2->renderByte = 1;
        CFrame_SetAttr(loadMDSFile2, frameAttributes2, 1, 64);
        SetFrameAttr(loadMDSFile2, 1);
        Pointer<CMapObject> setObject(CMap_SetObject(OP_GroundMap, loadMDSFile2, 0, 0));
        vector3->x = 0.0f;
        vector3->y = 0.0f;
        vector3->z = 0.0f;
        callAt<void>(setObject->vtable->setPositionVec, int(setObject.address), int(vector3.address));
        vector32->x = 0.0f;
        vector32->y = 0.0f;
        vector32->z = 0.0f;
        callAt<void>(setObject->vtable->setRotationVec, int(setObject.address), int(vector32.address));
        int loadMDSFile22 = LoadMDSFile2(GetPackFile2(w.readBuffer, 0x1de0b68 /* "s24g02_0.mds" */, 0), MapDataBuffer, 2, 0, 0);
        frameAttributes2->renderByte = 1;
        CFrame_SetAttr(loadMDSFile22, frameAttributes2, 1, 64);
        SetFrameAttr(loadMDSFile22, 1);
        Pointer<CObjectFrame> setObject2(CMap_SetObject2(OP_BuildingMap, 0, loadMDSFile22, 0, 0));
        vector33->x = 0.0f;
        vector33->y = 0.0f;
        vector33->z = 0.0f;
        callAt<void>(setObject2->vtable->setPositionVec, int(setObject2.address), int(vector33.address));
        vector34->x = 0.0f;
        vector34->y = 0.0f;
        vector34->z = 0.0f;
        callAt<void>(setObject2->vtable->setRotationVec, int(setObject2.address), int(vector34.address));
        int loadMDSFile23 = LoadMDSFile2(GetPackFile2(w.readBuffer, 0x1de0b78 /* "s24g03_0.mds" */, 0), MapDataBuffer, 2, 0, 0);
        frameAttributes2->renderByte = 1;
        CFrame_SetAttr(loadMDSFile23, frameAttributes2, 1, 64);
        SetFrameAttr(loadMDSFile23, 1);
        Pointer<CObjectFrame> setObject22(CMap_SetObject2(OP_BuildingMap, 1, loadMDSFile23, 0, 0));
        vector35->x = 0.0f;
        vector35->y = 0.0f;
        vector35->z = 0.0f;
        callAt<void>(setObject22->vtable->setPositionVec, int(setObject22.address), int(vector35.address));
        vector36->x = 0.0f;
        vector36->y = 0.0f;
        vector36->z = 0.0f;
        callAt<void>(setObject22->vtable->setRotationVec, int(setObject22.address), int(vector36.address));
        int loadMDSFile24 = LoadMDSFile2(GetPackFile2(w.readBuffer, 0x1de0b88 /* "ship.mds" */, 0), MapDataBuffer, 2, 0, 0);
        frameAttributes2->renderByte = 1;
        CFrame_SetAttr(loadMDSFile24, frameAttributes2, 1, 64);
        SetFrameAttr(loadMDSFile24, 1);
        Pointer<CObjectFrame> setObject23(CMap_SetObject2(OP_BuildingMap, 2, loadMDSFile24, 0, 0));
        vector37->x = 0.0f;
        vector37->y = 0.0f;
        vector37->z = 0.0f;
        callAt<void>(setObject23->vtable->setPositionVec, int(setObject23.address), int(vector37.address));
        vector38->x = 0.0f;
        vector38->y = 0.0f;
        vector38->z = 0.0f;
        callAt<void>(setObject23->vtable->setRotationVec, int(setObject23.address), int(vector38.address));
        int loadMDSFile25 = LoadMDSFile2(GetPackFile2(w.readBuffer, 0x1de0b98 /* "s24g04_0.mds" */, 0), MapDataBuffer, 2, 0, 0);
        frameAttributes2->renderByte = 1;
        CFrame_SetAttr(loadMDSFile25, frameAttributes2, 1, 64);
        SetFrameAttr(loadMDSFile25, 1);
        Pointer<CObjectFrame> setObject24(CMap_SetObject2(OP_BuildingMap2, 0, loadMDSFile25, 0, 0));
        vector39->x = 0.0f;
        vector39->y = 0.0f;
        vector39->z = 0.0f;
        callAt<void>(setObject24->vtable->setPositionVec, int(setObject24.address), int(vector39.address));
        vector310->x = 0.0f;
        vector310->y = 0.0f;
        vector310->z = 0.0f;
        callAt<void>(setObject24->vtable->setRotationVec, int(setObject24.address), int(vector310.address));
        pathDataBuffer().used = 0;
        w.titleSceneSlot = -1;
        *Pointer<Quad>(frame + 0x170) = *Pointer<Quad>(0x1ddba60);
        for (int i4 = 0; turn(i4 < 2); i4++)
        {
            CCharacter_LoadPackData(Cam_2 + i4, w.readBuffer, titleInitProcIFrame->packNames2[i4], PathDataBuffer, 0);
            Cam_2[i4].motionFrame = 1.0f;
            Cam_2[i4].motionSpeed = 1.0f;
            Cam_2[i4].stepMotion = 0;
            Cam_2[i4].lastMotion = 0;
            Cam_2[i4].motionCamera = MainCamera_4.as<decomp::CCamera>();
        }
        w.opObjCount = 0;
        w.opObjAnimeCount = 0;
        OPAnalyz(0x1de0bb0 /* "sim:rmdat/rmdat9.cfg" */);
        OPMdsLoad();
    }

    // void DrawProcE(): the title's scene E drawn.
    DC_OVERLAY_FUNCTION(title, 0x1dcebe0, "DrawProcE__Fv", void, DrawProcE, ())
    {
        CTextureManager_ReloadTexture(TexManager, 0, 10);
        CMap_Draw(OP_GroundMap);
        if (titleScript().step == 10 && Cam_2[world().titleSceneSlot].motionFrame >= 70.0f)
            CCharacter_TexAnimeOn(Chara_3, 3);
        CTextureManager_ReloadTexture(TexManager, 0, 23);
        Pointer<CTexture> texture2(CTextureManager_GetTexture2(TexManager, 0x1de0488 /* "shadow_buff" */, -1));
        MGBeginDrawShadow(int(texture2->tex0));
        for (int i = 0; turn(i < 9); i++)
        {
            if (g_CScript_2->actors[i].on)
            {
                int n = (Chara_3 + i).address;
                CCharacter_ShadowStep(n);
                CCharacter_DrawShadow(n);
            }
        }
        MGEndDrawShadow(52);
        for (int i = 0; turn(i < 9); i++)
        {
            if (g_CScript_2->actors[i].on)
            {
                CTextureManager_ReloadTexture(TexManager, 0, CharaTex_2->texSlot[i]);
                int n = (Chara_3 + i).address;
                CCharacter_TextureAnime(n, CharaTex_2->texSlot[i]);
                CCharacter_Step(n);
                CCharacter_ClothStep(n, 0);
                CCharacter_Draw(n);
            }
        }
    }

    // WaterProcess(): it calls MGGetFBuffTex, CTextureManager::GetTexture, MGMoveImage, MGSetGsZBUF,
    // CFrame::SetPosition, rand, fptodp, dpmul and others.
    DC_OVERLAY_FUNCTION(title, 0x1dcb020, "WaterProcess__Fv", void, WaterProcess_title, ())
    {
        Frame<0x70> frame;
        Pointer<IntRect> intRect(frame + 0x20);
        Pointer<GsTex0Reg> gsTex0Reg(frame + 0x60);
        Pointer<GsZbufFields> gsZbufFields(frame + 0x68);
        MGGetFBuffTex(frame + 0x58);
        intRect->x = 0;
        intRect->y = 0;
        intRect->w = 640;
        intRect->h = 224;
        Pointer<CTexture> texture2(CTextureManager_GetTexture2(TexManager, 0x1ddffa0 /* "water_buff" */, -1));
        gsTex0Reg->value = texture2->tex0;
        MGMoveImage(frame + 0x58, intRect, gsTex0Reg, 0, 0, 0);
        Pointer<GsZbufReg>(gsZbufFields.address)->value = *mgZBuffer;
        gsZbufFields->mask = (gsZbufFields->mask & -2) | 1;
        MGSetGsZBUF(gsZbufFields);
        if (titleScript().act == 1)
        {
            *Pointer<Quad>(frame + 0x30) = *Pointer<Quad>(0x1ddb180);
            CFrame_SetPosition(AddressOf(Water_3 + 1, heights), frame + 0x30);
            uint64_t dpmul2 = dpmul(0x4012000000000000, fptodp(Float(rand())));
            CWater_Shake(Water_3, 12, 4, dptofp(dpadd(0x3fe0000000000000, dpdiv(dpmul2, litodp(0x7fffffff)))));
        }
        else
        {
            CCamera_GetRef(MainCamera_4, frame + 0x40);
            *Pointer<uint32_t>(frame + 0x44) = 0;
            CFrame_SetPosition(AddressOf(Water_3 + 1, heights), frame + 0x40);
            int fptosi2 = fptosi(32.0f * Float(rand()) / 2.1474836e+09f);
            CWater_Shake(Water_3, fptosi2, fptosi(32.0f * Float(rand()) / 2.1474836e+09f), -0.5f);
        }
        CWater_Hamon(Water_3);
        CWater_DrawVu1(Water_3, g_mgRenderInfo, GetVif1Packet(), 0);
        MGSetGsZBUF(mgZBuffer);
    }

    // DrawProcD(): it calls CTextureManager::ReloadTexture, CMap::Draw, CTextureManager::GetTexture, MGBeginDrawShadow,
    // CCharacter::ShadowStep, CCharacter::DrawShadow, MGEndDrawShadow, CCharacter::TextureAnime and others.
    DC_OVERLAY_FUNCTION(title, 0x1dce480, "DrawProcD__Fv", int, DrawProcD, ())
    {
        Frame<0x60> frame;
        CTextureManager_ReloadTexture(TexManager, 0, 10);
        CMap_Draw(OP_GroundMap);
        CMap_Draw(OP_BuildingMap);
        CTextureManager_ReloadTexture(TexManager, 0, 23);
        Pointer<CTexture> texture2(CTextureManager_GetTexture2(TexManager, 0x1de0488 /* "shadow_buff" */, -1));
        MGBeginDrawShadow(int(texture2->tex0));
        for (int i = 0; turn(i < 9); i++)
        {
            if (g_CScript_2->actors[i].on)
            {
                int n = (Chara_3 + i).address;
                CCharacter_ShadowStep(n);
                CCharacter_DrawShadow(n);
            }
        }
        MGEndDrawShadow(52);
        int i = 0;
        for (;;)
        {
            if (i >= 9)
            {
                CTextureManager_ReloadTexture(TexManager, 0, 22);
                *Pointer<uint64_t>(frame + 0x58) = *Pointer<uint64_t>(0x2a2298);
                return DepthOfField(frame + 0x58, 2, 32, 0);
            }
            loopTurned();
            if (g_CScript_2->actors[i].on)
            {
                CTextureManager_ReloadTexture(TexManager, 0, CharaTex_2->texSlot[i]);
                int n = (Chara_3 + i).address;
                CCharacter_TextureAnime(n, CharaTex_2->texSlot[i]);
                CCharacter_Step(n);
                CCharacter_ClothStep(n, 0);
                CCharacter_Draw(n);
            }
            i++;
        }
    }

    // DrawProcF(): it calls CTextureManager::ReloadTexture, CMap::Draw, CCharacter::Step, CCharacter::Draw,
    // CTextureManager::GetTexture, MGBeginDrawShadow, CCharacter::ShadowStep, CCharacter::DrawShadow and others.
    DC_OVERLAY_FUNCTION(title, 0x1dcf4a0, "DrawProcF__Fv", int, DrawProcF, ())
    {
        Frame<0x60> frame;
        CTextureManager_ReloadTexture(TexManager, 0, 10);
        CMap_Draw(OP_GroundMap);
        CMap_Draw(OP_BuildingMap);
        if (titleScript().actors[5].on)
        {
            CTextureManager_ReloadTexture(TexManager, 0, titleCharaTex().texSlot[5]);
            CCharacter_Step(AddressOf(DngEventMan, slots[66].rot));
            CCharacter_Draw(AddressOf(DngEventMan, slots[66].rot));
        }
        CTextureManager_ReloadTexture(TexManager, 0, 23);
        Pointer<CTexture> texture2(CTextureManager_GetTexture2(TexManager, 0x1de0488 /* "shadow_buff" */, -1));
        MGBeginDrawShadow(int(texture2->tex0));
        for (int i = 0; turn(i < 9); i++)
        {
            if (i != 5 && g_CScript_2->actors[i].on)
            {
                int n = (Chara_3 + i).address;
                CCharacter_ShadowStep(n);
                CCharacter_DrawShadow(n);
            }
        }
        MGEndDrawShadow(52);
        int i = 0;
        for (;;)
        {
            if (i >= 9)
            {
                CTextureManager_ReloadTexture(TexManager, 0, 22);
                *Pointer<uint64_t>(frame + 0x58) = *Pointer<uint64_t>(0x2a22a8);
                return DepthOfField(frame + 0x58, 2, 32, 0);
            }
            loopTurned();
            if (g_CScript_2->actors[i].on && i != 5)
            {
                CTextureManager_ReloadTexture(TexManager, 0, CharaTex_2->texSlot[i]);
                int n = (Chara_3 + i).address;
                CCharacter_TextureAnime(n, CharaTex_2->texSlot[i]);
                CCharacter_Step(n);
                CCharacter_ClothStep(n, 0);
                CCharacter_Draw(n);
            }
            i++;
        }
    }

    // DrawProcG(): it calls CTextureManager::ReloadTexture, CMap::Draw, CTextureManager::GetTexture, MGBeginDrawShadow,
    // CCharacter::ShadowStep, CCharacter::DrawShadow, MGEndDrawShadow, CCharacter::Step and others.
    DC_OVERLAY_FUNCTION(title, 0x1dcfcf0, "DrawProcG__Fv", int, DrawProcG, ())
    {
        Frame<0x50> frame;
        CTextureManager_ReloadTexture(TexManager, 0, 10);
        CMap_Draw(OP_GroundMap);
        CMap_Draw(OP_BuildingMap);
        CTextureManager_ReloadTexture(TexManager, 0, 23);
        Pointer<CTexture> texture2(CTextureManager_GetTexture2(TexManager, 0x1de0488 /* "shadow_buff" */, -1));
        MGBeginDrawShadow(int(texture2->tex0));
        for (int i = 0; turn(i < 9); i++)
        {
            if (g_CScript_2->actors[i].on)
            {
                int n = (Chara_3 + i).address;
                CCharacter_ShadowStep(n);
                CCharacter_DrawShadow(n);
            }
        }
        MGEndDrawShadow(52);
        int i = 0;
        for (;;)
        {
            if (i >= 9)
            {
                CTextureManager_ReloadTexture(TexManager, 0, 22);
                *Pointer<uint64_t>(frame + 0x48) = *Pointer<uint64_t>(0x2a22b0);
                return DepthOfField(frame + 0x48, 2, 32, 0);
            }
            loopTurned();
            if (g_CScript_2->actors[i].on)
            {
                CTextureManager_ReloadTexture(TexManager, 0, CharaTex_2->texSlot[i]);
                int n = (Chara_3 + i).address;
                CCharacter_Step(n);
                CCharacter_ClothStep(n, 0);
                CCharacter_Draw(n);
            }
            i++;
        }
    }
}
