// Typed views (decomp/README.md, "Typed views"): records of the game's .bss that other code also reaches through a
// pointer (passed to a routine, kept in another record), so their bytes cannot move into the native world. They stay
// where they live, in their native block (core/record.cpp; else guest RAM), and each view names them: a struct laid
// out as the original (its gaps kept as padding, every offset asserted), reached through Ptr at every access, so a
// pointer access elsewhere and the view meet the same bytes. Each field has the type the routines' byte/half/word
// accessors gave it (unsigned, its width). Generated and kept by tools/recview.py from a spec per record.
#pragma once

#include "dc/decomp/guest.h"

#include <cstddef>
#include <cstdint>

namespace dc::decomp
{
    // <views>
    // <view MgRenderInfo>
    // The renderer's state (mgRenderInfo, 0x1C75520..0x1C75870 in .bss; the MG* routines): a typed view.
    struct MgRenderInfo
    {
        uint32_t projection; // + 0x00: the projection scale: MGSetRenderInfo's first argument, returned by MGGetProjection (float bits)
        uint8_t gap004[0x94];
        uint32_t viewMat02; // + 0x98: row 0, column 2 of the view matrix copy at +0x90 (float bits)
        uint8_t gap09C[0xC];
        uint32_t viewMat12; // + 0xA8: row 1, column 2 of the view matrix copy at +0x90 (float bits)
        uint8_t gap0AC[0xC];
        uint32_t viewMat22; // + 0xB8: row 2, column 2 of the view matrix copy at +0x90 (float bits)
        uint8_t gap0BC[0xE4];
        uint32_t projScaleX; // + 0x1A0: the screen x scale (the projection; float bits)
        uint32_t projScaleY; // + 0x1A4: the screen y scale (the projection; float bits)
        uint32_t depthScale; // + 0x1A8: the depth scale: depth = depthScale / w + depthOffset (float bits)
        uint8_t gap1AC[0x4];
        uint32_t screenCenterX; // + 0x1B0: the screen centre x, 2048.0 (float bits)
        uint32_t screenCenterY; // + 0x1B4: the screen centre y, 2048.0 (float bits)
        uint32_t depthOffset; // + 0x1B8: the depth offset: depth = depthScale / w + depthOffset (float bits)
        uint8_t gap1BC[0x4];
        uint32_t nearVecX; // + 0x1C0: x of the vector at +0x1C0 (0; float bits)
        uint32_t nearVecY; // + 0x1C4: y of the vector at +0x1C0 (0; float bits)
        uint32_t nearDist; // + 0x1C8: the near clip distance (float bits)
        uint8_t gap1CC[0x4];
        uint32_t farVecX; // + 0x1D0: x of the vector at +0x1D0 (set by MGSetRenderInfo; float bits)
        uint32_t farVecY; // + 0x1D4: y of the vector at +0x1D0 (set by MGSetRenderInfo; float bits)
        uint32_t farDist; // + 0x1D8: the far clip distance (float bits)
        uint8_t gap1DC[0x4];
        uint32_t eyeX; // + 0x1E0: x of the camera position: the view matrix's row 3, or the position passed in (float bits)
        uint32_t eyeY; // + 0x1E4: y of the camera position: the view matrix's row 3, or the position passed in (float bits)
        uint32_t eyeZ; // + 0x1E8: z of the camera position: the view matrix's row 3, or the position passed in (float bits)
        uint32_t eyeW; // + 0x1EC: w of the camera position, 0
        uint8_t gap1F0[0x10];
        uint32_t cameraPitch; // + 0x200: the camera's pitch, from the view matrix's third column (float bits)
        uint32_t cameraYaw; // + 0x204: the camera's yaw, from the view matrix's third column (float bits)
        uint8_t gap208[0x8];
        uint32_t farVec2X; // + 0x210: x of the vector at +0x210 (as farVecX; float bits)
        uint32_t farVec2Y; // + 0x214: y of the vector at +0x210 (as farVecY; float bits)
        uint32_t farVec2Z; // + 0x218: z of the vector at +0x210, 0
        uint32_t farVec2W; // + 0x21C: w of the vector at +0x210: the far clip distance (float bits)
        uint32_t nearVec2X; // + 0x220: x of the vector at +0x220, 0
        uint32_t nearVec2Y; // + 0x224: y of the vector at +0x220, 0
        uint32_t nearVec2Z; // + 0x228: z of the vector at +0x220, 0
        uint32_t nearVec2W; // + 0x22C: w of the vector at +0x220: the near clip distance (float bits)
        uint8_t gap230[0x40];
        uint32_t screen00; // + 0x270: row 0, column 0 of the screen matrix at +0x270 (float bits)
        uint8_t gap274[0x10];
        uint32_t screen11; // + 0x284: row 1, column 1 of the screen matrix at +0x270 (float bits)
        uint8_t gap288[0x10];
        uint32_t screen22; // + 0x298: row 2, column 2 of the screen matrix at +0x270 (float bits)
        uint8_t gap29C[0x4];
        uint32_t screen30; // + 0x2A0: row 3, x of the screen matrix at +0x270: 2048.0 (float bits)
        uint32_t screen31; // + 0x2A4: row 3, y of the screen matrix at +0x270: 2048.0 (float bits)
        uint32_t screen32; // + 0x2A8: row 3, z of the screen matrix at +0x270 (float bits)
        uint32_t screen33; // + 0x2AC: row 3, w of the screen matrix at +0x270: 1.0 (float bits)
        uint8_t gap2B0[0x60];
        uint32_t word310; // + 0x310: only cleared at start-up (statics); no other use found
        uint32_t word314; // + 0x314: only cleared at start-up (statics); no other use found
        uint32_t scissorForce; // + 0x318: MGScisioringForce's argument (set by it, cleared at start-up)
        uint32_t word31C; // + 0x31C: only cleared at start-up (statics); no other use found
        uint32_t drawMode; // + 0x320: the draw mode around MGDraw: 1 = MGDrawShadowFast/Fast2, 2 = MGDrawShadow, 8 = MGDrawShade, else 0
        uint32_t word324; // + 0x324: only cleared at start-up (statics); no other use found
        uint32_t fogOffset; // + 0x328: the fog's constant term: fog = fogOffset + fogScale / w (float bits)
        uint32_t fogScale; // + 0x32C: the fog's 1 / w coefficient: fog = fogOffset + fogScale / w (float bits)
        uint32_t fogMin; // + 0x330: the fog value's lower clamp, 0 at start-up (MGSetFogParm's 6th argument; float bits)
        uint32_t fogMax; // + 0x334: the fog value's upper clamp, 255.0 at start-up (MGSetFogParm's 7th argument; float bits)
        uint8_t fogR; // + 0x338: MGSetFogParm's first unsigned char argument (the fog colour's red), 0xFF at start-up
        uint8_t fogG; // + 0x339: MGSetFogParm's second unsigned char argument (the fog colour's green), 0xFF at start-up
        uint8_t fogB; // + 0x33A: MGSetFogParm's third unsigned char argument (the fog colour's blue), 0xFF at start-up
        uint8_t gap33B[0x5];
        uint32_t skyFlag; // + 0x340: 1 while the sky is drawn (EdDrawSky; the opening's OpD_DrawProcess in its mode 8), else 0
        uint8_t gap344[0xC];
    };
    static_assert(sizeof(MgRenderInfo) == 0x350);
    static_assert(offsetof(MgRenderInfo, projection) == 0x0);
    static_assert(offsetof(MgRenderInfo, viewMat02) == 0x98);
    static_assert(offsetof(MgRenderInfo, viewMat12) == 0xA8);
    static_assert(offsetof(MgRenderInfo, viewMat22) == 0xB8);
    static_assert(offsetof(MgRenderInfo, projScaleX) == 0x1A0);
    static_assert(offsetof(MgRenderInfo, projScaleY) == 0x1A4);
    static_assert(offsetof(MgRenderInfo, depthScale) == 0x1A8);
    static_assert(offsetof(MgRenderInfo, screenCenterX) == 0x1B0);
    static_assert(offsetof(MgRenderInfo, screenCenterY) == 0x1B4);
    static_assert(offsetof(MgRenderInfo, depthOffset) == 0x1B8);
    static_assert(offsetof(MgRenderInfo, nearVecX) == 0x1C0);
    static_assert(offsetof(MgRenderInfo, nearVecY) == 0x1C4);
    static_assert(offsetof(MgRenderInfo, nearDist) == 0x1C8);
    static_assert(offsetof(MgRenderInfo, farVecX) == 0x1D0);
    static_assert(offsetof(MgRenderInfo, farVecY) == 0x1D4);
    static_assert(offsetof(MgRenderInfo, farDist) == 0x1D8);
    static_assert(offsetof(MgRenderInfo, eyeX) == 0x1E0);
    static_assert(offsetof(MgRenderInfo, eyeY) == 0x1E4);
    static_assert(offsetof(MgRenderInfo, eyeZ) == 0x1E8);
    static_assert(offsetof(MgRenderInfo, eyeW) == 0x1EC);
    static_assert(offsetof(MgRenderInfo, cameraPitch) == 0x200);
    static_assert(offsetof(MgRenderInfo, cameraYaw) == 0x204);
    static_assert(offsetof(MgRenderInfo, farVec2X) == 0x210);
    static_assert(offsetof(MgRenderInfo, farVec2Y) == 0x214);
    static_assert(offsetof(MgRenderInfo, farVec2Z) == 0x218);
    static_assert(offsetof(MgRenderInfo, farVec2W) == 0x21C);
    static_assert(offsetof(MgRenderInfo, nearVec2X) == 0x220);
    static_assert(offsetof(MgRenderInfo, nearVec2Y) == 0x224);
    static_assert(offsetof(MgRenderInfo, nearVec2Z) == 0x228);
    static_assert(offsetof(MgRenderInfo, nearVec2W) == 0x22C);
    static_assert(offsetof(MgRenderInfo, screen00) == 0x270);
    static_assert(offsetof(MgRenderInfo, screen11) == 0x284);
    static_assert(offsetof(MgRenderInfo, screen22) == 0x298);
    static_assert(offsetof(MgRenderInfo, screen30) == 0x2A0);
    static_assert(offsetof(MgRenderInfo, screen31) == 0x2A4);
    static_assert(offsetof(MgRenderInfo, screen32) == 0x2A8);
    static_assert(offsetof(MgRenderInfo, screen33) == 0x2AC);
    static_assert(offsetof(MgRenderInfo, word310) == 0x310);
    static_assert(offsetof(MgRenderInfo, word314) == 0x314);
    static_assert(offsetof(MgRenderInfo, scissorForce) == 0x318);
    static_assert(offsetof(MgRenderInfo, word31C) == 0x31C);
    static_assert(offsetof(MgRenderInfo, drawMode) == 0x320);
    static_assert(offsetof(MgRenderInfo, word324) == 0x324);
    static_assert(offsetof(MgRenderInfo, fogOffset) == 0x328);
    static_assert(offsetof(MgRenderInfo, fogScale) == 0x32C);
    static_assert(offsetof(MgRenderInfo, fogMin) == 0x330);
    static_assert(offsetof(MgRenderInfo, fogMax) == 0x334);
    static_assert(offsetof(MgRenderInfo, fogR) == 0x338);
    static_assert(offsetof(MgRenderInfo, fogG) == 0x339);
    static_assert(offsetof(MgRenderInfo, fogB) == 0x33A);
    static_assert(offsetof(MgRenderInfo, skyFlag) == 0x340);
    constexpr uint32_t kMgRenderInfo = 0x1C75520;
    inline MgRenderInfo &mgRenderInfo(uint8_t *ram) { return *Ptr<MgRenderInfo>{ram, kMgRenderInfo}; }
    // </view MgRenderInfo>

