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
#include "dc/decomp/routine.h"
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
        constexpr int16_t kMode = -0x6b28, kParam0 = -0x6b20, kParam1 = -0x6b00,
                          kParam3b = -0x6b14, kParam4 = -0x6b0c, kLang = -0x77e4, kBuffer = -0x6b1c,
                          kStepB = -0x6b18, kStepC = -0x6afc, kStay = -0x6960,
                          kSaveData = -0x72e4, kEscape = -0x6b34, kUserStatus = -0x6388,
                          kStatus = -0x6b2c, kStatusItems = -0x6aec, kStatusB = -0x6aa0, kTwoPi = -0x7d68,
                          kVolumeA = -0x6908, kHelpB = -0x6ab4, kHelpX = -0x6ac0,
                          kHelpY = -0x6abc,
                          kHelpW = -0x6ab0, kHelpH = -0x6aac, kHelpOn = -0x6ab8,
                          kThrowA = -0x77e0, kLevelUpA = -0x6a7c;
        constexpr uint32_t kPad = 0x1cbc540, kTextures = 0x1c75870, kMes = 0x1d903f0, kMarks = 0x1d90420,
                           kItemStep = 0x1dabc10, kLevelUp = 0x1daa8e0;
        constexpr uint32_t kTextureInfo = 0x292f20, kTextureInfo2 = 0x292f40; // 24-byte LOADTEXTURE_INFO2 templates
    }

    // void BattleMenuInit(int *params, int mode). s0 the data file's size.
    DC_ROUTINE(0x1f5cf0, "BattleMenuInit__FPii", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1f5d38: goto lang;
        case 0x1f5d58: goto repeat;
        case 0x1f5d6c: goto menuMode;
        case 0x1f5dec: goto deleted;
        case 0x1f5dfc: goto cleaned;
        case 0x1f5e0c: goto listed;
        case 0x1f5e24: goto textures;
        case 0x1f5e30: goto buffer;
        case 0x1f5e40: goto aligned;
        case 0x1f5e4c: goto reading;
        case 0x1f5e60: goto loaded;
        case 0x1f5e6c: goto read;
        case 0x1f5e90: goto realigned;
        case 0x1f5eb4: goto mes;
        case 0x1f5ed0: goto printed;
        case 0x1f5ee8: goto workArea;
        case 0x1f5f08: goto stay;
        case 0x1f5f58: goto escaped;
        case 0x1f5f64: goto status;
        case 0x1f5f7c: goto saved;
        case 0x1f5f8c: goto status;
        case 0x1f5f98: goto flags;
        case 0x1f5fe8: goto volume;
        case 0x1f6008: goto help;
        case 0x1f6024: goto mark;
        case 0x1f6088: goto thrown;
        case 0x1f60b4: goto throwMark;
        case 0x1f6124: goto levelUp;
        case 0x1f6134: goto out;
        default: break;
        }
        call.open(0x60, saves);
        gpWord(call, kMode) = r[5].uw[0];
        r[2].ud[0] = sx(word(call, r[4].uw[0]));
        gpWord(call, kParam0) = r[2].uw[0];
        r[2].ud[0] = sx(word(call, r[4].uw[0] + 4));
        gpWord(call, kParam1) = r[2].uw[0];
        r[2].ud[0] = sx(word(call, r[4].uw[0] + 8));
        world().itemMenuTexBlock = r[2].uw[0];
        r[2].ud[0] = sx(word(call, r[4].uw[0] + 0xc));
        world().mainMenuTexBlock3 = r[2].uw[0];
        r[2].ud[0] = sx(word(call, r[4].uw[0] + 0xc));
        gpWord(call, kParam3b) = r[2].uw[0];
        r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x10));
        gpWord(call, kParam4) = r[2].uw[0];
        if (call.callGuest(8, 0x22ba00, 0x1f5d38)) // GetMenuLangFlag
            return;
    lang:
        gpWord(call, kLang) = r[2].uw[0];
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = kPad;
        r[5].ud[0] = 0xf000;
        r[6].ud[0] = 0x1e;
        r[7].ud[0] = 5;
        if (call.callGuest(8, 0x12b560, 0x1f5d58)) // CGamePad::SetAutoRepeat
            return;
    repeat:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = kPad;
        r[5].ud[0] = 0x78;
        if (call.callGuest(8, 0x12b920, 0x1f5d6c)) // CGamePad::MenuModeOn
            return;
    menuMode:
        r[2].ud[0] = sx(gpWord(call, kMode));
        if (r[2].ud[0] != 0)
            goto textures;
        {
            // Two LOADTEXTURE_INFO2 on the stack (sp + 0x20, sp + 0x40) from the templates, filled from the params.
            r[2].ud[0] = kTextureInfo;
            r[4].ud[0] = sx(call.sp() + 0x20);
            bozo::load128(call.ram, call.ctx, call.rt, r[2].uw[0], &r[3]);
            r[2].ud[0] = dword(call, r[2].uw[0] + 0x10);
            bozo::store128(call.ram, call.ctx, call.rt, r[4].uw[0], &r[3]);
            dword(call, r[4].uw[0] + 0x10) = r[2].ud[0];
            r[5].ud[0] = sx(gpWord(call, kParam0));
            word(call, call.sp() + 0x24) = r[5].uw[0];
            r[2].ud[0] = kTextureInfo2;
            r[4].ud[0] = sx(call.sp() + 0x40);
            bozo::load128(call.ram, call.ctx, call.rt, r[2].uw[0], &r[3]);
            r[2].ud[0] = dword(call, r[2].uw[0] + 0x10);
            bozo::store128(call.ram, call.ctx, call.rt, r[4].uw[0], &r[3]);
            dword(call, r[4].uw[0] + 0x10) = r[2].ud[0];
            word(call, call.sp() + 0x40) = r[5].uw[0];
            r[2].ud[0] = sx(gpWord(call, kParam1));
            word(call, call.sp() + 0x44) = r[2].uw[0];
            r[2].ud[0] = sx(world().itemMenuTexBlock);
            word(call, call.sp() + 0x48) = r[2].uw[0];
            r[2].ud[0] = sx(world().mainMenuTexBlock3);
            word(call, call.sp() + 0x4c) = r[2].uw[0];
            r[2].ud[0] = sx(gpWord(call, kParam4));
            word(call, call.sp() + 0x50) = r[2].uw[0];
        }
        if (call.callGuest(8, 0x22d130, 0x1f5dec)) // MenuTextureDelete
            return;
    deleted:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = kTextures;
        if (call.callGuest(8, 0x1337f0, 0x1f5dfc)) // CTextureManager::CleanUpBuffer
            return;
    cleaned:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = kTextures;
        if (call.callGuest(8, 0x133a60, 0x1f5e0c)) // CTextureManager::CleanUpTextureList
            return;
    listed:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = kTextures;
        r[5].ud[0] = ~0ull;
        r[6].ud[0] = sx(call.sp() + 0x20);
        if (call.callGuest(8, 0x1340c0, 0x1f5e24)) // CTextureManager::LoadTextureBlockEX
            return;
    textures:
        r[4].ud[0] = sx(gpWord(call, kMode));
        if (call.callGuest(8, 0x22bbb0, 0x1f5e30)) // BtlMenuBufferSet
            return;
    buffer:
        gpWord(call, kBuffer) = r[2].uw[0];
        r[4].ud[0] = sx(gpWord(call, kBuffer));
        if (call.callGuest(8, 0x22bc00, 0x1f5e40)) // MenuCalcBufAlignment
            return;
    aligned:
        gpWord(call, kBuffer) = r[2].uw[0];
        if (call.callGuest(8, 0x13ecc0, 0x1f5e4c)) // StartReadBG
            return;
    reading:
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x29d5f0; // "dungeon/dunmenu5.pak"
        r[5].ud[0] = sx(gpWord(call, kBuffer));
        if (call.callGuest(8, 0x22bab0, 0x1f5e60)) // LoadFileBGMenuData
            return;
    loaded:
        r[16] = r[2];
        if (call.callGuest(8, 0x13ece0, 0x1f5e6c)) // ReadBG
            return;
    read:
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[16].uw[0]) >> 4));
        r[2].ud[0] = sx(r[2].uw[0] + 1);
        r[3].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(gpWord(call, kBuffer));
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        gpWord(call, kBuffer) = r[2].uw[0];
        r[4].ud[0] = sx(gpWord(call, kBuffer));
        if (call.callGuest(8, 0x22bc00, 0x1f5e90)) // MenuCalcBufAlignment
            return;
    realigned:
        gpWord(call, kBuffer) = r[2].uw[0];
        r[2].ud[0] = 1;
        world().itemMenuModelBuilt = 1;
        gpWord(call, kStepB) = 0;
        gpWord(call, kStepC) = 0;
        r[2].ud[0] = 0x1d90000;
        r[4].ud[0] = kMes;
        if (call.callGuest(8, 0x20b580, 0x1f5eb4)) // MenuClsMes::InitMes
            return;
    mes:
        r[2].ud[0] = sx(gpWord(call, kBuffer));
        r[1].ud[0] = 0x1d90000;
        word(call, kMes + 0x18) = r[2].uw[0]; // 0x1D90408: the message work area
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x29d608; // "msg work area\n"
        if (call.callGuest(8, 0x104698, 0x1f5ed0)) // printf
            return;
    printed:
        r[2].ud[0] = sx(gpWord(call, kBuffer));
        r[2].ud[0] = sx(r[2].uw[0] + 0x110);
        gpWord(call, kBuffer) = r[2].uw[0];
        r[4].ud[0] = sx(gpWord(call, kBuffer));
        if (call.callGuest(8, 0x22bc00, 0x1f5ee8)) // MenuCalcBufAlignment
            return;
    workArea:
        gpWord(call, kBuffer) = r[2].uw[0];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = kTextures;
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29d618; // "stayframe"
        r[6].ud[0] = ~0ull;
        if (call.callGuest(8, 0x1312d0, 0x1f5f08)) // CTextureManager::GetTexture
            return;
    stay:
        gpWord(call, kStay) = r[2].uw[0];
        w.weaponIconTexture = 0;
        w.itemIconTexture = 0;
        w.mainMenuClearedB = 0;
        w.mainMenuClearedA = 0;
        r[4].ud[0] = sx(gpWord(call, kSaveData));
        w.menuSaveData = r[4].uw[0];
        r[3].ud[0] = sx(gpWord(call, kMode));
        r[2].ud[0] = 1;
        if (r[3].ud[0] == 1) // the town: the saved dungeon status
        {
            r[2].ud[0] = ~0ull;
            gpWord(call, kEscape) = r[2].uw[0];
            if (call.callGuest(8, 0x1581e0, 0x1f5f7c)) // CSaveData::GetDngStatus
                return;
        saved:
            gpWord(call, kStatus) = r[2].uw[0];
            r[4] = {};
            if (call.callGuest(8, 0x1f3fa0, 0x1f5f8c)) // SetEscapeDngFlag
                return;
        }
        else if (r[3].ud[0] == 0) // the dungeon: the user's
        {
            gpWord(call, kEscape) = 0;
            r[2].ud[0] = sx(gpWord(call, kUserStatus));
            gpWord(call, kStatus) = r[2].uw[0];
            if (call.callGuest(8, 0x1f3f40, 0x1f5f58)) // EscapeDungeonMode
                return;
        escaped:
            r[4] = r[2];
            if (call.callGuest(8, 0x1f3fa0, 0x1f5f64)) // SetEscapeDngFlag
                return;
        }
    status:
        r[4] = {};
        if (call.callGuest(8, 0x1f3fc0, 0x1f5f98)) // SetInteriorOutFlag
            return;
    flags:
        r[3].ud[0] = sx(gpWord(call, kStatus));
        r[2].ud[0] = sx(r[3].uw[0] + 0x450c);
        gpWord(call, kStatusItems) = r[2].uw[0];
        r[2].ud[0] = sx(r[3].uw[0] + 0x4360);
        gpWord(call, kStatusB) = r[2].uw[0];
        r[2].ud[0] = 6;
        r[1].ud[0] = 0x1d90000;
        byte(call, 0x1d90472) = 6;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, 0x1d90472)));
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        f[0] = gpWord(call, kTwoPi);
        f[0] = bozo::fdiv(call.ctx, f[0], f[1]);
        world().menuSixthTurn = f[0];
        r[2].ud[0] = 0x1db0000;
        r[4].ud[0] = kItemStep;
        if (call.callGuest(8, 0x235720, 0x1f5fe8)) // CMenuItemStep::CheckItemVolume
            return;
    volume:
        gpWord(call, kVolumeA) = 0;
        gpWord(call, kHelpB) = 0;
        r[4].ud[0] = sx(call.gpRelative(kHelpX));
        r[5].ud[0] = sx(call.gpRelative(kHelpY));
        r[6].ud[0] = sx(call.gpRelative(kHelpW));
        r[7].ud[0] = sx(call.gpRelative(kHelpH));
        if (call.callGuest(8, 0x22e310, 0x1f6008)) // GetMainMenuRightHelpWinLangOffset
            return;
    help:
        r[2].ud[0] = 1;
        byte(call, call.gpRelative(kHelpOn)) = 1;
        world().battleMenuCommand = 1;
        world().battleMenuCursor = 0;
        r[4] = {};
        for (;;) // eight marks: x -150, y 48 + 40 i
        {
            r[2].ud[0] = sd(r[4].ud[0]) < 8 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1f6024))
                return;
        mark:
            r[3].ud[0] = 0xffffffffc3160000ull;
            r[5].ud[0] = sx(r[4].uw[0] << 3);
            r[2].ud[0] = sx(kMarks + r[5].uw[0]);
            word(call, r[2].uw[0]) = r[3].uw[0];
            r[2].ud[0] = sx(r[4].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 3);
            r[2].ud[0] = sx(r[2].uw[0] + 0x30);
            f[0] = r[2].uw[0];
            f[0] = bozo::ps2f::fromInt(f[0]);
            r[2].ud[0] = sx(kMarks + 4 + r[5].uw[0]);
            word(call, r[2].uw[0]) = f[0];
            r[4].ud[0] = sx(r[4].uw[0] + 1);
        }
        r[4] = {};
        r[5] = {};
        if (call.callGuest(8, 0x20f4d0, 0x1f6088)) // CheckItemThrow
            return;
    thrown:
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = 0x19;
            gpWord(call, kThrowA) = 0x19;
            r[2].ud[0] = ~0ull;
            world().menuScreenFade = r[2].uw[0];
            r[5].ud[0] = 1;
            r[2].ud[0] = sx(gpWord(call, kStatus));
            word(call, r[2].uw[0] + 0x431c) = 1;
            for (;;) // marks 1..7: x -230; the first at (70, 28)
            {
                r[2].ud[0] = sd(r[5].ud[0]) < 8 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1f60b4))
                    return;
            throwMark:
                r[4].ud[0] = 0xffffffffc3660000ull;
                r[3].ud[0] = sx(r[5].uw[0] << 3);
                r[2].ud[0] = sx(kMarks + r[3].uw[0]);
                word(call, r[2].uw[0]) = r[4].uw[0];
                r[5].ud[0] = sx(r[5].uw[0] + 1);
            }
            r[2].ud[0] = 0x428c0000;
            r[1].ud[0] = 0x1d90000;
            word(call, kMarks) = 0x428c0000;
            r[2].ud[0] = 0x41e00000;
            word(call, kMarks + 4) = 0x41e00000;
        }
        else
        {
            r[2].ud[0] = ~0ull;
            gpWord(call, kThrowA) = r[2].uw[0];
            world().menuScreenFade = r[2].uw[0];
        }
        r[2].ud[0] = 1;
        r[1].ud[0] = 0x1d90000;
        byte(call, 0x1d90473) = 1;
        r[2].ud[0] = 0x1db0000;
        r[4].ud[0] = kLevelUp;
        if (call.callGuest(8, 0x2361f0, 0x1f6124)) // CWeaponLevelUp::Initialize
            return;
    levelUp:
        gpWord(call, kLevelUpA) = 0;
        world().mainMenuLevelUpShown = 0;
        if (call.callGuest(8, 0x159de0, 0x1f6134)) // SndGetBgmVol
            return;
    out:
        world().menuBgmVolume = r[2].uw[0];
        call.close(0x60, saves);
    }
    DC_RESUMES(0x1f5cf0, 0x1f5d38, 0x1f5d58, 0x1f5d6c, 0x1f5dec, 0x1f5dfc, 0x1f5e0c, 0x1f5e24, 0x1f5e30, 0x1f5e40,
               0x1f5e4c, 0x1f5e60, 0x1f5e6c, 0x1f5e90, 0x1f5eb4, 0x1f5ed0, 0x1f5ee8, 0x1f5f08, 0x1f5f58, 0x1f5f64,
               0x1f5f7c, 0x1f5f8c, 0x1f5f98, 0x1f5fe8, 0x1f6008, 0x1f6024, 0x1f6088, 0x1f60b4, 0x1f6124, 0x1f6134);

    // void BattleMenuTexEnter(): the battle menu's textures: its texture info (three 16-byte rows from 0x292EB0,
    // their groups the menu's), the read background's "btlmenu.img" loaded after the menu's old textures are
    // dropped and the texture list cleaned, its blocks entered; Atla's messages ("atrames.bin", world.h:
    // atoraMesFile) and the menus' messages ("allmenu.mes", set as the menu's messages), the message window off
    // and the menu's step 1.
    DC_ROUTINE(0x1f59c0, "BattleMenuTexEnter__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        constexpr uint32_t kGetPackFile = 0x13f720;
        const auto local = [&](uint32_t off) -> uint32_t & { return word(call, call.sp() + off); };
        const auto pack = [&](uint32_t name, uint32_t ret) {
            r[4].ud[0] = sx(word(call, r[16].uw[0] + 0x8c));
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = sx(name);
            r[6] = {};
            return call.callGuest(8, kGetPackFile, ret); // GetPackFile
        };
        switch (call.from)
        {
        case 0x1f59dc: goto copy;
        case 0x1f5a14: goto read;
        case 0x1f5a30: goto image;
        case 0x1f5a50: goto deleted;
        case 0x1f5a60: goto cleaned;
        case 0x1f5a78: goto loaded;
        case 0x1f5a80: goto entered;
        case 0x1f5a98: goto atlaMes;
        case 0x1f5ab4: goto menuMes;
        case 0x1f5ac8: goto mesSet;
        case 0x1f5aec: goto out;
        default: break;
        }
        call.open(0x60, saves);
        r[2].ud[0] = 0x290000;
        r[5].ud[0] = sx(0x292eb0);
        r[4].ud[0] = sx(call.sp() + 0x20);
        r[3].ud[0] = 3;
    copy:
        bozo::load128(call.ram, call.ctx, call.rt, r[5].uw[0], &r[2]);
        r[5].ud[0] = sx(r[5].uw[0] + 0x10);
        r[3].ud[0] = sx(r[3].uw[0] - 1);
        bozo::store128(call.ram, call.ctx, call.rt, r[4].uw[0], &r[2]);
        r[4].ud[0] = sx(r[4].uw[0] + 0x10);
        if (sd(r[3].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x1f59dc))
                return;
            goto copy;
        }
        r[2].ud[0] = sx(gpWord(call, kParam0));
        local(0x24) = r[2].uw[0];
        local(0x30) = r[2].uw[0];
        local(0x3c) = r[2].uw[0];
        r[4] = {};
        if (call.callGuest(8, 0x13ec60, 0x1f5a14)) // GetReadBGFile
            return;
    read:
        r[16] = r[2];
        if (pack(0x29d598, 0x1f5a30)) // "btlmenu.img"
            return;
    image:
        local(0x38) = r[2].uw[0];
        r[4].ud[0] = sx(call.sp() + 0x58);
        r[2].ud[0] = dword(call, call.gpRelative(-0x77a8));
        dword(call, r[4].uw[0]) = r[2].ud[0];
        r[2].ud[0] = sx(gpWord(call, kParam0));
        local(0x58) = r[2].uw[0];
        if (call.callGuest(8, 0x22d130, 0x1f5a50)) // MenuTextureDelete
            return;
    deleted:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = sx(kTextures);
        if (call.callGuest(8, 0x133a60, 0x1f5a60)) // the texture list cleaned
            return;
    cleaned:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = sx(kTextures);
        r[5].ud[0] = sx(0xffffffff);
        r[6].ud[0] = sx(call.sp() + 0x20);
        if (call.callGuest(8, 0x1340c0, 0x1f5a78)) // CTextureManager::LoadTextureBlockEX
            return;
    loaded:
        if (call.callGuest(8, 0x1f58a0, 0x1f5a80)) // BtlMenuTexBlockEnter
            return;
    entered:
        if (pack(0x29d5a8, 0x1f5a98)) // "atrames.bin"
            return;
    atlaMes:
        world().atoraMesFile = r[2].uw[0];
        if (pack(0x29d5b8, 0x1f5ab4)) // "allmenu.mes"
            return;
    menuMes:
        r[16] = r[2];
        r[4] = {};
        r[5] = r[16];
        if (call.callGuest(8, 0x22c140, 0x1f5ac8)) // InitMenuMesSet
            return;
    mesSet:
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1da23e8) = 0;
        r[2].ud[0] = 1;
        gpWord(call, kStepB) = 1;
        r[2].ud[0] = 0x1d90000;
        r[4].ud[0] = sx(kMes);
        r[5] = r[16];
        if (call.callGuest(8, 0x20b5d0, 0x1f5aec)) // MenuClsMes::SetBuffInfo
            return;
    out:
        call.close(0x60, saves);
    }
    DC_RESUMES(0x1f59c0, 0x1f59dc, 0x1f5a14, 0x1f5a30, 0x1f5a50, 0x1f5a60, 0x1f5a78, 0x1f5a80, 0x1f5a98, 0x1f5ab4,
               0x1f5ac8, 0x1f5aec);

    // void ExitBattleMenu(int): the main menu closed. The status' items (gp - 0x6AA0's count, from +0xE) past 131
    // dropped (-1) and the rest counted, likewise its three attachments (+2, their counts at +8) with their counts
    // added, the total kept at +1; the menu's textures thrown out (0x292EE0's list of the menu's four texture blocks
    // and the help's), the texture buffer and list cleaned, the item step and the weapon level-up's sound reset; from
    // the town (mode 0) the dungeon menu's textures reloaded (0x292F00's info); the music's volume back, the
    // background reads reset, the pad's repeat and menu mode off.
    DC_ROUTINE(0x1f5b00, "ExitBattleMenu__Fi", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        const auto textures = [&](uint32_t ret, uint32_t target) {
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = sx(kTextures);
            return call.callGuest(8, target, ret);
        };
        switch (call.from)
        {
        case 0x1f5b20: goto item;
        case 0x1f5b70: goto attachment;
        case 0x1f5c1c: goto deleted;
        case 0x1f5c2c: goto buffer;
        case 0x1f5c3c: goto list;
        case 0x1f5c4c: goto itemStep;
        case 0x1f5c5c: goto levelUp;
        case 0x1f5ca8: goto volume;
        case 0x1f5cb4: goto reads;
        case 0x1f5cbc: goto repeat;
        case 0x1f5ccc: goto modeOff;
        case 0x1f5cdc: goto out;
        default: break;
        }
        call.open(0x50, saves);
        r[4] = {};
        r[2].ud[0] = sx(gpWord(call, kStatusB));
        r[5].ud[0] = sx(r[2].uw[0] + 0xe);
        r[3] = {};
        goto itemsTest;
    item:
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int16_t>{call.ram, r[5].uw[0]}));
        r[2].ud[0] = sd(r[2].ud[0]) < 132 ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[4].ud[0] = sx(r[4].uw[0] + 1);
        }
        else
        {
            r[2].ud[0] = sx(0xffffffff);
            *Ptr<uint16_t>{call.ram, r[5].uw[0]} = 0xffff;
        }
        r[3].ud[0] = sx(r[3].uw[0] + 1);
        r[5].ud[0] = sx(r[5].uw[0] + 2);
    itemsTest:
        r[6].ud[0] = sx(gpWord(call, kStatusB));
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int8_t>{call.ram, r[6].uw[0]}));
        r[2].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1f5b20))
                return;
            goto item;
        }
        r[5].ud[0] = sx(r[6].uw[0] + 2);
        r[6] = {};
        goto attachmentsTest;
    attachment:
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int16_t>{call.ram, r[5].uw[0]}));
        r[2].ud[0] = sd(r[2].ud[0]) < 132 ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[3].ud[0] = sx(gpWord(call, kStatusB));
            r[2].ud[0] = sx(r[6].uw[0] << 1);
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int16_t>{call.ram, r[2].uw[0] + 8}));
            r[4].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
        }
        else
        {
            r[2].ud[0] = sx(0xffffffff);
            *Ptr<uint16_t>{call.ram, r[5].uw[0]} = 0xffff;
            r[3].ud[0] = sx(gpWord(call, kStatusB));
            r[2].ud[0] = sx(r[6].uw[0] << 1);
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            *Ptr<uint16_t>{call.ram, r[2].uw[0] + 8} = 0;
        }
        r[6].ud[0] = sx(r[6].uw[0] + 1);
        r[5].ud[0] = sx(r[5].uw[0] + 2);
    attachmentsTest:
        r[2].ud[0] = sd(r[6].ud[0]) < 3 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1f5b70))
                return;
            goto attachment;
        }
        r[2].ud[0] = sx(gpWord(call, kStatusB));
        byte(call, r[2].uw[0] + 1) = static_cast<uint8_t>(r[4].uw[0]);
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = sx(0x292ee0);
        r[4].ud[0] = sx(call.sp() + 0x10);
        bozo::load128(call.ram, call.ctx, call.rt, r[2].uw[0], &r[3]);
        r[2].ud[0] = dword(call, r[2].uw[0] + 0x10);
        bozo::store128(call.ram, call.ctx, call.rt, r[4].uw[0], &r[3]);
        dword(call, r[4].uw[0] + 0x10) = r[2].ud[0];
        r[2].ud[0] = sx(gpWord(call, kParam0));
        word(call, call.sp() + 0x10) = r[2].uw[0];
        r[2].ud[0] = sx(gpWord(call, kParam1));
        word(call, call.sp() + 0x14) = r[2].uw[0];
        r[2].ud[0] = sx(world().itemMenuTexBlock);
        word(call, call.sp() + 0x18) = r[2].uw[0];
        r[2].ud[0] = sx(w.mainMenuTexBlock3);
        word(call, call.sp() + 0x1c) = r[2].uw[0];
        r[2].ud[0] = sx(gpWord(call, kParam4));
        word(call, call.sp() + 0x20) = r[2].uw[0];
        if (call.callGuest(8, 0x22d130, 0x1f5c1c)) // MenuTextureDelete
            return;
    deleted:
        if (textures(0x1f5c2c, 0x1337f0)) // CTextureManager::CleanUpBuffer
            return;
    buffer:
        if (textures(0x1f5c3c, 0x133a60)) // CTextureManager::CleanUpTextureList
            return;
    list:
        r[2].ud[0] = 0x1db0000;
        r[4].ud[0] = sx(kItemStep);
        if (call.callGuest(8, 0x235650, 0x1f5c4c)) // CMenuItemStep::Initialize
            return;
    itemStep:
        r[2].ud[0] = 0x1db0000;
        r[4].ud[0] = sx(kLevelUp);
        if (call.callGuest(8, 0x236f90, 0x1f5c5c)) // CWeaponLevelUp::CheckSnd
            return;
    levelUp:
        r[2].ud[0] = sx(gpWord(call, kMode));
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = 0x290000;
            r[2].ud[0] = sx(0x292f00);
            r[6].ud[0] = sx(call.sp() + 0x30);
            bozo::load128(call.ram, call.ctx, call.rt, r[2].uw[0], &r[3]);
            r[2].ud[0] = dword(call, r[2].uw[0] + 0x10);
            bozo::store128(call.ram, call.ctx, call.rt, r[6].uw[0], &r[3]);
            dword(call, r[6].uw[0] + 0x10) = r[2].ud[0];
            r[2].ud[0] = sx(gpWord(call, kParam0));
            word(call, call.sp() + 0x34) = r[2].uw[0];
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = sx(kTextures);
            r[5].ud[0] = sx(0xffffffff);
            if (call.callGuest(8, 0x133f20, 0x1f5ca8)) // CTextureManager::LoadTextureBlock
                return;
        }
    volume:
        r[4].ud[0] = sx(w.menuBgmVolume);
        if (call.callGuest(8, 0x159d20, 0x1f5cb4)) // SndSetBgmVol
            return;
    reads:
        if (call.callGuest(8, 0x13ea50, 0x1f5cbc)) // InitReadBG
            return;
    repeat:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = sx(kPad);
        if (call.callGuest(8, 0x12b8f0, 0x1f5ccc)) // CGamePad::AutoRepeatOff
            return;
    modeOff:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = sx(kPad);
        if (call.callGuest(8, 0x12b930, 0x1f5cdc)) // CGamePad::MenuModeOff
            return;
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x1f5b00, 0x1f5b20, 0x1f5b70, 0x1f5c1c, 0x1f5c2c, 0x1f5c3c, 0x1f5c4c, 0x1f5c5c, 0x1f5ca8, 0x1f5cb4,
               0x1f5cbc, 0x1f5ccc, 0x1f5cdc);

    // int BattleMenuSelect(): the main menu's choice. While a weapon's level-up is shown (world.h:
    // mainMenuLevelUpShown) only keys 0x60 clear it. Else the cursor (gp - 0x6AA4) moves up (0x9000) and down
    // (0x6000) round the modes (GetMenuModeMax), a sound on a move; OK (0x40) takes the mode from 0x292F60's two
    // lists (the dungeon's, the town's) and opens it through a jump table (0x29D720, 9 modes): the characters (in
    // the dungeon not while the player's state at +0x18B10 is 0..5: a buzz, and nothing opens), the weapons, the
    // items, Atla's (the map's or the dungeon's place, 0..5), the move (by the game's flag: 0xB buzzes), the
    // options, the save and the manual; the throw marks' frame set to the mode's + 8, the mark on. Cancel (0x20)
    // sets the marks to close (0x1C). Returns 1.
    DC_ROUTINE(0x1f6b20, "BattleMenuSelect__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        const auto down = [&](uint32_t bit, uint32_t ret) {
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = sx(kPad);
            r[5].ud[0] = bit;
            return call.callGuest(8, 0x12b870, ret); // CGamePad::Down
        };
        const auto se = [&](uint32_t n, uint32_t ret) {
            r[4].ud[0] = n;
            return call.callGuest(8, 0x22cef0, ret); // ComMenuSePlay
        };
        uint32_t target = 0;
        switch (call.from)
        {
        case 0x1f6b50: goto levelUpKey;
        case 0x1f6b74: goto counted;
        case 0x1f6b8c: goto up;
        case 0x1f6bc8: goto downKey;
        case 0x1f6c0c: goto moved;
        case 0x1f6c20: goto ok;
        case 0x1f6c38: goto lists;
        case 0x1f6ee4: case 0x1f6d1c: case 0x1f6d08: case 0x1f6cb4: case 0x1f6d30: case 0x1f6de8: case 0x1f6e64:
        case 0x1f6e80: case 0x1f6ea0:
            target = call.from;
            goto jump;
        case 0x1f6ce8: goto buzzed;
        case 0x1f6d00: case 0x1f6d14: case 0x1f6d28: case 0x1f6de0: case 0x1f6e78: case 0x1f6e98: goto opened;
        case 0x1f6da0: goto atlaMap;
        case 0x1f6dd4: goto atla1;
        case 0x1f6df0: goto flag;
        case 0x1f6e38: goto buzzed;
        case 0x1f6e58: goto moveOpened;
        case 0x1f6f04: goto done;
        case 0x1f6f20: goto cancel;
        case 0x1f6f34: goto cancelled;
        default: break;
        }
        call.open(0x90, saves);
        r[2].ud[0] = sx(w.mainMenuLevelUpShown);
        if (r[2].ud[0] != 0)
        {
            if (down(0x60, 0x1f6b50))
                return;
            goto levelUpKey;
        }
        r[16].ud[0] = sx(world().battleMenuCursor);
        if (call.callGuest(8, 0x1f40a0, 0x1f6b74)) // GetMenuModeMax
            return;
        goto counted;
    levelUpKey:
        if (r[2].ud[0] != 0)
            w.mainMenuLevelUpShown = 0;
        r[2].ud[0] = 1;
        goto out;
    counted:
        r[17] = r[2];
        if (down(0x9000, 0x1f6b8c))
            return;
    up:
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = sx(world().battleMenuCursor - 1);
            world().battleMenuCursor = r[2].uw[0];
            r[2].ud[0] = sx(world().battleMenuCursor);
            if (sd(r[2].ud[0]) < 0)
            {
                r[2].ud[0] = sx(r[17].uw[0] - 1);
                world().battleMenuCursor = r[2].uw[0];
            }
        }
        if (down(0x6000, 0x1f6bc8))
            return;
    downKey:
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = sx(world().battleMenuCursor + 1);
            world().battleMenuCursor = r[2].uw[0];
            r[3].ud[0] = sx(world().battleMenuCursor);
            r[2].ud[0] = sx(r[17].uw[0] - 1);
            r[1].ud[0] = sd(r[2].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
                world().battleMenuCursor = 0;
        }
        r[2].ud[0] = sx(world().battleMenuCursor);
        if (r[16].ud[0] != r[2].ud[0])
        {
            if (se(0, 0x1f6c0c))
                return;
        }
    moved:
        if (down(0x40, 0x1f6c20))
            return;
    ok:
        if (r[2].ud[0] == 0)
            goto cancelKey;
        r[2].ud[0] = 0x290000;
        r[5].ud[0] = sx(0x292f60);
        r[4].ud[0] = sx(call.sp() + 0x30);
        r[3].ud[0] = 4;
    lists:
        bozo::load128(call.ram, call.ctx, call.rt, r[5].uw[0], &r[2]);
        r[5].ud[0] = sx(r[5].uw[0] + 0x10);
        r[3].ud[0] = sx(r[3].uw[0] - 1);
        bozo::store128(call.ram, call.ctx, call.rt, r[4].uw[0], &r[2]);
        r[4].ud[0] = sx(r[4].uw[0] + 0x10);
        if (sd(r[3].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x1f6c38))
                return;
            goto lists;
        }
        r[4].ud[0] = sx(gpWord(call, kMode));
        r[2].ud[0] = sx(r[4].uw[0] << 5);
        r[3].ud[0] = sx(r[2].uw[0] + call.sp());
        r[2].ud[0] = sx(world().battleMenuCursor);
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x30));
        world().battleMenuCommand = r[2].uw[0];
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1da0c28) = 0;
        r[7].ud[0] = sx(gpWord(call, kStatus));
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int8_t>{call.ram, r[7].uw[0] + 4}));
        r[16].ud[0] = sx(gpWord(call, kBuffer));
        r[6].ud[0] = sx(world().battleMenuCommand);
        r[1].ud[0] = r[6].ud[0] < 9 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto opened;
        r[2].ud[0] = 0x2a0000;
        r[3].ud[0] = sx(0x29d720);
        r[2].ud[0] = sx((r[6].uw[0] << 2) + r[3].uw[0]);
        r[2].ud[0] = sx(word(call, r[2].uw[0]));
        target = r[2].uw[0];
        if (call.checkpoint(8, target))
            return;
    jump:
        switch (target)
        {
        case 0x1f6ee4: goto opened;
        case 0x1f6cb4: goto chara;
        case 0x1f6d08: goto weapons;
        case 0x1f6d1c: goto items;
        case 0x1f6d30: goto atla;
        case 0x1f6de8: goto move;
        case 0x1f6e64: goto option;
        case 0x1f6e80: goto save;
        case 0x1f6ea0: goto manual;
        default: break;
        }
        call.callGuest(8, target, 0); // never: the table holds only these
        return;
    chara:
        if (r[4].ud[0] == 0)
        {
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = sx(r[7].uw[0] + r[1].uw[0]);
            r[2].ud[0] = sx(word(call, r[7].uw[0] + 0x8b10));
            r[1].ud[0] = sd(r[2].ud[0]) < 6 ? 1 : 0;
            if (r[1].ud[0] != 0 && sd(r[2].ud[0]) >= 0)
            {
                if (se(2, 0x1f6ce8))
                    return;
                goto buzzed;
            }
        }
        r[4] = r[16];
        if (call.callGuest(8, 0x1f72e0, 0x1f6d00)) // InitMenuChara
            return;
        goto opened;
    weapons:
        r[4] = {};
        if (call.callGuest(8, 0x1fc750, 0x1f6d14)) // InitWeaponSelect
            return;
        goto opened;
    items:
        r[4] = {};
        if (call.callGuest(8, 0x2025e0, 0x1f6d28)) // InitItemMode
            return;
        goto opened;
    atla:
        r[3].ud[0] = sx(call.sp() + 0x78);
        r[2].ud[0] = dword(call, call.gpRelative(-0x77a0));
        dword(call, r[3].uw[0]) = r[2].ud[0];
        r[2].ud[0] = sx(gpWord(call, kParam0));
        word(call, call.sp() + 0x78) = r[2].uw[0];
        r[2].ud[0] = sx(gpWord(call, kParam1));
        word(call, call.sp() + 0x7c) = r[2].uw[0];
        r[17] = {};
        r[2].ud[0] = 1;
        if (r[4].ud[0] == r[2].ud[0])
        {
            r[4].ud[0] = sx(gpWord(call, -0x72d8));
            if (call.callGuest(8, 0x22bd10, 0x1f6da0)) // GetNowMapTransAtraMap
                return;
            goto atlaMap;
        }
        if (r[4].ud[0] == 0)
        {
            r[17].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int8_t>{call.ram, r[7].uw[0]}));
            if (sd(r[17].ud[0]) < 0)
                r[17] = {};
            r[2].ud[0] = sd(r[17].ud[0]) < 6 ? 1 : 0;
            if (r[2].ud[0] == 0)
                r[17] = {};
        }
        goto atlaPlace;
    atlaMap:
        r[17] = r[2];
        if (sd(r[17].ud[0]) >= 0)
        {
            r[1].ud[0] = sd(r[17].ud[0]) < 6 ? 1 : 0;
            if (r[1].ud[0] != 0)
                goto atlaPlace;
        }
        r[17] = {};
    atlaPlace:
        r[4].ud[0] = sx(gpWord(call, kMode));
        r[5] = r[17];
        r[6].ud[0] = sx(call.sp() + 0x78);
        r[7] = r[16];
        if (call.callGuest(8, 0x21a130, 0x1f6dd4)) // InitMenuAtora1
            return;
    atla1:
        r[4] = r[17];
        if (call.callGuest(8, 0x21a440, 0x1f6de0)) // InitMenuAtoraSelect
            return;
        goto opened;
    move:
        if (call.callGuest(8, 0x20bec0, 0x1f6df0)) // NowGetGameFlagForBtlMenu
            return;
    flag:
        if (r[2].ud[0] != 0)
        {
            r[4].ud[0] = 2;
            if (r[2].ud[0] != 2)
            {
                r[3].ud[0] = 0xa;
                if (r[2].ud[0] != 0xa)
                {
                    r[3].ud[0] = 1;
                    if (r[2].ud[0] != 1)
                    {
                        r[3].ud[0] = 0xb;
                        if (r[2].ud[0] == 0xb)
                        {
                            if (call.callGuest(8, 0x22cef0, 0x1f6e38)) // ComMenuSePlay (2)
                                return;
                            goto buzzed;
                        }
                    }
                }
            }
        }
        r[4] = r[2];
        r[5].ud[0] = sx(gpWord(call, kParam1));
        r[6] = r[16];
        if (call.callGuest(8, 0x207ef0, 0x1f6e58)) // InitMenuMove
            return;
    moveOpened:
        byte(call, call.gpRelative(kHelpOn)) = 0;
        goto opened;
    option:
        r[4].ud[0] = 1;
        r[5].ud[0] = sx(gpWord(call, kParam1));
        r[6] = r[16];
        if (call.callGuest(8, 0x21e4d0, 0x1f6e78)) // InitMenuOption
            return;
        goto opened;
    save:
        byte(call, call.gpRelative(kHelpOn)) = 0;
        r[4].ud[0] = 1;
        r[5].ud[0] = sx(gpWord(call, kParam1));
        r[6] = r[16];
        if (call.callGuest(8, 0x21fb10, 0x1f6e98)) // InitMenuSave
            return;
        goto opened;
    manual:
        byte(call, call.gpRelative(kHelpOn)) = 0;
        r[2].ud[0] = 0x290000;
        r[3].ud[0] = sx(0x292fa0);
        r[4].ud[0] = sx(call.sp() + 0x80);
        r[2].ud[0] = dword(call, r[3].uw[0]);
        f[0] = word(call, r[3].uw[0] + 8);
        dword(call, r[4].uw[0]) = r[2].ud[0];
        word(call, r[4].uw[0] + 8) = f[0];
        r[2].ud[0] = sx(gpWord(call, kParam1));
        word(call, call.sp() + 0x80) = r[2].uw[0];
        r[2].ud[0] = sx(world().itemMenuTexBlock);
        word(call, call.sp() + 0x84) = r[2].uw[0];
        r[2].ud[0] = sx(w.mainMenuTexBlock3);
        word(call, call.sp() + 0x88) = r[2].uw[0];
        r[5] = r[16];
        if (call.callGuest(8, 0x20b070, 0x1f6ee4)) // BattleManualInit
            return;
    opened:
        r[2].ud[0] = sx(world().battleMenuCommand + 8);
        gpWord(call, kThrowA) = r[2].uw[0];
        r[4].ud[0] = 1;
        world().menuScreenFade = 1;
        gpWord(call, kLevelUpA) = 0;
        if (call.callGuest(8, 0x22cef0, 0x1f6f04))
            return;
        goto done;
    cancelKey:
        if (down(0x20, 0x1f6f20))
            return;
    cancel:
        if (r[2].ud[0] == 0)
            goto done;
        if (se(2, 0x1f6f34))
            return;
    cancelled:
        r[2].ud[0] = 0x1c;
        gpWord(call, kThrowA) = 0x1c;
    done:
        r[2].ud[0] = 1;
        goto out;
    buzzed:
        r[2].ud[0] = 1;
    out:
        call.close(0x90, saves);
    }
    DC_RESUMES(0x1f6b20, 0x1f6b50, 0x1f6b74, 0x1f6b8c, 0x1f6bc8, 0x1f6c0c, 0x1f6c20, 0x1f6c38, 0x1f6cb4, 0x1f6ce8,
               0x1f6d00, 0x1f6d08, 0x1f6d14, 0x1f6d1c, 0x1f6d28, 0x1f6d30, 0x1f6da0, 0x1f6dd4, 0x1f6de0, 0x1f6de8,
               0x1f6df0, 0x1f6e38, 0x1f6e58, 0x1f6e64, 0x1f6e78, 0x1f6e80, 0x1f6e98, 0x1f6ea0, 0x1f6ee4, 0x1f6f04,
               0x1f6f20, 0x1f6f34);

    // void DrawBtlMenuBar(): the main menu's icon bar. Its alpha: while the marks open (menuScreenFade on, gp - 0x77E0
    // -1) 10 * the level-up's fade (gp - 0x6A7C, a float); closing (on 1 or the marks at 0x1C) 128 less that, at
    // least 0; else 128. The game's flag read (NowGetGameFlagForBtlMenu), the icons' info for the mode
    // (BtlMenuMekeIconInfo), then each icon at its place (0x1D90420's x and y floats; y + 3): half alpha while a
    // level-up is shown (world.h: mainMenuLevelUpShown), none while a mode's marks (1..8) show; the cursor's icon
    // raised (x - 10, y - 1), lit and fully opaque. Icons without a picture (< 0) are skipped.
    DC_ROUTINE(0x1f4250, "DrawBtlMenuBar__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0xa0}, {30, 0x90}, {23, 0x80}, {22, 0x70},
                                                                    {21, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30},
                                                                    {17, 0x20}, {16, 0x10}};
        constexpr uint32_t kFptosi = 0x1110b0;
        switch (call.from)
        {
        case 0x1f42b8: goto fadeIn;
        case 0x1f4308: goto fadeOut;
        case 0x1f4330: goto flagged;
        case 0x1f4338: goto counted;
        case 0x1f434c: goto info;
        case 0x1f4358: goto icon;
        case 0x1f43b4: goto x;
        case 0x1f43f0: goto y;
        case 0x1f443c: goto raisedX;
        case 0x1f4464: goto raisedY;
        case 0x1f4498: goto drawn;
        default: break;
        }
        call.open(0xd0, saves);
        word(call, call.sp() + 4) = f[21];
        word(call, call.sp()) = f[20];
        r[17].ud[0] = sx(world().menuScreenFade);
        if (r[17].ud[0] != 0)
        {
            r[3].ud[0] = sx(gpWord(call, kThrowA));
            r[2].ud[0] = sx(0xffffffff);
            if (r[3].ud[0] != r[2].ud[0])
                goto closing;
        }
        r[2].ud[0] = 0x41200000;
        f[1] = 0x41200000; // 10.0f
        f[0] = gpWord(call, kLevelUpA);
        f[12] = bozo::fmul(call.ctx, f[1], f[0]);
        if (call.callGuest(8, kFptosi, 0x1f42b8))
            return;
    fadeIn:
        r[16] = r[2];
        r[2].ud[0] = sd(r[16].ud[0]) < 128 ? 1 : 0;
    closing:
        r[2].ud[0] = 1;
        if (r[17].ud[0] != r[2].ud[0])
        {
            r[3].ud[0] = sx(gpWord(call, kThrowA));
            r[2].ud[0] = 0x1c;
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[16].ud[0] = 0x80;
                goto alpha;
            }
        }
        r[2].ud[0] = 0x43000000;
        f[2] = 0x43000000; // 128.0f
        r[2].ud[0] = 0x41200000;
        f[1] = 0x41200000;
        f[0] = gpWord(call, kLevelUpA);
        f[0] = bozo::fmul(call.ctx, f[1], f[0]);
        f[12] = bozo::fsub(call.ctx, f[2], f[0]);
        if (call.callGuest(8, kFptosi, 0x1f4308))
            return;
    fadeOut:
        r[16] = r[2];
        if (sd(r[16].ud[0]) < 0)
            r[16] = {};
    alpha:
        r[4].ud[0] = sx(gpWord(call, kMode));
        if (call.callGuest(8, 0x20bec0, 0x1f4330)) // NowGetGameFlagForBtlMenu
            return;
    flagged:
        if (call.callGuest(8, 0x1f40a0, 0x1f4338)) // GetMenuModeMax
            return;
    counted:
        r[30] = r[2];
        r[4].ud[0] = sx(call.sp() + 0xb0);
        r[5].ud[0] = sx(gpWord(call, kMode));
        if (call.callGuest(8, 0x1f4160, 0x1f434c)) // BtlMenuMekeIconInfo
            return;
    info:
        r[18] = {};
        goto iconsTest;
    icon:
        r[17] = r[16];
        r[22].ud[0] = 0x80;
        r[2].ud[0] = sx(w.mainMenuLevelUpShown);
        if (r[2].ud[0] != 0)
            r[22].ud[0] = 0x40;
        r[20].ud[0] = sx(gpWord(call, kThrowA));
        r[1].ud[0] = 0 < sd(r[20].ud[0]) ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[1].ud[0] = sd(r[20].ud[0]) < 9 ? 1 : 0;
            if (r[1].ud[0] != 0)
                r[17] = {};
        }
        r[19] = {};
        r[21].ud[0] = sx(r[18].uw[0] << 3);
        r[2].ud[0] = sx(0x1d90420 + r[21].uw[0]);
        f[20] = word(call, r[2].uw[0]);
        f[12] = f[20];
        if (call.callGuest(8, kFptosi, 0x1f43b4))
            return;
    x:
        r[23] = r[2];
        r[2].ud[0] = sx(0x1d90424 + r[21].uw[0]);
        f[21] = word(call, r[2].uw[0]);
        r[2].ud[0] = 0x40000000;
        f[0] = 0x40000000; // 2.0f
        f[1] = bozo::fadd(call.ctx, f[0], f[21]);
        r[2].ud[0] = 0x3f800000;
        f[0] = 0x3f800000; // 1.0f
        f[12] = bozo::fadd(call.ctx, f[0], f[1]);
        if (call.callGuest(8, kFptosi, 0x1f43f0))
            return;
    y:
        r[3].ud[0] = sx(world().battleMenuCursor);
        if (r[18].ud[0] != r[3].ud[0])
            goto place;
        r[2].ud[0] = sx(0xffffffff);
        if (r[20].ud[0] != r[2].ud[0])
        {
            r[2].ud[0] = 0x1c;
            if (r[20].ud[0] != r[2].ud[0])
                goto raise;
        }
        r[2].ud[0] = 0xd;
    raise:
        r[19].ud[0] = 1;
        r[2].ud[0] = 0x41200000;
        f[0] = 0x41200000;
        f[12] = bozo::fsub(call.ctx, f[20], f[0]);
        if (call.callGuest(8, kFptosi, 0x1f443c))
            return;
    raisedX:
        r[23] = r[2];
        r[2].ud[0] = 0x3f800000;
        f[1] = 0x3f800000;
        r[2].ud[0] = 0x40000000;
        f[0] = 0x40000000;
        f[0] = bozo::fsub(call.ctx, f[21], f[0]);
        f[12] = bozo::fadd(call.ctx, f[1], f[0]);
        if (call.callGuest(8, kFptosi, 0x1f4464))
            return;
    raisedY:
        r[17].ud[0] = 0x80;
    place:
        r[3].ud[0] = sx(r[18].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + call.sp());
        r[6].ud[0] = sx(word(call, r[3].uw[0] + 0xb0));
        if (sd(r[6].ud[0]) < 0)
            goto drawn;
        r[4] = r[23];
        r[5] = r[2];
        r[7] = r[19];
        r[8] = r[22];
        r[9] = r[17];
        if (call.callGuest(8, 0x22dfa0, 0x1f4498)) // DrawMainMenuIcon
            return;
    drawn:
        r[18].ud[0] = sx(r[18].uw[0] + 1);
    iconsTest:
        r[3].ud[0] = sd(r[18].ud[0]) < sd(r[30].ud[0]) ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1f4358))
                return;
            goto icon;
        }
        f[21] = word(call, call.sp() + 4);
        f[20] = word(call, call.sp());
        call.close(0xd0, saves);
    }
    DC_RESUMES(0x1f4250, 0x1f42b8, 0x1f4308, 0x1f4330, 0x1f4338, 0x1f434c, 0x1f4358, 0x1f43b4, 0x1f43f0, 0x1f443c,
               0x1f4464, 0x1f4498);

    // void BtlMenuTexBlockEnter(): the battle menu's textures by name from the menu's block (or any): "charaface",
    // "btstatus2", "wepicon" (any), "itemicon", "perbrd", "wepstatus", "vilname" and "viltag" (any); all but
    // "perbrd" and "wepstatus" left guest RAM (world.h: charaFaceTexture, btStatus2Texture, weaponIconTexture,
    // itemIconTexture, atoraVilName, atoraVilTag).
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
            {0x29d530, false, -0x685c, 0x1f5944}, {0x29d538, false, -0x6ad4, 0x1f5964},
            {0x29d548, true, 0, 0x1f5984},        {0x29d550, true, 0, 0x1f59a4},
        };
        // The texture got (v0) kept: at its gp word, or native (world.h: charaFaceTexture, btStatus2Texture,
        // weaponIconTexture, itemIconTexture, atoraVilName, atoraVilTag).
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
            r[6].ud[0] = kNamed[i].any ? sx(0xffffffff) : sx(gpWord(call, kParam0));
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
                gpWord(call, kLevelUpA) = 0;
                return;
            }
            f[1] = gpWord(call, kLevelUpA);
            r[2].ud[0] = 0x3f800000;
            f[0] = 0x3f800000; // 1.0f
            f[0] = bozo::fadd(call.ctx, f[1], f[0]);
            gpWord(call, kLevelUpA) = f[0];
        }
    }

    // void ForBackMenu(): back to the icon bar from a screen: the fade 0, the back-out flag -1, the help on, two
    // message windows and ten lines cleared (-1), the alpha 128; the command from the screen's (gp - 0x77E0 - 16)
    // and the cursor's place by its icon (GetMenuIconPos, -40 / +20) at 0x1D90460.
    DC_ROUTINE(0x1f7200, "ForBackMenu__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1f7244: goto line;
        case 0x1f7298: goto placed;
        default: break;
        }
        call.open(0x20, saves);
        gpWord(call, kLevelUpA) = 0;
        r[4].ud[0] = sx(0xffffffff);
        world().menuScreenFade = 0xffffffff;
        r[3].ud[0] = 1;
        *Ptr<uint8_t>{call.ram, call.gpRelative(kHelpOn)} = 1;
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1da224c) = 0xffffffff;
        word(call, 0x1da0be4) = 0xffffffff;
        r[3].ud[0] = 0x80;
        word(call, 0x1da2264) = 0x80;
        r[5] = {};
        goto linesTest;
    line:
        r[4].ud[0] = sx(0xffffffff);
        r[6].ud[0] = sx(r[5].uw[0] << 2);
        r[3].ud[0] = sx(0x1da2270 + r[6].uw[0]);
        word(call, r[3].uw[0]) = 0xffffffff;
        r[3].ud[0] = sx(0x1da2298 + r[6].uw[0]);
        word(call, r[3].uw[0]) = 0xffffffff;
        r[5].ud[0] = sx(r[5].uw[0] + 1);
    linesTest:
        r[3].ud[0] = sd(r[5].ud[0]) < 10 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1f7244))
                return;
            goto line;
        }
        r[3].ud[0] = sx(gpWord(call, kThrowA) - 16);
        w.battleMenuCommand = r[3].uw[0];
        r[4].ud[0] = sx(world().battleMenuCursor);
        r[5].ud[0] = sx(call.sp() + 0x18);
        if (call.callGuest(8, 0x1f4110, 0x1f7298)) // GetMenuIconPos
            return;
    placed:
        r[3].ud[0] = sx(word(call, call.sp() + 0x18) - 40);
        f[0] = bozo::ps2f::fromInt(r[3].uw[0]);
        r[1].ud[0] = 0x1d90000;
        word(call, 0x1d90460) = f[0];
        r[3].ud[0] = sx(word(call, call.sp() + 0x1c) + 0x14);
        f[0] = bozo::ps2f::fromInt(r[3].uw[0]);
        word(call, 0x1d90464) = f[0];
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1f7200, 0x1f7244, 0x1f7298);

    // void InitItemTrushStart(): once the read is in, the menu's textures (0x1F59C0); from the town the party's
    // character 0; the item mode for that character, the screen's back command (the command + 8), the back-out
    // flag 1, the fade 0.
    DC_ROUTINE(0x202c10, "InitItemTrushStart__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x202c20: goto synced;
        case 0x202c30: goto textured;
        case 0x202c5c: goto started;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x13ee30, 0x202c20)) // ReadBGSync
            return;
    synced:
        if (r[2].ud[0] != 0)
            goto out;
        if (call.callGuest(8, 0x1f59c0, 0x202c30))
            return;
    textured:
        r[3].ud[0] = sx(gpWord(call, kMode));
        r[2].ud[0] = 1;
        if (r[3].ud[0] == r[2].ud[0])
        {
            r[2].ud[0] = sx(gpWord(call, kStatus));
            *Ptr<uint8_t>{call.ram, r[2].uw[0] + 4} = 0;
        }
        r[2].ud[0] = sx(gpWord(call, kStatus));
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int8_t>{call.ram, r[2].uw[0] + 4}));
        r[4] = {};
        if (call.callGuest(8, 0x2025e0, 0x202c5c)) // InitItemMode
            return;
    started:
        r[3].ud[0] = sx(w.battleMenuCommand + 8);
        gpWord(call, kThrowA) = r[3].uw[0];
        r[3].ud[0] = 1;
        world().menuScreenFade = 1;
        gpWord(call, kLevelUpA) = 0;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x202c10, 0x202c20, 0x202c30, 0x202c5c);

    // void BattleMenuAppear(): the icon bar coming in: each icon (GetMenuModeMax of them, at 0x1D90420) a quarter of
    // the way to its place (GetMenuIconPos) across, by gp - 0x7D44 down, snapping within gp - 0x7D40; the fade on to
    // 19 at most. Once six are in and the read is done: the textures (0x1F59C0), the menu's step 1, the fade 0, the
    // back-out flag -1, no screen, the command 1, the cursor 0 and its place (64, 54).
    DC_ROUTINE(0x1f68c0, "BattleMenuAppear__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1f68e0: goto icon;
        case 0x1f68f0: goto placed;
        case 0x1f6984: goto counted;
        case 0x1f69d0: goto synced;
        case 0x1f69ec: goto textured;
        default: break;
        }
        call.open(0x40, saves);
        r[16] = {};
        r[17] = {};
        goto test;
    icon:
        r[4] = r[17];
        r[5].ud[0] = sx(call.sp() + 0x38);
        if (call.callGuest(8, 0x1f4110, 0x1f68f0)) // GetMenuIconPos
            return;
    placed:
        r[4].ud[0] = sx(r[17].uw[0] << 3);
        r[2].ud[0] = sx(0x1d90420);
        r[3].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        f[1] = word(call, r[3].uw[0]);
        r[2].ud[0] = sx(word(call, call.sp() + 0x38));
        f[0] = r[2].uw[0];
        f[3] = bozo::ps2f::fromInt(f[0]);
        f[4] = bozo::fsub(call.ctx, f[3], f[1]);
        r[2].ud[0] = 0x40800000;
        f[0] = 0x40800000; // 4.0f
        f[0] = bozo::fdiv(call.ctx, f[4], f[0]);
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        word(call, r[3].uw[0]) = f[0];
        r[2].ud[0] = sx(0x1d90424 + r[4].uw[0]);
        f[0] = bozo::ps2f::fromInt(word(call, call.sp() + 0x3c));
        f[2] = word(call, r[2].uw[0]);
        f[1] = bozo::fsub(call.ctx, f[0], f[2]);
        f[0] = gpWord(call, -0x7d44);
        f[0] = bozo::fdiv(call.ctx, f[1], f[0]);
        f[0] = bozo::fadd(call.ctx, f[2], f[0]);
        word(call, r[2].uw[0]) = f[0];
        f[0] = gpWord(call, -0x7d40);
        {
            const bool lt = bozo::ps2f::lt(f[4], f[0]);
            call.leaveCondition(lt);
            if (lt)
            {
                word(call, r[3].uw[0]) = f[3];
                r[16].ud[0] = sx(r[16].uw[0] + 1);
            }
        }
        r[17].ud[0] = sx(r[17].uw[0] + 1);
    test:
        if (call.callGuest(8, 0x1f40a0, 0x1f6984)) // GetMenuModeMax
            return;
    counted:
        r[2].ud[0] = sd(r[17].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1f68e0))
                return;
            goto icon;
        }
        f[1] = gpWord(call, kLevelUpA);
        r[2].ud[0] = 0x3f800000;
        f[0] = 0x3f800000;
        f[1] = bozo::fadd(call.ctx, f[1], f[0]);
        gpWord(call, kLevelUpA) = f[1];
        r[2].ud[0] = 0x41980000;
        f[0] = 0x41980000; // 19.0f
        {
            const bool lt = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(lt);
            if (!lt)
                gpWord(call, kLevelUpA) = 0x41980000;
        }
        if (call.callGuest(8, 0x13ee30, 0x1f69d0)) // ReadBGSync
            return;
    synced:
        r[3].ud[0] = sd(r[16].ud[0]) < 6 ? 1 : 0;
        if (r[3].ud[0] != 0 || r[2].ud[0] != 0)
            goto out;
        if (call.callGuest(8, 0x1f59c0, 0x1f69ec))
            return;
    textured:
        r[4].ud[0] = 1;
        gpWord(call, kStepB) = 1;
        gpWord(call, kLevelUpA) = 0;
        r[3].ud[0] = sx(0xffffffff);
        world().menuScreenFade = 0xffffffff;
        gpWord(call, kThrowA) = 0;
        w.battleMenuCommand = 1;
        world().battleMenuCursor = 0;
        r[3].ud[0] = 0x42800000;
        r[1].ud[0] = 0x1d90000;
        word(call, 0x1d90460) = 0x42800000; // 64.0f
        r[3].ud[0] = 0x42580000;
        word(call, 0x1d90464) = 0x42580000; // 54.0f
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x1f68c0, 0x1f68e0, 0x1f68f0, 0x1f6984, 0x1f69d0, 0x1f69ec);

    // int BattleMenuAtoraKey(): the Atla screen's keys: coming in (the back-out flag 1, ToFromSelect(0)) or going
    // back (0, ToFromSelect(1): the command 4, ForBackMenu from screen 0x14), else MenuAtoraSelectKey (100: back
    // out); the fade's step; 1.
    DC_ROUTINE(0x207df0, "BattleMenuAtoraKey__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x207e24: goto in;
        case 0x207e4c: goto back;
        case 0x207e6c: goto backed;
        case 0x207e80: goto keyed;
        default: break;
        }
        call.open(0x10, saves);
        r[3].ud[0] = sx(world().menuScreenFade);
        if (r[3].ud[0] == 0)
        {
            r[4].ud[0] = 1;
            if (call.callGuest(8, 0x1f6f60, 0x207e4c)) // ToFromSelect
                return;
            goto back;
        }
        r[2].ud[0] = 1;
        if (r[3].ud[0] != r[2].ud[0])
        {
            if (call.callGuest(8, 0x21c2e0, 0x207e80)) // MenuAtoraSelectKey
                return;
            goto keyed;
        }
        r[4] = {};
        if (call.callGuest(8, 0x1f6f60, 0x207e24))
            return;
    in:
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = sx(0xffffffff);
            world().menuScreenFade = 0xffffffff;
            gpWord(call, kLevelUpA) = 0;
        }
        goto fade;
    back:
        if (r[2].ud[0] == 0)
            goto fade;
        r[2].ud[0] = 4;
        w.battleMenuCommand = 4;
        r[2].ud[0] = 0x14;
        gpWord(call, kThrowA) = 0x14;
        if (call.callGuest(8, 0x1f7200, 0x207e6c)) // ForBackMenu
            return;
    backed:
        gpWord(call, kThrowA) = 0;
        goto fade;
    keyed:
        if (r[2].ud[0] != 0)
        {
            r[3].ud[0] = 0x64;
            if (r[2].ud[0] == r[3].ud[0])
            {
                world().menuScreenFade = 0;
                gpWord(call, kLevelUpA) = 0;
            }
        }
    fade:
        fadeStep(call);
        r[2].ud[0] = 1;
        call.close(0x10, saves);
    }
    DC_RESUMES(0x207df0, 0x207e24, 0x207e4c, 0x207e6c, 0x207e80);

    // The option, save and manual screens' keys share their start: coming in (ToFromSelect(0)) or going back
    // (ToFromSelect(1), s0 its answer), then the fade's step. Each runs its screen and, once it is done and the
    // way back was taken, the command (6, 7, 8) and ForBackMenu from its screen (0x16, 0x16, 0x17).

    // void BattleMenuOptionKey(): s1 the option menu's answer (0x21E9B0); back once OptionMenuFadeOutStart is done.
    DC_ROUTINE(0x20ae60, "BattleMenuOptionKey__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x20aea0: goto in;
        case 0x20aecc: goto back;
        case 0x20af0c: goto keyed;
        case 0x20af18: goto faded;
        case 0x20af4c: goto backed;
        default: break;
        }
        call.open(0x30, saves);
        r[16] = {};
        r[3].ud[0] = sx(world().menuScreenFade);
        if (r[3].ud[0] == 0)
        {
            r[4].ud[0] = 1;
            if (call.callGuest(8, 0x1f6f60, 0x20aecc))
                return;
            goto back;
        }
        r[2].ud[0] = 1;
        if (r[3].ud[0] != r[2].ud[0])
            goto fade;
        r[4] = {};
        if (call.callGuest(8, 0x1f6f60, 0x20aea0))
            return;
    in:
        r[16] = r[2];
        if (r[16].ud[0] != 0)
        {
            r[2].ud[0] = sx(0xffffffff);
            world().menuScreenFade = 0xffffffff;
            gpWord(call, kLevelUpA) = 0;
        }
        goto fade;
    back:
        r[16] = r[2];
    fade:
        fadeStep(call);
        if (call.callGuest(8, 0x21e9b0, 0x20af0c))
            return;
    keyed:
        r[17] = r[2];
        if (call.callGuest(8, 0x21fae0, 0x20af18)) // OptionMenuFadeOutStart
            return;
    faded:
        if (r[2].ud[0] == 0)
            goto out;
        world().menuScreenFade = 0;
        if (r[16].ud[0] == 0 || r[17].ud[0] == 0)
            goto out;
        r[3].ud[0] = 6;
        w.battleMenuCommand = 6;
        r[3].ud[0] = 0x16;
        gpWord(call, kThrowA) = 0x16;
        if (call.callGuest(8, 0x1f7200, 0x20af4c))
            return;
    backed:
        gpWord(call, kThrowA) = 0;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x20ae60, 0x20aea0, 0x20aecc, 0x20af0c, 0x20af18, 0x20af4c);

    // void BattleMenuSaveKey(): MenuSaveKey; back once SaveMenuEffectFadeOut is done.
    DC_ROUTINE(0x20af70, "BattleMenuSaveKey__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x20afac: goto in;
        case 0x20afd8: goto back;
        case 0x20b018: goto keyed;
        case 0x20b020: goto faded;
        case 0x20b04c: goto backed;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = {};
        r[3].ud[0] = sx(world().menuScreenFade);
        if (r[3].ud[0] == 0)
        {
            r[4].ud[0] = 1;
            if (call.callGuest(8, 0x1f6f60, 0x20afd8))
                return;
            goto back;
        }
        r[2].ud[0] = 1;
        if (r[3].ud[0] != r[2].ud[0])
            goto fade;
        r[4] = {};
        if (call.callGuest(8, 0x1f6f60, 0x20afac))
            return;
    in:
        r[16] = r[2];
        if (r[16].ud[0] != 0)
        {
            r[2].ud[0] = sx(0xffffffff);
            world().menuScreenFade = 0xffffffff;
            gpWord(call, kLevelUpA) = 0;
        }
        goto fade;
    back:
        r[16] = r[2];
    fade:
        fadeStep(call);
        if (call.callGuest(8, 0x21fed0, 0x20b018)) // MenuSaveKey
            return;
    keyed:
        if (call.callGuest(8, 0x222910, 0x20b020)) // SaveMenuEffectFadeOut
            return;
    faded:
        if (r[2].ud[0] == 0)
            goto out;
        world().menuScreenFade = 0;
        if (r[16].ud[0] == 0)
            goto out;
        r[3].ud[0] = 7;
        w.battleMenuCommand = 7;
        r[3].ud[0] = 0x16;
        gpWord(call, kThrowA) = 0x16;
        if (call.callGuest(8, 0x1f7200, 0x20b04c))
            return;
    backed:
        gpWord(call, kThrowA) = 0;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x20af70, 0x20afac, 0x20afd8, 0x20b018, 0x20b020, 0x20b04c);

    // int BattleManualKey(): the manual's keys (0x234530); back once GetNowManualMenuMode is 1; 0.
    DC_ROUTINE(0x20b090, "BattleManualKey__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x20b0cc: goto in;
        case 0x20b0f8: goto back;
        case 0x20b138: goto keyed;
        case 0x20b140: goto moded;
        case 0x20b170: goto backed;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = {};
        r[3].ud[0] = sx(world().menuScreenFade);
        if (r[3].ud[0] == 0)
        {
            r[4].ud[0] = 1;
            if (call.callGuest(8, 0x1f6f60, 0x20b0f8))
                return;
            goto back;
        }
        r[2].ud[0] = 1;
        if (r[3].ud[0] != r[2].ud[0])
            goto fade;
        r[4] = {};
        if (call.callGuest(8, 0x1f6f60, 0x20b0cc))
            return;
    in:
        r[16] = r[2];
        if (r[16].ud[0] != 0)
        {
            r[2].ud[0] = sx(0xffffffff);
            world().menuScreenFade = 0xffffffff;
            gpWord(call, kLevelUpA) = 0;
        }
        goto fade;
    back:
        r[16] = r[2];
    fade:
        fadeStep(call);
        if (call.callGuest(8, 0x234530, 0x20b138))
            return;
    keyed:
        if (call.callGuest(8, 0x234520, 0x20b140)) // GetNowManualMenuMode
            return;
    moded:
        r[3].ud[0] = 1;
        if (r[2].ud[0] != r[3].ud[0])
            goto out;
        world().menuScreenFade = 0;
        if (r[16].ud[0] == 0)
            goto out;
        r[2].ud[0] = 8;
        w.battleMenuCommand = 8;
        r[2].ud[0] = 0x17;
        gpWord(call, kThrowA) = 0x17;
        if (call.callGuest(8, 0x1f7200, 0x20b170))
            return;
    backed:
        gpWord(call, kThrowA) = 0;
    out:
        r[2] = {};
        call.close(0x20, saves);
    }
    DC_RESUMES(0x20b090, 0x20b0cc, 0x20b0f8, 0x20b138, 0x20b140, 0x20b170);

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
        r[2].ud[0] = sx(word(call, call.sp() + 0x50) - 44);
        f[0] = word(call, call.sp() + 0x54);
        f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
        r[1].ud[0] = 0x1d90000;
        f[3] = word(call, 0x1d90460);
        f[1] = bozo::fsub(call.ctx, f[1], f[3]);
        r[2].ud[0] = 0x40800000;
        f[2] = 0x40800000; // 4.0f
        f[1] = bozo::fdiv(call.ctx, f[1], f[2]);
        f[1] = bozo::fadd(call.ctx, f[3], f[1]);
        word(call, 0x1d90460) = f[1];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[1] = word(call, 0x1d90464);
        f[0] = bozo::fsub(call.ctx, f[0], f[1]);
        f[0] = bozo::fdiv(call.ctx, f[0], f[2]);
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        word(call, 0x1d90464) = f[0];
        if (call.callGuest(8, 0x1f40a0, 0x1f45e8)) // GetMenuModeMax
            return;
    counted:
        r[4].ud[0] = sx(call.sp() + 0x30);
        r[5].ud[0] = sx(gpWord(call, kMode));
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
        r[4].ud[0] = sx(gpWord(call, kMode));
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
        r[2].ud[0] = sx(word(call, 0x1da3a0c));
        if (r[2].ud[0] != r[17].ud[0])
        {
            r[2].ud[0] = 0x1da0000;
            r[4].ud[0] = sx(0x1da2350);
            r[5] = r[17];
            if (call.callGuest(8, 0x150550, 0x1f46f0)) // ClsMes::MakeMesWin
                return;
        }
    made:
        r[2].ud[0] = sx(gpWord(call, kMode));
        if (r[2].ud[0] != 0)
            goto waku;
        if (call.callGuest(8, 0x1f44f0, 0x1f4704)) // GetLimmitMsg
            return;
    limit:
        r[17] = r[2];
        r[1].ud[0] = 0x1da0000;
        r[2].ud[0] = sx(word(call, 0x1da224c));
        if (r[2].ud[0] != r[17].ud[0])
        {
            r[2].ud[0] = 0x1da0000;
            r[4].ud[0] = sx(0x1da0b90);
            r[5] = r[17];
            if (call.callGuest(8, 0x150550, 0x1f472c))
                return;
        }
    limitMade:
        if (sd(r[17].ud[0]) < 0)
            goto waku;
        r[1].ud[0] = 0x1da0000;
        r[4].ud[0] = sx(word(call, 0x1da22dc));
        if (call.callGuest(8, 0x22d0e0, 0x1f4744))
            return;
    reloaded:
        r[2].ud[0] = sx(gpWord(call, kLang));
        r[1].ud[0] = 0x1da0000;
        if (sd(r[2].ud[0]) > 0)
        {
            word(call, 0x1da0b90) = 0x44;
            r[2].ud[0] = 0x156;
            word(call, 0x1da0b94) = 0x156;
        }
        else
        {
            word(call, 0x1da0b90) = 0x50;
            r[2].ud[0] = 0x14a;
            word(call, 0x1da0b94) = 0x14a;
        }
        r[2].ud[0] = 1;
        word(call, 0x1da0c28) = 1;
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = sx(0x1da0b90);
        if (call.callGuest(8, 0x14dd90, 0x1f47a4)) // ClsMes::Step
            return;
    stepped:
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = sx(0x1da0b90);
        if (call.callGuest(8, 0x153310, 0x1f47b4)) // DrawMesWin
            return;
    waku:
        r[2].ud[0] = sx(word(call, r[16].uw[0] + 0x1c));
        r[4].ud[0] = sx(r[2].uw[0] + 0x4a);
        r[2].ud[0] = sx(w.battleMenuCursor);
        r[3].ud[0] = sx(r[2].uw[0] << 3);
        r[2].ud[0] = sx(0x1d90424 + r[3].uw[0]);
        f[1] = word(call, r[2].uw[0]);
        r[2].ud[0] = 0x41000000;
        f[0] = 0x41000000; // 8.0f
        f[13] = bozo::fsub(call.ctx, f[1], f[0]);
        r[2].ud[0] = sx(0x1d90420 + r[3].uw[0]);
        f[1] = word(call, r[2].uw[0]);
        r[2].ud[0] = 0x41900000;
        f[0] = 0x41900000; // 18.0f
        f[12] = bozo::fsub(call.ctx, f[1], f[0]);
        r[5].ud[0] = 0x22;
        r[6] = {};
        r[7].ud[0] = sx(gpWord(call, kStay));
        r[8].ud[0] = 0x80;
        if (call.callGuest(8, 0x217b00, 0x1f481c)) // DrawMenuWaku
            return;
    drawn:
        r[1].ud[0] = 0x1d90000;
        f[12] = word(call, 0x1d90460);
        if (call.callGuest(8, 0x1110b0, 0x1f482c)) // fptosi
            return;
    cursorX:
        r[16] = r[2];
        r[1].ud[0] = 0x1d90000;
        f[12] = word(call, 0x1d90464);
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
    DC_ROUTINE(0x1f6f60, "ToFromSelect__Fi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {
            {31, 0x90}, {23, 0x80}, {22, 0x70}, {21, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30}, {17, 0x20}, {16, 0x10}};
        const auto local = [&](uint32_t off) -> uint32_t & { return word(call, call.sp() + off); };
        // An axis snapped once within 2: its float's distance (f12) as an int, abs.
        const auto near = [&]() {
            f[0] = r[2].uw[0];
            f[1] = bozo::ps2f::fromInt(f[0]);
            r[2].ud[0] = 0x40000000;
            f[0] = 0x40000000; // 2.0f
            const bool lt = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(lt);
            return lt;
        };
        switch (call.from)
        {
        case 0x1f6fc4: goto copy;
        case 0x1f7010: goto icon;
        case 0x1f702c: goto ease;
        case 0x1f704c: goto offEdge;
        case 0x1f70f4: goto xInt;
        case 0x1f7100: goto xAbs;
        case 0x1f7144: goto yInt;
        case 0x1f7150: goto yAbs;
        case 0x1f71a4: goto counted;
        default: break;
        }
        call.open(0xf0, saves);
        local(4) = f[21];
        local(0) = f[20];
        r[21] = r[4];
        if (sd(r[21].ud[0]) < 0 || (r[1].ud[0] = sd(r[21].ud[0]) < 2 ? 1 : 0) == 0)
        {
            r[2].ud[0] = sx(0xffffffff);
            goto out;
        }
        r[2].ud[0] = 0x290000;
        r[5].ud[0] = sx(0x292fb0);
        r[4].ud[0] = sx(call.sp() + 0xa0);
        r[3].ud[0] = 4;
    copy:
        bozo::load128(call.ram, call.ctx, call.rt, r[5].uw[0], &r[2]);
        r[5].ud[0] = sx(r[5].uw[0] + 0x10);
        r[3].ud[0] = sx(r[3].uw[0] - 1);
        bozo::store128(call.ram, call.ctx, call.rt, r[4].uw[0], &r[2]);
        r[4].ud[0] = sx(r[4].uw[0] + 0x10);
        if (sd(r[3].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x1f6fc4))
                return;
            goto copy;
        }
        r[2].ud[0] = sx(0xc3600000);
        f[20] = 0xc3600000; // -224.0f
        r[2].ud[0] = sx(gpWord(call, kLang));
        if (sd(r[2].ud[0]) > 0)
        {
            r[2].ud[0] = sx(0xc3810000);
            f[20] = 0xc3810000; // -258.0f
        }
        r[22] = {};
        r[16] = {};
        r[17] = {};
        goto test;
    icon:
        r[18] = {};
        if (r[21].ud[0] != 0)
        {
            r[4] = r[17];
            r[5].ud[0] = sx(call.sp() + 0xe8);
            if (call.callGuest(8, 0x1f4110, 0x1f702c)) // GetMenuIconPos
                return;
            goto ease;
        }
        r[2].ud[0] = sx(w.battleMenuCursor);
        if (r[17].ud[0] == r[2].ud[0])
        {
            r[2].ud[0] = sx(r[17].uw[0] << 3);
            r[3].ud[0] = sx(r[2].uw[0] + call.sp());
            r[2].ud[0] = sx(word(call, r[3].uw[0] + 0xa0));
            local(0xe8) = r[2].uw[0];
            r[2].ud[0] = sx(word(call, r[3].uw[0] + 0xa4));
            local(0xec) = r[2].uw[0];
            goto ease;
        }
        f[12] = f[20];
        if (call.callGuest(8, 0x1110b0, 0x1f704c)) // fptosi
            return;
    offEdge:
        local(0xe8) = r[2].uw[0];
        r[2].ud[0] = sx(r[17].uw[0] * 40 + 0x48);
        local(0xec) = r[2].uw[0];
    ease:
        r[3].ud[0] = sx(r[17].uw[0] << 3);
        r[2].ud[0] = sx(0x1d90420);
        r[19].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        f[3] = word(call, r[19].uw[0]);
        f[0] = bozo::ps2f::fromInt(local(0xe8));
        f[12] = bozo::fsub(call.ctx, f[0], f[3]);
        r[23].ud[0] = sx(call.sp() + 0xec);
        f[0] = word(call, r[23].uw[0]);
        f[1] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = sx(0x1d90424);
        r[20].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        f[0] = word(call, r[20].uw[0]);
        f[21] = bozo::fsub(call.ctx, f[1], f[0]);
        r[2].ud[0] = 0x40800000;
        f[2] = 0x40800000; // 4.0f
        f[0] = bozo::fdiv(call.ctx, f[12], f[2]);
        f[0] = bozo::fadd(call.ctx, f[3], f[0]);
        word(call, r[19].uw[0]) = f[0];
        f[1] = word(call, r[20].uw[0]);
        f[0] = bozo::fdiv(call.ctx, f[21], f[2]);
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        word(call, r[20].uw[0]) = f[0];
        if (call.callGuest(8, 0x1110b0, 0x1f70f4))
            return;
    xInt:
        r[4] = r[2];
        if (call.callGuest(8, 0x1001c8, 0x1f7100)) // abs
            return;
    xAbs:
        if (near())
        {
            f[0] = bozo::ps2f::fromInt(local(0xe8));
            word(call, r[19].uw[0]) = f[0];
            r[18].ud[0] = sx(r[18].uw[0] + 1);
        }
        f[12] = f[21];
        if (call.callGuest(8, 0x1110b0, 0x1f7144))
            return;
    yInt:
        r[4] = r[2];
        if (call.callGuest(8, 0x1001c8, 0x1f7150))
            return;
    yAbs:
        if (near())
        {
            f[0] = bozo::ps2f::fromInt(word(call, r[23].uw[0]));
            word(call, r[20].uw[0]) = f[0];
            r[18].ud[0] = sx(r[18].uw[0] + 1);
        }
        r[2].ud[0] = sd(r[18].ud[0]) < 2 ? 1 : 0;
        if (r[2].ud[0] == 0)
            r[16].ud[0] = sx(r[16].uw[0] + 1);
        r[17].ud[0] = sx(r[17].uw[0] + 1);
    test:
        if (call.callGuest(8, 0x1f40a0, 0x1f71a4)) // GetMenuModeMax
            return;
    counted:
        r[2].ud[0] = sd(r[17].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1f7010))
                return;
            goto icon;
        }
        r[2].ud[0] = sd(r[16].ud[0]) < 6 ? 1 : 0;
        if (r[2].ud[0] == 0)
            r[22].ud[0] = 1;
        r[2] = r[22];
    out:
        f[21] = local(4);
        f[20] = local(0);
        call.close(0xf0, saves);
    }
    DC_RESUMES(0x1f6f60, 0x1f6fc4, 0x1f7010, 0x1f702c, 0x1f704c, 0x1f70f4, 0x1f7100, 0x1f7144, 0x1f7150, 0x1f71a4);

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
    DC_ROUTINE(0x1f7440, "BattleMenuCharaKey__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        constexpr uint32_t kState = 0x1d90473, kFrame = 0x1d90474, kWait = 0x1d90478, kChara = 0x1d90470,
                           kCount = 0x1d90472, kRing = 0x292b50, kOn = 0x12b810, kDown = 0x12b870, kSe = 0x22cef0,
                           kReadBGSync = 0x13ee30, kBreakReadBG = 0x13eec0, kToFromSelect = 0x1f6f60,
                           kTexDelete = 0x22d130, kCleanUp = 0x133a60, kTexEnter = 0x1f58a0, kGetTexture = 0x1312d0;
        const auto local = [&](uint32_t off) -> uint32_t & { return word(call, call.sp() + off); };
        // The menu's bytes, halves and words (r1 its upper half, as the original reads them).
        const auto mb = [&](uint32_t a) -> uint8_t & {
            r[1].ud[0] = 0x1d90000;
            return byte(call, a);
        };
        const auto mh = [&](uint32_t a) -> uint16_t & {
            r[1].ud[0] = 0x1d90000;
            return *Ptr<uint16_t>{call.ram, a};
        };
        const auto mw = [&](uint32_t a) -> uint32_t & {
            r[1].ud[0] = 0x1d90000;
            return word(call, a);
        };
        const auto sb = [](uint8_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(v))); };
        const auto shw = [](uint16_t v) {
            return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(v)));
        };
        const auto pad = [&](uint32_t target, uint32_t bit, uint32_t ret) {
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = sx(kPad);
            r[5].ud[0] = bit;
            return call.callGuest(8, target, ret);
        };
        const auto se = [&](uint32_t n, uint32_t ret) {
            if (n == 0)
                r[4] = {};
            else
                r[4].ud[0] = n;
            return call.callGuest(8, kSe, ret); // ComMenuSePlay
        };
        const auto texture = [&](uint32_t name, uint32_t block, uint32_t ret) {
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = sx(kTextures);
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = sx(name);
            r[6].ud[0] = sx(block);
            return call.callGuest(8, kGetTexture, ret); // CTextureManager::GetTexture
        };
        // The menu's textures thrown out by the template at gp + tmpl (its block the menu's), the list cleaned.
        const auto deleteTextures = [&](uint32_t off, int16_t tmpl, uint32_t ret) {
            r[4].ud[0] = sx(call.sp() + off);
            r[2].ud[0] = *Ptr<uint64_t>{call.ram, call.gpRelative(tmpl)};
            *Ptr<uint64_t>{call.ram, r[4].uw[0]} = r[2].ud[0];
            r[2].ud[0] = sx(world().itemMenuTexBlock);
            local(off) = r[2].uw[0];
            return call.callGuest(8, kTexDelete, ret); // MenuTextureDelete
        };
        const auto cleanUp = [&](uint32_t ret) {
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = sx(kTextures);
            return call.callGuest(8, kCleanUp, ret); // CTextureManager::CleanUpTextureList
        };
        const auto addOne = [&](uint32_t a) {
            f[1] = mw(a);
            r[3].ud[0] = 0x3f800000; // 1.0
            f[0] = r[3].uw[0];
        };
        uint32_t target = 0;
        switch (call.from)
        {
        case 0x1f7aac: goto keys;
        case 0x1f7550: goto open;
        case 0x1f77d4: goto back;
        case 0x1f78b0: goto turn;
        case 0x1f747c: goto change;
        case 0x1f74ec: goto leave;
        case 0x1f7a74: goto wait;
        case 0x1f7498: goto changeSynced;
        case 0x1f74bc: goto charaLoaded;
        case 0x1f74c4: goto readBroken;
        case 0x1f74cc: goto readStarted;
        case 0x1f74d8: goto changed;
        case 0x1f7508: goto leaveSynced;
        case 0x1f7530: goto loaded2;
        case 0x1f7538: goto overlay;
        case 0x1f7544: goto exited;
        case 0x1f7564: goto openSynced;
        case 0x1f757c: goto copy;
        case 0x1f75b8: goto file;
        case 0x1f75e8: goto aligned;
        case 0x1f7608: goto deleted;
        case 0x1f7618: goto cleaned;
        case 0x1f7630: goto blockLoaded;
        case 0x1f7638: goto entered;
        case 0x1f7654: goto face;
        case 0x1f7674: goto status;
        case 0x1f7694: goto none;
        case 0x1f76b4: goto alphabet;
        case 0x1f76d4: goto hira;
        case 0x1f76f4: goto kata;
        case 0x1f7720: goto turnedIn;
        case 0x1f77e0: goto turnedOut;
        case 0x1f7830: goto backed;
        case 0x1f784c: goto backDeleted;
        case 0x1f785c: goto backCleaned;
        case 0x1f7864: goto backEntered;
        case 0x1f7880: goto backFace;
        case 0x1f78a0: goto backStatus;
        case 0x1f7914: goto forward;
        case 0x1f7974: goto backward;
        case 0x1f79d4: goto help;
        case 0x1f7a48: goto helpNext;
        case 0x1f7a88: goto waited;
        case 0x1f7aa4: goto done;
        case 0x1f7ac8: goto left;
        case 0x1f7b34: goto check;
        case 0x1f7b50: goto right;
        case 0x1f7bc4: goto check;
        case 0x1f7be0: goto cancel;
        case 0x1f7c14: goto check;
        case 0x1f7c30: goto pick;
        case 0x1f7c8c: goto alone;
        case 0x1f7c98: goto check;
        case 0x1f7cac: goto slot;
        case 0x1f7d00: goto refused;
        case 0x1f7d44: goto refused;
        case 0x1f7d70: goto picked;
        case 0x1f7dbc: goto check;
        case 0x1f7e00: goto broken;
        case 0x1f7e14: goto done;
        default: break;
        }
        call.open(0x60, saves);
        r[4].ud[0] = sb(mb(kState));
        r[1].ud[0] = r[4].ud[0] < 7 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto done;
        r[2].ud[0] = 0x2a0000;
        r[3].ud[0] = sx(0x29d7c0);
        r[2].ud[0] = sx(r[4].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(word(call, r[2].uw[0]));
        target = r[2].uw[0];
        if (call.checkpoint(8, target))
            return;
        switch (target)
        {
        case 0x1f7aac: goto keys;
        case 0x1f7550: goto open;
        case 0x1f77d4: goto back;
        case 0x1f78b0: goto turn;
        case 0x1f747c: goto change;
        case 0x1f74ec: goto leave;
        case 0x1f7a74: goto wait;
        default: break;
        }
        call.callGuest(8, target, 0); // never: the table holds only these
        return;
    change:
        r[2].ud[0] = sx(mw(kWait));
        r[2].ud[0] = sx(r[2].uw[0] + 1);
        mw(kWait) = r[2].uw[0];
        if (call.callGuest(8, kReadBGSync, 0x1f7498))
            return;
    changeSynced:
        if (r[2].ud[0] != 0)
            goto done;
        r[2].ud[0] = sx(mw(kWait));
        r[1].ud[0] = sd(r[2].ud[0]) < 21 ? 1 : 0;
        if (r[1].ud[0] != 0)
            goto done;
        if (call.callGuest(8, 0x20e960, 0x1f74bc)) // BtMenuLoadChara
            return;
    charaLoaded:
        if (call.callGuest(8, kBreakReadBG, 0x1f74c4))
            return;
    readBroken:
        if (call.callGuest(8, 0x13ecc0, 0x1f74cc)) // StartReadBG
            return;
    readStarted:
        r[4].ud[0] = 1;
        if (call.callGuest(8, 0x20e8b0, 0x1f74d8)) // CharaChangeInitToGL2
            return;
    changed:
        r[2].ud[0] = 5;
        mb(kState) = 5;
        goto done;
    leave:
        r[2].ud[0] = sx(mw(kWait));
        r[2].ud[0] = sx(r[2].uw[0] + 1);
        mw(kWait) = r[2].uw[0];
        if (call.callGuest(8, kReadBGSync, 0x1f7508))
            return;
    leaveSynced:
        if (r[2].ud[0] != 0)
            goto done;
        r[2].ud[0] = sx(mw(kWait));
        r[1].ud[0] = sd(r[2].ud[0]) < 21 ? 1 : 0;
        if (r[1].ud[0] != 0)
            goto done;
        r[4].ud[0] = 1;
        if (call.callGuest(8, 0x20ea00, 0x1f7530)) // BtMenuLoad2
            return;
    loaded2:
        if (call.callGuest(8, 0x1dbfce0, 0x1f7538))
            return;
    overlay:
        r[4].ud[0] = 1;
        if (call.callGuest(8, 0x1f5b00, 0x1f7544)) // ExitBattleMenu
            return;
    exited:
        r[2] = {};
        goto out;
    open:
        r[2].ud[0] = sx(world().itemMenuModelBuilt);
        if (r[2].ud[0] != 0)
            goto turnIn;
        if (call.callGuest(8, kReadBGSync, 0x1f7564))
            return;
    openSynced:
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = 1;
            goto out;
        }
        r[2].ud[0] = 0x290000;
        r[5].ud[0] = sx(0x292ff0);
        r[4].ud[0] = sx(call.sp() + 0x20);
        r[3].ud[0] = 2;
    copy:
        bozo::load128(call.ram, call.ctx, call.rt, r[5].uw[0], &r[2]);
        r[5].ud[0] = sx(r[5].uw[0] + 0x10);
        r[3].ud[0] = sx(r[3].uw[0] - 1);
        bozo::store128(call.ram, call.ctx, call.rt, r[4].uw[0], &r[2]);
        r[4].ud[0] = sx(r[4].uw[0] + 0x10);
        if (sd(r[3].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x1f757c))
                return;
            goto copy;
        }
        f[2] = word(call, r[5].uw[0]);
        word(call, r[4].uw[0]) = f[2];
        r[2].ud[0] = sx(world().itemMenuTexBlock);
        local(0x24) = r[2].uw[0];
        local(0x30) = r[2].uw[0];
        r[4] = {};
        if (call.callGuest(8, 0x13ec60, 0x1f75b8)) // GetReadBGFile
            return;
    file:
        r[3].ud[0] = sx(word(call, r[2].uw[0] + 0x8c));
        local(0x2c) = r[3].uw[0];
        r[3].ud[0] = sx(word(call, r[2].uw[0] + 0x90));
        r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[3].uw[0]) >> 4));
        r[3].ud[0] = sx(r[3].uw[0] << 4);
        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x8c));
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] + 0x10);
        w.battleMenuCharaBuffer = r[2].uw[0];
        r[4].ud[0] = sx(w.battleMenuCharaBuffer);
        if (call.callGuest(8, 0x22bc00, 0x1f75e8)) // MenuCalcBufAlignment
            return;
    aligned:
        w.battleMenuCharaBuffer = r[2].uw[0];
        if (deleteTextures(0x50, -0x7798, 0x1f7608))
            return;
    deleted:
        if (cleanUp(0x1f7618))
            return;
    cleaned:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = sx(kTextures);
        r[5].ud[0] = sx(0xffffffff);
        r[6].ud[0] = sx(call.sp() + 0x20);
        if (call.callGuest(8, 0x1340c0, 0x1f7630)) // CTextureManager::LoadTextureBlockEX
            return;
    blockLoaded:
        if (call.callGuest(8, kTexEnter, 0x1f7638)) // BtlMenuTexBlockEnter
            return;
    entered:
        if (texture(0x29d4f8, world().itemMenuTexBlock, 0x1f7654)) // "charaface"
            return;
    face:
        world().charaFaceTexture = r[2].uw[0];
        if (texture(0x29d508, world().itemMenuTexBlock, 0x1f7674)) // "btstatus2"
            return;
    status:
        world().btStatus2Texture = r[2].uw[0];
        if (texture(0x29d788, world().itemMenuTexBlock, 0x1f7694)) // "nonchara"
            return;
    none:
        world().menuNoCharaTexture = r[2].uw[0];
        if (texture(0x29d798, world().itemMenuTexBlock, 0x1f76b4)) // "alphabet"
            return;
    alphabet:
        w.battleMenuAlphabetTexture = r[2].uw[0];
        if (texture(0x29d7a8, world().itemMenuTexBlock, 0x1f76d4)) // "hira"
            return;
    hira:
        w.battleMenuHiraTexture = r[2].uw[0];
        if (texture(0x29d7b0, world().itemMenuTexBlock, 0x1f76f4)) // "kata"
            return;
    kata:
        w.battleMenuKataTexture = r[2].uw[0];
        r[2].ud[0] = 1;
        world().itemMenuModelBuilt = 1;
    turnIn:
        r[4] = {};
        if (call.callGuest(8, kToFromSelect, 0x1f7720))
            return;
    turnedIn:
        r[4].ud[0] = sx(world().itemMenuModelBuilt);
        if (r[4].ud[0] != 0)
        {
            addOne(kFrame);
            f[0] = bozo::fadd(call.ctx, f[1], f[0]);
            mw(kFrame) = f[0];
        }
        f[1] = mw(kFrame);
        r[3].ud[0] = 0x41a00000; // 20.0
        f[0] = r[3].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                mw(kFrame) = r[3].uw[0];
        }
        f[1] = mw(kFrame);
        r[3].ud[0] = 0x41a00000;
        f[0] = r[3].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto done;
        }
        r[3].ud[0] = 1;
        if (r[2].ud[0] != r[3].ud[0])
            goto done;
        if (r[4].ud[0] == 0)
            goto done;
        world().menuTurnStep = 0;
        mb(kState) = 0;
        mw(kFrame) = 0;
        r[2].ud[0] = 3;
        gpWord(call, kThrowA) = 3;
        goto done;
    back:
        r[4].ud[0] = 1;
        if (call.callGuest(8, kToFromSelect, 0x1f77e0))
            return;
    turnedOut:
        addOne(kFrame);
        f[1] = bozo::fadd(call.ctx, f[1], f[0]);
        mw(kFrame) = f[1];
        r[3].ud[0] = 0x41a00000;
        f[0] = r[3].uw[0];
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto done;
        }
        r[3].ud[0] = 1;
        if (r[2].ud[0] != r[3].ud[0])
            goto done;
        if (call.callGuest(8, 0x1f7200, 0x1f7830)) // ForBackMenu
            return;
    backed:
        if (deleteTextures(0x58, -0x7790, 0x1f784c))
            return;
    backDeleted:
        if (cleanUp(0x1f785c))
            return;
    backCleaned:
        if (call.callGuest(8, kTexEnter, 0x1f7864))
            return;
    backEntered:
        if (texture(0x29d4f8, gpWord(call, kParam0), 0x1f7880))
            return;
    backFace:
        world().charaFaceTexture = r[2].uw[0];
        if (texture(0x29d508, gpWord(call, kParam0), 0x1f78a0))
            return;
    backStatus:
        world().btStatus2Texture = r[2].uw[0];
        gpWord(call, kThrowA) = 0;
        goto done;
    turn:
        f[1] = mw(kFrame);
        r[2].ud[0] = 0x3f800000;
        f[0] = r[2].uw[0];
        f[1] = bozo::fadd(call.ctx, f[1], f[0]);
        mw(kFrame) = f[1];
        r[2].ud[0] = 0x41a80000; // 21.0
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto done;
        }
        f[1] = world().menuTurnStep;
        f[0] = 0;
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
            {
                r[4] = {};
                goto backwardTest;
            }
        }
        // Turned one way: each slot's place on by one, round the count.
        r[4] = {};
        goto forwardTest;
    forward:
        r[2].ud[0] = sx(r[4].uw[0] << 1);
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = sx(kRing + 1);
        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sb(byte(call, r[3].uw[0]));
        r[2].ud[0] = sx(r[2].uw[0] + 1);
        byte(call, r[3].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
        r[2].ud[0] = sb(byte(call, r[3].uw[0]));
        if (r[5].ud[0] == r[2].ud[0])
            byte(call, r[3].uw[0]) = 0;
        r[4].ud[0] = sx(r[4].uw[0] + 1);
    forwardTest:
        r[5].ud[0] = sb(mb(kCount));
        r[2].ud[0] = sd(r[4].ud[0]) < sd(r[5].ud[0]) ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1f7914))
                return;
            goto forward;
        }
        goto helps;
    backward:
        r[2].ud[0] = sx(r[4].uw[0] << 1);
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = sx(kRing + 1);
        r[5].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sb(byte(call, r[5].uw[0]));
        r[2].ud[0] = sx(r[2].uw[0] - 1);
        byte(call, r[5].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
        r[3].ud[0] = sb(byte(call, r[5].uw[0]));
        r[2].ud[0] = sx(0xffffffff);
        if (r[3].ud[0] == r[2].ud[0])
        {
            r[2].ud[0] = sx(r[6].uw[0] - 1);
            byte(call, r[5].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
        }
        r[4].ud[0] = sx(r[4].uw[0] + 1);
    backwardTest:
        r[6].ud[0] = sb(mb(kCount));
        r[2].ud[0] = sd(r[4].ud[0]) < sd(r[6].ud[0]) ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1f7974))
                return;
            goto backward;
        }
    helps:
        // The slot on top (place 0)'s help message: 30 + its character, 39 past the party.
        r[16] = {};
        goto helpTest;
    help:
        r[2].ud[0] = sx(r[16].uw[0] << 1);
        r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = sx(kRing + 1);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sb(byte(call, r[2].uw[0]));
        if (r[2].ud[0] != 0)
            goto helpNext;
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = sx(kRing);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[3].ud[0] = sb(byte(call, r[2].uw[0]));
        r[5].ud[0] = sx(r[3].uw[0] + 0x1e);
        r[2].ud[0] = sx(gpWord(call, kStatus));
        r[2].ud[0] = sb(byte(call, r[2].uw[0] + 5));
        r[2].ud[0] = sx(r[2].uw[0] - 1);
        r[1].ud[0] = sd(r[2].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[1].ud[0] != 0)
            r[5].ud[0] = 0x27;
        r[1].ud[0] = 0x1da0000;
        r[2].ud[0] = sx(word(call, 0x1da3a0c));
        if (r[2].ud[0] == r[5].ud[0])
            goto helpNext;
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = sx(0x1da2350);
        if (call.callGuest(8, 0x150550, 0x1f7a48)) // ClsMes::MakeMesWin
            return;
    helpNext:
        r[16].ud[0] = sx(r[16].uw[0] + 1);
    helpTest:
        r[2].ud[0] = sd(r[16].ud[0]) < 6 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1f79d4))
                return;
            goto help;
        }
        mb(kState) = 0;
        mw(kFrame) = 0;
        world().menuTurnStep = 0;
        goto done;
    wait:
        if (pad(kDown, 0x60, 0x1f7a88))
            return;
    waited:
        if (r[2].ud[0] == 0)
            goto done;
        mb(kState) = 0;
        if (se(1, 0x1f7aa4))
            return;
        goto done;
    keys:
        r[16].ud[0] = shw(mh(kChara));
        if (pad(kOn, 0x3000, 0x1f7ac8))
            return;
    left:
        if (r[2].ud[0] == 0)
        {
            if (pad(kOn, 0xc000, 0x1f7b50))
                return;
            goto right;
        }
        r[2].ud[0] = 0x41a00000;
        f[1] = r[2].uw[0];
        f[0] = world().menuSixthTurn;
        f[0] = bozo::fdiv(call.ctx, f[0], f[1]);
        world().menuTurnStep = f[0];
        r[2].ud[0] = 3;
        mb(kState) = 3;
        mw(kFrame) = 0;
        r[2].ud[0] = shw(mh(kChara));
        r[2].ud[0] = sx(r[2].uw[0] - 1);
        mh(kChara) = static_cast<uint16_t>(r[2].uw[0]);
        r[2].ud[0] = shw(mh(kChara));
        if (sd(r[2].ud[0]) < 0)
        {
            r[2].ud[0] = 5;
            mh(kChara) = 5;
        }
        if (se(0, 0x1f7b34))
            return;
        goto check;
    right:
        if (r[2].ud[0] == 0)
        {
            if (pad(kDown, 0x20, 0x1f7be0))
                return;
            goto cancel;
        }
        f[0] = world().menuSixthTurn;
        f[1] = f[0] ^ 0x80000000u;
        r[2].ud[0] = 0x41a00000;
        f[0] = r[2].uw[0];
        f[0] = bozo::fdiv(call.ctx, f[1], f[0]);
        world().menuTurnStep = f[0];
        r[2].ud[0] = 3;
        mb(kState) = 3;
        mw(kFrame) = 0;
        r[2].ud[0] = shw(mh(kChara));
        r[2].ud[0] = sx(r[2].uw[0] + 1);
        mh(kChara) = static_cast<uint16_t>(r[2].uw[0]);
        r[2].ud[0] = shw(mh(kChara));
        r[1].ud[0] = sd(r[2].ud[0]) < 6 ? 1 : 0;
        if (r[1].ud[0] == 0)
            mh(kChara) = 0;
        if (se(0, 0x1f7bc4))
            return;
        goto check;
    cancel:
        if (r[2].ud[0] == 0)
        {
            if (pad(kDown, 0x40, 0x1f7c30))
                return;
            goto pick;
        }
        r[2].ud[0] = 0x13;
        gpWord(call, kThrowA) = 0x13;
        r[4].ud[0] = 2;
        mb(kState) = 2;
        mw(kFrame) = 0;
        world().menuScreenFade = 0;
        gpWord(call, kLevelUpA) = 0;
        if (call.callGuest(8, kSe, 0x1f7c14))
            return;
        goto check;
    pick:
        if (r[2].ud[0] == 0)
            goto check;
        r[2].ud[0] = sx(gpWord(call, kMode));
        if (r[2].ud[0] != 0)
        {
            if (se(2, 0x1f7dbc))
                return;
            goto check;
        }
        r[3].ud[0] = sx(gpWord(call, kStatus));
        r[5].ud[0] = sx(r[3].uw[0] + 4);
        r[4].ud[0] = sb(byte(call, r[3].uw[0] + 4));
        r[2].ud[0] = 5;
        if (r[4].ud[0] == 5)
        {
            r[1].ud[0] = 0x1dc0000;
            r[6].ud[0] = shw(*Ptr<uint16_t>{call.ram, 0x1dc4512});
            r[2].ud[0] = 0xa;
            if (r[6].ud[0] == 0xa)
            {
                r[2].ud[0] = 0x1da0000;
                r[4].ud[0] = sx(0x1da0b90);
                r[5].ud[0] = 0x1a1;
                if (call.callGuest(8, 0x150550, 0x1f7c8c)) // ClsMes::MakeMesWin
                    return;
                goto alone;
            }
        }
        r[2] = {};
        goto slotTest;
    alone:
        if (se(2, 0x1f7c98))
            return;
        goto check;
    slot:
        // The slot on top (place 0): its character joins unless past the party, dead or marked.
        r[6].ud[0] = sx(r[2].uw[0] << 1);
        r[6].ud[0] = sx(r[6].uw[0] + r[2].uw[0]);
        r[7].ud[0] = sx(r[6].uw[0] << 2);
        r[6].ud[0] = 0x290000;
        r[6].ud[0] = sx(kRing + 1);
        r[6].ud[0] = sx(r[6].uw[0] + r[7].uw[0]);
        r[6].ud[0] = sb(byte(call, r[6].uw[0]));
        if (r[6].ud[0] != 0)
            goto slotNext;
        r[6].ud[0] = 0x290000;
        r[6].ud[0] = sx(kRing);
        r[6].ud[0] = sx(r[6].uw[0] + r[7].uw[0]);
        r[8].ud[0] = sb(byte(call, r[6].uw[0]));
        r[6].ud[0] = sb(byte(call, r[3].uw[0] + 5));
        r[6].ud[0] = sx(r[6].uw[0] - 1);
        r[1].ud[0] = sd(r[6].ud[0]) < sd(r[8].ud[0]) ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            if (se(2, 0x1f7d00))
                return;
            goto refused;
        }
        r[6].ud[0] = sx(r[8].uw[0] << 1);
        r[6].ud[0] = sx(r[6].uw[0] + r[3].uw[0]);
        r[7].ud[0] = shw(*Ptr<uint16_t>{call.ram, r[6].uw[0] + 0x12});
        r[6].ud[0] = sx(r[8].uw[0] << 2);
        r[6].ud[0] = sx(r[6].uw[0] + r[3].uw[0]);
        r[6].ud[0] = sx(word(call, r[6].uw[0] + 0x42c8));
        if (sd(r[7].ud[0]) > 0)
        {
            r[6].ud[0] = r[6].ud[0] & 2;
            if (r[6].ud[0] == 0)
                goto joins;
        }
        if (se(2, 0x1f7d44))
            return;
    refused:
        r[2].ud[0] = 1;
        goto out;
    joins:
        r[6].ud[0] = r[4].ud[0] << 56;
        r[6].ud[0] = static_cast<uint64_t>(sd(r[6].ud[0]) >> 56);
        if (r[8].ud[0] == r[6].ud[0])
            goto slotNext;
        byte(call, r[5].uw[0]) = static_cast<uint8_t>(r[8].uw[0]);
        if (se(1, 0x1f7d70))
            return;
    picked:
        r[2].ud[0] = 4;
        mb(kState) = 4;
        mw(kWait) = 0;
        r[2].ud[0] = 1;
        goto out;
    slotNext:
        r[2].ud[0] = sx(r[2].uw[0] + 1);
    slotTest:
        r[6].ud[0] = sb(mb(kCount));
        r[6].ud[0] = sd(r[2].ud[0]) < sd(r[6].ud[0]) ? 1 : 0;
        if (r[6].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1f7cac))
                return;
            goto slot;
        }
    check:
        r[3].ud[0] = shw(mh(kChara));
        if (r[16].ud[0] == r[3].ud[0])
            goto done;
        r[2].ud[0] = sx(gpWord(call, kStatus));
        r[2].ud[0] = sb(byte(call, r[2].uw[0] + 5));
        r[1].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto done;
        r[2].ud[0] = sx(w.battleMenuCharaBuffer);
        if (r[2].ud[0] == 0)
            goto done;
        r[2].ud[0] = sx(gpWord(call, kMode));
        if (r[2].ud[0] != 0)
            goto done;
        if (call.callGuest(8, kBreakReadBG, 0x1f7e00))
            return;
    broken:
        r[5].ud[0] = shw(mh(kChara));
        r[4].ud[0] = sx(w.battleMenuCharaBuffer);
        if (call.callGuest(8, 0x20e5b0, 0x1f7e14)) // CharaChangeInitToGL
            return;
    done:
        r[2].ud[0] = 1;
    out:
        call.close(0x60, saves);
    }
    DC_RESUMES(0x1f7440, 0x1f747c, 0x1f7498, 0x1f74bc, 0x1f74c4, 0x1f74cc, 0x1f74d8, 0x1f74ec, 0x1f7508, 0x1f7530,
               0x1f7538, 0x1f7544, 0x1f7550, 0x1f7564, 0x1f757c, 0x1f75b8, 0x1f75e8, 0x1f7608, 0x1f7618, 0x1f7630,
               0x1f7638, 0x1f7654, 0x1f7674, 0x1f7694, 0x1f76b4, 0x1f76d4, 0x1f76f4, 0x1f7720, 0x1f77d4, 0x1f77e0,
               0x1f7830, 0x1f784c, 0x1f785c, 0x1f7864, 0x1f7880, 0x1f78a0, 0x1f78b0, 0x1f7914, 0x1f7974, 0x1f79d4,
               0x1f7a48, 0x1f7a74, 0x1f7a88, 0x1f7aa4, 0x1f7aac, 0x1f7ac8, 0x1f7b34, 0x1f7b50, 0x1f7bc4, 0x1f7be0,
               0x1f7c14, 0x1f7c30, 0x1f7c8c, 0x1f7c98, 0x1f7cac, 0x1f7d00, 0x1f7d44, 0x1f7d70, 0x1f7dbc, 0x1f7e00,
               0x1f7e14);

    // void DrawSelCharaStatus(float x, float y, int chara, int alpha): a character's status board on the choice
    // ring at (x, y): the board ("charastb", 256 x 136), its stock (+ 0x4348) as a number, its life and thirst
    // (DngComStatus), its name in the alphabet / katakana / hiragana textures (world.h: battleMenuAlphabetTexture,
    // ...), its equipped weapon's icon (RetCTex) and number when it has one, and its status message. f20 y, f21 x,
    // f22 y + 1; s0 / s1 the place, s2 the board's texture, s3 the weapon's icon, s4 alpha, s5 the character, s6
    // the weapon.
    DC_ROUTINE(0x1f5420, "DrawSelCharaStatus__Fffiiiiii", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x80}, {22, 0x70}, {21, 0x60}, {20, 0x50},
                                                                     {19, 0x40}, {18, 0x30}, {17, 0x20}, {16, 0x10}};
        constexpr uint32_t kToInt = 0x1110b0, kNumber = 0x217dc0, kSprite = 0x22cf20;
        const auto local = [&](uint32_t off) -> uint32_t & { return word(call, call.sp() + off); };
        // f12 = a + b or a - b (k a float's bits in r2 / f0), then fptosi.
        const auto toInt = [&](uint32_t a, uint32_t k, bool add, uint32_t ret) {
            r[2].ud[0] = k;
            f[0] = k;
            f[12] = add ? bozo::fadd(call.ctx, f[0], a) : bozo::fsub(call.ctx, a, f[0]);
            return call.callGuest(8, kToInt, ret);
        };
        switch (call.from)
        {
        case 0x1f5478: goto x0;
        case 0x1f54a4: goto y0;
        case 0x1f54c4: goto board;
        case 0x1f550c: goto boardDrawn;
        case 0x1f554c: goto stockDrawn;
        case 0x1f5564: goto x1;
        case 0x1f5580: goto y1;
        case 0x1f559c: goto lifeDrawn;
        case 0x1f55b4: goto x2;
        case 0x1f55d0: goto y2;
        case 0x1f5618: goto named;
        case 0x1f5634: goto nameDrawn;
        case 0x1f565c: goto x3;
        case 0x1f5678: goto y3;
        case 0x1f56c4: goto icon;
        case 0x1f56e4: goto valued;
        case 0x1f5730: goto iconDrawn;
        case 0x1f5754: goto message;
        case 0x1f576c: goto unused0;
        case 0x1f5784: goto unused1;
        case 0x1f579c: goto x4;
        case 0x1f57b8: goto y4;
        case 0x1f57d4: goto out;
        default: break;
        }
        call.open(0x200, saves);
        local(8) = f[22];
        local(4) = f[21];
        local(0) = f[20];
        f[21] = f[12];
        f[20] = f[13];
        r[21] = r[4];
        r[20] = r[5];
        if (toInt(f[12], 0x43100000, false, 0x1f5478)) // x - 144
            return;
    x0:
        r[16] = r[2];
        r[2].ud[0] = 0x3f800000;
        f[0] = r[2].uw[0];
        f[22] = bozo::fadd(call.ctx, f[0], f[20]);
        if (toInt(f[22], 0x41c00000, false, 0x1f54a4)) // y + 1 - 24
            return;
    y0:
        r[17] = r[2];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = sx(kTextures);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = sx(0x29d4d8); // "charastb"
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x1f54c4)) // CTextureManager::GetTexture
            return;
    board:
        r[18] = r[2];
        local(0x1b0) = 0;
        local(0x1b4) = 0;
        r[4].ud[0] = 0x100;
        local(0x1b8) = 0x100;
        r[3].ud[0] = 0x88;
        local(0x1bc) = 0x88;
        local(0x1a0) = r[16].uw[0];
        r[2].ud[0] = sx(r[17].uw[0] - 1);
        local(0x1a4) = r[2].uw[0];
        local(0x1a8) = 0x100;
        local(0x1ac) = 0x88;
        r[4] = r[18];
        r[5].ud[0] = sx(call.sp() + 0x1a0);
        r[6].ud[0] = sx(call.sp() + 0x1b0);
        r[7] = r[20];
        if (call.callGuest(8, kSprite, 0x1f550c)) // DrawMenu2DSprite
            return;
    boardDrawn:
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = sx(0x292e90);
        r[8].ud[0] = sx(call.sp() + 0x90);
        bozo::load128(call.ram, call.ctx, call.rt, r[2].uw[0], &r[2]);
        bozo::store128(call.ram, call.ctx, call.rt, r[8].uw[0], &r[2]);
        r[3].ud[0] = sx(gpWord(call, kStatus));
        r[2].ud[0] = sx(r[21].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[4].ud[0] = sx(word(call, r[2].uw[0] + 0x4348));
        r[5].ud[0] = sx(r[16].uw[0] + 0x5e);
        r[6].ud[0] = sx(r[17].uw[0] + 0x72);
        r[7] = r[18];
        r[9].ud[0] = 1;
        r[10] = r[20];
        if (call.callGuest(8, kNumber, 0x1f554c)) // DrawMenuNumber
            return;
    stockDrawn:
        if (toInt(f[21], 0x43040000, false, 0x1f5564)) // x - 132
            return;
    x1:
        r[16] = r[2];
        if (toInt(f[20], 0x41200000, true, 0x1f5580)) // y + 10
            return;
    y1:
        r[17] = r[2];
        r[4] = r[16];
        r[5] = r[17];
        r[6] = r[21];
        r[7] = r[20];
        if (call.callGuest(8, 0x1f4d00, 0x1f559c)) // DngComStatus
            return;
    lifeDrawn:
        if (toInt(f[21], 0x42dc0000, false, 0x1f55b4)) // x - 110
            return;
    x2:
        r[16] = r[2];
        if (toInt(f[22], 0x41900000, false, 0x1f55d0)) // y + 1 - 18
            return;
    y2:
        r[17] = r[2];
        r[2].ud[0] = 0x290000;
        r[4].ud[0] = sx(0x292ea0);
        r[3].ud[0] = sx(call.sp() + 0x1e8);
        r[2].ud[0] = *Ptr<uint64_t>{call.ram, r[4].uw[0]};
        f[0] = word(call, r[4].uw[0] + 8);
        *Ptr<uint64_t>{call.ram, r[3].uw[0]} = r[2].ud[0];
        word(call, r[3].uw[0] + 8) = f[0];
        r[2].ud[0] = sx(w.battleMenuAlphabetTexture);
        local(0x1e8) = r[2].uw[0];
        r[2].ud[0] = sx(w.battleMenuKataTexture);
        local(0x1ec) = r[2].uw[0];
        r[2].ud[0] = sx(w.battleMenuHiraTexture);
        local(0x1f0) = r[2].uw[0];
        r[4].ud[0] = sx(w.menuSaveData);
        r[5] = r[21];
        if (call.callGuest(8, 0x157b50, 0x1f5618)) // CSaveData::GetCharaName
            return;
    named:
        r[4] = r[16];
        r[5] = r[17];
        r[6] = r[2];
        r[7].ud[0] = sx(call.sp() + 0x1e8);
        r[8] = r[20];
        if (call.callGuest(8, 0x23c900, 0x1f5634)) // CharaSelectNameDraw2
            return;
    nameDrawn:
        r[2].ud[0] = 0x42ec0000; // 118.0
        f[0] = r[2].uw[0];
        f[1] = bozo::fsub(call.ctx, f[21], f[0]);
        if (toInt(f[1], 0x41400000, false, 0x1f565c)) // x - 118 - 12
            return;
    x3:
        r[16] = r[2];
        if (toInt(f[20], 0x428c0000, true, 0x1f5678)) // y + 70
            return;
    y3:
        // The equipped weapon: the status + 0x450C + chara x 0xAA8 + its slot (+ 0x4340) x 248.
        r[17] = r[2];
        r[6].ud[0] = sx(gpWord(call, kStatus));
        r[2].ud[0] = sx(r[21].uw[0] + r[6].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int8_t>{call.ram, r[2].uw[0] + 0x4340}));
        r[2].ud[0] = 0xaa8;
        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[21].uw[0], r[2].uw[0]);
        r[2].ud[0] = sx(r[6].uw[0] + r[2].uw[0]);
        r[6].ud[0] = sx(r[2].uw[0] + 0x450c);
        r[2].ud[0] = sx(r[3].uw[0] << 5);
        r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 3);
        r[22].ud[0] = sx(r[6].uw[0] + r[2].uw[0]);
        if (r[22].ud[0] == 0)
            goto message;
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int16_t>{call.ram, r[22].uw[0]}));
        r[5].ud[0] = sx(call.sp() + 0x1f8);
        r[6].ud[0] = sx(call.sp() + 0x1fc);
        if (call.callGuest(8, 0x22dd90, 0x1f56c4)) // RetCTex
            return;
    icon:
        r[19] = r[2];
        if (r[19].ud[0] == 0)
            goto message;
        r[4] = r[22];
        r[5].ud[0] = sx(call.sp() + 0xa0);
        r[6] = {};
        if (call.callGuest(8, 0x225b60, 0x1f56e4)) // WeaponAllValueSet
            return;
    valued:
        r[3].ud[0] = sx(local(0x1fc));
        r[2].ud[0] = sx(local(0x1f8));
        local(0x1d0) = r[2].uw[0];
        local(0x1d4) = r[3].uw[0];
        r[3].ud[0] = 0x20;
        local(0x1d8) = 0x20;
        local(0x1dc) = 0x20;
        r[2].ud[0] = sx(r[16].uw[0] + 2);
        local(0x1c0) = r[2].uw[0];
        r[2].ud[0] = sx(r[17].uw[0] + 2);
        local(0x1c4) = r[2].uw[0];
        local(0x1c8) = 0x20;
        local(0x1cc) = 0x20;
        r[4] = r[19];
        r[5].ud[0] = sx(call.sp() + 0x1c0);
        r[6].ud[0] = sx(call.sp() + 0x1d0);
        r[7] = r[20];
        if (call.callGuest(8, kSprite, 0x1f5730))
            return;
    iconDrawn:
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int16_t>{call.ram, call.sp() + 0xa4}));
        r[5].ud[0] = sx(r[16].uw[0] + 0x20);
        r[6].ud[0] = sx(r[17].uw[0] + 0x14);
        r[7] = r[18];
        r[8].ud[0] = sx(call.sp() + 0x90);
        r[9].ud[0] = 1;
        r[10] = r[20];
        if (call.callGuest(8, kNumber, 0x1f5754))
            return;
    message:
        // Two places worked out and dropped (as in the original), then the message's.
        if (toInt(f[21], 0x42080000, false, 0x1f576c)) // x - 34
            return;
    unused0:
        if (toInt(f[20], 0x42800000, true, 0x1f5784)) // y + 64
            return;
    unused1:
        if (toInt(f[21], 0x42200000, false, 0x1f579c)) // x - 40
            return;
    x4:
        r[16] = r[2];
        if (toInt(f[20], 0x42880000, true, 0x1f57b8)) // y + 68
            return;
    y4:
        r[4] = r[16];
        r[5] = r[2];
        r[6] = r[21];
        r[7].ud[0] = 1;
        r[8] = r[20];
        if (call.callGuest(8, 0x207bc0, 0x1f57d4)) // CharaStatusMsgDraw
            return;
    out:
        f[22] = local(8);
        f[21] = local(4);
        f[20] = local(0);
        call.close(0x200, saves);
    }
    DC_RESUMES(0x1f5420, 0x1f5478, 0x1f54a4, 0x1f54c4, 0x1f550c, 0x1f554c, 0x1f5564, 0x1f5580, 0x1f559c, 0x1f55b4,
               0x1f55d0, 0x1f5618, 0x1f5634, 0x1f565c, 0x1f5678, 0x1f56c4, 0x1f56e4, 0x1f5730, 0x1f5754, 0x1f576c,
               0x1f5784, 0x1f579c, 0x1f57b8, 0x1f57d4);

    // void InitMenuChara(...): the main menu's character select set up: its turn step (menuTurnStep), the window.
    DC_ROUTINE(0x1f72e0, "InitMenuChara__FP1", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1f72f8: goto L1f72f8;
        case 0x1f730c: goto L1f730c;
        case 0x1f7314: goto L1f7314;
        case 0x1f7370: goto L1f7370;
        case 0x1f7424: goto L1f7424;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        if (call.callGuest(8, 0x13ecc0, 0x1f72f8)) // StartReadBG
            return;
    L1f72f8:
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x29d748;
        r[5] = r[16];
        if (call.callGuest(8, 0x22bab0, 0x1f730c)) // LoadFileBGMenuData
            return;
    L1f730c:
        if (call.callGuest(8, 0x13ece0, 0x1f7314)) // ReadBG
            return;
    L1f7314:
        world().itemMenuModelBuilt = 0;
        r[2].ud[0] = 1;
        r[1].ud[0] = 0x1d90000;
        byte(call, 0x1d90473) = static_cast<uint8_t>(r[2].uw[0]);
        r[1].ud[0] = 0x1d90000;
        word(call, 0x1d90474) = 0;
        r[2].ud[0] = 0x42ec0000;
        w.menuCharaSelectX = r[2].uw[0];
        gpWord(call, -0x6a7c) = 0;
        w.menuTurnStep = 0;
        r[2].ud[0] = 0x42700000;
        r[1].ud[0] = 0x1d90000;
        word(call, 0x1d90460) = r[2].uw[0];
        r[2].ud[0] = 0x43200000;
        r[1].ud[0] = 0x1d90000;
        word(call, 0x1d90464) = r[2].uw[0];
        r[6].ud[0] = sx(gpWord(call, -0x6b2c));
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[6].uw[0] + 0x4)));
        r[1].ud[0] = 0x1d90000;
        half(call, 0x1d90470) = static_cast<uint16_t>(r[4].uw[0]);
        r[5] = {};
        goto L1f73d8;
    L1f7370:
        r[3].ud[0] = sx(r[5].uw[0] - r[4].uw[0]);
        r[2].ud[0] = sx(r[5].uw[0] << 1);
        r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
        r[7].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = 0x292b51;
        r[8].ud[0] = sx(r[2].uw[0] + r[7].uw[0]);
        byte(call, r[8].uw[0]) = static_cast<uint8_t>(r[3].uw[0]);
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = 0x292b50;
        r[2].ud[0] = sx(r[2].uw[0] + r[7].uw[0]);
        byte(call, r[2].uw[0]) = static_cast<uint8_t>(r[5].uw[0]);
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = 0x292b54;
        r[2].ud[0] = sx(r[2].uw[0] + r[7].uw[0]);
        word(call, r[2].uw[0]) = 0;
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = 0x292b58;
        r[2].ud[0] = sx(r[2].uw[0] + r[7].uw[0]);
        word(call, r[2].uw[0]) = 0;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[8].uw[0])));
        if (sd(r[2].ud[0]) >= 0)
            goto L1f73d4;
        r[2].ud[0] = sx(r[9].uw[0] + r[2].uw[0]);
        byte(call, r[8].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
    L1f73d4:
        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
    L1f73d8:
        r[1].ud[0] = 0x1d90000;
        r[9].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, 0x1d90472)));
        r[2].ud[0] = sd(r[5].ud[0]) < sd(r[9].ud[0]) ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1f7370))
                return;
            goto L1f7370;
        }
        r[5].ud[0] = sx(r[4].uw[0] + 0x1e);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[6].uw[0] + 0x5)));
        r[2].ud[0] = sx(r[2].uw[0] - 0x1);
        r[1].ud[0] = sd(r[2].ud[0]) < sd(r[4].ud[0]) ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L1f7408;
        r[5].ud[0] = 0x27;
    L1f7408:
        r[2].ud[0] = sx(0xffffffff);
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1da3a0c) = r[2].uw[0];
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = 0x1da2350;
        if (call.callGuest(8, 0x150550, 0x1f7424)) // ClsMes::MakeMesWin
            return;
    L1f7424:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1f72e0, 0x1f72f8, 0x1f730c, 0x1f7314, 0x1f7370, 0x1f7424);

    // void DrawCharaSelect(): the main menu's character select drawn: the characters turning, their names and status.
    DC_ROUTINE(0x1f7e30, "DrawCharaSelect__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0xb0}, {30, 0xa0}, {23, 0x90}, {22, 0x80},
                                                                    {21, 0x70}, {20, 0x60}, {19, 0x50}, {18, 0x40},
                                                                    {17, 0x30}, {16, 0x20}};
        switch (call.from)
        {
        case 0x1f7ee8: goto L1f7ee8;
        case 0x1f7f20: goto L1f7f20;
        case 0x1f7f8c: goto L1f7f8c;
        case 0x1f8000: goto L1f8000;
        case 0x1f804c: goto L1f804c;
        case 0x1f8078: goto L1f8078;
        case 0x1f8084: goto L1f8084;
        case 0x1f8148: goto L1f8148;
        case 0x1f8168: goto L1f8168;
        case 0x1f80d0: goto L1f80d0;
        case 0x1f8200: goto L1f8200;
        case 0x1f820c: goto L1f820c;
        case 0x1f821c: goto L1f821c;
        case 0x1f822c: goto L1f822c;
        case 0x1f8238: goto L1f8238;
        case 0x1f8254: goto L1f8254;
        case 0x1f8260: goto L1f8260;
        case 0x1f8270: goto L1f8270;
        case 0x1f8280: goto L1f8280;
        case 0x1f828c: goto L1f828c;
        case 0x1f81a8: goto L1f81a8;
        case 0x1f833c: goto L1f833c;
        case 0x1f8348: goto L1f8348;
        case 0x1f8358: goto L1f8358;
        case 0x1f8368: goto L1f8368;
        case 0x1f8374: goto L1f8374;
        case 0x1f8390: goto L1f8390;
        case 0x1f839c: goto L1f839c;
        case 0x1f83ac: goto L1f83ac;
        case 0x1f83bc: goto L1f83bc;
        case 0x1f83c8: goto L1f83c8;
        case 0x1f82e0: goto L1f82e0;
        case 0x1f850c: goto L1f850c;
        case 0x1f85a0: goto L1f85a0;
        case 0x1f8604: goto L1f8604;
        case 0x1f86b8: goto L1f86b8;
        case 0x1f86c8: goto L1f86c8;
        case 0x1f86e0: goto L1f86e0;
        case 0x1f87bc: goto L1f87bc;
        case 0x1f87c8: goto L1f87c8;
        case 0x1f87d8: goto L1f87d8;
        case 0x1f87e8: goto L1f87e8;
        case 0x1f8810: goto L1f8810;
        case 0x1f881c: goto L1f881c;
        case 0x1f88b8: goto L1f88b8;
        case 0x1f89c8: goto L1f89c8;
        case 0x1f89d8: goto L1f89d8;
        case 0x1f89e8: goto L1f89e8;
        case 0x1f89f8: goto L1f89f8;
        case 0x1f8a20: goto L1f8a20;
        case 0x1f83fc: goto L1f83fc;
        case 0x1f8aa4: goto L1f8aa4;
        case 0x1f8acc: goto L1f8acc;
        case 0x1f8adc: goto L1f8adc;
        case 0x1f8af0: goto L1f8af0;
        case 0x1f8b24: goto L1f8b24;
        case 0x1f8b60: goto L1f8b60;
        case 0x1f8bd4: goto L1f8bd4;
        case 0x1f8be0: goto L1f8be0;
        case 0x1f8bf0: goto L1f8bf0;
        case 0x1f8c00: goto L1f8c00;
        case 0x1f8c10: goto L1f8c10;
        case 0x1f8c20: goto L1f8c20;
        case 0x1f8c34: goto L1f8c34;
        case 0x1f8c40: goto L1f8c40;
        case 0x1f8c84: goto L1f8c84;
        case 0x1f8cac: goto L1f8cac;
        case 0x1f8cbc: goto L1f8cbc;
        case 0x1f8cd4: goto L1f8cd4;
        default: break;
        }
        call.open(0x110, saves);
        word(call, call.sp() + 0x18) = f[26];
        word(call, call.sp() + 0x14) = f[25];
        word(call, call.sp() + 0x10) = f[24];
        word(call, call.sp() + 0xc) = f[23];
        word(call, call.sp() + 0x8) = f[22];
        word(call, call.sp() + 0x4) = f[21];
        word(call, call.sp()) = f[20];
        r[3].ud[0] = sx(world().itemMenuModelBuilt);
        if (r[3].ud[0] == 0)
            goto L1f8cd4;
        r[16].ud[0] = 0x80;
        r[17] = r[16];
        r[1].ud[0] = 0x1d90000;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, 0x1d90473)));
        r[2].ud[0] = 5;
        if (r[3].ud[0] == r[2].ud[0])
            goto L1f7f30;
        r[2].ud[0] = 4;
        if (r[3].ud[0] == r[2].ud[0])
            goto L1f7f30;
        r[2].ud[0] = 2;
        if (r[3].ud[0] == r[2].ud[0])
            goto L1f7ef8;
        r[2].ud[0] = 1;
        if (r[3].ud[0] == r[2].ud[0])
            goto L1f7ecc;
        goto L1f7f58;
    L1f7ecc:
        r[2].ud[0] = 0x41200000;
        f[1] = r[2].uw[0];
        r[1].ud[0] = 0x1d90000;
        f[0] = word(call, 0x1d90474);
        f[12] = bozo::fmul(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x1f7ee8)) // fptosi
            return;
    L1f7ee8:
        r[16] = r[2];
        r[17] = r[16];
        goto L1f7f58;
    L1f7ef8:
        r[2].ud[0] = 0x43000000;
        f[2] = r[2].uw[0];
        r[2].ud[0] = 0x41400000;
        f[1] = r[2].uw[0];
        r[1].ud[0] = 0x1d90000;
        f[0] = word(call, 0x1d90474);
        f[0] = bozo::fmul(call.ctx, f[1], f[0]);
        f[12] = bozo::fsub(call.ctx, f[2], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x1f7f20)) // fptosi
            return;
    L1f7f20:
        r[16] = r[2];
        r[17] = r[16];
        goto L1f7f58;
    L1f7f30:
        r[1].ud[0] = 0x1d90000;
        r[4].ud[0] = sx(word(call, 0x1d90478));
        r[2].ud[0] = sx(r[4].uw[0] << 1);
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[3].ud[0] = 0x80;
        r[16].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
        r[2].ud[0] = sx(r[4].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 1);
        r[17].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
    L1f7f58:
        r[1].ud[0] = sd(r[17].ud[0]) < 129 ? 1 : 0;
        if (r[1].ud[0] != 0)
            goto L1f7f68;
        r[17].ud[0] = 0x80;
    L1f7f68:
        if (sd(r[17].ud[0]) >= 0)
            goto L1f7f74;
        r[17] = {};
    L1f7f74:
        if (sd(r[16].ud[0]) >= 0)
            goto L1f7f80;
        r[16] = {};
    L1f7f80:
        r[4].ud[0] = sx(world().itemMenuTexBlock);
        if (call.callGuest(8, 0x22d0e0, 0x1f7f8c)) // MenuTextureReload
            return;
    L1f7f8c:
        r[4].ud[0] = sx(call.sp() + 0x108);
        r[2].ud[0] = dword(call, call.gpRelative(-0x7408));
        dword(call, r[4].uw[0]) = r[2].ud[0];
        r[3].ud[0] = byte(call, call.sp() + 0x108);
        r[6].ud[0] = 0 & 0x3;
        r[2].ud[0] = sx(0xfffffffc);
        r[2].ud[0] = r[3].ud[0] & r[2].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[6].ud[0];
        byte(call, call.sp() + 0x108) = static_cast<uint8_t>(r[2].uw[0]);
        r[5].ud[0] = byte(call, call.sp() + 0x108);
        r[3].ud[0] = 0 + 0x8;
        r[2].ud[0] = sx(0xfffffff3);
        r[2].ud[0] = r[5].ud[0] & r[2].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        byte(call, call.sp() + 0x108) = static_cast<uint8_t>(r[2].uw[0]);
        r[5].ud[0] = byte(call, call.sp() + 0x108);
        r[3].ud[0] = sx(r[6].uw[0] << 4);
        r[2].ud[0] = sx(0xffffffcf);
        r[2].ud[0] = r[5].ud[0] & r[2].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        byte(call, call.sp() + 0x108) = static_cast<uint8_t>(r[2].uw[0]);
        r[5].ud[0] = byte(call, call.sp() + 0x108);
        r[3].ud[0] = 0 + 0x40;
        r[2].ud[0] = sx(0xffffff3f);
        r[2].ud[0] = r[5].ud[0] & r[2].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        byte(call, call.sp() + 0x108) = static_cast<uint8_t>(r[2].uw[0]);
        if (call.callGuest(8, 0x12ef90, 0x1f8000)) // MGSetGsALPHA
            return;
    L1f8000:
        word(call, call.sp() + 0xd0) = 0;
        word(call, call.sp() + 0xd4) = 0;
        r[2].ud[0] = 0x80;
        word(call, call.sp() + 0xd8) = r[2].uw[0];
        word(call, call.sp() + 0xdc) = r[2].uw[0];
        r[2].ud[0] = 0x12a;
        word(call, call.sp() + 0xc0) = r[2].uw[0];
        r[2].ud[0] = 0x32;
        word(call, call.sp() + 0xc4) = r[2].uw[0];
        r[2].ud[0] = 0x118;
        word(call, call.sp() + 0xc8) = r[2].uw[0];
        word(call, call.sp() + 0xcc) = r[2].uw[0];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29d7e0;
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x1f804c)) // CTextureManager::GetTexture
            return;
    L1f804c:
        r[3].ud[0] = sx(r[17].uw[0] << 3);
        r[4].ud[0] = sx(r[3].uw[0] - r[17].uw[0]);
        r[3].ud[0] = sx(r[4].uw[0] << 2);
        r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 2);
        r[7].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[3].uw[0]) >> 7));
        r[4] = r[2];
        r[5].ud[0] = sx(call.sp() + 0xc0);
        r[6].ud[0] = sx(call.sp() + 0xd0);
        if (call.callGuest(8, 0x22cf20, 0x1f8078)) // DrawMenu2DSprite
            return;
    L1f8078:
        r[4] = {};
        if (call.callGuest(8, 0x12ef90, 0x1f8084)) // MGSetGsALPHA
            return;
    L1f8084:
        r[1].ud[0] = 0x1d90000;
        r[6].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, 0x1d90473)));
        r[3].ud[0] = 4;
        if (r[6].ud[0] == r[3].ud[0])
            goto L1f82bc;
        r[3].ud[0] = 5;
        if (r[6].ud[0] == r[3].ud[0])
            goto L1f82bc;
        r[3].ud[0] = 3;
        if (r[6].ud[0] == r[3].ud[0])
            goto L1f819c;
        r[3].ud[0] = 1;
        if (r[6].ud[0] == r[3].ud[0])
            goto L1f80c4;
        goto L1f83f0;
    L1f80c4:
        r[17] = {};
        goto L1f8180;
    L1f80d0:
        r[2].ud[0] = 0x41a00000;
        f[2] = r[2].uw[0];
        f[0] = w.menuCharaSelectX;
        f[0] = bozo::fdiv(call.ctx, f[0], f[2]);
        r[1].ud[0] = 0x1d90000;
        f[3] = word(call, 0x1d90474);
        f[20] = bozo::fmul(call.ctx, f[0], f[3]);
        f[4] = w.menuSixthTurn;
        r[2].ud[0] = sx(r[17].uw[0] << 1);
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        r[18].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = 0x292b51;
        r[2].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0])));
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = 0x3f800000;
        f[0] = r[2].uw[0];
        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
        call.ctx->facc = bozo::fmul(call.ctx, f[4], f[0]);
        f[0] = bozo::fdiv(call.ctx, f[4], f[2]);
        f[1] = bozo::fmadd(call.ctx, call.ctx->facc, f[0], f[3]);
        f[0] = gpWord(call, -0x7f50);
        f[21] = bozo::fadd(call.ctx, f[0], f[1]);
        f[12] = f[21];
        if (call.callGuest(8, 0x11d6b0, 0x1f8148)) // cosf
            return;
    L1f8148:
        f[0] = bozo::fmul(call.ctx, f[20], f[0]);
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = 0x292b54;
        r[2].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
        word(call, r[2].uw[0]) = f[0];
        f[12] = f[21];
        if (call.callGuest(8, 0x11d8a0, 0x1f8168)) // sinf
            return;
    L1f8168:
        f[0] = bozo::fmul(call.ctx, f[20], f[0]);
        r[3].ud[0] = 0x290000;
        r[3].ud[0] = 0x292b58;
        r[3].ud[0] = sx(r[3].uw[0] + r[18].uw[0]);
        word(call, r[3].uw[0]) = f[0];
        r[17].ud[0] = sx(r[17].uw[0] + 0x1);
    L1f8180:
        r[1].ud[0] = 0x1d90000;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, 0x1d90472)));
        r[3].ud[0] = sd(r[17].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1f80d0))
                return;
            goto L1f80d0;
        }
        goto L1f83f0;
    L1f819c:
        r[17] = {};
        goto L1f82a0;
    L1f81a8:
        f[20] = w.menuCharaSelectX;
        r[2].ud[0] = sx(r[17].uw[0] << 1);
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        r[18].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = 0x292b51;
        r[2].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0])));
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        f[0] = w.menuSixthTurn;
        call.ctx->facc = bozo::fmul(call.ctx, f[0], f[1]);
        f[1] = w.menuTurnStep;
        r[1].ud[0] = 0x1d90000;
        f[0] = word(call, 0x1d90474);
        f[1] = bozo::fmadd(call.ctx, call.ctx->facc, f[1], f[0]);
        f[0] = gpWord(call, -0x7f50);
        f[21] = bozo::fadd(call.ctx, f[0], f[1]);
        f[12] = f[21];
        if (call.callGuest(8, 0x111240, 0x1f8200)) // fptodp
            return;
    L1f8200:
        r[4] = r[2];
        if (call.callGuest(8, 0x11cfd0, 0x1f820c)) // cos
            return;
    L1f820c:
        r[19] = r[2];
        f[12] = f[20];
        if (call.callGuest(8, 0x111240, 0x1f821c)) // fptodp
            return;
    L1f821c:
        r[4] = r[2];
        r[5] = r[19];
        if (call.callGuest(8, 0x10fe78, 0x1f822c)) // dpmul
            return;
    L1f822c:
        r[4] = r[2];
        if (call.callGuest(8, 0x110648, 0x1f8238)) // dptofp
            return;
    L1f8238:
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = 0x292b54;
        r[2].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
        word(call, r[2].uw[0]) = f[0];
        f[12] = f[21];
        if (call.callGuest(8, 0x111240, 0x1f8254)) // fptodp
            return;
    L1f8254:
        r[4] = r[2];
        if (call.callGuest(8, 0x11d310, 0x1f8260)) // sin
            return;
    L1f8260:
        r[19] = r[2];
        f[12] = f[20];
        if (call.callGuest(8, 0x111240, 0x1f8270)) // fptodp
            return;
    L1f8270:
        r[4] = r[2];
        r[5] = r[19];
        if (call.callGuest(8, 0x10fe78, 0x1f8280)) // dpmul
            return;
    L1f8280:
        r[4] = r[2];
        if (call.callGuest(8, 0x110648, 0x1f828c)) // dptofp
            return;
    L1f828c:
        r[3].ud[0] = 0x290000;
        r[3].ud[0] = 0x292b58;
        r[3].ud[0] = sx(r[3].uw[0] + r[18].uw[0]);
        word(call, r[3].uw[0]) = f[0];
        r[17].ud[0] = sx(r[17].uw[0] + 0x1);
    L1f82a0:
        r[1].ud[0] = 0x1d90000;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, 0x1d90472)));
        r[3].ud[0] = sd(r[17].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1f81a8))
                return;
            goto L1f81a8;
        }
        goto L1f83f0;
    L1f82bc:
        f[1] = w.menuCharaSelectX;
        r[1].ud[0] = 0x1d90000;
        f[0] = word(call, 0x1d90478);
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        w.menuCharaSelectX = f[0];
        r[17] = {};
        goto L1f83dc;
    L1f82e0:
        f[20] = w.menuCharaSelectX;
        r[2].ud[0] = sx(r[17].uw[0] << 1);
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        r[18].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = 0x292b51;
        r[2].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0])));
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        f[0] = w.menuSixthTurn;
        call.ctx->facc = bozo::fmul(call.ctx, f[0], f[1]);
        r[1].ud[0] = 0x1d90000;
        f[0] = word(call, 0x1d90478);
        f[1] = bozo::ps2f::fromInt(f[0]);
        f[0] = w.menuTurnStep;
        f[1] = bozo::fmadd(call.ctx, call.ctx->facc, f[0], f[1]);
        f[0] = gpWord(call, -0x7f50);
        f[21] = bozo::fadd(call.ctx, f[0], f[1]);
        f[12] = f[21];
        if (call.callGuest(8, 0x111240, 0x1f833c)) // fptodp
            return;
    L1f833c:
        r[4] = r[2];
        if (call.callGuest(8, 0x11cfd0, 0x1f8348)) // cos
            return;
    L1f8348:
        r[19] = r[2];
        f[12] = f[20];
        if (call.callGuest(8, 0x111240, 0x1f8358)) // fptodp
            return;
    L1f8358:
        r[4] = r[2];
        r[5] = r[19];
        if (call.callGuest(8, 0x10fe78, 0x1f8368)) // dpmul
            return;
    L1f8368:
        r[4] = r[2];
        if (call.callGuest(8, 0x110648, 0x1f8374)) // dptofp
            return;
    L1f8374:
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = 0x292b54;
        r[2].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
        word(call, r[2].uw[0]) = f[0];
        f[12] = f[21];
        if (call.callGuest(8, 0x111240, 0x1f8390)) // fptodp
            return;
    L1f8390:
        r[4] = r[2];
        if (call.callGuest(8, 0x11d310, 0x1f839c)) // sin
            return;
    L1f839c:
        r[19] = r[2];
        f[12] = f[20];
        if (call.callGuest(8, 0x111240, 0x1f83ac)) // fptodp
            return;
    L1f83ac:
        r[4] = r[2];
        r[5] = r[19];
        if (call.callGuest(8, 0x10fe78, 0x1f83bc)) // dpmul
            return;
    L1f83bc:
        r[4] = r[2];
        if (call.callGuest(8, 0x110648, 0x1f83c8)) // dptofp
            return;
    L1f83c8:
        r[3].ud[0] = 0x290000;
        r[3].ud[0] = 0x292b58;
        r[3].ud[0] = sx(r[3].uw[0] + r[18].uw[0]);
        word(call, r[3].uw[0]) = f[0];
        r[17].ud[0] = sx(r[17].uw[0] + 0x1);
    L1f83dc:
        r[1].ud[0] = 0x1d90000;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, 0x1d90472)));
        r[3].ud[0] = sd(r[17].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1f82e0))
                return;
            goto L1f82e0;
        }
    L1f83f0:
        r[20] = {};
        goto L1f8a24;
    L1f83fc:
        r[2].ud[0] = sx(r[20].uw[0] << 1);
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        r[21].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = 0x292b54;
        r[23].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
        f[1] = word(call, r[23].uw[0]);
        r[2].ud[0] = 0x43c50000;
        f[0] = r[2].uw[0];
        f[23] = bozo::fadd(call.ctx, f[0], f[1]);
        f[21] = f[23];
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = 0x292b58;
        r[22].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
        f[1] = word(call, r[22].uw[0]);
        r[2].ud[0] = 0x42f00000;
        f[0] = r[2].uw[0];
        f[26] = bozo::fadd(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x42b40000;
        f[20] = r[2].uw[0];
        r[18] = r[16];
        r[17] = r[16];
        r[19] = {};
        f[22] = w.menuTurnStep;
        f[0] = 0;
        {
            const bool c = bozo::ps2f::le(f[22], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L1f8498;
        }
        r[3].ud[0] = sx(r[6].uw[0] - 0x1);
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = 0x292b51;
        r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0])));
        if (r[3].ud[0] == r[2].ud[0])
            goto L1f84cc;
    L1f8498:
        f[0] = 0;
        {
            const bool c = bozo::ps2f::lt(f[22], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L1f8518;
        }
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = 0x292b51;
        r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0])));
        r[2].ud[0] = 1;
        if (r[3].ud[0] != r[2].ud[0])
            goto L1f8518;
    L1f84cc:
        r[1].ud[0] = 0x1d90000;
        f[1] = word(call, 0x1d90474);
        f[0] = gpWord(call, -0x7d1c);
        f[0] = bozo::fmul(call.ctx, f[0], f[1]);
        f[21] = bozo::fsub(call.ctx, f[23], f[0]);
        f[20] = bozo::fadd(call.ctx, f[20], f[0]);
        r[2].ud[0] = 0x43000000;
        f[0] = r[2].uw[0];
        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x41a80000;
        f[0] = r[2].uw[0];
        f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x1f850c)) // fptosi
            return;
    L1f850c:
        r[19] = r[2];
        r[2].ud[0] = 0x80;
        r[17].ud[0] = sx(r[2].uw[0] - r[19].uw[0]);
    L1f8518:
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = 0x292b51;
        r[21].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[21].uw[0])));
        if (r[2].ud[0] != 0)
            goto L1f865c;
        r[1].ud[0] = 0x1d90000;
        f[24] = word(call, 0x1d90474);
        r[2].ud[0] = 0x41a00000;
        f[0] = r[2].uw[0];
        f[1] = bozo::fsub(call.ctx, f[24], f[0]);
        r[2].ud[0] = 0x3f800000;
        f[0] = r[2].uw[0];
        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
        f[1] = gpWord(call, -0x7d1c);
        f[0] = bozo::fmul(call.ctx, f[1], f[0]);
        f[21] = bozo::fadd(call.ctx, f[23], f[0]);
        f[25] = bozo::fmul(call.ctx, f[1], f[24]);
        r[2].ud[0] = 0x42d40000;
        f[0] = r[2].uw[0];
        f[20] = bozo::fsub(call.ctx, f[0], f[25]);
        f[0] = r[16].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[1] = bozo::fmul(call.ctx, f[0], f[24]);
        r[2].ud[0] = 0x41a80000;
        f[0] = r[2].uw[0];
        f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x1f85a0)) // fptosi
            return;
    L1f85a0:
        r[17] = r[2];
        f[0] = 0;
        {
            const bool c = bozo::ps2f::eq(f[0], f[22]);
            call.leaveCondition(c);
            if (!c)
                goto L1f85cc;
        }
        r[18].ud[0] = 0x80;
        r[19] = r[18];
        goto L1f8608;
    L1f85cc:
        r[1].ud[0] = 0x1d90000;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, 0x1d90473)));
        r[2].ud[0] = 3;
        if (r[3].ud[0] != r[2].ud[0])
            goto L1f8608;
        r[2].ud[0] = 0x43000000;
        f[1] = r[2].uw[0];
        r[2].ud[0] = 0x41200000;
        f[0] = r[2].uw[0];
        f[0] = bozo::fmul(call.ctx, f[0], f[24]);
        f[12] = bozo::fsub(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x1f8604)) // fptosi
            return;
    L1f8604:
        r[19] = r[2];
    L1f8608:
        r[1].ud[0] = 0x1d90000;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, 0x1d90473)));
        r[2].ud[0] = 2;
        if (r[3].ud[0] == r[2].ud[0])
            goto L1f8648;
        r[2].ud[0] = 1;
        if (r[3].ud[0] == r[2].ud[0])
            goto L1f8648;
        r[2].ud[0] = 4;
        if (r[3].ud[0] == r[2].ud[0])
            goto L1f8648;
        r[2].ud[0] = 5;
        if (r[3].ud[0] == r[2].ud[0])
            goto L1f8648;
        goto L1f865c;
    L1f8648:
        f[20] = bozo::fadd(call.ctx, f[20], f[25]);
        f[21] = bozo::fsub(call.ctx, f[21], f[25]);
        r[17] = {};
        r[18] = r[16];
        r[19] = r[16];
    L1f865c:
        r[2].ud[0] = sx(gpWord(call, -0x6b2c));
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0] + 0x5)));
        r[1].ud[0] = sd(r[20].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L1f8810;
        r[2].ud[0] = 0x41b80000;
        f[0] = r[2].uw[0];
        f[22] = bozo::fadd(call.ctx, f[0], f[23]);
        r[2].ud[0] = 0x42ac0000;
        f[0] = r[2].uw[0];
        f[23] = bozo::fadd(call.ctx, f[0], f[26]);
        r[1].ud[0] = sd(r[17].ud[0]) < 129 ? 1 : 0;
        if (r[1].ud[0] != 0)
            goto L1f86a0;
        r[17].ud[0] = 0x80;
    L1f86a0:
        if (sd(r[17].ud[0]) >= 0)
            goto L1f86ac;
        r[17] = {};
    L1f86ac:
        f[12] = f[22];
        if (call.callGuest(8, 0x1110b0, 0x1f86b8)) // fptosi
            return;
    L1f86b8:
        r[30] = r[2];
        f[12] = f[23];
        if (call.callGuest(8, 0x1110b0, 0x1f86c8)) // fptosi
            return;
    L1f86c8:
        r[4] = r[30];
        r[5] = r[2];
        r[6] = r[20];
        r[7] = r[17];
        if (call.callGuest(8, 0x1f4870, 0x1f86e0)) // DrawOtherCharaStatus
            return;
    L1f86e0:
        r[3].ud[0] = 0x43c50000;
        f[1] = r[3].uw[0];
        f[0] = word(call, r[23].uw[0]);
        f[1] = bozo::fadd(call.ctx, f[1], f[0]);
        r[3].ud[0] = 0x41e80000;
        f[0] = r[3].uw[0];
        f[22] = bozo::fsub(call.ctx, f[1], f[0]);
        r[3].ud[0] = 0x42f00000;
        f[1] = r[3].uw[0];
        f[0] = word(call, r[22].uw[0]);
        f[1] = bozo::fadd(call.ctx, f[1], f[0]);
        r[3].ud[0] = 0x40400000;
        f[0] = r[3].uw[0];
        f[23] = bozo::fsub(call.ctx, f[1], f[0]);
        r[1].ud[0] = sd(r[19].ud[0]) < 129 ? 1 : 0;
        if (r[1].ud[0] != 0)
            goto L1f8730;
        r[19].ud[0] = 0x80;
    L1f8730:
        if (sd(r[19].ud[0]) >= 0)
            goto L1f873c;
        r[19] = {};
    L1f873c:
        r[3].ud[0] = 0xffffffffc3960000ull;
        f[0] = r[3].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[22], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L1f8a20;
        }
        r[3].ud[0] = 0x28a;
        f[0] = r[3].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        {
            const bool c = bozo::ps2f::lt(f[0], f[22]);
            call.leaveCondition(c);
            if (c)
                goto L1f8a20;
        }
        r[3].ud[0] = 0xffffffffc3020000ull;
        f[0] = r[3].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[26], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L1f8a20;
        }
        r[3].ud[0] = 0x43e00000;
        f[0] = r[3].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[0], f[26]);
            call.leaveCondition(c);
            if (c)
                goto L1f8a20;
        }
        r[4].ud[0] = sx(world().itemMenuTexBlock);
        if (call.callGuest(8, 0x22d0e0, 0x1f87bc)) // MenuTextureReload
            return;
    L1f87bc:
        f[12] = f[20];
        if (call.callGuest(8, 0x1110b0, 0x1f87c8)) // fptosi
            return;
    L1f87c8:
        r[17] = r[2];
        f[12] = f[21];
        if (call.callGuest(8, 0x1110b0, 0x1f87d8)) // fptosi
            return;
    L1f87d8:
        r[22] = r[2];
        f[12] = f[26];
        if (call.callGuest(8, 0x1110b0, 0x1f87e8)) // fptosi
            return;
    L1f87e8:
        f[12] = f[22];
        f[13] = f[23];
        r[4] = r[20];
        r[5] = r[19];
        r[6] = r[17];
        r[7] = r[18];
        r[8] = r[22];
        r[9] = r[2];
        if (call.callGuest(8, 0x1f5420, 0x1f8810)) // DrawSelCharaStatus
            return;
    L1f8810:
        r[4].ud[0] = sx(world().itemMenuTexBlock);
        if (call.callGuest(8, 0x22d0e0, 0x1f881c)) // MenuTextureReload
            return;
    L1f881c:
        r[19].ud[0] = sx(world().charaFaceTexture);
        r[3] = {};
        r[7].ud[0] = 0x6a;
        r[6].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[20].uw[0], r[7].uw[0]);
        r[1].ud[0] = sd(r[20].ud[0]) < 3 ? 1 : 0;
        if (r[1].ud[0] != 0)
            goto L1f8844;
        r[3] = r[7];
        r[6].ud[0] = sx(r[20].uw[0] - 0x3);
        r[6].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[6].uw[0], r[7].uw[0]);
    L1f8844:
        r[17].ud[0] = 0x80;
        r[10].ud[0] = sx(gpWord(call, -0x6b2c));
        r[8].ud[0] = sx(r[20].uw[0] << 1);
        r[8].ud[0] = sx(r[8].uw[0] + r[10].uw[0]);
        r[9].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[8].uw[0] + 0x12)));
        r[8].ud[0] = sx(r[20].uw[0] << 2);
        r[8].ud[0] = sx(r[8].uw[0] + r[10].uw[0]);
        r[8].ud[0] = sx(word(call, r[8].uw[0] + 0x42c8));
        if (sd(r[9].ud[0]) <= 0)
            goto L1f8878;
        r[8].ud[0] = r[8].ud[0] & 0x2;
        if (r[8].ud[0] == 0)
            goto L1f887c;
    L1f8878:
        r[17].ud[0] = 0x50;
    L1f887c:
        r[8].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[10].uw[0] + 0x5)));
        r[1].ud[0] = sd(r[20].ud[0]) < sd(r[8].ud[0]) ? 1 : 0;
        if (r[1].ud[0] != 0)
            goto L1f88f0;
        r[19].ud[0] = sx(w.menuNoCharaTexture);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[21].uw[0])));
        if (r[3].ud[0] != 0)
            goto L1f88d0;
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29d7e8;
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x1f88b8)) // CTextureManager::GetTexture
            return;
    L1f88b8:
        r[19] = r[2];
        r[6].ud[0] = 0xc;
        r[3] = r[6];
        r[7].ud[0] = 0x6a;
        goto L1f88ec;
    L1f88d0:
        r[6].ud[0] = 0x13;
        r[3] = r[6];
        r[7].ud[0] = 0x5a;
        r[8].ud[0] = 0x3f800000;
        f[0] = r[8].uw[0];
        f[20] = bozo::fsub(call.ctx, f[20], f[0]);
    L1f88ec:
        r[17].ud[0] = 0x80;
    L1f88f0:
        r[1].ud[0] = sd(r[18].ud[0]) < 129 ? 1 : 0;
        if (r[1].ud[0] != 0)
            goto L1f8900;
        r[18].ud[0] = 0x80;
    L1f8900:
        if (sd(r[18].ud[0]) >= 0)
            goto L1f890c;
        r[18] = {};
    L1f890c:
        r[1].ud[0] = 0x1d90000;
        r[9].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, 0x1d90473)));
        r[8].ud[0] = 5;
        if (r[9].ud[0] == r[8].ud[0])
            goto L1f892c;
        r[8].ud[0] = 4;
        if (r[9].ud[0] != r[8].ud[0])
            goto L1f894c;
    L1f892c:
        r[9].ud[0] = 0x80;
        r[1].ud[0] = 0x1d90000;
        r[8].ud[0] = sx(word(call, 0x1d90478));
        r[8].ud[0] = sx(r[8].uw[0] << 1);
        r[18].ud[0] = sx(r[9].uw[0] - r[8].uw[0]);
        if (sd(r[18].ud[0]) >= 0)
            goto L1f894c;
        r[18] = {};
    L1f894c:
        f[1] = 0;
        {
            const bool c = bozo::ps2f::lt(f[1], f[21]);
            call.leaveCondition(c);
            if (!c)
                goto L1f8a20;
        }
        r[8].ud[0] = 0x44200000;
        f[0] = r[8].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[21], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L1f8a20;
        }
        {
            const bool c = bozo::ps2f::lt(f[1], f[26]);
            call.leaveCondition(c);
            if (!c)
                goto L1f8a20;
        }
        r[8].ud[0] = 0x43e00000;
        f[0] = r[8].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[26], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L1f8a20;
        }
        word(call, call.sp() + 0xf0) = r[3].uw[0];
        word(call, call.sp() + 0xf4) = r[6].uw[0];
        word(call, call.sp() + 0xf8) = r[7].uw[0];
        word(call, call.sp() + 0xfc) = r[7].uw[0];
        f[12] = f[21];
        if (call.callGuest(8, 0x1110b0, 0x1f89c8)) // fptosi
            return;
    L1f89c8:
        word(call, call.sp() + 0xe0) = r[2].uw[0];
        f[12] = f[26];
        if (call.callGuest(8, 0x1110b0, 0x1f89d8)) // fptosi
            return;
    L1f89d8:
        word(call, call.sp() + 0xe4) = r[2].uw[0];
        f[12] = f[20];
        if (call.callGuest(8, 0x1110b0, 0x1f89e8)) // fptosi
            return;
    L1f89e8:
        word(call, call.sp() + 0xe8) = r[2].uw[0];
        f[12] = f[20];
        if (call.callGuest(8, 0x1110b0, 0x1f89f8)) // fptosi
            return;
    L1f89f8:
        word(call, call.sp() + 0xec) = r[2].uw[0];
        r[7].ud[0] = r[17].ud[0] & 0xff;
        r[8] = r[7];
        r[9] = r[7];
        r[4] = r[19];
        r[5].ud[0] = sx(call.sp() + 0xe0);
        r[6].ud[0] = sx(call.sp() + 0xf0);
        r[10] = r[18];
        if (call.callGuest(8, 0x22cf90, 0x1f8a20)) // DrawMenu2DSprite
            return;
    L1f8a20:
        r[20].ud[0] = sx(r[20].uw[0] + 0x1);
    L1f8a24:
        r[1].ud[0] = 0x1d90000;
        r[6].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, 0x1d90472)));
        r[3].ud[0] = sd(r[20].ud[0]) < sd(r[6].ud[0]) ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1f83fc))
                return;
            goto L1f83fc;
        }
        r[3].ud[0] = sx(0xffffffff);
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1da0be4) = r[3].uw[0];
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1da0c28) = 0;
        r[1].ud[0] = 0x1d90000;
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, 0x1d90473)));
        r[3].ud[0] = 5;
        if (r[4].ud[0] == r[3].ud[0])
            goto L1f8cd4;
        r[3].ud[0] = 4;
        if (r[4].ud[0] == r[3].ud[0])
            goto L1f8cd4;
        r[3].ud[0] = 2;
        if (r[4].ud[0] == r[3].ud[0])
            goto L1f8cd4;
        r[3].ud[0] = 1;
        if (r[4].ud[0] == r[3].ud[0])
            goto L1f8cd4;
        r[2].ud[0] = 6;
        if (r[4].ud[0] == r[2].ud[0])
            goto L1f8a98;
        goto L1f8ae4;
    L1f8a98:
        r[4].ud[0] = 0x40;
        if (call.callGuest(8, 0x22d280, 0x1f8aa4)) // AllFadeForMenu
            return;
    L1f8aa4:
        r[2].ud[0] = 5;
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1da0be4) = r[2].uw[0];
        r[2].ud[0] = 1;
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1da0c28) = r[2].uw[0];
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = 0x1da0b90;
        if (call.callGuest(8, 0x14dd90, 0x1f8acc)) // ClsMes::Step
            return;
    L1f8acc:
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = 0x1da0b90;
        if (call.callGuest(8, 0x153310, 0x1f8adc)) // ClsMes::DrawMesWin
            return;
    L1f8adc:
        goto L1f8cd4;
    L1f8ae4:
        f[12] = gpWord(call, -0x7f50);
        if (call.callGuest(8, 0x11d6b0, 0x1f8af0)) // cosf
            return;
    L1f8af0:
        f[1] = w.menuCharaSelectX;
        f[1] = bozo::fmul(call.ctx, f[1], f[0]);
        r[2].ud[0] = 0x43c50000;
        f[0] = r[2].uw[0];
        f[1] = bozo::fadd(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x43380000;
        f[0] = r[2].uw[0];
        f[20] = bozo::fsub(call.ctx, f[1], f[0]);
        f[12] = gpWord(call, -0x7f50);
        if (call.callGuest(8, 0x11d8a0, 0x1f8b24)) // sinf
            return;
    L1f8b24:
        f[1] = w.menuCharaSelectX;
        f[1] = bozo::fmul(call.ctx, f[1], f[0]);
        r[2].ud[0] = 0x42f00000;
        f[0] = r[2].uw[0];
        f[1] = bozo::fadd(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x41d00000;
        f[0] = r[2].uw[0];
        f[26] = bozo::fsub(call.ctx, f[1], f[0]);
        r[16].ud[0] = 0x102;
        r[17].ud[0] = 0x3c;
        r[7] = {};
        goto L1f8b88;
    L1f8b60:
        r[2].ud[0] = sx(r[7].uw[0] << 1);
        r[2].ud[0] = sx(r[2].uw[0] + r[7].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = 0x292b51;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0])));
        if (r[2].ud[0] == 0)
            goto L1f8b94;
        r[7].ud[0] = sx(r[7].uw[0] + 0x1);
    L1f8b88:
        r[2].ud[0] = sd(r[7].ud[0]) < 6 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1f8b60))
                return;
            goto L1f8b60;
        }
    L1f8b94:
        r[2].ud[0] = sx(gpWord(call, -0x6b2c));
        r[6].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0] + 0x5)));
        r[2].ud[0] = sx(r[7].uw[0] << 1);
        r[2].ud[0] = sx(r[2].uw[0] + r[7].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = 0x292b50;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0])));
        r[1].ud[0] = sd(r[2].ud[0]) < sd(r[6].ud[0]) ? 1 : 0;
        if (r[1].ud[0] != 0)
            goto L1f8c48;
        r[17].ud[0] = 0xa0;
        f[12] = gpWord(call, -0x7f50);
        if (call.callGuest(8, 0x111240, 0x1f8bd4)) // fptodp
            return;
    L1f8bd4:
        r[4] = r[2];
        if (call.callGuest(8, 0x11cfd0, 0x1f8be0)) // cos
            return;
    L1f8be0:
        r[16] = r[2];
        f[12] = w.menuCharaSelectX;
        if (call.callGuest(8, 0x111240, 0x1f8bf0)) // fptodp
            return;
    L1f8bf0:
        r[4] = r[2];
        r[5] = r[16];
        if (call.callGuest(8, 0x10fe78, 0x1f8c00)) // dpmul
            return;
    L1f8c00:
        r[16] = r[2];
        r[4].ud[0] = 0x18a;
        if (call.callGuest(8, 0x1103f0, 0x1f8c10)) // litodp
            return;
    L1f8c10:
        r[4] = r[2];
        r[5] = r[16];
        if (call.callGuest(8, 0x10fdb8, 0x1f8c20)) // dpadd
            return;
    L1f8c20:
        r[3].ud[0] = 0x403e0000;
        r[5].ud[0] = r[3].ud[0] << 32;
        r[4] = r[2];
        if (call.callGuest(8, 0x10fe10, 0x1f8c34)) // dpsub
            return;
    L1f8c34:
        r[4] = r[2];
        if (call.callGuest(8, 0x110648, 0x1f8c40)) // dptofp
            return;
    L1f8c40:
        f[20] = f[0];
        r[16].ud[0] = 0x6e;
    L1f8c48:
        f[0] = r[17].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        r[1].ud[0] = 0x1d90000;
        f[2] = word(call, 0x1d90460);
        f[1] = bozo::fsub(call.ctx, f[0], f[2]);
        r[2].ud[0] = 0x40800000;
        f[0] = r[2].uw[0];
        f[0] = bozo::fdiv(call.ctx, f[1], f[0]);
        f[12] = bozo::fadd(call.ctx, f[2], f[0]);
        r[1].ud[0] = 0x1d90000;
        word(call, 0x1d90460) = f[12];
        if (call.callGuest(8, 0x1110b0, 0x1f8c84)) // fptosi
            return;
    L1f8c84:
        r[17] = r[2];
        f[12] = f[20];
        f[13] = f[26];
        r[4] = r[16];
        r[5].ud[0] = 0x82;
        r[6].ud[0] = 1;
        r[7].ud[0] = sx(gpWord(call, -0x6960));
        r[8].ud[0] = 0x80;
        if (call.callGuest(8, 0x217b00, 0x1f8cac)) // DrawMenuWaku
            return;
    L1f8cac:
        r[1].ud[0] = 0x1d90000;
        f[12] = word(call, 0x1d90464);
        if (call.callGuest(8, 0x1110b0, 0x1f8cbc)) // fptosi
            return;
    L1f8cbc:
        r[4] = r[17];
        r[5] = r[2];
        r[6].ud[0] = 1;
        r[7].ud[0] = 0x40;
        if (call.callGuest(8, 0x216f40, 0x1f8cd4)) // DrawMenuObjectVibe
            return;
    L1f8cd4:
        f[26] = word(call, call.sp() + 0x18);
        f[25] = word(call, call.sp() + 0x14);
        f[24] = word(call, call.sp() + 0x10);
        f[23] = word(call, call.sp() + 0xc);
        f[22] = word(call, call.sp() + 0x8);
        f[21] = word(call, call.sp() + 0x4);
        f[20] = word(call, call.sp());
        call.close(0x110, saves);
    }
    DC_RESUMES(0x1f7e30, 0x1f7ee8, 0x1f7f20, 0x1f7f8c, 0x1f8000, 0x1f804c, 0x1f8078, 0x1f8084, 0x1f8148, 0x1f8168,
               0x1f80d0, 0x1f8200, 0x1f820c, 0x1f821c, 0x1f822c, 0x1f8238, 0x1f8254, 0x1f8260, 0x1f8270, 0x1f8280,
               0x1f828c, 0x1f81a8, 0x1f833c, 0x1f8348, 0x1f8358, 0x1f8368, 0x1f8374, 0x1f8390, 0x1f839c, 0x1f83ac,
               0x1f83bc, 0x1f83c8, 0x1f82e0, 0x1f850c, 0x1f85a0, 0x1f8604, 0x1f86b8, 0x1f86c8, 0x1f86e0, 0x1f87bc,
               0x1f87c8, 0x1f87d8, 0x1f87e8, 0x1f8810, 0x1f881c, 0x1f88b8, 0x1f89c8, 0x1f89d8, 0x1f89e8, 0x1f89f8,
               0x1f8a20, 0x1f83fc, 0x1f8aa4, 0x1f8acc, 0x1f8adc, 0x1f8af0, 0x1f8b24, 0x1f8b60, 0x1f8bd4, 0x1f8be0,
               0x1f8bf0, 0x1f8c00, 0x1f8c10, 0x1f8c20, 0x1f8c34, 0x1f8c40, 0x1f8c84, 0x1f8cac, 0x1f8cbc, 0x1f8cd4);
}
