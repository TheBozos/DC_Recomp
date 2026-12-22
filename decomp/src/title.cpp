// The title screen (TitleInit, TitleLoop, TitleDraw): its state left guest RAM for the native world (world.h:
// title...).
#include "dc/decomp/ps2float.h"
#include "dc/decomp/functions.h"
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
        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
    }

    // void TitleInit(int): the title screen set up: its model, scenes (CSc), state cleared (title...).
    DC_OVERLAY_FUNCTION(title, 0x1dd1ab0, "TitleInit__Fi", void, TitleInit, (int a0))
    {
        Frame<0x1a0> frame;
        World &w = world();
        InitializeDataBuffer();
        SetDataBuffer(0x2ab010, 200000);
        SetDataBuffer(0x2ab020, 500000);
        SetDataBuffer(0x2ab030, 300000);
        SetPacketReadBuffer(40000, 300000);
        MGSetRenderInfo(Float(750), 4.0f, Float(65535));
        CCamera_SetRef3(0x1e51620, 0, 0.0f, 0.0f, 0.0f);
        CCamera_SetPos2(0x1e51620, 0, 0.0f, 0.0f, 0.0f);
        CCameraFollow_SetFollow(0x1e518f0, 0.0f, 0.0f, 0.0f);
        CCameraFollow_SetAngle(0x1e518f0, 0.0f);
        CCameraFollow_SetDistance(0x1e518f0, 180.0f);
        CCameraFollow_SetHeight(0x1e518f0, 2.0f);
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
        CTextureManager_Initialize(0x1c75870, 16352);
        CTextureManager_LoadTextureBlock3(0x1c75870, -1, frame + 0x50, w.readBuffer);
        LoadFileMenuData(0x1de0d58, w.readBuffer);
        CTextureManager_EnterFixTextureZ(0x1c75870, w.readBuffer);
        LoadFile(0x1de0d70, w.readBuffer, 0);
        int i4 = 0x1ddbb20;
        int i5 = frame + 0xb0;
        int i6 = 5;
        do
        {
            Quad quad2 = *Pointer<Quad>(i4);
            Quad quad3 = *Pointer<Quad>(i4 + 16);
            i4 += 32;
            i6--;
            *Pointer<Quad>(i5) = quad2;
            *Pointer<Quad>(i5 + 16) = quad3;
            i5 += 32;
        } while (turn(i6 > 0));
        *Pointer<uint64_t>(i5) = *Pointer<uint64_t>(i4);
        Member(TitleInitFrame, textures[4].name, frame + 0xe0) = GetPackFile2(w.readBuffer, 0x1de0d88, 0);
        Member(TitleInitFrame, textures[5].name, frame + 0xec) = GetPackFile2(w.readBuffer, 0x1de0d90, 0);
        Member(TitleInitFrame, textures[6].name, frame + 0xf8) = GetPackFile2(w.readBuffer, 0x1de0da0, 0);
        Member(TitleInitFrame, textures[7].name, frame + 0x104) = GetPackFile2(w.readBuffer, 0x1de0db0, 0);
        Member(TitleInitFrame, textures[8].name, frame + 0x110) = GetPackFile2(w.readBuffer, 0x1de0dc0, 0);
        Member(TitleInitFrame, textures[9].name, frame + 0x11c) = GetPackFile2(w.readBuffer, 0x1de0dd0, 0);
        Member(TitleInitFrame, textures[10].name, frame + 0x128) = GetPackFile2(w.readBuffer, 0x1de0de0, 0);
        Member(TitleInitFrame, textures[11].name, frame + 0x134) = GetPackFile2(w.readBuffer, 0x1de0df0, 0);
        Member(TitleInitFrame, textures[12].name, frame + 0x140) = GetPackFile2(w.readBuffer, 0x1de0e00, 0);
        CTextureManager_LoadTextureBlock2(0x1c75870, -1, frame + 0xb0);
        w.titleModel = LoadMDSFile(GetPackFile2(w.readBuffer, 0x1de0e10, 0), 2, 0);
        Pointer<FVector>(frame + 0x160)->x = 0;
        Member(FVector, y, frame + 0x164) = 0;
        Member(FVector, z, frame + 0x168) = Float(-28.0f).bits;
        CFrame_SetPosition(w.titleModel, frame + 0x160);
        CCharacter_LoadPackData(0x1e51be0, w.readBuffer, 0x1de0e18, 0x2ab020, 0);
        titleCloud().motionFrame = Float(100.0f).bits;
        titleCloud().motionSpeed = *Pointer<uint32_t>(0x2a1870);
        titleCloud().stepMotion = 0;
        titleCloud().lastMotion = 0;
        titleCloud().word30C = 0;
        titleCloud().motionNo = 0;
        CCharacter_SetPosition3(0x1e51be0, 0.0f, 0.0f, -5.0f);
        CCharacter_LoadPackData(0x1e52d90, w.readBuffer, 0x1de0e28, 0x2ab020, 0);
        titleLogo().motionFrame = Float(1.0f).bits;
        titleLogo().motionSpeed = *Pointer<uint32_t>(0x2a1870);
        titleLogo().stepMotion = 0;
        titleLogo().lastMotion = 0;
        titleLogo().word30C = 0;
        titleLogo().motionNo = 0;
        int i7 = 0x1ddbbd0;
        int i8 = frame + 0x170;
        int i9 = 2;
        do
        {
            Quad quad4 = *Pointer<Quad>(i7);
            i7 += 16;
            i9--;
            *Pointer<Quad>(i8) = quad4;
            i8 += 16;
        } while (turn(i9 > 0));
        *Pointer<uint32_t>(i8) = *Pointer<uint32_t>(i7);
        for (int i10 = 0; turn(i10 < 9); i10++)
        {
            int n = i10 * 4528;
            int n2 = n + 0x1e53f40;
            CCharacter_LoadPackData(n2, w.readBuffer, Pointer<TitleInitFrame>(frame + 0)->packNames[i10], 0x2ab020, 0);
            Member(CCharacter, motionFrame, uint32_t(n + 0x1e54230)) = Float(1.0f).bits;
            Member(CCharacter, motionSpeed, uint32_t(n + 0x1e54238)) = *Pointer<uint32_t>(0x2a1870);
            Member(CCharacter, stepMotion, uint32_t(n + 0x1e54244)) = 0;
            Member(CCharacter, lastMotion, uint32_t(n + 0x1e54248)) = 0;
            Member(CCharacter, word30C, uint32_t(n + 0x1e5424c)) = 0;
            Member(CCharacter, motionNo, uint32_t(n + 0x1e54ba8)) = 0;
            CCharacter_SetPosition3(n2, 0.0f, asFloat(*Pointer<uint32_t>(0x2a18f8)), asFloat(*Pointer<uint32_t>(0x2a18fc)));
        }
        CSound_SetReverb(0x2a252c, 0, 4, 5);
        CSound_SetReverb(0x2a252c, 1, 0, 0);
        CSound_LoadSoundFileFromPack(0x2a252c, 0x1de0e38, w.readBuffer);
        CSound_SetVol(0x2a252c, 15, 256);
        CSound_SetVol(0x2a252c, 14, 256);
        CSound_SetVol(0x2a252c, 13, 256);
        CSound_SetVol(0x2a252c, 12, 256);
        CSound_SQ_Play(0x2a252c, 1, 0);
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
        *Pointer<uint32_t>(0x2a3428) = 0;
        CSprite_Init(0x1e5de70);
        CLogo_Init(0x1e5dee0);
        CCursol_Init(0x1e5df40);
        if (a0 == 1)
        {
            titleCursol().selected = 1;
            CCursol_Set(0x1e5df40, 316.0f);
            for (int i11 = 0; turn(i11 < 10); i11++)
                CCursol_Move(0x1e5df40);
        }
        CGamePad_SetAutoRepeat(0x1cbc540, 20480, 30, 9);
        CGamePad_MenuModeOn(0x1cbc540, 120);
    }

    // int TitleLoop(): the title screen's frame by its mode: the scenes, the choice; nonzero when done.
    DC_OVERLAY_FUNCTION(title, 0x1dd2220, "TitleLoop__Fv", int, TitleLoop, ())
    {
        Frame<0x80> frame;
        World &w = world();
        CCamera_GetPos(0x1e518f0, frame + 0x20);
        CCameraFollow_Step(0x1e518f0, 1);
        CCamera_GetCameraMatrix(0x1e518f0, frame + 0x30);
        MGSetViewMatrix2(frame + 0x30, frame + 0x20);
        CCharacter_Step(0x1e51be0);
        int titleMode = w.titleMode;
        if (uint32_t(titleMode) < 15)
        {
            jumpTable();
            switch (titleMode)
            {
            case 0:
            {
                if (CScFader_In(0x2a3428))
                    w.titleMode = 2;
                if (CGamePad_Down(0x1cbc540, 2048) && w.titleLoopWait >= 17)
                {
                    CScFader_Skip(0x2a3428);
                    w.titleMode = 3;
                }
                int titleLoopWait = w.titleLoopWait;
                if (titleLoopWait < 100)
                    w.titleLoopWait = titleLoopWait + 1;
                break;
            }
            case 1:
                if (CScFader_In2(0x2a3428))
                    w.titleMode = 4;
                break;
            case 2:
            {
                int titleStep = w.titleStep;
                if (titleStep < 120)
                    w.titleStep = titleStep + 1;
                else
                    w.titleMode = 3;
                if (CGamePad_Down(0x1cbc540, 2048))
                    w.titleMode = 3;
                break;
            }
            case 3:
                if (!CSprite_Se(0x1e5de70))
                    TiPlayVolSE(14, 38, 21, 1.0f);
                CSprite_Move(0x1e5de70);
                if (CGamePad_Down(0x1cbc540, 2048))
                {
                    titleLogo().motionFrame = Float(116.0f).bits;
                    w.titleScene = 128;
                    titleSprite().timer = Float(700.0f).bits;
                }
                if (asFloat(titleSprite().timer) > 100.0f)
                {
                    if (asFloat(titleLogo().motionFrame) < 116.0f)
                    {
                        for (int i = 0; turn(i < 9); i++)
                            CCharacter_Step(i * 4528 + 0x1e53f40);
                        CCharacter_Step(0x1e52d90);
                        CLogo_Fade(0x1e5dee0);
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
                            if (int(w.titleFadeB) >= 500)
                                w.titleFadeB = 500;
                        }
                        CLogo_Move(0x1e5dee0);
                    }
                    if (int(w.titleScene) >= 128 && CGamePad_Down(0x1cbc540, 2048))
                    {
                        TiPlayVolSE(13, 122, 25, 1.0f);
                        w.titleMode = 4;
                        w.titleFade = 0;
                    }
                    if (int(w.titleScene) >= 128)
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
                CLogo_Move(0x1e5dee0);
                if (CCursol_Move(0x1e5df40))
                {
                    if (CGamePad_Down(0x1cbc540, 4096))
                    {
                        titleCursol().selected--;
                        w.titleFade = 0;
                        TiPlayVolSE(13, 122, 24, 1.0f);
                    }
                    if (CGamePad_Down(0x1cbc540, 16384))
                    {
                        titleCursol().selected++;
                        w.titleFade = 0;
                        TiPlayVolSE(13, 122, 24, 1.0f);
                    }
                    if (int(titleCursol().selected) < 0)
                        titleCursol().selected = 2;
                    if (int(titleCursol().selected) >= 3)
                        titleCursol().selected = 0;
                    int selected = titleCursol().selected;
                    if (selected != 2)
                    {
                        if (selected != 1)
                        {
                            if (!selected)
                                CCursol_Set(0x1e5df40, 288.0f);
                        }
                        else
                            CCursol_Set(0x1e5df40, 316.0f);
                    }
                    else
                        CCursol_Set(0x1e5df40, 348.0f);
                    if (CGamePad_Down(0x1cbc540, 2048) || CGamePad_Down(0x1cbc540, 64))
                    {
                        TiPlayVolSE(14, 38, 20, 1.0f);
                        w.titleMode = 5;
                        w.titleFade = 0;
                    }
                    if (CGamePad_Down(0x1cbc540, 32))
                    {
                        w.titleLogoAlpha = 0;
                        w.titleSceneC = 0;
                        w.titleSceneB = 0;
                        w.titleScene = 0;
                        CSprite_Init(0x1e5de70);
                        CLogo_Init(0x1e5dee0);
                        CCursol_Init(0x1e5df40);
                        w.titleMode = 3;
                        w.titleFade = 0;
                    }
                    int titleFade2 = w.titleFade;
                    if (titleFade2 >= 1801)
                    {
                        titleCursol().selected = 3;
                        w.titleMode = 7;
                    }
                    else
                        w.titleFade = titleFade2 + 1;
                }
                break;
            case 5:
                CLogo_Move(0x1e5dee0);
                w.titleFlag = 1;
                w.titleOut++;
                if (w.titleOut >= 61)
                    w.titleMode = 6;
                break;
            case 6:
                w.titleOut++;
                if (CScFader_Out(0x2a3428))
                {
                    int select = CCursol_GetSelect(0x1e5df40);
                    if (select != 2)
                    {
                        if (select != 1)
                        {
                            if (!select)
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
                if (CScFader_Out(0x2a3428))
                {
                    SndStopAllSe();
                    CSound_Stop(0x2a252c, 0);
                    CSound_StopVoice(0x2a252c, 0);
                    w.titleMode = 14;
                }
                break;
            case 8:
            {
                SndStopAllSe();
                CSound_Stop(0x2a252c, 0);
                CSound_StopVoice(0x2a252c, 0);
                CSound_SetReverb(0x2a252c, 0, 4, 40);
                CSound_SetVol(0x2a252c, 15, 256);
                CSound_SetVol(0x2a252c, 14, 256);
                CSound_SetVol(0x2a252c, 13, 256);
                CSound_SetVol(0x2a252c, 12, 256);
                CSound_SQ_Play(0x2a252c, 0, 0);
                TiPlayVolSE(15, 16, 24, 0.5f);
                int n = frame + 0x78;
                *Pointer<uint64_t>(n) = *Pointer<uint64_t>(0x2a22d0);
                InitOpeningBook(w.readBuffer, n);
                w.titleMode = 9;
                break;
            }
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
                            CScFader_In(0x2a3428);
                    }
                    else
                    {
                        MapJump(Pointer<CSaveData>(w.saveDataPtr)->mapNo, -1);
                        w.titleMode = 14;
                    }
                }
                else
                {
                    w.titleFlag = 0;
                    *Pointer<uint32_t>(0x2a3428) = 0;
                    w.titleMode = 1;
                }
                break;
            }
            case 12:
                InitMenuOption(0, 2, 0);
                w.titleMode = 13;
                break;
            case 13:
                CScFader_In(0x2a3428);
                if (MenuOptionKey())
                {
                    w.titleFlag = 0;
                    *Pointer<uint32_t>(0x2a3428) = 0;
                    w.titleMode = 1;
                }
                break;
            default:
                SndStopAllSe();
                CSound_Stop(0x2a252c, 0);
                CSound_StopVoice(0x2a252c, 0);
                return CCursol_GetSelect(0x1e5df40) + 1;
            }
        }
        TitleDraw();
        CSound_Step(0x2a252c);
        return 0;
    }

    // void TitleDraw(): the title screen drawn: its scenes, the logo, the menu.
    DC_OVERLAY_FUNCTION(title, 0x1dd2c10, "TitleDraw__Fv", void, TitleDraw, ())
    {
        Frame<0x4a0> frame;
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
            Quad quad2 = *Pointer<Quad>(i4);
            i4 += 16;
            i6--;
            *Pointer<Quad>(i5) = quad2;
            i5 += 16;
        } while (turn(i6 > 0));
        *Pointer<Quad>(frame + 0x190) = *Pointer<Quad>(0x1ddbce0);
        int titleMode = w.titleMode;
        if (titleMode && (titleMode != 6 || CCursol_GetSelect(0x1e5df40)) && w.titleMode != 7)
            *Pointer<uint32_t>(frame + 0x19c) = 0x43000000;
        else
            *Pointer<uint32_t>(frame + 0x19c) = Float(CScFader_Get(0x2a3428, 128)).bits;
        MGSetAmbient(frame + 0x190);
        int n = frame + 0x30;
        sceVu0Normalize(n, n);
        int n2 = frame + 0x40;
        sceVu0Normalize(n2, n2);
        int n3 = frame + 0x50;
        sceVu0Normalize(n3, n3);
        sceVu0NormalLightMatrix(frame + 0x60, frame + 0x30, frame + 0x40, frame + 0x50);
        MGSetPLight(frame + 0x60, frame + 0xa0);
        int titleMode2 = w.titleMode;
        if (titleMode2 != 9 && titleMode2 != 14)
        {
            CTextureManager_ReloadTexture(0x1c75870, GetVif1Packet(), 0);
            Float f = asFloat(titleRot().y) + asFloat(*Pointer<uint32_t>(0x2a1894));
            titleRot().y = f.bits;
            if (f > asFloat(*Pointer<uint32_t>(0x2a199c)))
                titleRot().y = (asFloat(titleRot().y) - asFloat(*Pointer<uint32_t>(0x2a19a0))).bits;
            CFrame_SetRotation(w.titleModel, asFloat(titleRot().x), asFloat(titleRot().y), asFloat(titleRot().z));
            MGDraw(w.titleModel);
        }
        int titleMode3 = w.titleMode;
        if (titleMode3 != 9 && titleMode3 != 14)
        {
            CTextureManager_ReloadTexture(0x1c75870, GetVif1Packet(), 1);
            int titleMode4 = w.titleMode;
            if (titleMode4 && (titleMode4 != 6 || CCursol_GetSelect(0x1e5df40)) && w.titleMode != 7)
                *Pointer<uint32_t>(frame + 0x19c) = 0x42c80000;
            else
                *Pointer<uint32_t>(frame + 0x19c) = Float(CScFader_Get(0x2a3428, 100)).bits;
            MGSetAmbient(frame + 0x190);
            CCharacter_Draw(0x1e51be0);
        }
        if (w.titleMode || CScFader_Get(0x2a3428, 128) >= 4)
        {
            MGSetGsTEST(frame + 0x480);
            Member(GsTestFields, alphaFail, frame + 0x481) &= -65;
            Pointer<GsTestFields>(frame + 0x480)->alphaTest &= -2;
            MGSetGsTEST(frame + 0x480);
            setbilinear(1);
            Pointer<IntRect>(frame + 0x210)->x = Float(Float::raw(0x1)).bits;
            Member(IntRect, y, frame + 0x214) = 0;
            Member(IntRect, w, frame + 0x218) = Float(Float::raw(0x27f)).bits;
            Member(IntRect, h, frame + 0x21c) = Float(Float::raw(0x2d)).bits;
            Pointer<IntRect>(frame + 0x200)->x = 0;
            Member(IntRect, y, frame + 0x204) = 0;
            Member(IntRect, w, frame + 0x208) = Float(Float::raw(0x280)).bits;
            Member(IntRect, h, frame + 0x20c) = Float(Float::raw(0x55)).bits;
            int vif1Packet = GetVif1Packet();
            set2DSprite3(vif1Packet, CTextureManager_GetTexture2(0x1c75870, 0x1de0e90, -1), frame + 0x200, frame + 0x210, 112);
            for (int i7 = 1; turn(i7 < 4); i7++)
            {
                Pointer<IntRect>(frame + 0x230)->x = Float(Float::raw(0x1)).bits;
                int n4 = i7 * 7;
                int n5 = n4 * 3;
                Member(IntRect, y, frame + 0x234) = n5 << 1;
                Member(IntRect, w, frame + 0x238) = Float(Float::raw(0x27f)).bits;
                Member(IntRect, h, frame + 0x23c) = Float(Float::raw(0x2d)).bits;
                Pointer<IntRect>(frame + 0x220)->x = 0;
                Member(IntRect, y, frame + 0x224) = (n5 << 2) + 1;
                Member(IntRect, w, frame + 0x228) = Float(Float::raw(0x280)).bits;
                Member(IntRect, h, frame + 0x22c) = Float(Float::raw(0x54)).bits;
                int vif1Packet2 = GetVif1Packet();
                set2DSprite3(vif1Packet2, CTextureManager_GetTexture2(0x1c75870, 0x1de0e90, -1), frame + 0x220, frame + 0x230, 114);
            }
            Pointer<IntRect>(frame + 0x250)->x = Float(Float::raw(0x1)).bits;
            Member(IntRect, y, frame + 0x254) = Float(Float::raw(0xa7)).bits;
            Member(IntRect, w, frame + 0x258) = Float(Float::raw(0x27f)).bits;
            Member(IntRect, h, frame + 0x25c) = Float(Float::raw(0x39)).bits;
            Pointer<IntRect>(frame + 0x240)->x = 0;
            Member(IntRect, y, frame + 0x244) = Float(Float::raw(0x150)).bits;
            Member(IntRect, w, frame + 0x248) = Float(Float::raw(0x280)).bits;
            Member(IntRect, h, frame + 0x24c) = Float(Float::raw(0x69)).bits;
            int vif1Packet3 = GetVif1Packet();
            set2DSprite3(vif1Packet3, CTextureManager_GetTexture2(0x1c75870, 0x1de0e90, -1), frame + 0x240, frame + 0x250, 114);
            Pointer<IntRect>(frame + 0x270)->x = Float(Float::raw(0x1)).bits;
            Member(IntRect, y, frame + 0x274) = Float(Float::raw(0xdc)).bits;
            Member(IntRect, w, frame + 0x278) = Float(Float::raw(0x27f)).bits;
            Member(IntRect, h, frame + 0x27c) = Float(Float::raw(0x3)).bits;
            Pointer<IntRect>(frame + 0x260)->x = 0;
            Member(IntRect, y, frame + 0x264) = Float(Float::raw(0x1b8)).bits;
            Member(IntRect, w, frame + 0x268) = Float(Float::raw(0x280)).bits;
            Member(IntRect, h, frame + 0x26c) = Float(Float::raw(0x8)).bits;
            int vif1Packet4 = GetVif1Packet();
            set2DSprite3(vif1Packet4, CTextureManager_GetTexture2(0x1c75870, 0x1de0e90, -1), frame + 0x260, frame + 0x270, 114);
            MGSetGsTEST(0);
        }
        MGGetFBuffTex(frame + 0x488);
        Pointer<CTexture> texture2(CTextureManager_GetTexture2(0x1c75870, 0x1de0e90, -1));
        Pointer<GsTex0Reg> gsTex0Reg(frame + 0x490);
        gsTex0Reg->value = texture2->tex0;
        *Pointer<uint16_t>(frame + 0x48a) = (*Pointer<uint16_t>(frame + 0x48a) & -1009) | 16;
        Pointer<IntRect>(frame + 0x290)->x = 0;
        Member(IntRect, y, frame + 0x294) = 0;
        Member(IntRect, w, frame + 0x298) = Float(Float::raw(0x2800)).bits;
        Member(IntRect, h, frame + 0x29c) = Float(Float::raw(0xe00)).bits;
        Pointer<IntRect>(frame + 0x280)->x = 0;
        Member(IntRect, y, frame + 0x284) = 0;
        Member(IntRect, w, frame + 0x288) = Float(Float::raw(0x2800)).bits;
        Member(IntRect, h, frame + 0x28c) = Float(Float::raw(0xe00)).bits;
        MGStretchMoveImage(frame + 0x488, frame + 0x280, gsTex0Reg, frame + 0x290);
        MGClearZBuffer(0);
        int titleMode5 = w.titleMode;
        if (titleMode5 == 13)
        {
            CTextureManager_ReloadTexture(0x1c75870, GetVif1Packet(), 2);
            DrawMenuOption();
        }
        else if (titleMode5 == 11)
        {
            CTextureManager_ReloadTexture(0x1c75870, GetVif1Packet(), 2);
            DrawMenuSave(0);
        }
        else if (titleMode5 == 9)
        {
            CTextureManager_ReloadTexture(0x1c75870, GetVif1Packet(), 2);
            OpeningBookDraw();
        }
        else if (titleMode5 == 7 || titleMode5 == 6 || titleMode5 == 5 || titleMode5 == 4 || titleMode5 == 1 || titleMode5 == 3)
        {
            int n6 = frame + 0xe0;
            sceVu0Normalize(n6, n6);
            int n7 = frame + 0xf0;
            sceVu0Normalize(n7, n7);
            int n8 = frame + 0x100;
            sceVu0Normalize(n8, n8);
            sceVu0NormalLightMatrix(frame + 0x110, frame + 0xe0, frame + 0xf0, frame + 0x100);
            MGSetPLight(frame + 0x110, frame + 0x150);
            CLogo_Sparkdraw(0x1e5dee0, asFloat(titleLogo().motionFrame));
            CLogo_Draw(0x1e5dee0);
            Pointer<IntRect>(frame + 0x2b0)->x = 0;
            Member(IntRect, y, frame + 0x2b4) = 0;
            Member(IntRect, w, frame + 0x2b8) = Float(Float::raw(0x120)).bits;
            Member(IntRect, h, frame + 0x2bc) = Float(Float::raw(0xaa)).bits;
            Pointer<IntRect>(frame + 0x2a0)->x = 0;
            Member(IntRect, y, frame + 0x2a4) = Float(Float::raw(0x3e)).bits;
            Member(IntRect, w, frame + 0x2a8) = Float(Float::raw(0x120)).bits;
            Member(IntRect, h, frame + 0x2ac) = Float(Float::raw(0xaa)).bits;
            int vif1Packet5 = GetVif1Packet();
            int texture22 = CTextureManager_GetTexture2(0x1c75870, 0x1de0ea0, -1);
            set2DSprite3(vif1Packet5, texture22, frame + 0x2a0, frame + 0x2b0, CScFader_Get(0x2a3428, w.titleLogoAlpha) & 255);
            Pointer<IntRect>(frame + 0x2d0)->x = Float(Float::raw(0x120)).bits;
            Member(IntRect, y, frame + 0x2d4) = Float(Float::raw(0x32)).bits;
            Member(IntRect, w, frame + 0x2d8) = Float(Float::raw(0x48)).bits;
            Member(IntRect, h, frame + 0x2dc) = Float(Float::raw(0xbe)).bits;
            Pointer<IntRect>(frame + 0x2c0)->x = Float(Float::raw(0x120)).bits;
            Member(IntRect, y, frame + 0x2c4) = Float(Float::raw(0x70)).bits;
            Member(IntRect, w, frame + 0x2c8) = Float(Float::raw(0x48)).bits;
            Member(IntRect, h, frame + 0x2cc) = Float(Float::raw(0xbe)).bits;
            int vif1Packet6 = GetVif1Packet();
            int texture23 = CTextureManager_GetTexture2(0x1c75870, 0x1de0ea0, -1);
            set2DSprite3(vif1Packet6, texture23, frame + 0x2c0, frame + 0x2d0, CScFader_Get(0x2a3428, w.titleLogoAlpha) & 255);
            Pointer<IntRect>(frame + 0x2f0)->x = Float(Float::raw(0x168)).bits;
            Member(IntRect, y, frame + 0x2f4) = Float(Float::raw(0x50)).bits;
            Member(IntRect, w, frame + 0x2f8) = Float(Float::raw(0x19c)).bits;
            Member(IntRect, h, frame + 0x2fc) = Float(Float::raw(0xa0)).bits;
            Pointer<IntRect>(frame + 0x2e0)->x = Float(Float::raw(0x168)).bits;
            Member(IntRect, y, frame + 0x2e4) = Float(Float::raw(0x8e)).bits;
            Member(IntRect, w, frame + 0x2e8) = Float(Float::raw(0x19c)).bits;
            Member(IntRect, h, frame + 0x2ec) = Float(Float::raw(0xa0)).bits;
            int vif1Packet7 = GetVif1Packet();
            int texture24 = CTextureManager_GetTexture2(0x1c75870, 0x1de0ea0, -1);
            set2DSprite3(vif1Packet7, texture24, frame + 0x2e0, frame + 0x2f0, CScFader_Get(0x2a3428, w.titleLogoAlpha) & 255);
            *Pointer<uint32_t>(frame + 0x19c) = Float(CScFader_Get(0x2a3428, 128)).bits;
            MGSetAmbient(frame + 0x190);
            if (CScFader_Get(0x2a3428, 128) == 128)
                CSprite_Draw(0x1e5de70);
            Pointer<IntRect>(frame + 0x310)->x = 0;
            Member(IntRect, y, frame + 0x314) = Float(Float::raw(0x40)).bits;
            Member(IntRect, w, frame + 0x318) = Float(Float::raw(0x200)).bits;
            Member(IntRect, h, frame + 0x31c) = Float(Float::raw(0x40)).bits;
            Pointer<IntRect>(frame + 0x300)->x = Float(Float::raw(0x40)).bits;
            Member(IntRect, y, frame + 0x304) = Float(Float::raw(0x16a)).bits;
            Member(IntRect, w, frame + 0x308) = Float(Float::raw(0x200)).bits;
            Member(IntRect, h, frame + 0x30c) = Float(Float::raw(0x40)).bits;
            int vif1Packet8 = GetVif1Packet();
            int texture25 = CTextureManager_GetTexture2(0x1c75870, 0x1de0ea8, -1);
            set2DSprite3(vif1Packet8, texture25, frame + 0x300, frame + 0x310, CScFader_Get(0x2a3428, w.titleScene) & 255);
            if (w.titleMode == 3)
            {
                Pointer<IntRect>(frame + 0x330)->x = 0;
                Member(IntRect, y, frame + 0x334) = 0;
                Member(IntRect, w, frame + 0x338) = Float(Float::raw(0x200)).bits;
                Member(IntRect, h, frame + 0x33c) = Float(Float::raw(0x40)).bits;
                Pointer<IntRect>(frame + 0x320)->x = Float(Float::raw(0x40)).bits;
                Member(IntRect, y, frame + 0x324) = Float(Float::raw(0x128)).bits;
                Member(IntRect, w, frame + 0x328) = Float(Float::raw(0x200)).bits;
                Member(IntRect, h, frame + 0x32c) = Float(Float::raw(0x40)).bits;
                int vif1Packet9 = GetVif1Packet();
                int texture26 = CTextureManager_GetTexture2(0x1c75870, 0x1de0ea8, -1);
                set2DSprite3(vif1Packet9, texture26, frame + 0x320, frame + 0x330, CScFader_Get(0x2a3428, w.titleSceneB) & 255);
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
                int select = CCursol_GetSelect(0x1e5df40);
                if (select != 2)
                {
                    if (select != 1)
                    {
                        if (!select)
                        {
                            Pointer<IntRect>(frame + 0x350)->x = 0;
                            Member(IntRect, y, frame + 0x354) = 0;
                            Member(IntRect, w, frame + 0x358) = Float(Float::raw(0x100)).bits;
                            Member(IntRect, h, frame + 0x35c) = Float(Float::raw(0x20)).bits;
                            Pointer<IntRect>(frame + 0x340)->x = Float(Float::raw(0xc1)).bits;
                            Member(IntRect, y, frame + 0x344) = Float(Float::raw(0x118)).bits;
                            Member(IntRect, w, frame + 0x348) = Float(Float::raw(0x100)).bits;
                            Member(IntRect, h, frame + 0x34c) = Float(Float::raw(0x20)).bits;
                            int vif1Packet10 = GetVif1Packet();
                            int texture27 = CTextureManager_GetTexture2(0x1c75870, 0x1de0eb0, -1);
                            set2DSprite3(vif1Packet10, texture27, frame + 0x340, frame + 0x350, CScFader_Get(0x2a3428, w.titleSceneE) & 255);
                            Pointer<IntRect>(frame + 0x370)->x = 0;
                            Member(IntRect, y, frame + 0x374) = Float(Float::raw(0x20)).bits;
                            Member(IntRect, w, frame + 0x378) = Float(Float::raw(0x100)).bits;
                            Member(IntRect, h, frame + 0x37c) = Float(Float::raw(0x20)).bits;
                            Pointer<IntRect>(frame + 0x360)->x = Float(Float::raw(0xc1)).bits;
                            Member(IntRect, y, frame + 0x364) = Float(Float::raw(0x138)).bits;
                            Member(IntRect, w, frame + 0x368) = Float(Float::raw(0x100)).bits;
                            Member(IntRect, h, frame + 0x36c) = Float(Float::raw(0x20)).bits;
                            int vif1Packet11 = GetVif1Packet();
                            int texture28 = CTextureManager_GetTexture2(0x1c75870, 0x1de0eb0, -1);
                            set2DSprite3(vif1Packet11, texture28, frame + 0x360, frame + 0x370, CScFader_Get(0x2a3428, 32) & 255);
                            Pointer<IntRect>(frame + 0x390)->x = 0;
                            Member(IntRect, y, frame + 0x394) = Float(Float::raw(0x40)).bits;
                            Member(IntRect, w, frame + 0x398) = Float(Float::raw(0x100)).bits;
                            Member(IntRect, h, frame + 0x39c) = Float(Float::raw(0x20)).bits;
                            Pointer<IntRect>(frame + 0x380)->x = Float(Float::raw(0xc1)).bits;
                            Member(IntRect, y, frame + 0x384) = Float(Float::raw(0x158)).bits;
                            Member(IntRect, w, frame + 0x388) = Float(Float::raw(0x100)).bits;
                            Member(IntRect, h, frame + 0x38c) = Float(Float::raw(0x20)).bits;
                            int vif1Packet12 = GetVif1Packet();
                            int texture29 = CTextureManager_GetTexture2(0x1c75870, 0x1de0eb0, -1);
                            set2DSprite3(vif1Packet12, texture29, frame + 0x380, frame + 0x390, CScFader_Get(0x2a3428, 32) & 255);
                        }
                    }
                    else
                    {
                        Pointer<IntRect>(frame + 0x3b0)->x = 0;
                        Member(IntRect, y, frame + 0x3b4) = 0;
                        Member(IntRect, w, frame + 0x3b8) = Float(Float::raw(0x100)).bits;
                        Member(IntRect, h, frame + 0x3bc) = Float(Float::raw(0x20)).bits;
                        Pointer<IntRect>(frame + 0x3a0)->x = Float(Float::raw(0xc1)).bits;
                        Member(IntRect, y, frame + 0x3a4) = Float(Float::raw(0x118)).bits;
                        Member(IntRect, w, frame + 0x3a8) = Float(Float::raw(0x100)).bits;
                        Member(IntRect, h, frame + 0x3ac) = Float(Float::raw(0x20)).bits;
                        int vif1Packet13 = GetVif1Packet();
                        int texture210 = CTextureManager_GetTexture2(0x1c75870, 0x1de0eb0, -1);
                        set2DSprite3(vif1Packet13, texture210, frame + 0x3a0, frame + 0x3b0, CScFader_Get(0x2a3428, 32) & 255);
                        Pointer<IntRect>(frame + 0x3d0)->x = 0;
                        Member(IntRect, y, frame + 0x3d4) = Float(Float::raw(0x20)).bits;
                        Member(IntRect, w, frame + 0x3d8) = Float(Float::raw(0x100)).bits;
                        Member(IntRect, h, frame + 0x3dc) = Float(Float::raw(0x20)).bits;
                        Pointer<IntRect>(frame + 0x3c0)->x = Float(Float::raw(0xc1)).bits;
                        Member(IntRect, y, frame + 0x3c4) = Float(Float::raw(0x138)).bits;
                        Member(IntRect, w, frame + 0x3c8) = Float(Float::raw(0x100)).bits;
                        Member(IntRect, h, frame + 0x3cc) = Float(Float::raw(0x20)).bits;
                        int vif1Packet14 = GetVif1Packet();
                        int texture211 = CTextureManager_GetTexture2(0x1c75870, 0x1de0eb0, -1);
                        set2DSprite3(vif1Packet14, texture211, frame + 0x3c0, frame + 0x3d0, CScFader_Get(0x2a3428, w.titleSceneE) & 255);
                        Pointer<IntRect>(frame + 0x3f0)->x = 0;
                        Member(IntRect, y, frame + 0x3f4) = Float(Float::raw(0x40)).bits;
                        Member(IntRect, w, frame + 0x3f8) = Float(Float::raw(0x100)).bits;
                        Member(IntRect, h, frame + 0x3fc) = Float(Float::raw(0x20)).bits;
                        Pointer<IntRect>(frame + 0x3e0)->x = Float(Float::raw(0xc1)).bits;
                        Member(IntRect, y, frame + 0x3e4) = Float(Float::raw(0x158)).bits;
                        Member(IntRect, w, frame + 0x3e8) = Float(Float::raw(0x100)).bits;
                        Member(IntRect, h, frame + 0x3ec) = Float(Float::raw(0x20)).bits;
                        int vif1Packet15 = GetVif1Packet();
                        int texture212 = CTextureManager_GetTexture2(0x1c75870, 0x1de0eb0, -1);
                        set2DSprite3(vif1Packet15, texture212, frame + 0x3e0, frame + 0x3f0, CScFader_Get(0x2a3428, 32) & 255);
                    }
                }
                else
                {
                    Pointer<IntRect>(frame + 0x410)->x = 0;
                    Member(IntRect, y, frame + 0x414) = 0;
                    Member(IntRect, w, frame + 0x418) = Float(Float::raw(0x100)).bits;
                    Member(IntRect, h, frame + 0x41c) = Float(Float::raw(0x20)).bits;
                    Pointer<IntRect>(frame + 0x400)->x = Float(Float::raw(0xc1)).bits;
                    Member(IntRect, y, frame + 0x404) = Float(Float::raw(0x118)).bits;
                    Member(IntRect, w, frame + 0x408) = Float(Float::raw(0x100)).bits;
                    Member(IntRect, h, frame + 0x40c) = Float(Float::raw(0x20)).bits;
                    int vif1Packet16 = GetVif1Packet();
                    int texture213 = CTextureManager_GetTexture2(0x1c75870, 0x1de0eb0, -1);
                    set2DSprite3(vif1Packet16, texture213, frame + 0x400, frame + 0x410, CScFader_Get(0x2a3428, 32) & 255);
                    Pointer<IntRect>(frame + 0x430)->x = 0;
                    Member(IntRect, y, frame + 0x434) = Float(Float::raw(0x20)).bits;
                    Member(IntRect, w, frame + 0x438) = Float(Float::raw(0x100)).bits;
                    Member(IntRect, h, frame + 0x43c) = Float(Float::raw(0x20)).bits;
                    Pointer<IntRect>(frame + 0x420)->x = Float(Float::raw(0xc1)).bits;
                    Member(IntRect, y, frame + 0x424) = Float(Float::raw(0x138)).bits;
                    Member(IntRect, w, frame + 0x428) = Float(Float::raw(0x100)).bits;
                    Member(IntRect, h, frame + 0x42c) = Float(Float::raw(0x20)).bits;
                    int vif1Packet17 = GetVif1Packet();
                    int texture214 = CTextureManager_GetTexture2(0x1c75870, 0x1de0eb0, -1);
                    set2DSprite3(vif1Packet17, texture214, frame + 0x420, frame + 0x430, CScFader_Get(0x2a3428, 32) & 255);
                    Pointer<IntRect>(frame + 0x450)->x = 0;
                    Member(IntRect, y, frame + 0x454) = Float(Float::raw(0x40)).bits;
                    Member(IntRect, w, frame + 0x458) = Float(Float::raw(0x100)).bits;
                    Member(IntRect, h, frame + 0x45c) = Float(Float::raw(0x20)).bits;
                    Pointer<IntRect>(frame + 0x440)->x = Float(Float::raw(0xc1)).bits;
                    Member(IntRect, y, frame + 0x444) = Float(Float::raw(0x158)).bits;
                    Member(IntRect, w, frame + 0x448) = Float(Float::raw(0x100)).bits;
                    Member(IntRect, h, frame + 0x44c) = Float(Float::raw(0x20)).bits;
                    int vif1Packet18 = GetVif1Packet();
                    int texture215 = CTextureManager_GetTexture2(0x1c75870, 0x1de0eb0, -1);
                    set2DSprite3(vif1Packet18, texture215, frame + 0x440, frame + 0x450, CScFader_Get(0x2a3428, w.titleSceneE) & 255);
                }
                if (w.titleMode != 7)
                {
                    setbilinear(0);
                    w.cursorVibeCnt++;
                    *Pointer<Quad>(frame + 0x1a0) = *Pointer<Quad>(0x1ddbd00);
                    int pos = CCursol_GetPos(0x1e5df40);
                    int texture216 = CTextureManager_GetTexture2(0x1c75870, 0x1de0eb8, -1);
                    DrawObjectVibe2(225, pos, texture216, frame + 0x1a0, 128, CScFader_Get(0x2a3428, 128));
                    setbilinear(1);
                }
            }
        }
        MGGetFBuffBackTex(frame + 0x498);
        CTexture_construct(frame + 0x1b0);
        Member(CTexture, tex0, frame + 0x1d8) = Pointer<GsTex0Reg>(frame + 0x498)->value;
        Pointer<IntRect>(frame + 0x470)->x = 0;
        Member(IntRect, y, frame + 0x474) = 0;
        Member(IntRect, w, frame + 0x478) = Float(Float::raw(0x280)).bits;
        Member(IntRect, h, frame + 0x47c) = Float(Float::raw(0xe0)).bits;
        Pointer<IntRect>(frame + 0x460)->x = 0;
        Member(IntRect, y, frame + 0x464) = 0;
        Member(IntRect, w, frame + 0x468) = Float(Float::raw(0x280)).bits;
        Member(IntRect, h, frame + 0x46c) = Float(Float::raw(0x1c0)).bits;
        set2DSprite6(0, frame + 0x1b0, frame + 0x460, frame + 0x470, 128, 128, 128, 35);
    }

    // __sinit_title.cpp: the title overlay's statics built (its cameras, scenes and lights: their constructors and
    // destructors registered), the title's mode 0.
    DC_OVERLAY_FUNCTION(title, 0x1de1860, "__sinit_title.cpp", void, __sinit_title_cpp, ())
    {
        game_register_global_object(CCamera_construct(0x1e51620, 4.0f), 0x124770, 0x1e51610);
        game_register_global_object(CCameraFollow_construct(0x1e518f0, 60.0f, 20.0f, 0.0f, 4.0f), 0x124c80, 0x1e518e0);
        CObject_construct2(0x1e51be0, 1.0f);
        titleCloud().vtable = 0x2a12b0;
        CTextureAnime_construct2(0x1e51cbc, 0, 0);
        game_construct_array(0x1e52000, 0x143610, 0, 128, 8);
        game_construct_array(0x1e52400, 0x143610, 0, 128, 8);
        game_construct_array(0x1e528e0, 0x156b60, 0, 48, 2);
        callAt<void>(*Pointer<uint32_t>(titleCloud().vtable + 196), int(0x1e51be0));
        CObject_construct2(0x1e52d90, 1.0f);
        titleLogo().vtable = 0x2a12b0;
        CTextureAnime_construct2(0x1e52e6c, 0, 0);
        game_construct_array(0x1e531b0, 0x143610, 0, 128, 8);
        game_construct_array(0x1e535b0, 0x143610, 0, 128, 8);
        game_construct_array(0x1e53a90, 0x156b60, 0, 48, 2);
        callAt<void>(*Pointer<uint32_t>(titleLogo().vtable + 196), int(0x1e52d90));
        game_construct_array(0x1e53f40, 0x143530, 0, 4528, 9);
        world().titleMode = 0;
        *Pointer<uint32_t>(0x2a3428) = 0;
        CSprite_construct(0x1e5de70);
        CLogo_construct(0x1e5dee0);
        CCursol_construct(0x1e5df40);
    }

    // void CLogo::Move(): the logo fading in by 4 to 128 (titleLogoAlpha), out once past 64.
    DC_OVERLAY_FUNCTION(title, 0x1dd43d0, "Move__5CLogoFv", void, CLogo_Move, (int self))
    {
        World &w = world();
        int titleLogoAlpha = w.titleLogoAlpha;
        if (titleLogoAlpha < 128)
            w.titleLogoAlpha = titleLogoAlpha + 4;
        if (int(w.titleLogoAlpha) < 65)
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
            *Pointer<uint32_t>(self.address + (i << 2)) = 0;
            i++;
        }
    }

    // CLogo::Init(): it calls CFrame::SetPosition.
    DC_OVERLAY_FUNCTION(title, 0x1dd3e40, "Init__5CLogoFv", void, CLogo_Init, (Pointer<CLogo> self))
    {
        for (int i = 0; turn(i < 9); i++)
        {
            int n = self.address + (i << 2);
            *Pointer<uint32_t>(n) = 0;
            *Pointer<uint32_t>(n + 36) = 40;
        }
        self->fadeFrame = 0;
        *Pointer<uint32_t>(self.address + 76) = 0;
        *Pointer<uint32_t>(self.address + 80) = 0;
        *Pointer<uint32_t>(self.address + 84) = *Pointer<uint32_t>(0x2a1900);
        *Pointer<uint32_t>(self.address + 88) = *Pointer<uint32_t>(0x2a18fc);
        CFrame_SetPosition(titleLogo().rootFrame, self.address + 80);
        titleLogo().motionFrame = Float(1.0f).bits;
        int i2 = 0;
        for (;;)
        {
            if (i2 >= 9)
                return;
            loopTurned();
            Member(CCharacter, motionFrame, uint32_t(i2 * 4528 + 0x1e54230)) = Float(1.0f).bits;
            i2++;
        }
    }

    // CLogo::Fade(): a leaf (no calls).
    DC_OVERLAY_FUNCTION(title, 0x1dd3f00, "Fade__5CLogoFv", void, CLogo_Fade, (Pointer<CLogo> self))
    {
        int fadeFrame = self->fadeFrame;
        if (fadeFrame >= 2000)
            return;
        self->fadeFrame = fadeFrame + 1;
        int i = 0;
        for (;;)
        {
            if (i >= 9)
                return;
            loopTurned();
            int n = i << 2;
            if ((n + i) << 1 < int(self->fadeFrame))
            {
                int n2 = self.address + n;
                *Pointer<uint32_t>(n2) += 4;
                if (int(*Pointer<uint32_t>(n2)) >= 129)
                    *Pointer<uint32_t>(n2) = 128;
            }
            i++;
        }
    }

    // CLogo::FadeOut(): a leaf (no calls).
    DC_OVERLAY_FUNCTION(title, 0x1dd3f80, "FadeOut__5CLogoFv", void, CLogo_FadeOut, (int self))
    {
        int i = 0;
        for (;;)
        {
            if (i >= 9)
                return;
            loopTurned();
            int n = self + (i << 2);
            int n2 = *Pointer<uint32_t>(n);
            if (n2 > 0)
                *Pointer<uint32_t>(n) = n2 - 4;
            i++;
        }
    }

    // CLogo::Sparkdraw(float): it calls MGSetAmbient, CCharacter::Draw.
    DC_OVERLAY_FUNCTION(title, 0x1dd3fc0, "Sparkdraw__5CLogoFf", void, CLogo_Sparkdraw, (int self, Float a1))
    {
        Frame<0x30> frame;
        int n = frame + 0x20;
        *Pointer<Quad>(n) = *Pointer<Quad>(0x1ddbd10);
        MGSetAmbient(n);
        if (a1 > 1.0f && a1 < 41.0f)
            CCharacter_Draw(0x1e53f40);
        if (a1 > 10.0f && a1 < 50.0f)
            CCharacter_Draw(0x1e550f0);
        if (a1 > 20.0f && a1 < 60.0f)
            CCharacter_Draw(0x1e562a0);
        if (a1 > 30.0f && a1 < 70.0f)
            CCharacter_Draw(0x1e57450);
        if (a1 > 40.0f && a1 < 80.0f)
            CCharacter_Draw(0x1e58600);
        if (a1 > 50.0f && a1 < 90.0f)
            CCharacter_Draw(0x1e597b0);
        if (a1 > 60.0f && a1 < 100.0f)
            CCharacter_Draw(0x1e5a960);
        if (a1 > 70.0f && a1 < 110.0f)
            CCharacter_Draw(0x1e5bb10);
        if (a1 <= 80.0f)
            return;
        if (a1 >= 105.0f)
            return;
        CCharacter_Draw(0x1e5ccc0);
    }

    // CLogo::Draw(): it calls CFrame::SearchFrame, MGSetAmbient, MGDraw.
    DC_OVERLAY_FUNCTION(title, 0x1dd4290, "Draw__5CLogoFv", void, CLogo_Draw, (int self))
    {
        Frame<0x90> frame;
        *Pointer<Quad>(frame + 0x50) = *Pointer<Quad>(0x1ddbd20);
        int i = 0;
        for (;;)
        {
            if (i >= 9)
                return;
            loopTurned();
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
            int n = i << 2;
            int frame2 = CFrame_SearchFrame(titleLogo().rootFrame, *Pointer<uint32_t>(n + (frame + 0) + 96));
            int n2 = self + n;
            Member(FVector, w, frame + 0x5c) = Float(int(*Pointer<uint32_t>(n2))).bits;
            *Pointer<uint32_t>(n2 + 36) = 40;
            Pointer<FVector>(frame + 0x50)->x = (Float(int(*Pointer<uint32_t>(n2 + 36))) / 2.0f).bits;
            Member(FVector, y, frame + 0x54) = (Float(int(*Pointer<uint32_t>(n2 + 36))) / 4.0f).bits;
            Member(FVector, z, frame + 0x58) = Float(int(*Pointer<uint32_t>(n2 + 36))).bits;
            MGSetAmbient(frame + 0x50);
            MGDraw(frame2);
            i++;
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
                self->heading = *Pointer<uint32_t>(0x2a18f4);
                self->started = 0;
                return;
            }
            loopTurned();
            int n = self.address + (i << 2);
            *Pointer<uint32_t>(n) = 0;
            *Pointer<uint32_t>(n + 48) = 0x43160000;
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
                self->heading = *Pointer<uint32_t>(0x2a18f4);
                self->started = 0;
                return;
            }
            loopTurned();
            int n = self.address + (i << 2);
            *Pointer<uint32_t>(n) = 0;
            *Pointer<uint32_t>(n + 48) = 0x43160000;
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
            int n = self.address + ((10 - i) << 2);
            int n2 = self.address + ((11 - i) << 2);
            *Pointer<uint32_t>(n2) = *Pointer<uint32_t>(n);
            *Pointer<uint32_t>(n2 + 48) = *Pointer<uint32_t>(n + 48);
        }
        Float trailX0 = asFloat(self->trailX0);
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
        Float dptofp2 = dptofp(atan2(fptodp2, fptodp(f2 - asFloat(self->trailY0))));
        Float heading = asFloat(self->heading);
        if (heading > dptofp2)
            self->heading = (heading - asFloat(*Pointer<uint32_t>(0x2a18c0))).bits;
        Float heading2 = asFloat(self->heading);
        if (heading2 < dptofp2)
            self->heading = (heading2 + asFloat(*Pointer<uint32_t>(0x2a18c0))).bits;
        Float dptofp3 = dptofp(dpmul(0x401e000000000000, sin(fptodp(asFloat(self->heading)))));
        self->trailX0 = (asFloat(self->trailX0) + dptofp3).bits;
        Float dptofp4 = dptofp(dpmul(0x401e000000000000, cos(fptodp(asFloat(self->heading)))));
        self->trailY0 = (asFloat(self->trailY0) + dptofp4).bits;
    }

    // CSprite::Draw(): it calls fptosi, GetVif1Packet, CTextureManager::GetTexture, rand, CScFader::Get, set2DSprite.
    DC_OVERLAY_FUNCTION(title, 0x1dd4760, "Draw__7CSpriteFv", void, CSprite_Draw, (Pointer<CSprite> self))
    {
        Frame<0x100> frame;
        if (asFloat(self->trailX0) >= 700.0f)
            return;
        int n = frame + 0xe8;
        int n2 = *Pointer<uint8_t>(0x2a22dc);
        *Pointer<uint32_t>(n) = *Pointer<uint32_t>(0x2a22d8);
        *Pointer<uint8_t>(n + 4) = n2;
        for (int i = 0; turn(i < 5); i++)
        {
            Pointer<IntRect>(frame + 0x70)->x = 0;
            Member(IntRect, y, frame + 0x74) = 0;
            Member(IntRect, w, frame + 0x78) = Float(Float::raw(0x40)).bits;
            Member(IntRect, h, frame + 0x7c) = Float(Float::raw(0x40)).bits;
            int n3 = i << 2;
            int fptosi2 = fptosi(asFloat(*Pointer<uint32_t>(n3 + self.address + 48)) - 16.0f);
            Float f = asFloat(*Pointer<uint32_t>(self.address + n3));
            fptosi(f);
            Pointer<IntRect>(frame + 0x60)->x = fptosi(f);
            Member(IntRect, y, frame + 0x64) = fptosi2;
            Member(IntRect, w, frame + 0x68) = Float(Float::raw(0x40)).bits;
            Member(IntRect, h, frame + 0x6c) = Float(Float::raw(0x40)).bits;
            int vif1Packet = GetVif1Packet();
            int texture2 = CTextureManager_GetTexture2(0x1c75870, 0x1de0f08, -1);
            int rand2 = rand();
            set2DSprite3(vif1Packet, texture2, frame + 0x60, frame + 0x70, CScFader_Get(0x2a3428, rand2 % *Pointer<uint8_t>(i + (frame + 0) + 232)) & 255);
        }
        Pointer<IntRect>(frame + 0x90)->x = 0;
        Member(IntRect, y, frame + 0x94) = 0;
        Member(IntRect, w, frame + 0x98) = Float(Float::raw(0x20)).bits;
        Member(IntRect, h, frame + 0x9c) = Float(Float::raw(0x20)).bits;
        int rand3 = rand();
        int i2 = rand3 & 15;
        if (rand3 < 0 && i2)
            i2 -= 16;
        int fptosi3 = fptosi(asFloat(self->trailY0) + Float(i2));
        int rand4 = rand();
        int i3 = rand4 & 7;
        if (rand4 < 0 && i3)
            i3 -= 8;
        Pointer<IntRect>(frame + 0x80)->x = fptosi(8.0f + (asFloat(self->trailX0) - Float(i3)));
        Member(IntRect, y, frame + 0x84) = fptosi3;
        Member(IntRect, w, frame + 0x88) = Float(Float::raw(0x10)).bits;
        Member(IntRect, h, frame + 0x8c) = Float(Float::raw(0x10)).bits;
        int vif1Packet2 = GetVif1Packet();
        int texture22 = CTextureManager_GetTexture2(0x1c75870, 0x1de0f10, -1);
        int rand5 = rand();
        int i4 = rand5 & 127;
        if (rand5 < 0 && i4)
            i4 -= 128;
        set2DSprite3(vif1Packet2, texture22, frame + 0x80, frame + 0x90, CScFader_Get(0x2a3428, i4) & 255);
        Pointer<IntRect>(frame + 0xb0)->x = 0;
        Member(IntRect, y, frame + 0xb4) = 0;
        Member(IntRect, w, frame + 0xb8) = Float(Float::raw(0x20)).bits;
        Member(IntRect, h, frame + 0xbc) = Float(Float::raw(0x20)).bits;
        int rand6 = rand();
        int fptosi4 = fptosi(asFloat(self->trailY0) + Float(rand6 % 24) - 6.0f);
        int rand7 = rand();
        int i5 = rand7 & 15;
        if (rand7 < 0 && i5)
            i5 -= 16;
        Pointer<IntRect>(frame + 0xa0)->x = fptosi(8.0f + (asFloat(self->trailX0) - Float(i5)));
        Member(IntRect, y, frame + 0xa4) = fptosi4;
        Member(IntRect, w, frame + 0xa8) = Float(Float::raw(0x10)).bits;
        Member(IntRect, h, frame + 0xac) = Float(Float::raw(0x10)).bits;
        int vif1Packet3 = GetVif1Packet();
        int texture23 = CTextureManager_GetTexture2(0x1c75870, 0x1de0f10, -1);
        int rand8 = rand();
        int i6 = rand8 & 127;
        if (rand8 < 0 && i6)
            i6 -= 128;
        set2DSprite3(vif1Packet3, texture23, frame + 0xa0, frame + 0xb0, CScFader_Get(0x2a3428, i6) & 255);
        int n4 = frame + 0xf0;
        int faderNo8To9 = int16_t(titleSpriteFaders().faderNo8To9);
        int faderNo10 = titleSpriteFaders().faderNo10;
        *Pointer<uint64_t>(n4) = *Pointer<uint64_t>(0x1ddbd58);
        *Pointer<uint16_t>(n4 + 8) = faderNo8To9;
        *Pointer<uint8_t>(n4 + 10) = faderNo10;
        int i7 = 1;
        for (;;)
        {
            if (i7 >= 12)
                return;
            loopTurned();
            Pointer<IntRect>(frame + 0xd0)->x = 0;
            Member(IntRect, y, frame + 0xd4) = 0;
            Member(IntRect, w, frame + 0xd8) = Float(Float::raw(0x20)).bits;
            Member(IntRect, h, frame + 0xdc) = Float(Float::raw(0x20)).bits;
            int rand9 = rand();
            int i8 = rand9 & 15;
            if (rand9 < 0 && i8)
                i8 -= 16;
            int n5 = i7 << 2;
            int fptosi5 = fptosi(4.0f + (asFloat(*Pointer<uint32_t>(n5 + self.address + 48)) + Float(i8)));
            int rand10 = rand();
            int i9 = rand10 & 7;
            if (rand10 < 0 && i9)
                i9 -= 8;
            Pointer<IntRect>(frame + 0xc0)->x = fptosi(8.0f + (asFloat(*Pointer<uint32_t>(self.address + n5)) - Float(i9)));
            Member(IntRect, y, frame + 0xc4) = fptosi5;
            Member(IntRect, w, frame + 0xc8) = Float(Float::raw(0x8)).bits;
            Member(IntRect, h, frame + 0xcc) = Float(Float::raw(0x8)).bits;
            int vif1Packet4 = GetVif1Packet();
            int texture24 = CTextureManager_GetTexture2(0x1c75870, 0x1de0f10, -1);
            set2DSprite3(vif1Packet4, texture24, frame + 0xc0, frame + 0xd0, CScFader_Get(0x2a3428, *Pointer<uint8_t>(i7 + (frame + 0) + 240)) & 255);
            i7++;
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
        self->posY = Float(288.0f).bits;
        self->targetY = Float(288.0f).bits;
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
        self->posY = Float(288.0f).bits;
        self->targetY = Float(288.0f).bits;
        self->rowLevel4 = 0;
        self->rowLevel3 = 0;
        self->rowLevel2 = 0;
        self->rowLevel1 = 0;
        self->rowLevel0 = 0;
    }

    // CCursol::Move(): a leaf (no calls).
    DC_OVERLAY_FUNCTION(title, 0x1dd4d20, "Move__7CCursolFv", int, CCursol_Move, (Pointer<CCursol> self))
    {
        Float targetY = asFloat(self->targetY);
        Float posY = asFloat(self->posY);
        if (targetY > posY)
        {
            self->posY = (posY + (targetY - posY) / 4.0f).bits;
            Float targetY2 = asFloat(self->targetY);
            if (targetY2 - asFloat(self->posY) < 1.0f)
            {
                self->posY = targetY2.bits;
                self->arrived = 1;
            }
            else
                self->arrived = 0;
        }
        Float targetY3 = asFloat(self->targetY);
        Float posY2 = asFloat(self->posY);
        if (targetY3 < posY2)
        {
            self->posY = (posY2 - (posY2 - targetY3) / 4.0f).bits;
            Float targetY4 = asFloat(self->targetY);
            if (asFloat(self->posY) - targetY4 < 1.0f)
            {
                self->posY = targetY4.bits;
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
            int rowLevel02 = self->rowLevel0;
            if (rowLevel02 > 0)
                self->rowLevel0 = rowLevel02 - 8;
            int rowLevel12 = self->rowLevel1;
            if (rowLevel12 > 0)
                self->rowLevel1 = rowLevel12 - 8;
            int rowLevel22 = self->rowLevel2;
            if (rowLevel22 > 0)
                self->rowLevel2 = rowLevel22 - 8;
            int rowLevel32 = self->rowLevel3;
            if (rowLevel32 < 127)
                self->rowLevel3 = rowLevel32 + 8;
            int rowLevel42 = self->rowLevel4;
            if (rowLevel42 > 0)
                self->rowLevel4 = rowLevel42 - 8;
        }
        else if (selected != 2)
        {
            if (selected != 1)
            {
                if (!selected)
                {
                    int rowLevel03 = self->rowLevel0;
                    if (rowLevel03 < 127)
                        self->rowLevel0 = rowLevel03 + 8;
                    int rowLevel13 = self->rowLevel1;
                    if (rowLevel13 > 0)
                        self->rowLevel1 = rowLevel13 - 8;
                    int rowLevel23 = self->rowLevel2;
                    if (rowLevel23 > 0)
                        self->rowLevel2 = rowLevel23 - 8;
                    int rowLevel33 = self->rowLevel3;
                    if (rowLevel33 > 0)
                        self->rowLevel3 = rowLevel33 - 8;
                    int rowLevel43 = self->rowLevel4;
                    if (rowLevel43 > 0)
                        self->rowLevel4 = rowLevel43 - 8;
                }
            }
            else
            {
                int rowLevel04 = self->rowLevel0;
                if (rowLevel04 > 0)
                    self->rowLevel0 = rowLevel04 - 8;
                int rowLevel14 = self->rowLevel1;
                if (rowLevel14 < 127)
                    self->rowLevel1 = rowLevel14 + 8;
                int rowLevel24 = self->rowLevel2;
                if (rowLevel24 > 0)
                    self->rowLevel2 = rowLevel24 - 8;
                int rowLevel34 = self->rowLevel3;
                if (rowLevel34 > 0)
                    self->rowLevel3 = rowLevel34 - 8;
                int rowLevel44 = self->rowLevel4;
                if (rowLevel44 > 0)
                    self->rowLevel4 = rowLevel44 - 8;
            }
        }
        else
        {
            int rowLevel05 = self->rowLevel0;
            if (rowLevel05 > 0)
                self->rowLevel0 = rowLevel05 - 8;
            int rowLevel15 = self->rowLevel1;
            if (rowLevel15 > 0)
                self->rowLevel1 = rowLevel15 - 8;
            int rowLevel25 = self->rowLevel2;
            if (rowLevel25 < 127)
                self->rowLevel2 = rowLevel25 + 8;
            int rowLevel35 = self->rowLevel3;
            if (rowLevel35 > 0)
                self->rowLevel3 = rowLevel35 - 8;
            int rowLevel45 = self->rowLevel4;
            if (rowLevel45 > 0)
                self->rowLevel4 = rowLevel45 - 8;
        }
        if (asFloat(self->targetY) == asFloat(self->posY))
            return 1;
        return 0;
    }

    // CCursol::Set(float): a leaf (no calls).
    DC_OVERLAY_FUNCTION(title, 0x1dd50b0, "Set__7CCursolFf", void, CCursol_Set, (Pointer<CCursol> self, Float a1))
    {
        self->targetY = a1.bits;
    }

    // CCursol::GetSelect(): a leaf (no calls).
    DC_OVERLAY_FUNCTION(title, 0x1dd50c0, "GetSelect__7CCursolFv", int, CCursol_GetSelect, (Pointer<CCursol> self))
    {
        return self->selected;
    }

    // CCursol::GetPos(): it calls fptosi.
    DC_OVERLAY_FUNCTION(title, 0x1dd50d0, "GetPos__7CCursolFv", int, CCursol_GetPos, (Pointer<CCursol> self))
    {
        return fptosi(asFloat(self->posY));
    }

    // CScFader::In(): a leaf (no calls).
    DC_OVERLAY_FUNCTION(title, 0x1dd5100, "In__8CScFaderFv", int, CScFader_In, (Pointer<CScFader> self))
    {
        int level = self->level;
        if (level >= 128)
            return 1;
        self->level = level + 2;
        if (int(self->level) >= 129)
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
        if (int(self->level) >= 129)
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
        if (int(self->level) < -4)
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
        int seNo = CSound_GetSeNo(0x2a252c, a1, a2);
        int seInfTbl2 = CSound_GetSeInfTbl(0x2a252c);
        int fptosi2 = fptosi(Float(int16_t(*Pointer<uint16_t>((seNo << 2) + seInfTbl2 + 2))) * a3);
        if (fptosi2 < 0)
            fptosi2 = 0;
        if (fptosi2 >= 128)
            fptosi2 = 127;
        CSound_SE_Play4(0x2a252c, a0, a1, a2, 64, 127, fptosi2, 0);
    }
}
