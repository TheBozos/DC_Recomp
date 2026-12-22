// Game state that left guest RAM (decomp/README.md, "Native state"): fields whose every reader and writer is decompiled,
// so no recompiled code reads or writes their old guest home any more. One live copy: here. The guest words are dead
// (zeroed when a state written before the move is loaded; whatever they held otherwise).
//
// Original code still runs now and then: DC_DECOMP=off or _SKIP, and the check's reference side. While it does, the
// world lives in its old guest home (copied there before, back after, the guest words then put back as they were):
// see GuestHome in core/install.cpp.
#pragma once

#include "dc/decomp/types.h"

#include <cstddef>
#include <cstdint>

namespace bozo::state
{
    class Archive;
}

namespace dc::decomp
{
    struct AttachList;
    struct C3DSprite;
    struct CBound;
    struct CCamera;
    struct CCharacter;
    struct CCloth;
    struct CCollisionData;
    struct CDataAlloc2;
    struct CDebugFont;
    struct CDngStatusData;
    struct CEditGround;
    struct CFish;
    struct CFrame;
    struct CFrameVu1;
    struct CMainChara;
    struct CMapParts;
    struct CMonstorUnit;
    struct CNPCharacter;
    struct CSaveData;
    struct CShockWave;
    struct CShot;
    struct CShotEffect;
    struct CShotEffectPack;
    struct CStockItem;
    struct CTexture;
    struct CTextureAnime;
    struct ClsMes;
    struct DngMap;
    struct DranMapField;
    struct EditMapInfo;
    struct EditPartFunction;
    struct EditPartsInfo;
    struct HaveItem;
    struct InteriorInfo;
    struct ItemPack;
    struct NameTree;
    struct PersonalBoard;
    struct SaveCharaName;
    struct ScriptStackData;
    struct ShopGood;
    struct SndInfo;
    struct VillagerInfo;
    struct WeaponHave;
    struct WorldMapPlace;

    // The name entry's state (NameSelect, 0x1DABC40..0x1DABC6C in .bss; src/nameenter.cpp): a typed record. Its
    // offsets and float bits are the original's; the two halves at + 0x12 and + 0x2A, which nothing reads, stay in
    // guest RAM.
    struct NameSelect
    {
        int16_t chara = 0;        // + 0x00: the character named (InitNameRegist's first argument)
        int16_t focus = 0;        // + 0x02: what the cursor is on: 4 the letters' table, 5..8 the buttons
        int16_t length = 0;       // + 0x04: the letters entered (at most 10)
        int16_t row = 0;          // + 0x06: the cursor's row on tables 2 and 3 (0..6; 0 on the others)
        int16_t lastCursor = 0;   // + 0x08: the cursor's cell before the last move
        int16_t table = 0;        // + 0x0A: the letters' table shown (0 or 2 by the language at the start)
        int32_t cursor = 0;       // + 0x0C: the cursor's cell in the table
        int16_t state = 0;        // + 0x10: the entry's step: 1 at the start, 2 and 6 timed, 3 done
        int32_t frames = 0;       // + 0x14: frames in the step
        Float x = 0.0f;           // + 0x18: the frame's x (100.0)
        Float y = 0.0f;           // + 0x1C: the frame's y (242.0)
        int32_t blink = 0;        // + 0x20: the cursor's blink counter
        int16_t lang = 0;         // + 0x24: GetMenuLangFlag's answer
        int16_t textureBlock = 0; // + 0x26: the menu's texture block (InitNameRegist's second argument)
        int16_t drawn = 0;        // + 0x28: set once the entry has been drawn: the keys wait for it
    };

    // The menus' cursor (SysCur, 0x1D90460..0x1D9046C in .bss; src/itemmenu.cpp, src/mainmenu.cpp, src/mapmove.cpp,
    // src/weaponmenu.cpp): a typed record. Its third word, which nothing reads, stays in guest RAM.
    struct SysCur
    {
        Float x = 0.0f; // + 0x00: the menus' cursor's x, eased toward its target
        Float y = 0.0f; // + 0x04: its y
    };

    // The fish record board's state (FishRecordMenu, 0x1D903C0..0x1D903E4 in .bss; src/fishing.cpp, src/saveusers.cpp,
    // src/weaponmenu.cpp): a typed record.
    struct FishRecordMenu
    {
        int32_t column = 0;          // + 0x00: the cursor's column on the board
        int32_t row = 0;             // + 0x04: the cursor's row
        int32_t argument = 0;        // + 0x08: the set-up's third argument (kept, never read)
        int32_t state = 0;           // + 0x0C: 0 opening, 1 closing, 2 shown
        int32_t frames = 0;          // + 0x10: frames in the state (33 to open or close)
        int32_t alpha = 0;           // + 0x14: the board's alpha (0x7E once its textures are in)
        int32_t texturesEntered = 0; // + 0x18: the board's textures are sent (FishRecordTextureEnter)
        int32_t textureBlock = 0;    // + 0x1C: the first word of the set-up's second argument: the board's texture block
        int32_t word20 = 0;          // + 0x20: its second word
    };

    // The save screen's state (SaveMenu, 0x1DA8AD0..0x1DA8B04 in .bss; src/savemenu.cpp, src/saveusers.cpp): a typed
    // record. The word at + 0x24 and the bytes after + 0x14, which nothing reads, stay in guest RAM.
    struct SaveMenu
    {
        int32_t mode = 0;      // + 0x00: the screen's mode: InitMenuSave's first argument (2 from the editor: drawn over a black fill)
        int32_t step = 0;      // + 0x04: the screen's step
        int32_t savedStep = 0; // + 0x08: the step to return to once step 19 ends (< 0: none)
        int32_t slot = 0;      // + 0x0C: the chosen slot (a config load sets it from the save's + 0x44)
        int32_t scrolled = 0;  // + 0x10: the slots' scroll, eased toward 150 - 150 * the slot
        int8_t result = 0;     // + 0x14: what the screen returns at its end
        int32_t newFile = 0;   // + 0x18: the new file board is shown (mode 0, step 1)
        int32_t word1C = 0;    // + 0x1C: set by the mode at the start; the keys read it
        int32_t message = 0;   // + 0x20: the message window's message (0xC, 0xE...)
        int32_t timer = 0;     // + 0x28: the step's frame count (cleared at the start and by the file keys)
        int32_t textureId = 0; // + 0x2C: InitMenuSave's second argument: the menu's texture
        int32_t on = 0;        // + 0x30: the menu is on: SaveMenuTextureEnter's answer, its textures loaded
    };

    // The dungeon's debug information (DebugStatus, 0x1D56460..0x1D564B4 in .bss; src/debugmenu.cpp's
    // DebugInfomationInit, IF and Draw, and its readers in the dungeon): a typed record. Its page and settings, which
    // the debug information's keys change.
    struct DebugStatus
    {
        int32_t page = 0;      // + 0x00: the debug information's page (DebugInfomationInit sets 0); MoveChara reads it
        int32_t setting04 = 0; // + 0x04: a debug setting (DebugInfomationInit sets 0)
        int32_t setting08 = 0; // + 0x08: a debug setting (DebugInfomationInit sets 0)
        int32_t setting0C = 0; // + 0x0C: a debug setting (DebugInfomationInit sets 0); DrawMapSymbol, DrawMiniMap read it
        int32_t setting10 = 0; // + 0x10: a debug setting (DebugInfomationInit sets 0); MainDraw reads it
        int32_t setting14 = 0; // + 0x14: a debug setting (DebugInfomationInit sets 1); MoveChara, autoCamTrial read it
        int32_t setting18 = 0; // + 0x18: a debug setting (DebugInfomationInit sets 0); DrawMap reads it
        int32_t setting1C = 0; // + 0x1C: a debug setting (DebugInfomationInit sets 0)
        int32_t setting20 = 0; // + 0x20: a debug setting (DebugInfomationInit sets 150)
        int32_t setting24 = 0; // + 0x24: a debug setting (DebugInfomationInit sets -1)
        int32_t setting28 = 0; // + 0x28: a debug setting (DebugInfomationInit sets 0); MainDraw reads it
        int32_t setting2C = 0; // + 0x2C: a debug setting (DebugInfomationInit sets 100); MoveChara reads it
        int32_t setting30 = 0; // + 0x30: a debug setting (DebugInfomationInit sets 0); MoveChara reads it
        int32_t setting34 = 0; // + 0x34: a debug setting (DebugInfomationInit sets 16); MoveChara reads it
        int32_t setting38 = 0; // + 0x38: a debug setting (DebugInfomationInit sets 0); MoveChara reads it
        int32_t setting3C = 0; // + 0x3C: a debug setting (DebugInfomationInit sets 16); MoveChara reads it
        int32_t setting40 = 0; // + 0x40: a debug setting (DebugInfomationInit sets 0); MoveChara reads it
        int32_t setting44 = 0; // + 0x44: a debug setting (DebugInfomationInit sets 0); MoveChara reads it
        int32_t setting48 = 0; // + 0x48: a debug setting (DebugInfomationInit sets 400)
        int32_t setting4C = 0; // + 0x4C: a debug setting (DebugInfomationInit sets 1)
        int32_t setting50 = 0; // + 0x50: a debug setting (DebugInfomationInit sets 0); BtCheckDamageProc reads it
    };

    // The battle status window's colour (StatusColor, 0x1D564B8..0x1D564C4 in .bss; src/btstatus.cpp, src/dunmain.cpp):
    // a typed record.
    struct StatusColor
    {
        Float r = 0.0f; // + 0x00: the status window's colour by the character's ailment (BtStatusErrColorSet): red
        Float g = 0.0f; // + 0x04: green
        Float b = 0.0f; // + 0x08: blue
    };

    // The opening book's state (OpenBook, 0x1DABC70..0x1DABC7E in .bss, halfwords; src/openingbook.cpp,
    // src/runscript.cpp): a typed record.
    struct OpenBook
    {
        int16_t shown = 0;        // + 0x00: the book is drawn while it is set (OpeningBookDraw); cleared at the start
        int16_t textureBlock = 0; // + 0x02: the book's texture block (the start's argument's first half; MenuTextureReload's)
        int16_t nameKind = 0;     // + 0x04: the argument's half at + 4: the name entry's argument (InitNameRegist's)
        int16_t page = 0;         // + 0x06: the book's page (cleared at the start, stepped as the pages turn)
        int16_t step = 0;         // + 0x08: the book's step (its frame switches on it)
        int16_t fade = 0;         // + 0x0A: the menu's fade (0x80 at the start; AllFadeForMenu's)
        int16_t windowWord = 0;   // + 0x0C: copied into the message window (ClsMes at 0x1DA2350, its word at + 0x16D4); cleared at the start
    };

    // The move screen's work (MenuMove, 0x1D9EDB0..0x1D9EDD0 in .bss; src/mapmove.cpp): a typed record. The word at +
    // 0x10 and the half at + 0x1A, which nothing reads, stay in guest RAM.
    struct MenuMove
    {
        int32_t mode = 0;      // + 0x00: the screen's mode: InitMenuMove's first argument (0 or 2 the town, 1 the world map, 5 opened from it, 10 the end)
        int32_t map = 0;       // + 0x04: the map chosen (MapNoTransFunc's; the cursor's row); its low half is read too
        int16_t loadedMap = 0; // + 0x08: the map to load (IsLoadMapNo's; StartLoadWorldMap's)
        int16_t speed = 0;     // + 0x0A: its speed (0xF at the start)
        int16_t mapHalf = 0;   // + 0x0C: the map's low half, kept at the start
        int16_t message = 0;   // + 0x0E: the message shown (the keys act while it is set)
        int32_t argument = 0;  // + 0x14: InitMenuMove's second argument
        int16_t step = 0;      // + 0x18: the screen's step (a jump table of 8; 1 at the start)
        int32_t frames = 0;    // + 0x1C: the frames since the start (the keys wait for 21)
    };

    // The town menu's cursor (EdCur, 0x1D9EF50..0x1D9EF5C in .bss; src/editmenu.cpp): a typed record.
    struct EdCur
    {
        Float x = 0.0f; // + 0x00: the town menu's cursor's x (48.0 at EditMenuInit)
        Float y = 0.0f; // + 0x04: its y (76.0 at EditMenuInit)
        int8_t row = 0; // + 0x08: the row it is on (EditMenuSelect's keys)
    };

    // The town's edit status (EditMenuStatus, 0x1D19BD0..0x1D19BEC in .bss; the town's edit, menu and Atla routines): a
    // typed record. The words nothing reads stay in guest RAM.
    struct EditMenuStatus
    {
        int32_t mode = 0; // + 0x00: the town's edit mode (EditLoop switches on it; 5 the Atla's move, 0 none)
        int32_t part = 0; // + 0x04: the part in the cursor (the cursor's part takes it)
        int32_t atla = 0; // + 0x10: the Atla chosen (its half at + 0xDE; EditLoop adds 0xC8)
    };

    // The town's player and event points (EdExchangeInfo, 0x1D19BB0..0x1D19BCC in .bss; the town's routines): a typed
    // record.
    struct EdExchangeInfo
    {
        Pointer<CCharacter> chara;  // + 0x00: the character the town's player is (the interior's character takes it; EdMoveVillager's)
        Pointer<CEditGround> word0C; // + 0x0C: read by the event points (EdGetEvent, EdSearchEvent, EdEventPointDraw) and EdMoveVillager
        Pointer<CFrame> word10; // + 0x10: EdEventPointDraw's and EditLoop's
        Pointer<C3DSprite> word14; // + 0x14: EdEventPointDraw's and EditLoop's
        Pointer<CCamera> word18; // + 0x18: EdMoveVillager's and EditLoop's
    };

    // The battle menu's character ring (MenuChara, 0x1D90470..0x1D9047C in .bss; src/mainmenu.cpp): a typed record.
    struct MenuChara
    {
        int16_t chara = 0;  // + 0x00: the character in focus in the battle menu's ring (0..5)
        int8_t count = 0;   // + 0x02: the characters in the ring (6 at the start)
        int8_t state = 0;   // + 0x03: the ring's state (0 still, 1 opening, 2, 3 turning, 4, 5)
        Float frame = 0.0f; // + 0x04: the state's progress (+ 1.0 a frame)
        int32_t wait = 0;   // + 0x08: the frames waited before the change is taken
    };

    // The town event's record (EastKing, 0x1DAA840..0x1DAA85C in .bss; src/eastking.cpp, src/saveusers.cpp,
    // src/stockitem.cpp): a typed record. The halves at + 4..+ 0xA, which nothing reads, stay in guest RAM.
    struct EastKing
    {
        int32_t argument = 0; // + 0x00: the word InitEastKingEvent's second argument points to
        int16_t which = 0;    // + 0x0A: the event's number (InitEastKingEvent's first argument)
        int16_t ready = 0;    // + 0x0C: set once its textures and music are in (cleared at the start)
        int32_t buffer = 0;  // + 0x10: the event's file buffer (MenuCalcBufAlignment's; LoadFileBG reads into it)
        int16_t state = 0;    // + 0x14: the event's state (1, 2, 4)
        int32_t frames = 0;   // + 0x18: the state's frame count
    };

    // The town event's message (EastKingMsg, 0x1DAA860..0x1DAA86C in .bss; the same routines): a typed record.
    struct EastKingMsg
    {
        int16_t message = 0; // + 0x00: the message shown (100 + 20 * the event's number at the start, then the next one)
        int16_t half02 = 0;  // + 0x02: cleared at the start
        int16_t shown = 0;   // + 0x04: the message window is up
        int16_t level = 0;   // + 0x0A: its fade level (0..128)
    };

    // The fish exchange menu's state (FishMenu, 0x1D90390..0x1D903B8 in .bss; src/fishing.cpp, src/saveusers.cpp): a
    // typed record, its fields named by offset where their role is not yet known.
    struct FishMenu
    {
        int16_t textureBlock = 0; // + 0x00: the menu's texture block (FishMenuTextureLoad's entries); used by ExitFishingExchange, FishExchangeItemDraw, FishMenuTextureLoad, FishRecordViewBoard, InitFishingExchange
        int16_t half02 = 0;       // + 0x02: used by InitFishingExchange
        int16_t loaded = 0;       // + 0x04: its textures are loaded (FishMenuTextureLoad answers 1 while set); used by FishMenuTextureLoad, FishingExchangeDraw, FishingExchangeKey, InitFishingExchange
        int16_t half06 = 0;       // + 0x06: used by FishingExchangeKey
        int32_t word08 = 0;       // + 0x08: used by ExitFishingExchange, FishExchangeItemDraw, FishingExchangeKey, InitFishingExchange
        int32_t word0C = 0;       // + 0x0C: used by FishExchangeItemDraw, FishMenuTextureLoad, FishingExchangeKey
        int16_t half10 = 0;       // + 0x10: used by InitFishingExchange
        int16_t half12 = 0;       // + 0x12: used by FishExchangeItemDraw, FishingExchangeKey, InitFishingExchange
        int16_t half14 = 0;       // + 0x14: used by FishExchangeItemDraw, FishingExchangeKey, InitFishingExchange
        int16_t half16 = 0;       // + 0x16: used by FishExchangeItemDraw, FishingExchangeDraw, FishingExchangeKey, InitFishingExchange
        int16_t half18 = 0;       // + 0x18: used by FishExchangeItemDraw, FishingExchangeKey, InitFishingExchange
        int32_t word20 = 0;       // + 0x20: used by FishingExchangeDraw, FishingExchangeKey, InitFishingExchange
        int32_t buffer = 0;       // + 0x24: the menu's file buffer (InitFishingExchange aligns it past the file); used by InitFishingExchange
    };