    // <view ShopMenu>
    // The item shop's menu state (ShopMenu, 0x1D900D0..0x1D90278 in .bss; src/itemshop.cpp, src/shopdraw.cpp): a typed view.
    struct ShopMenu
    {
        uint16_t shopId; // + 0x00: the shop's number (ShopMenuInit's second argument; picks its goods and its keeper)
        uint16_t focus; // + 0x02: the active area: item shop 0 goods grid, 1 the bag's list, 2 below the grid; the charge shop starts at 1
        uint16_t initArg; // + 0x04: ShopMenuInit's third argument (also given to BtlMenuBufferSet); stored, not read back
        uint16_t keyHandled; // + 0x06: 1 once a key press was handled this frame (cleared each frame by CommonShopLoop)
        uint8_t gap008[0x4];
        uint32_t bagTab; // + 0x0C: the bag's tab shown: 0 items, 1 weapons, 2 attachments
        uint32_t sideColumn; // + 0x10: a column index (0..2, drawn 40 pixels apart); CheckSideKey2 sets it to 1
        uint32_t cursor; // + 0x14: the cursor's index in the active list (5 per row; the goods list has 30)
        uint32_t bagScrollY; // + 0x18: the bag list's scroll in pixels (float), eased a quarter of the way per frame toward its first row x 40
        uint8_t gap01C[0x4];
        uint32_t bagFirstRow; // + 0x20: the bag list's first visible row
        uint8_t gap024[0x140];
        uint32_t heldGoods; // + 0x164: the held goods (-1 when none)
        uint8_t gap168[0x4];
        uint32_t goodsScrollY; // + 0x16C: the goods list's scroll in pixels (float), eased a quarter of the way per frame toward its first row x 40
        uint32_t scrollBarPos; // + 0x170: the scroll bar's position (float, passed to its draw)
        uint16_t half174; // + 0x174: used by InitChargeShop, ShopMenuInit
        uint8_t goodsFirstRow; // + 0x176: the goods list's first visible row
        uint8_t gap177[0x1];
        uint32_t cursorX; // + 0x178: the cursor frame's x on screen (float)
        uint32_t cursorY; // + 0x17C: the cursor frame's y on screen (float)
        uint16_t phase; // + 0x180: the shop's phase: 1 opening, 0 running, 2 closing (also set by SetItemShopTalkMode)
        uint8_t gap182[0x2];
        uint32_t phaseFrames; // + 0x184: frames since the phase began (counts once the textures are loaded; 0 while running)
        uint16_t texturesLoaded; // + 0x188: 1 once the shop's textures are loaded
        uint16_t townBlock; // + 0x18A: the shop's texture block id (from the shop's town data)
        uint8_t gap18C[0x2];
        uint16_t fadeLevel; // + 0x18E: the shop's fade level (0..128, +8 a frame opening, -8 closing)
        uint16_t language; // + 0x190: the menu's language flag (GetMenuLangFlag)
        uint8_t gap192[0x2];
        uint16_t keeperState; // + 0x194: the keeper's model: 1 not requested, 0 loading, 2 built
        uint16_t keeperBlock; // + 0x196: the keeper's texture block id (from the shop's town data)
        uint8_t gap198[0x2];
        uint16_t talkPhase; // + 0x19A: the keeper's talk phase (SetItemShopTalkMode's second argument): 0 waiting, 1 a message shown
        uint16_t keeperMotion; // + 0x19C: the keeper's motion number (0 idle, 3 talking), copied to its model
        uint16_t messageNo; // + 0x19E: the keeper's current message number (-1 when reset)
        uint32_t keeperFrames; // + 0x1A0: frames since the keeper's model was built (its first draw waits 4)
        uint32_t idleFrames; // + 0x1A4: frames with no pad input; at 320 the keeper starts talking
    };
    static_assert(sizeof(ShopMenu) == 0x1A8);
    static_assert(offsetof(ShopMenu, shopId) == 0x0);
    static_assert(offsetof(ShopMenu, focus) == 0x2);
    static_assert(offsetof(ShopMenu, initArg) == 0x4);
    static_assert(offsetof(ShopMenu, keyHandled) == 0x6);
    static_assert(offsetof(ShopMenu, bagTab) == 0xC);
    static_assert(offsetof(ShopMenu, sideColumn) == 0x10);
    static_assert(offsetof(ShopMenu, cursor) == 0x14);
    static_assert(offsetof(ShopMenu, bagScrollY) == 0x18);
    static_assert(offsetof(ShopMenu, bagFirstRow) == 0x20);
    static_assert(offsetof(ShopMenu, heldGoods) == 0x164);
    static_assert(offsetof(ShopMenu, goodsScrollY) == 0x16C);
    static_assert(offsetof(ShopMenu, scrollBarPos) == 0x170);
    static_assert(offsetof(ShopMenu, half174) == 0x174);
    static_assert(offsetof(ShopMenu, goodsFirstRow) == 0x176);
    static_assert(offsetof(ShopMenu, cursorX) == 0x178);
    static_assert(offsetof(ShopMenu, cursorY) == 0x17C);
    static_assert(offsetof(ShopMenu, phase) == 0x180);
    static_assert(offsetof(ShopMenu, phaseFrames) == 0x184);
    static_assert(offsetof(ShopMenu, texturesLoaded) == 0x188);
    static_assert(offsetof(ShopMenu, townBlock) == 0x18A);
    static_assert(offsetof(ShopMenu, fadeLevel) == 0x18E);
    static_assert(offsetof(ShopMenu, language) == 0x190);
    static_assert(offsetof(ShopMenu, keeperState) == 0x194);
    static_assert(offsetof(ShopMenu, keeperBlock) == 0x196);
    static_assert(offsetof(ShopMenu, talkPhase) == 0x19A);
    static_assert(offsetof(ShopMenu, keeperMotion) == 0x19C);
    static_assert(offsetof(ShopMenu, messageNo) == 0x19E);
    static_assert(offsetof(ShopMenu, keeperFrames) == 0x1A0);
    static_assert(offsetof(ShopMenu, idleFrames) == 0x1A4);
    constexpr uint32_t kShopMenu = 0x1D900D0;
    inline ShopMenu &shopMenu(uint8_t *ram) { return *Ptr<ShopMenu>{ram, kShopMenu}; }
    // </view ShopMenu>

