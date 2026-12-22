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
#include "dc/decomp/globals.h"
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
 // 24-byte LOADTEXTURE_INFO2 templates
    }

    // void BattleMenuInit(int *params, int mode). s0 the data file's size.
    DC_FUNCTION(0x1f5cf0, "BattleMenuInit__FPii", void, BattleMenuInit, (int params, int mode2))
    {
        Frame<0x60> frame;
        Pointer<TextureFileEntry> textureFileEntry(frame + 0x20);
        Pointer<IntVector> intVector(frame + 0x40);
        Pointer<uint32_t> values(frame + 0x4c);
        World &w = world();
        w.menuMode = mode2;
        w.battleMenuReadBlock = *Pointer<uint32_t>(params);
        w.menuWeaponModel = *Pointer<uint32_t>(params + 4);
        w.itemMenuTexBlock = *Pointer<uint32_t>(params + 8);
        w.mainMenuTexBlock3 = *Pointer<uint32_t>(params + 12);
        w.menuTexture = *Pointer<uint32_t>(params + 12);
        w.menuTexBlock = *Pointer<uint32_t>(params + 16);
        w.menuLanguage = GetMenuLangFlag();
        CGamePad_SetAutoRepeat(GamePad, 61440, 30, 5);
        CGamePad_MenuModeOn(GamePad, 120);
        if (!w.menuMode)
        {
            copyBytes(textureFileEntry, 0x292f20, 24);
            int battleMenuReadBlock = w.battleMenuReadBlock;
            textureFileEntry->slot = battleMenuReadBlock;
            copyBytes(intVector, 0x292f40, 24);
            *intVector = {battleMenuReadBlock, w.menuWeaponModel, w.itemMenuTexBlock};
            values[0] = w.mainMenuTexBlock3;
            values[1] = w.menuTexBlock;
            MenuTextureDelete(intVector);
            CTextureManager_CleanUpBuffer(TexManager);
            CTextureManager_CleanUpTextureList(TexManager);
            CTextureManager_LoadTextureBlockEX(TexManager, -1, textureFileEntry);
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
        MenuClsMes_InitMes(g_MenuMes);
        menuMes().workArea = w.menuModelBuffer;
        printf(0x29d608 /* "msg work area\n" */);
        w.menuModelBuffer += 272;
        w.menuModelBuffer = MenuCalcBufAlignment(w.menuModelBuffer);
        w.stayTexture = CTextureManager_GetTexture2(TexManager, 0x29d618 /* "stayframe" */, -1);
        w.weaponIconTexture = nullptr;
        w.itemIconTexture = 0;
        w.mainMenuClearedB = 0;
        w.mainMenuClearedA = 0;
        int saveData = w.saveDataPtr.address;
        w.menuSaveData = saveData;
        int menuMode = w.menuMode;
        if (menuMode == 1)
        {
            w.mapEscape = -1;
            w.menuUserStatus = Pointer<CDngStatusData>(CSaveData_GetDngStatus(saveData));
            SetEscapeDngFlag(0);
        }
        else if (!menuMode)
        {
            w.mapEscape = 0;
            w.menuUserStatus = w.dunStatus;
            SetEscapeDngFlag(EscapeDungeonMode());
        }
        SetInteriorOutFlag(0);
        int menuUserStatus = w.menuUserStatus.address;
        w.menuWeapon = Pointer<WeaponHave>(menuUserStatus + 17676);
        w.menuItems = Pointer<ItemPack>(menuUserStatus + 17248);
        w.menuCharaRing.count = 6;
        w.menuSixthTurn = 6.2831855f / Float(w.menuCharaRing.count);
        CMenuItemStep_CheckItemVolume(ItemVolumeStep);
        w.cursorVibeCnt = 0;
        w.battleHelpAlpha = 0;
        GetMainMenuRightHelpWinLangOffset(HelpWinHead, HelpWinHead + 1, BtlHelpWinW, BtlHelpWinH);
        w.battleHelpOn = 1;
        w.battleMenuCommand = 1;
        w.battleMenuCursor = 0;
        for (int i = 0; turn(i < 8); i++)
        {
            NorMenuIcon->places[i].x = -150.0f;
            NorMenuIcon->places[i].y = Float(i * 40 + 48);
        }
        if (CheckItemThrow(0, 0))
        {
            w.battleMenuFlag = 25;
            w.menuScreenFade = -1;
            int i = 1;
            w.menuUserStatus->stockFull = 1;
            while (turn(i < 8))
            {
                NorMenuIcon->places[i].x = -230.0f;
                i++;
            }
            btlMenuIconPos().places[0].x = 70.0f;
            btlMenuIconPos().places[0].y = 28.0f;
        }
        else
        {
            w.battleMenuFlag = -1;
            w.menuScreenFade = -1;
        }
        w.menuCharaRing.state = 1;
        CWeaponLevelUp_Initialize(g_MenuWepLevelUp);
        w.battleEffectCount = 0.0f;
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
        Pointer<uint32_t> values(frame + 0x20);
        Pointer<int> values2(frame + 0x58);
        World &w = world();
        copyBlock(values, 0x292eb0, 48, 16);
        int battleMenuReadBlock = w.battleMenuReadBlock;
        values[1] = battleMenuReadBlock;
        values[4] = battleMenuReadBlock;
        values[7] = battleMenuReadBlock;
        Pointer<ReadBGRequest> readBGFile(GetReadBGFile(0));
        values[6] = GetPackFile2(readBGFile->data, 0x29d598 /* "btlmenu.img" */, 0);
        copyBytes(values2, 0x2a2048, 8);
        values2[0] = w.battleMenuReadBlock;
        MenuTextureDelete(values2);
        CTextureManager_CleanUpTextureList(TexManager);
        CTextureManager_LoadTextureBlockEX(TexManager, -1, values);
        BtlMenuTexBlockEnter();
        w.atoraMesFile = GetPackFile2(readBGFile->data, 0x29d5a8 /* "atrames.bin" */, 0);
        int packFile2 = GetPackFile2(readBGFile->data, 0x29d5b8 /* "allmenu.mes" */, 0);
        InitMenuMesSet(0, packFile2);
        commonMenuMes2().fitToText = 0;
        w.battleMenuReadEnd = 1;
        MenuClsMes_SetBuffInfo(g_MenuMes, packFile2);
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
        Pointer<IntVector> intVector(frame + 0x10);
        Pointer<uint32_t> values(frame + 0x1c);
        Pointer<TextureFileEntry> textureFileEntry(frame + 0x30);
        World &w = world();
        int i = 0;
        int i2 = int(AddressOf(w.menuItems, items[0]).address);
        int i3 = 0;
        Pointer<ItemPack> menuItems;
        for (;;)
        {
            menuItems = w.menuItems;
            if (i3 >= menuItems->size)
                break;
            loopTurned();
            if (*Pointer<int16_t>(i2) >= 132)
                i++;
            else
                *Pointer<uint16_t>(i2) = 65535;
            i3++;
            i2 += 2;
        }
        int i4 = int(AddressOf(menuItems, slotItems[0]).address);
        int i5 = 0;
        while (turn(i5 < 3))
        {
            if (*Pointer<int16_t>(i4) >= 132)
                i += w.menuItems->slotCounts[i5];
            else
            {
                *Pointer<uint16_t>(i4) = 65535;
                w.menuItems->slotCounts[i5] = 0;
            }
            i5++;
            i4 += 2;
        }
        w.menuItems->byte01 = i;
        copyBytes(intVector, 0x292ee0, 24);
        *intVector = {w.battleMenuReadBlock, w.menuWeaponModel, w.itemMenuTexBlock};
        values[0] = w.mainMenuTexBlock3;
        values[1] = w.menuTexBlock;
        MenuTextureDelete(intVector);
        CTextureManager_CleanUpBuffer(TexManager);
        CTextureManager_CleanUpTextureList(TexManager);
        CMenuItemStep_Initialize(ItemVolumeStep);
        CWeaponLevelUp_CheckSnd(g_MenuWepLevelUp);
        if (!w.menuMode)
        {
            copyBytes(textureFileEntry, 0x292f00, 24);
            textureFileEntry->slot = w.battleMenuReadBlock;
            CTextureManager_LoadTextureBlock2(TexManager, -1, textureFileEntry);
        }
        SndSetBgmVol(w.menuBgmVolume);
        InitReadBG();
        CGamePad_AutoRepeatOff(GamePad);
        CGamePad_MenuModeOff(GamePad);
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
        Pointer<uint32_t> values(frame + 0x30);
        Pointer<int> values2(frame + 0x78);
        Pointer<IntVector> intVector(frame + 0x80);
        World &w = world();
        if (w.mainMenuLevelUpShown)
        {
            if (CGamePad_Down(GamePad, 96))
                w.mainMenuLevelUpShown = 0;
            return 1;
        }
        int battleMenuCursor = w.battleMenuCursor;
        int menuModeMax = GetMenuModeMax();
        if (CGamePad_Down(GamePad, 36864))
        {
            w.battleMenuCursor--;
            if (int(w.battleMenuCursor) < 0)
                w.battleMenuCursor = menuModeMax - 1;
        }
        if (CGamePad_Down(GamePad, 24576))
        {
            w.battleMenuCursor++;
            if (menuModeMax - 1 < int(w.battleMenuCursor))
                w.battleMenuCursor = 0;
        }
        if (battleMenuCursor != w.battleMenuCursor)
            ComMenuSePlay(0);
        if (CGamePad_Down(GamePad, 64))
        {
            copyBlock(values, 0x292f60, 64, 16);
            int menuMode = w.menuMode;
            w.battleMenuCommand = *Pointer<uint32_t>((w.battleMenuCursor << 2) + (menuMode * 32 + (frame + 0)) + 48);
            commonMenuMes1().fitToText = 0;
            Pointer<CDngStatusData> menuUserStatus = w.menuUserStatus;
            int chara2 = menuUserStatus->chara;
            int menuModelBuffer = w.menuModelBuffer;
            int battleMenuCommand = w.battleMenuCommand;
            if (uint32_t(battleMenuCommand) < 9)
            {
                jumpTable();
                switch (battleMenuCommand)
                {
                case 0:
                    goto L1;
                case 1:
                    InitItemMode(0, chara2);
                    goto L1;
                case 2:
                    InitWeaponSelect(0, chara2);
                    goto L1;
                case 3:
                    if (!menuMode)
                    {
                        int limitZone = menuUserStatus->limitZone;
                        if (limitZone < 6 && limitZone >= 0)
                        {
                            ComMenuSePlay(2);
                            break;
                        }
                    }
                    InitMenuChara(menuModelBuffer);
                    goto L1;
                case 4:
                {
                    copyBytes(values2, 0x2a2050, 8);
                    values2[0] = w.battleMenuReadBlock;
                    values2[1] = w.menuWeaponModel;
                    int nowMapTransAtraMap = 0;
                    if (menuMode == 1)
                    {
                        nowMapTransAtraMap = GetNowMapTransAtraMap(w.mapNo);
                        if (nowMapTransAtraMap < 0 || nowMapTransAtraMap >= 6)
                            nowMapTransAtraMap = 0;
                    }
                    else if (!menuMode)
                    {
                        nowMapTransAtraMap = menuUserStatus->dungeon;
                        if (nowMapTransAtraMap < 0)
                            nowMapTransAtraMap = 0;
                        if (nowMapTransAtraMap >= 6)
                            nowMapTransAtraMap = 0;
                    }
                    InitMenuAtora1(w.menuMode, nowMapTransAtraMap, values2, menuModelBuffer);
                    InitMenuAtoraSelect(nowMapTransAtraMap);
                    goto L1;
                }
                case 5:
                {
                    int nowGetGameFlagForBtlMenu = NowGetGameFlagForBtlMenu(menuMode);
                    if (!nowGetGameFlagForBtlMenu || nowGetGameFlagForBtlMenu == 2 || nowGetGameFlagForBtlMenu == 10 || nowGetGameFlagForBtlMenu == 1 || nowGetGameFlagForBtlMenu != 11)
                    {
                        InitMenuMove(nowGetGameFlagForBtlMenu, w.menuWeaponModel, menuModelBuffer);
                        w.battleHelpOn = 0;
                        goto L1;
                    }
                    ComMenuSePlay(2);
                    break;
                }
                case 6:
                    InitMenuOption(1, w.menuWeaponModel, menuModelBuffer);
                    goto L1;
                case 7:
                    w.battleHelpOn = 0;
                    InitMenuSave(1, w.menuWeaponModel, menuModelBuffer);
                    goto L1;
                default:
                {
                    w.battleHelpOn = 0;
                    Float f2 = asFloat(*Pointer<uint32_t>(0x292fa8));
                    *intVector.as<uint64_t>() = *Pointer<uint64_t>(0x292fa0);
                    intVector->z = f2.bits;
                    *intVector = {w.menuWeaponModel, w.itemMenuTexBlock, w.mainMenuTexBlock3};
                    BattleManualInit(intVector, menuModelBuffer);
                    goto L1;
                }
                }
                return 1;
            }
        L1:
            w.battleMenuFlag = w.battleMenuCommand + 8;
            w.menuScreenFade = 1;
            w.battleEffectCount = 0.0f;
            ComMenuSePlay(1);
        }
        else if (CGamePad_Down(GamePad, 32))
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
        Pointer<int> values(frame + 0xb0);
        World &w = world();
        int menuScreenFade = w.menuScreenFade;
        if (!menuScreenFade || w.battleMenuFlag == -1)
            fptosi(10.0f * w.battleEffectCount);
        int fptosi2;
        if (menuScreenFade != 1 && w.battleMenuFlag != 28)
            fptosi2 = 128;
        else
        {
            fptosi2 = fptosi(128.0f - 10.0f * w.battleEffectCount);
            if (fptosi2 < 0)
                fptosi2 = 0;
        }
        NowGetGameFlagForBtlMenu(w.menuMode);
        int menuModeMax = GetMenuModeMax();
        BtlMenuMekeIconInfo(values, w.menuMode);
        for (int i = 0; turn(i < menuModeMax); i++)
        {
            int n = fptosi2;
            int n2 = 128;
            if (w.mainMenuLevelUpShown)
                n2 = 64;
            int battleMenuFlag = w.battleMenuFlag;
            if (battleMenuFlag > 0 && battleMenuFlag < 9)
                n = 0;
            int n3 = 0;
            Float x4 = NorMenuIcon->places[i].x;
            int fptosi3 = fptosi(x4);
            Float y4 = NorMenuIcon->places[i].y;
            int fptosi4 = fptosi(1.0f + (2.0f + y4));
            if (i == w.battleMenuCursor)
            {
                n3 = 1;
                fptosi3 = fptosi(x4 - 10.0f);
                fptosi4 = fptosi(1.0f + (y4 - 2.0f));
                n = 128;
            }
            int n4 = values[i];
            if (n4 >= 0)
                DrawMainMenuIcon(fptosi3, fptosi4, n4, n3, n2, n);
        }
    }

    // void BtlMenuTexBlockEnter(): the battle menu's textures by name from the menu's block (or any): "charaface",
    // "btstatus2", "wepicon" (any), "itemicon", "perbrd", "wepstatus", "vilname" and "viltag" (any); all left
    // guest RAM (world.h: charaFaceTexture, btStatus2Texture, weaponIconTexture, itemIconTexture, perBrdTexture,
    // wepStatusTexture, atoraVilName, atoraVilTag).
    DC_FUNCTION(0x1f58a0, "BtlMenuTexBlockEnter__Fv", void, BtlMenuTexBlockEnter, ())
    {
        World &w = world();
        static constexpr uint32_t kNamedAny[] = {0, 0, 1, 0, 0, 0, 1, 1};
        static constexpr int kNamedGp[] = {0, 0, 0, 0, 0, 0, 0, 0};
        static constexpr int kNamedName[] = {0x29d4f8, 0x29d508, 0x29d518, 0x29d520, 0x29d530, 0x29d538, 0x29d548,
            0x29d550};
        // itemIconTexture, perBrdTexture, wepStatusTexture, atoraVilName, atoraVilTag).
        int i = -1;
        for (;;)
        {
            i++;
            if (i >= 8)
                return;
            int texture2 = CTextureManager_GetTexture2(TexManager, kNamedName[i], kNamedAny[i] ? -1 : int(w.battleMenuReadBlock));
            int n = i;
            if (kNamedGp[n])
                *Pointer<uint32_t>(uint32_t(int16_t(kNamedGp[n])) + 0x2a97f0) = texture2;
            else if (!n)
                w.charaFaceTexture = texture2;
            else if (n == 1)
                w.btStatus2Texture = texture2;
            else if (n == 2)
                w.weaponIconTexture = Pointer<CTexture>(texture2);
            else if (n == 3)
                w.itemIconTexture = texture2;
            else if (n == 4)
                w.perBrdTexture = Pointer<CTexture>(texture2);
            else if (n == 5)
                w.wepStatusTexture = texture2;
            else if (n == 6)
                w.atoraVilName = texture2;
            else
                w.atoraVilTag = texture2;
        }
    }

    // void ForBackMenu(): back to the icon bar from a screen: the fade 0, the back-out flag -1, the help on, two
    // message windows and ten lines cleared (-1), the alpha 128; the command from the screen's (gp - 0x77E0 - 16)
    // and the cursor's place by its icon (GetMenuIconPos, -40 / +20) at 0x1D90460.
    DC_FUNCTION(0x1f7200, "ForBackMenu__Fv", void, ForBackMenu, ())
    {
        Frame<0x20> frame;
        Pointer<int> values(frame + 0x18);
        World &w = world();
        w.battleEffectCount = 0.0f;
        w.menuScreenFade = -1;
        w.battleHelpOn = 1;
        commonMenuMes1().mesId = -1;
        commonMenuMes1().anchorMode = -1;
        commonMenuMes1().alpha = 128;
        for (int i = 0; turn(i < 10); i++)
        {
            CommonMenuMes1->textVars[i] = -1;
            CommonMenuMes1->numbers[i] = -1;
        }
        w.battleMenuCommand = w.battleMenuFlag - 16;
        GetMenuIconPos(w.battleMenuCursor, values);
        w.sysCur.x = Float(values[0] - 40);
        w.sysCur.y = Float(values[1] + 20);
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
            w.menuUserStatus->chara = 0;
        InitItemMode(0, w.menuUserStatus->chara);
        w.battleMenuFlag = w.battleMenuCommand + 8;
        w.menuScreenFade = 1;
        w.battleEffectCount = 0.0f;
    }

    // void BattleMenuAppear(): the icon bar coming in: each icon (GetMenuModeMax of them, at 0x1D90420) a quarter of
    // the way to its place (GetMenuIconPos) across, by gp - 0x7D44 down, snapping within gp - 0x7D40; the fade on to
    // 19 at most. Once six are in and the read is done: the textures (0x1F59C0), the menu's step 1, the fade 0, the
    // back-out flag -1, no screen, the command 1, the cursor 0 and its place (64, 54).
    DC_FUNCTION(0x1f68c0, "BattleMenuAppear__Fv", void, BattleMenuAppear, ())
    {
        Frame<0x40> frame;
        Pointer<int> values(frame + 0x38);
        World &w = world();
        int i = 0;
        for (int i2 = 0; turn(i2 < GetMenuModeMax()); i2++)
        {
            GetMenuIconPos(i2, values);
            Float x4 = NorMenuIcon->places[i2].x;
            Float f2 = Float(values[0]);
            Float f3 = f2 - x4;
            NorMenuIcon->places[i2].x = x4 + f3 / 4.0f;
            Float y4 = NorMenuIcon->places[i2].y;
            NorMenuIcon->places[i2].y = y4 + (Float(values[1]) - y4) / 4.2f;
            if (f3 < 3.4f)
            {
                NorMenuIcon->places[i2].x = f2;
                i++;
            }
        }
        Float f2 = w.battleEffectCount + 1.0f;
        w.battleEffectCount = f2;
        if (f2 >= 19.0f)
            w.battleEffectCount = 19.0f;
        int readBGSync = ReadBGSync();
        if (i < 6)
            return;
        if (readBGSync)
            return;
        BattleMenuTexEnter();
        w.battleMenuReadEnd = 1;
        w.battleEffectCount = 0.0f;
        w.menuScreenFade = -1;
        w.battleMenuFlag = 0;
        w.battleMenuCommand = 1;
        w.battleMenuCursor = 0;
        w.sysCur.x = 64.0f;
        w.sysCur.y = 54.0f;
    }

    // int BattleMenuAtoraKey(): the Atla screen's keys: coming in (the back-out flag 1, ToFromSelect(0)) or going
    // back (0, ToFromSelect(1): the command 4, ForBackMenu from screen 0x14), else MenuAtoraSelectKey (100: back
    // out); the fade's step; 1.
    DC_FUNCTION(0x207df0, "BattleMenuAtoraKey__Fv", void, BattleMenuAtoraKey, ())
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
                w.battleEffectCount = 0.0f;
            }
        }
        else if (ToFromSelect(0))
        {
            w.menuScreenFade = -1;
            w.battleEffectCount = 0.0f;
        }
        if (w.menuScreenFade == -1)
        {
            w.battleEffectCount = 0.0f;
            return;
        }
        w.battleEffectCount += 1.0f;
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
                w.battleEffectCount = 0.0f;
            }
        }
        if (w.menuScreenFade == -1)
            w.battleEffectCount = 0.0f;
        else
            w.battleEffectCount += 1.0f;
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
                w.battleEffectCount = 0.0f;
            }
        }
        if (w.menuScreenFade == -1)
            w.battleEffectCount = 0.0f;
        else
            w.battleEffectCount += 1.0f;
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
    DC_FUNCTION(0x20b090, "BattleManualKey__Fv", void, BattleManualKey, ())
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
                w.battleEffectCount = 0.0f;
            }
        }
        if (w.menuScreenFade == -1)
            w.battleEffectCount = 0.0f;
        else
            w.battleEffectCount += 1.0f;
        MenuManualKey();
        if (GetNowManualMenuMode() != 1)
            return;
        w.menuScreenFade = 0;
        if (!toFromSelect)
            return;
        w.battleMenuCommand = 8;
        w.battleMenuFlag = 23;
        ForBackMenu();
        w.battleMenuFlag = 0;
    }

    // void DrawBattleMain(): the icon bar's frame: the cursor's place a quarter of the way to its icon's (-44 across),
    // the icons' info for the mode, the chosen command's message (its icon's message, or for Atla's (4) by the game's
    // flag: 0x13, 0x11, 0x12, 0x1D, or the first's from the table at gp - 0x77C8 by 0x1F3FB0); from the dungeon
    // the limit's message in its window (its place by the language); the cursor's frame (DrawMenuWaku) at its icon
    // and the cursor (DrawMenuObjectVibe).
    DC_FUNCTION(0x1f4560, "DrawBattleMain__Fv", void, DrawBattleMain, ())
    {
        Frame<0x60> frame;
        Pointer<uint8_t> bytes(frame + 0x0);
        Pointer<int> values(frame + 0x30);
        Pointer<int> values2(frame + 0x50);
        World &w = world();
        GetMenuIconPos(w.battleMenuCursor, values2);
        Float x4 = w.sysCur.x;
        w.sysCur.x = x4 + (Float(values2[0] - 44) - x4) / 4.0f;
        Float y4 = w.sysCur.y;
        w.sysCur.y = y4 + (Float(values2[1]) - y4) / 4.0f;
        GetMenuModeMax();
        BtlMenuMekeIconInfo(values, w.menuMode);
        Pointer<MenuIconInfo> menuIconInfo(GetMenuIconInfo(values[w.battleMenuCursor]));
        int n = *Pointer<int16_t>(int(AddressOf(menuIconInfo, gap024[0]).address));
        if (w.battleMenuCursor == 4)
        {
            int nowGetGameFlagForBtlMenu = NowGetGameFlagForBtlMenu(w.menuMode);
            if (nowGetGameFlagForBtlMenu == 2)
                n = 19;
            else if (nowGetGameFlagForBtlMenu == 1)
                n = 17;
            else if (nowGetGameFlagForBtlMenu == 10)
                n = 18;
            else if (nowGetGameFlagForBtlMenu == 11)
                n = 29;
            else if (!nowGetGameFlagForBtlMenu)
            {
                int n2 = *Pointer<int16_t>(0x2a202c);
                values2[2] = *Pointer<uint32_t>(0x2a2028);
                *Pointer<uint16_t>(frame + 0x58 + 4) = n2;
                int n3 = (GetEscapeDngFlag() << 1) + bytes.address;
                n = *Pointer<int16_t>(n3 + 88);
            }
        }
        if (commonMenuMes2().mesId != n)
            ClsMes_MakeMesWin(CommonMenuMes2, n);
        if (!w.menuMode)
        {
            int limmitMsg = GetLimmitMsg();
            if (commonMenuMes1().mesId != limmitMsg)
                ClsMes_MakeMesWin(CommonMenuMes1, limmitMsg);
            if (limmitMsg >= 0)
            {
                MenuTextureReload(commonMenuMes1().fontTexture);
                if (w.menuLanguage > 0)
                {
                    commonMenuMes1().x = 68;
                    commonMenuMes1().y = 342;
                }
                else
                {
                    commonMenuMes1().x = 80;
                    commonMenuMes1().y = 330;
                }
                commonMenuMes1().fitToText = 1;
                ClsMes_Step(CommonMenuMes1);
                ClsMes_DrawMesWin(CommonMenuMes1);
            }
        }
        int n2 = w.battleMenuCursor << 3;
        DrawMenuWaku(asFloat(*Pointer<uint32_t>(n2 + NorMenuIcon.address)) - 18.0f, asFloat(*Pointer<uint32_t>(n2 + AddressOf(NorMenuIcon, places[0].y).address)) - 8.0f, menuIconInfo->iconWidth + 74, 34, 0, w.stayTexture, 128);
        int fptosi2 = fptosi(w.sysCur.x);
        DrawMenuObjectVibe(fptosi2, fptosi(w.sysCur.y), 1, 64);
    }

    // int ToFromSelect(int way): the icon bar going out to a screen (0) or back (1): each icon a quarter of the
    // way to its place (going out: off the left edge (-224, or -258 by the language) below the others, the chosen
    // one to its place from the table at 0x292FB0; back: its icon's place), snapping within 2 on each axis; 1 once
    // six are in place, -1 for a bad way.
    DC_FUNCTION(0x1f6f60, "ToFromSelect__Fi", int, ToFromSelect, (int way))
    {
        Frame<0xf0> frame;
        Pointer<uint32_t> values(frame + 0xa0);
        Pointer<int> values2(frame + 0xe8);
        World &w = world();
        if (way < 0 || way >= 2)
            return -1;
        copyBlock(values, 0x292fb0 /* "F" */, 64, 16);
        Float f2 = -224.0f;
        if (w.menuLanguage > 0)
            f2 = -258.0f;
        int n = 0;
        int i = 0;
        for (int i2 = 0; turn(i2 < GetMenuModeMax()); i2++)
        {
            int i3 = 0;
            if (way)
                GetMenuIconPos(i2, values2);
            else if (i2 == w.battleMenuCursor)
            {
                values2[0] = *Pointer<uint32_t>(i2 * 8 + (frame + 0) + 160);
                values2[1] = *Pointer<uint32_t>(i2 * 8 + (frame + 0) + 164);
            }
            else
            {
                values2[0] = fptosi(f2);
                values2[1] = i2 * 40 + 72;
            }
            Float x4 = NorMenuIcon->places[i2].x;
            Float f3 = Float(values2[0]) - x4;
            Float f4 = Float(values2[1]) - NorMenuIcon->places[i2].y;
            NorMenuIcon->places[i2].x = x4 + f3 / 4.0f;
            NorMenuIcon->places[i2].y += f4 / 4.0f;
            if (Float(abs(fptosi(f3))) < 2.0f)
            {
                NorMenuIcon->places[i2].x = Float(values2[0]);
                i3 = 1;
            }
            if (Float(abs(fptosi(f4))) < 2.0f)
            {
                NorMenuIcon->places[i2].y = Float(values2[1]);
                i3++;
            }
            if (i3 >= 2)
                i++;
        }
        if (i >= 6)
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
        Pointer<uint32_t> values(frame + 0x20);
        Pointer<int> values2(frame + 0x50);
        Pointer<int> values3(frame + 0x58);
        World &w = world();
        int state = int8_t(uint8_t(w.menuCharaRing.state));
        if (uint32_t(state) < 7)
        {
            jumpTable();
            switch (state)
            {
            case 0:
            {
                int chara2 = int16_t(uint16_t(w.menuCharaRing.chara));
                if (!CGamePad_On(GamePad, 12288))
                {
                    if (!CGamePad_On(GamePad, 49152))
                    {
                        if (!CGamePad_Down(GamePad, 32))
                        {
                            if (CGamePad_Down(GamePad, 64))
                            {
                                if (w.menuMode)
                                    ComMenuSePlay(2);
                                else
                                {
                                    Pointer<CDngStatusData> menuUserStatus = w.menuUserStatus;
                                    int chara3 = menuUserStatus->chara;
                                    if (chara3 != 5 || btActStatus().floorAttrA != 10)
                                    {
                                        int i = 0;
                                        for (;;)
                                        {
                                            if (i >= int8_t(uint8_t(w.menuCharaRing.count)))
                                                goto L1;
                                            loopTurned();
                                            // The slot on top (place 0): its character joins unless past the party, dead or marked.
                                            if (!SysChara[i].slot)
                                            {
                                                int chara4 = SysChara[i].chara;
                                                if (menuUserStatus->partySize - 1 < chara4)
                                                {
                                                    ComMenuSePlay(2);
                                                    return 1;
                                                }
                                                if (menuUserStatus->hp[chara4] <= 0 || menuUserStatus->statusErrors[chara4] & 2)
                                                    break;
                                                if (chara4 != int8_t(chara3))
                                                {
                                                    menuUserStatus->chara = chara4;
                                                    ComMenuSePlay(1);
                                                    w.menuCharaRing.state = 4;
                                                    w.menuCharaRing.wait = 0;
                                                    return 1;
                                                }
                                            }
                                            i++;
                                        }
                                        ComMenuSePlay(2);
                                        return 1;
                                    }
                                    ClsMes_MakeMesWin(CommonMenuMes1, 417);
                                    ComMenuSePlay(2);
                                }
                            }
                        }
                        else
                        {
                            w.battleMenuFlag = 19;
                            w.menuCharaRing.state = 2;
                            w.menuCharaRing.frame = 0.0f;
                            w.menuScreenFade = 0;
                            w.battleEffectCount = 0.0f;
                            ComMenuSePlay(2);
                        }
                    }
                    else
                    {
                        w.menuTurnStep = -w.menuSixthTurn / 20.0f;
                        w.menuCharaRing.state = 3;
                        w.menuCharaRing.frame = 0.0f;
                        w.menuCharaRing.chara++;
                        if (int16_t(uint16_t(w.menuCharaRing.chara)) >= 6)
                            w.menuCharaRing.chara = 0;
                        ComMenuSePlay(0);
                    }
                }
                else
                {
                    w.menuTurnStep = w.menuSixthTurn / 20.0f;
                    w.menuCharaRing.state = 3;
                    w.menuCharaRing.frame = 0.0f;
                    w.menuCharaRing.chara--;
                    if (int16_t(uint16_t(w.menuCharaRing.chara)) < 0)
                        w.menuCharaRing.chara = 5;
                    ComMenuSePlay(0);
                }
            L1:
                int chara3 = int16_t(uint16_t(w.menuCharaRing.chara));
                if (chara2 != chara3 && chara3 < w.menuUserStatus->partySize && w.battleMenuCharaBuffer && !w.menuMode)
                {
                    BreakReadBG();
                    CharaChangeInitToGL(w.battleMenuCharaBuffer, int16_t(uint16_t(w.menuCharaRing.chara)));
                }
                break;
            }
            case 1:
            {
                if (!w.itemMenuModelBuilt)
                {
                    if (ReadBGSync())
                        return 1;
                    copyBlock(values, 0x292ff0, 36, 16);
                    int itemMenuTexBlock = w.itemMenuTexBlock;
                    values[1] = itemMenuTexBlock;
                    values[4] = itemMenuTexBlock;
                    Pointer<ReadBGRequest> readBGFile(GetReadBGFile(0));
                    values[3] = readBGFile->data;
                    w.battleMenuCharaBuffer = readBGFile->data + ((readBGFile->size >> 4) << 4) + 16;
                    w.battleMenuCharaBuffer = MenuCalcBufAlignment(w.battleMenuCharaBuffer);
                    copyBytes(values2, 0x2a2058, 8);
                    values2[0] = w.itemMenuTexBlock;
                    MenuTextureDelete(values2);
                    CTextureManager_CleanUpTextureList(TexManager);
                    CTextureManager_LoadTextureBlockEX(TexManager, -1, values);
                    BtlMenuTexBlockEnter();
                    w.charaFaceTexture = CTextureManager_GetTexture2(TexManager, 0x29d4f8 /* "charaface" */, w.itemMenuTexBlock);
                    w.btStatus2Texture = CTextureManager_GetTexture2(TexManager, 0x29d508 /* "btstatus2" */, w.itemMenuTexBlock);
                    w.menuNoCharaTexture = CTextureManager_GetTexture2(TexManager, 0x29d788 /* "nonchara" */, w.itemMenuTexBlock);
                    w.battleMenuAlphabetTexture = CTextureManager_GetTexture2(TexManager, 0x29d798 /* "alphabet" */, w.itemMenuTexBlock);
                    w.battleMenuHiraTexture = CTextureManager_GetTexture2(TexManager, 0x29d7a8 /* "hira" */, w.itemMenuTexBlock);
                    w.battleMenuKataTexture = CTextureManager_GetTexture2(TexManager, 0x29d7b0 /* "kata" */, w.itemMenuTexBlock);
                    w.itemMenuModelBuilt = 1;
                }
                int toFromSelect = ToFromSelect(0);
                int itemMenuModelBuilt = w.itemMenuModelBuilt;
                if (itemMenuModelBuilt)
                    w.menuCharaRing.frame += 1.0f;
                if (w.menuCharaRing.frame >= 20.0f)
                    w.menuCharaRing.frame = 20.0f;
                if (w.menuCharaRing.frame >= 20.0f && toFromSelect == 1 && itemMenuModelBuilt)
                {
                    w.menuTurnStep = 0.0f;
                    w.menuCharaRing.state = 0;
                    w.menuCharaRing.frame = 0.0f;
                    w.battleMenuFlag = 3;
                }
                break;
            }
            case 2:
            {
                int toFromSelect = ToFromSelect(1);
                Float f2 = w.menuCharaRing.frame + 1.0f;
                w.menuCharaRing.frame = f2;
                if (f2 > 20.0f && toFromSelect == 1)
                {
                    ForBackMenu();
                    copyBytes(values3, 0x2a2060, 8);
                    values3[0] = w.itemMenuTexBlock;
                    MenuTextureDelete(values3);
                    CTextureManager_CleanUpTextureList(TexManager);
                    BtlMenuTexBlockEnter();
                    w.charaFaceTexture = CTextureManager_GetTexture2(TexManager, 0x29d4f8 /* "charaface" */, w.battleMenuReadBlock);
                    w.btStatus2Texture = CTextureManager_GetTexture2(TexManager, 0x29d508 /* "btstatus2" */, w.battleMenuReadBlock);
                    w.battleMenuFlag = 0;
                }
                break;
            }
            case 3:
            {
                Float f2 = w.menuCharaRing.frame + 1.0f;
                w.menuCharaRing.frame = f2;
                if (f2 >= 21.0f)
                {
                    if (w.menuTurnStep <= 0.0f)
                    {
                        int i = 0;
                        for (;;)
                        {
                            int count2 = int8_t(uint8_t(w.menuCharaRing.count));
                            if (i >= count2)
                                break;
                            loopTurned();
                            SysChara[i].slot--;
                            if (SysChara[i].slot == -1)
                                SysChara[i].slot = count2 - 1;
                            i++;
                        }
                    }
                    else
                    {
                        // Turned one way: each slot's place on by one, round the count.
                        int i = 0;
                        for (;;)
                        {
                            int count2 = int8_t(uint8_t(w.menuCharaRing.count));
                            if (i >= count2)
                                break;
                            loopTurned();
                            SysChara[i].slot++;
                            if (count2 == SysChara[i].slot)
                                SysChara[i].slot = 0;
                            i++;
                        }
                    }
                    // The slot on top (place 0)'s help message: 30 + its character, 39 past the party.
                    for (int i = 0; turn(i < 6); i++)
                    {
                        if (!SysChara[i].slot)
                        {
                            int chara2 = SysChara[i].chara;
                            int n = chara2 + 30;
                            if (w.menuUserStatus->partySize - 1 < chara2)
                                n = 39;
                            if (commonMenuMes2().mesId != n)
                                ClsMes_MakeMesWin(CommonMenuMes2, n);
                        }
                    }
                    w.menuCharaRing.state = 0;
                    w.menuCharaRing.frame = 0.0f;
                    w.menuTurnStep = 0.0f;
                }
                break;
            }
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
                if (CGamePad_Down(GamePad, 96))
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
        Pointer<ScreenRect> screenRect(frame + 0x90);
        Pointer<WeaponHave> weaponHave(frame + 0xa0);
        Pointer<uint32_t> values(frame + 0x1e8);
        Pointer<int> value(frame + 0x1f8);
        Pointer<int> value2(frame + 0x1fc);
        World &w = world();
        int fptosi2 = fptosi(a0 - 144.0f);
        Float f2 = 1.0f + a1;
        int fptosi3 = fptosi(f2 - 24.0f);
        int texture2 = CTextureManager_GetTexture2(TexManager, 0x29d4d8 /* "charastb" */, -1);
        DrawMenu2DSprite(texture2, Rect(fptosi2, fptosi3 - 1, 256, 136), Rect(0, 0, 256, 136), a3);
        copyBytes(screenRect, 0x292e90, 16);
        DrawMenuNumber(w.menuUserStatus->defense[a2], fptosi2 + 94, fptosi3 + 114, texture2, screenRect, 1, a3);
        int fptosi4 = fptosi(a0 - 132.0f);
        DngComStatus(fptosi4, fptosi(10.0f + a1), a2, a3);
        int fptosi5 = fptosi(a0 - 110.0f);
        int fptosi6 = fptosi(f2 - 18.0f);
        copyBytes(values, 0x292ea0, 12);
        values[0] = w.battleMenuAlphabetTexture;
        values[1] = w.battleMenuKataTexture;
        values[2] = w.battleMenuHiraTexture;
        CharaSelectNameDraw2(fptosi5, fptosi6, CSaveData_GetCharaName(w.menuSaveData, a2), values, a3);
        int fptosi7 = fptosi(a0 - 118.0f - 12.0f);
        int fptosi8 = fptosi(70.0f + a1);
        // The equipped weapon: the status + 0x450C + chara x 0xAA8 + its slot (+ 0x4340) x 248.
        int menuUserStatus = w.menuUserStatus.address;
        int weaponSlots = Pointer<CDngStatusData>(a2 + menuUserStatus)->weaponSlots[0];
        if (menuUserStatus + a2 * 2728 + 17676 + weaponSlots * 248)
        {
            int retCTex = RetCTex(Pointer<WeaponHave>(menuUserStatus + a2 * 2728 + 17676 + weaponSlots * 248)->weaponId, value, value2);
            if (retCTex)
            {
                WeaponAllValueSet(menuUserStatus + a2 * 2728 + 17676 + weaponSlots * 248, weaponHave, 0);
                DrawMenu2DSprite(retCTex, Rect(fptosi7 + 2, fptosi8 + 2, 32, 32), Rect(*value, *value2, 32, 32), a3);
                DrawMenuNumber(weaponHave->attack, fptosi7 + 32, fptosi8 + 20, texture2, screenRect, 1, a3);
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
        LoadFileBGMenuData(0x29d748 /* "charatex.img" */, a0);
        ReadBG();
        w.itemMenuModelBuilt = 0;
        w.menuCharaRing.state = 1;
        w.menuCharaRing.frame = 0.0f;
        w.menuCharaSelectX = 118.0f;
        w.battleEffectCount = 0.0f;
        w.menuTurnStep = 0.0f;
        w.sysCur.x = 60.0f;
        w.sysCur.y = 160.0f;
        Pointer<CDngStatusData> menuUserStatus = w.menuUserStatus;
        int chara2 = menuUserStatus->chara;
        w.menuCharaRing.chara = chara2;
        int i = 0;
        for (;;)
        {
            int count2 = w.menuCharaRing.count;
            if (i >= count2)
                break;
            loopTurned();
            SysChara[i].slot = i - chara2;
            SysChara[i].chara = i;
            SysChara[i].x = 0.0f;
            SysChara[i].y = 0.0f;
            int slot = SysChara[i].slot;
            if (slot < 0)
                SysChara[i].slot = count2 + slot;
            i++;
        }
        int n = chara2 + 30;
        if (menuUserStatus->partySize - 1 < chara2)
            n = 39;
        commonMenuMes2().mesId = -1;
        ClsMes_MakeMesWin(CommonMenuMes2, n);
    }

    // void DrawCharaSelect(): the main menu's character select drawn: the characters turning, their names and status.
    DC_FUNCTION(0x1f7e30, "DrawCharaSelect__Fv", void, DrawCharaSelect, ())
    {
        Frame<0x110> frame;
        Pointer<IntRect> intRect(frame + 0xc0);
        Pointer<IntRect> intRect2(frame + 0xd0);
        Pointer<IntRect> intRect3(frame + 0xe0);
        Pointer<IntRect> intRect4(frame + 0xf0);
        Pointer<GsAlphaFields> gsAlphaFields(frame + 0x108);
        World &w = world();
        int charaFaceTexture, n, n2, n3, n4, state;
        Pointer<CDngStatusData> menuUserStatus;
        if (w.itemMenuModelBuilt)
        {
            int fptosi2 = 128;
            int n5 = 128;
            int state2 = w.menuCharaRing.state;
            if (state2 != 5 && state2 != 4)
            {
                if (state2 != 2)
                {
                    if (state2 == 1)
                    {
                        fptosi2 = fptosi(10.0f * w.menuCharaRing.frame);
                        n5 = fptosi2;
                    }
                }
                else
                {
                    fptosi2 = fptosi(128.0f - 12.0f * w.menuCharaRing.frame);
                    n5 = fptosi2;
                }
            }
            else
            {
                int wait2 = w.menuCharaRing.wait;
                fptosi2 = 128 - wait2 * 3;
                n5 = 128 - wait2 * 10;
            }
            if (n5 >= 129)
                n5 = 128;
            if (n5 < 0)
                n5 = 0;
            if (fptosi2 < 0)
                fptosi2 = 0;
            MenuTextureReload(w.itemMenuTexBlock);
            gsAlphaFields.as<GsAlphaReg>()->value = *mgAlpha;
            gsAlphaFields->blend &= -4;
            gsAlphaFields->blend = (gsAlphaFields->blend & -13) | 8;
            gsAlphaFields->blend &= -49;
            gsAlphaFields->blend = (gsAlphaFields->blend & -193) | 64;
            MGSetGsALPHA(gsAlphaFields);
            *intRect2 = {0, 0, 128, 128};
            *intRect = {298, 50, 280, 280};
            int texture2 = CTextureManager_GetTexture2(TexManager, 0x29d7e0 /* "dgring" */, -1);
            int n6 = n5 * 7;
            DrawMenu2DSprite(texture2, intRect, intRect2, (n6 * 20) >> 7);
            MGSetGsALPHA(0);
            int state3 = w.menuCharaRing.state;
            if (state3 != 4 && state3 != 5)
            {
                if (state3 != 3)
                {
                    if (state3 == 1)
                    {
                        for (int i = 0; turn(i < w.menuCharaRing.count); i++)
                        {
                            Float frame2 = w.menuCharaRing.frame;
                            Float f2 = w.menuCharaSelectX / 20.0f * frame2;
                            Float menuSixthTurn = w.menuSixthTurn;
                            Float f3 = 3.1415927f + (menuSixthTurn * (Float(SysChara[i].slot) - 1.0f) + menuSixthTurn / 20.0f * frame2);
                            SysChara[i].x = f2 * cosf(f3);
                            SysChara[i].y = f2 * sinf(f3);
                        }
                    }
                }
                else
                {
                    for (int i = 0; turn(i < w.menuCharaRing.count); i++)
                    {
                        Float menuCharaSelectX = w.menuCharaSelectX;
                        Float f2 = 3.1415927f + (w.menuSixthTurn * Float(SysChara[i].slot) + w.menuTurnStep * w.menuCharaRing.frame);
                        uint64_t cos2 = cos(fptodp(f2));
                        SysChara[i].x = dptofp(dpmul(fptodp(menuCharaSelectX), cos2));
                        uint64_t sin2 = sin(fptodp(f2));
                        SysChara[i].y = dptofp(dpmul(fptodp(menuCharaSelectX), sin2));
                    }
                }
            }
            else
            {
                w.menuCharaSelectX += Float(w.menuCharaRing.wait);
                for (int i = 0; turn(i < w.menuCharaRing.count); i++)
                {
                    Float menuCharaSelectX = w.menuCharaSelectX;
                    Float f2 = 3.1415927f + (w.menuSixthTurn * Float(SysChara[i].slot) + w.menuTurnStep * Float(w.menuCharaRing.wait));
                    uint64_t cos2 = cos(fptodp(f2));
                    SysChara[i].x = dptofp(dpmul(fptodp(menuCharaSelectX), cos2));
                    uint64_t sin2 = sin(fptodp(f2));
                    SysChara[i].y = dptofp(dpmul(fptodp(menuCharaSelectX), sin2));
                }
            }
            int i = 0;
            for (;;)
            {
                int count2 = w.menuCharaRing.count;
                if (i >= count2)
                    break;
                loopTurned();
                Float f2 = 394.0f + SysChara[i].x;
                Float f3 = f2;
                Float f4 = 120.0f + SysChara[i].y;
                Float f5 = 90.0f;
                int n7 = fptosi2;
                int fptosi3 = fptosi2;
                int fptosi4 = 0;
                Float menuTurnStep = w.menuTurnStep;
                if ((menuTurnStep > 0.0f && count2 - 1 == SysChara[i].slot) || (menuTurnStep < 0.0f && SysChara[i].slot == 1))
                {
                    Float frame2 = w.menuCharaRing.frame;
                    Float f6 = 0.6666667f * frame2;
                    f3 = f2 - f6;
                    f5 = 90.0f + f6;
                    fptosi4 = fptosi(128.0f * frame2 / 21.0f);
                    fptosi3 = 128 - fptosi4;
                }
                if (!SysChara[i].slot)
                {
                    Float frame2 = w.menuCharaRing.frame;
                    f3 = f2 + 0.6666667f * (frame2 - 20.0f - 1.0f);
                    Float f6 = 0.6666667f * frame2;
                    f5 = 106.0f - f6;
                    fptosi3 = fptosi(Float(fptosi2) * frame2 / 21.0f);
                    if (0.0f == menuTurnStep)
                    {
                        n7 = 128;
                        fptosi4 = 128;
                    }
                    else if (w.menuCharaRing.state == 3)
                        fptosi4 = fptosi(128.0f - 10.0f * frame2);
                    int state4 = w.menuCharaRing.state;
                    if (state4 == 2 || state4 == 1 || state4 == 4 || state4 == 5)
                    {
                        f5 += f6;
                        f3 -= f6;
                        fptosi3 = 0;
                        n7 = fptosi2;
                        fptosi4 = fptosi2;
                    }
                }
                if (i < w.menuUserStatus->partySize)
                {
                    Float f6 = 23.0f + f2;
                    Float f7 = 86.0f + f4;
                    if (fptosi3 >= 129)
                        fptosi3 = 128;
                    if (fptosi3 < 0)
                        fptosi3 = 0;
                    int fptosi5 = fptosi(f6);
                    DrawOtherCharaStatus(fptosi5, fptosi(f7), i, fptosi3);
                    Float f8 = 394.0f + SysChara[i].x - 29.0f;
                    Float f9 = 120.0f + SysChara[i].y - 3.0f;
                    if (fptosi4 >= 129)
                        fptosi4 = 128;
                    if (fptosi4 < 0)
                        fptosi4 = 0;
                    if (f8 < -300.0f || Float(650) < f8 || f4 < -130.0f || 448.0f < f4)
                        goto L1;
                    MenuTextureReload(w.itemMenuTexBlock);
                    int fptosi6 = fptosi(f5);
                    int fptosi7 = fptosi(f3);
                    DrawSelCharaStatus(f8, f9, i, fptosi4, fptosi6, n7, fptosi7, fptosi(f4));
                }
                MenuTextureReload(w.itemMenuTexBlock);
                charaFaceTexture = w.charaFaceTexture;
                n = 0;
                n2 = 106;
                n3 = i * 106;
                if (i >= 3)
                {
                    n = 106;
                    n3 = (i - 3) * 106;
                }
                n4 = 128;
                menuUserStatus = w.menuUserStatus;
                if (menuUserStatus->hp[i] <= 0 || menuUserStatus->statusErrors[i] & 2)
                    n4 = 80;
                if (i >= menuUserStatus->partySize)
                {
                    charaFaceTexture = w.menuNoCharaTexture;
                    if (!SysChara[i].slot)
                    {
                        charaFaceTexture = CTextureManager_GetTexture2(TexManager, 0x29d7e8 /* "nonchara2" */, -1);
                        n3 = 12;
                        n = 12;
                        n2 = 106;
                    }
                    else
                    {
                        n3 = 19;
                        n = 19;
                        n2 = 90;
                        f5 -= 1.0f;
                    }
                    n4 = 128;
                }
                if (n7 >= 129)
                    n7 = 128;
                if (n7 < 0)
                    n7 = 0;
                state = w.menuCharaRing.state;
                if (state == 5 || state == 4)
                {
                    n7 = 128 - (w.menuCharaRing.wait << 1);
                    if (n7 < 0)
                        n7 = 0;
                }
                if (0.0f < f3 && f3 < 640.0f && 0.0f < f4 && f4 < 448.0f)
                {
                    *intRect4 = {n, n3, n2, n2};
                    *intRect3 = {fptosi(f3), fptosi(f4), fptosi(f5), fptosi(f5)};
                    int n8 = n4 & 255;
                    DrawMenu2DSprite2(charaFaceTexture, intRect3, intRect4, n8, n8, n8, n7);
                }
            L1:
                i++;
            }
            commonMenuMes1().anchorMode = -1;
            commonMenuMes1().fitToText = 0;
            int state4 = w.menuCharaRing.state;
            if (state4 != 5 && state4 != 4 && state4 != 2 && state4 != 1)
            {
                if (state4 != 6)
                {
                    Float cosf2 = cosf(3.1415927f);
                    Float dptofp2 = 394.0f + w.menuCharaSelectX * cosf2 - 184.0f;
                    Float sinf2 = sinf(3.1415927f);
                    Float f2 = 120.0f + w.menuCharaSelectX * sinf2 - 26.0f;
                    int n7 = 258;
                    int n8 = 60;
                    int i2;
                    for (i2 = 0; turn(i2 < 6); i2++)
                    {
                        if (!SysChara[i2].slot)
                            break;
                    }
                    if (SysChara[i2].chara >= w.menuUserStatus->partySize)
                    {
                        n8 = 160;
                        uint64_t cos2 = cos(fptodp(3.1415927f));
                        uint64_t dpmul2 = dpmul(fptodp(w.menuCharaSelectX), cos2);
                        dptofp2 = dptofp(dpsub(dpadd(litodp(394), dpmul2), 0x403e000000000000));
                        n7 = 110;
                    }
                    Float x4 = w.sysCur.x;
                    Float f3 = x4 + (Float(n8) - x4) / 4.0f;
                    w.sysCur.x = f3;
                    int fptosi3 = fptosi(f3);
                    DrawMenuWaku(dptofp2, f2, n7, 130, 1, w.stayTexture, 128);
                    DrawMenuObjectVibe(fptosi3, fptosi(w.sysCur.y), 1, 64);
                }
                else
                {
                    AllFadeForMenu(64);
                    commonMenuMes1().anchorMode = 5;
                    commonMenuMes1().fitToText = 1;
                    ClsMes_Step(CommonMenuMes1);
                    ClsMes_DrawMesWin(CommonMenuMes1);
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
            *Pointer<uint32_t>(a0 + i * 4) = int16_t(BtlDrawTbl[i + w.menuMode * 8]);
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
        CMenuItemStep_LoopStep(ItemVolumeStep, 60);
        CMenuItemStep_CheckItemVolume(ItemVolumeStep);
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
        CWeaponLevelUp_StepSnd(g_MenuWepLevelUp);
        if (w.menuMode)
            return battleMenuSelect;
        SetEscapeDngFlag(EscapeDungeonMode());
        return battleMenuSelect;
    }

    // void BtMenuLoad2(int): the menu's second load step (its weapon model).
    DC_FUNCTION(0x20ea00, "BtMenuLoad2__Fi", void, BtMenuLoad2, (int a0))
    {
        Frame<0x40> frame;
        Pointer<TextureFileEntry> textureFileEntry(frame + 0x10);
        Pointer<TextureFileEntry> textureFileEntry2(frame + 0x1c);
        World &w = world();
        if (a0)
        {
            Pointer<ReadBGRequest> readBGFile(GetReadBGFile(0));
            copyBlock(textureFileEntry, 0x293bf0, 36, 16);
            int menuTexBlock = w.menuTexBlock;
            textureFileEntry->slot = menuTexBlock;
            textureFileEntry2->name = readBGFile->data;
            textureFileEntry2->slot = menuTexBlock;
            CTextureManager_DeleteTextureBlock(TexManager, menuTexBlock);
            CTextureManager_LoadTextureBlockEX(TexManager, -1, textureFileEntry);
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
        Pointer<ClsMes> clsMes = self->clsMes;
        clsMes->cols = 70;
        clsMes->rows = 10;
        clsMes->lineCount = 0;
        clsMes->textWidthPx = 0;
        clsMes->textHeightPx = 0;
        clsMes->fade = 0.0f;
        clsMes->fadeIn = 1;
        clsMes->textSpeed = clsMes->textSpeedNormal;
        clsMes->pageEnd = 0;
        clsMes->shownChars = 0.0f;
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
        for (int i = 0; turn(i < 8); i++)
            clsMes->numbers[i] = 0;
        clsMes->number = 0;
        clsMes->numberSigned = 0;
        clsMes->numberZero = 1;
        clsMes->numberNarrow = 0;
        clsMes->extraW = -1;
        clsMes->extraH = -1;
        clsMes->cursorLine = -1;
        clsMes->cursorY = 0;
        clsMes->cursorOnly = 0;
        for (int i = 0; turn(i < 10); i++)
        {
            clsMes->lines[i].x = -1;
            clsMes->lines[i].y = -1;
        }
        self->clsMes->glyphBuf = self->glyphBuf;
        ClsMes_SetBuff_system(self->clsMes, w.systemMesEntry);
        ClsMes_SetBuff(self->clsMes, a1);
        self->clsMes->fontTexture = 26;
        self->clsMes->anchorMode = -1;
        ClsMes_Preset(self->clsMes, 1);
        self->clsMes->glyphWidthMode = 2;
        self->clsMes->frameStyle = 2;
        self->clsMes->maxRows = 9;
        self->clsMes->fitToText = 0;
        int menuCommonFontW = GetMenuCommonFontW(w.menuLanguage, -1);
        self->clsMes->cellW = menuCommonFontW;
        self->clsMes->numberZero = 0;
        self->clsMes->word2C = 256;
        self->clsMes->word30 = 256;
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
    DC_FUNCTION(0x1f44f0, "GetLimmitMsg__Fv", int, GetLimmitMsg, ())
    {
        int n = world().menuUserStatus->limitZone + 1;
        if (uint32_t(n) >= 13)
            return 0;
        jumpTable();
        switch (n)
        {
        case 0:
            return -1;
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
            return 416;
        case 7:
        case 8:
        case 9:
        case 10:
            return 0;
        case 11:
            return 414;
        default:
            return 415;
        }
    }

    // void DrawOtherCharaStatus(int, int, int, int): the other characters' status drawn.
    DC_FUNCTION(0x1f4870, "DrawOtherCharaStatus__Fiiii", void, DrawOtherCharaStatus, (int a0, int a1, int a2, int a3))
    {
        Frame<0x140> frame;
        Pointer<uint32_t> values(frame + 0xa0);
        Pointer<IntRect> intRect(frame + 0xb0);
        Pointer<IntRect> intRect2(frame + 0xd0);
        Pointer<IntRect> intRect3(frame + 0xf0);
        Pointer<IntRect> intRect4(frame + 0x120);
        int n = a0 - 5;
        int i = a1 + 3;
        if (i >= 221)
            i--;
        Pointer<CDngStatusData> menuUserStatus = world().menuUserStatus;
        Float f2 = Float(menuUserStatus->hp[a2]);
        Float f3 = Float(menuUserStatus->hpMax[a2]);
        if (f3 < 1.0f)
            f3 = 1.0f;
        int weaponSlots = Pointer<CDngStatusData>(a2 + menuUserStatus.address)->weaponSlots[0];
        if (int(AddressOf(menuUserStatus, charaWeapons[a2].weapons[weaponSlots]).address))
        {
            Float whp = menuUserStatus->charaWeapons[a2].weapons[weaponSlots].whp;
            Float f4 = Float(menuUserStatus->charaWeapons[a2].weapons[weaponSlots].maxWhp);
            if (f4 < 1.0f)
                f4 = 1.0f;
            int fptosi2 = fptosi(menuUserStatus->water[a2]);
            int fptosi3 = fptosi(menuUserStatus->waterMax[a2]);
            copyBytes(values, 0x292e50, 16);
            values[0] = f2.bits;
            values[1] = f3.bits;
            values[2] = whp.bits;
            values[3] = f4.bits;
            MGFillBox(Rect((n - 3) << 4, ((i - 2) >> 1) << 4, 928, 48), 20, 20, 20, a3 & 255);
            int fptosi4 = fptosi(52.0f * f2 / f3);
            int n2 = n << 4;
            intRect2->x = n2;
            int n3 = (i >> 1) << 4;
            intRect2->y = n3;
            intRect2->w = 832;
            intRect2->h = 32;
            MGFillBox(intRect2, 79, 79, 79, a3 & 255);
            *intRect = {n2, n3, fptosi4 << 4, 32};
            int n4 = 77;
            int n5 = 231;
            int n6 = 165;
            if (15.6f >= Float(fptosi4))
            {
                n4 = 214;
                n5 = 118;
                n6 = 234;
            }
            MGFillBox(intRect, n4 & 255, n5 & 255, n6 & 255, a3 & 255);
            MGFillBox(Rect((n + 1) << 4, ((i + 4) >> 1) << 4, 928, 48), 20, 20, 20, a3 & 255);
            Float f5 = 52.0f * whp / f4;
            fptosi(f5);
            int n7 = (n + 4) << 4;
            intRect3->x = n7;
            int n8 = ((i + 6) >> 1) << 4;
            intRect3->y = n8;
            intRect3->w = 832;
            intRect3->h = 32;
            MGFillBox(intRect3, 79, 79, 79, a3 & 255);
            MGFillBox(Rect(n7, n8, fptosi(f5) << 4, 32), 255, 177, 73, a3 & 255);
            MGFillBox(Rect((n + 5) << 4, ((i + 10) >> 1) << 4, 928, 64), 20, 20, 20, a3 & 255);
            int n9 = (n + 8) << 4;
            intRect4->x = n9;
            int n10 = ((i + 12) >> 1) << 4;
            intRect4->y = n10;
            intRect4->w = 832;
            intRect4->h = 32;
            MGFillBox(intRect4, 79, 79, 79, a3 & 255);
            MGFillBox(Rect(n9, n10, (fptosi2 * 52 / fptosi3) << 4, 32), 200, 239, 242, a3 & 255);
        }
    }

    // void DngComStatus(int, int, int, int): the character's status drawn in the main menu.
    DC_FUNCTION(0x1f4d00, "DngComStatus__Fiiii", void, DngComStatus, (int a0, int a1, int a2, int a3))
    {
        Frame<0x250> frame;
        Pointer<DngComStatusFrame> dngComStatusFrame(frame + 0x0);
        Pointer<uint8_t> bytes(frame + 0x0);
        Pointer<ArgSpills> argSpills(frame + 0xfc);
        Pointer<uint64_t> value(frame + 0x120);
        Pointer<SpriteRgba> spriteRgba(frame + 0x130);
        Pointer<SpriteRgba> spriteRgba2(frame + 0x134);
        Pointer<SpriteRgba> spriteRgba3(frame + 0x138);
        Pointer<SpriteRgba> spriteRgba4(frame + 0x13c);
        Pointer<uint32_t> values(frame + 0x230);
        World &w = world();
        argSpills->r4 = a0;
        int i = a1;
        int texture2 = CTextureManager_GetTexture2(TexManager, 0x29d4d8 /* "charastb" */, -1);
        int n = argSpills->r4 - 6;
        copyBytes(values, 0x2a2030, 8);
        Pointer<CDngStatusData> menuUserStatus = w.menuUserStatus;
        Float f2 = Float(menuUserStatus->hp[a2]);
        Float f3 = Float(menuUserStatus->hpMax[a2]);
        if (f3 < 1.0f)
            f3 = 32.0f;
        int weaponSlots = Pointer<CDngStatusData>(a2 + menuUserStatus.address)->weaponSlots[0];
        if (!int(AddressOf(menuUserStatus, charaWeapons[a2].weapons[weaponSlots]).address))
            return;
        Float whp = menuUserStatus->charaWeapons[a2].weapons[weaponSlots].whp;
        Float f4 = Float(menuUserStatus->charaWeapons[a2].weapons[weaponSlots].maxWhp);
        if (f4 < 1.0f)
            f4 = 32.0f;
        copyBytes(AddressOf(argSpills, r5), 0x292e60, 16);
        dngComStatusFrame->gauges[0] = f2;
        dngComStatusFrame->gauges[1] = f3;
        dngComStatusFrame->gauges[2] = whp;
        dngComStatusFrame->gauges[3] = f4;
        copyBytes(AddressOf(dngComStatusFrame, gaugeScales[0]), 0x2a2038, 8);
        uint64_t dword10 = dngComStatusInit().dword10;
        copyBytes(AddressOf(argSpills, r9), 0x292e70, 16);
        *value = dword10;
        copyBytes(AddressOf(dngComStatusFrame, colourSteps[0]), 0x2a2040, 8);
        dngComStatusFrame->gaugeY = 80;
        int i2 = i & 1;
        if (i < 0 && i2)
            i2 -= 2;
        if (!i2)
            i--;
        for (int i3 = 0; turn(i3 < 2); i3++)
        {
            dngComStatusFrame->pairOffset = i3 << 3;
            int n2 = dngComStatusFrame->pairOffset + bytes.address + 260;
            int fptosi2 = fptosi(148.0f * asFloat(*Pointer<uint32_t>(n2)) / dngComStatusFrame->gaugeScales[i3]);
            DrawMenu2DSprite(texture2, Rect(n + 16, i + 5, 4, 15), Rect(16, 176, 4, 16), a3);
            DrawMenu2DSprite(texture2, Rect(n + 20, i + 5, fptosi2, 15), Rect(20, 176, 4, 16), a3);
            DrawMenu2DSprite(texture2, Rect(n + 19 + fptosi2, i + 5, 4, 15), Rect(24, 176, 4, 16), a3);
            dngComStatusFrame->gauge = dngComStatusFrame->pairOffset + bytes.address + 256;
            dngComStatusFrame->barWidth = fptosi(Float(fptosi2) * Element(DngComStatusFrame, gauges, dngComStatusFrame->gauge) / asFloat(*Pointer<uint32_t>(n2)));
            if (!i3)
            {
                if (f2 < 0.3f * f3)
                    dngComStatusFrame->colourSteps[i3]++;
                if (f2 < 0.15f * f3)
                    dngComStatusFrame->colourSteps[i3]++;
            }
            memcpy(spriteRgba, GetGradationColorInfo2(dngComStatusFrame->colourSteps[i3]), 16);
            spriteRgba4->alpha = a3;
            spriteRgba3->alpha = a3;
            spriteRgba2->alpha = a3;
            spriteRgba->alpha = a3;
            DrawMenuColorGradation(Rect(n + 20, i + 6, dngComStatusFrame->barWidth, 6), spriteRgba, spriteRgba2, spriteRgba3, spriteRgba4);
            int i4;
            for (i4 = n + 76 + fptosi2; turn(int(argSpills->r4 + 154) < i4); i4--)
            {
            }
            dngComStatusFrame->shown[0] = GetDispVolumeForFloat(Element(DngComStatusFrame, gauges, dngComStatusFrame->gauge));
            dngComStatusFrame->shown[1] = GetDispVolumeForFloat(asFloat(*Pointer<uint32_t>(n2)));
            DrawStatusNumberNowAndMax(AddressOf(dngComStatusFrame, shown[0]), i4, i + 6, 1, a3);
            i += 16;
            dngComStatusFrame->gaugeY += 16;
        }
        int n2 = fptosi(w.menuUserStatus->waterMax[a2]) / 10;
        int i3 = n + 18;
        for (int i4 = 0; turn(i4 < n2 - 1); i4++)
        {
            DrawMenu2DSprite(texture2, Rect(i3, i + 5, 18, 19), Rect(34, 156, 18, 20), a3);
            i3 += 18;
        }
        DrawMenu2DSprite(texture2, Rect(i3, i + 5, 24, 20), Rect(52, 156, 24, 20), a3);
        int n3 = (a3 * 80) >> 7;
        int n4 = fptosi(w.menuUserStatus->water[a2]) / 10;
        for (int i4 = 0; turn(i4 < n4); i4++)
        {
            DrawMenu2DSprite(texture2, Rect(n + 19 + i4 * 18, i, 16, 20), Rect(0, 136, 16, 20), n3);
        }
        int n5 = fptosi(w.menuUserStatus->water[a2]) % 10;
        if (!n5)
            return;
        DrawMenu2DSprite(texture2, Rect(n + 19 + n4 * 18, i, 16, 20), Rect((3 - fptosi(Float(n5) / 2.5f)) << 4, 136, 16, 20), n3);
    }

    // int NowGetGameFlagForBtlMenu(int): a game flag for the menu.
    DC_FUNCTION(0x20bec0, "NowGetGameFlagForBtlMenu__Fi", int, NowGetGameFlagForBtlMenu, (int a0))
    {
        World &w = world();
        if (a0 != 1 && a0 != 5)
            return a0;
        if (w.edInterior == 1)
            return 2;
        if (w.menuUserStatus->gotItemEE)
            return a0;
        if (!CSaveData_QuestDungeon(w.saveDataPtr, 0, 0))
            return 11;
        if (!w.menuUserStatus->gotItemEE)
            return 10;
        return a0;
    }

    // int GetNowActiveCharaStatus(int): the active character's status (menuUserStatus' + 0x42C8).
    DC_FUNCTION(0x20dec0, "GetNowActiveCharaStatus__Fi", int, GetNowActiveCharaStatus, (int a0))
    {
        Pointer<CDngStatusData> menuUserStatus = world().menuUserStatus;
        if (!menuUserStatus)
            return 0;
        return menuUserStatus->statusErrors[a0];
    }

    // void SetNowCharaMotionNo(int): the menu character's motion set.
    DC_FUNCTION(0x20def0, "SetNowCharaMotionNo__Fi", void, SetNowCharaMotionNo, (int a0))
    {
        Frame<0x40> frame;
        Pointer<uint8_t> bytes(frame + 0x0);
        Pointer<uint32_t> values(frame + 0x30);
        World &w = world();
        int nowActiveCharaStatus = GetNowActiveCharaStatus(a0);
        Pointer<CDngStatusData> dngStatusData((a0 << 1) + w.menuUserStatus.address);
        Float f2 = Float(dngStatusData->hpMax[0]);
        Float f3 = Float(dngStatusData->hp[0]);
        int motionNo = menuCharaFrame().motionNo;
        Float speed2 = motionStepSpeeds().speed2;
        copyBytes(values, 0x293a98, 8);
        values[2] = speed2.bits;
        int n = motionNo;
        Float f4 = 0.3f * f2;
        if (f3 >= f4)
            n = 0;
        if (nowActiveCharaStatus & 16 || nowActiveCharaStatus & 2 || f3 < f4)
            n = 1;
        if (n != motionNo)
        {
            menuCharaFrame().motionNo = n;
            menuCharaFrame().motionFlags = 0;
            menuCharaFrame().motionOverride = -1.0f;
            motionNo = n;
        }
        int motionInfo = CCharacter_GetMotionInfo(MenuCharaFrame, motionNo);
        int n2 = (GetNowMotionStepCnt(nowActiveCharaStatus) << 2) + bytes.address;
        *Pointer<uint32_t>(motionInfo + 8) = *Pointer<uint32_t>(n2 + 48);
    }

    // void DrawBtlMenuLRCursor(int, int, int, int): the menu's L / R cursor drawn.
    DC_FUNCTION(0x1f9f10, "DrawBtlMenuLRCursor__Fiiii", void, DrawBtlMenuLRCursor, (int a0, int a1, int a2, int a3))
    {
        Frame<0xa0> frame;
        Pointer<IntRect> intRect(frame + 0x70);
        World &w = world();
        int fptosi2 = fptosi(Float(a1) + 4.0f * sinf(dptofp(dpdiv(dpmul(0x400921fb60000000, dpsub(litodp(w.cursorVibeCnt % 79), 0x4044000000000000)), 0x4044000000000000))));
        *intRect = {98, 20, 26, 24};
        DrawMenu2DSprite(w.perBrdTexture, Rect(a0, fptosi2, intRect->w, intRect->h), intRect, a3);
        intRect->x += intRect->w;
        DrawMenu2DSprite(w.perBrdTexture, Rect(a0 + a2, fptosi2, intRect->w, intRect->h), intRect, a3);
    }

    // void MenuClsMes::Draw1(int, int, int): a menu message drawn.
    DC_FUNCTION(0x20b9e0, "Draw1__10MenuClsMesFiii", void, MenuClsMes_Draw1, (Pointer<MenuClsMes> self, int a1, int a2, int a3))
    {
        Frame<0x170> frame;
        Pointer<IntRect> intRect(frame + 0xb0);
        Pointer<IntRect> intRect2(frame + 0xc0);
        Pointer<IntRect> intRect3(frame + 0xd0);
        Pointer<IntRect> intRect4(frame + 0xe0);
        World &w = world();
        if (!self->clsMes)
            return;
        if (!self->weapon)
            return;
        int mode2 = self->mode;
        if (mode2 != 2 && mode2 != 1)
            return;
        int statusFlags = self->statusFlags;
        if (!statusFlags)
            return;
        if (statusFlags == 1)
            return;
        int statusCount = self->statusCount;
        int i = a2 - statusCount * 10;
        DrawMenu2DSprite(w.perBrdTexture, Rect(a1 + 30, i - 23, 82, 23), Rect(128, 104, 82, 24), self->alpha);
        DrawMenu2DSprite(w.perBrdTexture, Rect(a1 - 36, a2 - 10, 32, 32), Rect(128, 128, 32, 32), self->alpha);
        *intRect = {32, 128, 32, 24};
        *intRect2 = {64, 128, 20, 24};
        *intRect3 = {120, 128, 8, 24};
        *intRect4 = {236, 80, 20, 20};
        uint32_t texture2 = CTextureManager_GetTexture2(TexManager, 0x29d4f8 /* "charaface" */, -1);
        for (int i2 = 1; turn(i2 < 14); i2++)
        {
            if (i2 == 8)
                intRect4->x -= intRect4->w;
            if (self->statusFlags & (1 << (i2 & 31)))
            {
                if (IsWeaponOptionGoodOrBad(i2))
                {
                    intRect3->y = 128;
                    intRect2->y = 128;
                    intRect->y = 128;
                }
                else
                {
                    intRect3->y = 104;
                    intRect2->y = 104;
                    intRect->y = 104;
                }
                int i3 = i2;
                if (i2 >= 8)
                    i3 = i2 - 7;
                if (i2 == 8 && i3 == 1)
                    i3++;
                if (i2 == 9 && i3 == 2)
                    i3--;
                intRect4->y = intRect4->h * (i3 - 1) + 80;
                DrawMenu2DSprite(w.perBrdTexture, Rect(a1, i, intRect->w, intRect->h), intRect, self->alpha);
                DrawMenu2DSprite(w.perBrdTexture, Rect(a1 + intRect->w, i, 100, intRect2->h), intRect2, self->alpha);
                DrawMenu2DSprite(w.perBrdTexture, Rect(a1 + intRect->w + 100, i, intRect3->w, intRect3->h), intRect3, self->alpha);
                DrawMenu2DSprite(texture2, Rect(a1 + 2, i + 2, 20, 21), intRect4, self->alpha);
                i += intRect->h;
            }
        }
        MenuTextureReload(self->clsMes->fontTexture);
        int n = a1 + 11;
        int statusCount2 = self->statusCount;
        int i2 = a2 - statusCount2 * 10;
        int i3 = 0;
        for (;;)
        {
            if (i3 >= self->statusCount)
            {
                self->clsMes->alpha = self->alpha;
                ClsMes_DrawMesWin(self->clsMes);
                return;
            }
            loopTurned();
            Pointer<ClsMes> clsMes = self->clsMes;
            int mesLen_system = ClsMes_GetMesLen_system(clsMes, clsMes->textVars[i3]);
            int n2 = n + 17 - mesLen_system * 5;
            int clsMes2 = self->clsMes.address;
            if (i3 >= 0 && i3 < 10)
            {
                Pointer<MesLinePos>(i3 * 8 + clsMes2 + 5968)->x = n2;
                Member(MesLinePos, y, uint32_t(i3 * 8 + clsMes2 + 5972)) = i2;
            }
            i3++;
            i2 += intRect->h;
        }
    }

    // void InitMenuMesSet(int, short *): the menu's message set up.
    DC_FUNCTION(0x22c140, "InitMenuMesSet__FiPs", void, InitMenuMesSet, (int a0, int a1))
    {
        World &w = world();
        commonMenuMes1().glyphBuf = MesWinTexBuff_01.address;
        commonMenuMes2().glyphBuf = MesWinTexBuff_02.address;
        commonMenuMes3().glyphBuf = MesWinTexBuff_11.address;
        atoraNameMes().glyphBuf = MesWinTexBuff_12.address;
        commonMenuMes1().cols = 70;
        commonMenuMes1().rows = 10;
        commonMenuMes1().lineCount = 0;
        commonMenuMes1().textWidthPx = 0;
        commonMenuMes1().textHeightPx = 0;
        commonMenuMes1().fade = 0.0f;
        commonMenuMes1().fadeIn = 1;
        commonMenuMes1().textSpeed = commonMenuMes1().textSpeedNormal;
        commonMenuMes1().pageEnd = 0;
        commonMenuMes1().shownChars = 0.0f;
        commonMenuMes1().entriesDone = 0;
        commonMenuMes1().pageStart = 0;
        commonMenuMes1().pageLast = 0;
        ClsMes_InitMesWinTbl(CommonMenuMes1);
        commonMenuMes1().clutDefault = commonMenuMes1().clutNow;
        commonMenuMes1().waitFrames = 0;
        commonMenuMes1().pageFrames = 0;
        commonMenuMes1().pageAutoFrames = 0;
        commonMenuMes1().mesId = -1;
        commonMenuMes1().alpha = 128;
        for (int i = 0; turn(i < 10); i++)
            CommonMenuMes1->textVars[i] = -1;
        for (int i = 0; turn(i < 8); i++)
            CommonMenuMes1->numbers[i] = 0;
        commonMenuMes1().number = 0;
        commonMenuMes1().numberSigned = 0;
        commonMenuMes1().numberZero = 1;
        commonMenuMes1().numberNarrow = 0;
        commonMenuMes1().extraW = -1;
        commonMenuMes1().extraH = -1;
        commonMenuMes1().cursorLine = -1;
        commonMenuMes1().cursorY = 0;
        commonMenuMes1().cursorOnly = 0;
        for (int i = 0; turn(i < 10); i++)
        {
            CommonMenuMes1->lines[i].x = -1;
            CommonMenuMes1->lines[i].y = -1;
        }
        commonMenuMes2().cols = 70;
        commonMenuMes2().rows = 10;
        commonMenuMes2().lineCount = 0;
        commonMenuMes2().textWidthPx = 0;
        commonMenuMes2().textHeightPx = 0;
        commonMenuMes2().fade = 0.0f;
        commonMenuMes2().fadeIn = 1;
        commonMenuMes2().textSpeed = commonMenuMes2().textSpeedNormal;
        commonMenuMes2().pageEnd = 0;
        commonMenuMes2().shownChars = 0.0f;
        commonMenuMes2().entriesDone = 0;
        commonMenuMes2().pageStart = 0;
        commonMenuMes2().pageLast = 0;
        ClsMes_InitMesWinTbl(CommonMenuMes2);
        commonMenuMes2().clutDefault = commonMenuMes2().clutNow;
        commonMenuMes2().waitFrames = 0;
        commonMenuMes2().pageFrames = 0;
        commonMenuMes2().pageAutoFrames = 0;
        commonMenuMes2().mesId = -1;
        commonMenuMes2().alpha = 128;
        for (int i = 0; turn(i < 10); i++)
            CommonMenuMes2->textVars[i] = -1;
        for (int i = 0; turn(i < 8); i++)
            CommonMenuMes2->numbers[i] = 0;
        commonMenuMes2().number = 0;
        commonMenuMes2().numberSigned = 0;
        commonMenuMes2().numberZero = 1;
        commonMenuMes2().numberNarrow = 0;
        commonMenuMes2().extraW = -1;
        commonMenuMes2().extraH = -1;
        commonMenuMes2().cursorLine = -1;
        commonMenuMes2().cursorY = 0;
        commonMenuMes2().cursorOnly = 0;
        for (int i = 0; turn(i < 10); i++)
        {
            CommonMenuMes2->lines[i].x = -1;
            CommonMenuMes2->lines[i].y = -1;
        }
        commonMenuMes3().cols = 70;
        commonMenuMes3().rows = 10;
        commonMenuMes3().lineCount = 0;
        commonMenuMes3().textWidthPx = 0;
        commonMenuMes3().textHeightPx = 0;
        commonMenuMes3().fade = 0.0f;
        commonMenuMes3().fadeIn = 1;
        commonMenuMes3().textSpeed = commonMenuMes3().textSpeedNormal;
        commonMenuMes3().pageEnd = 0;
        commonMenuMes3().shownChars = 0.0f;
        commonMenuMes3().entriesDone = 0;
        commonMenuMes3().pageStart = 0;
        commonMenuMes3().pageLast = 0;
        ClsMes_InitMesWinTbl(CommonMenuMes3);
        commonMenuMes3().clutDefault = commonMenuMes3().clutNow;
        commonMenuMes3().waitFrames = 0;
        commonMenuMes3().pageFrames = 0;
        commonMenuMes3().pageAutoFrames = 0;
        commonMenuMes3().mesId = -1;
        commonMenuMes3().alpha = 128;
        for (int i = 0; turn(i < 10); i++)
            CommonMenuMes3->textVars[i] = -1;
        for (int i = 0; turn(i < 8); i++)
            CommonMenuMes3->numbers[i] = 0;
        commonMenuMes3().number = 0;
        commonMenuMes3().numberSigned = 0;
        commonMenuMes3().numberZero = 1;
        commonMenuMes3().numberNarrow = 0;
        commonMenuMes3().extraW = -1;
        commonMenuMes3().extraH = -1;
        commonMenuMes3().cursorLine = -1;
        commonMenuMes3().cursorY = 0;
        commonMenuMes3().cursorOnly = 0;
        for (int i = 0; turn(i < 10); i++)
        {
            CommonMenuMes3->lines[i].x = -1;
            CommonMenuMes3->lines[i].y = -1;
        }
        atoraNameMes().cols = 70;
        atoraNameMes().rows = 10;
        atoraNameMes().lineCount = 0;
        atoraNameMes().textWidthPx = 0;
        atoraNameMes().textHeightPx = 0;
        atoraNameMes().fade = 0.0f;
        atoraNameMes().fadeIn = 1;
        atoraNameMes().textSpeed = atoraNameMes().textSpeedNormal;
        atoraNameMes().pageEnd = 0;
        atoraNameMes().shownChars = 0.0f;
        atoraNameMes().entriesDone = 0;
        atoraNameMes().pageStart = 0;
        atoraNameMes().pageLast = 0;
        ClsMes_InitMesWinTbl(AtoraNameMes);
        atoraNameMes().clutDefault = atoraNameMes().clutNow;
        atoraNameMes().waitFrames = 0;
        atoraNameMes().pageFrames = 0;
        atoraNameMes().pageAutoFrames = 0;
        atoraNameMes().mesId = -1;
        atoraNameMes().alpha = 128;
        for (int i = 0; turn(i < 10); i++)
            AtoraNameMes->textVars[i] = -1;
        for (int i = 0; turn(i < 8); i++)
            AtoraNameMes->numbers[i] = 0;
        atoraNameMes().number = 0;
        atoraNameMes().numberSigned = 0;
        atoraNameMes().numberZero = 1;
        atoraNameMes().numberNarrow = 0;
        atoraNameMes().extraW = -1;
        atoraNameMes().extraH = -1;
        atoraNameMes().cursorLine = -1;
        atoraNameMes().cursorY = 0;
        atoraNameMes().cursorOnly = 0;
        for (int i = 0; turn(i < 10); i++)
        {
            AtoraNameMes->lines[i].x = -1;
            AtoraNameMes->lines[i].y = -1;
        }
        commonMenuMes1().fontTexture = 26;
        commonMenuMes2().fontTexture = 26;
        commonMenuMes3().fontTexture = 26;
        atoraNameMes().fontTexture = 26;
        ClsMes_SetBuff(CommonMenuMes1, a1);
        ClsMes_SetBuff(CommonMenuMes2, a1);
        ClsMes_SetBuff(CommonMenuMes3, a1);
        ClsMes_SetBuff(AtoraNameMes, a1);
        ClsMes_SetBuff_system(CommonMenuMes1, w.systemMesEntry);
        ClsMes_SetBuff_system(CommonMenuMes2, w.systemMesEntry);
        ClsMes_SetBuff_system(CommonMenuMes3, w.systemMesEntry);
        ClsMes_SetBuff_system(AtoraNameMes, w.systemMesEntry);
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
            ClsMes_Preset(CommonMenuMes1, 1);
            ClsMes_Preset(CommonMenuMes2, 1);
            ClsMes_Preset(CommonMenuMes3, 4);
            ClsMes_Preset(AtoraNameMes, 4);
            commonMenuMes1().numberZero = 0;
            commonMenuMes2().numberZero = 0;
            commonMenuMes3().numberZero = 0;
            atoraNameMes().numberZero = 1;
            return;
        case 1:
            ClsMes_Preset(CommonMenuMes2, 1);
            commonMenuMes2().centerText = 1;
            commonMenuMes2().maxCols = 25;
            commonMenuMes2().maxRows = 4;
            ClsMes_Preset(CommonMenuMes1, 1);
            commonMenuMes1().centerText = 1;
            return;
        case 2:
        {
            ClsMes_Preset(CommonMenuMes1, 1);
            ClsMes_Preset(CommonMenuMes2, 1);
            ClsMes_Preset(CommonMenuMes3, 0);
            ClsMes_Preset(AtoraNameMes, 1);
            commonMenuMes1().maxCols = 15;
            commonMenuMes1().maxRows = 3;
            commonMenuMes2().fitToText = 0;
            commonMenuMes2().numberSigned = 1;
            commonMenuMes2().numberZero = 0;
            commonMenuMes3().maxCols = 30;
            commonMenuMes3().maxRows = 3;
            commonMenuMes3().endCursor = 1;
            commonMenuMes3().fadeStep = 0.1f;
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
            ClsMes_Preset(CommonMenuMes2, 1);
            ClsMes_Preset(CommonMenuMes3, 1);
            ClsMes_Preset(AtoraNameMes, 1);
            commonMenuMes2().frameStyle = 4;
            commonMenuMes3().frameStyle = 4;
            atoraNameMes().frameStyle = 4;
            commonMenuMes2().maxRows = 3;
            commonMenuMes3().maxRows = 2;
            atoraNameMes().maxRows = 1;
            return;
        case 4:
            ClsMes_Preset(AtoraNameMes, 4);
            atoraNameMes().maxRows = 1;
            return;
        case 5:
            ClsMes_Preset(CommonMenuMes2, 1);
            ClsMes_Preset(CommonMenuMes3, 4);
            commonMenuMes3().maxRows = 1;
            return;
        case 6:
            return;
        default:
            ClsMes_Preset(CommonMenuMes2, 1);
            commonMenuMes2().cellW = 12;
            commonMenuMes2().maxRows = 2;
            commonMenuMes2().maxCols = 15;
            return;
        }
    }

    // int DngWeaponEquipModelBuild(int, int, ...): the equipped weapon's model built for the menu.
    DC_FUNCTION(0x20dd60, "DngWeaponEquipModelBuild__FiiP1", void, DngWeaponEquipModelBuild, (int a0, int a1, int a2))
    {
        CTextureManager_DeleteTextureBlock(TexManager, a1);
        Pointer<MenuWeaponModelSlot> menuWeaponModelData(GetMenuWeaponModelData(0));
        Pointer<MenuWeaponModelSlot> menuWeaponModelData2(GetMenuWeaponModelData(1));
        int n = 0;
        int dunStatus = world().dunStatus.address;
        if (dunStatus)
            n = Pointer<WeaponHave>(Pointer<CDngStatusData>(a0 + dunStatus)->weaponSlots[0] * 248 + (a0 * 2728 + dunStatus) + 17676)->weaponId - GetDefaultWeaponNo(a0);
        Pointer<MenuWeaponModelSlot> menuWeaponModelData3(GetMenuWeaponModelData(n));
        if (!menuWeaponModelData3)
            menuWeaponModelData3 = menuWeaponModelData2;
        else if (!menuWeaponModelData3->model)
            menuWeaponModelData3->model = menuWeaponModelData2->model;
        LoadWeapon2(menuWeaponModelData->model, menuWeaponModelData2->model, menuWeaponModelData3->model, a0, 1);
        MenuWeaponEffectSet(1);
    }

    // int BtlMenuBufferSet(int): the battle menu's buffer, in the read buffer.
    DC_FUNCTION(0x22bbb0, "BtlMenuBufferSet__Fi", int, BtlMenuBufferSet, (int a0))
    {
        if (a0 == 1)
            return edMenuBuffer().base + (edMenuBuffer().used << 4);
        if (a0)
            return 0;
        return world().readBuffer;
    }

    // void DrawMenu2DSprite(CTexture *, CRect<int>, CRect<int>, int): a menu sprite (its alpha).
    DC_FUNCTION(0x22cf20, "DrawMenu2DSprite__FP8CTexture8CRect<i>8CRect<i>i", void, DrawMenu2DSprite, (int a0, int a1, int a2, int a3))
    {
        Frame<0x50> frame;
        Pointer<IntRect> intRect(frame + 0x30);
        Pointer<IntRect> intRect2(frame + 0x40);
        *intRect = *Pointer<IntRect>(a1);
        *intRect2 = *Pointer<IntRect>(a2);
        set2DSprite3(GetVif1Packet(), a0, intRect, intRect2, a3 & 255);
    }

    // void DrawMenu2DSprite(CTexture *, CRect<int>, CRect<int>, unsigned char, unsigned char, unsigned char, int): a
    // menu sprite (its colour).
    DC_FUNCTION(0x22cf90, "DrawMenu2DSprite__FP8CTexture8CRect<i>8CRect<i>UcUcUci", void, DrawMenu2DSprite2, (int a0, int a1, int a2, int a3, int a4, int a5, int a6))
    {
        Frame<0x80> frame;
        Pointer<IntRect> intRect(frame + 0x60);
        Pointer<IntRect> intRect2(frame + 0x70);
        *intRect = *Pointer<IntRect>(a1);
        *intRect2 = *Pointer<IntRect>(a2);
        set2DSprite6(GetVif1Packet(), a0, intRect, intRect2, a3, a4, a5, a6 & 255);
    }

    // void DrawMenu2DSprite(CTexture *, CRect<int>, CRect<int>, spRGBA *, spRGBA *, spRGBA *, spRGBA *): a menu sprite
    // (its corners' colours).
    DC_FUNCTION(0x22d030, "DrawMenu2DSprite__FP8CTexture8CRect<i>8CRect<i>P6spRGBAP6spRGBAP6spRGBAP6spRGBA", void, DrawMenu2DSprite3, (int a0, int a1, int a2, int a3, int a4, int a5, int a6))
    {
        Frame<0x90> frame;
        Pointer<IntRect> intRect(frame + 0x70);
        Pointer<IntRect> intRect2(frame + 0x80);
        *intRect = *Pointer<IntRect>(a1);
        *intRect2 = *Pointer<IntRect>(a2);
        set2DSprite7(GetVif1Packet(), a0, intRect, intRect2, a3, a4, a5, a6, 1);
    }

    // void FadeTexX(int, int, int, int, char *, int): a texture drawn fading in along x (the menus' titles), by
    // sprites.
    DC_FUNCTION(0x22d9f0, "FadeTexX__FiiiiPci", void, FadeTexX, (int a0, int a1, int a2, int a3, int a4, int a5))
    {
        Frame<0x170> frame;
        Pointer<CTexture> texture(frame + 0x90);
        Pointer<IntRect> intRect(frame + 0x150);
        Pointer<GsTexaReg> gsTexaReg(frame + 0x160);
        Pointer<SpriteRgba> spriteRgba(frame + 0x168);
        Pointer<SpriteRgba> spriteRgba2(frame + 0x16c);
        Pointer<CTexture> texture2(CTextureManager_GetTexture2(TexManager, a4, -1));
        texture->group = uint16_t(texture2->group);
        texture->width = uint16_t(texture2->width);
        texture->height = uint16_t(texture2->height);
        texture->kind = uint16_t(texture2->kind);
        copyBlock(AddressOf(texture, name), AddressOf(texture2, name), 32, 8);
        texture->tex0 = texture2->tex0;
        texture->tex1 = texture2->tex1;
        texture->pixels = texture2->pixels;
        texture->pixels1 = texture2->pixels1;
        texture->pixels2 = texture2->pixels2;
        texture->pixels3 = texture2->pixels3;
        texture->palette = texture2->palette;
        texture->preSwizzled = texture2->preSwizzled;
        if (!texture.address)
            return;
        *Pointer<uint8_t>(frame + 0xb8 + 4) &= -5;
        gsTexaReg->value = *mgTexa;
        *Pointer<uint8_t>(frame + 0x161) = (*Pointer<uint8_t>(frame + 0x161) & -129) | 128;
        *gsTexaReg.as<uint8_t>() = 128;
        MGSetGsTEXA(gsTexaReg);
        spriteRgba2->blue = 64;
        spriteRgba2->green = 64;
        spriteRgba2->red = 64;
        spriteRgba->blue = 64;
        spriteRgba->green = 64;
        spriteRgba->red = 64;
        if (a1)
        {
            spriteRgba2->alpha = 128;
            spriteRgba->alpha = 128;
            set2DSprite7(GetVif1Packet(), texture, Rect(0, 0, a0, 448), Rect(0, 0, a0, 447), spriteRgba, spriteRgba2, spriteRgba, spriteRgba2, 1);
        }
        spriteRgba->alpha = 128;
        spriteRgba2->alpha = 0;
        if (a5 == 1)
            spriteRgba2->alpha = 64;
        set2DSprite7(GetVif1Packet(), texture, Rect(a0, 0, a1, 448), Rect(a0, 0, a1, 447), spriteRgba, spriteRgba2, spriteRgba, spriteRgba2, 1);
        spriteRgba->alpha = 0;
        spriteRgba2->alpha = 128;
        if (a5 == 1)
            spriteRgba->alpha = 64;
        set2DSprite7(GetVif1Packet(), texture, Rect(a2, 0, a3, 448), Rect(a2, 0, a3, 447), spriteRgba, spriteRgba2, spriteRgba, spriteRgba2, 1);
        if (a3)
        {
            spriteRgba2->alpha = 128;
            spriteRgba->alpha = 128;
            int n = a2 + a3;
            intRect->x = n;
            intRect->y = 0;
            int n2 = 640 - a2 - a3;
            intRect->w = n2;
            intRect->h = 447;
            set2DSprite7(GetVif1Packet(), texture, Rect(n, 0, n2, 448), intRect, spriteRgba, spriteRgba2, spriteRgba, spriteRgba2, 1);
        }
        MGSetGsTEXA(0);
    }

    // void DrawMainMenuIcon(int, int, int, int, int, int): a main menu icon (GetMenuIconInfo) drawn by sprite.
    DC_FUNCTION(0x22dfa0, "DrawMainMenuIcon__Fiiiiii", void, DrawMainMenuIcon, (int a0, int a1, int a2, int a3, int a4, int a5))
    {
        Frame<0xd0> frame;
        Pointer<DrawMainMenuIconFrame> drawMainMenuIconFrame(frame + 0x0);
        Pointer<IntRect> intRect(frame + 0x80);
        Pointer<IntRect> intRect2(frame + 0x90);
        Pointer<IntRect> intRect3(frame + 0xa0);
        Pointer<IntRect> intRect4(frame + 0xb0);
        if (!world().stayTexture)
        {
            world().stayTexture = CTextureManager_GetTexture2(TexManager, 0x29f1b0 /* "stayframe" */, -1);
            if (!world().stayTexture)
                return;
        }
        Pointer<MenuIconInfo> menuIconInfo(GetMenuIconInfo(a2));
        if (!menuIconInfo)
            return;
        int frameU = menuIconInfo->frameU;
        int frameV = menuIconInfo->frameV;
        copyBytes(AddressOf(drawMainMenuIconFrame, iconSizes[0]), 0x2a21a8 /* "0" */, 8);
        int w = drawMainMenuIconFrame->iconSizes[a3].w;
        int h = drawMainMenuIconFrame->iconSizes[a3].h;
        if (a3)
        {
            frameU = menuIconInfo->frameSelU;
            frameV = menuIconInfo->frameSelV;
            if (a2 == menuIconInfo->selectedIcon)
                w = 56;
        }
        *intRect2 = {frameU, frameV, w, h};
        *intRect = {a0, a1, w, h - 1};
        int vif1Packet = GetVif1Packet();
        int n = a4 & 255;
        set2DSprite6(vif1Packet, world().stayTexture, intRect, intRect2, n, n, n, a5 & 255);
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
        *intRect4 = {menuIconInfo->iconU, iconV, iconWidth, iconHeight};
        int n4 = menuIconInfo->iconHeight - 1;
        int iconWidth2 = menuIconInfo->iconWidth;
        *intRect3 = {n2, n3, iconWidth2, n4};
        int vif1Packet2 = GetVif1Packet();
        int n5 = a4 & 255;
        set2DSprite6(vif1Packet2, world().stayTexture, intRect3, intRect4, n5, n5, n5, a5 & 255);
    }

    // void MyMenuHelpWinDraw(int, int, int, int, int, int, int, CTexture *): the menus' help window's frame drawn by
    // sprites.
    DC_FUNCTION(0x152930, "MyMenuHelpWinDraw__FiiiiiiiP8CTexture", void, MyMenuHelpWinDraw, (int a0, int a1, int a2, int a3, int a4, int a5, int a6, int a7))
    {
        Frame<0x1c0> frame;
        Pointer<IntRect> intRect(frame + 0xa0);
        Pointer<IntRect> intRect2(frame + 0xb0);
        Pointer<IntRect> intRect3(frame + 0xe0);
        Pointer<IntRect> intRect4(frame + 0xf0);
        Pointer<IntRect> intRect5(frame + 0x170);
        int n = a2 - 32;
        if (a2 < 32)
            n = 0;
        int n2 = a3 - 28;
        if (a3 < 28)
            n2 = 0;
        setbilinear(0);
        *intRect2 = {a5, a6, 16, 14};
        *intRect = {a0, a1, 16, 14};
        int n3 = a4 * 5;
        int n4 = (n3 * 20) >> 7;
        set2DSprite3(0, a7, intRect, intRect2, n4 & 255);
        set2DSprite3(0, a7, Rect(a0, a1 + 14, 16, n2), Rect(a5, a6 + 14, 16, 36), n4 & 255);
        *intRect4 = {a5, a6 + 50, 16, 14};
        intRect3->x = a0;
        int n5 = n2 + (a1 + 14);
        intRect3->y = n5;
        intRect3->w = 16;
        intRect3->h = 14;
        set2DSprite3(0, a7, intRect3, intRect4, n4 & 255);
        set2DSprite3(0, a7, Rect(a0 + 16, a1, n, 14), Rect(a5 + 16, a6, 32, 14), n4 & 255);
        set2DSprite3(0, a7, Rect(a0 + 16, a1 + 14, n, n2), Rect(a5 + 16, a6 + 14, 32, 36), n4 & 255);
        set2DSprite3(0, a7, Rect(a0 + 16, n5, n, 14), Rect(a5 + 16, a6 + 50, 32, 14), n4 & 255);
        *intRect5 = {a5 + 48, a6, 16, 14};
        int n6 = n + (a0 + 16);
        set2DSprite3(0, a7, Rect(n6, a1, 16, 14), intRect5, n4 & 255);
        set2DSprite3(0, a7, Rect(n6, a1 + 14, 16, n2), Rect(a5 + 48, a6 + 14, 16, 36), n4 & 255);
        set2DSprite3(0, a7, Rect(n6, n5, 16, 14), Rect(a5 + 48, a6 + 50, 16, 14), n4 & 255);
    }

    // void BattleMenuDraw(): the menu drawn by its mode: the main page and every sub-menu (items, weapons, the Atla,
    // options, save, the manual, characters), its fade.
    DC_FUNCTION(0x1f61e0, "BattleMenuDraw__Fv", void, BattleMenuDraw, ())
    {
        Frame<0x90> frame;
        Pointer<CTexture> texture(frame + 0x30);
        Pointer<int> value(frame + 0x88);
        Pointer<int> value2(frame + 0x8c);
        World &w = world();
        setbilinear(0);
        MenuWorldTrans(MenuCamera);
        MenuTextureReload(w.battleMenuReadBlock);
        Pointer<CTexture> texture2(CTextureManager_GetTexture2(TexManager, 0x29d4e8 /* "frame_image" */, -1));
        texture->group = uint16_t(texture2->group);
        texture->width = uint16_t(texture2->width);
        texture->height = uint16_t(texture2->height);
        texture->kind = uint16_t(texture2->kind);
        copyBlock(AddressOf(texture, name), AddressOf(texture2, name), 32, 8);
        texture->tex0 = texture2->tex0;
        texture->tex1 = texture2->tex1;
        texture->pixels = texture2->pixels;
        texture->pixels1 = texture2->pixels1;
        texture->pixels2 = texture2->pixels2;
        texture->pixels3 = texture2->pixels3;
        texture->palette = texture2->palette;
        texture->preSwizzled = texture2->preSwizzled;
        if (!texture.address)
            return;
        *Pointer<uint8_t>(frame + 0x58 + 4) &= -5;
        int fptosi2 = 64;
        int battleMenuFlag = w.battleMenuFlag;
        if (battleMenuFlag == 28)
        {
            fptosi2 = fptosi(Float(64) + 4.0f * w.battleEffectCount);
            if (fptosi2 >= 129)
                fptosi2 = 128;
        }
        else if (battleMenuFlag == -1)
        {
            fptosi2 = fptosi(128.0f - 4.0f * w.battleEffectCount);
            if (fptosi2 < 64)
                fptosi2 = 64;
        }
        int n = fptosi2 & 255;
        DrawMenu2DSprite2(texture, g_MenuDispRc, g_MenuDispRc, n, n, n, 128);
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
        if (w.cursorVibeCnt >= 0x405f7e00)
            w.cursorVibeCnt = 0;
        int btlMenuDrawSpecialFlag = BtlMenuDrawSpecialFlag(w.battleHelpOn);
        if (w.battleMenuReadEnd)
        {
            if (w.battleMenuFlag != 28)
            {
                w.battleHelpAlpha += 9;
                if (w.battleHelpAlpha >= 129)
                    w.battleHelpAlpha = 128;
            }
            else
            {
                w.battleHelpAlpha -= 8;
                if (w.battleHelpAlpha < 0)
                    w.battleHelpAlpha = 0;
            }
            if (btlMenuDrawSpecialFlag)
            {
                int fptosi3 = fptosi(asFloat(*HelpWinHead));
                int fptosi4 = fptosi(asFloat(HelpWinHead[1]));
                MenuHelpWinDraw.from(0x1f6598)(fptosi3, fptosi4, asFloat(*BtlHelpWinW), asFloat(*BtlHelpWinH), w.battleHelpAlpha);
            }
        }
        MenuTextureReload(commonMenuMes2().fontTexture);
        GetMainMenuRightHelpMsgLangOffset(value, value2);
        commonMenuMes2().x = fptosi(asFloat(*HelpWinHead) + Float(*value));
        commonMenuMes2().y = fptosi(asFloat(HelpWinHead[1]) + Float(*value2));
        if (w.battleMenuReadEnd && btlMenuDrawSpecialFlag)
        {
            commonMenuMes2().fitToText = 0;
            commonMenuMes2().alpha = w.battleHelpAlpha;
            ClsMes_Step(CommonMenuMes2);
            ClsMes_DrawMesWin.from(0x1f6640)(CommonMenuMes2);
        }
        setbilinear(0);
        if (BtlMenuDrawSpecialFlag(1))
            DrawBtlMenuBar();
        if (wepMenu().screen != 5)
        {
            CWeaponLevelUp_Step(g_MenuWepLevelUp);
            CWeaponLevelUp_Draw(g_MenuWepLevelUp);
        }
        if (GetInteriorOutFlag())
        {
            w.battleEffectCount += 1.0f;
            int fptosi3 = fptosi(3.0f * w.battleEffectCount);
            if (fptosi3 >= 129)
                fptosi3 = 128;
            AllFadeForMenu(fptosi3);
        }
        setbilinear(1);
    }

    // GetMenuIconPos(int, int *): a leaf (no calls).
    DC_FUNCTION(0x1f4110, "GetMenuIconPos__FiPi", void, GetMenuIconPos, (int a0, Pointer<IntVector> a1))
    {
        int n = a0 + 1;
        int i = (n << 4) + 80;
        int n2 = a0 * 40 + 54;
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
        DrawMenuSave(0x29d4e8 /* "frame_image" */);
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
            Float x4 = NorMenuIcon->places[i].x;
            NorMenuIcon->places[i].x = x4 + (-198.0f - x4) / 4.0f;
        }
        Float f2 = w.battleEffectCount + 1.0f;
        w.battleEffectCount = f2;
        if (f2 <= 20.0f || ReadBGSync())
            return 1;
        ExitBattleMenu(1);
        return 0;
    }

    // MapNoTransFunc(int): a leaf (no calls).
    DC_FUNCTION(0x20ad80, "MapNoTransFunc__Fi", int, MapNoTransFunc, (int a0))
    {
        Frame<0x60> frame;
        Pointer<MapNoTransFuncFrame> mapNoTransFuncFrame(frame + 0x0);
        Pointer<uint32_t> values(frame + 0x0);
        Pointer<uint32_t> values2(frame + 0x58);
        int mapNumbers = 0;
        if (a0 < 10)
        {
            int map4 = mapNoTrans().map4;
            copyBytes(AddressOf(mapNoTransFuncFrame, mapNumbers[0]), 0x2938f0, 8);
            mapNoTransFuncFrame->mapNumbers[4] = map4;
            mapNumbers = mapNoTransFuncFrame->mapNumbers[a0];
        }
        if (a0 >= 11 && a0 < 200)
        {
            copyBlock(values, 0x293900, 64, 16);
            int n = *Pointer<uint8_t>(0x293940 + 4);
            values[16] = *Pointer<uint32_t>(0x293940);
            *Pointer<uint8_t>(frame + 0x40 + 4) = n;
            mapNumbers = int8_t(*Pointer<uint8_t>(a0 + values.address - 11));
        }
        if (a0 < 200)
            return mapNumbers;
        int n = int16_t(*Pointer<uint16_t>(0x2a20d4));
        values2[0] = *Pointer<uint32_t>(0x2a20d0);
        *Pointer<uint16_t>(values2.address + 4) = n;
        return int8_t(*Pointer<uint8_t>(a0 - 200 + values.address + 88));
    }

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
    DC_FUNCTION(0x20b1b0, "DrawStatusNumberNowAndMax__FPiiiii", void, DrawStatusNumberNowAndMax, (int a0, int a1, int a2, int a3, int a4))
    {
        Frame<0x90> frame;
        Pointer<ScreenRect> screenRect(frame + 0x60);
        World &w = world();
        copyBytes(screenRect, g_NumberSprite, 16);
        if (Float(int(*Pointer<uint32_t>(a0))) < 0.3f * Float(int(*Pointer<uint32_t>(a0 + 4))))
            screenRect->y += 12;
        int drawMenuNumber = DrawMenuNumber(*Pointer<uint32_t>(a0 + 4), a1, a2, w.stayTexture, screenRect, a3, a4);
        int y4 = screenRect->y;
        DrawMenu2DSprite(w.stayTexture, Rect(drawMenuNumber - 11, a2, 12, 12), Rect(120, y4, 12, 12), a4);
        DrawMenuNumber(*Pointer<uint32_t>(a0), drawMenuNumber - 11, a2, w.stayTexture, screenRect, a3, a4);
    }

    // MenuClsMes::InitMes(): a leaf (no calls).
    DC_FUNCTION(0x20b580, "InitMes__10MenuClsMesFv", void, MenuClsMes_InitMes, (Pointer<MenuClsMes> self))
    {
        self->clsMes = EastKingMsgCls;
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
        self->weapon = a1;
        self->statusFlags = 1;
        self->statusCount = 0;
        if (!a1)
            return;
        self->statusFlags = a1->statusFlags;
        for (int i = 0; turn(i < 6); i++)
        {
            int statusFlags = self->weapon->attach[i].statusFlags;
            if (statusFlags && statusFlags != 1)
                self->statusFlags |= statusFlags;
        }
        self->statusFlags = CheckWeaponOptionStatus(self->statusFlags);
        self->statusCount = 0;
        int n = 0;
        for (int i = 1; turn(i < 14); i++)
        {
            if (self->statusFlags & (1 << (i & 31)))
            {
                int n2 = i + 69;
                int n3 = (self->statusCount << 2) + self->clsMes.address;
                if (n2 != *Pointer<uint32_t>(n3 + 5856))
                    n = 1;
                *Pointer<uint32_t>(n3 + 5856) = n2;
                self->statusCount++;
            }
        }
        for (int statusCount = self->statusCount; turn(statusCount < 10); statusCount++)
            self->clsMes->textVars[statusCount] = 0;
        if (!n)
            return;
        self->clsMes->mesId = -1;
        ClsMes_MakeMesWin(self->clsMes, 422);
    }

    // MenuClsMes::Step(): it calls GetNowSelectWeapon, MenuClsMes::NowWeaponStatus, ClsMes::Step.
    DC_FUNCTION(0x20b960, "Step__10MenuClsMesFv", void, MenuClsMes_Step, (Pointer<MenuClsMes> self))
    {
        if (!self->clsMes)
            return;
        int mode2 = self->mode;
        if (mode2 != 2 && mode2 != 1)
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
        MGGetAmbient(MenuCharaOldAmbient);
        int nowActiveCharaStatus = GetNowActiveCharaStatus(a0);
        int n = 0;
        Float f2 = 0;
        Float f3 = 0;
        Float f4 = 0;
        if (nowActiveCharaStatus & 4)
        {
            f2 = 83.0f;
            f3 = 104.0f;
            f4 = 95.0f;
            n = 1;
        }
        if (nowActiveCharaStatus & 64)
        {
            f2 = 36.0f;
            f3 = 148.0f;
            f4 = 195.0f;
            n = 1;
        }
        if (nowActiveCharaStatus & 16)
        {
            f2 = 156.0f;
            f3 = 122.0f;
            f4 = 182.0f;
            n = 1;
        }
        if (nowActiveCharaStatus & 32)
        {
            f2 = 171.0f;
            f3 = 40.0f;
            f4 = 125.0f;
            n = 1;
        }
        if (nowActiveCharaStatus & 8)
        {
            f2 = 230.0f;
            f3 = 168.0f;
            f4 = 92.0f;
            n = 1;
        }
        if (n == 1)
        {
            MGSetAmbient(Vector(f2, f3, f4, 128.0f));
        }
    }

    // LoadFileMenuData(char *, unsigned int *): it calls GetPathReadDifferntLang, strcat, LoadFile.
    DC_FUNCTION(0x22bb40, "LoadFileMenuData__FPcPUi", void, LoadFileMenuData, (int a0, int a1))
    {
        Frame<0x40> frame;
        Pointer<int> value(frame + 0x3c);
        GetPathReadDifferntLang(MenuGrobalDir);
        strcat(MenuGrobalDir, a0);
        LoadFile(MenuGrobalDir, a1, value);
    }

    // Get3DPosTo2DPos(CFrame *, int *): it calls CFrame::GetWorldPosition, MGRotTransPers2D.
    DC_FUNCTION(0x22c020, "Get3DPosTo2DPos__FP6CFramePi", void, Get3DPosTo2DPos, (int a0, Pointer<IntVector> a1))
    {
        Frame<0x50> frame;
        Pointer<FVector> vector(frame + 0x20);
        Pointer<FVector> vector2(frame + 0x30);
        Pointer<int> values(frame + 0x40);
        copyBytes(vector2, 0x294590, 16);
        CFrame_GetWorldPosition(a0, vector, vector2);
        MGRotTransPers2D(values, vector, 0);
        a1->x = values[0];
        a1->y = values[1];
    }

    // GetMenuCommonFontW(int, int): a leaf (no calls).
    DC_FUNCTION(0x22c090, "GetMenuCommonFontW__Fii", int, GetMenuCommonFontW, (int a0, int a1))
    {
        Frame<0x10> frame;
        Pointer<GetMenuCommonFontWFrame> getMenuCommonFontWFrame(frame + 0x0);
        Pointer<uint8_t> bytes(frame + 0x0);
        int n = int16_t(*Pointer<uint16_t>(0x2a21a4));
        int n2 = *Pointer<uint8_t>(0x2a21a6);
        *Pointer<uint32_t>(frame + 0x8) = *Pointer<uint32_t>(0x2a21a0);
        *Pointer<uint16_t>(int(AddressOf(getMenuCommonFontWFrame, widths[4]).address)) = n;
        getMenuCommonFontWFrame->widths[6] = n2;
        return Pointer<GetMenuCommonFontWFrame>(a0 + bytes.address)->widths[0];
    }

    // GetMenuCommonPutXY(ClsMes *, int): it calls ClsMes::NeedMesWinWH.
    DC_FUNCTION(0x22c0d0, "GetMenuCommonPutXY__FP6ClsMesi", void, GetMenuCommonPutXY, (Pointer<ClsMes> a0, int a1))
    {
        Frame<0x40> frame;
        Pointer<MesWinSize> mesWinSize(frame + 0x30);
        if (!a0)
            return;
        ClsMes_NeedMesWinWH(a0, a0->mesId, mesWinSize);
        a0->x = a1 - (mesWinSize->widthPx >> 1);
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
        Pointer<IntRect> intRect(frame + 0xa0);
        Pointer<IntRect> intRect2(frame + 0xb0);
        Pointer<MenuClipY> menuClipY(frame + 0xe0);
        Pointer<int> value(frame + 0xe4);
        Pointer<MenuClipV> menuClipV(frame + 0xe8);
        Pointer<MenuClipHeight> menuClipHeight(frame + 0xec);
        World &w = world();
        CTextureManager_GetTexture2(TexManager, 0x29f1a8 /* "wepicon" */, -1);
        if (a5 > 0 && a4 >= 91 && a4 < 95)
        {
            int n = a0 + 12;
            menuClipY->y = a1 + 10;
            int n2 = a5 - 1;
            *value = n2 * 18 + 132;
            menuClipV->v = 176;
            menuClipHeight->height = 20;
            MenuTextureClip(menuClipY, menuClipV, menuClipHeight, a2, a3 - 2);
            int y4 = menuClipY->y;
            if (y4 < a3)
            {
                int height = menuClipHeight->height;
                int v = menuClipV->v;
                *intRect = {*value, v, 18, height};
                if (a7)
                    DrawObjectVibe(n, y4, w.stayTexture, intRect, 128, 128);
                else
                {
                    DrawMenu2DSprite(w.stayTexture, Rect(n, y4, 18, height), intRect, a6);
                }
            }
        }
        if (a4 != 90)
            return;
        int retCTex = RetCTex(int16_t(a5), value, menuClipV);
        if (!retCTex)
            return;
        menuClipHeight->height = 32;
        menuClipY->y = a1;
        MenuTextureClip(menuClipY, menuClipV, menuClipHeight, a2, a3);
        int height = menuClipHeight->height;
        int v = menuClipV->v;
        *intRect2 = {*value, v, 32, height};
        if (a7)
        {
            DrawObjectVibe(a0, menuClipY->y, retCTex, intRect2, 128, 128);
            return;
        }
        int y4 = menuClipY->y;
        DrawMenu2DSprite(retCTex, Rect(a0, y4, 32, height), intRect2, int64_t(uint64_t(a6) << 39) >> 39);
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
    DC_FUNCTION(0x152030, "DrawMesWin_sub__6ClsMesFP8CTextureiii", void, ClsMes_DrawMesWin_sub, (Pointer<ClsMes> self, int a1, int a2, int a3, int a4))
    {
        Frame<0x2f0> frame;
        Pointer<DrawMesWinSubFrame> drawMesWinSubFrame(frame + 0x0);
        Pointer<SpriteRgba> spriteRgba(frame + 0x2e8);
        Pointer<SpriteRgba> spriteRgba2(frame + 0x2ec);
        World &w = world();
        uint32_t n = a4;
        drawMesWinSubFrame->box[0] = self->frameX;
        drawMesWinSubFrame->box[1] = self->frameY;
        drawMesWinSubFrame->box[2] = self->frameX + self->frameWidth;
        drawMesWinSubFrame->box[3] = self->frameY + self->frameHeight;
        drawMesWinSubFrame->point[0] = self->centerX;
        drawMesWinSubFrame->point[1] = self->centerY;
        AreaAddPos(AddressOf(drawMesWinSubFrame, box[0]), AddressOf(drawMesWinSubFrame, point[0]), AddressOf(drawMesWinSubFrame, box[0]));
        if (self->tailOn)
        {
            drawMesWinSubFrame->point[0] = self->tailTipX;
            drawMesWinSubFrame->point[1] = self->tailTipY;
            AreaAddPos(AddressOf(drawMesWinSubFrame, box[0]), AddressOf(drawMesWinSubFrame, point[0]), AddressOf(drawMesWinSubFrame, box[0]));
            drawMesWinSubFrame->point[0] = self->tailCorner0X;
            drawMesWinSubFrame->point[1] = self->tailCorner0Y;
            AreaAddPos(AddressOf(drawMesWinSubFrame, box[0]), AddressOf(drawMesWinSubFrame, point[0]), AddressOf(drawMesWinSubFrame, box[0]));
            drawMesWinSubFrame->point[0] = self->tailCorner1X;
            drawMesWinSubFrame->point[1] = self->tailCorner1Y;
            AreaAddPos(AddressOf(drawMesWinSubFrame, box[0]), AddressOf(drawMesWinSubFrame, point[0]), AddressOf(drawMesWinSubFrame, box[0]));
            if (self->balloonShape == 2)
            {
                drawMesWinSubFrame->point[0] = self->tailTipX - 5;
                drawMesWinSubFrame->point[1] = self->tailTipY - 5;
                AreaAddPos(AddressOf(drawMesWinSubFrame, box[0]), AddressOf(drawMesWinSubFrame, point[0]), AddressOf(drawMesWinSubFrame, box[0]));
                drawMesWinSubFrame->point[0] = self->tailTipX + 5;
                drawMesWinSubFrame->point[1] = self->tailTipY + 5;
                AreaAddPos(AddressOf(drawMesWinSubFrame, box[0]), AddressOf(drawMesWinSubFrame, point[0]), AddressOf(drawMesWinSubFrame, box[0]));
            }
        }
        int box = drawMesWinSubFrame->box[0];
        uint32_t box2 = drawMesWinSubFrame->box[1];
        int n2 = drawMesWinSubFrame->box[2] - box;
        int n3 = drawMesWinSubFrame->box[3] - box2;
        int fptosi2 = fptosi(LinerInterpolation(Float(self->centerX), Float(box), self->fade));
        int fptosi3 = fptosi(LinerInterpolation(Float(self->centerY), Float(int(box2)), self->fade));
        Float fade4 = self->fade;
        int fptosi4 = fptosi(Float(n2) * fade4);
        int fptosi5 = fptosi(Float(n3) * fade4);
        int n4 = fptosi3 - box2;
        int n5 = fptosi2 + a2;
        int n6 = fptosi3 + a3;
        if (!n)
        {
            if (!w.mesAbsDrawOff)
            {
                int alpha = self->alpha;
                if (alpha >= 128)
                    alpha = 128;
                set2DSprite6(0, a1, Rect(n5, n6, fptosi4, fptosi5), Rect(fptosi2, n4, fptosi4, fptosi5), 0, 0, 0, alpha & 255);
            }
        }
        else
        {
            SetspRGBA(spriteRgba, 128, 128, 128, 128);
            SetspRGBA(spriteRgba2, 96, 96, 96, 128);
            if (!w.mesAbsDrawOff)
            {
                set2DSprite7(0, a1, Rect(n5, n6, fptosi4, fptosi5), Rect(fptosi2, n4, fptosi4, fptosi5), spriteRgba2, spriteRgba2, spriteRgba2, spriteRgba2, 1);
            }
            Float f2 = Float(self->frameY);
            Float f3 = Float(self->frameWidth);
            Float f4 = Float(self->frameHeight);
            int fptosi6 = fptosi(LinerInterpolation(Float(self->centerX), Float(self->frameX), self->fade));
            int fptosi7 = fptosi(LinerInterpolation(Float(self->centerY), f2, self->fade));
            Float fade5 = self->fade;
            int fptosi8 = fptosi(f3 * fade5);
            uint32_t fptosi9 = fptosi(f4 * fade5);
            Float f5 = Float(self->frameWidth);
            Float f6 = Float(self->frameHeight);
            Float f7 = Float(self->frameY) + f6 / 6.0f;
            int fptosi10 = fptosi(LinerInterpolation(Float(self->centerX), Float(self->frameX) + f5 / 6.0f, fade5));
            int fptosi11 = fptosi(LinerInterpolation(Float(self->centerY), f7, self->fade));
            Float fade6 = self->fade;
            int fptosi12 = fptosi(2.0f * f5 / 3.0f * fade6);
            int fptosi13 = fptosi(2.0f * f6 / 3.0f * fade6);
            uint32_t n7 = fptosi10 + fptosi12;
            uint32_t n8 = fptosi7;
            uint32_t n9 = fptosi11;
            uint32_t n10 = fptosi11 + fptosi13;
            int n11 = fptosi10 - fptosi6;
            int n12 = fptosi6 + fptosi8 - fptosi10 - fptosi12;
            uint32_t n13 = fptosi11 - fptosi7;
            uint32_t n14 = fptosi7 + fptosi9 - fptosi11 - fptosi13;
            int n15 = box2;
            int n16 = fptosi7 - n15;
            int n17 = fptosi11 - n15;
            uint32_t n18 = n17 + fptosi13;
            uint32_t n19 = n17 - n16;
            uint32_t n20 = n16 + fptosi9 - n17 - fptosi13;
            if (!w.mesAbsDrawOff)
            {
                set2DSprite7(0, a1, Rect(fptosi6, n8, n11, n13), Rect(fptosi6, n16, n11, n19), spriteRgba2, spriteRgba2, spriteRgba2, spriteRgba, 1);
                set2DSprite7(0, a1, Rect(fptosi10, n8, fptosi12, n13), Rect(fptosi10, n16, fptosi12, n19), spriteRgba2, spriteRgba2, spriteRgba, spriteRgba, 1);
                set2DSprite7(0, a1, Rect(n7, n8, n12, n13), Rect(n7, n16, n12, n19), spriteRgba2, spriteRgba2, spriteRgba, spriteRgba2, 0);
                set2DSprite7(0, a1, Rect(fptosi6, n9, n11, fptosi13), Rect(fptosi6, n17, n11, fptosi13), spriteRgba2, spriteRgba, spriteRgba2, spriteRgba, 1);
                set2DSprite7(0, a1, Rect(fptosi10, n9, fptosi12, fptosi13), Rect(fptosi10, n17, fptosi12, fptosi13), spriteRgba, spriteRgba, spriteRgba, spriteRgba, 1);
                int n21 = n7;
                set2DSprite7(0, a1, Rect(n21, n9, n12, fptosi13), Rect(n21, n17, n12, fptosi13), spriteRgba, spriteRgba2, spriteRgba, spriteRgba2, 1);
                set2DSprite7(0, a1, Rect(fptosi6, n10, n11, n14), Rect(fptosi6, n18, n11, n20), spriteRgba2, spriteRgba, spriteRgba2, spriteRgba2, 0);
                set2DSprite7(0, a1, Rect(fptosi10, n10, fptosi12, n14), Rect(fptosi10, n18, fptosi12, n20), spriteRgba, spriteRgba, spriteRgba2, spriteRgba2, 1);
                set2DSprite7(0, a1, Rect(n7, n10, n12, n14), Rect(n7, n18, n12, n20), spriteRgba, spriteRgba2, spriteRgba2, spriteRgba2, 1);
            }
        }
    }

    // ClsMes::MakeFukidashi(sceVif1Packet *): it calls MGGetFBuffTex, sceVif1PkCnt, sceVif1PkOpenDirectCode,
    // sceVif1PkOpenGifTag, sceVif1PkAddGsAD, CTextureManager::GetTexture, sceVif1PkCloseGifTag,
    // sceVif1PkCloseDirectCode and others.
    DC_FUNCTION(0x151ad0, "MakeFukidashi__6ClsMesFP13sceVif1Packet", void, ClsMes_MakeFukidashi, (Pointer<ClsMes> self, int a1))
    {
        Frame<0xb0> frame;
        Pointer<GsTex0Reg> gsTex0Reg(frame + 0x90);
        Pointer<uint16_t> values(frame + 0x98);
        Pointer<GsZbufReg> gsZbufReg(frame + 0xa0);
        Pointer<GsTestFields> gsTestFields(frame + 0xa8);
        MGGetFBuffTex(gsTex0Reg);
        sceVif1PkCnt(a1, 0);
        sceVif1PkOpenDirectCode(a1, 0);
        sceVif1PkOpenGifTag(a1, *g_GiftagAD.as<Quad>());
        sceVif1PkAddGsAD(a1, 63, 0);
        Pointer<CTexture> texture2(CTextureManager_GetTexture2(TexManager, 0x299a78 /* "fukidashibase" */, -1));
        *Pointer<uint64_t>(values.address) = texture2->tex0;
        sceVif1PkAddGsAD(a1, 76, (uint64_t(uint32_t((uint64_t(values[1]) << 54) >> 58)) << 24) | (uint64_t(uint32_t(values[0] & 16383) >> 5) | (uint64_t(uint32_t(int((*Pointer<uint64_t>(values.address) << 44) >> 58))) << 16)));
        sceVif1PkCloseGifTag(a1);
        sceVif1PkCloseDirectCode(a1);
        sceVif1PkTerminate(a1);
        gsZbufReg->value = *mgZBuffer;
        copyBytes(gsTestFields, mgPixelTest, 8);
        *Pointer<uint8_t>(frame + 0xa4) = (*Pointer<uint8_t>(frame + 0xa4) & -2) | 1;
        MGSetGsZBUF(gsZbufReg);
        gsTestFields->alphaTest &= -2;
        gsTestFields->alphaFail &= -65;
        gsTestFields->depthTest = (gsTestFields->depthTest & -2) | 1;
        gsTestFields->depthTest = (gsTestFields->depthTest & -7) | 2;
        MGSetGsTEST(gsTestFields);
        MGFillBox(Rect(0, 0, 10240, 3584), 0, 0, 0, 0);
        MGSetGsZBUF(gsZbufReg);
        MGSetGsTEST(gsTestFields);
        sceVif1PkCnt(a1, 0);
        sceVif1PkOpenDirectCode(a1, 0);
        sceVif1PkOpenGifTag(a1, *g_GiftagAD.as<Quad>());
        ClsMes_MakeFukidashi_sub(self, a1, 1);
        ClsMes_MakeFukidashi_sub(self, a1, 0);
        sceVif1PkAddGsAD(a1, 63, 0);
        sceVif1PkCloseGifTag(a1);
        sceVif1PkCloseDirectCode(a1);
        sceVif1PkTerminate(a1);
        *Pointer<uint8_t>(frame + 0xa4) = (*Pointer<uint8_t>(frame + 0xa4) & -2) | 1;
        MGSetGsZBUF(gsZbufReg);
        gsTestFields->alphaTest &= -2;
        gsTestFields->alphaFail = (gsTestFields->alphaFail & -65) | 64;
        gsTestFields->depthTest = (gsTestFields->depthTest & -2) | 1;
        gsTestFields->depthTest = (gsTestFields->depthTest & -7) | 2;
        gsTestFields->alphaFail = (gsTestFields->alphaFail & -129) | 128;
        MGSetGsTEST(gsTestFields);
        int texture22 = CTextureManager_GetTexture2(TexManager, 0x299a88 /* "fuki256" */, -1);
        for (int i = 0; turn(i < 4); i++)
        {
            for (int i2 = 0; turn(i2 < 5); i2++)
            {
                int alpha = self->alpha;
                if (alpha >= 128)
                    alpha = 128;
                Myset2DSprite(*g_Vif1Packet, texture22, Rect(i2 << 7, i << 7, 128, 128), Rect(0, 0, 128, 128), 128, 128, 128, alpha & 255);
            }
        }
        sceVif1PkCnt(a1, 0);
        sceVif1PkOpenDirectCode(a1, 0);
        sceVif1PkOpenGifTag(a1, *g_GiftagAD.as<Quad>());
        sceVif1PkAddGsAD(a1, 63, 0);
        sceVif1PkAddGsAD(a1, 76, (((uint64_t(*Pointer<uint16_t>(frame + 0x92)) << 54) >> 58) << 24) | (uint64_t((*gsTex0Reg.as<uint16_t>() & 16383) >> 5) | (((gsTex0Reg->value << 44) >> 58) << 16)));
        sceVif1PkAddGsAD(a1, 71, *mgPixelTest);
        sceVif1PkAddGsAD(a1, 78, *mgZBuffer);
        sceVif1PkAddGsAD(a1, 66, *mgAlpha);
        sceVif1PkCloseGifTag(a1);
        sceVif1PkCloseDirectCode(a1);
    }
    DC_REPLACED(0x151ad0);
}