    struct World
    {
        int16_t escapeDungeon = 0;     // was 0x2A2D54 (gp - 0x6A9C, .sbss): leaving the dungeon by an escape item
        int16_t interiorOut = 0;       // was 0x2A2D58 (gp - 0x6A98, .sbss): leaving an interior to the town
        int32_t keyMode = 0xffff;     // was 0x2A1F14 (gp - 0x78DC, .sdata = 0xFFFF): the town's enabled buttons
        uint32_t playTimeCounting = 1; // was 0x2A1E94 (gp - 0x795C, .sdata = 1): PlayTimeCount adds frames while set
        int16_t menuCharaEffectRead = 0; // was 0x2A2DD0 (gp - 0x6A20, .sbss): the menu's character effect is loaded
        int16_t oldEffectKind = 0;       // was 0x2A2DD4 (gp - 0x6A1C, .sbss): written, never read
        int32_t nowTestNo = 1;           // was 0x2A20D8 (gp - 0x7718, .sdata = 1): GetNowTestNo's answer, never written
        int32_t saveFrameImage = 0;      // was 0x2A27AC (gp - 0x7044, .sbss): the editor's frame image waits to be saved
        // The system message (src/sysmes.cpp): the window's message and where it is drawn, and its timing.
        int32_t systemMes = -1;     // was 0x2A1EF0 (gp - 0x7900, .sdata = -1): the message shown, none when <= 0
        int32_t systemMesPos = 8;   // was 0x2A1EF4 (gp - 0x78FC, .sdata = 8): the window's position (+ 0x54)
        int32_t systemMesLeft = 0;  // was 0x2A265C (gp - 0x7194, .sbss): frames left (1: cleared at the next step)
        int32_t systemMesDelay = 0; // was 0x2A2660 (gp - 0x7190, .sbss): frames before it shows
        int32_t systemMesWait = 0;  // was 0x2A2664 (gp - 0x718C, .sbss): 2 frames left wait for the button
        // The sine table's (src/trig.cpp), as float bits.
        Float sinSize = 1024.0f;  // was 0x2A1E80 (gp - 0x7970, .sdata = 1024.0): its steps
        Float sinSteps = 162.97466f; // was 0x2A1E84 (gp - 0x796C, .sdata = 1024 / 2pi): steps per radian
        // The town editor's messages (src/edmes.cpp): its system message and its help line, one window.
        int32_t edSystemMes = -1;    // was 0x2A1F48 (gp - 0x78A8, .sdata = -1): the system message, none when <= 0
        int32_t edHelpMes = -1;      // was 0x2A1F4C (gp - 0x78A4, .sdata = -1): the help line's message
        int32_t edSystemMesLeft = 0; // was 0x2A276C (gp - 0x7084, .sbss): the system message's frames left
        int32_t edSystemMesPos = 0;  // was 0x2A2770 (gp - 0x7080, .sbss): the window's position (+ 0x54)
        int32_t edHelpIconX = 0;     // was 0x2A2774 (gp - 0x707C, .sbss): the window's + 0x9C
        int32_t edHelpIconY = 0;     // was 0x2A2778 (gp - 0x7078, .sbss): the window's + 0xA0
        int32_t edHelpX = 0;         // was 0x2A277C (gp - 0x7074, .sbss): the window's x
        int32_t edHelpY = 0;         // was 0x2A2780 (gp - 0x7070, .sbss): the window's y
        int32_t edHelpDelay = 0;     // was 0x2A2784 (gp - 0x706C, .sbss): frames before the messages show
        int32_t edSystemMesWait = 0; // was 0x2A2788 (gp - 0x7068, .sbss): 2 frames left wait for the button
        int32_t edHelpMesLeft = 0;   // was 0x2A278C (gp - 0x7064, .sbss): the help line's frames left (< 0: stays)
        int32_t edBuildHelpLeft = 0; // was 0x2A2790 (gp - 0x7060, .sbss): frames before the build mode's line shows
        int32_t edMoveHelpLeft = 0;  // was 0x2A2794 (gp - 0x705C, .sbss): frames before the move mode's line shows
        // The pad's read (src/gamepad.cpp, pad_button_read): the buttons last read (active high) and its guard.
        uint16_t padLastButtons = 0; // was 0x2A23A0 (gp - 0x7450, .sbss, a half)
        int8_t padLastStarted = 0;  // was 0x2A23A4 (gp - 0x744C, .sbss): a byte
        // The background music (src/bgm.cpp); SndBgmInit sets bgmNo to -1 at boot.
        int32_t bgmNo = 0;            // was 0x2A25F4 (gp - 0x71FC, .sbss): the loaded tune, -1 none
        int32_t bgmState = 0;         // was 0x2A25F8 (gp - 0x71F8, .sbss): 0 stopped, 1 playing, 2 paused
        int32_t bgmVol = 0;           // was 0x2A25FC (gp - 0x71F4, .sbss): its volume, 0..127
        int32_t bgmFade = 0;          // was 0x2A2600 (gp - 0x71F0, .sbss): 1 fading in, -1 out, 0 none
        Float bgmFadeVol = 0.0f;      // was 0x2A2604 (gp - 0x71EC, .sbss): the fade's volume (a PS2 float's bits)
        Float bgmFadeStep = 0.0f;     // was 0x2A2608 (gp - 0x71E8, .sbss): its step a frame
        int32_t bgmFadeTo = 0;        // was 0x2A260C (gp - 0x71E4, .sbss): its target volume
        // The rest of the sound module's (src/sound.cpp); SndInitialize sets most to -1 at boot.
        int32_t sndReadBuffer = 0; // was 0x2A25E0 (gp - 0x7210, .sbss): whole files' read buffer
        int32_t sndBgmLocked = 0; // was 0x2A25E4 (gp - 0x720C, .sbss): nonzero: no music (never set)
        int32_t sndSetDirty = 0;  // was 0x2A25E8 (gp - 0x7208, .sbss): cleared, never read
        int32_t sndSetNo = 0;     // was 0x2A25EC (gp - 0x7204, .sbss): the loaded sound set, -1 none
        int32_t sndVoiceNo = 0;   // was 0x2A25F0 (gp - 0x7200, .sbss): the voice set (SEs 400-499)
        int32_t ambientNo = 0;    // was 0x2A2610 (gp - 0x71E0, .sbss): the ambience sequence, -1 none
        int32_t ambientVol = 0;   // was 0x2A2614 (gp - 0x71DC, .sbss): its volume
        int32_t ambientPlaying = 0; // was 0x2A2618 (gp - 0x71D8, .sbss): 1 while it plays
        int32_t sndSPSeNo = 0;    // was 0x2A261C (gp - 0x71D4, .sbss): the loaded SP SE set, -1 none
        int32_t sndSeMapTable = 0; // was 0x2A2620 (gp - 0x71D0, .sbss): the set's map SEs (300-399)
        int32_t sndSeBankTable = 0; // was 0x2A2624 (gp - 0x71CC, .sbss): the set's SE bank (100-299)
        int32_t bgmBgNo = 0;      // was 0x2A2628 (gp - 0x71C8, .sbss): music read in the background
        int32_t bgmBgTo = 0;      // was 0x2A262C (gp - 0x71C4, .sbss): where to
        int32_t sndSetBgNo = 0;   // was 0x2A2630 (gp - 0x71C0, .sbss): sound set read in the background
        int32_t sndSetBgTo = 0;   // was 0x2A2634 (gp - 0x71BC, .sbss): where to
        int32_t sndVoiceBgNo = 0; // was 0x2A2638 (gp - 0x71B8, .sbss): voice set read in the background
        int32_t sndVoiceBgTo = 0; // was 0x2A263C (gp - 0x71B4, .sbss): where to
        int32_t sndSPSeBgNo = 0;  // was 0x2A2640 (gp - 0x71B0, .sbss): SP SE set read in the background
        int32_t sndSPSeBgTo = 0;  // was 0x2A2644 (gp - 0x71AC, .sbss): where to
        int32_t sndInitDone = 0;  // was 0x2A2648 (gp - 0x71A8, .sbss): SndInit has run
        int32_t sePlayed = 0;     // was 0x2A264C (gp - 0x71A4, .sbss): cleared, never read
        int8_t sePlayFirst = 0;  // was 0x2A2650 (gp - 0x71A0, .sbss): a byte: an SE has played
        int32_t sndInfoCount = 0; // was 0x2A2654 (gp - 0x719C, .sbss): cleared, never read
        Pointer<SndInfo> sndInfo;      // was 0x2A2658 (gp - 0x7198, .sbss): the SND_INFO the tags fill
        // The town editor's fade and opened item box (src/edscreen.cpp).
        int32_t edFadeDir = 0;        // was 0x2A29F8 (gp - 0x6DF8, .sbss): 1 fading in, -1 out, 0 none
        int32_t edFadeDone = 0;       // was 0x2A29FC (gp - 0x6DF4, .sbss): the fade has ended
        Float edFadeStep = 0.0f;      // was 0x2A2A00 (gp - 0x6DF0, .sbss): alpha a frame
        int32_t itemBoxOpening = 0;   // was 0x2A2798 (gp - 0x7058, .sbss): the item box opens
        int32_t itemBoxShut = 0;      // was 0x2A279C (gp - 0x7054, .sbss): (never set)
        int32_t itemBoxFrames = 0;    // was 0x2A27A0 (gp - 0x7050, .sbss): frames left
        Pointer<CFrame> itemBoxFrame;     // was 0x2A27A4 (gp - 0x704C, .sbss): the box, a CFrameVu1
        Pointer<CFrameVu1> itemBoxItem;      // was 0x2A27A8 (gp - 0x7048, .sbss): the item, a CFrameVu1
        // The background file reads (src/readbg.cpp).
        int32_t readBgFrame = 0;      // was 0x2A24F4 (gp - 0x72FC, .sbss): the vsync last served
        int32_t readBgFrames = 0;     // was 0x2A24F8 (gp - 0x72F8, .sbss): frames since a read started
        // The battle music's mix (src/bgm.cpp).
        int32_t battleMusicOn = 0;    // was 0x2A2BD8 (gp - 0x6C18, .sbss): enemies are near
        int32_t battleMusicWait = 0;  // was 0x2A2BDC (gp - 0x6C14, .sbss): frames before it falls (never set)
        Float battleMusicLevel = 0.0f; // was 0x2A2BE0 (gp - 0x6C10, .sbss): 0..cap
        // The cloth being set up (src/cloth.cpp).
        Pointer<CCloth> clothCloth;       // was 0x2A24FC (gp - 0x72F4, .sbss): the CCloth
        Pointer<CBound> clothBoundTail;   // was 0x2A2500 (gp - 0x72F0, .sbss): its last CBound
        Pointer<CFrameVu1> clothFrame;       // was 0x2A2504 (gp - 0x72EC, .sbss): the CFrameVu1 it hangs from
        Pointer<CDataAlloc2> clothAlloc;       // was 0x2A2508 (gp - 0x72E8, .sbss): the CDataAlloc2<1> it is made in
        // The texture-animation script being run (src/texanime.cpp).
        Pointer<CTextureAnime> texAnime;         // was 0x2A2684 (gp - 0x716C, .sbss): the CTextureAnime
        int32_t texAnimeGroup = 0;    // was 0x2A2688 (gp - 0x7168, .sbss): the group its data fill
        // The disc's files (src/files.cpp).
        int32_t fileCount = 0;        // was 0x2A24E4 (gp - 0x730C, .sbss): DATA.HD2's records
        Pointer<int> filePack;         // was 0x2A24E8 (gp - 0x7308, .sbss): the pack last loaded
        Pointer<NameTree> fileTree;         // was 0x2A24EC (gp - 0x7304, .sbss): the names' tree (its root)
        int32_t fileDataSector = 0;   // was 0x2A24F0 (gp - 0x7300, .sbss): DATA.DAT's first sector
        // The map's small effects (src/effects.cpp).
        int32_t effectFrame = 0;      // was 0x2A266C (gp - 0x7184, .sbss): frames counted
        int32_t effectSmokeTex = 0;   // was 0x2A2670 (gp - 0x7180, .sbss): the smoke's CTexture
        int32_t effectSprayTex = 0;   // was 0x2A2674 (gp - 0x717C, .sbss): the spray's
        int32_t effectHamonTex = 0;   // was 0x2A2678 (gp - 0x7178, .sbss): the ripple's
        // An event's coordinates (src/worldcoord.cpp).
        int32_t worldCoordSet = 0;    // was 0x2A2A34 (gp - 0x6DBC, .sbss): set (the positions map through them)
        // The script's dungeon map (src/dungeonmap.cpp).
        int32_t dungeonMap = 0;       // was 0x2A2BE8 (gp - 0x6C08, .sbss): its number
        // The motion being applied (src/motionproc.cpp).
        int32_t motionBase = 0;       // was 0x2A25A0 (gp - 0x7250, .sbss): its data's base address
        // The menu's character model (src/menuchara.cpp).
        int32_t menuCharaSlot = 0;    // was 0x2A2DE4 (gp - 0x6A0C, .sbss): its pack's background-read slot
        // The town editor's thunder (src/thunder.cpp).
        int32_t thunderFlash = 0;     // was 0x2A274C (gp - 0x70A4, .sbss): frames of the flash left
        int32_t thunderSeen = 0;      // was 0x2A2750 (gp - 0x70A0, .sbss): the first has struck
        int32_t thunderWait = 0;      // was 0x2A2754 (gp - 0x709C, .sbss): frames to the next
        // The town editor's event points on the ground (src/edevent.cpp).
        int8_t edEventPolyMade = 0;  // was 0x2A29F4 (gp - 0x6DFC, .sbss, a byte): its character is made
        // The weapon menu's attach mode (src/weaponmenu.cpp).
        int32_t weaponMenuAttachClear = 0; // was 0x2A2D98 (gp - 0x6A58, .sbss): cleared each frame, never read
        // was 0x2A2DE0 (gp - 0x6A10, .sbss): the weapon menu's model build buffer (EnterWeaponModel sets it)
        uint32_t weaponModelBuildBuffer = 0;
        // The menus' window frame (src/menuwaku.cpp).
        int32_t menuWakuFrame = 0;    // was 0x2A2EEC (gp - 0x6904, .sbss): the corners' cycle, 0..29
        int8_t menuWakuStarted = 0;  // was 0x2A2EF0 (gp - 0x6900, .sbss, a byte)
        // The memory card's type search (src/memcard.cpp).
        int32_t mcWasFormatted = 0;   // was 0x2A2E84 (gp - 0x696C, .sbss): formatted when the search began
        // CTextureManager::EnterTexture (src/texture.cpp).
        int32_t textureEnterBase = 0;    // was 0x2A2470 (gp - 0x7380, .sbss): 0x3E80 from the first call, never read
        int8_t textureEnterStarted = 0; // was 0x2A2474 (gp - 0x737C, .sbss, a byte)
        // The town editor's part cursor (src/partscursor.cpp).
        int32_t partsCursorWord = 0;    // was 0x2A2B20 (gp - 0x6CD0, .sbss): -1 from the first call, never read
        int8_t partsCursorStarted = 0; // was 0x2A2B24 (gp - 0x6CCC, .sbss, a byte)
        // The opening's book (src/openingbook.cpp).
        int32_t openingBookBuffer = 0;  // was 0x2A2FCC (gp - 0x6824, .sbss): the name entry's buffer, after the file
        // The memory card's save directory (src/memcard.cpp: MakeDir).
        int32_t mcDirFile = 0;    // was 0x2A2E88 (gp - 0x6968, .sbss): the listed file being written, -1 before
        int8_t mcDirStarted = 0; // was 0x2A2E8C (gp - 0x6964, .sbss, a byte)
        // The map's animated objects (src/objanime.cpp).
        int32_t objAnimeStopped = 0; // was 0x2A267C (gp - 0x7174, .sbss): every sequence held
        // The sound driver's EE side (src/csound.cpp).
        int32_t csoundIopBuffer = 0;   // was 0x2A2588 (gp - 0x7268, .sbss): the IOP buffer ezMidi gave
        int32_t csoundClearedWord = 0; // was 0x2A258C (gp - 0x7264, .sbss): cleared by Init, never read
        int32_t csoundFirstWord = 0;   // was 0x2A2590 (gp - 0x7260, .sbss): cleared at the first Init, never read
        int8_t csoundStarted = 0;     // was 0x2A2594 (gp - 0x725C, .sbss, a byte)
        // The menus' sort orders (src/seiton.cpp): the order each list's sort command is on.
        int32_t seitonShopItem = 1;      // was 0x2A2000 (gp - 0x77F0, .sdata = 1)
        int32_t seitonShopAttach = 1;    // was 0x2A2004 (gp - 0x77EC, .sdata = 1)
        int32_t seitonAtoraTip = 1;      // was 0x2A2148 (gp - 0x76A8, .sdata = 1)
        int32_t seitonItem = 1;          // was 0x2A21B0 (gp - 0x7640, .sdata = 1)
        int32_t seitonAttach = 1;        // was 0x2A21B4 (gp - 0x763C, .sdata = 1)
        int32_t seitonChargeItem = 1;    // was 0x2A2218 (gp - 0x75D8, .sdata = 1): the stock's
        int32_t seitonChargeAttach = 1;  // was 0x2A221C (gp - 0x75D4, .sdata = 1): the stock's
        // The town editor's river check (src/riverchain.cpp).
        int32_t riverPartExtra = 0;  // was 0x2A2728 (gp - 0x70C8, .sbss): the kind of the part last looked at
        int8_t riverPartStarted = 0; // was 0x2A272C (gp - 0x70C4, .sbss, a byte)
        // A model file's load (src/mds.cpp).
        int32_t mdsVisualSize = 0; // was 0x2A2390 (gp - 0x7460, .sbss): the visuals' packets, added up
        int32_t mdsFrameCount = 0; // was 0x2A2394 (gp - 0x745C, .sbss): the last file's frames
        int32_t mdsLoaded = 0;     // was 0x2A2398 (gp - 0x7458, .sbss): 0 while a file loads, 1 after
        int8_t mdsStarted = 0;    // was 0x2A239C (gp - 0x7454, .sbss, a byte)
        // The town editor's debug print (src/eddebug.cpp).
        int32_t edDebugOn = 1;     // was 0x2A1F24 (gp - 0x78CC, .sdata = 1): EdDDebug turns it off
        Pointer<CDebugFont> edDebugFont;  // was 0x2A2740 (gp - 0x70B0, .sbss): the CDebugFont (guest)
        int32_t edDebugFrame = 0;  // was 0x2A2744 (gp - 0x70AC, .sbss): frames drawn
        int8_t edDebugStarted = 0; // was 0x2A2748 (gp - 0x70A8, .sbss, a byte)
        // The in-game manual (src/menumanual.cpp).
        Pointer<ClsMes> manualMes; // was 0x2A2F9C (gp - 0x6854, .sbss): its message object (guest, 0x1DA9080)
        // The main menu's options (src/optionmenu.cpp).
        uint32_t optionTexture = 0;     // was 0x2A2EC8 (gp - 0x6928, .sbss): their texture (guest CTexture)
        int32_t optionBlink = 0;        // was 0x2A2F08 (gp - 0x68E8, .sbss): the cursor's breathing, 0..29
        int8_t optionBlinkStarted = 0; // was 0x2A2F0C (gp - 0x68E4, .sbss, a byte)
        int32_t optionSpin = 0;         // was 0x2A2F10 (gp - 0x68E0, .sbss): the cursor's mark's turn
        int8_t optionSpinStarted = 0;  // was 0x2A2F14 (gp - 0x68DC, .sbss, a byte)
        // The save menu (src/savemenu.cpp).
        uint32_t saveTexture = 0;     // was 0x2A2EC4 (gp - 0x692C, .sbss): its texture (guest CTexture)
        int32_t saveBlink = 0;        // was 0x2A2F18 (gp - 0x68D8, .sbss): the cursor's breathing
        int8_t saveBlinkStarted = 0; // was 0x2A2F1C (gp - 0x68D4, .sbss, a byte)
        // A character's info file being read (src/readinfo.cpp).
        int32_t infoAlloc = 0; // was 0x2A247C (gp - 0x7374, .sbss): the model allocator (CDataAlloc2<1>)
        Pointer<CDataAlloc2> infoMotionAlloc; // was 0x2A2480 (gp - 0x7370, .sbss): the motions' allocator
        int32_t infoAllocC = 0; // was 0x2A2484 (gp - 0x736C, .sbss): the third allocator argument, kept, never read
        int32_t infoAllocD = 0; // was 0x2A2488 (gp - 0x7368, .sbss): the fourth, kept, never read
        int32_t infoTextureBlock = 0; // was 0x2A248C (gp - 0x7364, .sbss): the texture block
        Pointer<CCharacter> infoChara; // was 0x2A2490 (gp - 0x7360, .sbss): the CCharacter being read
        int32_t infoVertexAnime = 0; // was 0x2A2494 (gp - 0x735C, .sbss): the model has vertex animation
        int32_t infoFlags = 0; // was 0x2A2498 (gp - 0x7358, .sbss): the flags argument
        int32_t infoShadowVertexAnime = 0; // was 0x2A249C (gp - 0x7354, .sbss): the shadow has vertex animation
        Pointer<int> infoPack; // was 0x2A24A0 (gp - 0x7350, .sbss): the pack (GetPackFile)
        int32_t infoKeyLast = 0; // was 0x2A24A4 (gp - 0x734C, .sbss): the motion's keys read
        int32_t infoKeyStart = 0; // was 0x2A24A8 (gp - 0x7348, .sbss): the motion's first key frame
        int32_t infoKeyCount = 0; // was 0x2A24AC (gp - 0x7344, .sbss): the motion's key count
        Pointer<int> infoKeys; // was 0x2A24B0 (gp - 0x7340, .sbss): the motion's keys
        int32_t infoClothCount = 0; // was 0x2A24B4 (gp - 0x733C, .sbss): the cloths made
        int32_t infoMotion = 0; // was 0x2A24B8 (gp - 0x7338, .sbss): the motion being read
        int32_t infoShadowMotion = 0; // was 0x2A24BC (gp - 0x7334, .sbss): the motion has a shadow
        // was 0x2A24C0 (gp - 0x7330, .sbss): the texture block is kept (not deleted before loading)
        int32_t infoKeepTextures = 0;
        int32_t infoMdtCount = 0; // was 0x2A24C4 (gp - 0x732C, .sbss): the MDT names given
        int32_t infoDbuffCount = 0; // was 0x2A24C8 (gp - 0x7328, .sbss): the double-buffer names given
        int32_t infoShadowMdtCount = 0; // was 0x2A24CC (gp - 0x7324, .sbss): the shadow's MDT names
        int32_t infoShadowDbuffCount = 0; // was 0x2A24D0 (gp - 0x7320, .sbss): the shadow's double-buffer names
        int32_t infoUnusedA = 0; // was 0x2A24D4 (gp - 0x731C, .sbss): cleared, never read
        int32_t infoUnusedB = 0; // was 0x2A24D8 (gp - 0x7318, .sbss): cleared, never read
        int32_t infoFile = 0; // was 0x2A24DC (gp - 0x7314, .sbss): the info file
        int32_t infoFileSize = 0; // was 0x2A24E0 (gp - 0x7310, .sbss): its size
        // The battle's system event script (src/btsystemscript.cpp).
        uint32_t btSystemScript = 0; // was 0x2A3600 (gp - 0x61F0, .sbss): where it was loaded (guest)
        // The dungeon overlay's unit effects (src/dununit.cpp).
        // was 0x2A36D8 (gp - 0x6118, .sbss): the cursor's size, its low byte the sprites' alpha
        uint32_t targetCursorSize = 0;
        int8_t targetCursorStarted = 0; // was 0x2A36DC (gp - 0x6114, .sbss): a byte
        Float damageColor = 0.0f; // was 0x2A36E0 (gp - 0x6110, .sbss): the flash's colour (a float)
        int8_t damageColorStarted = 0; // was 0x2A36E4 (gp - 0x610C, .sbss): a byte
        Float damagePhase = 0.0f; // was 0x2A36E8 (gp - 0x6108, .sbss): its phase (a float)
        int8_t damagePhaseStarted = 0; // was 0x2A36EC (gp - 0x6104, .sbss): a byte
        int32_t damageOn = 0; // was 0x2A36F0 (gp - 0x6100, .sbss): it runs
        Float ambientPeriod = 0.0f; // was 0x2A36F4 (gp - 0x60FC, .sbss): the pulse's period (a float)
        Float ambientPhase = 0.0f; // was 0x2A36F8 (gp - 0x60F8, .sbss): its phase (a float)
        int32_t ambientCount = 0; // was 0x2A36FC (gp - 0x60F4, .sbss): its turns left
        int32_t ambientOn = 0; // was 0x2A3700 (gp - 0x60F0, .sbss): it runs
        // The title overlay's smoke and scrolling textures (src/titlesmoke.cpp).
        int32_t titleSmokeCount = 0; // was 0x2A3114 (gp - 0x66DC, .sbss): the first title smoke's frame, 0..7
        int8_t titleSmokeStarted = 0; // was 0x2A3118 (gp - 0x66D8, .sbss): a byte
        int32_t titleScrollOffset = 0; // was 0x2A3174 (gp - 0x667C, .sbss): the first title scroll's position in pixels
        int8_t titleScrollOffsetStarted = 0; // was 0x2A3178 (gp - 0x6678, .sbss): a byte
        Float titleScroll = 0.0f; // was 0x2A317C (gp - 0x6674, .sbss): its position (a float)
        int8_t titleScrollStarted = 0; // was 0x2A3180 (gp - 0x6670, .sbss): a byte
        int32_t titleSmoke2Count = 0; // was 0x2A3258 (gp - 0x6598, .sbss): the second title smoke's frame, 0..7
        int8_t titleSmoke2Started = 0; // was 0x2A325C (gp - 0x6594, .sbss): a byte
        // was 0x2A3260 (gp - 0x6590, .sbss): the second title scroll's position in pixels
        int32_t titleScroll2Offset = 0;
        Float titleScroll2 = 0.0f; // was 0x2A3264 (gp - 0x658C, .sbss): its position (a float)
        // The title's instructions screen (src/setsumei.cpp).
        int32_t setsumeiBlinkA = 0; // was 0x2A32F0 (gp - 0x6500, .sbss): the first blink clock's frame, 0..30
        uint8_t setsumeiBlinkAStarted = 0; // was 0x2A32F4 (gp - 0x64FC, .sbss): a byte
        int32_t setsumeiBlinkAStep = 0; // was 0x2A32F8 (gp - 0x64F8, .sbss): its step, 0..1
        uint8_t setsumeiBlinkAStepStarted = 0; // was 0x2A32FC (gp - 0x64F4, .sbss): a byte
        int32_t setsumeiBlinkB = 0; // was 0x2A3300 (gp - 0x64F0, .sbss): the second blink clock's frame
        uint8_t setsumeiBlinkBStarted = 0; // was 0x2A3304 (gp - 0x64EC, .sbss): a byte
        int32_t setsumeiBlinkBStep = 0; // was 0x2A3308 (gp - 0x64E8, .sbss): its step, 0..2
        uint8_t setsumeiBlinkBStepStarted = 0; // was 0x2A330C (gp - 0x64E4, .sbss): a byte
        int32_t setsumeiAlphaA = 0; // was 0x2A3310 (gp - 0x64E0, .sbss): the first clock's first group's alpha
        uint8_t setsumeiAlphaAStarted = 0; // was 0x2A3314 (gp - 0x64DC, .sbss): a byte
        int32_t setsumeiAlphaB = 0; // was 0x2A3318 (gp - 0x64D8, .sbss): its second group's
        uint8_t setsumeiAlphaBStarted = 0; // was 0x2A331C (gp - 0x64D4, .sbss): a byte
        int32_t setsumeiAlphaC0 = 0; // was 0x2A3320 (gp - 0x64D0, .sbss): the second clock's first group's alpha
        uint8_t setsumeiAlphaC0Started = 0; // was 0x2A3324 (gp - 0x64CC, .sbss): a byte
        int32_t setsumeiAlphaC1 = 0; // was 0x2A3328 (gp - 0x64C8, .sbss): its second group's
        uint8_t setsumeiAlphaC1Started = 0; // was 0x2A332C (gp - 0x64C4, .sbss): a byte
        int32_t setsumeiAlphaC2 = 0; // was 0x2A3330 (gp - 0x64C0, .sbss): its third group's
        uint8_t setsumeiAlphaC2Started = 0; // was 0x2A3334 (gp - 0x64BC, .sbss): a byte
        Float setsumeiX1 = 0.0f; // was 0x2A3338 (gp - 0x64B8, .sbss): the first homing object's x (a float)
        uint8_t setsumeiX1Started = 0; // was 0x2A333C (gp - 0x64B4, .sbss): a byte
        Float setsumeiY1 = 0.0f; // was 0x2A3340 (gp - 0x64B0, .sbss): its y
        uint8_t setsumeiY1Started = 0; // was 0x2A3344 (gp - 0x64AC, .sbss): a byte
        Float setsumeiAngle1 = 0.0f; // was 0x2A3348 (gp - 0x64A8, .sbss): its heading
        uint8_t setsumeiAngle1Started = 0; // was 0x2A334C (gp - 0x64A4, .sbss): a byte
        Float setsumeiX2 = 0.0f; // was 0x2A3350 (gp - 0x64A0, .sbss): the second homing object's x
        uint8_t setsumeiX2Started = 0; // was 0x2A3354 (gp - 0x649C, .sbss): a byte
        Float setsumeiY2 = 0.0f; // was 0x2A3358 (gp - 0x6498, .sbss): its y
        uint8_t setsumeiY2Started = 0; // was 0x2A335C (gp - 0x6494, .sbss): a byte
        Float setsumeiAngle2 = 0.0f; // was 0x2A3360 (gp - 0x6490, .sbss): its heading
        uint8_t setsumeiAngle2Started = 0; // was 0x2A3364 (gp - 0x648C, .sbss): a byte
        Float setsumeiX3 = 0.0f; // was 0x2A3368 (gp - 0x6488, .sbss): the third homing object's x
        uint8_t setsumeiX3Started = 0; // was 0x2A336C (gp - 0x6484, .sbss): a byte
        Float setsumeiY3 = 0.0f; // was 0x2A3370 (gp - 0x6480, .sbss): its y
        uint8_t setsumeiY3Started = 0; // was 0x2A3374 (gp - 0x647C, .sbss): a byte
        Float setsumeiAngle3 = 0.0f; // was 0x2A3378 (gp - 0x6478, .sbss): its heading
        uint8_t setsumeiAngle3Started = 0; // was 0x2A337C (gp - 0x6474, .sbss): a byte
        Float setsumeiX4 = 0.0f; // was 0x2A3380 (gp - 0x6470, .sbss): the first flying object's x
        uint8_t setsumeiX4Started = 0; // was 0x2A3384 (gp - 0x646C, .sbss): a byte
        Float setsumeiY4 = 0.0f; // was 0x2A3388 (gp - 0x6468, .sbss): its y
        uint8_t setsumeiY4Started = 0; // was 0x2A338C (gp - 0x6464, .sbss): a byte
        Float setsumeiX5 = 0.0f; // was 0x2A3390 (gp - 0x6460, .sbss): the second flying object's x
        uint8_t setsumeiX5Started = 0; // was 0x2A3394 (gp - 0x645C, .sbss): a byte
        Float setsumeiY5 = 0.0f; // was 0x2A3398 (gp - 0x6458, .sbss): its y
        uint8_t setsumeiY5Started = 0; // was 0x2A339C (gp - 0x6454, .sbss): a byte
        // The town editor's buttons and the pressed button's bounce (src/editbutton.cpp).
        int32_t editButtonSelect = -1; // was 0x2A1F10 (gp - 0x78E0, .sdata = -1): the selection, none -1
        uint32_t editButtonA = 0;      // was 0x2A26C0 (gp - 0x7130, .sbss): cleared by EBInit
        uint32_t editButtonB = 0;      // was 0x2A26AC (gp - 0x7144, .sbss): cleared by EBInit
        int32_t drawOkButton = 0;      // was 0x2A26DC (gp - 0x7114, .sbss): the button pressed, none -1
        uint32_t drawOkFrames = 0;     // was 0x2A26D4 (gp - 0x711C, .sbss): the OK's frames left, from 30
        uint32_t drawOkWhat = 0;       // was 0x2A26D8 (gp - 0x7118, .sbss): which OK (set_draw_ok's first)
        uint32_t editButtonTexture = 0; // was 0x2A26C8 (gp - 0x7128, .sbss): the buttons' texture (guest)
        // The debug start menu (src/debugmenu.cpp, MenuLoop), .sbss words from gp - 0x728C.
        int32_t debugMenuTown = 0;    // was 0x2A2564 (gp - 0x728C): the town row's map, 0..4
        int32_t debugMenuFloor = 0;   // was 0x2A2568 (gp - 0x7288): the dungeon floor row's, 0..98
        int32_t debugMenuEvent = 0;   // was 0x2A256C (gp - 0x7284): the event row's, 0..2
        int32_t debugMenuCursor = 0;  // was 0x2A2570 (gp - 0x7280): the row
        uint8_t debugMenuStarted = 0; // was 0x2A2574 (gp - 0x727C, a byte): its first call's guard
        // The memory check (src/memcheck.cpp).
        uint32_t memCheckA = 0; // was 0x2A2580 (gp - 0x7270, .sbss): cleared by MemCheckInit
        uint32_t memCheckB = 0; // was 0x2A2584 (gp - 0x726C, .sbss): cleared by MemCheckInit
        int32_t memCheckState = 0; // was 0x2A2578 (gp - 0x7278, .sbss): the check's state, 0 to 4
        int32_t memCheckWait = 0;  // was 0x2A257C (gp - 0x7274, .sbss): frames before the save check
        // The battle's character change (src/menuchara.cpp).
        int32_t charaChangeBuffer = 0; // was 0x2A2E00 (gp - 0x69F0, .sbss): its buffer (guest)
        uint32_t charaChangeVoice = 0;  // was 0x2A2E04 (gp - 0x69EC, .sbss): the voice's buffer (guest)
        uint32_t wepMdsBuffer = 0;      // was 0x2A2DCC (gp - 0x6A24, .sbss): the weapon model's buffer (guest)
        // A map's info script (src/mapinfo.cpp).
        uint32_t mapInfoA = 0;           // was 0x2A2B04 (gp - 0x6CEC, .sbss): a counter (LoadInfo clears it)
        uint32_t mapInfoB = 0;           // was 0x2A2B08 (gp - 0x6CE8, .sbss): a counter, kept at gp - 0x6D4C
        uint32_t mapInfoC = 0;           // was 0x2A2B0C (gp - 0x6CE4, .sbss): a counter, kept as mapEffectCount
        uint32_t mapInfoDebug = 0;       // was 0x2A2B10 (gp - 0x6CE0, .sbss): DEBUG given
        uint32_t mapInfoMotionParts = 0; // was 0x2A2B14 (gp - 0x6CDC, .sbss): the motion parts read (up to 4)
        // The battle's small menus (src/btmini.cpp).
        uint32_t btMiniChrStep = 0;  // was 0x2A2C3C (gp - 0x6BB4, .sbss): the character select's step
        uint32_t btMiniChr = 0;      // was 0x2A2C40 (gp - 0x6BB0, .sbss): its character
        uint32_t btMiniChrWait = 0;  // was 0x2A2C48 (gp - 0x6BA8, .sbss): its frames waited
        uint32_t btMiniItemStep = 0; // was 0x2A2C4C (gp - 0x6BA4, .sbss): the item select's step
        uint32_t btEscapeData = 0;   // was 0x2A2C5C (gp - 0x6B94, .sbss): the escape effect's file (guest)
        uint32_t btEscapeStep = 0;   // was 0x2A2C60 (gp - 0x6B90, .sbss): the escape's step
        // The battle's status effects (src/btstatus.cpp).
        uint32_t healWaterTime = 0; // was 0x2A2B88 (gp - 0x6C68, .sbss): frames to the next heal
        uint32_t healWaterOn = 0;   // was 0x2A2B8C (gp - 0x6C64, .sbss): the heal effect shown
        Float btAlarmPhase = 0.0f;  // was 0x2A2B94 (gp - 0x6C5C, .sbss): the alarm's phase (a float)
        int32_t btErrFrames = 0;   // was 0x2A2BC8 (gp - 0x6C28, .sbss): frames to the status damage
        // The title's key wait and spirit king (src/titlekey.cpp).
        uint32_t titleWait = 0;          // was 0x2A3030 (gp - 0x67C0, .sbss): the start alpha taken
        int8_t titleWaitStarted = 0;    // was 0x2A3034 (gp - 0x67BC, .sbss): a byte
        uint32_t titleWait2 = 0;         // was 0x2A3038 (gp - 0x67B8, .sbss): cleared with it
        int8_t titleWait2Started = 0;   // was 0x2A303C (gp - 0x67B4, .sbss): a byte
        int32_t seireiKingFrames = 0;   // was 0x2A32E8 (gp - 0x6508, .sbss): frames to its next step
        int8_t seireiKingStarted = 0;   // was 0x2A32EC (gp - 0x6504, .sbss): a byte
        // was 0x2A2B18 (gp - 0x6CD8, .sbss): the water surfaces read (up to 8; src/mapinfo.cpp)
        uint32_t mapInfoWater = 0;
        // The event script's character loads (src/loadchr.cpp).
        uint32_t loadChrPending = 0; // was 0x2A2A10 (gp - 0x6DE0, .sbss): reads started, not yet synced
        Pointer<ClsMes> monsterNameMes;     // was 0x2A2E08 (gp - 0x69E8, .sbss): the monster name window (guest ClsMes)
        // was 0x2A2E0C (gp - 0x69E4, .sbss): the escape question's second window (guest)
        Pointer<ClsMes> escapeMes;
        uint32_t escapeTexture = 0;      // was 0x2A2E18 (gp - 0x69D8, .sbss): its picture's texture (guest)
        int16_t escapeTextureBlock = 0; // was 0x2A2E1C (gp - 0x69D4, .sbss, a half): the picture's texture block
        int16_t escapeAnswered = 0;     // was 0x2A2E20 (gp - 0x69D0, .sbss, a half): answered
        int16_t escapeFade = 0x80;      // was 0x2A20DC (gp - 0x7714, .sdata, a half; 128): the screen's fade
        int16_t escapeChoice = 1;       // was 0x2A20E0 (gp - 0x7710, .sdata, a half; 1): 1 or 2
        // was 0x2A2FA0 (gp - 0x6850, .sbss, a half): the music playing before the East King's
        int16_t eastKingPrevBgm = 0;
        uint32_t eastKingBgmBuffer = 0;  // was 0x2A2FA8 (gp - 0x6848, .sbss): the event music's buffer (guest)
        uint32_t edSkip = 0;             // was 0x2A2A30 (gp - 0x6DC0, .sbss): the event script's skip count (_SKIP's)
        Pointer<CDataAlloc2> edEventStack;       // was 0x2A2A48 (gp - 0x6DA8, .sbss): the event script's stack record (guest)
        // was 0x2A2A4C (gp - 0x6DA4, .sbss): the event script's active pack file (0..15)
        uint32_t edActiveFile = 0;
        uint32_t edActiveBuffer = 0;     // was 0x2A2A50 (gp - 0x6DA0, .sbss): its active buffer's kind (1: 0x1D1B380)
        // EdEventMode's: the scene shown (0 while a menu's window is up), the menu's step (-1 none), the debug camera
        // on, the pause (EdEventPause flips it), the debug camera's mode (0..2) and character (-1 the player), their
        // statics' guards (bytes).
        uint32_t edEventFieldShown = 0;  // was 0x2A2A14 (gp - 0x6DDC, .sbss)
        int32_t edEventMenuStep = 0;    // was 0x2A2A1C (gp - 0x6DD4, .sbss)
        uint32_t edEventDebugCamera = 0; // was 0x2A2A28 (gp - 0x6DC8, .sbss)
        uint32_t edEventPaused = 0;      // was 0x2A2A2C (gp - 0x6DC4, .sbss)
        int32_t edEventDebugMode = 0;   // was 0x2A2A54 (gp - 0x6D9C, .sbss)
        int8_t edEventDebugModeSet = 0; // was 0x2A2A58 (gp - 0x6D98, .sbss, a byte)
        int32_t edEventDebugChara = 0;  // was 0x2A2A5C (gp - 0x6D94, .sbss)
        int8_t edEventDebugCharaSet = 0; // was 0x2A2A60 (gp - 0x6D90, .sbss, a byte)
        // was 0x2A36A4 (gp - 0x614C, .sbss): BattleActionPlay_Ozumond's effect, every 10
        int32_t ozumondEffectTimer = 0;
        uint8_t ozumondEffectStarted = 0; // was 0x2A36A8 (gp - 0x6148, .sbss, a byte): its static's guard
        int32_t ozumondShotTimer = 0;    // was 0x2A36AC (gp - 0x6144, .sbss): its machine-gun shot, every 10
        uint8_t ozumondShotStarted = 0;  // was 0x2A36B0 (gp - 0x6140, .sbss, a byte): its static's guard
        // was 0x2A2994 (gp - 0x6E5C, .sbss, a float): EdDrawSysCursor's arrow bob (2.5 down to 0)
        Float edCursorBob = 0.0f;
        uint8_t edCursorBobStarted = 0;  // was 0x2A2998 (gp - 0x6E58, .sbss, a byte): its static's guard
        // The town editor's models (src/editmain.cpp, LoadTexture; src/edevent.cpp, EdDrawSysCursor), guest frames.
        uint32_t edNameMarkModel = 0;    // was 0x2A28FC (gp - 0x6EF4): cursor01.mds, a villager's name mark
        uint32_t edArrowModel = 0;       // was 0x2A2900 (gp - 0x6EF0): cursor02.mds, a villager's arrow (x 2.5)
        Pointer<CFrame> edPointCursorModel; // was 0x2A2904 (gp - 0x6EEC): bic.mds, the active point's cursor
        uint32_t stayFrameTexture = 0;   // was 0x2A280C (gp - 0x6FE4): "stayframe"'s texture (InitSave, LoadTexture)
        // The town's day banner (src/editmain.cpp, DrawDay): its seconds left (a float's bits) and shown.
        Float edDayTimer = 0.0f; // was 0x2A29A4 (gp - 0x6E4C)
        int32_t edDayShown = 0;  // was 0x2A29A8 (gp - 0x6E48)
        Float edCursorSpin = 0.0f;       // was 0x2A299C (gp - 0x6E54, .sbss, a float): the point cursor's angle
        uint8_t edCursorSpinStarted = 0; // was 0x2A29A0 (gp - 0x6E50, .sbss, a byte): its static's guard
        int32_t cameraPosCount = 0;      // was 0x2A2AF4 (gp - 0x6CFC, .sbss): SetCameraPos's 60-frame counter
        uint8_t cameraPosCountStarted = 0; // was 0x2A2AF8 (gp - 0x6CF8, .sbss, a byte): its static's guard
        int32_t dungeonFloor = 0;        // was 0x2A2BE4 (gp - 0x6C0C, .sbss): the floor a map jump goes to, -1 none
        // was 0x2A31AC (gp - 0x6644, .sbss): OpB_SoundProcess's swing sounds' rest (4 frames)
        int32_t opBSwingRest = 0;
        uint8_t opBSwingRestStarted = 0; // was 0x2A31B0 (gp - 0x6640, .sbss, a byte): its static's guard
        int32_t opBCryRest = 0;          // was 0x2A31B4 (gp - 0x663C, .sbss): its cries' rest (5 frames)
        uint8_t opBCryRestStarted = 0;   // was 0x2A31B8 (gp - 0x6638, .sbss, a byte): its static's guard
        uint32_t atoraVillageBlock = 0;  // was 0x2A2EDC (gp - 0x6914, .sbss): the Atla menu's village texture block
        uint32_t atoraPartsBlock = 0;    // was 0x2A2EE0 (gp - 0x6910, .sbss): the Atla menu's parts texture block
        uint32_t atoraCompleteTexture = 0; // was 0x2A2EB8 (gp - 0x6938, .sbss): "complete", the plates' marks
        int32_t atoraTalkFrame = 0;      // was 0x2A2EFC (gp - 0x68F4, .sbss): DrawAtoraSelect's frames (0..10000000)
        uint32_t atoraSelectBuffer = 0;  // was 0x2A2EE4 (gp - 0x690C, .sbss): the parts page's read buffer
        // was 0x2A32E0 (gp - 0x6510, .sbss): the title's rolling light's angle (float bits)
        Float rollLightAngle = 0.0f;
        int8_t rollLightStarted = 0;    // was 0x2A32E4 (gp - 0x650C, .sbss, a byte): its first call done
        uint32_t opBgmMode = 0;          // was 0x2A301C (gp - 0x67D4, .sbss): the opening music's play form
        uint32_t opBgmCue = 0;           // was 0x2A3020 (gp - 0x67D0, .sbss): its next cue (127 at first)
        uint32_t opBgmIndex = 0;         // was 0x2A3024 (gp - 0x67CC, .sbss): the cue table's index
        Float prizumAngle1 = 0.0f;       // was 0x2A32D0 (gp - 0x6520, .sbss): Atla's prism's first angle
        int8_t prizumStarted1 = 0;      // was 0x2A32D4 (gp - 0x651C, .sbss, a byte): its first call done
        Float prizumAngle2 = 0.0f;       // was 0x2A32D8 (gp - 0x6518, .sbss): the second angle
        int8_t prizumStarted2 = 0;      // was 0x2A32DC (gp - 0x6514, .sbss, a byte): its first call done
        // was 0x2A3010 (gp - 0x67E0, .sbss): the opening scene's furthest end (float bits)
        Float opMotionEnd = 0.0f;
        uint32_t opMessLast = 0;         // was 0x2A3040 (gp - 0x67B0, .sbss): the opening subtitles' last message
        int8_t opMessStarted = 0;       // was 0x2A3044 (gp - 0x67AC, .sbss, a byte): its first call done
        int32_t opMessBlink = 0;        // was 0x2A3048 (gp - 0x67A8, .sbss): the "next" mark's blink counter (0..31)
        int8_t opMessBlinkStarted = 0;  // was 0x2A304C (gp - 0x67A4, .sbss, a byte): its first call done
        // was 0x2A2FA4 (gp - 0x684C, .sbss, a half): the music's volume before the East King's event
        int16_t eastKingBgmVol = 0;
        // was 0x2A26F4 (gp - 0x70FC, .sbss): the town editor's eye camera pitch (float bits)
        Float edEyePitch = 0.0f;
        // was 0x2A26F0 (gp - 0x7100, .sbss): its yaw (float bits; EdMoveChara reads it)
        Float edEyeYaw = 0.0f;
        // was 0x2A2B40 (gp - 0x6CB0, .sbss): the bait's place among the 13, -1 none (FishingInit)
        int32_t fishingBait = 0;
        Pointer<CFish> fishingAngleFish;  // was 0x2A2B5C (gp - 0x6C94, .sbss): the fish being angled (guest)
        uint32_t fishingBattleFish = 0; // was 0x2A2B60 (gp - 0x6C90, .sbss): the fish fighting (guest; src/fishing.cpp)
        // was 0x2A2B84 (gp - 0x6C6C, .sbss): frames to the next splash (src/btstatus.cpp)
        int32_t waterSplashTimer = 0;
        // was 0x2A2B1C (gp - 0x6CD4, .sbss): the last water surface read (guest; src/mapinfo.cpp)
        Pointer<Float> mapInfoLastWater;
        // was 0x2A369C (gp - 0x6154, .sbss): Ozumond's action wait, 30 (src/ozumond.cpp)
        uint32_t ozumondWait = 0;
        // The title's texture animations (src/titletex.cpp).
        Float titleTexAnimePhase = 0.0f;  // was 0x2A31BC (gp - 0x6634, .sbss): setTexAnime's phase (a float)
        int8_t titleTexAnimeStarted = 0; // was 0x2A31C0 (gp - 0x6630, .sbss): a byte
        uint32_t titleTexAnimFrame = 0;   // was 0x2A3268 (gp - 0x6588, .sbss): setTexAnim's frame
        Float titleTexAnimPhase = 0.0f;   // was 0x2A326C (gp - 0x6584, .sbss): its phase (a float)
        int32_t cloudScrollLine = 0;       // was 0x2A3184 (gp - 0x666C, .sbss): the cloud scroll's line (int)
        int8_t cloudScrollLineStarted = 0; // was 0x2A3188 (gp - 0x6668, .sbss): a byte
        Float cloudScroll = 0.0f;           // was 0x2A318C (gp - 0x6664, .sbss): its position (a float)
        int8_t cloudScrollStarted = 0;     // was 0x2A3190 (gp - 0x6660, .sbss): a byte
        uint8_t rushEnding = 0;  // was 0x2A33A4 (gp - 0x644C, .sbss, a byte): the title's rush run ending
        uint32_t rushFrames = 0; // was 0x2A33A8 (gp - 0x6448, .sbss): its fade's count, by 8 to 128
        uint32_t rushWord = 0;   // was 0x2A33AC (gp - 0x6444, .sbss): set by RushInit, never read
        // SoundProcess's statics (.sbss, each a word and its guard byte): the music started, the ambience stopped,
        // the step sound's 33-frame count, the foot sound's and the cues' five-frame waits.
        uint32_t rushBgmPlayed = 0;      // was 0x2A33E4 (gp - 0x640C)
        int8_t rushBgmPlayedSet = 0;    // was 0x2A33E8 (gp - 0x6408)
        uint32_t rushAmbientStopped = 0; // was 0x2A33EC (gp - 0x6404)
        int8_t rushAmbientStoppedSet = 0; // was 0x2A33F0 (gp - 0x6400)
        int32_t rushStepTimer = 0;      // was 0x2A33F4 (gp - 0x63FC)
        int8_t rushStepTimerSet = 0;    // was 0x2A33F8 (gp - 0x63F8)
        uint32_t rushFootWait = 0;       // was 0x2A33FC (gp - 0x63F4)
        int8_t rushFootWaitSet = 0;     // was 0x2A3400 (gp - 0x63F0)
        uint32_t rushCueWait = 0;        // was 0x2A3404 (gp - 0x63EC)
        int8_t rushCueWaitSet = 0;      // was 0x2A3408 (gp - 0x63E8)
        int32_t trushFrame = 0;  // was 0x2A2DA4 (gp - 0x6A4C, .sbss): the item-throw window's pulse, 0..59
        int8_t trushStarted = 0; // was 0x2A2DA8 (gp - 0x6A48, .sbss): a byte
        Float titleSpin = 0.0f;       // was 0x2A33B4 (gp - 0x643C, .sbss): the title ring's turn (a float)
        uint32_t titleMenuShown = 0;  // was 0x2A33B8 (gp - 0x6438, .sbss): the title menu shown (0xF0 toggles)
        int32_t titleStartAlpha = 0; // was 0x2A33BC (gp - 0x6434, .sbss): "press start"'s alpha, to 128
        int32_t titleStartWait = 0;  // was 0x2A33C0 (gp - 0x6430, .sbss): its frames before the fade
        Float atraLightPhase = 0.0f;  // was 0x2A33C8 (gp - 0x6428, .sbss): the light on Atla's pulse (a float)
        uint32_t titleBlink = 0;        // was 0x2A33DC (gp - 0x6414, .sbss): the menu's blink, by 2 mod 128
        int8_t titleBlinkStarted = 0;  // was 0x2A33E0 (gp - 0x6410, .sbss): a byte
        uint32_t nowLoadingWord = 0; // was 0x2A25B8 (gp - 0x7238, .sbss): cleared by init_now_loading, never read
        uint32_t nowLoadingOff = 0;  // was 0x2A25D4 (gp - 0x721C, .sbss): the next "now loading" skipped
        uint32_t titleEffectBuffer = 0; // was 0x2A30D0 (gp - 0x6720, .sbss): the opening's effect buffer (guest)
        uint32_t titleShadowModel = 0;  // was 0x2A30BC (gp - 0x6734, .sbss): the opening's shadow model (guest)
        Float edEventSpin = 0.0f;            // was 0x2A29DC (gp - 0x6E14, .sbss): the event marker's turn (a float)
        int8_t edEventSpinStarted = 0;      // was 0x2A29E0 (gp - 0x6E10, .sbss): a byte
        Float edEventTwinkle = 0.0f;         // was 0x2A29E4 (gp - 0x6E0C, .sbss): the event sprite's size (a float)
        int8_t edEventTwinkleStarted = 0;   // was 0x2A29E8 (gp - 0x6E08, .sbss): a byte
        int32_t edEventWait = 0;            // was 0x2A29EC (gp - 0x6E04, .sbss): its wait before growing
        int8_t edEventWaitStarted = 0;      // was 0x2A29F0 (gp - 0x6E00, .sbss): a byte
        uint32_t edEventScriptSet = 0;       // was 0x2A2A08 (gp - 0x6DE8, .sbss): an event script is set
        uint32_t edEventInitWord = 0;        // was 0x2A2A0C (gp - 0x6DE4, .sbss): cleared by EdEventInit, never read
        uint32_t wepEffectPointer = 0;   // was 0x2A2DD8 (gp - 0x6A18, .sbss): the weapon effect (guest)
        uint32_t wepEffectBuffer = 0;    // was 0x2A2DDC (gp - 0x6A14, .sbss): its file's buffer (guest)
        uint16_t charaChangeChara = 0;   // was 0x2A2DE8 (gp - 0x6A08, .sbss, a half): the change's character
        uint32_t charaChangeStart = 0;   // was 0x2A2DEC (gp - 0x6A04, .sbss): its buffer's start (guest)
        uint32_t charaChangeFile = 0;    // was 0x2A2DF0 (gp - 0x6A00, .sbss): the character's file there (guest)
        uint32_t charaChangeWeapon0 = 0; // was 0x2A2DF4 (gp - 0x69FC, .sbss): its weapon models' (guest)
        uint32_t charaChangeWeapon1 = 0; // was 0x2A2DF8 (gp - 0x69F8, .sbss)
        uint32_t charaChangeWeapon2 = 0; // was 0x2A2DFC (gp - 0x69F4, .sbss)
        // The monster name window (src/monstername.cpp).
        int16_t monsterNameDraw = 0; // was 0x2A2E10 (gp - 0x69E0, .sbss, a half): the name drawn
        int16_t monsterName2 = 0;    // was 0x2A2E14 (gp - 0x69DC, .sbss, a half): cleared by MonsterNameInit
        // The town editor's menus (src/edmenu.cpp).
        int32_t edMenuFrames = 0;    // was 0x2A2758 (gp - 0x7098, .sbss): frames since EdInitMenu, held at 4
        uint32_t edMenuShop = 0;      // was 0x2A2764 (gp - 0x708C, .sbss): EdSetShopNo's shop
        uint32_t edMenuNameChara = 0; // was 0x2A2768 (gp - 0x7088, .sbss): EdSetNameRegChara's character
        uint32_t edMenuKind = 0;      // was 0x2A275C (gp - 0x7094, .sbss): the menu open (EdInitMenu's kind)
        // A character's status icon in the menus (src/charastatus.cpp).
        Float charaStatusPhase = 0.0f;  // was 0x2A2DB4 (gp - 0x6A3C, .sbss): its bob's phase (a float)
        int8_t charaStatusStarted = 0; // was 0x2A2DB8 (gp - 0x6A38, .sbss): a byte
        int32_t itemNaviFrame = 0;     // was 0x2A2DAC (gp - 0x6A44, .sbss): the item arrows' 60-frame cycle
        int8_t itemNaviStarted = 0;    // was 0x2A2DB0 (gp - 0x6A40, .sbss): a byte
        uint32_t titlePause = 0;        // was 0x2A3028 (gp - 0x67C8, .sbss): the title demo's pause resumed
        int8_t titlePauseStarted = 0;  // was 0x2A302C (gp - 0x67C4, .sbss): a byte
        uint32_t dunLoaderSelect = 0;   // was 0x2A3704 (gp - 0x60EC, .sbss): the loader menu's choice, 0 to 6
        int8_t dunLoaderStarted = 0;   // was 0x2A3708 (gp - 0x60E8, .sbss): a byte
        // The Atla tips' relation marks (src/atoratip.cpp).
        uint32_t atoraHoleGray = 0;      // was 0x2A2EA8 (gp - 0x6948, .sbss): the gray hole texture (guest)
        uint32_t atoraHoleGold = 0;      // was 0x2A2EAC (gp - 0x6944, .sbss): the gold hole texture (guest)
        uint32_t atoraTipTexture = 0;    // was 0x2A2EB0 (gp - 0x6940, .sbss): chips below 40 (obtip, guest)
        uint32_t atoraPersonTexture = 0; // was 0x2A2EB4 (gp - 0x693C, .sbss): the other chips (obperson, guest)
        int32_t atoraTipFrame = 0;  // was 0x2A2EF4 (gp - 0x68FC, .sbss): the blink cycle's frame count
        int8_t atoraTipStarted = 0; // was 0x2A2EF8 (gp - 0x68F8, .sbss): a byte
        int32_t atoraFrame = 0;      // was 0x2A2F00 (gp - 0x68F0, .sbss): DrawAtora's frame count (to 320000)
        // The title's cloud (src/titlecloud.cpp).
        Float titleCloudSize = 0.0f;   // was 0x2A310C (gp - 0x66E4, .sbss): its scale (a float)
        int8_t titleCloudStarted = 0; // was 0x2A3110 (gp - 0x66E0, .sbss): a byte
        // The fire bar shot (src/shotfirebar.cpp).
        int32_t fireBarFrame = 0;  // was 0x2A2B7C (gp - 0x6C74, .sbss): its 30-frame hit cycle
        int8_t fireBarStarted = 0; // was 0x2A2B80 (gp - 0x6C70, .sbss): a byte
        // The town's map data loader and its commands (src/editmap.cpp).
        Pointer<EditMapInfo> editMapInfo;         // was 0x2A27B0 (gp - 0x7040, .sbss): the EDIT_MAP_INFO being loaded (guest)
        int32_t editMapImages = 0;        // was 0x2A27B4 (gp - 0x703C, .sbss): its images so far
        int32_t editMapCleared = 0;       // was 0x2A27B8 (gp - 0x7038, .sbss): cleared by the loader, never read
        int32_t editMapModels = 0;        // was 0x2A27BC (gp - 0x7034, .sbss): its models so far
        int32_t editMapObjAnimes = 0;     // was 0x2A27C0 (gp - 0x7030, .sbss): its object animations so far (from 1)
        int32_t editMapLight = 0;         // was 0x2A27C4 (gp - 0x702C, .sbss): the light LIGHT_NO chose (0..11)
        int32_t editMapCountB = 0;        // was 0x2A27C8 (gp - 0x7028, .sbss): 1, kept into the info (+0x1A248)
        int32_t editMapCountC = 0;        // was 0x2A27CC (gp - 0x7024, .sbss): 1, kept into the info (+0x1A244)
        int32_t editMapCountD = 0;        // was 0x2A27D0 (gp - 0x7020, .sbss): 1, kept into the info (+0x1A24C)
        int32_t editMapEntrances = 0;     // was 0x2A27D4 (gp - 0x701C, .sbss): its entrances so far (from 1)
        int32_t editMapWaterSurfaces = 0; // was 0x2A27D8 (gp - 0x7018, .sbss): its water surfaces so far
        int32_t editMapJumpTarget = 0;    // was 0x2A27DC (gp - 0x7014, .sbss): the last MAPJUMP's target
        int32_t editMapPeople = 0;        // was 0x2A27E0 (gp - 0x7010, .sbss): its people so far
        int32_t editMapTimeTable = 0;     // was 0x2A27E4 (gp - 0x700C, .sbss): the timetable TIME_TABLE fills (0..6)
        uint32_t editMapSky = 0;          // was 0x2A27E8 (gp - 0x7008, .sbss): the current owner, a sky or sun (guest)
        uint32_t editMapModel = 0;        // was 0x2A27EC (gp - 0x7004, .sbss): the current owner, a model (guest)
        uint32_t editMapPart = 0;         // was 0x2A27F0 (gp - 0x7000, .sbss): the current owner, a part (guest)
        Pointer<Float> editMapWaterSurface; // was 0x2A27F4 (gp - 0x6FFC, .sbss): the last water surface (guest)
        Pointer<VillagerInfo> editMapTalker;       // was 0x2A27F8 (gp - 0x6FF8, .sbss): the last PEOPLE2 (guest)
        int32_t editMapPartsNo = 0;       // was 0x2A27FC (gp - 0x6FF4, .sbss): the last part number (-1 at first)
        int32_t editMapCompiled = 0;      // was 0x2A2800 (gp - 0x6FF0, .sbss): the map data was compiled (.cfb)
        int32_t editMapAreaRects = 0;     // was 0x2A2804 (gp - 0x6FEC, .sbss): its edit area boxes so far
        int32_t editMapMotionParts = 0;   // was 0x2A2808 (gp - 0x6FE8, .sbss): its motion parts so far