    // <view ChangeMenu>
    // The dungeon's quick character change menu (ChangeMenu, 0x1DA8D30..0x1DA8D90 in .bss; src/charachange.cpp): a typed view.
    struct ChangeMenu
    {
        uint8_t cursor; // + 0x00: the cursor's character (0..count-1, wraps; also stored into the dungeon status)
        uint8_t cursorRow; // + 0x01: the cursor's row in the window (24 pixels per row)
        uint8_t charCount; // + 0x02: the number of characters to choose from (the ring's size)
        uint8_t step; // + 0x03: the menu's step (0..6): 1 after the cursor moved, 2 opening, 3 cancelled, 5 character chosen, 6 loading
        uint32_t stepTimer; // + 0x04: frames since the step began (float; the closing step ends at 21.0)
        uint8_t gap008[0x3C];
        uint32_t turnDir; // + 0x44: the ring's turn direction (float: +1 or -1, 0 at rest)
        uint16_t half48; // + 0x48: used by StartQuickChange
        uint8_t gap04A[0x2];
        uint32_t stepFrames; // + 0x4C: a frame counter the steps count up (loading waits 17 frames; +7 a frame while closing)
        uint8_t gap050[0x2];
        uint8_t variant; // + 0x52: the menu's variant from the dungeon status: 0 normal, 1 or 2 pick other messages and keys
        uint8_t gap053[0x1];
        uint32_t markX; // + 0x54: the cursor mark's x (float; left of the message window)
        uint32_t markY; // + 0x58: the cursor mark's y (float; 24 pixels per row)
        uint16_t itemFlag; // + 0x5C: StartQuickChange's argument: 1 when opened by an item (item 0xAE is lost when a character is chosen)
        uint8_t gap05E[0x2];
    };
    static_assert(sizeof(ChangeMenu) == 0x60);
    static_assert(offsetof(ChangeMenu, cursor) == 0x0);
    static_assert(offsetof(ChangeMenu, cursorRow) == 0x1);
    static_assert(offsetof(ChangeMenu, charCount) == 0x2);
    static_assert(offsetof(ChangeMenu, step) == 0x3);
    static_assert(offsetof(ChangeMenu, stepTimer) == 0x4);
    static_assert(offsetof(ChangeMenu, turnDir) == 0x44);
    static_assert(offsetof(ChangeMenu, half48) == 0x48);
    static_assert(offsetof(ChangeMenu, stepFrames) == 0x4C);
    static_assert(offsetof(ChangeMenu, variant) == 0x52);
    static_assert(offsetof(ChangeMenu, markX) == 0x54);
    static_assert(offsetof(ChangeMenu, markY) == 0x58);
    static_assert(offsetof(ChangeMenu, itemFlag) == 0x5C);
    constexpr uint32_t kChangeMenu = 0x1DA8D30;
    inline ChangeMenu &changeMenu(uint8_t *ram) { return *Ptr<ChangeMenu>{ram, kChangeMenu}; }
    // </view ChangeMenu>

