// The town editor's start (EditInit): its words left guest RAM for the native world (world.h: edStarted, edReady,
// edEffectBuffer, edEventFlag4, edIbox1Model, edClearedWord, edMessageBuilt, edInitOnce, debugMenuPickedAlt).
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
        uint64_t sb(uint8_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(v))); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
    }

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
        World &w = world();
        w.oldGameMode = -1;
        w.editNowTime = 0;
        CSaveData_VisitMap(w.saveDataPtr, w.mapNo, 1);
        PlayTimeCountFlag(1);
        MGFlipWaitVSync(0);
        EdSetKeyMode(65535);
        CGamePad_MenuModeOff(0x1cbc540);
        CGamePad_AutoRepeatOff(0x1cbc540);
        int mapNo = w.mapNo;
        w.edNowMap = mapNo;
        w.edMapNoFlag = 0;
        if (mapNo < 9)
            sprintf(int(0x1d1b4e0), int(0x29a948), int(mapNo + 1));
        int mapNo2 = w.mapNo;
        if (mapNo2 >= 11)
        {
            int n = mapNo2 - 10;
            if (n < 10)
                sprintf(int(0x1d1b4e0), int(0x29a950), n);
            else
                sprintf(int(0x1d1b4e0), int(0x29a958), n);
        }
        if (w.edNowMap == 99)
        {
            strcpy(0x1d1b3e0, 0x29a960);
            w.edMapNoFlag = 1;
        }
        else
        {
            strcpy(0x1d1b3e0, 0x29a968);
            strcat(0x1d1b3e0, 0x1d1b4e0);
            strcat(0x1d1b3e0, 0x29a970);
        }
        w.edClearedWord[0] = 0;
        w.edClearedWord[1] = 0;
        InitializeDataBuffer();
        SetDataBuffer(0x2ab010, 100);
        SetDataBuffer(0x1d3a080, 40000);
        SetDataBuffer(0x1d1b3a0, 16000);
        SetDataBuffer(0x1d331b0, 8000);
        SetDataBuffer(0x1d3a060, 115000);
        SetDataBuffer(0x2ab030, 10);
        SetDataBuffer(0x2ab020, 7900);
        SetDataBuffer(0x1d1b390, 13000);
        SetDataBuffer(0x1d3a050, 1216000);
        edNPCBuffer().base = dataBuffer().base + (dataBuffer().used << 4) + 0xcf8500;
        edNPCBuffer().size = 326000;
        edNPCBuffer().used = 0;
        SetPacketReadBuffer(30000, 140000);
        ePartsInfoBuff().used = 0;
        w.edAreas = game_construct_new_array(operator_new_array(33168, CDataAlloc2_1_Alloc(0x1d3a080, 2076)), 0x170220, 0, 8288, 4);
        int operator_new2 = operator_new(0x20960, CDataAlloc2_1_Alloc(0x1d3a080, 8343));
        if (operator_new2)
            operator_new2 = CEditGround_construct(operator_new2);
        w.editGround = operator_new2;
        w.edBuildParts = game_construct_new_array(operator_new_array(16144, CDataAlloc2_1_Alloc(0x1d3a080, 1009)), 0x19a960, 0, 672, 24);
        w.edVillagers = game_construct_new_array(operator_new_array(18128, CDataAlloc2_1_Alloc(0x1d3a080, 1136)), 0x143530, 0, 4528, 4);
        w.edParts23 = game_construct_new_array(operator_new_array(10768, CDataAlloc2_1_Alloc(0x1d3a080, 688)), 0x19a960, 0, 672, 16);
        w.edParts1 = game_construct_new_array(operator_new_array(4048, CDataAlloc2_1_Alloc(0x1d3a080, 258)), 0x19a960, 0, 672, 6);
        MGSetRenderInfo(800.0f, 10.0f, Float(65535));
        GetEditDataDir(frame + 0x40);
        strcat(frame + 0x40, 0x29a978);
        w.editMapList = CDataAlloc2_1_Alloc(0x1d3a080, 11303);
        w.interiorInfo = CDataAlloc2_1_Alloc(0x1d3a080, 1101);
        if (!w.edMapNoFlag)
            LoadEditMapData(w.editMapList, frame + 0x40, w.mapNo);
        else
        {
            LoadEditMapData(w.editMapList, 0x29a990, w.mapNo);
            LoadFile(0x29a9b0, w.readBuffer, frame + 0x298);
            int readBuffer = w.readBuffer;
            int i = 0;
            int size = Pointer<FileSize>(frame + 0x298)->size;
            int i2 = 0;
            int i3 = 0;
            for (;;)
            {
                int n2 = *Pointer<uint8_t>(readBuffer + i);
                i++;
                int n3 = 1;
                if (size < i)
                    n3 = 0;
                if (!n3)
                    break;
                loopTurned();
                if (n2 >= 97 && n2 < 123)
                {
                    *Pointer<uint8_t>(*Pointer<uint32_t>(*Pointer<uint32_t>(0x2a28d0) + (i3 << 2)) + i2) = n2;
                    i2++;
                }
                else if (n2 >= 48 && n2 < 58)
                {
                    *Pointer<uint8_t>(*Pointer<uint32_t>(*Pointer<uint32_t>(0x2a28d0) + (i3 << 2)) + i2) = n2;
                    i2++;
                }
                else if (n2 != 47 && n2 != 95)
                {
                    if (i2 >= 2)
                    {
                        *Pointer<uint8_t>(*Pointer<uint32_t>(*Pointer<uint32_t>(0x2a28d0) + (i3 << 2)) + i2) = 0;
                        i2 = 0;
                        i3++;
                    }
                    if (i3 >= 63)
                        break;
                }
                else
                {
                    *Pointer<uint8_t>(*Pointer<uint32_t>(*Pointer<uint32_t>(0x2a28d0) + (i3 << 2)) + i2) = n2;
                    i2++;
                }
            }
            *Pointer<uint8_t>(*Pointer<uint32_t>(*Pointer<uint32_t>(0x2a28d0) + (i3 << 2))) = 0;
        }
        SndSetReadBuffer(w.readBuffer);
        if (int(w.startEventNo) < 0)
        {
            int bgmNo = Pointer<EditMapInfo>(w.editMapList)->bgmNo;
            if (bgmNo >= 0)
            {
                if (w.mainModeRunning == 5)
                    SndBgmLoad(0);
                else
                    SndBgmLoad(bgmNo);
                if (!Pointer<EditMapInfo>(w.editMapList)->timeStop)
                    EdSetBgmVol(CSaveData_GetNowTime(w.saveDataPtr));
                else
                    SndBgmPlay(0);
                SndStep();
            }
        }
        int soundSet = Pointer<EditMapInfo>(w.editMapList)->soundSet;
        if (soundSet >= 0)
            SndSoundLoad(soundSet);
        else if (SndGetNowSetNo() < 0)
            SndSoundLoad(0);
        EdInitSoundSrc();
        edEventInfo().word04 = 0;
        edEventInfo().player = w.edChara;
        edEventInfo().playerTexAnime = 0x1d37450;
        edEventInfo().playerTexAnimeCount = 128;
        edEventInfo().villagers = 0x1d25b90;
        edEventInfo().villagerCount = 10;
        edEventInfo().mesWin[0] = 0x1d1b550;
        edEventInfo().villagerInfo = w.editMapList + 0x18400;
        int editGround = w.editGround;
        edEventInfo().ground = editGround;
        edEventInfo().fixPartsCount = 64;
        edEventInfo().fixParts = editGround + 0x15f40;
        edEventInfo().editPartsCount = 24;
        edEventInfo().editParts = w.edBuildParts;
        edEventInfo().playerExtTex = 8;
        edEventInfo().charaBlockBase = 54;
        edEventInfo().mesWin[0] = 0x1d1b550;
        edEventInfo().mesWin[1] = 0x1d1e4d0;
        edEventInfo().mesWin[4] = 0x1d22c10;
        EdInitEventParam();
        w.edEventData = 0;
        w.simpleEvent = 0;
        LoadScript();
        int i4 = w.editMapList + 2224;
        int i5 = 0x1d33190;
        int i6 = 5;
        do
        {
            int n4 = *Pointer<uint32_t>(i4);
            i4 += 4;
            i6--;
            *Pointer<uint32_t>(i5) = n4;
            i5 += 4;
        } while (turn(i6 > 0));
        CCameraFollow_SetFollow(0x1d34540, 0.0f, 0.0f, 0.0f);
        CCameraFollow_Step(0x1d34540, 10);
        CCamera_SetSpeed(0x1d34540, 7.0f);
        CCameraFollow_SetFollow(0x1d34840, 0.0f, 0.0f, 0.0f);
        CCamera_SetSpeed(0x1d34840, 8.0f);
        editCamera().word2B4 = 0x3f800000;
        CCameraFollow_Step(0x1d34840, 10);
        CCameraFollow_SetHeight(0x1d34540, -10.0f);
        CCameraFollow_FollowOff(0x1d34540);
        LoadTexture();
        if (!w.edMapNoFlag)
            LoadGroundData();
        EdSetDOF(w.editMapList + 0x183d0);
        w.edStarted = 1;
        w.talkCamera = 0x1d34540;
        w.editMenuStatus.mode = -1;
        w.editMenuStatus.part = -1;
        debugFont().texName = 0x29a9d0;
        debugFont().x = 16;
        debugFont().y = 16;
        debugFont().boxW = 280;
        debugFont().boxH = 224;
        debugFont().texAlpha = 64;
        EdDSetFont(0x1d32f70);
        if (!w.edMapNoFlag)
        {
            if (w.mainModeRunning == 7 && !w.debugMenuPickedAlt)
            {
                GetEditDataDir(frame + 0xc0);
                strcat(frame + 0xc0, 0x29a9e0);
                int loadFile2 = LoadFile2(frame + 0xc0, w.readBuffer, 0, 0);
                for (int i7 = 0; turn(i7 < 22); i7++)
                {
                    Member(EditPartRecord, inUse, uint32_t(i7 * 232 + 0x1d19c5c)) = 1;
                    int partsInfo = CEditPartsInfo_GetPartsInfo(0x1d19bf0, i7);
                    for (int i8 = 0; turn(i8 < 6); i8++)
                        Member(EditPartPiece, got, uint32_t((i8 << 5) + partsInfo + 44)) = 1;
                }
                for (int i9 = 0; turn(i9 < 36); i9++)
                    *Pointer<uint32_t>((i9 << 3) + 0x1d1b224) = i9 % 15 + 1;
                int i10 = 0x269350;
                int i11 = frame + 0x140;
                int i12 = 5;
                do
                {
                    Quad quad = *Pointer<Quad>(i10);
                    i10 += 16;
                    i12--;
                    *Pointer<Quad>(i11) = quad;
                    i11 += 16;
                } while (turn(i12 > 0));
                int elemData = CSaveData_GetElemData(w.saveDataPtr, 0);
                if (loadFile2)
                    CEditGround_Load(w.editGround, w.readBuffer);
                CEditGround_MakePartsBox(w.editGround);
                for (int i13 = 0; turn(i13 < 128); i13++)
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
        int i14 = dataBuffer().base + (used << 4);
        int n5 = dataBuffer().size - used;
        if (n5 < 326000)
            printf(int(0x29a9f0));
        int i15 = i14 & 63;
        if (i14 < 0 && i15)
            i15 -= 64;
        if (i15)
            i14 += ((64 - i15) >> 4) << 4;
        edNPCBuffer().base = i14;
        int n6 = n5 - 4;
        edNPCBuffer().size = n6;
        edNPCBuffer().used = 0;
        edVillagerBuffer().base = i14;
        edVillagerBuffer().size = n6;
        edVillagerBuffer().used = 0;
        w.edVillagerPick = edNPCBuffer().base + (edNPCBuffer().used << 4) + ((n5 >> 1) << 4);
        int edVillagerPick = w.edVillagerPick;
        int i16 = edVillagerPick & 63;
        if (edVillagerPick < 0 && i16)
            i16 -= 64;
        if (i16)
            w.edVillagerPick += ((64 - i16) >> 4) << 4;
        EdCreateVillagerTable(w.editMapList);
        EdInitVillagerControl();
        EdInitVillagerTable(asFloat(w.editNowTime), w.editMapList);
        EdLoadMainChara(0x29aa08, 0x29aa18, 0x1d3a060);
        *Pointer<Quad>(frame + 0x190) = *Pointer<Quad>(0x2693a0);
        *Pointer<Quad>(frame + 0x1a0) = *Pointer<Quad>(0x2693b0);
        w.gameMode = 1;
        EdGetFadeColor(frame + 0x1b0);
        Float f = Float(fptosi(asFloat(Pointer<FVector>(frame + 0x1b0)->x)));
        Float f2 = Float(fptosi(asFloat(Member(FVector, y, frame + 0x1b4))));
        Float f3 = Float(fptosi(asFloat(Member(FVector, z, frame + 0x1b8))));
        EdFadeIn(128, f, f2, f3);
        Pointer<CMainChara> edChara(w.edChara);
        callAt<void>(Pointer<CCharacterVtbl>(edChara->chara.vtable)->setPositionPtr, int(edChara.address), int(frame + 0x190), Float(f), Float(f2), Float(f3));
        Pointer<CMainChara> edChara2(w.edChara);
        callAt<void>(Pointer<CCharacterVtbl>(edChara2->chara.vtable)->setRotationPtr, int(edChara2.address), int(frame + 0x1a0));
        Float f4 = asFloat(*Pointer<uint32_t>(0x2a1918));
        Float f5 = asFloat(*Pointer<uint32_t>(frame + 0x1a4)) - f4;
        if (f5 < f4)
            f5 -= asFloat(*Pointer<uint32_t>(0x2a1948));
        CCameraFollow_SetAngleSoon(0x1d34540, f5);
        CCameraFollow_SetFollow(0x1d34540, asFloat(Pointer<FVector>(frame + 0x190)->x), 14.0f + asFloat(Member(FVector, y, frame + 0x194)), asFloat(Member(FVector, z, frame + 0x198)));
        CCameraFollow_Step(0x1d34540, -1);
        w.edEffectBuffer = CDataAlloc2_1_Alloc(0x1d3a080, 2048);
        CEffectGroup_Initialize(0x2a2838, w.edEffectBuffer, 128);
        CEffectGroup_Clear(0x2a2838);
        EdInitMesParam();
        editMes1().fontTexture = 26;
        editEventMes1().fontTexture = 26;
        editMes1().glyphBuf = 0x1cf8b40;
        editEventMes1().glyphBuf = 0x1cf8c40;
        int n7 = edMesBuffer().base + (edMesBuffer().used << 4);
        GetEditDataDir(frame + 0x200);
        GetEditDataDir(frame + 0x1c0);
        strcat(frame + 0x1c0, 0x1d1b4e0);
        strcat(frame + 0x1c0, 0x29aa28);
        GetLanguageName(frame + 0x240);
        strcat(frame + 0x1c0, frame + 0x240);
        strcat(frame + 0x1c0, 0x29aa30);
        strcat(frame + 0x200, 0x29aa38);
        if (!LoadFile2(frame + 0x1c0, n7, frame + 0x29c, 0) && !LoadFile2(frame + 0x200, n7, frame + 0x29c, 0))
            LoadFile(0x29aa50, n7, frame + 0x29c);
        CDataAlloc2_1_Alloc(0x1d1b390, (int(Pointer<FileSize>(frame + 0x29c)->size) >> 4) + 1);
        ClsMes_SetBuff(0x1d1b550, n7);
        CDataAlloc2_1_Align64(0x1d1b390);
        int n8 = edMesBuffer().base + (edMesBuffer().used << 4);
        LoadFile(0x29aa70, n8, frame + 0x29c);
        CDataAlloc2_1_Alloc(0x1d1b390, (int(Pointer<FileSize>(frame + 0x29c)->size) >> 4) + 1);
        editSystemMes().glyphBuf = 0x1cf8b40;
        editSystemMes().fontTexture = 26;
        ClsMes_SetBuff(0x1d22c10, n8);
        if (!w.edMessageBuilt)
        {
            ClsMes_construct(0x1d3a090);
            w.edMessageBuilt = 1;
        }
        nameMes().balloon = 0;
        nameMes().fitToText = 1;
        MonsterNameInit(0x1d3a090, n8, 0x1cf8d40);
        editNameMes().fontTexture = 26;
        editNameMes().glyphBuf = 0x1cf8d40;
        ClsMes_SetBuff(0x1d21450, n8);
        CDataAlloc2_1_Align64(0x1d1b390);
        int n9 = edMesBuffer().base + (edMesBuffer().used << 4);
        int i17 = 0x2693c0;
        int i18 = frame + 0x250;
        int i19 = 4;
        do
        {
            Quad quad2 = *Pointer<Quad>(i17);
            i17 += 16;
            i19--;
            *Pointer<Quad>(i18) = quad2;
            i18 += 16;
        } while (turn(i19 > 0));
        int languageCode = w.languageCode;
        if (languageCode > 0)
            sprintf(int(frame + 0x250), int(0x29aa90), languageCode);
        strcat(frame + 0x250, 0x29aa30);
        if (!LoadFile2(frame + 0x250, n9, frame + 0x29c, 0))
            LoadFile(0x29aab0, n9, frame + 0x29c);
        CDataAlloc2_1_Alloc(0x1d1b390, (int(Pointer<FileSize>(frame + 0x29c)->size) >> 4) + 1);
        ClsMes_SetBuff_system(0x1d1b550, n9);
        ClsMes_SetBuff_system(0x1d1e4d0, n9);
        ClsMes_SetBuff_system(0x1d21450, n9);
        ClsMes_SetBuff_system(0x1d22c10, n9);
        ClsMes_SetBuff_system(0x1da0b90, w.systemMesEntry);
        ClsMes_SetBuff_system(0x1da2350, w.systemMesEntry);
        ClsMes_SetBuff_system(0x1da3b10, w.systemMesEntry);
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
        CMenuItemStep_CheckItemVolume(0x1dabc10);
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
        World &w = world();
        int editMapList, n, i, n2, n3, n4, i2, objAnimes, n5, n6;
        int n7, edLoadFile, i3, n8, edLoadFile2, n9, loadMDSFile2, loadMDSFile22, loadMDSFile23, loadMDSFile24;
        int i4, n10, n11, edLoadFile3, edPtsBuffer, i5, i6, i7, n12, n13;
        int pTS, n14, parts, i8, n15, i9, n16, n17, subFrame, n18;
        int n19, kind, i10, n20, n21, i11, n22, i12, n23;
        Pointer<EdSkyFrames> edSkyFrames;
        Pointer<EditMapInfo> editMapList2;
        Pointer<EditAreaInfo> editAreaInfo;
        Float f;
        Pointer<MotionPartInfo> motionPartInfo;
        Pointer<CCharacter> character, character2, character3;
        Pointer<CNPCharacter> nPCharacter;
        Pointer<MapPartsInfo> mapPartsInfo;
        Pointer<CMapParts> mapParts;
        Pointer<WaterSurfaceInfo> waterSurfaceInfo;
        Pointer<CGroundWater> groundWater;
        w.edGroundPack = w.readBuffer;
        GetEditDataDir(frame + 0xd0);
        strcat(frame + 0xd0, 0x29afc8);
        LoadPackFile(frame + 0xd0, w.edGroundPack, 0);
        wait_now_loading_vsync();
        editMapList = w.editMapList;
        n = editMapList + 0x1a260;
        Member(LoadGroundDataFrame, effects, frame + 0xa0) = editMapList + 0x1ea60;
        Member(LoadGroundDataFrame, timers, frame + 0xb0) = editMapList + 0x22260;
        Member(LoadGroundDataFrame, eventPoints, frame + 0xc0) = editMapList + 0x23260;
        CEditGround_Initialize(w.editGround);
        Pointer<CEditGround>(w.editGround)->town = w.edNowMap;
        *Pointer<Quad>(frame + 0x110) = *Pointer<Quad>(0x269880);
        for (i = 0; turn(i < 4); i++)
        {
            n2 = i << 2;
            edSkyFrames = Pointer<EdSkyFrames>(n2 + 0x1d35730);
            edSkyFrames->skies[0] = 0;
            CFrameAttr_construct(frame + 0x120);
            Member(FrameAttributes, zWrite, frame + 0x174) = 0;
            n3 = i * 248;
            n4 = n3 + w.editMapList;
            if (Pointer<EditSkyInfo>(n4 + 7152)->name)
            {
                edSkyFrames->skies[0] = LoadMDSFile2(EdLoadFile(n4 + 7152), 0x1d3a050, 0, 0, 0);
                CFrame_SetAttr(edSkyFrames->skies[0], frame + 0x120, 1, 4096);
                for (i2 = 0; turn(i2 < 8); i2++)
                {
                    objAnimes = int16_t(Pointer<EditSkyInfo>(n3 + w.editMapList)->objAnimes[i2 + 3576]);
                    if (objAnimes > 0)
                        InitObjAnime(edSkyFrames->skies[0], n + objAnimes * 144);
                }
            }
            n5 = n2 + 0x1d35740;
            Element(EdSkyFrames, suns, uint32_t(n5)) = 0;
            n6 = n3 + w.editMapList;
            if (Pointer<EditSkyInfo>(n6 + 8392)->name)
            {
                Element(EdSkyFrames, suns, uint32_t(n5)) = LoadMDSFile2(EdLoadFile(n6 + 8392), 0x1d3a050, 0, 0, 0);
                CFrame_SetAttr(Element(EdSkyFrames, suns, uint32_t(n5)), frame + 0x120, 1, 4096);
            }
            if (Element(EdSkyFrames, suns, uint32_t(n5)))
            {
                sceVu0UnitMatrix(frame + 0x180);
                CFrame_SetTransMatrix(Element(EdSkyFrames, suns, uint32_t(n5)), frame + 0x180);
                CFrame_SetRotation(Element(EdSkyFrames, suns, uint32_t(n5)), 0.5f, 0.0f, 0.0f);
                Element(EdSkyFrames, suns, uint32_t(n5)) = CFrame_SearchFrame(Element(EdSkyFrames, suns, uint32_t(n5)), *Pointer<uint32_t>(n2 + (frame + 0) + 272));
            }
        }
        w.edSky5Frame = 0;
        editMapList2 = Pointer<EditMapInfo>(w.editMapList);
        n7 = editMapList2.address + 8144;
        if (editMapList2->skies[4].name)
        {
            edLoadFile = EdLoadFile(n7);
            CFrameAttr_construct(frame + 0x1c0);
            Member(FrameAttributes, zWrite, frame + 0x214) = 0;
            Member(FrameAttributes, ownLight, frame + 0x1d4) = 1;
            w.edSky5Frame = LoadMDSFile2(edLoadFile, 0x1d3a050, 6, 0, 0);
            CFrame_SetAttr(w.edSky5Frame, frame + 0x1c0, 1, 4608);
        }
        for (i3 = 0; turn(i3 < 4); i3++)
        {
            editAreaInfo = Pointer<EditAreaInfo>(w.editMapList + i3 * 92 + 56224);
            n8 = i3 << 2;
            Pointer<CEditGround>(n8 + w.editGround)->areas[0] = 0;
            if (editAreaInfo->gridName)
            {
                edLoadFile2 = EdLoadFile(editAreaInfo);
                n9 = i3 * 8288;
                CEditArea_SetMapInfo(w.edAreas + n9, w.edNowMap, i3);
                CEditArea_SetSize(w.edAreas + n9, editAreaInfo->width, editAreaInfo->depth, asFloat(editAreaInfo->cellW), asFloat(editAreaInfo->cellD));
                f = asFloat(*Pointer<uint32_t>(0x2a18bc));
                CEditArea_SetOffset(w.edAreas + n9, asFloat(editAreaInfo->x) - f * Float(int(editAreaInfo->width)), asFloat(editAreaInfo->y), asFloat(editAreaInfo->z) - f * Float(int(editAreaInfo->depth)));
                loadMDSFile2 = LoadMDSFile2(edLoadFile2, 0x1d3a050, 6, 0, 0);
                CEditArea_SetGridFrame(w.edAreas + n9, loadMDSFile2);
                CFrameAttr_construct(frame + 0x220);
                Member(FrameAttributes, renderByte, frame + 0x22c) = 1;
                CFrame_SetAttr(CEditArea_GetGridFrame(w.edAreas + n9), frame + 0x220, 1, 64);
                Pointer<CEditGround>(n8 + w.editGround)->areas[0] = w.edAreas + n9;
            }
        }
        if (w.mapNo < 6)
        {
            loadMDSFile22 = LoadMDSFile2(EdLoadFile(0x29afd0), 0x1d3a050, 0, 0, 0);
            Pointer<CEditGround>(w.editGround)->groundModel0 = loadMDSFile22;
            loadMDSFile23 = LoadMDSFile2(EdLoadFile(0x29aff0), 0x1d3a050, 0, 0, 0);
            Pointer<CEditGround>(w.editGround)->groundModel1 = loadMDSFile23;
            loadMDSFile24 = LoadMDSFile2(EdLoadFile(0x29b010), 0x1d3a050, 0, 0, 0);
            Pointer<CEditGround>(w.editGround)->groundModel2 = loadMDSFile24;
            Pointer<CEditGround>(w.editGround)->groundModelState = 2;
        }
        else
        {
            Pointer<CEditGround>(w.editGround)->groundModel0 = 0;
            Pointer<CEditGround>(w.editGround)->groundModel1 = 0;
            Pointer<CEditGround>(w.editGround)->groundModel2 = 0;
        }
        wait_now_loading_vsync();
        for (i4 = 0; turn(i4 < 4); i4++)
        {
            n10 = i4 * 5;
            motionPartInfo = Pointer<MotionPartInfo>(w.editMapList + n10 * 20 + 0x17b40);
            n11 = i4 * 4528;
            character = Pointer<CCharacter>(w.edVillagers + n11);
            callAt<void>(Pointer<CCharacterVtbl>(character->vtable)->initialize, int(character.address));
            if (motionPartInfo->name)
            {
                edLoadFile3 = EdLoadFile(motionPartInfo);
                CCharacter_InitializeTexAnime(w.edVillagers + n11, 0x1d35e50, 64);
                nPCharacter = Pointer<CNPCharacter>(w.edVillagers + n11);
                callAt<void>(Pointer<CCharacterVtbl>(nPCharacter->vtable)->loadPackData2, int(nPCharacter.address), edLoadFile3, int(0x29aa18), int(0x1d3a050), int(i4 + 27), int(0x1d3a050), 0);
                character2 = Pointer<CCharacter>(w.edVillagers + n11);
                callAt<void>(Pointer<CCharacterVtbl>(character2->vtable)->setPositionXyz, int(character2.address), Float(asFloat(motionPartInfo->pos[0])), Float(asFloat(motionPartInfo->pos[1])), Float(asFloat(motionPartInfo->pos[2])));
                character3 = Pointer<CCharacter>(w.edVillagers + n11);
                callAt<void>(Pointer<CCharacterVtbl>(character3->vtable)->setRotationXyz, int(character3.address), Float(asFloat(motionPartInfo->rot[0])), Float(asFloat(motionPartInfo->rot[1])), Float(asFloat(motionPartInfo->rot[2])));
            }
        }
        w.edPtsBuffer = edNPCBuffer().base + (edNPCBuffer().used << 4);
        GetEditDataDir(frame + 0x280);
        strcat(frame + 0x280, w.editMapList);
        if (!LoadFile2(frame + 0x280, w.edPtsBuffer, frame + 0xc8c, 0))
        {
            w.edPtsBuffer = 0;
            Pointer<FileSize>(frame + 0xc8c)->size = 0;
        }
        edPtsBuffer = w.edPtsBuffer;
        if (edPtsBuffer)
            w.edGroundPack = edPtsBuffer + (((int(Pointer<FileSize>(frame + 0xc8c)->size) >> 6) + 1) << 6);
        else
            w.edGroundPack = w.readBuffer;
        do
        {
        } while (turn(!check_now_loading()));
        CEditPartsInfo_Initialize(0x1d19bf0, w.edNowMap);
        LoadObjectParts();
        Pointer<CEditGround>(w.editGround)->partsTable = w.edBuildParts;
        Pointer<CEditGround>(w.editGround)->riverParts = w.edParts23;
        Pointer<CEditGround>(w.editGround)->roadParts = w.edParts1;
        Pointer<CEditGround>(w.editGround)->partsInfo = 0x1d19bf0;
        Member(CMapParts, word120, uint32_t(w.edBuildParts + 8352)) = Float(490.0f).bits;
        for (i5 = 0; turn(i5 < 64); i5++)
            Pointer<LoadGroundDataFrame>(frame + 0)->loaded[i5].name[0] = 0;
        i6 = 0;
        i7 = 0;
        do
        {
            n12 = w.editMapList + i7 * 728;
            mapPartsInfo = Pointer<MapPartsInfo>(n12 + 9632);
            if (!Member(MapPartsInfo, names[0].first, uint32_t(n12 + 9632)) && !mapPartsInfo->names[1].first && !mapPartsInfo->names[2].first && !mapPartsInfo->names[3].first)
                break;
            n13 = i7 * 7;
            mapParts = Pointer<CMapParts>(w.editGround + n13 * 96 + 0x15f40);
            CMapParts_Initialize(mapParts);
            pTS = SearchPTS(w.edPtsBuffer, mapPartsInfo);
            if (!pTS)
            {
                LoadPTS2(mapParts, mapPartsInfo, n, Member(LoadGroundDataFrame, effects, frame + 0xa0), Member(LoadGroundDataFrame, timers, frame + 0xb0), Member(LoadGroundDataFrame, eventPoints, frame + 0xc0));
                n14 = frame + 0xc30;
                *Pointer<Quad>(n14) = *Pointer<Quad>(0x2698a0);
                Pointer<FVector>(frame + 0xc30)->x = mapPartsInfo->pos[0];
                Member(FVector, y, frame + 0xc34) = mapPartsInfo->pos[1];
                Member(FVector, z, frame + 0xc38) = mapPartsInfo->pos[2];
                callAt<void>(Pointer<CObjectFrameVtbl>(mapParts->vtable)->setPositionPtr, int(mapParts.address), n14);
                callAt<void>(Pointer<CObjectFrameVtbl>(mapParts->vtable)->setRotationXyz, int(mapParts.address), Float(asFloat(mapPartsInfo->rot[0])), Float(asFloat(mapPartsInfo->rot[1])), Float(asFloat(mapPartsInfo->rot[2])));
            }
            else
            {
                parts = 0;
                i8 = 0;
                for (;;)
                {
                    if (i8 >= i6)
                        goto L1;
                    loopTurned();
                    n15 = i8 * 36;
                    if (!strcmp(mapPartsInfo.address, n15 + (frame + 0) + 704))
                        break;
                    i8++;
                }
                parts = Pointer<LoadGroundDataFrame>(n15 + (frame + 0))->loaded[0].parts;
            L1:
                LoadPTS3(mapParts, pTS, mapPartsInfo, n, Member(LoadGroundDataFrame, effects, frame + 0xa0), Member(LoadGroundDataFrame, timers, frame + 0xb0), Member(LoadGroundDataFrame, eventPoints, frame + 0xc0), parts);
                i9 = mapPartsInfo.address;
                n16 = mapPartsInfo.address;
                for (;;)
                {
                    n17 = int8_t(*Pointer<uint8_t>(i9));
                    if (!n17)
                        break;
                    loopTurned();
                    if (int8_t(n17) == 47)
                        n16 = i9 + 1;
                    i9++;
                }
                if (!strcmp(n16, 0x29b030))
                {
                    CFrameAttr_construct(frame + 0xbc0);
                    Member(FrameAttributes, renderByte, frame + 0xbcc) = 1;
                    subFrame = mapParts->subFrame;
                    if (subFrame)
                        subFrame = CFrame_SearchFrame(subFrame, 0x29b038);
                    if (subFrame)
                        CFrame_SetAttr(subFrame, frame + 0xbc0, 1, 64);
                }
                n18 = frame + 0xc20;
                *Pointer<Quad>(n18) = *Pointer<Quad>(0x269890);
                Pointer<FVector>(frame + 0xc20)->x = mapPartsInfo->pos[0];
                Member(FVector, y, frame + 0xc24) = mapPartsInfo->pos[1];
                Member(FVector, z, frame + 0xc28) = mapPartsInfo->pos[2];
                callAt<void>(Pointer<CObjectFrameVtbl>(mapParts->vtable)->setPositionPtr, int(mapParts.address), n18);
                callAt<void>(Pointer<CObjectFrameVtbl>(mapParts->vtable)->setRotationXyz, int(mapParts.address), Float(asFloat(mapPartsInfo->rot[0])), Float(asFloat(mapPartsInfo->rot[1])), Float(asFloat(mapPartsInfo->rot[2])));
                if (!parts)
                {
                    n19 = i6 * 36;
                    strcpy(n19 + (frame + 0) + 704, mapPartsInfo.address);
                    Pointer<LoadGroundDataFrame>(n19 + (frame + 0))->loaded[0].parts = mapParts.address;
                    i6++;
                }
            }
            kind = mapPartsInfo->kind;
            mapParts->index = i7;
            mapParts->category = kind;
            i7++;
        } while (turn(true));
        i10 = 0;
        for (;;)
        {
            if (i10 >= 4)
                return;
            loopTurned();
            waterSurfaceInfo = Pointer<WaterSurfaceInfo>(w.editMapList + i10 * 192 + 0x17cd0);
            if (int(waterSurfaceInfo->sizeX) <= 0)
                return;
            n20 = w.editGround + i10 * 944;
            groundWater = Pointer<CGroundWater>(n20 + 0x15040);
            n21 = n20 + 0x150d0;
            *Pointer<Quad>(frame + 0xc40) = *Pointer<Quad>(0x2698b0);
            Pointer<FVector>(frame + 0xc40)->x = waterSurfaceInfo->corner0.x;
            Member(FVector, y, frame + 0xc44) = waterSurfaceInfo->corner0.y;
            Member(FVector, z, frame + 0xc48) = waterSurfaceInfo->corner0.z;
            *Pointer<Quad>(frame + 0xc50) = *Pointer<Quad>(0x2698c0);
            Pointer<FVector>(frame + 0xc50)->x = waterSurfaceInfo->corner1.x;
            Member(FVector, y, frame + 0xc54) = waterSurfaceInfo->corner0.y;
            Member(FVector, z, frame + 0xc58) = waterSurfaceInfo->corner0.z;
            *Pointer<Quad>(frame + 0xc60) = *Pointer<Quad>(0x2698d0);
            Pointer<FVector>(frame + 0xc60)->x = waterSurfaceInfo->corner0.x;
            Member(FVector, y, frame + 0xc64) = waterSurfaceInfo->corner0.y;
            Member(FVector, z, frame + 0xc68) = waterSurfaceInfo->corner1.z;
            *Pointer<Quad>(frame + 0xc70) = *Pointer<Quad>(0x2698e0);
            Pointer<FVector>(frame + 0xc70)->x = waterSurfaceInfo->corner1.x;
            Member(FVector, y, frame + 0xc74) = waterSurfaceInfo->corner0.y;
            Member(FVector, z, frame + 0xc78) = waterSurfaceInfo->corner1.z;
            groundWater->on = 1;
            strcpy(groundWater.address, waterSurfaceInfo.address);
            groundWater->partsNo = waterSurfaceInfo->partsNo;
            sceVu0CopyVector(groundWater.address + 64, waterSurfaceInfo.address + 64);
            for (i11 = 0; turn(i11 < 3); i11++)
            {
                n22 = i11 << 2;
                Pointer<CGroundWater>(n22 + groundWater.address)->groundWater[0] = Pointer<WaterSurfaceInfo>(n22 + waterSurfaceInfo.address)->groundWater[0];
            }
            for (i12 = 0; turn(i12 < 4); i12++)
            {
                n23 = i12 << 4;
                sceVu0CopyVector(groundWater.address + n23 + 80, waterSurfaceInfo.address + n23 + 128);
            }
            CWater_SetVertex(n21, frame + 0xc40, frame + 0xc50, frame + 0xc60, frame + 0xc70);
            CFrame_SetPosition(n21 + 176, waterSurfaceInfo.address + 64);
            CWater_SetSize(n21, waterSurfaceInfo->sizeX, waterSurfaceInfo->sizeZ, 0x1d3a050);
            CWater_SetParam(n21, asFloat(waterSurfaceInfo->params[0]), asFloat(waterSurfaceInfo->params[1]), asFloat(waterSurfaceInfo->params[2]), asFloat(waterSurfaceInfo->params[3]));
            CWater_SetColor(n21, uint8_t(waterSurfaceInfo->color[0]), uint8_t(waterSurfaceInfo->color[1]), uint8_t(waterSurfaceInfo->color[2]), 128);
            i10++;
        }
    }
    DC_WAITS(0x1815e0);

    // void LoadObjectParts(): each part of the town's parts info (CEditPartsInfo at 0x1D19BF0): below 24 a built
    // part (edBuildParts by its number), else by its kind (+ 0x244) 1 (edParts1) or 2 and 3 (edParts23), 0x2A0 bytes
    // each (CMapParts); its PTS entry by name (SearchPTS in edPtsBuffer, LoadPTS) and its info (EdInitToEPInfo).
    DC_FUNCTION(0x182390, "LoadObjectParts__Fv", void, LoadObjectParts, ())
    {
        Frame<0xc00> frame;
        World &w = world();
        int editMapList, i, n, i2, i3, i4, i5, i6, editMapList2, partsInfo;
        int subKind, n2, n3, n4, i7, pTS, i8, n5, kind, loadPTS3 = 0;
        int frames, frames2, frames3, frames4, n6;
        Pointer<MapPartsInfo> mapPartsInfo;
        Pointer<CMapParts> mapParts;
        editMapList = w.editMapList;
        Member(LoadObjectPartsFrame, objAnimes, frame + 0xa0) = editMapList + 0x1a260;
        Member(LoadObjectPartsFrame, partsEffects, frame + 0xb0) = editMapList + 0x20660;
        Member(LoadObjectPartsFrame, objTimers, frame + 0xc0) = editMapList + 0x22260;
        Member(LoadObjectPartsFrame, eventPoints, frame + 0xd0) = editMapList + 0x23260;
        for (i = 0; turn(i < 7); i++)
        {
            n = (i << 2) + (frame + 0) + 736;
            *Pointer<uint32_t>(n) = (i << 6) + (frame + 0) + 288;
            *Pointer<uint8_t>(*Pointer<uint32_t>(n)) = 0;
        }
        i2 = 0;
        i3 = 0;
        for (i4 = 0; turn(i4 < 64); i4++)
            Pointer<LoadObjectPartsFrame>(frame + 0)->loaded[i4].name[0] = 0;
        i5 = 0;
        i6 = 0;
        for (;;)
        {
            if (i6 >= 46)
                return;
            loopTurned();
            Member(LoadObjectPartsFrame, parentParts, frame + 0xe0) = 0;
            Member(LoadObjectPartsFrame, hasPts, frame + 0xf0) = 0;
            editMapList2 = w.editMapList;
            mapPartsInfo = Pointer<MapPartsInfo>(editMapList2 + i6 * 728 + 56592);
            partsInfo = 0;
            Member(LoadObjectPartsFrame, partsNo, frame + 0x108) = i6;
            if (i6 >= 24)
            {
                mapPartsInfo = Pointer<MapPartsInfo>(editMapList2 + i3 * 728 + 0x13cb0);
                if (i6 >= 30)
                    mapPartsInfo = Pointer<MapPartsInfo>(editMapList2 + i2 * 728 + 0x14dc0);
                subKind = mapPartsInfo->subKind;
                if (subKind != 1)
                {
                    if (subKind != 3 && subKind != 2)
                        goto L1;
                    n2 = i2 * 7;
                    mapParts = Pointer<CMapParts>(w.edParts23 + n2 * 96);
                    Member(LoadObjectPartsFrame, index, frame + 0x10c) = i2;
                    i2++;
                }
                else
                {
                    n3 = i3 * 7;
                    mapParts = Pointer<CMapParts>(w.edParts1 + n3 * 96);
                    Member(LoadObjectPartsFrame, index, frame + 0x10c) = i3;
                    i3++;
                }
            }
            else
            {
                n4 = i6 * 7;
                mapParts = Pointer<CMapParts>(w.edBuildParts + n4 * 96);
                partsInfo = CEditPartsInfo_GetPartsInfo(0x1d19bf0, i6);
                Member(LoadObjectPartsFrame, index, frame + 0x10c) = i6;
            }
            i7 = 0;
            for (;;)
            {
                if (i7 >= i5)
                    goto L2;
                loopTurned();
                Member(LoadObjectPartsFrame, entryOffset, frame + 0x110) = i7 * 36;
                if (!strcmp(mapPartsInfo.address, Member(LoadObjectPartsFrame, entryOffset, frame + 0x110) + (frame + 0) + 768))
                    break;
                i7++;
            }
            Member(LoadObjectPartsFrame, parentParts, frame + 0xe0) = Pointer<LoadObjectPartsFrame>(Member(LoadObjectPartsFrame, entryOffset, frame + 0x110) + (frame + 0))->loaded[0].parts;
        L2:
            pTS = SearchPTS(w.edPtsBuffer, mapPartsInfo);
            if (pTS)
                Member(LoadObjectPartsFrame, hasPts, frame + 0xf0) = 1;
            CMapParts_Initialize(mapParts);
            if (!partsInfo)
            {
                i8 = 0;
                for (;;)
                {
                    if (i8 >= 24)
                        goto L3;
                    loopTurned();
                    n5 = i8 * 7;
                    if (mapPartsInfo->subKind == Pointer<CMapParts>(n5 * 96 + w.edBuildParts)->partsKind)
                        break;
                    i8++;
                }
                Member(LoadObjectPartsFrame, partsNo, frame + 0x108) = i8;
            }
        L3:
            kind = mapPartsInfo->kind;
            mapParts->index = Member(LoadObjectPartsFrame, index, frame + 0x10c);
            mapParts->category = kind;
            mapParts->partsNo = Member(LoadObjectPartsFrame, partsNo, frame + 0x108);
            mapParts->partsKind = mapPartsInfo->subKind;
            mapParts->liftY = mapPartsInfo->float264;
            mapParts->word114 = mapPartsInfo->arg240;
            if (Member(LoadObjectPartsFrame, hasPts, frame + 0xf0))
                loadPTS3 = LoadPTS3(mapParts, pTS, mapPartsInfo, Member(LoadObjectPartsFrame, objAnimes, frame + 0xa0), Member(LoadObjectPartsFrame, partsEffects, frame + 0xb0), Member(LoadObjectPartsFrame, objTimers, frame + 0xc0), Member(LoadObjectPartsFrame, eventPoints, frame + 0xd0), Member(LoadObjectPartsFrame, parentParts, frame + 0xe0));
            else
            {
                if (partsInfo)
                {
                    loadPTS3 = ePartsInfoBuff().base + (ePartsInfoBuff().used << 4);
                    CDataAlloc2_1_Alloc(0x1d331b0, (EdInitToEPInfo(w.editMapList + i6 * 292 + 0x12150, loadPTS3) >> 4) + 1);
                }
                LoadPTS2(mapParts, mapPartsInfo, Member(LoadObjectPartsFrame, objAnimes, frame + 0xa0), Member(LoadObjectPartsFrame, partsEffects, frame + 0xb0), Member(LoadObjectPartsFrame, objTimers, frame + 0xc0), Member(LoadObjectPartsFrame, eventPoints, frame + 0xd0));
            }
            if (partsInfo)
                CEditPartsInfo_Initialize2(0x1d19bf0, i6, loadPTS3);
            mapParts->partsInfo = CEditPartsInfo_GetPartsInfo(0x1d19bf0, Member(LoadObjectPartsFrame, partsNo, frame + 0x108));
            frames = mapParts->frames[3];
            if (frames)
                mapParts->lastLodFrame = frames;
            else
            {
                frames2 = mapParts->frames[2];
                if (frames2)
                    mapParts->lastLodFrame = frames2;
                else
                {
                    frames3 = mapParts->frames[1];
                    if (frames3)
                        mapParts->lastLodFrame = frames3;
                    else
                    {
                        frames4 = mapParts->frames[0];
                        if (frames4)
                            mapParts->lastLodFrame = frames4;
                    }
                }
            }
            if (!Member(LoadObjectPartsFrame, parentParts, frame + 0xe0))
            {
                n6 = i5 * 36;
                strcpy(n6 + (frame + 0) + 768, mapPartsInfo.address);
                Pointer<LoadObjectPartsFrame>(n6 + (frame + 0))->loaded[0].parts = mapParts.address;
                i5++;
            }
        L1:
            i6++;
        }
    }

    // void EditPartsObjectOnOff(): every part of the parts info (CEditPartsInfo::GetNextParts from -1) switched on or
    // off by its info (EdPartsObjectOnOff on edBuildParts), then the ground's request check (CEditGround at
    // editGround).
    DC_FUNCTION(0x17ddb0, "EditPartsObjectOnOff__Fv", void, EditPartsObjectOnOff, ())
    {
        World &w = world();
        int nextParts = CEditPartsInfo_GetNextParts(0x1d19bf0, -1);
        for (;;)
        {
            if (nextParts < 0)
            {
                CEditGround_RequestCheck(w.editGround);
                return;
            }
            loopTurned();
            int partsInfo = CEditPartsInfo_GetPartsInfo(0x1d19bf0, nextParts);
            int n = nextParts * 7;
            EdPartsObjectOnOff(w.edBuildParts + n * 96, partsInfo, 0);
            nextParts = CEditPartsInfo_GetNextParts(0x1d19bf0, nextParts);
        }
    }

    // void BufferAllClear(): the data buffers cleared (visual, motion, texture, water, various, active).
    DC_FUNCTION(0x125bc0, "BufferAllClear__Fv", void, BufferAllClear, ())
    {
        World &w = world();
        dataAllocCount().count = 0;
        int i = (dataAllocCount().count << 4) + 0x2ab080;
        for (int i2 = 0; turn(i2 < 1690000); i2++)
        {
            *Pointer<Quad>(i) = Quad{};
            i += 16;
        }
        visualData().base = CDataAlloc_1_1690000_Alloc64(0x2ab080, 600000);
        visualData().size = 600000;
        visualData().used = 0;
        motionData().base = CDataAlloc_1_1690000_Alloc64(0x2ab080, 200000);
        motionData().size = 200000;
        motionData().used = 0;
        textureData().base = CDataAlloc_1_1690000_Alloc64(0x2ab080, 300000);
        textureData().size = 300000;
        textureData().used = 0;
        waterData().base = CDataAlloc_1_1690000_Alloc64(0x2ab080, 90000);
        waterData().size = 90000;
        waterData().used = 0;
        activeData0().base = CDataAlloc_1_1690000_Alloc64(0x2ab080, 25000);
        activeData0().size = 25000;
        activeData0().used = 0;
        activeData1().base = CDataAlloc_1_1690000_Alloc64(0x2ab080, 25000);
        activeData1().size = 25000;
        activeData1().used = 0;
        w.readBuffer = CDataAlloc_1_1690000_Alloc64(0x2ab080, 100000);
        packetWorkBuffer().base = 0;
        packetWorkBuffer().size = 4096;
        w.workBuffer = 0x1c74990;
        Pointer<CDataAlloc2>(w.workBuffer)->used = 0;
        waterData().used = 0;
        activeData0().used = 0;
        activeData1().used = 0;
    }

    // void InitializeDataBuffer(): the data buffers set up in the global buffer.
    DC_FUNCTION(0x125990, "InitializeDataBuffer__Fv", void, InitializeDataBuffer, ())
    {
        dataAllocCount().count = 0;
        memset((dataAllocCount().count << 4) + 0x2ab080, 0, 0x19c9900);
        waterData().base = CDataAlloc_1_1690000_Alloc64(0x2ab080, 10);
        waterData().size = 10;
        waterData().used = 0;
        activeData0().base = CDataAlloc_1_1690000_Alloc64(0x2ab080, 25000);
        activeData0().size = 25000;
        activeData0().used = 0;
        activeData1().base = CDataAlloc_1_1690000_Alloc64(0x2ab080, 25000);
        activeData1().size = 25000;
        waterData().used = 0;
        activeData0().used = 0;
        activeData1().used = 0;
    }

    // void EdLoadMainChara(char *, char *, CDataAlloc2<1> *): the town's character loaded (its model and motions).
    DC_FUNCTION(0x181480, "EdLoadMainChara__FPcPcP14CDataAlloc2<1>", void, EdLoadMainChara, (int a0, int a1, int a2))
    {
        Frame<0xa0> frame;
        World &w = world();
        int n = a2;
        if (!n)
        {
            n = 0x1d3a060;
            charaBuffer().used = 0;
        }
        LoadFile(a0, w.readBuffer, 0);
        CMainChara_Initialize(0x1d331c0);
        for (int i = 0; turn(i < 128); i++)
            CTexAnimeData_Initialize(i * 88 + 0x1d37450);
        CCharacter_InitializeTexAnime(0x1d331c0, 0x1d37450, 128);
        CCharacter_LoadPackData23(0x1d331c0, w.readBuffer, a1, n, 8, n, 0);
        CFrameAttr_construct(frame + 0x40);
        Member(FrameAttributes, scissor, frame + 0x48) = 0;
        Member(FrameAttributes, renderByte, frame + 0x4c) = 1;
        CFrame_SetAttr(townMainChara().chara.rootFrame, frame + 0x40, 1, 4);
        CCharacter_SetPosition3(0x1d331c0, 0.0f, 0.0f, 0.0f);
        w.edChara = 0x1d331c0;
    }

    // int EdLoadVillager(unsigned int *, char *, CNPCharacter *, CDataAlloc2<1> *): a villager loaded (its model,
    // motions and script).
    DC_FUNCTION(0x1860c0, "EdLoadVillager__FPUiPcP12CNPCharacterP14CDataAlloc2<1>", void, EdLoadVillager2, (int a0, int a1, Pointer<CNPCharacter> a2, int a3))
    {
        Frame<0x120> frame;
        int textureGroup = a2->textureGroup;
        strcpy(frame + 0x60, a1);
        a2->textureGroup = textureGroup;
        strcpy(a2.address + 5192, frame + 0x60);
        if (GetPackFile2(a0, 0x29b0b8, 0))
            sprintf(int(frame + 0x80), int(0x29b0b8));
        else
            sprintf(int(frame + 0x80), int(0x29b078), a1);
        callAt<void>(Pointer<CCharacterVtbl>(a2->vtable)->loadPackData2, int(a2.address), a0, int(frame + 0x80), a3, textureGroup, a3, 0);
        if (a2->rootFrame)
        {
            CFrameAttr_construct(frame + 0xa0);
            Member(FrameAttributes, scissor, frame + 0xa8) = 0;
            Member(FrameAttributes, renderByte, frame + 0xac) = 1;
            CFrame_SetAttr(a2->rootFrame, frame + 0xa0, 1, 4);
        }
        a2->on = 1;
        a2->fadeStep = 8;
        if (world().mapNo >= 11)
        {
            a2->on = 1;
            a2->homeReady = 1;
            a2->talkVariants = 0;
            a2->fade = Float(128.0f).bits;
            int n = frame + 0x100;
            *Pointer<Quad>(n) = *Pointer<Quad>(0x2699d0);
            *Pointer<Quad>(frame + 0x110) = *Pointer<Quad>(0x2699e0);
            callAt<void>(Pointer<CCharacterVtbl>(a2->vtable)->setPositionPtr, int(a2.address), n);
            callAt<void>(Pointer<CCharacterVtbl>(a2->vtable)->setRotationPtr, int(a2.address), int(frame + 0x110));
            a2->motionNo = 0;
            a2->motionFlags = 0;
            a2->motionOverride = 0xbf800000;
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
        sprintf(int(frame + 0x40), int(0x29b0a8), int(frame + 0x80), a0);
        if (!LoadFile2(frame + 0x40, w.readBuffer, 0, 0))
            return;
        EdLoadVillager2(w.readBuffer, a0, a1, a2);
    }

    // void EdInitVilagerPosition(CNPCharacter *, VILLAGER_INFO *, CEditGround *, float (*)[4]): a villager placed on
    // the ground (its position, its angle, its route).
    DC_FUNCTION(0x186510, "EdInitVilagerPosition__FP12CNPCharacterP13VILLAGER_INFOP11CEditGroundPA4_f", void, EdInitVilagerPosition, (int a0, Pointer<VillagerInfo> a1, int a2, int a3))
    {
        Frame<0x210> frame;
        int i, n, number, n2, n3, i2, n4, i3, i4, i5;
        int n5, randomVillager, i6, randomMoveVillager, n6, n7, i7, i8, n8, i9;
        int n9, partsObject, randomVillager2, i10, n10, partsNo, n11, n12, n13, n14;
        Pointer<VillagerInfo> villagerInfo, villagerInfo2, villagerInfo3, villagerInfo4, villagerInfo5, villagerInfo6;
        Pointer<CNPCharacter> nPCharacter, nPCharacter2;
        Float w;
        Pointer<EditPartRecord> partsInfo;
        if (world().mapNo >= 11)
        {
            RestoreVillagerInfo(a1);
            i = 0;
            for (;;)
            {
                if (i >= 10)
                    return;
                loopTurned();
                n = 1;
                villagerInfo = Pointer<VillagerInfo>(i * 144 + a1.address);
                number = villagerInfo->number;
                if (number >= 0)
                {
                    if (CEditGround_GetPeoplePos(a2, number, frame + 0x100))
                    {
                        Member(FVector, z, frame + 0xf8) = 0;
                        Pointer<FVector>(frame + 0xf0)->x = 0;
                        n2 = frame + 0x10c;
                        Member(FVector, y, frame + 0xf4) = Member(EdInitVilagerPositionFrame, peoplePos.w, uint32_t(n2));
                        Member(EdInitVilagerPositionFrame, peoplePos.w, uint32_t(n2)) = Float(1.0f).bits;
                        villagerInfo->placed = 1;
                        sceVu0CopyVector(frame + 0xe0, frame + 0x100);
                        sceVu0CopyVector(villagerInfo.address + 112, frame + 0xe0);
                        sceVu0CopyVector(villagerInfo.address + 128, frame + 0xf0);
                    }
                    else
                        n = 0;
                    n3 = i * 33;
                    nPCharacter = Pointer<CNPCharacter>(a0 + n3 * 160);
                    CNPCharacter_ClearSeq(nPCharacter);
                    nPCharacter->talkVariants = 0;
                    nPCharacter->talkInfo = villagerInfo->number;
                    callAt<void>(Pointer<CCharacterVtbl>(nPCharacter->vtable)->setPositionPtr, int(nPCharacter.address), int(frame + 0xe0));
                    callAt<void>(Pointer<CCharacterVtbl>(nPCharacter->vtable)->setRotationXyz, int(nPCharacter.address), Float(asFloat(Pointer<FVector>(frame + 0xf0)->x)), Float(asFloat(Member(FVector, y, frame + 0xf4))), Float(asFloat(Member(FVector, z, frame + 0xf8))));
                    nPCharacter->homeReady = n;
                }
                i++;
            }
        }
        for (i2 = 0; turn(a1[i2].name[0]); i2++)
        {
        }
        RestoreVillagerInfo(a1);
        n4 = i2 >> 1;
        Member(EdInitVilagerPositionFrame, toPlace, frame + 0xa0) = i2 - n4;
        Member(EdInitVilagerPositionFrame, seed, frame + 0xbc) = rand();
        for (i3 = 0; turn(i3 < 10); i3++)
            a1[i3].placed = 0;
        while (turn(a1[i2].name[0]))
            i2++;
        i4 = 0;
        for (i5 = 0; turn(i5 < 10); i5++)
        {
            villagerInfo2 = Pointer<VillagerInfo>(i5 * 144 + a1.address);
            n5 = villagerInfo2.address + 64;
            if (!villagerInfo2->placed && !villagerInfo2->walks)
            {
                i4++;
                Member(VillagerInfo, placed, uint32_t(n5)) = 1;
                if (i4 >= n4)
                    break;
            }
        }
        while (turn(i4 < n4))
        {
            randomVillager = GetRandomVillager(a1);
            villagerInfo3 = Pointer<VillagerInfo>(randomVillager * 144 + a1.address);
            villagerInfo3->placed = 1;
            villagerInfo3->walks = 0;
            i4++;
        }
        for (i6 = 0; turn(i6 < int(Member(EdInitVilagerPositionFrame, toPlace, frame + 0xa0))); i6++)
        {
            randomMoveVillager = GetRandomMoveVillager(a1);
            if (randomMoveVillager < 0)
                break;
            n6 = randomMoveVillager * 144;
            villagerInfo4 = Pointer<VillagerInfo>(n6 + a1.address);
            Member(EdInitVilagerPositionFrame, placedFlag, frame + 0xd0) = villagerInfo4.address + 64;
            villagerInfo4->placed = 1;
            Member(EdInitVilagerPositionFrame, walksFlag, frame + 0xc0) = villagerInfo4.address + 84;
            villagerInfo4->walks = 1;
            n7 = 0;
            i7 = 0;
            if (a3)
            {
                i7 = 1;
                sceVu0CopyVector(frame + 0 + 272, a3);
            }
            for (i8 = 0; turn(i8 < 10); i8++)
            {
                if (Member(VillagerInfo, walks, Member(EdInitVilagerPositionFrame, walksFlag, frame + 0xc0)))
                {
                    n8 = i7;
                    i7++;
                    sceVu0CopyVector((n8 << 4) + (frame + 0) + 272, a1.address + i8 * 144 + 112);
                }
            }
            for (i9 = 0; turn(i9 < i7); i9++)
                *Pointer<uint32_t>((i9 << 4) + (frame + 0) + 284) = 0x43480000;
            n9 = frame + 0x1dc;
            Member(EdInitVilagerPositionFrame, partPos.w, uint32_t(n9)) = Float(-1.0f).bits;
            partsObject = CEditGround_GetPartsObject(a2, Pointer<VillagerInfo>(n6 + a1.address)->partsNo);
            if (partsObject)
            {
                sceVu0CopyVector(frame + 0x1d0, partsObject + 16);
                Member(EdInitVilagerPositionFrame, partPos.w, uint32_t(n9)) = Float(200.0f).bits;
            }
            do
            {
                if (CEditGround_GetRandomPlanePos(a2, frame + 0x1c0, frame + 0x110, i7, frame + 0x1d0))
                    goto L1;
                w = asFloat(Member(EdInitVilagerPositionFrame, partPos.w, uint32_t(n9)));
                if (w > 500.0f)
                    break;
                Member(EdInitVilagerPositionFrame, partPos.w, uint32_t(n9)) = (w + 100.0f).bits;
            } while (turn(true));
            Member(EdInitVilagerPositionFrame, partPos.w, uint32_t(n9)) = Float(-1.0f).bits;
            if (CEditGround_GetRandomPlanePos(a2, frame + 0x1c0, frame + 0x110, i7, frame + 0x1d0))
            {
                sceVu0CopyVector(a1.address + n6 + 112, frame + 0x1c0);
                goto L2;
            }
            n7 = 1;
            goto L2;
        L1:
            sceVu0CopyVector(a1.address + n6 + 112, frame + 0x1c0);
        L2:
            if (n7)
                Member(VillagerInfo, placed, Member(EdInitVilagerPositionFrame, placedFlag, frame + 0xd0)) = 0;
        }
        randomVillager2 = GetRandomVillager(a1);
        while (turn(randomVillager2 >= 0))
        {
            villagerInfo5 = Pointer<VillagerInfo>(randomVillager2 * 144 + a1.address);
            villagerInfo5->placed = 1;
            villagerInfo5->walks = 0;
            randomVillager2 = GetRandomVillager(a1);
        }
        i10 = 0;
        for (;;)
        {
            if (i10 >= 10)
            {
                srand(Member(EdInitVilagerPositionFrame, seed, frame + 0xbc));
                return;
            }
            loopTurned();
            villagerInfo6 = Pointer<VillagerInfo>(a1.address + i10 * 144);
            if (villagerInfo6->placed)
            {
                sceVu0CopyVector(frame + 0x1e0, villagerInfo6.address + 112);
                sceVu0CopyVector(frame + 0x1f0, villagerInfo6.address + 128);
                n10 = 0;
                partsNo = villagerInfo6->partsNo;
                if (partsNo < 0)
                {
                    n11 = i10 * 33;
                    Pointer<CNPCharacter>(n11 * 160 + a0)->partsNo = partsNo;
                    n10 = 1;
                }
                else
                {
                    n12 = i10 * 33;
                    Pointer<CNPCharacter>(n12 * 160 + a0)->partsNo = partsNo;
                    if (CEditGround_GetPartsObject(a2, villagerInfo6->partsNo))
                    {
                        partsInfo = Pointer<EditPartRecord>(CEditPartsInfo_GetPartsInfo(0x1d19bf0, villagerInfo6->partsNo));
                        if (int(partsInfo->inUse) > 0 && *Pointer<uint32_t>((villagerInfo6->partsEntry << 5) + partsInfo.address + 44))
                            n10 = 1;
                        if (CEditPartsInfo_CheckComplete(0x1d19bf0, villagerInfo6->partsNo) && !CEditPartsInfo_GetCompEvent(0x1d19bf0, villagerInfo6->partsNo) && villagerInfo6->waitCompEvent)
                            n10 = 0;
                    }
                }
                if (!villagerInfo6->walks)
                {
                    if (CEditGround_GetPeoplePos(a2, villagerInfo6->number, frame + 0x200))
                    {
                        Member(FVector, z, frame + 0x1f8) = 0;
                        Pointer<FVector>(frame + 0x1f0)->x = 0;
                        n13 = frame + 0x20c;
                        Member(FVector, y, frame + 0x1f4) = Member(FVector, w, uint32_t(n13));
                        Member(FVector, w, uint32_t(n13)) = Float(1.0f).bits;
                        sceVu0CopyVector(frame + 0x1e0, frame + 0x200);
                        sceVu0CopyVector(villagerInfo6.address + 112, frame + 0x1e0);
                        sceVu0CopyVector(villagerInfo6.address + 128, frame + 0x1f0);
                    }
                    else
                        n10 = 0;
                }
                n14 = i10 * 33;
                nPCharacter2 = Pointer<CNPCharacter>(a0 + n14 * 160);
                CNPCharacter_ClearSeq(nPCharacter2);
                nPCharacter2->talkVariants = villagerInfo6->walks;
                nPCharacter2->talkInfo = villagerInfo6->number;
                callAt<void>(Pointer<CCharacterVtbl>(nPCharacter2->vtable)->setPositionPtr, int(nPCharacter2.address), int(frame + 0x1e0));
                callAt<void>(Pointer<CCharacterVtbl>(nPCharacter2->vtable)->setRotationXyz, int(nPCharacter2.address), Float(asFloat(Pointer<FVector>(frame + 0x1f0)->x)), Float(asFloat(Member(FVector, y, frame + 0x1f4))), Float(asFloat(Member(FVector, z, frame + 0x1f8))));
                nPCharacter2->homeReady = n10;
                nPCharacter2->motionNo = 0;
                nPCharacter2->motionFlags = 0;
                nPCharacter2->motionOverride = 0xbf800000;
            }
            i10++;
        }
    }

    // void SetPacketReadBuffer(int, int): the read buffer and the packet buffers set up.
    DC_FUNCTION(0x125ae0, "SetPacketReadBuffer__Fii", void, SetPacketReadBuffer, (int a0, int a1))
    {
        World &w = world();
        w.readBuffer = CDataAlloc_1_1690000_Alloc64(0x2ab080, a1);
        packetWorkBuffer().base = 0;
        packetWorkBuffer().size = 2048;
        w.workBuffer = 0x1c74990;
        Pointer<CDataAlloc2>(w.workBuffer)->used = 0;
        printf(int(0x298d88), int(dataAllocCount().count), 1690000);
    }

    // void EdInitVilager(VILLAGER_INFO *, CEditGround *, ...): the town's villagers loaded and placed.
    DC_FUNCTION(0x185f40, "EdInitVilager__FP13VILLAGER_INFOP11CEditGroundP1", void, EdInitVilager, (int a0, int a1, int a2))
    {
        Frame<0x140> frame;
        int readBuffer = world().readBuffer;
        if (a2)
            readBuffer = a2;
        int i = 0;
        for (;;)
        {
            if (i >= 10)
                return;
            loopTurned();
            Pointer<VillagerInfo> villagerInfo(a0 + i * 144);
            int n = (i << 2) + (frame + 0) + 128;
            *Pointer<uint32_t>(n) = villagerInfo.address;
            villagerInfo->placed = 0;
            int n2 = i * 33;
            int n3 = n2 * 160;
            int n4 = n3 + 0x1d25b90;
            CNPCharacter_Initialize(n4);
            Member(CNPCharacter, textureGroup, uint32_t(n3 + 0x1d2701c)) = i + 54;
            int n5 = *Pointer<uint32_t>(n);
            strcpy(n4 + 5192, n5);
            GetEditDataDir(frame + 0xf0);
            sprintf(int(frame + 0xb0), int(0x29b0a8), int(frame + 0xf0), n5);
            if (a2)
            {
                LoadFileBG(frame + 0xb0, readBuffer, frame + 0x13c);
                readBuffer += ((((int(Pointer<FileSize>(frame + 0x13c)->size) >> 6) + 1) << 6) >> 4) << 4;
            }
            else
                EdLoadVillager(n5, n4, 0x1d1b360);
            i++;
        }
    }

    // EdVillagerAppearMove(int, int, int): a leaf (no calls).
    DC_FUNCTION(0x185720, "EdVillagerAppearMove__Fiii", void, EdVillagerAppearMove, (int a0, int a1, int a2))
    {
        if (a0 < 0)
            return;
        if (a0 >= 16)
            return;
        int n = a0 * 12;
        if (a2 < int(Member(VillagerAppear, priority, uint32_t(n + 0x1d3cb64))))
            return;
        Member(VillagerAppear, moveTo, uint32_t(n + 0x1d3cb68)) = a1;
    }

    // RestoreVillagerInfo(VILLAGER_INFO *): a leaf (no calls).
    DC_FUNCTION(0x185780, "RestoreVillagerInfo__FP13VILLAGER_INFO", void, RestoreVillagerInfo, (int a0))
    {
        int i = 0;
        for (;;)
        {
            if (i >= 10)
                return;
            loopTurned();
            int n = i * 144;
            int i2 = n + 0x1d3cc20;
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
            i++;
        }
    }

    // EdSelectVillager(VILLAGER_INFO *, float, EDIT_MAP_INFO *): it calls EdInitVillagerTable, EdGetTime.
    DC_FUNCTION(0x1857e0, "EdSelectVillager__FP13VILLAGER_INFOfP13EDIT_MAP_INFO", void, EdSelectVillager, (Pointer<VillagerInfo> a0, Float a1, int a2))
    {
        int i, i2, i3, state, i4, table, state2, n, i5, i6;
        int n2, chosen, n3, i7, i8, i9, i10, chosen2, moveTo, i11;
        int i12;
        Quad quad, quad2;
        Pointer<VillagerAppear> villagerAppear;
        EdInitVillagerTable(a1, a2);
        EdGetTime(a1);
        for (i = 0; turn(i < 10); i++)
            Element(VillagerControl, chosen, uint32_t((i << 2) + 0x1d3cb30)) = -1;
        i2 = 0;
        for (i3 = 0; turn(i3 < 16 && i2 < 6); i3++)
        {
            state = Pointer<VillagerAppear>(i3 * 12 + 0x1d3cb60)->state;
            if (state == 4 || state == 2)
            {
                Element(VillagerControl, chosen, uint32_t((i2 << 2) + 0x1d3cb30)) = i3;
                i2++;
            }
        }
        for (i4 = 0; turn(i4 < 10 && i2 < 6); i4++)
        {
            table = Element(VillagerControl, table, uint32_t((i4 << 2) + 0x1d3cb00));
            if (table < 0)
                break;
            state2 = Pointer<VillagerAppear>(table * 12 + 0x1d3cb60)->state;
            if (state2 != 3 && state2 != 1)
            {
                n = 0;
                i5 = 0;
                for (;;)
                {
                    if (i5 >= i2)
                        goto L1;
                    loopTurned();
                    if (Element(VillagerControl, chosen, uint32_t((i5 << 2) + 0x1d3cb30)) == table)
                        break;
                    i5++;
                }
                n = 1;
            L1:
                if (!n)
                {
                    Element(VillagerControl, chosen, uint32_t((i2 << 2) + 0x1d3cb30)) = table;
                    i2++;
                }
            }
        }
        for (i6 = 0; turn(i6 < 10); i6++)
        {
            n2 = (i6 << 2) + 0x1d3cb30;
            chosen = Element(VillagerControl, chosen, uint32_t(n2));
            if (chosen < 0)
                a0[i6].name[0] = 0;
            else
            {
                n3 = i6 * 144;
                i7 = a0.address + n3;
                i8 = chosen * 144 + a2 + 0x18400;
                i9 = 9;
                i10 = i7;
                do
                {
                    quad = *Pointer<Quad>(i8);
                    i8 += 16;
                    i9--;
                    *Pointer<Quad>(i10) = quad;
                    i10 += 16;
                } while (turn(i9 > 0));
                chosen2 = Element(VillagerControl, chosen, uint32_t(n2));
                villagerAppear = Pointer<VillagerAppear>(chosen2 * 12 + 0x1d3cb60);
                if (villagerAppear->state)
                {
                    moveTo = villagerAppear->moveTo;
                    if (moveTo >= 0)
                        Pointer<VillagerInfo>(n3 + a0.address)->walks = moveTo;
                }
                i11 = n3 + 0x1d3cc20;
                i12 = 9;
                do
                {
                    quad2 = *Pointer<Quad>(i7);
                    i7 += 16;
                    i12--;
                    *Pointer<Quad>(i11) = quad2;
                    i11 += 16;
                } while (turn(i12 > 0));
            }
        }
        if (i6 >= 9)
            return;
        a0[i6].name[0] = 0;
    }

    // EdCheckVillagerIn(int, VILLAGER_INFO *): it calls CEditPartsInfo::GetPartsInfo.
    DC_FUNCTION(0x185af0, "EdCheckVillagerIn__FiP13VILLAGER_INFO", int, EdCheckVillagerIn, (int a0, Pointer<VillagerInfo> a1))
    {
        if (a0 < 0 || a0 >= 16)
            return 0;
        int state = Pointer<VillagerAppear>(a0 * 12 + 0x1d3cb60)->state;
        if (state != 1)
        {
            if (state)
                return 0;
            for (int i = 0; turn(i < 10); i++)
            {
                if (a0 == Element(VillagerControl, chosen, uint32_t((i << 2) + 0x1d3cb30)))
                    return 0;
            }
        }
        int partsNo = a1->partsNo;
        if (partsNo < 0)
            return 1;
        int partsInfo = CEditPartsInfo_GetPartsInfo(0x1d19bf0, partsNo);
        if (!partsInfo)
            return 0;
        int partsEntry = a1->partsEntry;
        if (partsEntry < 0)
            return 0;
        if (!Member(EditPartPiece, got, uint32_t((partsEntry << 5) + partsInfo + 44)))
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
        int partsInfo = CEditPartsInfo_GetPartsInfo(0x1d19bf0, partsNo);
        if (!partsInfo)
            return 0;
        if (!CEditGround_GetPartsObject(a2, a1->partsNo))
            return 0;
        int partsEntry = a1->partsEntry;
        if (partsEntry < 0)
            return 0;
        if (!Member(EditPartPiece, got, uint32_t((partsEntry << 5) + partsInfo + 44)))
            return 0;
        return 1;
    }

    // GetRandomVillager(VILLAGER_INFO *): it calls rand.
    DC_FUNCTION(0x185d50, "GetRandomVillager__FP13VILLAGER_INFO", int, GetRandomVillager, (int a0))
    {
        Frame<0x50> frame;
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
            Pointer<VillagerInfo> villagerInfo(i5 * 144 + a0);
            if (!villagerInfo->placed && villagerInfo->name[0])
            {
                Pointer<GetRandomVillagerFrame>(frame + 0)->candidates[i4] = i5;
                i4++;
            }
        }
        if (i4 <= 0)
            return -1;
        int rand2 = rand();
        return Pointer<GetRandomVillagerFrame>(frame + 0)->candidates[rand2 % i4];
    }

    // GetRandomMoveVillager(VILLAGER_INFO *): it calls rand.
    DC_FUNCTION(0x185e40, "GetRandomMoveVillager__FP13VILLAGER_INFO", int, GetRandomMoveVillager, (int a0))
    {
        Frame<0x50> frame;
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
            Pointer<VillagerInfo> villagerInfo(i5 * 144 + a0);
            if (!villagerInfo->placed && villagerInfo->name[0] && villagerInfo->walks)
            {
                Pointer<GetRandomMoveVillagerFrame>(frame + 0)->candidates[i4] = i5;
                i4++;
            }
        }
        if (i4 <= 0)
            return -1;
        int rand2 = rand();
        return Pointer<GetRandomMoveVillagerFrame>(frame + 0)->candidates[rand2 % i4];
    }

    // EdInitVillagerOnOff(CNPCharacter *, VILLAGER_INFO *, CEditGround *): it calls CEditGround::GetPartsObject,
    // CEditPartsInfo::GetPartsInfo, CEditPartsInfo::CheckComplete, CEditPartsInfo::GetCompEvent.
    DC_FUNCTION(0x186360, "EdInitVillagerOnOff__FP12CNPCharacterP13VILLAGER_INFOP11CEditGround", void, EdInitVillagerOnOff, (int a0, int a1, int a2))
    {
        int i, n, partsNo, n2, n3, n4;
        Pointer<VillagerInfo> villagerInfo;
        Pointer<CNPCharacter> nPCharacter;
        Pointer<EditPartRecord> partsInfo;
        i = 0;
        for (;;)
        {
            if (i >= 10)
                return;
            loopTurned();
            villagerInfo = Pointer<VillagerInfo>(a1 + i * 144);
            if (villagerInfo->placed)
            {
                n = 0;
                partsNo = villagerInfo->partsNo;
                if (partsNo >= 0)
                {
                    n2 = i * 33;
                    nPCharacter = Pointer<CNPCharacter>(n2 * 160 + a0);
                    if (int(nPCharacter->talkInfo) >= 0)
                    {
                        nPCharacter->partsNo = partsNo;
                        if (!CEditGround_GetPartsObject(a2, villagerInfo->partsNo))
                            goto L1;
                        partsInfo = Pointer<EditPartRecord>(CEditPartsInfo_GetPartsInfo(0x1d19bf0, villagerInfo->partsNo));
                        if (int(partsInfo->inUse) > 0 && *Pointer<uint32_t>((villagerInfo->partsEntry << 5) + partsInfo.address + 44))
                            n = 1;
                        if (!CEditPartsInfo_CheckComplete(0x1d19bf0, villagerInfo->partsNo) || CEditPartsInfo_GetCompEvent(0x1d19bf0, villagerInfo->partsNo) || !villagerInfo->waitCompEvent)
                            goto L1;
                        n = 0;
                        goto L1;
                    }
                }
                n3 = i * 33;
                Pointer<CNPCharacter>(n3 * 160 + a0)->partsNo = partsNo;
                n = 1;
            L1:
                n4 = i * 33;
                Pointer<CNPCharacter>(n4 * 160 + a0)->homeReady = n;
            }
            i++;
        }
    }

    // CCollisionMDT::Initialize(): a leaf (no calls).
    DC_FUNCTION(0x125970, "Initialize__13CCollisionMDTFv", void, CCollisionMDT_Initialize, (Pointer<CCollisionMDT> self))
    {
        self->mdtData = 0;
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
        int n2 = 1;
        int i4 = 0;
        for (;;)
        {
            if (i4 >= i2)
                return i3;
            loopTurned();
            int n3 = *Pointer<uint8_t>(i2 - i4 + a0 - 1);
            int n4 = 0;
            if (n3 >= 48 && n3 < 58)
                n4 = n3 - 48;
            if (n3 >= 97 && n3 < 103)
                n4 = n3 - 87;
            if (n3 >= 65 && n3 < 71)
                n4 = n3 - 55;
            i3 += n4 * n2;
            n2 = n2 << 4;
            i4++;
        }
    }

    // SetFrameAttr(CFrame *, int): it calls htoi, SetFrameAttr.
    DC_FUNCTION(0x125ef0, "SetFrameAttr__FP6CFramei", void, SetFrameAttr, (Pointer<CFrame> a0, int a1))
    {
        Frame<0x40> frame;
        int n, n2, i, n3, n4, n5, code, code2, code3, n6;
        int n7;
        Pointer<CFrame> child;
        n = 1;
        a0->attr.scissor = 1;
        a0->attr.attrFloat = Float(150.0f).bits;
        n2 = a0.address + 280;
        if (!a0->name)
            n = 0;
        i = n2 + 1;
        do
        {
            n3 = int8_t(*Pointer<uint8_t>(i));
            if (!n3)
                break;
            if (n3 == 95 && int8_t(*Pointer<uint8_t>(i - 1)) == 95)
                goto L1;
            i++;
        } while (turn(true));
        n = 0;
    L1:
        while (turn(n))
        {
            n4 = int8_t(*Pointer<uint8_t>(i));
            if (!n4)
                break;
            if (n4 != 86 && n4 != 118)
            {
                if (n4 != 79 && n4 != 111)
                {
                    if (n4 != 84 && n4 != 116)
                    {
                        if (n4 != 66 && n4 != 98)
                        {
                            if (n4 != 77 && n4 != 109)
                            {
                                if (n4 != 83 && n4 != 115)
                                {
                                    if (n4 != 70 && n4 != 102)
                                    {
                                        if (n4 != 90 && n4 != 122)
                                        {
                                            if (n4 != 65 && n4 != 97)
                                            {
                                                if (n4 != 78 && n4 != 110)
                                                {
                                                    if (n4 == 67 || n4 == 99)
                                                    {
                                                        a0->attr.ownLight = 1;
                                                        a0->attr.ambientR = 0x43000000;
                                                        a0->attr.ambientG = 0x43000000;
                                                        a0->attr.ambientB = Float(128.0f).bits;
                                                        a0->attr.ambientA = 0x43000000;
                                                    }
                                                }
                                                else
                                                    a0->attr.scissor = 0;
                                            }
                                            else
                                            {
                                                Member(SetFrameAttrFrame, code[0], frame + 0x3c) = *Pointer<uint8_t>(i + 1);
                                                i += 2;
                                                n5 = frame + 0x3d;
                                                Member(SetFrameAttrFrame, code[1], uint32_t(n5)) = *Pointer<uint8_t>(i);
                                                Member(SetFrameAttrFrame, code[2], frame + 0x3e) = 0;
                                                code = int8_t(Member(SetFrameAttrFrame, code[0], frame + 0x3c));
                                                if (code >= 97 && code < 123)
                                                    Member(SetFrameAttrFrame, code[0], frame + 0x3c) = code - 32;
                                                code2 = int8_t(Member(SetFrameAttrFrame, code[1], uint32_t(n5)));
                                                if (code2 >= 97 && code2 < 123)
                                                    Member(SetFrameAttrFrame, code[1], uint32_t(n5)) = code2 - 32;
                                                code3 = int8_t(Member(SetFrameAttrFrame, code[0], frame + 0x3c));
                                                if (code3 == 80 && int8_t(Member(SetFrameAttrFrame, code[1], uint32_t(n5))) == 80)
                                                    a0->attr.blend = 1;
                                                else if (code3 == 78 && int8_t(Member(SetFrameAttrFrame, code[1], uint32_t(n5))) == 78)
                                                    a0->attr.blend = 65535;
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
                            n6 = int8_t(*Pointer<uint8_t>(i));
                            if (!n6)
                                i--;
                            else
                            {
                                if (n6 == 89 || n6 == 121)
                                    a0->attr.billboard = 2;
                                n7 = int8_t(*Pointer<uint8_t>(i));
                                if (n7 == 65 || n7 == 97)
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
        child = Pointer<CFrame>(a0->child);
        for (;;)
        {
            if (!child)
                return;
            loopTurned();
            SetFrameAttr(child, a1);
            child = Pointer<CFrame>(child->brother);
        }
    }

    // SetDataBuffer(CDataAlloc2<1> *, int): it calls CDataAlloc_1_1690000_::Alloc64.
    DC_FUNCTION(0x125a90, "SetDataBuffer__FP14CDataAlloc2<1>i", int, SetDataBuffer, (Pointer<CDataAlloc2> a0, int a1))
    {
        int n1_1690000_Alloc64 = CDataAlloc_1_1690000_Alloc64(0x2ab080, a1);
        a0->base = n1_1690000_Alloc64;
        a0->size = a1;
        a0->used = 0;
        return n1_1690000_Alloc64;
    }
}