        // The boot's DMA channel blocks nothing reads (src/globals.cpp, init_all) and the floor definitions' end mark
        // (src/teigi.cpp).
        uint32_t gifChannel = 0;     // was 0x2A253C (gp - 0x72B4, .sbss): GIF's channel registers, 0x1000A000
        uint32_t fromSprChannel = 0; // was 0x2A2540 (gp - 0x72B0, .sbss): fromSPR's channel registers, 0x1000D000
        int32_t teigiEndMark = 0;    // was 0x2A2BF8 (gp - 0x6BF8, .sbss): 0x7E, set and checked by TEIGIAnalyz

        // The main menu's set-up (src/mainmenu.cpp, BattleMenuInit): two words it zeroes, read nowhere.
        uint32_t mainMenuClearedA = 0; // was 0x2A2E94 (gp - 0x695C, .sbss)
        uint32_t mainMenuClearedB = 0; // was 0x2A2E9C (gp - 0x6954, .sbss)
        // was 0x2A2CCC (gp - 0x6B24, .sbss): the music's volume when the menu opened (SndGetBgmVol), set back on its
        // exit (ExitBattleMenu); the weapon level-up's jingle plays at it (src/weaponlevelup.cpp)
        uint32_t menuBgmVolume = 0;
        // The interiors (src/editin.cpp, src/mapinfo.cpp).
        uint32_t interiorCameraFrame = 0;   // was 0x2A2A88 (gp - 0x6D68, .sbss): the camera box's frame (mapinfo.cpp)
        int32_t interiorCameraDistance = 1; // was 0x2A1F94 (gp - 0x785C, .sdata): 0..2, 20, 60 or 100 (src/editin.cpp)
        int32_t interiorEvent = 0;          // was 0x2A282C (gp - 0x6FC4, .sbss): the event on arrival, 0x80 none
        int32_t interiorThroughDoor = 0;    // was 0x2A2928 (gp - 0x6EC8, .sbss): the way in was a door
        int32_t interiorEntrance = 0;       // was 0x2A2820 (gp - 0x6FD0): GotoInterior's entrance (LoadData's parts)
        Pointer<EditPartFunction> mapRecords;            // was 0x2A2AB0 (gp - 0x6D40): the map info's records (0xC0 each, guest)
        int32_t mapRecordCount = 0;         // was 0x2A2AB4 (gp - 0x6D3C): their count
        int32_t mapEffectCount = 0;         // was 0x2A2AA8 (gp - 0x6D48): the map's edit effects (32, LoadInfo's)

