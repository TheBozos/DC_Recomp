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
    // An object's bytes in one place: all in a native block's home (or the blocks after it, one after the other), or
    // all in guest RAM; null when it lies across a native region's end, part native and part guest (its fields are then
    // looked up one by one). Only the region's whole host pages move, so where its ends fall depends on guest RAM's host
    // alignment: the views of objects near one take this path (tools/recview.py).
    inline uint8_t *viewWhole(uint8_t *ram, uint32_t address, uint32_t size)
    {
        if (uint8_t *p = nativeAt(address, size))
            return p;
        if (!nativeAt(address, 1) && !nativeAt(address + size - 1, 1))
            return at(ram, address, size);
        return nullptr;
    }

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
    // MgRenderInfo by its fields, each looked up on its own: an object across a native region's end (above).
    struct MgRenderInfoFields
    {
        uint32_t &projection;
        uint32_t &viewMat02;
        uint32_t &viewMat12;
        uint32_t &viewMat22;
        uint32_t &projScaleX;
        uint32_t &projScaleY;
        uint32_t &depthScale;
        uint32_t &screenCenterX;
        uint32_t &screenCenterY;
        uint32_t &depthOffset;
        uint32_t &nearVecX;
        uint32_t &nearVecY;
        uint32_t &nearDist;
        uint32_t &farVecX;
        uint32_t &farVecY;
        uint32_t &farDist;
        uint32_t &eyeX;
        uint32_t &eyeY;
        uint32_t &eyeZ;
        uint32_t &eyeW;
        uint32_t &cameraPitch;
        uint32_t &cameraYaw;
        uint32_t &farVec2X;
        uint32_t &farVec2Y;
        uint32_t &farVec2Z;
        uint32_t &farVec2W;
        uint32_t &nearVec2X;
        uint32_t &nearVec2Y;
        uint32_t &nearVec2Z;
        uint32_t &nearVec2W;
        uint32_t &screen00;
        uint32_t &screen11;
        uint32_t &screen22;
        uint32_t &screen30;
        uint32_t &screen31;
        uint32_t &screen32;
        uint32_t &screen33;
        uint32_t &word310;
        uint32_t &word314;
        uint32_t &scissorForce;
        uint32_t &word31C;
        uint32_t &drawMode;
        uint32_t &word324;
        uint32_t &fogOffset;
        uint32_t &fogScale;
        uint32_t &fogMin;
        uint32_t &fogMax;
        uint8_t &fogR;
        uint8_t &fogG;
        uint8_t &fogB;
        uint32_t &skyFlag;
    };
    constexpr uint32_t kMgRenderInfo = 0x1C75520;
    inline MgRenderInfoFields mgRenderInfo(uint8_t *ram)
    {
        const uint32_t o = kMgRenderInfo;
        if (uint8_t *p = viewWhole(ram, o, sizeof(MgRenderInfo)))
            return {*reinterpret_cast<uint32_t *>(p + 0x0), *reinterpret_cast<uint32_t *>(p + 0x98), *reinterpret_cast<uint32_t *>(p + 0xA8), *reinterpret_cast<uint32_t *>(p + 0xB8), *reinterpret_cast<uint32_t *>(p + 0x1A0), *reinterpret_cast<uint32_t *>(p + 0x1A4), *reinterpret_cast<uint32_t *>(p + 0x1A8), *reinterpret_cast<uint32_t *>(p + 0x1B0), *reinterpret_cast<uint32_t *>(p + 0x1B4), *reinterpret_cast<uint32_t *>(p + 0x1B8), *reinterpret_cast<uint32_t *>(p + 0x1C0), *reinterpret_cast<uint32_t *>(p + 0x1C4), *reinterpret_cast<uint32_t *>(p + 0x1C8), *reinterpret_cast<uint32_t *>(p + 0x1D0), *reinterpret_cast<uint32_t *>(p + 0x1D4), *reinterpret_cast<uint32_t *>(p + 0x1D8), *reinterpret_cast<uint32_t *>(p + 0x1E0), *reinterpret_cast<uint32_t *>(p + 0x1E4), *reinterpret_cast<uint32_t *>(p + 0x1E8), *reinterpret_cast<uint32_t *>(p + 0x1EC), *reinterpret_cast<uint32_t *>(p + 0x200), *reinterpret_cast<uint32_t *>(p + 0x204), *reinterpret_cast<uint32_t *>(p + 0x210), *reinterpret_cast<uint32_t *>(p + 0x214), *reinterpret_cast<uint32_t *>(p + 0x218), *reinterpret_cast<uint32_t *>(p + 0x21C), *reinterpret_cast<uint32_t *>(p + 0x220), *reinterpret_cast<uint32_t *>(p + 0x224), *reinterpret_cast<uint32_t *>(p + 0x228), *reinterpret_cast<uint32_t *>(p + 0x22C), *reinterpret_cast<uint32_t *>(p + 0x270), *reinterpret_cast<uint32_t *>(p + 0x284), *reinterpret_cast<uint32_t *>(p + 0x298), *reinterpret_cast<uint32_t *>(p + 0x2A0), *reinterpret_cast<uint32_t *>(p + 0x2A4), *reinterpret_cast<uint32_t *>(p + 0x2A8), *reinterpret_cast<uint32_t *>(p + 0x2AC), *reinterpret_cast<uint32_t *>(p + 0x310), *reinterpret_cast<uint32_t *>(p + 0x314), *reinterpret_cast<uint32_t *>(p + 0x318), *reinterpret_cast<uint32_t *>(p + 0x31C), *reinterpret_cast<uint32_t *>(p + 0x320), *reinterpret_cast<uint32_t *>(p + 0x324), *reinterpret_cast<uint32_t *>(p + 0x328), *reinterpret_cast<uint32_t *>(p + 0x32C), *reinterpret_cast<uint32_t *>(p + 0x330), *reinterpret_cast<uint32_t *>(p + 0x334), *reinterpret_cast<uint8_t *>(p + 0x338), *reinterpret_cast<uint8_t *>(p + 0x339), *reinterpret_cast<uint8_t *>(p + 0x33A), *reinterpret_cast<uint32_t *>(p + 0x340)};
        return {*Ptr<uint32_t>{ram, o + 0x0}, *Ptr<uint32_t>{ram, o + 0x98}, *Ptr<uint32_t>{ram, o + 0xA8}, *Ptr<uint32_t>{ram, o + 0xB8}, *Ptr<uint32_t>{ram, o + 0x1A0}, *Ptr<uint32_t>{ram, o + 0x1A4}, *Ptr<uint32_t>{ram, o + 0x1A8}, *Ptr<uint32_t>{ram, o + 0x1B0}, *Ptr<uint32_t>{ram, o + 0x1B4}, *Ptr<uint32_t>{ram, o + 0x1B8}, *Ptr<uint32_t>{ram, o + 0x1C0}, *Ptr<uint32_t>{ram, o + 0x1C4}, *Ptr<uint32_t>{ram, o + 0x1C8}, *Ptr<uint32_t>{ram, o + 0x1D0}, *Ptr<uint32_t>{ram, o + 0x1D4}, *Ptr<uint32_t>{ram, o + 0x1D8}, *Ptr<uint32_t>{ram, o + 0x1E0}, *Ptr<uint32_t>{ram, o + 0x1E4}, *Ptr<uint32_t>{ram, o + 0x1E8}, *Ptr<uint32_t>{ram, o + 0x1EC}, *Ptr<uint32_t>{ram, o + 0x200}, *Ptr<uint32_t>{ram, o + 0x204}, *Ptr<uint32_t>{ram, o + 0x210}, *Ptr<uint32_t>{ram, o + 0x214}, *Ptr<uint32_t>{ram, o + 0x218}, *Ptr<uint32_t>{ram, o + 0x21C}, *Ptr<uint32_t>{ram, o + 0x220}, *Ptr<uint32_t>{ram, o + 0x224}, *Ptr<uint32_t>{ram, o + 0x228}, *Ptr<uint32_t>{ram, o + 0x22C}, *Ptr<uint32_t>{ram, o + 0x270}, *Ptr<uint32_t>{ram, o + 0x284}, *Ptr<uint32_t>{ram, o + 0x298}, *Ptr<uint32_t>{ram, o + 0x2A0}, *Ptr<uint32_t>{ram, o + 0x2A4}, *Ptr<uint32_t>{ram, o + 0x2A8}, *Ptr<uint32_t>{ram, o + 0x2AC}, *Ptr<uint32_t>{ram, o + 0x310}, *Ptr<uint32_t>{ram, o + 0x314}, *Ptr<uint32_t>{ram, o + 0x318}, *Ptr<uint32_t>{ram, o + 0x31C}, *Ptr<uint32_t>{ram, o + 0x320}, *Ptr<uint32_t>{ram, o + 0x324}, *Ptr<uint32_t>{ram, o + 0x328}, *Ptr<uint32_t>{ram, o + 0x32C}, *Ptr<uint32_t>{ram, o + 0x330}, *Ptr<uint32_t>{ram, o + 0x334}, *Ptr<uint8_t>{ram, o + 0x338}, *Ptr<uint8_t>{ram, o + 0x339}, *Ptr<uint8_t>{ram, o + 0x33A}, *Ptr<uint32_t>{ram, o + 0x340}};
    }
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

    // <view DngMessMan>
    // The dungeon's message manager (CDngMessageMan, 0x1EA7690..0x1EA76B8 in .bss; src/dunbattle.cpp, dunmain.cpp, dunmove.cpp, monstorunit.cpp, wepdamage.cpp): a typed view.
    struct DngMessMan
    {
        uint32_t pending; // + 0x00: message pending flag: set to 1 when the message window is to be remade; the frame's message code runs while it is set and the hold (+8) is not above 0
        uint32_t framesLeft; // + 0x04: frames the message stays up (e.g. 480); counts down, at 0 the message is cleared (id -1)
        uint32_t holdFrames; // + 0x08: a countdown (10 or 150) that keeps the message code from running while above 0
        uint32_t itemName1; // + 0x0C: the first item's name message (GetCommonItemDataSystemMsg's result)
        uint32_t itemName2; // + 0x10: the second item's name message (set for exchanges)
        uint32_t itemValue1; // + 0x14: the first item's second halfword (the entry's +2)
        uint32_t itemValue2; // + 0x18: the second item's second halfword (the entry's +2)
        uint32_t altWindow; // + 0x1C: nonzero picks the other message window path; cleared whenever a message is set
        uint32_t word20; // + 0x20: zeroed when a message starts; used by BattleActionDrink, MoveChara
        uint32_t messageId; // + 0x24: the message's id (-1 none; e.g. 0x96, 0xA0, 0xA1, 0xB5), compared with the locked target
    };
    static_assert(sizeof(DngMessMan) == 0x28);
    static_assert(offsetof(DngMessMan, pending) == 0x0);
    static_assert(offsetof(DngMessMan, framesLeft) == 0x4);
    static_assert(offsetof(DngMessMan, holdFrames) == 0x8);
    static_assert(offsetof(DngMessMan, itemName1) == 0xC);
    static_assert(offsetof(DngMessMan, itemName2) == 0x10);
    static_assert(offsetof(DngMessMan, itemValue1) == 0x14);
    static_assert(offsetof(DngMessMan, itemValue2) == 0x18);
    static_assert(offsetof(DngMessMan, altWindow) == 0x1C);
    static_assert(offsetof(DngMessMan, word20) == 0x20);
    static_assert(offsetof(DngMessMan, messageId) == 0x24);
    // the dungeon's one message manager (item pickup/exchange messages and the like)
    constexpr uint32_t kDngMessMan = 0x1EA7690;
    inline DngMessMan &dngMessMan(uint8_t *ram) { return *Ptr<DngMessMan>{ram, kDngMessMan}; }
    // </view DngMessMan>

    // <view MidiState>
    // The sound library's MIDI state (midi_state, 0x1CE8240..0x1CE8640 in .bss; src/csound.cpp, motion.cpp): eight sound banks of 0x80 bytes and the channels' fades: a typed view.
    struct MidiState
    {
        uint32_t bankAData; // + 0x00: IOP heap address of bank A's loaded data (freed when it is reloaded)
        uint32_t bankAOffset; // + 0x04: bank A's offset value passed to TransHdBd (derived from the neighbouring bank's and the loaded size + 0x10)
        uint8_t gap008[0x50];
        uint32_t bankACount; // + 0x58: number of entries loaded in bank A (its lists at +8 and +0x30; bounds SQ_Play's index)
        uint32_t fadeCh0On; // + 0x5C: channel 0x0's fade flag (set by Fade, cleared when the target is reached)
        uint32_t fadeCh0Target; // + 0x60: channel 0x0's fade target volume (int)
        uint32_t fadeCh0Volume; // + 0x64: channel 0x0's current fade volume (float, from ezMidi at the start)
        uint32_t fadeCh0Step; // + 0x68: channel 0x0's volume step per frame (float)
        uint8_t gap06C[0x14];
        uint32_t bankCData; // + 0x80: IOP heap address of bank C's loaded data (freed when it is reloaded)
        uint32_t bankCOffset; // + 0x84: bank C's offset value passed to TransHdBd (derived from the neighbouring bank's and the loaded size + 0x10)
        uint8_t gap088[0x50];
        uint32_t bankCCount; // + 0xD8: number of entries loaded in bank C (its lists at +8 and +0x30; bounds SQ_Play's index)
        uint8_t gap0DC[0x10];
        uint32_t fadeChFOn; // + 0xEC: channel 0xF's fade flag (set by Fade, cleared when the target is reached)
        uint32_t fadeChFTarget; // + 0xF0: channel 0xF's fade target volume (int)
        uint32_t fadeChFVolume; // + 0xF4: channel 0xF's current fade volume (float, from ezMidi at the start)
        uint32_t fadeChFStep; // + 0xF8: channel 0xF's volume step per frame (float)
        uint8_t gap0FC[0x4];
        uint32_t bankEData; // + 0x100: IOP heap address of bank E's loaded data (freed when it is reloaded)
        uint32_t bankEOffset; // + 0x104: bank E's offset value passed to TransHdBd (derived from the neighbouring bank's and the loaded size + 0x10)
        uint8_t gap108[0x50];
        uint32_t bankECount; // + 0x158: number of entries loaded in bank E (its lists at +8 and +0x30; bounds SQ_Play's index)
        uint32_t fadeCh1On; // + 0x15C: channel 0x1's fade flag (set by Fade, cleared when the target is reached)
        uint32_t fadeCh1Target; // + 0x160: channel 0x1's fade target volume (int)
        uint32_t fadeCh1Volume; // + 0x164: channel 0x1's current fade volume (float, from ezMidi at the start)
        uint32_t fadeCh1Step; // + 0x168: channel 0x1's volume step per frame (float)
        uint8_t gap16C[0x14];
        uint32_t bankGData; // + 0x180: IOP heap address of bank G's loaded data (freed when it is reloaded)
        uint32_t bankGOffset; // + 0x184: bank G's offset value passed to TransHdBd (derived from the neighbouring bank's and the loaded size + 0x10)
        uint8_t gap188[0x50];
        uint32_t bankGCount; // + 0x1D8: number of entries loaded in bank G (its lists at +8 and +0x30; bounds SQ_Play's index)
        uint8_t gap1DC[0x10];
        uint32_t fadeChAOn; // + 0x1EC: channel 0xA's fade flag (set by Fade, cleared when the target is reached)
        uint32_t fadeChATarget; // + 0x1F0: channel 0xA's fade target volume (int)
        uint32_t fadeChAVolume; // + 0x1F4: channel 0xA's current fade volume (float, from ezMidi at the start)
        uint32_t fadeChAStep; // + 0x1F8: channel 0xA's volume step per frame (float)
        uint8_t gap1FC[0x4];
        uint32_t bankIData; // + 0x200: IOP heap address of bank I's loaded data (freed when it is reloaded)
        uint32_t bankIOffset; // + 0x204: bank I's offset value passed to TransHdBd (derived from the neighbouring bank's and the loaded size + 0x10)
        uint8_t gap208[0x50];
        uint32_t bankICount; // + 0x258: number of entries loaded in bank I (its lists at +8 and +0x30; bounds SQ_Play's index)
        uint32_t fadeCh2On; // + 0x25C: channel 0x2's fade flag (set by Fade, cleared when the target is reached)
        uint32_t fadeCh2Target; // + 0x260: channel 0x2's fade target volume (int)
        uint32_t fadeCh2Volume; // + 0x264: channel 0x2's current fade volume (float, from ezMidi at the start)
        uint32_t fadeCh2Step; // + 0x268: channel 0x2's volume step per frame (float)
        uint32_t fadeChEOn; // + 0x26C: channel 0xE's fade flag (set by Fade, cleared when the target is reached)
        uint32_t fadeChETarget; // + 0x270: channel 0xE's fade target volume (int)
        uint32_t fadeChEVolume; // + 0x274: channel 0xE's current fade volume (float, from ezMidi at the start)
        uint32_t fadeChEStep; // + 0x278: channel 0xE's volume step per frame (float)
        uint8_t gap27C[0x4];
        uint32_t bankMData; // + 0x280: IOP heap address of bank M's loaded data (freed when it is reloaded)
        uint32_t bankMOffset; // + 0x284: bank M's offset value passed to TransHdBd (derived from the neighbouring bank's and the loaded size + 0x10)
        uint8_t gap288[0x50];
        uint32_t bankMCount; // + 0x2D8: number of entries loaded in bank M (its lists at +8 and +0x30; bounds SQ_Play's index)
        uint8_t gap2DC[0x10];
        uint32_t fadeChDOn; // + 0x2EC: channel 0xD's fade flag (set by Fade, cleared when the target is reached)
        uint32_t fadeChDTarget; // + 0x2F0: channel 0xD's fade target volume (int)
        uint32_t fadeChDVolume; // + 0x2F4: channel 0xD's current fade volume (float, from ezMidi at the start)
        uint32_t fadeChDStep; // + 0x2F8: channel 0xD's volume step per frame (float)
        uint8_t gap2FC[0x4];
        uint32_t bankQData; // + 0x300: IOP heap address of bank Q's loaded data (freed when it is reloaded)
        uint32_t bankQOffset; // + 0x304: bank Q's offset value passed to TransHdBd (derived from the neighbouring bank's and the loaded size + 0x10)
        uint8_t gap308[0x50];
        uint32_t bankQCount; // + 0x358: number of entries loaded in bank Q (its lists at +8 and +0x30; bounds SQ_Play's index)
        uint8_t gap35C[0x10];
        uint32_t fadeChCOn; // + 0x36C: channel 0xC's fade flag (set by Fade, cleared when the target is reached)
        uint32_t fadeChCTarget; // + 0x370: channel 0xC's fade target volume (int)
        uint32_t fadeChCVolume; // + 0x374: channel 0xC's current fade volume (float, from ezMidi at the start)
        uint32_t fadeChCStep; // + 0x378: channel 0xC's volume step per frame (float)
        uint8_t gap37C[0x4];
        uint32_t bankSData; // + 0x380: IOP heap address of bank S's loaded data (freed when it is reloaded)
        uint32_t bankSOffset; // + 0x384: bank S's offset value passed to TransHdBd (derived from the neighbouring bank's and the loaded size + 0x10)
        uint8_t gap388[0x50];
        uint32_t bankSCount; // + 0x3D8: number of entries loaded in bank S (its lists at +8 and +0x30; bounds SQ_Play's index)
        uint8_t gap3DC[0x10];
        uint32_t fadeChBOn; // + 0x3EC: channel 0xB's fade flag (set by Fade, cleared when the target is reached)
        uint32_t fadeChBTarget; // + 0x3F0: channel 0xB's fade target volume (int)
        uint32_t fadeChBVolume; // + 0x3F4: channel 0xB's current fade volume (float, from ezMidi at the start)
        uint32_t fadeChBStep; // + 0x3F8: channel 0xB's volume step per frame (float)
        uint8_t gap3FC[0x4];
    };
    static_assert(sizeof(MidiState) == 0x400);
    static_assert(offsetof(MidiState, bankAData) == 0x0);
    static_assert(offsetof(MidiState, bankAOffset) == 0x4);
    static_assert(offsetof(MidiState, bankACount) == 0x58);
    static_assert(offsetof(MidiState, fadeCh0On) == 0x5C);
    static_assert(offsetof(MidiState, fadeCh0Target) == 0x60);
    static_assert(offsetof(MidiState, fadeCh0Volume) == 0x64);
    static_assert(offsetof(MidiState, fadeCh0Step) == 0x68);
    static_assert(offsetof(MidiState, bankCData) == 0x80);
    static_assert(offsetof(MidiState, bankCOffset) == 0x84);
    static_assert(offsetof(MidiState, bankCCount) == 0xD8);
    static_assert(offsetof(MidiState, fadeChFOn) == 0xEC);
    static_assert(offsetof(MidiState, fadeChFTarget) == 0xF0);
    static_assert(offsetof(MidiState, fadeChFVolume) == 0xF4);
    static_assert(offsetof(MidiState, fadeChFStep) == 0xF8);
    static_assert(offsetof(MidiState, bankEData) == 0x100);
    static_assert(offsetof(MidiState, bankEOffset) == 0x104);
    static_assert(offsetof(MidiState, bankECount) == 0x158);
    static_assert(offsetof(MidiState, fadeCh1On) == 0x15C);
    static_assert(offsetof(MidiState, fadeCh1Target) == 0x160);
    static_assert(offsetof(MidiState, fadeCh1Volume) == 0x164);
    static_assert(offsetof(MidiState, fadeCh1Step) == 0x168);
    static_assert(offsetof(MidiState, bankGData) == 0x180);
    static_assert(offsetof(MidiState, bankGOffset) == 0x184);
    static_assert(offsetof(MidiState, bankGCount) == 0x1D8);
    static_assert(offsetof(MidiState, fadeChAOn) == 0x1EC);
    static_assert(offsetof(MidiState, fadeChATarget) == 0x1F0);
    static_assert(offsetof(MidiState, fadeChAVolume) == 0x1F4);
    static_assert(offsetof(MidiState, fadeChAStep) == 0x1F8);
    static_assert(offsetof(MidiState, bankIData) == 0x200);
    static_assert(offsetof(MidiState, bankIOffset) == 0x204);
    static_assert(offsetof(MidiState, bankICount) == 0x258);
    static_assert(offsetof(MidiState, fadeCh2On) == 0x25C);
    static_assert(offsetof(MidiState, fadeCh2Target) == 0x260);
    static_assert(offsetof(MidiState, fadeCh2Volume) == 0x264);
    static_assert(offsetof(MidiState, fadeCh2Step) == 0x268);
    static_assert(offsetof(MidiState, fadeChEOn) == 0x26C);
    static_assert(offsetof(MidiState, fadeChETarget) == 0x270);
    static_assert(offsetof(MidiState, fadeChEVolume) == 0x274);
    static_assert(offsetof(MidiState, fadeChEStep) == 0x278);
    static_assert(offsetof(MidiState, bankMData) == 0x280);
    static_assert(offsetof(MidiState, bankMOffset) == 0x284);
    static_assert(offsetof(MidiState, bankMCount) == 0x2D8);
    static_assert(offsetof(MidiState, fadeChDOn) == 0x2EC);
    static_assert(offsetof(MidiState, fadeChDTarget) == 0x2F0);
    static_assert(offsetof(MidiState, fadeChDVolume) == 0x2F4);
    static_assert(offsetof(MidiState, fadeChDStep) == 0x2F8);
    static_assert(offsetof(MidiState, bankQData) == 0x300);
    static_assert(offsetof(MidiState, bankQOffset) == 0x304);
    static_assert(offsetof(MidiState, bankQCount) == 0x358);
    static_assert(offsetof(MidiState, fadeChCOn) == 0x36C);
    static_assert(offsetof(MidiState, fadeChCTarget) == 0x370);
    static_assert(offsetof(MidiState, fadeChCVolume) == 0x374);
    static_assert(offsetof(MidiState, fadeChCStep) == 0x378);
    static_assert(offsetof(MidiState, bankSData) == 0x380);
    static_assert(offsetof(MidiState, bankSOffset) == 0x384);
    static_assert(offsetof(MidiState, bankSCount) == 0x3D8);
    static_assert(offsetof(MidiState, fadeChBOn) == 0x3EC);
    static_assert(offsetof(MidiState, fadeChBTarget) == 0x3F0);
    static_assert(offsetof(MidiState, fadeChBVolume) == 0x3F4);
    static_assert(offsetof(MidiState, fadeChBStep) == 0x3F8);
    // MidiState by its fields, each looked up on its own: an object across a native region's end (above).
    struct MidiStateFields
    {
        uint32_t &bankAData;
        uint32_t &bankAOffset;
        uint32_t &bankACount;
        uint32_t &fadeCh0On;
        uint32_t &fadeCh0Target;
        uint32_t &fadeCh0Volume;
        uint32_t &fadeCh0Step;
        uint32_t &bankCData;
        uint32_t &bankCOffset;
        uint32_t &bankCCount;
        uint32_t &fadeChFOn;
        uint32_t &fadeChFTarget;
        uint32_t &fadeChFVolume;
        uint32_t &fadeChFStep;
        uint32_t &bankEData;
        uint32_t &bankEOffset;
        uint32_t &bankECount;
        uint32_t &fadeCh1On;
        uint32_t &fadeCh1Target;
        uint32_t &fadeCh1Volume;
        uint32_t &fadeCh1Step;
        uint32_t &bankGData;
        uint32_t &bankGOffset;
        uint32_t &bankGCount;
        uint32_t &fadeChAOn;
        uint32_t &fadeChATarget;
        uint32_t &fadeChAVolume;
        uint32_t &fadeChAStep;
        uint32_t &bankIData;
        uint32_t &bankIOffset;
        uint32_t &bankICount;
        uint32_t &fadeCh2On;
        uint32_t &fadeCh2Target;
        uint32_t &fadeCh2Volume;
        uint32_t &fadeCh2Step;
        uint32_t &fadeChEOn;
        uint32_t &fadeChETarget;
        uint32_t &fadeChEVolume;
        uint32_t &fadeChEStep;
        uint32_t &bankMData;
        uint32_t &bankMOffset;
        uint32_t &bankMCount;
        uint32_t &fadeChDOn;
        uint32_t &fadeChDTarget;
        uint32_t &fadeChDVolume;
        uint32_t &fadeChDStep;
        uint32_t &bankQData;
        uint32_t &bankQOffset;
        uint32_t &bankQCount;
        uint32_t &fadeChCOn;
        uint32_t &fadeChCTarget;
        uint32_t &fadeChCVolume;
        uint32_t &fadeChCStep;
        uint32_t &bankSData;
        uint32_t &bankSOffset;
        uint32_t &bankSCount;
        uint32_t &fadeChBOn;
        uint32_t &fadeChBTarget;
        uint32_t &fadeChBVolume;
        uint32_t &fadeChBStep;
    };
    // the sound driver's eight MIDI banks and nine channel fades
    constexpr uint32_t kMidiState = 0x1CE8240;
    inline MidiStateFields midiState(uint8_t *ram)
    {
        const uint32_t o = kMidiState;
        if (uint8_t *p = viewWhole(ram, o, sizeof(MidiState)))
            return {*reinterpret_cast<uint32_t *>(p + 0x0), *reinterpret_cast<uint32_t *>(p + 0x4), *reinterpret_cast<uint32_t *>(p + 0x58), *reinterpret_cast<uint32_t *>(p + 0x5C), *reinterpret_cast<uint32_t *>(p + 0x60), *reinterpret_cast<uint32_t *>(p + 0x64), *reinterpret_cast<uint32_t *>(p + 0x68), *reinterpret_cast<uint32_t *>(p + 0x80), *reinterpret_cast<uint32_t *>(p + 0x84), *reinterpret_cast<uint32_t *>(p + 0xD8), *reinterpret_cast<uint32_t *>(p + 0xEC), *reinterpret_cast<uint32_t *>(p + 0xF0), *reinterpret_cast<uint32_t *>(p + 0xF4), *reinterpret_cast<uint32_t *>(p + 0xF8), *reinterpret_cast<uint32_t *>(p + 0x100), *reinterpret_cast<uint32_t *>(p + 0x104), *reinterpret_cast<uint32_t *>(p + 0x158), *reinterpret_cast<uint32_t *>(p + 0x15C), *reinterpret_cast<uint32_t *>(p + 0x160), *reinterpret_cast<uint32_t *>(p + 0x164), *reinterpret_cast<uint32_t *>(p + 0x168), *reinterpret_cast<uint32_t *>(p + 0x180), *reinterpret_cast<uint32_t *>(p + 0x184), *reinterpret_cast<uint32_t *>(p + 0x1D8), *reinterpret_cast<uint32_t *>(p + 0x1EC), *reinterpret_cast<uint32_t *>(p + 0x1F0), *reinterpret_cast<uint32_t *>(p + 0x1F4), *reinterpret_cast<uint32_t *>(p + 0x1F8), *reinterpret_cast<uint32_t *>(p + 0x200), *reinterpret_cast<uint32_t *>(p + 0x204), *reinterpret_cast<uint32_t *>(p + 0x258), *reinterpret_cast<uint32_t *>(p + 0x25C), *reinterpret_cast<uint32_t *>(p + 0x260), *reinterpret_cast<uint32_t *>(p + 0x264), *reinterpret_cast<uint32_t *>(p + 0x268), *reinterpret_cast<uint32_t *>(p + 0x26C), *reinterpret_cast<uint32_t *>(p + 0x270), *reinterpret_cast<uint32_t *>(p + 0x274), *reinterpret_cast<uint32_t *>(p + 0x278), *reinterpret_cast<uint32_t *>(p + 0x280), *reinterpret_cast<uint32_t *>(p + 0x284), *reinterpret_cast<uint32_t *>(p + 0x2D8), *reinterpret_cast<uint32_t *>(p + 0x2EC), *reinterpret_cast<uint32_t *>(p + 0x2F0), *reinterpret_cast<uint32_t *>(p + 0x2F4), *reinterpret_cast<uint32_t *>(p + 0x2F8), *reinterpret_cast<uint32_t *>(p + 0x300), *reinterpret_cast<uint32_t *>(p + 0x304), *reinterpret_cast<uint32_t *>(p + 0x358), *reinterpret_cast<uint32_t *>(p + 0x36C), *reinterpret_cast<uint32_t *>(p + 0x370), *reinterpret_cast<uint32_t *>(p + 0x374), *reinterpret_cast<uint32_t *>(p + 0x378), *reinterpret_cast<uint32_t *>(p + 0x380), *reinterpret_cast<uint32_t *>(p + 0x384), *reinterpret_cast<uint32_t *>(p + 0x3D8), *reinterpret_cast<uint32_t *>(p + 0x3EC), *reinterpret_cast<uint32_t *>(p + 0x3F0), *reinterpret_cast<uint32_t *>(p + 0x3F4), *reinterpret_cast<uint32_t *>(p + 0x3F8)};
        return {*Ptr<uint32_t>{ram, o + 0x0}, *Ptr<uint32_t>{ram, o + 0x4}, *Ptr<uint32_t>{ram, o + 0x58}, *Ptr<uint32_t>{ram, o + 0x5C}, *Ptr<uint32_t>{ram, o + 0x60}, *Ptr<uint32_t>{ram, o + 0x64}, *Ptr<uint32_t>{ram, o + 0x68}, *Ptr<uint32_t>{ram, o + 0x80}, *Ptr<uint32_t>{ram, o + 0x84}, *Ptr<uint32_t>{ram, o + 0xD8}, *Ptr<uint32_t>{ram, o + 0xEC}, *Ptr<uint32_t>{ram, o + 0xF0}, *Ptr<uint32_t>{ram, o + 0xF4}, *Ptr<uint32_t>{ram, o + 0xF8}, *Ptr<uint32_t>{ram, o + 0x100}, *Ptr<uint32_t>{ram, o + 0x104}, *Ptr<uint32_t>{ram, o + 0x158}, *Ptr<uint32_t>{ram, o + 0x15C}, *Ptr<uint32_t>{ram, o + 0x160}, *Ptr<uint32_t>{ram, o + 0x164}, *Ptr<uint32_t>{ram, o + 0x168}, *Ptr<uint32_t>{ram, o + 0x180}, *Ptr<uint32_t>{ram, o + 0x184}, *Ptr<uint32_t>{ram, o + 0x1D8}, *Ptr<uint32_t>{ram, o + 0x1EC}, *Ptr<uint32_t>{ram, o + 0x1F0}, *Ptr<uint32_t>{ram, o + 0x1F4}, *Ptr<uint32_t>{ram, o + 0x1F8}, *Ptr<uint32_t>{ram, o + 0x200}, *Ptr<uint32_t>{ram, o + 0x204}, *Ptr<uint32_t>{ram, o + 0x258}, *Ptr<uint32_t>{ram, o + 0x25C}, *Ptr<uint32_t>{ram, o + 0x260}, *Ptr<uint32_t>{ram, o + 0x264}, *Ptr<uint32_t>{ram, o + 0x268}, *Ptr<uint32_t>{ram, o + 0x26C}, *Ptr<uint32_t>{ram, o + 0x270}, *Ptr<uint32_t>{ram, o + 0x274}, *Ptr<uint32_t>{ram, o + 0x278}, *Ptr<uint32_t>{ram, o + 0x280}, *Ptr<uint32_t>{ram, o + 0x284}, *Ptr<uint32_t>{ram, o + 0x2D8}, *Ptr<uint32_t>{ram, o + 0x2EC}, *Ptr<uint32_t>{ram, o + 0x2F0}, *Ptr<uint32_t>{ram, o + 0x2F4}, *Ptr<uint32_t>{ram, o + 0x2F8}, *Ptr<uint32_t>{ram, o + 0x300}, *Ptr<uint32_t>{ram, o + 0x304}, *Ptr<uint32_t>{ram, o + 0x358}, *Ptr<uint32_t>{ram, o + 0x36C}, *Ptr<uint32_t>{ram, o + 0x370}, *Ptr<uint32_t>{ram, o + 0x374}, *Ptr<uint32_t>{ram, o + 0x378}, *Ptr<uint32_t>{ram, o + 0x380}, *Ptr<uint32_t>{ram, o + 0x384}, *Ptr<uint32_t>{ram, o + 0x3D8}, *Ptr<uint32_t>{ram, o + 0x3EC}, *Ptr<uint32_t>{ram, o + 0x3F0}, *Ptr<uint32_t>{ram, o + 0x3F4}, *Ptr<uint32_t>{ram, o + 0x3F8}};
    }
    // </view MidiState>

    // <view ClsMes>
    // The message window class ClsMes (6072 bytes an object; 19 instances in the .bss: the system message, the town editor's, the menus', the dungeon's and the battle events'; src/clsmes.cpp): a typed view.
    struct ClsMes
    {
        uint32_t x; // + 0x00: the window's x (screen px)
        uint32_t y; // + 0x04: the window's y (screen px)
        uint32_t cellW; // + 0x08: a text column's width in px (11 by default)
        uint32_t cellH; // + 0x0C: a text line's height in px (20 by default)
        uint32_t maxCols; // + 0x10: the most columns the window holds (70 by constructor); with cellW gives the maximum pixel width at +0x4C
        uint32_t maxRows; // + 0x14: the most lines the window holds (10 by constructor); with cellH gives the maximum pixel height at +0x50
        uint32_t cols; // + 0x18: the message's widest line in columns (from NeedMesWinWH; the window is cellW*cols+0x20 px wide)
        uint32_t rows; // + 0x1C: the message's number of lines (NeedMesWinWH, plus one)
        uint32_t lineCount; // + 0x20: the number of text-table entries (lines) the message has (set from the window table's count)
        uint32_t textWidthPx; // + 0x24: the widest line's width in px measured by NeedMesWinWH
        uint32_t textHeightPx; // + 0x28: the text's height in px measured by NeedMesWinWH (one line extra)
        uint32_t word2C; // + 0x2C: set to 16 by the constructor; read only by the reset sequence in EastKingTextureEnter
        uint32_t word30; // + 0x30: set to 16 by the constructor; read only by the reset sequence in EastKingTextureEnter
        uint32_t balloon; // + 0x34: flag: the window is a speech balloon (1) rather than a plain frame (0)
        uint8_t gap038[0x1C];
        uint32_t anchorMode; // + 0x54: the screen-anchor mode for GetPos_AbsPosSet (0 none, 1..9 positions the window on the screen)
        uint32_t tailOn; // + 0x58: flag: the balloon's tail follows its target (Step computes the tail's corners)
        uint8_t gap05C[0x30];
        uint32_t fadeStep; // + 0x8C: the fade's step per frame (float bits)
        uint32_t fade; // + 0x90: the window's fade level 0..1 (float bits; 1 fully shown)
        uint32_t fadeIn; // + 0x94: fade direction: 1 fading in, 0 fading out
        uint32_t fitToText; // + 0x98: flag: the window is sized from its text (minimum at +0x9C/+0xA0) and placed by the anchor mode
        uint8_t gap09C[0x8];
        uint32_t textSpeed; // + 0xA4: the text's current speed in characters per frame (float bits; 0 shows all at once)
        uint32_t textSpeedNormal; // + 0xA8: the text's normal speed in characters per frame (float bits; 0.5 by constructor)
        uint32_t pageEnd; // + 0xAC: flag: the page's end was reached and the window waits for a key
        uint8_t gap0B0[0x4];
        uint32_t shownChars; // + 0xB4: the characters shown so far (float bits; the typewriter's position)
        uint32_t entriesDone; // + 0xB8: the text-table entries processed so far (the typewriter's line index)
        uint32_t pageStart; // + 0xBC: the text-table entry the current page starts at
        uint32_t pageLast; // + 0xC0: the text-table entry the current page ended at
        uint8_t gap0C4[0x15E4];
        uint32_t clutNow; // + 0x16A8: the text's current colour (Color2Clut value)
        uint32_t clutDefault; // + 0x16AC: the text's default colour (Color2Clut value)
        uint32_t waitFrames; // + 0x16B0: frames the text still waits (from a wait code)
        uint32_t pageFrames; // + 0x16B4: frames since the page ended (also the cursor's blink counter)
        uint32_t pageAutoFrames; // + 0x16B8: frames the page waits before turning by itself (auto page advance)
        uint32_t mesId; // + 0x16BC: the id of the message being shown (-1 none)
        uint32_t frameStyle; // + 0x16C0: the window frame's style (0..4; 3 and 4 are the battle menu's)
        uint32_t endCursor; // + 0x16C4: flag: the page-end cursor is drawn (blinking by pageFrames)
        uint32_t bottomMark; // + 0x16C8: flag: a second mark is drawn at the window's bottom centre
        uint32_t centerText; // + 0x16CC: flag: the text is centred vertically in the window
        uint8_t gap16D0[0x4];
        uint32_t alpha; // + 0x16D4: the window's alpha (128 by constructor)
        uint32_t glyphWidthMode; // + 0x16D8: special-glyph width mode (1 or 2; others use the narrow rule when cellW < 11)
        uint32_t shiftPunct; // + 0x16DC: flag: two punctuation glyphs are drawn 3 px to the left
        uint32_t textVar0; // + 0x16E0: text variable 0, the value printed by code 0xFE (-1 none)
        uint32_t textVar1; // + 0x16E4: text variable 1, the value printed by code 0xFD (-1 none)
        uint8_t gap16E8[0x20];
        uint32_t number0; // + 0x1708: number argument 0 of the message (printed by the number codes)
        uint32_t number1; // + 0x170C: number argument 1 of the message
        uint32_t number2; // + 0x1710: number argument 2 of the message
        uint8_t gap1714[0x14];
        uint32_t number; // + 0x1728: the number printed by the number code (0xFBFF)
        uint32_t numberSigned; // + 0x172C: flag: the number is printed with its sign (+ for positive)
        uint32_t numberZero; // + 0x1730: flag: the number is printed even when it is zero (1 by constructor)
        uint32_t numberNarrow; // + 0x1734: flag: the number's digits are drawn narrow (3/4 of a column)
        uint32_t extraW; // + 0x1738: extra width added for the next table entry (-1 none)
        uint32_t extraH; // + 0x173C: extra height added for the next table entry (-1 none)
        uint32_t cursorLine; // + 0x1740: the line the selection cursor is on (-1 none)
        uint32_t cursorY; // + 0x1744: the selection cursor's eased y offset in px (moves toward cursorLine * cellH)
        uint32_t cursorOnly; // + 0x1748: flag: the special glyphs are drawn only on the cursor's line
        uint32_t fontTexture; // + 0x174C: the font texture's id (reloaded by DrawMesWin)
        uint32_t line0X; // + 0x1750: line 0's x override (-1 none; the table of 10 x,y pairs starts here)
        uint32_t line0Y; // + 0x1754: line 0's y override (-1 none)
        uint32_t line1X; // + 0x1758: line 1's x override (-1 none)
        uint32_t line1Y; // + 0x175C: line 1's y override (-1 none)
        uint32_t line2X; // + 0x1760: line 2's x override (-1 none)
        uint32_t line2Y; // + 0x1764: line 2's y override (-1 none)
        uint32_t line3X; // + 0x1768: line 3's x override (-1 none)
        uint32_t line3Y; // + 0x176C: line 3's y override (-1 none)
        uint8_t gap1770[0x30];
        uint32_t textBuf; // + 0x17A0: pointer to the message data (set by SetBuff)
        uint8_t gap17A4[0xC];
        uint32_t glyphBuf; // + 0x17B0: pointer to the window's 256-byte glyph work buffer (cleared by MyTextureMake_InitAll)
        uint8_t gap17B4[0x4];
    };
    static_assert(sizeof(ClsMes) == 0x17B8);
    static_assert(offsetof(ClsMes, x) == 0x0);
    static_assert(offsetof(ClsMes, y) == 0x4);
    static_assert(offsetof(ClsMes, cellW) == 0x8);
    static_assert(offsetof(ClsMes, cellH) == 0xC);
    static_assert(offsetof(ClsMes, maxCols) == 0x10);
    static_assert(offsetof(ClsMes, maxRows) == 0x14);
    static_assert(offsetof(ClsMes, cols) == 0x18);
    static_assert(offsetof(ClsMes, rows) == 0x1C);
    static_assert(offsetof(ClsMes, lineCount) == 0x20);
    static_assert(offsetof(ClsMes, textWidthPx) == 0x24);
    static_assert(offsetof(ClsMes, textHeightPx) == 0x28);
    static_assert(offsetof(ClsMes, word2C) == 0x2C);
    static_assert(offsetof(ClsMes, word30) == 0x30);
    static_assert(offsetof(ClsMes, balloon) == 0x34);
    static_assert(offsetof(ClsMes, anchorMode) == 0x54);
    static_assert(offsetof(ClsMes, tailOn) == 0x58);
    static_assert(offsetof(ClsMes, fadeStep) == 0x8C);
    static_assert(offsetof(ClsMes, fade) == 0x90);
    static_assert(offsetof(ClsMes, fadeIn) == 0x94);
    static_assert(offsetof(ClsMes, fitToText) == 0x98);
    static_assert(offsetof(ClsMes, textSpeed) == 0xA4);
    static_assert(offsetof(ClsMes, textSpeedNormal) == 0xA8);
    static_assert(offsetof(ClsMes, pageEnd) == 0xAC);
    static_assert(offsetof(ClsMes, shownChars) == 0xB4);
    static_assert(offsetof(ClsMes, entriesDone) == 0xB8);
    static_assert(offsetof(ClsMes, pageStart) == 0xBC);
    static_assert(offsetof(ClsMes, pageLast) == 0xC0);
    static_assert(offsetof(ClsMes, clutNow) == 0x16A8);
    static_assert(offsetof(ClsMes, clutDefault) == 0x16AC);
    static_assert(offsetof(ClsMes, waitFrames) == 0x16B0);
    static_assert(offsetof(ClsMes, pageFrames) == 0x16B4);
    static_assert(offsetof(ClsMes, pageAutoFrames) == 0x16B8);
    static_assert(offsetof(ClsMes, mesId) == 0x16BC);
    static_assert(offsetof(ClsMes, frameStyle) == 0x16C0);
    static_assert(offsetof(ClsMes, endCursor) == 0x16C4);
    static_assert(offsetof(ClsMes, bottomMark) == 0x16C8);
    static_assert(offsetof(ClsMes, centerText) == 0x16CC);
    static_assert(offsetof(ClsMes, alpha) == 0x16D4);
    static_assert(offsetof(ClsMes, glyphWidthMode) == 0x16D8);
    static_assert(offsetof(ClsMes, shiftPunct) == 0x16DC);
    static_assert(offsetof(ClsMes, textVar0) == 0x16E0);
    static_assert(offsetof(ClsMes, textVar1) == 0x16E4);
    static_assert(offsetof(ClsMes, number0) == 0x1708);
    static_assert(offsetof(ClsMes, number1) == 0x170C);
    static_assert(offsetof(ClsMes, number2) == 0x1710);
    static_assert(offsetof(ClsMes, number) == 0x1728);
    static_assert(offsetof(ClsMes, numberSigned) == 0x172C);
    static_assert(offsetof(ClsMes, numberZero) == 0x1730);
    static_assert(offsetof(ClsMes, numberNarrow) == 0x1734);
    static_assert(offsetof(ClsMes, extraW) == 0x1738);
    static_assert(offsetof(ClsMes, extraH) == 0x173C);
    static_assert(offsetof(ClsMes, cursorLine) == 0x1740);
    static_assert(offsetof(ClsMes, cursorY) == 0x1744);
    static_assert(offsetof(ClsMes, cursorOnly) == 0x1748);
    static_assert(offsetof(ClsMes, fontTexture) == 0x174C);
    static_assert(offsetof(ClsMes, line0X) == 0x1750);
    static_assert(offsetof(ClsMes, line0Y) == 0x1754);
    static_assert(offsetof(ClsMes, line1X) == 0x1758);
    static_assert(offsetof(ClsMes, line1Y) == 0x175C);
    static_assert(offsetof(ClsMes, line2X) == 0x1760);
    static_assert(offsetof(ClsMes, line2Y) == 0x1764);
    static_assert(offsetof(ClsMes, line3X) == 0x1768);
    static_assert(offsetof(ClsMes, line3Y) == 0x176C);
    static_assert(offsetof(ClsMes, textBuf) == 0x17A0);
    static_assert(offsetof(ClsMes, glyphBuf) == 0x17B0);
    // the system message window (item-get and other notices)
    constexpr uint32_t kSystemMessage = 0x1CFB630;
    inline ClsMes &systemMessage(uint8_t *ram) { return *Ptr<ClsMes>{ram, kSystemMessage}; }
    // a message window the town's EditInit builds (the name-entry window)
    constexpr uint32_t kNameMes = 0x1D3A090;
    inline ClsMes &nameMes(uint8_t *ram) { return *Ptr<ClsMes>{ram, kNameMes}; }
    // the dungeon's standby message window
    constexpr uint32_t kDngMesStb = 0x1EB93A0;
    inline ClsMes &dngMesStb(uint8_t *ram) { return *Ptr<ClsMes>{ram, kDngMesStb}; }
    // the dungeon's second message window
    constexpr uint32_t kDngMes2 = 0x1EB7BE0;
    inline ClsMes &dngMes2(uint8_t *ram) { return *Ptr<ClsMes>{ram, kDngMes2}; }
    // the dungeon's first message window
    constexpr uint32_t kDngMes1 = 0x1EB6420;
    inline ClsMes &dngMes1(uint8_t *ram) { return *Ptr<ClsMes>{ram, kDngMes1}; }
    // the East King's message window
    constexpr uint32_t kEastKingMsgCls = 0x1DA9080;
    inline ClsMes &eastKingMsgCls(uint8_t *ram) { return *Ptr<ClsMes>{ram, kEastKingMsgCls}; }
    // the town editor's system message window
    constexpr uint32_t kEditSystemMes = 0x1D22C10;
    inline ClsMes &editSystemMes(uint8_t *ram) { return *Ptr<ClsMes>{ram, kEditSystemMes}; }
    // the town's first event message window
    constexpr uint32_t kEditEventMes1 = 0x1D1E4D0;
    inline ClsMes &editEventMes1(uint8_t *ram) { return *Ptr<ClsMes>{ram, kEditEventMes1}; }
    // the town's first talk message window
    constexpr uint32_t kEditMes1 = 0x1D1B550;
    inline ClsMes &editMes1(uint8_t *ram) { return *Ptr<ClsMes>{ram, kEditMes1}; }
    // the town editor's help message window
    constexpr uint32_t kEditHelpMes = 0x1D243D0;
    inline ClsMes &editHelpMes(uint8_t *ram) { return *Ptr<ClsMes>{ram, kEditHelpMes}; }
    // the town editor's name message window
    constexpr uint32_t kEditNameMes = 0x1D21450;
    inline ClsMes &editNameMes(uint8_t *ram) { return *Ptr<ClsMes>{ram, kEditNameMes}; }
    // the town's second event message window
    constexpr uint32_t kEditEventMes2 = 0x1D1FC90;
    inline ClsMes &editEventMes2(uint8_t *ram) { return *Ptr<ClsMes>{ram, kEditEventMes2}; }
    // the town's second talk message window
    constexpr uint32_t kEditMes2 = 0x1D1CD10;
    inline ClsMes &editMes2(uint8_t *ram) { return *Ptr<ClsMes>{ram, kEditMes2}; }
    // the battle event script's second message window
    constexpr uint32_t kBtEventMes1 = 0x1EBC320;
    inline ClsMes &btEventMes1(uint8_t *ram) { return *Ptr<ClsMes>{ram, kBtEventMes1}; }
    // the battle event script's first message window
    constexpr uint32_t kBtEventMes0 = 0x1EBAB60;
    inline ClsMes &btEventMes0(uint8_t *ram) { return *Ptr<ClsMes>{ram, kBtEventMes0}; }
    // the menus' first message window
    constexpr uint32_t kCommonMenuMes1 = 0x1DA0B90;
    inline ClsMes &commonMenuMes1(uint8_t *ram) { return *Ptr<ClsMes>{ram, kCommonMenuMes1}; }
    // the menus' third message window
    constexpr uint32_t kCommonMenuMes3 = 0x1DA3B10;
    inline ClsMes &commonMenuMes3(uint8_t *ram) { return *Ptr<ClsMes>{ram, kCommonMenuMes3}; }
    // the menus' second message window
    constexpr uint32_t kCommonMenuMes2 = 0x1DA2350;
    inline ClsMes &commonMenuMes2(uint8_t *ram) { return *Ptr<ClsMes>{ram, kCommonMenuMes2}; }
    // the Atla menus' name message window
    constexpr uint32_t kAtoraNameMes = 0x1DA52D0;
    inline ClsMes &atoraNameMes(uint8_t *ram) { return *Ptr<ClsMes>{ram, kAtoraNameMes}; }
    // </view ClsMes>

    // <view BtActStatus>
    // The dungeon's battle and action state (BtActStatus, 0x1DC4480..0x1DC45D0 in the dungeon overlay's .bss; src/btmini.cpp, btstatus.cpp, btsystemscript.cpp, charachange.cpp, charakeys.cpp, dunbattle.cpp, dunmain.cpp, dunmove.cpp and others): a typed view.
    struct BtActStatus
    {
        uint32_t charaOn; // + 0x00: 1 when the main character is shown and its motions run (motionDrive, the draws)
        uint32_t lastMotion; // + 0x04: the motion last given to the main character's model (-1 none)
        uint32_t lastMotion2; // + 0x08: the motion last given to the second motion model at 0x1EA3B30 (-1 none)
        uint32_t motion; // + 0x0C: the motion wanted for the main character (0 idle; 0x24..0x26 Toan's and Ungaga's attacks, 0xd Goro's, 0xb Jinn's and Ruby's)
        uint32_t attackRunning; // + 0x10: 1 while an attack runs
        uint32_t attackKind; // + 0x14: the running attack's kind (its motion number)
        uint32_t buttonReleased; // + 0x18: 1 once the attack button is no longer held during the attack
        uint32_t attackScale; // + 0x1C: the attack's scale (float bits; 1.0 at start, grows while charging)
        uint32_t hitRecover; // + 0x20: frames left of the recovery after a hit (160 on a hit, counted down in MoveChara)
        uint32_t attackGuard; // + 0x24: frames left of the attack's protection from damage (counted down; BtCheckDamageProc skips damage while above 0)
        uint32_t effectState; // + 0x28: the attack's effect state (only ever cleared at an attack's end)
        uint8_t gap02C[0x4];
        uint32_t jumpVelX; // + 0x30: Toan's jump velocity x (float bits; added to the position)
        uint32_t jumpVelY; // + 0x34: Toan's jump velocity y (float bits; lowered by gravity each frame)
        uint32_t jumpVelZ; // + 0x38: Toan's jump velocity z (float bits)
        uint8_t gap03C[0x4];
        uint32_t jumping; // + 0x40: 1 while Toan's jump moves the character
        uint32_t groundGap; // + 0x44: the character's height above the ground when landing (float bits)
        uint32_t gauge; // + 0x48: the attack gauge (float bits; 100.0 full, spent by attacks, refilled by motionDrive; Ozumond's hits counter)
        uint32_t gaugeFullBlink; // + 0x4C: frames the full gauge blinks (10 when it fills, counted down)
        uint8_t gap050[0x4];
        uint32_t shadowOn; // + 0x54: 1 when the main character's shadow is drawn
        uint32_t weaponDrawn; // + 0x58: 1 when the player's weapon model is drawn (set by _USER_WEAPON_DRAW)
        uint32_t effectStarted; // + 0x5C: 1 once the attack's charge effect has started (cleared at an attack's start)
        uint32_t word60; // + 0x60: used by GameInit, MoveChara, ResetStatusInfo (5 in MoveChara's action kind 9, 0 each move frame)
        uint16_t padOn; // + 0x64: 1 when the pad controls the character, 0 while an attack or event holds it
        uint16_t half66; // + 0x66: used by GameInit, ResetStatusInfo (set to 1 by both)
        uint32_t pushed; // + 0x68: 1 while MoveChara's push moves the character, which holds the automatic camera off
        uint32_t word6C; // + 0x6C: used by GameInit, MoveChara, ResetStatusInfo, motionDrive (1 beside the save's word +0x8B0C at one MoveChara step, 0 at its end; motionDrive calls the camera's virtual while it is 0)
        uint32_t attackProtect; // + 0x70: 1 while the attack's protection (word24) is held
        uint8_t gap074[0xC];
        uint32_t tipX; // + 0x80: the weapon tip's x (float bits)
        uint32_t tipY; // + 0x84: the weapon tip's y (float bits)
        uint32_t tipZ; // + 0x88: the weapon tip's z (float bits)
        uint8_t gap08C[0x4];
        uint16_t floorAttrB; // + 0x90: a half taken from the floor's collision result at +0x362
        uint16_t floorAttrA; // + 0x92: a half taken from the floor's collision result at +0x360 (10 blocks the quick character change for one character)
        uint16_t inHealZone; // + 0x94: 1 while the player stands in a heal zone or healing water
        uint8_t gap096[0x2];
        uint32_t frozen; // + 0x98: 1 while the status error 4 holds the character still
        uint32_t keepAnimated; // + 0x9C: 1 in the escape: the character keeps animating
        uint32_t weaponEffectKind; // + 0xA0: the weapon's effect variant (0..2), chosen by its weapon number
        uint32_t ozumondPending; // + 0xA4: 1 while Ozumond's attack is pending (halves the gauge's refill)
        uint32_t wordA8; // + 0xA8: used by CheckDmg, Step (-1 at the start of the monsters' frame, set in CheckDmg from a hit value)
        uint8_t gap0AC[0x8];
        uint32_t moveX; // + 0xB4: the character's move x this frame (float bits, the stick turned by the camera)
        uint32_t moveZ; // + 0xB8: the character's move z this frame (float bits)
        uint32_t moveDist; // + 0xBC: the distance moved this frame (float bits)
        uint32_t dirX; // + 0xC0: the move direction's x (float bits; a vector x, 0, z, 1)
        uint32_t dirY; // + 0xC4: the move direction's y (0)
        uint32_t dirZ; // + 0xC8: the move direction's z (float bits)
        uint32_t dirW; // + 0xCC: the move direction's w (1.0f)
        uint32_t scriptVecX; // + 0xD0: x of the vector _GET_MOVE_VEC gives the script (float bits; never written in the decompiled code)
        uint32_t scriptVecY; // + 0xD4: y of the vector _GET_MOVE_VEC gives the script (float bits)
        uint32_t scriptVecZ; // + 0xD8: z of the vector _GET_MOVE_VEC gives the script (float bits)
        uint8_t gap0DC[0x4];
        uint32_t sinceAttack; // + 0xE0: frames since the last attack ended (0..3600; 3600 when _GUARD_SEARCH finds the player facing its point)
        uint32_t charaChanged; // + 0xE4: 1 after a character change until MoveChara ends it (it gives 160 frames of protection and a flash)
        uint32_t comboWindow; // + 0xE8: 1 while the attack's motion is in its last frame, when the next combo hit is taken
        uint8_t gap0EC[0x4];
        uint32_t comboQueued; // + 0xF0: 1 when the next combo hit is queued
        uint32_t attackFacing; // + 0xF4: the attack's facing angle (float bits)
        uint32_t comboTimer; // + 0xF8: frames since the last hit's input (counted up to 10 in motionDrive)
        uint8_t gap0FC[0x4];
        uint32_t lungeX; // + 0x100: the attack's lunge direction x (float bits)
        uint32_t lungeY; // + 0x104: the attack's lunge direction y (float bits)
        uint32_t lungeZ; // + 0x108: the attack's lunge direction z (float bits)
        uint32_t lungeW; // + 0x10C: the attack's lunge direction w (float bits)
        uint32_t lungeSpeed; // + 0x110: the attack's lunge speed (float bits)
        uint32_t lungeDecay; // + 0x114: the lunge speed taken off each frame (float bits)
        uint32_t shakeAmount; // + 0x118: Goro's hit shake amplitude (float bits; 8.0 or 2.0, lessened each frame)
        uint32_t shakeDecay; // + 0x11C: the shake amplitude's loss per frame (float bits)
        uint32_t shakeOffset; // + 0x120: the shake offset added to the camera (float bits)
        uint32_t shakeFrames; // + 0x124: frames of the shake left (30 or 20)
        uint32_t camFastFrames; // + 0x128: frames left of the camera's fast speed (32.0 while above 0; counted down in motionDrive)
        uint8_t gap12C[0x18];
        uint16_t hurtFrames; // + 0x144: frames of the hurt shake left (15 on a hit, counted down)
        uint16_t hurtShake; // + 0x146: the hurt shake's offset of the status display (a random value)
        uint16_t bombWait; // + 0x148: frames of wait after the bomb set (30; counted down)
        uint16_t gaugeGainBlock; // + 0x14A: 1 when an attack blocks the gauge's next refill
        uint16_t attackCooldown; // + 0x14C: frames before the next attack may start (20 after one; counted down)
        uint8_t gap14E[0x2];
    };
    static_assert(sizeof(BtActStatus) == 0x150);
    static_assert(offsetof(BtActStatus, charaOn) == 0x0);
    static_assert(offsetof(BtActStatus, lastMotion) == 0x4);
    static_assert(offsetof(BtActStatus, lastMotion2) == 0x8);
    static_assert(offsetof(BtActStatus, motion) == 0xC);
    static_assert(offsetof(BtActStatus, attackRunning) == 0x10);
    static_assert(offsetof(BtActStatus, attackKind) == 0x14);
    static_assert(offsetof(BtActStatus, buttonReleased) == 0x18);
    static_assert(offsetof(BtActStatus, attackScale) == 0x1C);
    static_assert(offsetof(BtActStatus, hitRecover) == 0x20);
    static_assert(offsetof(BtActStatus, attackGuard) == 0x24);
    static_assert(offsetof(BtActStatus, effectState) == 0x28);
    static_assert(offsetof(BtActStatus, jumpVelX) == 0x30);
    static_assert(offsetof(BtActStatus, jumpVelY) == 0x34);
    static_assert(offsetof(BtActStatus, jumpVelZ) == 0x38);
    static_assert(offsetof(BtActStatus, jumping) == 0x40);
    static_assert(offsetof(BtActStatus, groundGap) == 0x44);
    static_assert(offsetof(BtActStatus, gauge) == 0x48);
    static_assert(offsetof(BtActStatus, gaugeFullBlink) == 0x4C);
    static_assert(offsetof(BtActStatus, shadowOn) == 0x54);
    static_assert(offsetof(BtActStatus, weaponDrawn) == 0x58);
    static_assert(offsetof(BtActStatus, effectStarted) == 0x5C);
    static_assert(offsetof(BtActStatus, word60) == 0x60);
    static_assert(offsetof(BtActStatus, padOn) == 0x64);
    static_assert(offsetof(BtActStatus, half66) == 0x66);
    static_assert(offsetof(BtActStatus, pushed) == 0x68);
    static_assert(offsetof(BtActStatus, word6C) == 0x6C);
    static_assert(offsetof(BtActStatus, attackProtect) == 0x70);
    static_assert(offsetof(BtActStatus, tipX) == 0x80);
    static_assert(offsetof(BtActStatus, tipY) == 0x84);
    static_assert(offsetof(BtActStatus, tipZ) == 0x88);
    static_assert(offsetof(BtActStatus, floorAttrB) == 0x90);
    static_assert(offsetof(BtActStatus, floorAttrA) == 0x92);
    static_assert(offsetof(BtActStatus, inHealZone) == 0x94);
    static_assert(offsetof(BtActStatus, frozen) == 0x98);
    static_assert(offsetof(BtActStatus, keepAnimated) == 0x9C);
    static_assert(offsetof(BtActStatus, weaponEffectKind) == 0xA0);
    static_assert(offsetof(BtActStatus, ozumondPending) == 0xA4);
    static_assert(offsetof(BtActStatus, wordA8) == 0xA8);
    static_assert(offsetof(BtActStatus, moveX) == 0xB4);
    static_assert(offsetof(BtActStatus, moveZ) == 0xB8);
    static_assert(offsetof(BtActStatus, moveDist) == 0xBC);
    static_assert(offsetof(BtActStatus, dirX) == 0xC0);
    static_assert(offsetof(BtActStatus, dirY) == 0xC4);
    static_assert(offsetof(BtActStatus, dirZ) == 0xC8);
    static_assert(offsetof(BtActStatus, dirW) == 0xCC);
    static_assert(offsetof(BtActStatus, scriptVecX) == 0xD0);
    static_assert(offsetof(BtActStatus, scriptVecY) == 0xD4);
    static_assert(offsetof(BtActStatus, scriptVecZ) == 0xD8);
    static_assert(offsetof(BtActStatus, sinceAttack) == 0xE0);
    static_assert(offsetof(BtActStatus, charaChanged) == 0xE4);
    static_assert(offsetof(BtActStatus, comboWindow) == 0xE8);
    static_assert(offsetof(BtActStatus, comboQueued) == 0xF0);
    static_assert(offsetof(BtActStatus, attackFacing) == 0xF4);
    static_assert(offsetof(BtActStatus, comboTimer) == 0xF8);
    static_assert(offsetof(BtActStatus, lungeX) == 0x100);
    static_assert(offsetof(BtActStatus, lungeY) == 0x104);
    static_assert(offsetof(BtActStatus, lungeZ) == 0x108);
    static_assert(offsetof(BtActStatus, lungeW) == 0x10C);
    static_assert(offsetof(BtActStatus, lungeSpeed) == 0x110);
    static_assert(offsetof(BtActStatus, lungeDecay) == 0x114);
    static_assert(offsetof(BtActStatus, shakeAmount) == 0x118);
    static_assert(offsetof(BtActStatus, shakeDecay) == 0x11C);
    static_assert(offsetof(BtActStatus, shakeOffset) == 0x120);
    static_assert(offsetof(BtActStatus, shakeFrames) == 0x124);
    static_assert(offsetof(BtActStatus, camFastFrames) == 0x128);
    static_assert(offsetof(BtActStatus, hurtFrames) == 0x144);
    static_assert(offsetof(BtActStatus, hurtShake) == 0x146);
    static_assert(offsetof(BtActStatus, bombWait) == 0x148);
    static_assert(offsetof(BtActStatus, gaugeGainBlock) == 0x14A);
    static_assert(offsetof(BtActStatus, attackCooldown) == 0x14C);
    // BtActStatus by its fields, each looked up on its own: an object across a native region's end (above).
    struct BtActStatusFields
    {
        uint32_t &charaOn;
        uint32_t &lastMotion;
        uint32_t &lastMotion2;
        uint32_t &motion;
        uint32_t &attackRunning;
        uint32_t &attackKind;
        uint32_t &buttonReleased;
        uint32_t &attackScale;
        uint32_t &hitRecover;
        uint32_t &attackGuard;
        uint32_t &effectState;
        uint32_t &jumpVelX;
        uint32_t &jumpVelY;
        uint32_t &jumpVelZ;
        uint32_t &jumping;
        uint32_t &groundGap;
        uint32_t &gauge;
        uint32_t &gaugeFullBlink;
        uint32_t &shadowOn;
        uint32_t &weaponDrawn;
        uint32_t &effectStarted;
        uint32_t &word60;
        uint16_t &padOn;
        uint16_t &half66;
        uint32_t &pushed;
        uint32_t &word6C;
        uint32_t &attackProtect;
        uint32_t &tipX;
        uint32_t &tipY;
        uint32_t &tipZ;
        uint16_t &floorAttrB;
        uint16_t &floorAttrA;
        uint16_t &inHealZone;
        uint32_t &frozen;
        uint32_t &keepAnimated;
        uint32_t &weaponEffectKind;
        uint32_t &ozumondPending;
        uint32_t &wordA8;
        uint32_t &moveX;
        uint32_t &moveZ;
        uint32_t &moveDist;
        uint32_t &dirX;
        uint32_t &dirY;
        uint32_t &dirZ;
        uint32_t &dirW;
        uint32_t &scriptVecX;
        uint32_t &scriptVecY;
        uint32_t &scriptVecZ;
        uint32_t &sinceAttack;
        uint32_t &charaChanged;
        uint32_t &comboWindow;
        uint32_t &comboQueued;
        uint32_t &attackFacing;
        uint32_t &comboTimer;
        uint32_t &lungeX;
        uint32_t &lungeY;
        uint32_t &lungeZ;
        uint32_t &lungeW;
        uint32_t &lungeSpeed;
        uint32_t &lungeDecay;
        uint32_t &shakeAmount;
        uint32_t &shakeDecay;
        uint32_t &shakeOffset;
        uint32_t &shakeFrames;
        uint32_t &camFastFrames;
        uint16_t &hurtFrames;
        uint16_t &hurtShake;
        uint16_t &bombWait;
        uint16_t &gaugeGainBlock;
        uint16_t &attackCooldown;
    };
    // the dungeon's single battle and action state: the attacks, their gauge and combo, the motions asked, the move
    constexpr uint32_t kBtActStatus = 0x1DC4480;
    inline BtActStatusFields btActStatus(uint8_t *ram)
    {
        const uint32_t o = kBtActStatus;
        if (uint8_t *p = viewWhole(ram, o, sizeof(BtActStatus)))
            return {*reinterpret_cast<uint32_t *>(p + 0x0), *reinterpret_cast<uint32_t *>(p + 0x4), *reinterpret_cast<uint32_t *>(p + 0x8), *reinterpret_cast<uint32_t *>(p + 0xC), *reinterpret_cast<uint32_t *>(p + 0x10), *reinterpret_cast<uint32_t *>(p + 0x14), *reinterpret_cast<uint32_t *>(p + 0x18), *reinterpret_cast<uint32_t *>(p + 0x1C), *reinterpret_cast<uint32_t *>(p + 0x20), *reinterpret_cast<uint32_t *>(p + 0x24), *reinterpret_cast<uint32_t *>(p + 0x28), *reinterpret_cast<uint32_t *>(p + 0x30), *reinterpret_cast<uint32_t *>(p + 0x34), *reinterpret_cast<uint32_t *>(p + 0x38), *reinterpret_cast<uint32_t *>(p + 0x40), *reinterpret_cast<uint32_t *>(p + 0x44), *reinterpret_cast<uint32_t *>(p + 0x48), *reinterpret_cast<uint32_t *>(p + 0x4C), *reinterpret_cast<uint32_t *>(p + 0x54), *reinterpret_cast<uint32_t *>(p + 0x58), *reinterpret_cast<uint32_t *>(p + 0x5C), *reinterpret_cast<uint32_t *>(p + 0x60), *reinterpret_cast<uint16_t *>(p + 0x64), *reinterpret_cast<uint16_t *>(p + 0x66), *reinterpret_cast<uint32_t *>(p + 0x68), *reinterpret_cast<uint32_t *>(p + 0x6C), *reinterpret_cast<uint32_t *>(p + 0x70), *reinterpret_cast<uint32_t *>(p + 0x80), *reinterpret_cast<uint32_t *>(p + 0x84), *reinterpret_cast<uint32_t *>(p + 0x88), *reinterpret_cast<uint16_t *>(p + 0x90), *reinterpret_cast<uint16_t *>(p + 0x92), *reinterpret_cast<uint16_t *>(p + 0x94), *reinterpret_cast<uint32_t *>(p + 0x98), *reinterpret_cast<uint32_t *>(p + 0x9C), *reinterpret_cast<uint32_t *>(p + 0xA0), *reinterpret_cast<uint32_t *>(p + 0xA4), *reinterpret_cast<uint32_t *>(p + 0xA8), *reinterpret_cast<uint32_t *>(p + 0xB4), *reinterpret_cast<uint32_t *>(p + 0xB8), *reinterpret_cast<uint32_t *>(p + 0xBC), *reinterpret_cast<uint32_t *>(p + 0xC0), *reinterpret_cast<uint32_t *>(p + 0xC4), *reinterpret_cast<uint32_t *>(p + 0xC8), *reinterpret_cast<uint32_t *>(p + 0xCC), *reinterpret_cast<uint32_t *>(p + 0xD0), *reinterpret_cast<uint32_t *>(p + 0xD4), *reinterpret_cast<uint32_t *>(p + 0xD8), *reinterpret_cast<uint32_t *>(p + 0xE0), *reinterpret_cast<uint32_t *>(p + 0xE4), *reinterpret_cast<uint32_t *>(p + 0xE8), *reinterpret_cast<uint32_t *>(p + 0xF0), *reinterpret_cast<uint32_t *>(p + 0xF4), *reinterpret_cast<uint32_t *>(p + 0xF8), *reinterpret_cast<uint32_t *>(p + 0x100), *reinterpret_cast<uint32_t *>(p + 0x104), *reinterpret_cast<uint32_t *>(p + 0x108), *reinterpret_cast<uint32_t *>(p + 0x10C), *reinterpret_cast<uint32_t *>(p + 0x110), *reinterpret_cast<uint32_t *>(p + 0x114), *reinterpret_cast<uint32_t *>(p + 0x118), *reinterpret_cast<uint32_t *>(p + 0x11C), *reinterpret_cast<uint32_t *>(p + 0x120), *reinterpret_cast<uint32_t *>(p + 0x124), *reinterpret_cast<uint32_t *>(p + 0x128), *reinterpret_cast<uint16_t *>(p + 0x144), *reinterpret_cast<uint16_t *>(p + 0x146), *reinterpret_cast<uint16_t *>(p + 0x148), *reinterpret_cast<uint16_t *>(p + 0x14A), *reinterpret_cast<uint16_t *>(p + 0x14C)};
        return {*Ptr<uint32_t>{ram, o + 0x0}, *Ptr<uint32_t>{ram, o + 0x4}, *Ptr<uint32_t>{ram, o + 0x8}, *Ptr<uint32_t>{ram, o + 0xC}, *Ptr<uint32_t>{ram, o + 0x10}, *Ptr<uint32_t>{ram, o + 0x14}, *Ptr<uint32_t>{ram, o + 0x18}, *Ptr<uint32_t>{ram, o + 0x1C}, *Ptr<uint32_t>{ram, o + 0x20}, *Ptr<uint32_t>{ram, o + 0x24}, *Ptr<uint32_t>{ram, o + 0x28}, *Ptr<uint32_t>{ram, o + 0x30}, *Ptr<uint32_t>{ram, o + 0x34}, *Ptr<uint32_t>{ram, o + 0x38}, *Ptr<uint32_t>{ram, o + 0x40}, *Ptr<uint32_t>{ram, o + 0x44}, *Ptr<uint32_t>{ram, o + 0x48}, *Ptr<uint32_t>{ram, o + 0x4C}, *Ptr<uint32_t>{ram, o + 0x54}, *Ptr<uint32_t>{ram, o + 0x58}, *Ptr<uint32_t>{ram, o + 0x5C}, *Ptr<uint32_t>{ram, o + 0x60}, *Ptr<uint16_t>{ram, o + 0x64}, *Ptr<uint16_t>{ram, o + 0x66}, *Ptr<uint32_t>{ram, o + 0x68}, *Ptr<uint32_t>{ram, o + 0x6C}, *Ptr<uint32_t>{ram, o + 0x70}, *Ptr<uint32_t>{ram, o + 0x80}, *Ptr<uint32_t>{ram, o + 0x84}, *Ptr<uint32_t>{ram, o + 0x88}, *Ptr<uint16_t>{ram, o + 0x90}, *Ptr<uint16_t>{ram, o + 0x92}, *Ptr<uint16_t>{ram, o + 0x94}, *Ptr<uint32_t>{ram, o + 0x98}, *Ptr<uint32_t>{ram, o + 0x9C}, *Ptr<uint32_t>{ram, o + 0xA0}, *Ptr<uint32_t>{ram, o + 0xA4}, *Ptr<uint32_t>{ram, o + 0xA8}, *Ptr<uint32_t>{ram, o + 0xB4}, *Ptr<uint32_t>{ram, o + 0xB8}, *Ptr<uint32_t>{ram, o + 0xBC}, *Ptr<uint32_t>{ram, o + 0xC0}, *Ptr<uint32_t>{ram, o + 0xC4}, *Ptr<uint32_t>{ram, o + 0xC8}, *Ptr<uint32_t>{ram, o + 0xCC}, *Ptr<uint32_t>{ram, o + 0xD0}, *Ptr<uint32_t>{ram, o + 0xD4}, *Ptr<uint32_t>{ram, o + 0xD8}, *Ptr<uint32_t>{ram, o + 0xE0}, *Ptr<uint32_t>{ram, o + 0xE4}, *Ptr<uint32_t>{ram, o + 0xE8}, *Ptr<uint32_t>{ram, o + 0xF0}, *Ptr<uint32_t>{ram, o + 0xF4}, *Ptr<uint32_t>{ram, o + 0xF8}, *Ptr<uint32_t>{ram, o + 0x100}, *Ptr<uint32_t>{ram, o + 0x104}, *Ptr<uint32_t>{ram, o + 0x108}, *Ptr<uint32_t>{ram, o + 0x10C}, *Ptr<uint32_t>{ram, o + 0x110}, *Ptr<uint32_t>{ram, o + 0x114}, *Ptr<uint32_t>{ram, o + 0x118}, *Ptr<uint32_t>{ram, o + 0x11C}, *Ptr<uint32_t>{ram, o + 0x120}, *Ptr<uint32_t>{ram, o + 0x124}, *Ptr<uint32_t>{ram, o + 0x128}, *Ptr<uint16_t>{ram, o + 0x144}, *Ptr<uint16_t>{ram, o + 0x146}, *Ptr<uint16_t>{ram, o + 0x148}, *Ptr<uint16_t>{ram, o + 0x14A}, *Ptr<uint16_t>{ram, o + 0x14C}};
    }
    // </view BtActStatus>

    // <view MenuAtoraSel>
    // The Atla (georama parts) menu's state (MenuAtoraSel, 0x1DA80D0..0x1DA827C in .bss; src/atoramenu.cpp, atoratex.cpp, atoratip.cpp, optionmenu.cpp, saveusers.cpp, seiton.cpp), with the personal board embedded at 0x1DA80E4: a typed view.
    struct MenuAtoraSel
    {
        uint32_t page; // + 0x00: the page (0 the parts board, 1 the tips)
        uint32_t mode; // + 0x04: the menu's mode (InitMenuAtora1's first argument; 1 changes the choice's step)
        uint32_t town; // + 0x08: the town (InitMenuAtora1's second argument)
        uint16_t village; // + 0x0C: the village (half)
        uint16_t part; // + 0x0E: the cursor's part within the village (half)
        uint32_t listY; // + 0x10: the parts list's y (eased toward 146 - 130 x the part)
        uint8_t gap014[0x4];
        uint32_t boardKind; // + 0x18: the personal board's kind (board + 4; passed to PersonalRetMax)
        uint32_t boardPage; // + 0x1C: the personal board's page (1 when the tips page opens)
        uint32_t row; // + 0x20: the tips page's cursor (the personal board's cursor, 5 to a row)
        uint32_t boardListY; // + 0x24: the personal board's list y (float bits, eased toward 127 - 40 x the scroll row)
        uint8_t gap028[0x4];
        uint32_t boardScroll; // + 0x2C: the personal board's first visible row
        uint8_t gap030[0x10];
        uint32_t tipList; // + 0x40: the tips' list (a pointer to halves, one tip number per row, -1 none; the sort's list)
        uint8_t gap044[0x13A];
        uint16_t choicePart; // + 0x17E: the part last chosen on the board (half; written, never read)
        uint32_t vibeX; // + 0x180: the board's object's x (float bits, eased)
        uint32_t vibeY; // + 0x184: the board's object's y (float bits, eased)
        uint32_t vibeSpriteX; // + 0x188: the board's object's picture x in its texture (0x40, 0x60 or 0x80)
        uint32_t step; // + 0x18C: the menu's step
        uint32_t frames; // + 0x190: frames since the step began (counted in DrawMenuAtoraSelect)
        uint16_t plateAlpha; // + 0x194: the parts' alpha (0..0x80, by the step; half)
        uint8_t gap196[0x2];
        uint16_t eventPart; // + 0x198: the part to open on with the event flag (half; read by InitMenuAtora1)
        uint16_t eventFlag; // + 0x19A: the Atla event flag (half; Get/SetMenuAtraEventFlag)
        uint8_t gap19C[0x8];
        uint32_t savedMesBuff; // + 0x1A4: the message window's buffer before the menu (restored by ExitAtoraSelect)
        uint8_t gap1A8[0x4];
    };
    static_assert(sizeof(MenuAtoraSel) == 0x1AC);
    static_assert(offsetof(MenuAtoraSel, page) == 0x0);
    static_assert(offsetof(MenuAtoraSel, mode) == 0x4);
    static_assert(offsetof(MenuAtoraSel, town) == 0x8);
    static_assert(offsetof(MenuAtoraSel, village) == 0xC);
    static_assert(offsetof(MenuAtoraSel, part) == 0xE);
    static_assert(offsetof(MenuAtoraSel, listY) == 0x10);
    static_assert(offsetof(MenuAtoraSel, boardKind) == 0x18);
    static_assert(offsetof(MenuAtoraSel, boardPage) == 0x1C);
    static_assert(offsetof(MenuAtoraSel, row) == 0x20);
    static_assert(offsetof(MenuAtoraSel, boardListY) == 0x24);
    static_assert(offsetof(MenuAtoraSel, boardScroll) == 0x2C);
    static_assert(offsetof(MenuAtoraSel, tipList) == 0x40);
    static_assert(offsetof(MenuAtoraSel, choicePart) == 0x17E);
    static_assert(offsetof(MenuAtoraSel, vibeX) == 0x180);
    static_assert(offsetof(MenuAtoraSel, vibeY) == 0x184);
    static_assert(offsetof(MenuAtoraSel, vibeSpriteX) == 0x188);
    static_assert(offsetof(MenuAtoraSel, step) == 0x18C);
    static_assert(offsetof(MenuAtoraSel, frames) == 0x190);
    static_assert(offsetof(MenuAtoraSel, plateAlpha) == 0x194);
    static_assert(offsetof(MenuAtoraSel, eventPart) == 0x198);
    static_assert(offsetof(MenuAtoraSel, eventFlag) == 0x19A);
    static_assert(offsetof(MenuAtoraSel, savedMesBuff) == 0x1A4);
    // the Atla menu (the town's parts menu opened from the town's and the main menu)
    constexpr uint32_t kMenuAtoraSel = 0x1DA80D0;
    inline MenuAtoraSel &menuAtoraSel(uint8_t *ram) { return *Ptr<MenuAtoraSel>{ram, kMenuAtoraSel}; }
    // </view MenuAtoraSel>

    // <view DEnterMenu>
    // The dungeon entry menu's state (DEnterMenu, 0x1DA8B80..0x1DA8D2C in .bss; src/dunenter.cpp): a typed view.
    struct DEnterMenu
    {
        uint8_t dungeon; // + 0x00: the dungeon (InitDunEnterMenu's second argument; selects the name strip)
        uint8_t top; // + 0x01: the floor list's first visible row
        uint8_t cursor; // + 0x02: the cursor's floor
        uint8_t lastFloor; // + 0x03: the last floor reached (InitDunEnterMenu's third argument; negative none)
        uint32_t listY; // + 0x04: the floor list's y (float bits, eased toward 118 - 40 x the top row)
        uint32_t thumbY; // + 0x08: the scroll bar thumb's y (float bits, eased toward 122 + 108 x top / floors)
        uint8_t loaded; // + 0x0C: 0 until the menu's textures are loaded (the draw shows a black box until then)
        uint8_t textureBlock; // + 0x0D: the menu's texture block number (InitDunEnterMenu's first argument)
        uint8_t shown; // + 0x0E: set to 1 by InitDunEnterMenu (never read)
        uint8_t floors; // + 0x0F: the number of floors on the list (the last floor reached + 1, within the dungeon's floors; 1 when none)
        uint8_t picked; // + 0x10: the floor picked (the menu's result; DunEnterMenuLoop returns it)
        uint8_t gap011[0x193];
        uint16_t mode; // + 0x1A4: the menu's mode (0 idle, 1 opening, 2 closing, 3 opening on the last floor; half)
        uint8_t gap1A6[0x2];
        uint32_t frame; // + 0x1A8: frames in the opening or closing mode
    };
    static_assert(sizeof(DEnterMenu) == 0x1AC);
    static_assert(offsetof(DEnterMenu, dungeon) == 0x0);
    static_assert(offsetof(DEnterMenu, top) == 0x1);
    static_assert(offsetof(DEnterMenu, cursor) == 0x2);
    static_assert(offsetof(DEnterMenu, lastFloor) == 0x3);
    static_assert(offsetof(DEnterMenu, listY) == 0x4);
    static_assert(offsetof(DEnterMenu, thumbY) == 0x8);
    static_assert(offsetof(DEnterMenu, loaded) == 0xC);
    static_assert(offsetof(DEnterMenu, textureBlock) == 0xD);
    static_assert(offsetof(DEnterMenu, shown) == 0xE);
    static_assert(offsetof(DEnterMenu, floors) == 0xF);
    static_assert(offsetof(DEnterMenu, picked) == 0x10);
    static_assert(offsetof(DEnterMenu, mode) == 0x1A4);
    static_assert(offsetof(DEnterMenu, frame) == 0x1A8);
    // the dungeon entry menu (the floor list shown on entering a dungeon)
    constexpr uint32_t kDEnterMenu = 0x1DA8B80;
    inline DEnterMenu &dEnterMenu(uint8_t *ram) { return *Ptr<DEnterMenu>{ram, kDEnterMenu}; }
    // </view DEnterMenu>

    // <view OptionMenu>
    // The options screen's state (OptionMenu, 0x1DA8A40..0x1DA8AC8 in .bss; src/optionmenu.cpp, savemenu.cpp, saveusers.cpp), its twelve rows' values at + 0x24 (the backup copy at + 0x54 is reached by index only): a typed view.
    struct OptionMenu
    {
        uint32_t helpOff; // + 0x00: the help window off (InitMenuOption's first argument; 0 also sets the pad's repeat and menu mode)
        uint8_t gap004[0x8];
        uint32_t cursor; // + 0x0C: the cursor (tens the row 1..12, units the choice)
        uint32_t mode; // + 0x10: the screen's mode (0 keys, 1 opening, 2 leaving)
        uint32_t timer; // + 0x14: frames in the opening or leaving mode
        uint32_t cursorX; // + 0x18: the cursor box's x (float bits, eased)
        uint32_t cursorY; // + 0x1C: the cursor box's y (float bits, eased)
        uint32_t tableX; // + 0x20: the options table's x (float bits, eased toward 136 or -424 by the cursor's column)
        uint32_t menuCursorFlag; // + 0x24: row 1's value: the save's menu cursor flag (0 keeps the menus' cursors, else they are reset)
        uint32_t vibration; // + 0x28: row 2's value: the config's + 0x1C (CGamePad::VibrationEnable is given it being 0 or less)
        uint32_t messageSpeed; // + 0x2C: row 3's value: the config's + 0x10 (picks the message speed, EdInitMesParam)
        uint32_t soundMode; // + 0x30: row 4's value: the config's + 0x14 (CSound::SetStereoMode's flag is set when it is 0)
        uint32_t clockOption; // + 0x34: row 5's value: the config's + 0x8 (the town's clock is drawn when it is 0 or less)
        uint32_t daySpeed; // + 0x38: row 6's value: the config's + 0xC (the town's day speed is halved when it is 0)
        uint32_t minimapMode; // + 0x3C: row 7's value: the dungeon status's + 0x433C (3 no minimap; InitOptionFlag sets 1)
        uint32_t damageNumbersB; // + 0x40: row 8's value: the config's + 0x28 (CHitValue::Draw skips one kind of damage number when it is 1)
        uint32_t damageNumbersA; // + 0x44: row 9's value: the config's + 0x24 (CHitValue::Draw skips the hits whose + 0x48 is 2 when it is 1)
        uint32_t targetLife; // + 0x48: row 10's value: the config's + 0x2C (DrawTargetLife draws the life bar when it is 0)
        uint32_t monsterNames; // + 0x4C: row 11's value: the config's + 0x20 (MonsterNameDraw draws the names when it is 0)
        uint32_t depthOfField; // + 0x50: row 12's value: the config's + 0x18 (the town's EdDrawDOF gets 1 when it is not 0, else 2)
        uint8_t gap054[0x30];
        uint16_t loaded; // + 0x84: 1 once the screen's textures are loaded (half)
        uint16_t textureBlock; // + 0x86: the screen's texture block number (InitMenuOption's second argument; half)
    };
    static_assert(sizeof(OptionMenu) == 0x88);
    static_assert(offsetof(OptionMenu, helpOff) == 0x0);
    static_assert(offsetof(OptionMenu, cursor) == 0xC);
    static_assert(offsetof(OptionMenu, mode) == 0x10);
    static_assert(offsetof(OptionMenu, timer) == 0x14);
    static_assert(offsetof(OptionMenu, cursorX) == 0x18);
    static_assert(offsetof(OptionMenu, cursorY) == 0x1C);
    static_assert(offsetof(OptionMenu, tableX) == 0x20);
    static_assert(offsetof(OptionMenu, menuCursorFlag) == 0x24);
    static_assert(offsetof(OptionMenu, vibration) == 0x28);
    static_assert(offsetof(OptionMenu, messageSpeed) == 0x2C);
    static_assert(offsetof(OptionMenu, soundMode) == 0x30);
    static_assert(offsetof(OptionMenu, clockOption) == 0x34);
    static_assert(offsetof(OptionMenu, daySpeed) == 0x38);
    static_assert(offsetof(OptionMenu, minimapMode) == 0x3C);
    static_assert(offsetof(OptionMenu, damageNumbersB) == 0x40);
    static_assert(offsetof(OptionMenu, damageNumbersA) == 0x44);
    static_assert(offsetof(OptionMenu, targetLife) == 0x48);
    static_assert(offsetof(OptionMenu, monsterNames) == 0x4C);
    static_assert(offsetof(OptionMenu, depthOfField) == 0x50);
    static_assert(offsetof(OptionMenu, loaded) == 0x84);
    static_assert(offsetof(OptionMenu, textureBlock) == 0x86);
    // the options screen (the main menu's options)
    constexpr uint32_t kOptionMenu = 0x1DA8A40;
    inline OptionMenu &optionMenu(uint8_t *ram) { return *Ptr<OptionMenu>{ram, kOptionMenu}; }
    // </view OptionMenu>

    // <view ManualMenu>
    // The in-game manual's state (ManualMenu, 0x1DAA870..0x1DAA8A4 in .bss; src/menumanual.cpp, saveusers.cpp): a typed view.
    struct ManualMenu
    {
        uint16_t textureBlock0; // + 0x00: the manual's first texture block (half; the frame, loaded by SetManualMsgBuffer)
        uint16_t textureBlock1; // + 0x02: the manual's second texture block (half; ManualImgEnter enters the page's images in it)
        uint16_t textureBlock2; // + 0x04: the manual's third texture block (half; ManualImgEnter enters the page's images in it)
        uint16_t loaded; // + 0x06: 1 once the manual's file and texture are loaded (half; set by SetManualMsgBuffer)
        uint16_t imagesEntered; // + 0x08: 1 once the page's images are entered, 0 while they load (half; ManualImgLoad clears it)
        uint8_t gap00A[0x2];
        uint16_t step; // + 0x0C: the manual's step (half; 0 buffer, 1 exit, 2 contents, 3 images entering, 4 page, 5 wait)
        uint8_t gap00E[0x2];
        uint32_t part; // + 0x10: the manual's part
        uint32_t page; // + 0x14: the manual's page within the part
        uint8_t gap018[0x4];
        uint32_t imageX; // + 0x1C: the page images' x (eased toward -640 x the picture's index)
        uint32_t word20; // + 0x20: cleared by ManualImgLoad (used by ManualImgLoad, never read)
        uint16_t image; // + 0x24: the image number within the page (half; adds to the page's message number)
        uint16_t pictureIndex; // + 0x26: the shown picture's index among the part's pictures (half)
        uint8_t gap028[0x8];
        uint32_t readBuffer; // + 0x30: the buffer the page's images are read into (placed after the manual's file)
    };
    static_assert(sizeof(ManualMenu) == 0x34);
    static_assert(offsetof(ManualMenu, textureBlock0) == 0x0);
    static_assert(offsetof(ManualMenu, textureBlock1) == 0x2);
    static_assert(offsetof(ManualMenu, textureBlock2) == 0x4);
    static_assert(offsetof(ManualMenu, loaded) == 0x6);
    static_assert(offsetof(ManualMenu, imagesEntered) == 0x8);
    static_assert(offsetof(ManualMenu, step) == 0xC);
    static_assert(offsetof(ManualMenu, part) == 0x10);
    static_assert(offsetof(ManualMenu, page) == 0x14);
    static_assert(offsetof(ManualMenu, imageX) == 0x1C);
    static_assert(offsetof(ManualMenu, word20) == 0x20);
    static_assert(offsetof(ManualMenu, image) == 0x24);
    static_assert(offsetof(ManualMenu, pictureIndex) == 0x26);
    static_assert(offsetof(ManualMenu, readBuffer) == 0x30);
    // the in-game manual (the main menu's manual screen)
    constexpr uint32_t kManualMenu = 0x1DAA870;
    inline ManualMenu &manualMenu(uint8_t *ram) { return *Ptr<ManualMenu>{ram, kManualMenu}; }
    // </view ManualMenu>

    // <view ShopDataMove>
    // The shop's moving icon (ShopDataMove, a ShopIconMove at 0x1D90280..0x1D9038C in .bss; src/itemshop.cpp), with a copy of the item's data (248 bytes, MENU_ITEMDATA) at + 0x14: a typed view.
    struct ShopDataMove
    {
        uint8_t gap000[0x2];
        uint16_t half02; // + 0x02: only set to -1 (ShopMenuInit, ChargeShopKey, ItemShopKey2); never read
        uint16_t destSlot; // + 0x04: the slot the icon goes to (half; the bag's or the party's by the half at + 0: nonzero the bag's, 0 the party's; -1 none)
        uint16_t boardSlot; // + 0x06: the board slot the icon sets out for (half; 5 to a row, its place from it; -1 none)
        uint32_t x; // + 0x08: the icon's x (float bits, eased a quarter of the way a frame)
        uint32_t y; // + 0x0C: the icon's y (float bits, eased a quarter of the way a frame)
        uint16_t item; // + 0x10: the moving item's number (half; -1 none; below 81 it is not moved)
        uint8_t gap012[0xFA];
    };
    static_assert(sizeof(ShopDataMove) == 0x10C);
    static_assert(offsetof(ShopDataMove, half02) == 0x2);
    static_assert(offsetof(ShopDataMove, destSlot) == 0x4);
    static_assert(offsetof(ShopDataMove, boardSlot) == 0x6);
    static_assert(offsetof(ShopDataMove, x) == 0x8);
    static_assert(offsetof(ShopDataMove, y) == 0xC);
    static_assert(offsetof(ShopDataMove, item) == 0x10);
    // the shop's moving icon (an item flying between the shop's bag and the party)
    constexpr uint32_t kShopDataMove = 0x1D90280;
    inline ShopDataMove &shopDataMove(uint8_t *ram) { return *Ptr<ShopDataMove>{ram, kShopDataMove}; }
    // </view ShopDataMove>

    // <view EdMoveCharaInfo>
    // The town's player move info (EdMoveCharaInfo, 0x1D19670..0x1D19720 in .bss; src/editin.cpp, editmain.cpp, edmovechara.cpp), filled by MoveChara (the town) or MoveCharacter (an interior) for EdMoveChara, with the event's parameter block at + 0x30..0x84: a typed view.
    struct EdMoveCharaInfo
    {
        uint32_t scale; // + 0x00: a float (bits): the town's clock (editNowTime) or the interior's scale; passed as the float to EdGetEvent and EdEventPointCpPoly
        uint32_t chara; // + 0x04: the player's character (edChara in the town, interiorChara inside)
        uint32_t camera; // + 0x08: the camera EdMoveChara follows and turns with (CCameraFollow: SetFollow, SetAngle, SetHeight, SetDistance)
        uint32_t viewCamera; // + 0x0C: the second camera that takes the first one's eye and reference (CCamera::SetPos, SetRef)
        uint32_t eventLock; // + 0x10: the event lock (the town's edEventLock; 0 inside): EdMoveChara sets the key lock's bit 0 when it is not 0
        uint8_t gap014[0x4];
        uint32_t inside; // + 0x18: 1 in an interior (MoveCharacter), 0 in the town (MoveChara)
        uint32_t ground; // + 0x1C: the town's ground (CEditGround; editGround; set by MoveChara only)
        uint32_t parts; // + 0x20: the interior's parts table (96 bytes a part; set by MoveCharacter only)
        uint32_t partsNum; // + 0x24: the number of parts in the table (interiorPartsNum; set by MoveCharacter only)
        uint32_t eventHit; // + 0x28: 1 when EdGetEvent found an event point this frame (cleared each frame by EdMoveChara)
        uint8_t gap02C[0x54];
        uint32_t eventPoint; // + 0x80: the found event's point (the parameter block's pointer; MoveChara compares its name)
        uint8_t gap084[0xC];
        uint32_t eventPoints; // + 0x90: the event points' table (the town's map list + 0x23260, the interior's info + 0x2B30)
        uint32_t eventPointsNum; // + 0x94: the number of event points in the table (the interior's is 32)
        uint32_t event; // + 0x98: the event to run (RunEvent; -1 none; left by EdMoveChara)
        uint32_t systemEvent; // + 0x9C: the system event to run (RunSystemEvent; -1 none; left by EdMoveChara)
        uint32_t started; // + 0xA0: nonzero when EdMoveChara started a talk or an event this frame (read when neither event is set)
        uint32_t modeFlag; // + 0xA4: 1 when the game mode is 0x10 (set by MoveChara; EdMoveChara branches on it)
        uint32_t motionTimeB; // + 0xA8: a motion time (float bits) EdMoveChara leaves for MoveChara's CheckMotionTime (its second argument)
        uint32_t motionTimeA; // + 0xAC: a motion time (float bits) EdMoveChara leaves for MoveChara's CheckMotionTime (its first argument)
    };
    static_assert(sizeof(EdMoveCharaInfo) == 0xB0);
    static_assert(offsetof(EdMoveCharaInfo, scale) == 0x0);
    static_assert(offsetof(EdMoveCharaInfo, chara) == 0x4);
    static_assert(offsetof(EdMoveCharaInfo, camera) == 0x8);
    static_assert(offsetof(EdMoveCharaInfo, viewCamera) == 0xC);
    static_assert(offsetof(EdMoveCharaInfo, eventLock) == 0x10);
    static_assert(offsetof(EdMoveCharaInfo, inside) == 0x18);
    static_assert(offsetof(EdMoveCharaInfo, ground) == 0x1C);
    static_assert(offsetof(EdMoveCharaInfo, parts) == 0x20);
    static_assert(offsetof(EdMoveCharaInfo, partsNum) == 0x24);
    static_assert(offsetof(EdMoveCharaInfo, eventHit) == 0x28);
    static_assert(offsetof(EdMoveCharaInfo, eventPoint) == 0x80);
    static_assert(offsetof(EdMoveCharaInfo, eventPoints) == 0x90);
    static_assert(offsetof(EdMoveCharaInfo, eventPointsNum) == 0x94);
    static_assert(offsetof(EdMoveCharaInfo, event) == 0x98);
    static_assert(offsetof(EdMoveCharaInfo, systemEvent) == 0x9C);
    static_assert(offsetof(EdMoveCharaInfo, started) == 0xA0);
    static_assert(offsetof(EdMoveCharaInfo, modeFlag) == 0xA4);
    static_assert(offsetof(EdMoveCharaInfo, motionTimeB) == 0xA8);
    static_assert(offsetof(EdMoveCharaInfo, motionTimeA) == 0xAC);
    // the player move's in and out record (MoveChara fills it in the town, MoveCharacter in an interior; EdMoveChara reads it and leaves the events in it)
    constexpr uint32_t kEdMoveCharaInfo = 0x1D19670;
    inline EdMoveCharaInfo &edMoveCharaInfo(uint8_t *ram) { return *Ptr<EdMoveCharaInfo>{ram, kEdMoveCharaInfo}; }
    // </view EdMoveCharaInfo>

    // <view CDataAlloc2>
    // The data allocators CDataAlloc2<1> (16 bytes each; 40 instances in .bss: the town's, the menus', the shops', the dungeon's and the battle's model, script, message and work buffers; SetDataBuffer gives each its area, CDataAlloc2<1>::Alloc hands out 16-byte blocks from it): a typed view.
    struct CDataAlloc2
    {
        uint32_t base; // + 0x00: the area's start (SetDataBuffer)
        uint8_t gap004[0x4];
        uint32_t used; // + 0x08: the 16-byte blocks handed out so far (0 when emptied)
        uint32_t size; // + 0x0C: the area's size (SetDataBuffer)
    };
    static_assert(sizeof(CDataAlloc2) == 0x10);
    static_assert(offsetof(CDataAlloc2, base) == 0x0);
    static_assert(offsetof(CDataAlloc2, used) == 0x8);
    static_assert(offsetof(CDataAlloc2, size) == 0xC);
    // CDataAlloc2 by its fields, each looked up on its own: an object across a native region's end (above).
    struct CDataAlloc2Fields
    {
        uint32_t &base;
        uint32_t &used;
        uint32_t &size;
    };
    constexpr uint32_t kEtcDataBuffer = 0x1D3A080;
    inline CDataAlloc2 &etcDataBuffer(uint8_t *ram) { return *Ptr<CDataAlloc2>{ram, kEtcDataBuffer}; }
    constexpr uint32_t kCharaBuffer = 0x1D3A060;
    inline CDataAlloc2 &charaBuffer(uint8_t *ram) { return *Ptr<CDataAlloc2>{ram, kCharaBuffer}; }
    constexpr uint32_t kDataBuffer = 0x1D3A050;
    inline CDataAlloc2 &dataBuffer(uint8_t *ram) { return *Ptr<CDataAlloc2>{ram, kDataBuffer}; }
    constexpr uint32_t kInteriorBuffer = 0x1D3A070;
    inline CDataAlloc2 &interiorBuffer(uint8_t *ram) { return *Ptr<CDataAlloc2>{ram, kInteriorBuffer}; }
    constexpr uint32_t kShopCashBuffer2 = 0x1D900C0;
    inline CDataAlloc2 &shopCashBuffer2(uint8_t *ram) { return *Ptr<CDataAlloc2>{ram, kShopCashBuffer2}; }
    constexpr uint32_t kShopCashBuffer = 0x1D900B0;
    inline CDataAlloc2 &shopCashBuffer(uint8_t *ram) { return *Ptr<CDataAlloc2>{ram, kShopCashBuffer}; }
    constexpr uint32_t kMenuItemCashBuffer = 0x1DA8D90;
    inline CDataAlloc2 &menuItemCashBuffer(uint8_t *ram) { return *Ptr<CDataAlloc2>{ram, kMenuItemCashBuffer}; }
    constexpr uint32_t kMenuEffectCashBuffer = 0x1DAA8D0;
    inline CDataAlloc2 &menuEffectCashBuffer(uint8_t *ram) { return *Ptr<CDataAlloc2>{ram, kMenuEffectCashBuffer}; }
    // the title overlay's
    constexpr uint32_t kDummyDataBuffer = 0x1E50AE0;
    inline CDataAlloc2 &dummyDataBuffer(uint8_t *ram) { return *Ptr<CDataAlloc2>{ram, kDummyDataBuffer}; }
    // the title overlay's
    constexpr uint32_t kPathDataBuffer = 0x1E50AC0;
    inline CDataAlloc2 &pathDataBuffer(uint8_t *ram) { return *Ptr<CDataAlloc2>{ram, kPathDataBuffer}; }
    // the title overlay's
    constexpr uint32_t kCharaDataBuffer = 0x1E3D020;
    inline CDataAlloc2 &charaDataBuffer(uint8_t *ram) { return *Ptr<CDataAlloc2>{ram, kCharaDataBuffer}; }
    // the title overlay's
    constexpr uint32_t kWaterBuffer = 0x1E50AD0;
    inline CDataAlloc2 &waterBuffer(uint8_t *ram) { return *Ptr<CDataAlloc2>{ram, kWaterBuffer}; }
    constexpr uint32_t kEdMenuBuffer = 0x1D1B3D0;
    inline CDataAlloc2 &edMenuBuffer(uint8_t *ram) { return *Ptr<CDataAlloc2>{ram, kEdMenuBuffer}; }
    constexpr uint32_t kEdWorkBuffer = 0x1D1B3C0;
    inline CDataAlloc2 &edWorkBuffer(uint8_t *ram) { return *Ptr<CDataAlloc2>{ram, kEdWorkBuffer}; }
    constexpr uint32_t kEdVillagerBuffer = 0x1D1B360;
    inline CDataAlloc2 &edVillagerBuffer(uint8_t *ram) { return *Ptr<CDataAlloc2>{ram, kEdVillagerBuffer}; }
    constexpr uint32_t kEdScriptBuffer = 0x1D1B3A0;
    inline CDataAlloc2 &edScriptBuffer(uint8_t *ram) { return *Ptr<CDataAlloc2>{ram, kEdScriptBuffer}; }
    constexpr uint32_t kEdNPCBuffer = 0x1D1B350;
    inline CDataAlloc2 &edNPCBuffer(uint8_t *ram) { return *Ptr<CDataAlloc2>{ram, kEdNPCBuffer}; }
    constexpr uint32_t kEdEventBuffer = 0x1D1B370;
    inline CDataAlloc2 &edEventBuffer(uint8_t *ram) { return *Ptr<CDataAlloc2>{ram, kEdEventBuffer}; }
    constexpr uint32_t kEdEventExBuffer = 0x1D1B380;
    inline CDataAlloc2 &edEventExBuffer(uint8_t *ram) { return *Ptr<CDataAlloc2>{ram, kEdEventExBuffer}; }
    constexpr uint32_t kEdExtMessBuffer = 0x1D1B3B0;
    inline CDataAlloc2 &edExtMessBuffer(uint8_t *ram) { return *Ptr<CDataAlloc2>{ram, kEdExtMessBuffer}; }
    constexpr uint32_t kEdMesBuffer = 0x1D1B390;
    inline CDataAlloc2 &edMesBuffer(uint8_t *ram) { return *Ptr<CDataAlloc2>{ram, kEdMesBuffer}; }
    constexpr uint32_t kEdInteriorBuffer = 0x1D1B340;
    inline CDataAlloc2 &edInteriorBuffer(uint8_t *ram) { return *Ptr<CDataAlloc2>{ram, kEdInteriorBuffer}; }
    // the title overlay's
    constexpr uint32_t kDummyBuffer = 0x1DEFE70;
    inline CDataAlloc2 &dummyBuffer(uint8_t *ram) { return *Ptr<CDataAlloc2>{ram, kDummyBuffer}; }
    constexpr uint32_t kBtCashBuffer = 0x1F06850;
    inline CDataAlloc2Fields btCashBuffer(uint8_t *ram)
    {
        const uint32_t o = kBtCashBuffer;
        if (uint8_t *p = viewWhole(ram, o, sizeof(CDataAlloc2)))
            return {*reinterpret_cast<uint32_t *>(p + 0x0), *reinterpret_cast<uint32_t *>(p + 0x8), *reinterpret_cast<uint32_t *>(p + 0xC)};
        return {*Ptr<uint32_t>{ram, o + 0x0}, *Ptr<uint32_t>{ram, o + 0x8}, *Ptr<uint32_t>{ram, o + 0xC}};
    }
    constexpr uint32_t kBtSteebMesBuffer = 0x1F066B0;
    inline CDataAlloc2Fields btSteebMesBuffer(uint8_t *ram)
    {
        const uint32_t o = kBtSteebMesBuffer;
        if (uint8_t *p = viewWhole(ram, o, sizeof(CDataAlloc2)))
            return {*reinterpret_cast<uint32_t *>(p + 0x0), *reinterpret_cast<uint32_t *>(p + 0x8), *reinterpret_cast<uint32_t *>(p + 0xC)};
        return {*Ptr<uint32_t>{ram, o + 0x0}, *Ptr<uint32_t>{ram, o + 0x8}, *Ptr<uint32_t>{ram, o + 0xC}};
    }
    constexpr uint32_t kBtSystemScriptFileBuffer = 0x1F06870;
    inline CDataAlloc2Fields btSystemScriptFileBuffer(uint8_t *ram)
    {
        const uint32_t o = kBtSystemScriptFileBuffer;
        if (uint8_t *p = viewWhole(ram, o, sizeof(CDataAlloc2)))
            return {*reinterpret_cast<uint32_t *>(p + 0x0), *reinterpret_cast<uint32_t *>(p + 0x8), *reinterpret_cast<uint32_t *>(p + 0xC)};
        return {*Ptr<uint32_t>{ram, o + 0x0}, *Ptr<uint32_t>{ram, o + 0x8}, *Ptr<uint32_t>{ram, o + 0xC}};
    }
    constexpr uint32_t kBtScriptBuffer = 0x1F06860;
    inline CDataAlloc2Fields btScriptBuffer(uint8_t *ram)
    {
        const uint32_t o = kBtScriptBuffer;
        if (uint8_t *p = viewWhole(ram, o, sizeof(CDataAlloc2)))
            return {*reinterpret_cast<uint32_t *>(p + 0x0), *reinterpret_cast<uint32_t *>(p + 0x8), *reinterpret_cast<uint32_t *>(p + 0xC)};
        return {*Ptr<uint32_t>{ram, o + 0x0}, *Ptr<uint32_t>{ram, o + 0x8}, *Ptr<uint32_t>{ram, o + 0xC}};
    }
    constexpr uint32_t kBtScriptWorkBuffer = 0x1F06840;
    inline CDataAlloc2Fields btScriptWorkBuffer(uint8_t *ram)
    {
        const uint32_t o = kBtScriptWorkBuffer;
        if (uint8_t *p = viewWhole(ram, o, sizeof(CDataAlloc2)))
            return {*reinterpret_cast<uint32_t *>(p + 0x0), *reinterpret_cast<uint32_t *>(p + 0x8), *reinterpret_cast<uint32_t *>(p + 0xC)};
        return {*Ptr<uint32_t>{ram, o + 0x0}, *Ptr<uint32_t>{ram, o + 0x8}, *Ptr<uint32_t>{ram, o + 0xC}};
    }
    constexpr uint32_t kBtStartLogoBuffer = 0x1F066C0;
    inline CDataAlloc2Fields btStartLogoBuffer(uint8_t *ram)
    {
        const uint32_t o = kBtStartLogoBuffer;
        if (uint8_t *p = viewWhole(ram, o, sizeof(CDataAlloc2)))
            return {*reinterpret_cast<uint32_t *>(p + 0x0), *reinterpret_cast<uint32_t *>(p + 0x8), *reinterpret_cast<uint32_t *>(p + 0xC)};
        return {*Ptr<uint32_t>{ram, o + 0x0}, *Ptr<uint32_t>{ram, o + 0x8}, *Ptr<uint32_t>{ram, o + 0xC}};
    }
    constexpr uint32_t kBtMesBuffer = 0x1F066A0;
    inline CDataAlloc2Fields btMesBuffer(uint8_t *ram)
    {
        const uint32_t o = kBtMesBuffer;
        if (uint8_t *p = viewWhole(ram, o, sizeof(CDataAlloc2)))
            return {*reinterpret_cast<uint32_t *>(p + 0x0), *reinterpret_cast<uint32_t *>(p + 0x8), *reinterpret_cast<uint32_t *>(p + 0xC)};
        return {*Ptr<uint32_t>{ram, o + 0x0}, *Ptr<uint32_t>{ram, o + 0x8}, *Ptr<uint32_t>{ram, o + 0xC}};
    }
    constexpr uint32_t kCharaModelBuffer = 0x1F06660;
    inline CDataAlloc2Fields charaModelBuffer(uint8_t *ram)
    {
        const uint32_t o = kCharaModelBuffer;
        if (uint8_t *p = viewWhole(ram, o, sizeof(CDataAlloc2)))
            return {*reinterpret_cast<uint32_t *>(p + 0x0), *reinterpret_cast<uint32_t *>(p + 0x8), *reinterpret_cast<uint32_t *>(p + 0xC)};
        return {*Ptr<uint32_t>{ram, o + 0x0}, *Ptr<uint32_t>{ram, o + 0x8}, *Ptr<uint32_t>{ram, o + 0xC}};
    }
    // the title overlay's
    constexpr uint32_t kMapDataBuffer = 0x1DEFEB0;
    inline CDataAlloc2 &mapDataBuffer(uint8_t *ram) { return *Ptr<CDataAlloc2>{ram, kMapDataBuffer}; }
    constexpr uint32_t kMapModelBuffer = 0x1F06650;
    inline CDataAlloc2Fields mapModelBuffer(uint8_t *ram)
    {
        const uint32_t o = kMapModelBuffer;
        if (uint8_t *p = viewWhole(ram, o, sizeof(CDataAlloc2)))
            return {*reinterpret_cast<uint32_t *>(p + 0x0), *reinterpret_cast<uint32_t *>(p + 0x8), *reinterpret_cast<uint32_t *>(p + 0xC)};
        return {*Ptr<uint32_t>{ram, o + 0x0}, *Ptr<uint32_t>{ram, o + 0x8}, *Ptr<uint32_t>{ram, o + 0xC}};
    }
    constexpr uint32_t kMasekiModelBuffer = 0x1F06690;
    inline CDataAlloc2Fields masekiModelBuffer(uint8_t *ram)
    {
        const uint32_t o = kMasekiModelBuffer;
        if (uint8_t *p = viewWhole(ram, o, sizeof(CDataAlloc2)))
            return {*reinterpret_cast<uint32_t *>(p + 0x0), *reinterpret_cast<uint32_t *>(p + 0x8), *reinterpret_cast<uint32_t *>(p + 0xC)};
        return {*Ptr<uint32_t>{ram, o + 0x0}, *Ptr<uint32_t>{ram, o + 0x8}, *Ptr<uint32_t>{ram, o + 0xC}};
    }
    constexpr uint32_t kMainModelBuffer = 0x1F06640;
    inline CDataAlloc2Fields mainModelBuffer(uint8_t *ram)
    {
        const uint32_t o = kMainModelBuffer;
        if (uint8_t *p = viewWhole(ram, o, sizeof(CDataAlloc2)))
            return {*reinterpret_cast<uint32_t *>(p + 0x0), *reinterpret_cast<uint32_t *>(p + 0x8), *reinterpret_cast<uint32_t *>(p + 0xC)};
        return {*Ptr<uint32_t>{ram, o + 0x0}, *Ptr<uint32_t>{ram, o + 0x8}, *Ptr<uint32_t>{ram, o + 0xC}};
    }
    constexpr uint32_t kMenuExCashBuffer = 0x1D90410;
    inline CDataAlloc2 &menuExCashBuffer(uint8_t *ram) { return *Ptr<CDataAlloc2>{ram, kMenuExCashBuffer}; }
    constexpr uint32_t kMonstorModelBuffer = 0x1F066D0;
    inline CDataAlloc2Fields monstorModelBuffer(uint8_t *ram)
    {
        const uint32_t o = kMonstorModelBuffer;
        if (uint8_t *p = viewWhole(ram, o, sizeof(CDataAlloc2)))
            return {*reinterpret_cast<uint32_t *>(p + 0x0), *reinterpret_cast<uint32_t *>(p + 0x8), *reinterpret_cast<uint32_t *>(p + 0xC)};
        return {*Ptr<uint32_t>{ram, o + 0x0}, *Ptr<uint32_t>{ram, o + 0x8}, *Ptr<uint32_t>{ram, o + 0xC}};
    }
    // the title overlay's
    constexpr uint32_t kWaterBuffer2 = 0x1DEFEC0;
    inline CDataAlloc2 &waterBuffer2(uint8_t *ram) { return *Ptr<CDataAlloc2>{ram, kWaterBuffer2}; }
    constexpr uint32_t kWeaponModelBuffer = 0x1F06670;
    inline CDataAlloc2Fields weaponModelBuffer(uint8_t *ram)
    {
        const uint32_t o = kWeaponModelBuffer;
        if (uint8_t *p = viewWhole(ram, o, sizeof(CDataAlloc2)))
            return {*reinterpret_cast<uint32_t *>(p + 0x0), *reinterpret_cast<uint32_t *>(p + 0x8), *reinterpret_cast<uint32_t *>(p + 0xC)};
        return {*Ptr<uint32_t>{ram, o + 0x0}, *Ptr<uint32_t>{ram, o + 0x8}, *Ptr<uint32_t>{ram, o + 0xC}};
    }
    constexpr uint32_t kWEffectModelBuffer = 0x1F06680;
    inline CDataAlloc2Fields wEffectModelBuffer(uint8_t *ram)
    {
        const uint32_t o = kWEffectModelBuffer;
        if (uint8_t *p = viewWhole(ram, o, sizeof(CDataAlloc2)))
            return {*reinterpret_cast<uint32_t *>(p + 0x0), *reinterpret_cast<uint32_t *>(p + 0x8), *reinterpret_cast<uint32_t *>(p + 0xC)};
        return {*Ptr<uint32_t>{ram, o + 0x0}, *Ptr<uint32_t>{ram, o + 0x8}, *Ptr<uint32_t>{ram, o + 0xC}};
    }
    // the title overlay's
    constexpr uint32_t kTestBuffer = 0x1DEFED0;
    inline CDataAlloc2 &testBuffer(uint8_t *ram) { return *Ptr<CDataAlloc2>{ram, kTestBuffer}; }
    // </view CDataAlloc2>

    // <view CCharacter>
    // The characters and models (CCharacter, 4,528 bytes): the dungeon's main character and its hand, the menus' character model, the town's scene model, the title overlay's cast (23), logo, clouds and effect: a typed view.
    struct CCharacter
    {
        uint8_t gap000[0xA0];
        uint32_t vtable; // + 0xA0: the derived class's vtable pointer (0x2A12B0), set by the static constructor
        uint8_t gap0A4[0x10];
        uint32_t shopTalkScale; // + 0xB4: a float the shop talk message position is scaled by (SetShopTalkMsgPos)
        uint8_t gap0B8[0x4];
        uint32_t rootFrame; // + 0xBC: the model's root CFrame pointer (parts are searched by name in it; the motion's target)
        uint32_t partFrame; // + 0xC0: a second CFrame pointer, searched by name in motionDrive
        uint8_t gap0C4[0x22C];
        uint32_t motionFrame; // + 0x2F0: the motion's current frame (float bits; the opening starts at 5.0, 10.0, 60.0, 75.0, 160.0; held back by the motion's last frame)
        uint8_t gap2F4[0x4];
        uint32_t motionSpeed; // + 0x2F8: the motion's step per frame (float bits; 1.0 or the script's speed, cleared while held)
        uint8_t gap2FC[0x8];
        uint32_t stepMotion; // + 0x304: the motion number the motion block is stepping (0 at set-up; 1 on the opening's second model)
        uint32_t lastMotion; // + 0x308: the motion number last stepped (a change from stepMotion restarts the motion)
        uint32_t word30C; // + 0x30C: the motion block's word at +0x2C; used by no title routine (only a stack local of TitleInit has this offset)
        uint8_t gap310[0x4];
        uint32_t frameHeld; // + 0x314: 1 while motionDrive holds the main character's named frame (target set, no weapon flag), else 0
        uint32_t heldFrame; // + 0x318: the main character's frame (CFrame pointer) found by name for frameHeld
        uint8_t gap31C[0x14];
        uint32_t heldMode; // + 0x330: set to 2 together with frameHeld; used by motionDrive
        uint8_t gap334[0x10];
        uint32_t keyData; // + 0x344: pointer to the key data record passed to keyCtrl (its fields are read as ints turned to float)
        uint8_t gap348[0x918];
        uint32_t motionOverride; // + 0xC60: a float written to the motion entry's +8 when above 0 (-1.0 = none)
        uint32_t motionFlags; // + 0xC64: motion flags checked by Step (bit 1: clear the entry's step values; 2: clear them past a limit; 4: restart, cleared after use)
        uint32_t motionNo; // + 0xC68: the motion number played (negative = none), set from the battle action (0x1DC448C)
        uint8_t gapC6C[0x4];
        uint32_t motionState; // + 0xC70: the motion's state set by Step (0 none, 1 changed, 2 playing, 3 in its last stretch); MenuMoveKey tests 3
        uint8_t gapC74[0x24];
        uint32_t clothWind; // + 0xC98: the wind (CWind pointer, 0x1E2AC90 in the title) the cloth is blown by; copied into each cloth entry's +0x50
        uint8_t gapC9C[0x514];
    };
    static_assert(sizeof(CCharacter) == 0x11B0);
    static_assert(offsetof(CCharacter, vtable) == 0xA0);
    static_assert(offsetof(CCharacter, shopTalkScale) == 0xB4);
    static_assert(offsetof(CCharacter, rootFrame) == 0xBC);
    static_assert(offsetof(CCharacter, partFrame) == 0xC0);
    static_assert(offsetof(CCharacter, motionFrame) == 0x2F0);
    static_assert(offsetof(CCharacter, motionSpeed) == 0x2F8);
    static_assert(offsetof(CCharacter, stepMotion) == 0x304);
    static_assert(offsetof(CCharacter, lastMotion) == 0x308);
    static_assert(offsetof(CCharacter, word30C) == 0x30C);
    static_assert(offsetof(CCharacter, frameHeld) == 0x314);
    static_assert(offsetof(CCharacter, heldFrame) == 0x318);
    static_assert(offsetof(CCharacter, heldMode) == 0x330);
    static_assert(offsetof(CCharacter, keyData) == 0x344);
    static_assert(offsetof(CCharacter, motionOverride) == 0xC60);
    static_assert(offsetof(CCharacter, motionFlags) == 0xC64);
    static_assert(offsetof(CCharacter, motionNo) == 0xC68);
    static_assert(offsetof(CCharacter, motionState) == 0xC70);
    static_assert(offsetof(CCharacter, clothWind) == 0xC98);
    // the dungeon's main character
    constexpr uint32_t kCharaMain = 0x1EA1D20;
    inline CCharacter &charaMain(uint8_t *ram) { return *Ptr<CCharacter>{ram, kCharaMain}; }
    // the dungeon's main character's hand
    constexpr uint32_t kCharaHand = 0x1EA2ED0;
    inline CCharacter &charaHand(uint8_t *ram) { return *Ptr<CCharacter>{ram, kCharaHand}; }
    // the menus' character model
    constexpr uint32_t kMenuCharaFrame = 0x1D90480;
    inline CCharacter &menuCharaFrame(uint8_t *ram) { return *Ptr<CCharacter>{ram, kMenuCharaFrame}; }
    // the title overlay's characters (Chara, 23 of them: the opening's cast)
    constexpr uint32_t kOpChara = 0x1DEFEE0; // 23 of them
    inline CCharacter &opChara(uint8_t *ram, uint32_t i) { return *Ptr<CCharacter>{ram, kOpChara + i * 0x11B0}; }
    // the title screen's logo
    constexpr uint32_t kTitleLogo = 0x1E52D90;
    inline CCharacter &titleLogo(uint8_t *ram) { return *Ptr<CCharacter>{ram, kTitleLogo}; }
    // the title screen's cloud
    constexpr uint32_t kTitleCloud = 0x1E51BE0;
    inline CCharacter &titleCloud(uint8_t *ram) { return *Ptr<CCharacter>{ram, kTitleCloud}; }
    // the title's sky clouds
    constexpr uint32_t kTitleCloudSky = 0x1E1E4C0;
    inline CCharacter &titleCloudSky(uint8_t *ram) { return *Ptr<CCharacter>{ram, kTitleCloudSky}; }
    // the title's effect model
    constexpr uint32_t kTitleEffect = 0x1E2D2E0;
    inline CCharacter &titleEffect(uint8_t *ram) { return *Ptr<CCharacter>{ram, kTitleEffect}; }
    // the town's scene model (SceneData)
    constexpr uint32_t kSceneData = 0x1D48FB0;
    inline CCharacter &sceneData(uint8_t *ram) { return *Ptr<CCharacter>{ram, kSceneData}; }
    // the opening's props model (komono)
    constexpr uint32_t kOpKomono = 0x1E28FC0;
    inline CCharacter &opKomono(uint8_t *ram) { return *Ptr<CCharacter>{ram, kOpKomono}; }
    // </view CCharacter>

    // <view CDebugFont>
    // The debug text fonts (CDebugFont, 540 bytes; DbgMsg, the dungeon's, and DebugFont, the town's): a typed view.
    struct CDebugFont
    {
        uint32_t x; // + 0x00: the font's x origin (32 from GameInit)
        uint32_t y; // + 0x04: the font's y origin (80 from GameInit)
        uint32_t boxW; // + 0x08: the drawn area's width (256 from GameInit)
        uint32_t boxH; // + 0x0C: the drawn area's height (224 from GameInit)
        uint32_t texName; // + 0x10: pointer to the font texture's name (0x1DC2E68), given to GetTexture
        uint32_t texAlpha; // + 0x14: the font texture's alpha byte (96 from GameInit), written to the GS TEXA register
        uint32_t textLen; // + 0x18: the length of the text in the buffer at +0x1C (AddStr appends there)
        uint8_t gap01C[0x200];
    };
    static_assert(sizeof(CDebugFont) == 0x21C);
    static_assert(offsetof(CDebugFont, x) == 0x0);
    static_assert(offsetof(CDebugFont, y) == 0x4);
    static_assert(offsetof(CDebugFont, boxW) == 0x8);
    static_assert(offsetof(CDebugFont, boxH) == 0xC);
    static_assert(offsetof(CDebugFont, texName) == 0x10);
    static_assert(offsetof(CDebugFont, texAlpha) == 0x14);
    static_assert(offsetof(CDebugFont, textLen) == 0x18);
    // the dungeon's debug font
    constexpr uint32_t kDbgMsg = 0x1EB60D0;
    inline CDebugFont &dbgMsg(uint8_t *ram) { return *Ptr<CDebugFont>{ram, kDbgMsg}; }
    // the town's debug font
    constexpr uint32_t kDebugFont = 0x1D32F70;
    inline CDebugFont &debugFont(uint8_t *ram) { return *Ptr<CDebugFont>{ram, kDebugFont}; }
    // </view CDebugFont>

    // <view MenuWepLevelUp>
    // The weapon level-up screen's state (MenuWepLevelUp, 0x1DAA8E0..0x1DABC10 in .bss; src/weaponmenu.cpp, src/itemmenu.cpp, src/statics.cpp): a typed view.
    struct MenuWepLevelUp
    {
        uint8_t gap000[0x1C0];
        uint32_t objectTable; // + 0x1C0: pointer stored at +0xa0 of the CObject at 0x1DAAA00, set to 0x2A12B0 by the constructor and used for a virtual call at +0xc4
        uint8_t gap1C4[0xBCC];
        uint32_t state; // + 0xD90: the item menu's state; ItemMenuMainKey acts on the confirm key only when it is 3
        uint8_t gapD94[0x540];
        uint32_t weaponPtr; // + 0x12D4: pointer to the weapon record being levelled up (its +2 level raised, its +0xf0 total added to)
        uint8_t gap12D8[0x6];
        uint16_t boardEntry; // + 0x12DE: the weapon board entry chosen (the first half of the entry whose flag is 1)
        uint8_t buildModelFlag; // + 0x12E0: flag: 1 = the weapon model is to be built (cleared once built)
        uint8_t hideMessage; // + 0x12E1: flag: when nonzero the weapon message's alpha is 0; cleared after the default weapon is equipped
        uint16_t useTarget; // + 0x12E2: the item use's character number (or a message id 0x1a3..0x1a5, or -1)
        uint32_t useVolume; // + 0x12E4: the item's use volume (GetMenuItemUseVolume result, 0 otherwise)
        uint16_t expGain; // + 0x12E8: the amount added to the weapon's +0xf0 total at a level up
        uint8_t gap12EA[0x16];
        uint16_t lockFlag; // + 0x1300: nonzero = the weapon select ignores the confirm key
        uint16_t mode; // + 0x1302: the screen's mode: -1 = none, 3..13 are other modes; the weapon draw and keys branch on it
        uint8_t gap1304[0xC];
        uint32_t fade; // + 0x1310: the message fade (float bits); times 4 subtracted from 128.0 gives the message alpha
        uint16_t menuKind; // + 0x1314: which menu/item kind is open (3, 6, 9, 0xb weapon select; 0xd..0x1f item menu)
        uint16_t soundA; // + 0x1316: first sound argument given to CWeaponLevelUp::SetSnd
        uint16_t soundB; // + 0x1318: second sound argument given to CWeaponLevelUp::SetSnd
        uint8_t gap131A[0x16];
    };
    static_assert(sizeof(MenuWepLevelUp) == 0x1330);
    static_assert(offsetof(MenuWepLevelUp, objectTable) == 0x1C0);
    static_assert(offsetof(MenuWepLevelUp, state) == 0xD90);
    static_assert(offsetof(MenuWepLevelUp, weaponPtr) == 0x12D4);
    static_assert(offsetof(MenuWepLevelUp, boardEntry) == 0x12DE);
    static_assert(offsetof(MenuWepLevelUp, buildModelFlag) == 0x12E0);
    static_assert(offsetof(MenuWepLevelUp, hideMessage) == 0x12E1);
    static_assert(offsetof(MenuWepLevelUp, useTarget) == 0x12E2);
    static_assert(offsetof(MenuWepLevelUp, useVolume) == 0x12E4);
    static_assert(offsetof(MenuWepLevelUp, expGain) == 0x12E8);
    static_assert(offsetof(MenuWepLevelUp, lockFlag) == 0x1300);
    static_assert(offsetof(MenuWepLevelUp, mode) == 0x1302);
    static_assert(offsetof(MenuWepLevelUp, fade) == 0x1310);
    static_assert(offsetof(MenuWepLevelUp, menuKind) == 0x1314);
    static_assert(offsetof(MenuWepLevelUp, soundA) == 0x1316);
    static_assert(offsetof(MenuWepLevelUp, soundB) == 0x1318);
    // MenuWepLevelUp by its fields, each looked up on its own: an object across a native region's end (above).
    struct MenuWepLevelUpFields
    {
        uint32_t &objectTable;
        uint32_t &state;
        uint32_t &weaponPtr;
        uint16_t &boardEntry;
        uint8_t &buildModelFlag;
        uint8_t &hideMessage;
        uint16_t &useTarget;
        uint32_t &useVolume;
        uint16_t &expGain;
        uint16_t &lockFlag;
        uint16_t &mode;
        uint32_t &fade;
        uint16_t &menuKind;
        uint16_t &soundA;
        uint16_t &soundB;
    };
    constexpr uint32_t kMenuWepLevelUp = 0x1DAA8E0;
    inline MenuWepLevelUpFields menuWepLevelUp(uint8_t *ram)
    {
        const uint32_t o = kMenuWepLevelUp;
        if (uint8_t *p = viewWhole(ram, o, sizeof(MenuWepLevelUp)))
            return {*reinterpret_cast<uint32_t *>(p + 0x1C0), *reinterpret_cast<uint32_t *>(p + 0xD90), *reinterpret_cast<uint32_t *>(p + 0x12D4), *reinterpret_cast<uint16_t *>(p + 0x12DE), *reinterpret_cast<uint8_t *>(p + 0x12E0), *reinterpret_cast<uint8_t *>(p + 0x12E1), *reinterpret_cast<uint16_t *>(p + 0x12E2), *reinterpret_cast<uint32_t *>(p + 0x12E4), *reinterpret_cast<uint16_t *>(p + 0x12E8), *reinterpret_cast<uint16_t *>(p + 0x1300), *reinterpret_cast<uint16_t *>(p + 0x1302), *reinterpret_cast<uint32_t *>(p + 0x1310), *reinterpret_cast<uint16_t *>(p + 0x1314), *reinterpret_cast<uint16_t *>(p + 0x1316), *reinterpret_cast<uint16_t *>(p + 0x1318)};
        return {*Ptr<uint32_t>{ram, o + 0x1C0}, *Ptr<uint32_t>{ram, o + 0xD90}, *Ptr<uint32_t>{ram, o + 0x12D4}, *Ptr<uint16_t>{ram, o + 0x12DE}, *Ptr<uint8_t>{ram, o + 0x12E0}, *Ptr<uint8_t>{ram, o + 0x12E1}, *Ptr<uint16_t>{ram, o + 0x12E2}, *Ptr<uint32_t>{ram, o + 0x12E4}, *Ptr<uint16_t>{ram, o + 0x12E8}, *Ptr<uint16_t>{ram, o + 0x1300}, *Ptr<uint16_t>{ram, o + 0x1302}, *Ptr<uint32_t>{ram, o + 0x1310}, *Ptr<uint16_t>{ram, o + 0x1314}, *Ptr<uint16_t>{ram, o + 0x1316}, *Ptr<uint16_t>{ram, o + 0x1318}};
    }
    // </view MenuWepLevelUp>

    // <view McAccess>
    // The memory card access state (McAccess, CMemoryCardAccess, 0x1DA8280..0x1DA8A40 in .bss; src/saveusers.cpp, src/savemenu.cpp): a typed view.
    struct McAccess
    {
        uint32_t slot; // + 0x00: the memory card slot being accessed (0/1; indexes the 36-byte card records at +0x4d4, shown as slot+1)
        uint32_t savedSlot; // + 0x04: the card slot chosen for the save/load (also stored in the config data's +0x44)
        uint8_t gap008[0x8];
        uint32_t messageNumber; // + 0x10: the number shown in common message 0x12b
        uint8_t gap014[0xB0];
        uint32_t wordC4; // + 0xC4: copy of the access result's +0xc value, reset to 0 when 50 or more; used by MenuSaveKey
        uint8_t gap0C8[0x6F8];
    };
    static_assert(sizeof(McAccess) == 0x7C0);
    static_assert(offsetof(McAccess, slot) == 0x0);
    static_assert(offsetof(McAccess, savedSlot) == 0x4);
    static_assert(offsetof(McAccess, messageNumber) == 0x10);
    static_assert(offsetof(McAccess, wordC4) == 0xC4);
    constexpr uint32_t kMcAccess = 0x1DA8280;
    inline McAccess &mcAccess(uint8_t *ram) { return *Ptr<McAccess>{ram, kMcAccess}; }
    // </view McAccess>

    // <view GBank>
    // The sound library's current bank (gBank, 0x1CE8200..0x1CE8240 in .bss; src/csound.cpp, src/motion.cpp): a typed view.
    struct GBank
    {
        uint32_t bodyAddr; // + 0x00: IOP address of the bank's body data (BD), given to ezMidi
        uint32_t headAddr; // + 0x04: IOP address of the bank's header data (HD) while it is transferred
        uint32_t headSize; // + 0x08: size in bytes of the header data
        uint32_t fileOffset; // + 0x0C: the bank's offset in the sound data file (the bank's Offset from the MIDI state)
        uint8_t gap010[0x30];
    };
    static_assert(sizeof(GBank) == 0x40);
    static_assert(offsetof(GBank, bodyAddr) == 0x0);
    static_assert(offsetof(GBank, headAddr) == 0x4);
    static_assert(offsetof(GBank, headSize) == 0x8);
    static_assert(offsetof(GBank, fileOffset) == 0xC);
    // GBank by its fields, each looked up on its own: an object across a native region's end (above).
    struct GBankFields
    {
        uint32_t &bodyAddr;
        uint32_t &headAddr;
        uint32_t &headSize;
        uint32_t &fileOffset;
    };
    constexpr uint32_t kGBank = 0x1CE8200;
    inline GBankFields gBank(uint8_t *ram)
    {
        const uint32_t o = kGBank;
        if (uint8_t *p = viewWhole(ram, o, sizeof(GBank)))
            return {*reinterpret_cast<uint32_t *>(p + 0x0), *reinterpret_cast<uint32_t *>(p + 0x4), *reinterpret_cast<uint32_t *>(p + 0x8), *reinterpret_cast<uint32_t *>(p + 0xC)};
        return {*Ptr<uint32_t>{ram, o + 0x0}, *Ptr<uint32_t>{ram, o + 0x4}, *Ptr<uint32_t>{ram, o + 0x8}, *Ptr<uint32_t>{ram, o + 0xC}};
    }
    // </view GBank>

    // <view MgDBuff>
    // The renderer's double buffer (sceGsDBuff draw environments, MgDBuff, 0x1C752D0..0x1C75500 in .bss; src/gamepad.cpp, src/events.cpp): a typed view.
    struct MgDBuff
    {
        uint8_t gap000[0x100];
        uint8_t clearR0; // + 0x100: red byte of the RGBAQ value (a GS register value) in the first draw environment's clear, from the back colour
        uint8_t clearG0; // + 0x101: green byte of that RGBAQ value in the first draw environment
        uint8_t clearB0; // + 0x102: blue byte of that RGBAQ value in the first draw environment
        uint8_t clearA0; // + 0x103: alpha byte of that RGBAQ value in the first draw environment
        uint8_t gap104[0xEC];
        uint8_t clearR1; // + 0x1F0: red byte of the RGBAQ value (a GS register value) in the second draw environment's clear, from the back colour
        uint8_t clearG1; // + 0x1F1: green byte of that RGBAQ value in the second draw environment
        uint8_t clearB1; // + 0x1F2: blue byte of that RGBAQ value in the second draw environment
        uint8_t clearA1; // + 0x1F3: alpha byte of that RGBAQ value in the second draw environment
        uint8_t gap1F4[0x3C];
    };
    static_assert(sizeof(MgDBuff) == 0x230);
    static_assert(offsetof(MgDBuff, clearR0) == 0x100);
    static_assert(offsetof(MgDBuff, clearG0) == 0x101);
    static_assert(offsetof(MgDBuff, clearB0) == 0x102);
    static_assert(offsetof(MgDBuff, clearA0) == 0x103);
    static_assert(offsetof(MgDBuff, clearR1) == 0x1F0);
    static_assert(offsetof(MgDBuff, clearG1) == 0x1F1);
    static_assert(offsetof(MgDBuff, clearB1) == 0x1F2);
    static_assert(offsetof(MgDBuff, clearA1) == 0x1F3);
    // MgDBuff by its fields, each looked up on its own: an object across a native region's end (above).
    struct MgDBuffFields
    {
        uint8_t &clearR0;
        uint8_t &clearG0;
        uint8_t &clearB0;
        uint8_t &clearA0;
        uint8_t &clearR1;
        uint8_t &clearG1;
        uint8_t &clearB1;
        uint8_t &clearA1;
    };
    constexpr uint32_t kMgDBuff = 0x1C752D0;
    inline MgDBuffFields mgDBuff(uint8_t *ram)
    {
        const uint32_t o = kMgDBuff;
        if (uint8_t *p = viewWhole(ram, o, sizeof(MgDBuff)))
            return {*reinterpret_cast<uint8_t *>(p + 0x100), *reinterpret_cast<uint8_t *>(p + 0x101), *reinterpret_cast<uint8_t *>(p + 0x102), *reinterpret_cast<uint8_t *>(p + 0x103), *reinterpret_cast<uint8_t *>(p + 0x1F0), *reinterpret_cast<uint8_t *>(p + 0x1F1), *reinterpret_cast<uint8_t *>(p + 0x1F2), *reinterpret_cast<uint8_t *>(p + 0x1F3)};
        return {*Ptr<uint8_t>{ram, o + 0x100}, *Ptr<uint8_t>{ram, o + 0x101}, *Ptr<uint8_t>{ram, o + 0x102}, *Ptr<uint8_t>{ram, o + 0x103}, *Ptr<uint8_t>{ram, o + 0x1F0}, *Ptr<uint8_t>{ram, o + 0x1F1}, *Ptr<uint8_t>{ram, o + 0x1F2}, *Ptr<uint8_t>{ram, o + 0x1F3}};
    }
    // </view MgDBuff>

    // <view MgWindowRect>
    // The renderer's window rectangle (MgWindowRect, 0x1C75510..0x1C75520 in .bss; src/events.cpp, src/gamepad.cpp): a typed view.
    struct MgWindowRect
    {
        uint32_t x; // + 0x00: the window's left x (0 by default)
        uint32_t y; // + 0x04: the window's top y (0 by default)
        uint32_t width; // + 0x08: the window's width (640 by default)
        uint32_t height; // + 0x0C: the window's height (224 by default)
    };
    static_assert(sizeof(MgWindowRect) == 0x10);
    static_assert(offsetof(MgWindowRect, x) == 0x0);
    static_assert(offsetof(MgWindowRect, y) == 0x4);
    static_assert(offsetof(MgWindowRect, width) == 0x8);
    static_assert(offsetof(MgWindowRect, height) == 0xC);
    // MgWindowRect by its fields, each looked up on its own: an object across a native region's end (above).
    struct MgWindowRectFields
    {
        uint32_t &x;
        uint32_t &y;
        uint32_t &width;
        uint32_t &height;
    };
    constexpr uint32_t kMgWindowRect = 0x1C75510;
    inline MgWindowRectFields mgWindowRect(uint8_t *ram)
    {
        const uint32_t o = kMgWindowRect;
        if (uint8_t *p = viewWhole(ram, o, sizeof(MgWindowRect)))
            return {*reinterpret_cast<uint32_t *>(p + 0x0), *reinterpret_cast<uint32_t *>(p + 0x4), *reinterpret_cast<uint32_t *>(p + 0x8), *reinterpret_cast<uint32_t *>(p + 0xC)};
        return {*Ptr<uint32_t>{ram, o + 0x0}, *Ptr<uint32_t>{ram, o + 0x4}, *Ptr<uint32_t>{ram, o + 0x8}, *Ptr<uint32_t>{ram, o + 0xC}};
    }
    // </view MgWindowRect>

    // <view MgBackColor>
    // The renderer's background colour (MgBackColor, 0x1C75500..0x1C75510 in .bss; src/events.cpp, src/gamepad.cpp): a typed view.
    struct MgBackColor
    {
        uint32_t red; // + 0x00: the red component (float bits, 0..255)
        uint32_t green; // + 0x04: the green component (float bits, 0..255)
        uint32_t blue; // + 0x08: the blue component (float bits, 0..255)
        uint32_t alpha; // + 0x0C: the alpha component (float bits; 128.0 by default)
    };
    static_assert(sizeof(MgBackColor) == 0x10);
    static_assert(offsetof(MgBackColor, red) == 0x0);
    static_assert(offsetof(MgBackColor, green) == 0x4);
    static_assert(offsetof(MgBackColor, blue) == 0x8);
    static_assert(offsetof(MgBackColor, alpha) == 0xC);
    // MgBackColor by its fields, each looked up on its own: an object across a native region's end (above).
    struct MgBackColorFields
    {
        uint32_t &red;
        uint32_t &green;
        uint32_t &blue;
        uint32_t &alpha;
    };
    constexpr uint32_t kMgBackColor = 0x1C75500;
    inline MgBackColorFields mgBackColor(uint8_t *ram)
    {
        const uint32_t o = kMgBackColor;
        if (uint8_t *p = viewWhole(ram, o, sizeof(MgBackColor)))
            return {*reinterpret_cast<uint32_t *>(p + 0x0), *reinterpret_cast<uint32_t *>(p + 0x4), *reinterpret_cast<uint32_t *>(p + 0x8), *reinterpret_cast<uint32_t *>(p + 0xC)};
        return {*Ptr<uint32_t>{ram, o + 0x0}, *Ptr<uint32_t>{ram, o + 0x4}, *Ptr<uint32_t>{ram, o + 0x8}, *Ptr<uint32_t>{ram, o + 0xC}};
    }
    // </view MgBackColor>

    // <view GiftagAD>
    // The GIF tag header (GiftagAD, 16 bytes at 0x1C752C0 in .bss, cleared and set by MGInit): a typed view.
    struct GiftagAD
    {
        uint8_t gap000[0x1];
        uint8_t eopByte; // + 0x01: GIF tag byte 1: bit 7 (EOP, end of packet) set to 1; the low bits are NLOOP's high bits
        uint8_t gap002[0x5];
        uint8_t nregByte; // + 0x07: GIF tag byte 7: high nibble (NREG, the register count) set to 1
        uint8_t regsByte; // + 0x08: GIF tag byte 8: low nibble (REGS[0], the register descriptor) set to 0xE, the A+D register
        uint8_t gap009[0x7];
    };
    static_assert(sizeof(GiftagAD) == 0x10);
    static_assert(offsetof(GiftagAD, eopByte) == 0x1);
    static_assert(offsetof(GiftagAD, nregByte) == 0x7);
    static_assert(offsetof(GiftagAD, regsByte) == 0x8);
    // GiftagAD by its fields, each looked up on its own: an object across a native region's end (above).
    struct GiftagADFields
    {
        uint8_t &eopByte;
        uint8_t &nregByte;
        uint8_t &regsByte;
    };
    constexpr uint32_t kGiftagAD = 0x1C752C0;
    inline GiftagADFields giftagAD(uint8_t *ram)
    {
        const uint32_t o = kGiftagAD;
        if (uint8_t *p = viewWhole(ram, o, sizeof(GiftagAD)))
            return {*reinterpret_cast<uint8_t *>(p + 0x1), *reinterpret_cast<uint8_t *>(p + 0x7), *reinterpret_cast<uint8_t *>(p + 0x8)};
        return {*Ptr<uint8_t>{ram, o + 0x1}, *Ptr<uint8_t>{ram, o + 0x7}, *Ptr<uint8_t>{ram, o + 0x8}};
    }
    // </view GiftagAD>

    // <view MenuMes>
    // The menu's message window (MenuMes, MenuClsMes, 0x1D903F0..0x1D90410 in .bss; src/weaponmenu.cpp): a typed view.
    struct MenuMes
    {
        uint8_t drawFlag; // + 0x00: flag the weapon draw clears to 0, then sets to 1 on one branch
        uint8_t gap001[0x1];
        uint16_t alpha; // + 0x02: the message's alpha (0..128; 0 while hidden)
        uint8_t gap004[0x4];
        uint32_t x; // + 0x08: the message's x (640, off screen, when not shown)
        uint32_t y; // + 0x0C: the message's y
        uint8_t gap010[0xC];
        uint32_t windowPtr; // + 0x1C: pointer to the message's window object (its +0x2c and +0x30 set to 16 by InitWeaponSelect)
    };
    static_assert(sizeof(MenuMes) == 0x20);
    static_assert(offsetof(MenuMes, drawFlag) == 0x0);
    static_assert(offsetof(MenuMes, alpha) == 0x2);
    static_assert(offsetof(MenuMes, x) == 0x8);
    static_assert(offsetof(MenuMes, y) == 0xC);
    static_assert(offsetof(MenuMes, windowPtr) == 0x1C);
    // the weapon select's message window
    constexpr uint32_t kMenuMes = 0x1D903F0;
    inline MenuMes &menuMes(uint8_t *ram) { return *Ptr<MenuMes>{ram, kMenuMes}; }
    // </view MenuMes>

    // <view SyncCameraRefOffset>
    // The camera reference's offset from its character or object (sync_camera_ref_offset, 0x1D3EF80..0x1D3EF8C in .bss; src/edrun.cpp, src/edevent.cpp): a typed view.
    struct SyncCameraRefOffset
    {
        uint32_t x; // + 0x00: the offset's x (float bits), 0 when none
        uint32_t y; // + 0x04: the offset's y (float bits), 0 when none
        uint32_t z; // + 0x08: the offset's z (float bits), 0 when none
        uint8_t gap00C[0x4];
    };
    static_assert(sizeof(SyncCameraRefOffset) == 0x10);
    static_assert(offsetof(SyncCameraRefOffset, x) == 0x0);
    static_assert(offsetof(SyncCameraRefOffset, y) == 0x4);
    static_assert(offsetof(SyncCameraRefOffset, z) == 0x8);
    constexpr uint32_t kSyncCameraRefOffset = 0x1D3EF80;
    inline SyncCameraRefOffset &syncCameraRefOffset(uint8_t *ram) { return *Ptr<SyncCameraRefOffset>{ram, kSyncCameraRefOffset}; }
    // </view SyncCameraRefOffset>

    // <view Dof>
    // The depth of field (dof, DEPTH_OF_FIELD_INFO copy, 0x1D19960..0x1D1997C in .bss; src/thunder.cpp): a typed view.
    struct Dof
    {
        uint32_t word00; // + 0x00: set from the info's first word (ConvertTime of 0 when switched off); used by EdSetDOFLevel
        uint32_t word04; // + 0x04: set from the info's second word (ConvertTime of 24.0 when switched off); used by EdSetDOFLevel
        uint32_t rangeNear; // + 0x08: first float of DepthOfField's range pair (400.0 when switched off)
        uint32_t rangeFar; // + 0x0C: second float of DepthOfField's range pair (1000.0 when switched off)
        uint32_t level; // + 0x10: the depth-of-field level (negative = off); EdDrawDOF clamps it to its argument
        uint32_t alpha; // + 0x14: the alpha of the blur layers (0x40 by default), given to DepthOfField
        uint32_t word18; // + 0x18: DepthOfField's last argument (0 by default); used by EdDrawDOF, EdSetDOFLevel
    };
    static_assert(sizeof(Dof) == 0x1C);
    static_assert(offsetof(Dof, word00) == 0x0);
    static_assert(offsetof(Dof, word04) == 0x4);
    static_assert(offsetof(Dof, rangeNear) == 0x8);
    static_assert(offsetof(Dof, rangeFar) == 0xC);
    static_assert(offsetof(Dof, level) == 0x10);
    static_assert(offsetof(Dof, alpha) == 0x14);
    static_assert(offsetof(Dof, word18) == 0x18);
    constexpr uint32_t kDof = 0x1D19960;
    inline Dof &dof(uint8_t *ram) { return *Ptr<Dof>{ram, kDof}; }
    // </view Dof>

    // <view CWeaponFx>
    // The equipped weapon's effect (CWeaponFx, 0x1E58F40..0x1E59480 in .bss; src/dunchara.cpp SetWeaponColor, src/dunbattle.cpp EquipWeaponFrame): a typed view.
    struct CWeaponFx
    {
        uint8_t gap000[0x510];
        uint8_t colorR; // + 0x510: the weapon colour's component 0 (R), the attribute colour table's byte >> 2 (0x40 by default)
        uint8_t colorG; // + 0x511: the weapon colour's component 1 (G), the attribute colour table's byte >> 2 (0x40 by default)
        uint8_t colorB; // + 0x512: the weapon colour's component 2 (B), the attribute colour table's byte >> 2 (0x40 by default)
        uint8_t gap513[0x1];
        uint8_t glowR; // + 0x514: the weapon glow colour's component 0 (R): the same value / 10 (6 by default)
        uint8_t glowG; // + 0x515: the weapon glow colour's component 1 (G): the same value / 10 (6 by default)
        uint8_t glowB; // + 0x516: the weapon glow colour's component 2 (B): the same value / 10 (6 by default)
        uint8_t gap517[0x1];
        uint8_t colorR2; // + 0x518: a second copy of the weapon colour's component 0 (R)
        uint8_t colorG2; // + 0x519: a second copy of the weapon colour's component 1 (G)
        uint8_t colorB2; // + 0x51A: a second copy of the weapon colour's component 2 (B)
        uint8_t gap51B[0x1];
        uint8_t glowR2; // + 0x51C: a second copy of the glow colour's component 0 (R)
        uint8_t glowG2; // + 0x51D: a second copy of the glow colour's component 1 (G)
        uint8_t glowB2; // + 0x51E: a second copy of the glow colour's component 2 (B)
        uint8_t gap51F[0x1];
        uint32_t word520; // + 0x520: used by EquipWeaponFrame, GameInit: cleared at the start, otherwise unread
        uint32_t word524; // + 0x524: used by EquipWeaponFrame, GameInit: cleared at the start, otherwise unread
        uint8_t gap528[0x18];
    };
    static_assert(sizeof(CWeaponFx) == 0x540);
    static_assert(offsetof(CWeaponFx, colorR) == 0x510);
    static_assert(offsetof(CWeaponFx, colorG) == 0x511);
    static_assert(offsetof(CWeaponFx, colorB) == 0x512);
    static_assert(offsetof(CWeaponFx, glowR) == 0x514);
    static_assert(offsetof(CWeaponFx, glowG) == 0x515);
    static_assert(offsetof(CWeaponFx, glowB) == 0x516);
    static_assert(offsetof(CWeaponFx, colorR2) == 0x518);
    static_assert(offsetof(CWeaponFx, colorG2) == 0x519);
    static_assert(offsetof(CWeaponFx, colorB2) == 0x51A);
    static_assert(offsetof(CWeaponFx, glowR2) == 0x51C);
    static_assert(offsetof(CWeaponFx, glowG2) == 0x51D);
    static_assert(offsetof(CWeaponFx, glowB2) == 0x51E);
    static_assert(offsetof(CWeaponFx, word520) == 0x520);
    static_assert(offsetof(CWeaponFx, word524) == 0x524);
    // the weapon effect of the dungeon's player character, its colours set by SetWeaponColor
    constexpr uint32_t kWeaponFx = 0x1E58F40;
    inline CWeaponFx &weaponFx(uint8_t *ram) { return *Ptr<CWeaponFx>{ram, kWeaponFx}; }
    // </view CWeaponFx>

    // <view EnemyLifeGage>
    // The lock-on target's life bar state (EnemyLifeGage, 0x1E58F20..0x1E58F38 in .bss; src/dununit.cpp DrawTargetLife, SetNearLockOnTarget, setTargetCursor): a typed view.
    struct EnemyLifeGage
    {
        uint32_t lifeMax; // + 0x00: the locked-on monster's maximum life
        uint32_t lifeNow; // + 0x04: the locked-on monster's current life (bar width = 64 * now / max)
        uint32_t gaugeX; // + 0x08: the life bar's screen x (the monster's name position)
        uint32_t gaugeY; // + 0x0C: the life bar's screen y (name position + 42, kept even)
        uint32_t targetSet; // + 0x10: 1 while a lock-on target's life bar is shown, 0 when locked off
        uint32_t barEnabled; // + 0x14: 1 when the life bar may be drawn, 0 during events and messages
    };
    static_assert(sizeof(EnemyLifeGage) == 0x18);
    static_assert(offsetof(EnemyLifeGage, lifeMax) == 0x0);
    static_assert(offsetof(EnemyLifeGage, lifeNow) == 0x4);
    static_assert(offsetof(EnemyLifeGage, gaugeX) == 0x8);
    static_assert(offsetof(EnemyLifeGage, gaugeY) == 0xC);
    static_assert(offsetof(EnemyLifeGage, targetSet) == 0x10);
    static_assert(offsetof(EnemyLifeGage, barEnabled) == 0x14);
    // the dungeon's lock-on target life bar
    constexpr uint32_t kEnemyLifeGage = 0x1E58F20;
    inline EnemyLifeGage &enemyLifeGage(uint8_t *ram) { return *Ptr<EnemyLifeGage>{ram, kEnemyLifeGage}; }
    // </view EnemyLifeGage>

    // <view ActiveItem>
    // The dungeon's usable-item state (activeItem, 0x1EC7870..0x1EC78AC in .bss; src/dunbattle.cpp BattleActionDrink, BattleActionThlow, src/dunmove.cpp MoveChara): a typed view.
    struct ActiveItem
    {
        uint32_t selectedSlot; // + 0x00: the selected item slot (1..3); indexes the per-slot arrays at +4 (item ids) and +0x14 (throw model ids)
        uint8_t gap004[0x30];
        uint32_t modelHandle; // + 0x34: the item model's handle (-1 none), freed by CMainItemModel::DeleteModel
        uint32_t modelMan; // + 0x38: the item model manager (CMainItemModel at 0x1EC5060) the handle belongs to
    };
    static_assert(sizeof(ActiveItem) == 0x3C);
    static_assert(offsetof(ActiveItem, selectedSlot) == 0x0);
    static_assert(offsetof(ActiveItem, modelHandle) == 0x34);
    static_assert(offsetof(ActiveItem, modelMan) == 0x38);
    // the item slots' selection and the thrown or drunk item's model
    constexpr uint32_t kActiveItem = 0x1EC7870;
    inline ActiveItem &activeItem(uint8_t *ram) { return *Ptr<ActiveItem>{ram, kActiveItem}; }
    // </view ActiveItem>

    // <view Velo>
    // The player's movement velocity this frame (velo, 0x1DC2550..0x1DC2560 in .bss; src/dunmove.cpp MoveChara, src/dunbattle.cpp BtCheckDamageProc): a typed view.
    struct Velo
    {
        uint32_t velX; // + 0x00: the velocity's x (float bits)
        uint32_t velY; // + 0x04: the velocity's vertical part (float bits): jump and fall
        uint32_t velZ; // + 0x08: the velocity's z (float bits)
        uint8_t gap00C[0x4];
    };
    static_assert(sizeof(Velo) == 0x10);
    static_assert(offsetof(Velo, velX) == 0x0);
    static_assert(offsetof(Velo, velY) == 0x4);
    static_assert(offsetof(Velo, velZ) == 0x8);
    // the player character's velocity vector
    constexpr uint32_t kVelo = 0x1DC2550;
    inline Velo &velo(uint8_t *ram) { return *Ptr<Velo>{ram, kVelo}; }
    // </view Velo>

    // <view RogoAlphaA>
    // The floor title logo's fade (rogoAlphaA, 0x1EB3AB0..0x1EB3ABC in .bss; src/dunmain.cpp MainDraw, FloorTitleOn, src/dunmove.cpp MoveChara): a typed view.
    struct RogoAlphaA
    {
        uint8_t gap000[0x8];
        uint32_t alpha; // + 0x08: the floor title logo's alpha (0..128): up 4 a frame while fading in, down 4 while fading out, 0 at FloorTitleOn
    };
    static_assert(sizeof(RogoAlphaA) == 0xC);
    static_assert(offsetof(RogoAlphaA, alpha) == 0x8);
    // the dungeon floor's title logo alpha
    constexpr uint32_t kRogoAlphaA = 0x1EB3AB0;
    inline RogoAlphaA &rogoAlphaA(uint8_t *ram) { return *Ptr<RogoAlphaA>{ram, kRogoAlphaA}; }
    // </view RogoAlphaA>

    // <view BombInfo>
    // The bomb throw's aim and phase (BombInfo, 0x1EB62F0..0x1EB6310 in .bss; src/dunbattle.cpp BattleActionThlow, MoveChara): a typed view.
    struct BombInfo
    {
        uint32_t targetX; // + 0x00: the throw's landing point x (float bits)
        uint32_t targetY; // + 0x04: the throw's landing point y (float bits)
        uint32_t targetZ; // + 0x08: the throw's landing point z (float bits)
        uint8_t gap00C[0x8];
        uint32_t aiming; // + 0x14: 1 while the throw is being aimed (the aim marker is drawn), 0 otherwise
        uint32_t throwStep; // + 0x18: the throw's phase: -1 none, 1 when it starts, then counted up as it goes on
        uint8_t gap01C[0x4];
    };
    static_assert(sizeof(BombInfo) == 0x20);
    static_assert(offsetof(BombInfo, targetX) == 0x0);
    static_assert(offsetof(BombInfo, targetY) == 0x4);
    static_assert(offsetof(BombInfo, targetZ) == 0x8);
    static_assert(offsetof(BombInfo, aiming) == 0x14);
    static_assert(offsetof(BombInfo, throwStep) == 0x18);
    // the player's bomb throw
    constexpr uint32_t kBombInfo = 0x1EB62F0;
    inline BombInfo &bombInfo(uint8_t *ram) { return *Ptr<BombInfo>{ram, kBombInfo}; }
    // </view BombInfo>

    // <view RubyEffectVec>
    // The ruby shot's destination (ruby_effect_vec, 0x1F068C0..0x1F068D0 in .bss; src/dunbattle.cpp BattleActionShotRuby): a typed view.
    struct RubyEffectVec
    {
        uint32_t destX; // + 0x00: the shot's destination x (float bits): the target's position plus the offset
        uint32_t destY; // + 0x04: the shot's destination y (float bits)
        uint32_t destZ; // + 0x08: the shot's destination z (float bits)
        uint8_t gap00C[0x4];
    };
    static_assert(sizeof(RubyEffectVec) == 0x10);
    static_assert(offsetof(RubyEffectVec, destX) == 0x0);
    static_assert(offsetof(RubyEffectVec, destY) == 0x4);
    static_assert(offsetof(RubyEffectVec, destZ) == 0x8);
    // RubyEffectVec by its fields, each looked up on its own: an object across a native region's end (above).
    struct RubyEffectVecFields
    {
        uint32_t &destX;
        uint32_t &destY;
        uint32_t &destZ;
    };
    // the point Ruby's magic shot flies to
    constexpr uint32_t kRubyEffectVec = 0x1F068C0;
    inline RubyEffectVecFields rubyEffectVec(uint8_t *ram)
    {
        const uint32_t o = kRubyEffectVec;
        if (uint8_t *p = viewWhole(ram, o, sizeof(RubyEffectVec)))
            return {*reinterpret_cast<uint32_t *>(p + 0x0), *reinterpret_cast<uint32_t *>(p + 0x4), *reinterpret_cast<uint32_t *>(p + 0x8)};
        return {*Ptr<uint32_t>{ram, o + 0x0}, *Ptr<uint32_t>{ram, o + 0x4}, *Ptr<uint32_t>{ram, o + 0x8}};
    }
    // </view RubyEffectVec>

    // <view Ukip>
    // The fishing line's four points (ukip, 4 vectors of 16 bytes at 0x1D56350..0x1D56390 in .bss; src/fishing.cpp FishLineInit, FishLineStep): a typed view.
    struct Ukip
    {
        uint8_t gap000[0x4];
        uint32_t point0Y; // + 0x04: the first point's height (float bits), compared with the water level in FishLineStep
        uint8_t gap008[0x10];
        uint32_t point1Z; // + 0x18: the second point's z (float bits), offset from the rod's tip in FishLineInit
        uint8_t gap01C[0x4];
        uint32_t point2X; // + 0x20: the third point's x (float bits), offset in FishLineInit
        uint8_t gap024[0x4];
        uint32_t point2Z; // + 0x28: the third point's z (float bits), offset in FishLineInit
        uint8_t gap02C[0x4];
        uint32_t point3X; // + 0x30: the fourth point's x (float bits), offset in FishLineInit
        uint8_t gap034[0x4];
        uint32_t point3Z; // + 0x38: the fourth point's z (float bits), offset in FishLineInit
        uint8_t gap03C[0x4];
    };
    static_assert(sizeof(Ukip) == 0x40);
    static_assert(offsetof(Ukip, point0Y) == 0x4);
    static_assert(offsetof(Ukip, point1Z) == 0x18);
    static_assert(offsetof(Ukip, point2X) == 0x20);
    static_assert(offsetof(Ukip, point2Z) == 0x28);
    static_assert(offsetof(Ukip, point3X) == 0x30);
    static_assert(offsetof(Ukip, point3Z) == 0x38);
    // the fishing line's points, set from the rod's tip, hook and float
    constexpr uint32_t kUkip = 0x1D56350;
    inline Ukip &ukip(uint8_t *ram) { return *Ptr<Ukip>{ram, kUkip}; }
    // </view Ukip>

    // <view DngMap>
    // The dungeon map record (DngMap, 68368 bytes: MainDungeonMap at 0x1DC4BE0 and UraDungeonMap at 0x1DD56F0 in .bss; src/dunmain.cpp BtCleatRandomMap, BtCleatFreeMap): a typed view.
    struct DngMap
    {
        uint8_t gap000[0xBDEC];
        uint32_t mapNumber; // + 0xBDEC: the dungeon's map number (set from the script; passed to buildEventData, DrawMapCalc and SetupEvent)
        uint8_t gapBDF0[0x4D20];
    };
    static_assert(sizeof(DngMap) == 0x10B10);
    static_assert(offsetof(DngMap, mapNumber) == 0xBDEC);
    // DngMap by its fields, each looked up on its own: an object across a native region's end (above).
    struct DngMapFields
    {
        uint32_t &mapNumber;
    };
    // the current floor's map, built by BtCleatRandomMap and BtCleatFreeMap and used as the current map (nowDngMap) while playing
    constexpr uint32_t kMainDungeonMap = 0x1DC4BE0;
    inline DngMapFields mainDungeonMap(uint8_t *ram)
    {
        const uint32_t o = kMainDungeonMap;
        if (uint8_t *p = viewWhole(ram, o, sizeof(DngMap)))
            return {*reinterpret_cast<uint32_t *>(p + 0xBDEC)};
        return {*Ptr<uint32_t>{ram, o + 0xBDEC}};
    }
    // the ura (back) dungeon's map: a field-by-field copy of the main map made by BtCleatRandomMap, then rebuilt with its own events
    constexpr uint32_t kUraDungeonMap = 0x1DD56F0;
    inline DngMap &uraDungeonMap(uint8_t *ram) { return *Ptr<DngMap>{ram, kUraDungeonMap}; }
    // </view DngMap>

    // <view ObjAnimeSeq>
    // The map objects' animation sequences (OBJ_ANIME_SEQ, 144 bytes; src/objanime.cpp plays them: the value at + 0x50 applied to the frame at + 0x60): the opening's windmill (2), door and torches (12), in the title overlay: a typed view.
    struct ObjAnimeSeq
    {
        uint8_t gap000[0x10];
        uint32_t type; // + 0x10: the sequence's type: 0 a rotation, 1 the position, 2 the scale, 3 the matrix vector (< 0 off)
        uint32_t mode; // + 0x14: how the value moves (0 by speed, 1 wrapping, 2 bouncing, 3 to the end, 4..7 random)
        uint8_t gap018[0x8];
        uint32_t startX; // + 0x20: the start, x (float bits)
        uint32_t startY; // + 0x24: the start, y (float bits)
        uint32_t startZ; // + 0x28: the start, z (float bits)
        uint8_t gap02C[0x4];
        uint32_t endX; // + 0x30: the end, x (float bits)
        uint32_t endY; // + 0x34: the end, y (float bits)
        uint32_t endZ; // + 0x38: the end, z (float bits)
        uint8_t gap03C[0x4];
        uint32_t speedX; // + 0x40: the speed per frame, x (float bits)
        uint32_t speedY; // + 0x44: the speed per frame, y (float bits)
        uint32_t speedZ; // + 0x48: the speed per frame, z (float bits)
        uint8_t gap04C[0x44];
    };
    static_assert(sizeof(ObjAnimeSeq) == 0x90);
    static_assert(offsetof(ObjAnimeSeq, type) == 0x10);
    static_assert(offsetof(ObjAnimeSeq, mode) == 0x14);
    static_assert(offsetof(ObjAnimeSeq, startX) == 0x20);
    static_assert(offsetof(ObjAnimeSeq, startY) == 0x24);
    static_assert(offsetof(ObjAnimeSeq, startZ) == 0x28);
    static_assert(offsetof(ObjAnimeSeq, endX) == 0x30);
    static_assert(offsetof(ObjAnimeSeq, endY) == 0x34);
    static_assert(offsetof(ObjAnimeSeq, endZ) == 0x38);
    static_assert(offsetof(ObjAnimeSeq, speedX) == 0x40);
    static_assert(offsetof(ObjAnimeSeq, speedY) == 0x44);
    static_assert(offsetof(ObjAnimeSeq, speedZ) == 0x48);
    // the opening's windmill, its two sequences
    constexpr uint32_t kOpFuusya = 0x1E2A200; // 2 of them
    inline ObjAnimeSeq &opFuusya(uint8_t *ram, uint32_t i) { return *Ptr<ObjAnimeSeq>{ram, kOpFuusya + i * 0x90}; }
    // the opening's door
    constexpr uint32_t kOpDoor = 0x1E2A170;
    inline ObjAnimeSeq &opDoor(uint8_t *ram) { return *Ptr<ObjAnimeSeq>{ram, kOpDoor}; }
    // the opening's torches, their twelve sequences
    constexpr uint32_t kOpTaimatsu = 0x1E2ACF0; // 12 of them
    inline ObjAnimeSeq &opTaimatsu(uint8_t *ram, uint32_t i) { return *Ptr<ObjAnimeSeq>{ram, kOpTaimatsu + i * 0x90}; }
    // </view ObjAnimeSeq>

    // <view CFire>
    // The title scenes' and the opening's fires (CFire, 64 bytes; four instances; src/titlescenea.cpp, src/opening.cpp): a typed view.
    struct CFire
    {
        uint8_t gap000[0x20];
        uint32_t posX; // + 0x20: the fire's x (float bits; a point from the table at 0x1E1D720)
        uint32_t posY; // + 0x24: the fire's y (float bits; a point from the table at 0x1E1D720)
        uint32_t posZ; // + 0x28: the fire's z (float bits; a point from the table at 0x1E1D720)
        uint32_t posW; // + 0x2C: the fire's position w (float bits; 1.0)
        uint8_t gap030[0x10];
    };
    static_assert(sizeof(CFire) == 0x40);
    static_assert(offsetof(CFire, posX) == 0x20);
    static_assert(offsetof(CFire, posY) == 0x24);
    static_assert(offsetof(CFire, posZ) == 0x28);
    static_assert(offsetof(CFire, posW) == 0x2C);
    // the title scenes' (DrawProcB, C, H) fire
    constexpr uint32_t kTitleFire = 0x1E2E980;
    inline CFire &titleFire(uint8_t *ram) { return *Ptr<CFire>{ram, kTitleFire}; }
    // the opening's scene C fire (OpC_DrawProcess)
    constexpr uint32_t kOpFireA = 0x1E2AB30;
    inline CFire &opFireA(uint8_t *ram) { return *Ptr<CFire>{ram, kOpFireA}; }
    // the opening's scene B fire (OpB_DrawProcess)
    constexpr uint32_t kOpFireB = 0x1E28F80;
    inline CFire &opFireB(uint8_t *ram) { return *Ptr<CFire>{ram, kOpFireB}; }
    // the opening's scene A fire (OpA_DrawProcess)
    constexpr uint32_t kOpFireC = 0x1E1E020;
    inline CFire &opFireC(uint8_t *ram) { return *Ptr<CFire>{ram, kOpFireC}; }
    // </view CFire>

    // <view CharaTexOp>
    // The opening's table of texture slots, one byte per character slot (CharaTexOp, 0x1E095B0..0x1E095C6 in .bss; src/opening.cpp): a typed view.
    struct CharaTexOp
    {
        uint8_t texSlot00; // + 0x00: texture slot (CTextureManager id) reloaded before drawing opening character slot 0 (set per scene by LoadTexture, OpB_InitProcess, OpC_InitProcess)
        uint8_t texSlot01; // + 0x01: texture slot (CTextureManager id) reloaded before drawing opening character slot 1 (set per scene by LoadTexture, OpB_InitProcess, OpC_InitProcess)
        uint8_t texSlot02; // + 0x02: texture slot (CTextureManager id) reloaded before drawing opening character slot 2 (set per scene by LoadTexture, OpB_InitProcess, OpC_InitProcess)
        uint8_t texSlot03; // + 0x03: texture slot (CTextureManager id) reloaded before drawing opening character slot 3 (set per scene by LoadTexture, OpB_InitProcess, OpC_InitProcess)
        uint8_t texSlot04; // + 0x04: texture slot (CTextureManager id) reloaded before drawing opening character slot 4 (set per scene by LoadTexture, OpB_InitProcess, OpC_InitProcess)
        uint8_t texSlot05; // + 0x05: texture slot (CTextureManager id) reloaded before drawing opening character slot 5 (set per scene by LoadTexture, OpB_InitProcess, OpC_InitProcess)
        uint8_t texSlot06; // + 0x06: texture slot (CTextureManager id) reloaded before drawing opening character slot 6 (set per scene by LoadTexture, OpB_InitProcess, OpC_InitProcess)
        uint8_t texSlot07; // + 0x07: texture slot (CTextureManager id) reloaded before drawing opening character slot 7 (set per scene by LoadTexture, OpB_InitProcess, OpC_InitProcess)
        uint8_t texSlot08; // + 0x08: texture slot (CTextureManager id) reloaded before drawing opening character slot 8 (set per scene by LoadTexture, OpB_InitProcess, OpC_InitProcess)
        uint8_t texSlot09; // + 0x09: texture slot (CTextureManager id) reloaded before drawing opening character slot 9 (set per scene by LoadTexture, OpB_InitProcess, OpC_InitProcess)
        uint8_t texSlot10; // + 0x0A: texture slot (CTextureManager id) reloaded before drawing opening character slot 10 (set per scene by LoadTexture, OpB_InitProcess, OpC_InitProcess)
        uint8_t texSlot11; // + 0x0B: texture slot (CTextureManager id) reloaded before drawing opening character slot 11 (set per scene by LoadTexture, OpB_InitProcess, OpC_InitProcess)
        uint8_t texSlot12; // + 0x0C: texture slot (CTextureManager id) reloaded before drawing opening character slot 12 (set per scene by LoadTexture, OpB_InitProcess, OpC_InitProcess)
        uint8_t texSlot13; // + 0x0D: texture slot (CTextureManager id) reloaded before drawing opening character slot 13 (set per scene by LoadTexture, OpB_InitProcess, OpC_InitProcess)
        uint8_t texSlot14; // + 0x0E: texture slot (CTextureManager id) reloaded before drawing opening character slot 14 (set per scene by LoadTexture, OpB_InitProcess, OpC_InitProcess)
        uint8_t texSlot15; // + 0x0F: texture slot (CTextureManager id) reloaded before drawing opening character slot 15 (set per scene by LoadTexture, OpB_InitProcess, OpC_InitProcess)
        uint8_t texSlot16; // + 0x10: texture slot (CTextureManager id) reloaded before drawing opening character slot 16 (set per scene by LoadTexture, OpB_InitProcess, OpC_InitProcess)
        uint8_t texSlot17; // + 0x11: texture slot (CTextureManager id) reloaded before drawing opening character slot 17 (set per scene by LoadTexture, OpB_InitProcess, OpC_InitProcess)
        uint8_t texSlot18; // + 0x12: texture slot (CTextureManager id) reloaded before drawing opening character slot 18 (set per scene by LoadTexture, OpB_InitProcess, OpC_InitProcess)
        uint8_t texSlot19; // + 0x13: texture slot reloaded before drawing a dancer (DrawDancer, first; set by OpC_InitProcess)
        uint8_t texSlot20; // + 0x14: texture slot reloaded before drawing a dancer (DrawDancer, second; set by OpC_InitProcess)
        uint8_t gap015[0x2];
    };
    static_assert(sizeof(CharaTexOp) == 0x17);
    static_assert(offsetof(CharaTexOp, texSlot00) == 0x0);
    static_assert(offsetof(CharaTexOp, texSlot01) == 0x1);
    static_assert(offsetof(CharaTexOp, texSlot02) == 0x2);
    static_assert(offsetof(CharaTexOp, texSlot03) == 0x3);
    static_assert(offsetof(CharaTexOp, texSlot04) == 0x4);
    static_assert(offsetof(CharaTexOp, texSlot05) == 0x5);
    static_assert(offsetof(CharaTexOp, texSlot06) == 0x6);
    static_assert(offsetof(CharaTexOp, texSlot07) == 0x7);
    static_assert(offsetof(CharaTexOp, texSlot08) == 0x8);
    static_assert(offsetof(CharaTexOp, texSlot09) == 0x9);
    static_assert(offsetof(CharaTexOp, texSlot10) == 0xA);
    static_assert(offsetof(CharaTexOp, texSlot11) == 0xB);
    static_assert(offsetof(CharaTexOp, texSlot12) == 0xC);
    static_assert(offsetof(CharaTexOp, texSlot13) == 0xD);
    static_assert(offsetof(CharaTexOp, texSlot14) == 0xE);
    static_assert(offsetof(CharaTexOp, texSlot15) == 0xF);
    static_assert(offsetof(CharaTexOp, texSlot16) == 0x10);
    static_assert(offsetof(CharaTexOp, texSlot17) == 0x11);
    static_assert(offsetof(CharaTexOp, texSlot18) == 0x12);
    static_assert(offsetof(CharaTexOp, texSlot19) == 0x13);
    static_assert(offsetof(CharaTexOp, texSlot20) == 0x14);
    // the opening scenes' per-character texture slots
    constexpr uint32_t kOpCharaTex = 0x1E095B0;
    inline CharaTexOp &opCharaTex(uint8_t *ram) { return *Ptr<CharaTexOp>{ram, kOpCharaTex}; }
    // </view CharaTexOp>

    // <view CharaTexLoad>
    // The title scenes' table of texture slots, one byte per character (CharaTexLoad, 0x1E3D010..0x1E3D018 in .bss; src/titlescenea.cpp, src/titleload.cpp): a typed view.
    struct CharaTexLoad
    {
        uint8_t texSlot0; // + 0x00: texture slot reloaded before drawing title-scene character 0 (set by the scenes' InitProc routines)
        uint8_t texSlot1; // + 0x01: texture slot reloaded before drawing title-scene character 1 (set by the scenes' InitProc routines)
        uint8_t texSlot2; // + 0x02: texture slot reloaded before drawing title-scene character 2 (set by the scenes' InitProc routines)
        uint8_t texSlot3; // + 0x03: texture slot reloaded before drawing title-scene character 3 (set by the scenes' InitProc routines)
        uint8_t texSlot4; // + 0x04: texture slot reloaded before drawing title-scene character 4 (set by the scenes' InitProc routines)
        uint8_t texSlot5; // + 0x05: texture slot reloaded before drawing title-scene character 5 (set by the scenes' InitProc routines)
        uint8_t texSlot6; // + 0x06: texture slot reloaded before drawing title-scene character 6 (set by the scenes' InitProc routines)
        uint8_t texSlot7; // + 0x07: texture slot reloaded before drawing title-scene character 7 (set by the scenes' InitProc routines)
        uint8_t texSlot8; // + 0x08: texture slot reloaded before drawing title-scene character 8 (set by the scenes' InitProc routines)
    };
    static_assert(sizeof(CharaTexLoad) == 0x9);
    static_assert(offsetof(CharaTexLoad, texSlot0) == 0x0);
    static_assert(offsetof(CharaTexLoad, texSlot1) == 0x1);
    static_assert(offsetof(CharaTexLoad, texSlot2) == 0x2);
    static_assert(offsetof(CharaTexLoad, texSlot3) == 0x3);
    static_assert(offsetof(CharaTexLoad, texSlot4) == 0x4);
    static_assert(offsetof(CharaTexLoad, texSlot5) == 0x5);
    static_assert(offsetof(CharaTexLoad, texSlot6) == 0x6);
    static_assert(offsetof(CharaTexLoad, texSlot7) == 0x7);
    static_assert(offsetof(CharaTexLoad, texSlot8) == 0x8);
    // the title scenes' per-character texture slots
    constexpr uint32_t kTitleCharaTex = 0x1E3D010;
    inline CharaTexLoad &titleCharaTex(uint8_t *ram) { return *Ptr<CharaTexLoad>{ram, kTitleCharaTex}; }
    // </view CharaTexLoad>

    // <view CharaF>
    // The dancers' character frames (CharaF, 0x1E2D270..0x1E2D27B in .bss; src/opening.cpp, DrawDancer): a typed view.
    struct CharaF
    {
        uint32_t frameA; // + 0x00: the CFrame of opening character 19's root, taken before its first draw (DrawDancer)
        uint32_t frameB; // + 0x04: the CFrame of opening character 19's root, taken before its second draw (DrawDancer)
        uint32_t frameC; // + 0x08: the CFrame of opening character 20's root, taken before its draw (DrawDancer)
    };
    static_assert(sizeof(CharaF) == 0xC);
    static_assert(offsetof(CharaF, frameA) == 0x0);
    static_assert(offsetof(CharaF, frameB) == 0x4);
    static_assert(offsetof(CharaF, frameC) == 0x8);
    // the dancers' root frame handles kept while drawing
    constexpr uint32_t kOpCharaF = 0x1E2D270;
    inline CharaF &opCharaF(uint8_t *ram) { return *Ptr<CharaF>{ram, kOpCharaF}; }
    // </view CharaF>

    // <view Face>
    // The title's face-change texture copy (face$1340, 0x1DDB0F0..0x1DDB113 in .bss; src/titlerush.cpp, FaceChange): a typed view.
    struct Face
    {
        uint32_t texIdA; // + 0x00: texture id of the first face image (CTextureManager::GetTexture)
        uint32_t texIdB; // + 0x04: texture id of the second face image
        uint32_t offsetA; // + 0x08: an offset subtracted from the first copy's source y
        uint32_t cellHeightA; // + 0x0C: height of one face cell in the first copy (the cell index + 1 times it is taken off baseY)
        uint32_t offsetB; // + 0x10: an offset subtracted from the second copy's source y
        uint32_t cellHeightB; // + 0x14: height of one face cell in the second copy
        uint32_t faceIndexA; // + 0x18: the face's index read from the table at 0x1DE1B44 (picks the column: <10, <18, else; and the row)
        uint32_t faceIndexB; // + 0x1C: the face's second value read from the table at 0x1DE1B4C (the row of the second copy)
        uint32_t baseY; // + 0x20: the y of the face image's bottom row the cells are counted from
        uint8_t gap024[0x8];
    };
    static_assert(sizeof(Face) == 0x2C);
    static_assert(offsetof(Face, texIdA) == 0x0);
    static_assert(offsetof(Face, texIdB) == 0x4);
    static_assert(offsetof(Face, offsetA) == 0x8);
    static_assert(offsetof(Face, cellHeightA) == 0xC);
    static_assert(offsetof(Face, offsetB) == 0x10);
    static_assert(offsetof(Face, cellHeightB) == 0x14);
    static_assert(offsetof(Face, faceIndexA) == 0x18);
    static_assert(offsetof(Face, faceIndexB) == 0x1C);
    static_assert(offsetof(Face, baseY) == 0x20);
    // FaceChange's face copy parameters
    constexpr uint32_t kTitleFace = 0x1DDB0F0;
    inline Face &titleFace(uint8_t *ram) { return *Ptr<Face>{ram, kTitleFace}; }
    // </view Face>

    // <view OpFogRate>
    // The opening's fog parameters (op_fogRate, 0x1DD5C30..0x1DD5C3F in .bss; src/opening.cpp, OPMdsLoad and OpC_DrawProcess): a typed view.
    struct OpFogRate
    {
        uint32_t fogNear; // + 0x00: the fog's near distance (float bits; first MGSetFogParm argument, from the scene's table)
        uint32_t fogFar; // + 0x04: the fog's far distance (float bits; second argument; also read by OpC_DrawProcess)
        uint32_t fogParam2; // + 0x08: third MGSetFogParm argument (float bits; 255 in the editor)
        uint32_t fogParam3; // + 0x0C: fourth MGSetFogParm argument (float bits; 255 in the editor)
    };
    static_assert(sizeof(OpFogRate) == 0x10);
    static_assert(offsetof(OpFogRate, fogNear) == 0x0);
    static_assert(offsetof(OpFogRate, fogFar) == 0x4);
    static_assert(offsetof(OpFogRate, fogParam2) == 0x8);
    static_assert(offsetof(OpFogRate, fogParam3) == 0xC);
    // the opening scene's fog arguments, set at the map load and passed to MGSetFogParm
    constexpr uint32_t kOpFogRate = 0x1DD5C30;
    inline OpFogRate &opFogRate(uint8_t *ram) { return *Ptr<OpFogRate>{ram, kOpFogRate}; }
    // </view OpFogRate>

    // <view CCursol>
    // The title menu's cursor (CCursol, 0x1E5DF40..0x1E5DF63 in .bss; src/title.cpp, CCursol::Init/Move/Set): a typed view.
    struct CCursol
    {
        uint8_t gap000[0x1C];
        uint32_t selected; // + 0x1C: the menu's selected row (0..2, wrapped by the pad's up/down)
        uint8_t gap020[0x4];
    };
    static_assert(sizeof(CCursol) == 0x24);
    static_assert(offsetof(CCursol, selected) == 0x1C);
    // the title menu's cursor
    constexpr uint32_t kTitleCursol = 0x1E5DF40;
    inline CCursol &titleCursol(uint8_t *ram) { return *Ptr<CCursol>{ram, kTitleCursol}; }
    // </view CCursol>

    // <view TeigiTag>
    // The opening's scene-list tags (TEIGI_*: the fog, the sky, the water, the lights.. of a scene; OPMdsLoad compares a scene's first value with each tag's id): their ids, a typed view (the rest of each tag's record is its own size).
    struct TeigiTag
    {
        uint32_t tagId; // + 0x00: the tag's id, compared with a scene's first value by OPMdsLoad
    };
    static_assert(sizeof(TeigiTag) == 0x4);
    static_assert(offsetof(TeigiTag, tagId) == 0x0);
    // TEIGI_ADDCRD
    constexpr uint32_t kTeigiAddCrd = 0x1DD5F50;
    inline TeigiTag &teigiAddCrd(uint8_t *ram) { return *Ptr<TeigiTag>{ram, kTeigiAddCrd}; }
    // TEIGI_AMBIENT
    constexpr uint32_t kTeigiAmbient = 0x1DD5D40;
    inline TeigiTag &teigiAmbient(uint8_t *ram) { return *Ptr<TeigiTag>{ram, kTeigiAmbient}; }
    // TEIGI_AnimeSpeed
    constexpr uint32_t kTeigiAnimeSpeed = 0x1DD5ED0;
    inline TeigiTag &teigiAnimeSpeed(uint8_t *ram) { return *Ptr<TeigiTag>{ram, kTeigiAnimeSpeed}; }
    // TEIGI_BGCOL
    constexpr uint32_t kTeigiBgCol = 0x1DD5DC0;
    inline TeigiTag &teigiBgCol(uint8_t *ram) { return *Ptr<TeigiTag>{ram, kTeigiBgCol}; }
    // TEIGI_BGCOL2
    constexpr uint32_t kTeigiBgCol2 = 0x1DD5DA0;
    inline TeigiTag &teigiBgCol2(uint8_t *ram) { return *Ptr<TeigiTag>{ram, kTeigiBgCol2}; }
    // TEIGI_BLD
    constexpr uint32_t kTeigiBld = 0x1DD5CB0;
    inline TeigiTag &teigiBld(uint8_t *ram) { return *Ptr<TeigiTag>{ram, kTeigiBld}; }
    // TEIGI_CRD
    constexpr uint32_t kTeigiCrd = 0x1DD5CE8;
    inline TeigiTag &teigiCrd(uint8_t *ram) { return *Ptr<TeigiTag>{ram, kTeigiCrd}; }
    // TEIGI_DebugFlag
    constexpr uint32_t kTeigiDebugFlag = 0x1DD5EB8;
    inline TeigiTag &teigiDebugFlag(uint8_t *ram) { return *Ptr<TeigiTag>{ram, kTeigiDebugFlag}; }
    // TEIGI_EDITFOG
    constexpr uint32_t kTeigiEditFog = 0x1DD5E00;
    inline TeigiTag &teigiEditFog(uint8_t *ram) { return *Ptr<TeigiTag>{ram, kTeigiEditFog}; }
    // TEIGI_FARCLIP
    constexpr uint32_t kTeigiFarClip = 0x1DD5D88;
    inline TeigiTag &teigiFarClip(uint8_t *ram) { return *Ptr<TeigiTag>{ram, kTeigiFarClip}; }
    // TEIGI_FIRE
    constexpr uint32_t kTeigiFire = 0x1DD5FF0;
    inline TeigiTag &teigiFire(uint8_t *ram) { return *Ptr<TeigiTag>{ram, kTeigiFire}; }
    // TEIGI_FOG
    constexpr uint32_t kTeigiFog = 0x1DD5D10;
    inline TeigiTag &teigiFog(uint8_t *ram) { return *Ptr<TeigiTag>{ram, kTeigiFog}; }
    // TEIGI_GRD
    constexpr uint32_t kTeigiGrd = 0x1DD5C80;
    inline TeigiTag &teigiGrd(uint8_t *ram) { return *Ptr<TeigiTag>{ram, kTeigiGrd}; }
    // TEIGI_LEVELFAR
    constexpr uint32_t kTeigiLevelFar = 0x1DD5EA0;
    inline TeigiTag &teigiLevelFar(uint8_t *ram) { return *Ptr<TeigiTag>{ram, kTeigiLevelFar}; }
    // TEIGI_LIGHTCOL
    constexpr uint32_t kTeigiLightCol = 0x1DD5D60;
    inline TeigiTag &teigiLightCol(uint8_t *ram) { return *Ptr<TeigiTag>{ram, kTeigiLightCol}; }
    // TEIGI_NORMALCLIPOFF
    constexpr uint32_t kTeigiNormalClipOff = 0x1DD5DD8;
    inline TeigiTag &teigiNormalClipOff(uint8_t *ram) { return *Ptr<TeigiTag>{ram, kTeigiNormalClipOff}; }
    // TEIGI_OBJROT
    constexpr uint32_t kTeigiObjRot = 0x1DD5FC0;
    inline TeigiTag &teigiObjRot(uint8_t *ram) { return *Ptr<TeigiTag>{ram, kTeigiObjRot}; }
    // TEIGI_PLIGHT
    constexpr uint32_t kTeigiPLight = 0x1DD5F20;
    inline TeigiTag &teigiPLight(uint8_t *ram) { return *Ptr<TeigiTag>{ram, kTeigiPLight}; }
    // TEIGI_PROJECTION
    constexpr uint32_t kTeigiProjection = 0x1DD5FA8;
    inline TeigiTag &teigiProjection(uint8_t *ram) { return *Ptr<TeigiTag>{ram, kTeigiProjection}; }
    // TEIGI_RUNSPEED
    constexpr uint32_t kTeigiRunSpeed = 0x1DD5DE8;
    inline TeigiTag &teigiRunSpeed(uint8_t *ram) { return *Ptr<TeigiTag>{ram, kTeigiRunSpeed}; }
    // TEIGI_SKY
    constexpr uint32_t kTeigiSky = 0x1DD5D00;
    inline TeigiTag &teigiSky(uint8_t *ram) { return *Ptr<TeigiTag>{ram, kTeigiSky}; }
    // TEIGI_SVOLUME
    constexpr uint32_t kTeigiSVolume = 0x1DD5F80;
    inline TeigiTag &teigiSVolume(uint8_t *ram) { return *Ptr<TeigiTag>{ram, kTeigiSVolume}; }
    // TEIGI_UPER
    constexpr uint32_t kTeigiUper = 0x1DD5EE0;
    inline TeigiTag &teigiUper(uint8_t *ram) { return *Ptr<TeigiTag>{ram, kTeigiUper}; }
    // TEIGI_WATERPARAM
    constexpr uint32_t kTeigiWaterParam = 0x1DD5E70;
    inline TeigiTag &teigiWaterParam(uint8_t *ram) { return *Ptr<TeigiTag>{ram, kTeigiWaterParam}; }
    // TEIGI_WATERRGB
    constexpr uint32_t kTeigiWaterRgb = 0x1DD5E50;
    inline TeigiTag &teigiWaterRgb(uint8_t *ram) { return *Ptr<TeigiTag>{ram, kTeigiWaterRgb}; }
    // TEIGI_WATERSET
    constexpr uint32_t kTeigiWaterSet = 0x1DD5E30;
    inline TeigiTag &teigiWaterSet(uint8_t *ram) { return *Ptr<TeigiTag>{ram, kTeigiWaterSet}; }
    // </view TeigiTag>

    // <view TitleVec4>
    // The title overlay's 16-byte float vectors (sceVu0FVECTOR): the beam's points, the rotation, the water's place and corners, the ambient light, the fog rates, the level-of-detail distances, the dancer's keys: a typed view.
    struct TitleVec4
    {
        uint32_t x; // + 0x00: x (float bits)
        uint32_t y; // + 0x04: y (float bits)
        uint32_t z; // + 0x08: z (float bits)
        uint32_t w; // + 0x0C: w (float bits)
    };
    static_assert(sizeof(TitleVec4) == 0x10);
    static_assert(offsetof(TitleVec4, x) == 0x0);
    static_assert(offsetof(TitleVec4, y) == 0x4);
    static_assert(offsetof(TitleVec4, z) == 0x8);
    static_assert(offsetof(TitleVec4, w) == 0xC);
    // the Majin's beam's start (GetLWMatrix)
    constexpr uint32_t kBeemPos = 0x1DDA990;
    inline TitleVec4 &beemPos(uint8_t *ram) { return *Ptr<TitleVec4>{ram, kBeemPos}; }
    // the Majin's beam's end (GetLWMatrix)
    constexpr uint32_t kBeemPos2 = 0x1DDA9A0;
    inline TitleVec4 &beemPos2(uint8_t *ram) { return *Ptr<TitleVec4>{ram, kBeemPos2}; }
    // the title model's rotation (y stepped each frame)
    constexpr uint32_t kTitleRot = 0x1DDBCF0;
    inline TitleVec4 &titleRot(uint8_t *ram) { return *Ptr<TitleVec4>{ram, kTitleRot}; }
    // the opening's water's place
    constexpr uint32_t kOpWaterPos = 0x1E0E600;
    inline TitleVec4 &opWaterPos(uint8_t *ram) { return *Ptr<TitleVec4>{ram, kOpWaterPos}; }
    // the water's corner 1 (x, z = ± half its width, depth)
    constexpr uint32_t kOpWaterV1 = 0x1E0E5C0;
    inline TitleVec4 &opWaterV1(uint8_t *ram) { return *Ptr<TitleVec4>{ram, kOpWaterV1}; }
    // the water's corner 2
    constexpr uint32_t kOpWaterV2 = 0x1E0E5D0;
    inline TitleVec4 &opWaterV2(uint8_t *ram) { return *Ptr<TitleVec4>{ram, kOpWaterV2}; }
    // the water's corner 3
    constexpr uint32_t kOpWaterV3 = 0x1E0E5E0;
    inline TitleVec4 &opWaterV3(uint8_t *ram) { return *Ptr<TitleVec4>{ram, kOpWaterV3}; }
    // the water's corner 4
    constexpr uint32_t kOpWaterV4 = 0x1E0E5F0;
    inline TitleVec4 &opWaterV4(uint8_t *ram) { return *Ptr<TitleVec4>{ram, kOpWaterV4}; }
    // the opening's ambient light (w ramps 0..128)
    constexpr uint32_t kOpAmbient = 0x1DD6640;
    inline TitleVec4 &opAmbient(uint8_t *ram) { return *Ptr<TitleVec4>{ram, kOpAmbient}; }
    // the fog rates TEIGI_EDITFOG sets
    constexpr uint32_t kOpEditFogRate = 0x1DD6120;
    inline TitleVec4 &opEditFogRate(uint8_t *ram) { return *Ptr<TitleVec4>{ram, kOpEditFogRate}; }
    // the level-of-detail distances TEIGI_LEVELFAR sets
    constexpr uint32_t kOpLevelOfDetailZ = 0x1DD6130;
    inline TitleVec4 &opLevelOfDetailZ(uint8_t *ram) { return *Ptr<TitleVec4>{ram, kOpLevelOfDetailZ}; }
    // the dancer's position keys (35)
    constexpr uint32_t kOpDancerPos = 0x1E1E060; // 35 of them
    inline TitleVec4 &opDancerPos(uint8_t *ram, uint32_t i) { return *Ptr<TitleVec4>{ram, kOpDancerPos + i * 0x10}; }
    // the dancer's rotation keys (35)
    constexpr uint32_t kOpDancerRot = 0x1E1E290; // 35 of them
    inline TitleVec4 &opDancerRot(uint8_t *ram, uint32_t i) { return *Ptr<TitleVec4>{ram, kOpDancerRot + i * 0x10}; }
    // </view TitleVec4>

    // <view TitleMotionInfo>
    // The title overlay's motion infos (16 bytes: a motion's first frame, its length, its speed; MotionProcess, OpC_MotionProcess): a typed view.
    struct TitleMotionInfo
    {
        uint32_t firstFrame; // + 0x00: the scene's first frame: copied from 0x1DE1FDC when its motion is read in
        uint32_t length; // + 0x04: the scene's length in frames (the frame is held at length - 1): copied from 0x1DE1FE0
        uint32_t speed; // + 0x08: the frame step speed (float bits): copied from 0x1DE1FE4; OpC_MotionProcess sets it too
        uint8_t gap00C[0x4];
    };
    static_assert(sizeof(TitleMotionInfo) == 0x10);
    static_assert(offsetof(TitleMotionInfo, firstFrame) == 0x0);
    static_assert(offsetof(TitleMotionInfo, length) == 0x4);
    static_assert(offsetof(TitleMotionInfo, speed) == 0x8);
    // the opening's (Op_MotionInfo)
    constexpr uint32_t kOpMotionInfo = 0x1E0CDE0;
    inline TitleMotionInfo &opMotionInfo(uint8_t *ram) { return *Ptr<TitleMotionInfo>{ram, kOpMotionInfo}; }
    // the title scenes' (MotionInfo)
    constexpr uint32_t kTitleMotionInfo = 0x1E50AB0;
    inline TitleMotionInfo &titleMotionInfo(uint8_t *ram) { return *Ptr<TitleMotionInfo>{ram, kTitleMotionInfo}; }
    // </view TitleMotionInfo>

    // <view TitleMotionTable>
    // The opening's motion tables (ten 16-byte entries each: a motion's first frame and length): a typed view.
    struct TitleMotionTable
    {
        uint32_t firstFrame; // + 0x00: the first frame of the first entry (an entry is 16 bytes, indexed by the scene's motion index)
        uint32_t length; // + 0x04: the length (frames) of the first entry
        uint8_t gap008[0x8];
    };
    static_assert(sizeof(TitleMotionTable) == 0x10);
    static_assert(offsetof(TitleMotionTable, firstFrame) == 0x0);
    static_assert(offsetof(TitleMotionTable, length) == 0x4);
    // noroi (0x1DD6140): feeds the dancer's motion
    constexpr uint32_t kOpNoroiMotion = 0x1DD6140; // 10 of them
    inline TitleMotionTable &opNoroiMotion(uint8_t *ram, uint32_t i) { return *Ptr<TitleMotionTable>{ram, kOpNoroiMotion + i * 0x10}; }
    // dancer (0x1DD61E0): feeds the partner's motion
    constexpr uint32_t kOpDancerMotion = 0x1DD61E0; // 10 of them
    inline TitleMotionTable &opDancerMotion(uint8_t *ram, uint32_t i) { return *Ptr<TitleMotionTable>{ram, kOpDancerMotion + i * 0x10}; }
    // </view TitleMotionTable>

    // <view TitleMapObj>
    // The opening's map objects (240 bytes each, a CObject: its vtable at + 0xA0): a typed view.
    struct TitleMapObj
    {
        uint8_t gap000[0xA0];
        uint32_t vtable; // + 0xA0: the object's vtable pointer (its slot + 0x94 called by OpC_DrawProcess)
        uint8_t gap0A4[0x4C];
    };
    static_assert(sizeof(TitleMapObj) == 0xF0);
    static_assert(offsetof(TitleMapObj, vtable) == 0xA0);
    // OP_NornMapObj3: four map objects
    constexpr uint32_t kOpNornMapObj = 0x1E2B6D0; // 4 of them
    inline TitleMapObj &opNornMapObj(uint8_t *ram, uint32_t i) { return *Ptr<TitleMapObj>{ram, kOpNornMapObj + i * 0xF0}; }
    // </view TitleMapObj>

    // <view TitleSprite>
    // The title's CSprite object (0x1E5DE70 in .bss; src/title.cpp TitleLoop, CSprite::Init, Draw): a typed view.
    struct TitleSprite
    {
        uint32_t timer; // + 0x00: a float: set to 700.0 when pad button 0x800 is pressed in TitleLoop, which goes on while it is above 100.0
        uint8_t gap004[0x64];
    };
    static_assert(sizeof(TitleSprite) == 0x68);
    static_assert(offsetof(TitleSprite, timer) == 0x0);
    // the title screen's sprite
    constexpr uint32_t kTitleSprite = 0x1E5DE70;
    inline TitleSprite &titleSprite(uint8_t *ram) { return *Ptr<TitleSprite>{ram, kTitleSprite}; }
    // </view TitleSprite>

    // <view SeireiKing>
    // The opening scene D's object (0x1E2E490 in .bss; src/opening.cpp OpD_InitProcess, src/overlaystatics.cpp): a typed view.
    struct SeireiKing
    {
        uint8_t gap000[0x1DC];
        uint32_t ripple128; // + 0x1DC: a float set to 128.0 by OpD_InitProcess after the ripple words before it
    };
    static_assert(sizeof(SeireiKing) == 0x1E0);
    static_assert(offsetof(SeireiKing, ripple128) == 0x1DC);
    // the scene D's object
    constexpr uint32_t kSeireiKing = 0x1E2E490;
    inline SeireiKing &seireiKing(uint8_t *ram) { return *Ptr<SeireiKing>{ram, kSeireiKing}; }
    // </view SeireiKing>

    // <view TaimatsuFrames>
    // The opening scene C's table of the map's frame pointers (12 words, 0x1E2ACC0 in .bss; src/opening.cpp MapLoad, MapLoad2, OpC_InitProcess, OpC_InitProcess5): a typed view.
    struct TaimatsuFrames
    {
        uint8_t gap000[0x20];
        uint32_t frame8; // + 0x20: a frame pointer: set by MapLoad (entry 0x29) / MapLoad2 (entry 0x1A), given to the animation init in OpC_InitProcess, OpC_InitProcess5
        uint8_t gap024[0xC];
    };
    static_assert(sizeof(TaimatsuFrames) == 0x30);
    static_assert(offsetof(TaimatsuFrames, frame8) == 0x20);
    // the frames (torches) found in the map, handed to the animation set-up
    constexpr uint32_t kTaimatsuFrames = 0x1E2ACC0;
    inline TaimatsuFrames &taimatsuFrames(uint8_t *ram) { return *Ptr<TaimatsuFrames>{ram, kTaimatsuFrames}; }
    // </view TaimatsuFrames>

    // <view CScript>
    // The title overlay's script interpreter object (CScript, 0x1DE1B00..0x1DEFEE0 and 0x1E2E9C0 in .bss; src/opening.cpp, titlerush.cpp, titlescenea.cpp, titledraw.cpp, titleload.cpp, ...): the step, act, fade, data loads, 52-byte entry table, scene motion read, subtitle message and sound requests: a typed view.
    struct CScript
    {
        uint32_t step; // + 0x00: the script's step (the scene's number the cues, sounds and draws switch on; the opening's and the title scenes')
        uint32_t word04; // + 0x04: a step number compared with the step (the rush's MotionProcess moves its scene slot on while they differ); used by MotionProcess
        uint32_t fadeRequest; // + 0x08: the fade the script asks for (1 in, 2 out, 3 and 4 the same at once; cleared once started)
        uint32_t fadeTime; // + 0x0C: the requested fade's time (float bits)
        uint8_t gap010[0x4];
        uint32_t cue; // + 0x14: a cue value the script sets (1: a flash or music ease, 2: the title's cloud rises, 3 and 5 other scene cues; the instructions' page number)
        uint32_t act; // + 0x18: the act's number (0..9; the opening's table of OpA..OpD, the title scenes' draw mode DrawProcA..I)
        uint32_t dataLoad; // + 0x1C: the act or mode whose background data is to be read next (-1 none)
        uint32_t initAct; // + 0x20: the act or mode whose set-up (InitProc) is to run next (-1 none)
        uint32_t waiting; // + 0x24: 1 while the script waits for a key (the subtitles' time runs at twice the speed; the title's WaitKeyProcess)
        uint8_t gap028[0x8];
        uint8_t entry0On; // + 0x30: the 52-byte entry table's (at +0x30) entry 0: its on flag
        uint8_t gap031[0x33];
        uint8_t entry1On; // + 0x64: the 52-byte entry table's (at +0x30) entry 1: its on flag (the opening scene C: the cloth character)
        uint8_t gap065[0x33];
        uint8_t entry2On; // + 0x98: the 52-byte entry table's (at +0x30) entry 2: its on flag
        uint8_t gap099[0x13];
        uint32_t faceStateA; // + 0xAC: a face change's state (FaceChange: 4 when it starts, 5..7 as it plays)
        uint32_t faceFrameA; // + 0xB0: the scene's frame (float bits) at which that face change started
        uint32_t faceStateB; // + 0xB4: the later scene's face change state (4, then 5)
        uint8_t gap0B8[0x14];
        uint8_t entry3On; // + 0xCC: the 52-byte entry table's (at +0x30) entry 3: its on flag
        uint8_t gap0CD[0x13];
        uint32_t faceStateC; // + 0xE0: another face change's state (3 then 4)
        uint32_t faceTimeC; // + 0xE4: that face change's timer (float bits; the state moves on when it passes 1.0)
        uint8_t gap0E8[0x40];
        uint32_t majinLoad; // + 0x128: the pack of the majin to load (-1 none)
        uint32_t majinReadState; // + 0x12C: the majin read's state (1 started, 2 read in)
        uint8_t gap130[0x4];
        uint8_t entry5On; // + 0x134: the 52-byte entry table's (at +0x30) entry 5: its on flag
        uint8_t gap135[0x33];
        uint8_t motionsLoad; // + 0x168: entry 6's on byte; the opening scene A also uses it as the flag to load its motions (LoadMotionData)
        uint8_t gap169[0x33];
        uint8_t entry7On; // + 0x19C: the 52-byte entry table's (at +0x30) entry 7: its on flag (the title rush also sets it to 1 when the script reaches step 5)
        uint8_t gap19D[0x3];
        uint32_t entry7Motion; // + 0x1A0: entry 7's motion number (the title rush sets 0 or 1 by its cue frames)
        uint8_t gap1A4[0x8];
        uint8_t entry7Flag10; // + 0x1AC: a byte at entry 7's +0x10 (tested by MoveDancers)
        uint8_t gap1AD[0x5B];
        uint32_t entry9Motion; // + 0x208: entry 9's motion number (OpB_SoundProcess tests it)
        uint8_t gap20C[0x30];
        uint32_t entry10Motion; // + 0x23C: entry 10's motion number
        uint8_t gap240[0x30];
        uint32_t entry11Motion; // + 0x270: entry 11's motion number
        uint8_t gap274[0x94];
        uint8_t entry14On; // + 0x308: the 52-byte entry table's (at +0x30) entry 14: its on flag
        uint8_t gap309[0x33];
        uint8_t entry15On; // + 0x33C: the 52-byte entry table's (at +0x30) entry 15: its on flag
        uint8_t gap33D[0x33];
        uint8_t entry16On; // + 0x370: the 52-byte entry table's (at +0x30) entry 16: its on flag
        uint8_t gap371[0x33];
        uint8_t entry17On; // + 0x3A4: the 52-byte entry table's (at +0x30) entry 17: its on flag
        uint8_t gap3A5[0x33];
        uint8_t entry18On; // + 0x3D8: the 52-byte entry table's (at +0x30) entry 18: its on flag
        uint8_t gap3D9[0x33];
        uint8_t entry19On; // + 0x40C: the 52-byte entry table's (at +0x30) entry 19: its on flag
        uint8_t gap40D[0x33];
        uint8_t entry20On; // + 0x440: the 52-byte entry table's (at +0x30) entry 20: its on flag
        uint8_t gap441[0x9B];
        uint32_t motionStart; // + 0x4DC: the scene motion read's first frame (kept at 0x1E0CDE0)
        uint32_t motionEnd; // + 0x4E0: the scene motion read's frame count (the last is one less)
        uint32_t motionSpeed; // + 0x4E4: the scene motion's speed (float bits)
        uint8_t motionReading; // + 0x4E8: 1 while a scene's motion is being read in (cleared once read)
        uint8_t gap4E9[0x3];
        uint32_t message; // + 0x4EC: the subtitle message the script asks for (0 none; cleared once shown)
        uint32_t messageTime; // + 0x4F0: the message's time left (float bits; runs down by the speed)
        uint32_t messageX; // + 0x4F4: the message window's x
        uint32_t messageY; // + 0x4F8: the message window's y
        uint8_t gap4FC[0x4];
        uint32_t pointerX; // + 0x500: the message window's pointer tail x (0 = none)
        uint32_t pointerY; // + 0x504: the message window's pointer tail y
        uint32_t word508; // + 0x508: copied to the message window's word 0x1E0E4A8; used by DrawMess
        uint8_t gap50C[0x4];
        uint32_t clearIndex; // + 0x510: the index of the table entry (at +0x550) OpC_DrawProcess clears
        uint8_t clearPending; // + 0x514: 1 when that entry is to be cleared (cleared once done)
        uint8_t gap515[0x4B];
        uint32_t beamPoint; // + 0x560: the demon beam's current body point (0..5)
        uint8_t beamOn; // + 0x564: 1 while the demon beam is on
        uint8_t byte565; // + 0x565: used by MajinBeemProcess (tested before the beam's points are copied)
        uint8_t gap566[0x6A];
        uint32_t seKind; // + 0x5D0: the sound effect asked for (0: SE 14, 1: SE 12)
        uint32_t seArg; // + 0x5D4: the sound effect's argument (OpPlayVolSE's, SE_Stop's)
        uint32_t sePlay; // + 0x5D8: the sound effect's play request (non-zero; cleared once started; SE_Stop's last argument)
        uint32_t fadeArg; // + 0x5DC: the music fade's argument (CSound::Fade's last)
        uint32_t seStop; // + 0x5E0: 1 when the sound effect is to be stopped (cleared once done)
        uint32_t musicFadeOut; // + 0x5E4: the music's fade-out time (non-zero asks it; cleared once done; the title's fade request too)
        uint8_t gap5E8[0xDD18];
    };
    static_assert(sizeof(CScript) == 0xE300);
    static_assert(offsetof(CScript, step) == 0x0);
    static_assert(offsetof(CScript, word04) == 0x4);
    static_assert(offsetof(CScript, fadeRequest) == 0x8);
    static_assert(offsetof(CScript, fadeTime) == 0xC);
    static_assert(offsetof(CScript, cue) == 0x14);
    static_assert(offsetof(CScript, act) == 0x18);
    static_assert(offsetof(CScript, dataLoad) == 0x1C);
    static_assert(offsetof(CScript, initAct) == 0x20);
    static_assert(offsetof(CScript, waiting) == 0x24);
    static_assert(offsetof(CScript, entry0On) == 0x30);
    static_assert(offsetof(CScript, entry1On) == 0x64);
    static_assert(offsetof(CScript, entry2On) == 0x98);
    static_assert(offsetof(CScript, faceStateA) == 0xAC);
    static_assert(offsetof(CScript, faceFrameA) == 0xB0);
    static_assert(offsetof(CScript, faceStateB) == 0xB4);
    static_assert(offsetof(CScript, entry3On) == 0xCC);
    static_assert(offsetof(CScript, faceStateC) == 0xE0);
    static_assert(offsetof(CScript, faceTimeC) == 0xE4);
    static_assert(offsetof(CScript, majinLoad) == 0x128);
    static_assert(offsetof(CScript, majinReadState) == 0x12C);
    static_assert(offsetof(CScript, entry5On) == 0x134);
    static_assert(offsetof(CScript, motionsLoad) == 0x168);
    static_assert(offsetof(CScript, entry7On) == 0x19C);
    static_assert(offsetof(CScript, entry7Motion) == 0x1A0);
    static_assert(offsetof(CScript, entry7Flag10) == 0x1AC);
    static_assert(offsetof(CScript, entry9Motion) == 0x208);
    static_assert(offsetof(CScript, entry10Motion) == 0x23C);
    static_assert(offsetof(CScript, entry11Motion) == 0x270);
    static_assert(offsetof(CScript, entry14On) == 0x308);
    static_assert(offsetof(CScript, entry15On) == 0x33C);
    static_assert(offsetof(CScript, entry16On) == 0x370);
    static_assert(offsetof(CScript, entry17On) == 0x3A4);
    static_assert(offsetof(CScript, entry18On) == 0x3D8);
    static_assert(offsetof(CScript, entry19On) == 0x40C);
    static_assert(offsetof(CScript, entry20On) == 0x440);
    static_assert(offsetof(CScript, motionStart) == 0x4DC);
    static_assert(offsetof(CScript, motionEnd) == 0x4E0);
    static_assert(offsetof(CScript, motionSpeed) == 0x4E4);
    static_assert(offsetof(CScript, motionReading) == 0x4E8);
    static_assert(offsetof(CScript, message) == 0x4EC);
    static_assert(offsetof(CScript, messageTime) == 0x4F0);
    static_assert(offsetof(CScript, messageX) == 0x4F4);
    static_assert(offsetof(CScript, messageY) == 0x4F8);
    static_assert(offsetof(CScript, pointerX) == 0x500);
    static_assert(offsetof(CScript, pointerY) == 0x504);
    static_assert(offsetof(CScript, word508) == 0x508);
    static_assert(offsetof(CScript, clearIndex) == 0x510);
    static_assert(offsetof(CScript, clearPending) == 0x514);
    static_assert(offsetof(CScript, beamPoint) == 0x560);
    static_assert(offsetof(CScript, beamOn) == 0x564);
    static_assert(offsetof(CScript, byte565) == 0x565);
    static_assert(offsetof(CScript, seKind) == 0x5D0);
    static_assert(offsetof(CScript, seArg) == 0x5D4);
    static_assert(offsetof(CScript, sePlay) == 0x5D8);
    static_assert(offsetof(CScript, fadeArg) == 0x5DC);
    static_assert(offsetof(CScript, seStop) == 0x5E0);
    static_assert(offsetof(CScript, musicFadeOut) == 0x5E4);
    // the opening's script (its steps, acts, motions, subtitles and sound requests)
    constexpr uint32_t kOpScript = 0x1DE1B00;
    inline CScript &opScript(uint8_t *ram) { return *Ptr<CScript>{ram, kOpScript}; }
    // the title scenes' script (the scene's step and mode, its characters' on flags and motion reads)
    constexpr uint32_t kTitleScript = 0x1E2E9C0;
    inline CScript &titleScript(uint8_t *ram) { return *Ptr<CScript>{ram, kTitleScript}; }
    // </view CScript>

    // </views>
}
