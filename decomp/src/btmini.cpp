// The battle's small menus run from an event: the character select (BtMiniChrSelect_Init / _Loop: the quick
// change screen started, waited on two frames, then closed) and the item select (BtMiniItemSelect / _Loop: the
// event item select started over the item pack, the choice written back). Each is a step counter (0 start, 1 wait,
// 2 open, 3 closing). And the escape (BtEscape_Init / _Loop: its effect read, then played once loaded). The steps,
// the character, the wait and the escape's data left guest RAM for the native world (world.h: btMini...,
// btEscape...). The pickups of a gate key (BtGetGateKey_Init / _Loop: its model shown on the player, the camera on
// the player, its message, the OK) and of an attachment (BtGetAttach_Init / _Loop: given, its message, the OK) share a
// step counter; it and the key left guest RAM (world.h: btGetStep, btGateKeyItem). Their calls into the dungeon
// overlay (0x1DC12C0: the battle's pause, 0x1DC1300, 0x1DBE970) go through the runtime like any call.
// BtAtraGetShort_Loop shows Atla found in a dungeon; its message and the message window's fade left guest RAM
// (world.h: btAtraShortMes, btAtraMesFade). BtGetTreasureboxSmall_Loop opens a small treasure box; its item's scale
// left guest RAM (world.h: btTreasureScale). BtGetTreasureboxSmall_Init opens it: the item and its count (also an
// attachment's) left guest RAM (world.h: btItem, btItemCount).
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
        constexpr uint32_t kPause = 0x1dc12c0;
        // The escape's allocator, the auto camera's trial, the follow camera.
        constexpr uint32_t kAllocator = 0x1f06850, kAutoCam = 0x1dbe970,
                           kFollow = 0x1dc48e0;
        constexpr uint32_t kGp = 0x2a97f0;
        constexpr uint32_t kQuickChangePlace = kGp - 0x7808; // where the quick change opens
        constexpr uint32_t kItemChoice = kGp - 0x6298;       // the item select's answer, -1 for none
        constexpr uint32_t kItemSelectTitle = 0x1d5677c;
        constexpr uint32_t kItemPack = 0x4360; // in the dungeon's status: the items carried

        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
    }

    // The steps of the two selects.
    enum SelectStep
    {
        kSelectStart,
        kSelectWait,
        kSelectOpen,
        kSelectClosing,
    };

    // void BtMiniChrSelect_Init(int chara): the battle runs on until the screen opens; the character kept.
    DC_FUNCTION(0x1d3290, "BtMiniChrSelect_Init__Fi", void, BtMiniChrSelect_Init, (int chara))
    {
        SetMIniMapStatus(0);
        dngMessMan(g_machine.ram).pending = 0;
        world().btMiniChrStep = kSelectStart;
        world().btMiniChr = chara;
    }

    // int BtMiniChrSelect_Loop(): one frame of the character select; 1 once it closed.
    DC_FUNCTION(0x1d32d0, "BtMiniChrSelect_Loop__Fv", int, BtMiniChrSelect_Loop, ())
    {
        World &w = world();
        switch (w.btMiniChrStep)
        {
        case kSelectStart:
            w.btMiniChrStep++;
            w.btMiniChrWait = 0;
            w.dunPaused = 1;
            w.dunMenuOpen = 1;
            return 0;

        case kSelectWait:
            if (++w.btMiniChrWait >= 2)
                w.btMiniChrStep++;
            return 0;

        case kSelectOpen:
        {
            w.dunMenuOpen = 0;
            w.dunPaused = 0;
            Local<uint64_t> place;
            *place = *Pointer<uint64_t>(kQuickChangePlace);
            StartQuickChange(w.readBuffer, 0x17, &place, w.btMiniChr);
            w.dunMenuMode = 5;
            w.btMiniChrStep++;
            autoCamTrial();
            return 0;
        }

        case kSelectClosing:
            SetMIniMapStatus(1);
            dngMessMan(g_machine.ram).pending = 1;
            w.dunSelectChara = Pointer<CDngStatusData>(w.dunStatus)->chara;
            ResetStatusInfo();
            autoCamTrial();
            return 1;
        }
        return 0;
    }

    // void BtMiniItemSelect(): the battle runs on until the screen opens.
    DC_FUNCTION(0x1d3400, "BtMiniItemSelect__Fv", void, BtMiniItemSelect, ())
    {
        SetMIniMapStatus(0);
        dngMessMan(g_machine.ram).pending = 0;
        world().btMiniItemStep = kSelectStart;
        world().dunPaused = 1;
    }

    // int BtMiniItemSelect_Loop(): one frame of the item select; on closing, the choice goes to the event that asked
    // for it. 1 once it closed.
    DC_FUNCTION(0x1d3440, "BtMiniItemSelect_Loop__Fv", int, BtMiniItemSelect_Loop, ())
    {
        World &w = world();
        BtEventInfo &event = btEventInfo(g_machine.ram);
        switch (w.btMiniItemStep)
        {
        case kSelectStart:
            w.btMiniItemStep++;
            w.dunMenuOpen = 1;
            return 0;

        case kSelectWait:
            w.btMiniItemStep++;
            return 0;

        case kSelectOpen:
            w.dunMenuOpen = 0;
            w.dunPaused = 0;
            *Pointer<int>(kItemChoice) = -1;
            InitEventItemSelect(0x18, Pointer<char>(kItemSelectTitle), w.dunStatus + kItemPack, 180, 210, event.itemListed, 0);
            w.dunMenuMode = 3;
            w.btMiniItemStep++;
            return 0;

        case kSelectClosing:
            if (event.itemResultPtr)
                Pointer<int>(event.itemResultPtr)[1] = *Pointer<int>(kItemChoice);
            event.itemResultPtr = 0;
            SetMIniMapStatus(1);
            dngMessMan(g_machine.ram).pending = 1;
            return 1;
        }
        return 0;
    }

    // void BtEscape_Init(): the escape effect's allocator (0x1F06850) set over readBuffer's buffer (0x445C0 big,
    // from 0), its read started: "dun/effect/escape.chr" at its top (kept, gp - 0x6B94), the allocator past it
    // (rounded to 64), then sound set 8 read past that and the allocator past it too. The battle unpaused, the
    // camera's flags set, 0x1DC12C0(0), the target none, 0x1DC1400, 0x1DC448C cleared, 0x1DC451C set, step 0,
    // 0x1DBE970.
    DC_FUNCTION(0x1d3bf0, "BtEscape_Init__Fv", void, BtEscape_Init, ())
    {
        Frame<0x20> frame;
        World &w = world();
        // The allocator's top (+ 8, quadwords) as an address.
        // Alloc(kAlloc, the size read rounded up past a 64-byte line, in quadwords).
        *Pointer<uint32_t>(0x1f06850) = w.readBuffer;
        *Pointer<uint32_t>(0x1f0685c) = 280000;
        *Pointer<uint32_t>(0x1f06858) = 0;
        StartReadBG();
        int n = *Pointer<uint32_t>(0x1f06850) + (*Pointer<uint32_t>(0x1f06858) << 4);
        w.btEscapeData = n;
        LoadFileBG(0x29c730, n, frame + 0x1c);
        CDataAlloc2_1_Alloc(0x1f06850, (((int(*Pointer<uint32_t>(frame + 0x1c)) >> 6) + 1) << 6) >> 4);
        SndSPSeLoadBG(8, *Pointer<uint32_t>(0x1f06850) + (*Pointer<uint32_t>(0x1f06858) << 4), frame + 0x1c);
        CDataAlloc2_1_Alloc(0x1f06850, (((int(*Pointer<uint32_t>(frame + 0x1c)) >> 6) + 1) << 6) >> 4);
        dngMessMan().pending = 0;
        Pointer<CDngStatusData>(w.dunStatus)->pickUpShown = 1;
        w.dunHudFlag3 = 1;
        w.dunHudFlag4 = 1;
        w.dunHudFlag2 = 1;
        w.dunHudFlag = 1;
        SetMIniMapStatus(0);
        w.dunLockOn = -1;
        ResetMovePower();
        btActStatus().motion = 0;
        btActStatus().keepAnimated = 1;
        w.btEscapeStep = 0;
        autoCamTrial();
    }

    // bool BtEscape_Loop(): step 0, once the sounds and the read are in (0x15B800, ReadBGSync both 0), the effect's
    // character loaded from its pack (0x1EB2900, "info.cfg"), its motion 6 from -1 with nothing next, its scale 10,
    // btEscapeShown set, placed and turned as the player (0x1EA1D30's position, 0x1EA1D20's rotation through
    // 0x156EF0), 0x1896D0, 0x189790(120, 0, 0, 0), SP SE 8, then step 1; step 1 is done when 0x189810 says so.
    // 0x1DBE970 every frame of either.
    DC_FUNCTION(0x1d3d40, "BtEscape_Loop__Fv", int, BtEscape_Loop, ())
    {
        Frame<0x40> frame;
        World &w = world();
        int n = 0;
        int btEscapeStep = w.btEscapeStep;
        if (btEscapeStep == 1)
        {
            if (EdFadeOutCheck())
                n = 1;
            autoCamTrial();
            return n;
        }
        if (btEscapeStep)
            return 0;
        if (!SndSPSeSyncBG() && !ReadBGSync())
        {
            CCharacter_LoadPackData23(0x1eb2900, w.btEscapeData, 0x29c6f8 /* "info.cfg" */, 0x1f06850, 28, 0x1f06850, 0);
            escapeEffect().motionNo = 0;
            escapeEffect().motionFlags = 6;
            escapeEffect().motionOverride = Float(-1.0f).bits;
            escapeEffect().motionFrame = Float(10.0f).bits;
            w.btEscapeShown = 1;
            sceVu0CopyVector(frame + 0x20, 0x1ea1d30);
            CObject_GetRotation2(0x1ea1d20, frame + 0x30);
            CCharacter_SetPosition(0x1eb2900, frame + 0x20);
            CCharacter_SetRotation(0x1eb2900, frame + 0x30);
            EdFadeInit();
            EdFadeOut(120, 0.0f, 0.0f, 0.0f);
            SndSPSePlay(8, -1);
            w.btEscapeStep++;
        }
        autoCamTrial();
        return 0;
    }

    // void BtGetGateKey_Init(int item): the gate key's pickup: its model's and texture's paths (BtGetItemNamePath),
    // the escape's allocator (0x1F06850) set over readBuffer's buffer (0x445C0 big) and both read in the background
    // into it (each rounded up to 64 bytes), the move power reset, the battle paused, its event 0, its message on,
    // step 0 and the auto camera's trial. The item and the step left guest RAM for the native world (world.h:
    // btGateKeyItem, btGetStep).
    DC_FUNCTION(0x1d3560, "BtGetGateKey_Init__Fi", void, BtGetGateKey_Init, (int item))
    {
        Frame<0xa0> frame;
        World &w = world();
        w.btGateKeyItem = item;
        BtGetItemNamePath(frame + 0x10, frame + 0x50, item);
        btCashBuffer().base = w.readBuffer;
        btCashBuffer().size = 280000;
        btCashBuffer().used = 0;
        StartReadBG();
        int n = btCashBuffer().base + (btCashBuffer().used << 4);
        w.btPickupModel = n;
        LoadFileBG(frame + 0x10, n, frame + 0x9c);
        CDataAlloc2_1_Alloc(kAllocator, (((int(Pointer<FileSize>(frame + 0x9c)->size) >> 6) + 1) << 6) >> 4);
        int n2 = btCashBuffer().base + (btCashBuffer().used << 4);
        w.btPickupImage = n2;
        LoadFileBG(frame + 0x50, n2, frame + 0x9c);
        CDataAlloc2_1_Alloc(kAllocator, (((int(Pointer<FileSize>(frame + 0x9c)->size) >> 6) + 1) << 6) >> 4);
        ResetMovePower();
        dngMessMan().pending = 0;
        *Pointer<uint32_t>(w.dunStatus + 35596) = 1;
        btActStatus().motion = 0;
        btActStatus().keepAnimated = 1;
        w.btGetStep = 0;
        autoCamTrial();
    }

    // int BtGetGateKey_Loop(): 1 when done. Step 0: once both reads are in, the texture set (block 0x1C), the model
    // loaded and hung on the player's bone (0x29C728) at the origin, unturned, scale 1, its draw on, step 1; the auto
    // camera's trial each frame. Step 1: the mini map off, the menus closed, event 0x22, the camera set 12 above the
    // player and 40 in front (20 up), SE 0x128, step 2. Step 2: at the player's motion's last frame (within 0.5),
    // the item's message, event 0x23, step 3. Step 3: on the OK button, the texture block and list cleaned, the
    // battle resumed (the mini map on), the menus' words and the model's draw cleared, the message off and cleared,
    // the camera back to the follow (0x1DC45E0).
    DC_FUNCTION(0x1d36a0, "BtGetGateKey_Loop__Fv", int, BtGetGateKey_Loop, ())
    {
        Frame<0x50> frame;
        World &w = world();
        int btGetStep = w.btGetStep;
        if (btGetStep == 3)
        {
            if (!CGamePad_Down(0x1cbc540, 96))
                return 0;
            CTextureManager_DeleteTextureBlock(0x1c75870, 28);
            CTextureManager_CleanUpTextureList(0x1c75870);
            dngMessMan().pending = 1;
            Pointer<CDngStatusData>(w.dunStatus)->pickUpShown = 0;
            SetMIniMapStatus(1);
            w.dunHudFlag3 = 0;
            w.dunHudFlag4 = 0;
            w.dunHudFlag2 = 0;
            w.dunHudFlag = 0;
            w.btGateKeyShown = 0;
            btActStatus().keepAnimated = 0;
            ClearSystemMes();
            w.dunCamera = 0x1dc45e0;
            return 1;
        }
        if (btGetStep == 2)
        {
            Float f = Float(int(Pointer<MotionTable>(charaMain().keyData)->motions[34].endFrame));
            Float motionFrame = asFloat(charaMain().motionFrame);
            if (motionFrame < f - 0.5f)
                return 0;
            if (motionFrame > f)
                return 0;
            ItemGetMes(w.btGateKeyItem, -1, 40, 1);
            btActStatus().motion = 35;
            w.btGetStep++;
            return 0;
        }
        if (btGetStep != 1)
        {
            if (btGetStep)
                return 0;
            if (!ReadBGSync())
            {
                SetTempTexture(28, w.btPickupImage);
                w.btItemModel = LoadMDSFile2(w.btPickupModel, kAllocator, 0, 0, 0);
                int frame2 = CFrame_SearchFrame(charaMain().rootFrame, 0x29c728);
                CFrame_SetReference(w.btItemModel, frame2);
                CFrame_SetPosition2(w.btItemModel, 0.0f, 0.0f, 0.0f);
                CFrame_SetRotation(w.btItemModel, 0.0f, 0.0f, 0.0f);
                CFrame_SetScale2(w.btItemModel, 1.0f, 1.0f, 1.0f);
                w.btGateKeyShown = 1;
                w.btGetStep++;
            }
            autoCamTrial();
            return 0;
        }
        SetMIniMapStatus(0);
        w.dunLockOn = -1;
        w.dunHudFlag3 = 1;
        w.dunHudFlag4 = 1;
        w.dunHudFlag2 = 1;
        w.dunHudFlag = 1;
        btActStatus().motion = 34;
        CCameraFollow_FollowOff(kFollow);
        sceVu0CopyVector(frame + 0x30, 0x1ea1d30);
        *Pointer<uint32_t>(frame + 0x34) = (asFloat(*Pointer<uint32_t>(frame + 0x34)) + 12.0f).bits;
        CCamera_SetRef(kFollow, frame + 0x30);
        sceVu0CopyVector(frame + 0x20, 0x1ea1d30);
        getCharacterVector(frame + 0x40, 0.0f);
        int n = frame + 0x40;
        sceVu0ScaleVectorXYZ(n, n, 40.0f);
        *Pointer<uint32_t>(frame + 0x20) = (asFloat(*Pointer<uint32_t>(frame + 0x20)) + asFloat(*Pointer<uint32_t>(frame + 0x40))).bits;
        *Pointer<uint32_t>(frame + 0x24) = (asFloat(*Pointer<uint32_t>(frame + 0x24)) + (20.0f + asFloat(*Pointer<uint32_t>(frame + 0x44)))).bits;
        *Pointer<uint32_t>(frame + 0x28) = (asFloat(*Pointer<uint32_t>(frame + 0x28)) + asFloat(*Pointer<uint32_t>(frame + 0x48))).bits;
        CCamera_SetPos(kFollow, frame + 0x20);
        w.dunCamera = kFollow;
        Pointer<decomp::CCamera> dunCamera(w.dunCamera);
        callAt<void>(*Pointer<uint32_t>(dunCamera->vtable + 8), int(dunCamera.address), int(-1));
        CCameraFollow_FollowOff(w.dunCamera);
        SndSePlay(296, -1, 0);
        autoCamTrial();
        w.btGetStep++;
        return 0;
    }

    // void BtGetAttach_Init(int chara, int item): an attachment's pickup: (80 < item < 121) its volume made
    // (createAttachVolume), the item and that kept (gp - 0x6BC4, - 0x6BC0), given (0x1BE060), the message cleared
    // and the item's message shown.
    DC_FUNCTION(0x1d3a70, "BtGetAttach_Init__Fii", void, BtGetAttach_Init, (int chara, int item))
    {
        World &w = world();
        int createAttachVolume2 = 0;
        if (item >= 81 && item < 121)
            createAttachVolume2 = createAttachVolume(item, chara);
        w.btItem = item;
        w.btItemCount = createAttachVolume2;
        CDngStatusData_GetItem(w.dunStatus, item, createAttachVolume2);
        ClearSystemMes();
        ItemGetMes(w.btItem, w.btItemCount, 120, 0);
    }

    // int BtGetAttach_Loop(): 1 when done. Step 0: the mini map off, the menus closed, the message, step 1. Step 1:
    // on the OK button, the battle resumed, the menus' words and the draw cleared, the message off and cleared.
    DC_FUNCTION(0x1d3b00, "BtGetAttach_Loop__Fv", int, BtGetAttach_Loop, ())
    {
        World &w = world();
        int btGetStep = w.btGetStep;
        if (btGetStep != 1)
        {
            if (btGetStep)
                return 0;
            SetMIniMapStatus(0);
            w.dunLockOn = -1;
            w.dunHudFlag3 = 1;
            w.dunHudFlag4 = 1;
            ItemGetMes(w.btItem, w.btItemCount, 40, 1);
            w.btGetStep++;
            return 0;
        }
        if (!CGamePad_Down(0x1cbc540, 96))
            return 0;
        dngMessMan().pending = 1;
        Pointer<CDngStatusData>(w.dunStatus)->pickUpShown = 0;
        SetMIniMapStatus(1);
        w.dunHudFlag3 = 0;
        w.dunHudFlag4 = 0;
        w.btGateKeyShown = 0;
        btActStatus().keepAnimated = 0;
        ClearSystemMes();
        return 1;
    }

    // int BtAtraGetShort_Loop(int chara, int slot): one frame of Atla found in the dungeon (the short version), a
    // step counter (gp - 0x6BD4) through a jump table (0x29C710): 0 once the background is read: the player's
    // ("base2.cfg") and Atla's ("info.cfg") models loaded, the mini map off, the menus and the camera's switches on,
    // the player placed at the floor's Atla, facing nowhere, Atla's motion (6, -1.0) at that spot, its message
    // (world.h: btAtraShortMes) and the save's record of it, the player moved beside it, the event 46 and the camera
    // following off on the player's motion; 1 the screen's light up to 256, a sound between the motion's frames 53
    // and 54, then at the end Atla's message (40), the window's fade from 0 (world.h: btAtraMesFade), the event 47;
    // 2 that fade up to 128; 3 on OK the fade out; 4 once faded out, the fade in; 5 the end: the system message
    // cleared, the mini map back, the battle paused, the camera back, the switches off, the event and its message
    // off. 1 once done, else -1.
    DC_FUNCTION(0x1d2c70, "BtAtraGetShort_Loop__Fii", int, BtAtraGetShort_Loop, (int chara, int slot))
    {
        Frame<0x60> frame;
        World &w = world();
        int btAtraShortStep = w.btAtraShortStep;
        if (uint32_t(btAtraShortStep) >= 6)
            return -1;
        jumpTable();
        switch (btAtraShortStep)
        {
        case 0:
            if (!SndSPSeSyncBG() && !ReadBGSync())
            {
                CCharacter_LoadPackData(0x1ea1d20, w.btPickupPack, 0x29c670 /* "base2.cfg" */, kAllocator, kAllocator);
                btActStatus().shadowOn = 0;
                CCharacter_LoadPackData23(0x1eb4ca0, w.btAtraShortEffect, 0x29c6f8 /* "info.cfg" */, kAllocator, 28, kAllocator, 0);
                SetMIniMapStatus(0);
                w.dunLockOn = -1;
                w.dunLampState = 1;
                w.dunHudFlag3 = 1;
                w.dunHudFlag4 = 1;
                w.dunHudFlag2 = 1;
                w.dunHudFlag = 1;
                sceVu0CopyVector(0x1eb4c80, 0x1ea1d30);
                CObject_GetRotation2(0x1ea1d20, 0x1eb4c90);
                w.dunBattleTold = 1;
                int nowDngMap = w.nowDngMap;
                int btAtraShortRow = w.btAtraShortRow;
                int n = Member(DngEvent, index, uint32_t((((btAtraShortRow << 2) + btAtraShortRow) << 4) + nowDngMap + 36216)) << 5;
                CCharacter_SetPosition(0x1eb4ca0, nowDngMap + n + 48256);
                CCharacter_SetRotation3(0x1eb4ca0, 0.0f, 0.0f, 0.0f);
                shortAtraEffect().motionNo = 0;
                shortAtraEffect().motionFlags = 6;
                shortAtraEffect().motionOverride = Float(-1.0f).bits;
                w.dunLampLevel = 0;
                int n2 = (chara << 4) - chara;
                Pointer<DngMap> nowDngMap2(w.nowDngMap);
                int atlaNo = Pointer<DngMap>(n + nowDngMap2.address)->atlaBalls[0].atlaNo;
                int n3 = *Pointer<uint32_t>((((atlaNo << 1) + atlaNo) << 2) + (((n2 + (n2 << 2)) << 4) + w.dunStatus) + 8312);
                w.btAtraShortMes = n3;
                int btAtraShortRow2 = w.btAtraShortRow;
                nowDngMap2->atlaBalls[int(Member(DngEvent, index, uint32_t((((btAtraShortRow2 << 2) + btAtraShortRow2) << 4) + nowDngMap2.address + 36216)))].active = 0;
                int btAtraShortRow3 = w.btAtraShortRow;
                Pointer<DngMap>(w.nowDngMap)->events[btAtraShortRow3].kind = -1;
                getAtraToSaveData(n3, Pointer<DngMap>(n + w.nowDngMap)->atlaBalls[0].atlaNo, w.saveDataPtr, chara, slot);
                sceVu0CopyVector(frame + 0x50, w.nowDngMap + n + 48256);
                CCharacter_SetPosition(0x1ea1d20, frame + 0x50);
                CCharacter_SetRotation3(0x1ea1d20, 0.0f, 0.0f, 0.0f);
                btActStatus().motion = 46;
                w.dunBattleTold = 1;
                CCameraFollow_assign(kFollow, 0x1dc45e0);
                w.dunCamera = kFollow;
                CCameraFollow_FollowOff(w.dunCamera);
                CCharacter_SetMotionCamera(0x1eb4ca0, w.dunCamera);
                w.btAtraShortStep++;
            }
            autoCamTrial();
            return -1;
        case 1:
        {
            Float dunLampLevel = asFloat(w.dunLampLevel);
            if (dunLampLevel < 256.0f)
                w.dunLampLevel = (dunLampLevel + 2.0f).bits;
            Float f = asFloat(*Pointer<uint32_t>(0x1eb4f90));
            if (f >= 53.0f && f < 54.0f)
                SndSPSePlay(1, -1);
            if (asFloat(*Pointer<uint32_t>(0x1eb4f90)) < asFloat(*Pointer<uint32_t>(0x2a1d60)))
                return -1;
            AtraGetMes(chara, w.btAtraShortMes, 40);
            w.dunLampState = 2;
            w.dunMiniFlag = 1;
            w.btAtraMesFade = 0;
            btActStatus().motion = 47;
            w.btAtraShortStep++;
            return -1;
        }
        case 2:
        {
            Float btAtraMesFade = asFloat(w.btAtraMesFade);
            if (btAtraMesFade < 128.0f)
            {
                w.btAtraMesFade = (btAtraMesFade + 4.0f).bits;
                return -1;
            }
            w.btAtraShortStep = btAtraShortStep + 1;
            return -1;
        }
        case 3:
            if (!CGamePad_Down(0x1cbc540, 96))
                return -1;
            CDispCtrl_FadeInit(0x1dc4bd0, 0.0f);
            CDispCtrl_FadeOutStart(0x1dc4bd0, 8.0f);
            w.btAtraShortStep++;
            return -1;
        case 4:
            if (128.0f != CDispCtrl_GetRate(0x1dc4bd0))
                return -1;
            CDispCtrl_FadeInStart(0x1dc4bd0, 8.0f);
            autoCamTrial();
            w.btAtraShortStep++;
            return -1;
        default:
            btActStatus().shadowOn = 1;
            ClearSystemMes();
            SetMIniMapStatus(1);
            dngMessMan().pending = 1;
            w.dunLampState = 0;
            w.dunCamera = 0x1dc45e0;
            CCharacter_SetRotation3(0x1ea1d20, 0.0f, asFloat(*Pointer<uint32_t>(0x2a1d58)), 0.0f);
            w.dunHudFlag3 = 0;
            w.dunHudFlag4 = 0;
            w.dunHudFlag2 = 0;
            w.dunHudFlag = 0;
            w.dunMiniFlag = 0;
            CCamera_SetSpeed(w.dunCamera, 6.0f);
            CCameraFollow_FollowOn(w.dunCamera);
            Pointer<CDngStatusData>(w.dunStatus)->pickUpShown = 0;
            btActStatus().motion = 0;
            btActStatus().keepAnimated = 0;
            return 1;
        }
    }

    // int BtGetTreasureboxSmall_Loop(): one frame of a small treasure box opened in a dungeon, a step (gp - 0x6BD8):
    // 0 once the background is read: its texture and model ("BtGetGateKey"'s slots), the player ("base2.cfg");
    // 1 the mini map off, the switches on, the box's lid and body at the floor's box (its height -30), the item's
    // model 13 above them at its scale (world.h: btTreasureScale), the player there facing nowhere, the event 42,
    // the lid's and body's motions from frame 10, the camera on the follow camera, off; 2 the camera on the box's
    // "cam"/"int" path, its sounds between the motion's frames 19 and the next, the item growing between frames 50
    // and 55, from frame 79 the event 43 and the item's message; 3 on OK the box's textures dropped, the item given
    // (233, 234 set flags instead), the player back beside it, the system message cleared, the event and its message
    // off, the battle paused, the mini map back, the camera back; 10 (an empty box) on OK the same, the box's height
    // back to 0. 1 once done, else 0.
    DC_FUNCTION(0x1d2460, "BtGetTreasureboxSmall_Loop__Fv", int, BtGetTreasureboxSmall_Loop, ())
    {
        Frame<0x50> frame;
        World &w = world();
        int btBoxStep = w.btBoxStep;
        if (btBoxStep == 10)
        {
            if (!CGamePad_Down(0x1cbc540, 96))
                return 0;
            ClearSystemMes();
            dngMessMan().pending = 1;
            Pointer<CDngStatusData>(w.dunStatus)->pickUpShown = 0;
            btActStatus().keepAnimated = 0;
            Pointer<DngMap> nowDngMap(w.nowDngMap);
            int btBoxIndex = w.btBoxIndex;
            nowDngMap->treasureBoxes[int(nowDngMap->events[btBoxIndex].index)].angle = 0;
            SetMIniMapStatus(1);
            w.dunHudFlag3 = 0;
            w.dunHudFlag4 = 0;
            w.dunHudFlag2 = 0;
            w.dunHudFlag = 0;
            return 1;
        }
        if (btBoxStep == 3)
        {
            setCameraPassData(itemOpenSmallFx().mds, w.dunCamera, 0x29c680 /* "cam" */, 0x29c688 /* "int" */);
            if (!CGamePad_Down(0x1cbc540, 96))
                return 0;
            btActStatus().shadowOn = 1;
            CTextureManager_DeleteTextureBlock(0x1c75870, 28);
            CTextureManager_CleanUpTextureList(0x1c75870);
            int btItem = w.btItem;
            if (uint32_t(btItem - 233) < 2)
            {
                if (btItem == 233)
                    w.dunMapReady = 1;
                if (btItem == 234)
                    w.equipMasuisyou = 1;
            }
            else
                CDngStatusData_GetItem(w.dunStatus, btItem, w.btItemCount);
            sceVu0CopyVector(frame + 0x40, 0x1ea1d30);
            *Pointer<uint32_t>(frame + 0x48) = (asFloat(*Pointer<uint32_t>(frame + 0x48)) + 10.0f).bits;
            CCharacter_SetPosition(0x1ea1d20, frame + 0x40);
            CCharacter_SetRotation3(0x1ea1d20, 0.0f, asFloat(*Pointer<uint32_t>(0x2a1d58)), 0.0f);
            ClearSystemMes();
            btActStatus().motion = 0;
            dngMessMan().pending = 1;
            Pointer<CDngStatusData>(w.dunStatus)->pickUpShown = 0;
            btActStatus().keepAnimated = 0;
            SetMIniMapStatus(1);
            w.dunHudFlag3 = 0;
            w.dunHudFlag4 = 0;
            w.dunHudFlag2 = 0;
            w.dunHudFlag = 0;
            w.btSmallBoxShown = 0;
            w.dunCamera = 0x1dc45e0;
            return 1;
        }
        if (btBoxStep == 2)
        {
            setCameraPassData(itemOpenSmallFx().mds, w.dunCamera, 0x29c680 /* "cam" */, 0x29c688 /* "int" */);
            Float motionFrame = asFloat(itemOpenSmallFx().motionFrame);
            if (motionFrame > 19.0f && motionFrame < asFloat(*Pointer<uint32_t>(0x2a1d5c)))
            {
                SndSePlay(207, -1, 0);
                SndSPSePlay(2, -1);
            }
            Float motionFrame2 = asFloat(itemOpenSmallFx().motionFrame);
            if (motionFrame2 > 50.0f && motionFrame2 <= 55.0f)
            {
                Float f = asFloat(*Pointer<uint32_t>(0x2a1d0c)) * (motionFrame2 - 50.0f);
                w.btTreasureScale = f.bits;
                CFrame_SetScale2(w.btItemModel, f, f, f);
            }
            if (asFloat(itemOpenSmallFx().motionFrame) < 79.0f)
                return 0;
            btActStatus().motion = 43;
            w.btSmallBoxShown = 2;
            int btItemCount = w.btItemCount;
            if (!btItemCount)
                btItemCount = -1;
            ItemGetMes(w.btItem, btItemCount, 40, 1);
            w.btBoxStep++;
            return 0;
        }
        if (btBoxStep != 1)
        {
            if (btBoxStep)
                return 0;
            if (!ReadBGSync())
            {
                SndSPSeSyncBG();
                SetTempTexture(28, w.btPickupImage);
                w.btItemModel = LoadMDSFile2(w.btPickupModel, kAllocator, 0, 0, 0);
                CCharacter_LoadPackData(0x1ea1d20, w.btPickupPack, 0x29c670 /* "base2.cfg" */, kAllocator, kAllocator);
                btActStatus().shadowOn = 0;
                w.btBoxStep++;
            }
            autoCamTrial();
            return 0;
        }
        SetMIniMapStatus(0);
        w.dunLockOn = -1;
        w.dunHudFlag3 = 1;
        w.dunHudFlag4 = 1;
        w.dunHudFlag2 = 1;
        w.dunHudFlag = 1;
        Pointer<DngMap> nowDngMap2(w.nowDngMap);
        int btBoxIndex2 = w.btBoxIndex;
        int n = nowDngMap2->events[btBoxIndex2].index << 6;
        sceVu0CopyVector(frame + 0x30, nowDngMap2.address + n + 46704);
        Pointer<DngMap>(n + w.nowDngMap)->treasureBoxes[0].angle = Float(-30.0f).bits;
        Pointer<DngMap>(n + w.nowDngMap)->treasureBoxes[0].closed = 0;
        CFrame_SetPosition(itemOpenSmall().model, frame + 0x30);
        CFrame_SetPosition(itemOpenSmallFx().mds, frame + 0x30);
        CFrame_SetRotation(itemOpenSmallFx().mds, 0.0f, 0.0f, 0.0f);
        int n2 = frame + 0x34;
        Member(FVector, y, uint32_t(n2)) = (asFloat(Member(FVector, y, uint32_t(n2))) + 13.0f).bits;
        CFrame_SetPosition(w.btItemModel, frame + 0x30);
        Member(FVector, y, uint32_t(n2)) = (asFloat(Member(FVector, y, uint32_t(n2))) - 13.0f).bits;
        Float f2 = asFloat(*Pointer<uint32_t>(0x2a1c04));
        CFrame_SetScale2(w.btItemModel, f2, f2, f2);
        w.btTreasureScale = *Pointer<uint32_t>(0x2a1870);
        CCharacter_SetPosition(0x1ea1d20, frame + 0x30);
        CCharacter_SetRotation3(0x1ea1d20, 0.0f, 0.0f, 0.0f);
        btActStatus().motion = 42;
        itemOpenSmall().motionFrame = 0x41200000;
        itemOpenSmallFx().motionFrame = Float(10.0f).bits;
        w.btSmallBoxShown = 1;
        CCameraFollow_assign(kFollow, 0x1dc45e0);
        w.dunCamera = kFollow;
        CCameraFollow_FollowOff(w.dunCamera);
        autoCamTrial();
        w.btBoxStep++;
        return 0;
    }

    // void BtGetTreasureboxSmall_Init(int chara): a small treasure box opened. Its item (the floor's box's word);
    // with no room for it (CheckItemGet: 1 or 2, a message 0x48 or 0x51) the empty box's step (10, its height -20);
    // else the item's attachment volume, the item and volume kept (world.h: btItem, btItemCount, also the
    // attachment's), its model ("dun/item/main_data/" + its name + ".mds" / ".img"; with no name item 0x66) and the
    // box's model (0x27E7F0's names, by the character) and sound read into the allocator, the lid
    // turned back, step 0. Either way the battle paused, the event's message on and the auto camera's trial.
    DC_FUNCTION(0x1d1fc0, "BtGetTreasureboxSmall_Init__Fi", void, BtGetTreasureboxSmall_Init, (int chara))
    {
        Frame<0xf0> frame;
        World &w = world();
        // The battle paused, the event's message on, the event 0, step 0.
        Pointer<DngMap> nowDngMap(w.nowDngMap);
        int btBoxIndex = w.btBoxIndex;
        int unit = nowDngMap->treasureBoxes[int(nowDngMap->events[btBoxIndex].index)].unit;
        ResetMovePower();
        int itemGet = CDngStatusData_CheckItemGet(w.dunStatus, unit);
        if (itemGet)
        {
            SndSePlay(207, -1, 0);
            if (itemGet == 1)
                SetSystemMes(72, -1, 5, 0, 0, 0);
            if (itemGet == 2)
                SetSystemMes(81, -1, 5, 0, 0, 0);
            Pointer<DngMap> nowDngMap2(w.nowDngMap);
            int btBoxIndex2 = w.btBoxIndex;
            nowDngMap2->treasureBoxes[int(nowDngMap2->events[btBoxIndex2].index)].angle = Float(-20.0f).bits;
            SetMIniMapStatus(0);
            w.dunLockOn = -1;
            w.dunHudFlag3 = 1;
            w.dunHudFlag4 = 1;
            w.dunHudFlag2 = 1;
            w.dunHudFlag = 1;
            dngMessMan().pending = 0;
            Pointer<CDngStatusData>(w.dunStatus)->pickUpShown = 1;
            btActStatus().keepAnimated = 1;
            btActStatus().motion = 0;
            w.btBoxStep = 10;
            autoCamTrial();
            return;
        }
        int n = frame + 0x40;
        uint64_t n2 = *Pointer<uint64_t>(0x27e800);
        *Pointer<Quad>(n) = *Pointer<Quad>(0x27e7f0);
        *Pointer<uint64_t>(n + 16) = n2;
        int btBoxIndex3 = w.btBoxIndex;
        Pointer<DngMap>(w.nowDngMap)->events[btBoxIndex3].kind = -1;
        if (!*Pointer<uint32_t>((unit << 2) + 0x27e6cc))
            unit = 102;
        int createAttachVolume2 = createAttachVolume(unit, chara);
        at_104698(0x29c690 /* "get attach vol = %d\n" */);
        w.btItem = unit;
        w.btItemCount = createAttachVolume2;
        at_105568(frame + 0x60);
        strcat(frame + 0x60, *Pointer<uint32_t>((unit << 2) + 0x27e6cc));
        at_105568(frame + 0xa0);
        strcat(frame + 0x60, 0x29c6c8 /* ".mds" */);
        strcat(frame + 0xa0, 0x29c6d0 /* ".img" */);
        at_104698(0x29c6d8 /* "[%d]%s\n" */);
        at_104698(0x29c6d8 /* "[%d]%s\n" */);
        btCashBuffer().base = w.readBuffer;
        btCashBuffer().size = 280000;
        btCashBuffer().used = 0;
        StartReadBG();
        int n3 = btCashBuffer().base + (btCashBuffer().used << 4);
        w.btPickupModel = n3;
        LoadFileBG(frame + 0x60, n3, frame + 0xec);
        CDataAlloc2_1_Alloc(kAllocator, (((int(*Pointer<uint32_t>(frame + 0xec)) >> 6) + 1) << 6) >> 4);
        int n4 = btCashBuffer().base + (btCashBuffer().used << 4);
        w.btPickupImage = n4;
        LoadFileBG(frame + 0xa0, n4, frame + 0xec);
        CDataAlloc2_1_Alloc(kAllocator, (((int(*Pointer<uint32_t>(frame + 0xec)) >> 6) + 1) << 6) >> 4);
        int n5 = btCashBuffer().base + (btCashBuffer().used << 4);
        w.btPickupPack = n5;
        LoadFileBG(Pointer<BtGetTreasureboxSmallInitFrame>(frame + 0)->boxPacks[int8_t(Pointer<CDngStatusData>(w.dunStatus)->chara)], n5, frame + 0xec);
        CDataAlloc2_1_Alloc(kAllocator, (((int(*Pointer<uint32_t>(frame + 0xec)) >> 6) + 1) << 6) >> 4);
        SndSPSeLoadBG(2, btCashBuffer().base + (btCashBuffer().used << 4), frame + 0xec);
        CDataAlloc2_1_Alloc(kAllocator, (((int(*Pointer<uint32_t>(frame + 0xec)) >> 6) + 1) << 6) >> 4);
        CFrame_SetRotation(itemOpenSmall().model, 0.0f, 0.0f, 0.0f);
        dngMessMan().pending = 0;
        Pointer<CDngStatusData>(w.dunStatus)->pickUpShown = 1;
        btActStatus().keepAnimated = 1;
        btActStatus().motion = 0;
        w.btBoxStep = 0;
        autoCamTrial();
    }

    // void BtAtraGetShort_Init(): Atla found in the dungeon (the short version) starts. The allocator reset; the
    // player's model ("dun/mainchara/c01d_ex00.chr"), the sparkle ("dun/effect/saget.chr") and sound set 1 read into
    // it; the battle paused, the movement reset, the player's event flag on; the floor's box that held Atla kept
    // and cleared (-1), step 0, the event's message on. The sparkle, the box and the step left guest RAM
    // (world.h: btAtraShortEffect, btAtraShortRow, btAtraShortStep).
    DC_FUNCTION(0x1d2af0, "BtAtraGetShort_Init__Fv", void, BtAtraGetShort_Init, ())
    {
        Frame<0x20> frame;
        World &w = world();
        w.btAtraShortStarted = 1;
        btCashBuffer().base = w.readBuffer;
        btCashBuffer().size = 280000;
        btCashBuffer().used = 0;
        StartReadBG();
        int n = btCashBuffer().base + (btCashBuffer().used << 4);
        w.btPickupPack = n;
        LoadFileBG(0x29c5b0, n, frame + 0x1c);
        CDataAlloc2_1_Alloc(kAllocator, (((int(*Pointer<uint32_t>(frame + 0x1c)) >> 6) + 1) << 6) >> 4);
        int n2 = btCashBuffer().base + (btCashBuffer().used << 4);
        w.btAtraShortEffect = n2;
        LoadFileBG(0x29c6e0, n2, frame + 0x1c);
        CDataAlloc2_1_Alloc(kAllocator, (((int(*Pointer<uint32_t>(frame + 0x1c)) >> 6) + 1) << 6) >> 4);
        SndSPSeLoadBG(1, btCashBuffer().base + (btCashBuffer().used << 4), frame + 0x1c);
        CDataAlloc2_1_Alloc(kAllocator, (((int(*Pointer<uint32_t>(frame + 0x1c)) >> 6) + 1) << 6) >> 4);
        dngMessMan().pending = 0;
        ResetMovePower();
        Pointer<CDngStatusData>(w.dunStatus)->pickUpShown = 1;
        w.btAtraShortRow = w.btBoxIndex;
        w.btBoxIndex = -1;
        w.btAtraShortStep = 0;
        btActStatus().keepAnimated = 1;
    }

    // int BtGetTreasureboxBig_Loop(): one frame of a big treasure box opened in a dungeon, a step (gp - 0x6BD8):
    // 0 once the sounds and background are read: its texture and model, the player ("base2.cfg"); 1 the mini map
    // off, the switches on, the box's lid and body at the floor's box (its height -30), the item's model 13 above
    // and 5 back, turned and placed by its kind (gp - 0x6BCC: 0..3; kind 3 aims for twice the size), the
    // player there facing nowhere, the event 44, the lid's and body's motions from frame 10, the camera on the follow
    // camera, off; 2 the camera on the box's "cam"/"int" path, its sounds between the motion's frames 14 and 15, the
    // item growing to its size between frames 50 and 55, from frame 79 the event 45 and the item's message; 3 on OK
    // the box's textures dropped, the item given, the player back beside it, the event off, the battle paused, the
    // mini map back, the system message cleared, the camera back; 10 (an empty box) on OK the same, the box's
    // height back to 0. 1 once done, else 0. The item's size and its aim left guest RAM (world.h: btBigScale,
    // btBigTarget).
    DC_FUNCTION(0x1d1810, "BtGetTreasureboxBig_Loop__Fv", int, BtGetTreasureboxBig_Loop, ())
    {
        Frame<0x50> frame;
        World &w = world();
        int btBoxStep, n, btBigKind;
        Pointer<DngMap> nowDngMap, nowDngMap2;
        Float motionFrame, motionFrame2, f, f2, f3, f4;
        // The battle paused, the event's message off.
        btBoxStep = w.btBoxStep;
        if (btBoxStep == 10)
        {
            if (!CGamePad_Down(0x1cbc540, 96))
                return 0;
            ClearSystemMes();
            dngMessMan().pending = 1;
            Pointer<CDngStatusData>(w.dunStatus)->pickUpShown = 0;
            btActStatus().keepAnimated = 0;
            nowDngMap = Pointer<DngMap>(w.nowDngMap);
            nowDngMap->treasureBoxes[int(nowDngMap->events[w.btBoxIndex].index)].angle = 0;
            SetMIniMapStatus(1);
            w.dunHudFlag3 = 0;
            w.dunHudFlag4 = 0;
            w.dunHudFlag2 = 0;
            w.dunHudFlag = 0;
            return 1;
        }
        if (btBoxStep == 3)
        {
            setCameraPassData(itemOpenBigFx().mds, w.dunCamera, 0x29c680 /* "cam" */, 0x29c688 /* "int" */);
            if (!CGamePad_Down(0x1cbc540, 96))
                return 0;
            btActStatus().shadowOn = 1;
            CTextureManager_DeleteTextureBlock(0x1c75870, 28);
            CTextureManager_CleanUpTextureList(0x1c75870);
            CDngStatusData_GetItem(w.dunStatus, w.btBigItem, 0);
            CCameraFollow_FollowOn(w.dunCamera);
            sceVu0CopyVector(frame + 0x30, 0x1ea1d30);
            *Pointer<uint32_t>(frame + 0x38) = (asFloat(*Pointer<uint32_t>(frame + 0x38)) + 10.0f).bits;
            CCharacter_SetPosition(0x1ea1d20, frame + 0x30);
            CCharacter_SetRotation3(0x1ea1d20, 0.0f, asFloat(*Pointer<uint32_t>(0x2a1d58)), 0.0f);
            btActStatus().motion = 0;
            dngMessMan().pending = 1;
            Pointer<CDngStatusData>(w.dunStatus)->pickUpShown = 0;
            SetMIniMapStatus(1);
            w.dunHudFlag3 = 0;
            w.dunHudFlag4 = 0;
            w.dunHudFlag2 = 0;
            w.dunHudFlag = 0;
            w.btBigBoxShown = 0;
            btActStatus().keepAnimated = 0;
            ClearSystemMes();
            w.dunCamera = 0x1dc45e0;
            return 1;
        }
        if (btBoxStep == 2)
        {
            setCameraPassData(itemOpenBigFx().mds, w.dunCamera, 0x29c680 /* "cam" */, 0x29c688 /* "int" */);
            motionFrame = asFloat(itemOpenBigFx().motionFrame);
            if (motionFrame > 14.0f && motionFrame < 15.0f)
            {
                SndSePlay(206, -1, 0);
                SndSPSePlay(2, -1);
            }
            motionFrame2 = asFloat(itemOpenBigFx().motionFrame);
            if (motionFrame2 > 50.0f && motionFrame2 <= 55.0f)
            {
                f = asFloat(w.btBigTarget) / 5.0f * (motionFrame2 - 50.0f);
                w.btBigScale = f.bits;
                CFrame_SetScale2(w.btItemModel, f, f, f);
            }
            if (asFloat(itemOpenBigFx().motionFrame) < 79.0f)
                return 0;
            w.btBigBoxShown = 2;
            btActStatus().motion = 45;
            w.btBoxStep++;
            ItemGetMes(w.btBigItem, -1, 40, 1);
            return 0;
        }
        if (btBoxStep != 1)
        {
            if (btBoxStep)
                return 0;
            if (!SndSPSeSyncBG() && !ReadBGSync())
            {
                SetTempTexture(28, w.btPickupImage);
                w.btItemModel = LoadMDSFile2(w.btPickupModel, kAllocator, 0, 0, 0);
                CCharacter_LoadPackData(0x1ea1d20, w.btPickupPack, 0x29c670 /* "base2.cfg" */, kAllocator, kAllocator);
                btActStatus().shadowOn = 0;
                w.btBoxStep++;
            }
            autoCamTrial();
            return 0;
        }
        SetMIniMapStatus(0);
        w.dunLockOn = -1;
        w.dunHudFlag3 = 1;
        w.dunHudFlag4 = 1;
        w.dunHudFlag2 = 1;
        w.dunHudFlag = 1;
        nowDngMap2 = Pointer<DngMap>(w.nowDngMap);
        n = nowDngMap2->events[w.btBoxIndex].index << 6;
        sceVu0CopyVector(frame + 0x30, nowDngMap2.address + n + 46704);
        Pointer<DngMap>(n + w.nowDngMap)->treasureBoxes[0].angle = Float(-30.0f).bits;
        Pointer<DngMap>(n + w.nowDngMap)->treasureBoxes[0].closed = 0;
        CFrame_SetPosition(itemOpenBig().model, frame + 0x30);
        CFrame_SetPosition(itemOpenBigFx().mds, frame + 0x30);
        CFrame_SetRotation(itemOpenBigFx().mds, 0.0f, 0.0f, 0.0f);
        sceVu0CopyVector(frame + 0x40, frame + 0x30);
        *Pointer<uint32_t>(frame + 0x40) = (asFloat(*Pointer<uint32_t>(frame + 0x40)) - 5.0f).bits;
        *Pointer<uint32_t>(frame + 0x44) = (asFloat(*Pointer<uint32_t>(frame + 0x44)) + 13.0f).bits;
        btBigKind = w.btBigKind;
        if (btBigKind == 3)
        {
            CFrame_SetRotation(w.btItemModel, 0.0f, asFloat(*Pointer<uint32_t>(0x2a1c48)), 0.0f);
            *Pointer<uint32_t>(frame + 0x40) = (asFloat(*Pointer<uint32_t>(frame + 0x40)) + 3.5f).bits;
            CFrame_SetPosition(w.btItemModel, frame + 0x40);
            w.btBigTarget = Float(2.0f).bits;
        }
        else
        {
            if (btBigKind == 2)
            {
                CFrame_SetRotation(w.btItemModel, asFloat(*Pointer<uint32_t>(0x2a1d54)), asFloat(*Pointer<uint32_t>(0x2a1c34)), 0.0f);
                *Pointer<uint32_t>(frame + 0x40) = (asFloat(*Pointer<uint32_t>(frame + 0x40)) + 2.5f).bits;
                CFrame_SetPosition(w.btItemModel, frame + 0x40);
            }
            else if (btBigKind == 1)
            {
                f2 = asFloat(*Pointer<uint32_t>(0x2a1d54));
                CFrame_SetRotation(w.btItemModel, f2, f2, 0.0f);
                *Pointer<uint32_t>(frame + 0x40) = (asFloat(*Pointer<uint32_t>(frame + 0x40)) + 3.5f).bits;
                CFrame_SetPosition(w.btItemModel, frame + 0x40);
            }
            else
            {
                if (btBigKind)
                    goto L1;
                f3 = asFloat(*Pointer<uint32_t>(0x2a18b8));
                CFrame_SetRotation(w.btItemModel, f3, 0.0f, f3);
                CFrame_SetPosition(w.btItemModel, frame + 0x40);
            }
            w.btBigTarget = Float(1.0f).bits;
        }
    L1:
        f4 = asFloat(*Pointer<uint32_t>(0x2a1c04));
        CFrame_SetScale2(w.btItemModel, f4, f4, f4);
        w.btBigScale = *Pointer<uint32_t>(0x2a1870);
        CCharacter_SetPosition(0x1ea1d20, frame + 0x30);
        CCharacter_SetRotation3(0x1ea1d20, 0.0f, 0.0f, 0.0f);
        btActStatus().motion = 44;
        itemOpenBig().word88 = 0x41200000;
        itemOpenBigFx().motionFrame = Float(10.0f).bits;
        w.btBigBoxShown = 1;
        CCameraFollow_assign(kFollow, 0x1dc45e0);
        w.dunCamera = kFollow;
        CCameraFollow_FollowOff(w.dunCamera);
        autoCamTrial();
        w.btBoxStep++;
        return 0;
    }

    // void BtGetTreasureboxBig_Init(): a big treasure box opened. Its item (the floor's box's word); with no room
    // for a weapon (CheckWeaponRot 10 or more: a sound, the message 0x49 + CheckWeaponUser) the empty box's step
    // (10, its height -20, the mini map off). Else (the item 0x12F becomes 0x130 once PlayerAllItemCheck says so)
    // its kind by CheckWeaponUser (1: 1, 5: 2, 3: 3, else 0), the item kept, the box's word -1, its model and image
    // ("BtGetItemNamePath") read into the allocator over readBuffer's buffer, the player's box pack (0x27E7D0's
    // names, by the character) and the box's sounds (SndSPSeLoadBG 2), the lid turned back, step 0. Either way the
    // battle paused, the event's message on and the auto camera's trial. The step, the item, its kind and the three
    // files left guest RAM (world.h: btBoxStep, btBigItem, btBigKind, btPickup...).
    DC_FUNCTION(0x1d13f0, "BtGetTreasureboxBig_Init__Fv", void, BtGetTreasureboxBig_Init, ())
    {
        Frame<0xd0> frame;
        World &w = world();
        // The battle paused, the event's message on, the event 0.
        Pointer<DngMap> nowDngMap(w.nowDngMap);
        int unit = nowDngMap->treasureBoxes[int(nowDngMap->events[w.btBoxIndex].index)].unit;
        ResetMovePower();
        if (CDngStatusData_CheckWeaponRot(w.dunStatus, unit) >= 10)
        {
            SndSePlay(206, -1, 0);
            SetSystemMes(CDngStatusData_CheckWeaponUser(w.dunStatus, unit) + 73, -1, 5, 0, 0, 0);
            Pointer<DngMap> nowDngMap2(w.nowDngMap);
            nowDngMap2->treasureBoxes[int(nowDngMap2->events[w.btBoxIndex].index)].angle = Float(-20.0f).bits;
            SetMIniMapStatus(0);
            w.dunLockOn = -1;
            w.dunHudFlag3 = 1;
            w.dunHudFlag4 = 1;
            w.dunHudFlag2 = 1;
            w.dunHudFlag = 1;
            dngMessMan().pending = 0;
            Pointer<CDngStatusData>(w.dunStatus)->pickUpShown = 1;
            btActStatus().motion = 0;
            btActStatus().keepAnimated = 1;
            w.btBoxStep = 10;
            autoCamTrial();
            return;
        }
        if (unit == 303 && PlayerAllItemCheck(303))
            unit = 304;
        w.btBigKind = 0;
        if (CDngStatusData_CheckWeaponUser(w.dunStatus, unit) == 1)
            w.btBigKind = 1;
        if (CDngStatusData_CheckWeaponUser(w.dunStatus, unit) == 5)
            w.btBigKind = 2;
        if (CDngStatusData_CheckWeaponUser(w.dunStatus, unit) == 3)
            w.btBigKind = 3;
        int n = frame + 0x20;
        uint64_t n2 = *Pointer<uint64_t>(0x27e7e0);
        *Pointer<Quad>(n) = *Pointer<Quad>(0x27e7d0);
        *Pointer<uint64_t>(n + 16) = n2;
        w.btBigItem = unit;
        Pointer<DngMap>(w.nowDngMap)->events[w.btBoxIndex].kind = -1;
        BtGetItemNamePath(frame + 0x40, frame + 0x80, unit);
        btCashBuffer().base = w.readBuffer;
        btCashBuffer().size = 280000;
        btCashBuffer().used = 0;
        StartReadBG();
        int n3 = btCashBuffer().base + (btCashBuffer().used << 4);
        w.btPickupModel = n3;
        LoadFileBG(frame + 0x40, n3, frame + 0xcc);
        CDataAlloc2_1_Alloc(kAllocator, (((int(*Pointer<uint32_t>(frame + 0xcc)) >> 6) + 1) << 6) >> 4);
        int n4 = btCashBuffer().base + (btCashBuffer().used << 4);
        w.btPickupImage = n4;
        LoadFileBG(frame + 0x80, n4, frame + 0xcc);
        CDataAlloc2_1_Alloc(kAllocator, (((int(*Pointer<uint32_t>(frame + 0xcc)) >> 6) + 1) << 6) >> 4);
        int n5 = btCashBuffer().base + (btCashBuffer().used << 4);
        w.btPickupPack = n5;
        LoadFileBG(Pointer<BtGetTreasureboxBigInitFrame>(frame + 0)->boxPacks[int8_t(Pointer<CDngStatusData>(w.dunStatus)->chara)], n5, frame + 0xcc);
        CDataAlloc2_1_Alloc(kAllocator, (((int(*Pointer<uint32_t>(frame + 0xcc)) >> 6) + 1) << 6) >> 4);
        SndSPSeLoadBG(2, btCashBuffer().base + (btCashBuffer().used << 4), frame + 0xcc);
        CDataAlloc2_1_Alloc(kAllocator, (((int(*Pointer<uint32_t>(frame + 0xcc)) >> 6) + 1) << 6) >> 4);
        CFrame_SetRotation(itemOpenBig().model, 0.0f, 0.0f, 0.0f);
        dngMessMan().pending = 0;
        Pointer<CDngStatusData>(w.dunStatus)->pickUpShown = 1;
        btActStatus().motion = 0;
        btActStatus().keepAnimated = 1;
        w.btBoxStep = 0;
        autoCamTrial();
    }

    // void selectChrUnit(int chara, int weapon): the dungeon's character change: the character's and its weapon's
    // files (BtGetWeaponNamePath3, LoadFile, waiting on the loading screen), the character (LoadChara2), the weapon's
    // attachments, effect and colour, the voices, the active item's icon (LoadFileMenuData, SetTempTexture:
    // btItemIconLoaded set), the active character (dunSelectChara) and its life. It waits: DC_WAITS.
    DC_ROUTINE(0x1d1030, "selectChrUnit__Fii", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x1d106c: goto L1d106c;
        case 0x1d10b0: goto L1d10b0;
        case 0x1d10b8: goto L1d10b8;
        case 0x1d1100: goto L1d1100;
        case 0x1d1118: goto L1d1118;
        case 0x1d1154: goto L1d1154;
        case 0x1d116c: goto L1d116c;
        case 0x1d1180: goto L1d1180;
        case 0x1d11b4: goto L1d11b4;
        case 0x1d11c8: goto L1d11c8;
        case 0x1d11fc: goto L1d11fc;
        case 0x1d1210: goto L1d1210;
        case 0x1d1218: goto L1d1218;
        case 0x1d1238: goto L1d1238;
        case 0x1d1244: goto L1d1244;
        case 0x1d1258: goto L1d1258;
        case 0x1d1274: goto L1d1274;
        case 0x1d128c: goto L1d128c;
        case 0x1d12a0: goto L1d12a0;
        case 0x1d12a8: goto L1d12a8;
        case 0x1d12bc: goto L1d12bc;
        case 0x1d12d0: goto L1d12d0;
        case 0x1d12f8: goto L1d12f8;
        case 0x1d1300: goto L1d1300;
        case 0x1d1310: goto L1d1310;
        case 0x1d1324: goto L1d1324;
        case 0x1d132c: goto L1d132c;
        case 0x1d133c: goto L1d133c;
        case 0x1d1358: goto L1d1358;
        default: break;
        }
        call.open(0x1a0, saves);
        r[18] = r[4];
        r[16] = r[5];
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, world().dunStatus)));
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x29c518;
        r[6] = r[18];
        if (call.callGuest(8, 0x104698, 0x1d106c)) // printf
            return;
    L1d106c:
        r[3].ud[0] = sx(world().dunStatus);
        r[4].ud[0] = sx(r[3].uw[0] + 0x4);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[3].uw[0])));
        if (r[18].ud[0] == r[3].ud[0])
        {
            if (r[16].ud[0] == 0)
                goto L1d1378;
        }
        DC_MEMBER(CDngStatusData, chara, call.ram, r[4].uw[0]) = static_cast<uint8_t>(r[18].uw[0]);
        r[17].ud[0] = sx(r[18].uw[0] << 2);
        r[2].ud[0] = 0x280000;
        r[2].ud[0] = sx(0x27e7b0u + r[17].uw[0]);
        r[4].ud[0] = sx(word(call, r[2].uw[0]));
        r[5].ud[0] = sx(world().readBuffer);
        r[6].ud[0] = sx(call.sp() + 0x19c);
        if (call.callGuest(8, 0x13f360, 0x1d10b0)) // LoadFile
            return;
    L1d10b0:
        if (call.callGuest(8, 0x153f70, 0x1d10b8)) // wait_now_loading_vsync
            return;
    L1d10b8:
        DC_MEMBER(FileSize, size, call.ram, call.sp() + 0x19c) = ((static_cast<uint32_t>(static_cast<int32_t>(DC_MEMBER(FileSize, size, call.ram, call.sp() + 0x19c)) >> 6) + 0x1) << 6) >> 2;
        r[3].ud[0] = sx(DC_MEMBER(FileSize, size, call.ram, call.sp() + 0x19c) << 2);
        r[16].ud[0] = sx(world().readBuffer + r[3].uw[0]);
        r[2].ud[0] = 0x280000;
        r[2].ud[0] = 0x27e790;
        r[17].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        r[6].ud[0] = sx(word(call, r[17].uw[0]));
        r[4].ud[0] = sx(call.sp() + 0x50);
        r[5].ud[0] = sx(call.sp() + 0x110);
        if (call.callGuest(8, 0x1b73b0, 0x1d1100)) // BtGetWeaponNamePath3
            return;
    L1d1100:
        r[2].ud[0] = sx(word(call, r[17].uw[0]));
        r[6].ud[0] = sx(r[2].uw[0] + 0x1);
        r[4].ud[0] = sx(call.sp() + 0x90);
        r[5].ud[0] = sx(call.sp() + 0x110);
        if (call.callGuest(8, 0x1b73b0, 0x1d1118)) // BtGetWeaponNamePath3
            return;
    L1d1118:
        r[3].ud[0] = sx(world().dunStatus);
        r[2].ud[0] = 0xaa8;
        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[18].uw[0], r[2].uw[0]);
        r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_ELEMENT(CDngStatusData, weaponSlots, call.ram, (r[18].uw[0] + r[3].uw[0]) + 0x4340)));
        r[2].ud[0] = sx((((r[3].uw[0] << 5) - r[3].uw[0]) << 3) + r[4].uw[0]);
        r[6].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(WeaponHave, weaponId, call.ram, r[2].uw[0] + 0x450c)));
        r[4].ud[0] = sx(call.sp() + 0xd0);
        r[5].ud[0] = sx(call.sp() + 0x110);
        if (call.callGuest(8, 0x1b73b0, 0x1d1154)) // BtGetWeaponNamePath3
            return;
    L1d1154:
        r[4].ud[0] = sx(call.sp() + 0x110);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29c530;
        r[6].ud[0] = sx(call.sp() + 0x50);
        if (call.callGuest(8, 0x105058, 0x1d116c)) // sprintf
            return;
    L1d116c:
        r[4].ud[0] = sx(call.sp() + 0x110);
        r[5] = r[16];
        r[6].ud[0] = sx(call.sp() + 0x19c);
        if (call.callGuest(8, 0x13f360, 0x1d1180)) // LoadFile
            return;
    L1d1180:
        r[2].ud[0] = sx((((static_cast<uint32_t>(static_cast<int32_t>(DC_MEMBER(FileSize, size, call.ram, call.sp() + 0x19c)) >> 6) + 0x1) << 6) >> 2) << 2);
        r[17].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
        r[4].ud[0] = sx(call.sp() + 0x110);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29c530;
        r[6].ud[0] = sx(call.sp() + 0x90);
        if (call.callGuest(8, 0x105058, 0x1d11b4)) // sprintf
            return;
    L1d11b4:
        r[4].ud[0] = sx(call.sp() + 0x110);
        r[5] = r[17];
        r[6] = {};
        if (call.callGuest(8, 0x13f360, 0x1d11c8)) // LoadFile
            return;
    L1d11c8:
        r[2].ud[0] = sx((((static_cast<uint32_t>(static_cast<int32_t>(DC_MEMBER(FileSize, size, call.ram, call.sp() + 0x19c)) >> 6) + 0x1) << 6) >> 2) << 2);
        r[19].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
        r[4].ud[0] = sx(call.sp() + 0x110);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29c530;
        r[6].ud[0] = sx(call.sp() + 0xd0);
        if (call.callGuest(8, 0x105058, 0x1d11fc)) // sprintf
            return;
    L1d11fc:
        r[4].ud[0] = sx(call.sp() + 0x110);
        r[5] = r[19];
        r[6] = {};
        if (call.callGuest(8, 0x13f360, 0x1d1210)) // LoadFile
            return;
    L1d1210:
        if (call.callGuest(8, 0x153f70, 0x1d1218)) // wait_now_loading_vsync
            return;
    L1d1218:
        r[4] = r[18];
        r[5] = {};
        r[6].ud[0] = sx(world().readBuffer);
        r[7] = r[16];
        r[8] = r[17];
        r[9] = r[19];
        if (call.callGuest(8, 0x1dba3c0, 0x1d1238)) // LoadChara2
            return;
    L1d1238:
        r[4].ud[0] = sx(world().nowWeaponHave);
        if (call.callGuest(8, 0x225aa0, 0x1d1244)) // SetWeaponAttachStatus
            return;
    L1d1244:
        r[2].ud[0] = sx(world().nowWeaponHave);
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(WeaponHave, element, call.ram, r[2].uw[0])));
        r[4] = r[18];
        if (call.callGuest(8, 0x1dba060, 0x1d1258)) // Get_Main_EffectPtr
            return;
    L1d1258:
        r[16] = r[2];
        r[4].ud[0] = sx(call.sp() + 0x150);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29c550;
        r[6] = r[16];
        if (call.callGuest(8, 0x105058, 0x1d1274)) // sprintf
            return;
    L1d1274:
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x29c570;
        r[5] = r[18];
        r[6].ud[0] = sx(call.sp() + 0x150);
        if (call.callGuest(8, 0x104698, 0x1d128c)) // printf
            return;
    L1d128c:
        r[4].ud[0] = sx(call.sp() + 0x150);
        r[5].ud[0] = sx(world().readBuffer);
        r[6].ud[0] = sx(call.sp() + 0x19c);
        if (call.callGuest(8, 0x13f360, 0x1d12a0)) // LoadFile
            return;
    L1d12a0:
        if (call.callGuest(8, 0x153f70, 0x1d12a8)) // wait_now_loading_vsync
            return;
    L1d12a8:
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x29c580;
        r[5].ud[0] = sx(DC_MEMBER(FileSize, size, call.ram, call.sp() + 0x19c));
        if (call.callGuest(8, 0x104698, 0x1d12bc)) // printf
            return;
    L1d12bc:
        r[4] = r[16];
        r[5].ud[0] = sx(world().readBuffer);
        r[6] = {};
        if (call.callGuest(8, 0x1dba230, 0x1d12d0)) // MainChara_Effect
            return;
    L1d12d0:
        r[3].ud[0] = sx(world().dunPlayerChara);
        r[2].ud[0] = 0x1e60000;
        r[4].ud[0] = 0x1e58f40;
        r[5].ud[0] = sx(DC_FIELD(CCharacter, rootFrame, call.ram, r[3].uw[0]));
        r[2].ud[0] = 0x2a0000;
        r[6].ud[0] = 0x29c590;
        r[2].ud[0] = 0x2a0000;
        r[7].ud[0] = 0x29c598;
        if (call.callGuest(8, 0x1d65c0, 0x1d12f8)) // CWeaponEffect::InitSet
            return;
    L1d12f8:
        if (call.callGuest(8, 0x1db9e00, 0x1d1300)) // SetWeaponColor
            return;
    L1d1300:
        r[2].ud[0] = sx(world().dunStatus);
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[2].uw[0])));
        if (call.callGuest(8, 0x15b3f0, 0x1d1310)) // SndVoiceLoad
            return;
    L1d1310:
        r[5].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x29c5a0;
        if (call.callGuest(8, 0x22bb40, 0x1d1324)) // LoadFileMenuData
            return;
    L1d1324:
        if (call.callGuest(8, 0x153f70, 0x1d132c)) // wait_now_loading_vsync
            return;
    L1d132c:
        r[5].ud[0] = sx(world().readBuffer);
        r[4].ud[0] = 0x28;
        if (call.callGuest(8, 0x1dabff0, 0x1d133c)) // SetTempTexture
            return;
    L1d133c:
        w.btItemIconLoaded = 1;
        r[4].ud[0] = sx(world().dunStatus);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[4].uw[0])));
        world().dunSelectChara = r[2].uw[0];
        if (call.callGuest(8, 0x1be890, 0x1d1358)) // CUserStatus::CheckLife
            return;
    L1d1358:
        if (r[2].ud[0] == 0)
        {
            r[5].ud[0] = sx(world().dunStatus);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[5].uw[0])));
            r[4].ud[0] = 1;
            r[3].ud[0] = sx((r[3].uw[0] << 1) + r[5].uw[0]);
            DC_ELEMENT(CDngStatusData, hp, call.ram, r[3].uw[0] + 0x12) = static_cast<uint16_t>(r[4].uw[0]);
        }
    L1d1378:
        call.close(0x1a0, saves);
    }
    DC_RESUMES(0x1d1030, 0x1d106c, 0x1d10b0, 0x1d10b8, 0x1d1100, 0x1d1118, 0x1d1154, 0x1d116c, 0x1d1180, 0x1d11b4,
               0x1d11c8, 0x1d11fc, 0x1d1210, 0x1d1218, 0x1d1238, 0x1d1244, 0x1d1258, 0x1d1274, 0x1d128c, 0x1d12a0,
               0x1d12a8, 0x1d12bc, 0x1d12d0, 0x1d12f8, 0x1d1300, 0x1d1310, 0x1d1324, 0x1d132c, 0x1d133c, 0x1d1358);
    DC_WAITS(0x1d1030);

    // void LoadActiveItemIcon(): the active item's icon read (LoadFileMenuData, waiting on the loading screen) and set
    // as the temporary texture 0x28; btItemIconLoaded set. It waits: DC_WAITS.
    DC_ROUTINE(0x1d13a0, "LoadActiveItemIcon__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1d13bc: goto L1d13bc;
        case 0x1d13c4: goto L1d13c4;
        case 0x1d13d4: goto L1d13d4;
        default: break;
        }
        call.open(0x10, saves);
        r[5].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x29c5a0;
        if (call.callGuest(8, 0x22bb40, 0x1d13bc)) // LoadFileMenuData
            return;
    L1d13bc:
        if (call.callGuest(8, 0x153f70, 0x1d13c4)) // wait_now_loading_vsync
            return;
    L1d13c4:
        r[5].ud[0] = sx(world().readBuffer);
        r[4].ud[0] = 0x28;
        if (call.callGuest(8, 0x1dabff0, 0x1d13d4)) // SetTempTexture
            return;
    L1d13d4:
        r[3].ud[0] = 1;
        w.btItemIconLoaded = r[3].uw[0];
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1d13a0, 0x1d13bc, 0x1d13c4, 0x1d13d4);
    DC_WAITS(0x1d13a0);

    // void BtSetActiveItemModel(unsigned *): the active items' models loaded (waits for the load).
    DC_ROUTINE(0x1d3ed0, "BtSetActiveItemModel__FPUi", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x80}, {23, 0x70}, {22, 0x60}, {21, 0x50},
                                                                    {20, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x1d3f3c: goto L1d3f3c;
        case 0x1d3f50: goto L1d3f50;
        case 0x1d3f58: goto L1d3f58;
        case 0x1d3f8c: goto L1d3f8c;
        case 0x1d3f94: goto L1d3f94;
        case 0x1d3fc4: goto L1d3fc4;
        case 0x1d3ffc: goto L1d3ffc;
        case 0x1d401c: goto L1d401c;
        case 0x1d3f10: goto L1d3f10;
        default: break;
        }
        call.open(0x120, saves);
        r[16] = r[4];
        r[3].ud[0] = sx(world().dunStatus);
        r[19].ud[0] = sx(r[3].uw[0] + 0x4360);
        r[17] = {};
        goto L1d4044;
        for (;;)
        {
        L1d3f10:
            r[20].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, slotItems, call.ram, ((r[17].uw[0] << 1) + r[19].uw[0]) + 0x2)));
            r[3].ud[0] = sx(0xffffffff);
            if (r[20].ud[0] != r[3].ud[0])
            {
                r[4].ud[0] = sx(call.sp() + 0x90);
                r[5].ud[0] = sx(call.sp() + 0xd0);
                r[6] = r[20];
                if (call.callGuest(8, 0x1b7120, 0x1d3f3c)) // BtGetItemNamePath
                    return;
            L1d3f3c:
                r[4].ud[0] = sx(call.sp() + 0x90);
                r[5] = r[16];
                r[6].ud[0] = sx(call.sp() + 0x118);
                if (call.callGuest(8, 0x13f360, 0x1d3f50)) // LoadFile
                    return;
            L1d3f50:
                if (call.callGuest(8, 0x153f70, 0x1d3f58)) // wait_now_loading_vsync
                    return;
            L1d3f58:
                r[2].ud[0] = sx(((static_cast<uint32_t>(static_cast<int32_t>(DC_MEMBER(FileSize, size, call.ram, call.sp() + 0x118)) >> 6) + 0x1) << 6) >> 2);
                DC_MEMBER(FileSize, size, call.ram, call.sp() + 0x118) = r[2].uw[0];
                r[2].ud[0] = sx(DC_MEMBER(FileSize, size, call.ram, call.sp() + 0x118) << 2);
                r[5].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
                r[4].ud[0] = sx(call.sp() + 0xd0);
                r[6].ud[0] = sx(call.sp() + 0x11c);
                if (call.callGuest(8, 0x13f360, 0x1d3f8c)) // LoadFile
                    return;
            L1d3f8c:
                if (call.callGuest(8, 0x153f70, 0x1d3f94)) // wait_now_loading_vsync
                    return;
            L1d3f94:
                r[22].ud[0] = sx(r[17].uw[0] << 2);
                r[2].ud[0] = 0x1ec0000;
                r[21].ud[0] = sx(0x1ec7888u + r[22].uw[0]);
                r[5].ud[0] = sx(DC_ELEMENT(ActiveItem, slotModels, call.ram, r[21].uw[0]));
                r[2].ud[0] = sx(0xffffffff);
                if (r[5].ud[0] != r[2].ud[0])
                {
                    r[1].ud[0] = 0x1ec0000;
                    r[4].ud[0] = sx(activeItem(call.ram).modelMan);
                    if (call.callGuest(8, 0x1d4770, 0x1d3fc4)) // CMainItemModel::DeleteModel
                        return;
                L1d3fc4:
                    r[2].ud[0] = sx(0xffffffff);
                    DC_ELEMENT(ActiveItem, slotModels, call.ram, r[21].uw[0]) = r[2].uw[0];
                }
                r[18].ud[0] = sx(DC_MEMBER(FileSize, size, call.ram, call.sp() + 0x11c));
                r[23].ud[0] = sx(r[16].uw[0] + (DC_MEMBER(FileSize, size, call.ram, call.sp() + 0x118) << 2));
                r[5].ud[0] = sx(DC_ELEMENT(ActiveItem, slotModels, call.ram, r[21].uw[0]));
                r[2].ud[0] = sx(0xffffffff);
                if (r[5].ud[0] != r[2].ud[0])
                {
                    r[1].ud[0] = 0x1ec0000;
                    r[4].ud[0] = sx(activeItem(call.ram).modelMan);
                    if (call.callGuest(8, 0x1d4770, 0x1d3ffc)) // CMainItemModel::DeleteModel
                        return;
                }
            L1d3ffc:
                r[1].ud[0] = 0x1ec0000;
                r[4].ud[0] = sx(activeItem(call.ram).modelMan);
                r[5] = r[20];
                r[6] = r[16];
                r[7] = r[23];
                r[8] = r[18];
                if (call.callGuest(8, 0x1d45e0, 0x1d401c)) // CMainItemModel::SetCashModel
                    return;
            L1d401c:
                DC_ELEMENT(ActiveItem, slotModels, call.ram, r[21].uw[0]) = r[2].uw[0];
                r[3].ud[0] = 0x1ec0000;
                r[3].ud[0] = sx(0x1ec7898u + r[22].uw[0]);
                DC_ELEMENT(ActiveItem, slotFlags, call.ram, r[3].uw[0]) = 0;
                r[3].ud[0] = 0x1ec0000;
                r[3].ud[0] = sx(0x1ec7878u + r[22].uw[0]);
                DC_ELEMENT(ActiveItem, itemIds, call.ram, r[3].uw[0]) = r[20].uw[0];
            }
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        L1d4044:
            r[3].ud[0] = sd(r[17].ud[0]) < 3 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1d3f10))
                return;
        }
        call.close(0x120, saves);
    }
    DC_RESUMES(0x1d3ed0, 0x1d3f3c, 0x1d3f50, 0x1d3f58, 0x1d3f8c, 0x1d3f94, 0x1d3fc4, 0x1d3ffc, 0x1d401c, 0x1d3f10);
    DC_WAITS(0x1d3ed0);

    // int checkItemUsed(int): whether an item can be used on the active character now.
    DC_FUNCTION(0x1d5580, "checkItemUsed__Fi", int, checkItemUsed, (int a0))
    {
        World &w = world();
        Pointer<CDngStatusData> dunStatus(w.dunStatus);
        int chara = int8_t(dunStatus->chara);
        Pointer<CDngStatusData> dngStatusData((chara << 2) + dunStatus.address);
        Float water = asFloat(dngStatusData->water[0]);
        Float waterMax = asFloat(dngStatusData->waterMax[0]);
        Pointer<CDngStatusData> dngStatusData2((chara << 1) + dunStatus.address);
        int hp = int16_t(dngStatusData2->hp[0]);
        int hpMax = int16_t(dngStatusData2->hpMax[0]);
        int statusErrors = dngStatusData->statusErrors[0];
        int slotItems = int16_t(dunStatus->slotItems[a0]);
        if (slotItems == -1)
            return 0;
        if (slotItems == 170 || slotItems == 155 || slotItems == 149 || slotItems == 148)
        {
            if (int16_t(hp) >= int16_t(hpMax))
                return 0;
            return 1;
        }
        if (slotItems == 154)
        {
            if (!(statusErrors & 116))
                return 0;
            return 1;
        }
        if (slotItems == 153)
        {
            if (!(statusErrors & 64))
                return 0;
            return 1;
        }
        if (slotItems == 151)
        {
            if (!(statusErrors & 16))
                return 0;
            return 1;
        }
        if (slotItems != 147 && slotItems != 146 && slotItems != 145)
            return 1;
        if (asFloat(*Pointer<uint32_t>(0x2a1d0c)) + water < waterMax)
            return 1;
        return 0;
    }

    // void usedActiveItem(CUserStatus *, int): an active item used: its life, water or ailment cure.
    DC_FUNCTION(0x1d56f0, "usedActiveItem__FP11CUserStatusi", void, usedActiveItem, (Pointer<CDngStatusData> a0, int a1))
    {
        World &w = world();
        int chara = int8_t(a0->chara);
        if (a1 == 170)
        {
            CUserStatus_AddNowLife(a0, chara, 200, 100.0f);
            CUserStatus_AddDrink(a0, int8_t(a0->chara), -20, 5.0f);
            return;
        }
        int n = a1 - 81;
        int n2 = ((n << 2) + n) << 2;
        int n3 = n2 + 0x27d0a8;
        if (int16_t(Member(UseItemData, kind, uint32_t(n3))) & 4)
        {
            int n4 = 0;
            int n5 = n2 + 0x27d0a4;
            if (Member(UseItemData, effects, uint32_t(n5)) & 64)
            {
                CUserStatus_AddNowLife(a0, chara, int16_t(Member(UseItemData, amounts[0], uint32_t(n2 + 0x27d0aa))), 100.0f);
                n4 = 1;
            }
            if (Member(UseItemData, effects, uint32_t(n5)) & 128)
                CUserStatus_AddDrink(a0, int8_t(a0->chara), int16_t(Element(UseItemData, amounts, uint32_t((n4 << 1) + (n2 + 0x27d0aa)))), 5.0f);
        }
        if (!(int16_t(Member(UseItemData, kind, uint32_t(n3))) & 1))
            return;
        int n6 = n2 + 0x27d0a4;
        if (Member(UseItemData, effects, uint32_t(n6)) & 4096)
        {
            BtSetStatusErr(8);
            SndSePlay(111, -1, 0);
        }
        if (Member(UseItemData, effects, uint32_t(n6)) & 0x20000)
        {
            Pointer<CDngStatusData> dngStatusData((chara << 2) + w.dunStatus);
            int n7 = dngStatusData.address + 17096;
            if (dngStatusData->statusErrors[0] & 64)
                Element(CDngStatusData, statusErrors, uint32_t(n7)) = 0;
        }
        if (Member(UseItemData, effects, uint32_t(n6)) & 32768)
        {
            Pointer<CDngStatusData> dngStatusData2((chara << 2) + w.dunStatus);
            int n8 = dngStatusData2.address + 17096;
            if (dngStatusData2->statusErrors[0] & 16)
                Element(CDngStatusData, statusErrors, uint32_t(n8)) = 0;
        }
        if (!(Member(UseItemData, effects, uint32_t(n6)) & 0x3c000))
            return;
        Pointer<CDngStatusData> dngStatusData3((chara << 2) + w.dunStatus);
        int n9 = dngStatusData3.address + 17096;
        int statusErrors = dngStatusData3->statusErrors[0];
        if (!statusErrors && statusErrors == 8)
            return;
        Element(CDngStatusData, statusErrors, uint32_t(n9)) = 0;
    }

    // GetWeaponData(int): it calls GetItemTypeInfo.
    DC_FUNCTION(0x1d0f50, "GetWeaponData__Fi", int, GetWeaponData, (int a0))
    {
        Frame<0x20> frame;
        int itemTypeInfo = GetItemTypeInfo(a0, frame + 0x1c);
        if (int8_t(*Pointer<uint8_t>(frame + 0x1c)) == 2 && itemTypeInfo >= 0)
            return (((((itemTypeInfo << 3) + itemTypeInfo) << 1) + itemTypeInfo) << 2) + 0x27a6c0;
        return 0;
    }

    // GetCommonItemDataMsg(int): it calls GetCommonItemInfo.
    DC_FUNCTION(0x1d0fc0, "GetCommonItemDataMsg__Fi", int, GetCommonItemDataMsg, (int a0))
    {
        Pointer<ItemInfo> commonItemInfo(GetCommonItemInfo(a0));
        if (commonItemInfo)
            return int16_t(commonItemInfo->message);
        return 0;
    }

    // GetCommonItemDataSystemMsg(int): it calls GetCommonItemDataMsg.
    DC_FUNCTION(0x1d1000, "GetCommonItemDataSystemMsg__Fi", int, GetCommonItemDataSystemMsg, (int a0))
    {
        return GetCommonItemDataMsg(a0) + 100;
    }

    // ParabolicInitialVector(float *, float *, float *, float, float): a leaf (no calls).
    DC_FUNCTION(0x1d4080, "ParabolicInitialVector__FPfPfPfff", void, ParabolicInitialVector, (Pointer<FVector> a0, Pointer<FVector> a1, Pointer<FVector> a2, Float a3, Float a4))
    {
        a0->x = ((asFloat(a2->x) - asFloat(a1->x)) / a4).bits;
        a0->y = ((2.0f * (asFloat(a2->y) - asFloat(a1->y)) - a4 * (a3 * a4)) / (2.0f * a4)).bits;
        a0->z = ((asFloat(a2->z) - asFloat(a1->z)) / a4).bits;
        a0->w = Float(1.0f).bits;
        a0->y = (asFloat(a0->y) * -1.0f).bits;
    }

    // CMainItemModel::Initialize(): it calls CFrame::SetPosition, CFrame::SetRotation.
    DC_FUNCTION(0x1d5340, "Initialize__14CMainItemModelFv", void, CMainItemModel_Initialize, (Pointer<CMainItemModel> self))
    {
        for (int i = 0; turn(i < 6); i++)
        {
            Pointer<CMainItemModel> mainItemModel2(self.address + (i << 2));
            mainItemModel2->cashFrames[0] = 0;
            mainItemModel2->cashRefs[0] = 0;
            mainItemModel2->throwTimers[0] = 0;
        }
        int i2 = 0;
        for (;;)
        {
            if (i2 >= 16)
                return;
            loopTurned();
            self->states[i2] = -1;
            int n = self.address + (((((i2 << 3) + i2) << 1) + i2) << 5) + 208;
            CFrame_SetPosition2(n, 0.0f, 0.0f, 0.0f);
            CFrame_SetRotation(n, asFloat(*Pointer<uint32_t>(0x2a18a0)), 0.0f, 0.0f);
            i2++;
        }
    }

    // CActiveItemPack::CheckStatusType(): a leaf (no calls).
    DC_FUNCTION(0x1d5430, "CheckStatusType__15CActiveItemPackFv", int, CActiveItemPack_CheckStatusType, (Pointer<CActiveItemPack> self))
    {
        int selectedSlot = self->selectedSlot;
        if (selectedSlot <= 0)
            return 0;
        int n = *Pointer<uint32_t>((selectedSlot << 2) + self.address + 4);
        int n2 = -1;
        if (n == -1)
            return 0;
        if (n != 170 && n != 155 && n != 154 && n != 153 && n != 149 && n != 148)
        {
            if (n == 151 || n == 150 || n == 147 || n == 146 || n == 145)
                n2 = 2;
        }
        else
            n2 = 4;
        if (n2 != -1)
            return n2;
        if (int16_t(*Pointer<uint16_t>((((n << 2) + n) << 2) + 0x27ca54)) & 2)
            return 1;
        if (n == 235)
            return 3;
        return 0;
    }
}