        // The dungeon's main unit draw (src/dunmain.cpp, Draw_MainUnit): its ambient pulse.
        Float mainUnitPulse = 0.0f;       // was 0x2A3628 (gp - 0x61C8, .sbss): the angle (float, 0..pi by pi / 32)
        int8_t mainUnitPulseStarted = 0; // was 0x2A362C (gp - 0x61C4, .sbss): its first-call byte

        // The dungeon script's body colours (src/bodycol.cpp).
        int32_t bodyColourSlot = 0; // was 0x2A2C70 (gp - 0x6B80, .sbss): the slot set last, -1 when not found

        // The town editor's button sequence (src/editbutton.cpp: EBInit... EBLoop, EBDraw, the OK).
        uint32_t ebRunning = 0;               // was 0x2A268C (gp - 0x7164, .sbss)
        uint32_t ebIntro = 0;                 // was 0x2A2690 (gp - 0x7160, .sbss): the intro's wipe runs
        int32_t ebFrame = 0;                  // was 0x2A2694 (gp - 0x715C, .sbss)
        int32_t ebIntroFrame = 0;             // was 0x2A2698 (gp - 0x7158, .sbss)
        int32_t ebEndWait = 0;                // was 0x2A269C (gp - 0x7154, .sbss): frames to the end
        int32_t ebLength = 0;                 // was 0x2A26A0 (gp - 0x7150, .sbss): the motions' frames
        int32_t ebResult = 0;                 // was 0x2A26A4 (gp - 0x714C, .sbss): -1 missed, 1 late, 2 all hit
        int32_t ebKeysDone = 0;               // was 0x2A26A8 (gp - 0x7148, .sbss)
        Pointer<CCharacter> ebCharacter;             // was 0x2A26B0 (gp - 0x7140, .sbss): who moves (guest)
        uint32_t ebEndSound = 0;              // was 0x2A26B4 (gp - 0x713C, .sbss): fade the BGM before the end
        uint32_t ebLoadSound = 0;             // was 0x2A26B8 (gp - 0x7138, .sbss): the finish's sound
        uint32_t ebNeverSet = 0;              // was 0x2A26BC (gp - 0x7134, .sbss): read by EBLoop, written nowhere
        uint32_t ebDebug = 0;                 // was 0x2A26C4 (gp - 0x712C, .sbss)
        uint32_t ebOkTexture = 0;             // was 0x2A26CC (gp - 0x7124, .sbss): the OK's texture (guest)
        int32_t ebKeyCount = 0;               // was 0x2A26D0 (gp - 0x7120, .sbss): at most 64
        uint32_t ebAllHit = 1;                // was 0x2A1F04 (gp - 0x78EC, .sdata = 1)
        uint32_t ebCopied = 0xbf800000;       // was 0x2A1F08 (gp - 0x78E8, .sdata = -1.0f): written, read nowhere
        Float ebPixelsPerFrame = 1.0f; // was 0x2A1F0C (gp - 0x78E4, .sdata = 1.0f): 4 x EBInit's scale

        // The title's opening, its loop and loads (src/opening.cpp: OpeningInit, MotionProcess, OpeningLoop,
        // LoadMessage, LoadSceneBG; src/titlekey.cpp: PauseProcess).
        uint32_t opMessages = 0;     // was 0x2A2FE8 (gp - 0x6808, .sbss): the message buffer (guest)
        uint32_t opSceneBuffer = 0;  // was 0x2A2FE4 (gp - 0x680C, .sbss): the scenes' file buffer (guest)
        uint32_t opMotionPaused = 0; // was 0x2A2FFC (gp - 0x67F4, .sbss): read by MotionProcess, only ever 0
        int32_t opSceneSlot = 0;     // was 0x2A3000 (gp - 0x67F0, .sbss): 0..2
        int32_t opSceneIndex = 0;    // was 0x2A3004 (gp - 0x67EC, .sbss): the scene's file, from 3
        int32_t opSceneState = 0;    // was 0x2A3008 (gp - 0x67E8, .sbss): 0 start, 1 reading, 2 wait
        uint32_t opSceneRead = 0;    // was 0x2A300C (gp - 0x67E4, .sbss): a scene's motion was read
        uint8_t opEnding = 0;        // was 0x2A3014 (gp - 0x67DC, .sbss): the demo ends
        int32_t opEndFrames = 0;     // was 0x2A3018 (gp - 0x67D8, .sbss): 0..128 once ending

        // Ozumond's machine gun and flame (src/ozumond.cpp: BattleActionPlay_Ozumond_H, _F), function statics.
        int32_t ozumondHTimer = 0;     // was 0x2A36B4 (gp - 0x613C, .sbss): the gun's shots, every 10 frames
        int32_t ozumondFTimer = 0;     // was 0x2A36A0 (gp - 0x6150, .sbss): the flame's damage, 8 / 30 frames
        uint32_t ozumondFStatic = 0;   // was 0x2A36B8 (gp - 0x6138, .sbss): 0 at first, 10 at the end; read nowhere
        int8_t ozumondFStarted = 0;   // was 0x2A36BC (gp - 0x6134, .sbss, a byte): its guard

        // The dungeon map's water (src/dunwater.cpp, CDungeonMap::DrawWater), a function static.
        int32_t dunWaterTimer = 0;   // was 0x2A2BEC (gp - 0x6C04, .sbss): 0..29, the water's parameters at 30
        int8_t dunWaterStarted = 0; // was 0x2A2BF0 (gp - 0x6C00, .sbss, a byte): its guard

        // A weapon's damage panel (src/wepdamage.cpp, DrawWepDamageDraw), a function static.
        int32_t wepDamageFrame = 0;   // was 0x2A2D80 (gp - 0x6A70, .sbss): its pulse's frames, 0 past 1,000,000
        int8_t wepDamageStarted = 0; // was 0x2A2D84 (gp - 0x6A6C, .sbss, a byte): its guard
        // The weapon select dialog (src/wepdamage.cpp, DrawWeaponSelectDialog): its repair line's and build-up line's
        // pulse frames (0 past 1,000,000) and their statics' guards.
        int32_t weaponSelectRepairFrame = 0;   // was 0x2A2D88 (gp - 0x6A68, .sbss)
        int8_t weaponSelectRepairStarted = 0; // was 0x2A2D8C (gp - 0x6A64, .sbss, a byte)
        int32_t weaponSelectBuildFrame = 0;    // was 0x2A2D90 (gp - 0x6A60, .sbss)
        int8_t weaponSelectBuildStarted = 0;  // was 0x2A2D94 (gp - 0x6A5C, .sbss, a byte)

        // The dungeon-entry menu (src/dunenter.cpp, DunEnterDraw): its cursor's breath, 0..29, and its guard.
        int32_t dunEnterCursorFrame = 0;   // was 0x2A2F60 (gp - 0x6890, .sbss)
        uint32_t dunEnterFloorTexture = 0; // was 0x2A2F58 (gp - 0x6898, .sbss): "kaisou", the dungeons' names
        // The interior's MainDraw (src/editin.cpp): two function statics, each a word cleared once and its started
        // byte; nothing else reads them.
        uint32_t interiorMainDrawStatic[2] = {}; // was 0x2A2AE4, 0x2A2AEC (gp - 0x6D0C, - 0x6D04, .sbss)
        int8_t interiorMainDrawStarted[2] = {}; // was 0x2A2AE8, 0x2A2AF0 (gp - 0x6D08, - 0x6D00, .sbss, bytes)
        int8_t dunEnterCursorStarted = 0; // was 0x2A2F64 (gp - 0x688C, .sbss, a byte)

        // Fishing (src/fishing.cpp): the fish's texture group, -99 none (FishingInit, FishingLoadFish).
        int32_t fishingTextureGroup = 0; // was 0x2A2B50 (gp - 0x6CA0, .sbss)
        Pointer<CFish> fishingFish;        // was 0x2A2B58 (gp - 0x6C98, .sbss): the six CFish (guest), 0 none
        int32_t fishingFishCount = 0;    // was 0x2A2B64 (gp - 0x6C8C, .sbss): the pond's fish, 4 or 5

        // The opening's scene B motion (src/opening.cpp, OpB_MotionProcess), a function static.
        int32_t opBMotionFrame = 0;   // was 0x2A31A4 (gp - 0x664C, .sbss): the scene's frame last seen
        int8_t opBMotionStarted = 0; // was 0x2A31A8 (gp - 0x6648, .sbss, a byte): its guard

        // The opening's scene A (src/opening.cpp, OpA_InitProcess, LoadMotionData).
        int32_t opAMotion = 0;    // was 0x2A30D8 (gp - 0x6718, .sbss): the dancers' next motion, 1..10
        int32_t opAMotionEnd = 0; // was 0x2A30DC (gp - 0x6714, .sbss): 1 once the dancer's frame passed 225
        int8_t titleCloudUp = 0; // was 0x2A30B8 (gp - 0x6738, a byte): the title's cloud reached step 2 (DrawCloud)
        int32_t opAShake = 0;     // was 0x2A311C (gp - 0x66D4): scene A's camera shake divisor (3, 5, 10, 15)
        Float opALift = 0.0f;     // was 0x2A3120 (gp - 0x66D0): the third character's lift at kind 36 (a float)
        // OpA_DrawProcess's (.sbss; floats but the frame counts; a guard byte after each static): the shade, the extra
        // characters' frames, the fog's wait, the light, the fog, the light's wait, the title's scale and its way.
        Float opAShade = 0.0f;           // was 0x2A30C0 (gp - 0x6730)
        Float opAExtraFrames = 0.0f;     // was 0x2A30D4 (gp - 0x671C)
        int32_t opAFogWait = 0;          // was 0x2A30E0 (gp - 0x6710)
        Float opALight = 0.0f;           // was 0x2A30E4 (gp - 0x670C)
        int8_t opALightSet = 0;         // was 0x2A30E8 (gp - 0x6708)
        Float opAFog = 0.0f;             // was 0x2A30EC (gp - 0x6704)
        int8_t opAFogSet = 0;           // was 0x2A30F0 (gp - 0x6700)
        int32_t opALightWait = 0;        // was 0x2A30F4 (gp - 0x66FC)
        int8_t opALightWaitSet = 0;     // was 0x2A30F8 (gp - 0x66F8)
        uint32_t opATitleScale = 0;      // was 0x2A30FC (gp - 0x66F4)
        int8_t opATitleScaleSet = 0;    // was 0x2A3100 (gp - 0x66F0)
        int32_t opATitleGrowing = 0;     // was 0x2A3104 (gp - 0x66EC)
        int8_t opATitleGrowingSet = 0;  // was 0x2A3108 (gp - 0x66E8)
        // OPMdsLoad's, from the opening scene list's tags (the tag's id at 0x1DD5xxx in the name): written there,
        // read nowhere unless said. .sdata ones keep their initial values.
        int32_t opMdsTagEB8 = 1;          // was 0x2A2224 (gp - 0x75CC, .sdata = 1)
        uint32_t opMdsTagDE8 = 0x3f800000; // was 0x2A2228 (gp - 0x75C8, .sdata = 1.0f)
        uint32_t opMdsTagFA8 = 0x44480000; // was 0x2A2240 (gp - 0x75B0, .sdata = 800.0f)
        uint8_t opMdsTagE00[3] = {0x60, 0xa0, 0xef}; // was 0x2A2244.. (gp - 0x75AC, .sdata, 3 bytes): a colour
        uint32_t opMdsTagE50[3] = {};     // was 0x2A3050.. (gp - 0x67A0, .sbss, a byte in each of 3 words): a colour
        int32_t opMdsTagE30Set = 0;       // was 0x2A305C (gp - 0x6794): 1 once the screen's values were set
        Float opMdsTagE70[7] = {};     // was 0x2A3060.. (gp - 0x6790): two ints then five floats
        int32_t opMdsCount610 = 0;        // was 0x2A307C (gp - 0x6774): the entries put in 0x1E0E610's table
        int32_t opMdsCount710 = 0;        // was 0x2A3080 (gp - 0x6770): the entries put in 0x1E0E710's table
        int32_t opMdsTagED0[2] = {};      // was 0x2A3084.. (gp - 0x676C): two ints
        int32_t opMdsListA = 0;           // was 0x2A3098 (gp - 0x6758): the characters added to 0x1E1A450
        int32_t opMdsListB = 0;           // was 0x2A309C (gp - 0x6754): the objects added to 0x1E1AF40
        int32_t opMdsTagCount = 0;        // was 0x2A30A0 (gp - 0x6750): the entries of gp - 0x75B8's tag
        uint32_t opMdsBuffer = 0;         // was 0x2A30AC (gp - 0x6744): a buffer from 0x127800 (guest)
        uint32_t opMdsModel = 0;          // was 0x2A30B0 (gp - 0x6740): the model from 0x1262B0 (guest)
        uint8_t opFogColour[3] = {0x60, 0xa0, 0xef}; // was 0x2A2220.. (gp - 0x75D0, .sdata, 3 bytes): OPMdsLoad sets it
        // OpC_DrawProcess's: the bomb cue's OpBgmPlay played, the white flash on (a static) and its level (a static,
        // 255 down by 4), the statics' guard bytes.
        int32_t opCCuePlayed = 0;         // was 0x2A31E8 (gp - 0x6608)
        int32_t opCFlash = 0;             // was 0x2A3248 (gp - 0x65A8)
        int8_t opCFlashSet = 0;          // was 0x2A324C (gp - 0x65A4)
        int32_t opCFlashLevel = 0;        // was 0x2A3250 (gp - 0x65A0)
        int8_t opCFlashLevelSet = 0;     // was 0x2A3254 (gp - 0x659C)
        // The rush's MotionProcess statics: the motion's last cue frame and the frames at the script's step 19.
        int32_t rushMotionCue = 0;        // was 0x2A33CC (gp - 0x6424)
        int8_t rushMotionCueSet = 0;     // was 0x2A33D0 (gp - 0x6420)
        int32_t rushScriptFrames = 0;     // was 0x2A33D4 (gp - 0x641C)
        int8_t rushScriptFramesSet = 0;  // was 0x2A33D8 (gp - 0x6418)
        // The opening's music stop word: cleared before each OpBgmPlay; PauseProcess resumes the music unless it
        // is -1 (nothing sets it). OpB_InitProcess's models of its fifth and sixth entries and a word it clears.
        int32_t opBgmStop = 0;            // was 0x2A2FEC (gp - 0x6804)
        Pointer<CFrameVu1> opBEntryModel[2] = {};   // was 0x2A3198.. (gp - 0x6658)
        int32_t opBClearedWord = 0;       // was 0x2A31A0 (gp - 0x6650)

