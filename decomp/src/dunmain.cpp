// The dungeon overlay's (DUN.BIN, module "dun") main unit draw (Draw_MainUnit): the lights kept (MGGetPLight,
// MGGetAmbient), a point light near the player while the dungeon's lamp is on (its frame 0x1DC2E90 found on the main
// character, the light's direction from the camera to it, 12 lower, its strength 5 x 100 / distance^2 at 10 at the
// nearest, its colour the lamp's level x (0.836, 0.977, 0.660, 0.5)), the ambient (outside events and the menu:
// 96, 96 and a pulse 96 + 96 sin(angle) while 0x2A35C0 is set, the status error's colour or the damage flash's when
// they apply, then unitAmbientAnime), the main character's texture animation and draw (and the companion's, when it
// has one and 0x1DC44D8 is set), the lights put back. The pulse's angle and its first-call byte left guest RAM for the
// native world (world.h: mainUnitPulse...): this routine is their only reader and writer. GameInit sets the dungeon
// up (its words: world.h: dun...). Bound as an overlay
// routine: while the title overlay is resident there, its own code runs.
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

    namespace
    {
        constexpr uint32_t kTextures = 0x1c75870, kMainChara = 0x1ea1d20, kLampFrame = 0x1dc2e90;
    }

    // void Draw_MainUnit(). Its frame: the point lights at sp + 0x40 and 0x80 (each a 4x4 matrix), their copies at
    // 0xC0 and 0x100, the light's direction at 0x160, the camera's position at 0x150, the frame's world position at
    // 0x170, its matrix at 0x180, the ambient at 0x1C0, the kept ambient at 0x1D0. s0 the frame, then sp + 0x164;
    // s1 sp + 0x168; f20 the strength (saved at sp + 0).
    DC_OVERLAY_FUNCTION(dun, 0x1dade10, "Draw_MainUnit__Fv", void, Draw_MainUnit, ())
    {
        Frame<0x1e0> frame;
        Pointer<DrawMainUnitFrame> drawMainUnitFrame(frame + 0x0);
        World &w = world();
        static constexpr uint32_t kColour[] = {0x3f560000, 0x3f7a0000, 0x3f290000, 0x3f000000};
        if (!btActStatus().charaOn && edEventInfo().npcDraw && edEventInfo().npcDrawShadow)
            return;
        MGGetPLight(frame + 0x40, frame + 0x80);
        sceVu0CopyMatrix(frame + 0xc0, frame + 0x40);
        sceVu0CopyMatrix(frame + 0x100, frame + 0x80);
        if (w.dunLampState)
        {
            int frame2 = CFrame_SearchFrame(shortAtraEffect().rootFrame, kLampFrame);
            sceVu0CopyMatrix(frame + 0x180, frame2 + 464);
            *Pointer<uint32_t>(frame + 0x140) = drawMainUnitFrame->unitMatrix.m30.bits;
            *Pointer<uint32_t>(frame + 0x144) = drawMainUnitFrame->unitMatrix.m31.bits;
            *Pointer<uint32_t>(frame + 0x148) = drawMainUnitFrame->unitMatrix.m32.bits;
            CFrame_GetWorldPosition(frame2, frame + 0x170, frame + 0x140);
            sceVu0CopyVector(frame + 0x150, w.dunMainChara + 544);
            drawMainUnitFrame->toUnit.x = drawMainUnitFrame->unitPos.x - drawMainUnitFrame->cameraPos.x;
            *Pointer<uint32_t>(frame + 0x164) = (drawMainUnitFrame->unitPos.y - drawMainUnitFrame->cameraPos.y - 12.0f).bits;
            *Pointer<uint32_t>(frame + 0x168) = (drawMainUnitFrame->unitPos.z - drawMainUnitFrame->cameraPos.z).bits;
            Float x4 = drawMainUnitFrame->toUnit.x;
            Float f2 = asFloat(*Pointer<uint32_t>(frame + 0x164));
            Float f3 = asFloat(*Pointer<uint32_t>(frame + 0x168));
            Float dptofp2 = dptofp(sqrt(fptodp(x4 * x4 + f2 * f2 + f3 * f3)));
            if (dptofp2 <= 10.0f)
                dptofp2 = 10.0f;
            Float f4 = 5.0f * (100.0f / (dptofp2 * dptofp2));
            sceVu0Normalize(frame + 0x160, frame + 0x160);
            drawMainUnitFrame->toUnit.x *= f4;
            *Pointer<uint32_t>(frame + 0x164) = (asFloat(*Pointer<uint32_t>(frame + 0x164)) * f4).bits;
            *Pointer<uint32_t>(frame + 0x168) = (asFloat(*Pointer<uint32_t>(frame + 0x168)) * f4).bits;
            drawMainUnitFrame->toUnit.w = 0.0f;
            drawMainUnitFrame->lights.m03 = drawMainUnitFrame->toUnit.x;
            drawMainUnitFrame->lights.m13.bits = *Pointer<uint32_t>(frame + 0x164);
            drawMainUnitFrame->lights.m23.bits = *Pointer<uint32_t>(frame + 0x168);
            drawMainUnitFrame->lights.m33 = 0.0f;
            Float dunLampLevel = w.dunLampLevel;
            for (uint32_t n = 0; n < 4; n++)
                *Pointer<uint32_t>(frame + 0xb0 + 4 * n) = (Float::raw(kColour[int(n)]) * dunLampLevel).bits;
        }
        MGSetPLight(frame + 0x40, frame + 0x80);
        MGGetAmbient(frame + 0x1d0);
        MGGetAmbient(frame + 0x1c0);
        if (!w.dunEventMode && !btActStatus().keepAnimated)
        {
            if (w.dunPulseOn)
            {
                if (!w.mainUnitPulseStarted)
                {
                    w.mainUnitPulse = 0.0f;
                    w.mainUnitPulseStarted = 1;
                }
                Float mainUnitPulse = w.mainUnitPulse;
                if (mainUnitPulse < 3.1415927f)
                    w.mainUnitPulse = mainUnitPulse + 0.09817477f;
                else
                    w.mainUnitPulse = mainUnitPulse - 3.1415927f;
                drawMainUnitFrame->ambient.x = 96.0f;
                drawMainUnitFrame->ambient.y = 96.0f;
                drawMainUnitFrame->ambient.z = 96.0f + 96.0f * sinf(w.mainUnitPulse);
            }
            // The status error's colour, when one shows.
            if (BtStatusErrColorSet())
            {
                drawMainUnitFrame->ambient.x = w.statusColor.r;
                drawMainUnitFrame->ambient.y = w.statusColor.g;
                drawMainUnitFrame->ambient.z = w.statusColor.b;
            }
            Float setUnitDamageColor2 = setUnitDamageColor(0);
            if (128.0f != setUnitDamageColor2)
            {
                drawMainUnitFrame->ambient.x = setUnitDamageColor2;
                drawMainUnitFrame->ambient.y = setUnitDamageColor2;
                drawMainUnitFrame->ambient.z = setUnitDamageColor2;
                drawMainUnitFrame->ambient.w = 128.0f;
            }
            unitAmbientAnime(frame + 0x1c0);
        }
        MGSetAmbient(frame + 0x1c0);
        CTextureManager_ReloadTexture(TexManager, 0, 17);
        CCharacter_TextureAnime(CharaMain, 17);
        CCharacter_Draw.from(0x1dae1f4)(CharaMain);
        Pointer<CCharacter> dunPlayerChara = w.dunPlayerChara;
        if (dunPlayerChara && dunPlayerChara->rootFrame && btActStatus().weaponDrawn)
        {
            CTextureManager_ReloadTexture(TexManager, 0, 29);
            Pointer<CCharacter> dunPlayerChara2 = w.dunPlayerChara;
            callAt<void>(dunPlayerChara2->vtable->draw, int(dunPlayerChara2.address));
        }
        MGSetAmbient(frame + 0x1d0);
        sceVu0CopyMatrix(frame + 0x40, frame + 0xc0);
        sceVu0CopyMatrix(frame + 0x80, frame + 0x100);
        MGSetPLight(frame + 0x40, frame + 0x80);
    }

    // void GameInit(): the dungeon's set-up: the dungeon's words cleared, its data loaded (LoadData, waiting a frame
    // between the steps: wait_now_loading_vsync), the base textures and the start logo (LoadBaseTexture,
    // LoadStartLogo), the memory map dumped (a debug print), the floor, the camera, the party and its status, the
    // lamp (its level cleared: dunLampLevel), the units and their lists, the effects; the textures named
    // ("wepready", "stayframe", "shadow_buf": dunStayFrameTexture, dunShadowBufTexture). Its words left guest RAM for
    // the native world (world.h: dun...). It waits for frames: DC_OVERLAY_WAITS (the check runs it as "on").
    DC_OVERLAY_FUNCTION(dun, 0x1dac1c0, "GameInit__Fv", void, GameInit, ())
    {
        Frame<0x90> frame;
        Pointer<FileSize> fileSize(frame + 0x8c);
        World &w = world();
        w.dunClearedWord[1] = 0;
        w.dunPlayStarted = 0;
        w.dunAllDraw = 0;
        w.dunNumber = w.mainDungeon;
        w.dunStatus = Pointer<CDngStatusData>(CSaveData_GetDngStatus(w.saveDataPtr));
        CUserStatus_Init(w.dunStatus);
        if (btEventInfo().noStatusRecover != 1)
        {
            Pointer<CDngStatusData> dunStatus = w.dunStatus;
            for (int i = 0; turn(i < 6); i++)
            {
                dunStatus->hp[i] = uint16_t(dunStatus->hpMax[i]);
                dunStatus->statusErrors[i] = 0;
                dunStatus->statusTimers[i] = 0;
            }
            dunStatus->limitZone = -1;
        }
        w.dunStatus->dungeon = w.dunNumber;
        sceVu0CopyMatrix(main_light.address, ZeroMatrix.address);
        sceVu0CopyMatrix(main_lightcolor.address, def_lightcolor.address);
        sceVu0CopyVector(main_ambientlight.address, def_ambientlight.address);
        sceVu0CopyMatrix(sub_light.address, ZeroMatrix.address);
        sceVu0CopyMatrix(sub_lightcolor.address, def_lightcolor.address);
        sceVu0CopyVector(sub_ambientlight.address, def_ambientlight.address);
        InitializeDataBuffer();
        SetDataBuffer(MainModelBuffer, 38000);
        SetDataBuffer(MotionData, 10000);
        SetDataBuffer(CharaModelBuffer, 210000);
        SetDataBuffer(MasekiModelBuffer, 65000);
        SetDataBuffer(TextureData, 46000);
        SetDataBuffer(BtSystemScriptFileBuffer, 35000);
        SetDataBuffer(BtMesBuffer, 10500);
        SetDataBuffer(BtSteebMesBuffer, 3500);
        SetDataBuffer(BtStartLogoBuffer, 5000);
        SetDataBuffer(BtScriptWorkBuffer, 100000);
        for (int i = 0; turn(i < 6); i++)
            SetDataBuffer(BtItemCashArea + i * 4, 2501);
        for (int i = 0; turn(i < 16); i++)
            SetDataBuffer(MonstorScriptBuffer + i, 1875);
        SetDataBuffer(MapModelBuffer, 688000);
        SetPacketReadBuffer(37700, 280000);
        w.dunDataBuffer = w.readBuffer;
        CCameraFollow_SetDistance(MainCamera_3, 60.0f);
        CCameraFollow_SetHeight(MainCamera_3, 0.0f);
        CCameraFollow_SetFollow(MainCamera_3, 0.0f, 0.0f, 0.0f);
        CCameraFollow_Step(MainCamera_3, 10);
        CCamera_SetSpeed(MainCamera_3, 8.0f);
        CCameraFollow_FollowOn(MainCamera_3);
        CCameraFollow_SetDistance(SubCamera, 60.0f);
        CCameraFollow_SetHeight(SubCamera, 0.0f);
        CCameraFollow_SetFollow(SubCamera, 0.0f, 0.0f, 0.0f);
        CCameraFollow_Step(SubCamera, 10);
        CCamera_SetSpeed(SubCamera, 8.0f);
        CCameraFollow_FollowOn(SubCamera);
        w.dunCamera = MainCamera_3.as<decomp::CCamera>();
        w.nowDngMap = MainDungeonMap;
        CDungeonMap_initalize(w.nowDngMap);
        CTextureAnime_Initialize(BtTexAnime, BtTexAnimeData, 96);
        for (int i = 0; turn(i < 64); i++)
        {
            DngEventMan->events[i].name[0] = 0;
            DngEventMan->events[i].word20 = -1;
            DngEventMan->events[i].partsId = -1;
            DngEventMan->events[i].active = 0;
            DngEventMan->events[i].used = 0;
        }
        for (int i = 0; turn(i < 96); i++)
        {
            DngEventMan->slots[i].event = nullptr;
            DngEventMan->slots[i].active = 0;
            DngEventMan->slots[i].used = 0;
            DngEventMan->slots[i].word30 = 0;
            DngEventMan->slots[i].word3C = -1;
        }
        w.dunEventMan = DngEventMan.address;
        w.dunMapCalc = 0;
        for (int i = 0; turn(i < 12); i++)
        {
            callAt<void>(g_DranMapField->models[i].vtable->initialize, int(AddressOf(g_DranMapField, models[i]).address));
            Element(DranMapField, colFrames, uint32_t(AddressOf(Chara_3 + 3, texAnime.current[i + 21]).address)) = nullptr;
            Element(DranMapField, pieceStates, uint32_t(AddressOf(Chara_3 + 3, texAnime.frames[i + 9]).address)) = 3;
        }
        dranMapField().modelCount = 0;
        dranMapField().colCount = 0;
        w.nowDranMapField = g_DranMapField;
        w.dunCollision = CColData.as<CCollisionData>();
        for (int i = 0; turn(i < 12); i++)
            ShotData->active[i] = 0;
        w.dunShots = ShotData;
        healEffect().busy = 0;
        WaterSplash_Init();
        for (int i = 0; turn(i < 5); i++)
            CSHOT_EFFECT_Initialize(ShotEffect + i * 41312);
        w.dunMonsterData = ShotEffect.as<CShotEffectPack>();
        for (int i = 0; turn(i < 5); i++)
            CSHOT_EFFECT_Initialize(MasekiEffect + i * 41312);
        for (int i = 0; turn(i < 16); i++)
        {
            OzumondShot->power[i] = 1;
            OzumondShot->age[i] = 0;
        }
        for (int i = 0; turn(i < 64); i++)
        {
            *Pointer<uint32_t>(AddressOf(g_OzumondFire, gap000[i * 4 + 2560]).address) = 1;
            *Pointer<uint32_t>(AddressOf(g_OzumondFire, gap000[i * 4 + 3072]).address) = -1;
        }
        ozumondFire().firstFlame = 0;
        w.btEscapeShown = 0;
        CHitMark_Initialize(WeaponCrashEffect);
        for (int i = 0; turn(i < 16); i++)
        {
            int n = i * 17;
            CHitMark_Initialize(HitMark + n * 96);
        }
        for (int i = 0; turn(i < 16); i++)
            *(OzumondShotEffect + (i * 4 + 256)).as<uint32_t>() = -1;
        w.dunSeStopped = 0;
        for (int i = 0; turn(i < 32); i++)
        {
            *(HitValue + (i * 96 + 92)).as<uint32_t>() = 0;
            *(HitValue + (i * 96 + 16)).as<uint32_t>() = 0;
        }
        w.dunHitValues = HitValue.address;
        mainMonstorUnit().baseModelCount = 0;
        mainMonstorUnit().currentUnit = 0;
        for (int i = 0; turn(i < 16); i++)
            MainMonstorUnit->allocs[i] = MonstorScriptBuffer + i;
        mainMonstorUnit().pendingEvent = -1;
        CMonstorUnit_CleanViewMonstor(MainMonstorUnit, 0);
        BtSetEventExtendTable();
        w.nowMonstorUnit = MainMonstorUnit;
        w.nowWeaponHave = g_WeaponHave.as<WeaponHave>();
        SetWeaponAttachStatus(w.nowWeaponHave);
        w.dunEventMode = 0;
        edEventInfo().projection = -1.0f;
        edEventInfo().screenFilter = 0;
        EdFadeInit();
        ClearGateKeyStack();
        CTextureManager_Initialize(TexManager, 16352);
        LoadBaseTexture();
        LoadFileMenuData(0x1dc2d78 /* "itempack.img" */, w.readBuffer);
        wait_now_loading_vsync();
        CTextureManager_EnterIMGFile(TexManager, w.readBuffer, -1, 0, 0);
        LoadFileMenuData(0x1dc2d88 /* "stayframe.img" */, w.readBuffer);
        wait_now_loading_vsync();
        CTextureManager_EnterFixTextureZ(TexManager, w.readBuffer);
        CMainItemModel_Initialize(g_mainItemModel);
        for (int i = 0; turn(i < 4); i++)
        {
            g_activeItem->itemIds[i] = -1;
            g_activeItem->slotModels[i] = -1;
        }
        activeItem().modelHandle = -1;
        activeItem().selectedSlot = 1;
        activeItem().modelMan = g_mainItemModel.address;
        BtSetActiveItemModel(w.readBuffer);
        btActStatus().attackRunning = 0;
        btActStatus().lastMotion = -1;
        btActStatus().lastMotion2 = -1;
        btActStatus().motion = 0;
        btActStatus().jumping = 0;
        btActStatus().gauge = 100.0f;
        btActStatus().ozumondPending = 0;
        btActStatus().gaugeFullBlink = 0;
        btActStatus().hitRecover = 0;
        btActStatus().attackGuard = 0;
        btActStatus().shadowOn = 1;
        btActStatus().weaponDrawn = 1;
        btActStatus().effectStarted = 0;
        btActStatus().word60 = 0;
        btActStatus().padOn = 1;
        btActStatus().half66 = 1;
        btActStatus().pushed = 0;
        btActStatus().word6C = 0;
        btActStatus().attackProtect = 0;
        btActStatus().frozen = 0;
        btActStatus().keepAnimated = 0;
        btActStatus().inHealZone = 0;
        btActStatus().attackKind = 0;
        btActStatus().ozumondPending = 0;
        btActStatus().comboTimer = 10;
        btActStatus().charaChanged = 0;
        btActStatus().comboWindow = 0;
        btActStatus().comboQueued = 0;
        btActStatus().lungeX = 0.0f;
        btActStatus().lungeY = 0.0f;
        btActStatus().lungeZ = 0.0f;
        btActStatus().lungeW = 0.0f;
        btActStatus().lungeSpeed = 0.0f;
        btActStatus().lungeDecay = 0.0f;
        btActStatus().hurtFrames = 0;
        btActStatus().hurtShake = 0;
        btActStatus().sinceAttack = 3600;
        btActStatus().shakeFrames = 0;
        btActStatus().camFastFrames = 0;
        btActStatus().bombWait = 0;
        btActStatus().gaugeGainBlock = 0;
        edEventInfo().npcDraw = 1;
        edEventInfo().npcDrawShadow = 1;
        w.dunInitState = 2;
        w.dunFloorKeep = 0;
        w.dunClearedWord[2] = 0;
        CDispCtrl_FadeInit(DispFade, 128.0f);
        CDispCtrl_FadeInStart(DispFade, 1.0f);
        int languageCode = w.languageCode;
        if (languageCode != 1 && !languageCode)
        {
            w.dunActionButton = 32;
            w.dunMenuButton = 64;
        }
        else
        {
            w.dunActionButton = 64;
            w.dunMenuButton = 32;
        }
        ClsMes_Preset(DngMes1, 1);
        dngMes1().endCursor = 0;
        dngMes1().centerText = 1;
        dngMes1().fontTexture = 26;
        dngMes1().fitToText = 1;
        dngMes1().maxCols = 15;
        dngMes1().maxRows = 3;
        dngMes1().x = 48;
        dngMes1().y = 368;
        dngMes1().cellW = 11;
        dngMes1().cellH = 22;
        dngMes1().frameStyle = 0;
        dngMes1().glyphBuf = MesWinTexBuff_01.address;
        ClsMes_Preset(DngMes2, 1);
        dngMes2().endCursor = 0;
        dngMes2().centerText = 1;
        dngMes2().fontTexture = 26;
        dngMes2().fitToText = 0;
        dngMes2().maxCols = 15;
        dngMes2().maxRows = 3;
        dngMes2().x = 320;
        dngMes2().y = 346;
        dngMes2().cellW = 11;
        dngMes2().cellH = 22;
        dngMes2().glyphBuf = MesWinTexBuff_02.address;
        dngMesStb().cols = 70;
        dngMesStb().rows = 10;
        dngMesStb().lineCount = 0;
        dngMesStb().textWidthPx = 0;
        dngMesStb().textHeightPx = 0;
        dngMesStb().fade = 0.0f;
        dngMesStb().fadeIn = 1;
        dngMesStb().textSpeed = dngMesStb().textSpeedNormal;
        dngMesStb().pageEnd = 0;
        dngMesStb().shownChars = 0.0f;
        dngMesStb().entriesDone = 0;
        dngMesStb().pageStart = 0;
        dngMesStb().pageLast = 0;
        ClsMes_InitMesWinTbl(DngMesStb);
        dngMesStb().clutDefault = dngMesStb().clutNow;
        dngMesStb().waitFrames = 0;
        dngMesStb().pageFrames = 0;
        dngMesStb().pageAutoFrames = 0;
        dngMesStb().mesId = -1;
        dngMesStb().alpha = 128;
        for (int i = 0; turn(i < 10); i++)
            DngMesStb->textVars[i] = -1;
        for (int i = 0; turn(i < 8); i++)
            DngMesStb->numbers[i] = 0;
        dngMesStb().number = 0;
        dngMesStb().numberSigned = 0;
        dngMesStb().numberZero = 1;
        dngMesStb().numberNarrow = 0;
        dngMesStb().extraW = -1;
        dngMesStb().extraH = -1;
        dngMesStb().cursorLine = -1;
        dngMesStb().cursorY = 0;
        dngMesStb().cursorOnly = 0;
        for (int i = 0; turn(i < 10); i++)
        {
            DngMesStb->lines[i].x = -1;
            DngMesStb->lines[i].y = -1;
        }
        ClsMes_Preset(DngMesStb, 4);
        dngMesStb().maxCols = 21;
        dngMesStb().maxRows = 4;
        dngMesStb().textSpeed = 1.0f;
        dngMesStb().textSpeedNormal = 1.0f;
        dngMesStb().fadeStep = 1.0f;
        dngMesStb().endCursor = 0;
        dngMesStb().fontTexture = 26;
        dngMesStb().tailOn = 0;
        dngMesStb().clutDefault = Color2Clut(0x80bfbfbf) & 255;
        dngMesStb().maxCols = 15;
        dngMesStb().cellW = 12;
        dngMesStb().cellH = 24;
        dngMesStb().glyphBuf = MesWinTexBuff_11.address;
        btEventMes0().cellW = 12;
        btEventMes0().cellH = 20;
        btEventMes0().maxCols = 21;
        btEventMes0().maxRows = 4;
        btEventMes0().textSpeed = 0.3f;
        btEventMes0().textSpeedNormal = 0.3f;
        btEventMes0().fontTexture = 26;
        btEventMes0().frameStyle = 0;
        btEventMes0().endCursor = 0;
        btEventMes0().centerText = 1;
        btEventMes0().fadeStep = 0.1f;
        btEventMes0().endCursor = 1;
        btEventMes0().glyphBuf = MesWinTexBuff_01.address;
        btEventMes1().maxCols = 22;
        btEventMes1().maxRows = 5;
        btEventMes1().cellW = 12;
        btEventMes1().cellH = 24;
        btEventMes1().textSpeed = 0.3f;
        btEventMes1().textSpeedNormal = 0.3f;
        btEventMes1().fontTexture = 26;
        btEventMes1().frameStyle = 0;
        btEventMes1().endCursor = 0;
        btEventMes1().centerText = 1;
        btEventMes1().fadeStep = 0.1f;
        btEventMes1().endCursor = 1;
        btEventMes1().glyphBuf = MesWinTexBuff_02.address;
        int n = btMesBuffer().base + (btMesBuffer().used << 4);
        sprintf(int(frame + 0x20), int(0x1dc2da0 /* "dun/message/ww_mes/dunmsd00_%d.mes" */), int(w.languageCode));
        LoadFile(frame + 0x20, n, fileSize);
        wait_now_loading_vsync();
        ClsMes_SetBuff(DngMes1, n);
        ClsMes_SetBuff(DngMes2, n);
        MonsterNameInit(DngMes2, n, MesWinTexBuff_02);
        ClsMes_SetBuff(BtEventMes0, n);
        CDataAlloc2_1_Alloc(BtMesBuffer, (((fileSize->size >> 6) + 1) << 6) >> 4);
        CDataAlloc2_1_Align64(BtMesBuffer);
        int n2 = btMesBuffer().base + (btMesBuffer().used << 4);
        sprintf(int(frame + 0x20), int(0x1dc2dd0 /* "dun/message/ww_mes/font18_%d.mes" */), int(w.languageCode));
        LoadFile(frame + 0x20, n2, fileSize);
        wait_now_loading_vsync();
        ClsMes_SetBuff(BtEventMes1, n2);
        CDataAlloc2_1_Alloc(BtMesBuffer, (((fileSize->size >> 6) + 1) << 6) >> 4);
        CDataAlloc2_1_Align64(BtMesBuffer);
        int n3 = btMesBuffer().base + (btMesBuffer().used << 4);
        LoadFile(0x1dc2e00 /* "meswin/system14e.bin" */, n3, fileSize);
        wait_now_loading_vsync();
        CDataAlloc2_1_Alloc(BtMesBuffer, (fileSize->size >> 4) + 1);
        ClsMes_SetBuff_system(DngMes1, w.systemMesEntry);
        ClsMes_SetBuff_system(DngMes2, w.systemMesEntry);
        ClsMes_SetBuff_system(BtEventMes0, n3);
        ClearSystemMes();
        dngMessMan().messageId = -1;
        dngMessMan().framesLeft = 0;
        dngMessMan().pending = 1;
        w.dunLockTarget = -1;
        w.dunLockTarget2 = -1;
        CCharacter_Initialize(MainWeapon);
        CCharacter_Initialize(DefaultWeapon);
        CCharacter_Initialize(CrashWeapon);
        for (int i = 0; turn(i < 32); i++)
            g_CWeaponFx->words490[i] = 0;
        weaponFx().colorR2 = 64;
        weaponFx().colorR = 64;
        weaponFx().colorG2 = 64;
        weaponFx().colorG = 64;
        weaponFx().colorB2 = 64;
        weaponFx().colorB = 64;
        weaponFx().glowR2 = 6;
        weaponFx().glowR = 6;
        weaponFx().glowG2 = 6;
        weaponFx().glowG = 6;
        weaponFx().glowB2 = 6;
        weaponFx().glowB = 6;
        weaponFx().word520 = 0;
        weaponFx().word524 = 0;
        for (int i = 0; turn(i < 4); i++)
            CWeaponElement_Initialize(CWeaponElFx + i * 1984);
        SndSetReadBuffer(w.readBuffer);
        if (edEventInfo().mapJumpBgmPlay)
        {
            SndBgmLoad(w.dunNumber + 100);
            SndBgmPlay(0);
        }
        SndSoundLoad(w.dunNumber + 100);
        if (w.dunNumber == 6)
            SndSePlay(61, 0, 0);
        if (!w.dunNumber)
        {
            SndSePlay(61, 0, 0);
            SndSePlay(53, 0, 0);
        }
        if (w.dunNumber == 2)
            SndSePlay(65, 0, 0);
        if (w.dunNumber >= 3)
            SndSePlay(66, 0, 0);
        SndAmbientPlay(0);
        SndAmbientSetVol(0);
        BtBattleMusic_Init();
        LoadData_dun();
        LoadStartLogo(w.dunNumber);
        initBlendCnt(8, 1.0f);
        w.dunLampState = 0;
        w.dunLampLevel = 0.0f;
        w.dunMiniFlag = 0;
        w.dunHudFlag3 = 0;
        w.dunHudFlag2 = 0;
        w.dunHudFlag4 = 0;
        w.dunHudFlag = 0;
        w.btSmallBoxShown = 0;
        w.btBigBoxShown = 0;
        w.btGateKeyShown = 0;
        w.dunPaused = 0;
        w.dunBattleTold = 0;
        int dunNumber = w.dunNumber;
        if (Pointer<CDngStatusData>(dunNumber + w.dunStatus.address)->deepestFloors[0] == -1)
            BtAtraListMake(dunNumber);
        w.dunStatus->word8B08 = 0;
        w.dunStatus->pickUpShown = 0;
        w.dunSelectChara = w.dunStatus->chara;
        w.dunFloorTitleStep = 32;
        BtStatusAlarmInit();
        for (int i = 0; turn(i < 3); i++)
            CItemBombEffect_Initialize(CBomb_2 + i * 192);
        w.dunBombEffects = 0x1effed0;
        shockWave().active = 0;
        w.dunBombLight = g_ShockWave.as<CShockWave>();
        bombInfo().aiming = 0;
        w.dunMenuOpen = 0;
        btActStatus().charaOn = 1;
        w.dunEyeCameraOn = 0;
        w.dunItemSlot = 1;
        w.dunLockOn = -1;
        w.dunLockOn2 = 0;
        if (w.dunStatus->minimapMode != 3)
        {
            w.dunMiniMapStatus = 1;
            w.dunMiniMapSaved = 1;
        }
        else
        {
            w.dunMiniMapStatus = 0;
            w.dunMiniMapSaved = 0;
        }
        btActStatus().charaOn = 1;
        w.dunWeaponFlag = 0;
        w.dunSetWord = 1;
        RsetUnitAmbientAnime();
        CGamePad_AutoRepeatOff(GamePad);
        CGamePad_MenuModeOff(GamePad);
        w.dunTarget = 0;
        w.dunLockOnIndex = -1;
        enemyLifeGage().targetSet = 0;
        enemyLifeGage().barEnabled = 1;
        w.dunExitFloor = 0;
        w.dunExitDungeon = 0;
        w.dunClearedWord[0] = 0;
        w.dunWepReadyTexture = CTextureManager_GetTexture2(TexManager, 0x1dc2e18 /* "wepready" */, -1);
        w.dunStayFrameTexture = CTextureManager_GetTexture2(TexManager, 0x1dc2e28 /* "stayframe" */, -1);
        w.dunShadowBufTexture = CTextureManager_GetTexture2(TexManager, 0x1dc2e38 /* "shadow_buf" */, -1);
        sprintf(int(frame + 0x60), int(0x1dc2e48 /* "gatekey0%d" */), int(w.dunNumber + 1));
        w.dunFreeMapTexture = CTextureManager_GetTexture2(TexManager, frame + 0x60, -1);
        if (!w.dunFreeMapTexture)
            printf(int(0x1dc2e58 /* "******** ERR\n" */));
        BtMapJumpCashClear();
        w.nowDngMap->viewLevel = 4.0f;
        CDngStatusData_SetNowFloor(w.dunStatus, 0);
        w.dunStatus->lastFloor = -1;
        dbgMsg().texName = 0x1dc2e68 /* "dbgwork" */;
        dbgMsg().x = 32;
        dbgMsg().y = 80;
        dbgMsg().boxW = 256;
        dbgMsg().boxH = 224;
        dbgMsg().texAlpha = 96;
        DebugInfomationInit();
        EdDSetFont(DbgMsg);
        CStealItem_Initialize(StealItem, w.dunKaraModel);
        w.btItemIconLoaded = 0;
        w.dunCamSpeedSet = 0;
        w.dunMoveReset = 0;
        BtSystemScriptEventInfoInit();
        BtSystemScriptInit();
        BtSystemScriptLoad(w.dunNumber);
        MemoryMapDump();
        w.dunMenuMode = 1;
        btEventInfo().nextEvent = 100;
        btEventInfo().scriptReload = 0;
        w.dunMode = 400;
    }
    DC_OVERLAY_WAITS(dun, 0x1dac1c0);

    // void MainDraw(): one frame of the dungeon's drawing: the fog, the background colour and the ambient
    // (MGSetFogParm, MGSetBGColor, MGSetAmbient), the floor's map and its parts, the party and the units
    // (CCharacter::Draw, CMotionModel::Draw), the shots and the hit marks; the minigames' models while shown (the gate
    // key, the escape, the Atla short get, the small and big treasure boxes: btGateKeyShown, btEscapeShown,
    // btAtraShortStarted, btSmallBoxShown, btBigBoxShown, the item btItemModel), four parts spinning (dunDrawSpin,
    // function statics within pi or 2 pi), the lamp (dunLampState), the 2D sprites (set2DSprite after
    // CTextureManager::ReloadTexture: the active weapon and items, the "wepready" texture: dunWepReadyTexture), the
    // message windows, the fade. Like the original it calls the MG library's GS register setters (MGSetGsZBUF,
    // MGSetGsALPHA) through the guest code; nothing here adds a GS use. Its words left guest RAM for the native world
    // (world.h: dun..., bt...).
    DC_OVERLAY_FUNCTION(dun, 0x1dae2a0, "MainDraw__Fv", void, MainDraw_dun, ())
    {
        Frame<0x6a0> frame;
        Pointer<DunMainDrawFrame> dunMainDrawFrame(frame + 0x0);
        Pointer<IntRect> intRect(frame + 0x150);
        Pointer<FVector> vector(frame + 0x190);
        Pointer<FVector> vector2(frame + 0x1b0);
        Pointer<FVector> vector3(frame + 0x1f0);
        Pointer<FVector> vector4(frame + 0x220);
        Pointer<IntRect> intRect2(frame + 0x240);
        Pointer<IntRect> intRect3(frame + 0x250);
        Pointer<IntRect> intRect4(frame + 0x260);
        Pointer<IntRect> intRect5(frame + 0x270);
        Pointer<IntRect> intRect6(frame + 0x280);
        Pointer<IntRect> intRect7(frame + 0x290);
        Pointer<IntRect> intRect8(frame + 0x2a0);
        Pointer<IntRect> intRect9(frame + 0x2b0);
        Pointer<IntRect> intRect10(frame + 0x2c0);
        Pointer<IntRect> intRect11(frame + 0x2d0);
        Pointer<IntRect> intRect12(frame + 0x2e0);
        Pointer<IntRect> intRect13(frame + 0x2f0);
        Pointer<IntRect> intRect14(frame + 0x300);
        Pointer<IntRect> intRect15(frame + 0x310);
        Pointer<IntRect> intRect16(frame + 0x320);
        Pointer<IntRect> intRect17(frame + 0x330);
        Pointer<IntRect> intRect18(frame + 0x340);
        Pointer<IntRect> intRect19(frame + 0x350);
        Pointer<IntRect> intRect20(frame + 0x360);
        Pointer<IntRect> intRect21(frame + 0x370);
        Pointer<IntRect> intRect22(frame + 0x380);
        Pointer<IntRect> intRect23(frame + 0x390);
        Pointer<IntRect> intRect24(frame + 0x3a0);
        Pointer<IntRect> intRect25(frame + 0x3b0);
        Pointer<IntRect> intRect26(frame + 0x3c0);
        Pointer<IntRect> intRect27(frame + 0x3d0);
        Pointer<IntRect> intRect28(frame + 0x3e0);
        Pointer<IntRect> intRect29(frame + 0x3f0);
        Pointer<IntRect> intRect30(frame + 0x400);
        Pointer<IntRect> intRect31(frame + 0x410);
        Pointer<IntRect> intRect32(frame + 0x420);
        Pointer<IntRect> intRect33(frame + 0x430);
        Pointer<IntRect> intRect34(frame + 0x440);
        Pointer<IntRect> intRect35(frame + 0x450);
        Pointer<IntRect> intRect36(frame + 0x460);
        Pointer<IntRect> intRect37(frame + 0x470);
        Pointer<IntRect> intRect38(frame + 0x480);
        Pointer<IntRect> intRect39(frame + 0x490);
        Pointer<IntRect> intRect40(frame + 0x4a0);
        Pointer<IntRect> intRect41(frame + 0x4b0);
        Pointer<IntRect> intRect42(frame + 0x4c0);
        Pointer<IntRect> intRect43(frame + 0x4d0);
        Pointer<IntRect> intRect44(frame + 0x4e0);
        Pointer<IntRect> intRect45(frame + 0x4f0);
        Pointer<IntRect> intRect46(frame + 0x500);
        Pointer<IntRect> intRect47(frame + 0x510);
        Pointer<IntRect> intRect48(frame + 0x520);
        Pointer<IntRect> intRect49(frame + 0x530);
        Pointer<IntRect> intRect50(frame + 0x540);
        Pointer<IntRect> intRect51(frame + 0x550);
        Pointer<IntRect> intRect52(frame + 0x560);
        Pointer<IntRect> intRect53(frame + 0x570);
        Pointer<IntRect> intRect54(frame + 0x580);
        Pointer<IntRect> intRect55(frame + 0x590);
        Pointer<IntRect> intRect56(frame + 0x5a0);
        Pointer<IntRect> intRect57(frame + 0x5b0);
        Pointer<IntRect> intRect58(frame + 0x5c0);
        Pointer<IntRect> intRect59(frame + 0x5d0);
        Pointer<IntRect> intRect60(frame + 0x5e0);
        Pointer<IntRect> intRect61(frame + 0x5f0);
        Pointer<IntRect> intRect62(frame + 0x600);
        Pointer<IntRect> intRect63(frame + 0x610);
        Pointer<IntRect> intRect64(frame + 0x620);
        Pointer<IntRect> intRect65(frame + 0x630);
        Pointer<GsTex0Reg> gsTex0Reg(frame + 0x688);
        Pointer<GsAlphaFields> gsAlphaFields(frame + 0x690);
        Pointer<GsZbufFields> gsZbufFields(frame + 0x698);
        World &w = world();
        edEventInfo().playerTexAnime = 0;
        CCamera_GetPos(w.dunCamera, frame + 0x90);
        CCamera_GetCameraMatrix(w.dunCamera, frame + 0x50);
        sceVu0UnitMatrix(frame + 0xe0);
        sceVu0MulMatrix(frame + 0xa0, frame + 0xe0, frame + 0x50);
        MGSetViewMatrix2(frame + 0xa0, frame + 0x90);
        SndSetCamera(w.dunCamera);
        if (!w.dunAllDraw)
        {
            if (w.btItemIconLoaded)
            {
                CTextureManager_ReloadTexture(TexManager, 0, 40);
                DngActiveItemTextureCopy();
                DngActiveWeaponTextureCopy();
                w.btItemIconLoaded = 0;
            }
            EdFadeInOut();
            return;
        }
        if (!w.dunMapCalc)
        {
            MGSetPLight(main_light, main_lightcolor);
            MGSetAmbient(main_ambientlight);
            int dunBgColour = w.dunBgColour[0];
            Float f2;
            if (dunBgColour >= 0)
                f2 = Float(dunBgColour);
            else
            {
                Float f3 = Float(int((uint32_t(dunBgColour) >> 1) | (dunBgColour & 1)));
                f2 = f3 + f3;
            }
            int dunBgColour2 = w.dunBgColour[1];
            Float f3;
            if (dunBgColour2 >= 0)
                f3 = Float(dunBgColour2);
            else
            {
                Float f4 = Float(int((uint32_t(dunBgColour2) >> 1) | (dunBgColour2 & 1)));
                f3 = f4 + f4;
            }
            int dunBgColour3 = w.dunBgColour[2];
            Float f4;
            if (dunBgColour3 >= 0)
                f4 = Float(dunBgColour3);
            else
            {
                Float f5 = Float(int((uint32_t(dunBgColour3) >> 1) | (dunBgColour3 & 1)));
                f4 = f5 + f5;
            }
            MGSetBGColor2(f2, f3, f4, 128.0f);
            MGSetFogParm(mainFogRate().fogNear, mainFogRate().fogFar, w.dunFogColour[0], w.dunFogColour[1], w.dunFogColour[2], mainFogRate().fogParam2, mainFogRate().fogParam3);
        }
        else
        {
            MGSetPLight(sub_light, sub_lightcolor);
            MGSetAmbient(sub_ambientlight);
            int dunBgColour2 = w.dunBgColour2[0];
            Float f2;
            if (dunBgColour2 >= 0)
                f2 = Float(dunBgColour2);
            else
            {
                Float f3 = Float(int((uint32_t(dunBgColour2) >> 1) | (dunBgColour2 & 1)));
                f2 = f3 + f3;
            }
            int dunBgColour22 = w.dunBgColour2[1];
            Float f3;
            if (dunBgColour22 >= 0)
                f3 = Float(dunBgColour22);
            else
            {
                Float f4 = Float(int((uint32_t(dunBgColour22) >> 1) | (dunBgColour22 & 1)));
                f3 = f4 + f4;
            }
            int dunBgColour23 = w.dunBgColour2[2];
            Float f4;
            if (dunBgColour23 >= 0)
                f4 = Float(dunBgColour23);
            else
            {
                Float f5 = Float(int((uint32_t(dunBgColour23) >> 1) | (dunBgColour23 & 1)));
                f4 = f5 + f5;
            }
            MGSetBGColor2(f2, f3, f4, 128.0f);
            MGSetFogParm(subFogRate().fogNear, subFogRate().fogFar, w.dunFogColour2[0], w.dunFogColour2[1], w.dunFogColour2[2], subFogRate().fogParam2, subFogRate().fogParam3);
        }
        if (w.btItemIconLoaded)
        {
            CTextureManager_ReloadTexture(TexManager, 0, 40);
            DngActiveItemTextureCopy();
            DngActiveWeaponTextureCopy();
            w.btItemIconLoaded = 0;
        }
        CTextureManager_ReloadTexture(TexManager, 0, 3);
        CTextureAnime_TexAnime(BtTexAnime, 3);
        CDungeonMap_DrawBGModel(w.nowDngMap, w.dunCamera);
        CDungeonMap_DrawDummyModel(w.nowDngMap, w.dunCamera);
        Pointer<DngMap> nowDngMap = w.nowDngMap;
        if (nowDngMap->mapNumber == 1)
            CDungeonMap_DrawMap(nowDngMap, w.dunCamera, w.dunMainChara);
        else
            CDungeonMap_DrawMapFreeStyle(nowDngMap);
        CDranMapField_Draw(w.nowDranMapField);
        int btSmallBoxShown = w.btSmallBoxShown;
        if (!btSmallBoxShown && !w.btBigBoxShown)
        {
            sceVu0CopyVector(frame + 0x120, w.dunMainChara + 544);
            CDungeonMap_DrawItemBox(w.nowDngMap, frame + 0x120);
        }
        else
        {
            if (btSmallBoxShown)
                CMotionModel_Draw(g_itemOpenSmall);
            if (w.btBigBoxShown)
                CMotionModel_Draw(g_itemOpenBig);
        }
        if (w.dunEventMode)
        {
            *Pointer<Quad>(frame + 0x130) = *Pointer<Quad>(0x1dc2750);
            DepthOfField(frame + 0x130, 3, 64, 0);
        }
        if (!w.dunLampState)
        {
            CTextureManager_ReloadTexture(TexManager, 0, 22);
            sceVu0CopyVector(frame + 0x140, w.dunMainChara + 544);
            CDungeonMap_DrawAtraBoll(w.nowDngMap, frame + 0x140);
        }
        Draw_MainUnitShadow();
        if (btActStatus().charaOn && edEventInfo().npcDraw)
            Draw_MainUnit();
        if (!w.dunHudFlag2 && !w.dunEventMode)
            CMonstorUnit_DrawMonstor(w.nowMonstorUnit);
        if (w.dunWeaponFlag)
        {
            CTextureManager_ReloadTexture(TexManager, 0, 17);
            if (w.dunStatus->chara == 1)
                CCharacter_Draw(CharaHand);
            Pointer<CCharacter> dunPlayerChara = w.dunPlayerChara;
            if (dunPlayerChara && w.dunStatus->chara == 1 && dunPlayerChara->rootFrame && btActStatus().weaponDrawn)
            {
                CTextureManager_ReloadTexture(TexManager, 0, 29);
                Pointer<CCharacter> dunPlayerChara2 = w.dunPlayerChara;
                callAt<void>(dunPlayerChara2->vtable->draw, int(dunPlayerChara2.address));
            }
        }
        if (w.dunEventMode)
        {
            for (int i = 0; turn(i < 6); i++)
            {
                if (g_EdEventInfo->npcDrawOf[i])
                {
                    CTextureManager_ReloadTexture(TexManager, 0, i + 32);
                    int n = (NPCUnit + i).address;
                    CCharacter_TextureAnime(n, NPCUnit[i].textureGroup);
                    CNPCharacter_Draw(n);
                    int beeNo = btEventInfo().beeNo;
                    if (i == beeNo)
                        DrawBee(NPCUnit[beeNo].rootFrame, 15);
                }
            }
        }
        CDungeonMap_DrawNPCDraw(w.nowDngMap);
        CMainItemModel_Draw(g_mainItemModel);
        CTextureManager_ReloadTexture(TexManager, 0, 6);
        DrawWaterLing();
        if (w.btWaterSplashed)
            CCharacter_Draw(Water_Splash);
        if (w.nowDngMap->mapNumber == 1)
        {
            CTextureManager_ReloadTexture(TexManager, 0, 13);
            MGGetFBuffTex(frame + 0x680);
            intRect->x = 0;
            intRect->y = 0;
            intRect->w = 640;
            intRect->h = 224;
            Pointer<CTexture> texture2(CTextureManager_GetTexture2(TexManager, 0x1dc2e98 /* "water" */, -1));
            gsTex0Reg->value = texture2->tex0;
            MGMoveImage(frame + 0x680, intRect, gsTex0Reg, 0, 0, 0);
            sceVu0CopyVector(frame + 0x160, w.dunMainChara + 544);
            CDungeonMap_DrawWater(w.nowDngMap, frame + 0x160, w.dunPaused);
        }
        if (!w.dunHudFlag && !w.dunEventMode)
        {
            CTextureManager_ReloadTexture(TexManager, 0, 19);
            CShockWave_Draw(w.dunBombLight, w.dunCamera);
            for (int i = 0; turn(i < 3); i++)
                CItemBombEffect_Draw(CBomb_2 + i * 192, w.dunCamera);
            for (int i = 0; turn(i < 5); i++)
                CSHOT_EFFECT_Draw(MasekiEffect + i * 41312);
            int dunMonsterData = w.dunMonsterData.address;
            for (int i = 0; turn(i < 5); i++)
                CSHOT_EFFECT_Draw(dunMonsterData + i * 41312);
            CSHOT_EFFECT_Draw(w.dunShotEffect);
        }
        sceVu0CopyVector(frame + 0x170, w.dunMainChara + 544);
        CTextureManager_ReloadTexture(TexManager, 0, 14);
        CDungeonMap_DrawRaster(w.nowDngMap, w.dunMainChara);
        Pointer<DngMap> nowDngMap2 = w.nowDngMap;
        if (nowDngMap2->mapNumber == 1)
            CDungeonMap_DrawFire(nowDngMap2, w.dunMainChara, w.dunCamera);
        else
            CDungeonMap_DrawFireFreeStyle(nowDngMap2, w.dunMainChara, w.dunCamera);
        if (w.dunLampState && w.btAtraShortStarted)
        {
            CTextureManager_ReloadTexture(TexManager, 0, 28);
            CCharacter_Draw(g_shortAtraEffect);
        }
        if (w.btGateKeyShown)
        {
            CTextureManager_ReloadTexture(TexManager, 0, 28);
            MGDraw(w.btItemModel);
        }
        if (w.btSmallBoxShown)
        {
            MGGetAmbient(frame + 0x180);
            CTextureManager_ReloadTexture(TexManager, 0, 22);
            CMotionModel_Draw(g_itemOpenSmallFx);
            CTextureManager_ReloadTexture(TexManager, 0, 28);
            sceVu0CopyVector(vector.address, w.btItemModel + 544);
            sceVu0CopyVector(frame + 0x1a0, vector.address);
            if (!w.dunDrawSpinSet[0])
            {
                w.dunDrawSpin[0] = -3.1415927f;
                w.dunDrawSpinSet[0] = 1;
            }
            Float f2 = w.dunDrawSpin[0] + 0.10471976f;
            w.dunDrawSpin[0] = f2;
            if (f2 >= 3.1415927f)
                w.dunDrawSpin[0] -= 6.2831855f;
            Float f3 = 0.5f * sinf(w.dunDrawSpin[0]);
            vector->y += f3;
            CFrame_SetPosition(w.btItemModel, vector);
            MGDraw(w.btItemModel);
            MGSetAmbient(frame + 0x180);
            CFrame_SetPosition(w.btItemModel, frame + 0x1a0);
        }
        if (w.btBigBoxShown)
        {
            CTextureManager_ReloadTexture(TexManager, 0, 22);
            MGDraw(itemOpenBigFx().mds);
            sceVu0CopyVector(vector2.address, w.btItemModel + 544);
            sceVu0CopyVector(frame + 0x1c0, vector2.address);
            if (!w.dunDrawSpinSet[1])
            {
                w.dunDrawSpin[1] = -3.1415927f;
                w.dunDrawSpinSet[1] = 1;
            }
            Float f2 = w.dunDrawSpin[1] + 0.10471976f;
            w.dunDrawSpin[1] = f2;
            if (f2 >= 3.1415927f)
                w.dunDrawSpin[1] -= 6.2831855f;
            Float sinf2 = sinf(w.dunDrawSpin[1]);
            vector2->y += 0.03f * sinf2;
            CFrame_SetPosition(w.btItemModel, vector2);
            CTextureManager_ReloadTexture(TexManager, 0, 28);
            MGDraw(w.btItemModel);
        }
        if (w.dunSeStopped)
        {
            CTextureManager_ReloadTexture(TexManager, 0, 11);
            sceVu0CopyVector(frame + 0x1d0, 0x1ea1d30);
            CObject_GetRotation2(CharaMain, frame + 0x1e0);
            CCharacter_SetPosition(NewChangeFx, frame + 0x1d0);
            CCharacter_SetRotation(NewChangeFx, frame + 0x1e0);
            CCharacter_Draw(NewChangeFx);
        }
        if (w.btEscapeShown)
        {
            CTextureManager_ReloadTexture(TexManager, 0, 28);
            CCharacter_Draw(EscapeEffect);
        }
        CDungeonMap_DrawTrapCircle(w.nowDngMap);
        CTextureManager_ReloadTexture(TexManager, 0, 1);
        if (!w.dunHudFlag2 && !w.dunEventMode)
            CMonstorUnit_DrawMonstorCursor(w.nowMonstorUnit);
        if (btEventInfo().eventStarted)
        {
            sceVu0CopyVector(vector3.address, 0x1ea1d30);
            vector3->y += 22.0f;
            if (!w.dunDrawSpinSet[2])
            {
                w.dunDrawSpin[2] = -3.141592f;
                w.dunDrawSpinSet[2] = 1;
            }
            Float f2 = w.dunDrawSpin[2] + 0.104719736f;
            w.dunDrawSpin[2] = f2;
            if (f2 >= 3.141592f)
                w.dunDrawSpin[2] -= 6.283184f;
            Float f3 = 0.5f * sinf(w.dunDrawSpin[2]);
            vector3->y += f3;
            uint64_t heights45 = dunCharaHitHeights().heights45;
            *Pointer<Quad>(frame + 0x640) = *Pointer<Quad>(0x1dc1b40);
            *Pointer<uint64_t>(frame + 0x640 + 16) = heights45;
            vector3->y += dunMainDrawFrame->heights[w.dunStatus->chara] - 15.0f;
            CFrame_SetPosition(w.dunBicModel, vector3);
            MGDraw(w.dunBicModel);
            btEventInfo().eventStarted = 0;
        }
        if (!w.btScriptActive && !w.debugStatus.setting28)
        {
            setbilinear(0);
            if (!*autoDemo && !w.dunHudFlag2)
            {
                setTargetCursor(w.dunTarget);
                if (w.dunLockOnSet)
                {
                    MGDraw(w.dunLockOnFrame);
                    w.dunLockOnSet = 0;
                }
                setbilinear(0);
            }
            if (w.dunLockOn != -1 && w.dunLockOn2)
            {
                sceVu0CopyVector(g_iventPos.address, 0x1ea1d30);
                iventPos().y += 22.0f;
                if (!w.dunDrawSpinSet[3])
                {
                    w.dunDrawSpin[3] = -3.141592f;
                    w.dunDrawSpinSet[3] = 1;
                }
                Float f2 = w.dunDrawSpin[3] + 0.104719736f;
                w.dunDrawSpin[3] = f2;
                if (f2 >= 3.141592f)
                    w.dunDrawSpin[3] -= 6.283184f;
                Float f3 = 0.5f * sinf(w.dunDrawSpin[3]);
                iventPos().y += f3;
                uint64_t heights45 = dunCharaHitHeights().heights45;
                *Pointer<Quad>(frame + 0x660) = *Pointer<Quad>(0x1dc1b40);
                *Pointer<uint64_t>(frame + 0x660 + 16) = heights45;
                iventPos().y += dunMainDrawFrame->heights2[w.dunStatus->chara] - 15.0f;
                CFrame_SetPosition(w.dunBicModel, g_iventPos);
            }
            if (bombInfo().aiming)
            {
                CFrame_SetPosition(w.dunBombLockModel, g_BombInfo);
                MGDraw(w.dunBombLockModel);
            }
            if (!w.dunHudFlag && !w.dunEventMode)
            {
                MGSetGsZBUF(0);
                CRandomItem_Draw(w.dunRandomItem);
                CStealItem_Draw(StealItem);
            }
            if (!*autoDemo)
            {
                CTextureManager_ReloadTexture(TexManager, 0, 18);
                Pointer<GsAlphaReg>(gsAlphaFields.address)->value = *mgAlpha;
                gsAlphaFields->blend &= -4;
                gsAlphaFields->blend = (gsAlphaFields->blend & -13) | 8;
                gsAlphaFields->blend &= -49;
                gsAlphaFields->blend = (gsAlphaFields->blend & -193) | 64;
                MGSetGsALPHA(gsAlphaFields);
                Pointer<GsZbufReg>(gsZbufFields.address)->value = *mgZBuffer;
                gsZbufFields->mask = (gsZbufFields->mask & -2) | 1;
                MGSetGsZBUF(gsZbufFields);
                for (int i = 0; turn(i < 4); i++)
                    CWeaponElement_Draw(CWeaponElFx + i * 1984);
                CHitMark_Draw(WeaponCrashEffect);
                for (int i = 0; turn(i < 16); i++)
                {
                    int n = i * 17;
                    CHitMark_Draw(HitMark + n * 96);
                    int n2 = i << 5;
                    CHitPointMark_Draw(HitPointMark + n2);
                    CHitPointMark_Draw(n2 + MyHitPointMark.address);
                }
                CHealEffect_Draw(g_HealEffect);
                if (!w.dunHudFlag && !w.dunEventMode)
                {
                    CSHOT_draw(w.dunShots);
                    CHIT_MACHINGUN_EFFECT_Draw(OzumondShotEffect);
                    CSHOT_FIREBAR_Draw(g_OzumondFire);
                }
                CWeaponEffect_Draw(g_CWeaponFx);
                CRunEffect_Step(CRunFx_2);
                CRunEffect_Draw(CRunFx_2);
                MGSetGsALPHA(0);
                MGSetGsZBUF(0);
            }
            if (w.dunFloorTitle == 1 && !btEventInfo().floorTitleOff)
            {
                w.dunStartLogoTexture = CTextureManager_GetTexture2(TexManager, floor_name, -1);
                int n = 0;
                int n2 = 0;
                if (w.dunStatus->floor >= 9)
                    n2 = -36;
                CTextureManager_ReloadTexture(TexManager, 0, 8);
                if (!w.languageCode)
                {
                    int dunNumber = w.dunNumber;
                    if (uint32_t(dunNumber) < 6)
                    {
                        jumpTable();
                        switch (dunNumber)
                        {
                        case 0:
                            intRect3->x = 0;
                            intRect3->y = 0;
                            intRect3->w = 114;
                            intRect3->h = 50;
                            intRect2->x = n2 + 226;
                            intRect2->y = 170;
                            intRect2->w = 114;
                            intRect2->h = 50;
                            set2DSprite3(0, w.dunStartLogoTexture, intRect2, intRect3, uint8_t(rogoAlphaA().alpha));
                            intRect5->x = 114;
                            intRect5->y = 0;
                            intRect5->w = 76;
                            intRect5->h = 50;
                            intRect4->x = 381;
                            intRect4->y = 170;
                            intRect4->w = 76;
                            intRect4->h = 50;
                            set2DSprite3(0, w.dunStartLogoTexture, intRect4, intRect5, uint8_t(rogoAlphaA().alpha));
                            break;
                        case 1:
                            intRect7->x = 0;
                            intRect7->y = 0;
                            intRect7->w = 190;
                            intRect7->h = 50;
                            intRect6->x = 190;
                            intRect6->y = 170;
                            intRect6->w = 190;
                            intRect6->h = 50;
                            set2DSprite3(0, w.dunStartLogoTexture, intRect6, intRect7, uint8_t(rogoAlphaA().alpha));
                            n = 64;
                            break;
                        case 2:
                            intRect9->x = 0;
                            intRect9->y = 0;
                            intRect9->w = 76;
                            intRect9->h = 50;
                            intRect8->x = n2 + 245;
                            intRect8->y = 170;
                            intRect8->w = 76;
                            intRect8->h = 50;
                            set2DSprite3(0, w.dunStartLogoTexture, intRect8, intRect9, uint8_t(rogoAlphaA().alpha));
                            intRect11->x = 76;
                            intRect11->y = 0;
                            intRect11->w = 76;
                            intRect11->h = 50;
                            intRect10->x = 345;
                            intRect10->y = 170;
                            intRect10->w = 76;
                            intRect10->h = 50;
                            set2DSprite3(0, w.dunStartLogoTexture, intRect10, intRect11, uint8_t(rogoAlphaA().alpha));
                            n = -36;
                            break;
                        case 3:
                            intRect13->x = 0;
                            intRect13->y = 0;
                            intRect13->w = 152;
                            intRect13->h = 50;
                            intRect12->x = 232;
                            intRect12->y = 170;
                            intRect12->w = 152;
                            intRect12->h = 50;
                            set2DSprite3(0, w.dunStartLogoTexture, intRect12, intRect13, uint8_t(rogoAlphaA().alpha));
                            n = 64;
                            break;
                        case 4:
                            intRect15->x = 0;
                            intRect15->y = 0;
                            intRect15->w = 76;
                            intRect15->h = 50;
                            intRect14->x = n2 + 215;
                            intRect14->y = 170;
                            intRect14->w = 76;
                            intRect14->h = 50;
                            set2DSprite3(0, w.dunStartLogoTexture, intRect14, intRect15, uint8_t(rogoAlphaA().alpha));
                            intRect17->x = 76;
                            intRect17->y = 0;
                            intRect17->w = 190;
                            intRect17->h = 50;
                            intRect16->x = 315;
                            intRect16->y = 170;
                            intRect16->w = 190;
                            intRect16->h = 50;
                            set2DSprite3(0, w.dunStartLogoTexture, intRect16, intRect17, uint8_t(rogoAlphaA().alpha));
                            n = -64;
                            break;
                        default:
                            intRect19->x = 0;
                            intRect19->y = 0;
                            intRect19->w = 152;
                            intRect19->h = 50;
                            intRect18->x = 309;
                            intRect18->y = 170;
                            intRect18->w = 152;
                            intRect18->h = 50;
                            set2DSprite3(0, w.dunStartLogoTexture, intRect18, intRect19, uint8_t(rogoAlphaA().alpha));
                            n = -64;
                            break;
                        }
                    }
                    if (w.btUraDungeon)
                    {
                        intRect21->x = 314;
                        intRect21->y = 120;
                        intRect21->w = 64;
                        intRect21->h = 56;
                        intRect20->x = 288;
                        intRect20->y = 230;
                        intRect20->w = 64;
                        intRect20->h = 56;
                        set2DSprite3(0, w.dunStartLogoTexture, intRect20, intRect21, uint8_t(rogoAlphaA().alpha));
                    }
                    else if (w.dunStatus->limitZone >= 0)
                    {
                        intRect23->x = 0;
                        intRect23->y = 120;
                        intRect23->w = 216;
                        intRect23->h = 48;
                        intRect22->x = 212;
                        intRect22->y = 230;
                        intRect22->w = 216;
                        intRect22->h = 48;
                        set2DSprite3(0, w.dunStartLogoTexture, intRect22, intRect23, uint8_t(rogoAlphaA().alpha));
                    }
                }
                if (w.languageCode > 0)
                {
                    int dunNumber = w.dunNumber;
                    if (uint32_t(dunNumber) < 7)
                    {
                        jumpTable();
                        switch (dunNumber)
                        {
                        case 0:
                            intRect25->x = 0;
                            intRect25->y = 0;
                            intRect25->w = 45;
                            intRect25->h = 50;
                            intRect24->x = n2 + 290;
                            intRect24->y = 170;
                            intRect24->w = 45;
                            intRect24->h = 50;
                            set2DSprite3(0, w.dunStartLogoTexture, intRect24, intRect25, uint8_t(rogoAlphaA().alpha));
                            n = -20;
                            break;
                        case 1:
                            intRect27->x = 0;
                            intRect27->y = 0;
                            intRect27->w = 218;
                            intRect27->h = 50;
                            intRect26->x = 160;
                            intRect26->y = 170;
                            intRect26->w = 218;
                            intRect26->h = 50;
                            set2DSprite3(0, w.dunStartLogoTexture, intRect26, intRect27, uint8_t(rogoAlphaA().alpha));
                            n = 64;
                            if (w.dunStatus->floor < 9)
                                n = 32;
                            break;
                        case 2:
                            intRect29->x = 0;
                            intRect29->y = 0;
                            intRect29->w = 145;
                            intRect29->h = 50;
                            intRect28->x = 200;
                            intRect28->y = 170;
                            intRect28->w = 145;
                            intRect28->h = 50;
                            set2DSprite3(0, w.dunStartLogoTexture, intRect28, intRect29, uint8_t(rogoAlphaA().alpha));
                            if (w.dunStatus->floor >= 9)
                                n = 32;
                            break;
                        case 3:
                            intRect31->x = 0;
                            intRect31->y = 0;
                            intRect31->w = 142;
                            intRect31->h = 50;
                            intRect30->x = n2 + 220;
                            intRect30->y = 170;
                            intRect30->w = 142;
                            intRect30->h = 50;
                            set2DSprite3(0, w.dunStartLogoTexture, intRect30, intRect31, uint8_t(rogoAlphaA().alpha));
                            n = 16;
                            break;
                        case 4:
                            intRect33->x = 0;
                            intRect33->y = 0;
                            intRect33->w = 75;
                            intRect33->h = 50;
                            intRect32->x = n2 + 195;
                            intRect32->y = 170;
                            intRect32->w = 75;
                            intRect32->h = 50;
                            set2DSprite3(0, w.dunStartLogoTexture, intRect32, intRect33, uint8_t(rogoAlphaA().alpha));
                            intRect35->x = 96;
                            intRect35->y = 0;
                            intRect35->w = 192;
                            intRect35->h = 50;
                            intRect34->x = 315;
                            intRect34->y = 170;
                            intRect34->w = 192;
                            intRect34->h = 50;
                            set2DSprite3(0, w.dunStartLogoTexture, intRect34, intRect35, uint8_t(rogoAlphaA().alpha));
                            n = -64;
                            break;
                        case 5:
                            intRect37->x = 0;
                            intRect37->y = 0;
                            intRect37->w = 225;
                            intRect37->h = 50;
                            intRect36->x = 264;
                            intRect36->y = 170;
                            intRect36->w = 225;
                            intRect36->h = 50;
                            set2DSprite3(0, w.dunStartLogoTexture, intRect36, intRect37, uint8_t(rogoAlphaA().alpha));
                            n = -128;
                            break;
                        default:
                            intRect39->x = 0;
                            intRect39->y = 0;
                            intRect39->w = 142;
                            intRect39->h = 50;
                            intRect38->x = n2 + 220;
                            intRect38->y = 170;
                            intRect38->w = 142;
                            intRect38->h = 50;
                            set2DSprite3(0, w.dunStartLogoTexture, intRect38, intRect39, uint8_t(rogoAlphaA().alpha));
                            n = 16;
                            break;
                        }
                    }
                    if (w.btUraDungeon)
                    {
                        intRect41->x = 272;
                        intRect41->y = 120;
                        intRect41->w = 96;
                        intRect41->h = 56;
                        intRect40->x = 272;
                        intRect40->y = 230;
                        intRect40->w = 96;
                        intRect40->h = 56;
                        set2DSprite3(0, w.dunStartLogoTexture, intRect40, intRect41, uint8_t(rogoAlphaA().alpha));
                    }
                    else if (w.dunStatus->limitZone >= 0)
                    {
                        intRect43->x = 0;
                        intRect43->y = 120;
                        intRect43->w = 240;
                        intRect43->h = 48;
                        intRect42->x = 212;
                        intRect42->y = 230;
                        intRect42->w = 240;
                        intRect42->h = 48;
                        set2DSprite3(0, w.dunStartLogoTexture, intRect42, intRect43, uint8_t(rogoAlphaA().alpha));
                    }
                }
                int btGetFloorLevel = w.dunStatus->floor + 1;
                if (w.dunNumber == 5)
                    btGetFloorLevel = BtGetFloorLevel(btGetFloorLevel - 1);
                if (btGetFloorLevel < 10)
                {
                    int n3 = btGetFloorLevel % 10;
                    intRect45->x = n3 * 38;
                    intRect45->y = 50;
                    intRect45->w = 38;
                    intRect45->h = 50;
                    intRect44->x = n + 346;
                    intRect44->y = 170;
                    intRect44->w = 38;
                    intRect44->h = 50;
                    set2DSprite3(0, w.dunStartLogoTexture, intRect44, intRect45, uint8_t(rogoAlphaA().alpha));
                }
                if (btGetFloorLevel >= 10 && btGetFloorLevel < 100)
                {
                    int n3 = btGetFloorLevel / 10;
                    intRect47->x = n3 * 38;
                    intRect47->y = 50;
                    intRect47->w = 38;
                    intRect47->h = 50;
                    intRect46->x = n + 310;
                    intRect46->y = 170;
                    intRect46->w = 38;
                    intRect46->h = 50;
                    set2DSprite3(0, w.dunStartLogoTexture, intRect46, intRect47, uint8_t(rogoAlphaA().alpha));
                    int n4 = btGetFloorLevel % 10;
                    intRect49->x = n4 * 38;
                    intRect49->y = 50;
                    intRect49->w = 38;
                    intRect49->h = 50;
                    intRect48->x = n + 346;
                    intRect48->y = 170;
                    intRect48->w = 38;
                    intRect48->h = 50;
                    set2DSprite3(0, w.dunStartLogoTexture, intRect48, intRect49, uint8_t(rogoAlphaA().alpha));
                }
                if (btGetFloorLevel >= 100)
                {
                    int n3 = btGetFloorLevel / 100;
                    int n4 = n3 * 5;
                    int n5 = btGetFloorLevel - n4 * 20;
                    intRect51->x = n3 * 38;
                    intRect51->y = 50;
                    intRect51->w = 38;
                    intRect51->h = 50;
                    intRect50->x = n + 274;
                    intRect50->y = 170;
                    intRect50->w = 38;
                    intRect50->h = 50;
                    set2DSprite3(0, w.dunStartLogoTexture, intRect50, intRect51, uint8_t(rogoAlphaA().alpha));
                    int n6 = n5 / 10;
                    intRect53->x = n6 * 38;
                    intRect53->y = 50;
                    intRect53->w = 38;
                    intRect53->h = 50;
                    intRect52->x = n + 310;
                    intRect52->y = 170;
                    intRect52->w = 38;
                    intRect52->h = 50;
                    set2DSprite3(0, w.dunStartLogoTexture, intRect52, intRect53, uint8_t(rogoAlphaA().alpha));
                    int n7 = n5 % 10;
                    intRect55->x = n7 * 38;
                    intRect55->y = 50;
                    intRect55->w = 38;
                    intRect55->h = 50;
                    intRect54->x = n + 346;
                    intRect54->y = 170;
                    intRect54->w = 38;
                    intRect54->h = 50;
                    set2DSprite3(0, w.dunStartLogoTexture, intRect54, intRect55, uint8_t(rogoAlphaA().alpha));
                }
            }
            CTextureManager_ReloadTexture(TexManager, 0, 2);
            int n = w.dunFloorTitleStep + 96;
            if (fptosi(btActStatus().gauge) >= 100)
            {
                if (!btActStatus().gaugeFullBlink)
                {
                    intRect57->x = 0;
                    intRect57->y = 0;
                    intRect57->w = 128;
                    intRect57->h = 28;
                    intRect56->x = 40;
                    intRect56->y = 396;
                    intRect56->w = 128;
                    intRect56->h = 28;
                    set2DSprite3.from(0x1db019c)(0, w.dunWepReadyTexture, intRect56, intRect57, n & 255);
                }
                else
                {
                    intRect59->x = 0;
                    intRect59->y = 28;
                    intRect59->w = 128;
                    intRect59->h = 28;
                    intRect58->x = 40;
                    intRect58->y = 396;
                    intRect58->w = 128;
                    intRect58->h = 28;
                    set2DSprite3.from(0x1db01f0)(0, w.dunWepReadyTexture, intRect58, intRect59, n & 255);
                }
            }
            Float gauge = btActStatus().gauge;
            if (fptosi(gauge) < 100)
            {
                int fptosi2 = fptosi(gauge);
                intRect61->x = 0;
                intRect61->y = 84;
                intRect61->w = 128;
                intRect61->h = 28;
                intRect60->x = 40;
                intRect60->y = 396;
                intRect60->w = 128;
                intRect60->h = 28;
                set2DSprite3.from(0x1db0270)(0, w.dunWepReadyTexture, intRect60, intRect61, n & 255);
                intRect63->x = 26;
                intRect63->y = 56;
                intRect63->w = fptosi2;
                intRect63->h = 28;
                intRect62->x = 66;
                intRect62->y = 396;
                intRect62->w = fptosi2;
                intRect62->h = 28;
                set2DSprite3.from(0x1db02c0)(0, w.dunWepReadyTexture, intRect62, intRect63, n & 255);
            }
            if (w.dunMiniMapStatus && w.nowDngMap->mapNumber == 1)
            {
                CTextureManager_ReloadTexture(TexManager, 0, 31);
                sceVu0CopyVector(frame + 0x200, w.dunMainChara + 544);
                CFrame_GetRotation(w.dunMainChara, frame + 0x210);
                CDungeonMap_DrawMiniMap(w.nowDngMap, frame + 0x200, asFloat(*Pointer<uint32_t>(frame + 0x214)));
                CMonstorUnit_DrawMapSymbol.from(0x1db0348)(w.nowMonstorUnit, frame + 0x200);
                CRandomItem_MapSymbolDraw(w.dunRandomItem);
            }
            topStatusInfo(w.dunFloorTitleStep, w.dunItemSlot, w.dunStatus->floor);
            BtStatusErrDraw(w.dunFloorTitleStep);
            for (int i = 0; turn(i < 32); i++)
                CHitValue_Draw(HitValue + i * 96);
            if (w.dunPlayStarted)
            {
                CTextureManager_ReloadTexture(TexManager, 0, 7);
                intRect64->x = 256;
                intRect64->y = 204;
                intRect64->w = 128;
                intRect64->h = 40;
                set2DSprite2(0, CTextureManager_GetTexture2(TexManager, 0x1dc2ea0 /* "pause" */, -1), intRect64, 0, 0);
            }
            setbilinear(1);
        }
        if (!w.dunMoveReset)
            MonsterNameDraw();
        SetMonsterNameDrawFlag(0);
        if (edEventInfo().screenFilter)
        {
            sceVu0CopyVector(vector4.address, 0x1d3d4e0);
            intRect65->x = 0;
            intRect65->y = 0;
            intRect65->w = 10240;
            intRect65->h = 3584;
            int n = fptosi(vector4->x) & 255;
            int n2 = fptosi(vector4->y) & 255;
            int n3 = fptosi(vector4->z) & 255;
            MGFillBox(intRect65, n, n2, n3, fptosi(vector4->w) & 255);
        }
        if (w.dunEventMode)
        {
            EdEventSpriteDraw();
            EBDraw();
            CTextureManager_ReloadTexture(TexManager, 0, 26);
            ClsMes_DrawMesWin(BtEventMes0);
            ClsMes_DrawMesWin(BtEventMes1);
        }
        for (int i = 0; turn(i <= 0); i++)
        {
            if (g_EdEventInfo->itemFrames[i])
            {
                CTextureManager_ReloadTexture(TexManager, 0, i + 40);
                MGDraw(g_EdEventInfo->itemFrames[i]);
            }
        }
        setbilinear(0);
        CTextureManager_ReloadTexture(TexManager, 0, 26);
        SystemMesStep();
        SystemMesDraw();
        int pending;
        if (dngMessMan().holdFrames > 0)
            pending = 0;
        else
            pending = dngMessMan().pending;
        if (pending)
        {
            if (dngMessMan().altWindow)
            {
                int messageId = dngMessMan().messageId;
                dngMesStb().numberSigned = 1;
                dngMesStb().numberZero = 0;
                if (messageId != w.dunLockTarget)
                {
                    w.dunLockTarget = messageId;
                    w.mesWinRemake = 1;
                }
                if (w.mesWinRemake)
                    w.mesWinRemake = ClsMes_MakeMesWin(DngMesStb, messageId);
                if (messageId != -1)
                {
                    dngMesStb().anchorMode = 8;
                    ClsMes_AutoSet(DngMesStb, frame + 0x230);
                    ClsMes_DrawMesWin(DngMesStb);
                }
            }
            else
            {
                int messageId = dngMessMan().messageId;
                dngMes1().textVars[0] = dngMessMan().itemName1;
                dngMes1().textVars[1] = dngMessMan().itemName2;
                dngMes1().numbers[0] = dngMessMan().itemValue1;
                dngMes1().numbers[1] = dngMessMan().itemValue2;
                dngMes1().numberSigned = 1;
                dngMes1().numberZero = 0;
                if (messageId != w.dunLockTarget)
                {
                    w.dunLockTarget = messageId;
                    w.mesWinRemake = 1;
                }
                if (w.mesWinRemake)
                    w.mesWinRemake = ClsMes_MakeMesWin(DngMes1, messageId);
                if (messageId != -1)
                {
                    dngMes1().x = 310;
                    dngMes1().y = 340;
                    dngMes1().anchorMode = 9;
                    ClsMes_DrawMesWin(DngMes1);
                }
            }
        }
        if (w.dunEventMode)
        {
            if (w.debugStatus.setting10)
            {
                CTextureManager_ReloadTexture(TexManager, 0, 12);
                EdDDrawFont();
            }
        }
        else
        {
            CTextureManager_ReloadTexture(TexManager, 0, 12);
            DebugInfomationDraw();
        }
        CDispCtrl_FadeIn(DispFade, 0);
        CDispCtrl_FadeOut(DispFade, 0);
        EdFadeInOut();
        if (!w.dunMenuOpen)
            return;
        CTextureManager_ReloadTexture(TexManager, 0, 23);
        MGMoveFrameBuffImage(CTextureManager_GetTexture2(TexManager, 0x1dc2ea8 /* "frame_image" */, -1) + 40, 0, 0, 0);
    }

    // int LoadStartLogo(int n): the floor's start logo n (of 7): its file's name from the first table (0x1DC2900)
    // through NameExchg, read into the temporary texture buffer (LoadTempTexture into 0x1F066C0, 8), the buffer's
    // size in qwords taken from the allocator at 0x1F066C0, the texture by its name from the second table (0x1DC2920:
    // dunStartLogoTexture, MainDraw draws it) and the name kept at 0x1F06880. The size in qwords.
    DC_OVERLAY_FUNCTION(dun, 0x1dc1180, "LoadStartLogo__Fi", void, LoadStartLogo, (int n))
    {
        Frame<0x90> frame;
        Pointer<LoadStartLogoFrame> loadStartLogoFrame(frame + 0x0);
        uint64_t files45 = startLogoFiles().files45;
        Float file6 = asFloat(startLogoFiles().file6);
        *Pointer<Quad>(frame + 0x30) = *Pointer<Quad>(0x1dc2900);
        *Pointer<uint64_t>(frame + 0x30 + 16) = files45;
        loadStartLogoFrame->files[6] = file6.bits;
        uint64_t textures45 = startLogoTextures().textures45;
        Float texture6 = asFloat(startLogoTextures().texture6);
        *Pointer<Quad>(frame + 0x50) = *Pointer<Quad>(0x1dc2920);
        *Pointer<uint64_t>(frame + 0x50 + 16) = textures45;
        loadStartLogoFrame->textures[6] = texture6.bits;
        loadStartLogoFrame->loadList[0] = NameExchg(loadStartLogoFrame->files[n], 0);
        loadStartLogoFrame->loadList[1] = 0;
        btStartLogoBuffer().used = 0;
        CDataAlloc2_1_Alloc(BtStartLogoBuffer, (((LoadTempTexture(frame + 0x70, 8, btStartLogoBuffer().base) >> 6) + 1) << 6) >> 4);
        int textures = loadStartLogoFrame->textures[n];
        world().dunStartLogoTexture = CTextureManager_GetTexture2(TexManager, textures, -1);
        strcpy(floor_name.address, textures);
    }
    DC_OVERLAY_WAITS(dun, 0x1dc1180);

    // void LoadData(): the dungeon's loads for a floor: the weapon's model by its name path (BtGetWeaponNamePath3), the
    // floor's files (LoadFile, waiting on the loading screen between them: wait_now_loading_vsync), the main character
    // (LoadChara2) and its effects (MainChara_Effect), the voices (SndVoiceLoad), from "maindat.pac" the lock-on cursor
    // (dunLockOnFrame), the bomb lock (dunBombLockModel), the item mark ("bic.mds": dunBicModel, scaled by the .sdata
    // gp - 0x7F2C), Atla's model and collision; the characters' and motion models' packs, the texture animations, the
    // floor's empty-box model ("kara0%d.mds" by dunNumber + 1: dunKaraModel), "maseki_ex.chr" and the shot effects
    // (CSHOT_EFFECT::Entry2, ReEntry). It waits for frames: DC_OVERLAY_WAITS.
    DC_OVERLAY_FUNCTION(dun, 0x1dba930, "LoadData__Fv", void, LoadData_dun, ())
    {
        Frame<0x1b0> frame;
        Pointer<FrameAttributes> frameAttributes(frame + 0x40);
        Pointer<FileSize> fileSize(frame + 0x1a0);
        Pointer<FileSize> fileSize2(frame + 0x1a4);
        Pointer<FileSize> fileSize3(frame + 0x1a8);
        World &w = world();
        CFrameAttr_construct(frameAttributes);
        frameAttributes->renderByte = 1;
        frameAttributes->attrFloat = 100.0f;
        frameAttributes->scissor = 0;
        frameAttributes->renderBit = 0;
        w.dunStatus->chara = 0;
        Pointer<CDngStatusData> dunStatus = w.dunStatus;
        BtGetWeaponNamePath3(frame + 0xe0, frame + 0x120, dunStatus->charaWeapons[0].weapons[dunStatus->weaponSlots[0]].weaponId);
        Pointer<CDngStatusData> dunStatus2 = w.dunStatus;
        printf(int(0x1dc31b8 /* "[%d] %s\n" */), int(dunStatus2->charaWeapons[0].weapons[dunStatus2->weaponSlots[0]].weaponId), int(frame + 0xe0));
        strcpy(frame + 0xa0, 0x1dc31d0 /* "commenu/weapon/" */);
        strcat(frame + 0xa0, frame + 0xe0);
        LoadFile(0x1dc31e0 /* "dun/mainchara/c01d.chr" */, w.readBuffer, fileSize);
        int n = w.readBuffer + ((uint32_t(((fileSize->size >> 6) + 1) << 6) >> 2) << 2);
        LoadFile(0x1dc3200 /* "commenu/weapon/c01w00.chr" */, n, fileSize2);
        int n2 = n + ((uint32_t(((fileSize2->size >> 6) + 1) << 6) >> 2) << 2);
        LoadFile(0x1dc3220 /* "commenu/weapon/c01w01.chr" */, n2, fileSize3);
        int n3 = n2 + ((uint32_t(((fileSize3->size >> 6) + 1) << 6) >> 2) << 2);
        LoadFile(frame + 0xa0, n3, frame + 0x1ac);
        wait_now_loading_vsync();
        LoadChara2(w.dunStatus->chara, 1, w.readBuffer, n, n2, n3);
        CFrame_SetPosition2(w.dunMainChara, 200.0f, 0.0f, 150.0f);
        int main_EffectPtr = Get_Main_EffectPtr(w.dunStatus->chara, 0);
        LoadFile(0x1dc3240 /* "dun/mainchara/wep_eff/c01_fuusya.chr" */, w.readBuffer, 0);
        wait_now_loading_vsync();
        MainChara_Effect(main_EffectPtr, w.readBuffer, 0);
        if (SndVoiceLoad(0))
            printf(int(0x1dc3268 /* "voice err \n" */));
        else
            printf(int(0x1dc3278 /* "snd load\n" */));
        LoadFile(0x1dc3290 /* "dun/pack/maindat.pac" */, w.readBuffer, 0);
        wait_now_loading_vsync();
        w.dunLockOnFrame = LoadMDSFilePack(w.readBuffer, 0x1dc32b0 /* "dun/etc/cursor.mds" */, MainModelBuffer);
        w.dunBombLockModel = LoadMDSFilePack(w.readBuffer, 0x1dc32d0 /* "dun/etc/bomblock.mds" */, MainModelBuffer);
        w.dunBicModel = LoadMDSFilePack(w.readBuffer, 0x1dc32f0 /* "dun/etc/bic.mds" */, MainModelBuffer);
        CFrame_SetScale2(w.dunBicModel, 0.7f, 0.7f, 0.7f);
        int loadMDSFilePack = LoadMDSFilePack(w.readBuffer, 0x1dc3300 /* "dun/etc/atr.mds" */, MainModelBuffer);
        w.nowDngMap->atlaBallModel = loadMDSFilePack;
        int loadCollisionFilePack = LoadCollisionFilePack(w.readBuffer, 0x1dc30c0 /* "dun/etc/atrcol.mds" */, MainModelBuffer);
        w.nowDngMap->atlaBallCollision = loadCollisionFilePack;
        CFrame_SetAttr(w.nowDngMap->atlaBallModel, frameAttributes, 1, 0);
        CCharacter_LoadPackData23(NewChangeFx, GetPackFile2(w.readBuffer, 0x1dc3310 /* "ceffe_s.chr" */, 0), 0x1dc3320 /* "info.cfg" */, MainModelBuffer, 11, MainModelBuffer, 0);
        CMotionModel_LoadPack(g_itemOpenSmallFx, w.readBuffer, 0x1dc3330 /* "igetfx" */, MainModelBuffer, MotionData, itemOpenSmallFx_info, 0);
        CMotionModel_LoadPack(g_itemOpenBigFx, w.readBuffer, 0x1dc3338 /* "igetfxb" */, MainModelBuffer, MotionData, itemOpenBigFx_info, 0);
        CCharacter_LoadPackData23(Water_Splash, GetPackFile2(w.readBuffer, 0x1dc3340 /* "water_sp.chr" */, 0), 0x1dc3320 /* "info.cfg" */, MainModelBuffer, 6, MainModelBuffer, 0);
        int packFile2 = GetPackFile2(w.readBuffer, 0x1dc3350 /* "trap01.chr" */, 0);
        CCharacter_InitializeTexAnime(Trap_Circle, Trap_Circle_TexAnim, 16);
        CCharacter_LoadPackData23(Trap_Circle, packFile2, 0x1dc3320 /* "info.cfg" */, MainModelBuffer, 71, MainModelBuffer, 0);
        CFrame_SetAttr(trapCircle().rootFrame, frameAttributes, 1, 64);
        sprintf(int(frame + 0x160), int(0x1dc3360 /* "kara0%d.mds" */), int(w.dunNumber + 1));
        w.dunKaraModel = LoadMDSFile2(GetPackFile2(w.readBuffer, frame + 0x160, 0), MainModelBuffer, 0, 0, 0);
        masekiModelBuffer().used = 0;
        LoadFile(0x1dc3370 /* "dun/effect/maseki_ex.chr" */, w.readBuffer, 0);
        wait_now_loading_vsync();
        CSHOT_EFFECT_Entry2(MasekiEffect, MyEntryEffect_Maseki00, w.readBuffer, 6, MasekiModelBuffer, 3);
        memcpy(0x1e654e0, MasekiEffect.address, 41312);
        CSHOT_EFFECT_ReEntry(0x1e654e0, MyEntryEffect_Maseki01, MasekiModelBuffer);
        memcpy(0x1e6f640, MasekiEffect.address, 41312);
        CSHOT_EFFECT_ReEntry(0x1e6f640, MyEntryEffect_Maseki02, MasekiModelBuffer);
        memcpy(0x1e797a0, MasekiEffect.address, 41312);
        CSHOT_EFFECT_ReEntry(0x1e797a0, MyEntryEffect_Maseki03, MasekiModelBuffer);
        memcpy(0x1e83900, MasekiEffect.address, 41312);
        CSHOT_EFFECT_ReEntry(0x1e83900, MyEntryEffect_Maseki04, MasekiModelBuffer);
    }
    DC_OVERLAY_WAITS(dun, 0x1dba930);

    // void FloorTitleOn(): the floor's title shown: dunFloorTitle 1, its step -96, its frame 0, 0x1EB3AB8 0.
    DC_OVERLAY_FUNCTION(dun, 0x1dc1290, "FloorTitleOn__Fv", void, FloorTitleOn, ())
    {
        World &w = world();
        rogoAlphaA().alpha = 0;
        w.dunFloorTitle = 1;
        w.dunFloorTitleStep = -96;
        w.dunFloorTitleFrame = 0;
    }

    // void SetMIniMapStatus(int on): 0 keeps the mini map's status and turns it off, 1 puts the kept one back.
    DC_OVERLAY_FUNCTION(dun, 0x1dc12c0, "SetMIniMapStatus__Fi", void, SetMIniMapStatus, (int on))
    {
        World &w = world();
        uint64_t n = uint64_t(on);
        if (n == 1)
        {
            w.dunMiniMapStatus = w.dunMiniMapSaved;
            return;
        }
        if (n)
            return;
        w.dunMiniMapSaved = w.dunMiniMapStatus;
        w.dunMiniMapStatus = 0;
    }

    // void Draw_MainUnitShadow(): the main character's shadow under it, unless the HUD flag (dunHudFlag2) hides it.
    DC_OVERLAY_FUNCTION(dun, 0x1dadc40, "Draw_MainUnitShadow__Fv", void, Draw_MainUnitShadow, ())
    {
        Frame<0xf0> frame;
        Pointer<FMatrix> matrix(frame + 0x30);
        World &w = world();
        MGGetPLight(matrix, frame + 0x70);
        sceVu0CopyMatrix(frame + 0xb0, matrix.address);
        matrix->m00 *= 0.2f;
        matrix->m20 *= 0.2f;
        MGSetPLight(matrix, frame + 0x70);
        CTextureManager_ReloadTexture(TexManager, 0, 15);
        Pointer<CTexture> texture2(CTextureManager_GetTexture2(TexManager, 0x1dc2e38 /* "shadow_buf" */, -1));
        MGBeginDrawShadow(int(texture2->tex0));
        if (btActStatus().shadowOn && edEventInfo().npcDrawShadow && edEventInfo().npcDraw && btActStatus().charaOn)
            CCharacter_DrawShadow(CharaMain);
        if (!w.dunHudFlag2 && !w.dunEventMode)
            CMonstorUnit_DrawShadowMonstor(w.nowMonstorUnit);
        if (w.dunEventMode)
        {
            for (int i = 0; turn(i < 6); i++)
            {
                if (g_EdEventInfo->npcDrawShadowOf[i] && g_EdEventInfo->npcDrawOf[i])
                {
                    int n = i * 33;
                    CNPCharacter_DrawShadow(n * 160 + NPCUnit.address);
                }
            }
        }
        MGEndDrawShadow(64);
        sceVu0CopyMatrix(matrix.address, frame + 0xb0);
        MGSetPLight(matrix, frame + 0x70);
    }

    // int GameLoop(): one frame of the dungeon by its mode (dunMenuMode, the table at 0x1DC2E70): the play
    // (MoveChara), the battle menu, the event items, the entry menu, the escape message, the character change (back
    // to the play when they end); then the floor left (dunExitFloor) or the dungeon (dunExitDungeon): the loading
    // waited (ReadBGSync), the sound ended, returned 1 or 0. MoveChara waits: DC_OVERLAY_WAITS.
    DC_OVERLAY_FUNCTION(dun, 0x1dad980, "GameLoop__Fv", int, GameLoop, ())
    {
        Frame<0x20> frame;
        World &w = world();
        int dunMenuMode = w.dunMenuMode;
        if (dunMenuMode != 2)
        {
            if (dunMenuMode == 1)
                MoveChara_dun();
        }
        else if (!BattleMenuCursor())
            w.dunMenuMode = 1;
        int dunMenuMode2 = w.dunMenuMode;
        if (uint32_t(dunMenuMode2) < 8)
        {
            jumpTable();
            switch (dunMenuMode2)
            {
            case 0:
            case 6:
                break;
            case 1:
                MainDraw_dun();
                break;
            case 2:
                BattleMenuDraw();
                break;
            case 3:
                if (EventItemSelectLoop(miniItemSelNo))
                    w.dunMenuMode = 1;
                break;
            case 4:
            {
                int dunEnterMenuLoop = DunEnterMenuLoop();
                if (dunEnterMenuLoop != -1)
                {
                    int entranceResult = btEventInfo().entranceResultPtr;
                    if (entranceResult)
                        *Pointer<uint32_t>(entranceResult + 4) = dunEnterMenuLoop;
                    btEventInfo().entranceResultPtr = 0;
                    CDngStatusData_SetNowFloor(w.dunStatus, dunEnterMenuLoop);
                    w.dunMenuMode = 1;
                }
                break;
            }
            case 5:
            {
                int charaChangeLoop = CharaChangeLoop();
                w.dunCharaChanged = charaChangeLoop;
                if (charaChangeLoop)
                    w.dunMenuMode = 1;
                break;
            }
            default:
            {
                int dngEscapeMsgLoop = DngEscapeMsgLoop();
                if (dngEscapeMsgLoop > 0)
                {
                    int escapeResult = btEventInfo().escapeResultPtr;
                    if (escapeResult)
                        *Pointer<uint32_t>(escapeResult + 4) = dngEscapeMsgLoop;
                    btEventInfo().escapeResultPtr = 0;
                    w.dunMenuMode = 1;
                }
                break;
            }
            }
        }
        if (!w.dunExitFloor)
        {
            if (!w.dunExitDungeon)
            {
                SndStep();
                return 0;
            }
            do
            {
                if (ReadBGSync() != 1)
                {
                    SndExit();
                    w.dunStatus->lastFloor = -1;
                    return 1;
                }
            } while (turn(true));
        }
        do
        {
        } while (turn(ReadBGSync() == 1));
        if (edEventInfo().mapJumpBgmStop)
        {
            SndExit();
            SndBgmInit();
        }
        else
            SndStopAllSe();
        EdGetFadeColor(frame + 0x10);
        MGSetBGColor(frame + 0x10);
        CDngStatusData_LostGateKey(w.dunStatus);
        if (!btEventInfo().noStatusRecover)
        {
            Pointer<CDngStatusData> dunStatus = w.dunStatus;
            for (int i = 0; turn(i < 6); i++)
            {
                dunStatus->hp[i] = uint16_t(dunStatus->hpMax[i]);
                dunStatus->statusErrors[i] = 0;
                dunStatus->statusTimers[i] = 0;
            }
            dunStatus->limitZone = -1;
        }
        w.dunStatus->chara = 0;
        w.dunStatus->lastFloor = -1;
        return w.dunExitFloor;
    }
    DC_OVERLAY_WAITS(dun, 0x1dad980);

    // void ResetStatusInfo(): the battle action's state reset (0x1DC4484.. 0x1DC45C8; 0x1DC4560 3600, 0x1DC4578 10)
    // and two HUD flags (dunHudFlag3, dunHudFlag4).
    DC_OVERLAY_FUNCTION(dun, 0x1dc1300, "ResetStatusInfo__Fv", void, ResetStatusInfo, ())
    {
        World &w = world();
        btActStatus().attackRunning = 0;
        btActStatus().lastMotion = -1;
        btActStatus().lastMotion2 = -1;
        btActStatus().motion = 0;
        btActStatus().jumping = 0;
        btActStatus().gaugeFullBlink = 0;
        btActStatus().hitRecover = 0;
        btActStatus().attackGuard = 0;
        btActStatus().effectStarted = 0;
        btActStatus().word60 = 0;
        btActStatus().padOn = 1;
        btActStatus().half66 = 1;
        btActStatus().pushed = 0;
        btActStatus().word6C = 0;
        btActStatus().attackProtect = 0;
        btActStatus().frozen = 0;
        btActStatus().attackKind = 0;
        btActStatus().sinceAttack = 3600;
        btActStatus().comboWindow = 0;
        btActStatus().comboQueued = 0;
        btActStatus().lungeSpeed = 0.0f;
        btActStatus().lungeDecay = 0.0f;
        btActStatus().shakeFrames = 0;
        btActStatus().comboTimer = 10;
        w.dunHudFlag3 = 0;
        w.dunHudFlag4 = 0;
        btActStatus().hurtFrames = 0;
        btActStatus().hurtShake = 0;
        btActStatus().bombWait = 0;
    }

    // void BtCleatRandomMap(): a random floor built: its map, rooms, monsters, items and the free map's texture.
    DC_OVERLAY_FUNCTION(dun, 0x1db8790, "BtCleatRandomMap__Fv", void, BtCleatRandomMap, ())
    {
        World &w = world();
        w.nowDngMap = MainDungeonMap;
        w.dunEventMan = DngEventMan.address;
        CDngStatusData_LostGateKey(w.dunStatus);
        int dunEventMan = w.dunEventMan;
        for (int i = 0; turn(i < 96); i++)
        {
            Pointer<CDungeonEventData>(dunEventMan + i * 64 + 4096)->event = nullptr;
            Member(CDungeonEventData, active, uint32_t(dunEventMan + i * 64 + 4148)) = 0;
            Member(CDungeonEventData, used, uint32_t(dunEventMan + i * 64 + 4152)) = 0;
            Member(CDungeonEventData, word30, uint32_t(dunEventMan + i * 64 + 4144)) = 0;
            Member(CDungeonEventData, word3C, uint32_t(dunEventMan + i * 64 + 4156)) = -1;
        }
        Pointer<DngMap> nowDngMap = w.nowDngMap;
        for (int i = 0; turn(i < 48); i++)
        {
            nowDngMap->events[i].kind = -1;
            nowDngMap->events[i].word2C = 0;
        }
        for (int i = 0; turn(i < 24); i++)
        {
            nowDngMap->treasureBoxes[i].used = 0;
            nowDngMap->treasureBoxes[i].angle = 0.0f;
            nowDngMap->treasureBoxes[i].itemTrap = 0;
        }
        nowDngMap->treasureBoxCount = 0;
        for (int i = 0; turn(i < 8); i++)
            nowDngMap->atlaBalls[i].active = 0;
        nowDngMap->atlaBallCount = 0;
        for (int i = 0; turn(i < 4); i++)
            nowDngMap->roomLinks[i].boxSet = 0;
        int dunFreeMapTexture = w.dunFreeMapTexture;
        for (int i = 0; turn(i < 32); i++)
        {
            MainRandomItem->kinds[i] = -1;
            MainRandomItem->pendingItems[i] = -1;
            MainRandomItem->getErrors[i] = 0;
        }
        mainRandomItem().freeMapTexture = dunFreeMapTexture;
        for (int i = 0; turn(i < 32); i++)
        {
            SubRandomItem->kinds[i] = -1;
            SubRandomItem->pendingItems[i] = -1;
            SubRandomItem->getErrors[i] = 0;
        }
        subRandomItem().freeMapTexture = dunFreeMapTexture;
        w.dunRandomItem = MainRandomItem.address;
        CDungeonMap_buildRandomMap(w.nowDngMap, 6, 1);
        Pointer<DngMap> nowDngMap2 = w.nowDngMap;
        CDungeonMap_buildEventData(nowDngMap2, w.dunStatus->floor, nowDngMap2->mapNumber, 1);
        CDungeonMap_FlushCheckMask.from(0x1db8a1c)(w.nowDngMap);
        Pointer<DngMap> nowDngMap3 = w.nowDngMap;
        CDungeonMap_DrawMapCalc(nowDngMap3, nowDngMap3->mapNumber);
        Pointer<DngMap> nowDngMap4 = w.nowDngMap;
        CDungeonEventMan_SetupEvent(w.dunEventMan, nowDngMap4, nowDngMap4->mapNumber);
        w.nowDngMap = UraDungeonMap;
        w.dunEventMan = UraEventMan.address;
        uraDungeonMap().word00 = mainDungeonMap().word00;
        uraDungeonMap().word04 = mainDungeonMap().word04;
        int i = 0x1dc4be8;
        int i2 = 0x1dd56f8;
        int i3 = 8;
        do
        {
            int n = *Pointer<uint32_t>(i);
            int n2 = *Pointer<uint32_t>(i + 4);
            i += 8;
            i3--;
            *Pointer<uint32_t>(i2) = n;
            *Pointer<uint32_t>(i2 + 4) = n2;
            i2 += 8;
        } while (turn(i3 > 0));
        int i4 = 0x1dc4c30;
        int i5 = 0x1dd5740;
        int i6 = 4;
        do
        {
            Quad quad = *Pointer<Quad>(i4);
            i4 += 16;
            i6--;
            *Pointer<Quad>(i5) = quad;
            i5 += 16;
        } while (turn(i6 > 0));
        CWater_assign(AddressOf(UraDungeonMap, gap080[16]), AddressOf(MainDungeonMap, gap080[16]));
        uraDungeonMap().viewLevel = mainDungeonMap().viewLevel;
        uraDungeonMap().bgModelCount = mainDungeonMap().bgModelCount;
        uraDungeonMap().dummyModelCount = mainDungeonMap().dummyModelCount;
        int i7 = 0x1dc4fa0;
        int i8 = 0x1dd5ab0;
        int i9 = 16;
        do
        {
            int n = *Pointer<uint32_t>(i7);
            int n2 = *Pointer<uint32_t>(i7 + 4);
            i7 += 8;
            i9--;
            *Pointer<uint32_t>(i8) = n;
            *Pointer<uint32_t>(i8 + 4) = n2;
            i8 += 8;
        } while (turn(i9 > 0));
        int i10 = 0x1dc5020;
        int i11 = 0x1dd5b30;
        int i12 = 4;
        do
        {
            int n = *Pointer<uint32_t>(i10);
            int n2 = *Pointer<uint32_t>(i10 + 4);
            i10 += 8;
            i12--;
            *Pointer<uint32_t>(i11) = n;
            *Pointer<uint32_t>(i11 + 4) = n2;
            i11 += 8;
        } while (turn(i12 > 0));
        uraDungeonMap().dummyCount = mainDungeonMap().dummyCount;
        uraDungeonMap().gateKeyNo = mainDungeonMap().gateKeyNo;
        uraDungeonMap().randomSeed = mainDungeonMap().randomSeed;
        Float dummyModels = asFloat(MainDungeonMap->dummyModels[1]);
        Float dummyModels2 = asFloat(MainDungeonMap->dummyModels[2]);
        uraDungeonMap().dummyModels[0] = MainDungeonMap->dummyModels[0];
        uraDungeonMap().dummyModels[1] = dummyModels.bits;
        uraDungeonMap().dummyModels[2] = dummyModels2.bits;
        int i13 = 0x1dc5058;
        int i14 = 0x1dd5b68;
        int i15 = 3;
        do
        {
            int n = *Pointer<uint32_t>(i13);
            int n2 = *Pointer<uint32_t>(i13 + 4);
            i13 += 8;
            i15--;
            *Pointer<uint32_t>(i14) = n;
            *Pointer<uint32_t>(i14 + 4) = n2;
            i14 += 8;
        } while (turn(i15 > 0));
        int i16 = 0x1dc5070;
        int i17 = 0x1dd5b80;
        int i18 = 4176;
        do
        {
            int n = *Pointer<uint32_t>(i16);
            int n2 = *Pointer<uint32_t>(i16 + 4);
            i16 += 8;
            i18--;
            *Pointer<uint32_t>(i17) = n;
            *Pointer<uint32_t>(i17 + 4) = n2;
            i17 += 8;
        } while (turn(i18 > 0));
        int i19 = 0x1dcd2f0;
        int i20 = 0x1ddde00;
        int i21 = 200;
        do
        {
            int n = *Pointer<uint32_t>(i19);
            int n2 = *Pointer<uint32_t>(i19 + 4);
            i19 += 8;
            i21--;
            *Pointer<uint32_t>(i20) = n;
            *Pointer<uint32_t>(i20 + 4) = n2;
            i20 += 8;
        } while (turn(i21 > 0));
        int i22 = 0x1dcd930;
        int i23 = 0x1dde440;
        int i24 = 480;
        do
        {
            int n = *Pointer<uint32_t>(i22);
            int n2 = *Pointer<uint32_t>(i22 + 4);
            i22 += 8;
            i24--;
            *Pointer<uint32_t>(i23) = n;
            *Pointer<uint32_t>(i23 + 4) = n2;
            i23 += 8;
        } while (turn(i24 > 0));
        int i25 = 0x1dce830;
        int i26 = 0x1ddf340;
        int i27 = 800;
        do
        {
            int n = *Pointer<uint32_t>(i25);
            int n2 = *Pointer<uint32_t>(i25 + 4);
            i25 += 8;
            i27--;
            *Pointer<uint32_t>(i26) = n;
            *Pointer<uint32_t>(i26 + 4) = n2;
            i26 += 8;
        } while (turn(i27 > 0));
        int i28 = 0x1dd0130;
        int i29 = 0x1de0c40;
        int i30 = 32;
        do
        {
            int n = *Pointer<uint32_t>(i28);
            int n2 = *Pointer<uint32_t>(i28 + 4);
            i28 += 8;
            i30--;
            *Pointer<uint32_t>(i29) = n;
            *Pointer<uint32_t>(i29 + 4) = n2;
            i29 += 8;
        } while (turn(i30 > 0));
        uraDungeonMap().roomCount = mainDungeonMap().roomCount;
        int i31 = 0x1dd0240;
        int i32 = 0x1de0d50;
        int i33 = 192;
        do
        {
            int n = *Pointer<uint32_t>(i31);
            int n2 = *Pointer<uint32_t>(i31 + 4);
            i31 += 8;
            i33--;
            *Pointer<uint32_t>(i32) = n;
            *Pointer<uint32_t>(i32 + 4) = n2;
            i32 += 8;
        } while (turn(i33 > 0));
        uraDungeonMap().treasureBoxCount = mainDungeonMap().treasureBoxCount;
        uraDungeonMap().treasureBoxTop0 = mainDungeonMap().treasureBoxTop0;
        uraDungeonMap().treasureBoxModel0 = mainDungeonMap().treasureBoxModel0;
        uraDungeonMap().treasureBoxCollision = mainDungeonMap().treasureBoxCollision;
        uraDungeonMap().treasureBoxTop1 = mainDungeonMap().treasureBoxTop1;
        uraDungeonMap().treasureBoxModel1 = mainDungeonMap().treasureBoxModel1;
        uraDungeonMap().treasureBoxCollision1 = mainDungeonMap().treasureBoxCollision1;
        uraDungeonMap().nearWaterModel = mainDungeonMap().nearWaterModel;
        int i34 = 0x1dd0860;
        int i35 = 0x1de1370;
        int i36 = 32;
        do
        {
            int n = *Pointer<uint32_t>(i34);
            int n2 = *Pointer<uint32_t>(i34 + 4);
            i34 += 8;
            i36--;
            *Pointer<uint32_t>(i35) = n;
            *Pointer<uint32_t>(i35 + 4) = n2;
            i35 += 8;
        } while (turn(i36 > 0));
        uraDungeonMap().atlaBallCount = mainDungeonMap().atlaBallCount;
        uraDungeonMap().atlaBallModel = mainDungeonMap().atlaBallModel;
        uraDungeonMap().atlaBallCollision = mainDungeonMap().atlaBallCollision;
        int i37 = 0x1dd096c;
        int i38 = 0x1de147c;
        int i39 = 12;
        do
        {
            int n = *Pointer<uint32_t>(i37);
            int n2 = *Pointer<uint32_t>(i37 + 4);
            i37 += 8;
            i39--;
            *Pointer<uint32_t>(i38) = n;
            *Pointer<uint32_t>(i38 + 4) = n2;
            i38 += 8;
        } while (turn(i39 > 0));
        uraDungeonMap().mapNumber = mainDungeonMap().mapNumber;
        MAP_NPC_MODEL_assign(0x1de14e0, AddressOf(MainDungeonMap, npcs[0]));
        MAP_NPC_MODEL_assign(AddressOf(g_CScript, gap5EC[1828]), AddressOf(MainDungeonMap, npcs[1]));
        MAP_NPC_MODEL_assign(AddressOf(g_CScript, gap5EC[6740]), AddressOf(MainDungeonMap, npcs[2]));
        MAP_NPC_MODEL_assign(AddressOf(g_CScript, gap5EC[11652]), AddressOf(MainDungeonMap, npcs[3]));
        int i40 = 0x1dd5690;
        int i41 = 0x1de61a0;
        int i42 = 12;
        do
        {
            int n = *Pointer<uint32_t>(i40);
            int n2 = *Pointer<uint32_t>(i40 + 4);
            i40 += 8;
            i42--;
            *Pointer<uint32_t>(i41) = n;
            *Pointer<uint32_t>(i41 + 4) = n2;
            i41 += 8;
        } while (turn(i42 > 0));
        int i43 = DngEventMan.address;
        int i44 = UraEventMan.address;
        int i45 = 320;
        do
        {
            Quad quad = *Pointer<Quad>(i43);
            Quad quad2 = *Pointer<Quad>(i43 + 16);
            i43 += 32;
            i45--;
            *Pointer<Quad>(i44) = quad;
            *Pointer<Quad>(i44 + 16) = quad2;
            i44 += 32;
        } while (turn(i45 > 0));
        for (int i46 = 0; turn(i46 < 96); i46++)
        {
            UraEventMan->slots[i46].event = nullptr;
            UraEventMan->slots[i46].active = 0;
            UraEventMan->slots[i46].used = 0;
            UraEventMan->slots[i46].word30 = 0;
            UraEventMan->slots[i46].word3C = -1;
        }
        for (int i46 = 0; turn(i46 < 48); i46++)
        {
            Member(DngEvent, kind, uint32_t(i46 * 80 + 0x1dde448)) = -1;
            Member(DngEvent, word2C, uint32_t(i46 * 80 + 0x1dde46c)) = 0;
        }
        for (int i46 = 0; turn(i46 < 24); i46++)
        {
            Pointer<DngTreasureBox>(i46 * 64 + 0x1de0d50)->used = 0;
            Member(DngTreasureBox, angle, uint32_t(i46 * 64 + 0x1de0d7c)) = 0.0f;
            Member(DngTreasureBox, itemTrap, uint32_t(i46 * 64 + 0x1de0d80)) = 0;
        }
        uraDungeonMap().treasureBoxCount = 0;
        for (int i46 = 0; turn(i46 < 8); i46++)
            Member(DngAtlaBall, active, uint32_t(i46 * 32 + 0x1de1384)) = 0;
        uraDungeonMap().atlaBallCount = 0;
        for (int i46 = 0; turn(i46 < 4); i46++)
            Member(DngRoomLink, boxSet, uint32_t(i46 * 24 + 0x1de148c)) = 0;
        CDungeonMap_buildRandomMap(UraDungeonMap, 6, 0);
        CDungeonMap_buildEventData(UraDungeonMap, w.dunStatus->floor, uraDungeonMap().mapNumber, 0);
        CDungeonMap_FlushCheckMask.from(0x1db913c)(UraDungeonMap);
        CDungeonMap_DrawMapCalc(UraDungeonMap, uraDungeonMap().mapNumber);
        CDungeonEventMan_SetupEvent(UraEventMan, UraDungeonMap, uraDungeonMap().mapNumber);
        w.nowDngMap = MainDungeonMap;
        w.dunEventMan = DngEventMan.address;
        CUserStatus_ClearEventFlag(w.dunStatus);
        w.btUraDungeon = 0;
        w.dunMapReady = 0;
        w.equipMasuisyou = 0;
    }

    // void BtCleatFreeMap(): a fixed (free) floor built.
    DC_OVERLAY_FUNCTION(dun, 0x1db91c0, "BtCleatFreeMap__Fv", void, BtCleatFreeMap, ())
    {
        World &w = world();
        CDungeonMap_buildEventData(MainDungeonMap, w.dunStatus->floor, mainDungeonMap().mapNumber, 1);
        CDungeonMap_FlushCheckMask.from(0x1db91fc)(MainDungeonMap);
        CDungeonMap_DrawMapCalc(MainDungeonMap, mainDungeonMap().mapNumber);
        CDungeonEventMan_SetupEvent(DngEventMan, MainDungeonMap, mainDungeonMap().mapNumber);
        int dunFreeMapTexture = w.dunFreeMapTexture;
        for (int i = 0; turn(i < 32); i++)
        {
            MainRandomItem->kinds[i] = -1;
            MainRandomItem->pendingItems[i] = -1;
            MainRandomItem->getErrors[i] = 0;
        }
        mainRandomItem().freeMapTexture = dunFreeMapTexture;
        w.dunRandomItem = MainRandomItem.address;
        CUserStatus_ClearEventFlag(w.dunStatus);
        w.btUraDungeon = 0;
        w.nowDngMap = MainDungeonMap;
        w.dunEventMan = DngEventMan.address;
        w.dunMapReady = 0;
        w.equipMasuisyou = 0;
    }

    // void LoadBaseTexture(): the dungeon's base textures loaded (by dunNumber).
    DC_OVERLAY_FUNCTION(dun, 0x1dabd80, "LoadBaseTexture__Fv", void, LoadBaseTexture, ())
    {
        Frame<0x4d0> frame;
        Pointer<LoadBaseTextureFrame> loadBaseTextureFrame(frame + 0x0);
        World &w = world();
        sprintf(int(baseTexData().name2), int(0x1dc2be0 /* "gatekey0%d.img" */), int(w.dunNumber + 1));
        LoadFile(0x1dc2bf0 /* "dun/pack/teximg2.pac" */, w.readBuffer, 0);
        wait_now_loading_vsync();
        int i = 0;
        for (;;)
        {
            int n = *Pointer<uint32_t>(AddressOf(texdata_5, gap000[i * 12]).address);
            if (!n)
            {
                loadBaseTextureFrame->textures[i].name = 0;
                CTextureManager_LoadTextureBlock2(TexManager, -1, frame + 0x40);
                return;
            }
            loopTurned();
            if (int8_t(*Pointer<uint8_t>(n)) == 35)
                loadBaseTextureFrame->textures[i].name = n;
            else
            {
                int packFile2 = GetPackFile2(w.readBuffer, n, frame + 0x4cc);
                if (packFile2)
                    loadBaseTextureFrame->textures[i].name = packFile2;
                else
                {
                    printf(int(0x1dc2c10 /* "Error::Pack->FileNotFound [%d]%s!!\n" */), i, n);
                    game_exit2(-1);
                }
            }
            loadBaseTextureFrame->textures[i].slot = *Pointer<uint32_t>(AddressOf(texdata_5, gap000[i * 12 + 4]).address);
            i++;
        }
    }
    DC_OVERLAY_WAITS(dun, 0x1dabd80);

    // void BtArrengeMonstor(): the floor's monsters arranged (the back dungeon's).
    DC_OVERLAY_FUNCTION(dun, 0x1db92e0, "BtArrengeMonstor__Fv", void, BtArrengeMonstor, ())
    {
        World &w = world();
        CMonstorUnit_CleanViewMonstor(w.nowMonstorUnit, w.btUraDungeon);
        CMonstorUnit_ArrangementPos(w.nowMonstorUnit, MainDungeonMap, 15, -1, 0);
    }

    // void LoaderInit(): the dungeon's loader set up (its read buffer).
    DC_OVERLAY_FUNCTION(dun, 0x1dc1420, "LoaderInit__Fv", void, LoaderInit, ())
    {
        BufferAllClear();
        MGSetBGColor2(32.0f, 96.0f, 12.0f, 128.0f);
        CTextureManager_Initialize(TexManager, 16352);
        CTextureManager_EnterTextureFile(TexManager, texdata2);
        CTextureManager_LoadTextureBlock(TexManager, -1, world().readBuffer);
        dunLoaderFont().texName = 0x1dc2e68 /* "dbgwork" */;
        dunLoaderFont().x = 32;
        dunLoaderFont().y = 16;
        dunLoaderFont().boxW = 256;
        dunLoaderFont().boxH = 224;
        dunLoaderFont().texAlpha = 96;
        edEventInfo().mapJumpBgmPlay = 1;
    }

    // LoadTempTexture(char **, int, char *): it calls LoadFile, wait_now_loading_vsync,
    // CTextureManager::DeleteTextureBlock, CTextureManager::LoadTextureBlockEX.
    DC_OVERLAY_FUNCTION(dun, 0x1dabed0, "LoadTempTexture__FPPciPc", int, LoadTempTexture, (int a0, int a1, int a2))
    {
        Frame<0xc0> frame;
        Pointer<LoadTempTextureFrame> loadTempTextureFrame(frame + 0x0);
        Pointer<FileSize> fileSize(frame + 0xbc);
        int i = a2;
        int i2 = 0x1dc26d0;
        int i3 = frame + 0x60;
        int i4 = 5;
        do
        {
            Quad quad = *Pointer<Quad>(i2);
            i2 += 16;
            i4--;
            *Pointer<Quad>(i3) = quad;
            i3 += 16;
        } while (turn(i4 > 0));
        *Pointer<uint32_t>(i3) = *Pointer<uint32_t>(i2);
        int i5 = 0;
        int i6 = 0;
        for (;;)
        {
            int n = *Pointer<uint32_t>(a0 + i5 * 4);
            if (!n)
            {
                CTextureManager_DeleteTextureBlock(TexManager, a1);
                CTextureManager_LoadTextureBlockEX(TexManager, a1, frame + 0x60);
                return i6;
            }
            loopTurned();
            LoadFile(n, i, fileSize);
            wait_now_loading_vsync();
            int size = fileSize->size;
            i6 += size;
            loadTempTextureFrame->textures[i5].slot = a1;
            loadTempTextureFrame->textures[i5].name = i;
            i += ((size >> 6) + 1) << 6;
            i5++;
        }
    }
    DC_OVERLAY_WAITS(dun, 0x1dabed0);

    // SetTempTexture(int, char *): it calls CTextureManager::DeleteTextureBlock, CTextureManager::LoadTextureBlockEX.
    DC_OVERLAY_FUNCTION(dun, 0x1dabff0, "SetTempTexture__FiPc", int, SetTempTexture, (int a0, int a1))
    {
        Frame<0x40> frame;
        Pointer<TextureFileEntry> textureFileEntry(frame + 0x20);
        uint64_t dword10 = tempTextureList().dword10;
        *Pointer<Quad>(textureFileEntry.address) = *Pointer<Quad>(0x1dc2730);
        *Pointer<uint64_t>(textureFileEntry.address + 16) = dword10;
        textureFileEntry->slot = a0;
        textureFileEntry->name = a1;
        CTextureManager_DeleteTextureBlock(TexManager, a0);
        return CTextureManager_LoadTextureBlockEX(TexManager, a0, textureFileEntry);
    }

    // MemoryMapDump(): it calls printf, CTextureManager::print_buff_info.
    DC_OVERLAY_FUNCTION(dun, 0x1dac070, "MemoryMapDump__Fv", void, MemoryMapDump, ())
    {
        printf(int(0x1dc2c40), int(mainModelBuffer().used), 38000);
        printf(int(0x1dc2c60), int(motionData().used), 10000);
        printf(int(0x1dc2c80), int(charaModelBuffer().used), 210000);
        printf(int(0x1dc2ca0), int(masekiModelBuffer().used), 65000);
        printf(int(0x1dc2cc0), int(mapModelBuffer().used), 688000);
        printf(int(0x1dc2ce0), int(monstorModelBuffer().used), int(monstorModelBuffer().size));
        printf(int(0x1dc2d00), int(btSystemScriptFileBuffer().used), 35000);
        printf(int(0x1dc2d20), int(btStartLogoBuffer().used), 5000);
        printf(int(0x1dc2d40), int(btMesBuffer().used), 10500);
        printf(int(0x1dc2d60), int(btSteebMesBuffer().used), 3500);
        CTextureManager_print_buff_info(TexManager);
    }

    // ResetMovePower(): a leaf (no calls).
    DC_OVERLAY_FUNCTION(dun, 0x1dc1400, "ResetMovePower__Fv", void, ResetMovePower, ())
    {
        btActStatus().lungeSpeed = 0.0f;
        btActStatus().lungeDecay = 0.0f;
    }
}
