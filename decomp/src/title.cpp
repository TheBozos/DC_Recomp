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
    DC_OVERLAY_FUNCTION(title, 0x1dd1ab0, "TitleInit__Fi", void, TitleInit, (int a0))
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
        copyBlock(AddressOf(titleInitFrame, fixedTextures[0]), 0x1ddbac0, 80, 16);
        titleInitFrame->fixedTextures[6].value = *Pointer<uint32_t>(0x1ddbb10);
        CTextureManager_Initialize(TexManager, 16352);
        CTextureManager_LoadTextureBlock3(TexManager, -1, AddressOf(titleInitFrame, fixedTextures[0]), w.readBuffer);
        LoadFileMenuData(0x1de0d58 /* "stayframe.img" */, w.readBuffer);
        CTextureManager_EnterFixTextureZ(TexManager, w.readBuffer);
        LoadFile(0x1de0d70 /* "titledat/title.pak" */, w.readBuffer, 0);
        copyBlock(AddressOf(titleInitFrame, textures[0]), 0x1ddbb20, 160, 32);
        *Pointer<uint64_t>(frame + 0x150) = *Pointer<uint64_t>(0x1ddbbc0);
        titleInitFrame->textures[4].name = GetPackFile2(w.readBuffer, 0x1de0d88 /* "bg.img" */, 0);
        titleInitFrame->textures[5].name = GetPackFile2(w.readBuffer, 0x1de0d90 /* "title.img" */, 0);
        titleInitFrame->textures[6].name = GetPackFile2(w.readBuffer, 0x1de0da0 /* "main.img" */, 0);
        titleInitFrame->textures[7].name = GetPackFile2(w.readBuffer, 0x1de0db0 /* "pat01.img" */, 0);
        titleInitFrame->textures[8].name = GetPackFile2(w.readBuffer, 0x1de0dc0 /* "pat02.img" */, 0);
        titleInitFrame->textures[9].name = GetPackFile2(w.readBuffer, 0x1de0dd0 /* "start.img" */, 0);
        titleInitFrame->textures[10].name = GetPackFile2(w.readBuffer, 0x1de0de0 /* "start3.img" */, 0);
        titleInitFrame->textures[11].name = GetPackFile2(w.readBuffer, 0x1de0df0 /* "icon01.img" */, 0);
        titleInitFrame->textures[12].name = GetPackFile2(w.readBuffer, 0x1de0e00 /* "trial.img" */, 0);
        CTextureManager_LoadTextureBlock2(TexManager, -1, AddressOf(titleInitFrame, textures[0]));
        w.titleModel = LoadMDSFile(GetPackFile2(w.readBuffer, 0x1de0e10 /* "sky.mds" */, 0), 2, 0).address;
        position->x = 0.0f;
        position->y = 0.0f;
        position->z = -28.0f;
        CFrame_SetPosition(w.titleModel, position);
        CCharacter_LoadPackData(Cloud_2, w.readBuffer, 0x1de0e18 /* "cloud.cfg" */, MotionData, 0);
        titleCloud().motionFrame = 100.0f;
        titleCloud().motionSpeed = 0.1f;
        titleCloud().stepMotion = 0;
        titleCloud().lastMotion = 0;
        titleCloud().word30C = 0;
        titleCloud().motionNo = 0;
        CCharacter_SetPosition3(Cloud_2, 0.0f, 0.0f, -5.0f);
        CCharacter_LoadPackData(Logo, w.readBuffer, 0x1de0e28 /* "logo.cfg" */, MotionData, 0);
        titleLogo().motionFrame = 1.0f;
        titleLogo().motionSpeed = 0.1f;
        titleLogo().stepMotion = 0;
        titleLogo().lastMotion = 0;
        titleLogo().word30C = 0;
        titleLogo().motionNo = 0;
        copyBlock(AddressOf(titleInitFrame, packNames[0]), 0x1ddbbd0, 32, 16);
        titleInitFrame->packNames[8] = *Pointer<uint32_t>(0x1ddbbf0);
        for (int packName = 0; turn(packName < 9); packName++)
        {
            Pointer<CCharacter> character2 = Spark + packName;
            CCharacter_LoadPackData(character2, w.readBuffer, titleInitFrame->packNames[packName], MotionData, 0);
            Spark[packName].motionFrame = 1.0f;
            Spark[packName].motionSpeed = 0.1f;
            Spark[packName].stepMotion = 0;
            Spark[packName].lastMotion = 0;
            Spark[packName].word30C = 0;
            Spark[packName].motionNo = 0;
            CCharacter_SetPosition3(character2, 0.0f, 11.599f, -19.099f);
        }
        CSound_SetReverb(CSnd, 0, 4, 5);
        CSound_SetReverb(CSnd, 1, 0, 0);
        CSound_LoadSoundFileFromPack(CSnd, 0x1de0e38 /* "title.txt" */, w.readBuffer);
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
        if (a0 == 1)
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
                int titleLoopWait = w.titleLoopWait;
                if (titleLoopWait < 100)
                    w.titleLoopWait = titleLoopWait + 1;
                break;
            }
            case 1:
                if (CScFader_In2(CFade))
                    w.titleMode = 4;
                break;
            case 2:
            {
                int titleStep = w.titleStep;
                if (titleStep < 120)
                    w.titleStep = titleStep + 1;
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
                    titleLogo().motionFrame = 116.0f;
                    w.titleScene = 128;
                    titleSprite().timer = 700.0f;
                }
                if (titleSprite().timer > 100.0f)
                {
                    if (titleLogo().motionFrame < 116.0f)
                    {
                        for (int i = 0; turn(i < 9); i++)
                            CCharacter_Step(Spark + i);
                        CCharacter_Step(Logo);
                        CLogo_Fade(g_CLogo);
                    }
                    else
                    {
                        int titleScene = w.titleScene;
                        if (titleScene < 128)
                            w.titleScene = titleScene + 1;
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
                    int select2 = CCursol_GetSelect(g_CCursol);
                    switch (select2)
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
                copyBytes(values, 0x2a22d0, 8);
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
                int menuSaveKey = MenuSaveKey();
                switch (menuSaveKey)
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
        Pointer<FMatrix> light2(frame + 0x60);
        Pointer<FMatrix> color2(frame + 0xa0);
        Pointer<FVector> direction4(frame + 0xe0);
        Pointer<FVector> direction5(frame + 0xf0);
        Pointer<FVector> direction6(frame + 0x100);
        Pointer<FMatrix> light3(frame + 0x110);
        Pointer<FMatrix> color3(frame + 0x150);
        Pointer<FVector> color4(frame + 0x190);
        Pointer<ScreenRect> screenRect(frame + 0x1a0);
        Pointer<CTexture> texture9(frame + 0x1b0);
        Pointer<IntRect> intRect(frame + 0x200);
        Pointer<IntRect> intRect2(frame + 0x210);
        Pointer<IntRect> intRect3(frame + 0x220);
        Pointer<IntRect> intRect4(frame + 0x230);
        Pointer<IntRect> intRect5(frame + 0x240);
        Pointer<IntRect> intRect6(frame + 0x250);
        Pointer<IntRect> intRect7(frame + 0x260);
        Pointer<IntRect> intRect8(frame + 0x270);
        Pointer<IntRect> intRect9(frame + 0x2a0);
        Pointer<IntRect> intRect10(frame + 0x2b0);
        Pointer<IntRect> intRect11(frame + 0x2c0);
        Pointer<IntRect> intRect12(frame + 0x2d0);
        Pointer<IntRect> intRect13(frame + 0x2e0);
        Pointer<IntRect> intRect14(frame + 0x2f0);
        Pointer<IntRect> intRect15(frame + 0x300);
        Pointer<IntRect> intRect16(frame + 0x310);
        Pointer<IntRect> intRect17(frame + 0x320);
        Pointer<IntRect> intRect18(frame + 0x330);
        Pointer<IntRect> intRect19(frame + 0x340);
        Pointer<IntRect> intRect20(frame + 0x350);
        Pointer<IntRect> intRect21(frame + 0x360);
        Pointer<IntRect> intRect22(frame + 0x370);
        Pointer<IntRect> intRect23(frame + 0x380);
        Pointer<IntRect> intRect24(frame + 0x390);
        Pointer<IntRect> intRect25(frame + 0x3a0);
        Pointer<IntRect> intRect26(frame + 0x3b0);
        Pointer<IntRect> intRect27(frame + 0x3c0);
        Pointer<IntRect> intRect28(frame + 0x3d0);
        Pointer<IntRect> intRect29(frame + 0x3e0);
        Pointer<IntRect> intRect30(frame + 0x3f0);
        Pointer<IntRect> intRect31(frame + 0x400);
        Pointer<IntRect> intRect32(frame + 0x410);
        Pointer<IntRect> intRect33(frame + 0x420);
        Pointer<IntRect> intRect34(frame + 0x430);
        Pointer<IntRect> intRect35(frame + 0x440);
        Pointer<IntRect> intRect36(frame + 0x450);
        Pointer<GsTestFields> gsTestFields(frame + 0x480);
        Pointer<GsTex0Reg> gsTex0Reg(frame + 0x488);
        Pointer<GsTex0Reg> gsTex0Reg2(frame + 0x490);
        Pointer<GsTex0Reg> gsTex0Reg3(frame + 0x498);
        World &w = world();
        *direction = *Pointer<FVector>(0x1ddbc00);
        *direction2 = *Pointer<FVector>(0x1ddbc10);
        *direction3 = *Pointer<FVector>(0x1ddbc20);
        copyBlock(color2, 0x1ddbc30, 64, 16);
        *direction4 = *Pointer<FVector>(0x1ddbc70);
        *direction5 = *Pointer<FVector>(0x1ddbc80);
        *direction6 = *Pointer<FVector>(0x1ddbc90);
        copyBlock(color3, 0x1ddbca0, 64, 16);
        *color4 = *Pointer<FVector>(0x1ddbce0);
        int titleMode = w.titleMode;
        if (titleMode && (titleMode != 6 || CCursol_GetSelect(g_CCursol)) && w.titleMode != 7)
            color4->w = 128.0f;
        else
            color4->w = Float(CScFader_Get(CFade, 128));
        MGSetAmbient(color4);
        sceVu0Normalize(direction, direction);
        sceVu0Normalize(direction2, direction2);
        sceVu0Normalize(direction3, direction3);
        sceVu0NormalLightMatrix(light2, direction, direction2, direction3);
        MGSetPLight(light2, color2);
        int titleMode2 = w.titleMode;
        if (titleMode2 != 9 && titleMode2 != 14)
        {
            CTextureManager_ReloadTexture(TexManager, GetVif1Packet(), 0);
            Float y = titleRot().y + 0.001f;
            titleRot().y = y;
            if (y > 3.14f)
                titleRot().y -= 6.28f;
            CFrame_SetRotation(w.titleModel, titleRot().x, titleRot().y, titleRot().z);
            MGDraw(w.titleModel);
        }
        int titleMode3 = w.titleMode;
        if (titleMode3 != 9 && titleMode3 != 14)
        {
            CTextureManager_ReloadTexture(TexManager, GetVif1Packet(), 1);
            int titleMode4 = w.titleMode;
            if (titleMode4 && (titleMode4 != 6 || CCursol_GetSelect(g_CCursol)) && w.titleMode != 7)
                color4->w = 100.0f;
            else
                color4->w = Float(CScFader_Get(CFade, 100));
            MGSetAmbient(color4);
            CCharacter_Draw(Cloud_2);
        }
        if (w.titleMode || CScFader_Get(CFade, 128) >= 4)
        {
            MGSetGsTEST(gsTestFields);
            gsTestFields->alphaFail &= -65;
            gsTestFields->alphaTest &= -2;
            MGSetGsTEST(gsTestFields);
            setbilinear(1);
            *intRect2 = {1, 0, 639, 45};
            *intRect = {0, 0, 640, 85};
            int vif1Packet = GetVif1Packet();
            set2DSprite3(vif1Packet, CTextureManager_GetTexture2(TexManager, 0x1de0e90 /* "frame_image" */, -1), intRect, intRect2, 112);
            for (int i = 1; turn(i < 4); i++)
            {
                intRect4->x = 1;
                int n = i * 7;
                int n2 = n * 3;
                intRect4->y = n2 << 1;
                intRect4->w = 639;
                intRect4->h = 45;
                *intRect3 = {0, (n2 << 2) + 1, 640, 84};
                int vif1Packet2 = GetVif1Packet();
                set2DSprite3(vif1Packet2, CTextureManager_GetTexture2(TexManager, 0x1de0e90 /* "frame_image" */, -1), intRect3, intRect4, 114);
            }
            *intRect6 = {1, 167, 639, 57};
            *intRect5 = {0, 336, 640, 105};
            int vif1Packet2 = GetVif1Packet();
            set2DSprite3(vif1Packet2, CTextureManager_GetTexture2(TexManager, 0x1de0e90 /* "frame_image" */, -1), intRect5, intRect6, 114);
            *intRect8 = {1, 220, 639, 3};
            *intRect7 = {0, 440, 640, 8};
            int vif1Packet3 = GetVif1Packet();
            set2DSprite3(vif1Packet3, CTextureManager_GetTexture2(TexManager, 0x1de0e90 /* "frame_image" */, -1), intRect7, intRect8, 114);
            MGSetGsTEST(0);
        }
        MGGetFBuffTex(gsTex0Reg);
        Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, 0x1de0e90 /* "frame_image" */, -1);
        gsTex0Reg2->value = texture->tex0;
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
            sceVu0NormalLightMatrix(light3, direction4, direction5, direction6);
            MGSetPLight(light3, color3);
            CLogo_Sparkdraw(g_CLogo, titleLogo().motionFrame);
            CLogo_Draw(g_CLogo);
            *intRect10 = {0, 0, 288, 170};
            *intRect9 = {0, 62, 288, 170};
            int vif1Packet = GetVif1Packet();
            Pointer<CTexture> texture2 = CTextureManager_GetTexture2(TexManager, 0x1de0ea0 /* "main" */, -1);
            set2DSprite3(vif1Packet, texture2, intRect9, intRect10, CScFader_Get(CFade, w.titleLogoAlpha) & 255);
            *intRect12 = {288, 50, 72, 190};
            *intRect11 = {288, 112, 72, 190};
            int vif1Packet2 = GetVif1Packet();
            Pointer<CTexture> texture3 = CTextureManager_GetTexture2(TexManager, 0x1de0ea0 /* "main" */, -1);
            set2DSprite3(vif1Packet2, texture3, intRect11, intRect12, CScFader_Get(CFade, w.titleLogoAlpha) & 255);
            *intRect14 = {360, 80, 412, 160};
            *intRect13 = {360, 142, 412, 160};
            int vif1Packet3 = GetVif1Packet();
            Pointer<CTexture> texture4 = CTextureManager_GetTexture2(TexManager, 0x1de0ea0 /* "main" */, -1);
            set2DSprite3(vif1Packet3, texture4, intRect13, intRect14, CScFader_Get(CFade, w.titleLogoAlpha) & 255);
            color4->w = Float(CScFader_Get(CFade, 128));
            MGSetAmbient(color4);
            if (CScFader_Get(CFade, 128) == 128)
                CSprite_Draw(g_CSprite);
            *intRect16 = {0, 64, 512, 64};
            *intRect15 = {64, 362, 512, 64};
            int vif1Packet4 = GetVif1Packet();
            Pointer<CTexture> texture5 = CTextureManager_GetTexture2(TexManager, 0x1de0ea8 /* "start" */, -1);
            set2DSprite3(vif1Packet4, texture5, intRect15, intRect16, CScFader_Get(CFade, w.titleScene) & 255);
            if (w.titleMode == 3)
            {
                *intRect18 = {0, 0, 512, 64};
                *intRect17 = {64, 296, 512, 64};
                int vif1Packet5 = GetVif1Packet();
                Pointer<CTexture> texture6 = CTextureManager_GetTexture2(TexManager, 0x1de0ea8 /* "start" */, -1);
                set2DSprite3(vif1Packet5, texture6, intRect17, intRect18, CScFader_Get(CFade, w.titleSceneB) & 255);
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
                int select2 = CCursol_GetSelect(g_CCursol);
                switch (select2)
                {
                case 0:
                {
                    *intRect20 = {0, 0, 256, 32};
                    *intRect19 = {193, 280, 256, 32};
                    int vif1Packet5 = GetVif1Packet();
                    Pointer<CTexture> texture6 = CTextureManager_GetTexture2(TexManager, 0x1de0eb0 /* "start3" */, -1);
                    set2DSprite3(vif1Packet5, texture6, intRect19, intRect20, CScFader_Get(CFade, w.titleSceneE) & 255);
                    *intRect22 = {0, 32, 256, 32};
                    *intRect21 = {193, 312, 256, 32};
                    int vif1Packet6 = GetVif1Packet();
                    Pointer<CTexture> texture7 = CTextureManager_GetTexture2(TexManager, 0x1de0eb0 /* "start3" */, -1);
                    set2DSprite3(vif1Packet6, texture7, intRect21, intRect22, CScFader_Get(CFade, 32) & 255);
                    *intRect24 = {0, 64, 256, 32};
                    *intRect23 = {193, 344, 256, 32};
                    int vif1Packet7 = GetVif1Packet();
                    Pointer<CTexture> texture8 = CTextureManager_GetTexture2(TexManager, 0x1de0eb0 /* "start3" */, -1);
                    set2DSprite3(vif1Packet7, texture8, intRect23, intRect24, CScFader_Get(CFade, 32) & 255);
                    break;
                }
                case 1:
                {
                    *intRect26 = {0, 0, 256, 32};
                    *intRect25 = {193, 280, 256, 32};
                    int vif1Packet5 = GetVif1Packet();
                    Pointer<CTexture> texture6 = CTextureManager_GetTexture2(TexManager, 0x1de0eb0 /* "start3" */, -1);
                    set2DSprite3(vif1Packet5, texture6, intRect25, intRect26, CScFader_Get(CFade, 32) & 255);
                    *intRect28 = {0, 32, 256, 32};
                    *intRect27 = {193, 312, 256, 32};
                    int vif1Packet6 = GetVif1Packet();
                    Pointer<CTexture> texture7 = CTextureManager_GetTexture2(TexManager, 0x1de0eb0 /* "start3" */, -1);
                    set2DSprite3(vif1Packet6, texture7, intRect27, intRect28, CScFader_Get(CFade, w.titleSceneE) & 255);
                    *intRect30 = {0, 64, 256, 32};
                    *intRect29 = {193, 344, 256, 32};
                    int vif1Packet7 = GetVif1Packet();
                    Pointer<CTexture> texture8 = CTextureManager_GetTexture2(TexManager, 0x1de0eb0 /* "start3" */, -1);
                    set2DSprite3(vif1Packet7, texture8, intRect29, intRect30, CScFader_Get(CFade, 32) & 255);
                    break;
                }
                case 2:
                {
                    *intRect32 = {0, 0, 256, 32};
                    *intRect31 = {193, 280, 256, 32};
                    int vif1Packet5 = GetVif1Packet();
                    Pointer<CTexture> texture6 = CTextureManager_GetTexture2(TexManager, 0x1de0eb0 /* "start3" */, -1);
                    set2DSprite3(vif1Packet5, texture6, intRect31, intRect32, CScFader_Get(CFade, 32) & 255);
                    *intRect34 = {0, 32, 256, 32};
                    *intRect33 = {193, 312, 256, 32};
                    int vif1Packet6 = GetVif1Packet();
                    Pointer<CTexture> texture7 = CTextureManager_GetTexture2(TexManager, 0x1de0eb0 /* "start3" */, -1);
                    set2DSprite3(vif1Packet6, texture7, intRect33, intRect34, CScFader_Get(CFade, 32) & 255);
                    *intRect36 = {0, 64, 256, 32};
                    *intRect35 = {193, 344, 256, 32};
                    int vif1Packet7 = GetVif1Packet();
                    Pointer<CTexture> texture8 = CTextureManager_GetTexture2(TexManager, 0x1de0eb0 /* "start3" */, -1);
                    set2DSprite3(vif1Packet7, texture8, intRect35, intRect36, CScFader_Get(CFade, w.titleSceneE) & 255);
                    break;
                }
                }
                if (w.titleMode != 7)
                {
                    setbilinear(0);
                    w.cursorVibeCnt++;
                    *screenRect = *Pointer<ScreenRect>(0x1ddbd00);
                    int pos = CCursol_GetPos(g_CCursol);
                    Pointer<CTexture> texture6 = CTextureManager_GetTexture2(TexManager, 0x1de0eb8 /* "icon01" */, -1);
                    DrawObjectVibe2(225, pos, texture6, screenRect, 128, CScFader_Get(CFade, 128));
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
        CTexture_construct(texture9);
        texture9->tex0 = gsTex0Reg3->value;
        set2DSprite6(0, texture9, Rect(0, 0, 640, 448), Rect(0, 0, 640, 224), 128, 128, 128, 35);
    }

    // __sinit_title.cpp: the title overlay's statics built (its cameras, scenes and lights: their constructors and
    // destructors registered), the title's mode 0.
    DC_OVERLAY_FUNCTION(title, 0x1de1860, "__sinit_title.cpp", void, __sinit_title_cpp, ())
    {
        game_register_global_object(CCamera_construct(Camera, 4.0f).address, 0x124770, 0x1e51610);
        game_register_global_object(CCameraFollow_construct(FCamera, 60.0f, 20.0f, 0.0f, 4.0f).address, 0x124c80, 0x1e518e0);
        CObject_construct2(Cloud_2, 1.0f);
        titleCloud().vtable = CCharacterVtable;
        CTextureAnime_construct2(AddressOf(Cloud_2, texAnime), 0, 0);
        game_construct_array(AddressOf(Cloud_2, gap420[0]), 0x143610, 0, 128, 8);
        game_construct_array(AddressOf(Cloud_2, gap420[1024]), 0x143610, 0, 128, 8);
        game_construct_array(AddressOf(Cloud_2, pointLights[0]), 0x156b60, 0, 48, 2);
        titleCloud().vtable->initialize(Cloud_2);
        CObject_construct2(Logo, 1.0f);
        titleLogo().vtable = CCharacterVtable;
        CTextureAnime_construct2(AddressOf(Logo, texAnime), 0, 0);
        game_construct_array(AddressOf(Logo, gap420[0]), 0x143610, 0, 128, 8);
        game_construct_array(AddressOf(Logo, gap420[1024]), 0x143610, 0, 128, 8);
        game_construct_array(AddressOf(Logo, pointLights[0]), 0x156b60, 0, 48, 2);
        titleLogo().vtable->initialize(Logo);
        game_construct_array(Spark, 0x143530, 0, 4528, 9);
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
        int titleLogoAlpha = w.titleLogoAlpha;
        if (titleLogoAlpha < 128)
            w.titleLogoAlpha = titleLogoAlpha + 4;
        if (w.titleLogoAlpha < 65)
            return;
        CLogo_FadeOut(self);
    }

    // CLogo::CLogo(): a leaf (no calls).
    DC_OVERLAY_FUNCTION(title, 0x1dd3e00, "__ct__5CLogoFv", void, CLogo_construct, (Pointer<CLogo> self))
    {
        int i = 0;
        for (;;)
        {
            if (i >= 9)
            {
                self->fadeFrame = 0;
                *(self + 1).as<uint32_t>() = 0;
                return;
            }
            loopTurned();
            *Pointer<uint32_t>(self.address + i * 4) = 0;
            i++;
        }
    }

    // CLogo::Init(): it calls CFrame::SetPosition.
    DC_OVERLAY_FUNCTION(title, 0x1dd3e40, "Init__5CLogoFv", void, CLogo_Init, (Pointer<CLogo> self))
    {
        for (int i = 0; turn(i < 9); i++)
        {
            *Pointer<uint32_t>(self.address + i * 4) = 0;
            *AddressOf(self, gap000[i * 4 + 36]).as<uint32_t>() = 40;
        }
        self->fadeFrame = 0;
        *(self + 1).as<uint32_t>() = 0;
        *Pointer<uint32_t>(self.address + 80) = 0;
        *Pointer<uint32_t>(self.address + 84) = 0x41599581;
        *Pointer<uint32_t>(self.address + 88) = 0xc198cac1;
        CFrame_SetPosition(titleLogo().rootFrame, self.address + 80);
        titleLogo().motionFrame = 1.0f;
        for (int i = 0; turn(i < 9); i++)
            Spark[i].motionFrame = 1.0f;
    }

    // CLogo::Fade(): a leaf (no calls).
    DC_OVERLAY_FUNCTION(title, 0x1dd3f00, "Fade__5CLogoFv", void, CLogo_Fade, (Pointer<CLogo> self))
    {
        int fadeFrame = self->fadeFrame;
        if (fadeFrame >= 2000)
            return;
        self->fadeFrame = fadeFrame + 1;
        for (int i = 0; turn(i < 9); i++)
        {
            if (i * 10 < self->fadeFrame)
            {
                *Pointer<uint32_t>(self.address + i * 4) += 4;
                if (int(*Pointer<uint32_t>(self.address + i * 4)) >= 129)
                    *Pointer<uint32_t>(self.address + i * 4) = 128;
            }
        }
    }

    // CLogo::FadeOut(): a leaf (no calls).
    DC_OVERLAY_FUNCTION(title, 0x1dd3f80, "FadeOut__5CLogoFv", void, CLogo_FadeOut, (Pointer<CLogo> self))
    {
        for (int i = 0; turn(i < 9); i++)
        {
            int n = *Pointer<uint32_t>(self.address + i * 4);
            if (n > 0)
                *Pointer<uint32_t>(self.address + i * 4) = n - 4;
        }
    }

    // CLogo::Sparkdraw(float): it calls MGSetAmbient, CCharacter::Draw.
    DC_OVERLAY_FUNCTION(title, 0x1dd3fc0, "Sparkdraw__5CLogoFf", void, CLogo_Sparkdraw, (Pointer<CLogo> self, Float motionFrame))
    {
        Frame<0x30> frame;
        Pointer<FVector> color2(frame + 0x20);
        *color2 = *Pointer<FVector>(0x1ddbd10);
        MGSetAmbient(color2);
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
            CCharacter_Draw(CWeaponElFx + 816);
        if (motionFrame > 60.0f && motionFrame < 100.0f)
            CCharacter_Draw(CWeaponElFx + 5344);
        if (motionFrame > 70.0f && motionFrame < 110.0f)
            CCharacter_Draw(MasekiEffect + 1936);
        if (motionFrame <= 80.0f)
            return;
        if (motionFrame >= 105.0f)
            return;
        CCharacter_Draw(MasekiEffect + 6464);
    }

    // CLogo::Draw(): it calls CFrame::SearchFrame, MGSetAmbient, MGDraw.
    DC_OVERLAY_FUNCTION(title, 0x1dd4290, "Draw__5CLogoFv", void, CLogo_Draw, (Pointer<CLogo> self))
    {
        Frame<0x90> frame;
        Pointer<FVector> color2(frame + 0x50);
        Pointer<uint32_t> values(frame + 0x60);
        *color2 = *Pointer<FVector>(0x1ddbd20);
        for (int i = 0; turn(i < 9); i++)
        {
            copyBlock(values, 0x1ddbd30, 32, 16);
            values[8] = *Pointer<uint32_t>(0x1ddbd50);
            Pointer<CFrame> frame2 = CFrame_SearchFrame(titleLogo().rootFrame, values[i]);
            color2->w = Float(int(*Pointer<uint32_t>(self.address + i * 4)));
            *AddressOf(self, gap000[i * 4 + 36]).as<uint32_t>() = 40;
            color2->x = Float(int(*AddressOf(self, gap000[i * 4 + 36]).as<uint32_t>())) / 2.0f;
            color2->y = Float(int(*AddressOf(self, gap000[i * 4 + 36]).as<uint32_t>())) / 4.0f;
            color2->z = Float(int(*AddressOf(self, gap000[i * 4 + 36]).as<uint32_t>()));
            MGSetAmbient(color2);
            MGDraw(frame2);
        }
    }

    // CSprite::CSprite(): a leaf (no calls).
    DC_OVERLAY_FUNCTION(title, 0x1dd4420, "__ct__7CSpriteFv", void, CSprite_construct, (Pointer<CSprite> self))
    {
        int i = 0;
        for (;;)
        {
            if (i >= 12)
            {
                self->heading = 2.57f;
                self->started = 0;
                return;
            }
            loopTurned();
            *Pointer<uint32_t>(self.address + i * 4) = 0;
            *Pointer<uint32_t>(self.address + i * 4 + 48) = 0x43160000;
            i++;
        }
    }

    // CSprite::Init(): a leaf (no calls).
    DC_OVERLAY_FUNCTION(title, 0x1dd4470, "Init__7CSpriteFv", void, CSprite_Init, (Pointer<CSprite> self))
    {
        int i = 0;
        for (;;)
        {
            if (i >= 12)
            {
                self->heading = 2.57f;
                self->started = 0;
                return;
            }
            loopTurned();
            *Pointer<uint32_t>(self.address + i * 4) = 0;
            *Pointer<uint32_t>(self.address + i * 4 + 48) = 0x43160000;
            i++;
        }
    }

    // CSprite::Move(): it calls fptodp, atan2, dptofp, sin, dpmul, cos.
    DC_OVERLAY_FUNCTION(title, 0x1dd44c0, "Move__7CSpriteFv", void, CSprite_Move, (Pointer<CSprite> self))
    {
        if (!self->started)
            self->started = 1;
        for (int i = 0; turn(i < 11); i++)
        {
            *Pointer<uint32_t>(self.address + ((11 - i) << 2)) = *Pointer<uint32_t>(self.address + ((10 - i) << 2));
            *Pointer<uint32_t>(self.address + ((11 - i) << 2) + 48) = *Pointer<uint32_t>(self.address + ((10 - i) << 2) + 48);
        }
        Float trailX0 = self->trailX0;
        if (trailX0 >= 700.0f)
            return;
        Float f = 0;
        Float f2 = 0;
        if (trailX0 < 700.0f)
        {
            f = 700.0f;
            f2 = 94.0f;
        }
        if (trailX0 < 510.0f)
        {
            f = 510.0f;
            f2 = 154.0f;
        }
        if (trailX0 < 400.0f)
        {
            f = 400.0f;
            f2 = 194.0f;
        }
        if (trailX0 < 320.0f)
        {
            f = 320.0f;
            f2 = 154.0f;
        }
        if (trailX0 < 230.0f)
        {
            f = 250.0f;
            f2 = 94.0f;
        }
        if (trailX0 < 150.0f)
        {
            f = 150.0f;
            f2 = 154.0f;
        }
        uint64_t fptodp2 = fptodp(f - trailX0);
        Float dptofp2 = dptofp(atan2(fptodp2, fptodp(f2 - self->trailY0)));
        Float heading = self->heading;
        if (heading > dptofp2)
            self->heading = heading - 0.08f;
        Float heading2 = self->heading;
        if (heading2 < dptofp2)
            self->heading = heading2 + 0.08f;
        Float dptofp3 = dptofp(dpmul(0x401e000000000000, sin(fptodp(self->heading))));
        self->trailX0 += dptofp3;
        Float dptofp4 = dptofp(dpmul(0x401e000000000000, cos(fptodp(self->heading))));
        self->trailY0 += dptofp4;
    }

    // CSprite::Draw(): it calls fptosi, GetVif1Packet, CTextureManager::GetTexture, rand, CScFader::Get, set2DSprite.
    DC_OVERLAY_FUNCTION(title, 0x1dd4760, "Draw__7CSpriteFv", void, CSprite_Draw, (Pointer<CSprite> self))
    {
        Frame<0x100> frame;
        Pointer<IntRect> intRect(frame + 0x60);
        Pointer<IntRect> intRect2(frame + 0x70);
        Pointer<IntRect> intRect3(frame + 0x80);
        Pointer<IntRect> intRect4(frame + 0x90);
        Pointer<IntRect> intRect5(frame + 0xa0);
        Pointer<IntRect> intRect6(frame + 0xb0);
        Pointer<IntRect> intRect7(frame + 0xc0);
        Pointer<IntRect> intRect8(frame + 0xd0);
        Pointer<uint8_t> bytes(frame + 0xe8);
        Pointer<uint8_t> bytes2(frame + 0xf0);
        if (self->trailX0 >= 700.0f)
            return;
        int n = *Pointer<uint8_t>(0x2a22dc);
        *bytes.as<uint32_t>() = *Pointer<uint32_t>(0x2a22d8);
        bytes[4] = n;
        for (int i = 0; turn(i < 5); i++)
        {
            *intRect2 = {0, 0, 64, 64};
            int y = fptosi(asFloat(*Pointer<uint32_t>(i * 4 + self.address + 48)) - 16.0f);
            Float x = asFloat(*Pointer<uint32_t>(self.address + i * 4));
            fptosi(x);
            *intRect = {fptosi(x), y, 64, 64};
            int vif1Packet = GetVif1Packet();
            Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, 0x1de0f08 /* "pat01" */, -1);
            int n2 = rand();
            set2DSprite3(vif1Packet, texture, intRect, intRect2, CScFader_Get(CFade, n2 % bytes[i]) & 255);
        }
        *intRect4 = {0, 0, 32, 32};
        int n2 = rand();
        int i = n2 & 15;
        if (n2 < 0 && i)
            i -= 16;
        int y = fptosi(self->trailY0 + Float(i));
        int n3 = rand();
        int i2 = n3 & 7;
        if (n3 < 0 && i2)
            i2 -= 8;
        *intRect3 = {fptosi(8.0f + (self->trailX0 - Float(i2))), y, 16, 16};
        int vif1Packet = GetVif1Packet();
        Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, 0x1de0f10 /* "pat02" */, -1);
        int n4 = rand();
        int i3 = n4 & 127;
        if (n4 < 0 && i3)
            i3 -= 128;
        set2DSprite3(vif1Packet, texture, intRect3, intRect4, CScFader_Get(CFade, i3) & 255);
        *intRect6 = {0, 0, 32, 32};
        int n5 = rand();
        int y2 = fptosi(self->trailY0 + Float(n5 % 24) - 6.0f);
        int n6 = rand();
        int i4 = n6 & 15;
        if (n6 < 0 && i4)
            i4 -= 16;
        *intRect5 = {fptosi(8.0f + (self->trailX0 - Float(i4))), y2, 16, 16};
        int vif1Packet2 = GetVif1Packet();
        Pointer<CTexture> texture2 = CTextureManager_GetTexture2(TexManager, 0x1de0f10 /* "pat02" */, -1);
        int n7 = rand();
        int i5 = n7 & 127;
        if (n7 < 0 && i5)
            i5 -= 128;
        set2DSprite3(vif1Packet2, texture2, intRect5, intRect6, CScFader_Get(CFade, i5) & 255);
        int faderNo8To9 = titleSpriteFaders().faderNo8To9;
        int faderNo10 = titleSpriteFaders().faderNo10;
        *bytes2.as<uint64_t>() = *Pointer<uint64_t>(0x1ddbd58);
        *Pointer<uint16_t>(bytes2.address + 8) = faderNo8To9;
        bytes2[10] = faderNo10;
        for (int i6 = 1; turn(i6 < 12); i6++)
        {
            *intRect8 = {0, 0, 32, 32};
            int n8 = rand();
            int i7 = n8 & 15;
            if (n8 < 0 && i7)
                i7 -= 16;
            int y3 = fptosi(4.0f + (asFloat(*Pointer<uint32_t>(i6 * 4 + self.address + 48)) + Float(i7)));
            int n9 = rand();
            int i8 = n9 & 7;
            if (n9 < 0 && i8)
                i8 -= 8;
            intRect7->x = fptosi(8.0f + (asFloat(*Pointer<uint32_t>(self.address + i6 * 4)) - Float(i8)));
            intRect7->y = y3;
            intRect7->w = 8;
            intRect7->h = 8;
            int vif1Packet3 = GetVif1Packet();
            Pointer<CTexture> texture3 = CTextureManager_GetTexture2(TexManager, 0x1de0f10 /* "pat02" */, -1);
            set2DSprite3(vif1Packet3, texture3, intRect7, intRect8, CScFader_Get(CFade, bytes2[i6]) & 255);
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
        self->rowLevel4 = 0;
        self->rowLevel3 = 0;
        self->rowLevel2 = 0;
        self->rowLevel1 = 0;
        self->rowLevel0 = 0;
    }

    // CCursol::Init(): a leaf (no calls).
    DC_OVERLAY_FUNCTION(title, 0x1dd4cf0, "Init__7CCursolFv", void, CCursol_Init, (Pointer<CCursol> self))
    {
        self->selected = 0;
        self->posY = 288.0f;
        self->targetY = 288.0f;
        self->rowLevel4 = 0;
        self->rowLevel3 = 0;
        self->rowLevel2 = 0;
        self->rowLevel1 = 0;
        self->rowLevel0 = 0;
    }

    // CCursol::Move(): a leaf (no calls).
    DC_OVERLAY_FUNCTION(title, 0x1dd4d20, "Move__7CCursolFv", int, CCursol_Move, (Pointer<CCursol> self))
    {
        Float targetY = self->targetY;
        Float posY = self->posY;
        if (targetY > posY)
        {
            self->posY = posY + (targetY - posY) / 4.0f;
            Float targetY2 = self->targetY;
            if (targetY2 - self->posY < 1.0f)
            {
                self->posY = targetY2;
                self->arrived = 1;
            }
            else
                self->arrived = 0;
        }
        Float targetY2 = self->targetY;
        Float posY2 = self->posY;
        if (targetY2 < posY2)
        {
            self->posY = posY2 - (posY2 - targetY2) / 4.0f;
            Float targetY3 = self->targetY;
            if (self->posY - targetY3 < 1.0f)
            {
                self->posY = targetY3;
                self->arrived = 1;
            }
            else
                self->arrived = 0;
        }
        switch (self->selected)
        {
        case 0:
        {
            int rowLevel0 = self->rowLevel0;
            if (rowLevel0 < 127)
                self->rowLevel0 = rowLevel0 + 8;
            int rowLevel1 = self->rowLevel1;
            if (rowLevel1 > 0)
                self->rowLevel1 = rowLevel1 - 8;
            int rowLevel2 = self->rowLevel2;
            if (rowLevel2 > 0)
                self->rowLevel2 = rowLevel2 - 8;
            int rowLevel3 = self->rowLevel3;
            if (rowLevel3 > 0)
                self->rowLevel3 = rowLevel3 - 8;
            int rowLevel4 = self->rowLevel4;
            if (rowLevel4 > 0)
                self->rowLevel4 = rowLevel4 - 8;
            break;
        }
        case 1:
        {
            int rowLevel0 = self->rowLevel0;
            if (rowLevel0 > 0)
                self->rowLevel0 = rowLevel0 - 8;
            int rowLevel1 = self->rowLevel1;
            if (rowLevel1 < 127)
                self->rowLevel1 = rowLevel1 + 8;
            int rowLevel2 = self->rowLevel2;
            if (rowLevel2 > 0)
                self->rowLevel2 = rowLevel2 - 8;
            int rowLevel3 = self->rowLevel3;
            if (rowLevel3 > 0)
                self->rowLevel3 = rowLevel3 - 8;
            int rowLevel4 = self->rowLevel4;
            if (rowLevel4 > 0)
                self->rowLevel4 = rowLevel4 - 8;
            break;
        }
        case 2:
        {
            int rowLevel0 = self->rowLevel0;
            if (rowLevel0 > 0)
                self->rowLevel0 = rowLevel0 - 8;
            int rowLevel1 = self->rowLevel1;
            if (rowLevel1 > 0)
                self->rowLevel1 = rowLevel1 - 8;
            int rowLevel2 = self->rowLevel2;
            if (rowLevel2 < 127)
                self->rowLevel2 = rowLevel2 + 8;
            int rowLevel3 = self->rowLevel3;
            if (rowLevel3 > 0)
                self->rowLevel3 = rowLevel3 - 8;
            int rowLevel4 = self->rowLevel4;
            if (rowLevel4 > 0)
                self->rowLevel4 = rowLevel4 - 8;
            break;
        }
        case 3:
        {
            int rowLevel0 = self->rowLevel0;
            if (rowLevel0 > 0)
                self->rowLevel0 = rowLevel0 - 8;
            int rowLevel1 = self->rowLevel1;
            if (rowLevel1 > 0)
                self->rowLevel1 = rowLevel1 - 8;
            int rowLevel2 = self->rowLevel2;
            if (rowLevel2 > 0)
                self->rowLevel2 = rowLevel2 - 8;
            int rowLevel3 = self->rowLevel3;
            if (rowLevel3 < 127)
                self->rowLevel3 = rowLevel3 + 8;
            int rowLevel4 = self->rowLevel4;
            if (rowLevel4 > 0)
                self->rowLevel4 = rowLevel4 - 8;
            break;
        }
        case 4:
        {
            int rowLevel0 = self->rowLevel0;
            if (rowLevel0 > 0)
                self->rowLevel0 = rowLevel0 - 8;
            int rowLevel1 = self->rowLevel1;
            if (rowLevel1 > 0)
                self->rowLevel1 = rowLevel1 - 8;
            int rowLevel2 = self->rowLevel2;
            if (rowLevel2 > 0)
                self->rowLevel2 = rowLevel2 - 8;
            int rowLevel3 = self->rowLevel3;
            if (rowLevel3 > 0)
                self->rowLevel3 = rowLevel3 - 8;
            int rowLevel4 = self->rowLevel4;
            if (rowLevel4 < 127)
                self->rowLevel4 = rowLevel4 + 8;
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
        int level = self->level;
        if (level >= 128)
            return 1;
        self->level = level + 2;
        if (self->level >= 129)
            self->level = 128;
        return 0;
    }

    // CScFader::In2(): a leaf (no calls).
    DC_OVERLAY_FUNCTION(title, 0x1dd5150, "In2__8CScFaderFv", int, CScFader_In2, (Pointer<CScFader> self))
    {
        int level = self->level;
        if (level >= 128)
            return 1;
        self->level = level + 8;
        if (self->level >= 129)
            self->level = 128;
        return 0;
    }

    // CScFader::Out(): a leaf (no calls).
    DC_OVERLAY_FUNCTION(title, 0x1dd51a0, "Out__8CScFaderFv", int, CScFader_Out, (Pointer<CScFader> self))
    {
        int level = self->level;
        if (level < -3)
            return 1;
        self->level = level - 2;
        if (self->level < -4)
            self->level = -4;
        return 0;
    }

    // CScFader::Get(int): a leaf (no calls).
    DC_OVERLAY_FUNCTION(title, 0x1dd51f0, "Get__8CScFaderFi", int, CScFader_Get, (Pointer<CScFader> self, int a1))
    {
        int level = self->level;
        if (level >= a1)
            return a1;
        if (level < 0)
            return 0;
        return level;
    }

    // CScFader::Skip(): a leaf (no calls).
    DC_OVERLAY_FUNCTION(title, 0x1dd5230, "Skip__8CScFaderFv", void, CScFader_Skip, (Pointer<CScFader> self))
    {
        self->level = 128;
    }

    // TiPlayVolSE(int, int, int, float): it calls CSound::GetSeNo, CSound::GetSeInfTbl, fptosi, CSound::SE_Play.
    DC_OVERLAY_FUNCTION(title, 0x1dd5240, "TiPlayVolSE__Fiiif", void, TiPlayVolSE, (int portNo, int program, int note, Float a3))
    {
        int seNo = CSound_GetSeNo(CSnd, program, note);
        Pointer<uint16_t> seInfTbl2 = CSound_GetSeInfTbl(CSnd);
        int n = fptosi(Float(int16_t(seInfTbl2[seNo * 2 + 1])) * a3);
        if (n < 0)
            n = 0;
        if (n >= 128)
            n = 127;
        CSound_SE_Play4(CSnd, portNo, program, note, 64, 127, n, 0);
    }
}