        // main's (src/gamemain.cpp; .sbss): the mode it runs (0..14; the debug menu sets it too, dc_camera reads it),
        // the dungeon's floor (the map - 200), the save menu's mode (InitSave passes it to InitMenuSave: the debug
        // menu's card row 0..3, 2 at the ending's map 1000), VIF1's channel (init_all; main passes it to two calls
        // the build left empty), its statics: one 0 and one 1 (never read) and initialize_data's done flag, each with
        // a guard byte.
        int32_t mainMode = 0;            // was 0x2A2534 (gp - 0x72BC)
        int32_t mainSubMap = 0;          // was 0x2A2520 (gp - 0x72D0)
        int32_t saveMenuMode = 0;          // was 0x2A2544 (gp - 0x72AC)
        int32_t vif1Channel = 0;       // was 0x2A2538 (gp - 0x72B8)
        int32_t mainStatic0 = 0;         // was 0x2A254C (gp - 0x72A4)
        uint8_t mainStatic0Set = 0;      // was 0x2A2550 (gp - 0x72A0)
        int32_t mainStatic1 = 0;         // was 0x2A2554 (gp - 0x729C)
        uint8_t mainStatic1Set = 0;      // was 0x2A2558 (gp - 0x7298)
        int32_t mainDataInitialized = 0; // was 0x2A255C (gp - 0x7294)
        uint8_t mainDataInitializedSet = 0; // was 0x2A2560 (gp - 0x7290)