    // <view WepMenu>
    // The weapon menu's state (WepMenu, 0x1D9EA70..0x1D9EBEC in .bss; src/weaponmenu.cpp, mainmenu.cpp, wepdamage.cpp), with the personal board embedded at 0x1D9EA84: a typed view.
    struct WepMenu
    {
        uint16_t openMode; // + 0x00: how the menu was opened (InitWeaponSelect's first argument: 0, 1 or 2)
        uint16_t screen; // + 0x02: the menu's screen (0..7 the weapon screens, 8..11 the attach screens)
        uint8_t weaponSlot; // + 0x04: the cursor's weapon slot (0..9)
        uint8_t character; // + 0x05: the character whose weapons are shown (0..5)
        uint8_t attachPicked; // + 0x06: 1 once an attachment has been picked (the attach keys then go to screen 9, else 8)
        uint8_t elemChoice; // + 0x07: the element tag's cursor (0..4)
        uint8_t stepMessage; // + 0x08: which message step 11 shows (indexes the draw's message table; -1 none)
        uint8_t yesNoChoice; // + 0x09: the yes/no dialog's choice (0 or 1)
        uint8_t gap00A[0x2];
        uint16_t step; // + 0x0C: the menu's step (0..14; WeaponMenuSelect switches on it)
        uint8_t gap00E[0x2];
        uint32_t stepFrames; // + 0x10: frames since the step began
        uint8_t gap014[0x4];
        uint32_t boardKind; // + 0x18: the personal board's kind (board + 4; 2 from InitWeaponSelect, passed to DrawPersonalBoard)
        uint32_t boardPage; // + 0x1C: the personal board's page (1 or 2; 1 from InitPersonalBoardMode)
        uint32_t boardCursor; // + 0x20: the personal board's cursor (index into its list, 5 to a row)
        uint32_t boardListY; // + 0x24: the personal board's list Y (a float: 127 - 40 x the scroll row)
        uint32_t boardThumbY; // + 0x28: the personal board's scroll thumb Y (a float, from the scroll row)
        uint32_t boardScroll; // + 0x2C: the personal board's first visible row (the cursor / 5, kept within the list)
        uint8_t gap030[0x122];
        uint16_t attachMsgItem; // + 0x152: the attachment's item number for its message (in the record at 0x1D9EBC0 that GetAttachVolumeForMsg fills)
        uint8_t gap154[0x24];
        uint8_t column; // + 0x178: the attach screens' column (0..2)
        uint8_t row; // + 0x179: the attach screens' row, within the column's rows
        uint8_t gap17A[0x2];
    };
    static_assert(sizeof(WepMenu) == 0x17C);
    static_assert(offsetof(WepMenu, openMode) == 0x0);
    static_assert(offsetof(WepMenu, screen) == 0x2);
    static_assert(offsetof(WepMenu, weaponSlot) == 0x4);
    static_assert(offsetof(WepMenu, character) == 0x5);
    static_assert(offsetof(WepMenu, attachPicked) == 0x6);
    static_assert(offsetof(WepMenu, elemChoice) == 0x7);
    static_assert(offsetof(WepMenu, stepMessage) == 0x8);
    static_assert(offsetof(WepMenu, yesNoChoice) == 0x9);
    static_assert(offsetof(WepMenu, step) == 0xC);
    static_assert(offsetof(WepMenu, stepFrames) == 0x10);
    static_assert(offsetof(WepMenu, boardKind) == 0x18);
    static_assert(offsetof(WepMenu, boardPage) == 0x1C);
    static_assert(offsetof(WepMenu, boardCursor) == 0x20);
    static_assert(offsetof(WepMenu, boardListY) == 0x24);
    static_assert(offsetof(WepMenu, boardThumbY) == 0x28);
    static_assert(offsetof(WepMenu, boardScroll) == 0x2C);
    static_assert(offsetof(WepMenu, attachMsgItem) == 0x152);
    static_assert(offsetof(WepMenu, column) == 0x178);
    static_assert(offsetof(WepMenu, row) == 0x179);
    constexpr uint32_t kWepMenu = 0x1D9EA70;
    inline WepMenu &wepMenu(uint8_t *ram) { return *Ptr<WepMenu>{ram, kWepMenu}; }
    // </view WepMenu>

