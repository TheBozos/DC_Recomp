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
        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
        uint64_t sbyte(uint8_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(v))); }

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
            EdSetLightParam(asFloat(w.editNowTime), w.edDrawSwitches[3], w.editMapList, w.edSky5Frame);
        else
        {
            MGSetPLight(0x1d3d500, 0x1d3d540);
            MGSetAmbient(0x1d3d580);
        }
        CEditGround_StepWater(w.editGround);
        sceVu0CopyVector(frame + 0x60, w.editMapList + 96);
        if (asFloat(edEventInfo().windW) > 0.0f)
            sceVu0CopyVector(frame + 0x60, 0x1d3d400);
        Float lXf2 = CGamePad_GetLXf2(kPad);
        Float lYf2 = CGamePad_GetLYf2(kPad);
        Float angle = CCameraFollow_GetAngle(0x1d34540);
        Float f = lXf2 * cosf(angle);
        Float f2 = f + lYf2 * sinf(angle);
        *Pointer<uint32_t>(frame + 0x70) = (asFloat(*Pointer<uint32_t>(frame + 0x60)) + f2).bits;
        Float f3 = lYf2 * cosf(angle);
        Float f4 = f3 - lXf2 * sinf(angle);
        *Pointer<uint32_t>(frame + 0x78) = (asFloat(*Pointer<uint32_t>(frame + 0x68)) + f4).bits;
        *Pointer<uint32_t>(frame + 0x74) = *Pointer<uint32_t>(frame + 0x64);
        *Pointer<uint32_t>(frame + 0x7c) = 0;
        CWind_SetDir(kWind, frame + 0x70);
        CWind_SetVelocity(kWind, asFloat(*Pointer<uint32_t>(frame + 0x6c)));
        CWind_Step(kWind);
        Pointer<CMainChara>(w.edChara)->chara.clothWind = kWind;
        for (int i = 0; turn(i < 4); i++)
        {
            int n = w.edVillagers + i * 4528;
            callAt<void>(*Pointer<uint32_t>(*Pointer<uint32_t>(n + 160) + 8), n);
        }
        int i2 = 0;
        for (;;)
        {
            Pointer<EditMapInfo> editMapList(w.editMapList);
            if (i2 >= int(editMapList->objAnimeCount))
                break;
            loopTurned();
            Pointer<ObjAnimeSeq> objAnimeSeq(editMapList.address + i2 * 144 + 0x1a260);
            int word88 = objAnimeSeq->word88;
            if (word88 <= 0 || !EdGetMapFlag(word88))
                ObjAnimePlay(objAnimeSeq);
            i2++;
        }
        Float nowTime = CSaveData_GetNowTime(w.saveDataPtr);
        int n2 = 1;
        int edGetTime = EdGetTime(asFloat(w.editNowTime));
        Float nowTime2 = CSaveData_GetNowTime(w.saveDataPtr);
        Float editNowTime = asFloat(w.editNowTime);
        if (editNowTime != nowTime2)
            n2 = 0;
        CSaveData_SetNowTime(w.saveDataPtr, editNowTime);
        if (!w.editModeDayOnStarted)
        {
            w.editModeDayOn = 1;
            w.editModeDayOnStarted = 1;
        }
        Float f5 = asFloat(*Pointer<uint32_t>(0x2a1b3c));
        Pointer<CSaveData> configData(CSaveData_GetConfigData(w.saveDataPtr));
        if (!configData->daySpeed)
            f5 /= 2.0f;
        if (w.edStopDay)
            f5 = 0.0f;
        if (w.editModeDayOn && w.gameMode == 1)
            CSaveData_AddNowTime(w.saveDataPtr, f5);
        if (CGamePad_Down2(kPad, 16384))
            w.editModeDayOn = !w.editModeDayOn;
        if (asFloat(w.editNowTime) >= 12.0f)
            w.editNowTime = 0;
        if (CGamePad_On2(kPad, 8192))
            CSaveData_AddNowTime(w.saveDataPtr, asFloat(*Pointer<uint32_t>(0x2a1b40)));
        if (CGamePad_On2(kPad, 32768))
            CSaveData_AddNowTime(w.saveDataPtr, asFloat(*Pointer<uint32_t>(0x2a1b44)));
        int n3 = 0;
        if (CGamePad_Down2(kPad, 4096))
        {
            Float f6 = 1.0f + Float(fptosi(asFloat(w.editNowTime)));
            w.editNowTime = f6.bits;
            if (f6 >= 12.0f)
                w.editNowTime = 0;
            n3 = 1;
            CSaveData_SetNowTime(w.saveDataPtr, asFloat(w.editNowTime));
        }
        w.editNowTime = CSaveData_GetNowTime(w.saveDataPtr).bits;
        if (Pointer<EditMapInfo>(w.editMapList)->timeStop)
        {
            w.editNowTime = 0;
            CSaveData_SetNowTime(w.saveDataPtr, nowTime);
        }
        int edGetTime2 = EdGetTime(asFloat(w.editNowTime));
        if (n2 && w.editModeDayOn && edGetTime != edGetTime2 && !n3)
        {
            if (w.mapNo < 4)
                w.edStopDay = 1;
            else
                EdStartDrawDay();
        }
        if (w.gameMode == 1)
        {
            CMenuItemStep_LoopStep(0x1dabc10, 60);
            if (w.soundOffCount <= 0)
            {
                if (!Pointer<EditMapInfo>(w.editMapList)->timeStop)
                    EdSetBgmVol(asFloat(w.editNowTime));
                else
                    SndBgmPlay(0);
                PlayAmbient(asFloat(w.editNowTime));
            }
        }
        int n4 = uint32_t(EdGetTime(asFloat(w.editNowTime)) ^ 2) < 1;
        if (!w.editModeWindowStarted)
        {
            w.editModeWindow = 0;
            w.editModeWindowStarted = 1;
        }
        int n5 = 1;
        int n6 = 2;
        if (n4)
        {
            n5 = 2;
            n6 = 1;
        }
        int n7 = frame + 0x80;
        int n8 = *Pointer<int16_t>(0x269468);
        *Pointer<uint64_t>(n7) = *Pointer<uint64_t>(0x269460);
        *Pointer<uint16_t>(n7 + 8) = n8;
        int n9 = frame + 0x90;
        int n10 = *Pointer<int16_t>(0x269478);
        *Pointer<uint64_t>(n9) = *Pointer<uint64_t>(0x269470);
        *Pointer<uint16_t>(n9 + 8) = n10;
        for (int i3 = 0; turn(i3 < 4); i3++)
        {
            int n11 = *Pointer<uint32_t>((i3 << 2) + (w.edBuildParts + w.editModeWindow * 672) + 176);
            FrameOnOff(n11, frame + 0x80, n5);
            FrameOnOff(n11, frame + 0x90, n6);
        }
        w.editModeWindow++;
        if (w.editModeWindow >= 24)
            w.editModeWindow = 0;
        if (!w.editModeTimedStarted)
        {
            w.editModeTimed = 0;
            w.editModeTimedStarted = 1;
        }
        int n12 = w.editMapList + 0x22260;
        int i4 = 0;
        for (;;)
        {
            if (i4 >= 2)
                return;
            loopTurned();
            if (w.editModeTimed >= int(Pointer<EditMapInfo>(w.editMapList)->objTimerCount))
                w.editModeTimed = 0;
            int n13 = n12 + (w.editModeTimed << 5);
            if (*Pointer<uint8_t>(n13))
            {
                int n14 = 1;
                Float editNowTime2 = asFloat(w.editNowTime);
                Float f7 = asFloat(*Pointer<uint32_t>(n13 + 24));
                Float f8 = asFloat(*Pointer<uint32_t>(n13 + 28));
                if (!EdCheckTime(editNowTime2, f7, f8))
                    n14 = 2;
                int n15 = *Pointer<uint32_t>(n13 + 16);
                if (n15)
                    callAt<void>(*Pointer<uint32_t>(*Pointer<uint32_t>(n15 + 160) + 144), n15, n13, n14, Float(editNowTime2), Float(f7), Float(f8));
                else
                {
                    int n16 = *Pointer<uint32_t>(n13 + 20);
                    if (n16)
                    {
                        Pointer<CFrame> frame2(CFrame_SearchFrame(n16, n13));
                        if (frame2)
                            frame2->attr.drawFlags = n14;
                    }
                }
            }
            i4++;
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
        World &w = world();
        static constexpr int kMes0[] = {0x29ae78, 0x29ae88, 0x29ae98};
        static constexpr int kMes1[] = {132, 144, 156};
        static constexpr int kSys0[] = {0x29aef0, 0x29af00, 0x29ae08, 0x29ae18, 0x29af10};
        static constexpr int kSys1[] = {0x130, 0x13c, 0x148, 0x154, 0x160};
        uint32_t n = 0;
        // GetPackFile(the load buffer, name, 0).
        // CTextureManager::GetTexture(the textures, name, -1).
        int n2 = dataBuffer().base + (dataBuffer().used << 4);
        CTextureManager_Initialize(0x1c75870, 16352);
        CTextureManager_SetBuffer(0x1c75870, n2, 320000);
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
            *Pointer<uint32_t>(frame + 0 + kMes1[int(n)]) = GetPackFile2(w.readBuffer, kMes0[int(n)], 0);
            n++;
        } while (n < 3);
        CTextureManager_LoadTextureBlock2(0x1c75870, -1, frame + 0x60);
        int i4 = 0x269540;
        int i5 = frame + 0xc0;
        int i6 = 4;
        do
        {
            Quad quad3 = *Pointer<Quad>(i4);
            i4 += 16;
            i6--;
            *Pointer<Quad>(i5) = quad3;
            i5 += 16;
        } while (turn(i6 > 0));
        int languageCode = w.languageCode;
        if (languageCode > 0)
            sprintf(int(frame + 0xc0), int(0x29aeb0 /* "gedit/system/esys_%d.pak" */), languageCode);
        LoadFile(frame + 0xc0, w.readBuffer, 0);
        wait_now_loading_vsync();
        CTextureManager_EnterIMGFile(0x1c75870, GetPackFile2(w.readBuffer, 0x29aed0, 0), -1, 0, 0);
        CTextureManager_EnterIMGFile(0x1c75870, GetPackFile2(w.readBuffer, 0x29aee0, 0), -1, 0, 0);
        int i7 = 0x269580;
        int i8 = frame + 0x100;
        int i9 = 24;
        do
        {
            Quad quad4 = *Pointer<Quad>(i7);
            Quad quad5 = *Pointer<Quad>(i7 + 16);
            i7 += 32;
            i9--;
            *Pointer<Quad>(i8) = quad4;
            *Pointer<Quad>(i8 + 16) = quad5;
            i8 += 32;
        } while (turn(i9 > 0));
        uint32_t n3 = 0;
        do
        {
            *Pointer<uint32_t>(frame + 0 + kSys1[int(n3)]) = GetPackFile2(w.readBuffer, kSys0[int(n3)], 0);
            n3++;
        } while (n3 < 5);
        CTextureManager_LoadTextureBlock2(0x1c75870, -1, frame + 0x100);
        wait_now_loading_vsync();
        CFrameAttr_construct(frame + 0x400);
        *Pointer<uint8_t>(frame + 0x414) = 1;
        w.edNameMarkModel = LoadMDSFile2(GetPackFile2(w.readBuffer, 0x29af20, 0), 0x1d3a080, 0, 0, 0);
        CFrame_SetAttr(w.edNameMarkModel, frame + 0x400, 1, 512);
        w.edArrowModel = LoadMDSFile2(GetPackFile2(w.readBuffer, 0x29af30, 0), 0x1d3a080, 0, 0, 0);
        CFrame_SetAttr(w.edArrowModel, frame + 0x400, 1, 512);
        CFrame_SetScale2(w.edArrowModel, 2.5f, 2.5f, 2.5f);
        w.edPointCursorModel = LoadMDSFile2(GetPackFile2(w.readBuffer, 0x29af40, 0), 0x1d3a080, 0, 0, 0);
        CFrame_SetAttr(w.edPointCursorModel, frame + 0x400, 1, 512);
        w.edIbox0Model = LoadMDSFile2(GetPackFile2(w.readBuffer, 0x29af48, 0), 0x1d3a080, 0, 0, 0);
        w.edIbox1Model = LoadMDSFile2(GetPackFile2(w.readBuffer, 0x29af58, 0), 0x1d3a080, 0, 0, 0);
        CFrameAttr_construct(frame + 0x460);
        *Pointer<uint8_t>(frame + 0x468) = 0;
        *Pointer<uint8_t>(frame + 0x46c) = 1;
        int edIbox0Model = w.edIbox0Model;
        if (edIbox0Model)
            CFrame_SetAttr(edIbox0Model, frame + 0x460, 1, 68);
        int edIbox1Model = w.edIbox1Model;
        if (edIbox1Model)
            CFrame_SetAttr(edIbox1Model, frame + 0x460, 1, 68);
        systemEffect().texture = CTextureManager_GetTexture2(0x1c75870, 0x29af68, -1);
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
        CTextureManager_EnterFixTextureZ(0x1c75870, n4);
        w.stayFrameTexture = CTextureManager_GetTexture2(0x1c75870, 0x29af88, -1);
        if (!LoadFile2(frame + 0x4c0, n4, 0, 0))
        {
            CTextureAnime_Initialize(0x1d35c60, 0, 0);
            int i10 = 0;
            int i11 = 0;
            Pointer<EditMapInfo> editMapInfo;
            for (;;)
            {
                int editMapList = w.editMapList;
                int n5 = i11 * 72;
                editMapInfo = Pointer<EditMapInfo>(n5 + editMapList);
                if (!*Pointer<int8_t>(editMapInfo.address + 2528))
                    break;
                loopTurned();
                Pointer<EditMapInfo> editMapInfo2(editMapList + n5);
                Pointer<EditLoadTextureFrame> editLoadTextureFrame(i10 * 12 + (frame + 0));
                editLoadTextureFrame->bufferImages[0].name = editMapInfo2.address + 2528;
                editLoadTextureFrame->bufferImages[0].slot = editMapInfo2->images[0].value40;
                editLoadTextureFrame->bufferImages[0].value = editMapInfo2->images[0].value44;
                i11++;
                i10++;
            }
            Pointer<EditLoadTextureFrame> editLoadTextureFrame2(i10 * 12 + (frame + 0));
            editLoadTextureFrame2->bufferImages[0].name = editMapInfo.address + 2528;
            editLoadTextureFrame2->bufferImages[0].slot = editMapInfo->images[0].value40;
            editLoadTextureFrame2->bufferImages[0].value = editMapInfo->images[0].value44;
            CTextureManager_LoadTextureBlock3(0x1c75870, -1, frame + 0x540, w.readBuffer);
        }
        else
        {
            wait_now_loading_vsync();
            int i12 = 0;
            int i13 = 0;
            for (;;)
            {
                int editMapList2 = w.editMapList;
                int n6 = i13 * 72;
                if (!*Pointer<int8_t>(n6 + editMapList2 + 2528))
                    break;
                loopTurned();
                int packFile2 = GetPackFile2(n4, editMapList2 + n6 + 2528, 0);
                Pointer<EditLoadTextureFrame> editLoadTextureFrame3(i12 * 12 + (frame + 0));
                editLoadTextureFrame3->packImages[0].name = packFile2;
                Pointer<EditMapInfo> editMapInfo3(n6 + w.editMapList);
                editLoadTextureFrame3->packImages[0].slot = editMapInfo3->images[0].value40;
                editLoadTextureFrame3->packImages[0].value = editMapInfo3->images[0].value44;
                i12++;
                i13++;
            }
            Pointer<EditLoadTextureFrame> editLoadTextureFrame4(i12 * 12 + (frame + 0));
            editLoadTextureFrame4->packImages[0].name = 0;
            editLoadTextureFrame4->packImages[0].slot = 0;
            editLoadTextureFrame4->packImages[0].value = 0;
            CTextureManager_LoadTextureBlock2(0x1c75870, -1, frame + 0x100);
            CTextureAnime_Initialize(0x1d35c60, 0x1d35e50, 64);
            int packFile22 = GetPackFile2(n4, 0x29af98 /* "texanime.cfg" */, frame + 0x85c);
            if (packFile22)
            {
                for (int i14 = 0; turn(i14 < 64); i14++)
                    CTexAnimeData_Initialize(i14 * 88 + 0x1d35e50);
                CTextureAnime_LoadCFGFile(0x1d35c60, packFile22, *Pointer<uint32_t>(frame + 0x85c));
            }
        }
        texManager().bufSize = texManager().bufUsed;
        CDataAlloc2_1_Alloc(0x1d3a050, ((int(texManager().bufBase + (texManager().bufSize << 4) - n2)) >> 4) + 16);
        CDataAlloc2_1_Align64(0x1d3a050);
    }
    DC_WAITS(0x180c00);

    // void EdStartDrawDay(): the day's banner shown (world.h: edDayShown) for 5 seconds (edDayTimer).
    DC_FUNCTION(0x17d010, "EdStartDrawDay__Fv", void, EdStartDrawDay, ())
    {
        World &w = world();
        w.edDayTimer = Float(5.0f).bits;
        w.edDayShown = 1;
    }

    // void EdInitDrawDay(): the day's banner hidden.
    DC_FUNCTION(0x17d030, "EdInitDrawDay__Fv", void, EdInitDrawDay, ())
    {
        World &w = world();
        w.edDayTimer = 0;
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
        Float f = asFloat(w.edDayTimer) - asFloat(*Pointer<uint32_t>(0x2a1b20));
        w.edDayTimer = f.bits;
        if (f < 0.0f)
        {
            w.edDayTimer = 0;
            w.edDayShown = 0;
        }
        int n = CSaveData_GetDay(w.saveDataPtr) + 1;
        int n2 = EdGetTime(asFloat(w.editNowTime)) + 1;
        if (n2 >= 4)
            n2 = 0;
        Float edDayTimer = asFloat(w.edDayTimer);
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
        int texture2 = CTextureManager_GetTexture2(0x1c75870, 0x29ac08 /* "whatsday" */, -1);
        // The texture's strips (u, v, w, h each).
        *Pointer<uint32_t>(frame + 0xb0) = 48;
        *Pointer<uint32_t>(frame + 0xb4) = 88;
        int n3 = frame + 0xb8;
        *Pointer<uint32_t>(frame + 0xb8) = 48;
        int n4 = frame + 0xbc;
        *Pointer<uint32_t>(frame + 0xbc) = 24;
        *Pointer<uint32_t>(frame + 0xc0) = 100;
        *Pointer<uint32_t>(frame + 0xc4) = 64;
        int n5 = frame + 0xc8;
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
        int n6 = frame + 0x118;
        *Pointer<uint32_t>(frame + 0x118) = 16;
        *Pointer<uint32_t>(frame + 0x11c) = 16;
        *Pointer<uint32_t>(frame + 0x120) = 120;
        *Pointer<uint32_t>(frame + 0x124) = 98;
        *Pointer<uint32_t>(frame + 0x128) = 101;
        int n7 = frame + 0x12c;
        *Pointer<uint32_t>(frame + 0x12c) = 32;
        *Pointer<uint32_t>(frame + 0x130) = 221;
        *Pointer<uint32_t>(frame + 0x134) = 98;
        *Pointer<uint32_t>(frame + 0x138) = 34;
        *Pointer<uint32_t>(frame + 0x13c) = 32;
        for (uint32_t n8 = 320; n8 < 384; n8 += 4)
            *Pointer<uint32_t>(frame + 0 + n8) = 0;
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
        *Pointer<Quad>(frame + 0x180) = *Pointer<Quad>((n2 << 4) + (frame + 0) + 320);
        // The digits' strip.
        *Pointer<uint32_t>(frame + 0x190) = 0;
        *Pointer<uint32_t>(frame + 0x194) = 0;
        *Pointer<uint32_t>(frame + 0x198) = 24;
        *Pointer<uint32_t>(frame + 0x19c) = 32;
        *Pointer<uint32_t>(frame + 0x1ac) = 0;
        int n9 = frame + 0x1a8;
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
                uint32_t n10 = *Pointer<uint32_t>(n3);
                uint32_t n11 = *Pointer<uint32_t>(n4);
                *Pointer<uint32_t>(frame + 0x1b0) = i3;
                *Pointer<uint32_t>(frame + 0x1b4) = 212;
                *Pointer<uint32_t>(frame + 0x1b8) = n10;
                *Pointer<uint32_t>(frame + 0x1bc) = n11;
                set2DSprite3(GetVif1Packet(), texture2, frame + 0x1b0, frame + 0xb0, fptosi2 & 255);
                i3 += 48;
            }
        }
        else
        {
            int n12 = *Pointer<uint32_t>(frame + 0x128);
            i2 = *Pointer<uint32_t>(frame + 0x188) + (*Pointer<uint32_t>(frame + 0x138) + (n12 + ((i - 1) << 5)) + 72);
            int n13 = 320 - (i2 >> 1);
            uint32_t n14 = *Pointer<uint32_t>(n7);
            *Pointer<uint32_t>(frame + 0x1c0) = n13;
            *Pointer<uint32_t>(frame + 0x1c4) = 212;
            *Pointer<uint32_t>(frame + 0x1c8) = n12;
            *Pointer<uint32_t>(frame + 0x1cc) = n14;
            set2DSprite3(GetVif1Packet(), texture2, frame + 0x1c0, frame + 0x120, fptosi2 & 255);
            int n15 = n13 + (*Pointer<uint32_t>(frame + 0x128) + 12);
            *Pointer<uint32_t>(frame + 0x1d0) = n15;
            *Pointer<uint32_t>(frame + 0x1d4) = 212;
            *Pointer<uint32_t>(frame + 0x1d8) = *Pointer<uint32_t>(frame + 0x138);
            *Pointer<uint32_t>(frame + 0x1dc) = *Pointer<uint32_t>(frame + 0x13c);
            set2DSprite3(GetVif1Packet(), texture2, frame + 0x1d0, frame + 0x130, fptosi2 & 255);
            i3 = n15 + (*Pointer<uint32_t>(frame + 0x138) + 12);
        }
        while (turn(i > 0))
        {
            *Pointer<Quad>(frame + 0x1a0) = *Pointer<Quad>(frame + 0x190);
            int n16 = *Pointer<uint32_t>((i << 2) + (frame + 0) + 156);
            *Pointer<uint32_t>(frame + 0x1a0) += *Pointer<uint32_t>(n9) * (n16 % 5);
            *Pointer<uint32_t>(frame + 0x1a4) += *Pointer<uint32_t>(frame + 0x1ac) * (n16 / 5);
            uint32_t n17 = *Pointer<uint32_t>(n9);
            *Pointer<uint32_t>(frame + 0x1e0) = i3;
            *Pointer<uint32_t>(frame + 0x1e4) = 210;
            *Pointer<uint32_t>(frame + 0x1e8) = n17;
            *Pointer<uint32_t>(frame + 0x1ec) = *Pointer<uint32_t>(frame + 0x1ac);
            set2DSprite3(GetVif1Packet(), texture2, frame + 0x1e0, frame + 0x1a0, fptosi2 & 255);
            i3 += int(*Pointer<uint32_t>(n9));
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
                int n18 = i3 + *Pointer<uint32_t>(frame + 0xe8);
                uint32_t n19 = *Pointer<uint32_t>(n5);
                *Pointer<uint32_t>(frame + 0x200) = n18;
                *Pointer<uint32_t>(frame + 0x204) = 212;
                *Pointer<uint32_t>(frame + 0x208) = n19;
                *Pointer<uint32_t>(frame + 0x20c) = *Pointer<uint32_t>(frame + 0xcc);
                set2DSprite3(GetVif1Packet(), texture2, frame + 0x200, frame + 0xc0, fptosi2 & 255);
                int n20 = n18 + *Pointer<uint32_t>(n5);
                *Pointer<uint32_t>(frame + 0xd0) += n2 * 24;
                *Pointer<uint32_t>(frame + 0x210) = n20;
                *Pointer<uint32_t>(frame + 0x214) = 212;
                *Pointer<uint32_t>(frame + 0x218) = *Pointer<uint32_t>(frame + 0xd8);
                *Pointer<uint32_t>(frame + 0x21c) = *Pointer<uint32_t>(frame + 0xdc);
                set2DSprite3(GetVif1Packet(), texture2, frame + 0x210, frame + 0xd0, fptosi2 & 255);
            }
        }
        else
        {
            uint32_t n21 = *Pointer<uint32_t>(n5);
            *Pointer<uint32_t>(frame + 0x220) = i3;
            *Pointer<uint32_t>(frame + 0x224) = 212;
            *Pointer<uint32_t>(frame + 0x228) = n21;
            *Pointer<uint32_t>(frame + 0x22c) = *Pointer<uint32_t>(frame + 0xcc);
            set2DSprite3(GetVif1Packet(), texture2, frame + 0x220, frame + 0xc0, fptosi2 & 255);
            *Pointer<uint32_t>(frame + 0x230) = i3 + *Pointer<uint32_t>(n5);
            *Pointer<uint32_t>(frame + 0x234) = 212;
            *Pointer<uint32_t>(frame + 0x238) = *Pointer<uint32_t>(frame + 0x188);
            *Pointer<uint32_t>(frame + 0x23c) = *Pointer<uint32_t>(frame + 0x18c);
            set2DSprite3(GetVif1Packet(), texture2, frame + 0x230, frame + 0x180, fptosi2 & 255);
        }
        // The second line: the bar's start, its middle repeated to the first line's width, its end.
        int n22 = 316 - (i2 >> 1);
        *Pointer<uint32_t>(frame + 0x240) = n22;
        *Pointer<uint32_t>(frame + 0x244) = 236;
        *Pointer<uint32_t>(frame + 0x248) = *Pointer<uint32_t>(frame + 0xf8);
        *Pointer<uint32_t>(frame + 0x24c) = *Pointer<uint32_t>(frame + 0xfc);
        set2DSprite3(GetVif1Packet(), texture2, frame + 0x240, frame + 0xf0, fptosi2 & 255);
        int n23 = *Pointer<uint32_t>(frame + 0xf8);
        int i4 = n23;
        int i5 = n22 + n23;
        int i6 = i2 - *Pointer<uint32_t>(n6);
        int n24;
        for (;;)
        {
            n24 = *Pointer<uint32_t>(n6);
            if (i4 >= i2 - n24)
                break;
            loopTurned();
            *Pointer<uint32_t>(frame + 0x250) = i5;
            *Pointer<uint32_t>(frame + 0x254) = 236;
            *Pointer<uint32_t>(frame + 0x258) = *Pointer<uint32_t>(frame + 0x108);
            *Pointer<uint32_t>(frame + 0x25c) = *Pointer<uint32_t>(frame + 0x10c);
            set2DSprite3(GetVif1Packet(), texture2, frame + 0x250, frame + 0x100, fptosi2 & 255);
            int n25 = *Pointer<uint32_t>(frame + 0x108);
            i5 += n25;
            i6 -= n25;
            i4 += n25;
        }
        *Pointer<uint32_t>(frame + 0x110) += n24 - i6;
        *Pointer<uint32_t>(n6) = i6;
        uint32_t n26 = *Pointer<uint32_t>(n6);
        *Pointer<uint32_t>(frame + 0x260) = i5;
        *Pointer<uint32_t>(frame + 0x264) = 236;
        *Pointer<uint32_t>(frame + 0x268) = n26;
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
        World &w = world();
        int n, n2, n3, n4, n5, areaCode, areas, n6, edAngle, edAngle2;
        int mode, n7, setMapParts, totalCount, n8, n9, nowFocusParts, width, n10, n11;
        int nowFocusParts2;
        Float f, f2, f3, angle, edGetLXf, edGetLYf, unitSize, f4, f5, f6;
        Float f7, f8, f9, f10, f11, alt, f12;
        bool c;
        Pointer<EditPartRecord> partsInfo;
        n = frame + 0xe0;
        f = asFloat(*Pointer<uint32_t>(0x2694a0));
        *Pointer<uint64_t>(n) = *Pointer<uint64_t>(0x269498);
        *Pointer<uint32_t>(n + 8) = f.bits;
        n2 = frame + 0xf0;
        f2 = asFloat(*Pointer<uint32_t>(0x2694b0));
        *Pointer<uint64_t>(n2) = *Pointer<uint64_t>(0x2694a8);
        *Pointer<uint32_t>(n2 + 8) = f2.bits;
        if (!w.editCursorZoomStarted)
        {
            w.editCursorZoom = 0;
            w.editCursorZoomStarted = 1;
        }
        n3 = frame + 0x100;
        f3 = asFloat(*Pointer<uint32_t>(0x2694c0));
        *Pointer<uint64_t>(n3) = *Pointer<uint64_t>(0x2694b8);
        *Pointer<uint32_t>(n3 + 8) = f3.bits;
        if (w.mapNo == 4)
            *Pointer<uint32_t>(frame + 0x100) = (asFloat(*Pointer<uint32_t>(frame + 0x100)) * asFloat(*Pointer<uint32_t>(0x2a1890))).bits;
        angle = CCameraFollow_GetAngle(0x1d34840);
        edGetLXf = EdGetLXf(2);
        edGetLYf = EdGetLYf(2);
        sceVu0CopyVector(frame + 0x90, *Pointer<uint32_t>(0x2a1f60) + 544);
        n4 = frame + 0x94;
        n5 = frame + 0x98;
        areaCode = CEditGround_GetAreaCode(w.editGround, asFloat(*Pointer<uint32_t>(frame + 0x90)), asFloat(*Pointer<uint32_t>(n4)), asFloat(*Pointer<uint32_t>(n5)));
        areas = 0;
        // The d-pad: the area's part moves by its unit.
        if (EdPadDown(61440, 2))
        {
            if (areaCode >= 0)
                areas = Pointer<CEditGround>(w.editGround)->areas[areaCode];
            if (areas)
            {
                unitSize = CEditArea_GetUnitSize(areas);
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
        f4 = edGetLXf * cosf(angle);
        f5 = f4 + edGetLYf * sinf(angle);
        f6 = edGetLYf * cosf(angle);
        f7 = f6 - edGetLXf * sinf(angle);
        sceVu0CopyVector(frame + 0x90, *Pointer<uint32_t>(0x2a1f60) + 544);
        if (areas)
        {
            if (CEditGround_GetAreaCode(w.editGround, asFloat(*Pointer<uint32_t>(frame + 0x90)) + f5, asFloat(*Pointer<uint32_t>(n4)), asFloat(*Pointer<uint32_t>(n5)) + f7) < 0)
            {
                f5 = 0.0f;
                f7 = 0.0f;
            }
        }
        else
        {
            // Off a part: ten times the zoom's speed.
            f8 = asFloat(*Pointer<uint32_t>((w.editCursorZoom << 2) + (frame + 0) + 256));
            f5 = 10.0f * f5 * f8;
            f7 = 10.0f * f7 * f8;
        }
        n6 = frame + 0xa0;
        *Pointer<Quad>(n6) = *Pointer<Quad>(0x2694d0);
        *Pointer<uint32_t>(frame + 0xa0) = f5.bits;
        *Pointer<uint32_t>(frame + 0xa8) = f7.bits;
        LimitEditCursorPos(frame + 0x90, n6);
        c = 0.0f == asFloat(*Pointer<uint32_t>(frame + 0xa0));
        if (c)
            c = 0.0f == asFloat(*Pointer<uint32_t>(frame + 0xa8));
        if (!c)
            w.drawPartsNameCount = 0;
        if (areas)
        {
            CEditArea_GetGrid(areas, frame + 0xb0, asFloat(*Pointer<uint32_t>(frame + 0x90)), asFloat(*Pointer<uint32_t>(n4)), asFloat(*Pointer<uint32_t>(n5)));
            f9 = CEditArea_GetUnitSize(areas) / 2.0f;
            *Pointer<uint32_t>(frame + 0x90) = (asFloat(*Pointer<uint32_t>(frame + 0xb0)) + f9).bits;
            *Pointer<uint32_t>(n5) = (asFloat(*Pointer<uint32_t>(frame + 0xb8)) + f9).bits;
            CFrame_SetPosition(*Pointer<uint32_t>(0x2a1f60), frame + 0x90);
        }
        MoveCamera(0x1d34840);
        CCameraFollow_SetDistance(0x1d34840, asFloat(Pointer<MoveEditCursorFrame>(frame + 0)->zoomDistances[w.editCursorZoom]));
        CCameraFollow_SetHeight(0x1d34840, asFloat(Pointer<MoveEditCursorFrame>(frame + 0)->zoomHeights[w.editCursorZoom]));
        if (w.mapNo == 4)
        {
            // Map 4: the distance and height scaled, the speed halved.
            CCameraFollow_SetDistance(0x1d34840, asFloat(*Pointer<uint32_t>(0x2a1a8c)) * asFloat(*Pointer<uint32_t>((w.editCursorZoom << 2) + (frame + 0) + 224)));
            CCameraFollow_SetHeight(0x1d34840, asFloat(*Pointer<uint32_t>(0x2a1890)) * asFloat(*Pointer<uint32_t>((w.editCursorZoom << 2) + (frame + 0) + 240)));
            *Pointer<uint32_t>(frame + 0x100) = (asFloat(*Pointer<uint32_t>(frame + 0x100)) * asFloat(*Pointer<uint32_t>(0x2a1890))).bits;
        }
        f10 = asFloat(*Pointer<uint32_t>((w.editCursorZoom << 2) + (frame + 0) + 256));
        CFrame_SetScale2(*Pointer<uint32_t>(0x2a1f60), f10, f10, f10);
        if (w.editCursorZoom >= 2)
            w.editCursorZoom = 0;
        CFrame_SetPosition2(*Pointer<uint32_t>(0x2a1f60), asFloat(*Pointer<uint32_t>(frame + 0x90)), asFloat(*Pointer<uint32_t>(n4)), asFloat(*Pointer<uint32_t>(n5)));
        sceVu0CopyVector(frame + 0xc0, *Pointer<uint32_t>(0x2a1f60) + 544);
        // The part's angle turned by keys (2 left, 1 right) once it reached the last one; -1..2, wrapping.
        if (asFloat(*Pointer<uint32_t>(0x2a1918)) * Float(int(w.edAngle)) / 2.0f == asFloat(w.edAngleNow))
        {
            if (EdPadDown(2, 2))
            {
                edAngle = w.edAngle;
                w.edAngleWas = edAngle;
                w.edAngle = edAngle - 1;
            }
            else if (EdPadDown(1, 2))
            {
                edAngle2 = w.edAngle;
                w.edAngleWas = edAngle2;
                w.edAngle = edAngle2 + 1;
            }
        }
        if (int(w.edAngle) >= 3)
            w.edAngle = -1;
        if (int(w.edAngle) < -1)
            w.edAngle = 2;
        w.edAngleNow = AngleInterpolate(asFloat(w.edAngleNow), asFloat(*Pointer<uint32_t>(0x2a1918)) * Float(int(w.edAngle)) / 2.0f, asFloat(*Pointer<uint32_t>(0x2a1870)), 0).bits;
        mode = w.editMenuStatus.mode;
        w.edPartsWas = w.nowFocusParts;
        w.nowFocusParts = CEditGround_GetParts(w.editGround, asFloat(*Pointer<uint32_t>(frame + 0x90)), asFloat(*Pointer<uint32_t>(n4)), asFloat(*Pointer<uint32_t>(n5)));
        if (!w.editCursorStaticStarted)
        {
            w.editCursorStatic = 0;
            w.editCursorStaticStarted = 1;
        }
        // Build (modes 0 and 1): a key sets the part.
        if (uint32_t(w.editMenuStatus.mode) < 2 && EdPadDown(64, 2))
        {
            n7 = 13;
            if (w.mapNo == 4)
                n7 = 333;
            setMapParts = CEditGround_SetMapParts(w.editGround, w.edCursorPart, asFloat(*Pointer<uint32_t>(frame + 0xc0)), asFloat(*Pointer<uint32_t>(frame + 0xc4)), asFloat(*Pointer<uint32_t>(frame + 0xc8)), w.edAngle);
            if (setMapParts >= 0)
            {
                CEditGround_SetBuildEffect(w.editGround, setMapParts);
                SndSePlay(n7, -1, 0);
                partsInfo = Pointer<EditPartRecord>(CEditPartsInfo_GetPartsInfo(0x1d19bf0, w.edCursorPart));
                // Mode 1, or the part's last one set: back to the move mode, the part and its angle dropped.
                if (w.editMenuStatus.mode != 1)
                {
                    if (!partsInfo)
                        goto L1;
                    totalCount = partsInfo->totalCount;
                    if (totalCount <= 0 || partsInfo->placedCount != totalCount)
                        goto L1;
                }
                mode = 3;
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
            n8 = frame + 0xc4;
            n9 = frame + 0xc8;
            CEditGround_SetFocusParts(w.editGround, asFloat(*Pointer<uint32_t>(frame + 0xc0)), asFloat(*Pointer<uint32_t>(n8)), asFloat(*Pointer<uint32_t>(n9)));
            if (EdPadDown(64, 2))
            {
                nowFocusParts = w.nowFocusParts;
                if (nowFocusParts)
                {
                    width = CMapParts_GetWidth(nowFocusParts);
                    if (width * CMapParts_GetHeight(w.nowFocusParts) > 0)
                    {
                        // A part with an area: its place kept (0x1D35C40, 0x1D359C0 with the ground's height), the cursor on it.
                        CMapParts_GetPosition(w.nowFocusParts, 0x1d35c40);
                        CMapParts_GetPosition(w.nowFocusParts, 0x1d359c0);
                        nowPartsCursorPos().y = CEditGround_GetAlt(w.editGround, asFloat(*Pointer<uint32_t>(frame + 0x90)), asFloat(*Pointer<uint32_t>(n4)), asFloat(*Pointer<uint32_t>(n5))).bits;
                        f11 = asFloat(*Pointer<uint32_t>(n4));
                        CMapParts_GetPosition(w.nowFocusParts, frame + 0x90);
                        *Pointer<uint32_t>(n4) = f11.bits;
                        nowCursorPos().y = f11.bits;
                    }
                }
                if (CEditGround_DeleteMapParts(w.editGround, frame + 0x118, frame + 0x11c, asFloat(*Pointer<uint32_t>(frame + 0xc0)), asFloat(*Pointer<uint32_t>(n8)), asFloat(*Pointer<uint32_t>(n9))) >= 0)
                {
                    // Picked up: build mode 1 with the part and its angle.
                    mode = 1;
                    n10 = *Pointer<uint32_t>(frame + 0x118);
                    w.edCursorPart = n10;
                    n11 = *Pointer<uint32_t>(frame + 0x11c);
                    w.edAngle = n11;
                    w.edAngleNow = (asFloat(*Pointer<uint32_t>(0x2a1918)) * Float(n11) / 2.0f).bits;
                    w.edAngleWas = n11;
                    w.editMenuStatus.part = n10;
                }
            }
        }
        w.editMenuStatus.mode = mode;
        if (CGamePad_Down2(kPad, 64))
            CEditGround_Clear(w.editGround);
        if (CGamePad_Down2(kPad, 32))
            CEditGround_Save(w.editGround, 0);
        if (CGamePad_Down2(kPad, 16))
            CEditGround_Load(w.editGround, 0);
        // On the ground's area the cursor stays above the ground.
        if (CEditGround_GetAreaCode(w.editGround, asFloat(*Pointer<uint32_t>(frame + 0x90)), asFloat(*Pointer<uint32_t>(n4)), asFloat(*Pointer<uint32_t>(n5))) >= 0)
        {
            alt = CEditGround_GetAlt(w.editGround, asFloat(*Pointer<uint32_t>(frame + 0x90)), asFloat(*Pointer<uint32_t>(n4)), asFloat(*Pointer<uint32_t>(n5)));
            f12 = asFloat(*Pointer<uint32_t>(n4));
            if (f12 < alt)
                *Pointer<uint32_t>(n4) = CEditGround_GetAlt(w.editGround, asFloat(*Pointer<uint32_t>(frame + 0x90)), f12, asFloat(*Pointer<uint32_t>(n5))).bits;
        }
        CFrame_SetPosition2(*Pointer<uint32_t>(0x2a1f60), asFloat(*Pointer<uint32_t>(frame + 0x90)), asFloat(*Pointer<uint32_t>(n4)), asFloat(*Pointer<uint32_t>(n5)));
        sceVu0CopyVector(0x1d35c50, frame + 0x90);
        // The message window: the part's atora message (a new part closes the old one), held while it moves.
        nowFocusParts2 = w.nowFocusParts;
        if (nowFocusParts2)
        {
            if (CMapParts_GetWidth(nowFocusParts2) >= 2)
                CMapParts_GetHeight(w.nowFocusParts);
            editNameMes().textVars[0] = GetAtraMsgNo(w.mapNo, Pointer<CMapParts>(w.nowFocusParts)->partsNo);
            if (w.edPartsWas != w.nowFocusParts)
                ClsMes_MakeMesWin(0x1d21450, -1);
            if (w.drawPartsNameCount > 0)
            {
                ClsMes_MakeMesWin(0x1d21450, -1);
                w.partsNameNum = -1;
            }
            else
            {
                ClsMes_MakeMesWin(0x1d21450, 1);
                w.partsNameNum = editNameMes().cols;
            }
        }
        else
            ClsMes_MakeMesWin(0x1d21450, -1);
        w.drawPartsNameCount--;
        if (w.drawPartsNameCount < 0)
            w.drawPartsNameCount = 0;
        CCameraFollow_FollowOn(0x1d34840);
        CCameraFollow_SetFollow(0x1d34840, asFloat(*Pointer<uint32_t>(frame + 0x90)), asFloat(*Pointer<uint32_t>(n4)), asFloat(*Pointer<uint32_t>(n5)));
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
    DC_FUNCTION(0x17f2c0, "MoveCamera__FP13CCameraFollow", void, MoveCamera, (int camera))
    {
        Float rXf = CGamePad_GetRXf(0x1cbc540);
        CCameraFollow_AddHeight(camera, -CGamePad_GetRYf(0x1cbc540));
        if (!world().edDebugCamera && CCameraFollow_GetHeight(camera) > 30.0f)
            CCameraFollow_SetHeight(camera, 30.0f);
        CCameraFollow_AddAngle(camera, asFloat(*Pointer<uint32_t>(0x2a19e0)) * -rXf);
        if (0.0f != rXf)
            return;
        if (CGamePad_On(0x1cbc540, 8))
            CCameraFollow_AddAngle(camera, asFloat(*Pointer<uint32_t>(0x2a1a28)));
        if (!CGamePad_On(0x1cbc540, 4))
            return;
        CCameraFollow_AddAngle(camera, asFloat(*Pointer<uint32_t>(0x2a1968)));
    }

    // void MoveChara(): the town's frame: the event lock, the main character moved (MoveCharacter) or the debug
    // camera, the follow camera, the villagers.
    DC_FUNCTION(0x17f460, "MoveChara__Fv", void, MoveChara, ())
    {
        Frame<0x100> frame;
        World &w = world();
        edMoveCharaInfo().scale = w.editNowTime;
        edMoveCharaInfo().camera = 0x1d34540;
        CCameraFollow_FollowOff(0x1d35440);
        edMoveCharaInfo().viewCamera = 0x1d35440;
        edMoveCharaInfo().eventLock = w.edEventLock;
        edMoveCharaInfo().chara = w.edChara;
        edMoveCharaInfo().inside = 0;
        edMoveCharaInfo().ground = w.editGround;
        Pointer<EditMapInfo> editMapList(w.editMapList);
        edMoveCharaInfo().eventPoints = editMapList.address + 0x23260;
        edMoveCharaInfo().eventPointsNum = editMapList->eventPointCount;
        edMoveCharaInfo().modeFlag = uint32_t(w.gameMode ^ 16) < 1;
        EdMoveChara();
        int systemEvent = edMoveCharaInfo().systemEvent;
        if (systemEvent > 0)
            RunSystemEvent(systemEvent, 0x1d34540);
        else
        {
            int event = edMoveCharaInfo().event;
            if (event > 0)
                RunEvent(event, 0x1d34540);
            else if (edMoveCharaInfo().eventHit)
            {
                if (Pointer<EdEventParam>(0x1d196a0)->kind == 1)
                {
                    if (!strcmp(edMoveCharaInfo().eventParam.point + 48, 0x29ac80))
                        RunEvent(130, 0x1d34540);
                    else if (EdPadDown(64, 1) && !EdCheckViewMode() && !w.edEventLock)
                    {
                        Pointer<EdEventPoint> point(Pointer<EdEventParam>(0x1d196a0)->point);
                        if (int(point->value24) > 0)
                        {
                            int edInitGotoInterior = EdInitGotoInterior(0x1d3d1d0, 0x1d196a0);
                            RunEvent(edInitGotoInterior, w.talkCamera);
                        }
                        else
                            GotoInterior(point.address + 48, Pointer<EdEventParam>(0x1d196a0)->partsObject, point->side, 0x1d196a0, -1);
                    }
                }
            }
            else
            {
                if (w.edFrames >= 61)
                {
                    Pointer<CMainChara> edChara(w.edChara);
                    callAt<void>(Pointer<CCharacterVtbl>(edChara->chara.vtable)->getPositionPtr, int(edChara.address), int(frame + 0x30));
                    Pointer<CMapParts> parts(CEditGround_GetParts(w.editGround, asFloat(Pointer<FVector>(frame + 0x30)->x), asFloat(Member(FVector, y, frame + 0x34)), asFloat(Member(FVector, z, frame + 0x38))));
                    if (parts)
                    {
                        int partsNo = parts->partsNo;
                        Pointer<EditPartRecord> partsInfo(CEditPartsInfo_GetPartsInfo(0x1d19bf0, partsNo));
                        if (partsInfo && partsInfo->atla14 == 2 && !(partsInfo->flags & 1) && CEditPartsInfo_CheckComplete(0x1d19bf0, partsNo))
                            FadeOutToEvent(partsNo + 200, 0);
                    }
                }
                if (CGamePad_Down(0x1cbc540, 64))
                {
                    Pointer<CMainChara> edChara2(w.edChara);
                    callAt<void>(Pointer<CCharacterVtbl>(edChara2->chara.vtable)->getPositionPtr, int(edChara2.address), int(frame + 0x30));
                    int n = frame + 0x34;
                    Pointer<CMapParts> parts2(CEditGround_GetParts(w.editGround, asFloat(Pointer<FVector>(frame + 0x30)->x), asFloat(Member(FVector, y, uint32_t(n))), asFloat(Member(FVector, z, frame + 0x38))));
                    if (parts2)
                    {
                        CMapParts_GetPosition(parts2, frame + 0x50);
                        callAt<void>(Pointer<CObjectFrameVtbl>(parts2->vtable)->getRotationPtr, int(parts2.address), int(frame + 0x40));
                        sceVu0UnitMatrix(frame + 0x60);
                        int n2 = frame + 0x44;
                        int n3 = frame + 0x60;
                        sceVu0RotMatrixY(n3, n3, asFloat(*Pointer<uint32_t>(n2)));
                        sceVu0CopyVector(frame + 0x90, frame + 0x50);
                        Member(FMatrix, m33, frame + 0x9c) = Float(1.0f).bits;
                        sceVu0InversMatrix(frame + 0xa0, frame + 0x60);
                        Member(FVector, w, frame + 0x3c) = Float(1.0f).bits;
                        int n4 = frame + 0x30;
                        sceVu0ApplyMatrix(n4, frame + 0xa0, n4);
                        Pointer<CMainChara> edChara3(w.edChara);
                        callAt<void>(Pointer<CCharacterVtbl>(edChara3->chara.vtable)->getRotationPtr, int(edChara3.address), int(frame + 0x30), n4);
                        Float f = asFloat(Member(FVector, y, uint32_t(n))) - asFloat(*Pointer<uint32_t>(n2));
                        Member(FVector, y, uint32_t(n)) = f.bits;
                        if (f > asFloat(*Pointer<uint32_t>(0x2a1918)))
                            Member(FVector, y, uint32_t(n)) = (asFloat(Member(FVector, y, uint32_t(n))) - asFloat(*Pointer<uint32_t>(0x2a1aa0))).bits;
                        Float y = asFloat(Member(FVector, y, uint32_t(n)));
                        if (y < asFloat(*Pointer<uint32_t>(0x2a1b24)))
                            Member(FVector, y, uint32_t(n)) = (y + asFloat(*Pointer<uint32_t>(0x2a1b28))).bits;
                    }
                    else
                    {
                        Pointer<CMainChara> edChara4(w.edChara);
                        callAt<void>(Pointer<CCharacterVtbl>(edChara4->chara.vtable)->getRotationPtr, int(edChara4.address), int(frame + 0x30));
                    }
                }
            }
        }
        Float motionTimeA = asFloat(edMoveCharaInfo().motionTimeA);
        Float motionTimeB = asFloat(edMoveCharaInfo().motionTimeB);
        if (CheckMotionTime(motionTimeA, motionTimeB, 74.0f))
        {
            Pointer<CMainChara> edChara5(w.edChara);
            callAt<void>(Pointer<CCharacterVtbl>(edChara5->chara.vtable)->getPositionPtr, int(edChara5.address), int(frame + 0xe0), Float(motionTimeA), Float(motionTimeB), Float(74.0f));
            CRunEffect_Set(0x1d34460, frame + 0xe0);
        }
        Float motionTimeA2 = asFloat(edMoveCharaInfo().motionTimeA);
        Float motionTimeB2 = asFloat(edMoveCharaInfo().motionTimeB);
        if (CheckMotionTime(motionTimeA2, motionTimeB2, 84.0f))
        {
            Pointer<CMainChara> edChara6(w.edChara);
            callAt<void>(Pointer<CCharacterVtbl>(edChara6->chara.vtable)->getPositionPtr, int(edChara6.address), int(frame + 0xf0), Float(motionTimeA2), Float(motionTimeB2), Float(84.0f));
            CRunEffect_Set(0x1d34460, frame + 0xf0);
        }
        if (w.gameMode != 1)
            return;
        if (w.mapNo < 10)
        {
            EdMoveVillager(0x1d329d0);
            return;
        }
        EdMoveVillagerSubMap(0x1d329d0);
    }

    // int EditLoop(): the town's frame by its GameMode: the pad, the view mode, the edit mode (MainEditMode), the
    // events, the menus, the map list, the doors into the interiors (EditInLoop), the fades, the sound, the map jumps;
    // MainDraw. 1 when it leaves for a map jump.
    DC_FUNCTION(0x1797e0, "EditLoop__Fv", int, EditLoop, ())
    {
        Frame<0x3f0> frame;
        World &w = world();
        Pointer<CSaveData> configData;
        int gameMode, editInLoop, edBeforeInBgm, outsideNo, i, n, i2, edMapListCursor, edMapListTop, sprintf2;
        int fptosi2, edFadeEventPending, i3, n2, n3, n4, i4, i5, n5, n6;
        int mode, mapEscape, i6, gameMode2, gameMode3, gameMode4, i7, i8, gameMode5, texture2;
        int edInitModeFinish, n7, gotoMenu, gameMode6, nearParts, i9, n8, eventNo, startSystemEvent, gameMode7;
        int edNowMap, edExitDelay;
        Pointer<CMainChara> edChara, edChara2, edChara3, edChara4, edChara5, edChara6, edChara7, edChara8, edChara9, edChara10;
        Pointer<CMainChara> edChara11, edChara12, edChara13, edChara14;
        Float f, f2, angleH, f3, x, f4, y, z;
        Pointer<decomp::CCamera> talkCamera, talkCamera2, talkCamera3, talkCamera4, talkCamera5, talkCamera6, talkCamera7;
        Pointer<ReadBGRequest> readBGFile;
        Pointer<SaveGround> grdData;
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
        w.edExchangeInfo.chara = w.edChara;
        w.edExchangeInfo.word0C = w.editGround;
        w.edExchangeInfo.word18 = w.talkCamera;
        w.edExchangeInfo.word10 = w.edIbox0Model;
        w.edExchangeInfo.word14 = 0x1d35750;
        EdSetFlag();
        edEventInfo().nowTime = w.editNowTime;
        Pointer<CEditGround>(w.editGround)->focusPart = -1;
        configData = Pointer<CSaveData>(CSaveData_GetConfigData(w.saveDataPtr));
        if (configData->messageSpeed)
            editMes1().textSpeedNormal = *Pointer<uint32_t>(0x2a1890);
        else
            editMes1().textSpeedNormal = *Pointer<uint32_t>(0x2a186c);
        gameMode = w.gameMode;
        if (gameMode == 12)
        {
            w.edInterior = 1;
            editInLoop = EditInLoop();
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
                Pointer<IntRect>(frame + 0x3a0)->x = 0;
                Member(IntRect, y, frame + 0x3a4) = 0;
                Member(IntRect, w, frame + 0x3a8) = Float(Float::raw(0x2800)).bits;
                Member(IntRect, h, frame + 0x3ac) = Float(Float::raw(0xe00)).bits;
                MGFillBox(frame + 0x3a0, 0, 0, 0, 128);
                MGEndFrame();
                CTextureManager_DeleteTextureBlock(0x1c75870, 15);
                edNPCBuffer().used = 0;
                edVillagerBuffer().used = 0;
                InitWorkBuffer();
                EdSelectVillager(0x1d329d0, asFloat(w.editNowTime), w.editMapList);
                EdInitVilager(0x1d329d0, w.edExchangeInfo.word0C, 0);
                EdInitVilagerPosition(0x1d25b90, 0x1d329d0, w.editGround, 0);
                MGBeginFrame();
                Pointer<IntRect>(frame + 0x3b0)->x = 0;
                Member(IntRect, y, frame + 0x3b4) = 0;
                Member(IntRect, w, frame + 0x3b8) = Float(Float::raw(0x2800)).bits;
                Member(IntRect, h, frame + 0x3bc) = Float(Float::raw(0xe00)).bits;
                MGFillBox(frame + 0x3b0, 0, 0, 0, 128);
                if (EdSearchEvent(frame + 0x50, 0x1d1b500, w.edDoorObjects, asFloat(w.editNowTime)))
                {
                    sceVu0CopyVector(0x1d35950, frame + 0x60);
                    sceVu0CopyVector(0x1d35960, frame + 0x80);
                    sceVu0CopyVector(0x1d35970, frame + 0x70);
                }
                edChara = Pointer<CMainChara>(w.edChara);
                callAt<void>(Pointer<CCharacterVtbl>(edChara->chara.vtable)->setPositionPtr, int(edChara.address), int(0x1d35950));
                f = asFloat(*Pointer<uint32_t>(0x2a1918));
                f2 = asFloat(fixCharaRot().y) + f;
                if (f2 > f)
                    f2 -= asFloat(*Pointer<uint32_t>(0x2a1aa0));
                edChara2 = Pointer<CMainChara>(w.edChara);
                callAt<void>(Pointer<CCharacterVtbl>(edChara2->chara.vtable)->setRotationXyz, int(edChara2.address), Float(asFloat(fixCharaRot().x)), Float(f2), Float(asFloat(fixCharaRot().z)));
                CCameraFollow_FollowOff(0x1d34540);
                CCamera_SetPos(0x1d34540, 0x1d35970);
                CCamera_SetRef2(0x1d34540, asFloat(fixCharaPos().x), 14.0f + asFloat(fixCharaPos().y), asFloat(fixCharaPos().z));
                CCameraFollow_Step(0x1d34540, -1);
                CCamera_GetDir(0x1d34540, frame + 0xb0);
                angleH = CCamera_GetAngleH(0x1d34540);
                CCameraFollow_FollowOn(0x1d34540);
                CCameraFollow_SetAngleSoon(0x1d34540, angleH);
                edChara3 = Pointer<CMainChara>(w.edChara);
                callAt<void>(Pointer<CCharacterVtbl>(edChara3->chara.vtable)->clothStep, int(edChara3.address), int(-1), Float(angleH));
                sceGsSyncV();
                sceGsSyncV();
                EdInitSoundSrc();
                PlayAmbient(asFloat(w.editNowTime));
                EdSetAmbientVol(1.0f);
                edBeforeInBgm = w.edBeforeInBgm;
                if (edBeforeInBgm >= 0)
                    SndBgmLoad(edBeforeInBgm);
                sceGsSyncV();
                sceGsSyncV();
                EdFadeIn(64, 0.0f, 0.0f, 0.0f);
                w.gameMode = 1;
                if (int(*Pointer<uint32_t>(0x2a2828)) >= 0)
                {
                    SndSetCamera(0x1d34540);
                    EdDoorCloseSe(*Pointer<uint32_t>(0x2a2828), 0x1d35950);
                }
                if (w.mapNo < 5)
                    EdWalkToEditMes(60);
                outsideNo = edEventInfo().outsideNo;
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
            for (i = 0; turn(i < 64); i++)
            {
                n = i << 2;
                Element(EdMapListNames, names, uint32_t(n + 0x1d3b850)) = *Pointer<uint32_t>(*Pointer<uint32_t>(0x2a28d0) + n);
            }
            for (i2 = 0; turn(*Pointer<uint8_t>(Element(EdMapListNames, names, uint32_t((i2 << 2) + 0x1d3b850)))); i2++)
            {
            }
            CGamePad_SetAutoRepeat(0x1cbc540, 20480, 20, 5);
            if (CGamePad_Down(0x1cbc540, 16384))
                w.edMapListCursor++;
            if (CGamePad_Down(0x1cbc540, 4096))
                w.edMapListCursor--;
            if (w.edMapListCursor < 0)
                w.edMapListCursor = 0;
            if (w.edMapListCursor >= i2)
                w.edMapListCursor = i2 - 1;
            w.edMapListTop = 0;
            edMapListCursor = w.edMapListCursor;
            if (edMapListCursor >= 14)
                w.edMapListTop = edMapListCursor - 13;
            *Pointer<uint64_t>(frame + 0x3e8) = *Pointer<uint64_t>(0x2a1f68);
            debugFont().textLen = 0;
            for (edMapListTop = w.edMapListTop; turn(edMapListTop < w.edMapListTop + 14); edMapListTop++)
            {
                sprintf2 = sprintf(int(debugFont().textLen + 0x1d32f70 + 28), int(0x29aad8), int(*Pointer<uint32_t>(((uint32_t(edMapListTop ^ w.edMapListCursor) < 1) << 2) + (frame + 0) + 1000)), int(Element(EdMapListNames, names, uint32_t((edMapListTop << 2) + 0x1d3b850))));
                debugFont().textLen += sprintf2;
            }
            CTextureManager_ReloadTexture(0x1c75870, GetVif1Packet(), 31);
            CDebugFont_Draw(0x1d32f70);
            if (CGamePad_Down(0x1cbc540, 32))
            {
                f3 = asFloat(w.editNowTime) / 3.0f;
                fptosi(f3);
                fptosi2 = fptosi(f3);
                EdMapJump(fptosi2, Element(EdMapListNames, names, uint32_t((w.edMapListCursor << 2) + 0x1d3b850)));
                w.gameMode = 12;
                do
                {
                } while (turn(ReadBGSync()));
                strcpy(0x1d35980, Element(EdMapListNames, names, uint32_t((w.edMapListCursor << 2) + 0x1d3b850)));
                EditInInit(asFloat(w.editNowTime), 0x1d35980);
            }
            if (CGamePad_On(0x1cbc540, 256) && CGamePad_On(0x1cbc540, 2048))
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
                    w.talkCamera = 0x1d34540;
                else
                    w.talkCamera = 0x1d35440;
                if (!EdCheckViewMode())
                {
                    talkCamera = Pointer<decomp::CCamera>(w.talkCamera);
                    callAt<void>(Pointer<CCameraVtbl>(talkCamera->vtable)->step, int(talkCamera.address), 1);
                }
                if (w.edFadeEventPending)
                {
                    w.gotoReturnMenu = 0;
                    if (EdFadeOutCheck())
                    {
                        edFadeEventPending = w.edFadeEventPending;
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
                w.talkCamera = 0x1d34e40;
                TalkMode();
                MainEditMode();
                talkCamera2 = Pointer<decomp::CCamera>(w.talkCamera);
                callAt<void>(Pointer<CCameraVtbl>(talkCamera2->vtable)->step, int(talkCamera2.address), 1);
                w.drawNpcCursor = 0;
                w.drawClock = 0;
                break;
            case 3:
                if (w.edLoadFrames < 140)
                    ReadBG();
                for (i3 = 0; turn(i3 < 10); i3++)
                {
                    n2 = i3 * 33;
                    n3 = n2 * 160;
                    n4 = n3 + 0x1d25b90;
                    if (CNPCharacter_CheckDraw(n4))
                        CNPCharacter_Step(n4);
                    else
                        Member(CNPCharacter, on, uint32_t(n3 + 0x1d26ffc)) = 0;
                }
                if (w.edLoadFrames == 140)
                {
                    edVillagerBuffer().used = 0;
                    StartReadBG();
                    EdSelectVillager(0x1d329d0, asFloat(w.editNowTime), w.editMapList);
                    EdInitVilager(0x1d329d0, w.editGround, w.edVillagerPick);
                }
                w.talkCamera = 0x1d34540;
                edChara4 = Pointer<CMainChara>(w.edChara);
                Pointer<FVector3>(callAt<int>(Pointer<CCharacterVtbl>(edChara4->chara.vtable)->getVelocity, int(edChara4.address)))->y = 0;
                edChara5 = Pointer<CMainChara>(w.edChara);
                edChara5->chara.motionNo = 0;
                edChara5->chara.motionFlags = 0;
                edChara5->chara.motionOverride = Float(-1.0f).bits;
                edChara6 = Pointer<CMainChara>(w.edChara);
                callAt<void>(Pointer<CCharacterVtbl>(edChara6->chara.vtable)->step, int(edChara6.address));
                edChara7 = Pointer<CMainChara>(w.edChara);
                callAt<void>(Pointer<CCharacterVtbl>(edChara7->chara.vtable)->clothStep, int(edChara7.address), 0);
                edChara8 = Pointer<CMainChara>(w.edChara);
                callAt<void>(Pointer<CCharacterVtbl>(edChara8->chara.vtable)->shadowStep, int(edChara8.address));
                MainEditMode();
                w.edLoadFrames--;
                talkCamera3 = Pointer<decomp::CCamera>(w.talkCamera);
                callAt<void>(Pointer<CCameraVtbl>(talkCamera3->vtable)->step, int(talkCamera3.address), 1);
                if (w.edLoadFrames < 0)
                {
                    do
                    {
                    } while (turn(ReadBGSync()));
                    for (i4 = 54; turn(i4 < 64); i4++)
                        CTextureManager_DeleteTextureBlock(0x1c75870, i4);
                    CTextureManager_CleanUpBuffer(0x1c75870);
                    for (i5 = 0; turn(i5 < 10); i5++)
                    {
                        readBGFile = Pointer<ReadBGRequest>(GetReadBGFile(i5));
                        if (readBGFile)
                        {
                            n5 = i5 * 33;
                            n6 = n5 * 160 + 0x1d25b90;
                            EdLoadVillager2(readBGFile->data, n6 + 5192, n6, 0x1d1b360);
                        }
                    }
                    EdInitVilagerPosition(0x1d25b90, 0x1d329d0, w.editGround, 0);
                    w.edLoadFrames = 0;
                    w.gameMode = 1;
                    EdFadeIn(64, 0.0f, 0.0f, 0.0f);
                }
                break;
            case 4:
                CGamePad_SetAutoRepeat(0x1cbc540, 61440, 20, 5);
                w.talkCamera = 0x1d34840;
                MainEditMode();
                EditMode();
                talkCamera4 = Pointer<decomp::CCamera>(w.talkCamera);
                callAt<void>(Pointer<CCameraVtbl>(talkCamera4->vtable)->step, int(talkCamera4.address), 1);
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
                    mode = w.editMenuStatus.mode;
                    if (mode != 5)
                    {
                        if (mode != 3)
                        {
                            if (!mode)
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
                CTextureManager_ReloadTexture(0x1c75870, GetVif1Packet(), 16);
                w.mapEscape = -1;
                EditPartsObjectOnOff();
                if (EdMenuMode())
                {
                    w.gameMode = 1;
                    EdExitMenu();
                    mapEscape = w.mapEscape;
                    if (mapEscape >= 0)
                    {
                        MapJump(mapEscape, -1);
                        edEventInfo().iArgs[0] = w.mapEscape;
                        RunSystemEvent(2, w.talkCamera);
                        w.mapEscape = -1;
                    }
                    EdInitVillagerOnOff(0x1d25b90, 0x1d329d0, w.editGround);
                    return 0;
                }
                break;
            case 11:
                if (w.edFadeFrames == 156)
                    EdMapJump(EdGetTime(asFloat(w.editNowTime)), 0x1d35980);
                if (w.edFadeFrames < 156)
                    ReadBG();
                if (w.doorOpen)
                    w.talkCamera = 0x1d34540;
                OpenDoorMode();
                MainEditMode();
                w.edFadeFrames--;
                talkCamera5 = Pointer<decomp::CCamera>(w.talkCamera);
                callAt<void>(Pointer<CCameraVtbl>(talkCamera5->vtable)->step, int(talkCamera5.address), 1);
                if (w.edFadeFrames == 100 && int(*Pointer<uint32_t>(0x2a2828)) >= 0)
                {
                    edChara9 = Pointer<CMainChara>(w.edChara);
                    callAt<void>(Pointer<CCharacterVtbl>(edChara9->chara.vtable)->getPositionPtr, int(edChara9.address), int(frame + 0xc0));
                    EdDoorOpenSe(*Pointer<uint32_t>(0x2a2828), frame + 0xc0);
                }
                if (w.edFadeFrames < 150 && EdFadeOutCheck())
                    w.edFadeFrames = -1;
                if (w.edFadeFrames < 0)
                {
                    w.edFadeFrames = 0;
                    w.gameMode = 12;
                    EdStopSoundSrc();
                    EdSetAmbientVol(asFloat(*Pointer<uint32_t>(0x2a1a80)));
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
                    Pointer<IntRect>(frame + 0x3c0)->x = 0;
                    Member(IntRect, y, frame + 0x3c4) = 0;
                    Member(IntRect, w, frame + 0x3c8) = Float(Float::raw(0x2800)).bits;
                    Member(IntRect, h, frame + 0x3cc) = Float(Float::raw(0xe00)).bits;
                    MGFillBox(frame + 0x3c0, 0, 0, 0, 128);
                    MGEndFrame();
                    for (i6 = 0; turn(i6 < 10); i6++)
                        CTextureManager_DeleteTextureBlock(0x1c75870, i6 + 54);
                    CTextureManager_CleanUpBuffer(0x1c75870);
                    do
                    {
                    } while (turn(ReadBGSync()));
                    sceGsSyncV();
                    EdSelectVillager(0x1d329d0, asFloat(w.editNowTime), w.editMapList);
                    EditInInit(asFloat(w.editNowTime), 0x1d35980);
                    MGBeginFrame();
                    Pointer<IntRect>(frame + 0x3d0)->x = 0;
                    Member(IntRect, y, frame + 0x3d4) = 0;
                    Member(IntRect, w, frame + 0x3d8) = Float(Float::raw(0x2800)).bits;
                    Member(IntRect, h, frame + 0x3dc) = Float(Float::raw(0xe00)).bits;
                    MGFillBox(frame + 0x3d0, 0, 0, 0, 128);
                    CMenuItemStep_CheckItemVolume(0x1dabc10);
                    return 0;
                }
                break;
            case 14:
                w.talkCamera = 0x1d35140;
                MainEditMode();
                EventMode();
                VillagerCollision();
                EdEventNPCStep();
                talkCamera6 = Pointer<decomp::CCamera>(w.talkCamera);
                callAt<void>(Pointer<CCameraVtbl>(talkCamera6->vtable)->step, int(talkCamera6.address), 1);
                w.drawNpcCursor = 0;
                w.drawClock = 0;
                w.gotoReturnMenu = 0;
                break;
            default:
                w.drawClock = 0;
                MainMode();
                MainEditMode();
                if (!EdCheckViewMode())
                    w.talkCamera = 0x1d34540;
                else
                    w.talkCamera = 0x1d35440;
                if (!EdCheckViewMode())
                {
                    talkCamera7 = Pointer<decomp::CCamera>(w.talkCamera);
                    callAt<void>(Pointer<CCameraVtbl>(talkCamera7->vtable)->step, int(talkCamera7.address), 1);
                }
                break;
            }
        }
        CCamera_GetCameraMatrix(w.talkCamera, frame + 0xd0);
        CCamera_GetPos(w.talkCamera, frame + 0x110);
        MGSetViewMatrix2(frame + 0xd0, frame + 0x110);
        gameMode2 = w.gameMode;
        if (gameMode2 != 4 && gameMode2 != 5 && gameMode2 != 10)
        {
            if (w.edViewTimer > 0)
                CEditGround_EditAreaClip(w.editGround, w.talkCamera, -1.0f);
            else
                CEditGround_EditAreaClip(w.editGround, w.talkCamera, Float(20000));
        }
        gameMode3 = w.gameMode;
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
                ClsMes_MakeMesWin(0x1d21450, -1);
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
            edChara10 = Pointer<CMainChara>(w.edChara);
            callAt<void>(Pointer<CCharacterVtbl>(edChara10->chara.vtable)->getPositionPtr, int(edChara10.address), int(frame + 0x120));
        }
        else
            sceVu0CopyVector(frame + 0x120, *Pointer<uint32_t>(0x2a1f60) + 544);
        if ((w.edDebugMove > 0 || w.mapNo < 5) && EdPadDown(256, 2) && !EdCheckViewMode() && !w.edStopDay)
        {
            gameMode4 = w.gameMode;
            if (gameMode4 == 1)
            {
                w.edViewTimer = 30;
                w.gameMode = 4;
                CCameraFollow_SetAngleSoon(0x1d34840, CCameraFollow_GetAngle(0x1d34540));
                CCamera_GetPos(0x1d34540, frame + 0x130);
                CCamera_SetPos(0x1d34840, frame + 0x130);
                CCamera_GetRef(0x1d34540, frame + 0x130);
                CCamera_SetRef(0x1d34840, frame + 0x130);
                edChara11 = Pointer<CMainChara>(w.edChara);
                callAt<void>(Pointer<CCharacterVtbl>(edChara11->chara.vtable)->getPositionPtr, int(edChara11.address), int(frame + 0x130));
                w.edAngle = 0;
                w.edAngleWas = 0;
                w.edAngleNow = 0;
                edChara12 = Pointer<CMainChara>(w.edChara);
                callAt<void>(Pointer<CCharacterVtbl>(edChara12->chara.vtable)->getPositionPtr, int(edChara12.address), int(frame + 0x130));
                CFrame_SetPosition(*Pointer<uint32_t>(0x2a1f60), frame + 0x130);
                sceVu0CopyVector(0x1d359c0, *Pointer<uint32_t>(0x2a1f60) + 544);
                sceVu0CopyVector(0x1d35c40, *Pointer<uint32_t>(0x2a1f60) + 544);
                sceVu0CopyVector(0x1d35c50, *Pointer<uint32_t>(0x2a1f60) + 544);
                w.nowFocusParts = 0;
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
                CGamePad_AutoRepeatOff(0x1cbc540);
                if (CheckEditToWalk(frame + 0x130))
                {
                    w.gameMode = 1;
                    edChara13 = Pointer<CMainChara>(w.edChara);
                    callAt<void>(Pointer<CCharacterVtbl>(edChara13->chara.vtable)->setPositionPtr, int(edChara13.address), int(frame + 0x130));
                    CCameraFollow_SetAngleSoon(0x1d34540, CCameraFollow_GetAngle(0x1d34840));
                    CCamera_GetPos(0x1d34840, frame + 0x130);
                    CCamera_SetPos(0x1d34540, frame + 0x130);
                    CCamera_GetRef(0x1d34840, frame + 0x130);
                    CCamera_SetRef(0x1d34540, frame + 0x130);
                    i7 = 0;
                    grdData = Pointer<SaveGround>(CSaveData_GetGrdData(w.saveDataPtr, w.mapNo));
                    if (grdData && !grdData->requestEvent)
                    {
                        for (i8 = 0; turn(i8 < 24); i8++)
                        {
                            if (Element(EditPartsInfo, requests, uint32_t((i8 << 2) + 0x1d19bf4)))
                                i7++;
                        }
                        if (i7 == editPartsInfo().goalCount)
                            FadeOutToEvent(131, 9);
                    }
                    if (w.mapNo == 1 && !CSaveData_GetGameFlag(w.saveDataPtr, 20) && editPartsInfo().requests[16])
                        FadeOutToEvent(11, 10);
                }
                EdInitVilagerPosition(0x1d25b90, 0x1d329d0, w.editGround, frame + 0x130);
            }
        }
        if (w.edViewTimer > 0)
            CCamera_SetSpeed(0x1d34840, 10.0f);
        else
            CCamera_SetSpeed(0x1d34840, 8.0f);
        if (w.edViewTimer < 0)
            w.edViewTimer = 0;
        w.edViewTimer--;
        gameMode5 = w.gameMode;
        if (gameMode5 == 5 || gameMode5 == 7)
        {
            texture2 = CTextureManager_GetTexture2(0x1c75870, 0x29aae0, -1);
            edInitModeFinish = EdInitModeFinish(w.talkCamera, texture2);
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
            n7 = 2;
            gotoMenu = w.gotoMenu;
            if (gotoMenu)
            {
                n7 = gotoMenu;
                w.gotoMenu = 0;
            }
            if (EdInitMenu(n7))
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
        gameMode6 = w.gameMode;
        if (gameMode6 != 6 && gameMode6 != 4 && w.edFrames >= 11)
        {
            CCamera_GetPos(w.talkCamera, frame + 0x140);
            CCamera_GetDir(w.talkCamera, frame + 0x150);
            x = asFloat(Pointer<FVector>(frame + 0x140)->x);
            f4 = Float(550);
            Member(BoxCorners, minX, frame + 0x170) = (x - f4).bits;
            y = asFloat(Member(FVector, y, frame + 0x144));
            Member(BoxCorners, minY, frame + 0x174) = (y - f4).bits;
            z = asFloat(Member(FVector, z, frame + 0x148));
            Member(BoxCorners, minZ, frame + 0x178) = (z - f4).bits;
            Member(BoxCorners, minW, frame + 0x17c) = 0x3f800000;
            Pointer<BoxCorners>(frame + 0x160)->maxX = (f4 + x).bits;
            Member(BoxCorners, maxY, frame + 0x164) = (f4 + y).bits;
            Member(BoxCorners, maxZ, frame + 0x168) = (f4 + z).bits;
            Member(BoxCorners, maxW, frame + 0x16c) = 0x3f800000;
            nearParts = CEditGround_GetNearParts(w.editGround, frame + 0x180, 64, frame + 0x160, 0);
            for (i9 = 0; turn(i9 < nearParts); i9++)
            {
                n8 = (i9 << 2) + (frame + 0) + 384;
                if (*Pointer<uint32_t>(*Pointer<uint32_t>(n8) + 280) == 2 && Pointer<CEditGround>(w.editGround)->waterOff)
                    *Pointer<uint32_t>(n8) = 0;
            }
            if (w.soundOffCount <= 0)
                EdSetSoundSrcVol(asFloat(w.editNowTime), frame + 0x180, nearParts, frame + 0x140, frame + 0x150);
        }
        if (w.edStopDay && w.edViewTimer <= 0 && RunEvent(132, w.talkCamera))
            w.edStopDay = 0;
        if (!w.edEventClearDelaySet)
        {
            w.edEventClearDelay = 0;
            w.edEventClearDelaySet = 1;
        }
        if (CGamePad_Down2(0x1cbc540, 128))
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
            edChara14 = Pointer<CMainChara>(w.edChara);
            if (edChara14->word11D0 && w.edFrames >= 11)
            {
                eventNo = int16_t(edChara14->eventNo);
                if (eventNo > 0)
                {
                    RunEvent(eventNo, w.talkCamera);
                    Pointer<CMainChara>(w.edChara)->eventNo = 0;
                }
            }
        }
        if (*Pointer<uint32_t>(0x2a1f20) && (w.startEvent > 0 || w.startSystemEvent > 0))
        {
            CCamera_GetPos(w.talkCamera, frame + 0x380);
            CCamera_GetRef(w.talkCamera, frame + 0x390);
            CCameraFollow_FollowOff(0x1d35140);
            CCamera_SetPos(0x1d35140, frame + 0x380);
            CCamera_SetRef(0x1d35140, frame + 0x390);
            CCameraFollow_Step(0x1d35140, -1);
            startSystemEvent = w.startSystemEvent;
            if (startSystemEvent > 0)
            {
                if (EdEventInit(startSystemEvent, 0x1d1b3c0, w.edSystemEventData))
                {
                    EdInitMesParam();
                    w.gameMode = 14;
                }
            }
            else
            {
                if (EdEventInit(w.startEvent, 0x1d1b3c0, w.edEventData))
                {
                    EdInitMesParam();
                    w.gameMode = 14;
                    CMenuItemStep_CheckItemVolume(0x1dabc10);
                }
                if (edEventInfo().result == 9)
                {
                    EdInitMesParam();
                    w.gameMode = 2;
                    w.simpleEvent = 0;
                    CMenuItemStep_CheckItemVolume(0x1dabc10);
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
            gameMode7 = w.gameMode;
            if (gameMode7 != 1 && gameMode7 != 16)
            {
                if (gameMode7 == 4)
                {
                    w.edReturnMode = gameMode7;
                    w.gameMode = 10;
                    DoEdSePlay(1, -1);
                    PlayTimeCountFlag(0);
                }
            }
            else
            {
                w.edReturnMode = gameMode7;
                w.oldGameMode = gameMode7;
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
            edNowMap = w.edNowMap;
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
        edExitDelay = w.edExitDelay;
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
        if (CGamePad_On(0x1cbc540, 32))
            cat_end();
        return 0;
    }
    DC_WAITS(0x1797e0);

    // void MainMode(): the town's walk mode set (gameMode) and run.
    DC_FUNCTION(0x17dd10, "MainMode__Fv", void, MainMode, ())
    {
        world().edChara = 0x1d331c0;
        MoveChara();
    }

    // void TalkMode(): the town's talk mode: the talk camera, the villager's message, the menu asked for.
    DC_FUNCTION(0x17e770, "TalkMode__Fv", void, TalkMode, ())
    {
        Frame<0x50> frame;
        World &w = world();
        int n = *Pointer<uint32_t>(0x2a292c);
        if (n < 0 || n >= 10)
        {
            w.gameMode = 1;
            return;
        }
        Pointer<CMainChara> edChara(w.edChara);
        edChara->chara.motionNo = 0;
        edChara->chara.motionFlags = 0;
        edChara->chara.motionOverride = Float(-1.0f).bits;
        Pointer<FVector3>(frame + 0x30)->x = 0;
        Member(FVector3, y, frame + 0x34) = 0;
        Member(FVector3, z, frame + 0x38) = 0;
        Pointer<CMainChara> edChara2(w.edChara);
        callAt<void>(Pointer<CCharacterVtbl>(edChara2->chara.vtable)->setVelocity, int(edChara2.address), int(frame + 0x30));
        Pointer<CMainChara> edChara3(w.edChara);
        callAt<void>(Pointer<CCharacterVtbl>(edChara3->chara.vtable)->step, int(edChara3.address));
        Pointer<CMainChara> edChara4(w.edChara);
        callAt<void>(Pointer<CCharacterVtbl>(edChara4->chara.vtable)->shadowStep, int(edChara4.address));
        Pointer<CMainChara> edChara5(w.edChara);
        callAt<void>(Pointer<CCharacterVtbl>(edChara5->chara.vtable)->clothStep, int(edChara5.address), 0);
        for (int i = 0; turn(i < 10); i++)
        {
            int n2 = i * 33;
            int n3 = n2 * 160;
            Member(CNPCharacter, fadeStepOnce, uint32_t(n3 + 0x1d27018)) = 128;
            Member(CNPCharacter, shown, uint32_t(n3 + 0x1d27004)) = 0;
        }
        int edTalkMode = EdTalkMode(w.edChara, 0x1d34e40, 0, frame + 0x4c);
        if (!edTalkMode)
        {
            int i2 = 0;
            for (;;)
            {
                if (i2 >= 10)
                    return;
                loopTurned();
                int n4 = i2 * 33;
                int n5 = n4 * 160 + 0x1d25b90;
                CNPCharacter_Step(n5);
                CCharacter_ClothStep(n5, 0);
                i2++;
            }
        }
        if (edTalkMode == 2)
            w.gotoMenu = 3;
        if (edTalkMode == 3)
            w.gotoMenu = 4;
        if (edTalkMode == 4)
        {
            int n6 = *Pointer<uint32_t>(frame + 0x4c);
            if (n6 > 0)
                RunEvent(n6, w.talkCamera);
        }
        w.gameMode = 1;
        w.talkCamera = 0x1d34540;
    }

    // void EventMode(): the town's event mode: the event script run, then back to the walk.
    DC_FUNCTION(0x17e970, "EventMode__Fv", void, EventMode, ())
    {
        Frame<0x50> frame;
        World &w = world();
        int edEventMode = EdEventMode(0x1d35140, 0);
        if (!edEventMode)
            return;
        int n = edEventMode - 4;
        if (uint32_t(n) < 8)
        {
            jumpTable();
            switch (n)
            {
            case 0:
                GotoInterior(0x1d3d480, edEventInfo().interiorNo, 0, 0, edEventInfo().interiorArg);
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
        if (int(edEventInfo().resetCamera) > 0)
        {
            Pointer<CMainChara> edChara(w.edChara);
            callAt<void>(Pointer<CCharacterVtbl>(edChara->chara.vtable)->getPositionPtr, int(edChara.address), int(frame + 0x30));
            Pointer<CMainChara> edChara2(w.edChara);
            callAt<void>(Pointer<CCharacterVtbl>(edChara2->chara.vtable)->getRotationPtr, int(edChara2.address), int(frame + 0x40));
            CCameraFollow_FollowOn(0x1d34540);
            CCameraFollow_SetAngleSoon(0x1d34540, AngleLimit(asFloat(Member(FVector, y, frame + 0x44)) + asFloat(edEventInfo().resetCameraAngle)));
            CCameraFollow_SetFollow(0x1d34540, asFloat(Pointer<FVector>(frame + 0x30)->x), asFloat(Member(FVector, y, frame + 0x34)) + asFloat(Pointer<CMainChara>(w.edChara)->chara.shopTalkScale) - 3.0f, asFloat(Member(FVector, z, frame + 0x38)));
            EdInitCameraParam(0x1d34540);
            CCameraFollow_Step(0x1d34540, -1);
        }
        if (int(edEventInfo().resetCamera) < 0)
        {
            CCamera_GetPos(0x1d35140, frame + 0x30);
            CCamera_GetRef(0x1d35140, frame + 0x40);
            CCameraFollow_FollowOff(0x1d34540);
            CCamera_SetPos(0x1d34540, frame + 0x30);
            CCamera_SetRef(0x1d34540, frame + 0x40);
            CCameraFollow_Step(0x1d34540, -1);
            CCameraFollow_Step(0x1d34540, 1);
            CCameraFollow_FollowOn(0x1d34540);
            int n2 = frame + 0x44;
            CCameraFollow_SetHeight(0x1d34540, asFloat(Member(FVector, y, frame + 0x34)) - asFloat(Member(FVector, y, uint32_t(n2))));
            int n3 = frame + 0x48;
            CCameraFollow_SetFollow(0x1d34540, asFloat(Pointer<FVector>(frame + 0x40)->x), asFloat(Member(FVector, y, uint32_t(n2))), asFloat(Member(FVector, z, uint32_t(n3))));
            uint64_t fptodp2 = fptodp(asFloat(Pointer<FVector>(frame + 0x30)->x) - asFloat(Pointer<FVector>(frame + 0x40)->x));
            CCameraFollow_SetAngleSoon(0x1d34540, dptofp(atan2(fptodp2, fptodp(asFloat(Member(FVector, z, frame + 0x38)) - asFloat(Member(FVector, z, uint32_t(n3)))))));
            CCameraFollow_Step(0x1d34540, -1);
            CCameraFollow_Step(0x1d34540, 1);
        }
        int fadeoutEvent = edEventInfo().fadeoutEvent;
        if (fadeoutEvent >= 0)
            FadeOutToEvent(fadeoutEvent, 0);
        Pointer<CEditGround>(w.editGround)->clipDist = Float(-1.0f).bits;
    }
    DC_WAITS(0x17e970);

    // void OpenDoorMode(): the town's door mode: a door opened, then the way in.
    DC_FUNCTION(0x17e650, "OpenDoorMode__Fv", void, OpenDoorMode, ())
    {
        Frame<0x20> frame;
        World &w = world();
        Pointer<FVector3>(frame + 0x10)->x = 0;
        Member(FVector3, y, frame + 0x14) = 0;
        Member(FVector3, z, frame + 0x18) = 0;
        Pointer<CMainChara> edChara(w.edChara);
        callAt<void>(Pointer<CCharacterVtbl>(edChara->chara.vtable)->setVelocity, int(edChara.address), int(frame + 0x10));
        Pointer<CMainChara> edChara2(w.edChara);
        callAt<void>(Pointer<CCharacterVtbl>(edChara2->chara.vtable)->step, int(edChara2.address));
        Pointer<CMainChara> edChara3(w.edChara);
        callAt<void>(Pointer<CCharacterVtbl>(edChara3->chara.vtable)->shadowStep, int(edChara3.address));
        Pointer<CMainChara> edChara4(w.edChara);
        callAt<void>(Pointer<CCharacterVtbl>(edChara4->chara.vtable)->clothStep, int(edChara4.address), 0);
        if (!w.doorOpen)
            return;
        Pointer<CMainChara> edChara5(w.edChara);
        callAt<void>(Pointer<CCharacterVtbl>(edChara5->chara.vtable)->setPositionPtr, int(edChara5.address), int(0x1d35950));
        Pointer<CMainChara> edChara6(w.edChara);
        callAt<void>(Pointer<CCharacterVtbl>(edChara6->chara.vtable)->setRotationXyz, int(edChara6.address), Float(asFloat(fixCharaRot().x)), Float(asFloat(fixCharaRot().y)), Float(asFloat(fixCharaRot().z)));
        CCamera_SetPos(0x1d34540, 0x1d35970);
        CCamera_SetRef2(0x1d34540, asFloat(fixCharaPos().x), 14.0f + asFloat(fixCharaPos().y), asFloat(fixCharaPos().z));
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
            CCamera_SetPos(0x1d35140, frame + 0x30);
            CCamera_SetRef(0x1d35140, frame + 0x40);
            CCameraFollow_FollowOff(0x1d35140);
            CCamera_SetRoll(0x1d35140, 0.0f);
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
            CCamera_SetPos(0x1d35140, frame + 0x30);
            CCamera_SetRef(0x1d35140, frame + 0x40);
            CCameraFollow_FollowOff(0x1d35140);
        }
        w.startSystemEvent = a0;
    }

    // int GetCollision(CCPoly *, CBoxVu0 *): the ground's collision polygons near a box.
    DC_FUNCTION(0x17f3f0, "GetCollision__FP6CCPolyP7CBoxVu0", int, GetCollision, (int a0, int a1))
    {
        Frame<0x30> frame;
        sceVu0AddVector(frame + 0x20, a1, a1 + 16);
        int n = frame + 0x20;
        sceVu0ScaleVector(n, n, 0.5f);
        return CEditGround_PickUpPoly2(world().editGround, a0, asFloat(Pointer<FVector>(frame + 0x20)->x), asFloat(Member(FVector, y, frame + 0x24)), asFloat(Member(FVector, z, frame + 0x28)));
    }

    // void VillagerCollision(): the villagers' collisions with the character.
    DC_FUNCTION(0x17f9a0, "VillagerCollision__Fv", void, VillagerCollision, ())
    {
        Frame<0x120> frame;
        World &w = world();
        int i, n, n2, npcCollisionOf, npcFootSoundOf, n1_Alloc, n3, collision, n4;
        Pointer<CNPCharacter> nPCharacter;
        Pointer<CMainChara> edChara, edChara3;
        Float x, z, y;
        Pointer<CCharacter> edChara2;
        i = -1;
        for (;;)
        {
            if (i >= 10)
                return;
            loopTurned();
            nPCharacter = nullptr;
            if (i >= 0)
            {
                n = i * 33;
                nPCharacter = Pointer<CNPCharacter>(n * 160 + 0x1d25b90);
                n2 = i << 2;
                npcCollisionOf = Element(EdEventInfo, npcCollisionOf, uint32_t(n2 + 0x1d3d244));
                if (!CNPCharacter_CheckDraw(nPCharacter))
                    goto L1;
                callAt<void>(Pointer<CCharacterVtbl>(nPCharacter->vtable)->getPositionPtr, int(nPCharacter.address), int(frame + 0x90));
                npcFootSoundOf = Element(EdEventInfo, npcFootSoundOf, uint32_t(n2 + 0x1d3d304));
            }
            else
            {
                npcCollisionOf = edEventInfo().npcCollision;
                edChara = Pointer<CMainChara>(w.edChara);
                callAt<void>(Pointer<CCharacterVtbl>(edChara->chara.vtable)->getPositionPtr, int(edChara.address), int(frame + 0x90));
                npcFootSoundOf = edEventInfo().npcFootSound;
            }
            Pointer<CDataAlloc2>(w.workBuffer)->used = 0;
            n1_Alloc = CDataAlloc2_1_Alloc(w.workBuffer, 2000);
            x = asFloat(Pointer<FVector>(frame + 0x90)->x);
            Pointer<BoxCorners>(frame + 0xa0)->maxX = (1.0f + x).bits;
            Member(BoxCorners, minX, frame + 0xb0) = (x - 1.0f).bits;
            z = asFloat(Member(FVector, z, frame + 0x98));
            Member(BoxCorners, maxZ, frame + 0xa8) = (1.0f + z).bits;
            Member(BoxCorners, minZ, frame + 0xb8) = (z - 1.0f).bits;
            n3 = frame + 0x94;
            y = asFloat(Member(FVector, y, uint32_t(n3)));
            Member(BoxCorners, maxY, frame + 0xa4) = (10.0f + (1000.0f + y)).bits;
            Member(BoxCorners, minY, frame + 0xb4) = (10.0f + (y - 1000.0f)).bits;
            if (i >= 0)
                edChara2 = Pointer<CCharacter>(nPCharacter.address);
            else
                edChara2 = Pointer<CCharacter>(w.edChara);
            if (npcFootSoundOf == 1)
                CCharacter_FootSoundEnable(edChara2, 0);
            collision = GetCollision(n1_Alloc, frame + 0xa0);
            if (collision >= 201)
                printf(int(0x29ac90), collision);
            if (collision > 0)
            {
                Member(FVector, y, uint32_t(n3)) = (asFloat(Member(FVector, y, uint32_t(n3))) + 20.0f).bits;
                if (GetFootPoly(frame + 0x90, 1000.0f, frame + 0xd0, frame + 0xc0, n1_Alloc, collision, 0))
                {
                    sceVu0CopyVector(frame + 0x90, frame + 0xc0);
                    CCharacter_FootSoundEnable(edChara2, npcFootSoundOf);
                    if (npcFootSoundOf == 1)
                        CCharacter_SetFootSoundID(edChara2, int16_t(*Pointer<uint16_t>(frame + 0x112)));
                    sceVu0CopyVector(edChara2.address + 3248, w.editMapList + 2464);
                    sceVu0CopyVector(edChara2.address + 3264, w.editMapList + 2480);
                    edChara2->tintTarget = -1;
                    edChara2->lightDim = 0;
                    n4 = int16_t(*Pointer<uint16_t>(frame + 0x114));
                    if (n4 != 4 && n4 != 3)
                    {
                        if (n4 == 2)
                            edChara2->lightDim = 1;
                    }
                    else
                        edChara2->tintTarget = n4 - 3;
                }
                else
                    Member(FVector, y, uint32_t(n3)) = 0;
            }
            else
                Member(FVector, y, uint32_t(n3)) = 0;
            if (npcCollisionOf)
            {
                if (i >= 0)
                    callAt<void>(Pointer<CCharacterVtbl>(nPCharacter->vtable)->setPositionPtr, int(nPCharacter.address), int(frame + 0x90));
                else
                {
                    edChara3 = Pointer<CMainChara>(w.edChara);
                    callAt<void>(Pointer<CCharacterVtbl>(edChara3->chara.vtable)->setPositionPtr, int(edChara3.address), int(frame + 0x90));
                }
            }
        L1:
            i++;
        }
    }

    // int CheckEditToWalk(float *): whether a point can be walked to (the ground, the debug move).
    DC_FUNCTION(0x17fd20, "CheckEditToWalk__FPf", int, CheckEditToWalk, (int a0))
    {
        Frame<0x110> frame;
        World &w = world();
        sceVu0CopyVector(frame + 0xb0, *Pointer<uint32_t>(0x2a1f60) + 544);
        Member(FVector, w, frame + 0xbc) = Float(1.0f).bits;
        Pointer<CDataAlloc2>(w.workBuffer)->used = 0;
        int n1_Alloc = CDataAlloc2_1_Alloc(w.workBuffer, 1024);
        Float x = asFloat(Pointer<FVector>(frame + 0xb0)->x);
        Pointer<BoxCorners>(frame + 0xc0)->maxX = (100.0f + x).bits;
        Member(BoxCorners, minX, frame + 0xd0) = (x - 100.0f).bits;
        int n = frame + 0xb8;
        Float z = asFloat(Member(FVector, z, uint32_t(n)));
        Member(BoxCorners, maxZ, frame + 0xc8) = (100.0f + z).bits;
        Member(BoxCorners, minZ, frame + 0xd8) = (z - 100.0f).bits;
        Member(BoxCorners, maxY, frame + 0xc4) = Float(20000).bits;
        Member(BoxCorners, minY, frame + 0xd4) = Float(-20000).bits;
        int n2 = frame + 0xb4;
        Member(FVector, y, uint32_t(n2)) = (asFloat(Member(FVector, y, uint32_t(n2))) + 500.0f).bits;
        int pickUpPoly = CEditGround_PickUpPoly(w.editGround, n1_Alloc, frame + 0xc0, 0);
        int n3 = 1;
        int i = 0;
        for (;;)
        {
            if (i >= 4)
            {
                sceVu0CopyVector(a0, frame + 0xb0);
                return n3;
            }
            loopTurned();
            sceVu0CopyVector(frame + 0xf0, frame + 0xb0);
            if (i == 1)
                Pointer<FVector>(frame + 0xf0)->x = (asFloat(Pointer<FVector>(frame + 0xf0)->x) + asFloat(*Pointer<uint32_t>(0x2a1870))).bits;
            if (i == 1)
                Member(FVector, z, frame + 0xf8) = (asFloat(Member(FVector, z, frame + 0xf8)) + asFloat(*Pointer<uint32_t>(0x2a1b48))).bits;
            if (i == 2)
                Pointer<FVector>(frame + 0xf0)->x = (asFloat(Pointer<FVector>(frame + 0xf0)->x) - asFloat(*Pointer<uint32_t>(0x2a1b4c))).bits;
            if (i == 2)
                Member(FVector, z, frame + 0xf8) = (asFloat(Member(FVector, z, frame + 0xf8)) - asFloat(*Pointer<uint32_t>(0x2a1b50))).bits;
            if (i == 3)
                Pointer<FVector>(frame + 0xf0)->x = (asFloat(Pointer<FVector>(frame + 0xf0)->x) + asFloat(*Pointer<uint32_t>(0x2a1b54))).bits;
            if (i == 3)
                Member(FVector, z, frame + 0xf8) = (asFloat(Member(FVector, z, frame + 0xf8)) - asFloat(*Pointer<uint32_t>(0x2a1b58))).bits;
            sceVu0CopyVector(frame + 0x100, frame + 0xf0);
            Member(FVector, y, frame + 0x104) = (asFloat(Member(FVector, y, frame + 0x104)) - 1000.0f).bits;
            if (CheckHit(n1_Alloc, pickUpPoly, frame + 0xf0, frame + 0x100, frame + 0xe0, 1, 0) < 0)
                n3 = 0;
            else if (w.edDebugMove > 0)
            {
                Member(FVector, y, uint32_t(n2)) = (1.0f + asFloat(*Pointer<uint32_t>(frame + 0xe4))).bits;
                n3 = 1;
            }
            else
            {
                int n4 = frame + 0xf4;
                int n5 = frame + 0xf8;
                Float alt = CEditGround_GetAlt(w.editGround, asFloat(Pointer<FVector>(frame + 0xf0)->x), asFloat(Member(FVector, y, uint32_t(n4))), asFloat(Member(FVector, z, uint32_t(n5))));
                int areaCode = CEditGround_GetAreaCode(w.editGround, asFloat(Pointer<FVector>(frame + 0xf0)->x), asFloat(Member(FVector, y, uint32_t(n4))), asFloat(Member(FVector, z, uint32_t(n5))));
                int n6 = frame + 0xe4;
                Float f = asFloat(*Pointer<uint32_t>(n6));
                Float f2 = f - alt;
                if (f2 < 0.0f)
                    f2 = -f2;
                if (f2 < asFloat(*Pointer<uint32_t>(0x2a1870)) && areaCode >= 0)
                    Member(FVector, y, uint32_t(n2)) = (1.0f + f).bits;
                else
                    n3 = 0;
                Pointer<CMapParts> parts(CEditGround_GetParts(w.editGround, asFloat(Pointer<FVector>(frame + 0xb0)->x), asFloat(Member(FVector, y, uint32_t(n2))), asFloat(Member(FVector, z, uint32_t(n)))));
                if (parts && parts->partsKind == 1)
                {
                    Member(FVector, y, uint32_t(n2)) = (1.0f + asFloat(*Pointer<uint32_t>(n6))).bits;
                    n3 = 1;
                }
            }
            i++;
        }
    }

    // void ParamDraw(): the part in focus's name drawn.
    DC_FUNCTION(0x17c9b0, "ParamDraw__Fv", void, ParamDraw, ())
    {
        Frame<0x80> frame;
        World &w = world();
        if (*Pointer<uint32_t>(0x2a2734))
            return;
        CTextureManager_ReloadTexture(0x1c75870, 0, 20);
        VectorInterpolate(0x1d35c40, 0x1d35c40, 0x1d35c50, 4.0f, 1);
        nowCursorPos().w = Float(1.0f).bits;
        MGRotTransPers2D(frame + 0x40, 0x1d35c40, 0);
        int n = frame + 0x44;
        int n2 = *Pointer<uint32_t>(n) - 32;
        Pointer<IntRect>(frame + 0x50)->x = *Pointer<uint32_t>(frame + 0x40) - 10;
        Member(IntRect, y, frame + 0x54) = n2;
        Member(IntRect, w, frame + 0x58) = Float(Float::raw(0x20)).bits;
        Member(IntRect, h, frame + 0x5c) = Float(Float::raw(0x20)).bits;
        set2DSprite2(0, CTextureManager_GetTexture2(0x1c75870, 2731000, -1), frame + 0x50, 0, 0);
        *Pointer<uint32_t>(frame + 0x40) = 320;
        *Pointer<uint32_t>(n) = 224;
        if (!w.nowFocusParts)
            return;
        if (w.drawPartsNameCount)
            return;
        int partsNameNum = w.partsNameNum;
        if (partsNameNum <= 0)
            return;
        int n3 = 6;
        int n4 = 9;
        int n5 = 20;
        int n6 = 0;
        if (int(w.languageCode) > 0)
        {
            n3 = 12;
            n4 = 18;
            n5 = 10;
        }
        int n7;
        if (partsNameNum < 7)
        {
            n6 = 48;
            n7 = n5 + ((n5 * (n3 - partsNameNum)) >> 1);
        }
        else
            n7 = n5 + ((n5 * (n4 - partsNameNum)) >> 1);
        setbilinear(0);
        int n8 = *Pointer<uint32_t>(n);
        int n9 = *Pointer<uint32_t>(frame + 0x40);
        editNameMes().lines[0].x = n9 + n7;
        editNameMes().lines[0].y = n8 + 14;
        Pointer<IntRect>(frame + 0x70)->x = 0;
        Member(IntRect, y, frame + 0x74) = n6;
        Member(IntRect, w, frame + 0x78) = Float(Float::raw(0xdc)).bits;
        Member(IntRect, h, frame + 0x7c) = Float(Float::raw(0x30)).bits;
        Pointer<IntRect>(frame + 0x60)->x = n9;
        Member(IntRect, y, frame + 0x64) = n8;
        Member(IntRect, w, frame + 0x68) = Float(Float::raw(0xdc)).bits;
        Member(IntRect, h, frame + 0x6c) = Float(Float::raw(0x30)).bits;
        set2DSprite3(0, CTextureManager_GetTexture2(0x1c75870, 0x29ac00, -1), frame + 0x60, frame + 0x70, 96);
    }

    // void LoadScript(): the town's event and system event scripts loaded for the map.
    DC_FUNCTION(0x177800, "LoadScript__Fv", void, LoadScript, ())
    {
        Frame<0xc0> frame;
        World &w = world();
        edScriptBuffer().used = 0;
        w.edEventData = edScriptBuffer().base + (edScriptBuffer().used << 4);
        sprintf(int(frame + 0xa0), int(0x29a918), int(w.languageCode));
        GetEditDataDir(frame + 0x20);
        GetEditDataDir(frame + 0x60);
        strcat(frame + 0x20, 0x29a920);
        strcat(frame + 0x60, 0x1d1b4e0);
        strcat(frame + 0x60, frame + 0xa0);
        if (LoadFile2(frame + 0x20, w.edEventData, frame + 0xbc, 0))
        {
            CDataAlloc2_1_Alloc(0x1d1b3a0, (int(Pointer<FileSize>(frame + 0xbc)->size) >> 4) + 1);
            int n = edScriptBuffer().base + (edScriptBuffer().used << 4);
            if (LoadFile2(frame + 0x60, n, frame + 0xbc, 0))
                CDataAlloc2_1_Alloc(0x1d1b3a0, (int(Pointer<FileSize>(frame + 0xbc)->size) >> 4) + 1);
            else
                n = 0;
            EdSetEventScript(w.edEventData, n, 0x1d1b3a0);
        }
        else
            w.edEventData = 0;
        CDataAlloc2_1_Align64(0x1d1b3a0);
        w.edSystemEventData = edScriptBuffer().base + (edScriptBuffer().used << 4);
        if (LoadFile2(0x29a930, w.edSystemEventData, frame + 0xbc, 0))
        {
            CDataAlloc2_1_Alloc(0x1d1b3a0, (int(Pointer<FileSize>(frame + 0xbc)->size) >> 4) + 1);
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
        Float f = a0 - a1;
        if (f < 0.0f)
            f = -f;
        if (f > 1.5f)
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
        if (Pointer<EditMapInfo>(world().editMapList)->ambientOff)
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
            sprintf(a0, int(0x29a910), languageCode);
            return;
        }
        *Pointer<uint8_t>(a0) = 0;
    }

    // GetEditDataDir(char *): it calls strcpy.
    DC_FUNCTION(0x1777d0, "GetEditDataDir__FPc", void, GetEditDataDir, (int a0))
    {
        strcpy(a0, 0x1d1b3e0);
    }

    // cat_end(): a leaf (no calls).
    DC_FUNCTION(0x1797b0, "cat_end__Fv", void, cat_end, ())
    {
        int i = 0;
        int i2 = 0;
        for (;;)
        {
            if (i2 >= 10)
                return;
            loopTurned();
            i += i2;
            i2++;
        }
    }
}