        // The town editor's start (EditInit, src/editinit.cpp): 1 once started (.sdata 1; never read), 1 once ready
        // (never read), the effects' buffer (guest, 0x800 bytes from the edit allocator), the fourth of
        // run_event_check's flags (cleared, never set), ibox_1's model (LoadTexture), two words cleared (never read),
        // the message window's ClsMes (0x1D3A090) built byte, and a static (1 after the first start: the first one
        // clears gp - 0x70C0 and gp - 0x70B4) with its guard byte. The debug menu's pick with 0x10 (1) or 0x20 (0):
        // map mode 7 then loads the map's own files.
        int32_t edStarted = 1;           // was 0x2A1F58 (gp - 0x7898, .sdata = 1)
        int32_t edReady = 0;             // was 0x2A2818 (gp - 0x6FD8)
        uint32_t edEffectBuffer = 0;     // was 0x2A2840 (gp - 0x6FB0)
        int32_t edEventFlag4 = 0;        // was 0x2A2894 (gp - 0x6F5C)
        Pointer<CFrame> edIbox1Model;       // was 0x2A290C (gp - 0x6EE4)
        int32_t edClearedWord[2] = {};   // was 0x2A2918.. (gp - 0x6ED8)
        int8_t edMessageBuilt = 0;      // was 0x2A294C (gp - 0x6EA4)
        int32_t edInitOnce = 0;          // was 0x2A2950 (gp - 0x6EA0)
        int8_t edInitOnceSet = 0;       // was 0x2A2954 (gp - 0x6E9C)
        int32_t debugMenuPickedAlt = 0;  // was 0x2A2530 (gp - 0x72C0)
        // The town editor's MainDraw: the map's two flags (copies of 0x1D3D4AC, 0x1D3D4B0; editin's step copies them
        // too: the first hides the ground, the parts, the effects and the event points), one black frame (nothing
        // sets it), and a word main and MainDraw clear (never read).
        uint32_t edMapFlag[2] = {};      // was 0x2A2860.. (gp - 0x6F90)
        int32_t edBlackFrame = 0;        // was 0x2A2870 (gp - 0x6F80)
        int32_t mainClearedWord = 0;     // was 0x2A2548 (gp - 0x72A8)
        // EdMoveChara's (src/edmovechara.cpp): a range (80.0f, .sdata; set to 80 again), and its function statics
        // with their guard bytes: a 30-frame wait after the 0x20 button, the music to fade back in after the fishing
        // (SndBgmFadeIn), one only cleared, the frames in the fishing's state (90 and 120), its long wait (600 and
        // 1251 frames), the stride (a float: footsteps at 10 and 20).
        Float edMoveRange = 80.0f; // was 0x2A1F1C (gp - 0x78D4, .sdata = 80.0f)
        int32_t edMovePressWait = 0;        // was 0x2A26F8 (gp - 0x70F8)
        int8_t edMovePressWaitSet = 0;     // was 0x2A26FC (gp - 0x70F4)
        int32_t edMoveBgm = 0;              // was 0x2A2700 (gp - 0x70F0)
        int8_t edMoveBgmSet = 0;           // was 0x2A2704 (gp - 0x70EC)
        int32_t edMoveUnused = 0;           // was 0x2A2708 (gp - 0x70E8)
        int8_t edMoveUnusedSet = 0;        // was 0x2A270C (gp - 0x70E4)
        int32_t edMoveStateFrames = 0;      // was 0x2A2710 (gp - 0x70E0)
        int8_t edMoveStateFramesSet = 0;   // was 0x2A2714 (gp - 0x70DC)
        int32_t edMoveFishFrames = 0;       // was 0x2A2718 (gp - 0x70D8)
        int8_t edMoveFishFramesSet = 0;    // was 0x2A271C (gp - 0x70D4)
        Float edMoveStride = 0.0f;          // was 0x2A2720 (gp - 0x70D0)
        int8_t edMoveStrideSet = 0;        // was 0x2A2724 (gp - 0x70CC)
        // The dungeon's autoCamTrial: the distance to what blocks the party (a float, 80 when nothing), its statics
        // (one only cleared, the frames to the next test: 0..60) with their guard bytes.
        Float camTrialDistance = 0.0f;             // was 0x2A36C0 (gp - 0x6130)
        int32_t camTrialUnused = 0;                // was 0x2A36C4 (gp - 0x612C)
        int8_t camTrialUnusedSet = 0;             // was 0x2A36C8 (gp - 0x6128)
        int32_t camTrialFrames = 0;                // was 0x2A36CC (gp - 0x6124)
        int8_t camTrialFramesSet = 0;             // was 0x2A36D0 (gp - 0x6120)
        // The dungeon's BtCheckDamageProc statics with their guard bytes: the hit sound's wait (30 frames), the hit
        // values' ring slot (0..15).
        int32_t btDamageSoundWait = 0;             // was 0x2A368C (gp - 0x6164)
        int8_t btDamageSoundWaitSet = 0;          // was 0x2A3690 (gp - 0x6160)
        int32_t btDamageEffectSlot = 0;            // was 0x2A3694 (gp - 0x615C)
        int8_t btDamageEffectSlotSet = 0;         // was 0x2A3698 (gp - 0x6158)
        // The dungeon's motionDrive statics with their guard bytes: a part's spin (a float), the status error
        // sound's wait, the frames to the next life regeneration (240).
        Float motionSpin = 0.0f;                   // was 0x2A3674 (gp - 0x617C)
        int8_t motionSpinSet = 0;                 // was 0x2A3678 (gp - 0x6178)
        int32_t motionSoundWait = 0;               // was 0x2A367C (gp - 0x6174)
        int8_t motionSoundWaitSet = 0;            // was 0x2A3680 (gp - 0x6170)
        int32_t motionRegenFrames = 0;             // was 0x2A3684 (gp - 0x616C)
        int8_t motionRegenFramesSet = 0;          // was 0x2A3688 (gp - 0x6168)
        // The dungeon's (GameInit, src/dunmain.cpp): a state (.sdata 1, GameInit sets 2; never read), three words it
        // clears and one it sets (never read), the lamp's level (a float: Draw_MainUnit, the Atla minigame), a flag
        // the Atla minigame sets (never read), the "stayframe" and "shadow_buf" textures (never read).
        int32_t dunInitState = 1;                  // was 0x2A22E0 (gp - 0x7510, .sdata = 1)
        int32_t dunClearedWord[3] = {};            // was 0x2A346C, 0x2A3474, 0x2A34A8 (gp - 0x6384, - 0x637C, - 0x6348)
        int32_t dunSetWord = 0;                    // was 0x2A34E8 (gp - 0x6308)
        Float dunLampLevel = 0.0f;                 // was 0x2A3520 (gp - 0x62D0)
        int32_t dunMiniFlag = 0;                   // was 0x2A3528 (gp - 0x62C8)
        uint32_t dunStayFrameTexture = 0;          // was 0x2A3614 (gp - 0x61DC)
        uint32_t dunShadowBufTexture = 0;          // was 0x2A3618 (gp - 0x61D8)
        // The dungeon's MainDraw: the minigames' shown flags (BtGetGateKey, BtEscape, BtAtraGetShort_Init, the
        // small and big treasure boxes: 0, 1, 2), the shown item's model, the lamp's state (0, 1, 2; Draw_MainUnit's
        // light), the "wepready" texture, and four spinning parts' angles (function statics, floats) with their
        // guard bytes (0x2A3630 + 8 i, + 4).
        int32_t btGateKeyShown = 0;                // was 0x2A2C58 (gp - 0x6B98)
        int32_t btEscapeShown = 0;                 // was 0x2A3508 (gp - 0x62E8)
        int32_t btAtraShortStarted = 0;            // was 0x2A351C (gp - 0x62D4)
        int32_t dunLampState = 0;                  // was 0x2A3524 (gp - 0x62CC)
        int32_t btSmallBoxShown = 0;               // was 0x2A3538 (gp - 0x62B8)
        int32_t btItemModel = 0;                  // was 0x2A3548 (gp - 0x62A8)
        int32_t btBigBoxShown = 0;                 // was 0x2A3550 (gp - 0x62A0)
        uint32_t dunWepReadyTexture = 0;           // was 0x2A3610 (gp - 0x61E0)
        Float dunDrawSpin[4] = {};              // was 0x2A3630, 0x2A3638, 0x2A3640, 0x2A3648 (gp - 0x61C0..)
        int8_t dunDrawSpinSet[4] = {};            // was 0x2A3634, 0x2A363C, 0x2A3644, 0x2A364C (gp - 0x61BC..)
        // The editor's key lock (bits 0 and 1: EdMoveChara sets them, keylock reads them), the fishing's state (2, 3,
        // 4...) and its message count; the town editor's thunder (_DRAW_THUNDER; MainDraw), the dungeon's all-draw flag
        // (_ALL_DRAW_FLAG).
        int32_t edKeyLock = 0;                     // was 0x2A26E4 (gp - 0x710C)
        int32_t edFishState = 0;                   // was 0x2A26E8 (gp - 0x7108)
        int32_t edFishMsgCount = 0;                // was 0x2A26EC (gp - 0x7104)
        int32_t edThunder = 0;                     // was 0x2A2868 (gp - 0x6F88)
        int32_t dunAllDraw = 0;                    // was 0x2A3560 (gp - 0x6290)
        // The town editor's pause (EdEventMode sets it; DrawSysGra draws the pause sprite, MainDraw and the
        // interior's skip their steps), the water splash played (CheckHealingWater sets it, WaterSplash_Init and
        // motionDrive clear it), the floor's start logo texture (LoadStartLogo), the bomb effects' array and the
        // bomb light (GameInit: 0x1EFFED0, 0x1F00110).
        int32_t edPaused = 0;                      // was 0x2A286C (gp - 0x6F84)
        int32_t btWaterSplashed = 0;               // was 0x2A3504 (gp - 0x62EC)
        uint32_t dunStartLogoTexture = 0;          // was 0x2A360C (gp - 0x61E4)
        int32_t dunBombEffects = 0;               // was 0x2A35E4 (gp - 0x620C)
        Pointer<CShockWave> dunBombLight;                 // was 0x2A35E8 (gp - 0x6208)
        // The dungeon's models from its LoadData: the empty box ("kara0N.mds"; GameInit hands it on), the bomb lock
        // and the item mark ("bic.mds"), both drawn by MainDraw.
        uint32_t dunKaraModel = 0;                 // was 0x2A34FC (gp - 0x62F4)
        uint32_t dunBombLockModel = 0;             // was 0x2A3578 (gp - 0x6278)
        uint32_t dunBicModel = 0;                  // was 0x2A357C (gp - 0x6274)
        // The Atla parts page's textures loaded (InitMenuAtoraSelect and the menu's set-up; DrawMenuAtoraSelect
        // reads it) and the dungeon's shots (GameInit: 0x1EC8540; motionDrive steps them, MainDraw draws them,
        // BattleActionPlay_Jinn starts one).
        int32_t atoraSelectLoaded = 0;             // was 0x2A2ED8 (gp - 0x6918)
        Pointer<CShot> dunShots;                     // was 0x2A35D4 (gp - 0x621C)
        // The town editor's ground (EditInit allocates the arrays; LoadGroundData and LoadObjectParts fill them):
        // the areas (CEditArea), the built parts by number and the parts of kind 1 and of kinds 2 and 3 (CMapParts),
        // the villagers (CCharacter), sky 5's frame, the PTS file and the map's pack.
        int32_t edAreas = 0;                      // was 0x2A28DC (gp - 0x6F14)
        Pointer<CMapParts> edBuildParts;                 // was 0x2A28E0 (gp - 0x6F10)
        int32_t edParts23 = 0;                    // was 0x2A28E4 (gp - 0x6F0C)
        int32_t edParts1 = 0;                     // was 0x2A28E8 (gp - 0x6F08)
        Pointer<CCharacter> edVillagers;                  // was 0x2A28EC (gp - 0x6F04)
        uint32_t edSky5Frame = 0;                  // was 0x2A28F8 (gp - 0x6EF8)
        uint32_t edPtsBuffer = 0;                  // was 0x2A29D4 (gp - 0x6E1C)
        uint32_t edGroundPack = 0;                 // was 0x2A29D8 (gp - 0x6E18)
        // The opening's scene C: its glow's phase (float bits, 0 to 1), the demon beam's body point (0..5), the
        // music's started flag and count (OpC_InitProcess clears them, OpC_SoundProcess runs them).
        Float opCGlow = 0.0f;                      // was 0x2A31E4 (gp - 0x660C)
        int32_t opCBeamPoint = 0;                  // was 0x2A31E0 (gp - 0x6610)
        int32_t opCMusicStarted = 0;               // was 0x2A31EC (gp - 0x6604)
        int32_t opCMusicCount = 0;                 // was 0x2A31F0 (gp - 0x6600)
        // The town editor's view mode, its drawing off, the script's camera targets (the place's object, the look's
        // character and object), the record an item choice goes to, the save screen's config-read flag, the dungeon's
        // item icon loaded, the Atla plate's texture, the debug camera switch.
        int32_t edViewMode = 0;                    // was 0x2A26E0 (gp - 0x7110)
        int32_t edDrawOff = 0;                     // was 0x2A285C (gp - 0x6F94)
        uint32_t edCamPosObject = 0;               // was 0x2A2A44 (gp - 0x6DAC)
        Pointer<CCharacter> edCamRefChara;                // was 0x2A2A3C (gp - 0x6DB4)
        uint32_t edCamRefObject = 0;               // was 0x2A2A40 (gp - 0x6DB0)
        Pointer<ScriptStackData> edUseItemRecord;              // was 0x2A2A20 (gp - 0x6DD0)
        int32_t saveMenuConfigRead = 0;            // was 0x2A2510 (gp - 0x72E0)
        int32_t btItemIconLoaded = 0;              // was 0x2A35C8 (gp - 0x6228)
        uint32_t atoraPlateTexture = 0;            // was 0x2A2EA4 (gp - 0x694C)
        int32_t edDebugCamera = 0;                 // was 0x2A2730 (gp - 0x70C0)
        // The dungeon floor definitions' (TEIGIMdsLoad): the debug value, the fog's two colours (.sdata 0x60, 0xA0,
        // 0xEF) and the background's two (MainDraw's MGSetFogParm and MGSetBGColor), the parts', frame animations',
        // file paths' and collisions' counts.
        int32_t teigiDebug = 1;                    // was 0x2A1FCC (gp - 0x7824, .sdata 1)
        uint8_t dunFogColour[3] = {0x60, 0xa0, 0xef}; // was 0x2A22E4.. (gp - 0x750C, .sdata, 3 bytes)
        uint8_t dunFogColour2[3] = {0x60, 0xa0, 0xef}; // was 0x2A22E8.. (gp - 0x7508, .sdata)
        uint8_t dunBgColour[3] = {};               // was 0x2A34C4.. (gp - 0x632C, 3 bytes)
        uint8_t dunBgColour2[3] = {};              // was 0x2A34C8.. (gp - 0x6328, 3 bytes)
        int32_t teigiPartsCount = 0;               // was 0x2A2C04 (gp - 0x6BEC)
        int32_t teigiFrameAnimCount = 0;           // was 0x2A2C08 (gp - 0x6BE8)
        int32_t teigiFilePathCount = 0;            // was 0x2A2C0C (gp - 0x6BE4)
        int32_t teigiColCount = 0;                 // was 0x2A2C10 (gp - 0x6BE0)
        // The dungeon's play (MoveChara) and its readers:
        // The message window remade (the opening's DrawMess reads it), .sdata 1.
        int32_t mesWinRemake = 1;                  // was 0x2A1EB8 (gp - 0x7938)
        int32_t mesWinRemake2 = 1;                 // was 0x2A1EBC (gp - 0x7934): set with it, .sdata 1
        // The move's scale (float bits; TEIGIMdsLoad sets it), .sdata 1.0f.
        uint32_t dunMoveScale = 0x3f800000;        // was 0x2A1FD0 (gp - 0x7820)
        // The character shown (the active one), .sdata -1.
        int32_t dunShownChara = -1;                // was 0x2A22F0 (gp - 0x7500)
        uint32_t dunCameraKeep = 0;                // was 0x2A3460 (gp - 0x6390): the camera (gp - 0x62F0) kept
        uint32_t dunCameraKeep2 = 0;               // was 0x2A3464 (gp - 0x638C): the follow camera (gp - 0x6358) kept
        int32_t dunLockTarget = 0;                 // was 0x2A3480 (gp - 0x6370): a target, -1 none (MainDraw)
        int32_t dunLockTarget2 = 0;                // was 0x2A3484 (gp - 0x636C): a second, -1 none
        int32_t dunMoveCount = 0;                  // was 0x2A3488 (gp - 0x6368): a count of the move's loop
        uint32_t dunMenuButton = 0;                // was 0x2A3490 (gp - 0x6360): the menu's pad button (GameInit 0x40)
        int32_t dunEyeCameraOn = 0;                // was 0x2A34A4 (gp - 0x634C): the eye camera on
        uint32_t dunFloorKeep = 0;                 // was 0x2A34AC (gp - 0x6344): gp - 0x6340 kept
        // Set while the map is drawn (DrawMapCalc; MainDraw).
        int32_t dunMapCalc = 0;                    // was 0x2A34CC (gp - 0x6324)
        // The fourth of the HUD flags (gp - 0x6314.. are the others; the minigames set them).
        int32_t dunHudFlag = 0;                    // was 0x2A34D8 (gp - 0x6318)
        int32_t dunPrevStep = 0;                   // was 0x2A3510 (gp - 0x62E0): dunFloorTitleStep kept
        // Set when the SE sequences stop (MainDraw, motionDrive).
        int32_t dunSeStopped = 0;                  // was 0x2A3518 (gp - 0x62D8)
        int32_t dunMoveFlag = 0;                   // was 0x2A3554 (gp - 0x629C): a flag of the move
        // The battle paused (the minigames and the menu set it; MainDraw).
        int32_t dunPaused = 0;                     // was 0x2A3564 (gp - 0x628C)
        // The menu open (the minigames; MainDraw).
        int32_t dunMenuOpen = 0;                   // was 0x2A3568 (gp - 0x6288)
        // The chosen character (GameInit, selectChrUnit).
        int32_t dunSelectChara = 0;                // was 0x2A3570 (gp - 0x6280)
        // The lock-on, -1 none (the minigames clear it; MainDraw).
        int32_t dunLockOn = 0;                     // was 0x2A35A4 (gp - 0x624C)
        int32_t dunLockOn2 = 0;                    // was 0x2A35A8 (gp - 0x6248): with it (MainDraw)
        // The treasure box opened, -1 none (the minigames).
        int32_t btBoxIndex = 0;                    // was 0x2A35AC (gp - 0x6244)
        // A distance (float bits; motionDrive reads it).
        Float dunMoveDist = 0.0f;                  // was 0x2A35B8 (gp - 0x6238)
        Float dunMoveDist2 = 0.0f;                 // was 0x2A35BC (gp - 0x6234): another
        // The play time running (MainDraw; GameInit clears).
        int32_t dunPlayStarted = 0;                // was 0x2A35C4 (gp - 0x622C)
        int32_t dunTrapIndex = 0;                  // was 0x2A35CC (gp - 0x6224): a trap or zone, -1 none
        // The dungeon's mode (GameInit 400; motionDrive reads it).
        int32_t dunMode = 0;                       // was 0x2A35EC (gp - 0x6204)
        int32_t dunTimer = 0;                      // was 0x2A35F8 (gp - 0x61F8): a timer (360)
        int32_t dunTimer2 = 0;                     // was 0x2A35FC (gp - 0x61F4): a timer (60)
        // The data buffer (gp - 0x746C) kept (GameInit, BtMapJumpLoad).
        uint32_t dunDataBuffer = 0;                // was 0x2A3604 (gp - 0x61EC)
        int32_t dunCamSpeedSet = 0;                // was 0x2A3620 (gp - 0x61D0): the camera's speed set
        int32_t dunMoveReset = 0;                  // was 0x2A3624 (gp - 0x61CC): the move's reset (MainDraw; GameInit)
        // The follow camera's distance kept (float bits).
        Float dunCamDistance = 0.0f;               // was 0x2A3650 (gp - 0x61A0)
        Float dunCamHeight = 0.0f;                 // was 0x2A3654 (gp - 0x619C): its height kept
        // The stick's turn (float bits; autoCamTrial reads it).
        Float dunCamAngle = 0.0f;                  // was 0x2A3658 (gp - 0x6198)
        // three function statics of MoveChara and their first-call bytes:
        int32_t dunMoveStatic[3] = {};            // was 0x2A365C, 0x2A3664, 0x2A366C (gp - 0x6194..)
        int8_t dunMoveStaticSet[3] = {};          // was 0x2A3660, 0x2A3668, 0x2A3670 (gp - 0x6190..)
        // The dungeon's loop (GameLoop), its floor title and mini map, the script's menus, the Atla parts info:
        // The floor title's frame (FloorTitleOn 0; MoveChara), .sdata -1.
        int32_t dunFloorTitleFrame = -1;           // was 0x2A22EC (gp - 0x7504)
        // The floor title on (FloorTitleOn; MoveChara, MainDraw).
        int32_t dunFloorTitle = 0;                 // was 0x2A350C (gp - 0x62E4)
        // Its step (FloorTitleOn -96; MoveChara, MainDraw).
        int32_t dunFloorTitleStep = 0;             // was 0x2A3514 (gp - 0x62DC)
        // Ruby's element this floor (TEIGIAnalyz draws 0..4; _GET_RUBY_ELEMENT).
        int32_t dunRubyElement = 0;                // was 0x2A3470 (gp - 0x6380)
        // The mini map's status (SetMIniMapStatus; GameInit, MainDraw, MoveChara).
        int32_t dunMiniMapStatus = 0;              // was 0x2A35B0 (gp - 0x6240)
        // It kept while off (SetMIniMapStatus 0, back on 1).
        int32_t dunMiniMapSaved = 0;               // was 0x2A35B4 (gp - 0x623C)
        // The town menu asked by the script (_NAME_REGISTRY 6, _GOTO_FP_CHANGE 8, _GOTO_FISH_RANKING 10...).
        int32_t edScriptMenu = 0;                  // was 0x2A2A18 (gp - 0x6DD8)
        // The second of the HUD flags (the minigames; MainDraw, Draw_MainUnitShadow).
        int32_t dunHudFlag2 = 0;                   // was 0x2A34E0 (gp - 0x6310)
        // GameLoop's mode: 1 play (MoveChara), 2 the battle menu, the event items, the entry menu, the escape message,
        // the character change (its table at 0x1DC2E70).
        int32_t dunMenuMode = 0;                   // was 0x2A355C (gp - 0x6294)
        // CharaChangeLoop's result (GameLoop; MoveChara).
        int32_t dunCharaChanged = 0;               // was 0x2A2C44 (gp - 0x6BAC)
        // The floor left (GameLoop returns it; MoveChara sets it).
        int32_t dunExitFloor = 0;                  // was 0x2A35F0 (gp - 0x6200)
        // The dungeon left (GameLoop; MoveChara sets it).
        int32_t dunExitDungeon = 0;                // was 0x2A35F4 (gp - 0x61FC)
        // The floor's battle script running (BtSystemScriptInit 1, After 0; MainDraw, MoveChara).
        int32_t btScriptActive = 0;                // was 0x2A347C (gp - 0x6374)
        // The town editor's parts info (CEditPartsInfo; 0x1D19BF0 once set).
        Pointer<EditPartsInfo> edPartsInfo;                  // was 0x2A2ECC (gp - 0x6924)
        // The dungeon's event mode (BtSystemScriptInit 1, After 0; GameInit, MainDraw, MoveChara, motionDrive).
        int32_t dunEventMode = 0;                  // was 0x2A3608 (gp - 0x61E8)
        // The dungeon's lock-on and eye camera, the HUD flags, the town's script camera and event lock:
        // The first HUD flag (the minigames; ResetStatusInfo, BattleActionDrink, MoveChara).
        int32_t dunHudFlag3 = 0;                   // was 0x2A34DC (gp - 0x6314)
        // The third HUD flag (the minigames; ResetStatusInfo, BattleActionDrink, MoveChara).
        int32_t dunHudFlag4 = 0;                   // was 0x2A34D4 (gp - 0x631C)
        // The town follow camera's character (the script's _SET_CAMERA..., _CAMERA_STEP; EdEventMode).
        Pointer<CCharacter> edFollowChara;                // was 0x2A2A38 (gp - 0x6DB8)
        // A town event running (CheckKeyLock, EdSetFlag, MoveChara; EdInit clears).
        int32_t edEventLock = 0;                   // was 0x2A2874 (gp - 0x6F7C)
        // The lock-on set (SetNearLockOnTarget; LockOffTargte clears).
        int32_t dunLockOnSet = 0;                  // was 0x2A3580 (gp - 0x6270)
        // The monster locked on, -1 none.
        int32_t dunLockOnIndex = 0;                // was 0x2A3584 (gp - 0x626C)
        // The target cursor's monster, -1 none (setTargetCursor).
        int32_t dunCursorTarget = 0;               // was 0x2A358C (gp - 0x6264)
        // The target cursor's step.
        int32_t dunCursorStep = 0;                 // was 0x2A3590 (gp - 0x6260)
        // The lock-on cursor's model (LoadData; SetNearLockOnTarget places it, DrawMonstorCursor draws it).
        uint32_t dunLockOnFrame = 0;               // was 0x2A3574 (gp - 0x627C)
        // The target cursor's grow (float bits; 8.0f when set, shrinking by 0.5f).
        Float dunCursorScale = 0.0f;               // was 0x2A36D4 (gp - 0x611C)
        // The eye camera's turn (float bits; InitEyeCamera from the character).
        Float dunEyeYaw = 0.0f;                    // was 0x2A349C (gp - 0x6354)
        // Its tilt (float bits).
        Float dunEyePitch = 0.0f;                  // was 0x2A34A0 (gp - 0x6350)
        // The town's talk, the fishing spot, the quick character change, the dungeon's main character and actions:
        // The villager talked to (CNPCharacter; EdTalkModeInit, EdNowTalkChara).
        Pointer<CNPCharacter> edTalkChara;                  // was 0x2A2A64 (gp - 0x6D8C)
        // Its talk's info id (EdNowTalkCharaInfoID).
        int32_t edTalkInfo = 0;                    // was 0x2A2A68 (gp - 0x6D88)
        // Which of its three talks (a random 0..2 when it has several).
        int32_t edTalkVariant = 0;                 // was 0x2A2A6C (gp - 0x6D84)
        // The talk's step (EdTalkMode).
        int32_t edTalkStep = 0;                    // was 0x2A2A70 (gp - 0x6D80)
        // The talk's wait.
        int32_t edTalkWait = 0;                    // was 0x2A2A74 (gp - 0x6D7C)
        // Set at the talk's start.
        int32_t edTalkFirst = 0;                   // was 0x2A2A78 (gp - 0x6D78)
        // The talk's page.
        int32_t edTalkPage = 0;                    // was 0x2A2A7C (gp - 0x6D74)
        // The fishing spot's water level (float bits; FishingSetWaterLevel).
        Float fishWaterLevel = 0.0f;               // was 0x2A2B28 (gp - 0x6CC8)
        // Its second (float bits).
        uint32_t fishWaterLevel2 = 0;              // was 0x2A2B2C (gp - 0x6CC4)
        // The ground under the water (float bits; FishingSetGroundLevel).
        Float fishGroundLevel = 0.0f;              // was 0x2A2B30 (gp - 0x6CC0)
        // Its second (float bits).
        Float fishGroundLevel2 = 0.0f;             // was 0x2A2B34 (gp - 0x6CBC)
        // The line's float touching (FishLineStep).
        // The six fish drawn (FishingLoadFish 1, 0 for the spot 3; FishingDrawFish, FishLineDraw), .sdata 1.
        int32_t fishDrawAll = 1;                   // was 0x2A1FA0 (gp - 0x7850)
        // The hook's frame the bait is on (FishingLoadEsa; FishingDeleteEsa, FishingStepFish, FishLineDraw).
        Pointer<CFrameVu1> fishEsaHook;                  // was 0x2A2B3C (gp - 0x6CB4)
        // FishingLoadEsa's argument (FishingInit -99).
        int32_t fishEsaArg = 0;                    // was 0x2A2B54 (gp - 0x6C9C)
        // The hook's frame (FishingLoad; FishingDrawFish, FishLineDraw).
        uint32_t fishHookFrame = 0;                // was 0x2A2B44 (gp - 0x6CAC)
        // The rod tip's frame (FishingLoad; FishLineDraw).
        Pointer<CFrame> fishRodFrame;                 // was 0x2A2B48 (gp - 0x6CA8)
        // The spot's data file (FishingLoad; FishingInit -99).
        int32_t fishData = 0;                     // was 0x2A2B4C (gp - 0x6CA4)
        int32_t fishLineHit = 0;                   // was 0x2A2B38 (gp - 0x6CB8)
        // The spot's collision polygons (FishingLoad, FishingSetCPoly; FishLineStep).
        int32_t fishPolys = 0;                    // was 0x2A2B68 (gp - 0x6C88)
        // Their count.
        int32_t fishPolyCount = 0;                 // was 0x2A2B6C (gp - 0x6C84)
        // The quick character change's place (StartQuickChange's argument).
        int32_t ccPlaceX = 0;                      // was 0x2A2F68 (gp - 0x6888)
        // Its y.
        int32_t ccPlaceY = 0;                      // was 0x2A2F6C (gp - 0x6884)
        // Its menu data buffer (LoadFileBGMenuData).
        uint32_t ccBuffer = 0;                     // was 0x2A2F78 (gp - 0x6878)
        // Its texture (CharaChangeLoop).
        Pointer<CTexture> ccTexture;                    // was 0x2A2F7C (gp - 0x6874)
        // The dungeon status it changes (CDngStatusData).
        Pointer<CDngStatusData> ccStatus;                     // was 0x2A2F80 (gp - 0x6870)
        // Its window's rate (float bits; .sdata 60.0f, StartQuickChange sets it).
        Float ccRate = 60.0f;              // was 0x2A2188 (gp - 0x7668)
        // Ruby's shot effect, -1 none (BattleActionPlay_Ruby; motionDrive clears it).
        int32_t dunRubyShot = 0;                   // was 0x2A3494 (gp - 0x635C)
        // The main character (CCharacter; its frame and place: GameInit, MainDraw, the actions).
        int32_t dunMainChara = 0;                 // was 0x2A3500 (gp - 0x62F0)
        // The active item's slot (the status's + 0x4360; BattleActionDrink, BattleActionThlow).
        int32_t dunItemSlot = 0;                   // was 0x2A3598 (gp - 0x6258)
        // The quick change's cursor (16 bits).
        int16_t ccCursor = 0;                      // was 0x2A2F70 (gp - 0x6880, its low half)
        // Its step (16 bits).
        int16_t ccStep = 0;                        // was 0x2A2F74 (gp - 0x687C, its low half)
        // The fishing line, the floor definitions' entry, the main menu's character select, Ungaga's attack, the title:
        // The line's hook (float pointer; FishLineSetHook; FishLineInit).
        uint32_t fishHook = 0;                     // was 0x2A2B70 (gp - 0x6C80)
        // The line's float (FishLineSetUki; FishLineInit).
        uint32_t fishUki = 0;                      // was 0x2A2B74 (gp - 0x6C7C)
        // The hook's pull (float bits; FishPullHook).
        uint32_t fishPull = 0;                     // was 0x2A2B78 (gp - 0x6C78)
        // The floor definitions' current entry (TEIGIAnalyz, checkArg, TEIGIImgLoad).
        int32_t teigiEntry = 0;                    // was 0x2A2BFC (gp - 0x6BF4)
        // The main menu's "nonchara" texture (DrawCharaSelect).
        Pointer<CTexture> menuNoCharaTexture;           // was 0x2A2D14 (gp - 0x6ADC)
        // The character select's turn step (float bits; InitMenuChara, DrawCharaSelect).
        Float menuTurnStep = 0.0f;                 // was 0x2A2D5C (gp - 0x6A94)
        // A sixth of a turn (float bits; the main menu's init).
        Float menuSixthTurn = 0.0f;                // was 0x2A2D60 (gp - 0x6A90)
        // The character select's x (float bits; .sdata 118.0f).
        Float menuCharaSelectX = 118.0f;    // was 0x2A2014 (gp - 0x77DC)
        // Ungaga's attack state (UngagaKey_Play).
        int32_t ungagaState = 0;                   // was 0x2A2FD0 (gp - 0x6820)
        // Its first-call byte.
        int8_t ungagaStateSet = 0;                // was 0x2A2FD4 (gp - 0x681C)
        // The free map's texture (GameInit; BtCleatRandomMap, BtCleatFreeMap).
        uint32_t dunFreeMapTexture = 0;            // was 0x2A361C (gp - 0x61D4)
        // The title's model (TitleInit).
        uint32_t titleModel = 0;                   // was 0x2A341C (gp - 0x63D4)
        // The title screen's mode (TitleLoop, TitleDraw).
        int32_t titleMode = 0;                     // was 0x2A3420 (gp - 0x63D0)
        // The title's scene (CSc; TitleInit, TitleLoop, TitleDraw).
        int32_t titleScene = 0;                   // was 0x2A342C (gp - 0x63C4)
        // A second scene (CSc).
        uint32_t titleSceneB = 0;                  // was 0x2A3430 (gp - 0x63C0)
        // A third.
        uint32_t titleSceneC = 0;                  // was 0x2A3434 (gp - 0x63BC)
        // The logo's alpha (CLogo::Move).
        int32_t titleLogoAlpha = 0;              // was 0x2A3438 (gp - 0x63B8)
        // The title's step.
        int32_t titleStep = 0;                     // was 0x2A343C (gp - 0x63B4)
        // Its fade.
        uint32_t titleFade = 0;                    // was 0x2A3440 (gp - 0x63B0)
        // A second fade.
        int32_t titleFadeB = 0;                   // was 0x2A3444 (gp - 0x63AC)
        // The scene out (CSc::Out).
        int32_t titleOut = 0;                      // was 0x2A344C (gp - 0x63A4)
        // A wait.
        int32_t titleLoopWait = 0;                 // was 0x2A3450 (gp - 0x63A0)
        // A fifth scene (CSc).
        uint32_t titleSceneE = 0;                  // was 0x2A3454 (gp - 0x639C)
        // The title's flag (a byte).
        uint8_t titleFlag = 0;                     // was 0x2A3448 (gp - 0x63A8)
        // A second (a byte).
        int8_t titleFlagB = 0;                    // was 0x2A3458 (gp - 0x6398)
        // The characters' step hold, the world map, the Atla tips, the opening's dancers and maps:
        // The characters' steps held (the town paused sets it; CCharacter::Step, ShadowStep, ClothStep).
        int32_t charaStepHold = 0;                 // was 0x2A2478 (gp - 0x7378)
        // The world map's place entry (the table at 0x2935C0, 16 bytes each; MenuMoveKey, DrawMenuMove).
        Pointer<WorldMapPlace> worldMapEntry;                // was 0x2A2DBC (gp - 0x6A34)
        // The world map's marker frame (LoadWorldMap, MenuMoveKey).
        uint32_t worldMapFrame = 0;                // was 0x2A2DC0 (gp - 0x6A30)
        // The world map's texture (LoadWorldMap, DrawMenuMove, DrawMapCheck).
        uint32_t worldMapTexture = 0;              // was 0x2A2DC4 (gp - 0x6A2C)
        // The Atla tips' info (AtoraTipInfoInit; AtoraBoardKey, AtoraTipKey, AtoraMenuTipCancel).
        Pointer<HaveItem> atoraTipInfo;                 // was 0x2A2ED4 (gp - 0x691C)
        // The opening's dancer scene, 0..2 (MoveDancers, DrawDancer, OpB_DrawProcess).
        int32_t opDancerScene = 0;                 // was 0x2A2FF4 (gp - 0x67FC)
        // The opening's second part's scene (OpB_DrawProcess).
        int32_t opBScene = 0;                     // was 0x2A30B4 (gp - 0x673C)
        // The opening's two map models (files 4 and 5: MapLoad, MapLoad2; OpC_InitProcess's loop over both).
        Pointer<CFrameVu1> opMapModels[2] = {};              // was 0x2A31C8, 0x2A31CC (gp - 0x6628, - 0x6624)
        // The name entry, the fish record board, the dungeon entry board:
        // The name entry's name (its buffer; InitNameRegist; CheckName's NameCompare).
        Pointer<SaveCharaName> nameEnterName;                // was 0x2A2FAC (gp - 0x6844)
        // The character named (InitNameRegist).
        uint32_t nameEnterChara = 0;               // was 0x2A2FB0 (gp - 0x6840)
        // The name entry's first texture (NameEnterDraw...).
        uint32_t nameTexture0 = 0;                 // was 0x2A2FB4 (gp - 0x683C)
        // Its second.
        uint32_t nameTexture1 = 0;                 // was 0x2A2FB8 (gp - 0x6838)
        // Its third.
        uint32_t nameTexture2 = 0;                 // was 0x2A2FBC (gp - 0x6834)
        // Its fourth.
        uint32_t nameTexture3 = 0;                 // was 0x2A2FC0 (gp - 0x6830)
        // The fish record board's texture (the fishing menu's init; FishRecordViewBoard...).
        uint32_t fishRecordTexture = 0;            // was 0x2A2CB8 (gp - 0x6B38)
        // The dungeon entry board's texture (its menu's init; DunEnterBoard...).
        Pointer<CTexture> dunEnterTexture;              // was 0x2A2F54 (gp - 0x689C)
        // The name entry's table (a byte).
        int8_t nameEnterKana = 0;                 // was 0x2A2FC4 (gp - 0x682C)
        // Its cursor set (a byte).
        int8_t nameEnterCursorSet = 0;            // was 0x2A2FC8 (gp - 0x6828)
        // The personal board:
        // The personal board's weapons (InitPersonalBoardMode; the board's pushes and draws, CommonIconDraw).
        Pointer<CDngStatusData> pbWeapons;                    // was 0x2A2F90 (gp - 0x6860)
        // The personal board (PERSONAL_BOARD: its menu kind first; InitPersonalBoardMode; PersonalBoardTagDraw...).
        Pointer<PersonalBoard> pbBoard;                      // was 0x2A2F98 (gp - 0x6858)
        // The item and weapon menus:
        // The menu's fade on the screens it opens (-1 while it backs out; DrawBtlMenuBar, ItemMenuMainKey).
        int32_t menuScreenFade = -1;               // was 0x2A2020 (gp - 0x77D0)
        // The item menu's weapon icons read (StartBGReadItemMenuWepIcon clears it, ItemMenuMainKey sets it).
        uint32_t itemMenuWepIconRead = 0;          // was 0x2A2CE0 (gp - 0x6B10)
        // The item menu's texture block (EnterItemPolygonView replaces it; the level-up's effects).
        uint32_t itemMenuTexBlock = 0;             // was 0x2A2CE8 (gp - 0x6B08)
        // The item menu's held item's model built (DngActItemModelBuild).
        uint32_t itemMenuModelBuilt = 0;           // was 0x2A2CEC (gp - 0x6B04)
        // The weapon menu's effect read buffer (the build buffer + 0xEC010; WeaponSelectKey).
        uint32_t weaponEffectReadBuf = 0;          // was 0x2A2D08 (gp - 0x6AE8)
        // The "status" texture (ReadSyncItemMenuWepIcon, ItemMenuModeDraw; the trash item's board).
        uint32_t statusTexture = 0;                // was 0x2A2D0C (gp - 0x6AE4)
        // The "charaface" texture (BtlMenuTexBlockEnter).
        Pointer<CTexture> charaFaceTexture;             // was 0x2A2D10 (gp - 0x6AE0)
        // The "btstatus2" texture (BtlMenuTexBlockEnter; the status sheets' marks).
        Pointer<CTexture> btStatus2Texture;             // was 0x2A2D18 (gp - 0x6AD8)
        // The weapon menu's blink frame (WeaponMenuDraw: % 50, wrapped at 1000001).
        int32_t weaponMenuBlink = 0;               // was 0x2A2D9C (gp - 0x6A54)
        // Its first-draw byte.
        int8_t weaponMenuBlinkSet = 0;            // was 0x2A2DA0 (gp - 0x6A50)
        // The menus' core state:
        // The menus' language (the menu's texture and messages by it).
        int32_t menuLanguage = 1;                  // was 0x2A200C (gp - 0x77E4)
        // The menu's mode (the main menu's screens; the item views by it).
        uint32_t menuMode = 0;                     // was 0x2A2CC8 (gp - 0x6B28)
        // The menu's model buffer (the weapon and item models built in it).
        int32_t menuModelBuffer = 0;              // was 0x2A2CD4 (gp - 0x6B1C)
        // The menu's texture (reloaded on the screens' changes).
        uint32_t menuTexture = 0;                  // was 0x2A2CDC (gp - 0x6B14)
        // The menu's texture block (the weapon menu's, the personal board's).
        uint32_t menuTexBlock = 0;                 // was 0x2A2CE4 (gp - 0x6B0C)
        // The menu's equipped weapon's model (DngWeaponEquipModelBuild).
        uint32_t menuWeaponModel = 0;              // was 0x2A2CF0 (gp - 0x6B00)
        // The menu's weapon model read (1 while reading; SetWeaponBuildValue clears it).
        int32_t menuWeaponModelRead = 0;          // was 0x2A2CF4 (gp - 0x6AFC)
        // The menu's character (its CCharacter, stepped in the menus).
        int32_t menuChara = 0;                    // was 0x2A2CFC (gp - 0x6AF4)
        // The menu's weapon (its WEAPON_HAVE; its model read, its messages).
        Pointer<WeaponHave> menuWeapon;                   // was 0x2A2D04 (gp - 0x6AEC)
        // The menu's items (the status' items: their count from + 0xE).
        Pointer<ItemPack> menuItems;                    // was 0x2A2D50 (gp - 0x6AA0)
        // The menu's have data (InitHaveData, MenuDataSwap).
        Pointer<HaveItem> menuHaveData;                 // was 0x2A2D64 (gp - 0x6A8C)
        // The weapon select's wave (a float, its sinf phase).
        Float weaponSelectWave = 0.0f;             // was 0x2A2D68 (gp - 0x6A88)
        // The weapon select's scroll (a float).
        Float weaponSelectScroll = 0.0f;           // was 0x2A2D6C (gp - 0x6A84)
        // The weapon select's scroll speed (a float, 2.0 at its start).
        Float weaponSelectSpeed = 0.0f;            // was 0x2A2D70 (gp - 0x6A80)
        // The menus' user status, textures; the system message; the dungeon's weapon flag:
        // The system message's entry (0x1CBCA00, 16 bytes each; LoadSystemMessage, InitSystemMes, InitMenuMesSet).
        uint32_t systemMesEntry = 0;               // was 0x2A2528 (gp - 0x72C8)
        // The menu's user status (its CUserStatus: the characters, their weapons at + 0xAA8 each).
        Pointer<CDngStatusData> menuUserStatus;               // was 0x2A2CC4 (gp - 0x6B2C)
        // The "wepstatus" texture (BtlMenuTexBlockEnter; the weapon status' draws).
        Pointer<CTexture> wepStatusTexture;             // was 0x2A2D1C (gp - 0x6AD4)
        // The "perbrd" texture (BtlMenuTexBlockEnter; the menus' boards, cursors and marks).
        Pointer<CTexture> perBrdTexture;                // was 0x2A2F94 (gp - 0x685C)
        // The dungeon's weapon frame flag (set after the character turns; EquipWeaponFrame, LoadWeapon2,
        // SwordDmgCheck1).
        uint32_t dunWeaponFlag = 0;                // was 0x2A34E4 (gp - 0x630C)
        // The debug information, the random map, the opening and title scenes, the dungeon's camera and events:
        // The debug information's page (DebugInfomationIF cycles it; DebugInfomationDraw).
        uint32_t debugInfoPage = 0;                // was 0x2A2BD4 (gp - 0x6C1C)
        // The random map's count (buildRandomMap, setRoomDivid, setRoomObject).
        int32_t randomMapCount = 0;               // was 0x2A2BF4 (gp - 0x6BFC)
        // The opening's pause (the cues, the face changes and the water rings stop while it is set).
        uint32_t opPause = 0;                      // was 0x2A2FF8 (gp - 0x67F8)
        // The opening script's entries read (OPAnalyz).
        uint32_t opScriptEntries = 0;              // was 0x2A308C (gp - 0x6764)
        // The opening script's entry's arguments read (the title's checkArg).
        uint32_t opScriptArgs = 0;                 // was 0x2A3090 (gp - 0x6760)
        // The title's camera (from 0x1DEFF9C; InitProcA, DrawProcB / C / H).
        int32_t titleCamera = 0;                  // was 0x2A33A0 (gp - 0x6450)
        // The dungeon's follow camera (its CCameraFollow; CameraAutoMove, the eye camera, the battle).
        Pointer<CCamera> dunCamera;                    // was 0x2A3498 (gp - 0x6358)
        // The dungeon's event manager (0x1DF36B0, its CDungeonEventMan; _SET_EVENT_SW, the debug information).
        uint32_t dunEventMan = 0;                  // was 0x2A34C0 (gp - 0x6330)
        // The dungeon's keys and actions:
        // The dungeon's action button (the pad's button the attack keys hold; CGamePad::On).
        uint32_t dunActionButton = 0;              // was 0x2A348C (gp - 0x6364)
        // The dungeon's current shot effect (the keys' shots, the weapon's effect).
        Pointer<CShotEffect> dunShotEffect;                // was 0x2A34EC (gp - 0x6304)
        // The dungeon's player character (its CCharacter; its weapon's effect on its frame at + 0xBC).
        Pointer<CCharacter> dunPlayerChara;               // was 0x2A34F0 (gp - 0x6300)
        // The battle told of an action (the keys' On routines set it).
        uint32_t dunBattleTold = 0;                // was 0x2A356C (gp - 0x6284)
        // The dungeon's target (the shots and the camera aim at it).
        uint32_t dunTarget = 0;                    // was 0x2A3588 (gp - 0x6268)
        // The shops:
        // The shop's party (the characters' data the shop reads).
        Pointer<CDngStatusData> shopParty;                    // was 0x2A2C74 (gp - 0x6B7C)
        // The shop's bag (the items carried).
        Pointer<CStockItem> shopBag;                      // was 0x2A2C7C (gp - 0x6B74)
        // The shop's flags.
        Pointer<int> shopFlags;                    // was 0x2A2C80 (gp - 0x6B70)
        // The shop's items' flags.
        uint32_t shopItemFlags = 0;                // was 0x2A2C84 (gp - 0x6B6C)
        // The shop's weapons' flags.
        Pointer<int> shopWeaponFlags;              // was 0x2A2C88 (gp - 0x6B68)
        // The shop's attachments' flags.
        Pointer<int> shopAttachFlags;              // was 0x2A2C8C (gp - 0x6B64)
        // The shop's goods' list.
        Pointer<ShopGood> shopList;                     // was 0x2A2C90 (gp - 0x6B60)
        // The shop's items had (0x1D90108; ShopMenuInit).
        Pointer<HaveItem> shopHaveItems;                // was 0x2A2CA8 (gp - 0x6B48)
        // The shop's weapons had (0x1D9011C; InitHaveWep).
        Pointer<WeaponHave> shopHaveWeapons;              // was 0x2A2CAC (gp - 0x6B44)
        // The shop's attachments had (0x1D90214; InitHaveAttach).
        Pointer<AttachList> shopHaveAttach;               // was 0x2A2CB0 (gp - 0x6B40)
        // The shop's no-input frames (a half; ShopNoInput, the icons' moves).
        int16_t shopNoInput = 0;                   // was 0x2A2CB4 (gp - 0x6B3C)
        // The title's objects and scenes:
        // The title's object animations set (SetObjAnime: 144-byte entries; the scenes' inits clear it).
        int32_t opObjAnimeCount = 0;              // was 0x2A30A4 (gp - 0x674C)
        // The title's objects (16-byte entries at 0x1E1D720; the scenes' inits clear it).
        int32_t opObjCount = 0;                   // was 0x2A30A8 (gp - 0x6748)
        // The title scene's slot (0x11B0-byte entries; -1 none; the scenes' inits).
        int32_t titleSceneSlot = 0;                // was 0x2A33B0 (gp - 0x6440)
        // The monsters' units, damage and drops:
        // CMonstorUnit::CheckDmg's kind (its tables' index).
        uint32_t monDmgKind = 0;                   // was 0x2A2C64 (gp - 0x6B8C)
        // CMonstorUnit::CheckDmg's static word (cleared on its first call).
        uint32_t monDmgStatic = 0;                 // was 0x2A2C68 (gp - 0x6B88)
        // The dungeon's random items (its CRandomItem; the monsters' drops: CheckItemNo).
        uint32_t dunRandomItem = 0;                // was 0x2A34F8 (gp - 0x62F8)
        // The dungeon's hit values (the damage shown: HitValueEntry; CheckDmg, CheckPosition).
        uint32_t dunHitValues = 0;                 // was 0x2A35D0 (gp - 0x6220)
        // The dungeon's monster data (BtLoadMonstor, SetupBaseModel, CMonstorUnit::Step).
        Pointer<CShotEffectPack> dunMonsterData;               // was 0x2A35D8 (gp - 0x6218)
        // Its first-call byte.
        int8_t monDmgStaticSet = 0;               // was 0x2A2C6C (gp - 0x6B84)
        // The dungeon's number and collision data:
        // The dungeon's number (0..; set on the dungeon's start and loads; its files and maps by it).
        int32_t dunNumber = 0;                    // was 0x2A3594 (gp - 0x625C)
        // The floor's collision data (its CCollisionData: the shots', bombs' and monsters' hits).
        Pointer<CCollisionData> dunCollision;                 // was 0x2A35E0 (gp - 0x6210)
        // The option menu:
        // The option menu's config (an SV_CONFIG_SYS * into the save data: GetConfigData; InitMenuOption,
        // ExitMenuOption).
        Pointer<CSaveData> menuOptionConfig;             // was 0x2A2F04 (gp - 0x68EC)
        // The dungeon-entry menu:
        // The dungeon-entry menu's frames while loading (InitDunEnterMenu clears it, DunEnterMenuKey counts).
        uint32_t dunEnterLoadFrame = 0;            // was 0x2A2F50 (gp - 0x68A0)
        // The dungeon-entry menu's dungeon status (a CDngStatusData * into the save data, from gp - 0x6388).
        int32_t dunEnterStatus = 0;               // was 0x2A2F5C (gp - 0x6894)
        // The dungeon's status and its display:
        // The dungeon's CDngStatusData * (the save data's, + 0x540C; GameInit sets it; the warp and the cheats read
        // it).
        Pointer<CDngStatusData> dunStatus;                    // was 0x2A3468 (gp - 0x6388)
        // The alarm's alpha (BtStatusAlarmInit, BtStatusAlarmAnime; topStatusInfo draws with it).
        int32_t btAlarmAlpha = 0;                  // was 0x2A2B90 (gp - 0x6C60)
        // topStatusInfo's statics: two angles it adds a step to each frame (floats), each set once.
        Float statusPulseA = 0.0f;                 // was 0x2A2BB8 (gp - 0x6C38)
        int8_t statusPulseASet = 0;               // was 0x2A2BBC (gp - 0x6C34)
        Float statusPulseB = 0.0f;                 // was 0x2A2BC0 (gp - 0x6C30)
        int8_t statusPulseBSet = 0;               // was 0x2A2BC4 (gp - 0x6C2C)
        // The floor's map made (BtCleatRandomMap, BtCleatFreeMap): the mini map and the status draw it.
        int32_t dunMapReady = 0;                   // was 0x2A359C (gp - 0x6254)
        // The status's pulse on (the dungeon's main loop; topStatusInfo).
        int32_t dunPulseOn = 0;                    // was 0x2A35C0 (gp - 0x6230)
        // The town editor's loops (EditLoop, EditInLoop) and main's:
        // main()'s mode for this pass of its loop (EditLoop checks 5 and 7).
        int32_t mainModeRunning = -1;              // was 0x2A1E8C (gp - 0x7964, .sdata = -1)
        // The edit cursor's part (MainEditMode, EditMenuLoop, FadeOutToEvent).
        int32_t edCursorPart = -1;                 // was 0x2A1F5C (gp - 0x7894, .sdata = -1)
        // An interior's free camera (pad 0x20 switches it; the camera's place kept).
        int32_t interiorFreeCamera = 1;            // was 0x2A1F90 (gp - 0x7860, .sdata = 1)
        // The game's CSaveData * (main sets it to save_data, 0x1CD4140).
        Pointer<CSaveData> saveDataPtr;                  // was 0x2A250C (gp - 0x72E4)
        // The dungeon main enters (LoaderLoop, the debug menu, EditLoop's map jumps).
        int32_t mainDungeon = 0;                   // was 0x2A2514 (gp - 0x72DC)
        // The loaded town (0..5; the warp reads it too).
        int32_t edNowMap = 0;                      // was 0x2A2810 (gp - 0x6FE0)
        // EditInit's villager pick (EdSelectVillager).
        int32_t edVillagerPick = 0;                // was 0x2A2814 (gp - 0x6FDC)
        // The door's objects (+ 0x20 of its event's info; GotoInterior, the map info).
        int32_t edDoorObjects = 0;                // was 0x2A2824 (gp - 0x6FCC)
        // The town's frames since it started (MainMode runs from the second).
        int32_t edFrames = 0;                      // was 0x2A2880 (gp - 0x6F70)
        // Frames since the last map jump (cleared by MapJump).
        int32_t edFramesSinceJump = 0;             // was 0x2A2884 (gp - 0x6F6C)
        // A fade to an event pending (EdFadeOutCheck).
        int32_t edFadeEventPending = 0;            // was 0x2A2898 (gp - 0x6F58)
        // The day's clock stopped (the view mode, events).
        int32_t edStopDay = 0;                     // was 0x2A28A0 (gp - 0x6F50)
        // MainDraw's five switches (EditInit; EditLoop around its draws).
        int32_t edDrawSwitches[5] = {};            // was 0x2A28AC (gp - 0x6F44)
        // The view mode's timer (30 frames; EdCheckViewMode).
        int32_t edViewTimer = 0;                   // was 0x2A28C8 (gp - 0x6F28)
        // EditInit: 1 for the maps below 9 of its kind, read after RunEvent.
        int32_t edMapNoFlag = 0;                   // was 0x2A28CC (gp - 0x6F24)
        // The first ibox model (EditInit; the parts' boxes).
        Pointer<CFrame> edIbox0Model;                 // was 0x2A2908 (gp - 0x6EE8)
        // Frames before EditExit after a map jump.
        int32_t edExitDelay = 0;                   // was 0x2A2910 (gp - 0x6EE0)
        // The BGM's fade, halved each frame.
        int32_t edBgmFade = 0;                     // was 0x2A2914 (gp - 0x6EDC)
        // The fade's frames (0xA0; the doors, EdFadeOutCheck).
        int32_t edFadeFrames = 0;                  // was 0x2A2920 (gp - 0x6ED0)
        // The background read's frames (to 140).
        int32_t edLoadFrames = 0;                  // was 0x2A2930 (gp - 0x6EC0)
        // The edit cursor's angle (a float).
        int32_t edAngle = 0;                      // was 0x2A2934 (gp - 0x6EBC)
        // Its last angle (a float).
        uint32_t edAngleWas = 0;                   // was 0x2A2938 (gp - 0x6EB8)
        // Its angle now (a float).
        Float edAngleNow = 0.0f;                   // was 0x2A293C (gp - 0x6EB4)
        // The cursor's last parts.
        int32_t edPartsWas = 0;                    // was 0x2A2944 (gp - 0x6EAC)
        // EditLoop's statics: a word it sets to -1 once and never reads.
        int32_t edViewLast = 0;                    // was 0x2A2958 (gp - 0x6E98)
        int8_t edViewLastSet = 0;                 // was 0x2A295C (gp - 0x6E94)
        // The map list's top row (14 shown) and cursor.
        int32_t edMapListTop = 0;                  // was 0x2A2960 (gp - 0x6E90)
        int8_t edMapListTopSet = 0;               // was 0x2A2964 (gp - 0x6E8C)
        int32_t edMapListCursor = 0;               // was 0x2A2968 (gp - 0x6E88)
        int8_t edMapListCursorSet = 0;            // was 0x2A296C (gp - 0x6E84)
        // Two words it clears once and never reads.
        int32_t edListUnused = 0;                  // was 0x2A2970 (gp - 0x6E80)
        int8_t edListUnusedSet = 0;               // was 0x2A2974 (gp - 0x6E7C)
        int32_t edModeUnused = 0;                  // was 0x2A2978 (gp - 0x6E78)
        int8_t edModeUnusedSet = 0;               // was 0x2A297C (gp - 0x6E74)
        // Frames after the pad's 0x80 clears the events (4).
        int32_t edEventClearDelay = 0;             // was 0x2A2980 (gp - 0x6E70)
        int8_t edEventClearDelaySet = 0;          // was 0x2A2984 (gp - 0x6E6C)
        // The mode to return to (GameMode).
        int32_t edReturnMode = 0;                  // was 0x2A2988 (gp - 0x6E68)
        // EditLoop's answer after a map jump (1).
        int32_t edJumpResult = 0;                  // was 0x2A298C (gp - 0x6E64)
        int8_t edJumpResultSet = 0;               // was 0x2A2990 (gp - 0x6E60)
        // EditInLoop's GameMode: 0 free walk, 1 talk, 4 event (the warp reads it too).
        int32_t interiorGameMode = 0;              // was 0x2A2A84 (gp - 0x6D6C)
        // A word of the map info's (EditInInit and EditInLoop clear it).
        int32_t interiorMapWord = 0;               // was 0x2A2A8C (gp - 0x6D64)
        // The interior's boxes (LoadData).
        int32_t interiorBoxes = 0;                // was 0x2A2A90 (gp - 0x6D60)
        // A word of the door's (ClothStep, EdDoorOpenSe).
        int32_t interiorDoorWord = 0;              // was 0x2A2A94 (gp - 0x6D5C)
        // The interior's camera mode.
        Pointer<CCamera> interiorCamera;                // was 0x2A2A98 (gp - 0x6D58)
        // The interior's scale (a float).
        Float interiorScale = 0.0f;                // was 0x2A2AA0 (gp - 0x6D50)
        // The interior's object animations (32).
        int32_t interiorObjAnimes = 0;            // was 0x2A2AA4 (gp - 0x6D4C)
        // The interior's four event words.
        int32_t interiorEvents[4] = {};            // was 0x2A2AC0 (gp - 0x6D30)
        // EditInLoop's statics: as EditLoop's.
        int32_t interiorEventClearDelay = 0;       // was 0x2A2AD0 (gp - 0x6D20)
        int8_t interiorEventClearDelaySet = 0;    // was 0x2A2AD4 (gp - 0x6D1C)
        int32_t interiorReturnMode = 0;            // was 0x2A2AD8 (gp - 0x6D18)
        int32_t interiorJumpResult = 0;            // was 0x2A2ADC (gp - 0x6D14)
        int8_t interiorJumpResultSet = 0;         // was 0x2A2AE0 (gp - 0x6D10)
        // The map move's escape (mapmove, the menus, the events).
        int32_t mapEscape = 0;                     // was 0x2A2CBC (gp - 0x6B34)
        // The town's loop and its modes:
        // The town's game mode (1 at boot): the mode its loop runs (MainMode, TalkMode, EventMode, OpenDoorMode set it;
        // the fishing keeps the one before).
        int32_t gameMode = 1;                      // was 0x2A1F50 (gp - 0x78A0)
        int32_t oldGameMode = 0;                   // was 0x2A28D4 (gp - 0x6F1C)
        // The town's requests: going to the dungeon (GotoDungeon), to the menu (TalkMode), back from it
        // (PauseOffCheck).
        int32_t gotoDungeon = 0;                   // was 0x2A2878 (gp - 0x6F78)
        int32_t gotoMenu = 0;                      // was 0x2A2888 (gp - 0x6F68)
        int32_t gotoReturnMenu = 0;                // was 0x2A288C (gp - 0x6F64)
        // The town's sound off count (EdSetSoundOffCount).
        int32_t soundOffCount = 0;                 // was 0x2A2890 (gp - 0x6F60)
        // The villagers' cursor drawn (EdSetCharaCursor).
        int32_t drawNpcCursor = 0;                 // was 0x2A28A4 (gp - 0x6F4C)
        // The town's system event to start (RunSystemEvent).
        int32_t startSystemEvent = 0;              // was 0x2A28C4 (gp - 0x6F2C)
        // The town's ground (its pEditGround: EditMode, EventMode, GetCollision, CheckEditToWalk).
        Pointer<CEditGround> editGround;                   // was 0x2A28D8 (gp - 0x6F18)
        // The camera while talking (TalkMode's NowCamera).
        Pointer<CCamera> talkCamera;                   // was 0x2A28F0 (gp - 0x6F00)
        // A door opening (OpenDoorMode).
        int32_t doorOpen = 0;                      // was 0x2A2924 (gp - 0x6ECC)
        // The town's debug move (CheckEditToWalk).
        int32_t edDebugMove = 0;                   // was 0x2A273C (gp - 0x70B4)
        // ParamDraw's: the part whose name it shows (-1: none), the part in focus, the frames its name has shown.
        int32_t partsNameNum = -1;                 // was 0x2A1F64 (gp - 0x788C)
        Pointer<CMapParts> nowFocusParts;                 // was 0x2A2940 (gp - 0x6EB0)
        int32_t drawPartsNameCount = 0;            // was 0x2A2948 (gp - 0x6EA8)
        // Inside a house (the script's CHECK_PLACE), and the music before going in (SET_OUT_BGM_NO, GET_OUT_BGM_NO).
        int32_t edInterior = 0;                    // was 0x2A281C (gp - 0x6FD4)
        int32_t edBeforeInBgm = 0;                 // was 0x2A2830 (gp - 0x6FC0)
        // The inside view's own: its character (VillagerCollision), its parts' count (GetCollision), the event and the
        // system event to start (RunEvent, RunSystemEvent).
        Pointer<CMainChara> interiorChara;                // was 0x2A2A9C (gp - 0x6D54)
        int32_t interiorPartsNum = 0;              // was 0x2A2AAC (gp - 0x6D44)
        int32_t interiorStartEvent = 0;            // was 0x2A2AB8 (gp - 0x6D38)
        int32_t interiorSystemEvent = 0;           // was 0x2A2ABC (gp - 0x6D34)
        // The back dungeon's flag (BtArrengeMonstor).
        int32_t btUraDungeon = 0;                  // was 0x2A34B4 (gp - 0x633C)
        // The town's event to start (RunEvent, EditInit, EditLoop) and its simple event's (EdSetEventScript, the loops
        // clear it).
        int32_t startEvent = 0;                    // was 0x2A28C0 (gp - 0x6F30)
        int32_t simpleEvent = 0;                   // was 0x2A2A04 (gp - 0x6DEC)
        // CGamePad::UpDate's statics: a frame count and its set-once flag (a byte).
        int32_t padRepeatCount = 0;                // was 0x2A23A8 (gp - 0x7448)
        int8_t padCountSet = 0;                   // was 0x2A23AC (gp - 0x7444)
        // The maps in play, the town's character and scripts, the dungeon's floor map and weapon:
        // The town's character (a CCharacter *, 0x1D331C0 from the start; EdLoadMainChara loads it).
        Pointer<CMainChara> edChara = Pointer<CMainChara>(0x1D331C0u);             // was 0x2A1F54 (gp - 0x789C)
        // The map in play (the towns' and the dungeons' number; the warp reads it).
        int32_t mapNo = 0;                         // was 0x2A2518 (gp - 0x72D8)
        // The town's event scripts and system event scripts (LoadScript loads them).
        uint32_t edEventData = 0;                  // was 0x2A2854 (gp - 0x6F9C)
        uint32_t edSystemEventData = 0;            // was 0x2A2858 (gp - 0x6F98)
        // The inside view's info (its LoadScript; its map info's tags write the light, fog, colour and projection
        // there).
        Pointer<InteriorInfo> interiorInfo;                 // was 0x2A2A80 (gp - 0x6D70)
        // The dungeon's floor map (a CDungeonMap *).
        Pointer<DngMap> nowDngMap;                    // was 0x2A34B8 (gp - 0x6338)
        // The equipped weapon (a WEAPON_HAVE * into the save data).
        Pointer<WeaponHave> nowWeaponHave;                // was 0x2A34F4 (gp - 0x62FC)
        // The read buffer (read_buffer): where the files read from the disc land before they are unpacked (each loader
        // sets it: the menus, the towns, the inside view, the dungeon, the opening, the fishing).
        int32_t readBuffer = 0;                   // was 0x2A2384 (gp - 0x746C)
        // The monster units' table in play (NowMonstorUnit: 0x510 bytes a unit, the current one at + 0x90; the
        // dungeon's monster scripts reach their units through it).
        Pointer<CMonstorUnit> nowMonstorUnit;               // was 0x2A34D0 (gp - 0x6320)
        // CRunEffect::Draw's switch (sw): flipped each step, which side the dust puffs on.
        uint32_t runDustSide = 0;                  // was 0x2A2668 (gp - 0x7188)
        // CTextureAnime::stop_anime: the texture animations held (the town editor's event mode, the draw's pause).
        uint32_t texAnimeStopped = 0;              // was 0x2A2680 (gp - 0x7170)
        // draw_clock: the towns' day clock shown (EdDrawClock).
        uint32_t drawClock = 0;                    // was 0x2A28A8 (gp - 0x6F48)
        // BtlMenuReadBlock: the menu's texture block read (its loads and their end).
        uint32_t battleMenuReadBlock = 0;          // was 0x2A2CD0 (gp - 0x6B20)
        // BtlMenuReadEndFlag: the menu's textures all read.
        uint32_t battleMenuReadEnd = 0;            // was 0x2A2CD8 (gp - 0x6B18)
        // BtlHelpWinAlpha: the menu's help window's alpha (its fade).
        int32_t battleHelpAlpha = 0;              // was 0x2A2D3C (gp - 0x6AB4)
        // BtEquipMasuisyou: the magic crystal (the minimap's monsters) equipped.
        uint32_t equipMasuisyou = 0;               // was 0x2A35A0 (gp - 0x6250)
        // BattleMenuFlag: the battle menu's state, set by the item, weapon and map menus and cleared on their exit.
        int32_t battleMenuFlag = -1;     // was 0x2A2010 (gp - 0x77E0)
        // BtlEffectCt: the menu's level-up effect's timer (a float's bits).
        Float battleEffectCount = 0.0f;            // was 0x2A2D74 (gp - 0x6A7C)
        // StayTex: the menus' resident texture (set by their inits, read by their draws).
        uint32_t stayTexture = 0;                  // was 0x2A2E90 (gp - 0x6960)
        // NowDranMapField: the dungeon's current map field (a CDranMapField *).
        Pointer<DranMapField> nowDranMapField;              // was 0x2A34BC (gp - 0x6334)
        // setTexAnimCnt: setTexAnim's counter (its texture animation's frame).
        uint32_t setTexAnimCount = 0;              // was 0x2A2AFC (gp - 0x6CF4)
        // setTexAnimCntf: setTexAnim's float counter (its bits), reset to 0 by it.
        Float setTexAnimTime = 0.0f;               // was 0x2A2B00 (gp - 0x6CF0)
        // MesAbsDrawOff: the message windows' absolute-draw switch (DrawMesWin and DrawMesWin_sub read it).
        uint32_t mesAbsDrawOff = 0;                // was 0x2A25A4 (gp - 0x724C)
        // EditMapInfo: the town editor's map table (an EDIT_MAP_INFO *).
        Pointer<EditMapInfo> editMapList;                  // was 0x2A2850 (gp - 0x6FA0)
        // NowTime: the town's clock (a float's bits; EdGetClock and EdSetClock).
        Float editNowTime = 0.0f;                  // was 0x2A28F4 (gp - 0x6EFC)
        // LanguageCode: the game's language (LoadSystemMessage, the menus' and the scripts' file names).
        int32_t languageCode = 1;                 // was 0x2A1E88 (gp - 0x7968)
        // NextMapNo: the map the town loop goes to next (main, MapJump, MenuLoop; the port's warp).
        uint32_t nextMapNo = 0xFFFFFFFFu;          // was 0x2A1E90 (gp - 0x7960)
        // StartEventNo: the event a map starts with (main, MapJump, EditInit).
        int32_t startEventNo = 0;                 // was 0x2A2524 (gp - 0x72CC)
        // exit_loop: the town editor's loop ends (EdExitLoop sets it; the port's warp reads it).
        uint32_t editExitLoop = 0;                 // was 0x2A287C (gp - 0x6F74)
        // Cursor: the language select's cursor (LangsetInit, LangsetLoop).
        int32_t langsetCursor = 0;                // was 0x2A2FDC (gp - 0x6814)
        // Proc: the language select's step (LangsetInit, LangsetLoop).
        uint32_t langsetProc = 0;                  // was 0x2A2FE0 (gp - 0x6810)
        // DmaCH8: DMA channel 8's register block (0x1000D000), set by MGInit.
        uint32_t dmaCh8 = 0;                       // was 0x2A23C0 (gp - 0x7430)
        // CursorVibeCnt: the menus' cursor wobble counter (the battle, edit, shop and title menus).
        int32_t cursorVibeCnt = 0;                // was 0x2A2EE8 (gp - 0x6908)
        // end_flag: the loading screen is over (check_now_loading, init_now_loading; its vblank callback returns at
        // once).
        uint32_t loadingEnd = 1;                   // was 0x2A1ED0 (gp - 0x7920)
        // VSyncCallBack2: the game's vblank callback VSyncCallBack calls (MGInitVSyncCallBack sets it).
        uint32_t vsyncCallback = 0;                // was 0x2A2408 (gp - 0x73E8)
        // call_back_active: VSyncCallBack is running (MGInitVSyncCallBack waits while it is).
        uint32_t vsyncCallbackActive = 0;          // was 0x2A240C (gp - 0x73E4)
        // nl_start_cnt: the loading screen's frames before it shows (init_now_loading, VSyncCallBack_Load).
        int32_t loadingStartCount = 0;            // was 0x2A25BC (gp - 0x7234)
        // col_cnt: the loading screen's fade (a float).
        Float loadingColour = 0.0f;                // was 0x2A25C0 (gp - 0x7230)
        // col_add: the fade's step (a float).
        Float loadingColourStep = 0.0f;            // was 0x2A25C4 (gp - 0x722C)
        // logo_count: the loading screen's logo animation.
        uint32_t loadingLogoCount = 0;             // was 0x2A25C8 (gp - 0x7228)
        // count: the loading screen's frame count.
        int32_t loadingCount = 0;                 // was 0x2A25CC (gp - 0x7224)
        // map_title_no: the map whose title the loading screen shows (0x321: the logo).
        uint32_t loadingTitleNo = 0;               // was 0x2A25D0 (gp - 0x7220)
        // now_loading_vsync_end: VSyncCallBack_Load's frame is done (wait_now_loading_vsync spins on it).
        uint32_t loadingVSyncEnd = 0;              // was 0x2A25D8 (gp - 0x7218)
        // VSyncField (nowloading's): the field the GS CSR gave at the loading screen's vblank.
        uint32_t loadingField = 0;                 // was 0x2A25DC (gp - 0x7214)
        // mgWaitVSync: the fields MGEndFrame waits before the flip (MGInit, MGFlipWaitVSync).
        uint32_t mgWaitVSync = 0;                  // was 0x2A23B4 (gp - 0x743C)
        // DmaCH2: the GIF DMA channel (sceDmaGetChan(2), MGInit; MGEndFrame and the loading screen send on it).
        uint32_t dmaCh2 = 0;                       // was 0x2A23BC (gp - 0x7434)
        // mgClearBackFlag: MGBeginFrame clears the back buffer (MGInit, MGSetBGColor).
        uint32_t mgClearBackFlag = 0;              // was 0x2A23CC (gp - 0x7424)
        // vcount: the vblank count (VSyncCallBack adds one, the port's frame end sets the kernel's; MGGetVSyncCount,
        // MGEndFrame).
        uint32_t vcount = 0;                       // was 0x2A2400 (gp - 0x73F0)
        // h_count: the frame's line count (MGBeginFrame, MGEndFrame).
        uint32_t hCount = 0;                       // was 0x2A241C (gp - 0x73D4)
        // count$298: MGEndFrame's frame count (its first-call flag init$299 below).
        uint32_t frameCount = 0;                   // was 0x2A2420 (gp - 0x73D0)
        // init$299: MGEndFrame's frame count is set up (a byte).
        uint32_t frameCountInit = 0;               // was 0x2A2424 (gp - 0x73CC)
        // old_vcount$301: the vblank count at the last flip (MGEndFrame; 64-bit, sd / ld).
        uint64_t oldVCount = 0;                    // was 0x2A2428 (gp - 0x73C8)
        // init$302: old_vcount is set up (a byte).
        uint32_t oldVCountInit = 0;                // was 0x2A2430 (gp - 0x73C0)
        // capture$334: MGEndFrame's frame capture is on (its first-call flag init$335 below).
        uint32_t capture = 0;                      // was 0x2A2434 (gp - 0x73BC)
        // init$335: capture is set up (a byte).
        uint32_t captureInit = 0;                  // was 0x2A2438 (gp - 0x73B8)
        // capture_start$337: the capture's first frame (its first-call flag init$338 below).
        uint32_t captureStart = 0;                 // was 0x2A243C (gp - 0x73B4)
        // init$338: capture_start is set up (a byte).
        uint32_t captureStartInit = 0;             // was 0x2A2440 (gp - 0x73B0)
        // f$347: the captured frame's number (its first-call flag init$348 below).
        uint32_t captureFrame = 0;                 // was 0x2A2444 (gp - 0x73AC)
        // init$348: f is set up (a byte).
        uint32_t captureFrameInit = 0;             // was 0x2A2448 (gp - 0x73A8)
        // WorkBuffer: the frame's work-buffer allocator (base, + 8 the 16-byte units used, + 0xC the capacity;
        // SetPacketReadBuffer, BufferAllClear, MGBeginFrame; the collision and the camera's walls take theirs from it).
        Pointer<CDataAlloc2> workBuffer;                   // was 0x2A2388 (gp - 0x7468)
        // BtlWakuMake2: the menu's help window shown (a byte).
        uint8_t battleHelpOn = 0;                  // was 0x2A2D38 (gp - 0x6AB8)
        int32_t mainOldMap = 0;          // was 0x2A251C (gp - 0x72D4): the map main ran before (-1 none)
        Pointer<ScriptStackData> edWorldMapResult;   // was 0x2A2A24 (gp - 0x6DCC): where the world map's pick goes (guest)
        int32_t edFadePriority = 0;      // was 0x2A289C (gp - 0x6F54): the pending fade to an event's priority
        // Scene A's sounds (OpA_SoundProcess): ten function statics, each a word and its started byte, 0x2A3124 +
        // 8 * i and the byte after (gp - 0x66CC.., .sbss): the music, four rests, a played flag, two reset words (the
        // second 128.0f), the next scene read and the sound file loaded.
        uint32_t opASound[10] = {};
        int8_t opASoundStarted[10] = {};
        uint32_t opCSound[7] = {};        // was 0x2A3210.. (gp - 0x65E0, every 8 bytes): OpC_SoundProcess's statics
        uint8_t opCSoundStarted[7] = {};  // was 0x2A3214.. (a byte each): their started guards
        Float opCMotion[3] = {};       // was 0x2A31F8.. (gp - 0x65F8, every 8 bytes): OpC_MotionProcess's statics
        int8_t opCMotionStarted[3] = {}; // was 0x2A31FC.. (a byte each): their started guards
        uint32_t opCSoundFrame = 0;       // was 0x2A31F4 (gp - 0x65FC): scene C's sound cue frame (from kind 70)
        uint32_t opCEffectBuffer = 0;     // was 0x2A31D0 (gp - 0x6620): scene C's effect buffer (guest, 0x3200 bytes)
        uint32_t dunCharaShotData = 0;    // was 0x2A35DC (gp - 0x6214, .sbss): Osmond's / Ruby's effect file (guest)

