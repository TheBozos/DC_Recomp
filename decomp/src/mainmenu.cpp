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
    DC_FUNCTION(0x1f5cf0, "BattleMenuInit__FPii", void, BattleMenuInit, (Pointer<int> params, int mode))
    {
        Frame<0x60> frame;
        Pointer<TextureFileEntry> textureFileEntry(frame + 0x20);
        Pointer<IntVector> intVector(frame + 0x40);
        Pointer<uint32_t> values(frame + 0x4c);
        World &w = world();
        w.menuMode = mode;
        w.battleMenuReadBlock = *params;
        w.menuWeaponModel = params[1];
        w.itemMenuTexBlock = params[2];
        w.mainMenuTexBlock3 = params[3];
        w.menuTexture = params[3];
        w.menuTexBlock = params[4];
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
        w.stayTexture = CTextureManager_GetTexture2(TexManager, 0x29d618 /* "stayframe" */, -1).address;
        w.weaponIconTexture = nullptr;
        w.itemIconTexture = nullptr;
        w.mainMenuClearedB = 0;
        w.mainMenuClearedA = 0;
        Pointer<CSaveData> saveData = w.saveDataPtr;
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
        Pointer<CDngStatusData> menuUserStatus = w.menuUserStatus;
        w.menuWeapon = AddressOf(menuUserStatus, charaWeapons[0].weapons[0]);
        w.menuItems = AddressOf(menuUserStatus, packSize).as<ItemPack>();
        w.menuCharaRing.count = 6;
        w.menuSixthTurn = 6.2831855f / Float(w.menuCharaRing.count);
        CMenuItemStep_CheckItemVolume(ItemVolumeStep);
        w.cursorVibeCnt = 0;
        w.battleHelpAlpha = 0;
        GetMainMenuRightHelpWinLangOffset(HelpWinHead, HelpWinHead + 1, BtlHelpWinW, BtlHelpWinH);
        w.battleHelpOn = 1;
        w.battleMenuCommand = 1;
        w.battleMenuCursor = 0;
        for (int place = 0; turn(place < 8); place++)
        {
            NorMenuIcon->places[place].x = -150.0f;
            NorMenuIcon->places[place].y = Float(place * 40 + 48);
        }
        if (CheckItemThrow(0, 0))
        {
            w.battleMenuFlag = 25;
            w.menuScreenFade = -1;
            int place = 1;
            w.menuUserStatus->stockFull = 1;
            while (turn(place < 8))
            {
                NorMenuIcon->places[place].x = -230.0f;
                place++;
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
        Pointer<ReadBGRequest> readBGFile = GetReadBGFile(0);
        values[6] = GetPackFile2(readBGFile->data, 0x29d598 /* "btlmenu.img" */, 0);
        copyBytes(values2, 0x2a2048, 8);
        values2[0] = w.battleMenuReadBlock;
        MenuTextureDelete(values2);
        CTextureManager_CleanUpTextureList(TexManager);
        CTextureManager_LoadTextureBlockEX(TexManager, -1, values);
        BtlMenuTexBlockEnter();
        w.atoraMesFile = GetPackFile2(readBGFile->data, 0x29d5a8 /* "atrames.bin" */, 0);
        int packFile = GetPackFile2(readBGFile->data, 0x29d5b8 /* "allmenu.mes" */, 0);
        InitMenuMesSet(0, packFile);
        commonMenuMes2().fitToText = 0;
        w.battleMenuReadEnd = 1;
        MenuClsMes_SetBuffInfo(g_MenuMes, packFile);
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
        Pointer<int16_t> words = AddressOf(w.menuItems, items[0]);
        int size = 0;
        Pointer<ItemPack> menuItems;
        for (;;)
        {
            menuItems = w.menuItems;
            if (size >= menuItems->size)
                break;
            loopTurned();
            if (int16_t(*words) >= 132)
                i++;
            else
                *words = -1;
            size++;
            words++;
        }
        Pointer<int16_t> words2 = AddressOf(menuItems, slotItems[0]);
        int slotCount = 0;
        while (turn(slotCount < 3))
        {
            if (int16_t(*words2) >= 132)
                i += w.menuItems->slotCounts[slotCount];
            else
            {
                *words2 = -1;
                w.menuItems->slotCounts[slotCount] = 0;
            }
            slotCount++;
            words2++;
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
        Pointer<int> blocks(frame + 0x78);
        Pointer<IntVector> textures(frame + 0x80);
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
                    break;
                case 1:
                    InitItemMode(0, chara2);
                    break;
                case 2:
                    InitWeaponSelect(0, chara2);
                    break;
                case 3:
                    if (!menuMode)
                    {
                        int limitZone = menuUserStatus->limitZone;
                        if (limitZone < 6 && limitZone >= 0)
                        {
                            ComMenuSePlay(2);
                            return 1;
                        }
                    }
                    InitMenuChara(menuModelBuffer);
                    break;
                case 4:
                {
                    copyBytes(blocks, 0x2a2050, 8);
                    blocks[0] = w.battleMenuReadBlock;
                    blocks[1] = w.menuWeaponModel;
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
                    InitMenuAtora1(w.menuMode, nowMapTransAtraMap, blocks, menuModelBuffer);
                    InitMenuAtoraSelect(nowMapTransAtraMap);
                    break;
                }
                case 5:
                {
                    int nowGetGameFlagForBtlMenu = NowGetGameFlagForBtlMenu(menuMode);
                    if (!nowGetGameFlagForBtlMenu || nowGetGameFlagForBtlMenu == 2 || nowGetGameFlagForBtlMenu == 10 || nowGetGameFlagForBtlMenu == 1 || nowGetGameFlagForBtlMenu != 11)
                    {
                        InitMenuMove(nowGetGameFlagForBtlMenu, w.menuWeaponModel, menuModelBuffer);
                        w.battleHelpOn = 0;
                        break;
                    }
                    ComMenuSePlay(2);
                    return 1;
                }
                case 6:
                    InitMenuOption(1, w.menuWeaponModel, menuModelBuffer);
                    break;
                case 7:
                    w.battleHelpOn = 0;
                    InitMenuSave(1, w.menuWeaponModel, menuModelBuffer);
                    break;
                default:
                {
                    w.battleHelpOn = 0;
                    Float z = asFloat(*Pointer<uint32_t>(0x292fa8));
                    *textures.as<uint64_t>() = *Pointer<uint64_t>(0x292fa0);
                    textures->z = z.bits;
                    *textures = {w.menuWeaponModel, w.itemMenuTexBlock, w.mainMenuTexBlock3};
                    BattleManualInit(textures, menuModelBuffer);
                    break;
                }
                }
            }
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
        int battleEffectCount;
        if (menuScreenFade != 1 && w.battleMenuFlag != 28)
            battleEffectCount = 128;
        else
        {
            battleEffectCount = fptosi(128.0f - 10.0f * w.battleEffectCount);
            if (battleEffectCount < 0)
                battleEffectCount = 0;
        }
        NowGetGameFlagForBtlMenu(w.menuMode);
        int menuModeMax = GetMenuModeMax();
        BtlMenuMekeIconInfo(values, w.menuMode);
        for (int place = 0; turn(place < menuModeMax); place++)
        {
            int n = battleEffectCount;
            int n2 = 128;
            if (w.mainMenuLevelUpShown)
                n2 = 64;
            int battleMenuFlag = w.battleMenuFlag;
            if (battleMenuFlag > 0 && battleMenuFlag < 9)
                n = 0;
            int flag = 0;
            Float x = NorMenuIcon->places[place].x;
            int n3 = fptosi(x);
            Float y = NorMenuIcon->places[place].y;
            int n4 = fptosi(1.0f + (2.0f + y));
            if (place == w.battleMenuCursor)
            {
                flag = 1;
                n3 = fptosi(x - 10.0f);
                n4 = fptosi(1.0f + (y - 2.0f));
                n = 128;
            }
            int n5 = values[place];
            if (n5 >= 0)
                DrawMainMenuIcon(n3, n4, n5, flag, n2, n);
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
            Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, kNamedName[i], kNamedAny[i] ? -1 : int(w.battleMenuReadBlock));
            if (kNamedGp[i])
                *Pointer<uint32_t>(uint32_t(int16_t(kNamedGp[i])) + 0x2a97f0) = texture.address;
            else
            {
                switch (i)
                {
                case 0:
                    w.charaFaceTexture = texture;
                    break;
                case 1:
                    w.btStatus2Texture = texture;
                    break;
                case 2:
                    w.weaponIconTexture = texture;
                    break;
                case 3:
                    w.itemIconTexture = texture;
                    break;
                case 4:
                    w.perBrdTexture = texture;
                    break;
                case 5:
                    w.wepStatusTexture = texture;
                    break;
                case 6:
                    w.atoraVilName = texture;
                    break;
                default:
                    w.atoraVilTag = texture.address;
                    break;
                }
            }
        }
    }

    // void ForBackMenu(): back to the icon bar from a screen: the fade 0, the back-out flag -1, the help on, two
    // message windows and ten lines cleared (-1), the alpha 128; the command from the screen's (gp - 0x77E0 - 16)
    // and the cursor's place by its icon (GetMenuIconPos, -40 / +20) at 0x1D90460.
    DC_FUNCTION(0x1f7200, "ForBackMenu__Fv", void, ForBackMenu, ())
    {
        Frame<0x20> frame;
        Pointer<int> intVector(frame + 0x18);
        World &w = world();
        w.battleEffectCount = 0.0f;
        w.menuScreenFade = -1;
        w.battleHelpOn = 1;
        commonMenuMes1().mesId = -1;
        commonMenuMes1().anchorMode = -1;
        commonMenuMes1().alpha = 128;
        for (int number = 0; turn(number < 10); number++)
        {
            CommonMenuMes1->textVars[number] = -1;
            CommonMenuMes1->numbers[number] = -1;
        }
        w.battleMenuCommand = w.battleMenuFlag - 16;
        GetMenuIconPos(w.battleMenuCursor, intVector);
        w.sysCur.x = Float(intVector[0] - 40);
        w.sysCur.y = Float(intVector[1] + 20);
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
        Pointer<int> intVector(frame + 0x38);
        World &w = world();
        int i = 0;
        for (int place = 0; turn(place < GetMenuModeMax()); place++)
        {
            GetMenuIconPos(place, intVector);
            Float x = NorMenuIcon->places[place].x;
            Float x2 = Float(intVector[0]);
            Float f = x2 - x;
            NorMenuIcon->places[place].x = x + f / 4.0f;
            Float y = NorMenuIcon->places[place].y;
            NorMenuIcon->places[place].y = y + (Float(intVector[1]) - y) / 4.2f;
            if (f < 3.4f)
            {
                NorMenuIcon->places[place].x = x2;
                i++;
            }
        }
        Float battleEffectCount = w.battleEffectCount + 1.0f;
        w.battleEffectCount = battleEffectCount;
        if (battleEffectCount >= 19.0f)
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
        Pointer<int> intVector(frame + 0x50);
        World &w = world();
        GetMenuIconPos(w.battleMenuCursor, intVector);
        Float x = w.sysCur.x;
        w.sysCur.x = x + (Float(intVector[0] - 44) - x) / 4.0f;
        Float y = w.sysCur.y;
        w.sysCur.y = y + (Float(intVector[1]) - y) / 4.0f;
        GetMenuModeMax();
        BtlMenuMekeIconInfo(values, w.menuMode);
        Pointer<MenuIconInfo> menuIconInfo = GetMenuIconInfo(values[w.battleMenuCursor]);
        int mesId = *AddressOf(menuIconInfo, gap024[0]).as<int16_t>();
        if (w.battleMenuCursor == 4)
        {
            int nowGetGameFlagForBtlMenu = NowGetGameFlagForBtlMenu(w.menuMode);
            switch (nowGetGameFlagForBtlMenu)
            {
            case 0:
            {
                int n = *Pointer<int16_t>(0x2a202c);
                intVector[2] = *Pointer<uint32_t>(0x2a2028);
                *Pointer<uint16_t>(frame + 0x58 + 4) = n;
                Pointer<int16_t> words((GetEscapeDngFlag() << 1) + bytes.address);
                mesId = int16_t(words[44]);
                break;
            }
            case 1:
                mesId = 17;
                break;
            case 2:
                mesId = 19;
                break;
            case 10:
                mesId = 18;
                break;
            case 11:
                mesId = 29;
                break;
            }
        }
        if (commonMenuMes2().mesId != mesId)
            ClsMes_MakeMesWin(CommonMenuMes2, mesId);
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
        int battleMenuCursor = w.battleMenuCursor;
        DrawMenuWaku(NorMenuIcon->places[battleMenuCursor].x - 18.0f, NorMenuIcon->places[battleMenuCursor].y - 8.0f, menuIconInfo->iconWidth + 74, 34, 0, w.stayTexture, 128);
        int x2 = fptosi(w.sysCur.x);
        DrawMenuObjectVibe(x2, fptosi(w.sysCur.y), 1, 64);
    }

    // int ToFromSelect(int way): the icon bar going out to a screen (0) or back (1): each icon a quarter of the
    // way to its place (going out: off the left edge (-224, or -258 by the language) below the others, the chosen
    // one to its place from the table at 0x292FB0; back: its icon's place), snapping within 2 on each axis; 1 once
    // six are in place, -1 for a bad way.
    DC_FUNCTION(0x1f6f60, "ToFromSelect__Fi", int, ToFromSelect, (int way))
    {
        Frame<0xf0> frame;
        Pointer<uint32_t> values(frame + 0xa0);
        Pointer<int> intVector(frame + 0xe8);
        World &w = world();
        if (way < 0 || way >= 2)
            return -1;
        copyBlock(values, 0x292fb0 /* "F" */, 64, 16);
        Float f = -224.0f;
        if (w.menuLanguage > 0)
            f = -258.0f;
        int flag = 0;
        int i = 0;
        for (int place = 0; turn(place < GetMenuModeMax()); place++)
        {
            int i2 = 0;
            if (way)
                GetMenuIconPos(place, intVector);
            else if (place == w.battleMenuCursor)
            {
                intVector[0] = *Pointer<uint32_t>(place * 8 + (frame + 0) + 160);
                intVector[1] = *Pointer<uint32_t>(place * 8 + (frame + 0) + 164);
            }
            else
            {
                intVector[0] = fptosi(f);
                intVector[1] = place * 40 + 72;
            }
            Float x = NorMenuIcon->places[place].x;
            Float f2 = Float(intVector[0]) - x;
            Float y = Float(intVector[1]) - NorMenuIcon->places[place].y;
            NorMenuIcon->places[place].x = x + f2 / 4.0f;
            NorMenuIcon->places[place].y += y / 4.0f;
            if (Float(abs(fptosi(f2))) < 2.0f)
            {
                NorMenuIcon->places[place].x = Float(intVector[0]);
                i2 = 1;
            }
            if (Float(abs(fptosi(y))) < 2.0f)
            {
                NorMenuIcon->places[place].y = Float(intVector[1]);
                i2++;
            }
            if (i2 >= 2)
                i++;
        }
        if (i >= 6)
            flag = 1;
        return flag;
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
                                        int count2 = 0;
                                        for (;;)
                                        {
                                            if (count2 >= int8_t(uint8_t(w.menuCharaRing.count)))
                                                goto L1;
                                            loopTurned();
                                            // The slot on top (place 0): its character joins unless past the party, dead or marked.
                                            if (!SysChara[count2].slot)
                                            {
                                                int chara4 = SysChara[count2].chara;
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
                                            count2++;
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
                    Pointer<ReadBGRequest> readBGFile = GetReadBGFile(0);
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
                    w.battleMenuAlphabetTexture = CTextureManager_GetTexture2(TexManager, 0x29d798 /* "alphabet" */, w.itemMenuTexBlock).address;
                    w.battleMenuHiraTexture = CTextureManager_GetTexture2(TexManager, 0x29d7a8 /* "hira" */, w.itemMenuTexBlock).address;
                    w.battleMenuKataTexture = CTextureManager_GetTexture2(TexManager, 0x29d7b0 /* "kata" */, w.itemMenuTexBlock).address;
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
                Float frame2 = w.menuCharaRing.frame + 1.0f;
                w.menuCharaRing.frame = frame2;
                if (frame2 > 20.0f && toFromSelect == 1)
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
                Float frame2 = w.menuCharaRing.frame + 1.0f;
                w.menuCharaRing.frame = frame2;
                if (frame2 >= 21.0f)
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
                            int mesId = chara2 + 30;
                            if (w.menuUserStatus->partySize - 1 < chara2)
                                mesId = 39;
                            if (commonMenuMes2().mesId != mesId)
                                ClsMes_MakeMesWin(CommonMenuMes2, mesId);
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
    DC_FUNCTION(0x1f5420, "DrawSelCharaStatus__Fffiiiiii", void, DrawSelCharaStatus, (Float x, Float y, int chara2, int alpha, int a4, int wait, int a6, int a7))
    {
        Frame<0x200> frame;
        Pointer<ScreenRect> screenRect(frame + 0x90);
        Pointer<WeaponHave> weaponHave(frame + 0xa0);
        Pointer<uint32_t> values(frame + 0x1e8);
        Pointer<int> u(frame + 0x1f8);
        Pointer<int> value(frame + 0x1fc);
        World &w = world();
        int x2 = fptosi(x - 144.0f);
        Float f = 1.0f + y;
        int n = fptosi(f - 24.0f);
        Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, 0x29d4d8 /* "charastb" */, -1);
        DrawMenu2DSprite(texture, Rect(x2, n - 1, 256, 136), Rect(0, 0, 256, 136), alpha);
        copyBytes(screenRect, 0x292e90, 16);
        DrawMenuNumber(w.menuUserStatus->defense[chara2], x2 + 94, n + 114, texture, screenRect, 1, alpha);
        int n2 = fptosi(x - 132.0f);
        DngComStatus(n2, fptosi(10.0f + y), chara2, alpha);
        int n3 = fptosi(x - 110.0f);
        int y2 = fptosi(f - 18.0f);
        copyBytes(values, 0x292ea0, 12);
        values[0] = w.battleMenuAlphabetTexture;
        values[1] = w.battleMenuKataTexture;
        values[2] = w.battleMenuHiraTexture;
        CharaSelectNameDraw2(n3, y2, CSaveData_GetCharaName(w.menuSaveData, chara2), values, alpha);
        int n4 = fptosi(x - 118.0f - 12.0f);
        int n5 = fptosi(70.0f + y);
        // The equipped weapon: the status + 0x450C + chara x 0xAA8 + its slot (+ 0x4340) x 248.
        Pointer<CDngStatusData> menuUserStatus = w.menuUserStatus;
        int weaponSlots = menuUserStatus->weaponSlots[chara2];
        if (int(AddressOf(menuUserStatus, charaWeapons[chara2].weapons[weaponSlots]).address))
        {
            Pointer<CTexture> retCTex = RetCTex(menuUserStatus->charaWeapons[chara2].weapons[weaponSlots].weaponId, u, value);
            if (retCTex)
            {
                WeaponAllValueSet(AddressOf(menuUserStatus, charaWeapons[chara2].weapons[weaponSlots]), weaponHave, 0);
                DrawMenu2DSprite(retCTex, Rect(n4 + 2, n5 + 2, 32, 32), Rect(*u, *value, 32, 32), alpha);
                DrawMenuNumber(weaponHave->attack, n4 + 32, n5 + 20, texture, screenRect, 1, alpha);
            }
        }
        // Two places worked out and dropped (as in the original), then the message's.
        fptosi(x - 34.0f);
        fptosi(64.0f + y);
        int x3 = fptosi(x - 40.0f);
        CharaStatusMsgDraw(x3, fptosi(68.0f + y), chara2, 1, alpha);
    }

    // void InitMenuChara(...): the main menu's character select set up: its turn step (menuTurnStep), the window.
    DC_FUNCTION(0x1f72e0, "InitMenuChara__FP1", void, InitMenuChara, (int dest))
    {
        World &w = world();
        StartReadBG();
        LoadFileBGMenuData(0x29d748 /* "charatex.img" */, dest);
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
        int chara3 = 0;
        for (;;)
        {
            int count2 = w.menuCharaRing.count;
            if (chara3 >= count2)
                break;
            loopTurned();
            SysChara[chara3].slot = chara3 - chara2;
            SysChara[chara3].chara = chara3;
            SysChara[chara3].x = 0.0f;
            SysChara[chara3].y = 0.0f;
            int slot = SysChara[chara3].slot;
            if (slot < 0)
                SysChara[chara3].slot = count2 + slot;
            chara3++;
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
        Pointer<CTexture> charaFaceTexture;
        int x, h, y, n, state;
        Pointer<CDngStatusData> menuUserStatus;
        if (world().itemMenuModelBuilt)
        {
            int n2 = 128;
            int n3 = 128;
            switch (world().menuCharaRing.state)
            {
            case 1:
                n2 = fptosi(10.0f * world().menuCharaRing.frame);
                n3 = n2;
                break;
            case 2:
                n2 = fptosi(128.0f - 12.0f * world().menuCharaRing.frame);
                n3 = n2;
                break;
            case 4:
            case 5:
            {
                int wait = world().menuCharaRing.wait;
                n2 = 128 - wait * 3;
                n3 = 128 - wait * 10;
                break;
            }
            }
            if (n3 >= 129)
                n3 = 128;
            if (n3 < 0)
                n3 = 0;
            if (n2 < 0)
                n2 = 0;
            MenuTextureReload(world().itemMenuTexBlock);
            gsAlphaFields.as<GsAlphaReg>()->value = *mgAlpha;
            gsAlphaFields->blend &= -4;
            gsAlphaFields->blend = (gsAlphaFields->blend & -13) | 8;
            gsAlphaFields->blend &= -49;
            gsAlphaFields->blend = (gsAlphaFields->blend & -193) | 64;
            MGSetGsALPHA(gsAlphaFields);
            *intRect2 = {0, 0, 128, 128};
            *intRect = {298, 50, 280, 280};
            Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, 0x29d7e0 /* "dgring" */, -1);
            int n4 = n3 * 7;
            DrawMenu2DSprite(texture, intRect, intRect2, (n4 * 20) >> 7);
            MGSetGsALPHA(0);
            switch (world().menuCharaRing.state)
            {
            case 1:
                for (int count2 = 0; turn(count2 < world().menuCharaRing.count); count2++)
                {
                    Float frame2 = world().menuCharaRing.frame;
                    Float menuCharaSelectX = world().menuCharaSelectX / 20.0f * frame2;
                    Float menuSixthTurn = world().menuSixthTurn;
                    Float slot = 3.1415927f + (menuSixthTurn * (Float(SysChara[count2].slot) - 1.0f) + menuSixthTurn / 20.0f * frame2);
                    SysChara[count2].x = menuCharaSelectX * cosf(slot);
                    SysChara[count2].y = menuCharaSelectX * sinf(slot);
                }
                break;
            case 3:
                for (int count2 = 0; turn(count2 < world().menuCharaRing.count); count2++)
                {
                    Float menuCharaSelectX = world().menuCharaSelectX;
                    Float f = 3.1415927f + (world().menuSixthTurn * Float(SysChara[count2].slot) + world().menuTurnStep * world().menuCharaRing.frame);
                    uint64_t cos2 = cos(fptodp(f));
                    SysChara[count2].x = dptofp(dpmul(fptodp(menuCharaSelectX), cos2));
                    uint64_t sin2 = sin(fptodp(f));
                    SysChara[count2].y = dptofp(dpmul(fptodp(menuCharaSelectX), sin2));
                }
                break;
            case 4:
            case 5:
                world().menuCharaSelectX += Float(world().menuCharaRing.wait);
                for (int count2 = 0; turn(count2 < world().menuCharaRing.count); count2++)
                {
                    Float menuCharaSelectX = world().menuCharaSelectX;
                    Float f = 3.1415927f + (world().menuSixthTurn * Float(SysChara[count2].slot) + world().menuTurnStep * Float(world().menuCharaRing.wait));
                    uint64_t cos2 = cos(fptodp(f));
                    SysChara[count2].x = dptofp(dpmul(fptodp(menuCharaSelectX), cos2));
                    uint64_t sin2 = sin(fptodp(f));
                    SysChara[count2].y = dptofp(dpmul(fptodp(menuCharaSelectX), sin2));
                }
                break;
            }
            int chara2 = 0;
            for (;;)
            {
                int count2 = world().menuCharaRing.count;
                if (chara2 >= count2)
                    break;
                loopTurned();
                Float x2 = 394.0f + SysChara[chara2].x;
                Float x3 = x2;
                Float y2 = 120.0f + SysChara[chara2].y;
                Float h2 = 90.0f;
                int wait = n2;
                int n5 = n2;
                int alpha = 0;
                Float menuTurnStep = world().menuTurnStep;
                if ((menuTurnStep > 0.0f && count2 - 1 == SysChara[chara2].slot) || (menuTurnStep < 0.0f && SysChara[chara2].slot == 1))
                {
                    Float frame2 = world().menuCharaRing.frame;
                    Float f = 0.6666667f * frame2;
                    x3 = x2 - f;
                    h2 = 90.0f + f;
                    alpha = fptosi(128.0f * frame2 / 21.0f);
                    n5 = 128 - alpha;
                }
                if (!SysChara[chara2].slot)
                {
                    Float frame2 = world().menuCharaRing.frame;
                    x3 = x2 + 0.6666667f * (frame2 - 20.0f - 1.0f);
                    Float f = 0.6666667f * frame2;
                    h2 = 106.0f - f;
                    n5 = fptosi(Float(n2) * frame2 / 21.0f);
                    if (0.0f == menuTurnStep)
                    {
                        wait = 128;
                        alpha = 128;
                    }
                    else if (world().menuCharaRing.state == 3)
                        alpha = fptosi(128.0f - 10.0f * frame2);
                    int state2 = world().menuCharaRing.state;
                    if (state2 == 2 || state2 == 1 || state2 == 4 || state2 == 5)
                    {
                        h2 += f;
                        x3 -= f;
                        n5 = 0;
                        wait = n2;
                        alpha = n2;
                    }
                }
                if (chara2 < world().menuUserStatus->partySize)
                {
                    Float f = 23.0f + x2;
                    Float f2 = 86.0f + y2;
                    if (n5 >= 129)
                        n5 = 128;
                    if (n5 < 0)
                        n5 = 0;
                    int n6 = fptosi(f);
                    DrawOtherCharaStatus(n6, fptosi(f2), chara2, n5);
                    Float x4 = 394.0f + SysChara[chara2].x - 29.0f;
                    Float y3 = 120.0f + SysChara[chara2].y - 3.0f;
                    if (alpha >= 129)
                        alpha = 128;
                    if (alpha < 0)
                        alpha = 0;
                    if (x4 < -300.0f || Float(650) < x4 || y2 < -130.0f || 448.0f < y2)
                        goto L1;
                    MenuTextureReload(world().itemMenuTexBlock);
                    int n7 = fptosi(h2);
                    int n8 = fptosi(x3);
                    DrawSelCharaStatus(x4, y3, chara2, alpha, n7, wait, n8, fptosi(y2));
                }
                MenuTextureReload(world().itemMenuTexBlock);
                charaFaceTexture = world().charaFaceTexture;
                x = 0;
                h = 106;
                y = chara2 * 106;
                if (chara2 >= 3)
                {
                    x = 106;
                    y = (chara2 - 3) * 106;
                }
                n = 128;
                menuUserStatus = world().menuUserStatus;
                if (menuUserStatus->hp[chara2] <= 0 || menuUserStatus->statusErrors[chara2] & 2)
                    n = 80;
                if (chara2 >= menuUserStatus->partySize)
                {
                    charaFaceTexture = world().menuNoCharaTexture;
                    if (!SysChara[chara2].slot)
                    {
                        charaFaceTexture = CTextureManager_GetTexture2(TexManager, 0x29d7e8 /* "nonchara2" */, -1);
                        y = 12;
                        x = 12;
                        h = 106;
                    }
                    else
                    {
                        y = 19;
                        x = 19;
                        h = 90;
                        h2 -= 1.0f;
                    }
                    n = 128;
                }
                if (wait >= 129)
                    wait = 128;
                if (wait < 0)
                    wait = 0;
                state = world().menuCharaRing.state;
                if (state == 5 || state == 4)
                {
                    wait = 128 - (world().menuCharaRing.wait << 1);
                    if (wait < 0)
                        wait = 0;
                }
                if (0.0f < x3 && x3 < 640.0f && 0.0f < y2 && y2 < 448.0f)
                {
                    *intRect4 = {x, y, h, h};
                    *intRect3 = {fptosi(x3), fptosi(y2), fptosi(h2), fptosi(h2)};
                    int n6 = n & 255;
                    DrawMenu2DSprite2(charaFaceTexture, intRect3, intRect4, n6, n6, n6, wait);
                }
            L1:
                chara2++;
            }
            commonMenuMes1().anchorMode = -1;
            commonMenuMes1().fitToText = 0;
            int state2 = world().menuCharaRing.state;
            if (state2 != 5 && state2 != 4 && state2 != 2 && state2 != 1)
            {
                if (state2 != 6)
                {
                    Float cosf2 = cosf(3.1415927f);
                    Float x2 = 394.0f + world().menuCharaSelectX * cosf2 - 184.0f;
                    Float sinf2 = sinf(3.1415927f);
                    Float y2 = 120.0f + world().menuCharaSelectX * sinf2 - 26.0f;
                    int w = 258;
                    int n5 = 60;
                    int i;
                    for (i = 0; turn(i < 6); i++)
                    {
                        if (!SysChara[i].slot)
                            break;
                    }
                    if (SysChara[i].chara >= world().menuUserStatus->partySize)
                    {
                        n5 = 160;
                        uint64_t cos2 = cos(fptodp(3.1415927f));
                        uint64_t dpmul2 = dpmul(fptodp(world().menuCharaSelectX), cos2);
                        x2 = dptofp(dpsub(dpadd(litodp(394), dpmul2), 0x403e000000000000));
                        w = 110;
                    }
                    Float x3 = world().sysCur.x;
                    Float x4 = x3 + (Float(n5) - x3) / 4.0f;
                    world().sysCur.x = x4;
                    int x5 = fptosi(x4);
                    DrawMenuWaku(x2, y2, w, 130, 1, world().stayTexture, 128);
                    DrawMenuObjectVibe(x5, fptosi(world().sysCur.y), 1, 64);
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
    DC_FUNCTION(0x1f4160, "BtlMenuMekeIconInfo__FPii", void, BtlMenuMekeIconInfo, (Pointer<int> out, int menuMode))
    {
        World &w = world();
        int menuModeMax = GetMenuModeMax();
        for (int i = 0; turn(i < menuModeMax); i++)
            out[i] = int16_t(BtlDrawTbl[i + w.menuMode * 8]);
        int menuMode2 = w.menuMode;
        if (!menuMode2)
            return;
        int nowGetGameFlagForBtlMenu = NowGetGameFlagForBtlMenu(menuMode2);
        int n = 0;
        switch (nowGetGameFlagForBtlMenu)
        {
        case 1:
            n = 8;
            break;
        case 2:
            n = 12;
            break;
        case 10:
        case 11:
            n = 9;
            break;
        }
        out[4] = n;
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
        int battleMenuFlag = w.battleMenuFlag + 1;
        if (uint32_t(battleMenuFlag) < 30)
        {
            jumpTable();
            switch (battleMenuFlag)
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
            Pointer<ReadBGRequest> readBGFile = GetReadBGFile(0);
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
    DC_FUNCTION(0x20b5d0, "SetBuffInfo__10MenuClsMesFPs", void, MenuClsMes_SetBuffInfo, (Pointer<MenuClsMes> self, Pointer<int16_t> packFile))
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
        for (int number = 0; turn(number < 8); number++)
            clsMes->numbers[number] = 0;
        clsMes->number = 0;
        clsMes->numberSigned = 0;
        clsMes->numberZero = 1;
        clsMes->numberNarrow = 0;
        clsMes->extraW = -1;
        clsMes->extraH = -1;
        clsMes->cursorLine = -1;
        clsMes->cursorY = 0;
        clsMes->cursorOnly = 0;
        for (int line = 0; turn(line < 10); line++)
        {
            clsMes->lines[line].x = -1;
            clsMes->lines[line].y = -1;
        }
        self->clsMes->glyphBuf = Pointer<char>(self->glyphBuf);
        ClsMes_SetBuff_system(self->clsMes, w.systemMesEntry);
        ClsMes_SetBuff(self->clsMes, packFile);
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
        int flag = 0;
        if (CDngStatusData_SearchItemIndexNo(w.menuUserStatus, 175) >= 0)
            flag = 1;
        if (CMonstorUnit_GetMonstorNum(w.nowMonstorUnit) <= 0)
            return 2;
        return flag;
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
    DC_FUNCTION(0x1f4870, "DrawOtherCharaStatus__Fiiii", void, DrawOtherCharaStatus, (int a0, int a1, int charaWeapon, int a3))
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
        Float hp = Float(menuUserStatus->hp[charaWeapon]);
        Float hpMax = Float(menuUserStatus->hpMax[charaWeapon]);
        if (hpMax < 1.0f)
            hpMax = 1.0f;
        int weaponSlots = menuUserStatus->weaponSlots[charaWeapon];
        if (int(AddressOf(menuUserStatus, charaWeapons[charaWeapon].weapons[weaponSlots]).address))
        {
            Float whp = menuUserStatus->charaWeapons[charaWeapon].weapons[weaponSlots].whp;
            Float maxWhp = Float(menuUserStatus->charaWeapons[charaWeapon].weapons[weaponSlots].maxWhp);
            if (maxWhp < 1.0f)
                maxWhp = 1.0f;
            int water = fptosi(menuUserStatus->water[charaWeapon]);
            int waterMax = fptosi(menuUserStatus->waterMax[charaWeapon]);
            copyBytes(values, 0x292e50, 16);
            values[0] = hp.bits;
            values[1] = hpMax.bits;
            values[2] = whp.bits;
            values[3] = maxWhp.bits;
            MGFillBox(Rect((n - 3) << 4, ((i - 2) >> 1) << 4, 928, 48), 20, 20, 20, a3 & 255);
            int n2 = fptosi(52.0f * hp / hpMax);
            int x = n << 4;
            intRect2->x = x;
            int y = (i >> 1) << 4;
            intRect2->y = y;
            intRect2->w = 832;
            intRect2->h = 32;
            MGFillBox(intRect2, 79, 79, 79, a3 & 255);
            *intRect = {x, y, n2 << 4, 32};
            int n3 = 77;
            int n4 = 231;
            int n5 = 165;
            if (15.6f >= Float(n2))
            {
                n3 = 214;
                n4 = 118;
                n5 = 234;
            }
            MGFillBox(intRect, n3 & 255, n4 & 255, n5 & 255, a3 & 255);
            MGFillBox(Rect((n + 1) << 4, ((i + 4) >> 1) << 4, 928, 48), 20, 20, 20, a3 & 255);
            Float f = 52.0f * whp / maxWhp;
            fptosi(f);
            int x2 = (n + 4) << 4;
            intRect3->x = x2;
            int y2 = ((i + 6) >> 1) << 4;
            intRect3->y = y2;
            intRect3->w = 832;
            intRect3->h = 32;
            MGFillBox(intRect3, 79, 79, 79, a3 & 255);
            MGFillBox(Rect(x2, y2, fptosi(f) << 4, 32), 255, 177, 73, a3 & 255);
            MGFillBox(Rect((n + 5) << 4, ((i + 10) >> 1) << 4, 928, 64), 20, 20, 20, a3 & 255);
            int x3 = (n + 8) << 4;
            intRect4->x = x3;
            int y3 = ((i + 12) >> 1) << 4;
            intRect4->y = y3;
            intRect4->w = 832;
            intRect4->h = 32;
            MGFillBox(intRect4, 79, 79, 79, a3 & 255);
            MGFillBox(Rect(x3, y3, (water * 52 / waterMax) << 4, 32), 200, 239, 242, a3 & 255);
        }
    }

    // void DngComStatus(int, int, int, int): the character's status drawn in the main menu.
    DC_FUNCTION(0x1f4d00, "DngComStatus__Fiiii", void, DngComStatus, (int r4, int a1, int charaWeapon, int alpha))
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
        argSpills->r4 = r4;
        int y = a1;
        Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, 0x29d4d8 /* "charastb" */, -1);
        int r = argSpills->r4 - 6;
        copyBytes(values, 0x2a2030, 8);
        Pointer<CDngStatusData> menuUserStatus = world().menuUserStatus;
        Float gauges = Float(menuUserStatus->hp[charaWeapon]);
        Float gauges2 = Float(menuUserStatus->hpMax[charaWeapon]);
        if (gauges2 < 1.0f)
            gauges2 = 32.0f;
        int weaponSlots = menuUserStatus->weaponSlots[charaWeapon];
        if (!int(AddressOf(menuUserStatus, charaWeapons[charaWeapon].weapons[weaponSlots]).address))
            return;
        Float whp = menuUserStatus->charaWeapons[charaWeapon].weapons[weaponSlots].whp;
        Float gauges3 = Float(menuUserStatus->charaWeapons[charaWeapon].weapons[weaponSlots].maxWhp);
        if (gauges3 < 1.0f)
            gauges3 = 32.0f;
        copyBytes(AddressOf(argSpills, r5), 0x292e60, 16);
        dngComStatusFrame->gauges[0] = gauges;
        dngComStatusFrame->gauges[1] = gauges2;
        dngComStatusFrame->gauges[2] = whp;
        dngComStatusFrame->gauges[3] = gauges3;
        copyBytes(AddressOf(dngComStatusFrame, gaugeScales[0]), 0x2a2038, 8);
        uint64_t dword10 = dngComStatusInit().dword10;
        copyBytes(AddressOf(argSpills, r9), 0x292e70, 16);
        *value = dword10;
        copyBytes(AddressOf(dngComStatusFrame, colourSteps[0]), 0x2a2040, 8);
        dngComStatusFrame->gaugeY = 80;
        int i = y & 1;
        if (y < 0 && i)
            i -= 2;
        if (!i)
            y--;
        for (int colourStep = 0; turn(colourStep < 2); colourStep++)
        {
            dngComStatusFrame->pairOffset = colourStep << 3;
            int pairOffset = dngComStatusFrame->pairOffset;
            int w = fptosi(148.0f * asFloat(*Pointer<uint32_t>(pairOffset + bytes.address + 260)) / dngComStatusFrame->gaugeScales[colourStep]);
            DrawMenu2DSprite(texture, Rect(r + 16, y + 5, 4, 15), Rect(16, 176, 4, 16), alpha);
            DrawMenu2DSprite(texture, Rect(r + 20, y + 5, w, 15), Rect(20, 176, 4, 16), alpha);
            DrawMenu2DSprite(texture, Rect(r + 19 + w, y + 5, 4, 15), Rect(24, 176, 4, 16), alpha);
            dngComStatusFrame->gauge = dngComStatusFrame->pairOffset + bytes.address + 256;
            dngComStatusFrame->barWidth = fptosi(Float(w) * Element(DngComStatusFrame, gauges, dngComStatusFrame->gauge) / asFloat(*Pointer<uint32_t>(pairOffset + bytes.address + 260)));
            if (!colourStep)
            {
                if (gauges < 0.3f * gauges2)
                    dngComStatusFrame->colourSteps[colourStep]++;
                if (gauges < 0.15f * gauges2)
                    dngComStatusFrame->colourSteps[colourStep]++;
            }
            memcpy(spriteRgba, GetGradationColorInfo2(dngComStatusFrame->colourSteps[colourStep]), 16);
            spriteRgba4->alpha = alpha;
            spriteRgba3->alpha = alpha;
            spriteRgba2->alpha = alpha;
            spriteRgba->alpha = alpha;
            DrawMenuColorGradation(Rect(r + 20, y + 6, dngComStatusFrame->barWidth, 6), spriteRgba, spriteRgba2, spriteRgba3, spriteRgba4);
            int whpBarLen;
            for (whpBarLen = r + 76 + w; turn(int(argSpills->r4 + 154) < whpBarLen); whpBarLen--)
            {
            }
            dngComStatusFrame->shown[0] = GetDispVolumeForFloat(Element(DngComStatusFrame, gauges, dngComStatusFrame->gauge));
            dngComStatusFrame->shown[1] = GetDispVolumeForFloat(asFloat(*Pointer<uint32_t>(pairOffset + bytes.address + 260)));
            DrawStatusNumberNowAndMax(AddressOf(dngComStatusFrame, shown[0]), whpBarLen, y + 6, 1, alpha);
            y += 16;
            dngComStatusFrame->gaugeY += 16;
        }
        int n = fptosi(world().menuUserStatus->waterMax[charaWeapon]) / 10;
        int x = r + 18;
        for (int i2 = 0; turn(i2 < n - 1); i2++)
        {
            DrawMenu2DSprite(texture, Rect(x, y + 5, 18, 19), Rect(34, 156, 18, 20), alpha);
            x += 18;
        }
        DrawMenu2DSprite(texture, Rect(x, y + 5, 24, 20), Rect(52, 156, 24, 20), alpha);
        int n2 = (alpha * 80) >> 7;
        int n3 = fptosi(world().menuUserStatus->water[charaWeapon]) / 10;
        for (int i2 = 0; turn(i2 < n3); i2++)
        {
            DrawMenu2DSprite(texture, Rect(r + 19 + i2 * 18, y, 16, 20), Rect(0, 136, 16, 20), n2);
        }
        int n4 = fptosi(world().menuUserStatus->water[charaWeapon]) % 10;
        if (!n4)
            return;
        DrawMenu2DSprite(texture, Rect(r + 19 + n3 * 18, y, 16, 20), Rect((3 - fptosi(Float(n4) / 2.5f)) << 4, 136, 16, 20), n2);
    }

    // int NowGetGameFlagForBtlMenu(int): a game flag for the menu.
    DC_FUNCTION(0x20bec0, "NowGetGameFlagForBtlMenu__Fi", int, NowGetGameFlagForBtlMenu, (int menuMode))
    {
        World &w = world();
        if (menuMode != 1 && menuMode != 5)
            return menuMode;
        if (w.edInterior == 1)
            return 2;
        if (w.menuUserStatus->gotItemEE)
            return menuMode;
        if (!CSaveData_QuestDungeon(w.saveDataPtr, 0, 0))
            return 11;
        if (!w.menuUserStatus->gotItemEE)
            return 10;
        return menuMode;
    }

    // int GetNowActiveCharaStatus(int): the active character's status (menuUserStatus' + 0x42C8).
    DC_FUNCTION(0x20dec0, "GetNowActiveCharaStatus__Fi", int, GetNowActiveCharaStatus, (int statusError))
    {
        Pointer<CDngStatusData> menuUserStatus = world().menuUserStatus;
        if (!menuUserStatus)
            return 0;
        return menuUserStatus->statusErrors[statusError];
    }

    // void SetNowCharaMotionNo(int): the menu character's motion set.
    DC_FUNCTION(0x20def0, "SetNowCharaMotionNo__Fi", void, SetNowCharaMotionNo, (int chara2))
    {
        Frame<0x40> frame;
        Pointer<uint8_t> bytes(frame + 0x0);
        Pointer<uint32_t> values(frame + 0x30);
        int nowActiveCharaStatus = GetNowActiveCharaStatus(chara2);
        Pointer<CDngStatusData> menuUserStatus = world().menuUserStatus;
        Float hpMax = Float(menuUserStatus->hpMax[chara2]);
        Float hp = Float(menuUserStatus->hp[chara2]);
        int motionNo = menuCharaFrame().motionNo;
        Float speed2 = motionStepSpeeds().speed2;
        copyBytes(values, 0x293a98, 8);
        values[2] = speed2.bits;
        int motionNo2 = motionNo;
        Float f = 0.3f * hpMax;
        if (hp >= f)
            motionNo2 = 0;
        if (nowActiveCharaStatus & 16 || nowActiveCharaStatus & 2 || hp < f)
            motionNo2 = 1;
        if (motionNo2 != motionNo)
        {
            menuCharaFrame().motionNo = motionNo2;
            menuCharaFrame().motionFlags = 0;
            menuCharaFrame().motionOverride = -1.0f;
            motionNo = motionNo2;
        }
        Pointer<MotionInfo> motionInfo = CCharacter_GetMotionInfo(MenuCharaFrame, motionNo);
        Pointer<int> words((GetNowMotionStepCnt(nowActiveCharaStatus) << 2) + bytes.address);
        motionInfo->step.bits = words[12];
    }

    // void DrawBtlMenuLRCursor(int, int, int, int): the menu's L / R cursor drawn.
    DC_FUNCTION(0x1f9f10, "DrawBtlMenuLRCursor__Fiiii", void, DrawBtlMenuLRCursor, (int x, int a1, int a2, int alpha))
    {
        Frame<0xa0> frame;
        Pointer<IntRect> intRect(frame + 0x70);
        World &w = world();
        int y = fptosi(Float(a1) + 4.0f * sinf(dptofp(dpdiv(dpmul(0x400921fb60000000, dpsub(litodp(w.cursorVibeCnt % 79), 0x4044000000000000)), 0x4044000000000000))));
        *intRect = {98, 20, 26, 24};
        DrawMenu2DSprite(w.perBrdTexture, Rect(x, y, intRect->w, intRect->h), intRect, alpha);
        intRect->x += intRect->w;
        DrawMenu2DSprite(w.perBrdTexture, Rect(x + a2, y, intRect->w, intRect->h), intRect, alpha);
    }

    // void MenuClsMes::Draw1(int, int, int): a menu message drawn.
    DC_FUNCTION(0x20b9e0, "Draw1__10MenuClsMesFiii", void, MenuClsMes_Draw1, (Pointer<MenuClsMes> self, int x, int y, int alpha))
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
        int mode = self->mode;
        if (mode != 2 && mode != 1)
            return;
        int statusFlags = self->statusFlags;
        if (!statusFlags)
            return;
        if (statusFlags == 1)
            return;
        int statusCount = self->statusCount;
        int y2 = y - statusCount * 10;
        DrawMenu2DSprite(w.perBrdTexture, Rect(x + 30, y2 - 23, 82, 23), Rect(128, 104, 82, 24), self->alpha);
        DrawMenu2DSprite(w.perBrdTexture, Rect(x - 36, y - 10, 32, 32), Rect(128, 128, 32, 32), self->alpha);
        *intRect = {32, 128, 32, 24};
        *intRect2 = {64, 128, 20, 24};
        *intRect3 = {120, 128, 8, 24};
        *intRect4 = {236, 80, 20, 20};
        uint32_t texture = CTextureManager_GetTexture2(TexManager, 0x29d4f8 /* "charaface" */, -1).address;
        for (int i = 1; turn(i < 14); i++)
        {
            if (i == 8)
                intRect4->x -= intRect4->w;
            if (self->statusFlags & (1 << (i & 31)))
            {
                if (IsWeaponOptionGoodOrBad(i))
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
                int i2 = i;
                if (i >= 8)
                    i2 = i - 7;
                if (i == 8 && i2 == 1)
                    i2++;
                if (i == 9 && i2 == 2)
                    i2--;
                intRect4->y = intRect4->h * (i2 - 1) + 80;
                DrawMenu2DSprite(w.perBrdTexture, Rect(x, y2, intRect->w, intRect->h), intRect, self->alpha);
                DrawMenu2DSprite(w.perBrdTexture, Rect(x + intRect->w, y2, 100, intRect2->h), intRect2, self->alpha);
                DrawMenu2DSprite(w.perBrdTexture, Rect(x + intRect->w + 100, y2, intRect3->w, intRect3->h), intRect3, self->alpha);
                DrawMenu2DSprite(texture, Rect(x + 2, y2 + 2, 20, 21), intRect4, self->alpha);
                y2 += intRect->h;
            }
        }
        MenuTextureReload(self->clsMes->fontTexture);
        int n = x + 11;
        int statusCount2 = self->statusCount;
        int y3 = y - statusCount2 * 10;
        int line = 0;
        for (;;)
        {
            if (line >= self->statusCount)
            {
                self->clsMes->alpha = self->alpha;
                ClsMes_DrawMesWin(self->clsMes);
                return;
            }
            loopTurned();
            Pointer<ClsMes> clsMes = self->clsMes;
            int mesLen_system = ClsMes_GetMesLen_system(clsMes, clsMes->textVars[line]);
            int x2 = n + 17 - mesLen_system * 5;
            Pointer<ClsMes> clsMes2 = self->clsMes;
            if (line >= 0 && line < 10)
            {
                clsMes2->lines[line].x = x2;
                clsMes2->lines[line].y = y3;
            }
            line++;
            y3 += intRect->h;
        }
    }

    // void InitMenuMesSet(int, short *): the menu's message set up.
    DC_FUNCTION(0x22c140, "InitMenuMesSet__FiPs", void, InitMenuMesSet, (int a0, Pointer<int16_t> packFile))
    {
        World &w = world();
        commonMenuMes1().glyphBuf = MesWinTexBuff_01.as<char>();
        commonMenuMes2().glyphBuf = MesWinTexBuff_02.as<char>();
        commonMenuMes3().glyphBuf = MesWinTexBuff_11.as<char>();
        atoraNameMes().glyphBuf = MesWinTexBuff_12.as<char>();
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
        for (int number = 0; turn(number < 8); number++)
            CommonMenuMes1->numbers[number] = 0;
        commonMenuMes1().number = 0;
        commonMenuMes1().numberSigned = 0;
        commonMenuMes1().numberZero = 1;
        commonMenuMes1().numberNarrow = 0;
        commonMenuMes1().extraW = -1;
        commonMenuMes1().extraH = -1;
        commonMenuMes1().cursorLine = -1;
        commonMenuMes1().cursorY = 0;
        commonMenuMes1().cursorOnly = 0;
        for (int line = 0; turn(line < 10); line++)
        {
            CommonMenuMes1->lines[line].x = -1;
            CommonMenuMes1->lines[line].y = -1;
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
        for (int number = 0; turn(number < 8); number++)
            CommonMenuMes2->numbers[number] = 0;
        commonMenuMes2().number = 0;
        commonMenuMes2().numberSigned = 0;
        commonMenuMes2().numberZero = 1;
        commonMenuMes2().numberNarrow = 0;
        commonMenuMes2().extraW = -1;
        commonMenuMes2().extraH = -1;
        commonMenuMes2().cursorLine = -1;
        commonMenuMes2().cursorY = 0;
        commonMenuMes2().cursorOnly = 0;
        for (int line = 0; turn(line < 10); line++)
        {
            CommonMenuMes2->lines[line].x = -1;
            CommonMenuMes2->lines[line].y = -1;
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
        for (int number = 0; turn(number < 8); number++)
            CommonMenuMes3->numbers[number] = 0;
        commonMenuMes3().number = 0;
        commonMenuMes3().numberSigned = 0;
        commonMenuMes3().numberZero = 1;
        commonMenuMes3().numberNarrow = 0;
        commonMenuMes3().extraW = -1;
        commonMenuMes3().extraH = -1;
        commonMenuMes3().cursorLine = -1;
        commonMenuMes3().cursorY = 0;
        commonMenuMes3().cursorOnly = 0;
        for (int line = 0; turn(line < 10); line++)
        {
            CommonMenuMes3->lines[line].x = -1;
            CommonMenuMes3->lines[line].y = -1;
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
        for (int number = 0; turn(number < 8); number++)
            AtoraNameMes->numbers[number] = 0;
        atoraNameMes().number = 0;
        atoraNameMes().numberSigned = 0;
        atoraNameMes().numberZero = 1;
        atoraNameMes().numberNarrow = 0;
        atoraNameMes().extraW = -1;
        atoraNameMes().extraH = -1;
        atoraNameMes().cursorLine = -1;
        atoraNameMes().cursorY = 0;
        atoraNameMes().cursorOnly = 0;
        for (int line = 0; turn(line < 10); line++)
        {
            AtoraNameMes->lines[line].x = -1;
            AtoraNameMes->lines[line].y = -1;
        }
        commonMenuMes1().fontTexture = 26;
        commonMenuMes2().fontTexture = 26;
        commonMenuMes3().fontTexture = 26;
        atoraNameMes().fontTexture = 26;
        ClsMes_SetBuff(CommonMenuMes1, packFile);
        ClsMes_SetBuff(CommonMenuMes2, packFile);
        ClsMes_SetBuff(CommonMenuMes3, packFile);
        ClsMes_SetBuff(AtoraNameMes, packFile);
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
    DC_FUNCTION(0x20dd60, "DngWeaponEquipModelBuild__FiiP1", void, DngWeaponEquipModelBuild, (int weaponSlot, int menuWeaponModel, int menuModelBuffer))
    {
        CTextureManager_DeleteTextureBlock(TexManager, menuWeaponModel);
        Pointer<MenuWeaponModelSlot> menuWeaponModelData(GetMenuWeaponModelData(0));
        Pointer<MenuWeaponModelSlot> menuWeaponModelData2(GetMenuWeaponModelData(1));
        int n = 0;
        Pointer<CDngStatusData> dunStatus = world().dunStatus;
        if (dunStatus)
            n = dunStatus->charaWeapons[weaponSlot].weapons[dunStatus->weaponSlots[weaponSlot]].weaponId - GetDefaultWeaponNo(weaponSlot);
        Pointer<MenuWeaponModelSlot> menuWeaponModelData3(GetMenuWeaponModelData(n));
        if (!menuWeaponModelData3)
            menuWeaponModelData3 = menuWeaponModelData2;
        else if (!menuWeaponModelData3->model)
            menuWeaponModelData3->model = menuWeaponModelData2->model;
        LoadWeapon2(menuWeaponModelData->model, menuWeaponModelData2->model, menuWeaponModelData3->model, weaponSlot, 1);
        MenuWeaponEffectSet(1);
    }

    // int BtlMenuBufferSet(int): the battle menu's buffer, in the read buffer.
    DC_FUNCTION(0x22bbb0, "BtlMenuBufferSet__Fi", int, BtlMenuBufferSet, (int initArg))
    {
        if (initArg == 1)
            return edMenuBuffer().base + (edMenuBuffer().used << 4);
        if (initArg)
            return 0;
        return world().readBuffer;
    }

    // void DrawMenu2DSprite(CTexture *, CRect<int>, CRect<int>, int): a menu sprite (its alpha).
    DC_FUNCTION(0x22cf20, "DrawMenu2DSprite__FP8CTexture8CRect<i>8CRect<i>i", void, DrawMenu2DSprite, (Pointer<CTexture> texture, Pointer<IntRect> intRect, Pointer<IntRect> intRect2, int alpha))
    {
        Frame<0x50> frame;
        Pointer<IntRect> intRect3(frame + 0x30);
        Pointer<IntRect> intRect4(frame + 0x40);
        *intRect3 = *intRect;
        *intRect4 = *intRect2;
        set2DSprite3(GetVif1Packet(), texture, intRect3, intRect4, alpha & 255);
    }

    // void DrawMenu2DSprite(CTexture *, CRect<int>, CRect<int>, unsigned char, unsigned char, unsigned char, int): a
    // menu sprite (its colour).
    DC_FUNCTION(0x22cf90, "DrawMenu2DSprite__FP8CTexture8CRect<i>8CRect<i>UcUcUci", void, DrawMenu2DSprite2, (Pointer<CTexture> texture, Pointer<IntRect> intRect, Pointer<IntRect> intRect2, int cellValue, int cellValue2, int blue, int alpha))
    {
        Frame<0x80> frame;
        Pointer<IntRect> intRect3(frame + 0x60);
        Pointer<IntRect> intRect4(frame + 0x70);
        *intRect3 = *intRect;
        *intRect4 = *intRect2;
        set2DSprite6(GetVif1Packet(), texture, intRect3, intRect4, cellValue, cellValue2, blue, alpha & 255);
    }

    // void DrawMenu2DSprite(CTexture *, CRect<int>, CRect<int>, spRGBA *, spRGBA *, spRGBA *, spRGBA *): a menu sprite
    // (its corners' colours).
    DC_FUNCTION(0x22d030, "DrawMenu2DSprite__FP8CTexture8CRect<i>8CRect<i>P6spRGBAP6spRGBAP6spRGBAP6spRGBA", void, DrawMenu2DSprite3, (Pointer<CTexture> texture, Pointer<IntRect> intRect, Pointer<IntRect> intRect2, Pointer<SpriteRgba> spriteRgba, Pointer<SpriteRgba> spriteRgba2, Pointer<SpriteRgba> spriteRgba3, Pointer<SpriteRgba> spriteRgba4))
    {
        Frame<0x90> frame;
        Pointer<IntRect> intRect3(frame + 0x70);
        Pointer<IntRect> intRect4(frame + 0x80);
        *intRect3 = *intRect;
        *intRect4 = *intRect2;
        set2DSprite7(GetVif1Packet(), texture, intRect3, intRect4, spriteRgba, spriteRgba2, spriteRgba3, spriteRgba4, 1);
    }

    // void FadeTexX(int, int, int, int, char *, int): a texture drawn fading in along x (the menus' titles), by
    // sprites.
    DC_FUNCTION(0x22d9f0, "FadeTexX__FiiiiPci", void, FadeTexX, (int w, int w2, int x, int w3, Pointer<char> name, int a5))
    {
        Frame<0x170> frame;
        Pointer<CTexture> texture2(frame + 0x90);
        Pointer<IntRect> intRect(frame + 0x150);
        Pointer<GsTexaReg> gsTexaReg(frame + 0x160);
        Pointer<SpriteRgba> spriteRgba(frame + 0x168);
        Pointer<SpriteRgba> spriteRgba2(frame + 0x16c);
        Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, name, -1);
        texture2->group = uint16_t(texture->group);
        texture2->width = uint16_t(texture->width);
        texture2->height = uint16_t(texture->height);
        texture2->kind = uint16_t(texture->kind);
        copyBlock(AddressOf(texture2, name), AddressOf(texture, name), 32, 8);
        texture2->tex0 = texture->tex0;
        texture2->tex1 = texture->tex1;
        texture2->pixels = texture->pixels;
        texture2->pixels1 = texture->pixels1;
        texture2->pixels2 = texture->pixels2;
        texture2->pixels3 = texture->pixels3;
        texture2->palette = texture->palette;
        texture2->preSwizzled = texture->preSwizzled;
        if (!texture2.address)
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
        if (w2)
        {
            spriteRgba2->alpha = 128;
            spriteRgba->alpha = 128;
            set2DSprite7(GetVif1Packet(), texture2, Rect(0, 0, w, 448), Rect(0, 0, w, 447), spriteRgba, spriteRgba2, spriteRgba, spriteRgba2, 1);
        }
        spriteRgba->alpha = 128;
        spriteRgba2->alpha = 0;
        if (a5 == 1)
            spriteRgba2->alpha = 64;
        set2DSprite7(GetVif1Packet(), texture2, Rect(w, 0, w2, 448), Rect(w, 0, w2, 447), spriteRgba, spriteRgba2, spriteRgba, spriteRgba2, 1);
        spriteRgba->alpha = 0;
        spriteRgba2->alpha = 128;
        if (a5 == 1)
            spriteRgba->alpha = 64;
        set2DSprite7(GetVif1Packet(), texture2, Rect(x, 0, w3, 448), Rect(x, 0, w3, 447), spriteRgba, spriteRgba2, spriteRgba, spriteRgba2, 1);
        if (w3)
        {
            spriteRgba2->alpha = 128;
            spriteRgba->alpha = 128;
            int x2 = x + w3;
            intRect->x = x2;
            intRect->y = 0;
            int w4 = 640 - x - w3;
            intRect->w = w4;
            intRect->h = 447;
            set2DSprite7(GetVif1Packet(), texture2, Rect(x2, 0, w4, 448), intRect, spriteRgba, spriteRgba2, spriteRgba, spriteRgba2, 1);
        }
        MGSetGsTEXA(0);
    }

    // void DrawMainMenuIcon(int, int, int, int, int, int): a main menu icon (GetMenuIconInfo) drawn by sprite.
    DC_FUNCTION(0x22dfa0, "DrawMainMenuIcon__Fiiiiii", void, DrawMainMenuIcon, (int x, int y, int selectedIcon, int iconSize, int a4, int alpha))
    {
        Frame<0xd0> frame;
        Pointer<DrawMainMenuIconFrame> drawMainMenuIconFrame(frame + 0x0);
        Pointer<IntRect> intRect(frame + 0x80);
        Pointer<IntRect> intRect2(frame + 0x90);
        Pointer<IntRect> intRect3(frame + 0xa0);
        Pointer<IntRect> intRect4(frame + 0xb0);
        if (!world().stayTexture)
        {
            world().stayTexture = CTextureManager_GetTexture2(TexManager, 0x29f1b0 /* "stayframe" */, -1).address;
            if (!world().stayTexture)
                return;
        }
        Pointer<MenuIconInfo> menuIconInfo = GetMenuIconInfo(selectedIcon);
        if (!menuIconInfo)
            return;
        int frameU = menuIconInfo->frameU;
        int frameV = menuIconInfo->frameV;
        copyBytes(AddressOf(drawMainMenuIconFrame, iconSizes[0]), 0x2a21a8 /* "0" */, 8);
        int w = drawMainMenuIconFrame->iconSizes[iconSize].w;
        int h = drawMainMenuIconFrame->iconSizes[iconSize].h;
        if (iconSize)
        {
            frameU = menuIconInfo->frameSelU;
            frameV = menuIconInfo->frameSelV;
            if (selectedIcon == menuIconInfo->selectedIcon)
                w = 56;
        }
        *intRect2 = {frameU, frameV, w, h};
        *intRect = {x, y, w, h - 1};
        int vif1Packet = GetVif1Packet();
        int cellValue = a4 & 255;
        set2DSprite6(vif1Packet, world().stayTexture, intRect, intRect2, cellValue, cellValue, cellValue, alpha & 255);
        int x2;
        int y2;
        if (iconSize)
        {
            x2 = x + 68;
            y2 = y + 1;
        }
        else
        {
            x2 = x + 64;
            y2 = y - 1;
        }
        int iconHeight = menuIconInfo->iconHeight;
        int iconWidth = menuIconInfo->iconWidth;
        int iconV = menuIconInfo->iconV;
        *intRect4 = {menuIconInfo->iconU, iconV, iconWidth, iconHeight};
        int h2 = menuIconInfo->iconHeight - 1;
        int iconWidth2 = menuIconInfo->iconWidth;
        *intRect3 = {x2, y2, iconWidth2, h2};
        int vif1Packet2 = GetVif1Packet();
        int cellValue2 = a4 & 255;
        set2DSprite6(vif1Packet2, world().stayTexture, intRect3, intRect4, cellValue2, cellValue2, cellValue2, alpha & 255);
    }

    // void MyMenuHelpWinDraw(int, int, int, int, int, int, int, CTexture *): the menus' help window's frame drawn by
    // sprites.
    DC_FUNCTION(0x152930, "MyMenuHelpWinDraw__FiiiiiiiP8CTexture", void, MyMenuHelpWinDraw, (int x, int y, int a2, int a3, int a4, int x2, int y2, Pointer<CTexture> texture))
    {
        Frame<0x1c0> frame;
        Pointer<IntRect> intRect(frame + 0xa0);
        Pointer<IntRect> intRect2(frame + 0xb0);
        Pointer<IntRect> intRect3(frame + 0xe0);
        Pointer<IntRect> intRect4(frame + 0xf0);
        Pointer<IntRect> intRect5(frame + 0x170);
        int w = a2 - 32;
        if (a2 < 32)
            w = 0;
        int h = a3 - 28;
        if (a3 < 28)
            h = 0;
        setbilinear(0);
        *intRect2 = {x2, y2, 16, 14};
        *intRect = {x, y, 16, 14};
        int n = a4 * 5;
        int n2 = (n * 20) >> 7;
        set2DSprite3(0, texture, intRect, intRect2, n2 & 255);
        set2DSprite3(0, texture, Rect(x, y + 14, 16, h), Rect(x2, y2 + 14, 16, 36), n2 & 255);
        *intRect4 = {x2, y2 + 50, 16, 14};
        intRect3->x = x;
        int y3 = h + (y + 14);
        intRect3->y = y3;
        intRect3->w = 16;
        intRect3->h = 14;
        set2DSprite3(0, texture, intRect3, intRect4, n2 & 255);
        set2DSprite3(0, texture, Rect(x + 16, y, w, 14), Rect(x2 + 16, y2, 32, 14), n2 & 255);
        set2DSprite3(0, texture, Rect(x + 16, y + 14, w, h), Rect(x2 + 16, y2 + 14, 32, 36), n2 & 255);
        set2DSprite3(0, texture, Rect(x + 16, y3, w, 14), Rect(x2 + 16, y2 + 50, 32, 14), n2 & 255);
        *intRect5 = {x2 + 48, y2, 16, 14};
        int x3 = w + (x + 16);
        set2DSprite3(0, texture, Rect(x3, y, 16, 14), intRect5, n2 & 255);
        set2DSprite3(0, texture, Rect(x3, y + 14, 16, h), Rect(x2 + 48, y2 + 14, 16, 36), n2 & 255);
        set2DSprite3(0, texture, Rect(x3, y3, 16, 14), Rect(x2 + 48, y2 + 50, 16, 14), n2 & 255);
    }

    // void BattleMenuDraw(): the menu drawn by its mode: the main page and every sub-menu (items, weapons, the Atla,
    // options, save, the manual, characters), its fade.
    DC_FUNCTION(0x1f61e0, "BattleMenuDraw__Fv", void, BattleMenuDraw, ())
    {
        Frame<0x90> frame;
        Pointer<CTexture> texture2(frame + 0x30);
        Pointer<int> mainMenuRightHelpMsgLangOffset(frame + 0x88);
        Pointer<int> mainMenuRightHelpMsgLangOffset2(frame + 0x8c);
        World &w = world();
        setbilinear(0);
        MenuWorldTrans(MenuCamera);
        MenuTextureReload(w.battleMenuReadBlock);
        Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, 0x29d4e8 /* "frame_image" */, -1);
        texture2->group = uint16_t(texture->group);
        texture2->width = uint16_t(texture->width);
        texture2->height = uint16_t(texture->height);
        texture2->kind = uint16_t(texture->kind);
        copyBlock(AddressOf(texture2, name), AddressOf(texture, name), 32, 8);
        texture2->tex0 = texture->tex0;
        texture2->tex1 = texture->tex1;
        texture2->pixels = texture->pixels;
        texture2->pixels1 = texture->pixels1;
        texture2->pixels2 = texture->pixels2;
        texture2->pixels3 = texture->pixels3;
        texture2->palette = texture->palette;
        texture2->preSwizzled = texture->preSwizzled;
        if (!texture2.address)
            return;
        *Pointer<uint8_t>(frame + 0x58 + 4) &= -5;
        int battleEffectCount = 64;
        int battleMenuFlag = w.battleMenuFlag;
        if (battleMenuFlag == 28)
        {
            battleEffectCount = fptosi(Float(64) + 4.0f * w.battleEffectCount);
            if (battleEffectCount >= 129)
                battleEffectCount = 128;
        }
        else if (battleMenuFlag == -1)
        {
            battleEffectCount = fptosi(128.0f - 4.0f * w.battleEffectCount);
            if (battleEffectCount < 64)
                battleEffectCount = 64;
        }
        int n = battleEffectCount & 255;
        DrawMenu2DSprite2(texture2, g_MenuDispRc, g_MenuDispRc, n, n, n, 128);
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
                int x = fptosi(asFloat(*HelpWinHead));
                int y = fptosi(asFloat(HelpWinHead[1]));
                MenuHelpWinDraw.from(0x1f6598)(x, y, asFloat(*BtlHelpWinW), asFloat(*BtlHelpWinH), w.battleHelpAlpha);
            }
        }
        MenuTextureReload(commonMenuMes2().fontTexture);
        GetMainMenuRightHelpMsgLangOffset(mainMenuRightHelpMsgLangOffset, mainMenuRightHelpMsgLangOffset2);
        commonMenuMes2().x = fptosi(asFloat(*HelpWinHead) + Float(*mainMenuRightHelpMsgLangOffset));
        commonMenuMes2().y = fptosi(asFloat(HelpWinHead[1]) + Float(*mainMenuRightHelpMsgLangOffset2));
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
            int frames = fptosi(3.0f * w.battleEffectCount);
            if (frames >= 129)
                frames = 128;
            AllFadeForMenu(frames);
        }
        setbilinear(1);
    }

    // GetMenuIconPos(int, int *): a leaf (no calls).
    DC_FUNCTION(0x1f4110, "GetMenuIconPos__FiPi", void, GetMenuIconPos, (int battleMenuCursor, Pointer<IntVector> intVector))
    {
        int n = battleMenuCursor + 1;
        int x = (n << 4) + 80;
        int y = battleMenuCursor * 40 + 54;
        if (n >= 5)
            x -= ((battleMenuCursor - 4) << 5) + 16;
        intVector->x = x;
        intVector->y = y;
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
    DC_FUNCTION(0x1f6150, "BtlMenuDrawSpecialFlag__Fi", int, BtlMenuDrawSpecialFlag, (int battleHelpOn))
    {
        World &w = world();
        int n = battleHelpOn;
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
        for (int place = 0; turn(place < GetMenuModeMax()); place++)
        {
            Float x = NorMenuIcon->places[place].x;
            NorMenuIcon->places[place].x = x + (-198.0f - x) / 4.0f;
        }
        Float battleEffectCount = w.battleEffectCount + 1.0f;
        w.battleEffectCount = battleEffectCount;
        if (battleEffectCount <= 20.0f || ReadBGSync())
            return 1;
        ExitBattleMenu(1);
        return 0;
    }

    // MapNoTransFunc(int): a leaf (no calls).
    DC_FUNCTION(0x20ad80, "MapNoTransFunc__Fi", int, MapNoTransFunc, (int mapNumber))
    {
        Frame<0x60> frame;
        Pointer<MapNoTransFuncFrame> mapNoTransFuncFrame(frame + 0x0);
        Pointer<uint32_t> values(frame + 0x0);
        Pointer<uint32_t> values2(frame + 0x58);
        int mapNumbers = 0;
        if (mapNumber < 10)
        {
            int map4 = mapNoTrans().map4;
            copyBytes(AddressOf(mapNoTransFuncFrame, mapNumbers[0]), 0x2938f0, 8);
            mapNoTransFuncFrame->mapNumbers[4] = map4;
            mapNumbers = mapNoTransFuncFrame->mapNumbers[mapNumber];
        }
        if (mapNumber >= 11 && mapNumber < 200)
        {
            copyBlock(values, 0x293900, 64, 16);
            int n = *Pointer<uint8_t>(0x293940 + 4);
            values[16] = *Pointer<uint32_t>(0x293940);
            *Pointer<uint8_t>(frame + 0x40 + 4) = n;
            mapNumbers = int8_t(*Pointer<uint8_t>(mapNumber + values.address - 11));
        }
        if (mapNumber < 200)
            return mapNumbers;
        int n = int16_t(*Pointer<uint16_t>(0x2a20d4));
        values2[0] = *Pointer<uint32_t>(0x2a20d0);
        *Pointer<uint16_t>(values2.address + 4) = n;
        return int8_t(*Pointer<uint8_t>(mapNumber - 200 + values.address + 88));
    }

    // BattleManualInit(int *, ...): it calls InitMenuManual.
    DC_FUNCTION(0x20b070, "BattleManualInit__FPiP1", void, BattleManualInit, (Pointer<int> textures, int buffer2))
    {
        InitMenuManual(textures, buffer2);
    }

    // BattleManualDraw(): it calls MenuManualDraw.
    DC_FUNCTION(0x20b190, "BattleManualDraw__Fv", void, BattleManualDraw, ())
    {
        MenuManualDraw();
    }

    // DrawStatusNumberNowAndMax(int *, int, int, int, int): it calls DrawMenuNumber, DrawMenu2DSprite.
    DC_FUNCTION(0x20b1b0, "DrawStatusNumberNowAndMax__FPiiiii", void, DrawStatusNumberNowAndMax, (Pointer<int> a0, int penX, int y, int a3, int alpha))
    {
        Frame<0x90> frame;
        Pointer<ScreenRect> screenRect(frame + 0x60);
        World &w = world();
        copyBytes(screenRect, g_NumberSprite, 16);
        if (Float(*a0) < 0.3f * Float(a0[1]))
            screenRect->y += 12;
        int drawMenuNumber = DrawMenuNumber(a0[1], penX, y, w.stayTexture, screenRect, a3, alpha);
        int y2 = screenRect->y;
        DrawMenu2DSprite(w.stayTexture, Rect(drawMenuNumber - 11, y, 12, 12), Rect(120, y2, 12, 12), alpha);
        DrawMenuNumber(*a0, drawMenuNumber - 11, y, w.stayTexture, screenRect, a3, alpha);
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
    DC_FUNCTION(0x20b7f0, "NowWeaponStatus__10MenuClsMesFP11WEAPON_HAVE", void, MenuClsMes_NowWeaponStatus, (Pointer<MenuClsMes> self, Pointer<WeaponHave> weapon))
    {
        self->weapon = weapon;
        self->statusFlags = 1;
        self->statusCount = 0;
        if (!weapon)
            return;
        self->statusFlags = weapon->statusFlags;
        for (int i = 0; turn(i < 6); i++)
        {
            int statusFlags = self->weapon->attach[i].statusFlags;
            if (statusFlags && statusFlags != 1)
                self->statusFlags |= statusFlags;
        }
        self->statusFlags = CheckWeaponOptionStatus(self->statusFlags);
        self->statusCount = 0;
        int flag = 0;
        for (int i = 1; turn(i < 14); i++)
        {
            if (self->statusFlags & (1 << (i & 31)))
            {
                int textVars = i + 69;
                int statusCount = self->statusCount;
                Pointer<ClsMes> clsMes = self->clsMes;
                if (textVars != clsMes->textVars[statusCount])
                    flag = 1;
                clsMes->textVars[statusCount] = textVars;
                self->statusCount++;
            }
        }
        for (int statusCount = self->statusCount; turn(statusCount < 10); statusCount++)
            self->clsMes->textVars[statusCount] = 0;
        if (!flag)
            return;
        self->clsMes->mesId = -1;
        ClsMes_MakeMesWin(self->clsMes, 422);
    }

    // MenuClsMes::Step(): it calls GetNowSelectWeapon, MenuClsMes::NowWeaponStatus, ClsMes::Step.
    DC_FUNCTION(0x20b960, "Step__10MenuClsMesFv", void, MenuClsMes_Step, (Pointer<MenuClsMes> self))
    {
        if (!self->clsMes)
            return;
        int mode = self->mode;
        if (mode != 2 && mode != 1)
            return;
        MenuClsMes_NowWeaponStatus(self, GetNowSelectWeapon());
        ClsMes_Step(self->clsMes);
    }

    // GetNowMotionStepCnt(int): a leaf (no calls).
    DC_FUNCTION(0x20de80, "GetNowMotionStepCnt__Fi", int, GetNowMotionStepCnt, (int nowActiveCharaStatus))
    {
        int flag = 0;
        if (nowActiveCharaStatus & 64)
            flag = 1;
        if (!(nowActiveCharaStatus & 4) && !(nowActiveCharaStatus & 2))
            return flag;
        return 2;
    }

    // SetItemMenuColor(int): it calls MGGetAmbient, GetNowActiveCharaStatus, MGSetAmbient.
    DC_FUNCTION(0x20e020, "SetItemMenuColor__Fi", void, SetItemMenuColor, (int chara2))
    {
        MGGetAmbient(MenuCharaOldAmbient);
        int nowActiveCharaStatus = GetNowActiveCharaStatus(chara2);
        int flag = 0;
        Float x = 0;
        Float y = 0;
        Float z = 0;
        if (nowActiveCharaStatus & 4)
        {
            x = 83.0f;
            y = 104.0f;
            z = 95.0f;
            flag = 1;
        }
        if (nowActiveCharaStatus & 64)
        {
            x = 36.0f;
            y = 148.0f;
            z = 195.0f;
            flag = 1;
        }
        if (nowActiveCharaStatus & 16)
        {
            x = 156.0f;
            y = 122.0f;
            z = 182.0f;
            flag = 1;
        }
        if (nowActiveCharaStatus & 32)
        {
            x = 171.0f;
            y = 40.0f;
            z = 125.0f;
            flag = 1;
        }
        if (nowActiveCharaStatus & 8)
        {
            x = 230.0f;
            y = 168.0f;
            z = 92.0f;
            flag = 1;
        }
        if (flag == 1)
        {
            MGSetAmbient(Vector(x, y, z, 128.0f));
        }
    }

    // LoadFileMenuData(char *, unsigned int *): it calls GetPathReadDifferntLang, strcat, LoadFile.
    DC_FUNCTION(0x22bb40, "LoadFileMenuData__FPcPUi", void, LoadFileMenuData, (Pointer<char> a0, Pointer<int> readBuffer))
    {
        Frame<0x40> frame;
        Pointer<int> value(frame + 0x3c);
        GetPathReadDifferntLang(MenuGrobalDir);
        strcat(MenuGrobalDir, a0);
        LoadFile(MenuGrobalDir, readBuffer, value);
    }

    // Get3DPosTo2DPos(CFrame *, int *): it calls CFrame::GetWorldPosition, MGRotTransPers2D.
    DC_FUNCTION(0x22c020, "Get3DPosTo2DPos__FP6CFramePi", void, Get3DPosTo2DPos, (Pointer<CFrame> frame2, Pointer<IntVector> intVector))
    {
        Frame<0x50> frame;
        Pointer<FVector> out(frame + 0x20);
        Pointer<FVector> local(frame + 0x30);
        Pointer<int> values(frame + 0x40);
        copyBytes(local, 0x294590, 16);
        CFrame_GetWorldPosition(frame2, out, local);
        MGRotTransPers2D(values, out, 0);
        intVector->x = values[0];
        intVector->y = values[1];
    }

    // GetMenuCommonFontW(int, int): a leaf (no calls).
    DC_FUNCTION(0x22c090, "GetMenuCommonFontW__Fii", int, GetMenuCommonFontW, (int menuLanguage, int a1))
    {
        Frame<0x10> frame;
        Pointer<GetMenuCommonFontWFrame> getMenuCommonFontWFrame(frame + 0x0);
        Pointer<uint8_t> bytes(frame + 0x0);
        int n = int16_t(*Pointer<uint16_t>(0x2a21a4));
        int widths = *Pointer<uint8_t>(0x2a21a6);
        *Pointer<uint32_t>(frame + 0x8) = *Pointer<uint32_t>(0x2a21a0);
        *AddressOf(getMenuCommonFontWFrame, widths[4]).as<uint16_t>() = n;
        getMenuCommonFontWFrame->widths[6] = widths;
        return Pointer<GetMenuCommonFontWFrame>(menuLanguage + bytes.address)->widths[0];
    }

    // GetMenuCommonPutXY(ClsMes *, int): it calls ClsMes::NeedMesWinWH.
    DC_FUNCTION(0x22c0d0, "GetMenuCommonPutXY__FP6ClsMesi", void, GetMenuCommonPutXY, (Pointer<ClsMes> clsMes, int a1))
    {
        Frame<0x40> frame;
        Pointer<MesWinSize> mesWinSize(frame + 0x30);
        if (!clsMes)
            return;
        ClsMes_NeedMesWinWH(clsMes, clsMes->mesId, mesWinSize);
        clsMes->x = a1 - (mesWinSize->widthPx >> 1);
    }

    // DrawMenuClsMes(ClsMes *, int, int): it calls ClsMes::Step, ClsMes::DrawMesWin.
    DC_FUNCTION(0x22cea0, "DrawMenuClsMes__FP6ClsMesii", void, DrawMenuClsMes, (Pointer<ClsMes> clsMes, int x, int y))
    {
        if (!clsMes)
            return;
        clsMes->x = x;
        clsMes->y = y;
        ClsMes_Step(clsMes);
        ClsMes_DrawMesWin(clsMes);
    }

    // ComMenuSePlay(int): it calls SndSePlay.
    DC_FUNCTION(0x22cef0, "ComMenuSePlay__Fi", void, ComMenuSePlay, (int se))
    {
        if (se < 0)
            return;
        SndSePlay(se, -1, 0);
    }

    // DrawAttachNumberOrWeapon(int, int, int, int, int, int, int, int): it calls CTextureManager::GetTexture,
    // MenuTextureClip, DrawObjectVibe, DrawMenu2DSprite, RetCTex.
    DC_FUNCTION(0x22d780, "DrawAttachNumberOrWeapon__Fiiiiiiii", void, DrawAttachNumberOrWeapon, (int x, int y, int top, int bottom, int item, int item2, int alpha, int a7))
    {
        Frame<0xf0> frame;
        Pointer<IntRect> intRect(frame + 0xa0);
        Pointer<IntRect> intRect2(frame + 0xb0);
        Pointer<MenuClipY> menuClipY(frame + 0xe0);
        Pointer<int> u(frame + 0xe4);
        Pointer<MenuClipV> menuClipV(frame + 0xe8);
        Pointer<MenuClipHeight> menuClipHeight(frame + 0xec);
        World &w = world();
        CTextureManager_GetTexture2(TexManager, 0x29f1a8 /* "wepicon" */, -1);
        if (item2 > 0 && item >= 91 && item < 95)
        {
            int x2 = x + 12;
            menuClipY->y = y + 10;
            int n = item2 - 1;
            *u = n * 18 + 132;
            menuClipV->v = 176;
            menuClipHeight->height = 20;
            MenuTextureClip(menuClipY, menuClipV, menuClipHeight, top, bottom - 2);
            int y2 = menuClipY->y;
            if (y2 < bottom)
            {
                int height = menuClipHeight->height;
                int v = menuClipV->v;
                *intRect = {*u, v, 18, height};
                if (a7)
                    DrawObjectVibe(x2, y2, w.stayTexture, intRect, 128, 128);
                else
                {
                    DrawMenu2DSprite(w.stayTexture, Rect(x2, y2, 18, height), intRect, alpha);
                }
            }
        }
        if (item != 90)
            return;
        Pointer<CTexture> retCTex = RetCTex(int16_t(item2), u, menuClipV);
        if (!retCTex)
            return;
        menuClipHeight->height = 32;
        menuClipY->y = y;
        MenuTextureClip(menuClipY, menuClipV, menuClipHeight, top, bottom);
        int height = menuClipHeight->height;
        int v = menuClipV->v;
        *intRect2 = {*u, v, 32, height};
        if (a7)
        {
            DrawObjectVibe(x, menuClipY->y, retCTex, intRect2, 128, 128);
            return;
        }
        int y2 = menuClipY->y;
        DrawMenu2DSprite(retCTex, Rect(x, y2, 32, height), intRect2, int64_t(uint64_t(alpha) << 39) >> 39);
    }

    // SetspRGBA(spRGBA *, int, int, int, int): a leaf (no calls).
    DC_FUNCTION(0x152010, "SetspRGBA__FP6spRGBAiiii", void, SetspRGBA, (Pointer<SpriteRgba> spriteRgba, int red, int green, int blue, int alpha))
    {
        spriteRgba->red = red;
        spriteRgba->green = green;
        spriteRgba->blue = blue;
        spriteRgba->alpha = alpha;
    }

    // ClsMes::DrawMesWin_sub(CTexture *, int, int, int): it calls AreaAddPos, LinerInterpolation, fptosi, SetspRGBA,
    // set2DSprite.
    DC_FUNCTION(0x152030, "DrawMesWin_sub__6ClsMesFP8CTextureiii", void, ClsMes_DrawMesWin_sub, (Pointer<ClsMes> self, Pointer<CTexture> texture, int a2, int a3, int a4))
    {
        Frame<0x2f0> frame;
        Pointer<DrawMesWinSubFrame> drawMesWinSubFrame(frame + 0x0);
        Pointer<SpriteRgba> spriteRgba(frame + 0x2e8);
        Pointer<SpriteRgba> spriteRgba2(frame + 0x2ec);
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
        int box3 = drawMesWinSubFrame->box[2] - box;
        int box4 = drawMesWinSubFrame->box[3] - box2;
        int x = fptosi(LinerInterpolation(Float(self->centerX), Float(box), self->fade));
        int n2 = fptosi(LinerInterpolation(Float(self->centerY), Float(int(box2)), self->fade));
        Float fade = self->fade;
        int w = fptosi(Float(box3) * fade);
        int h = fptosi(Float(box4) * fade);
        int y = n2 - box2;
        int x2 = x + a2;
        int y2 = n2 + a3;
        if (!n)
        {
            if (!world().mesAbsDrawOff)
            {
                int alpha = self->alpha;
                if (alpha >= 128)
                    alpha = 128;
                set2DSprite6(0, texture, Rect(x2, y2, w, h), Rect(x, y, w, h), 0, 0, 0, alpha & 255);
            }
        }
        else
        {
            SetspRGBA(spriteRgba, 128, 128, 128, 128);
            SetspRGBA(spriteRgba2, 96, 96, 96, 128);
            if (!world().mesAbsDrawOff)
            {
                set2DSprite7(0, texture, Rect(x2, y2, w, h), Rect(x, y, w, h), spriteRgba2, spriteRgba2, spriteRgba2, spriteRgba2, 1);
            }
            Float frameY = Float(self->frameY);
            Float frameWidth = Float(self->frameWidth);
            Float frameHeight = Float(self->frameHeight);
            int x3 = fptosi(LinerInterpolation(Float(self->centerX), Float(self->frameX), self->fade));
            int n3 = fptosi(LinerInterpolation(Float(self->centerY), frameY, self->fade));
            Float fade4 = self->fade;
            int n4 = fptosi(frameWidth * fade4);
            uint32_t n5 = fptosi(frameHeight * fade4);
            Float frameWidth2 = Float(self->frameWidth);
            Float frameHeight2 = Float(self->frameHeight);
            Float frameY2 = Float(self->frameY) + frameHeight2 / 6.0f;
            int x4 = fptosi(LinerInterpolation(Float(self->centerX), Float(self->frameX) + frameWidth2 / 6.0f, fade4));
            int n6 = fptosi(LinerInterpolation(Float(self->centerY), frameY2, self->fade));
            Float fade5 = self->fade;
            int w2 = fptosi(2.0f * frameWidth2 / 3.0f * fade5);
            int h2 = fptosi(2.0f * frameHeight2 / 3.0f * fade5);
            uint32_t x5 = x4 + w2;
            uint32_t y3 = n3;
            uint32_t y4 = n6;
            uint32_t y5 = n6 + h2;
            int w3 = x4 - x3;
            int w4 = x3 + n4 - x4 - w2;
            uint32_t h3 = n6 - n3;
            uint32_t h4 = n3 + n5 - n6 - h2;
            int n7 = box2;
            int y6 = n3 - n7;
            int y7 = n6 - n7;
            uint32_t y8 = y7 + h2;
            uint32_t h5 = y7 - y6;
            uint32_t h6 = y6 + n5 - y7 - h2;
            if (!world().mesAbsDrawOff)
            {
                set2DSprite7(0, texture, Rect(x3, y3, w3, h3), Rect(x3, y6, w3, h5), spriteRgba2, spriteRgba2, spriteRgba2, spriteRgba, 1);
                set2DSprite7(0, texture, Rect(x4, y3, w2, h3), Rect(x4, y6, w2, h5), spriteRgba2, spriteRgba2, spriteRgba, spriteRgba, 1);
                set2DSprite7(0, texture, Rect(x5, y3, w4, h3), Rect(x5, y6, w4, h5), spriteRgba2, spriteRgba2, spriteRgba, spriteRgba2, 0);
                set2DSprite7(0, texture, Rect(x3, y4, w3, h2), Rect(x3, y7, w3, h2), spriteRgba2, spriteRgba, spriteRgba2, spriteRgba, 1);
                set2DSprite7(0, texture, Rect(x4, y4, w2, h2), Rect(x4, y7, w2, h2), spriteRgba, spriteRgba, spriteRgba, spriteRgba, 1);
                int x6 = x5;
                set2DSprite7(0, texture, Rect(x6, y4, w4, h2), Rect(x6, y7, w4, h2), spriteRgba, spriteRgba2, spriteRgba, spriteRgba2, 1);
                set2DSprite7(0, texture, Rect(x3, y5, w3, h4), Rect(x3, y8, w3, h6), spriteRgba2, spriteRgba, spriteRgba2, spriteRgba2, 0);
                set2DSprite7(0, texture, Rect(x4, y5, w2, h4), Rect(x4, y8, w2, h6), spriteRgba, spriteRgba, spriteRgba2, spriteRgba2, 1);
                set2DSprite7(0, texture, Rect(x5, y5, w4, h4), Rect(x5, y8, w4, h6), spriteRgba, spriteRgba2, spriteRgba2, spriteRgba2, 1);
            }
        }
    }

    // ClsMes::MakeFukidashi(sceVif1Packet *): it calls MGGetFBuffTex, sceVif1PkCnt, sceVif1PkOpenDirectCode,
    // sceVif1PkOpenGifTag, sceVif1PkAddGsAD, CTextureManager::GetTexture, sceVif1PkCloseGifTag,
    // sceVif1PkCloseDirectCode and others.
    DC_FUNCTION(0x151ad0, "MakeFukidashi__6ClsMesFP13sceVif1Packet", void, ClsMes_MakeFukidashi, (Pointer<ClsMes> self, int vif1Packet))
    {
        Frame<0xb0> frame;
        Pointer<GsTex0Reg> gsTex0Reg(frame + 0x90);
        Pointer<uint16_t> values(frame + 0x98);
        Pointer<GsZbufReg> gsZbufReg(frame + 0xa0);
        Pointer<GsTestFields> gsTestFields(frame + 0xa8);
        MGGetFBuffTex(gsTex0Reg);
        sceVif1PkCnt(vif1Packet, 0);
        sceVif1PkOpenDirectCode(vif1Packet, 0);
        sceVif1PkOpenGifTag(vif1Packet, *g_GiftagAD.as<Quad>());
        sceVif1PkAddGsAD(vif1Packet, 63, 0);
        Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, 0x299a78 /* "fukidashibase" */, -1);
        *values.as<uint64_t>() = texture->tex0;
        sceVif1PkAddGsAD(vif1Packet, 76, (uint64_t(uint32_t((uint64_t(values[1]) << 54) >> 58)) << 24) | (uint64_t(uint32_t(values[0] & 16383) >> 5) | (uint64_t(uint32_t(int((*values.as<uint64_t>() << 44) >> 58))) << 16)));
        sceVif1PkCloseGifTag(vif1Packet);
        sceVif1PkCloseDirectCode(vif1Packet);
        sceVif1PkTerminate(vif1Packet);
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
        sceVif1PkCnt(vif1Packet, 0);
        sceVif1PkOpenDirectCode(vif1Packet, 0);
        sceVif1PkOpenGifTag(vif1Packet, *g_GiftagAD.as<Quad>());
        ClsMes_MakeFukidashi_sub(self, vif1Packet, 1);
        ClsMes_MakeFukidashi_sub(self, vif1Packet, 0);
        sceVif1PkAddGsAD(vif1Packet, 63, 0);
        sceVif1PkCloseGifTag(vif1Packet);
        sceVif1PkCloseDirectCode(vif1Packet);
        sceVif1PkTerminate(vif1Packet);
        *Pointer<uint8_t>(frame + 0xa4) = (*Pointer<uint8_t>(frame + 0xa4) & -2) | 1;
        MGSetGsZBUF(gsZbufReg);
        gsTestFields->alphaTest &= -2;
        gsTestFields->alphaFail = (gsTestFields->alphaFail & -65) | 64;
        gsTestFields->depthTest = (gsTestFields->depthTest & -2) | 1;
        gsTestFields->depthTest = (gsTestFields->depthTest & -7) | 2;
        gsTestFields->alphaFail = (gsTestFields->alphaFail & -129) | 128;
        MGSetGsTEST(gsTestFields);
        Pointer<CTexture> texture2 = CTextureManager_GetTexture2(TexManager, 0x299a88 /* "fuki256" */, -1);
        for (int i = 0; turn(i < 4); i++)
        {
            for (int i2 = 0; turn(i2 < 5); i2++)
            {
                int alpha = self->alpha;
                if (alpha >= 128)
                    alpha = 128;
                Myset2DSprite(*g_Vif1Packet, texture2, Rect(i2 << 7, i << 7, 128, 128), Rect(0, 0, 128, 128), 128, 128, 128, alpha & 255);
            }
        }
        sceVif1PkCnt(vif1Packet, 0);
        sceVif1PkOpenDirectCode(vif1Packet, 0);
        sceVif1PkOpenGifTag(vif1Packet, *g_GiftagAD.as<Quad>());
        sceVif1PkAddGsAD(vif1Packet, 63, 0);
        sceVif1PkAddGsAD(vif1Packet, 76, (((uint64_t(*Pointer<uint16_t>(frame + 0x92)) << 54) >> 58) << 24) | (uint64_t((*gsTex0Reg.as<uint16_t>() & 16383) >> 5) | (((gsTex0Reg->value << 44) >> 58) << 16)));
        sceVif1PkAddGsAD(vif1Packet, 71, *mgPixelTest);
        sceVif1PkAddGsAD(vif1Packet, 78, *mgZBuffer);
        sceVif1PkAddGsAD(vif1Packet, 66, *mgAlpha);
        sceVif1PkCloseGifTag(vif1Packet);
        sceVif1PkCloseDirectCode(vif1Packet);
    }
    DC_REPLACED(0x151ad0);
}