    // <view ItemMenuMode>
    // The item menu's state (ItemMenuMode, 0x1D9EBF0..0x1D9ED78 in .bss; src/itemmenu.cpp, saveusers.cpp, trushitem.cpp, weaponmenu.cpp), with the personal board embedded at 0x1D9EC10: a typed view.
    struct ItemMenuMode
    {
        uint16_t mode; // + 0x00: the item menu's mode (0..5; 4 by default; ItemMenuModeKey switches on it)
        uint16_t chara; // + 0x02: the character whose items are shown
        uint8_t gap004[0x2];
        uint16_t dialogMessage; // + 0x06: the yes/no dialog's message (2 or 4)
        uint16_t dialogChoice; // + 0x08: the yes/no dialog's choice (0 or 1)
        uint16_t categoryBits; // + 0x0A: the categories holding items (bit n + 1 set for category n)
        uint16_t weaponFlag; // + 0x0C: the weapon flag, mirrored in the status + 0x431C (set by InitItemMode, cleared by ItemMenuMainKey)
        uint8_t gap00E[0x6];
        uint32_t equipWeapon; // + 0x14: pointer to the character's equipped weapon's data (status + 0x450C + chara x 0xAA8 + slot x 248)
        uint16_t step; // + 0x18: the main key's step (0..6; ItemMenuMainKey switches on it)
        uint8_t gap01A[0x2];
        uint32_t stepFrames; // + 0x1C: frames since the step began
        uint8_t gap020[0x4];
        uint32_t itemCategory; // + 0x24: the item category (the personal board's kind: 0 goods, 1 attachments, 2 weapons)
        uint32_t boardPage; // + 0x28: the personal board's page (1 or 2; 1 from InitPersonalBoardMode)
        uint32_t boardCursor; // + 0x2C: the cursor's index in the category's list
        uint32_t boardListY; // + 0x30: the personal board's list Y (a float: 127 - 40 x the scroll row)
        uint8_t gap034[0x4];
        uint32_t boardScroll; // + 0x38: the list's first visible row
        uint8_t gap03C[0x28];
        uint16_t haveWepNo; // + 0x64: the first half of the personal board's held-weapon record (board + 0x44, InitHaveWep): a weapon number
        uint8_t gap066[0xF8];
        uint16_t attachMsgItem; // + 0x15E: the attachment's item number for its message (GetWeaponMsgNo2's argument)
        uint8_t gap160[0x1C];
        uint32_t word17C; // + 0x17C: used by ItemTrushKey
        uint8_t gap180[0x4];
        uint16_t nowEquipKind; // + 0x184: the equipped weapon's kind for the messages (SetNowEquipWeaponDataForMsg's first argument)
        uint16_t nowEquipNumber; // + 0x186: the equipped weapon's number for the messages (SetNowEquipWeaponDataForMsg's second argument)
    };
    static_assert(sizeof(ItemMenuMode) == 0x188);
    static_assert(offsetof(ItemMenuMode, mode) == 0x0);
    static_assert(offsetof(ItemMenuMode, chara) == 0x2);
    static_assert(offsetof(ItemMenuMode, dialogMessage) == 0x6);
    static_assert(offsetof(ItemMenuMode, dialogChoice) == 0x8);
    static_assert(offsetof(ItemMenuMode, categoryBits) == 0xA);
    static_assert(offsetof(ItemMenuMode, weaponFlag) == 0xC);
    static_assert(offsetof(ItemMenuMode, equipWeapon) == 0x14);
    static_assert(offsetof(ItemMenuMode, step) == 0x18);
    static_assert(offsetof(ItemMenuMode, stepFrames) == 0x1C);
    static_assert(offsetof(ItemMenuMode, itemCategory) == 0x24);
    static_assert(offsetof(ItemMenuMode, boardPage) == 0x28);
    static_assert(offsetof(ItemMenuMode, boardCursor) == 0x2C);
    static_assert(offsetof(ItemMenuMode, boardListY) == 0x30);
    static_assert(offsetof(ItemMenuMode, boardScroll) == 0x38);
    static_assert(offsetof(ItemMenuMode, haveWepNo) == 0x64);
    static_assert(offsetof(ItemMenuMode, attachMsgItem) == 0x15E);
    static_assert(offsetof(ItemMenuMode, word17C) == 0x17C);
    static_assert(offsetof(ItemMenuMode, nowEquipKind) == 0x184);
    static_assert(offsetof(ItemMenuMode, nowEquipNumber) == 0x186);
    constexpr uint32_t kItemMenuMode = 0x1D9EBF0;
    inline ItemMenuMode &itemMenuMode(uint8_t *ram) { return *Ptr<ItemMenuMode>{ram, kItemMenuMode}; }
    // </view ItemMenuMode>

