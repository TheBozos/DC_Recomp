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
        world().menuMode = r[5].uw[0];
        world().battleMenuReadBlock = word(call, r[4].uw[0]);
        world().menuWeaponModel = word(call, r[4].uw[0] + 4);
        world().itemMenuTexBlock = word(call, r[4].uw[0] + 8);
        world().mainMenuTexBlock3 = word(call, r[4].uw[0] + 0xc);
        world().menuTexture = word(call, r[4].uw[0] + 0xc);
        r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x10));
        world().menuTexBlock = r[2].uw[0];
        if (call.callGuest(8, 0x22ba00, 0x1f5d38)) // GetMenuLangFlag
            return;
    lang:
        world().menuLanguage = r[2].uw[0];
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
        r[2].ud[0] = sx(world().menuMode);
        if (r[2].ud[0] == 0)
        {
            {
                // Two LOADTEXTURE_INFO2 on the stack (sp + 0x20, sp + 0x40) from the templates, filled from the params.
                r[2].ud[0] = kTextureInfo;
                r[4].ud[0] = sx(call.sp() + 0x20);
                lq(call.ram, r[2].uw[0], &r[3]);
                r[2].ud[0] = dword(call, r[2].uw[0] + 0x10);
                sq(call.ram, r[4].uw[0], &r[3]);
                dword(call, r[4].uw[0] + 0x10) = r[2].ud[0];
                r[5].ud[0] = sx(world().battleMenuReadBlock);
                DC_MEMBER(TextureFileEntry, slot, call.ram, call.sp() + 0x24) = r[5].uw[0];
                r[2].ud[0] = kTextureInfo2;
                r[4].ud[0] = sx(call.sp() + 0x40);
                lq(call.ram, r[2].uw[0], &r[3]);
                r[2].ud[0] = dword(call, r[2].uw[0] + 0x10);
                sq(call.ram, r[4].uw[0], &r[3]);
                dword(call, r[4].uw[0] + 0x10) = r[2].ud[0];
                DC_MEMBER(IntVector, x, call.ram, call.sp() + 0x40) = r[5].uw[0];
                DC_MEMBER(IntVector, y, call.ram, call.sp() + 0x44) = world().menuWeaponModel;
                DC_MEMBER(IntVector, z, call.ram, call.sp() + 0x48) = world().itemMenuTexBlock;
                word(call, call.sp() + 0x4c) = world().mainMenuTexBlock3;
                r[2].ud[0] = sx(world().menuTexBlock);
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
        }
    textures:
        r[4].ud[0] = sx(world().menuMode);
        if (call.callGuest(8, 0x22bbb0, 0x1f5e30)) // BtlMenuBufferSet
            return;
    buffer:
        world().menuModelBuffer = r[2].uw[0];
        r[4].ud[0] = sx(world().menuModelBuffer);
        if (call.callGuest(8, 0x22bc00, 0x1f5e40)) // MenuCalcBufAlignment
            return;
    aligned:
        world().menuModelBuffer = r[2].uw[0];
        if (call.callGuest(8, 0x13ecc0, 0x1f5e4c)) // StartReadBG
            return;
    reading:
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x29d5f0; // "dungeon/dunmenu5.pak"
        r[5].ud[0] = sx(world().menuModelBuffer);
        if (call.callGuest(8, 0x22bab0, 0x1f5e60)) // LoadFileBGMenuData
            return;
    loaded:
        r[16] = r[2];
        if (call.callGuest(8, 0x13ece0, 0x1f5e6c)) // ReadBG
            return;
    read:
        r[3].ud[0] = sx((static_cast<uint32_t>(static_cast<int32_t>(r[16].uw[0]) >> 4) + 1) << 4);
        r[2].ud[0] = sx(world().menuModelBuffer + r[3].uw[0]);
        world().menuModelBuffer = r[2].uw[0];
        r[4].ud[0] = sx(world().menuModelBuffer);
        if (call.callGuest(8, 0x22bc00, 0x1f5e90)) // MenuCalcBufAlignment
            return;
    realigned:
        world().menuModelBuffer = r[2].uw[0];
        r[2].ud[0] = 1;
        world().itemMenuModelBuilt = 1;
        world().battleMenuReadEnd = 0;
        world().menuWeaponModelRead = 0;
        r[2].ud[0] = 0x1d90000;
        r[4].ud[0] = kMes;
        if (call.callGuest(8, 0x20b580, 0x1f5eb4)) // MenuClsMes::InitMes
            return;
    mes:
        r[1].ud[0] = 0x1d90000;
        menuMes(call.ram).workArea = world().menuModelBuffer;
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x29d608; // "msg work area\n"
        if (call.callGuest(8, 0x104698, 0x1f5ed0)) // printf
            return;
    printed:
        r[2].ud[0] = sx(world().menuModelBuffer + 0x110);
        world().menuModelBuffer = r[2].uw[0];
        r[4].ud[0] = sx(world().menuModelBuffer);
        if (call.callGuest(8, 0x22bc00, 0x1f5ee8)) // MenuCalcBufAlignment
            return;
    workArea:
        world().menuModelBuffer = r[2].uw[0];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = kTextures;
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29d618; // "stayframe"
        r[6].ud[0] = ~0ull;
        if (call.callGuest(8, 0x1312d0, 0x1f5f08)) // CTextureManager::GetTexture
            return;
    stay:
        world().stayTexture = r[2].uw[0];
        w.weaponIconTexture = 0;
        w.itemIconTexture = 0;
        w.mainMenuClearedB = 0;
        w.mainMenuClearedA = 0;
        r[4].ud[0] = sx(world().saveDataPtr);
        w.menuSaveData = r[4].uw[0];
        r[3].ud[0] = sx(world().menuMode);
        r[2].ud[0] = 1;
        if (r[3].ud[0] == 1) // the town: the saved dungeon status
        {
            r[2].ud[0] = ~0ull;
            world().mapEscape = r[2].uw[0];
            if (call.callGuest(8, 0x1581e0, 0x1f5f7c)) // CSaveData::GetDngStatus
                return;
        saved:
            world().menuUserStatus = r[2].uw[0];
            r[4] = {};
            if (call.callGuest(8, 0x1f3fa0, 0x1f5f8c)) // SetEscapeDngFlag
                return;
        }
        else if (r[3].ud[0] == 0) // the dungeon: the user's
        {
            world().mapEscape = 0;
            r[2].ud[0] = sx(world().dunStatus);
            world().menuUserStatus = r[2].uw[0];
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
        r[3].ud[0] = sx(world().menuUserStatus);
        world().menuWeapon = r[3].uw[0] + 0x450c;
        world().menuItems = r[3].uw[0] + 0x4360;
        r[2].ud[0] = 6;
        r[1].ud[0] = 0x1d90000;
        world().menuCharaRing.count = 6;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(world().menuCharaRing.count));
        f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
        f[0] = bozo::fdiv(call.ctx, gpWord(call, kTwoPi), f[1]);
        world().menuSixthTurn = f[0];
        r[2].ud[0] = 0x1db0000;
        r[4].ud[0] = kItemStep;
        if (call.callGuest(8, 0x235720, 0x1f5fe8)) // CMenuItemStep::CheckItemVolume
            return;
    volume:
        world().cursorVibeCnt = 0;
        world().battleHelpAlpha = 0;
        r[4].ud[0] = sx(call.gpRelative(kHelpX));
        r[5].ud[0] = sx(call.gpRelative(kHelpY));
        r[6].ud[0] = sx(call.gpRelative(kHelpW));
        r[7].ud[0] = sx(call.gpRelative(kHelpH));
        if (call.callGuest(8, 0x22e310, 0x1f6008)) // GetMainMenuRightHelpWinLangOffset
            return;
    help:
        r[2].ud[0] = 1;
        world().battleHelpOn = 1;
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
            DC_MEMBER(IconPlace, x, call.ram, r[2].uw[0]) = r[3].uw[0];
            f[0] = bozo::ps2f::fromInt((((r[4].uw[0] << 2) + r[4].uw[0]) << 3) + 0x30);
            r[2].ud[0] = sx(kMarks + 4 + r[5].uw[0]);
            DC_MEMBER(IconPlace, y, call.ram, r[2].uw[0]) = f[0];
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
            world().battleMenuFlag = 0x19;
            r[2].ud[0] = ~0ull;
            world().menuScreenFade = r[2].uw[0];
            r[5].ud[0] = 1;
            r[2].ud[0] = sx(world().menuUserStatus);
            DC_FIELD(CDngStatusData, stockFull, call.ram, r[2].uw[0]) = 1;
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
                DC_MEMBER(IconPlace, x, call.ram, r[2].uw[0]) = r[4].uw[0];
                r[5].ud[0] = sx(r[5].uw[0] + 1);
            }
            r[2].ud[0] = 0x428c0000;
            r[1].ud[0] = 0x1d90000;
            btlMenuIconPos(call.ram).places[0].x = 0x428c0000;
            r[2].ud[0] = 0x41e00000;
            btlMenuIconPos(call.ram).places[0].y = 0x41e00000;
        }
        else
        {
            r[2].ud[0] = ~0ull;
            world().battleMenuFlag = r[2].uw[0];
            world().menuScreenFade = r[2].uw[0];
        }
        r[2].ud[0] = 1;
        r[1].ud[0] = 0x1d90000;
        world().menuCharaRing.state = 1;
        r[2].ud[0] = 0x1db0000;
        r[4].ud[0] = kLevelUp;
        if (call.callGuest(8, 0x2361f0, 0x1f6124)) // CWeaponLevelUp::Initialize
            return;
    levelUp:
        world().battleEffectCount = 0;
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
            r[4].ud[0] = sx(DC_FIELD(ReadBGRequest, data, call.ram, r[16].uw[0]));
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
        lq(call.ram, r[5].uw[0], &r[2]);
        r[5].ud[0] = sx(r[5].uw[0] + 0x10);
        r[3].ud[0] = sx(r[3].uw[0] - 1);
        sq(call.ram, r[4].uw[0], &r[2]);
        r[4].ud[0] = sx(r[4].uw[0] + 0x10);
        if (sd(r[3].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x1f59dc))
                return;
            goto copy;
        }
        r[2].ud[0] = sx(world().battleMenuReadBlock);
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
        dword(call, r[4].uw[0]) = dword(call, call.gpRelative(-0x77a8));
        r[2].ud[0] = sx(world().battleMenuReadBlock);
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
        commonMenuMes2(call.ram).fitToText = 0;
        r[2].ud[0] = 1;
        world().battleMenuReadEnd = 1;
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

    // void ExitBattleMenu(int): the main menu closed. The status' items (menuItems' count, from +0xE) past 131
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
        r[2].ud[0] = sx(world().menuItems);
        r[5].ud[0] = sx(r[2].uw[0] + 0xe);
        r[3] = {};
        goto itemsTest;
        for (;;)
        {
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
            r[6].ud[0] = sx(world().menuItems);
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(DC_FIELD(ItemPack, size, call.ram, r[6].uw[0]))));
            r[2].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1f5b20))
                return;
        }
        r[5].ud[0] = sx(r[6].uw[0] + 2);
        r[6] = {};
        goto attachmentsTest;
        for (;;)
        {
        attachment:
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int16_t>{call.ram, r[5].uw[0]}));
            r[2].ud[0] = sd(r[2].ud[0]) < 132 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[3].ud[0] = sx(world().menuItems);
                r[2].ud[0] = sx((r[6].uw[0] << 1) + r[3].uw[0]);
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(DC_ELEMENT(ItemPack, slotCounts, call.ram, r[2].uw[0] + 0x8))));
                r[4].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
            }
            else
            {
                r[2].ud[0] = sx(0xffffffff);
                *Ptr<uint16_t>{call.ram, r[5].uw[0]} = 0xffff;
                r[3].ud[0] = sx(world().menuItems);
                r[2].ud[0] = sx((r[6].uw[0] << 1) + r[3].uw[0]);
                DC_ELEMENT(ItemPack, slotCounts, call.ram, r[2].uw[0] + 0x8) = 0;
            }
            r[6].ud[0] = sx(r[6].uw[0] + 1);
            r[5].ud[0] = sx(r[5].uw[0] + 2);
        attachmentsTest:
            r[2].ud[0] = sd(r[6].ud[0]) < 3 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1f5b70))
                return;
        }
        byte(call, world().menuItems + 1) = static_cast<uint8_t>(r[4].uw[0]);
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = sx(0x292ee0);
        r[4].ud[0] = sx(call.sp() + 0x10);
        lq(call.ram, r[2].uw[0], &r[3]);
        r[2].ud[0] = dword(call, r[2].uw[0] + 0x10);
        sq(call.ram, r[4].uw[0], &r[3]);
        dword(call, r[4].uw[0] + 0x10) = r[2].ud[0];
        DC_MEMBER(IntVector, x, call.ram, call.sp() + 0x10) = world().battleMenuReadBlock;
        DC_MEMBER(IntVector, y, call.ram, call.sp() + 0x14) = world().menuWeaponModel;
        DC_MEMBER(IntVector, z, call.ram, call.sp() + 0x18) = world().itemMenuTexBlock;
        word(call, call.sp() + 0x1c) = w.mainMenuTexBlock3;
        r[2].ud[0] = sx(world().menuTexBlock);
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
        r[2].ud[0] = sx(world().menuMode);
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = 0x290000;
            r[2].ud[0] = sx(0x292f00);
            r[6].ud[0] = sx(call.sp() + 0x30);
            lq(call.ram, r[2].uw[0], &r[3]);
            r[2].ud[0] = dword(call, r[2].uw[0] + 0x10);
            sq(call.ram, r[6].uw[0], &r[3]);
            dword(call, r[6].uw[0] + 0x10) = r[2].ud[0];
            DC_MEMBER(TextureFileEntry, slot, call.ram, call.sp() + 0x34) = world().battleMenuReadBlock;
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
        }
        else
        {
            r[16].ud[0] = sx(world().battleMenuCursor);
            if (call.callGuest(8, 0x1f40a0, 0x1f6b74)) // GetMenuModeMax
                return;
            goto counted;
        }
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
            world().battleMenuCursor = world().battleMenuCursor - 1;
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
            world().battleMenuCursor = world().battleMenuCursor + 1;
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
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = 0x290000;
            r[5].ud[0] = sx(0x292f60);
            r[4].ud[0] = sx(call.sp() + 0x30);
            r[3].ud[0] = 4;
            for (;;)
            {
            lists:
                lq(call.ram, r[5].uw[0], &r[2]);
                r[5].ud[0] = sx(r[5].uw[0] + 0x10);
                r[3].ud[0] = sx(r[3].uw[0] - 1);
                sq(call.ram, r[4].uw[0], &r[2]);
                r[4].ud[0] = sx(r[4].uw[0] + 0x10);
                if (sd(r[3].ud[0]) <= 0)
                    break;
                if (call.checkpoint(32, 0x1f6c38))
                    return;
            }
            r[4].ud[0] = sx(world().menuMode);
            r[3].ud[0] = sx((r[4].uw[0] << 5) + call.sp());
            r[2].ud[0] = sx(word(call, ((world().battleMenuCursor << 2) + r[3].uw[0]) + 0x30));
            world().battleMenuCommand = r[2].uw[0];
            r[1].ud[0] = 0x1da0000;
            commonMenuMes1(call.ram).fitToText = 0;
            r[7].ud[0] = sx(world().menuUserStatus);
            r[5].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[7].uw[0]))));
            r[16].ud[0] = sx(world().menuModelBuffer);
            r[6].ud[0] = sx(world().battleMenuCommand);
            r[1].ud[0] = r[6].ud[0] < 9 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = 0x2a0000;
                r[3].ud[0] = sx(0x29d720);
                r[2].ud[0] = sx(word(call, (r[6].uw[0] << 2) + r[3].uw[0]));
                target = r[2].uw[0];
                if (call.checkpoint(8, target))
                    return;
                if (call.jump(target))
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
                call.tailCall(target); // never: the table holds only these (dispatched as bozo_call_indirect)
                return;
            chara:
                if (r[4].ud[0] == 0)
                {
                    r[1].ud[0] = sx(r[7].uw[0] + 0x10000u);
                    r[2].ud[0] = sx(DC_MEMBER(CDngStatusData, limitZone, call.ram, r[1].uw[0] - 0x74f0));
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
                dword(call, r[3].uw[0]) = dword(call, call.gpRelative(-0x77a0));
                word(call, call.sp() + 0x78) = world().battleMenuReadBlock;
                r[2].ud[0] = sx(world().menuWeaponModel);
                word(call, call.sp() + 0x7c) = r[2].uw[0];
                r[17] = {};
                r[2].ud[0] = 1;
                if (r[4].ud[0] == r[2].ud[0])
                {
                    r[4].ud[0] = sx(world().mapNo);
                    if (call.callGuest(8, 0x22bd10, 0x1f6da0)) // GetNowMapTransAtraMap
                        return;
                }
                else
                {
                    if (r[4].ud[0] == 0)
                    {
                        r[17].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, dungeon, call.ram, r[7].uw[0]))));
                        if (sd(r[17].ud[0]) < 0)
                            r[17] = {};
                        r[2].ud[0] = sd(r[17].ud[0]) < 6 ? 1 : 0;
                        if (r[2].ud[0] == 0)
                            r[17] = {};
                    }
                    goto atlaPlace;
                }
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
                r[4].ud[0] = sx(world().menuMode);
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
                r[5].ud[0] = sx(world().menuWeaponModel);
                r[6] = r[16];
                if (call.callGuest(8, 0x207ef0, 0x1f6e58)) // InitMenuMove
                    return;
            moveOpened:
                world().battleHelpOn = 0;
                goto opened;
            option:
                r[4].ud[0] = 1;
                r[5].ud[0] = sx(world().menuWeaponModel);
                r[6] = r[16];
                if (call.callGuest(8, 0x21e4d0, 0x1f6e78)) // InitMenuOption
                    return;
                goto opened;
            save:
                world().battleHelpOn = 0;
                r[4].ud[0] = 1;
                r[5].ud[0] = sx(world().menuWeaponModel);
                r[6] = r[16];
                if (call.callGuest(8, 0x21fb10, 0x1f6e98)) // InitMenuSave
                    return;
                goto opened;
            manual:
                world().battleHelpOn = 0;
                r[2].ud[0] = 0x290000;
                r[3].ud[0] = sx(0x292fa0);
                r[4].ud[0] = sx(call.sp() + 0x80);
                f[0] = word(call, r[3].uw[0] + 8);
                dword(call, r[4].uw[0]) = dword(call, r[3].uw[0]);
                word(call, r[4].uw[0] + 8) = f[0];
                DC_MEMBER(IntVector, x, call.ram, call.sp() + 0x80) = world().menuWeaponModel;
                DC_MEMBER(IntVector, y, call.ram, call.sp() + 0x84) = world().itemMenuTexBlock;
                r[2].ud[0] = sx(w.mainMenuTexBlock3);
                DC_MEMBER(IntVector, z, call.ram, call.sp() + 0x88) = r[2].uw[0];
                r[5] = r[16];
                if (call.callGuest(8, 0x20b070, 0x1f6ee4)) // BattleManualInit
                    return;
            }
        opened:
            r[2].ud[0] = sx(world().battleMenuCommand + 8);
            world().battleMenuFlag = r[2].uw[0];
            r[4].ud[0] = 1;
            world().menuScreenFade = 1;
            world().battleEffectCount = 0;
            if (call.callGuest(8, 0x22cef0, 0x1f6f04))
                return;
            goto done;
        }
        if (down(0x20, 0x1f6f20))
            return;
    cancel:
        if (r[2].ud[0] == 0)
            goto done;
        if (se(2, 0x1f6f34))
            return;
    cancelled:
        r[2].ud[0] = 0x1c;
        world().battleMenuFlag = 0x1c;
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
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 4) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[17].ud[0] = sx(world().menuScreenFade);
        if (r[17].ud[0] != 0)
        {
            r[3].ud[0] = sx(world().battleMenuFlag);
            r[2].ud[0] = sx(0xffffffff);
            if (r[3].ud[0] != r[2].ud[0])
                goto closing;
        }
        r[2].ud[0] = 0x41200000;
        f[1] = 0x41200000; // 10.0f
        f[0] = world().battleEffectCount;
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
            r[3].ud[0] = sx(world().battleMenuFlag);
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
        f[0] = bozo::fmul(call.ctx, f[1], world().battleEffectCount);
        f[12] = bozo::fsub(call.ctx, f[2], f[0]);
        if (call.callGuest(8, kFptosi, 0x1f4308))
            return;
    fadeOut:
        r[16] = r[2];
        if (sd(r[16].ud[0]) < 0)
            r[16] = {};
    alpha:
        r[4].ud[0] = sx(world().menuMode);
        if (call.callGuest(8, 0x20bec0, 0x1f4330)) // NowGetGameFlagForBtlMenu
            return;
    flagged:
        if (call.callGuest(8, 0x1f40a0, 0x1f4338)) // GetMenuModeMax
            return;
    counted:
        r[30] = r[2];
        r[4].ud[0] = sx(call.sp() + 0xb0);
        r[5].ud[0] = sx(world().menuMode);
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
        r[20].ud[0] = sx(world().battleMenuFlag);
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
        f[20] = DC_MEMBER(IconPlace, x, call.ram, r[2].uw[0]);
        f[12] = f[20];
        if (call.callGuest(8, kFptosi, 0x1f43b4))
            return;
    x:
        r[23] = r[2];
        f[21] = DC_MEMBER(IconPlace, y, call.ram, 0x1d90424 + r[21].uw[0]);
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
        if (r[18].ud[0] == r[3].ud[0])
        {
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
            f[0] = bozo::fsub(call.ctx, f[21], 0x40000000u);
            f[12] = bozo::fadd(call.ctx, f[1], f[0]);
            if (call.callGuest(8, kFptosi, 0x1f4464))
                return;
        raisedY:
            r[17].ud[0] = 0x80;
        }
        r[3].ud[0] = sx((r[18].uw[0] << 2) + call.sp());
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
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 4);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0xd0, saves);
    }
    DC_RESUMES(0x1f4250, 0x1f42b8, 0x1f4308, 0x1f4330, 0x1f4338, 0x1f434c, 0x1f4358, 0x1f43b4, 0x1f43f0, 0x1f443c,
               0x1f4464, 0x1f4498);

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
        world().battleEffectCount = 0;
        r[4].ud[0] = sx(0xffffffff);
        world().menuScreenFade = 0xffffffff;
        r[3].ud[0] = 1;
        world().battleHelpOn = 1;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes1(call.ram).mesId = 0xffffffff;
        commonMenuMes1(call.ram).anchorMode = 0xffffffff;
        r[3].ud[0] = 0x80;
        commonMenuMes1(call.ram).alpha = 0x80;
        r[5] = {};
        goto linesTest;
        for (;;)
        {
        line:
            r[4].ud[0] = sx(0xffffffff);
            r[6].ud[0] = sx(r[5].uw[0] << 2);
            DC_ELEMENT(ClsMes, textVars, call.ram, 0x1da2270 + r[6].uw[0]) = 0xffffffff;
            r[3].ud[0] = sx(0x1da2298 + r[6].uw[0]);
            DC_ELEMENT(ClsMes, numbers, call.ram, r[3].uw[0]) = 0xffffffff;
            r[5].ud[0] = sx(r[5].uw[0] + 1);
        linesTest:
            r[3].ud[0] = sd(r[5].ud[0]) < 10 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1f7244))
                return;
        }
        r[3].ud[0] = sx(world().battleMenuFlag - 16);
        w.battleMenuCommand = r[3].uw[0];
        r[4].ud[0] = sx(world().battleMenuCursor);
        r[5].ud[0] = sx(call.sp() + 0x18);
        if (call.callGuest(8, 0x1f4110, 0x1f7298)) // GetMenuIconPos
            return;
    placed:
        r[1].ud[0] = 0x1d90000;
        world().sysCur.x = bozo::ps2f::fromInt(word(call, call.sp() + 0x18) - 40);
        r[3].ud[0] = sx(word(call, call.sp() + 0x1c) + 0x14);
        f[0] = bozo::ps2f::fromInt(r[3].uw[0]);
        world().sysCur.y = f[0];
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
        r[3].ud[0] = sx(world().menuMode);
        r[2].ud[0] = 1;
        if (r[3].ud[0] == r[2].ud[0])
        {
            r[2].ud[0] = sx(world().menuUserStatus);
            DC_FIELD(CDngStatusData, chara, call.ram, r[2].uw[0]) = 0;
        }
        r[2].ud[0] = sx(world().menuUserStatus);
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[2].uw[0]))));
        r[4] = {};
        if (call.callGuest(8, 0x2025e0, 0x202c5c)) // InitItemMode
            return;
    started:
        world().battleMenuFlag = w.battleMenuCommand + 8;
        r[3].ud[0] = 1;
        world().menuScreenFade = 1;
        world().battleEffectCount = 0;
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
        r[3].ud[0] = sx(0x1d90420u + r[4].uw[0]);
        f[1] = DC_MEMBER(IconPlace, x, call.ram, r[3].uw[0]);
        f[3] = bozo::ps2f::fromInt(word(call, call.sp() + 0x38));
        f[4] = bozo::fsub(call.ctx, f[3], f[1]);
        r[2].ud[0] = 0x40800000;
        f[0] = 0x40800000; // 4.0f
        DC_MEMBER(IconPlace, x, call.ram, r[3].uw[0]) = bozo::fadd(call.ctx, f[1], bozo::fdiv(call.ctx, f[4], f[0]));
        r[2].ud[0] = sx(0x1d90424 + r[4].uw[0]);
        f[2] = DC_MEMBER(IconPlace, y, call.ram, r[2].uw[0]);
        f[1] = bozo::fsub(call.ctx, bozo::ps2f::fromInt(word(call, call.sp() + 0x3c)), f[2]);
        DC_MEMBER(IconPlace, y, call.ram, r[2].uw[0]) = bozo::fadd(call.ctx, f[2], bozo::fdiv(call.ctx, f[1], gpWord(call, -0x7d44)));
        f[0] = gpWord(call, -0x7d40);
        {
            const bool lt = bozo::ps2f::lt(f[4], f[0]);
            call.leaveCondition(lt);
            if (lt)
            {
                DC_MEMBER(IconPlace, x, call.ram, r[3].uw[0]) = f[3];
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
        r[2].ud[0] = 0x3f800000;
        f[1] = bozo::fadd(call.ctx, world().battleEffectCount, 0x3f800000u);
        world().battleEffectCount = f[1];
        r[2].ud[0] = 0x41980000;
        f[0] = 0x41980000; // 19.0f
        {
            const bool lt = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(lt);
            if (!lt)
                world().battleEffectCount = 0x41980000;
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
        world().battleMenuReadEnd = 1;
        world().battleEffectCount = 0;
        r[3].ud[0] = sx(0xffffffff);
        world().menuScreenFade = 0xffffffff;
        world().battleMenuFlag = 0;
        w.battleMenuCommand = 1;
        world().battleMenuCursor = 0;
        r[3].ud[0] = 0x42800000;
        r[1].ud[0] = 0x1d90000;
        world().sysCur.x = 0x42800000; // 64.0f
        r[3].ud[0] = 0x42580000;
        world().sysCur.y = 0x42580000; // 54.0f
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
            world().battleEffectCount = 0;
        }
        goto fade;
    back:
        if (r[2].ud[0] == 0)
            goto fade;
        r[2].ud[0] = 4;
        w.battleMenuCommand = 4;
        r[2].ud[0] = 0x14;
        world().battleMenuFlag = 0x14;
        if (call.callGuest(8, 0x1f7200, 0x207e6c)) // ForBackMenu
            return;
    backed:
        world().battleMenuFlag = 0;
        goto fade;
    keyed:
        if (r[2].ud[0] != 0)
        {
            r[3].ud[0] = 0x64;
            if (r[2].ud[0] == r[3].ud[0])
            {
                world().menuScreenFade = 0;
                world().battleEffectCount = 0;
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
            world().battleEffectCount = 0;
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
        world().battleMenuFlag = 0x16;
        if (call.callGuest(8, 0x1f7200, 0x20af4c))
            return;
    backed:
        world().battleMenuFlag = 0;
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
            world().battleEffectCount = 0;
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
        world().battleMenuFlag = 0x16;
        if (call.callGuest(8, 0x1f7200, 0x20b04c))
            return;
    backed:
        world().battleMenuFlag = 0;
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
            world().battleEffectCount = 0;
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
        world().battleMenuFlag = 0x17;
        if (call.callGuest(8, 0x1f7200, 0x20b170))
            return;
    backed:
        world().battleMenuFlag = 0;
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
            f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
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
        lq(call.ram, r[5].uw[0], &r[2]);
        r[5].ud[0] = sx(r[5].uw[0] + 0x10);
        r[3].ud[0] = sx(r[3].uw[0] - 1);
        sq(call.ram, r[4].uw[0], &r[2]);
        r[4].ud[0] = sx(r[4].uw[0] + 0x10);
        if (sd(r[3].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x1f6fc4))
                return;
            goto copy;
        }
        r[2].ud[0] = sx(0xc3600000);
        f[20] = 0xc3600000; // -224.0f
        r[2].ud[0] = sx(world().menuLanguage);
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
        }
        else
        {
            r[2].ud[0] = sx(w.battleMenuCursor);
            if (r[17].ud[0] == r[2].ud[0])
            {
                r[3].ud[0] = sx((r[17].uw[0] << 3) + call.sp());
                local(0xe8) = word(call, r[3].uw[0] + 0xa0);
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
        }
    ease:
        r[3].ud[0] = sx(r[17].uw[0] << 3);
        r[19].ud[0] = sx(0x1d90420u + r[3].uw[0]);
        f[3] = DC_MEMBER(IconPlace, x, call.ram, r[19].uw[0]);
        f[12] = bozo::fsub(call.ctx, bozo::ps2f::fromInt(local(0xe8)), f[3]);
        r[23].ud[0] = sx(call.sp() + 0xec);
        r[20].ud[0] = sx(0x1d90424u + r[3].uw[0]);
        f[21] = bozo::fsub(call.ctx, bozo::ps2f::fromInt(word(call, r[23].uw[0])), DC_MEMBER(IconPlace, y, call.ram, r[20].uw[0]));
        r[2].ud[0] = 0x40800000;
        f[2] = 0x40800000; // 4.0f
        DC_MEMBER(IconPlace, x, call.ram, r[19].uw[0]) = bozo::fadd(call.ctx, f[3], bozo::fdiv(call.ctx, f[12], f[2]));
        f[1] = DC_MEMBER(IconPlace, y, call.ram, r[20].uw[0]);
        f[0] = bozo::fadd(call.ctx, f[1], bozo::fdiv(call.ctx, f[21], f[2]));
        DC_MEMBER(IconPlace, y, call.ram, r[20].uw[0]) = f[0];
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
            DC_MEMBER(IconPlace, x, call.ram, r[19].uw[0]) = f[0];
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
            DC_MEMBER(IconPlace, y, call.ram, r[20].uw[0]) = f[0];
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
        constexpr uint32_t kRing = 0x292b50, kOn = 0x12b810, kDown = 0x12b870, kSe = 0x22cef0,
                           kReadBGSync = 0x13ee30, kBreakReadBG = 0x13eec0, kToFromSelect = 0x1f6f60,
                           kTexDelete = 0x22d130, kCleanUp = 0x133a60, kTexEnter = 0x1f58a0, kGetTexture = 0x1312d0;
        const auto local = [&](uint32_t off) -> uint32_t & { return word(call, call.sp() + off); };
        // A field of the menu's record (world().menuCharaRing), with r1 the upper half the original's access leaves.
        const auto mv = [&](auto &field) -> auto & {
            r[1].ud[0] = 0x1d90000;
            return field;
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
        const auto addOne = [&] {
            f[1] = mv(w.menuCharaRing.frame);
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
        r[4].ud[0] = sb(mv(w.menuCharaRing.state));
        r[1].ud[0] = r[4].ud[0] < 7 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto done;
        r[2].ud[0] = 0x2a0000;
        r[3].ud[0] = sx(0x29d7c0);
        r[2].ud[0] = sx(word(call, (r[4].uw[0] << 2) + r[3].uw[0]));
        target = r[2].uw[0];
        if (call.checkpoint(8, target))
            return;
        if (call.jump(target))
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
        call.tailCall(target); // never: the table holds only these (dispatched as bozo_call_indirect)
        return;
    change:
        r[2].ud[0] = sx(mv(w.menuCharaRing.wait));
        r[2].ud[0] = sx(r[2].uw[0] + 1);
        mv(w.menuCharaRing.wait) = r[2].uw[0];
        if (call.callGuest(8, kReadBGSync, 0x1f7498))
            return;
    changeSynced:
        if (r[2].ud[0] != 0)
            goto done;
        r[2].ud[0] = sx(mv(w.menuCharaRing.wait));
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
        mv(w.menuCharaRing.state) = 5;
        goto done;
    leave:
        r[2].ud[0] = sx(mv(w.menuCharaRing.wait));
        r[2].ud[0] = sx(r[2].uw[0] + 1);
        mv(w.menuCharaRing.wait) = r[2].uw[0];
        if (call.callGuest(8, kReadBGSync, 0x1f7508))
            return;
    leaveSynced:
        if (r[2].ud[0] != 0)
            goto done;
        r[2].ud[0] = sx(mv(w.menuCharaRing.wait));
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
        if (r[2].ud[0] == 0)
        {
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
            lq(call.ram, r[5].uw[0], &r[2]);
            r[5].ud[0] = sx(r[5].uw[0] + 0x10);
            r[3].ud[0] = sx(r[3].uw[0] - 1);
            sq(call.ram, r[4].uw[0], &r[2]);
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
            local(0x2c) = DC_FIELD(ReadBGRequest, data, call.ram, r[2].uw[0]);
            r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(DC_FIELD(ReadBGRequest, size, call.ram, r[2].uw[0])) >> 4) << 4);
            r[2].ud[0] = sx((DC_FIELD(ReadBGRequest, data, call.ram, r[2].uw[0]) + r[3].uw[0]) + 0x10);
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
        }
        r[4] = {};
        if (call.callGuest(8, kToFromSelect, 0x1f7720))
            return;
    turnedIn:
        r[4].ud[0] = sx(world().itemMenuModelBuilt);
        if (r[4].ud[0] != 0)
        {
            addOne();
            f[0] = bozo::fadd(call.ctx, f[1], f[0]);
            mv(w.menuCharaRing.frame) = f[0];
        }
        f[1] = mv(w.menuCharaRing.frame);
        r[3].ud[0] = 0x41a00000; // 20.0
        f[0] = r[3].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                mv(w.menuCharaRing.frame) = r[3].uw[0];
        }
        f[1] = mv(w.menuCharaRing.frame);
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
        mv(w.menuCharaRing.state) = 0;
        mv(w.menuCharaRing.frame) = 0;
        r[2].ud[0] = 3;
        world().battleMenuFlag = 3;
        goto done;
    back:
        r[4].ud[0] = 1;
        if (call.callGuest(8, kToFromSelect, 0x1f77e0))
            return;
    turnedOut:
        addOne();
        f[1] = bozo::fadd(call.ctx, f[1], f[0]);
        mv(w.menuCharaRing.frame) = f[1];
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
        if (texture(0x29d4f8, world().battleMenuReadBlock, 0x1f7880))
            return;
    backFace:
        world().charaFaceTexture = r[2].uw[0];
        if (texture(0x29d508, world().battleMenuReadBlock, 0x1f78a0))
            return;
    backStatus:
        world().btStatus2Texture = r[2].uw[0];
        world().battleMenuFlag = 0;
        goto done;
    turn:
        f[1] = mv(w.menuCharaRing.frame);
        f[1] = bozo::fadd(call.ctx, f[1], 0x3f800000u);
        mv(w.menuCharaRing.frame) = f[1];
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
        for (;;)
        {
        forward:
            r[2].ud[0] = 0x290000;
            r[2].ud[0] = sx(kRing + 1);
            r[3].ud[0] = sx(r[2].uw[0] + (((r[4].uw[0] << 1) + r[4].uw[0]) << 2));
            r[2].ud[0] = sb(DC_MEMBER(SysCharaSlot, slot, call.ram, r[3].uw[0]));
            DC_MEMBER(SysCharaSlot, slot, call.ram, r[3].uw[0]) = static_cast<uint8_t>(r[2].uw[0] + 1);
            r[2].ud[0] = sb(DC_MEMBER(SysCharaSlot, slot, call.ram, r[3].uw[0]));
            if (r[5].ud[0] == r[2].ud[0])
                DC_MEMBER(SysCharaSlot, slot, call.ram, r[3].uw[0]) = 0;
            r[4].ud[0] = sx(r[4].uw[0] + 1);
        forwardTest:
            r[5].ud[0] = sb(mv(w.menuCharaRing.count));
            r[2].ud[0] = sd(r[4].ud[0]) < sd(r[5].ud[0]) ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1f7914))
                return;
        }
        goto helps;
        for (;;)
        {
        backward:
            r[2].ud[0] = 0x290000;
            r[2].ud[0] = sx(kRing + 1);
            r[5].ud[0] = sx(r[2].uw[0] + (((r[4].uw[0] << 1) + r[4].uw[0]) << 2));
            r[2].ud[0] = sb(DC_MEMBER(SysCharaSlot, slot, call.ram, r[5].uw[0]));
            DC_MEMBER(SysCharaSlot, slot, call.ram, r[5].uw[0]) = static_cast<uint8_t>(r[2].uw[0] - 1);
            r[3].ud[0] = sb(DC_MEMBER(SysCharaSlot, slot, call.ram, r[5].uw[0]));
            r[2].ud[0] = sx(0xffffffff);
            if (r[3].ud[0] == r[2].ud[0])
            {
                r[2].ud[0] = sx(r[6].uw[0] - 1);
                DC_MEMBER(SysCharaSlot, slot, call.ram, r[5].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
            }
            r[4].ud[0] = sx(r[4].uw[0] + 1);
        backwardTest:
            r[6].ud[0] = sb(mv(w.menuCharaRing.count));
            r[2].ud[0] = sd(r[4].ud[0]) < sd(r[6].ud[0]) ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1f7974))
                return;
        }
    helps:
        // The slot on top (place 0)'s help message: 30 + its character, 39 past the party.
        r[16] = {};
        goto helpTest;
    help:
        r[3].ud[0] = sx(((r[16].uw[0] << 1) + r[16].uw[0]) << 2);
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = sx(kRing + 1);
        r[2].ud[0] = sb(DC_MEMBER(SysCharaSlot, slot, call.ram, r[2].uw[0] + r[3].uw[0]));
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = 0x290000;
            r[2].ud[0] = sx(kRing);
            r[3].ud[0] = sb(DC_MEMBER(SysCharaSlot, chara, call.ram, r[2].uw[0] + r[3].uw[0]));
            r[5].ud[0] = sx(r[3].uw[0] + 0x1e);
            r[2].ud[0] = sb(DC_MEMBER(CDngStatusData, partySize, call.ram, world().menuUserStatus + 5));
            r[2].ud[0] = sx(r[2].uw[0] - 1);
            r[1].ud[0] = sd(r[2].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
                r[5].ud[0] = 0x27;
            r[1].ud[0] = 0x1da0000;
            r[2].ud[0] = sx(commonMenuMes2(call.ram).mesId);
            if (r[2].ud[0] != r[5].ud[0])
            {
                r[2].ud[0] = 0x1da0000;
                r[4].ud[0] = sx(0x1da2350);
                if (call.callGuest(8, 0x150550, 0x1f7a48)) // ClsMes::MakeMesWin
                    return;
            }
        }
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
        mv(w.menuCharaRing.state) = 0;
        mv(w.menuCharaRing.frame) = 0;
        world().menuTurnStep = 0;
        goto done;
    wait:
        if (pad(kDown, 0x60, 0x1f7a88))
            return;
    waited:
        if (r[2].ud[0] == 0)
            goto done;
        mv(w.menuCharaRing.state) = 0;
        if (se(1, 0x1f7aa4))
            return;
        goto done;
    keys:
        r[16].ud[0] = shw(mv(w.menuCharaRing.chara));
        if (pad(kOn, 0x3000, 0x1f7ac8))
            return;
    left:
        if (r[2].ud[0] == 0)
        {
            if (pad(kOn, 0xc000, 0x1f7b50))
                return;
        }
        else
        {
            f[1] = 0x41a00000;
            f[0] = bozo::fdiv(call.ctx, world().menuSixthTurn, f[1]);
            world().menuTurnStep = f[0];
            r[2].ud[0] = 3;
            mv(w.menuCharaRing.state) = 3;
            mv(w.menuCharaRing.frame) = 0;
            r[2].ud[0] = shw(mv(w.menuCharaRing.chara));
            mv(w.menuCharaRing.chara) = static_cast<uint16_t>(r[2].uw[0] - 1);
            r[2].ud[0] = shw(mv(w.menuCharaRing.chara));
            if (sd(r[2].ud[0]) < 0)
            {
                r[2].ud[0] = 5;
                mv(w.menuCharaRing.chara) = 5;
            }
            if (se(0, 0x1f7b34))
                return;
            goto check;
        }
    right:
        if (r[2].ud[0] == 0)
        {
            if (pad(kDown, 0x20, 0x1f7be0))
                return;
            goto cancel;
        }
        f[1] = world().menuSixthTurn ^ 0x80000000u;
        f[0] = bozo::fdiv(call.ctx, f[1], 0x41a00000u);
        world().menuTurnStep = f[0];
        r[2].ud[0] = 3;
        mv(w.menuCharaRing.state) = 3;
        mv(w.menuCharaRing.frame) = 0;
        r[2].ud[0] = shw(mv(w.menuCharaRing.chara));
        mv(w.menuCharaRing.chara) = static_cast<uint16_t>(r[2].uw[0] + 1);
        r[2].ud[0] = shw(mv(w.menuCharaRing.chara));
        r[1].ud[0] = sd(r[2].ud[0]) < 6 ? 1 : 0;
        if (r[1].ud[0] == 0)
            mv(w.menuCharaRing.chara) = 0;
        if (se(0, 0x1f7bc4))
            return;
        goto check;
    cancel:
        if (r[2].ud[0] == 0)
        {
            if (pad(kDown, 0x40, 0x1f7c30))
                return;
        }
        else
        {
            r[2].ud[0] = 0x13;
            world().battleMenuFlag = 0x13;
            r[4].ud[0] = 2;
            mv(w.menuCharaRing.state) = 2;
            mv(w.menuCharaRing.frame) = 0;
            world().menuScreenFade = 0;
            world().battleEffectCount = 0;
            if (call.callGuest(8, kSe, 0x1f7c14))
                return;
            goto check;
        }
    pick:
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = sx(world().menuMode);
            if (r[2].ud[0] != 0)
            {
                if (se(2, 0x1f7dbc))
                    return;
                goto check;
            }
            r[3].ud[0] = sx(world().menuUserStatus);
            r[5].ud[0] = sx(r[3].uw[0] + 4);
            r[4].ud[0] = sb(DC_FIELD(CDngStatusData, chara, call.ram, r[3].uw[0]));
            r[2].ud[0] = 5;
            if (r[4].ud[0] == 5)
            {
                r[1].ud[0] = 0x1dc0000;
                r[6].ud[0] = shw(btActStatus(call.ram).floorAttrA);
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
            for (;;)
            {
            slot:
                // The slot on top (place 0): its character joins unless past the party, dead or marked.
                r[7].ud[0] = sx(((r[2].uw[0] << 1) + r[2].uw[0]) << 2);
                r[6].ud[0] = 0x290000;
                r[6].ud[0] = sx(kRing + 1);
                r[6].ud[0] = sb(DC_MEMBER(SysCharaSlot, slot, call.ram, r[6].uw[0] + r[7].uw[0]));
                if (r[6].ud[0] == 0)
                {
                    r[6].ud[0] = 0x290000;
                    r[6].ud[0] = sx(kRing);
                    r[8].ud[0] = sb(DC_MEMBER(SysCharaSlot, chara, call.ram, r[6].uw[0] + r[7].uw[0]));
                    r[6].ud[0] = sb(DC_MEMBER(CDngStatusData, partySize, call.ram, r[3].uw[0] + 5));
                    r[6].ud[0] = sx(r[6].uw[0] - 1);
                    r[1].ud[0] = sd(r[6].ud[0]) < sd(r[8].ud[0]) ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        if (se(2, 0x1f7d00))
                            return;
                    }
                    else
                    {
                        r[6].ud[0] = sx((r[8].uw[0] << 1) + r[3].uw[0]);
                        r[7].ud[0] = shw(DC_ELEMENT(CDngStatusData, hp, call.ram, r[6].uw[0] + 0x12));
                        r[6].ud[0] = sx(DC_ELEMENT(CDngStatusData, statusErrors, call.ram, ((r[8].uw[0] << 2) + r[3].uw[0]) + 0x42c8));
                        if (sd(r[7].ud[0]) > 0)
                        {
                            r[6].ud[0] = r[6].ud[0] & 2;
                            if (r[6].ud[0] == 0)
                                goto joins;
                        }
                        if (se(2, 0x1f7d44))
                            return;
                    }
                refused:
                    r[2].ud[0] = 1;
                    goto out;
                joins:
                    r[6].ud[0] = static_cast<uint64_t>(sd(r[4].ud[0] << 56) >> 56);
                    if (r[8].ud[0] != r[6].ud[0])
                    {
                        byte(call, r[5].uw[0]) = static_cast<uint8_t>(r[8].uw[0]);
                        if (se(1, 0x1f7d70))
                            return;
                    picked:
                        r[2].ud[0] = 4;
                        mv(w.menuCharaRing.state) = 4;
                        mv(w.menuCharaRing.wait) = 0;
                        r[2].ud[0] = 1;
                        goto out;
                    }
                }
                r[2].ud[0] = sx(r[2].uw[0] + 1);
            slotTest:
                r[6].ud[0] = sb(mv(w.menuCharaRing.count));
                r[6].ud[0] = sd(r[2].ud[0]) < sd(r[6].ud[0]) ? 1 : 0;
                if (r[6].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1f7cac))
                    return;
            }
        }
    check:
        r[3].ud[0] = shw(mv(w.menuCharaRing.chara));
        if (r[16].ud[0] == r[3].ud[0])
            goto done;
        r[2].ud[0] = sb(DC_MEMBER(CDngStatusData, partySize, call.ram, world().menuUserStatus + 5));
        r[1].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto done;
        r[2].ud[0] = sx(w.battleMenuCharaBuffer);
        if (r[2].ud[0] == 0)
            goto done;
        r[2].ud[0] = sx(world().menuMode);
        if (r[2].ud[0] != 0)
            goto done;
        if (call.callGuest(8, kBreakReadBG, 0x1f7e00))
            return;
    broken:
        r[5].ud[0] = shw(mv(w.menuCharaRing.chara));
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
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[8].uw[0], &r[2]);
        r[3].ud[0] = sx(world().menuUserStatus);
        r[2].ud[0] = sx((r[21].uw[0] << 2) + r[3].uw[0]);
        r[4].ud[0] = sx(DC_ELEMENT(CDngStatusData, defense, call.ram, r[2].uw[0] + 0x4348));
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
        local(0x1e8) = w.battleMenuAlphabetTexture;
        local(0x1ec) = w.battleMenuKataTexture;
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
        r[6].ud[0] = sx(world().menuUserStatus);
        r[2].ud[0] = sx(r[21].uw[0] + r[6].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(DC_ELEMENT(CDngStatusData, weaponSlots, call.ram, r[2].uw[0] + 0x4340))));
        r[2].ud[0] = 0xaa8;
        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[21].uw[0], r[2].uw[0]);
        r[6].ud[0] = sx((r[6].uw[0] + r[2].uw[0]) + 0x450c);
        r[2].ud[0] = sx(((r[3].uw[0] << 5) - r[3].uw[0]) << 3);
        r[22].ud[0] = sx(r[6].uw[0] + r[2].uw[0]);
        if (r[22].ud[0] != 0)
        {
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, weaponId, call.ram, r[22].uw[0]))));
            r[5].ud[0] = sx(call.sp() + 0x1f8);
            r[6].ud[0] = sx(call.sp() + 0x1fc);
            if (call.callGuest(8, 0x22dd90, 0x1f56c4)) // RetCTex
                return;
        icon:
            r[19] = r[2];
            if (r[19].ud[0] != 0)
            {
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
                local(0x1c0) = r[16].uw[0] + 2;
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
            }
        }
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
        r[1].ud[0] = 0x1d90000;
        world().menuCharaRing.state = static_cast<uint8_t>(1);
        r[1].ud[0] = 0x1d90000;
        world().menuCharaRing.frame = 0;
        w.menuCharaSelectX = 0x42ec0000;
        world().battleEffectCount = 0;
        w.menuTurnStep = 0;
        r[1].ud[0] = 0x1d90000;
        world().sysCur.x = 0x42700000u;
        r[2].ud[0] = 0x43200000;
        r[1].ud[0] = 0x1d90000;
        world().sysCur.y = r[2].uw[0];
        r[6].ud[0] = sx(world().menuUserStatus);
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[6].uw[0])));
        r[1].ud[0] = 0x1d90000;
        world().menuCharaRing.chara = static_cast<uint16_t>(r[4].uw[0]);
        r[5] = {};
        goto L1f73d8;
        for (;;)
        {
        L1f7370:
            r[3].ud[0] = sx(r[5].uw[0] - r[4].uw[0]);
            r[7].ud[0] = sx(((r[5].uw[0] << 1) + r[5].uw[0]) << 2);
            r[2].ud[0] = 0x290000;
            r[8].ud[0] = sx(0x292b51u + r[7].uw[0]);
            DC_MEMBER(SysCharaSlot, slot, call.ram, r[8].uw[0]) = static_cast<uint8_t>(r[3].uw[0]);
            r[2].ud[0] = 0x290000;
            r[2].ud[0] = sx(0x292b50u + r[7].uw[0]);
            DC_FIELD(SysCharaSlot, chara, call.ram, r[2].uw[0]) = static_cast<uint8_t>(r[5].uw[0]);
            r[2].ud[0] = 0x290000;
            r[2].ud[0] = sx(0x292b54u + r[7].uw[0]);
            DC_MEMBER(SysCharaSlot, x, call.ram, r[2].uw[0]) = 0;
            r[2].ud[0] = 0x290000;
            r[2].ud[0] = sx(0x292b58u + r[7].uw[0]);
            DC_MEMBER(SysCharaSlot, y, call.ram, r[2].uw[0]) = 0;
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_MEMBER(SysCharaSlot, slot, call.ram, r[8].uw[0])));
            if (sd(r[2].ud[0]) < 0)
            {
                r[2].ud[0] = sx(r[9].uw[0] + r[2].uw[0]);
                DC_MEMBER(SysCharaSlot, slot, call.ram, r[8].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
            }
            r[5].ud[0] = sx(r[5].uw[0] + 0x1);
        L1f73d8:
            r[1].ud[0] = 0x1d90000;
            r[9].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(world().menuCharaRing.count));
            r[2].ud[0] = sd(r[5].ud[0]) < sd(r[9].ud[0]) ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1f7370))
                return;
        }
        r[5].ud[0] = sx(r[4].uw[0] + 0x1e);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, partySize, call.ram, r[6].uw[0])));
        r[2].ud[0] = sx(r[2].uw[0] - 0x1);
        r[1].ud[0] = sd(r[2].ud[0]) < sd(r[4].ud[0]) ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[5].ud[0] = 0x27;
        }
        r[1].ud[0] = 0x1da0000;
        commonMenuMes2(call.ram).mesId = 0xffffffff;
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
        DC_MEMBER(FloatSaves, f26, call.ram, call.sp() + 0x18) = f[26];
        DC_MEMBER(FloatSaves, f25, call.ram, call.sp() + 0x14) = f[25];
        DC_MEMBER(FloatSaves, f24, call.ram, call.sp() + 0x10) = f[24];
        DC_MEMBER(FloatSaves, f23, call.ram, call.sp() + 0xc) = f[23];
        DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x8) = f[22];
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[3].ud[0] = sx(world().itemMenuModelBuilt);
        if (r[3].ud[0] != 0)
        {
            r[16].ud[0] = 0x80;
            r[17] = r[16];
            r[1].ud[0] = 0x1d90000;
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(world().menuCharaRing.state));
            r[2].ud[0] = 5;
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = 4;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    r[2].ud[0] = 2;
                    if (r[3].ud[0] != r[2].ud[0])
                    {
                        r[2].ud[0] = 1;
                        if (r[3].ud[0] != r[2].ud[0])
                        {
                            goto L1f7f58;
                        }
                        r[2].ud[0] = 0x41200000;
                        f[1] = r[2].uw[0];
                        r[1].ud[0] = 0x1d90000;
                        f[0] = world().menuCharaRing.frame;
                        f[12] = bozo::fmul(call.ctx, f[1], f[0]);
                        if (call.callGuest(8, 0x1110b0, 0x1f7ee8)) // fptosi
                            return;
                    L1f7ee8:
                        r[16] = r[2];
                        r[17] = r[16];
                        goto L1f7f58;
                    }
                    f[2] = 0x43000000;
                    r[2].ud[0] = 0x41400000;
                    f[1] = r[2].uw[0];
                    r[1].ud[0] = 0x1d90000;
                    f[0] = world().menuCharaRing.frame;
                    f[0] = bozo::fmul(call.ctx, f[1], f[0]);
                    f[12] = bozo::fsub(call.ctx, f[2], f[0]);
                    if (call.callGuest(8, 0x1110b0, 0x1f7f20)) // fptosi
                        return;
                L1f7f20:
                    r[16] = r[2];
                    r[17] = r[16];
                    goto L1f7f58;
                }
            }
            r[1].ud[0] = 0x1d90000;
            r[4].ud[0] = sx(world().menuCharaRing.wait);
            r[3].ud[0] = 0x80;
            r[16].ud[0] = sx(r[3].uw[0] - ((r[4].uw[0] << 1) + r[4].uw[0]));
            r[2].ud[0] = sx(((r[4].uw[0] << 2) + r[4].uw[0]) << 1);
            r[17].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
        L1f7f58:
            r[1].ud[0] = sd(r[17].ud[0]) < 129 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[17].ud[0] = 0x80;
            }
            if (sd(r[17].ud[0]) < 0)
            {
                r[17] = {};
            }
            if (sd(r[16].ud[0]) < 0)
            {
                r[16] = {};
            }
            r[4].ud[0] = sx(world().itemMenuTexBlock);
            if (call.callGuest(8, 0x22d0e0, 0x1f7f8c)) // MenuTextureReload
                return;
        L1f7f8c:
            r[4].ud[0] = sx(call.sp() + 0x108);
            DC_FIELD(GsAlphaReg, value, call.ram, r[4].uw[0]) = dword(call, call.gpRelative(-0x7408));
            r[3].ud[0] = DC_MEMBER(GsAlphaFields, blend, call.ram, call.sp() + 0x108);
            r[6].ud[0] = 0 & 0x3;
            r[2].ud[0] = (r[3].ud[0] & sx(0xfffffffc)) | r[6].ud[0];
            DC_MEMBER(GsAlphaFields, blend, call.ram, call.sp() + 0x108) = static_cast<uint8_t>(r[2].uw[0]);
            r[5].ud[0] = DC_MEMBER(GsAlphaFields, blend, call.ram, call.sp() + 0x108);
            r[3].ud[0] = 0 + 0x8;
            r[2].ud[0] = (r[5].ud[0] & sx(0xfffffff3)) | r[3].ud[0];
            DC_MEMBER(GsAlphaFields, blend, call.ram, call.sp() + 0x108) = static_cast<uint8_t>(r[2].uw[0]);
            r[5].ud[0] = DC_MEMBER(GsAlphaFields, blend, call.ram, call.sp() + 0x108);
            r[2].ud[0] = (r[5].ud[0] & sx(0xffffffcf)) | sx(r[6].uw[0] << 4);
            DC_MEMBER(GsAlphaFields, blend, call.ram, call.sp() + 0x108) = static_cast<uint8_t>(r[2].uw[0]);
            r[5].ud[0] = DC_MEMBER(GsAlphaFields, blend, call.ram, call.sp() + 0x108);
            r[3].ud[0] = 0 + 0x40;
            r[2].ud[0] = (r[5].ud[0] & sx(0xffffff3f)) | r[3].ud[0];
            DC_MEMBER(GsAlphaFields, blend, call.ram, call.sp() + 0x108) = static_cast<uint8_t>(r[2].uw[0]);
            if (call.callGuest(8, 0x12ef90, 0x1f8000)) // MGSetGsALPHA
                return;
        L1f8000:
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xd0) = 0;
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xd4) = 0;
            r[2].ud[0] = 0x80;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xd8) = r[2].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xdc) = r[2].uw[0];
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xc0) = 0x12a;
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xc4) = 0x32;
            r[2].ud[0] = 0x118;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xc8) = r[2].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xcc) = r[2].uw[0];
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = 0x29d7e0;
            r[6].ud[0] = sx(0xffffffff);
            if (call.callGuest(8, 0x1312d0, 0x1f804c)) // CTextureManager::GetTexture
                return;
        L1f804c:
            r[4].ud[0] = sx((r[17].uw[0] << 3) - r[17].uw[0]);
            r[3].ud[0] = sx((r[4].uw[0] + (r[4].uw[0] << 2)) << 2);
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
            r[6].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(world().menuCharaRing.state));
            r[3].ud[0] = 4;
            if (r[6].ud[0] != r[3].ud[0])
            {
                r[3].ud[0] = 5;
                if (r[6].ud[0] != r[3].ud[0])
                {
                    r[3].ud[0] = 3;
                    if (r[6].ud[0] != r[3].ud[0])
                    {
                        r[3].ud[0] = 1;
                        if (r[6].ud[0] != r[3].ud[0])
                        {
                            goto L1f83f0;
                        }
                        r[17] = {};
                        goto L1f8180;
                        for (;;)
                        {
                        L1f80d0:
                            f[2] = 0x41a00000;
                            r[1].ud[0] = 0x1d90000;
                            f[3] = world().menuCharaRing.frame;
                            f[20] = bozo::fmul(call.ctx, bozo::fdiv(call.ctx, w.menuCharaSelectX, f[2]), f[3]);
                            f[4] = w.menuSixthTurn;
                            r[18].ud[0] = sx(((r[17].uw[0] << 1) + r[17].uw[0]) << 2);
                            r[2].ud[0] = 0x290000;
                            r[2].ud[0] = sx(0x292b51u + r[18].uw[0]);
                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_MEMBER(SysCharaSlot, slot, call.ram, r[2].uw[0])));
                            f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
                            r[2].ud[0] = 0x3f800000;
                            f[0] = bozo::fsub(call.ctx, f[1], r[2].uw[0]);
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
                            r[2].ud[0] = sx(0x292b54u + r[18].uw[0]);
                            DC_MEMBER(SysCharaSlot, x, call.ram, r[2].uw[0]) = f[0];
                            f[12] = f[21];
                            if (call.callGuest(8, 0x11d8a0, 0x1f8168)) // sinf
                                return;
                        L1f8168:
                            f[0] = bozo::fmul(call.ctx, f[20], f[0]);
                            r[3].ud[0] = 0x290000;
                            r[3].ud[0] = sx(0x292b58u + r[18].uw[0]);
                            DC_MEMBER(SysCharaSlot, y, call.ram, r[3].uw[0]) = f[0];
                            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
                        L1f8180:
                            r[1].ud[0] = 0x1d90000;
                            r[3].ud[0] = sd(r[17].ud[0]) < sd(static_cast<uint64_t>(static_cast<int8_t>(world().menuCharaRing.count))) ? 1 : 0;
                            if (r[3].ud[0] == 0)
                                break;
                            if (call.checkpoint(32, 0x1f80d0))
                                return;
                        }
                        goto L1f83f0;
                    }
                    r[17] = {};
                    goto L1f82a0;
                    for (;;)
                    {
                    L1f81a8:
                        f[20] = w.menuCharaSelectX;
                        r[18].ud[0] = sx(((r[17].uw[0] << 1) + r[17].uw[0]) << 2);
                        r[2].ud[0] = 0x290000;
                        r[2].ud[0] = sx(0x292b51u + r[18].uw[0]);
                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_MEMBER(SysCharaSlot, slot, call.ram, r[2].uw[0])));
                        f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
                        f[0] = w.menuSixthTurn;
                        call.ctx->facc = bozo::fmul(call.ctx, f[0], f[1]);
                        f[1] = w.menuTurnStep;
                        r[1].ud[0] = 0x1d90000;
                        f[0] = world().menuCharaRing.frame;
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
                        r[2].ud[0] = sx(0x292b54u + r[18].uw[0]);
                        DC_MEMBER(SysCharaSlot, x, call.ram, r[2].uw[0]) = f[0];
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
                        r[3].ud[0] = sx(0x292b58u + r[18].uw[0]);
                        DC_MEMBER(SysCharaSlot, y, call.ram, r[3].uw[0]) = f[0];
                        r[17].ud[0] = sx(r[17].uw[0] + 0x1);
                    L1f82a0:
                        r[1].ud[0] = 0x1d90000;
                        r[3].ud[0] = sd(r[17].ud[0]) < sd(static_cast<uint64_t>(static_cast<int8_t>(world().menuCharaRing.count))) ? 1 : 0;
                        if (r[3].ud[0] == 0)
                            break;
                        if (call.checkpoint(32, 0x1f81a8))
                            return;
                    }
                    goto L1f83f0;
                }
            }
            f[1] = w.menuCharaSelectX;
            r[1].ud[0] = 0x1d90000;
            f[0] = world().menuCharaRing.wait;
            f[0] = bozo::fadd(call.ctx, f[1], bozo::ps2f::fromInt(f[0]));
            w.menuCharaSelectX = f[0];
            r[17] = {};
            goto L1f83dc;
            for (;;)
            {
            L1f82e0:
                f[20] = w.menuCharaSelectX;
                r[18].ud[0] = sx(((r[17].uw[0] << 1) + r[17].uw[0]) << 2);
                r[2].ud[0] = 0x290000;
                r[2].ud[0] = sx(0x292b51u + r[18].uw[0]);
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_MEMBER(SysCharaSlot, slot, call.ram, r[2].uw[0])));
                f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
                f[0] = w.menuSixthTurn;
                call.ctx->facc = bozo::fmul(call.ctx, f[0], f[1]);
                r[1].ud[0] = 0x1d90000;
                f[0] = world().menuCharaRing.wait;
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
                r[2].ud[0] = sx(0x292b54u + r[18].uw[0]);
                DC_MEMBER(SysCharaSlot, x, call.ram, r[2].uw[0]) = f[0];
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
                r[3].ud[0] = sx(0x292b58u + r[18].uw[0]);
                DC_MEMBER(SysCharaSlot, y, call.ram, r[3].uw[0]) = f[0];
                r[17].ud[0] = sx(r[17].uw[0] + 0x1);
            L1f83dc:
                r[1].ud[0] = 0x1d90000;
                r[3].ud[0] = sd(r[17].ud[0]) < sd(static_cast<uint64_t>(static_cast<int8_t>(world().menuCharaRing.count))) ? 1 : 0;
                if (r[3].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1f82e0))
                    return;
            }
        L1f83f0:
            r[20] = {};
            goto L1f8a24;
            for (;;)
            {
            L1f83fc:
                r[21].ud[0] = sx(((r[20].uw[0] << 1) + r[20].uw[0]) << 2);
                r[2].ud[0] = 0x290000;
                r[23].ud[0] = sx(0x292b54u + r[21].uw[0]);
                f[23] = bozo::fadd(call.ctx, 0x43c50000u, DC_MEMBER(SysCharaSlot, x, call.ram, r[23].uw[0]));
                f[21] = f[23];
                r[2].ud[0] = 0x290000;
                r[22].ud[0] = sx(0x292b58u + r[21].uw[0]);
                f[1] = DC_MEMBER(SysCharaSlot, y, call.ram, r[22].uw[0]);
                f[0] = 0x42f00000;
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
                r[2].ud[0] = sx(0x292b51u + r[21].uw[0]);
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_MEMBER(SysCharaSlot, slot, call.ram, r[2].uw[0])));
                if (r[3].ud[0] != r[2].ud[0])
                {
                L1f8498:
                    f[0] = 0;
                    {
                        const bool c = bozo::ps2f::lt(f[22], f[0]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L1f8518;
                    }
                    r[2].ud[0] = 0x290000;
                    r[2].ud[0] = sx(0x292b51u + r[21].uw[0]);
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_MEMBER(SysCharaSlot, slot, call.ram, r[2].uw[0])));
                    r[2].ud[0] = 1;
                    if (r[3].ud[0] != r[2].ud[0])
                        goto L1f8518;
                }
                r[1].ud[0] = 0x1d90000;
                f[1] = world().menuCharaRing.frame;
                f[0] = bozo::fmul(call.ctx, gpWord(call, -0x7d1c), f[1]);
                f[21] = bozo::fsub(call.ctx, f[23], f[0]);
                f[20] = bozo::fadd(call.ctx, f[20], f[0]);
                f[1] = bozo::fmul(call.ctx, 0x43000000u, f[1]);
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
                r[21].ud[0] = sx(0x292b51u + r[21].uw[0]);
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_MEMBER(SysCharaSlot, slot, call.ram, r[21].uw[0])));
                if (r[2].ud[0] == 0)
                {
                    r[1].ud[0] = 0x1d90000;
                    f[24] = world().menuCharaRing.frame;
                    f[1] = gpWord(call, -0x7d1c);
                    f[0] = bozo::fmul(call.ctx, f[1], bozo::fsub(call.ctx, bozo::fsub(call.ctx, f[24], 0x41a00000u), 0x3f800000u));
                    f[21] = bozo::fadd(call.ctx, f[23], f[0]);
                    f[25] = bozo::fmul(call.ctx, f[1], f[24]);
                    f[20] = bozo::fsub(call.ctx, 0x42d40000u, f[25]);
                    f[1] = bozo::fmul(call.ctx, bozo::ps2f::fromInt(r[16].uw[0]), f[24]);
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
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(world().menuCharaRing.state));
                    r[2].ud[0] = 3;
                    if (r[3].ud[0] == r[2].ud[0])
                    {
                        f[1] = 0x43000000;
                        r[2].ud[0] = 0x41200000;
                        f[0] = bozo::fmul(call.ctx, r[2].uw[0], f[24]);
                        f[12] = bozo::fsub(call.ctx, f[1], f[0]);
                        if (call.callGuest(8, 0x1110b0, 0x1f8604)) // fptosi
                            return;
                    L1f8604:
                        r[19] = r[2];
                    }
                L1f8608:
                    r[1].ud[0] = 0x1d90000;
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(world().menuCharaRing.state));
                    r[2].ud[0] = 2;
                    if (r[3].ud[0] != r[2].ud[0])
                    {
                        r[2].ud[0] = 1;
                        if (r[3].ud[0] != r[2].ud[0])
                        {
                            r[2].ud[0] = 4;
                            if (r[3].ud[0] != r[2].ud[0])
                            {
                                r[2].ud[0] = 5;
                                if (r[3].ud[0] != r[2].ud[0])
                                {
                                    goto L1f865c;
                                }
                            }
                        }
                    }
                    f[20] = bozo::fadd(call.ctx, f[20], f[25]);
                    f[21] = bozo::fsub(call.ctx, f[21], f[25]);
                    r[17] = {};
                    r[18] = r[16];
                    r[19] = r[16];
                }
            L1f865c:
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, partySize, call.ram, world().menuUserStatus)));
                r[1].ud[0] = sd(r[20].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    f[22] = bozo::fadd(call.ctx, 0x41b80000u, f[23]);
                    r[2].ud[0] = 0x42ac0000;
                    f[0] = r[2].uw[0];
                    f[23] = bozo::fadd(call.ctx, f[0], f[26]);
                    r[1].ud[0] = sd(r[17].ud[0]) < 129 ? 1 : 0;
                    if (r[1].ud[0] == 0)
                    {
                        r[17].ud[0] = 0x80;
                    }
                    if (sd(r[17].ud[0]) < 0)
                    {
                        r[17] = {};
                    }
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
                    f[22] = bozo::fsub(call.ctx, bozo::fadd(call.ctx, 0x43c50000u, DC_MEMBER(SysCharaSlot, x, call.ram, r[23].uw[0])), 0x41e80000u);
                    f[1] = bozo::fadd(call.ctx, 0x42f00000u, DC_MEMBER(SysCharaSlot, y, call.ram, r[22].uw[0]));
                    r[3].ud[0] = 0x40400000;
                    f[0] = r[3].uw[0];
                    f[23] = bozo::fsub(call.ctx, f[1], f[0]);
                    r[1].ud[0] = sd(r[19].ud[0]) < 129 ? 1 : 0;
                    if (r[1].ud[0] == 0)
                    {
                        r[19].ud[0] = 0x80;
                    }
                    if (sd(r[19].ud[0]) < 0)
                    {
                        r[19] = {};
                    }
                    r[3].ud[0] = 0xffffffffc3960000ull;
                    f[0] = r[3].uw[0];
                    {
                        const bool c = bozo::ps2f::lt(f[22], f[0]);
                        call.leaveCondition(c);
                        if (c)
                            goto L1f8a20;
                    }
                    r[3].ud[0] = 0x28a;
                    f[0] = bozo::ps2f::fromInt(r[3].uw[0]);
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
                }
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
                if (r[1].ud[0] == 0)
                {
                    r[3] = r[7];
                    r[6].ud[0] = sx(r[20].uw[0] - 0x3);
                    r[6].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[6].uw[0], r[7].uw[0]);
                }
                r[17].ud[0] = 0x80;
                r[10].ud[0] = sx(world().menuUserStatus);
                r[9].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, hp, call.ram, ((r[20].uw[0] << 1) + r[10].uw[0]) + 0x12)));
                r[8].ud[0] = sx(DC_ELEMENT(CDngStatusData, statusErrors, call.ram, ((r[20].uw[0] << 2) + r[10].uw[0]) + 0x42c8));
                if (sd(r[9].ud[0]) <= 0)
                    goto L1f8878;
                r[8].ud[0] = r[8].ud[0] & 0x2;
                if (r[8].ud[0] != 0)
                {
                L1f8878:
                    r[17].ud[0] = 0x50;
                }
                r[8].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, partySize, call.ram, r[10].uw[0])));
                r[1].ud[0] = sd(r[20].ud[0]) < sd(r[8].ud[0]) ? 1 : 0;
                if (r[1].ud[0] == 0)
                {
                    r[19].ud[0] = sx(w.menuNoCharaTexture);
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_MEMBER(SysCharaSlot, slot, call.ram, r[21].uw[0])));
                    if (r[3].ud[0] == 0)
                    {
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
                    }
                    else
                    {
                        r[6].ud[0] = 0x13;
                        r[3] = r[6];
                        r[7].ud[0] = 0x5a;
                        r[8].ud[0] = 0x3f800000;
                        f[0] = r[8].uw[0];
                        f[20] = bozo::fsub(call.ctx, f[20], f[0]);
                    }
                    r[17].ud[0] = 0x80;
                }
                r[1].ud[0] = sd(r[18].ud[0]) < 129 ? 1 : 0;
                if (r[1].ud[0] == 0)
                {
                    r[18].ud[0] = 0x80;
                }
                if (sd(r[18].ud[0]) < 0)
                {
                    r[18] = {};
                }
                r[1].ud[0] = 0x1d90000;
                r[9].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(world().menuCharaRing.state));
                r[8].ud[0] = 5;
                if (r[9].ud[0] != r[8].ud[0])
                {
                    r[8].ud[0] = 4;
                    if (r[9].ud[0] != r[8].ud[0])
                        goto L1f894c;
                }
                r[9].ud[0] = 0x80;
                r[1].ud[0] = 0x1d90000;
                r[8].ud[0] = sx(world().menuCharaRing.wait);
                r[8].ud[0] = sx(r[8].uw[0] << 1);
                r[18].ud[0] = sx(r[9].uw[0] - r[8].uw[0]);
                if (sd(r[18].ud[0]) < 0)
                {
                    r[18] = {};
                }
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
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xf0) = r[3].uw[0];
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xf4) = r[6].uw[0];
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xf8) = r[7].uw[0];
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xfc) = r[7].uw[0];
                f[12] = f[21];
                if (call.callGuest(8, 0x1110b0, 0x1f89c8)) // fptosi
                    return;
            L1f89c8:
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xe0) = r[2].uw[0];
                f[12] = f[26];
                if (call.callGuest(8, 0x1110b0, 0x1f89d8)) // fptosi
                    return;
            L1f89d8:
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xe4) = r[2].uw[0];
                f[12] = f[20];
                if (call.callGuest(8, 0x1110b0, 0x1f89e8)) // fptosi
                    return;
            L1f89e8:
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xe8) = r[2].uw[0];
                f[12] = f[20];
                if (call.callGuest(8, 0x1110b0, 0x1f89f8)) // fptosi
                    return;
            L1f89f8:
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xec) = r[2].uw[0];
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
                r[6].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(world().menuCharaRing.count));
                r[3].ud[0] = sd(r[20].ud[0]) < sd(r[6].ud[0]) ? 1 : 0;
                if (r[3].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1f83fc))
                    return;
            }
            r[1].ud[0] = 0x1da0000;
            commonMenuMes1(call.ram).anchorMode = 0xffffffff;
            r[1].ud[0] = 0x1da0000;
            commonMenuMes1(call.ram).fitToText = 0;
            r[1].ud[0] = 0x1d90000;
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(world().menuCharaRing.state));
            r[3].ud[0] = 5;
            if (r[4].ud[0] != r[3].ud[0])
            {
                r[3].ud[0] = 4;
                if (r[4].ud[0] != r[3].ud[0])
                {
                    r[3].ud[0] = 2;
                    if (r[4].ud[0] != r[3].ud[0])
                    {
                        r[3].ud[0] = 1;
                        if (r[4].ud[0] != r[3].ud[0])
                        {
                            r[2].ud[0] = 6;
                            if (r[4].ud[0] != r[2].ud[0])
                            {
                            }
                            else
                            {
                                r[4].ud[0] = 0x40;
                                if (call.callGuest(8, 0x22d280, 0x1f8aa4)) // AllFadeForMenu
                                    return;
                            L1f8aa4:
                                r[1].ud[0] = 0x1da0000;
                                commonMenuMes1(call.ram).anchorMode = 5;
                                r[1].ud[0] = 0x1da0000;
                                commonMenuMes1(call.ram).fitToText = 1;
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
                            }
                            f[12] = gpWord(call, -0x7f50);
                            if (call.callGuest(8, 0x11d6b0, 0x1f8af0)) // cosf
                                return;
                        L1f8af0:
                            f[1] = bozo::fmul(call.ctx, w.menuCharaSelectX, f[0]);
                            f[1] = bozo::fadd(call.ctx, 0x43c50000u, f[1]);
                            r[2].ud[0] = 0x43380000;
                            f[0] = r[2].uw[0];
                            f[20] = bozo::fsub(call.ctx, f[1], f[0]);
                            f[12] = gpWord(call, -0x7f50);
                            if (call.callGuest(8, 0x11d8a0, 0x1f8b24)) // sinf
                                return;
                        L1f8b24:
                            f[1] = bozo::fmul(call.ctx, w.menuCharaSelectX, f[0]);
                            f[1] = bozo::fadd(call.ctx, 0x42f00000u, f[1]);
                            r[2].ud[0] = 0x41d00000;
                            f[0] = r[2].uw[0];
                            f[26] = bozo::fsub(call.ctx, f[1], f[0]);
                            r[16].ud[0] = 0x102;
                            r[17].ud[0] = 0x3c;
                            r[7] = {};
                            goto L1f8b88;
                        L1f8b60:
                            r[3].ud[0] = sx(((r[7].uw[0] << 1) + r[7].uw[0]) << 2);
                            r[2].ud[0] = 0x290000;
                            r[2].ud[0] = sx(0x292b51u + r[3].uw[0]);
                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_MEMBER(SysCharaSlot, slot, call.ram, r[2].uw[0])));
                            if (r[2].ud[0] != 0)
                            {
                                r[7].ud[0] = sx(r[7].uw[0] + 0x1);
                            L1f8b88:
                                r[2].ud[0] = sd(r[7].ud[0]) < 6 ? 1 : 0;
                                if (r[2].ud[0] != 0)
                                {
                                    if (call.checkpoint(32, 0x1f8b60))
                                        return;
                                    goto L1f8b60;
                                }
                            }
                            r[2].ud[0] = sx(world().menuUserStatus);
                            r[6].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, partySize, call.ram, r[2].uw[0])));
                            r[3].ud[0] = sx(((r[7].uw[0] << 1) + r[7].uw[0]) << 2);
                            r[2].ud[0] = 0x290000;
                            r[2].ud[0] = sx(0x292b50u + r[3].uw[0]);
                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(SysCharaSlot, chara, call.ram, r[2].uw[0])));
                            r[1].ud[0] = sd(r[2].ud[0]) < sd(r[6].ud[0]) ? 1 : 0;
                            if (r[1].ud[0] == 0)
                            {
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
                            }
                            r[1].ud[0] = 0x1d90000;
                            f[2] = world().sysCur.x;
                            f[1] = bozo::fsub(call.ctx, bozo::ps2f::fromInt(r[17].uw[0]), f[2]);
                            r[2].ud[0] = 0x40800000;
                            f[0] = bozo::fdiv(call.ctx, f[1], r[2].uw[0]);
                            f[12] = bozo::fadd(call.ctx, f[2], f[0]);
                            r[1].ud[0] = 0x1d90000;
                            world().sysCur.x = f[12];
                            if (call.callGuest(8, 0x1110b0, 0x1f8c84)) // fptosi
                                return;
                        L1f8c84:
                            r[17] = r[2];
                            f[12] = f[20];
                            f[13] = f[26];
                            r[4] = r[16];
                            r[5].ud[0] = 0x82;
                            r[6].ud[0] = 1;
                            r[7].ud[0] = sx(world().stayTexture);
                            r[8].ud[0] = 0x80;
                            if (call.callGuest(8, 0x217b00, 0x1f8cac)) // DrawMenuWaku
                                return;
                        L1f8cac:
                            r[1].ud[0] = 0x1d90000;
                            f[12] = world().sysCur.y;
                            if (call.callGuest(8, 0x1110b0, 0x1f8cbc)) // fptosi
                                return;
                        L1f8cbc:
                            r[4] = r[17];
                            r[5] = r[2];
                            r[6].ud[0] = 1;
                            r[7].ud[0] = 0x40;
                            if (call.callGuest(8, 0x216f40, 0x1f8cd4)) // DrawMenuObjectVibe
                                return;
                        }
                    }
                }
            }
        }
    L1f8cd4:
        f[26] = DC_MEMBER(FloatSaves, f26, call.ram, call.sp() + 0x18);
        f[25] = DC_MEMBER(FloatSaves, f25, call.ram, call.sp() + 0x14);
        f[24] = DC_MEMBER(FloatSaves, f24, call.ram, call.sp() + 0x10);
        f[23] = DC_MEMBER(FloatSaves, f23, call.ram, call.sp() + 0xc);
        f[22] = DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x8);
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0x110, saves);
    }
    DC_RESUMES(0x1f7e30, 0x1f7ee8, 0x1f7f20, 0x1f7f8c, 0x1f8000, 0x1f804c, 0x1f8078, 0x1f8084, 0x1f8148, 0x1f8168,
               0x1f80d0, 0x1f8200, 0x1f820c, 0x1f821c, 0x1f822c, 0x1f8238, 0x1f8254, 0x1f8260, 0x1f8270, 0x1f8280,
               0x1f828c, 0x1f81a8, 0x1f833c, 0x1f8348, 0x1f8358, 0x1f8368, 0x1f8374, 0x1f8390, 0x1f839c, 0x1f83ac,
               0x1f83bc, 0x1f83c8, 0x1f82e0, 0x1f850c, 0x1f85a0, 0x1f8604, 0x1f86b8, 0x1f86c8, 0x1f86e0, 0x1f87bc,
               0x1f87c8, 0x1f87d8, 0x1f87e8, 0x1f8810, 0x1f881c, 0x1f88b8, 0x1f89c8, 0x1f89d8, 0x1f89e8, 0x1f89f8,
               0x1f8a20, 0x1f83fc, 0x1f8aa4, 0x1f8acc, 0x1f8adc, 0x1f8af0, 0x1f8b24, 0x1f8b60, 0x1f8bd4, 0x1f8be0,
               0x1f8bf0, 0x1f8c00, 0x1f8c10, 0x1f8c20, 0x1f8c34, 0x1f8c40, 0x1f8c84, 0x1f8cac, 0x1f8cbc, 0x1f8cd4);

    // int GetMenuModeMax(): the main menu's modes' count (by menuMode).
    DC_ROUTINE(0x1f40a0, "GetMenuModeMax__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1f40e4: goto L1f40e4;
        default: break;
        }
        call.open(0x20, saves);
        r[3].ud[0] = sx(w.menuMode);
        r[2].ud[0] = 1;
        if (r[3].ud[0] != r[2].ud[0])
        {
            if (r[3].ud[0] != 0)
            {
                goto L1f40dc;
            }
            r[16].ud[0] = 7;
        }
        else
        {
            r[16].ud[0] = 8;
        }
    L1f40dc:
        if (call.callGuest(8, 0x233560, 0x1f40e4)) // GetGameFlagForManualMenu
            return;
    L1f40e4:
        if (r[2].ud[0] == 0)
        {
            r[16].ud[0] = sx(r[16].uw[0] - 0x1);
        }
        r[2] = r[16];
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1f40a0, 0x1f40e4);

    // void BtlMenuMekeIconInfo(int *, int): the main menu's icons' info for the mode.
    DC_ROUTINE(0x1f4160, "BtlMenuMekeIconInfo__FPii", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1f417c: goto L1f417c;
        case 0x1f4188: goto L1f4188;
        case 0x1f41d8: goto L1f41d8;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = r[4];
        if (call.callGuest(8, 0x1f40a0, 0x1f417c)) // GetMenuModeMax
            return;
    L1f417c:
        r[5] = {};
        goto L1f41b8;
        for (;;)
        {
        L1f4188:
            r[3].ud[0] = 0x290000;
            r[4].ud[0] = sx(0x292b30u + (w.menuMode << 4));
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, (r[5].uw[0] << 1) + r[4].uw[0])));
            r[3].ud[0] = sx(r[17].uw[0] + (r[5].uw[0] << 2));
            word(call, r[3].uw[0]) = r[4].uw[0];
            r[5].ud[0] = sx(r[5].uw[0] + 0x1);
        L1f41b8:
            r[3].ud[0] = sd(r[5].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1f4188))
                return;
        }
        r[4].ud[0] = sx(w.menuMode);
        if (r[4].ud[0] != 0)
        {
            if (call.callGuest(8, 0x20bec0, 0x1f41d8)) // NowGetGameFlagForBtlMenu
                return;
        L1f41d8:
            r[3].ud[0] = 2;
            if (r[2].ud[0] != r[3].ud[0])
            {
                r[3].ud[0] = 1;
                if (r[2].ud[0] != r[3].ud[0])
                {
                    r[3].ud[0] = 0xa;
                    if (r[2].ud[0] != r[3].ud[0])
                    {
                        r[3].ud[0] = 0xb;
                        if (r[2].ud[0] != r[3].ud[0])
                        {
                            goto L1f422c;
                        }
                    }
                    r[16].ud[0] = 9;
                    goto L1f422c;
                }
                r[16].ud[0] = 8;
            }
            else
            {
                r[16].ud[0] = 0xc;
            }
        L1f422c:
            word(call, r[17].uw[0] + 0x10) = r[16].uw[0];
        }
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1f4160, 0x1f417c, 0x1f4188, 0x1f41d8);

    // int BattleMenuCursor(): the main menu's cursor by the keys.
    DC_ROUTINE(0x1f6720, "BattleMenuCursor__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1f6734: goto L1f6734;
        case 0x1f6744: goto L1f6744;
        case 0x1f6758: goto L1f6758;
        case 0x1f6768: goto L1f6768;
        case 0x1f679c: goto L1f679c;
        case 0x1f67c0: goto L1f67c0;
        case 0x1f67f4: goto L1f67f4;
        case 0x1f67d4: goto L1f67d4;
        case 0x1f6804: goto L1f6804;
        case 0x1f6818: goto L1f6818;
        case 0x1f6828: goto L1f6828;
        case 0x1f683c: goto L1f683c;
        case 0x1f684c: goto L1f684c;
        case 0x1f685c: goto L1f685c;
        case 0x1f67e4: goto L1f67e4;
        case 0x1f6864: goto L1f6864;
        case 0x1f67ac: goto L1f67ac;
        case 0x1f67a4: goto L1f67a4;
        case 0x1f67b4: goto L1f67b4;
        case 0x1f67c8: goto L1f67c8;
        case 0x1f67dc: goto L1f67dc;
        case 0x1f67ec: goto L1f67ec;
        case 0x1f67fc: goto L1f67fc;
        case 0x1f680c: goto L1f680c;
        case 0x1f6820: goto L1f6820;
        case 0x1f6830: goto L1f6830;
        case 0x1f6844: goto L1f6844;
        case 0x1f6854: goto L1f6854;
        case 0x1f6874: goto L1f6874;
        case 0x1f6890: goto L1f6890;
        case 0x1f689c: goto L1f689c;
        default: break;
        }
        call.open(0x20, saves);
        if (call.callGuest(8, 0x13ece0, 0x1f6734)) // ReadBG
            return;
    L1f6734:
        r[4].ud[0] = sx(world().menuUserStatus);
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x1bea50, 0x1f6744)) // CUserStatus::Step
            return;
    L1f6744:
        r[2].ud[0] = 0x1db0000;
        r[4].ud[0] = 0x1dabc10;
        r[5].ud[0] = 0x3c;
        if (call.callGuest(8, 0x2356d0, 0x1f6758)) // CMenuItemStep::LoopStep
            return;
    L1f6758:
        r[2].ud[0] = 0x1db0000;
        r[4].ud[0] = 0x1dabc10;
        if (call.callGuest(8, 0x235720, 0x1f6768)) // CMenuItemStep::CheckItemVolume
            return;
    L1f6768:
        r[16].ud[0] = 1;
        r[2].ud[0] = sx(world().battleMenuFlag);
        r[4].ud[0] = sx(r[2].uw[0] + 0x1);
        r[1].ud[0] = r[4].ud[0] < 0x1e ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[3].ud[0] = 0x29d6a0;
            r[2].ud[0] = sx(word(call, (r[4].uw[0] << 2) + r[3].uw[0]));
            {
                const uint32_t target = r[2].uw[0];
                if (call.checkpoint(8, target))
                    return;
                if (call.jump(target))
                    return;
                switch (target)
                {
                case 0x1f679c: goto L1f679c;
                case 0x1f67c0: goto L1f67c0;
                case 0x1f67f4: goto L1f67f4;
                case 0x1f67d4: goto L1f67d4;
                case 0x1f6804: goto L1f6804;
                case 0x1f6818: goto L1f6818;
                case 0x1f6828: goto L1f6828;
                case 0x1f683c: goto L1f683c;
                case 0x1f684c: goto L1f684c;
                case 0x1f685c: goto L1f685c;
                case 0x1f67e4: goto L1f67e4;
                case 0x1f6864: goto L1f6864;
                case 0x1f67ac: goto L1f67ac;
                default: break;
                }
                call.tailCall(target); // none of the cases: dispatched (bozo_call_indirect)
                return;
            }
        L1f679c:
            if (call.callGuest(8, 0x1f68c0, 0x1f67a4)) // BattleMenuAppear
                return;
        L1f67a4:
            goto L1f6864;
        L1f67ac:
            if (call.callGuest(8, 0x1f6a40, 0x1f67b4)) // BattleMenuExit
                return;
        L1f67b4:
            r[16] = r[2];
            goto L1f6864;
        L1f67c0:
            if (call.callGuest(8, 0x1f6b20, 0x1f67c8)) // BattleMenuSelect
                return;
        L1f67c8:
            r[16] = r[2];
            goto L1f6864;
        L1f67d4:
            if (call.callGuest(8, 0x1fcdf0, 0x1f67dc)) // WeaponMenuSelect
                return;
        L1f67dc:
            goto L1f6864;
        L1f67e4:
            if (call.callGuest(8, 0x202c10, 0x1f67ec)) // InitItemTrushStart
                return;
        L1f67ec:
            goto L1f6864;
        L1f67f4:
            if (call.callGuest(8, 0x202f10, 0x1f67fc)) // ItemMenuMainKey
                return;
        L1f67fc:
            goto L1f6864;
        L1f6804:
            if (call.callGuest(8, 0x1f7440, 0x1f680c)) // BattleMenuCharaKey
                return;
        L1f680c:
            r[16] = r[2];
            goto L1f6864;
        L1f6818:
            if (call.callGuest(8, 0x207df0, 0x1f6820)) // BattleMenuAtoraKey
                return;
        L1f6820:
            goto L1f6864;
        L1f6828:
            if (call.callGuest(8, 0x208490, 0x1f6830)) // MenuMoveKey
                return;
        L1f6830:
            r[16] = r[2];
            goto L1f6864;
        L1f683c:
            if (call.callGuest(8, 0x20ae60, 0x1f6844)) // BattleMenuOptionKey
                return;
        L1f6844:
            goto L1f6864;
        L1f684c:
            if (call.callGuest(8, 0x20af70, 0x1f6854)) // BattleMenuSaveKey
                return;
        L1f6854:
            goto L1f6864;
        L1f685c:
            if (call.callGuest(8, 0x20b090, 0x1f6864)) // BattleManualKey
                return;
        }
    L1f6864:
        r[2].ud[0] = 0x1db0000;
        r[4].ud[0] = 0x1daa8e0;
        if (call.callGuest(8, 0x236ef0, 0x1f6874)) // CWeaponLevelUp::StepSnd
            return;
    L1f6874:
        r[2].ud[0] = sx(w.menuMode);
        if (r[2].ud[0] != 0)
        {
        }
        else
        {
            if (call.callGuest(8, 0x1f3f40, 0x1f6890)) // EscapeDungeonMode
                return;
        L1f6890:
            r[4] = r[2];
            if (call.callGuest(8, 0x1f3fa0, 0x1f689c)) // SetEscapeDngFlag
                return;
        }
    L1f689c:
        r[2] = r[16];
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1f6720, 0x1f6734, 0x1f6744, 0x1f6758, 0x1f6768, 0x1f679c, 0x1f67c0, 0x1f67f4, 0x1f67d4, 0x1f6804,
               0x1f6818, 0x1f6828, 0x1f683c, 0x1f684c, 0x1f685c, 0x1f67e4, 0x1f6864, 0x1f67ac, 0x1f67a4, 0x1f67b4,
               0x1f67c8, 0x1f67dc, 0x1f67ec, 0x1f67fc, 0x1f680c, 0x1f6820, 0x1f6830, 0x1f6844, 0x1f6854, 0x1f6874,
               0x1f6890, 0x1f689c);

    // void BtMenuLoad2(int): the menu's second load step (its weapon model).
    DC_ROUTINE(0x20ea00, "BtMenuLoad2__Fi", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x20ea1c: goto L20ea1c;
        case 0x20ea2c: goto L20ea2c;
        case 0x20ea74: goto L20ea74;
        case 0x20ea8c: goto L20ea8c;
        case 0x20ea98: goto L20ea98;
        case 0x20eaa0: goto L20eaa0;
        case 0x20eaa8: goto L20eaa8;
        default: break;
        }
        call.open(0x40, saves);
        if (r[4].ud[0] != 0)
        {
            r[4] = {};
            if (call.callGuest(8, 0x13ec60, 0x20ea1c)) // GetReadBGFile
                return;
        L20ea1c:
            r[3].ud[0] = 0x290000;
            r[6].ud[0] = 0x293bf0;
            r[5].ud[0] = sx(call.sp() + 0x10);
            r[4].ud[0] = 2;
            for (;;)
            {
            L20ea2c:
                lq(call.ram, r[6].uw[0], &r[3]);
                r[6].ud[0] = sx(r[6].uw[0] + 0x10);
                r[4].ud[0] = sx(r[4].uw[0] - 0x1);
                sq(call.ram, r[5].uw[0], &r[3]);
                r[5].ud[0] = sx(r[5].uw[0] + 0x10);
                if (sd(r[4].ud[0]) <= 0)
                    break;
                if (call.checkpoint(32, 0x20ea2c))
                    return;
            }
            f[3] = word(call, r[6].uw[0]);
            word(call, r[5].uw[0]) = f[3];
            r[5].ud[0] = sx(w.menuTexBlock);
            DC_MEMBER(TextureFileEntry, slot, call.ram, call.sp() + 0x14) = r[5].uw[0];
            DC_MEMBER(TextureFileEntry, name, call.ram, call.sp() + 0x1c) = DC_FIELD(ReadBGRequest, data, call.ram, r[2].uw[0]);
            DC_MEMBER(TextureFileEntry, slot, call.ram, call.sp() + 0x20) = r[5].uw[0];
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            if (call.callGuest(8, 0x133700, 0x20ea74)) // CTextureManager::DeleteTextureBlock
                return;
        L20ea74:
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[5].ud[0] = sx(0xffffffff);
            r[6].ud[0] = sx(call.sp() + 0x10);
            if (call.callGuest(8, 0x1340c0, 0x20ea8c)) // CTextureManager::LoadTextureBlockEX
                return;
        L20ea8c:
            r[4].ud[0] = sx(w.menuTexBlock);
            if (call.callGuest(8, 0x22d0e0, 0x20ea98)) // MenuTextureReload
                return;
        L20ea98:
            if (call.callGuest(8, 0x22a6b0, 0x20eaa0)) // DngActiveWeaponTextureCopy
                return;
        }
    L20eaa0:
        if (call.callGuest(8, 0x15b530, 0x20eaa8)) // SndVoiceSyncBG
            return;
    L20eaa8:
        r[3].ud[0] = 1;
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).charaOn = r[3].uw[0];
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).motion = 0;
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).attackRunning = 0;
        call.close(0x40, saves);
    }
    DC_RESUMES(0x20ea00, 0x20ea1c, 0x20ea2c, 0x20ea74, 0x20ea8c, 0x20ea98, 0x20eaa0, 0x20eaa8);

    // void MenuClsMes::SetBuffInfo(short *): a menu message's buffer set.
    DC_ROUTINE(0x20b5d0, "SetBuffInfo__10MenuClsMesFPs", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x20b640: goto L20b640;
        case 0x20b670: goto L20b670;
        case 0x20b69c: goto L20b69c;
        case 0x20b6f0: goto L20b6f0;
        case 0x20b730: goto L20b730;
        case 0x20b740: goto L20b740;
        case 0x20b768: goto L20b768;
        case 0x20b7a0: goto L20b7a0;
        case 0x20b7d0: goto L20b7d0;
        default: break;
        }
        call.open(0x40, saves);
        r[18] = r[4];
        r[17] = r[5];
        r[16].ud[0] = sx(DC_FIELD(MenuClsMes, clsMes, call.ram, r[4].uw[0]));
        DC_FIELD(ClsMes, cols, call.ram, r[16].uw[0]) = 0x46;
        DC_FIELD(ClsMes, rows, call.ram, r[16].uw[0]) = 0xa;
        DC_FIELD(ClsMes, lineCount, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(ClsMes, textWidthPx, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(ClsMes, textHeightPx, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(ClsMes, fade, call.ram, r[16].uw[0]) = 0;
        r[2].ud[0] = 1;
        DC_FIELD(ClsMes, fadeIn, call.ram, r[16].uw[0]) = r[2].uw[0];
        f[0] = DC_FIELD(ClsMes, textSpeedNormal, call.ram, r[16].uw[0]);
        DC_FIELD(ClsMes, textSpeed, call.ram, r[16].uw[0]) = f[0];
        DC_FIELD(ClsMes, pageEnd, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(ClsMes, shownChars, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(ClsMes, entriesDone, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(ClsMes, pageStart, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(ClsMes, pageLast, call.ram, r[16].uw[0]) = 0;
        r[4] = r[16];
        if (call.callGuest(8, 0x14f590, 0x20b640)) // ClsMes::InitMesWinTbl
            return;
    L20b640:
        DC_FIELD(ClsMes, clutDefault, call.ram, r[16].uw[0]) = DC_FIELD(ClsMes, clutNow, call.ram, r[16].uw[0]);
        DC_FIELD(ClsMes, waitFrames, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(ClsMes, pageFrames, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(ClsMes, pageAutoFrames, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(ClsMes, mesId, call.ram, r[16].uw[0]) = 0xffffffff;
        r[2].ud[0] = 0x80;
        DC_FIELD(ClsMes, alpha, call.ram, r[16].uw[0]) = r[2].uw[0];
        r[4] = {};
        goto L20b684;
        for (;;)
        {
        L20b670:
            r[3].ud[0] = sx(0xffffffff);
            r[2].ud[0] = sx((r[4].uw[0] << 2) + r[16].uw[0]);
            DC_ELEMENT(ClsMes, textVars, call.ram, r[2].uw[0] + 0x16e0) = r[3].uw[0];
            r[4].ud[0] = sx(r[4].uw[0] + 0x1);
        L20b684:
            r[2].ud[0] = sd(r[4].ud[0]) < 10 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x20b670))
                return;
        }
        r[3] = {};
        goto L20b6ac;
        for (;;)
        {
        L20b69c:
            r[2].ud[0] = sx((r[3].uw[0] << 2) + r[16].uw[0]);
            DC_ELEMENT(ClsMes, numbers, call.ram, r[2].uw[0] + 0x1708) = 0;
            r[3].ud[0] = sx(r[3].uw[0] + 0x1);
        L20b6ac:
            r[2].ud[0] = sd(r[3].ud[0]) < 8 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x20b69c))
                return;
        }
        DC_FIELD(ClsMes, number, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(ClsMes, numberSigned, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(ClsMes, numberZero, call.ram, r[16].uw[0]) = 1;
        DC_FIELD(ClsMes, numberNarrow, call.ram, r[16].uw[0]) = 0;
        r[2].ud[0] = sx(0xffffffff);
        DC_FIELD(ClsMes, extraW, call.ram, r[16].uw[0]) = r[2].uw[0];
        DC_FIELD(ClsMes, extraH, call.ram, r[16].uw[0]) = r[2].uw[0];
        DC_FIELD(ClsMes, cursorLine, call.ram, r[16].uw[0]) = r[2].uw[0];
        DC_FIELD(ClsMes, cursorY, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(ClsMes, cursorOnly, call.ram, r[16].uw[0]) = 0;
        r[4] = {};
        goto L20b708;
        for (;;)
        {
        L20b6f0:
            r[3].ud[0] = sx(0xffffffff);
            r[2].ud[0] = sx((r[4].uw[0] << 3) + r[16].uw[0]);
            DC_MEMBER(MesLinePos, x, call.ram, r[2].uw[0] + 0x1750) = r[3].uw[0];
            DC_MEMBER(MesLinePos, y, call.ram, r[2].uw[0] + 0x1754) = r[3].uw[0];
            r[4].ud[0] = sx(r[4].uw[0] + 0x1);
        L20b708:
            r[2].ud[0] = sd(r[4].ud[0]) < 10 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x20b6f0))
                return;
        }
        r[3].ud[0] = sx(DC_FIELD(MenuClsMes, glyphBuf, call.ram, r[18].uw[0]));
        r[2].ud[0] = sx(DC_FIELD(MenuClsMes, clsMes, call.ram, r[18].uw[0]));
        DC_FIELD(ClsMes, glyphBuf, call.ram, r[2].uw[0]) = r[3].uw[0];
        r[4].ud[0] = sx(DC_FIELD(MenuClsMes, clsMes, call.ram, r[18].uw[0]));
        r[5].ud[0] = sx(world().systemMesEntry);
        if (call.callGuest(8, 0x14da30, 0x20b730)) // ClsMes::SetBuff_system
            return;
    L20b730:
        r[4].ud[0] = sx(DC_FIELD(MenuClsMes, clsMes, call.ram, r[18].uw[0]));
        r[5] = r[17];
        if (call.callGuest(8, 0x14da00, 0x20b740)) // ClsMes::SetBuff
            return;
    L20b740:
        DC_FIELD(ClsMes, fontTexture, call.ram, DC_FIELD(MenuClsMes, clsMes, call.ram, r[18].uw[0])) = 0x1a;
        r[3].ud[0] = sx(DC_FIELD(MenuClsMes, clsMes, call.ram, r[18].uw[0]));
        r[2].ud[0] = sx(0xffffffff);
        DC_FIELD(ClsMes, anchorMode, call.ram, r[3].uw[0]) = r[2].uw[0];
        r[4].ud[0] = sx(DC_FIELD(MenuClsMes, clsMes, call.ram, r[18].uw[0]));
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x14da60, 0x20b768)) // ClsMes::Preset
            return;
    L20b768:
        r[3].ud[0] = 2;
        DC_FIELD(ClsMes, glyphWidthMode, call.ram, DC_FIELD(MenuClsMes, clsMes, call.ram, r[18].uw[0])) = r[3].uw[0];
        DC_FIELD(ClsMes, frameStyle, call.ram, DC_FIELD(MenuClsMes, clsMes, call.ram, r[18].uw[0])) = r[3].uw[0];
        r[3].ud[0] = 9;
        DC_FIELD(ClsMes, maxRows, call.ram, DC_FIELD(MenuClsMes, clsMes, call.ram, r[18].uw[0])) = r[3].uw[0];
        r[2].ud[0] = sx(DC_FIELD(MenuClsMes, clsMes, call.ram, r[18].uw[0]));
        DC_FIELD(ClsMes, fitToText, call.ram, r[2].uw[0]) = 0;
        r[4].ud[0] = sx(w.menuLanguage);
        r[5].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x22c090, 0x20b7a0)) // GetMenuCommonFontW
            return;
    L20b7a0:
        DC_FIELD(ClsMes, cellW, call.ram, DC_FIELD(MenuClsMes, clsMes, call.ram, r[18].uw[0])) = r[2].uw[0];
        DC_FIELD(ClsMes, numberZero, call.ram, DC_FIELD(MenuClsMes, clsMes, call.ram, r[18].uw[0])) = 0;
        r[3].ud[0] = 0x100;
        DC_FIELD(ClsMes, word2C, call.ram, DC_FIELD(MenuClsMes, clsMes, call.ram, r[18].uw[0])) = r[3].uw[0];
        r[2].ud[0] = sx(DC_FIELD(MenuClsMes, clsMes, call.ram, r[18].uw[0]));
        DC_FIELD(ClsMes, word30, call.ram, r[2].uw[0]) = r[3].uw[0];
        r[4] = r[18];
        if (call.callGuest(8, 0x20b5a0, 0x20b7d0)) // MenuClsMes::InitData
            return;
    L20b7d0:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x20b5d0, 0x20b640, 0x20b670, 0x20b69c, 0x20b6f0, 0x20b730, 0x20b740, 0x20b768, 0x20b7a0, 0x20b7d0);

    // int EscapeDungeonMode(): whether the dungeon can be escaped from.
    DC_ROUTINE(0x1f3f40, "EscapeDungeonMode__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1f3f60: goto L1f3f60;
        case 0x1f3f78: goto L1f3f78;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = {};
        r[4].ud[0] = sx(w.menuUserStatus);
        r[5].ud[0] = 0xaf;
        if (call.callGuest(8, 0x1bd940, 0x1f3f60)) // CDngStatusData::SearchItemIndexNo
            return;
    L1f3f60:
        if (sd(r[2].ud[0]) >= 0)
        {
            r[16].ud[0] = 1;
        }
        r[4].ud[0] = sx(world().nowMonstorUnit);
        if (call.callGuest(8, 0x1d7a40, 0x1f3f78)) // CMonstorUnit::GetMonstorNum
            return;
    L1f3f78:
        if (sd(r[2].ud[0]) <= 0)
        {
            r[16].ud[0] = 2;
        }
        r[2] = r[16];
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1f3f40, 0x1f3f60, 0x1f3f78);

    // int GetLimmitMsg(): the limit's message number.
    DC_ROUTINE(0x1f44f0, "GetLimmitMsg__Fv", leaf, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        switch (call.from)
        {
        case 0x1f452c: goto L1f452c;
        case 0x1f4550: goto L1f4550;
        case 0x1f4554: goto L1f4554;
        case 0x1f4538: goto L1f4538;
        case 0x1f4544: goto L1f4544;
        default: break;
        }
        r[1].ud[0] = sx(w.menuUserStatus + 0x10000u);
        r[3].ud[0] = sx(DC_MEMBER(CDngStatusData, limitZone, call.ram, r[1].uw[0] - 0x74f0));
        r[5].ud[0] = sx(r[3].uw[0] + 0x1);
        r[1].ud[0] = r[5].ud[0] < 0xd ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[3].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x29d4a0;
            r[3].ud[0] = sx(word(call, (r[5].uw[0] << 2) + r[4].uw[0]));
            {
                const uint32_t target = r[3].uw[0];
                if (call.checkpoint(8, target))
                    return;
                if (call.jump(target))
                    return;
                switch (target)
                {
                case 0x1f452c: goto L1f452c;
                case 0x1f4550: goto L1f4550;
                case 0x1f4554: goto L1f4554;
                case 0x1f4538: goto L1f4538;
                case 0x1f4544: goto L1f4544;
                default: break;
                }
                call.tailCall(target); // none of the cases: dispatched (bozo_call_indirect)
                return;
            }
        L1f452c:
            r[2].ud[0] = sx(0xffffffff);
            goto L1f4554;
        L1f4538:
            r[2].ud[0] = 0x19e;
            goto L1f4554;
        L1f4544:
            r[2].ud[0] = 0x19f;
            goto L1f4554;
        L1f4550:
            r[2].ud[0] = 0x1a0;
        }
    L1f4554:
        return;
    }
    DC_RESUMES(0x1f44f0, 0x1f452c, 0x1f4550, 0x1f4554, 0x1f4538, 0x1f4544);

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
    DC_ROUTINE(0x20bec0, "NowGetGameFlagForBtlMenu__Fi", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x20bf38: goto L20bf38;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        r[2].ud[0] = 1;
        if (r[16].ud[0] != r[2].ud[0])
        {
            r[2].ud[0] = 5;
            if (r[16].ud[0] != r[2].ud[0])
            {
                if (r[16].ud[0] == 0)
                    goto L20bf60;
                goto L20bf60;
            }
        }
        r[3].ud[0] = sx(world().edInterior);
        r[2].ud[0] = 1;
        if (r[3].ud[0] == r[2].ud[0])
        {
            r[16].ud[0] = 2;
        }
        else
        {
            r[2].ud[0] = sx(DC_FIELD(CDngStatusData, gotItemEE, call.ram, w.menuUserStatus));
            if (r[2].ud[0] == 0)
            {
                r[4].ud[0] = sx(world().saveDataPtr);
                r[5] = {};
                r[6] = {};
                if (call.callGuest(8, 0x158870, 0x20bf38)) // CSaveData::QuestDungeon
                    return;
            L20bf38:
                if (r[2].ud[0] == 0)
                {
                    r[16].ud[0] = 0xb;
                    goto L20bf60;
                }
                r[2].ud[0] = sx(DC_FIELD(CDngStatusData, gotItemEE, call.ram, w.menuUserStatus));
                if (r[2].ud[0] == 0)
                {
                    r[16].ud[0] = 0xa;
                }
            }
        }
    L20bf60:
        r[2] = r[16];
        call.close(0x20, saves);
    }
    DC_RESUMES(0x20bec0, 0x20bf38);

    // int GetNowActiveCharaStatus(int): the active character's status (menuUserStatus' + 0x42C8).
    DC_ROUTINE(0x20dec0, "GetNowActiveCharaStatus__Fi", leaf, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        r[3].ud[0] = sx(w.menuUserStatus);
        if (r[3].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[2].ud[0] = sx(DC_ELEMENT(CDngStatusData, statusErrors, call.ram, ((r[4].uw[0] << 2) + r[3].uw[0]) + 0x42c8));
        }
        return;
    }

    // void SetNowCharaMotionNo(int): the menu character's motion set.
    DC_ROUTINE(0x20def0, "SetNowCharaMotionNo__Fi", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x20df0c: goto L20df0c;
        case 0x20dfe4: goto L20dfe4;
        case 0x20dff4: goto L20dff4;
        default: break;
        }
        call.open(0x40, saves);
        r[17] = r[4];
        if (call.callGuest(8, 0x20dec0, 0x20df0c)) // GetNowActiveCharaStatus
            return;
    L20df0c:
        r[16] = r[2];
        r[3].ud[0] = sx((r[17].uw[0] << 1) + w.menuUserStatus);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, hpMax, call.ram, r[3].uw[0] + 0x6)));
        f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, hp, call.ram, r[3].uw[0] + 0x12)));
        f[2] = bozo::ps2f::fromInt(r[2].uw[0]);
        r[1].ud[0] = 0x1d90000;
        r[5].ud[0] = sx(menuCharaFrame(call.ram).motionNo);
        r[2].ud[0] = 0x290000;
        r[4].ud[0] = 0x293a98;
        r[3].ud[0] = sx(call.sp() + 0x30);
        r[2].ud[0] = dword(call, r[4].uw[0]);
        f[0] = motionStepSpeeds(call.ram).speed2;
        dword(call, r[3].uw[0]) = r[2].ud[0];
        word(call, r[3].uw[0] + 0x8) = f[0];
        r[3] = r[5];
        f[0] = bozo::fmul(call.ctx, gpWord(call, -0x7d70), f[1]);
        {
            const bool c = bozo::ps2f::lt(f[2], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L20df80;
        }
        r[3] = {};
    L20df80:
        r[2].ud[0] = r[16].ud[0] & 0x10;
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = r[16].ud[0] & 0x2;
            if (r[2].ud[0] == 0)
            {
                {
                    const bool c = bozo::ps2f::lt(f[2], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L20dfac;
                }
            }
        }
        r[3].ud[0] = 1;
    L20dfac:
        if (r[3].ud[0] != r[5].ud[0])
        {
            r[1].ud[0] = 0x1d90000;
            menuCharaFrame(call.ram).motionNo = r[3].uw[0];
            r[1].ud[0] = 0x1d90000;
            menuCharaFrame(call.ram).motionFlags = 0;
            r[2].ud[0] = 0xffffffffbf800000ull;
            r[1].ud[0] = 0x1d90000;
            menuCharaFrame(call.ram).motionOverride = r[2].uw[0];
            r[5] = r[3];
        }
        r[2].ud[0] = 0x1d90000;
        r[4].ud[0] = 0x1d90480;
        if (call.callGuest(8, 0x138470, 0x20dfe4)) // CCharacter::GetMotionInfo
            return;
    L20dfe4:
        r[5] = r[2];
        r[4] = r[16];
        if (call.callGuest(8, 0x20de80, 0x20dff4)) // GetNowMotionStepCnt
            return;
    L20dff4:
        r[3].ud[0] = sx((r[2].uw[0] << 2) + call.sp());
        f[0] = word(call, r[3].uw[0] + 0x30);
        word(call, r[5].uw[0] + 0x8) = f[0];
        call.close(0x40, saves);
    }
    DC_RESUMES(0x20def0, 0x20df0c, 0x20dfe4, 0x20dff4);

    // void DrawBtlMenuLRCursor(int, int, int, int): the menu's L / R cursor drawn.
    DC_ROUTINE(0x1f9f10, "DrawBtlMenuLRCursor__Fiiii", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {21, 0x50}, {20, 0x40}, {19, 0x30},
                                                                    {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1f9f64: goto L1f9f64;
        case 0x1f9f78: goto L1f9f78;
        case 0x1f9f88: goto L1f9f88;
        case 0x1f9f9c: goto L1f9f9c;
        case 0x1f9fa8: goto L1f9fa8;
        case 0x1f9fb4: goto L1f9fb4;
        case 0x1f9fdc: goto L1f9fdc;
        case 0x1fa038: goto L1fa038;
        case 0x1fa07c: goto L1fa07c;
        default: break;
        }
        call.open(0xa0, saves);
        r[16] = r[4];
        r[17] = r[5];
        r[21] = r[6];
        r[20] = r[7];
        r[3].ud[0] = sx(world().cursorVibeCnt);
        r[2].ud[0] = 0x4f;
        bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
        r[4].ud[0] = call.ctx->hi;
        r[18].ud[0] = dword(call, call.gpRelative(-0x7fd0));
        if (call.callGuest(8, 0x1103f0, 0x1f9f64)) // litodp
            return;
    L1f9f64:
        r[3].ud[0] = 0x40440000;
        r[5].ud[0] = r[3].ud[0] << 32;
        r[4] = r[2];
        if (call.callGuest(8, 0x10fe10, 0x1f9f78)) // dpsub
            return;
    L1f9f78:
        r[4] = r[18];
        r[5] = r[2];
        if (call.callGuest(8, 0x10fe78, 0x1f9f88)) // dpmul
            return;
    L1f9f88:
        r[3].ud[0] = 0x40440000;
        r[5].ud[0] = r[3].ud[0] << 32;
        r[4] = r[2];
        if (call.callGuest(8, 0x110120, 0x1f9f9c)) // dpdiv
            return;
    L1f9f9c:
        r[4] = r[2];
        if (call.callGuest(8, 0x110648, 0x1f9fa8)) // dptofp
            return;
    L1f9fa8:
        f[12] = f[0];
        if (call.callGuest(8, 0x11d8a0, 0x1f9fb4)) // sinf
            return;
    L1f9fb4:
        r[2].ud[0] = 0x40800000;
        f[1] = bozo::fmul(call.ctx, r[2].uw[0], f[0]);
        f[0] = bozo::ps2f::fromInt(r[17].uw[0]);
        f[12] = bozo::fadd(call.ctx, f[0], f[1]);
        if (call.callGuest(8, 0x1110b0, 0x1f9fdc)) // fptosi
            return;
    L1f9fdc:
        r[17] = r[2];
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x70) = 0x62;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x74) = 0x14;
        r[19].ud[0] = sx(call.sp() + 0x78);
        DC_MEMBER(IntRect, w, call.ram, r[19].uw[0]) = 0x1a;
        r[18].ud[0] = sx(call.sp() + 0x7c);
        DC_MEMBER(IntRect, h, call.ram, r[18].uw[0]) = 0x18;
        r[3].ud[0] = sx(DC_MEMBER(IntRect, h, call.ram, r[18].uw[0]));
        r[2].ud[0] = sx(DC_MEMBER(IntRect, w, call.ram, r[19].uw[0]));
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x80) = r[16].uw[0];
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x84) = r[17].uw[0];
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x88) = r[2].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x8c) = r[3].uw[0];
        r[4].ud[0] = sx(w.perBrdTexture);
        r[5].ud[0] = sx(call.sp() + 0x80);
        r[6].ud[0] = sx(call.sp() + 0x70);
        r[7] = r[20];
        if (call.callGuest(8, 0x22cf20, 0x1fa038)) // DrawMenu2DSprite
            return;
    L1fa038:
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x70) = DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x70) + DC_MEMBER(IntRect, w, call.ram, r[19].uw[0]);
        r[4].ud[0] = sx(DC_MEMBER(IntRect, h, call.ram, r[18].uw[0]));
        r[3].ud[0] = sx(DC_MEMBER(IntRect, w, call.ram, r[19].uw[0]));
        r[2].ud[0] = sx(r[16].uw[0] + r[21].uw[0]);
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x90) = r[2].uw[0];
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x94) = r[17].uw[0];
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x98) = r[3].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x9c) = r[4].uw[0];
        r[4].ud[0] = sx(w.perBrdTexture);
        r[5].ud[0] = sx(call.sp() + 0x90);
        r[6].ud[0] = sx(call.sp() + 0x70);
        r[7] = r[20];
        if (call.callGuest(8, 0x22cf20, 0x1fa07c)) // DrawMenu2DSprite
            return;
    L1fa07c:
        call.close(0xa0, saves);
    }
    DC_RESUMES(0x1f9f10, 0x1f9f64, 0x1f9f78, 0x1f9f88, 0x1f9f9c, 0x1f9fa8, 0x1f9fb4, 0x1f9fdc, 0x1fa038, 0x1fa07c);

    // void MenuClsMes::Draw1(int, int, int): a menu message drawn.
    DC_ROUTINE(0x20b9e0, "Draw1__10MenuClsMesFiii", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
                                                                    {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x20bae8: goto L20bae8;
        case 0x20bb30: goto L20bb30;
        case 0x20bbdc: goto L20bbdc;
        case 0x20bc30: goto L20bc30;
        case 0x20bd00: goto L20bd00;
        case 0x20bd3c: goto L20bd3c;
        case 0x20bd80: goto L20bd80;
        case 0x20bdb8: goto L20bdb8;
        case 0x20bbec: goto L20bbec;
        case 0x20bde0: goto L20bde0;
        case 0x20be1c: goto L20be1c;
        case 0x20be04: goto L20be04;
        case 0x20be88: goto L20be88;
        default: break;
        }
        call.open(0x170, saves);
        r[21] = r[4];
        r[20] = r[5];
        r[19] = r[6];
        r[3].ud[0] = sx(DC_FIELD(MenuClsMes, clsMes, call.ram, r[4].uw[0]));
        if (r[3].ud[0] != 0)
        {
            r[3].ud[0] = sx(DC_FIELD(MenuClsMes, weapon, call.ram, r[21].uw[0]));
            if (r[3].ud[0] != 0)
            {
                r[16] = r[19];
                r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(MenuClsMes, mode, call.ram, r[21].uw[0])));
                r[3].ud[0] = 2;
                if (r[4].ud[0] != r[3].ud[0])
                {
                    r[3].ud[0] = 1;
                    if (r[4].ud[0] != r[3].ud[0])
                    {
                        if (r[4].ud[0] == 0)
                            goto L20be88;
                        goto L20be88;
                    }
                }
                r[4].ud[0] = sx(DC_FIELD(MenuClsMes, statusFlags, call.ram, r[21].uw[0]));
                if (r[4].ud[0] == 0)
                    goto L20ba78;
                r[3].ud[0] = 1;
                if (r[4].ud[0] == r[3].ud[0])
                {
                L20ba78:
                    goto L20be88;
                }
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(MenuClsMes, statusCount, call.ram, r[21].uw[0])));
                r[16].ud[0] = sx(r[16].uw[0] - (((r[3].uw[0] << 2) + r[3].uw[0]) << 1));
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x100) = 0x80;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x104) = 0x68;
                r[3].ud[0] = 0x52;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x108) = r[3].uw[0];
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x10c) = 0x18;
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xf0) = r[20].uw[0] + 0x1e;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xf4) = r[16].uw[0] - 0x17;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xf8) = r[3].uw[0];
                r[2].ud[0] = 0x17;
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xfc) = r[2].uw[0];
                r[7].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(MenuClsMes, alpha, call.ram, r[21].uw[0])));
                r[4].ud[0] = sx(w.perBrdTexture);
                r[5].ud[0] = sx(call.sp() + 0xf0);
                r[6].ud[0] = sx(call.sp() + 0x100);
                if (call.callGuest(8, 0x22cf20, 0x20bae8)) // DrawMenu2DSprite
                    return;
            L20bae8:
                r[2].ud[0] = 0x80;
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x120) = r[2].uw[0];
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x124) = r[2].uw[0];
                r[3].ud[0] = 0x20;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x128) = r[3].uw[0];
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x12c) = r[3].uw[0];
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x110) = r[20].uw[0] - 0x24;
                r[2].ud[0] = sx(r[19].uw[0] - 0xa);
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x114) = r[2].uw[0];
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x118) = r[3].uw[0];
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x11c) = r[3].uw[0];
                r[7].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(MenuClsMes, alpha, call.ram, r[21].uw[0])));
                r[4].ud[0] = sx(w.perBrdTexture);
                r[5].ud[0] = sx(call.sp() + 0x110);
                r[6].ud[0] = sx(call.sp() + 0x120);
                if (call.callGuest(8, 0x22cf20, 0x20bb30)) // DrawMenu2DSprite
                    return;
            L20bb30:
                r[2].ud[0] = 0x20;
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xb0) = r[2].uw[0];
                r[3].ud[0] = 0x80;
                r[23].ud[0] = sx(call.sp() + 0xb4);
                DC_MEMBER(IntRect, y, call.ram, r[23].uw[0]) = r[3].uw[0];
                r[18].ud[0] = sx(call.sp() + 0xb8);
                DC_MEMBER(IntRect, w, call.ram, r[18].uw[0]) = r[2].uw[0];
                r[5].ud[0] = 0x18;
                r[22].ud[0] = sx(call.sp() + 0xbc);
                DC_MEMBER(IntRect, h, call.ram, r[22].uw[0]) = r[5].uw[0];
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xc0) = 0x40;
                r[30].ud[0] = sx(call.sp() + 0xc4);
                DC_MEMBER(IntRect, y, call.ram, r[30].uw[0]) = r[3].uw[0];
                r[4].ud[0] = 0x14;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xc8) = r[4].uw[0];
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xcc) = r[5].uw[0];
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xd0) = 0x78;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xd4) = r[3].uw[0];
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xd8) = 8;
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xdc) = r[5].uw[0];
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xe0) = 0xec;
                r[3].ud[0] = 0x50;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xe4) = r[3].uw[0];
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xe8) = r[4].uw[0];
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xec) = r[4].uw[0];
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                r[2].ud[0] = 0x2a0000;
                r[5].ud[0] = 0x29d4f8;
                r[6].ud[0] = sx(0xffffffff);
                if (call.callGuest(8, 0x1312d0, 0x20bbdc)) // CTextureManager::GetTexture
                    return;
            L20bbdc:
                word(call, call.sp() + 0xac) = r[2].uw[0];
                r[17].ud[0] = 1;
                goto L20bdc4;
                for (;;)
                {
                L20bbec:
                    r[2].ud[0] = 8;
                    if (r[17].ud[0] == r[2].ud[0])
                    {
                        r[3].ud[0] = sx(DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xe0));
                        r[2].ud[0] = sx(r[3].uw[0] - DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xe8));
                        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xe0) = r[2].uw[0];
                    }
                    r[3].ud[0] = sx(1u << (r[17].uw[0] & 31));
                    r[2].ud[0] = sx(DC_FIELD(MenuClsMes, statusFlags, call.ram, r[21].uw[0])) & r[3].ud[0];
                    if (r[2].ud[0] != 0)
                    {
                        r[4] = r[17];
                        if (call.callGuest(8, 0x20f770, 0x20bc30)) // IsWeaponOptionGoodOrBad
                            return;
                    L20bc30:
                        if (r[2].ud[0] != 0)
                        {
                            r[3].ud[0] = 0x80;
                            r[2].ud[0] = sx(call.sp() + 0xd4);
                            DC_MEMBER(IntRect, y, call.ram, r[2].uw[0]) = r[3].uw[0];
                            DC_MEMBER(IntRect, y, call.ram, r[30].uw[0]) = r[3].uw[0];
                            DC_MEMBER(IntRect, y, call.ram, r[23].uw[0]) = r[3].uw[0];
                        }
                        else
                        {
                            r[3].ud[0] = 0x68;
                            r[2].ud[0] = sx(call.sp() + 0xd4);
                            DC_MEMBER(IntRect, y, call.ram, r[2].uw[0]) = r[3].uw[0];
                            DC_MEMBER(IntRect, y, call.ram, r[30].uw[0]) = r[3].uw[0];
                            DC_MEMBER(IntRect, y, call.ram, r[23].uw[0]) = r[3].uw[0];
                        }
                        r[3] = r[17];
                        r[1].ud[0] = sd(r[17].ud[0]) < 8 ? 1 : 0;
                        if (r[1].ud[0] == 0)
                        {
                            r[3].ud[0] = sx(r[17].uw[0] - 0x7);
                        }
                        r[2].ud[0] = 8;
                        if (r[17].ud[0] == r[2].ud[0])
                        {
                            r[2].ud[0] = 1;
                            if (r[3].ud[0] == r[2].ud[0])
                            {
                                r[3].ud[0] = sx(r[3].uw[0] + 0x1);
                            }
                        }
                        r[2].ud[0] = 9;
                        if (r[17].ud[0] == r[2].ud[0])
                        {
                            r[2].ud[0] = 2;
                            if (r[3].ud[0] == r[2].ud[0])
                            {
                                r[3].ud[0] = sx(r[3].uw[0] - 0x1);
                            }
                        }
                        r[3].ud[0] = sx(r[3].uw[0] - 0x1);
                        r[2].ud[0] = sx(DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xec));
                        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
                        r[3].ud[0] = sx(r[2].uw[0] + 0x50);
                        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xe4) = r[3].uw[0];
                        r[3].ud[0] = sx(DC_MEMBER(IntRect, h, call.ram, r[22].uw[0]));
                        r[2].ud[0] = sx(DC_MEMBER(IntRect, w, call.ram, r[18].uw[0]));
                        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x130) = r[20].uw[0];
                        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x134) = r[16].uw[0];
                        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x138) = r[2].uw[0];
                        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x13c) = r[3].uw[0];
                        r[7].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(MenuClsMes, alpha, call.ram, r[21].uw[0])));
                        r[4].ud[0] = sx(w.perBrdTexture);
                        r[5].ud[0] = sx(call.sp() + 0x130);
                        r[6].ud[0] = sx(call.sp() + 0xb0);
                        if (call.callGuest(8, 0x22cf20, 0x20bd00)) // DrawMenu2DSprite
                            return;
                    L20bd00:
                        r[3].ud[0] = sx(DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xcc));
                        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x140) = r[20].uw[0] + DC_MEMBER(IntRect, w, call.ram, r[18].uw[0]);
                        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x144) = r[16].uw[0];
                        r[2].ud[0] = 0x64;
                        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x148) = r[2].uw[0];
                        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x14c) = r[3].uw[0];
                        r[7].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(MenuClsMes, alpha, call.ram, r[21].uw[0])));
                        r[4].ud[0] = sx(w.perBrdTexture);
                        r[5].ud[0] = sx(call.sp() + 0x140);
                        r[6].ud[0] = sx(call.sp() + 0xc0);
                        if (call.callGuest(8, 0x22cf20, 0x20bd3c)) // DrawMenu2DSprite
                            return;
                    L20bd3c:
                        r[4].ud[0] = sx(DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xdc));
                        r[3].ud[0] = sx(DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xd8));
                        r[2].ud[0] = sx((r[20].uw[0] + DC_MEMBER(IntRect, w, call.ram, r[18].uw[0])) + 0x64);
                        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x150) = r[2].uw[0];
                        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x154) = r[16].uw[0];
                        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x158) = r[3].uw[0];
                        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x15c) = r[4].uw[0];
                        r[7].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(MenuClsMes, alpha, call.ram, r[21].uw[0])));
                        r[4].ud[0] = sx(w.perBrdTexture);
                        r[5].ud[0] = sx(call.sp() + 0x150);
                        r[6].ud[0] = sx(call.sp() + 0xd0);
                        if (call.callGuest(8, 0x22cf20, 0x20bd80)) // DrawMenu2DSprite
                            return;
                    L20bd80:
                        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x160) = r[20].uw[0] + 0x2;
                        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x164) = r[16].uw[0] + 0x2;
                        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x168) = 0x14;
                        r[2].ud[0] = 0x15;
                        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x16c) = r[2].uw[0];
                        r[7].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(MenuClsMes, alpha, call.ram, r[21].uw[0])));
                        r[4].ud[0] = sx(word(call, call.sp() + 0xac));
                        r[5].ud[0] = sx(call.sp() + 0x160);
                        r[6].ud[0] = sx(call.sp() + 0xe0);
                        if (call.callGuest(8, 0x22cf20, 0x20bdb8)) // DrawMenu2DSprite
                            return;
                    L20bdb8:
                        r[2].ud[0] = sx(DC_MEMBER(IntRect, h, call.ram, r[22].uw[0]));
                        r[16].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
                    }
                    r[17].ud[0] = sx(r[17].uw[0] + 0x1);
                L20bdc4:
                    r[1].ud[0] = sd(r[17].ud[0]) < 14 ? 1 : 0;
                    if (r[1].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x20bbec))
                        return;
                }
                r[2].ud[0] = sx(DC_FIELD(MenuClsMes, clsMes, call.ram, r[21].uw[0]));
                r[4].ud[0] = sx(DC_FIELD(ClsMes, fontTexture, call.ram, r[2].uw[0]));
                if (call.callGuest(8, 0x22d0e0, 0x20bde0)) // MenuTextureReload
                    return;
            L20bde0:
                r[20].ud[0] = sx(r[20].uw[0] + 0xb);
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(MenuClsMes, statusCount, call.ram, r[21].uw[0])));
                r[2].ud[0] = sx(((r[3].uw[0] << 2) + r[3].uw[0]) << 1);
                r[16].ud[0] = sx(r[19].uw[0] - r[2].uw[0]);
                r[17] = {};
                goto L20be60;
                for (;;)
                {
                L20be04:
                    r[4].ud[0] = sx(DC_FIELD(MenuClsMes, clsMes, call.ram, r[21].uw[0]));
                    r[2].ud[0] = sx((r[17].uw[0] << 2) + r[4].uw[0]);
                    r[5].ud[0] = sx(DC_ELEMENT(ClsMes, textVars, call.ram, r[2].uw[0] + 0x16e0));
                    if (call.callGuest(8, 0x14eff0, 0x20be1c)) // ClsMes::GetMesLen_system
                        return;
                L20be1c:
                    r[4].ud[0] = sx(r[20].uw[0] + 0x11);
                    r[3].ud[0] = sx(r[4].uw[0] - ((r[2].uw[0] << 2) + r[2].uw[0]));
                    r[2].ud[0] = sx(DC_FIELD(MenuClsMes, clsMes, call.ram, r[21].uw[0]));
                    if (sd(r[17].ud[0]) >= 0)
                    {
                        r[1].ud[0] = sd(r[17].ud[0]) < 10 ? 1 : 0;
                        if (r[1].ud[0] != 0)
                        {
                            r[4].ud[0] = sx(r[17].uw[0] << 3);
                            r[2].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
                            DC_MEMBER(MesLinePos, x, call.ram, r[2].uw[0] + 0x1750) = r[3].uw[0];
                            DC_MEMBER(MesLinePos, y, call.ram, r[2].uw[0] + 0x1754) = r[16].uw[0];
                        }
                    }
                    r[17].ud[0] = sx(r[17].uw[0] + 0x1);
                    r[2].ud[0] = sx(DC_MEMBER(IntRect, h, call.ram, r[22].uw[0]));
                    r[16].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
                L20be60:
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(MenuClsMes, statusCount, call.ram, r[21].uw[0])));
                    r[2].ud[0] = sd(r[17].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                    if (r[2].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x20be04))
                        return;
                }
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(MenuClsMes, alpha, call.ram, r[21].uw[0])));
                r[2].ud[0] = sx(DC_FIELD(MenuClsMes, clsMes, call.ram, r[21].uw[0]));
                DC_FIELD(ClsMes, alpha, call.ram, r[2].uw[0]) = r[3].uw[0];
                r[4].ud[0] = sx(DC_FIELD(MenuClsMes, clsMes, call.ram, r[21].uw[0]));
                if (call.callGuest(8, 0x153310, 0x20be88)) // ClsMes::DrawMesWin
                    return;
            }
        }
    L20be88:
        call.close(0x170, saves);
    }
    DC_RESUMES(0x20b9e0, 0x20bae8, 0x20bb30, 0x20bbdc, 0x20bc30, 0x20bd00, 0x20bd3c, 0x20bd80, 0x20bdb8, 0x20bbec,
               0x20bde0, 0x20be1c, 0x20be04, 0x20be88);

    // void InitMenuMesSet(int, short *): the menu's message set up.
    DC_ROUTINE(0x22c140, "InitMenuMesSet__FiPs", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x22c224: goto L22c224;
        case 0x22c270: goto L22c270;
        case 0x22c2a4: goto L22c2a4;
        case 0x22c324: goto L22c324;
        case 0x22c3e8: goto L22c3e8;
        case 0x22c434: goto L22c434;
        case 0x22c468: goto L22c468;
        case 0x22c4e8: goto L22c4e8;
        case 0x22c5ac: goto L22c5ac;
        case 0x22c5f8: goto L22c5f8;
        case 0x22c62c: goto L22c62c;
        case 0x22c6ac: goto L22c6ac;
        case 0x22c770: goto L22c770;
        case 0x22c7bc: goto L22c7bc;
        case 0x22c7f0: goto L22c7f0;
        case 0x22c870: goto L22c870;
        case 0x22c8e0: goto L22c8e0;
        case 0x22c8f4: goto L22c8f4;
        case 0x22c908: goto L22c908;
        case 0x22c91c: goto L22c91c;
        case 0x22c930: goto L22c930;
        case 0x22c944: goto L22c944;
        case 0x22c958: goto L22c958;
        case 0x22c96c: goto L22c96c;
        case 0x22c998: goto L22c998;
        case 0x22cb60: goto L22cb60;
        case 0x22cbdc: goto L22cbdc;
        case 0x22cc38: goto L22cc38;
        case 0x22cd60: goto L22cd60;
        case 0x22cde4: goto L22cde4;
        case 0x22ce0c: goto L22ce0c;
        case 0x22ce80: goto L22ce80;
        case 0x22ce48: goto L22ce48;
        case 0x22cb74: goto L22cb74;
        case 0x22cb88: goto L22cb88;
        case 0x22cb9c: goto L22cb9c;
        case 0x22cbb0: goto L22cbb0;
        case 0x22cbf0: goto L22cbf0;
        case 0x22cc24: goto L22cc24;
        case 0x22cc4c: goto L22cc4c;
        case 0x22cc60: goto L22cc60;
        case 0x22cc74: goto L22cc74;
        case 0x22cc88: goto L22cc88;
        case 0x22ccfc: goto L22ccfc;
        case 0x22cd74: goto L22cd74;
        case 0x22cd88: goto L22cd88;
        case 0x22cd9c: goto L22cd9c;
        case 0x22cdf8: goto L22cdf8;
        case 0x22ce20: goto L22ce20;
        case 0x22ce34: goto L22ce34;
        case 0x22ce5c: goto L22ce5c;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = r[4];
        r[16] = r[5];
        r[2].ud[0] = 0x1d00000;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes1(call.ram).glyphBuf = 0x1cf8b40;
        r[2].ud[0] = 0x1d00000;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes2(call.ram).glyphBuf = 0x1cf8c40;
        r[2].ud[0] = 0x1d00000;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).glyphBuf = 0x1cf8d40;
        r[2].ud[0] = 0x1d00000;
        r[1].ud[0] = 0x1da0000;
        atoraNameMes(call.ram).glyphBuf = 0x1cf8e40;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes1(call.ram).cols = 0x46;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes1(call.ram).rows = 0xa;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes1(call.ram).lineCount = 0;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes1(call.ram).textWidthPx = 0;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes1(call.ram).textHeightPx = 0;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes1(call.ram).fade = 0;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes1(call.ram).fadeIn = 1;
        r[1].ud[0] = 0x1da0000;
        f[0] = commonMenuMes1(call.ram).textSpeedNormal;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes1(call.ram).textSpeed = f[0];
        r[1].ud[0] = 0x1da0000;
        commonMenuMes1(call.ram).pageEnd = 0;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes1(call.ram).shownChars = 0;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes1(call.ram).entriesDone = 0;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes1(call.ram).pageStart = 0;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes1(call.ram).pageLast = 0;
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = 0x1da0b90;
        if (call.callGuest(8, 0x14f590, 0x22c224)) // ClsMes::InitMesWinTbl
            return;
    L22c224:
        r[1].ud[0] = 0x1da0000;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes1(call.ram).clutDefault = commonMenuMes1(call.ram).clutNow;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes1(call.ram).waitFrames = 0;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes1(call.ram).pageFrames = 0;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes1(call.ram).pageAutoFrames = 0;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes1(call.ram).mesId = 0xffffffff;
        r[2].ud[0] = 0x80;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes1(call.ram).alpha = r[2].uw[0];
        r[5] = {};
        goto L22c28c;
        for (;;)
        {
        L22c270:
            r[4].ud[0] = sx(0xffffffff);
            r[3].ud[0] = sx(r[5].uw[0] << 2);
            r[2].ud[0] = 0x1da0000;
            r[2].ud[0] = sx(0x1da2270u + r[3].uw[0]);
            DC_ELEMENT(ClsMes, textVars, call.ram, r[2].uw[0]) = r[4].uw[0];
            r[5].ud[0] = sx(r[5].uw[0] + 0x1);
        L22c28c:
            r[2].ud[0] = sd(r[5].ud[0]) < 10 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x22c270))
                return;
        }
        r[4] = {};
        goto L22c2bc;
        for (;;)
        {
        L22c2a4:
            r[3].ud[0] = sx(r[4].uw[0] << 2);
            r[2].ud[0] = 0x1da0000;
            r[2].ud[0] = sx(0x1da2298u + r[3].uw[0]);
            DC_ELEMENT(ClsMes, numbers, call.ram, r[2].uw[0]) = 0;
            r[4].ud[0] = sx(r[4].uw[0] + 0x1);
        L22c2bc:
            r[2].ud[0] = sd(r[4].ud[0]) < 8 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x22c2a4))
                return;
        }
        r[1].ud[0] = 0x1da0000;
        commonMenuMes1(call.ram).number = 0;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes1(call.ram).numberSigned = 0;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes1(call.ram).numberZero = 1;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes1(call.ram).numberNarrow = 0;
        r[2].ud[0] = sx(0xffffffff);
        r[1].ud[0] = 0x1da0000;
        commonMenuMes1(call.ram).extraW = r[2].uw[0];
        r[1].ud[0] = 0x1da0000;
        commonMenuMes1(call.ram).extraH = r[2].uw[0];
        r[1].ud[0] = 0x1da0000;
        commonMenuMes1(call.ram).cursorLine = r[2].uw[0];
        r[1].ud[0] = 0x1da0000;
        commonMenuMes1(call.ram).cursorY = 0;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes1(call.ram).cursorOnly = 0;
        r[4] = {};
        goto L22c350;
        for (;;)
        {
        L22c324:
            r[3].ud[0] = sx(0xffffffff);
            r[5].ud[0] = sx(r[4].uw[0] << 3);
            r[2].ud[0] = 0x1da0000;
            r[2].ud[0] = sx(0x1da22e0u + r[5].uw[0]);
            DC_MEMBER(MesLinePos, x, call.ram, r[2].uw[0]) = r[3].uw[0];
            r[2].ud[0] = 0x1da0000;
            r[2].ud[0] = sx(0x1da22e4u + r[5].uw[0]);
            DC_MEMBER(MesLinePos, y, call.ram, r[2].uw[0]) = r[3].uw[0];
            r[4].ud[0] = sx(r[4].uw[0] + 0x1);
        L22c350:
            r[2].ud[0] = sd(r[4].ud[0]) < 10 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x22c324))
                return;
        }
        r[1].ud[0] = 0x1da0000;
        commonMenuMes2(call.ram).cols = 0x46;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes2(call.ram).rows = 0xa;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes2(call.ram).lineCount = 0;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes2(call.ram).textWidthPx = 0;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes2(call.ram).textHeightPx = 0;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes2(call.ram).fade = 0;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes2(call.ram).fadeIn = 1;
        r[1].ud[0] = 0x1da0000;
        f[0] = commonMenuMes2(call.ram).textSpeedNormal;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes2(call.ram).textSpeed = f[0];
        r[1].ud[0] = 0x1da0000;
        commonMenuMes2(call.ram).pageEnd = 0;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes2(call.ram).shownChars = 0;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes2(call.ram).entriesDone = 0;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes2(call.ram).pageStart = 0;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes2(call.ram).pageLast = 0;
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = 0x1da2350;
        if (call.callGuest(8, 0x14f590, 0x22c3e8)) // ClsMes::InitMesWinTbl
            return;
    L22c3e8:
        r[1].ud[0] = 0x1da0000;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes2(call.ram).clutDefault = commonMenuMes2(call.ram).clutNow;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes2(call.ram).waitFrames = 0;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes2(call.ram).pageFrames = 0;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes2(call.ram).pageAutoFrames = 0;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes2(call.ram).mesId = 0xffffffff;
        r[2].ud[0] = 0x80;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes2(call.ram).alpha = r[2].uw[0];
        r[5] = {};
        goto L22c450;
        for (;;)
        {
        L22c434:
            r[4].ud[0] = sx(0xffffffff);
            r[3].ud[0] = sx(r[5].uw[0] << 2);
            r[2].ud[0] = 0x1da0000;
            r[2].ud[0] = sx(0x1da3a30u + r[3].uw[0]);
            DC_ELEMENT(ClsMes, textVars, call.ram, r[2].uw[0]) = r[4].uw[0];
            r[5].ud[0] = sx(r[5].uw[0] + 0x1);
        L22c450:
            r[2].ud[0] = sd(r[5].ud[0]) < 10 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x22c434))
                return;
        }
        r[4] = {};
        goto L22c480;
        for (;;)
        {
        L22c468:
            r[3].ud[0] = sx(r[4].uw[0] << 2);
            r[2].ud[0] = 0x1da0000;
            r[2].ud[0] = sx(0x1da3a58u + r[3].uw[0]);
            DC_ELEMENT(ClsMes, numbers, call.ram, r[2].uw[0]) = 0;
            r[4].ud[0] = sx(r[4].uw[0] + 0x1);
        L22c480:
            r[2].ud[0] = sd(r[4].ud[0]) < 8 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x22c468))
                return;
        }
        r[1].ud[0] = 0x1da0000;
        commonMenuMes2(call.ram).number = 0;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes2(call.ram).numberSigned = 0;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes2(call.ram).numberZero = 1;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes2(call.ram).numberNarrow = 0;
        r[2].ud[0] = sx(0xffffffff);
        r[1].ud[0] = 0x1da0000;
        commonMenuMes2(call.ram).extraW = r[2].uw[0];
        r[1].ud[0] = 0x1da0000;
        commonMenuMes2(call.ram).extraH = r[2].uw[0];
        r[1].ud[0] = 0x1da0000;
        commonMenuMes2(call.ram).cursorLine = r[2].uw[0];
        r[1].ud[0] = 0x1da0000;
        commonMenuMes2(call.ram).cursorY = 0;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes2(call.ram).cursorOnly = 0;
        r[4] = {};
        goto L22c514;
        for (;;)
        {
        L22c4e8:
            r[3].ud[0] = sx(0xffffffff);
            r[5].ud[0] = sx(r[4].uw[0] << 3);
            r[2].ud[0] = 0x1da0000;
            r[2].ud[0] = sx(0x1da3aa0u + r[5].uw[0]);
            DC_MEMBER(MesLinePos, x, call.ram, r[2].uw[0]) = r[3].uw[0];
            r[2].ud[0] = 0x1da0000;
            r[2].ud[0] = sx(0x1da3aa4u + r[5].uw[0]);
            DC_MEMBER(MesLinePos, y, call.ram, r[2].uw[0]) = r[3].uw[0];
            r[4].ud[0] = sx(r[4].uw[0] + 0x1);
        L22c514:
            r[2].ud[0] = sd(r[4].ud[0]) < 10 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x22c4e8))
                return;
        }
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).cols = 0x46;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).rows = 0xa;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).lineCount = 0;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).textWidthPx = 0;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).textHeightPx = 0;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).fade = 0;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).fadeIn = 1;
        r[1].ud[0] = 0x1da0000;
        f[0] = commonMenuMes3(call.ram).textSpeedNormal;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).textSpeed = f[0];
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).pageEnd = 0;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).shownChars = 0;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).entriesDone = 0;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).pageStart = 0;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).pageLast = 0;
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = 0x1da3b10;
        if (call.callGuest(8, 0x14f590, 0x22c5ac)) // ClsMes::InitMesWinTbl
            return;
    L22c5ac:
        r[1].ud[0] = 0x1da0000;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).clutDefault = commonMenuMes3(call.ram).clutNow;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).waitFrames = 0;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).pageFrames = 0;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).pageAutoFrames = 0;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).mesId = 0xffffffff;
        r[2].ud[0] = 0x80;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).alpha = r[2].uw[0];
        r[5] = {};
        goto L22c614;
        for (;;)
        {
        L22c5f8:
            r[4].ud[0] = sx(0xffffffff);
            r[3].ud[0] = sx(r[5].uw[0] << 2);
            r[2].ud[0] = 0x1da0000;
            r[2].ud[0] = sx(0x1da51f0u + r[3].uw[0]);
            DC_ELEMENT(ClsMes, textVars, call.ram, r[2].uw[0]) = r[4].uw[0];
            r[5].ud[0] = sx(r[5].uw[0] + 0x1);
        L22c614:
            r[2].ud[0] = sd(r[5].ud[0]) < 10 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x22c5f8))
                return;
        }
        r[4] = {};
        goto L22c644;
        for (;;)
        {
        L22c62c:
            r[3].ud[0] = sx(r[4].uw[0] << 2);
            r[2].ud[0] = 0x1da0000;
            r[2].ud[0] = sx(0x1da5218u + r[3].uw[0]);
            DC_ELEMENT(ClsMes, numbers, call.ram, r[2].uw[0]) = 0;
            r[4].ud[0] = sx(r[4].uw[0] + 0x1);
        L22c644:
            r[2].ud[0] = sd(r[4].ud[0]) < 8 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x22c62c))
                return;
        }
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).number = 0;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).numberSigned = 0;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).numberZero = 1;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).numberNarrow = 0;
        r[2].ud[0] = sx(0xffffffff);
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).extraW = r[2].uw[0];
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).extraH = r[2].uw[0];
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).cursorLine = r[2].uw[0];
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).cursorY = 0;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).cursorOnly = 0;
        r[4] = {};
        goto L22c6d8;
        for (;;)
        {
        L22c6ac:
            r[3].ud[0] = sx(0xffffffff);
            r[5].ud[0] = sx(r[4].uw[0] << 3);
            r[2].ud[0] = 0x1da0000;
            r[2].ud[0] = sx(0x1da5260u + r[5].uw[0]);
            DC_MEMBER(MesLinePos, x, call.ram, r[2].uw[0]) = r[3].uw[0];
            r[2].ud[0] = 0x1da0000;
            r[2].ud[0] = sx(0x1da5264u + r[5].uw[0]);
            DC_MEMBER(MesLinePos, y, call.ram, r[2].uw[0]) = r[3].uw[0];
            r[4].ud[0] = sx(r[4].uw[0] + 0x1);
        L22c6d8:
            r[2].ud[0] = sd(r[4].ud[0]) < 10 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x22c6ac))
                return;
        }
        r[1].ud[0] = 0x1da0000;
        atoraNameMes(call.ram).cols = 0x46;
        r[1].ud[0] = 0x1da0000;
        atoraNameMes(call.ram).rows = 0xa;
        r[1].ud[0] = 0x1da0000;
        atoraNameMes(call.ram).lineCount = 0;
        r[1].ud[0] = 0x1da0000;
        atoraNameMes(call.ram).textWidthPx = 0;
        r[1].ud[0] = 0x1da0000;
        atoraNameMes(call.ram).textHeightPx = 0;
        r[1].ud[0] = 0x1da0000;
        atoraNameMes(call.ram).fade = 0;
        r[1].ud[0] = 0x1da0000;
        atoraNameMes(call.ram).fadeIn = 1;
        r[1].ud[0] = 0x1da0000;
        f[0] = atoraNameMes(call.ram).textSpeedNormal;
        r[1].ud[0] = 0x1da0000;
        atoraNameMes(call.ram).textSpeed = f[0];
        r[1].ud[0] = 0x1da0000;
        atoraNameMes(call.ram).pageEnd = 0;
        r[1].ud[0] = 0x1da0000;
        atoraNameMes(call.ram).shownChars = 0;
        r[1].ud[0] = 0x1da0000;
        atoraNameMes(call.ram).entriesDone = 0;
        r[1].ud[0] = 0x1da0000;
        atoraNameMes(call.ram).pageStart = 0;
        r[1].ud[0] = 0x1da0000;
        atoraNameMes(call.ram).pageLast = 0;
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = 0x1da52d0;
        if (call.callGuest(8, 0x14f590, 0x22c770)) // ClsMes::InitMesWinTbl
            return;
    L22c770:
        r[1].ud[0] = 0x1da0000;
        r[1].ud[0] = 0x1da0000;
        atoraNameMes(call.ram).clutDefault = atoraNameMes(call.ram).clutNow;
        r[1].ud[0] = 0x1da0000;
        atoraNameMes(call.ram).waitFrames = 0;
        r[1].ud[0] = 0x1da0000;
        atoraNameMes(call.ram).pageFrames = 0;
        r[1].ud[0] = 0x1da0000;
        atoraNameMes(call.ram).pageAutoFrames = 0;
        r[1].ud[0] = 0x1da0000;
        atoraNameMes(call.ram).mesId = 0xffffffff;
        r[2].ud[0] = 0x80;
        r[1].ud[0] = 0x1da0000;
        atoraNameMes(call.ram).alpha = r[2].uw[0];
        r[5] = {};
        goto L22c7d8;
        for (;;)
        {
        L22c7bc:
            r[4].ud[0] = sx(0xffffffff);
            r[3].ud[0] = sx(r[5].uw[0] << 2);
            r[2].ud[0] = 0x1da0000;
            r[2].ud[0] = sx(0x1da69b0u + r[3].uw[0]);
            DC_ELEMENT(ClsMes, textVars, call.ram, r[2].uw[0]) = r[4].uw[0];
            r[5].ud[0] = sx(r[5].uw[0] + 0x1);
        L22c7d8:
            r[2].ud[0] = sd(r[5].ud[0]) < 10 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x22c7bc))
                return;
        }
        r[4] = {};
        goto L22c808;
        for (;;)
        {
        L22c7f0:
            r[3].ud[0] = sx(r[4].uw[0] << 2);
            r[2].ud[0] = 0x1da0000;
            r[2].ud[0] = sx(0x1da69d8u + r[3].uw[0]);
            DC_ELEMENT(ClsMes, numbers, call.ram, r[2].uw[0]) = 0;
            r[4].ud[0] = sx(r[4].uw[0] + 0x1);
        L22c808:
            r[2].ud[0] = sd(r[4].ud[0]) < 8 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x22c7f0))
                return;
        }
        r[1].ud[0] = 0x1da0000;
        atoraNameMes(call.ram).number = 0;
        r[1].ud[0] = 0x1da0000;
        atoraNameMes(call.ram).numberSigned = 0;
        r[1].ud[0] = 0x1da0000;
        atoraNameMes(call.ram).numberZero = 1;
        r[1].ud[0] = 0x1da0000;
        atoraNameMes(call.ram).numberNarrow = 0;
        r[2].ud[0] = sx(0xffffffff);
        r[1].ud[0] = 0x1da0000;
        atoraNameMes(call.ram).extraW = r[2].uw[0];
        r[1].ud[0] = 0x1da0000;
        atoraNameMes(call.ram).extraH = r[2].uw[0];
        r[1].ud[0] = 0x1da0000;
        atoraNameMes(call.ram).cursorLine = r[2].uw[0];
        r[1].ud[0] = 0x1da0000;
        atoraNameMes(call.ram).cursorY = 0;
        r[1].ud[0] = 0x1da0000;
        atoraNameMes(call.ram).cursorOnly = 0;
        r[4] = {};
        goto L22c89c;
        for (;;)
        {
        L22c870:
            r[3].ud[0] = sx(0xffffffff);
            r[5].ud[0] = sx(r[4].uw[0] << 3);
            r[2].ud[0] = 0x1da0000;
            r[2].ud[0] = sx(0x1da6a20u + r[5].uw[0]);
            DC_MEMBER(MesLinePos, x, call.ram, r[2].uw[0]) = r[3].uw[0];
            r[2].ud[0] = 0x1da0000;
            r[2].ud[0] = sx(0x1da6a24u + r[5].uw[0]);
            DC_MEMBER(MesLinePos, y, call.ram, r[2].uw[0]) = r[3].uw[0];
            r[4].ud[0] = sx(r[4].uw[0] + 0x1);
        L22c89c:
            r[2].ud[0] = sd(r[4].ud[0]) < 10 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x22c870))
                return;
        }
        r[2].ud[0] = 0x1a;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes1(call.ram).fontTexture = r[2].uw[0];
        r[1].ud[0] = 0x1da0000;
        commonMenuMes2(call.ram).fontTexture = r[2].uw[0];
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).fontTexture = r[2].uw[0];
        r[1].ud[0] = 0x1da0000;
        atoraNameMes(call.ram).fontTexture = r[2].uw[0];
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = 0x1da0b90;
        r[5] = r[16];
        if (call.callGuest(8, 0x14da00, 0x22c8e0)) // ClsMes::SetBuff
            return;
    L22c8e0:
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = 0x1da2350;
        r[5] = r[16];
        if (call.callGuest(8, 0x14da00, 0x22c8f4)) // ClsMes::SetBuff
            return;
    L22c8f4:
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = 0x1da3b10;
        r[5] = r[16];
        if (call.callGuest(8, 0x14da00, 0x22c908)) // ClsMes::SetBuff
            return;
    L22c908:
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = 0x1da52d0;
        r[5] = r[16];
        if (call.callGuest(8, 0x14da00, 0x22c91c)) // ClsMes::SetBuff
            return;
    L22c91c:
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = 0x1da0b90;
        r[5].ud[0] = sx(w.systemMesEntry);
        if (call.callGuest(8, 0x14da30, 0x22c930)) // ClsMes::SetBuff_system
            return;
    L22c930:
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = 0x1da2350;
        r[5].ud[0] = sx(w.systemMesEntry);
        if (call.callGuest(8, 0x14da30, 0x22c944)) // ClsMes::SetBuff_system
            return;
    L22c944:
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = 0x1da3b10;
        r[5].ud[0] = sx(w.systemMesEntry);
        if (call.callGuest(8, 0x14da30, 0x22c958)) // ClsMes::SetBuff_system
            return;
    L22c958:
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = 0x1da52d0;
        r[5].ud[0] = sx(w.systemMesEntry);
        if (call.callGuest(8, 0x14da30, 0x22c96c)) // ClsMes::SetBuff_system
            return;
    L22c96c:
        r[2].ud[0] = sx(0xffffffff);
        r[1].ud[0] = 0x1da0000;
        commonMenuMes1(call.ram).mesId = r[2].uw[0];
        r[1].ud[0] = 0x1da0000;
        commonMenuMes2(call.ram).mesId = r[2].uw[0];
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).mesId = r[2].uw[0];
        r[1].ud[0] = 0x1da0000;
        atoraNameMes(call.ram).mesId = r[2].uw[0];
        if (call.callGuest(8, 0x22ba00, 0x22c998)) // GetMenuLangFlag
            return;
    L22c998:
        r[3].ud[0] = 1;
        if (r[2].ud[0] != r[3].ud[0])
        {
            if (r[2].ud[0] != 0)
            {
                goto L22ca44;
            }
            r[6].ud[0] = 0xf;
            r[1].ud[0] = 0x1da0000;
            commonMenuMes1(call.ram).maxCols = r[6].uw[0];
            r[3].ud[0] = 3;
            r[1].ud[0] = 0x1da0000;
            commonMenuMes1(call.ram).maxRows = r[3].uw[0];
            r[5].ud[0] = 0x10;
            r[1].ud[0] = 0x1da0000;
            commonMenuMes1(call.ram).cellW = r[5].uw[0];
            r[4].ud[0] = 0x16;
            r[1].ud[0] = 0x1da0000;
            commonMenuMes1(call.ram).cellH = r[4].uw[0];
            r[1].ud[0] = 0x1da0000;
            commonMenuMes2(call.ram).maxCols = r[6].uw[0];
            r[1].ud[0] = 0x1da0000;
            commonMenuMes2(call.ram).maxRows = r[3].uw[0];
            r[1].ud[0] = 0x1da0000;
            commonMenuMes2(call.ram).cellW = r[5].uw[0];
            r[1].ud[0] = 0x1da0000;
            commonMenuMes2(call.ram).cellH = r[4].uw[0];
            r[1].ud[0] = 0x1da0000;
            commonMenuMes3(call.ram).maxCols = 0x1d;
            r[3].ud[0] = 4;
            r[1].ud[0] = 0x1da0000;
            commonMenuMes3(call.ram).maxRows = r[3].uw[0];
            r[1].ud[0] = 0x1da0000;
            commonMenuMes3(call.ram).cellW = r[5].uw[0];
            r[1].ud[0] = 0x1da0000;
            commonMenuMes3(call.ram).cellH = r[4].uw[0];
            r[1].ud[0] = 0x1da0000;
            atoraNameMes(call.ram).cellW = r[5].uw[0];
            r[1].ud[0] = 0x1da0000;
            atoraNameMes(call.ram).cellH = r[4].uw[0];
        }
        else
        {
        L22ca44:
            r[1].ud[0] = 0x1da0000;
            commonMenuMes1(call.ram).maxRows = 3;
            r[7].ud[0] = 0xb;
            r[1].ud[0] = 0x1da0000;
            commonMenuMes1(call.ram).cellW = r[7].uw[0];
            r[6].ud[0] = 0x14;
            r[1].ud[0] = 0x1da0000;
            commonMenuMes1(call.ram).cellH = r[6].uw[0];
            r[5].ud[0] = 2;
            r[1].ud[0] = 0x1da0000;
            commonMenuMes1(call.ram).glyphWidthMode = r[5].uw[0];
            r[4].ud[0] = 4;
            r[1].ud[0] = 0x1da0000;
            commonMenuMes2(call.ram).maxRows = r[4].uw[0];
            r[1].ud[0] = 0x1da0000;
            commonMenuMes2(call.ram).cellW = r[7].uw[0];
            r[1].ud[0] = 0x1da0000;
            commonMenuMes2(call.ram).cellH = r[6].uw[0];
            r[1].ud[0] = 0x1da0000;
            commonMenuMes2(call.ram).glyphWidthMode = r[5].uw[0];
            r[3].ud[0] = 0x1d;
            r[1].ud[0] = 0x1da0000;
            commonMenuMes3(call.ram).maxCols = r[3].uw[0];
            r[1].ud[0] = 0x1da0000;
            commonMenuMes3(call.ram).maxRows = r[4].uw[0];
            r[1].ud[0] = 0x1da0000;
            commonMenuMes3(call.ram).cellW = r[7].uw[0];
            r[1].ud[0] = 0x1da0000;
            commonMenuMes3(call.ram).cellH = r[6].uw[0];
            r[1].ud[0] = 0x1da0000;
            commonMenuMes3(call.ram).glyphWidthMode = r[5].uw[0];
            r[1].ud[0] = 0x1da0000;
            atoraNameMes(call.ram).cellW = r[7].uw[0];
            r[1].ud[0] = 0x1da0000;
            atoraNameMes(call.ram).glyphWidthMode = r[5].uw[0];
        }
        r[1].ud[0] = 0x1da0000;
        commonMenuMes1(call.ram).fitToText = 0;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes2(call.ram).fitToText = 0;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).fitToText = 0;
        r[1].ud[0] = 0x1da0000;
        atoraNameMes(call.ram).fitToText = 0;
        r[3].ud[0] = sx(0xffffffff);
        r[1].ud[0] = 0x1da0000;
        commonMenuMes1(call.ram).anchorMode = r[3].uw[0];
        r[1].ud[0] = 0x1da0000;
        commonMenuMes2(call.ram).anchorMode = r[3].uw[0];
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).anchorMode = r[3].uw[0];
        r[1].ud[0] = 0x1da0000;
        atoraNameMes(call.ram).anchorMode = r[3].uw[0];
        r[1].ud[0] = 0x1da0000;
        commonMenuMes1(call.ram).frameStyle = 0;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes2(call.ram).frameStyle = 0;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).frameStyle = 0;
        r[1].ud[0] = 0x1da0000;
        atoraNameMes(call.ram).frameStyle = 0;
        r[1].ud[0] = r[17].ud[0] < 0x8 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[3].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x29f160;
            r[3].ud[0] = sx(word(call, (r[17].uw[0] << 2) + r[4].uw[0]));
            {
                const uint32_t target = r[3].uw[0];
                if (call.checkpoint(8, target))
                    return;
                if (call.jump(target))
                    return;
                switch (target)
                {
                case 0x22cb60: goto L22cb60;
                case 0x22cbdc: goto L22cbdc;
                case 0x22cc38: goto L22cc38;
                case 0x22cd60: goto L22cd60;
                case 0x22cde4: goto L22cde4;
                case 0x22ce0c: goto L22ce0c;
                case 0x22ce80: goto L22ce80;
                case 0x22ce48: goto L22ce48;
                default: break;
                }
                call.tailCall(target); // none of the cases: dispatched (bozo_call_indirect)
                return;
            }
        L22cb60:
            r[2].ud[0] = 0x1da0000;
            r[4].ud[0] = 0x1da0b90;
            r[5].ud[0] = 1;
            if (call.callGuest(8, 0x14da60, 0x22cb74)) // ClsMes::Preset
                return;
        L22cb74:
            r[2].ud[0] = 0x1da0000;
            r[4].ud[0] = 0x1da2350;
            r[5].ud[0] = 1;
            if (call.callGuest(8, 0x14da60, 0x22cb88)) // ClsMes::Preset
                return;
        L22cb88:
            r[2].ud[0] = 0x1da0000;
            r[4].ud[0] = 0x1da3b10;
            r[5].ud[0] = 4;
            if (call.callGuest(8, 0x14da60, 0x22cb9c)) // ClsMes::Preset
                return;
        L22cb9c:
            r[2].ud[0] = 0x1da0000;
            r[4].ud[0] = 0x1da52d0;
            r[5].ud[0] = 4;
            if (call.callGuest(8, 0x14da60, 0x22cbb0)) // ClsMes::Preset
                return;
        L22cbb0:
            r[1].ud[0] = 0x1da0000;
            commonMenuMes1(call.ram).numberZero = 0;
            r[1].ud[0] = 0x1da0000;
            commonMenuMes2(call.ram).numberZero = 0;
            r[1].ud[0] = 0x1da0000;
            commonMenuMes3(call.ram).numberZero = 0;
            r[3].ud[0] = 1;
            r[1].ud[0] = 0x1da0000;
            atoraNameMes(call.ram).numberZero = r[3].uw[0];
            goto L22ce80;
        L22cbdc:
            r[2].ud[0] = 0x1da0000;
            r[4].ud[0] = 0x1da2350;
            r[5].ud[0] = 1;
            if (call.callGuest(8, 0x14da60, 0x22cbf0)) // ClsMes::Preset
                return;
        L22cbf0:
            r[5].ud[0] = 1;
            r[1].ud[0] = 0x1da0000;
            commonMenuMes2(call.ram).centerText = r[5].uw[0];
            r[1].ud[0] = 0x1da0000;
            commonMenuMes2(call.ram).maxCols = 0x19;
            r[1].ud[0] = 0x1da0000;
            commonMenuMes2(call.ram).maxRows = 4;
            r[2].ud[0] = 0x1da0000;
            r[4].ud[0] = 0x1da0b90;
            if (call.callGuest(8, 0x14da60, 0x22cc24)) // ClsMes::Preset
                return;
        L22cc24:
            r[3].ud[0] = 1;
            r[1].ud[0] = 0x1da0000;
            commonMenuMes1(call.ram).centerText = r[3].uw[0];
            goto L22ce80;
        L22cc38:
            r[2].ud[0] = 0x1da0000;
            r[4].ud[0] = 0x1da0b90;
            r[5].ud[0] = 1;
            if (call.callGuest(8, 0x14da60, 0x22cc4c)) // ClsMes::Preset
                return;
        L22cc4c:
            r[2].ud[0] = 0x1da0000;
            r[4].ud[0] = 0x1da2350;
            r[5].ud[0] = 1;
            if (call.callGuest(8, 0x14da60, 0x22cc60)) // ClsMes::Preset
                return;
        L22cc60:
            r[2].ud[0] = 0x1da0000;
            r[4].ud[0] = 0x1da3b10;
            r[5] = {};
            if (call.callGuest(8, 0x14da60, 0x22cc74)) // ClsMes::Preset
                return;
        L22cc74:
            r[2].ud[0] = 0x1da0000;
            r[4].ud[0] = 0x1da52d0;
            r[5].ud[0] = 1;
            if (call.callGuest(8, 0x14da60, 0x22cc88)) // ClsMes::Preset
                return;
        L22cc88:
            r[1].ud[0] = 0x1da0000;
            commonMenuMes1(call.ram).maxCols = 0xf;
            r[4].ud[0] = 3;
            r[1].ud[0] = 0x1da0000;
            commonMenuMes1(call.ram).maxRows = r[4].uw[0];
            r[1].ud[0] = 0x1da0000;
            commonMenuMes2(call.ram).fitToText = 0;
            r[3].ud[0] = 1;
            r[1].ud[0] = 0x1da0000;
            commonMenuMes2(call.ram).numberSigned = r[3].uw[0];
            r[1].ud[0] = 0x1da0000;
            commonMenuMes2(call.ram).numberZero = 0;
            r[2].ud[0] = 0x1e;
            r[1].ud[0] = 0x1da0000;
            commonMenuMes3(call.ram).maxCols = r[2].uw[0];
            r[1].ud[0] = 0x1da0000;
            commonMenuMes3(call.ram).maxRows = r[4].uw[0];
            r[1].ud[0] = 0x1da0000;
            commonMenuMes3(call.ram).endCursor = r[3].uw[0];
            f[0] = gpWord(call, -0x7f80);
            r[1].ud[0] = 0x1da0000;
            commonMenuMes3(call.ram).fadeStep = f[0];
            r[1].ud[0] = 0x1da0000;
            atoraNameMes(call.ram).fitToText = r[3].uw[0];
            r[1].ud[0] = 0x1da0000;
            atoraNameMes(call.ram).maxRows = r[3].uw[0];
            if (call.callGuest(8, 0x22ba00, 0x22ccfc)) // GetMenuLangFlag
                return;
        L22ccfc:
            r[3].ud[0] = 1;
            if (r[2].ud[0] != r[3].ud[0])
            {
                if (r[2].ud[0] != 0)
                {
                    goto L22cd38;
                }
                r[1].ud[0] = 0x1da0000;
                commonMenuMes3(call.ram).cellW = 0x10;
                r[3].ud[0] = 0x16;
                r[1].ud[0] = 0x1da0000;
                commonMenuMes3(call.ram).cellH = r[3].uw[0];
                goto L22ce80;
            }
        L22cd38:
            r[1].ud[0] = 0x1da0000;
            commonMenuMes3(call.ram).glyphWidthMode = 0;
            r[1].ud[0] = 0x1da0000;
            commonMenuMes3(call.ram).cellW = 0xc;
            r[3].ud[0] = 0x14;
            r[1].ud[0] = 0x1da0000;
            commonMenuMes3(call.ram).cellH = r[3].uw[0];
            goto L22ce80;
        L22cd60:
            r[2].ud[0] = 0x1da0000;
            r[4].ud[0] = 0x1da2350;
            r[5].ud[0] = 1;
            if (call.callGuest(8, 0x14da60, 0x22cd74)) // ClsMes::Preset
                return;
        L22cd74:
            r[2].ud[0] = 0x1da0000;
            r[4].ud[0] = 0x1da3b10;
            r[5].ud[0] = 1;
            if (call.callGuest(8, 0x14da60, 0x22cd88)) // ClsMes::Preset
                return;
        L22cd88:
            r[2].ud[0] = 0x1da0000;
            r[4].ud[0] = 0x1da52d0;
            r[5].ud[0] = 1;
            if (call.callGuest(8, 0x14da60, 0x22cd9c)) // ClsMes::Preset
                return;
        L22cd9c:
            r[3].ud[0] = 4;
            r[1].ud[0] = 0x1da0000;
            commonMenuMes2(call.ram).frameStyle = r[3].uw[0];
            r[1].ud[0] = 0x1da0000;
            commonMenuMes3(call.ram).frameStyle = r[3].uw[0];
            r[1].ud[0] = 0x1da0000;
            atoraNameMes(call.ram).frameStyle = r[3].uw[0];
            r[1].ud[0] = 0x1da0000;
            commonMenuMes2(call.ram).maxRows = 3;
            r[1].ud[0] = 0x1da0000;
            commonMenuMes3(call.ram).maxRows = 2;
            r[3].ud[0] = 1;
            r[1].ud[0] = 0x1da0000;
            atoraNameMes(call.ram).maxRows = r[3].uw[0];
            goto L22ce80;
        L22cde4:
            r[2].ud[0] = 0x1da0000;
            r[4].ud[0] = 0x1da52d0;
            r[5].ud[0] = 4;
            if (call.callGuest(8, 0x14da60, 0x22cdf8)) // ClsMes::Preset
                return;
        L22cdf8:
            r[3].ud[0] = 1;
            r[1].ud[0] = 0x1da0000;
            atoraNameMes(call.ram).maxRows = r[3].uw[0];
            goto L22ce80;
        L22ce0c:
            r[2].ud[0] = 0x1da0000;
            r[4].ud[0] = 0x1da2350;
            r[5].ud[0] = 1;
            if (call.callGuest(8, 0x14da60, 0x22ce20)) // ClsMes::Preset
                return;
        L22ce20:
            r[2].ud[0] = 0x1da0000;
            r[4].ud[0] = 0x1da3b10;
            r[5].ud[0] = 4;
            if (call.callGuest(8, 0x14da60, 0x22ce34)) // ClsMes::Preset
                return;
        L22ce34:
            r[3].ud[0] = 1;
            r[1].ud[0] = 0x1da0000;
            commonMenuMes3(call.ram).maxRows = r[3].uw[0];
            goto L22ce80;
        L22ce48:
            r[2].ud[0] = 0x1da0000;
            r[4].ud[0] = 0x1da2350;
            r[5].ud[0] = 1;
            if (call.callGuest(8, 0x14da60, 0x22ce5c)) // ClsMes::Preset
                return;
        L22ce5c:
            r[1].ud[0] = 0x1da0000;
            commonMenuMes2(call.ram).cellW = 0xc;
            r[1].ud[0] = 0x1da0000;
            commonMenuMes2(call.ram).maxRows = 2;
            r[3].ud[0] = 0xf;
            r[1].ud[0] = 0x1da0000;
            commonMenuMes2(call.ram).maxCols = r[3].uw[0];
        }
    L22ce80:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x22c140, 0x22c224, 0x22c270, 0x22c2a4, 0x22c324, 0x22c3e8, 0x22c434, 0x22c468, 0x22c4e8, 0x22c5ac,
               0x22c5f8, 0x22c62c, 0x22c6ac, 0x22c770, 0x22c7bc, 0x22c7f0, 0x22c870, 0x22c8e0, 0x22c8f4, 0x22c908,
               0x22c91c, 0x22c930, 0x22c944, 0x22c958, 0x22c96c, 0x22c998, 0x22cb60, 0x22cbdc, 0x22cc38, 0x22cd60,
               0x22cde4, 0x22ce0c, 0x22ce80, 0x22ce48, 0x22cb74, 0x22cb88, 0x22cb9c, 0x22cbb0, 0x22cbf0, 0x22cc24,
               0x22cc4c, 0x22cc60, 0x22cc74, 0x22cc88, 0x22ccfc, 0x22cd74, 0x22cd88, 0x22cd9c, 0x22cdf8, 0x22ce20,
               0x22ce34, 0x22ce5c);

    // int DngWeaponEquipModelBuild(int, int, ...): the equipped weapon's model built for the menu.
    DC_ROUTINE(0x20dd60, "DngWeaponEquipModelBuild__FiiP1", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x20dd8c: goto L20dd8c;
        case 0x20dd98: goto L20dd98;
        case 0x20dda8: goto L20dda8;
        case 0x20ddf0: goto L20ddf0;
        case 0x20de00: goto L20de00;
        case 0x20de44: goto L20de44;
        case 0x20de50: goto L20de50;
        default: break;
        }
        call.open(0x50, saves);
        r[18] = r[4];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        if (call.callGuest(8, 0x133700, 0x20dd8c)) // CTextureManager::DeleteTextureBlock
            return;
    L20dd8c:
        r[4] = {};
        if (call.callGuest(8, 0x20d3b0, 0x20dd98)) // GetMenuWeaponModelData
            return;
    L20dd98:
        r[16] = r[2];
        r[4].ud[0] = 1;
        if (call.callGuest(8, 0x20d3b0, 0x20dda8)) // GetMenuWeaponModelData
            return;
    L20dda8:
        r[17] = r[2];
        r[19] = {};
        r[3].ud[0] = sx(world().dunStatus);
        if (r[3].ud[0] != 0)
        {
            r[2].ud[0] = 0xaa8;
            r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[18].uw[0], r[2].uw[0]);
            r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_ELEMENT(CDngStatusData, weaponSlots, call.ram, (r[18].uw[0] + r[3].uw[0]) + 0x4340)));
            r[2].ud[0] = sx((((r[3].uw[0] << 5) - r[3].uw[0]) << 3) + r[4].uw[0]);
            r[19].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(WeaponHave, weaponId, call.ram, r[2].uw[0] + 0x450c)));
            r[4] = r[18];
            if (call.callGuest(8, 0x1f3da0, 0x20ddf0)) // GetDefaultWeaponNo
                return;
        L20ddf0:
            r[19].ud[0] = sx(r[19].uw[0] - r[2].uw[0]);
        }
        r[4] = r[19];
        if (call.callGuest(8, 0x20d3b0, 0x20de00)) // GetMenuWeaponModelData
            return;
    L20de00:
        if (r[2].ud[0] == 0)
        {
            r[2] = r[17];
        }
        else
        {
            r[3].ud[0] = sx(DC_FIELD(MenuWeaponModelSlot, model, call.ram, r[2].uw[0]));
            if (r[3].ud[0] == 0)
            {
                r[3].ud[0] = sx(DC_FIELD(MenuWeaponModelSlot, model, call.ram, r[17].uw[0]));
                DC_FIELD(MenuWeaponModelSlot, model, call.ram, r[2].uw[0]) = r[3].uw[0];
            }
        }
        r[4].ud[0] = sx(DC_FIELD(MenuWeaponModelSlot, model, call.ram, r[16].uw[0]));
        r[5].ud[0] = sx(DC_FIELD(MenuWeaponModelSlot, model, call.ram, r[17].uw[0]));
        r[6].ud[0] = sx(DC_FIELD(MenuWeaponModelSlot, model, call.ram, r[2].uw[0]));
        r[7] = r[18];
        r[8].ud[0] = 1;
        if (call.callGuest(8, 0x1db9840, 0x20de44)) // LoadWeapon2
            return;
    L20de44:
        r[4].ud[0] = 1;
        if (call.callGuest(8, 0x20d170, 0x20de50)) // MenuWeaponEffectSet
            return;
    L20de50:
        r[2].ud[0] = 1;
        call.close(0x50, saves);
    }
    DC_RESUMES(0x20dd60, 0x20dd8c, 0x20dd98, 0x20dda8, 0x20ddf0, 0x20de00, 0x20de44, 0x20de50);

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
    DC_ROUTINE(0x22cf20, "DrawMenu2DSprite__FP8CTexture8CRect<i>8CRect<i>i", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x22cf58: goto L22cf58;
        case 0x22cf74: goto L22cf74;
        default: break;
        }
        call.open(0x50, saves);
        r[17] = r[4];
        r[16] = r[7];
        r[3].ud[0] = sx(call.sp() + 0x30);
        lq(call.ram, r[5].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        r[3].ud[0] = sx(call.sp() + 0x40);
        lq(call.ram, r[6].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        if (call.callGuest(8, 0x12e280, 0x22cf58)) // GetVif1Packet
            return;
    L22cf58:
        r[8].ud[0] = r[16].ud[0] & 0xff;
        r[4] = r[2];
        r[5] = r[17];
        r[6].ud[0] = sx(call.sp() + 0x30);
        r[7].ud[0] = sx(call.sp() + 0x40);
        if (call.callGuest(8, 0x15c310, 0x22cf74)) // set2DSprite
            return;
    L22cf74:
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x22cf20, 0x22cf58, 0x22cf74);

    // void DrawMenu2DSprite(CTexture *, CRect<int>, CRect<int>, unsigned char, unsigned char, unsigned char, int): a
    // menu sprite (its colour).
    DC_ROUTINE(0x22cf90, "DrawMenu2DSprite__FP8CTexture8CRect<i>8CRect<i>UcUcUci", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x22cfe0: goto L22cfe0;
        case 0x22d008: goto L22d008;
        default: break;
        }
        call.open(0x80, saves);
        r[20] = r[4];
        r[19] = r[7];
        r[18] = r[8];
        r[17] = r[9];
        r[16] = r[10];
        r[3].ud[0] = sx(call.sp() + 0x60);
        lq(call.ram, r[5].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        r[3].ud[0] = sx(call.sp() + 0x70);
        lq(call.ram, r[6].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        if (call.callGuest(8, 0x12e280, 0x22cfe0)) // GetVif1Packet
            return;
    L22cfe0:
        r[11].ud[0] = r[16].ud[0] & 0xff;
        r[4] = r[2];
        r[5] = r[20];
        r[6].ud[0] = sx(call.sp() + 0x60);
        r[7].ud[0] = sx(call.sp() + 0x70);
        r[8] = r[19];
        r[9] = r[18];
        r[10] = r[17];
        if (call.callGuest(8, 0x15c630, 0x22d008)) // set2DSprite
            return;
    L22d008:
    out:
        call.close(0x80, saves);
    }
    DC_RESUMES(0x22cf90, 0x22cfe0, 0x22d008);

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
    DC_ROUTINE(0x22dfa0, "DrawMainMenuIcon__Fiiiiii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x70}, {22, 0x60}, {21, 0x50}, {20, 0x40},
                                                                    {19, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x22e004: goto L22e004;
        case 0x22e020: goto L22e020;
        case 0x22e09c: goto L22e09c;
        case 0x22e0c4: goto L22e0c4;
        case 0x22e128: goto L22e128;
        case 0x22e150: goto L22e150;
        default: break;
        }
        call.open(0xd0, saves);
        r[21] = r[4];
        r[20] = r[5];
        r[19] = r[6];
        r[18] = r[7];
        r[17] = r[8];
        r[22] = r[9];
        r[2].ud[0] = sx(world().stayTexture);
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = 0x29f1b0;
            r[6].ud[0] = sx(0xffffffff);
            if (call.callGuest(8, 0x1312d0, 0x22e004)) // CTextureManager::GetTexture
                return;
        L22e004:
            world().stayTexture = r[2].uw[0];
            r[3].ud[0] = sx(world().stayTexture);
            if (r[3].ud[0] == 0)
                goto L22e150;
        }
        r[4] = r[19];
        if (call.callGuest(8, 0x22df40, 0x22e020)) // GetMenuIconInfo
            return;
    L22e020:
        r[16] = r[2];
        if (r[16].ud[0] != 0)
        {
            r[4].ud[0] = sx(DC_FIELD(MenuIconInfo, frameU, call.ram, r[16].uw[0]));
            r[5].ud[0] = sx(DC_FIELD(MenuIconInfo, frameV, call.ram, r[16].uw[0]));
            dword(call, call.sp() + 0xc8) = dword(call, call.gpRelative(-0x7648));
            r[2].ud[0] = sx((r[18].uw[0] << 2) + call.sp());
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(DrawMainMenuIconFrame, iconSizes[0].w, call.ram, r[2].uw[0] + 0xc8)));
            r[6].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(DrawMainMenuIconFrame, iconSizes[0].h, call.ram, r[2].uw[0] + 0xca)));
            if (r[18].ud[0] != 0)
            {
                r[4].ud[0] = sx(DC_FIELD(MenuIconInfo, frameSelU, call.ram, r[16].uw[0]));
                r[5].ud[0] = sx(DC_FIELD(MenuIconInfo, frameSelV, call.ram, r[16].uw[0]));
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(MenuIconInfo, selectedIcon, call.ram, r[16].uw[0])));
                if (r[19].ud[0] == r[2].ud[0])
                {
                    r[3].ud[0] = 0x38;
                }
            }
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x90) = r[4].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x94) = r[5].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x98) = r[3].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x9c) = r[6].uw[0];
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x80) = r[21].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x84) = r[20].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x88) = r[3].uw[0];
            r[2].ud[0] = sx(r[6].uw[0] - 0x1);
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x8c) = r[2].uw[0];
            if (call.callGuest(8, 0x12e280, 0x22e09c)) // GetVif1Packet
                return;
        L22e09c:
            r[8].ud[0] = r[17].ud[0] & 0xff;
            r[9] = r[8];
            r[10] = r[8];
            r[11].ud[0] = r[22].ud[0] & 0xff;
            r[4] = r[2];
            r[5].ud[0] = sx(world().stayTexture);
            r[6].ud[0] = sx(call.sp() + 0x80);
            r[7].ud[0] = sx(call.sp() + 0x90);
            if (call.callGuest(8, 0x15c630, 0x22e0c4)) // set2DSprite
                return;
        L22e0c4:
            if (r[18].ud[0] != 0)
            {
                r[21].ud[0] = sx(r[21].uw[0] + 0x44);
                r[20].ud[0] = sx(r[20].uw[0] + 0x1);
            }
            else
            {
                r[21].ud[0] = sx(r[21].uw[0] + 0x40);
                r[20].ud[0] = sx(r[20].uw[0] - 0x1);
            }
            r[4].ud[0] = sx(DC_FIELD(MenuIconInfo, iconHeight, call.ram, r[16].uw[0]));
            r[3].ud[0] = sx(DC_FIELD(MenuIconInfo, iconWidth, call.ram, r[16].uw[0]));
            r[2].ud[0] = sx(DC_FIELD(MenuIconInfo, iconV, call.ram, r[16].uw[0]));
            r[5].ud[0] = sx(DC_FIELD(MenuIconInfo, iconU, call.ram, r[16].uw[0]));
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xb0) = r[5].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xb4) = r[2].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xb8) = r[3].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xbc) = r[4].uw[0];
            r[3].ud[0] = sx(DC_FIELD(MenuIconInfo, iconHeight, call.ram, r[16].uw[0]) - 0x1);
            r[2].ud[0] = sx(DC_FIELD(MenuIconInfo, iconWidth, call.ram, r[16].uw[0]));
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xa0) = r[21].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xa4) = r[20].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xa8) = r[2].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xac) = r[3].uw[0];
            if (call.callGuest(8, 0x12e280, 0x22e128)) // GetVif1Packet
                return;
        L22e128:
            r[8].ud[0] = r[17].ud[0] & 0xff;
            r[9] = r[8];
            r[10] = r[8];
            r[11].ud[0] = r[22].ud[0] & 0xff;
            r[4] = r[2];
            r[5].ud[0] = sx(world().stayTexture);
            r[6].ud[0] = sx(call.sp() + 0xa0);
            r[7].ud[0] = sx(call.sp() + 0xb0);
            if (call.callGuest(8, 0x15c630, 0x22e150)) // set2DSprite
                return;
        }
    L22e150:
    out:
        call.close(0xd0, saves);
    }
    DC_RESUMES(0x22dfa0, 0x22e004, 0x22e020, 0x22e09c, 0x22e0c4, 0x22e128, 0x22e150);

    // void MyMenuHelpWinDraw(int, int, int, int, int, int, int, CTexture *): the menus' help window's frame drawn by
    // sprites.
    DC_ROUTINE(0x152930, "MyMenuHelpWinDraw__FiiiiiiiP8CTexture", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
                                                                    {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1529a8: goto L1529a8;
        case 0x152a04: goto L152a04;
        case 0x152a50: goto L152a50;
        case 0x152aa0: goto L152aa0;
        case 0x152aec: goto L152aec;
        case 0x152b40: goto L152b40;
        case 0x152b90: goto L152b90;
        case 0x152be0: goto L152be0;
        case 0x152c30: goto L152c30;
        case 0x152c7c: goto L152c7c;
        default: break;
        }
        call.open(0x1c0, saves);
        r[21] = r[4];
        r[20] = r[5];
        r[16] = r[8];
        r[19] = r[9];
        r[18] = r[10];
        r[17] = r[11];
        r[1].ud[0] = sd(r[6].ud[0]) < 32 ? 1 : 0;
        r[23].ud[0] = sx(r[6].uw[0] - 0x20);
        if (r[1].ud[0] != 0) r[23].ud[0] = 0;
        r[1].ud[0] = sd(r[7].ud[0]) < 28 ? 1 : 0;
        r[22].ud[0] = sx(r[7].uw[0] - 0x1c);
        if (r[1].ud[0] != 0) r[22].ud[0] = 0;
        r[4] = {};
        if (call.callGuest(8, 0x15bc10, 0x1529a8)) // setbilinear
            return;
    L1529a8:
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xb0) = r[19].uw[0];
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xb4) = r[18].uw[0];
        r[3].ud[0] = 0x10;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xb8) = r[3].uw[0];
        r[2].ud[0] = 0xe;
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xbc) = r[2].uw[0];
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xa0) = r[21].uw[0];
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xa4) = r[20].uw[0];
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xa8) = r[3].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xac) = r[2].uw[0];
        r[3].ud[0] = sx((r[16].uw[0] << 2) + r[16].uw[0]);
        r[2].ud[0] = sx((r[3].uw[0] + (r[3].uw[0] << 2)) << 2);
        r[16].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 7));
        r[8].ud[0] = r[16].ud[0] & 0xff;
        r[4].ud[0] = 0;
        r[5] = r[17];
        r[6].ud[0] = sx(call.sp() + 0xa0);
        r[7].ud[0] = sx(call.sp() + 0xb0);
        if (call.callGuest(8, 0x15c310, 0x152a04)) // set2DSprite
            return;
    L152a04:
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xd0) = r[19].uw[0];
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xd4) = r[18].uw[0] + 0xe;
        r[3].ud[0] = 0x10;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xd8) = r[3].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xdc) = 0x24;
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xc0) = r[21].uw[0];
        r[2].ud[0] = sx(r[20].uw[0] + 0xe);
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xc4) = r[2].uw[0];
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xc8) = r[3].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xcc) = r[22].uw[0];
        r[8].ud[0] = r[16].ud[0] & 0xff;
        r[4].ud[0] = 0;
        r[5] = r[17];
        r[6].ud[0] = sx(call.sp() + 0xc0);
        r[7].ud[0] = sx(call.sp() + 0xd0);
        if (call.callGuest(8, 0x15c310, 0x152a50)) // set2DSprite
            return;
    L152a50:
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xf0) = r[19].uw[0];
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xf4) = r[18].uw[0] + 0x32;
        r[4].ud[0] = 0x10;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xf8) = r[4].uw[0];
        r[3].ud[0] = 0xe;
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xfc) = r[3].uw[0];
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xe0) = r[21].uw[0];
        r[2].ud[0] = sx(r[20].uw[0] + 0xe);
        r[30].ud[0] = sx(r[22].uw[0] + r[2].uw[0]);
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xe4) = r[30].uw[0];
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xe8) = r[4].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xec) = r[3].uw[0];
        r[8].ud[0] = r[16].ud[0] & 0xff;
        r[4].ud[0] = 0;
        r[5] = r[17];
        r[6].ud[0] = sx(call.sp() + 0xe0);
        r[7].ud[0] = sx(call.sp() + 0xf0);
        if (call.callGuest(8, 0x15c310, 0x152aa0)) // set2DSprite
            return;
    L152aa0:
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x110) = r[19].uw[0] + 0x10;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x114) = r[18].uw[0];
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x118) = 0x20;
        r[3].ud[0] = 0xe;
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x11c) = r[3].uw[0];
        r[2].ud[0] = sx(r[21].uw[0] + 0x10);
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x100) = r[2].uw[0];
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x104) = r[20].uw[0];
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x108) = r[23].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x10c) = r[3].uw[0];
        r[8].ud[0] = r[16].ud[0] & 0xff;
        r[4].ud[0] = 0;
        r[5] = r[17];
        r[6].ud[0] = sx(call.sp() + 0x100);
        r[7].ud[0] = sx(call.sp() + 0x110);
        if (call.callGuest(8, 0x15c310, 0x152aec)) // set2DSprite
            return;
    L152aec:
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x130) = r[19].uw[0] + 0x10;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x134) = r[18].uw[0] + 0xe;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x138) = 0x20;
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x13c) = 0x24;
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x120) = r[21].uw[0] + 0x10;
        r[2].ud[0] = sx(r[20].uw[0] + 0xe);
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x124) = r[2].uw[0];
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x128) = r[23].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x12c) = r[22].uw[0];
        r[8].ud[0] = r[16].ud[0] & 0xff;
        r[4].ud[0] = 0;
        r[5] = r[17];
        r[6].ud[0] = sx(call.sp() + 0x120);
        r[7].ud[0] = sx(call.sp() + 0x130);
        if (call.callGuest(8, 0x15c310, 0x152b40)) // set2DSprite
            return;
    L152b40:
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x150) = r[19].uw[0] + 0x10;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x154) = r[18].uw[0] + 0x32;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x158) = 0x20;
        r[3].ud[0] = 0xe;
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x15c) = r[3].uw[0];
        r[2].ud[0] = sx(r[21].uw[0] + 0x10);
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x140) = r[2].uw[0];
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x144) = r[30].uw[0];
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x148) = r[23].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x14c) = r[3].uw[0];
        r[8].ud[0] = r[16].ud[0] & 0xff;
        r[4].ud[0] = 0;
        r[5] = r[17];
        r[6].ud[0] = sx(call.sp() + 0x140);
        r[7].ud[0] = sx(call.sp() + 0x150);
        if (call.callGuest(8, 0x15c310, 0x152b90)) // set2DSprite
            return;
    L152b90:
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x170) = r[19].uw[0] + 0x30;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x174) = r[18].uw[0];
        r[4].ud[0] = 0x10;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x178) = r[4].uw[0];
        r[3].ud[0] = 0xe;
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x17c) = r[3].uw[0];
        r[2].ud[0] = sx(r[21].uw[0] + 0x10);
        r[21].ud[0] = sx(r[23].uw[0] + r[2].uw[0]);
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x160) = r[21].uw[0];
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x164) = r[20].uw[0];
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x168) = r[4].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x16c) = r[3].uw[0];
        r[8].ud[0] = r[16].ud[0] & 0xff;
        r[4].ud[0] = 0;
        r[5] = r[17];
        r[6].ud[0] = sx(call.sp() + 0x160);
        r[7].ud[0] = sx(call.sp() + 0x170);
        if (call.callGuest(8, 0x15c310, 0x152be0)) // set2DSprite
            return;
    L152be0:
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x190) = r[19].uw[0] + 0x30;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x194) = r[18].uw[0] + 0xe;
        r[3].ud[0] = 0x10;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x198) = r[3].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x19c) = 0x24;
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x180) = r[21].uw[0];
        r[2].ud[0] = sx(r[20].uw[0] + 0xe);
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x184) = r[2].uw[0];
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x188) = r[3].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x18c) = r[22].uw[0];
        r[8].ud[0] = r[16].ud[0] & 0xff;
        r[4].ud[0] = 0;
        r[5] = r[17];
        r[6].ud[0] = sx(call.sp() + 0x180);
        r[7].ud[0] = sx(call.sp() + 0x190);
        if (call.callGuest(8, 0x15c310, 0x152c30)) // set2DSprite
            return;
    L152c30:
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x1b0) = r[19].uw[0] + 0x30;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x1b4) = r[18].uw[0] + 0x32;
        r[3].ud[0] = 0x10;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x1b8) = r[3].uw[0];
        r[2].ud[0] = 0xe;
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x1bc) = r[2].uw[0];
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x1a0) = r[21].uw[0];
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x1a4) = r[30].uw[0];
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x1a8) = r[3].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x1ac) = r[2].uw[0];
        r[8].ud[0] = r[16].ud[0] & 0xff;
        r[4].ud[0] = 0;
        r[5] = r[17];
        r[6].ud[0] = sx(call.sp() + 0x1a0);
        r[7].ud[0] = sx(call.sp() + 0x1b0);
        if (call.callGuest(8, 0x15c310, 0x152c7c)) // set2DSprite
            return;
    L152c7c:
    out:
        call.close(0x1c0, saves);
    }
    DC_RESUMES(0x152930, 0x1529a8, 0x152a04, 0x152a50, 0x152aa0, 0x152aec, 0x152b40, 0x152b90, 0x152be0, 0x152c30,
               0x152c7c);

    // void BattleMenuDraw(): the menu drawn by its mode: the main page and every sub-menu (items, weapons, the Atla,
    // options, save, the manual, characters), its fade.
    DC_ROUTINE(0x1f61e0, "BattleMenuDraw__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1f61fc: goto L1f61fc;
        case 0x1f620c: goto L1f620c;
        case 0x1f622c: goto L1f622c;
        case 0x1f6234: goto L1f6234;
        case 0x1f6240: goto L1f6240;
        case 0x1f624c: goto L1f624c;
        case 0x1f6268: goto L1f6268;
        case 0x1f6294: goto L1f6294;
        case 0x1f6384: goto L1f6384;
        case 0x1f63c4: goto L1f63c4;
        case 0x1f6400: goto L1f6400;
        case 0x1f642c: goto L1f642c;
        case 0x1f645c: goto L1f645c;
        case 0x1f644c: goto L1f644c;
        case 0x1f643c: goto L1f643c;
        case 0x1f646c: goto L1f646c;
        case 0x1f647c: goto L1f647c;
        case 0x1f648c: goto L1f648c;
        case 0x1f649c: goto L1f649c;
        case 0x1f64ac: goto L1f64ac;
        case 0x1f64b4: goto L1f64b4;
        case 0x1f6434: goto L1f6434;
        case 0x1f6444: goto L1f6444;
        case 0x1f6454: goto L1f6454;
        case 0x1f6464: goto L1f6464;
        case 0x1f6474: goto L1f6474;
        case 0x1f6484: goto L1f6484;
        case 0x1f6494: goto L1f6494;
        case 0x1f64a4: goto L1f64a4;
        case 0x1f64e8: goto L1f64e8;
        case 0x1f656c: goto L1f656c;
        case 0x1f657c: goto L1f657c;
        case 0x1f6598: goto L1f6598;
        case 0x1f65a8: goto L1f65a8;
        case 0x1f65b8: goto L1f65b8;
        case 0x1f65d0: goto L1f65d0;
        case 0x1f65f0: goto L1f65f0;
        case 0x1f6630: goto L1f6630;
        case 0x1f6640: goto L1f6640;
        case 0x1f664c: goto L1f664c;
        case 0x1f6658: goto L1f6658;
        case 0x1f666c: goto L1f666c;
        case 0x1f6690: goto L1f6690;
        case 0x1f66a0: goto L1f66a0;
        case 0x1f66a8: goto L1f66a8;
        case 0x1f66e0: goto L1f66e0;
        case 0x1f66fc: goto L1f66fc;
        case 0x1f6708: goto L1f6708;
        default: break;
        }
        call.open(0x90, saves);
        r[4] = {};
        if (call.callGuest(8, 0x15bc10, 0x1f61fc)) // setbilinear
            return;
    L1f61fc:
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = 0x1da08d0;
        if (call.callGuest(8, 0x22bdf0, 0x1f620c)) // MenuWorldTrans
            return;
    L1f620c:
        goto L1f6240;
        r[3].ud[0] = 0x240000;
        r[5].ud[0] = 0x246100;
        r[4] = r[2];
        r[6] = {};
        if (call.callGuest(8, 0x120d70, 0x1f622c)) // sceVif1PkCall
            return;
    L1f622c:
        if (call.callGuest(8, 0x12e280, 0x1f6234)) // GetVif1Packet
            return;
    L1f6234:
        r[4] = r[2];
        if (call.callGuest(8, 0x120c28, 0x1f6240)) // sceVif1PkTerminate
            return;
    L1f6240:
        r[4].ud[0] = sx(world().battleMenuReadBlock);
        if (call.callGuest(8, 0x22d0e0, 0x1f624c)) // MenuTextureReload
            return;
    L1f624c:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29d4e8;
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x1f6268)) // CTextureManager::GetTexture
            return;
    L1f6268:
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexture, group, call.ram, r[2].uw[0])));
        DC_MEMBER(CTexture, group, call.ram, call.sp() + 0x30) = static_cast<uint16_t>(r[3].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexture, width, call.ram, r[2].uw[0])));
        DC_MEMBER(CTexture, width, call.ram, call.sp() + 0x32) = static_cast<uint16_t>(r[3].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexture, height, call.ram, r[2].uw[0])));
        DC_MEMBER(CTexture, height, call.ram, call.sp() + 0x34) = static_cast<uint16_t>(r[3].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexture, kind, call.ram, r[2].uw[0])));
        DC_MEMBER(CTexture, kind, call.ram, call.sp() + 0x36) = static_cast<uint16_t>(r[3].uw[0]);
        r[9].ud[0] = sx(r[2].uw[0] + 0x8);
        r[8].ud[0] = sx(call.sp() + 0x38);
        r[7].ud[0] = 4;
        for (;;)
        {
        L1f6294:
            r[6].ud[0] = sx(word(call, r[9].uw[0]));
            r[3].ud[0] = sx(word(call, r[9].uw[0] + 0x4));
            r[9].ud[0] = sx(r[9].uw[0] + 0x8);
            r[7].ud[0] = sx(r[7].uw[0] - 0x1);
            word(call, r[8].uw[0]) = r[6].uw[0];
            word(call, r[8].uw[0] + 0x4) = r[3].uw[0];
            r[8].ud[0] = sx(r[8].uw[0] + 0x8);
            if (sd(r[7].ud[0]) <= 0)
                break;
            if (call.checkpoint(32, 0x1f6294))
                return;
        }
        r[7].ud[0] = sx(call.sp() + 0x58);
        DC_MEMBER(CTexture, tex0, call.ram, r[7].uw[0]) = DC_FIELD(CTexture, tex0, call.ram, r[2].uw[0]);
        DC_MEMBER(CTexture, tex1, call.ram, call.sp() + 0x60) = DC_FIELD(CTexture, tex1, call.ram, r[2].uw[0]);
        r[3].ud[0] = sx(call.sp() + 0x68);
        f[3] = DC_FIELD(CTexture, pixels, call.ram, r[2].uw[0]);
        f[2] = DC_FIELD(CTexture, pixels1, call.ram, r[2].uw[0]);
        f[1] = DC_FIELD(CTexture, pixels2, call.ram, r[2].uw[0]);
        f[0] = DC_FIELD(CTexture, pixels3, call.ram, r[2].uw[0]);
        DC_MEMBER(CTexture, pixels, call.ram, r[3].uw[0]) = f[3];
        DC_MEMBER(CTexture, pixels1, call.ram, r[3].uw[0] + 0x4) = f[2];
        DC_MEMBER(CTexture, pixels2, call.ram, r[3].uw[0] + 0x8) = f[1];
        DC_MEMBER(CTexture, pixels3, call.ram, r[3].uw[0] + 0xc) = f[0];
        DC_MEMBER(CTexture, palette, call.ram, call.sp() + 0x78) = DC_FIELD(CTexture, palette, call.ram, r[2].uw[0]);
        DC_MEMBER(CTexture, preSwizzled, call.ram, call.sp() + 0x7c) = DC_FIELD(CTexture, preSwizzled, call.ram, r[2].uw[0]);
        r[3].ud[0] = sx(call.sp() + 0x30);
        if (r[3].ud[0] != 0)
        {
            r[6].ud[0] = byte(call, r[7].uw[0] + 0x4);
            r[2].ud[0] = 0 & 0x1;
            r[3].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = (r[6].ud[0] & sx(0xfffffffb)) | r[3].ud[0];
            byte(call, r[7].uw[0] + 0x4) = static_cast<uint8_t>(r[2].uw[0]);
        }
        else
        {
            goto L1f6708;
        }
        r[2].ud[0] = 0x40;
        r[6].ud[0] = sx(world().battleMenuFlag);
        r[3].ud[0] = 0x1c;
        if (r[6].ud[0] == r[3].ud[0])
            goto L1f639c;
        r[3].ud[0] = sx(0xffffffff);
        if (r[6].ud[0] != r[3].ud[0])
        {
        }
        else
        {
            f[2] = 0x43000000;
            r[2].ud[0] = 0x40800000;
            f[1] = r[2].uw[0];
            f[0] = bozo::fmul(call.ctx, f[1], world().battleEffectCount);
            f[12] = bozo::fsub(call.ctx, f[2], f[0]);
            if (call.callGuest(8, 0x1110b0, 0x1f6384)) // fptosi
                return;
        L1f6384:
            r[1].ud[0] = sd(r[2].ud[0]) < 64 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = 0x40;
                goto L1f63d4;
            L1f639c:
                f[2] = bozo::ps2f::fromInt(r[2].uw[0]);
                r[2].ud[0] = 0x40800000;
                f[1] = r[2].uw[0];
                f[0] = bozo::fmul(call.ctx, f[1], world().battleEffectCount);
                f[12] = bozo::fadd(call.ctx, f[2], f[0]);
                if (call.callGuest(8, 0x1110b0, 0x1f63c4)) // fptosi
                    return;
            L1f63c4:
                r[1].ud[0] = sd(r[2].ud[0]) < 129 ? 1 : 0;
                if (r[1].ud[0] == 0)
                {
                    r[2].ud[0] = 0x80;
                }
            }
        }
    L1f63d4:
        r[7].ud[0] = r[2].ud[0] & 0xff;
        r[8] = r[7];
        r[9] = r[7];
        r[4].ud[0] = sx(call.sp() + 0x30);
        r[2].ud[0] = 0x1da0000;
        r[5].ud[0] = 0x1da6a90;
        r[2].ud[0] = 0x1da0000;
        r[6].ud[0] = 0x1da6a90;
        r[10].ud[0] = 0x80;
        if (call.callGuest(8, 0x22cf90, 0x1f6400)) // DrawMenu2DSprite
            return;
    L1f6400:
        r[4].ud[0] = sx(world().battleMenuFlag);
        r[1].ud[0] = r[4].ud[0] < 0x1b ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[3].ud[0] = 0x29d630;
            r[2].ud[0] = sx(word(call, (r[4].uw[0] << 2) + r[3].uw[0]));
            {
                const uint32_t target = r[2].uw[0];
                if (call.checkpoint(8, target))
                    return;
                if (call.jump(target))
                    return;
                switch (target)
                {
                case 0x1f642c: goto L1f642c;
                case 0x1f645c: goto L1f645c;
                case 0x1f644c: goto L1f644c;
                case 0x1f643c: goto L1f643c;
                case 0x1f646c: goto L1f646c;
                case 0x1f647c: goto L1f647c;
                case 0x1f648c: goto L1f648c;
                case 0x1f649c: goto L1f649c;
                case 0x1f64ac: goto L1f64ac;
                case 0x1f64b4: goto L1f64b4;
                default: break;
                }
                call.tailCall(target); // none of the cases: dispatched (bozo_call_indirect)
                return;
            }
        L1f642c:
            if (call.callGuest(8, 0x1f4560, 0x1f6434)) // DrawBattleMain
                return;
        L1f6434:
            goto L1f64b4;
        L1f643c:
            if (call.callGuest(8, 0x1f7e30, 0x1f6444)) // DrawCharaSelect
                return;
        L1f6444:
            goto L1f64b4;
        L1f644c:
            if (call.callGuest(8, 0x200c80, 0x1f6454)) // WeaponMenuDraw
                return;
        L1f6454:
            goto L1f64b4;
        L1f645c:
            if (call.callGuest(8, 0x2059b0, 0x1f6464)) // ItemMenuModeDraw
                return;
        L1f6464:
            goto L1f64b4;
        L1f646c:
            if (call.callGuest(8, 0x1f5810, 0x1f6474)) // DrawBtlAtoraSelect
                return;
        L1f6474:
            goto L1f64b4;
        L1f647c:
            if (call.callGuest(8, 0x208ff0, 0x1f6484)) // DrawMenuMove
                return;
        L1f6484:
            goto L1f64b4;
        L1f648c:
            if (call.callGuest(8, 0x1f5830, 0x1f6494)) // BtlDrawOption
                return;
        L1f6494:
            goto L1f64b4;
        L1f649c:
            if (call.callGuest(8, 0x1f5860, 0x1f64a4)) // BtlDrawSave
                return;
        L1f64a4:
            goto L1f64b4;
        L1f64ac:
            if (call.callGuest(8, 0x20b190, 0x1f64b4)) // BattleManualDraw
                return;
        }
    L1f64b4:
        world().cursorVibeCnt = world().cursorVibeCnt + 0x1;
        r[3].ud[0] = sx(world().cursorVibeCnt);
        r[2].ud[0] = 0x405f0000;
        r[2].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0] | 0x7e00) ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            world().cursorVibeCnt = 0;
        }
        r[4].ud[0] = world().battleHelpOn;
        if (call.callGuest(8, 0x1f6150, 0x1f64e8)) // BtlMenuDrawSpecialFlag
            return;
    L1f64e8:
        r[16] = r[2];
        r[2].ud[0] = sx(world().battleMenuReadEnd);
        if (r[2].ud[0] != 0)
        {
            r[3].ud[0] = sx(world().battleMenuFlag);
            r[2].ud[0] = 0x1c;
            if (r[3].ud[0] != r[2].ud[0])
            {
                goto L1f6534;
            }
            world().battleHelpAlpha = world().battleHelpAlpha - 0x8;
            r[2].ud[0] = sx(world().battleHelpAlpha);
            if (sd(r[2].ud[0]) < 0)
            {
                world().battleHelpAlpha = 0;
                goto L1f6558;
            L1f6534:
                world().battleHelpAlpha = world().battleHelpAlpha + 0x9;
                r[2].ud[0] = sx(world().battleHelpAlpha);
                r[1].ud[0] = sd(r[2].ud[0]) < 129 ? 1 : 0;
                if (r[1].ud[0] == 0)
                {
                    r[2].ud[0] = 0x80;
                    world().battleHelpAlpha = r[2].uw[0];
                }
            }
        L1f6558:
            if (r[16].ud[0] != 0)
            {
                f[12] = gpWord(call, -0x6ac0);
                if (call.callGuest(8, 0x1110b0, 0x1f656c)) // fptosi
                    return;
            L1f656c:
                r[17] = r[2];
                f[12] = gpWord(call, -0x6abc);
                if (call.callGuest(8, 0x1110b0, 0x1f657c)) // fptosi
                    return;
            L1f657c:
                r[4] = r[17];
                r[5] = r[2];
                f[12] = gpWord(call, -0x6ab0);
                f[13] = gpWord(call, -0x6aac);
                r[6].ud[0] = sx(world().battleHelpAlpha);
                if (call.callGuest(8, 0x217a60, 0x1f6598)) // MenuHelpWinDraw
                    return;
            }
        }
    L1f6598:
        r[1].ud[0] = 0x1da0000;
        r[4].ud[0] = sx(commonMenuMes2(call.ram).fontTexture);
        if (call.callGuest(8, 0x22d0e0, 0x1f65a8)) // MenuTextureReload
            return;
    L1f65a8:
        r[4].ud[0] = sx(call.sp() + 0x88);
        r[5].ud[0] = sx(call.sp() + 0x8c);
        if (call.callGuest(8, 0x22e3c0, 0x1f65b8)) // GetMainMenuRightHelpMsgLangOffset
            return;
    L1f65b8:
        f[1] = gpWord(call, -0x6ac0);
        f[0] = bozo::ps2f::fromInt(word(call, call.sp() + 0x88));
        f[12] = bozo::fadd(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x1f65d0)) // fptosi
            return;
    L1f65d0:
        r[1].ud[0] = 0x1da0000;
        commonMenuMes2(call.ram).x = r[2].uw[0];
        f[1] = gpWord(call, -0x6abc);
        f[0] = bozo::ps2f::fromInt(word(call, call.sp() + 0x8c));
        f[12] = bozo::fadd(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x1f65f0)) // fptosi
            return;
    L1f65f0:
        r[1].ud[0] = 0x1da0000;
        commonMenuMes2(call.ram).y = r[2].uw[0];
        r[2].ud[0] = sx(world().battleMenuReadEnd);
        if (r[2].ud[0] != 0)
        {
            if (r[16].ud[0] != 0)
            {
                r[1].ud[0] = 0x1da0000;
                commonMenuMes2(call.ram).fitToText = 0;
                r[1].ud[0] = 0x1da0000;
                commonMenuMes2(call.ram).alpha = world().battleHelpAlpha;
                r[2].ud[0] = 0x1da0000;
                r[4].ud[0] = 0x1da2350;
                if (call.callGuest(8, 0x14dd90, 0x1f6630)) // ClsMes::Step
                    return;
            L1f6630:
                r[2].ud[0] = 0x1da0000;
                r[4].ud[0] = 0x1da2350;
                if (call.callGuest(8, 0x153310, 0x1f6640)) // ClsMes::DrawMesWin
                    return;
            }
        }
    L1f6640:
        r[4] = {};
        if (call.callGuest(8, 0x15bc10, 0x1f664c)) // setbilinear
            return;
    L1f664c:
        r[4].ud[0] = 1;
        if (call.callGuest(8, 0x1f6150, 0x1f6658)) // BtlMenuDrawSpecialFlag
            return;
    L1f6658:
        r[16] = r[2];
        if (r[16].ud[0] != 0)
        {
            if (call.callGuest(8, 0x1f4250, 0x1f666c)) // DrawBtlMenuBar
                return;
        }
    L1f666c:
        r[1].ud[0] = 0x1da0000;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(wepMenu(call.ram).screen));
        r[2].ud[0] = 5;
        if (r[3].ud[0] != r[2].ud[0])
        {
            r[2].ud[0] = 0x1db0000;
            r[4].ud[0] = 0x1daa8e0;
            if (call.callGuest(8, 0x237010, 0x1f6690)) // CWeaponLevelUp::Step
                return;
        L1f6690:
            r[2].ud[0] = 0x1db0000;
            r[4].ud[0] = 0x1daa8e0;
            if (call.callGuest(8, 0x237930, 0x1f66a0)) // CWeaponLevelUp::Draw
                return;
        }
    L1f66a0:
        if (call.callGuest(8, 0x1f3fd0, 0x1f66a8)) // GetInteriorOutFlag
            return;
    L1f66a8:
        if (r[2].ud[0] != 0)
        {
            world().battleEffectCount = bozo::fadd(call.ctx, world().battleEffectCount, 0x3f800000u);
            r[2].ud[0] = 0x40400000;
            f[1] = r[2].uw[0];
            f[0] = world().battleEffectCount;
            f[12] = bozo::fmul(call.ctx, f[1], f[0]);
            if (call.callGuest(8, 0x1110b0, 0x1f66e0)) // fptosi
                return;
        L1f66e0:
            r[1].ud[0] = sd(r[2].ud[0]) < 129 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[2].ud[0] = 0x80;
            }
            r[4] = r[2];
            if (call.callGuest(8, 0x22d280, 0x1f66fc)) // AllFadeForMenu
                return;
        }
    L1f66fc:
        r[4].ud[0] = 1;
        if (call.callGuest(8, 0x15bc10, 0x1f6708)) // setbilinear
            return;
    L1f6708:
    out:
        call.close(0x90, saves);
    }
    DC_RESUMES(0x1f61e0, 0x1f61fc, 0x1f620c, 0x1f622c, 0x1f6234, 0x1f6240, 0x1f624c, 0x1f6268, 0x1f6294, 0x1f6384,
               0x1f63c4, 0x1f6400, 0x1f642c, 0x1f645c, 0x1f644c, 0x1f643c, 0x1f646c, 0x1f647c, 0x1f648c, 0x1f649c,
               0x1f64ac, 0x1f64b4, 0x1f6434, 0x1f6444, 0x1f6454, 0x1f6464, 0x1f6474, 0x1f6484, 0x1f6494, 0x1f64a4,
               0x1f64e8, 0x1f656c, 0x1f657c, 0x1f6598, 0x1f65a8, 0x1f65b8, 0x1f65d0, 0x1f65f0, 0x1f6630, 0x1f6640,
               0x1f664c, 0x1f6658, 0x1f666c, 0x1f6690, 0x1f66a0, 0x1f66a8, 0x1f66e0, 0x1f66fc, 0x1f6708);

    // GetMenuIconPos(int, int *): a leaf (no calls).
    DC_ROUTINE(0x1f4110, "GetMenuIconPos__FiPi", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[6].ud[0] = sx(r[4].uw[0] + 0x1);
        r[7].ud[0] = sx((r[6].uw[0] << 4) + 0x50);
        r[3].ud[0] = sx(((r[4].uw[0] << 2) + r[4].uw[0]) << 3);
        r[8].ud[0] = sx(r[3].uw[0] + 0x36);
        r[1].ud[0] = sd(r[6].ud[0]) < 5 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[3].ud[0] = sx(((r[4].uw[0] - 0x4) << 5) + 0x10);
            r[7].ud[0] = sx(r[7].uw[0] - r[3].uw[0]);
        }
        DC_FIELD(IntVector, x, call.ram, r[5].uw[0]) = r[7].uw[0];
        DC_FIELD(IntVector, y, call.ram, r[5].uw[0]) = r[8].uw[0];
        return;
    }

    // DrawBtlAtoraSelect(): it calls DrawMenuAtoraSelect.
    DC_ROUTINE(0x1f5810, "DrawBtlAtoraSelect__Fv", calls, v0)
    {
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1f5820: goto L1f5820;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x21aa80, 0x1f5820)) // DrawMenuAtoraSelect
            return;
    L1f5820:
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1f5810, 0x1f5820);

    // BtlDrawOption(): it calls DrawMenuOption, setbilinear.
    DC_ROUTINE(0x1f5830, "BtlDrawOption__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1f5840: goto L1f5840;
        case 0x1f584c: goto L1f584c;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x21f2b0, 0x1f5840)) // DrawMenuOption
            return;
    L1f5840:
        r[4] = {};
        if (call.callGuest(8, 0x15bc10, 0x1f584c)) // setbilinear
            return;
    L1f584c:
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1f5830, 0x1f5840, 0x1f584c);

    // BtlDrawSave(): it calls DrawMenuSave, setbilinear.
    DC_ROUTINE(0x1f5860, "BtlDrawSave__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1f5878: goto L1f5878;
        case 0x1f5884: goto L1f5884;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x29d4e8;
        if (call.callGuest(8, 0x2203d0, 0x1f5878)) // DrawMenuSave
            return;
    L1f5878:
        r[4] = {};
        if (call.callGuest(8, 0x15bc10, 0x1f5884)) // setbilinear
            return;
    L1f5884:
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1f5860, 0x1f5878, 0x1f5884);

    // BtlMenuDrawSpecialFlag(int): it calls GetMenuAtraEventFlag.
    DC_ROUTINE(0x1f6150, "BtlMenuDrawSpecialFlag__Fi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1f6190: goto L1f6190;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        r[3].ud[0] = sx(world().battleMenuFlag);
        r[2].ud[0] = 0xc;
        if (r[3].ud[0] != r[2].ud[0])
        {
            r[2].ud[0] = 4;
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = 0x14;
                if (r[3].ud[0] != r[2].ud[0])
                    goto L1f619c;
            }
        }
        if (call.callGuest(8, 0x21a090, 0x1f6190)) // GetMenuAtraEventFlag
            return;
    L1f6190:
        if (r[2].ud[0] != 0)
        {
            r[16] = {};
        }
    L1f619c:
        r[1].ud[0] = 0x1d90000;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(world().menuCharaRing.state));
        r[2].ud[0] = 4;
        if (r[3].ud[0] == r[2].ud[0])
            goto L1f61bc;
        r[2].ud[0] = 5;
        if (r[3].ud[0] == r[2].ud[0])
        {
        L1f61bc:
            r[16] = {};
        }
        r[2] = r[16];
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1f6150, 0x1f6190);

    // BattleMenuExit(): it calls GetMenuModeMax, ReadBGSync, ExitBattleMenu.
    DC_ROUTINE(0x1f6a40, "BattleMenuExit__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1f6a9c: goto L1f6a9c;
        case 0x1f6a58: goto L1f6a58;
        case 0x1f6ae4: goto L1f6ae4;
        case 0x1f6af8: goto L1f6af8;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = {};
        goto L1f6a94;
        for (;;)
        {
        L1f6a58:
            r[2].ud[0] = 0x1d90000;
            r[3].ud[0] = sx(0x1d90420u + (r[16].uw[0] << 3));
            r[2].ud[0] = 0xffffffffc3460000ull;
            f[2] = DC_MEMBER(IconPlace, x, call.ram, r[3].uw[0]);
            f[1] = bozo::fsub(call.ctx, r[2].uw[0], f[2]);
            r[2].ud[0] = 0x40800000;
            f[0] = bozo::fadd(call.ctx, f[2], bozo::fdiv(call.ctx, f[1], r[2].uw[0]));
            DC_MEMBER(IconPlace, x, call.ram, r[3].uw[0]) = f[0];
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1f6a94:
            if (call.callGuest(8, 0x1f40a0, 0x1f6a9c)) // GetMenuModeMax
                return;
        L1f6a9c:
            r[2].ud[0] = sd(r[16].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1f6a58))
                return;
        }
        f[1] = bozo::fadd(call.ctx, world().battleEffectCount, 0x3f800000u);
        world().battleEffectCount = f[1];
        r[2].ud[0] = 0x41a00000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L1f6b04;
        }
        if (call.callGuest(8, 0x13ee30, 0x1f6ae4)) // ReadBGSync
            return;
    L1f6ae4:
        if (r[2].ud[0] == 0)
        {
            r[4].ud[0] = 1;
            if (call.callGuest(8, 0x1f5b00, 0x1f6af8)) // ExitBattleMenu
                return;
        L1f6af8:
            r[2] = {};
        }
        else
        {
        L1f6b04:
            r[2].ud[0] = 1;
        }
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1f6a40, 0x1f6a9c, 0x1f6a58, 0x1f6ae4, 0x1f6af8);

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
    DC_ROUTINE(0x20b070, "BattleManualInit__FPiP1", calls, v0)
    {
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x20b080: goto L20b080;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x233dd0, 0x20b080)) // InitMenuManual
            return;
    L20b080:
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x20b070, 0x20b080);

    // BattleManualDraw(): it calls MenuManualDraw.
    DC_ROUTINE(0x20b190, "BattleManualDraw__Fv", calls, v0)
    {
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x20b1a0: goto L20b1a0;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x234cd0, 0x20b1a0)) // MenuManualDraw
            return;
    L20b1a0:
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x20b190, 0x20b1a0);

    // DrawStatusNumberNowAndMax(int *, int, int, int, int): it calls DrawMenuNumber, DrawMenu2DSprite.
    DC_ROUTINE(0x20b1b0, "DrawStatusNumberNowAndMax__FPiiiii", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x20b244: goto L20b244;
        case 0x20b290: goto L20b290;
        case 0x20b2b4: goto L20b2b4;
        default: break;
        }
        call.open(0x90, saves);
        r[20] = r[4];
        r[19] = r[6];
        r[18] = r[7];
        r[17] = r[8];
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = 0x292b10;
        r[3].ud[0] = sx(call.sp() + 0x60);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        f[1] = bozo::fmul(call.ctx, gpWord(call, -0x7d70), bozo::ps2f::fromInt(word(call, r[4].uw[0] + 0x4)));
        f[0] = bozo::ps2f::fromInt(word(call, r[4].uw[0]));
        {
            const bool c = bozo::ps2f::lt(f[0], f[1]);
            call.leaveCondition(c);
            if (!c)
                goto L20b224;
        }
        r[2].ud[0] = sx(DC_MEMBER(ScreenRect, y, call.ram, call.sp() + 0x64) + 0xc);
        DC_MEMBER(ScreenRect, y, call.ram, call.sp() + 0x64) = r[2].uw[0];
    L20b224:
        r[4].ud[0] = sx(word(call, r[20].uw[0] + 0x4));
        r[6] = r[19];
        r[7].ud[0] = sx(world().stayTexture);
        r[8].ud[0] = sx(call.sp() + 0x60);
        r[9] = r[18];
        r[10] = r[17];
        if (call.callGuest(8, 0x217dc0, 0x20b244)) // DrawMenuNumber
            return;
    L20b244:
        r[16] = r[2];
        r[3].ud[0] = sx(DC_MEMBER(ScreenRect, y, call.ram, call.sp() + 0x64));
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x80) = 0x78;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x84) = r[3].uw[0];
        r[3].ud[0] = 0xc;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x88) = r[3].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x8c) = r[3].uw[0];
        r[2].ud[0] = sx(r[16].uw[0] - 0xb);
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x70) = r[2].uw[0];
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x74) = r[19].uw[0];
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x78) = r[3].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x7c) = r[3].uw[0];
        r[4].ud[0] = sx(world().stayTexture);
        r[5].ud[0] = sx(call.sp() + 0x70);
        r[6].ud[0] = sx(call.sp() + 0x80);
        r[7] = r[17];
        if (call.callGuest(8, 0x22cf20, 0x20b290)) // DrawMenu2DSprite
            return;
    L20b290:
        r[5].ud[0] = sx(r[16].uw[0] - 0xb);
        r[4].ud[0] = sx(word(call, r[20].uw[0]));
        r[6] = r[19];
        r[7].ud[0] = sx(world().stayTexture);
        r[8].ud[0] = sx(call.sp() + 0x60);
        r[9] = r[18];
        r[10] = r[17];
        if (call.callGuest(8, 0x217dc0, 0x20b2b4)) // DrawMenuNumber
            return;
    L20b2b4:
    out:
        call.close(0x90, saves);
    }
    DC_RESUMES(0x20b1b0, 0x20b244, 0x20b290, 0x20b2b4);

    // MenuClsMes::InitMes(): a leaf (no calls).
    DC_ROUTINE(0x20b580, "InitMes__10MenuClsMesFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = 0x1db0000;
        r[3].ud[0] = 0x1da9080;
        DC_FIELD(MenuClsMes, clsMes, call.ram, r[4].uw[0]) = r[3].uw[0];
        return;
    }

    // MenuClsMes::InitData(): a leaf (no calls).
    DC_ROUTINE(0x20b5a0, "InitData__10MenuClsMesFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        DC_FIELD(MenuClsMes, word08, call.ram, r[4].uw[0]) = 0x16e;
        r[3].ud[0] = 0xa6;
        DC_FIELD(MenuClsMes, word0C, call.ram, r[4].uw[0]) = r[3].uw[0];
        DC_FIELD(MenuClsMes, mode, call.ram, r[4].uw[0]) = static_cast<uint8_t>(0);
        DC_FIELD(MenuClsMes, statusFlags, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(MenuClsMes, statusCount, call.ram, r[4].uw[0]) = static_cast<uint16_t>(0);
        DC_FIELD(MenuClsMes, half06, call.ram, r[4].uw[0]) = static_cast<uint16_t>(0);
        return;
    }

    // MenuClsMes::NowWeaponStatus(WEAPON_HAVE *): it calls CheckWeaponOptionStatus, ClsMes::MakeMesWin.
    DC_ROUTINE(0x20b7f0, "NowWeaponStatus__10MenuClsMesFP11WEAPON_HAVE", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x20b82c: goto L20b82c;
        case 0x20b878: goto L20b878;
        case 0x20b890: goto L20b890;
        case 0x20b8fc: goto L20b8fc;
        case 0x20b940: goto L20b940;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        DC_FIELD(MenuClsMes, weapon, call.ram, r[4].uw[0]) = r[5].uw[0];
        r[3].ud[0] = 1;
        DC_FIELD(MenuClsMes, statusFlags, call.ram, r[4].uw[0]) = r[3].uw[0];
        DC_FIELD(MenuClsMes, statusCount, call.ram, r[4].uw[0]) = static_cast<uint16_t>(0);
        if (r[5].ud[0] != 0)
        {
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, statusFlags, call.ram, r[5].uw[0])));
            DC_FIELD(MenuClsMes, statusFlags, call.ram, r[16].uw[0]) = r[2].uw[0];
            r[4] = {};
            goto L20b860;
            for (;;)
            {
            L20b82c:
                r[2].ud[0] = sx(DC_FIELD(MenuClsMes, weapon, call.ram, r[16].uw[0]) + (r[4].uw[0] << 5));
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x2c)));
                if (r[3].ud[0] != 0)
                {
                    r[2].ud[0] = 1;
                    if (r[3].ud[0] != r[2].ud[0])
                    {
                        r[2].ud[0] = sx(DC_FIELD(MenuClsMes, statusFlags, call.ram, r[16].uw[0])) | r[3].ud[0];
                        DC_FIELD(MenuClsMes, statusFlags, call.ram, r[16].uw[0]) = r[2].uw[0];
                    }
                }
                r[4].ud[0] = sx(r[4].uw[0] + 0x1);
            L20b860:
                r[2].ud[0] = sd(r[4].ud[0]) < 6 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x20b82c))
                    return;
            }
            r[4].ud[0] = sx(DC_FIELD(MenuClsMes, statusFlags, call.ram, r[16].uw[0]));
            if (call.callGuest(8, 0x20f6e0, 0x20b878)) // CheckWeaponOptionStatus
                return;
        L20b878:
            DC_FIELD(MenuClsMes, statusFlags, call.ram, r[16].uw[0]) = r[2].uw[0];
            DC_FIELD(MenuClsMes, statusCount, call.ram, r[16].uw[0]) = static_cast<uint16_t>(0);
            r[6] = {};
            r[7].ud[0] = 1;
            goto L20b8e4;
            for (;;)
            {
            L20b890:
                r[5].ud[0] = 1;
                r[4].ud[0] = sx(r[5].uw[0] << (r[7].uw[0] & 31));
                r[3].ud[0] = sx(DC_FIELD(MenuClsMes, statusFlags, call.ram, r[16].uw[0])) & r[4].ud[0];
                if (r[3].ud[0] != 0)
                {
                    r[4].ud[0] = sx(r[7].uw[0] + 0x45);
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(MenuClsMes, statusCount, call.ram, r[16].uw[0])));
                    r[3].ud[0] = sx((r[3].uw[0] << 2) + DC_FIELD(MenuClsMes, clsMes, call.ram, r[16].uw[0]));
                    r[8].ud[0] = sx(r[3].uw[0] + 0x16e0);
                    r[3].ud[0] = sx(word(call, r[3].uw[0] + 0x16e0));
                    if (r[4].ud[0] != r[3].ud[0])
                    {
                        r[6] = r[5];
                    }
                    word(call, r[8].uw[0]) = r[4].uw[0];
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(MenuClsMes, statusCount, call.ram, r[16].uw[0])));
                    r[3].ud[0] = sx(r[3].uw[0] + 0x1);
                    DC_FIELD(MenuClsMes, statusCount, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
                }
                r[7].ud[0] = sx(r[7].uw[0] + 0x1);
            L20b8e4:
                r[1].ud[0] = sd(r[7].ud[0]) < 14 ? 1 : 0;
                if (r[1].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x20b890))
                    return;
            }
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(MenuClsMes, statusCount, call.ram, r[16].uw[0])));
            goto L20b910;
            for (;;)
            {
            L20b8fc:
                r[5].ud[0] = sx(DC_FIELD(MenuClsMes, clsMes, call.ram, r[16].uw[0]));
                r[3].ud[0] = sx((r[4].uw[0] << 2) + r[5].uw[0]);
                DC_ELEMENT(ClsMes, textVars, call.ram, r[3].uw[0] + 0x16e0) = 0;
                r[4].ud[0] = sx(r[4].uw[0] + 0x1);
            L20b910:
                r[3].ud[0] = sd(r[4].ud[0]) < 10 ? 1 : 0;
                if (r[3].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x20b8fc))
                    return;
            }
            if (r[6].ud[0] != 0)
            {
                r[3].ud[0] = sx(0xffffffff);
                r[2].ud[0] = sx(DC_FIELD(MenuClsMes, clsMes, call.ram, r[16].uw[0]));
                DC_FIELD(ClsMes, mesId, call.ram, r[2].uw[0]) = r[3].uw[0];
                r[4].ud[0] = sx(DC_FIELD(MenuClsMes, clsMes, call.ram, r[16].uw[0]));
                r[5].ud[0] = 0x1a6;
                if (call.callGuest(8, 0x150550, 0x20b940)) // ClsMes::MakeMesWin
                    return;
            }
        }
    L20b940:
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x20b7f0, 0x20b82c, 0x20b878, 0x20b890, 0x20b8fc, 0x20b940);

    // MenuClsMes::Step(): it calls GetNowSelectWeapon, MenuClsMes::NowWeaponStatus, ClsMes::Step.
    DC_ROUTINE(0x20b960, "Step__10MenuClsMesFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x20b9b0: goto L20b9b0;
        case 0x20b9c0: goto L20b9c0;
        case 0x20b9cc: goto L20b9cc;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        r[3].ud[0] = sx(DC_FIELD(MenuClsMes, clsMes, call.ram, r[4].uw[0]));
        if (r[3].ud[0] != 0)
        {
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(MenuClsMes, mode, call.ram, r[16].uw[0])));
            r[3].ud[0] = 2;
            if (r[4].ud[0] != r[3].ud[0])
            {
                r[3].ud[0] = 1;
                if (r[4].ud[0] != r[3].ud[0])
                {
                    if (r[4].ud[0] == 0)
                        goto L20b9cc;
                    goto L20b9cc;
                }
            }
            if (call.callGuest(8, 0x1f3f00, 0x20b9b0)) // GetNowSelectWeapon
                return;
        L20b9b0:
            r[4] = r[16];
            r[5] = r[2];
            if (call.callGuest(8, 0x20b7f0, 0x20b9c0)) // MenuClsMes::NowWeaponStatus
                return;
        L20b9c0:
            r[4].ud[0] = sx(DC_FIELD(MenuClsMes, clsMes, call.ram, r[16].uw[0]));
            if (call.callGuest(8, 0x14dd90, 0x20b9cc)) // ClsMes::Step
                return;
        }
    L20b9cc:
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x20b960, 0x20b9b0, 0x20b9c0, 0x20b9cc);

    // GetNowMotionStepCnt(int): a leaf (no calls).
    DC_ROUTINE(0x20de80, "GetNowMotionStepCnt__Fi", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2] = {};
        r[3].ud[0] = r[4].ud[0] & 0x40;
        if (r[3].ud[0] != 0)
        {
            r[2].ud[0] = 1;
        }
        r[3].ud[0] = r[4].ud[0] & 0x4;
        if (r[3].ud[0] != 0)
            goto L20deac;
        r[3].ud[0] = r[4].ud[0] & 0x2;
        if (r[3].ud[0] != 0)
        {
        L20deac:
            r[2].ud[0] = 2;
        }
        return;
    }

    // SetItemMenuColor(int): it calls MGGetAmbient, GetNowActiveCharaStatus, MGSetAmbient.
    DC_ROUTINE(0x20e020, "SetItemMenuColor__Fi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x20e04c: goto L20e04c;
        case 0x20e058: goto L20e058;
        case 0x20e150: goto L20e150;
        default: break;
        }
        call.open(0x40, saves);
        DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x8) = f[22];
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[16] = r[4];
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = 0x1d9eed0;
        if (call.callGuest(8, 0x12dd30, 0x20e04c)) // MGGetAmbient
            return;
    L20e04c:
        r[4] = r[16];
        if (call.callGuest(8, 0x20dec0, 0x20e058)) // GetNowActiveCharaStatus
            return;
    L20e058:
        r[4] = {};
        r[3].ud[0] = r[2].ud[0] & 0x4;
        if (r[3].ud[0] != 0)
        {
            f[20] = 0x42a60000;
            f[21] = 0x42d00000;
            r[3].ud[0] = 0x42be0000;
            f[22] = r[3].uw[0];
            r[4].ud[0] = 1;
        }
        r[3].ud[0] = r[2].ud[0] & 0x40;
        if (r[3].ud[0] != 0)
        {
            f[20] = 0x42100000;
            f[21] = 0x43140000;
            r[3].ud[0] = 0x43430000;
            f[22] = r[3].uw[0];
            r[4].ud[0] = 1;
        }
        r[3].ud[0] = r[2].ud[0] & 0x10;
        if (r[3].ud[0] != 0)
        {
            f[20] = 0x431c0000;
            f[21] = 0x42f40000;
            r[3].ud[0] = 0x43360000;
            f[22] = r[3].uw[0];
            r[4].ud[0] = 1;
        }
        r[3].ud[0] = r[2].ud[0] & 0x20;
        if (r[3].ud[0] != 0)
        {
            f[20] = 0x432b0000;
            f[21] = 0x42200000;
            r[3].ud[0] = 0x42fa0000;
            f[22] = r[3].uw[0];
            r[4].ud[0] = 1;
        }
        r[3].ud[0] = r[2].ud[0] & 0x8;
        if (r[3].ud[0] != 0)
        {
            f[20] = 0x43660000;
            f[21] = 0x43280000;
            r[3].ud[0] = 0x42b80000;
            f[22] = r[3].uw[0];
            r[4].ud[0] = 1;
        }
        r[3].ud[0] = 1;
        if (r[4].ud[0] == r[3].ud[0])
        {
            DC_MEMBER(FVector, x, call.ram, call.sp() + 0x30) = f[20];
            DC_MEMBER(FVector, y, call.ram, call.sp() + 0x34) = f[21];
            DC_MEMBER(FVector, z, call.ram, call.sp() + 0x38) = f[22];
            r[2].ud[0] = 0x43000000;
            DC_MEMBER(FVector, w, call.ram, call.sp() + 0x3c) = r[2].uw[0];
            r[4].ud[0] = sx(call.sp() + 0x30);
            if (call.callGuest(8, 0x12dd00, 0x20e150)) // MGSetAmbient
                return;
        }
    L20e150:
        f[22] = DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x8);
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x20e020, 0x20e04c, 0x20e058, 0x20e150);

    // LoadFileMenuData(char *, unsigned int *): it calls GetPathReadDifferntLang, strcat, LoadFile.
    DC_ROUTINE(0x22bb40, "LoadFileMenuData__FPcPUi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x22bb68: goto L22bb68;
        case 0x22bb7c: goto L22bb7c;
        case 0x22bb94: goto L22bb94;
        default: break;
        }
        call.open(0x40, saves);
        r[17] = r[4];
        r[16] = r[5];
        r[2].ud[0] = 0x1db0000;
        r[4].ud[0] = 0x1da8fd0;
        if (call.callGuest(8, 0x22ba50, 0x22bb68)) // GetPathReadDifferntLang
            return;
    L22bb68:
        r[2].ud[0] = 0x1db0000;
        r[4].ud[0] = 0x1da8fd0;
        r[5] = r[17];
        if (call.callGuest(8, 0x1052f0, 0x22bb7c)) // strcat
            return;
    L22bb7c:
        r[2].ud[0] = 0x1db0000;
        r[4].ud[0] = 0x1da8fd0;
        r[5] = r[16];
        r[6].ud[0] = sx(call.sp() + 0x3c);
        if (call.callGuest(8, 0x13f360, 0x22bb94)) // LoadFile
            return;
    L22bb94:
        r[2].ud[0] = sx(DC_MEMBER(FileSize, size, call.ram, call.sp() + 0x3c));
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x22bb40, 0x22bb68, 0x22bb7c, 0x22bb94);

    // Get3DPosTo2DPos(CFrame *, int *): it calls CFrame::GetWorldPosition, MGRotTransPers2D.
    DC_ROUTINE(0x22c020, "Get3DPosTo2DPos__FP6CFramePi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x22c050: goto L22c050;
        case 0x22c064: goto L22c064;
        default: break;
        }
        call.open(0x50, saves);
        r[16] = r[5];
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = 0x294590;
        r[6].ud[0] = sx(call.sp() + 0x30);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[6].uw[0], &r[2]);
        r[5].ud[0] = sx(call.sp() + 0x20);
        if (call.callGuest(8, 0x128d60, 0x22c050)) // CFrame::GetWorldPosition
            return;
    L22c050:
        r[4].ud[0] = sx(call.sp() + 0x40);
        r[5].ud[0] = sx(call.sp() + 0x20);
        r[6] = {};
        if (call.callGuest(8, 0x12e4e0, 0x22c064)) // MGRotTransPers2D
            return;
    L22c064:
        DC_FIELD(IntVector, x, call.ram, r[16].uw[0]) = word(call, call.sp() + 0x40);
        r[3].ud[0] = sx(word(call, call.sp() + 0x44));
        DC_FIELD(IntVector, y, call.ram, r[16].uw[0]) = r[3].uw[0];
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x22c020, 0x22c050, 0x22c064);

    // GetMenuCommonFontW(int, int): a leaf (no calls).
    DC_ROUTINE(0x22c090, "GetMenuCommonFontW__Fii", leaf, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {};
        call.open(0x10, saves);
        r[5].ud[0] = sx(call.sp() + 0x8);
        f[0] = gpWord(call, -0x7650);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, call.gpRelative(-0x764c))));
        r[2].ud[0] = byte(call, call.gpRelative(-0x764a));
        word(call, r[5].uw[0]) = f[0];
        half(call, r[5].uw[0] + 0x4) = static_cast<uint16_t>(r[3].uw[0]);
        DC_MEMBER(GetMenuCommonFontWFrame, widths[6], call.ram, r[5].uw[0] + 0x6) = static_cast<uint8_t>(r[2].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_ELEMENT(GetMenuCommonFontWFrame, widths, call.ram, (r[4].uw[0] + call.sp()) + 0x8)));
    out:
        call.close(0x10, saves);
    }

    // GetMenuCommonPutXY(ClsMes *, int): it calls ClsMes::NeedMesWinWH.
    DC_ROUTINE(0x22c0d0, "GetMenuCommonPutXY__FP6ClsMesi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x22c10c: goto L22c10c;
        default: break;
        }
        call.open(0x40, saves);
        r[17] = r[4];
        if (r[17].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[16] = r[5];
            r[5].ud[0] = sx(DC_FIELD(ClsMes, mesId, call.ram, r[17].uw[0]));
            r[6].ud[0] = sx(call.sp() + 0x30);
            if (call.callGuest(8, 0x14fd60, 0x22c10c)) // ClsMes::NeedMesWinWH
                return;
        L22c10c:
            r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(DC_MEMBER(MesWinSize, widthPx, call.ram, call.sp() + 0x38)) >> 1));
            r[16].ud[0] = sx(r[16].uw[0] - r[3].uw[0]);
            DC_FIELD(ClsMes, x, call.ram, r[17].uw[0]) = r[16].uw[0];
        }
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x22c0d0, 0x22c10c);

    // DrawMenuClsMes(ClsMes *, int, int): it calls ClsMes::Step, ClsMes::DrawMesWin.
    DC_ROUTINE(0x22cea0, "DrawMenuClsMes__FP6ClsMesii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x22cec8: goto L22cec8;
        case 0x22ced4: goto L22ced4;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        if (r[16].ud[0] != 0)
        {
            DC_FIELD(ClsMes, x, call.ram, r[16].uw[0]) = r[5].uw[0];
            DC_FIELD(ClsMes, y, call.ram, r[16].uw[0]) = r[6].uw[0];
            if (call.callGuest(8, 0x14dd90, 0x22cec8)) // ClsMes::Step
                return;
        L22cec8:
            r[4] = r[16];
            if (call.callGuest(8, 0x153310, 0x22ced4)) // ClsMes::DrawMesWin
                return;
        }
    L22ced4:
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x22cea0, 0x22cec8, 0x22ced4);

    // ComMenuSePlay(int): it calls SndSePlay.
    DC_ROUTINE(0x22cef0, "ComMenuSePlay__Fi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x22cf10: goto L22cf10;
        default: break;
        }
        call.open(0x10, saves);
        if (sd(r[4].ud[0]) >= 0)
        {
            r[5].ud[0] = sx(0xffffffff);
            r[6] = {};
            if (call.callGuest(8, 0x15a6b0, 0x22cf10)) // SndSePlay
                return;
        }
    L22cf10:
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x22cef0, 0x22cf10);

    // DrawAttachNumberOrWeapon(int, int, int, int, int, int, int, int): it calls CTextureManager::GetTexture,
    // MenuTextureClip, DrawObjectVibe, DrawMenu2DSprite, RetCTex.
    DC_ROUTINE(0x22d780, "DrawAttachNumberOrWeapon__Fiiiiiiii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
                                                                    {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x22d7e8: goto L22d7e8;
        case 0x22d85c: goto L22d85c;
        case 0x22d8b0: goto L22d8b0;
        case 0x22d8e0: goto L22d8e0;
        case 0x22d904: goto L22d904;
        case 0x22d938: goto L22d938;
        case 0x22d980: goto L22d980;
        case 0x22d9b8: goto L22d9b8;
        default: break;
        }
        call.open(0xf0, saves);
        r[21] = r[4];
        r[20] = r[5];
        r[19] = r[6];
        r[18] = r[7];
        r[17] = r[8];
        r[16] = r[9];
        r[22] = r[10];
        r[23] = r[11];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29f1a8;
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x22d7e8)) // CTextureManager::GetTexture
            return;
    L22d7e8:
        r[1].ud[0] = sd(r[0].ud[0]) < sd(r[16].ud[0]) ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[3].ud[0] = sd(r[17].ud[0]) < 91 ? 1 : 0;
            if (r[3].ud[0] == 0)
            {
                r[1].ud[0] = sd(r[17].ud[0]) < 95 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[30].ud[0] = sx(r[21].uw[0] + 0xc);
                    DC_MEMBER(MenuClipY, y, call.ram, call.sp() + 0xe0) = r[20].uw[0] + 0xa;
                    r[3].ud[0] = sx(r[16].uw[0] - 0x1);
                    word(call, call.sp() + 0xe4) = (((r[3].uw[0] << 3) + r[3].uw[0]) << 1) + 0x84;
                    DC_MEMBER(MenuClipV, v, call.ram, call.sp() + 0xe8) = 0xb0;
                    r[2].ud[0] = 0x14;
                    DC_MEMBER(MenuClipHeight, height, call.ram, call.sp() + 0xec) = r[2].uw[0];
                    r[8].ud[0] = sx(r[18].uw[0] - 0x2);
                    r[4].ud[0] = sx(call.sp() + 0xe0);
                    r[5].ud[0] = sx(call.sp() + 0xe8);
                    r[6].ud[0] = sx(call.sp() + 0xec);
                    r[7] = r[19];
                    if (call.callGuest(8, 0x22de80, 0x22d85c)) // MenuTextureClip
                        return;
                L22d85c:
                    r[5].ud[0] = sx(DC_MEMBER(MenuClipY, y, call.ram, call.sp() + 0xe0));
                    r[1].ud[0] = sd(r[5].ud[0]) < sd(r[18].ud[0]) ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        r[4].ud[0] = sx(DC_MEMBER(MenuClipHeight, height, call.ram, call.sp() + 0xec));
                        r[3].ud[0] = sx(DC_MEMBER(MenuClipV, v, call.ram, call.sp() + 0xe8));
                        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xa0) = word(call, call.sp() + 0xe4);
                        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xa4) = r[3].uw[0];
                        r[2].ud[0] = 0x12;
                        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xa8) = r[2].uw[0];
                        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xac) = r[4].uw[0];
                        if (r[23].ud[0] != 0)
                        {
                            r[4] = r[30];
                            r[6].ud[0] = sx(world().stayTexture);
                            r[7].ud[0] = sx(call.sp() + 0xa0);
                            r[8].ud[0] = 0x80;
                            r[9] = r[8];
                            if (call.callGuest(8, 0x216d90, 0x22d8b0)) // DrawObjectVibe
                                return;
                        L22d8b0:
                            goto L22d8e0;
                        }
                        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xc0) = r[30].uw[0];
                        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xc4) = r[5].uw[0];
                        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xc8) = r[2].uw[0];
                        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xcc) = r[4].uw[0];
                        r[4].ud[0] = sx(world().stayTexture);
                        r[5].ud[0] = sx(call.sp() + 0xc0);
                        r[6].ud[0] = sx(call.sp() + 0xa0);
                        r[7] = r[22];
                        if (call.callGuest(8, 0x22cf20, 0x22d8e0)) // DrawMenu2DSprite
                            return;
                    }
                }
            }
        }
    L22d8e0:
        r[3].ud[0] = 0x5a;
        if (r[17].ud[0] == r[3].ud[0])
        {
            r[4].ud[0] = static_cast<uint64_t>(sd(r[16].ud[0] << 48) >> 48);
            r[5].ud[0] = sx(call.sp() + 0xe4);
            r[6].ud[0] = sx(call.sp() + 0xe8);
            if (call.callGuest(8, 0x22dd90, 0x22d904)) // RetCTex
                return;
        L22d904:
            r[16] = r[2];
            if (r[16].ud[0] != 0)
            {
                r[2].ud[0] = 0x20;
                DC_MEMBER(MenuClipHeight, height, call.ram, call.sp() + 0xec) = r[2].uw[0];
                DC_MEMBER(MenuClipY, y, call.ram, call.sp() + 0xe0) = r[20].uw[0];
                r[4].ud[0] = sx(call.sp() + 0xe0);
                r[5].ud[0] = sx(call.sp() + 0xe8);
                r[6].ud[0] = sx(call.sp() + 0xec);
                r[7] = r[19];
                r[8] = r[18];
                if (call.callGuest(8, 0x22de80, 0x22d938)) // MenuTextureClip
                    return;
            L22d938:
                r[4].ud[0] = sx(DC_MEMBER(MenuClipHeight, height, call.ram, call.sp() + 0xec));
                r[3].ud[0] = sx(DC_MEMBER(MenuClipV, v, call.ram, call.sp() + 0xe8));
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xb0) = word(call, call.sp() + 0xe4);
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xb4) = r[3].uw[0];
                r[2].ud[0] = 0x20;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xb8) = r[2].uw[0];
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xbc) = r[4].uw[0];
                if (r[23].ud[0] != 0)
                {
                    r[4] = r[21];
                    r[5].ud[0] = sx(DC_MEMBER(MenuClipY, y, call.ram, call.sp() + 0xe0));
                    r[6] = r[16];
                    r[7].ud[0] = sx(call.sp() + 0xb0);
                    r[8].ud[0] = 0x80;
                    r[9] = r[8];
                    if (call.callGuest(8, 0x216d90, 0x22d980)) // DrawObjectVibe
                        return;
                L22d980:
                    goto L22d9b8;
                }
                r[3].ud[0] = sx(DC_MEMBER(MenuClipY, y, call.ram, call.sp() + 0xe0));
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xd0) = r[21].uw[0];
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xd4) = r[3].uw[0];
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xd8) = r[2].uw[0];
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xdc) = r[4].uw[0];
                r[7].ud[0] = static_cast<uint64_t>(sd(r[22].ud[0] << 39) >> 39);
                r[4] = r[16];
                r[5].ud[0] = sx(call.sp() + 0xd0);
                r[6].ud[0] = sx(call.sp() + 0xb0);
                if (call.callGuest(8, 0x22cf20, 0x22d9b8)) // DrawMenu2DSprite
                    return;
            }
        }
    L22d9b8:
    out:
        call.close(0xf0, saves);
    }
    DC_RESUMES(0x22d780, 0x22d7e8, 0x22d85c, 0x22d8b0, 0x22d8e0, 0x22d904, 0x22d938, 0x22d980, 0x22d9b8);

    // SetspRGBA(spRGBA *, int, int, int, int): a leaf (no calls).
    DC_ROUTINE(0x152010, "SetspRGBA__FP6spRGBAiiii", leaf, v0)
    {
        auto &r = call.ctx->r;
        DC_FIELD(SpriteRgba, red, call.ram, r[4].uw[0]) = static_cast<uint8_t>(r[5].uw[0]);
        DC_FIELD(SpriteRgba, green, call.ram, r[4].uw[0]) = static_cast<uint8_t>(r[6].uw[0]);
        DC_FIELD(SpriteRgba, blue, call.ram, r[4].uw[0]) = static_cast<uint8_t>(r[7].uw[0]);
        DC_FIELD(SpriteRgba, alpha, call.ram, r[4].uw[0]) = static_cast<uint8_t>(r[8].uw[0]);
        return;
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
    DC_ROUTINE(0x151ad0, "MakeFukidashi__6ClsMesFP13sceVif1Packet", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x151b00: goto L151b00;
        case 0x151b10: goto L151b10;
        case 0x151b20: goto L151b20;
        case 0x151b38: goto L151b38;
        case 0x151b4c: goto L151b4c;
        case 0x151b68: goto L151b68;
        case 0x151bd8: goto L151bd8;
        case 0x151be4: goto L151be4;
        case 0x151bf0: goto L151bf0;
        case 0x151bfc: goto L151bfc;
        case 0x151c38: goto L151c38;
        case 0x151ca8: goto L151ca8;
        case 0x151cdc: goto L151cdc;
        case 0x151ce8: goto L151ce8;
        case 0x151cf4: goto L151cf4;
        case 0x151d04: goto L151d04;
        case 0x151d14: goto L151d14;
        case 0x151d2c: goto L151d2c;
        case 0x151d40: goto L151d40;
        case 0x151d54: goto L151d54;
        case 0x151d68: goto L151d68;
        case 0x151d74: goto L151d74;
        case 0x151d80: goto L151d80;
        case 0x151d8c: goto L151d8c;
        case 0x151db0: goto L151db0;
        case 0x151e30: goto L151e30;
        case 0x151e4c: goto L151e4c;
        case 0x151ed4: goto L151ed4;
        case 0x151e68: goto L151e68;
        case 0x151e5c: goto L151e5c;
        case 0x151f04: goto L151f04;
        case 0x151f14: goto L151f14;
        case 0x151f2c: goto L151f2c;
        case 0x151f40: goto L151f40;
        case 0x151f8c: goto L151f8c;
        case 0x151fa4: goto L151fa4;
        case 0x151fbc: goto L151fbc;
        case 0x151fd4: goto L151fd4;
        case 0x151fe0: goto L151fe0;
        case 0x151fec: goto L151fec;
        default: break;
        }
        call.open(0xb0, saves);
        r[17] = r[4];
        r[16] = r[5];
        r[4].ud[0] = sx(call.sp() + 0x90);
        if (call.callGuest(8, 0x12f130, 0x151b00)) // MGGetFBuffTex
            return;
    L151b00:
        r[4] = r[16];
        r[5] = {};
        if (call.callGuest(8, 0x120c80, 0x151b10)) // sceVif1PkCnt
            return;
    L151b10:
        r[4] = r[16];
        r[5] = {};
        if (call.callGuest(8, 0x120e38, 0x151b20)) // sceVif1PkOpenDirectCode
            return;
    L151b20:
        r[2].ud[0] = 0x1c70000;
        r[2].ud[0] = 0x1c752c0;
        r[4] = r[16];
        lq(call.ram, r[2].uw[0], &r[5]);
        if (call.callGuest(8, 0x120ec0, 0x151b38)) // sceVif1PkOpenGifTag
            return;
    L151b38:
        r[4] = r[16];
        r[5].ud[0] = 0x3f;
        r[6] = {};
        if (call.callGuest(8, 0x121028, 0x151b4c)) // sceVif1PkAddGsAD
            return;
    L151b4c:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x299a78;
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x151b68)) // CTextureManager::GetTexture
            return;
    L151b68:
        dword(call, call.sp() + 0x98) = DC_FIELD(CTexture, tex0, call.ram, r[2].uw[0]);
        r[2].ud[0] = half(call, call.sp() + 0x98);
        r[3].ud[0] = r[2].ud[0] & 0x3fff;
        r[2].ud[0] = half(call, call.sp() + 0x9a);
        r[5].ud[0] = (r[2].ud[0] << 54) >> 58;
        r[2].ud[0] = ((static_cast<uint64_t>(sd(((dword(call, call.sp() + 0x98) << 44) >> 58) << 32) >> 32) << 32) >> 32) << 16;
        r[3].ud[0] = ((sx(r[3].uw[0] >> 5) << 32) >> 32) | r[2].ud[0];
        r[2].ud[0] = ((r[5].ud[0] << 32) >> 32) << 24;
        r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[4] = r[16];
        r[5].ud[0] = 0x4c;
        if (call.callGuest(8, 0x121028, 0x151bd8)) // sceVif1PkAddGsAD
            return;
    L151bd8:
        r[4] = r[16];
        if (call.callGuest(8, 0x120ed8, 0x151be4)) // sceVif1PkCloseGifTag
            return;
    L151be4:
        r[4] = r[16];
        if (call.callGuest(8, 0x120e90, 0x151bf0)) // sceVif1PkCloseDirectCode
            return;
    L151bf0:
        r[4] = r[16];
        if (call.callGuest(8, 0x120c28, 0x151bfc)) // sceVif1PkTerminate
            return;
    L151bfc:
        r[4].ud[0] = sx(call.sp() + 0xa0);
        DC_FIELD(GsZbufReg, value, call.ram, r[4].uw[0]) = dword(call, call.gpRelative(-0x7410));
        dword(call, call.sp() + 0xa8) = dword(call, call.gpRelative(-0x7418));
        r[19].ud[0] = sx(call.sp() + 0xa4);
        r[5].ud[0] = byte(call, r[19].uw[0]);
        r[3].ud[0] = 0 + 0x1;
        r[2].ud[0] = (r[5].ud[0] & sx(0xfffffffe)) | r[3].ud[0];
        byte(call, r[19].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
        if (call.callGuest(8, 0x12eec0, 0x151c38)) // MGSetGsZBUF
            return;
    L151c38:
        r[2].ud[0] = DC_MEMBER(GsTestFields, alphaTest, call.ram, call.sp() + 0xa8);
        r[3].ud[0] = 0 & 0x1;
        r[5].ud[0] = sx(0xfffffffe);
        r[2].ud[0] = (r[2].ud[0] & r[5].ud[0]) | r[3].ud[0];
        DC_MEMBER(GsTestFields, alphaTest, call.ram, call.sp() + 0xa8) = static_cast<uint8_t>(r[2].uw[0]);
        r[20].ud[0] = sx(call.sp() + 0xa9);
        r[4].ud[0] = DC_MEMBER(GsTestFields, alphaFail, call.ram, r[20].uw[0]);
        r[2].ud[0] = (r[4].ud[0] & sx(0xffffffbf)) | sx(r[3].uw[0] << 6);
        DC_MEMBER(GsTestFields, alphaFail, call.ram, r[20].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
        r[18].ud[0] = sx(call.sp() + 0xaa);
        r[2].ud[0] = DC_MEMBER(GsTestFields, depthTest, call.ram, r[18].uw[0]);
        r[3].ud[0] = 0 + 0x1;
        r[2].ud[0] = (r[2].ud[0] & r[5].ud[0]) | r[3].ud[0];
        DC_MEMBER(GsTestFields, depthTest, call.ram, r[18].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
        r[4].ud[0] = DC_MEMBER(GsTestFields, depthTest, call.ram, r[18].uw[0]);
        r[3].ud[0] = 0 + 0x2;
        r[2].ud[0] = (r[4].ud[0] & sx(0xfffffff9)) | r[3].ud[0];
        DC_MEMBER(GsTestFields, depthTest, call.ram, r[18].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
        r[4].ud[0] = sx(call.sp() + 0xa8);
        if (call.callGuest(8, 0x12edf0, 0x151ca8)) // MGSetGsTEST
            return;
    L151ca8:
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x60) = 0;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x64) = 0;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x68) = 0x2800;
        r[2].ud[0] = 0xe00;
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x6c) = r[2].uw[0];
        r[4].ud[0] = sx(call.sp() + 0x60);
        r[5] = {};
        r[6] = {};
        r[7] = {};
        r[8] = {};
        if (call.callGuest(8, 0x12fa70, 0x151cdc)) // MGFillBox
            return;
    L151cdc:
        r[4].ud[0] = sx(call.sp() + 0xa0);
        if (call.callGuest(8, 0x12eec0, 0x151ce8)) // MGSetGsZBUF
            return;
    L151ce8:
        r[4].ud[0] = sx(call.sp() + 0xa8);
        if (call.callGuest(8, 0x12edf0, 0x151cf4)) // MGSetGsTEST
            return;
    L151cf4:
        r[4] = r[16];
        r[5] = {};
        if (call.callGuest(8, 0x120c80, 0x151d04)) // sceVif1PkCnt
            return;
    L151d04:
        r[4] = r[16];
        r[5] = {};
        if (call.callGuest(8, 0x120e38, 0x151d14)) // sceVif1PkOpenDirectCode
            return;
    L151d14:
        r[2].ud[0] = 0x1c70000;
        r[2].ud[0] = 0x1c752c0;
        r[4] = r[16];
        lq(call.ram, r[2].uw[0], &r[5]);
        if (call.callGuest(8, 0x120ec0, 0x151d2c)) // sceVif1PkOpenGifTag
            return;
    L151d2c:
        r[4] = r[17];
        r[5] = r[16];
        r[6].ud[0] = 1;
        if (call.callGuest(8, 0x150f50, 0x151d40)) // ClsMes::MakeFukidashi_sub
            return;
    L151d40:
        r[4] = r[17];
        r[5] = r[16];
        r[6] = {};
        if (call.callGuest(8, 0x150f50, 0x151d54)) // ClsMes::MakeFukidashi_sub
            return;
    L151d54:
        r[4] = r[16];
        r[5].ud[0] = 0x3f;
        r[6] = {};
        if (call.callGuest(8, 0x121028, 0x151d68)) // sceVif1PkAddGsAD
            return;
    L151d68:
        r[4] = r[16];
        if (call.callGuest(8, 0x120ed8, 0x151d74)) // sceVif1PkCloseGifTag
            return;
    L151d74:
        r[4] = r[16];
        if (call.callGuest(8, 0x120e90, 0x151d80)) // sceVif1PkCloseDirectCode
            return;
    L151d80:
        r[4] = r[16];
        if (call.callGuest(8, 0x120c28, 0x151d8c)) // sceVif1PkTerminate
            return;
    L151d8c:
        r[4].ud[0] = byte(call, r[19].uw[0]);
        r[3].ud[0] = 0 + 0x1;
        r[2].ud[0] = (r[4].ud[0] & sx(0xfffffffe)) | r[3].ud[0];
        byte(call, r[19].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
        r[4].ud[0] = sx(call.sp() + 0xa0);
        if (call.callGuest(8, 0x12eec0, 0x151db0)) // MGSetGsZBUF
            return;
    L151db0:
        r[2].ud[0] = DC_MEMBER(GsTestFields, alphaTest, call.ram, call.sp() + 0xa8);
        r[3].ud[0] = 0 & 0x1;
        r[5].ud[0] = sx(0xfffffffe);
        r[2].ud[0] = (r[2].ud[0] & r[5].ud[0]) | r[3].ud[0];
        DC_MEMBER(GsTestFields, alphaTest, call.ram, call.sp() + 0xa8) = static_cast<uint8_t>(r[2].uw[0]);
        r[4].ud[0] = DC_MEMBER(GsTestFields, alphaFail, call.ram, r[20].uw[0]);
        r[3].ud[0] = 0 + 0x40;
        r[2].ud[0] = (r[4].ud[0] & sx(0xffffffbf)) | r[3].ud[0];
        DC_MEMBER(GsTestFields, alphaFail, call.ram, r[20].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
        r[2].ud[0] = DC_MEMBER(GsTestFields, depthTest, call.ram, r[18].uw[0]);
        r[3].ud[0] = 0 + 0x1;
        r[2].ud[0] = (r[2].ud[0] & r[5].ud[0]) | r[3].ud[0];
        DC_MEMBER(GsTestFields, depthTest, call.ram, r[18].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
        r[4].ud[0] = DC_MEMBER(GsTestFields, depthTest, call.ram, r[18].uw[0]);
        r[3].ud[0] = 0 + 0x2;
        r[2].ud[0] = (r[4].ud[0] & sx(0xfffffff9)) | r[3].ud[0];
        DC_MEMBER(GsTestFields, depthTest, call.ram, r[18].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
        r[4].ud[0] = DC_MEMBER(GsTestFields, alphaFail, call.ram, r[20].uw[0]);
        r[3].ud[0] = 0 + 0x80;
        r[2].ud[0] = (r[4].ud[0] & sx(0xffffff7f)) | r[3].ud[0];
        DC_MEMBER(GsTestFields, alphaFail, call.ram, r[20].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
        r[4].ud[0] = sx(call.sp() + 0xa8);
        if (call.callGuest(8, 0x12edf0, 0x151e30)) // MGSetGsTEST
            return;
    L151e30:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x299a88;
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x151e4c)) // CTextureManager::GetTexture
            return;
    L151e4c:
        r[18] = r[2];
        r[19] = {};
        goto L151ee8;
        for (;;)
        {
        L151e5c:
            r[20] = {};
            goto L151ed8;
            for (;;)
            {
            L151e68:
                r[3].ud[0] = sx(DC_FIELD(ClsMes, alpha, call.ram, r[17].uw[0]));
                r[1].ud[0] = sd(r[3].ud[0]) < 128 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                }
                else
                {
                    r[3].ud[0] = 0x80;
                }
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x80) = 0;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x84) = 0;
                r[8].ud[0] = 0x80;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x88) = r[8].uw[0];
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x8c) = r[8].uw[0];
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x70) = r[20].uw[0] << 7;
                r[2].ud[0] = sx(r[19].uw[0] << 7);
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x74) = r[2].uw[0];
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x78) = r[8].uw[0];
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x7c) = r[8].uw[0];
                r[11].ud[0] = r[3].ud[0] & 0xff;
                r[4].ud[0] = sx(gpWord(call, -0x742c));
                r[5] = r[18];
                r[6].ud[0] = sx(call.sp() + 0x70);
                r[7].ud[0] = sx(call.sp() + 0x80);
                r[9] = r[8];
                r[10] = r[8];
                if (call.callGuest(8, 0x14cd80, 0x151ed4)) // Myset2DSprite
                    return;
            L151ed4:
                r[20].ud[0] = sx(r[20].uw[0] + 0x1);
            L151ed8:
                r[2].ud[0] = sd(r[20].ud[0]) < 5 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x151e68))
                    return;
            }
            r[19].ud[0] = sx(r[19].uw[0] + 0x1);
        L151ee8:
            r[2].ud[0] = sd(r[19].ud[0]) < 4 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x151e5c))
                return;
        }
        r[4] = r[16];
        r[5] = {};
        if (call.callGuest(8, 0x120c80, 0x151f04)) // sceVif1PkCnt
            return;
    L151f04:
        r[4] = r[16];
        r[5] = {};
        if (call.callGuest(8, 0x120e38, 0x151f14)) // sceVif1PkOpenDirectCode
            return;
    L151f14:
        r[2].ud[0] = 0x1c70000;
        r[2].ud[0] = 0x1c752c0;
        r[4] = r[16];
        lq(call.ram, r[2].uw[0], &r[5]);
        if (call.callGuest(8, 0x120ec0, 0x151f2c)) // sceVif1PkOpenGifTag
            return;
    L151f2c:
        r[4] = r[16];
        r[5].ud[0] = 0x3f;
        r[6] = {};
        if (call.callGuest(8, 0x121028, 0x151f40)) // sceVif1PkAddGsAD
            return;
    L151f40:
        r[2].ud[0] = half(call, call.sp() + 0x90);
        r[2].ud[0] = r[2].ud[0] & 0x3fff;
        r[3].ud[0] = static_cast<uint64_t>(sd(sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 5)) << 32) >> 32);
        r[3].ud[0] = r[3].ud[0] | (((dword(call, call.sp() + 0x90) << 44) >> 58) << 16);
        r[2].ud[0] = half(call, call.sp() + 0x92);
        r[2].ud[0] = ((r[2].ud[0] << 54) >> 58) << 24;
        r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[4] = r[16];
        r[5].ud[0] = 0x4c;
        if (call.callGuest(8, 0x121028, 0x151f8c)) // sceVif1PkAddGsAD
            return;
    L151f8c:
        r[2].ud[0] = sx(call.gpRelative(-0x7418));
        r[4] = r[16];
        r[5].ud[0] = 0x47;
        r[6].ud[0] = dword(call, r[2].uw[0]);
        if (call.callGuest(8, 0x121028, 0x151fa4)) // sceVif1PkAddGsAD
            return;
    L151fa4:
        r[2].ud[0] = sx(call.gpRelative(-0x7410));
        r[4] = r[16];
        r[5].ud[0] = 0x4e;
        r[6].ud[0] = dword(call, r[2].uw[0]);
        if (call.callGuest(8, 0x121028, 0x151fbc)) // sceVif1PkAddGsAD
            return;
    L151fbc:
        r[2].ud[0] = sx(call.gpRelative(-0x7408));
        r[4] = r[16];
        r[5].ud[0] = 0x42;
        r[6].ud[0] = dword(call, r[2].uw[0]);
        if (call.callGuest(8, 0x121028, 0x151fd4)) // sceVif1PkAddGsAD
            return;
    L151fd4:
        r[4] = r[16];
        if (call.callGuest(8, 0x120ed8, 0x151fe0)) // sceVif1PkCloseGifTag
            return;
    L151fe0:
        r[4] = r[16];
        if (call.callGuest(8, 0x120e90, 0x151fec)) // sceVif1PkCloseDirectCode
            return;
    L151fec:
    out:
        call.close(0xb0, saves);
    }
    DC_RESUMES(0x151ad0, 0x151b00, 0x151b10, 0x151b20, 0x151b38, 0x151b4c, 0x151b68, 0x151bd8, 0x151be4, 0x151bf0,
               0x151bfc, 0x151c38, 0x151ca8, 0x151cdc, 0x151ce8, 0x151cf4, 0x151d04, 0x151d14, 0x151d2c, 0x151d40,
               0x151d54, 0x151d68, 0x151d74, 0x151d80, 0x151d8c, 0x151db0, 0x151e30, 0x151e4c, 0x151ed4, 0x151e68,
               0x151e5c, 0x151f04, 0x151f14, 0x151f2c, 0x151f40, 0x151f8c, 0x151fa4, 0x151fbc, 0x151fd4, 0x151fe0,
               0x151fec);
    DC_REPLACED(0x151ad0);
}
