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
        Pointer<char> editDataDir(frame + 0x40);
        Pointer<char> editDataDir2(frame + 0xc0);
        Pointer<uint8_t> bytes(frame + 0x140);
        Pointer<FVector> vector(frame + 0x190);
        Pointer<FVector> vector2(frame + 0x1a0);
        Pointer<FVector> vector3(frame + 0x1b0);
        Pointer<char> editDataDir3(frame + 0x1c0);
        Pointer<char> editDataDir4(frame + 0x200);
        Pointer<char> languageName(frame + 0x240);
        Pointer<char> text(frame + 0x250);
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
            sprintf(EditMapName, 0x29a948 /* "e0%d" */, mapNo + 1);
        int mapNo2 = w.mapNo;
        if (mapNo2 >= 11)
        {
            int n = mapNo2 - 10;
            if (n < 10)
                sprintf(EditMapName, 0x29a950 /* "s0%d" */, n);
            else
                sprintf(EditMapName, 0x29a958 /* "s%d" */, n);
        }
        if (w.edNowMap == 99)
        {
            strcpy(EditDataDir, 0x29a960);
            w.edMapNoFlag = 1;
        }
        else
        {
            strcpy(EditDataDir, 0x29a968 /* "gedit/" */);
            strcat(EditDataDir, EditMapName);
            strcat(EditDataDir, 0x29a970);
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
        Pointer<CEditGround> operator_new2(operator_new(0x20960, CDataAlloc2_1_Alloc(EtcDataBuffer, 8343)));
        if (operator_new2)
            operator_new2 = CEditGround_construct(operator_new2);
        w.editGround = operator_new2;
        w.edBuildParts = Pointer<CMapParts>(game_construct_new_array(operator_new_array(16144, CDataAlloc2_1_Alloc(EtcDataBuffer, 1009)), 0x19a960, 0, 672, 24));
        w.edVillagers = Pointer<CCharacter>(game_construct_new_array(operator_new_array(18128, CDataAlloc2_1_Alloc(EtcDataBuffer, 1136)), 0x143530, 0, 4528, 4));
        w.edParts23 = game_construct_new_array(operator_new_array(10768, CDataAlloc2_1_Alloc(EtcDataBuffer, 688)), 0x19a960, 0, 672, 16);
        w.edParts1 = game_construct_new_array(operator_new_array(4048, CDataAlloc2_1_Alloc(EtcDataBuffer, 258)), 0x19a960, 0, 672, 6);
        MGSetRenderInfo(800.0f, 10.0f, Float(65535));
        GetEditDataDir(editDataDir);
        strcat(editDataDir, 0x29a978 /* "mapinfo.cfb" */);
        w.editMapList = Pointer<EditMapInfo>(CDataAlloc2_1_Alloc(EtcDataBuffer, 11303));
        w.interiorInfo = Pointer<InteriorInfo>(CDataAlloc2_1_Alloc(EtcDataBuffer, 1101));
        if (!w.edMapNoFlag)
            LoadEditMapData(w.editMapList, editDataDir, w.mapNo);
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
                if (size < i)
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
        edEventInfo().villagers = EdVillager;
        edEventInfo().villagerCount = 10;
        edEventInfo().mesWin[0] = EditMes1;
        edEventInfo().villagerInfo = AddressOf(w.editMapList, villagers[0]).as<int>();
        Pointer<CEditGround> editGround = w.editGround;
        edEventInfo().ground = editGround;
        edEventInfo().fixPartsCount = 64;
        edEventInfo().fixParts = int(AddressOf(editGround, moreParts[0]).address);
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
        copyBlock(now_fog, AddressOf(w.editMapList, fogs[0]), 20, 4);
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
        w.talkCamera = MainCamera.as<CCamera>();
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
                GetEditDataDir(editDataDir2);
                strcat(editDataDir2, 0x29a9e0 /* "gdata0.edt" */);
                int loadFile = LoadFile2(editDataDir2, w.readBuffer, 0, 0);
                for (int partsNo = 0; turn(partsNo < 22); partsNo++)
                {
                    g_EditPartsInfo->records[partsNo].inUse = 1;
                    int partsInfo = CEditPartsInfo_GetPartsInfo(g_EditPartsInfo, partsNo);
                    for (int i = 0; turn(i < 6); i++)
                        Member(EditPartPiece, got, uint32_t(i * 32 + partsInfo + 44)) = 1;
                }
                for (int i = 0; turn(i < 36); i++)
                    *(EditElementInfo + (i * 8 + 4)).as<uint32_t>() = i % 15 + 1;
                copyBlock(bytes, 0x269350, 80, 16);
                Pointer<uint16_t> elemData(CSaveData_GetElemData(w.saveDataPtr, 0));
                if (loadFile)
                    CEditGround_Load(w.editGround, w.readBuffer);
                CEditGround_MakePartsBox(w.editGround);
                for (int i = 0; turn(i < 128); i++)
                {
                    *elemData = 65535;
                    elemData++;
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
        int base = dataBuffer().base + (used << 4);
        int size = dataBuffer().size - used;
        if (size < 326000)
            printf(0x29a9f0 /* "Allocation error!!\n" */);
        int i = base & 63;
        if (base < 0 && i)
            i -= 64;
        if (i)
            base += ((64 - i) >> 4) << 4;
        edNPCBuffer().base = base;
        int size2 = size - 4;
        edNPCBuffer().size = size2;
        edNPCBuffer().used = 0;
        edVillagerBuffer().base = base;
        edVillagerBuffer().size = size2;
        edVillagerBuffer().used = 0;
        w.edVillagerPick = edNPCBuffer().base + (edNPCBuffer().used << 4) + ((size >> 1) << 4);
        int edVillagerPick = w.edVillagerPick;
        int i2 = edVillagerPick & 63;
        if (edVillagerPick < 0 && i2)
            i2 -= 64;
        if (i2)
            w.edVillagerPick += ((64 - i2) >> 4) << 4;
        EdCreateVillagerTable(w.editMapList);
        EdInitVillagerControl();
        EdInitVillagerTable(w.editNowTime, w.editMapList);
        EdLoadMainChara(0x29aa08 /* "chara/c01d.chr" */, 0x29aa18 /* "info.cfg" */, CharaBuffer);
        copyBytes(vector, 0x2693a0, 32);
        w.gameMode = 1;
        EdGetFadeColor(vector3);
        Float r = Float(fptosi(vector3->x));
        Float g = Float(fptosi(vector3->y));
        EdFadeIn(128, r, g, Float(fptosi(vector3->z)));
        Pointer<CMainChara> edChara = w.edChara;
        edChara->chara.vtable->setPositionPtr(edChara, vector);
        Pointer<CMainChara> edChara2 = w.edChara;
        edChara2->chara.vtable->setRotationPtr(edChara2, vector2);
        Float angle2 = vector2->y - 3.141592f;
        if (angle2 < 3.141592f)
            angle2 -= 6.2831855f;
        CCameraFollow_SetAngleSoon(MainCamera, angle2);
        CCameraFollow_SetFollow(MainCamera, vector->x, 14.0f + vector->y, vector->z);
        CCameraFollow_Step(MainCamera, -1);
        w.edEffectBuffer = CDataAlloc2_1_Alloc(EtcDataBuffer, 2048);
        CEffectGroup_Initialize(EdEffectGroup, w.edEffectBuffer, 128);
        CEffectGroup_Clear(EdEffectGroup);
        EdInitMesParam();
        editMes1().fontTexture = 26;
        editEventMes1().fontTexture = 26;
        editMes1().glyphBuf = MesWinTexBuff_01.as<char>();
        editEventMes1().glyphBuf = MesWinTexBuff_02.as<char>();
        int readBuffer = edMesBuffer().base + (edMesBuffer().used << 4);
        GetEditDataDir(editDataDir4);
        GetEditDataDir(editDataDir3);
        strcat(editDataDir3, EditMapName);
        strcat(editDataDir3, 0x29aa28 /* "talk" */);
        GetLanguageName(languageName);
        strcat(editDataDir3, languageName);
        strcat(editDataDir3, 0x29aa30 /* ".mes" */);
        strcat(editDataDir4, 0x29aa38 /* "fconv.bin" */);
        if (!LoadFile2(editDataDir3, readBuffer, fileSize2, 0) && !LoadFile2(editDataDir4, readBuffer, fileSize2, 0))
            LoadFile(0x29aa50 /* "gedit/e01/fconv.bin" */, readBuffer, fileSize2);
        CDataAlloc2_1_Alloc(EdMesBuffer, (fileSize2->size >> 4) + 1);
        ClsMes_SetBuff(EditMes1, readBuffer);
        CDataAlloc2_1_Align64(EdMesBuffer);
        int readBuffer2 = edMesBuffer().base + (edMesBuffer().used << 4);
        LoadFile(0x29aa70 /* "gedit/system/editsys.bin" */, readBuffer2, fileSize2);
        CDataAlloc2_1_Alloc(EdMesBuffer, (fileSize2->size >> 4) + 1);
        editSystemMes().glyphBuf = MesWinTexBuff_01.as<char>();
        editSystemMes().fontTexture = 26;
        ClsMes_SetBuff(EditSystemMes, readBuffer2);
        if (!w.edMessageBuilt)
        {
            ClsMes_construct(name_mes);
            w.edMessageBuilt = 1;
        }
        nameMes().balloon = 0;
        nameMes().fitToText = 1;
        MonsterNameInit(name_mes, readBuffer2, MesWinTexBuff_11);
        editNameMes().fontTexture = 26;
        editNameMes().glyphBuf = MesWinTexBuff_11.as<char>();
        ClsMes_SetBuff(EditNameMes, readBuffer2);
        CDataAlloc2_1_Align64(EdMesBuffer);
        int readBuffer3 = edMesBuffer().base + (edMesBuffer().used << 4);
        copyBlock(text, 0x2693c0 /* "meswin/system14" */, 64, 16);
        int languageCode = w.languageCode;
        if (languageCode > 0)
            sprintf(text, 0x29aa90 /* "meswin/system14_%d" */, languageCode);
        strcat(text, 0x29aa30 /* ".mes" */);
        if (!LoadFile2(text, readBuffer3, fileSize2, 0))
            LoadFile(0x29aab0 /* "meswin/system14e.bin" */, readBuffer3, fileSize2);
        CDataAlloc2_1_Alloc(EdMesBuffer, (fileSize2->size >> 4) + 1);
        ClsMes_SetBuff_system(EditMes1, readBuffer3);
        ClsMes_SetBuff_system(EditEventMes1, readBuffer3);
        ClsMes_SetBuff_system(EditNameMes, readBuffer3);
        ClsMes_SetBuff_system(EditSystemMes, readBuffer3);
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
        CSaveData_GetDngStatus(w.saveDataPtr)->chara = 0;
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
        Pointer<char> editDataDir(frame + 0xd0);
        Pointer<uint32_t> values(frame + 0x110);
        Pointer<FrameAttributes> frameAttributes(frame + 0x120);
        Pointer<FMatrix> matrix(frame + 0x180);
        Pointer<FrameAttributes> frameAttributes2(frame + 0x1c0);
        Pointer<FrameAttributes> frameAttributes3(frame + 0x220);
        Pointer<char> editDataDir2(frame + 0x280);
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
        GetEditDataDir(editDataDir);
        strcat(editDataDir, 0x29afc8 /* "mds.pak" */);
        LoadPackFile(editDataDir, w.edGroundPack, 0);
        wait_now_loading_vsync();
        Pointer<EditMapInfo> editMapList = w.editMapList;
        Pointer<ObjAnimeSeq> objAnimeSeq = AddressOf(editMapList, objAnimes[0]);
        loadGroundDataFrame->effects = int(AddressOf(editMapList, modelEffects[0]).address);
        loadGroundDataFrame->timers = int(AddressOf(editMapList, objTimers[0]).address);
        loadGroundDataFrame->eventPoints = int(AddressOf(editMapList, eventPoints[0]).address);
        CEditGround_Initialize(w.editGround);
        w.editGround->town = w.edNowMap;
        copyBytes(values, 0x269880, 16);
        for (int sky = 0; turn(sky < 4); sky++)
        {
            Element(EdSkyFrames, skies, (SkyFrame_2 + sky).address) = nullptr;
            CFrameAttr_construct(frameAttributes);
            frameAttributes->zWrite = 0;
            Pointer<EditMapInfo> editMapList2 = w.editMapList;
            if (editMapList2->skies[sky].name)
            {
                Element(EdSkyFrames, skies, (SkyFrame_2 + sky).address) = LoadMDSFile2(EdLoadFile(AddressOf(editMapList2, skies[sky])), DataBuffer_2, 0, 0, 0).as<CFrame>();
                CFrame_SetAttr(Element(EdSkyFrames, skies, (SkyFrame_2 + sky).address), frameAttributes, 1, 4096);
                for (int objAnime = 0; turn(objAnime < 8); objAnime++)
                {
                    int objAnimes = w.editMapList->skies[sky].objAnimes[objAnime];
                    if (objAnimes > 0)
                        InitObjAnime(Element(EdSkyFrames, skies, (SkyFrame_2 + sky).address), objAnimeSeq + objAnimes);
                }
            }
            Element(EdSkyFrames, suns, (SunFrame + sky).address) = nullptr;
            Pointer<EditMapInfo> editMapList3 = w.editMapList;
            if (editMapList3->suns[sky].name)
            {
                Element(EdSkyFrames, suns, (SunFrame + sky).address) = LoadMDSFile2(EdLoadFile(AddressOf(editMapList3, suns[sky])), DataBuffer_2, 0, 0, 0).as<CFrame>();
                CFrame_SetAttr(Element(EdSkyFrames, suns, (SunFrame + sky).address), frameAttributes, 1, 4096);
            }
            if (Element(EdSkyFrames, suns, (SunFrame + sky).address))
            {
                sceVu0UnitMatrix(matrix);
                CFrame_SetTransMatrix(Element(EdSkyFrames, suns, (SunFrame + sky).address), matrix);
                CFrame_SetRotation(Element(EdSkyFrames, suns, (SunFrame + sky).address), 0.5f, 0.0f, 0.0f);
                Element(EdSkyFrames, suns, (SunFrame + sky).address) = CFrame_SearchFrame(Element(EdSkyFrames, suns, (SunFrame + sky).address), values[sky]);
            }
        }
        w.edSky5Frame = 0;
        Pointer<EditMapInfo> editMapList2 = w.editMapList;
        Pointer<EditSkyInfo> editSkyInfo = AddressOf(editMapList2, skies[4]);
        if (editMapList2->skies[4].name)
        {
            int edLoadFile = EdLoadFile(editSkyInfo);
            CFrameAttr_construct(frameAttributes2);
            frameAttributes2->zWrite = 0;
            frameAttributes2->ownLight = 1;
            w.edSky5Frame = LoadMDSFile2(edLoadFile, DataBuffer_2, 6, 0, 0).address;
            CFrame_SetAttr(w.edSky5Frame, frameAttributes2, 1, 4608);
        }
        for (int area = 0; turn(area < 4); area++)
        {
            Pointer<EditMapInfo> editMapList3 = w.editMapList;
            w.editGround->areas[area] = nullptr;
            if (editMapList3->areas[area].gridName)
            {
                int edLoadFile = EdLoadFile(AddressOf(editMapList3, areas[area]));
                int n = area * 8288;
                CEditArea_SetMapInfo(w.edAreas + n, w.edNowMap, area);
                CEditArea_SetSize(w.edAreas + n, editMapList3->areas[area].width, editMapList3->areas[area].depth, editMapList3->areas[area].cellW, editMapList3->areas[area].cellD);
                CEditArea_SetOffset(w.edAreas + n, editMapList3->areas[area].x - 0.01f * Float(editMapList3->areas[area].width), editMapList3->areas[area].y, editMapList3->areas[area].z - 0.01f * Float(editMapList3->areas[area].depth));
                Pointer<CFrameVu1> loadMDSFile = LoadMDSFile2(edLoadFile, DataBuffer_2, 6, 0, 0);
                CEditArea_SetGridFrame(w.edAreas + n, loadMDSFile);
                CFrameAttr_construct(frameAttributes3);
                frameAttributes3->renderByte = 1;
                CFrame_SetAttr(CEditArea_GetGridFrame(w.edAreas + n), frameAttributes3, 1, 64);
                w.editGround->areas[area] = Pointer<CEditArea>(w.edAreas + n);
            }
        }
        if (w.mapNo < 6)
        {
            Pointer<CFrameVu1> loadMDSFile = LoadMDSFile2(EdLoadFile(0x29afd0 /* "gedit/e01/mds/e01a03_0.mds" */), DataBuffer_2, 0, 0, 0);
            w.editGround->groundModel0 = loadMDSFile;
            Pointer<CFrameVu1> loadMDSFile2 = LoadMDSFile2(EdLoadFile(0x29aff0 /* "gedit/e01/mds/e01a04_0.mds" */), DataBuffer_2, 0, 0, 0);
            w.editGround->groundModel1 = loadMDSFile2;
            Pointer<CFrameVu1> loadMDSFile3 = LoadMDSFile2(EdLoadFile(0x29b010 /* "gedit/e01/mds/e01a05_0.mds" */), DataBuffer_2, 0, 0, 0);
            w.editGround->groundModel2 = loadMDSFile3;
            w.editGround->groundModelState = 2;
        }
        else
        {
            w.editGround->groundModel0 = nullptr;
            w.editGround->groundModel1 = nullptr;
            w.editGround->groundModel2 = nullptr;
        }
        wait_now_loading_vsync();
        for (int motionPart = 0; turn(motionPart < 4); motionPart++)
        {
            Pointer<EditMapInfo> editMapList3 = w.editMapList;
            Pointer<CCharacter> edVillagers = w.edVillagers;
            edVillagers[motionPart].vtable->initialize(edVillagers + motionPart);
            if (editMapList3->motionParts[motionPart].name)
            {
                int edLoadFile = EdLoadFile(AddressOf(editMapList3, motionParts[motionPart]));
                CCharacter_InitializeTexAnime(w.edVillagers + motionPart, TexAnimeData, 64);
                Pointer<CCharacter> edVillagers2 = w.edVillagers;
                (edVillagers2 + motionPart).as<CNPCharacter>()->vtable->loadPackData2(edVillagers2 + motionPart, edLoadFile, 0x29aa18 /* "info.cfg" */, DataBuffer_2, motionPart + 27, DataBuffer_2, 0);
                Pointer<CCharacter> edVillagers3 = w.edVillagers;
                edVillagers3[motionPart].vtable->setPositionXyz(edVillagers3 + motionPart, editMapList3->motionParts[motionPart].pos[0], editMapList3->motionParts[motionPart].pos[1], editMapList3->motionParts[motionPart].pos[2]);
                Pointer<CCharacter> edVillagers4 = w.edVillagers;
                edVillagers4[motionPart].vtable->setRotationXyz(edVillagers4 + motionPart, editMapList3->motionParts[motionPart].rot[0], editMapList3->motionParts[motionPart].rot[1], editMapList3->motionParts[motionPart].rot[2]);
            }
        }
        w.edPtsBuffer = edNPCBuffer().base + (edNPCBuffer().used << 4);
        GetEditDataDir(editDataDir2);
        strcat(editDataDir2, w.editMapList);
        if (!LoadFile2(editDataDir2, w.edPtsBuffer, fileSize, 0))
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
        w.editGround->riverParts = Pointer<CMapParts>(w.edParts23);
        w.editGround->roadParts = Pointer<int>(w.edParts1);
        w.editGround->partsInfo = g_EditPartsInfo;
        Member(CMapParts, word120, w.edBuildParts.address + 8352) = 490.0f;
        for (int i = 0; turn(i < 64); i++)
            loadGroundDataFrame->loaded[i].name[0] = 0;
        int i = 0;
        int model = 0;
        do
        {
            Pointer<EditMapInfo> editMapList3 = w.editMapList;
            if (!editMapList3->models[model].names[0].first && !editMapList3->models[model].names[1].first && !editMapList3->models[model].names[2].first && !editMapList3->models[model].names[3].first)
                break;
            Pointer<CEditGround> editGround = w.editGround;
            CMapParts_Initialize(AddressOf(editGround, moreParts[model]));
            int pTS = SearchPTS(w.edPtsBuffer, AddressOf(editMapList3, models[model]));
            if (!pTS)
            {
                LoadPTS2(AddressOf(editGround, moreParts[model]), AddressOf(editMapList3, models[model]), objAnimeSeq, loadGroundDataFrame->effects, loadGroundDataFrame->timers, loadGroundDataFrame->eventPoints);
                copyBytes(vector2, 0x2698a0, 16);
                vector2->x = editMapList3->models[model].pos[0];
                vector2->y = editMapList3->models[model].pos[1];
                vector2->z = editMapList3->models[model].pos[2];
                editGround->moreParts[model].vtable->setPositionPtr(AddressOf(editGround, moreParts[model]), vector2);
                editGround->moreParts[model].vtable->setRotationXyz(AddressOf(editGround, moreParts[model]), editMapList3->models[model].rot[0], editMapList3->models[model].rot[1], editMapList3->models[model].rot[2]);
            }
            else
            {
                Pointer<CMapParts> parts2(nullptr);
                for (int i2 = 0; turn(i2 < i); i2++)
                {
                    if (!strcmp(AddressOf(editMapList3, models[model]), AddressOf(loadGroundDataFrame, loaded[i2])))
                    {
                        parts2 = loadGroundDataFrame->loaded[i2].parts;
                        break;
                    }
                }
                LoadPTS3(AddressOf(editGround, moreParts[model]), pTS, AddressOf(editMapList3, models[model]), objAnimeSeq, loadGroundDataFrame->effects, loadGroundDataFrame->timers, loadGroundDataFrame->eventPoints, parts2);
                Pointer<MapPartsInfo> mapPartsInfo = AddressOf(editMapList3, models[model]);
                Pointer<MapPartsInfo> mapPartsInfo2 = AddressOf(editMapList3, models[model]);
                for (;;)
                {
                    int first = mapPartsInfo->names[0].first;
                    if (!first)
                        break;
                    loopTurned();
                    if (int8_t(first) == 47)
                        mapPartsInfo2 = AddressOf(mapPartsInfo, names[0].rest[0]).as<MapPartsInfo>();
                    mapPartsInfo = AddressOf(mapPartsInfo, names[0].rest[0]).as<MapPartsInfo>();
                }
                if (!strcmp(mapPartsInfo2, 0x29b030 /* "e02c13" */))
                {
                    CFrameAttr_construct(frameAttributes4);
                    frameAttributes4->renderByte = 1;
                    Pointer<CFrame> subFrame = editGround->moreParts[model].subFrame;
                    if (subFrame)
                        subFrame = CFrame_SearchFrame(subFrame, 0x29b038 /* "cube1" */);
                    if (subFrame)
                        CFrame_SetAttr(subFrame, frameAttributes4, 1, 64);
                }
                copyBytes(vector, 0x269890, 16);
                vector->x = editMapList3->models[model].pos[0];
                vector->y = editMapList3->models[model].pos[1];
                vector->z = editMapList3->models[model].pos[2];
                editGround->moreParts[model].vtable->setPositionPtr(AddressOf(editGround, moreParts[model]), vector);
                editGround->moreParts[model].vtable->setRotationXyz(AddressOf(editGround, moreParts[model]), editMapList3->models[model].rot[0], editMapList3->models[model].rot[1], editMapList3->models[model].rot[2]);
                if (!parts2)
                {
                    strcpy(AddressOf(loadGroundDataFrame, loaded[i]), AddressOf(editMapList3, models[model]));
                    loadGroundDataFrame->loaded[i].parts = AddressOf(editGround, moreParts[model]);
                    i++;
                }
            }
            int kind = editMapList3->models[model].kind;
            editGround->moreParts[model].index = model;
            editGround->moreParts[model].category = kind;
            model++;
        } while (turn(true));
        for (int water = 0; turn(water < 4); water++)
        {
            Pointer<EditMapInfo> editMapList3 = w.editMapList;
            if (editMapList3->waters[water].sizeX <= 0)
                return;
            Pointer<CEditGround> editGround = w.editGround;
            Pointer<CWater> water2 = AddressOf(editGround, waters[water].water);
            copyBytes(vector3, 0x2698b0, 16);
            vector3->x = editMapList3->waters[water].corner0.x;
            vector3->y = editMapList3->waters[water].corner0.y;
            vector3->z = editMapList3->waters[water].corner0.z;
            copyBytes(vector4, 0x2698c0, 16);
            vector4->x = editMapList3->waters[water].corner1.x;
            vector4->y = editMapList3->waters[water].corner0.y;
            vector4->z = editMapList3->waters[water].corner0.z;
            copyBytes(vector5, 0x2698d0, 16);
            vector5->x = editMapList3->waters[water].corner0.x;
            vector5->y = editMapList3->waters[water].corner0.y;
            vector5->z = editMapList3->waters[water].corner1.z;
            copyBytes(vector6, 0x2698e0, 16);
            vector6->x = editMapList3->waters[water].corner1.x;
            vector6->y = editMapList3->waters[water].corner0.y;
            vector6->z = editMapList3->waters[water].corner1.z;
            editGround->waters[water].on = 1;
            strcpy(AddressOf(editGround, waters[water]), AddressOf(editMapList3, waters[water]));
            editGround->waters[water].partsNo = editMapList3->waters[water].partsNo;
            sceVu0CopyVector(AddressOf(editGround, waters[water].pos), AddressOf(editMapList3, waters[water].pos));
            for (int i2 = 0; turn(i2 < 3); i2++)
                editGround->waters[water].groundWater[i2] = editMapList3->waters[water].groundWater[i2];
            for (int i2 = 0; turn(i2 < 4); i2++)
            {
                int n = i2 << 4;
                sceVu0CopyVector(editGround.address + water * 944 + 0x15040 + n + 80, editMapList3.address + water * 192 + 0x17cd0 + n + 128);
            }
            CWater_SetVertex(water2, vector3, vector4, vector5, vector6);
            CFrame_SetPosition(water2.address + 176, AddressOf(editMapList3, waters[water].pos));
            CWater_SetSize(water2, editMapList3->waters[water].sizeX, editMapList3->waters[water].sizeZ, DataBuffer_2);
            CWater_SetParam(water2, editMapList3->waters[water].params[0], editMapList3->waters[water].params[1], editMapList3->waters[water].params[2], editMapList3->waters[water].params[3]);
            CWater_SetColor(water2, uint8_t(editMapList3->waters[water].color[0]), uint8_t(editMapList3->waters[water].color[1]), uint8_t(editMapList3->waters[water].color[2]), 128);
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
        Pointer<uint8_t> bytes(frame + 0x0);
        World &w = world();
        int pTS, kind;
        Pointer<CFrame> frame2;
        Pointer<EditMapInfo> editMapList = w.editMapList;
        loadObjectPartsFrame->objAnimes = int(AddressOf(editMapList, objAnimes[0]).address);
        loadObjectPartsFrame->partsEffects = int(AddressOf(editMapList, partsEffects[0]).address);
        loadObjectPartsFrame->objTimers = int(AddressOf(editMapList, objTimers[0]).address);
        loadObjectPartsFrame->eventPoints = int(AddressOf(editMapList, eventPoints[0]).address);
        for (int i = 0; turn(i < 7); i++)
        {
            loadObjectPartsFrame->pathPtrs[i] = AddressOf(loadObjectPartsFrame, pathNames[i * 64]);
            *loadObjectPartsFrame->pathPtrs[i] = 0;
        }
        int index = 0;
        int index2 = 0;
        for (int i = 0; turn(i < 64); i++)
            loadObjectPartsFrame->loaded[i].name[0] = 0;
        int i = 0;
        Pointer<CMapParts> mapParts;
        Pointer<PtsInfo> editPartsInfoHeader;
        for (int partsNo = 0; turn(partsNo < 46); partsNo++)
        {
            loadObjectPartsFrame->parentParts = 0;
            loadObjectPartsFrame->hasPts = 0;
            Pointer<EditMapInfo> editMapList2 = w.editMapList;
            Pointer<MapPartsInfo> mapPartsInfo = AddressOf(editMapList2, parts[partsNo]);
            int partsInfo = 0;
            loadObjectPartsFrame->partsNo = partsNo;
            if (partsNo >= 24)
            {
                mapPartsInfo = AddressOf(editMapList2, roads[index2]);
                if (partsNo >= 30)
                    mapPartsInfo = AddressOf(editMapList2, rivers[index]);
                int subKind = mapPartsInfo->subKind;
                if (subKind != 1)
                {
                    if (subKind != 3 && subKind != 2)
                        goto L1;
                    int n = index * 7;
                    mapParts = Pointer<CMapParts>(w.edParts23 + n * 96);
                    loadObjectPartsFrame->index = index;
                    index++;
                }
                else
                {
                    int n = index2 * 7;
                    mapParts = Pointer<CMapParts>(w.edParts1 + n * 96);
                    loadObjectPartsFrame->index = index2;
                    index2++;
                }
            }
            else
            {
                int n = partsNo * 7;
                mapParts = Pointer<CMapParts>(w.edBuildParts.address + n * 96);
                partsInfo = CEditPartsInfo_GetPartsInfo(g_EditPartsInfo, partsNo);
                loadObjectPartsFrame->index = partsNo;
            }
            for (int i2 = 0; turn(i2 < i); i2++)
            {
                loadObjectPartsFrame->entryOffset = i2 * 36;
                if (!strcmp(mapPartsInfo, loadObjectPartsFrame->entryOffset + bytes.address + 768))
                {
                    loadObjectPartsFrame->parentParts = Pointer<LoadObjectPartsFrame>(loadObjectPartsFrame->entryOffset + bytes.address)->loaded[0].parts.address;
                    break;
                }
            }
            pTS = SearchPTS(w.edPtsBuffer, mapPartsInfo);
            if (pTS)
                loadObjectPartsFrame->hasPts = 1;
            CMapParts_Initialize(mapParts);
            if (!partsInfo)
            {
                for (int partsNo2 = 0; turn(partsNo2 < 24); partsNo2++)
                {
                    if (mapPartsInfo->subKind == w.edBuildParts[partsNo2].partsKind)
                    {
                        loadObjectPartsFrame->partsNo = partsNo2;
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
                editPartsInfoHeader = LoadPTS3(mapParts, pTS, mapPartsInfo, loadObjectPartsFrame->objAnimes, loadObjectPartsFrame->partsEffects, loadObjectPartsFrame->objTimers, loadObjectPartsFrame->eventPoints, loadObjectPartsFrame->parentParts);
            else
            {
                if (partsInfo)
                {
                    editPartsInfoHeader = Pointer<PtsInfo>(ePartsInfoBuff().base + (ePartsInfoBuff().used << 4));
                    CDataAlloc2_1_Alloc(EPartsInfoBuff, (EdInitToEPInfo(AddressOf(w.editMapList, partsInfos[partsNo]), editPartsInfoHeader) >> 4) + 1);
                }
                LoadPTS2(mapParts, mapPartsInfo, loadObjectPartsFrame->objAnimes, loadObjectPartsFrame->partsEffects, loadObjectPartsFrame->objTimers, loadObjectPartsFrame->eventPoints);
            }
            if (partsInfo)
                CEditPartsInfo_Initialize2(g_EditPartsInfo, partsNo, editPartsInfoHeader);
            mapParts->partsInfo = Pointer<EditPartRecord>(CEditPartsInfo_GetPartsInfo(g_EditPartsInfo, loadObjectPartsFrame->partsNo));
            frame2 = mapParts->frames[3];
            if (frame2)
                mapParts->lastLodFrame = frame2.address;
            else
            {
                Pointer<CFrame> frame3 = mapParts->frames[2];
                if (frame3)
                    mapParts->lastLodFrame = frame3.address;
                else
                {
                    Pointer<CFrame> frame4 = mapParts->frames[1];
                    if (frame4)
                        mapParts->lastLodFrame = frame4.address;
                    else
                    {
                        Pointer<CFrame> frame5 = mapParts->frames[0];
                        if (frame5)
                            mapParts->lastLodFrame = frame5.address;
                    }
                }
            }
            if (!loadObjectPartsFrame->parentParts)
            {
                strcpy(AddressOf(loadObjectPartsFrame, loaded[i]), mapPartsInfo);
                loadObjectPartsFrame->loaded[i].parts = mapParts;
                i++;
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
            Pointer<EditPartsInfo> partsInfo(CEditPartsInfo_GetPartsInfo(g_EditPartsInfo, nextParts));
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
        memset(GlobalDataBuffer + dataAllocCount().count * 16, 0, (GlobalDataBuffer + (GlobalDataBuffer + (GlobalDataBuffer + (GlobalDataBuffer + (GlobalDataBuffer + (GlobalDataBuffer + (GlobalDataBuffer + (GlobalDataBuffer + (GlobalDataBuffer + 0x1c6480).address).address).address).address).address).address).address).address).address);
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
    DC_FUNCTION(0x181480, "EdLoadMainChara__FPcPcP14CDataAlloc2<1>", void, EdLoadMainChara, (Pointer<char> file, Pointer<char> name, int a2))
    {
        Frame<0xa0> frame;
        Pointer<FrameAttributes> frameAttributes(frame + 0x40);
        World &w = world();
        int alloc = a2;
        if (!alloc)
        {
            alloc = CharaBuffer.address;
            charaBuffer().used = 0;
        }
        LoadFile(file, w.readBuffer, 0);
        CMainChara_Initialize(MainChara);
        for (int i = 0; turn(i < 128); i++)
            CTexAnimeData_Initialize(CharaTexAnimeData + i * 88);
        CCharacter_InitializeTexAnime(MainChara, CharaTexAnimeData, 128);
        CCharacter_LoadPackData23(MainChara, w.readBuffer, name, alloc, 8, alloc, 0);
        CFrameAttr_construct(frameAttributes);
        frameAttributes->scissor = 0;
        frameAttributes->renderByte = 1;
        CFrame_SetAttr(townMainChara().chara.rootFrame, frameAttributes, 1, 4);
        CCharacter_SetPosition3(MainChara, 0.0f, 0.0f, 0.0f);
        w.edChara = MainChara;
    }

    // int EdLoadVillager(unsigned int *, char *, CNPCharacter *, CDataAlloc2<1> *): a villager loaded (its model,
    // motions and script).
    DC_FUNCTION(0x1860c0, "EdLoadVillager__FPUiPcP12CNPCharacterP14CDataAlloc2<1>", void, EdLoadVillager2, (Pointer<int> readBuffer, Pointer<char> a1, Pointer<CNPCharacter> nPCharacter, int a3))
    {
        Frame<0x120> frame;
        Pointer<uint8_t> bytes(frame + 0x60);
        Pointer<char> text(frame + 0x80);
        Pointer<FrameAttributes> frameAttributes(frame + 0xa0);
        Pointer<FVector> vector(frame + 0x100);
        Pointer<FVector> vector2(frame + 0x110);
        int textureGroup = nPCharacter->textureGroup;
        strcpy(bytes, a1);
        nPCharacter->textureGroup = textureGroup;
        strcpy(AddressOf(nPCharacter, name), bytes);
        if (GetPackFile2(readBuffer, 0x29b0b8 /* "info.cfg" */, 0))
            sprintf(text, 0x29b0b8 /* "info.cfg" */);
        else
            sprintf(text, 0x29b078 /* "%s.cfg" */, a1);
        nPCharacter->vtable->loadPackData2(nPCharacter, readBuffer, text, a3, textureGroup, a3, 0);
        if (nPCharacter->rootFrame)
        {
            CFrameAttr_construct(frameAttributes);
            frameAttributes->scissor = 0;
            frameAttributes->renderByte = 1;
            CFrame_SetAttr(nPCharacter->rootFrame, frameAttributes, 1, 4);
        }
        nPCharacter->on = 1;
        nPCharacter->fadeStep = 8;
        if (world().mapNo >= 11)
        {
            nPCharacter->on = 1;
            nPCharacter->homeReady = 1;
            nPCharacter->talkVariants = 0;
            nPCharacter->fade = 128.0f;
            copyBytes(vector, 0x2699d0, 32);
            nPCharacter->vtable->setPositionPtr(nPCharacter, vector);
            nPCharacter->vtable->setRotationPtr(nPCharacter, vector2);
            nPCharacter->motionNo = 0;
            nPCharacter->motionFlags = 0;
            nPCharacter->motionOverride = -1.0f;
        }
        nPCharacter->textureGroup = textureGroup;
    }

    // void EdLoadVillager(char *, CNPCharacter *, CDataAlloc2<1> *): a villager loaded by name.
    DC_FUNCTION(0x186290, "EdLoadVillager__FPcP12CNPCharacterP14CDataAlloc2<1>", void, EdLoadVillager, (Pointer<char> a0, Pointer<CNPCharacter> nPCharacter, int a2))
    {
        Frame<0xc0> frame;
        Pointer<char> text(frame + 0x40);
        Pointer<char> editDataDir(frame + 0x80);
        World &w = world();
        if (!a0 || !*a0)
            return;
        GetEditDataDir(editDataDir);
        sprintf(text, 0x29b0a8 /* "%schara/%s.chr" */, editDataDir, a0);
        if (!LoadFile2(text, w.readBuffer, 0, 0))
            return;
        EdLoadVillager2(w.readBuffer, a0, nPCharacter, a2);
    }

    // void EdInitVilagerPosition(CNPCharacter *, VILLAGER_INFO *, CEditGround *, float (*)[4]): a villager placed on
    // the ground (its position, its angle, its route).
    DC_FUNCTION(0x186510, "EdInitVilagerPosition__FP12CNPCharacterP13VILLAGER_INFOP11CEditGroundPA4_f", void, EdInitVilagerPosition, (Pointer<CNPCharacter> nPCharacter, Pointer<VillagerInfo> villagerInfo, Pointer<CEditGround> editGround, Pointer<FMatrix> matrix))
    {
        Frame<0x210> frame;
        Pointer<EdInitVilagerPositionFrame> edInitVilagerPositionFrame(frame + 0x0);
        Pointer<uint8_t> bytes(frame + 0x0);
        Pointer<FVector> vector(frame + 0xe0);
        Pointer<FVector> vector2(frame + 0xf0);
        Pointer<FVector> local(frame + 0x100);
        Pointer<FMatrix> r2(frame + 0x110);
        Pointer<FVector> r3(frame + 0x1c0);
        Pointer<FVector> r4(frame + 0x1d0);
        Pointer<FVector> vector3(frame + 0x1e0);
        Pointer<FVector> vector4(frame + 0x1f0);
        Pointer<FVector> local2(frame + 0x200);
        if (world().mapNo >= 11)
        {
            RestoreVillagerInfo(villagerInfo);
            for (int i = 0; turn(i < 10); i++)
            {
                int homeReady = 1;
                int number = villagerInfo[i].number;
                if (number >= 0)
                {
                    if (CEditGround_GetPeoplePos(editGround, number, local).address)
                    {
                        vector2->z = 0.0f;
                        vector2->x = 0.0f;
                        vector2->y = edInitVilagerPositionFrame->peoplePos.w;
                        edInitVilagerPositionFrame->peoplePos.w = 1.0f;
                        villagerInfo[i].placed = 1;
                        sceVu0CopyVector(vector, local);
                        sceVu0CopyVector(AddressOf(villagerInfo + i, pos), vector);
                        sceVu0CopyVector(AddressOf(villagerInfo + i, rot), vector2);
                    }
                    else
                        homeReady = 0;
                    CNPCharacter_ClearSeq(nPCharacter + i);
                    nPCharacter[i].talkVariants = 0;
                    nPCharacter[i].talkInfo = villagerInfo[i].number;
                    nPCharacter[i].vtable->setPositionPtr(nPCharacter + i, vector);
                    nPCharacter[i].vtable->setRotationXyz(nPCharacter + i, vector2->x, vector2->y, vector2->z);
                    nPCharacter[i].homeReady = homeReady;
                }
            }
            return;
        }
        int i;
        for (i = 0; turn(villagerInfo[i].name[0]); i++)
        {
        }
        RestoreVillagerInfo(villagerInfo);
        int n = i >> 1;
        edInitVilagerPositionFrame->toPlace = i - n;
        edInitVilagerPositionFrame->seed = rand();
        for (int i2 = 0; turn(i2 < 10); i2++)
            villagerInfo[i2].placed = 0;
        while (turn(villagerInfo[i].name[0]))
            i++;
        int i2 = 0;
        for (int i3 = 0; turn(i3 < 10); i3++)
        {
            if (!villagerInfo[i3].placed && !villagerInfo[i3].walks)
            {
                i2++;
                villagerInfo[i3].placed = 1;
                if (i2 >= n)
                    break;
            }
        }
        while (turn(i2 < n))
        {
            int randomVillager = GetRandomVillager(villagerInfo);
            villagerInfo[randomVillager].placed = 1;
            villagerInfo[randomVillager].walks = 0;
            i2++;
        }
        for (int toPlace = 0; turn(toPlace < edInitVilagerPositionFrame->toPlace); toPlace++)
        {
            int randomMoveVillager = GetRandomMoveVillager(villagerInfo);
            if (randomMoveVillager < 0)
                break;
            edInitVilagerPositionFrame->placedFlag = int(AddressOf(villagerInfo + randomMoveVillager, placed).address);
            villagerInfo[randomMoveVillager].placed = 1;
            edInitVilagerPositionFrame->walksFlag = int(AddressOf(villagerInfo + randomMoveVillager, walks).address);
            villagerInfo[randomMoveVillager].walks = 1;
            int r = 0;
            if (matrix)
            {
                r = 1;
                sceVu0CopyVector(AddressOf(r2, m00), matrix);
            }
            for (int i3 = 0; turn(i3 < 10); i3++)
            {
                if (Member(VillagerInfo, walks, edInitVilagerPositionFrame->walksFlag))
                {
                    int n2 = r;
                    r++;
                    sceVu0CopyVector((n2 << 4) + bytes.address + 272, AddressOf(villagerInfo + i3, pos));
                }
            }
            for (int i3 = 0; turn(i3 < r); i3++)
                *Pointer<uint32_t>(i3 * 16 + bytes.address + 284) = 0x43480000;
            edInitVilagerPositionFrame->partPos.w = -1.0f;
            int partsObject = CEditGround_GetPartsObject(editGround, villagerInfo[randomMoveVillager].partsNo);
            if (partsObject)
            {
                sceVu0CopyVector(r4, partsObject + 16);
                edInitVilagerPositionFrame->partPos.w = 200.0f;
            }
            do
            {
                if (CEditGround_GetRandomPlanePos(editGround, r3, r2, r, r4))
                {
                    sceVu0CopyVector(AddressOf(villagerInfo + randomMoveVillager, pos), r3);
                    break;
                }
                Float w = edInitVilagerPositionFrame->partPos.w;
                if (w > 500.0f)
                {
                    edInitVilagerPositionFrame->partPos.w = -1.0f;
                    if (CEditGround_GetRandomPlanePos(editGround, r3, r2, r, r4))
                    {
                        sceVu0CopyVector(AddressOf(villagerInfo + randomMoveVillager, pos), r3);
                        break;
                    }
                    Member(VillagerInfo, placed, edInitVilagerPositionFrame->placedFlag) = 0;
                    break;
                }
                edInitVilagerPositionFrame->partPos.w = w + 100.0f;
            } while (turn(true));
        }
        int randomVillager = GetRandomVillager(villagerInfo);
        while (turn(randomVillager >= 0))
        {
            villagerInfo[randomVillager].placed = 1;
            villagerInfo[randomVillager].walks = 0;
            randomVillager = GetRandomVillager(villagerInfo);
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
            if (villagerInfo[i3].placed)
            {
                sceVu0CopyVector(vector3, AddressOf(villagerInfo + i3, pos));
                sceVu0CopyVector(vector4, AddressOf(villagerInfo + i3, rot));
                int homeReady = 0;
                int partsNo = villagerInfo[i3].partsNo;
                if (partsNo < 0)
                {
                    nPCharacter[i3].partsNo = partsNo;
                    homeReady = 1;
                }
                else
                {
                    nPCharacter[i3].partsNo = partsNo;
                    if (CEditGround_GetPartsObject(editGround, villagerInfo[i3].partsNo))
                    {
                        Pointer<EditPartRecord> partsInfo(CEditPartsInfo_GetPartsInfo(g_EditPartsInfo, villagerInfo[i3].partsNo));
                        if (partsInfo->inUse > 0 && partsInfo->pieces[villagerInfo[i3].partsEntry].got)
                            homeReady = 1;
                        if (CEditPartsInfo_CheckComplete(g_EditPartsInfo, villagerInfo[i3].partsNo) && !CEditPartsInfo_GetCompEvent(g_EditPartsInfo, villagerInfo[i3].partsNo) && villagerInfo[i3].waitCompEvent)
                            homeReady = 0;
                    }
                }
                if (!villagerInfo[i3].walks)
                {
                    if (CEditGround_GetPeoplePos(editGround, villagerInfo[i3].number, local2).address)
                    {
                        vector4->z = 0.0f;
                        vector4->x = 0.0f;
                        vector4->y = local2->w;
                        local2->w = 1.0f;
                        sceVu0CopyVector(vector3, local2);
                        sceVu0CopyVector(AddressOf(villagerInfo + i3, pos), vector3);
                        sceVu0CopyVector(AddressOf(villagerInfo + i3, rot), vector4);
                    }
                    else
                        homeReady = 0;
                }
                CNPCharacter_ClearSeq(nPCharacter + i3);
                nPCharacter[i3].talkVariants = villagerInfo[i3].walks;
                nPCharacter[i3].talkInfo = villagerInfo[i3].number;
                nPCharacter[i3].vtable->setPositionPtr(nPCharacter + i3, vector3);
                nPCharacter[i3].vtable->setRotationXyz(nPCharacter + i3, vector4->x, vector4->y, vector4->z);
                nPCharacter[i3].homeReady = homeReady;
                nPCharacter[i3].motionNo = 0;
                nPCharacter[i3].motionFlags = 0;
                nPCharacter[i3].motionOverride = -1.0f;
            }
            i3++;
        }
    }

    // void SetPacketReadBuffer(int, int): the read buffer and the packet buffers set up.
    DC_FUNCTION(0x125ae0, "SetPacketReadBuffer__Fii", void, SetPacketReadBuffer, (int a0, int size))
    {
        World &w = world();
        w.readBuffer = CDataAlloc_1_1690000_Alloc64(GlobalDataBuffer, size);
        packetWorkBuffer().base = 0;
        packetWorkBuffer().size = 2048;
        w.workBuffer = workbuffer;
        w.workBuffer->used = 0;
        printf(0x298d88 /* "%d/%d\n" */, dataAllocCount().count, 1690000);
    }

    // void EdInitVilager(VILLAGER_INFO *, CEditGround *, ...): the town's villagers loaded and placed.
    DC_FUNCTION(0x185f40, "EdInitVilager__FP13VILLAGER_INFOP11CEditGroundP1", void, EdInitVilager, (Pointer<VillagerInfo> villagerInfo, Pointer<CEditGround> editGround, int edVillagerPick))
    {
        Frame<0x140> frame;
        Pointer<uint32_t> values(frame + 0x80);
        Pointer<char> path(frame + 0xb0);
        Pointer<char> editDataDir(frame + 0xf0);
        Pointer<FileSize> fileSize(frame + 0x13c);
        int dest = world().readBuffer;
        if (edVillagerPick)
            dest = edVillagerPick;
        for (int i = 0; turn(i < 10); i++)
        {
            values[i] = int((villagerInfo + i).address);
            villagerInfo[i].placed = 0;
            Pointer<CNPCharacter> nPCharacter = EdVillager + i;
            CNPCharacter_Initialize(nPCharacter);
            EdVillager[i].textureGroup = i + 54;
            int n = values[i];
            strcpy(AddressOf(nPCharacter, name), n);
            GetEditDataDir(editDataDir);
            sprintf(path, 0x29b0a8 /* "%schara/%s.chr" */, editDataDir, n);
            if (edVillagerPick)
            {
                LoadFileBG(path, dest, fileSize);
                dest += ((((fileSize->size >> 6) + 1) << 6) >> 4) << 4;
            }
            else
                EdLoadVillager(n, nPCharacter, EdVillagerBuffer);
        }
    }

    // EdVillagerAppearMove(int, int, int): a leaf (no calls).
    DC_FUNCTION(0x185720, "EdVillagerAppearMove__Fiii", void, EdVillagerAppearMove, (int a0, int moveTo, int priority))
    {
        if (a0 < 0)
            return;
        if (a0 >= 16)
            return;
        if (priority < appear[a0].priority)
            return;
        appear[a0].moveTo = moveTo;
    }

    // RestoreVillagerInfo(VILLAGER_INFO *): a leaf (no calls).
    DC_FUNCTION(0x185780, "RestoreVillagerInfo__FP13VILLAGER_INFO", void, RestoreVillagerInfo, (Pointer<VillagerInfo> villagerInfo))
    {
        for (int i = 0; turn(i < 10); i++)
        {
            int n = i * 144;
            copyBlock(villagerInfo.address + n, restore_info + n, 144, 16);
        }
    }

    // EdSelectVillager(VILLAGER_INFO *, float, EDIT_MAP_INFO *): it calls EdInitVillagerTable, EdGetTime.
    DC_FUNCTION(0x1857e0, "EdSelectVillager__FP13VILLAGER_INFOfP13EDIT_MAP_INFO", void, EdSelectVillager, (Pointer<VillagerInfo> villagerInfo, Float now, Pointer<EditMapInfo> editMapInfo))
    {
        EdInitVillagerTable(now, editMapInfo);
        EdGetTime(now);
        for (int i = 0; turn(i < 10); i++)
            select_table[i] = -1;
        int i = 0;
        for (int chosen = 0; turn(chosen < 16 && i < 6); chosen++)
        {
            int state = appear[chosen].state;
            if (state == 4 || state == 2)
            {
                select_table[i] = chosen;
                i++;
            }
        }
        for (int i2 = 0; turn(i2 < 10 && i < 6); i2++)
        {
            int table = appear_table[i2];
            if (table < 0)
                break;
            int state = appear[table].state;
            if (state != 3 && state != 1)
            {
                int i3 = 0;
                for (;;)
                {
                    if (i3 >= i)
                    {
                        select_table[i] = table;
                        i++;
                        break;
                    }
                    loopTurned();
                    if (select_table[i3] == table)
                        break;
                    i3++;
                }
            }
        }
        int i2;
        for (i2 = 0; turn(i2 < 10); i2++)
        {
            int chosen = select_table[i2];
            if (chosen < 0)
                villagerInfo->name[i2 * 144] = 0;
            else
            {
                Pointer<VillagerInfo> villagerInfo2 = villagerInfo + i2;
                copyBlock(villagerInfo2, AddressOf(editMapInfo, villagers[chosen]), 144, 16);
                int chosen2 = select_table[i2];
                if (appear[chosen2].state)
                {
                    int moveTo = appear[chosen2].moveTo;
                    if (moveTo >= 0)
                        villagerInfo[i2].walks = moveTo;
                }
                int i3 = (restore_info + i2 * 144).address;
                int i4 = 9;
                do
                {
                    Quad quad = *villagerInfo2.as<Quad>();
                    villagerInfo2 = AddressOf(villagerInfo2, name[16]).as<VillagerInfo>();
                    i4--;
                    *Pointer<Quad>(i3) = quad;
                    i3 += 16;
                } while (turn(i4 > 0));
            }
        }
        if (i2 >= 9)
            return;
        villagerInfo->name[i2 * 144] = 0;
    }

    // EdCheckVillagerIn(int, VILLAGER_INFO *): it calls CEditPartsInfo::GetPartsInfo.
    DC_FUNCTION(0x185af0, "EdCheckVillagerIn__FiP13VILLAGER_INFO", int, EdCheckVillagerIn, (int chosen, Pointer<VillagerInfo> villagerInfo))
    {
        if (chosen < 0 || chosen >= 16)
            return 0;
        switch (int(appear[chosen].state))
        {
        case 0:
            for (int i = 0; turn(i < 10); i++)
            {
                if (chosen == select_table[i])
                    return 0;
            }
            [[fallthrough]];
        case 1:
        {
            int partsNo = villagerInfo->partsNo;
            if (partsNo < 0)
                return 1;
            int partsInfo = CEditPartsInfo_GetPartsInfo(g_EditPartsInfo, partsNo);
            if (!partsInfo)
                return 0;
            int partsEntry = villagerInfo->partsEntry;
            if (partsEntry < 0)
                return 0;
            if (!Member(EditPartPiece, got, uint32_t(partsEntry * 32 + partsInfo + 44)))
                return 0;
            return 1;
        }
        default:
            return 0;
        }
    }

    // EdCheckVillager(int, VILLAGER_INFO *, CEditGround *): it calls CEditPartsInfo::GetPartsInfo,
    // CEditGround::GetPartsObject.
    DC_FUNCTION(0x185c50, "EdCheckVillager__FiP13VILLAGER_INFOP11CEditGround", int, EdCheckVillager, (int a0, Pointer<VillagerInfo> villagerInfo, Pointer<CEditGround> editGround))
    {
        if (a0 < 0 || a0 >= 16)
            return 0;
        if (!editGround)
            return 0;
        int partsNo = villagerInfo->partsNo;
        if (partsNo < 0)
            return 1;
        int partsInfo = CEditPartsInfo_GetPartsInfo(g_EditPartsInfo, partsNo);
        if (!partsInfo)
            return 0;
        if (!CEditGround_GetPartsObject(editGround, villagerInfo->partsNo))
            return 0;
        int partsEntry = villagerInfo->partsEntry;
        if (partsEntry < 0)
            return 0;
        if (!Member(EditPartPiece, got, uint32_t(partsEntry * 32 + partsInfo + 44)))
            return 0;
        return 1;
    }

    // GetRandomVillager(VILLAGER_INFO *): it calls rand.
    DC_FUNCTION(0x185d50, "GetRandomVillager__FP13VILLAGER_INFO", int, GetRandomVillager, (Pointer<VillagerInfo> villagerInfo))
    {
        Frame<0x50> frame;
        Pointer<GetRandomVillagerFrame> getRandomVillagerFrame(frame + 0x0);
        copyBlock(AddressOf(getRandomVillagerFrame, candidates[0]), 0x269970, 40, 16);
        int candidate = 0;
        for (int candidates = 0; turn(candidates < 10); candidates++)
        {
            if (!villagerInfo[candidates].placed && villagerInfo->name[candidates * 144])
            {
                getRandomVillagerFrame->candidates[candidate] = candidates;
                candidate++;
            }
        }
        if (candidate <= 0)
            return -1;
        int n = rand();
        return getRandomVillagerFrame->candidates[n % candidate];
    }

    // GetRandomMoveVillager(VILLAGER_INFO *): it calls rand.
    DC_FUNCTION(0x185e40, "GetRandomMoveVillager__FP13VILLAGER_INFO", int, GetRandomMoveVillager, (Pointer<VillagerInfo> villagerInfo))
    {
        Frame<0x50> frame;
        Pointer<GetRandomMoveVillagerFrame> getRandomMoveVillagerFrame(frame + 0x0);
        copyBlock(AddressOf(getRandomMoveVillagerFrame, candidates[0]), 0x2699a0, 40, 16);
        int candidate = 0;
        for (int candidates = 0; turn(candidates < 10); candidates++)
        {
            if (!villagerInfo[candidates].placed && villagerInfo->name[candidates * 144] && villagerInfo[candidates].walks)
            {
                getRandomMoveVillagerFrame->candidates[candidate] = candidates;
                candidate++;
            }
        }
        if (candidate <= 0)
            return -1;
        int n = rand();
        return getRandomMoveVillagerFrame->candidates[n % candidate];
    }

    // EdInitVillagerOnOff(CNPCharacter *, VILLAGER_INFO *, CEditGround *): it calls CEditGround::GetPartsObject,
    // CEditPartsInfo::GetPartsInfo, CEditPartsInfo::CheckComplete, CEditPartsInfo::GetCompEvent.
    DC_FUNCTION(0x186360, "EdInitVillagerOnOff__FP12CNPCharacterP13VILLAGER_INFOP11CEditGround", void, EdInitVillagerOnOff, (Pointer<CNPCharacter> nPCharacter, Pointer<VillagerInfo> villagerInfo, Pointer<CEditGround> editGround))
    {
        for (int i = 0; turn(i < 10); i++)
        {
            if (villagerInfo[i].placed)
            {
                int homeReady = 0;
                int partsNo = villagerInfo[i].partsNo;
                if (partsNo >= 0 && nPCharacter[i].talkInfo >= 0)
                {
                    nPCharacter[i].partsNo = partsNo;
                    if (CEditGround_GetPartsObject(editGround, villagerInfo[i].partsNo))
                    {
                        Pointer<EditPartRecord> partsInfo(CEditPartsInfo_GetPartsInfo(g_EditPartsInfo, villagerInfo[i].partsNo));
                        if (partsInfo->inUse > 0 && partsInfo->pieces[villagerInfo[i].partsEntry].got)
                            homeReady = 1;
                        if (CEditPartsInfo_CheckComplete(g_EditPartsInfo, villagerInfo[i].partsNo) && !CEditPartsInfo_GetCompEvent(g_EditPartsInfo, villagerInfo[i].partsNo) && villagerInfo[i].waitCompEvent)
                            homeReady = 0;
                    }
                }
                else
                {
                    nPCharacter[i].partsNo = partsNo;
                    homeReady = 1;
                }
                nPCharacter[i].homeReady = homeReady;
            }
        }
    }

    // CCollisionMDT::Initialize(): a leaf (no calls).
    DC_FUNCTION(0x125970, "Initialize__13CCollisionMDTFv", void, CCollisionMDT_Initialize, (Pointer<CCollisionMDT> self))
    {
        self->mdtData = nullptr;
        self->polyList = nullptr;
        self->polyCount = 0;
    }

    // htoi(char *): a leaf (no calls).
    DC_FUNCTION(0x125e20, "htoi__FPc", int, htoi, (Pointer<char> a0))
    {
        int i = a0.address;
        int i2 = 0;
        int i3 = 0;
        for (;;)
        {
            Pointer<uint8_t> bytes(i);
            i++;
            if (!*bytes)
                break;
            loopTurned();
            i2++;
        }
        int n = 1;
        for (int i4 = 0; turn(i4 < i2); i4++)
        {
            int n2 = uint8_t(a0[i2 - i4 - 1]);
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
    DC_FUNCTION(0x125ef0, "SetFrameAttr__FP6CFramei", void, SetFrameAttr, (Pointer<CFrame> frame2, int a1))
    {
        Frame<0x40> frame;
        Pointer<SetFrameAttrFrame> setFrameAttrFrame(frame + 0x0);
        int flag = 1;
        frame2->attr.scissor = 1;
        frame2->attr.attrFloat = 150.0f;
        int n = int(AddressOf(frame2, name).address);
        if (!frame2->name)
            flag = 0;
        Pointer<uint8_t> bytes(n + 1);
        do
        {
            int n2 = int8_t(*bytes);
            if (!n2)
            {
                flag = 0;
                break;
            }
            if (n2 == 95 && int8_t(bytes[-1]) == 95)
                break;
            bytes++;
        } while (turn(true));
        while (turn(flag))
        {
            int n2 = int8_t(*bytes);
            if (!n2)
                break;
            switch (n2)
            {
            case 65:
            case 97:
            {
                setFrameAttrFrame->code[0] = bytes[1];
                bytes += 2;
                setFrameAttrFrame->code[1] = *bytes;
                setFrameAttrFrame->code[2] = 0;
                int code = setFrameAttrFrame->code[0];
                if (code >= 97 && code < 123)
                    setFrameAttrFrame->code[0] = code - 32;
                int code2 = setFrameAttrFrame->code[1];
                if (code2 >= 97 && code2 < 123)
                    setFrameAttrFrame->code[1] = code2 - 32;
                int code3 = setFrameAttrFrame->code[0];
                if (code3 == 80 && setFrameAttrFrame->code[1] == 80)
                    frame2->attr.blend = 1;
                else if (code3 == 78 && setFrameAttrFrame->code[1] == 78)
                    frame2->attr.blend = -1;
                else
                    frame2->attr.alphaRef = htoi(AddressOf(setFrameAttrFrame, code[0]));
                break;
            }
            case 66:
            case 98:
            {
                bytes++;
                int n3 = int8_t(*bytes);
                if (!n3)
                    bytes--;
                else
                {
                    if (n3 == 89 || n3 == 121)
                        frame2->attr.billboard = 2;
                    int n4 = int8_t(*bytes);
                    if (n4 == 65 || n4 == 97)
                        frame2->attr.billboard = 3;
                }
                break;
            }
            case 67:
            case 99:
                frame2->attr.ownLight = 1;
                frame2->attr.ambientR = 128.0f;
                frame2->attr.ambientG = 128.0f;
                frame2->attr.ambientB = 128.0f;
                frame2->attr.ambientA = 128.0f;
                break;
            case 70:
            case 102:
                frame2->attr.renderByte = 0;
                break;
            case 77:
            case 109:
                frame2->attr.renderAttr = 1;
                break;
            case 78:
            case 110:
                frame2->attr.scissor = 0;
                break;
            case 79:
            case 111:
                frame2->attr.zAlways = 1;
                break;
            case 83:
            case 115:
                frame2->attr.renderBit = 1;
                break;
            case 84:
            case 116:
                frame2->attr.lightsToAmbient = 1;
                break;
            case 86:
            case 118:
                frame2->attr.drawFlags = 2;
                frame2->collisionFlags = Pointer<CFrame>(2);
                break;
            case 90:
            case 122:
                frame2->attr.zWrite = 0;
                break;
            }
            bytes++;
        }
        if (!a1)
            return;
        for (Pointer<CFrame> child = frame2->child; turn(child); child = child->brother)
            SetFrameAttr(child, a1);
    }

    // SetDataBuffer(CDataAlloc2<1> *, int): it calls CDataAlloc_1_1690000_::Alloc64.
    DC_FUNCTION(0x125a90, "SetDataBuffer__FP14CDataAlloc2<1>i", int, SetDataBuffer, (Pointer<CDataAlloc2> dataAlloc2, int size))
    {
        int n1_1690000_Alloc = CDataAlloc_1_1690000_Alloc64(GlobalDataBuffer, size);
        dataAlloc2->base = n1_1690000_Alloc;
        dataAlloc2->size = size;
        dataAlloc2->used = 0;
        return n1_1690000_Alloc;
    }
}