    // <view BtEventInfo>
    // The dungeon's event state (BtEventInfo, 0x1D56740..0x1D56800 in .bss; src/btsystemscript.cpp, dunmove.cpp, dunmain.cpp, btmini.cpp, dungeonmap.cpp, savescript.cpp): the event's place, the script's requests and their results; a typed view.
    struct BtEventInfo
    {
        uint32_t posX; // + 0x00: the event's position, x (read by GET_EVENT_POS)
        uint32_t posY; // + 0x04: the event's position, y
        uint32_t posZ; // + 0x08: the event's position, z
        uint8_t gap00C[0x4];
        uint32_t rotX; // + 0x10: the event's rotation, x (read by GET_EVENT_ROT)
        uint32_t rotY; // + 0x14: the event's rotation, y
        uint32_t rotZ; // + 0x18: the event's rotation, z
        uint8_t gap01C[0x4];
        uint32_t word20; // + 0x20: used by BtSystemScriptEventInfoInit
        uint32_t actionMode; // + 0x24: how the event was started: 0 by walking in, 1 by the action button, 2 by another button (GET_ACTION_MODE)
        uint32_t word28; // + 0x28: used by BtSystemScriptEventInfoInit
        uint32_t nextEvent; // + 0x2C: the number of the event to run next (-1 none)
        uint32_t runEvent; // + 0x30: the number of the event being run (-1 none)
        uint32_t scriptReload; // + 0x34: nonzero when the script is loaded again from the event's own file rather than the floor's
        uint32_t eventStarted; // + 0x38: set when an event starts; MainDraw acts on the player's model once and clears it
        uint8_t gap03C[0x40];
        uint32_t itemListed; // + 0x7C: 1 when the item window script gave a list of items to choose from
        uint32_t itemResultPtr; // + 0x80: where the item window's chosen item is written (script variable, 0 none)
        uint32_t entranceResultPtr; // + 0x84: where the entrance window's choice is written (script variable, 0 none)
        uint32_t escapeResultPtr; // + 0x88: where the escape window's choice is written (script variable, 0 none)
        uint32_t floorTitleOff; // + 0x8C: 1 when the script switched the floor title off
        uint32_t fadeBetween; // + 0x90: nonzero when the screen fades at a script change (1 by default)
        uint32_t beeNo; // + 0x94: the bee's number set by INIT_BEE (-1 none)
        uint32_t request; // + 0x98: the script's request to the dungeon: 1 item window, 2 back dungeon, 3 entrance window, 4 go to the dungeon, 5 run another script, 6 escape window
        uint32_t requestEvent; // + 0x9C: the event number the script asked to run (RUN_SCRIPT_NO)
        uint32_t clearEvent; // + 0xA0: the event to run once the floor's monsters are all gone (-1 none)
        uint32_t clearReload; // + 0xA4: the reload flag of that event
        uint32_t mainChr; // + 0xA8: the main character the script chose (-1 none)
        uint32_t itemTrapBox; // + 0xAC: the number of the item box or trap the event concerns
        uint32_t noResetCharaNo; // + 0xB0: set by the script's NO_RESET_CHARA_NO
        uint32_t charaHelp; // + 0xB4: set when the action button started the event; read by CHECK_CHR_HELP
        uint32_t noStatusRecover; // + 0xB8: set by the script's NO_STATUS_RECOVER; the status is not recovered
        uint8_t gap0BC[0x4];
    };
    static_assert(sizeof(BtEventInfo) == 0xC0);
    static_assert(offsetof(BtEventInfo, posX) == 0x0);
    static_assert(offsetof(BtEventInfo, posY) == 0x4);
    static_assert(offsetof(BtEventInfo, posZ) == 0x8);
    static_assert(offsetof(BtEventInfo, rotX) == 0x10);
    static_assert(offsetof(BtEventInfo, rotY) == 0x14);
    static_assert(offsetof(BtEventInfo, rotZ) == 0x18);
    static_assert(offsetof(BtEventInfo, word20) == 0x20);
    static_assert(offsetof(BtEventInfo, actionMode) == 0x24);
    static_assert(offsetof(BtEventInfo, word28) == 0x28);
    static_assert(offsetof(BtEventInfo, nextEvent) == 0x2C);
    static_assert(offsetof(BtEventInfo, runEvent) == 0x30);
    static_assert(offsetof(BtEventInfo, scriptReload) == 0x34);
    static_assert(offsetof(BtEventInfo, eventStarted) == 0x38);
    static_assert(offsetof(BtEventInfo, itemListed) == 0x7C);
    static_assert(offsetof(BtEventInfo, itemResultPtr) == 0x80);
    static_assert(offsetof(BtEventInfo, entranceResultPtr) == 0x84);
    static_assert(offsetof(BtEventInfo, escapeResultPtr) == 0x88);
    static_assert(offsetof(BtEventInfo, floorTitleOff) == 0x8C);
    static_assert(offsetof(BtEventInfo, fadeBetween) == 0x90);
    static_assert(offsetof(BtEventInfo, beeNo) == 0x94);
    static_assert(offsetof(BtEventInfo, request) == 0x98);
    static_assert(offsetof(BtEventInfo, requestEvent) == 0x9C);
    static_assert(offsetof(BtEventInfo, clearEvent) == 0xA0);
    static_assert(offsetof(BtEventInfo, clearReload) == 0xA4);
    static_assert(offsetof(BtEventInfo, mainChr) == 0xA8);
    static_assert(offsetof(BtEventInfo, itemTrapBox) == 0xAC);
    static_assert(offsetof(BtEventInfo, noResetCharaNo) == 0xB0);
    static_assert(offsetof(BtEventInfo, charaHelp) == 0xB4);
    static_assert(offsetof(BtEventInfo, noStatusRecover) == 0xB8);
    constexpr uint32_t kBtEventInfo = 0x1D56740;
    inline BtEventInfo &btEventInfo(uint8_t *ram) { return *Ptr<BtEventInfo>{ram, kBtEventInfo}; }
    // </view BtEventInfo>

