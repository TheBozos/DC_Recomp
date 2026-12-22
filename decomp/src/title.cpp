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
        Pointer<FVector> vector(frame + 0x160);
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
        int i = 0x1ddbac0;
        int i2 = frame + 0x50;
        int i3 = 5;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            i += 16;
            i3--;
            *Pointer<Quad>(i2) = quad;
            i2 += 16;
        } while (turn(i3 > 0));
        *Pointer<uint32_t>(i2) = *Pointer<uint32_t>(i);
        CTextureManager_Initialize(TexManager, 16352);
        CTextureManager_LoadTextureBlock3(TexManager, -1, frame + 0x50, w.readBuffer);
        LoadFileMenuData(0x1de0d58 /* "stayframe.img" */, w.readBuffer);
        CTextureManager_EnterFixTextureZ(TexManager, w.readBuffer);
        LoadFile(0x1de0d70 /* "titledat/title.pak" */, w.readBuffer, 0);
        int i4 = 0x1ddbb20;
        int i5 = frame + 0xb0;
        int i6 = 5;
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
        titleInitFrame->textures[4].name = GetPackFile2(w.readBuffer, 0x1de0d88 /* "bg.img" */, 0);
        titleInitFrame->textures[5].name = GetPackFile2(w.readBuffer, 0x1de0d90 /* "title.img" */, 0);
        titleInitFrame->textures[6].name = GetPackFile2(w.readBuffer, 0x1de0da0 /* "main.img" */, 0);
        titleInitFrame->textures[7].name = GetPackFile2(w.readBuffer, 0x1de0db0 /* "pat01.img" */, 0);
        titleInitFrame->textures[8].name = GetPackFile2(w.readBuffer, 0x1de0dc0 /* "pat02.img" */, 0);
        titleInitFrame->textures[9].name = GetPackFile2(w.readBuffer, 0x1de0dd0 /* "start.img" */, 0);
        titleInitFrame->textures[10].name = GetPackFile2(w.readBuffer, 0x1de0de0 /* "start3.img" */, 0);
        titleInitFrame->textures[11].name = GetPackFile2(w.readBuffer, 0x1de0df0 /* "icon01.img" */, 0);
        titleInitFrame->textures[12].name = GetPackFile2(w.readBuffer, 0x1de0e00 /* "trial.img" */, 0);
        CTextureManager_LoadTextureBlock2(TexManager, -1, frame + 0xb0);
        w.titleModel = LoadMDSFile(GetPackFile2(w.readBuffer, 0x1de0e10 /* "sky.mds" */, 0), 2, 0);
        vector->x = 0.0f;
        vector->y = 0.0f;
        vector->z = -28.0f;
        CFrame_SetPosition(w.titleModel, vector);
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
        int i7 = 0x1ddbbd0;
        int i8 = frame + 0x170;
        int i9 = 2;
        do
        {
            Quad quad = *Pointer<Quad>(i7);
            i7 += 16;
            i9--;
            *Pointer<Quad>(i8) = quad;
            i8 += 16;
        } while (turn(i9 > 0));
        *Pointer<uint32_t>(i8) = *Pointer<uint32_t>(i7);
        for (int i10 = 0; turn(i10 < 9); i10++)
        {
            int n = (Spark + i10).address;
            CCharacter_LoadPackData(n, w.readBuffer, titleInitFrame->packNames[i10], MotionData, 0);
            Spark[i10].motionFrame = 1.0f;
            Spark[i10].motionSpeed = 0.1f;
            Spark[i10].stepMotion = 0;
            Spark[i10].lastMotion = 0;
            Spark[i10].word30C = 0;
            Spark[i10].motionNo = 0;
            CCharacter_SetPosition3(n, 0.0f, 11.599f, -19.099f);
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
            for (int i10 = 0; turn(i10 < 10); i10++)
                CCursol_Move(g_CCursol);
        }
        CGamePad_SetAutoRepeat(GamePad, 20480, 30, 9);
        CGamePad_MenuModeOn(GamePad, 120);
    }

    // int TitleLoop(): the title screen's frame by its mode: the scenes, the choice; nonzero when done.
    DC_OVERLAY_FUNCTION(title, 0x1dd2220, "TitleLoop__Fv", int, TitleLoop, ())
    {
        Frame<0x80> frame;
        World &w = world();
        CCamera_GetPos(FCamera, frame + 0x20);
        CCameraFollow_Step(FCamera, 1);
        CCamera_GetCameraMatrix(FCamera, frame + 0x30);
        MGSetViewMatrix2(frame + 0x30, frame + 0x20);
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
                    int selected = titleCursol().selected;
                    if (selected != 2)
                    {
                        if (selected != 1)
                        {
                            if (!selected)
                                CCursol_Set(g_CCursol, 288.0f);
                        }
                        else
                            CCursol_Set(g_CCursol, 316.0f);
                    }
                    else
                        CCursol_Set(g_CCursol, 348.0f);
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
                    if (select2 != 2)
                    {
                        if (select2 != 1)
                        {
                            if (!select2)
                                w.titleMode = 8;
                        }
                        else
                            w.titleMode = 10;
                    }
                    else
                        w.titleMode = 12;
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
                *Pointer<uint64_t>(frame + 0x78) = *Pointer<uint64_t>(0x2a22d0);
                InitOpeningBook(w.readBuffer, frame + 0x78);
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
                if (menuSaveKey != 2)
                {
                    if (menuSaveKey != 1)
                    {
                        if (!menuSaveKey)
                            CScFader_In(CFade);
                    }
                    else
                    {
                        MapJump(w.saveDataPtr->mapNo, -1);
                        w.titleMode = 14;
                    }
                }
                else
                {
                    w.titleFlag = 0;
                    CFade->level = 0;
                    w.titleMode = 1;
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
        Pointer<CTexture> texture(frame + 0x1b0);
        Pointer<IntRect> intRect(frame + 0x200);
        Pointer<IntRect> intRect2(frame + 0x210);
        Pointer<IntRect> intRect3(frame + 0x220);
        Pointer<IntRect> intRect4(frame + 0x230);
        Pointer<IntRect> intRect5(frame + 0x240);
        Pointer<IntRect> intRect6(frame + 0x250);
        Pointer<IntRect> intRect7(frame + 0x260);
        Pointer<IntRect> intRect8(frame + 0x270);
        Pointer<IntRect> intRect9(frame + 0x280);
        Pointer<IntRect> intRect10(frame + 0x290);
        Pointer<IntRect> intRect11(frame + 0x2a0);
        Pointer<IntRect> intRect12(frame + 0x2b0);
        Pointer<IntRect> intRect13(frame + 0x2c0);
        Pointer<IntRect> intRect14(frame + 0x2d0);
        Pointer<IntRect> intRect15(frame + 0x2e0);
        Pointer<IntRect> intRect16(frame + 0x2f0);
        Pointer<IntRect> intRect17(frame + 0x300);
        Pointer<IntRect> intRect18(frame + 0x310);
        Pointer<IntRect> intRect19(frame + 0x320);
        Pointer<IntRect> intRect20(frame + 0x330);
        Pointer<IntRect> intRect21(frame + 0x340);
        Pointer<IntRect> intRect22(frame + 0x350);
        Pointer<IntRect> intRect23(frame + 0x360);
        Pointer<IntRect> intRect24(frame + 0x370);
        Pointer<IntRect> intRect25(frame + 0x380);
        Pointer<IntRect> intRect26(frame + 0x390);
        Pointer<IntRect> intRect27(frame + 0x3a0);
        Pointer<IntRect> intRect28(frame + 0x3b0);
        Pointer<IntRect> intRect29(frame + 0x3c0);
        Pointer<IntRect> intRect30(frame + 0x3d0);
        Pointer<IntRect> intRect31(frame + 0x3e0);
        Pointer<IntRect> intRect32(frame + 0x3f0);
        Pointer<IntRect> intRect33(frame + 0x400);
        Pointer<IntRect> intRect34(frame + 0x410);
        Pointer<IntRect> intRect35(frame + 0x420);
        Pointer<IntRect> intRect36(frame + 0x430);
        Pointer<IntRect> intRect37(frame + 0x440);
        Pointer<IntRect> intRect38(frame + 0x450);
        Pointer<IntRect> intRect39(frame + 0x460);
        Pointer<IntRect> intRect40(frame + 0x470);
        Pointer<GsTestFields> gsTestFields(frame + 0x480);
        Pointer<GsTex0Reg> gsTex0Reg(frame + 0x490);
        Pointer<GsTex0Reg> gsTex0Reg2(frame + 0x498);
        World &w = world();
        *Pointer<Quad>(frame + 0x30) = *Pointer<Quad>(0x1ddbc00);
        *Pointer<Quad>(frame + 0x40) = *Pointer<Quad>(0x1ddbc10);
        *Pointer<Quad>(frame + 0x50) = *Pointer<Quad>(0x1ddbc20);
        int i = 0x1ddbc30;
        int i2 = frame + 0xa0;
        int i3 = 4;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            i += 16;
            i3--;
            *Pointer<Quad>(i2) = quad;
            i2 += 16;
        } while (turn(i3 > 0));
        *Pointer<Quad>(frame + 0xe0) = *Pointer<Quad>(0x1ddbc70);
        *Pointer<Quad>(frame + 0xf0) = *Pointer<Quad>(0x1ddbc80);
        *Pointer<Quad>(frame + 0x100) = *Pointer<Quad>(0x1ddbc90);
        int i4 = 0x1ddbca0;
        int i5 = frame + 0x150;
        int i6 = 4;
        do
        {
            Quad quad = *Pointer<Quad>(i4);
            i4 += 16;
            i6--;
            *Pointer<Quad>(i5) = quad;
            i5 += 16;
        } while (turn(i6 > 0));
        *Pointer<Quad>(frame + 0x190) = *Pointer<Quad>(0x1ddbce0);
        int titleMode = w.titleMode;
        if (titleMode && (titleMode != 6 || CCursol_GetSelect(g_CCursol)) && w.titleMode != 7)
            *Pointer<uint32_t>(frame + 0x19c) = 0x43000000;
        else
            *Pointer<uint32_t>(frame + 0x19c) = Float(CScFader_Get(CFade, 128)).bits;
        MGSetAmbient(frame + 0x190);
        sceVu0Normalize(frame + 0x30, frame + 0x30);
        sceVu0Normalize(frame + 0x40, frame + 0x40);
        sceVu0Normalize(frame + 0x50, frame + 0x50);
        sceVu0NormalLightMatrix(frame + 0x60, frame + 0x30, frame + 0x40, frame + 0x50);
        MGSetPLight(frame + 0x60, frame + 0xa0);
        int titleMode2 = w.titleMode;
        if (titleMode2 != 9 && titleMode2 != 14)
        {
            CTextureManager_ReloadTexture(TexManager, GetVif1Packet(), 0);
            Float f2 = titleRot().y + 0.001f;
            titleRot().y = f2;
            if (f2 > 3.14f)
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
                *Pointer<uint32_t>(frame + 0x19c) = 0x42c80000;
            else
                *Pointer<uint32_t>(frame + 0x19c) = Float(CScFader_Get(CFade, 100)).bits;
            MGSetAmbient(frame + 0x190);
            CCharacter_Draw(Cloud_2);
        }
        if (w.titleMode || CScFader_Get(CFade, 128) >= 4)
        {
            MGSetGsTEST(gsTestFields);
            gsTestFields->alphaFail &= -65;
            gsTestFields->alphaTest &= -2;
            MGSetGsTEST(gsTestFields);
            setbilinear(1);
            intRect2->x = 1;
            intRect2->y = 0;
            intRect2->w = 639;
            intRect2->h = 45;
            intRect->x = 0;
            intRect->y = 0;
            intRect->w = 640;
            intRect->h = 85;
            int vif1Packet = GetVif1Packet();
            set2DSprite3(vif1Packet, CTextureManager_GetTexture2(TexManager, 0x1de0e90 /* "frame_image" */, -1), intRect, intRect2, 112);
            for (int i7 = 1; turn(i7 < 4); i7++)
            {
                intRect4->x = 1;
                int n = i7 * 7;
                int n2 = n * 3;
                intRect4->y = n2 << 1;
                intRect4->w = 639;
                intRect4->h = 45;
                intRect3->x = 0;
                intRect3->y = (n2 << 2) + 1;
                intRect3->w = 640;
                intRect3->h = 84;
                int vif1Packet2 = GetVif1Packet();
                set2DSprite3(vif1Packet2, CTextureManager_GetTexture2(TexManager, 0x1de0e90 /* "frame_image" */, -1), intRect3, intRect4, 114);
            }
            intRect6->x = 1;
            intRect6->y = 167;
            intRect6->w = 639;
            intRect6->h = 57;
            intRect5->x = 0;
            intRect5->y = 336;
            intRect5->w = 640;
            intRect5->h = 105;
            int vif1Packet2 = GetVif1Packet();
            set2DSprite3(vif1Packet2, CTextureManager_GetTexture2(TexManager, 0x1de0e90 /* "frame_image" */, -1), intRect5, intRect6, 114);
            intRect8->x = 1;
            intRect8->y = 220;
            intRect8->w = 639;
            intRect8->h = 3;
            intRect7->x = 0;
            intRect7->y = 440;
            intRect7->w = 640;
            intRect7->h = 8;
            int vif1Packet3 = GetVif1Packet();
            set2DSprite3(vif1Packet3, CTextureManager_GetTexture2(TexManager, 0x1de0e90 /* "frame_image" */, -1), intRect7, intRect8, 114);
            MGSetGsTEST(0);
        }
        MGGetFBuffTex(frame + 0x488);
        Pointer<CTexture> texture2(CTextureManager_GetTexture2(TexManager, 0x1de0e90 /* "frame_image" */, -1));
        gsTex0Reg->value = texture2->tex0;
        *Pointer<uint16_t>(frame + 0x48a) = (*Pointer<uint16_t>(frame + 0x48a) & -1009) | 16;
        intRect10->x = 0;
        intRect10->y = 0;
        intRect10->w = 10240;
        intRect10->h = 3584;
        intRect9->x = 0;
        intRect9->y = 0;
        intRect9->w = 10240;
        intRect9->h = 3584;
        MGStretchMoveImage(frame + 0x488, intRect9, gsTex0Reg, intRect10);
        MGClearZBuffer(0);
        int titleMode4 = w.titleMode;
        if (titleMode4 == 13)
        {
            CTextureManager_ReloadTexture(TexManager, GetVif1Packet(), 2);
            DrawMenuOption();
        }
        else if (titleMode4 == 11)
        {
            CTextureManager_ReloadTexture(TexManager, GetVif1Packet(), 2);
            DrawMenuSave(0);
        }
        else if (titleMode4 == 9)
        {
            CTextureManager_ReloadTexture(TexManager, GetVif1Packet(), 2);
            OpeningBookDraw();
        }
        else if (titleMode4 == 7 || titleMode4 == 6 || titleMode4 == 5 || titleMode4 == 4 || titleMode4 == 1 || titleMode4 == 3)
        {
            sceVu0Normalize(frame + 0xe0, frame + 0xe0);
            sceVu0Normalize(frame + 0xf0, frame + 0xf0);
            sceVu0Normalize(frame + 0x100, frame + 0x100);
            sceVu0NormalLightMatrix(frame + 0x110, frame + 0xe0, frame + 0xf0, frame + 0x100);
            MGSetPLight(frame + 0x110, frame + 0x150);
            CLogo_Sparkdraw(g_CLogo, titleLogo().motionFrame);
            CLogo_Draw(g_CLogo);
            intRect12->x = 0;
            intRect12->y = 0;
            intRect12->w = 288;
            intRect12->h = 170;
            intRect11->x = 0;
            intRect11->y = 62;
            intRect11->w = 288;
            intRect11->h = 170;
            int vif1Packet = GetVif1Packet();
            int texture22 = CTextureManager_GetTexture2(TexManager, 0x1de0ea0 /* "main" */, -1);
            set2DSprite3(vif1Packet, texture22, intRect11, intRect12, CScFader_Get(CFade, w.titleLogoAlpha) & 255);
            intRect14->x = 288;
            intRect14->y = 50;
            intRect14->w = 72;
            intRect14->h = 190;
            intRect13->x = 288;
            intRect13->y = 112;
            intRect13->w = 72;
            intRect13->h = 190;
            int vif1Packet2 = GetVif1Packet();
            int texture23 = CTextureManager_GetTexture2(TexManager, 0x1de0ea0 /* "main" */, -1);
            set2DSprite3(vif1Packet2, texture23, intRect13, intRect14, CScFader_Get(CFade, w.titleLogoAlpha) & 255);
            intRect16->x = 360;
            intRect16->y = 80;
            intRect16->w = 412;
            intRect16->h = 160;
            intRect15->x = 360;
            intRect15->y = 142;
            intRect15->w = 412;
            intRect15->h = 160;
            int vif1Packet3 = GetVif1Packet();
            int texture24 = CTextureManager_GetTexture2(TexManager, 0x1de0ea0 /* "main" */, -1);
            set2DSprite3(vif1Packet3, texture24, intRect15, intRect16, CScFader_Get(CFade, w.titleLogoAlpha) & 255);
            *Pointer<uint32_t>(frame + 0x19c) = Float(CScFader_Get(CFade, 128)).bits;
            MGSetAmbient(frame + 0x190);
            if (CScFader_Get(CFade, 128) == 128)
                CSprite_Draw(g_CSprite);
            intRect18->x = 0;
            intRect18->y = 64;
            intRect18->w = 512;
            intRect18->h = 64;
            intRect17->x = 64;
            intRect17->y = 362;
            intRect17->w = 512;
            intRect17->h = 64;
            int vif1Packet4 = GetVif1Packet();
            int texture25 = CTextureManager_GetTexture2(TexManager, 0x1de0ea8 /* "start" */, -1);
            set2DSprite3(vif1Packet4, texture25, intRect17, intRect18, CScFader_Get(CFade, w.titleScene) & 255);
            if (w.titleMode == 3)
            {
                intRect20->x = 0;
                intRect20->y = 0;
                intRect20->w = 512;
                intRect20->h = 64;
                intRect19->x = 64;
                intRect19->y = 296;
                intRect19->w = 512;
                intRect19->h = 64;
                int vif1Packet5 = GetVif1Packet();
                int texture26 = CTextureManager_GetTexture2(TexManager, 0x1de0ea8 /* "start" */, -1);
                set2DSprite3(vif1Packet5, texture26, intRect19, intRect20, CScFader_Get(CFade, w.titleSceneB) & 255);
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
                if (select2 != 2)
                {
                    if (select2 != 1)
                    {
                        if (!select2)
                        {
                            intRect22->x = 0;
                            intRect22->y = 0;
                            intRect22->w = 256;
                            intRect22->h = 32;
                            intRect21->x = 193;
                            intRect21->y = 280;
                            intRect21->w = 256;
                            intRect21->h = 32;
                            int vif1Packet5 = GetVif1Packet();
                            int texture26 = CTextureManager_GetTexture2(TexManager, 0x1de0eb0 /* "start3" */, -1);
                            set2DSprite3(vif1Packet5, texture26, intRect21, intRect22, CScFader_Get(CFade, w.titleSceneE) & 255);
                            intRect24->x = 0;
                            intRect24->y = 32;
                            intRect24->w = 256;
                            intRect24->h = 32;
                            intRect23->x = 193;
                            intRect23->y = 312;
                            intRect23->w = 256;
                            intRect23->h = 32;
                            int vif1Packet6 = GetVif1Packet();
                            int texture27 = CTextureManager_GetTexture2(TexManager, 0x1de0eb0 /* "start3" */, -1);
                            set2DSprite3(vif1Packet6, texture27, intRect23, intRect24, CScFader_Get(CFade, 32) & 255);
                            intRect26->x = 0;
                            intRect26->y = 64;
                            intRect26->w = 256;
                            intRect26->h = 32;
                            intRect25->x = 193;
                            intRect25->y = 344;
                            intRect25->w = 256;
                            intRect25->h = 32;
                            int vif1Packet7 = GetVif1Packet();
                            int texture28 = CTextureManager_GetTexture2(TexManager, 0x1de0eb0 /* "start3" */, -1);
                            set2DSprite3(vif1Packet7, texture28, intRect25, intRect26, CScFader_Get(CFade, 32) & 255);
                        }
                    }
                    else
                    {
                        intRect28->x = 0;
                        intRect28->y = 0;
                        intRect28->w = 256;
                        intRect28->h = 32;
                        intRect27->x = 193;
                        intRect27->y = 280;
                        intRect27->w = 256;
                        intRect27->h = 32;
                        int vif1Packet5 = GetVif1Packet();
                        int texture26 = CTextureManager_GetTexture2(TexManager, 0x1de0eb0 /* "start3" */, -1);
                        set2DSprite3(vif1Packet5, texture26, intRect27, intRect28, CScFader_Get(CFade, 32) & 255);
                        intRect30->x = 0;
                        intRect30->y = 32;
                        intRect30->w = 256;
                        intRect30->h = 32;
                        intRect29->x = 193;
                        intRect29->y = 312;
                        intRect29->w = 256;
                        intRect29->h = 32;
                        int vif1Packet6 = GetVif1Packet();
                        int texture27 = CTextureManager_GetTexture2(TexManager, 0x1de0eb0 /* "start3" */, -1);
                        set2DSprite3(vif1Packet6, texture27, intRect29, intRect30, CScFader_Get(CFade, w.titleSceneE) & 255);
                        intRect32->x = 0;
                        intRect32->y = 64;
                        intRect32->w = 256;
                        intRect32->h = 32;
                        intRect31->x = 193;
                        intRect31->y = 344;
                        intRect31->w = 256;
                        intRect31->h = 32;
                        int vif1Packet7 = GetVif1Packet();
                        int texture28 = CTextureManager_GetTexture2(TexManager, 0x1de0eb0 /* "start3" */, -1);
                        set2DSprite3(vif1Packet7, texture28, intRect31, intRect32, CScFader_Get(CFade, 32) & 255);
                    }
                }
                else
                {
                    intRect34->x = 0;
                    intRect34->y = 0;
                    intRect34->w = 256;
                    intRect34->h = 32;
                    intRect33->x = 193;
                    intRect33->y = 280;
                    intRect33->w = 256;
                    intRect33->h = 32;
                    int vif1Packet5 = GetVif1Packet();
                    int texture26 = CTextureManager_GetTexture2(TexManager, 0x1de0eb0 /* "start3" */, -1);
                    set2DSprite3(vif1Packet5, texture26, intRect33, intRect34, CScFader_Get(CFade, 32) & 255);
                    intRect36->x = 0;
                    intRect36->y = 32;
                    intRect36->w = 256;
                    intRect36->h = 32;
                    intRect35->x = 193;
                    intRect35->y = 312;
                    intRect35->w = 256;
                    intRect35->h = 32;
                    int vif1Packet6 = GetVif1Packet();
                    int texture27 = CTextureManager_GetTexture2(TexManager, 0x1de0eb0 /* "start3" */, -1);
                    set2DSprite3(vif1Packet6, texture27, intRect35, intRect36, CScFader_Get(CFade, 32) & 255);
                    intRect38->x = 0;
                    intRect38->y = 64;
                    intRect38->w = 256;
                    intRect38->h = 32;
                    intRect37->x = 193;
                    intRect37->y = 344;
                    intRect37->w = 256;
                    intRect37->h = 32;
                    int vif1Packet7 = GetVif1Packet();
                    int texture28 = CTextureManager_GetTexture2(TexManager, 0x1de0eb0 /* "start3" */, -1);
                    set2DSprite3(vif1Packet7, texture28, intRect37, intRect38, CScFader_Get(CFade, w.titleSceneE) & 255);
                }
                if (w.titleMode != 7)
                {
                    setbilinear(0);
                    w.cursorVibeCnt++;
                    *Pointer<Quad>(frame + 0x1a0) = *Pointer<Quad>(0x1ddbd00);
                    int pos3 = CCursol_GetPos(g_CCursol);
                    int texture26 = CTextureManager_GetTexture2(TexManager, 0x1de0eb8 /* "icon01" */, -1);
                    DrawObjectVibe2(225, pos3, texture26, frame + 0x1a0, 128, CScFader_Get(CFade, 128));
                    setbilinear(1);
                }
            }
        }
        MGGetFBuffBackTex(gsTex0Reg2);
        CTexture_construct(texture);
        texture->tex0 = gsTex0Reg2->value;
        intRect40->x = 0;
        intRect40->y = 0;
        intRect40->w = 640;
        intRect40->h = 224;
        intRect39->x = 0;
        intRect39->y = 0;
        intRect39->w = 640;
        intRect39->h = 448;
        set2DSprite6(0, texture, intRect39, intRect40, 128, 128, 128, 35);
    }

    // __sinit_title.cpp: the title overlay's statics built (its cameras, scenes and lights: their constructors and
    // destructors registered), the title's mode 0.
    DC_OVERLAY_FUNCTION(title, 0x1de1860, "__sinit_title.cpp", void, __sinit_title_cpp, ())
    {
        game_register_global_object(CCamera_construct(Camera, 4.0f), 0x124770, 0x1e51610);
        game_register_global_object(CCameraFollow_construct(FCamera, 60.0f, 20.0f, 0.0f, 4.0f), 0x124c80, 0x1e518e0);
        CObject_construct2(Cloud_2, 1.0f);
        titleCloud().vtable = CCharacterVtable;
        CTextureAnime_construct2(AddressOf(Cloud_2, texAnime), 0, 0);
        game_construct_array(0x1e52000, 0x143610, 0, 128, 8);
        game_construct_array(0x1e52400, 0x143610, 0, 128, 8);
        game_construct_array(0x1e528e0, 0x156b60, 0, 48, 2);
        callAt<void>(titleCloud().vtable->initialize, int(Cloud_2.address));
        CObject_construct2(Logo, 1.0f);
        titleLogo().vtable = CCharacterVtable;
        CTextureAnime_construct2(AddressOf(Logo, texAnime), 0, 0);
        game_construct_array(0x1e531b0, 0x143610, 0, 128, 8);
        game_construct_array(0x1e535b0, 0x143610, 0, 128, 8);
        game_construct_array(0x1e53a90, 0x156b60, 0, 48, 2);
        callAt<void>(titleLogo().vtable->initialize, int(Logo.address));
        game_construct_array(Spark.address, 0x143530, 0, 4528, 9);
        world().titleMode = 0;
        CFade->level = 0;
        CSprite_construct(g_CSprite);
        CLogo_construct(g_CLogo);
        CCursol_construct(g_CCursol);
    }

    // void CLogo::Move(): the logo fading in by 4 to 128 (titleLogoAlpha), out once past 64.
    DC_OVERLAY_FUNCTION(title, 0x1dd43d0, "Move__5CLogoFv", void, CLogo_Move, (int self))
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
                *Pointer<uint32_t>(self.address + 76) = 0;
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
            *Pointer<uint32_t>(int(AddressOf(self, gap000[i * 4 + 36]).address)) = 40;
        }
        self->fadeFrame = 0;
        *Pointer<uint32_t>(self.address + 76) = 0;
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
    DC_OVERLAY_FUNCTION(title, 0x1dd3f80, "FadeOut__5CLogoFv", void, CLogo_FadeOut, (int self))
    {
        for (int i = 0; turn(i < 9); i++)
        {
            int n = *Pointer<uint32_t>(self + i * 4);
            if (n > 0)
                *Pointer<uint32_t>(self + i * 4) = n - 4;
        }
    }

    // CLogo::Sparkdraw(float): it calls MGSetAmbient, CCharacter::Draw.
    DC_OVERLAY_FUNCTION(title, 0x1dd3fc0, "Sparkdraw__5CLogoFf", void, CLogo_Sparkdraw, (int self, Float a1))
    {
        Frame<0x30> frame;
        *Pointer<Quad>(frame + 0x20) = *Pointer<Quad>(0x1ddbd10);
        MGSetAmbient(frame + 0x20);
        if (a1 > 1.0f && a1 < 41.0f)
            CCharacter_Draw(Spark);
        if (a1 > 10.0f && a1 < 50.0f)
            CCharacter_Draw(Spark + 1);
        if (a1 > 20.0f && a1 < 60.0f)
            CCharacter_Draw(Spark + 2);
        if (a1 > 30.0f && a1 < 70.0f)
            CCharacter_Draw(Spark + 3);
        if (a1 > 40.0f && a1 < 80.0f)
            CCharacter_Draw(Spark + 4);
        if (a1 > 50.0f && a1 < 90.0f)
            CCharacter_Draw(CWeaponElFx + 816);
        if (a1 > 60.0f && a1 < 100.0f)
            CCharacter_Draw(CWeaponElFx + 5344);
        if (a1 > 70.0f && a1 < 110.0f)
            CCharacter_Draw(MasekiEffect + 1936);
        if (a1 <= 80.0f)
            return;
        if (a1 >= 105.0f)
            return;
        CCharacter_Draw(MasekiEffect + 6464);
    }

    // CLogo::Draw(): it calls CFrame::SearchFrame, MGSetAmbient, MGDraw.
    DC_OVERLAY_FUNCTION(title, 0x1dd4290, "Draw__5CLogoFv", void, CLogo_Draw, (int self))
    {
        Frame<0x90> frame;
        Pointer<FVector> vector(frame + 0x50);
        *Pointer<Quad>(vector.address) = *Pointer<Quad>(0x1ddbd20);
        for (int i = 0; turn(i < 9); i++)
        {
            int i2 = 0x1ddbd30;
            int i3 = frame + 0x60;
            int i4 = 2;
            do
            {
                Quad quad = *Pointer<Quad>(i2);
                i2 += 16;
                i4--;
                *Pointer<Quad>(i3) = quad;
                i3 += 16;
            } while (turn(i4 > 0));
            *Pointer<uint32_t>(i3) = *Pointer<uint32_t>(i2);
            int frame2 = CFrame_SearchFrame(titleLogo().rootFrame, *Pointer<uint32_t>(i * 4 + (frame + 0) + 96));
            vector->w = Float(int(*Pointer<uint32_t>(self + i * 4)));
            *Pointer<uint32_t>(self + i * 4 + 36) = 40;
            vector->x = Float(int(*Pointer<uint32_t>(self + i * 4 + 36))) / 2.0f;
            vector->y = Float(int(*Pointer<uint32_t>(self + i * 4 + 36))) / 4.0f;
            vector->z = Float(int(*Pointer<uint32_t>(self + i * 4 + 36)));
            MGSetAmbient(vector);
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
        Float f2 = 0;
        Float f3 = 0;
        if (trailX0 < 700.0f)
        {
            f2 = 700.0f;
            f3 = 94.0f;
        }
        if (trailX0 < 510.0f)
        {
            f2 = 510.0f;
            f3 = 154.0f;
        }
        if (trailX0 < 400.0f)
        {
            f2 = 400.0f;
            f3 = 194.0f;
        }
        if (trailX0 < 320.0f)
        {
            f2 = 320.0f;
            f3 = 154.0f;
        }
        if (trailX0 < 230.0f)
        {
            f2 = 250.0f;
            f3 = 94.0f;
        }
        if (trailX0 < 150.0f)
        {
            f2 = 150.0f;
            f3 = 154.0f;
        }
        uint64_t fptodp2 = fptodp(f2 - trailX0);
        Float dptofp2 = dptofp(atan2(fptodp2, fptodp(f3 - self->trailY0)));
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
        if (self->trailX0 >= 700.0f)
            return;
        int n = *Pointer<uint8_t>(0x2a22dc);
        *Pointer<uint32_t>(frame + 0xe8) = *Pointer<uint32_t>(0x2a22d8);
        *Pointer<uint8_t>(frame + 0xe8 + 4) = n;
        for (int i = 0; turn(i < 5); i++)
        {
            intRect2->x = 0;
            intRect2->y = 0;
            intRect2->w = 64;
            intRect2->h = 64;
            int fptosi2 = fptosi(asFloat(*Pointer<uint32_t>(i * 4 + self.address + 48)) - 16.0f);
            Float f2 = asFloat(*Pointer<uint32_t>(self.address + i * 4));
            fptosi(f2);
            intRect->x = fptosi(f2);
            intRect->y = fptosi2;
            intRect->w = 64;
            intRect->h = 64;
            int vif1Packet = GetVif1Packet();
            int texture2 = CTextureManager_GetTexture2(TexManager, 0x1de0f08 /* "pat01" */, -1);
            int rand2 = rand();
            set2DSprite3(vif1Packet, texture2, intRect, intRect2, CScFader_Get(CFade, rand2 % *Pointer<uint8_t>(i + (frame + 0) + 232)) & 255);
        }
        intRect4->x = 0;
        intRect4->y = 0;
        intRect4->w = 32;
        intRect4->h = 32;
        int rand2 = rand();
        int i = rand2 & 15;
        if (rand2 < 0 && i)
            i -= 16;
        int fptosi2 = fptosi(self->trailY0 + Float(i));
        int rand3 = rand();
        int i2 = rand3 & 7;
        if (rand3 < 0 && i2)
            i2 -= 8;
        intRect3->x = fptosi(8.0f + (self->trailX0 - Float(i2)));
        intRect3->y = fptosi2;
        intRect3->w = 16;
        intRect3->h = 16;
        int vif1Packet = GetVif1Packet();
        int texture2 = CTextureManager_GetTexture2(TexManager, 0x1de0f10 /* "pat02" */, -1);
        int rand4 = rand();
        int i3 = rand4 & 127;
        if (rand4 < 0 && i3)
            i3 -= 128;
        set2DSprite3(vif1Packet, texture2, intRect3, intRect4, CScFader_Get(CFade, i3) & 255);
        intRect6->x = 0;
        intRect6->y = 0;
        intRect6->w = 32;
        intRect6->h = 32;
        int rand5 = rand();
        int fptosi3 = fptosi(self->trailY0 + Float(rand5 % 24) - 6.0f);
        int rand6 = rand();
        int i4 = rand6 & 15;
        if (rand6 < 0 && i4)
            i4 -= 16;
        intRect5->x = fptosi(8.0f + (self->trailX0 - Float(i4)));
        intRect5->y = fptosi3;
        intRect5->w = 16;
        intRect5->h = 16;
        int vif1Packet2 = GetVif1Packet();
        int texture22 = CTextureManager_GetTexture2(TexManager, 0x1de0f10 /* "pat02" */, -1);
        int rand7 = rand();
        int i5 = rand7 & 127;
        if (rand7 < 0 && i5)
            i5 -= 128;
        set2DSprite3(vif1Packet2, texture22, intRect5, intRect6, CScFader_Get(CFade, i5) & 255);
        int faderNo8To9 = titleSpriteFaders().faderNo8To9;
        int faderNo10 = titleSpriteFaders().faderNo10;
        *Pointer<uint64_t>(frame + 0xf0) = *Pointer<uint64_t>(0x1ddbd58);
        *Pointer<uint16_t>(frame + 0xf0 + 8) = faderNo8To9;
        *Pointer<uint8_t>(frame + 0xf0 + 10) = faderNo10;
        for (int i6 = 1; turn(i6 < 12); i6++)
        {
            intRect8->x = 0;
            intRect8->y = 0;
            intRect8->w = 32;
            intRect8->h = 32;
            int rand8 = rand();
            int i7 = rand8 & 15;
            if (rand8 < 0 && i7)
                i7 -= 16;
            int fptosi4 = fptosi(4.0f + (asFloat(*Pointer<uint32_t>(i6 * 4 + self.address + 48)) + Float(i7)));
            int rand9 = rand();
            int i8 = rand9 & 7;
            if (rand9 < 0 && i8)
                i8 -= 8;
            intRect7->x = fptosi(8.0f + (asFloat(*Pointer<uint32_t>(self.address + i6 * 4)) - Float(i8)));
            intRect7->y = fptosi4;
            intRect7->w = 8;
            intRect7->h = 8;
            int vif1Packet3 = GetVif1Packet();
            int texture23 = CTextureManager_GetTexture2(TexManager, 0x1de0f10 /* "pat02" */, -1);
            set2DSprite3(vif1Packet3, texture23, intRect7, intRect8, CScFader_Get(CFade, *Pointer<uint8_t>(i6 + (frame + 0) + 240)) & 255);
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
        int selected = self->selected;
        if (selected == 4)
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
        }
        else if (selected == 3)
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
        }
        else if (selected != 2)
        {
            if (selected != 1)
            {
                if (!selected)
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
                }
            }
            else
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
            }
        }
        else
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
        }
        if (self->targetY == self->posY)
            return 1;
        return 0;
    }

    // CCursol::Set(float): a leaf (no calls).
    DC_OVERLAY_FUNCTION(title, 0x1dd50b0, "Set__7CCursolFf", void, CCursol_Set, (Pointer<CCursol> self, Float a1))
    {
        self->targetY = a1;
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
    DC_OVERLAY_FUNCTION(title, 0x1dd5240, "TiPlayVolSE__Fiiif", void, TiPlayVolSE, (int a0, int a1, int a2, Float a3))
    {
        int seNo = CSound_GetSeNo(CSnd, a1, a2);
        int seInfTbl2 = CSound_GetSeInfTbl(CSnd);
        int fptosi2 = fptosi(Float(int16_t(*Pointer<uint16_t>(seNo * 4 + seInfTbl2 + 2))) * a3);
        if (fptosi2 < 0)
            fptosi2 = 0;
        if (fptosi2 >= 128)
            fptosi2 = 127;
        CSound_SE_Play4(CSnd, a0, a1, a2, 64, 127, fptosi2, 0);
    }
}
