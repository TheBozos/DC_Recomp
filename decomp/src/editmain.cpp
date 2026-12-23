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
        constexpr uint32_t kPad = 0x1cbc540, kWind = 0x1d1b520, kGetNowTime = CSaveData_GetNowTime.address, kSetNowTime = CSaveData_SetNowTime.address,
                           kAddNowTime = CSaveData_AddNowTime.address, kEdGetTime = EdGetTime.address, kCos = cosf.address, kSin = sinf.address,
                           kDown2 = CGamePad_Down2.address, kOn2 = CGamePad_On2.address, kFrameOnOff = FrameOnOff.address;
    }

    // void MainEditMode(): sp + 0x60 the map's wind vector, sp + 0x70 the wind's direction, sp + 0x80 / + 0x90 the
    // frame names; s0 the clock unchanged (then the loops' counter), s1 the hour, s2 an hour key pressed.
    DC_FUNCTION(0x17dea0, "MainEditMode__Fv", void, MainEditMode, ())
    {
        Frame<0xa0> frame;
        Pointer<FVector> wind(frame + 0x60);
        Pointer<FVector> dir(frame + 0x70);
        Pointer<char> name(frame + 0x80);
        Pointer<char> name2(frame + 0x90);
        World &w = world();
        if (!edEventInfo().lightChanged)
            EdSetLightParam(w.editNowTime, w.edDrawSwitches[3], w.editMapList, w.edSky5Frame);
        else
        {
            MGSetPLight(AddressOf(g_EdEventInfo, lights), AddressOf(g_EdEventInfo, lights.colors[0]));
            MGSetAmbient(AddressOf(g_EdEventInfo, lights.ambient));
        }
        CEditGround_StepWater(w.editGround);
        sceVu0CopyVector(wind, AddressOf(w.editMapList, wind));
        if (edEventInfo().wind.w > 0.0f)
            sceVu0CopyVector(wind, AddressOf(g_EdEventInfo, wind));
        Float lXf = CGamePad_GetLXf2(GamePad);
        Float lYf = CGamePad_GetLYf2(GamePad);
        Float angle = CCameraFollow_GetAngle(MainCamera);
        Float cosf2 = lXf * cosf(angle);
        Float sinf2 = cosf2 + lYf * sinf(angle);
        dir->x = wind->x + sinf2;
        cosf2 = lYf * cosf(angle);
        sinf2 = cosf2 - lXf * sinf(angle);
        dir->z = wind->z + sinf2;
        dir->y = wind->y;
        dir->w = 0.0f;
        CWind_SetDir(EdWind, dir);
        CWind_SetVelocity(EdWind, wind->w);
        CWind_Step(EdWind);
        w.edChara->clothWind = kWind;
        for (int i = 0; turn(i < 4); i++)
        {
            callAt<void>(w.edVillagers[i].vtable->step, w.edVillagers + i);
        }
        int objAnime = 0;
        for (;;)
        {
            Pointer<EditMapInfo> editMapList = w.editMapList;
            if (objAnime >= editMapList->objAnimeCount)
                break;
            loopTurned();
            int soundSeq = editMapList->objAnimes[objAnime].word88;
            if (soundSeq <= 0 || !EdGetMapFlag(soundSeq))
                ObjAnimePlay(AddressOf(editMapList, objAnimes[objAnime]));
            objAnime++;
        }
        Float nowTime = CSaveData_GetNowTime(w.saveDataPtr);
        int flag = 1;
        int period = EdGetTime(w.editNowTime);
        Float nowTime2 = CSaveData_GetNowTime(w.saveDataPtr);
        if (w.editNowTime != nowTime2)
            flag = 0;
        CSaveData_SetNowTime(w.saveDataPtr, w.editNowTime);
        if (!w.editModeDayOnStarted)
        {
            w.editModeDayOn = 1;
            w.editModeDayOnStarted = 1;
        }
        Float hours = 0.0011133334f;
        Pointer<CSaveData> configData = CSaveData_GetConfigData(w.saveDataPtr);
        if (!configData->daySpeed)
            hours /= 2.0f;
        if (w.edStopDay)
            hours = 0.0f;
        if (w.editModeDayOn && w.gameMode == 1)
            CSaveData_AddNowTime(w.saveDataPtr, hours);
        if (CGamePad_Down2(GamePad, 16384))
            w.editModeDayOn = !w.editModeDayOn;
        if (w.editNowTime >= 12.0f)
            w.editNowTime = 0.0f;
        if (CGamePad_On2(GamePad, 8192))
            CSaveData_AddNowTime(w.saveDataPtr, 0.021f);
        if (CGamePad_On2(GamePad, 32768))
            CSaveData_AddNowTime(w.saveDataPtr, -0.02f);
        int flag2 = 0;
        if (CGamePad_Down2(GamePad, 4096))
        {
            Float editNowTime = 1.0f + Float(fptosi(w.editNowTime));
            w.editNowTime = editNowTime;
            if (editNowTime >= 12.0f)
                w.editNowTime = 0.0f;
            flag2 = 1;
            CSaveData_SetNowTime(w.saveDataPtr, w.editNowTime);
        }
        w.editNowTime = CSaveData_GetNowTime(w.saveDataPtr);
        if (w.editMapList->timeStop)
        {
            w.editNowTime = 0.0f;
            CSaveData_SetNowTime(w.saveDataPtr, nowTime);
        }
        int period2 = EdGetTime(w.editNowTime);
        if (flag && w.editModeDayOn && period != period2 && !flag2)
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
        int night = EdGetTime(w.editNowTime) == 2;
        if (!w.editModeWindowStarted)
        {
            w.editModeWindow = 0;
            w.editModeWindowStarted = 1;
        }
        int on = 1;
        int on2 = 2;
        if (night)
        {
            on = 2;
            on2 = 1;
        }
        copyBytes(name, "win1", 10);
        copyBytes(name2, "win2", 10);
        for (int i = 0; turn(i < 4); i++)
        {
            Pointer<CFrame> frame2 = w.edBuildParts->frames[i + w.editModeWindow * 168];
            FrameOnOff(frame2, name, on);
            FrameOnOff(frame2, name2, on2);
        }
        w.editModeWindow++;
        if (w.editModeWindow >= 24)
            w.editModeWindow = 0;
        if (!w.editModeTimedStarted)
        {
            w.editModeTimed = 0;
            w.editModeTimedStarted = 1;
        }
        Pointer<EditObjectTimer> editMapList = AddressOf(w.editMapList, objTimers[0]);
        int count = 0;
        while (turn(count < 2))
        {
            if (w.editModeTimed >= w.editMapList->objTimerCount)
                w.editModeTimed = 0;
            int editModeTimed = w.editModeTimed;
            if (editMapList[editModeTimed].name[0])
            {
                int drawFlags = 1;
                Float editNowTime = w.editNowTime;
                Float timeFrom = asFloat(editMapList[editModeTimed].timeFrom);
                Float timeTo = asFloat(editMapList[editModeTimed].timeTo);
                if (!EdCheckTime(editNowTime, timeFrom, timeTo))
                    drawFlags = 2;
                Pointer<CMapParts> parts = editMapList[editModeTimed].parts;
                if (parts)
                    callAt<void>(parts->vtable->frameObjectOnOff, parts, editMapList + editModeTimed, drawFlags, Float(editNowTime), Float(timeFrom), Float(timeTo));
                else
                {
                    Pointer<CFrame> frame2(editMapList[editModeTimed].frame.address);
                    if (frame2)
                    {
                        frame2 = CFrame_SearchFrame(frame2, editMapList + editModeTimed);
                        if (frame2)
                            frame2->attr.drawFlags = drawFlags;
                    }
                }
            }
            count++;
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
        Pointer<uint32_t> values(frame + 0x0);
        Pointer<uint8_t> bytes(frame + 0x60);
        Pointer<char> file(frame + 0xc0);
        Pointer<FrameAttributes> frameAttributes(frame + 0x400);
        Pointer<FrameAttributes> frameAttributes2(frame + 0x460);
        Pointer<char> editDataDir(frame + 0x4c0);
        Pointer<uint32_t> values2(frame + 0x840);
        Pointer<int> packFile(frame + 0x85c);
        World &w = world();
        static constexpr int kMes0[] = {0x29ae78, 0x29ae88, 0x29ae98};
        static constexpr int kMes1[] = {132, 144, 156};
        static constexpr int kSys0[] = {0x29aef0, 0x29af00, 0x29ae08, 0x29ae18, 0x29af10};
        static constexpr int kSys1[] = {0x130, 0x13c, 0x148, 0x154, 0x160};
        uint32_t file2 = 0;
        // GetPackFile(the load buffer, name, 0).
        // CTextureManager::GetTexture(the textures, name, -1).
        int address = dataBuffer().base + (dataBuffer().used << 4);
        CTextureManager_Initialize(TexManager, 16352);
        CTextureManager_SetBuffer(TexManager, address, 320000);
        copyBlock(bytes, 0x2694e0, 96, 32);
        LoadFile("meswin/mes_tex.pak", w.readBuffer, 0);
        wait_now_loading_vsync();
        do
        {
            *Pointer<uint32_t>(values.address + kMes1[int(file2)]) = GetPackFile2(w.readBuffer, kMes0[int(file2)], 0);
            file2++;
        } while (file2 < 3);
        CTextureManager_LoadTextureBlock2(TexManager, -1, bytes);
        copyBlock(file, "gedit/system/esys.pak", 64, 16);
        if (w.languageCode > 0)
            sprintf(file, "gedit/system/esys_%d.pak", w.languageCode);
        LoadFile(file, w.readBuffer, 0);
        wait_now_loading_vsync();
        CTextureManager_EnterIMGFile(TexManager, GetPackFile2(w.readBuffer, "e01t02.img", 0), -1, 0, 0);
        CTextureManager_EnterIMGFile(TexManager, GetPackFile2(w.readBuffer, "cursor.img", 0), -1, 0, 0);
        copyBlock(AddressOf(editLoadTextureFrame, packImages[0]), 0x269580, 768, 32);
        uint32_t file3 = 0;
        do
        {
            *Pointer<uint32_t>(values.address + kSys1[int(file3)]) = GetPackFile2(w.readBuffer, kSys0[int(file3)], 0);
            file3++;
        } while (file3 < 5);
        CTextureManager_LoadTextureBlock2(TexManager, -1, AddressOf(editLoadTextureFrame, packImages[0]));
        wait_now_loading_vsync();
        CFrameAttr_construct(frameAttributes);
        frameAttributes->ownLight = 1;
        w.edNameMarkModel = LoadMDSFile2(GetPackFile2(w.readBuffer, "cursor01.mds", 0), EtcDataBuffer, 0, 0, 0).address;
        CFrame_SetAttr(w.edNameMarkModel, frameAttributes, 1, 512);
        w.edArrowModel = LoadMDSFile2(GetPackFile2(w.readBuffer, "cursor02.mds", 0), EtcDataBuffer, 0, 0, 0).address;
        CFrame_SetAttr(w.edArrowModel, frameAttributes, 1, 512);
        CFrame_SetScale2(w.edArrowModel, 2.5f, 2.5f, 2.5f);
        w.edPointCursorModel = LoadMDSFile2(GetPackFile2(w.readBuffer, "bic.mds", 0), EtcDataBuffer, 0, 0, 0).as<CFrame>();
        CFrame_SetAttr(w.edPointCursorModel, frameAttributes, 1, 512);
        w.edIbox0Model = LoadMDSFile2(GetPackFile2(w.readBuffer, "ibox_0.mds", 0), EtcDataBuffer, 0, 0, 0).as<CFrame>();
        w.edIbox1Model = LoadMDSFile2(GetPackFile2(w.readBuffer, "ibox_1.mds", 0), EtcDataBuffer, 0, 0, 0).as<CFrame>();
        CFrameAttr_construct(frameAttributes2);
        frameAttributes2->scissor = 0;
        frameAttributes2->renderByte = 1;
        if (w.edIbox0Model)
            CFrame_SetAttr(w.edIbox0Model, frameAttributes2, 1, 68);
        if (w.edIbox1Model)
            CFrame_SetAttr(w.edIbox1Model, frameAttributes2, 1, 68);
        systemEffect().exclamation.texture = CTextureManager_GetTexture2(TexManager, "s_ef01", -1).address;
        values2[0] = 0;
        values2[1] = 0;
        values2[2] = 32;
        values2[3] = 32;
        *AddressOf(g_SystemEffect, exclamation.texRectX).as<Quad>() = *values2.as<Quad>();
        systemEffect().exclamation.alphaBlend = 1;
        systemEffect().exclamation.zBuffer = 1;
        GetEditDataDir(editDataDir);
        strcat(editDataDir, "img.pak");
        int readBuffer = edNPCBuffer().base + (edNPCBuffer().used << 4);
        LoadFileMenuData("stayframe.img", readBuffer);
        wait_now_loading_vsync();
        CTextureManager_EnterFixTextureZ(TexManager, readBuffer);
        w.stayFrameTexture = CTextureManager_GetTexture2(TexManager, "stayframe", -1).address;
        if (!LoadFile2(editDataDir, readBuffer, 0, 0))
        {
            CTextureAnime_Initialize(TexAnime, 0, 0);
            int bufferImage = 0;
            int image = 0;
            Pointer<EditMapInfo> editMapList;
            for (;;)
            {
                editMapList = w.editMapList;
                if (!editMapList->images[image].name[0])
                    break;
                loopTurned();
                editLoadTextureFrame->bufferImages[bufferImage].name = int(AddressOf(editMapList, images[image]).address);
                editLoadTextureFrame->bufferImages[bufferImage].slot = editMapList->images[image].slot;
                editLoadTextureFrame->bufferImages[bufferImage].value = editMapList->images[image].value44;
                image++;
                bufferImage++;
            }
            editLoadTextureFrame->bufferImages[bufferImage].name = int(AddressOf(editMapList, images[image]).address);
            editLoadTextureFrame->bufferImages[bufferImage].slot = editMapList->images[image].slot;
            editLoadTextureFrame->bufferImages[bufferImage].value = editMapList->images[image].value44;
            CTextureManager_LoadTextureBlock3(TexManager, -1, AddressOf(editLoadTextureFrame, bufferImages[0]), w.readBuffer);
        }
        else
        {
            wait_now_loading_vsync();
            int packImage = 0;
            int image = 0;
            for (;;)
            {
                Pointer<EditMapInfo> editMapList = w.editMapList;
                if (!editMapList->images[image].name[0])
                    break;
                loopTurned();
                editLoadTextureFrame->packImages[packImage].name = GetPackFile2(readBuffer, AddressOf(editMapList, images[image]), 0);
                editMapList = w.editMapList;
                editLoadTextureFrame->packImages[packImage].slot = editMapList->images[image].slot;
                editLoadTextureFrame->packImages[packImage].value = editMapList->images[image].value44;
                packImage++;
                image++;
            }
            editLoadTextureFrame->packImages[packImage].name = 0;
            editLoadTextureFrame->packImages[packImage].slot = 0;
            editLoadTextureFrame->packImages[packImage].value = 0;
            CTextureManager_LoadTextureBlock2(TexManager, -1, AddressOf(editLoadTextureFrame, packImages[0]));
            CTextureAnime_Initialize(TexAnime, TexAnimeData, 64);
            int packFile2 = GetPackFile2(readBuffer, "texanime.cfg", packFile);
            if (packFile2)
            {
                for (int i = 0; turn(i < 64); i++)
                    CTexAnimeData_Initialize(TexAnimeData + i * 88);
                CTextureAnime_LoadCFGFile(TexAnime, packFile2, *packFile);
            }
        }
        texManager().bufSize = texManager().bufUsed;
        CDataAlloc2_1_Alloc(DataBuffer_2, ((int(texManager().bufBase + (texManager().bufSize << 4) - address)) >> 4) + 16);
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
        Pointer<uint32_t> values(frame + 0x0);
        Pointer<uint32_t> values2(frame + 0x9c);
        Pointer<IntRect> source(frame + 0xb0);
        Pointer<IntRect> source2(frame + 0xc0);
        Pointer<IntRect> source3(frame + 0xd0);
        Pointer<IntRect> intRect(frame + 0xe0);
        Pointer<IntRect> intRect2(frame + 0xf0);
        Pointer<IntRect> intRect3(frame + 0x100);
        Pointer<IntRect> intRect4(frame + 0x110);
        Pointer<IntRect> intRect5(frame + 0x120);
        Pointer<IntRect> intRect6(frame + 0x130);
        Pointer<uint32_t> values3(frame + 0x140);
        Pointer<IntRect> intRect7(frame + 0x180);
        Pointer<uint32_t> values4(frame + 0x190);
        Pointer<IntRect> intRect8(frame + 0x1a0);
        Pointer<IntRect> dest(frame + 0x1b0);
        Pointer<IntRect> dest2(frame + 0x1c0);
        Pointer<IntRect> dest3(frame + 0x1d0);
        Pointer<IntRect> intRect9(frame + 0x1e0);
        Pointer<IntRect> intRect10(frame + 0x1f0);
        Pointer<IntRect> intRect11(frame + 0x200);
        Pointer<IntRect> intRect12(frame + 0x210);
        Pointer<IntRect> intRect13(frame + 0x220);
        Pointer<IntRect> intRect14(frame + 0x230);
        Pointer<IntRect> intRect15(frame + 0x240);
        Pointer<IntRect> intRect16(frame + 0x250);
        Pointer<IntRect> intRect17(frame + 0x260);
        if (!world().edDayShown)
            return;
        Float edDayTimer = world().edDayTimer - 0.02f;
        world().edDayTimer = edDayTimer;
        if (edDayTimer < 0.0f)
        {
            world().edDayTimer = 0.0f;
            world().edDayShown = 0;
        }
        int day = CSaveData_GetDay(world().saveDataPtr) + 1;
        int timeNo = EdGetTime(world().editNowTime) + 1;
        if (timeNo >= 4)
            timeNo = 0;
        edDayTimer = world().edDayTimer;
        int alpha;
        if (edDayTimer <= 4.0f)
        {
            if (edDayTimer <= 1.0f)
                alpha = fptosi(128.0f * edDayTimer);
            else
                alpha = 128;
        }
        else
            alpha = fptosi(128.0f * (5.0f - edDayTimer));
        int i = 1;
        values2[4] = day / 1000;
        values2[3] = day % 1000 / 100;
        values2[2] = day % 100 / 10;
        values2[1] = day % 10;
        int i2 = 168;
        if (day >= 10)
        {
            i2 = 192;
            i = 2;
        }
        if (day >= 100)
        {
            i2 += 24;
            i++;
        }
        if (day >= 1000)
        {
            i2 += 24;
            i++;
        }
        int x = 320 - (i2 >> 1);
        setbilinear(0);
        Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, "whatsday", -1);
        // The texture's strips (u, v, w, h each).
        *source = {48, 88, 48, 24};
        *source2 = {100, 64, 16, 24};
        *source3 = {0, 64, 24, 24};
        *intRect = {0, 88, 48, 24};
        *intRect2 = {0, 112, 16, 16};
        *intRect3 = {16, 112, 16, 16};
        *intRect4 = {32, 112, 16, 16};
        *intRect5 = {120, 98, 101, 32};
        *intRect6 = {221, 98, 34, 32};
        for (uint32_t lastWord = 320; lastWord < 384; lastWord += 4)
            *Pointer<uint32_t>(values.address + lastWord) = 0;
        values3[0] = 120;
        values3[1] = 2;
        values3[2] = 80;
        values3[3] = 32;
        values3[4] = 120;
        values3[5] = 34;
        values3[6] = 104;
        values3[7] = 32;
        values3[8] = 120;
        values3[9] = 66;
        values3[10] = 56;
        values3[11] = 32;
        values3[12] = 200;
        values3[13] = 66;
        values3[14] = 56;
        values3[15] = 32;
        intRect7->h = 0;
        intRect7->w = 0;
        intRect7->y = 0;
        intRect7->x = 0;
        *intRect7 = *Pointer<IntRect>(timeNo * 16 + values.address + 320);
        // The digits' strip.
        values4[0] = 0;
        values4[1] = 0;
        values4[2] = 24;
        values4[3] = 32;
        intRect8->h = 0;
        intRect8->w = 0;
        intRect8->y = 0;
        intRect8->x = 0;
        if (!texture)
            return;
        int languageCode = world().languageCode;
        if (languageCode != 1)
        {
            if (!languageCode)
            {
                // "DAY", then the digits.
                *dest = {x, 212, source->w, source->h};
                set2DSprite3(GetVif1Packet(), texture, dest, source, alpha & 255);
                x += 48;
            }
        }
        else
        {
            int w = intRect5->w;
            i2 = intRect7->w + (intRect6->w + (w + ((i - 1) << 5)) + 72);
            int x2 = 320 - (i2 >> 1);
            *dest2 = {x2, 212, w, intRect5->h};
            set2DSprite3(GetVif1Packet(), texture, dest2, intRect5, alpha & 255);
            x2 = x2 + (intRect5->w + 12);
            *dest3 = {x2, 212, intRect6->w, intRect6->h};
            set2DSprite3(GetVif1Packet(), texture, dest3, intRect6, alpha & 255);
            x = x2 + (intRect6->w + 12);
        }
        for (; turn(i > 0); i--)
        {
            *intRect8 = *values4.as<IntRect>();
            day = values2[i];
            intRect8->x += intRect8->w * (day % 5);
            intRect8->y += intRect8->h * (day / 5);
            *intRect9 = {x, 210, intRect8->w, intRect8->h};
            set2DSprite3(GetVif1Packet(), texture, intRect9, intRect8, alpha & 255);
            x += intRect8->w;
        }
        languageCode = world().languageCode;
        if (languageCode != 1)
        {
            if (!languageCode)
            {
                *intRect10 = {x, 212, intRect->w, intRect->h};
                set2DSprite3(GetVif1Packet(), texture, intRect10, intRect, alpha & 255);
                int x2 = x + intRect->w;
                *intRect11 = {x2, 212, source2->w, source2->h};
                set2DSprite3(GetVif1Packet(), texture, intRect11, source2, alpha & 255);
                source3->x += timeNo * 24;
                *intRect12 = {x2 + source2->w, 212, source3->w, source3->h};
                set2DSprite3(GetVif1Packet(), texture, intRect12, source3, alpha & 255);
            }
        }
        else
        {
            *intRect13 = {x, 212, source2->w, source2->h};
            set2DSprite3(GetVif1Packet(), texture, intRect13, source2, alpha & 255);
            *intRect14 = {x + source2->w, 212, intRect7->w, intRect7->h};
            set2DSprite3(GetVif1Packet(), texture, intRect14, intRect7, alpha & 255);
        }
        // The second line: the bar's start, its middle repeated to the first line's width, its end.
        x = 316 - (i2 >> 1);
        *intRect15 = {x, 236, intRect2->w, intRect2->h};
        set2DSprite3(GetVif1Packet(), texture, intRect15, intRect2, alpha & 255);
        i = intRect2->w;
        x = x + intRect2->w;
        int w = i2 - intRect4->w;
        int width;
        for (;;)
        {
            width = intRect4->w;
            if (i >= i2 - width)
                break;
            loopTurned();
            *intRect16 = {x, 236, intRect3->w, intRect3->h};
            set2DSprite3(GetVif1Packet(), texture, intRect16, intRect3, alpha & 255);
            x += intRect3->w;
            w -= intRect3->w;
            i += intRect3->w;
        }
        intRect4->x += width - w;
        intRect4->w = w;
        *intRect17 = {x, 236, intRect4->w, intRect4->h};
        set2DSprite3(GetVif1Packet(), texture, intRect17, intRect4, alpha & 255);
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
        Pointer<FVector> position(frame + 0x90);
        Pointer<FVector> vector(frame + 0xa0);
        Pointer<Float> values(frame + 0xb0);
        Pointer<FVector> vector2(frame + 0xc0);
        Pointer<FVector> vector3(frame + 0xd0);
        Pointer<uint32_t> values2(frame + 0x100);
        Pointer<int> out(frame + 0x110);
        Pointer<int> out2(frame + 0x114);
        Pointer<int> out3(frame + 0x118);
        Pointer<int> out4(frame + 0x11c);
        World &w = world();
        copyBytes(AddressOf(moveEditCursorFrame, zoomDistances[0]), 0x269498, 12);
        copyBytes(AddressOf(moveEditCursorFrame, zoomHeights[0]), 0x2694a8, 12);
        if (!w.editCursorZoomStarted)
        {
            w.editCursorZoom = 0;
            w.editCursorZoomStarted = 1;
        }
        copyBytes(values2, 0x2694b8, 12);
        if (w.mapNo == 4)
            values2[0] = (asFloat(values2[0]) * 0.6f).bits;
        Float angle = CCameraFollow_GetAngle(EditCamera);
        Float edGetLXf = EdGetLXf(2);
        Float edGetLYf = EdGetLYf(2);
        sceVu0CopyVector(position, *ECursorFrame + 544);
        int areaCode = CEditGround_GetAreaCode(w.editGround, position->x, position->y, position->z);
        Pointer<CEditArea> areas(nullptr);
        // The d-pad: the area's part moves by its unit.
        if (EdPadDown(61440, 2))
        {
            if (areaCode >= 0)
                areas = w.editGround->areas[areaCode];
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
        Float cosf2 = edGetLXf * cosf(angle);
        Float x = cosf2 + edGetLYf * sinf(angle);
        cosf2 = edGetLYf * cosf(angle);
        Float z = cosf2 - edGetLXf * sinf(angle);
        sceVu0CopyVector(position, *ECursorFrame + 544);
        if (areas)
        {
            if (CEditGround_GetAreaCode(w.editGround, position->x + x, position->y, position->z + z) < 0)
            {
                x = 0.0f;
                z = 0.0f;
            }
        }
        else
        {
            // Off a part: ten times the zoom's speed.
            Float editCursorZoom = asFloat(values2[w.editCursorZoom]);
            x = 10.0f * x * editCursorZoom;
            z = 10.0f * z * editCursorZoom;
        }
        *vector = {0.0f, 0.0f, 0.0f, 0.0f};
        vector->x = x;
        vector->z = z;
        LimitEditCursorPos(position, vector);
        bool c = bool(0.0f == vector->x && 0.0f == vector->z);
        if (!c)
            w.drawPartsNameCount = 0;
        if (areas)
        {
            CEditArea_GetGrid(areas, values, position->x, position->y, position->z);
            Float unitSize = CEditArea_GetUnitSize(areas) / 2.0f;
            position->x = values[0] + unitSize;
            position->z = values[2] + unitSize;
            CFrame_SetPosition(*ECursorFrame, position);
        }
        MoveCamera(EditCamera);
        CCameraFollow_SetDistance(EditCamera, moveEditCursorFrame->zoomDistances[w.editCursorZoom]);
        CCameraFollow_SetHeight(EditCamera, moveEditCursorFrame->zoomHeights[w.editCursorZoom]);
        if (w.mapNo == 4)
        {
            // Map 4: the distance and height scaled, the speed halved.
            CCameraFollow_SetDistance(EditCamera, 0.2f * moveEditCursorFrame->zoomDistances[w.editCursorZoom]);
            CCameraFollow_SetHeight(EditCamera, 0.6f * moveEditCursorFrame->zoomHeights[w.editCursorZoom]);
            values2[0] = (asFloat(values2[0]) * 0.6f).bits;
        }
        x = asFloat(values2[w.editCursorZoom]);
        CFrame_SetScale2(*ECursorFrame, x, x, x);
        if (w.editCursorZoom >= 2)
            w.editCursorZoom = 0;
        CFrame_SetPosition2(*ECursorFrame, position->x, position->y, position->z);
        sceVu0CopyVector(vector2, *ECursorFrame + 544);
        // The part's angle turned by keys (2 left, 1 right) once it reached the last one; -1..2, wrapping.
        if (3.141592f * Float(w.edAngle) / 2.0f == w.edAngleNow)
        {
            if (EdPadDown(2, 2))
            {
                w.edAngleWas = w.edAngle;
                w.edAngle--;
            }
            else if (EdPadDown(1, 2))
            {
                w.edAngleWas = w.edAngle;
                w.edAngle++;
            }
        }
        if (w.edAngle >= 3)
            w.edAngle = -1;
        if (w.edAngle < -1)
            w.edAngle = 2;
        w.edAngleNow = AngleInterpolate(w.edAngleNow, 3.141592f * Float(w.edAngle) / 2.0f, 0.1f, 0);
        int mode = w.editMenuStatus.mode;
        w.edPartsWas = w.nowFocusParts.address;
        w.nowFocusParts = CEditGround_GetParts(w.editGround, position->x, position->y, position->z);
        if (!w.editCursorStaticStarted)
        {
            w.editCursorStatic = 0;
            w.editCursorStaticStarted = 1;
        }
        // Build (modes 0 and 1): a key sets the part.
        if (uint32_t(w.editMenuStatus.mode) < 2 && EdPadDown(64, 2))
        {
            int se = 13;
            if (w.mapNo == 4)
                se = 333;
            int setMapParts = CEditGround_SetMapParts(w.editGround, w.edCursorPart, vector2->x, vector2->y, vector2->z, w.edAngle);
            if (setMapParts >= 0)
            {
                CEditGround_SetBuildEffect(w.editGround, setMapParts);
                SndSePlay(se, -1, 0);
                Pointer<EditPartRecord> partsInfo(CEditPartsInfo_GetPartsInfo(g_EditPartsInfo, w.edCursorPart));
                // Mode 1, or the part's last one set: back to the move mode, the part and its angle dropped.
                if (w.editMenuStatus.mode == 1 || (partsInfo && partsInfo->totalCount > 0 && partsInfo->placedCount == partsInfo->totalCount))
                {
                    mode = 3;
                    w.edCursorPart = -1;
                    w.edAngle = 0;
                    w.edAngleWas = 0;
                }
            }
        }
        // Move (mode 3): a key deletes the part under the cursor, the part focused, a key picks one up.
        if (w.editMenuStatus.mode == 3)
        {
            if (EdPadDown(128, 2) && CEditGround_DeleteMapParts(w.editGround, out, out2, vector2->x, vector2->y, vector2->z) >= 0)
                DoEdSePlay(14, -1);
            CEditGround_SetFocusParts(w.editGround, vector2->x, vector2->y, vector2->z);
            if (EdPadDown(64, 2))
            {
                if (w.nowFocusParts)
                {
                    int width = CMapParts_GetWidth(w.nowFocusParts);
                    if (width * CMapParts_GetHeight(w.nowFocusParts) > 0)
                    {
                        // A part with an area: its place kept (0x1D35C40, 0x1D359C0 with the ground's height), the cursor on it.
                        CMapParts_GetPosition(w.nowFocusParts, NowCursorPos);
                        CMapParts_GetPosition(w.nowFocusParts, NowPartsCursorPos);
                        nowPartsCursorPos().y = CEditGround_GetAlt(w.editGround, position->x, position->y, position->z);
                        Float y = position->y;
                        CMapParts_GetPosition(w.nowFocusParts, position);
                        position->y = y;
                        nowCursorPos().y = y;
                    }
                }
                if (CEditGround_DeleteMapParts(w.editGround, out3, out4, vector2->x, vector2->y, vector2->z) >= 0)
                {
                    // Picked up: build mode 1 with the part and its angle.
                    mode = 1;
                    int edCursorPart = *out3;
                    w.edCursorPart = edCursorPart;
                    int edAngle = *out4;
                    w.edAngle = edAngle;
                    w.edAngleNow = 3.141592f * Float(edAngle) / 2.0f;
                    w.edAngleWas = edAngle;
                    w.editMenuStatus.part = edCursorPart;
                }
            }
        }
        w.editMenuStatus.mode = mode;
        if (CGamePad_Down2(GamePad, 64))
            CEditGround_Clear(w.editGround);
        if (CGamePad_Down2(GamePad, 32))
            CEditGround_Save(w.editGround, 0);
        if (CGamePad_Down2(GamePad, 16))
            CEditGround_Load(w.editGround, 0);
        // On the ground's area the cursor stays above the ground.
        if (CEditGround_GetAreaCode(w.editGround, position->x, position->y, position->z) >= 0)
        {
            Float alt = CEditGround_GetAlt(w.editGround, position->x, position->y, position->z);
            if (position->y < alt)
                position->y = CEditGround_GetAlt(w.editGround, position->x, position->y, position->z);
        }
        CFrame_SetPosition2(*ECursorFrame, position->x, position->y, position->z);
        sceVu0CopyVector(NextCursorPos, position);
        // The message window: the part's atora message (a new part closes the old one), held while it moves.
        if (w.nowFocusParts)
        {
            if (CMapParts_GetWidth(w.nowFocusParts) >= 2)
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
        CCameraFollow_SetFollow(EditCamera, position->x, position->y, position->z);
        // The help line by the mode: the walk's (-1, with CheckEditToWalk), the build's, the move's.
        if (w.editMenuStatus.mode == -1)
            EdEditMainHelpMes(CheckEditToWalk(vector3));
        if (uint32_t(w.editMenuStatus.mode) < 2)
            EdEditBuildHelpMes(w.edCursorPart);
        if (w.editMenuStatus.mode == 3)
            EdEditMoveHelpMes();
    }

    // void MoveCamera(CCameraFollow *camera) at 0x17F2C0: the right stick turns and raises the follow camera (its
    // height up to 30, unless edDebugCamera), the shoulder buttons turn it.
    DC_FUNCTION(0x17f2c0, "MoveCamera__FP13CCameraFollow", void, MoveCamera, (Pointer<CCameraFollow> camera2))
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
        Pointer<FVector> position(frame + 0x30);
        Pointer<FVector> xyz(frame + 0x40);
        Pointer<FVector> partPos(frame + 0x50);
        Pointer<FMatrix> rotation(frame + 0x60);
        Pointer<FVector> vector(frame + 0x90);
        Pointer<FMatrix> matrix(frame + 0xa0);
        Pointer<FVector> position2(frame + 0xe0);
        Pointer<FVector> position3(frame + 0xf0);
        World &w = world();
        edMoveCharaInfo().scale = w.editNowTime;
        edMoveCharaInfo().camera = MainCamera.as<CCamera>();
        CCameraFollow_FollowOff(ViewCamera);
        edMoveCharaInfo().viewCamera = ViewCamera.as<CCamera>();
        edMoveCharaInfo().eventLock = w.edEventLock;
        edMoveCharaInfo().chara = w.edChara;
        edMoveCharaInfo().inside = 0;
        edMoveCharaInfo().ground = w.editGround;
        Pointer<EditMapInfo> editMapList = w.editMapList;
        edMoveCharaInfo().eventPoints = int(AddressOf(editMapList, eventPoints[0]).address);
        edMoveCharaInfo().eventPointsNum = editMapList->eventPointCount;
        edMoveCharaInfo().modeFlag = w.gameMode == 16;
        EdMoveChara();
        if (edMoveCharaInfo().systemEvent > 0)
            RunSystemEvent(edMoveCharaInfo().systemEvent, MainCamera);
        else
        {
            if (edMoveCharaInfo().event > 0)
                RunEvent(edMoveCharaInfo().event, MainCamera);
            else if (edMoveCharaInfo().eventHit)
            {
                if (g_EdMoveCharaInfo->eventParam.kind == 1)
                {
                    if (!strcmp(AddressOf(edMoveCharaInfo().eventParam.point, name), "dungeon"))
                        RunEvent(130, MainCamera);
                    else if (EdPadDown(64, 1) && !EdCheckViewMode() && !w.edEventLock)
                    {
                        Pointer<EdEventPoint> point = g_EdMoveCharaInfo->eventParam.point;
                        if (point->param2 > 0)
                        {
                            int edInitGotoInterior = EdInitGotoInterior(g_EdEventInfo, AddressOf(g_EdMoveCharaInfo, eventParam));
                            RunEvent(edInitGotoInterior, w.talkCamera);
                        }
                        else
                            GotoInterior(AddressOf(point, name), g_EdMoveCharaInfo->eventParam.partsObject, point->side, AddressOf(g_EdMoveCharaInfo, eventParam), -1);
                    }
                }
            }
            else
            {
                if (w.edFrames >= 61)
                {
                    Pointer<CMainChara> edChara = w.edChara;
                    edChara->vtable->getPositionPtr(edChara, position);
                    Pointer<CMapParts> parts = CEditGround_GetParts(w.editGround, position->x, position->y, position->z);
                    if (parts)
                    {
                        int partsNo = parts->partsNo;
                        Pointer<EditPartRecord> partsInfo(CEditPartsInfo_GetPartsInfo(g_EditPartsInfo, partsNo));
                        if (partsInfo && partsInfo->atla14 == 2 && !(partsInfo->flags & 1) && CEditPartsInfo_CheckComplete(g_EditPartsInfo, partsNo))
                            FadeOutToEvent(partsNo + 200, 0);
                    }
                }
                if (CGamePad_Down(GamePad, 64))
                {
                    Pointer<CMainChara> edChara = w.edChara;
                    edChara->vtable->getPositionPtr(edChara, position);
                    Pointer<CMapParts> parts = CEditGround_GetParts(w.editGround, position->x, position->y, position->z);
                    if (parts)
                    {
                        CMapParts_GetPosition(parts, partPos);
                        parts->vtable->getRotationPtr(parts, xyz);
                        sceVu0UnitMatrix(rotation);
                        sceVu0RotMatrixY(rotation, rotation, xyz->y);
                        sceVu0CopyVector(vector, partPos);
                        rotation->m33 = 1.0f;
                        sceVu0InversMatrix(matrix, rotation);
                        position->w = 1.0f;
                        sceVu0ApplyMatrix(position, matrix, position);
                        edChara = w.edChara;
                        edChara->vtable->getRotationPtr(edChara, position);
                        Float y = position->y - xyz->y;
                        position->y = y;
                        if (y > 3.141592f)
                            position->y -= 6.283184f;
                        y = position->y;
                        if (y < -3.141592f)
                            position->y = y + 6.283184f;
                    }
                    else
                    {
                        edChara = w.edChara;
                        edChara->vtable->getRotationPtr(edChara, position);
                    }
                }
            }
        }
        if (CheckMotionTime(edMoveCharaInfo().motionTimeA, edMoveCharaInfo().motionTimeB, 74.0f))
        {
            Pointer<CMainChara> edChara = w.edChara;
            edChara->vtable->getPositionPtr(edChara, position2);
            CRunEffect_Set(RunEffect, position2);
        }
        if (CheckMotionTime(edMoveCharaInfo().motionTimeA, edMoveCharaInfo().motionTimeB, 84.0f))
        {
            Pointer<CMainChara> edChara = w.edChara;
            edChara->vtable->getPositionPtr(edChara, position3);
            CRunEffect_Set(RunEffect, position3);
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
        Pointer<uint8_t> edEventParam(frame + 0x50);
        Pointer<FVector> vector(frame + 0x60);
        Pointer<FVector> vector2(frame + 0x70);
        Pointer<FVector> vector3(frame + 0x80);
        Pointer<FVector> dir(frame + 0xb0);
        Pointer<FVector> position(frame + 0xc0);
        Pointer<FMatrix> matrix(frame + 0xd0);
        Pointer<FVector> pos(frame + 0x110);
        Pointer<FVector> position2(frame + 0x120);
        Pointer<FMatrix> pos2(frame + 0x130);
        Pointer<FVector> pos3(frame + 0x140);
        Pointer<FVector> dir2(frame + 0x150);
        Pointer<BoxCorners> boxCorners(frame + 0x160);
        Pointer<uint32_t> values(frame + 0x180);
        Pointer<FVector> pos4(frame + 0x380);
        Pointer<FVector> ref(frame + 0x390);
        Pointer<uint32_t> values2(frame + 0x3e8);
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
        w.edExchangeInfo.ground = w.editGround;
        w.edExchangeInfo.talkCamera = w.talkCamera;
        w.edExchangeInfo.itemBoxModel = w.edIbox0Model;
        w.edExchangeInfo.effect = g_SystemEffect.as<C3DSprite>();
        EdSetFlag();
        edEventInfo().nowTime = w.editNowTime;
        w.editGround->focusPart = -1;
        Pointer<CSaveData> configData = CSaveData_GetConfigData(w.saveDataPtr);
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
                MGFillBox(Rect(0, 0, 10240, 3584), 0, 0, 0, 128);
                MGEndFrame();
                CTextureManager_DeleteTextureBlock(TexManager, 15);
                edNPCBuffer().used = 0;
                edVillagerBuffer().used = 0;
                InitWorkBuffer();
                EdSelectVillager(EdVillagerInfo, w.editNowTime, w.editMapList);
                EdInitVilager(EdVillagerInfo, w.edExchangeInfo.ground, 0);
                EdInitVilagerPosition(EdVillager, EdVillagerInfo, w.editGround, 0);
                MGBeginFrame();
                MGFillBox(Rect(0, 0, 10240, 3584), 0, 0, 0, 128);
                if (EdSearchEvent(edEventParam, EdInteriorName, w.edDoorObjects, w.editNowTime))
                {
                    sceVu0CopyVector(fix_chara_pos, vector);
                    sceVu0CopyVector(fix_chara_rot, vector3);
                    sceVu0CopyVector(fix_camera_pos, vector2);
                }
                Pointer<CMainChara> edChara = w.edChara;
                edChara->vtable->setPositionPtr(edChara, fix_chara_pos);
                Float y = fixCharaRot().y + 3.141592f;
                if (y > 3.141592f)
                    y -= 6.283184f;
                edChara = w.edChara;
                edChara->vtable->setRotationXyz(edChara, fixCharaRot().x, y, fixCharaRot().z);
                CCameraFollow_FollowOff(MainCamera);
                CCamera_SetPos(MainCamera, fix_camera_pos);
                CCamera_SetRef2(MainCamera, fixCharaPos().x, 14.0f + fixCharaPos().y, fixCharaPos().z);
                CCameraFollow_Step(MainCamera, -1);
                CCamera_GetDir(MainCamera, dir);
                Float angleH = CCamera_GetAngleH(MainCamera);
                CCameraFollow_FollowOn(MainCamera);
                CCameraFollow_SetAngleSoon(MainCamera, angleH);
                edChara = w.edChara;
                edChara->vtable->clothStep(edChara, -1);
                sceGsSyncV();
                sceGsSyncV();
                EdInitSoundSrc();
                PlayAmbient(w.editNowTime);
                EdSetAmbientVol(1.0f);
                if (w.edBeforeInBgm >= 0)
                    SndBgmLoad(w.edBeforeInBgm);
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
                if (edEventInfo().outsideNo >= 0)
                    RunEvent(edEventInfo().outsideNo, 0);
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
            for (int name = 0; turn(name < 64); name++)
                menu_2->names[name] = Pointer<uint8_t>(*Pointer<uint32_t>(*interior_name + name * 4));
            int edMapListCursor;
            for (edMapListCursor = 0; turn(*menu_2->names[edMapListCursor]); edMapListCursor++)
            {
            }
            CGamePad_SetAutoRepeat(GamePad, 20480, 20, 5);
            if (CGamePad_Down(GamePad, 16384))
                w.edMapListCursor++;
            if (CGamePad_Down(GamePad, 4096))
                w.edMapListCursor--;
            if (w.edMapListCursor < 0)
                w.edMapListCursor = 0;
            if (w.edMapListCursor >= edMapListCursor)
                w.edMapListCursor = edMapListCursor - 1;
            w.edMapListTop = 0;
            if (w.edMapListCursor >= 14)
                w.edMapListTop = w.edMapListCursor - 13;
            copyBytes(values2, 0x2a1f68, 8);
            debugFont().textLen = 0;
            for (int edMapListCursor2 = w.edMapListTop; turn(edMapListCursor2 < w.edMapListTop + 14); edMapListCursor2++)
            {
                int length = sprintf(AddressOf(DebugFont_3, text[debugFont().textLen]), "%s %s\n", values2[edMapListCursor2 == w.edMapListCursor], menu_2->names[edMapListCursor2]);
                debugFont().textLen += length;
            }
            CTextureManager_ReloadTexture(TexManager, GetVif1Packet(), 31);
            CDebugFont_Draw(DebugFont_3);
            if (CGamePad_Down(GamePad, 32))
            {
                Float editNowTime = w.editNowTime / 3.0f;
                fptosi(editNowTime);
                int unused = fptosi(editNowTime);
                EdMapJump(unused, menu_2->names[w.edMapListCursor]);
                w.gameMode = 12;
                do
                {
                } while (turn(ReadBGSync()));
                strcpy(interior_map_name, menu_2->names[w.edMapListCursor]);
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
                    w.talkCamera = MainCamera.as<CCamera>();
                else
                    w.talkCamera = ViewCamera.as<CCamera>();
                if (!EdCheckViewMode())
                {
                    Pointer<CCamera> talkCamera = w.talkCamera;
                    talkCamera->vtable->step(talkCamera, 1);
                }
                if (w.edFadeEventPending)
                {
                    w.gotoReturnMenu = 0;
                    if (EdFadeOutCheck())
                    {
                        if (w.edFadeEventPending < 0)
                            EdExitLoop();
                        else
                        {
                            RunEvent(w.edFadeEventPending, 0);
                            EdFadeIn(60, 0.0f, 0.0f, 0.0f);
                        }
                        w.edFadeEventPending = 0;
                    }
                }
                break;
            case 2:
            {
                w.talkCamera = TalkCamera.as<CCamera>();
                TalkMode();
                MainEditMode();
                Pointer<CCamera> talkCamera = w.talkCamera;
                talkCamera->vtable->step(talkCamera, 1);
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
                    Pointer<CNPCharacter> nPCharacter = EdVillager + i;
                    if (CNPCharacter_CheckDraw(nPCharacter))
                        CNPCharacter_Step(nPCharacter);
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
                w.talkCamera = MainCamera.as<CCamera>();
                Pointer<CMainChara> edChara = w.edChara;
                Pointer<FVector3>(edChara->vtable->getVelocity(edChara))->y = 0.0f;
                edChara = w.edChara;
                edChara->motionNo = 0;
                edChara->motionFlags = 0;
                edChara->motionOverride = -1.0f;
                edChara = w.edChara;
                edChara->vtable->step(edChara);
                edChara = w.edChara;
                edChara->vtable->clothStep(edChara, 0);
                edChara = w.edChara;
                edChara->vtable->shadowStep(edChara);
                MainEditMode();
                w.edLoadFrames--;
                Pointer<CCamera> talkCamera = w.talkCamera;
                talkCamera->vtable->step(talkCamera, 1);
                if (w.edLoadFrames < 0)
                {
                    do
                    {
                    } while (turn(ReadBGSync()));
                    for (int i = 54; turn(i < 64); i++)
                        CTextureManager_DeleteTextureBlock(TexManager, i);
                    CTextureManager_CleanUpBuffer(TexManager);
                    for (int menuCharaSlot = 0; turn(menuCharaSlot < 10); menuCharaSlot++)
                    {
                        Pointer<ReadBGRequest> readBGFile = GetReadBGFile(menuCharaSlot);
                        if (readBGFile)
                        {
                            Pointer<CNPCharacter> nPCharacter(EdVillager + menuCharaSlot);
                            EdLoadVillager2(readBGFile->data, AddressOf(nPCharacter, name), nPCharacter, EdVillagerBuffer);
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
                w.talkCamera = EditCamera.as<CCamera>();
                MainEditMode();
                EditMode();
                Pointer<CCamera> talkCamera = w.talkCamera;
                talkCamera->vtable->step(talkCamera, 1);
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
                    switch (w.editMenuStatus.mode)
                    {
                    case 0:
                        w.edCursorPart = w.editMenuStatus.part;
                        break;
                    case 3:
                        w.edCursorPart = -1;
                        break;
                    case 5:
                        FadeOutToEvent(w.editMenuStatus.atla + 200, 0);
                        break;
                    }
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
                    if (w.mapEscape >= 0)
                    {
                        MapJump(w.mapEscape, -1);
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
                    w.talkCamera = MainCamera.as<CCamera>();
                OpenDoorMode();
                MainEditMode();
                w.edFadeFrames--;
                Pointer<CCamera> talkCamera = w.talkCamera;
                talkCamera->vtable->step(talkCamera, 1);
                if (w.edFadeFrames == 100 && int(*EdInteriorDoorSound) >= 0)
                {
                    Pointer<CMainChara> edChara = w.edChara;
                    edChara->vtable->getPositionPtr(edChara, position);
                    EdDoorOpenSe(*EdInteriorDoorSound, position);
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
                    MGFillBox(Rect(0, 0, 10240, 3584), 0, 0, 0, 128);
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
                    MGFillBox(Rect(0, 0, 10240, 3584), 0, 0, 0, 128);
                    CMenuItemStep_CheckItemVolume(ItemVolumeStep);
                    return 0;
                }
                break;
            }
            case 14:
            {
                w.talkCamera = EventCamera.as<CCamera>();
                MainEditMode();
                EventMode();
                VillagerCollision();
                EdEventNPCStep();
                Pointer<CCamera> talkCamera = w.talkCamera;
                talkCamera->vtable->step(talkCamera, 1);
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
                    w.talkCamera = MainCamera.as<CCamera>();
                else
                    w.talkCamera = ViewCamera.as<CCamera>();
                if (!EdCheckViewMode())
                {
                    Pointer<CCamera> talkCamera = w.talkCamera;
                    talkCamera->vtable->step(talkCamera, 1);
                }
                break;
            }
        }
        CCamera_GetCameraMatrix(w.talkCamera, matrix);
        CCamera_GetPos(w.talkCamera, pos);
        MGSetViewMatrix2(matrix, pos);
        if (w.gameMode != 4 && w.gameMode != 5 && w.gameMode != 10)
        {
            if (w.edViewTimer > 0)
                CEditGround_EditAreaClip(w.editGround, w.talkCamera, -1.0f);
            else
                CEditGround_EditAreaClip(w.editGround, w.talkCamera, Float(20000));
        }
        gameMode = w.gameMode;
        if (uint32_t(gameMode) < 17)
        {
            jumpTable();
            switch (gameMode)
            {
            case 3:
            case 5:
            case 7:
            case 9:
            case 10:
            case 11:
                MainDraw();
                break;
            case 4:
                w.edDrawSwitches[2] = 0;
                w.edDrawSwitches[3] = 1;
                w.edDrawSwitches[4] = 0;
                w.edDrawSwitches[0] = 1;
                w.edDrawSwitches[1] = 1;
                MainDraw();
                break;
            case 6:
            case 8:
                ClsMes_MakeMesWin(EditNameMes, -1);
                EdFadeInOut();
                break;
            case 12:
            case 13:
            case 15:
                break;
            default:
                w.edDrawSwitches[2] = 1;
                w.edDrawSwitches[3] = 0;
                w.edDrawSwitches[4] = 1;
                w.edDrawSwitches[0] = 0;
                if (w.edViewTimer < 11)
                    w.edDrawSwitches[1] = 0;
                MainDraw();
                break;
            }
        }
        CheckKeyLock();
        if (w.gameMode == 1)
        {
            Pointer<CMainChara> edChara = w.edChara;
            edChara->vtable->getPositionPtr(edChara, position2);
        }
        else
            sceVu0CopyVector(position2, *ECursorFrame + 544);
        if ((w.edDebugMove > 0 || w.mapNo < 5) && EdPadDown(256, 2) && !EdCheckViewMode() && !w.edStopDay)
        {
            int gameMode2 = w.gameMode;
            if (gameMode2 == 1)
            {
                w.edViewTimer = 30;
                w.gameMode = 4;
                CCameraFollow_SetAngleSoon(EditCamera, CCameraFollow_GetAngle(MainCamera));
                CCamera_GetPos(MainCamera, pos2);
                CCamera_SetPos(EditCamera, pos2);
                CCamera_GetRef(MainCamera, pos2);
                CCamera_SetRef(EditCamera, pos2);
                Pointer<CMainChara> edChara = w.edChara;
                edChara->vtable->getPositionPtr(edChara, pos2);
                w.edAngle = 0;
                w.edAngleWas = 0;
                w.edAngleNow = 0.0f;
                edChara = w.edChara;
                edChara->vtable->getPositionPtr(edChara, pos2);
                CFrame_SetPosition(*ECursorFrame, pos2);
                sceVu0CopyVector(NowPartsCursorPos, *ECursorFrame + 544);
                sceVu0CopyVector(NowCursorPos, *ECursorFrame + 544);
                sceVu0CopyVector(NextCursorPos, *ECursorFrame + 544);
                w.nowFocusParts = nullptr;
                w.edPartsWas = 0;
                w.partsNameNum = -1;
                w.drawPartsNameCount = 30;
                w.editMenuStatus.mode = -1;
                w.editMenuStatus.part = -1;
                w.edCursorPart = -1;
            }
            else if (gameMode2 == 4 && !CEditGround_CheckEffect(w.editGround))
            {
                w.edViewTimer = 30;
                CGamePad_AutoRepeatOff(GamePad);
                if (CheckEditToWalk(pos2))
                {
                    w.gameMode = 1;
                    Pointer<CMainChara> edChara = w.edChara;
                    edChara->vtable->setPositionPtr(edChara, pos2);
                    CCameraFollow_SetAngleSoon(MainCamera, CCameraFollow_GetAngle(EditCamera));
                    CCamera_GetPos(EditCamera, pos2);
                    CCamera_SetPos(MainCamera, pos2);
                    CCamera_GetRef(EditCamera, pos2);
                    CCamera_SetRef(MainCamera, pos2);
                    int goalCount = 0;
                    Pointer<SaveGround> grdData = CSaveData_GetGrdData(w.saveDataPtr, w.mapNo);
                    if (grdData && !grdData->requestEvent)
                    {
                        for (int request = 0; turn(request < 24); request++)
                        {
                            if (g_EditPartsInfo->requests[request])
                                goalCount++;
                        }
                        if (goalCount == editPartsInfo().goalCount)
                            FadeOutToEvent(131, 9);
                    }
                    if (w.mapNo == 1 && !CSaveData_GetGameFlag(w.saveDataPtr, 20) && editPartsInfo().requests[16])
                        FadeOutToEvent(11, 10);
                }
                EdInitVilagerPosition(EdVillager, EdVillagerInfo, w.editGround, pos2);
            }
        }
        if (w.edViewTimer > 0)
            CCamera_SetSpeed(EditCamera, 10.0f);
        else
            CCamera_SetSpeed(EditCamera, 8.0f);
        if (w.edViewTimer < 0)
            w.edViewTimer = 0;
        w.edViewTimer--;
        if (w.gameMode == 5 || w.gameMode == 7)
        {
            Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, "frame_image", -1);
            int edInitModeFinish = EdInitModeFinish(w.talkCamera, texture);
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
            int kind = 2;
            if (w.gotoMenu)
            {
                kind = w.gotoMenu;
                w.gotoMenu = 0;
            }
            if (EdInitMenu(kind))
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
        if (w.gameMode != 6 && w.gameMode != 4 && w.edFrames >= 11)
        {
            CCamera_GetPos(w.talkCamera, pos3);
            CCamera_GetDir(w.talkCamera, dir2);
            Float x = pos3->x;
            Float half = Float(550);
            boxCorners->minX = x - half;
            Float y = pos3->y;
            boxCorners->minY = y - half;
            Float z = pos3->z;
            boxCorners->minZ = z - half;
            boxCorners->minW = 1.0f;
            boxCorners->maxX = half + x;
            boxCorners->maxY = half + y;
            boxCorners->maxZ = half + z;
            boxCorners->maxW = 1.0f;
            int nearParts = CEditGround_GetNearParts(w.editGround, values, 64, boxCorners, 0);
            for (int i = 0; turn(i < nearParts); i++)
            {
                if (*Pointer<uint32_t>(values[i] + 280) == 2 && w.editGround->waterOff)
                    values[i] = 0;
            }
            if (w.soundOffCount <= 0)
                EdSetSoundSrcVol(w.editNowTime, values, nearParts, pos3, dir2);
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
            if (w.edChara->startEvent && w.edFrames >= 11)
            {
                int eventNo = w.edChara->eventNo;
                if (eventNo > 0)
                {
                    RunEvent(eventNo, w.talkCamera);
                    w.edChara->eventNo = 0;
                }
            }
        }
        if (*EdDebugEventEnable && (w.startEvent > 0 || w.startSystemEvent > 0))
        {
            CCamera_GetPos(w.talkCamera, pos4);
            CCamera_GetRef(w.talkCamera, ref);
            CCameraFollow_FollowOff(EventCamera);
            CCamera_SetPos(EventCamera, pos4);
            CCamera_SetRef(EventCamera, ref);
            CCameraFollow_Step(EventCamera, -1);
            if (w.startSystemEvent > 0)
            {
                if (EdEventInit(w.startSystemEvent, EdWorkBuffer, w.edSystemEventData))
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
            gameMode = w.gameMode;
            if (gameMode != 1 && gameMode != 16)
            {
                if (gameMode == 4)
                {
                    w.edReturnMode = gameMode;
                    w.gameMode = 10;
                    DoEdSePlay(1, -1);
                    PlayTimeCountFlag(0);
                }
            }
            else
            {
                w.edReturnMode = gameMode;
                w.oldGameMode = gameMode;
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
            w.mainDungeon = w.edNowMap;
            MapJump(w.edNowMap + 200, -1);
            w.edExitDelay = 1;
            w.edJumpResult = 1;
        }
        w.edFramesSinceJump = 0;
        if (w.editExitLoop)
        {
            EditExit();
            return 1;
        }
        if (w.edExitDelay == 1)
        {
            EditExit();
            return w.edJumpResult;
        }
        w.edExitDelay--;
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
        Pointer<FVector3> velocity(frame + 0x30);
        Pointer<int> out(frame + 0x4c);
        World &w = world();
        if (*talk_villager < 0 || *talk_villager >= 10)
        {
            w.gameMode = 1;
            return;
        }
        Pointer<CMainChara> edChara = w.edChara;
        edChara->motionNo = 0;
        edChara->motionFlags = 0;
        edChara->motionOverride = -1.0f;
        *velocity = {0.0f, 0.0f, 0.0f};
        edChara = w.edChara;
        edChara->vtable->setVelocity(edChara, velocity);
        edChara = w.edChara;
        edChara->vtable->step(edChara);
        edChara = w.edChara;
        edChara->vtable->shadowStep(edChara);
        edChara = w.edChara;
        edChara->vtable->clothStep(edChara, 0);
        for (int i = 0; turn(i < 10); i++)
        {
            EdVillager[i].fadeStepOnce = 128;
            EdVillager[i].shown = 0;
        }
        int talkResult = EdTalkMode(w.edChara, TalkCamera, 0, out);
        if (!talkResult)
        {
            for (int i = 0; turn(i < 10); i++)
            {
                Pointer<CNPCharacter> nPCharacter(EdVillager + i);
                CNPCharacter_Step(nPCharacter);
                CCharacter_ClothStep(nPCharacter, 0);
            }
            return;
        }
        if (talkResult == 2)
            w.gotoMenu = 3;
        if (talkResult == 3)
            w.gotoMenu = 4;
        if (talkResult == 4)
        {
            if (*out > 0)
                RunEvent(*out, w.talkCamera);
        }
        w.gameMode = 1;
        w.talkCamera = MainCamera.as<CCamera>();
    }

    // void EventMode(): the town's event mode: the event script run, then back to the walk.
    DC_FUNCTION(0x17e970, "EventMode__Fv", void, EventMode, ())
    {
        Frame<0x50> frame;
        Pointer<FVector> pos(frame + 0x30);
        Pointer<FVector> ref(frame + 0x40);
        World &w = world();
        int eventResult = EdEventMode(EventCamera, 0);
        if (!eventResult)
            return;
        int resultNo = eventResult - 4;
        if (uint32_t(resultNo) < 8)
        {
            jumpTable();
            switch (resultNo)
            {
            case 0:
                GotoInterior(AddressOf(g_EdEventInfo, interiorName), edEventInfo().interiorNo, 0, 0, edEventInfo().interiorArg);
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
            edChara->vtable->getPositionPtr(edChara, pos);
            edChara = w.edChara;
            edChara->vtable->getRotationPtr(edChara, ref);
            CCameraFollow_FollowOn(MainCamera);
            CCameraFollow_SetAngleSoon(MainCamera, AngleLimit(ref->y + edEventInfo().resetCameraAngle));
            CCameraFollow_SetFollow(MainCamera, pos->x, pos->y + w.edChara->shopTalkScale - 3.0f, pos->z);
            EdInitCameraParam(MainCamera);
            CCameraFollow_Step(MainCamera, -1);
        }
        if (edEventInfo().resetCamera < 0)
        {
            CCamera_GetPos(EventCamera, pos);
            CCamera_GetRef(EventCamera, ref);
            CCameraFollow_FollowOff(MainCamera);
            CCamera_SetPos(MainCamera, pos);
            CCamera_SetRef(MainCamera, ref);
            CCameraFollow_Step(MainCamera, -1);
            CCameraFollow_Step(MainCamera, 1);
            CCameraFollow_FollowOn(MainCamera);
            CCameraFollow_SetHeight(MainCamera, pos->y - ref->y);
            CCameraFollow_SetFollow(MainCamera, ref->x, ref->y, ref->z);
            CCameraFollow_SetAngleSoon(MainCamera, Float(atan2(Double(pos->x - ref->x), pos->z - ref->z)));
            CCameraFollow_Step(MainCamera, -1);
            CCameraFollow_Step(MainCamera, 1);
        }
        if (edEventInfo().fadeoutEvent >= 0)
            FadeOutToEvent(edEventInfo().fadeoutEvent, 0);
        w.editGround->clipDist = -1.0f;
    }
    DC_WAITS(0x17e970);

    // void OpenDoorMode(): the town's door mode: a door opened, then the way in.
    DC_FUNCTION(0x17e650, "OpenDoorMode__Fv", void, OpenDoorMode, ())
    {
        Frame<0x20> frame;
        Pointer<FVector3> velocity(frame + 0x10);
        World &w = world();
        *velocity = {0.0f, 0.0f, 0.0f};
        Pointer<CMainChara> edChara = w.edChara;
        edChara->vtable->setVelocity(edChara, velocity);
        edChara = w.edChara;
        edChara->vtable->step(edChara);
        edChara = w.edChara;
        edChara->vtable->shadowStep(edChara);
        edChara = w.edChara;
        edChara->vtable->clothStep(edChara, 0);
        if (!w.doorOpen)
            return;
        edChara = w.edChara;
        edChara->vtable->setPositionPtr(edChara, fix_chara_pos);
        edChara = w.edChara;
        edChara->vtable->setRotationXyz(edChara, fixCharaRot().x, fixCharaRot().y, fixCharaRot().z);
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
        if (w.gameMode == 16)
            return 1;
        if (w.gameMode == 9 && w.oldGameMode == 16)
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
    DC_FUNCTION(0x17cbe0, "EdSetCharaCursor__Fi", void, EdSetCharaCursor, (int drawNpcCursor))
    {
        world().drawNpcCursor = drawNpcCursor;
    }

    // void EdSetSoundOffCount(int): the sound off count set.
    DC_FUNCTION(0x177760, "EdSetSoundOffCount__Fi", void, EdSetSoundOffCount, (int soundOffCount))
    {
        if (soundOffCount >= 11)
            soundOffCount = 10;
        if (soundOffCount < 0)
            soundOffCount = 0;
        world().soundOffCount = soundOffCount;
    }

    // void RunEvent(int, CCamera *): an event started (its script, the camera).
    DC_FUNCTION(0x1779f0, "RunEvent__FiP7CCamera", int, RunEvent, (int startEvent, Pointer<CCamera> camera2))
    {
        Frame<0x50> frame;
        Pointer<FVector> pos(frame + 0x30);
        Pointer<FVector> ref(frame + 0x40);
        World &w = world();
        if (w.startEvent > 0 && !w.simpleEvent)
            return 0;
        if (camera2)
        {
            CCamera_GetPos(camera2, pos);
            CCamera_GetRef(camera2, ref);
            CCamera_SetPos(EventCamera, pos);
            CCamera_SetRef(EventCamera, ref);
            CCameraFollow_FollowOff(EventCamera);
            CCamera_SetRoll(EventCamera, 0.0f);
        }
        w.startEvent = startEvent;
        return 1;
    }

    // void RunSystemEvent(int, CCamera *): a system event started.
    DC_FUNCTION(0x177ac0, "RunSystemEvent__FiP7CCamera", void, RunSystemEvent, (int startSystemEvent, Pointer<CCamera> camera2))
    {
        Frame<0x50> frame;
        Pointer<FVector> pos(frame + 0x30);
        Pointer<FVector> ref(frame + 0x40);
        World &w = world();
        w.startEvent = -1;
        if (w.startSystemEvent > 0)
            return;
        if (camera2)
        {
            CCamera_GetPos(camera2, pos);
            CCamera_GetRef(camera2, ref);
            CCamera_SetPos(EventCamera, pos);
            CCamera_SetRef(EventCamera, ref);
            CCameraFollow_FollowOff(EventCamera);
        }
        w.startSystemEvent = startSystemEvent;
    }

    // int GetCollision(CCPoly *, CBoxVu0 *): the ground's collision polygons near a box.
    DC_FUNCTION(0x17f3f0, "GetCollision__FP6CCPolyP7CBoxVu0", int, GetCollision, (int n1_Alloc, int boxCorners))
    {
        Frame<0x30> frame;
        Pointer<FVector> vector(frame + 0x20);
        sceVu0AddVector(vector, boxCorners, boxCorners + 16);
        sceVu0ScaleVector(vector, vector, 0.5f);
        return CEditGround_PickUpPoly2(world().editGround, n1_Alloc, vector->x, vector->y, vector->z);
    }

    // void VillagerCollision(): the villagers' collisions with the character.
    DC_FUNCTION(0x17f9a0, "VillagerCollision__Fv", void, VillagerCollision, ())
    {
        Frame<0x120> frame;
        Pointer<FVector> position(frame + 0x90);
        Pointer<BoxCorners> boxCorners(frame + 0xa0);
        Pointer<FVector> vector(frame + 0xc0);
        Pointer<uint16_t> collisionPoly(frame + 0xd0);
        World &w = world();
        int n1_Alloc, collision;
        Float x, z, y;
        int npcCollisionOf;
        int npcFootSoundOf;
        Pointer<CCharacter> edChara;
        for (int i = -1; turn(i < 10); i++)
        {
            Pointer<CNPCharacter> nPCharacter(nullptr);
            if (i >= 0)
            {
                nPCharacter = EdVillager + i;
                npcCollisionOf = g_EdEventInfo->npcCollisionOf[i];
                if (!CNPCharacter_CheckDraw(nPCharacter))
                    continue;
                nPCharacter->vtable->getPositionPtr(nPCharacter, position);
                npcFootSoundOf = g_EdEventInfo->npcFootSoundOf[i];
            }
            else
            {
                npcCollisionOf = edEventInfo().npcCollision;
                Pointer<CMainChara> edChara2 = w.edChara;
                edChara2->vtable->getPositionPtr(edChara2, position);
                npcFootSoundOf = edEventInfo().npcFootSound;
            }
            w.workBuffer->used = 0;
            n1_Alloc = CDataAlloc2_1_Alloc(w.workBuffer, 2000);
            x = position->x;
            boxCorners->maxX = 1.0f + x;
            boxCorners->minX = x - 1.0f;
            z = position->z;
            boxCorners->maxZ = 1.0f + z;
            boxCorners->minZ = z - 1.0f;
            y = position->y;
            boxCorners->maxY = 10.0f + (1000.0f + y);
            boxCorners->minY = 10.0f + (y - 1000.0f);
            if (i >= 0)
                edChara = nPCharacter.as<CCharacter>();
            else
                edChara = w.edChara.as<CCharacter>();
            if (npcFootSoundOf == 1)
                CCharacter_FootSoundEnable(edChara, 0);
            collision = GetCollision(n1_Alloc, boxCorners);
            if (collision >= 201)
                printf("cpoly over!!!! %d\n", collision);
            if (collision > 0)
            {
                position->y += 20.0f;
                if (GetFootPoly(position, 1000.0f, collisionPoly, vector, n1_Alloc, collision, 0))
                {
                    sceVu0CopyVector(position, vector);
                    CCharacter_FootSoundEnable(edChara, npcFootSoundOf);
                    if (npcFootSoundOf == 1)
                        CCharacter_SetFootSoundID(edChara, int16_t(collisionPoly[33]));
                    sceVu0CopyVector(AddressOf(edChara, tintColors[0]), AddressOf(w.editMapList, charaAmbient[0]));
                    sceVu0CopyVector(AddressOf(edChara, tintColors[4]), AddressOf(w.editMapList, charaAmbient[1]));
                    edChara->tintTarget = -1;
                    edChara->lightDim = 0;
                    int surface = int16_t(collisionPoly[34]);
                    if (surface != 4 && surface != 3)
                    {
                        if (surface == 2)
                            edChara->lightDim = 1;
                    }
                    else
                        edChara->tintTarget = surface - 3;
                }
                else
                    position->y = 0.0f;
            }
            else
                position->y = 0.0f;
            if (npcCollisionOf)
            {
                if (i >= 0)
                    nPCharacter->vtable->setPositionPtr(nPCharacter, position);
                else
                {
                    Pointer<CMainChara> edChara2 = w.edChara;
                    edChara2->vtable->setPositionPtr(edChara2, position);
                }
            }
        }
    }

    // int CheckEditToWalk(float *): whether a point can be walked to (the ground, the debug move).
    DC_FUNCTION(0x17fd20, "CheckEditToWalk__FPf", int, CheckEditToWalk, (Pointer<Float> pos))
    {
        Frame<0x110> frame;
        Pointer<FVector> vector(frame + 0xb0);
        Pointer<BoxCorners> boxCorners(frame + 0xc0);
        Pointer<FVector> hitPoint(frame + 0xe0);
        Pointer<FVector> vector2(frame + 0xf0);
        Pointer<FVector> q(frame + 0x100);
        World &w = world();
        sceVu0CopyVector(vector, *ECursorFrame + 544);
        vector->w = 1.0f;
        w.workBuffer->used = 0;
        int n1_Alloc = CDataAlloc2_1_Alloc(w.workBuffer, 1024);
        Float x = vector->x;
        boxCorners->maxX = 100.0f + x;
        boxCorners->minX = x - 100.0f;
        Float z = vector->z;
        boxCorners->maxZ = 100.0f + z;
        boxCorners->minZ = z - 100.0f;
        boxCorners->maxY = Float(20000);
        boxCorners->minY = Float(-20000);
        vector->y += 500.0f;
        int polyCount = CEditGround_PickUpPoly(w.editGround, n1_Alloc, boxCorners, 0);
        int flag = 1;
        for (int i = 0; turn(i < 4); i++)
        {
            sceVu0CopyVector(vector2, vector);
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
            sceVu0CopyVector(q, vector2);
            q->y -= 1000.0f;
            if (CheckHit(n1_Alloc, polyCount, vector2, q, hitPoint, 1, 0) < 0)
                flag = 0;
            else if (w.edDebugMove > 0)
            {
                vector->y = 1.0f + hitPoint->y;
                flag = 1;
            }
            else
            {
                Float alt = CEditGround_GetAlt(w.editGround, vector2->x, vector2->y, vector2->z);
                int areaCode = CEditGround_GetAreaCode(w.editGround, vector2->x, vector2->y, vector2->z);
                Float rise = hitPoint->y - alt;
                if (rise < 0.0f)
                    rise = -rise;
                if (rise < 0.1f && areaCode >= 0)
                    vector->y = 1.0f + hitPoint->y;
                else
                    flag = 0;
                Pointer<CMapParts> parts = CEditGround_GetParts(w.editGround, vector->x, vector->y, vector->z);
                if (parts && parts->partsKind == 1)
                {
                    vector->y = 1.0f + hitPoint->y;
                    flag = 1;
                }
            }
        }
        sceVu0CopyVector(pos, vector);
        return flag;
    }

    // void ParamDraw(): the part in focus's name drawn.
    DC_FUNCTION(0x17c9b0, "ParamDraw__Fv", void, ParamDraw, ())
    {
        Frame<0x80> frame;
        Pointer<int> values(frame + 0x40);
        Pointer<IntRect> intRect(frame + 0x50);
        World &w = world();
        if (*EdDebugParamDrawOff)
            return;
        CTextureManager_ReloadTexture(TexManager, 0, 20);
        VectorInterpolate(NowCursorPos, NowCursorPos, NextCursorPos, 4.0f, 1);
        nowCursorPos().w = 1.0f;
        MGRotTransPers2D(values, NowCursorPos, 0);
        int y = values[1] - 32;
        *intRect = {values[0] - 10, y, 32, 32};
        set2DSprite2(0, CTextureManager_GetTexture2(TexManager, "syst08", -1), intRect, 0, 0);
        values[0] = 320;
        values[1] = 224;
        if (!w.nowFocusParts)
            return;
        if (w.drawPartsNameCount)
            return;
        if (w.partsNameNum <= 0)
            return;
        int nameRoom = 6;
        int nameRoom2 = 9;
        int letterW = 20;
        y = 0;
        if (w.languageCode > 0)
        {
            nameRoom = 12;
            nameRoom2 = 18;
            letterW = 10;
        }
        int nameX;
        if (w.partsNameNum < 7)
        {
            y = 48;
            nameX = letterW + ((letterW * (nameRoom - w.partsNameNum)) >> 1);
        }
        else
            nameX = letterW + ((letterW * (nameRoom2 - w.partsNameNum)) >> 1);
        setbilinear(0);
        int y2 = values[1];
        int x = values[0];
        editNameMes().lines[0].x = x + nameX;
        editNameMes().lines[0].y = y2 + 14;
        set2DSprite3(0, CTextureManager_GetTexture2(TexManager, "pnplate", -1), Rect(x, y2, 220, 48), Rect(0, y, 220, 48), 96);
    }

    // void LoadScript(): the town's event and system event scripts loaded for the map.
    DC_FUNCTION(0x177800, "LoadScript__Fv", void, LoadScript, ())
    {
        Frame<0xc0> frame;
        Pointer<char> editDataDir(frame + 0x20);
        Pointer<char> editDataDir2(frame + 0x60);
        Pointer<uint8_t> text(frame + 0xa0);
        Pointer<FileSize> fileSize(frame + 0xbc);
        World &w = world();
        edScriptBuffer().used = 0;
        w.edEventData = edScriptBuffer().base + (edScriptBuffer().used << 4);
        sprintf(text, "_%d.mes", w.languageCode);
        GetEditDataDir(editDataDir);
        GetEditDataDir(editDataDir2);
        strcat(editDataDir, "event.stb");
        strcat(editDataDir2, EditMapName);
        strcat(editDataDir2, text);
        if (LoadFile2(editDataDir, w.edEventData, fileSize, 0))
        {
            CDataAlloc2_1_Alloc(EdScriptBuffer, (fileSize->size >> 4) + 1);
            int messages = edScriptBuffer().base + (edScriptBuffer().used << 4);
            if (LoadFile2(editDataDir2, messages, fileSize, 0))
                CDataAlloc2_1_Alloc(EdScriptBuffer, (fileSize->size >> 4) + 1);
            else
                messages = 0;
            EdSetEventScript(w.edEventData, messages, EdScriptBuffer);
        }
        else
            w.edEventData = 0;
        CDataAlloc2_1_Align64(EdScriptBuffer);
        w.edSystemEventData = edScriptBuffer().base + (edScriptBuffer().used << 4);
        if (LoadFile2("gedit/system/event.stb", w.edSystemEventData, fileSize, 0))
        {
            CDataAlloc2_1_Alloc(EdScriptBuffer, (fileSize->size >> 4) + 1);
            return;
        }
        w.edSystemEventData = 0;
    }

    // int EdLoadFile(char *): a town file read into the read buffer.
    DC_FUNCTION(0x177610, "EdLoadFile__FPc", int, EdLoadFile, (Pointer<char> name))
    {
        World &w = world();
        int packFile = GetPackFile(name, 0);
        if (packFile)
            return packFile;
        if (!LoadFile2(name, w.readBuffer, 0, 0))
            return 0;
        return w.readBuffer;
    }

    // void InitWorkBuffer(): the town's work buffers set up.
    DC_FUNCTION(0x177e20, "InitWorkBuffer__Fv", void, InitWorkBuffer, ())
    {
        int base = edNPCBuffer().base + (edNPCBuffer().used << 4);
        int size = edNPCBuffer().size - edNPCBuffer().used;
        edVillagerBuffer().base = base;
        edVillagerBuffer().size = size;
        edVillagerBuffer().used = 0;
        edWorkBuffer().base = ((base >> 6) + 1) << 6;
        edWorkBuffer().size = size - 4;
        edWorkBuffer().used = 0;
        edMenuBuffer().base = world().readBuffer - 0x180000;
        edMenuBuffer().size = 0x3a2e0;
        edMenuBuffer().used = 0;
    }

    // CheckMotionTime(float, float, float): a leaf (no calls).
    DC_FUNCTION(0x177690, "CheckMotionTime__Ffff", int, CheckMotionTime, (Float motionTimeA, Float motionTimeB, Float time))
    {
        Float span = motionTimeA - motionTimeB;
        if (span < 0.0f)
            span = -span;
        if (span > 1.5f)
            return 0;
        int flag = 1;
        if (time < motionTimeA)
            flag = 0;
        if (flag)
        {
            flag = 1;
            if (time >= motionTimeB)
                flag = 0;
        }
        return flag & 255;
    }

    // PlayAmbient(float): it calls EdAmbientPlay.
    DC_FUNCTION(0x177720, "PlayAmbient__Ff", void, PlayAmbient, (Float now))
    {
        if (world().editMapList->ambientOff)
            return;
        EdAmbientPlay(now);
    }

    // StopAllSound(): a leaf (no calls).
    DC_FUNCTION(0x177750, "StopAllSound__Fv", void, StopAllSound, ())
    {
    }

    // GetLanguageName(char *): it calls sprintf.
    DC_FUNCTION(0x177790, "GetLanguageName__FPc", void, GetLanguageName, (Pointer<char> out))
    {
        int languageCode = world().languageCode;
        if (languageCode > 0)
        {
            sprintf(out, "_%d", languageCode);
            return;
        }
        *out = 0;
    }

    // GetEditDataDir(char *): it calls strcpy.
    DC_FUNCTION(0x1777d0, "GetEditDataDir__FPc", void, GetEditDataDir, (Pointer<char> editDataDir))
    {
        strcpy(editDataDir, EditDataDir);
    }

    // cat_end(): a leaf (no calls).
    DC_FUNCTION(0x1797b0, "cat_end__Fv", void, cat_end, ())
    {
        int i = 0;
        for (int i2 = 0; turn(i2 < 10); i2++)
            i += i2;
    }
}
