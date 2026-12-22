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
        Pointer<FMatrix> light2(frame + 0x40);
        Pointer<FMatrix> color2(frame + 0x80);
        Pointer<FMatrix> matrix(frame + 0xc0);
        Pointer<FMatrix> matrix2(frame + 0x100);
        Pointer<FVector> local(frame + 0x140);
        Pointer<FVector> vector(frame + 0x150);
        Pointer<FVector> direction(frame + 0x160);
        Pointer<FVector> out(frame + 0x170);
        Pointer<FMatrix> matrix3(frame + 0x180);
        Pointer<FVector> color3(frame + 0x1c0);
        Pointer<FVector> color4(frame + 0x1d0);
        World &w = world();
        static constexpr uint32_t kColour[] = {0x3f560000, 0x3f7a0000, 0x3f290000, 0x3f000000};
        if (!btActStatus().charaOn && edEventInfo().npcDraw && edEventInfo().npcDrawShadow)
            return;
        MGGetPLight(light2, color2);
        sceVu0CopyMatrix(matrix, light2);
        sceVu0CopyMatrix(matrix2, color2);
        if (w.dunLampState)
        {
            Pointer<CFrame> frame2 = CFrame_SearchFrame(shortAtraEffect().rootFrame, kLampFrame);
            sceVu0CopyMatrix(matrix3, AddressOf(frame2, gap144[140]));
            local->x = drawMainUnitFrame->unitMatrix.m30;
            local->y = drawMainUnitFrame->unitMatrix.m31;
            local->z = drawMainUnitFrame->unitMatrix.m32;
            CFrame_GetWorldPosition(frame2, out, local);
            sceVu0CopyVector(vector, w.dunMainChara + 544);
            drawMainUnitFrame->toUnit.x = drawMainUnitFrame->unitPos.x - drawMainUnitFrame->cameraPos.x;
            direction->y = drawMainUnitFrame->unitPos.y - drawMainUnitFrame->cameraPos.y - 12.0f;
            direction->z = drawMainUnitFrame->unitPos.z - drawMainUnitFrame->cameraPos.z;
            Float x = drawMainUnitFrame->toUnit.x;
            Float y = direction->y;
            Float z = direction->z;
            Float dptofp2 = dptofp(sqrt(fptodp(x * x + y * y + z * z)));
            if (dptofp2 <= 10.0f)
                dptofp2 = 10.0f;
            Float f = 5.0f * (100.0f / (dptofp2 * dptofp2));
            sceVu0Normalize(direction, direction);
            drawMainUnitFrame->toUnit.x *= f;
            direction->y *= f;
            direction->z *= f;
            drawMainUnitFrame->toUnit.w = 0.0f;
            drawMainUnitFrame->lights.m03 = drawMainUnitFrame->toUnit.x;
            drawMainUnitFrame->lights.m13 = direction->y;
            drawMainUnitFrame->lights.m23 = direction->z;
            drawMainUnitFrame->lights.m33 = 0.0f;
            Float dunLampLevel = w.dunLampLevel;
            for (uint32_t n = 0; n < 4; n++)
                *Pointer<uint32_t>(frame + 0xb0 + 4 * n) = (Float::raw(kColour[int(n)]) * dunLampLevel).bits;
        }
        MGSetPLight(light2, color2);
        MGGetAmbient(color4);
        MGGetAmbient(color3);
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
            unitAmbientAnime(color3);
        }
        MGSetAmbient(color3);
        CTextureManager_ReloadTexture(TexManager, 0, 17);
        CCharacter_TextureAnime(CharaMain, 17);
        CCharacter_Draw.from(0x1dae1f4)(CharaMain);
        Pointer<CCharacter> dunPlayerChara = w.dunPlayerChara;
        if (dunPlayerChara && dunPlayerChara->rootFrame && btActStatus().weaponDrawn)
        {
            CTextureManager_ReloadTexture(TexManager, 0, 29);
            Pointer<CCharacter> dunPlayerChara2 = w.dunPlayerChara;
            dunPlayerChara2->vtable->draw(dunPlayerChara2);
        }
        MGSetAmbient(color4);
        sceVu0CopyMatrix(light2, matrix);
        sceVu0CopyMatrix(color2, matrix2);
        MGSetPLight(light2, color2);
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
        Pointer<char> file(frame + 0x20);
        Pointer<char> name(frame + 0x60);
        Pointer<FileSize> fileSize(frame + 0x8c);
        World &w = world();
        w.dunClearedWord[1] = 0;
        w.dunPlayStarted = 0;
        w.dunAllDraw = 0;
        w.dunNumber = w.mainDungeon;
        w.dunStatus = CSaveData_GetDngStatus(w.saveDataPtr);
        CUserStatus_Init(w.dunStatus);
        if (btEventInfo().noStatusRecover != 1)
        {
            Pointer<CDngStatusData> dunStatus = w.dunStatus;
            for (int statusError = 0; turn(statusError < 6); statusError++)
            {
                dunStatus->hp[statusError] = uint16_t(dunStatus->hpMax[statusError]);
                dunStatus->statusErrors[statusError] = 0;
                dunStatus->statusTimers[statusError] = 0;
            }
            dunStatus->limitZone = -1;
        }
        w.dunStatus->dungeon = w.dunNumber;
        sceVu0CopyMatrix(main_light, ZeroMatrix);
        sceVu0CopyMatrix(main_lightcolor, def_lightcolor);
        sceVu0CopyVector(main_ambientlight, def_ambientlight);
        sceVu0CopyMatrix(sub_light, ZeroMatrix);
        sceVu0CopyMatrix(sub_lightcolor, def_lightcolor);
        sceVu0CopyVector(sub_ambientlight, def_ambientlight);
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
        w.dunCamera = MainCamera_3.as<CCamera>();
        w.nowDngMap = MainDungeonMap;
        CDungeonMap_initalize(w.nowDngMap);
        CTextureAnime_Initialize(BtTexAnime, BtTexAnimeData, 96);
        for (int event2 = 0; turn(event2 < 64); event2++)
        {
            DngEventMan->events[event2].name[0] = 0;
            DngEventMan->events[event2].word20 = -1;
            DngEventMan->events[event2].partsId = -1;
            DngEventMan->events[event2].active = 0;
            DngEventMan->events[event2].used = 0;
        }
        for (int slot = 0; turn(slot < 96); slot++)
        {
            DngEventMan->slots[slot].event = nullptr;
            DngEventMan->slots[slot].active = 0;
            DngEventMan->slots[slot].used = 0;
            DngEventMan->slots[slot].word30 = 0;
            DngEventMan->slots[slot].word3C = -1;
        }
        w.dunEventMan = DngEventMan.address;
        w.dunMapCalc = 0;
        for (int model = 0; turn(model < 12); model++)
        {
            g_DranMapField->models[model].vtable->initialize(AddressOf(g_DranMapField, models[model]));
            Element(DranMapField, colFrames, uint32_t(AddressOf(Chara_3 + 3, texAnime.current[model + 21]).address)) = nullptr;
            Element(DranMapField, pieceStates, uint32_t(AddressOf(Chara_3 + 3, texAnime.frames[model + 9]).address)) = 3;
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
            *AddressOf(g_OzumondFire, gap000[i * 4 + 2560]).as<uint32_t>() = 1;
            *AddressOf(g_OzumondFire, gap000[i * 4 + 3072]).as<uint32_t>() = -1;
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
        for (int alloc = 0; turn(alloc < 16); alloc++)
            MainMonstorUnit->allocs[alloc] = MonstorScriptBuffer + alloc;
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
        for (int slotModel = 0; turn(slotModel < 4); slotModel++)
        {
            g_activeItem->itemIds[slotModel] = -1;
            g_activeItem->slotModels[slotModel] = -1;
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
        dngMes1().glyphBuf = MesWinTexBuff_01.as<char>();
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
        dngMes2().glyphBuf = MesWinTexBuff_02.as<char>();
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
        for (int number = 0; turn(number < 8); number++)
            DngMesStb->numbers[number] = 0;
        dngMesStb().number = 0;
        dngMesStb().numberSigned = 0;
        dngMesStb().numberZero = 1;
        dngMesStb().numberNarrow = 0;
        dngMesStb().extraW = -1;
        dngMesStb().extraH = -1;
        dngMesStb().cursorLine = -1;
        dngMesStb().cursorY = 0;
        dngMesStb().cursorOnly = 0;
        for (int line = 0; turn(line < 10); line++)
        {
            DngMesStb->lines[line].x = -1;
            DngMesStb->lines[line].y = -1;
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
        dngMesStb().glyphBuf = MesWinTexBuff_11.as<char>();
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
        btEventMes0().glyphBuf = MesWinTexBuff_01.as<char>();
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
        btEventMes1().glyphBuf = MesWinTexBuff_02.as<char>();
        int readBuffer = btMesBuffer().base + (btMesBuffer().used << 4);
        sprintf(file, 0x1dc2da0 /* "dun/message/ww_mes/dunmsd00_%d.mes" */, w.languageCode);
        LoadFile(file, readBuffer, fileSize);
        wait_now_loading_vsync();
        ClsMes_SetBuff(DngMes1, readBuffer);
        ClsMes_SetBuff(DngMes2, readBuffer);
        MonsterNameInit(DngMes2, readBuffer, MesWinTexBuff_02);
        ClsMes_SetBuff(BtEventMes0, readBuffer);
        CDataAlloc2_1_Alloc(BtMesBuffer, (((fileSize->size >> 6) + 1) << 6) >> 4);
        CDataAlloc2_1_Align64(BtMesBuffer);
        int readBuffer2 = btMesBuffer().base + (btMesBuffer().used << 4);
        sprintf(file, 0x1dc2dd0 /* "dun/message/ww_mes/font18_%d.mes" */, w.languageCode);
        LoadFile(file, readBuffer2, fileSize);
        wait_now_loading_vsync();
        ClsMes_SetBuff(BtEventMes1, readBuffer2);
        CDataAlloc2_1_Alloc(BtMesBuffer, (((fileSize->size >> 6) + 1) << 6) >> 4);
        CDataAlloc2_1_Align64(BtMesBuffer);
        int readBuffer3 = btMesBuffer().base + (btMesBuffer().used << 4);
        LoadFile(0x1dc2e00 /* "meswin/system14e.bin" */, readBuffer3, fileSize);
        wait_now_loading_vsync();
        CDataAlloc2_1_Alloc(BtMesBuffer, (fileSize->size >> 4) + 1);
        ClsMes_SetBuff_system(DngMes1, w.systemMesEntry);
        ClsMes_SetBuff_system(DngMes2, w.systemMesEntry);
        ClsMes_SetBuff_system(BtEventMes0, readBuffer3);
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
        if (w.dunStatus->deepestFloors[dunNumber] == -1)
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
        w.dunWepReadyTexture = CTextureManager_GetTexture2(TexManager, 0x1dc2e18 /* "wepready" */, -1).address;
        w.dunStayFrameTexture = CTextureManager_GetTexture2(TexManager, 0x1dc2e28 /* "stayframe" */, -1).address;
        w.dunShadowBufTexture = CTextureManager_GetTexture2(TexManager, 0x1dc2e38 /* "shadow_buf" */, -1).address;
        sprintf(name, 0x1dc2e48 /* "gatekey0%d" */, w.dunNumber + 1);
        w.dunFreeMapTexture = CTextureManager_GetTexture2(TexManager, name, -1).address;
        if (!w.dunFreeMapTexture)
            printf(0x1dc2e58 /* "******** ERR\n" */);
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
        Pointer<FMatrix> cameraMatrix(frame + 0x50);
        Pointer<FVector> pos(frame + 0x90);
        Pointer<FMatrix> matrix(frame + 0xa0);
        Pointer<FMatrix> matrix2(frame + 0xe0);
        Pointer<FVector> vector(frame + 0x120);
        Pointer<FVector> vector2(frame + 0x130);
        Pointer<FVector> vector3(frame + 0x140);
        Pointer<IntRect> intRect(frame + 0x150);
        Pointer<FVector> player(frame + 0x160);
        Pointer<FVector> vector4(frame + 0x170);
        Pointer<FVector> color2(frame + 0x180);
        Pointer<FVector> position(frame + 0x190);
        Pointer<FVector> position2(frame + 0x1a0);
        Pointer<FVector> position3(frame + 0x1b0);
        Pointer<FVector> vector5(frame + 0x1c0);
        Pointer<FVector> position4(frame + 0x1d0);
        Pointer<FVector> rotation(frame + 0x1e0);
        Pointer<FVector> position5(frame + 0x1f0);
        Pointer<FVector> vector6(frame + 0x200);
        Pointer<FVector> out(frame + 0x210);
        Pointer<FVector> vector7(frame + 0x220);
        Pointer<int> value(frame + 0x230);
        Pointer<IntRect> intRect2(frame + 0x630);
        Pointer<GsTex0Reg> gsTex0Reg(frame + 0x680);
        Pointer<GsTex0Reg> gsTex0Reg2(frame + 0x688);
        Pointer<GsAlphaFields> gsAlphaFields(frame + 0x690);
        Pointer<GsZbufFields> gsZbufFields(frame + 0x698);
        Pointer<uint8_t> gsZbufReg(frame + 0x698);
        edEventInfo().playerTexAnime = 0;
        CCamera_GetPos(world().dunCamera, pos);
        CCamera_GetCameraMatrix(world().dunCamera, cameraMatrix);
        sceVu0UnitMatrix(matrix2);
        sceVu0MulMatrix(matrix, matrix2, cameraMatrix);
        MGSetViewMatrix2(matrix, pos);
        SndSetCamera(world().dunCamera);
        if (!world().dunAllDraw)
        {
            if (world().btItemIconLoaded)
            {
                CTextureManager_ReloadTexture(TexManager, 0, 40);
                DngActiveItemTextureCopy();
                DngActiveWeaponTextureCopy();
                world().btItemIconLoaded = 0;
            }
            EdFadeInOut();
            return;
        }
        if (!world().dunMapCalc)
        {
            MGSetPLight(main_light, main_lightcolor);
            MGSetAmbient(main_ambientlight);
            int dunBgColour = world().dunBgColour[0];
            Float red;
            if (dunBgColour >= 0)
                red = Float(dunBgColour);
            else
            {
                Float f = Float(int((uint32_t(dunBgColour) >> 1) | (dunBgColour & 1)));
                red = f + f;
            }
            int dunBgColour2 = world().dunBgColour[1];
            Float green;
            if (dunBgColour2 >= 0)
                green = Float(dunBgColour2);
            else
            {
                Float f = Float(int((uint32_t(dunBgColour2) >> 1) | (dunBgColour2 & 1)));
                green = f + f;
            }
            int dunBgColour3 = world().dunBgColour[2];
            Float blue;
            if (dunBgColour3 >= 0)
                blue = Float(dunBgColour3);
            else
            {
                Float f = Float(int((uint32_t(dunBgColour3) >> 1) | (dunBgColour3 & 1)));
                blue = f + f;
            }
            MGSetBGColor2(red, green, blue, 128.0f);
            MGSetFogParm(mainFogRate().fogNear, mainFogRate().fogFar, world().dunFogColour[0], world().dunFogColour[1], world().dunFogColour[2], mainFogRate().fogParam2, mainFogRate().fogParam3);
        }
        else
        {
            MGSetPLight(sub_light, sub_lightcolor);
            MGSetAmbient(sub_ambientlight);
            int dunBgColour2 = world().dunBgColour2[0];
            Float red;
            if (dunBgColour2 >= 0)
                red = Float(dunBgColour2);
            else
            {
                Float f = Float(int((uint32_t(dunBgColour2) >> 1) | (dunBgColour2 & 1)));
                red = f + f;
            }
            int dunBgColour22 = world().dunBgColour2[1];
            Float green;
            if (dunBgColour22 >= 0)
                green = Float(dunBgColour22);
            else
            {
                Float f = Float(int((uint32_t(dunBgColour22) >> 1) | (dunBgColour22 & 1)));
                green = f + f;
            }
            int dunBgColour23 = world().dunBgColour2[2];
            Float blue;
            if (dunBgColour23 >= 0)
                blue = Float(dunBgColour23);
            else
            {
                Float f = Float(int((uint32_t(dunBgColour23) >> 1) | (dunBgColour23 & 1)));
                blue = f + f;
            }
            MGSetBGColor2(red, green, blue, 128.0f);
            MGSetFogParm(subFogRate().fogNear, subFogRate().fogFar, world().dunFogColour2[0], world().dunFogColour2[1], world().dunFogColour2[2], subFogRate().fogParam2, subFogRate().fogParam3);
        }
        if (world().btItemIconLoaded)
        {
            CTextureManager_ReloadTexture(TexManager, 0, 40);
            DngActiveItemTextureCopy();
            DngActiveWeaponTextureCopy();
            world().btItemIconLoaded = 0;
        }
        CTextureManager_ReloadTexture(TexManager, 0, 3);
        CTextureAnime_TexAnime(BtTexAnime, 3);
        CDungeonMap_DrawBGModel(world().nowDngMap, world().dunCamera);
        CDungeonMap_DrawDummyModel(world().nowDngMap, world().dunCamera);
        Pointer<DngMap> nowDngMap = world().nowDngMap;
        if (nowDngMap->mapNumber == 1)
            CDungeonMap_DrawMap(nowDngMap, world().dunCamera, world().dunMainChara);
        else
            CDungeonMap_DrawMapFreeStyle(nowDngMap);
        CDranMapField_Draw(world().nowDranMapField);
        int btSmallBoxShown = world().btSmallBoxShown;
        if (!btSmallBoxShown && !world().btBigBoxShown)
        {
            sceVu0CopyVector(vector, world().dunMainChara + 544);
            CDungeonMap_DrawItemBox(world().nowDngMap, vector);
        }
        else
        {
            if (btSmallBoxShown)
                CMotionModel_Draw(g_itemOpenSmall);
            if (world().btBigBoxShown)
                CMotionModel_Draw(g_itemOpenBig);
        }
        if (world().dunEventMode)
        {
            *vector2 = *Pointer<FVector>(0x1dc2750);
            DepthOfField(vector2, 3, 64, 0);
        }
        if (!world().dunLampState)
        {
            CTextureManager_ReloadTexture(TexManager, 0, 22);
            sceVu0CopyVector(vector3, world().dunMainChara + 544);
            CDungeonMap_DrawAtraBoll(world().nowDngMap, vector3);
        }
        Draw_MainUnitShadow();
        if (btActStatus().charaOn && edEventInfo().npcDraw)
            Draw_MainUnit();
        if (!world().dunHudFlag2 && !world().dunEventMode)
            CMonstorUnit_DrawMonstor(world().nowMonstorUnit);
        if (world().dunWeaponFlag)
        {
            CTextureManager_ReloadTexture(TexManager, 0, 17);
            if (world().dunStatus->chara == 1)
                CCharacter_Draw(CharaHand);
            Pointer<CCharacter> dunPlayerChara = world().dunPlayerChara;
            if (dunPlayerChara && world().dunStatus->chara == 1 && dunPlayerChara->rootFrame && btActStatus().weaponDrawn)
            {
                CTextureManager_ReloadTexture(TexManager, 0, 29);
                Pointer<CCharacter> dunPlayerChara2 = world().dunPlayerChara;
                dunPlayerChara2->vtable->draw(dunPlayerChara2);
            }
        }
        if (world().dunEventMode)
        {
            for (int i = 0; turn(i < 6); i++)
            {
                if (g_EdEventInfo->npcDrawOf[i])
                {
                    CTextureManager_ReloadTexture(TexManager, 0, i + 32);
                    Pointer<CNPCharacter> nPCharacter = NPCUnit + i;
                    CCharacter_TextureAnime(nPCharacter, NPCUnit[i].textureGroup);
                    CNPCharacter_Draw(nPCharacter);
                    int beeNo = btEventInfo().beeNo;
                    if (i == beeNo)
                        DrawBee(NPCUnit[beeNo].rootFrame, 15);
                }
            }
        }
        CDungeonMap_DrawNPCDraw(world().nowDngMap);
        CMainItemModel_Draw(g_mainItemModel);
        CTextureManager_ReloadTexture(TexManager, 0, 6);
        DrawWaterLing();
        if (world().btWaterSplashed)
            CCharacter_Draw(Water_Splash);
        if (world().nowDngMap->mapNumber == 1)
        {
            CTextureManager_ReloadTexture(TexManager, 0, 13);
            MGGetFBuffTex(gsTex0Reg);
            *intRect = {0, 0, 640, 224};
            Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, 0x1dc2e98 /* "water" */, -1);
            gsTex0Reg2->value = texture->tex0;
            MGMoveImage(gsTex0Reg, intRect, gsTex0Reg2, 0, 0, 0);
            sceVu0CopyVector(player, world().dunMainChara + 544);
            CDungeonMap_DrawWater(world().nowDngMap, player, world().dunPaused);
        }
        if (!world().dunHudFlag && !world().dunEventMode)
        {
            CTextureManager_ReloadTexture(TexManager, 0, 19);
            CShockWave_Draw(world().dunBombLight, world().dunCamera);
            for (int i = 0; turn(i < 3); i++)
                CItemBombEffect_Draw(CBomb_2 + i * 192, world().dunCamera);
            for (int i = 0; turn(i < 5); i++)
                CSHOT_EFFECT_Draw(MasekiEffect + i * 41312);
            Pointer<CShotEffectPack> dunMonsterData = world().dunMonsterData;
            for (int i = 0; turn(i < 5); i++)
                CSHOT_EFFECT_Draw(AddressOf(dunMonsterData, effects[i]));
            CSHOT_EFFECT_Draw(world().dunShotEffect);
        }
        sceVu0CopyVector(vector4, world().dunMainChara + 544);
        CTextureManager_ReloadTexture(TexManager, 0, 14);
        CDungeonMap_DrawRaster(world().nowDngMap, world().dunMainChara);
        Pointer<DngMap> nowDngMap2 = world().nowDngMap;
        if (nowDngMap2->mapNumber == 1)
            CDungeonMap_DrawFire(nowDngMap2, world().dunMainChara, world().dunCamera);
        else
            CDungeonMap_DrawFireFreeStyle(nowDngMap2, world().dunMainChara, world().dunCamera);
        if (world().dunLampState && world().btAtraShortStarted)
        {
            CTextureManager_ReloadTexture(TexManager, 0, 28);
            CCharacter_Draw(g_shortAtraEffect);
        }
        if (world().btGateKeyShown)
        {
            CTextureManager_ReloadTexture(TexManager, 0, 28);
            MGDraw(world().btItemModel);
        }
        if (world().btSmallBoxShown)
        {
            MGGetAmbient(color2);
            CTextureManager_ReloadTexture(TexManager, 0, 22);
            CMotionModel_Draw(g_itemOpenSmallFx);
            CTextureManager_ReloadTexture(TexManager, 0, 28);
            sceVu0CopyVector(position, world().btItemModel + 544);
            sceVu0CopyVector(position2, position);
            if (!world().dunDrawSpinSet[0])
            {
                world().dunDrawSpin[0] = -3.1415927f;
                world().dunDrawSpinSet[0] = 1;
            }
            Float dunDrawSpin = world().dunDrawSpin[0] + 0.10471976f;
            world().dunDrawSpin[0] = dunDrawSpin;
            if (dunDrawSpin >= 3.1415927f)
                world().dunDrawSpin[0] -= 6.2831855f;
            Float f = 0.5f * sinf(world().dunDrawSpin[0]);
            position->y += f;
            CFrame_SetPosition(world().btItemModel, position);
            MGDraw(world().btItemModel);
            MGSetAmbient(color2);
            CFrame_SetPosition(world().btItemModel, position2);
        }
        if (world().btBigBoxShown)
        {
            CTextureManager_ReloadTexture(TexManager, 0, 22);
            MGDraw(itemOpenBigFx().mds);
            sceVu0CopyVector(position3, world().btItemModel + 544);
            sceVu0CopyVector(vector5, position3);
            if (!world().dunDrawSpinSet[1])
            {
                world().dunDrawSpin[1] = -3.1415927f;
                world().dunDrawSpinSet[1] = 1;
            }
            Float dunDrawSpin = world().dunDrawSpin[1] + 0.10471976f;
            world().dunDrawSpin[1] = dunDrawSpin;
            if (dunDrawSpin >= 3.1415927f)
                world().dunDrawSpin[1] -= 6.2831855f;
            Float sinf2 = sinf(world().dunDrawSpin[1]);
            position3->y += 0.03f * sinf2;
            CFrame_SetPosition(world().btItemModel, position3);
            CTextureManager_ReloadTexture(TexManager, 0, 28);
            MGDraw(world().btItemModel);
        }
        if (world().dunSeStopped)
        {
            CTextureManager_ReloadTexture(TexManager, 0, 11);
            sceVu0CopyVector(position4, AddressOf(CharaMain, posX));
            CObject_GetRotation2(CharaMain, rotation);
            CCharacter_SetPosition(NewChangeFx, position4);
            CCharacter_SetRotation(NewChangeFx, rotation);
            CCharacter_Draw(NewChangeFx);
        }
        if (world().btEscapeShown)
        {
            CTextureManager_ReloadTexture(TexManager, 0, 28);
            CCharacter_Draw(EscapeEffect);
        }
        CDungeonMap_DrawTrapCircle(world().nowDngMap);
        CTextureManager_ReloadTexture(TexManager, 0, 1);
        if (!world().dunHudFlag2 && !world().dunEventMode)
            CMonstorUnit_DrawMonstorCursor(world().nowMonstorUnit);
        if (btEventInfo().eventStarted)
        {
            sceVu0CopyVector(position5, AddressOf(CharaMain, posX));
            position5->y += 22.0f;
            if (!world().dunDrawSpinSet[2])
            {
                world().dunDrawSpin[2] = -3.141592f;
                world().dunDrawSpinSet[2] = 1;
            }
            Float dunDrawSpin = world().dunDrawSpin[2] + 0.104719736f;
            world().dunDrawSpin[2] = dunDrawSpin;
            if (dunDrawSpin >= 3.141592f)
                world().dunDrawSpin[2] -= 6.283184f;
            Float f = 0.5f * sinf(world().dunDrawSpin[2]);
            position5->y += f;
            uint64_t heights45 = dunCharaHitHeights().heights45;
            *Pointer<Quad>(frame + 0x640) = *Pointer<Quad>(0x1dc1b40);
            *AddressOf(dunMainDrawFrame, heights[4]).as<uint64_t>() = heights45;
            position5->y += dunMainDrawFrame->heights[world().dunStatus->chara] - 15.0f;
            CFrame_SetPosition(world().dunBicModel, position5);
            MGDraw(world().dunBicModel);
            btEventInfo().eventStarted = 0;
        }
        if (!world().btScriptActive && !world().debugStatus.setting28)
        {
            setbilinear(0);
            if (!*autoDemo && !world().dunHudFlag2)
            {
                setTargetCursor(world().dunTarget);
                if (world().dunLockOnSet)
                {
                    MGDraw(world().dunLockOnFrame);
                    world().dunLockOnSet = 0;
                }
                setbilinear(0);
            }
            if (world().dunLockOn != -1 && world().dunLockOn2)
            {
                sceVu0CopyVector(g_iventPos, AddressOf(CharaMain, posX));
                iventPos().y += 22.0f;
                if (!world().dunDrawSpinSet[3])
                {
                    world().dunDrawSpin[3] = -3.141592f;
                    world().dunDrawSpinSet[3] = 1;
                }
                Float dunDrawSpin = world().dunDrawSpin[3] + 0.104719736f;
                world().dunDrawSpin[3] = dunDrawSpin;
                if (dunDrawSpin >= 3.141592f)
                    world().dunDrawSpin[3] -= 6.283184f;
                Float f = 0.5f * sinf(world().dunDrawSpin[3]);
                iventPos().y += f;
                uint64_t heights45 = dunCharaHitHeights().heights45;
                *Pointer<Quad>(frame + 0x660) = *Pointer<Quad>(0x1dc1b40);
                *AddressOf(dunMainDrawFrame, heights2[4]).as<uint64_t>() = heights45;
                iventPos().y += dunMainDrawFrame->heights2[world().dunStatus->chara] - 15.0f;
                CFrame_SetPosition(world().dunBicModel, g_iventPos);
            }
            if (bombInfo().aiming)
            {
                CFrame_SetPosition(world().dunBombLockModel, g_BombInfo);
                MGDraw(world().dunBombLockModel);
            }
            if (!world().dunHudFlag && !world().dunEventMode)
            {
                MGSetGsZBUF(0);
                CRandomItem_Draw(world().dunRandomItem);
                CStealItem_Draw(StealItem);
            }
            if (!*autoDemo)
            {
                CTextureManager_ReloadTexture(TexManager, 0, 18);
                gsAlphaFields.as<GsAlphaReg>()->value = *mgAlpha;
                gsAlphaFields->blend &= -4;
                gsAlphaFields->blend = (gsAlphaFields->blend & -13) | 8;
                gsAlphaFields->blend &= -49;
                gsAlphaFields->blend = (gsAlphaFields->blend & -193) | 64;
                MGSetGsALPHA(gsAlphaFields);
                gsZbufFields.as<GsZbufReg>()->value = *mgZBuffer;
                gsZbufFields->mask = (gsZbufFields->mask & -2) | 1;
                MGSetGsZBUF(gsZbufReg);
                for (int i = 0; turn(i < 4); i++)
                    CWeaponElement_Draw(CWeaponElFx + i * 1984);
                CHitMark_Draw(WeaponCrashEffect);
                for (int i = 0; turn(i < 16); i++)
                {
                    int n = i * 17;
                    CHitMark_Draw(HitMark + n * 96);
                    int n2 = i << 5;
                    CHitPointMark_Draw(n2 + HitPointMark.address);
                    CHitPointMark_Draw(n2 + MyHitPointMark.address);
                }
                CHealEffect_Draw(g_HealEffect);
                if (!world().dunHudFlag && !world().dunEventMode)
                {
                    CSHOT_draw(world().dunShots);
                    CHIT_MACHINGUN_EFFECT_Draw(OzumondShotEffect);
                    CSHOT_FIREBAR_Draw(g_OzumondFire);
                }
                CWeaponEffect_Draw(g_CWeaponFx);
                CRunEffect_Step(CRunFx_2);
                CRunEffect_Draw(CRunFx_2);
                MGSetGsALPHA(0);
                MGSetGsZBUF(0);
            }
            if (world().dunFloorTitle == 1 && !btEventInfo().floorTitleOff)
            {
                world().dunStartLogoTexture = CTextureManager_GetTexture2(TexManager, floor_name, -1).address;
                int n = 0;
                int n2 = 0;
                if (world().dunStatus->floor >= 9)
                    n2 = -36;
                CTextureManager_ReloadTexture(TexManager, 0, 8);
                if (!world().languageCode)
                {
                    int dunNumber = world().dunNumber;
                    if (uint32_t(dunNumber) < 6)
                    {
                        jumpTable();
                        switch (dunNumber)
                        {
                        case 0:
                            set2DSprite3(0, world().dunStartLogoTexture, Rect(n2 + 226, 170, 114, 50), Rect(0, 0, 114, 50), uint8_t(rogoAlphaA().alpha));
                            set2DSprite3(0, world().dunStartLogoTexture, Rect(381, 170, 76, 50), Rect(114, 0, 76, 50), uint8_t(rogoAlphaA().alpha));
                            break;
                        case 1:
                            set2DSprite3(0, world().dunStartLogoTexture, Rect(190, 170, 190, 50), Rect(0, 0, 190, 50), uint8_t(rogoAlphaA().alpha));
                            n = 64;
                            break;
                        case 2:
                            set2DSprite3(0, world().dunStartLogoTexture, Rect(n2 + 245, 170, 76, 50), Rect(0, 0, 76, 50), uint8_t(rogoAlphaA().alpha));
                            set2DSprite3(0, world().dunStartLogoTexture, Rect(345, 170, 76, 50), Rect(76, 0, 76, 50), uint8_t(rogoAlphaA().alpha));
                            n = -36;
                            break;
                        case 3:
                            set2DSprite3(0, world().dunStartLogoTexture, Rect(232, 170, 152, 50), Rect(0, 0, 152, 50), uint8_t(rogoAlphaA().alpha));
                            n = 64;
                            break;
                        case 4:
                            set2DSprite3(0, world().dunStartLogoTexture, Rect(n2 + 215, 170, 76, 50), Rect(0, 0, 76, 50), uint8_t(rogoAlphaA().alpha));
                            set2DSprite3(0, world().dunStartLogoTexture, Rect(315, 170, 190, 50), Rect(76, 0, 190, 50), uint8_t(rogoAlphaA().alpha));
                            n = -64;
                            break;
                        default:
                            set2DSprite3(0, world().dunStartLogoTexture, Rect(309, 170, 152, 50), Rect(0, 0, 152, 50), uint8_t(rogoAlphaA().alpha));
                            n = -64;
                            break;
                        }
                    }
                    if (world().btUraDungeon)
                    {
                        set2DSprite3(0, world().dunStartLogoTexture, Rect(288, 230, 64, 56), Rect(314, 120, 64, 56), uint8_t(rogoAlphaA().alpha));
                    }
                    else if (world().dunStatus->limitZone >= 0)
                    {
                        set2DSprite3(0, world().dunStartLogoTexture, Rect(212, 230, 216, 48), Rect(0, 120, 216, 48), uint8_t(rogoAlphaA().alpha));
                    }
                }
                if (world().languageCode > 0)
                {
                    int dunNumber = world().dunNumber;
                    if (uint32_t(dunNumber) < 7)
                    {
                        jumpTable();
                        switch (dunNumber)
                        {
                        case 0:
                            set2DSprite3(0, world().dunStartLogoTexture, Rect(n2 + 290, 170, 45, 50), Rect(0, 0, 45, 50), uint8_t(rogoAlphaA().alpha));
                            n = -20;
                            break;
                        case 1:
                            set2DSprite3(0, world().dunStartLogoTexture, Rect(160, 170, 218, 50), Rect(0, 0, 218, 50), uint8_t(rogoAlphaA().alpha));
                            n = 64;
                            if (world().dunStatus->floor < 9)
                                n = 32;
                            break;
                        case 2:
                            set2DSprite3(0, world().dunStartLogoTexture, Rect(200, 170, 145, 50), Rect(0, 0, 145, 50), uint8_t(rogoAlphaA().alpha));
                            if (world().dunStatus->floor >= 9)
                                n = 32;
                            break;
                        case 3:
                            set2DSprite3(0, world().dunStartLogoTexture, Rect(n2 + 220, 170, 142, 50), Rect(0, 0, 142, 50), uint8_t(rogoAlphaA().alpha));
                            n = 16;
                            break;
                        case 4:
                            set2DSprite3(0, world().dunStartLogoTexture, Rect(n2 + 195, 170, 75, 50), Rect(0, 0, 75, 50), uint8_t(rogoAlphaA().alpha));
                            set2DSprite3(0, world().dunStartLogoTexture, Rect(315, 170, 192, 50), Rect(96, 0, 192, 50), uint8_t(rogoAlphaA().alpha));
                            n = -64;
                            break;
                        case 5:
                            set2DSprite3(0, world().dunStartLogoTexture, Rect(264, 170, 225, 50), Rect(0, 0, 225, 50), uint8_t(rogoAlphaA().alpha));
                            n = -128;
                            break;
                        default:
                            set2DSprite3(0, world().dunStartLogoTexture, Rect(n2 + 220, 170, 142, 50), Rect(0, 0, 142, 50), uint8_t(rogoAlphaA().alpha));
                            n = 16;
                            break;
                        }
                    }
                    if (world().btUraDungeon)
                    {
                        set2DSprite3(0, world().dunStartLogoTexture, Rect(272, 230, 96, 56), Rect(272, 120, 96, 56), uint8_t(rogoAlphaA().alpha));
                    }
                    else if (world().dunStatus->limitZone >= 0)
                    {
                        set2DSprite3(0, world().dunStartLogoTexture, Rect(212, 230, 240, 48), Rect(0, 120, 240, 48), uint8_t(rogoAlphaA().alpha));
                    }
                }
                int btGetFloorLevel = world().dunStatus->floor + 1;
                if (world().dunNumber == 5)
                    btGetFloorLevel = BtGetFloorLevel(btGetFloorLevel - 1);
                if (btGetFloorLevel < 10)
                {
                    int n3 = btGetFloorLevel % 10;
                    set2DSprite3(0, world().dunStartLogoTexture, Rect(n + 346, 170, 38, 50), Rect(n3 * 38, 50, 38, 50), uint8_t(rogoAlphaA().alpha));
                }
                if (btGetFloorLevel >= 10 && btGetFloorLevel < 100)
                {
                    int n3 = btGetFloorLevel / 10;
                    set2DSprite3(0, world().dunStartLogoTexture, Rect(n + 310, 170, 38, 50), Rect(n3 * 38, 50, 38, 50), uint8_t(rogoAlphaA().alpha));
                    int n4 = btGetFloorLevel % 10;
                    set2DSprite3(0, world().dunStartLogoTexture, Rect(n + 346, 170, 38, 50), Rect(n4 * 38, 50, 38, 50), uint8_t(rogoAlphaA().alpha));
                }
                if (btGetFloorLevel >= 100)
                {
                    int n3 = btGetFloorLevel / 100;
                    int n4 = n3 * 5;
                    int n5 = btGetFloorLevel - n4 * 20;
                    set2DSprite3(0, world().dunStartLogoTexture, Rect(n + 274, 170, 38, 50), Rect(n3 * 38, 50, 38, 50), uint8_t(rogoAlphaA().alpha));
                    int n6 = n5 / 10;
                    set2DSprite3(0, world().dunStartLogoTexture, Rect(n + 310, 170, 38, 50), Rect(n6 * 38, 50, 38, 50), uint8_t(rogoAlphaA().alpha));
                    int n7 = n5 % 10;
                    set2DSprite3(0, world().dunStartLogoTexture, Rect(n + 346, 170, 38, 50), Rect(n7 * 38, 50, 38, 50), uint8_t(rogoAlphaA().alpha));
                }
            }
            CTextureManager_ReloadTexture(TexManager, 0, 2);
            int dunFloorTitleStep = world().dunFloorTitleStep + 96;
            if (fptosi(btActStatus().gauge) >= 100)
            {
                if (!btActStatus().gaugeFullBlink)
                {
                    set2DSprite3.from(0x1db019c)(0, world().dunWepReadyTexture, Rect(40, 396, 128, 28), Rect(0, 0, 128, 28), dunFloorTitleStep & 255);
                }
                else
                {
                    set2DSprite3.from(0x1db01f0)(0, world().dunWepReadyTexture, Rect(40, 396, 128, 28), Rect(0, 28, 128, 28), dunFloorTitleStep & 255);
                }
            }
            Float gauge = btActStatus().gauge;
            if (fptosi(gauge) < 100)
            {
                int w = fptosi(gauge);
                set2DSprite3.from(0x1db0270)(0, world().dunWepReadyTexture, Rect(40, 396, 128, 28), Rect(0, 84, 128, 28), dunFloorTitleStep & 255);
                set2DSprite3.from(0x1db02c0)(0, world().dunWepReadyTexture, Rect(66, 396, w, 28), Rect(26, 56, w, 28), dunFloorTitleStep & 255);
            }
            if (world().dunMiniMapStatus && world().nowDngMap->mapNumber == 1)
            {
                CTextureManager_ReloadTexture(TexManager, 0, 31);
                sceVu0CopyVector(vector6, world().dunMainChara + 544);
                CFrame_GetRotation(world().dunMainChara, out);
                CDungeonMap_DrawMiniMap(world().nowDngMap, vector6, out->y);
                CMonstorUnit_DrawMapSymbol.from(0x1db0348)(world().nowMonstorUnit, vector6);
                CRandomItem_MapSymbolDraw(world().dunRandomItem);
            }
            topStatusInfo(world().dunFloorTitleStep, world().dunItemSlot, world().dunStatus->floor);
            BtStatusErrDraw(world().dunFloorTitleStep);
            for (int i = 0; turn(i < 32); i++)
                CHitValue_Draw(HitValue + i * 96);
            if (world().dunPlayStarted)
            {
                CTextureManager_ReloadTexture(TexManager, 0, 7);
                set2DSprite2(0, CTextureManager_GetTexture2(TexManager, 0x1dc2ea0 /* "pause" */, -1), Rect(256, 204, 128, 40), 0, 0);
            }
            setbilinear(1);
        }
        if (!world().dunMoveReset)
            MonsterNameDraw();
        SetMonsterNameDrawFlag(0);
        if (edEventInfo().screenFilter)
        {
            sceVu0CopyVector(vector7, AddressOf(g_EdEventInfo, filterR));
            *intRect2 = {0, 0, 10240, 3584};
            int x = fptosi(vector7->x) & 255;
            int y = fptosi(vector7->y) & 255;
            int z = fptosi(vector7->z) & 255;
            MGFillBox(intRect2, x, y, z, fptosi(vector7->w) & 255);
        }
        if (world().dunEventMode)
        {
            EdEventSpriteDraw();
            EBDraw();
            CTextureManager_ReloadTexture(TexManager, 0, 26);
            ClsMes_DrawMesWin(BtEventMes0);
            ClsMes_DrawMesWin(BtEventMes1);
        }
        for (int itemFrame = 0; turn(itemFrame <= 0); itemFrame++)
        {
            if (g_EdEventInfo->itemFrames[itemFrame])
            {
                CTextureManager_ReloadTexture(TexManager, 0, itemFrame + 40);
                MGDraw(g_EdEventInfo->itemFrames[itemFrame]);
            }
        }
        setbilinear(0);
        CTextureManager_ReloadTexture(TexManager, 0, 26);
        SystemMesStep();
        SystemMesDraw();
        if (dngMessMan().holdFrames <= 0 && dngMessMan().pending)
        {
            if (dngMessMan().altWindow)
            {
                int messageId = dngMessMan().messageId;
                dngMesStb().numberSigned = 1;
                dngMesStb().numberZero = 0;
                if (messageId != world().dunLockTarget)
                {
                    world().dunLockTarget = messageId;
                    world().mesWinRemake = 1;
                }
                if (world().mesWinRemake)
                    world().mesWinRemake = ClsMes_MakeMesWin(DngMesStb, messageId);
                if (messageId != -1)
                {
                    dngMesStb().anchorMode = 8;
                    ClsMes_AutoSet(DngMesStb, value);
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
                if (messageId != world().dunLockTarget)
                {
                    world().dunLockTarget = messageId;
                    world().mesWinRemake = 1;
                }
                if (world().mesWinRemake)
                    world().mesWinRemake = ClsMes_MakeMesWin(DngMes1, messageId);
                if (messageId != -1)
                {
                    dngMes1().x = 310;
                    dngMes1().y = 340;
                    dngMes1().anchorMode = 9;
                    ClsMes_DrawMesWin(DngMes1);
                }
            }
        }
        if (world().dunEventMode)
        {
            if (world().debugStatus.setting10)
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
        if (!world().dunMenuOpen)
            return;
        CTextureManager_ReloadTexture(TexManager, 0, 23);
        MGMoveFrameBuffImage(AddressOf(CTextureManager_GetTexture2(TexManager, 0x1dc2ea8 /* "frame_image" */, -1), tex0), 0, 0, 0);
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
        *AddressOf(loadStartLogoFrame, files[4]).as<uint64_t>() = files45;
        loadStartLogoFrame->files[6] = file6.bits;
        uint64_t textures45 = startLogoTextures().textures45;
        Float texture6 = asFloat(startLogoTextures().texture6);
        *Pointer<Quad>(frame + 0x50) = *Pointer<Quad>(0x1dc2920);
        *AddressOf(loadStartLogoFrame, textures[4]).as<uint64_t>() = textures45;
        loadStartLogoFrame->textures[6] = texture6.bits;
        loadStartLogoFrame->loadList[0] = NameExchg(loadStartLogoFrame->files[n], 0);
        loadStartLogoFrame->loadList[1] = 0;
        btStartLogoBuffer().used = 0;
        CDataAlloc2_1_Alloc(BtStartLogoBuffer, (((LoadTempTexture(AddressOf(loadStartLogoFrame, loadList[0]), 8, btStartLogoBuffer().base) >> 6) + 1) << 6) >> 4);
        int textures = loadStartLogoFrame->textures[n];
        world().dunStartLogoTexture = CTextureManager_GetTexture2(TexManager, textures, -1).address;
        strcpy(floor_name, textures);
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
        Pointer<char> file(frame + 0xa0);
        Pointer<char> text(frame + 0xe0);
        Pointer<char> text2(frame + 0x120);
        Pointer<char> packFile2(frame + 0x160);
        Pointer<FileSize> fileSize(frame + 0x1a0);
        Pointer<FileSize> fileSize2(frame + 0x1a4);
        Pointer<FileSize> fileSize3(frame + 0x1a8);
        Pointer<int> value(frame + 0x1ac);
        World &w = world();
        CFrameAttr_construct(frameAttributes);
        frameAttributes->renderByte = 1;
        frameAttributes->attrFloat = 100.0f;
        frameAttributes->scissor = 0;
        frameAttributes->renderBit = 0;
        w.dunStatus->chara = 0;
        Pointer<CDngStatusData> dunStatus = w.dunStatus;
        BtGetWeaponNamePath3(text, text2, dunStatus->charaWeapons[0].weapons[dunStatus->weaponSlots[0]].weaponId);
        Pointer<CDngStatusData> dunStatus2 = w.dunStatus;
        printf(0x1dc31b8 /* "[%d] %s\n" */, dunStatus2->charaWeapons[0].weapons[dunStatus2->weaponSlots[0]].weaponId, text);
        strcpy(file, 0x1dc31d0 /* "commenu/weapon/" */);
        strcat(file, text);
        LoadFile(0x1dc31e0 /* "dun/mainchara/c01d.chr" */, w.readBuffer, fileSize);
        int readBuffer = w.readBuffer + ((uint32_t(((fileSize->size >> 6) + 1) << 6) >> 2) << 2);
        LoadFile(0x1dc3200 /* "commenu/weapon/c01w00.chr" */, readBuffer, fileSize2);
        int readBuffer2 = readBuffer + ((uint32_t(((fileSize2->size >> 6) + 1) << 6) >> 2) << 2);
        LoadFile(0x1dc3220 /* "commenu/weapon/c01w01.chr" */, readBuffer2, fileSize3);
        int readBuffer3 = readBuffer2 + ((uint32_t(((fileSize3->size >> 6) + 1) << 6) >> 2) << 2);
        LoadFile(file, readBuffer3, value);
        wait_now_loading_vsync();
        LoadChara2(w.dunStatus->chara, 1, w.readBuffer, readBuffer, readBuffer2, readBuffer3);
        CFrame_SetPosition2(w.dunMainChara, 200.0f, 0.0f, 150.0f);
        Pointer<BtShotEffect> main_EffectPtr = Get_Main_EffectPtr(w.dunStatus->chara, 0);
        LoadFile(0x1dc3240 /* "dun/mainchara/wep_eff/c01_fuusya.chr" */, w.readBuffer, 0);
        wait_now_loading_vsync();
        MainChara_Effect(main_EffectPtr, w.readBuffer, 0);
        if (SndVoiceLoad(0))
            printf(0x1dc3268 /* "voice err \n" */);
        else
            printf(0x1dc3278 /* "snd load\n" */);
        LoadFile(0x1dc3290 /* "dun/pack/maindat.pac" */, w.readBuffer, 0);
        wait_now_loading_vsync();
        w.dunLockOnFrame = LoadMDSFilePack(w.readBuffer, 0x1dc32b0 /* "dun/etc/cursor.mds" */, MainModelBuffer);
        w.dunBombLockModel = LoadMDSFilePack(w.readBuffer, 0x1dc32d0 /* "dun/etc/bomblock.mds" */, MainModelBuffer);
        w.dunBicModel = LoadMDSFilePack(w.readBuffer, 0x1dc32f0 /* "dun/etc/bic.mds" */, MainModelBuffer);
        CFrame_SetScale2(w.dunBicModel, 0.7f, 0.7f, 0.7f);
        int loadMDSFilePack = LoadMDSFilePack(w.readBuffer, 0x1dc3300 /* "dun/etc/atr.mds" */, MainModelBuffer);
        w.nowDngMap->atlaBallModel = loadMDSFilePack;
        int loadCollisionFilePack = LoadCollisionFilePack(w.readBuffer, 0x1dc30c0 /* "dun/etc/atrcol.mds" */, MainModelBuffer);
        w.nowDngMap->atlaBallCollision = Pointer<CFrame>(loadCollisionFilePack);
        CFrame_SetAttr(w.nowDngMap->atlaBallModel, frameAttributes, 1, 0);
        CCharacter_LoadPackData23(NewChangeFx, GetPackFile2(w.readBuffer, 0x1dc3310 /* "ceffe_s.chr" */, 0), 0x1dc3320 /* "info.cfg" */, MainModelBuffer, 11, MainModelBuffer, 0);
        CMotionModel_LoadPack(g_itemOpenSmallFx, w.readBuffer, 0x1dc3330 /* "igetfx" */, MainModelBuffer, MotionData, itemOpenSmallFx_info, 0);
        CMotionModel_LoadPack(g_itemOpenBigFx, w.readBuffer, 0x1dc3338 /* "igetfxb" */, MainModelBuffer, MotionData, itemOpenBigFx_info, 0);
        CCharacter_LoadPackData23(Water_Splash, GetPackFile2(w.readBuffer, 0x1dc3340 /* "water_sp.chr" */, 0), 0x1dc3320 /* "info.cfg" */, MainModelBuffer, 6, MainModelBuffer, 0);
        int packFile = GetPackFile2(w.readBuffer, 0x1dc3350 /* "trap01.chr" */, 0);
        CCharacter_InitializeTexAnime(Trap_Circle, Trap_Circle_TexAnim, 16);
        CCharacter_LoadPackData23(Trap_Circle, packFile, 0x1dc3320 /* "info.cfg" */, MainModelBuffer, 71, MainModelBuffer, 0);
        CFrame_SetAttr(trapCircle().rootFrame, frameAttributes, 1, 64);
        sprintf(packFile2, 0x1dc3360 /* "kara0%d.mds" */, w.dunNumber + 1);
        w.dunKaraModel = LoadMDSFile2(GetPackFile2(w.readBuffer, packFile2, 0), MainModelBuffer, 0, 0, 0).address;
        masekiModelBuffer().used = 0;
        LoadFile(0x1dc3370 /* "dun/effect/maseki_ex.chr" */, w.readBuffer, 0);
        wait_now_loading_vsync();
        CSHOT_EFFECT_Entry2(MasekiEffect, MyEntryEffect_Maseki00, w.readBuffer, 6, MasekiModelBuffer, 3);
        memcpy(0x1e654e0, MasekiEffect, 41312);
        CSHOT_EFFECT_ReEntry(0x1e654e0, MyEntryEffect_Maseki01, MasekiModelBuffer);
        memcpy(0x1e6f640, MasekiEffect, 41312);
        CSHOT_EFFECT_ReEntry(0x1e6f640, MyEntryEffect_Maseki02, MasekiModelBuffer);
        memcpy(0x1e797a0, MasekiEffect, 41312);
        CSHOT_EFFECT_ReEntry(0x1e797a0, MyEntryEffect_Maseki03, MasekiModelBuffer);
        memcpy(0x1e83900, MasekiEffect, 41312);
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
        Pointer<FMatrix> light2(frame + 0x30);
        Pointer<FMatrix> color2(frame + 0x70);
        Pointer<FMatrix> matrix(frame + 0xb0);
        World &w = world();
        MGGetPLight(light2, color2);
        sceVu0CopyMatrix(matrix, light2);
        light2->m00 *= 0.2f;
        light2->m20 *= 0.2f;
        MGSetPLight(light2, color2);
        CTextureManager_ReloadTexture(TexManager, 0, 15);
        Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, 0x1dc2e38 /* "shadow_buf" */, -1);
        MGBeginDrawShadow(int(texture->tex0));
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
        sceVu0CopyMatrix(light2, matrix);
        MGSetPLight(light2, color2);
    }

    // int GameLoop(): one frame of the dungeon by its mode (dunMenuMode, the table at 0x1DC2E70): the play
    // (MoveChara), the battle menu, the event items, the entry menu, the escape message, the character change (back
    // to the play when they end); then the floor left (dunExitFloor) or the dungeon (dunExitDungeon): the loading
    // waited (ReadBGSync), the sound ended, returned 1 or 0. MoveChara waits: DC_OVERLAY_WAITS.
    DC_OVERLAY_FUNCTION(dun, 0x1dad980, "GameLoop__Fv", int, GameLoop, ())
    {
        Frame<0x20> frame;
        Pointer<FVector> vector(frame + 0x10);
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
                    Pointer<int> entranceResult = btEventInfo().entranceResultPtr;
                    if (entranceResult)
                        entranceResult[1] = dunEnterMenuLoop;
                    btEventInfo().entranceResultPtr = nullptr;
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
                    Pointer<int> escapeResult = btEventInfo().escapeResultPtr;
                    if (escapeResult)
                        escapeResult[1] = dngEscapeMsgLoop;
                    btEventInfo().escapeResultPtr = nullptr;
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
        EdGetFadeColor(vector);
        MGSetBGColor(vector);
        CDngStatusData_LostGateKey(w.dunStatus);
        if (!btEventInfo().noStatusRecover)
        {
            Pointer<CDngStatusData> dunStatus = w.dunStatus;
            for (int statusError = 0; turn(statusError < 6); statusError++)
            {
                dunStatus->hp[statusError] = uint16_t(dunStatus->hpMax[statusError]);
                dunStatus->statusErrors[statusError] = 0;
                dunStatus->statusTimers[statusError] = 0;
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
        for (int event2 = 0; turn(event2 < 48); event2++)
        {
            nowDngMap->events[event2].kind = -1;
            nowDngMap->events[event2].word2C = 0;
        }
        for (int treasureBoxe = 0; turn(treasureBoxe < 24); treasureBoxe++)
        {
            nowDngMap->treasureBoxes[treasureBoxe].used = 0;
            nowDngMap->treasureBoxes[treasureBoxe].angle = 0.0f;
            nowDngMap->treasureBoxes[treasureBoxe].itemTrap = 0;
        }
        nowDngMap->treasureBoxCount = 0;
        for (int atlaBall = 0; turn(atlaBall < 8); atlaBall++)
            nowDngMap->atlaBalls[atlaBall].active = 0;
        nowDngMap->atlaBallCount = 0;
        for (int roomLink = 0; turn(roomLink < 4); roomLink++)
            nowDngMap->roomLinks[roomLink].boxSet = 0;
        int dunFreeMapTexture = w.dunFreeMapTexture;
        for (int getError = 0; turn(getError < 32); getError++)
        {
            MainRandomItem->kinds[getError] = -1;
            MainRandomItem->pendingItems[getError] = -1;
            MainRandomItem->getErrors[getError] = 0;
        }
        mainRandomItem().freeMapTexture = dunFreeMapTexture;
        for (int getError = 0; turn(getError < 32); getError++)
        {
            SubRandomItem->kinds[getError] = -1;
            SubRandomItem->pendingItems[getError] = -1;
            SubRandomItem->getErrors[getError] = 0;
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
        copyBlock(AddressOf(UraDungeonMap, roomsSeen[0]), AddressOf(MainDungeonMap, roomsSeen[0]), 64, 8);
        copyBlock(AddressOf(UraDungeonMap, gap048[8]), AddressOf(MainDungeonMap, gap048[8]), 64, 16);
        CWater_assign(AddressOf(UraDungeonMap, gap080[16]), AddressOf(MainDungeonMap, gap080[16]));
        uraDungeonMap().viewLevel = mainDungeonMap().viewLevel;
        uraDungeonMap().bgModelCount = mainDungeonMap().bgModelCount;
        uraDungeonMap().dummyModelCount = mainDungeonMap().dummyModelCount;
        copyBlock(AddressOf(UraDungeonMap, dummyPlaces[0]), AddressOf(MainDungeonMap, dummyPlaces[0]), 128, 8);
        copyBlock(AddressOf(UraDungeonMap, dummyKinds[0]), AddressOf(MainDungeonMap, dummyKinds[0]), 32, 8);
        uraDungeonMap().dummyCount = mainDungeonMap().dummyCount;
        uraDungeonMap().gateKeyNo = mainDungeonMap().gateKeyNo;
        uraDungeonMap().randomSeed = mainDungeonMap().randomSeed;
        Float dummyModels = asFloat(MainDungeonMap->dummyModels[1].address);
        Float dummyModels2 = asFloat(MainDungeonMap->dummyModels[2].address);
        uraDungeonMap().dummyModels[0] = MainDungeonMap->dummyModels[0];
        uraDungeonMap().dummyModels[1] = Pointer<CFrameVu1>(dummyModels.bits);
        uraDungeonMap().dummyModels[2] = Pointer<CFrameVu1>(dummyModels2.bits);
        copyBlock(AddressOf(UraDungeonMap, bgModels[0]), AddressOf(MainDungeonMap, bgModels[0]), 24, 8);
        copyBlock(AddressOf(UraDungeonMap, parts[0]), AddressOf(MainDungeonMap, parts[0]), 33408, 8);
        copyBlock(0x1ddde00, AddressOf(MainDungeonMap, cellMarks[0]), 1600, 8);
        copyBlock(0x1dde440, AddressOf(MainDungeonMap, events[0]), 3840, 8);
        copyBlock(0x1ddf340, AddressOf(MainDungeonMap, cells[0]), 6400, 8);
        copyBlock(0x1de0c40, AddressOf(MainDungeonMap, rooms[0]), 256, 8);
        uraDungeonMap().roomCount = mainDungeonMap().roomCount;
        copyBlock(0x1de0d50, AddressOf(MainDungeonMap, treasureBoxes[0]), 1536, 8);
        uraDungeonMap().treasureBoxCount = mainDungeonMap().treasureBoxCount;
        uraDungeonMap().treasureBoxTop0 = mainDungeonMap().treasureBoxTop0;
        uraDungeonMap().treasureBoxModel0 = mainDungeonMap().treasureBoxModel0;
        uraDungeonMap().treasureBoxCollision = mainDungeonMap().treasureBoxCollision;
        uraDungeonMap().treasureBoxTop1 = mainDungeonMap().treasureBoxTop1;
        uraDungeonMap().treasureBoxModel1 = mainDungeonMap().treasureBoxModel1;
        uraDungeonMap().treasureBoxCollision1 = mainDungeonMap().treasureBoxCollision1;
        uraDungeonMap().nearWaterModel = mainDungeonMap().nearWaterModel;
        copyBlock(0x1de1370, AddressOf(MainDungeonMap, atlaBalls[0]), 256, 8);
        uraDungeonMap().atlaBallCount = mainDungeonMap().atlaBallCount;
        uraDungeonMap().atlaBallModel = mainDungeonMap().atlaBallModel;
        uraDungeonMap().atlaBallCollision = mainDungeonMap().atlaBallCollision;
        copyBlock(0x1de147c, AddressOf(MainDungeonMap, roomLinks[0]), 96, 8);
        uraDungeonMap().mapNumber = mainDungeonMap().mapNumber;
        MAP_NPC_MODEL_assign(0x1de14e0, AddressOf(MainDungeonMap, npcs[0]));
        MAP_NPC_MODEL_assign(AddressOf(g_CScript, gap5EC[1828]), AddressOf(MainDungeonMap, npcs[1]));
        MAP_NPC_MODEL_assign(AddressOf(g_CScript, gap5EC[6740]), AddressOf(MainDungeonMap, npcs[2]));
        MAP_NPC_MODEL_assign(AddressOf(g_CScript, gap5EC[11652]), AddressOf(MainDungeonMap, npcs[3]));
        copyBlock(AddressOf(g_CScript, gap5EC[16564]), AddressOf(Command_7 + 17, gap00C[24]), 96, 8);
        copyBlock(UraEventMan, DngEventMan, 10240, 32);
        for (int slot = 0; turn(slot < 96); slot++)
        {
            UraEventMan->slots[slot].event = nullptr;
            UraEventMan->slots[slot].active = 0;
            UraEventMan->slots[slot].used = 0;
            UraEventMan->slots[slot].word30 = 0;
            UraEventMan->slots[slot].word3C = -1;
        }
        for (int i = 0; turn(i < 48); i++)
        {
            Member(DngEvent, kind, uint32_t(i * 80 + 0x1dde448)) = -1;
            Member(DngEvent, word2C, uint32_t(i * 80 + 0x1dde46c)) = 0;
        }
        for (int i = 0; turn(i < 24); i++)
        {
            Pointer<DngTreasureBox>(i * 64 + 0x1de0d50)->used = 0;
            Member(DngTreasureBox, angle, uint32_t(i * 64 + 0x1de0d7c)) = 0.0f;
            Member(DngTreasureBox, itemTrap, uint32_t(i * 64 + 0x1de0d80)) = 0;
        }
        uraDungeonMap().treasureBoxCount = 0;
        for (int i = 0; turn(i < 8); i++)
            Member(DngAtlaBall, active, uint32_t(i * 32 + 0x1de1384)) = 0;
        uraDungeonMap().atlaBallCount = 0;
        for (int i = 0; turn(i < 4); i++)
            Member(DngRoomLink, boxSet, uint32_t(i * 24 + 0x1de148c)) = 0;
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
        for (int getError = 0; turn(getError < 32); getError++)
        {
            MainRandomItem->kinds[getError] = -1;
            MainRandomItem->pendingItems[getError] = -1;
            MainRandomItem->getErrors[getError] = 0;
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
        Pointer<int> packFile2(frame + 0x4cc);
        World &w = world();
        sprintf(baseTexData().name2, 0x1dc2be0 /* "gatekey0%d.img" */, w.dunNumber + 1);
        LoadFile(0x1dc2bf0 /* "dun/pack/teximg2.pac" */, w.readBuffer, 0);
        wait_now_loading_vsync();
        int texture = 0;
        for (;;)
        {
            Pointer<uint8_t> name(*AddressOf(texdata_5, gap000[texture * 12]).as<uint32_t>());
            if (!name)
            {
                loadBaseTextureFrame->textures[texture].name = 0;
                CTextureManager_LoadTextureBlock2(TexManager, -1, AddressOf(loadBaseTextureFrame, textures[0]));
                return;
            }
            loopTurned();
            if (int8_t(*name) == 35)
                loadBaseTextureFrame->textures[texture].name = name.address;
            else
            {
                int packFile = GetPackFile2(w.readBuffer, name, packFile2);
                if (packFile)
                    loadBaseTextureFrame->textures[texture].name = packFile;
                else
                {
                    printf(0x1dc2c10 /* "Error::Pack->FileNotFound [%d]%s!!\n" */, texture, name);
                    game_exit2(-1);
                }
            }
            loadBaseTextureFrame->textures[texture].slot = *AddressOf(texdata_5, gap000[texture * 12 + 4]).as<uint32_t>();
            texture++;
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
    DC_OVERLAY_FUNCTION(dun, 0x1dabed0, "LoadTempTexture__FPPciPc", int, LoadTempTexture, (Pointer<int> a0, int slot, Pointer<char> base))
    {
        Frame<0xc0> frame;
        Pointer<LoadTempTextureFrame> loadTempTextureFrame(frame + 0x0);
        Pointer<FileSize> fileSize(frame + 0xbc);
        int name = base.address;
        copyBlock(AddressOf(loadTempTextureFrame, textures[0]), 0x1dc26d0, 80, 16);
        loadTempTextureFrame->textures[6].value = *Pointer<uint32_t>(0x1dc2720);
        int texture = 0;
        int i = 0;
        for (;;)
        {
            int file = a0[texture];
            if (!file)
            {
                CTextureManager_DeleteTextureBlock(TexManager, slot);
                CTextureManager_LoadTextureBlockEX(TexManager, slot, AddressOf(loadTempTextureFrame, textures[0]));
                return i;
            }
            loopTurned();
            LoadFile(file, name, fileSize);
            wait_now_loading_vsync();
            int size = fileSize->size;
            i += size;
            loadTempTextureFrame->textures[texture].slot = slot;
            loadTempTextureFrame->textures[texture].name = name;
            name += ((size >> 6) + 1) << 6;
            texture++;
        }
    }
    DC_OVERLAY_WAITS(dun, 0x1dabed0);

    // SetTempTexture(int, char *): it calls CTextureManager::DeleteTextureBlock, CTextureManager::LoadTextureBlockEX.
    DC_OVERLAY_FUNCTION(dun, 0x1dabff0, "SetTempTexture__FiPc", int, SetTempTexture, (int slot, Pointer<char> name))
    {
        Frame<0x40> frame;
        Pointer<TextureFileEntry> textureFileEntry(frame + 0x20);
        Pointer<uint64_t> value(frame + 0x30);
        uint64_t dword10 = tempTextureList().dword10;
        *textureFileEntry.as<Quad>() = *Pointer<Quad>(0x1dc2730);
        *value = dword10;
        textureFileEntry->slot = slot;
        textureFileEntry->name = name.address;
        CTextureManager_DeleteTextureBlock(TexManager, slot);
        return CTextureManager_LoadTextureBlockEX(TexManager, slot, textureFileEntry);
    }

    // MemoryMapDump(): it calls printf, CTextureManager::print_buff_info.
    DC_OVERLAY_FUNCTION(dun, 0x1dac070, "MemoryMapDump__Fv", void, MemoryMapDump, ())
    {
        printf(0x1dc2c40, mainModelBuffer().used, 38000);
        printf(0x1dc2c60, motionData().used, 10000);
        printf(0x1dc2c80, charaModelBuffer().used, 210000);
        printf(0x1dc2ca0, masekiModelBuffer().used, 65000);
        printf(0x1dc2cc0, mapModelBuffer().used, 688000);
        printf(0x1dc2ce0, monstorModelBuffer().used, monstorModelBuffer().size);
        printf(0x1dc2d00, btSystemScriptFileBuffer().used, 35000);
        printf(0x1dc2d20, btStartLogoBuffer().used, 5000);
        printf(0x1dc2d40, btMesBuffer().used, 10500);
        printf(0x1dc2d60, btSteebMesBuffer().used, 3500);
        CTextureManager_print_buff_info(TexManager);
    }

    // ResetMovePower(): a leaf (no calls).
    DC_OVERLAY_FUNCTION(dun, 0x1dc1400, "ResetMovePower__Fv", void, ResetMovePower, ())
    {
        btActStatus().lungeSpeed = 0.0f;
        btActStatus().lungeDecay = 0.0f;
    }
}