        // The opening's scene D sounds (src/opening.cpp, OpD_SoundProcess): each sound's played flag and its static's
        // guard (a byte), 0x2A3280..0x2A32B4 (gp - 0x6570..- 0x653C, .sbss).
        uint32_t opDSoundSe = 0, opDSoundBgm = 0, opDSoundFade = 0, opDSoundBgm2 = 0, opDSoundFade2 = 0,
                 opDSoundStop = 0;
        uint8_t opDSoundSeStarted = 0, opDSoundBgmStarted = 0, opDSoundFadeStarted = 0, opDSoundBgm2Started = 0,
                opDSoundFade2Started = 0, opDSoundStopStarted = 0;
        int32_t opDStepRest = 0;        // was 0x2A32B0: the dancer's step sounds' rest (4 frames)
        int32_t opDMotionStep = 0;      // was 0x2A3278 (gp - 0x6578, .sbss): OpD_MotionProcess's last step seen
        int8_t opDMotionStarted = 0;   // was 0x2A327C (gp - 0x6574, .sbss, a byte): its guard
        int8_t opDStepRestStarted = 0; // was 0x2A32B4: its guard
        uint32_t opDFade[3] = {};       // was 0x2A32B8.. (gp - 0x6538, every 8 bytes): OpD_DrawProcess's sprite fades
        int8_t opDFadeStarted[3] = {}; // was 0x2A32BC.. (a byte each): their started guards
        int32_t opDAmbient = 0;         // was 0x2A3270 (gp - 0x6580, .sbss): the sky's ambient (OpD_InitProcess: 0)

