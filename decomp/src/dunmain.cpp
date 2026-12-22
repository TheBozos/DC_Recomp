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
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint64_t sb(uint8_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(v))); }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }

        constexpr uint32_t kGetPLight = 0x12dcb0, kSetPLight = 0x12dc20, kGetAmbient = 0x12dd30,
                           kSetAmbient = 0x12dd00, kCopyMatrix = 0x121840, kCopyVector = 0x121830,
                           kSearchFrame = 0x128700, kWorldPosition = 0x128d60, kFptodp = 0x111240, kSqrt = 0x11db30,
                           kDptofp = 0x110648, kNormalize = 0x121648, kSinf = 0x11d8a0, kErrColour = 0x1b1960,
                           kDamageColour = 0x1dc0f20, kAmbientAnime = 0x1dc1050, kReloadTexture = 0x133070,
                           kTextureAnime = 0x138050, kDraw = 0x139310;
        constexpr uint32_t kTextures = 0x1c75870, kMainChara = 0x1ea1d20, kLampFrame = 0x1dc2e90;
        // gp words (0x2A97F0 + off; the lamp and its level are native: dunLampState, dunLampLevel): the camera, the
        // event mode, the pulse's switch, pi and pi / 32 (.sdata constants), the companion.
        constexpr int16_t kPi = -0x7f50, kPiBy32 = -0x7a30;
    }

    // void Draw_MainUnit(). Its frame: the point lights at sp + 0x40 and 0x80 (each a 4x4 matrix), their copies at
    // 0xC0 and 0x100, the light's direction at 0x160, the camera's position at 0x150, the frame's world position at
    // 0x170, its matrix at 0x180, the ambient at 0x1C0, the kept ambient at 0x1D0. s0 the frame, then sp + 0x164;
    // s1 sp + 0x168; f20 the strength (saved at sp + 0).
    DC_OVERLAY_FUNCTION(dun, 0x1dade10, "Draw_MainUnit__Fv", void, Draw_MainUnit, ())
    {
        Frame<0x1e0> frame;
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
            *Pointer<uint32_t>(frame + 0x140) = Member(DrawMainUnitFrame, unitMatrix.m30, frame + 0x1b0);
            *Pointer<uint32_t>(frame + 0x144) = Member(DrawMainUnitFrame, unitMatrix.m31, frame + 0x1b4);
            *Pointer<uint32_t>(frame + 0x148) = Member(DrawMainUnitFrame, unitMatrix.m32, frame + 0x1b8);
            CFrame_GetWorldPosition(frame2, frame + 0x170, frame + 0x140);
            sceVu0CopyVector(frame + 0x150, w.dunMainChara + 544);
            Member(DrawMainUnitFrame, toUnit.x, frame + 0x160) = (asFloat(Member(DrawMainUnitFrame, unitPos.x, frame + 0x170)) - asFloat(Member(DrawMainUnitFrame, cameraPos.x, frame + 0x150))).bits;
            int n = frame + 0x164;
            *Pointer<uint32_t>(n) = (asFloat(Member(DrawMainUnitFrame, unitPos.y, frame + 0x174)) - asFloat(Member(DrawMainUnitFrame, cameraPos.y, frame + 0x154)) - 12.0f).bits;
            int n2 = frame + 0x168;
            *Pointer<uint32_t>(n2) = (asFloat(Member(DrawMainUnitFrame, unitPos.z, frame + 0x178)) - asFloat(Member(DrawMainUnitFrame, cameraPos.z, frame + 0x158))).bits;
            Float x = asFloat(Member(DrawMainUnitFrame, toUnit.x, frame + 0x160));
            Float f = asFloat(*Pointer<uint32_t>(n));
            Float f2 = asFloat(*Pointer<uint32_t>(n2));
            Float dptofp2 = dptofp(sqrt(fptodp(x * x + f * f + f2 * f2)));
            if (dptofp2 <= 10.0f)
                dptofp2 = 10.0f;
            Float f3 = 5.0f * (100.0f / (dptofp2 * dptofp2));
            int n3 = frame + 0x160;
            sceVu0Normalize(n3, n3);
            Member(DrawMainUnitFrame, toUnit.x, frame + 0x160) = (asFloat(Member(DrawMainUnitFrame, toUnit.x, frame + 0x160)) * f3).bits;
            *Pointer<uint32_t>(n) = (asFloat(*Pointer<uint32_t>(n)) * f3).bits;
            *Pointer<uint32_t>(n2) = (asFloat(*Pointer<uint32_t>(n2)) * f3).bits;
            Member(DrawMainUnitFrame, toUnit.w, frame + 0x16c) = 0;
            Member(DrawMainUnitFrame, lights.m03, frame + 0x4c) = Member(DrawMainUnitFrame, toUnit.x, frame + 0x160);
            Member(DrawMainUnitFrame, lights.m13, frame + 0x5c) = *Pointer<uint32_t>(n);
            Member(DrawMainUnitFrame, lights.m23, frame + 0x6c) = *Pointer<uint32_t>(n2);
            Member(DrawMainUnitFrame, lights.m33, frame + 0x7c) = 0;
            Float dunLampLevel = asFloat(w.dunLampLevel);
            for (uint32_t n4 = 0; n4 < 4; n4++)
                *Pointer<uint32_t>(frame + 0xb0 + 4 * n4) = (Float::raw(kColour[int(n4)]) * dunLampLevel).bits;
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
                    w.mainUnitPulse = 0;
                    w.mainUnitPulseStarted = 1;
                }
                Float mainUnitPulse = asFloat(w.mainUnitPulse);
                Float f4 = asFloat(*Pointer<uint32_t>(0x2a18a0));
                if (mainUnitPulse < f4)
                    w.mainUnitPulse = (mainUnitPulse + asFloat(*Pointer<uint32_t>(0x2a1dc0))).bits;
                else
                    w.mainUnitPulse = (mainUnitPulse - f4).bits;
                Member(DrawMainUnitFrame, ambient.x, frame + 0x1c0) = Float(96.0f).bits;
                Member(DrawMainUnitFrame, ambient.y, frame + 0x1c4) = Float(96.0f).bits;
                Member(DrawMainUnitFrame, ambient.z, frame + 0x1c8) = (96.0f + 96.0f * sinf(asFloat(w.mainUnitPulse))).bits;
            }
            // The status error's colour, when one shows.
            if (BtStatusErrColorSet())
            {
                Member(DrawMainUnitFrame, ambient.x, frame + 0x1c0) = w.statusColor.r;
                Member(DrawMainUnitFrame, ambient.y, frame + 0x1c4) = w.statusColor.g;
                Member(DrawMainUnitFrame, ambient.z, frame + 0x1c8) = w.statusColor.b;
            }
            Float setUnitDamageColor2 = setUnitDamageColor(0);
            if (128.0f != setUnitDamageColor2)
            {
                Member(DrawMainUnitFrame, ambient.x, frame + 0x1c0) = setUnitDamageColor2.bits;
                Member(DrawMainUnitFrame, ambient.y, frame + 0x1c4) = setUnitDamageColor2.bits;
                Member(DrawMainUnitFrame, ambient.z, frame + 0x1c8) = setUnitDamageColor2.bits;
                Member(DrawMainUnitFrame, ambient.w, frame + 0x1cc) = Float(128.0f).bits;
            }
            unitAmbientAnime(frame + 0x1c0);
        }
        MGSetAmbient(frame + 0x1c0);
        CTextureManager_ReloadTexture(kTextures, 0, 17);
        CCharacter_TextureAnime(kMainChara, 17);
        CCharacter_Draw.from(0x1dae1f4)(kMainChara);
        Pointer<CCharacter> dunPlayerChara(w.dunPlayerChara);
        if (dunPlayerChara && dunPlayerChara->rootFrame && btActStatus().weaponDrawn)
        {
            CTextureManager_ReloadTexture(kTextures, 0, 29);
            Pointer<CCharacter> dunPlayerChara2(w.dunPlayerChara);
            callAt<void>(Pointer<CCharacterVtbl>(dunPlayerChara2->vtable)->draw, int(dunPlayerChara2.address));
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
        World &w = world();
        w.dunClearedWord[1] = 0;
        w.dunPlayStarted = 0;
        w.dunAllDraw = 0;
        w.dunNumber = w.mainDungeon;
        w.dunStatus = CSaveData_GetDngStatus(w.saveDataPtr);
        CUserStatus_Init(w.dunStatus);
        if (btEventInfo().noStatusRecover != 1)
        {
            Pointer<CDngStatusData> dunStatus(w.dunStatus);
            for (int i = 0; turn(i < 6); i++)
            {
                Pointer<CDngStatusData> dngStatusData((i << 1) + dunStatus.address);
                dngStatusData->hp[0] = dngStatusData->hpMax[0];
                dunStatus->statusErrors[i] = 0;
                dngStatusData->statusTimers[0] = 0;
            }
            dunStatus->limitZone = -1;
        }
        Pointer<CDngStatusData>(w.dunStatus)->dungeon = w.dunNumber;
        sceVu0CopyMatrix(0x1df86b0, 0x1dc2460);
        sceVu0CopyMatrix(0x1df86f0, 0x1dc24d0);
        sceVu0CopyVector(0x1df8730, 0x1dc24c0);
        sceVu0CopyMatrix(0x1df8740, 0x1dc2460);
        sceVu0CopyMatrix(0x1df8780, 0x1dc24d0);
        sceVu0CopyVector(0x1df87c0, 0x1dc24c0);
        InitializeDataBuffer();
        SetDataBuffer(0x1f06640, 38000);
        SetDataBuffer(0x2ab020, 10000);
        SetDataBuffer(0x1f06660, 210000);
        SetDataBuffer(0x1f06690, 65000);
        SetDataBuffer(0x2ab030, 46000);
        SetDataBuffer(0x1f06870, 35000);
        SetDataBuffer(0x1f066a0, 10500);
        SetDataBuffer(0x1f066b0, 3500);
        SetDataBuffer(0x1f066c0, 5000);
        SetDataBuffer(0x1f06840, 100000);
        for (int i2 = 0; turn(i2 < 6); i2++)
            SetDataBuffer((i2 << 4) + 0x1f067e0, 2501);
        for (int i3 = 0; turn(i3 < 16); i3++)
            SetDataBuffer((i3 << 4) + 0x1f066e0, 1875);
        SetDataBuffer(0x1f06650, 688000);
        SetPacketReadBuffer(37700, 280000);
        w.dunDataBuffer = w.readBuffer;
        CCameraFollow_SetDistance(0x1dc45e0, 60.0f);
        CCameraFollow_SetHeight(0x1dc45e0, 0.0f);
        CCameraFollow_SetFollow(0x1dc45e0, 0.0f, 0.0f, 0.0f);
        CCameraFollow_Step(0x1dc45e0, 10);
        CCamera_SetSpeed(0x1dc45e0, 8.0f);
        CCameraFollow_FollowOn(0x1dc45e0);
        CCameraFollow_SetDistance(0x1dc48e0, 60.0f);
        CCameraFollow_SetHeight(0x1dc48e0, 0.0f);
        CCameraFollow_SetFollow(0x1dc48e0, 0.0f, 0.0f, 0.0f);
        CCameraFollow_Step(0x1dc48e0, 10);
        CCamera_SetSpeed(0x1dc48e0, 8.0f);
        CCameraFollow_FollowOn(0x1dc48e0);
        w.dunCamera = 0x1dc45e0;
        w.nowDngMap = 0x1dc4be0;
        CDungeonMap_initalize(w.nowDngMap);
        CTextureAnime_Initialize(0x1f00150, 0x1f00340, 96);
        for (int i4 = 0; turn(i4 < 64); i4++)
        {
            Pointer<CDungeonEvent> dungeonEvent((i4 << 6) + 0x1df36b0);
            dungeonEvent->name[0] = 0;
            dungeonEvent->word20 = -1;
            dungeonEvent->partsId = -1;
            dungeonEvent->active = 0;
            dungeonEvent->used = 0;
        }
        for (int i5 = 0; turn(i5 < 96); i5++)
        {
            int n = (i5 << 6) + 0x1df36b0;
            Pointer<CDungeonEventData>(n + 4096)->event = 0;
            Member(CDungeonEventData, active, uint32_t(n + 4148)) = 0;
            Member(CDungeonEventData, used, uint32_t(n + 4152)) = 0;
            Member(CDungeonEventData, word30, uint32_t(n + 4144)) = 0;
            Member(CDungeonEventData, word3C, uint32_t(n + 4156)) = -1;
        }
        w.dunEventMan = 0x1df36b0;
        w.dunMapCalc = 0;
        for (int i6 = 0; turn(i6 < 12); i6++)
        {
            Pointer<CCharacter> character(i6 * 4528 + 0x1de6200);
            callAt<void>(Pointer<CCharacterVtbl>(character->vtable)->initialize, int(character.address));
            int n2 = i6 << 2;
            Element(DranMapField, colFrames, uint32_t(n2 + 0x1df3640)) = 0;
            Element(DranMapField, pieceStates, uint32_t(n2 + 0x1df3670)) = 3;
        }
        dranMapField().modelCount = 0;
        dranMapField().colCount = 0;
        w.nowDranMapField = 0x1de6200;
        w.dunCollision = 0x1efc140;
        for (int i7 = 0; turn(i7 < 12); i7++)
            Element(CShot, active, uint32_t((i7 << 2) + 0x1ec8910)) = 0;
        w.dunShots = 0x1ec8540;
        healEffect().busy = 0;
        WaterSplash_Init();
        for (int i8 = 0; turn(i8 < 5); i8++)
            CSHOT_EFFECT_Initialize(i8 * 41312 + 0x1ec8940);
        w.dunMonsterData = 0x1ec8940;
        for (int i9 = 0; turn(i9 < 5); i9++)
            CSHOT_EFFECT_Initialize(i9 * 41312 + 0x1e5b380);
        for (int i10 = 0; turn(i10 < 16); i10++)
        {
            int n3 = i10 << 2;
            Element(CShotMachinegun, power, uint32_t(n3 + 0x1efb230)) = 1;
            Element(CShotMachinegun, age, uint32_t(n3 + 0x1efb2b0)) = 0;
        }
        for (int i11 = 0; turn(i11 < 64); i11++)
        {
            int n4 = i11 << 2;
            *Pointer<uint32_t>(n4 + 0x1efbcf0) = 1;
            *Pointer<uint32_t>(n4 + 0x1efbef0) = -1;
        }
        ozumondFire().firstFlame = 0;
        w.btEscapeShown = 0;
        CHitMark_Initialize(0x1ebdae0);
        for (int i12 = 0; turn(i12 < 16); i12++)
        {
            int n5 = i12 * 17;
            CHitMark_Initialize(n5 * 96 + 0x1ebe140);
        }
        for (int i13 = 0; turn(i13 < 16); i13++)
            *Pointer<uint32_t>((i13 << 2) + 0x1efc100) = -1;
        w.dunSeStopped = 0;
        for (int i14 = 0; turn(i14 < 32); i14++)
        {
            int n6 = i14 * 96;
            *Pointer<uint32_t>(n6 + 0x1ec799c) = 0;
            *Pointer<uint32_t>(n6 + 0x1ec7950) = 0;
        }
        w.dunHitValues = 0x1ec7940;
        mainMonstorUnit().baseModelCount = 0;
        mainMonstorUnit().currentUnit = 0;
        for (int i15 = 0; turn(i15 < 16); i15++)
            Element(CMonstorUnit, allocs, uint32_t((i15 << 2) + 0x1df87d0)) = (i15 << 4) + 0x1f066e0;
        mainMonstorUnit().pendingEvent = -1;
        CMonstorUnit_CleanViewMonstor(0x1df87d0, 0);
        BtSetEventExtendTable();
        w.nowMonstorUnit = 0x1df87d0;
        w.nowWeaponHave = 0x1ea7590;
        SetWeaponAttachStatus(w.nowWeaponHave);
        w.dunEventMode = 0;
        edEventInfo().projection = Float(-1.0f).bits;
        edEventInfo().screenFilter = 0;
        EdFadeInit();
        ClearGateKeyStack();
        CTextureManager_Initialize(0x1c75870, 16352);
        LoadBaseTexture();
        LoadFileMenuData(0x1dc2d78, w.readBuffer);
        wait_now_loading_vsync();
        CTextureManager_EnterIMGFile(0x1c75870, w.readBuffer, -1, 0, 0);
        LoadFileMenuData(0x1dc2d88, w.readBuffer);
        wait_now_loading_vsync();
        CTextureManager_EnterFixTextureZ(0x1c75870, w.readBuffer);
        CMainItemModel_Initialize(0x1ec5060);
        for (int i16 = 0; turn(i16 < 4); i16++)
        {
            int n7 = i16 << 2;
            Element(ActiveItem, itemIds, uint32_t(n7 + 0x1ec7874)) = -1;
            Element(ActiveItem, slotModels, uint32_t(n7 + 0x1ec7884)) = -1;
        }
        activeItem().modelHandle = -1;
        activeItem().selectedSlot = 1;
        activeItem().modelMan = 0x1ec5060;
        BtSetActiveItemModel(w.readBuffer);
        btActStatus().attackRunning = 0;
        btActStatus().lastMotion = -1;
        btActStatus().lastMotion2 = -1;
        btActStatus().motion = 0;
        btActStatus().jumping = 0;
        btActStatus().gauge = Float(100.0f).bits;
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
        btActStatus().lungeX = 0;
        btActStatus().lungeY = 0;
        btActStatus().lungeZ = 0;
        btActStatus().lungeW = 0;
        btActStatus().lungeSpeed = 0;
        btActStatus().lungeDecay = 0;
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
        CDispCtrl_FadeInit(0x1dc4bd0, 128.0f);
        CDispCtrl_FadeInStart(0x1dc4bd0, 1.0f);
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
        ClsMes_Preset(0x1eb6420, 1);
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
        dngMes1().glyphBuf = 0x1cf8b40;
        ClsMes_Preset(0x1eb7be0, 1);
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
        dngMes2().glyphBuf = 0x1cf8c40;
        dngMesStb().cols = 70;
        dngMesStb().rows = 10;
        dngMesStb().lineCount = 0;
        dngMesStb().textWidthPx = 0;
        dngMesStb().textHeightPx = 0;
        dngMesStb().fade = 0;
        dngMesStb().fadeIn = 1;
        dngMesStb().textSpeed = dngMesStb().textSpeedNormal;
        dngMesStb().pageEnd = 0;
        dngMesStb().shownChars = 0;
        dngMesStb().entriesDone = 0;
        dngMesStb().pageStart = 0;
        dngMesStb().pageLast = 0;
        ClsMes_InitMesWinTbl(0x1eb93a0);
        dngMesStb().clutDefault = dngMesStb().clutNow;
        dngMesStb().waitFrames = 0;
        dngMesStb().pageFrames = 0;
        dngMesStb().pageAutoFrames = 0;
        dngMesStb().mesId = -1;
        dngMesStb().alpha = 128;
        for (int i17 = 0; turn(i17 < 10); i17++)
            Element(ClsMes, textVars, uint32_t((i17 << 2) + 0x1ebaa80)) = -1;
        for (int i18 = 0; turn(i18 < 8); i18++)
            Element(ClsMes, numbers, uint32_t((i18 << 2) + 0x1ebaaa8)) = 0;
        dngMesStb().number = 0;
        dngMesStb().numberSigned = 0;
        dngMesStb().numberZero = 1;
        dngMesStb().numberNarrow = 0;
        dngMesStb().extraW = -1;
        dngMesStb().extraH = -1;
        dngMesStb().cursorLine = -1;
        dngMesStb().cursorY = 0;
        dngMesStb().cursorOnly = 0;
        for (int i19 = 0; turn(i19 < 10); i19++)
        {
            int n8 = i19 << 3;
            Pointer<MesLinePos>(n8 + 0x1ebaaf0)->x = -1;
            Member(MesLinePos, y, uint32_t(n8 + 0x1ebaaf4)) = -1;
        }
        ClsMes_Preset(0x1eb93a0, 4);
        dngMesStb().maxCols = 21;
        dngMesStb().maxRows = 4;
        dngMesStb().textSpeed = Float(1.0f).bits;
        dngMesStb().textSpeedNormal = Float(1.0f).bits;
        dngMesStb().fadeStep = Float(1.0f).bits;
        dngMesStb().endCursor = 0;
        dngMesStb().fontTexture = 26;
        dngMesStb().tailOn = 0;
        dngMesStb().clutDefault = Color2Clut(0x80bfbfbf) & 255;
        dngMesStb().maxCols = 15;
        dngMesStb().cellW = 12;
        dngMesStb().cellH = 24;
        dngMesStb().glyphBuf = 0x1cf8d40;
        btEventMes0().cellW = 12;
        btEventMes0().cellH = 20;
        btEventMes0().maxCols = 21;
        btEventMes0().maxRows = 4;
        Float f = asFloat(*Pointer<uint32_t>(0x2a186c));
        btEventMes0().textSpeed = f.bits;
        btEventMes0().textSpeedNormal = f.bits;
        btEventMes0().fontTexture = 26;
        btEventMes0().frameStyle = 0;
        btEventMes0().endCursor = 0;
        btEventMes0().centerText = 1;
        Float f2 = asFloat(*Pointer<uint32_t>(0x2a1870));
        btEventMes0().fadeStep = f2.bits;
        btEventMes0().endCursor = 1;
        btEventMes0().glyphBuf = 0x1cf8b40;
        btEventMes1().maxCols = 22;
        btEventMes1().maxRows = 5;
        btEventMes1().cellW = 12;
        btEventMes1().cellH = 24;
        btEventMes1().textSpeed = f.bits;
        btEventMes1().textSpeedNormal = f.bits;
        btEventMes1().fontTexture = 26;
        btEventMes1().frameStyle = 0;
        btEventMes1().endCursor = 0;
        btEventMes1().centerText = 1;
        btEventMes1().fadeStep = f2.bits;
        btEventMes1().endCursor = 1;
        btEventMes1().glyphBuf = 0x1cf8c40;
        int n9 = btMesBuffer().base + (btMesBuffer().used << 4);
        sprintf(int(frame + 0x20), int(0x1dc2da0), int(w.languageCode));
        LoadFile(frame + 0x20, n9, frame + 0x8c);
        wait_now_loading_vsync();
        ClsMes_SetBuff(0x1eb6420, n9);
        ClsMes_SetBuff(0x1eb7be0, n9);
        MonsterNameInit(0x1eb7be0, n9, 0x1cf8c40);
        ClsMes_SetBuff(0x1ebab60, n9);
        CDataAlloc2_1_Alloc(0x1f066a0, (((int(Pointer<FileSize>(frame + 0x8c)->size) >> 6) + 1) << 6) >> 4);
        CDataAlloc2_1_Align64(0x1f066a0);
        int n10 = btMesBuffer().base + (btMesBuffer().used << 4);
        sprintf(int(frame + 0x20), int(0x1dc2dd0), int(w.languageCode));
        LoadFile(frame + 0x20, n10, frame + 0x8c);
        wait_now_loading_vsync();
        ClsMes_SetBuff(0x1ebc320, n10);
        CDataAlloc2_1_Alloc(0x1f066a0, (((int(Pointer<FileSize>(frame + 0x8c)->size) >> 6) + 1) << 6) >> 4);
        CDataAlloc2_1_Align64(0x1f066a0);
        int n11 = btMesBuffer().base + (btMesBuffer().used << 4);
        LoadFile(0x1dc2e00, n11, frame + 0x8c);
        wait_now_loading_vsync();
        CDataAlloc2_1_Alloc(0x1f066a0, (int(Pointer<FileSize>(frame + 0x8c)->size) >> 4) + 1);
        ClsMes_SetBuff_system(0x1eb6420, w.systemMesEntry);
        ClsMes_SetBuff_system(0x1eb7be0, w.systemMesEntry);
        ClsMes_SetBuff_system(0x1ebab60, n11);
        ClearSystemMes();
        dngMessMan().messageId = -1;
        dngMessMan().framesLeft = 0;
        dngMessMan().pending = 1;
        w.dunLockTarget = -1;
        w.dunLockTarget2 = -1;
        CCharacter_Initialize(0x1ea4080);
        CCharacter_Initialize(0x1ea5230);
        CCharacter_Initialize(0x1ea63e0);
        for (int i20 = 0; turn(i20 < 32); i20++)
            Element(CWeaponFx, words490, uint32_t((i20 << 2) + 0x1e593d0)) = 0;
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
        for (int i21 = 0; turn(i21 < 4); i21++)
            CWeaponElement_Initialize(i21 * 1984 + 0x1e59480);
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
        if (int(w.dunNumber) >= 3)
            SndSePlay(66, 0, 0);
        SndAmbientPlay(0);
        SndAmbientSetVol(0);
        BtBattleMusic_Init();
        LoadData_dun();
        LoadStartLogo(w.dunNumber);
        initBlendCnt(8, 1.0f);
        w.dunLampState = 0;
        w.dunLampLevel = 0;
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
        if (int8_t(Pointer<CDngStatusData>(dunNumber + w.dunStatus)->deepestFloors[0]) == -1)
            BtAtraListMake(dunNumber);
        Pointer<CDngStatusData>(w.dunStatus)->word8B08 = 0;
        Pointer<CDngStatusData>(w.dunStatus)->pickUpShown = 0;
        w.dunSelectChara = int8_t(Pointer<CDngStatusData>(w.dunStatus)->chara);
        w.dunFloorTitleStep = 32;
        BtStatusAlarmInit();
        for (int i22 = 0; turn(i22 < 3); i22++)
            CItemBombEffect_Initialize(i22 * 192 + 0x1effed0);
        w.dunBombEffects = 0x1effed0;
        shockWave().active = 0;
        w.dunBombLight = 0x1f00110;
        bombInfo().aiming = 0;
        w.dunMenuOpen = 0;
        btActStatus().charaOn = 1;
        w.dunEyeCameraOn = 0;
        w.dunItemSlot = 1;
        w.dunLockOn = -1;
        w.dunLockOn2 = 0;
        if (Pointer<CDngStatusData>(w.dunStatus)->minimapMode != 3)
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
        CGamePad_AutoRepeatOff(0x1cbc540);
        CGamePad_MenuModeOff(0x1cbc540);
        w.dunTarget = 0;
        w.dunLockOnIndex = -1;
        enemyLifeGage().targetSet = 0;
        enemyLifeGage().barEnabled = 1;
        w.dunExitFloor = 0;
        w.dunExitDungeon = 0;
        w.dunClearedWord[0] = 0;
        w.dunWepReadyTexture = CTextureManager_GetTexture2(0x1c75870, 0x1dc2e18, -1);
        w.dunStayFrameTexture = CTextureManager_GetTexture2(0x1c75870, 0x1dc2e28, -1);
        w.dunShadowBufTexture = CTextureManager_GetTexture2(0x1c75870, 0x1dc2e38, -1);
        sprintf(int(frame + 0x60), int(0x1dc2e48), int(w.dunNumber + 1));
        w.dunFreeMapTexture = CTextureManager_GetTexture2(0x1c75870, frame + 0x60, -1);
        if (!w.dunFreeMapTexture)
            printf(int(0x1dc2e58));
        BtMapJumpCashClear();
        Pointer<DngMap>(w.nowDngMap)->viewLevel = Float(4.0f).bits;
        CDngStatusData_SetNowFloor(w.dunStatus, 0);
        Pointer<CDngStatusData>(w.dunStatus)->lastFloor = 255;
        dbgMsg().texName = 0x1dc2e68;
        dbgMsg().x = 32;
        dbgMsg().y = 80;
        dbgMsg().boxW = 256;
        dbgMsg().boxH = 224;
        dbgMsg().texAlpha = 96;
        DebugInfomationInit();
        EdDSetFont(0x1eb60d0);
        CStealItem_Initialize(0x1ea8300, w.dunKaraModel);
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
                CTextureManager_ReloadTexture(0x1c75870, 0, 40);
                DngActiveItemTextureCopy();
                DngActiveWeaponTextureCopy();
                w.btItemIconLoaded = 0;
            }
            EdFadeInOut();
            return;
        }
        if (!w.dunMapCalc)
        {
            MGSetPLight(0x1df86b0, 0x1df86f0);
            MGSetAmbient(0x1df8730);
            int dunBgColour = w.dunBgColour[0];
            Float f;
            if (dunBgColour >= 0)
                f = Float(dunBgColour);
            else
            {
                Float f2 = Float(int((uint32_t(dunBgColour) >> 1) | (dunBgColour & 1)));
                f = f2 + f2;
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
            Float f5;
            if (dunBgColour3 >= 0)
                f5 = Float(dunBgColour3);
            else
            {
                Float f6 = Float(int((uint32_t(dunBgColour3) >> 1) | (dunBgColour3 & 1)));
                f5 = f6 + f6;
            }
            MGSetBGColor2(f, f3, f5, 128.0f);
            MGSetFogParm(asFloat(mainFogRate().fogNear), asFloat(mainFogRate().fogFar), w.dunFogColour[0], w.dunFogColour[1], w.dunFogColour[2], asFloat(mainFogRate().fogParam2), asFloat(mainFogRate().fogParam3));
        }
        else
        {
            MGSetPLight(0x1df8740, 0x1df8780);
            MGSetAmbient(0x1df87c0);
            int dunBgColour22 = w.dunBgColour2[0];
            Float f7;
            if (dunBgColour22 >= 0)
                f7 = Float(dunBgColour22);
            else
            {
                Float f8 = Float(int((uint32_t(dunBgColour22) >> 1) | (dunBgColour22 & 1)));
                f7 = f8 + f8;
            }
            int dunBgColour23 = w.dunBgColour2[1];
            Float f9;
            if (dunBgColour23 >= 0)
                f9 = Float(dunBgColour23);
            else
            {
                Float f10 = Float(int((uint32_t(dunBgColour23) >> 1) | (dunBgColour23 & 1)));
                f9 = f10 + f10;
            }
            int dunBgColour24 = w.dunBgColour2[2];
            Float f11;
            if (dunBgColour24 >= 0)
                f11 = Float(dunBgColour24);
            else
            {
                Float f12 = Float(int((uint32_t(dunBgColour24) >> 1) | (dunBgColour24 & 1)));
                f11 = f12 + f12;
            }
            MGSetBGColor2(f7, f9, f11, 128.0f);
            MGSetFogParm(asFloat(subFogRate().fogNear), asFloat(subFogRate().fogFar), w.dunFogColour2[0], w.dunFogColour2[1], w.dunFogColour2[2], asFloat(subFogRate().fogParam2), asFloat(subFogRate().fogParam3));
        }
        if (w.btItemIconLoaded)
        {
            CTextureManager_ReloadTexture(0x1c75870, 0, 40);
            DngActiveItemTextureCopy();
            DngActiveWeaponTextureCopy();
            w.btItemIconLoaded = 0;
        }
        CTextureManager_ReloadTexture(0x1c75870, 0, 3);
        CTextureAnime_TexAnime(0x1f00150, 3);
        CDungeonMap_DrawBGModel(w.nowDngMap, w.dunCamera);
        CDungeonMap_DrawDummyModel(w.nowDngMap, w.dunCamera);
        Pointer<DngMap> nowDngMap(w.nowDngMap);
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
                CMotionModel_Draw(0x1eb5e50);
            if (w.btBigBoxShown)
                CMotionModel_Draw(0x1eb5f90);
        }
        if (w.dunEventMode)
        {
            int n = frame + 0x130;
            *Pointer<Quad>(n) = *Pointer<Quad>(0x1dc2750);
            DepthOfField(n, 3, 64, 0);
        }
        if (!w.dunLampState)
        {
            CTextureManager_ReloadTexture(0x1c75870, 0, 22);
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
            CTextureManager_ReloadTexture(0x1c75870, 0, 17);
            if (int8_t(Pointer<CDngStatusData>(w.dunStatus)->chara) == 1)
                CCharacter_Draw(0x1ea2ed0);
            Pointer<CCharacter> dunPlayerChara(w.dunPlayerChara);
            if (dunPlayerChara && int8_t(Pointer<CDngStatusData>(w.dunStatus)->chara) == 1 && dunPlayerChara->rootFrame && btActStatus().weaponDrawn)
            {
                CTextureManager_ReloadTexture(0x1c75870, 0, 29);
                Pointer<CCharacter> dunPlayerChara2(w.dunPlayerChara);
                callAt<void>(Pointer<CCharacterVtbl>(dunPlayerChara2->vtable)->draw, int(dunPlayerChara2.address));
            }
        }
        if (w.dunEventMode)
        {
            for (int i = 0; turn(i < 6); i++)
            {
                if (Element(EdEventInfo, npcDrawOf, uint32_t((i << 2) + 0x1d3d284)))
                {
                    CTextureManager_ReloadTexture(0x1c75870, 0, i + 32);
                    int n2 = i * 33;
                    int n3 = n2 * 160;
                    int n4 = n3 + 0x1ea8460;
                    CCharacter_TextureAnime(n4, Member(CNPCharacter, textureGroup, uint32_t(n3 + 0x1ea98ec)));
                    CNPCharacter_Draw(n4);
                    int beeNo = btEventInfo().beeNo;
                    if (i == beeNo)
                    {
                        int n5 = beeNo * 33;
                        DrawBee(Member(CNPCharacter, rootFrame, uint32_t(n5 * 160 + 0x1ea851c)), 15);
                    }
                }
            }
        }
        CDungeonMap_DrawNPCDraw(w.nowDngMap);
        CMainItemModel_Draw(0x1ec5060);
        CTextureManager_ReloadTexture(0x1c75870, 0, 6);
        DrawWaterLing();
        if (w.btWaterSplashed)
            CCharacter_Draw(0x1eb0020);
        if (Pointer<DngMap>(w.nowDngMap)->mapNumber == 1)
        {
            CTextureManager_ReloadTexture(0x1c75870, 0, 13);
            MGGetFBuffTex(frame + 0x680);
            Pointer<IntRect>(frame + 0x150)->x = 0;
            Member(IntRect, y, frame + 0x154) = 0;
            Member(IntRect, w, frame + 0x158) = Float(Float::raw(0x280)).bits;
            Member(IntRect, h, frame + 0x15c) = Float(Float::raw(0xe0)).bits;
            Pointer<CTexture> texture2(CTextureManager_GetTexture2(0x1c75870, 0x1dc2e98, -1));
            Pointer<GsTex0Reg> gsTex0Reg(frame + 0x688);
            gsTex0Reg->value = texture2->tex0;
            MGMoveImage(frame + 0x680, frame + 0x150, gsTex0Reg, 0, 0, 0);
            sceVu0CopyVector(frame + 0x160, w.dunMainChara + 544);
            CDungeonMap_DrawWater(w.nowDngMap, frame + 0x160, w.dunPaused);
        }
        if (!w.dunHudFlag && !w.dunEventMode)
        {
            CTextureManager_ReloadTexture(0x1c75870, 0, 19);
            CShockWave_Draw(w.dunBombLight, w.dunCamera);
            for (int i2 = 0; turn(i2 < 3); i2++)
                CItemBombEffect_Draw(i2 * 192 + 0x1effed0, w.dunCamera);
            for (int i3 = 0; turn(i3 < 5); i3++)
                CSHOT_EFFECT_Draw(i3 * 41312 + 0x1e5b380);
            int dunMonsterData = w.dunMonsterData;
            for (int i4 = 0; turn(i4 < 5); i4++)
                CSHOT_EFFECT_Draw(dunMonsterData + i4 * 41312);
            CSHOT_EFFECT_Draw(w.dunShotEffect);
        }
        sceVu0CopyVector(frame + 0x170, w.dunMainChara + 544);
        CTextureManager_ReloadTexture(0x1c75870, 0, 14);
        CDungeonMap_DrawRaster(w.nowDngMap, w.dunMainChara);
        Pointer<DngMap> nowDngMap2(w.nowDngMap);
        if (nowDngMap2->mapNumber == 1)
            CDungeonMap_DrawFire(nowDngMap2, w.dunMainChara, w.dunCamera);
        else
            CDungeonMap_DrawFireFreeStyle(nowDngMap2, w.dunMainChara, w.dunCamera);
        if (w.dunLampState && w.btAtraShortStarted)
        {
            CTextureManager_ReloadTexture(0x1c75870, 0, 28);
            CCharacter_Draw(0x1eb4ca0);
        }
        if (w.btGateKeyShown)
        {
            CTextureManager_ReloadTexture(0x1c75870, 0, 28);
            MGDraw(w.btItemModel);
        }
        if (w.btSmallBoxShown)
        {
            MGGetAmbient(frame + 0x180);
            CTextureManager_ReloadTexture(0x1c75870, 0, 22);
            CMotionModel_Draw(0x1eb5ef0);
            CTextureManager_ReloadTexture(0x1c75870, 0, 28);
            sceVu0CopyVector(frame + 0x190, w.btItemModel + 544);
            sceVu0CopyVector(frame + 0x1a0, frame + 0x190);
            if (!w.dunDrawSpinSet[0])
            {
                w.dunDrawSpin[0] = *Pointer<uint32_t>(0x2a1ddc);
                w.dunDrawSpinSet[0] = 1;
            }
            Float f13 = asFloat(w.dunDrawSpin[0]) + asFloat(*Pointer<uint32_t>(0x2a1d98));
            w.dunDrawSpin[0] = f13.bits;
            if (f13 >= asFloat(*Pointer<uint32_t>(0x2a18a0)))
                w.dunDrawSpin[0] = (asFloat(w.dunDrawSpin[0]) - asFloat(*Pointer<uint32_t>(0x2a1de0))).bits;
            Float f14 = 0.5f * sinf(asFloat(w.dunDrawSpin[0]));
            Member(FVector, y, frame + 0x194) = (asFloat(Member(FVector, y, frame + 0x194)) + f14).bits;
            CFrame_SetPosition(w.btItemModel, frame + 0x190);
            MGDraw(w.btItemModel);
            MGSetAmbient(frame + 0x180);
            CFrame_SetPosition(w.btItemModel, frame + 0x1a0);
        }
        if (w.btBigBoxShown)
        {
            CTextureManager_ReloadTexture(0x1c75870, 0, 22);
            MGDraw(itemOpenBigFx().mds);
            sceVu0CopyVector(frame + 0x1b0, w.btItemModel + 544);
            sceVu0CopyVector(frame + 0x1c0, frame + 0x1b0);
            if (!w.dunDrawSpinSet[1])
            {
                w.dunDrawSpin[1] = *Pointer<uint32_t>(0x2a1de4);
                w.dunDrawSpinSet[1] = 1;
            }
            Float f15 = asFloat(w.dunDrawSpin[1]) + asFloat(*Pointer<uint32_t>(0x2a1d98));
            w.dunDrawSpin[1] = f15.bits;
            if (f15 >= asFloat(*Pointer<uint32_t>(0x2a18a0)))
                w.dunDrawSpin[1] = (asFloat(w.dunDrawSpin[1]) - asFloat(*Pointer<uint32_t>(0x2a1de8))).bits;
            Float sinf2 = sinf(asFloat(w.dunDrawSpin[1]));
            Member(FVector, y, frame + 0x1b4) = (asFloat(Member(FVector, y, frame + 0x1b4)) + asFloat(*Pointer<uint32_t>(0x2a19e0)) * sinf2).bits;
            CFrame_SetPosition(w.btItemModel, frame + 0x1b0);
            CTextureManager_ReloadTexture(0x1c75870, 0, 28);
            MGDraw(w.btItemModel);
        }
        if (w.dunSeStopped)
        {
            CTextureManager_ReloadTexture(0x1c75870, 0, 11);
            sceVu0CopyVector(frame + 0x1d0, 0x1ea1d30);
            CObject_GetRotation2(0x1ea1d20, frame + 0x1e0);
            CCharacter_SetPosition(0x1eb3ad0, frame + 0x1d0);
            CCharacter_SetRotation(0x1eb3ad0, frame + 0x1e0);
            CCharacter_Draw(0x1eb3ad0);
        }
        if (w.btEscapeShown)
        {
            CTextureManager_ReloadTexture(0x1c75870, 0, 28);
            CCharacter_Draw(0x1eb2900);
        }
        CDungeonMap_DrawTrapCircle(w.nowDngMap);
        CTextureManager_ReloadTexture(0x1c75870, 0, 1);
        if (!w.dunHudFlag2 && !w.dunEventMode)
            CMonstorUnit_DrawMonstorCursor(w.nowMonstorUnit);
        if (btEventInfo().eventStarted)
        {
            sceVu0CopyVector(frame + 0x1f0, 0x1ea1d30);
            int n6 = frame + 0x1f4;
            Member(FVector, y, uint32_t(n6)) = (asFloat(Member(FVector, y, uint32_t(n6))) + 22.0f).bits;
            if (!w.dunDrawSpinSet[2])
            {
                w.dunDrawSpin[2] = *Pointer<uint32_t>(0x2a1dec);
                w.dunDrawSpinSet[2] = 1;
            }
            Float f16 = asFloat(w.dunDrawSpin[2]) + asFloat(*Pointer<uint32_t>(0x2a1df0));
            w.dunDrawSpin[2] = f16.bits;
            if (f16 >= asFloat(*Pointer<uint32_t>(0x2a1c34)))
                w.dunDrawSpin[2] = (asFloat(w.dunDrawSpin[2]) - asFloat(*Pointer<uint32_t>(0x2a1df4))).bits;
            Float f17 = 0.5f * sinf(asFloat(w.dunDrawSpin[2]));
            Member(FVector, y, uint32_t(n6)) = (asFloat(Member(FVector, y, uint32_t(n6))) + f17).bits;
            int n7 = frame + 0x640;
            uint64_t heights45 = dunCharaHitHeights().heights45;
            *Pointer<Quad>(n7) = *Pointer<Quad>(0x1dc1b40);
            *Pointer<uint64_t>(n7 + 16) = heights45;
            Member(FVector, y, uint32_t(n6)) = (asFloat(Member(FVector, y, uint32_t(n6))) + (asFloat(Pointer<DunMainDrawFrame>(frame + 0)->heights[int8_t(Pointer<CDngStatusData>(w.dunStatus)->chara)]) - 15.0f)).bits;
            CFrame_SetPosition(w.dunBicModel, frame + 0x1f0);
            MGDraw(w.dunBicModel);
            btEventInfo().eventStarted = 0;
        }
        if (!w.btScriptActive && !w.debugStatus.setting28)
        {
            setbilinear(0);
            if (!*Pointer<uint32_t>(0x2a3478) && !w.dunHudFlag2)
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
                sceVu0CopyVector(0x1eb6410, 0x1ea1d30);
                iventPos().y = (asFloat(iventPos().y) + 22.0f).bits;
                if (!w.dunDrawSpinSet[3])
                {
                    w.dunDrawSpin[3] = *Pointer<uint32_t>(0x2a1df8);
                    w.dunDrawSpinSet[3] = 1;
                }
                Float f18 = asFloat(w.dunDrawSpin[3]) + asFloat(*Pointer<uint32_t>(0x2a1df0));
                w.dunDrawSpin[3] = f18.bits;
                if (f18 >= asFloat(*Pointer<uint32_t>(0x2a1c34)))
                    w.dunDrawSpin[3] = (asFloat(w.dunDrawSpin[3]) - asFloat(*Pointer<uint32_t>(0x2a1dfc))).bits;
                Float f19 = 0.5f * sinf(asFloat(w.dunDrawSpin[3]));
                iventPos().y = (asFloat(iventPos().y) + f19).bits;
                int n8 = frame + 0x660;
                uint64_t heights452 = dunCharaHitHeights().heights45;
                *Pointer<Quad>(n8) = *Pointer<Quad>(0x1dc1b40);
                *Pointer<uint64_t>(n8 + 16) = heights452;
                iventPos().y = (asFloat(iventPos().y) + (asFloat(Pointer<DunMainDrawFrame>(frame + 0)->heights2[int8_t(Pointer<CDngStatusData>(w.dunStatus)->chara)]) - 15.0f)).bits;
                CFrame_SetPosition(w.dunBicModel, 0x1eb6410);
            }
            if (bombInfo().aiming)
            {
                CFrame_SetPosition(w.dunBombLockModel, 0x1eb62f0);
                MGDraw(w.dunBombLockModel);
            }
            if (!w.dunHudFlag && !w.dunEventMode)
            {
                MGSetGsZBUF(0);
                CRandomItem_Draw(w.dunRandomItem);
                CStealItem_Draw(0x1ea8300);
            }
            if (!*Pointer<uint32_t>(0x2a3478))
            {
                CTextureManager_ReloadTexture(0x1c75870, 0, 18);
                Pointer<GsAlphaReg> gsAlphaReg(frame + 0x690);
                gsAlphaReg->value = *Pointer<uint64_t>(0x2a23e8);
                Pointer<GsAlphaFields>(frame + 0x690)->blend &= -4;
                Pointer<GsAlphaFields>(frame + 0x690)->blend = (Pointer<GsAlphaFields>(frame + 0x690)->blend & -13) | 8;
                Pointer<GsAlphaFields>(frame + 0x690)->blend &= -49;
                Pointer<GsAlphaFields>(frame + 0x690)->blend = (Pointer<GsAlphaFields>(frame + 0x690)->blend & -193) | 64;
                MGSetGsALPHA(gsAlphaReg);
                Pointer<GsZbufReg> gsZbufReg(frame + 0x698);
                gsZbufReg->value = *Pointer<uint64_t>(0x2a23e0);
                Member(GsZbufFields, mask, frame + 0x69c) = (Member(GsZbufFields, mask, frame + 0x69c) & -2) | 1;
                MGSetGsZBUF(gsZbufReg);
                for (int i5 = 0; turn(i5 < 4); i5++)
                    CWeaponElement_Draw(i5 * 1984 + 0x1e59480);
                CHitMark_Draw(0x1ebdae0);
                for (int i6 = 0; turn(i6 < 16); i6++)
                {
                    int n9 = i6 * 17;
                    CHitMark_Draw(n9 * 96 + 0x1ebe140);
                    int n10 = i6 << 5;
                    CHitPointMark_Draw(n10 + 0x1ec4740);
                    CHitPointMark_Draw(n10 + 0x1ec4940);
                }
                CHealEffect_Draw(0x1ec4b40);
                if (!w.dunHudFlag && !w.dunEventMode)
                {
                    CSHOT_draw(w.dunShots);
                    CHIT_MACHINGUN_EFFECT_Draw(0x1efc000);
                    CSHOT_FIREBAR_Draw(0x1efb2f0);
                }
                CWeaponEffect_Draw(0x1e58f40);
                CRunEffect_Step(0x1eb6310);
                CRunEffect_Draw(0x1eb6310);
                MGSetGsALPHA(0);
                MGSetGsZBUF(0);
            }
            if (w.dunFloorTitle == 1 && !btEventInfo().floorTitleOff)
            {
                w.dunStartLogoTexture = CTextureManager_GetTexture2(0x1c75870, 0x1f06880, -1);
                int n11 = 0;
                int n12 = 0;
                if (int8_t(Pointer<CDngStatusData>(w.dunStatus)->floor) >= 9)
                    n12 = -36;
                CTextureManager_ReloadTexture(0x1c75870, 0, 8);
                if (!w.languageCode)
                {
                    int dunNumber = w.dunNumber;
                    if (uint32_t(dunNumber) < 6)
                    {
                        jumpTable();
                        switch (dunNumber)
                        {
                        case 0:
                            Pointer<IntRect>(frame + 0x250)->x = 0;
                            Member(IntRect, y, frame + 0x254) = 0;
                            Member(IntRect, w, frame + 0x258) = Float(Float::raw(0x72)).bits;
                            Member(IntRect, h, frame + 0x25c) = Float(Float::raw(0x32)).bits;
                            Pointer<IntRect>(frame + 0x240)->x = n12 + 226;
                            Member(IntRect, y, frame + 0x244) = Float(Float::raw(0xaa)).bits;
                            Member(IntRect, w, frame + 0x248) = Float(Float::raw(0x72)).bits;
                            Member(IntRect, h, frame + 0x24c) = Float(Float::raw(0x32)).bits;
                            set2DSprite3(0, w.dunStartLogoTexture, frame + 0x240, frame + 0x250, uint8_t(rogoAlphaA().alpha));
                            Pointer<IntRect>(frame + 0x270)->x = Float(Float::raw(0x72)).bits;
                            Member(IntRect, y, frame + 0x274) = 0;
                            Member(IntRect, w, frame + 0x278) = Float(Float::raw(0x4c)).bits;
                            Member(IntRect, h, frame + 0x27c) = Float(Float::raw(0x32)).bits;
                            Pointer<IntRect>(frame + 0x260)->x = Float(Float::raw(0x17d)).bits;
                            Member(IntRect, y, frame + 0x264) = Float(Float::raw(0xaa)).bits;
                            Member(IntRect, w, frame + 0x268) = Float(Float::raw(0x4c)).bits;
                            Member(IntRect, h, frame + 0x26c) = Float(Float::raw(0x32)).bits;
                            set2DSprite3(0, w.dunStartLogoTexture, frame + 0x260, frame + 0x270, uint8_t(rogoAlphaA().alpha));
                            break;
                        case 1:
                            Pointer<IntRect>(frame + 0x290)->x = 0;
                            Member(IntRect, y, frame + 0x294) = 0;
                            Member(IntRect, w, frame + 0x298) = Float(Float::raw(0xbe)).bits;
                            Member(IntRect, h, frame + 0x29c) = Float(Float::raw(0x32)).bits;
                            Pointer<IntRect>(frame + 0x280)->x = Float(Float::raw(0xbe)).bits;
                            Member(IntRect, y, frame + 0x284) = Float(Float::raw(0xaa)).bits;
                            Member(IntRect, w, frame + 0x288) = Float(Float::raw(0xbe)).bits;
                            Member(IntRect, h, frame + 0x28c) = Float(Float::raw(0x32)).bits;
                            set2DSprite3(0, w.dunStartLogoTexture, frame + 0x280, frame + 0x290, uint8_t(rogoAlphaA().alpha));
                            n11 = 64;
                            break;
                        case 2:
                            Pointer<IntRect>(frame + 0x2b0)->x = 0;
                            Member(IntRect, y, frame + 0x2b4) = 0;
                            Member(IntRect, w, frame + 0x2b8) = Float(Float::raw(0x4c)).bits;
                            Member(IntRect, h, frame + 0x2bc) = Float(Float::raw(0x32)).bits;
                            Pointer<IntRect>(frame + 0x2a0)->x = n12 + 245;
                            Member(IntRect, y, frame + 0x2a4) = Float(Float::raw(0xaa)).bits;
                            Member(IntRect, w, frame + 0x2a8) = Float(Float::raw(0x4c)).bits;
                            Member(IntRect, h, frame + 0x2ac) = Float(Float::raw(0x32)).bits;
                            set2DSprite3(0, w.dunStartLogoTexture, frame + 0x2a0, frame + 0x2b0, uint8_t(rogoAlphaA().alpha));
                            Pointer<IntRect>(frame + 0x2d0)->x = Float(Float::raw(0x4c)).bits;
                            Member(IntRect, y, frame + 0x2d4) = 0;
                            Member(IntRect, w, frame + 0x2d8) = Float(Float::raw(0x4c)).bits;
                            Member(IntRect, h, frame + 0x2dc) = Float(Float::raw(0x32)).bits;
                            Pointer<IntRect>(frame + 0x2c0)->x = Float(Float::raw(0x159)).bits;
                            Member(IntRect, y, frame + 0x2c4) = Float(Float::raw(0xaa)).bits;
                            Member(IntRect, w, frame + 0x2c8) = Float(Float::raw(0x4c)).bits;
                            Member(IntRect, h, frame + 0x2cc) = Float(Float::raw(0x32)).bits;
                            set2DSprite3(0, w.dunStartLogoTexture, frame + 0x2c0, frame + 0x2d0, uint8_t(rogoAlphaA().alpha));
                            n11 = -36;
                            break;
                        case 3:
                            Pointer<IntRect>(frame + 0x2f0)->x = 0;
                            Member(IntRect, y, frame + 0x2f4) = 0;
                            Member(IntRect, w, frame + 0x2f8) = Float(Float::raw(0x98)).bits;
                            Member(IntRect, h, frame + 0x2fc) = Float(Float::raw(0x32)).bits;
                            Pointer<IntRect>(frame + 0x2e0)->x = Float(Float::raw(0xe8)).bits;
                            Member(IntRect, y, frame + 0x2e4) = Float(Float::raw(0xaa)).bits;
                            Member(IntRect, w, frame + 0x2e8) = Float(Float::raw(0x98)).bits;
                            Member(IntRect, h, frame + 0x2ec) = Float(Float::raw(0x32)).bits;
                            set2DSprite3(0, w.dunStartLogoTexture, frame + 0x2e0, frame + 0x2f0, uint8_t(rogoAlphaA().alpha));
                            n11 = 64;
                            break;
                        case 4:
                            Pointer<IntRect>(frame + 0x310)->x = 0;
                            Member(IntRect, y, frame + 0x314) = 0;
                            Member(IntRect, w, frame + 0x318) = Float(Float::raw(0x4c)).bits;
                            Member(IntRect, h, frame + 0x31c) = Float(Float::raw(0x32)).bits;
                            Pointer<IntRect>(frame + 0x300)->x = n12 + 215;
                            Member(IntRect, y, frame + 0x304) = Float(Float::raw(0xaa)).bits;
                            Member(IntRect, w, frame + 0x308) = Float(Float::raw(0x4c)).bits;
                            Member(IntRect, h, frame + 0x30c) = Float(Float::raw(0x32)).bits;
                            set2DSprite3(0, w.dunStartLogoTexture, frame + 0x300, frame + 0x310, uint8_t(rogoAlphaA().alpha));
                            Pointer<IntRect>(frame + 0x330)->x = Float(Float::raw(0x4c)).bits;
                            Member(IntRect, y, frame + 0x334) = 0;
                            Member(IntRect, w, frame + 0x338) = Float(Float::raw(0xbe)).bits;
                            Member(IntRect, h, frame + 0x33c) = Float(Float::raw(0x32)).bits;
                            Pointer<IntRect>(frame + 0x320)->x = Float(Float::raw(0x13b)).bits;
                            Member(IntRect, y, frame + 0x324) = Float(Float::raw(0xaa)).bits;
                            Member(IntRect, w, frame + 0x328) = Float(Float::raw(0xbe)).bits;
                            Member(IntRect, h, frame + 0x32c) = Float(Float::raw(0x32)).bits;
                            set2DSprite3(0, w.dunStartLogoTexture, frame + 0x320, frame + 0x330, uint8_t(rogoAlphaA().alpha));
                            n11 = -64;
                            break;
                        default:
                            Pointer<IntRect>(frame + 0x350)->x = 0;
                            Member(IntRect, y, frame + 0x354) = 0;
                            Member(IntRect, w, frame + 0x358) = Float(Float::raw(0x98)).bits;
                            Member(IntRect, h, frame + 0x35c) = Float(Float::raw(0x32)).bits;
                            Pointer<IntRect>(frame + 0x340)->x = Float(Float::raw(0x135)).bits;
                            Member(IntRect, y, frame + 0x344) = Float(Float::raw(0xaa)).bits;
                            Member(IntRect, w, frame + 0x348) = Float(Float::raw(0x98)).bits;
                            Member(IntRect, h, frame + 0x34c) = Float(Float::raw(0x32)).bits;
                            set2DSprite3(0, w.dunStartLogoTexture, frame + 0x340, frame + 0x350, uint8_t(rogoAlphaA().alpha));
                            n11 = -64;
                            break;
                        }
                    }
                    if (w.btUraDungeon)
                    {
                        Pointer<IntRect>(frame + 0x370)->x = Float(Float::raw(0x13a)).bits;
                        Member(IntRect, y, frame + 0x374) = Float(Float::raw(0x78)).bits;
                        Member(IntRect, w, frame + 0x378) = Float(Float::raw(0x40)).bits;
                        Member(IntRect, h, frame + 0x37c) = Float(Float::raw(0x38)).bits;
                        Pointer<IntRect>(frame + 0x360)->x = Float(Float::raw(0x120)).bits;
                        Member(IntRect, y, frame + 0x364) = Float(Float::raw(0xe6)).bits;
                        Member(IntRect, w, frame + 0x368) = Float(Float::raw(0x40)).bits;
                        Member(IntRect, h, frame + 0x36c) = Float(Float::raw(0x38)).bits;
                        set2DSprite3(0, w.dunStartLogoTexture, frame + 0x360, frame + 0x370, uint8_t(rogoAlphaA().alpha));
                    }
                    else if (int(Pointer<CDngStatusData>(w.dunStatus)->limitZone) >= 0)
                    {
                        Pointer<IntRect>(frame + 0x390)->x = 0;
                        Member(IntRect, y, frame + 0x394) = Float(Float::raw(0x78)).bits;
                        Member(IntRect, w, frame + 0x398) = Float(Float::raw(0xd8)).bits;
                        Member(IntRect, h, frame + 0x39c) = Float(Float::raw(0x30)).bits;
                        Pointer<IntRect>(frame + 0x380)->x = Float(Float::raw(0xd4)).bits;
                        Member(IntRect, y, frame + 0x384) = Float(Float::raw(0xe6)).bits;
                        Member(IntRect, w, frame + 0x388) = Float(Float::raw(0xd8)).bits;
                        Member(IntRect, h, frame + 0x38c) = Float(Float::raw(0x30)).bits;
                        set2DSprite3(0, w.dunStartLogoTexture, frame + 0x380, frame + 0x390, uint8_t(rogoAlphaA().alpha));
                    }
                }
                if (int(w.languageCode) > 0)
                {
                    int dunNumber2 = w.dunNumber;
                    if (uint32_t(dunNumber2) < 7)
                    {
                        jumpTable();
                        switch (dunNumber2)
                        {
                        case 0:
                            Pointer<IntRect>(frame + 0x3b0)->x = 0;
                            Member(IntRect, y, frame + 0x3b4) = 0;
                            Member(IntRect, w, frame + 0x3b8) = Float(Float::raw(0x2d)).bits;
                            Member(IntRect, h, frame + 0x3bc) = Float(Float::raw(0x32)).bits;
                            Pointer<IntRect>(frame + 0x3a0)->x = n12 + 290;
                            Member(IntRect, y, frame + 0x3a4) = Float(Float::raw(0xaa)).bits;
                            Member(IntRect, w, frame + 0x3a8) = Float(Float::raw(0x2d)).bits;
                            Member(IntRect, h, frame + 0x3ac) = Float(Float::raw(0x32)).bits;
                            set2DSprite3(0, w.dunStartLogoTexture, frame + 0x3a0, frame + 0x3b0, uint8_t(rogoAlphaA().alpha));
                            n11 = -20;
                            break;
                        case 1:
                            Pointer<IntRect>(frame + 0x3d0)->x = 0;
                            Member(IntRect, y, frame + 0x3d4) = 0;
                            Member(IntRect, w, frame + 0x3d8) = Float(Float::raw(0xda)).bits;
                            Member(IntRect, h, frame + 0x3dc) = Float(Float::raw(0x32)).bits;
                            Pointer<IntRect>(frame + 0x3c0)->x = Float(Float::raw(0xa0)).bits;
                            Member(IntRect, y, frame + 0x3c4) = Float(Float::raw(0xaa)).bits;
                            Member(IntRect, w, frame + 0x3c8) = Float(Float::raw(0xda)).bits;
                            Member(IntRect, h, frame + 0x3cc) = Float(Float::raw(0x32)).bits;
                            set2DSprite3(0, w.dunStartLogoTexture, frame + 0x3c0, frame + 0x3d0, uint8_t(rogoAlphaA().alpha));
                            n11 = 64;
                            if (int8_t(Pointer<CDngStatusData>(w.dunStatus)->floor) < 9)
                                n11 = 32;
                            break;
                        case 2:
                            Pointer<IntRect>(frame + 0x3f0)->x = 0;
                            Member(IntRect, y, frame + 0x3f4) = 0;
                            Member(IntRect, w, frame + 0x3f8) = Float(Float::raw(0x91)).bits;
                            Member(IntRect, h, frame + 0x3fc) = Float(Float::raw(0x32)).bits;
                            Pointer<IntRect>(frame + 0x3e0)->x = Float(Float::raw(0xc8)).bits;
                            Member(IntRect, y, frame + 0x3e4) = Float(Float::raw(0xaa)).bits;
                            Member(IntRect, w, frame + 0x3e8) = Float(Float::raw(0x91)).bits;
                            Member(IntRect, h, frame + 0x3ec) = Float(Float::raw(0x32)).bits;
                            set2DSprite3(0, w.dunStartLogoTexture, frame + 0x3e0, frame + 0x3f0, uint8_t(rogoAlphaA().alpha));
                            if (int8_t(Pointer<CDngStatusData>(w.dunStatus)->floor) >= 9)
                                n11 = 32;
                            break;
                        case 3:
                            Pointer<IntRect>(frame + 0x410)->x = 0;
                            Member(IntRect, y, frame + 0x414) = 0;
                            Member(IntRect, w, frame + 0x418) = Float(Float::raw(0x8e)).bits;
                            Member(IntRect, h, frame + 0x41c) = Float(Float::raw(0x32)).bits;
                            Pointer<IntRect>(frame + 0x400)->x = n12 + 220;
                            Member(IntRect, y, frame + 0x404) = Float(Float::raw(0xaa)).bits;
                            Member(IntRect, w, frame + 0x408) = Float(Float::raw(0x8e)).bits;
                            Member(IntRect, h, frame + 0x40c) = Float(Float::raw(0x32)).bits;
                            set2DSprite3(0, w.dunStartLogoTexture, frame + 0x400, frame + 0x410, uint8_t(rogoAlphaA().alpha));
                            n11 = 16;
                            break;
                        case 4:
                            Pointer<IntRect>(frame + 0x430)->x = 0;
                            Member(IntRect, y, frame + 0x434) = 0;
                            Member(IntRect, w, frame + 0x438) = Float(Float::raw(0x4b)).bits;
                            Member(IntRect, h, frame + 0x43c) = Float(Float::raw(0x32)).bits;
                            Pointer<IntRect>(frame + 0x420)->x = n12 + 195;
                            Member(IntRect, y, frame + 0x424) = Float(Float::raw(0xaa)).bits;
                            Member(IntRect, w, frame + 0x428) = Float(Float::raw(0x4b)).bits;
                            Member(IntRect, h, frame + 0x42c) = Float(Float::raw(0x32)).bits;
                            set2DSprite3(0, w.dunStartLogoTexture, frame + 0x420, frame + 0x430, uint8_t(rogoAlphaA().alpha));
                            Pointer<IntRect>(frame + 0x450)->x = Float(Float::raw(0x60)).bits;
                            Member(IntRect, y, frame + 0x454) = 0;
                            Member(IntRect, w, frame + 0x458) = Float(Float::raw(0xc0)).bits;
                            Member(IntRect, h, frame + 0x45c) = Float(Float::raw(0x32)).bits;
                            Pointer<IntRect>(frame + 0x440)->x = Float(Float::raw(0x13b)).bits;
                            Member(IntRect, y, frame + 0x444) = Float(Float::raw(0xaa)).bits;
                            Member(IntRect, w, frame + 0x448) = Float(Float::raw(0xc0)).bits;
                            Member(IntRect, h, frame + 0x44c) = Float(Float::raw(0x32)).bits;
                            set2DSprite3(0, w.dunStartLogoTexture, frame + 0x440, frame + 0x450, uint8_t(rogoAlphaA().alpha));
                            n11 = -64;
                            break;
                        case 5:
                            Pointer<IntRect>(frame + 0x470)->x = 0;
                            Member(IntRect, y, frame + 0x474) = 0;
                            Member(IntRect, w, frame + 0x478) = Float(Float::raw(0xe1)).bits;
                            Member(IntRect, h, frame + 0x47c) = Float(Float::raw(0x32)).bits;
                            Pointer<IntRect>(frame + 0x460)->x = Float(Float::raw(0x108)).bits;
                            Member(IntRect, y, frame + 0x464) = Float(Float::raw(0xaa)).bits;
                            Member(IntRect, w, frame + 0x468) = Float(Float::raw(0xe1)).bits;
                            Member(IntRect, h, frame + 0x46c) = Float(Float::raw(0x32)).bits;
                            set2DSprite3(0, w.dunStartLogoTexture, frame + 0x460, frame + 0x470, uint8_t(rogoAlphaA().alpha));
                            n11 = -128;
                            break;
                        default:
                            Pointer<IntRect>(frame + 0x490)->x = 0;
                            Member(IntRect, y, frame + 0x494) = 0;
                            Member(IntRect, w, frame + 0x498) = Float(Float::raw(0x8e)).bits;
                            Member(IntRect, h, frame + 0x49c) = Float(Float::raw(0x32)).bits;
                            Pointer<IntRect>(frame + 0x480)->x = n12 + 220;
                            Member(IntRect, y, frame + 0x484) = Float(Float::raw(0xaa)).bits;
                            Member(IntRect, w, frame + 0x488) = Float(Float::raw(0x8e)).bits;
                            Member(IntRect, h, frame + 0x48c) = Float(Float::raw(0x32)).bits;
                            set2DSprite3(0, w.dunStartLogoTexture, frame + 0x480, frame + 0x490, uint8_t(rogoAlphaA().alpha));
                            n11 = 16;
                            break;
                        }
                    }
                    if (w.btUraDungeon)
                    {
                        Pointer<IntRect>(frame + 0x4b0)->x = Float(Float::raw(0x110)).bits;
                        Member(IntRect, y, frame + 0x4b4) = Float(Float::raw(0x78)).bits;
                        Member(IntRect, w, frame + 0x4b8) = Float(Float::raw(0x60)).bits;
                        Member(IntRect, h, frame + 0x4bc) = Float(Float::raw(0x38)).bits;
                        Pointer<IntRect>(frame + 0x4a0)->x = Float(Float::raw(0x110)).bits;
                        Member(IntRect, y, frame + 0x4a4) = Float(Float::raw(0xe6)).bits;
                        Member(IntRect, w, frame + 0x4a8) = Float(Float::raw(0x60)).bits;
                        Member(IntRect, h, frame + 0x4ac) = Float(Float::raw(0x38)).bits;
                        set2DSprite3(0, w.dunStartLogoTexture, frame + 0x4a0, frame + 0x4b0, uint8_t(rogoAlphaA().alpha));
                    }
                    else if (int(Pointer<CDngStatusData>(w.dunStatus)->limitZone) >= 0)
                    {
                        Pointer<IntRect>(frame + 0x4d0)->x = 0;
                        Member(IntRect, y, frame + 0x4d4) = Float(Float::raw(0x78)).bits;
                        Member(IntRect, w, frame + 0x4d8) = Float(Float::raw(0xf0)).bits;
                        Member(IntRect, h, frame + 0x4dc) = Float(Float::raw(0x30)).bits;
                        Pointer<IntRect>(frame + 0x4c0)->x = Float(Float::raw(0xd4)).bits;
                        Member(IntRect, y, frame + 0x4c4) = Float(Float::raw(0xe6)).bits;
                        Member(IntRect, w, frame + 0x4c8) = Float(Float::raw(0xf0)).bits;
                        Member(IntRect, h, frame + 0x4cc) = Float(Float::raw(0x30)).bits;
                        set2DSprite3(0, w.dunStartLogoTexture, frame + 0x4c0, frame + 0x4d0, uint8_t(rogoAlphaA().alpha));
                    }
                }
                int btGetFloorLevel = int8_t(Pointer<CDngStatusData>(w.dunStatus)->floor) + 1;
                if (w.dunNumber == 5)
                    btGetFloorLevel = BtGetFloorLevel(btGetFloorLevel - 1);
                if (btGetFloorLevel < 10)
                {
                    int n13 = btGetFloorLevel % 10;
                    Pointer<IntRect>(frame + 0x4f0)->x = n13 * 38;
                    Member(IntRect, y, frame + 0x4f4) = Float(Float::raw(0x32)).bits;
                    Member(IntRect, w, frame + 0x4f8) = Float(Float::raw(0x26)).bits;
                    Member(IntRect, h, frame + 0x4fc) = Float(Float::raw(0x32)).bits;
                    Pointer<IntRect>(frame + 0x4e0)->x = n11 + 346;
                    Member(IntRect, y, frame + 0x4e4) = Float(Float::raw(0xaa)).bits;
                    Member(IntRect, w, frame + 0x4e8) = Float(Float::raw(0x26)).bits;
                    Member(IntRect, h, frame + 0x4ec) = Float(Float::raw(0x32)).bits;
                    set2DSprite3(0, w.dunStartLogoTexture, frame + 0x4e0, frame + 0x4f0, uint8_t(rogoAlphaA().alpha));
                }
                if (btGetFloorLevel >= 10 && btGetFloorLevel < 100)
                {
                    int n14 = btGetFloorLevel / 10;
                    Pointer<IntRect>(frame + 0x510)->x = n14 * 38;
                    Member(IntRect, y, frame + 0x514) = Float(Float::raw(0x32)).bits;
                    Member(IntRect, w, frame + 0x518) = Float(Float::raw(0x26)).bits;
                    Member(IntRect, h, frame + 0x51c) = Float(Float::raw(0x32)).bits;
                    Pointer<IntRect>(frame + 0x500)->x = n11 + 310;
                    Member(IntRect, y, frame + 0x504) = Float(Float::raw(0xaa)).bits;
                    Member(IntRect, w, frame + 0x508) = Float(Float::raw(0x26)).bits;
                    Member(IntRect, h, frame + 0x50c) = Float(Float::raw(0x32)).bits;
                    set2DSprite3(0, w.dunStartLogoTexture, frame + 0x500, frame + 0x510, uint8_t(rogoAlphaA().alpha));
                    int n15 = btGetFloorLevel % 10;
                    Pointer<IntRect>(frame + 0x530)->x = n15 * 38;
                    Member(IntRect, y, frame + 0x534) = Float(Float::raw(0x32)).bits;
                    Member(IntRect, w, frame + 0x538) = Float(Float::raw(0x26)).bits;
                    Member(IntRect, h, frame + 0x53c) = Float(Float::raw(0x32)).bits;
                    Pointer<IntRect>(frame + 0x520)->x = n11 + 346;
                    Member(IntRect, y, frame + 0x524) = Float(Float::raw(0xaa)).bits;
                    Member(IntRect, w, frame + 0x528) = Float(Float::raw(0x26)).bits;
                    Member(IntRect, h, frame + 0x52c) = Float(Float::raw(0x32)).bits;
                    set2DSprite3(0, w.dunStartLogoTexture, frame + 0x520, frame + 0x530, uint8_t(rogoAlphaA().alpha));
                }
                if (btGetFloorLevel >= 100)
                {
                    int n16 = btGetFloorLevel / 100;
                    int n17 = n16 * 5;
                    int n18 = btGetFloorLevel - n17 * 20;
                    Pointer<IntRect>(frame + 0x550)->x = n16 * 38;
                    Member(IntRect, y, frame + 0x554) = Float(Float::raw(0x32)).bits;
                    Member(IntRect, w, frame + 0x558) = Float(Float::raw(0x26)).bits;
                    Member(IntRect, h, frame + 0x55c) = Float(Float::raw(0x32)).bits;
                    Pointer<IntRect>(frame + 0x540)->x = n11 + 274;
                    Member(IntRect, y, frame + 0x544) = Float(Float::raw(0xaa)).bits;
                    Member(IntRect, w, frame + 0x548) = Float(Float::raw(0x26)).bits;
                    Member(IntRect, h, frame + 0x54c) = Float(Float::raw(0x32)).bits;
                    set2DSprite3(0, w.dunStartLogoTexture, frame + 0x540, frame + 0x550, uint8_t(rogoAlphaA().alpha));
                    int n19 = n18 / 10;
                    Pointer<IntRect>(frame + 0x570)->x = n19 * 38;
                    Member(IntRect, y, frame + 0x574) = Float(Float::raw(0x32)).bits;
                    Member(IntRect, w, frame + 0x578) = Float(Float::raw(0x26)).bits;
                    Member(IntRect, h, frame + 0x57c) = Float(Float::raw(0x32)).bits;
                    Pointer<IntRect>(frame + 0x560)->x = n11 + 310;
                    Member(IntRect, y, frame + 0x564) = Float(Float::raw(0xaa)).bits;
                    Member(IntRect, w, frame + 0x568) = Float(Float::raw(0x26)).bits;
                    Member(IntRect, h, frame + 0x56c) = Float(Float::raw(0x32)).bits;
                    set2DSprite3(0, w.dunStartLogoTexture, frame + 0x560, frame + 0x570, uint8_t(rogoAlphaA().alpha));
                    int n20 = n18 % 10;
                    Pointer<IntRect>(frame + 0x590)->x = n20 * 38;
                    Member(IntRect, y, frame + 0x594) = Float(Float::raw(0x32)).bits;
                    Member(IntRect, w, frame + 0x598) = Float(Float::raw(0x26)).bits;
                    Member(IntRect, h, frame + 0x59c) = Float(Float::raw(0x32)).bits;
                    Pointer<IntRect>(frame + 0x580)->x = n11 + 346;
                    Member(IntRect, y, frame + 0x584) = Float(Float::raw(0xaa)).bits;
                    Member(IntRect, w, frame + 0x588) = Float(Float::raw(0x26)).bits;
                    Member(IntRect, h, frame + 0x58c) = Float(Float::raw(0x32)).bits;
                    set2DSprite3(0, w.dunStartLogoTexture, frame + 0x580, frame + 0x590, uint8_t(rogoAlphaA().alpha));
                }
            }
            CTextureManager_ReloadTexture(0x1c75870, 0, 2);
            int n21 = w.dunFloorTitleStep + 96;
            if (fptosi(asFloat(btActStatus().gauge)) >= 100)
            {
                if (!btActStatus().gaugeFullBlink)
                {
                    Pointer<IntRect>(frame + 0x5b0)->x = 0;
                    Member(IntRect, y, frame + 0x5b4) = 0;
                    Member(IntRect, w, frame + 0x5b8) = Float(Float::raw(0x80)).bits;
                    Member(IntRect, h, frame + 0x5bc) = Float(Float::raw(0x1c)).bits;
                    Pointer<IntRect>(frame + 0x5a0)->x = Float(Float::raw(0x28)).bits;
                    Member(IntRect, y, frame + 0x5a4) = Float(Float::raw(0x18c)).bits;
                    Member(IntRect, w, frame + 0x5a8) = Float(Float::raw(0x80)).bits;
                    Member(IntRect, h, frame + 0x5ac) = Float(Float::raw(0x1c)).bits;
                    set2DSprite3.from(0x1db019c)(0, w.dunWepReadyTexture, frame + 0x5a0, frame + 0x5b0, n21 & 255);
                }
                else
                {
                    Pointer<IntRect>(frame + 0x5d0)->x = 0;
                    Member(IntRect, y, frame + 0x5d4) = Float(Float::raw(0x1c)).bits;
                    Member(IntRect, w, frame + 0x5d8) = Float(Float::raw(0x80)).bits;
                    Member(IntRect, h, frame + 0x5dc) = Float(Float::raw(0x1c)).bits;
                    Pointer<IntRect>(frame + 0x5c0)->x = Float(Float::raw(0x28)).bits;
                    Member(IntRect, y, frame + 0x5c4) = Float(Float::raw(0x18c)).bits;
                    Member(IntRect, w, frame + 0x5c8) = Float(Float::raw(0x80)).bits;
                    Member(IntRect, h, frame + 0x5cc) = Float(Float::raw(0x1c)).bits;
                    set2DSprite3.from(0x1db01f0)(0, w.dunWepReadyTexture, frame + 0x5c0, frame + 0x5d0, n21 & 255);
                }
            }
            Float gauge = asFloat(btActStatus().gauge);
            if (fptosi(gauge) < 100)
            {
                int fptosi2 = fptosi(gauge);
                Pointer<IntRect>(frame + 0x5f0)->x = 0;
                Member(IntRect, y, frame + 0x5f4) = Float(Float::raw(0x54)).bits;
                Member(IntRect, w, frame + 0x5f8) = Float(Float::raw(0x80)).bits;
                Member(IntRect, h, frame + 0x5fc) = Float(Float::raw(0x1c)).bits;
                Pointer<IntRect>(frame + 0x5e0)->x = Float(Float::raw(0x28)).bits;
                Member(IntRect, y, frame + 0x5e4) = Float(Float::raw(0x18c)).bits;
                Member(IntRect, w, frame + 0x5e8) = Float(Float::raw(0x80)).bits;
                Member(IntRect, h, frame + 0x5ec) = Float(Float::raw(0x1c)).bits;
                set2DSprite3.from(0x1db0270)(0, w.dunWepReadyTexture, frame + 0x5e0, frame + 0x5f0, n21 & 255);
                Pointer<IntRect>(frame + 0x610)->x = Float(Float::raw(0x1a)).bits;
                Member(IntRect, y, frame + 0x614) = Float(Float::raw(0x38)).bits;
                Member(IntRect, w, frame + 0x618) = fptosi2;
                Member(IntRect, h, frame + 0x61c) = Float(Float::raw(0x1c)).bits;
                Pointer<IntRect>(frame + 0x600)->x = Float(Float::raw(0x42)).bits;
                Member(IntRect, y, frame + 0x604) = Float(Float::raw(0x18c)).bits;
                Member(IntRect, w, frame + 0x608) = fptosi2;
                Member(IntRect, h, frame + 0x60c) = Float(Float::raw(0x1c)).bits;
                set2DSprite3.from(0x1db02c0)(0, w.dunWepReadyTexture, frame + 0x600, frame + 0x610, n21 & 255);
            }
            if (w.dunMiniMapStatus && Pointer<DngMap>(w.nowDngMap)->mapNumber == 1)
            {
                CTextureManager_ReloadTexture(0x1c75870, 0, 31);
                sceVu0CopyVector(frame + 0x200, w.dunMainChara + 544);
                CFrame_GetRotation(w.dunMainChara, frame + 0x210);
                CDungeonMap_DrawMiniMap(w.nowDngMap, frame + 0x200, asFloat(*Pointer<uint32_t>(frame + 0x214)));
                CMonstorUnit_DrawMapSymbol.from(0x1db0348)(w.nowMonstorUnit, frame + 0x200);
                CRandomItem_MapSymbolDraw(w.dunRandomItem);
            }
            topStatusInfo(w.dunFloorTitleStep, w.dunItemSlot, int8_t(Pointer<CDngStatusData>(w.dunStatus)->floor));
            BtStatusErrDraw(w.dunFloorTitleStep);
            for (int i7 = 0; turn(i7 < 32); i7++)
                CHitValue_Draw(i7 * 96 + 0x1ec7940);
            if (w.dunPlayStarted)
            {
                CTextureManager_ReloadTexture(0x1c75870, 0, 7);
                Pointer<IntRect>(frame + 0x620)->x = Float(Float::raw(0x100)).bits;
                Member(IntRect, y, frame + 0x624) = Float(Float::raw(0xcc)).bits;
                Member(IntRect, w, frame + 0x628) = Float(Float::raw(0x80)).bits;
                Member(IntRect, h, frame + 0x62c) = Float(Float::raw(0x28)).bits;
                set2DSprite2(0, CTextureManager_GetTexture2(0x1c75870, 0x1dc2ea0, -1), frame + 0x620, 0, 0);
            }
            setbilinear(1);
        }
        if (!w.dunMoveReset)
            MonsterNameDraw();
        SetMonsterNameDrawFlag(0);
        if (edEventInfo().screenFilter)
        {
            sceVu0CopyVector(frame + 0x220, 0x1d3d4e0);
            Pointer<IntRect>(frame + 0x630)->x = 0;
            Member(IntRect, y, frame + 0x634) = 0;
            Member(IntRect, w, frame + 0x638) = Float(Float::raw(0x2800)).bits;
            Member(IntRect, h, frame + 0x63c) = Float(Float::raw(0xe00)).bits;
            int n22 = fptosi(asFloat(Pointer<FVector>(frame + 0x220)->x)) & 255;
            int n23 = fptosi(asFloat(Member(FVector, y, frame + 0x224))) & 255;
            int n24 = fptosi(asFloat(Member(FVector, z, frame + 0x228))) & 255;
            MGFillBox(frame + 0x630, n22, n23, n24, fptosi(asFloat(Member(FVector, w, frame + 0x22c))) & 255);
        }
        if (w.dunEventMode)
        {
            EdEventSpriteDraw();
            EBDraw();
            CTextureManager_ReloadTexture(0x1c75870, 0, 26);
            ClsMes_DrawMesWin(0x1ebab60);
            ClsMes_DrawMesWin(0x1ebc320);
        }
        for (int i8 = 0; turn(i8 <= 0); i8++)
        {
            int n25 = (i8 << 2) + 0x1d3d42c;
            if (Element(EdEventInfo, itemFrames, uint32_t(n25)))
            {
                CTextureManager_ReloadTexture(0x1c75870, 0, i8 + 40);
                MGDraw(Element(EdEventInfo, itemFrames, uint32_t(n25)));
            }
        }
        setbilinear(0);
        CTextureManager_ReloadTexture(0x1c75870, 0, 26);
        SystemMesStep();
        SystemMesDraw();
        int pending;
        if (int(dngMessMan().holdFrames) > 0)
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
                    w.mesWinRemake = ClsMes_MakeMesWin(0x1eb93a0, messageId);
                if (messageId != -1)
                {
                    dngMesStb().anchorMode = 8;
                    ClsMes_AutoSet(0x1eb93a0, frame + 0x230);
                    ClsMes_DrawMesWin(0x1eb93a0);
                }
            }
            else
            {
                int messageId2 = dngMessMan().messageId;
                dngMes1().textVars[0] = dngMessMan().itemName1;
                dngMes1().textVars[1] = dngMessMan().itemName2;
                dngMes1().numbers[0] = dngMessMan().itemValue1;
                dngMes1().numbers[1] = dngMessMan().itemValue2;
                dngMes1().numberSigned = 1;
                dngMes1().numberZero = 0;
                if (messageId2 != w.dunLockTarget)
                {
                    w.dunLockTarget = messageId2;
                    w.mesWinRemake = 1;
                }
                if (w.mesWinRemake)
                    w.mesWinRemake = ClsMes_MakeMesWin(0x1eb6420, messageId2);
                if (messageId2 != -1)
                {
                    dngMes1().x = 310;
                    dngMes1().y = 340;
                    dngMes1().anchorMode = 9;
                    ClsMes_DrawMesWin(0x1eb6420);
                }
            }
        }
        if (w.dunEventMode)
        {
            if (w.debugStatus.setting10)
            {
                CTextureManager_ReloadTexture(0x1c75870, 0, 12);
                EdDDrawFont();
            }
        }
        else
        {
            CTextureManager_ReloadTexture(0x1c75870, 0, 12);
            DebugInfomationDraw();
        }
        CDispCtrl_FadeIn(0x1dc4bd0, 0);
        CDispCtrl_FadeOut(0x1dc4bd0, 0);
        EdFadeInOut();
        if (!w.dunMenuOpen)
            return;
        CTextureManager_ReloadTexture(0x1c75870, 0, 23);
        MGMoveFrameBuffImage(CTextureManager_GetTexture2(0x1c75870, 0x1dc2ea8, -1) + 40, 0, 0, 0);
    }

    // int LoadStartLogo(int n): the floor's start logo n (of 7): its file's name from the first table (0x1DC2900)
    // through NameExchg, read into the temporary texture buffer (LoadTempTexture into 0x1F066C0, 8), the buffer's
    // size in qwords taken from the allocator at 0x1F066C0, the texture by its name from the second table (0x1DC2920:
    // dunStartLogoTexture, MainDraw draws it) and the name kept at 0x1F06880. The size in qwords.
    DC_OVERLAY_FUNCTION(dun, 0x1dc1180, "LoadStartLogo__Fi", void, LoadStartLogo, (int n))
    {
        Frame<0x90> frame;
        int n2 = frame + 0x30;
        uint64_t files45 = startLogoFiles().files45;
        Float file6 = asFloat(startLogoFiles().file6);
        *Pointer<Quad>(n2) = *Pointer<Quad>(0x1dc2900);
        *Pointer<uint64_t>(n2 + 16) = files45;
        Member(LoadStartLogoFrame, files[6], uint32_t(n2 + 24)) = file6.bits;
        int n3 = frame + 0x50;
        uint64_t textures45 = startLogoTextures().textures45;
        Float texture6 = asFloat(startLogoTextures().texture6);
        *Pointer<Quad>(n3) = *Pointer<Quad>(0x1dc2920);
        *Pointer<uint64_t>(n3 + 16) = textures45;
        Member(LoadStartLogoFrame, textures[6], uint32_t(n3 + 24)) = texture6.bits;
        int n4 = n << 2;
        Member(LoadStartLogoFrame, loadList[0], frame + 0x70) = NameExchg(Pointer<LoadStartLogoFrame>(n4 + (frame + 0))->files[0], 0);
        Member(LoadStartLogoFrame, loadList[1], frame + 0x74) = 0;
        btStartLogoBuffer().used = 0;
        CDataAlloc2_1_Alloc(0x1f066c0, (((LoadTempTexture(frame + 0x70, 8, btStartLogoBuffer().base) >> 6) + 1) << 6) >> 4);
        int textures = Pointer<LoadStartLogoFrame>(n4 + (frame + 0))->textures[0];
        world().dunStartLogoTexture = CTextureManager_GetTexture2(0x1c75870, textures, -1);
        strcpy(0x1f06880, textures);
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
        World &w = world();
        CFrameAttr_construct(frame + 0x40);
        Member(FrameAttributes, renderByte, frame + 0x4c) = 1;
        Member(FrameAttributes, attrFloat, frame + 0x44) = Float(100.0f).bits;
        Member(FrameAttributes, scissor, frame + 0x48) = 0;
        Member(FrameAttributes, renderBit, frame + 0x4b) = 0;
        Pointer<CDngStatusData>(w.dunStatus)->chara = 0;
        Pointer<CDngStatusData> dunStatus(w.dunStatus);
        int weaponSlots = int8_t(dunStatus->weaponSlots[0]);
        BtGetWeaponNamePath3(frame + 0xe0, frame + 0x120, int16_t(Pointer<WeaponHave>(weaponSlots * 248 + dunStatus.address + 17676)->weaponId));
        Pointer<CDngStatusData> dunStatus2(w.dunStatus);
        int weaponSlots2 = int8_t(dunStatus2->weaponSlots[0]);
        printf(int(0x1dc31b8), int(int16_t(Pointer<WeaponHave>(weaponSlots2 * 248 + dunStatus2.address + 17676)->weaponId)), int(frame + 0xe0));
        strcpy(frame + 0xa0, 0x1dc31d0);
        strcat(frame + 0xa0, frame + 0xe0);
        LoadFile(0x1dc31e0, w.readBuffer, frame + 0x1a0);
        int n = w.readBuffer + ((uint32_t(((int(Pointer<FileSize>(frame + 0x1a0)->size) >> 6) + 1) << 6) >> 2) << 2);
        LoadFile(0x1dc3200, n, frame + 0x1a4);
        int n2 = n + ((uint32_t(((int(Pointer<FileSize>(frame + 0x1a4)->size) >> 6) + 1) << 6) >> 2) << 2);
        LoadFile(0x1dc3220, n2, frame + 0x1a8);
        int n3 = n2 + ((uint32_t(((int(Pointer<FileSize>(frame + 0x1a8)->size) >> 6) + 1) << 6) >> 2) << 2);
        LoadFile(frame + 0xa0, n3, frame + 0x1ac);
        wait_now_loading_vsync();
        LoadChara2(int8_t(Pointer<CDngStatusData>(w.dunStatus)->chara), 1, w.readBuffer, n, n2, n3);
        CFrame_SetPosition2(w.dunMainChara, 200.0f, 0.0f, 150.0f);
        int main_EffectPtr = Get_Main_EffectPtr(int8_t(Pointer<CDngStatusData>(w.dunStatus)->chara), 0);
        LoadFile(0x1dc3240, w.readBuffer, 0);
        wait_now_loading_vsync();
        MainChara_Effect(main_EffectPtr, w.readBuffer, 0);
        if (SndVoiceLoad(0))
            printf(int(0x1dc3268));
        else
            printf(int(0x1dc3278));
        LoadFile(0x1dc3290, w.readBuffer, 0);
        wait_now_loading_vsync();
        w.dunLockOnFrame = LoadMDSFilePack(w.readBuffer, 0x1dc32b0, 0x1f06640);
        w.dunBombLockModel = LoadMDSFilePack(w.readBuffer, 0x1dc32d0, 0x1f06640);
        w.dunBicModel = LoadMDSFilePack(w.readBuffer, 0x1dc32f0, 0x1f06640);
        Float f = asFloat(*Pointer<uint32_t>(0x2a18c4));
        CFrame_SetScale2(w.dunBicModel, f, f, f);
        int loadMDSFilePack = LoadMDSFilePack(w.readBuffer, 0x1dc3300, 0x1f06640);
        Pointer<DngMap>(w.nowDngMap)->atlaBallModel = loadMDSFilePack;
        int loadCollisionFilePack = LoadCollisionFilePack(w.readBuffer, 0x1dc30c0, 0x1f06640);
        Pointer<DngMap>(w.nowDngMap)->atlaBallCollision = loadCollisionFilePack;
        CFrame_SetAttr(Pointer<DngMap>(w.nowDngMap)->atlaBallModel, frame + 0x40, 1, 0);
        CCharacter_LoadPackData23(0x1eb3ad0, GetPackFile2(w.readBuffer, 0x1dc3310, 0), 0x1dc3320, 0x1f06640, 11, 0x1f06640, 0);
        CMotionModel_LoadPack(0x1eb5ef0, w.readBuffer, 0x1dc3330, 0x1f06640, 0x2ab020, 0x1dc2520, 0);
        CMotionModel_LoadPack(0x1eb6030, w.readBuffer, 0x1dc3338, 0x1f06640, 0x2ab020, 0x1dc2540, 0);
        CCharacter_LoadPackData23(0x1eb0020, GetPackFile2(w.readBuffer, 0x1dc3340, 0), 0x1dc3320, 0x1f06640, 6, 0x1f06640, 0);
        int packFile2 = GetPackFile2(w.readBuffer, 0x1dc3350, 0);
        CCharacter_InitializeTexAnime(0x1eb11d0, 0x1eb2380, 16);
        CCharacter_LoadPackData23(0x1eb11d0, packFile2, 0x1dc3320, 0x1f06640, 71, 0x1f06640, 0);
        CFrame_SetAttr(trapCircle().rootFrame, frame + 0x40, 1, 64);
        sprintf(int(frame + 0x160), int(0x1dc3360), int(w.dunNumber + 1));
        w.dunKaraModel = LoadMDSFile2(GetPackFile2(w.readBuffer, frame + 0x160, 0), 0x1f06640, 0, 0, 0);
        masekiModelBuffer().used = 0;
        LoadFile(0x1dc3370, w.readBuffer, 0);
        wait_now_loading_vsync();
        CSHOT_EFFECT_Entry2(0x1e5b380, 0x1dc2230, w.readBuffer, 6, 0x1f06690, 3);
        memcpy(0x1e654e0, 0x1e5b380, 41312);
        CSHOT_EFFECT_ReEntry(0x1e654e0, 0x1dc22a0, 0x1f06690);
        memcpy(0x1e6f640, 0x1e5b380, 41312);
        CSHOT_EFFECT_ReEntry(0x1e6f640, 0x1dc2310, 0x1f06690);
        memcpy(0x1e797a0, 0x1e5b380, 41312);
        CSHOT_EFFECT_ReEntry(0x1e797a0, 0x1dc2380, 0x1f06690);
        memcpy(0x1e83900, 0x1e5b380, 41312);
        CSHOT_EFFECT_ReEntry(0x1e83900, 0x1dc23f0, 0x1f06690);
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
        World &w = world();
        MGGetPLight(frame + 0x30, frame + 0x70);
        sceVu0CopyMatrix(frame + 0xb0, frame + 0x30);
        Float f = asFloat(*Pointer<uint32_t>(0x2a1d0c));
        Pointer<FMatrix>(frame + 0x30)->m00 = (asFloat(Pointer<FMatrix>(frame + 0x30)->m00) * f).bits;
        Member(FMatrix, m20, frame + 0x50) = (asFloat(Member(FMatrix, m20, frame + 0x50)) * f).bits;
        MGSetPLight(frame + 0x30, frame + 0x70);
        CTextureManager_ReloadTexture(0x1c75870, 0, 15);
        Pointer<CTexture> texture2(CTextureManager_GetTexture2(0x1c75870, 0x1dc2e38, -1));
        MGBeginDrawShadow(int(texture2->tex0));
        if (btActStatus().shadowOn && edEventInfo().npcDrawShadow && edEventInfo().npcDraw && btActStatus().charaOn)
            CCharacter_DrawShadow(0x1ea1d20);
        if (!w.dunHudFlag2 && !w.dunEventMode)
            CMonstorUnit_DrawShadowMonstor(w.nowMonstorUnit);
        if (w.dunEventMode)
        {
            for (int i = 0; turn(i < 6); i++)
            {
                int n = i << 2;
                if (Element(EdEventInfo, npcDrawShadowOf, uint32_t(n + 0x1d3d2c4)) && Element(EdEventInfo, npcDrawOf, uint32_t(n + 0x1d3d284)))
                {
                    int n2 = i * 33;
                    CNPCharacter_DrawShadow(n2 * 160 + 0x1ea8460);
                }
            }
        }
        MGEndDrawShadow(64);
        sceVu0CopyMatrix(frame + 0x30, frame + 0xb0);
        MGSetPLight(frame + 0x30, frame + 0x70);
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
                if (EventItemSelectLoop(0x2a3558))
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
                    Pointer<CDngStatusData>(w.dunStatus)->lastFloor = 255;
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
            Pointer<CDngStatusData> dunStatus(w.dunStatus);
            for (int i = 0; turn(i < 6); i++)
            {
                Pointer<CDngStatusData> dngStatusData((i << 1) + dunStatus.address);
                dngStatusData->hp[0] = dngStatusData->hpMax[0];
                dunStatus->statusErrors[i] = 0;
                dngStatusData->statusTimers[0] = 0;
            }
            dunStatus->limitZone = -1;
        }
        Pointer<CDngStatusData>(w.dunStatus)->chara = 0;
        Pointer<CDngStatusData>(w.dunStatus)->lastFloor = 255;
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
        btActStatus().lungeSpeed = 0;
        btActStatus().lungeDecay = 0;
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
        w.nowDngMap = 0x1dc4be0;
        w.dunEventMan = 0x1df36b0;
        CDngStatusData_LostGateKey(w.dunStatus);
        int dunEventMan = w.dunEventMan;
        for (int i = 0; turn(i < 96); i++)
        {
            int n = dunEventMan + (i << 6);
            Pointer<CDungeonEventData>(n + 4096)->event = 0;
            Member(CDungeonEventData, active, uint32_t(n + 4148)) = 0;
            Member(CDungeonEventData, used, uint32_t(n + 4152)) = 0;
            Member(CDungeonEventData, word30, uint32_t(n + 4144)) = 0;
            Member(CDungeonEventData, word3C, uint32_t(n + 4156)) = -1;
        }
        Pointer<DngMap> nowDngMap(w.nowDngMap);
        for (int i2 = 0; turn(i2 < 48); i2++)
        {
            int n2 = i2 * 80 + nowDngMap.address;
            Member(DngEvent, kind, uint32_t(n2 + 36184)) = -1;
            Member(DngEvent, word2C, uint32_t(n2 + 36220)) = 0;
        }
        for (int i3 = 0; turn(i3 < 24); i3++)
        {
            int n3 = (i3 << 6) + nowDngMap.address;
            Pointer<DngTreasureBox>(n3 + 46688)->used = 0;
            Member(DngTreasureBox, angle, uint32_t(n3 + 46732)) = 0;
            Member(DngTreasureBox, itemTrap, uint32_t(n3 + 46736)) = 0;
        }
        nowDngMap->treasureBoxCount = 0;
        for (int i4 = 0; turn(i4 < 8); i4++)
            Member(DngAtlaBall, active, uint32_t((i4 << 5) + nowDngMap.address + 48276)) = 0;
        nowDngMap->atlaBallCount = 0;
        for (int i5 = 0; turn(i5 < 4); i5++)
            Member(DngRoomLink, boxSet, uint32_t(i5 * 24 + nowDngMap.address + 48540)) = 0;
        int dunFreeMapTexture = w.dunFreeMapTexture;
        for (int i6 = 0; turn(i6 < 32); i6++)
        {
            int n4 = i6 << 2;
            Element(CRandomItem, kinds, uint32_t(n4 + 0x1ea7950)) = -1;
            Element(CRandomItem, pendingItems, uint32_t(n4 + 0x1ea7b54)) = -1;
            Element(CRandomItem, getErrors, uint32_t(n4 + 0x1ea7bd4)) = 0;
        }
        mainRandomItem().freeMapTexture = dunFreeMapTexture;
        for (int i7 = 0; turn(i7 < 32); i7++)
        {
            int n5 = i7 << 2;
            Element(CRandomItem, kinds, uint32_t(n5 + 0x1ea7f70)) = -1;
            Element(CRandomItem, pendingItems, uint32_t(n5 + 0x1ea8174)) = -1;
            Element(CRandomItem, getErrors, uint32_t(n5 + 0x1ea81f4)) = 0;
        }
        subRandomItem().freeMapTexture = dunFreeMapTexture;
        w.dunRandomItem = 0x1ea76c0;
        CDungeonMap_buildRandomMap(w.nowDngMap, 6, 1);
        Pointer<DngMap> nowDngMap2(w.nowDngMap);
        CDungeonMap_buildEventData(nowDngMap2, int8_t(Pointer<CDngStatusData>(w.dunStatus)->floor), nowDngMap2->mapNumber, 1);
        CDungeonMap_FlushCheckMask.from(0x1db8a1c)(w.nowDngMap);
        Pointer<DngMap> nowDngMap3(w.nowDngMap);
        CDungeonMap_DrawMapCalc(nowDngMap3, nowDngMap3->mapNumber);
        Pointer<DngMap> nowDngMap4(w.nowDngMap);
        CDungeonEventMan_SetupEvent(w.dunEventMan, nowDngMap4, nowDngMap4->mapNumber);
        w.nowDngMap = 0x1dd56f0;
        w.dunEventMan = 0x1df5eb0;
        uraDungeonMap().word00 = mainDungeonMap().word00;
        uraDungeonMap().word04 = mainDungeonMap().word04;
        int i8 = 0x1dc4be8;
        int i9 = 0x1dd56f8;
        int i10 = 8;
        do
        {
            int n6 = *Pointer<uint32_t>(i8);
            int n7 = *Pointer<uint32_t>(i8 + 4);
            i8 += 8;
            i10--;
            *Pointer<uint32_t>(i9) = n6;
            *Pointer<uint32_t>(i9 + 4) = n7;
            i9 += 8;
        } while (turn(i10 > 0));
        int i11 = 0x1dc4c30;
        int i12 = 0x1dd5740;
        int i13 = 4;
        do
        {
            Quad quad = *Pointer<Quad>(i11);
            i11 += 16;
            i13--;
            *Pointer<Quad>(i12) = quad;
            i12 += 16;
        } while (turn(i13 > 0));
        CWater_assign(0x1dd5780, 0x1dc4c70);
        uraDungeonMap().viewLevel = mainDungeonMap().viewLevel;
        uraDungeonMap().bgModelCount = mainDungeonMap().bgModelCount;
        uraDungeonMap().dummyModelCount = mainDungeonMap().dummyModelCount;
        int i14 = 0x1dc4fa0;
        int i15 = 0x1dd5ab0;
        int i16 = 16;
        do
        {
            int n8 = *Pointer<uint32_t>(i14);
            int n9 = *Pointer<uint32_t>(i14 + 4);
            i14 += 8;
            i16--;
            *Pointer<uint32_t>(i15) = n8;
            *Pointer<uint32_t>(i15 + 4) = n9;
            i15 += 8;
        } while (turn(i16 > 0));
        int i17 = 0x1dc5020;
        int i18 = 0x1dd5b30;
        int i19 = 4;
        do
        {
            int n10 = *Pointer<uint32_t>(i17);
            int n11 = *Pointer<uint32_t>(i17 + 4);
            i17 += 8;
            i19--;
            *Pointer<uint32_t>(i18) = n10;
            *Pointer<uint32_t>(i18 + 4) = n11;
            i18 += 8;
        } while (turn(i19 > 0));
        uraDungeonMap().dummyCount = mainDungeonMap().dummyCount;
        uraDungeonMap().gateKeyNo = mainDungeonMap().gateKeyNo;
        uraDungeonMap().randomSeed = mainDungeonMap().randomSeed;
        Float dummyModels = asFloat(Member(DngMap, dummyModels[1], 0x1dc5050));
        Float dummyModels2 = asFloat(Member(DngMap, dummyModels[2], 0x1dc5054));
        uraDungeonMap().dummyModels[0] = Member(DngMap, dummyModels[0], 0x1dc504c);
        uraDungeonMap().dummyModels[1] = dummyModels.bits;
        uraDungeonMap().dummyModels[2] = dummyModels2.bits;
        int i20 = 0x1dc5058;
        int i21 = 0x1dd5b68;
        int i22 = 3;
        do
        {
            int n12 = *Pointer<uint32_t>(i20);
            int n13 = *Pointer<uint32_t>(i20 + 4);
            i20 += 8;
            i22--;
            *Pointer<uint32_t>(i21) = n12;
            *Pointer<uint32_t>(i21 + 4) = n13;
            i21 += 8;
        } while (turn(i22 > 0));
        int i23 = 0x1dc5070;
        int i24 = 0x1dd5b80;
        int i25 = 4176;
        do
        {
            int n14 = *Pointer<uint32_t>(i23);
            int n15 = *Pointer<uint32_t>(i23 + 4);
            i23 += 8;
            i25--;
            *Pointer<uint32_t>(i24) = n14;
            *Pointer<uint32_t>(i24 + 4) = n15;
            i24 += 8;
        } while (turn(i25 > 0));
        int i26 = 0x1dcd2f0;
        int i27 = 0x1ddde00;
        int i28 = 200;
        do
        {
            int n16 = *Pointer<uint32_t>(i26);
            int n17 = *Pointer<uint32_t>(i26 + 4);
            i26 += 8;
            i28--;
            *Pointer<uint32_t>(i27) = n16;
            *Pointer<uint32_t>(i27 + 4) = n17;
            i27 += 8;
        } while (turn(i28 > 0));
        int i29 = 0x1dcd930;
        int i30 = 0x1dde440;
        int i31 = 480;
        do
        {
            int n18 = *Pointer<uint32_t>(i29);
            int n19 = *Pointer<uint32_t>(i29 + 4);
            i29 += 8;
            i31--;
            *Pointer<uint32_t>(i30) = n18;
            *Pointer<uint32_t>(i30 + 4) = n19;
            i30 += 8;
        } while (turn(i31 > 0));
        int i32 = 0x1dce830;
        int i33 = 0x1ddf340;
        int i34 = 800;
        do
        {
            int n20 = *Pointer<uint32_t>(i32);
            int n21 = *Pointer<uint32_t>(i32 + 4);
            i32 += 8;
            i34--;
            *Pointer<uint32_t>(i33) = n20;
            *Pointer<uint32_t>(i33 + 4) = n21;
            i33 += 8;
        } while (turn(i34 > 0));
        int i35 = 0x1dd0130;
        int i36 = 0x1de0c40;
        int i37 = 32;
        do
        {
            int n22 = *Pointer<uint32_t>(i35);
            int n23 = *Pointer<uint32_t>(i35 + 4);
            i35 += 8;
            i37--;
            *Pointer<uint32_t>(i36) = n22;
            *Pointer<uint32_t>(i36 + 4) = n23;
            i36 += 8;
        } while (turn(i37 > 0));
        uraDungeonMap().roomCount = mainDungeonMap().roomCount;
        int i38 = 0x1dd0240;
        int i39 = 0x1de0d50;
        int i40 = 192;
        do
        {
            int n24 = *Pointer<uint32_t>(i38);
            int n25 = *Pointer<uint32_t>(i38 + 4);
            i38 += 8;
            i40--;
            *Pointer<uint32_t>(i39) = n24;
            *Pointer<uint32_t>(i39 + 4) = n25;
            i39 += 8;
        } while (turn(i40 > 0));
        uraDungeonMap().treasureBoxCount = mainDungeonMap().treasureBoxCount;
        uraDungeonMap().treasureBoxTop0 = mainDungeonMap().treasureBoxTop0;
        uraDungeonMap().treasureBoxModel0 = mainDungeonMap().treasureBoxModel0;
        uraDungeonMap().treasureBoxCollision = mainDungeonMap().treasureBoxCollision;
        uraDungeonMap().treasureBoxTop1 = mainDungeonMap().treasureBoxTop1;
        uraDungeonMap().treasureBoxModel1 = mainDungeonMap().treasureBoxModel1;
        uraDungeonMap().treasureBoxCollision1 = mainDungeonMap().treasureBoxCollision1;
        uraDungeonMap().nearWaterModel = mainDungeonMap().nearWaterModel;
        int i41 = 0x1dd0860;
        int i42 = 0x1de1370;
        int i43 = 32;
        do
        {
            int n26 = *Pointer<uint32_t>(i41);
            int n27 = *Pointer<uint32_t>(i41 + 4);
            i41 += 8;
            i43--;
            *Pointer<uint32_t>(i42) = n26;
            *Pointer<uint32_t>(i42 + 4) = n27;
            i42 += 8;
        } while (turn(i43 > 0));
        uraDungeonMap().atlaBallCount = mainDungeonMap().atlaBallCount;
        uraDungeonMap().atlaBallModel = mainDungeonMap().atlaBallModel;
        uraDungeonMap().atlaBallCollision = mainDungeonMap().atlaBallCollision;
        int i44 = 0x1dd096c;
        int i45 = 0x1de147c;
        int i46 = 12;
        do
        {
            int n28 = *Pointer<uint32_t>(i44);
            int n29 = *Pointer<uint32_t>(i44 + 4);
            i44 += 8;
            i46--;
            *Pointer<uint32_t>(i45) = n28;
            *Pointer<uint32_t>(i45 + 4) = n29;
            i45 += 8;
        } while (turn(i46 > 0));
        uraDungeonMap().mapNumber = mainDungeonMap().mapNumber;
        MAP_NPC_MODEL_assign(0x1de14e0, 0x1dd09d0);
        MAP_NPC_MODEL_assign(0x1de2810, 0x1dd1d00);
        MAP_NPC_MODEL_assign(0x1de3b40, 0x1dd3030);
        MAP_NPC_MODEL_assign(0x1de4e70, 0x1dd4360);
        int i47 = 0x1dd5690;
        int i48 = 0x1de61a0;
        int i49 = 12;
        do
        {
            int n30 = *Pointer<uint32_t>(i47);
            int n31 = *Pointer<uint32_t>(i47 + 4);
            i47 += 8;
            i49--;
            *Pointer<uint32_t>(i48) = n30;
            *Pointer<uint32_t>(i48 + 4) = n31;
            i48 += 8;
        } while (turn(i49 > 0));
        int i50 = 0x1df36b0;
        int i51 = 0x1df5eb0;
        int i52 = 320;
        do
        {
            Quad quad2 = *Pointer<Quad>(i50);
            Quad quad3 = *Pointer<Quad>(i50 + 16);
            i50 += 32;
            i52--;
            *Pointer<Quad>(i51) = quad2;
            *Pointer<Quad>(i51 + 16) = quad3;
            i51 += 32;
        } while (turn(i52 > 0));
        for (int i53 = 0; turn(i53 < 96); i53++)
        {
            int n32 = (i53 << 6) + 0x1df5eb0;
            Pointer<CDungeonEventData>(n32 + 4096)->event = 0;
            Member(CDungeonEventData, active, uint32_t(n32 + 4148)) = 0;
            Member(CDungeonEventData, used, uint32_t(n32 + 4152)) = 0;
            Member(CDungeonEventData, word30, uint32_t(n32 + 4144)) = 0;
            Member(CDungeonEventData, word3C, uint32_t(n32 + 4156)) = -1;
        }
        for (int i54 = 0; turn(i54 < 48); i54++)
        {
            int n33 = i54 * 80;
            Member(DngEvent, kind, uint32_t(n33 + 0x1dde448)) = -1;
            Member(DngEvent, word2C, uint32_t(n33 + 0x1dde46c)) = 0;
        }
        for (int i55 = 0; turn(i55 < 24); i55++)
        {
            int n34 = i55 << 6;
            Pointer<DngTreasureBox>(n34 + 0x1de0d50)->used = 0;
            Member(DngTreasureBox, angle, uint32_t(n34 + 0x1de0d7c)) = 0;
            Member(DngTreasureBox, itemTrap, uint32_t(n34 + 0x1de0d80)) = 0;
        }
        uraDungeonMap().treasureBoxCount = 0;
        for (int i56 = 0; turn(i56 < 8); i56++)
            Member(DngAtlaBall, active, uint32_t((i56 << 5) + 0x1de1384)) = 0;
        uraDungeonMap().atlaBallCount = 0;
        for (int i57 = 0; turn(i57 < 4); i57++)
            Member(DngRoomLink, boxSet, uint32_t(i57 * 24 + 0x1de148c)) = 0;
        CDungeonMap_buildRandomMap(0x1dd56f0, 6, 0);
        CDungeonMap_buildEventData(0x1dd56f0, int8_t(Pointer<CDngStatusData>(w.dunStatus)->floor), uraDungeonMap().mapNumber, 0);
        CDungeonMap_FlushCheckMask.from(0x1db913c)(0x1dd56f0);
        CDungeonMap_DrawMapCalc(0x1dd56f0, uraDungeonMap().mapNumber);
        CDungeonEventMan_SetupEvent(0x1df5eb0, 0x1dd56f0, uraDungeonMap().mapNumber);
        w.nowDngMap = 0x1dc4be0;
        w.dunEventMan = 0x1df36b0;
        CUserStatus_ClearEventFlag(w.dunStatus);
        w.btUraDungeon = 0;
        w.dunMapReady = 0;
        w.equipMasuisyou = 0;
    }

    // void BtCleatFreeMap(): a fixed (free) floor built.
    DC_OVERLAY_FUNCTION(dun, 0x1db91c0, "BtCleatFreeMap__Fv", void, BtCleatFreeMap, ())
    {
        World &w = world();
        CDungeonMap_buildEventData(0x1dc4be0, int8_t(Pointer<CDngStatusData>(w.dunStatus)->floor), mainDungeonMap().mapNumber, 1);
        CDungeonMap_FlushCheckMask.from(0x1db91fc)(0x1dc4be0);
        CDungeonMap_DrawMapCalc(0x1dc4be0, mainDungeonMap().mapNumber);
        CDungeonEventMan_SetupEvent(0x1df36b0, 0x1dc4be0, mainDungeonMap().mapNumber);
        int dunFreeMapTexture = w.dunFreeMapTexture;
        for (int i = 0; turn(i < 32); i++)
        {
            int n = i << 2;
            Element(CRandomItem, kinds, uint32_t(n + 0x1ea7950)) = -1;
            Element(CRandomItem, pendingItems, uint32_t(n + 0x1ea7b54)) = -1;
            Element(CRandomItem, getErrors, uint32_t(n + 0x1ea7bd4)) = 0;
        }
        mainRandomItem().freeMapTexture = dunFreeMapTexture;
        w.dunRandomItem = 0x1ea76c0;
        CUserStatus_ClearEventFlag(w.dunStatus);
        w.btUraDungeon = 0;
        w.nowDngMap = 0x1dc4be0;
        w.dunEventMan = 0x1df36b0;
        w.dunMapReady = 0;
        w.equipMasuisyou = 0;
    }

    // void LoadBaseTexture(): the dungeon's base textures loaded (by dunNumber).
    DC_OVERLAY_FUNCTION(dun, 0x1dabd80, "LoadBaseTexture__Fv", void, LoadBaseTexture, ())
    {
        Frame<0x4d0> frame;
        World &w = world();
        sprintf(int(baseTexData().name2), int(0x1dc2be0), int(w.dunNumber + 1));
        LoadFile(0x1dc2bf0, w.readBuffer, 0);
        wait_now_loading_vsync();
        int i = 0;
        for (;;)
        {
            int n = i * 12;
            int n2 = *Pointer<uint32_t>(n + 0x1dc2580);
            if (!n2)
            {
                Pointer<LoadBaseTextureFrame>(n + (frame + 0))->textures[0].name = 0;
                CTextureManager_LoadTextureBlock2(0x1c75870, -1, frame + 0x40);
                return;
            }
            loopTurned();
            if (int8_t(*Pointer<uint8_t>(n2)) == 35)
                Pointer<LoadBaseTextureFrame>(n + (frame + 0))->textures[0].name = n2;
            else
            {
                int packFile2 = GetPackFile2(w.readBuffer, n2, frame + 0x4cc);
                if (packFile2)
                    Pointer<LoadBaseTextureFrame>(n + (frame + 0))->textures[0].name = packFile2;
                else
                {
                    printf(int(0x1dc2c10), i, n2);
                    game_exit2(-1);
                }
            }
            Pointer<LoadBaseTextureFrame>(n + (frame + 0))->textures[0].slot = *Pointer<uint32_t>(n + 0x1dc2584);
            i++;
        }
    }
    DC_OVERLAY_WAITS(dun, 0x1dabd80);

    // void BtArrengeMonstor(): the floor's monsters arranged (the back dungeon's).
    DC_OVERLAY_FUNCTION(dun, 0x1db92e0, "BtArrengeMonstor__Fv", void, BtArrengeMonstor, ())
    {
        World &w = world();
        CMonstorUnit_CleanViewMonstor(w.nowMonstorUnit, w.btUraDungeon);
        CMonstorUnit_ArrangementPos(w.nowMonstorUnit, 0x1dc4be0, 15, -1, 0);
    }

    // void LoaderInit(): the dungeon's loader set up (its read buffer).
    DC_OVERLAY_FUNCTION(dun, 0x1dc1420, "LoaderInit__Fv", void, LoaderInit, ())
    {
        BufferAllClear();
        MGSetBGColor2(32.0f, 96.0f, 12.0f, 128.0f);
        CTextureManager_Initialize(0x1c75870, 16352);
        CTextureManager_EnterTextureFile(0x1c75870, 0x1dc26a0);
        CTextureManager_LoadTextureBlock(0x1c75870, -1, world().readBuffer);
        dunLoaderFont().texName = 0x1dc2e68;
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
            int n = *Pointer<uint32_t>(a0 + (i5 << 2));
            if (!n)
            {
                CTextureManager_DeleteTextureBlock(0x1c75870, a1);
                CTextureManager_LoadTextureBlockEX(0x1c75870, a1, frame + 0x60);
                return i6;
            }
            loopTurned();
            LoadFile(n, i, frame + 0xbc);
            wait_now_loading_vsync();
            int size = Pointer<FileSize>(frame + 0xbc)->size;
            i6 += size;
            Pointer<LoadTempTextureFrame> loadTempTextureFrame(i5 * 12 + (frame + 0));
            loadTempTextureFrame->textures[0].slot = a1;
            loadTempTextureFrame->textures[0].name = i;
            i += ((size >> 6) + 1) << 6;
            i5++;
        }
    }
    DC_OVERLAY_WAITS(dun, 0x1dabed0);

    // SetTempTexture(int, char *): it calls CTextureManager::DeleteTextureBlock, CTextureManager::LoadTextureBlockEX.
    DC_OVERLAY_FUNCTION(dun, 0x1dabff0, "SetTempTexture__FiPc", int, SetTempTexture, (int a0, int a1))
    {
        Frame<0x40> frame;
        int n = frame + 0x20;
        uint64_t dword10 = tempTextureList().dword10;
        *Pointer<Quad>(n) = *Pointer<Quad>(0x1dc2730);
        *Pointer<uint64_t>(n + 16) = dword10;
        Member(TextureFileEntry, slot, frame + 0x24) = a0;
        Pointer<TextureFileEntry>(frame + 0x20)->name = a1;
        CTextureManager_DeleteTextureBlock(0x1c75870, a0);
        return CTextureManager_LoadTextureBlockEX(0x1c75870, a0, frame + 0x20);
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
        CTextureManager_print_buff_info(0x1c75870);
    }

    // ResetMovePower(): a leaf (no calls).
    DC_OVERLAY_FUNCTION(dun, 0x1dc1400, "ResetMovePower__Fv", void, ResetMovePower, ())
    {
        btActStatus().lungeSpeed = 0;
        btActStatus().lungeDecay = 0;
    }
}
