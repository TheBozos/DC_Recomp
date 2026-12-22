// The main menu's set-up (BattleMenuInit): the menu opened from the dungeon (mode 0), the town (1) or elsewhere; its
// parameters, the pad's repeat and menu mode, the menu's textures (from the dungeon: the ones before thrown out and
// dunmenu5's loaded), its data file read into the menu buffer, the message work area, the cursor ("stayframe"), the
// dungeon status it shows, a sixth of a turn (2 pi / 6), the help window's place, the item-throw marks, the weapon
// level-up and the music's volume. Two words only it writes (zeroed, read nowhere) left guest RAM for the native world
// (world.h: mainMenuCleared...). BattleMenuTexEnter loads the battle menu's textures and messages; Atla's messages'
// file left guest RAM (world.h: atoraMesFile). BattleMenuSelect takes the choice and opens its screen, DrawBtlMenuBar
// draws the icon bar, ExitBattleMenu closes the menu; BtlMenuTexBlockEnter finds its textures by name ("viltag" and
// "vilname" left guest RAM, world.h: atoraVilTag, atoraVilName); the menu's fourth texture block and the level-up shown
// left guest RAM (world.h: mainMenuTexBlock3, mainMenuLevelUpShown). The icon bar comes in (BattleMenuAppear), is drawn
// with the chosen command's message (DrawBattleMain), goes out to a screen and back (ToFromSelect, ForBackMenu); the
// Atla, option, save and manual screens' keys and the item throw's start (BattleMenuAtoraKey, BattleMenuOptionKey,
// BattleMenuSaveKey, BattleManualKey, InitItemTrushStart). The command and the cursor left guest RAM (world.h:
// battleMenuCommand, battleMenuCursor). The status screen's character ring (BattleMenuCharaKey): its file buffer and
// its name textures left guest RAM (world.h: battleMenuCharaBuffer, battleMenuAlphabetTexture...); a character's board
// on it (DrawSelCharaStatus). The menu's save data copy left guest RAM (world.h: menuSaveData).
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
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }

        // The menu's gp words (0x2A97F0 + off).
        constexpr int16_t kTwoPi = -0x7d68,
                          kHelpX = -0x6ac0,
                          kHelpY = -0x6abc,
                          kHelpW = -0x6ab0, kHelpH = -0x6aac;
        constexpr uint32_t kPad = 0x1cbc540, kTextures = 0x1c75870, kMes = 0x1d903f0, kMarks = 0x1d90420,
                           kItemStep = 0x1dabc10, kLevelUp = 0x1daa8e0;
        constexpr uint32_t kTextureInfo = 0x292f20, kTextureInfo2 = 0x292f40; // 24-byte LOADTEXTURE_INFO2 templates
    }

    // void BattleMenuInit(int *params, int mode). s0 the data file's size.
    DC_FUNCTION(0x1f5cf0, "BattleMenuInit__FPii", void, BattleMenuInit, (int params, int mode))
    {
        Frame<0x60> frame;
        World &w = world();
        w.menuMode = mode;
        w.battleMenuReadBlock = *Pointer<uint32_t>(params);
        w.menuWeaponModel = *Pointer<uint32_t>(params + 4);
        w.itemMenuTexBlock = *Pointer<uint32_t>(params + 8);
        w.mainMenuTexBlock3 = *Pointer<uint32_t>(params + 12);
        w.menuTexture = *Pointer<uint32_t>(params + 12);
        w.menuTexBlock = *Pointer<uint32_t>(params + 16);
        w.menuLanguage = GetMenuLangFlag();
        CGamePad_SetAutoRepeat(kPad, 61440, 30, 5);
        CGamePad_MenuModeOn(kPad, 120);
        if (!w.menuMode)
        {
            int n = frame + 0x20;
            uint64_t n2 = *Pointer<uint64_t>(0x292f30);
            *Pointer<Quad>(n) = *Pointer<Quad>(kTextureInfo);
            *Pointer<uint64_t>(n + 16) = n2;
            int battleMenuReadBlock = w.battleMenuReadBlock;
            Member(TextureFileEntry, slot, frame + 0x24) = battleMenuReadBlock;
            int n3 = frame + 0x40;
            uint64_t n4 = *Pointer<uint64_t>(0x292f50);
            *Pointer<Quad>(n3) = *Pointer<Quad>(kTextureInfo2);
            *Pointer<uint64_t>(n3 + 16) = n4;
            Pointer<IntVector>(frame + 0x40)->x = battleMenuReadBlock;
            Member(IntVector, y, frame + 0x44) = w.menuWeaponModel;
            Member(IntVector, z, frame + 0x48) = w.itemMenuTexBlock;
            *Pointer<uint32_t>(frame + 0x4c) = w.mainMenuTexBlock3;
            *Pointer<uint32_t>(frame + 0x50) = w.menuTexBlock;
            MenuTextureDelete(n3);
            CTextureManager_CleanUpBuffer(kTextures);
            CTextureManager_CleanUpTextureList(kTextures);
            CTextureManager_LoadTextureBlockEX(kTextures, -1, frame + 0x20);
        }
        w.menuModelBuffer = BtlMenuBufferSet(w.menuMode);
        w.menuModelBuffer = MenuCalcBufAlignment(w.menuModelBuffer);
        StartReadBG();
        int loadFileBGMenuData = LoadFileBGMenuData(0x29d5f0 /* "dungeon/dunmenu5.pak" */, w.menuModelBuffer);
        ReadBG();
        w.menuModelBuffer += ((loadFileBGMenuData >> 4) + 1) << 4;
        w.menuModelBuffer = MenuCalcBufAlignment(w.menuModelBuffer);
        w.itemMenuModelBuilt = 1;
        w.battleMenuReadEnd = 0;
        w.menuWeaponModelRead = 0;
        MenuClsMes_InitMes(kMes);
        menuMes().workArea = w.menuModelBuffer;
        at_104698(0x29d608 /* "msg work area\n" */);
        w.menuModelBuffer += 272;
        w.menuModelBuffer = MenuCalcBufAlignment(w.menuModelBuffer);
        w.stayTexture = CTextureManager_GetTexture2(kTextures, 0x29d618 /* "stayframe" */, -1);
        w.weaponIconTexture = 0;
        w.itemIconTexture = 0;
        w.mainMenuClearedB = 0;
        w.mainMenuClearedA = 0;
        int saveData = w.saveDataPtr;
        w.menuSaveData = saveData;
        int menuMode = w.menuMode;
        if (menuMode == 1)
        {
            w.mapEscape = -1;
            w.menuUserStatus = CSaveData_GetDngStatus(saveData);
            SetEscapeDngFlag(0);
        }
        else if (!menuMode)
        {
            w.mapEscape = 0;
            w.menuUserStatus = w.dunStatus;
            SetEscapeDngFlag(EscapeDungeonMode());
        }
        SetInteriorOutFlag(0);
        int menuUserStatus = w.menuUserStatus;
        w.menuWeapon = menuUserStatus + 17676;
        w.menuItems = menuUserStatus + 17248;
        w.menuCharaRing.count = 6;
        w.menuSixthTurn = (asFloat(*Pointer<uint32_t>(0x2a1a88)) / Float(w.menuCharaRing.count)).bits;
        CMenuItemStep_CheckItemVolume(kItemStep);
        w.cursorVibeCnt = 0;
        w.battleHelpAlpha = 0;
        GetMainMenuRightHelpWinLangOffset(0x2a2d30, 0x2a2d34, 0x2a2d40, 0x2a2d44);
        w.battleHelpOn = 1;
        w.battleMenuCommand = 1;
        w.battleMenuCursor = 0;
        for (int i = 0; turn(i < 8); i++)
        {
            int n5 = i << 3;
            Pointer<IconPlace>(n5 + kMarks)->x = Float(-150.0f).bits;
            Member(IconPlace, y, uint32_t(n5 + 0x1d90424)) = Float((((i << 2) + i) << 3) + 48).bits;
        }
        if (CheckItemThrow(0, 0))
        {
            w.battleMenuFlag = 25;
            w.menuScreenFade = -1;
            int i2 = 1;
            Pointer<CDngStatusData>(w.menuUserStatus)->stockFull = 1;
            while (turn(i2 < 8))
            {
                Pointer<IconPlace>((i2 << 3) + kMarks)->x = Float(-230.0f).bits;
                i2++;
            }
            btlMenuIconPos().places[0].x = Float(70.0f).bits;
            btlMenuIconPos().places[0].y = Float(28.0f).bits;
        }
        else
        {
            w.battleMenuFlag = -1;
            w.menuScreenFade = -1;
        }
        w.menuCharaRing.state = 1;
        CWeaponLevelUp_Initialize(kLevelUp);
        w.battleEffectCount = 0;
        w.mainMenuLevelUpShown = 0;
        w.menuBgmVolume = SndGetBgmVol();
    }

    // void BattleMenuTexEnter(): the battle menu's textures: its texture info (three 16-byte rows from 0x292EB0,
    // their groups the menu's), the read background's "btlmenu.img" loaded after the menu's old textures are
    // dropped and the texture list cleaned, its blocks entered; Atla's messages ("atrames.bin", world.h:
    // atoraMesFile) and the menus' messages ("allmenu.mes", set as the menu's messages), the message window off
    // and the menu's step 1.
    DC_FUNCTION(0x1f59c0, "BattleMenuTexEnter__Fv", void, BattleMenuTexEnter, ())
    {
        Frame<0x60> frame;
        World &w = world();
        int i = 0x292eb0;
        int i2 = frame + 0x20;
        int i3 = 3;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            i += 16;
            i3--;
            *Pointer<Quad>(i2) = quad;
            i2 += 16;
        } while (turn(i3 > 0));
        int battleMenuReadBlock = w.battleMenuReadBlock;
        *Pointer<uint32_t>(frame + 0x24) = battleMenuReadBlock;
        *Pointer<uint32_t>(frame + 0x30) = battleMenuReadBlock;
        *Pointer<uint32_t>(frame + 0x3c) = battleMenuReadBlock;
        Pointer<ReadBGRequest> readBGFile(GetReadBGFile(0));
        *Pointer<uint32_t>(frame + 0x38) = GetPackFile2(readBGFile->data, 0x29d598, 0);
        int n = frame + 0x58;
        *Pointer<uint64_t>(n) = *Pointer<uint64_t>(0x2a2048);
        *Pointer<uint32_t>(frame + 0x58) = w.battleMenuReadBlock;
        MenuTextureDelete(n);
        CTextureManager_CleanUpTextureList(kTextures);
        CTextureManager_LoadTextureBlockEX(kTextures, -1, frame + 0x20);
        BtlMenuTexBlockEnter();
        w.atoraMesFile = GetPackFile2(readBGFile->data, 0x29d5a8, 0);
        int packFile2 = GetPackFile2(readBGFile->data, 0x29d5b8, 0);
        InitMenuMesSet(0, packFile2);
        commonMenuMes2().fitToText = 0;
        w.battleMenuReadEnd = 1;
        MenuClsMes_SetBuffInfo(kMes, packFile2);
    }

    // void ExitBattleMenu(int): the main menu closed. The status' items (menuItems' count, from +0xE) past 131
    // dropped (-1) and the rest counted, likewise its three attachments (+2, their counts at +8) with their counts
    // added, the total kept at +1; the menu's textures thrown out (0x292EE0's list of the menu's four texture blocks
    // and the help's), the texture buffer and list cleaned, the item step and the weapon level-up's sound reset; from
    // the town (mode 0) the dungeon menu's textures reloaded (0x292F00's info); the music's volume back, the
    // background reads reset, the pad's repeat and menu mode off.
    DC_FUNCTION(0x1f5b00, "ExitBattleMenu__Fi", void, ExitBattleMenu, (int a0))
    {
        Frame<0x50> frame;
        World &w = world();
        int i = 0;
        int i2 = w.menuItems + 14;
        int i3 = 0;
        Pointer<ItemPack> menuItems;
        for (;;)
        {
            menuItems = Pointer<ItemPack>(w.menuItems);
            if (i3 >= int8_t(menuItems->size))
                break;
            loopTurned();
            if (*Pointer<int16_t>(i2) >= 132)
                i++;
            else
                *Pointer<uint16_t>(i2) = 65535;
            i3++;
            i2 += 2;
        }
        int i4 = menuItems.address + 2;
        int i5 = 0;
        while (turn(i5 < 3))
        {
            if (*Pointer<int16_t>(i4) >= 132)
                i += int16_t(Pointer<ItemPack>(w.menuItems)->slotCounts[i5]);
            else
            {
                *Pointer<uint16_t>(i4) = 65535;
                Pointer<ItemPack>(w.menuItems)->slotCounts[i5] = 0;
            }
            i5++;
            i4 += 2;
        }
        *Pointer<uint8_t>(w.menuItems + 1) = i;
        int n = frame + 0x10;
        uint64_t n2 = *Pointer<uint64_t>(0x292ef0);
        *Pointer<Quad>(n) = *Pointer<Quad>(0x292ee0);
        *Pointer<uint64_t>(n + 16) = n2;
        Pointer<IntVector>(frame + 0x10)->x = w.battleMenuReadBlock;
        Member(IntVector, y, frame + 0x14) = w.menuWeaponModel;
        Member(IntVector, z, frame + 0x18) = w.itemMenuTexBlock;
        *Pointer<uint32_t>(frame + 0x1c) = w.mainMenuTexBlock3;
        *Pointer<uint32_t>(frame + 0x20) = w.menuTexBlock;
        MenuTextureDelete(n);
        CTextureManager_CleanUpBuffer(kTextures);
        CTextureManager_CleanUpTextureList(kTextures);
        CMenuItemStep_Initialize(kItemStep);
        CWeaponLevelUp_CheckSnd(kLevelUp);
        if (!w.menuMode)
        {
            int n3 = frame + 0x30;
            uint64_t n4 = *Pointer<uint64_t>(0x292f10);
            *Pointer<Quad>(n3) = *Pointer<Quad>(0x292f00);
            *Pointer<uint64_t>(n3 + 16) = n4;
            Member(TextureFileEntry, slot, frame + 0x34) = w.battleMenuReadBlock;
            CTextureManager_LoadTextureBlock2(kTextures, -1, n3);
        }
        SndSetBgmVol(w.menuBgmVolume);
        InitReadBG();
        CGamePad_AutoRepeatOff(kPad);
        CGamePad_MenuModeOff(kPad);
    }

    // int BattleMenuSelect(): the main menu's choice. While a weapon's level-up is shown (world.h:
    // mainMenuLevelUpShown) only keys 0x60 clear it. Else the cursor (gp - 0x6AA4) moves up (0x9000) and down
    // (0x6000) round the modes (GetMenuModeMax), a sound on a move; OK (0x40) takes the mode from 0x292F60's two
    // lists (the dungeon's, the town's) and opens it through a jump table (0x29D720, 9 modes): the characters (in
    // the dungeon not while the player's state at +0x18B10 is 0..5: a buzz, and nothing opens), the weapons, the
    // items, Atla's (the map's or the dungeon's place, 0..5), the move (by the game's flag: 0xB buzzes), the
    // options, the save and the manual; the throw marks' frame set to the mode's + 8, the mark on. Cancel (0x20)
    // sets the marks to close (0x1C). Returns 1.
    DC_FUNCTION(0x1f6b20, "BattleMenuSelect__Fv", int, BattleMenuSelect, ())
    {
        Frame<0x90> frame;
        World &w = world();
        int battleMenuCursor, menuModeMax, i, i2, i3, menuMode, chara, menuModelBuffer, battleMenuCommand, limitZone;
        int nowMapTransAtraMap, nowGetGameFlagForBtlMenu, n;
        Quad quad;
        Pointer<CDngStatusData> menuUserStatus;
        Float f;
        if (w.mainMenuLevelUpShown)
        {
            if (CGamePad_Down(kPad, 96))
                w.mainMenuLevelUpShown = 0;
            return 1;
        }
        battleMenuCursor = w.battleMenuCursor;
        menuModeMax = GetMenuModeMax();
        if (CGamePad_Down(kPad, 36864))
        {
            w.battleMenuCursor--;
            if (int(w.battleMenuCursor) < 0)
                w.battleMenuCursor = menuModeMax - 1;
        }
        if (CGamePad_Down(kPad, 24576))
        {
            w.battleMenuCursor++;
            if (menuModeMax - 1 < int(w.battleMenuCursor))
                w.battleMenuCursor = 0;
        }
        if (battleMenuCursor != w.battleMenuCursor)
            ComMenuSePlay(0);
        if (CGamePad_Down(kPad, 64))
        {
            i = 0x292f60;
            i2 = frame + 0x30;
            i3 = 4;
            do
            {
                quad = *Pointer<Quad>(i);
                i += 16;
                i3--;
                *Pointer<Quad>(i2) = quad;
                i2 += 16;
            } while (turn(i3 > 0));
            menuMode = w.menuMode;
            w.battleMenuCommand = *Pointer<uint32_t>((w.battleMenuCursor << 2) + ((menuMode << 5) + (frame + 0)) + 48);
            commonMenuMes1().fitToText = 0;
            menuUserStatus = Pointer<CDngStatusData>(w.menuUserStatus);
            chara = int8_t(menuUserStatus->chara);
            menuModelBuffer = w.menuModelBuffer;
            battleMenuCommand = w.battleMenuCommand;
            if (uint32_t(battleMenuCommand) < 9)
            {
                jumpTable();
                switch (battleMenuCommand)
                {
                case 0:
                    goto L1;
                case 1:
                    InitItemMode(0, chara);
                    goto L1;
                case 2:
                    InitWeaponSelect(0, chara);
                    goto L1;
                case 3:
                    if (!menuMode)
                    {
                        limitZone = menuUserStatus->limitZone;
                        if (limitZone < 6 && limitZone >= 0)
                        {
                            ComMenuSePlay(2);
                            break;
                        }
                    }
                    InitMenuChara(menuModelBuffer);
                    goto L1;
                case 4:
                    *Pointer<uint64_t>(frame + 0x78) = *Pointer<uint64_t>(0x2a2050);
                    *Pointer<uint32_t>(frame + 0x78) = w.battleMenuReadBlock;
                    *Pointer<uint32_t>(frame + 0x7c) = w.menuWeaponModel;
                    nowMapTransAtraMap = 0;
                    if (menuMode == 1)
                    {
                        nowMapTransAtraMap = GetNowMapTransAtraMap(w.mapNo);
                        if (nowMapTransAtraMap < 0 || nowMapTransAtraMap >= 6)
                            nowMapTransAtraMap = 0;
                    }
                    else if (!menuMode)
                    {
                        nowMapTransAtraMap = int8_t(menuUserStatus->dungeon);
                        if (nowMapTransAtraMap < 0)
                            nowMapTransAtraMap = 0;
                        if (nowMapTransAtraMap >= 6)
                            nowMapTransAtraMap = 0;
                    }
                    InitMenuAtora1(w.menuMode, nowMapTransAtraMap, frame + 0x78, menuModelBuffer);
                    InitMenuAtoraSelect(nowMapTransAtraMap);
                    goto L1;
                case 5:
                    nowGetGameFlagForBtlMenu = NowGetGameFlagForBtlMenu(menuMode);
                    if (!nowGetGameFlagForBtlMenu || nowGetGameFlagForBtlMenu == 2 || nowGetGameFlagForBtlMenu == 10 || nowGetGameFlagForBtlMenu == 1 || nowGetGameFlagForBtlMenu != 11)
                    {
                        InitMenuMove(nowGetGameFlagForBtlMenu, w.menuWeaponModel, menuModelBuffer);
                        w.battleHelpOn = 0;
                        goto L1;
                    }
                    ComMenuSePlay(2);
                    break;
                case 6:
                    InitMenuOption(1, w.menuWeaponModel, menuModelBuffer);
                    goto L1;
                case 7:
                    w.battleHelpOn = 0;
                    InitMenuSave(1, w.menuWeaponModel, menuModelBuffer);
                    goto L1;
                default:
                    w.battleHelpOn = 0;
                    n = frame + 0x80;
                    f = asFloat(*Pointer<uint32_t>(0x292fa8));
                    *Pointer<uint64_t>(n) = *Pointer<uint64_t>(0x292fa0);
                    *Pointer<uint32_t>(n + 8) = f.bits;
                    Pointer<IntVector>(frame + 0x80)->x = w.menuWeaponModel;
                    Member(IntVector, y, frame + 0x84) = w.itemMenuTexBlock;
                    Member(IntVector, z, frame + 0x88) = w.mainMenuTexBlock3;
                    BattleManualInit(n, menuModelBuffer);
                    goto L1;
                }
                return 1;
            }
        L1:
            w.battleMenuFlag = w.battleMenuCommand + 8;
            w.menuScreenFade = 1;
            w.battleEffectCount = 0;
            ComMenuSePlay(1);
        }
        else if (CGamePad_Down(kPad, 32))
        {
            ComMenuSePlay(2);
            w.battleMenuFlag = 28;
        }
        return 1;
    }

    // void DrawBtlMenuBar(): the main menu's icon bar. Its alpha: while the marks open (menuScreenFade on, gp - 0x77E0
    // -1) 10 * the level-up's fade (gp - 0x6A7C, a float); closing (on 1 or the marks at 0x1C) 128 less that, at
    // least 0; else 128. The game's flag read (NowGetGameFlagForBtlMenu), the icons' info for the mode
    // (BtlMenuMekeIconInfo), then each icon at its place (0x1D90420's x and y floats; y + 3): half alpha while a
    // level-up is shown (world.h: mainMenuLevelUpShown), none while a mode's marks (1..8) show; the cursor's icon
    // raised (x - 10, y - 1), lit and fully opaque. Icons without a picture (< 0) are skipped.
    DC_FUNCTION(0x1f4250, "DrawBtlMenuBar__Fv", void, DrawBtlMenuBar, ())
    {
        Frame<0xd0> frame;
        World &w = world();
        int menuScreenFade = w.menuScreenFade;
        if (!menuScreenFade || w.battleMenuFlag == 0xffffffff)
            fptosi(10.0f * asFloat(w.battleEffectCount));
        int fptosi2;
        if (menuScreenFade != 1 && w.battleMenuFlag != 28)
            fptosi2 = 128;
        else
        {
            fptosi2 = fptosi(128.0f - 10.0f * asFloat(w.battleEffectCount));
            if (fptosi2 < 0)
                fptosi2 = 0;
        }
        NowGetGameFlagForBtlMenu(w.menuMode);
        int menuModeMax = GetMenuModeMax();
        BtlMenuMekeIconInfo(frame + 0xb0, w.menuMode);
        int i = 0;
        for (;;)
        {
            if (i >= menuModeMax)
                return;
            loopTurned();
            int n = fptosi2;
            int n2 = 128;
            if (w.mainMenuLevelUpShown)
                n2 = 64;
            int battleMenuFlag = w.battleMenuFlag;
            if (battleMenuFlag > 0 && battleMenuFlag < 9)
                n = 0;
            int n3 = 0;
            int n4 = i << 3;
            Float x = asFloat(Pointer<IconPlace>(n4 + 0x1d90420)->x);
            int fptosi3 = fptosi(x);
            Float y = asFloat(Member(IconPlace, y, uint32_t(n4 + 0x1d90424)));
            int fptosi4 = fptosi(1.0f + (2.0f + y));
            if (i == w.battleMenuCursor)
            {
                n3 = 1;
                fptosi3 = fptosi(x - 10.0f);
                fptosi4 = fptosi(1.0f + (y - 2.0f));
                n = 128;
            }
            int n5 = *Pointer<uint32_t>((i << 2) + (frame + 0) + 176);
            if (n5 >= 0)
                DrawMainMenuIcon(fptosi3, fptosi4, n5, n3, n2, n);
            i++;
        }
    }

    // void BtlMenuTexBlockEnter(): the battle menu's textures by name from the menu's block (or any): "charaface",
    // "btstatus2", "wepicon" (any), "itemicon", "perbrd", "wepstatus", "vilname" and "viltag" (any); all left
    // guest RAM (world.h: charaFaceTexture, btStatus2Texture, weaponIconTexture, itemIconTexture, perBrdTexture,
    // wepStatusTexture, atoraVilName, atoraVilTag).
    DC_ROUTINE(0x1f58a0, "BtlMenuTexBlockEnter__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        struct Named
        {
            uint32_t name;
            bool any;
            int16_t gp; // 0: native
            uint32_t ret;
        };
        static constexpr Named kNamed[8] = {
            {0x29d4f8, false, 0, 0x1f58c4},        {0x29d508, false, 0, 0x1f58e4},
            {0x29d518, true, 0, 0x1f5904},        {0x29d520, false, 0, 0x1f5924},
            {0x29d530, false, 0, 0x1f5944},        {0x29d538, false, 0, 0x1f5964},
            {0x29d548, true, 0, 0x1f5984},        {0x29d550, true, 0, 0x1f59a4},
        };
        // The texture got (v0) kept native (world.h: charaFaceTexture, btStatus2Texture, weaponIconTexture,
        // itemIconTexture, perBrdTexture, wepStatusTexture, atoraVilName, atoraVilTag).
        const auto store = [&](int i) {
            if (kNamed[i].gp != 0)
                gpWord(call, kNamed[i].gp) = r[2].uw[0];
            else if (i == 0)
                world().charaFaceTexture = r[2].uw[0];
            else if (i == 1)
                world().btStatus2Texture = r[2].uw[0];
            else if (i == 2)
                world().weaponIconTexture = r[2].uw[0];
            else if (i == 3)
                world().itemIconTexture = r[2].uw[0];
            else if (i == 4)
                world().perBrdTexture = r[2].uw[0];
            else if (i == 5)
                world().wepStatusTexture = r[2].uw[0];
            else if (i == 6)
                world().atoraVilName = r[2].uw[0];
            else
                world().atoraVilTag = r[2].uw[0];
        };
        int i = 0;
        for (; i < 8; ++i)
            if (call.from == kNamed[i].ret)
                goto got;
        call.open(0x10, saves);
        i = -1;
    got:
        if (i >= 0)
        {
            store(i);
        }
        while (++i < 8)
        {
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = sx(kTextures);
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = sx(kNamed[i].name);
            r[6].ud[0] = kNamed[i].any ? sx(0xffffffff) : sx(world().battleMenuReadBlock);
            if (call.callGuest(8, 0x1312d0, kNamed[i].ret)) // CTextureManager::GetTexture
                return;
            store(i);
        }
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1f58a0, 0x1f58c4, 0x1f58e4, 0x1f5904, 0x1f5924, 0x1f5944, 0x1f5964, 0x1f5984, 0x1f59a4);

    namespace
    {
        // The menu's fade on the screens it opens: reset while it backs out (menuScreenFade -1), else one frame on.
        void fadeStep(const Call &call)
        {
            auto &r = call.ctx->r;
            auto &f = call.ctx->fu;
            r[3].ud[0] = sx(world().menuScreenFade);
            r[2].ud[0] = sx(0xffffffff);
            if (r[3].ud[0] == r[2].ud[0])
            {
                world().battleEffectCount = 0;
                return;
            }
            f[1] = world().battleEffectCount;
            r[2].ud[0] = 0x3f800000;
            f[0] = 0x3f800000; // 1.0f
            f[0] = bozo::fadd(call.ctx, f[1], f[0]);
            world().battleEffectCount = f[0];
        }
    }

    // void ForBackMenu(): back to the icon bar from a screen: the fade 0, the back-out flag -1, the help on, two
    // message windows and ten lines cleared (-1), the alpha 128; the command from the screen's (gp - 0x77E0 - 16)
    // and the cursor's place by its icon (GetMenuIconPos, -40 / +20) at 0x1D90460.
    DC_FUNCTION(0x1f7200, "ForBackMenu__Fv", void, ForBackMenu, ())
    {
        Frame<0x20> frame;
        World &w = world();
        w.battleEffectCount = 0;
        w.menuScreenFade = -1;
        w.battleHelpOn = 1;
        commonMenuMes1().mesId = -1;
        commonMenuMes1().anchorMode = -1;
        commonMenuMes1().alpha = 128;
        for (int i = 0; turn(i < 10); i++)
        {
            int n = i << 2;
            Element(ClsMes, textVars, uint32_t(n + 0x1da2270)) = -1;
            Element(ClsMes, numbers, uint32_t(n + 0x1da2298)) = -1;
        }
        w.battleMenuCommand = w.battleMenuFlag - 16;
        GetMenuIconPos(w.battleMenuCursor, frame + 0x18);
        w.sysCur.x = Float(int(*Pointer<uint32_t>(frame + 0x18) - 40)).bits;
        w.sysCur.y = Float(int(*Pointer<uint32_t>(frame + 0x1c) + 20)).bits;
    }

    // void InitItemTrushStart(): once the read is in, the menu's textures (0x1F59C0); from the town the party's
    // character 0; the item mode for that character, the screen's back command (the command + 8), the back-out
    // flag 1, the fade 0.
    DC_FUNCTION(0x202c10, "InitItemTrushStart__Fv", void, InitItemTrushStart, ())
    {
        World &w = world();
        if (ReadBGSync())
            return;
        BattleMenuTexEnter();
        if (w.menuMode == 1)
            Pointer<CDngStatusData>(w.menuUserStatus)->chara = 0;
        InitItemMode(0, int8_t(Pointer<CDngStatusData>(w.menuUserStatus)->chara));
        w.battleMenuFlag = w.battleMenuCommand + 8;
        w.menuScreenFade = 1;
        w.battleEffectCount = 0;
    }

    // void BattleMenuAppear(): the icon bar coming in: each icon (GetMenuModeMax of them, at 0x1D90420) a quarter of
    // the way to its place (GetMenuIconPos) across, by gp - 0x7D44 down, snapping within gp - 0x7D40; the fade on to
    // 19 at most. Once six are in and the read is done: the textures (0x1F59C0), the menu's step 1, the fade 0, the
    // back-out flag -1, no screen, the command 1, the cursor 0 and its place (64, 54).
    DC_FUNCTION(0x1f68c0, "BattleMenuAppear__Fv", void, BattleMenuAppear, ())
    {
        Frame<0x40> frame;
        World &w = world();
        int i = 0;
        for (int i2 = 0; turn(i2 < GetMenuModeMax()); i2++)
        {
            GetMenuIconPos(i2, frame + 0x38);
            int n = i2 << 3;
            Pointer<IconPlace> iconPlace(n + 0x1d90420);
            Float x = asFloat(iconPlace->x);
            Float f = Float(int(*Pointer<uint32_t>(frame + 0x38)));
            Float f2 = f - x;
            iconPlace->x = (x + f2 / 4.0f).bits;
            int n2 = n + 0x1d90424;
            Float y = asFloat(Member(IconPlace, y, uint32_t(n2)));
            Member(IconPlace, y, uint32_t(n2)) = (y + (Float(int(*Pointer<uint32_t>(frame + 0x3c))) - y) / asFloat(*Pointer<uint32_t>(0x2a1aac))).bits;
            if (f2 < asFloat(*Pointer<uint32_t>(0x2a1ab0)))
            {
                iconPlace->x = f.bits;
                i++;
            }
        }
        Float f3 = asFloat(w.battleEffectCount) + 1.0f;
        w.battleEffectCount = f3.bits;
        if (f3 >= 19.0f)
            w.battleEffectCount = Float(19.0f).bits;
        int readBGSync = ReadBGSync();
        if (i < 6)
            return;
        if (readBGSync)
            return;
        BattleMenuTexEnter();
        w.battleMenuReadEnd = 1;
        w.battleEffectCount = 0;
        w.menuScreenFade = -1;
        w.battleMenuFlag = 0;
        w.battleMenuCommand = 1;
        w.battleMenuCursor = 0;
        w.sysCur.x = Float(64.0f).bits;
        w.sysCur.y = Float(54.0f).bits;
    }

    // int BattleMenuAtoraKey(): the Atla screen's keys: coming in (the back-out flag 1, ToFromSelect(0)) or going
    // back (0, ToFromSelect(1): the command 4, ForBackMenu from screen 0x14), else MenuAtoraSelectKey (100: back
    // out); the fade's step; 1.
    DC_FUNCTION(0x207df0, "BattleMenuAtoraKey__Fv", int, BattleMenuAtoraKey, ())
    {
        World &w = world();
        int menuScreenFade = w.menuScreenFade;
        if (!menuScreenFade)
        {
            if (ToFromSelect(1))
            {
                w.battleMenuCommand = 4;
                w.battleMenuFlag = 20;
                ForBackMenu();
                w.battleMenuFlag = 0;
            }
        }
        else if (menuScreenFade != 1)
        {
            int menuAtoraSelectKey = MenuAtoraSelectKey();
            if (menuAtoraSelectKey && menuAtoraSelectKey == 100)
            {
                w.menuScreenFade = 0;
                w.battleEffectCount = 0;
            }
        }
        else if (ToFromSelect(0))
        {
            w.menuScreenFade = -1;
            w.battleEffectCount = 0;
        }
        if (w.menuScreenFade == -1)
        {
            w.battleEffectCount = 0;
            return 1;
        }
        w.battleEffectCount = (asFloat(w.battleEffectCount) + 1.0f).bits;
        return 1;
    }

    // The option, save and manual screens' keys share their start: coming in (ToFromSelect(0)) or going back
    // (ToFromSelect(1), s0 its answer), then the fade's step. Each runs its screen and, once it is done and the
    // way back was taken, the command (6, 7, 8) and ForBackMenu from its screen (0x16, 0x16, 0x17).

    // void BattleMenuOptionKey(): s1 the option menu's answer (0x21E9B0); back once OptionMenuFadeOutStart is done.
    DC_FUNCTION(0x20ae60, "BattleMenuOptionKey__Fv", void, BattleMenuOptionKey, ())
    {
        World &w = world();
        int toFromSelect = 0;
        int menuScreenFade = w.menuScreenFade;
        if (!menuScreenFade)
            toFromSelect = ToFromSelect(1);
        else if (menuScreenFade == 1)
        {
            toFromSelect = ToFromSelect(0);
            if (toFromSelect)
            {
                w.menuScreenFade = -1;
                w.battleEffectCount = 0;
            }
        }
        if (w.menuScreenFade == -1)
            w.battleEffectCount = 0;
        else
            w.battleEffectCount = (asFloat(w.battleEffectCount) + 1.0f).bits;
        int menuOptionKey = MenuOptionKey();
        if (!OptionMenuFadeOutStart())
            return;
        w.menuScreenFade = 0;
        if (!toFromSelect)
            return;
        if (!menuOptionKey)
            return;
        w.battleMenuCommand = 6;
        w.battleMenuFlag = 22;
        ForBackMenu();
        w.battleMenuFlag = 0;
    }

    // void BattleMenuSaveKey(): MenuSaveKey; back once SaveMenuEffectFadeOut is done.
    DC_FUNCTION(0x20af70, "BattleMenuSaveKey__Fv", void, BattleMenuSaveKey, ())
    {
        World &w = world();
        int toFromSelect = 0;
        int menuScreenFade = w.menuScreenFade;
        if (!menuScreenFade)
            toFromSelect = ToFromSelect(1);
        else if (menuScreenFade == 1)
        {
            toFromSelect = ToFromSelect(0);
            if (toFromSelect)
            {
                w.menuScreenFade = -1;
                w.battleEffectCount = 0;
            }
        }
        if (w.menuScreenFade == -1)
            w.battleEffectCount = 0;
        else
            w.battleEffectCount = (asFloat(w.battleEffectCount) + 1.0f).bits;
        MenuSaveKey();
        if (!SaveMenuEffectFadeOut())
            return;
        w.menuScreenFade = 0;
        if (!toFromSelect)
            return;
        w.battleMenuCommand = 7;
        w.battleMenuFlag = 22;
        ForBackMenu();
        w.battleMenuFlag = 0;
    }

    // int BattleManualKey(): the manual's keys (0x234530); back once GetNowManualMenuMode is 1; 0.
    DC_FUNCTION(0x20b090, "BattleManualKey__Fv", int, BattleManualKey, ())
    {
        World &w = world();
        int toFromSelect = 0;
        int menuScreenFade = w.menuScreenFade;
        if (!menuScreenFade)
            toFromSelect = ToFromSelect(1);
        else if (menuScreenFade == 1)
        {
            toFromSelect = ToFromSelect(0);
            if (toFromSelect)
            {
                w.menuScreenFade = -1;
                w.battleEffectCount = 0;
            }
        }
        if (w.menuScreenFade == -1)
            w.battleEffectCount = 0;
        else
            w.battleEffectCount = (asFloat(w.battleEffectCount) + 1.0f).bits;
        MenuManualKey();
        if (GetNowManualMenuMode() != 1)
            return 0;
        w.menuScreenFade = 0;
        if (!toFromSelect)
            return 0;
        w.battleMenuCommand = 8;
        w.battleMenuFlag = 23;
        ForBackMenu();
        w.battleMenuFlag = 0;
        return 0;
    }

    // void DrawBattleMain(): the icon bar's frame: the cursor's place a quarter of the way to its icon's (-44 across),
    // the icons' info for the mode, the chosen command's message (its icon's message, or for Atla's (4) by the game's
    // flag: 0x13, 0x11, 0x12, 0x1D, or the first's from the table at gp - 0x77C8 by 0x1F3FB0); from the dungeon
    // the limit's message in its window (its place by the language); the cursor's frame (DrawMenuWaku) at its icon
    // and the cursor (DrawMenuObjectVibe).
    DC_ROUTINE(0x1f4560, "DrawBattleMain__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1f4580: goto placed;
        case 0x1f45e8: goto counted;
        case 0x1f45f8: goto info;
        case 0x1f4610: goto icon;
        case 0x1f4634: goto flagged;
        case 0x1f4690: goto first;
        case 0x1f46f0: goto made;
        case 0x1f4704: goto limit;
        case 0x1f472c: goto limitMade;
        case 0x1f4744: goto reloaded;
        case 0x1f47a4: goto stepped;
        case 0x1f47b4: goto waku;
        case 0x1f481c: goto drawn;
        case 0x1f482c: goto cursorX;
        case 0x1f4840: goto cursorY;
        case 0x1f4858: goto out;
        default: break;
        }
        call.open(0x60, saves);
        r[4].ud[0] = sx(w.battleMenuCursor);
        r[5].ud[0] = sx(call.sp() + 0x50);
        if (call.callGuest(8, 0x1f4110, 0x1f4580)) // GetMenuIconPos
            return;
    placed:
        f[0] = word(call, call.sp() + 0x54);
        r[1].ud[0] = 0x1d90000;
        f[3] = world().sysCur.x;
        r[2].ud[0] = 0x40800000;
        f[2] = 0x40800000; // 4.0f
        f[1] = bozo::fdiv(call.ctx, bozo::fsub(call.ctx, bozo::ps2f::fromInt(word(call, call.sp() + 0x50) - 44), f[3]), f[2]);
        world().sysCur.x = bozo::fadd(call.ctx, f[3], f[1]);
        f[1] = world().sysCur.y;
        f[0] = bozo::fadd(call.ctx, f[1], bozo::fdiv(call.ctx, bozo::fsub(call.ctx, bozo::ps2f::fromInt(f[0]), f[1]), f[2]));
        world().sysCur.y = f[0];
        if (call.callGuest(8, 0x1f40a0, 0x1f45e8)) // GetMenuModeMax
            return;
    counted:
        r[4].ud[0] = sx(call.sp() + 0x30);
        r[5].ud[0] = sx(world().menuMode);
        if (call.callGuest(8, 0x1f4160, 0x1f45f8)) // BtlMenuMekeIconInfo
            return;
    info:
        r[2].ud[0] = sx((w.battleMenuCursor << 2) + call.sp());
        r[4].ud[0] = sx(word(call, r[2].uw[0] + 0x30));
        if (call.callGuest(8, 0x22df40, 0x1f4610))
            return;
    icon:
        r[16] = r[2];
        r[17].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int16_t>{call.ram, r[2].uw[0] + 0x24}));
        r[3].ud[0] = sx(w.battleMenuCursor);
        r[2].ud[0] = 4;
        if (r[3].ud[0] != r[2].ud[0])
            goto mes;
        r[4].ud[0] = sx(world().menuMode);
        if (call.callGuest(8, 0x20bec0, 0x1f4634)) // NowGetGameFlagForBtlMenu
            return;
    flagged:
        for (const auto [flag, mes] : {std::pair<uint32_t, uint32_t>{2, 0x13}, {1, 0x11}, {0xa, 0x12}, {0xb, 0x1d}})
        {
            r[3].ud[0] = flag;
            if (r[2].ud[0] == r[3].ud[0])
            {
                r[17].ud[0] = mes;
                goto mes;
            }
        }
        if (r[2].ud[0] != 0)
            goto mes;
        r[3].ud[0] = sx(call.sp() + 0x58);
        f[0] = gpWord(call, -0x77c8);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int16_t>{call.ram, call.gpRelative(-0x77c4)}));
        word(call, r[3].uw[0]) = f[0];
        *Ptr<uint16_t>{call.ram, r[3].uw[0] + 4} = static_cast<uint16_t>(r[2].uw[0]);
        if (call.callGuest(8, 0x1f3fb0, 0x1f4690))
            return;
    first:
        r[2].ud[0] = sx((r[2].uw[0] << 1) + call.sp());
        r[17].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int16_t>{call.ram, r[2].uw[0] + 0x58}));
    mes:
        r[1].ud[0] = 0x1da0000;
        r[2].ud[0] = sx(commonMenuMes2(call.ram).mesId);
        if (r[2].ud[0] != r[17].ud[0])
        {
            r[2].ud[0] = 0x1da0000;
            r[4].ud[0] = sx(0x1da2350);
            r[5] = r[17];
            if (call.callGuest(8, 0x150550, 0x1f46f0)) // ClsMes::MakeMesWin
                return;
        }
    made:
        r[2].ud[0] = sx(world().menuMode);
        if (r[2].ud[0] == 0)
        {
            if (call.callGuest(8, 0x1f44f0, 0x1f4704)) // GetLimmitMsg
                return;
        limit:
            r[17] = r[2];
            r[1].ud[0] = 0x1da0000;
            r[2].ud[0] = sx(commonMenuMes1(call.ram).mesId);
            if (r[2].ud[0] != r[17].ud[0])
            {
                r[2].ud[0] = 0x1da0000;
                r[4].ud[0] = sx(0x1da0b90);
                r[5] = r[17];
                if (call.callGuest(8, 0x150550, 0x1f472c))
                    return;
            }
        limitMade:
            if (sd(r[17].ud[0]) >= 0)
            {
                r[1].ud[0] = 0x1da0000;
                r[4].ud[0] = sx(commonMenuMes1(call.ram).fontTexture);
                if (call.callGuest(8, 0x22d0e0, 0x1f4744))
                    return;
            reloaded:
                r[2].ud[0] = sx(world().menuLanguage);
                r[1].ud[0] = 0x1da0000;
                if (sd(r[2].ud[0]) > 0)
                {
                    commonMenuMes1(call.ram).x = 0x44;
                    r[2].ud[0] = 0x156;
                    commonMenuMes1(call.ram).y = 0x156;
                }
                else
                {
                    commonMenuMes1(call.ram).x = 0x50;
                    r[2].ud[0] = 0x14a;
                    commonMenuMes1(call.ram).y = 0x14a;
                }
                r[2].ud[0] = 1;
                commonMenuMes1(call.ram).fitToText = 1;
                r[2].ud[0] = 0x1da0000;
                r[4].ud[0] = sx(0x1da0b90);
                if (call.callGuest(8, 0x14dd90, 0x1f47a4)) // ClsMes::Step
                    return;
            stepped:
                r[2].ud[0] = 0x1da0000;
                r[4].ud[0] = sx(0x1da0b90);
                if (call.callGuest(8, 0x153310, 0x1f47b4)) // DrawMesWin
                    return;
            }
        }
    waku:
        r[4].ud[0] = sx(DC_FIELD(MenuIconInfo, iconWidth, call.ram, r[16].uw[0]) + 0x4a);
        r[3].ud[0] = sx(w.battleMenuCursor << 3);
        r[2].ud[0] = 0x41000000;
        f[0] = 0x41000000; // 8.0f
        f[13] = bozo::fsub(call.ctx, word(call, 0x1d90424 + r[3].uw[0]), f[0]);
        f[1] = word(call, 0x1d90420 + r[3].uw[0]);
        r[2].ud[0] = 0x41900000;
        f[0] = 0x41900000; // 18.0f
        f[12] = bozo::fsub(call.ctx, f[1], f[0]);
        r[5].ud[0] = 0x22;
        r[6] = {};
        r[7].ud[0] = sx(world().stayTexture);
        r[8].ud[0] = 0x80;
        if (call.callGuest(8, 0x217b00, 0x1f481c)) // DrawMenuWaku
            return;
    drawn:
        r[1].ud[0] = 0x1d90000;
        f[12] = world().sysCur.x;
        if (call.callGuest(8, 0x1110b0, 0x1f482c)) // fptosi
            return;
    cursorX:
        r[16] = r[2];
        r[1].ud[0] = 0x1d90000;
        f[12] = world().sysCur.y;
        if (call.callGuest(8, 0x1110b0, 0x1f4840))
            return;
    cursorY:
        r[4] = r[16];
        r[5] = r[2];
        r[6].ud[0] = 1;
        r[7].ud[0] = 0x40;
        if (call.callGuest(8, 0x216f40, 0x1f4858)) // DrawMenuObjectVibe
            return;
    out:
        call.close(0x60, saves);
    }
    DC_RESUMES(0x1f4560, 0x1f4580, 0x1f45e8, 0x1f45f8, 0x1f4610, 0x1f4634, 0x1f4690, 0x1f46f0, 0x1f4704, 0x1f472c,
               0x1f4744, 0x1f47a4, 0x1f47b4, 0x1f481c, 0x1f482c, 0x1f4840, 0x1f4858);

    // int ToFromSelect(int way): the icon bar going out to a screen (0) or back (1): each icon a quarter of the
    // way to its place (going out: off the left edge (-224, or -258 by the language) below the others, the chosen
    // one to its place from the table at 0x292FB0; back: its icon's place), snapping within 2 on each axis; 1 once
    // six are in place, -1 for a bad way.
    DC_FUNCTION(0x1f6f60, "ToFromSelect__Fi", int, ToFromSelect, (int way))
    {
        Frame<0xf0> frame;
        World &w = world();
        if (way < 0 || way >= 2)
            return -1;
        int i = 0x292fb0;
        int i2 = frame + 0xa0;
        int i3 = 4;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            i += 16;
            i3--;
            *Pointer<Quad>(i2) = quad;
            i2 += 16;
        } while (turn(i3 > 0));
        Float f = -224.0f;
        if (w.menuLanguage > 0)
            f = -258.0f;
        int n = 0;
        int i4 = 0;
        for (int i5 = 0; turn(i5 < GetMenuModeMax()); i5++)
        {
            int i6 = 0;
            if (way)
                GetMenuIconPos(i5, frame + 0xe8);
            else if (i5 == w.battleMenuCursor)
            {
                int n2 = (i5 << 3) + (frame + 0);
                *Pointer<uint32_t>(frame + 0xe8) = *Pointer<uint32_t>(n2 + 160);
                *Pointer<uint32_t>(frame + 0xec) = *Pointer<uint32_t>(n2 + 164);
            }
            else
            {
                *Pointer<uint32_t>(frame + 0xe8) = fptosi(f);
                *Pointer<uint32_t>(frame + 0xec) = i5 * 40 + 72;
            }
            int n3 = i5 << 3;
            Pointer<IconPlace> iconPlace(n3 + 0x1d90420);
            Float x = asFloat(iconPlace->x);
            Float f2 = Float(int(*Pointer<uint32_t>(frame + 0xe8))) - x;
            int n4 = frame + 0xec;
            int n5 = n3 + 0x1d90424;
            Float f3 = Float(int(*Pointer<uint32_t>(n4))) - asFloat(Member(IconPlace, y, uint32_t(n5)));
            iconPlace->x = (x + f2 / 4.0f).bits;
            Member(IconPlace, y, uint32_t(n5)) = (asFloat(Member(IconPlace, y, uint32_t(n5))) + f3 / 4.0f).bits;
            if (Float(abs(fptosi(f2))) < 2.0f)
            {
                iconPlace->x = Float(int(*Pointer<uint32_t>(frame + 0xe8))).bits;
                i6 = 1;
            }
            if (Float(abs(fptosi(f3))) < 2.0f)
            {
                Member(IconPlace, y, uint32_t(n5)) = Float(int(*Pointer<uint32_t>(n4))).bits;
                i6++;
            }
            if (i6 >= 2)
                i4++;
        }
        if (i4 >= 6)
            n = 1;
        return n;
    }

    // int BattleMenuCharaKey(): the status screen's character choice by its state (0x1D90473; others: 1). 0 keys: left
    // / right (0x3000 / 0xC000 held) turn the ring a sixth (menuSixthTurn over 20 frames, menuTurnStep) to the next
    // character (0x1D90470, of 0x1D90472) and its sound; cancel (0x20) backs out (state 2, gp - 0x77E0 19); pick (0x40)
    // takes the character on top of the ring (its slot 0 in 0x292B50's 12-byte entries) when it can join (alive, not
    // marked 2 at the status + 0x42C8; Toan alone on floor 10 of the fifth dungeon gets a message): state 4. A new
    // character shown while the menu isn't busy reloads its picture (CharaChangeInitToGL with the file buffer, world.h:
    // battleMenuCharaBuffer). 1 opens: once the background read is in, its file (the menu's texture block 0x292FF0)
    // loaded, the buffer aligned past it, the textures found ("charaface", "btstatus2", "nonchara", "alphabet", "hira",
    // "kata"), then the menu turns in over 20 frames (ToFromSelect, 0x1D90474) to state 0. 2 turns out and back to the
    // icon bar (ForBackMenu) with the first two textures again. 3 the ring's turn: 21 frames, then each slot one on (or
    // back), the help message per slot. 4 a change: 21 frames waited, then the new character loaded (BtMenuLoadChara,
    // CharaChangeInitToGL2): state 5; 5 the menu's second file loaded and the menu closed (0). 6 waits for a key (0x60)
    // to go back to 0.
    DC_FUNCTION(0x1f7440, "BattleMenuCharaKey__Fv", int, BattleMenuCharaKey, ())
    {
        Frame<0x60> frame;
        World &w = world();
        int state, chara, n, chara2, i, n2, chara3, chara4, i2, i3;
        int i4, itemMenuTexBlock, n3, toFromSelect, itemMenuModelBuilt, toFromSelect2, n4, i5, count, n5;
        int i6, count2, n6, i7, n7, chara5, n8;
        Pointer<CDngStatusData> menuUserStatus;
        Quad quad;
        Pointer<ReadBGRequest> readBGFile;
        Float f, f2;
        state = int8_t(uint8_t(w.menuCharaRing.state));
        if (uint32_t(state) < 7)
        {
            jumpTable();
            switch (state)
            {
            case 0:
                chara = int16_t(uint16_t(w.menuCharaRing.chara));
                if (!CGamePad_On(kPad, 12288))
                {
                    if (!CGamePad_On(kPad, 49152))
                    {
                        if (!CGamePad_Down(kPad, 32))
                        {
                            if (CGamePad_Down(kPad, 64))
                            {
                                if (w.menuMode)
                                    ComMenuSePlay(2);
                                else
                                {
                                    menuUserStatus = Pointer<CDngStatusData>(w.menuUserStatus);
                                    n = menuUserStatus.address + 4;
                                    chara2 = int8_t(menuUserStatus->chara);
                                    if (chara2 != 5 || int16_t(btActStatus().floorAttrA) != 10)
                                    {
                                        i = 0;
                                        for (;;)
                                        {
                                            if (i >= int8_t(uint8_t(w.menuCharaRing.count)))
                                                goto L1;
                                            loopTurned();
                                            // The slot on top (place 0): its character joins unless past the party, dead or marked.
                                            n2 = ((i << 1) + i) << 2;
                                            if (!Member(SysCharaSlot, slot, uint32_t(n2 + 0x292b51)))
                                            {
                                                chara3 = int8_t(Pointer<SysCharaSlot>(n2 + 0x292b50)->chara);
                                                if (int8_t(menuUserStatus->partySize) - 1 < chara3)
                                                    goto L2;
                                                if (int16_t(menuUserStatus->hp[chara3]) <= 0 || menuUserStatus->statusErrors[chara3] & 2)
                                                    break;
                                                if (chara3 != int8_t(chara2))
                                                    goto L3;
                                            }
                                            i++;
                                        }
                                        ComMenuSePlay(2);
                                        goto L4;
                                    L3:
                                        *Pointer<uint8_t>(n) = chara3;
                                        ComMenuSePlay(1);
                                        w.menuCharaRing.state = 4;
                                        w.menuCharaRing.wait = 0;
                                        return 1;
                                    L2:
                                        ComMenuSePlay(2);
                                    L4:
                                        return 1;
                                    }
                                    ClsMes_MakeMesWin(0x1da0b90, 417);
                                    ComMenuSePlay(2);
                                }
                            }
                        }
                        else
                        {
                            w.battleMenuFlag = 19;
                            w.menuCharaRing.state = 2;
                            w.menuCharaRing.frame = 0;
                            w.menuScreenFade = 0;
                            w.battleEffectCount = 0;
                            ComMenuSePlay(2);
                        }
                    }
                    else
                    {
                        w.menuTurnStep = (-asFloat(w.menuSixthTurn) / 20.0f).bits;
                        w.menuCharaRing.state = 3;
                        w.menuCharaRing.frame = 0;
                        w.menuCharaRing.chara++;
                        if (int16_t(uint16_t(w.menuCharaRing.chara)) >= 6)
                            w.menuCharaRing.chara = 0;
                        ComMenuSePlay(0);
                    }
                }
                else
                {
                    w.menuTurnStep = (asFloat(w.menuSixthTurn) / 20.0f).bits;
                    w.menuCharaRing.state = 3;
                    w.menuCharaRing.frame = 0;
                    w.menuCharaRing.chara--;
                    if (int16_t(uint16_t(w.menuCharaRing.chara)) < 0)
                        w.menuCharaRing.chara = 5;
                    ComMenuSePlay(0);
                }
            L1:
                chara4 = int16_t(uint16_t(w.menuCharaRing.chara));
                if (chara != chara4 && chara4 < int8_t(Pointer<CDngStatusData>(w.menuUserStatus)->partySize) && w.battleMenuCharaBuffer && !w.menuMode)
                {
                    BreakReadBG();
                    CharaChangeInitToGL(w.battleMenuCharaBuffer, int16_t(uint16_t(w.menuCharaRing.chara)));
                }
                break;
            case 1:
                if (!w.itemMenuModelBuilt)
                {
                    if (ReadBGSync())
                        return 1;
                    i2 = 0x292ff0;
                    i3 = frame + 0x20;
                    i4 = 2;
                    do
                    {
                        quad = *Pointer<Quad>(i2);
                        i2 += 16;
                        i4--;
                        *Pointer<Quad>(i3) = quad;
                        i3 += 16;
                    } while (turn(i4 > 0));
                    *Pointer<uint32_t>(i3) = *Pointer<uint32_t>(i2);
                    itemMenuTexBlock = w.itemMenuTexBlock;
                    *Pointer<uint32_t>(frame + 0x24) = itemMenuTexBlock;
                    *Pointer<uint32_t>(frame + 0x30) = itemMenuTexBlock;
                    readBGFile = Pointer<ReadBGRequest>(GetReadBGFile(0));
                    *Pointer<uint32_t>(frame + 0x2c) = readBGFile->data;
                    w.battleMenuCharaBuffer = readBGFile->data + ((int(readBGFile->size) >> 4) << 4) + 16;
                    w.battleMenuCharaBuffer = MenuCalcBufAlignment(w.battleMenuCharaBuffer);
                    n3 = frame + 0x50;
                    *Pointer<uint64_t>(n3) = *Pointer<uint64_t>(0x2a2058);
                    *Pointer<uint32_t>(frame + 0x50) = w.itemMenuTexBlock;
                    MenuTextureDelete(n3);
                    CTextureManager_CleanUpTextureList(kTextures);
                    CTextureManager_LoadTextureBlockEX(kTextures, -1, frame + 0x20);
                    BtlMenuTexBlockEnter();
                    w.charaFaceTexture = CTextureManager_GetTexture2(kTextures, 0x29d4f8, w.itemMenuTexBlock);
                    w.btStatus2Texture = CTextureManager_GetTexture2(kTextures, 0x29d508, w.itemMenuTexBlock);
                    w.menuNoCharaTexture = CTextureManager_GetTexture2(kTextures, 0x29d788, w.itemMenuTexBlock);
                    w.battleMenuAlphabetTexture = CTextureManager_GetTexture2(kTextures, 0x29d798, w.itemMenuTexBlock);
                    w.battleMenuHiraTexture = CTextureManager_GetTexture2(kTextures, 0x29d7a8, w.itemMenuTexBlock);
                    w.battleMenuKataTexture = CTextureManager_GetTexture2(kTextures, 0x29d7b0, w.itemMenuTexBlock);
                    w.itemMenuModelBuilt = 1;
                }
                toFromSelect = ToFromSelect(0);
                itemMenuModelBuilt = w.itemMenuModelBuilt;
                if (itemMenuModelBuilt)
                    w.menuCharaRing.frame = (asFloat(w.menuCharaRing.frame) + 1.0f).bits;
                if (asFloat(w.menuCharaRing.frame) >= 20.0f)
                    w.menuCharaRing.frame = Float(20.0f).bits;
                if (asFloat(w.menuCharaRing.frame) >= 20.0f && toFromSelect == 1 && itemMenuModelBuilt)
                {
                    w.menuTurnStep = 0;
                    w.menuCharaRing.state = 0;
                    w.menuCharaRing.frame = 0;
                    w.battleMenuFlag = 3;
                }
                break;
            case 2:
                toFromSelect2 = ToFromSelect(1);
                f = asFloat(w.menuCharaRing.frame) + 1.0f;
                w.menuCharaRing.frame = f.bits;
                if (f > 20.0f && toFromSelect2 == 1)
                {
                    ForBackMenu();
                    n4 = frame + 0x58;
                    *Pointer<uint64_t>(n4) = *Pointer<uint64_t>(0x2a2060);
                    *Pointer<uint32_t>(frame + 0x58) = w.itemMenuTexBlock;
                    MenuTextureDelete(n4);
                    CTextureManager_CleanUpTextureList(kTextures);
                    BtlMenuTexBlockEnter();
                    w.charaFaceTexture = CTextureManager_GetTexture2(kTextures, 0x29d4f8, w.battleMenuReadBlock);
                    w.btStatus2Texture = CTextureManager_GetTexture2(kTextures, 0x29d508, w.battleMenuReadBlock);
                    w.battleMenuFlag = 0;
                }
                break;
            case 3:
                f2 = asFloat(w.menuCharaRing.frame) + 1.0f;
                w.menuCharaRing.frame = f2.bits;
                if (f2 >= 21.0f)
                {
                    if (asFloat(w.menuTurnStep) <= 0.0f)
                    {
                        i5 = 0;
                        for (;;)
                        {
                            count = int8_t(uint8_t(w.menuCharaRing.count));
                            if (i5 >= count)
                                break;
                            loopTurned();
                            n5 = (((i5 << 1) + i5) << 2) + 0x292b51;
                            Member(SysCharaSlot, slot, uint32_t(n5))--;
                            if (int8_t(Member(SysCharaSlot, slot, uint32_t(n5))) == -1)
                                Member(SysCharaSlot, slot, uint32_t(n5)) = count - 1;
                            i5++;
                        }
                    }
                    else
                    {
                        // Turned one way: each slot's place on by one, round the count.
                        i6 = 0;
                        for (;;)
                        {
                            count2 = int8_t(uint8_t(w.menuCharaRing.count));
                            if (i6 >= count2)
                                break;
                            loopTurned();
                            n6 = (((i6 << 1) + i6) << 2) + 0x292b51;
                            Member(SysCharaSlot, slot, uint32_t(n6))++;
                            if (count2 == int8_t(Member(SysCharaSlot, slot, uint32_t(n6))))
                                Member(SysCharaSlot, slot, uint32_t(n6)) = 0;
                            i6++;
                        }
                    }
                    // The slot on top (place 0)'s help message: 30 + its character, 39 past the party.
                    for (i7 = 0; turn(i7 < 6); i7++)
                    {
                        n7 = ((i7 << 1) + i7) << 2;
                        if (!Member(SysCharaSlot, slot, uint32_t(n7 + 0x292b51)))
                        {
                            chara5 = int8_t(Pointer<SysCharaSlot>(n7 + 0x292b50)->chara);
                            n8 = chara5 + 30;
                            if (int8_t(Pointer<CDngStatusData>(w.menuUserStatus)->partySize) - 1 < chara5)
                                n8 = 39;
                            if (commonMenuMes2().mesId != n8)
                                ClsMes_MakeMesWin(0x1da2350, n8);
                        }
                    }
                    w.menuCharaRing.state = 0;
                    w.menuCharaRing.frame = 0;
                    w.menuTurnStep = 0;
                }
                break;
            case 4:
                w.menuCharaRing.wait++;
                if (!ReadBGSync() && w.menuCharaRing.wait >= 21)
                {
                    BtMenuLoadChara();
                    BreakReadBG();
                    StartReadBG();
                    CharaChangeInitToGL2(1);
                    w.menuCharaRing.state = 5;
                }
                break;
            case 5:
                w.menuCharaRing.wait++;
                if (!ReadBGSync() && w.menuCharaRing.wait >= 21)
                {
                    BtMenuLoad2(1);
                    LockOffTargte();
                    ExitBattleMenu(1);
                    return 0;
                }
                break;
            default:
                if (CGamePad_Down(kPad, 96))
                {
                    w.menuCharaRing.state = 0;
                    ComMenuSePlay(1);
                }
                break;
            }
        }
        return 1;
    }

    // void DrawSelCharaStatus(float x, float y, int chara, int alpha): a character's status board on the choice
    // ring at (x, y): the board ("charastb", 256 x 136), its stock (+ 0x4348) as a number, its life and thirst
    // (DngComStatus), its name in the alphabet / katakana / hiragana textures (world.h: battleMenuAlphabetTexture,
    // ...), its equipped weapon's icon (RetCTex) and number when it has one, and its status message. f20 y, f21 x,
    // f22 y + 1; s0 / s1 the place, s2 the board's texture, s3 the weapon's icon, s4 alpha, s5 the character, s6
    // the weapon.
    DC_FUNCTION(0x1f5420, "DrawSelCharaStatus__Fffiiiiii", void, DrawSelCharaStatus, (Float a0, Float a1, int a2, int a3, int a4, int a5, int a6, int a7))
    {
        Frame<0x200> frame;
        World &w = world();
        int fptosi2 = fptosi(a0 - 144.0f);
        Float f = 1.0f + a1;
        int fptosi3 = fptosi(f - 24.0f);
        int texture2 = CTextureManager_GetTexture2(kTextures, 0x29d4d8 /* "charastb" */, -1);
        *Pointer<uint32_t>(frame + 0x1b0) = 0;
        *Pointer<uint32_t>(frame + 0x1b4) = 0;
        *Pointer<uint32_t>(frame + 0x1b8) = 256;
        *Pointer<uint32_t>(frame + 0x1bc) = 136;
        *Pointer<uint32_t>(frame + 0x1a0) = fptosi2;
        *Pointer<uint32_t>(frame + 0x1a4) = fptosi3 - 1;
        *Pointer<uint32_t>(frame + 0x1a8) = 256;
        *Pointer<uint32_t>(frame + 0x1ac) = 136;
        DrawMenu2DSprite(texture2, frame + 0x1a0, frame + 0x1b0, a3);
        int n = frame + 0x90;
        *Pointer<Quad>(n) = *Pointer<Quad>(0x292e90);
        DrawMenuNumber(Pointer<CDngStatusData>(w.menuUserStatus)->defense[a2], fptosi2 + 94, fptosi3 + 114, texture2, n, 1, a3);
        int fptosi4 = fptosi(a0 - 132.0f);
        DngComStatus(fptosi4, fptosi(10.0f + a1), a2, a3);
        int fptosi5 = fptosi(a0 - 110.0f);
        int fptosi6 = fptosi(f - 18.0f);
        int n2 = frame + 0x1e8;
        Float f2 = asFloat(*Pointer<uint32_t>(0x292ea8));
        *Pointer<uint64_t>(n2) = *Pointer<uint64_t>(0x292ea0);
        *Pointer<uint32_t>(n2 + 8) = f2.bits;
        *Pointer<uint32_t>(frame + 0x1e8) = w.battleMenuAlphabetTexture;
        *Pointer<uint32_t>(frame + 0x1ec) = w.battleMenuKataTexture;
        *Pointer<uint32_t>(frame + 0x1f0) = w.battleMenuHiraTexture;
        CharaSelectNameDraw2(fptosi5, fptosi6, CSaveData_GetCharaName(w.menuSaveData, a2), frame + 0x1e8, a3);
        int fptosi7 = fptosi(a0 - 118.0f - 12.0f);
        int fptosi8 = fptosi(70.0f + a1);
        // The equipped weapon: the status + 0x450C + chara x 0xAA8 + its slot (+ 0x4340) x 248.
        int menuUserStatus = w.menuUserStatus;
        int weaponSlots = int8_t(Pointer<CDngStatusData>(a2 + menuUserStatus)->weaponSlots[0]);
        Pointer<WeaponHave> weaponHave(menuUserStatus + a2 * 2728 + 17676 + (((weaponSlots << 5) - weaponSlots) << 3));
        if (weaponHave)
        {
            int retCTex = RetCTex(int16_t(weaponHave->weaponId), frame + 0x1f8, frame + 0x1fc);
            if (retCTex)
            {
                WeaponAllValueSet(weaponHave, frame + 0xa0, 0);
                *Pointer<uint32_t>(frame + 0x1d0) = *Pointer<uint32_t>(frame + 0x1f8);
                *Pointer<uint32_t>(frame + 0x1d4) = *Pointer<uint32_t>(frame + 0x1fc);
                *Pointer<uint32_t>(frame + 0x1d8) = 32;
                *Pointer<uint32_t>(frame + 0x1dc) = 32;
                *Pointer<uint32_t>(frame + 0x1c0) = fptosi7 + 2;
                *Pointer<uint32_t>(frame + 0x1c4) = fptosi8 + 2;
                *Pointer<uint32_t>(frame + 0x1c8) = 32;
                *Pointer<uint32_t>(frame + 0x1cc) = 32;
                DrawMenu2DSprite(retCTex, frame + 0x1c0, frame + 0x1d0, a3);
                DrawMenuNumber(*Pointer<int16_t>(frame + 0xa4), fptosi7 + 32, fptosi8 + 20, texture2, frame + 0x90, 1, a3);
            }
        }
        // Two places worked out and dropped (as in the original), then the message's.
        fptosi(a0 - 34.0f);
        fptosi(64.0f + a1);
        int fptosi9 = fptosi(a0 - 40.0f);
        CharaStatusMsgDraw(fptosi9, fptosi(68.0f + a1), a2, 1, a3);
    }

    // void InitMenuChara(...): the main menu's character select set up: its turn step (menuTurnStep), the window.
    DC_FUNCTION(0x1f72e0, "InitMenuChara__FP1", void, InitMenuChara, (int a0))
    {
        World &w = world();
        StartReadBG();
        LoadFileBGMenuData(0x29d748, a0);
        ReadBG();
        w.itemMenuModelBuilt = 0;
        w.menuCharaRing.state = 1;
        w.menuCharaRing.frame = 0;
        w.menuCharaSelectX = Float(118.0f).bits;
        w.battleEffectCount = 0;
        w.menuTurnStep = 0;
        w.sysCur.x = Float(60.0f).bits;
        w.sysCur.y = Float(160.0f).bits;
        Pointer<CDngStatusData> menuUserStatus(w.menuUserStatus);
        int chara = int8_t(menuUserStatus->chara);
        w.menuCharaRing.chara = chara;
        int i = 0;
        for (;;)
        {
            int count = w.menuCharaRing.count;
            if (i >= count)
                break;
            loopTurned();
            int n = ((i << 1) + i) << 2;
            int n2 = n + 0x292b51;
            Member(SysCharaSlot, slot, uint32_t(n2)) = i - chara;
            Pointer<SysCharaSlot>(n + 0x292b50)->chara = i;
            Member(SysCharaSlot, x, uint32_t(n + 0x292b54)) = 0;
            Member(SysCharaSlot, y, uint32_t(n + 0x292b58)) = 0;
            int slot = int8_t(Member(SysCharaSlot, slot, uint32_t(n2)));
            if (slot < 0)
                Member(SysCharaSlot, slot, uint32_t(n2)) = count + slot;
            i++;
        }
        int n3 = chara + 30;
        if (int8_t(menuUserStatus->partySize) - 1 < chara)
            n3 = 39;
        commonMenuMes2().mesId = -1;
        ClsMes_MakeMesWin(0x1da2350, n3);
    }

    // void DrawCharaSelect(): the main menu's character select drawn: the characters turning, their names and status.
    DC_FUNCTION(0x1f7e30, "DrawCharaSelect__Fv", void, DrawCharaSelect, ())
    {
        Frame<0x110> frame;
        World &w = world();
        int fptosi2, n, state, wait, texture2, n2, state2, i, n3, i2;
        int n4, i3, n5, i4, count, n6, n7, n8, n9, fptosi3;
        int fptosi4, n10, state3, fptosi5, fptosi6, fptosi7, charaFaceTexture, n11, n12, n13;
        int n14, state4, n15, state5, n16, n17, i5, fptosi8;
        Pointer<GsAlphaReg> gsAlphaReg;
        Float frame2, f, menuSixthTurn, f2, menuCharaSelectX, f3, menuCharaSelectX2, f4, f5, f6;
        Float f7, f8, menuTurnStep, frame3, f9, frame4, f10, f11, f12, f13;
        Float f14, f15, cosf2, dptofp2, sinf2, f16, x, f17;
        uint64_t cos2, sin2, cos3, sin3, cos4, dpmul2;
        Pointer<CDngStatusData> menuUserStatus;
        if (w.itemMenuModelBuilt)
        {
            fptosi2 = 128;
            n = 128;
            state = w.menuCharaRing.state;
            if (state != 5 && state != 4)
            {
                if (state != 2)
                {
                    if (state == 1)
                    {
                        fptosi2 = fptosi(10.0f * asFloat(w.menuCharaRing.frame));
                        n = fptosi2;
                    }
                }
                else
                {
                    fptosi2 = fptosi(128.0f - 12.0f * asFloat(w.menuCharaRing.frame));
                    n = fptosi2;
                }
            }
            else
            {
                wait = w.menuCharaRing.wait;
                fptosi2 = 128 - ((wait << 1) + wait);
                n = 128 - (((wait << 2) + wait) << 1);
            }
            if (n >= 129)
                n = 128;
            if (n < 0)
                n = 0;
            if (fptosi2 < 0)
                fptosi2 = 0;
            MenuTextureReload(w.itemMenuTexBlock);
            gsAlphaReg = Pointer<GsAlphaReg>(frame + 0x108);
            gsAlphaReg->value = *Pointer<uint64_t>(0x2a23e8);
            Pointer<GsAlphaFields>(frame + 0x108)->blend &= -4;
            Pointer<GsAlphaFields>(frame + 0x108)->blend = (Pointer<GsAlphaFields>(frame + 0x108)->blend & -13) | 8;
            Pointer<GsAlphaFields>(frame + 0x108)->blend &= -49;
            Pointer<GsAlphaFields>(frame + 0x108)->blend = (Pointer<GsAlphaFields>(frame + 0x108)->blend & -193) | 64;
            MGSetGsALPHA(gsAlphaReg);
            Pointer<IntRect>(frame + 0xd0)->x = 0;
            Member(IntRect, y, frame + 0xd4) = 0;
            Member(IntRect, w, frame + 0xd8) = 128;
            Member(IntRect, h, frame + 0xdc) = 128;
            Pointer<IntRect>(frame + 0xc0)->x = 298;
            Member(IntRect, y, frame + 0xc4) = 50;
            Member(IntRect, w, frame + 0xc8) = 280;
            Member(IntRect, h, frame + 0xcc) = 280;
            texture2 = CTextureManager_GetTexture2(0x1c75870, 0x29d7e0, -1);
            n2 = (n << 3) - n;
            DrawMenu2DSprite(texture2, frame + 0xc0, frame + 0xd0, ((n2 + (n2 << 2)) << 2) >> 7);
            MGSetGsALPHA(0);
            state2 = w.menuCharaRing.state;
            if (state2 != 4 && state2 != 5)
            {
                if (state2 != 3)
                {
                    if (state2 == 1)
                    {
                        for (i = 0; turn(i < w.menuCharaRing.count); i++)
                        {
                            frame2 = asFloat(w.menuCharaRing.frame);
                            f = asFloat(w.menuCharaSelectX) / 20.0f * frame2;
                            menuSixthTurn = asFloat(w.menuSixthTurn);
                            n3 = ((i << 1) + i) << 2;
                            f2 = asFloat(*Pointer<uint32_t>(0x2a18a0)) + (menuSixthTurn * (Float(int8_t(Member(SysCharaSlot, slot, uint32_t(n3 + 0x292b51)))) - 1.0f) + menuSixthTurn / 20.0f * frame2);
                            Member(SysCharaSlot, x, uint32_t(n3 + 0x292b54)) = (f * cosf(f2)).bits;
                            Member(SysCharaSlot, y, uint32_t(n3 + 0x292b58)) = (f * sinf(f2)).bits;
                        }
                    }
                }
                else
                {
                    for (i2 = 0; turn(i2 < w.menuCharaRing.count); i2++)
                    {
                        menuCharaSelectX = asFloat(w.menuCharaSelectX);
                        n4 = ((i2 << 1) + i2) << 2;
                        f3 = asFloat(*Pointer<uint32_t>(0x2a18a0)) + (asFloat(w.menuSixthTurn) * Float(int8_t(Member(SysCharaSlot, slot, uint32_t(n4 + 0x292b51)))) + asFloat(w.menuTurnStep) * asFloat(w.menuCharaRing.frame));
                        cos2 = cos(fptodp(f3));
                        Member(SysCharaSlot, x, uint32_t(n4 + 0x292b54)) = dptofp(dpmul(fptodp(menuCharaSelectX), cos2)).bits;
                        sin2 = sin(fptodp(f3));
                        Member(SysCharaSlot, y, uint32_t(n4 + 0x292b58)) = dptofp(dpmul(fptodp(menuCharaSelectX), sin2)).bits;
                    }
                }
            }
            else
            {
                w.menuCharaSelectX = (asFloat(w.menuCharaSelectX) + Float(w.menuCharaRing.wait)).bits;
                for (i3 = 0; turn(i3 < w.menuCharaRing.count); i3++)
                {
                    menuCharaSelectX2 = asFloat(w.menuCharaSelectX);
                    n5 = ((i3 << 1) + i3) << 2;
                    f4 = asFloat(*Pointer<uint32_t>(0x2a18a0)) + (asFloat(w.menuSixthTurn) * Float(int8_t(Member(SysCharaSlot, slot, uint32_t(n5 + 0x292b51)))) + asFloat(w.menuTurnStep) * Float(w.menuCharaRing.wait));
                    cos3 = cos(fptodp(f4));
                    Member(SysCharaSlot, x, uint32_t(n5 + 0x292b54)) = dptofp(dpmul(fptodp(menuCharaSelectX2), cos3)).bits;
                    sin3 = sin(fptodp(f4));
                    Member(SysCharaSlot, y, uint32_t(n5 + 0x292b58)) = dptofp(dpmul(fptodp(menuCharaSelectX2), sin3)).bits;
                }
            }
            i4 = 0;
            for (;;)
            {
                count = w.menuCharaRing.count;
                if (i4 >= count)
                    break;
                loopTurned();
                n6 = ((i4 << 1) + i4) << 2;
                n7 = n6 + 0x292b54;
                f5 = 394.0f + asFloat(Member(SysCharaSlot, x, uint32_t(n7)));
                f6 = f5;
                n8 = n6 + 0x292b58;
                f7 = 120.0f + asFloat(Member(SysCharaSlot, y, uint32_t(n8)));
                f8 = 90.0f;
                n9 = fptosi2;
                fptosi3 = fptosi2;
                fptosi4 = 0;
                menuTurnStep = asFloat(w.menuTurnStep);
                if ((menuTurnStep > 0.0f && count - 1 == int8_t(Member(SysCharaSlot, slot, uint32_t(n6 + 0x292b51)))) || (menuTurnStep < 0.0f && int8_t(Member(SysCharaSlot, slot, uint32_t(n6 + 0x292b51))) == 1))
                {
                    frame3 = asFloat(w.menuCharaRing.frame);
                    f9 = asFloat(*Pointer<uint32_t>(0x2a1ad4)) * frame3;
                    f6 = f5 - f9;
                    f8 = 90.0f + f9;
                    fptosi4 = fptosi(128.0f * frame3 / 21.0f);
                    fptosi3 = 128 - fptosi4;
                }
                n10 = n6 + 0x292b51;
                if (!Member(SysCharaSlot, slot, uint32_t(n10)))
                {
                    frame4 = asFloat(w.menuCharaRing.frame);
                    f10 = asFloat(*Pointer<uint32_t>(0x2a1ad4));
                    f6 = f5 + f10 * (frame4 - 20.0f - 1.0f);
                    f11 = f10 * frame4;
                    f8 = 106.0f - f11;
                    fptosi3 = fptosi(Float(fptosi2) * frame4 / 21.0f);
                    if (0.0f == menuTurnStep)
                    {
                        n9 = 128;
                        fptosi4 = 128;
                    }
                    else if (w.menuCharaRing.state == 3)
                        fptosi4 = fptosi(128.0f - 10.0f * frame4);
                    state3 = w.menuCharaRing.state;
                    if (state3 == 2 || state3 == 1 || state3 == 4 || state3 == 5)
                    {
                        f8 += f11;
                        f6 -= f11;
                        fptosi3 = 0;
                        n9 = fptosi2;
                        fptosi4 = fptosi2;
                    }
                }
                if (i4 < int8_t(Pointer<CDngStatusData>(w.menuUserStatus)->partySize))
                {
                    f12 = 23.0f + f5;
                    f13 = 86.0f + f7;
                    if (fptosi3 >= 129)
                        fptosi3 = 128;
                    if (fptosi3 < 0)
                        fptosi3 = 0;
                    fptosi5 = fptosi(f12);
                    DrawOtherCharaStatus(fptosi5, fptosi(f13), i4, fptosi3);
                    f14 = 394.0f + asFloat(Member(SysCharaSlot, x, uint32_t(n7))) - 29.0f;
                    f15 = 120.0f + asFloat(Member(SysCharaSlot, y, uint32_t(n8))) - 3.0f;
                    if (fptosi4 >= 129)
                        fptosi4 = 128;
                    if (fptosi4 < 0)
                        fptosi4 = 0;
                    if (f14 < -300.0f || Float(650) < f14 || f7 < -130.0f || 448.0f < f7)
                        goto L1;
                    MenuTextureReload(w.itemMenuTexBlock);
                    fptosi6 = fptosi(f8);
                    fptosi7 = fptosi(f6);
                    DrawSelCharaStatus(f14, f15, i4, fptosi4, fptosi6, n9, fptosi7, fptosi(f7));
                }
                MenuTextureReload(w.itemMenuTexBlock);
                charaFaceTexture = w.charaFaceTexture;
                n11 = 0;
                n12 = 106;
                n13 = i4 * 106;
                if (i4 >= 3)
                {
                    n11 = 106;
                    n13 = (i4 - 3) * 106;
                }
                n14 = 128;
                menuUserStatus = Pointer<CDngStatusData>(w.menuUserStatus);
                if (int16_t(menuUserStatus->hp[i4]) <= 0 || menuUserStatus->statusErrors[i4] & 2)
                    n14 = 80;
                if (i4 >= int8_t(menuUserStatus->partySize))
                {
                    charaFaceTexture = w.menuNoCharaTexture;
                    if (!Member(SysCharaSlot, slot, uint32_t(n10)))
                    {
                        charaFaceTexture = CTextureManager_GetTexture2(0x1c75870, 0x29d7e8, -1);
                        n13 = 12;
                        n11 = 12;
                        n12 = 106;
                    }
                    else
                    {
                        n13 = 19;
                        n11 = 19;
                        n12 = 90;
                        f8 -= 1.0f;
                    }
                    n14 = 128;
                }
                if (n9 >= 129)
                    n9 = 128;
                if (n9 < 0)
                    n9 = 0;
                state4 = w.menuCharaRing.state;
                if (state4 == 5 || state4 == 4)
                {
                    n9 = 128 - (w.menuCharaRing.wait << 1);
                    if (n9 < 0)
                        n9 = 0;
                }
                if (0.0f < f6 && f6 < 640.0f && 0.0f < f7 && f7 < 448.0f)
                {
                    Pointer<IntRect>(frame + 0xf0)->x = n11;
                    Member(IntRect, y, frame + 0xf4) = n13;
                    Member(IntRect, w, frame + 0xf8) = n12;
                    Member(IntRect, h, frame + 0xfc) = n12;
                    Pointer<IntRect>(frame + 0xe0)->x = fptosi(f6);
                    Member(IntRect, y, frame + 0xe4) = fptosi(f7);
                    Member(IntRect, w, frame + 0xe8) = fptosi(f8);
                    Member(IntRect, h, frame + 0xec) = fptosi(f8);
                    n15 = n14 & 255;
                    DrawMenu2DSprite2(charaFaceTexture, frame + 0xe0, frame + 0xf0, n15, n15, n15, n9);
                }
            L1:
                i4++;
            }
            commonMenuMes1().anchorMode = -1;
            commonMenuMes1().fitToText = 0;
            state5 = w.menuCharaRing.state;
            if (state5 != 5 && state5 != 4 && state5 != 2 && state5 != 1)
            {
                if (state5 != 6)
                {
                    cosf2 = cosf(asFloat(*Pointer<uint32_t>(0x2a18a0)));
                    dptofp2 = 394.0f + asFloat(w.menuCharaSelectX) * cosf2 - 184.0f;
                    sinf2 = sinf(asFloat(*Pointer<uint32_t>(0x2a18a0)));
                    f16 = 120.0f + asFloat(w.menuCharaSelectX) * sinf2 - 26.0f;
                    n16 = 258;
                    n17 = 60;
                    for (i5 = 0; turn(i5 < 6); i5++)
                    {
                        if (!Member(SysCharaSlot, slot, uint32_t((((i5 << 1) + i5) << 2) + 0x292b51)))
                            break;
                    }
                    if (int8_t(Pointer<SysCharaSlot>((((i5 << 1) + i5) << 2) + 0x292b50)->chara) >= int8_t(Pointer<CDngStatusData>(w.menuUserStatus)->partySize))
                    {
                        n17 = 160;
                        cos4 = cos(fptodp(asFloat(*Pointer<uint32_t>(0x2a18a0))));
                        dpmul2 = dpmul(fptodp(asFloat(w.menuCharaSelectX)), cos4);
                        dptofp2 = dptofp(dpsub(dpadd(litodp(394), dpmul2), 0x403e000000000000));
                        n16 = 110;
                    }
                    x = asFloat(w.sysCur.x);
                    f17 = x + (Float(n17) - x) / 4.0f;
                    w.sysCur.x = f17.bits;
                    fptosi8 = fptosi(f17);
                    DrawMenuWaku(dptofp2, f16, n16, 130, 1, w.stayTexture, 128);
                    DrawMenuObjectVibe(fptosi8, fptosi(asFloat(w.sysCur.y)), 1, 64);
                }
                else
                {
                    AllFadeForMenu(64);
                    commonMenuMes1().anchorMode = 5;
                    commonMenuMes1().fitToText = 1;
                    ClsMes_Step(0x1da0b90);
                    ClsMes_DrawMesWin(0x1da0b90);
                }
            }
        }
    }

    // int GetMenuModeMax(): the main menu's modes' count (by menuMode).
    DC_FUNCTION(0x1f40a0, "GetMenuModeMax__Fv", int, GetMenuModeMax, ())
    {
        int menuMode = world().menuMode;
        int n = 0;
        if (menuMode != 1)
        {
            if (!menuMode)
                n = 7;
        }
        else
            n = 8;
        if (!GetGameFlagForManualMenu())
            return n - 1;
        return n;
    }

    // void BtlMenuMekeIconInfo(int *, int): the main menu's icons' info for the mode.
    DC_FUNCTION(0x1f4160, "BtlMenuMekeIconInfo__FPii", void, BtlMenuMekeIconInfo, (int a0, int a1))
    {
        World &w = world();
        int menuModeMax = GetMenuModeMax();
        for (int i = 0; turn(i < menuModeMax); i++)
            *Pointer<uint32_t>(a0 + (i << 2)) = int16_t(*Pointer<uint16_t>((i << 1) + ((w.menuMode << 4) + 0x292b30)));
        int menuMode = w.menuMode;
        if (!menuMode)
            return;
        int nowGetGameFlagForBtlMenu = NowGetGameFlagForBtlMenu(menuMode);
        int n = 0;
        if (nowGetGameFlagForBtlMenu != 2)
        {
            if (nowGetGameFlagForBtlMenu != 1)
            {
                if (nowGetGameFlagForBtlMenu == 10 || nowGetGameFlagForBtlMenu == 11)
                    n = 9;
            }
            else
                n = 8;
        }
        else
            n = 12;
        *Pointer<uint32_t>(a0 + 16) = n;
    }

    // int BattleMenuCursor(): the main menu's cursor by the keys.
    DC_FUNCTION(0x1f6720, "BattleMenuCursor__Fv", int, BattleMenuCursor, ())
    {
        World &w = world();
        ReadBG();
        CUserStatus_Step(w.menuUserStatus, 1);
        CMenuItemStep_LoopStep(0x1dabc10, 60);
        CMenuItemStep_CheckItemVolume(0x1dabc10);
        int battleMenuSelect = 1;
        int n = w.battleMenuFlag + 1;
        if (uint32_t(n) < 30)
        {
            jumpTable();
            switch (n)
            {
            case 0:
                BattleMenuAppear();
                break;
            case 1:
                battleMenuSelect = BattleMenuSelect();
                break;
            case 2:
            case 10:
            case 18:
                ItemMenuMainKey();
                break;
            case 3:
            case 11:
            case 19:
                WeaponMenuSelect();
                break;
            case 4:
            case 12:
            case 20:
            case 27:
                battleMenuSelect = BattleMenuCharaKey();
                break;
            case 5:
            case 13:
            case 21:
                BattleMenuAtoraKey();
                break;
            case 6:
            case 14:
            case 22:
                battleMenuSelect = MenuMoveKey();
                break;
            case 7:
            case 15:
            case 23:
                BattleMenuOptionKey();
                break;
            case 8:
            case 16:
            case 24:
                BattleMenuSaveKey();
                break;
            case 9:
            case 17:
            case 25:
                BattleManualKey();
                break;
            case 26:
                InitItemTrushStart();
                break;
            case 28:
                break;
            default:
                battleMenuSelect = BattleMenuExit();
                break;
            }
        }
        CWeaponLevelUp_StepSnd(0x1daa8e0);
        if (w.menuMode)
            return battleMenuSelect;
        SetEscapeDngFlag(EscapeDungeonMode());
        return battleMenuSelect;
    }

    // void BtMenuLoad2(int): the menu's second load step (its weapon model).
    DC_FUNCTION(0x20ea00, "BtMenuLoad2__Fi", void, BtMenuLoad2, (int a0))
    {
        Frame<0x40> frame;
        World &w = world();
        if (a0)
        {
            Pointer<ReadBGRequest> readBGFile(GetReadBGFile(0));
            int i = 0x293bf0;
            int i2 = frame + 0x10;
            int i3 = 2;
            do
            {
                Quad quad = *Pointer<Quad>(i);
                i += 16;
                i3--;
                *Pointer<Quad>(i2) = quad;
                i2 += 16;
            } while (turn(i3 > 0));
            *Pointer<uint32_t>(i2) = *Pointer<uint32_t>(i);
            int menuTexBlock = w.menuTexBlock;
            Member(TextureFileEntry, slot, frame + 0x14) = menuTexBlock;
            Pointer<TextureFileEntry>(frame + 0x1c)->name = readBGFile->data;
            Member(TextureFileEntry, slot, frame + 0x20) = menuTexBlock;
            CTextureManager_DeleteTextureBlock(0x1c75870, menuTexBlock);
            CTextureManager_LoadTextureBlockEX(0x1c75870, -1, frame + 0x10);
            MenuTextureReload(w.menuTexBlock);
            DngActiveWeaponTextureCopy();
        }
        SndVoiceSyncBG();
        btActStatus().charaOn = 1;
        btActStatus().motion = 0;
        btActStatus().attackRunning = 0;
    }

    // void MenuClsMes::SetBuffInfo(short *): a menu message's buffer set.
    DC_FUNCTION(0x20b5d0, "SetBuffInfo__10MenuClsMesFPs", void, MenuClsMes_SetBuffInfo, (Pointer<MenuClsMes> self, int a1))
    {
        World &w = world();
        Pointer<ClsMes> clsMes(self->clsMes);
        clsMes->cols = 70;
        clsMes->rows = 10;
        clsMes->lineCount = 0;
        clsMes->textWidthPx = 0;
        clsMes->textHeightPx = 0;
        clsMes->fade = 0;
        clsMes->fadeIn = 1;
        clsMes->textSpeed = clsMes->textSpeedNormal;
        clsMes->pageEnd = 0;
        clsMes->shownChars = 0;
        clsMes->entriesDone = 0;
        clsMes->pageStart = 0;
        clsMes->pageLast = 0;
        ClsMes_InitMesWinTbl(clsMes);
        clsMes->clutDefault = clsMes->clutNow;
        clsMes->waitFrames = 0;
        clsMes->pageFrames = 0;
        clsMes->pageAutoFrames = 0;
        clsMes->mesId = -1;
        clsMes->alpha = 128;
        for (int i = 0; turn(i < 10); i++)
            clsMes->textVars[i] = -1;
        for (int i2 = 0; turn(i2 < 8); i2++)
            clsMes->numbers[i2] = 0;
        clsMes->number = 0;
        clsMes->numberSigned = 0;
        clsMes->numberZero = 1;
        clsMes->numberNarrow = 0;
        clsMes->extraW = -1;
        clsMes->extraH = -1;
        clsMes->cursorLine = -1;
        clsMes->cursorY = 0;
        clsMes->cursorOnly = 0;
        for (int i3 = 0; turn(i3 < 10); i3++)
        {
            int n = (i3 << 3) + clsMes.address;
            Pointer<MesLinePos>(n + 5968)->x = -1;
            Member(MesLinePos, y, uint32_t(n + 5972)) = -1;
        }
        Pointer<ClsMes>(self->clsMes)->glyphBuf = self->glyphBuf;
        ClsMes_SetBuff_system(self->clsMes, w.systemMesEntry);
        ClsMes_SetBuff(self->clsMes, a1);
        Pointer<ClsMes>(self->clsMes)->fontTexture = 26;
        Pointer<ClsMes>(self->clsMes)->anchorMode = -1;
        ClsMes_Preset(self->clsMes, 1);
        Pointer<ClsMes>(self->clsMes)->glyphWidthMode = 2;
        Pointer<ClsMes>(self->clsMes)->frameStyle = 2;
        Pointer<ClsMes>(self->clsMes)->maxRows = 9;
        Pointer<ClsMes>(self->clsMes)->fitToText = 0;
        int menuCommonFontW = GetMenuCommonFontW(w.menuLanguage, -1);
        Pointer<ClsMes>(self->clsMes)->cellW = menuCommonFontW;
        Pointer<ClsMes>(self->clsMes)->numberZero = 0;
        Pointer<ClsMes>(self->clsMes)->word2C = 256;
        Pointer<ClsMes>(self->clsMes)->word30 = 256;
        MenuClsMes_InitData(self);
    }

    // int EscapeDungeonMode(): whether the dungeon can be escaped from.
    DC_FUNCTION(0x1f3f40, "EscapeDungeonMode__Fv", int, EscapeDungeonMode, ())
    {
        World &w = world();
        int n = 0;
        if (CDngStatusData_SearchItemIndexNo(w.menuUserStatus, 175) >= 0)
            n = 1;
        if (CMonstorUnit_GetMonstorNum(w.nowMonstorUnit) <= 0)
            return 2;
        return n;
    }

    // int GetLimmitMsg(): the limit's message number.
    DC_FUNCTION(0x1f44f0, "GetLimmitMsg__Fv", void, GetLimmitMsg, ())
    {
        int n = Pointer<CDngStatusData>(world().menuUserStatus)->limitZone + 1;
        if (uint32_t(n) >= 13)
            return;
        jumpTable();
        switch (n)
        {
        case 0:
            return;
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
            return;
        case 7:
        case 8:
        case 9:
        case 10:
            return;
        case 11:
            return;
        default:
            return;
        }
    }

    // void DrawOtherCharaStatus(int, int, int, int): the other characters' status drawn.
    DC_ROUTINE(0x1f4870, "DrawOtherCharaStatus__Fiiii", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {23, 0x80}, {22, 0x70}, {21, 0x60},
                                                                    {20, 0x50}, {19, 0x40}, {18, 0x30}, {17, 0x20},
                                                                    {16, 0x10}};
        switch (call.from)
        {
        case 0x1f4988: goto L1f4988;
        case 0x1f499c: goto L1f499c;
        case 0x1f4a0c: goto L1f4a0c;
        case 0x1f4a28: goto L1f4a28;
        case 0x1f4a6c: goto L1f4a6c;
        case 0x1f4ad8: goto L1f4ad8;
        case 0x1f4b20: goto L1f4b20;
        case 0x1f4b40: goto L1f4b40;
        case 0x1f4b88: goto L1f4b88;
        case 0x1f4b9c: goto L1f4b9c;
        case 0x1f4bc8: goto L1f4bc8;
        case 0x1f4c10: goto L1f4c10;
        case 0x1f4c80: goto L1f4c80;
        case 0x1f4cb4: goto L1f4cb4;
        default: break;
        }
        call.open(0x140, saves);
        DC_MEMBER(FloatSaves, f23, call.ram, call.sp() + 0xc) = f[23];
        DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x8) = f[22];
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[21] = r[7];
        r[16].ud[0] = sx(r[4].uw[0] - 0x5);
        r[17].ud[0] = sx(r[5].uw[0] + 0x3);
        r[1].ud[0] = sd(r[17].ud[0]) < 221 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[17].ud[0] = sx(r[17].uw[0] - 0x1);
        }
        r[19].ud[0] = sx(w.menuUserStatus);
        r[7].ud[0] = sx((r[6].uw[0] << 1) + r[19].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, hp, call.ram, r[7].uw[0] + 0x12)));
        f[20] = bozo::ps2f::fromInt(r[3].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, hpMax, call.ram, r[7].uw[0] + 0x6)));
        f[21] = bozo::ps2f::fromInt(r[3].uw[0]);
        r[3].ud[0] = 0x3f800000;
        f[0] = r[3].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[21], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L1f4910;
        }
        f[21] = f[0];
    L1f4910:
        r[7].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_ELEMENT(CDngStatusData, weaponSlots, call.ram, (r[6].uw[0] + r[19].uw[0]) + 0x4340)));
        r[3].ud[0] = 0xaa8;
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[6].uw[0], r[3].uw[0]);
        r[8].ud[0] = sx((r[19].uw[0] + r[3].uw[0]) + 0x450c);
        r[3].ud[0] = sx(r[8].uw[0] + (((r[7].uw[0] << 5) - r[7].uw[0]) << 3));
        if (r[3].ud[0] != 0)
        {
            f[22] = DC_MEMBER(WeaponHave, whp, call.ram, r[3].uw[0] + 0x10);
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(WeaponHave, maxWhp, call.ram, r[3].uw[0] + 0xc)));
            f[23] = bozo::ps2f::fromInt(r[2].uw[0]);
            r[2].ud[0] = 0x3f800000;
            f[0] = r[2].uw[0];
            {
                const bool c = bozo::ps2f::lt(f[23], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L1f4974;
            }
            f[23] = f[0];
        L1f4974:
            r[20].ud[0] = sx(r[6].uw[0] << 2);
            r[2].ud[0] = sx(r[20].uw[0] + r[19].uw[0]);
            f[12] = DC_ELEMENT(CDngStatusData, water, call.ram, r[2].uw[0] + 0x4304);
            if (call.callGuest(8, 0x1110b0, 0x1f4988)) // fptosi
                return;
        L1f4988:
            r[18] = r[2];
            r[2].ud[0] = sx(r[20].uw[0] + r[19].uw[0]);
            f[12] = DC_ELEMENT(CDngStatusData, waterMax, call.ram, r[2].uw[0] + 0x42ec);
            if (call.callGuest(8, 0x1110b0, 0x1f499c)) // fptosi
                return;
        L1f499c:
            r[23] = r[2];
            r[2].ud[0] = 0x290000;
            r[2].ud[0] = 0x292e50;
            r[3].ud[0] = sx(call.sp() + 0xa0);
            lq(call.ram, r[2].uw[0], &r[2]);
            sq(call.ram, r[3].uw[0], &r[2]);
            word(call, call.sp() + 0xa0) = f[20];
            word(call, call.sp() + 0xa4) = f[21];
            word(call, call.sp() + 0xa8) = f[22];
            word(call, call.sp() + 0xac) = f[23];
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xc0) = (r[16].uw[0] - 0x3) << 4;
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xc4) = static_cast<uint32_t>(static_cast<int32_t>(r[17].uw[0] - 0x2) >> 1) << 4;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xc8) = 0x3a0;
            r[2].ud[0] = 0x30;
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xcc) = r[2].uw[0];
            r[8].ud[0] = r[21].ud[0] & 0xff;
            r[4].ud[0] = sx(call.sp() + 0xc0);
            r[5].ud[0] = 0x14;
            r[6] = r[5];
            r[7] = r[5];
            if (call.callGuest(8, 0x12fa70, 0x1f4a0c)) // MGFillBox
                return;
        L1f4a0c:
            r[2].ud[0] = 0x42500000;
            f[0] = bozo::fmul(call.ctx, r[2].uw[0], f[20]);
            f[12] = bozo::fdiv(call.ctx, f[0], f[21]);
            if (call.callGuest(8, 0x1110b0, 0x1f4a28)) // fptosi
                return;
        L1f4a28:
            r[22] = r[2];
            r[19].ud[0] = sx(r[16].uw[0] << 4);
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xd0) = r[19].uw[0];
            r[20].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[17].uw[0]) >> 1) << 4);
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xd4) = r[20].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xd8) = 0x340;
            r[2].ud[0] = 0x20;
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xdc) = r[2].uw[0];
            r[8].ud[0] = r[21].ud[0] & 0xff;
            r[4].ud[0] = sx(call.sp() + 0xd0);
            r[5].ud[0] = 0x4f;
            r[6] = r[5];
            r[7] = r[5];
            if (call.callGuest(8, 0x12fa70, 0x1f4a6c)) // MGFillBox
                return;
        L1f4a6c:
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xb0) = r[19].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xb4) = r[20].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xb8) = r[22].uw[0] << 4;
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xbc) = 0x20;
            r[2].ud[0] = 0x4d;
            r[3].ud[0] = 0xe7;
            r[4].ud[0] = 0xa5;
            f[1] = gpWord(call, -0x7d18);
            f[0] = bozo::ps2f::fromInt(r[22].uw[0]);
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L1f4abc;
            }
            r[2].ud[0] = 0xd6;
            r[3].ud[0] = 0x76;
            r[4].ud[0] = 0xea;
        L1f4abc:
            r[5].ud[0] = r[2].ud[0] & 0xff;
            r[6].ud[0] = r[3].ud[0] & 0xff;
            r[7].ud[0] = r[4].ud[0] & 0xff;
            r[8].ud[0] = r[21].ud[0] & 0xff;
            r[4].ud[0] = sx(call.sp() + 0xb0);
            if (call.callGuest(8, 0x12fa70, 0x1f4ad8)) // MGFillBox
                return;
        L1f4ad8:
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xe0) = (r[16].uw[0] + 0x1) << 4;
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xe4) = static_cast<uint32_t>(static_cast<int32_t>(r[17].uw[0] + 0x4) >> 1) << 4;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xe8) = 0x3a0;
            r[2].ud[0] = 0x30;
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xec) = r[2].uw[0];
            r[8].ud[0] = r[21].ud[0] & 0xff;
            r[4].ud[0] = sx(call.sp() + 0xe0);
            r[5].ud[0] = 0x14;
            r[6] = r[5];
            r[7] = r[5];
            if (call.callGuest(8, 0x12fa70, 0x1f4b20)) // MGFillBox
                return;
        L1f4b20:
            r[2].ud[0] = 0x42500000;
            f[0] = bozo::fmul(call.ctx, r[2].uw[0], f[22]);
            f[20] = bozo::fdiv(call.ctx, f[0], f[23]);
            f[12] = f[20];
            if (call.callGuest(8, 0x1110b0, 0x1f4b40)) // fptosi
                return;
        L1f4b40:
            r[19].ud[0] = sx((r[16].uw[0] + 0x4) << 4);
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xf0) = r[19].uw[0];
            r[20].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[17].uw[0] + 0x6) >> 1) << 4);
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xf4) = r[20].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xf8) = 0x340;
            r[2].ud[0] = 0x20;
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xfc) = r[2].uw[0];
            r[8].ud[0] = r[21].ud[0] & 0xff;
            r[4].ud[0] = sx(call.sp() + 0xf0);
            r[5].ud[0] = 0x4f;
            r[6] = r[5];
            r[7] = r[5];
            if (call.callGuest(8, 0x12fa70, 0x1f4b88)) // MGFillBox
                return;
        L1f4b88:
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x100) = r[19].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x104) = r[20].uw[0];
            f[12] = f[20];
            if (call.callGuest(8, 0x1110b0, 0x1f4b9c)) // fptosi
                return;
        L1f4b9c:
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x108) = r[2].uw[0] << 4;
            r[2].ud[0] = 0x20;
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x10c) = r[2].uw[0];
            r[8].ud[0] = r[21].ud[0] & 0xff;
            r[4].ud[0] = sx(call.sp() + 0x100);
            r[5].ud[0] = 0xff;
            r[6].ud[0] = 0xb1;
            r[7].ud[0] = 0x49;
            if (call.callGuest(8, 0x12fa70, 0x1f4bc8)) // MGFillBox
                return;
        L1f4bc8:
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x110) = (r[16].uw[0] + 0x5) << 4;
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x114) = static_cast<uint32_t>(static_cast<int32_t>(r[17].uw[0] + 0xa) >> 1) << 4;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x118) = 0x3a0;
            r[2].ud[0] = 0x40;
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x11c) = r[2].uw[0];
            r[8].ud[0] = r[21].ud[0] & 0xff;
            r[4].ud[0] = sx(call.sp() + 0x110);
            r[5].ud[0] = 0x14;
            r[6] = r[5];
            r[7] = r[5];
            if (call.callGuest(8, 0x12fa70, 0x1f4c10)) // MGFillBox
                return;
        L1f4c10:
            r[2].ud[0] = sx(((((r[18].uw[0] << 1) + r[18].uw[0]) << 2) + r[18].uw[0]) << 2);
            bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[23].uw[0]);
            if (r[23].ud[0] == 0)
            {
                call.ctx->pc = 0x1f4c30; bozo_break(call.ram, call.ctx, call.rt, 0x7);
            }
            r[18].ud[0] = call.ctx->lo;
            r[16].ud[0] = sx((r[16].uw[0] + 0x8) << 4);
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x120) = r[16].uw[0];
            r[17].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[17].uw[0] + 0xc) >> 1) << 4);
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x124) = r[17].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x128) = 0x340;
            r[2].ud[0] = 0x20;
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x12c) = r[2].uw[0];
            r[8].ud[0] = r[21].ud[0] & 0xff;
            r[4].ud[0] = sx(call.sp() + 0x120);
            r[5].ud[0] = 0x4f;
            r[6] = r[5];
            r[7] = r[5];
            if (call.callGuest(8, 0x12fa70, 0x1f4c80)) // MGFillBox
                return;
        L1f4c80:
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x130) = r[16].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x134) = r[17].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x138) = r[18].uw[0] << 4;
            r[2].ud[0] = 0x20;
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x13c) = r[2].uw[0];
            r[8].ud[0] = r[21].ud[0] & 0xff;
            r[4].ud[0] = sx(call.sp() + 0x130);
            r[5].ud[0] = 0xc8;
            r[6].ud[0] = 0xef;
            r[7].ud[0] = 0xf2;
            if (call.callGuest(8, 0x12fa70, 0x1f4cb4)) // MGFillBox
                return;
        }
    L1f4cb4:
        f[23] = DC_MEMBER(FloatSaves, f23, call.ram, call.sp() + 0xc);
        f[22] = DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x8);
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0x140, saves);
    }
    DC_RESUMES(0x1f4870, 0x1f4988, 0x1f499c, 0x1f4a0c, 0x1f4a28, 0x1f4a6c, 0x1f4ad8, 0x1f4b20, 0x1f4b40, 0x1f4b88,
               0x1f4b9c, 0x1f4bc8, 0x1f4c10, 0x1f4c80, 0x1f4cb4);

    // void DngComStatus(int, int, int, int): the character's status drawn in the main menu.
    DC_ROUTINE(0x1f4d00, "DngComStatus__Fiiii", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0xa0}, {30, 0x90}, {23, 0x80}, {22, 0x70},
                                                                    {21, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30},
                                                                    {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1f4d60: goto L1f4d60;
        case 0x1f4efc: goto L1f4efc;
        case 0x1f4f50: goto L1f4f50;
        case 0x1f4fa4: goto L1f4fa4;
        case 0x1f4ffc: goto L1f4ffc;
        case 0x1f5034: goto L1f5034;
        case 0x1f50a0: goto L1f50a0;
        case 0x1f50b4: goto L1f50b4;
        case 0x1f5100: goto L1f5100;
        case 0x1f5110: goto L1f5110;
        case 0x1f5138: goto L1f5138;
        case 0x1f5148: goto L1f5148;
        case 0x1f5168: goto L1f5168;
        case 0x1f4ec0: goto L1f4ec0;
        case 0x1f51a0: goto L1f51a0;
        case 0x1f5218: goto L1f5218;
        case 0x1f51c8: goto L1f51c8;
        case 0x1f527c: goto L1f527c;
        case 0x1f52a0: goto L1f52a0;
        case 0x1f531c: goto L1f531c;
        case 0x1f52c4: goto L1f52c4;
        case 0x1f5340: goto L1f5340;
        case 0x1f5380: goto L1f5380;
        case 0x1f53e4: goto L1f53e4;
        default: break;
        }
        call.open(0x250, saves);
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        DC_MEMBER(ArgSpills, r4, call.ram, call.sp() + 0xfc) = r[4].uw[0];
        r[21] = r[5];
        r[23] = r[6];
        r[20] = r[7];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29d4d8;
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x1f4d60)) // CTextureManager::GetTexture
            return;
    L1f4d60:
        r[16] = r[2];
        r[17].ud[0] = sx(DC_MEMBER(ArgSpills, r4, call.ram, call.sp() + 0xfc) - 0x6);
        dword(call, call.sp() + 0x230) = dword(call, call.gpRelative(-0x77c0));
        r[7].ud[0] = sx(w.menuUserStatus);
        r[6].ud[0] = sx((r[23].uw[0] << 1) + r[7].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, hp, call.ram, r[6].uw[0] + 0x12)));
        f[20] = bozo::ps2f::fromInt(r[3].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, hpMax, call.ram, r[6].uw[0] + 0x6)));
        f[21] = bozo::ps2f::fromInt(r[3].uw[0]);
        r[3].ud[0] = 0x3f800000;
        f[0] = r[3].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[21], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L1f4dc8;
        }
        r[3].ud[0] = 0x42000000;
        f[21] = r[3].uw[0];
    L1f4dc8:
        r[6].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_ELEMENT(CDngStatusData, weaponSlots, call.ram, (r[23].uw[0] + r[7].uw[0]) + 0x4340)));
        r[3].ud[0] = 0xaa8;
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[23].uw[0], r[3].uw[0]);
        r[7].ud[0] = sx((r[7].uw[0] + r[3].uw[0]) + 0x450c);
        r[3].ud[0] = sx(r[7].uw[0] + (((r[6].uw[0] << 5) - r[6].uw[0]) << 3));
        if (r[3].ud[0] != 0)
        {
            f[1] = DC_MEMBER(WeaponHave, whp, call.ram, r[3].uw[0] + 0x10);
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(WeaponHave, maxWhp, call.ram, r[3].uw[0] + 0xc)));
            f[2] = bozo::ps2f::fromInt(r[2].uw[0]);
            r[2].ud[0] = 0x3f800000;
            f[0] = r[2].uw[0];
            {
                const bool c = bozo::ps2f::lt(f[2], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L1f4e30;
            }
            r[2].ud[0] = 0x42000000;
            f[2] = r[2].uw[0];
        L1f4e30:
            r[2].ud[0] = 0x290000;
            r[2].ud[0] = 0x292e60;
            r[3].ud[0] = sx(call.sp() + 0x100);
            lq(call.ram, r[2].uw[0], &r[2]);
            sq(call.ram, r[3].uw[0], &r[2]);
            DC_MEMBER(DngComStatusFrame, gauges[0], call.ram, call.sp() + 0x100) = f[20];
            DC_MEMBER(DngComStatusFrame, gauges[1], call.ram, call.sp() + 0x104) = f[21];
            DC_MEMBER(DngComStatusFrame, gauges[2], call.ram, call.sp() + 0x108) = f[1];
            DC_MEMBER(DngComStatusFrame, gauges[3], call.ram, call.sp() + 0x10c) = f[2];
            r[3].ud[0] = sx(call.sp() + 0x238);
            dword(call, r[3].uw[0]) = dword(call, call.gpRelative(-0x77b8));
            r[2].ud[0] = 0x290000;
            r[2].ud[0] = 0x292e70;
            r[6].ud[0] = sx(call.sp() + 0x110);
            lq(call.ram, r[2].uw[0], &r[3]);
            r[2].ud[0] = dngComStatusInit(call.ram).dword10;
            sq(call.ram, r[6].uw[0], &r[3]);
            dword(call, r[6].uw[0] + 0x10) = r[2].ud[0];
            r[3].ud[0] = sx(call.sp() + 0x240);
            dword(call, r[3].uw[0]) = dword(call, call.gpRelative(-0x77b0));
            DC_MEMBER(DngComStatusFrame, gaugeY, call.ram, call.sp() + 0xc0) = 0x50;
            r[2].ud[0] = r[21].ud[0] & 0x1;
            if (sd(r[21].ud[0]) < 0)
            {
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = sx(r[2].uw[0] - 0x2);
                }
            }
            if (r[2].ud[0] == 0)
            {
                r[21].ud[0] = sx(r[21].uw[0] - 0x1);
            }
            r[18] = {};
            goto L1f517c;
            for (;;)
            {
            L1f4ec0:
                DC_MEMBER(DngComStatusFrame, pairOffset, call.ram, call.sp() + 0xd0) = r[18].uw[0] << 3;
                r[30].ud[0] = sx((DC_MEMBER(DngComStatusFrame, pairOffset, call.ram, call.sp() + 0xd0) + call.sp()) + 0x104);
                f[1] = bozo::fmul(call.ctx, 0x43140000u, word(call, r[30].uw[0]));
                r[19].ud[0] = sx(r[18].uw[0] << 2);
                r[2].ud[0] = sx(r[19].uw[0] + call.sp());
                f[0] = DC_ELEMENT(DngComStatusFrame, gaugeScales, call.ram, r[2].uw[0] + 0x238);
                f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
                if (call.callGuest(8, 0x1110b0, 0x1f4efc)) // fptosi
                    return;
            L1f4efc:
                r[22] = r[2];
                r[4].ud[0] = 0x10;
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x150) = r[4].uw[0];
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x154) = 0xb0;
                r[3].ud[0] = 4;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x158) = r[3].uw[0];
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x15c) = r[4].uw[0];
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x140) = r[17].uw[0] + 0x10;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x144) = r[21].uw[0] + 0x5;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x148) = r[3].uw[0];
                r[2].ud[0] = 0xf;
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x14c) = r[2].uw[0];
                r[4] = r[16];
                r[5].ud[0] = sx(call.sp() + 0x140);
                r[6].ud[0] = sx(call.sp() + 0x150);
                r[7] = r[20];
                if (call.callGuest(8, 0x22cf20, 0x1f4f50)) // DrawMenu2DSprite
                    return;
            L1f4f50:
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x170) = 0x14;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x174) = 0xb0;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x178) = 4;
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x17c) = 0x10;
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x160) = r[17].uw[0] + 0x14;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x164) = r[21].uw[0] + 0x5;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x168) = r[22].uw[0];
                r[2].ud[0] = 0xf;
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x16c) = r[2].uw[0];
                r[4] = r[16];
                r[5].ud[0] = sx(call.sp() + 0x160);
                r[6].ud[0] = sx(call.sp() + 0x170);
                r[7] = r[20];
                if (call.callGuest(8, 0x22cf20, 0x1f4fa4)) // DrawMenu2DSprite
                    return;
            L1f4fa4:
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x190) = 0x18;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x194) = 0xb0;
                r[3].ud[0] = 4;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x198) = r[3].uw[0];
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x19c) = 0x10;
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x180) = (r[17].uw[0] + 0x13) + r[22].uw[0];
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x184) = r[21].uw[0] + 0x5;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x188) = r[3].uw[0];
                r[2].ud[0] = 0xf;
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x18c) = r[2].uw[0];
                r[4] = r[16];
                r[5].ud[0] = sx(call.sp() + 0x180);
                r[6].ud[0] = sx(call.sp() + 0x190);
                r[7] = r[20];
                if (call.callGuest(8, 0x22cf20, 0x1f4ffc)) // DrawMenu2DSprite
                    return;
            L1f4ffc:
                DC_MEMBER(DngComStatusFrame, gauge, call.ram, call.sp() + 0xe0) = (DC_MEMBER(DngComStatusFrame, pairOffset, call.ram, call.sp() + 0xd0) + call.sp()) + 0x100;
                r[2].ud[0] = sx(DC_MEMBER(DngComStatusFrame, gauge, call.ram, call.sp() + 0xe0));
                f[1] = bozo::fmul(call.ctx, bozo::ps2f::fromInt(r[22].uw[0]), DC_ELEMENT(DngComStatusFrame, gauges, call.ram, r[2].uw[0]));
                f[0] = word(call, r[30].uw[0]);
                f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
                if (call.callGuest(8, 0x1110b0, 0x1f5034)) // fptosi
                    return;
            L1f5034:
                DC_MEMBER(DngComStatusFrame, barWidth, call.ram, call.sp() + 0xbc) = r[2].uw[0];
                if (r[18].ud[0] == 0)
                {
                    f[0] = bozo::fmul(call.ctx, gpWord(call, -0x7d70), f[21]);
                    {
                        const bool c = bozo::ps2f::lt(f[20], f[0]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L1f5068;
                    }
                    r[3].ud[0] = sx(r[19].uw[0] + call.sp());
                    r[2].ud[0] = sx(DC_ELEMENT(DngComStatusFrame, colourSteps, call.ram, r[3].uw[0] + 0x240) + 0x1);
                    DC_ELEMENT(DngComStatusFrame, colourSteps, call.ram, r[3].uw[0] + 0x240) = r[2].uw[0];
                L1f5068:
                    f[0] = bozo::fmul(call.ctx, gpWord(call, -0x7db8), f[21]);
                    {
                        const bool c = bozo::ps2f::lt(f[20], f[0]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L1f5090;
                    }
                    r[3].ud[0] = sx(r[19].uw[0] + call.sp());
                    r[2].ud[0] = sx(DC_ELEMENT(DngComStatusFrame, colourSteps, call.ram, r[3].uw[0] + 0x240) + 0x1);
                    DC_ELEMENT(DngComStatusFrame, colourSteps, call.ram, r[3].uw[0] + 0x240) = r[2].uw[0];
                }
            L1f5090:
                r[2].ud[0] = sx(r[19].uw[0] + call.sp());
                r[4].ud[0] = sx(DC_ELEMENT(DngComStatusFrame, colourSteps, call.ram, r[2].uw[0] + 0x240));
                if (call.callGuest(8, 0x1f3ee0, 0x1f50a0)) // GetGradationColorInfo2
                    return;
            L1f50a0:
                r[4].ud[0] = sx(call.sp() + 0x130);
                r[5] = r[2];
                r[6].ud[0] = 0x10;
                if (call.callGuest(8, 0x1033b0, 0x1f50b4)) // memcpy
                    return;
            L1f50b4:
                DC_MEMBER(SpriteRgba, alpha, call.ram, call.sp() + 0x13f) = static_cast<uint8_t>(r[20].uw[0]);
                DC_MEMBER(SpriteRgba, alpha, call.ram, call.sp() + 0x13b) = static_cast<uint8_t>(r[20].uw[0]);
                DC_MEMBER(SpriteRgba, alpha, call.ram, call.sp() + 0x137) = static_cast<uint8_t>(r[20].uw[0]);
                DC_MEMBER(SpriteRgba, alpha, call.ram, call.sp() + 0x133) = static_cast<uint8_t>(r[20].uw[0]);
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x1a0) = r[17].uw[0] + 0x14;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x1a4) = r[21].uw[0] + 0x6;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x1a8) = DC_MEMBER(DngComStatusFrame, barWidth, call.ram, call.sp() + 0xbc);
                r[2].ud[0] = 6;
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x1ac) = r[2].uw[0];
                r[4].ud[0] = sx(call.sp() + 0x1a0);
                r[5].ud[0] = sx(call.sp() + 0x130);
                r[6].ud[0] = sx(call.sp() + 0x134);
                r[7].ud[0] = sx(call.sp() + 0x138);
                r[8].ud[0] = sx(call.sp() + 0x13c);
                if (call.callGuest(8, 0x22d3d0, 0x1f5100)) // DrawMenuColorGradation
                    return;
            L1f5100:
                r[2].ud[0] = sx(r[17].uw[0] + 0x4c);
                r[19].ud[0] = sx(r[2].uw[0] + r[22].uw[0]);
                goto L1f5114;
                for (;;)
                {
                L1f5110:
                    r[19].ud[0] = sx(r[19].uw[0] - 0x1);
                L1f5114:
                    r[2].ud[0] = sd(sx(DC_MEMBER(ArgSpills, r4, call.ram, call.sp() + 0xfc) + 0x9a)) < sd(r[19].ud[0]) ? 1 : 0;
                    if (r[2].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x1f5110))
                        return;
                }
                r[2].ud[0] = sx(DC_MEMBER(DngComStatusFrame, gauge, call.ram, call.sp() + 0xe0));
                f[12] = DC_ELEMENT(DngComStatusFrame, gauges, call.ram, r[2].uw[0]);
                if (call.callGuest(8, 0x22abc0, 0x1f5138)) // GetDispVolumeForFloat
                    return;
            L1f5138:
                DC_MEMBER(DngComStatusFrame, shown[0], call.ram, call.sp() + 0x248) = r[2].uw[0];
                f[12] = word(call, r[30].uw[0]);
                if (call.callGuest(8, 0x22abc0, 0x1f5148)) // GetDispVolumeForFloat
                    return;
            L1f5148:
                DC_MEMBER(DngComStatusFrame, shown[1], call.ram, call.sp() + 0x24c) = r[2].uw[0];
                r[6].ud[0] = sx(r[21].uw[0] + 0x6);
                r[4].ud[0] = sx(call.sp() + 0x248);
                r[5] = r[19];
                r[7].ud[0] = 1;
                r[8] = r[20];
                if (call.callGuest(8, 0x20b1b0, 0x1f5168)) // DrawStatusNumberNowAndMax
                    return;
            L1f5168:
                r[21].ud[0] = sx(r[21].uw[0] + 0x10);
                r[2].ud[0] = sx(DC_MEMBER(DngComStatusFrame, gaugeY, call.ram, call.sp() + 0xc0) + 0x10);
                DC_MEMBER(DngComStatusFrame, gaugeY, call.ram, call.sp() + 0xc0) = r[2].uw[0];
                r[18].ud[0] = sx(r[18].uw[0] + 0x1);
            L1f517c:
                r[2].ud[0] = sd(r[18].ud[0]) < 2 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1f4ec0))
                    return;
            }
            r[19].ud[0] = sx(r[23].uw[0] << 2);
            r[2].ud[0] = sx(r[19].uw[0] + w.menuUserStatus);
            f[12] = DC_ELEMENT(CDngStatusData, waterMax, call.ram, r[2].uw[0] + 0x42ec);
            if (call.callGuest(8, 0x1110b0, 0x1f51a0)) // fptosi
                return;
        L1f51a0:
            r[3].ud[0] = 0xa;
            bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
            if (r[3].ud[0] == 0)
            {
                call.ctx->pc = 0x1f51b0; bozo_break(call.ram, call.ctx, call.rt, 0x7);
            }
            r[23].ud[0] = call.ctx->lo;
            r[18].ud[0] = sx(r[17].uw[0] + 0x12);
            r[22] = {};
            goto L1f5220;
            for (;;)
            {
            L1f51c8:
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x1c0) = 0x22;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x1c4) = 0x9c;
                r[3].ud[0] = 0x12;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x1c8) = r[3].uw[0];
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x1cc) = 0x14;
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x1b0) = r[18].uw[0];
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x1b4) = r[21].uw[0] + 0x5;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x1b8) = r[3].uw[0];
                r[2].ud[0] = 0x13;
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x1bc) = r[2].uw[0];
                r[4] = r[16];
                r[5].ud[0] = sx(call.sp() + 0x1b0);
                r[6].ud[0] = sx(call.sp() + 0x1c0);
                r[7] = r[20];
                if (call.callGuest(8, 0x22cf20, 0x1f5218)) // DrawMenu2DSprite
                    return;
            L1f5218:
                r[18].ud[0] = sx(r[18].uw[0] + 0x12);
                r[22].ud[0] = sx(r[22].uw[0] + 0x1);
            L1f5220:
                r[2].ud[0] = sd(r[22].ud[0]) < sd(sx(r[23].uw[0] - 0x1)) ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1f51c8))
                    return;
            }
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x1e0) = 0x34;
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x1e4) = 0x9c;
            r[4].ud[0] = 0x18;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x1e8) = r[4].uw[0];
            r[3].ud[0] = 0x14;
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x1ec) = r[3].uw[0];
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x1d0) = r[18].uw[0];
            r[2].ud[0] = sx(r[21].uw[0] + 0x5);
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x1d4) = r[2].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x1d8) = r[4].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x1dc) = r[3].uw[0];
            r[4] = r[16];
            r[5].ud[0] = sx(call.sp() + 0x1d0);
            r[6].ud[0] = sx(call.sp() + 0x1e0);
            r[7] = r[20];
            if (call.callGuest(8, 0x22cf20, 0x1f527c)) // DrawMenu2DSprite
                return;
        L1f527c:
            r[22].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(((r[20].uw[0] << 2) + r[20].uw[0]) << 4) >> 7));
            r[2].ud[0] = sx(r[19].uw[0] + w.menuUserStatus);
            f[12] = DC_ELEMENT(CDngStatusData, water, call.ram, r[2].uw[0] + 0x4304);
            if (call.callGuest(8, 0x1110b0, 0x1f52a0)) // fptosi
                return;
        L1f52a0:
            r[3].ud[0] = 0xa;
            bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
            if (r[3].ud[0] == 0)
            {
                call.ctx->pc = 0x1f52b0; bozo_break(call.ram, call.ctx, call.rt, 0x7);
            }
            r[18].ud[0] = call.ctx->lo;
            r[20] = {};
            goto L1f5320;
            for (;;)
            {
            L1f52c4:
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x200) = 0;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x204) = 0x88;
                r[5].ud[0] = 0x10;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x208) = r[5].uw[0];
                r[4].ud[0] = 0x14;
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x20c) = r[4].uw[0];
                r[3].ud[0] = sx(r[17].uw[0] + 0x13);
                r[2].ud[0] = sx(r[3].uw[0] + (((r[20].uw[0] << 3) + r[20].uw[0]) << 1));
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x1f0) = r[2].uw[0];
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x1f4) = r[21].uw[0];
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x1f8) = r[5].uw[0];
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x1fc) = r[4].uw[0];
                r[4] = r[16];
                r[5].ud[0] = sx(call.sp() + 0x1f0);
                r[6].ud[0] = sx(call.sp() + 0x200);
                r[7] = r[22];
                if (call.callGuest(8, 0x22cf20, 0x1f531c)) // DrawMenu2DSprite
                    return;
            L1f531c:
                r[20].ud[0] = sx(r[20].uw[0] + 0x1);
            L1f5320:
                r[2].ud[0] = sd(r[20].ud[0]) < sd(r[18].ud[0]) ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1f52c4))
                    return;
            }
            r[2].ud[0] = sx(r[19].uw[0] + w.menuUserStatus);
            f[12] = DC_ELEMENT(CDngStatusData, water, call.ram, r[2].uw[0] + 0x4304);
            if (call.callGuest(8, 0x1110b0, 0x1f5340)) // fptosi
                return;
        L1f5340:
            r[3].ud[0] = 0xa;
            bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
            r[3].ud[0] = call.ctx->hi;
            if (r[3].ud[0] != 0)
            {
                f[1] = bozo::ps2f::fromInt(r[3].uw[0]);
                r[2].ud[0] = 0x40200000;
                f[0] = r[2].uw[0];
                f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
                if (call.callGuest(8, 0x1110b0, 0x1f5380)) // fptosi
                    return;
            L1f5380:
                r[2].ud[0] = sx(3u - r[2].uw[0]);
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x220) = r[2].uw[0] << 4;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x224) = 0x88;
                r[5].ud[0] = 0x10;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x228) = r[5].uw[0];
                r[4].ud[0] = 0x14;
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x22c) = r[4].uw[0];
                r[3].ud[0] = sx(r[17].uw[0] + 0x13);
                r[2].ud[0] = sx(r[3].uw[0] + (((r[18].uw[0] << 3) + r[18].uw[0]) << 1));
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x210) = r[2].uw[0];
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x214) = r[21].uw[0];
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x218) = r[5].uw[0];
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x21c) = r[4].uw[0];
                r[4] = r[16];
                r[5].ud[0] = sx(call.sp() + 0x210);
                r[6].ud[0] = sx(call.sp() + 0x220);
                r[7] = r[22];
                if (call.callGuest(8, 0x22cf20, 0x1f53e4)) // DrawMenu2DSprite
                    return;
            }
        }
    L1f53e4:
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0x250, saves);
    }
    DC_RESUMES(0x1f4d00, 0x1f4d60, 0x1f4efc, 0x1f4f50, 0x1f4fa4, 0x1f4ffc, 0x1f5034, 0x1f50a0, 0x1f50b4, 0x1f5100,
               0x1f5110, 0x1f5138, 0x1f5148, 0x1f5168, 0x1f4ec0, 0x1f51a0, 0x1f5218, 0x1f51c8, 0x1f527c, 0x1f52a0,
               0x1f531c, 0x1f52c4, 0x1f5340, 0x1f5380, 0x1f53e4);

    // int NowGetGameFlagForBtlMenu(int): a game flag for the menu.
    DC_FUNCTION(0x20bec0, "NowGetGameFlagForBtlMenu__Fi", int, NowGetGameFlagForBtlMenu, (int a0))
    {
        World &w = world();
        if (a0 != 1 && a0 != 5)
            return a0;
        if (w.edInterior == 1)
            return 2;
        if (Pointer<CDngStatusData>(w.menuUserStatus)->gotItemEE)
            return a0;
        if (!CSaveData_QuestDungeon(w.saveDataPtr, 0, 0))
            return 11;
        if (!Pointer<CDngStatusData>(w.menuUserStatus)->gotItemEE)
            return 10;
        return a0;
    }

    // int GetNowActiveCharaStatus(int): the active character's status (menuUserStatus' + 0x42C8).
    DC_FUNCTION(0x20dec0, "GetNowActiveCharaStatus__Fi", int, GetNowActiveCharaStatus, (int a0))
    {
        World &w = world();
        Pointer<CDngStatusData> menuUserStatus(w.menuUserStatus);
        if (!menuUserStatus)
            return 0;
        return menuUserStatus->statusErrors[a0];
    }

    // void SetNowCharaMotionNo(int): the menu character's motion set.
    DC_FUNCTION(0x20def0, "SetNowCharaMotionNo__Fi", void, SetNowCharaMotionNo, (int a0))
    {
        Frame<0x40> frame;
        World &w = world();
        int nowActiveCharaStatus = GetNowActiveCharaStatus(a0);
        Pointer<CDngStatusData> dngStatusData((a0 << 1) + w.menuUserStatus);
        Float f = Float(int16_t(dngStatusData->hpMax[0]));
        Float f2 = Float(int16_t(dngStatusData->hp[0]));
        int motionNo = menuCharaFrame().motionNo;
        int n = frame + 0x30;
        Float speed2 = asFloat(motionStepSpeeds().speed2);
        *Pointer<uint64_t>(n) = *Pointer<uint64_t>(0x293a98);
        *Pointer<uint32_t>(n + 8) = speed2.bits;
        int n2 = motionNo;
        Float f3 = asFloat(*Pointer<uint32_t>(0x2a1a80)) * f;
        if (f2 >= f3)
            n2 = 0;
        if (nowActiveCharaStatus & 16 || nowActiveCharaStatus & 2 || f2 < f3)
            n2 = 1;
        if (n2 != motionNo)
        {
            menuCharaFrame().motionNo = n2;
            menuCharaFrame().motionFlags = 0;
            menuCharaFrame().motionOverride = Float(-1.0f).bits;
            motionNo = n2;
        }
        int motionInfo = CCharacter_GetMotionInfo(0x1d90480, motionNo);
        int n3 = (GetNowMotionStepCnt(nowActiveCharaStatus) << 2) + (frame + 0);
        *Pointer<uint32_t>(motionInfo + 8) = *Pointer<uint32_t>(n3 + 48);
    }

    // void DrawBtlMenuLRCursor(int, int, int, int): the menu's L / R cursor drawn.
    DC_FUNCTION(0x1f9f10, "DrawBtlMenuLRCursor__Fiiii", void, DrawBtlMenuLRCursor, (int a0, int a1, int a2, int a3))
    {
        Frame<0xa0> frame;
        World &w = world();
        int fptosi2 = fptosi(Float(a1) + 4.0f * sinf(dptofp(dpdiv(dpmul(*Pointer<uint64_t>(0x2a1820), dpsub(litodp(int(w.cursorVibeCnt) % 79), 0x4044000000000000)), 0x4044000000000000))));
        Pointer<IntRect>(frame + 0x70)->x = 98;
        Member(IntRect, y, frame + 0x74) = 20;
        int n = frame + 0x78;
        Member(IntRect, w, uint32_t(n)) = 26;
        int n2 = frame + 0x7c;
        Member(IntRect, h, uint32_t(n2)) = 24;
        Pointer<IntRect>(frame + 0x80)->x = a0;
        Member(IntRect, y, frame + 0x84) = fptosi2;
        Member(IntRect, w, frame + 0x88) = Member(IntRect, w, uint32_t(n));
        Member(IntRect, h, frame + 0x8c) = Member(IntRect, h, uint32_t(n2));
        DrawMenu2DSprite(w.perBrdTexture, frame + 0x80, frame + 0x70, a3);
        Pointer<IntRect>(frame + 0x70)->x += Member(IntRect, w, uint32_t(n));
        Pointer<IntRect>(frame + 0x90)->x = a0 + a2;
        Member(IntRect, y, frame + 0x94) = fptosi2;
        Member(IntRect, w, frame + 0x98) = Member(IntRect, w, uint32_t(n));
        Member(IntRect, h, frame + 0x9c) = Member(IntRect, h, uint32_t(n2));
        DrawMenu2DSprite(w.perBrdTexture, frame + 0x90, frame + 0x70, a3);
    }

    // void MenuClsMes::Draw1(int, int, int): a menu message drawn.
    DC_FUNCTION(0x20b9e0, "Draw1__10MenuClsMesFiii", void, MenuClsMes_Draw1, (Pointer<MenuClsMes> self, int a1, int a2, int a3))
    {
        Frame<0x170> frame;
        World &w = world();
        if (!self->clsMes)
            return;
        if (!self->weapon)
            return;
        int mode = int8_t(self->mode);
        if (mode != 2 && mode != 1)
            return;
        int statusFlags = self->statusFlags;
        if (!statusFlags)
            return;
        if (statusFlags == 1)
            return;
        int statusCount = int16_t(self->statusCount);
        int i = a2 - (((statusCount << 2) + statusCount) << 1);
        Pointer<IntRect>(frame + 0x100)->x = 128;
        Member(IntRect, y, frame + 0x104) = 104;
        Member(IntRect, w, frame + 0x108) = 82;
        Member(IntRect, h, frame + 0x10c) = 24;
        Pointer<IntRect>(frame + 0xf0)->x = a1 + 30;
        Member(IntRect, y, frame + 0xf4) = i - 23;
        Member(IntRect, w, frame + 0xf8) = 82;
        Member(IntRect, h, frame + 0xfc) = 23;
        DrawMenu2DSprite(w.perBrdTexture, frame + 0xf0, frame + 0x100, int16_t(self->alpha));
        Pointer<IntRect>(frame + 0x120)->x = 128;
        Member(IntRect, y, frame + 0x124) = 128;
        Member(IntRect, w, frame + 0x128) = 32;
        Member(IntRect, h, frame + 0x12c) = 32;
        Pointer<IntRect>(frame + 0x110)->x = a1 - 36;
        Member(IntRect, y, frame + 0x114) = a2 - 10;
        Member(IntRect, w, frame + 0x118) = 32;
        Member(IntRect, h, frame + 0x11c) = 32;
        DrawMenu2DSprite(w.perBrdTexture, frame + 0x110, frame + 0x120, int16_t(self->alpha));
        Pointer<IntRect>(frame + 0xb0)->x = 32;
        int n = frame + 0xb4;
        Member(IntRect, y, uint32_t(n)) = 128;
        int n2 = frame + 0xb8;
        Member(IntRect, w, uint32_t(n2)) = 32;
        int n3 = frame + 0xbc;
        Member(IntRect, h, uint32_t(n3)) = 24;
        Pointer<IntRect>(frame + 0xc0)->x = 64;
        int n4 = frame + 0xc4;
        Member(IntRect, y, uint32_t(n4)) = 128;
        Member(IntRect, w, frame + 0xc8) = 20;
        Member(IntRect, h, frame + 0xcc) = 24;
        Pointer<IntRect>(frame + 0xd0)->x = 120;
        Member(IntRect, y, frame + 0xd4) = 128;
        Member(IntRect, w, frame + 0xd8) = 8;
        Member(IntRect, h, frame + 0xdc) = 24;
        Pointer<IntRect>(frame + 0xe0)->x = 236;
        Member(IntRect, y, frame + 0xe4) = 80;
        Member(IntRect, w, frame + 0xe8) = 20;
        Member(IntRect, h, frame + 0xec) = 20;
        uint32_t texture2 = CTextureManager_GetTexture2(0x1c75870, 0x29d4f8, -1);
        for (int i2 = 1; turn(i2 < 14); i2++)
        {
            if (i2 == 8)
                Pointer<IntRect>(frame + 0xe0)->x -= Member(IntRect, w, frame + 0xe8);
            if (self->statusFlags & (1 << (i2 & 31)))
            {
                if (IsWeaponOptionGoodOrBad(i2))
                {
                    Member(IntRect, y, frame + 0xd4) = 128;
                    Member(IntRect, y, uint32_t(n4)) = 128;
                    Member(IntRect, y, uint32_t(n)) = 128;
                }
                else
                {
                    Member(IntRect, y, frame + 0xd4) = 104;
                    Member(IntRect, y, uint32_t(n4)) = 104;
                    Member(IntRect, y, uint32_t(n)) = 104;
                }
                int i3 = i2;
                if (i2 >= 8)
                    i3 = i2 - 7;
                if (i2 == 8 && i3 == 1)
                    i3++;
                if (i2 == 9 && i3 == 2)
                    i3--;
                Member(IntRect, y, frame + 0xe4) = Member(IntRect, h, frame + 0xec) * (i3 - 1) + 80;
                Pointer<IntRect>(frame + 0x130)->x = a1;
                Member(IntRect, y, frame + 0x134) = i;
                Member(IntRect, w, frame + 0x138) = Member(IntRect, w, uint32_t(n2));
                Member(IntRect, h, frame + 0x13c) = Member(IntRect, h, uint32_t(n3));
                DrawMenu2DSprite(w.perBrdTexture, frame + 0x130, frame + 0xb0, int16_t(self->alpha));
                Pointer<IntRect>(frame + 0x140)->x = a1 + Member(IntRect, w, uint32_t(n2));
                Member(IntRect, y, frame + 0x144) = i;
                Member(IntRect, w, frame + 0x148) = 100;
                Member(IntRect, h, frame + 0x14c) = Member(IntRect, h, frame + 0xcc);
                DrawMenu2DSprite(w.perBrdTexture, frame + 0x140, frame + 0xc0, int16_t(self->alpha));
                Pointer<IntRect>(frame + 0x150)->x = a1 + Member(IntRect, w, uint32_t(n2)) + 100;
                Member(IntRect, y, frame + 0x154) = i;
                Member(IntRect, w, frame + 0x158) = Member(IntRect, w, frame + 0xd8);
                Member(IntRect, h, frame + 0x15c) = Member(IntRect, h, frame + 0xdc);
                DrawMenu2DSprite(w.perBrdTexture, frame + 0x150, frame + 0xd0, int16_t(self->alpha));
                Pointer<IntRect>(frame + 0x160)->x = a1 + 2;
                Member(IntRect, y, frame + 0x164) = i + 2;
                Member(IntRect, w, frame + 0x168) = 20;
                Member(IntRect, h, frame + 0x16c) = 21;
                DrawMenu2DSprite(texture2, frame + 0x160, frame + 0xe0, int16_t(self->alpha));
                i += int(Member(IntRect, h, uint32_t(n3)));
            }
        }
        MenuTextureReload(Pointer<ClsMes>(self->clsMes)->fontTexture);
        int n5 = a1 + 11;
        int statusCount2 = int16_t(self->statusCount);
        int i4 = a2 - (((statusCount2 << 2) + statusCount2) << 1);
        int i5 = 0;
        for (;;)
        {
            if (i5 >= int16_t(self->statusCount))
            {
                Pointer<ClsMes>(self->clsMes)->alpha = int16_t(self->alpha);
                ClsMes_DrawMesWin(self->clsMes);
                return;
            }
            loopTurned();
            Pointer<ClsMes> clsMes(self->clsMes);
            int mesLen_system = ClsMes_GetMesLen_system(clsMes, clsMes->textVars[i5]);
            int n6 = n5 + 17 - ((mesLen_system << 2) + mesLen_system);
            int clsMes2 = self->clsMes;
            if (i5 >= 0 && i5 < 10)
            {
                int n7 = (i5 << 3) + clsMes2;
                Pointer<MesLinePos>(n7 + 5968)->x = n6;
                Member(MesLinePos, y, uint32_t(n7 + 5972)) = i4;
            }
            i5++;
            i4 += int(Member(IntRect, h, uint32_t(n3)));
        }
    }

    // void InitMenuMesSet(int, short *): the menu's message set up.
    DC_FUNCTION(0x22c140, "InitMenuMesSet__FiPs", void, InitMenuMesSet, (int a0, int a1))
    {
        World &w = world();
        commonMenuMes1().glyphBuf = 0x1cf8b40;
        commonMenuMes2().glyphBuf = 0x1cf8c40;
        commonMenuMes3().glyphBuf = 0x1cf8d40;
        atoraNameMes().glyphBuf = 0x1cf8e40;
        commonMenuMes1().cols = 70;
        commonMenuMes1().rows = 10;
        commonMenuMes1().lineCount = 0;
        commonMenuMes1().textWidthPx = 0;
        commonMenuMes1().textHeightPx = 0;
        commonMenuMes1().fade = 0;
        commonMenuMes1().fadeIn = 1;
        commonMenuMes1().textSpeed = commonMenuMes1().textSpeedNormal;
        commonMenuMes1().pageEnd = 0;
        commonMenuMes1().shownChars = 0;
        commonMenuMes1().entriesDone = 0;
        commonMenuMes1().pageStart = 0;
        commonMenuMes1().pageLast = 0;
        ClsMes_InitMesWinTbl(0x1da0b90);
        commonMenuMes1().clutDefault = commonMenuMes1().clutNow;
        commonMenuMes1().waitFrames = 0;
        commonMenuMes1().pageFrames = 0;
        commonMenuMes1().pageAutoFrames = 0;
        commonMenuMes1().mesId = -1;
        commonMenuMes1().alpha = 128;
        for (int i = 0; turn(i < 10); i++)
            Element(ClsMes, textVars, uint32_t((i << 2) + 0x1da2270)) = -1;
        for (int i2 = 0; turn(i2 < 8); i2++)
            Element(ClsMes, numbers, uint32_t((i2 << 2) + 0x1da2298)) = 0;
        commonMenuMes1().number = 0;
        commonMenuMes1().numberSigned = 0;
        commonMenuMes1().numberZero = 1;
        commonMenuMes1().numberNarrow = 0;
        commonMenuMes1().extraW = -1;
        commonMenuMes1().extraH = -1;
        commonMenuMes1().cursorLine = -1;
        commonMenuMes1().cursorY = 0;
        commonMenuMes1().cursorOnly = 0;
        for (int i3 = 0; turn(i3 < 10); i3++)
        {
            int n = i3 << 3;
            Pointer<MesLinePos>(n + 0x1da22e0)->x = -1;
            Member(MesLinePos, y, uint32_t(n + 0x1da22e4)) = -1;
        }
        commonMenuMes2().cols = 70;
        commonMenuMes2().rows = 10;
        commonMenuMes2().lineCount = 0;
        commonMenuMes2().textWidthPx = 0;
        commonMenuMes2().textHeightPx = 0;
        commonMenuMes2().fade = 0;
        commonMenuMes2().fadeIn = 1;
        commonMenuMes2().textSpeed = commonMenuMes2().textSpeedNormal;
        commonMenuMes2().pageEnd = 0;
        commonMenuMes2().shownChars = 0;
        commonMenuMes2().entriesDone = 0;
        commonMenuMes2().pageStart = 0;
        commonMenuMes2().pageLast = 0;
        ClsMes_InitMesWinTbl(0x1da2350);
        commonMenuMes2().clutDefault = commonMenuMes2().clutNow;
        commonMenuMes2().waitFrames = 0;
        commonMenuMes2().pageFrames = 0;
        commonMenuMes2().pageAutoFrames = 0;
        commonMenuMes2().mesId = -1;
        commonMenuMes2().alpha = 128;
        for (int i4 = 0; turn(i4 < 10); i4++)
            Element(ClsMes, textVars, uint32_t((i4 << 2) + 0x1da3a30)) = -1;
        for (int i5 = 0; turn(i5 < 8); i5++)
            Element(ClsMes, numbers, uint32_t((i5 << 2) + 0x1da3a58)) = 0;
        commonMenuMes2().number = 0;
        commonMenuMes2().numberSigned = 0;
        commonMenuMes2().numberZero = 1;
        commonMenuMes2().numberNarrow = 0;
        commonMenuMes2().extraW = -1;
        commonMenuMes2().extraH = -1;
        commonMenuMes2().cursorLine = -1;
        commonMenuMes2().cursorY = 0;
        commonMenuMes2().cursorOnly = 0;
        for (int i6 = 0; turn(i6 < 10); i6++)
        {
            int n2 = i6 << 3;
            Pointer<MesLinePos>(n2 + 0x1da3aa0)->x = -1;
            Member(MesLinePos, y, uint32_t(n2 + 0x1da3aa4)) = -1;
        }
        commonMenuMes3().cols = 70;
        commonMenuMes3().rows = 10;
        commonMenuMes3().lineCount = 0;
        commonMenuMes3().textWidthPx = 0;
        commonMenuMes3().textHeightPx = 0;
        commonMenuMes3().fade = 0;
        commonMenuMes3().fadeIn = 1;
        commonMenuMes3().textSpeed = commonMenuMes3().textSpeedNormal;
        commonMenuMes3().pageEnd = 0;
        commonMenuMes3().shownChars = 0;
        commonMenuMes3().entriesDone = 0;
        commonMenuMes3().pageStart = 0;
        commonMenuMes3().pageLast = 0;
        ClsMes_InitMesWinTbl(0x1da3b10);
        commonMenuMes3().clutDefault = commonMenuMes3().clutNow;
        commonMenuMes3().waitFrames = 0;
        commonMenuMes3().pageFrames = 0;
        commonMenuMes3().pageAutoFrames = 0;
        commonMenuMes3().mesId = -1;
        commonMenuMes3().alpha = 128;
        for (int i7 = 0; turn(i7 < 10); i7++)
            Element(ClsMes, textVars, uint32_t((i7 << 2) + 0x1da51f0)) = -1;
        for (int i8 = 0; turn(i8 < 8); i8++)
            Element(ClsMes, numbers, uint32_t((i8 << 2) + 0x1da5218)) = 0;
        commonMenuMes3().number = 0;
        commonMenuMes3().numberSigned = 0;
        commonMenuMes3().numberZero = 1;
        commonMenuMes3().numberNarrow = 0;
        commonMenuMes3().extraW = -1;
        commonMenuMes3().extraH = -1;
        commonMenuMes3().cursorLine = -1;
        commonMenuMes3().cursorY = 0;
        commonMenuMes3().cursorOnly = 0;
        for (int i9 = 0; turn(i9 < 10); i9++)
        {
            int n3 = i9 << 3;
            Pointer<MesLinePos>(n3 + 0x1da5260)->x = -1;
            Member(MesLinePos, y, uint32_t(n3 + 0x1da5264)) = -1;
        }
        atoraNameMes().cols = 70;
        atoraNameMes().rows = 10;
        atoraNameMes().lineCount = 0;
        atoraNameMes().textWidthPx = 0;
        atoraNameMes().textHeightPx = 0;
        atoraNameMes().fade = 0;
        atoraNameMes().fadeIn = 1;
        atoraNameMes().textSpeed = atoraNameMes().textSpeedNormal;
        atoraNameMes().pageEnd = 0;
        atoraNameMes().shownChars = 0;
        atoraNameMes().entriesDone = 0;
        atoraNameMes().pageStart = 0;
        atoraNameMes().pageLast = 0;
        ClsMes_InitMesWinTbl(0x1da52d0);
        atoraNameMes().clutDefault = atoraNameMes().clutNow;
        atoraNameMes().waitFrames = 0;
        atoraNameMes().pageFrames = 0;
        atoraNameMes().pageAutoFrames = 0;
        atoraNameMes().mesId = -1;
        atoraNameMes().alpha = 128;
        for (int i10 = 0; turn(i10 < 10); i10++)
            Element(ClsMes, textVars, uint32_t((i10 << 2) + 0x1da69b0)) = -1;
        for (int i11 = 0; turn(i11 < 8); i11++)
            Element(ClsMes, numbers, uint32_t((i11 << 2) + 0x1da69d8)) = 0;
        atoraNameMes().number = 0;
        atoraNameMes().numberSigned = 0;
        atoraNameMes().numberZero = 1;
        atoraNameMes().numberNarrow = 0;
        atoraNameMes().extraW = -1;
        atoraNameMes().extraH = -1;
        atoraNameMes().cursorLine = -1;
        atoraNameMes().cursorY = 0;
        atoraNameMes().cursorOnly = 0;
        for (int i12 = 0; turn(i12 < 10); i12++)
        {
            int n4 = i12 << 3;
            Pointer<MesLinePos>(n4 + 0x1da6a20)->x = -1;
            Member(MesLinePos, y, uint32_t(n4 + 0x1da6a24)) = -1;
        }
        commonMenuMes1().fontTexture = 26;
        commonMenuMes2().fontTexture = 26;
        commonMenuMes3().fontTexture = 26;
        atoraNameMes().fontTexture = 26;
        ClsMes_SetBuff(0x1da0b90, a1);
        ClsMes_SetBuff(0x1da2350, a1);
        ClsMes_SetBuff(0x1da3b10, a1);
        ClsMes_SetBuff(0x1da52d0, a1);
        ClsMes_SetBuff_system(0x1da0b90, w.systemMesEntry);
        ClsMes_SetBuff_system(0x1da2350, w.systemMesEntry);
        ClsMes_SetBuff_system(0x1da3b10, w.systemMesEntry);
        ClsMes_SetBuff_system(0x1da52d0, w.systemMesEntry);
        commonMenuMes1().mesId = -1;
        commonMenuMes2().mesId = -1;
        commonMenuMes3().mesId = -1;
        atoraNameMes().mesId = -1;
        int menuLangFlag = GetMenuLangFlag();
        if (menuLangFlag != 1 && !menuLangFlag)
        {
            commonMenuMes1().maxCols = 15;
            commonMenuMes1().maxRows = 3;
            commonMenuMes1().cellW = 16;
            commonMenuMes1().cellH = 22;
            commonMenuMes2().maxCols = 15;
            commonMenuMes2().maxRows = 3;
            commonMenuMes2().cellW = 16;
            commonMenuMes2().cellH = 22;
            commonMenuMes3().maxCols = 29;
            commonMenuMes3().maxRows = 4;
            commonMenuMes3().cellW = 16;
            commonMenuMes3().cellH = 22;
            atoraNameMes().cellW = 16;
            atoraNameMes().cellH = 22;
        }
        else
        {
            commonMenuMes1().maxRows = 3;
            commonMenuMes1().cellW = 11;
            commonMenuMes1().cellH = 20;
            commonMenuMes1().glyphWidthMode = 2;
            commonMenuMes2().maxRows = 4;
            commonMenuMes2().cellW = 11;
            commonMenuMes2().cellH = 20;
            commonMenuMes2().glyphWidthMode = 2;
            commonMenuMes3().maxCols = 29;
            commonMenuMes3().maxRows = 4;
            commonMenuMes3().cellW = 11;
            commonMenuMes3().cellH = 20;
            commonMenuMes3().glyphWidthMode = 2;
            atoraNameMes().cellW = 11;
            atoraNameMes().glyphWidthMode = 2;
        }
        commonMenuMes1().fitToText = 0;
        commonMenuMes2().fitToText = 0;
        commonMenuMes3().fitToText = 0;
        atoraNameMes().fitToText = 0;
        commonMenuMes1().anchorMode = -1;
        commonMenuMes2().anchorMode = -1;
        commonMenuMes3().anchorMode = -1;
        atoraNameMes().anchorMode = -1;
        commonMenuMes1().frameStyle = 0;
        commonMenuMes2().frameStyle = 0;
        commonMenuMes3().frameStyle = 0;
        atoraNameMes().frameStyle = 0;
        if (uint32_t(a0) >= 8)
            return;
        jumpTable();
        switch (a0)
        {
        case 0:
            ClsMes_Preset(0x1da0b90, 1);
            ClsMes_Preset(0x1da2350, 1);
            ClsMes_Preset(0x1da3b10, 4);
            ClsMes_Preset(0x1da52d0, 4);
            commonMenuMes1().numberZero = 0;
            commonMenuMes2().numberZero = 0;
            commonMenuMes3().numberZero = 0;
            atoraNameMes().numberZero = 1;
            return;
        case 1:
            ClsMes_Preset(0x1da2350, 1);
            commonMenuMes2().centerText = 1;
            commonMenuMes2().maxCols = 25;
            commonMenuMes2().maxRows = 4;
            ClsMes_Preset(0x1da0b90, 1);
            commonMenuMes1().centerText = 1;
            return;
        case 2:
        {
            ClsMes_Preset(0x1da0b90, 1);
            ClsMes_Preset(0x1da2350, 1);
            ClsMes_Preset(0x1da3b10, 0);
            ClsMes_Preset(0x1da52d0, 1);
            commonMenuMes1().maxCols = 15;
            commonMenuMes1().maxRows = 3;
            commonMenuMes2().fitToText = 0;
            commonMenuMes2().numberSigned = 1;
            commonMenuMes2().numberZero = 0;
            commonMenuMes3().maxCols = 30;
            commonMenuMes3().maxRows = 3;
            commonMenuMes3().endCursor = 1;
            commonMenuMes3().fadeStep = *Pointer<uint32_t>(0x2a1870);
            atoraNameMes().fitToText = 1;
            atoraNameMes().maxRows = 1;
            int menuLangFlag2 = GetMenuLangFlag();
            if (menuLangFlag2 != 1 && !menuLangFlag2)
            {
                commonMenuMes3().cellW = 16;
                commonMenuMes3().cellH = 22;
                return;
            }
            commonMenuMes3().glyphWidthMode = 0;
            commonMenuMes3().cellW = 12;
            commonMenuMes3().cellH = 20;
            return;
        }
        case 3:
            ClsMes_Preset(0x1da2350, 1);
            ClsMes_Preset(0x1da3b10, 1);
            ClsMes_Preset(0x1da52d0, 1);
            commonMenuMes2().frameStyle = 4;
            commonMenuMes3().frameStyle = 4;
            atoraNameMes().frameStyle = 4;
            commonMenuMes2().maxRows = 3;
            commonMenuMes3().maxRows = 2;
            atoraNameMes().maxRows = 1;
            return;
        case 4:
            ClsMes_Preset(0x1da52d0, 4);
            atoraNameMes().maxRows = 1;
            return;
        case 5:
            ClsMes_Preset(0x1da2350, 1);
            ClsMes_Preset(0x1da3b10, 4);
            commonMenuMes3().maxRows = 1;
            return;
        case 6:
            return;
        default:
            ClsMes_Preset(0x1da2350, 1);
            commonMenuMes2().cellW = 12;
            commonMenuMes2().maxRows = 2;
            commonMenuMes2().maxCols = 15;
            return;
        }
    }

    // int DngWeaponEquipModelBuild(int, int, ...): the equipped weapon's model built for the menu.
    DC_FUNCTION(0x20dd60, "DngWeaponEquipModelBuild__FiiP1", int, DngWeaponEquipModelBuild, (int a0, int a1, int a2))
    {
        CTextureManager_DeleteTextureBlock(0x1c75870, a1);
        Pointer<MenuWeaponModelSlot> menuWeaponModelData(GetMenuWeaponModelData(0));
        Pointer<MenuWeaponModelSlot> menuWeaponModelData2(GetMenuWeaponModelData(1));
        int n = 0;
        int dunStatus = world().dunStatus;
        if (dunStatus)
        {
            int weaponSlots = int8_t(Pointer<CDngStatusData>(a0 + dunStatus)->weaponSlots[0]);
            n = int16_t(Pointer<WeaponHave>((((weaponSlots << 5) - weaponSlots) << 3) + (a0 * 2728 + dunStatus) + 17676)->weaponId) - GetDefaultWeaponNo(a0);
        }
        Pointer<MenuWeaponModelSlot> menuWeaponModelData3(GetMenuWeaponModelData(n));
        if (!menuWeaponModelData3)
            menuWeaponModelData3 = menuWeaponModelData2;
        else if (!menuWeaponModelData3->model)
            menuWeaponModelData3->model = menuWeaponModelData2->model;
        LoadWeapon2(menuWeaponModelData->model, menuWeaponModelData2->model, menuWeaponModelData3->model, a0, 1);
        MenuWeaponEffectSet(1);
        return 1;
    }

    // int BtlMenuBufferSet(int): the battle menu's buffer, in the read buffer.
    DC_ROUTINE(0x22bbb0, "BtlMenuBufferSet__Fi", leaf, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        r[3].ud[0] = 1;
        if (r[4].ud[0] != r[3].ud[0])
        {
            if (r[4].ud[0] != 0)
            {
                goto L22bbf0;
            }
            r[2].ud[0] = sx(w.readBuffer);
        }
        else
        {
            r[1].ud[0] = 0x1d20000;
            r[3].ud[0] = sx(edMenuBuffer(call.ram).used << 4);
            r[1].ud[0] = 0x1d20000;
            r[2].ud[0] = sx(edMenuBuffer(call.ram).base + r[3].uw[0]);
        }
    L22bbf0:
        return;
    }

    // void DrawMenu2DSprite(CTexture *, CRect<int>, CRect<int>, int): a menu sprite (its alpha).
    DC_FUNCTION(0x22cf20, "DrawMenu2DSprite__FP8CTexture8CRect<i>8CRect<i>i", void, DrawMenu2DSprite, (int a0, int a1, int a2, int a3))
    {
        Frame<0x50> frame;
        *Pointer<Quad>(frame + 0x30) = *Pointer<Quad>(a1);
        *Pointer<Quad>(frame + 0x40) = *Pointer<Quad>(a2);
        set2DSprite3(GetVif1Packet(), a0, frame + 0x30, frame + 0x40, a3 & 255);
    }

    // void DrawMenu2DSprite(CTexture *, CRect<int>, CRect<int>, unsigned char, unsigned char, unsigned char, int): a
    // menu sprite (its colour).
    DC_FUNCTION(0x22cf90, "DrawMenu2DSprite__FP8CTexture8CRect<i>8CRect<i>UcUcUci", void, DrawMenu2DSprite2, (int a0, int a1, int a2, int a3, int a4, int a5, int a6))
    {
        Frame<0x80> frame;
        *Pointer<Quad>(frame + 0x60) = *Pointer<Quad>(a1);
        *Pointer<Quad>(frame + 0x70) = *Pointer<Quad>(a2);
        set2DSprite6(GetVif1Packet(), a0, frame + 0x60, frame + 0x70, a3, a4, a5, a6 & 255);
    }

    // void DrawMenu2DSprite(CTexture *, CRect<int>, CRect<int>, spRGBA *, spRGBA *, spRGBA *, spRGBA *): a menu sprite
    // (its corners' colours).
    DC_ROUTINE(0x22d030, "DrawMenu2DSprite__FP8CTexture8CRect<i>8CRect<i>P6spRGBAP6spRGBAP6spRGBAP6spRGBA", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30},
                                                                    {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x22d080: goto L22d080;
        case 0x22d0b0: goto L22d0b0;
        default: break;
        }
        call.open(0x90, saves);
        r[20] = r[4];
        r[19] = r[7];
        r[18] = r[8];
        r[17] = r[9];
        r[16] = r[10];
        r[3].ud[0] = sx(call.sp() + 0x70);
        lq(call.ram, r[5].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        r[3].ud[0] = sx(call.sp() + 0x80);
        lq(call.ram, r[6].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        if (call.callGuest(8, 0x12e280, 0x22d080)) // GetVif1Packet
            return;
    L22d080:
        r[3].ud[0] = 1;
        DC_MEMBER(StackArgs, arg9, call.ram, call.sp()) = r[3].ud[0];
        r[4] = r[2];
        r[5] = r[20];
        r[6].ud[0] = sx(call.sp() + 0x70);
        r[7].ud[0] = sx(call.sp() + 0x80);
        r[8] = r[19];
        r[9] = r[18];
        r[10] = r[17];
        r[11] = r[16];
        if (call.callGuest(8, 0x15c980, 0x22d0b0)) // set2DSprite
            return;
    L22d0b0:
    out:
        call.close(0x90, saves);
    }
    DC_RESUMES(0x22d030, 0x22d080, 0x22d0b0);

    // void FadeTexX(int, int, int, int, char *, int): a texture drawn fading in along x (the menus' titles), by
    // sprites.
    DC_ROUTINE(0x22d9f0, "FadeTexX__FiiiiPci", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x80}, {22, 0x70}, {21, 0x60}, {20, 0x50},
                                                                    {19, 0x40}, {18, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x22da40: goto L22da40;
        case 0x22da6c: goto L22da6c;
        case 0x22db34: goto L22db34;
        case 0x22db94: goto L22db94;
        case 0x22dbc4: goto L22dbc4;
        case 0x22dc1c: goto L22dc1c;
        case 0x22dc4c: goto L22dc4c;
        case 0x22dc9c: goto L22dc9c;
        case 0x22dccc: goto L22dccc;
        case 0x22dd20: goto L22dd20;
        case 0x22dd50: goto L22dd50;
        case 0x22dd5c: goto L22dd5c;
        default: break;
        }
        call.open(0x170, saves);
        r[20] = r[4];
        r[19] = r[5];
        r[18] = r[6];
        r[17] = r[7];
        r[16] = r[9];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5] = r[8];
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x22da40)) // CTextureManager::GetTexture
            return;
    L22da40:
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexture, group, call.ram, r[2].uw[0])));
        DC_MEMBER(CTexture, group, call.ram, call.sp() + 0x90) = static_cast<uint16_t>(r[3].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexture, width, call.ram, r[2].uw[0])));
        DC_MEMBER(CTexture, width, call.ram, call.sp() + 0x92) = static_cast<uint16_t>(r[3].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexture, height, call.ram, r[2].uw[0])));
        DC_MEMBER(CTexture, height, call.ram, call.sp() + 0x94) = static_cast<uint16_t>(r[3].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexture, kind, call.ram, r[2].uw[0])));
        DC_MEMBER(CTexture, kind, call.ram, call.sp() + 0x96) = static_cast<uint16_t>(r[3].uw[0]);
        r[7].ud[0] = sx(r[2].uw[0] + 0x8);
        r[6].ud[0] = sx(call.sp() + 0x98);
        r[5].ud[0] = 4;
        for (;;)
        {
        L22da6c:
            r[4].ud[0] = sx(word(call, r[7].uw[0]));
            r[3].ud[0] = sx(word(call, r[7].uw[0] + 0x4));
            r[7].ud[0] = sx(r[7].uw[0] + 0x8);
            r[5].ud[0] = sx(r[5].uw[0] - 0x1);
            word(call, r[6].uw[0]) = r[4].uw[0];
            word(call, r[6].uw[0] + 0x4) = r[3].uw[0];
            r[6].ud[0] = sx(r[6].uw[0] + 0x8);
            if (sd(r[5].ud[0]) <= 0)
                break;
            if (call.checkpoint(32, 0x22da6c))
                return;
        }
        r[5].ud[0] = sx(call.sp() + 0xb8);
        DC_MEMBER(CTexture, tex0, call.ram, r[5].uw[0]) = DC_FIELD(CTexture, tex0, call.ram, r[2].uw[0]);
        DC_MEMBER(CTexture, tex1, call.ram, call.sp() + 0xc0) = DC_FIELD(CTexture, tex1, call.ram, r[2].uw[0]);
        r[3].ud[0] = sx(call.sp() + 0xc8);
        f[3] = DC_FIELD(CTexture, pixels, call.ram, r[2].uw[0]);
        f[2] = DC_FIELD(CTexture, pixels1, call.ram, r[2].uw[0]);
        f[1] = DC_FIELD(CTexture, pixels2, call.ram, r[2].uw[0]);
        f[0] = DC_FIELD(CTexture, pixels3, call.ram, r[2].uw[0]);
        DC_MEMBER(CTexture, pixels, call.ram, r[3].uw[0]) = f[3];
        DC_MEMBER(CTexture, pixels1, call.ram, r[3].uw[0] + 0x4) = f[2];
        DC_MEMBER(CTexture, pixels2, call.ram, r[3].uw[0] + 0x8) = f[1];
        DC_MEMBER(CTexture, pixels3, call.ram, r[3].uw[0] + 0xc) = f[0];
        DC_MEMBER(CTexture, palette, call.ram, call.sp() + 0xd8) = DC_FIELD(CTexture, palette, call.ram, r[2].uw[0]);
        DC_MEMBER(CTexture, preSwizzled, call.ram, call.sp() + 0xdc) = DC_FIELD(CTexture, preSwizzled, call.ram, r[2].uw[0]);
        r[3].ud[0] = sx(call.sp() + 0x90);
        if (r[3].ud[0] != 0)
        {
            r[4].ud[0] = byte(call, r[5].uw[0] + 0x4);
            r[2].ud[0] = 0 & 0x1;
            r[3].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = (r[4].ud[0] & sx(0xfffffffb)) | r[3].ud[0];
            byte(call, r[5].uw[0] + 0x4) = static_cast<uint8_t>(r[2].uw[0]);
            r[4].ud[0] = sx(call.sp() + 0x160);
            DC_FIELD(GsTexaReg, value, call.ram, r[4].uw[0]) = dword(call, call.gpRelative(-0x7400));
            r[5].ud[0] = byte(call, call.sp() + 0x161);
            r[3].ud[0] = 0 + 0x80;
            r[2].ud[0] = (r[5].ud[0] & sx(0xffffff7f)) | r[3].ud[0];
            byte(call, call.sp() + 0x161) = static_cast<uint8_t>(r[2].uw[0]);
            r[2].ud[0] = 0x80;
            byte(call, call.sp() + 0x160) = static_cast<uint8_t>(r[2].uw[0]);
            if (call.callGuest(8, 0x12f060, 0x22db34)) // MGSetGsTEXA
                return;
        L22db34:
            r[2].ud[0] = 0x40;
            DC_MEMBER(SpriteRgba, blue, call.ram, call.sp() + 0x16e) = static_cast<uint8_t>(r[2].uw[0]);
            DC_MEMBER(SpriteRgba, green, call.ram, call.sp() + 0x16d) = static_cast<uint8_t>(r[2].uw[0]);
            DC_MEMBER(SpriteRgba, red, call.ram, call.sp() + 0x16c) = static_cast<uint8_t>(r[2].uw[0]);
            DC_MEMBER(SpriteRgba, blue, call.ram, call.sp() + 0x16a) = static_cast<uint8_t>(r[2].uw[0]);
            DC_MEMBER(SpriteRgba, green, call.ram, call.sp() + 0x169) = static_cast<uint8_t>(r[2].uw[0]);
            DC_MEMBER(SpriteRgba, red, call.ram, call.sp() + 0x168) = static_cast<uint8_t>(r[2].uw[0]);
            if (r[19].ud[0] != 0)
            {
                r[2].ud[0] = 0x80;
                DC_MEMBER(SpriteRgba, alpha, call.ram, call.sp() + 0x16f) = static_cast<uint8_t>(r[2].uw[0]);
                DC_MEMBER(SpriteRgba, alpha, call.ram, call.sp() + 0x16b) = static_cast<uint8_t>(r[2].uw[0]);
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xf0) = 0;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xf4) = 0;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xf8) = r[20].uw[0];
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xfc) = 0x1bf;
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xe0) = 0;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xe4) = 0;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xe8) = r[20].uw[0];
                r[2].ud[0] = 0x1c0;
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xec) = r[2].uw[0];
                if (call.callGuest(8, 0x12e280, 0x22db94)) // GetVif1Packet
                    return;
            L22db94:
                r[3].ud[0] = 1;
                DC_MEMBER(StackArgs, arg9, call.ram, call.sp()) = r[3].ud[0];
                r[4] = r[2];
                r[5].ud[0] = sx(call.sp() + 0x90);
                r[6].ud[0] = sx(call.sp() + 0xe0);
                r[7].ud[0] = sx(call.sp() + 0xf0);
                r[8].ud[0] = sx(call.sp() + 0x168);
                r[9].ud[0] = sx(call.sp() + 0x16c);
                r[10] = r[8];
                r[11] = r[9];
                if (call.callGuest(8, 0x15c980, 0x22dbc4)) // set2DSprite
                    return;
            }
        L22dbc4:
            r[22].ud[0] = sx(call.sp() + 0x16b);
            DC_MEMBER(SpriteRgba, alpha, call.ram, r[22].uw[0]) = static_cast<uint8_t>(0x80);
            r[21].ud[0] = sx(call.sp() + 0x16f);
            DC_MEMBER(SpriteRgba, alpha, call.ram, r[21].uw[0]) = static_cast<uint8_t>(0);
            r[2].ud[0] = 1;
            if (r[16].ud[0] == r[2].ud[0])
            {
                r[2].ud[0] = 0x40;
                DC_MEMBER(SpriteRgba, alpha, call.ram, r[21].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
            }
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x110) = r[20].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x114) = 0;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x118) = r[19].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x11c) = 0x1bf;
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x100) = r[20].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x104) = 0;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x108) = r[19].uw[0];
            r[2].ud[0] = 0x1c0;
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x10c) = r[2].uw[0];
            if (call.callGuest(8, 0x12e280, 0x22dc1c)) // GetVif1Packet
                return;
        L22dc1c:
            r[3].ud[0] = 1;
            DC_MEMBER(StackArgs, arg9, call.ram, call.sp()) = r[3].ud[0];
            r[4] = r[2];
            r[5].ud[0] = sx(call.sp() + 0x90);
            r[6].ud[0] = sx(call.sp() + 0x100);
            r[7].ud[0] = sx(call.sp() + 0x110);
            r[8].ud[0] = sx(call.sp() + 0x168);
            r[9].ud[0] = sx(call.sp() + 0x16c);
            r[10] = r[8];
            r[11] = r[9];
            if (call.callGuest(8, 0x15c980, 0x22dc4c)) // set2DSprite
                return;
        L22dc4c:
            DC_MEMBER(SpriteRgba, alpha, call.ram, r[22].uw[0]) = static_cast<uint8_t>(0);
            DC_MEMBER(SpriteRgba, alpha, call.ram, r[21].uw[0]) = static_cast<uint8_t>(0x80);
            r[2].ud[0] = 1;
            if (r[16].ud[0] == r[2].ud[0])
            {
                r[2].ud[0] = 0x40;
                DC_MEMBER(SpriteRgba, alpha, call.ram, r[22].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
            }
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x130) = r[18].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x134) = 0;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x138) = r[17].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x13c) = 0x1bf;
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x120) = r[18].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x124) = 0;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x128) = r[17].uw[0];
            r[2].ud[0] = 0x1c0;
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x12c) = r[2].uw[0];
            if (call.callGuest(8, 0x12e280, 0x22dc9c)) // GetVif1Packet
                return;
        L22dc9c:
            r[3].ud[0] = 1;
            DC_MEMBER(StackArgs, arg9, call.ram, call.sp()) = r[3].ud[0];
            r[4] = r[2];
            r[5].ud[0] = sx(call.sp() + 0x90);
            r[6].ud[0] = sx(call.sp() + 0x120);
            r[7].ud[0] = sx(call.sp() + 0x130);
            r[8].ud[0] = sx(call.sp() + 0x168);
            r[9].ud[0] = sx(call.sp() + 0x16c);
            r[10] = r[8];
            r[11] = r[9];
            if (call.callGuest(8, 0x15c980, 0x22dccc)) // set2DSprite
                return;
        L22dccc:
            if (r[17].ud[0] != 0)
            {
                r[2].ud[0] = 0x80;
                DC_MEMBER(SpriteRgba, alpha, call.ram, r[21].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
                DC_MEMBER(SpriteRgba, alpha, call.ram, r[22].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
                r[3].ud[0] = sx(r[18].uw[0] + r[17].uw[0]);
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x150) = r[3].uw[0];
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x154) = 0;
                r[2].ud[0] = sx(0x280u - r[18].uw[0]);
                r[4].ud[0] = sx(r[2].uw[0] - r[17].uw[0]);
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x158) = r[4].uw[0];
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x15c) = 0x1bf;
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x140) = r[3].uw[0];
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x144) = 0;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x148) = r[4].uw[0];
                r[2].ud[0] = 0x1c0;
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x14c) = r[2].uw[0];
                if (call.callGuest(8, 0x12e280, 0x22dd20)) // GetVif1Packet
                    return;
            L22dd20:
                r[3].ud[0] = 1;
                DC_MEMBER(StackArgs, arg9, call.ram, call.sp()) = r[3].ud[0];
                r[4] = r[2];
                r[5].ud[0] = sx(call.sp() + 0x90);
                r[6].ud[0] = sx(call.sp() + 0x140);
                r[7].ud[0] = sx(call.sp() + 0x150);
                r[8].ud[0] = sx(call.sp() + 0x168);
                r[9].ud[0] = sx(call.sp() + 0x16c);
                r[10] = r[8];
                r[11] = r[9];
                if (call.callGuest(8, 0x15c980, 0x22dd50)) // set2DSprite
                    return;
            }
        L22dd50:
            r[4] = {};
            if (call.callGuest(8, 0x12f060, 0x22dd5c)) // MGSetGsTEXA
                return;
        }
    L22dd5c:
    out:
        call.close(0x170, saves);
    }
    DC_RESUMES(0x22d9f0, 0x22da40, 0x22da6c, 0x22db34, 0x22db94, 0x22dbc4, 0x22dc1c, 0x22dc4c, 0x22dc9c, 0x22dccc,
               0x22dd20, 0x22dd50, 0x22dd5c);

    // void DrawMainMenuIcon(int, int, int, int, int, int): a main menu icon (GetMenuIconInfo) drawn by sprite.
    DC_FUNCTION(0x22dfa0, "DrawMainMenuIcon__Fiiiiii", void, DrawMainMenuIcon, (int a0, int a1, int a2, int a3, int a4, int a5))
    {
        Frame<0xd0> frame;
        if (!world().stayTexture)
        {
            world().stayTexture = CTextureManager_GetTexture2(0x1c75870, 0x29f1b0, -1);
            if (!world().stayTexture)
                return;
        }
        Pointer<MenuIconInfo> menuIconInfo(GetMenuIconInfo(a2));
        if (!menuIconInfo)
            return;
        int frameU = menuIconInfo->frameU;
        int frameV = menuIconInfo->frameV;
        *Pointer<uint64_t>(frame + 0xc8) = *Pointer<uint64_t>(0x2a21a8);
        Pointer<DrawMainMenuIconFrame> drawMainMenuIconFrame((a3 << 2) + (frame + 0));
        int w = int16_t(drawMainMenuIconFrame->iconSizes[0].w);
        int h = int16_t(drawMainMenuIconFrame->iconSizes[0].h);
        if (a3)
        {
            frameU = menuIconInfo->frameSelU;
            frameV = menuIconInfo->frameSelV;
            if (a2 == int16_t(menuIconInfo->selectedIcon))
                w = 56;
        }
        Pointer<IntRect>(frame + 0x90)->x = frameU;
        Member(IntRect, y, frame + 0x94) = frameV;
        Member(IntRect, w, frame + 0x98) = w;
        Member(IntRect, h, frame + 0x9c) = h;
        Pointer<IntRect>(frame + 0x80)->x = a0;
        Member(IntRect, y, frame + 0x84) = a1;
        Member(IntRect, w, frame + 0x88) = w;
        Member(IntRect, h, frame + 0x8c) = h - 1;
        int vif1Packet = GetVif1Packet();
        int n = a4 & 255;
        set2DSprite6(vif1Packet, world().stayTexture, frame + 0x80, frame + 0x90, n, n, n, a5 & 255);
        int n2;
        int n3;
        if (a3)
        {
            n2 = a0 + 68;
            n3 = a1 + 1;
        }
        else
        {
            n2 = a0 + 64;
            n3 = a1 - 1;
        }
        int iconHeight = menuIconInfo->iconHeight;
        int iconWidth = menuIconInfo->iconWidth;
        int iconV = menuIconInfo->iconV;
        Pointer<IntRect>(frame + 0xb0)->x = menuIconInfo->iconU;
        Member(IntRect, y, frame + 0xb4) = iconV;
        Member(IntRect, w, frame + 0xb8) = iconWidth;
        Member(IntRect, h, frame + 0xbc) = iconHeight;
        int n4 = menuIconInfo->iconHeight - 1;
        int iconWidth2 = menuIconInfo->iconWidth;
        Pointer<IntRect>(frame + 0xa0)->x = n2;
        Member(IntRect, y, frame + 0xa4) = n3;
        Member(IntRect, w, frame + 0xa8) = iconWidth2;
        Member(IntRect, h, frame + 0xac) = n4;
        int vif1Packet2 = GetVif1Packet();
        int n5 = a4 & 255;
        set2DSprite6(vif1Packet2, world().stayTexture, frame + 0xa0, frame + 0xb0, n5, n5, n5, a5 & 255);
    }

    // void MyMenuHelpWinDraw(int, int, int, int, int, int, int, CTexture *): the menus' help window's frame drawn by
    // sprites.
    DC_FUNCTION(0x152930, "MyMenuHelpWinDraw__FiiiiiiiP8CTexture", void, MyMenuHelpWinDraw, (int a0, int a1, int a2, int a3, int a4, int a5, int a6, int a7))
    {
        Frame<0x1c0> frame;
        int n = a2 - 32;
        if (a2 < 32)
            n = 0;
        int n2 = a3 - 28;
        if (a3 < 28)
            n2 = 0;
        setbilinear(0);
        Pointer<IntRect>(frame + 0xb0)->x = a5;
        Member(IntRect, y, frame + 0xb4) = a6;
        Member(IntRect, w, frame + 0xb8) = 16;
        Member(IntRect, h, frame + 0xbc) = 14;
        Pointer<IntRect>(frame + 0xa0)->x = a0;
        Member(IntRect, y, frame + 0xa4) = a1;
        Member(IntRect, w, frame + 0xa8) = 16;
        Member(IntRect, h, frame + 0xac) = 14;
        int n3 = (a4 << 2) + a4;
        int n4 = ((n3 + (n3 << 2)) << 2) >> 7;
        set2DSprite3(0, a7, frame + 0xa0, frame + 0xb0, n4 & 255);
        Pointer<IntRect>(frame + 0xd0)->x = a5;
        Member(IntRect, y, frame + 0xd4) = a6 + 14;
        Member(IntRect, w, frame + 0xd8) = 16;
        Member(IntRect, h, frame + 0xdc) = 36;
        Pointer<IntRect>(frame + 0xc0)->x = a0;
        Member(IntRect, y, frame + 0xc4) = a1 + 14;
        Member(IntRect, w, frame + 0xc8) = 16;
        Member(IntRect, h, frame + 0xcc) = n2;
        set2DSprite3(0, a7, frame + 0xc0, frame + 0xd0, n4 & 255);
        Pointer<IntRect>(frame + 0xf0)->x = a5;
        Member(IntRect, y, frame + 0xf4) = a6 + 50;
        Member(IntRect, w, frame + 0xf8) = 16;
        Member(IntRect, h, frame + 0xfc) = 14;
        Pointer<IntRect>(frame + 0xe0)->x = a0;
        int n5 = n2 + (a1 + 14);
        Member(IntRect, y, frame + 0xe4) = n5;
        Member(IntRect, w, frame + 0xe8) = 16;
        Member(IntRect, h, frame + 0xec) = 14;
        set2DSprite3(0, a7, frame + 0xe0, frame + 0xf0, n4 & 255);
        Pointer<IntRect>(frame + 0x110)->x = a5 + 16;
        Member(IntRect, y, frame + 0x114) = a6;
        Member(IntRect, w, frame + 0x118) = 32;
        Member(IntRect, h, frame + 0x11c) = 14;
        Pointer<IntRect>(frame + 0x100)->x = a0 + 16;
        Member(IntRect, y, frame + 0x104) = a1;
        Member(IntRect, w, frame + 0x108) = n;
        Member(IntRect, h, frame + 0x10c) = 14;
        set2DSprite3(0, a7, frame + 0x100, frame + 0x110, n4 & 255);
        Pointer<IntRect>(frame + 0x130)->x = a5 + 16;
        Member(IntRect, y, frame + 0x134) = a6 + 14;
        Member(IntRect, w, frame + 0x138) = 32;
        Member(IntRect, h, frame + 0x13c) = 36;
        Pointer<IntRect>(frame + 0x120)->x = a0 + 16;
        Member(IntRect, y, frame + 0x124) = a1 + 14;
        Member(IntRect, w, frame + 0x128) = n;
        Member(IntRect, h, frame + 0x12c) = n2;
        set2DSprite3(0, a7, frame + 0x120, frame + 0x130, n4 & 255);
        Pointer<IntRect>(frame + 0x150)->x = a5 + 16;
        Member(IntRect, y, frame + 0x154) = a6 + 50;
        Member(IntRect, w, frame + 0x158) = 32;
        Member(IntRect, h, frame + 0x15c) = 14;
        Pointer<IntRect>(frame + 0x140)->x = a0 + 16;
        Member(IntRect, y, frame + 0x144) = n5;
        Member(IntRect, w, frame + 0x148) = n;
        Member(IntRect, h, frame + 0x14c) = 14;
        set2DSprite3(0, a7, frame + 0x140, frame + 0x150, n4 & 255);
        Pointer<IntRect>(frame + 0x170)->x = a5 + 48;
        Member(IntRect, y, frame + 0x174) = a6;
        Member(IntRect, w, frame + 0x178) = 16;
        Member(IntRect, h, frame + 0x17c) = 14;
        int n6 = n + (a0 + 16);
        Pointer<IntRect>(frame + 0x160)->x = n6;
        Member(IntRect, y, frame + 0x164) = a1;
        Member(IntRect, w, frame + 0x168) = 16;
        Member(IntRect, h, frame + 0x16c) = 14;
        set2DSprite3(0, a7, frame + 0x160, frame + 0x170, n4 & 255);
        Pointer<IntRect>(frame + 0x190)->x = a5 + 48;
        Member(IntRect, y, frame + 0x194) = a6 + 14;
        Member(IntRect, w, frame + 0x198) = 16;
        Member(IntRect, h, frame + 0x19c) = 36;
        Pointer<IntRect>(frame + 0x180)->x = n6;
        Member(IntRect, y, frame + 0x184) = a1 + 14;
        Member(IntRect, w, frame + 0x188) = 16;
        Member(IntRect, h, frame + 0x18c) = n2;
        set2DSprite3(0, a7, frame + 0x180, frame + 0x190, n4 & 255);
        Pointer<IntRect>(frame + 0x1b0)->x = a5 + 48;
        Member(IntRect, y, frame + 0x1b4) = a6 + 50;
        Member(IntRect, w, frame + 0x1b8) = 16;
        Member(IntRect, h, frame + 0x1bc) = 14;
        Pointer<IntRect>(frame + 0x1a0)->x = n6;
        Member(IntRect, y, frame + 0x1a4) = n5;
        Member(IntRect, w, frame + 0x1a8) = 16;
        Member(IntRect, h, frame + 0x1ac) = 14;
        set2DSprite3(0, a7, frame + 0x1a0, frame + 0x1b0, n4 & 255);
    }

    // void BattleMenuDraw(): the menu drawn by its mode: the main page and every sub-menu (items, weapons, the Atla,
    // options, save, the manual, characters), its fade.
    DC_FUNCTION(0x1f61e0, "BattleMenuDraw__Fv", int, BattleMenuDraw, ())
    {
        Frame<0x90> frame;
        World &w = world();
        setbilinear(0);
        MenuWorldTrans(0x1da08d0);
        MenuTextureReload(w.battleMenuReadBlock);
        Pointer<CTexture> texture2(CTextureManager_GetTexture2(0x1c75870, 0x29d4e8, -1));
        Pointer<CTexture>(frame + 0x30)->group = texture2->group;
        Member(CTexture, width, frame + 0x32) = texture2->width;
        Member(CTexture, height, frame + 0x34) = texture2->height;
        Member(CTexture, kind, frame + 0x36) = texture2->kind;
        int i = texture2.address + 8;
        int i2 = frame + 0x38;
        int i3 = 4;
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
        int n3 = frame + 0x58;
        Member(CTexture, tex0, uint32_t(n3)) = texture2->tex0;
        Member(CTexture, tex1, frame + 0x60) = texture2->tex1;
        int n4 = frame + 0x68;
        Member(CTexture, pixels, uint32_t(n4)) = texture2->pixels;
        Member(CTexture, pixels1, uint32_t(n4 + 4)) = texture2->pixels1;
        Member(CTexture, pixels2, uint32_t(n4 + 8)) = texture2->pixels2;
        Member(CTexture, pixels3, uint32_t(n4 + 12)) = texture2->pixels3;
        Member(CTexture, palette, frame + 0x78) = texture2->palette;
        Member(CTexture, preSwizzled, frame + 0x7c) = texture2->preSwizzled;
        if (!(frame + 0x30))
            return texture2.address;
        *Pointer<uint8_t>(n3 + 4) &= -5;
        int fptosi2 = 64;
        int battleMenuFlag = w.battleMenuFlag;
        if (battleMenuFlag == 28)
        {
            fptosi2 = fptosi(Float(64) + 4.0f * asFloat(w.battleEffectCount));
            if (fptosi2 >= 129)
                fptosi2 = 128;
        }
        else if (battleMenuFlag == -1)
        {
            fptosi2 = fptosi(128.0f - 4.0f * asFloat(w.battleEffectCount));
            if (fptosi2 < 64)
                fptosi2 = 64;
        }
        int n5 = fptosi2 & 255;
        DrawMenu2DSprite2(frame + 0x30, 0x1da6a90, 0x1da6a90, n5, n5, n5, 128);
        int battleMenuFlag2 = w.battleMenuFlag;
        if (uint32_t(battleMenuFlag2) < 27)
        {
            jumpTable();
            switch (battleMenuFlag2)
            {
            case 0:
                DrawBattleMain();
                break;
            case 1:
            case 9:
            case 17:
                ItemMenuModeDraw();
                break;
            case 2:
            case 10:
            case 18:
                WeaponMenuDraw();
                break;
            case 4:
            case 12:
            case 20:
                DrawBtlAtoraSelect();
                break;
            case 5:
            case 13:
            case 21:
                DrawMenuMove();
                break;
            case 6:
            case 14:
            case 22:
                BtlDrawOption();
                break;
            case 7:
            case 15:
            case 23:
                BtlDrawSave();
                break;
            case 8:
            case 16:
            case 24:
                BattleManualDraw();
                break;
            case 25:
                break;
            default:
                DrawCharaSelect();
                break;
            }
        }
        w.cursorVibeCnt++;
        if (int(w.cursorVibeCnt) >= 0x405f7e00)
            w.cursorVibeCnt = 0;
        int btlMenuDrawSpecialFlag = BtlMenuDrawSpecialFlag(w.battleHelpOn);
        if (w.battleMenuReadEnd)
        {
            if (w.battleMenuFlag != 28)
            {
                w.battleHelpAlpha += 9;
                if (int(w.battleHelpAlpha) >= 129)
                    w.battleHelpAlpha = 128;
            }
            else
            {
                w.battleHelpAlpha -= 8;
                if (int(w.battleHelpAlpha) < 0)
                    w.battleHelpAlpha = 0;
            }
            if (btlMenuDrawSpecialFlag)
            {
                int fptosi3 = fptosi(asFloat(*Pointer<uint32_t>(0x2a2d30)));
                int fptosi4 = fptosi(asFloat(*Pointer<uint32_t>(0x2a2d34)));
                MenuHelpWinDraw(fptosi3, fptosi4, asFloat(*Pointer<uint32_t>(0x2a2d40)), asFloat(*Pointer<uint32_t>(0x2a2d44)), w.battleHelpAlpha);
            }
        }
        MenuTextureReload(commonMenuMes2().fontTexture);
        GetMainMenuRightHelpMsgLangOffset(frame + 0x88, frame + 0x8c);
        commonMenuMes2().x = fptosi(asFloat(*Pointer<uint32_t>(0x2a2d30)) + Float(int(*Pointer<uint32_t>(frame + 0x88))));
        commonMenuMes2().y = fptosi(asFloat(*Pointer<uint32_t>(0x2a2d34)) + Float(int(*Pointer<uint32_t>(frame + 0x8c))));
        if (w.battleMenuReadEnd && btlMenuDrawSpecialFlag)
        {
            commonMenuMes2().fitToText = 0;
            commonMenuMes2().alpha = w.battleHelpAlpha;
            ClsMes_Step(0x1da2350);
            ClsMes_DrawMesWin(0x1da2350);
        }
        setbilinear(0);
        if (BtlMenuDrawSpecialFlag(1))
            DrawBtlMenuBar();
        if (int16_t(wepMenu().screen) != 5)
        {
            CWeaponLevelUp_Step(0x1daa8e0);
            CWeaponLevelUp_Draw(0x1daa8e0);
        }
        int interiorOutFlag = GetInteriorOutFlag();
        if (interiorOutFlag)
        {
            w.battleEffectCount = (asFloat(w.battleEffectCount) + 1.0f).bits;
            int fptosi5 = fptosi(3.0f * asFloat(w.battleEffectCount));
            if (fptosi5 >= 129)
                fptosi5 = 128;
            interiorOutFlag = AllFadeForMenu(fptosi5);
        }
        setbilinear(1);
        return interiorOutFlag;
    }

    // GetMenuIconPos(int, int *): a leaf (no calls).
    DC_FUNCTION(0x1f4110, "GetMenuIconPos__FiPi", void, GetMenuIconPos, (int a0, Pointer<IntVector> a1))
    {
        int n = a0 + 1;
        int i = (n << 4) + 80;
        int n2 = (((a0 << 2) + a0) << 3) + 54;
        if (n >= 5)
            i -= ((a0 - 4) << 5) + 16;
        a1->x = i;
        a1->y = n2;
    }

    // DrawBtlAtoraSelect(): it calls DrawMenuAtoraSelect.
    DC_FUNCTION(0x1f5810, "DrawBtlAtoraSelect__Fv", void, DrawBtlAtoraSelect, ())
    {
        DrawMenuAtoraSelect();
    }

    // BtlDrawOption(): it calls DrawMenuOption, setbilinear.
    DC_FUNCTION(0x1f5830, "BtlDrawOption__Fv", void, BtlDrawOption, ())
    {
        DrawMenuOption();
        setbilinear(0);
    }

    // BtlDrawSave(): it calls DrawMenuSave, setbilinear.
    DC_FUNCTION(0x1f5860, "BtlDrawSave__Fv", void, BtlDrawSave, ())
    {
        DrawMenuSave(0x29d4e8);
        setbilinear(0);
    }

    // BtlMenuDrawSpecialFlag(int): it calls GetMenuAtraEventFlag.
    DC_FUNCTION(0x1f6150, "BtlMenuDrawSpecialFlag__Fi", int, BtlMenuDrawSpecialFlag, (int a0))
    {
        World &w = world();
        int n = a0;
        int battleMenuFlag = w.battleMenuFlag;
        if ((battleMenuFlag == 12 || battleMenuFlag == 4 || battleMenuFlag == 20) && GetMenuAtraEventFlag())
            n = 0;
        int state = w.menuCharaRing.state;
        if (state != 4 && state != 5)
            return n;
        return 0;
    }

    // BattleMenuExit(): it calls GetMenuModeMax, ReadBGSync, ExitBattleMenu.
    DC_FUNCTION(0x1f6a40, "BattleMenuExit__Fv", int, BattleMenuExit, ())
    {
        World &w = world();
        for (int i = 0; turn(i < GetMenuModeMax()); i++)
        {
            Pointer<IconPlace> iconPlace((i << 3) + 0x1d90420);
            Float x = asFloat(iconPlace->x);
            iconPlace->x = (x + (-198.0f - x) / 4.0f).bits;
        }
        Float f = asFloat(w.battleEffectCount) + 1.0f;
        w.battleEffectCount = f.bits;
        if (f <= 20.0f || ReadBGSync())
            return 1;
        ExitBattleMenu(1);
        return 0;
    }

    // MapNoTransFunc(int): a leaf (no calls).
    DC_ROUTINE(0x20ad80, "MapNoTransFunc__Fi", leaf, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x20ade4: goto L20ade4;
        default: break;
        }
        call.open(0x60, saves);
        r[1].ud[0] = sd(r[4].ud[0]) < 10 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2].ud[0] = 0x290000;
            r[5].ud[0] = sx(call.sp() + 0x48);
            r[3].ud[0] = dword(call, 0x2938f0u);
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(mapNoTrans(call.ram).map4));
            dword(call, r[5].uw[0]) = r[3].ud[0];
            DC_MEMBER(MapNoTransFuncFrame, mapNumbers[4], call.ram, r[5].uw[0] + 0x8) = static_cast<uint16_t>(r[2].uw[0]);
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(MapNoTransFuncFrame, mapNumbers, call.ram, ((r[4].uw[0] << 1) + call.sp()) + 0x48)));
        }
        r[3].ud[0] = sd(r[4].ud[0]) < 11 ? 1 : 0;
        if (r[3].ud[0] == 0)
        {
            r[1].ud[0] = sd(r[4].ud[0]) < 200 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = 0x290000;
                r[6].ud[0] = 0x293900;
                r[5].ud[0] = sx(call.sp() + 0x0);
                r[3].ud[0] = 4;
                for (;;)
                {
                L20ade4:
                    lq(call.ram, r[6].uw[0], &r[2]);
                    r[6].ud[0] = sx(r[6].uw[0] + 0x10);
                    r[3].ud[0] = sx(r[3].uw[0] - 0x1);
                    sq(call.ram, r[5].uw[0], &r[2]);
                    r[5].ud[0] = sx(r[5].uw[0] + 0x10);
                    if (sd(r[3].ud[0]) <= 0)
                        break;
                    if (call.checkpoint(32, 0x20ade4))
                        return;
                }
                f[3] = word(call, r[6].uw[0]);
                r[2].ud[0] = byte(call, r[6].uw[0] + 0x4);
                word(call, r[5].uw[0]) = f[3];
                byte(call, r[5].uw[0] + 0x4) = static_cast<uint8_t>(r[2].uw[0]);
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, (r[4].uw[0] + call.sp()) - 0xb)));
            }
        }
        r[3].ud[0] = sd(r[4].ud[0]) < 200 ? 1 : 0;
        if (r[3].ud[0] == 0)
        {
            r[3].ud[0] = sx(call.sp() + 0x58);
            f[0] = gpWord(call, -0x7720);
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, call.gpRelative(-0x771c))));
            word(call, r[3].uw[0]) = f[0];
            half(call, r[3].uw[0] + 0x4) = static_cast<uint16_t>(r[2].uw[0]);
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, ((r[4].uw[0] - 0xc8) + call.sp()) + 0x58)));
        }
    out:
        call.close(0x60, saves);
    }
    DC_RESUMES(0x20ad80, 0x20ade4);

    // BattleManualInit(int *, ...): it calls InitMenuManual.
    DC_FUNCTION(0x20b070, "BattleManualInit__FPiP1", void, BattleManualInit, (int a0, int a1))
    {
        InitMenuManual(a0, a1);
    }

    // BattleManualDraw(): it calls MenuManualDraw.
    DC_FUNCTION(0x20b190, "BattleManualDraw__Fv", void, BattleManualDraw, ())
    {
        MenuManualDraw();
    }

    // DrawStatusNumberNowAndMax(int *, int, int, int, int): it calls DrawMenuNumber, DrawMenu2DSprite.
    DC_FUNCTION(0x20b1b0, "DrawStatusNumberNowAndMax__FPiiiii", int, DrawStatusNumberNowAndMax, (int a0, int a1, int a2, int a3, int a4))
    {
        Frame<0x90> frame;
        World &w = world();
        *Pointer<Quad>(frame + 0x60) = *Pointer<Quad>(2698000);
        if (Float(int(*Pointer<uint32_t>(a0))) < asFloat(*Pointer<uint32_t>(0x2a1a80)) * Float(int(*Pointer<uint32_t>(a0 + 4))))
            Member(ScreenRect, y, frame + 0x64) += 12;
        int drawMenuNumber = DrawMenuNumber(*Pointer<uint32_t>(a0 + 4), a1, a2, w.stayTexture, frame + 0x60, a3, a4);
        int y = Member(ScreenRect, y, frame + 0x64);
        Pointer<IntRect>(frame + 0x80)->x = 120;
        Member(IntRect, y, frame + 0x84) = y;
        Member(IntRect, w, frame + 0x88) = 12;
        Member(IntRect, h, frame + 0x8c) = 12;
        Pointer<IntRect>(frame + 0x70)->x = drawMenuNumber - 11;
        Member(IntRect, y, frame + 0x74) = a2;
        Member(IntRect, w, frame + 0x78) = 12;
        Member(IntRect, h, frame + 0x7c) = 12;
        DrawMenu2DSprite(w.stayTexture, frame + 0x70, frame + 0x80, a4);
        return DrawMenuNumber(*Pointer<uint32_t>(a0), drawMenuNumber - 11, a2, w.stayTexture, frame + 0x60, a3, a4);
    }

    // MenuClsMes::InitMes(): a leaf (no calls).
    DC_FUNCTION(0x20b580, "InitMes__10MenuClsMesFv", void, MenuClsMes_InitMes, (Pointer<MenuClsMes> self))
    {
        self->clsMes = 0x1da9080;
    }

    // MenuClsMes::InitData(): a leaf (no calls).
    DC_FUNCTION(0x20b5a0, "InitData__10MenuClsMesFv", void, MenuClsMes_InitData, (Pointer<MenuClsMes> self))
    {
        self->word08 = 366;
        self->word0C = 166;
        self->mode = 0;
        self->statusFlags = 0;
        self->statusCount = 0;
        self->half06 = 0;
    }

    // MenuClsMes::NowWeaponStatus(WEAPON_HAVE *): it calls CheckWeaponOptionStatus, ClsMes::MakeMesWin.
    DC_FUNCTION(0x20b7f0, "NowWeaponStatus__10MenuClsMesFP11WEAPON_HAVE", void, MenuClsMes_NowWeaponStatus, (Pointer<MenuClsMes> self, Pointer<WeaponHave> a1))
    {
        self->weapon = a1.address;
        self->statusFlags = 1;
        self->statusCount = 0;
        if (!a1)
            return;
        self->statusFlags = int16_t(a1->statusFlags);
        for (int i = 0; turn(i < 6); i++)
        {
            int n = int16_t(*Pointer<uint16_t>(self->weapon + (i << 5) + 44));
            if (n && n != 1)
                self->statusFlags |= n;
        }
        self->statusFlags = CheckWeaponOptionStatus(self->statusFlags);
        self->statusCount = 0;
        int n2 = 0;
        for (int i2 = 1; turn(i2 < 14); i2++)
        {
            if (self->statusFlags & (1 << (i2 & 31)))
            {
                int n3 = i2 + 69;
                int n4 = (int16_t(self->statusCount) << 2) + self->clsMes;
                int n5 = n4 + 5856;
                if (n3 != *Pointer<uint32_t>(n4 + 5856))
                    n2 = 1;
                *Pointer<uint32_t>(n5) = n3;
                self->statusCount++;
            }
        }
        for (int statusCount = int16_t(self->statusCount); turn(statusCount < 10); statusCount++)
            Pointer<ClsMes>(self->clsMes)->textVars[statusCount] = 0;
        if (!n2)
            return;
        Pointer<ClsMes>(self->clsMes)->mesId = -1;
        ClsMes_MakeMesWin(self->clsMes, 422);
    }

    // MenuClsMes::Step(): it calls GetNowSelectWeapon, MenuClsMes::NowWeaponStatus, ClsMes::Step.
    DC_FUNCTION(0x20b960, "Step__10MenuClsMesFv", void, MenuClsMes_Step, (Pointer<MenuClsMes> self))
    {
        if (!self->clsMes)
            return;
        int mode = int8_t(self->mode);
        if (mode != 2 && mode != 1)
            return;
        MenuClsMes_NowWeaponStatus(self, GetNowSelectWeapon());
        ClsMes_Step(self->clsMes);
    }

    // GetNowMotionStepCnt(int): a leaf (no calls).
    DC_FUNCTION(0x20de80, "GetNowMotionStepCnt__Fi", int, GetNowMotionStepCnt, (int a0))
    {
        int n = 0;
        if (a0 & 64)
            n = 1;
        if (!(a0 & 4) && !(a0 & 2))
            return n;
        return 2;
    }

    // SetItemMenuColor(int): it calls MGGetAmbient, GetNowActiveCharaStatus, MGSetAmbient.
    DC_FUNCTION(0x20e020, "SetItemMenuColor__Fi", void, SetItemMenuColor, (int a0))
    {
        Frame<0x40> frame;
        MGGetAmbient(0x1d9eed0);
        int nowActiveCharaStatus = GetNowActiveCharaStatus(a0);
        int n = 0;
        Float f = 0;
        Float f2 = 0;
        Float f3 = 0;
        if (nowActiveCharaStatus & 4)
        {
            f = 83.0f;
            f2 = 104.0f;
            f3 = 95.0f;
            n = 1;
        }
        if (nowActiveCharaStatus & 64)
        {
            f = 36.0f;
            f2 = 148.0f;
            f3 = 195.0f;
            n = 1;
        }
        if (nowActiveCharaStatus & 16)
        {
            f = 156.0f;
            f2 = 122.0f;
            f3 = 182.0f;
            n = 1;
        }
        if (nowActiveCharaStatus & 32)
        {
            f = 171.0f;
            f2 = 40.0f;
            f3 = 125.0f;
            n = 1;
        }
        if (nowActiveCharaStatus & 8)
        {
            f = 230.0f;
            f2 = 168.0f;
            f3 = 92.0f;
            n = 1;
        }
        if (n == 1)
        {
            Pointer<FVector>(frame + 0x30)->x = f.bits;
            Member(FVector, y, frame + 0x34) = f2.bits;
            Member(FVector, z, frame + 0x38) = f3.bits;
            Member(FVector, w, frame + 0x3c) = Float(128.0f).bits;
            MGSetAmbient(frame + 0x30);
        }
    }

    // LoadFileMenuData(char *, unsigned int *): it calls GetPathReadDifferntLang, strcat, LoadFile.
    DC_FUNCTION(0x22bb40, "LoadFileMenuData__FPcPUi", int, LoadFileMenuData, (int a0, int a1))
    {
        Frame<0x40> frame;
        GetPathReadDifferntLang(0x1da8fd0);
        strcat(0x1da8fd0, a0);
        LoadFile(0x1da8fd0, a1, frame + 0x3c);
        return Pointer<FileSize>(frame + 0x3c)->size;
    }

    // Get3DPosTo2DPos(CFrame *, int *): it calls CFrame::GetWorldPosition, MGRotTransPers2D.
    DC_FUNCTION(0x22c020, "Get3DPosTo2DPos__FP6CFramePi", int, Get3DPosTo2DPos, (int a0, Pointer<IntVector> a1))
    {
        Frame<0x50> frame;
        int n = frame + 0x30;
        *Pointer<Quad>(n) = *Pointer<Quad>(0x294590);
        CFrame_GetWorldPosition(a0, frame + 0x20, n);
        int mGRotTransPers2D = MGRotTransPers2D(frame + 0x40, frame + 0x20, 0);
        a1->x = *Pointer<uint32_t>(frame + 0x40);
        a1->y = *Pointer<uint32_t>(frame + 0x44);
        return mGRotTransPers2D;
    }

    // GetMenuCommonFontW(int, int): a leaf (no calls).
    DC_FUNCTION(0x22c090, "GetMenuCommonFontW__Fii", int, GetMenuCommonFontW, (int a0, int a1))
    {
        Frame<0x10> frame;
        int n = frame + 0x8;
        int n2 = int16_t(*Pointer<uint16_t>(0x2a21a4));
        int n3 = *Pointer<uint8_t>(0x2a21a6);
        *Pointer<uint32_t>(n) = *Pointer<uint32_t>(0x2a21a0);
        *Pointer<uint16_t>(n + 4) = n2;
        Member(GetMenuCommonFontWFrame, widths[6], uint32_t(n + 6)) = n3;
        return int8_t(Pointer<GetMenuCommonFontWFrame>(a0 + (frame + 0))->widths[0]);
    }

    // GetMenuCommonPutXY(ClsMes *, int): it calls ClsMes::NeedMesWinWH.
    DC_FUNCTION(0x22c0d0, "GetMenuCommonPutXY__FP6ClsMesi", void, GetMenuCommonPutXY, (Pointer<ClsMes> a0, int a1))
    {
        Frame<0x40> frame;
        if (!a0)
            return;
        ClsMes_NeedMesWinWH(a0, a0->mesId, frame + 0x30);
        a0->x = a1 - (int(Member(MesWinSize, widthPx, frame + 0x38)) >> 1);
    }

    // DrawMenuClsMes(ClsMes *, int, int): it calls ClsMes::Step, ClsMes::DrawMesWin.
    DC_FUNCTION(0x22cea0, "DrawMenuClsMes__FP6ClsMesii", void, DrawMenuClsMes, (Pointer<ClsMes> a0, int a1, int a2))
    {
        if (!a0)
            return;
        a0->x = a1;
        a0->y = a2;
        ClsMes_Step(a0);
        ClsMes_DrawMesWin(a0);
    }

    // ComMenuSePlay(int): it calls SndSePlay.
    DC_FUNCTION(0x22cef0, "ComMenuSePlay__Fi", void, ComMenuSePlay, (int a0))
    {
        if (a0 < 0)
            return;
        SndSePlay(a0, -1, 0);
    }

    // DrawAttachNumberOrWeapon(int, int, int, int, int, int, int, int): it calls CTextureManager::GetTexture,
    // MenuTextureClip, DrawObjectVibe, DrawMenu2DSprite, RetCTex.
    DC_FUNCTION(0x22d780, "DrawAttachNumberOrWeapon__Fiiiiiiii", void, DrawAttachNumberOrWeapon, (int a0, int a1, int a2, int a3, int a4, int a5, int a6, int a7))
    {
        Frame<0xf0> frame;
        World &w = world();
        CTextureManager_GetTexture2(0x1c75870, 0x29f1a8, -1);
        if (a5 > 0 && a4 >= 91 && a4 < 95)
        {
            int n = a0 + 12;
            Pointer<MenuClipY>(frame + 0xe0)->y = a1 + 10;
            int n2 = a5 - 1;
            *Pointer<uint32_t>(frame + 0xe4) = (((n2 << 3) + n2) << 1) + 132;
            Pointer<MenuClipV>(frame + 0xe8)->v = 176;
            Pointer<MenuClipHeight>(frame + 0xec)->height = 20;
            MenuTextureClip(frame + 0xe0, frame + 0xe8, frame + 0xec, a2, a3 - 2);
            int y = Pointer<MenuClipY>(frame + 0xe0)->y;
            if (y < a3)
            {
                int height = Pointer<MenuClipHeight>(frame + 0xec)->height;
                int v = Pointer<MenuClipV>(frame + 0xe8)->v;
                Pointer<IntRect>(frame + 0xa0)->x = *Pointer<uint32_t>(frame + 0xe4);
                Member(IntRect, y, frame + 0xa4) = v;
                Member(IntRect, w, frame + 0xa8) = 18;
                Member(IntRect, h, frame + 0xac) = height;
                if (a7)
                    DrawObjectVibe(n, y, w.stayTexture, frame + 0xa0, 128, 128);
                else
                {
                    Pointer<IntRect>(frame + 0xc0)->x = n;
                    Member(IntRect, y, frame + 0xc4) = y;
                    Member(IntRect, w, frame + 0xc8) = 18;
                    Member(IntRect, h, frame + 0xcc) = height;
                    DrawMenu2DSprite(w.stayTexture, frame + 0xc0, frame + 0xa0, a6);
                }
            }
        }
        if (a4 != 90)
            return;
        int retCTex = RetCTex(int16_t(a5), frame + 0xe4, frame + 0xe8);
        if (!retCTex)
            return;
        Pointer<MenuClipHeight>(frame + 0xec)->height = 32;
        Pointer<MenuClipY>(frame + 0xe0)->y = a1;
        MenuTextureClip(frame + 0xe0, frame + 0xe8, frame + 0xec, a2, a3);
        int height2 = Pointer<MenuClipHeight>(frame + 0xec)->height;
        int v2 = Pointer<MenuClipV>(frame + 0xe8)->v;
        Pointer<IntRect>(frame + 0xb0)->x = *Pointer<uint32_t>(frame + 0xe4);
        Member(IntRect, y, frame + 0xb4) = v2;
        Member(IntRect, w, frame + 0xb8) = 32;
        Member(IntRect, h, frame + 0xbc) = height2;
        if (a7)
        {
            DrawObjectVibe(a0, Pointer<MenuClipY>(frame + 0xe0)->y, retCTex, frame + 0xb0, 128, 128);
            return;
        }
        int y2 = Pointer<MenuClipY>(frame + 0xe0)->y;
        Pointer<IntRect>(frame + 0xd0)->x = a0;
        Member(IntRect, y, frame + 0xd4) = y2;
        Member(IntRect, w, frame + 0xd8) = 32;
        Member(IntRect, h, frame + 0xdc) = height2;
        DrawMenu2DSprite(retCTex, frame + 0xd0, frame + 0xb0, int64_t(uint64_t(a6) << 39) >> 39);
    }

    // SetspRGBA(spRGBA *, int, int, int, int): a leaf (no calls).
    DC_FUNCTION(0x152010, "SetspRGBA__FP6spRGBAiiii", void, SetspRGBA, (Pointer<SpriteRgba> a0, int a1, int a2, int a3, int a4))
    {
        a0->red = a1;
        a0->green = a2;
        a0->blue = a3;
        a0->alpha = a4;
    }

    // ClsMes::DrawMesWin_sub(CTexture *, int, int, int): it calls AreaAddPos, LinerInterpolation, fptosi, SetspRGBA,
    // set2DSprite.
    DC_ROUTINE(0x152030, "DrawMesWin_sub__6ClsMesFP8CTextureiii", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0xb0}, {30, 0xa0}, {23, 0x90}, {22, 0x80},
                                                                    {21, 0x70}, {20, 0x60}, {19, 0x50}, {18, 0x40},
                                                                    {17, 0x30}, {16, 0x20}};
        switch (call.from)
        {
        case 0x1520e4: goto L1520e4;
        case 0x152114: goto L152114;
        case 0x152138: goto L152138;
        case 0x15215c: goto L15215c;
        case 0x152198: goto L152198;
        case 0x1521c4: goto L1521c4;
        case 0x152204: goto L152204;
        case 0x152210: goto L152210;
        case 0x152238: goto L152238;
        case 0x152244: goto L152244;
        case 0x152264: goto L152264;
        case 0x152280: goto L152280;
        case 0x1522c0: goto L1522c0;
        case 0x1522dc: goto L1522dc;
        case 0x152338: goto L152338;
        case 0x15236c: goto L15236c;
        case 0x152378: goto L152378;
        case 0x152394: goto L152394;
        case 0x1523a0: goto L1523a0;
        case 0x1523b4: goto L1523b4;
        case 0x1523c4: goto L1523c4;
        case 0x152450: goto L152450;
        case 0x15245c: goto L15245c;
        case 0x152478: goto L152478;
        case 0x152484: goto L152484;
        case 0x152498: goto L152498;
        case 0x1524a8: goto L1524a8;
        case 0x152588: goto L152588;
        case 0x1525e4: goto L1525e4;
        case 0x152644: goto L152644;
        case 0x152698: goto L152698;
        case 0x1526ec: goto L1526ec;
        case 0x152744: goto L152744;
        case 0x1527a0: goto L1527a0;
        case 0x152800: goto L152800;
        case 0x152868: goto L152868;
        case 0x1528e0: goto L1528e0;
        default: break;
        }
        call.open(0x2f0, saves);
        DC_MEMBER(FloatSaves, f23, call.ram, call.sp() + 0x1c) = f[23];
        DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x18) = f[22];
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x14) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp() + 0x10) = f[20];
        r[19] = r[4];
        r[21] = r[5];
        r[23] = r[6];
        r[30] = r[7];
        DC_MEMBER(ArgSpills, r8, call.ram, call.sp() + 0x16c) = r[8].uw[0];
        DC_MEMBER(DrawMesWinSubFrame, box[0], call.ram, call.sp() + 0x170) = DC_FIELD(ClsMes, frameX, call.ram, r[4].uw[0]);
        r[20].ud[0] = sx(call.sp() + 0x174);
        DC_MEMBER(DrawMesWinSubFrame, box[1], call.ram, r[20].uw[0]) = DC_FIELD(ClsMes, frameY, call.ram, r[4].uw[0]);
        r[18].ud[0] = sx(call.sp() + 0x178);
        DC_MEMBER(DrawMesWinSubFrame, box[2], call.ram, r[18].uw[0]) = DC_FIELD(ClsMes, frameX, call.ram, r[4].uw[0]) + DC_FIELD(ClsMes, frameWidth, call.ram, r[4].uw[0]);
        r[3].ud[0] = sx(DC_FIELD(ClsMes, frameY, call.ram, r[4].uw[0]));
        r[17].ud[0] = sx(call.sp() + 0x17c);
        DC_MEMBER(DrawMesWinSubFrame, box[3], call.ram, r[17].uw[0]) = r[3].uw[0] + DC_FIELD(ClsMes, frameHeight, call.ram, r[4].uw[0]);
        DC_MEMBER(DrawMesWinSubFrame, point[0], call.ram, call.sp() + 0x2e0) = DC_FIELD(ClsMes, centerX, call.ram, r[4].uw[0]);
        r[2].ud[0] = sx(DC_FIELD(ClsMes, centerY, call.ram, r[4].uw[0]));
        r[16].ud[0] = sx(call.sp() + 0x2e4);
        DC_MEMBER(DrawMesWinSubFrame, point[1], call.ram, r[16].uw[0]) = r[2].uw[0];
        r[4].ud[0] = sx(call.sp() + 0x170);
        r[5].ud[0] = sx(call.sp() + 0x2e0);
        r[6] = r[4];
        if (call.callGuest(8, 0x14c620, 0x1520e4)) // AreaAddPos
            return;
    L1520e4:
        r[2].ud[0] = sx(DC_FIELD(ClsMes, tailOn, call.ram, r[19].uw[0]));
        if (r[2].ud[0] != 0)
        {
            DC_MEMBER(DrawMesWinSubFrame, point[0], call.ram, call.sp() + 0x2e0) = DC_FIELD(ClsMes, tailTipX, call.ram, r[19].uw[0]);
            r[2].ud[0] = sx(DC_FIELD(ClsMes, tailTipY, call.ram, r[19].uw[0]));
            DC_MEMBER(DrawMesWinSubFrame, point[1], call.ram, r[16].uw[0]) = r[2].uw[0];
            r[4].ud[0] = sx(call.sp() + 0x170);
            r[5].ud[0] = sx(call.sp() + 0x2e0);
            r[6] = r[4];
            if (call.callGuest(8, 0x14c620, 0x152114)) // AreaAddPos
                return;
        L152114:
            DC_MEMBER(DrawMesWinSubFrame, point[0], call.ram, call.sp() + 0x2e0) = DC_FIELD(ClsMes, tailCorner0X, call.ram, r[19].uw[0]);
            r[2].ud[0] = sx(DC_FIELD(ClsMes, tailCorner0Y, call.ram, r[19].uw[0]));
            DC_MEMBER(DrawMesWinSubFrame, point[1], call.ram, r[16].uw[0]) = r[2].uw[0];
            r[4].ud[0] = sx(call.sp() + 0x170);
            r[5].ud[0] = sx(call.sp() + 0x2e0);
            r[6] = r[4];
            if (call.callGuest(8, 0x14c620, 0x152138)) // AreaAddPos
                return;
        L152138:
            DC_MEMBER(DrawMesWinSubFrame, point[0], call.ram, call.sp() + 0x2e0) = DC_FIELD(ClsMes, tailCorner1X, call.ram, r[19].uw[0]);
            r[2].ud[0] = sx(DC_FIELD(ClsMes, tailCorner1Y, call.ram, r[19].uw[0]));
            DC_MEMBER(DrawMesWinSubFrame, point[1], call.ram, r[16].uw[0]) = r[2].uw[0];
            r[4].ud[0] = sx(call.sp() + 0x170);
            r[5].ud[0] = sx(call.sp() + 0x2e0);
            r[6] = r[4];
            if (call.callGuest(8, 0x14c620, 0x15215c)) // AreaAddPos
                return;
        L15215c:
            r[3].ud[0] = sx(DC_FIELD(ClsMes, balloonShape, call.ram, r[19].uw[0]));
            r[2].ud[0] = 2;
            if (r[3].ud[0] == r[2].ud[0])
            {
                DC_MEMBER(DrawMesWinSubFrame, point[0], call.ram, call.sp() + 0x2e0) = DC_FIELD(ClsMes, tailTipX, call.ram, r[19].uw[0]) - 0x5;
                r[2].ud[0] = sx(DC_FIELD(ClsMes, tailTipY, call.ram, r[19].uw[0]) - 0x5);
                DC_MEMBER(DrawMesWinSubFrame, point[1], call.ram, r[16].uw[0]) = r[2].uw[0];
                r[4].ud[0] = sx(call.sp() + 0x170);
                r[5].ud[0] = sx(call.sp() + 0x2e0);
                r[6] = r[4];
                if (call.callGuest(8, 0x14c620, 0x152198)) // AreaAddPos
                    return;
            L152198:
                DC_MEMBER(DrawMesWinSubFrame, point[0], call.ram, call.sp() + 0x2e0) = DC_FIELD(ClsMes, tailTipX, call.ram, r[19].uw[0]) + 0x5;
                r[2].ud[0] = sx(DC_FIELD(ClsMes, tailTipY, call.ram, r[19].uw[0]) + 0x5);
                DC_MEMBER(DrawMesWinSubFrame, point[1], call.ram, r[16].uw[0]) = r[2].uw[0];
                r[4].ud[0] = sx(call.sp() + 0x170);
                r[5].ud[0] = sx(call.sp() + 0x2e0);
                r[6] = r[4];
                if (call.callGuest(8, 0x14c620, 0x1521c4)) // AreaAddPos
                    return;
            }
        }
    L1521c4:
        r[3].ud[0] = sx(DC_MEMBER(DrawMesWinSubFrame, box[0], call.ram, call.sp() + 0x170));
        DC_MEMBER(DrawMesWinSubFrame, boxTop, call.ram, call.sp() + 0xc0) = DC_MEMBER(DrawMesWinSubFrame, box[1], call.ram, r[20].uw[0]);
        r[4].ud[0] = sx(DC_MEMBER(DrawMesWinSubFrame, box[3], call.ram, r[17].uw[0]));
        r[18].ud[0] = sx(DC_MEMBER(DrawMesWinSubFrame, box[2], call.ram, r[18].uw[0]) - r[3].uw[0]);
        r[2].ud[0] = sx(DC_MEMBER(DrawMesWinSubFrame, boxTop, call.ram, call.sp() + 0xc0));
        r[17].ud[0] = sx(r[4].uw[0] - r[2].uw[0]);
        f[12] = bozo::ps2f::fromInt(DC_FIELD(ClsMes, centerX, call.ram, r[19].uw[0]));
        f[0] = r[3].uw[0];
        f[13] = bozo::ps2f::fromInt(f[0]);
        f[14] = DC_FIELD(ClsMes, fade, call.ram, r[19].uw[0]);
        if (call.callGuest(8, 0x14c600, 0x152204)) // LinerInterpolation
            return;
    L152204:
        f[12] = f[0];
        if (call.callGuest(8, 0x1110b0, 0x152210)) // fptosi
            return;
    L152210:
        r[22] = r[2];
        f[12] = bozo::ps2f::fromInt(DC_FIELD(ClsMes, centerY, call.ram, r[19].uw[0]));
        r[2].ud[0] = sx(DC_MEMBER(DrawMesWinSubFrame, boxTop, call.ram, call.sp() + 0xc0));
        f[0] = r[2].uw[0];
        f[13] = bozo::ps2f::fromInt(f[0]);
        f[14] = DC_FIELD(ClsMes, fade, call.ram, r[19].uw[0]);
        if (call.callGuest(8, 0x14c600, 0x152238)) // LinerInterpolation
            return;
    L152238:
        f[12] = f[0];
        if (call.callGuest(8, 0x1110b0, 0x152244)) // fptosi
            return;
    L152244:
        r[16] = r[2];
        f[20] = DC_FIELD(ClsMes, fade, call.ram, r[19].uw[0]);
        f[0] = bozo::ps2f::fromInt(r[18].uw[0]);
        f[12] = bozo::fmul(call.ctx, f[0], f[20]);
        if (call.callGuest(8, 0x1110b0, 0x152264)) // fptosi
            return;
    L152264:
        r[18] = r[2];
        f[0] = bozo::ps2f::fromInt(r[17].uw[0]);
        f[12] = bozo::fmul(call.ctx, f[0], f[20]);
        if (call.callGuest(8, 0x1110b0, 0x152280)) // fptosi
            return;
    L152280:
        r[20] = r[2];
        r[17] = r[16];
        r[16].ud[0] = sx(r[16].uw[0] - DC_MEMBER(DrawMesWinSubFrame, boxTop, call.ram, call.sp() + 0xc0));
        r[23].ud[0] = sx(r[22].uw[0] + r[23].uw[0]);
        r[17].ud[0] = sx(r[17].uw[0] + r[30].uw[0]);
        r[3].ud[0] = sx(DC_MEMBER(ArgSpills, r8, call.ram, call.sp() + 0x16c));
        if (r[3].ud[0] == 0)
            goto L152870;
        r[4].ud[0] = sx(call.sp() + 0x2e8);
        r[5].ud[0] = 0x80;
        r[6] = r[5];
        r[7] = r[5];
        r[8] = r[5];
        if (call.callGuest(8, 0x152010, 0x1522c0)) // SetspRGBA
            return;
    L1522c0:
        r[4].ud[0] = sx(call.sp() + 0x2ec);
        r[5].ud[0] = 0x60;
        r[6] = r[5];
        r[7] = r[5];
        r[8].ud[0] = 0x80;
        if (call.callGuest(8, 0x152010, 0x1522dc)) // SetspRGBA
            return;
    L1522dc:
        r[2].ud[0] = sx(world().mesAbsDrawOff);
        if (r[2].ud[0] == 0)
        {
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x190) = r[22].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x194) = r[16].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x198) = r[18].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x19c) = r[20].uw[0];
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x180) = r[23].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x184) = r[17].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x188) = r[18].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x18c) = r[20].uw[0];
            r[2].ud[0] = 1;
            DC_MEMBER(StackArgs, arg9, call.ram, call.sp()) = r[2].ud[0];
            r[4].ud[0] = 0;
            r[5] = r[21];
            r[6].ud[0] = sx(call.sp() + 0x180);
            r[7].ud[0] = sx(call.sp() + 0x190);
            r[8].ud[0] = sx(call.sp() + 0x2ec);
            r[9] = r[8];
            r[10] = r[8];
            r[11] = r[8];
            if (call.callGuest(8, 0x15c980, 0x152338)) // set2DSprite
                return;
        }
    L152338:
        f[0] = DC_FIELD(ClsMes, frameX, call.ram, r[19].uw[0]);
        f[20] = bozo::ps2f::fromInt(DC_FIELD(ClsMes, frameY, call.ram, r[19].uw[0]));
        f[21] = bozo::ps2f::fromInt(DC_FIELD(ClsMes, frameWidth, call.ram, r[19].uw[0]));
        f[22] = bozo::ps2f::fromInt(DC_FIELD(ClsMes, frameHeight, call.ram, r[19].uw[0]));
        f[1] = DC_FIELD(ClsMes, centerX, call.ram, r[19].uw[0]);
        f[12] = bozo::ps2f::fromInt(f[1]);
        f[13] = bozo::ps2f::fromInt(f[0]);
        f[14] = DC_FIELD(ClsMes, fade, call.ram, r[19].uw[0]);
        if (call.callGuest(8, 0x14c600, 0x15236c)) // LinerInterpolation
            return;
    L15236c:
        f[12] = f[0];
        if (call.callGuest(8, 0x1110b0, 0x152378)) // fptosi
            return;
    L152378:
        r[22] = r[2];
        f[0] = DC_FIELD(ClsMes, centerY, call.ram, r[19].uw[0]);
        f[12] = bozo::ps2f::fromInt(f[0]);
        f[13] = f[20];
        f[14] = DC_FIELD(ClsMes, fade, call.ram, r[19].uw[0]);
        if (call.callGuest(8, 0x14c600, 0x152394)) // LinerInterpolation
            return;
    L152394:
        f[12] = f[0];
        if (call.callGuest(8, 0x1110b0, 0x1523a0)) // fptosi
            return;
    L1523a0:
        r[17] = r[2];
        f[20] = DC_FIELD(ClsMes, fade, call.ram, r[19].uw[0]);
        f[12] = bozo::fmul(call.ctx, f[21], f[20]);
        if (call.callGuest(8, 0x1110b0, 0x1523b4)) // fptosi
            return;
    L1523b4:
        r[23] = r[2];
        f[12] = bozo::fmul(call.ctx, f[22], f[20]);
        if (call.callGuest(8, 0x1110b0, 0x1523c4)) // fptosi
            return;
    L1523c4:
        DC_MEMBER(DrawMesWinSubFrame, height, call.ram, call.sp() + 0xd8) = r[2].uw[0];
        f[4] = bozo::ps2f::fromInt(DC_FIELD(ClsMes, frameWidth, call.ram, r[19].uw[0]));
        f[2] = 0x40c00000;
        f[13] = bozo::fadd(call.ctx, bozo::ps2f::fromInt(DC_FIELD(ClsMes, frameX, call.ram, r[19].uw[0])), bozo::fdiv(call.ctx, f[4], f[2]));
        f[3] = bozo::ps2f::fromInt(DC_FIELD(ClsMes, frameHeight, call.ram, r[19].uw[0]));
        f[21] = bozo::fadd(call.ctx, bozo::ps2f::fromInt(DC_FIELD(ClsMes, frameY, call.ram, r[19].uw[0])), bozo::fdiv(call.ctx, f[3], f[2]));
        f[2] = 0x40000000;
        r[2].ud[0] = 0x40400000;
        f[1] = r[2].uw[0];
        f[22] = bozo::fdiv(call.ctx, bozo::fmul(call.ctx, f[2], f[4]), f[1]);
        f[23] = bozo::fdiv(call.ctx, bozo::fmul(call.ctx, f[2], f[3]), f[1]);
        f[0] = DC_FIELD(ClsMes, centerX, call.ram, r[19].uw[0]);
        f[12] = bozo::ps2f::fromInt(f[0]);
        f[14] = f[20];
        if (call.callGuest(8, 0x14c600, 0x152450)) // LinerInterpolation
            return;
    L152450:
        f[12] = f[0];
        if (call.callGuest(8, 0x1110b0, 0x15245c)) // fptosi
            return;
    L15245c:
        r[16] = r[2];
        f[0] = DC_FIELD(ClsMes, centerY, call.ram, r[19].uw[0]);
        f[12] = bozo::ps2f::fromInt(f[0]);
        f[13] = f[21];
        f[14] = DC_FIELD(ClsMes, fade, call.ram, r[19].uw[0]);
        if (call.callGuest(8, 0x14c600, 0x152478)) // LinerInterpolation
            return;
    L152478:
        f[12] = f[0];
        if (call.callGuest(8, 0x1110b0, 0x152484)) // fptosi
            return;
    L152484:
        r[18] = r[2];
        f[20] = DC_FIELD(ClsMes, fade, call.ram, r[19].uw[0]);
        f[12] = bozo::fmul(call.ctx, f[22], f[20]);
        if (call.callGuest(8, 0x1110b0, 0x152498)) // fptosi
            return;
    L152498:
        r[19] = r[2];
        f[12] = bozo::fmul(call.ctx, f[23], f[20]);
        if (call.callGuest(8, 0x1110b0, 0x1524a8)) // fptosi
            return;
    L1524a8:
        r[20] = r[2];
        DC_MEMBER(DrawMesWinSubFrame, middleX, call.ram, call.sp() + 0x150) = r[16].uw[0] + r[19].uw[0];
        DC_MEMBER(DrawMesWinSubFrame, topY, call.ram, call.sp() + 0xdc) = r[17].uw[0];
        DC_MEMBER(DrawMesWinSubFrame, middleY, call.ram, call.sp() + 0xe0) = r[18].uw[0];
        DC_MEMBER(DrawMesWinSubFrame, bottomY, call.ram, call.sp() + 0xf0) = r[18].uw[0] + r[2].uw[0];
        r[30].ud[0] = sx(r[16].uw[0] - r[22].uw[0]);
        r[23].ud[0] = sx(((r[22].uw[0] + r[23].uw[0]) - r[16].uw[0]) - r[19].uw[0]);
        DC_MEMBER(DrawMesWinSubFrame, topHeight, call.ram, call.sp() + 0x100) = r[18].uw[0] - r[17].uw[0];
        DC_MEMBER(DrawMesWinSubFrame, bottomHeight, call.ram, call.sp() + 0x110) = ((r[17].uw[0] + DC_MEMBER(DrawMesWinSubFrame, height, call.ram, call.sp() + 0xd8)) - r[18].uw[0]) - r[20].uw[0];
        r[3].ud[0] = sx(DC_MEMBER(DrawMesWinSubFrame, boxTop, call.ram, call.sp() + 0xc0));
        r[17].ud[0] = sx(r[17].uw[0] - r[3].uw[0]);
        r[18].ud[0] = sx(r[18].uw[0] - r[3].uw[0]);
        DC_MEMBER(DrawMesWinSubFrame, relBottomY, call.ram, call.sp() + 0x120) = r[18].uw[0] + r[2].uw[0];
        DC_MEMBER(DrawMesWinSubFrame, relTopHeight, call.ram, call.sp() + 0x130) = r[18].uw[0] - r[17].uw[0];
        DC_MEMBER(DrawMesWinSubFrame, relBottomHeight, call.ram, call.sp() + 0x140) = ((r[17].uw[0] + DC_MEMBER(DrawMesWinSubFrame, height, call.ram, call.sp() + 0xd8)) - r[18].uw[0]) - r[20].uw[0];
        r[3].ud[0] = sx(world().mesAbsDrawOff);
        if (r[3].ud[0] == 0)
        {
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x1b0) = r[22].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x1b4) = r[17].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x1b8) = r[30].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x1bc) = DC_MEMBER(DrawMesWinSubFrame, relTopHeight, call.ram, call.sp() + 0x130);
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x1a0) = r[22].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x1a4) = DC_MEMBER(DrawMesWinSubFrame, topY, call.ram, call.sp() + 0xdc);
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x1a8) = r[30].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x1ac) = DC_MEMBER(DrawMesWinSubFrame, topHeight, call.ram, call.sp() + 0x100);
            r[2].ud[0] = 1;
            DC_MEMBER(StackArgs, arg9, call.ram, call.sp()) = r[2].ud[0];
            r[4].ud[0] = 0;
            r[5] = r[21];
            r[6].ud[0] = sx(call.sp() + 0x1a0);
            r[7].ud[0] = sx(call.sp() + 0x1b0);
            r[8].ud[0] = sx(call.sp() + 0x2ec);
            r[9] = r[8];
            r[10] = r[8];
            r[11].ud[0] = sx(call.sp() + 0x2e8);
            if (call.callGuest(8, 0x15c980, 0x152588)) // set2DSprite
                return;
        L152588:
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x1d0) = r[16].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x1d4) = r[17].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x1d8) = r[19].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x1dc) = DC_MEMBER(DrawMesWinSubFrame, relTopHeight, call.ram, call.sp() + 0x130);
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x1c0) = r[16].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x1c4) = DC_MEMBER(DrawMesWinSubFrame, topY, call.ram, call.sp() + 0xdc);
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x1c8) = r[19].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x1cc) = DC_MEMBER(DrawMesWinSubFrame, topHeight, call.ram, call.sp() + 0x100);
            r[2].ud[0] = 1;
            DC_MEMBER(StackArgs, arg9, call.ram, call.sp()) = r[2].ud[0];
            r[4].ud[0] = 0;
            r[5] = r[21];
            r[6].ud[0] = sx(call.sp() + 0x1c0);
            r[7].ud[0] = sx(call.sp() + 0x1d0);
            r[8].ud[0] = sx(call.sp() + 0x2ec);
            r[9] = r[8];
            r[10].ud[0] = sx(call.sp() + 0x2e8);
            r[11] = r[10];
            if (call.callGuest(8, 0x15c980, 0x1525e4)) // set2DSprite
                return;
        L1525e4:
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x1f0) = DC_MEMBER(DrawMesWinSubFrame, middleX, call.ram, call.sp() + 0x150);
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x1f4) = r[17].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x1f8) = r[23].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x1fc) = DC_MEMBER(DrawMesWinSubFrame, relTopHeight, call.ram, call.sp() + 0x130);
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x1e0) = DC_MEMBER(DrawMesWinSubFrame, middleX, call.ram, call.sp() + 0x150);
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x1e4) = DC_MEMBER(DrawMesWinSubFrame, topY, call.ram, call.sp() + 0xdc);
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x1e8) = r[23].uw[0];
            r[2].ud[0] = sx(DC_MEMBER(DrawMesWinSubFrame, topHeight, call.ram, call.sp() + 0x100));
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x1ec) = r[2].uw[0];
            DC_MEMBER(StackArgs, arg9, call.ram, call.sp()) = 0;
            r[4].ud[0] = 0;
            r[5] = r[21];
            r[6].ud[0] = sx(call.sp() + 0x1e0);
            r[7].ud[0] = sx(call.sp() + 0x1f0);
            r[8].ud[0] = sx(call.sp() + 0x2ec);
            r[9] = r[8];
            r[10].ud[0] = sx(call.sp() + 0x2e8);
            r[11] = r[8];
            if (call.callGuest(8, 0x15c980, 0x152644)) // set2DSprite
                return;
        L152644:
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x210) = r[22].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x214) = r[18].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x218) = r[30].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x21c) = r[20].uw[0];
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x200) = r[22].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x204) = DC_MEMBER(DrawMesWinSubFrame, middleY, call.ram, call.sp() + 0xe0);
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x208) = r[30].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x20c) = r[20].uw[0];
            r[2].ud[0] = 1;
            DC_MEMBER(StackArgs, arg9, call.ram, call.sp()) = r[2].ud[0];
            r[4].ud[0] = 0;
            r[5] = r[21];
            r[6].ud[0] = sx(call.sp() + 0x200);
            r[7].ud[0] = sx(call.sp() + 0x210);
            r[8].ud[0] = sx(call.sp() + 0x2ec);
            r[9].ud[0] = sx(call.sp() + 0x2e8);
            r[10] = r[8];
            r[11] = r[9];
            if (call.callGuest(8, 0x15c980, 0x152698)) // set2DSprite
                return;
        L152698:
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x230) = r[16].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x234) = r[18].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x238) = r[19].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x23c) = r[20].uw[0];
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x220) = r[16].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x224) = DC_MEMBER(DrawMesWinSubFrame, middleY, call.ram, call.sp() + 0xe0);
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x228) = r[19].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x22c) = r[20].uw[0];
            r[2].ud[0] = 1;
            DC_MEMBER(StackArgs, arg9, call.ram, call.sp()) = r[2].ud[0];
            r[4].ud[0] = 0;
            r[5] = r[21];
            r[6].ud[0] = sx(call.sp() + 0x220);
            r[7].ud[0] = sx(call.sp() + 0x230);
            r[8].ud[0] = sx(call.sp() + 0x2e8);
            r[9] = r[8];
            r[10] = r[8];
            r[11] = r[8];
            if (call.callGuest(8, 0x15c980, 0x1526ec)) // set2DSprite
                return;
        L1526ec:
            r[2].ud[0] = sx(DC_MEMBER(DrawMesWinSubFrame, middleX, call.ram, call.sp() + 0x150));
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x250) = r[2].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x254) = r[18].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x258) = r[23].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x25c) = r[20].uw[0];
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x240) = r[2].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x244) = DC_MEMBER(DrawMesWinSubFrame, middleY, call.ram, call.sp() + 0xe0);
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x248) = r[23].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x24c) = r[20].uw[0];
            r[2].ud[0] = 1;
            DC_MEMBER(StackArgs, arg9, call.ram, call.sp()) = r[2].ud[0];
            r[4].ud[0] = 0;
            r[5] = r[21];
            r[6].ud[0] = sx(call.sp() + 0x240);
            r[7].ud[0] = sx(call.sp() + 0x250);
            r[8].ud[0] = sx(call.sp() + 0x2e8);
            r[9].ud[0] = sx(call.sp() + 0x2ec);
            r[10] = r[8];
            r[11] = r[9];
            if (call.callGuest(8, 0x15c980, 0x152744)) // set2DSprite
                return;
        L152744:
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x270) = r[22].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x274) = DC_MEMBER(DrawMesWinSubFrame, relBottomY, call.ram, call.sp() + 0x120);
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x278) = r[30].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x27c) = DC_MEMBER(DrawMesWinSubFrame, relBottomHeight, call.ram, call.sp() + 0x140);
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x260) = r[22].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x264) = DC_MEMBER(DrawMesWinSubFrame, bottomY, call.ram, call.sp() + 0xf0);
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x268) = r[30].uw[0];
            r[2].ud[0] = sx(DC_MEMBER(DrawMesWinSubFrame, bottomHeight, call.ram, call.sp() + 0x110));
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x26c) = r[2].uw[0];
            DC_MEMBER(StackArgs, arg9, call.ram, call.sp()) = 0;
            r[4].ud[0] = 0;
            r[5] = r[21];
            r[6].ud[0] = sx(call.sp() + 0x260);
            r[7].ud[0] = sx(call.sp() + 0x270);
            r[8].ud[0] = sx(call.sp() + 0x2ec);
            r[9].ud[0] = sx(call.sp() + 0x2e8);
            r[10] = r[8];
            r[11] = r[8];
            if (call.callGuest(8, 0x15c980, 0x1527a0)) // set2DSprite
                return;
        L1527a0:
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x290) = r[16].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x294) = DC_MEMBER(DrawMesWinSubFrame, relBottomY, call.ram, call.sp() + 0x120);
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x298) = r[19].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x29c) = DC_MEMBER(DrawMesWinSubFrame, relBottomHeight, call.ram, call.sp() + 0x140);
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x280) = r[16].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x284) = DC_MEMBER(DrawMesWinSubFrame, bottomY, call.ram, call.sp() + 0xf0);
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x288) = r[19].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x28c) = DC_MEMBER(DrawMesWinSubFrame, bottomHeight, call.ram, call.sp() + 0x110);
            r[2].ud[0] = 1;
            DC_MEMBER(StackArgs, arg9, call.ram, call.sp()) = r[2].ud[0];
            r[4].ud[0] = 0;
            r[5] = r[21];
            r[6].ud[0] = sx(call.sp() + 0x280);
            r[7].ud[0] = sx(call.sp() + 0x290);
            r[8].ud[0] = sx(call.sp() + 0x2e8);
            r[9] = r[8];
            r[10].ud[0] = sx(call.sp() + 0x2ec);
            r[11] = r[10];
            if (call.callGuest(8, 0x15c980, 0x152800)) // set2DSprite
                return;
        L152800:
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x2b0) = DC_MEMBER(DrawMesWinSubFrame, middleX, call.ram, call.sp() + 0x150);
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x2b4) = DC_MEMBER(DrawMesWinSubFrame, relBottomY, call.ram, call.sp() + 0x120);
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x2b8) = r[23].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x2bc) = DC_MEMBER(DrawMesWinSubFrame, relBottomHeight, call.ram, call.sp() + 0x140);
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x2a0) = DC_MEMBER(DrawMesWinSubFrame, middleX, call.ram, call.sp() + 0x150);
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x2a4) = DC_MEMBER(DrawMesWinSubFrame, bottomY, call.ram, call.sp() + 0xf0);
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x2a8) = r[23].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x2ac) = DC_MEMBER(DrawMesWinSubFrame, bottomHeight, call.ram, call.sp() + 0x110);
            r[2].ud[0] = 1;
            DC_MEMBER(StackArgs, arg9, call.ram, call.sp()) = r[2].ud[0];
            r[4].ud[0] = 0;
            r[5] = r[21];
            r[6].ud[0] = sx(call.sp() + 0x2a0);
            r[7].ud[0] = sx(call.sp() + 0x2b0);
            r[8].ud[0] = sx(call.sp() + 0x2e8);
            r[9].ud[0] = sx(call.sp() + 0x2ec);
            r[10] = r[9];
            r[11] = r[9];
            if (call.callGuest(8, 0x15c980, 0x152868)) // set2DSprite
                return;
        L152868:
            goto L1528e0;
        L152870:
            r[3].ud[0] = sx(world().mesAbsDrawOff);
            if (r[3].ud[0] == 0)
            {
                r[2].ud[0] = sx(DC_FIELD(ClsMes, alpha, call.ram, r[19].uw[0]));
                r[1].ud[0] = sd(r[2].ud[0]) < 128 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                }
                else
                {
                    r[2].ud[0] = 0x80;
                }
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x2d0) = r[22].uw[0];
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x2d4) = r[16].uw[0];
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x2d8) = r[18].uw[0];
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x2dc) = r[20].uw[0];
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x2c0) = r[23].uw[0];
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x2c4) = r[17].uw[0];
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x2c8) = r[18].uw[0];
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x2cc) = r[20].uw[0];
                r[11].ud[0] = r[2].ud[0] & 0xff;
                r[4].ud[0] = 0;
                r[5] = r[21];
                r[6].ud[0] = sx(call.sp() + 0x2c0);
                r[7].ud[0] = sx(call.sp() + 0x2d0);
                r[8] = {};
                r[9] = {};
                r[10] = {};
                if (call.callGuest(8, 0x15c630, 0x1528e0)) // set2DSprite
                    return;
            }
        }
    L1528e0:
        f[23] = DC_MEMBER(FloatSaves, f23, call.ram, call.sp() + 0x1c);
        f[22] = DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x18);
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x14);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp() + 0x10);
    out:
        call.close(0x2f0, saves);
    }
    DC_RESUMES(0x152030, 0x1520e4, 0x152114, 0x152138, 0x15215c, 0x152198, 0x1521c4, 0x152204, 0x152210, 0x152238,
               0x152244, 0x152264, 0x152280, 0x1522c0, 0x1522dc, 0x152338, 0x15236c, 0x152378, 0x152394, 0x1523a0,
               0x1523b4, 0x1523c4, 0x152450, 0x15245c, 0x152478, 0x152484, 0x152498, 0x1524a8, 0x152588, 0x1525e4,
               0x152644, 0x152698, 0x1526ec, 0x152744, 0x1527a0, 0x152800, 0x152868, 0x1528e0);

    // ClsMes::MakeFukidashi(sceVif1Packet *): it calls MGGetFBuffTex, sceVif1PkCnt, sceVif1PkOpenDirectCode,
    // sceVif1PkOpenGifTag, sceVif1PkAddGsAD, CTextureManager::GetTexture, sceVif1PkCloseGifTag,
    // sceVif1PkCloseDirectCode and others.
    DC_FUNCTION(0x151ad0, "MakeFukidashi__6ClsMesFP13sceVif1Packet", int, ClsMes_MakeFukidashi, (Pointer<ClsMes> self, int a1))
    {
        Frame<0xb0> frame;
        MGGetFBuffTex(frame + 0x90);
        sceVif1PkCnt(a1, 0);
        sceVif1PkOpenDirectCode(a1, 0);
        sceVif1PkOpenGifTag(a1, *Pointer<Quad>(0x1c752c0));
        sceVif1PkAddGsAD(a1, 63, 0);
        Pointer<CTexture> texture2(CTextureManager_GetTexture2(0x1c75870, 0x299a78, -1));
        *Pointer<uint64_t>(frame + 0x98) = texture2->tex0;
        sceVif1PkAddGsAD(a1, 76, (uint64_t(uint32_t((uint64_t(*Pointer<uint16_t>(frame + 0x9a)) << 54) >> 58)) << 24) | (uint64_t(uint32_t(*Pointer<uint16_t>(frame + 0x98) & 16383) >> 5) | (uint64_t(uint32_t(int((*Pointer<uint64_t>(frame + 0x98) << 44) >> 58))) << 16)));
        sceVif1PkCloseGifTag(a1);
        sceVif1PkCloseDirectCode(a1);
        sceVif1PkTerminate(a1);
        Pointer<GsZbufReg> gsZbufReg(frame + 0xa0);
        gsZbufReg->value = *Pointer<uint64_t>(0x2a23e0);
        *Pointer<uint64_t>(frame + 0xa8) = *Pointer<uint64_t>(0x2a23d8);
        int n = frame + 0xa4;
        *Pointer<uint8_t>(n) = (*Pointer<uint8_t>(n) & -2) | 1;
        MGSetGsZBUF(gsZbufReg);
        Pointer<GsTestFields>(frame + 0xa8)->alphaTest &= -2;
        int n2 = frame + 0xa9;
        Member(GsTestFields, alphaFail, uint32_t(n2)) &= -65;
        int n3 = frame + 0xaa;
        Member(GsTestFields, depthTest, uint32_t(n3)) = (Member(GsTestFields, depthTest, uint32_t(n3)) & -2) | 1;
        Member(GsTestFields, depthTest, uint32_t(n3)) = (Member(GsTestFields, depthTest, uint32_t(n3)) & -7) | 2;
        MGSetGsTEST(frame + 0xa8);
        Pointer<IntRect>(frame + 0x60)->x = 0;
        Member(IntRect, y, frame + 0x64) = 0;
        Member(IntRect, w, frame + 0x68) = 10240;
        Member(IntRect, h, frame + 0x6c) = 3584;
        MGFillBox(frame + 0x60, 0, 0, 0, 0);
        MGSetGsZBUF(frame + 0xa0);
        MGSetGsTEST(frame + 0xa8);
        sceVif1PkCnt(a1, 0);
        sceVif1PkOpenDirectCode(a1, 0);
        sceVif1PkOpenGifTag(a1, *Pointer<Quad>(0x1c752c0));
        ClsMes_MakeFukidashi_sub(self, a1, 1);
        ClsMes_MakeFukidashi_sub(self, a1, 0);
        sceVif1PkAddGsAD(a1, 63, 0);
        sceVif1PkCloseGifTag(a1);
        sceVif1PkCloseDirectCode(a1);
        sceVif1PkTerminate(a1);
        *Pointer<uint8_t>(n) = (*Pointer<uint8_t>(n) & -2) | 1;
        MGSetGsZBUF(frame + 0xa0);
        Pointer<GsTestFields>(frame + 0xa8)->alphaTest &= -2;
        Member(GsTestFields, alphaFail, uint32_t(n2)) = (Member(GsTestFields, alphaFail, uint32_t(n2)) & -65) | 64;
        Member(GsTestFields, depthTest, uint32_t(n3)) = (Member(GsTestFields, depthTest, uint32_t(n3)) & -2) | 1;
        Member(GsTestFields, depthTest, uint32_t(n3)) = (Member(GsTestFields, depthTest, uint32_t(n3)) & -7) | 2;
        Member(GsTestFields, alphaFail, uint32_t(n2)) = (Member(GsTestFields, alphaFail, uint32_t(n2)) & -129) | 128;
        MGSetGsTEST(frame + 0xa8);
        int texture22 = CTextureManager_GetTexture2(0x1c75870, 0x299a88, -1);
        int alpha;
        for (int i = 0; turn(i < 4); i++)
        {
            for (int i2 = 0; turn(i2 < 5); i2++)
            {
                alpha = self->alpha;
                if (alpha >= 128)
                    alpha = 128;
                Pointer<IntRect>(frame + 0x80)->x = 0;
                Member(IntRect, y, frame + 0x84) = 0;
                Member(IntRect, w, frame + 0x88) = 128;
                Member(IntRect, h, frame + 0x8c) = 128;
                Pointer<IntRect>(frame + 0x70)->x = i2 << 7;
                Member(IntRect, y, frame + 0x74) = i << 7;
                Member(IntRect, w, frame + 0x78) = 128;
                Member(IntRect, h, frame + 0x7c) = 128;
                Myset2DSprite(*Pointer<uint32_t>(0x2a23c4), texture22, frame + 0x70, frame + 0x80, 128, 128, 128, alpha & 255);
            }
        }
        sceVif1PkCnt(a1, 0);
        sceVif1PkOpenDirectCode(a1, 0);
        sceVif1PkOpenGifTag(a1, *Pointer<Quad>(0x1c752c0));
        sceVif1PkAddGsAD(a1, 63, 0);
        sceVif1PkAddGsAD(a1, 76, (((uint64_t(*Pointer<uint16_t>(frame + 0x92)) << 54) >> 58) << 24) | (uint64_t((*Pointer<uint16_t>(frame + 0x90) & 16383) >> 5) | (((*Pointer<uint64_t>(frame + 0x90) << 44) >> 58) << 16)));
        sceVif1PkAddGsAD(a1, 71, *Pointer<uint64_t>(0x2a23d8));
        sceVif1PkAddGsAD(a1, 78, *Pointer<uint64_t>(0x2a23e0));
        sceVif1PkAddGsAD(a1, 66, *Pointer<uint64_t>(0x2a23e8));
        sceVif1PkCloseGifTag(a1);
        return sceVif1PkCloseDirectCode(a1);
    }
    DC_REPLACED(0x151ad0);
}
