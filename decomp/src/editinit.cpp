// The town editor's start (EditInit): its words left guest RAM for the native world (world.h: edStarted, edReady,
// edEffectBuffer, edEventFlag4, edIbox1Model, edClearedWord, edMessageBuilt, edInitOnce, debugMenuPickedAlt).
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

    // int EditInit(void *): the town editor's start. The frame waits, the play time stops, the pad's menu mode and
    // auto repeat off, the paths built (the edit data's directory), the data buffers set, the editor's allocations
    // (0x1278A0: CEditGround and its arrays), the render info; the map's files (LoadFile), the time, the BGM and
    // sound sources, the script (LoadScript), the follow camera; the textures (LoadTexture), the ground data, the
    // depth of field; the edit data (EditLoad, or from the debug menu's alternate pick on map mode 7 the map's own
    // files: CEditGround::Load, the parts boxes, the grid), the move chara, the villagers' tables and control, the main
    // chara, the fade colour and the camera's angle; the effects' buffer (0x800 bytes, CEffectGroup at gp - 0x6FB8),
    // the message parameters and packs (the language's), the message window (its ClsMes at 0x1D3A090 built once), the
    // system messages, the ibox models, the editor's flags cleared, the work buffer and the item volume. 0.
    // Its words left guest RAM for the native world (world.h: ed..., debugMenuPickedAlt). It calls LoadTexture, which
    // waits for a frame: DC_WAITS (the check runs it as "on").
    DC_FUNCTION(0x178380, "EditInit__FPv", void, EditInit, (int a0))
    {
        Frame<0x2a0> frame;
        Pointer<FVector> vector(frame + 0x190);
        Pointer<FVector> vector2(frame + 0x1b0);
        Pointer<FileSize> fileSize(frame + 0x298);
        Pointer<FileSize> fileSize2(frame + 0x29c);
        World &w = world();
        w.oldGameMode = -1;
        w.editNowTime = 0.0f;
        CSaveData_VisitMap(w.saveDataPtr, w.mapNo, 1);
        PlayTimeCountFlag(1);
        MGFlipWaitVSync(0);
        EdSetKeyMode(65535);
        CGamePad_MenuModeOff(GamePad);
        CGamePad_AutoRepeatOff(GamePad);
        int mapNo = w.mapNo;
        w.edNowMap = mapNo;
        w.edMapNoFlag = 0;
        if (mapNo < 9)
            sprintf(int(EditMapName.address), int(0x29a948 /* "e0%d" */), int(mapNo + 1));
        int mapNo2 = w.mapNo;
        if (mapNo2 >= 11)
        {
            int n = mapNo2 - 10;
            if (n < 10)
                sprintf(int(EditMapName.address), int(0x29a950 /* "s0%d" */), n);
            else
                sprintf(int(EditMapName.address), int(0x29a958 /* "s%d" */), n);
        }
        if (w.edNowMap == 99)
        {
            strcpy(EditDataDir.address, 0x29a960);
            w.edMapNoFlag = 1;
        }
        else
        {
            strcpy(EditDataDir.address, 0x29a968 /* "gedit/" */);
            strcat(EditDataDir.address, EditMapName.address);
            strcat(EditDataDir.address, 0x29a970);
        }
        w.edClearedWord[0] = 0;
        w.edClearedWord[1] = 0;
        InitializeDataBuffer();
        SetDataBuffer(VisualData, 100);
        SetDataBuffer(EtcDataBuffer, 40000);
        SetDataBuffer(EdScriptBuffer, 16000);
        SetDataBuffer(EPartsInfoBuff, 8000);
        SetDataBuffer(CharaBuffer, 115000);
        SetDataBuffer(TextureData, 10);
        SetDataBuffer(MotionData, 7900);
        SetDataBuffer(EdMesBuffer, 13000);
        SetDataBuffer(DataBuffer_2, 1216000);
        edNPCBuffer().base = (GlobalDataBuffer + (GlobalDataBuffer + (GlobalDataBuffer + (GlobalDataBuffer + (dataBuffer().base + dataBuffer().used * 16 + 0x24c300)).address).address).address).address;
        edNPCBuffer().size = 326000;
        edNPCBuffer().used = 0;
        SetPacketReadBuffer(30000, 140000);
        ePartsInfoBuff().used = 0;
        w.edAreas = game_construct_new_array(operator_new_array(33168, CDataAlloc2_1_Alloc(EtcDataBuffer, 2076)), 0x170220, 0, 8288, 4);
        int operator_new2 = operator_new(0x20960, CDataAlloc2_1_Alloc(EtcDataBuffer, 8343));
        if (operator_new2)
            operator_new2 = CEditGround_construct(operator_new2);
        w.editGround = Pointer<CEditGround>(operator_new2);
        w.edBuildParts = Pointer<CMapParts>(game_construct_new_array(operator_new_array(16144, CDataAlloc2_1_Alloc(EtcDataBuffer, 1009)), 0x19a960, 0, 672, 24));
        w.edVillagers = game_construct_new_array(operator_new_array(18128, CDataAlloc2_1_Alloc(EtcDataBuffer, 1136)), 0x143530, 0, 4528, 4);
        w.edParts23 = game_construct_new_array(operator_new_array(10768, CDataAlloc2_1_Alloc(EtcDataBuffer, 688)), 0x19a960, 0, 672, 16);
        w.edParts1 = game_construct_new_array(operator_new_array(4048, CDataAlloc2_1_Alloc(EtcDataBuffer, 258)), 0x19a960, 0, 672, 6);
        MGSetRenderInfo(800.0f, 10.0f, Float(65535));
        GetEditDataDir(frame + 0x40);
        strcat(frame + 0x40, 0x29a978 /* "mapinfo.cfb" */);
        w.editMapList = Pointer<EditMapInfo>(CDataAlloc2_1_Alloc(EtcDataBuffer, 11303));
        w.interiorInfo = Pointer<InteriorInfo>(CDataAlloc2_1_Alloc(EtcDataBuffer, 1101));
        if (!w.edMapNoFlag)
            LoadEditMapData(w.editMapList, frame + 0x40, w.mapNo);
        else
        {
            LoadEditMapData(w.editMapList, 0x29a990 /* "gedit/interior/mapinfo.cfg" */, w.mapNo);
            LoadFile(0x29a9b0 /* "gedit/interior/interior.cfg" */, w.readBuffer, fileSize);
            int readBuffer = w.readBuffer;
            int i = 0;
            int size = fileSize->size;
            int i2 = 0;
            int i3 = 0;
            for (;;)
            {
                int n = *Pointer<uint8_t>(readBuffer + i);
                i++;
                int n2 = 1;
                if (size < i)
                    n2 = 0;
                if (!n2)
                    break;
                loopTurned();
                if (n >= 97 && n < 123)
                {
                    *Pointer<uint8_t>(*Pointer<uint32_t>(*interior_name + i3 * 4) + i2) = n;
                    i2++;
                }
                else if (n >= 48 && n < 58)
                {
                    *Pointer<uint8_t>(*Pointer<uint32_t>(*interior_name + i3 * 4) + i2) = n;
                    i2++;
                }
                else if (n != 47 && n != 95)
                {
                    if (i2 >= 2)
                    {
                        *Pointer<uint8_t>(*Pointer<uint32_t>(*interior_name + i3 * 4) + i2) = 0;
                        i2 = 0;
                        i3++;
                    }
                    if (i3 >= 63)
                        break;
                }
                else
                {
                    *Pointer<uint8_t>(*Pointer<uint32_t>(*interior_name + i3 * 4) + i2) = n;
                    i2++;
                }
            }
            *Pointer<uint8_t>(*Pointer<uint32_t>(*interior_name + i3 * 4)) = 0;
        }
        SndSetReadBuffer(w.readBuffer);
        if (w.startEventNo < 0)
        {
            int bgmNo = w.editMapList->bgmNo;
            if (bgmNo >= 0)
            {
                if (w.mainModeRunning == 5)
                    SndBgmLoad(0);
                else
                    SndBgmLoad(bgmNo);
                if (!w.editMapList->timeStop)
                    EdSetBgmVol(CSaveData_GetNowTime(w.saveDataPtr));
                else
                    SndBgmPlay(0);
                SndStep();
            }
        }
        int soundSet = w.editMapList->soundSet;
        if (soundSet >= 0)
            SndSoundLoad(soundSet);
        else if (SndGetNowSetNo() < 0)
            SndSoundLoad(0);
        EdInitSoundSrc();
        edEventInfo().word04 = 0;
        edEventInfo().player = w.edChara.as<CCharacter>();
        edEventInfo().playerTexAnime = 0x1d37450;
        edEventInfo().playerTexAnimeCount = 128;
        edEventInfo().villagers = 0x1d25b90;
        edEventInfo().villagerCount = 10;
        edEventInfo().mesWin[0] = EditMes1;
        edEventInfo().villagerInfo = AddressOf(w.editMapList, villagers[0]).address;
        int editGround = w.editGround.address;
        edEventInfo().ground = Pointer<CEditGround>(editGround);
        edEventInfo().fixPartsCount = 64;
        edEventInfo().fixParts = editGround + 0x15f40;
        edEventInfo().editPartsCount = 24;
        edEventInfo().editParts = w.edBuildParts.address;
        edEventInfo().playerExtTex = 8;
        edEventInfo().charaBlockBase = 54;
        edEventInfo().mesWin[0] = EditMes1;
        edEventInfo().mesWin[1] = EditEventMes1;
        edEventInfo().mesWin[4] = EditSystemMes;
        EdInitEventParam();
        w.edEventData = 0;
        w.simpleEvent = 0;
        LoadScript();
        int i = AddressOf(w.editMapList, fogs[0]).address;
        int i2 = now_fog.address;
        int i3 = 5;
        do
        {
            int n = *Pointer<uint32_t>(i);
            i += 4;
            i3--;
            *Pointer<uint32_t>(i2) = n;
            i2 += 4;
        } while (turn(i3 > 0));
        CCameraFollow_SetFollow(MainCamera, 0.0f, 0.0f, 0.0f);
        CCameraFollow_Step(MainCamera, 10);
        CCamera_SetSpeed(MainCamera, 7.0f);
        CCameraFollow_SetFollow(EditCamera, 0.0f, 0.0f, 0.0f);
        CCamera_SetSpeed(EditCamera, 8.0f);
        editCamera().word2B4 = 0x3f800000;
        CCameraFollow_Step(EditCamera, 10);
        CCameraFollow_SetHeight(MainCamera, -10.0f);
        CCameraFollow_FollowOff(MainCamera);
        LoadTexture();
        if (!w.edMapNoFlag)
            LoadGroundData();
        EdSetDOF(AddressOf(w.editMapList, dof));
        w.edStarted = 1;
        w.talkCamera = MainCamera.as<decomp::CCamera>();
        w.editMenuStatus.mode = -1;
        w.editMenuStatus.part = -1;
        debugFont().texName = 0x29a9d0 /* "font_buff" */;
        debugFont().x = 16;
        debugFont().y = 16;
        debugFont().boxW = 280;
        debugFont().boxH = 224;
        debugFont().texAlpha = 64;
        EdDSetFont(DebugFont_3);
        if (!w.edMapNoFlag)
        {
            if (w.mainModeRunning == 7 && !w.debugMenuPickedAlt)
            {
                GetEditDataDir(frame + 0xc0);
                strcat(frame + 0xc0, 0x29a9e0 /* "gdata0.edt" */);
                int loadFile2 = LoadFile2(frame + 0xc0, w.readBuffer, 0, 0);
                for (int i4 = 0; turn(i4 < 22); i4++)
                {
                    g_EditPartsInfo->records[i4].inUse = 1;
                    int partsInfo = CEditPartsInfo_GetPartsInfo(g_EditPartsInfo, i4);
                    for (int i5 = 0; turn(i5 < 6); i5++)
                        Member(EditPartPiece, got, uint32_t(i5 * 32 + partsInfo + 44)) = 1;
                }
                for (int i4 = 0; turn(i4 < 36); i4++)
                    *(EditElementInfo + (i4 * 8 + 4)).as<uint32_t>() = i4 % 15 + 1;
                int i4 = 0x269350;
                int i5 = frame + 0x140;
                int i6 = 5;
                do
                {
                    Quad quad = *Pointer<Quad>(i4);
                    i4 += 16;
                    i6--;
                    *Pointer<Quad>(i5) = quad;
                    i5 += 16;
                } while (turn(i6 > 0));
                int elemData = CSaveData_GetElemData(w.saveDataPtr, 0);
                if (loadFile2)
                    CEditGround_Load(w.editGround, w.readBuffer);
                CEditGround_MakePartsBox(w.editGround);
                for (int i7 = 0; turn(i7 < 128); i7++)
                {
                    *Pointer<uint16_t>(elemData) = 65535;
                    elemData += 2;
                }
            }
            else
                EditLoad();
            EditPartsObjectOnOff();
        }
        CEditGround_RemakeGrid(w.editGround);
        w.gameMode = 0;
        EdMoveCharaInit();
        w.edExitDelay = 0;
        w.edFadeFrames = 0;
        w.edReady = 1;
        int used = dataBuffer().used;
        int i4 = dataBuffer().base + (used << 4);
        int n = dataBuffer().size - used;
        if (n < 326000)
            printf(int(0x29a9f0 /* "Allocation error!!\n" */));
        int i5 = i4 & 63;
        if (i4 < 0 && i5)
            i5 -= 64;
        if (i5)
            i4 += ((64 - i5) >> 4) << 4;
        edNPCBuffer().base = i4;
        int n2 = n - 4;
        edNPCBuffer().size = n2;
        edNPCBuffer().used = 0;
        edVillagerBuffer().base = i4;
        edVillagerBuffer().size = n2;
        edVillagerBuffer().used = 0;
        w.edVillagerPick = edNPCBuffer().base + (edNPCBuffer().used << 4) + ((n >> 1) << 4);
        int edVillagerPick = w.edVillagerPick;
        int i6 = edVillagerPick & 63;
        if (edVillagerPick < 0 && i6)
            i6 -= 64;
        if (i6)
            w.edVillagerPick += ((64 - i6) >> 4) << 4;
        EdCreateVillagerTable(w.editMapList);
        EdInitVillagerControl();
        EdInitVillagerTable(w.editNowTime, w.editMapList);
        EdLoadMainChara(0x29aa08 /* "chara/c01d.chr" */, 0x29aa18 /* "info.cfg" */, CharaBuffer);
        *Pointer<Quad>(vector.address) = *Pointer<Quad>(0x2693a0);
        *Pointer<Quad>(frame + 0x1a0) = *Pointer<Quad>(0x2693b0);
        w.gameMode = 1;
        EdGetFadeColor(vector2);
        Float f2 = Float(fptosi(vector2->x));
        Float f3 = Float(fptosi(vector2->y));
        Float f4 = Float(fptosi(vector2->z));
        EdFadeIn(128, f2, f3, f4);
        Pointer<CMainChara> edChara = w.edChara;
        callAt<void>(edChara->chara.vtable->setPositionPtr, int(edChara.address), int(vector.address), Float(f2), Float(f3), Float(f4));
        Pointer<CMainChara> edChara2 = w.edChara;
        callAt<void>(edChara2->chara.vtable->setRotationPtr, int(edChara2.address), int(frame + 0x1a0));
        Float f5 = asFloat(*Pointer<uint32_t>(frame + 0x1a4)) - 3.141592f;
        if (f5 < 3.141592f)
            f5 -= 6.2831855f;
        CCameraFollow_SetAngleSoon(MainCamera, f5);
        CCameraFollow_SetFollow(MainCamera, vector->x, 14.0f + vector->y, vector->z);
        CCameraFollow_Step(MainCamera, -1);
        w.edEffectBuffer = CDataAlloc2_1_Alloc(EtcDataBuffer, 2048);
        CEffectGroup_Initialize(EdEffectGroup, w.edEffectBuffer, 128);
        CEffectGroup_Clear(EdEffectGroup);
        EdInitMesParam();
        editMes1().fontTexture = 26;
        editEventMes1().fontTexture = 26;
        editMes1().glyphBuf = MesWinTexBuff_01.address;
        editEventMes1().glyphBuf = MesWinTexBuff_02.address;
        int n3 = edMesBuffer().base + (edMesBuffer().used << 4);
        GetEditDataDir(frame + 0x200);
        GetEditDataDir(frame + 0x1c0);
        strcat(frame + 0x1c0, EditMapName.address);
        strcat(frame + 0x1c0, 0x29aa28 /* "talk" */);
        GetLanguageName(frame + 0x240);
        strcat(frame + 0x1c0, frame + 0x240);
        strcat(frame + 0x1c0, 0x29aa30 /* ".mes" */);
        strcat(frame + 0x200, 0x29aa38 /* "fconv.bin" */);
        if (!LoadFile2(frame + 0x1c0, n3, fileSize2, 0) && !LoadFile2(frame + 0x200, n3, fileSize2, 0))
            LoadFile(0x29aa50 /* "gedit/e01/fconv.bin" */, n3, fileSize2);
        CDataAlloc2_1_Alloc(EdMesBuffer, (fileSize2->size >> 4) + 1);
        ClsMes_SetBuff(EditMes1, n3);
        CDataAlloc2_1_Align64(EdMesBuffer);
        int n4 = edMesBuffer().base + (edMesBuffer().used << 4);
        LoadFile(0x29aa70 /* "gedit/system/editsys.bin" */, n4, fileSize2);
        CDataAlloc2_1_Alloc(EdMesBuffer, (fileSize2->size >> 4) + 1);
        editSystemMes().glyphBuf = MesWinTexBuff_01.address;
        editSystemMes().fontTexture = 26;
        ClsMes_SetBuff(EditSystemMes, n4);
        if (!w.edMessageBuilt)
        {
            ClsMes_construct(name_mes);
            w.edMessageBuilt = 1;
        }
        nameMes().balloon = 0;
        nameMes().fitToText = 1;
        MonsterNameInit(name_mes, n4, MesWinTexBuff_11);
        editNameMes().fontTexture = 26;
        editNameMes().glyphBuf = MesWinTexBuff_11.address;
        ClsMes_SetBuff(EditNameMes, n4);
        CDataAlloc2_1_Align64(EdMesBuffer);
        int n5 = edMesBuffer().base + (edMesBuffer().used << 4);
        int i7 = 0x2693c0 /* "meswin/system14" */;
        int i8 = frame + 0x250;
        int i9 = 4;
        do
        {
            Quad quad = *Pointer<Quad>(i7);
            i7 += 16;
            i9--;
            *Pointer<Quad>(i8) = quad;
            i8 += 16;
        } while (turn(i9 > 0));
        int languageCode = w.languageCode;
        if (languageCode > 0)
            sprintf(int(frame + 0x250), int(0x29aa90 /* "meswin/system14_%d" */), languageCode);
        strcat(frame + 0x250, 0x29aa30 /* ".mes" */);
        if (!LoadFile2(frame + 0x250, n5, fileSize2, 0))
            LoadFile(0x29aab0 /* "meswin/system14e.bin" */, n5, fileSize2);
        CDataAlloc2_1_Alloc(EdMesBuffer, (fileSize2->size >> 4) + 1);
        ClsMes_SetBuff_system(EditMes1, n5);
        ClsMes_SetBuff_system(EditEventMes1, n5);
        ClsMes_SetBuff_system(EditNameMes, n5);
        ClsMes_SetBuff_system(EditSystemMes, n5);
        ClsMes_SetBuff_system(CommonMenuMes1, w.systemMesEntry);
        ClsMes_SetBuff_system(CommonMenuMes2, w.systemMesEntry);
        ClsMes_SetBuff_system(CommonMenuMes3, w.systemMesEntry);
        EdClearSystemMes();
        EdInitOpenItemBox(w.edIbox1Model, w.edIbox0Model);
        w.editExitLoop = 0;
        w.edFrames = 0;
        w.edFramesSinceJump = 0;
        w.soundOffCount = 1;
        w.edBlackFrame = 0;
        w.gotoDungeon = 0;
        w.edEventLock = 0;
        w.gotoMenu = 0;
        w.drawNpcCursor = 0;
        w.edDrawSwitches[0] = 0;
        w.edDrawSwitches[1] = 0;
        w.edDrawSwitches[2] = 1;
        w.edDrawSwitches[3] = 0;
        w.edDrawSwitches[4] = 1;
        w.edFadeEventPending = 0;
        w.edFadePriority = -1;
        w.edStopDay = 0;
        w.startEvent = -1;
        w.startSystemEvent = -1;
        w.edViewTimer = 0;
        w.edBeforeInBgm = -1;
        w.edDrawOff = 0;
        w.edMapFlag[0] = 0;
        w.edMapFlag[1] = 0;
        w.edThunder = 1;
        w.edPaused = 0;
        w.edEventFlag4 = 0;
        EdSaveFrameImageInit();
        EdInitMenu(-1);
        BtSetMapJumpFloor(-1);
        EBInitialize();
        EdInitThunderEffect();
        EdInitDrawDay();
        InitWorkBuffer();
        int startEventNo = w.startEventNo;
        if (startEventNo < 0)
            RunEvent(128, 0);
        else
            RunEvent(startEventNo, 0);
        w.startEventNo = -1;
        Pointer<CDngStatusData>(CSaveData_GetDngStatus(w.saveDataPtr))->chara = 0;
        if (!w.edInitOnceSet)
        {
            w.edInitOnce = 0;
            w.edInitOnceSet = 1;
        }
        if (!w.edInitOnce)
        {
            w.edDebugCamera = 0;
            w.edDebugMove = 0;
        }
        w.edInitOnce = 1;
        CMenuItemStep_CheckItemVolume(ItemVolumeStep);
    }
    DC_WAITS(0x178380);

    // void LoadGroundData(): the town's ground: the map's pack (readBuffer, kept: edGroundPack) from the edit data's
    // directory (GetEditDataDir, LoadPackFile), CEditGround initialised, the skies' and suns' models, sky 5's frame
    // (its name at the ground's + 0x1FD0: EdLoadFile, LoadMDSFile; edSky5Frame, EdSetLightParam's frame), the areas
    // (edAreas, 0x60 bytes each: SetMapInfo, SetSize, SetOffset, the grid's frame), the water (CWater: size, vertices,
    // colour, parameters), the villagers' texture animations (edVillagers, CCharacter, 0x11B0 bytes each), the parts
    // (CEditPartsInfo, CMapParts::Initialize, LoadObjectParts), the PTS file (edPtsBuffer: its name from 0x1D1B350 +
    // 16 x 0x1D1B358, LoadFile2, 0 when missing; LoadPTS), the object animations (InitObjAnime). It waits on the
    // loading screen (wait_now_loading_vsync): DC_WAITS.
    DC_FUNCTION(0x1815e0, "LoadGroundData__Fv", void, LoadGroundData, ())
    {
        Frame<0xc90> frame;
        Pointer<LoadGroundDataFrame> loadGroundDataFrame(frame + 0x0);
        Pointer<FrameAttributes> frameAttributes(frame + 0x120);
        Pointer<FrameAttributes> frameAttributes2(frame + 0x1c0);
        Pointer<FrameAttributes> frameAttributes3(frame + 0x220);
        Pointer<FrameAttributes> frameAttributes4(frame + 0xbc0);
        Pointer<FVector> vector(frame + 0xc20);
        Pointer<FVector> vector2(frame + 0xc30);
        Pointer<FVector> vector3(frame + 0xc40);
        Pointer<FVector> vector4(frame + 0xc50);
        Pointer<FVector> vector5(frame + 0xc60);
        Pointer<FVector> vector6(frame + 0xc70);
        Pointer<FileSize> fileSize(frame + 0xc8c);
        World &w = world();
        w.edGroundPack = w.readBuffer;
        GetEditDataDir(frame + 0xd0);
        strcat(frame + 0xd0, 0x29afc8 /* "mds.pak" */);
        LoadPackFile(frame + 0xd0, w.edGroundPack, 0);
        wait_now_loading_vsync();
        int editMapList = w.editMapList.address;
        int n = editMapList + 0x1a260;
        loadGroundDataFrame->effects = editMapList + 0x1ea60;
        loadGroundDataFrame->timers = editMapList + 0x22260;
        loadGroundDataFrame->eventPoints = editMapList + 0x23260;
        CEditGround_Initialize(w.editGround);
        w.editGround->town = w.edNowMap;
        *Pointer<Quad>(frame + 0x110) = *Pointer<Quad>(0x269880);
        for (int i = 0; turn(i < 4); i++)
        {
            Element(EdSkyFrames, skies, i * 4 + SkyFrame_2.address) = nullptr;
            CFrameAttr_construct(frameAttributes);
            frameAttributes->zWrite = 0;
            int n2 = i * 248 + w.editMapList.address;
            if (Pointer<EditSkyInfo>(n2 + 7152)->name)
            {
                Element(EdSkyFrames, skies, i * 4 + SkyFrame_2.address) = Pointer<CFrame>(LoadMDSFile2(EdLoadFile(n2 + 7152), DataBuffer_2, 0, 0, 0));
                CFrame_SetAttr(Element(EdSkyFrames, skies, i * 4 + SkyFrame_2.address), frameAttributes, 1, 4096);
                for (int i2 = 0; turn(i2 < 8); i2++)
                {
                    int objAnimes = w.editMapList->skies[i].objAnimes[i2];
                    if (objAnimes > 0)
                        InitObjAnime(Element(EdSkyFrames, skies, i * 4 + SkyFrame_2.address), n + objAnimes * 144);
                }
            }
            Element(EdSkyFrames, suns, i * 4 + SunFrame.address) = nullptr;
            int n3 = i * 248 + w.editMapList.address;
            if (Pointer<EditSkyInfo>(n3 + 8392)->name)
            {
                Element(EdSkyFrames, suns, i * 4 + SunFrame.address) = Pointer<CFrame>(LoadMDSFile2(EdLoadFile(n3 + 8392), DataBuffer_2, 0, 0, 0));
                CFrame_SetAttr(Element(EdSkyFrames, suns, i * 4 + SunFrame.address), frameAttributes, 1, 4096);
            }
            if (Element(EdSkyFrames, suns, i * 4 + SunFrame.address))
            {
                sceVu0UnitMatrix(frame + 0x180);
                CFrame_SetTransMatrix(Element(EdSkyFrames, suns, i * 4 + SunFrame.address), frame + 0x180);
                CFrame_SetRotation(Element(EdSkyFrames, suns, i * 4 + SunFrame.address), 0.5f, 0.0f, 0.0f);
                Element(EdSkyFrames, suns, i * 4 + SunFrame.address) = Pointer<CFrame>(CFrame_SearchFrame(Element(EdSkyFrames, suns, i * 4 + SunFrame.address), *Pointer<uint32_t>(i * 4 + loadGroundDataFrame.address + 272)));
            }
        }
        w.edSky5Frame = 0;
        Pointer<EditMapInfo> editMapList2 = w.editMapList;
        int n2 = int(AddressOf(editMapList2, skies[4]).address);
        if (editMapList2->skies[4].name)
        {
            int edLoadFile = EdLoadFile(n2);
            CFrameAttr_construct(frameAttributes2);
            frameAttributes2->zWrite = 0;
            frameAttributes2->ownLight = 1;
            w.edSky5Frame = LoadMDSFile2(edLoadFile, DataBuffer_2, 6, 0, 0);
            CFrame_SetAttr(w.edSky5Frame, frameAttributes2, 1, 4608);
        }
        for (int i = 0; turn(i < 4); i++)
        {
            Pointer<EditAreaInfo> editAreaInfo = AddressOf(w.editMapList, areas[i]);
            w.editGround->areas[i] = nullptr;
            if (editAreaInfo->gridName)
            {
                int edLoadFile = EdLoadFile(editAreaInfo);
                int n3 = i * 8288;
                CEditArea_SetMapInfo(w.edAreas + n3, w.edNowMap, i);
                CEditArea_SetSize(w.edAreas + n3, editAreaInfo->width, editAreaInfo->depth, editAreaInfo->cellW, editAreaInfo->cellD);
                CEditArea_SetOffset(w.edAreas + n3, editAreaInfo->x - 0.01f * Float(editAreaInfo->width), editAreaInfo->y, editAreaInfo->z - 0.01f * Float(editAreaInfo->depth));
                int loadMDSFile2 = LoadMDSFile2(edLoadFile, DataBuffer_2, 6, 0, 0);
                CEditArea_SetGridFrame(w.edAreas + n3, loadMDSFile2);
                CFrameAttr_construct(frameAttributes3);
                frameAttributes3->renderByte = 1;
                CFrame_SetAttr(CEditArea_GetGridFrame(w.edAreas + n3), frameAttributes3, 1, 64);
                w.editGround->areas[i] = Pointer<CEditArea>(w.edAreas + n3);
            }
        }
        if (w.mapNo < 6)
        {
            int loadMDSFile2 = LoadMDSFile2(EdLoadFile(0x29afd0 /* "gedit/e01/mds/e01a03_0.mds" */), DataBuffer_2, 0, 0, 0);
            w.editGround->groundModel0 = loadMDSFile2;
            int loadMDSFile22 = LoadMDSFile2(EdLoadFile(0x29aff0 /* "gedit/e01/mds/e01a04_0.mds" */), DataBuffer_2, 0, 0, 0);
            w.editGround->groundModel1 = loadMDSFile22;
            int loadMDSFile23 = LoadMDSFile2(EdLoadFile(0x29b010 /* "gedit/e01/mds/e01a05_0.mds" */), DataBuffer_2, 0, 0, 0);
            w.editGround->groundModel2 = loadMDSFile23;
            w.editGround->groundModelState = 2;
        }
        else
        {
            w.editGround->groundModel0 = 0;
            w.editGround->groundModel1 = 0;
            w.editGround->groundModel2 = 0;
        }
        wait_now_loading_vsync();
        for (int i = 0; turn(i < 4); i++)
        {
            int n3 = i * 5;
            Pointer<MotionPartInfo> motionPartInfo(w.editMapList.address + n3 * 20 + 0x17b40);
            int n4 = i * 4528;
            Pointer<CCharacter> character2(w.edVillagers + n4);
            callAt<void>(character2->vtable->initialize, int(character2.address));
            if (motionPartInfo->name)
            {
                int edLoadFile = EdLoadFile(motionPartInfo);
                CCharacter_InitializeTexAnime(w.edVillagers + n4, TexAnimeData, 64);
                Pointer<CNPCharacter> nPCharacter(w.edVillagers + n4);
                callAt<void>(nPCharacter->vtable->loadPackData2, int(nPCharacter.address), edLoadFile, int(0x29aa18 /* "info.cfg" */), int(DataBuffer_2.address), int(i + 27), int(DataBuffer_2.address), 0);
                Pointer<CCharacter> character3(w.edVillagers + n4);
                callAt<void>(character3->vtable->setPositionXyz, int(character3.address), Float(motionPartInfo->pos[0]), Float(motionPartInfo->pos[1]), Float(motionPartInfo->pos[2]));
                Pointer<CCharacter> character4(w.edVillagers + n4);
                callAt<void>(character4->vtable->setRotationXyz, int(character4.address), Float(motionPartInfo->rot[0]), Float(motionPartInfo->rot[1]), Float(motionPartInfo->rot[2]));
            }
        }
        w.edPtsBuffer = edNPCBuffer().base + (edNPCBuffer().used << 4);
        GetEditDataDir(frame + 0x280);
        strcat(frame + 0x280, w.editMapList.address);
        if (!LoadFile2(frame + 0x280, w.edPtsBuffer, fileSize, 0))
        {
            w.edPtsBuffer = 0;
            fileSize->size = 0;
        }
        int edPtsBuffer = w.edPtsBuffer;
        if (edPtsBuffer)
            w.edGroundPack = edPtsBuffer + (((fileSize->size >> 6) + 1) << 6);
        else
            w.edGroundPack = w.readBuffer;
        do
        {
        } while (turn(!check_now_loading()));
        CEditPartsInfo_Initialize(g_EditPartsInfo, w.edNowMap);
        LoadObjectParts();
        w.editGround->partsTable = w.edBuildParts;
        w.editGround->riverParts = w.edParts23;
        w.editGround->roadParts = w.edParts1;
        w.editGround->partsInfo = g_EditPartsInfo;
        Member(CMapParts, word120, w.edBuildParts.address + 8352) = 490.0f;
        for (int i = 0; turn(i < 64); i++)
            loadGroundDataFrame->loaded[i].name[0] = 0;
        int i = 0;
        int i2 = 0;
        do
        {
            Pointer<MapPartsInfo> mapPartsInfo(w.editMapList.address + i2 * 728);
            if (!Member(MapPartsInfo, names[0].first, mapPartsInfo.address + 9632) && !Member(MapPartsInfo, names[1].first, mapPartsInfo.address + 9696) && !Member(MapPartsInfo, names[2].first, mapPartsInfo.address + 9760) && !Member(MapPartsInfo, names[3].first, mapPartsInfo.address + 9824))
                break;
            int n3 = i2 * 7;
            Pointer<CMapParts> mapParts(w.editGround.address + n3 * 96 + 0x15f40);
            CMapParts_Initialize(mapParts);
            int pTS = SearchPTS(w.edPtsBuffer, mapPartsInfo.address + 9632);
            if (!pTS)
            {
                LoadPTS2(mapParts, mapPartsInfo.address + 9632, n, loadGroundDataFrame->effects, loadGroundDataFrame->timers, loadGroundDataFrame->eventPoints);
                *Pointer<Quad>(vector2.address) = *Pointer<Quad>(0x2698a0);
                vector2->x = mapPartsInfo->pos[2408];
                vector2->y = mapPartsInfo->pos[2409];
                vector2->z = mapPartsInfo->pos[2410];
                callAt<void>(mapParts->vtable->setPositionPtr, int(mapParts.address), int(vector2.address));
                callAt<void>(mapParts->vtable->setRotationXyz, int(mapParts.address), Float(mapPartsInfo->rot[2408]), Float(mapPartsInfo->rot[2409]), Float(mapPartsInfo->rot[2410]));
            }
            else
            {
                int parts2 = 0;
                for (int i3 = 0; turn(i3 < i); i3++)
                {
                    if (!strcmp(mapPartsInfo.address + 9632, i3 * 36 + loadGroundDataFrame.address + 704))
                    {
                        parts2 = loadGroundDataFrame->loaded[i3].parts.address;
                        break;
                    }
                }
                LoadPTS3(mapParts, pTS, mapPartsInfo.address + 9632, n, loadGroundDataFrame->effects, loadGroundDataFrame->timers, loadGroundDataFrame->eventPoints, parts2);
                int i3 = mapPartsInfo.address + 9632;
                int n4 = mapPartsInfo.address + 9632;
                for (;;)
                {
                    int n5 = int8_t(*Pointer<uint8_t>(i3));
                    if (!n5)
                        break;
                    loopTurned();
                    if (int8_t(n5) == 47)
                        n4 = i3 + 1;
                    i3++;
                }
                if (!strcmp(n4, 0x29b030 /* "e02c13" */))
                {
                    CFrameAttr_construct(frameAttributes4);
                    frameAttributes4->renderByte = 1;
                    int subFrame = mapParts->subFrame.address;
                    if (subFrame)
                        subFrame = CFrame_SearchFrame(subFrame, 0x29b038 /* "cube1" */);
                    if (subFrame)
                        CFrame_SetAttr(subFrame, frameAttributes4, 1, 64);
                }
                *Pointer<Quad>(vector.address) = *Pointer<Quad>(0x269890);
                vector->x = mapPartsInfo->pos[2408];
                vector->y = mapPartsInfo->pos[2409];
                vector->z = mapPartsInfo->pos[2410];
                callAt<void>(mapParts->vtable->setPositionPtr, int(mapParts.address), int(vector.address));
                callAt<void>(mapParts->vtable->setRotationXyz, int(mapParts.address), Float(mapPartsInfo->rot[2408]), Float(mapPartsInfo->rot[2409]), Float(mapPartsInfo->rot[2410]));
                if (!parts2)
                {
                    strcpy(i * 36 + loadGroundDataFrame.address + 704, mapPartsInfo.address + 9632);
                    loadGroundDataFrame->loaded[i].parts = mapParts;
                    i++;
                }
            }
            int kind = Member(MapPartsInfo, kind, mapPartsInfo.address + 10216);
            mapParts->index = i2;
            mapParts->category = kind;
            i2++;
        } while (turn(true));
        for (int i3 = 0; turn(i3 < 4); i3++)
        {
            Pointer<WaterSurfaceInfo> waterSurfaceInfo = AddressOf(w.editMapList, waters[i3]);
            if (waterSurfaceInfo->sizeX <= 0)
                return;
            int n3 = w.editGround.address + i3 * 944;
            int n4 = n3 + 0x150d0;
            *Pointer<Quad>(vector3.address) = *Pointer<Quad>(0x2698b0);
            vector3->x = waterSurfaceInfo->corner0.x;
            vector3->y = waterSurfaceInfo->corner0.y;
            vector3->z = waterSurfaceInfo->corner0.z;
            *Pointer<Quad>(vector4.address) = *Pointer<Quad>(0x2698c0);
            vector4->x = waterSurfaceInfo->corner1.x;
            vector4->y = waterSurfaceInfo->corner0.y;
            vector4->z = waterSurfaceInfo->corner0.z;
            *Pointer<Quad>(vector5.address) = *Pointer<Quad>(0x2698d0);
            vector5->x = waterSurfaceInfo->corner0.x;
            vector5->y = waterSurfaceInfo->corner0.y;
            vector5->z = waterSurfaceInfo->corner1.z;
            *Pointer<Quad>(vector6.address) = *Pointer<Quad>(0x2698e0);
            vector6->x = waterSurfaceInfo->corner1.x;
            vector6->y = waterSurfaceInfo->corner0.y;
            vector6->z = waterSurfaceInfo->corner1.z;
            Pointer<CGroundWater>(n3 + 0x15040)->on = 1;
            strcpy(n3 + 0x15040, waterSurfaceInfo.address);
            Pointer<CGroundWater>(n3 + 0x15040)->partsNo = waterSurfaceInfo->partsNo;
            sceVu0CopyVector(n3 + 0x15080, int(AddressOf(waterSurfaceInfo, pos).address));
            for (int i4 = 0; turn(i4 < 3); i4++)
                Pointer<CGroundWater>(n3 + 0x15040)->groundWater[i4] = waterSurfaceInfo->groundWater[i4];
            for (int i4 = 0; turn(i4 < 4); i4++)
            {
                int n5 = i4 << 4;
                sceVu0CopyVector(n3 + 0x15040 + n5 + 80, waterSurfaceInfo.address + n5 + 128);
            }
            CWater_SetVertex(n4, vector3, vector4, vector5, vector6);
            CFrame_SetPosition(n4 + 176, AddressOf(waterSurfaceInfo, pos));
            CWater_SetSize(n4, waterSurfaceInfo->sizeX, waterSurfaceInfo->sizeZ, DataBuffer_2);
            CWater_SetParam(n4, waterSurfaceInfo->params[0], waterSurfaceInfo->params[1], waterSurfaceInfo->params[2], waterSurfaceInfo->params[3]);
            CWater_SetColor(n4, uint8_t(waterSurfaceInfo->color[0]), uint8_t(waterSurfaceInfo->color[1]), uint8_t(waterSurfaceInfo->color[2]), 128);
        }
    }
    DC_WAITS(0x1815e0);

    // void LoadObjectParts(): each part of the town's parts info (CEditPartsInfo at 0x1D19BF0): below 24 a built
    // part (edBuildParts by its number), else by its kind (+ 0x244) 1 (edParts1) or 2 and 3 (edParts23), 0x2A0 bytes
    // each (CMapParts); its PTS entry by name (SearchPTS in edPtsBuffer, LoadPTS) and its info (EdInitToEPInfo).
    DC_FUNCTION(0x182390, "LoadObjectParts__Fv", void, LoadObjectParts, ())
    {
        Frame<0xc00> frame;
        Pointer<LoadObjectPartsFrame> loadObjectPartsFrame(frame + 0x0);
        World &w = world();
        int pTS, kind, frames;
        int editMapList = w.editMapList.address;
        loadObjectPartsFrame->objAnimes = editMapList + 0x1a260;
        loadObjectPartsFrame->partsEffects = editMapList + 0x20660;
        loadObjectPartsFrame->objTimers = editMapList + 0x22260;
        loadObjectPartsFrame->eventPoints = editMapList + 0x23260;
        for (int i = 0; turn(i < 7); i++)
        {
            *Pointer<uint32_t>(i * 4 + loadObjectPartsFrame.address + 736) = (i << 6) + loadObjectPartsFrame.address + 288;
            *Pointer<uint8_t>(*Pointer<uint32_t>(i * 4 + loadObjectPartsFrame.address + 736)) = 0;
        }
        int i = 0;
        int i2 = 0;
        for (int i3 = 0; turn(i3 < 64); i3++)
            loadObjectPartsFrame->loaded[i3].name[0] = 0;
        int i3 = 0;
        Pointer<CMapParts> mapParts;
        int loadPTS3 = 0;
        for (int i4 = 0; turn(i4 < 46); i4++)
        {
            loadObjectPartsFrame->parentParts = 0;
            loadObjectPartsFrame->hasPts = 0;
            int editMapList2 = w.editMapList.address;
            Pointer<MapPartsInfo> mapPartsInfo(editMapList2 + i4 * 728 + 56592);
            int partsInfo = 0;
            loadObjectPartsFrame->partsNo = i4;
            if (i4 >= 24)
            {
                mapPartsInfo = Pointer<MapPartsInfo>(editMapList2 + i2 * 728 + 0x13cb0);
                if (i4 >= 30)
                    mapPartsInfo = Pointer<MapPartsInfo>(editMapList2 + i * 728 + 0x14dc0);
                int subKind = mapPartsInfo->subKind;
                if (subKind != 1)
                {
                    if (subKind != 3 && subKind != 2)
                        goto L1;
                    int n = i * 7;
                    mapParts = Pointer<CMapParts>(w.edParts23 + n * 96);
                    loadObjectPartsFrame->index = i;
                    i++;
                }
                else
                {
                    int n = i2 * 7;
                    mapParts = Pointer<CMapParts>(w.edParts1 + n * 96);
                    loadObjectPartsFrame->index = i2;
                    i2++;
                }
            }
            else
            {
                int n = i4 * 7;
                mapParts = Pointer<CMapParts>(w.edBuildParts.address + n * 96);
                partsInfo = CEditPartsInfo_GetPartsInfo(g_EditPartsInfo, i4);
                loadObjectPartsFrame->index = i4;
            }
            for (int i5 = 0; turn(i5 < i3); i5++)
            {
                loadObjectPartsFrame->entryOffset = i5 * 36;
                if (!strcmp(mapPartsInfo.address, loadObjectPartsFrame->entryOffset + loadObjectPartsFrame.address + 768))
                {
                    loadObjectPartsFrame->parentParts = Pointer<LoadObjectPartsFrame>(loadObjectPartsFrame->entryOffset + loadObjectPartsFrame.address)->loaded[0].parts.address;
                    break;
                }
            }
            pTS = SearchPTS(w.edPtsBuffer, mapPartsInfo);
            if (pTS)
                loadObjectPartsFrame->hasPts = 1;
            CMapParts_Initialize(mapParts);
            if (!partsInfo)
            {
                for (int i5 = 0; turn(i5 < 24); i5++)
                {
                    if (mapPartsInfo->subKind == Pointer<CMapParts>(i5 * 672 + w.edBuildParts.address)->partsKind)
                    {
                        loadObjectPartsFrame->partsNo = i5;
                        break;
                    }
                }
            }
            kind = mapPartsInfo->kind;
            mapParts->index = loadObjectPartsFrame->index;
            mapParts->category = kind;
            mapParts->partsNo = loadObjectPartsFrame->partsNo;
            mapParts->partsKind = mapPartsInfo->subKind;
            mapParts->liftY = mapPartsInfo->float264;
            mapParts->word114 = mapPartsInfo->arg240;
            if (loadObjectPartsFrame->hasPts)
                loadPTS3 = LoadPTS3(mapParts, pTS, mapPartsInfo, loadObjectPartsFrame->objAnimes, loadObjectPartsFrame->partsEffects, loadObjectPartsFrame->objTimers, loadObjectPartsFrame->eventPoints, loadObjectPartsFrame->parentParts);
            else
            {
                if (partsInfo)
                {
                    loadPTS3 = ePartsInfoBuff().base + (ePartsInfoBuff().used << 4);
                    CDataAlloc2_1_Alloc(EPartsInfoBuff, (EdInitToEPInfo(AddressOf(w.editMapList, partsInfos[i4]), loadPTS3) >> 4) + 1);
                }
                LoadPTS2(mapParts, mapPartsInfo, loadObjectPartsFrame->objAnimes, loadObjectPartsFrame->partsEffects, loadObjectPartsFrame->objTimers, loadObjectPartsFrame->eventPoints);
            }
            if (partsInfo)
                CEditPartsInfo_Initialize2(g_EditPartsInfo, i4, loadPTS3);
            mapParts->partsInfo = Pointer<EditPartRecord>(CEditPartsInfo_GetPartsInfo(g_EditPartsInfo, loadObjectPartsFrame->partsNo));
            frames = mapParts->frames[3].address;
            if (frames)
                mapParts->lastLodFrame = frames;
            else
            {
                int frames2 = mapParts->frames[2].address;
                if (frames2)
                    mapParts->lastLodFrame = frames2;
                else
                {
                    int frames3 = mapParts->frames[1].address;
                    if (frames3)
                        mapParts->lastLodFrame = frames3;
                    else
                    {
                        int frames4 = mapParts->frames[0].address;
                        if (frames4)
                            mapParts->lastLodFrame = frames4;
                    }
                }
            }
            if (!loadObjectPartsFrame->parentParts)
            {
                strcpy(i3 * 36 + loadObjectPartsFrame.address + 768, mapPartsInfo.address);
                loadObjectPartsFrame->loaded[i3].parts = mapParts;
                i3++;
            }
        L1:
            ;
        }
    }

    // void EditPartsObjectOnOff(): every part of the parts info (CEditPartsInfo::GetNextParts from -1) switched on or
    // off by its info (EdPartsObjectOnOff on edBuildParts), then the ground's request check (CEditGround at
    // editGround).
    DC_FUNCTION(0x17ddb0, "EditPartsObjectOnOff__Fv", void, EditPartsObjectOnOff, ())
    {
        World &w = world();
        int nextParts = CEditPartsInfo_GetNextParts(g_EditPartsInfo, -1);
        for (;;)
        {
            if (nextParts < 0)
            {
                CEditGround_RequestCheck(w.editGround);
                return;
            }
            loopTurned();
            int partsInfo = CEditPartsInfo_GetPartsInfo(g_EditPartsInfo, nextParts);
            int n = nextParts * 7;
            EdPartsObjectOnOff(w.edBuildParts.address + n * 96, partsInfo, 0);
            nextParts = CEditPartsInfo_GetNextParts(g_EditPartsInfo, nextParts);
        }
    }

    // void BufferAllClear(): the data buffers cleared (visual, motion, texture, water, various, active).
    DC_FUNCTION(0x125bc0, "BufferAllClear__Fv", void, BufferAllClear, ())
    {
        World &w = world();
        dataAllocCount().count = 0;
        int i = (GlobalDataBuffer + dataAllocCount().count * 16).address;
        for (int i2 = 0; turn(i2 < 1690000); i2++)
        {
            *Pointer<Quad>(i) = Quad{};
            i += 16;
        }
        visualData().base = CDataAlloc_1_1690000_Alloc64(GlobalDataBuffer, 600000);
        visualData().size = 600000;
        visualData().used = 0;
        motionData().base = CDataAlloc_1_1690000_Alloc64(GlobalDataBuffer, 200000);
        motionData().size = 200000;
        motionData().used = 0;
        textureData().base = CDataAlloc_1_1690000_Alloc64(GlobalDataBuffer, 300000);
        textureData().size = 300000;
        textureData().used = 0;
        waterData().base = CDataAlloc_1_1690000_Alloc64(GlobalDataBuffer, 90000);
        waterData().size = 90000;
        waterData().used = 0;
        activeData0().base = CDataAlloc_1_1690000_Alloc64(GlobalDataBuffer, 25000);
        activeData0().size = 25000;
        activeData0().used = 0;
        activeData1().base = CDataAlloc_1_1690000_Alloc64(GlobalDataBuffer, 25000);
        activeData1().size = 25000;
        activeData1().used = 0;
        w.readBuffer = CDataAlloc_1_1690000_Alloc64(GlobalDataBuffer, 100000);
        packetWorkBuffer().base = 0;
        packetWorkBuffer().size = 4096;
        w.workBuffer = workbuffer;
        w.workBuffer->used = 0;
        waterData().used = 0;
        activeData0().used = 0;
        activeData1().used = 0;
    }

    // void InitializeDataBuffer(): the data buffers set up in the global buffer.
    DC_FUNCTION(0x125990, "InitializeDataBuffer__Fv", void, InitializeDataBuffer, ())
    {
        dataAllocCount().count = 0;
        memset((GlobalDataBuffer + dataAllocCount().count * 16).address, 0, 0x19c9900);
        waterData().base = CDataAlloc_1_1690000_Alloc64(GlobalDataBuffer, 10);
        waterData().size = 10;
        waterData().used = 0;
        activeData0().base = CDataAlloc_1_1690000_Alloc64(GlobalDataBuffer, 25000);
        activeData0().size = 25000;
        activeData0().used = 0;
        activeData1().base = CDataAlloc_1_1690000_Alloc64(GlobalDataBuffer, 25000);
        activeData1().size = 25000;
        waterData().used = 0;
        activeData0().used = 0;
        activeData1().used = 0;
    }

    // void EdLoadMainChara(char *, char *, CDataAlloc2<1> *): the town's character loaded (its model and motions).
    DC_FUNCTION(0x181480, "EdLoadMainChara__FPcPcP14CDataAlloc2<1>", void, EdLoadMainChara, (int a0, int a1, int a2))
    {
        Frame<0xa0> frame;
        Pointer<FrameAttributes> frameAttributes(frame + 0x40);
        World &w = world();
        int n = a2;
        if (!n)
        {
            n = CharaBuffer.address;
            charaBuffer().used = 0;
        }
        LoadFile(a0, w.readBuffer, 0);
        CMainChara_Initialize(MainChara);
        for (int i = 0; turn(i < 128); i++)
            CTexAnimeData_Initialize(CharaTexAnimeData + i * 88);
        CCharacter_InitializeTexAnime(MainChara, CharaTexAnimeData, 128);
        CCharacter_LoadPackData23(MainChara, w.readBuffer, a1, n, 8, n, 0);
        CFrameAttr_construct(frameAttributes);
        frameAttributes->scissor = 0;
        frameAttributes->renderByte = 1;
        CFrame_SetAttr(townMainChara().chara.rootFrame, frameAttributes, 1, 4);
        CCharacter_SetPosition3(MainChara, 0.0f, 0.0f, 0.0f);
        w.edChara = MainChara;
    }

    // int EdLoadVillager(unsigned int *, char *, CNPCharacter *, CDataAlloc2<1> *): a villager loaded (its model,
    // motions and script).
    DC_FUNCTION(0x1860c0, "EdLoadVillager__FPUiPcP12CNPCharacterP14CDataAlloc2<1>", void, EdLoadVillager2, (int a0, int a1, Pointer<CNPCharacter> a2, int a3))
    {
        Frame<0x120> frame;
        Pointer<FrameAttributes> frameAttributes(frame + 0xa0);
        int textureGroup = a2->textureGroup;
        strcpy(frame + 0x60, a1);
        a2->textureGroup = textureGroup;
        strcpy(int(AddressOf(a2, name).address), frame + 0x60);
        if (GetPackFile2(a0, 0x29b0b8 /* "info.cfg" */, 0))
            sprintf(int(frame + 0x80), int(0x29b0b8 /* "info.cfg" */));
        else
            sprintf(int(frame + 0x80), int(0x29b078 /* "%s.cfg" */), a1);
        callAt<void>(a2->vtable->loadPackData2, int(a2.address), a0, int(frame + 0x80), a3, textureGroup, a3, 0);
        if (a2->rootFrame)
        {
            CFrameAttr_construct(frameAttributes);
            frameAttributes->scissor = 0;
            frameAttributes->renderByte = 1;
            CFrame_SetAttr(a2->rootFrame, frameAttributes, 1, 4);
        }
        a2->on = 1;
        a2->fadeStep = 8;
        if (world().mapNo >= 11)
        {
            a2->on = 1;
            a2->homeReady = 1;
            a2->talkVariants = 0;
            a2->fade = 128.0f;
            *Pointer<Quad>(frame + 0x100) = *Pointer<Quad>(0x2699d0);
            *Pointer<Quad>(frame + 0x110) = *Pointer<Quad>(0x2699e0);
            callAt<void>(a2->vtable->setPositionPtr, int(a2.address), int(frame + 0x100));
            callAt<void>(a2->vtable->setRotationPtr, int(a2.address), int(frame + 0x110));
            a2->motionNo = 0;
            a2->motionFlags = 0;
            a2->motionOverride = -1.0f;
        }
        a2->textureGroup = textureGroup;
    }

    // void EdLoadVillager(char *, CNPCharacter *, CDataAlloc2<1> *): a villager loaded by name.
    DC_FUNCTION(0x186290, "EdLoadVillager__FPcP12CNPCharacterP14CDataAlloc2<1>", void, EdLoadVillager, (int a0, int a1, int a2))
    {
        Frame<0xc0> frame;
        World &w = world();
        if (!a0 || !*Pointer<uint8_t>(a0))
            return;
        GetEditDataDir(frame + 0x80);
        sprintf(int(frame + 0x40), int(0x29b0a8 /* "%schara/%s.chr" */), int(frame + 0x80), a0);
        if (!LoadFile2(frame + 0x40, w.readBuffer, 0, 0))
            return;
        EdLoadVillager2(w.readBuffer, a0, a1, a2);
    }

    // void EdInitVilagerPosition(CNPCharacter *, VILLAGER_INFO *, CEditGround *, float (*)[4]): a villager placed on
    // the ground (its position, its angle, its route).
    DC_FUNCTION(0x186510, "EdInitVilagerPosition__FP12CNPCharacterP13VILLAGER_INFOP11CEditGroundPA4_f", void, EdInitVilagerPosition, (Pointer<CNPCharacter> a0, Pointer<VillagerInfo> a1, int a2, int a3))
    {
        Frame<0x210> frame;
        Pointer<EdInitVilagerPositionFrame> edInitVilagerPositionFrame(frame + 0x0);
        Pointer<FVector> vector(frame + 0xf0);
        Pointer<FVector> vector2(frame + 0x1f0);
        Pointer<FVector> vector3(frame + 0x200);
        if (world().mapNo >= 11)
        {
            RestoreVillagerInfo(a1);
            for (int i = 0; turn(i < 10); i++)
            {
                int n = 1;
                int number = a1[i].number;
                if (number >= 0)
                {
                    if (CEditGround_GetPeoplePos(a2, number, frame + 0x100))
                    {
                        vector->z = 0.0f;
                        vector->x = 0.0f;
                        vector->y = edInitVilagerPositionFrame->peoplePos.w;
                        edInitVilagerPositionFrame->peoplePos.w = 1.0f;
                        a1[i].placed = 1;
                        sceVu0CopyVector(frame + 0xe0, frame + 0x100);
                        sceVu0CopyVector(i * 144 + a1.address + 112, frame + 0xe0);
                        sceVu0CopyVector(i * 144 + a1.address + 128, vector.address);
                    }
                    else
                        n = 0;
                    CNPCharacter_ClearSeq(a0.address + i * 5280);
                    a0[i].talkVariants = 0;
                    a0[i].talkInfo = a1[i].number;
                    callAt<void>(a0[i].vtable->setPositionPtr, int(a0.address + i * 5280), int(frame + 0xe0));
                    callAt<void>(a0[i].vtable->setRotationXyz, int(a0.address + i * 5280), Float(vector->x), Float(vector->y), Float(vector->z));
                    a0[i].homeReady = n;
                }
            }
            return;
        }
        int i;
        for (i = 0; turn(a1[i].name[0]); i++)
        {
        }
        RestoreVillagerInfo(a1);
        int n = i >> 1;
        edInitVilagerPositionFrame->toPlace = i - n;
        edInitVilagerPositionFrame->seed = rand();
        for (int i2 = 0; turn(i2 < 10); i2++)
            a1[i2].placed = 0;
        while (turn(a1[i].name[0]))
            i++;
        int i2 = 0;
        for (int i3 = 0; turn(i3 < 10); i3++)
        {
            if (!a1[i3].placed && !a1[i3].walks)
            {
                i2++;
                a1[i3].placed = 1;
                if (i2 >= n)
                    break;
            }
        }
        while (turn(i2 < n))
        {
            int randomVillager = GetRandomVillager(a1);
            a1[randomVillager].placed = 1;
            a1[randomVillager].walks = 0;
            i2++;
        }
        for (int i3 = 0; turn(i3 < edInitVilagerPositionFrame->toPlace); i3++)
        {
            int randomMoveVillager = GetRandomMoveVillager(a1);
            if (randomMoveVillager < 0)
                break;
            edInitVilagerPositionFrame->placedFlag = randomMoveVillager * 144 + a1.address + 64;
            a1[randomMoveVillager].placed = 1;
            edInitVilagerPositionFrame->walksFlag = randomMoveVillager * 144 + a1.address + 84;
            a1[randomMoveVillager].walks = 1;
            int n2 = 0;
            int i4 = 0;
            if (a3)
            {
                i4 = 1;
                sceVu0CopyVector(edInitVilagerPositionFrame.address + 272, a3);
            }
            for (int i5 = 0; turn(i5 < 10); i5++)
            {
                if (Member(VillagerInfo, walks, edInitVilagerPositionFrame->walksFlag))
                {
                    int n3 = i4;
                    i4++;
                    sceVu0CopyVector((n3 << 4) + edInitVilagerPositionFrame.address + 272, a1.address + i5 * 144 + 112);
                }
            }
            for (int i5 = 0; turn(i5 < i4); i5++)
                *Pointer<uint32_t>(i5 * 16 + edInitVilagerPositionFrame.address + 284) = 0x43480000;
            edInitVilagerPositionFrame->partPos.w = -1.0f;
            int partsObject = CEditGround_GetPartsObject(a2, a1[randomMoveVillager].partsNo);
            if (partsObject)
            {
                sceVu0CopyVector(frame + 0x1d0, partsObject + 16);
                edInitVilagerPositionFrame->partPos.w = 200.0f;
            }
            do
            {
                if (CEditGround_GetRandomPlanePos(a2, frame + 0x1c0, frame + 0x110, i4, frame + 0x1d0))
                {
                    sceVu0CopyVector(a1.address + randomMoveVillager * 144 + 112, frame + 0x1c0);
                    break;
                }
                Float w = edInitVilagerPositionFrame->partPos.w;
                if (w > 500.0f)
                {
                    edInitVilagerPositionFrame->partPos.w = -1.0f;
                    if (CEditGround_GetRandomPlanePos(a2, frame + 0x1c0, frame + 0x110, i4, frame + 0x1d0))
                    {
                        sceVu0CopyVector(a1.address + randomMoveVillager * 144 + 112, frame + 0x1c0);
                        break;
                    }
                    n2 = 1;
                    break;
                }
                edInitVilagerPositionFrame->partPos.w = w + 100.0f;
            } while (turn(true));
            if (n2)
                Member(VillagerInfo, placed, edInitVilagerPositionFrame->placedFlag) = 0;
        }
        int randomVillager = GetRandomVillager(a1);
        while (turn(randomVillager >= 0))
        {
            a1[randomVillager].placed = 1;
            a1[randomVillager].walks = 0;
            randomVillager = GetRandomVillager(a1);
        }
        int i3 = 0;
        for (;;)
        {
            if (i3 >= 10)
            {
                srand(edInitVilagerPositionFrame->seed);
                return;
            }
            loopTurned();
            if (a1[i3].placed)
            {
                sceVu0CopyVector(frame + 0x1e0, a1.address + i3 * 144 + 112);
                sceVu0CopyVector(vector2.address, a1.address + i3 * 144 + 128);
                int n2 = 0;
                int partsNo = a1[i3].partsNo;
                if (partsNo < 0)
                {
                    a0[i3].partsNo = partsNo;
                    n2 = 1;
                }
                else
                {
                    a0[i3].partsNo = partsNo;
                    if (CEditGround_GetPartsObject(a2, a1[i3].partsNo))
                    {
                        Pointer<EditPartRecord> partsInfo(CEditPartsInfo_GetPartsInfo(g_EditPartsInfo, a1[i3].partsNo));
                        if (partsInfo->inUse > 0 && partsInfo->pieces[a1[i3].partsEntry].got)
                            n2 = 1;
                        if (CEditPartsInfo_CheckComplete(g_EditPartsInfo, a1[i3].partsNo) && !CEditPartsInfo_GetCompEvent(g_EditPartsInfo, a1[i3].partsNo) && a1[i3].waitCompEvent)
                            n2 = 0;
                    }
                }
                if (!a1[i3].walks)
                {
                    if (CEditGround_GetPeoplePos(a2, a1[i3].number, vector3))
                    {
                        vector2->z = 0.0f;
                        vector2->x = 0.0f;
                        vector2->y = vector3->w;
                        vector3->w = 1.0f;
                        sceVu0CopyVector(frame + 0x1e0, vector3.address);
                        sceVu0CopyVector(a1.address + i3 * 144 + 112, frame + 0x1e0);
                        sceVu0CopyVector(a1.address + i3 * 144 + 128, vector2.address);
                    }
                    else
                        n2 = 0;
                }
                CNPCharacter_ClearSeq(a0.address + i3 * 5280);
                a0[i3].talkVariants = a1[i3].walks;
                a0[i3].talkInfo = a1[i3].number;
                callAt<void>(a0[i3].vtable->setPositionPtr, int(a0.address + i3 * 5280), int(frame + 0x1e0));
                callAt<void>(a0[i3].vtable->setRotationXyz, int(a0.address + i3 * 5280), Float(vector2->x), Float(vector2->y), Float(vector2->z));
                a0[i3].homeReady = n2;
                a0[i3].motionNo = 0;
                a0[i3].motionFlags = 0;
                a0[i3].motionOverride = -1.0f;
            }
            i3++;
        }
    }

    // void SetPacketReadBuffer(int, int): the read buffer and the packet buffers set up.
    DC_FUNCTION(0x125ae0, "SetPacketReadBuffer__Fii", void, SetPacketReadBuffer, (int a0, int a1))
    {
        World &w = world();
        w.readBuffer = CDataAlloc_1_1690000_Alloc64(GlobalDataBuffer, a1);
        packetWorkBuffer().base = 0;
        packetWorkBuffer().size = 2048;
        w.workBuffer = workbuffer;
        w.workBuffer->used = 0;
        printf(int(0x298d88 /* "%d/%d\n" */), int(dataAllocCount().count), 1690000);
    }

    // void EdInitVilager(VILLAGER_INFO *, CEditGround *, ...): the town's villagers loaded and placed.
    DC_FUNCTION(0x185f40, "EdInitVilager__FP13VILLAGER_INFOP11CEditGroundP1", void, EdInitVilager, (Pointer<VillagerInfo> a0, int a1, int a2))
    {
        Frame<0x140> frame;
        Pointer<FileSize> fileSize(frame + 0x13c);
        int readBuffer = world().readBuffer;
        if (a2)
            readBuffer = a2;
        for (int i = 0; turn(i < 10); i++)
        {
            *Pointer<uint32_t>(i * 4 + (frame + 0) + 128) = a0.address + i * 144;
            a0[i].placed = 0;
            int n = (EdVillager + i).address;
            CNPCharacter_Initialize(n);
            EdVillager[i].textureGroup = i + 54;
            int n2 = *Pointer<uint32_t>(i * 4 + (frame + 0) + 128);
            strcpy(n + 5192, n2);
            GetEditDataDir(frame + 0xf0);
            sprintf(int(frame + 0xb0), int(0x29b0a8 /* "%schara/%s.chr" */), int(frame + 0xf0), n2);
            if (a2)
            {
                LoadFileBG(frame + 0xb0, readBuffer, fileSize);
                readBuffer += ((((fileSize->size >> 6) + 1) << 6) >> 4) << 4;
            }
            else
                EdLoadVillager(n2, n, EdVillagerBuffer);
        }
    }

    // EdVillagerAppearMove(int, int, int): a leaf (no calls).
    DC_FUNCTION(0x185720, "EdVillagerAppearMove__Fiii", void, EdVillagerAppearMove, (int a0, int a1, int a2))
    {
        if (a0 < 0)
            return;
        if (a0 >= 16)
            return;
        if (a2 < appear[a0].priority)
            return;
        appear[a0].moveTo = a1;
    }

    // RestoreVillagerInfo(VILLAGER_INFO *): a leaf (no calls).
    DC_FUNCTION(0x185780, "RestoreVillagerInfo__FP13VILLAGER_INFO", void, RestoreVillagerInfo, (int a0))
    {
        for (int i = 0; turn(i < 10); i++)
        {
            int n = i * 144;
            int i2 = (restore_info + n).address;
            int i3 = a0 + n;
            int i4 = 9;
            do
            {
                Quad quad = *Pointer<Quad>(i2);
                i2 += 16;
                i4--;
                *Pointer<Quad>(i3) = quad;
                i3 += 16;
            } while (turn(i4 > 0));
        }
    }

    // EdSelectVillager(VILLAGER_INFO *, float, EDIT_MAP_INFO *): it calls EdInitVillagerTable, EdGetTime.
    DC_FUNCTION(0x1857e0, "EdSelectVillager__FP13VILLAGER_INFOfP13EDIT_MAP_INFO", void, EdSelectVillager, (Pointer<VillagerInfo> a0, Float a1, int a2))
    {
        EdInitVillagerTable(a1, a2);
        EdGetTime(a1);
        for (int i = 0; turn(i < 10); i++)
            Element(VillagerControl, chosen, (select_table + i * 4).address) = -1;
        int i = 0;
        for (int i2 = 0; turn(i2 < 16 && i < 6); i2++)
        {
            int state = appear[i2].state;
            if (state == 4 || state == 2)
            {
                Element(VillagerControl, chosen, (select_table + i * 4).address) = i2;
                i++;
            }
        }
        for (int i2 = 0; turn(i2 < 10 && i < 6); i2++)
        {
            int table = Element(VillagerControl, table, (appear_table + i2 * 4).address);
            if (table < 0)
                break;
            int state = appear[table].state;
            if (state != 3 && state != 1)
            {
                int n = 0;
                for (int i3 = 0; turn(i3 < i); i3++)
                {
                    if (Element(VillagerControl, chosen, (select_table + i3 * 4).address) == table)
                    {
                        n = 1;
                        break;
                    }
                }
                if (!n)
                {
                    Element(VillagerControl, chosen, (select_table + i * 4).address) = table;
                    i++;
                }
            }
        }
        int i2;
        for (i2 = 0; turn(i2 < 10); i2++)
        {
            int chosen = Element(VillagerControl, chosen, (select_table + i2 * 4).address);
            if (chosen < 0)
                a0[i2].name[0] = 0;
            else
            {
                int i3 = a0.address + i2 * 144;
                int i4 = chosen * 144 + a2 + 0x18400;
                int i5 = 9;
                int i6 = i3;
                do
                {
                    Quad quad = *Pointer<Quad>(i4);
                    i4 += 16;
                    i5--;
                    *Pointer<Quad>(i6) = quad;
                    i6 += 16;
                } while (turn(i5 > 0));
                int chosen2 = Element(VillagerControl, chosen, (select_table + i2 * 4).address);
                if (appear[chosen2].state)
                {
                    int moveTo = appear[chosen2].moveTo;
                    if (moveTo >= 0)
                        a0[i2].walks = moveTo;
                }
                int i7 = (restore_info + i2 * 144).address;
                int i8 = 9;
                do
                {
                    Quad quad = *Pointer<Quad>(i3);
                    i3 += 16;
                    i8--;
                    *Pointer<Quad>(i7) = quad;
                    i7 += 16;
                } while (turn(i8 > 0));
            }
        }
        if (i2 >= 9)
            return;
        a0[i2].name[0] = 0;
    }

    // EdCheckVillagerIn(int, VILLAGER_INFO *): it calls CEditPartsInfo::GetPartsInfo.
    DC_FUNCTION(0x185af0, "EdCheckVillagerIn__FiP13VILLAGER_INFO", int, EdCheckVillagerIn, (int a0, Pointer<VillagerInfo> a1))
    {
        if (a0 < 0 || a0 >= 16)
            return 0;
        int state = appear[a0].state;
        if (state != 1)
        {
            if (state)
                return 0;
            for (int i = 0; turn(i < 10); i++)
            {
                if (a0 == Element(VillagerControl, chosen, (select_table + i * 4).address))
                    return 0;
            }
        }
        int partsNo = a1->partsNo;
        if (partsNo < 0)
            return 1;
        int partsInfo = CEditPartsInfo_GetPartsInfo(g_EditPartsInfo, partsNo);
        if (!partsInfo)
            return 0;
        int partsEntry = a1->partsEntry;
        if (partsEntry < 0)
            return 0;
        if (!Member(EditPartPiece, got, uint32_t(partsEntry * 32 + partsInfo + 44)))
            return 0;
        return 1;
    }

    // EdCheckVillager(int, VILLAGER_INFO *, CEditGround *): it calls CEditPartsInfo::GetPartsInfo,
    // CEditGround::GetPartsObject.
    DC_FUNCTION(0x185c50, "EdCheckVillager__FiP13VILLAGER_INFOP11CEditGround", int, EdCheckVillager, (int a0, Pointer<VillagerInfo> a1, int a2))
    {
        if (a0 < 0 || a0 >= 16)
            return 0;
        if (!a2)
            return 0;
        int partsNo = a1->partsNo;
        if (partsNo < 0)
            return 1;
        int partsInfo = CEditPartsInfo_GetPartsInfo(g_EditPartsInfo, partsNo);
        if (!partsInfo)
            return 0;
        if (!CEditGround_GetPartsObject(a2, a1->partsNo))
            return 0;
        int partsEntry = a1->partsEntry;
        if (partsEntry < 0)
            return 0;
        if (!Member(EditPartPiece, got, uint32_t(partsEntry * 32 + partsInfo + 44)))
            return 0;
        return 1;
    }

    // GetRandomVillager(VILLAGER_INFO *): it calls rand.
    DC_FUNCTION(0x185d50, "GetRandomVillager__FP13VILLAGER_INFO", int, GetRandomVillager, (int a0))
    {
        Frame<0x50> frame;
        Pointer<GetRandomVillagerFrame> getRandomVillagerFrame(frame + 0x0);
        int i = 0x269970;
        int i2 = frame + 0x20;
        int i3 = 2;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            i += 16;
            i3--;
            *Pointer<Quad>(i2) = quad;
            i2 += 16;
        } while (turn(i3 > 0));
        *Pointer<uint64_t>(i2) = *Pointer<uint64_t>(i);
        int i4 = 0;
        for (int i5 = 0; turn(i5 < 10); i5++)
        {
            if (!Pointer<VillagerInfo>(i5 * 144 + a0)->placed && Pointer<VillagerInfo>(i5 * 144 + a0)->name[0])
            {
                getRandomVillagerFrame->candidates[i4] = i5;
                i4++;
            }
        }
        if (i4 <= 0)
            return -1;
        int rand2 = rand();
        return getRandomVillagerFrame->candidates[rand2 % i4];
    }

    // GetRandomMoveVillager(VILLAGER_INFO *): it calls rand.
    DC_FUNCTION(0x185e40, "GetRandomMoveVillager__FP13VILLAGER_INFO", int, GetRandomMoveVillager, (int a0))
    {
        Frame<0x50> frame;
        Pointer<GetRandomMoveVillagerFrame> getRandomMoveVillagerFrame(frame + 0x0);
        int i = 0x2699a0;
        int i2 = frame + 0x20;
        int i3 = 2;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            i += 16;
            i3--;
            *Pointer<Quad>(i2) = quad;
            i2 += 16;
        } while (turn(i3 > 0));
        *Pointer<uint64_t>(i2) = *Pointer<uint64_t>(i);
        int i4 = 0;
        for (int i5 = 0; turn(i5 < 10); i5++)
        {
            if (!Pointer<VillagerInfo>(i5 * 144 + a0)->placed && Pointer<VillagerInfo>(i5 * 144 + a0)->name[0] && Pointer<VillagerInfo>(i5 * 144 + a0)->walks)
            {
                getRandomMoveVillagerFrame->candidates[i4] = i5;
                i4++;
            }
        }
        if (i4 <= 0)
            return -1;
        int rand2 = rand();
        return getRandomMoveVillagerFrame->candidates[rand2 % i4];
    }

    // EdInitVillagerOnOff(CNPCharacter *, VILLAGER_INFO *, CEditGround *): it calls CEditGround::GetPartsObject,
    // CEditPartsInfo::GetPartsInfo, CEditPartsInfo::CheckComplete, CEditPartsInfo::GetCompEvent.
    DC_FUNCTION(0x186360, "EdInitVillagerOnOff__FP12CNPCharacterP13VILLAGER_INFOP11CEditGround", void, EdInitVillagerOnOff, (int a0, Pointer<VillagerInfo> a1, int a2))
    {
        for (int i = 0; turn(i < 10); i++)
        {
            if (a1[i].placed)
            {
                int n = 0;
                int partsNo = a1[i].partsNo;
                if (partsNo >= 0 && Pointer<CNPCharacter>(i * 5280 + a0)->talkInfo >= 0)
                {
                    Pointer<CNPCharacter>(i * 5280 + a0)->partsNo = partsNo;
                    if (!CEditGround_GetPartsObject(a2, a1[i].partsNo))
                        goto L1;
                    Pointer<EditPartRecord> partsInfo(CEditPartsInfo_GetPartsInfo(g_EditPartsInfo, a1[i].partsNo));
                    if (partsInfo->inUse > 0 && partsInfo->pieces[a1[i].partsEntry].got)
                        n = 1;
                    if (!CEditPartsInfo_CheckComplete(g_EditPartsInfo, a1[i].partsNo) || CEditPartsInfo_GetCompEvent(g_EditPartsInfo, a1[i].partsNo) || !a1[i].waitCompEvent)
                        goto L1;
                    n = 0;
                    goto L1;
                }
                Pointer<CNPCharacter>(i * 5280 + a0)->partsNo = partsNo;
                n = 1;
            L1:
                Pointer<CNPCharacter>(i * 5280 + a0)->homeReady = n;
            }
        }
    }

    // CCollisionMDT::Initialize(): a leaf (no calls).
    DC_FUNCTION(0x125970, "Initialize__13CCollisionMDTFv", void, CCollisionMDT_Initialize, (Pointer<CCollisionMDT> self))
    {
        self->mdtData = nullptr;
        self->polyList = 0;
        self->polyCount = 0;
    }

    // htoi(char *): a leaf (no calls).
    DC_FUNCTION(0x125e20, "htoi__FPc", int, htoi, (int a0))
    {
        int i = a0;
        int i2 = 0;
        int i3 = 0;
        for (;;)
        {
            int n = i;
            i++;
            if (!*Pointer<uint8_t>(n))
                break;
            loopTurned();
            i2++;
        }
        int n = 1;
        for (int i4 = 0; turn(i4 < i2); i4++)
        {
            int n2 = *Pointer<uint8_t>(i2 - i4 + a0 - 1);
            int n3 = 0;
            if (n2 >= 48 && n2 < 58)
                n3 = n2 - 48;
            if (n2 >= 97 && n2 < 103)
                n3 = n2 - 87;
            if (n2 >= 65 && n2 < 71)
                n3 = n2 - 55;
            i3 += n3 * n;
            n = n << 4;
        }
        return i3;
    }

    // SetFrameAttr(CFrame *, int): it calls htoi, SetFrameAttr.
    DC_FUNCTION(0x125ef0, "SetFrameAttr__FP6CFramei", void, SetFrameAttr, (Pointer<CFrame> a0, int a1))
    {
        Frame<0x40> frame;
        Pointer<SetFrameAttrFrame> setFrameAttrFrame(frame + 0x0);
        int n = 1;
        a0->attr.scissor = 1;
        a0->attr.attrFloat = 150.0f;
        int n2 = int(AddressOf(a0, name).address);
        if (!a0->name)
            n = 0;
        int i = n2 + 1;
        do
        {
            int n3 = int8_t(*Pointer<uint8_t>(i));
            if (!n3)
            {
                n = 0;
                break;
            }
            if (n3 == 95 && int8_t(*Pointer<uint8_t>(i - 1)) == 95)
                break;
            i++;
        } while (turn(true));
        while (turn(n))
        {
            int n3 = int8_t(*Pointer<uint8_t>(i));
            if (!n3)
                break;
            if (n3 != 86 && n3 != 118)
            {
                if (n3 != 79 && n3 != 111)
                {
                    if (n3 != 84 && n3 != 116)
                    {
                        if (n3 != 66 && n3 != 98)
                        {
                            if (n3 != 77 && n3 != 109)
                            {
                                if (n3 != 83 && n3 != 115)
                                {
                                    if (n3 != 70 && n3 != 102)
                                    {
                                        if (n3 != 90 && n3 != 122)
                                        {
                                            if (n3 != 65 && n3 != 97)
                                            {
                                                if (n3 != 78 && n3 != 110)
                                                {
                                                    if (n3 == 67 || n3 == 99)
                                                    {
                                                        a0->attr.ownLight = 1;
                                                        a0->attr.ambientR = 128.0f;
                                                        a0->attr.ambientG = 128.0f;
                                                        a0->attr.ambientB = 128.0f;
                                                        a0->attr.ambientA = 128.0f;
                                                    }
                                                }
                                                else
                                                    a0->attr.scissor = 0;
                                            }
                                            else
                                            {
                                                setFrameAttrFrame->code[0] = *Pointer<uint8_t>(i + 1);
                                                i += 2;
                                                setFrameAttrFrame->code[1] = *Pointer<uint8_t>(i);
                                                setFrameAttrFrame->code[2] = 0;
                                                int code = setFrameAttrFrame->code[0];
                                                if (code >= 97 && code < 123)
                                                    setFrameAttrFrame->code[0] = code - 32;
                                                int code2 = setFrameAttrFrame->code[1];
                                                if (code2 >= 97 && code2 < 123)
                                                    setFrameAttrFrame->code[1] = code2 - 32;
                                                int code3 = setFrameAttrFrame->code[0];
                                                if (code3 == 80 && setFrameAttrFrame->code[1] == 80)
                                                    a0->attr.blend = 1;
                                                else if (code3 == 78 && setFrameAttrFrame->code[1] == 78)
                                                    a0->attr.blend = -1;
                                                else
                                                    a0->attr.alphaRef = htoi(frame + 0x3c);
                                            }
                                        }
                                        else
                                            a0->attr.zWrite = 0;
                                    }
                                    else
                                        a0->attr.renderByte = 0;
                                }
                                else
                                    a0->attr.renderBit = 1;
                            }
                            else
                                a0->attr.renderAttr = 1;
                        }
                        else
                        {
                            i++;
                            int n4 = int8_t(*Pointer<uint8_t>(i));
                            if (!n4)
                                i--;
                            else
                            {
                                if (n4 == 89 || n4 == 121)
                                    a0->attr.billboard = 2;
                                int n5 = int8_t(*Pointer<uint8_t>(i));
                                if (n5 == 65 || n5 == 97)
                                    a0->attr.billboard = 3;
                            }
                        }
                    }
                    else
                        a0->attr.lightsToAmbient = 1;
                }
                else
                    a0->attr.zAlways = 1;
            }
            else
            {
                a0->attr.drawFlags = 2;
                a0->collisionFlags = 2;
            }
            i++;
        }
        if (!a1)
            return;
        for (Pointer<CFrame> child = a0->child; turn(child); child = child->brother)
            SetFrameAttr(child, a1);
    }

    // SetDataBuffer(CDataAlloc2<1> *, int): it calls CDataAlloc_1_1690000_::Alloc64.
    DC_FUNCTION(0x125a90, "SetDataBuffer__FP14CDataAlloc2<1>i", int, SetDataBuffer, (Pointer<CDataAlloc2> a0, int a1))
    {
        int n1_1690000_Alloc64 = CDataAlloc_1_1690000_Alloc64(GlobalDataBuffer, a1);
        a0->base = n1_1690000_Alloc64;
        a0->size = a1;
        a0->used = 0;
        return n1_1690000_Alloc64;
    }
}
