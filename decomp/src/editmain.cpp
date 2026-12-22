// The town editor's frame (MainEditMode): the map's lights (the debug light's when on, else from the time of day), the
// water, the wind from the left stick turned by the camera's angle, the four villagers' steps, the map's object
// animations (those whose map flag is on), the clock (the day counting on or off by a key, an hour on or back by keys,
// the next whole hour by a key, a stopped clock for an indoor map), a new part of the day's banner (or, on the first
// four maps, the day stopped), the music and ambient sound by the time, each frame one of 24 houses' four frames with
// their "win1"/"win2" windows lit or dark by the night, and two of the map's timed parts each frame shown or hidden by
// the hour. Its three function statics and their guards left guest RAM for the native world (world.h: editModeDayOn,
// editModeWindow, editModeTimed). The town editor's textures and models (LoadTexture). The day's banner
// (EdStartDrawDay, EdInitDrawDay, DrawDay): its timer and shown flag left guest RAM (world.h: edDayTimer, edDayShown).
// The cursor (MoveEditCursor): its two function statics and their guards left guest RAM (world.h: editCursorZoom,
// editCursorStatic).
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
        constexpr uint32_t kPad = 0x1cbc540, kWind = 0x1d1b520, kGetNowTime = 0x157bd0, kSetNowTime = 0x157bc0,
                           kAddNowTime = 0x157be0, kEdGetTime = 0x187e60, kCos = 0x11d6b0, kSin = 0x11d8a0,
                           kDown2 = 0x12b8b0, kOn2 = 0x12b840, kFrameOnOff = 0x17dd40;
    }

    // void MainEditMode(): sp + 0x60 the map's wind vector, sp + 0x70 the wind's direction, sp + 0x80 / + 0x90 the
    // frame names; s0 the clock unchanged (then the loops' counter), s1 the hour, s2 an hour key pressed.
    DC_FUNCTION(0x17dea0, "MainEditMode__Fv", void, MainEditMode, ())
    {
        Frame<0xa0> frame;
        World &w = world();
        if (!edEventInfo().lightChanged)
            EdSetLightParam(w.editNowTime, w.edDrawSwitches[3], w.editMapList, w.edSky5Frame);
        else
        {
            MGSetPLight(AddressOf(g_EdEventInfo, gap324[12]), AddressOf(g_EdEventInfo, gap324[76]));
            MGSetAmbient(AddressOf(g_EdEventInfo, ambientR));
        }
        CEditGround_StepWater(w.editGround);
        sceVu0CopyVector(frame + 0x60, int(AddressOf(w.editMapList, wind).address));
        if (edEventInfo().windW > 0.0f)
            sceVu0CopyVector(frame + 0x60, 0x1d3d400);
        Float lXf2 = CGamePad_GetLXf2(GamePad);
        Float lYf2 = CGamePad_GetLYf2(GamePad);
        Float angle2 = CCameraFollow_GetAngle(MainCamera);
        Float f2 = lXf2 * cosf(angle2);
        Float f3 = f2 + lYf2 * sinf(angle2);
        *Pointer<uint32_t>(frame + 0x70) = (asFloat(*Pointer<uint32_t>(frame + 0x60)) + f3).bits;
        Float f4 = lYf2 * cosf(angle2);
        Float f5 = f4 - lXf2 * sinf(angle2);
        *Pointer<uint32_t>(frame + 0x78) = (asFloat(*Pointer<uint32_t>(frame + 0x68)) + f5).bits;
        *Pointer<uint32_t>(frame + 0x74) = *Pointer<uint32_t>(frame + 0x64);
        *Pointer<uint32_t>(frame + 0x7c) = 0;
        CWind_SetDir(EdWind, frame + 0x70);
        CWind_SetVelocity(EdWind, asFloat(*Pointer<uint32_t>(frame + 0x6c)));
        CWind_Step(EdWind);
        w.edChara->chara.clothWind = kWind;
        for (int i = 0; turn(i < 4); i++)
        {
            int n = w.edVillagers + i * 4528;
            callAt<void>(*Pointer<uint32_t>(*Pointer<uint32_t>(n + 160) + 8), n);
        }
        int i = 0;
        for (;;)
        {
            Pointer<EditMapInfo> editMapList = w.editMapList;
            if (i >= editMapList->objAnimeCount)
                break;
            loopTurned();
            int word88 = editMapList->objAnimes[i].word88;
            if (word88 <= 0 || !EdGetMapFlag(word88))
                ObjAnimePlay(AddressOf(editMapList, objAnimes[i]));
            i++;
        }
        Float nowTime = CSaveData_GetNowTime(w.saveDataPtr);
        int n = 1;
        int edGetTime = EdGetTime(w.editNowTime);
        Float nowTime2 = CSaveData_GetNowTime(w.saveDataPtr);
        Float editNowTime = w.editNowTime;
        if (editNowTime != nowTime2)
            n = 0;
        CSaveData_SetNowTime(w.saveDataPtr, editNowTime);
        if (!w.editModeDayOnStarted)
        {
            w.editModeDayOn = 1;
            w.editModeDayOnStarted = 1;
        }
        Float f6 = 0.0011133334f;
        Pointer<CSaveData> configData(CSaveData_GetConfigData(w.saveDataPtr));
        if (!configData->daySpeed)
            f6 /= 2.0f;
        if (w.edStopDay)
            f6 = 0.0f;
        if (w.editModeDayOn && w.gameMode == 1)
            CSaveData_AddNowTime(w.saveDataPtr, f6);
        if (CGamePad_Down2(GamePad, 16384))
            w.editModeDayOn = !w.editModeDayOn;
        if (w.editNowTime >= 12.0f)
            w.editNowTime = 0.0f;
        if (CGamePad_On2(GamePad, 8192))
            CSaveData_AddNowTime(w.saveDataPtr, 0.021f);
        if (CGamePad_On2(GamePad, 32768))
            CSaveData_AddNowTime(w.saveDataPtr, -0.02f);
        int n2 = 0;
        if (CGamePad_Down2(GamePad, 4096))
        {
            Float f7 = 1.0f + Float(fptosi(w.editNowTime));
            w.editNowTime = f7;
            if (f7 >= 12.0f)
                w.editNowTime = 0.0f;
            n2 = 1;
            CSaveData_SetNowTime(w.saveDataPtr, w.editNowTime);
        }
        w.editNowTime = CSaveData_GetNowTime(w.saveDataPtr);
        if (w.editMapList->timeStop)
        {
            w.editNowTime = 0.0f;
            CSaveData_SetNowTime(w.saveDataPtr, nowTime);
        }
        int edGetTime2 = EdGetTime(w.editNowTime);
        if (n && w.editModeDayOn && edGetTime != edGetTime2 && !n2)
        {
            if (w.mapNo < 4)
                w.edStopDay = 1;
            else
                EdStartDrawDay();
        }
        if (w.gameMode == 1)
        {
            CMenuItemStep_LoopStep(ItemVolumeStep, 60);
            if (w.soundOffCount <= 0)
            {
                if (!w.editMapList->timeStop)
                    EdSetBgmVol(w.editNowTime);
                else
                    SndBgmPlay(0);
                PlayAmbient(w.editNowTime);
            }
        }
        int n3 = uint32_t(EdGetTime(w.editNowTime) ^ 2) < 1;
        if (!w.editModeWindowStarted)
        {
            w.editModeWindow = 0;
            w.editModeWindowStarted = 1;
        }
        int n4 = 1;
        int n5 = 2;
        if (n3)
        {
            n4 = 2;
            n5 = 1;
        }
        int n6 = *Pointer<int16_t>(0x269468);
        *Pointer<uint64_t>(frame + 0x80) = *Pointer<uint64_t>(0x269460 /* "win1" */);
        *Pointer<uint16_t>(frame + 0x80 + 8) = n6;
        int n7 = *Pointer<int16_t>(0x269478);
        *Pointer<uint64_t>(frame + 0x90) = *Pointer<uint64_t>(0x269470 /* "win2" */);
        *Pointer<uint16_t>(frame + 0x90 + 8) = n7;
        for (int i2 = 0; turn(i2 < 4); i2++)
        {
            int n8 = w.edBuildParts->frames[i2 + w.editModeWindow * 168].address;
            FrameOnOff(n8, frame + 0x80, n4);
            FrameOnOff(n8, frame + 0x90, n5);
        }
        w.editModeWindow++;
        if (w.editModeWindow >= 24)
            w.editModeWindow = 0;
        if (!w.editModeTimedStarted)
        {
            w.editModeTimed = 0;
            w.editModeTimedStarted = 1;
        }
        int n8 = int(AddressOf(w.editMapList, objTimers[0]).address);
        int i2 = 0;
        while (turn(i2 < 2))
        {
            if (w.editModeTimed >= w.editMapList->objTimerCount)
                w.editModeTimed = 0;
            int n9 = n8 + (w.editModeTimed << 5);
            if (*Pointer<uint8_t>(n9))
            {
                int n10 = 1;
                Float editNowTime2 = w.editNowTime;
                Float f7 = asFloat(*Pointer<uint32_t>(n9 + 24));
                Float f8 = asFloat(*Pointer<uint32_t>(n9 + 28));
                if (!EdCheckTime(editNowTime2, f7, f8))
                    n10 = 2;
                int n11 = *Pointer<uint32_t>(n9 + 16);
                if (n11)
                    callAt<void>(*Pointer<uint32_t>(*Pointer<uint32_t>(n11 + 160) + 144), n11, n9, n10, Float(editNowTime2), Float(f7), Float(f8));
                else
                {
                    int n12 = *Pointer<uint32_t>(n9 + 20);
                    if (n12)
                    {
                        Pointer<CFrame> frame2(CFrame_SearchFrame(n12, n9));
                        if (frame2)
                            frame2->attr.drawFlags = n10;
                    }
                }
            }
            i2++;
            w.editModeTimed++;
        }
    }

    // void LoadTexture(): the town editor's textures and models, put after the edit allocator's (0x1D3A050) used part:
    // CTextureManager::Initialize (0x3FE0 entries) and SetBuffer (320000 bytes there); the message window's pack
    // (meswin/mes_tex.pak: gaiji, fuki256, syst04 into 0x2694E0's 3 entries), the system pack (gedit/system/
    // esys_%d.pak by the language, gp - 0x7968, when not 0: its e01t02 and cursor images entered), the 24 entries at
    // 0x269580 (system, pause, s_eff, whatsday, ankfont); the five models (cursor01, cursor02 at 2.5, bic: attribute
    // 0x200, world.h: edNameMarkModel, edArrowModel, edPointCursorModel; ibox_0 at edIbox0Model and ibox_1
    // (edIbox1Model), attribute 0x44 when loaded) from the edit models' allocator (0x1D3A080); "s_ef01" (0x1D35768, its
    // rect 32 x 32, two words 1); the map's img.pak (GetEditDataDir): "stayframe" (world.h: stayFrameTexture), its
    // images by the map's list (gp - 0x6FA0's names at + 0x9E0, 72 apart) and its texture animations (texanime.cfg, 64
    // slots at 0x1D35E50) - or, without the pack, the list's images from the load buffer and no animations. The
    // textures' used part (0x1C7A6A8..) taken from the edit allocator (aligned to 64). 0.
    DC_FUNCTION(0x180c00, "LoadTexture__Fv", void, LoadTexture, ())
    {
        Frame<0x860> frame;
        Pointer<EditLoadTextureFrame> editLoadTextureFrame(frame + 0x0);
        World &w = world();
        static constexpr int kMes0[] = {0x29ae78, 0x29ae88, 0x29ae98};
        static constexpr int kMes1[] = {132, 144, 156};
        static constexpr int kSys0[] = {0x29aef0, 0x29af00, 0x29ae08, 0x29ae18, 0x29af10};
        static constexpr int kSys1[] = {0x130, 0x13c, 0x148, 0x154, 0x160};
        uint32_t n = 0;
        // GetPackFile(the load buffer, name, 0).
        // CTextureManager::GetTexture(the textures, name, -1).
        int n2 = dataBuffer().base + (dataBuffer().used << 4);
        CTextureManager_Initialize(TexManager, 16352);
        CTextureManager_SetBuffer(TexManager, n2, 320000);
        int i = 0x2694e0;
        int i2 = frame + 0x60;
        int i3 = 3;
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
        LoadFile(0x29ae60 /* "meswin/mes_tex.pak" */, w.readBuffer, 0);
        wait_now_loading_vsync();
        do
        {
            *Pointer<uint32_t>(editLoadTextureFrame.address + kMes1[int(n)]) = GetPackFile2(w.readBuffer, kMes0[int(n)], 0);
            n++;
        } while (n < 3);
        CTextureManager_LoadTextureBlock2(TexManager, -1, frame + 0x60);
        int i4 = 0x269540 /* "gedit/system/esys.pak" */;
        int i5 = frame + 0xc0;
        int i6 = 4;
        do
        {
            Quad quad = *Pointer<Quad>(i4);
            i4 += 16;
            i6--;
            *Pointer<Quad>(i5) = quad;
            i5 += 16;
        } while (turn(i6 > 0));
        int languageCode = w.languageCode;
        if (languageCode > 0)
            sprintf(int(frame + 0xc0), int(0x29aeb0 /* "gedit/system/esys_%d.pak" */), languageCode);
        LoadFile(frame + 0xc0, w.readBuffer, 0);
        wait_now_loading_vsync();
        CTextureManager_EnterIMGFile(TexManager, GetPackFile2(w.readBuffer, 0x29aed0 /* "e01t02.img" */, 0), -1, 0, 0);
        CTextureManager_EnterIMGFile(TexManager, GetPackFile2(w.readBuffer, 0x29aee0 /* "cursor.img" */, 0), -1, 0, 0);
        int i7 = 0x269580;
        int i8 = frame + 0x100;
        int i9 = 24;
        do
        {
            Quad quad = *Pointer<Quad>(i7);
            Quad quad2 = *Pointer<Quad>(i7 + 16);
            i7 += 32;
            i9--;
            *Pointer<Quad>(i8) = quad;
            *Pointer<Quad>(i8 + 16) = quad2;
            i8 += 32;
        } while (turn(i9 > 0));
        uint32_t n3 = 0;
        do
        {
            *Pointer<uint32_t>(editLoadTextureFrame.address + kSys1[int(n3)]) = GetPackFile2(w.readBuffer, kSys0[int(n3)], 0);
            n3++;
        } while (n3 < 5);
        CTextureManager_LoadTextureBlock2(TexManager, -1, frame + 0x100);
        wait_now_loading_vsync();
        CFrameAttr_construct(frame + 0x400);
        *Pointer<uint8_t>(frame + 0x414) = 1;
        w.edNameMarkModel = LoadMDSFile2(GetPackFile2(w.readBuffer, 0x29af20 /* "cursor01.mds" */, 0), EtcDataBuffer, 0, 0, 0);
        CFrame_SetAttr(w.edNameMarkModel, frame + 0x400, 1, 512);
        w.edArrowModel = LoadMDSFile2(GetPackFile2(w.readBuffer, 0x29af30 /* "cursor02.mds" */, 0), EtcDataBuffer, 0, 0, 0);
        CFrame_SetAttr(w.edArrowModel, frame + 0x400, 1, 512);
        CFrame_SetScale2(w.edArrowModel, 2.5f, 2.5f, 2.5f);
        w.edPointCursorModel = Pointer<CFrame>(LoadMDSFile2(GetPackFile2(w.readBuffer, 0x29af40 /* "bic.mds" */, 0), EtcDataBuffer, 0, 0, 0));
        CFrame_SetAttr(w.edPointCursorModel, frame + 0x400, 1, 512);
        w.edIbox0Model = LoadMDSFile2(GetPackFile2(w.readBuffer, 0x29af48 /* "ibox_0.mds" */, 0), EtcDataBuffer, 0, 0, 0);
        w.edIbox1Model = LoadMDSFile2(GetPackFile2(w.readBuffer, 0x29af58 /* "ibox_1.mds" */, 0), EtcDataBuffer, 0, 0, 0);
        CFrameAttr_construct(frame + 0x460);
        *Pointer<uint8_t>(frame + 0x468) = 0;
        *Pointer<uint8_t>(frame + 0x46c) = 1;
        int edIbox0Model = w.edIbox0Model;
        if (edIbox0Model)
            CFrame_SetAttr(edIbox0Model, frame + 0x460, 1, 68);
        int edIbox1Model = w.edIbox1Model;
        if (edIbox1Model)
            CFrame_SetAttr(edIbox1Model, frame + 0x460, 1, 68);
        systemEffect().texture = CTextureManager_GetTexture2(TexManager, 0x29af68 /* "s_ef01" */, -1);
        *Pointer<uint32_t>(frame + 0x840) = 0;
        *Pointer<uint32_t>(frame + 0x844) = 0;
        *Pointer<uint32_t>(frame + 0x848) = 32;
        *Pointer<uint32_t>(frame + 0x84c) = 32;
        *Pointer<Quad>(0x1d35770) = *Pointer<Quad>(frame + 0x840);
        systemEffect().alphaBlend = 1;
        systemEffect().zMask = 1;
        GetEditDataDir(frame + 0x4c0);
        strcat(frame + 0x4c0, 0x29af70 /* "img.pak" */);
        int n4 = edNPCBuffer().base + (edNPCBuffer().used << 4);
        LoadFileMenuData(0x29af78 /* "stayframe.img" */, n4);
        wait_now_loading_vsync();
        CTextureManager_EnterFixTextureZ(TexManager, n4);
        w.stayFrameTexture = CTextureManager_GetTexture2(TexManager, 0x29af88 /* "stayframe" */, -1);
        if (!LoadFile2(frame + 0x4c0, n4, 0, 0))
        {
            CTextureAnime_Initialize(TexAnime, 0, 0);
            int i10 = 0;
            int i11 = 0;
            Pointer<EditMapInfo> editMapList;
            for (;;)
            {
                editMapList = w.editMapList;
                if (!*Pointer<int8_t>(int(AddressOf(editMapList, images[i11]).address)))
                    break;
                loopTurned();
                editLoadTextureFrame->bufferImages[i10].name = int(AddressOf(editMapList, images[i11]).address);
                editLoadTextureFrame->bufferImages[i10].slot = editMapList->images[i11].value40;
                editLoadTextureFrame->bufferImages[i10].value = editMapList->images[i11].value44;
                i11++;
                i10++;
            }
            editLoadTextureFrame->bufferImages[i10].name = int(AddressOf(editMapList, images[i11]).address);
            editLoadTextureFrame->bufferImages[i10].slot = editMapList->images[i11].value40;
            editLoadTextureFrame->bufferImages[i10].value = editMapList->images[i11].value44;
            CTextureManager_LoadTextureBlock3(TexManager, -1, frame + 0x540, w.readBuffer);
        }
        else
        {
            wait_now_loading_vsync();
            int i10 = 0;
            int i11 = 0;
            for (;;)
            {
                int editMapList = w.editMapList.address;
                if (!*Pointer<int8_t>(i11 * 72 + editMapList + 2528))
                    break;
                loopTurned();
                editLoadTextureFrame->packImages[i10].name = GetPackFile2(n4, editMapList + i11 * 72 + 2528, 0);
                Pointer<EditMapInfo> editMapInfo(i11 * 72 + w.editMapList.address);
                editLoadTextureFrame->packImages[i10].slot = editMapInfo->images[0].value40;
                editLoadTextureFrame->packImages[i10].value = editMapInfo->images[0].value44;
                i10++;
                i11++;
            }
            editLoadTextureFrame->packImages[i10].name = 0;
            editLoadTextureFrame->packImages[i10].slot = 0;
            editLoadTextureFrame->packImages[i10].value = 0;
            CTextureManager_LoadTextureBlock2(TexManager, -1, frame + 0x100);
            CTextureAnime_Initialize(TexAnime, TexAnimeData, 64);
            int packFile2 = GetPackFile2(n4, 0x29af98 /* "texanime.cfg" */, frame + 0x85c);
            if (packFile2)
            {
                for (int i12 = 0; turn(i12 < 64); i12++)
                    CTexAnimeData_Initialize(TexAnimeData + i12 * 88);
                CTextureAnime_LoadCFGFile(TexAnime, packFile2, *Pointer<uint32_t>(frame + 0x85c));
            }
        }
        texManager().bufSize = texManager().bufUsed;
        CDataAlloc2_1_Alloc(DataBuffer_2, ((int(texManager().bufBase + (texManager().bufSize << 4) - n2)) >> 4) + 16);
        CDataAlloc2_1_Align64(DataBuffer_2);
    }
    DC_WAITS(0x180c00);

    // void EdStartDrawDay(): the day's banner shown (world.h: edDayShown) for 5 seconds (edDayTimer).
    DC_FUNCTION(0x17d010, "EdStartDrawDay__Fv", void, EdStartDrawDay, ())
    {
        World &w = world();
        w.edDayTimer = 5.0f;
        w.edDayShown = 1;
    }

    // void EdInitDrawDay(): the day's banner hidden.
    DC_FUNCTION(0x17d030, "EdInitDrawDay__Fv", void, EdInitDrawDay, ())
    {
        World &w = world();
        w.edDayTimer = 0.0f;
        w.edDayShown = 0;
    }

    // void DrawDay(): the town's day banner ("whatsday"): while shown, its timer run down by the frame's 0.02 (gp -
    // 0x7CD0) to 0, faded in over its first second and out over its last (alpha 128). The day (CSaveData::GetDay + 1,
    // up to four digits, its digits at sp + 0xA0..0xAC) and the time of day (EdGetTime + 1, 0 past 3) picked from
    // the texture's strips (the sprite rects built at sp + 0xB0..0x1AC): by the language (gp - 0x7968) "DAY n" or
    // its Japanese order round the digits on the first line (y 212, 210 the digits), the time of day's word on the
    // second (y 236), its bar stretched to the first line's width; each a 2D sprite (GetVif1Packet, set2DSprite).
    DC_FUNCTION(0x17d040, "DrawDay__Fv", void, DrawDay, ())
    {
        Frame<0x270> frame;
        World &w = world();
        if (!w.edDayShown)
            return;
        Float f2 = w.edDayTimer - 0.02f;
        w.edDayTimer = f2;
        if (f2 < 0.0f)
        {
            w.edDayTimer = 0.0f;
            w.edDayShown = 0;
        }
        int n = CSaveData_GetDay(w.saveDataPtr) + 1;
        int n2 = EdGetTime(w.editNowTime) + 1;
        if (n2 >= 4)
            n2 = 0;
        Float edDayTimer = w.edDayTimer;
        int fptosi2;
        if (edDayTimer <= 4.0f)
        {
            if (edDayTimer <= 1.0f)
                fptosi2 = fptosi(128.0f * edDayTimer);
            else
                fptosi2 = 128;
        }
        else
            fptosi2 = fptosi(128.0f * (5.0f - edDayTimer));
        int i = 1;
        *Pointer<uint32_t>(frame + 0xac) = n / 1000;
        *Pointer<uint32_t>(frame + 0xa8) = n % 1000 / 100;
        *Pointer<uint32_t>(frame + 0xa4) = n % 100 / 10;
        *Pointer<uint32_t>(frame + 0xa0) = n % 10;
        int i2 = 168;
        if (n >= 10)
        {
            i2 = 192;
            i = 2;
        }
        if (n >= 100)
        {
            i2 += 24;
            i++;
        }
        if (n >= 1000)
        {
            i2 += 24;
            i++;
        }
        int i3 = 320 - (i2 >> 1);
        setbilinear(0);
        int texture2 = CTextureManager_GetTexture2(TexManager, 0x29ac08 /* "whatsday" */, -1);
        // The texture's strips (u, v, w, h each).
        *Pointer<uint32_t>(frame + 0xb0) = 48;
        *Pointer<uint32_t>(frame + 0xb4) = 88;
        *Pointer<uint32_t>(frame + 0xb8) = 48;
        *Pointer<uint32_t>(frame + 0xbc) = 24;
        *Pointer<uint32_t>(frame + 0xc0) = 100;
        *Pointer<uint32_t>(frame + 0xc4) = 64;
        *Pointer<uint32_t>(frame + 0xc8) = 16;
        *Pointer<uint32_t>(frame + 0xcc) = 24;
        *Pointer<uint32_t>(frame + 0xd0) = 0;
        *Pointer<uint32_t>(frame + 0xd4) = 64;
        *Pointer<uint32_t>(frame + 0xd8) = 24;
        *Pointer<uint32_t>(frame + 0xdc) = 24;
        *Pointer<uint32_t>(frame + 0xe0) = 0;
        *Pointer<uint32_t>(frame + 0xe4) = 88;
        *Pointer<uint32_t>(frame + 0xe8) = 48;
        *Pointer<uint32_t>(frame + 0xec) = 24;
        *Pointer<uint32_t>(frame + 0xf0) = 0;
        *Pointer<uint32_t>(frame + 0xf4) = 112;
        *Pointer<uint32_t>(frame + 0xf8) = 16;
        *Pointer<uint32_t>(frame + 0xfc) = 16;
        *Pointer<uint32_t>(frame + 0x100) = 16;
        *Pointer<uint32_t>(frame + 0x104) = 112;
        *Pointer<uint32_t>(frame + 0x108) = 16;
        *Pointer<uint32_t>(frame + 0x10c) = 16;
        *Pointer<uint32_t>(frame + 0x110) = 32;
        *Pointer<uint32_t>(frame + 0x114) = 112;
        *Pointer<uint32_t>(frame + 0x118) = 16;
        *Pointer<uint32_t>(frame + 0x11c) = 16;
        *Pointer<uint32_t>(frame + 0x120) = 120;
        *Pointer<uint32_t>(frame + 0x124) = 98;
        *Pointer<uint32_t>(frame + 0x128) = 101;
        *Pointer<uint32_t>(frame + 0x12c) = 32;
        *Pointer<uint32_t>(frame + 0x130) = 221;
        *Pointer<uint32_t>(frame + 0x134) = 98;
        *Pointer<uint32_t>(frame + 0x138) = 34;
        *Pointer<uint32_t>(frame + 0x13c) = 32;
        for (uint32_t n3 = 320; n3 < 384; n3 += 4)
            *Pointer<uint32_t>(frame + 0 + n3) = 0;
        *Pointer<uint32_t>(frame + 0x140) = 120;
        *Pointer<uint32_t>(frame + 0x144) = 2;
        *Pointer<uint32_t>(frame + 0x148) = 80;
        *Pointer<uint32_t>(frame + 0x14c) = 32;
        *Pointer<uint32_t>(frame + 0x150) = 120;
        *Pointer<uint32_t>(frame + 0x154) = 34;
        *Pointer<uint32_t>(frame + 0x158) = 104;
        *Pointer<uint32_t>(frame + 0x15c) = 32;
        *Pointer<uint32_t>(frame + 0x160) = 120;
        *Pointer<uint32_t>(frame + 0x164) = 66;
        *Pointer<uint32_t>(frame + 0x168) = 56;
        *Pointer<uint32_t>(frame + 0x16c) = 32;
        *Pointer<uint32_t>(frame + 0x170) = 200;
        *Pointer<uint32_t>(frame + 0x174) = 66;
        *Pointer<uint32_t>(frame + 0x178) = 56;
        *Pointer<uint32_t>(frame + 0x17c) = 32;
        *Pointer<uint32_t>(frame + 0x18c) = 0;
        *Pointer<uint32_t>(frame + 0x188) = 0;
        *Pointer<uint32_t>(frame + 0x184) = 0;
        *Pointer<uint32_t>(frame + 0x180) = 0;
        *Pointer<Quad>(frame + 0x180) = *Pointer<Quad>(n2 * 16 + (frame + 0) + 320);
        // The digits' strip.
        *Pointer<uint32_t>(frame + 0x190) = 0;
        *Pointer<uint32_t>(frame + 0x194) = 0;
        *Pointer<uint32_t>(frame + 0x198) = 24;
        *Pointer<uint32_t>(frame + 0x19c) = 32;
        *Pointer<uint32_t>(frame + 0x1ac) = 0;
        *Pointer<uint32_t>(frame + 0x1a8) = 0;
        *Pointer<uint32_t>(frame + 0x1a4) = 0;
        *Pointer<uint32_t>(frame + 0x1a0) = 0;
        if (!texture2)
            return;
        int languageCode = w.languageCode;
        if (languageCode != 1)
        {
            if (!languageCode)
            {
                // "DAY", then the digits.
                *Pointer<uint32_t>(frame + 0x1b0) = i3;
                *Pointer<uint32_t>(frame + 0x1b4) = 212;
                *Pointer<uint32_t>(frame + 0x1b8) = *Pointer<uint32_t>(frame + 0xb8);
                *Pointer<uint32_t>(frame + 0x1bc) = *Pointer<uint32_t>(frame + 0xbc);
                set2DSprite3(GetVif1Packet(), texture2, frame + 0x1b0, frame + 0xb0, fptosi2 & 255);
                i3 += 48;
            }
        }
        else
        {
            int n3 = *Pointer<uint32_t>(frame + 0x128);
            i2 = *Pointer<uint32_t>(frame + 0x188) + (*Pointer<uint32_t>(frame + 0x138) + (n3 + ((i - 1) << 5)) + 72);
            int n4 = 320 - (i2 >> 1);
            *Pointer<uint32_t>(frame + 0x1c0) = n4;
            *Pointer<uint32_t>(frame + 0x1c4) = 212;
            *Pointer<uint32_t>(frame + 0x1c8) = n3;
            *Pointer<uint32_t>(frame + 0x1cc) = *Pointer<uint32_t>(frame + 0x12c);
            set2DSprite3(GetVif1Packet(), texture2, frame + 0x1c0, frame + 0x120, fptosi2 & 255);
            int n5 = n4 + (*Pointer<uint32_t>(frame + 0x128) + 12);
            *Pointer<uint32_t>(frame + 0x1d0) = n5;
            *Pointer<uint32_t>(frame + 0x1d4) = 212;
            *Pointer<uint32_t>(frame + 0x1d8) = *Pointer<uint32_t>(frame + 0x138);
            *Pointer<uint32_t>(frame + 0x1dc) = *Pointer<uint32_t>(frame + 0x13c);
            set2DSprite3(GetVif1Packet(), texture2, frame + 0x1d0, frame + 0x130, fptosi2 & 255);
            i3 = n5 + (*Pointer<uint32_t>(frame + 0x138) + 12);
        }
        while (turn(i > 0))
        {
            *Pointer<Quad>(frame + 0x1a0) = *Pointer<Quad>(frame + 0x190);
            int n3 = *Pointer<uint32_t>(i * 4 + (frame + 0) + 156);
            *Pointer<uint32_t>(frame + 0x1a0) += *Pointer<uint32_t>(frame + 0x1a8) * (n3 % 5);
            *Pointer<uint32_t>(frame + 0x1a4) += *Pointer<uint32_t>(frame + 0x1ac) * (n3 / 5);
            *Pointer<uint32_t>(frame + 0x1e0) = i3;
            *Pointer<uint32_t>(frame + 0x1e4) = 210;
            *Pointer<uint32_t>(frame + 0x1e8) = *Pointer<uint32_t>(frame + 0x1a8);
            *Pointer<uint32_t>(frame + 0x1ec) = *Pointer<uint32_t>(frame + 0x1ac);
            set2DSprite3(GetVif1Packet(), texture2, frame + 0x1e0, frame + 0x1a0, fptosi2 & 255);
            i3 += int(*Pointer<uint32_t>(frame + 0x1a8));
            i--;
        }
        int languageCode2 = w.languageCode;
        if (languageCode2 != 1)
        {
            if (!languageCode2)
            {
                *Pointer<uint32_t>(frame + 0x1f0) = i3;
                *Pointer<uint32_t>(frame + 0x1f4) = 212;
                *Pointer<uint32_t>(frame + 0x1f8) = *Pointer<uint32_t>(frame + 0xe8);
                *Pointer<uint32_t>(frame + 0x1fc) = *Pointer<uint32_t>(frame + 0xec);
                set2DSprite3(GetVif1Packet(), texture2, frame + 0x1f0, frame + 0xe0, fptosi2 & 255);
                int n3 = i3 + *Pointer<uint32_t>(frame + 0xe8);
                *Pointer<uint32_t>(frame + 0x200) = n3;
                *Pointer<uint32_t>(frame + 0x204) = 212;
                *Pointer<uint32_t>(frame + 0x208) = *Pointer<uint32_t>(frame + 0xc8);
                *Pointer<uint32_t>(frame + 0x20c) = *Pointer<uint32_t>(frame + 0xcc);
                set2DSprite3(GetVif1Packet(), texture2, frame + 0x200, frame + 0xc0, fptosi2 & 255);
                *Pointer<uint32_t>(frame + 0xd0) += n2 * 24;
                *Pointer<uint32_t>(frame + 0x210) = n3 + *Pointer<uint32_t>(frame + 0xc8);
                *Pointer<uint32_t>(frame + 0x214) = 212;
                *Pointer<uint32_t>(frame + 0x218) = *Pointer<uint32_t>(frame + 0xd8);
                *Pointer<uint32_t>(frame + 0x21c) = *Pointer<uint32_t>(frame + 0xdc);
                set2DSprite3(GetVif1Packet(), texture2, frame + 0x210, frame + 0xd0, fptosi2 & 255);
            }
        }
        else
        {
            *Pointer<uint32_t>(frame + 0x220) = i3;
            *Pointer<uint32_t>(frame + 0x224) = 212;
            *Pointer<uint32_t>(frame + 0x228) = *Pointer<uint32_t>(frame + 0xc8);
            *Pointer<uint32_t>(frame + 0x22c) = *Pointer<uint32_t>(frame + 0xcc);
            set2DSprite3(GetVif1Packet(), texture2, frame + 0x220, frame + 0xc0, fptosi2 & 255);
            *Pointer<uint32_t>(frame + 0x230) = i3 + *Pointer<uint32_t>(frame + 0xc8);
            *Pointer<uint32_t>(frame + 0x234) = 212;
            *Pointer<uint32_t>(frame + 0x238) = *Pointer<uint32_t>(frame + 0x188);
            *Pointer<uint32_t>(frame + 0x23c) = *Pointer<uint32_t>(frame + 0x18c);
            set2DSprite3(GetVif1Packet(), texture2, frame + 0x230, frame + 0x180, fptosi2 & 255);
        }
        // The second line: the bar's start, its middle repeated to the first line's width, its end.
        int n3 = 316 - (i2 >> 1);
        *Pointer<uint32_t>(frame + 0x240) = n3;
        *Pointer<uint32_t>(frame + 0x244) = 236;
        *Pointer<uint32_t>(frame + 0x248) = *Pointer<uint32_t>(frame + 0xf8);
        *Pointer<uint32_t>(frame + 0x24c) = *Pointer<uint32_t>(frame + 0xfc);
        set2DSprite3(GetVif1Packet(), texture2, frame + 0x240, frame + 0xf0, fptosi2 & 255);
        int n4 = *Pointer<uint32_t>(frame + 0xf8);
        int i4 = n4;
        int i5 = n3 + n4;
        int i6 = i2 - *Pointer<uint32_t>(frame + 0x118);
        int n5;
        for (;;)
        {
            n5 = *Pointer<uint32_t>(frame + 0x118);
            if (i4 >= i2 - n5)
                break;
            loopTurned();
            *Pointer<uint32_t>(frame + 0x250) = i5;
            *Pointer<uint32_t>(frame + 0x254) = 236;
            *Pointer<uint32_t>(frame + 0x258) = *Pointer<uint32_t>(frame + 0x108);
            *Pointer<uint32_t>(frame + 0x25c) = *Pointer<uint32_t>(frame + 0x10c);
            set2DSprite3(GetVif1Packet(), texture2, frame + 0x250, frame + 0x100, fptosi2 & 255);
            int n6 = *Pointer<uint32_t>(frame + 0x108);
            i5 += n6;
            i6 -= n6;
            i4 += n6;
        }
        *Pointer<uint32_t>(frame + 0x110) += n5 - i6;
        *Pointer<uint32_t>(frame + 0x118) = i6;
        *Pointer<uint32_t>(frame + 0x260) = i5;
        *Pointer<uint32_t>(frame + 0x264) = 236;
        *Pointer<uint32_t>(frame + 0x268) = *Pointer<uint32_t>(frame + 0x118);
        *Pointer<uint32_t>(frame + 0x26c) = *Pointer<uint32_t>(frame + 0x11c);
        set2DSprite3(GetVif1Packet(), texture2, frame + 0x260, frame + 0x110, fptosi2 & 255);
    }

    // void MoveEditCursor(): the town editor's cursor. The left stick (or the d-pad by a part's unit) moves it turned
    // by the camera's angle, on the ground's area or ten times the zoom's speed off it, kept inside the map
    // (LimitEditCursorPos); on a part it snaps to the grid. The camera follows it at the zoom's distance and height
    // (sp + 0xE0 / + 0xF0 / + 0x100: three each, scaled on map 4); the part's angle turns by keys; the editor's mode
    // (0x1D19BD0: 0 / 1 build, 3 move, -1 walk) sets a part (its build effect and sound), deletes or focuses one,
    // picks one up; the ground cleared, saved or loaded by keys; the message window by the part under the cursor.
    // Its two function statics and their guards left guest RAM (world.h: editCursorZoom, editCursorStatic). s0 the
    // part's area (then the next mode), s1 / s2 the cursor's z / y, s3 the area (then the sound), s4 / s5 the focus.
    DC_FUNCTION(0x1800c0, "MoveEditCursor__Fv", void, MoveEditCursor, ())
    {
        Frame<0x120> frame;
        Pointer<MoveEditCursorFrame> moveEditCursorFrame(frame + 0x0);
        World &w = world();
        Float f2 = asFloat(*Pointer<uint32_t>(0x2694a0));
        *Pointer<uint64_t>(frame + 0xe0) = *Pointer<uint64_t>(0x269498);
        *Pointer<uint32_t>(frame + 0xe0 + 8) = f2.bits;
        Float f3 = asFloat(*Pointer<uint32_t>(0x2694b0));
        *Pointer<uint64_t>(frame + 0xf0) = *Pointer<uint64_t>(0x2694a8);
        *Pointer<uint32_t>(frame + 0xf0 + 8) = f3.bits;
        if (!w.editCursorZoomStarted)
        {
            w.editCursorZoom = 0;
            w.editCursorZoomStarted = 1;
        }
        Float f4 = asFloat(*Pointer<uint32_t>(0x2694c0));
        *Pointer<uint64_t>(frame + 0x100) = *Pointer<uint64_t>(0x2694b8);
        *Pointer<uint32_t>(frame + 0x100 + 8) = f4.bits;
        if (w.mapNo == 4)
            *Pointer<uint32_t>(frame + 0x100) = (asFloat(*Pointer<uint32_t>(frame + 0x100)) * 0.6f).bits;
        Float angle2 = CCameraFollow_GetAngle(EditCamera);
        Float edGetLXf = EdGetLXf(2);
        Float edGetLYf = EdGetLYf(2);
        sceVu0CopyVector(frame + 0x90, *ECursorFrame + 544);
        int areaCode = CEditGround_GetAreaCode(w.editGround, asFloat(*Pointer<uint32_t>(frame + 0x90)), asFloat(*Pointer<uint32_t>(frame + 0x94)), asFloat(*Pointer<uint32_t>(frame + 0x98)));
        int areas = 0;
        // The d-pad: the area's part moves by its unit.
        if (EdPadDown(61440, 2))
        {
            if (areaCode >= 0)
                areas = w.editGround->areas[areaCode].address;
            if (areas)
            {
                Float unitSize = CEditArea_GetUnitSize(areas);
                if (EdPadDown(4096, 2))
                    edGetLYf = -unitSize;
                if (EdPadDown(16384, 2))
                    edGetLYf = unitSize;
                if (EdPadDown(8192, 2))
                    edGetLXf = unitSize;
                if (EdPadDown(32768, 2))
                    edGetLXf = -unitSize;
            }
        }
        // The move turned by the camera's angle: x' = x cos + y sin, z' = y cos - x sin.
        Float f5 = edGetLXf * cosf(angle2);
        Float f6 = f5 + edGetLYf * sinf(angle2);
        Float f7 = edGetLYf * cosf(angle2);
        Float f8 = f7 - edGetLXf * sinf(angle2);
        sceVu0CopyVector(frame + 0x90, *ECursorFrame + 544);
        if (areas)
        {
            if (CEditGround_GetAreaCode(w.editGround, asFloat(*Pointer<uint32_t>(frame + 0x90)) + f6, asFloat(*Pointer<uint32_t>(frame + 0x94)), asFloat(*Pointer<uint32_t>(frame + 0x98)) + f8) < 0)
            {
                f6 = 0.0f;
                f8 = 0.0f;
            }
        }
        else
        {
            // Off a part: ten times the zoom's speed.
            Float f9 = asFloat(*Pointer<uint32_t>((w.editCursorZoom << 2) + moveEditCursorFrame.address + 256));
            f6 = 10.0f * f6 * f9;
            f8 = 10.0f * f8 * f9;
        }
        *Pointer<Quad>(frame + 0xa0) = *Pointer<Quad>(0x2694d0);
        *Pointer<uint32_t>(frame + 0xa0) = f6.bits;
        *Pointer<uint32_t>(frame + 0xa8) = f8.bits;
        LimitEditCursorPos(frame + 0x90, frame + 0xa0);
        bool c = 0.0f == asFloat(*Pointer<uint32_t>(frame + 0xa0));
        if (c)
            c = 0.0f == asFloat(*Pointer<uint32_t>(frame + 0xa8));
        if (!c)
            w.drawPartsNameCount = 0;
        if (areas)
        {
            CEditArea_GetGrid(areas, frame + 0xb0, asFloat(*Pointer<uint32_t>(frame + 0x90)), asFloat(*Pointer<uint32_t>(frame + 0x94)), asFloat(*Pointer<uint32_t>(frame + 0x98)));
            Float f9 = CEditArea_GetUnitSize(areas) / 2.0f;
            *Pointer<uint32_t>(frame + 0x90) = (asFloat(*Pointer<uint32_t>(frame + 0xb0)) + f9).bits;
            *Pointer<uint32_t>(frame + 0x98) = (asFloat(*Pointer<uint32_t>(frame + 0xb8)) + f9).bits;
            CFrame_SetPosition(*ECursorFrame, frame + 0x90);
        }
        MoveCamera(EditCamera);
        CCameraFollow_SetDistance(EditCamera, moveEditCursorFrame->zoomDistances[w.editCursorZoom]);
        CCameraFollow_SetHeight(EditCamera, moveEditCursorFrame->zoomHeights[w.editCursorZoom]);
        if (w.mapNo == 4)
        {
            // Map 4: the distance and height scaled, the speed halved.
            CCameraFollow_SetDistance(EditCamera, 0.2f * asFloat(*Pointer<uint32_t>((w.editCursorZoom << 2) + moveEditCursorFrame.address + 224)));
            CCameraFollow_SetHeight(EditCamera, 0.6f * asFloat(*Pointer<uint32_t>((w.editCursorZoom << 2) + moveEditCursorFrame.address + 240)));
            *Pointer<uint32_t>(frame + 0x100) = (asFloat(*Pointer<uint32_t>(frame + 0x100)) * 0.6f).bits;
        }
        Float f9 = asFloat(*Pointer<uint32_t>((w.editCursorZoom << 2) + moveEditCursorFrame.address + 256));
        CFrame_SetScale2(*ECursorFrame, f9, f9, f9);
        if (w.editCursorZoom >= 2)
            w.editCursorZoom = 0;
        CFrame_SetPosition2(*ECursorFrame, asFloat(*Pointer<uint32_t>(frame + 0x90)), asFloat(*Pointer<uint32_t>(frame + 0x94)), asFloat(*Pointer<uint32_t>(frame + 0x98)));
        sceVu0CopyVector(frame + 0xc0, *ECursorFrame + 544);
        // The part's angle turned by keys (2 left, 1 right) once it reached the last one; -1..2, wrapping.
        if (3.141592f * Float(w.edAngle) / 2.0f == w.edAngleNow)
        {
            if (EdPadDown(2, 2))
            {
                int edAngle = w.edAngle;
                w.edAngleWas = edAngle;
                w.edAngle = edAngle - 1;
            }
            else if (EdPadDown(1, 2))
            {
                int edAngle = w.edAngle;
                w.edAngleWas = edAngle;
                w.edAngle = edAngle + 1;
            }
        }
        if (w.edAngle >= 3)
            w.edAngle = -1;
        if (w.edAngle < -1)
            w.edAngle = 2;
        w.edAngleNow = AngleInterpolate(w.edAngleNow, 3.141592f * Float(w.edAngle) / 2.0f, 0.1f, 0);
        int mode2 = w.editMenuStatus.mode;
        w.edPartsWas = w.nowFocusParts.address;
        w.nowFocusParts = Pointer<CMapParts>(CEditGround_GetParts(w.editGround, asFloat(*Pointer<uint32_t>(frame + 0x90)), asFloat(*Pointer<uint32_t>(frame + 0x94)), asFloat(*Pointer<uint32_t>(frame + 0x98))));
        if (!w.editCursorStaticStarted)
        {
            w.editCursorStatic = 0;
            w.editCursorStaticStarted = 1;
        }
        // Build (modes 0 and 1): a key sets the part.
        if (uint32_t(w.editMenuStatus.mode) < 2 && EdPadDown(64, 2))
        {
            int n = 13;
            if (w.mapNo == 4)
                n = 333;
            int setMapParts = CEditGround_SetMapParts(w.editGround, w.edCursorPart, asFloat(*Pointer<uint32_t>(frame + 0xc0)), asFloat(*Pointer<uint32_t>(frame + 0xc4)), asFloat(*Pointer<uint32_t>(frame + 0xc8)), w.edAngle);
            if (setMapParts >= 0)
            {
                CEditGround_SetBuildEffect(w.editGround, setMapParts);
                SndSePlay(n, -1, 0);
                Pointer<EditPartRecord> partsInfo(CEditPartsInfo_GetPartsInfo(g_EditPartsInfo, w.edCursorPart));
                // Mode 1, or the part's last one set: back to the move mode, the part and its angle dropped.
                if (w.editMenuStatus.mode != 1)
                {
                    if (!partsInfo)
                        goto L1;
                    int totalCount = partsInfo->totalCount;
                    if (totalCount <= 0 || partsInfo->placedCount != totalCount)
                        goto L1;
                }
                mode2 = 3;
                w.edCursorPart = -1;
                w.edAngle = 0;
                w.edAngleWas = 0;
            }
        }
    L1:
        // Move (mode 3): a key deletes the part under the cursor, the part focused, a key picks one up.
        if (w.editMenuStatus.mode == 3)
        {
            if (EdPadDown(128, 2) && CEditGround_DeleteMapParts(w.editGround, frame + 0x110, frame + 0x114, asFloat(*Pointer<uint32_t>(frame + 0xc0)), asFloat(*Pointer<uint32_t>(frame + 0xc4)), asFloat(*Pointer<uint32_t>(frame + 0xc8))) >= 0)
                DoEdSePlay(14, -1);
            CEditGround_SetFocusParts(w.editGround, asFloat(*Pointer<uint32_t>(frame + 0xc0)), asFloat(*Pointer<uint32_t>(frame + 0xc4)), asFloat(*Pointer<uint32_t>(frame + 0xc8)));
            if (EdPadDown(64, 2))
            {
                int nowFocusParts = w.nowFocusParts.address;
                if (nowFocusParts)
                {
                    int width = CMapParts_GetWidth(nowFocusParts);
                    if (width * CMapParts_GetHeight(w.nowFocusParts) > 0)
                    {
                        // A part with an area: its place kept (0x1D35C40, 0x1D359C0 with the ground's height), the cursor on it.
                        CMapParts_GetPosition(w.nowFocusParts, NowCursorPos);
                        CMapParts_GetPosition(w.nowFocusParts, NowPartsCursorPos);
                        nowPartsCursorPos().y = CEditGround_GetAlt(w.editGround, asFloat(*Pointer<uint32_t>(frame + 0x90)), asFloat(*Pointer<uint32_t>(frame + 0x94)), asFloat(*Pointer<uint32_t>(frame + 0x98)));
                        Float f10 = asFloat(*Pointer<uint32_t>(frame + 0x94));
                        CMapParts_GetPosition(w.nowFocusParts, frame + 0x90);
                        *Pointer<uint32_t>(frame + 0x94) = f10.bits;
                        nowCursorPos().y = f10;
                    }
                }
                if (CEditGround_DeleteMapParts(w.editGround, frame + 0x118, frame + 0x11c, asFloat(*Pointer<uint32_t>(frame + 0xc0)), asFloat(*Pointer<uint32_t>(frame + 0xc4)), asFloat(*Pointer<uint32_t>(frame + 0xc8))) >= 0)
                {
                    // Picked up: build mode 1 with the part and its angle.
                    mode2 = 1;
                    int n = *Pointer<uint32_t>(frame + 0x118);
                    w.edCursorPart = n;
                    int n2 = *Pointer<uint32_t>(frame + 0x11c);
                    w.edAngle = n2;
                    w.edAngleNow = 3.141592f * Float(n2) / 2.0f;
                    w.edAngleWas = n2;
                    w.editMenuStatus.part = n;
                }
            }
        }
        w.editMenuStatus.mode = mode2;
        if (CGamePad_Down2(GamePad, 64))
            CEditGround_Clear(w.editGround);
        if (CGamePad_Down2(GamePad, 32))
            CEditGround_Save(w.editGround, 0);
        if (CGamePad_Down2(GamePad, 16))
            CEditGround_Load(w.editGround, 0);
        // On the ground's area the cursor stays above the ground.
        if (CEditGround_GetAreaCode(w.editGround, asFloat(*Pointer<uint32_t>(frame + 0x90)), asFloat(*Pointer<uint32_t>(frame + 0x94)), asFloat(*Pointer<uint32_t>(frame + 0x98))) >= 0)
        {
            Float alt = CEditGround_GetAlt(w.editGround, asFloat(*Pointer<uint32_t>(frame + 0x90)), asFloat(*Pointer<uint32_t>(frame + 0x94)), asFloat(*Pointer<uint32_t>(frame + 0x98)));
            Float f10 = asFloat(*Pointer<uint32_t>(frame + 0x94));
            if (f10 < alt)
                *Pointer<uint32_t>(frame + 0x94) = CEditGround_GetAlt(w.editGround, asFloat(*Pointer<uint32_t>(frame + 0x90)), f10, asFloat(*Pointer<uint32_t>(frame + 0x98))).bits;
        }
        CFrame_SetPosition2(*ECursorFrame, asFloat(*Pointer<uint32_t>(frame + 0x90)), asFloat(*Pointer<uint32_t>(frame + 0x94)), asFloat(*Pointer<uint32_t>(frame + 0x98)));
        sceVu0CopyVector(NextCursorPos.address, frame + 0x90);
        // The message window: the part's atora message (a new part closes the old one), held while it moves.
        int nowFocusParts = w.nowFocusParts.address;
        if (nowFocusParts)
        {
            if (CMapParts_GetWidth(nowFocusParts) >= 2)
                CMapParts_GetHeight(w.nowFocusParts);
            editNameMes().textVars[0] = GetAtraMsgNo(w.mapNo, w.nowFocusParts->partsNo);
            if (w.edPartsWas != w.nowFocusParts.address)
                ClsMes_MakeMesWin(EditNameMes, -1);
            if (w.drawPartsNameCount > 0)
            {
                ClsMes_MakeMesWin(EditNameMes, -1);
                w.partsNameNum = -1;
            }
            else
            {
                ClsMes_MakeMesWin(EditNameMes, 1);
                w.partsNameNum = editNameMes().cols;
            }
        }
        else
            ClsMes_MakeMesWin(EditNameMes, -1);
        w.drawPartsNameCount--;
        if (w.drawPartsNameCount < 0)
            w.drawPartsNameCount = 0;
        CCameraFollow_FollowOn(EditCamera);
        CCameraFollow_SetFollow(EditCamera, asFloat(*Pointer<uint32_t>(frame + 0x90)), asFloat(*Pointer<uint32_t>(frame + 0x94)), asFloat(*Pointer<uint32_t>(frame + 0x98)));
        // The help line by the mode: the walk's (-1, with CheckEditToWalk), the build's, the move's.
        if (w.editMenuStatus.mode == -1)
            EdEditMainHelpMes(CheckEditToWalk(frame + 0xd0));
        if (uint32_t(w.editMenuStatus.mode) < 2)
            EdEditBuildHelpMes(w.edCursorPart);
        if (w.editMenuStatus.mode == 3)
            EdEditMoveHelpMes();
    }

    // void MoveCamera(CCameraFollow *camera) at 0x17F2C0: the right stick turns and raises the follow camera (its
    // height up to 30, unless edDebugCamera), the shoulder buttons turn it.
    DC_FUNCTION(0x17f2c0, "MoveCamera__FP13CCameraFollow", void, MoveCamera, (int camera2))
    {
        Float rXf = CGamePad_GetRXf(GamePad);
        CCameraFollow_AddHeight(camera2, -CGamePad_GetRYf(GamePad));
        if (!world().edDebugCamera && CCameraFollow_GetHeight(camera2) > 30.0f)
            CCameraFollow_SetHeight(camera2, 30.0f);
        CCameraFollow_AddAngle(camera2, 0.03f * -rXf);
        if (0.0f != rXf)
            return;
        if (CGamePad_On(GamePad, 8))
            CCameraFollow_AddAngle(camera2, -0.017453292f);
        if (!CGamePad_On(GamePad, 4))
            return;
        CCameraFollow_AddAngle(camera2, 0.017453292f);
    }

    // void MoveChara(): the town's frame: the event lock, the main character moved (MoveCharacter) or the debug
    // camera, the follow camera, the villagers.
    DC_FUNCTION(0x17f460, "MoveChara__Fv", void, MoveChara, ())
    {
        Frame<0x100> frame;
        Pointer<FVector> vector(frame + 0x30);
        Pointer<FMatrix> matrix(frame + 0x60);
        World &w = world();
        edMoveCharaInfo().scale = w.editNowTime;
        edMoveCharaInfo().camera = MainCamera.as<decomp::CCamera>();
        CCameraFollow_FollowOff(ViewCamera);
        edMoveCharaInfo().viewCamera = ViewCamera.address;
        edMoveCharaInfo().eventLock = w.edEventLock;
        edMoveCharaInfo().chara = w.edChara;
        edMoveCharaInfo().inside = 0;
        edMoveCharaInfo().ground = w.editGround.address;
        Pointer<EditMapInfo> editMapList = w.editMapList;
        edMoveCharaInfo().eventPoints = int(AddressOf(editMapList, eventPoints[0]).address);
        edMoveCharaInfo().eventPointsNum = editMapList->eventPointCount;
        edMoveCharaInfo().modeFlag = uint32_t(w.gameMode ^ 16) < 1;
        EdMoveChara();
        int systemEvent = edMoveCharaInfo().systemEvent;
        if (systemEvent > 0)
            RunSystemEvent(systemEvent, MainCamera);
        else
        {
            int event2 = edMoveCharaInfo().event;
            if (event2 > 0)
                RunEvent(event2, MainCamera);
            else if (edMoveCharaInfo().eventHit)
            {
                if (g_EdMoveCharaInfo->eventParam.kind == 1)
                {
                    if (!strcmp(AddressOf(edMoveCharaInfo().eventParam.point, name).address, 0x29ac80 /* "dungeon" */))
                        RunEvent(130, MainCamera);
                    else if (EdPadDown(64, 1) && !EdCheckViewMode() && !w.edEventLock)
                    {
                        Pointer<EdEventPoint> point2 = Pointer<EdEventParam>(0x1d196a0)->point;
                        if (point2->value24 > 0)
                        {
                            int edInitGotoInterior = EdInitGotoInterior(g_EdEventInfo, AddressOf(g_EdMoveCharaInfo, eventParam));
                            RunEvent(edInitGotoInterior, w.talkCamera);
                        }
                        else
                            GotoInterior(AddressOf(point2, name), Pointer<EdEventParam>(0x1d196a0)->partsObject, point2->side, AddressOf(g_EdMoveCharaInfo, eventParam), -1);
                    }
                }
            }
            else
            {
                if (w.edFrames >= 61)
                {
                    Pointer<CMainChara> edChara = w.edChara;
                    callAt<void>(edChara->chara.vtable->getPositionPtr, int(edChara.address), int(vector.address));
                    Pointer<CMapParts> parts2(CEditGround_GetParts(w.editGround, vector->x, vector->y, vector->z));
                    if (parts2)
                    {
                        int partsNo = parts2->partsNo;
                        Pointer<EditPartRecord> partsInfo(CEditPartsInfo_GetPartsInfo(g_EditPartsInfo, partsNo));
                        if (partsInfo && partsInfo->atla14 == 2 && !(partsInfo->flags & 1) && CEditPartsInfo_CheckComplete(g_EditPartsInfo, partsNo))
                            FadeOutToEvent(partsNo + 200, 0);
                    }
                }
                if (CGamePad_Down(GamePad, 64))
                {
                    Pointer<CMainChara> edChara = w.edChara;
                    callAt<void>(edChara->chara.vtable->getPositionPtr, int(edChara.address), int(vector.address));
                    Pointer<CMapParts> parts2(CEditGround_GetParts(w.editGround, vector->x, vector->y, vector->z));
                    if (parts2)
                    {
                        CMapParts_GetPosition(parts2, frame + 0x50);
                        callAt<void>(parts2->vtable->getRotationPtr, int(parts2.address), int(frame + 0x40));
                        sceVu0UnitMatrix(matrix.address);
                        sceVu0RotMatrixY(matrix.address, matrix.address, asFloat(*Pointer<uint32_t>(frame + 0x44)));
                        sceVu0CopyVector(frame + 0x90, frame + 0x50);
                        matrix->m33 = 1.0f;
                        sceVu0InversMatrix(frame + 0xa0, matrix.address);
                        vector->w = 1.0f;
                        sceVu0ApplyMatrix(vector.address, frame + 0xa0, vector.address);
                        Pointer<CMainChara> edChara2 = w.edChara;
                        callAt<void>(edChara2->chara.vtable->getRotationPtr, int(edChara2.address), int(vector.address), int(vector.address));
                        Float f2 = vector->y - asFloat(*Pointer<uint32_t>(frame + 0x44));
                        vector->y = f2;
                        if (f2 > 3.141592f)
                            vector->y -= 6.283184f;
                        Float y4 = vector->y;
                        if (y4 < -3.141592f)
                            vector->y = y4 + 6.283184f;
                    }
                    else
                    {
                        Pointer<CMainChara> edChara2 = w.edChara;
                        callAt<void>(edChara2->chara.vtable->getRotationPtr, int(edChara2.address), int(vector.address));
                    }
                }
            }
        }
        Float motionTimeA = edMoveCharaInfo().motionTimeA;
        Float motionTimeB = edMoveCharaInfo().motionTimeB;
        if (CheckMotionTime(motionTimeA, motionTimeB, 74.0f))
        {
            Pointer<CMainChara> edChara = w.edChara;
            callAt<void>(edChara->chara.vtable->getPositionPtr, int(edChara.address), int(frame + 0xe0), Float(motionTimeA), Float(motionTimeB), Float(74.0f));
            CRunEffect_Set(RunEffect, frame + 0xe0);
        }
        Float motionTimeA2 = edMoveCharaInfo().motionTimeA;
        Float motionTimeB2 = edMoveCharaInfo().motionTimeB;
        if (CheckMotionTime(motionTimeA2, motionTimeB2, 84.0f))
        {
            Pointer<CMainChara> edChara = w.edChara;
            callAt<void>(edChara->chara.vtable->getPositionPtr, int(edChara.address), int(frame + 0xf0), Float(motionTimeA2), Float(motionTimeB2), Float(84.0f));
            CRunEffect_Set(RunEffect, frame + 0xf0);
        }
        if (w.gameMode != 1)
            return;
        if (w.mapNo < 10)
        {
            EdMoveVillager(EdVillagerInfo);
            return;
        }
        EdMoveVillagerSubMap(EdVillagerInfo);
    }

    // int EditLoop(): the town's frame by its GameMode: the pad, the view mode, the edit mode (MainEditMode), the
    // events, the menus, the map list, the doors into the interiors (EditInLoop), the fades, the sound, the map jumps;
    // MainDraw. 1 when it leaves for a map jump.
    DC_FUNCTION(0x1797e0, "EditLoop__Fv", int, EditLoop, ())
    {
        Frame<0x3f0> frame;
        Pointer<FVector> vector(frame + 0x140);
        Pointer<BoxCorners> boxCorners(frame + 0x160);
        Pointer<IntRect> intRect(frame + 0x3a0);
        Pointer<IntRect> intRect2(frame + 0x3b0);
        Pointer<IntRect> intRect3(frame + 0x3c0);
        Pointer<IntRect> intRect4(frame + 0x3d0);
        World &w = world();
        w.gotoReturnMenu = 0;
        if (EdPadDown(2048, 4))
            w.gotoReturnMenu = 1;
        if (w.mapNo < 5 && w.edFrames == 60 && w.gameMode == 1)
            EdWalkToEditMes(0);
        if (!w.edViewLastSet)
        {
            w.edViewLast = -1;
            w.edViewLastSet = 1;
        }
        if (w.gameMode != 14)
        {
            if (EdCheckViewMode())
            {
                MGSetRenderInfo(800.0f, 4.0f, Float(131070));
                MGScisioringForce(1);
            }
            else
            {
                MGSetRenderInfo(800.0f, 5.0f, Float(131070));
                MGScisioringForce(0);
            }
        }
        w.edExchangeInfo.chara = w.edChara.as<CCharacter>();
        w.edExchangeInfo.word0C = w.editGround.address;
        w.edExchangeInfo.word18 = w.talkCamera.address;
        w.edExchangeInfo.word10 = w.edIbox0Model;
        w.edExchangeInfo.word14 = g_SystemEffect.address;
        EdSetFlag();
        edEventInfo().nowTime = w.editNowTime;
        w.editGround->focusPart = -1;
        Pointer<CSaveData> configData(CSaveData_GetConfigData(w.saveDataPtr));
        if (configData->messageSpeed)
            editMes1().textSpeedNormal = 0.6f;
        else
            editMes1().textSpeedNormal = 0.3f;
        int gameMode = w.gameMode;
        if (gameMode == 12)
        {
            w.edInterior = 1;
            int editInLoop = EditInLoop();
            if (editInLoop)
            {
                if (editInLoop == 99)
                {
                    EditExit();
                    return 1;
                }
                sceGsSyncV();
                sceGsSyncV();
                sceGsSyncV();
                sceGsSyncV();
                w.simpleEvent = 0;
                LoadScript();
                intRect->x = 0;
                intRect->y = 0;
                intRect->w = 10240;
                intRect->h = 3584;
                MGFillBox(intRect, 0, 0, 0, 128);
                MGEndFrame();
                CTextureManager_DeleteTextureBlock(TexManager, 15);
                edNPCBuffer().used = 0;
                edVillagerBuffer().used = 0;
                InitWorkBuffer();
                EdSelectVillager(EdVillagerInfo, w.editNowTime, w.editMapList);
                EdInitVilager(EdVillagerInfo, w.edExchangeInfo.word0C, 0);
                EdInitVilagerPosition(EdVillager, EdVillagerInfo, w.editGround, 0);
                MGBeginFrame();
                intRect2->x = 0;
                intRect2->y = 0;
                intRect2->w = 10240;
                intRect2->h = 3584;
                MGFillBox(intRect2, 0, 0, 0, 128);
                if (EdSearchEvent(frame + 0x50, EdInteriorName, w.edDoorObjects, w.editNowTime))
                {
                    sceVu0CopyVector(fix_chara_pos.address, frame + 0x60);
                    sceVu0CopyVector(fix_chara_rot.address, frame + 0x80);
                    sceVu0CopyVector(fix_camera_pos.address, frame + 0x70);
                }
                Pointer<CMainChara> edChara = w.edChara;
                callAt<void>(edChara->chara.vtable->setPositionPtr, int(edChara.address), int(fix_chara_pos.address));
                Float f2 = fixCharaRot().y + 3.141592f;
                if (f2 > 3.141592f)
                    f2 -= 6.283184f;
                Pointer<CMainChara> edChara2 = w.edChara;
                callAt<void>(edChara2->chara.vtable->setRotationXyz, int(edChara2.address), Float(fixCharaRot().x), Float(f2), Float(fixCharaRot().z));
                CCameraFollow_FollowOff(MainCamera);
                CCamera_SetPos(MainCamera, fix_camera_pos);
                CCamera_SetRef2(MainCamera, fixCharaPos().x, 14.0f + fixCharaPos().y, fixCharaPos().z);
                CCameraFollow_Step(MainCamera, -1);
                CCamera_GetDir(MainCamera, frame + 0xb0);
                Float angleH = CCamera_GetAngleH(MainCamera);
                CCameraFollow_FollowOn(MainCamera);
                CCameraFollow_SetAngleSoon(MainCamera, angleH);
                Pointer<CMainChara> edChara3 = w.edChara;
                callAt<void>(edChara3->chara.vtable->clothStep, int(edChara3.address), int(-1), Float(angleH));
                sceGsSyncV();
                sceGsSyncV();
                EdInitSoundSrc();
                PlayAmbient(w.editNowTime);
                EdSetAmbientVol(1.0f);
                int edBeforeInBgm = w.edBeforeInBgm;
                if (edBeforeInBgm >= 0)
                    SndBgmLoad(edBeforeInBgm);
                sceGsSyncV();
                sceGsSyncV();
                EdFadeIn(64, 0.0f, 0.0f, 0.0f);
                w.gameMode = 1;
                if (int(*EdInteriorDoorSound) >= 0)
                {
                    SndSetCamera(MainCamera);
                    EdDoorCloseSe(*EdInteriorDoorSound, fix_chara_pos);
                }
                if (w.mapNo < 5)
                    EdWalkToEditMes(60);
                int outsideNo = edEventInfo().outsideNo;
                if (outsideNo >= 0)
                    RunEvent(outsideNo, 0);
            }
            return 0;
        }
        w.edInterior = 0;
        if (w.edMapNoFlag)
        {
            if (!w.edMapListTopSet)
            {
                w.edMapListTop = 0;
                w.edMapListTopSet = 1;
            }
            if (!w.edMapListCursorSet)
            {
                w.edMapListCursor = 0;
                w.edMapListCursorSet = 1;
            }
            if (!w.edListUnusedSet)
            {
                w.edListUnused = 0;
                w.edListUnusedSet = 1;
            }
            for (int i = 0; turn(i < 64); i++)
                menu_2->names[i] = *Pointer<uint32_t>(*interior_name + i * 4);
            int i;
            for (i = 0; turn(*Pointer<uint8_t>(menu_2->names[i])); i++)
            {
            }
            CGamePad_SetAutoRepeat(GamePad, 20480, 20, 5);
            if (CGamePad_Down(GamePad, 16384))
                w.edMapListCursor++;
            if (CGamePad_Down(GamePad, 4096))
                w.edMapListCursor--;
            if (w.edMapListCursor < 0)
                w.edMapListCursor = 0;
            if (w.edMapListCursor >= i)
                w.edMapListCursor = i - 1;
            w.edMapListTop = 0;
            int edMapListCursor = w.edMapListCursor;
            if (edMapListCursor >= 14)
                w.edMapListTop = edMapListCursor - 13;
            *Pointer<uint64_t>(frame + 0x3e8) = *Pointer<uint64_t>(0x2a1f68);
            debugFont().textLen = 0;
            for (int edMapListTop = w.edMapListTop; turn(edMapListTop < w.edMapListTop + 14); edMapListTop++)
            {
                int sprintf2 = sprintf(int(debugFont().textLen + DebugFont_3.address + 28), int(0x29aad8 /* "%s %s\n" */), int(*Pointer<uint32_t>(((uint32_t(edMapListTop ^ w.edMapListCursor) < 1) << 2) + (frame + 0) + 1000)), int(menu_2->names[edMapListTop]));
                debugFont().textLen += sprintf2;
            }
            CTextureManager_ReloadTexture(TexManager, GetVif1Packet(), 31);
            CDebugFont_Draw(DebugFont_3);
            if (CGamePad_Down(GamePad, 32))
            {
                Float f2 = w.editNowTime / 3.0f;
                fptosi(f2);
                int fptosi2 = fptosi(f2);
                EdMapJump(fptosi2, menu_2->names[w.edMapListCursor]);
                w.gameMode = 12;
                do
                {
                } while (turn(ReadBGSync()));
                strcpy(interior_map_name.address, menu_2->names[w.edMapListCursor]);
                EditInInit(w.editNowTime, interior_map_name);
            }
            if (CGamePad_On(GamePad, 256) && CGamePad_On(GamePad, 2048))
                return 1;
            return 0;
        }
        if (uint32_t(gameMode) < 17)
        {
            jumpTable();
            switch (gameMode)
            {
            case 0:
            case 9:
            case 10:
            case 12:
            case 13:
            case 15:
                break;
            case 1:
                if (w.edFrames > 0)
                    MainMode();
                MainEditMode();
                if (!EdCheckViewMode())
                    w.talkCamera = MainCamera.as<decomp::CCamera>();
                else
                    w.talkCamera = ViewCamera.as<decomp::CCamera>();
                if (!EdCheckViewMode())
                {
                    Pointer<decomp::CCamera> talkCamera = w.talkCamera;
                    callAt<void>(talkCamera->vtable->step, int(talkCamera.address), 1);
                }
                if (w.edFadeEventPending)
                {
                    w.gotoReturnMenu = 0;
                    if (EdFadeOutCheck())
                    {
                        int edFadeEventPending = w.edFadeEventPending;
                        if (edFadeEventPending < 0)
                            EdExitLoop();
                        else
                        {
                            RunEvent(edFadeEventPending, 0);
                            EdFadeIn(60, 0.0f, 0.0f, 0.0f);
                        }
                        w.edFadeEventPending = 0;
                    }
                }
                break;
            case 2:
            {
                w.talkCamera = TalkCamera.as<decomp::CCamera>();
                TalkMode();
                MainEditMode();
                Pointer<decomp::CCamera> talkCamera = w.talkCamera;
                callAt<void>(talkCamera->vtable->step, int(talkCamera.address), 1);
                w.drawNpcCursor = 0;
                w.drawClock = 0;
                break;
            }
            case 3:
            {
                if (w.edLoadFrames < 140)
                    ReadBG();
                for (int i = 0; turn(i < 10); i++)
                {
                    int n = (EdVillager + i).address;
                    if (CNPCharacter_CheckDraw(n))
                        CNPCharacter_Step(n);
                    else
                        EdVillager[i].on = 0;
                }
                if (w.edLoadFrames == 140)
                {
                    edVillagerBuffer().used = 0;
                    StartReadBG();
                    EdSelectVillager(EdVillagerInfo, w.editNowTime, w.editMapList);
                    EdInitVilager(EdVillagerInfo, w.editGround, w.edVillagerPick);
                }
                w.talkCamera = MainCamera.as<decomp::CCamera>();
                Pointer<CMainChara> edChara = w.edChara;
                Pointer<FVector3>(callAt<int>(edChara->chara.vtable->getVelocity, int(edChara.address)))->y = 0.0f;
                Pointer<CMainChara> edChara2 = w.edChara;
                edChara2->chara.motionNo = 0;
                edChara2->chara.motionFlags = 0;
                edChara2->chara.motionOverride = -1.0f;
                Pointer<CMainChara> edChara3 = w.edChara;
                callAt<void>(edChara3->chara.vtable->step, int(edChara3.address));
                Pointer<CMainChara> edChara4 = w.edChara;
                callAt<void>(edChara4->chara.vtable->clothStep, int(edChara4.address), 0);
                Pointer<CMainChara> edChara5 = w.edChara;
                callAt<void>(edChara5->chara.vtable->shadowStep, int(edChara5.address));
                MainEditMode();
                w.edLoadFrames--;
                Pointer<decomp::CCamera> talkCamera = w.talkCamera;
                callAt<void>(talkCamera->vtable->step, int(talkCamera.address), 1);
                if (w.edLoadFrames < 0)
                {
                    do
                    {
                    } while (turn(ReadBGSync()));
                    for (int i = 54; turn(i < 64); i++)
                        CTextureManager_DeleteTextureBlock(TexManager, i);
                    CTextureManager_CleanUpBuffer(TexManager);
                    for (int i = 0; turn(i < 10); i++)
                    {
                        Pointer<ReadBGRequest> readBGFile(GetReadBGFile(i));
                        if (readBGFile)
                        {
                            int n = i * 33;
                            int n2 = n * 160 + EdVillager.address;
                            EdLoadVillager2(readBGFile->data, n2 + 5192, n2, EdVillagerBuffer);
                        }
                    }
                    EdInitVilagerPosition(EdVillager, EdVillagerInfo, w.editGround, 0);
                    w.edLoadFrames = 0;
                    w.gameMode = 1;
                    EdFadeIn(64, 0.0f, 0.0f, 0.0f);
                }
                break;
            }
            case 4:
            {
                CGamePad_SetAutoRepeat(GamePad, 61440, 20, 5);
                w.talkCamera = EditCamera.as<decomp::CCamera>();
                MainEditMode();
                EditMode();
                Pointer<decomp::CCamera> talkCamera = w.talkCamera;
                callAt<void>(talkCamera->vtable->step, int(talkCamera.address), 1);
                CEditGround_EditAreaClip(w.editGround, w.talkCamera, -1.0f);
                if (w.edFadeEventPending)
                {
                    w.gotoReturnMenu = 0;
                    if (EdFadeOutCheck())
                    {
                        RunEvent(w.edFadeEventPending, 0);
                        EdFadeIn(60, 0.0f, 0.0f, 0.0f);
                        w.edFadeEventPending = 0;
                    }
                }
                break;
            }
            case 5:
            case 7:
                w.drawClock = 0;
                MGFlipWaitVSync(1);
                CEditGround_EditAreaClip(w.editGround, w.talkCamera, -1.0f);
                break;
            case 6:
                if (EditMenuLoop())
                {
                    w.gameMode = 4;
                    w.edCursorPart = -1;
                    int mode2 = w.editMenuStatus.mode;
                    if (mode2 != 5)
                    {
                        if (mode2 != 3)
                        {
                            if (!mode2)
                                w.edCursorPart = w.editMenuStatus.part;
                        }
                        else
                            w.edCursorPart = -1;
                    }
                    else
                        FadeOutToEvent(w.editMenuStatus.atla + 200, 0);
                    EdExitMenu();
                    return 0;
                }
                break;
            case 8:
                CTextureManager_ReloadTexture(TexManager, GetVif1Packet(), 16);
                w.mapEscape = -1;
                EditPartsObjectOnOff();
                if (EdMenuMode())
                {
                    w.gameMode = 1;
                    EdExitMenu();
                    int mapEscape = w.mapEscape;
                    if (mapEscape >= 0)
                    {
                        MapJump(mapEscape, -1);
                        edEventInfo().iArgs[0] = w.mapEscape;
                        RunSystemEvent(2, w.talkCamera);
                        w.mapEscape = -1;
                    }
                    EdInitVillagerOnOff(EdVillager, EdVillagerInfo, w.editGround);
                    return 0;
                }
                break;
            case 11:
            {
                if (w.edFadeFrames == 156)
                    EdMapJump(EdGetTime(w.editNowTime), interior_map_name);
                if (w.edFadeFrames < 156)
                    ReadBG();
                if (w.doorOpen)
                    w.talkCamera = MainCamera.as<decomp::CCamera>();
                OpenDoorMode();
                MainEditMode();
                w.edFadeFrames--;
                Pointer<decomp::CCamera> talkCamera = w.talkCamera;
                callAt<void>(talkCamera->vtable->step, int(talkCamera.address), 1);
                if (w.edFadeFrames == 100 && int(*EdInteriorDoorSound) >= 0)
                {
                    Pointer<CMainChara> edChara = w.edChara;
                    callAt<void>(edChara->chara.vtable->getPositionPtr, int(edChara.address), int(frame + 0xc0));
                    EdDoorOpenSe(*EdInteriorDoorSound, frame + 0xc0);
                }
                if (w.edFadeFrames < 150 && EdFadeOutCheck())
                    w.edFadeFrames = -1;
                if (w.edFadeFrames < 0)
                {
                    w.edFadeFrames = 0;
                    w.gameMode = 12;
                    EdStopSoundSrc();
                    EdSetAmbientVol(0.3f);
                    SndStep();
                    w.edBeforeInBgm = SndGetBgmNo();
                    if (w.mainModeRunning == 5)
                        w.edBeforeInBgm = 0;
                    w.edBgmFade = w.edBgmFade >> 1;
                    if (w.edBgmFade <= 0)
                        w.edBgmFade = 1;
                    if (edEventInfo().mapJumpBgmStop)
                        SndBgmFadeOutStop();
                    SndStep();
                    intRect3->x = 0;
                    intRect3->y = 0;
                    intRect3->w = 10240;
                    intRect3->h = 3584;
                    MGFillBox(intRect3, 0, 0, 0, 128);
                    MGEndFrame();
                    for (int i = 0; turn(i < 10); i++)
                        CTextureManager_DeleteTextureBlock(TexManager, i + 54);
                    CTextureManager_CleanUpBuffer(TexManager);
                    do
                    {
                    } while (turn(ReadBGSync()));
                    sceGsSyncV();
                    EdSelectVillager(EdVillagerInfo, w.editNowTime, w.editMapList);
                    EditInInit(w.editNowTime, interior_map_name);
                    MGBeginFrame();
                    intRect4->x = 0;
                    intRect4->y = 0;
                    intRect4->w = 10240;
                    intRect4->h = 3584;
                    MGFillBox(intRect4, 0, 0, 0, 128);
                    CMenuItemStep_CheckItemVolume(ItemVolumeStep);
                    return 0;
                }
                break;
            }
            case 14:
            {
                w.talkCamera = EventCamera.as<decomp::CCamera>();
                MainEditMode();
                EventMode();
                VillagerCollision();
                EdEventNPCStep();
                Pointer<decomp::CCamera> talkCamera = w.talkCamera;
                callAt<void>(talkCamera->vtable->step, int(talkCamera.address), 1);
                w.drawNpcCursor = 0;
                w.drawClock = 0;
                w.gotoReturnMenu = 0;
                break;
            }
            default:
                w.drawClock = 0;
                MainMode();
                MainEditMode();
                if (!EdCheckViewMode())
                    w.talkCamera = MainCamera.as<decomp::CCamera>();
                else
                    w.talkCamera = ViewCamera.as<decomp::CCamera>();
                if (!EdCheckViewMode())
                {
                    Pointer<decomp::CCamera> talkCamera = w.talkCamera;
                    callAt<void>(talkCamera->vtable->step, int(talkCamera.address), 1);
                }
                break;
            }
        }
        CCamera_GetCameraMatrix(w.talkCamera, frame + 0xd0);
        CCamera_GetPos(w.talkCamera, frame + 0x110);
        MGSetViewMatrix2(frame + 0xd0, frame + 0x110);
        int gameMode2 = w.gameMode;
        if (gameMode2 != 4 && gameMode2 != 5 && gameMode2 != 10)
        {
            if (w.edViewTimer > 0)
                CEditGround_EditAreaClip(w.editGround, w.talkCamera, -1.0f);
            else
                CEditGround_EditAreaClip(w.editGround, w.talkCamera, Float(20000));
        }
        int gameMode3 = w.gameMode;
        if (uint32_t(gameMode3) < 17)
        {
            jumpTable();
            switch (gameMode3)
            {
            case 3:
            case 5:
            case 7:
            case 9:
            case 10:
            case 11:
                break;
            case 4:
                w.edDrawSwitches[2] = 0;
                w.edDrawSwitches[3] = 1;
                w.edDrawSwitches[4] = 0;
                w.edDrawSwitches[0] = 1;
                w.edDrawSwitches[1] = 1;
                MainDraw();
                goto L1;
            case 6:
            case 8:
                ClsMes_MakeMesWin(EditNameMes, -1);
                EdFadeInOut();
                goto L1;
            case 12:
            case 13:
            case 15:
                goto L1;
            default:
                w.edDrawSwitches[2] = 1;
                w.edDrawSwitches[3] = 0;
                w.edDrawSwitches[4] = 1;
                w.edDrawSwitches[0] = 0;
                if (w.edViewTimer < 11)
                    w.edDrawSwitches[1] = 0;
                break;
            }
            MainDraw();
        }
    L1:
        CheckKeyLock();
        if (w.gameMode == 1)
        {
            Pointer<CMainChara> edChara = w.edChara;
            callAt<void>(edChara->chara.vtable->getPositionPtr, int(edChara.address), int(frame + 0x120));
        }
        else
            sceVu0CopyVector(frame + 0x120, *ECursorFrame + 544);
        if ((w.edDebugMove > 0 || w.mapNo < 5) && EdPadDown(256, 2) && !EdCheckViewMode() && !w.edStopDay)
        {
            int gameMode4 = w.gameMode;
            if (gameMode4 == 1)
            {
                w.edViewTimer = 30;
                w.gameMode = 4;
                CCameraFollow_SetAngleSoon(EditCamera, CCameraFollow_GetAngle(MainCamera));
                CCamera_GetPos(MainCamera, frame + 0x130);
                CCamera_SetPos(EditCamera, frame + 0x130);
                CCamera_GetRef(MainCamera, frame + 0x130);
                CCamera_SetRef(EditCamera, frame + 0x130);
                Pointer<CMainChara> edChara = w.edChara;
                callAt<void>(edChara->chara.vtable->getPositionPtr, int(edChara.address), int(frame + 0x130));
                w.edAngle = 0;
                w.edAngleWas = 0;
                w.edAngleNow = 0.0f;
                Pointer<CMainChara> edChara2 = w.edChara;
                callAt<void>(edChara2->chara.vtable->getPositionPtr, int(edChara2.address), int(frame + 0x130));
                CFrame_SetPosition(*ECursorFrame, frame + 0x130);
                sceVu0CopyVector(NowPartsCursorPos.address, *ECursorFrame + 544);
                sceVu0CopyVector(NowCursorPos.address, *ECursorFrame + 544);
                sceVu0CopyVector(NextCursorPos.address, *ECursorFrame + 544);
                w.nowFocusParts = nullptr;
                w.edPartsWas = 0;
                w.partsNameNum = -1;
                w.drawPartsNameCount = 30;
                w.editMenuStatus.mode = -1;
                w.editMenuStatus.part = -1;
                w.edCursorPart = -1;
            }
            else if (gameMode4 == 4 && !CEditGround_CheckEffect(w.editGround))
            {
                w.edViewTimer = 30;
                CGamePad_AutoRepeatOff(GamePad);
                if (CheckEditToWalk(frame + 0x130))
                {
                    w.gameMode = 1;
                    Pointer<CMainChara> edChara = w.edChara;
                    callAt<void>(edChara->chara.vtable->setPositionPtr, int(edChara.address), int(frame + 0x130));
                    CCameraFollow_SetAngleSoon(MainCamera, CCameraFollow_GetAngle(EditCamera));
                    CCamera_GetPos(EditCamera, frame + 0x130);
                    CCamera_SetPos(MainCamera, frame + 0x130);
                    CCamera_GetRef(EditCamera, frame + 0x130);
                    CCamera_SetRef(MainCamera, frame + 0x130);
                    int i = 0;
                    Pointer<SaveGround> grdData(CSaveData_GetGrdData(w.saveDataPtr, w.mapNo));
                    if (grdData && !grdData->requestEvent)
                    {
                        for (int i2 = 0; turn(i2 < 24); i2++)
                        {
                            if (g_EditPartsInfo->requests[i2])
                                i++;
                        }
                        if (i == editPartsInfo().goalCount)
                            FadeOutToEvent(131, 9);
                    }
                    if (w.mapNo == 1 && !CSaveData_GetGameFlag(w.saveDataPtr, 20) && editPartsInfo().requests[16])
                        FadeOutToEvent(11, 10);
                }
                EdInitVilagerPosition(EdVillager, EdVillagerInfo, w.editGround, frame + 0x130);
            }
        }
        if (w.edViewTimer > 0)
            CCamera_SetSpeed(EditCamera, 10.0f);
        else
            CCamera_SetSpeed(EditCamera, 8.0f);
        if (w.edViewTimer < 0)
            w.edViewTimer = 0;
        w.edViewTimer--;
        int gameMode4 = w.gameMode;
        if (gameMode4 == 5 || gameMode4 == 7)
        {
            int texture2 = CTextureManager_GetTexture2(TexManager, 0x29aae0 /* "frame_image" */, -1);
            int edInitModeFinish = EdInitModeFinish(w.talkCamera, texture2);
            if (edInitModeFinish)
                w.gameMode = edInitModeFinish;
        }
        EdSaveFrameImageTask();
        if (w.gameMode == 4)
        {
            EdStopSoundSrc();
            if ((EdPadDown(16, 2) || EdPadDown(32, 2)) && EdInitMenu(1))
            {
                w.edCursorPart = -1;
                w.gameMode = 5;
                SndSePlay(1, -1, 0);
            }
        }
        if (w.gameMode == 1 && (EdPadDown(16, 1) || w.gotoMenu || (!SystemMesCheck() && EdCheckItemOver())))
        {
            int n = 2;
            int gotoMenu = w.gotoMenu;
            if (gotoMenu)
            {
                n = gotoMenu;
                w.gotoMenu = 0;
            }
            if (EdInitMenu(n))
            {
                if (EdCheckItemOver())
                {
                    if (w.edFrames >= 11)
                        SndSePlay(1, -1, 0);
                }
                else
                    SndSePlay(1, -1, 0);
                w.gameMode = 7;
            }
        }
        if (!w.edModeUnusedSet)
        {
            w.edModeUnused = 0;
            w.edModeUnusedSet = 1;
        }
        int gameMode5 = w.gameMode;
        if (gameMode5 != 6 && gameMode5 != 4 && w.edFrames >= 11)
        {
            CCamera_GetPos(w.talkCamera, vector);
            CCamera_GetDir(w.talkCamera, frame + 0x150);
            Float x4 = vector->x;
            Float f2 = Float(550);
            boxCorners->minX = x4 - f2;
            Float y4 = vector->y;
            boxCorners->minY = y4 - f2;
            Float z = vector->z;
            boxCorners->minZ = z - f2;
            boxCorners->minW = 1.0f;
            boxCorners->maxX = f2 + x4;
            boxCorners->maxY = f2 + y4;
            boxCorners->maxZ = f2 + z;
            boxCorners->maxW = 1.0f;
            int nearParts = CEditGround_GetNearParts(w.editGround, frame + 0x180, 64, boxCorners, 0);
            for (int i = 0; turn(i < nearParts); i++)
            {
                if (*Pointer<uint32_t>(*Pointer<uint32_t>(i * 4 + (frame + 0) + 384) + 280) == 2 && w.editGround->waterOff)
                    *Pointer<uint32_t>(i * 4 + (frame + 0) + 384) = 0;
            }
            if (w.soundOffCount <= 0)
                EdSetSoundSrcVol(w.editNowTime, frame + 0x180, nearParts, vector, frame + 0x150);
        }
        if (w.edStopDay && w.edViewTimer <= 0 && RunEvent(132, w.talkCamera))
            w.edStopDay = 0;
        if (!w.edEventClearDelaySet)
        {
            w.edEventClearDelay = 0;
            w.edEventClearDelaySet = 1;
        }
        if (CGamePad_Down2(GamePad, 128))
        {
            w.edEventClearDelay = 4;
            EdEventAllClear();
            w.simpleEvent = 0;
        }
        w.edEventClearDelay--;
        if (w.edEventClearDelay < 0)
            w.edEventClearDelay = 0;
        if (w.edEventClearDelay == 1)
            w.startEvent = 150;
        if (w.gameMode != 14)
        {
            Pointer<CMainChara> edChara = w.edChara;
            if (edChara->word11D0 && w.edFrames >= 11)
            {
                int eventNo = edChara->eventNo;
                if (eventNo > 0)
                {
                    RunEvent(eventNo, w.talkCamera);
                    w.edChara->eventNo = 0;
                }
            }
        }
        if (*EdDebugEventEnable && (w.startEvent > 0 || w.startSystemEvent > 0))
        {
            CCamera_GetPos(w.talkCamera, frame + 0x380);
            CCamera_GetRef(w.talkCamera, frame + 0x390);
            CCameraFollow_FollowOff(EventCamera);
            CCamera_SetPos(EventCamera, frame + 0x380);
            CCamera_SetRef(EventCamera, frame + 0x390);
            CCameraFollow_Step(EventCamera, -1);
            int startSystemEvent = w.startSystemEvent;
            if (startSystemEvent > 0)
            {
                if (EdEventInit(startSystemEvent, EdWorkBuffer, w.edSystemEventData))
                {
                    EdInitMesParam();
                    w.gameMode = 14;
                }
            }
            else
            {
                if (EdEventInit(w.startEvent, EdWorkBuffer, w.edEventData))
                {
                    EdInitMesParam();
                    w.gameMode = 14;
                    CMenuItemStep_CheckItemVolume(ItemVolumeStep);
                }
                if (edEventInfo().result == 9)
                {
                    EdInitMesParam();
                    w.gameMode = 2;
                    w.simpleEvent = 0;
                    CMenuItemStep_CheckItemVolume(ItemVolumeStep);
                }
            }
            w.startEvent = -1;
            w.startSystemEvent = -1;
        }
        else
            w.simpleEvent = 0;
        PauseOffCheck();
        if (uint32_t(w.gameMode - 9) < 2 && EdPadDown(2048, 65535))
        {
            w.gameMode = w.edReturnMode;
            DoEdSePlay(2, -1);
            PlayTimeCountFlag(1);
        }
        else if (w.gotoReturnMenu)
        {
            int gameMode6 = w.gameMode;
            if (gameMode6 != 1 && gameMode6 != 16)
            {
                if (gameMode6 == 4)
                {
                    w.edReturnMode = gameMode6;
                    w.gameMode = 10;
                    DoEdSePlay(1, -1);
                    PlayTimeCountFlag(0);
                }
            }
            else
            {
                w.edReturnMode = gameMode6;
                w.oldGameMode = gameMode6;
                w.gameMode = 9;
                DoEdSePlay(1, -1);
                PlayTimeCountFlag(0);
            }
        }
        w.gotoReturnMenu = 0;
        if (!w.edJumpResultSet)
        {
            w.edJumpResult = 0;
            w.edJumpResultSet = 1;
        }
        if (w.gotoDungeon && !w.edExitDelay)
        {
            int edNowMap = w.edNowMap;
            w.mainDungeon = edNowMap;
            MapJump(edNowMap + 200, -1);
            w.edExitDelay = 1;
            w.edJumpResult = 1;
        }
        w.edFramesSinceJump = 0;
        if (w.editExitLoop)
        {
            EditExit();
            return 1;
        }
        int edExitDelay = w.edExitDelay;
        if (edExitDelay == 1)
        {
            EditExit();
            return w.edJumpResult;
        }
        w.edExitDelay = edExitDelay - 1;
        if (w.edExitDelay < 0)
            w.edExitDelay = 0;
        SndStep();
        w.edFrames++;
        w.edFramesSinceJump++;
        w.soundOffCount--;
        if (w.soundOffCount < 0)
            w.soundOffCount = 0;
        debugFont().textLen = 0;
        if (CGamePad_On(GamePad, 32))
            cat_end();
        return 0;
    }
    DC_WAITS(0x1797e0);

    // void MainMode(): the town's walk mode set (gameMode) and run.
    DC_FUNCTION(0x17dd10, "MainMode__Fv", void, MainMode, ())
    {
        world().edChara = MainChara;
        MoveChara();
    }

    // void TalkMode(): the town's talk mode: the talk camera, the villager's message, the menu asked for.
    DC_FUNCTION(0x17e770, "TalkMode__Fv", void, TalkMode, ())
    {
        Frame<0x50> frame;
        Pointer<FVector3> vector3(frame + 0x30);
        World &w = world();
        int n = *talk_villager;
        if (n < 0 || n >= 10)
        {
            w.gameMode = 1;
            return;
        }
        Pointer<CMainChara> edChara = w.edChara;
        edChara->chara.motionNo = 0;
        edChara->chara.motionFlags = 0;
        edChara->chara.motionOverride = -1.0f;
        vector3->x = 0.0f;
        vector3->y = 0.0f;
        vector3->z = 0.0f;
        Pointer<CMainChara> edChara2 = w.edChara;
        callAt<void>(edChara2->chara.vtable->setVelocity, int(edChara2.address), int(vector3.address));
        Pointer<CMainChara> edChara3 = w.edChara;
        callAt<void>(edChara3->chara.vtable->step, int(edChara3.address));
        Pointer<CMainChara> edChara4 = w.edChara;
        callAt<void>(edChara4->chara.vtable->shadowStep, int(edChara4.address));
        Pointer<CMainChara> edChara5 = w.edChara;
        callAt<void>(edChara5->chara.vtable->clothStep, int(edChara5.address), 0);
        for (int i = 0; turn(i < 10); i++)
        {
            EdVillager[i].fadeStepOnce = 128;
            EdVillager[i].shown = 0;
        }
        int edTalkMode = EdTalkMode(w.edChara, TalkCamera, 0, frame + 0x4c);
        if (!edTalkMode)
        {
            for (int i = 0; turn(i < 10); i++)
            {
                int n2 = i * 33;
                int n3 = n2 * 160 + EdVillager.address;
                CNPCharacter_Step(n3);
                CCharacter_ClothStep(n3, 0);
            }
            return;
        }
        if (edTalkMode == 2)
            w.gotoMenu = 3;
        if (edTalkMode == 3)
            w.gotoMenu = 4;
        if (edTalkMode == 4)
        {
            int n2 = *Pointer<uint32_t>(frame + 0x4c);
            if (n2 > 0)
                RunEvent(n2, w.talkCamera);
        }
        w.gameMode = 1;
        w.talkCamera = MainCamera.as<decomp::CCamera>();
    }

    // void EventMode(): the town's event mode: the event script run, then back to the walk.
    DC_FUNCTION(0x17e970, "EventMode__Fv", void, EventMode, ())
    {
        Frame<0x50> frame;
        Pointer<FVector> vector(frame + 0x30);
        Pointer<FVector> vector2(frame + 0x40);
        World &w = world();
        int edEventMode = EdEventMode(EventCamera, 0);
        if (!edEventMode)
            return;
        int n = edEventMode - 4;
        if (uint32_t(n) < 8)
        {
            jumpTable();
            switch (n)
            {
            case 0:
                GotoInterior(AddressOf(g_EdEventInfo, gap2B0[0]), edEventInfo().interiorNo, 0, 0, edEventInfo().interiorArg);
                return;
            case 1:
                GotoDungeon();
                return;
            case 2:
                return;
            case 3:
                break;
            case 4:
                EdExitLoop();
                return;
            case 5:
                w.gameMode = 2;
                return;
            case 6:
                EdExitLoop();
                return;
            default:
                w.gameMode = 16;
                return;
            }
        }
        w.gameMode = 1;
        if (edEventInfo().resetCamera > 0)
        {
            Pointer<CMainChara> edChara = w.edChara;
            callAt<void>(edChara->chara.vtable->getPositionPtr, int(edChara.address), int(vector.address));
            Pointer<CMainChara> edChara2 = w.edChara;
            callAt<void>(edChara2->chara.vtable->getRotationPtr, int(edChara2.address), int(vector2.address));
            CCameraFollow_FollowOn(MainCamera);
            CCameraFollow_SetAngleSoon(MainCamera, AngleLimit(vector2->y + edEventInfo().resetCameraAngle));
            CCameraFollow_SetFollow(MainCamera, vector->x, vector->y + w.edChara->chara.shopTalkScale - 3.0f, vector->z);
            EdInitCameraParam(MainCamera);
            CCameraFollow_Step(MainCamera, -1);
        }
        if (edEventInfo().resetCamera < 0)
        {
            CCamera_GetPos(EventCamera, vector);
            CCamera_GetRef(EventCamera, vector2);
            CCameraFollow_FollowOff(MainCamera);
            CCamera_SetPos(MainCamera, vector);
            CCamera_SetRef(MainCamera, vector2);
            CCameraFollow_Step(MainCamera, -1);
            CCameraFollow_Step(MainCamera, 1);
            CCameraFollow_FollowOn(MainCamera);
            CCameraFollow_SetHeight(MainCamera, vector->y - vector2->y);
            CCameraFollow_SetFollow(MainCamera, vector2->x, vector2->y, vector2->z);
            uint64_t fptodp2 = fptodp(vector->x - vector2->x);
            CCameraFollow_SetAngleSoon(MainCamera, dptofp(atan2(fptodp2, fptodp(vector->z - vector2->z))));
            CCameraFollow_Step(MainCamera, -1);
            CCameraFollow_Step(MainCamera, 1);
        }
        int fadeoutEvent = edEventInfo().fadeoutEvent;
        if (fadeoutEvent >= 0)
            FadeOutToEvent(fadeoutEvent, 0);
        w.editGround->clipDist = -1.0f;
    }
    DC_WAITS(0x17e970);

    // void OpenDoorMode(): the town's door mode: a door opened, then the way in.
    DC_FUNCTION(0x17e650, "OpenDoorMode__Fv", void, OpenDoorMode, ())
    {
        Frame<0x20> frame;
        Pointer<FVector3> vector3(frame + 0x10);
        World &w = world();
        vector3->x = 0.0f;
        vector3->y = 0.0f;
        vector3->z = 0.0f;
        Pointer<CMainChara> edChara = w.edChara;
        callAt<void>(edChara->chara.vtable->setVelocity, int(edChara.address), int(vector3.address));
        Pointer<CMainChara> edChara2 = w.edChara;
        callAt<void>(edChara2->chara.vtable->step, int(edChara2.address));
        Pointer<CMainChara> edChara3 = w.edChara;
        callAt<void>(edChara3->chara.vtable->shadowStep, int(edChara3.address));
        Pointer<CMainChara> edChara4 = w.edChara;
        callAt<void>(edChara4->chara.vtable->clothStep, int(edChara4.address), 0);
        if (!w.doorOpen)
            return;
        Pointer<CMainChara> edChara5 = w.edChara;
        callAt<void>(edChara5->chara.vtable->setPositionPtr, int(edChara5.address), int(fix_chara_pos.address));
        Pointer<CMainChara> edChara6 = w.edChara;
        callAt<void>(edChara6->chara.vtable->setRotationXyz, int(edChara6.address), Float(fixCharaRot().x), Float(fixCharaRot().y), Float(fixCharaRot().z));
        CCamera_SetPos(MainCamera, fix_camera_pos);
        CCamera_SetRef2(MainCamera, fixCharaPos().x, 14.0f + fixCharaPos().y, fixCharaPos().z);
    }

    // void EditMode(): the town's edit mode (the ground's).
    DC_FUNCTION(0x17de60, "EditMode__Fv", void, EditMode, ())
    {
        World &w = world();
        CEditGround_EffectTask(w.editGround);
        CEditGround_MakePartsBox(w.editGround);
        MoveEditCursor();
        EditPartsObjectOnOff();
    }

    // int FishingDrawCheck(): whether the fishing is drawn (its game mode kept).
    DC_FUNCTION(0x1775c0, "FishingDrawCheck__Fv", int, FishingDrawCheck, ())
    {
        World &w = world();
        int gameMode = w.gameMode;
        if (gameMode == 16)
            return 1;
        if (gameMode == 9 && w.oldGameMode == 16)
            return 1;
        return 0;
    }

    // int GotoDungeon(): the dungeon asked for.
    DC_FUNCTION(0x17ece0, "GotoDungeon__Fv", void, GotoDungeon, ())
    {
        world().gotoDungeon = 1;
    }

    // void PauseOffCheck(): back from the menu once the pause is off.
    DC_FUNCTION(0x1780e0, "PauseOffCheck__Fv", void, PauseOffCheck, ())
    {
        if (!run_event_check())
            return;
        world().gotoReturnMenu = 0;
    }

    // void EdSetCharaCursor(int): the villagers' cursor on or off.
    DC_FUNCTION(0x17cbe0, "EdSetCharaCursor__Fi", void, EdSetCharaCursor, (int a0))
    {
        world().drawNpcCursor = a0;
    }

    // void EdSetSoundOffCount(int): the sound off count set.
    DC_FUNCTION(0x177760, "EdSetSoundOffCount__Fi", void, EdSetSoundOffCount, (int a0))
    {
        if (a0 >= 11)
            a0 = 10;
        if (a0 < 0)
            a0 = 0;
        world().soundOffCount = a0;
    }

    // void RunEvent(int, CCamera *): an event started (its script, the camera).
    DC_FUNCTION(0x1779f0, "RunEvent__FiP7CCamera", int, RunEvent, (int a0, int a1))
    {
        Frame<0x50> frame;
        World &w = world();
        if (w.startEvent > 0 && !w.simpleEvent)
            return 0;
        if (a1)
        {
            CCamera_GetPos(a1, frame + 0x30);
            CCamera_GetRef(a1, frame + 0x40);
            CCamera_SetPos(EventCamera, frame + 0x30);
            CCamera_SetRef(EventCamera, frame + 0x40);
            CCameraFollow_FollowOff(EventCamera);
            CCamera_SetRoll(EventCamera, 0.0f);
        }
        w.startEvent = a0;
        return 1;
    }

    // void RunSystemEvent(int, CCamera *): a system event started.
    DC_FUNCTION(0x177ac0, "RunSystemEvent__FiP7CCamera", void, RunSystemEvent, (int a0, int a1))
    {
        Frame<0x50> frame;
        World &w = world();
        w.startEvent = -1;
        if (w.startSystemEvent > 0)
            return;
        if (a1)
        {
            CCamera_GetPos(a1, frame + 0x30);
            CCamera_GetRef(a1, frame + 0x40);
            CCamera_SetPos(EventCamera, frame + 0x30);
            CCamera_SetRef(EventCamera, frame + 0x40);
            CCameraFollow_FollowOff(EventCamera);
        }
        w.startSystemEvent = a0;
    }

    // int GetCollision(CCPoly *, CBoxVu0 *): the ground's collision polygons near a box.
    DC_FUNCTION(0x17f3f0, "GetCollision__FP6CCPolyP7CBoxVu0", int, GetCollision, (int a0, int a1))
    {
        Frame<0x30> frame;
        Pointer<FVector> vector(frame + 0x20);
        sceVu0AddVector(vector.address, a1, a1 + 16);
        sceVu0ScaleVector(vector.address, vector.address, 0.5f);
        return CEditGround_PickUpPoly2(world().editGround, a0, vector->x, vector->y, vector->z);
    }

    // void VillagerCollision(): the villagers' collisions with the character.
    DC_FUNCTION(0x17f9a0, "VillagerCollision__Fv", void, VillagerCollision, ())
    {
        Frame<0x120> frame;
        Pointer<FVector> vector(frame + 0x90);
        Pointer<BoxCorners> boxCorners(frame + 0xa0);
        World &w = world();
        int n1_Alloc, collision;
        Float x4, z, y4;
        int npcCollisionOf;
        int npcFootSoundOf;
        Pointer<CCharacter> edChara;
        for (int i = -1; turn(i < 10); i++)
        {
            Pointer<CNPCharacter> nPCharacter(nullptr);
            if (i >= 0)
            {
                int n = i * 33;
                nPCharacter = Pointer<CNPCharacter>(n * 160 + EdVillager.address);
                npcCollisionOf = g_EdEventInfo->npcCollisionOf[i];
                if (!CNPCharacter_CheckDraw(nPCharacter))
                    goto L1;
                callAt<void>(nPCharacter->vtable->getPositionPtr, int(nPCharacter.address), int(vector.address));
                npcFootSoundOf = g_EdEventInfo->npcFootSoundOf[i];
            }
            else
            {
                npcCollisionOf = edEventInfo().npcCollision;
                Pointer<CMainChara> edChara2 = w.edChara;
                callAt<void>(edChara2->chara.vtable->getPositionPtr, int(edChara2.address), int(vector.address));
                npcFootSoundOf = edEventInfo().npcFootSound;
            }
            w.workBuffer->used = 0;
            n1_Alloc = CDataAlloc2_1_Alloc(w.workBuffer, 2000);
            x4 = vector->x;
            boxCorners->maxX = 1.0f + x4;
            boxCorners->minX = x4 - 1.0f;
            z = vector->z;
            boxCorners->maxZ = 1.0f + z;
            boxCorners->minZ = z - 1.0f;
            y4 = vector->y;
            boxCorners->maxY = 10.0f + (1000.0f + y4);
            boxCorners->minY = 10.0f + (y4 - 1000.0f);
            if (i >= 0)
                edChara = Pointer<CCharacter>(nPCharacter.address);
            else
                edChara = w.edChara.as<CCharacter>();
            if (npcFootSoundOf == 1)
                CCharacter_FootSoundEnable(edChara, 0);
            collision = GetCollision(n1_Alloc, boxCorners);
            if (collision >= 201)
                printf(int(0x29ac90 /* "cpoly over!!!! %d\n" */), collision);
            if (collision > 0)
            {
                vector->y += 20.0f;
                if (GetFootPoly(vector, 1000.0f, frame + 0xd0, frame + 0xc0, n1_Alloc, collision, 0))
                {
                    sceVu0CopyVector(vector.address, frame + 0xc0);
                    CCharacter_FootSoundEnable(edChara, npcFootSoundOf);
                    if (npcFootSoundOf == 1)
                        CCharacter_SetFootSoundID(edChara, int16_t(*Pointer<uint16_t>(frame + 0x112)));
                    sceVu0CopyVector(int(AddressOf(edChara, tintColors[0]).address), int(AddressOf(w.editMapList, charaAmbient[0]).address));
                    sceVu0CopyVector(int(AddressOf(edChara, tintColors[4]).address), int(AddressOf(w.editMapList, charaAmbient[1]).address));
                    edChara->tintTarget = -1;
                    edChara->lightDim = 0;
                    int n = int16_t(*Pointer<uint16_t>(frame + 0x114));
                    if (n != 4 && n != 3)
                    {
                        if (n == 2)
                            edChara->lightDim = 1;
                    }
                    else
                        edChara->tintTarget = n - 3;
                }
                else
                    vector->y = 0.0f;
            }
            else
                vector->y = 0.0f;
            if (npcCollisionOf)
            {
                if (i >= 0)
                    callAt<void>(nPCharacter->vtable->setPositionPtr, int(nPCharacter.address), int(vector.address));
                else
                {
                    Pointer<CMainChara> edChara2 = w.edChara;
                    callAt<void>(edChara2->chara.vtable->setPositionPtr, int(edChara2.address), int(vector.address));
                }
            }
        L1:
            ;
        }
    }

    // int CheckEditToWalk(float *): whether a point can be walked to (the ground, the debug move).
    DC_FUNCTION(0x17fd20, "CheckEditToWalk__FPf", int, CheckEditToWalk, (int a0))
    {
        Frame<0x110> frame;
        Pointer<FVector> vector(frame + 0xb0);
        Pointer<BoxCorners> boxCorners(frame + 0xc0);
        Pointer<FVector> vector2(frame + 0xf0);
        Pointer<FVector> vector3(frame + 0x100);
        World &w = world();
        sceVu0CopyVector(vector.address, *ECursorFrame + 544);
        vector->w = 1.0f;
        w.workBuffer->used = 0;
        int n1_Alloc = CDataAlloc2_1_Alloc(w.workBuffer, 1024);
        Float x4 = vector->x;
        boxCorners->maxX = 100.0f + x4;
        boxCorners->minX = x4 - 100.0f;
        Float z = vector->z;
        boxCorners->maxZ = 100.0f + z;
        boxCorners->minZ = z - 100.0f;
        boxCorners->maxY = Float(20000);
        boxCorners->minY = Float(-20000);
        vector->y += 500.0f;
        int pickUpPoly = CEditGround_PickUpPoly(w.editGround, n1_Alloc, boxCorners, 0);
        int n = 1;
        int i = 0;
        for (;;)
        {
            if (i >= 4)
            {
                sceVu0CopyVector(a0, vector.address);
                return n;
            }
            loopTurned();
            sceVu0CopyVector(vector2.address, vector.address);
            if (i == 1)
                vector2->x += 0.1f;
            if (i == 1)
                vector2->z += 0.5976f;
            if (i == 2)
                vector2->x -= 0.581f;
            if (i == 2)
                vector2->z -= 0.2976f;
            if (i == 3)
                vector2->x += 0.351f;
            if (i == 3)
                vector2->z -= 2.6776f;
            sceVu0CopyVector(vector3.address, vector2.address);
            vector3->y -= 1000.0f;
            if (CheckHit(n1_Alloc, pickUpPoly, vector2, vector3, frame + 0xe0, 1, 0) < 0)
                n = 0;
            else if (w.edDebugMove > 0)
            {
                vector->y = 1.0f + asFloat(*Pointer<uint32_t>(frame + 0xe4));
                n = 1;
            }
            else
            {
                Float alt = CEditGround_GetAlt(w.editGround, vector2->x, vector2->y, vector2->z);
                int areaCode = CEditGround_GetAreaCode(w.editGround, vector2->x, vector2->y, vector2->z);
                Float f2 = asFloat(*Pointer<uint32_t>(frame + 0xe4));
                Float f3 = f2 - alt;
                if (f3 < 0.0f)
                    f3 = -f3;
                if (f3 < 0.1f && areaCode >= 0)
                    vector->y = 1.0f + f2;
                else
                    n = 0;
                Pointer<CMapParts> parts2(CEditGround_GetParts(w.editGround, vector->x, vector->y, vector->z));
                if (parts2 && parts2->partsKind == 1)
                {
                    vector->y = 1.0f + asFloat(*Pointer<uint32_t>(frame + 0xe4));
                    n = 1;
                }
            }
            i++;
        }
    }

    // void ParamDraw(): the part in focus's name drawn.
    DC_FUNCTION(0x17c9b0, "ParamDraw__Fv", void, ParamDraw, ())
    {
        Frame<0x80> frame;
        Pointer<IntRect> intRect(frame + 0x50);
        Pointer<IntRect> intRect2(frame + 0x60);
        Pointer<IntRect> intRect3(frame + 0x70);
        World &w = world();
        if (*EdDebugParamDrawOff)
            return;
        CTextureManager_ReloadTexture(TexManager, 0, 20);
        VectorInterpolate(NowCursorPos, NowCursorPos, NextCursorPos, 4.0f, 1);
        nowCursorPos().w = 1.0f;
        MGRotTransPers2D(frame + 0x40, NowCursorPos, 0);
        int n = *Pointer<uint32_t>(frame + 0x44) - 32;
        intRect->x = *Pointer<uint32_t>(frame + 0x40) - 10;
        intRect->y = n;
        intRect->w = 32;
        intRect->h = 32;
        set2DSprite2(0, CTextureManager_GetTexture2(TexManager, 0x29abf8 /* "syst08" */, -1), intRect, 0, 0);
        *Pointer<uint32_t>(frame + 0x40) = 320;
        *Pointer<uint32_t>(frame + 0x44) = 224;
        if (!w.nowFocusParts)
            return;
        if (w.drawPartsNameCount)
            return;
        int partsNameNum = w.partsNameNum;
        if (partsNameNum <= 0)
            return;
        int n2 = 6;
        int n3 = 9;
        int n4 = 20;
        int n5 = 0;
        if (w.languageCode > 0)
        {
            n2 = 12;
            n3 = 18;
            n4 = 10;
        }
        int n6;
        if (partsNameNum < 7)
        {
            n5 = 48;
            n6 = n4 + ((n4 * (n2 - partsNameNum)) >> 1);
        }
        else
            n6 = n4 + ((n4 * (n3 - partsNameNum)) >> 1);
        setbilinear(0);
        int n7 = *Pointer<uint32_t>(frame + 0x44);
        int n8 = *Pointer<uint32_t>(frame + 0x40);
        editNameMes().lines[0].x = n8 + n6;
        editNameMes().lines[0].y = n7 + 14;
        intRect3->x = 0;
        intRect3->y = n5;
        intRect3->w = 220;
        intRect3->h = 48;
        intRect2->x = n8;
        intRect2->y = n7;
        intRect2->w = 220;
        intRect2->h = 48;
        set2DSprite3(0, CTextureManager_GetTexture2(TexManager, 0x29ac00 /* "pnplate" */, -1), intRect2, intRect3, 96);
    }

    // void LoadScript(): the town's event and system event scripts loaded for the map.
    DC_FUNCTION(0x177800, "LoadScript__Fv", void, LoadScript, ())
    {
        Frame<0xc0> frame;
        Pointer<FileSize> fileSize(frame + 0xbc);
        World &w = world();
        edScriptBuffer().used = 0;
        w.edEventData = edScriptBuffer().base + (edScriptBuffer().used << 4);
        sprintf(int(frame + 0xa0), int(0x29a918 /* "_%d.mes" */), int(w.languageCode));
        GetEditDataDir(frame + 0x20);
        GetEditDataDir(frame + 0x60);
        strcat(frame + 0x20, 0x29a920 /* "event.stb" */);
        strcat(frame + 0x60, EditMapName.address);
        strcat(frame + 0x60, frame + 0xa0);
        if (LoadFile2(frame + 0x20, w.edEventData, fileSize, 0))
        {
            CDataAlloc2_1_Alloc(EdScriptBuffer, (fileSize->size >> 4) + 1);
            int n = edScriptBuffer().base + (edScriptBuffer().used << 4);
            if (LoadFile2(frame + 0x60, n, fileSize, 0))
                CDataAlloc2_1_Alloc(EdScriptBuffer, (fileSize->size >> 4) + 1);
            else
                n = 0;
            EdSetEventScript(w.edEventData, n, EdScriptBuffer);
        }
        else
            w.edEventData = 0;
        CDataAlloc2_1_Align64(EdScriptBuffer);
        w.edSystemEventData = edScriptBuffer().base + (edScriptBuffer().used << 4);
        if (LoadFile2(0x29a930 /* "gedit/system/event.stb" */, w.edSystemEventData, fileSize, 0))
        {
            CDataAlloc2_1_Alloc(EdScriptBuffer, (fileSize->size >> 4) + 1);
            return;
        }
        w.edSystemEventData = 0;
    }

    // int EdLoadFile(char *): a town file read into the read buffer.
    DC_FUNCTION(0x177610, "EdLoadFile__FPc", int, EdLoadFile, (int a0))
    {
        World &w = world();
        int packFile = GetPackFile(a0, 0);
        if (packFile)
            return packFile;
        if (!LoadFile2(a0, w.readBuffer, 0, 0))
            return 0;
        return w.readBuffer;
    }

    // void InitWorkBuffer(): the town's work buffers set up.
    DC_FUNCTION(0x177e20, "InitWorkBuffer__Fv", void, InitWorkBuffer, ())
    {
        int used = edNPCBuffer().used;
        int n = edNPCBuffer().base + (used << 4);
        int n2 = edNPCBuffer().size - used;
        edVillagerBuffer().base = n;
        edVillagerBuffer().size = n2;
        edVillagerBuffer().used = 0;
        edWorkBuffer().base = ((n >> 6) + 1) << 6;
        edWorkBuffer().size = n2 - 4;
        edWorkBuffer().used = 0;
        edMenuBuffer().base = world().readBuffer - 0x180000;
        edMenuBuffer().size = 0x3a2e0;
        edMenuBuffer().used = 0;
    }

    // CheckMotionTime(float, float, float): a leaf (no calls).
    DC_FUNCTION(0x177690, "CheckMotionTime__Ffff", int, CheckMotionTime, (Float a0, Float a1, Float a2))
    {
        Float f2 = a0 - a1;
        if (f2 < 0.0f)
            f2 = -f2;
        if (f2 > 1.5f)
            return 0;
        int n = 1;
        if (a2 < a0)
            n = 0;
        if (n)
        {
            n = 1;
            if (a2 >= a1)
                n = 0;
        }
        return n & 255;
    }

    // PlayAmbient(float): it calls EdAmbientPlay.
    DC_FUNCTION(0x177720, "PlayAmbient__Ff", void, PlayAmbient, (Float a0))
    {
        if (world().editMapList->ambientOff)
            return;
        EdAmbientPlay(a0);
    }

    // StopAllSound(): a leaf (no calls).
    DC_FUNCTION(0x177750, "StopAllSound__Fv", void, StopAllSound, ())
    {
    }

    // GetLanguageName(char *): it calls sprintf.
    DC_FUNCTION(0x177790, "GetLanguageName__FPc", void, GetLanguageName, (int a0))
    {
        int languageCode = world().languageCode;
        if (languageCode > 0)
        {
            sprintf(a0, int(0x29a910 /* "_%d" */), languageCode);
            return;
        }
        *Pointer<uint8_t>(a0) = 0;
    }

    // GetEditDataDir(char *): it calls strcpy.
    DC_FUNCTION(0x1777d0, "GetEditDataDir__FPc", void, GetEditDataDir, (int a0))
    {
        strcpy(a0, EditDataDir.address);
    }

    // cat_end(): a leaf (no calls).
    DC_FUNCTION(0x1797b0, "cat_end__Fv", void, cat_end, ())
    {
        int i = 0;
        for (int i2 = 0; turn(i2 < 10); i2++)
            i += i2;
    }
}