        // The battle's pickups (src/btmini.cpp, BtGetGateKey_Init / _Loop, BtGetAttach_Init / _Loop).
        int32_t btGateKeyItem = 0; // was 0x2A2C50 (gp - 0x6BA0, .sbss): the gate key's item
        int32_t btGetStep = 0;     // was 0x2A2C54 (gp - 0x6B9C, .sbss): the pickup's step, 0..3
        // Atla found in a dungeon (BtAtraGetShort_Loop, src/btmini.cpp): its message and the window's fade (a float).
        uint32_t btAtraShortMes = 0; // was 0x2A2C34 (gp - 0x6BBC, .sbss)
        Float btAtraMesFade = 0.0f;  // was 0x2A352C (gp - 0x62C4, .sbss): 0.0f up to 128.0f by 4
        uint32_t btItem = 0;      // was 0x2A2C2C (gp - 0x6BC4, .sbss): a treasure's or attachment's item
        uint32_t btItemCount = 0; // was 0x2A2C30 (gp - 0x6BC0, .sbss): its count (an attachment's volume)
        uint32_t btAtraShortStep = 0;   // was 0x2A2C1C (gp - 0x6BD4, .sbss): Atla found's step (0..5)
        int32_t btAtraShortRow = 0;    // was 0x2A2C38 (gp - 0x6BB8, .sbss): the floor's box that held Atla
        uint32_t btAtraShortEffect = 0; // was 0x2A3530 (gp - 0x62C0, .sbss): the sparkle's file (guest)
        Float btTreasureScale = 0.0f; // was 0x2A3534 (gp - 0x62BC, .sbss): a small treasure box item's scale (float)

        // The analysis screen's background (src/editmenu.cpp, AnalyzeBackDraw; EditMenuSelect clears it).
        int16_t analyzeBackFrame = 0; // was 0x2A2E64 (gp - 0x698C, .sbss, a half): 0..269

        // The town's menu (src/editmenu.cpp, EditMenuInit, EditMenuDraw, EditMenuSelect).
        uint32_t editMenuBuffer = 0;    // was 0x2A2E34 (gp - 0x69BC, .sbss): the menu's buffer (guest)
        int16_t editMenuHelpSlide = 0;  // was 0x2A2E50 (gp - 0x69A0, .sbss, a half): the help window's slide, 0..128
        uint32_t editMenuMesLines = 0;  // was 0x2A2E58 (gp - 0x6998, .sbss): its message window's lines, 0x15
        uint32_t editMenuMesRemake = 0; // was 0x2A2E5C (gp - 0x6994, .sbss): make its message window (MakeMesWin's)
        int16_t editMenuAnalyzeStep = 0; // was 0x2A2E54 (gp - 0x699C, .sbss, a half): 0 entering analysis, 2 leaving
        // Atla's messages ("atrames.bin" in the read background's pack: a guest pointer), found by EditMenuStart and
        // BattleMenuTexEnter, given to Atla's window by MenuAtoraAfterFadeIn.
        uint32_t atoraMesFile = 0; // was 0x2A2ED0 (gp - 0x6920, .sbss)
        uint32_t editModeDayOn = 0;         // was 0x2A29AC (gp - 0x6E44, .sbss): MainEditMode's day counting on (1)
        int8_t editModeDayOnStarted = 0;   // was 0x2A29B0 (gp - 0x6E40, .sbss, a byte): its static's guard
        int32_t editModeWindow = 0;         // was 0x2A29B4 (gp - 0x6E3C, .sbss): the house whose windows it sets
        int8_t editModeWindowStarted = 0;  // was 0x2A29B8 (gp - 0x6E38, .sbss, a byte): its static's guard
        int32_t editModeTimed = 0;          // was 0x2A29BC (gp - 0x6E34, .sbss): the next timed part it checks
        int8_t editModeTimedStarted = 0;   // was 0x2A29C0 (gp - 0x6E30, .sbss, a byte): its static's guard
        int32_t editCursorZoom = 0;         // was 0x2A29C4 (gp - 0x6E2C, .sbss): MoveEditCursor's zoom (0..2)
        int8_t editCursorZoomStarted = 0;  // was 0x2A29C8 (gp - 0x6E28, .sbss, a byte): its static's guard
        int32_t editCursorStatic = 0;       // was 0x2A29CC (gp - 0x6E24, .sbss): its other static (only zeroed)
        int8_t editCursorStaticStarted = 0; // was 0x2A29D0 (gp - 0x6E20, .sbss, a byte): its static's guard
        int32_t mapJumpLoaded = 0;   // was 0x2A2BCC (gp - 0x6C24, .sbss): BtMapJumpLoad's map is loaded (1)
        int32_t mapJumpMessages = 0; // was 0x2A2BD0 (gp - 0x6C20, .sbss): the floor band whose messages are loaded
        int32_t titleFlash = 0;        // was 0x2A340C (gp - 0x63E4, .sbss): scene A's lightning frames left
        int8_t titleFlashStarted = 0; // was 0x2A3410: its first-call byte
        int32_t titleBright = 0;       // was 0x2A3414 (gp - 0x63DC): the lightning's brightness, 254 down by 2s
        int8_t titleBrightStarted = 0; // was 0x2A3418: its first-call byte
        uint32_t titleThunderOnce = 0; // was 0x2A33C4 (gp - 0x642C): the thunder when the character passes 20
        uint32_t btBoxStep = 0;     // was 0x2A2C18 (gp - 0x6BD8, .sbss): a treasure box's step (10: an empty one)
        uint32_t btBigItem = 0;     // was 0x2A2C20 (gp - 0x6BD0): a big treasure box's item
        uint32_t btBigKind = 0;     // was 0x2A2C24 (gp - 0x6BCC): its kind (CheckWeaponUser 1, 5, 3: 1, 2, 3; else 0)
        uint32_t btPickupModel = 0; // was 0x2A353C (gp - 0x62B4): a pickup's model file in the allocator (guest)
        uint32_t btPickupImage = 0; // was 0x2A3540 (gp - 0x62B0): its image file (guest)
        uint32_t btPickupPack = 0;  // was 0x2A3544 (gp - 0x62AC): the box's or the player's pack file (guest)
        Pointer<CFrameVu1> opDFlareModel; // was 0x2A3274 (gp - 0x657C, .sbss): scene D's lens flare's model (guest)
        uint32_t opBModel = 0;      // was 0x2A3194 (gp - 0x665C, .sbss): scene B's map object model (guest)
        uint32_t itemMenuBuffer = 0; // was 0x2A2CF8 (gp - 0x6AF8, .sbss): the item mode's model buffer (guest)
        // The amount the last item used from the menu gave (src/itemmenu.cpp, ItemUseFunc).
        int32_t menuItemUseVolume = 0; // was 0x2A2DC8 (gp - 0x6A28, .sbss)
        uint32_t battleMenuCommand = 0; // was 0x2A2D48 (gp - 0x6AA8, .sbss): the battle menu's command (its screen)
        uint32_t battleMenuCursor = 0;  // was 0x2A2D4C (gp - 0x6AA4, .sbss): the battle menu's cursor (its icon)
        // The status screen's character pictures' buffer, past its file (src/mainmenu.cpp, BattleMenuCharaKey).
        uint32_t battleMenuCharaBuffer = 0; // was 0x2A2D7C (gp - 0x6A74, .sbss)
        // Its name textures (BattleMenuCharaKey finds them, DrawSelCharaStatus draws with them).
        uint32_t battleMenuAlphabetTexture = 0; // was 0x2A2D20 (gp - 0x6AD0, .sbss): "alphabet"
        uint32_t battleMenuHiraTexture = 0;     // was 0x2A2D24 (gp - 0x6ACC, .sbss): "hira"
        uint32_t battleMenuKataTexture = 0;     // was 0x2A2D28 (gp - 0x6AC8, .sbss): "kata"
        // The menus' copy of the save data's address (src/mainmenu.cpp BattleMenuInit, src/mapmove.cpp).
        Pointer<CSaveData> menuSaveData; // was 0x2A2CC0 (gp - 0x6B30, .sbss)
        Float btBigScale = 0.0f;  // was 0x2A354C (gp - 0x62A4, .sbss): a big treasure box item's scale
        Float btBigTarget = 0.0f; // was 0x2A2C28 (gp - 0x6BC8, .sbss): its full size, 1 or 2
        Float eventItemScroll = 0.0f;  // was 0x2A2F2C (gp - 0x68C4, .sbss): the item list's scroll bar
        Float eventItemX = 0.0f;       // was 0x2A2F20 (gp - 0x68D0, .sbss): the event item list's x
        Float eventItemY = 0.0f;       // was 0x2A2F24 (gp - 0x68CC): its y
        uint32_t eventItemRows = 0;    // was 0x2A2F28 (gp - 0x68C8): its rows' scrolled y, easing to the chosen row's
        Float eventItemCursorX = 0.0f; // was 0x2A2F48 (gp - 0x68A8): its cursor's x, easing
        Float eventItemCursorY = 0.0f; // was 0x2A2F4C (gp - 0x68A4): its cursor's y, easing
        uint32_t eventItemBoard = 0;     // was 0x2A2F30 (gp - 0x68C0): the event list's board texture ("eventmnu")
        uint32_t eventItemFishBoard = 0; // was 0x2A2F34 (gp - 0x68BC): the fishing list's ("fishmnu")
        Pointer<ItemPack> eventItemPack;      // was 0x2A2F38 (gp - 0x68B8): the bag (ITEM_PACK *) it lists
        uint32_t eventItemBlock = 0;     // was 0x2A2F3C (gp - 0x68B4): its texture block
        uint32_t eventItemLoaded = 0;    // was 0x2A2F40 (gp - 0x68B0): its textures and messages loaded
        Pointer<ShopGood> itemShopHeld; // was 0x2A2C94 (gp - 0x6B5C, .sbss): the item shop's held goods (guest)
        uint32_t shopTexture = 0;  // was 0x2A2C78 (gp - 0x6B78, .sbss): "shop"'s texture (a guest pointer)
        uint32_t atoraVilTag = 0;  // was 0x2A2EBC (gp - 0x6934, .sbss): "viltag"'s texture (a guest pointer)
        Pointer<CTexture> atoraVilName; // was 0x2A2EC0 (gp - 0x6930, .sbss): "vilname"'s texture (a guest pointer)
        Pointer<CTexture> itemIconTexture; // was 0x2A2E98 (gp - 0x6958, .sbss): "itemicon"'s texture (a guest pointer)
        Pointer<CTexture> weaponIconTexture; // was 0x2A2EA0 (gp - 0x6950, .sbss): "wepicon"'s texture (a guest pointer)
        uint32_t mainMenuTexBlock3 = 0;    // was 0x2A2D00 (gp - 0x6AF0, .sbss): the main menu's 4th texture block
        uint32_t mainMenuLevelUpShown = 0; // was 0x2A2D78 (gp - 0x6A78, .sbss): a weapon's level-up shown
        int32_t editMenuMode = 0; // was 0x2A2E44 (gp - 0x69AC, .sbss): the town menu's mode (EditMenuLoop's 22)
        uint32_t editMenuSub = 0;       // was 0x2A2E4C (gp - 0x69A4, .sbss): the menu's sub-step (a count of frames)
        int16_t editMenuShown = 0;      // was 0x2A2E68 (gp - 0x6988, .sbss, a half): the icons moving, 1 away, 2 back
        Float editMenuShownTime = 0.0f; // was 0x2A2E6C (gp - 0x6984, .sbss): their move's time (a float)
        int16_t editMenuReturned = 0;   // was 0x2A2E80 (gp - 0x6970, .sbss, a half): 1 back from a screen
        uint32_t itemViewFrame = 0; // was 0x2A2F84 (gp - 0x686C, .sbss): the item polygon view's model frame (guest)
        uint32_t itemViewLoaded = 0; // was 0x2A2F88 (gp - 0x6868, .sbss): its model loaded (key 0x20 ends the view)
        uint32_t itemViewOn = 0;     // was 0x2A2F8C (gp - 0x6864, .sbss): entered (0 while reading; 1 a failed read)
        uint32_t editMenuAnalyzeBar = 0;  // was 0x2A2E28 (gp - 0x69C8, .sbss): "anabar"'s texture (a guest pointer)
        int16_t editMenuAnalyzeSpeed = 0; // was 0x2A2E60 (gp - 0x6990, .sbss, a half): the bars' speed-up (2: a key)
        uint32_t editMenuAnalyzePanel = 0; // was 0x2A2E24 (gp - 0x69CC, .sbss): "analyzeB"'s texture (a guest pointer)
        uint32_t editMenuGroup = 0;       // was 0x2A2E30 (gp - 0x69C0, .sbss): the menu's texture group, its rect's
                                          // word 0 (EditMenuInit's)
        uint32_t editMenuRect[3] = {};    // was 0x2A2E38..0x2A2E40 (gp - 0x69B8..- 0x69B0, .sbss): its words 1..3
        uint32_t editMenuHelpShown = 0;   // was 0x2A2E2C (gp - 0x69C4, .sbss): the help shown (textures loaded)
        int16_t editMenuFrameAlpha = 0;   // was 0x2A2E48 (gp - 0x69A8, .sbss, a half): the frame image's alpha
        NameSelect nameSelect; // was 0x1DABC40 (.bss, NameSelect): the name entry's state
        SysCur sysCur; // was 0x1D90460 (.bss, SysCur): the menus' cursor
        FishRecordMenu fishRecord; // was 0x1D903C0 (.bss, FishRecordMenu): the fish record board's state
        SaveMenu saveMenu; // was 0x1DA8AD0 (.bss, SaveMenu): the save screen's state
        DebugStatus debugStatus; // was 0x1D56460 (.bss, DebugStatus): the dungeon's debug information
        StatusColor statusColor; // was 0x1D564B8 (.bss, StatusColor): the status window's colour
        OpenBook openBook; // was 0x1DABC70 (.bss, OpenBook): the opening book's state
        MenuMove menuMove; // was 0x1D9EDB0 (.bss, MenuMove): the move screen's work
        EdCur edCur; // was 0x1D9EF50 (.bss, EdCur): the town menu's cursor
        EditMenuStatus editMenuStatus; // was 0x1D19BD0 (.bss, EditMenuStatus): the town's edit status
        EdExchangeInfo edExchangeInfo; // was 0x1D19BB0 (.bss, EdExchangeInfo): the town's player and event points
        MenuChara menuCharaRing; // was 0x1D90470 (.bss, MenuChara): the battle menu's character ring
        EastKing eastKing; // was 0x1DAA840 (.bss, EastKing): the town event's record
        EastKingMsg eastKingMsg; // was 0x1DAA860 (.bss, EastKingMsg): the town event's message
        FishMenu fishMenu; // was 0x1D90390 (.bss, FishMenu): the fish exchange menu's state
    };
    World &world();

    // Each field's old guest home.
    struct Home
    {
        uint32_t guest;
        uint32_t size;
        size_t field; // offsetof(World, ...)
    };
    extern const Home kHomes[];
    extern const size_t kHomeCount;

    void toGuest(uint8_t *ram);   // the world into its guest home
    void fromGuest(uint8_t *ram); // the world from its guest home

    // The save-state section "dc-world" (optional: a state written before it existed takes the world from guest RAM,
    // then zeroes the guest words). It holds the number of fields, then each field (its guest size): a state written
    // with fewer takes the later ones from guest RAM the same way.
    void serializeWorld(bozo::state::Archive &a, uint8_t *ram);
    void adoptWorld(uint8_t *ram);
    // Where the world lives for the mode (install.cpp): after a state put it natively (DC_DECOMP=off: back to its guest
    // home), and before one is written or the run ends (from the guest home when it is there).
    // `restartable`: the state was saved between routines, where the native ones can go on (else the originals finish
    // the frame first: install.cpp, g_catchingUp).
    void worldArrived(uint8_t *ram, bool restartable);
    bool worldRestartable(); // so are the states saved now
    void worldLeaving(uint8_t *ram);

    // Where the game word at address lives now: its native field once it moved (the world out of its guest home),
    // else guest RAM. For the port's own code that reads or writes the game's state by address (dc_warp).
    uint8_t *home(uint8_t *ram, uint32_t address);
}
