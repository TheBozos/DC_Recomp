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
        Pointer<FMatrix> matrix(frame + 0x40);
        Pointer<FMatrix> matrix2(frame + 0x80);
        Pointer<FMatrix> matrix3(frame + 0xc0);
        Pointer<FMatrix> matrix4(frame + 0x100);
        Pointer<FVector> vector(frame + 0x140);
        Pointer<FVector> vector2(frame + 0x150);
        Pointer<FVector> vector3(frame + 0x160);
        Pointer<FVector> vector4(frame + 0x170);
        Pointer<FMatrix> matrix5(frame + 0x180);
        Pointer<FVector> vector5(frame + 0x1c0);
        Pointer<FVector> vector6(frame + 0x1d0);
        World &w = world();
        static constexpr uint32_t kColour[] = {0x3f560000, 0x3f7a0000, 0x3f290000, 0x3f000000};
        if (!btActStatus().charaOn && edEventInfo().npcDraw && edEventInfo().npcDrawShadow)
            return;
        MGGetPLight(matrix, matrix2);
        sceVu0CopyMatrix(matrix3, matrix);
        sceVu0CopyMatrix(matrix4, matrix2);
        if (w.dunLampState)
        {
            int frame2 = CFrame_SearchFrame(shortAtraEffect().rootFrame, kLampFrame);
            sceVu0CopyMatrix(matrix5, frame2 + 464);
            vector->x = drawMainUnitFrame->unitMatrix.m30;
            vector->y = drawMainUnitFrame->unitMatrix.m31;
            vector->z = drawMainUnitFrame->unitMatrix.m32;
            CFrame_GetWorldPosition(frame2, vector4, vector);
            sceVu0CopyVector(vector2, w.dunMainChara + 544);
            drawMainUnitFrame->toUnit.x = drawMainUnitFrame->unitPos.x - drawMainUnitFrame->cameraPos.x;
            vector3->y = drawMainUnitFrame->unitPos.y - drawMainUnitFrame->cameraPos.y - 12.0f;
            vector3->z = drawMainUnitFrame->unitPos.z - drawMainUnitFrame->cameraPos.z;
            Float x4 = drawMainUnitFrame->toUnit.x;
            Float y4 = vector3->y;
            Float z = vector3->z;
            Float dptofp2 = dptofp(sqrt(fptodp(x4 * x4 + y4 * y4 + z * z)));
            if (dptofp2 <= 10.0f)
                dptofp2 = 10.0f;
            Float f2 = 5.0f * (100.0f / (dptofp2 * dptofp2));
            sceVu0Normalize(vector3, vector3);
            drawMainUnitFrame->toUnit.x *= f2;
            vector3->y *= f2;
            vector3->z *= f2;
            drawMainUnitFrame->toUnit.w = 0.0f;
            drawMainUnitFrame->lights.m03 = drawMainUnitFrame->toUnit.x;
            drawMainUnitFrame->lights.m13 = vector3->y;
            drawMainUnitFrame->lights.m23 = vector3->z;
            drawMainUnitFrame->lights.m33 = 0.0f;
            Float dunLampLevel = w.dunLampLevel;
            for (uint32_t n = 0; n < 4; n++)
                *Pointer<uint32_t>(frame + 0xb0 + 4 * n) = (Float::raw(kColour[int(n)]) * dunLampLevel).bits;
        }
        MGSetPLight(matrix, matrix2);
        MGGetAmbient(vector6);
        MGGetAmbient(vector5);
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
            unitAmbientAnime(vector5);
        }
        MGSetAmbient(vector5);
        CTextureManager_ReloadTexture(TexManager, 0, 17);
        CCharacter_TextureAnime(CharaMain, 17);
        CCharacter_Draw.from(0x1dae1f4)(CharaMain);
        Pointer<CCharacter> dunPlayerChara = w.dunPlayerChara;
        if (dunPlayerChara && dunPlayerChara->rootFrame && btActStatus().weaponDrawn)
        {
            CTextureManager_ReloadTexture(TexManager, 0, 29);
            Pointer<CCharacter> dunPlayerChara2 = w.dunPlayerChara;
            callAt<void>(dunPlayerChara2->vtable->draw, dunPlayerChara2);
        }
        MGSetAmbient(vector6);
        sceVu0CopyMatrix(matrix, matrix3);
        sceVu0CopyMatrix(matrix2, matrix4);
        MGSetPLight(matrix, matrix2);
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
        Pointer<char> text(frame + 0x20);
        Pointer<char> text2(frame + 0x60);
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
            callAt<void>(g_DranMapField->models[i].vtable->initialize, AddressOf(g_DranMapField, models[i]));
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
        sprintf(text, 0x1dc2da0 /* "dun/message/ww_mes/dunmsd00_%d.mes" */, w.languageCode);
        LoadFile(text, n, fileSize);
        wait_now_loading_vsync();
        ClsMes_SetBuff(DngMes1, n);
        ClsMes_SetBuff(DngMes2, n);
        MonsterNameInit(DngMes2, n, MesWinTexBuff_02);
        ClsMes_SetBuff(BtEventMes0, n);
        CDataAlloc2_1_Alloc(BtMesBuffer, (((fileSize->size >> 6) + 1) << 6) >> 4);
        CDataAlloc2_1_Align64(BtMesBuffer);
        int n2 = btMesBuffer().base + (btMesBuffer().used << 4);
        sprintf(text, 0x1dc2dd0 /* "dun/message/ww_mes/font18_%d.mes" */, w.languageCode);
        LoadFile(text, n2, fileSize);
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
        sprintf(text2, 0x1dc2e48 /* "gatekey0%d" */, w.dunNumber + 1);
        w.dunFreeMapTexture = CTextureManager_GetTexture2(TexManager, text2, -1);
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
        Pointer<FMatrix> matrix(frame + 0x50);
        Pointer<FVector> vector(frame + 0x90);
        Pointer<FMatrix> matrix2(frame + 0xa0);
        Pointer<FMatrix> matrix3(frame + 0xe0);
        Pointer<FVector> vector2(frame + 0x120);
        Pointer<FVector> vector3(frame + 0x130);
        Pointer<FVector> vector4(frame + 0x140);
        Pointer<IntRect> intRect(frame + 0x150);
        Pointer<FVector> vector5(frame + 0x160);
        Pointer<FVector> vector6(frame + 0x170);
        Pointer<FVector> vector7(frame + 0x180);
        Pointer<FVector> vector8(frame + 0x190);
        Pointer<FVector> vector9(frame + 0x1a0);
        Pointer<FVector> vector10(frame + 0x1b0);
        Pointer<FVector> vector11(frame + 0x1c0);
        Pointer<FVector> vector12(frame + 0x1d0);
        Pointer<FVector> vector13(frame + 0x1e0);
        Pointer<FVector> vector14(frame + 0x1f0);
        Pointer<FVector> vector15(frame + 0x200);
        Pointer<FVector> vector16(frame + 0x210);
        Pointer<FVector> vector17(frame + 0x220);
        Pointer<int> value(frame + 0x230);
        Pointer<IntRect> intRect2(frame + 0x630);
        Pointer<GsTex0Reg> gsTex0Reg(frame + 0x680);
        Pointer<GsTex0Reg> gsTex0Reg2(frame + 0x688);
        Pointer<GsAlphaFields> gsAlphaFields(frame + 0x690);
        Pointer<GsZbufFields> gsZbufFields(frame + 0x698);
        Pointer<uint8_t> bytes(frame + 0x698);
        World &w = world();
        edEventInfo().playerTexAnime = 0;
        CCamera_GetPos(w.dunCamera, vector);
        CCamera_GetCameraMatrix(w.dunCamera, matrix);
        sceVu0UnitMatrix(matrix3);
        sceVu0MulMatrix(matrix2, matrix3, matrix);
        MGSetViewMatrix2(matrix2, vector);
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
            sceVu0CopyVector(vector2, w.dunMainChara + 544);
            CDungeonMap_DrawItemBox(w.nowDngMap, vector2);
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
            *vector3 = *Pointer<FVector>(0x1dc2750);
            DepthOfField(vector3, 3, 64, 0);
        }
        if (!w.dunLampState)
        {
            CTextureManager_ReloadTexture(TexManager, 0, 22);
            sceVu0CopyVector(vector4, w.dunMainChara + 544);
            CDungeonMap_DrawAtraBoll(w.nowDngMap, vector4);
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
                callAt<void>(dunPlayerChara2->vtable->draw, dunPlayerChara2);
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
            MGGetFBuffTex(gsTex0Reg);
            *intRect = {0, 0, 640, 224};
            Pointer<CTexture> texture2(CTextureManager_GetTexture2(TexManager, 0x1dc2e98 /* "water" */, -1));
            gsTex0Reg2->value = texture2->tex0;
            MGMoveImage(gsTex0Reg, intRect, gsTex0Reg2, 0, 0, 0);
            sceVu0CopyVector(vector5, w.dunMainChara + 544);
            CDungeonMap_DrawWater(w.nowDngMap, vector5, w.dunPaused);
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
        sceVu0CopyVector(vector6, w.dunMainChara + 544);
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
            MGGetAmbient(vector7);
            CTextureManager_ReloadTexture(TexManager, 0, 22);
            CMotionModel_Draw(g_itemOpenSmallFx);
            CTextureManager_ReloadTexture(TexManager, 0, 28);
            sceVu0CopyVector(vector8, w.btItemModel + 544);
            sceVu0CopyVector(vector9, vector8);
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
            vector8->y += f3;
            CFrame_SetPosition(w.btItemModel, vector8);
            MGDraw(w.btItemModel);
            MGSetAmbient(vector7);
            CFrame_SetPosition(w.btItemModel, vector9);
        }
        if (w.btBigBoxShown)
        {
            CTextureManager_ReloadTexture(TexManager, 0, 22);
            MGDraw(itemOpenBigFx().mds);
            sceVu0CopyVector(vector10, w.btItemModel + 544);
            sceVu0CopyVector(vector11, vector10);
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
            vector10->y += 0.03f * sinf2;
            CFrame_SetPosition(w.btItemModel, vector10);
            CTextureManager_ReloadTexture(TexManager, 0, 28);
            MGDraw(w.btItemModel);
        }
        if (w.dunSeStopped)
        {
            CTextureManager_ReloadTexture(TexManager, 0, 11);
            sceVu0CopyVector(vector12, AddressOf(CharaMain, posX));
            CObject_GetRotation2(CharaMain, vector13);
            CCharacter_SetPosition(NewChangeFx, vector12);
            CCharacter_SetRotation(NewChangeFx, vector13);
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
            sceVu0CopyVector(vector14, AddressOf(CharaMain, posX));
            vector14->y += 22.0f;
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
            vector14->y += f3;
            uint64_t heights45 = dunCharaHitHeights().heights45;
            *Pointer<Quad>(frame + 0x640) = *Pointer<Quad>(0x1dc1b40);
            *Pointer<uint64_t>(int(AddressOf(dunMainDrawFrame, heights[4]).address)) = heights45;
            vector14->y += dunMainDrawFrame->heights[w.dunStatus->chara] - 15.0f;
            CFrame_SetPosition(w.dunBicModel, vector14);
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
                sceVu0CopyVector(g_iventPos, AddressOf(CharaMain, posX));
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
                *Pointer<uint64_t>(int(AddressOf(dunMainDrawFrame, heights2[4]).address)) = heights45;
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
                gsAlphaFields.as<GsAlphaReg>()->value = *mgAlpha;
                gsAlphaFields->blend &= -4;
                gsAlphaFields->blend = (gsAlphaFields->blend & -13) | 8;
                gsAlphaFields->blend &= -49;
                gsAlphaFields->blend = (gsAlphaFields->blend & -193) | 64;
                MGSetGsALPHA(gsAlphaFields);
                gsZbufFields.as<GsZbufReg>()->value = *mgZBuffer;
                gsZbufFields->mask = (gsZbufFields->mask & -2) | 1;
                MGSetGsZBUF(bytes);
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
                            set2DSprite3(0, w.dunStartLogoTexture, Rect(n2 + 226, 170, 114, 50), Rect(0, 0, 114, 50), uint8_t(rogoAlphaA().alpha));
                            set2DSprite3(0, w.dunStartLogoTexture, Rect(381, 170, 76, 50), Rect(114, 0, 76, 50), uint8_t(rogoAlphaA().alpha));
                            break;
                        case 1:
                            set2DSprite3(0, w.dunStartLogoTexture, Rect(190, 170, 190, 50), Rect(0, 0, 190, 50), uint8_t(rogoAlphaA().alpha));
                            n = 64;
                            break;
                        case 2:
                            set2DSprite3(0, w.dunStartLogoTexture, Rect(n2 + 245, 170, 76, 50), Rect(0, 0, 76, 50), uint8_t(rogoAlphaA().alpha));
                            set2DSprite3(0, w.dunStartLogoTexture, Rect(345, 170, 76, 50), Rect(76, 0, 76, 50), uint8_t(rogoAlphaA().alpha));
                            n = -36;
                            break;
                        case 3:
                            set2DSprite3(0, w.dunStartLogoTexture, Rect(232, 170, 152, 50), Rect(0, 0, 152, 50), uint8_t(rogoAlphaA().alpha));
                            n = 64;
                            break;
                        case 4:
                            set2DSprite3(0, w.dunStartLogoTexture, Rect(n2 + 215, 170, 76, 50), Rect(0, 0, 76, 50), uint8_t(rogoAlphaA().alpha));
                            set2DSprite3(0, w.dunStartLogoTexture, Rect(315, 170, 190, 50), Rect(76, 0, 190, 50), uint8_t(rogoAlphaA().alpha));
                            n = -64;
                            break;
                        default:
                            set2DSprite3(0, w.dunStartLogoTexture, Rect(309, 170, 152, 50), Rect(0, 0, 152, 50), uint8_t(rogoAlphaA().alpha));
                            n = -64;
                            break;
                        }
                    }
                    if (w.btUraDungeon)
                    {
                        set2DSprite3(0, w.dunStartLogoTexture, Rect(288, 230, 64, 56), Rect(314, 120, 64, 56), uint8_t(rogoAlphaA().alpha));
                    }
                    else if (w.dunStatus->limitZone >= 0)
                    {
                        set2DSprite3(0, w.dunStartLogoTexture, Rect(212, 230, 216, 48), Rect(0, 120, 216, 48), uint8_t(rogoAlphaA().alpha));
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
                            set2DSprite3(0, w.dunStartLogoTexture, Rect(n2 + 290, 170, 45, 50), Rect(0, 0, 45, 50), uint8_t(rogoAlphaA().alpha));
                            n = -20;
                            break;
                        case 1:
                            set2DSprite3(0, w.dunStartLogoTexture, Rect(160, 170, 218, 50), Rect(0, 0, 218, 50), uint8_t(rogoAlphaA().alpha));
                            n = 64;
                            if (w.dunStatus->floor < 9)
                                n = 32;
                            break;
                        case 2:
                            set2DSprite3(0, w.dunStartLogoTexture, Rect(200, 170, 145, 50), Rect(0, 0, 145, 50), uint8_t(rogoAlphaA().alpha));
                            if (w.dunStatus->floor >= 9)
                                n = 32;
                            break;
                        case 3:
                            set2DSprite3(0, w.dunStartLogoTexture, Rect(n2 + 220, 170, 142, 50), Rect(0, 0, 142, 50), uint8_t(rogoAlphaA().alpha));
                            n = 16;
                            break;
                        case 4:
                            set2DSprite3(0, w.dunStartLogoTexture, Rect(n2 + 195, 170, 75, 50), Rect(0, 0, 75, 50), uint8_t(rogoAlphaA().alpha));
                            set2DSprite3(0, w.dunStartLogoTexture, Rect(315, 170, 192, 50), Rect(96, 0, 192, 50), uint8_t(rogoAlphaA().alpha));
                            n = -64;
                            break;
                        case 5:
                            set2DSprite3(0, w.dunStartLogoTexture, Rect(264, 170, 225, 50), Rect(0, 0, 225, 50), uint8_t(rogoAlphaA().alpha));
                            n = -128;
                            break;
                        default:
                            set2DSprite3(0, w.dunStartLogoTexture, Rect(n2 + 220, 170, 142, 50), Rect(0, 0, 142, 50), uint8_t(rogoAlphaA().alpha));
                            n = 16;
                            break;
                        }
                    }
                    if (w.btUraDungeon)
                    {
                        set2DSprite3(0, w.dunStartLogoTexture, Rect(272, 230, 96, 56), Rect(272, 120, 96, 56), uint8_t(rogoAlphaA().alpha));
                    }
                    else if (w.dunStatus->limitZone >= 0)
                    {
                        set2DSprite3(0, w.dunStartLogoTexture, Rect(212, 230, 240, 48), Rect(0, 120, 240, 48), uint8_t(rogoAlphaA().alpha));
                    }
                }
                int btGetFloorLevel = w.dunStatus->floor + 1;
                if (w.dunNumber == 5)
                    btGetFloorLevel = BtGetFloorLevel(btGetFloorLevel - 1);
                if (btGetFloorLevel < 10)
                {
                    int n3 = btGetFloorLevel % 10;
                    set2DSprite3(0, w.dunStartLogoTexture, Rect(n + 346, 170, 38, 50), Rect(n3 * 38, 50, 38, 50), uint8_t(rogoAlphaA().alpha));
                }
                if (btGetFloorLevel >= 10 && btGetFloorLevel < 100)
                {
                    int n3 = btGetFloorLevel / 10;
                    set2DSprite3(0, w.dunStartLogoTexture, Rect(n + 310, 170, 38, 50), Rect(n3 * 38, 50, 38, 50), uint8_t(rogoAlphaA().alpha));
                    int n4 = btGetFloorLevel % 10;
                    set2DSprite3(0, w.dunStartLogoTexture, Rect(n + 346, 170, 38, 50), Rect(n4 * 38, 50, 38, 50), uint8_t(rogoAlphaA().alpha));
                }
                if (btGetFloorLevel >= 100)
                {
                    int n3 = btGetFloorLevel / 100;
                    int n4 = n3 * 5;
                    int n5 = btGetFloorLevel - n4 * 20;
                    set2DSprite3(0, w.dunStartLogoTexture, Rect(n + 274, 170, 38, 50), Rect(n3 * 38, 50, 38, 50), uint8_t(rogoAlphaA().alpha));
                    int n6 = n5 / 10;
                    set2DSprite3(0, w.dunStartLogoTexture, Rect(n + 310, 170, 38, 50), Rect(n6 * 38, 50, 38, 50), uint8_t(rogoAlphaA().alpha));
                    int n7 = n5 % 10;
                    set2DSprite3(0, w.dunStartLogoTexture, Rect(n + 346, 170, 38, 50), Rect(n7 * 38, 50, 38, 50), uint8_t(rogoAlphaA().alpha));
                }
            }
            CTextureManager_ReloadTexture(TexManager, 0, 2);
            int n = w.dunFloorTitleStep + 96;
            if (fptosi(btActStatus().gauge) >= 100)
            {
                if (!btActStatus().gaugeFullBlink)
                {
                    set2DSprite3.from(0x1db019c)(0, w.dunWepReadyTexture, Rect(40, 396, 128, 28), Rect(0, 0, 128, 28), n & 255);
                }
                else
                {
                    set2DSprite3.from(0x1db01f0)(0, w.dunWepReadyTexture, Rect(40, 396, 128, 28), Rect(0, 28, 128, 28), n & 255);
                }
            }
            Float gauge = btActStatus().gauge;
            if (fptosi(gauge) < 100)
            {
                int fptosi2 = fptosi(gauge);
                set2DSprite3.from(0x1db0270)(0, w.dunWepReadyTexture, Rect(40, 396, 128, 28), Rect(0, 84, 128, 28), n & 255);
                set2DSprite3.from(0x1db02c0)(0, w.dunWepReadyTexture, Rect(66, 396, fptosi2, 28), Rect(26, 56, fptosi2, 28), n & 255);
            }
            if (w.dunMiniMapStatus && w.nowDngMap->mapNumber == 1)
            {
                CTextureManager_ReloadTexture(TexManager, 0, 31);
                sceVu0CopyVector(vector15, w.dunMainChara + 544);
                CFrame_GetRotation(w.dunMainChara, vector16);
                CDungeonMap_DrawMiniMap(w.nowDngMap, vector15, vector16->y);
                CMonstorUnit_DrawMapSymbol.from(0x1db0348)(w.nowMonstorUnit, vector15);
                CRandomItem_MapSymbolDraw(w.dunRandomItem);
            }
            topStatusInfo(w.dunFloorTitleStep, w.dunItemSlot, w.dunStatus->floor);
            BtStatusErrDraw(w.dunFloorTitleStep);
            for (int i = 0; turn(i < 32); i++)
                CHitValue_Draw(HitValue + i * 96);
            if (w.dunPlayStarted)
            {
                CTextureManager_ReloadTexture(TexManager, 0, 7);
                set2DSprite2(0, CTextureManager_GetTexture2(TexManager, 0x1dc2ea0 /* "pause" */, -1), Rect(256, 204, 128, 40), 0, 0);
            }
            setbilinear(1);
        }
        if (!w.dunMoveReset)
            MonsterNameDraw();
        SetMonsterNameDrawFlag(0);
        if (edEventInfo().screenFilter)
        {
            sceVu0CopyVector(vector17, AddressOf(g_EdEventInfo, filterR));
            *intRect2 = {0, 0, 10240, 3584};
            int n = fptosi(vector17->x) & 255;
            int n2 = fptosi(vector17->y) & 255;
            int n3 = fptosi(vector17->z) & 255;
            MGFillBox(intRect2, n, n2, n3, fptosi(vector17->w) & 255);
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
        *Pointer<uint64_t>(int(AddressOf(loadStartLogoFrame, files[4]).address)) = files45;
        loadStartLogoFrame->files[6] = file6.bits;
        uint64_t textures45 = startLogoTextures().textures45;
        Float texture6 = asFloat(startLogoTextures().texture6);
        *Pointer<Quad>(frame + 0x50) = *Pointer<Quad>(0x1dc2920);
        *Pointer<uint64_t>(int(AddressOf(loadStartLogoFrame, textures[4]).address)) = textures45;
        loadStartLogoFrame->textures[6] = texture6.bits;
        loadStartLogoFrame->loadList[0] = NameExchg(loadStartLogoFrame->files[n], 0);
        loadStartLogoFrame->loadList[1] = 0;
        btStartLogoBuffer().used = 0;
        CDataAlloc2_1_Alloc(BtStartLogoBuffer, (((LoadTempTexture(AddressOf(loadStartLogoFrame, loadList[0]), 8, btStartLogoBuffer().base) >> 6) + 1) << 6) >> 4);
        int textures = loadStartLogoFrame->textures[n];
        world().dunStartLogoTexture = CTextureManager_GetTexture2(TexManager, textures, -1);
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
        Pointer<char> text(frame + 0xa0);
        Pointer<char> text2(frame + 0xe0);
        Pointer<char> text3(frame + 0x120);
        Pointer<char> text4(frame + 0x160);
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
        Pointer<WeaponHave> dunStatus = w.dunStatus.as<WeaponHave>();
        BtGetWeaponNamePath3(text2, text3, Pointer<WeaponHave>(Pointer<CDngStatusData>(dunStatus.address)->weaponSlots[0] * 248 + dunStatus.address + 17676)->weaponId);
        Pointer<WeaponHave> dunStatus2 = w.dunStatus.as<WeaponHave>();
        printf(0x1dc31b8 /* "[%d] %s\n" */, Pointer<WeaponHave>(Pointer<CDngStatusData>(dunStatus2.address)->weaponSlots[0] * 248 + dunStatus2.address + 17676)->weaponId, text2);
        strcpy(text, 0x1dc31d0 /* "commenu/weapon/" */);
        strcat(text, text2);
        LoadFile(0x1dc31e0 /* "dun/mainchara/c01d.chr" */, w.readBuffer, fileSize);
        int n = w.readBuffer + ((uint32_t(((fileSize->size >> 6) + 1) << 6) >> 2) << 2);
        LoadFile(0x1dc3200 /* "commenu/weapon/c01w00.chr" */, n, fileSize2);
        int n2 = n + ((uint32_t(((fileSize2->size >> 6) + 1) << 6) >> 2) << 2);
        LoadFile(0x1dc3220 /* "commenu/weapon/c01w01.chr" */, n2, fileSize3);
        int n3 = n2 + ((uint32_t(((fileSize3->size >> 6) + 1) << 6) >> 2) << 2);
        LoadFile(text, n3, value);
        wait_now_loading_vsync();
        LoadChara2(w.dunStatus->chara, 1, w.readBuffer, n, n2, n3);
        CFrame_SetPosition2(w.dunMainChara, 200.0f, 0.0f, 150.0f);
        int main_EffectPtr = Get_Main_EffectPtr(w.dunStatus->chara, 0);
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
        sprintf(text4, 0x1dc3360 /* "kara0%d.mds" */, w.dunNumber + 1);
        w.dunKaraModel = LoadMDSFile2(GetPackFile2(w.readBuffer, text4, 0), MainModelBuffer, 0, 0, 0);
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
        Pointer<FMatrix> matrix(frame + 0x30);
        Pointer<FMatrix> matrix2(frame + 0x70);
        Pointer<FMatrix> matrix3(frame + 0xb0);
        World &w = world();
        MGGetPLight(matrix, matrix2);
        sceVu0CopyMatrix(matrix3, matrix);
        matrix->m00 *= 0.2f;
        matrix->m20 *= 0.2f;
        MGSetPLight(matrix, matrix2);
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
        sceVu0CopyMatrix(matrix, matrix3);
        MGSetPLight(matrix, matrix2);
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
        EdGetFadeColor(vector);
        MGSetBGColor(vector);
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
        Pointer<DngTreasureBox> nowDngMap = w.nowDngMap.as<DngTreasureBox>();
        for (int i = 0; turn(i < 48); i++)
        {
            Member(DngEvent, kind, i * 80 + nowDngMap.address + 36184) = -1;
            Member(DngEvent, word2C, i * 80 + nowDngMap.address + 36220) = 0;
        }
        for (int i = 0; turn(i < 24); i++)
        {
            Pointer<DngTreasureBox>(i * 64 + nowDngMap.address + 46688)->used = 0;
            Member(DngTreasureBox, angle, i * 64 + nowDngMap.address + 46732) = 0.0f;
            Member(DngTreasureBox, itemTrap, i * 64 + nowDngMap.address + 46736) = 0;
        }
        Pointer<DngMap>(nowDngMap.address)->treasureBoxCount = 0;
        for (int i = 0; turn(i < 8); i++)
            Member(DngAtlaBall, active, i * 32 + nowDngMap.address + 48276) = 0;
        Pointer<DngMap>(nowDngMap.address)->atlaBallCount = 0;
        for (int i = 0; turn(i < 4); i++)
            Member(DngRoomLink, boxSet, i * 24 + nowDngMap.address + 48540) = 0;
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
        Float dummyModels = asFloat(MainDungeonMap->dummyModels[1]);
        Float dummyModels2 = asFloat(MainDungeonMap->dummyModels[2]);
        uraDungeonMap().dummyModels[0] = MainDungeonMap->dummyModels[0];
        uraDungeonMap().dummyModels[1] = dummyModels.bits;
        uraDungeonMap().dummyModels[2] = dummyModels2.bits;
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
        for (int i = 0; turn(i < 96); i++)
        {
            UraEventMan->slots[i].event = nullptr;
            UraEventMan->slots[i].active = 0;
            UraEventMan->slots[i].used = 0;
            UraEventMan->slots[i].word30 = 0;
            UraEventMan->slots[i].word3C = -1;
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
        Pointer<int> value(frame + 0x4cc);
        World &w = world();
        sprintf(baseTexData().name2, 0x1dc2be0 /* "gatekey0%d.img" */, w.dunNumber + 1);
        LoadFile(0x1dc2bf0 /* "dun/pack/teximg2.pac" */, w.readBuffer, 0);
        wait_now_loading_vsync();
        int i = 0;
        for (;;)
        {
            int n = *Pointer<uint32_t>(AddressOf(texdata_5, gap000[i * 12]).address);
            if (!n)
            {
                loadBaseTextureFrame->textures[i].name = 0;
                CTextureManager_LoadTextureBlock2(TexManager, -1, AddressOf(loadBaseTextureFrame, textures[0]));
                return;
            }
            loopTurned();
            if (int8_t(*Pointer<uint8_t>(n)) == 35)
                loadBaseTextureFrame->textures[i].name = n;
            else
            {
                int packFile2 = GetPackFile2(w.readBuffer, n, value);
                if (packFile2)
                    loadBaseTextureFrame->textures[i].name = packFile2;
                else
                {
                    printf(0x1dc2c10 /* "Error::Pack->FileNotFound [%d]%s!!\n" */, i, n);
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
        copyBlock(AddressOf(loadTempTextureFrame, textures[0]), 0x1dc26d0, 80, 16);
        loadTempTextureFrame->textures[6].value = *Pointer<uint32_t>(0x1dc2720);
        int i2 = 0;
        int i3 = 0;
        for (;;)
        {
            int n = *Pointer<uint32_t>(a0 + i2 * 4);
            if (!n)
            {
                CTextureManager_DeleteTextureBlock(TexManager, a1);
                CTextureManager_LoadTextureBlockEX(TexManager, a1, AddressOf(loadTempTextureFrame, textures[0]));
                return i3;
            }
            loopTurned();
            LoadFile(n, i, fileSize);
            wait_now_loading_vsync();
            int size = fileSize->size;
            i3 += size;
            loadTempTextureFrame->textures[i2].slot = a1;
            loadTempTextureFrame->textures[i2].name = i;
            i += ((size >> 6) + 1) << 6;
            i2++;
        }
    }
    DC_OVERLAY_WAITS(dun, 0x1dabed0);

    // SetTempTexture(int, char *): it calls CTextureManager::DeleteTextureBlock, CTextureManager::LoadTextureBlockEX.
    DC_OVERLAY_FUNCTION(dun, 0x1dabff0, "SetTempTexture__FiPc", int, SetTempTexture, (int a0, int a1))
    {
        Frame<0x40> frame;
        Pointer<TextureFileEntry> textureFileEntry(frame + 0x20);
        Pointer<uint64_t> value(frame + 0x30);
        uint64_t dword10 = tempTextureList().dword10;
        *textureFileEntry.as<Quad>() = *Pointer<Quad>(0x1dc2730);
        *value = dword10;
        textureFileEntry->slot = a0;
        textureFileEntry->name = a1;
        CTextureManager_DeleteTextureBlock(TexManager, a0);
        return CTextureManager_LoadTextureBlockEX(TexManager, a0, textureFileEntry);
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
