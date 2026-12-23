// The title screen (TitleInit, TitleLoop, TitleDraw): its state left guest RAM for the native world (world.h:
// title...).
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

    // void TitleInit(int): the title screen set up: its model, scenes (CSc), state cleared (title...).
    DC_OVERLAY_FUNCTION(title, 0x1dd1ab0, "TitleInit__Fi", void, TitleInit, (int returning))
    {
        Frame<0x1a0> frame;
        Pointer<TitleInitFrame> titleInitFrame(frame + 0x0);
        Pointer<FVector> position(frame + 0x160);
        World &w = world();
        InitializeDataBuffer();
        SetDataBuffer(VisualData, 200000);
        SetDataBuffer(MotionData, 500000);
        SetDataBuffer(TextureData, 300000);
        SetPacketReadBuffer(40000, 300000);
        MGSetRenderInfo(Float(750), 4.0f, Float(65535));
        CCamera_SetRef3(Camera, 0, 0.0f, 0.0f, 0.0f);
        CCamera_SetPos2(Camera, 0, 0.0f, 0.0f, 0.0f);
        CCameraFollow_SetFollow(FCamera, 0.0f, 0.0f, 0.0f);
        CCameraFollow_SetAngle(FCamera, 0.0f);
        CCameraFollow_SetDistance(FCamera, 180.0f);
        CCameraFollow_SetHeight(FCamera, 2.0f);
        MGSetBGColor2(0.0f, 0.0f, 0.0f, 128.0f);
        setbilinear(1);
        copyBlock(AddressOf(titleInitFrame, fixedTextures[0]), 0x1ddbac0, 84, 16);
        CTextureManager_Initialize(TexManager, 16352);
        CTextureManager_LoadTextureBlock3(TexManager, -1, AddressOf(titleInitFrame, fixedTextures[0]), w.readBuffer);
        LoadFileMenuData("stayframe.img", w.readBuffer);
        CTextureManager_EnterFixTextureZ(TexManager, w.readBuffer);
        LoadFile("titledat/title.pak", w.readBuffer, 0);
        copyBlock(AddressOf(titleInitFrame, textures[0]), 0x1ddbb20, 168, 32);
        titleInitFrame->textures[4].name = GetPackFile2(w.readBuffer, "bg.img", 0);
        titleInitFrame->textures[5].name = GetPackFile2(w.readBuffer, "title.img", 0);
        titleInitFrame->textures[6].name = GetPackFile2(w.readBuffer, "main.img", 0);
        titleInitFrame->textures[7].name = GetPackFile2(w.readBuffer, "pat01.img", 0);
        titleInitFrame->textures[8].name = GetPackFile2(w.readBuffer, "pat02.img", 0);
        titleInitFrame->textures[9].name = GetPackFile2(w.readBuffer, "start.img", 0);
        titleInitFrame->textures[10].name = GetPackFile2(w.readBuffer, "start3.img", 0);
        titleInitFrame->textures[11].name = GetPackFile2(w.readBuffer, "icon01.img", 0);
        titleInitFrame->textures[12].name = GetPackFile2(w.readBuffer, "trial.img", 0);
        CTextureManager_LoadTextureBlock2(TexManager, -1, AddressOf(titleInitFrame, textures[0]));
        w.titleModel = LoadMDSFile(GetPackFile2(w.readBuffer, "sky.mds", 0), 2, 0).address;
        position->x = 0.0f;
        position->y = 0.0f;
        position->z = -28.0f;
        CFrame_SetPosition(w.titleModel, position);
        CCharacter_LoadPackData(Cloud_2, w.readBuffer, "cloud.cfg", MotionData, 0);
        titleCloud().motion.state.time = 100.0f;
        titleCloud().motion.state.blendStep = 0.1f;
        titleCloud().motion.state.motion = 0;
        titleCloud().motion.state.motionPlaying = 0;
        titleCloud().motion.state.blending = 0;
        titleCloud().motionNo = 0;
        CCharacter_SetPosition3(Cloud_2, 0.0f, 0.0f, -5.0f);
        CCharacter_LoadPackData(Logo, w.readBuffer, "logo.cfg", MotionData, 0);
        titleLogo().motion.state.time = 1.0f;
        titleLogo().motion.state.blendStep = 0.1f;
        titleLogo().motion.state.motion = 0;
        titleLogo().motion.state.motionPlaying = 0;
        titleLogo().motion.state.blending = 0;
        titleLogo().motionNo = 0;
        copyBlock(AddressOf(titleInitFrame, packNames[0]), 0x1ddbbd0 /* "logo_p1.cfg", "logo_p2.cfg", "logo_p3.cfg", "logo_p4.cfg", "logo_p5.cfg", "logo_p6.cfg", "logo_p7.cfg", "logo_p8.cfg", "logo_p9.cfg" */, 36, 16);
        for (int packName = 0; turn(packName < 9); packName++)
        {
            Pointer<CCharacter> character = Spark + packName;
            CCharacter_LoadPackData(character, w.readBuffer, titleInitFrame->packNames[packName], MotionData, 0);
            Spark[packName].motion.state.time = 1.0f;
            Spark[packName].motion.state.blendStep = 0.1f;
            Spark[packName].motion.state.motion = 0;
            Spark[packName].motion.state.motionPlaying = 0;
            Spark[packName].motion.state.blending = 0;
            Spark[packName].motionNo = 0;
            CCharacter_SetPosition3(character, 0.0f, 11.599f, -19.099f);
        }
        CSound_SetReverb(CSnd, 0, 4, 5);
        CSound_SetReverb(CSnd, 1, 0, 0);
        CSound_LoadSoundFileFromPack(CSnd, "title.txt", w.readBuffer);
        CSound_SetVol(CSnd, 15, 256);
        CSound_SetVol(CSnd, 14, 256);
        CSound_SetVol(CSnd, 13, 256);
        CSound_SetVol(CSnd, 12, 256);
        CSound_SQ_Play(CSnd, 1, 0);
        w.titleStep = 0;
        w.titleLogoAlpha = 0;
        w.titleSceneC = 0;
        w.titleSceneB = 0;
        w.titleScene = 0;
        w.titleFade = 0;
        w.titleFadeB = 0;
        w.titleOut = 0;
        w.titleFlag = 0;
        w.titleLoopWait = 0;
        w.titleMode = 0;
        CFade->level = 0;
        CSprite_Init(g_CSprite);
        CLogo_Init(g_CLogo);
        CCursol_Init(g_CCursol);
        if (returning == 1)
        {
            titleCursol().selected = 1;
            CCursol_Set(g_CCursol, 316.0f);
            for (int i = 0; turn(i < 10); i++)
                CCursol_Move(g_CCursol);
        }
        CGamePad_SetAutoRepeat(GamePad, 20480, 30, 9);
        CGamePad_MenuModeOn(GamePad, 120);
    }

    // int TitleLoop(): the title screen's frame by its mode: the scenes, the choice; nonzero when done.
    DC_OVERLAY_FUNCTION(title, 0x1dd2220, "TitleLoop__Fv", int, TitleLoop, ())
    {
        Frame<0x80> frame;
        Pointer<FVector> pos(frame + 0x20);
        Pointer<FMatrix> matrix(frame + 0x30);
        Pointer<uint32_t> values(frame + 0x78);
        World &w = world();
        CCamera_GetPos(FCamera, pos);
        CCameraFollow_Step(FCamera, 1);
        CCamera_GetCameraMatrix(FCamera, matrix);
        MGSetViewMatrix2(matrix, pos);
        CCharacter_Step(Cloud_2);
        int titleMode = w.titleMode;
        if (uint32_t(titleMode) < 15)
        {
            jumpTable();
            switch (titleMode)
            {
            case 0:
            {
                if (CScFader_In(CFade))
                    w.titleMode = 2;
                if (CGamePad_Down(GamePad, 2048) && w.titleLoopWait >= 17)
                {
                    CScFader_Skip(CFade);
                    w.titleMode = 3;
                }
                if (w.titleLoopWait < 100)
                    w.titleLoopWait++;
                break;
            }
            case 1:
                if (CScFader_In2(CFade))
                    w.titleMode = 4;
                break;
            case 2:
            {
                if (w.titleStep < 120)
                    w.titleStep++;
                else
                    w.titleMode = 3;
                if (CGamePad_Down(GamePad, 2048))
                    w.titleMode = 3;
                break;
            }
            case 3:
                if (!CSprite_Se(g_CSprite))
                    TiPlayVolSE(14, 38, 21, 1.0f);
                CSprite_Move(g_CSprite);
                if (CGamePad_Down(GamePad, 2048))
                {
                    titleLogo().motion.state.time = 116.0f;
                    w.titleScene = 128;
                    titleSprite().timer = 700.0f;
                }
                if (titleSprite().timer > 100.0f)
                {
                    if (titleLogo().motion.state.time < 116.0f)
                    {
                        for (int i = 0; turn(i < 9); i++)
                            CCharacter_Step(Spark + i);
                        CCharacter_Step(Logo);
                        CLogo_Fade(g_CLogo);
                    }
                    else
                    {
                        if (w.titleScene < 128)
                            w.titleScene++;
                        else
                        {
                            w.titleSceneB = (w.titleSceneB + 2) & 127;
                            w.titleFadeB++;
                            if (w.titleFadeB >= 500)
                                w.titleFadeB = 500;
                        }
                        CLogo_Move(g_CLogo);
                    }
                    if (w.titleScene >= 128 && CGamePad_Down(GamePad, 2048))
                    {
                        TiPlayVolSE(13, 122, 25, 1.0f);
                        w.titleMode = 4;
                        w.titleFade = 0;
                    }
                    if (w.titleScene >= 128)
                    {
                        int titleFade = w.titleFade;
                        if (titleFade >= 1801)
                        {
                            titleCursol().selected = 3;
                            w.titleMode = 7;
                        }
                        else
                            w.titleFade = titleFade + 1;
                    }
                }
                break;
            case 4:
                CLogo_Move(g_CLogo);
                if (CCursol_Move(g_CCursol))
                {
                    if (CGamePad_Down(GamePad, 4096))
                    {
                        titleCursol().selected--;
                        w.titleFade = 0;
                        TiPlayVolSE(13, 122, 24, 1.0f);
                    }
                    if (CGamePad_Down(GamePad, 16384))
                    {
                        titleCursol().selected++;
                        w.titleFade = 0;
                        TiPlayVolSE(13, 122, 24, 1.0f);
                    }
                    if (titleCursol().selected < 0)
                        titleCursol().selected = 2;
                    if (titleCursol().selected >= 3)
                        titleCursol().selected = 0;
                    switch (titleCursol().selected)
                    {
                    case 0:
                        CCursol_Set(g_CCursol, 288.0f);
                        break;
                    case 1:
                        CCursol_Set(g_CCursol, 316.0f);
                        break;
                    case 2:
                        CCursol_Set(g_CCursol, 348.0f);
                        break;
                    }
                    if (CGamePad_Down(GamePad, 2048) || CGamePad_Down(GamePad, 64))
                    {
                        TiPlayVolSE(14, 38, 20, 1.0f);
                        w.titleMode = 5;
                        w.titleFade = 0;
                    }
                    if (CGamePad_Down(GamePad, 32))
                    {
                        w.titleLogoAlpha = 0;
                        w.titleSceneC = 0;
                        w.titleSceneB = 0;
                        w.titleScene = 0;
                        CSprite_Init(g_CSprite);
                        CLogo_Init(g_CLogo);
                        CCursol_Init(g_CCursol);
                        w.titleMode = 3;
                        w.titleFade = 0;
                    }
                    int titleFade = w.titleFade;
                    if (titleFade >= 1801)
                    {
                        titleCursol().selected = 3;
                        w.titleMode = 7;
                    }
                    else
                        w.titleFade = titleFade + 1;
                }
                break;
            case 5:
                CLogo_Move(g_CLogo);
                w.titleFlag = 1;
                w.titleOut++;
                if (w.titleOut >= 61)
                    w.titleMode = 6;
                break;
            case 6:
                w.titleOut++;
                if (CScFader_Out(CFade))
                {
                    int select = CCursol_GetSelect(g_CCursol);
                    switch (select)
                    {
                    case 0:
                        w.titleMode = 8;
                        break;
                    case 1:
                        w.titleMode = 10;
                        break;
                    case 2:
                        w.titleMode = 12;
                        break;
                    }
                }
                break;
            case 7:
                if (CScFader_Out(CFade))
                {
                    SndStopAllSe();
                    CSound_Stop(CSnd, 0);
                    CSound_StopVoice(CSnd, 0);
                    w.titleMode = 14;
                }
                break;
            case 8:
                SndStopAllSe();
                CSound_Stop(CSnd, 0);
                CSound_StopVoice(CSnd, 0);
                CSound_SetReverb(CSnd, 0, 4, 40);
                CSound_SetVol(CSnd, 15, 256);
                CSound_SetVol(CSnd, 14, 256);
                CSound_SetVol(CSnd, 13, 256);
                CSound_SetVol(CSnd, 12, 256);
                CSound_SQ_Play(CSnd, 0, 0);
                TiPlayVolSE(15, 16, 24, 0.5f);
                setAll(values, {2, 60});
                InitOpeningBook(w.readBuffer, values);
                w.titleMode = 9;
                break;
            case 9:
                if (OpeningBookKey())
                    w.titleMode = 14;
                break;
            case 10:
                InitMenuSave(0, 2, 0);
                w.titleMode = 11;
                break;
            case 11:
            {
                int result = MenuSaveKey();
                switch (result)
                {
                case 0:
                    CScFader_In(CFade);
                    break;
                case 1:
                    MapJump(w.saveDataPtr->mapNo, -1);
                    w.titleMode = 14;
                    break;
                case 2:
                    w.titleFlag = 0;
                    CFade->level = 0;
                    w.titleMode = 1;
                    break;
                }
                break;
            }
            case 12:
                InitMenuOption(0, 2, 0);
                w.titleMode = 13;
                break;
            case 13:
                CScFader_In(CFade);
                if (MenuOptionKey())
                {
                    w.titleFlag = 0;
                    CFade->level = 0;
                    w.titleMode = 1;
                }
                break;
            default:
                SndStopAllSe();
                CSound_Stop(CSnd, 0);
                CSound_StopVoice(CSnd, 0);
                return CCursol_GetSelect(g_CCursol) + 1;
            }
        }
        TitleDraw();
        CSound_Step(CSnd);
        return 0;
    }

    // void TitleDraw(): the title screen drawn: its scenes, the logo, the menu.
    DC_OVERLAY_FUNCTION(title, 0x1dd2c10, "TitleDraw__Fv", void, TitleDraw, ())
    {
        Frame<0x4a0> frame;
        Pointer<FVector> direction(frame + 0x30);
        Pointer<FVector> direction2(frame + 0x40);
        Pointer<FVector> direction3(frame + 0x50);
        Pointer<FMatrix> light(frame + 0x60);
        Pointer<FMatrix> color(frame + 0xa0);
        Pointer<FVector> direction4(frame + 0xe0);
        Pointer<FVector> direction5(frame + 0xf0);
        Pointer<FVector> direction6(frame + 0x100);
        Pointer<FMatrix> light2(frame + 0x110);
        Pointer<FMatrix> color2(frame + 0x150);
        Pointer<FVector> color3(frame + 0x190);
        Pointer<ScreenRect> screenRect(frame + 0x1a0);
        Pointer<CTexture> texture(frame + 0x1b0);
        Pointer<IntRect> dest(frame + 0x200);
        Pointer<IntRect> source(frame + 0x210);
        Pointer<IntRect> dest2(frame + 0x220);
        Pointer<IntRect> source2(frame + 0x230);
        Pointer<IntRect> dest3(frame + 0x240);
        Pointer<IntRect> source3(frame + 0x250);
        Pointer<IntRect> intRect(frame + 0x260);
        Pointer<IntRect> intRect2(frame + 0x270);
        Pointer<IntRect> intRect3(frame + 0x2a0);
        Pointer<IntRect> intRect4(frame + 0x2b0);
        Pointer<IntRect> intRect5(frame + 0x2c0);
        Pointer<IntRect> intRect6(frame + 0x2d0);
        Pointer<IntRect> intRect7(frame + 0x2e0);
        Pointer<IntRect> intRect8(frame + 0x2f0);
        Pointer<IntRect> intRect9(frame + 0x300);
        Pointer<IntRect> intRect10(frame + 0x310);
        Pointer<IntRect> intRect11(frame + 0x320);
        Pointer<IntRect> intRect12(frame + 0x330);
        Pointer<IntRect> intRect13(frame + 0x340);
        Pointer<IntRect> intRect14(frame + 0x350);
        Pointer<IntRect> intRect15(frame + 0x360);
        Pointer<IntRect> intRect16(frame + 0x370);
        Pointer<IntRect> intRect17(frame + 0x380);
        Pointer<IntRect> intRect18(frame + 0x390);
        Pointer<IntRect> intRect19(frame + 0x3a0);
        Pointer<IntRect> intRect20(frame + 0x3b0);
        Pointer<IntRect> intRect21(frame + 0x3c0);
        Pointer<IntRect> intRect22(frame + 0x3d0);
        Pointer<IntRect> intRect23(frame + 0x3e0);
        Pointer<IntRect> intRect24(frame + 0x3f0);
        Pointer<IntRect> intRect25(frame + 0x400);
        Pointer<IntRect> intRect26(frame + 0x410);
        Pointer<IntRect> intRect27(frame + 0x420);
        Pointer<IntRect> intRect28(frame + 0x430);
        Pointer<IntRect> intRect29(frame + 0x440);
        Pointer<IntRect> intRect30(frame + 0x450);
        Pointer<GsTestFields> gsTestFields(frame + 0x480);
        Pointer<GsTex0Reg> gsTex0Reg(frame + 0x488);
        Pointer<GsTex0Reg> gsTex0Reg2(frame + 0x490);
        Pointer<GsTex0Reg> gsTex0Reg3(frame + 0x498);
        World &w = world();
        *direction = FVector{2.4578f, 9.9294f, -2.8074f, 0.0f};
        *direction2 = FVector{4.6086f, -10.4028f, -0.8286f, 0.0f};
        *direction3 = FVector{0.0f, 0.0f, -10.0f, 0.0f};
        copyBlock(color, 0x1ddbc30, 64, 16);
        *direction4 = FVector{0.0f, 6.0f, -8.0f, 0.0f};
        *direction5 = FVector{0.0f, 0.0f, 0.0f, 0.0f};
        *direction6 = FVector{0.0f, 0.0f, 0.0f, 0.0f};
        copyBlock(color2, 0x1ddbca0, 64, 16);
        *color3 = FVector{0.0f, 0.0f, 0.0f, 100.0f};
        if (w.titleMode && (w.titleMode != 6 || CCursol_GetSelect(g_CCursol)) && w.titleMode != 7)
            color3->w = 128.0f;
        else
            color3->w = Float(CScFader_Get(CFade, 128));
        MGSetAmbient(color3);
        sceVu0Normalize(direction, direction);
        sceVu0Normalize(direction2, direction2);
        sceVu0Normalize(direction3, direction3);
        sceVu0NormalLightMatrix(light, direction, direction2, direction3);
        MGSetPLight(light, color);
        if (w.titleMode != 9 && w.titleMode != 14)
        {
            CTextureManager_ReloadTexture(TexManager, GetVif1Packet(), 0);
            Float y = titleRot().y + 0.001f;
            titleRot().y = y;
            if (y > 3.14f)
                titleRot().y -= 6.28f;
            CFrame_SetRotation(w.titleModel, titleRot().x, titleRot().y, titleRot().z);
            MGDraw(w.titleModel);
        }
        if (w.titleMode != 9 && w.titleMode != 14)
        {
            CTextureManager_ReloadTexture(TexManager, GetVif1Packet(), 1);
            if (w.titleMode && (w.titleMode != 6 || CCursol_GetSelect(g_CCursol)) && w.titleMode != 7)
                color3->w = 100.0f;
            else
                color3->w = Float(CScFader_Get(CFade, 100));
            MGSetAmbient(color3);
            CCharacter_Draw(Cloud_2);
        }
        if (w.titleMode || CScFader_Get(CFade, 128) >= 4)
        {
            MGSetGsTEST(gsTestFields);
            gsTestFields->alphaFail &= -65;
            gsTestFields->alphaTest &= -2;
            MGSetGsTEST(gsTestFields);
            setbilinear(1);
            *source = {1, 0, 639, 45};
            *dest = {0, 0, 640, 85};
            int vif1Packet = GetVif1Packet();
            set2DSprite3(vif1Packet, CTextureManager_GetTexture2(TexManager, "frame_image", -1), dest, source, 112);
            for (int i = 1; turn(i < 4); i++)
            {
                source2->x = 1;
                int stripe = i * 7;
                source2->y = stripe * 6;
                source2->w = 639;
                source2->h = 45;
                *dest2 = {0, stripe * 12 + 1, 640, 84};
                vif1Packet = GetVif1Packet();
                set2DSprite3(vif1Packet, CTextureManager_GetTexture2(TexManager, "frame_image", -1), dest2, source2, 114);
            }
            *source3 = {1, 167, 639, 57};
            *dest3 = {0, 336, 640, 105};
            vif1Packet = GetVif1Packet();
            set2DSprite3(vif1Packet, CTextureManager_GetTexture2(TexManager, "frame_image", -1), dest3, source3, 114);
            *intRect2 = {1, 220, 639, 3};
            *intRect = {0, 440, 640, 8};
            vif1Packet = GetVif1Packet();
            set2DSprite3(vif1Packet, CTextureManager_GetTexture2(TexManager, "frame_image", -1), intRect, intRect2, 114);
            MGSetGsTEST(0);
        }
        MGGetFBuffTex(gsTex0Reg);
        Pointer<CTexture> texture2 = CTextureManager_GetTexture2(TexManager, "frame_image", -1);
        gsTex0Reg2->value = texture2->tex0;
        *Pointer<uint16_t>(frame + 0x48a) = (*Pointer<uint16_t>(frame + 0x48a) & -1009) | 16;
        MGStretchMoveImage(gsTex0Reg, Rect(0, 0, 10240, 3584), gsTex0Reg2, Rect(0, 0, 10240, 3584));
        MGClearZBuffer(0);
        switch (w.titleMode)
        {
        case 1:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        {
            sceVu0Normalize(direction4, direction4);
            sceVu0Normalize(direction5, direction5);
            sceVu0Normalize(direction6, direction6);
            sceVu0NormalLightMatrix(light2, direction4, direction5, direction6);
            MGSetPLight(light2, color2);
            CLogo_Sparkdraw(g_CLogo, titleLogo().motion.state.time);
            CLogo_Draw(g_CLogo);
            *intRect4 = {0, 0, 288, 170};
            *intRect3 = {0, 62, 288, 170};
            int vif1Packet = GetVif1Packet();
            texture2 = CTextureManager_GetTexture2(TexManager, "main", -1);
            set2DSprite3(vif1Packet, texture2, intRect3, intRect4, CScFader_Get(CFade, w.titleLogoAlpha) & 255);
            *intRect6 = {288, 50, 72, 190};
            *intRect5 = {288, 112, 72, 190};
            vif1Packet = GetVif1Packet();
            texture2 = CTextureManager_GetTexture2(TexManager, "main", -1);
            set2DSprite3(vif1Packet, texture2, intRect5, intRect6, CScFader_Get(CFade, w.titleLogoAlpha) & 255);
            *intRect8 = {360, 80, 412, 160};
            *intRect7 = {360, 142, 412, 160};
            vif1Packet = GetVif1Packet();
            texture2 = CTextureManager_GetTexture2(TexManager, "main", -1);
            set2DSprite3(vif1Packet, texture2, intRect7, intRect8, CScFader_Get(CFade, w.titleLogoAlpha) & 255);
            color3->w = Float(CScFader_Get(CFade, 128));
            MGSetAmbient(color3);
            if (CScFader_Get(CFade, 128) == 128)
                CSprite_Draw(g_CSprite);
            *intRect10 = {0, 64, 512, 64};
            *intRect9 = {64, 362, 512, 64};
            vif1Packet = GetVif1Packet();
            texture2 = CTextureManager_GetTexture2(TexManager, "start", -1);
            set2DSprite3(vif1Packet, texture2, intRect9, intRect10, CScFader_Get(CFade, w.titleScene) & 255);
            if (w.titleMode == 3)
            {
                *intRect12 = {0, 0, 512, 64};
                *intRect11 = {64, 296, 512, 64};
                vif1Packet = GetVif1Packet();
                texture2 = CTextureManager_GetTexture2(TexManager, "start", -1);
                set2DSprite3(vif1Packet, texture2, intRect11, intRect12, CScFader_Get(CFade, w.titleSceneB) & 255);
            }
            else
            {
                if (!w.titleFlagB)
                {
                    w.titleSceneE = 128;
                    w.titleFlagB = 1;
                }
                if (w.titleFlag)
                {
                    if (!(w.titleOut % 3))
                        w.titleSceneE = 32;
                    else
                        w.titleSceneE = 128;
                }
                else
                    w.titleSceneE = 128;
                int select = CCursol_GetSelect(g_CCursol);
                switch (select)
                {
                case 0:
                {
                    *intRect14 = {0, 0, 256, 32};
                    *intRect13 = {193, 280, 256, 32};
                    vif1Packet = GetVif1Packet();
                    texture2 = CTextureManager_GetTexture2(TexManager, "start3", -1);
                    set2DSprite3(vif1Packet, texture2, intRect13, intRect14, CScFader_Get(CFade, w.titleSceneE) & 255);
                    *intRect16 = {0, 32, 256, 32};
                    *intRect15 = {193, 312, 256, 32};
                    vif1Packet = GetVif1Packet();
                    texture2 = CTextureManager_GetTexture2(TexManager, "start3", -1);
                    set2DSprite3(vif1Packet, texture2, intRect15, intRect16, CScFader_Get(CFade, 32) & 255);
                    *intRect18 = {0, 64, 256, 32};
                    *intRect17 = {193, 344, 256, 32};
                    vif1Packet = GetVif1Packet();
                    texture2 = CTextureManager_GetTexture2(TexManager, "start3", -1);
                    set2DSprite3(vif1Packet, texture2, intRect17, intRect18, CScFader_Get(CFade, 32) & 255);
                    break;
                }
                case 1:
                {
                    *intRect20 = {0, 0, 256, 32};
                    *intRect19 = {193, 280, 256, 32};
                    vif1Packet = GetVif1Packet();
                    texture2 = CTextureManager_GetTexture2(TexManager, "start3", -1);
                    set2DSprite3(vif1Packet, texture2, intRect19, intRect20, CScFader_Get(CFade, 32) & 255);
                    *intRect22 = {0, 32, 256, 32};
                    *intRect21 = {193, 312, 256, 32};
                    vif1Packet = GetVif1Packet();
                    texture2 = CTextureManager_GetTexture2(TexManager, "start3", -1);
                    set2DSprite3(vif1Packet, texture2, intRect21, intRect22, CScFader_Get(CFade, w.titleSceneE) & 255);
                    *intRect24 = {0, 64, 256, 32};
                    *intRect23 = {193, 344, 256, 32};
                    vif1Packet = GetVif1Packet();
                    texture2 = CTextureManager_GetTexture2(TexManager, "start3", -1);
                    set2DSprite3(vif1Packet, texture2, intRect23, intRect24, CScFader_Get(CFade, 32) & 255);
                    break;
                }
                case 2:
                {
                    *intRect26 = {0, 0, 256, 32};
                    *intRect25 = {193, 280, 256, 32};
                    vif1Packet = GetVif1Packet();
                    texture2 = CTextureManager_GetTexture2(TexManager, "start3", -1);
                    set2DSprite3(vif1Packet, texture2, intRect25, intRect26, CScFader_Get(CFade, 32) & 255);
                    *intRect28 = {0, 32, 256, 32};
                    *intRect27 = {193, 312, 256, 32};
                    vif1Packet = GetVif1Packet();
                    texture2 = CTextureManager_GetTexture2(TexManager, "start3", -1);
                    set2DSprite3(vif1Packet, texture2, intRect27, intRect28, CScFader_Get(CFade, 32) & 255);
                    *intRect30 = {0, 64, 256, 32};
                    *intRect29 = {193, 344, 256, 32};
                    vif1Packet = GetVif1Packet();
                    texture2 = CTextureManager_GetTexture2(TexManager, "start3", -1);
                    set2DSprite3(vif1Packet, texture2, intRect29, intRect30, CScFader_Get(CFade, w.titleSceneE) & 255);
                    break;
                }
                }
                if (w.titleMode != 7)
                {
                    setbilinear(0);
                    w.cursorVibeCnt++;
                    *screenRect = {0, 0, 32, 32};
                    int pos = CCursol_GetPos(g_CCursol);
                    texture2 = CTextureManager_GetTexture2(TexManager, "icon01", -1);
                    DrawObjectVibe2(225, pos, texture2, screenRect, 128, CScFader_Get(CFade, 128));
                    setbilinear(1);
                }
            }
            break;
        }
        case 9:
            CTextureManager_ReloadTexture(TexManager, GetVif1Packet(), 2);
            OpeningBookDraw();
            break;
        case 11:
            CTextureManager_ReloadTexture(TexManager, GetVif1Packet(), 2);
            DrawMenuSave(0);
            break;
        case 13:
            CTextureManager_ReloadTexture(TexManager, GetVif1Packet(), 2);
            DrawMenuOption();
            break;
        }
        MGGetFBuffBackTex(gsTex0Reg3);
        CTexture_construct(texture);
        texture->tex0 = gsTex0Reg3->value;
        set2DSprite6(0, texture, Rect(0, 0, 640, 448), Rect(0, 0, 640, 224), 128, 128, 128, 35);
    }

    // __sinit_title.cpp: the title overlay's statics built (its cameras, scenes and lights: their constructors and
    // destructors registered), the title's mode 0.
    DC_OVERLAY_FUNCTION(title, 0x1de1860, "__sinit_title.cpp", void, __sinit_title_cpp, ())
    {
        game_register_global_object(CCamera_construct(Camera, 4.0f).address, CCamera_destroy.address, 0x1e51610);
        game_register_global_object(CCameraFollow_construct(FCamera, 60.0f, 20.0f, 0.0f, 4.0f).address, CCameraFollow_destroy.address, 0x1e518e0);
        CObject_construct2(Cloud_2, 1.0f);
        titleCloud().vtable = CCharacterVtable;
        CTextureAnime_construct2(AddressOf(Cloud_2, texAnime), 0, 0);
        game_construct_array(AddressOf(Cloud_2, motions), MotionParam_construct.address, 0, 128, 8);
        game_construct_array(AddressOf(Cloud_2, shadowMotions), MotionParam_construct.address, 0, 128, 8);
        game_construct_array(AddressOf(Cloud_2, pointLights[0]), CFakePointLight_construct.address, 0, 48, 2);
        titleCloud().vtable->initialize(Cloud_2);
        CObject_construct2(Logo, 1.0f);
        titleLogo().vtable = CCharacterVtable;
        CTextureAnime_construct2(AddressOf(Logo, texAnime), 0, 0);
        game_construct_array(AddressOf(Logo, motions), MotionParam_construct.address, 0, 128, 8);
        game_construct_array(AddressOf(Logo, shadowMotions), MotionParam_construct.address, 0, 128, 8);
        game_construct_array(AddressOf(Logo, pointLights[0]), CFakePointLight_construct.address, 0, 48, 2);
        titleLogo().vtable->initialize(Logo);
        game_construct_array(Spark, CCharacter_construct.address, 0, 4528, 9);
        world().titleMode = 0;
        CFade->level = 0;
        CSprite_construct(g_CSprite);
        CLogo_construct(g_CLogo);
        CCursol_construct(g_CCursol);
    }

    // void CLogo::Move(): the logo fading in by 4 to 128 (titleLogoAlpha), out once past 64.
    DC_OVERLAY_FUNCTION(title, 0x1dd43d0, "Move__5CLogoFv", void, CLogo_Move, (Pointer<CLogo> self))
    {
        World &w = world();
        if (w.titleLogoAlpha < 128)
            w.titleLogoAlpha += 4;
        if (w.titleLogoAlpha < 65)
            return;
        CLogo_FadeOut(self);
    }

    // CLogo::CLogo(): a leaf (no calls).
    DC_OVERLAY_FUNCTION(title, 0x1dd3e00, "__ct__5CLogoFv", void, CLogo_construct, (Pointer<CLogo> self))
    {
        for (int i = 0; turn(i < 9); i++)
            self->alphas[i] = 0;
        self->fadeFrame = 0;
        self->word4C = 0;
    }

    // CLogo::Init(): it calls CFrame::SetPosition.
    DC_OVERLAY_FUNCTION(title, 0x1dd3e40, "Init__5CLogoFv", void, CLogo_Init, (Pointer<CLogo> self))
    {
        for (int i = 0; turn(i < 9); i++)
        {
            self->alphas[i] = 0;
            self->glows[i] = 40;
        }
        self->fadeFrame = 0;
        self->word4C = 0;
        self->position.x = 0.0f;
        self->position.y = 13.599f;
        self->position.z = -19.099001f;
        CFrame_SetPosition(titleLogo().rootFrame, AddressOf(self, position));
        titleLogo().motion.state.time = 1.0f;
        for (int i = 0; turn(i < 9); i++)
            Spark[i].motion.state.time = 1.0f;
    }

    // CLogo::Fade(): a leaf (no calls).
    DC_OVERLAY_FUNCTION(title, 0x1dd3f00, "Fade__5CLogoFv", void, CLogo_Fade, (Pointer<CLogo> self))
    {
        if (self->fadeFrame >= 2000)
            return;
        self->fadeFrame++;
        for (int i = 0; turn(i < 9); i++)
        {
            if (i * 10 < self->fadeFrame)
            {
                self->alphas[i] += 4;
                if (self->alphas[i] > 128)
                    self->alphas[i] = 128;
            }
        }
    }

    // CLogo::FadeOut(): a leaf (no calls).
    DC_OVERLAY_FUNCTION(title, 0x1dd3f80, "FadeOut__5CLogoFv", void, CLogo_FadeOut, (Pointer<CLogo> self))
    {
        for (int i = 0; turn(i < 9); i++)
        {
            if (self->alphas[i] > 0)
                self->alphas[i] -= 4;
        }
    }

    // CLogo::Sparkdraw(float): it calls MGSetAmbient, CCharacter::Draw.
    DC_OVERLAY_FUNCTION(title, 0x1dd3fc0, "Sparkdraw__5CLogoFf", void, CLogo_Sparkdraw, (Pointer<CLogo> self, Float motionFrame))
    {
        Frame<0x30> frame;
        Pointer<FVector> color(frame + 0x20);
        *color = FVector{0.0f, 0.0f, 0.0f, 120.0f};
        MGSetAmbient(color);
        if (motionFrame > 1.0f && motionFrame < 41.0f)
            CCharacter_Draw(Spark);
        if (motionFrame > 10.0f && motionFrame < 50.0f)
            CCharacter_Draw(Spark + 1);
        if (motionFrame > 20.0f && motionFrame < 60.0f)
            CCharacter_Draw(Spark + 2);
        if (motionFrame > 30.0f && motionFrame < 70.0f)
            CCharacter_Draw(Spark + 3);
        if (motionFrame > 40.0f && motionFrame < 80.0f)
            CCharacter_Draw(Spark + 4);
        if (motionFrame > 50.0f && motionFrame < 90.0f)
            CCharacter_Draw(Spark + 5);
        if (motionFrame > 60.0f && motionFrame < 100.0f)
            CCharacter_Draw(Spark + 6);
        if (motionFrame > 70.0f && motionFrame < 110.0f)
            CCharacter_Draw(Spark + 7);
        if (motionFrame <= 80.0f)
            return;
        if (motionFrame >= 105.0f)
            return;
        CCharacter_Draw(Spark + 8);
    }

    // CLogo::Draw(): it calls CFrame::SearchFrame, MGSetAmbient, MGDraw.
    DC_OVERLAY_FUNCTION(title, 0x1dd4290, "Draw__5CLogoFv", void, CLogo_Draw, (Pointer<CLogo> self))
    {
        Frame<0x90> frame;
        Pointer<FVector> color(frame + 0x50);
        Pointer<uint32_t> values(frame + 0x60);
        *color = FVector{0.0f, 0.0f, 0.0f, 128.0f};
        for (int i = 0; turn(i < 9); i++)
        {
            copyBlock(values, 0x1ddbd30 /* "logo_D1", "logo_A1", "logo_R1", "logo_K1", "logo_C1", "logo_L1", "logo_O1", "logo_U1", "logo_D2" */, 36, 16);
            Pointer<CFrame> frame2 = CFrame_SearchFrame(titleLogo().rootFrame, values[i]);
            color->w = Float(self->alphas[i]);
            self->glows[i] = 40;
            color->x = Float(self->glows[i]) / 2.0f;
            color->y = Float(self->glows[i]) / 4.0f;
            color->z = Float(self->glows[i]);
            MGSetAmbient(color);
            MGDraw(frame2);
        }
    }

    // CSprite::CSprite(): a leaf (no calls).
    DC_OVERLAY_FUNCTION(title, 0x1dd4420, "__ct__7CSpriteFv", void, CSprite_construct, (Pointer<CSprite> self))
    {
        for (int i = 0; turn(i < 12); i++)
        {
            self->trailX[i] = 0.0f;
            self->trailY[i] = 150.0f;
        }
        self->heading = 2.57f;
        self->started = 0;
    }

    // CSprite::Init(): a leaf (no calls).
    DC_OVERLAY_FUNCTION(title, 0x1dd4470, "Init__7CSpriteFv", void, CSprite_Init, (Pointer<CSprite> self))
    {
        for (int i = 0; turn(i < 12); i++)
        {
            self->trailX[i] = 0.0f;
            self->trailY[i] = 150.0f;
        }
        self->heading = 2.57f;
        self->started = 0;
    }

    // CSprite::Move(): it calls fptodp, atan2, dptofp, sin, dpmul, cos.
    DC_OVERLAY_FUNCTION(title, 0x1dd44c0, "Move__7CSpriteFv", void, CSprite_Move, (Pointer<CSprite> self))
    {
        if (!self->started)
            self->started = 1;
        for (int i = 0; turn(i < 11); i++)
        {
            self->trailX[11 - i] = self->trailX[10 - i];
            self->trailY[11 - i] = self->trailY[10 - i];
        }
        Float trailX = self->trailX[0];
        if (trailX >= 700.0f)
            return;
        Float targetX = 0;
        Float targetY = 0;
        if (trailX < 700.0f)
        {
            targetX = 700.0f;
            targetY = 94.0f;
        }
        if (trailX < 510.0f)
        {
            targetX = 510.0f;
            targetY = 154.0f;
        }
        if (trailX < 400.0f)
        {
            targetX = 400.0f;
            targetY = 194.0f;
        }
        if (trailX < 320.0f)
        {
            targetX = 320.0f;
            targetY = 154.0f;
        }
        if (trailX < 230.0f)
        {
            targetX = 250.0f;
            targetY = 94.0f;
        }
        if (trailX < 150.0f)
        {
            targetX = 150.0f;
            targetY = 154.0f;
        }
        Float heading = Float(atan2(Double(targetX - trailX), targetY - self->trailY[0]));
        if (self->heading > heading)
            self->heading -= 0.08f;
        if (self->heading < heading)
            self->heading += 0.08f;
        Float dx = Float(7.5 * sin(self->heading));
        self->trailX[0] += dx;
        Float dy = Float(7.5 * cos(self->heading));
        self->trailY[0] += dy;
    }

    // CSprite::Draw(): it calls fptosi, GetVif1Packet, CTextureManager::GetTexture, rand, CScFader::Get, set2DSprite.
    DC_OVERLAY_FUNCTION(title, 0x1dd4760, "Draw__7CSpriteFv", void, CSprite_Draw, (Pointer<CSprite> self))
    {
        Frame<0x100> frame;
        Pointer<IntRect> dest(frame + 0x60);
        Pointer<IntRect> source(frame + 0x70);
        Pointer<IntRect> dest2(frame + 0x80);
        Pointer<IntRect> source2(frame + 0x90);
        Pointer<IntRect> dest3(frame + 0xa0);
        Pointer<IntRect> source3(frame + 0xb0);
        Pointer<IntRect> intRect(frame + 0xc0);
        Pointer<IntRect> intRect2(frame + 0xd0);
        Pointer<uint8_t> bytes(frame + 0xe8);
        Pointer<uint8_t> bytes2(frame + 0xf0);
        if (self->trailX[0] >= 700.0f)
            return;
        copyBytes(bytes, 0x2a22d8 /* 250, 60, 40, 20, 20 */, 5);
        for (int i = 0; turn(i < 5); i++)
        {
            *source = {0, 0, 64, 64};
            int y = fptosi(self->trailY[i] - 16.0f);
            Float x = self->trailX[i];
            fptosi(x);
            *dest = {fptosi(x), y, 64, 64};
            int vif1Packet = GetVif1Packet();
            Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, "pat01", -1);
            set2DSprite3(vif1Packet, texture, dest, source, CScFader_Get(CFade, rand() % bytes[i]) & 255);
        }
        *source2 = {0, 0, 32, 32};
        int roll = rand();
        int i = roll & 15;
        if (roll < 0 && i)
            i -= 16;
        int y = fptosi(self->trailY[0] + Float(i));
        int roll2 = rand();
        i = roll2 & 7;
        if (roll2 < 0 && i)
            i -= 8;
        *dest2 = {fptosi(8.0f + (self->trailX[0] - Float(i))), y, 16, 16};
        int vif1Packet = GetVif1Packet();
        Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, "pat02", -1);
        int roll3 = rand();
        i = roll3 & 127;
        if (roll3 < 0 && i)
            i -= 128;
        set2DSprite3(vif1Packet, texture, dest2, source2, CScFader_Get(CFade, i) & 255);
        *source3 = {0, 0, 32, 32};
        y = fptosi(self->trailY[0] + Float(rand() % 24) - 6.0f);
        int roll4 = rand();
        i = roll4 & 15;
        if (roll4 < 0 && i)
            i -= 16;
        *dest3 = {fptosi(8.0f + (self->trailX[0] - Float(i))), y, 16, 16};
        vif1Packet = GetVif1Packet();
        texture = CTextureManager_GetTexture2(TexManager, "pat02", -1);
        int roll6 = rand();
        i = roll6 & 127;
        if (roll6 < 0 && i)
            i -= 128;
        set2DSprite3(vif1Packet, texture, dest3, source3, CScFader_Get(CFade, i) & 255);
        int faderNo8To = titleSpriteFaders().faderNo8To9;
        int faderNo = titleSpriteFaders().faderNo10;
        *bytes2.as<uint64_t>() = *Pointer<uint64_t>(0x1ddbd58);
        *Pointer<uint16_t>(bytes2.address + 8) = faderNo8To;
        bytes2[10] = faderNo;
        for (int i2 = 1; turn(i2 < 12); i2++)
        {
            *intRect2 = {0, 0, 32, 32};
            roll6 = rand();
            i = roll6 & 15;
            if (roll6 < 0 && i)
                i -= 16;
            y = fptosi(4.0f + (self->trailY[i2] + Float(i)));
            int roll5 = rand();
            int i3 = roll5 & 7;
            if (roll5 < 0 && i3)
                i3 -= 8;
            intRect->x = fptosi(8.0f + (self->trailX[i2] - Float(i3)));
            intRect->y = y;
            intRect->w = 8;
            intRect->h = 8;
            vif1Packet = GetVif1Packet();
            texture = CTextureManager_GetTexture2(TexManager, "pat02", -1);
            set2DSprite3(vif1Packet, texture, intRect, intRect2, CScFader_Get(CFade, bytes2[i2]) & 255);
        }
    }

    // CSprite::Se(): a leaf (no calls).
    DC_OVERLAY_FUNCTION(title, 0x1dd4cb0, "Se__7CSpriteFv", int, CSprite_Se, (Pointer<CSprite> self))
    {
        return self->started;
    }

    // CCursol::CCursol(): a leaf (no calls).
    DC_OVERLAY_FUNCTION(title, 0x1dd4cc0, "__ct__7CCursolFv", void, CCursol_construct, (Pointer<CCursol> self))
    {
        self->selected = 0;
        self->posY = 288.0f;
        self->targetY = 288.0f;
        self->rowLevels[4] = 0;
        self->rowLevels[3] = 0;
        self->rowLevels[2] = 0;
        self->rowLevels[1] = 0;
        self->rowLevels[0] = 0;
    }

    // CCursol::Init(): a leaf (no calls).
    DC_OVERLAY_FUNCTION(title, 0x1dd4cf0, "Init__7CCursolFv", void, CCursol_Init, (Pointer<CCursol> self))
    {
        self->selected = 0;
        self->posY = 288.0f;
        self->targetY = 288.0f;
        self->rowLevels[4] = 0;
        self->rowLevels[3] = 0;
        self->rowLevels[2] = 0;
        self->rowLevels[1] = 0;
        self->rowLevels[0] = 0;
    }

    // CCursol::Move(): a leaf (no calls).
    DC_OVERLAY_FUNCTION(title, 0x1dd4d20, "Move__7CCursolFv", int, CCursol_Move, (Pointer<CCursol> self))
    {
        Float posY = self->posY;
        if (self->targetY > posY)
        {
            self->posY = posY + (self->targetY - posY) / 4.0f;
            Float targetY = self->targetY;
            if (targetY - self->posY < 1.0f)
            {
                self->posY = targetY;
                self->arrived = 1;
            }
            else
                self->arrived = 0;
        }
        if (self->targetY < self->posY)
        {
            self->posY = self->posY - (self->posY - self->targetY) / 4.0f;
            Float targetY = self->targetY;
            if (self->posY - targetY < 1.0f)
            {
                self->posY = targetY;
                self->arrived = 1;
            }
            else
                self->arrived = 0;
        }
        switch (self->selected)
        {
        case 0:
        {
            int rowLevel = self->rowLevels[0];
            if (rowLevel < 127)
                self->rowLevels[0] = rowLevel + 8;
            rowLevel = self->rowLevels[1];
            if (rowLevel > 0)
                self->rowLevels[1] = rowLevel - 8;
            rowLevel = self->rowLevels[2];
            if (rowLevel > 0)
                self->rowLevels[2] = rowLevel - 8;
            rowLevel = self->rowLevels[3];
            if (rowLevel > 0)
                self->rowLevels[3] = rowLevel - 8;
            rowLevel = self->rowLevels[4];
            if (rowLevel > 0)
                self->rowLevels[4] = rowLevel - 8;
            break;
        }
        case 1:
        {
            int rowLevel = self->rowLevels[0];
            if (rowLevel > 0)
                self->rowLevels[0] = rowLevel - 8;
            rowLevel = self->rowLevels[1];
            if (rowLevel < 127)
                self->rowLevels[1] = rowLevel + 8;
            rowLevel = self->rowLevels[2];
            if (rowLevel > 0)
                self->rowLevels[2] = rowLevel - 8;
            rowLevel = self->rowLevels[3];
            if (rowLevel > 0)
                self->rowLevels[3] = rowLevel - 8;
            rowLevel = self->rowLevels[4];
            if (rowLevel > 0)
                self->rowLevels[4] = rowLevel - 8;
            break;
        }
        case 2:
        {
            int rowLevel = self->rowLevels[0];
            if (rowLevel > 0)
                self->rowLevels[0] = rowLevel - 8;
            rowLevel = self->rowLevels[1];
            if (rowLevel > 0)
                self->rowLevels[1] = rowLevel - 8;
            rowLevel = self->rowLevels[2];
            if (rowLevel < 127)
                self->rowLevels[2] = rowLevel + 8;
            rowLevel = self->rowLevels[3];
            if (rowLevel > 0)
                self->rowLevels[3] = rowLevel - 8;
            rowLevel = self->rowLevels[4];
            if (rowLevel > 0)
                self->rowLevels[4] = rowLevel - 8;
            break;
        }
        case 3:
        {
            int rowLevel = self->rowLevels[0];
            if (rowLevel > 0)
                self->rowLevels[0] = rowLevel - 8;
            rowLevel = self->rowLevels[1];
            if (rowLevel > 0)
                self->rowLevels[1] = rowLevel - 8;
            rowLevel = self->rowLevels[2];
            if (rowLevel > 0)
                self->rowLevels[2] = rowLevel - 8;
            rowLevel = self->rowLevels[3];
            if (rowLevel < 127)
                self->rowLevels[3] = rowLevel + 8;
            rowLevel = self->rowLevels[4];
            if (rowLevel > 0)
                self->rowLevels[4] = rowLevel - 8;
            break;
        }
        case 4:
        {
            int rowLevel = self->rowLevels[0];
            if (rowLevel > 0)
                self->rowLevels[0] = rowLevel - 8;
            rowLevel = self->rowLevels[1];
            if (rowLevel > 0)
                self->rowLevels[1] = rowLevel - 8;
            rowLevel = self->rowLevels[2];
            if (rowLevel > 0)
                self->rowLevels[2] = rowLevel - 8;
            rowLevel = self->rowLevels[3];
            if (rowLevel > 0)
                self->rowLevels[3] = rowLevel - 8;
            rowLevel = self->rowLevels[4];
            if (rowLevel < 127)
                self->rowLevels[4] = rowLevel + 8;
            break;
        }
        }
        if (self->targetY == self->posY)
            return 1;
        return 0;
    }

    // CCursol::Set(float): a leaf (no calls).
    DC_OVERLAY_FUNCTION(title, 0x1dd50b0, "Set__7CCursolFf", void, CCursol_Set, (Pointer<CCursol> self, Float targetY))
    {
        self->targetY = targetY;
    }

    // CCursol::GetSelect(): a leaf (no calls).
    DC_OVERLAY_FUNCTION(title, 0x1dd50c0, "GetSelect__7CCursolFv", int, CCursol_GetSelect, (Pointer<CCursol> self))
    {
        return self->selected;
    }

    // CCursol::GetPos(): it calls fptosi.
    DC_OVERLAY_FUNCTION(title, 0x1dd50d0, "GetPos__7CCursolFv", int, CCursol_GetPos, (Pointer<CCursol> self))
    {
        return fptosi(self->posY);
    }

    // CScFader::In(): a leaf (no calls).
    DC_OVERLAY_FUNCTION(title, 0x1dd5100, "In__8CScFaderFv", int, CScFader_In, (Pointer<CScFader> self))
    {
        if (self->level >= 128)
            return 1;
        self->level += 2;
        if (self->level >= 129)
            self->level = 128;
        return 0;
    }

    // CScFader::In2(): a leaf (no calls).
    DC_OVERLAY_FUNCTION(title, 0x1dd5150, "In2__8CScFaderFv", int, CScFader_In2, (Pointer<CScFader> self))
    {
        if (self->level >= 128)
            return 1;
        self->level += 8;
        if (self->level >= 129)
            self->level = 128;
        return 0;
    }

    // CScFader::Out(): a leaf (no calls).
    DC_OVERLAY_FUNCTION(title, 0x1dd51a0, "Out__8CScFaderFv", int, CScFader_Out, (Pointer<CScFader> self))
    {
        if (self->level < -3)
            return 1;
        self->level -= 2;
        if (self->level < -4)
            self->level = -4;
        return 0;
    }

    // CScFader::Get(int): a leaf (no calls).
    DC_OVERLAY_FUNCTION(title, 0x1dd51f0, "Get__8CScFaderFi", int, CScFader_Get, (Pointer<CScFader> self, int max))
    {
        if (self->level >= max)
            return max;
        if (self->level < 0)
            return 0;
        return self->level;
    }

    // CScFader::Skip(): a leaf (no calls).
    DC_OVERLAY_FUNCTION(title, 0x1dd5230, "Skip__8CScFaderFv", void, CScFader_Skip, (Pointer<CScFader> self))
    {
        self->level = 128;
    }

    // TiPlayVolSE(int, int, int, float): it calls CSound::GetSeNo, CSound::GetSeInfTbl, fptosi, CSound::SE_Play.
    DC_OVERLAY_FUNCTION(title, 0x1dd5240, "TiPlayVolSE__Fiiif", void, TiPlayVolSE, (int portNo, int program, int note, Float volumeRate))
    {
        int seNo = CSound_GetSeNo(CSnd, program, note);
        Pointer<uint16_t> seInfTbl = CSound_GetSeInfTbl(CSnd);
        int volume = fptosi(Float(int16_t(seInfTbl[seNo * 2 + 1])) * volumeRate);
        if (volume < 0)
            volume = 0;
        if (volume >= 128)
            volume = 127;
        CSound_SE_Play4(CSnd, portNo, program, note, 64, 127, volume, 0);
    }
}