    // <view EdEventInfo>
    // The town's event state (EdEventInfo, 0x1D3D1D0..0x1D3D620 in .bss; src/edevent.cpp, edrun.cpp, editmain.cpp, editdraw.cpp, editin.cpp, ...): the event run, its cameras, characters, windows, lights and results; a typed view.
    struct EdEventInfo
    {
        uint32_t eventNo; // + 0x00: the number of the event being run
        uint32_t word04; // + 0x04: used by EdEventMode, EditInit
        uint8_t gap008[0x28];
        uint32_t mapJumpBgmStop; // + 0x30: whether the music stops at a map jump (MAP_JUMP_BGM_STOP, 1 by default)
        uint32_t mapJumpBgmPlay; // + 0x34: whether the music plays at a map jump (MAP_JUMP_BGM_PLAY, 1 by default)
        uint32_t soundOffCount; // + 0x38: the script's sound-off count, 0..10 (SOUND_OFF_COUNT)
        uint32_t projection; // + 0x3C: the projection the script set (a float, -1.0 none)
        uint32_t camera; // + 0x40: the event's follow camera (CCameraFollow *)
        uint32_t resetCamera; // + 0x44: when positive the follow camera is put behind the player when the event ends (RESET_CAMERA)
        uint32_t resetCameraAngle; // + 0x48: the angle added to the player's when that camera is reset
        uint32_t player; // + 0x4C: the player's character (CCharacter *)
        uint32_t playerTexAnime; // + 0x50: the player's texture animation table (0 in the dungeon)
        uint32_t playerTexAnimeCount; // + 0x54: the number of entries in that table (0x80)
        uint32_t villagers; // + 0x58: the town's villager characters (0x14A0 bytes each)
        uint32_t npcCollision; // + 0x5C: whether the NPCs collide (NPC_COL)
        uint32_t npcDraw; // + 0x60: whether the NPCs are drawn (NPC_DRAW, 1 by default)
        uint32_t npcDrawShadow; // + 0x64: whether the NPCs' shadows are drawn (NPC_DRAW_SHADOW, 1 by default)
        uint32_t npcFootSound; // + 0x68: whether the NPCs' footsteps sound (SET_NPC_FOOT_SOUND, 1 by default)
        uint32_t npcStop; // + 0x6C: whether the NPCs are stopped (NPC_STOP)
        uint32_t playerExtTex; // + 0x70: the player's extended texture slot (8)
        uint8_t gap074[0x180];
        uint32_t charaBlockBase; // + 0x1F4: the first texture block for the characters the script loads (0x36)
        uint32_t villagerCount; // + 0x1F8: the number of villagers (10)
        uint32_t villagerInfo; // + 0x1FC: the table of the town's villager records (GetVillagerInfo)
        uint32_t mesWin0; // + 0x200: message window 0 (the first of the 8 window pointers)
        uint32_t mesWin1; // + 0x204: message window 1 (also the script's message buffer owner)
        uint32_t mesWin2; // + 0x208: message window 2 (set in the dungeon)
        uint8_t gap20C[0x4];
        uint32_t mesWin4; // + 0x210: message window 4
        uint8_t gap214[0xC];
        uint32_t nowTime; // + 0x220: the town's time of day (a float)
        uint8_t gap224[0xC];
        uint32_t windX; // + 0x230: the wind vector, x (SET_WIND)
        uint32_t windY; // + 0x234: the wind vector, y
        uint32_t windZ; // + 0x238: the wind vector, z
        uint32_t windW; // + 0x23C: the wind vector's fourth float (positive when set, -1.0 none)
        uint32_t ground; // + 0x240: the town's ground (CEditGround *)
        uint32_t fixPartsCount; // + 0x244: the number of fixed parts (0x40)
        uint32_t fixParts; // + 0x248: the fixed parts' array (HOBJ_FIXPARTS)
        uint32_t editPartsCount; // + 0x24C: the number of edit parts (0x18)
        uint32_t editParts; // + 0x250: the edit parts' array (HOBJ_EDITPARTS)
        uint32_t interiorPartsCount; // + 0x254: the number of interior parts
        uint32_t interiorParts; // + 0x258: the interior parts' array (HOBJ_INTERIORPARTS)
        uint32_t itemFrame0; // + 0x25C: the first of the event's item frames (GetItemFrame)
        uint32_t talkNpc; // + 0x260: the index of the villager being talked to
        uint32_t talkMes0; // + 0x264: the first of the talk's message numbers (-1 ends the list)
        uint8_t gap268[0x3C];
        uint32_t talkSelectPage; // + 0x2A4: the talk's page when a selection is set (SET_TALK_SELECT_MES)
        uint32_t talkSelect; // + 0x2A8: the talk's selection mode (SET_TALK_SELECT_MES, -1 none)
        uint32_t interiorNo; // + 0x2AC: the interior the script goes to (GOTO_INTERIOR, -1 none)
        uint8_t gap2B0[0x20];
        uint32_t interiorArg; // + 0x2D0: the interior's third argument (GOTO_INTERIOR)
        uint32_t outsideNo; // + 0x2D4: the outside place the script goes to (GOTO_OUTSIDE, -1 none)
        uint32_t exclamationMark; // + 0x2D8: 1 when the exclamation mark is drawn (DRAW_EXCLAMATION_MARK)
        uint32_t drawBack; // + 0x2DC: whether the background colour is drawn (DRAW_BACK)
        uint32_t drawShadow; // + 0x2E0: whether the shadow is drawn (DRAW_SHADOW)
        uint8_t gap2E4[0xC];
        uint32_t backR; // + 0x2F0: the background colour, red (DRAW_BACK)
        uint32_t backG; // + 0x2F4: the background colour, green
        uint32_t backB; // + 0x2F8: the background colour, blue
        uint8_t gap2FC[0x4];
        uint32_t screenFilter; // + 0x300: whether the screen filter is on (SCREEN_FILTER)
        uint8_t gap304[0xC];
        uint32_t filterR; // + 0x310: the screen filter's colour, red
        uint32_t filterG; // + 0x314: the screen filter's colour, green
        uint32_t filterB; // + 0x318: the screen filter's colour, blue
        uint32_t filterA; // + 0x31C: the screen filter's colour, alpha
        uint32_t lightChanged; // + 0x320: set when the script changed the lights (SET_LIGHT, SET_AMBIENT)
        uint8_t gap324[0x8C];
        uint32_t ambientR; // + 0x3B0: the ambient light, first float (SET_AMBIENT)
        uint32_t ambientG; // + 0x3B4: the ambient light, second float
        uint32_t ambientB; // + 0x3B8: the ambient light, third float
        uint32_t ambientA; // + 0x3BC: the ambient light, fourth float
        uint8_t gap3C0[0x40];
        uint32_t iArg; // + 0x400: the event's integer arguments, the first (GET_I_ARG)
        uint8_t gap404[0x3C];
        uint32_t fadeoutEvent; // + 0x440: the event to run after the fade out (FADEOUT_TO_EVENT, -1 none)
        uint32_t nextEvent; // + 0x444: the next event the script asked for (NEXT_EVENT, -1 none)
        uint32_t result; // + 0x448: the event's result (8 a map jump)
        uint32_t exitCode; // + 0x44C: the exit code the script set (EXIT_CODE)
    };
    static_assert(sizeof(EdEventInfo) == 0x450);
    static_assert(offsetof(EdEventInfo, eventNo) == 0x0);
    static_assert(offsetof(EdEventInfo, word04) == 0x4);
    static_assert(offsetof(EdEventInfo, mapJumpBgmStop) == 0x30);
    static_assert(offsetof(EdEventInfo, mapJumpBgmPlay) == 0x34);
    static_assert(offsetof(EdEventInfo, soundOffCount) == 0x38);
    static_assert(offsetof(EdEventInfo, projection) == 0x3C);
    static_assert(offsetof(EdEventInfo, camera) == 0x40);
    static_assert(offsetof(EdEventInfo, resetCamera) == 0x44);
    static_assert(offsetof(EdEventInfo, resetCameraAngle) == 0x48);
    static_assert(offsetof(EdEventInfo, player) == 0x4C);
    static_assert(offsetof(EdEventInfo, playerTexAnime) == 0x50);
    static_assert(offsetof(EdEventInfo, playerTexAnimeCount) == 0x54);
    static_assert(offsetof(EdEventInfo, villagers) == 0x58);
    static_assert(offsetof(EdEventInfo, npcCollision) == 0x5C);
    static_assert(offsetof(EdEventInfo, npcDraw) == 0x60);
    static_assert(offsetof(EdEventInfo, npcDrawShadow) == 0x64);
    static_assert(offsetof(EdEventInfo, npcFootSound) == 0x68);
    static_assert(offsetof(EdEventInfo, npcStop) == 0x6C);
    static_assert(offsetof(EdEventInfo, playerExtTex) == 0x70);
    static_assert(offsetof(EdEventInfo, charaBlockBase) == 0x1F4);
    static_assert(offsetof(EdEventInfo, villagerCount) == 0x1F8);
    static_assert(offsetof(EdEventInfo, villagerInfo) == 0x1FC);
    static_assert(offsetof(EdEventInfo, mesWin0) == 0x200);
    static_assert(offsetof(EdEventInfo, mesWin1) == 0x204);
    static_assert(offsetof(EdEventInfo, mesWin2) == 0x208);
    static_assert(offsetof(EdEventInfo, mesWin4) == 0x210);
    static_assert(offsetof(EdEventInfo, nowTime) == 0x220);
    static_assert(offsetof(EdEventInfo, windX) == 0x230);
    static_assert(offsetof(EdEventInfo, windY) == 0x234);
    static_assert(offsetof(EdEventInfo, windZ) == 0x238);
    static_assert(offsetof(EdEventInfo, windW) == 0x23C);
    static_assert(offsetof(EdEventInfo, ground) == 0x240);
    static_assert(offsetof(EdEventInfo, fixPartsCount) == 0x244);
    static_assert(offsetof(EdEventInfo, fixParts) == 0x248);
    static_assert(offsetof(EdEventInfo, editPartsCount) == 0x24C);
    static_assert(offsetof(EdEventInfo, editParts) == 0x250);
    static_assert(offsetof(EdEventInfo, interiorPartsCount) == 0x254);
    static_assert(offsetof(EdEventInfo, interiorParts) == 0x258);
    static_assert(offsetof(EdEventInfo, itemFrame0) == 0x25C);
    static_assert(offsetof(EdEventInfo, talkNpc) == 0x260);
    static_assert(offsetof(EdEventInfo, talkMes0) == 0x264);
    static_assert(offsetof(EdEventInfo, talkSelectPage) == 0x2A4);
    static_assert(offsetof(EdEventInfo, talkSelect) == 0x2A8);
    static_assert(offsetof(EdEventInfo, interiorNo) == 0x2AC);
    static_assert(offsetof(EdEventInfo, interiorArg) == 0x2D0);
    static_assert(offsetof(EdEventInfo, outsideNo) == 0x2D4);
    static_assert(offsetof(EdEventInfo, exclamationMark) == 0x2D8);
    static_assert(offsetof(EdEventInfo, drawBack) == 0x2DC);
    static_assert(offsetof(EdEventInfo, drawShadow) == 0x2E0);
    static_assert(offsetof(EdEventInfo, backR) == 0x2F0);
    static_assert(offsetof(EdEventInfo, backG) == 0x2F4);
    static_assert(offsetof(EdEventInfo, backB) == 0x2F8);
    static_assert(offsetof(EdEventInfo, screenFilter) == 0x300);
    static_assert(offsetof(EdEventInfo, filterR) == 0x310);
    static_assert(offsetof(EdEventInfo, filterG) == 0x314);
    static_assert(offsetof(EdEventInfo, filterB) == 0x318);
    static_assert(offsetof(EdEventInfo, filterA) == 0x31C);
    static_assert(offsetof(EdEventInfo, lightChanged) == 0x320);
    static_assert(offsetof(EdEventInfo, ambientR) == 0x3B0);
    static_assert(offsetof(EdEventInfo, ambientG) == 0x3B4);
    static_assert(offsetof(EdEventInfo, ambientB) == 0x3B8);
    static_assert(offsetof(EdEventInfo, ambientA) == 0x3BC);
    static_assert(offsetof(EdEventInfo, iArg) == 0x400);
    static_assert(offsetof(EdEventInfo, fadeoutEvent) == 0x440);
    static_assert(offsetof(EdEventInfo, nextEvent) == 0x444);
    static_assert(offsetof(EdEventInfo, result) == 0x448);
    static_assert(offsetof(EdEventInfo, exitCode) == 0x44C);
    constexpr uint32_t kEdEventInfo = 0x1D3D1D0;
    inline EdEventInfo &edEventInfo(uint8_t *ram) { return *Ptr<EdEventInfo>{ram, kEdEventInfo}; }
    // </view EdEventInfo>

    // </views>
}
